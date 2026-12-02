#include "platform/png.h"

#include <zlib.h>

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <exception>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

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

// The largest image png_read_rgba decodes: 64 megapixels (256 MB as RGBA8). Its decoding needs up
// to three times that at once in a 32-bit process.
constexpr u64 kMaxPixels = 8192ull * 8192ull;

bool read_rgba(const std::filesystem::path& path, std::vector<u32>& rgba, int& width, int& height,
               std::string& error) {
    std::ifstream f(path, std::ios::binary);
    if (!f) {
        error = "cannot open the file";
        return false;
    }
    std::vector<u8> file((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
    static const u8 kSig[8] = {0x89, 'P', 'N', 'G', '\r', '\n', 0x1A, '\n'};
    if (file.size() < 8 || std::memcmp(file.data(), kSig, 8) != 0) {
        error = "not a PNG file";
        return false;
    }
    u32 w = 0, h = 0;
    int depth = 0, type = -1, interlace = 0;
    std::vector<u8> idat, palette, trns;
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
            idat.insert(idat.end(), data, data + len);
        } else if (std::memcmp(type4, "IEND", 4) == 0) {
            break;
        }
        pos += 12 + len;
    }
    std::vector<u8>().swap(file);  // (the chunks are copied out: less memory at once)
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
    std::vector<u8> raw((stride + 1) * h);
    z_stream zs{};
    if (inflateInit(&zs) != Z_OK) {
        error = "zlib error";
        return false;
    }
    zs.next_in = idat.data();
    zs.avail_in = static_cast<uInt>(idat.size());
    zs.next_out = raw.data();
    zs.avail_out = static_cast<uInt>(raw.size());
    const int rc = inflate(&zs, Z_FINISH);
    inflateEnd(&zs);
    std::vector<u8>().swap(idat);
    if ((rc != Z_STREAM_END && rc != Z_BUF_ERROR) || zs.avail_out != 0) {
        error = "damaged image data";
        return false;
    }
    // undo the row filters in place
    for (u32 y = 0; y < h; ++y) {
        u8* row = &raw[y * (stride + 1)];
        const u8* prev = y ? &raw[(y - 1) * (stride + 1) + 1] : nullptr;
        u8* p = row + 1;
        const int filter = row[0];
        if (filter > 4) {
            error = "bad row filter";
            return false;
        }
        for (size_t i = 0; i < stride; ++i) {
            const int a = i >= bpp ? p[i - bpp] : 0, b = prev ? prev[i] : 0, c = prev && i >= bpp ? prev[i - bpp] : 0;
            switch (filter) {
            case 1: p[i] = static_cast<u8>(p[i] + a); break;
            case 2: p[i] = static_cast<u8>(p[i] + b); break;
            case 3: p[i] = static_cast<u8>(p[i] + ((a + b) >> 1)); break;
            case 4: p[i] = static_cast<u8>(p[i] + paeth(a, b, c)); break;
            default: break;
            }
        }
    }
    rgba.assign(static_cast<size_t>(w) * h, 0);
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
    for (u32 y = 0; y < h; ++y) {
        const u8* p = &raw[y * (stride + 1) + 1];
        u8* o = reinterpret_cast<u8*>(rgba.data() + static_cast<size_t>(y) * w);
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
    }
    width = static_cast<int>(w);
    height = static_cast<int>(h);
    return true;
}

}  // namespace

bool png_read_rgba(const std::filesystem::path& path, std::vector<u32>& rgba, int& width, int& height,
                   std::string& error) {
    try {
        return read_rgba(path, rgba, width, height, error);
    } catch (const std::exception& e) {  // (an allocation: a file too large for the address space)
        std::vector<u32>().swap(rgba);
        error = std::string("cannot be read (") + e.what() + ")";
        return false;
    }
}
