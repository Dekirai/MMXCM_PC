// HD font: the game's font pages rebuilt at the internal resolution (gx_hdfont.h).
#include "platform/gx/gx_hdfont.h"
#include "platform/gx/gx_internal.h"
#include "platform/gx/gx_present.h"

#include "common/log.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstring>
#include <future>
#include <map>
#include <memory>
#include <set>
#include <string>

namespace {

int g_mode = 0;  // hd_font: 0 off, 1 on, 2 over_pack
std::map<std::string, texture_pack::Name> g_packNames;  // the font pages' names in texture packs
std::set<std::string> g_noted;                          // what note_pack_page logged

// The pages prepare() builds in the background (only the main thread touches the map).
struct Built {
    bool ok = false;
    std::vector<u8> bytes;
    int ms = 0;
};
struct Prepared {
    std::shared_ptr<const std::vector<u32>> pixels;
    int w = 0, h = 0, cell = 0, scale = 0;
    std::future<Built> result;  // (std::async: its destructor waits for a build still running)
};
std::map<const u8*, Prepared> g_prepared;

// Width of the Gaussian (in the page's pixels) the coverage is smoothed with: wide enough to turn
// the pixel steps of the diagonals and curves into lines, narrow enough to keep single-pixel
// details (the dots of the umlauts, thin strokes) above the half-way level.
constexpr float kSigma = 0.4f;
// Pixels weighed per output texel and axis (the box-Gaussian is below 1e-6 farther out).
constexpr int kTaps = 5;

struct Taps {
    int first;  // the first pixel weighed (may be outside the cell: clamped to its edge)
    float w[kTaps];
};

float phi(float x) { return 0.5f * std::erfc(-x * 0.70710678f); }

// The weights of the cell's pixels for each of the cell * scale output positions along an axis: a
// pixel covers [p, p + 1], the output texel's centre sits at (j + 0.5) / scale, and the weight is
// the Gaussian's share of the pixel's span (so a straight edge stays exactly where it was).
std::vector<Taps> make_taps(int cell, int scale) {
    std::vector<Taps> taps(static_cast<size_t>(cell) * scale);
    for (int j = 0; j < cell * scale; ++j) {
        const float s = (static_cast<float>(j) + 0.5f) / static_cast<float>(scale);
        Taps& t = taps[j];
        t.first = static_cast<int>(std::floor(s)) - kTaps / 2;
        for (int k = 0; k < kTaps; ++k) {
            const float d = s - (static_cast<float>(t.first + k) + 0.5f);
            t.w[k] = phi((d + 0.5f) / kSigma) - phi((d - 0.5f) / kSigma);
        }
    }
    return taps;
}

// The smoothed field of one cell (cell x cell values) at cell * scale texels a side.
void smooth(const float* src, int cell, const std::vector<Taps>& taps, std::vector<float>& rows,
            std::vector<float>& out) {
    const int n = static_cast<int>(taps.size());
    rows.assign(static_cast<size_t>(cell) * n, 0.0f);
    for (int y = 0; y < cell; ++y) {
        const float* line = src + y * cell;
        float* dst = &rows[static_cast<size_t>(y) * n];
        for (int j = 0; j < n; ++j) {
            const Taps& t = taps[j];
            float v = 0.0f;
            for (int k = 0; k < kTaps; ++k) v += t.w[k] * line[std::clamp(t.first + k, 0, cell - 1)];
            dst[j] = v;
        }
    }
    out.assign(static_cast<size_t>(n) * n, 0.0f);
    for (int i = 0; i < n; ++i) {
        const Taps& t = taps[i];
        float* dst = &out[static_cast<size_t>(i) * n];
        for (int k = 0; k < kTaps; ++k) {
            const float w = t.w[k];
            const float* row = &rows[static_cast<size_t>(std::clamp(t.first + k, 0, cell - 1)) * n];
            for (int j = 0; j < n; ++j) dst[j] += w * row[j];
        }
    }
}

// The share of each texel inside the field's half-way contour, anti-aliased over one texel: the
// field's distance from 0.5 over its slope per texel (central differences, one-sided at the edges).
void coverage(const std::vector<float>& f, int n, std::vector<float>& out) {
    out.resize(static_cast<size_t>(n) * n);
    for (int y = 0; y < n; ++y) {
        const int y0 = std::max(y - 1, 0), y1 = std::min(y + 1, n - 1);
        for (int x = 0; x < n; ++x) {
            const int x0 = std::max(x - 1, 0), x1 = std::min(x + 1, n - 1);
            const float v = f[static_cast<size_t>(y) * n + x];
            const float gx = (f[static_cast<size_t>(y) * n + x1] - f[static_cast<size_t>(y) * n + x0]) /
                             static_cast<float>(std::max(x1 - x0, 1));
            const float gy = (f[static_cast<size_t>(y1) * n + x] - f[static_cast<size_t>(y0) * n + x]) /
                             static_cast<float>(std::max(y1 - y0, 1));
            const float g = std::sqrt(gx * gx + gy * gy);
            const float c = g > 1e-6f ? (v - 0.5f) / g + 0.5f : (v > 0.5f ? 1.0f : 0.0f);
            out[static_cast<size_t>(y) * n + x] = std::clamp(c, 0.0f, 1.0f);
        }
    }
}

}  // namespace

