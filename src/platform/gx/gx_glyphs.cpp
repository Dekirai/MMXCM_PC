// Button prompts (gx_glyphs.h): the glyph table, the procedural glyph renderer and the text patch.
//
// Everything drawn here is original artwork made of geometric shapes and a stroke font defined
// below (discs, pills, trigger and hexagon shapes, outlined symbols, letters): no console maker's
// glyphs and none of the game's own art are copied. Per controller family the style stays the
// same everywhere: Xbox coloured letters on dark discs, PlayStation coloured outline symbols on
// dark discs, Nintendo white letters by position on dark discs, the keyboard light key caps with
// the bound key's name. The glyph for a GameCube input is the control bound to it on the device
// used last (input::GlyphState), so a rebinding changes the image.
#include "platform/gx/gx_glyphs.h"

#include "common/log.h"
#include "platform/gx/gx_internal.h"
#include "platform/input.h"
#include "platform/png.h"

#include <SDL3/SDL_gamepad.h>
#include <SDL3/SDL_scancode.h>
#include <SDL3/SDL_timer.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstring>
#include <fstream>
#include <functional>
#include <iterator>
#include <map>
#include <string>

namespace glyphs {
namespace {

using input::Family;
using input::glyph_set_name;
using input::GlyphSet;
using input::GlyphState;
using input::PadSource;

// ============================================================================ colours

struct Col {
    float r = 0, g = 0, b = 0, a = 0;
};

Col hex(u32 v, float a = 1.0f) {
    return {static_cast<float>((v >> 16) & 255) / 255.0f, static_cast<float>((v >> 8) & 255) / 255.0f,
            static_cast<float>(v & 255) / 255.0f, a};
}
Col mix(const Col& x, const Col& y, float t) {
    return {x.r + (y.r - x.r) * t, x.g + (y.g - x.g) * t, x.b + (y.b - x.b) * t, x.a + (y.a - x.a) * t};
}
Col dim(const Col& c, float f) { return {c.r * f, c.g * f, c.b * f, c.a}; }
Col with_alpha(Col c, float a) {
    c.a = a;
    return c;
}
float luma(const Col& c) { return 0.299f * c.r + 0.587f * c.g + 0.114f * c.b; }
const Col kWhite = hex(0xFFFFFF);

Col unpack(u32 v) {
    return {static_cast<float>(v & 255) / 255.0f, static_cast<float>((v >> 8) & 255) / 255.0f,
            static_cast<float>((v >> 16) & 255) / 255.0f, static_cast<float>(v >> 24) / 255.0f};
}
u32 pack(const Col& c) {
    auto q = [](float v) { return static_cast<u32>(std::clamp(v, 0.0f, 1.0f) * 255.0f + 0.5f); };
    return q(c.r) | (q(c.g) << 8) | (q(c.b) << 16) | (q(c.a) << 24);
}

// ============================================================================ canvas

struct Bounds {
    float x0 = 0, y0 = 0, x1 = 0, y1 = 0;
    float cx() const { return (x0 + x1) * 0.5f; }
    float cy() const { return (y0 + y1) * 0.5f; }
    float w() const { return x1 - x0; }
    float h() const { return y1 - y0; }
    bool empty() const { return x1 <= x0 || y1 <= y0; }
};

Bounds around(float cx, float cy, float rx, float ry) { return {cx - rx, cy - ry, cx + rx, cy + ry}; }

// The upscaled texture being drawn on; coordinates are texels of the original image.
struct Canvas {
    u32* px = nullptr;
    int pw = 0, ph = 0;  // pixels (the image size times k)
    int k = 1;           // pixels per texel
    Bounds clip;         // nothing is drawn outside (the slot being drawn)
};

void blend(u32& dst, const Col& c, float cov) {
    const float sa = c.a * cov;
    if (sa <= 0.0f) return;
    const Col d = unpack(dst);
    const float wd = d.a * (1.0f - sa);
    const float oa = sa + wd;
    if (oa <= 0.0f) return;
    dst = pack({(c.r * sa + d.r * wd) / oa, (c.g * sa + d.g * wd) / oa, (c.b * sa + d.b * wd) / oa, oa});
}

// A signed distance in texels (negative inside) and a colour per position.
using Dist = std::function<float(float, float)>;
using Paint = std::function<Col(float, float)>;

Paint solid(Col c) {
    return [c](float, float) { return c; };
}
Paint vgrad(Col top, Col bottom, float y0, float y1) {
    const float span = std::max(y1 - y0, 1e-3f);
    return [=](float, float y) { return mix(top, bottom, std::clamp((y - y0) / span, 0.0f, 1.0f)); };
}

// Antialiased: a pixel is covered by the part of its width that lies inside.
void fill(Canvas& cv, Bounds b, const Dist& dist, const Paint& paint) {
    const float k = static_cast<float>(cv.k);
    b.x0 = std::max(b.x0 - 1.0f, cv.clip.x0);
    b.y0 = std::max(b.y0 - 1.0f, cv.clip.y0);
    b.x1 = std::min(b.x1 + 1.0f, cv.clip.x1);
    b.y1 = std::min(b.y1 + 1.0f, cv.clip.y1);
    if (b.empty()) return;
    const int i0 = std::max(0, static_cast<int>(std::floor(b.x0 * k)));
    const int i1 = std::min(cv.pw, static_cast<int>(std::ceil(b.x1 * k)));
    const int j0 = std::max(0, static_cast<int>(std::floor(b.y0 * k)));
    const int j1 = std::min(cv.ph, static_cast<int>(std::ceil(b.y1 * k)));
    for (int j = j0; j < j1; ++j) {
        const float y = (static_cast<float>(j) + 0.5f) / k;
        for (int i = i0; i < i1; ++i) {
            const float x = (static_cast<float>(i) + 0.5f) / k;
            const float cov = 0.5f - dist(x, y) * k;
            if (cov <= 0.0f) continue;
            blend(cv.px[static_cast<size_t>(j) * cv.pw + i], paint(x, y), std::min(cov, 1.0f));
        }
    }
}

// ============================================================================ shapes

float length(float x, float y) { return std::sqrt(x * x + y * y); }

struct Pt {
    float x, y;
};

Dist circle(float cx, float cy, float r) {
    return [=](float x, float y) { return length(x - cx, y - cy) - r; };
}
Dist ellipse(float cx, float cy, float rx, float ry) {
    if (std::fabs(rx - ry) < 1e-3f) return circle(cx, cy, rx);
    return [=](float x, float y) {
        const float px = x - cx, py = y - cy;
        const float k0 = length(px / rx, py / ry), k1 = length(px / (rx * rx), py / (ry * ry));
        return k1 > 1e-6f ? k0 * (k0 - 1.0f) / k1 : -std::min(rx, ry);
    };
}
// A box with rounded corners: centre, half size, the radius of the top and of the bottom corners.
Dist rbox(float cx, float cy, float hw, float hh, float rTop, float rBottom) {
    rTop = std::min({rTop, hw, hh});
    rBottom = std::min({rBottom, hw, hh});
    return [=](float x, float y) {
        const float r = y < cy ? rTop : rBottom;
        const float qx = std::fabs(x - cx) - hw + r, qy = std::fabs(y - cy) - hh + r;
        return length(std::max(qx, 0.0f), std::max(qy, 0.0f)) + std::min(std::max(qx, qy), 0.0f) - r;
    };
}
Dist rbox(float cx, float cy, float hw, float hh, float r) { return rbox(cx, cy, hw, hh, r, r); }

float seg_dist(float x, float y, float ax, float ay, float bx, float by) {
    const float px = x - ax, py = y - ay, ex = bx - ax, ey = by - ay;
    const float ee = ex * ex + ey * ey;
    const float t = ee > 0.0f ? std::clamp((px * ex + py * ey) / ee, 0.0f, 1.0f) : 0.0f;
    return length(px - ex * t, py - ey * t);
}
Dist segment(float ax, float ay, float bx, float by, float width) {
    return [=](float x, float y) { return seg_dist(x, y, ax, ay, bx, by) - width * 0.5f; };
}
// Any simple polygon (exact distance, sign by crossings).
Dist polygon(std::vector<Pt> v) {
    return [v = std::move(v)](float x, float y) {
        float d = (x - v[0].x) * (x - v[0].x) + (y - v[0].y) * (y - v[0].y);
        float s = 1.0f;
        for (size_t i = 0, j = v.size() - 1; i < v.size(); j = i++) {
            const float ex = v[j].x - v[i].x, ey = v[j].y - v[i].y;
            const float wx = x - v[i].x, wy = y - v[i].y;
            const float ee = ex * ex + ey * ey;
            const float t = ee > 0.0f ? std::clamp((wx * ex + wy * ey) / ee, 0.0f, 1.0f) : 0.0f;
            const float bx = wx - ex * t, by = wy - ey * t;
            d = std::min(d, bx * bx + by * by);
            const bool c1 = y >= v[i].y, c2 = y < v[j].y, c3 = ex * wy > ey * wx;
            if ((c1 && c2 && c3) || (!c1 && !c2 && !c3)) s = -s;
        }
        return s * std::sqrt(d);
    };
}
// A convex polygon (either winding): the largest signed distance to its edge lines, exact inside
// and along the edges, a little short only off the corners (enough for the antialiased edge); far
// cheaper than polygon().
Dist convex(const std::vector<Pt>& v) {
    float area = 0.0f;
    for (size_t i = 0, j = v.size() - 1; i < v.size(); j = i++) area += v[j].x * v[i].y - v[i].x * v[j].y;
    const float sign = area > 0.0f ? 1.0f : -1.0f;
    std::vector<std::array<float, 3>> planes;  // nx, ny, c: distance = nx * x + ny * y - c
    for (size_t i = 0, j = v.size() - 1; i < v.size(); j = i++) {
        const float ex = v[i].x - v[j].x, ey = v[i].y - v[j].y;
        const float len = std::max(length(ex, ey), 1e-6f);
        const float nx = sign * ey / len, ny = -sign * ex / len;
        planes.push_back({nx, ny, nx * v[j].x + ny * v[j].y});
    }
    return [planes = std::move(planes)](float x, float y) {
        float d = -1e9f;
        for (const auto& p : planes) d = std::max(d, p[0] * x + p[1] * y - p[2]);
        return d;
    };
}
Dist grow(Dist d, float by) {
    return [d = std::move(d), by](float x, float y) { return d(x, y) - by; };
}
Dist outline(Dist d, float width) {
    return [d = std::move(d), width](float x, float y) { return std::fabs(d(x, y)) - width * 0.5f; };
}
Dist unite(Dist a, Dist b) {
    return [a = std::move(a), b = std::move(b)](float x, float y) { return std::min(a(x, y), b(x, y)); };
}
Dist shift(Dist d, float dx, float dy) {
    return [d = std::move(d), dx, dy](float x, float y) { return d(x - dx, y - dy); };
}

// ============================================================================ stroke font
// A squared geometric sans: every glyph is a set of polylines on a grid with the cap height 10
// (y down, 0 = top of the capitals, 10 = baseline), drawn as strokes with round ends.

struct FontGlyph {
    float width = 0;
    std::vector<std::vector<Pt>> lines;
};

struct FontDef {
    char32_t c;
    float width;
    const char* path;  // "x,y x,y ...|x,y ..." (a single point is a dot)
};

const FontDef kFontDefs[] = {
    {U'A', 7, "0,10 3.5,0 7,10|1.3,6.6 5.7,6.6"},
    {U'B', 7, "0,5 4.6,5 6.4,3.3 6.4,1.7 4.7,0 0,0 0,10 5.2,10 7,8.2 7,6.8 5.2,5 4.6,5"},
    {U'C', 7, "7,0 2,0 0,2 0,8 2,10 7,10"},
    {U'D', 7, "0,0 0,10 4.6,10 7,7.6 7,2.4 4.6,0 0,0"},
    {U'E', 6.5, "6.5,0 0,0 0,10 6.5,10|0,5 5,5"},
    {U'F', 6.5, "6.5,0 0,0 0,10|0,5 5,5"},
    {U'G', 7, "7,0 2,0 0,2 0,8 2,10 5,10 7,8 7,5.4 4,5.4"},
    {U'H', 7, "0,0 0,10|7,0 7,10|0,5 7,5"},
    {U'I', 0, "0,0 0,10"},
    {U'J', 6, "6,0 6,8 4,10 2,10 0,8 0,7"},
    {U'K', 7, "0,0 0,10|7,0 2.2,5 0,5|2.2,5 7,10"},
    {U'L', 6.5, "0,0 0,10 6.5,10"},
    {U'M', 8.5, "0,10 0,0 4.25,6.2 8.5,0 8.5,10"},
    {U'N', 7, "0,10 0,0 7,10 7,0"},
    {U'O', 7, "2,0 5,0 7,2 7,8 5,10 2,10 0,8 0,2 2,0"},
    {U'P', 7, "0,10 0,0 5,0 7,2 7,3.6 5,5.6 0,5.6"},
    {U'Q', 7, "2,0 5,0 7,2 7,8 5,10 2,10 0,8 0,2 2,0|4.4,7.4 7,10"},
    {U'R', 7, "0,10 0,0 5,0 7,2 7,3.6 5,5.6 0,5.6|3.6,5.6 7,10"},
    {U'S', 7, "7,0 2,0 0,2 0,3.4 1.6,5 5.4,5 7,6.6 7,8 5,10 0,10"},
    {U'T', 7, "0,0 7,0|3.5,0 3.5,10"},
    {U'U', 7, "0,0 0,8 2,10 5,10 7,8 7,0"},
    {U'V', 7.4, "0,0 3.7,10 7.4,0"},
    {U'W', 9.6, "0,0 2.4,10 4.8,2.6 7.2,10 9.6,0"},
    {U'X', 7, "0,0 7,10|7,0 0,10"},
    {U'Y', 7, "0,0 3.5,5 7,0|3.5,5 3.5,10"},
    {U'Z', 7, "0,0 7,0 0,10 7,10"},
    {U'0', 6.4, "2,0 4.4,0 6.4,2 6.4,8 4.4,10 2,10 0,8 0,2 2,0"},
    {U'1', 3, "0,2 3,0 3,10"},
    {U'2', 6.4, "0,1.6 1.6,0 4.6,0 6.4,1.8 6.4,3.6 0,10 6.4,10"},
    {U'3', 6.4, "0,0 6.4,0 2.8,4.4 4.6,4.4 6.4,6.2 6.4,8.2 4.6,10 0,10"},
    {U'4', 6.6, "5,10 5,0 0,7 6.6,7"},
    {U'5', 6.4, "6.4,0 0.4,0 0,4.4 4.6,4.4 6.4,6.2 6.4,8.2 4.6,10 0,10"},
    {U'6', 6.4, "6,0 2,0 0,2 0,8 2,10 4.6,10 6.4,8.2 6.4,6.2 4.6,4.4 0,4.4"},
    {U'7', 6.4, "0,0 6.4,0 2.2,10"},
    {U'8', 6.6, "1.6,0 5,0 6.4,1.4 6.4,3 5,4.4 1.6,4.4 0.2,3 0.2,1.4 1.6,0|1.6,4.4 5,4.4 6.6,6 6.6,8.4 5,10 "
                "1.6,10 0,8.4 0,6 1.6,4.4"},
    {U'9', 6.4, "6.4,5.6 2,5.6 0,3.6 0,2 2,0 4.4,0 6.4,2 6.4,8 4.4,10 0.4,10"},
    {U'+', 7, "0,5 7,5|3.5,1.5 3.5,8.5"},
    {U'-', 5, "0,5 5,5"},
    {U'.', 0, "0,10"},
    {U',', 1, "1,9.4 0,11.4"},
    {U':', 0, "0,3.4|0,10"},
    {U';', 1, "1,3.4|1,9.4 0,11.4"},
    {U'/', 5, "0,10 5,0"},
    {U'\\', 5, "0,0 5,10"},
    {U'\'', 0, "0,0 0,3"},
    {U'"', 2.4, "0,0 0,3|2.4,0 2.4,3"},
    {U'`', 1.6, "0,0 1.6,2"},
    {U'^', 6, "0,4 3,0 6,4"},
    {U'?', 6.6, "0,2 2,0 4.6,0 6.6,2 6.6,3.4 3.3,6 3.3,7|3.3,10"},
    {U'!', 0, "0,0 0,7|0,10"},
    {U'=', 6, "0,3.4 6,3.4|0,6.6 6,6.6"},
    {U'_', 7, "0,10 7,10"},
    {U'#', 7, "2.4,0 1.4,10|5.6,0 4.6,10|0,3.4 7,3.4|0,6.6 7,6.6"},
    {U'<', 5.6, "5.6,1 0,5 5.6,9"},
    {U'>', 5.6, "0,1 5.6,5 0,9"},
    {U'(', 2.6, "2.6,0 0.6,2 0.6,8 2.6,10"},
    {U')', 2.6, "0,0 2,2 2,8 0,10"},
    {U'[', 2.6, "2.6,0 0,0 0,10 2.6,10"},
    {U']', 2.6, "0,0 2.6,0 2.6,10 0,10"},
    {U'*', 6, "3,1.5 3,8.5|0,3.2 6,6.8|0,6.8 6,3.2"},
    {U'%', 7, "0,10 7,0|0,0.8|7,9.2"},
    {U'&', 7, "7,10 1.4,3.6 1.4,1.4 2.8,0 4.2,0 5.4,1.4 5.4,2.6 0,7 0,8.4 1.6,10 4,10 7,6.6"},
    {U'@', 8, "6,7 6,3 2.4,3 2.4,7 6,7 8,6 8,2 6,0 2,0 0,2 0,8 2,10 7,10"},
    {U'~', 7, "0,6 1.8,4.4 5.2,5.6 7,4"},
    {U'|', 0, "0,-1 0,11"},
    {U'{', 3.4, "3.4,0 1.7,0 1.7,4 0,5 1.7,6 1.7,10 3.4,10"},
    {U'}', 3.4, "0,0 1.7,0 1.7,4 3.4,5 1.7,6 1.7,10 0,10"},
    // pictograms for key caps
    {U'←', 8, "0,5 8,5|3.2,1.8 0,5 3.2,8.2"},           // left arrow
    {U'→', 8, "0,5 8,5|4.8,1.8 8,5 4.8,8.2"},           // right arrow
    {U'↑', 7, "3.5,0 3.5,10|0.3,3.2 3.5,0 6.7,3.2"},    // up arrow
    {U'↓', 7, "3.5,0 3.5,10|0.3,6.8 3.5,10 6.7,6.8"},   // down arrow
    {U'↵', 9, "9,0 9,6.4 1,6.4|3.8,3.6 1,6.4 3.8,9.2"}, // return
    {U'≡', 8, "0,1.5 8,1.5|0,5 8,5|0,8.5 8,8.5"},       // menu lines
};

const std::map<char32_t, FontGlyph>& font() {
    static const std::map<char32_t, FontGlyph> glyphs = [] {
        std::map<char32_t, FontGlyph> m;
        for (const FontDef& d : kFontDefs) {
            FontGlyph g;
            g.width = d.width;
            std::vector<Pt> line;
            const char* p = d.path;
            for (;;) {
                while (*p == ' ') ++p;
                if (*p == '|' || *p == '\0') {
                    if (!line.empty()) g.lines.push_back(line);
                    line.clear();
                    if (*p == '\0') break;
                    ++p;
                    continue;
                }
                char* end = nullptr;
                const float x = std::strtof(p, &end);
                p = end + 1;  // ','
                const float y = std::strtof(p, &end);
                p = end;
                line.push_back({x, y});
            }
            m[d.c] = std::move(g);
        }
        return m;
    }();
    return glyphs;
}

std::u32string utf32(const std::string& s) {
    std::u32string out;
    for (size_t i = 0; i < s.size();) {
        const u8 c = static_cast<u8>(s[i]);
        const size_t n = c < 0x80 ? 0 : (c >> 5) == 6 ? 1 : (c >> 4) == 14 ? 2 : (c >> 3) == 30 ? 3 : 4;
        if (n == 4 || i + n >= s.size() + (n ? 0 : 1)) {  // (a stray or cut sequence)
            ++i;
            continue;
        }
        char32_t cp = n == 0 ? c : n == 1 ? (c & 0x1F) : n == 2 ? (c & 0x0F) : (c & 0x07);
        for (size_t k = 1; k <= n; ++k) cp = (cp << 6) | (static_cast<u8>(s[i + k]) & 0x3F);
        out.push_back(cp);
        i += n + 1;
    }
    return out;
}

// Letters with marks the font has no glyph of: the base letter (and its dots).
char32_t base_letter(char32_t c, bool& dots) {
    dots = false;
    switch (c) {
    case U'Ä': case U'ä': dots = true; return U'A';
    case U'Ö': case U'ö': dots = true; return U'O';
    case U'Ü': case U'ü': dots = true; return U'U';
    case U'É': case U'é': case U'È': case U'è': return U'E';
    case U'À': case U'à': return U'A';
    case U'Ç': case U'ç': return U'C';
    case U'´': return U'\'';
    default: break;
    }
    if (c >= U'a' && c <= U'z') return c - U'a' + U'A';
    return c;
}

struct Text {
    std::vector<std::array<float, 4>> segs;  // skeleton segments, relative to the cap box's top-left
    // per glyph: its segments [first, end) and their bounding box (a pixel skips glyphs farther away
    // than the nearest stroke found so far)
    struct Range {
        size_t first, end;
        float x0, y0, x1, y1;
    };
    std::vector<Range> glyphs;
    float w = 0;  // the skeleton's width (texels)
};

// `capH` the height of the capitals' skeleton, `weight` the stroke width (texels), `sx` a
// horizontal scale (narrower letters), `shear` the italic slant (x per y).
Text make_text(const std::string& s, float capH, float weight, float sx = 1.0f, float shear = 0.0f) {
    Text t;
    const float u = capH / 10.0f;
    const float gap = weight / u + 1.5f;  // between glyphs, in font units: the stroke and some air
    float pen = 0.0f;
    bool any = false;
    auto map = [&](float x, float y) -> Pt { return {(pen + x) * u * sx + (capH - y * u) * shear, y * u}; };
    for (char32_t c : utf32(s)) {
        if (c == U' ') {
            pen += 4.0f;
            continue;
        }
        bool dots = false;
        const char32_t b = c == U'ß' ? U'S' : base_letter(c, dots);
        auto it = font().find(b);
        if (it == font().end()) it = font().find(U'?');
        const FontGlyph& g = it->second;
        if (any) pen += gap;
        any = true;
        const size_t first = t.segs.size();
        for (const auto& line : g.lines) {
            if (line.size() == 1) {
                const Pt p = map(line[0].x, line[0].y);
                t.segs.push_back({p.x, p.y, p.x, p.y});
            }
            for (size_t i = 1; i < line.size(); ++i) {
                const Pt a = map(line[i - 1].x, line[i - 1].y), e = map(line[i].x, line[i].y);
                t.segs.push_back({a.x, a.y, e.x, e.y});
            }
        }
        if (dots) {
            for (float x : {g.width * 0.22f, g.width * 0.78f}) {
                const Pt p = map(x, -2.6f);
                t.segs.push_back({p.x, p.y, p.x, p.y});
            }
        }
        pen += g.width;
        if (c == U'ß') {  // sharp s: SS
            pen += gap;
            for (const auto& line : g.lines)
                for (size_t i = 1; i < line.size(); ++i) {
                    const Pt a = map(line[i - 1].x, line[i - 1].y), e = map(line[i].x, line[i].y);
                    t.segs.push_back({a.x, a.y, e.x, e.y});
                }
            pen += g.width;
        }
        Text::Range r{first, t.segs.size(), 1e9f, 1e9f, -1e9f, -1e9f};
        for (size_t i = first; i < t.segs.size(); ++i) {
            const auto& q = t.segs[i];
            r.x0 = std::min({r.x0, q[0], q[2]});
            r.y0 = std::min({r.y0, q[1], q[3]});
            r.x1 = std::max({r.x1, q[0], q[2]});
            r.y1 = std::max({r.y1, q[1], q[3]});
        }
        if (r.end > r.first) t.glyphs.push_back(r);
    }
    t.w = pen * u * sx + std::max(shear, 0.0f) * capH;
    return t;
}

// The distance to the strokes; glyphs farther than `reach` beyond the strokes are not looked at
// (the pixel lies outside every shape made from this distance anyway).
Dist text_dist(Text t, float ox, float oy, float weight, float reach) {
    return [t = std::move(t), ox, oy, weight, reach](float x, float y) {
        float d = weight * 0.5f + reach;
        x -= ox;
        y -= oy;
        for (const Text::Range& r : t.glyphs) {
            const float bx = std::max({r.x0 - x, 0.0f, x - r.x1}), by = std::max({r.y0 - y, 0.0f, y - r.y1});
            if (bx * bx + by * by >= d * d) continue;
            for (size_t i = r.first; i < r.end; ++i) {
                const auto& s = t.segs[i];
                d = std::min(d, seg_dist(x, y, s[0], s[1], s[2], s[3]));
            }
        }
        return d - weight * 0.5f;
    };
}

enum class Align : u8 { kCenter, kLeft, kRight };

struct TextStyle {
    Paint fill;
    Col outline{};          // outline colour (alpha 0 = none)
    float outlineW = 0.0f;  // texels
    float weight = 0.2f;    // stroke width relative to the ink height
    float shear = 0.0f;
    Col shadow{};           // soft drop shadow (alpha 0 = none)
    float shadowX = 0.0f, shadowY = 0.0f;
};

// Draws `s` with its ink (strokes included) `inkH` texels high, centred vertically on cy and
// aligned in [x0, x1]; letters are narrowed (down to 55 %) and then made smaller to fit.
void draw_text(Canvas& cv, const std::string& s, float x0, float x1, float cy, float inkH, const TextStyle& st,
               Align align = Align::kCenter) {
    if (s.empty() || inkH <= 0.5f) return;
    float weight = inkH * st.weight;
    float capH = inkH - weight;
    const float maxW = x1 - x0;
    Text t = make_text(s, capH, weight, 1.0f, st.shear);
    float inkW = t.w + weight;
    if (inkW > maxW) {
        const float slant = std::max(st.shear, 0.0f) * capH;
        const float body = t.w - slant;
        float sx = body > 0.0f ? (maxW - weight - slant) / body : 1.0f;
        if (sx < 0.55f) {
            // still too wide at 55 %: smaller letters as well
            const float shrink = std::max(0.3f, (maxW - weight) / (body * 0.55f + slant));
            capH *= std::min(1.0f, shrink);
            weight = std::min(weight, capH * st.weight / (1.0f - st.weight));
            sx = 0.55f;
        }
        t = make_text(s, capH, weight, sx, st.shear);
        inkW = t.w + weight;
    }
    float ox = align == Align::kLeft    ? x0 + weight * 0.5f
               : align == Align::kRight ? x1 - weight * 0.5f - t.w
                                        : (x0 + x1) * 0.5f - t.w * 0.5f;
    const float oy = cy - capH * 0.5f;
    const float pad = weight + st.outlineW + 2.0f;
    const Bounds b{ox - pad, oy - pad - capH * 0.3f, ox + t.w + pad + std::fabs(st.shadowX),
                   oy + capH + pad + std::fabs(st.shadowY)};
    const Dist d = text_dist(std::move(t), ox, oy, weight, st.outlineW + 2.0f);
    if (st.shadow.a > 0.0f) fill(cv, b, shift(grow(d, 0.4f), st.shadowX, st.shadowY), solid(st.shadow));
    if (st.outline.a > 0.0f && st.outlineW > 0.0f) fill(cv, b, grow(d, st.outlineW), solid(st.outline));
    fill(cv, b, d, st.fill);
}

// ============================================================================ what to draw

constexpr u8 kInStick = 100;   // the control stick (glyph table inputs besides input::Control)
constexpr u8 kInCStick = 101;  // the C stick

enum class Kind : u8 {
    kNone,      // not bound: a faint disc with a "none" sign (never a key or button with a name)
    kFace,      // a face button: side = position (0 south, 1 east, 2 west, 3 north)
    kStart,     // the start / menu / options / + button
    kShoulder,  // side 0 left, 1 right
    kTrigger,   // side 0 left, 1 right
    kStick,     // a stick (dirs: the directions bound, press: its click)
    kDpad,      // dirs: the directions bound (0 = the whole pad)
    kKey,       // a keyboard key
    kKeys,      // four keys moving a stick (keys: up, down, left, right)
    kText       // any other control: its name on a disc
};

struct Visual {
    Kind kind = Kind::kNone;
    u8 side = 0;
    u8 dirs = 0;  // 1 up, 2 down, 4 left, 8 right
    bool press = false;
    std::string label;  // the name printed on it ("A", "LB", "ZR", "+", "ESC"...; empty for symbols)
    std::string word;   // its name where the game had the word START ("MENU", "OPTIONS", "+", "ESC"...)
    std::array<u16, 4> keys{};
};

std::string upper(std::string s) {
    for (char& c : s)
        if (c >= 'a' && c <= 'z') c = static_cast<char>(c - 'a' + 'A');
    return s;
}

// The text on a key cap: pictograms for the arrows and Return, short names for the long ones
// (empty for no key).
std::string key_cap(u16 sc) {
    switch (sc) {
    case 0: return "";
    case SDL_SCANCODE_RETURN:
    case SDL_SCANCODE_RETURN2:
    case SDL_SCANCODE_KP_ENTER: return "↵";
    case SDL_SCANCODE_UP: return "↑";
    case SDL_SCANCODE_DOWN: return "↓";
    case SDL_SCANCODE_LEFT: return "←";
    case SDL_SCANCODE_RIGHT: return "→";
    case SDL_SCANCODE_ESCAPE: return "ESC";
    case SDL_SCANCODE_BACKSPACE: return "BKSP";
    case SDL_SCANCODE_SPACE: return "SPACE";
    case SDL_SCANCODE_TAB: return "TAB";
    case SDL_SCANCODE_LSHIFT:
    case SDL_SCANCODE_RSHIFT: return "SHIFT";
    case SDL_SCANCODE_LCTRL:
    case SDL_SCANCODE_RCTRL: return "CTRL";
    case SDL_SCANCODE_LALT: return "ALT";
    case SDL_SCANCODE_RALT: return "ALTGR";
    case SDL_SCANCODE_CAPSLOCK: return "CAPS";
    case SDL_SCANCODE_DELETE: return "DEL";
    case SDL_SCANCODE_INSERT: return "INS";
    case SDL_SCANCODE_HOME: return "HOME";
    case SDL_SCANCODE_END: return "END";
    case SDL_SCANCODE_PAGEUP: return "PGUP";
    case SDL_SCANCODE_PAGEDOWN: return "PGDN";
    default: break;
    }
    std::string name = input::key_label(sc);
    if (name.rfind("Keypad ", 0) == 0) name = name.substr(7);
    name = upper(name);
    const std::u32string cps = utf32(name);
    if (cps.size() > 5) {
        // the first five characters (whole UTF-8 sequences)
        size_t bytes = 0;
        for (int i = 0; i < 5; ++i) {
            const u8 c = static_cast<u8>(name[bytes]);
            bytes += c < 0x80 ? 1 : (c >> 5) == 6 ? 2 : (c >> 4) == 14 ? 3 : 4;
        }
        name = name.substr(0, bytes);
    }
    return name;
}

bool arrow_key(u16 sc) {
    return sc == SDL_SCANCODE_UP || sc == SDL_SCANCODE_DOWN || sc == SDL_SCANCODE_LEFT || sc == SDL_SCANCODE_RIGHT;
}

// The glyph for one GameCube input (input::Control kA..kDpadRight, kInStick, kInCStick).
Visual visual_of(const GlyphState& g, u8 in) {
    Visual v;
    const GlyphSet set = g.set;
    // (an input without a binding stays Kind::kNone, with no label or word)
    if (set == GlyphSet::kKeyboard) {
        if (in == kInStick || in == kInCStick) {
            const int first = in == kInStick ? input::kStickUp : input::kCStickUp;
            for (int i = 0; i < 4; ++i) v.keys[i] = g.key[first + i];
            if (std::all_of(v.keys.begin(), v.keys.end(), [](u16 k) { return k == 0; })) return v;
            v.kind = Kind::kKeys;
            v.label = v.word = "KEYS";
            return v;
        }
        if (!g.key[in]) return v;
        v.kind = Kind::kKey;
        v.keys[0] = g.key[in];
        v.label = key_cap(g.key[in]);
        v.word = v.label;
        return v;
    }
    const bool ps = set == GlyphSet::kPlayStation, nin = set == GlyphSet::kNintendo;
    if (in == kInStick || in == kInCStick) {
        switch (in == kInStick ? g.stick : g.cstick) {
        case input::kLeftStick:
        case input::kRightStick:
            v.kind = Kind::kStick;
            v.side = (in == kInStick ? g.stick : g.cstick) == input::kRightStick ? 1 : 0;
            v.label = v.side ? "R" : "L";
            v.word = v.side ? "RS" : "LS";
            break;
        case input::kDpad:
            v.kind = Kind::kDpad;
            v.word = "D-PAD";
            break;
        default: break;  // none
        }
        return v;
    }
    PadSource s = g.pad[in][0];
    if (s.kind == PadSource::kNone) s = g.pad[in][1];
    if (s.kind == PadSource::kNone) return v;
    static const char* const kXboxFace[4] = {"A", "B", "X", "Y"};
    static const char* const kNintendoFace[4] = {"B", "A", "Y", "X"};
    if (s.kind == PadSource::kButton) {
        switch (s.index) {
        case SDL_GAMEPAD_BUTTON_SOUTH:
        case SDL_GAMEPAD_BUTTON_EAST:
        case SDL_GAMEPAD_BUTTON_WEST:
        case SDL_GAMEPAD_BUTTON_NORTH:
            v.kind = Kind::kFace;
            v.side = s.index;
            v.label = ps ? "" : nin ? kNintendoFace[s.index] : kXboxFace[s.index];
            v.word = v.label;
            return v;
        case SDL_GAMEPAD_BUTTON_START:
            v.kind = Kind::kStart;
            v.label = nin ? "+" : "";
            v.word = ps ? "OPTIONS" : nin ? "+" : "MENU";
            return v;
        case SDL_GAMEPAD_BUTTON_LEFT_SHOULDER:
        case SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER:
            v.kind = Kind::kShoulder;
            v.side = s.index == SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER ? 1 : 0;
            v.label = ps ? (v.side ? "R1" : "L1") : nin ? (v.side ? "R" : "L") : (v.side ? "RB" : "LB");
            v.word = v.label;
            return v;
        case SDL_GAMEPAD_BUTTON_MISC3:  // the GameCube trigger clicks
        case SDL_GAMEPAD_BUTTON_MISC4:
            v.kind = Kind::kTrigger;
            v.side = s.index == SDL_GAMEPAD_BUTTON_MISC4 ? 1 : 0;
            v.label = ps ? (v.side ? "R2" : "L2") : nin ? (v.side ? "ZR" : "ZL") : (v.side ? "RT" : "LT");
            v.word = v.label;
            return v;
        case SDL_GAMEPAD_BUTTON_LEFT_STICK:
        case SDL_GAMEPAD_BUTTON_RIGHT_STICK:
            v.kind = Kind::kStick;
            v.press = true;
            v.side = s.index == SDL_GAMEPAD_BUTTON_RIGHT_STICK ? 1 : 0;
            v.label = ps ? (v.side ? "R3" : "L3") : (v.side ? "RS" : "LS");
            v.word = v.label;
            return v;
        case SDL_GAMEPAD_BUTTON_DPAD_UP: v.kind = Kind::kDpad; v.dirs = 1; v.word = "UP"; return v;
        case SDL_GAMEPAD_BUTTON_DPAD_DOWN: v.kind = Kind::kDpad; v.dirs = 2; v.word = "DOWN"; return v;
        case SDL_GAMEPAD_BUTTON_DPAD_LEFT: v.kind = Kind::kDpad; v.dirs = 4; v.word = "LEFT"; return v;
        case SDL_GAMEPAD_BUTTON_DPAD_RIGHT: v.kind = Kind::kDpad; v.dirs = 8; v.word = "RIGHT"; return v;
        default: break;
        }
        v.kind = Kind::kText;
        v.label = v.word = upper(input::glyph_label(set, s));
        return v;
    }
    switch (s.index) {
    case SDL_GAMEPAD_AXIS_LEFT_TRIGGER:
    case SDL_GAMEPAD_AXIS_RIGHT_TRIGGER:
        v.kind = Kind::kTrigger;
        v.side = s.index == SDL_GAMEPAD_AXIS_RIGHT_TRIGGER ? 1 : 0;
        v.label = ps ? (v.side ? "R2" : "L2") : nin ? (v.side ? "ZR" : "ZL") : (v.side ? "RT" : "LT");
        v.word = v.label;
        return v;
    default: {
        v.kind = Kind::kStick;
        v.side = s.index == SDL_GAMEPAD_AXIS_RIGHTX || s.index == SDL_GAMEPAD_AXIS_RIGHTY ? 1 : 0;
        const bool vertical = s.index == SDL_GAMEPAD_AXIS_LEFTY || s.index == SDL_GAMEPAD_AXIS_RIGHTY;
        const bool minus = s.kind == PadSource::kAxisMinus;
        v.dirs = vertical ? (minus ? 1 : 2) : (minus ? 4 : 8);
        v.label = v.side ? "R" : "L";
        v.word = v.side ? "RS" : "LS";
        return v;
    }
    }
}

// ============================================================================ styles

struct Theme {
    Col body0, body1;  // button bodies: top and bottom of the gradient
    Col rim;           // their outline
    Col ink;           // names and marks on them
    Col face[4];       // face button marks by position (south, east, west, north)
    Col tile[4];       // DNA tiles by position
    Col tileOther;     // DNA tiles of other controls
};

const Theme& theme_of(GlyphSet set) {
    static const Theme xbox{hex(0x4A4D53), hex(0x1C1E21), hex(0x060707), hex(0xF4F4F4),
                            {hex(0x7BC943), hex(0xEF4B40), hex(0x4290F2), hex(0xF7C51D)},
                            {hex(0x5FB52C), hex(0xE0392E), hex(0x2F7FE6), hex(0xF2B90C)},
                            hex(0x8A8D93)};
    static const Theme ps{hex(0x484A51), hex(0x1A1B1F), hex(0x060707), hex(0xF4F4F4),
                          {hex(0x92B6F4), hex(0xF3646F), hex(0xE79AD9), hex(0x41D3AA)},
                          {hex(0x5D8FE8), hex(0xE5404E), hex(0xD877C6), hex(0x22B88E)},
                          hex(0x8A8D93)};
    static const Theme nintendo{hex(0x4C4C4C), hex(0x1D1D1D), hex(0x060606), hex(0xF4F4F4),
                                {hex(0xF4F4F4), hex(0xF4F4F4), hex(0xF4F4F4), hex(0xF4F4F4)},
                                {hex(0x8E8E8E), hex(0x8E8E8E), hex(0x8E8E8E), hex(0x8E8E8E)},
                                hex(0x8E8E8E)};
    static const Theme keyboard{hex(0xFAFAFA), hex(0xD4D4D4), hex(0x2E2E2E), hex(0x1E1E1E),
                                {hex(0x1E1E1E), hex(0x1E1E1E), hex(0x1E1E1E), hex(0x1E1E1E)},
                                {hex(0xD8D8D8), hex(0xD8D8D8), hex(0xD8D8D8), hex(0xD8D8D8)},
                                hex(0xD8D8D8)};
    switch (set) {
    case GlyphSet::kPlayStation: return ps;
    case GlyphSet::kNintendo: return nintendo;
    case GlyphSet::kKeyboard: return keyboard;
    default: return xbox;
    }
}

// ============================================================================ glyphs

struct Painter {
    Canvas& cv;
    GlyphSet set;
    const Theme& th;

