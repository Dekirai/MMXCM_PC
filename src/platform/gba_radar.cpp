// The GBA radar program (data/bin/gbaradar.bin), rebuilt natively: nothing of its ARM code runs.
// What it does, frame by frame (comments name the program's routines by their GBA addresses):
// - link (interrupt 02010E8C): a reset command makes it offer its game code (the image header's
//   code, which the game patched to the disc's) with PSF1; once the GameCube read it and wrote the
//   same code back it sets PSF0 | PSF1 and takes item packets {0, slot, x, z}: slot 0..3 at
//   (10 x, 10 z) in its units (100 game units), slot 4 clears all four. A watchdog (0201101C)
//   hard-resets the GBA after 26 frames without a transfer, a reset counter after 30 resets in a row.
// - main loop (02010C18): R / L zoom in / out (levels 0, 2, 4, a click each), A / B make the
//   picture brighter / darker (3 levels), the item blips are placed around the player's arrow
//   (020101FC), the display frame's animation runs (02010864), and the nearest item sets the beep:
//   louder and more often the closer it is.
// - display: mode 0 with BG0 (the display frame, on top), BG1 (the radar rings of the zoom level)
//   and sprites (the player's arrow, four blips), all from the program's own data.
// The pictures and sounds are decoded at run time from the program image the game sends: its
// LZ77-packed block (the program unpacks it with the boot ROM's LZ77UnCompWram) holds the tiles,
// maps, palettes and 8-bit samples. Nothing of it is stored in the port. An image that is not the
// known one (checked by the unpacked block's CRC-32) gets a procedural radar with the same logic.
#include "platform/gba.h"

#include "common/log.h"
#include "platform/audio.h"
#include "platform/host.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <vector>

