// Accessibility options (accessibility.h).
#include "platform/accessibility.h"

#include "common/log.h"
#include "platform/host.h"

#include <algorithm>

namespace accessibility {
namespace {

using M3 = float[9];

void mul(const float* a, const float* b, float* out) {
    float r[9];
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j) r[3 * i + j] = a[3 * i] * b[j] + a[3 * i + 1] * b[3 + j] + a[3 * i + 2] * b[6 + j];
    std::copy(r, r + 9, out);
}

// Daltonize (the method of Fidaner, Lin and Ozguven, 2005): the dichromat's view of the picture is
// simulated, the difference to the full picture (what they miss) is shifted into the channels they
// see (the red error into green and blue). One matrix: I + E * (I - S). The simulation S is the one
// of Machado, Oliveira and Fernandes, "A Physiologically-based Model for Simulation of Color Vision
// Deficiency" (2009), at full severity: unlike the LMS projection of the 2005 paper it keeps
// tritanopia's correction moderate (greys stay grey, no colour runs far out of range).
const M3 kDichromat[3] = {
    {0.152286f, 1.052583f, -0.204868f, 0.114503f, 0.786281f, 0.099216f, -0.003882f, -0.048116f, 1.051998f},
    {0.367322f, 0.860646f, -0.227968f, 0.280085f, 0.672501f, 0.047413f, -0.011820f, 0.042940f, 0.968881f},
    {1.255528f, -0.076749f, -0.178779f, -0.078411f, 0.930809f, 0.147602f, 0.004733f, 0.691367f, 0.303900f},
};
const M3 kShift = {0.0f, 0.0f, 0.0f, 0.7f, 1.0f, 0.0f, 0.7f, 0.0f, 1.0f};

}  // namespace

void color_matrix(int filter, int strength, float out[9]) {
    static const M3 identity = {1, 0, 0, 0, 1, 0, 0, 0, 1};
    std::copy(identity, identity + 9, out);
    if (filter <= kFilterOff || filter >= kFilterCount || strength <= 0) return;
    float err[9], m[9];
    for (int i = 0; i < 9; ++i) err[i] = identity[i] - kDichromat[filter - 1][i];  // what the viewer misses
    mul(kShift, err, m);
    const float s = std::min(strength, 100) / 100.0f;
    for (int i = 0; i < 9; ++i) out[i] = identity[i] + s * m[i];
}

namespace {

// How strongly a colour brightens the picture under a blend mode (0..255): alpha blend (18, 19) with
// a light colour (brightest channel 0x40 or more) its alpha, additive (20, 21) its brightest channel;
// 0 for the rest (opaque, darkening: fades to black, the battle's dimming, blend 22/23).
u32 strength(u32 color, s32 blend) {
    const u32 top = std::max({color >> 24, (color >> 16) & 0xFF, (color >> 8) & 0xFF});
    switch (blend) {
    case 18:
    case 19: return top >= 0x40 ? color & 0xFF : 0;
    case 20:
    case 21: return top;
    default: return 0;
    }
}

// The colour at `want` of its strength `have` (want < have).
u32 weaken(u32 color, s32 blend, u32 want, u32 have) {
    if (blend == 18 || blend == 19) {
        if (strength(color, blend) == 0) return color;  // (a dark colour of a gradient keeps its alpha)
        return (color & 0xFFFFFF00u) | ((color & 0xFF) * want / have);
    }
    const auto scale = [&](u32 v) { return v * want / have; };
    return scale(color >> 24) << 24 | scale((color >> 16) & 0xFF) << 16 | scale((color >> 8) & 0xFF) << 8 |
           (color & 0xFF);
}

// The brightening of the frame before: the strength the bright full-screen overlays of a frame were
// drawn with may rise by `step` a frame; a frame without one starts over at 0. Fades (fade_proc) and
// the other overlays (flashes, panels, gradients) have one each.
struct Ramp {
    u32 step = 0;
    u32 frame = 0xFFFFFFFFu;
    u32 before = 0;  // the frame before's strength (0 if it drew none)
    u32 now = 0;     // this frame's

    u32 allowed() {
        const u32 f = host_frame_count();
        if (f != frame) {
            before = f == frame + 1 ? now : 0;
            now = 0;
            frame = f;
        }
        return std::min<u32>(255, before + step);
    }
};
Ramp g_flash{kFlashStep}, g_fade{kFadeStep};

void log_limited(const char* what, u32 color, s32 blend, u32 have, u32 want) {
    if (!host_config().automated) return;
    static u32 lastFrame = 0xFFFFFFFFu, lastColor = 0, lastWant = 0;
    if (host_frame_count() != lastFrame + 1 || color != lastColor || want != lastWant)
        log_info("accessibility: full-screen %s %08X (blend %d) drawn at %u of its %u at frame %u", what, color, blend,
                 want, have, host_frame_count());
    lastFrame = host_frame_count();
    lastColor = color;
    lastWant = want;
}

}  // namespace

u32 limit_flash(f32 x0, f32 y0, f32 x1, f32 y1, u32 color, s32 blend, bool fade) {
    if (x0 > 0.0f || y0 > 0.0f || x1 < 640.0f || y1 < 448.0f) return color;  // not the whole screen
    const u32 have = strength(color, blend);
    if (have == 0) return color;
    Ramp& ramp = fade ? g_fade : g_flash;
    const u32 want = std::min(have, ramp.allowed());
    ramp.now = std::max(ramp.now, want);
    if (want == have) return color;
    log_limited(fade ? "fade" : "flash", color, blend, have, want);
    return weaken(color, blend, want, have);
}

void limit_flash_colors(u32* colors, int count, s32 blend) {
    u32 have = 0;
    for (int i = 0; i < count; ++i) have = std::max(have, strength(colors[i], blend));
    if (have == 0) return;
    const u32 want = std::min(have, g_flash.allowed());
    g_flash.now = std::max(g_flash.now, want);
    if (want == have) return;
    log_limited("gradient", colors[0], blend, have, want);
    for (int i = 0; i < count; ++i) colors[i] = weaken(colors[i], blend, want, have);
}

}  // namespace accessibility