    // A button body: outline, gradient, a soft highlight along the top.
    void body(const Dist& shape, const Bounds& b, float rimW) {
        fill(cv, b, shape, solid(th.rim));
        const Dist inner = grow(shape, -rimW);
        fill(cv, b, inner, vgrad(th.body0, th.body1, b.y0, b.y1));
        const float y0 = b.y0, y1 = b.y0 + b.h() * 0.55f;
        fill(cv, b, outline(grow(shape, -rimW * 1.9f), rimW * 0.75f), [y0, y1](float, float y) {
            return with_alpha(kWhite, 0.32f * std::clamp((y1 - y) / (y1 - y0), 0.0f, 1.0f));
        });
    }

    TextStyle ink_style(Col c, float weight = 0.2f) const {
        TextStyle st;
        st.fill = solid(c);
        st.weight = weight;
        return st;
    }

    // The PlayStation symbols (position 0..3: cross, circle, square, triangle), `size` across.
    void symbol(int pos, float cx, float cy, float size, const Paint& paint, float extra = 0.0f) {
        const float w = size * 0.16f + extra * 2.0f;
        Dist d;
        switch (pos) {
        case 0: {
            const float a = size * 0.34f;
            d = unite(segment(cx - a, cy - a, cx + a, cy + a, w), segment(cx - a, cy + a, cx + a, cy - a, w));
            break;
        }
        case 1: d = outline(circle(cx, cy, size * 0.36f), w); break;
        case 2: d = outline(rbox(cx, cy, size * 0.33f, size * 0.33f, size * 0.03f), w); break;
        default: {
            const float r = size * 0.44f, oy = cy + size * 0.07f;
            d = outline(polygon({{cx, oy - r}, {cx + r * 0.866f, oy + r * 0.5f}, {cx - r * 0.866f, oy + r * 0.5f}}),
                        w);
            break;
        }
        }
        fill(cv, around(cx, cy, size * 0.6f + w, size * 0.6f + w), d, paint);
    }

