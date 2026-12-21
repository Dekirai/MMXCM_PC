#include "platform/png.h"

#include <zlib.h>

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <exception>
#include <fstream>
#include <string>
#include <utility>
#include <vector>

#include <emmintrin.h>

namespace {
u32 crc_table[256];
bool crc_ready = false;

u32 crc(const u8* p, size_t n, u32 c = 0xFFFFFFFFu) {
    if (!crc_ready) {
        for (u32 i = 0; i < 256; ++i) {
            u32 v = i;
            for (int k = 0; k < 8; ++k) v = (v & 1) ? 0xEDB88320u ^ (v >> 1) : v >> 1;
            crc_table[i] = v;
        }
        crc_ready = true;
    }
    for (size_t i = 0; i < n; ++i) c = crc_table[(c ^ p[i]) & 0xFF] ^ (c >> 8);
    return c;
}

void put32(std::vector<u8>& o, u32 v) {
    o.push_back(static_cast<u8>(v >> 24));
    o.push_back(static_cast<u8>(v >> 16));
    o.push_back(static_cast<u8>(v >> 8));
    o.push_back(static_cast<u8>(v));
}

void chunk(std::vector<u8>& out, const char* type, const std::vector<u8>& data) {
    put32(out, static_cast<u32>(data.size()));
    size_t start = out.size();
    out.insert(out.end(), type, type + 4);
    out.insert(out.end(), data.begin(), data.end());
    put32(out, crc(&out[start], out.size() - start) ^ 0xFFFFFFFFu);
}

std::vector<u8> encode(const u8* rgba, int width, int height) {
    std::vector<u8> raw;
    raw.reserve(static_cast<size_t>(height) * (width * 4 + 1));
    for (int y = 0; y < height; ++y) {
        raw.push_back(0);
        raw.insert(raw.end(), rgba + static_cast<size_t>(y) * width * 4, rgba + static_cast<size_t>(y + 1) * width * 4);
    }
    std::vector<u8> z = {0x78, 0x01};
    size_t pos = 0;
    while (pos < raw.size() || raw.empty()) {
        size_t n = raw.size() - pos;
        if (n > 65535) n = 65535;
        bool last = pos + n >= raw.size();
        z.push_back(last ? 1 : 0);
        z.push_back(static_cast<u8>(n));
        z.push_back(static_cast<u8>(n >> 8));
        z.push_back(static_cast<u8>(~n));
        z.push_back(static_cast<u8>(~n >> 8));
        z.insert(z.end(), raw.begin() + static_cast<long>(pos), raw.begin() + static_cast<long>(pos + n));
        pos += n;
        if (raw.empty()) break;
    }
    u32 a = 1, b = 0;
    for (u8 c : raw) {
        a = (a + c) % 65521;
        b = (b + a) % 65521;
    }
    put32(z, (b << 16) | a);
    std::vector<u8> out = {0x89, 'P', 'N', 'G', '\r', '\n', 0x1A, '\n'};
    std::vector<u8> ihdr;
    put32(ihdr, static_cast<u32>(width));
    put32(ihdr, static_cast<u32>(height));
    ihdr.insert(ihdr.end(), {8, 6, 0, 0, 0});
    chunk(out, "IHDR", ihdr);
    chunk(out, "IDAT", z);
    chunk(out, "IEND", {});
    return out;
}
}  // namespace

bool png_write_rgba(const std::string& path, const u8* rgba, int width, int height) {
    const std::vector<u8> out = encode(rgba, width, height);
    FILE* f = std::fopen(path.c_str(), "wb");
    if (!f) return false;
    std::fwrite(out.data(), 1, out.size(), f);
    std::fclose(f);
    return true;
}

bool png_write_rgba(const std::filesystem::path& path, const u8* rgba, int width, int height) {
    // (a wide path on Windows: folder names outside the ANSI code page work)
    const std::vector<u8> out = encode(rgba, width, height);
    std::ofstream f(path, std::ios::binary | std::ios::trunc);
    if (!f) return false;
    f.write(reinterpret_cast<const char*>(out.data()), static_cast<std::streamsize>(out.size()));
    f.close();
    return !f.fail();
}

// ---------------------------------------------------------------- compressed writing, reading

