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
#include <SDL3/SDL_keyboard.h>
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
#include <optional>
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
// A union with a rounded seam of width k (polynomial smooth minimum).
Dist smooth_unite(Dist a, Dist b, float k) {
    return [a = std::move(a), b = std::move(b), k](float x, float y) {
        const float da = a(x, y), db = b(x, y);
        const float h = std::max(k - std::fabs(da - db), 0.0f) / k;
        return std::min(da, db) - h * h * k * 0.25f;
    };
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
    case U'É': case U'é': case U'È': case U'è': case U'Ê': case U'ê': return U'E';
    case U'À': case U'à': case U'Á': case U'á': case U'Â': case U'â': return U'A';
    case U'Ì': case U'ì': case U'Í': case U'í': case U'Î': case U'î': return U'I';
    case U'Ò': case U'ò': case U'Ó': case U'ó': case U'Ô': case U'ô': return U'O';
    case U'Ù': case U'ù': case U'Ú': case U'ú': case U'Û': case U'û': return U'U';
    case U'Ç': case U'ç': return U'C';
    case U'Ñ': case U'ñ': return U'N';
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
    std::array<std::string, 4> caps{};  // kKeys: the text on each (named on the main thread, name_keys)
};

// Whether the font has every character of a key's name.
bool drawable(const std::string& s) {
    bool dots = false;
    for (const char32_t c : utf32(s))
        if (c != U' ' && c != U'ß' && !font().count(base_letter(c, dots))) return false;
    return true;
}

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
    // (Cyrillic, Greek...: the letter such keyboards have beside it, the key's name on a US one)
    if (!drawable(name)) name = SDL_GetScancodeName(static_cast<SDL_Scancode>(sc));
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