    // The mark of a face button: a letter, or the PlayStation symbol.
    void face_mark(int pos, float cx, float cy, float size, Col c) {
        if (set == GlyphSet::kPlayStation) {
            symbol(pos, cx, cy, size * 0.6f, solid(c));
            return;
        }
        static const char* const xboxFace[4] = {"A", "B", "X", "Y"};
        static const char* const nintendoFace[4] = {"B", "A", "Y", "X"};
        const char* letter = set == GlyphSet::kNintendo ? nintendoFace[pos] : xboxFace[pos];
        draw_text(cv, letter, cx - size * 0.4f, cx + size * 0.4f, cy, size * 0.56f, ink_style(c, 0.21f));
    }

    void disc(float cx, float cy, float rx, float ry) {
        const float r = std::min(rx, ry);
        body(ellipse(cx, cy, rx, ry), around(cx, cy, rx, ry), std::max(0.7f, r * 0.085f));
    }

    void face(const Visual& v, const Bounds& b, bool oval) {
        const float m = std::max(0.5f, std::min(b.w(), b.h()) * 0.03f);
        float rx = std::min(b.w(), b.h()) * 0.5f - m, ry = rx;
        if (oval) {
            rx = b.w() * 0.5f - m;
            ry = b.h() * 0.5f - m;
        }
        disc(b.cx(), b.cy(), rx, ry);
        face_mark(v.side, b.cx(), b.cy(), 2.0f * std::min(rx, ry), th.face[v.side]);
    }