namespace {

std::vector<u8> filtered_rows(const u8* rgba, int width, int height) {
    std::vector<u8> raw;
    raw.reserve(static_cast<size_t>(height) * (width * 4 + 1));
    for (int y = 0; y < height; ++y) {
        raw.push_back(0);
        raw.insert(raw.end(), rgba + static_cast<size_t>(y) * width * 4, rgba + static_cast<size_t>(y + 1) * width * 4);
    }
    return raw;
}

bool write_file(const std::filesystem::path& path, const std::vector<u8>& out) {
    std::ofstream f(path, std::ios::binary | std::ios::trunc);
    if (!f) return false;
    f.write(reinterpret_cast<const char*>(out.data()), static_cast<std::streamsize>(out.size()));
    f.close();
    return !f.fail();
}

u32 get32(const u8* p) {
    return (static_cast<u32>(p[0]) << 24) | (static_cast<u32>(p[1]) << 16) | (static_cast<u32>(p[2]) << 8) | p[3];
}

int paeth(int a, int b, int c) {
    const int p = a + b - c, pa = std::abs(p - a), pb = std::abs(p - b), pc = std::abs(p - c);
    if (pa <= pb && pa <= pc) return a;
    return pb <= pc ? b : c;
}

}  // namespace

bool png_write_rgba_z(const std::filesystem::path& path, const u8* rgba, int width, int height, int level) {
    const std::vector<u8> raw = filtered_rows(rgba, width, height);
    uLongf size = compressBound(static_cast<uLong>(raw.size()));
    std::vector<u8> z(size);
    if (compress2(z.data(), &size, raw.data(), static_cast<uLong>(raw.size()), std::clamp(level, 1, 9)) != Z_OK)
        return false;
    z.resize(size);
    std::vector<u8> out = {0x89, 'P', 'N', 'G', '\r', '\n', 0x1A, '\n'};
    std::vector<u8> ihdr;
    put32(ihdr, static_cast<u32>(width));
    put32(ihdr, static_cast<u32>(height));
    ihdr.insert(ihdr.end(), {8, 6, 0, 0, 0});
    chunk(out, "IHDR", ihdr);
    chunk(out, "IDAT", z);
    chunk(out, "IEND", {});
    return write_file(path, out);
}

