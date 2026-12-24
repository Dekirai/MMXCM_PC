// Host-side entry points of the GX backend (not part of the SDK API).
#pragma once

#include "common/types.h"

#include <vector>

// Native widescreen (Hor+): the logical width of the EFB, the display copy and the frame copy with
// the option on; off they are 640 wide. A picture shape of aspect a (width / height as shown) is
// 2 * round(240 * a) wide at the game's 448 lines (640x448 fills a 4:3 display): 16:9 854, 21:9
// (64:27, 2560x1080) 1138, 32:9 1706. The game's 640 columns are centred in it.
constexpr int kGxWideWidth = 854;
constexpr int kGxUltraWidth = 1138;
constexpr int kGxSuperUltraWidth = 1706;
constexpr int kGxMaxWideWidth = kGxSuperUltraWidth;
// The logical width for a picture shape (width / height), clamped to 4:3 (640) .. 32:9.
int gx_width_for_aspect(double aspect);

// Creates GL resources. `scale` is the internal resolution factor, `width` the logical EFB width
// (640, or native widescreen's wider one).
void gx_init(int scale, int width = 640);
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
    // Colour vision filter (accessibility.h): the rows of a 3x3 matrix applied to the picture's
    // RGB before brightness and gamma; off (the identity) unless colorFilter.
    bool colorFilter = false;
    float colorMatrix[9] = {1, 0, 0, 0, 1, 0, 0, 0, 1};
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
// The game's 640x448 of the last display copy (its centre with native widescreen) as a small
// picture of w x h (top-down rows, RGBA8, averaged down: the save slots' previews). False when there
// is no display copy yet.
bool gx_capture_xfb(int w, int h, std::vector<u8>& rgba);
// Once a frame (and per picture of a pause): texture pack images read in the background are uploaded,
// a part of them at a time, in about ms milliseconds at most (gx_texstream.h).
void gx_stream_textures(double ms);
// The programs the game is known to need are made ahead of time on a thread of their own, for the
// settings as they are (gx_shaderwarm.h): called at the start (its first call on creates the thread and
// its OpenGL context) and once a frame (nothing happens while the settings stay).
void gx_warm_shaders(bool on, bool interpolation);
struct GxShaderStatus {
    int ready = 0, total = 0;  // the known programs for these settings (0: the warm-up is off)
};
GxShaderStatus gx_shader_status();
// Exit, while the GL context exists: the thread ends and what is new goes to shader_cache.bin
// (gx_shadercache.h).
void gx_finish_shaders();
// Draws a top-down RGBA8 image into the EFB rectangle (x, y, w, h) in
// 640x448 EFB coordinates (movie frames; centred with native widescreen).
void gx_draw_rgba(const u8* rgba, int width, int height, int x, int y, int w, int h);

// Limits of the GL implementation for the settings menu.
struct GxCaps {
    int maxScale = 1;       // internal resolution factor the texture, renderbuffer and viewport sizes allow
    int maxScaleWide = 1;   // the same for native 16:9's wider targets (gx_max_scale: any width)
    int maxAnisotropy = 0;  // 0: anisotropic filtering not supported
    int maxMsaa = 1;        // MSAA samples (2, 4 or 8) the EFB's colour and depth formats allow; 1: none
};
GxCaps gx_caps();
// The largest internal resolution factor the texture, renderbuffer and viewport sizes allow for
// render targets `width` logical pixels wide.
int gx_max_scale(int width);
// GPU memory of the render targets at an internal resolution factor and MSAA sample count, in bytes
// (at the current width, or at a logical width: 640, or native widescreen's).
u64 gx_target_bytes(int scale, int msaa = 1);
u64 gx_target_bytes_w(int scale, int msaa, int width);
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
// The same at a logical width: 640 (native widescreen off) or a wider one (the render targets
// change width; the old picture stays in the centre, the frame copy is laid out again the same
// way). False (and everything kept) when the new targets cannot be created.
bool gx_set_targets_w(int scale, int samples, int width);
// Native widescreen is on (gx.h gx_ws_on).
bool gx_widescreen();
// The logical width of the EFB in use (640 without native widescreen).
int gx_efb_width();
// Forced anisotropic filtering of the game's textures (1 = off, the original sampling).
void gx_set_anisotropy(int level);
// HD font (gx_hdfont.h): the game's font pages rebuilt at the internal resolution: 0 off (the original
// pixels), 1 on, 2 also where a texture pack has a font page; the pages are rebuilt on their next use.
void gx_set_hd_font(int mode);
// Binds the EFB again after a draw outside the GX path (the overlay).
void gx_rebind();