    void start(const Visual& v, const Bounds& b) {
        const float d = std::min(b.w(), b.h()) * 0.94f;
        const float cx = b.cx(), cy = b.cy();
        if (set == GlyphSet::kPlayStation) {
            // a small upright pill with three lines
            const float hw = d * 0.3f, hh = d * 0.47f;
            body(rbox(cx, cy, hw, hh, hw), around(cx, cy, hw, hh), std::max(0.7f, d * 0.045f));
            for (int i = -1; i <= 1; ++i) {
                const float y = cy + static_cast<float>(i) * d * 0.15f;
                fill(cv, around(cx, y, hw, d * 0.1f), segment(cx - d * 0.13f, y, cx + d * 0.13f, y, d * 0.065f),
                     solid(th.ink));
            }
            return;
        }
        disc(cx, cy, d * 0.5f, d * 0.5f);
        if (set == GlyphSet::kNintendo) {
            const float a = d * 0.25f, w = d * 0.12f;
            fill(cv, around(cx, cy, d * 0.4f, d * 0.4f),
                 unite(segment(cx - a, cy, cx + a, cy, w), segment(cx, cy - a, cx, cy + a, w)), solid(th.ink));
            return;
        }
        (void)v;
        for (int i = -1; i <= 1; ++i) {
            const float y = cy + static_cast<float>(i) * d * 0.15f;
            fill(cv, around(cx, y, d * 0.35f, d * 0.1f), segment(cx - d * 0.19f, y, cx + d * 0.19f, y, d * 0.07f),
                 solid(th.ink));
        }
    }

