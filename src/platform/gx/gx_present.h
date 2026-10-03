// Host-side entry points of the GX backend (not part of the SDK API).
#pragma once

#include "common/types.h"

#include <vector>

// Creates GL resources. `scale` is the internal resolution factor.
void gx_init(int scale);
// Applies the console's vertical deflicker filter to the display copy.
void gx_set_display_filter(bool on);
// Draws the last display copy into the window's default framebuffer.
void gx_present(int windowW, int windowH, bool stretch);
// Reads the last display copy (bottom-up rows, RGBA8).
void gx_screenshot_xfb(std::vector<u8>& rgba, int& w, int& h);
// Draws a top-down RGBA8 image into the EFB rectangle (x, y, w, h) in
// 640x448 EFB coordinates (movie frames).
void gx_draw_rgba(const u8* rgba, int width, int height, int x, int y, int w, int h);