// Frame interpolation (frame_interpolation, gx_interp.cpp): with recording on, every game frame's
// draws and EFB copies are kept with their GX state; gx_interp_render draws an in-between picture
// of the last two frames (alpha 0: the frame before the last, 1: the last) into its own display
// copy, with the matrices (and mesh and 2D vertices) of the draws found in both frames blended. The
// game, its display copy and screenshots stay as they are. Recording off drops what was recorded.
void gx_interp_enable(bool on);
// Recording off, and the in-between picture's display copy dropped as well (the option switched off;
// gx_interp_enable(false) keeps it for the next time fast-forward ends).
void gx_interp_release();
bool gx_interp_enabled();
// A game frame was completed (its display copy made) since the last call.
bool gx_interp_new_frame();
// Whether the last two frames can be blended (not: fewer than two, a movie frame, a camera cut or
// another scene, too many vertices, between two frames only).
bool gx_interp_blendable();
// Draws the in-between picture at alpha (0..1). False when the last two frames cannot be blended
// (gx_interp_blendable, or the render targets changed): show the display copy then.
bool gx_interp_render(float alpha);
// gx_present shows the in-between picture (on) or the display copy (off).
void gx_present_interp(bool on);
// The in-between picture's pixels (bottom-up RGBA8, the display copy's size).
void gx_interp_read(std::vector<u8>& rgba, int& w, int& h);
// Counts of the last completed frame (logged by the test switches): its draws and EFB copies, the
// draws made by draw commands, found in the frame before, of a perspective view in the full viewport
// (and of those found), models among them (positions from arrays, and of those found), found but
// moved too far (jumps), with blended mesh (skinned) or 2D (moved2d) vertices, that moved at all, 2D
// that started to move (held2d: not blended, counted as not found), found with a texture matrix
// that is not blended (texHeld: an atlas step); the GX states and vertices kept. cut: a camera cut or
// another scene, movie: a movie frame, overflow: too many vertices (none of them is blended), still:
// the same picture as the frame before.
struct GxInterpStats {
    unsigned draws = 0, copies = 0, inCommands = 0, matched = 0, persp = 0, perspMatched = 0, meshes = 0,
             meshMatched = 0, jumps = 0, skinned = 0, moved2d = 0, moving = 0, held2d = 0, texHeld = 0,
             states = 0, vertices = 0;
    float camTurn = 0.0f, camMove = 0.0f;  // the camera's turn (degrees) and move (units) since the frame before
    // the models found in both frames whose centre is on the screen (screenModels of them): how far
    // they moved on it (median; screen widths of 2) and how their size changed (median factor)
    unsigned screenModels = 0;
    float screenMove = 0.0f, screenScale = 1.0f;
    bool cut = false, movie = false, overflow = false, still = false;
};
GxInterpStats gx_interp_stats();

// Photo mode (photo_mode.h, gx_interp.cpp): the last frame the record above kept is drawn again
// from a free camera while the game waits. eye: a 3x4 matrix (rows) from the game's eye space into
// the photo camera's, applied to the scene's perspective draws (their position and normal matrices
// and the lights); zoom multiplies their focal length; hud: 2D and HUD drawn as recorded (else
// hidden; the shadow pass and the screen effects that sample the frame copy are always drawn).
struct GxPhotoView {
    f32 eye[12] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0};
    f32 zoom = 1.0f;
    bool hud = false;
};
// What the record holds between two frames: ready, the last frame and the one before it complete
// (the EFB it started from); drawable, the last frame can be drawn again (not a movie frame, not too
// many vertices); the world's vertical axis in its eye space, pointing up on the screen (from the
// camera vsync handed over), and the
// vertical field of view of its 3D view (degrees; 0: none).
struct GxPhotoInfo {
    bool ready = false;
    bool drawable = false;
    f32 up[3] = {0.0f, 1.0f, 0.0f};
    f32 fovY = 0.0f;
};
GxPhotoInfo gx_photo_info();
// Draws the last frame from the photo camera into the in-between picture's display copy
// (gx_present_interp shows it, gx_interp_read reads it). False when it cannot be drawn.
bool gx_photo_render(const GxPhotoView& view);
// Logs every draw and copy of the last frame with its priority and photo mode's part (test switch).
void gx_photo_dump();

// An offscreen framebuffer of the given size for window captures, and its pixels (bottom-up RGBA8).
unsigned gx_offscreen_target(int w, int h);
void gx_read_target(unsigned target, int w, int h, std::vector<u8>& rgba);
