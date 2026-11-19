// WIA and RVZ disc images, written from the format description in Dolphin's docs/WiaAndRvz.md.
// All integers are big-endian. The file starts with wia_file_head_t (0x48 bytes) and wia_disc_t
// (normally 0xDC bytes); two tables, compressed with the image's method, describe the disc:
//   raw data regions (24 bytes each): u64 disc offset, u64 size, u32 first group, u32 group count
//   groups (WIA 8, RVZ 12 bytes): u32 file offset / 4, u32 stored size, [RVZ: u32 packed size]
// Each group holds one chunk of its region. RVZ groups may be stored uncompressed (bit 31 of the
// size clear) and "packed": the pseudo-random padding of the disc is stored as a seed only.
// GameCube images only: Wii images (partitions, hash exceptions) are refused.
#include "platform/disc_reader.h"

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <bzlib.h>  // includes <windows.h> on Windows
#include <Lzma2Dec.h>
#include <LzmaDec.h>
#include <zstd.h>

#include <algorithm>
#include <climits>
#include <cstdlib>
#include <cstring>
#include <utility>

namespace disc::detail {
namespace {

enum Method : u32 { kNone = 0, kPurge = 1, kBzip2 = 2, kLzma = 3, kLzma2 = 4, kZstd = 5 };

constexpr u32 kWiaCompatibleMax = 0x01000000;  // WIA 1.00, the version described
constexpr u32 kRvzCompatibleMax = 0x00030000;  // RVZ as described (Dolphin writes 1.00, compatible 0.03)
constexpr u32 kRvzVersionMin = 0x00030000;     // older RVZ files came from Dolphin test builds
constexpr u64 kHeadSize = 0x48;                // wia_file_head_t
constexpr u32 kDiscStructMin = 0xD4;           // wia_disc_t up to compr_data_len
constexpr u32 kDiscStructSize = 0xDC;          // wia_disc_t as wit and Dolphin write it
constexpr u32 kDiscStructMax = 0x10000;
constexpr u32 kDiscHeadSize = 0x80;  // the first bytes of the disc, kept in wia_disc_t
constexpr u32 kMaxChunk = 64u << 20;
constexpr u64 kMaxDiscSize = 16ull << 30;
constexpr u32 kMaxRegions = 0x10000;
constexpr u32 kMaxGroups = 1u << 22;
constexpr u32 kMaxTable = 64u << 20;
constexpr u32 kSeedSize = 68;  // 17 words

const char* method_name(u32 method) {
    switch (method) {
    case kNone: return "uncompressed";
    case kPurge: return "purge";
    case kBzip2: return "bzip2";
    case kLzma: return "LZMA";
    case kLzma2: return "LZMA2";
    case kZstd: return "Zstandard";
    default: return "unknown";
    }
}

// SHA-1 (FIPS 180-4), for the checksums of the headers and of purge-compressed data.
class Sha1 {
public:
    void update(const u8* p, size_t n) {
        total_ += n;
        while (n > 0) {
            const size_t take = std::min(n, sizeof(block_) - fill_);
            std::memcpy(block_ + fill_, p, take);
            fill_ += take;
            p += take;
            n -= take;
            if (fill_ == sizeof(block_)) {
                compress(block_);
                fill_ = 0;
            }
        }
    }
    void finish(u8 out[20]) {
        const u64 bits = total_ * 8;
        const u8 one = 0x80, zero = 0;
        update(&one, 1);
        while (fill_ != 56) update(&zero, 1);
        u8 length[8];
        for (int i = 0; i < 8; ++i) length[i] = static_cast<u8>(bits >> (56 - 8 * i));
        update(length, 8);
        for (int i = 0; i < 5; ++i)
            for (int j = 0; j < 4; ++j) out[4 * i + j] = static_cast<u8>(h_[i] >> (24 - 8 * j));
    }

private:
    static u32 rol(u32 v, int s) { return (v << s) | (v >> (32 - s)); }
    void compress(const u8* p) {
        u32 w[80];
        for (int t = 0; t < 16; ++t) w[t] = get_be32(p + 4 * t);
        for (int t = 16; t < 80; ++t) w[t] = rol(w[t - 3] ^ w[t - 8] ^ w[t - 14] ^ w[t - 16], 1);
        u32 a = h_[0], b = h_[1], c = h_[2], d = h_[3], e = h_[4];
        for (int t = 0; t < 80; ++t) {
            u32 f, k;
            if (t < 20) {
                f = (b & c) | (~b & d);
                k = 0x5A827999;
            } else if (t < 40) {
                f = b ^ c ^ d;
                k = 0x6ED9EBA1;
            } else if (t < 60) {
                f = (b & c) | (b & d) | (c & d);
                k = 0x8F1BBCDC;
            } else {
                f = b ^ c ^ d;
                k = 0xCA62C1D6;
            }
            const u32 next = rol(a, 5) + f + e + k + w[t];
            e = d;
            d = c;
            c = rol(b, 30);
            b = a;
            a = next;
        }
        h_[0] += a;
        h_[1] += b;
        h_[2] += c;
        h_[3] += d;
        h_[4] += e;
    }

