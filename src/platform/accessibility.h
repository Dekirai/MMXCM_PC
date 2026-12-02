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
// - Reduced flashing slows down how fast the game's full-screen overlays brighten the picture
//   (mdlware_draw.cpp draw_panel: the white and coloured panels the game lays over the whole screen
//   for flashes, fades to white and the like; demo.cpp do_cel: the cut scenes' colour gradients):
//   their strength may rise by kFlashStep a frame, a fade's by kFadeStep. Sudden flashes stay dim,
//   fades and screens that stay reach their full strength; fades to black and the battle's dimming
//   stay.
#pragma once

#include "common/types.h"

namespace accessibility {

enum ColorFilter { kFilterOff = 0, kProtanopia = 1, kDeuteranopia = 2, kTritanopia = 3, kFilterCount };

// With reduced flashing, how much more a full-screen overlay may brighten the picture than in the
// frame before (its alpha for alpha blend, its brightest channel for additive; out of 255); a frame
// without one starts over at 0. At 6 a frame a jump to full white (flash_proc's +64 a frame, the
// opening's lightning: additive grey 0x96 at once) rises slowly instead and the short flashes end
// before they get bright (the lightning reaches 54, a fifth), while the game's fades to white (4 a
// frame) and white screens that stay (the game over choice) reach their full strength.
constexpr u32 kFlashStep = 6;
// The same for the fades of fade_proc (fades to white): the game's fades (8 or 16 a frame: in 32 or
// 16 frames) keep their pace, so a scene changes behind full white as in the game, while a jump to
// white (set_fade_out_fast: full white at once) becomes a fade of 16 frames.
constexpr u32 kFadeStep = 16;

// The present pass's colour matrix (row-major, applied to the RGB of the picture) for a filter at a
// strength in percent (0..100); the identity for kFilterOff.
void color_matrix(int filter, int strength, float out[9]);

// mdlware_draw.cpp draw_panel with reduce_flashing on: the colour (RGBA, R in the top byte) a panel
// from (x0, y0) to (x1, y1) of the 640x448 screen is drawn with under set_render_state(blend).
// Full-screen panels that brighten the picture (alpha blend with a light colour, additive) are
// limited to the strength the frame before allows (`fade`: a panel of fade_proc); every other panel
// keeps its colour.
u32 limit_flash(f32 x0, f32 y0, f32 x1, f32 y1, u32 color, s32 blend, bool fade);

// demo.cpp do_cel with reduce_flashing on: the vertex colours of a full-screen gradient (one
// overlay, its strength its strongest colour's), scaled together as limit_flash limits a panel.
void limit_flash_colors(u32* colors, int count, s32 blend);

}  // namespace accessibility