    void shoulder(const Visual& v, const Bounds& b) {
        const float w = std::min(b.w(), b.h() * 1.75f) * 0.96f;
        const float h = std::min(b.h() * 0.9f, w * 0.62f);
        const float cx = b.cx(), cy = b.cy();
        body(rbox(cx, cy, w * 0.5f, h * 0.5f, h * 0.42f), around(cx, cy, w * 0.5f, h * 0.5f),
             std::max(0.7f, h * 0.07f));
        draw_text(cv, v.label, cx - w * 0.36f, cx + w * 0.36f, cy, h * 0.52f, ink_style(th.ink, 0.22f));
    }

    void trigger(const Visual& v, const Bounds& b) {
        const float w = std::min(b.w(), b.h() * 1.3f) * 0.96f;
        const float h = std::min(b.h() * 0.96f, w * 0.86f);
        const float cx = b.cx(), cy = b.cy();
        body(rbox(cx, cy, w * 0.5f, h * 0.5f, w * 0.44f, h * 0.16f), around(cx, cy, w * 0.5f, h * 0.5f),
             std::max(0.7f, h * 0.065f));
        draw_text(cv, v.label, cx - w * 0.4f, cx + w * 0.4f, cy + h * 0.1f, h * 0.42f, ink_style(th.ink, 0.22f));
    }

    void stick(const Visual& v, const Bounds& b) {
        const float r = std::min(b.w(), b.h()) * 0.48f;
        const float cx = b.cx(), cy = b.cy();
        disc(cx, cy, r, r);
        const float ri = r * 0.64f;
        // the cap: a lighter dome with a groove around it
        fill(cv, around(cx, cy, ri, ri), circle(cx, cy, ri), solid(th.rim));
        fill(cv, around(cx, cy, ri, ri), circle(cx, cy, ri - std::max(0.6f, r * 0.06f)),
             vgrad(mix(th.body0, kWhite, 0.12f), th.body1, cy - ri, cy + ri));
        if (!v.label.empty())
            draw_text(cv, v.label, cx - ri * 0.8f, cx + ri * 0.8f, cy, ri * (v.label.size() > 1 ? 0.78f : 0.95f),
                      ink_style(th.ink, 0.22f));
        // the directions bound: arrow heads in the ring around the cap
        const float t = (r - ri) * 0.62f, rm = (r + ri) * 0.5f;
        for (int i = 0; i < 4; ++i) {
            if (!(v.dirs & (1 << i))) continue;
            const float dx = i == 2 ? -1.0f : i == 3 ? 1.0f : 0.0f, dy = i == 0 ? -1.0f : i == 1 ? 1.0f : 0.0f;
            const float ax = cx + dx * rm, ay = cy + dy * rm;
            const Pt tip{ax + dx * t * 0.7f, ay + dy * t * 0.7f};
            const Pt l{ax - dx * t * 0.5f - dy * t, ay - dy * t * 0.5f + dx * t};
            const Pt rr{ax - dx * t * 0.5f + dy * t, ay - dy * t * 0.5f - dx * t};
            fill(cv, around(ax, ay, t * 1.5f, t * 1.5f), polygon({tip, l, rr}), solid(th.ink));
        }
    }

    void dpad(const Visual& v, const Bounds& b) {
        const float d = std::min(b.w(), b.h()) * 0.96f;
        const float a = d * 0.19f, l = d * 0.48f;
        const float cx = b.cx(), cy = b.cy();
        body(unite(rbox(cx, cy, l, a, a * 0.35f), rbox(cx, cy, a, l, a * 0.35f)), around(cx, cy, l, l),
             std::max(0.7f, d * 0.04f));
        for (int i = 0; i < 4; ++i) {
            const bool on = v.dirs == 0 || (v.dirs & (1 << i));
            const float dx = i == 2 ? -1.0f : i == 3 ? 1.0f : 0.0f, dy = i == 0 ? -1.0f : i == 1 ? 1.0f : 0.0f;
            const float ax = cx + dx * l * 0.62f, ay = cy + dy * l * 0.62f, t = a * 0.62f;
            const Pt tip{ax + dx * t, ay + dy * t};
            const Pt p1{ax - dx * t * 0.5f - dy * t, ay - dy * t * 0.5f + dx * t};
            const Pt p2{ax - dx * t * 0.5f + dy * t, ay - dy * t * 0.5f - dx * t};
            fill(cv, around(ax, ay, t * 1.6f, t * 1.6f), polygon({tip, p1, p2}),
                 solid(with_alpha(th.ink, on ? (v.dirs == 0 ? 0.8f : 1.0f) : 0.25f)));
        }
    }

    // A key cap `w` x `h` around (cx, cy) with `text` on it.
    void key(float cx, float cy, float w, float h, const std::string& text) {
        const float r = h * 0.2f, rim = std::max(0.6f, h * 0.06f);
        const Bounds b = around(cx, cy, w * 0.5f, h * 0.5f);
        fill(cv, b, rbox(cx, cy, w * 0.5f, h * 0.5f, r), solid(th.rim));
        fill(cv, b, rbox(cx, cy, w * 0.5f - rim, h * 0.5f - rim, r - rim * 0.5f),
             vgrad(hex(0xB4B4B4), hex(0x8E8E8E), b.y0, b.y1));
        const float lip = h * 0.1f;
        const float fw = w * 0.5f - rim * 1.9f, fh = h * 0.5f - rim * 1.9f - lip * 0.5f;
        fill(cv, b, rbox(cx, cy - lip * 0.5f, fw, fh, std::max(0.3f, r - rim)), vgrad(th.body0, th.body1, b.y0, b.y1));
        const size_t n = utf32(text).size();
        const float inkH = h * (n <= 1 ? 0.46f : n == 2 ? 0.38f : 0.3f);
        draw_text(cv, text, cx - fw * 0.88f, cx + fw * 0.88f, cy - lip * 0.5f, inkH, ink_style(th.ink, 0.2f));
    }

    void key_visual(const Visual& v, const Bounds& b) {
        const float h = std::min(b.w(), b.h()) * 0.96f;
        float w = h;
        const size_t n = utf32(v.label).size();
        if (n > 2 && b.w() > b.h()) w = std::min(b.w() * 0.96f, h * (0.55f + 0.3f * static_cast<float>(n)));
        key(b.cx(), b.cy(), w, h, v.label);
    }

    void keys(const Visual& v, const Bounds& b) {
        const float s = std::min(b.w() / 3.0f, b.h() / 2.0f);
        const float c = s * 0.95f;
        const float cx = b.cx(), cy = b.cy();
        const Pt at[4] = {{cx, cy - s * 0.5f}, {cx, cy + s * 0.5f}, {cx - s, cy + s * 0.5f}, {cx + s, cy + s * 0.5f}};
        for (int i = 0; i < 4; ++i) {
            if (v.keys[i]) {
                key(at[i].x, at[i].y, c, c, key_cap(v.keys[i]));
                continue;
            }
            // a direction without a key: only the faint outline of where its key would be
            const float h = c * 0.5f;
            const Dist cap = rbox(at[i].x, at[i].y, h * 0.9f, h * 0.9f, h * 0.35f);
            fill(cv, around(at[i].x, at[i].y, h, h), outline(cap, std::max(0.5f, c * 0.06f)),
                 solid(with_alpha(th.rim, 0.45f)));
        }
    }

    void text_disc(const Visual& v, const Bounds& b) {
        const float r = std::min(b.w(), b.h()) * 0.48f;
        disc(b.cx(), b.cy(), r, r);
        draw_text(cv, v.label, b.cx() - r * 0.75f, b.cx() + r * 0.75f, b.cy(), r * 0.7f, ink_style(th.ink, 0.2f));
    }

    // The "none" sign (a ring with a bar across) of radius r: an input with no binding.
    static Dist none_sign(float cx, float cy, float r, float stroke) {
        const float d = r * 0.7071f;
        return unite(outline(circle(cx, cy, r), stroke), segment(cx - d, cy - d, cx + d, cy + d, stroke));
    }

    // An input with no binding on the device: a faint flat disc with the none sign, so it cannot be
    // read as a key or a button to press.
    void none(const Bounds& b) {
        const float r = std::min(b.w(), b.h()) * 0.46f;
        const float cx = b.cx(), cy = b.cy();
        const Bounds bb = around(cx, cy, r, r);
        fill(cv, bb, circle(cx, cy, r), solid(with_alpha(th.rim, 0.55f)));
        fill(cv, bb, circle(cx, cy, r - std::max(0.6f, r * 0.08f)), solid(with_alpha(th.body1, 0.55f)));
        const float rs = r * 0.56f, stroke = std::max(0.9f, r * 0.15f);
        fill(cv, around(cx, cy, rs + stroke, rs + stroke), none_sign(cx, cy, rs, stroke), solid(with_alpha(th.ink, 0.85f)));
    }

    void visual(const Visual& v, const Bounds& b, bool oval = false) {
        switch (v.kind) {
        case Kind::kNone: none(b); break;
        case Kind::kFace: face(v, b, oval); break;
        case Kind::kStart: start(v, b); break;
        case Kind::kShoulder: shoulder(v, b); break;
        case Kind::kTrigger: trigger(v, b); break;
        case Kind::kStick: stick(v, b); break;
        case Kind::kDpad: dpad(v, b); break;
        case Kind::kKey: key_visual(v, b); break;
        case Kind::kKeys: keys(v, b); break;
        default: text_disc(v, b); break;
        }
    }

    // A hexagonal DNA tile in `b` (the original's 32 x 24 cell) in one of three states.
    void tile(const Visual& v, const Bounds& b, int state) {
        const bool keyboard = set == GlyphSet::kKeyboard;
        const Col base = v.kind == Kind::kFace && !keyboard ? th.tile[v.side] : th.tileOther;
        const float sx = b.w() / 32.0f, sy = b.h() / 24.0f;
        auto P = [&](float x, float y) { return Pt{b.x0 + x * sx, b.y0 + y * sy}; };
        const Dist hexagon = convex({P(6.5f, 0.5f), P(25.5f, 0.5f), P(31.5f, 9.5f), P(31.5f, 14.5f), P(25.5f, 23.5f),
                                     P(6.5f, 23.5f), P(0.5f, 14.5f), P(0.5f, 9.5f)});
        Col fillCol = base, mark;
        switch (state) {
        case 1:  // dark
            fillCol = dim(base, 0.4f);
            mark = mix(base, kWhite, 0.15f);
            break;
        case 2:  // bright
            fillCol = mix(base, kWhite, 0.55f);
            mark = dim(base, luma(base) > 0.6f ? 0.3f : 0.55f);
            break;
        default:
            mark = dim(base, 0.28f);  // dark marks, as the game's own tiles
            break;
        }
        if (keyboard) mark = state == 1 ? hex(0xE6E6E6) : th.ink;
        fill(cv, b, hexagon, solid(dim(fillCol, 0.5f)));
        fill(cv, b, grow(hexagon, -std::max(0.7f, sy * 1.2f)),
             vgrad(mix(fillCol, kWhite, 0.25f), dim(fillCol, 0.82f), b.y0, b.y1));
        const float size = b.h();
        if (v.kind == Kind::kNone) {
            const float rs = size * 0.27f, stroke = std::max(0.8f, size * 0.08f);
            fill(cv, around(b.cx(), b.cy(), rs + stroke, rs + stroke), none_sign(b.cx(), b.cy(), rs, stroke), solid(mark));
            return;
        }
        if (v.kind == Kind::kFace && set == GlyphSet::kPlayStation) {
            symbol(v.side, b.cx(), b.cy(), size * 0.5f, solid(mark));
            return;
        }
        if (v.kind == Kind::kStart && set != GlyphSet::kNintendo && !keyboard) {
            for (int i = -1; i <= 1; ++i) {
                const float y = b.cy() + static_cast<float>(i) * size * 0.15f;
                fill(cv, around(b.cx(), y, size * 0.4f, size * 0.1f),
                     segment(b.cx() - size * 0.2f, y, b.cx() + size * 0.2f, y, size * 0.07f), solid(mark));
            }
            return;
        }
        const std::string& text = v.label.empty() ? v.word : v.label;
        const size_t n = utf32(text).size();
        draw_text(cv, text, b.x0 + b.w() * 0.22f, b.x1 - b.w() * 0.22f, b.cy(), size * (n <= 1 ? 0.5f : 0.38f),
                  ink_style(mark, 0.22f));
    }