void gx_set_hd_font(int mode) { g_mode = mode; }

namespace hdfont {

int cell_of(const char* name) {
    if (!name) return 0;
    if (std::strcmp(name, "mj01e") == 0) return 24;
    if (std::strcmp(name, "mj02e") == 0) return 16;
    return 0;
}

int scale() {
    const int s = gxi::efb_scale();
    return g_mode && s > 1 ? s : 0;
}

bool over_pack() { return g_mode == 2 && scale() != 0; }

int key() { return scale() | (over_pack() ? 0x80 : 0); }

void note_pack_page(const char* page, const texture_pack::Name& name) {
    g_packNames[page] = name;
    std::string file;
    if (texture_pack::lookup(name, file) == texture_pack::Lookup::kNone) return;
    const bool ours = over_pack();
    if (!g_noted.insert(std::string(page) + (ours ? " HD" : " pack")).second) return;
    if (ours)
        log_info("HD font: used for %s instead of the texture pack's page %s (hd_font=over_pack)", page, file.c_str());
    else
        log_info("HD font: the texture pack has its own page for %s (%s): that one is shown%s", page, file.c_str(),
                 scale() ? " (hd_font=over_pack would show the HD font)" : "");
}

bool pack_has_font() {
    std::string file;
    return std::any_of(g_packNames.begin(), g_packNames.end(), [&](const auto& p) {
        return texture_pack::lookup(p.second, file) != texture_pack::Lookup::kNone;
    });
}

bool build(const std::vector<u32>& pixels, int w, int h, int cell, int scale, std::vector<u8>& out) {
    if (cell <= 0 || scale < 2 || w < cell || h < cell || pixels.size() != static_cast<size_t>(w) * h) return false;
    // The page's colours: transparent, one translucent grey (the dark outline), opaque greys (the
    // fill and its anti-aliasing steps, the fill's share being their brightness over the
    // brightest's).
    u32 fillGrey = 0, outlineGrey = 0, outlineAlpha = 0;
    bool outline = false;
    for (const u32 c : pixels) {
        const u32 r = c & 0xFF, g = (c >> 8) & 0xFF, b = (c >> 16) & 0xFF, a = c >> 24;
        if (a == 0) continue;
        if (r != g || g != b) return false;
        if (a == 255) {
            fillGrey = std::max(fillGrey, r);
        } else if (!outline) {
            outline = true;
            outlineGrey = r;
            outlineAlpha = a;
        } else if (r != outlineGrey || a != outlineAlpha) {
            return false;
        }
    }
    if (fillGrey == 0) return false;
    const int W = w * scale, H = h * scale, cols = w / cell, rows = h / cell, n = cell * scale;
    out.assign(static_cast<size_t>(W) * H * 2, 0);
    // (beyond the last whole cell: the pixels as they are, larger)
    for (int y = 0; y < H; ++y)
        for (int x = 0; x < W; ++x) {
            if (x < cols * n && y < rows * n) {
                x = cols * n - 1;
                continue;
            }
            const u32 c = pixels[static_cast<size_t>(y / scale) * w + x / scale];
            u8* d = &out[(static_cast<size_t>(y) * W + x) * 2];
            d[0] = static_cast<u8>(c & 0xFF);
            d[1] = static_cast<u8>(c >> 24);
        }
    const std::vector<Taps> taps = make_taps(cell, scale);
    std::vector<float> fill(static_cast<size_t>(cell) * cell), outer(fill.size());
    std::vector<float> tmp, field, fillCov, outerCov;
    const float fillA = 255.0f, lineA = static_cast<float>(outlineAlpha);
    const float fillV = static_cast<float>(fillGrey), lineV = static_cast<float>(outlineGrey);
    for (int cy = 0; cy < rows; ++cy)
        for (int cx = 0; cx < cols; ++cx) {
            bool empty = true;
            for (int y = 0; y < cell; ++y)
                for (int x = 0; x < cell; ++x) {
                    const u32 c = pixels[static_cast<size_t>(cy * cell + y) * w + cx * cell + x];
                    const u32 a = c >> 24;
                    const size_t i = static_cast<size_t>(y) * cell + x;
                    fill[i] = a == 255 ? static_cast<float>(c & 0xFF) / fillV : 0.0f;
                    outer[i] = a != 0 ? 1.0f : 0.0f;
                    if (a) empty = false;
                }
            if (empty) continue;
            smooth(fill.data(), cell, taps, tmp, field);
            coverage(field, n, fillCov);
            smooth(outer.data(), cell, taps, tmp, field);
            coverage(field, n, outerCov);
            for (int y = 0; y < n; ++y) {
                u8* d = &out[(static_cast<size_t>(cy * n + y) * W + static_cast<size_t>(cx) * n) * 2];
                for (int x = 0; x < n; ++x, d += 2) {
                    const size_t i = static_cast<size_t>(y) * n + x;
                    const float f = fillCov[i], o = std::max(outerCov[i], f) - f;
                    const float a = f * fillA + o * lineA;
                    if (a <= 0.0f) continue;
                    const float v = (f * fillA * fillV + o * lineA * lineV) / a;
                    d[0] = static_cast<u8>(std::lround(std::clamp(v, 0.0f, 255.0f)));
                    d[1] = static_cast<u8>(std::lround(std::clamp(a, 0.0f, 255.0f)));
                }
            }
        }
    return true;
}

void prepare(const void* image, int cell, int scale, std::vector<u32> pixels, int w, int h) {
    if (!image || cell <= 0 || scale < 2) return;
    Prepared p;
    p.pixels = std::make_shared<const std::vector<u32>>(std::move(pixels));
    p.w = w;
    p.h = h;
    p.cell = cell;
    p.scale = scale;
    p.result = std::async(std::launch::async, [px = p.pixels, w, h, cell, scale] {
        Built b;
        const auto start = std::chrono::steady_clock::now();
        b.ok = build(*px, w, h, cell, scale, b.bytes);
        b.ms = static_cast<int>(
            std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - start).count());
        return b;
    });
    g_prepared[static_cast<const u8*>(image)] = std::move(p);
}

bool take(const void* image, const std::vector<u32>& pixels, int w, int h, int cell, int scale, std::vector<u8>& out,
          int& ms) {
    const auto it = g_prepared.find(static_cast<const u8*>(image));
    if (it == g_prepared.end()) return false;
    Prepared p = std::move(it->second);
    g_prepared.erase(it);
    if (p.w != w || p.h != h || p.cell != cell || p.scale != scale || *p.pixels != pixels) return false;
    Built b = p.result.get();
    if (!b.ok) return false;
    out = std::move(b.bytes);
    ms = b.ms;
    return true;
}

void forget(const void* start, u32 size) {
    const u8* lo = static_cast<const u8*>(start);
    g_prepared.erase(g_prepared.lower_bound(lo), g_prepared.lower_bound(lo + size));
}

}  // namespace hdfont
