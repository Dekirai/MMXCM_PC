#include "platform/jpeg.h"

#include <algorithm>
#include <cmath>
#include <cstring>

namespace {

constexpr u8 kZigzag[64] = {0,  1,  8,  16, 9,  2,  3,  10, 17, 24, 32, 25, 18, 11, 4,  5,
                            12, 19, 26, 33, 40, 48, 41, 34, 27, 20, 13, 6,  7,  14, 21, 28,
                            35, 42, 49, 56, 57, 50, 43, 36, 29, 22, 15, 23, 30, 37, 44, 51,
                            58, 59, 52, 45, 38, 31, 39, 46, 53, 60, 61, 54, 47, 55, 62, 63};

struct Huffman {
    bool defined = false;
    u8 vals[256] = {};
    s32 maxcode[18] = {};
    s32 valptr[17] = {};
    s32 mincode[17] = {};
    // 9-bit lookup: symbol and code length, length 0 = use the slow path
    u8 fastSym[512] = {};
    u8 fastLen[512] = {};

    void build(const u8* counts, const u8* symbols) {
        int total = 0;
        for (int i = 0; i < 16; ++i) total += counts[i];
        std::memcpy(vals, symbols, total);
        std::memset(fastLen, 0, sizeof(fastLen));
        s32 code = 0, k = 0;
        for (int len = 1; len <= 16; ++len) {
            valptr[len] = k;
            mincode[len] = code;
            for (int i = 0; i < counts[len - 1]; ++i, ++code, ++k) {
                if (len <= 9) {
                    const int shift = 9 - len;
                    for (int f = 0; f < (1 << shift); ++f) {
                        fastSym[(code << shift) | f] = vals[k];
                        fastLen[(code << shift) | f] = static_cast<u8>(len);
                    }
                }
            }
            maxcode[len] = counts[len - 1] ? code - 1 : -1;
            code <<= 1;
        }
        maxcode[17] = 0x7FFFFFFF;
        defined = true;
    }
};

struct Component {
    int id = 0, h = 1, v = 1, tq = 0, td = 0, ta = 0;
    int dcPred = 0;
    int stride = 0, rows = 0;  // plane size in pixels (MCU padded)
    std::vector<u8> plane;
};

class BitReader {
public:
    BitReader(const u8* p, const u8* end, bool unstuffed) : p_(p), end_(end), unstuffed_(unstuffed) {}

    int peek9() {
        fill(9);
        return static_cast<int>((acc_ >> (count_ - 9)) & 0x1FF);
    }
    void skip(int n) { count_ -= n; }
    int bit() {
        fill(1);
        return static_cast<int>((acc_ >> --count_) & 1);
    }
    int bits(int n) {
        if (!n) return 0;
        fill(n);
        count_ -= n;
        return static_cast<int>((acc_ >> count_) & ((1u << n) - 1));
    }
    // Restart marker: drop the partial byte and the RSTn marker.
    void restart() {
        count_ = 0;
        acc_ = 0;
        hitMarker_ = false;
        while (p_ + 1 < end_ && !(p_[0] == 0xFF && p_[1] >= 0xD0 && p_[1] <= 0xD7)) ++p_;
        if (p_ + 1 < end_) p_ += 2;
    }

private:
    void fill(int n) {
        while (count_ < n) {
            u32 byte = 0;
            if (!hitMarker_ && p_ < end_) {
                byte = *p_++;
                if (byte == 0xFF && !unstuffed_) {
                    const u8 next = p_ < end_ ? *p_ : 0xD9;
                    if (next == 0x00) {
                        ++p_;  // stuffed 0xFF
                    } else {
                        hitMarker_ = true;  // marker: feed zeros from here
                        --p_;
                        byte = 0;
                    }
                }
            }
            acc_ = (acc_ << 8) | byte;
            count_ += 8;
        }
    }