    u32 h_[5] = {0x67452301, 0xEFCDAB89, 0x98BADCFE, 0x10325476, 0xC3D2E1F0};
    u8 block_[64] = {};
    size_t fill_ = 0;
    u64 total_ = 0;
};

bool sha1_matches(const u8* data, size_t n, const u8* expected) {
    Sha1 sha;
    sha.update(data, n);
    u8 digest[20];
    sha.finish(digest);
    return std::memcmp(digest, expected, sizeof(digest)) == 0;
}

// The pseudo-random padding of GameCube and Wii discs, which RVZ stores as a 68-byte seed: a
// lagged Fibonacci generator (xor, j = 32, k = 521) whose 521-word buffer gives 4 bytes per word.
class Junk {
public:
    // Writes n bytes of the stream of this seed for a run that starts at disc offset `offset`. The
    // stream is positioned by the offset within its 32 KiB block and then runs on through the
    // whole run.
    void generate(const u8* seed, u64 offset, u8* out, size_t n) {
        if (std::all_of(seed, seed + kSeedSize, [](u8 b) { return b == 0; })) {
            std::memset(out, 0, n);  // RVZ stores runs of zeros this way: a zero seed gives zeros only
            return;
        }
        for (int i = 0; i < 17; ++i) w_[i] = get_be32(seed + 4 * i);
        for (int i = 17; i < kWords; ++i) w_[i] = (w_[i - 17] << 23) ^ (w_[i - 16] >> 9) ^ w_[i - 1];
        for (int i = 0; i < 4; ++i) advance();
        size_t pos = static_cast<size_t>(offset % 0x8000);  // byte index into the buffer
        while (pos >= kBytes) {
            advance();
            pos -= kBytes;
        }
        while (n > 0) {
            if (pos == kBytes) {
                advance();
                pos = 0;
            }
            if ((pos & 3) == 0 && n >= 4) {
                const size_t words = std::min((kBytes - pos) / 4, n / 4);
                for (size_t i = 0; i < words; ++i, pos += 4, out += 4) {
                    const u32 v = w_[pos / 4];
                    out[0] = static_cast<u8>(v >> 24);
                    out[1] = static_cast<u8>(v >> 18);  // 18, not 16
                    out[2] = static_cast<u8>(v >> 8);
                    out[3] = static_cast<u8>(v);
                }
                n -= words * 4;
                continue;
            }
            const u32 v = w_[pos / 4];
            static constexpr int kShift[4] = {24, 18, 8, 0};
            *out++ = static_cast<u8>(v >> kShift[pos & 3]);
            ++pos;
            --n;
        }
    }

private:
    static constexpr int kWords = 521;
    static constexpr size_t kBytes = kWords * 4;

    void advance() {
        for (int i = 0; i < 32; ++i) w_[i] ^= w_[i + kWords - 32];
        for (int i = 32; i < kWords; ++i) w_[i] ^= w_[i - 32];
    }