    // A plain letter in the surrounding art (the name of the control) in that art's colours.
    void letter(const Visual& v, const Bounds& b, int scheme) {
        TextStyle st;
        if (scheme == 1) {  // the green arrow plates of X's room
            st.fill = solid(hex(0x084A29));
            st.outline = hex(0xA5FF73);
            st.outlineW = 1.0f;
        } else {  // the orange menu letters
            st.fill = vgrad(hex(0xCB9C00), hex(0x7A5600), b.y0, b.y1);
            st.outline = hex(0x000000);
            st.outlineW = 1.1f;
        }
        st.weight = 0.24f;
        float inkH = b.h() - st.outlineW * 2.0f - 0.4f;
        if (v.kind == Kind::kNone) {
            const float rs = std::min(b.w(), inkH) * 0.36f, stroke = std::max(1.0f, inkH * 0.13f);
            const Bounds nb = around(b.cx(), b.cy(), rs + stroke + st.outlineW, rs + stroke + st.outlineW);
            fill(cv, nb, grow(none_sign(b.cx(), b.cy(), rs, stroke), st.outlineW), solid(st.outline));
            fill(cv, nb, none_sign(b.cx(), b.cy(), rs, stroke), st.fill);
            return;
        }
        if (v.kind == Kind::kFace && set == GlyphSet::kPlayStation) {
            const float size = inkH * 1.05f;
            symbol(v.side, b.cx(), b.cy(), size, solid(st.outline), st.outlineW);
            symbol(v.side, b.cx(), b.cy(), size, st.fill);
            return;
        }
        std::string text = v.label.empty() ? v.word : v.label;
        if (v.kind == Kind::kStart && set == GlyphSet::kXbox) text = "≡";
        if (utf32(text).size() > 1) inkH *= 0.72f;  // two letters where one was: smaller, not squeezed
        draw_text(cv, text, b.x0 + st.outlineW * 0.5f, b.x1 - st.outlineW * 0.5f, b.cy(), inkH, st);
    }