    const u8* p_;
    const u8* end_;
    u64 acc_ = 0;
    int count_ = 0;
    bool hitMarker_ = false;
    bool unstuffed_;
};

int decode_symbol(BitReader& br, const Huffman& h) {
    const int look = br.peek9();
    if (h.fastLen[look]) {
        br.skip(h.fastLen[look]);
        return h.fastSym[look];
    }
    s32 code = 0;
    for (int len = 1; len <= 16; ++len) {
        code = (code << 1) | br.bit();
        if (code <= h.maxcode[len]) return h.vals[h.valptr[len] + code - h.mincode[len]];
    }
    return 0;
}

int extend(int v, int t) { return t && v < (1 << (t - 1)) ? v - (1 << t) + 1 : v; }

// 8x8 inverse DCT (separable, floating point) with level shift and clamp.
struct Idct {
    f32 c[8][8];
    Idct() {
        for (int x = 0; x < 8; ++x)
            for (int u = 0; u < 8; ++u)
                c[x][u] = (u ? 1.0f : 1.0f / std::sqrt(2.0f)) * 0.5f *
                          static_cast<f32>(std::cos((2 * x + 1) * u * 3.14159265358979 / 16));
    }
    void run(const s32* in, u8* out, int stride) const {
        f32 tmp[64];
        for (int y = 0; y < 8; ++y)  // rows: u -> x
            for (int x = 0; x < 8; ++x) {
                f32 s = 0;
                for (int u = 0; u < 8; ++u) s += c[x][u] * static_cast<f32>(in[y * 8 + u]);
                tmp[y * 8 + x] = s;
            }
        for (int x = 0; x < 8; ++x)  // columns: v -> y
            for (int y = 0; y < 8; ++y) {
                f32 s = 0;
                for (int v = 0; v < 8; ++v) s += c[y][v] * tmp[v * 8 + x];
                const int p = static_cast<int>(std::lround(s + 128.0f));
                out[y * stride + x] = static_cast<u8>(std::clamp(p, 0, 255));
            }
    }
};
const Idct g_idct;

u16 be16(const u8* p) { return static_cast<u16>((p[0] << 8) | p[1]); }

}  // namespace