    u32 w_[kWords] = {};
};

void* lzma_alloc(ISzAllocPtr, size_t size) { return std::malloc(size); }
void lzma_free(ISzAllocPtr, void* address) { std::free(address); }
const ISzAlloc kLzmaAlloc = {lzma_alloc, lzma_free};

// PURGE: segments {u32 offset, u32 size, data} in ascending order (everything else is zero),
// followed by the SHA-1 of all bytes before it.
bool purge_decode(const u8* src, size_t n, u8* dst, size_t size) {
    if (n < 20 || !sha1_matches(src, n - 20, src + n - 20)) return false;
    const size_t end = n - 20;
    std::memset(dst, 0, size);
    size_t p = 0;
    u64 covered = 0;
    while (p < end) {
        if (end - p < 8) return false;
        const u32 offset = get_be32(src + p), length = get_be32(src + p + 4);
        p += 8;
        if (offset < covered || offset > size || length > size - offset || length > end - p) return false;
        std::memcpy(dst + offset, src + p, length);
        p += length;
        covered = u64{offset} + length;
    }
    return true;
}

// Decompresses with the image's method into exactly `size` bytes.
class Decoder {
public:
    Decoder(u32 method, const u8* props) : method_(method) { std::memcpy(props_, props, sizeof(props_)); }
    ~Decoder() {
        if (zstd_) ZSTD_freeDCtx(zstd_);
    }
    Decoder(const Decoder&) = delete;
    Decoder& operator=(const Decoder&) = delete;

