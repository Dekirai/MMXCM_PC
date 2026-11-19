// GCZ disc images (Dolphin's older compressed format; also .nkit.gcz): the disc is split into
// blocks of equal size, each stored as a zlib stream or, where that does not save space, as is.
// All header fields are little-endian.
//   0x00 u32 magic 0xB10BC001, 0x04 u32 type (0 GameCube, 1 Wii), 0x08 u64 size of the block data,
//   0x10 u64 disc size, 0x18 u32 block size, 0x1C u32 block count,
//   0x20 u64 block offset[count] (bit 63: stored as is; relative to the block data),
//   then u32 Adler-32 of each stored block[count], then the block data.
#include "platform/disc_reader.h"

#include <zlib.h>

#include <algorithm>
#include <cstring>
#include <utility>

namespace disc::detail {
namespace {

constexpr u64 kStoredFlag = 1ull << 63;
constexpr u32 kMaxBlockSize = 64u << 20;
constexpr u32 kMaxBlocks = 1u << 22;
constexpr u64 kMaxDiscSize = 16ull << 30;

class GczReader final : public Reader {
public:
    GczReader(std::unique_ptr<File> file, u64 discSize, u32 blockSize, u64 dataStart, u64 dataSize,
              std::vector<u64> blocks, std::vector<u32> hashes)
        : file_(std::move(file)), blockSize_(blockSize), dataStart_(dataStart), dataSize_(dataSize),
          blocks_(std::move(blocks)), hashes_(std::move(hashes)),
          cache_(std::clamp<size_t>((8u << 20) / blockSize, 2, 4)) {
        size_ = discSize;
        format_ = "GCZ";
    }

protected:
    bool read_raw(u64 offset, u8* dst, size_t n, std::string& error) override {
        while (n > 0) {
            const u64 index = offset / blockSize_;
            const BlockCache::Block* block = this->block(static_cast<u32>(index), error);
            if (!block) return false;
            const size_t at = static_cast<size_t>(offset - index * blockSize_);
            const size_t take = std::min(n, block->data.size() - at);
            std::memcpy(dst, block->data.data() + at, take);
            dst += take;
            offset += take;
            n -= take;
        }
        return true;
    }

private:
    const BlockCache::Block* block(u32 index, std::string& error) {
        if (BlockCache::Block* hit = cache_.find(index)) return hit;
        BlockCache::Block& b = cache_.take();
        auto damaged = [&](const char* what) {
            error = damaged_message(*file_, "GCZ", "block " + std::to_string(index) + " " + what);
            return nullptr;
        };
        // bytes of the disc in this block (the last one may be shorter)
        const u64 want = std::min<u64>(blockSize_, size_ - u64{index} * blockSize_);
        const u64 start = blocks_[index] & ~kStoredFlag;
        const u64 end = index + 1 < blocks_.size() ? blocks_[index + 1] & ~kStoredFlag : dataSize_;
        const size_t stored = static_cast<size_t>(end - start);  // checked when the file was opened
        stored_.resize(stored);
        if (!file_->read(dataStart_ + start, stored_.data(), stored)) {
            error = unreadable_message(*file_);
            return nullptr;
        }
        if (adler32(adler32(0, nullptr, 0), stored_.data(), static_cast<uInt>(stored)) != hashes_[index])
            return damaged("does not match its checksum");
        b.data.resize(blockSize_);
        if (blocks_[index] & kStoredFlag) {
            if (stored < want || stored > blockSize_) return damaged("has the wrong size");
            std::memcpy(b.data.data(), stored_.data(), stored);
        } else {
            uLongf got = blockSize_;
            if (uncompress(b.data.data(), &got, stored_.data(), static_cast<uLong>(stored)) != Z_OK ||
                (got != blockSize_ && got != want))
                return damaged("cannot be decompressed");
        }
        b.data.resize(static_cast<size_t>(want));
        b.index = index;
        return &b;
    }

    std::unique_ptr<File> file_;
    u32 blockSize_;
    u64 dataStart_, dataSize_;
    std::vector<u64> blocks_;
    std::vector<u32> hashes_;
    BlockCache cache_;
    std::vector<u8> stored_;
};

}  // namespace

std::unique_ptr<Reader> open_gcz(std::unique_ptr<File> file, OpenFailure& failure) {
    auto fail = [&](Kind kind, std::string message) {
        failure.kind = kind;
        failure.message = std::move(message);
        return nullptr;
    };
    auto damaged = [&](const char* what) { return fail(Kind::Unreadable, damaged_message(*file, "GCZ", what)); };
    u8 head[0x20];
    if (!file->read(0, head, sizeof(head))) return fail(Kind::Unreadable, incomplete_message(*file));
    const u32 type = get_le32(head + 4);
    const u64 dataSize = get_le64(head + 8);
    const u64 discSize = get_le64(head + 0x10);
    const u32 blockSize = get_le32(head + 0x18);
    const u32 count = get_le32(head + 0x1C);
    if (type == 1)
        return fail(Kind::NotGameCube, file->name() + " is a Wii disc image (GCZ). MMXCM_PC needs the GameCube disc of "
                                                      "Mega Man X Command Mission, PAL release (GXRP08).");
    if (type != 0) return damaged("unknown disc type in its header");
    if (blockSize == 0 || blockSize > kMaxBlockSize) return damaged("invalid block size in its header");
    if (discSize == 0 || discSize > kMaxDiscSize || count > kMaxBlocks ||
        u64{count} != (discSize + blockSize - 1) / blockSize)
        return damaged("invalid disc size or block count in its header");
    const u64 dataStart = 0x20 + u64{count} * 12;
    if (dataStart > file->size() || dataSize > file->size() - dataStart)
        return fail(Kind::Unreadable, incomplete_message(*file));

    std::vector<u8> table(static_cast<size_t>(count) * 12);
    if (!file->read(0x20, table.data(), table.size())) return fail(Kind::Unreadable, incomplete_message(*file));
    std::vector<u64> blocks(count);
    std::vector<u32> hashes(count);
    for (u32 i = 0; i < count; ++i) {
        blocks[i] = get_le64(&table[size_t{i} * 8]);
        hashes[i] = get_le32(&table[size_t{count} * 8 + size_t{i} * 4]);
    }
    // every block lies inside the block data, in order, and is not empty
    for (u32 i = 0; i < count; ++i) {
        const u64 start = blocks[i] & ~kStoredFlag;
        const u64 end = i + 1 < count ? blocks[i + 1] & ~kStoredFlag : dataSize;
        if (end <= start || end > dataSize || end - start > u64{kMaxBlockSize} + 0x10000)
            return damaged("its block table is invalid");
    }
    return std::make_unique<GczReader>(std::move(file), discSize, blockSize, dataStart, dataSize, std::move(blocks),
                                       std::move(hashes));
}

}  // namespace disc::detail