namespace gba {
namespace {

// ---- the program's data block (offsets into the unpacked block, GBA address - 0x02010000)
constexpr u32 kBlockSize = 0x1C998;
constexpr u32 kBlockCrc = 0x26EA5271;
constexpr u32 kPlayerTiles[3] = {0x3830, 0x3630, 0x3410};  // per zoom level 0, 2, 4: 32x32, 16 tiles
constexpr u32 kPlayerPalette = 0x3610;
constexpr u32 kBlipTiles[3] = {0x3B50, 0x3AD0, 0x3A30};  // 16x16, 4 tiles
constexpr u32 kBlipPalette = 0x3AB0;
constexpr u32 kFrameMap = 0x3BD0;  // BG0: the display frame, 32x32 entries
constexpr u32 kRadarMap = 0x43D0;  // BG1: the rings (columns 18..31 mirror 0..13 when loaded)
constexpr u32 kPing = 0x50A0, kClick = 0x7948;  // sample headers: type, status, frequency << 10, loop, size
constexpr u32 kFrameOrder = 0x8244;             // u16[10]: the display frame's animation
constexpr u32 kFrameTiles0 = 0x8258, kFrameTiles1 = 0xA278;  // frame 0; frames 1..5 every 0x2000
constexpr u32 kFramePalette = 0xA258;
constexpr u32 kRadarTiles[3] = {0x19C98, 0x16F98, 0x14278};  // 360 tiles per zoom level
constexpr u32 kRadarPalette = 0x16F78;

bool g_known = false;   // the block is the known one (else procedural)
std::vector<u8> g_data;  // the unpacked block

// ---- program state (IWRAM variables of the program)
bool g_running = false;
u32 g_key = 0;           // TRANS_KEY = EXPECT_KEY: the header's game code
bool g_connected = false;
u8 g_joyStep = 0;        // handshake: 1 reset seen, 2 code read
u8 g_flags = 0;          // JOYSTAT bits 4 and 5
bool g_timeout = false;  // a watchdog timeout happened (a later handshake is refused)
u8 g_resets = 0, g_since = 0;  // resets in a row, transfers since the last reset
int g_watchdog = 0;
bool g_hardReset = false;
s16 g_slot[4][2];        // item positions in program units (100 game units), x right, y forward
s16 g_zoom = 2, g_zoomPrev = 2, g_bright = 1;
u16 g_held = 0;
u32 g_count = 0;         // the display frame's animation counter
int g_frameShown = 0;    // its frame 0..5
u32 g_pingCount = 0;
struct Blip {
    int x, y;
    bool shown;
};
Blip g_blip[4];

u16 rd16(u32 off) { return off + 1 < g_data.size() ? static_cast<u16>(g_data[off] | g_data[off + 1] << 8) : 0; }
u32 rd32(u32 off) { return off + 3 < g_data.size() ? rd16(off) | static_cast<u32>(rd16(off + 2)) << 16 : 0; }

u32 crc32(const u8* p, size_t n) {
    u32 c = 0xFFFFFFFFu;
    for (size_t i = 0; i < n; ++i) {
        c ^= p[i];
        for (int k = 0; k < 8; ++k) c = (c >> 1) ^ (0xEDB88320u & (0u - (c & 1u)));
    }
    return ~c;
}

// The boot ROM's LZ77 format (type 0x10): flag bytes, high bit first; a set flag is a back
// reference of 3..18 bytes at a distance of 1..4096.
bool lz77(const u8* src, size_t avail, std::vector<u8>& out) {
    if (avail < 4 || (src[0] & 0xF0) != 0x10) return false;
    const u32 size = static_cast<u32>(src[1] | src[2] << 8 | src[3] << 16);
    if (size == 0 || size > 0x40000) return false;
    out.clear();
    out.reserve(size);
    size_t p = 4;
    while (out.size() < size) {
        if (p >= avail) return false;
        const u8 flags = src[p++];
        for (int bit = 0; bit < 8 && out.size() < size; ++bit) {
            if (flags & (0x80 >> bit)) {
                if (p + 1 >= avail) return false;
                const u32 n = (src[p] >> 4) + 3u, d = ((src[p] & 0xFu) << 8 | src[p + 1]) + 1u;
                p += 2;
                if (d > out.size()) return false;
                for (u32 i = 0; i < n && out.size() < size; ++i) out.push_back(out[out.size() - d]);
            } else {
                if (p >= avail) return false;
                out.push_back(src[p++]);
            }
        }
    }
    return true;
}

// The loader at 0x144 unpacks the block named by its two literals (source and destination).
bool unpack(const u8* image, u32 size) {
    g_data.clear();
    if (size < 0x168) return false;
    auto word = [&](u32 off) { return static_cast<u32>(image[off] | image[off + 1] << 8 | image[off + 2] << 16 | image[off + 3] << 24); };
    const u32 src = word(0x160), dst = word(0x164);
    if (src < 0x02000000u || src - 0x02000000u >= size || dst != 0x02010000u) return false;
    const u32 off = src - 0x02000000u;
    return lz77(image + off, size - off, g_data) && g_data.size() == kBlockSize &&
           crc32(g_data.data(), g_data.size()) == kBlockCrc;
}

// ---- sound: the program's two samples, or synthesized ones for an unknown image
constexpr float kLevel = 0.7f;  // the GBA's full volume against the game's own sound

void load_sounds() {
    auto sample = [](int voice, u32 header, double synthHz, double seconds, bool ping) {
        if (g_known) {
            const u32 rate = rd32(header + 4) >> 10, n = rd32(header + 12);
            if (header + 16 + n <= g_data.size() && rate > 0) {
                audio::gba_sample(voice, reinterpret_cast<const s8*>(g_data.data() + header + 16), n, rate);
                return;
            }
        }
        // a sonar ping (a sine dying away with an echo) or two short square clicks
        const u32 rate = 15768, n = static_cast<u32>(seconds * rate);
        std::vector<s8> pcm(n);
        for (u32 i = 0; i < n; ++i) {
            const double t = static_cast<double>(i) / rate;
            double v;
            if (ping) {
                const double env = std::exp(-t * 9.0) * std::min(1.0, t / 0.03) + 0.2 * std::exp(-std::fabs(t - 0.2) * 25.0);
                v = std::sin(2.0 * 3.14159265358979 * synthHz * t) * env;
            } else {
                const bool on = t < 0.02 || (t >= 0.08 && t < 0.1);
                v = on ? (std::fmod(t * synthHz, 1.0) < 0.5 ? 0.3 : -0.3) : 0.0;
            }
            pcm[i] = static_cast<s8>(std::lround(std::clamp(v, -1.0, 1.0) * 120.0));
        }
        audio::gba_sample(voice, pcm.data(), n, rate);
    };
    sample(0, kPing, 1026.0, 0.66, true);
    sample(1, kClick, 970.0, 0.125, false);
}

// m4aSongNumStart: song 0 (the ping) on player 0, song 1 (the click) on player 1; a song that
// plays starts again. A new song starts at the normal volume (64 of 127).
void play(int voice) {
    const HostConfig& c = host_config();
    if (!c.gbaSound) return;
    audio::gba_play(voice, kLevel * 64.0f / 127.0f * static_cast<float>(c.gbaVolume) / 100.0f);
}

// ---- the program's routines

// 02010540 / 02010908: the four palettes at the brightness level (each 5-bit component times
// (256 - 32 level) / 256); applied when drawn.
// 020101FC: the blips. Zoom 0 shows +-1200 units (x / 10), zoom 4 the nearest part (7 x / 30);
// zoom 2 is scaled 95/600 across and 1/6 up (so in the original). Off screen: hidden.
void place_blips() {
    for (int i = 0; i < 4; ++i) {
        const int X = g_slot[i][0], Y = g_slot[i][1];
        int sx = 0, sy = 0;
        switch (g_zoom) {
        case 0: sx = X / 10; sy = Y / 10; break;
        case 1: sx = 4 * X / 30; sy = 4 * Y / 30; break;
        case 2: sx = 95 * X / 600; sy = Y / 6; break;
        case 3: sx = X / 5; sy = Y / 5; break;
        default: sx = 7 * X / 30; sy = 7 * Y / 30; break;
        }
        const int x = static_cast<s16>(static_cast<u16>(112 + sx)), y = static_cast<s16>(static_cast<u16>(72 - sy));
        g_blip[i] = {x, y, x >= -16 && x <= 256 && y >= -16 && y <= 160};
    }
}

// 02010864: every 4th frame the next picture of the display frame (0 1 2 3 4 5 4 3 2 1).
void animate_frame() {
    ++g_count;
    if (g_count & 3) return;
    const u32 i = (g_count % 40) / 4;
    const int f = g_known ? static_cast<s16>(rd16(kFrameOrder + 2 * i)) : static_cast<int>(i < 6 ? i : 10 - i);
    if (f >= 0 && f <= 5) g_frameShown = f;
}

// The interrupt handler's transfer counting (02010E8C): a reset after fewer than three other
// transfers counts towards the 30 that hard-reset the GBA; the third transfer clears the count.
void count_transfer(bool reset) {
    g_watchdog = 0;
    if (reset) {
        if (g_since <= 2 && ++g_resets > 29) g_hardReset = true;
        g_since = 0;
    } else if (g_since > 1) {
        g_resets = 0;
    } else {
        ++g_since;
    }
}

void joy_error() {
    g_flags = 0;
    g_connected = false;
    g_joyStep = 0;
}

}  // namespace

namespace program {

bool start(const u8* image, u32 size) {
    g_known = unpack(image, size);
    if (!g_known) g_data.clear();
    // 02010B64: zoom 2, brightness 1, no items; the link waits for the GameCube's reset
    g_running = true;
    g_key = size >= 0xB0 ? static_cast<u32>(image[0xAC] | image[0xAD] << 8 | image[0xAE] << 16 | image[0xAF] << 24) : 0;
    g_connected = false;
    g_joyStep = 0;
    g_flags = 0;
    g_timeout = false;
    g_resets = g_since = 0;
    g_watchdog = 0;
    g_hardReset = false;
    for (auto& s : g_slot) s[0] = s[1] = 1200;
    g_zoom = g_zoomPrev = 2;
    g_bright = 1;
    g_held = 0;
    g_count = 0;
    g_frameShown = 0;
    g_pingCount = 0;
    place_blips();
    load_sounds();
    return g_known;
}

void stop() {
    g_running = false;
    g_connected = false;
    g_flags = 0;
    audio::gba_stop();
}

u32 joy_reset() {
    // 02010E60: offer the code, PSF1
    count_transfer(true);
    g_flags = 0x20;
    g_connected = false;
    g_joyStep = 1;
    return g_key;
}

void joy_sent() {
    // 02010E38: only while the handshake waits for it
    count_transfer(false);
    if (!g_connected && g_joyStep == 1) g_joyStep = 2;
    else joy_error();
}

void joy_received(u32 word) {
    // 02010DA0
    count_transfer(false);
    if (!g_connected) {
        if (g_joyStep != 2) {
            joy_error();
            return;
        }
        if (word == g_key && !g_timeout) {
            g_flags = 0x30;
            g_connected = true;
            log_info("gba: handshake done: the radar is linked");
        }
        g_joyStep = 0;
        return;
    }
    const u32 slot = (word >> 8) & 0xFF;
    if (slot == 4) {
        for (auto& s : g_slot) s[0] = s[1] = 1200;
    } else if (slot < 4) {
        g_slot[slot][0] = static_cast<s16>(10 * static_cast<s8>(word >> 16));
        g_slot[slot][1] = static_cast<s16>(10 * static_cast<s8>(word >> 24));
    }
}

u8 joy_flags() { return g_running ? g_flags : 0; }
bool hard_reset_due() { return g_running && g_hardReset; }
bool linked() { return g_running && g_connected; }

bool frame(u16 keys) {
    if (!g_running) return true;
    if (g_hardReset) return false;
    // 02010B40: buttons
    const u16 trig = static_cast<u16>(keys & ~g_held);
    g_held = keys;
    // zoom (L first) and brightness (A first)
    g_zoomPrev = g_zoom;
    if (trig & kKeyL) {
        g_zoom = static_cast<s16>(g_zoom - 2);
        if (g_zoom < 0) g_zoom = 0;
        else play(1);
        if (host_config().gbaLog) log_info("gba: L, zoom %d", g_zoom);
    } else if (trig & kKeyR) {
        g_zoom = static_cast<s16>(g_zoom + 2);
        if (g_zoom > 4) g_zoom = 4;
        else play(1);
        if (host_config().gbaLog) log_info("gba: R, zoom %d", g_zoom);
    }
    if (trig & kKeyA) {
        if (--g_bright < 0) g_bright = 0;
    } else if (trig & kKeyB) {
        if (++g_bright > 2) g_bright = 2;
    }
    place_blips();
    animate_frame();
    // the nearest item: the boot ROM's integer square root, at most sqrt(2880000) = 1697
    int d = 1697;
    for (const auto& s : g_slot) d = std::min(d, static_cast<int>(std::sqrt(static_cast<double>(s[0] * s[0] + s[1] * s[1]))));
    // m4aMPlayVolumeControl(player 0): volume 500 (1200 - d) / 1200 + 4, the track volume a quarter
    // of it (64 normal, 126 at the item, 1 at d = 1199). Past 1200 the original's value goes
    // negative and wraps as u16 and u8 (no beep starts there, but a beep still playing turns loud
    // when the item leaves the range or is collected); here it stays at 0 instead.
    const int v = std::max(0, 500 * (1200 - d) / 1200 + 4);
    const int volX = std::min(127, v >> 2);
    {
        const HostConfig& c = host_config();
        audio::gba_gain(0, c.gbaSound ? kLevel * static_cast<float>(volX) / 127.0f * static_cast<float>(c.gbaVolume) / 100.0f : 0.0f);
    }
    // the beep: every d / 10 + 16 frames while an item is within 1200 units
    if (d <= 1199 && ++g_pingCount >= static_cast<u32>(d / 10 + 16)) {
        play(0);
        g_pingCount = 0;
        if (host_config().gbaLog) log_info("gba: beep, nearest item %d units, volume %d", d, volX);
    }
    // 0201101C: the link watchdog
    if (++g_watchdog > 25) {
        g_timeout = true;
        return false;
    }
    return true;
}

}  // namespace program

// ---- pictures

namespace {

struct Rgb {
    u8 r, g, b;
};

// A palette of the program at the brightness level.
void palette(u32 off, std::array<Rgb, 16>& out) {
    const int f = 256 - 32 * g_bright;
    for (int i = 0; i < 16; ++i) {
        const u16 c = rd16(off + 2 * i);
        auto ch = [&](int v) {
            v = (v * f) >> 8;
            return static_cast<u8>(v << 3 | v >> 2);
        };
        out[i] = {ch(c & 31), ch((c >> 5) & 31), ch((c >> 10) & 31)};
    }
}

int tile_pixel(u32 tiles, u32 tile, int x, int y) {
    const u32 off = tiles + tile * 32 + static_cast<u32>(y) * 4 + static_cast<u32>(x) / 2;
    if (off >= g_data.size()) return 0;
    const u8 b = g_data[off];
    return (x & 1) ? b >> 4 : b & 15;
}

void put(u8* rgba, int x, int y, Rgb c) {
    if (x < 0 || y < 0 || x >= kWidth || y >= kHeight) return;
    u8* p = rgba + (static_cast<size_t>(y) * kWidth + x) * 4;
    p[0] = c.r;
    p[1] = c.g;
    p[2] = c.b;
    p[3] = 255;
}

// A text background layer (256x256, 4bpp tiles) scrolled 8 pixels to the right: colour index
// per screen pixel, 0 = transparent. `radar`: BG1, whose map the program loads with palette 1 and
// the right half mirrored.
void draw_layer(u8* rgba, u32 map, u32 tiles, const std::array<Rgb, 16>& pal, bool radar) {
    for (int sy = 0; sy < kHeight; ++sy) {
        for (int sx = 0; sx < kWidth; ++sx) {
            const int x = (sx + 8) & 255, y = sy & 255;
            const int col = x >> 3, row = y >> 3;
            u16 e = rd16(map + 2 * static_cast<u32>(row * 32 + col));
            if (radar && col > 17) e |= 0x400;
            int px = x & 7, py = y & 7;
            if (e & 0x400) px = 7 - px;
            if (e & 0x800) py = 7 - py;
            const int c = tile_pixel(tiles, e & 0x3FFu, px, py);
            if (c) put(rgba, sx, sy, pal[c]);
        }
    }
}

void draw_sprite(u8* rgba, u32 tiles, int size, int ox, int oy, const std::array<Rgb, 16>& pal) {
    const int n = size / 8;
    for (int y = 0; y < size; ++y)
        for (int x = 0; x < size; ++x) {
            const int c = tile_pixel(tiles, static_cast<u32>((y / 8) * n + x / 8), x & 7, y & 7);
            if (c) put(rgba, ox + x, oy + y, pal[c]);
        }
}

void fill(u8* rgba, Rgb c) {
    for (int i = 0; i < kWidth * kHeight; ++i) {
        rgba[4 * i] = c.r;
        rgba[4 * i + 1] = c.g;
        rgba[4 * i + 2] = c.b;
        rgba[4 * i + 3] = 255;
    }
}

Rgb dim(Rgb c) {
    const int f = 256 - 32 * g_bright;
    return {static_cast<u8>(c.r * f >> 8), static_cast<u8>(c.g * f >> 8), static_cast<u8>(c.b * f >> 8)};
}

void circle(u8* rgba, double cx, double cy, double r, Rgb c) {
    const int steps = std::max(16, static_cast<int>(r * 7));
    for (int i = 0; i < steps; ++i) {
        const double a = 6.283185307179586 * i / steps;
        put(rgba, static_cast<int>(std::floor(cx + r * std::cos(a))), static_cast<int>(std::floor(cy + r * std::sin(a))), c);
    }
}

void disc(u8* rgba, double cx, double cy, double r, Rgb in, Rgb edge) {
    for (int y = static_cast<int>(cy - r - 1); y <= static_cast<int>(cy + r + 1); ++y)
        for (int x = static_cast<int>(cx - r - 1); x <= static_cast<int>(cx + r + 1); ++x) {
            const double d = std::hypot(x + 0.5 - cx, y + 0.5 - cy);
            if (d <= r - 1.0) put(rgba, x, y, in);
            else if (d <= r) put(rgba, x, y, edge);
        }
}

// The radar without the program's data: rings every 240 units, the crosshair, the player's arrow
// and the blips in the same places.
void draw_procedural(u8* rgba) {
    fill(rgba, {0, 0, 0});
    const double cx = 119.5, cy = 79.5;
    const double scale = g_zoom == 0 ? 0.1 : (g_zoom == 2 ? 1.0 / 6.0 : 7.0 / 30.0);  // pixels per unit
    const Rgb ring = dim({106, 255, 189}), cross = dim({70, 170, 130});
    for (int x = 0; x < kWidth; ++x) put(rgba, x, 79, cross);
    for (int y = 0; y < kHeight; ++y) put(rgba, 119, y, cross);
    for (int k = 1; k <= 6; ++k) circle(rgba, cx, cy, 240.0 * k * scale, ring);
    const Rgb arrow = dim({170, 240, 255});
    const int h = g_zoom == 0 ? 6 : (g_zoom == 2 ? 10 : 14);
    for (int y = 0; y < h; ++y)
        for (int x = -y / 2; x <= y / 2; ++x) put(rgba, 119 + x, 80 - h / 2 + y, arrow);
    const double r = g_zoom == 0 ? 2.0 : (g_zoom == 2 ? 4.0 : 7.0);
    for (const Blip& b : g_blip)
        if (b.shown) disc(rgba, b.x + 7.5, b.y + 7.5, r, dim({255, 230, 60}), dim({120, 90, 10}));
}

// ---- the port's own screens while the GBA waits for or receives the program (a small 5x7 font)

struct Glyph {
    char c;
    u8 rows[7];
};
constexpr Glyph kFont[] = {
    {'A', {14, 17, 17, 31, 17, 17, 17}}, {'B', {30, 17, 17, 30, 17, 17, 30}}, {'C', {14, 17, 16, 16, 16, 17, 14}},
    {'D', {30, 17, 17, 17, 17, 17, 30}}, {'E', {31, 16, 16, 30, 16, 16, 31}}, {'F', {31, 16, 16, 30, 16, 16, 16}},
    {'G', {14, 17, 16, 23, 17, 17, 15}}, {'H', {17, 17, 17, 31, 17, 17, 17}}, {'I', {14, 4, 4, 4, 4, 4, 14}},
    {'K', {17, 18, 20, 24, 20, 18, 17}}, {'L', {16, 16, 16, 16, 16, 16, 31}}, {'M', {17, 27, 21, 21, 17, 17, 17}},
    {'N', {17, 25, 21, 19, 17, 17, 17}}, {'O', {14, 17, 17, 17, 17, 17, 14}}, {'P', {30, 17, 17, 30, 16, 16, 16}},
    {'R', {30, 17, 17, 30, 20, 18, 17}}, {'S', {15, 16, 16, 14, 1, 1, 30}},   {'T', {31, 4, 4, 4, 4, 4, 4}},
    {'U', {17, 17, 17, 17, 17, 17, 14}}, {'V', {17, 17, 17, 17, 17, 10, 4}},  {'W', {17, 17, 17, 21, 21, 21, 10}},
    {'Y', {17, 17, 10, 4, 4, 4, 4}},     {'0', {14, 17, 19, 21, 25, 17, 14}}, {'1', {4, 12, 4, 4, 4, 4, 14}},
    {'2', {14, 17, 1, 2, 4, 8, 31}},     {'3', {31, 2, 4, 2, 1, 17, 14}},     {'4', {2, 6, 10, 18, 31, 2, 2}},
    {'5', {31, 16, 30, 1, 1, 17, 14}},   {'6', {6, 8, 16, 30, 17, 17, 14}},   {'7', {31, 1, 2, 4, 8, 8, 8}},
    {'8', {14, 17, 17, 14, 17, 17, 14}}, {'9', {14, 17, 17, 15, 1, 2, 12}},   {'%', {24, 25, 2, 4, 8, 19, 3}},
    {'.', {0, 0, 0, 0, 0, 12, 12}},      {':', {0, 12, 12, 0, 12, 12, 0}},    {'-', {0, 0, 0, 31, 0, 0, 0}},
};

void text(u8* rgba, int x, int y, const char* s, Rgb c) {
    for (; *s; ++s, x += 6) {
        for (const Glyph& g : kFont) {
            if (g.c != *s) continue;
            for (int r = 0; r < 7; ++r)
                for (int b = 0; b < 5; ++b)
                    if (g.rows[r] & (16 >> b)) put(rgba, x + b, y + r, c);
            break;
        }
    }
}

void text_centered(u8* rgba, int y, const char* s, Rgb c) {
    text(rgba, (kWidth - static_cast<int>(std::strlen(s)) * 6 + 1) / 2, y, s, c);
}

void draw_link_screen(u8* rgba, bool booting) {
    fill(rgba, {8, 16, 20});
    const Rgb ring{40, 110, 90}, light{106, 255, 189}, grey{150, 170, 170};
    // a radar dish that sweeps while the GBA waits
    const double cx = 119.5, cy = 58.5;
    for (int k = 1; k <= 3; ++k) circle(rgba, cx, cy, 10.0 * k, ring);
    const double a = frame_count() * 0.08;
    for (int i = 0; i < 30; ++i)
        put(rgba, static_cast<int>(std::floor(cx + i * std::cos(a))), static_cast<int>(std::floor(cy + i * std::sin(a))), light);
    if (booting) {
        text_centered(rgba, 104, "RECEIVING THE RADAR", light);
        const int pct = boot_percent();
        for (int x = 40; x < 200; ++x) {
            put(rgba, x, 118, grey);
            put(rgba, x, 127, grey);
        }
        for (int y = 118; y < 128; ++y) {
            put(rgba, 40, y, grey);
            put(rgba, 199, y, grey);
        }
        for (int y = 120; y < 126; ++y)
            for (int x = 42; x < 42 + 156 * pct / 100; ++x) put(rgba, x, y, light);
        char line[16];
        std::snprintf(line, sizeof(line), "%d %%", pct);
        text_centered(rgba, 136, line, grey);
    } else {
        text_centered(rgba, 104, "WAITING FOR THE GAME", light);
        text_centered(rgba, 122, "FIELD MENU:", grey);
        text_centered(rgba, 132, "TREASURE RADAR", grey);
    }
}

}  // namespace

void render(u8* rgba) {
    const State s = state();
    if (s == State::kWaiting || s == State::kBooting || s == State::kUnplugged || !g_running) {
        draw_link_screen(rgba, s == State::kBooting);
        return;
    }
    if (!g_known) {
        draw_procedural(rgba);
        return;
    }
    const int level = std::clamp(g_zoom / 2, 0, 2);  // the tiles the VBlank handler loaded
    std::array<Rgb, 16> bg0, bg1, obj0, obj1;
    palette(kFramePalette, bg0);
    palette(kRadarPalette, bg1);
    palette(kPlayerPalette, obj0);
    palette(kBlipPalette, obj1);
    fill(rgba, bg0[0]);  // the backdrop
    draw_layer(rgba, kRadarMap, kRadarTiles[level], bg1, true);
    // sprites over BG1 (same priority), blips (OAM 0..3) over the arrow (OAM 4)
    draw_sprite(rgba, kPlayerTiles[level], 32, 104, 64, obj0);
    for (int i = 3; i >= 0; --i)
        if (g_blip[i].shown) draw_sprite(rgba, kBlipTiles[level], 16, g_blip[i].x, g_blip[i].y, obj1);
    const u32 frameTiles = g_frameShown == 0 ? kFrameTiles0 : kFrameTiles1 + 0x2000u * static_cast<u32>(g_frameShown - 1);
    draw_layer(rgba, kFrameMap, frameTiles, bg0, false);
}

}  // namespace gba
