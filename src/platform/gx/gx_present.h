// Host-side entry points of the GX backend (not part of the SDK API).
#pragma once

#include "common/types.h"

#include <vector>

// Native widescreen (Hor+): the logical width of the EFB, the display copy and the frame copy with
// the option on (16:9 at the game's 448 lines: 2 * round(240 * 16 / 9)); off they are 640 wide.
constexpr int kGxWideWidth = 854;

// Creates GL resources. `scale` is the internal resolution factor, `wide` native widescreen.
void gx_init(int scale, bool wide = false);
// Applies the console's vertical deflicker filter to the display copy.
void gx_set_display_filter(bool on);

// How the display copy is shown in the window (the settings menu's picture options). The defaults
// are the original presentation: one bilinear blit into the largest 4:3 rectangle (16:9 with
// native widescreen).
struct PresentOptions {
    bool stretch = false;  // fill the window
    bool integer = false;  // 4:3 (16:9) at a whole multiple (or divisor) of the internal height (stretch off)
    int filter = 0;        // 0 bilinear, 1 nearest, 2 area (mipmapped, for downscaling)
    int brightness = 100;  // percent
    int gamma = 100;       // percent of 1.0
};
// Draws the last display copy into the window's default framebuffer (or into `target`, a
// framebuffer of the window's size made by gx_offscreen_target).
void gx_present(int windowW, int windowH, const PresentOptions& options, unsigned target = 0);
// Where the last gx_present put the picture: x, y from the window's top left, in window pixels.
void gx_present_rect(int& x, int& y, int& w, int& h);
// Draws a top-down RGBA8 image (width x height) over the window output at (x, y, w, h) (window
// pixels from the top left, the window's size windowW x windowH) with `opacity` (0..1) and nearest
// or bilinear sampling, into `target` (0 = the window). The GBA radar's corner picture.
void gx_draw_image(const u8* rgba, int width, int height, int x, int y, int w, int h, int windowW, int windowH,
                   float opacity, bool nearest, unsigned target = 0);
// Reads the last display copy (bottom-up rows, RGBA8).
void gx_screenshot_xfb(std::vector<u8>& rgba, int& w, int& h);
// Draws a top-down RGBA8 image into the EFB rectangle (x, y, w, h) in
// 640x448 EFB coordinates (movie frames; centred with native widescreen).
void gx_draw_rgba(const u8* rgba, int width, int height, int x, int y, int w, int h);

// Limits of the GL implementation for the settings menu.
struct GxCaps {
    int maxScale = 1;       // internal resolution factor the texture, renderbuffer and viewport sizes allow
    int maxScaleWide = 1;   // the same for native widescreen's wider targets
    int maxAnisotropy = 0;  // 0: anisotropic filtering not supported
    int maxMsaa = 1;        // MSAA samples (2, 4 or 8) the EFB's colour and depth formats allow; 1: none
};
GxCaps gx_caps();
// GPU memory of the render targets at an internal resolution factor and MSAA sample count, in bytes
// (at the current width, or 4:3 / native widescreen).
u64 gx_target_bytes(int scale, int msaa = 1);
u64 gx_target_bytes(int scale, int msaa, bool wide);
// Largest render target memory the settings menu offers (a 32-bit process). The start clamps the
// MSAA level of settings.ini / --msaa to it as well.
constexpr u64 kGxTargetBudget = 512ull << 20;

int gx_scale();
// Changes the internal resolution between frames: the EFB, its depth buffer, the display copy and
// every EFB copy texture are reallocated and the old contents resampled into them. False (and the
// old scale kept) when the new targets cannot be created.
bool gx_set_scale(int scale);
// Multisample anti-aliasing of the EFB: 1 (off), 2, 4 or 8 samples per pixel.
int gx_msaa();
// Changes the MSAA level between frames: the multisampled EFB is created (or removed) with the
// EFB's contents. False (and the old level kept) when the targets cannot be created.
bool gx_set_msaa(int samples);
// Both at once (one reallocation): the settings menu's Apply.
bool gx_set_targets(int scale, int samples);
// The same with native widescreen on or off (the render targets change width; the old picture
// stays in the centre, the frame copy is laid out again the same way). False (and everything kept)
// when the new targets cannot be created.
bool gx_set_targets(int scale, int samples, bool wide);
// Native widescreen is on (gx.h gx_ws_on).
bool gx_widescreen();
// Forced anisotropic filtering of the game's textures (1 = off, the original sampling).
void gx_set_anisotropy(int level);
// Binds the EFB again after a draw outside the GX path (the overlay).
void gx_rebind();

// An offscreen framebuffer of the given size for window captures, and its pixels (bottom-up RGBA8).
unsigned gx_offscreen_target(int w, int h);
void gx_read_target(unsigned target, int w, int h, std::vector<u8>& rgba);