    bool decode(const u8* src, size_t n, u8* dst, size_t size) {
        switch (method_) {
        case kNone:
            if (n < size) return false;
            std::memcpy(dst, src, size);
            return true;
        case kPurge: return purge_decode(src, n, dst, size);
        case kBzip2: {
            if (n > UINT_MAX || size > UINT_MAX) return false;
            unsigned int got = static_cast<unsigned int>(size);
            return BZ2_bzBuffToBuffDecompress(reinterpret_cast<char*>(dst), &got,
                                              const_cast<char*>(reinterpret_cast<const char*>(src)),
                                              static_cast<unsigned int>(n), 0, 0) == BZ_OK &&
                   got == size;
        }
        case kLzma: {
            SizeT got = size, used = n;
            ELzmaStatus status;
            return LzmaDecode(dst, &got, src, &used, props_, LZMA_PROPS_SIZE, LZMA_FINISH_ANY, &status, &kLzmaAlloc) ==
                       SZ_OK &&
                   got == size;
        }
        case kLzma2: {
            SizeT got = size, used = n;
            ELzmaStatus status;
            return Lzma2Decode(dst, &got, src, &used, props_[0], LZMA_FINISH_ANY, &status, &kLzmaAlloc) == SZ_OK &&
                   got == size;
        }
        case kZstd: {
            if (!zstd_) zstd_ = ZSTD_createDCtx();
            if (!zstd_) return false;
            const size_t got = ZSTD_decompressDCtx(zstd_, dst, size, src, n);
            return !ZSTD_isError(got) && got == size;
        }
        default: return false;
        }
    }

private:
    u32 method_;
    u8 props_[7];
    ZSTD_DCtx* zstd_ = nullptr;
};

struct Region {
    u64 start = 0, size = 0;  // on the disc, start rounded down to 32 KiB
    u32 group = 0;            // first group
};

struct Group {
    u32 offset4 = 0;  // file offset / 4
    u32 size = 0;     // stored size; RVZ: bit 31 set = compressed with the image's method
    u32 packed = 0;   // RVZ: size before unpacking, 0 = not packed
};

class WiaReader final : public Reader {
public:
    WiaReader(std::unique_ptr<File> file, bool rvz, u32 method, const u8* props, u32 chunk, u64 discSize,
              const u8* discHead, std::vector<Region> regions, std::vector<Group> groups)
        : file_(std::move(file)), rvz_(rvz), method_(method), chunk_(chunk), regions_(std::move(regions)),
          groups_(std::move(groups)), decoder_(method, props), cache_(std::clamp<size_t>((16u << 20) / chunk, 1, 4)) {
        size_ = discSize;
        format_ = std::string(rvz ? "RVZ" : "WIA") + " (" + method_name(method) + ")";
        std::memcpy(head_, discHead, sizeof(head_));
    }

protected:
    bool read_raw(u64 offset, u8* dst, size_t n, std::string& error) override {
        while (n > 0) {
            size_t take;
            if (offset < kDiscHeadSize) {
                take = static_cast<size_t>(std::min<u64>(n, kDiscHeadSize - offset));
                std::memcpy(dst, head_ + offset, take);
            } else {
                // the region holding offset: the last one that starts at or before it
                auto next = std::upper_bound(regions_.begin(), regions_.end(), offset,
                                             [](u64 o, const Region& r) { return o < r.start; });
                if (next == regions_.begin() || offset - std::prev(next)->start >= std::prev(next)->size) {
                    // not stored: zeros up to the next region
                    const u64 end = next == regions_.end() ? size_ : next->start;
                    take = static_cast<size_t>(std::min<u64>(n, end - offset));
                    std::memset(dst, 0, take);
                } else {
                    const Region& r = *std::prev(next);
                    const u64 k = (offset - r.start) / chunk_;
                    const u64 start = r.start + k * chunk_;
                    const u32 size = static_cast<u32>(std::min<u64>(chunk_, r.start + r.size - start));
                    const BlockCache::Block* block = group(r.group + static_cast<u32>(k), start, size, error);
                    if (!block) return false;
                    take = static_cast<size_t>(std::min<u64>(n, start + size - offset));
                    std::memcpy(dst, block->data.data() + (offset - start), take);
                }
            }
            dst += take;
            offset += take;
            n -= take;
        }
        return true;
    }

private:
    // The decoded data of a group that covers `size` bytes from disc offset `start`.
    const BlockCache::Block* group(u32 index, u64 start, u32 size, std::string& error) {
        BlockCache::Block* hit = cache_.find(index);
        if (hit && hit->data.size() == size) return hit;
        if (hit) hit->index = ~0ull;  // cannot happen (open_wia gives every group one area); decode again
        BlockCache::Block& b = hit ? *hit : cache_.take();
        auto damaged = [&](const char* what) {
            error = damaged_message(*file_, rvz_ ? "RVZ" : "WIA", "block " + std::to_string(index) + " " + what);
            return nullptr;
        };
        auto unreadable = [&] {
            error = unreadable_message(*file_);
            return nullptr;
        };
        const Group& g = groups_[index];
        const u32 stored = rvz_ ? g.size & 0x7FFFFFFF : g.size;
        const bool compressed = (rvz_ ? (g.size >> 31) != 0 : true) && method_ != kNone;
        b.data.resize(size);
        if (stored == 0) {
            std::memset(b.data.data(), 0, size);  // all zeros
        } else {
            const u32 want = g.packed ? g.packed : size;
            if (g.packed) packed_.resize(want);
            u8* body = g.packed ? packed_.data() : b.data.data();
            const u64 at = u64{g.offset4} * 4;
            if (compressed) {
                stored_.resize(stored);
                if (!file_->read(at, stored_.data(), stored)) return unreadable();
                if (!decoder_.decode(stored_.data(), stored, body, want)) return damaged("cannot be decompressed");
            } else {
                if (stored < want) return damaged("is shorter than its table says");
                if (!file_->read(at, body, want)) return unreadable();
            }
            if (g.packed && !unpack(packed_.data(), want, b.data.data(), size, start))
                return damaged("cannot be unpacked");
        }
        b.index = index;
        return &b;
    }

    // RVZ packing: runs of {u32 size, data} or, with bit 31 of size set, {u32 size, 68-byte seed}
    // for pseudo-random padding.
    bool unpack(const u8* src, size_t n, u8* dst, size_t size, u64 start) {
        size_t p = 0, out = 0;
        while (p < n) {
            if (n - p < 4) return false;
            u32 length = get_be32(src + p);
            p += 4;
            const bool junk = (length & 0x80000000u) != 0;
            length &= 0x7FFFFFFF;
            if (length > size - out) return false;
            if (junk) {
                if (n - p < kSeedSize) return false;
                junk_.generate(src + p, start + out, dst + out, length);
                p += kSeedSize;
            } else {
                if (length > n - p) return false;
                std::memcpy(dst + out, src + p, length);
                p += length;
            }
            out += length;
        }
        return out == size;
    }