bool jpeg_decode(const u8* data, size_t size, std::vector<u8>& rgba, int& width, int& height, bool unstuffed) {
    const u8* p = data;
    const u8* end = data + size;
    if (size < 4 || p[0] != 0xFF || p[1] != 0xD8) return false;
    p += 2;
    u16 qt[4][64] = {};
    Huffman dc[4], ac[4];
    Component comps[3];
    int ncomp = 0, restartInterval = 0, hmax = 1, vmax = 1;
    width = height = 0;

    while (p + 4 <= end) {
        if (p[0] != 0xFF) {
            ++p;
            continue;
        }
        const u8 marker = p[1];
        p += 2;
        if (marker == 0xD8 || marker == 0x01 || (marker >= 0xD0 && marker <= 0xD7)) continue;
        if (marker == 0xD9) break;
        const u16 len = be16(p);
        const u8* seg = p + 2;
        const u8* segEnd = p + len;
        if (segEnd > end) return false;
        switch (marker) {
        case 0xDB:  // quantization tables
            for (const u8* q = seg; q < segEnd;) {
                const int prec = q[0] >> 4, id = q[0] & 3;
                ++q;
                for (int i = 0; i < 64; ++i) {
                    qt[id][kZigzag[i]] = prec ? be16(q) : q[0];
                    q += prec ? 2 : 1;
                }
            }
            break;
        case 0xC4:  // huffman tables
            for (const u8* q = seg; q < segEnd;) {
                const int cls = q[0] >> 4, id = q[0] & 3;
                const u8* counts = q + 1;
                int total = 0;
                for (int i = 0; i < 16; ++i) total += counts[i];
                (cls ? ac[id] : dc[id]).build(counts, q + 17);
                q += 17 + total;
            }
            break;
        case 0xC0:
        case 0xC1: {  // baseline / extended sequential frame
            height = be16(seg + 1);
            width = be16(seg + 3);
            ncomp = seg[5];
            if (ncomp != 1 && ncomp != 3) return false;
            for (int i = 0; i < ncomp; ++i) {
                const u8* c = seg + 6 + 3 * i;
                comps[i].id = c[0];
                comps[i].h = c[1] >> 4;
                comps[i].v = c[1] & 15;
                comps[i].tq = c[2] & 3;
                hmax = std::max(hmax, comps[i].h);
                vmax = std::max(vmax, comps[i].v);
            }
            break;
        }
        case 0xDD: restartInterval = be16(seg); break;
        case 0xDA: {  // start of scan (single interleaved scan)
            const int ns = seg[0];
            for (int i = 0; i < ns; ++i) {
                const int cid = seg[1 + 2 * i], tables = seg[2 + 2 * i];
                for (int k = 0; k < ncomp; ++k)
                    if (comps[k].id == cid) {
                        comps[k].td = tables >> 4;
                        comps[k].ta = tables & 15;
                    }
            }
            if (!width || !height) return false;
            const int mcuW = 8 * hmax, mcuH = 8 * vmax;
            const int mcusX = (width + mcuW - 1) / mcuW, mcusY = (height + mcuH - 1) / mcuH;
            for (int k = 0; k < ncomp; ++k) {
                Component& c = comps[k];
                c.stride = mcusX * c.h * 8;
                c.rows = mcusY * c.v * 8;
                c.plane.assign(static_cast<size_t>(c.stride) * c.rows, 0);
                c.dcPred = 0;
            }
            BitReader br(segEnd, end, unstuffed);
            s32 block[64];
            int mcuCount = 0;
            for (int my = 0; my < mcusY; ++my)
                for (int mx = 0; mx < mcusX; ++mx) {
                    if (restartInterval && mcuCount && mcuCount % restartInterval == 0) {
                        br.restart();
                        for (int k = 0; k < ncomp; ++k) comps[k].dcPred = 0;
                    }
                    ++mcuCount;
                    for (int k = 0; k < ncomp; ++k) {
                        Component& c = comps[k];
                        const u16* q = qt[c.tq];
                        for (int by = 0; by < c.v; ++by)
                            for (int bx = 0; bx < c.h; ++bx) {
                                std::memset(block, 0, sizeof(block));
                                const int t = decode_symbol(br, dc[c.td]);
                                c.dcPred += extend(br.bits(t), t);
                                block[0] = c.dcPred * q[0];
                                for (int i = 1; i < 64;) {
                                    const int rs = decode_symbol(br, ac[c.ta]);
                                    const int r = rs >> 4, s = rs & 15;
                                    if (!s) {
                                        if (r != 15) break;  // end of block
                                        i += 16;
                                        continue;
                                    }
                                    i += r;
                                    if (i > 63) break;
                                    block[kZigzag[i]] = extend(br.bits(s), s) * q[kZigzag[i]];
                                    ++i;
                                }
                                const int px = (mx * c.h + bx) * 8, py = (my * c.v + by) * 8;
                                g_idct.run(block, &c.plane[static_cast<size_t>(py) * c.stride + px], c.stride);
                            }
                    }
                }
            // colour conversion with nearest chroma upsampling
            rgba.resize(static_cast<size_t>(width) * height * 4);
            for (int y = 0; y < height; ++y) {
                u8* out = &rgba[static_cast<size_t>(y) * width * 4];
                const u8* yRow = &comps[0].plane[static_cast<size_t>(y * comps[0].v / vmax) * comps[0].stride];
                if (ncomp == 1) {
                    for (int x = 0; x < width; ++x, out += 4) out[0] = out[1] = out[2] = yRow[x], out[3] = 255;
                    continue;
                }
                const u8* cbRow = &comps[1].plane[static_cast<size_t>(y * comps[1].v / vmax) * comps[1].stride];
                const u8* crRow = &comps[2].plane[static_cast<size_t>(y * comps[2].v / vmax) * comps[2].stride];
                for (int x = 0; x < width; ++x, out += 4) {
                    const f32 Y = yRow[x * comps[0].h / hmax];
                    const f32 cb = cbRow[x * comps[1].h / hmax] - 128.0f;
                    const f32 cr = crRow[x * comps[2].h / hmax] - 128.0f;
                    out[0] = static_cast<u8>(std::clamp(static_cast<int>(Y + 1.402f * cr + 0.5f), 0, 255));
                    out[1] = static_cast<u8>(
                        std::clamp(static_cast<int>(Y - 0.344136f * cb - 0.714136f * cr + 0.5f), 0, 255));
                    out[2] = static_cast<u8>(std::clamp(static_cast<int>(Y + 1.772f * cb + 0.5f), 0, 255));
                    out[3] = 255;
                }
            }
            return true;
        }
        default: break;  // APPn, COM, ...
        }
        p = segEnd;
    }
    return false;
}