    // The word START replaced by the control's name, or its glyph when that has no word.
    void word(const Visual& v, const Bounds& b, int scheme, Align align) {
        TextStyle st;
        float inkH = b.h();
        if (scheme == 1) {  // the white italic of the DNA Change screen, soft shadow below
            st.fill = solid(hex(0xFFFFFF));
            st.shadow = hex(0x202020, 0.45f);
            st.shadowX = 0.6f;
            st.shadowY = 1.2f;
            st.shear = 0.3f;
            st.weight = 0.17f;
            inkH -= 1.5f;
        } else {  // the title screen: white, grey towards the bottom, black outline
            st.fill = vgrad(hex(0xF2F2F2), hex(0x9C9C9C), b.y0 + b.h() * 0.4f, b.y1);
            st.outline = hex(0x000000);
            st.outlineW = 1.1f;
            st.weight = 0.2f;
            inkH -= 2.2f;
        }
        if (v.word.empty() || (v.kind == Kind::kFace && set == GlyphSet::kPlayStation)) {
            const float d = b.h();
            const float cx = align == Align::kLeft ? b.x0 + d * 0.5f : align == Align::kRight ? b.x1 - d * 0.5f : b.cx();
            visual(v, around(cx, b.cy(), d * 0.5f, d * 0.5f));
            return;
        }
        draw_text(cv, v.word, b.x0, b.x1, b.cy(), inkH, st, align);
    }
};

// ============================================================================ the glyph table

enum class Slot : u8 {
    kButton,  // the control's glyph fitted into the box
    kOval,    // the same, a face button drawn as a wide oval (the X charge prompt)
    kTile,    // a DNA tile (style: 0 normal, 1 dark, 2 bright)
    kLetter,  // a plain letter in the art (style: 0 orange menu letter, 1 green plate)
    kWord     // the word START (style: 0 title screen, 1 DNA Change italic)
};
// How the old image goes: made transparent (the separate sprite cells), or, where it lies on other
// art, every pixel of the area whose colour does not occur around the area is filled in from its
// surroundings. kPlate (a letter on a smooth plate whose light rim has the letter's outline
// colour): also every light pixel that touches no dark one (the outline and its anti-aliasing,
// not the rim along the plate's border), and the filled pixels are smoothed afterwards.
enum class Clear : u8 { kNone, kTransparent, kInpaint, kPlate };

struct Rect {
    u8 input;          // input::Control (kA..kR), kInStick or kInCStick
    Slot slot;
    Bounds box;        // where the new glyph goes
    Clear clear = Clear::kTransparent;
    Bounds area{};     // what is cleared (empty: the box)
    u8 style = 0;
    Align align = Align::kCenter;
    u8 languages = 7;  // bit 0 English, 1 French, 2 German
};

struct Page {
    const char* name;
    u16 w, h;
    std::vector<Rect> rects;
};

const std::vector<Page>& pages() {
    using C = input::Control;
    static const std::vector<Page> table = [] {
        std::vector<Page> p;
        const Clear T = Clear::kTransparent, I = Clear::kInpaint;
        // A. the font icons of the texts (codes 0x20B..0x214), one 24 x 24 column each
        {
            Page pg{"icon24", 512, 24, {}};
            const u8 order[10] = {C::kA, C::kB, C::kY, C::kX, C::kL, C::kR, C::kZ, kInCStick, kInStick, C::kStart};
            for (int k = 0; k < 10; ++k) {
                const float x = 24.0f * static_cast<float>(k);
                pg.rects.push_back({order[k], Slot::kButton, {x + 0.5f, 0.5f, x + 23.5f, 23.5f}, T, {x, 0, x + 24, 24}});
            }
            p.push_back(std::move(pg));
        }
        // B. the battle HUD: sub weapon Y / X kidneys on the blue bar, A, B, the Action Trigger R
        // and the Rotation L in their frames
        p.push_back({"bwin_w01", 512, 128,
                     {{C::kY, Slot::kButton, {174.5f, 2.5f, 191.5f, 19.5f}, I, {171, 4, 196, 19}},
                      {C::kX, Slot::kButton, {208.5f, 20.0f, 225.5f, 37.0f}, I, {208, 18, 228, 39}},
                      {C::kA, Slot::kButton, {404.0f, 6.0f, 428.0f, 30.0f}, I, {402, 4, 431, 32}},
                      {C::kB, Slot::kButton, {56.5f, 50.5f, 74.5f, 68.5f}, I, {55, 49, 77, 70}},
                      {C::kR, Slot::kButton, {91.0f, 49.0f, 122.0f, 64.0f}, I, {87, 49, 125, 64}},
                      {C::kL, Slot::kButton, {364.0f, 95.0f, 395.0f, 110.0f}, I, {364, 95, 397, 109}}}});
        // C. the Action Trigger mini games
        p.push_back({"at_p00", 512, 512, {{C::kA, Slot::kOval, {442, 90, 510, 134}, T, {440, 88, 512, 136}}}});
        p.push_back({"at_p01", 512, 512, {{C::kA, Slot::kButton, {448.5f, 0.5f, 471.5f, 23.5f}, T, {448, 0, 472, 24}}}});
        {
            Page pg{"at_p03", 512, 512, {}};
            const u8 order[4] = {C::kA, C::kY, C::kX, C::kB};
            for (int i = 0; i < 4; ++i) {
                const float x = 328.0f + 32.0f * static_cast<float>(i);
                pg.rects.push_back({order[i], Slot::kButton, {x + 0.5f, 96.5f, x + 31.5f, 127.5f}, T, {x, 96, x + 32, 128}});
            }
            p.push_back(std::move(pg));
        }
        p.push_back({"at_p05", 512, 512, {{kInCStick, Slot::kButton, {218, 100, 302, 188}, T, {216, 96, 304, 192}}}});
        {
            Page pg{"at_p06", 512, 512, {}};
            const u8 order[4] = {C::kA, C::kB, C::kX, C::kY};
            for (int state = 0; state < 3; ++state)
                for (int i = 0; i < 4; ++i) {
                    const float x = 328.0f + 32.0f * static_cast<float>(i), y = 96.0f + 24.0f * static_cast<float>(state);
                    pg.rects.push_back({order[i], Slot::kTile, {x, y, x + 32, y + 24}, T, {}, static_cast<u8>(state)});
                }
            // "START : Reset" (pattern 388): the word per language, next to the colon
            pg.rects.push_back({C::kStart, Slot::kWord, {2, 6, 106, 26}, T, {0, 3, 108, 29}, 1,
                                Align::kRight, 1});
            pg.rects.push_back({C::kStart, Slot::kWord, {6, 6, 98, 24}, T, {3, 3, 99, 29}, 1,
                                Align::kRight, 2});
            pg.rects.push_back({C::kStart, Slot::kWord, {2, 6, 101, 26}, T, {0, 3, 102, 29}, 1,
                                Align::kRight, 4});
            p.push_back(std::move(pg));
        }
        p.push_back({"at_p08", 512, 512,
                     {{C::kA, Slot::kButton, {129, 81, 175, 127}, T, {128, 80, 176, 128}},
                      {C::kX, Slot::kButton, {177, 85, 223, 131}, T, {176, 80, 224, 136}},
                      {C::kY, Slot::kButton, {225, 85, 271, 131}, T, {224, 80, 272, 136}}}});
        p.push_back({"at_p09", 512, 512,
                     {{C::kA, Slot::kButton, {281, 49, 327, 95}, T, {280, 48, 328, 96}},
                      {C::kX, Slot::kButton, {329, 53, 375, 99}, T, {328, 48, 376, 104}},
                      {C::kY, Slot::kButton, {377, 53, 423, 99}, T, {376, 48, 424, 104}}}});
        // D. field and menus
        p.push_back({"swin_c01", 256, 349,
                     {{C::kA, Slot::kButton, {155.5f, 224.5f, 174.5f, 243.5f}, T, {155, 224, 175, 244}},
                      {C::kY, Slot::kButton, {0.5f, 276.5f, 19.5f, 295.5f}, T, {0, 276, 20, 296}},
                      {C::kX, Slot::kButton, {0.5f, 296.5f, 19.5f, 315.5f}, T, {0, 296, 20, 316}},
                      {C::kX, Slot::kLetter, {126, 175, 141, 192}, T},
                      {C::kY, Slot::kLetter, {144, 175, 159, 192}, T}}});
        p.push_back({"swin_w03", 296, 296,
                     {{C::kL, Slot::kButton, {5, 4, 34, 30}, T, {3, 2, 35, 30}},
                      {C::kR, Slot::kButton, {264, 4, 293, 30}, T, {263, 2, 295, 30}}}});
        // (the areas: each old letter with its outline and one texel more, so the ring around an area
        // holds only the plate's own colours)
        p.push_back({"room00", 512, 512,
                     {{C::kL, Slot::kLetter, {11.5f, 211.0f, 26.0f, 230.0f}, Clear::kPlate, {13, 212, 29, 231}, 1},
                      {C::kR, Slot::kLetter, {43.0f, 211.0f, 57.5f, 230.0f}, Clear::kPlate, {44, 211, 59, 229}, 1}}});
        // the help window's "Set [Z] Button" bar: the Z box sits elsewhere in each language
        p.push_back({"help_2a", 272, 18,
                     {{C::kZ, Slot::kButton, {33.5f, 3.0f, 48.5f, 14.0f}, I, {34, 4, 48, 14}, 0, Align::kCenter, 1},
                      {C::kZ, Slot::kButton, {79.5f, 3.0f, 94.5f, 14.0f}, I, {80, 4, 94, 14}, 0, Align::kCenter, 2},
                      {C::kZ, Slot::kButton, {18.5f, 3.0f, 33.5f, 14.0f}, I, {19, 4, 33, 14}, 0, Align::kCenter, 4}}});
        // E. the title screen's "Press START" per language
        p.push_back({"title_p0", 256, 100,
                     {{C::kStart, Slot::kWord, {81, 81, 166, 99}, T, {76, 79, 168, 100}, 0, Align::kLeft, 1},
                      {C::kStart, Slot::kWord, {154, 81, 238, 99}, T, {150, 79, 240, 100}, 0, Align::kLeft, 2},
                      {C::kStart, Slot::kWord, {1, 80, 86, 98}, T, {0, 79, 90, 100}, 0, Align::kRight, 4}}});
        return p;
    }();
    return table;
}

const Page* find_page(const std::string& name, int w, int h) {
    for (const Page& p : pages())
        if (name == p.name && p.w == w && p.h == h) return &p;
    return nullptr;
}

// ============================================================================ patching

// The cleared areas of a page at 1x: transparent, or the old image's pixels (the colours that do
// not occur in a 2-texel ring around the area) filled in from the art around them, layer by layer
// from the edge inwards, each pixel the average of its finished neighbours.
void clear_areas(std::vector<u32>& px, int w, int h, const Page& page, int lang) {
    for (const Rect& r : page.rects) {
        if (!(r.languages & (1 << lang)) || r.clear == Clear::kNone) continue;
        const Bounds a = r.area.empty() ? r.box : r.area;
        const int x0 = std::max(0, static_cast<int>(std::floor(a.x0))), x1 = std::min(w, static_cast<int>(std::ceil(a.x1)));
        const int y0 = std::max(0, static_cast<int>(std::floor(a.y0))), y1 = std::min(h, static_cast<int>(std::ceil(a.y1)));
        if (r.clear == Clear::kTransparent) {
            for (int y = y0; y < y1; ++y)
                for (int x = x0; x < x1; ++x) px[static_cast<size_t>(y) * w + x] = 0;
            continue;
        }
        std::vector<u32> around;
        for (int y = std::max(0, y0 - 2); y < std::min(h, y1 + 2); ++y)
            for (int x = std::max(0, x0 - 2); x < std::min(w, x1 + 2); ++x)
                if (x < x0 || x >= x1 || y < y0 || y >= y1) around.push_back(px[static_cast<size_t>(y) * w + x]);
        std::sort(around.begin(), around.end());
        std::vector<u8> unknown(static_cast<size_t>(w) * h, 0);
        std::vector<std::pair<int, int>> todo;
        for (int y = y0; y < y1; ++y)
            for (int x = x0; x < x1; ++x)
                if (!std::binary_search(around.begin(), around.end(), px[static_cast<size_t>(y) * w + x])) {
                    todo.push_back({x, y});
                    unknown[static_cast<size_t>(y) * w + x] = 1;
                }
        if (r.clear == Clear::kPlate) {
            // light pixels away from the plate's dark border: the old letter's outline
            for (int y = y0; y < y1; ++y)
                for (int x = x0; x < x1; ++x) {
                    const size_t i = static_cast<size_t>(y) * w + x;
                    if (unknown[i] || luma(unpack(px[i])) < 175.0f / 255.0f) continue;
                    bool nearDark = false;
                    for (int dy = -1; dy <= 1 && !nearDark; ++dy)
                        for (int dx = -1; dx <= 1; ++dx) {
                            const int nx = x + dx, ny = y + dy;
                            if (nx < 0 || ny < 0 || nx >= w || ny >= h) continue;
                            const Col c = unpack(px[static_cast<size_t>(ny) * w + nx]);
                            if (c.a >= 1.0f && luma(c) < 90.0f / 255.0f) {
                                nearDark = true;
                                break;
                            }
                        }
                    if (nearDark) continue;
                    todo.push_back({x, y});
                    unknown[i] = 1;
                }
        }
        const std::vector<std::pair<int, int>> filled = todo;
        while (!todo.empty()) {
            std::vector<std::pair<size_t, u32>> done;
            std::vector<std::pair<int, int>> next;
            for (auto [x, y] : todo) {
                float s[4] = {}, n = 0.0f;
                for (int dy = -1; dy <= 1; ++dy)
                    for (int dx = -1; dx <= 1; ++dx) {
                        const int nx = x + dx, ny = y + dy;
                        if ((!dx && !dy) || nx < 0 || ny < 0 || nx >= w || ny >= h) continue;
                        if (unknown[static_cast<size_t>(ny) * w + nx]) continue;
                        const float wgt = dx && dy ? 0.7f : 1.0f;
                        const Col c = unpack(px[static_cast<size_t>(ny) * w + nx]);
                        s[0] += c.r * c.a * wgt;
                        s[1] += c.g * c.a * wgt;
                        s[2] += c.b * c.a * wgt;
                        s[3] += c.a * wgt;
                        n += wgt;
                    }
                if (n == 0.0f) {
                    next.push_back({x, y});
                    continue;
                }
                const float al = s[3] / n;
                const Col c = al > 0.0f ? Col{s[0] / s[3], s[1] / s[3], s[2] / s[3], al} : Col{};
                done.push_back({static_cast<size_t>(y) * w + x, pack(c)});
            }
            if (done.empty()) break;
            for (auto [i, c] : done) {
                px[i] = c;
                unknown[i] = 0;
            }
            todo.swap(next);
        }
        if (r.clear != Clear::kPlate) continue;
        // smoothed: each filled pixel the mean of its four neighbours, until the fill is an even blend
        // of the plate around it (no blotches of the layers)
        std::vector<Col> cur(filled.size()), nxt(filled.size());
        std::vector<int> index(static_cast<size_t>(w) * h, -1);
        for (size_t k = 0; k < filled.size(); ++k) {
            const size_t i = static_cast<size_t>(filled[k].second) * w + filled[k].first;
            index[i] = static_cast<int>(k);
            cur[k] = unpack(px[i]);
        }
        auto at = [&](int x, int y) {
            x = std::clamp(x, 0, w - 1);
            y = std::clamp(y, 0, h - 1);
            const int k = index[static_cast<size_t>(y) * w + x];
            return k >= 0 ? cur[static_cast<size_t>(k)] : unpack(px[static_cast<size_t>(y) * w + x]);
        };
        for (int it = 0; it < 200; ++it) {
            for (size_t k = 0; k < filled.size(); ++k) {
                const auto [x, y] = filled[k];
                const Col a = at(x - 1, y), b = at(x + 1, y), c = at(x, y - 1), d = at(x, y + 1);
                nxt[k] = {(a.r + b.r + c.r + d.r) * 0.25f, (a.g + b.g + c.g + d.g) * 0.25f,
                          (a.b + b.b + c.b + d.b) * 0.25f, (a.a + b.a + c.a + d.a) * 0.25f};
            }
            cur.swap(nxt);
        }
        for (size_t k = 0; k < filled.size(); ++k)
            px[static_cast<size_t>(filled[k].second) * w + filled[k].first] = pack(cur[k]);
    }
}

void patch_page(const Page& page, int lang, const GlyphState& g, const u32* src, int w, int h, int k,
                std::vector<u32>& out) {
    std::vector<u32> base(src, src + static_cast<size_t>(w) * h);
    clear_areas(base, w, h, page, lang);
    const int pw = w * k, ph = h * k;
    out.resize(static_cast<size_t>(pw) * ph);
    for (int y = 0; y < h; ++y) {
        const u32* row = &base[static_cast<size_t>(y) * w];
        u32* dst = &out[static_cast<size_t>(y) * k * pw];
        for (int x = 0; x < w; ++x)
            for (int i = 0; i < k; ++i) dst[x * k + i] = row[x];
        for (int j = 1; j < k; ++j) std::memcpy(dst + static_cast<size_t>(j) * pw, dst, sizeof(u32) * pw);
    }
    Canvas cv{out.data(), pw, ph, k, {}};
    Painter pt{cv, g.set, theme_of(g.set)};
    for (const Rect& r : page.rects) {
        if (!(r.languages & (1 << lang))) continue;
        const Visual v = visual_of(g, r.input);
        const Bounds a = r.area.empty() ? r.box : r.area;
        cv.clip = {std::min(a.x0, r.box.x0), std::min(a.y0, r.box.y0), std::max(a.x1, r.box.x1), std::max(a.y1, r.box.y1)};
        switch (r.slot) {
        case Slot::kButton: pt.visual(v, r.box); break;
        case Slot::kOval: pt.visual(v, r.box, true); break;
        case Slot::kTile: pt.tile(v, r.box, r.style); break;
        case Slot::kLetter: pt.letter(v, r.box, r.style); break;
        case Slot::kWord: pt.word(v, r.box, r.style, r.align); break;
        }
    }
}

// ---- tags

struct Tag {
    const Page* page;
    u8 lang;
};
std::map<const void*, Tag> g_tags;

std::string name_of(u64 id) {
    std::string s;
    for (int i = 0; i < 8 && (id >> (8 * i)) & 0xFF; ++i) s.push_back(static_cast<char>((id >> (8 * i)) & 0xFF));
    return s;
}

int upload_scale() {
    const int s = gxi::efb_scale();
    return s >= 4 ? 4 : s >= 2 ? 2 : 1;
}

// ---- the text patch: common mes[18] "Hold START for 2 seconds to skip" (E, F and G spell START
// with the same five codes); the word becomes the START icon (code 0x214).

constexpr u16 kStartWord[5] = {0x00AE, 0x00AF, 0x009C, 0x00AD, 0x00AF};
constexpr u16 kStartIcon = 0x0214;
constexpr int kSkipMessage = 18;

struct MesPatch {
    u8* rec;    // the message's 32-byte info record (+2: its code count)
    u8* codes;  // its first code
    std::vector<u16> original;
    size_t at;  // where the word starts
    bool applied = false;
};
std::vector<MesPatch> g_mes;

bool mes_matches(const MesPatch& m, bool patched) {
    const size_t n = m.original.size();
    if (rd16(m.rec + 2) != (patched ? n - 4 : n)) return false;
    for (size_t i = 0, j = 0; i < n; ++i) {
        if (patched && i > m.at && i < m.at + 5) continue;
        const u16 want = patched && i == m.at ? kStartIcon : m.original[i];
        if (rd16(m.codes + 2 * j++) != want) return false;
    }
    return true;
}

void mes_apply(MesPatch& m, bool on) {
    if (m.applied == on || !mes_matches(m, m.applied)) return;
    const size_t n = m.original.size();
    if (on) {
        size_t j = 0;
        for (size_t i = 0; i < n; ++i) {
            if (i > m.at && i < m.at + 5) continue;
            wr16(m.codes + 2 * j++, i == m.at ? kStartIcon : m.original[i]);
        }
        wr16(m.rec + 2, static_cast<u16>(n - 4));
    } else {
        for (size_t i = 0; i < n; ++i) wr16(m.codes + 2 * i, m.original[i]);
        wr16(m.rec + 2, static_cast<u16>(n));
    }
    m.applied = on;
}

bool prompts_replaced() { return input::glyphs().set != GlyphSet::kGameCube; }

}  // namespace

// ============================================================================ API

u32 key() {
    if (!prompts_replaced()) return 0;
    return (input::glyph_generation() << 3) | static_cast<u32>(upload_scale());
}

bool tagged(const void* image) { return g_tags.count(image) != 0; }

bool patch(const void* image, int w, int h, int, const std::vector<u32>& pixels, std::vector<u32>& out, int& outScale) {
    if (!prompts_replaced()) return false;
    const auto it = g_tags.find(image);
    if (it == g_tags.end() || it->second.page->w != w || it->second.page->h != h) return false;
    outScale = upload_scale();
    const u64 t0 = SDL_GetPerformanceCounter();
    patch_page(*it->second.page, it->second.lang, input::glyphs(), pixels.data(), w, h, outScale, out);
    log_info("button prompts: %s %s (%dx%d) in %.1f ms", glyph_set_name(input::glyphs().set), it->second.page->name,
             w * outScale, h * outScale,
             static_cast<double>(SDL_GetPerformanceCounter() - t0) * 1000.0 / static_cast<double>(SDL_GetPerformanceFrequency()));
    return true;
}

void untag(const void* start, u32 size) {
    const u8* lo = static_cast<const u8*>(start);
    const u8* hi = lo + size;
    g_tags.erase(g_tags.lower_bound(lo), g_tags.lower_bound(hi));
    std::erase_if(g_mes, [&](const MesPatch& m) {
        const u8* end = m.codes + 2 * m.original.size();
        return (m.rec < hi && m.rec + 32 > lo) || (m.codes < hi && end > lo);
    });
}

void frame() {
    const bool on = prompts_replaced();
    for (MesPatch& m : g_mes) mes_apply(m, on);
}

}  // namespace glyphs