    std::unique_ptr<File> file_;
    bool rvz_;
    u32 method_;
    u32 chunk_;
    u8 head_[kDiscHeadSize];
    std::vector<Region> regions_;  // sorted by start, not overlapping
    std::vector<Group> groups_;
    Decoder decoder_;
    BlockCache cache_;
    Junk junk_;
    std::vector<u8> stored_, packed_;
};

}  // namespace

std::unique_ptr<Reader> open_wia(std::unique_ptr<File> file, bool rvz, OpenFailure& failure) {
    const std::string container = rvz ? "RVZ" : "WIA";
    auto fail = [&](Kind kind, std::string message) {
        failure.kind = kind;
        failure.message = std::move(message);
        return nullptr;
    };
    auto incomplete = [&] { return fail(Kind::Unreadable, incomplete_message(*file)); };
    auto damaged = [&](const char* what) { return fail(Kind::Unreadable, damaged_message(*file, container, what)); };
    auto convert = [&](const std::string& why) {
        return fail(Kind::Unsupported, file->name() + " " + why +
                                           "\n\nConvert it to ISO in Dolphin (right-click the game, Convert File..., "
                                           "Format: ISO, Convert), then choose the .iso file.");
    };

    // wia_file_head_t
    u8 head[kHeadSize];
    if (!file->read(0, head, sizeof(head))) return incomplete();
    if (!sha1_matches(head, 0x34, head + 0x34)) return damaged("its header does not match its checksum");
    const u32 version = get_be32(head + 4);
    const u32 compatible = get_be32(head + 8);
    const u32 discStructSize = get_be32(head + 0xC);
    const u64 discSize = get_be64(head + 0x24);
    const u64 fileSize = get_be64(head + 0x2C);
    if (compatible > (rvz ? kRvzCompatibleMax : kWiaCompatibleMax))
        return convert("uses a newer " + container + " format version than MMXCM_PC can read.");
    if (rvz && version < kRvzVersionMin)
        return convert("was made by a test version of Dolphin with an early RVZ format that MMXCM_PC cannot read.");
    if (file->size() < fileSize) return incomplete();
    if (discStructSize < kDiscStructMin || discStructSize > kDiscStructMax) return damaged("invalid header size");
    if (kHeadSize + discStructSize > file->size()) return incomplete();

    // wia_disc_t (a shorter one reads as if the missing bytes were zero)
    std::vector<u8> disc(std::max(discStructSize, kDiscStructSize));
    if (!file->read(kHeadSize, disc.data(), discStructSize)) return incomplete();
    if (!sha1_matches(disc.data(), discStructSize, head + 0x10))
        return damaged("its disc header does not match its checksum");
    const u8* d = disc.data();
    const u32 discType = get_be32(d);
    const u32 method = get_be32(d + 4);
    const u32 chunk = get_be32(d + 0xC);
    const u8* discHead = d + 0x10;
    const u32 partitions = get_be32(d + 0x90);
    const u8* partitionHash = d + 0xA0;
    const u32 regionCount = get_be32(d + 0xB4);
    const u64 regionOffset = get_be64(d + 0xB8);
    const u32 regionBytes = get_be32(d + 0xC0);
    const u32 groupCount = get_be32(d + 0xC4);
    const u64 groupOffset = get_be64(d + 0xC8);
    const u32 groupBytes = get_be32(d + 0xD0);
    const u8* props = d + 0xD5;

    if (discType == 2)
        return fail(Kind::NotGameCube, file->name() + " is a Wii disc image (" + container +
                                           "). MMXCM_PC needs the GameCube disc of Mega Man X Command Mission, PAL "
                                           "release (GXRP08).");
    if (discType != 1)
        return fail(Kind::NotGameCube,
                    file->name() + " is a " + container + " file, but not of a GameCube disc image.");
    const bool methodKnown = rvz ? (method == kNone || (method >= kBzip2 && method <= kZstd)) : method <= kLzma2;
    if (!methodKnown)
        return convert("uses a compression method (" + std::to_string(method) + ") that MMXCM_PC cannot read.");
    if ((method == kLzma && props[0] >= 9 * 5 * 5) || (method == kLzma2 && props[0] > 40))
        return damaged("invalid compression settings");
    // WIA: multiples of 2 MiB; RVZ also powers of two from 32 KiB
    const bool chunkValid = chunk % 0x200000 == 0 ? chunk != 0
                                                  : rvz && chunk >= 0x8000 && (chunk & (chunk - 1)) == 0;
    if (!chunkValid || chunk > kMaxChunk) return damaged("invalid block size");
    if (discSize == 0 || discSize > kMaxDiscSize) return damaged("invalid disc size");

    // GameCube discs have no partitions; the (empty) partition table still has its checksum
    if (partitions != 0) return damaged("a partition table on a GameCube disc");
    if (!sha1_matches(nullptr, 0, partitionHash)) return damaged("its partition table does not match its checksum");

    // the two tables
    if (regionCount == 0 || regionCount > kMaxRegions || groupCount > kMaxGroups) return damaged("invalid table sizes");
    Decoder decoder(method, props);
    auto read_table = [&](u64 offset, u32 bytes, std::vector<u8>& table) {
        if (bytes > kMaxTable || offset > file->size() || bytes > file->size() - offset) return false;
        std::vector<u8> stored(bytes);
        return file->read(offset, stored.data(), bytes) &&
               decoder.decode(stored.data(), bytes, table.data(), table.size());
    };
    std::vector<u8> regionTable(size_t{regionCount} * 24);
    if (!read_table(regionOffset, regionBytes, regionTable)) return damaged("its table of disc areas cannot be read");
    const size_t groupEntry = rvz ? 12 : 8;
    std::vector<u8> groupTable(size_t{groupCount} * groupEntry);
    if (groupCount && !read_table(groupOffset, groupBytes, groupTable))
        return damaged("its block table cannot be read");

    std::vector<Region> regions;
    std::vector<bool> groupUsed(groupCount);  // every group belongs to one area only (the cache relies on it)
    for (u32 i = 0; i < regionCount; ++i) {
        const u8* e = &regionTable[size_t{i} * 24];
        const u64 offset = get_be64(e), size = get_be64(e + 8);
        const u32 first = get_be32(e + 16), count = get_be32(e + 20);
        if (offset > discSize || size > discSize - offset) return damaged("a disc area lies past the end of the disc");
        Region r;
        r.start = offset & ~u64{0x7FFF};  // the first area starts at 0x80 but holds the whole first chunk
        r.size = size + (offset - r.start);
        r.group = first;
        if (u64{count} != (r.size + chunk - 1) / chunk || first > groupCount || count > groupCount - first)
            return damaged("its table of disc areas is invalid");
        for (u32 j = first; j < first + count; ++j) {
            if (groupUsed[j]) return damaged("its table of disc areas is invalid");
            groupUsed[j] = true;
        }
        if (r.size) regions.push_back(r);
    }
    std::sort(regions.begin(), regions.end(), [](const Region& a, const Region& b) { return a.start < b.start; });
    for (size_t i = 1; i < regions.size(); ++i)
        if (regions[i].start < regions[i - 1].start + regions[i - 1].size) return damaged("its disc areas overlap");

    // every group lies inside the file; sizes stay within reason for this 32-bit program
    const u64 limit = u64{chunk} * 4 + (1u << 20);
    std::vector<Group> groups(groupCount);
    for (u32 i = 0; i < groupCount; ++i) {
        const u8* e = &groupTable[size_t{i} * groupEntry];
        Group& g = groups[i];
        g.offset4 = get_be32(e);
        g.size = get_be32(e + 4);
        g.packed = rvz ? get_be32(e + 8) : 0;
        const u32 stored = rvz ? g.size & 0x7FFFFFFF : g.size;
        if (stored > limit || g.packed > limit) return damaged("its block table is invalid");
        if (stored && u64{g.offset4} * 4 + stored > file->size())
            return damaged("a block lies past the end of the file");
    }
    return std::make_unique<WiaReader>(std::move(file), rvz, method, props, chunk, discSize, discHead,
                                       std::move(regions), std::move(groups));
}

}  // namespace disc::detail