namespace {

// The largest image png_read_rgba decodes: 64 megapixels (256 MB as RGBA8).
constexpr u64 kMaxPixels = 8192ull * 8192ull;

// The row filters undone, one row at a time: p the row's bytes (without the filter byte), prev the
// row before (zeros above the first one). Both have a few spare bytes at their end.
int load_px(const u8* p) {
    int v;
    std::memcpy(&v, p, 4);
    return v;
}

// Sub, Average and Paeth for pixels of 3 or 4 bytes, a pixel at a time.
template <size_t Bpp>
void unfilter_px(u8* p, const u8* prev, size_t stride, int filter) {
    const __m128i zero = _mm_setzero_si128();
    __m128i a = zero;
    const auto store = [](u8* to, __m128i v) {
        const int px = _mm_cvtsi128_si32(v);
        std::memcpy(to, &px, Bpp);
    };
    if (filter == 1) {
        for (size_t i = 0; i < stride; i += Bpp) {
            a = _mm_add_epi8(a, _mm_cvtsi32_si128(load_px(p + i)));
            store(p + i, a);
        }
    } else if (filter == 3) {
        const __m128i one = _mm_set1_epi8(1);
        for (size_t i = 0; i < stride; i += Bpp) {
            const __m128i b = _mm_cvtsi32_si128(load_px(prev + i));
            // (_mm_avg_epu8 rounds up, the filter down)
            const __m128i avg = _mm_sub_epi8(_mm_avg_epu8(a, b), _mm_and_si128(_mm_xor_si128(a, b), one));
            a = _mm_add_epi8(avg, _mm_cvtsi32_si128(load_px(p + i)));
            store(p + i, a);
        }
    } else {
        const auto abs16 = [zero](__m128i v) { return _mm_max_epi16(v, _mm_sub_epi16(zero, v)); };
        const auto pick = [](__m128i mask, __m128i yes, __m128i no) {
            return _mm_or_si128(_mm_and_si128(mask, yes), _mm_andnot_si128(mask, no));
        };
        __m128i c = zero;
        for (size_t i = 0; i < stride; i += Bpp) {
            const __m128i b = _mm_unpacklo_epi8(_mm_cvtsi32_si128(load_px(prev + i)), zero);
            const __m128i da = _mm_sub_epi16(b, c), db = _mm_sub_epi16(a, c);
            const __m128i pa = abs16(da), pb = abs16(db), pc = abs16(_mm_add_epi16(da, db));
            const __m128i least = _mm_min_epi16(pc, _mm_min_epi16(pa, pb));
            const __m128i nearest = pick(_mm_cmpeq_epi16(least, pa), a, pick(_mm_cmpeq_epi16(least, pb), b, c));
            a = _mm_add_epi8(_mm_unpacklo_epi8(_mm_cvtsi32_si128(load_px(p + i)), zero), nearest);
            c = b;
            store(p + i, _mm_packus_epi16(a, a));
        }
    }
}

void unfilter(u8* p, const u8* prev, size_t stride, size_t bpp, int filter) {
    if (filter == 0) return;
    if (filter == 2) {
        size_t i = 0;
        for (; i + 16 <= stride; i += 16)
            _mm_storeu_si128(reinterpret_cast<__m128i*>(p + i),
                             _mm_add_epi8(_mm_loadu_si128(reinterpret_cast<const __m128i*>(p + i)),
                                          _mm_loadu_si128(reinterpret_cast<const __m128i*>(prev + i))));
        for (; i < stride; ++i) p[i] = static_cast<u8>(p[i] + prev[i]);
        return;
    }
    if (bpp == 4) return unfilter_px<4>(p, prev, stride, filter);
    if (bpp == 3) return unfilter_px<3>(p, prev, stride, filter);
    for (size_t i = 0; i < stride; ++i) {
        const int a = i >= bpp ? p[i - bpp] : 0, b = prev[i], c = i >= bpp ? prev[i - bpp] : 0;
        p[i] = static_cast<u8>(p[i] + (filter == 1 ? a : filter == 3 ? (a + b) >> 1 : paeth(a, b, c)));
    }
}

// The image data of a PNG (the zlib stream over all of its IDAT chunks) inflated piece by piece.
class IdatStream {
public:
    explicit IdatStream(std::vector<std::pair<const u8*, u32>> parts) : parts_(std::move(parts)) {
        ok_ = inflateInit(&zs_) == Z_OK;
    }
    ~IdatStream() { inflateEnd(&zs_); }
    IdatStream(const IdatStream&) = delete;
    IdatStream& operator=(const IdatStream&) = delete;
    bool ok() const { return ok_; }
    // The next n bytes (false: damaged, or the data ends before).
    bool read(u8* out, size_t n) {
        zs_.next_out = out;
        zs_.avail_out = static_cast<uInt>(n);
        while (zs_.avail_out != 0 && !ended_) {
            if (!input()) return false;
            step();
            if (bad_ || full_) return false;
        }
        return zs_.avail_out == 0;
    }
    // After the last row: the end of the stream with its checksum. Data that is cut off there, or
    // more image data than the rows need, is no error.
    bool finish() {
        while (!ended_ && !full_ && input()) {
            step();
            if (bad_) return false;
        }
        return true;
    }

private:
    bool input() {
        while (zs_.avail_in == 0) {
            if (next_ == parts_.size()) return false;
            zs_.next_in = const_cast<u8*>(parts_[next_].first);
            zs_.avail_in = parts_[next_].second;
            ++next_;
        }
        return true;
    }
    void step() {
        const int rc = inflate(&zs_, Z_NO_FLUSH);
        if (rc == Z_STREAM_END) ended_ = true;
        else if (rc == Z_BUF_ERROR) full_ = true;  // (no progress without room for more output)
        else if (rc != Z_OK) bad_ = true;
    }
    std::vector<std::pair<const u8*, u32>> parts_;
    size_t next_ = 0;
    z_stream zs_{};
    bool ok_ = false, ended_ = false, full_ = false, bad_ = false;
};

bool read_rgba(const std::filesystem::path& path, std::vector<u32>& rgba, int& width, int& height,
               std::string& error) {
    std::ifstream f(path, std::ios::binary | std::ios::ate);
    if (!f) {
        error = "cannot open the file";
        return false;
    }
    const std::streamoff size = f.tellg();
    std::vector<u8> file(size > 0 ? static_cast<size_t>(size) : 0);
    f.seekg(0);
    f.read(reinterpret_cast<char*>(file.data()), static_cast<std::streamsize>(file.size()));
    file.resize(static_cast<size_t>(std::max<std::streamsize>(f.gcount(), 0)));
    f.close();
    static const u8 kSig[8] = {0x89, 'P', 'N', 'G', '\r', '\n', 0x1A, '\n'};
    if (file.size() < 8 || std::memcmp(file.data(), kSig, 8) != 0) {
        error = "not a PNG file";
        return false;
    }
    u32 w = 0, h = 0;
    int depth = 0, type = -1, interlace = 0;
    std::vector<u8> palette, trns;
    std::vector<std::pair<const u8*, u32>> idat;  // the image data's parts in `file`
    for (size_t pos = 8; pos + 12 <= file.size();) {
        const u32 len = get32(&file[pos]);
        if (len > file.size() - pos - 12) {
            error = "truncated chunk";
            return false;
        }
        const u8* type4 = &file[pos + 4];
        const u8* data = &file[pos + 8];
        if (std::memcmp(type4, "IHDR", 4) == 0 && len >= 13) {
            w = get32(data);
            h = get32(data + 4);
            depth = data[8];
            type = data[9];
            interlace = data[12];
        } else if (std::memcmp(type4, "PLTE", 4) == 0) {
            palette.assign(data, data + len);
        } else if (std::memcmp(type4, "tRNS", 4) == 0) {
            trns.assign(data, data + len);
        } else if (std::memcmp(type4, "IDAT", 4) == 0) {
            idat.emplace_back(data, len);
        } else if (std::memcmp(type4, "IEND", 4) == 0) {
            break;
        }
        pos += 12 + len;
    }
    const int channels = type == 0 ? 1 : type == 2 ? 3 : type == 3 ? 1 : type == 4 ? 2 : type == 6 ? 4 : 0;
    const bool depthOk = type == 0   ? (depth == 1 || depth == 2 || depth == 4 || depth == 8 || depth == 16)
                         : type == 3 ? (depth == 1 || depth == 2 || depth == 4 || depth == 8)
                                     : (depth == 8 || depth == 16);
    if (!channels || !depthOk || w == 0 || h == 0 || w > 16384 || h > 16384) {
        error = "unsupported PNG kind (colour type " + std::to_string(type) + ", depth " + std::to_string(depth) + ")";
        return false;
    }
    if (static_cast<u64>(w) * h > kMaxPixels) {
        error = "image too large (" + std::to_string(w) + "x" + std::to_string(h) + ", at most 64 megapixels)";
        return false;
    }
    if (interlace != 0) {
        error = "interlaced PNGs are not supported";
        return false;
    }
    const size_t bitsPerPixel = static_cast<size_t>(channels) * depth;
    const size_t stride = (w * bitsPerPixel + 7) / 8;
    const size_t bpp = std::max<size_t>(1, bitsPerPixel / 8);  // the filters' byte distance
    IdatStream image(std::move(idat));
    if (!image.ok()) {
        error = "zlib error";
        return false;
    }
    std::vector<u32> pixels(static_cast<size_t>(w) * h);
    // inflated in blocks of whole rows of about 256 KB (they stay in the processor's cache): the row
    // filters undone in place, the pixels written out
    constexpr size_t kSpare = 16;
    const size_t blockRows = std::clamp<size_t>((256u << 10) / (stride + 1), 1, h);
    std::vector<u8> block(blockRows * (stride + 1) + kSpare), above(stride + kSpare);
    // the full sample of channel ch of pixel x (tRNS colour keys compare these)
    const auto full = [&](const u8* p, u32 x, int ch) -> u32 {
        if (depth == 16) return (static_cast<u32>(p[(x * channels + ch) * 2]) << 8) | p[(x * channels + ch) * 2 + 1];
        if (depth == 8) return p[x * channels + ch];
        const u32 bit = x * depth;  // (one channel: gray or palette)
        return (p[bit >> 3] >> (8 - depth - (bit & 7))) & ((1u << depth) - 1);
    };
    // ... as 8 bits (the high byte of 16-bit samples, smaller gray depths scaled up)
    const auto sample = [&](const u8* p, u32 x, int ch) -> u32 {
        const u32 v = full(p, x, ch);
        if (depth == 16) return v >> 8;
        if (depth == 8 || type == 3) return v;
        return v * 255 / ((1u << depth) - 1);
    };
    const auto key = [&](int i) { return (static_cast<u32>(trns[2 * i]) << 8) | trns[2 * i + 1]; };
    const auto convert = [&](const u8* p, u8* o) {
        if (type == 6 && depth == 8) {
            std::memcpy(o, p, static_cast<size_t>(w) * 4);
            return;
        }
        if (type == 2 && depth == 8 && trns.size() < 6) {
            for (u32 x = 0; x < w; ++x, p += 3, o += 4) {
                o[0] = p[0];
                o[1] = p[1];
                o[2] = p[2];
                o[3] = 255;
            }
            return;
        }
        for (u32 x = 0; x < w; ++x, o += 4) {
            switch (type) {
            case 0:
                o[0] = o[1] = o[2] = static_cast<u8>(sample(p, x, 0));
                o[3] = trns.size() >= 2 && full(p, x, 0) == key(0) ? 0 : 255;
                break;
            case 2:
                for (int c = 0; c < 3; ++c) o[c] = static_cast<u8>(sample(p, x, c));
                o[3] = trns.size() >= 6 && full(p, x, 0) == key(0) && full(p, x, 1) == key(1) && full(p, x, 2) == key(2)
                           ? 0
                           : 255;
                break;
            case 3: {
                const u32 i = sample(p, x, 0);
                if (i * 3 + 2 < palette.size()) {
                    o[0] = palette[i * 3];
                    o[1] = palette[i * 3 + 1];
                    o[2] = palette[i * 3 + 2];
                }
                o[3] = i < trns.size() ? trns[i] : 255;
                break;
            }
            case 4:
                o[0] = o[1] = o[2] = static_cast<u8>(sample(p, x, 0));
                o[3] = static_cast<u8>(sample(p, x, 1));
                break;
            default:
                for (int c = 0; c < 4; ++c) o[c] = static_cast<u8>(sample(p, x, c));
                break;
            }
        }
    };
    for (size_t y = 0; y < h;) {
        const size_t rows = std::min<size_t>(blockRows, h - y);
        if (!image.read(block.data(), rows * (stride + 1))) {
            error = "damaged image data";
            return false;
        }
        const u8* prev = above.data();
        for (size_t i = 0; i < rows; ++i, ++y) {
            u8* row = &block[i * (stride + 1)];
            if (row[0] > 4) {
                error = "bad row filter";
                return false;
            }
            unfilter(row + 1, prev, stride, bpp, row[0]);
            convert(row + 1, reinterpret_cast<u8*>(pixels.data() + y * w));
            prev = row + 1;
        }
        std::memcpy(above.data(), prev, stride);
    }
    if (!image.finish()) {
        error = "damaged image data";
        return false;
    }
    rgba = std::move(pixels);
    width = static_cast<int>(w);
    height = static_cast<int>(h);
    return true;
}

}  // namespace

bool png_read_rgba(const std::filesystem::path& path, std::vector<u32>& rgba, int& width, int& height,
                   std::string& error, bool* noMemory) {
    if (noMemory) *noMemory = false;
    try {
        return read_rgba(path, rgba, width, height, error);
    } catch (const std::exception& e) {  // (an allocation: a file too large for the address space)
        std::vector<u32>().swap(rgba);
        error = std::string("cannot be read (") + e.what() + ")";
        if (noMemory) *noMemory = true;
        return false;
    }
}

bool png_read_size(const std::filesystem::path& path, u32& width, u32& height) {
    std::ifstream f(path, std::ios::binary);
    u8 head[24] = {};
    if (!f.read(reinterpret_cast<char*>(head), sizeof(head)) || std::memcmp(head + 12, "IHDR", 4) != 0) return false;
    width = get32(head + 16);
    height = get32(head + 20);
    return true;
}