// The caps of a kKeys visual: the names come from SDL's keyboard layout, which only the main thread
// asks for (pack_patch draws on another one).
void name_keys(Visual& v) {
    for (size_t i = 0; i < v.keys.size(); ++i) v.caps[i] = key_cap(v.keys[i]);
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
            name_keys(v);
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

// The four key caps of a stick moved by keys in `b` (up above down, left and right of down; each
// cap square).
std::array<Bounds, 4> cluster_caps(const Bounds& b) {
    const float s = std::min(b.w() / 3.0f, b.h() / 2.0f), h = s * 0.95f * 0.5f;
    const float cx = b.cx(), cy = b.cy();
    return {around(cx, cy - s * 0.5f, h, h), around(cx, cy + s * 0.5f, h, h), around(cx - s, cy + s * 0.5f, h, h),
            around(cx + s, cy + s * 0.5f, h, h)};
}

// The label of a key cap that stands for the four arrow keys (drawn as four arrow heads).
const std::string kArrowKeys = "arrows";

// The visuals drawn as a disc that fills their box.
bool round_visual(const Visual& v, GlyphSet set) {
    return v.kind == Kind::kFace || v.kind == Kind::kStick || v.kind == Kind::kText ||
           (v.kind == Kind::kStart && set != GlyphSet::kPlayStation);
}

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

    // Three menu lines `half` wide around (cx, cy), `gap` apart; where that is under three pixels
    // (a small button at 1x) one pixel row each, two apart, so they stay apart.
    void menu_lines(float cx, float cy, float half, float gap, float width) {
        const float k = static_cast<float>(cv.k);
        const bool crisp = gap * k < 3.0f;
        for (int i = -1; i <= 1; ++i) {
            float y = cy + static_cast<float>(i) * gap, wd = width;
            if (crisp) {
                y = (std::floor(cy * k) + 0.5f + 2.0f * static_cast<float>(i)) / k;
                wd = 1.0f / k;
            }
            fill(cv, around(cx, y, half + wd, wd + 1.0f), segment(cx - half, y, cx + half, y, wd), solid(th.ink));
        }
    }

    void start(const Visual& v, const Bounds& b) {
        const float d = std::min(b.w(), b.h()) * 0.94f;
        const float cx = b.cx(), cy = b.cy();
        if (set == GlyphSet::kPlayStation) {
            // a small upright pill with three lines
            const float hw = d * 0.3f, hh = d * 0.47f;
            body(rbox(cx, cy, hw, hh, hw), around(cx, cy, hw, hh), std::max(0.7f, d * 0.045f));
            menu_lines(cx, cy, d * 0.13f, d * 0.15f, d * 0.065f);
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
        menu_lines(cx, cy, d * 0.19f, d * 0.15f, d * 0.07f);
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
        if (text == kArrowKeys) {
            // the four arrow keys on one cap: an arrow head per direction
            const float m = std::min(fw, fh), o = m * 0.58f, t = m * 0.36f, fcy = cy - lip * 0.5f;
            for (int i = 0; i < 4; ++i) {
                const float dx = i == 2 ? -1.0f : i == 3 ? 1.0f : 0.0f, dy = i == 0 ? -1.0f : i == 1 ? 1.0f : 0.0f;
                const float ax = cx + dx * o, ay = fcy + dy * o;
                const Pt tip{ax + dx * t, ay + dy * t};
                const Pt p1{ax - dx * t * 0.5f - dy * t, ay - dy * t * 0.5f + dx * t};
                const Pt p2{ax - dx * t * 0.5f + dy * t, ay - dy * t * 0.5f - dx * t};
                fill(cv, around(ax, ay, t * 1.6f, t * 1.6f), polygon({tip, p1, p2}), solid(th.ink));
            }
            return;
        }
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
        const std::array<Bounds, 4> caps = cluster_caps(b);
        const float c = caps[0].w();
        if (c < 4.75f) {
            // too small for four caps (a legend's 9-texel field): one cap, the arrows pictogram for
            // the arrow keys, otherwise the first direction's key
            const bool arrows = v.keys[0] == SDL_SCANCODE_UP && v.keys[1] == SDL_SCANCODE_DOWN &&
                                v.keys[2] == SDL_SCANCODE_LEFT && v.keys[3] == SDL_SCANCODE_RIGHT;
            size_t first = 0;
            while (first < 3 && !v.keys[first]) ++first;
            const float h = std::min(b.w(), b.h()) * 0.96f;
            key(b.cx(), b.cy(), h, h, arrows ? kArrowKeys : v.caps[first]);
            return;
        }
        for (int i = 0; i < 4; ++i) {
            const Bounds& k = caps[i];
            if (v.keys[i]) {
                key(k.cx(), k.cy(), c, c, v.caps[i]);
                continue;
            }
            // a direction without a key: only the faint outline of where its key would be
            const float h = c * 0.5f;
            const Dist cap = rbox(k.cx(), k.cy(), h * 0.9f, h * 0.9f, h * 0.35f);
            fill(cv, around(k.cx(), k.cy(), h, h), outline(cap, std::max(0.5f, c * 0.06f)),
                 solid(with_alpha(th.rim, 0.45f)));
        }
    }

    // A plate under a glyph that does not fill its box where the old button was large (key caps,
    // the D-pad, a shoulder button in the place of a stick): the theme's dark disc, for the
    // keyboard the key plate's greys.
    void plate(const Bounds& b) {
        const float r = std::min(b.w(), b.h()) * 0.5f, rim = std::max(0.7f, r * 0.06f);
        const Dist e = ellipse(b.cx(), b.cy(), b.w() * 0.5f, b.h() * 0.5f);
        if (set != GlyphSet::kKeyboard) {
            body(e, b, rim);
            return;
        }
        fill(cv, b, e, solid(hex(0x353A44)));
        fill(cv, b, grow(e, -rim), vgrad(hex(0x5C6370), hex(0x3A404A), b.y0, b.y1));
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
            inkH -= 1.5f;
            const float f = std::clamp(inkH / 10.0f, 0.5f, 1.0f);  // (a lighter shadow on small words)
            st.fill = solid(hex(0xFFFFFF));
            st.shadow = hex(0x202020, 0.45f * f);
            st.shadowX = 0.6f * f;
            st.shadowY = 1.2f * f;
            st.shear = 0.3f;
            st.weight = 0.17f;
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

// ============================================================================ help diagrams
// help_00 (field controls, pattern 671) and help_00a (battle controls, pattern 672) are 640 x 448
// pages holding nothing but a GameCube controller photo on a white box and the green callout lines
// from the label rows to its buttons (the labels are game text printed over the page; the pages are
// the same in every language). For another set the page is drawn anew: a schematic controller with
// the set's layout (face buttons as a diamond on the right, two sticks, shoulders and triggers,
// the start / menu button), or key caps on a keyboard plate, every control that a label names drawn
// as its glyph where it is on the device, and each callout line routed from its label's underline
// to those glyphs, in the original two greens and widths.

constexpr u8 kInDpad = 102;  // the D-pad as a whole (the four GameCube D-pad inputs)
constexpr u8 kInNone = 255;

// One label's callout: its underline starts at (x0, y) (2 texels high: y light, y + 1 dark) and runs
// under the text to beyond `textEnd` (its right end in the longest of the three languages).
struct Callout {
    u16 x0, y, textEnd;
    std::array<u8, 2> inputs;  // the GameCube inputs it names (kInNone: unused)
};
struct LabelBox {
    u16 x, y, end;  // a label's text: the print position (24 texels high) and its right end
};
struct Diagram {
    std::vector<LabelBox> labels;
    std::vector<Callout> callouts;
};

const Diagram& diagram(int id) {
    using C = input::Control;
    // (subwinhelp.cpp help_field_cont / help_battle_cont: the label positions; the right ends were
    // measured on the English, French and German pages)
    static const Diagram field{
        {{48, 56, 262}, {48, 88, 317}, {48, 120, 310}, {24, 184, 238}, {24, 216, 220}, {24, 264, 203},
         {24, 288, 196}, {48, 328, 212}, {48, 360, 220}, {48, 392, 310}},
        {{48, 80, 262, {C::kX, kInNone}},           // display block map
         {48, 112, 317, {C::kL, C::kR}},            // reset camera
         {48, 144, 310, {C::kZ, kInNone}},          // minimap zoom
         {26, 208, 238, {C::kY, kInNone}},          // display subscreen
         {26, 240, 220, {C::kStart, kInNone}},      // skip demo
         {26, 314, 203, {kInStick, kInDpad}},       // move cursor / move unit
         {48, 352, 212, {C::kB, kInNone}},          // dash / cancel
         {48, 384, 220, {kInCStick, kInNone}},      // move camera
         {48, 416, 310, {C::kA, kInNone}}}};        // OK / search / talk
    static const Diagram battle{
        {{48, 56, 222}, {48, 88, 466}, {48, 120, 297}, {24, 168, 112}, {24, 208, 235}, {24, 244, 324},
         {48, 328, 306}, {48, 360, 366}, {48, 392, 329}},
        {{48, 80, 222, {C::kR, kInNone}},           // Action Trigger
         {48, 112, 466, {C::kZ, kInNone}},          // defense
         {48, 144, 297, {C::kX, C::kY}},            // sub weapons
         {26, 192, 112, {C::kL, kInNone}},          // rotation
         {26, 232, 235, {kInStick, kInDpad}},       // move cursor
         {26, 268, 324, {C::kStart, kInNone}},      // show enemy name
         {48, 352, 306, {C::kB, kInNone}},          // show / hide menu
         {48, 384, 366, {kInCStick, kInNone}},      // Cinnamon's Action Trigger
         {48, 416, 329, {C::kA, kInNone}}}};        // main weapon / confirm
    return id == 2 ? battle : field;
}

// The places of a controller's inputs on the schematic (texels of the 640 x 448 page).
enum Spot : u8 {
    kSpLStick, kSpRStick, kSpDpad, kSpSouth, kSpEast, kSpWest, kSpNorth, kSpStart, kSpBack, kSpGuide,
    kSpLB, kSpRB, kSpLT, kSpRT, kSpTouch, kSpExtra, kSpCount
};
struct SpotBox {
    u8 id;      // Spot, or for the keyboard the GameCube input (input::Control, kInStick, kInCStick, kInDpad)
    Bounds box;
};

// The schematic's arrangement for a device.
enum class Layout : u8 {
    kOffset,    // left stick high, the D-pad low (Xbox, Switch Pro and other Nintendo controllers)
    kPs,        // both sticks low, the D-pad high, a touchpad (PlayStation)
    kWiiU,      // both sticks high, the D-pad and the face buttons below them (Wii U Pro Controller)
    kKeyboard,  // key caps on a plate
};

Layout layout_of(const GlyphState& g) {
    if (g.set == GlyphSet::kKeyboard) return Layout::kKeyboard;
    if (g.set == GlyphSet::kPlayStation) return Layout::kPs;
    if (g.set == GlyphSet::kNintendo && g.family == input::Family::kWiiUPro) return Layout::kWiiU;
    return Layout::kOffset;
}

const std::vector<SpotBox>& spots_of(Layout layout) {
    using C = input::Control;
    static const std::vector<SpotBox> offset{
        {kSpLT, {363, 153, 393, 171}}, {kSpRT, {543, 153, 573, 171}},
        {kSpLB, {358, 171, 398, 185}}, {kSpRB, {538, 171, 578, 185}},
        {kSpLStick, around(404, 218, 15, 15)}, {kSpDpad, around(440, 258, 15, 15)},
        {kSpRStick, around(500, 258, 15, 15)},
        {kSpNorth, around(536, 205, 8.5f, 8.5f)}, {kSpSouth, around(536, 239, 8.5f, 8.5f)},
        {kSpWest, around(519, 222, 8.5f, 8.5f)}, {kSpEast, around(553, 222, 8.5f, 8.5f)},
        {kSpBack, around(452, 216, 5, 5)}, {kSpStart, around(486, 216, 7, 7)},
        {kSpExtra, around(468, 290, 9, 9)}};
    static const std::vector<SpotBox> ps{
        {kSpLT, {363, 153, 393, 171}}, {kSpRT, {543, 153, 573, 171}},
        {kSpLB, {358, 171, 398, 185}}, {kSpRB, {538, 171, 578, 185}},
        {kSpDpad, around(404, 218, 15, 15)}, {kSpLStick, around(440, 258, 15, 15)},
        {kSpRStick, around(500, 258, 15, 15)},
        {kSpNorth, around(536, 205, 8.5f, 8.5f)}, {kSpSouth, around(536, 239, 8.5f, 8.5f)},
        {kSpWest, around(519, 222, 8.5f, 8.5f)}, {kSpEast, around(553, 222, 8.5f, 8.5f)},
        {kSpTouch, around(468, 208, 20, 12)}, {kSpBack, around(437, 200, 4, 6.5f)},
        {kSpStart, around(500, 200, 5.5f, 8)}, {kSpGuide, around(470, 236, 4.5f, 4.5f)},
        {kSpExtra, around(468, 290, 9, 9)}};
    static const std::vector<SpotBox> wiiu{
        {kSpLT, {363, 153, 393, 171}}, {kSpRT, {543, 153, 573, 171}},
        {kSpLB, {358, 171, 398, 185}}, {kSpRB, {538, 171, 578, 185}},
        {kSpLStick, around(404, 218, 15, 15)}, {kSpRStick, around(532, 218, 15, 15)},
        {kSpDpad, around(430, 252, 14, 14)},
        {kSpNorth, around(506, 237, 7.5f, 7.5f)}, {kSpSouth, around(506, 267, 7.5f, 7.5f)},
        {kSpWest, around(491, 252, 7.5f, 7.5f)}, {kSpEast, around(521, 252, 7.5f, 7.5f)},
        {kSpBack, around(452, 216, 5, 5)}, {kSpStart, around(484, 216, 7, 7)},
        {kSpExtra, around(468, 290, 9, 9)}};
    // the keyboard: a key cap per GameCube input
    static const std::vector<SpotBox> keyboard{
        {C::kL, around(384, 193, 15, 9)}, {C::kStart, around(442, 193, 15, 9)},
        {C::kZ, around(500, 193, 15, 9)}, {C::kR, around(558, 193, 15, 9)},
        {C::kY, around(500, 223, 15, 9)}, {C::kX, around(558, 223, 15, 9)},
        {C::kB, around(500, 253, 15, 9)}, {C::kA, around(558, 253, 15, 9)},
        {kInStick, {362, 211, 422, 251}}, {kInDpad, {380, 256, 428, 288}},
        {kInCStick, {434, 256, 482, 288}}};
    switch (layout) {
    case Layout::kPs: return ps;
    case Layout::kWiiU: return wiiu;
    case Layout::kKeyboard: return keyboard;
    default: return offset;
    }
}

const SpotBox* find_spot(Layout layout, int id) {
    for (const SpotBox& s : spots_of(layout))
        if (s.id == id) return &s;
    return nullptr;
}

// A keyboard spot drawn as four key caps (a stick or the D-pad moved by keys).
bool cluster_spot(Layout layout, int id) {
    return layout == Layout::kKeyboard && (id == kInStick || id == kInCStick || id == kInDpad);
}

PadSource first_source(const GlyphState& g, int control) {
    return g.pad[control][0].kind != PadSource::kNone ? g.pad[control][0] : g.pad[control][1];
}

// Where a controller input is.
int spot_of_source(PadSource s, GlyphSet set) {
    if (s.kind == PadSource::kNone) return -1;
    if (s.kind != PadSource::kButton) {
        switch (s.index) {
        case SDL_GAMEPAD_AXIS_LEFT_TRIGGER: return kSpLT;
        case SDL_GAMEPAD_AXIS_RIGHT_TRIGGER: return kSpRT;
        case SDL_GAMEPAD_AXIS_LEFTX:
        case SDL_GAMEPAD_AXIS_LEFTY: return kSpLStick;
        default: return kSpRStick;
        }
    }
    switch (s.index) {
    case SDL_GAMEPAD_BUTTON_SOUTH: return kSpSouth;
    case SDL_GAMEPAD_BUTTON_EAST: return kSpEast;
    case SDL_GAMEPAD_BUTTON_WEST: return kSpWest;
    case SDL_GAMEPAD_BUTTON_NORTH: return kSpNorth;
    case SDL_GAMEPAD_BUTTON_START: return kSpStart;
    case SDL_GAMEPAD_BUTTON_BACK: return kSpBack;
    case SDL_GAMEPAD_BUTTON_GUIDE: return kSpGuide;
    case SDL_GAMEPAD_BUTTON_LEFT_STICK: return kSpLStick;
    case SDL_GAMEPAD_BUTTON_RIGHT_STICK: return kSpRStick;
    case SDL_GAMEPAD_BUTTON_LEFT_SHOULDER: return kSpLB;
    case SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER: return kSpRB;
    case SDL_GAMEPAD_BUTTON_DPAD_UP:
    case SDL_GAMEPAD_BUTTON_DPAD_DOWN:
    case SDL_GAMEPAD_BUTTON_DPAD_LEFT:
    case SDL_GAMEPAD_BUTTON_DPAD_RIGHT: return kSpDpad;
    case SDL_GAMEPAD_BUTTON_MISC3: return kSpLT;  // the GameCube trigger clicks
    case SDL_GAMEPAD_BUTTON_MISC4: return kSpRT;
    case SDL_GAMEPAD_BUTTON_TOUCHPAD: return set == GlyphSet::kPlayStation ? kSpTouch : kSpExtra;
    default: return kSpExtra;  // paddles, share / capture and the like
    }
}

// The spot a GameCube input is bound to on the device (-1: not bound).
int spot_of_input(const GlyphState& g, u8 in) {
    if (g.set == GlyphSet::kKeyboard) return in;
    if (in == kInStick || in == kInCStick) {
        const int s = in == kInStick ? g.stick : g.cstick;
        return s == input::kLeftStick ? kSpLStick : s == input::kRightStick ? kSpRStick : s == input::kDpad ? kSpDpad : -1;
    }
    if (in == kInDpad) {
        for (int d = 0; d < 4; ++d) {
            const int s = spot_of_source(first_source(g, input::kDpadUp + d), g.set);
            if (s >= 0) return s;
        }
        return -1;
    }
    return spot_of_source(first_source(g, in), g.set);
}

// The glyph of a GameCube input as it is drawn on the diagram.
Visual diagram_visual(const GlyphState& g, u8 in) {
    if (in != kInDpad) return visual_of(g, in);
    Visual v;
    if (g.set == GlyphSet::kKeyboard) {
        for (int i = 0; i < 4; ++i) v.keys[i] = g.key[input::kDpadUp + i];
        if (std::any_of(v.keys.begin(), v.keys.end(), [](u16 k) { return k != 0; })) v.kind = Kind::kKeys;
        name_keys(v);
        return v;
    }
    for (int d = 0; d < 4; ++d) {
        const PadSource s = first_source(g, input::kDpadUp + d);
        if (s.kind == PadSource::kNone) continue;
        v = visual_of(g, static_cast<u8>(input::kDpadUp + d));
        if (v.kind == Kind::kDpad) v.dirs = 0;  // the pad as a whole
        break;
    }
    return v;
}

// ---- the callout lines: routed on a grid of 2-texel steps (a line is 2 texels wide), around the
// labels' text and every drawn control but the targets, never along another line (a gap of at
// least 2 texels), crossing one only at a right angle (penalised), with few bends.

struct Router {
    static constexpr int kX0 = 296, kY0 = 50, kW = 164, kH = 194;  // the grid: x 296..623, y 50..437
    std::vector<u8> blocked = std::vector<u8>(kW * kH, 0);
    std::vector<u8> lineH = std::vector<u8>(kW * kH, 0);  // 2: a horizontal line here, 1: one beside
    std::vector<u8> lineV = std::vector<u8>(kW * kH, 0);
    std::vector<float> cost = std::vector<float>(kW * kH, 0.0f);  // extra cost of a node (over the body)

    static int node_x(int i) { return kX0 + 2 * i; }
    static int node_y(int j) { return kY0 + 2 * j; }
    bool inside(int i, int j) const { return i >= 0 && j >= 0 && i < kW && j < kH; }

    // Marks the nodes whose line (texels x..x+1, y..y+1) would touch `b` grown by `margin`.
    template <typename F>
    void each_node(const Bounds& b, float margin, F f) {
        for (int j = 0; j < kH; ++j) {
            const float y = static_cast<float>(node_y(j));
            if (y + 2.0f <= b.y0 - margin || y >= b.y1 + margin) continue;
            for (int i = 0; i < kW; ++i) {
                const float x = static_cast<float>(node_x(i));
                if (x + 2.0f <= b.x0 - margin || x >= b.x1 + margin) continue;
                f(j * kW + i);
            }
        }
    }
    void block(const Bounds& b, float margin) {
        each_node(b, margin, [&](int n) { blocked[n] = 1; });
    }

    // A polyline of nodes: marks it as a line (and the nodes beside it).
    void mark(const std::vector<std::pair<int, int>>& path) {
        for (size_t k = 0; k + 1 < path.size(); ++k) {
            auto [i0, j0] = path[k];
            auto [i1, j1] = path[k + 1];
            const bool h = j0 == j1;
            const int n = std::max(std::abs(i1 - i0), std::abs(j1 - j0));
            const int di = (i1 > i0) - (i1 < i0), dj = (j1 > j0) - (j1 < j0);
            for (int s = 0; s <= n; ++s) {
                const int i = i0 + di * s, j = j0 + dj * s;
                if (!inside(i, j)) continue;
                std::vector<u8>& l = h ? lineH : lineV;
                l[j * kW + i] = 2;
                for (int o = -2; o <= 2; ++o) {
                    const int ni = h ? i : i + o, nj = h ? j + o : j;
                    if (inside(ni, nj) && l[nj * kW + ni] == 0) l[nj * kW + ni] = 1;
                }
            }
        }
    }

    // The cheapest path from the start states to a goal node; empty when there is none. Directions:
    // 0 east, 1 south, 2 west, 3 north. The path is returned as its corner nodes. Blocked nodes
    // for which `opened(i, j)` holds count as free (the ways into the target); `goal(i, j, dir)`:
    // the line may end at that node, reached in that direction; `total` gets the path's cost.
    template <typename Open, typename Goal>
    std::vector<std::pair<int, int>> route(const std::vector<std::array<int, 4>>& starts,  // i, j, dir, cost
                                           const Open& opened, const Goal& goal, int hx, int hy,
                                           float& total) const {
        constexpr float kBend = 14.0f, kCross = 40.0f;
        constexpr int n = kW * kH * 4;
        // (one workspace for all searches; a state's entries count only with this search's stamp)
        static thread_local std::vector<float> dist(n);
        static thread_local std::vector<int> from(n);
        static thread_local std::vector<u32> stamp(n, 0);
        static thread_local u32 search = 0;
        if (++search == 0) {
            std::fill(stamp.begin(), stamp.end(), 0u);
            search = 1;
        }
        const u32 now = search;
        auto known = [&](int st) { return stamp[st] == now ? dist[st] : 1e30f; };
        using Item = std::pair<float, int>;
        std::vector<Item> heap;
        auto h = [&](int i, int j) { return static_cast<float>(std::abs(i - hx) + std::abs(j - hy)); };
        auto push = [&](int s, float d, int prev) {
            if (d >= known(s)) return;
            dist[s] = d;
            stamp[s] = now;
            from[s] = prev;
            const int node = s / 4;
            heap.push_back({-(d + h(node % kW, node / kW)), s});
            std::push_heap(heap.begin(), heap.end());
        };
        for (const auto& s : starts)
            if (inside(s[0], s[1])) push((s[1] * kW + s[0]) * 4 + s[2], static_cast<float>(s[3]), -1);
        static const int kDi[4] = {1, 0, -1, 0}, kDj[4] = {0, 1, 0, -1};
        int found = -1;
        while (!heap.empty()) {
            std::pop_heap(heap.begin(), heap.end());
            const auto [negf, s] = heap.back();
            heap.pop_back();
            const int node = s / 4, dir = s % 4, i = node % kW, j = node / kW;
            if (-negf > known(s) + h(i, j) + 1e-3f) continue;
            if (goal(i, j, dir)) {
                found = s;
                total = dist[s];
                break;
            }
            for (int nd = 0; nd < 4; ++nd) {
                if (nd == (dir + 2) % 4) continue;
                const int ni = i + kDi[nd], nj = j + kDj[nd];
                if (!inside(ni, nj)) continue;
                const int nn = nj * kW + ni;
                const bool horiz = nd == 0 || nd == 2;
                if (blocked[nn] && !opened(ni, nj)) continue;
                if ((horiz ? lineH : lineV)[nn]) continue;  // along another line
                float c = 1.0f + cost[nn];
                if (nd != dir) {
                    if (lineH[node] == 2 || lineV[node] == 2) continue;  // no bend on another line
                    c += kBend;
                }
                if ((horiz ? lineV : lineH)[nn] == 2) c += kCross;
                push(nn * 4 + nd, dist[s] + c, s);
            }
        }
        std::vector<std::pair<int, int>> path;
        if (found < 0) return path;
        for (int s = found; s >= 0; s = from[s]) path.push_back({(s / 4) % kW, (s / 4) / kW});
        std::reverse(path.begin(), path.end());
        return corners(path);
    }

    // A path of neighbouring nodes reduced to its ends and corners.
    static std::vector<std::pair<int, int>> corners(const std::vector<std::pair<int, int>>& path) {
        std::vector<std::pair<int, int>> out;
        for (const auto& p : path) {
            if (!out.empty() && out.back() == p) continue;
            if (out.size() >= 2) {
                const auto& a = out[out.size() - 2];
                const auto& b = out.back();
                if ((a.first == b.first && b.first == p.first) || (a.second == b.second && b.second == p.second)) {
                    out.back() = p;
                    continue;
                }
            }
            out.push_back(p);
        }
        return out;
    }
};

// The two greens of the original lines: the light one on top of a horizontal line and right of a
// vertical one.
const Col kLineLight = hex(0xA4E652);
const Col kLineDark = hex(0x73C510);

void fill_texels(Canvas& cv, int x0, int y0, int x1, int y1, const Col& c) {  // [x0, x1] x [y0, y1]
    const u32 v = pack(c);
    for (int y = std::max(0, y0 * cv.k); y < std::min(cv.ph, (y1 + 1) * cv.k); ++y)
        for (int x = std::max(0, x0 * cv.k); x < std::min(cv.pw, (x1 + 1) * cv.k); ++x)
            cv.px[static_cast<size_t>(y) * cv.pw + x] = v;
}

// Lines as texel polylines (each point the top-left texel of the 2 x 2 line there).
void draw_lines(Canvas& cv, const std::vector<std::vector<std::pair<int, int>>>& lines) {
    // horizontal runs first (light row over dark row), then the vertical ones (dark column, light
    // column) between them: a vertical run ending on a horizontal line starts below its light row and
    // stops above its rows, as the original corners do
    std::vector<std::array<int, 3>> hs;  // y, x0, x1
    for (const auto& l : lines)
        for (size_t k = 0; k + 1 < l.size(); ++k)
            if (l[k].second == l[k + 1].second)
                hs.push_back({l[k].second, std::min(l[k].first, l[k + 1].first), std::max(l[k].first, l[k + 1].first)});
    for (const auto& h : hs) {
        fill_texels(cv, h[1], h[0], h[2] + 1, h[0], kLineLight);
        fill_texels(cv, h[1], h[0] + 1, h[2] + 1, h[0] + 1, kLineDark);
    }
    auto on_h = [&](int x, int y) {
        for (const auto& h : hs)
            if (h[0] == y && x >= h[1] && x <= h[2]) return true;
        return false;
    };
    for (const auto& l : lines)
        for (size_t k = 0; k + 1 < l.size(); ++k) {
            if (l[k].first != l[k + 1].first) continue;
            const int x = l[k].first;
            const int y0 = std::min(l[k].second, l[k + 1].second), y1 = std::max(l[k].second, l[k + 1].second);
            const int top = on_h(x, y0) ? y0 + 1 : y0, bottom = on_h(x, y1) ? y1 - 1 : y1 + 1;
            fill_texels(cv, x, top, x, bottom, kLineDark);
            fill_texels(cv, x + 1, top, x + 1, bottom, kLineLight);
        }
}

using Path = std::vector<std::pair<int, int>>;  // grid nodes: the ends and corners of a line

// Routes the callouts in `order` on a copy of `base` (which holds every underline), each from the
// end of its underline to its first target and, for a second target, from that line at a right
// angle. A line ends under a control's glyph, reaching it along one of its centre lines; at a
// keyboard cluster it ends at the outer edge of the nearest of its caps. `lines` gets the node
// polylines (underlines included), `missing` the callouts left without any line; the result is the
// summed cost, a line that found no way counting 1000.
float route_callouts(const Diagram& dg, const Router& base, const std::vector<std::array<int, 2>>& targets,
                     Layout layout, const std::vector<Path>& stubs, const std::vector<size_t>& order,
                     std::vector<Path>& lines, std::vector<size_t>& missing) {
    Router rt = base;
    float sum = 0.0f;
    for (size_t c : order) {
        const Callout& co = dg.callouts[c];
        const Path& stub = stubs[c];
        const int si = stub[1].first, sj = stub[1].second;
        Path main;  // the line to the first target, node by node
        for (int k = 0; k < 2; ++k) {
            const int s = targets[c][k];
            if (s < 0) continue;
            if (k == 1 && main.empty()) {  // (no line to branch off)
                sum += 1000.0f;
                break;
            }
            const Bounds box = find_spot(layout, s)->box;
            const bool cluster = cluster_spot(layout, s);
            const std::array<Bounds, 4> caps = cluster_caps(box);
            const float cx = box.cx() - 1.0f, cy = box.cy() - 1.0f;
            // the ways in (the target's margin is blocked): along the target's centre lines; at a
            // cluster straight to the middle of a cap's side that faces out of the cluster
            std::vector<Bounds> ways;  // a node is free when its line lies inside one of them
            if (!cluster) {
                ways.push_back({box.x0 - 4.0f, cy - 1.01f, box.x1 + 4.0f, cy + 3.01f});
                ways.push_back({cx - 1.01f, box.y0 - 4.0f, cx + 3.01f, box.y1 + 4.0f});
            } else {
                for (const Bounds& q : caps) {
                    const float qx = q.cx() - 1.0f, qy = q.cy() - 1.0f;
                    const Bounds sides[4] = {{box.x0 - 6.0f, qy - 1.01f, q.x0 + 2.0f, qy + 3.01f},   // left
                                             {q.x1 - 2.0f, qy - 1.01f, box.x1 + 6.0f, qy + 3.01f},   // right
                                             {qx - 1.01f, box.y0 - 6.0f, qx + 3.01f, q.y0 + 2.0f},   // top
                                             {qx - 1.01f, q.y1 - 2.0f, qx + 3.01f, box.y1 + 6.0f}};  // bottom
                    for (const Bounds& w : sides) {
                        bool clear = true;
                        for (const Bounds& o : caps)
                            if (&o != &q && w.x0 < o.x1 && w.x1 > o.x0 && w.y0 < o.y1 && w.y1 > o.y0) clear = false;
                        if (clear) ways.push_back(w);
                    }
                }
            }
            auto opened = [&](int i, int j) {
                const float x = static_cast<float>(Router::node_x(i)), y = static_cast<float>(Router::node_y(j));
                for (const Bounds& w : ways)
                    if (x >= w.x0 && x + 2.0f <= w.x1 && y >= w.y0 && y + 2.0f <= w.y1) return true;
                return false;
            };
            auto goal = [&](int i, int j, int dir) {
                const float x = static_cast<float>(Router::node_x(i)), y = static_cast<float>(Router::node_y(j));
                if (cluster) {
                    // the line's front end (texels x..x+1, y..y+1) on a cap's side, near its middle
                    for (const Bounds& q : caps) {
                        if (dir % 2 == 0) {
                            if (std::fabs(y + 1.0f - q.cy()) > q.h() * 0.3f) continue;
                            if (dir == 0 && x < q.x0 && x + 2.0f >= q.x0) return true;
                            if (dir == 2 && x + 2.0f > q.x1 && x <= q.x1) return true;
                        } else {
                            if (std::fabs(x + 1.0f - q.cx()) > q.w() * 0.3f) continue;
                            if (dir == 1 && y < q.y0 && y + 2.0f >= q.y0) return true;
                            if (dir == 3 && y + 2.0f > q.y1 && y <= q.y1) return true;
                        }
                    }
                    return false;
                }
                // the target is open; the line ends on one of its centre lines, running along it
                if (x < box.x0 - 1.0f || x + 2.0f > box.x1 + 1.0f || y < box.y0 - 1.0f || y + 2.0f > box.y1 + 1.0f)
                    return false;
                return (dir % 2 == 0) ? std::fabs(y - cy) <= 1.01f : std::fabs(x - cx) <= 1.01f;
            };
            std::vector<std::array<int, 4>> starts;
            if (k == 0) {
                starts.push_back({si, sj, 0, 0});
            } else {
                // a branch off the first line, at a right angle (not off its part under the text)
                for (size_t q = 1; q < main.size(); ++q) {
                    auto [i, j] = main[q];
                    if (j == sj && Router::node_x(i) <= co.textEnd + 4) continue;
                    const bool horiz = main[q - 1].second == j;
                    starts.push_back({i, j, horiz ? 1 : 0, 0});
                    starts.push_back({i, j, horiz ? 3 : 2, 0});
                }
            }
            const int hx = static_cast<int>(box.cx() - Router::kX0) / 2, hy = static_cast<int>(box.cy() - Router::kY0) / 2;
            float cost = 0.0f;
            Path path = rt.route(starts, opened, goal, hx, hy, cost);
            if (path.empty()) {
                sum += 1000.0f;
                continue;
            }
            sum += cost;
            // the end runs on to the centre (under the glyph); at a cluster it stays at the cap
            if (path.size() >= 2 && !cluster) {
                auto& e = path.back();
                const auto& p = path[path.size() - 2];
                if (p.second == e.second) {
                    const int ci = (static_cast<int>(std::lround(cx)) - Router::kX0) / 2;
                    if ((ci - e.first) * (e.first - p.first) > 0) e.first = ci;
                } else {
                    const int cj = (static_cast<int>(std::lround(cy)) - Router::kY0) / 2;
                    if ((cj - e.second) * (e.second - p.second) > 0) e.second = cj;
                }
            }
            if (k == 0) path.insert(path.begin(), stub[0]);
            path = Router::corners(path);
            if (k == 0) {
                for (size_t q = 0; q + 1 < path.size(); ++q) {  // node by node, for the branch
                    auto [i0, j0] = path[q];
                    auto [i1, j1] = path[q + 1];
                    const int n = std::max(std::abs(i1 - i0), std::abs(j1 - j0));
                    for (int t = 0; t < n; ++t)
                        main.push_back({i0 + ((i1 > i0) - (i1 < i0)) * t, j0 + ((j1 > j0) - (j1 < j0)) * t});
                }
                main.push_back(path.back());
            }
            rt.mark(path);
            lines.push_back(std::move(path));
        }
        if (main.empty()) missing.push_back(c);
    }
    return sum;
}

// ---- the schematic

// A controller body: a wide top part, a lower middle and two grips, merged smoothly.
Dist pad_body() {
    Dist top = rbox(468, 216, 114, 36, 30);
    Dist mid = rbox(468, 250, 80, 26, 24);
    Dist grips = unite(segment(392, 238, 380, 292, 50), segment(544, 238, 556, 292, 50));
    return smooth_unite(smooth_unite(top, mid, 16.0f), grips, 22.0f);
}

const Col kBodyRim = hex(0x353A44);
const Col kGhostFill = hex(0xC3C8D2);
const Col kGhostRim = hex(0x878D99);

// The schematic's body in `bb` with a soft shadow below it: its outline, a gradient and (on a
// controller) a light rim along the top. The distance is taken once per texel corner and
// interpolated for the pixels (the body is large and its outline smooth), and the four layers are
// drawn in one pass.
void paint_body(Canvas& cv, const Dist& shape, const Bounds& bb, bool keyboard) {
    const int gx0 = static_cast<int>(std::floor(bb.x0)) - 6, gy0 = static_cast<int>(std::floor(bb.y0)) - 6;
    const int gw = static_cast<int>(std::ceil(bb.x1)) + 8 - gx0, gh = static_cast<int>(std::ceil(bb.y1)) + 9 - gy0;
    std::vector<float> field(static_cast<size_t>(gw + 1) * (gh + 1));
    for (int j = 0; j <= gh; ++j)
        for (int i = 0; i <= gw; ++i)
            field[static_cast<size_t>(j) * (gw + 1) + i] = shape(static_cast<float>(gx0 + i), static_cast<float>(gy0 + j));
    auto dist = [&](float x, float y) {
        const float fx = x - static_cast<float>(gx0), fy = y - static_cast<float>(gy0);
        if (fx < 0.0f || fy < 0.0f || fx >= static_cast<float>(gw) || fy >= static_cast<float>(gh)) return 1e3f;
        const int i = static_cast<int>(fx), j = static_cast<int>(fy);
        const float tx = fx - static_cast<float>(i), ty = fy - static_cast<float>(j);
        const float* r0 = &field[static_cast<size_t>(j) * (gw + 1) + i];
        const float* r1 = r0 + gw + 1;
        return (r0[0] * (1.0f - tx) + r0[1] * tx) * (1.0f - ty) + (r1[0] * (1.0f - tx) + r1[1] * tx) * ty;
    };
    const float k = static_cast<float>(cv.k);
    auto cover = [k](float d) { return std::min(0.5f - d * k, 1.0f); };
    const Col shadow = hex(0x000000, 0.35f);
    const Col top = keyboard ? hex(0x5C6370) : hex(0xE9ECF1), bottom = keyboard ? hex(0x3A404A) : hex(0xAFB5C1);
    const int i0 = std::max(0, static_cast<int>(std::floor((bb.x0 - 1.0f) * k)));
    const int i1 = std::min(cv.pw, static_cast<int>(std::ceil((bb.x1 + 5.0f) * k)));
    const int j0 = std::max(0, static_cast<int>(std::floor((bb.y0 - 1.0f) * k)));
    const int j1 = std::min(cv.ph, static_cast<int>(std::ceil((bb.y1 + 6.0f) * k)));
    for (int j = j0; j < j1; ++j) {
        const float y = (static_cast<float>(j) + 0.5f) / k;
        const Col fillCol = mix(top, bottom, std::clamp((y - bb.y0) / bb.h(), 0.0f, 1.0f));
        const Col shine = with_alpha(kWhite, 0.45f * std::clamp((bb.y0 + 60.0f - y) / 60.0f, 0.0f, 1.0f));
        for (int i = i0; i < i1; ++i) {
            const float x = (static_cast<float>(i) + 0.5f) / k;
            u32& px = cv.px[static_cast<size_t>(j) * cv.pw + i];
            const float cs = cover(dist(x - 2.0f, y - 3.0f) - 0.5f);
            if (cs > 0.0f) blend(px, shadow, cs);
            const float d = dist(x, y);
            if (d * k > 4.0f) continue;
            if (const float c = cover(d); c > 0.0f) blend(px, kBodyRim, c);
            if (const float c = cover(d + 1.2f); c > 0.0f) blend(px, fillCol, c);
            if (!keyboard && shine.a > 0.0f)
                if (const float c = cover(std::fabs(d + 2.6f) - 0.5f); c > 0.0f) blend(px, shine, c);
        }
    }
}

// A control that no label names: its shape in the body's own greys, unlabelled.
void ghost(Canvas& cv, int id, const Bounds& b) {
    const float cx = b.cx(), cy = b.cy(), r = std::min(b.w(), b.h()) * 0.5f;
    const float rim = std::max(0.7f, r * 0.12f);
    Dist d;
    switch (id) {
    case kSpLStick:
    case kSpRStick:
        fill(cv, b, circle(cx, cy, r), solid(kGhostRim));
        fill(cv, b, circle(cx, cy, r - rim), solid(kGhostFill));
        fill(cv, b, circle(cx, cy, r * 0.62f), solid(kGhostRim));
        fill(cv, b, circle(cx, cy, r * 0.62f - rim), vgrad(hex(0xDADEE5), kGhostFill, cy - r, cy + r));
        return;
    case kSpDpad: {
        const float a = r * 0.38f, l = r * 0.96f;
        d = unite(rbox(cx, cy, l, a, a * 0.35f), rbox(cx, cy, a, l, a * 0.35f));
        break;
    }
    case kSpLB:
    case kSpRB: d = rbox(cx, cy, b.w() * 0.48f, b.h() * 0.45f, b.h() * 0.38f); break;
    case kSpLT:
    case kSpRT: d = rbox(cx, cy, b.w() * 0.48f, b.h() * 0.48f, b.w() * 0.42f, b.h() * 0.15f); break;
    case kSpTouch: d = rbox(cx, cy, b.w() * 0.5f, b.h() * 0.5f, b.h() * 0.25f); break;
    case kSpBack:
    case kSpStart: d = rbox(cx, cy, b.w() * 0.42f, b.h() * 0.42f, std::min(b.w(), b.h()) * 0.4f); break;
    default: d = circle(cx, cy, r * 0.92f); break;
    }
    fill(cv, b, d, solid(kGhostRim));
    fill(cv, b, grow(d, -rim), vgrad(hex(0xD6DAE1), kGhostFill, b.y0, b.y1));
}

void draw_diagram(Canvas& cv, int id, const GlyphState& g) {
    const Diagram& dg = diagram(id);
    const bool keyboard = g.set == GlyphSet::kKeyboard;
    const Layout layout = layout_of(g);
    const std::vector<SpotBox>& spots = spots_of(layout);
    cv.clip = {0, 0, static_cast<float>(cv.pw / cv.k), static_cast<float>(cv.ph / cv.k)};

    // the body, with a soft shadow below it
    const Dist shape = keyboard ? rbox(468, 238, 122, 66, 10) : pad_body();
    const Bounds bb = keyboard ? Bounds{344, 170, 592, 306} : Bounds{352, 176, 584, 320};
    paint_body(cv, shape, bb, keyboard);

    // which spot each callout points at (a label naming two inputs of which only the second is
    // bound points at that one), and what each named spot shows
    std::vector<std::array<int, 2>> targets(dg.callouts.size(), {-1, -1});
    std::vector<std::array<u8, 2>> targetInputs(dg.callouts.size(), {kInNone, kInNone});
    std::map<int, u8> named;  // spot -> the first GameCube input naming it
    for (size_t c = 0; c < dg.callouts.size(); ++c) {
        for (int k = 0; k < 2; ++k) {
            const u8 in = dg.callouts[c].inputs[k];
            if (in == kInNone) continue;
            const int s = spot_of_input(g, in);
            if (s < 0 || !find_spot(layout, s)) continue;
            if (k == 1 && s == targets[c][0]) continue;  // both on one control
            targets[c][k] = s;
            targetInputs[c][k] = in;
            named.emplace(s, in);
        }
        if (targets[c][0] < 0 && targets[c][1] >= 0) {
            std::swap(targets[c][0], targets[c][1]);
            std::swap(targetInputs[c][0], targetInputs[c][1]);
        }
    }

    // the lines: the router knows the drawn controls, the label texts, the body and the underlines
    Router base;
    for (const SpotBox& s : spots)
        if (keyboard || named.count(s.id) || s.id != kSpExtra) base.block(s.box, 2.0f);
    for (const LabelBox& l : dg.labels)
        base.block({static_cast<float>(l.x) - 2.0f, static_cast<float>(l.y), static_cast<float>(l.end) + 3.0f,
                    static_cast<float>(l.y) + 23.0f}, 0.0f);
    // a line costs a little more over the body and much more along its edge (it crosses the
    // outline, it does not run on it)
    for (int n = 0; n < Router::kW * Router::kH; ++n) {
        const float x = static_cast<float>(Router::node_x(n % Router::kW)) + 1.0f;
        const float y = static_cast<float>(Router::node_y(n / Router::kW)) + 1.0f;
        if (x < bb.x0 - 6.0f || x > bb.x1 + 6.0f || y < bb.y0 - 6.0f || y > bb.y1 + 6.0f) continue;
        const float d = shape(x, y);
        if (d < 1.5f) base.cost[n] = 0.5f;
        if (std::fabs(d) < 4.0f) base.cost[n] += 3.0f;
    }
    std::vector<Path> stubs;
    for (const Callout& co : dg.callouts) {
        const int si = std::max(0, (static_cast<int>(co.textEnd) + 6 - Router::kX0 + 1) / 2);
        const int sj = (co.y - Router::kY0) / 2;
        stubs.push_back({{(co.x0 - Router::kX0) / 2, sj}, {si, sj}});
        base.mark(stubs.back());  // (no line runs along another label's underline)
    }
    // behind a label without a line: the glyph of its control, or a "none" sign when it has none
    auto behind = [&](size_t c) {
        return around(static_cast<float>(Router::node_x(stubs[c][1].first)) + 9.0f,
                      static_cast<float>(dg.callouts[c].y) + 1.0f, 8, 8);
    };
    std::vector<size_t> order;
    for (size_t c = 0; c < dg.callouts.size(); ++c) {
        if (targets[c][0] >= 0) {
            order.push_back(c);
            continue;
        }
        base.block(behind(c), 2.0f);
    }
    // the order matters (a line routed first takes the best way): a few orders, the cheapest result
    // (kept for the page, the layout and the targets: a rebuild at another scale routes nothing).
    // Lines that find no way (more labels than ways into one control) make every search scan the
    // whole grid: once two more orders leave as many of them, no further order is tried.
    struct Routed {
        std::vector<Path> lines;
        std::vector<size_t> missing;
    };
    static std::map<std::vector<int>, Routed> routed;
    std::vector<int> key{id, static_cast<int>(layout)};
    for (const auto& t : targets) key.insert(key.end(), t.begin(), t.end());
    Routed best;
    float bestCost = 1e30f;
    u32 seed = 0x9E3779B9u;
    const auto hit = routed.find(key);
    if (hit != routed.end()) best = hit->second;
    int stale = 0;
    for (int attempt = 0; attempt < 8 && !order.empty() && hit == routed.end() && stale < 2; ++attempt) {
        std::vector<size_t> o = order;
        if (attempt == 1) std::reverse(o.begin(), o.end());
        if (attempt >= 2) {
            for (size_t i = o.size() - 1; i > 0; --i) {
                seed = seed * 1664525u + 1013904223u;
                std::swap(o[i], o[(seed >> 8) % (i + 1)]);
            }
        }
        Routed got;
        const float cost = route_callouts(dg, base, targets, layout, stubs, o, got.lines, got.missing);
        if (attempt > 0 && !got.missing.empty() && got.missing.size() >= best.missing.size()) ++stale;
        if (cost < bestCost) {
            bestCost = cost;
            best = std::move(got);
        }
    }
    if (hit == routed.end()) routed[key] = best;
    std::vector<std::pair<Bounds, Visual>> signs;  // the glyphs behind labels
    std::vector<const Path*> paths;
    for (const Path& p : best.lines) paths.push_back(&p);
    for (size_t c = 0; c < dg.callouts.size(); ++c) {
        const bool missing = std::find(best.missing.begin(), best.missing.end(), c) != best.missing.end();
        if (targets[c][0] >= 0 && !missing) continue;
        paths.push_back(&stubs[c]);
        signs.push_back({behind(c), targets[c][0] >= 0 ? diagram_visual(g, targetInputs[c][0]) : Visual{}});
    }
    std::vector<std::vector<std::pair<int, int>>> lines;  // texel polylines
    for (const Path* p : paths) {
        std::vector<std::pair<int, int>> t;
        for (const auto& q : *p) t.push_back({Router::node_x(q.first), Router::node_y(q.second)});
        lines.push_back(std::move(t));
    }
    // (a line drawn over the body and the unnamed controls, under the glyphs)
    for (const SpotBox& s : spots)
        if (!named.count(s.id) && !keyboard && s.id != kSpExtra) ghost(cv, s.id, s.box);
    draw_lines(cv, lines);

    // the named controls
    Painter pt{cv, g.set, theme_of(g.set)};
    for (const auto& [s, in] : named) {
        const SpotBox* sb = find_spot(layout, s);
        Visual v = diagram_visual(g, in);
        // a control that moves the stick: the stick as a whole (its letter, no direction marks)
        if ((s == kSpLStick || s == kSpRStick) && v.kind == Kind::kStick && in == kInStick) v.dirs = 0;
        pt.visual(v, sb->box);
    }
    for (const auto& [b, v] : signs) {
        Visual sv = v;
        if (sv.kind == Kind::kStick) sv.dirs = 0;
        pt.visual(sv, b);
    }
}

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
// not the rim along the plate's border), and the filled pixels are smoothed afterwards. The
// screenshots in the help pages are lossy (their palette shares colours between the button and the
// art around it): kFill fills in every pixel of the area from its surroundings and smooths it,
// kRows fills each row from the art left and right of the area (bars and striped headers). kNone:
// the new glyph covers the old one (the DNA tiles of the help screenshot).
enum class Clear : u8 { kNone, kTransparent, kInpaint, kPlate, kFill, kRows };
// Pixels of a screenshot's area that are not part of the button but lie over it (an arrow, a number
// ring, a frame line): put back over the new glyph. kKeepOutside: only those outside the rect's
// oval (the old button's own pixels of those colours stay cleared).
enum Keep : u8 { kKeepRed = 1, kKeepWhite = 2, kKeepGreen = 4, kKeepYellow = 8, kKeepOutside = 16 };

bool kept(u32 px, u8 keep) {
    const Col c = unpack(px);
    if (c.a < 0.5f) return false;
    const float mx = std::max({c.r, c.g, c.b}), mn = std::min({c.r, c.g, c.b});
    if ((keep & kKeepRed) && c.r > 0.45f && c.g < c.r * 0.65f && c.b < c.r * 0.45f) return true;  // red, orange
    if ((keep & kKeepWhite) && mn > 0.8f && mx - mn < 0.12f) return true;
    // the UI's line green (pure: the GameCube A button's yellowish greens are not)
    if ((keep & kKeepGreen) && c.g > 0.6f && c.r < 0.15f && c.b < 0.35f) return true;
    if ((keep & kKeepYellow) && c.r > 0.6f && c.g > 0.6f && c.b < 0.35f) return true;
    return false;
}

// The kept colours, looser (their anti-aliased edges too): no source for the fill around them.
bool tinted(u32 px, u8 keep) {
    if (kept(px, keep)) return true;
    const Col c = unpack(px);
    if (c.a < 0.5f) return false;
    const float mx = std::max({c.r, c.g, c.b}), mn = std::min({c.r, c.g, c.b});
    if ((keep & kKeepRed) && c.r > 0.3f && c.r > c.g * 1.4f && c.r > c.b * 1.6f) return true;
    if ((keep & kKeepWhite) && mn > 0.6f && mx - mn < 0.15f) return true;
    if ((keep & kKeepGreen) && c.g > 0.25f && c.g > c.r * 1.4f && c.g > c.b * 1.3f) return true;
    if ((keep & kKeepYellow) && c.r > 0.4f && c.g > 0.4f && c.b < std::min(c.r, c.g) * 0.6f) return true;
    return false;
}

// A tilted ellipse (centre, half axes, the x axis turned by `deg` clockwise on screen).
struct Oval {
    float cx = 0, cy = 0, rx = 0, ry = 0, deg = 0;
    bool set() const { return rx > 0.0f && ry > 0.0f; }
    // the texel (x, y) (its centre) lies inside
    bool holds(int x, int y) const {
        const float a = deg * 3.14159265f / 180.0f, c = std::cos(a), s = std::sin(a);
        const float dx = static_cast<float>(x) + 0.5f - cx, dy = static_cast<float>(y) + 0.5f - cy;
        const float u = (dx * c + dy * s) / rx, v = (-dx * s + dy * c) / ry;
        return u * u + v * v <= 1.0f;
    }
};

struct Rect {
    u8 input;          // input::Control (kA..kR), kInStick or kInCStick
    Slot slot;
    Bounds box;        // where the new glyph goes
    Clear clear = Clear::kTransparent;
    Bounds area{};     // what is cleared (empty: the box)
    u8 style = 0;      // kButton: 1 = a plate under a glyph that is not round (covers the old button)
    Align align = Align::kCenter;
    u8 languages = 7;  // bit 0 English, 1 French, 2 German
    u8 keep = 0;       // Keep: pixels of the area put back over the new glyph
    Oval oval{};       // when set: only the area's texels inside it are cleared (the old button's outline)
    std::array<u16, 2> donor{};  // kRows: each row's colour from these columns [x0, x1) of the row
                                 // (0, 0: from the art left and right of the cleared texels)
};

struct Page {
    const char* name;
    u16 w, h;
    std::vector<Rect> rects;
    u8 diagram = 0;  // a help controller diagram drawn anew (1 field, 2 battle controls; no rects)
};

// The same page as a smaller copy of the screenshot (the French and German help pages): every box
// and area scaled, the areas to whole texels outwards.
Page scaled(const Page& pg, u16 w, u16 h) {
    Page out = pg;
    out.w = w;
    out.h = h;
    const float sx = static_cast<float>(w) / pg.w, sy = static_cast<float>(h) / pg.h;
    for (Rect& r : out.rects) {
        if (r.area.empty()) r.area = r.box;
        r.box = {r.box.x0 * sx, r.box.y0 * sy, r.box.x1 * sx, r.box.y1 * sy};
        r.area = {std::floor(r.area.x0 * sx), std::floor(r.area.y0 * sy), std::ceil(r.area.x1 * sx),
                  std::ceil(r.area.y1 * sy)};
        if (r.oval.set()) r.oval = {r.oval.cx * sx, r.oval.cy * sy, r.oval.rx * sx, r.oval.ry * sy, r.oval.deg};
        if (r.donor[1] > r.donor[0]) {
            r.donor[0] = static_cast<u16>(std::floor(r.donor[0] * sx));
            r.donor[1] = static_cast<u16>(std::max<float>(std::ceil(r.donor[1] * sx), r.donor[0] + 1.0f));
        }
    }
    return out;
}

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
        // F. the help pages' controller diagrams (drawn anew, draw_diagram)
        p.push_back({"help_00", 640, 448, {}, 1});
        p.push_back({"help_00a", 640, 448, {}, 2});
        // G. the buttons in the help pages' screenshots (lossy, 7 to 12 texels; measured on the
        // decoded pages). The French and German copies of some screenshots are the English ones
        // scaled down (help_08 / 0a 244 x 171, help_15 / 18 252 x 176, French help_1c / 1d 252 x 176).
        const Clear F = Clear::kFill, R = Clear::kRows, N = Clear::kNone;
        const Align ac = Align::kCenter;
        auto add = [&](Page pg, std::initializer_list<std::pair<u16, u16>> smaller = {}) {
            for (const auto& [w, h] : smaller) p.push_back(scaled(pg, w, h));
            p.push_back(std::move(pg));
        };
        // the Block Map: stick, C stick, R, A and X in its legend (X sits closer to A in French and
        // German). Each row's background is taken from the columns between the button and the
        // text (beside it are the frame, the number 2's ring or the text). The German number 2's
        // ring overlaps the stick and the C stick: its white stays over the new glyph.
        add({"help_03", 280, 196,
             {{kInStick, Slot::kButton, {200.8f, 41.3f, 209.8f, 50.3f}, R, {200, 40, 211, 51}, 0, ac, 3,
               kKeepWhite | kKeepOutside, {205.3f, 45.8f, 5.2f, 5.2f}, {211, 215}},
              {kInStick, Slot::kButton, {201.5f, 41.5f, 210.5f, 50.5f}, R, {200, 40, 211, 51}, 0, ac, 4,
               kKeepWhite | kKeepOutside, {206.0f, 46.0f, 4.9f, 4.9f}, {211, 215}},
              {kInCStick, Slot::kButton, {201.0f, 53.9f, 210.0f, 62.9f}, R, {200, 53, 211, 64}, 0, ac, 3,
               kKeepWhite, {205.5f, 58.4f, 5.5f, 5.5f}, {211, 215}},
              {kInCStick, Slot::kButton, {201.5f, 54.0f, 210.5f, 63.0f}, R, {200, 53, 211, 64}, 0, ac, 4,
               kKeepWhite, {206.0f, 58.5f, 4.9f, 4.9f}, {211, 215}},
              {C::kR, Slot::kButton, {200.5f, 67.5f, 210.0f, 76.5f}, R, {200, 66, 211, 77}, 0, ac, 7, 0, {}, {211, 215}},
              {C::kA, Slot::kButton, {200.0f, 79.5f, 209.5f, 89.0f}, R, {200, 79, 210, 89}, 0, ac, 7, 0, {}, {210, 211}},
              {C::kX, Slot::kButton, {214.0f, 79.5f, 223.5f, 89.0f}, R, {212, 79, 227, 89}, 0, ac, 1, 0, {}, {210, 212}},
              {C::kX, Slot::kButton, {210.8f, 79.5f, 220.3f, 89.0f}, R, {211, 79, 221, 89}, 0, ac, 6, 0, {}, {210, 211}}}});
        // the Force Metal and Status screens: "L / R : Switch characters", X / A beside it, and the
        // Status screen's sub weapon X / Y (the icons, and the letters after "Sub Weapon"). The
        // rows are filled from the bar beside the button on the side away from the slash and text.
        const Rect l08{C::kL, Slot::kButton, {11.5f, 9.0f, 20.5f, 17.5f}, R, {10, 9, 21, 18}, 0, ac, 7, 0, {}, {5, 9}};
        const Rect r08{C::kR, Slot::kButton, {26.5f, 9.0f, 35.5f, 17.5f}, R, {26.5f, 9, 36, 18}, 0, ac, 7, 0, {}, {36, 38}};
        add({"help_08", 280, 196,
             {l08, r08, {C::kX, Slot::kButton, {175.5f, 9.0f, 184.5f, 17.5f}, R, {174, 9, 186, 19}, 0, ac, 7, 0, {}, {170, 174}}}},
            {{244, 171}});
        add({"help_0a", 280, 196,
             {l08, r08,
              {C::kA, Slot::kButton, {179.0f, 9.0f, 188.5f, 18.5f}, R, {178, 8, 189, 19}, 0, ac, 7, 0, {}, {175, 178}},
              {C::kX, Slot::kButton, {149.0f, 45.0f, 158.0f, 54.0f}, F, {149, 45, 159, 55}},
              {C::kY, Slot::kButton, {149.0f, 66.0f, 158.0f, 75.0f}, F, {149, 66, 159, 76}},
              {C::kX, Slot::kButton, {215.0f, 45.5f, 224.0f, 54.5f}, R, {216, 46, 223, 54}, 0, ac, 7, 0, {}, {223, 226}},
              {C::kY, Slot::kButton, {215.0f, 65.5f, 224.0f, 74.5f}, R, {216, 66, 223, 74}, 0, ac, 7, 0, {}, {223, 226}}}},
            {{244, 171}});
        // the battle screen: the HUD's Y and X sub weapons, A, B, the Action Trigger R (under the
        // orange cursor) and the Rotation L (beside the number 4; in French and German it is hidden
        // behind the number). The A disc is cleared as a disc (the HUD's ring around it stays).
        add({"help_10", 288, 202,
             {{C::kY, Slot::kButton, {182.5f, 10.5f, 193.0f, 19.5f}, R, {182, 11, 194, 20}},
              {C::kA, Slot::kButton, {185.5f, 22.5f, 196.5f, 33.5f}, F, {185, 22, 197, 34}, 0, ac, 7, 0,
               {191.0f, 28.0f, 5.7f, 5.7f}},
              {C::kX, Slot::kButton, {198.5f, 20.5f, 206.0f, 29.5f}, F, {198, 19, 206, 30}},
              {C::kB, Slot::kButton, {175.5f, 30.0f, 184.0f, 38.0f}, F, {175, 30, 185, 38}},
              {C::kR, Slot::kButton, {199.5f, 10.0f, 214.0f, 17.0f}, F, {199, 10, 215, 17}, 0, ac, 7, kKeepRed},
              {C::kL, Slot::kButton, {11.0f, 142.5f, 20.0f, 151.0f}, F, {11, 143, 20, 151}, 0, ac, 1}}});
        // About attacks (a clean diagram; the German Y sits further right): X or Y, A, B, R. (The X
        // kidney's dark outline has the colours of the number above it: its rows are filled from
        // the even background beside it.)
        add({"help_11", 640, 216,
             {{C::kX, Slot::kButton, {198.0f, 60.5f, 222.0f, 84.5f}, R, {196, 59, 224, 86}},
              {C::kY, Slot::kButton, {257.0f, 61.0f, 280.0f, 84.0f}, I, {256, 62, 282, 83}, 0, ac, 3},
              {C::kY, Slot::kButton, {269.0f, 61.0f, 292.0f, 84.0f}, I, {268, 62, 294, 83}, 0, ac, 4},
              {C::kA, Slot::kButton, {43.0f, 124.0f, 65.0f, 146.0f}, I, {42, 123, 66, 147}},
              {C::kB, Slot::kButton, {239.0f, 124.0f, 261.0f, 146.0f}, I, {238, 123, 262, 147}},
              {C::kR, Slot::kButton, {398.0f, 124.5f, 422.0f, 145.0f}, I, {397, 123, 423, 146}}}});
        // X's charge (and X Fire): PRESS [A] under the red arrow and the number 1
        for (const char* name : {"help_12", "help_19"})
            add({name, 288, 202,
                 {{C::kA, Slot::kOval, {179.0f, 83.0f, 206.0f, 99.0f}, F, {178, 82, 207, 100}, 0, ac, 7,
                   kKeepRed | kKeepWhite | kKeepYellow}}});
        // Zero's commands: the A at the end of each (the French screenshot shows only the first)
        add({"help_13", 288, 202,
             {{C::kA, Slot::kButton, {56.0f, 27.5f, 67.0f, 38.5f}, F, {55, 27, 68, 39}},
              {C::kA, Slot::kButton, {67.0f, 54.0f, 77.0f, 64.5f}, F, {66, 53, 78, 65}, 0, ac, 5},
              {C::kA, Slot::kButton, {67.0f, 81.0f, 77.0f, 91.0f}, F, {66, 80, 78, 92}, 0, ac, 5}}});
        // Spider's cards: "A : select hand  R : attack" (R after the text of each language);
        // Marino's reels: "A : ..."
        add({"help_14", 288, 202,
             {{C::kA, Slot::kButton, {14.5f, 13.0f, 24.5f, 23.0f}, R, {14, 12, 25, 24}, 0, ac, 7, kKeepWhite},
              {C::kR, Slot::kButton, {104.5f, 13.0f, 114.5f, 23.0f}, R, {103, 12, 115, 24}, 0, ac, 1},
              {C::kR, Slot::kButton, {148.5f, 13.0f, 158.5f, 23.0f}, R, {148, 12, 160, 24}, 0, ac, 2},
              {C::kR, Slot::kButton, {106.5f, 13.0f, 116.5f, 23.0f}, R, {106, 12, 117, 24}, 0, ac, 4}}});
        add({"help_16", 288, 202, {{C::kA, Slot::kButton, {14.5f, 13.0f, 24.5f, 23.0f}, R, {14, 12, 25, 24}}}});
        // Massimo's Berserk Charge: A and B under the meters
        add({"help_15", 288, 202,
             {{C::kA, Slot::kButton, {67.0f, 111.0f, 80.0f, 124.0f}, F, {66, 110, 81, 124}},
              {C::kB, Slot::kButton, {119.5f, 111.0f, 132.5f, 124.5f}, F, {118, 110, 134, 125}}}},
            {{252, 176}});
        // Cinnamon's C stick inside the white turn arrow: the orange disc cleared as an ellipse (the
        // number 1's ring beside it stays), a plate in its place under a glyph that is not round
        add({"help_17", 288, 202,
             {{kInCStick, Slot::kButton, {122.0f, 90.0f, 159.0f, 131.0f}, F, {120, 88, 161, 133}, 1, ac, 7,
               kKeepWhite, {140.0f, 110.5f, 19.5f, 21.5f}}}});
        // Axl's DNA Change: "START : Reset" and the DNA tiles (a hexagon grid of 12.07 x 10.85 texels;
        // the entered tiles dark with a red outline, the two under the cursor bright with a blue one;
        // each language's screenshot has the same tiles in other states)
        {
            Page pg{"help_18", 288, 202,
                    {{C::kStart, Slot::kWord, {9.0f, 9.0f, 56.0f, 20.5f}, R, {9, 9, 57, 21}, 1, Align::kRight}}};
            struct Cell {
                int c, k;
                u8 input;
                std::array<u8, 3> state;  // English, French, German: 0 normal, 1 dark, 2 bright
            };
            const Cell cells[] = {
                {0, 2, C::kA, {1, 1, 1}},
                {1, 2, C::kX, {0, 1, 0}}, {1, 3, C::kY, {1, 0, 1}},
                {2, 1, C::kA, {0, 0, 0}}, {2, 2, C::kB, {0, 1, 0}}, {2, 3, C::kX, {1, 0, 1}},
                {3, 1, C::kA, {0, 0, 0}}, {3, 2, C::kX, {0, 0, 0}}, {3, 3, C::kA, {0, 1, 0}}, {3, 4, C::kY, {1, 0, 1}},
                {4, 0, C::kB, {0, 0, 0}}, {4, 1, C::kX, {0, 0, 0}}, {4, 2, C::kB, {0, 0, 0}}, {4, 3, C::kY, {1, 1, 0}},
                {4, 4, C::kB, {0, 0, 1}},
                {5, 0, C::kY, {0, 0, 0}}, {5, 1, C::kA, {0, 0, 0}}, {5, 2, C::kY, {0, 0, 0}}, {5, 3, C::kA, {2, 2, 0}},
                {5, 4, C::kY, {2, 2, 1}}, {5, 5, C::kA, {0, 0, 0}},
                {6, -1, C::kB, {0, 0, 0}}, {6, 0, C::kX, {0, 0, 0}}, {6, 1, C::kY, {0, 0, 0}}, {6, 2, C::kA, {0, 0, 0}},
                {6, 3, C::kB, {0, 0, 2}}, {6, 4, C::kX, {0, 0, 2}}, {6, 5, C::kY, {0, 0, 0}},
                {7, -1, C::kA, {0, 0, 0}}, {7, 0, C::kX, {0, 0, 0}}, {7, 1, C::kB, {0, 0, 0}}, {7, 2, C::kY, {0, 0, 0}},
                {7, 3, C::kA, {0, 0, 0}}, {7, 4, C::kB, {0, 0, 0}}, {7, 5, C::kX, {0, 0, 0}}, {7, 6, C::kA, {0, 0, 0}}};
            for (const Cell& cl : cells) {
                const float x = 103.0f + 12.07f * static_cast<float>(cl.c);
                const float y = (cl.c % 2 ? 51.3f : 56.7f) + 10.85f * static_cast<float>(cl.k) - 0.5f;
                for (int lang = 0; lang < 3; ++lang) {
                    u8 langs = 0;  // the languages with this state (each state once)
                    bool first = true;
                    for (int o = 0; o < 3; ++o) {
                        if (cl.state[o] != cl.state[lang]) continue;
                        if (o < lang) first = false;
                        langs |= static_cast<u8>(1 << o);
                    }
                    if (!first) continue;
                    const u8 st = cl.state[lang];
                    pg.rects.push_back({cl.input, Slot::kTile, {x - 7.6f, y - 5.45f, x + 7.6f, y + 5.45f}, N, {},
                                        static_cast<u8>(st ? st | 4 : 0), ac, langs});
                }
            }
            // the smaller French and German copy: the same tiles; the word START is shorter and
            // smaller there (French caps 6 texels high, German 7, as the text after it)
            Page small = scaled(pg, 252, 176);
            std::erase_if(small.rects, [](const Rect& r) { return r.slot == Slot::kWord; });
            small.rects.push_back({C::kStart, Slot::kWord, {11.0f, 10.0f, 45.5f, 17.5f}, R, {11, 8, 47, 19}, 1,
                                   Align::kRight, 2, 0, {}, {6, 9}});
            small.rects.push_back({C::kStart, Slot::kWord, {8.0f, 10.5f, 46.5f, 18.5f}, R, {8, 8, 47, 19}, 1,
                                   Align::kRight, 4, 0, {}, {5, 8}});
            p.push_back(std::move(small));
            p.push_back(std::move(pg));
        }
        // the Ultimate Armor's Nova Strike: A, and the Y / X kidneys inside the green hexagons (each
        // cleared as a tilted ellipse around the old button, the glyph in the hexagon's middle)
        add({"help_1a", 288, 202,
             {{C::kA, Slot::kButton, {133.5f, 155.5f, 155.5f, 177.0f}, F, {132, 154, 157, 179}, 0, ac, 7, kKeepGreen,
               {144.5f, 166.2f, 11.3f, 11.3f}},
              {C::kY, Slot::kButton, {14.5f, 82.5f, 34.5f, 102.5f}, F, {12, 78, 37, 106}, 0, ac, 5, kKeepGreen,
               {24.3f, 92.4f, 14.4f, 7.8f, 126.0f}},
              {C::kY, Slot::kButton, {15.0f, 82.5f, 35.0f, 102.5f}, F, {12, 78, 38, 107}, 0, ac, 2, kKeepGreen,
               {25.0f, 92.8f, 14.6f, 8.2f, 126.0f}},
              {C::kX, Slot::kButton, {250.5f, 82.5f, 270.5f, 102.5f}, F, {248, 78, 273, 106}, 0, ac, 7, kKeepGreen,
               {260.5f, 92.4f, 14.4f, 7.8f, 54.0f}}}});
        // the Absolute Armor's command input: X
        add({"help_1b", 288, 202,
             {{C::kX, Slot::kButton, {168.5f, 135.0f, 188.5f, 155.0f}, F, {165, 131, 192, 159}, 0, ac, 7, kKeepGreen,
               {178.4f, 145.4f, 14.6f, 8.3f, 54.0f}}}});
        // the Final Strike: A (under the yellow arrow) and B; then A with the HUD's Y and X (the HUD
        // one texel lower than on the battle screen page, help_10)
        add({"help_1c", 288, 202,
             {{C::kA, Slot::kButton, {185.5f, 22.5f, 196.5f, 33.5f}, F, {185, 22, 197, 34}, 0, ac, 7, kKeepYellow,
               {191.0f, 28.0f, 5.7f, 5.7f}},
              {C::kB, Slot::kButton, {175.5f, 30.5f, 184.0f, 39.0f}, F, {175, 30, 185, 39}}}},
            {{252, 176}});
        add({"help_1d", 288, 202,
             {{C::kA, Slot::kButton, {185.5f, 23.5f, 196.5f, 34.5f}, F, {185, 23, 197, 35}, 0, ac, 7, 0,
               {191.0f, 29.0f, 5.7f, 5.7f}},
              {C::kY, Slot::kButton, {182.5f, 11.5f, 193.0f, 20.5f}, R, {182, 12, 194, 21}},
              {C::kX, Slot::kButton, {198.5f, 21.5f, 206.0f, 30.5f}, F, {198, 20, 206, 31}}}},
            {{252, 176}});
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

// Fills the texels `todo` (marked in `unknown`) in from the art around them, layer by layer from the
// edge inwards; `foreign` ones are no source.
void fill_in(std::vector<u32>& px, int w, int h, std::vector<std::pair<int, int>> todo, std::vector<u8> unknown,
             const std::vector<u8>& foreign, bool smoothed) {
    const std::vector<std::pair<int, int>> filled = todo;
    bool loose = false;  // (foreign pixels count too once nothing else is left)
    while (!todo.empty()) {
        std::vector<std::pair<size_t, u32>> done;
        std::vector<std::pair<int, int>> next;
        for (auto [x, y] : todo) {
            float s[4] = {}, n = 0.0f;
            for (int dy = -1; dy <= 1; ++dy)
                for (int dx = -1; dx <= 1; ++dx) {
                    const int nx = x + dx, ny = y + dy;
                    if ((!dx && !dy) || nx < 0 || ny < 0 || nx >= w || ny >= h) continue;
                    const size_t ni = static_cast<size_t>(ny) * w + nx;
                    if (unknown[ni] || (foreign[ni] && !loose)) continue;
                    const float wgt = dx && dy ? 0.7f : 1.0f;
                    const Col c = unpack(px[ni]);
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
        if (done.empty()) {
            if (loose) break;
            loose = true;
            continue;
        }
        for (auto [i, c] : done) {
            px[i] = c;
            unknown[i] = 0;
        }
        todo.swap(next);
    }
    if (!smoothed) return;
    // smoothed: each filled pixel the mean of its four neighbours (foreign ones left out), until
    // the fill is an even blend of the art around it (no blotches of the layers)
    std::vector<Col> cur(filled.size()), nxt(filled.size());
    std::vector<int> index(static_cast<size_t>(w) * h, -1);
    for (size_t k = 0; k < filled.size(); ++k) {
        const size_t i = static_cast<size_t>(filled[k].second) * w + filled[k].first;
        index[i] = static_cast<int>(k);
        cur[k] = unpack(px[i]);
    }
    static const int kNx[4] = {-1, 1, 0, 0}, kNy[4] = {0, 0, -1, 1};
    for (int it = 0; it < 200; ++it) {
        for (size_t k = 0; k < filled.size(); ++k) {
            const auto [x, y] = filled[k];
            float s[4] = {}, n = 0.0f;
            for (int q = 0; q < 4; ++q) {
                const int nx = std::clamp(x + kNx[q], 0, w - 1), ny = std::clamp(y + kNy[q], 0, h - 1);
                const size_t ni = static_cast<size_t>(ny) * w + nx;
                if (index[ni] < 0 && foreign[ni]) continue;
                const Col c = index[ni] >= 0 ? cur[static_cast<size_t>(index[ni])] : unpack(px[ni]);
                s[0] += c.r;
                s[1] += c.g;
                s[2] += c.b;
                s[3] += c.a;
                n += 1.0f;
            }
            nxt[k] = n > 0.0f ? Col{s[0] / n, s[1] / n, s[2] / n, s[3] / n} : cur[k];
        }
        cur.swap(nxt);
    }
    for (size_t k = 0; k < filled.size(); ++k)
        px[static_cast<size_t>(filled[k].second) * w + filled[k].first] = pack(cur[k]);
}

// The cleared areas of a page at 1x (the area's texels, or those of it inside the rect's oval):
// transparent, or the old image's pixels (the colours that do not occur in a 2-texel ring around
// the area; kFill: all of them) filled in from the art around them, layer by layer from the edge
// inwards, each pixel the average of its finished neighbours, or row by row (kRows). Pixels of the
// colours a rect keeps are no source of its fill (a frame line does not bleed into it). `keeps`
// gets the pixels to put back over the new glyphs (index, colour).
// `hd`: a texture pack's art of the page at the page's size, cleared along with it: the same texels
// (found on the game's page: the pack's colours are others, and noisy), filled from the pack's art.
struct PackArt {
    enum : u8 { kArt, kFilled, kHole };
    std::vector<u32> px;
    std::vector<u8> state;  // per texel: untouched, filled in, made transparent
};
void clear_areas(std::vector<u32>& px, int w, int h, const Page& page, int lang,
                 std::vector<std::pair<size_t, u32>>& keeps, PackArt* hd = nullptr) {
    for (const Rect& r : page.rects) {
        if (!(r.languages & (1 << lang)) || r.clear == Clear::kNone) continue;
        const Bounds a = r.area.empty() ? r.box : r.area;
        const int x0 = std::max(0, static_cast<int>(std::floor(a.x0))), x1 = std::min(w, static_cast<int>(std::ceil(a.x1)));
        const int y0 = std::max(0, static_cast<int>(std::floor(a.y0))), y1 = std::min(h, static_cast<int>(std::ceil(a.y1)));
        auto cleared = [&](int x, int y) {
            return x >= x0 && x < x1 && y >= y0 && y < y1 && (!r.oval.set() || r.oval.holds(x, y));
        };
        if (r.keep)
            for (int y = y0; y < y1; ++y)
                for (int x = x0; x < x1; ++x) {
                    if ((r.keep & kKeepOutside) && r.oval.set() && r.oval.holds(x, y)) continue;
                    const size_t i = static_cast<size_t>(y) * w + x;
                    if (kept(px[i], r.keep)) keeps.push_back({i, px[i]});
                }
        if (r.clear == Clear::kTransparent) {
            for (int y = y0; y < y1; ++y)
                for (int x = x0; x < x1; ++x) {
                    if (!cleared(x, y)) continue;
                    const size_t i = static_cast<size_t>(y) * w + x;
                    px[i] = 0;
                    if (hd) {
                        hd->px[i] = 0;
                        hd->state[i] = PackArt::kHole;
                    }
                }
            continue;
        }
        auto median = [](std::vector<Col>& c) {  // the middle one by brightness
            std::sort(c.begin(), c.end(), [](const Col& p, const Col& q) { return luma(p) < luma(q); });
            return c[c.size() / 2];
        };
        if (r.clear == Clear::kRows) {
            // each row from the art beside its cleared texels (of three texels on each side the
            // middle one by brightness, so that a stray pixel of a letter or a line next to it does
            // not count), or from the rect's donor columns where the art beside it is no background
            auto side = [&](const std::vector<u32>& art, int y, int from, int step) -> std::optional<Col> {
                std::vector<Col> c;
                for (int k = 0; k < 3; ++k) {
                    const int x = from + step * k;
                    if (x >= 0 && x < w) c.push_back(unpack(art[static_cast<size_t>(y) * w + x]));
                }
                if (c.empty()) return std::nullopt;
                return median(c);
            };
            for (int y = y0; y < y1; ++y) {
                int xs = x1, xe = x0;
                for (int x = x0; x < x1; ++x)
                    if (cleared(x, y)) {
                        xs = std::min(xs, x);
                        xe = x + 1;
                    }
                if (xs >= xe) continue;
                auto fill_row = [&](std::vector<u32>& art) {
                    std::optional<Col> l, rr;
                    if (r.donor[1] > r.donor[0]) {
                        std::vector<Col> c;
                        for (int x = r.donor[0]; x < r.donor[1] && x < w; ++x)
                            c.push_back(unpack(art[static_cast<size_t>(y) * w + x]));
                        if (!c.empty()) l = rr = median(c);
                    } else {
                        l = side(art, y, xs - 1, -1);
                        rr = side(art, y, xe, 1);
                    }
                    if (!l) l = rr;
                    if (!rr) rr = l;
                    if (!l) return;
                    for (int x = xs; x < xe; ++x)
                        if (cleared(x, y))
                            art[static_cast<size_t>(y) * w + x] = pack(
                                mix(*l, *rr, static_cast<float>(x - xs + 1) / static_cast<float>(xe - xs + 1)));
                };
                fill_row(px);
                if (!hd) continue;
                fill_row(hd->px);
                for (int x = xs; x < xe; ++x)
                    if (cleared(x, y)) hd->state[static_cast<size_t>(y) * w + x] = PackArt::kFilled;
            }
            continue;
        }
        std::vector<u32> around;
        for (int y = std::max(0, y0 - 2); y < std::min(h, y1 + 2); ++y)
            for (int x = std::max(0, x0 - 2); x < std::min(w, x1 + 2); ++x)
                if (!cleared(x, y)) around.push_back(px[static_cast<size_t>(y) * w + x]);
        std::sort(around.begin(), around.end());
        std::vector<u8> unknown(static_cast<size_t>(w) * h, 0);
        std::vector<std::pair<int, int>> todo;
        for (int y = y0; y < y1; ++y)
            for (int x = x0; x < x1; ++x)
                if (cleared(x, y) &&
                    (r.clear == Clear::kFill ||
                     !std::binary_search(around.begin(), around.end(), px[static_cast<size_t>(y) * w + x]))) {
                    todo.push_back({x, y});
                    unknown[static_cast<size_t>(y) * w + x] = 1;
                }
        if (r.clear == Clear::kPlate) {
            // light pixels away from the plate's dark border: the old letter's outline
            for (int y = y0; y < y1; ++y)
                for (int x = x0; x < x1; ++x) {
                    const size_t i = static_cast<size_t>(y) * w + x;
                    if (unknown[i] || !cleared(x, y) || luma(unpack(px[i])) < 175.0f / 255.0f) continue;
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
        // the art around that is no source: the kept colours and their edges (frame lines, arrows)
        std::vector<u8> foreign(static_cast<size_t>(w) * h, 0);
        if (r.keep)
            for (int y = std::max(0, y0 - 1); y < std::min(h, y1 + 1); ++y)
                for (int x = std::max(0, x0 - 1); x < std::min(w, x1 + 1); ++x) {
                    const size_t i = static_cast<size_t>(y) * w + x;
                    if (!unknown[i] && tinted(px[i], r.keep)) foreign[i] = 1;
                }
        const bool smoothed = r.clear == Clear::kPlate || r.clear == Clear::kFill;
        if (hd) {
            for (const auto& [x, y] : todo) hd->state[static_cast<size_t>(y) * w + x] = PackArt::kFilled;
            fill_in(hd->px, w, h, todo, unknown, foreign, smoothed);
        }
        fill_in(px, w, h, std::move(todo), std::move(unknown), foreign, smoothed);
    }
}

// The image `k` times larger, each pixel a block.
void enlarge(const u32* src, int w, int h, int k, std::vector<u32>& out) {
    const int pw = w * k, ph = h * k;
    out.resize(static_cast<size_t>(pw) * ph);
    for (int y = 0; y < h; ++y) {
        const u32* row = &src[static_cast<size_t>(y) * w];
        u32* dst = &out[static_cast<size_t>(y) * k * pw];
        for (int x = 0; x < w; ++x)
            for (int i = 0; i < k; ++i) dst[x * k + i] = row[x];
        for (int j = 1; j < k; ++j) std::memcpy(dst + static_cast<size_t>(j) * pw, dst, sizeof(u32) * pw);
    }
}

// What each rect of a page shows.
std::vector<Visual> visuals_of(const Page& page, const GlyphState& g) {
    std::vector<Visual> v;
    v.reserve(page.rects.size());
    for (const Rect& r : page.rects) v.push_back(visual_of(g, r.input));
    return v;
}

// The glyphs of a page on its cleared image, `k` times its size.
void draw_glyphs(const Page& page, int lang, GlyphSet set, const std::vector<Visual>& visuals, int w, int h, int k,
                 std::vector<u32>& out) {
    Canvas cv{out.data(), w * k, h * k, k, {}};
    Painter pt{cv, set, theme_of(set)};
    for (size_t n = 0; n < page.rects.size(); ++n) {
        const Rect& r = page.rects[n];
        if (!(r.languages & (1 << lang))) continue;
        const Visual& v = visuals[n];
        const Bounds a = r.area.empty() ? r.box : r.area;
        cv.clip = {std::min(a.x0, r.box.x0), std::min(a.y0, r.box.y0), std::max(a.x1, r.box.x1), std::max(a.y1, r.box.y1)};
        switch (r.slot) {
        case Slot::kButton:
            if ((r.style & 1) && !round_visual(v, set)) {
                // a plate where the old button was (its oval), the glyph a little inside it
                const Bounds pb = r.oval.set() ? around(r.oval.cx, r.oval.cy, r.oval.rx, r.oval.ry) : r.box;
                pt.plate(pb);
                const float ix = pb.w() * 0.14f, iy = pb.h() * 0.14f;
                pt.visual(v, {pb.x0 + ix, pb.y0 + iy, pb.x1 - ix, pb.y1 - iy});
                break;
            }
            pt.visual(v, r.box);
            break;
        case Slot::kOval: pt.visual(v, r.box, true); break;
        case Slot::kTile: {
            // (style 4 and up: the tile inset in its cell, the screenshot's path outline stays around it)
            const float f = r.style & 4 ? 0.06f : 0.0f;
            pt.tile(v, {r.box.x0 + r.box.w() * f, r.box.y0 + r.box.h() * f, r.box.x1 - r.box.w() * f, r.box.y1 - r.box.h() * f},
                    r.style & 3);
            break;
        }
        case Slot::kLetter: pt.letter(v, r.box, r.style); break;
        case Slot::kWord: pt.word(v, r.box, r.style, r.align); break;
        }
    }
}

void patch_page(const Page& page, int lang, const GlyphState& g, const u32* src, int w, int h, int k,
                std::vector<u32>& out) {
    if (page.diagram) {
        // the last drawing of each diagram is kept: the help archive is loaded anew each time a
        // help page opens, and drawing the page takes up to a few hundred ms at 4x
        struct Drawn {
            GlyphState g;
            int k = 0;
            std::vector<u32> px;
        };
        static std::map<int, Drawn> drawn;
        Drawn& d = drawn[page.diagram];
        if (d.k != k || !(d.g == g) || d.px.size() != static_cast<size_t>(w) * k * h * k) {
            d.px.assign(static_cast<size_t>(w) * k * h * k, 0);
            Canvas cv{d.px.data(), w * k, h * k, k, {}};
            draw_diagram(cv, page.diagram, g);
            d.g = g;
            d.k = k;
        }
        out = d.px;
        return;
    }
    std::vector<u32> base(src, src + static_cast<size_t>(w) * h);
    std::vector<std::pair<size_t, u32>> keeps;
    clear_areas(base, w, h, page, lang, keeps);
    enlarge(base.data(), w, h, k, out);
    draw_glyphs(page, lang, g.set, visuals_of(page, g), w, h, k, out);
    const int pw = w * k;
    for (const auto& [i, c] : keeps) {
        const int x = static_cast<int>(i % static_cast<size_t>(w)), y = static_cast<int>(i / static_cast<size_t>(w));
        for (int j = 0; j < k; ++j)
            for (int q = 0; q < k; ++q) out[static_cast<size_t>(y * k + j) * pw + x * k + q] = c;
    }
}

// The texels around a pixel (x, y: its texel; i, j: its place in there, 0..k-1), weighted as a linear
// filter would.
struct Taps {
    size_t at[4];
    float weight[4];
};
Taps taps(int x, int y, int i, int j, int k, int w, int h) {
    const float fx = (static_cast<float>(i) + 0.5f) / static_cast<float>(k) - 0.5f;
    const float fy = (static_cast<float>(j) + 0.5f) / static_cast<float>(k) - 0.5f;
    const float ax = std::fabs(fx), ay = std::fabs(fy);
    Taps t;
    for (int q = 0; q < 4; ++q) {
        const int nx = std::clamp(x + (q & 1 ? (fx < 0.0f ? -1 : 1) : 0), 0, w - 1);
        const int ny = std::clamp(y + (q & 2 ? (fy < 0.0f ? -1 : 1) : 0), 0, h - 1);
        t.at[q] = static_cast<size_t>(ny) * w + nx;
        t.weight[q] = (q & 1 ? ax : 1.0f - ax) * (q & 2 ? ay : 1.0f - ay);
    }
    return t;
}

// The same on a texture pack's image `hd` of the page, `hk` times its size: the art stays the pack's,
// the glyphs are drawn at the pack's resolution (or finer: `hk` times `m`, the art's pixels doubled as
// the nearest sampling would).
void patch_pack_page(const Page& page, int lang, GlyphSet set, const std::vector<Visual>& visuals, const u32* src,
                     int w, int h, const u32* hd, int hk, int m, std::vector<u32>& out) {
    const int hw = w * hk, k = hk * m, pw = w * k;
    const size_t texels = static_cast<size_t>(w) * h;
    // the pack's art at the page's size: the middle of each texel's block (its edges hold some of the
    // texels beside it, an old button's border where the fill takes its colours from)
    PackArt art{std::vector<u32>(texels), std::vector<u8>(texels, PackArt::kArt)};
    const int m0 = hk / 4, m1 = hk - m0;
    for (int y = 0; y < h; ++y)
        for (int x = 0; x < w; ++x) {
            u32 s[4] = {};
            for (int j = m0; j < m1; ++j) {
                const u32* p = &hd[static_cast<size_t>(y * hk + j) * hw + static_cast<size_t>(x) * hk];
                for (int i = m0; i < m1; ++i) {
                    const u32 a = p[i] >> 24;
                    s[0] += (p[i] & 255) * a;
                    s[1] += ((p[i] >> 8) & 255) * a;
                    s[2] += ((p[i] >> 16) & 255) * a;
                    s[3] += a;
                }
            }
            if (!s[3]) continue;
            const u32 n = static_cast<u32>((m1 - m0) * (m1 - m0)), a = s[3];
            art.px[static_cast<size_t>(y) * w + x] = ((s[0] + a / 2) / a) | (((s[1] + a / 2) / a) << 8) |
                                                     (((s[2] + a / 2) / a) << 16) | (((a + n / 2) / n) << 24);
        }
    const std::vector<u32> before = art.px;
    std::vector<u32> base(src, src + texels);
    std::vector<std::pair<size_t, u32>> keeps;
    clear_areas(base, w, h, page, lang, keeps, &art);
    enlarge(hd, hw, h * hk, m, out);
    // the texels of what lies over a button (it is put back below), also where it goes on beside the area
    enum : u8 { kBack = 1, kGoesOn = 2 };
    std::vector<u8> line(texels, 0);
    auto areas = [&](auto&& each) {  // the areas such things are kept in
        for (const Rect& r : page.rects) {
            if (!(r.languages & (1 << lang)) || !r.keep || r.clear == Clear::kNone) continue;
            const Bounds a = r.area.empty() ? r.box : r.area;
            each(r, std::max(0, static_cast<int>(std::floor(a.x0))), std::max(0, static_cast<int>(std::floor(a.y0))),
                 std::min(w, static_cast<int>(std::ceil(a.x1))), std::min(h, static_cast<int>(std::ceil(a.y1))));
        }
    };
    areas([&](const Rect& r, int x0, int y0, int x1, int y1) {
        for (int y = std::max(0, y0 - 1); y < std::min(h, y1 + 1); ++y)
            for (int x = std::max(0, x0 - 1); x < std::min(w, x1 + 1); ++x) {
                const size_t i = static_cast<size_t>(y) * w + x;
                if ((x < x0 || x >= x1 || y < y0 || y >= y1) && kept(src[i], r.keep)) line[i] = kGoesOn;
            }
    });
    for (const auto& [i, c] : keeps) line[i] = kBack;
    // the cleared texels, and half a texel around them (an upscaled picture's old button reaches that
    // far): the fill between the texels' centres, or nothing where the game's page has nothing
    std::vector<u8> touched(texels, 0);
    auto touch = [&](int x, int y) {
        for (int ny = std::max(0, y - 1); ny <= std::min(h - 1, y + 1); ++ny)
            for (int nx = std::max(0, x - 1); nx <= std::min(w - 1, x + 1); ++nx)
                touched[static_cast<size_t>(ny) * w + nx] = 1;
    };
    for (int y = 0; y < h; ++y)
        for (int x = 0; x < w; ++x)
            if (art.state[static_cast<size_t>(y) * w + x] != PackArt::kArt) touch(x, y);
    for (int y = 0; y < h; ++y)
        for (int x = 0; x < w; ++x) {
            const size_t t = static_cast<size_t>(y) * w + x;
            if (!touched[t]) continue;
            const bool beside = art.state[t] == PackArt::kArt, nothing = src[t] >> 24 == 0;
            for (int j = 0; j < k; ++j)
                for (int i = 0; i < k; ++i) {
                    u32& px = out[static_cast<size_t>(y * k + j) * pw + static_cast<size_t>(x * k + i)];
                    if (art.state[t] == PackArt::kHole) {
                        px = 0;
                        continue;
                    }
                    const Taps n = taps(x, y, i, j, k, w, h);
                    float s[4] = {}, share = 0.0f, hole = 0.0f;
                    for (int q = 0; q < 4; ++q) {
                        const size_t ni = n.at[q];
                        const float wgt = n.weight[q];
                        const bool goesOn = beside && line[ni];  // (a line that is put back has no edge here)
                        const Col c = unpack(goesOn ? before[ni] : art.px[ni]);
                        s[0] += c.r * c.a * wgt;
                        s[1] += c.g * c.a * wgt;
                        s[2] += c.b * c.a * wgt;
                        s[3] += c.a * wgt;
                        if (art.state[ni] == PackArt::kFilled && !goesOn) share += wgt;
                        if (art.state[ni] == PackArt::kHole && nothing) hole += wgt;
                    }
                    share = beside ? std::min(1.0f, share * 2.0f) : 1.0f;
                    if (share <= 0.0f && hole <= 0.0f) continue;
                    Col old = unpack(px);
                    old.a *= std::max(0.0f, 1.0f - hole * 2.0f);
                    const float keep = old.a * (1.0f - share), a = s[3] * share + keep;
                    if (a <= 0.0f) {
                        px = 0;
                        continue;
                    }
                    px = pack({(s[0] * share + old.r * keep) / a, (s[1] * share + old.g * keep) / a,
                               (s[2] * share + old.b * keep) / a, a});
                }
        }
    draw_glyphs(page, lang, set, visuals, w, h, k, out);
    // what lies over a button goes back: the pack's pixels in the middle of it; towards its edge, where
    // they are mixed with the old button, its texels' colours
    if (keeps.empty()) return;
    std::fill(touched.begin(), touched.end(), u8{0});
    for (const auto& [i, c] : keeps)
        touch(static_cast<int>(i % static_cast<size_t>(w)), static_cast<int>(i / static_cast<size_t>(w)));
    areas([&](const Rect& r, int x0, int y0, int x1, int y1) {
        for (int y = y0; y < y1; ++y)
            for (int x = x0; x < x1; ++x) {
                if (!touched[static_cast<size_t>(y) * w + x]) continue;
                if ((r.keep & kKeepOutside) && r.oval.set() && r.oval.holds(x, y)) continue;
                for (int j = 0; j < k; ++j)
                    for (int i = 0; i < k; ++i) {
                        const Taps n = taps(x, y, i, j, k, w, h);
                        float s[4] = {}, on = 0.0f;
                        for (int q = 0; q < 4; ++q) {
                            if (!line[n.at[q]]) continue;
                            const Col c = unpack(before[n.at[q]]);
                            s[0] += c.r * n.weight[q];
                            s[1] += c.g * n.weight[q];
                            s[2] += c.b * n.weight[q];
                            on += n.weight[q];
                        }
                        const float cover = std::min(1.0f, (on - 0.3f) * 2.5f);
                        if (cover <= 0.0f) continue;
                        const Col own = unpack(hd[static_cast<size_t>(y * hk + j / m) * hw + static_cast<size_t>(x * hk + i / m)]);
                        const Col c = mix({s[0] / on, s[1] / on, s[2] / on, 1.0f}, own,
                                          std::clamp(on * 4.0f - 3.0f, 0.0f, 1.0f));
                        blend(out[static_cast<size_t>(y * k + j) * pw + static_cast<size_t>(x * k + i)], c, cover);
                    }
            }
    });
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
    // (the diagrams' layout: a Wii U Pro Controller and a Switch Pro Controller show the same
    // glyphs, so the generation stays when one replaces the other)
    const u32 wiiu = layout_of(input::glyphs()) == Layout::kWiiU ? 8u : 0u;
    return (input::glyph_generation() << 4) | wiiu | static_cast<u32>(upload_scale());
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

PackPatch pack_patch(const void* image, int w, int h) {
    if (!prompts_replaced()) return {};
    const auto it = g_tags.find(image);
    if (it == g_tags.end() || it->second.page->w != w || it->second.page->h != h || it->second.page->diagram) return {};
    const GlyphState& g = input::glyphs();
    return [page = it->second.page, lang = it->second.lang, set = g.set, visuals = visuals_of(*it->second.page, g),
            least = upload_scale(), w, h](const std::vector<u32>& pixels, const u32* hd, int hdW, int hdH,
                                          std::vector<u32>& out, int& outScale) {
        const int hk = hdW / w;
        if (hk < 1 || hdW != w * hk || hdH != h * hk) {
            log_info("button prompts: the texture pack's %s is %dx%d, not a whole multiple of %dx%d: the game's page is "
                     "used", page->name, hdW, hdH, w, h);
            return false;
        }
        const u64 t0 = SDL_GetPerformanceCounter();
        const int m = (least + hk - 1) / hk;
        outScale = hk * m;
        patch_pack_page(*page, lang, set, visuals, pixels.data(), w, h, hd, hk, m, out);
        log_info("button prompts: %s %s (%dx%d) on the texture pack's page in %.1f ms", glyph_set_name(set), page->name,
                 w * outScale, h * outScale,
                 static_cast<double>(SDL_GetPerformanceCounter() - t0) * 1000.0 /
                     static_cast<double>(SDL_GetPerformanceFrequency()));
        return true;
    };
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
    // Native widescreen (render_draw): 2D drawn with these spans the wide screen: "white" (fades,
    // flashes, letterbox bars, shades and every other panel), the stage name's band (fwin_00) and
    // the transmission noise of the cut scenes (gnoise, gnoise2); over a 3D view also the bands
    // (obi_00: battle help, tutorials, "Your party was defeated", top bands; obi_01: the bottom band
    // that goes with it; obi_02: attack names) and the black cover of the ending's epilogue
    // (black1), which stay 4:3 on 2D screens (the menus' bands). Every image keeps its name for
    // --trace-gx.
    {
        const std::string n = name_of(name);
        int snap = gxi::kSnapNever;
        if (index == 0 && (n == "white" || n == "fwin_00" || n == "gnoise" || n == "gnoise2"))
            snap = gxi::kSnapAlways;
        else if (index == 0 && (n == "obi_00" || n == "obi_01" || n == "obi_02" || n == "black1"))
            snap = gxi::kSnapOver3d;
        gxi::texture_tag_name(image, index == 0 ? n : n + "/" + std::to_string(index), snap);
    }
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
#define HELP(page, arc) \
    { page, { "help/US/" arc ".arc", "help/french/" arc ".arc", "help/German/" arc ".arc" } }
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
        {"help_00", {"help/US/help_00.arc", "help/french/help_00.arc", "help/German/help_00.arc"}},
        {"help_00a", {"help/US/help_00a.arc", "help/french/help_00a.arc", "help/German/help_00a.arc"}},
        HELP("help_03", "help_03"), HELP("help_08", "help_08"), HELP("help_0a", "help_0a"),
        HELP("help_10", "help_10"), HELP("help_11", "help_11"), HELP("help_12", "help_12"),
        HELP("help_13", "help_13"), HELP("help_14", "help_14"), HELP("help_15", "help_15"),
        HELP("help_16", "help_16"), HELP("help_17", "help_17"), HELP("help_18", "help_18"),
        HELP("help_19", "help_19"), HELP("help_1a", "help_1a"), HELP("help_1b", "help_1b"),
        HELP("help_1c", "help_1c"), HELP("help_1d", "help_1c"),
    };
#undef HELP
    static const Family families[] = {Family::kGameCube,  Family::kXbox,       Family::kPlayStation5,
                                      Family::kPlayStation4, Family::kSwitchPro, Family::kSwitch2Pro,
                                      Family::kWiiUPro,   Family::kKeyboard};
    constexpr int k = 4;
    static const char* const langs[3] = {"en", "fr", "de"};
    int written = 0;
    for (const Source& s : sources) {
        // a page gets a file per language when its table entry differs by language or when the
        // French or German image is another one (a smaller copy of a help screenshot)
        std::vector<u32> img[3];
        int iw[3] = {}, ih[3] = {};
        for (int lang = 0; lang < 3; ++lang) {
            const std::filesystem::path file = gameRoot / "files" / "data" / s.files[lang];
            if (!load_image(read_file(file), s.page, img[lang], iw[lang], ih[lang]))
                log_warn("glyph sheet: %s not found in %s", s.page, file.string().c_str());
        }
        bool perLanguage = false;
        for (int lang = 1; lang < 3; ++lang)
            if (iw[lang] != iw[0] || ih[lang] != ih[0] || img[lang] != img[0]) perLanguage = true;
        for (int lang = 0; lang < 3; ++lang) {
            const std::vector<u32>& px = img[lang];
            const int w = iw[lang], h = ih[lang];
            if (px.empty()) continue;
            const Page* page = find_page(s.page, w, h);
            if (!page) {
                log_warn("glyph sheet: %s is %dx%d, not the table's size", s.page, w, h);
                continue;
            }
            if (std::any_of(page->rects.begin(), page->rects.end(), [](const Rect& r) { return r.languages != 7; }))
                perLanguage = true;
            if (lang > 0 && !perLanguage) break;
            // the crop: every button image of the page and some margin
            Bounds c{1e9f, 1e9f, -1e9f, -1e9f};
            if (page->diagram) c = {6, 6, static_cast<float>(w - 6), static_cast<float>(h - 6)};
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