void gx_tag_texture(const void* image, u64 name, int index, int width, int height, int language) {
    using namespace glyphs;
    const Page* page = index == 0 ? find_page(name_of(name), width, height) : nullptr;
    if (!page) {
        g_tags.erase(image);
        return;
    }
    g_tags[image] = {page, static_cast<u8>(std::clamp(language, 0, 2))};
    gxi::texture_tagged(image);
}

void gx_tag_messages(u64 name, void* info, void* codes, int count, int) {
    using namespace glyphs;
    if (name_of(name) != "common" || count <= kSkipMessage || !info || !codes) return;
    u8* rec = static_cast<u8*>(info) + 32 * kSkipMessage;
    const u16 off = rd16(rec), n = rd16(rec + 2);
    u8* first = static_cast<u8*>(codes) + 2 * off;
    MesPatch m{rec, first, {}, 0};
    for (u16 i = 0; i < n; ++i) m.original.push_back(rd16(first + 2 * i));
    const auto it = std::search(m.original.begin(), m.original.end(), std::begin(kStartWord), std::end(kStartWord));
    if (it == m.original.end()) return;
    m.at = static_cast<size_t>(it - m.original.begin());
    std::erase_if(g_mes, [&](const MesPatch& o) { return o.rec == rec; });
    g_mes.push_back(std::move(m));
    mes_apply(g_mes.back(), prompts_replaced());
}

// ============================================================================ --glyph-sheet

namespace glyphs {
namespace {

std::vector<u8> read_file(const std::filesystem::path& p) {
    std::ifstream f(p, std::ios::binary);
    return std::vector<u8>((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
}

// The first image of the TPL chunk `name` in an archive, decoded.
bool load_image(const std::vector<u8>& d, const std::string& name, std::vector<u32>& px, int& w, int& h) {
    size_t off = 0;
    while (off + 32 <= d.size()) {
        const u64 id = (static_cast<u64>(rd32(&d[off])) << 32) | rd32(&d[off + 4]);
        const u16 type = rd16(&d[off + 10]);
        const u32 size = rd32(&d[off + 12]);
        if (id == 0 && size == 0) break;
        const size_t at = off + 32;
        if (type == 0 && name_of(id) == name && at + 12 <= d.size() && rd32(&d[at]) == 0x0020AF30) {
            const u8* tpl = &d[at];
            const u32 table = rd32(tpl + 8);
            const u32 io = rd32(tpl + table), po = rd32(tpl + table + 4);
            h = rd16(tpl + io);
            w = rd16(tpl + io + 2);
            const int fmt = static_cast<int>(rd32(tpl + io + 4));
            const u8* data = tpl + rd32(tpl + io + 8);
            const u8* lut = po ? tpl + rd32(tpl + po + 8) : nullptr;
            const int lutFmt = po ? static_cast<int>(rd32(tpl + po + 4)) : 0;
            gxi::texture_decode(data, fmt, w, h, lut, lutFmt, px);
            return true;
        }
        off = at + size;
        if (size == 0 && type == 0) break;
    }
    return false;
}

}  // namespace

int sheet(const std::filesystem::path& gameRoot, const std::filesystem::path& out) {
    struct Source {
        const char* page;
        const char* files[3];  // English, French, German
    };
    static const Source sources[] = {
        {"icon24", {"commonE.arc", "commonF.arc", "commonG.arc"}},
        {"bwin_w01", {"battle/en/b_com.arc", "battle/fr/b_com.arc", "battle/ge/b_com.arc"}},
        {"at_p00", {"battle/en/pl00_at.arc", "battle/fr/pl00_at.arc", "battle/ge/pl00_at.arc"}},
        {"at_p01", {"battle/en/pl01_at.arc", "battle/fr/pl01_at.arc", "battle/ge/pl01_at.arc"}},
        {"at_p03", {"battle/en/pl03_at.arc", "battle/fr/pl03_at.arc", "battle/ge/pl03_at.arc"}},
        {"at_p05", {"battle/en/pl05_at.arc", "battle/fr/pl05_at.arc", "battle/ge/pl05_at.arc"}},
        {"at_p06", {"battle/en/pl06_at.arc", "battle/fr/pl06_at.arc", "battle/ge/pl06_at.arc"}},
        {"at_p08", {"battle/en/pl08_at.arc", "battle/fr/pl08_at.arc", "battle/ge/pl08_at.arc"}},
        {"at_p09", {"battle/en/pl09_at.arc", "battle/fr/pl09_at.arc", "battle/ge/pl09_at.arc"}},
        {"swin_c01", {"commonE.arc", "commonF.arc", "commonG.arc"}},
        {"swin_w03", {"commonE.arc", "commonF.arc", "commonG.arc"}},
        {"room00", {"s0224_e.arc", "s0224_f.arc", "s0224_g.arc"}},
        {"help_2a", {"help/US/help_21.arc", "help/french/help_21.arc", "help/German/help_21.arc"}},
        {"title_p0", {"titleE.arc", "titleF.arc", "titleG.arc"}},
    };
    static const Family families[] = {Family::kGameCube,  Family::kXbox,       Family::kPlayStation5,
                                      Family::kPlayStation4, Family::kSwitchPro, Family::kSwitch2Pro,
                                      Family::kWiiUPro,   Family::kKeyboard};
    constexpr int k = 4;
    static const char* const langs[3] = {"en", "fr", "de"};
    int written = 0;
    for (const Source& s : sources) {
        for (int lang = 0; lang < 3; ++lang) {
            std::vector<u32> px;
            int w = 0, h = 0;
            const std::filesystem::path file = gameRoot / "files" / "data" / s.files[lang];
            if (!load_image(read_file(file), s.page, px, w, h)) {
                log_warn("glyph sheet: %s not found in %s", s.page, file.string().c_str());
                continue;
            }
            const Page* page = find_page(s.page, w, h);
            if (!page) {
                log_warn("glyph sheet: %s is %dx%d, not the table's size", s.page, w, h);
                continue;
            }
            const bool perLanguage = std::any_of(page->rects.begin(), page->rects.end(),
                                                 [](const Rect& r) { return r.languages != 7; });
            if (lang > 0 && !perLanguage) break;
            // the crop: every button image of the page and some margin
            Bounds c{1e9f, 1e9f, -1e9f, -1e9f};
            for (const Rect& r : page->rects) {
                if (!(r.languages & (1 << lang))) continue;
                const Bounds a = r.area.empty() ? r.box : r.area;
                c = {std::min({c.x0, a.x0, r.box.x0}), std::min({c.y0, a.y0, r.box.y0}),
                     std::max({c.x1, a.x1, r.box.x1}), std::max({c.y1, a.y1, r.box.y1})};
            }
            const int cx0 = std::max(0, static_cast<int>(c.x0) - 6) * k, cy0 = std::max(0, static_cast<int>(c.y0) - 6) * k;
            const int cx1 = std::min(w, static_cast<int>(std::ceil(c.x1)) + 6) * k;
            const int cy1 = std::min(h, static_cast<int>(std::ceil(c.y1)) + 6) * k;
            for (Family f : families) {
                std::vector<u32> big;
                if (f == Family::kGameCube) {
                    big.resize(static_cast<size_t>(w) * k * h * k);
                    for (int y = 0; y < h * k; ++y)
                        for (int x = 0; x < w * k; ++x)
                            big[static_cast<size_t>(y) * w * k + x] = px[static_cast<size_t>(y / k) * w + x / k];
                } else {
                    patch_page(*page, lang, input::glyph_state_for(f), px.data(), w, h, k, big);
                }
                // over a dark blue grey, as most of them appear in the game
                std::vector<u32> crop;
                const int cw = cx1 - cx0, ch = cy1 - cy0;
                crop.reserve(static_cast<size_t>(cw) * ch);
                for (int y = cy0; y < cy1; ++y)
                    for (int x = cx0; x < cx1; ++x) {
                        u32 bg = ((x / 16 + y / 16) & 1) ? pack(hex(0x2B3442)) : pack(hex(0x323C4C));
                        blend(bg, unpack(big[static_cast<size_t>(y) * w * k + x]), 1.0f);
                        crop.push_back(bg);
                    }
                const std::filesystem::path dir = out / input::family_key(f);
                std::error_code ec;
                std::filesystem::create_directories(dir, ec);
                const std::string fileName =
                    std::string(s.page) + (perLanguage ? std::string("_") + langs[lang] : std::string()) + ".png";
                if (png_write_rgba(dir / fileName, reinterpret_cast<const u8*>(crop.data()), cw, ch)) ++written;
            }
        }
    }
    log_info("glyph sheet: %d images in %s", written, out.string().c_str());
    return written > 0 ? 0 : 1;
}

}  // namespace glyphs
