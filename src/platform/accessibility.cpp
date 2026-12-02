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

u32 limit_flash(f32 x0, f32 y0, f32 x1, f32 y1, u32 color, s32 blend) {
    if (x0 > 0.0f || y0 > 0.0f || x1 < 640.0f || y1 < 448.0f) return color;  // not the whole screen
    const u32 r = color >> 24, g = (color >> 16) & 0xFF, b = (color >> 8) & 0xFF, a = color & 0xFF;
    const u32 top = std::max({r, g, b});
    u32 out = color;
    switch (blend) {
    case 18:  // alpha blend: a light colour laid over the picture
    case 19:
        if (top >= 0x40 && a > kFlashLimit) out = (color & 0xFFFFFF00u) | kFlashLimit;
        break;
    case 20:  // additive: the colour added to the picture
    case 21:
        if (top > kFlashLimit) {
            const auto scale = [&](u32 v) { return v * kFlashLimit / top; };
            out = scale(r) << 24 | scale(g) << 16 | scale(b) << 8 | a;
        }
        break;
    default: break;  // opaque, darkening (fades to black, dimming) and the rest stay
    }
    if (out != color && host_config().automated) {
        static u32 lastFrame = 0xFFFFFFFFu, lastColor = 0;
        if (host_frame_count() != lastFrame + 1 || color != lastColor)
            log_info("accessibility: full-screen flash %08X (blend %d) drawn as %08X at frame %u", color, blend, out,
                     host_frame_count());
        lastFrame = host_frame_count();
        lastColor = color;
    }
    return out;
}

}  // namespace accessibility
