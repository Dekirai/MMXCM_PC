// Accessibility options (settings.ini color_filter, color_filter_strength, menu_scale,
// reduce_flashing; the Graphics tab's Accessibility section). The defaults are the original
// presentation: no filter, the menu at the display's scale, the game's flashes as they are.
//
// - Colour vision filters correct the window picture for protanopia, deuteranopia or tritanopia
//   (daltonize: the colours a dichromat cannot tell apart are shifted into ones they can; one 3x3
//   matrix in the present pass, gx_render.cpp present_pass). Window only, like brightness and gamma:
//   screenshots stay the game's picture.
// - The menu scale enlarges the settings menu and the other on-screen boxes (overlay.cpp) with their
//   font, on top of the display's own scale.
// - Reduced flashing dims the game's full-screen flashes (mdlware_draw.cpp draw_panel: the white and
//   coloured panels the game lays over the whole screen for flashes, fades to white and the like) to
//   at most kFlashLimit of their strength; fades to black and the battle's dimming stay.
#pragma once

#include "common/types.h"

namespace accessibility {

enum ColorFilter { kFilterOff = 0, kProtanopia = 1, kDeuteranopia = 2, kTritanopia = 3, kFilterCount };

// The strongest a full-screen flash may be with reduced flashing: its alpha (or, for additive
// panels, its colour) at most this much of full (51 of 255, a fifth). The opening's lightning,
// an additive grey of up to 0x96, then brightens a dark scene by a fifth instead of more than half.
constexpr u32 kFlashLimit = 51;

// The present pass's colour matrix (row-major, applied to the RGB of the picture) for a filter at a
// strength in percent (0..100); the identity for kFilterOff.
void color_matrix(int filter, int strength, float out[9]);

// mdlware_draw.cpp draw_panel with reduce_flashing on: the colour (RGBA, R in the top byte) a panel
// from (x0, y0) to (x1, y1) of the 640x448 screen is drawn with under set_render_state(blend).
// Full-screen panels that brighten the picture (alpha blend with a light colour, additive) are
// limited; every other panel keeps its colour.
u32 limit_flash(f32 x0, f32 y0, f32 x1, f32 y1, u32 color, s32 blend);

}  // namespace accessibility
