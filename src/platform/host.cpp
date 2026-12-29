// SDL3 host: window, OpenGL context, frame pacing, events and hotkeys, first-start setup
// (disc image extraction), entry point.
#include "platform/host.h"

#include "common/dol.h"
#include "common/log.h"
#include "game/be_check.h"
#include "platform/accessibility.h"
#include "platform/achievements.h"
#include "platform/level_limit.h"
#include "platform/lexicon.h"
#include "platform/new_game_plus.h"
#include "platform/ngplus_enemies.h"
#include "platform/randomizer.h"
#include "platform/audio.h"
#include "platform/bossrush.h"
#include "platform/challenge.h"
#include "platform/cheats.h"
#include "platform/difficulty.h"
#include "platform/disc_image.h"
#include "platform/discord_presence.h"
#include "platform/dispatch.h"
#include "platform/game_state.h"
#include "platform/gba.h"
#include "platform/gl.h"
#include "platform/gx/gx_glyphs.h"
#include "platform/gx/gx_present.h"
#include "platform/input.h"
#include "platform/music_pack.h"
#include "platform/music_shuffle.h"
#include "platform/crash.h"
#include "platform/overlay.h"
#include "platform/party_options.h"
#include "platform/pad_feedback.h"
#include "platform/perf.h"
#include "platform/picture_times.h"
#include "platform/photo_mode.h"
#include "platform/picture_log.h"
#include "platform/png.h"
#include "platform/quicksave.h"
#include "platform/refresh_pacing.h"
#include "platform/sdk/dolphin.h"
#include "platform/settings.h"
#include "platform/sound_pack.h"
#include "platform/story_bosses.h"
#include "platform/test_display.h"
#include "platform/texture_pack.h"

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <fstream>
#include <functional>
#include <initializer_list>
#include <iterator>
#include <mutex>
#include <string>
#include <utility>
#include <thread>
#include <vector>

// Reconstructed game entry point (src/game/main.cpp).
int game_main();

namespace {

HostConfig g_config;
SDL_Window* g_window = nullptr;
SDL_GLContext g_context = nullptr;
bool g_quit = false;
u32 g_frames = 0;
u64 g_nextFrame = 0;
bool g_ffActive = false;   // the fast-forward hotkey is held or switched on (separate from --turbo)
bool g_ffHeld = false;     // ... held (ff_mode=hold): it ends with its key and controller button
bool g_inBattle = false;   // battle_speed is not 1 and a battle is on screen (update_battle)
bool g_timedInput = false; // ... and an Action Trigger or a Final Strike reads timed presses: the speed is 1
u32 g_battleFrom = 0;      // ... since this frame
u64 g_battleSince = 0;     // ... and this performance counter (0: not followed yet)
u64 g_frameStart = 0;      // performance counter at the start of this frame (host_frame)
u64 g_frameTime = 0;       // ... minus the one of the frame before (0: no frame before)
u64 g_presentAt = 0;       // battle_speed: when the next frame is to be shown (present_due; 0: now)
double g_owedFields = 0;   // ... or, while pictures wait, the fields of the game's time since the last one shown
u32 g_presented = 0;       // frames shown (present_due), for the battle speed logs
PictureTimes g_pictures;   // what the pictures and the game's frames cost (picture_times.h)
int g_swapInterval = 0;    // the SDL_GL_SetSwapInterval value in use
u64 g_swapStart = 0, g_swapEnd = 0, g_swapShown = 0;  // the last picture's swap, and when it is on the display
// Frame interpolation (frame_interpolation, gx_present.h gx_interp_*): between two game frames the
// window shows in-between pictures of the last two at the present clock's rate; the picture shown
// at time t blends them at (t - the newest frame's release) / its frame time, so it reaches the
// newest frame when the game is let go for the next one (one game frame of added latency at most).
bool g_interpOn = false;      // in-between pictures are shown (interp_update)
double g_interpHz = 0.0;      // ... at most this many a second
u64 g_interpRelease = 0;      // performance counter when the game is scheduled to be let go for its next frame
u64 g_interpFrom = 0;         // ... for the newest frame: its in-between pictures start there (0: none)
u64 g_interpSpan = 0;         // ... and the game's frame time they span (counter ticks)
u64 g_nextPresent = 0;        // when the next picture is due (0: now, kNoPresent: at the next game frame)
// frame_interpolation_timed_inputs=off: off while an Action Trigger or a Final Strike reads timed presses
// (game_state::input_phase), the newest frame shown at once as without frame interpolation. After
// such a phase the frame of latency comes back over kEaseFrames game frames instead of the picture
// standing still for one: the newest frame's blend position a starts at g_interpEase + (1 -
// g_interpEase) * a, from 1 (the frame at once) down to 0 (as usual) by 1 / kEaseFrames a frame.
bool g_interpTimedOff = false;  // off for now for such a phase
double g_interpEase = 0.0;
constexpr int kEaseFrames = 8;
constexpr u64 kNoPresent = ~0ull;
double g_pictureTicks = 0.0;  // the time an in-between picture takes to draw and show, smoothed (counter ticks)
double g_displayHz = 60.0;    // the display's refresh rate (interp_rate)
// The game's frames with frame interpolation: when the game was actually let go (counter), and the
// time the last 32 frames took from there to host_frame (counter ticks; frame_work).
u64 g_letGo = 0;
u64 g_work[32] = {};
u32 g_workCount = 0;

// The time a game frame takes (from when it is let go to host_frame): the third longest of the last
// 32 (a load now and then does not count).
u64 frame_work() {
    const u32 n = std::min<u32>(g_workCount, 32);
    if (n < 8) return ~0ull >> 2;  // (not known yet)
    u64 w[32];
    std::copy(g_work, g_work + n, w);
    std::nth_element(w, w + 2, w + n, std::greater<u64>());
    return w[2];
}
// When the controller was read last, and for the newest frame and the one before (--interp-log).
u64 g_inputRead = 0, g_inputFrame = 0, g_inputBefore = 0;
RefreshPacing g_refreshPacing;  // with VSync: a picture for each refresh of the display (refresh_pictures)
int g_waitRun = 0;              // the last pictures in a row whose swap took 1 ms and more, as one that waits does
// automated runs: the pictures shown, summed up every 2 seconds in the log (interp_note)
struct InterpWindow {
    u64 since = 0, last = 0;
    u32 frames = 0, shown = 0, blended = 0;
    std::vector<float> gaps;  // ms between two pictures shown
    double gameMs = 0.0;      // the game's frames: from its release to the frame's end
    double pictureMs = 0.0;   // the in-between pictures: drawing and showing one
};
InterpWindow g_interpWindow;
u32 g_requests = 0;        // HostRequest bits for the next frame boundary
int g_requestedScale = 0;
int g_requestedMsaa = 1;
int g_testMenuFrame = -1;  // --open-settings: paused menu frames so far (-1: not running)
int g_testDialogFrame = -1;  // --test-quickload-dialog: paused frames of the confirmation so far
int g_testPopupFrame = -1;   // --test-load-popup: paused frames of the settings menu so far
int g_testExtrasFrame = -1;  // --test-extras: paused frames of the settings menu so far
int g_testRandomizerFrame = -1;  // --test-randomizer-ui: paused frames of the settings menu so far
int g_testLexiconFrame = -1; // --test-lexicon: the same
int g_testAccessFrame = -1;  // --test-accessibility: the same
int g_testCheatsFrame = -1;  // --test-cheats: paused frames of the settings menu so far
int g_testMenuPadFrame = -1;  // --test-menu-pad: the same
int g_testTextureFrame = -1;  // --test-texture-menu: paused frames of the settings menu so far
bool g_pauseKey = false;   // paused with the pause key
bool g_focused = true;     // the window has the keyboard focus (as far as focus events said)
bool g_backHeld = false;   // Back is held as the GBA radar's layer button (the menu opens on release)
bool g_backUsed = false;   // ... and another button was pressed meanwhile
bool g_cursorHidden = false;
u64 g_mouseMoved = 0;      // SDL_GetTicks of the last mouse motion (hide_cursor)
SDL_Rect g_windowRect{kNoWindowPos, kNoWindowPos, 0, 0};  // last normal window position and size
std::filesystem::path g_logDir;  // the working directory at start (mmxcm.log)

std::string utf8(const std::filesystem::path& p) {
    const std::u8string s = p.u8string();
    return std::string(s.begin(), s.end());
}

std::filesystem::path path_from_utf8(const std::string& s) { return std::filesystem::path(std::u8string(s.begin(), s.end())); }

// (SDL returns UTF-8; a plain char path would be read in the ANSI code page and garble folder
// names such as "Jörg")
std::filesystem::path exe_dir() {
    const char* base = SDL_GetBasePath();
    return base ? path_from_utf8(base) : std::filesystem::current_path();
}

// Writes bottom-up RGBA8 rows as a PNG.
bool write_png_flipped(const std::string& path, const std::vector<u8>& rgba, int w, int h) {
    std::vector<u8> flipped(rgba.size());
    for (int y = 0; y < h; ++y)
        std::memcpy(&flipped[static_cast<size_t>(y) * w * 4], &rgba[static_cast<size_t>(h - 1 - y) * w * 4],
                    static_cast<size_t>(w) * 4);
    if (!png_write_rgba(path, flipped.data(), w, h)) return false;
    log_info("screenshot written to %s", path.c_str());
    return true;
}

bool save_screenshot(const std::string& path) {
    std::vector<u8> rgba;
    int w = 0, h = 0;
    gx_screenshot_xfb(rgba, w, h);
    return write_png_flipped(path, rgba, w, h);
}

PresentOptions present_options() {
    PresentOptions o;
    o.stretch = g_config.stretch;
    o.integer = g_config.integerScale;
    o.filter = g_config.screenFilter;
    o.brightness = g_config.brightness;
    o.gamma = g_config.gamma;
    if (g_config.colorFilter != accessibility::kFilterOff) {
        o.colorFilter = true;
        accessibility::color_matrix(g_config.colorFilter, g_config.colorFilterStrength, o.colorMatrix);
    }
    return o;
}

// --window-shot / --open-settings: the window picture (picture options and overlay included)
// rendered once more into an offscreen target; a hidden window has no reliable back buffer.
bool save_window_shot(const std::string& path) {
    int w = 0, h = 0;
    SDL_GetWindowSizeInPixels(g_window, &w, &h);
    if (w <= 0 || h <= 0) return false;
    const unsigned target = gx_offscreen_target(w, h);
    gx_present(w, h, present_options(), target);
    gba::draw_overlay(w, h, target);
    overlay::frame();
    overlay::render(target);
    std::vector<u8> rgba;
    gx_read_target(target, w, h, rgba);
    return write_png_flipped(path, rgba, w, h);
}

// remember_window: the last normal window size and position and the fullscreen state for the next
// start (interactive runs; settings::save never writes in automated ones).
void remember_window() {
    if (!g_window || !g_config.rememberWindow || g_config.automated) return;
    const Uint64 flags = SDL_GetWindowFlags(g_window);
    if (!(flags & (SDL_WINDOW_FULLSCREEN | SDL_WINDOW_MAXIMIZED | SDL_WINDOW_MINIMIZED))) {
        SDL_Rect r{};
        if (SDL_GetWindowPosition(g_window, &r.x, &r.y) && SDL_GetWindowSize(g_window, &r.w, &r.h) && r.w > 0 && r.h > 0)
            g_windowRect = r;
    }
    if (g_windowRect.w > 0 && g_windowRect.h > 0) {
        g_config.windowWidth = g_windowRect.w;
        g_config.windowHeight = g_windowRect.h;
        g_config.windowX = g_windowRect.x;
        g_config.windowY = g_windowRect.y;
        for (const char* key : {"width", "height", "window_x", "window_y"}) settings::changed(key);
    }
    settings::changed("fullscreen");  // as F11 left it in this session
}

void shutdown() {
    perf::finish();  // (--perf-log, --perf-sample: written while the GL context exists)
    // (a start that fails before the renderer exists has nothing to save)
    if (!g_config.screenshotPath.empty() && g_context) save_screenshot(g_config.screenshotPath);
    if (!g_config.windowShot.empty() && g_context) save_window_shot(g_config.windowShot);
    gba::shutdown();  // (the radar window's place for settings.ini, the GBA test shots)
    remember_window();
    if (settings::dirty()) {
        std::string error;
        if (!settings::save(error)) log_warn("%s", error.c_str());
    }
    discord_presence::shutdown();  // (its thread must end before std::exit)
    achievements::shutdown();
    lexicon::shutdown();
    texture_pack::shutdown();  // (its threads end; the counts in the log)
    if (g_context) gx_finish_shaders();
    overlay::shutdown();
    audio::shutdown();
    pad_feedback::shutdown();  // (triggers relaxed, the light bar as SDL had it)
    if (g_context) SDL_GL_DestroyContext(g_context);
    if (g_window) SDL_DestroyWindow(g_window);
    SDL_Quit();
}

// An exclusive fullscreen mode of the window's display: fullscreen_resolution (WxH, with the
// nearest refresh rate) or the desktop mode.
bool find_exclusive_mode(SDL_DisplayMode& out) {
    const SDL_DisplayID display = SDL_GetDisplayForWindow(g_window);
    const SDL_DisplayMode* desktop = SDL_GetDesktopDisplayMode(display);
    int count = 0;
    SDL_DisplayMode** modes = SDL_GetFullscreenDisplayModes(display, &count);
    auto pick = [&](int w, int h, float hz) -> const SDL_DisplayMode* {
        const SDL_DisplayMode* best = nullptr;
        for (int i = 0; i < count; ++i)
            if (modes[i]->w == w && modes[i]->h == h &&
                (!best || std::fabs(modes[i]->refresh_rate - hz) < std::fabs(best->refresh_rate - hz)))
                best = modes[i];
        return best;
    };
    const SDL_DisplayMode* best = nullptr;
    if (!g_config.fullscreenRes.empty()) {
        int w = 0, h = 0;
        float hz = desktop ? desktop->refresh_rate : 60.0f;
        if (std::sscanf(g_config.fullscreenRes.c_str(), "%dx%d@%f", &w, &h, &hz) >= 2) best = pick(w, h, hz);
        if (!best) log_warn("display mode %s not found, using the desktop mode", g_config.fullscreenRes.c_str());
    }
    if (!best && desktop) best = pick(desktop->w, desktop->h, desktop->refresh_rate);
    if (best) out = *best;
    SDL_free(modes);
    return best != nullptr;
}

// Windowed, borderless (desktop) or exclusive fullscreen as g_config says.
void apply_display_mode() {
    if (!g_config.fullscreen) {
        SDL_SetWindowFullscreen(g_window, false);
        return;
    }
    SDL_DisplayMode mode{};
    if (g_config.fullscreenMode == 1 && find_exclusive_mode(mode)) {
        if (!SDL_SetWindowFullscreenMode(g_window, &mode)) log_warn("cannot set the display mode: %s", SDL_GetError());
        else log_info("exclusive fullscreen %dx%d@%.2f", mode.w, mode.h, mode.refresh_rate);
    } else {
        SDL_SetWindowFullscreenMode(g_window, nullptr);  // borderless at the desktop resolution
    }
    if (!SDL_SetWindowFullscreen(g_window, true)) {
        log_warn("cannot switch to fullscreen: %s", SDL_GetError());
        overlay::notify("Could not switch the display mode");
    }
}

// The swap interval follows the vsync setting; none while fast-forwarding and in automated runs.
// The timer pacing stays the game's clock either way.
void update_swap_interval() {
    const int vsync = g_testDisplay.vsync() ? 1 : g_config.automated ? g_config.testVsync : g_config.vsync;
    const int want = g_config.turbo || g_ffActive ? 0 : vsync == 2 ? -1 : vsync;
    if (want == g_swapInterval) return;
    g_swapInterval = want;
    g_pictures.longest = 0;  // (measured anew)
    if (g_testDisplay.on() && g_testDisplay.mode) return;
    if (!SDL_GL_SetSwapInterval(want) && want == -1) {
        log_info("adaptive VSync is not available: VSync on");
        SDL_GL_SetSwapInterval(1);
    }
}

// A time of the performance counter in milliseconds (picture_times.h).
double to_ms(u64 ticks) { return static_cast<double>(ticks) * 1000.0 / static_cast<double>(SDL_GetPerformanceFrequency()); }

// The display's refresh rate (60 when it is not known).
double display_hz() {
    if (g_testDisplay.on()) return g_testDisplay.hz;
    const SDL_DisplayMode* mode = SDL_GetCurrentDisplayMode(SDL_GetDisplayForWindow(g_window));
    return mode && mode->refresh_rate > 0.0f ? mode->refresh_rate : 60.0;
}

// Waits for the graphics card to be done with the swap. Some drivers return from it at once and wait in the
// drawing after it, others take pictures in advance and wait when they have two or three, each of which is a
// refresh of latency: so the end of the wait is known, and the next picture is the only one on its way
// (refresh_pacing.h).
void finish_swap() {
    if (g_testDisplay.on()) g_testDisplay.finish();
    if (!gl.FenceSync || !gl.ClientWaitSync || !gl.DeleteSync) return;
    const GLsync fence = gl.FenceSync(GL_SYNC_GPU_COMMANDS_COMPLETE, 0);
    gl.ClientWaitSync(fence, GL_SYNC_FLUSH_COMMANDS_BIT, 50000000);  // (50 ms at most)
    gl.DeleteSync(fence);
}

// The window output: the display copy (or an in-between picture: gx_present_interp) with the
// picture options, then the overlay; the GBA radar's own window too unless gbaWindow is false (the
// in-between pictures of frame interpolation: it shows the GBA's frames).
void present_window(bool gbaWindow = true) {
    if (g_testDisplay.on()) g_testDisplay.before_drawing();
    const u64 drawn = SDL_GetPerformanceCounter();
    int w = 0, h = 0;
    SDL_GetWindowSizeInPixels(g_window, &w, &h);
    {
        perf::Scope zone(perf::kPresent);
        gx_present(w, h, present_options());
    }
    {
        perf::Scope zone(perf::kOverlay);
        // the GBA radar's corner picture, under the settings menu (photo mode: with the HUD only)
        if (!photo_mode::active() || photo_mode::hud_shown()) gba::draw_overlay(w, h, 0);
        overlay::frame();
        overlay::render(0);
    }
    update_swap_interval();
    {
        perf::Scope zone(perf::kSwap);
        g_swapStart = SDL_GetPerformanceCounter();
        SDL_GL_SwapWindow(g_window);
        g_swapShown = g_testDisplay.on() ? g_testDisplay.swapped(g_swapInterval) : 0;
        if (g_refreshPacing.active()) finish_swap();
        g_swapEnd = SDL_GetPerformanceCounter();
        g_pictures.shown(to_ms(drawn), to_ms(g_swapStart), to_ms(g_swapEnd));
    }
    perf::count(perf::kPictures);
    if (gbaWindow) gba::present_window();
}

// The name of a picture shape for notifications and the log (logical EFB width, gx_present.h).
std::string wide_name(int width) {
    return width <= 640 ? std::string("4:3 picture") : host_wide_shape(width) + " widescreen";
}

// host_msaa_level, and a level below wanted is logged (prefix: where it came from).
int allowed_msaa(const char* prefix, int wanted, int scale, int width) {
    const bool wide = width > 640;
    const int n = host_msaa_level(wanted, scale, width);
    if (n < wanted) {
        char level[8] = "off";
        if (n > 1) std::snprintf(level, sizeof(level), "%dx", n);
        log_warn("%sMSAA %dx is not possible at internal resolution %dx%s on this graphics card (up to %dx, %u MB of "
                 "render targets at most): MSAA %s",
                 prefix, wanted, scale, wide ? (" in " + wide_name(width)).c_str() : "", gx_caps().maxMsaa,
                 static_cast<unsigned>(kGxTargetBudget >> 20), level);
    }
    return n;
}

// msaa= / --msaa at start (allowed_msaa); a level whose targets cannot be created falls back to
// the next lower one. The menu shows the level in use; settings.ini keeps its value unless the
// menu changes it.
void start_msaa() {
    int n = allowed_msaa("", g_config.msaa, gx_scale(), gx_efb_width());
    while (n > 1 && !gx_set_msaa(n)) n /= 2;
}

// widescreen=auto: a width the render targets could not be created at (not asked for again)
int g_autoWideFailed = 0;

// widescreen=auto: the picture follows the window's shape once the window kept its new size for a
// few frames (a window dragged larger does not reallocate the render targets every frame).
void track_auto_wide() {
    static int pending = 0, frames = 0;
    if (g_config.widescreen != kWideAuto || (g_requests & kRequestWidescreen)) {
        frames = 0;
        return;
    }
    const int w = host_wide_width();
    if (w == gx_efb_width() || w == g_autoWideFailed) {
        pending = w;
        frames = 0;
        return;
    }
    if (w != pending) {
        pending = w;
        frames = 0;
    }
    if (++frames >= 10) {
        frames = 0;
        host_request(kRequestWidescreen);
    }
}

// Requests from the settings menu, between frames.
void apply_pending_actions() {
    gx_warm_shaders(g_config.shaderWarmup, g_config.frameInterpolation);
    track_auto_wide();
    const u32 r = g_requests;
    g_requests = 0;
    if (r & kRequestDisplayMode) apply_display_mode();
    if ((r & kRequestWindowSize) && !g_config.fullscreen) {
        if (SDL_GetWindowFlags(g_window) & SDL_WINDOW_MAXIMIZED) SDL_RestoreWindow(g_window);
        SDL_SetWindowSize(g_window, g_config.windowWidth, g_config.windowHeight);
    }
    // the internal resolution, MSAA and native widescreen: one reallocation of the render targets
    if (r & (kRequestScale | kRequestMsaa | kRequestWidescreen)) {
        const bool scale = (r & kRequestScale) != 0;
        const int s = scale ? g_requestedScale : gx_scale();
        // (auto: the width the window's shape asks for, as far as the new internal resolution allows)
        const bool wideRequest = (r & kRequestWidescreen) || (scale && g_config.widescreen == kWideAuto);
        const int wide = wideRequest ? host_wide_width(g_config.widescreen, s) : gx_efb_width();
        const bool wideChange = wide != gx_efb_width();
        // A fixed widescreen shape whose render targets do not fit at this internal resolution (the
        // graphics card's limits or the 512 MB the menu allows; the menu does not offer it, a test
        // switch can still ask) is refused as targets that cannot be created are: the shape and
        // internal resolution in use stay. (auto narrows itself, host_wide_width; at start a too
        // large internal resolution comes down instead.)
        if (wide > 640 && (s > gx_max_scale(wide) || gx_target_bytes_w(s, 1, wide) > kGxTargetBudget)) {
            log_warn("%s at internal resolution %dx needs %u MB of render targets (at most %u MB; this graphics "
                     "card allows up to %dx in that shape): not switched",
                     wide_name(wide).c_str(), s, static_cast<unsigned>(gx_target_bytes_w(s, 1, wide) >> 20),
                     static_cast<unsigned>(kGxTargetBudget >> 20), gx_max_scale(wide));
            if (g_config.widescreen != kWideAuto) g_config.widescreen = wide_mode(gx_efb_width());
            overlay::notify("%s at internal resolution %dx is not possible: lower the internal resolution first",
                            wide_name(wide).c_str(), s);
            return;
        }
        const bool msaaRequest = (r & kRequestMsaa) != 0;
        int n = msaaRequest ? g_requestedMsaa : gx_msaa();
        // Native widescreen switched: the level settings.ini asks for (or the one requested with
        // it) as far as it fits next to the new targets (the wider ones can leave less room). As at
        // start, a level lowered for that is not written, so it comes back with the 4:3 picture.
        if (wideChange) n = allowed_msaa("native widescreen: ", msaaRequest ? n : g_config.msaa, s, wide);
        const bool msaa = n != gx_msaa();
        char what[128] = "", level[8] = "off";
        if (n > 1) std::snprintf(level, sizeof(level), "%dx", n);
        auto add = [&what](const char* text) {
            if (what[0]) std::strncat(what, ", ", sizeof(what) - std::strlen(what) - 1);
            std::strncat(what, text, sizeof(what) - std::strlen(what) - 1);
        };
        char part[48];
        if (wideChange) add(wide_name(wide).c_str());
        if (scale) {
            std::snprintf(part, sizeof(part), "Internal resolution %dx", s);
            add(part);
        }
        if (msaa || msaaRequest) {
            std::snprintf(part, sizeof(part), "MSAA %s", level);
            add(part);
        }
        if (gx_set_targets_w(s, n, wide)) {
            if (scale) {
                g_config.renderScale = s;
                settings::changed("scale");
            }
            if (msaaRequest) {
                g_config.msaa = n;
                settings::changed("msaa");
            }
            std::string error;
            if (what[0] && !settings::save(error)) log_warn("%s", error.c_str());
            if (what[0]) overlay::notify("%s", what);
        } else {
            // (the menu shows what is in use; auto stays auto and asks again for another width)
            if (g_config.widescreen != kWideAuto) g_config.widescreen = wide_mode(gx_efb_width());
            if (wideChange) g_autoWideFailed = wide;
            overlay::notify("%s is not possible on this graphics card", what);
        }
    }
}

// Bottom-up RGBA8 rows scaled horizontally to `dw` (linear, like the window's bilinear filter); the
// height stays.
std::vector<u8> scale_width(const std::vector<u8>& rgba, int w, int h, int dw) {
    std::vector<u8> out(static_cast<size_t>(dw) * h * 4);
    for (int x = 0; x < dw; ++x) {
        const float u = std::clamp((x + 0.5f) * w / dw - 0.5f, 0.0f, static_cast<float>(w - 1));
        const int x0 = static_cast<int>(u), x1 = std::min(x0 + 1, w - 1);
        const float f = u - x0;
        for (int y = 0; y < h; ++y) {
            const u8* a = &rgba[(static_cast<size_t>(y) * w + x0) * 4];
            const u8* b = &rgba[(static_cast<size_t>(y) * w + x1) * 4];
            u8* o = &out[(static_cast<size_t>(y) * dw + x) * 4];
            for (int c = 0; c < 4; ++c) o[c] = static_cast<u8>(std::lround(a[c] + (b[c] - a[c]) * f));
        }
    }
    return out;
}

// The picture of the screenshot key: the display copy, or photo mode's (the in-between display copy
// gx_photo_render drew), bottom-up RGBA8.
void read_picture(bool photo, std::vector<u8>& rgba, int& w, int& h) {
    if (photo) gx_interp_read(rgba, w, h);
    else gx_screenshot_xfb(rgba, w, h);
}

// The screenshot key: the display copy (or photo mode's picture) as MMXCM_PC_<date>_<time>.png
// (photo mode: MMXCM_PC_photo_<date>_<time>.png) in the screenshot folder (the window's picture
// options are not in it). --screenshot and --shot-every keep their own names.
std::string take_screenshot(bool photo = false) {
    const std::filesystem::path dir = host_screenshot_dir();
    std::error_code ec;
    std::filesystem::create_directories(dir, ec);
    const std::time_t now = std::time(nullptr);
    std::tm local{};
    localtime_s(&local, &now);
    char stamp[64];
    std::strftime(stamp, sizeof(stamp), photo ? "MMXCM_PC_photo_%Y-%m-%d_%H-%M-%S" : "MMXCM_PC_%Y-%m-%d_%H-%M-%S",
                  &local);
    std::string name = std::string(stamp) + ".png";
    for (int n = 2; std::filesystem::exists(dir / name, ec) && n < 1000; ++n)
        name = std::string(stamp) + "_" + std::to_string(n) + ".png";
    std::vector<u8> rgba;
    int w = 0, h = 0;
    read_picture(photo, rgba, w, h);
    if (g_config.screenshot43) {
        // the 4:3 shape the window shows (640x448 is not 4:3 in pixels; native widescreen: its
        // shape, 16:9 ... 32:9)
        const int dw = gx_widescreen() ? h * 4 * gx_efb_width() / (3 * 640) : h * 4 / 3;
        rgba = scale_width(rgba, w, h, dw);
        w = dw;
    }
    std::vector<u8> flipped(rgba.size());
    for (int y = 0; y < h; ++y)
        std::memcpy(&flipped[static_cast<size_t>(y) * w * 4], &rgba[static_cast<size_t>(h - 1 - y) * w * 4],
                    static_cast<size_t>(w) * 4);
    if (png_write_rgba(dir / name, flipped.data(), w, h)) {
        log_info("screenshot written to %s", utf8(dir / name).c_str());
        overlay::notify("Screenshot saved: %s", name.c_str());
        return name;
    }
    log_warn("cannot write %s", utf8(dir / name).c_str());
    overlay::notify("Could not save the screenshot in %s", utf8(dir).c_str());
    return {};
}

// The game's window or the GBA radar's window has the keyboard focus.
bool app_focused() { return g_focused || gba::window_focused(); }

// The fast-forward hotkey is held on the keyboard (a key other than `except`) or on a controller.
bool ff_held(u16 except = 0) {
    return app_focused() && (input::hotkey_held(input::kHotkeyFastForward, except) ||
                             input::pad_hotkey_held(input::kHotkeyFastForward));
}

// A hotkey was pressed on the keyboard or a controller (fullscreen and photo mode: key_down, pad_input).
void hotkey_pressed(int hotkey) {
    switch (hotkey) {
    case input::kHotkeyScreenshot: take_screenshot(); break;
    case input::kHotkeyFastForward:
        g_ffHeld = g_config.ffMode == 0;
        g_ffActive = g_ffHeld || !g_ffActive;
        break;
    case input::kHotkeyPause:
        g_pauseKey = !g_pauseKey;
        log_info(g_pauseKey ? "paused" : "continued");
        break;
    case input::kHotkeyQuickSave: quicksave::request_save(); break;  // (between two frames: the game waits)
    case input::kHotkeyQuickLoad: quicksave::request_load(quicksave::kQuick, false); break;
    default: break;
    }
}

// Keys come first to a binding the settings menu waits for (any key but F1), then to the hotkeys
// that also work with the menu open (F1, fullscreen), then to the open menu, then to the others.
void key_down(const SDL_Event& ev) {
    const SDL_Keycode key = ev.key.key;
    const u16 sc = static_cast<u16>(ev.key.scancode);
    const bool altEnter = key == SDLK_RETURN && (ev.key.mod & SDL_KMOD_ALT);
    if (key == SDLK_F1 && overlay::enabled()) {
        if (!ev.key.repeat) overlay::toggle_menu();
        return;
    }
    if (overlay::capture_event(ev)) return;
    if (input::is_hotkey(input::kHotkeyFullscreen, sc) || altEnter) {
        // (not while the menu asks whether to keep a display mode: Keep / Revert act on that one)
        if (!ev.key.repeat && !settings_menu::confirm_open()) {
            g_config.fullscreen = !g_config.fullscreen;  // for this session (not saved)
            apply_display_mode();
            // Return is the GameCube A button: not before it was released
            if (altEnter) host_mask_held_inputs();
        }
        return;
    }
    if (overlay::handle_event(ev)) return;  // the open menu takes every other key
    if (photo_mode::key_down(ev)) return;   // the photo mode key; every key while photo mode is on
    for (const int h : {input::kHotkeyScreenshot, input::kHotkeyFastForward, input::kHotkeyPause, input::kHotkeyQuickSave,
                        input::kHotkeyQuickLoad})
        if (input::is_hotkey(h, sc)) {
            // (the repeats of a held fast-forward key count: it goes on after another window had the focus)
            if (!ev.key.repeat || (h == input::kHotkeyFastForward && g_config.ffMode == 0)) hotkey_pressed(h);
            return;
        }
}

// A controller button went down, or a stick or trigger moved: it belongs to a binding the settings menu waits for
// or to the open menu, else to photo mode's two stick clicks and to the hotkeys bound to it. (host_read_pad reads
// the controller for the game: a button that is only a hotkey is none of its inputs.)
void pad_input(const SDL_Event& ev) {
    const u32 hotkeys = input::pad_hotkeys(ev);  // (always: it follows the sticks and triggers)
    if (overlay::capture_event(ev) || overlay::menu_open()) return;
    if (ev.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN && photo_mode::pad_button(ev)) return;
    for (int h = 0; h < input::kHotkeyCount; ++h) {
        if (!(hotkeys & (1u << h))) continue;
        if (photo_mode::active()) {
            photo_mode::pad_hotkey(h, ev);
        } else if (h == input::kHotkeyPhoto) {
            photo_mode::toggle();
        } else {
            if (h == input::kHotkeyFastForward && g_config.ffMode == 0) input::hold_pad_hotkey(h);
            hotkey_pressed(h);
        }
    }
}

// Back was pressed on a controller a moment ago and now on another one: one controller that SDL sees twice. (The
// second press would close the menu that the first one opened, or follow a binding's note that names Back.)
bool back_echo(SDL_JoystickID id) {
    static SDL_JoystickID last = 0;
    static u64 at = 0;
    const u64 now = SDL_GetTicks();
    if (last && last != id && now - at < input::kEchoMs) return true;
    last = id;
    at = now;
    return false;
}

// The game's window (`focused`) or the GBA radar's window got or lost the keyboard focus:
// pause_on_focus_loss and mute_in_background follow either window, hide_cursor the game's window
// only (over the radar window the cursor stays visible).
void focus_changed(bool focused) {
    g_focused = focused;
    if (focused) g_refreshPacing.forget();
    g_mouseMoved = SDL_GetTicks();
    // (a held fast-forward key can miss its release while another program has the focus; a focus
    // moving between the game's and the radar's window does not end it here, but SDL releases every
    // held key when a window loses the focus, so there it resumes with the key's repeat; a controller's
    // button is still held when the focus comes back, or was let go meanwhile)
    if (g_config.ffMode == 0 && (g_ffActive || input::pad_hotkey_held(input::kHotkeyFastForward))) g_ffActive = ff_held();
}

// The last size and position of the window while it was neither fullscreen, maximized nor
// minimized (remember_window).
void note_window_rect() {
    if (SDL_GetWindowFlags(g_window) & (SDL_WINDOW_FULLSCREEN | SDL_WINDOW_MAXIMIZED | SDL_WINDOW_MINIMIZED)) return;
    SDL_Rect r{};
    if (SDL_GetWindowPosition(g_window, &r.x, &r.y) && SDL_GetWindowSize(g_window, &r.w, &r.h) && r.w > 0 && r.h > 0)
        g_windowRect = r;
}

// battle_speed: the speed in percent this frame runs at (100: the original). It applies while a
// battle is on screen (game_state.h), on top of a fixed fast-forward speed; not while an Action
// Trigger or a Final Strike reads the player's presses (they are timed in frames: they keep the
// original time), and not with --turbo or unlimited fast-forward, which run unpaced anyway.
int battle_percent() {
    if (!g_inBattle || g_timedInput || g_config.turbo || (g_ffActive && g_config.ffSpeed < 2)) return 100;
    return g_config.battleSpeed;
}

// Follows the battle state while battle_speed is not 1 (the game's memory is only read then). Each
// change is logged with the frames and the time of the state before it: the frame rate the pacing
// gave (the evidence for the speed).
void log_battle_state(const char* what, u64 now) {
    if (!g_battleSince) return;
    const double s = static_cast<double>(now - g_battleSince) / static_cast<double>(SDL_GetPerformanceFrequency());
    const u32 frames = g_frames - g_battleFrom;
    log_info("battle speed: %s at frame %u (%u frames %s in %.2f s: %.1f frames per second)", what, g_frames, frames,
             g_inBattle ? "of battle" : "outside battles", s, s > 0 ? frames / s : 0.0);
}

// The video field in performance counter ticks: 59.94 Hz, or 50 Hz while a --console-boot run is
// still in the PAL mode it boots in.
u64 field_ticks() { return SDL_GetPerformanceFrequency() * vi_field_ticks() / OS_TIMER_CLOCK; }

// 120 battle frames in a row at battle_speed (none of the timed presses, of fast-forward or of a
// pause): measured from start() on, for the log (update_battle).
struct BattleStretch {
    u32 from = 0, shown = 0;
    int percent = 100;
    u64 since = 0, longest = 0;                // (performance counter)
    double waited = 0, computed = 0;           // (milliseconds, picture_times.h)
    u64 ticks = 0, textures = 0, shaders = 0;  // (time stamp counter, perf.h)
    u32 textureCount = 0, shaderCount = 0;
    audio::Stats sound;

    void start() {
        from = g_frames;
        shown = g_presented;
        percent = battle_percent();
        since = SDL_GetPerformanceCounter();
        waited = g_pictures.waited;
        computed = g_pictures.computed;
        longest = 0;
        ticks = perf::ticks();
        textures = perf::g_keptTicks[perf::kTexUpload];
        textureCount = perf::g_keptCount[perf::kTexUpload];
        shaders = perf::g_keptTicks[perf::kShaderBuild];
        shaderCount = perf::g_keptCount[perf::kShaderBuild];
        sound = audio::stats();
    }
};
BattleStretch g_stretch;

// A stretch that reached less than 85 % of battle_speed goes to the log with what is known of the
// reasons, at most one line every 10 seconds (the ones between them are counted). Not the first one
// of a battle: it loads.
void log_slow_stretch(double seconds) {
    if (g_stretch.from == g_battleFrom) return;
    static u64 lastLine = 0;
    static u32 unlogged = 0;
    const double freq = static_cast<double>(SDL_GetPerformanceFrequency());
    const double wanted = g_stretch.percent / 100.0;
    const double reached = (g_frames - g_stretch.from) / seconds * static_cast<double>(field_ticks()) / freq;
    if (reached >= 0.85 * wanted) return;
    const u64 now = SDL_GetPerformanceCounter();
    if (lastLine && static_cast<double>(now - lastLine) < 10.0 * freq) {
        ++unlogged;
        return;
    }
    const double msPerTick = seconds * 1000.0 / static_cast<double>(std::max<u64>(perf::ticks() - g_stretch.ticks, 1));
    const SDL_DisplayMode* mode = SDL_GetCurrentDisplayMode(SDL_GetDisplayForWindow(g_window));
    char before[48] = "";
    if (unlogged) std::snprintf(before, sizeof(before), "; %u more since the last such line", unlogged);
    log_info("battle speed: battle frames %u-%u at %.2fx, below the %gx chosen: %.0f ms, of these %.0f ms waiting for the "
             "display or the graphics card and %.0f ms computing the game's frames (with %.0f ms for %u textures, texture "
             "pack images too, and %.0f ms for %u shaders); longest frame %.1f ms, %.0f pictures a second, VSync %s, "
             "display %.2f Hz%s",
             g_stretch.from, g_frames, reached, wanted, seconds * 1000.0, g_pictures.waited - g_stretch.waited,
             g_pictures.computed - g_stretch.computed,
             static_cast<double>(perf::g_keptTicks[perf::kTexUpload] - g_stretch.textures) * msPerTick,
             perf::g_keptCount[perf::kTexUpload] - g_stretch.textureCount,
             static_cast<double>(perf::g_keptTicks[perf::kShaderBuild] - g_stretch.shaders) * msPerTick,
             perf::g_keptCount[perf::kShaderBuild] - g_stretch.shaderCount,
             static_cast<double>(g_stretch.longest) * 1000.0 / freq, (g_presented - g_stretch.shown) / seconds,
             g_swapInterval == 0 ? "off" : g_swapInterval < 0 ? "adaptive" : "on",
             mode ? static_cast<double>(mode->refresh_rate) : 0.0, before);
    lastLine = now;
    unlogged = 0;
}

void update_battle() {
    const game_state::Battle state = g_config.battleSpeed != 100 ? game_state::battle() : game_state::Battle::None;
    const bool battle = state != game_state::Battle::None;
    const bool timed = state == game_state::Battle::TimedInput;
    if (!g_battleSince && g_config.battleSpeed != 100) {
        g_battleSince = SDL_GetPerformanceCounter();
        g_battleFrom = g_frames;
    }
    if (g_inBattle && battle && !g_timedInput && !timed) {
        if (g_ffActive || g_stretch.percent != battle_percent()) g_stretch.start();
        if (g_frames - g_stretch.from > 1) g_stretch.longest = std::max(g_stretch.longest, g_frameTime);
        if (g_frames - g_stretch.from >= 120) {
            const double s = static_cast<double>(SDL_GetPerformanceCounter() - g_stretch.since) /
                             static_cast<double>(SDL_GetPerformanceFrequency());
            // automated runs: each stretch, with the frames shown and the sound output
            // (--null-audio): loading frames at the start of a battle take longer than a frame, so
            // the whole battle's rate is lower
            if (g_config.automated && s > 0) {
                char sound[160] = "";
                if (audio::active()) {
                    const audio::Stats a = audio::stats();
                    const u64 mixed = a.mixed - g_stretch.sound.mixed;
                    // (the output took the game's sound at this speed: frames at the DSP's 32028 Hz)
                    const double took = static_cast<double>(mixed) / s / 32028.0;
                    std::snprintf(sound, sizeof(sound),
                                  "; sound at %.2fx (taken at %.2fx): %.1f %% gaps, %llu frames dropped, %.0f waiting",
                                  a.speed, took,
                                  mixed ? 100.0 * static_cast<double>(a.gaps - g_stretch.sound.gaps) / mixed : 0.0,
                                  static_cast<unsigned long long>(a.dropped - g_stretch.sound.dropped), a.waiting);
                }
                log_info("battle speed: battle frames %u-%u: %.1f frames per second, %.1f shown%s", g_stretch.from,
                         g_frames, (g_frames - g_stretch.from) / s, (g_presented - g_stretch.shown) / s, sound);
            }
            if (s > 0 && !g_config.turbo) log_slow_stretch(s);
            g_stretch.start();
        }
    }
    if (timed != g_timedInput) {
        if (battle && g_inBattle)
            log_info("battle speed: %s at frame %u", timed ? "Action Trigger or Final Strike: speed 1" : "timed presses over",
                     g_frames);
        g_timedInput = timed;
        g_stretch.start();
    }
    if (battle == g_inBattle) return;
    const u64 now = SDL_GetPerformanceCounter();
    log_battle_state(battle ? "battle on screen" : "battle over", now);
    g_inBattle = battle;
    g_battleFrom = g_frames;
    g_battleSince = now;
    if (battle) g_pictures.reset();
    g_stretch.start();
}

// Pictures wait for the display: VSync is on, or it is forced in the driver (one of the last pictures
// waited more than 2 ms).
bool pictures_wait() { return g_swapInterval != 0 || g_pictures.longest > 2.0; }

// Above the original speed, with pictures that wait: how late the game may be before the wait for one
// more picture could take it past the 4 fields the pacing makes up for (host_frame).
u64 late_room() {
    const u64 field = field_ticks();
    const double longest = std::min(g_pictures.longest * static_cast<double>(field) / to_ms(field), 3.0 * static_cast<double>(field));
    return std::max(field / 2, 3 * field - static_cast<u64>(longest));
}

// Whether this frame is computed only, with pictures that wait. due: a field of the game's time has
// passed since the last picture. A game that is later than that shows a frame when another one before
// the picture would not get it further ahead.
bool leave_out(u64 period, bool due) {
    if (!g_nextFrame || g_frameStart <= g_nextFrame + late_room()) return !due;
    g_pictures.set_refresh(1000.0 / display_hz());
    return g_pictures.another_frame_pays(to_ms(g_frameStart), to_ms(period), to_ms(field_ticks()), due);
}

// The game's frame time at its current speed in performance counter ticks: the video field, divided
// by a fixed fast-forward speed and multiplied out by battle_speed. unlimited: fast-forward without a
// speed limit (no pacing).
u64 frame_period(bool& unlimited) {
    u64 period = field_ticks();
    unlimited = g_ffActive && g_config.ffSpeed < 2;
    if (g_ffActive && !unlimited) period /= static_cast<u64>(g_config.ffSpeed);
    if (const int percent = battle_percent(); percent != 100) period = period * 100 / static_cast<u64>(percent);
    return period;
}

// The frames shown. At the original speed every frame. While battle_speed runs the game faster, the
// picture keeps the field rate: the frame nearest to each field (59.94 a second) is shown, the others
// are computed only (no tearing); a PC that does not reach the speed still shows one frame a field.
// Fast-forward shows every frame.
//
// Where pictures wait for the display (pictures_wait) each costs up to a refresh of it, and the clock
// cannot tell which frames to show: after such a wait every frame is a field late, so every frame was
// shown and waited in its turn, and the game fell to 1x for as long as the display's refresh and the
// field kept that phase. There one frame is shown for each field of the game's own time instead,
// whatever the clock says: the frames between two pictures make up for the wait. A game that is late all
// the same (a display slower than the field rate, a slow PC) leaves out more pictures, but only where
// that gains time: two frames that do not fit into one refresh wait for two of them, shown or not
// (PictureTimes::another_frame_pays). Unlimited fast-forward, which has no schedule, computes for as long
// as the last picture waited before it shows the next one: every frame while the swap returns at once.
//
// Some drivers wait in the drawing after the swap, which only a frame that follows no picture tells from
// the game's own work: now and then a picture is left out to know its time (PictureTimes::leaveOut).
bool present_due() {
    if (g_config.turbo || (battle_percent() <= 100 && !g_ffActive)) {
        g_presentAt = 0;
        g_owedFields = 0.0;
        return true;
    }
    const u64 field = field_ticks();
    bool unlimited = false;
    const u64 period = frame_period(unlimited);
    g_owedFields += static_cast<double>(period) / static_cast<double>(field);
    if (g_pictures.leaveOut) return false;
    if (pictures_wait()) {
        g_presentAt = 0;
        if (unlimited) return to_ms(g_frameStart) - g_pictures.shownAt >= g_pictures.wait;
        if (leave_out(period, g_owedFields >= 0.999)) return false;
        g_owedFields = std::max(0.0, g_owedFields - std::max(1.0, std::floor(g_owedFields + 0.001)));
        return true;
    }
    g_owedFields = 0.0;
    if (g_ffActive) {
        g_presentAt = 0;
        return true;
    }
    // (the next frame comes about one frame time later: this one is nearer to the field's time
    // unless it is more than half a frame early)
    if (g_presentAt && g_frameStart + g_frameTime / 2 < g_presentAt) return false;
    g_presentAt = g_presentAt && g_frameStart < g_presentAt + field ? g_presentAt + field : g_frameStart + field;
    return true;
}

// The most pictures a second frame interpolation shows: frame_interpolation_rate, or the display's
// refresh rate (auto); with VSync never more than the display's rate (the swap waits for it).
double interp_rate() {
    const double display = display_hz();
    g_displayHz = display;
    double hz = g_config.interpRate > 0 ? g_config.interpRate : display;
    if (g_swapInterval != 0) hz = std::min(hz, display);
    return hz;
}

// Whether this frame shows in-between pictures: frame_interpolation is on and the picture rate is
// above the game's frame rate (a 60 Hz display, battle_speed above the rate, fast-forward and --turbo
// show the game's frames as before). The game's frames are recorded while the option is on (not while
// fast-forwarding) and for --interp-shots.
void interp_update(u64 period, bool unlimited) {
    const bool option = g_config.frameInterpolation;
    // (the option switched off: everything it holds is dropped, the in-between display copy too;
    // fast-forward drops the record only)
    // (photo mode records while it waits for its frames and while it is on, fast-forward or not)
    const bool photo = photo_mode::recording();
    if (!option && g_config.interpShotSteps <= 0 && !photo) gx_interp_release();
    else gx_interp_enable(photo || g_config.interpShotSteps > 0 || !g_ffActive);
    bool on = false, timed = false;
    double hz = 0.0;
    if (option && !g_ffActive && !unlimited && !g_config.turbo) {
        hz = interp_rate();
        const double gameHz = static_cast<double>(SDL_GetPerformanceFrequency()) / static_cast<double>(period);
        on = hz > gameHz * 1.1;
        // (the timed presses of Action Triggers and Final Strikes: the newest frame at once)
        if (on && !g_config.interpTimedInputs && game_state::input_phase()) {
            on = false;
            timed = true;
        }
    }
    if (on != g_interpOn || (on && std::fabs(hz - g_interpHz) > 0.5)) {
        if (on)
            log_info("frame interpolation: on, up to %.0f pictures a second%s at frame %u", hz,
                     g_interpTimedOff ? " (timed presses over)" : "", g_frames);
        else if (option)
            log_info("frame interpolation: off for now (%s) at frame %u",
                     g_ffActive       ? "fast-forward"
                     : g_config.turbo ? "--turbo"
                     : timed          ? "an Action Trigger or a Final Strike reads timed presses"
                                      : "the game's frames reach the picture rate",
                     g_frames);
        else
            log_info("frame interpolation: off");
        g_nextPresent = 0;
        g_presentAt = 0;
        g_interpWindow = InterpWindow{};  // (the 2-second log starts again)
        // (back after the timed presses: the newest frame is still shown at once, see kEaseFrames;
        // one step more, the first new frame takes it)
        g_interpEase = on && g_interpTimedOff ? 1.0 + 1.0 / kEaseFrames : 0.0;
    }
    g_interpOn = on;
    g_interpHz = on ? hz : 0.0;
    g_interpTimedOff = timed;
}

// Automated runs: the pictures shown in the last 2 seconds (in-between ones, the game's frames and the
// gaps between two pictures) in the log; flush: the rest at the end of the run.
// workMs: the game frame's time (newFrame) or the picture's (shown).
void interp_note(u64 now, bool shown, bool blended, bool newFrame, bool flush = false, double workMs = 0.0) {
    if (!g_config.automated || (!g_interpOn && !flush)) return;
    InterpWindow& w = g_interpWindow;
    const double freq = static_cast<double>(SDL_GetPerformanceFrequency());
    if (!w.since) w.since = now;
    if (newFrame) {
        ++w.frames;
        w.gameMs += workMs;
    }
    if (shown) {
        if (w.last) w.gaps.push_back(static_cast<float>(static_cast<double>(now - w.last) * 1000.0 / freq));
        w.last = now;
        ++w.shown;
        if (blended) {
            ++w.blended;
            w.pictureMs += workMs;
        }
    }
    const double s = static_cast<double>(now - w.since) / freq;
    if ((s < 2.0 && !flush) || s <= 0.0 || !w.shown) return;
    std::vector<float> gaps = w.gaps;
    std::sort(gaps.begin(), gaps.end());
    double sum = 0.0;
    for (float gap : gaps) sum += gap;
    const auto pct = [&](double p) {
        return gaps.empty() ? 0.0 : static_cast<double>(gaps[std::min(gaps.size() - 1, static_cast<size_t>(p * gaps.size()))]);
    };
    log_info("frame interpolation: %.2f s, %u game frames (%.2f a second, %.2f ms each), %u pictures shown (%.2f a "
             "second, %u in-between, %.2f ms each); ms between two pictures: min %.2f, mean %.2f, 99th percentile "
             "%.2f, max %.2f",
             s, w.frames, w.frames / s, w.frames ? w.gameMs / w.frames : 0.0, w.shown, w.shown / s, w.blended,
             w.blended ? w.pictureMs / w.blended : 0.0, pct(0.0), gaps.empty() ? 0.0 : sum / gaps.size(), pct(0.99),
             gaps.empty() ? 0.0 : static_cast<double>(gaps.back()));
    const u64 last = w.last;
    w = InterpWindow{};
    w.since = now;
    w.last = last;
}

// --interp-log: the picture shown last. shows: the game's time in it (counter ticks; 0: a frame that is held).
void note_picture(double alpha, bool blended, double shows) {
    if (!picture_log::active()) return;
    picture_log::Picture p;
    p.swap = g_swapStart;
    p.back = g_swapEnd;
    p.shown = g_swapShown ? g_swapShown : g_swapEnd;
    p.frame = g_frames;
    p.alpha = alpha;
    p.blended = blended;
    p.shows = shows;
    const double before = static_cast<double>(g_inputBefore), newest = static_cast<double>(g_inputFrame);
    p.input = blended ? before + alpha * (newest - before) : newest;
    picture_log::add(p);
}

// One picture of frame interpolation at time now: the in-between picture of the last two game frames
// at its place in the newest frame's frame time, or the display copy once that is reached (or when the
// two frames cannot be blended: gx_interp_render). Before the newest frame's time (the game was let go
// early, host_frame) the frame before it.
void interp_present(u64 now) {
    double alpha = g_interpFrom && g_interpSpan
                       ? static_cast<double>(static_cast<s64>(now - g_interpFrom)) / static_cast<double>(g_interpSpan)
                       : 1.0;
    // (after the timed presses of an Action Trigger or a Final Strike: g_interpEase)
    if (g_interpEase > 0.0) {
        const double ease = std::min(1.0, g_interpEase);
        alpha = std::min(1.0, ease + (1.0 - ease) * alpha);
    }
    const u64 start = SDL_GetPerformanceCounter();
    const perf::Phase phaseBefore = perf::phase(perf::kPicture);
    bool blended = false;
    {
        perf::Scope zone(perf::kReplay);
        blended = alpha < 0.999 && gx_interp_render(static_cast<float>(alpha));
    }
    gx_present_interp(blended);
    present_window(false);
    gx_present_interp(false);
    perf::phase(phaseBefore);
    ++g_presented;
    overlay::note_present();
    const u64 freq = SDL_GetPerformanceFrequency();
    const u64 step = static_cast<u64>(static_cast<double>(freq) / g_interpHz);
    // (behind by more than a picture, after a slow frame or a VSync wait: from now on)
    const u64 due = g_nextPresent == kNoPresent ? 0 : g_nextPresent;
    g_nextPresent = due && now < due + step ? due + step : now + step;
    const u64 shownAt = SDL_GetPerformanceCounter();
    // (the whole picture: drawing it, the overlay and the swap; with VSync without its wait for the display's
    // next refresh, for which host_frame adds a refresh)
    const double swapped =
        g_swapInterval != 0 ? std::min(g_pictures.wait / 1000.0, 1.0 / g_displayHz) * static_cast<double>(freq) : 0.0;
    if (blended) g_pictureTicks += (static_cast<double>(shownAt - start) - swapped - g_pictureTicks) * 0.2;
    interp_note(shownAt, true, blended, false, false, static_cast<double>(shownAt - start) * 1000.0 / static_cast<double>(freq));
    // (shows: the time on the game frames' time line the picture shows, the newest frame's release plus
    // the blend position times its frame time; 0: a frame that is held)
    alpha = std::clamp(alpha, 0.0, 1.0);
    g_waitRun = to_ms(g_swapEnd - g_swapStart) > 1.0 ? g_waitRun + 1 : 0;
    note_picture(alpha, blended,
                 g_interpFrom && g_interpSpan ? static_cast<double>(g_interpFrom) + alpha * static_cast<double>(g_interpSpan) : 0.0);
}

// With pictures that wait for the display: the ones for each of its refreshes until the game is to be let go
// (refresh_pacing.h). False: they do not wait for it, and the game's clock paces them.
bool refresh_pictures() {
    do {
        const u64 drawn = SDL_GetPerformanceCounter();
        interp_present(static_cast<u64>(g_refreshPacing.shows()));
        // (the clock goes on from here when this ends, however quickly the pictures came)
        g_nextPresent = g_swapEnd + static_cast<u64>(static_cast<double>(SDL_GetPerformanceFrequency()) / g_interpHz);
        if (!g_refreshPacing.shown(static_cast<double>(drawn), static_cast<double>(g_swapStart), static_cast<double>(g_swapEnd)))
            return false;
    } while (g_refreshPacing.shows() < static_cast<double>(g_nextFrame));
    return true;
}

// --interp-shots F0:F1:K: the game frame that was just completed gets number n (host_frame counts it
// below, as --shot-every names it): for n in F0..F1 the K - 1 in-between pictures between frame n - 1
// and frame n (shots/ip_<n - 1>_<k>.png; the display copy of frame n where the two cannot be
// blended, as the window would show it) and frame n itself (shots/ip_<n>_0.png), and the frame's
// interpolation counts in the log (K = 1: the counts only).
void interp_shots() {
    const u32 n = g_frames + 1;
    if (n < static_cast<u32>(g_config.interpShotFrom) || n > static_cast<u32>(g_config.interpShotTo)) return;
    const GxInterpStats s = gx_interp_stats();
    std::vector<u8> rgba;
    int w = 0, h = 0, blended = 0;
    const int steps = g_config.interpShotSteps;
    std::error_code ec;
    if (steps > 1) std::filesystem::create_directories("shots", ec);
    for (int k = 1; k < steps; ++k) {
        const bool ok = gx_interp_render(static_cast<float>(k) / static_cast<float>(steps));
        if (ok) gx_interp_read(rgba, w, h);
        else gx_screenshot_xfb(rgba, w, h);
        blended += ok ? 1 : 0;
        char name[64];
        std::snprintf(name, sizeof(name), "shots/ip_%05u_%d.png", n - 1, k);
        write_png_flipped(name, rgba, w, h);
    }
    if (steps > 1) {
        gx_screenshot_xfb(rgba, w, h);
        char name[64];
        std::snprintf(name, sizeof(name), "shots/ip_%05u_0.png", n);
        write_png_flipped(name, rgba, w, h);
    } else {
        blended = gx_interp_blendable() ? 1 : 0;
    }
    log_info("interp frame %u: %s; %u draws (%u by commands), %u found in the frame before (%u of %u perspective, "
             "%u of %u models), %u jumped, %u moving, vertices blended in %u meshes and %u 2D draws, %u 2D held, %u texture "
             "matrices held, %u EFB copies, %u states, %u vertices, camera turned %.2f degrees and moved %.1f, %u models on "
             "the screen moved %.3f and scaled %.3f%s%s%s%s",
             n, blended ? "blended" : "display copy only", s.draws, s.inCommands, s.matched,
             s.perspMatched, s.persp, s.meshMatched, s.meshes, s.jumps, s.moving, s.skinned, s.moved2d, s.held2d, s.texHeld,
             s.copies, s.states, s.vertices, s.camTurn, s.camMove, s.screenModels, s.screenMove, s.screenScale,
             s.cut ? ", camera cut / other scene" : "", s.movie ? ", movie frame" : "",
             s.overflow ? ", too many vertices" : "", s.still ? ", same picture as before" : "");
}

// ff_speed and battle_speed: the speed the frames actually come at (1: the field rate), the mean of about
// the last 0.35 s (PictureTimes::rate; a stall, such as loading, counts as 4 fields at most). The game
// makes its sound in step with its frames, so the output plays it at this speed (audio::set_speed); it
// starts from the field rate and follows the frames. Where pictures wait for the display they come after
// 1, 2 or 3 of its refreshes with as many frames as fit: the pitch must not follow that.
float reached_speed(float wanted) {
    static bool followed = false;
    const bool above = wanted > 1.0f && g_frameTime;
    const double field = to_ms(field_ticks());
    if (above && !followed) g_pictures.restart_rate(field);
    followed = above;
    return above ? static_cast<float>(g_pictures.rate() * field) : 1.0f;
}

// The output volume and speed: volume, mute_in_background, mute_fast_forward, ff_speed,
// battle_speed. At the defaults nothing is called (audio.cpp).
void update_audio() {
    const bool mute = (g_config.muteInBackground && !app_focused()) || (g_config.muteFastForward && g_ffActive);
    const float volume = g_config.volume / 100.0f;
    audio::set_gain(mute ? 0.0f : volume * volume);  // (squared: even steps of loudness)
    // (the game makes the sound that much faster: the output plays it that much faster and higher,
    // as far as the PC reaches the speed)
    float speed = g_ffActive && g_config.ffSpeed >= 2 && !g_config.turbo ? static_cast<float>(g_config.ffSpeed) : 1.0f;
    speed *= battle_percent() / 100.0f;
    audio::set_speed(speed, reached_speed(speed), g_ffActive && speed <= 1.0f);
    audio::set_movie_volume(g_config.movieVolume);
}

// hide_cursor: the cursor hides over the game 2 s after the mouse last moved; the settings menu
// shows it (Dear ImGui sets the cursor while the menu is open).
void update_cursor() {
    const bool hide = g_config.hideCursor && g_focused && !overlay::menu_open() && SDL_GetTicks() - g_mouseMoved > 2000;
    if (hide == g_cursorHidden) return;
    g_cursorHidden = hide;
    if (hide) SDL_HideCursor();
    else SDL_ShowCursor();
}

// (photo mode waiting for its recorded frames lets the game run them, also from the pause key's pause)
bool game_paused() {
    return overlay::paused() || photo_mode::active() || (g_pauseKey && !photo_mode::arming()) ||
           (g_config.pauseOnFocusLoss && !app_focused());
}

// --test-pad: when fast-forward began and ended, with the frames and the time between.
void log_test_fast_forward() {
    static bool last = false;
    static u32 frames = 0;
    static u64 since = 0;
    if (g_config.testPad.empty() || g_ffActive == last) return;
    last = g_ffActive;
    const u64 now = SDL_GetTicks();
    if (last) log_info("test: fast-forward on at frame %u (%s)", g_frames, g_ffHeld ? "held" : "switched");
    else log_info("test: fast-forward off at frame %u: %u frames in %llu ms", g_frames, g_frames - frames, now - since);
    frames = g_frames;
    since = now;
}

void pump_events() {
    SDL_Event ev;
    while (SDL_PollEvent(&ev)) {
        input::note_event(ev);  // the device used last (it drives player 1 and names the prompts)
        if (gba::handle_event(ev)) {  // the GBA radar's window
            if (ev.type == SDL_EVENT_WINDOW_FOCUS_GAINED || ev.type == SDL_EVENT_WINDOW_FOCUS_LOST) focus_changed(g_focused);
            continue;
        }
        switch (ev.type) {
        case SDL_EVENT_QUIT:
        // (with the GBA radar's window open SDL sends no quit when the game's window closes)
        case SDL_EVENT_WINDOW_CLOSE_REQUESTED: host_quit("the window was closed"); break;
        case SDL_EVENT_GAMEPAD_ADDED: {
            SDL_Gamepad* pad = input::pad_added(ev.gdevice.which);
            overlay::handle_event(ev);
            if (pad) {
                const char* name = SDL_GetGamepadName(pad);
                overlay::notify("Controller connected: %s", name ? name : "controller");
            }
            break;
        }
        case SDL_EVENT_GAMEPAD_REMOVED: {
            const std::string name = input::pad_removed(ev.gdevice.which);
            if (!name.empty()) overlay::notify("Controller disconnected: %s", name.c_str());
            overlay::handle_event(ev);
            break;
        }
        case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
            // Back opens and closes the settings menu (the GameCube controller has no such button).
            // As the GBA radar's layer button it opens the menu when released alone: no other
            // button, trigger or stick pushed meanwhile and no input of the layer held.
            if (ev.gbutton.button == SDL_GAMEPAD_BUTTON_BACK) {
                if (back_echo(ev.gbutton.which)) break;
                if (overlay::capture_event(ev)) break;  // (a binding waits: it says why this one is not taken)
                if (!overlay::menu_open() && gba::state() != gba::State::kUnplugged &&
                    input::gba_layer_is_back(ev.gbutton.which)) {
                    g_backHeld = true;
                    g_backUsed = false;
                    input::gba_layer_used();  // (forgets an earlier hold)
                } else {
                    overlay::toggle_menu();
                }
            } else {
                if (g_backHeld) g_backUsed = true;
                pad_input(ev);
            }
            break;
        case SDL_EVENT_GAMEPAD_BUTTON_UP:
            if (ev.gbutton.button == SDL_GAMEPAD_BUTTON_BACK && g_backHeld) {
                g_backHeld = false;
                if (input::gba_layer_used()) g_backUsed = true;
                if (!g_backUsed) overlay::toggle_menu();
            } else if (!overlay::capture_event(ev)) {
                overlay::handle_event(ev);
            }
            break;
        case SDL_EVENT_GAMEPAD_AXIS_MOTION:
            // (the triggers are axes: the GBA layer's L and R by default)
            if (g_backHeld && std::abs(static_cast<int>(ev.gaxis.value)) >= input::kCaptureThreshold) g_backUsed = true;
            pad_input(ev);
            break;
        case SDL_EVENT_WINDOW_DISPLAY_SCALE_CHANGED: overlay::display_scale_changed(); break;
        case SDL_EVENT_KEY_DOWN: key_down(ev); break;
        case SDL_EVENT_KEY_UP: {
            const u16 sc = static_cast<u16>(ev.key.scancode);
            if (g_config.ffMode == 0 && input::is_hotkey(input::kHotkeyFastForward, sc)) g_ffActive = ff_held(sc);
            overlay::handle_event(ev);
            break;
        }
        case SDL_EVENT_WINDOW_FOCUS_GAINED:
        case SDL_EVENT_WINDOW_FOCUS_LOST:
            focus_changed(ev.type == SDL_EVENT_WINDOW_FOCUS_GAINED);
            overlay::handle_event(ev);
            break;
        case SDL_EVENT_WINDOW_MOVED:
        case SDL_EVENT_WINDOW_RESIZED: note_window_rect(); break;
        case SDL_EVENT_MOUSE_MOTION:
            g_mouseMoved = SDL_GetTicks();
            if (!overlay::capture_event(ev) && !photo_mode::mouse_event(ev)) overlay::handle_event(ev);
            break;
        default:
            if (!overlay::capture_event(ev) && !photo_mode::mouse_event(ev)) overlay::handle_event(ev);
            break;
        }
    }
    // GameCube controllers have no Back button: Z + Start held for a second open the menu
    if (input::frame_update()) overlay::toggle_menu();
    // the fast-forward button of a controller was released, the controller unplugged or the button bound to
    // something else (also while the game waits)
    if (g_config.ffMode == 0 && input::pad_hotkey_let_go(input::kHotkeyFastForward)) g_ffActive = ff_held();
    log_test_fast_forward();
    glyphs::frame();  // the text patch follows the button prompts
}

void push_key(SDL_Scancode sc, SDL_Keycode key, bool down) {
    SDL_Event ev{};
    ev.type = down ? SDL_EVENT_KEY_DOWN : SDL_EVENT_KEY_UP;
    ev.key.windowID = SDL_GetWindowID(g_window);
    ev.key.scancode = sc;
    ev.key.key = key;
    ev.key.down = down;
    SDL_PushEvent(&ev);
}

// The --test-pad-input lines and --window-shot-at pictures of paused frames (P1, P2 ...: the frames this run
// has spent paused, so a test can work the settings menu with a controller).
void test_paused_input() {
    static u32 paused = 0;
    if (!g_config.testPausedInput) return;
    const u32 frame = kPausedFrame + ++paused;
    input::test_pad_frame(frame);
    for (const auto& [at, file] : g_config.windowShotsAt)
        if (static_cast<u32>(at) == frame && save_window_shot(file)) log_info("test: %s written", file.c_str());
}

// --open-settings: each page of the settings menu for a few paused frames with a window picture
// (settings_menu_<page>.png). On the way two bindings are captured from synthetic events: Tab for
// Walk (a conflict with the fast-forward key, which the pages then show) and a controller's left
// shoulder as the second input for Z. After the menu closed, the pause key pauses the game with
// the fast-forward key held, the screenshot key saves a 4:3 picture into screenshots/ (the window
// picture settings_menu_paused.png shows the pause, fast-forward and the notification), and the
// pause key continues.
void test_menu_frame() {
    const int frame = g_testMenuFrame++;
    auto shot = [](const char* page) { save_window_shot(std::string("settings_menu_") + page + ".png"); };
    SDL_Event ev{};
    switch (frame) {
    case 0: settings_menu::test_action("graphics"); break;
    case 8: shot("graphics"); break;
    case 10: settings_menu::test_action("capture_walk"); break;
    case 18: shot("capture"); break;
    case 19:
        ev.type = SDL_EVENT_KEY_DOWN;
        ev.key.windowID = SDL_GetWindowID(g_window);
        ev.key.scancode = SDL_SCANCODE_TAB;
        ev.key.key = SDLK_TAB;
        ev.key.down = true;
        SDL_PushEvent(&ev);
        break;
    case 20: settings_menu::test_action("keyboard"); break;
    case 28: shot("keyboard"); break;
    case 30: settings_menu::test_action("capture_pad_z"); break;
    case 38:
        ev.type = SDL_EVENT_GAMEPAD_BUTTON_DOWN;
        ev.gbutton.button = SDL_GAMEPAD_BUTTON_LEFT_SHOULDER;
        ev.gbutton.down = true;
        SDL_PushEvent(&ev);
        break;
    case 40: settings_menu::test_action("gamepad"); break;
    case 48: shot("gamepad"); break;
    case 50: settings_menu::test_action("hotkeys"); break;
    case 58: shot("hotkeys"); break;
    case 60: settings_menu::test_action("audio"); break;
    case 63: shot("audio"); break;
    case 64: settings_menu::test_action("audio_end"); break;
    case 69: shot("audio_end"); break;
    case 70: settings_menu::test_action("gameplay"); break;
    case 78: shot("gameplay"); break;
    case 80: settings_menu::test_action("gameplay_end"); break;
    case 88: shot("gameplay_end"); break;
    case 90: settings_menu::test_action("gameplay_gba"); break;
    case 98: shot("gameplay_gba"); break;
    // the Game tab: the dispatches of the running game, or "No game runs" on the title
    case 100: settings_menu::test_action("game"); break;
    case 108: shot("game"); break;
    case 110: settings_menu::test_action("about"); break;
    case 118: shot("about"); break;
    case 120: settings_menu::test_action("about_end"); break;
    // --discord-test: Rich Presence switched off and on again as its checkbox does
    case 122:
    case 125:
        if (g_config.discordTest) {
            settings::set("discord_presence", frame == 122 ? "0" : "1");
            discord_presence::apply_settings();
        }
        break;
    case 128: shot("about_end"); break;
    case 130:
        // (an automated run never saves these)
        settings::set("screenshot_43", "1");
        settings::set("hotkey_pause", "Pause");
        overlay::close_menu();
        push_key(SDL_SCANCODE_TAB, SDLK_TAB, true);
        push_key(SDL_SCANCODE_PAUSE, SDLK_PAUSE, true);
        log_info("test: pause key and fast-forward key pressed");
        break;
    case 136: push_key(SDL_SCANCODE_F12, SDLK_F12, true); break;
    case 139: shot("paused"); break;
    case 140:
        push_key(SDL_SCANCODE_F12, SDLK_F12, false);
        push_key(SDL_SCANCODE_TAB, SDLK_TAB, false);
        push_key(SDL_SCANCODE_PAUSE, SDLK_PAUSE, false);
        push_key(SDL_SCANCODE_PAUSE, SDLK_PAUSE, true);
        push_key(SDL_SCANCODE_PAUSE, SDLK_PAUSE, false);
        g_testMenuFrame = -1;
        log_info("test: pause key pressed again");
        break;
    default: break;
    }
}

// --test-quickload-dialog F[:KEYS]: after frame F the quick load key is pressed (host_frame); in
// the field its confirmation opens over the paused game: its window picture (quickload_dialog.png),
// then the keys KEYS answer it, one every 4 frames ('+' between them; return, space, escape, left,
// right; default return: "right+return" moves to Cancel and presses Return there). Still open 20
// frames after the last key, it closes as with Esc (a hidden run would wait forever).
void test_dialog_frame() {
    struct Key {
        const char* name;
        SDL_Scancode sc;
        SDL_Keycode key;
    };
    static const Key kKeys[] = {{"return", SDL_SCANCODE_RETURN, SDLK_RETURN},
                                {"space", SDL_SCANCODE_SPACE, SDLK_SPACE},
                                {"escape", SDL_SCANCODE_ESCAPE, SDLK_ESCAPE},
                                {"left", SDL_SCANCODE_LEFT, SDLK_LEFT},
                                {"right", SDL_SCANCODE_RIGHT, SDLK_RIGHT}};
    std::vector<std::string> keys;
    const std::string& list = g_config.testQuickLoadKeys;
    for (size_t pos = 0; pos <= list.size();) {
        const size_t plus = std::min(list.find('+', pos), list.size());
        if (plus > pos) keys.push_back(list.substr(pos, plus - pos));
        pos = plus + 1;
    }
    const int frame = g_testDialogFrame++;
    const int last = 8 + 4 * static_cast<int>(keys.size());
    if (frame == 6) {
        save_window_shot("quickload_dialog.png");
        log_info("test: quickload_dialog.png written");
    } else if (frame >= 8 && frame < last && (frame - 8) % 4 == 0) {
        const std::string& name = keys[static_cast<size_t>((frame - 8) / 4)];
        for (const Key& k : kKeys)
            if (name == k.name) {
                push_key(k.sc, k.key, true);
                push_key(k.sc, k.key, false);
                log_info("test: %s pressed in the confirmation", k.name);
                return;
            }
        log_warn("test: unknown key \"%s\" for --test-quickload-dialog", name.c_str());
    } else if (frame >= last + 20) {
        if (overlay::menu_open()) {
            log_info("test: the confirmation is still open; closed");
            overlay::close_menu();
        }
        g_testDialogFrame = -1;
    }
}

// --test-load-popup F[:N]: after frame F the settings menu opens at Gameplay (host_frame) and the
// quick save slot's Load button, or that of save slot N (1..10), asks for its confirmation (window
// picture load_popup.png); Escape answers it and the menu stays open (load_popup_escape.png); asked
// again, F1 closes the menu. One frame later the menu opens at Gameplay again without the
// confirmation (load_popup_reopened.png), and closes. (On the title screen the button loads at once.)
void test_popup_frame() {
    const int slot = g_config.testLoadPopupSlot > 0 ? quicksave::kSlot1 + g_config.testLoadPopupSlot - 1 : quicksave::kQuick;
    const int frame = g_testPopupFrame++;
    switch (frame) {
    case 2:
    case 18: settings_tabs::test_load_button(slot); break;
    case 8: save_window_shot("load_popup.png"); break;
    case 10:
        push_key(SDL_SCANCODE_ESCAPE, SDLK_ESCAPE, true);
        push_key(SDL_SCANCODE_ESCAPE, SDLK_ESCAPE, false);
        log_info("test: Escape pressed in the Load confirmation");
        break;
    case 16:
        save_window_shot("load_popup_escape.png");
        log_info("test: the settings menu is %s", overlay::menu_open() ? "open" : "closed");
        break;
    case 24:
        push_key(SDL_SCANCODE_F1, SDLK_F1, true);
        push_key(SDL_SCANCODE_F1, SDLK_F1, false);
        log_info("test: F1 pressed with the Load confirmation open");
        break;
    case 108: save_window_shot("load_popup_reopened.png"); break;
    case 110:
        overlay::close_menu();
        g_testPopupFrame = -1;
        break;
    default: break;
    }
}

// --test-extras F: after frame F the settings menu opens at the Extras tab (host_frame): window
// pictures of its top (achievements), the statistics, the boss rush section and its end, the end
// of the achievement list, its story bosses, its Force Metal achievements and the New Game+
// section, then it closes.
void test_extras_frame() {
    const int frame = g_testExtrasFrame++;
    auto shot = [](const char* name) {
        save_window_shot(std::string("extras_") + name + ".png");
        log_info("test: extras_%s.png written", name);
    };
    switch (frame) {
    case 0: settings_menu::test_action("extras"); break;
    case 8: shot("top"); break;
    case 10: settings_menu::test_action("extras_stats"); break;
    case 18: shot("statistics"); break;
    case 20: settings_menu::test_action("extras_rush"); break;
    case 28: shot("bossrush"); break;
    case 30: settings_menu::test_action("extras_end"); break;
    case 38: shot("end"); break;
    case 40: settings_menu::test_action("extras_list"); break;
    case 48: shot("list_end"); break;
    case 50: settings_menu::test_action("extras_bosses"); break;
    case 58: shot("bosses"); break;
    case 60: settings_menu::test_action("extras_fm"); break;
    case 68: shot("force_metals"); break;
    case 70: settings_menu::test_action("extras_ngplus"); break;
    case 78: shot("ngplus"); break;
    case 80: settings_menu::test_action("extras_randomizer"); break;
    case 88: shot("randomizer"); break;
    case 90:
        overlay::close_menu();
        g_testExtrasFrame = -1;
        break;
    default: break;
    }
}

// --test-randomizer-ui F: after frame F the settings menu opens at the Extras tab's randomizer
// section (host_frame): the Standard preset, Chaos, custom options, their flags copied and pasted back
// in a loose spelling, a mistyped code, a run code and the spoiler view of the game in play, each with its window
// picture (randomizer_<step>.png), then it closes.
void test_randomizer_frame() {
    const int frame = g_testRandomizerFrame++;
    static const char* const names[] = {"standard", "chaos", "custom", "pasted", "mistyped", "run_code", "spoiler"};
    if (frame == 0) settings_menu::test_action("extras_randomizer");
    if (frame % 10 == 2 && frame / 10 < 7) {
        randomizer::test_ui(frame / 10);
        // (custom, pasted, mistyped: the page's end with the encounters, the seed and the flags)
        const int step = frame / 10;
        settings_menu::test_action(step >= 2 && step <= 5 ? "extras_end" : "extras_randomizer");
    }
    if (frame % 10 == 9 && frame / 10 < 7) {
        save_window_shot(std::string("randomizer_") + names[frame / 10] + ".png");
        log_info("test: randomizer_%s.png written", names[frame / 10]);
    }
    if (frame == 70) {
        randomizer::test_ui(7);
        overlay::close_menu();
        g_testRandomizerFrame = -1;
    }
}

// --test-lexicon F: after frame F the settings menu opens at the Extras tab's enemy lexicon
// (host_frame): window pictures of the list with the first enemy met selected, its details, the list
// by most met, a search ("Preon") and the bosses only, then it closes.
void test_lexicon_frame() {
    const int frame = g_testLexiconFrame++;
    auto shot = [](const char* name) {
        save_window_shot(std::string("lexicon_") + name + ".png");
        log_info("test: lexicon_%s.png written", name);
    };
    switch (frame) {
    case 0:
        lexicon::test_view(-1, "", 0);
        settings_menu::test_action("extras_lexicon");
        break;
    case 8: shot("list"); break;
    case 10: settings_menu::test_action("extras_lexicon_details"); break;
    case 18: shot("details"); break;
    case 20:
        lexicon::test_view(-1, "", 3);
        settings_menu::test_action("extras_lexicon");
        break;
    case 28: shot("most_met"); break;
    case 30:
        lexicon::test_view(-1, "Preon", 1);
        settings_menu::test_action("extras_lexicon");
        break;
    case 38: shot("search"); break;
    case 40:
        overlay::close_menu();
        g_testLexiconFrame = -1;
        break;
    default: break;
    }
}

// --test-accessibility F: after frame F the settings menu opens at the Graphics tab scrolled to its
// end, the Accessibility section (host_frame): window pictures of the page and of its top (with
// --menu-scale at that size), then it closes.
void test_accessibility_frame() {
    const int frame = g_testAccessFrame++;
    auto shot = [](const char* name) {
        save_window_shot(std::string("accessibility_") + name + ".png");
        log_info("test: accessibility_%s.png written", name);
    };
    switch (frame) {
    case 0: settings_menu::test_action("graphics_end"); break;
    case 8: shot("menu"); break;
    case 10: settings_menu::test_action("graphics"); break;
    case 18: shot("graphics_top"); break;
    case 20:
        overlay::close_menu();
        g_testAccessFrame = -1;
        break;
    default: break;
    }
}

// --test-cheats F: after frame F the settings menu opens at the Cheats tab (host_frame): window
// pictures of its top, middle and end, of a button's confirmation, of the Extras tab's notes
// (achievements, boss rush), then every cheat is switched off (All off) and the page shown again
// before the menu closes.
void test_cheats_frame() {
    const int frame = g_testCheatsFrame++;
    auto shot = [](const char* name) {
        save_window_shot(std::string("cheats_") + name + ".png");
        log_info("test: cheats_%s.png written", name);
    };
    switch (frame) {
    case 0: settings_menu::test_action("cheats"); break;
    case 8: shot("top"); break;
    case 10: settings_menu::test_action("cheats_mid"); break;
    case 18: shot("middle"); break;
    case 20: settings_menu::test_action("cheats_end"); break;
    case 28: shot("end"); break;
    case 29: cheats::test_confirm("level"); break;
    case 36: shot("confirm"); break;
    case 38: cheats::test_confirm(nullptr); break;
    case 40: settings_menu::test_action("extras"); break;
    case 48: shot("extras"); break;
    case 50: settings_menu::test_action("extras_rush"); break;
    case 58: shot("bossrush"); break;
    case 60:
        // "All off" (with --test-save: settings.ini is written at the exit)
        cheats::reset();
        settings_menu::test_action("cheats");
        break;
    case 68: shot("off"); break;
    case 70:
        overlay::close_menu();
        g_testCheatsFrame = -1;
        break;
    default: break;
    }
}

// --test-texture-menu F: after frame F the settings menu opens at the Graphics tab scrolled to its
// texture pack section: its window picture, then the menu closes.
void test_texture_frame() {
    const int frame = g_testTextureFrame++;
    switch (frame) {
    case 0: settings_menu::test_action("graphics_textures"); break;
    case 8:
        save_window_shot("texture_pack_menu.png");
        log_info("test: texture_pack_menu.png written");
        break;
    case 10:
        overlay::close_menu();
        g_testTextureFrame = -1;
        break;
    default: break;
    }
}

// The first key bound to a hotkey, pressed and released (test switches).
void press_hotkey(int hotkey) {
    const u16 sc = g_config.controls.hotkeys[hotkey][0];
    if (!sc) return;
    const SDL_Scancode code = static_cast<SDL_Scancode>(sc);
    push_key(code, SDL_GetKeyFromScancode(code, SDL_KMOD_NONE, false), true);
    push_key(code, SDL_GetKeyFromScancode(code, SDL_KMOD_NONE, false), false);
}

// Texture pack images read in the background go to the graphics card a part at a time, in at most a
// fifth of the game's frame time (3.3 ms at 60 Hz).
void stream_textures() {
    bool unlimited = false;
    const u64 period = frame_period(unlimited);
    gx_stream_textures(static_cast<double>(period) * 1000.0 / static_cast<double>(SDL_GetPerformanceFrequency()) / 5.0);
}

// The game was asked to end and may: the game's own memory card steps are finished first (they take it a few
// frames, during which nothing pauses it); should they never end, the game ends all the same.
bool quit_now() {
    static u32 waiting = 0;
    if (!g_quit) return false;
    if (!game_state::card_busy()) return true;
    if (!waiting) {
        waiting = g_frames;
        log_info("quit: the memory card is in use: finished first");
    }
    return g_frames - waiting > 600;
}

// --test-menu-pad F:N[:FPS]: after frame F the settings menu opens (host_frame) for N paused frames; the
// controller of --test-pad and the pictures of --window-shot-at count on through them (F + 1, F + 2...).
void test_menu_pad_frame() {
    const u32 frame = static_cast<u32>(g_config.testMenuPad + ++g_testMenuPadFrame);
    for (const auto& [at, file] : g_config.windowShotsAt)
        if (static_cast<u32>(at) == frame && save_window_shot(file)) log_info("test: %s written", file.c_str());
    input::test_pad_frame(frame);
    if (g_testMenuPadFrame >= g_config.testMenuPadFrames) overlay::close_menu();
}

// While the settings menu is open, or the game is paused with the pause key or in the background,
// the game waits here, at the frame boundary: nothing of the emulated machine runs (its clock,
// sound interrupts and drive callbacks all run on this thread).
void pause_loop() {
    g_refreshPacing.pause();
    audio::set_paused(true);
    input::pause_rumble(true);
    pad_feedback::pause(true);
    const u64 freq = SDL_GetPerformanceFrequency();
    while (game_paused() && !g_quit) {
        const u64 start = SDL_GetPerformanceCounter();
        crash_note_frame();
        test_paused_input();
        pump_events();
        apply_pending_actions();
        update_cursor();
        stream_textures();  // (photo mode draws with them)
        if (photo_mode::active()) {
            // photo mode: its camera's picture (the in-between display copy) instead of the display copy
            gx_present_interp(photo_mode::update());
            present_window();
            photo_mode::test_picture();  // (--test-photo: the picture just shown)
            gx_present_interp(false);
        } else {
            present_window();
        }
        if (g_testMenuFrame >= 0) test_menu_frame();
        if (g_testDialogFrame >= 0) test_dialog_frame();
        if (g_testPopupFrame >= 0) test_popup_frame();
        if (g_testExtrasFrame >= 0) test_extras_frame();
        if (g_testRandomizerFrame >= 0) test_randomizer_frame();
        if (g_testLexiconFrame >= 0) test_lexicon_frame();
        if (g_testAccessFrame >= 0) test_accessibility_frame();
        if (g_testCheatsFrame >= 0) test_cheats_frame();
        if (g_testTextureFrame >= 0) test_texture_frame();
        if (g_testMenuPadFrame >= 0) test_menu_pad_frame();
        bossrush::test_paused_frame();
        dispatch::test_paused_frame();
        // about 60 Hz while paused (with VSync the swap waits already, a minimized window does
        // not), slower while in the background
        if (g_config.testMenuFps > 0 && g_testMenuPadFrame >= 0) continue;  // (its frame rate is a number)
        const u64 target = overlay::menu_open() || g_pauseKey || photo_mode::active() ? 16 : 50;
        const u64 ms = (SDL_GetPerformanceCounter() - start) * 1000 / freq;
        if (ms < target) SDL_Delay(static_cast<u32>(target - ms));
    }
    // (the settings menu closed by its Exit game: an internal resolution or MSAA level chosen there is carried out and
    // saved as after Close, which leaves it to the next frame; here there may be none)
    if (g_quit) apply_pending_actions();
    // (the fast-forward key may have been released, or "hold" and "toggle" exchanged, meanwhile)
    if (g_ffActive && (g_ffHeld || g_config.ffMode == 0)) g_ffActive = g_ffHeld = g_config.ffMode == 0 && ff_held();
    input::pause_rumble(false);
    pad_feedback::pause(false);
    update_audio();
    audio::set_paused(false);
    g_nextFrame = 0;  // no catch-up burst after the pause
    g_stretch.start();
}

}  // namespace

HostConfig& host_config() { return g_config; }
bool host_quit_requested() { return g_quit; }
void host_quit(const char* from) {
    if (!g_quit) log_info("quit: %s (frame %u)", from, g_frames);
    g_quit = true;
}
u32 host_frame_count() { return g_frames; }

std::filesystem::path host_disc_path(const char* name) {
    while (*name == '/') ++name;
    return g_config.gameRoot / "files" / std::filesystem::u8path(name);
}

std::filesystem::path host_save_dir() {
    auto dir = exe_dir() / "save";
    std::error_code ec;
    std::filesystem::create_directories(dir, ec);
    return dir;
}

std::filesystem::path host_exe_dir() { return exe_dir(); }

void host_request(u32 requests) { g_requests |= requests; }

void host_request_scale(int scale) {
    g_requestedScale = scale;
    g_requests |= kRequestScale;
}

int host_msaa_level(int wanted, int scale, int width) {
    int n = 1;
    while (n * 2 <= std::min(wanted, gx_caps().maxMsaa)) n *= 2;
    while (n > 1 && gx_target_bytes_w(scale, n, width) > kGxTargetBudget) n /= 2;
    return n;
}

int host_wide_width(int mode, int scale) {
    switch (mode) {
    case kWide16x9: return kGxWideWidth;
    case kWide21x9: return kGxUltraWidth;
    case kWide32x9: return kGxSuperUltraWidth;
    case kWideAuto: {
        // the window's shape (fullscreen: the display mode's), 4:3 to 32:9; narrower when the
        // internal resolution does not allow render targets that wide in the memory the menu offers
        int w = 0, h = 0;
        if (g_window) SDL_GetWindowSizeInPixels(g_window, &w, &h);
        if (w <= 0 || h <= 0) {
            w = g_config.windowWidth;
            h = g_config.windowHeight;
        }
        int width = h > 0 ? gx_width_for_aspect(static_cast<double>(w) / h) : 640;
        while (width > 640 && (scale > gx_max_scale(width) || gx_target_bytes_w(scale, 1, width) > kGxTargetBudget))
            width -= 2;
        return width;
    }
    default: return 640;
    }
}

int host_wide_width(int mode) { return host_wide_width(mode, gx_scale()); }

std::string host_wide_shape(int width) {
    if (width <= 640) return "4:3";
    if (width == kGxWideWidth) return "16:9";
    if (width == kGxUltraWidth) return "21:9";
    if (width == kGxSuperUltraWidth) return "32:9";
    char text[24];
    std::snprintf(text, sizeof(text), "%.2f:1", 4.0 * width / (3.0 * 640));
    return text;
}

int host_wide_width() { return host_wide_width(g_config.widescreen); }

int wide_mode(int width) {
    return width == kGxWideWidth         ? kWide16x9
           : width == kGxUltraWidth      ? kWide21x9
           : width == kGxSuperUltraWidth ? kWide32x9
           : width > 640                 ? kWideAuto
                                         : kWideOff;
}

void host_request_msaa(int samples) {
    g_requestedMsaa = samples;
    g_requests |= kRequestMsaa;
}

int host_display_mode() { return g_config.fullscreen ? (g_config.fullscreenMode == 1 ? 2 : 1) : 0; }

SDL_Window* host_window() { return g_window; }

bool host_fast_forward() { return g_ffActive; }

HostPause host_player_pause() {
    if (g_pauseKey) return kPausedByKey;
    if (g_config.pauseOnFocusLoss && !app_focused()) return kPausedInBackground;
    return kNotPaused;
}

std::filesystem::path host_screenshot_dir() {
    if (g_config.screenshotFolder.empty()) return exe_dir() / "screenshots";
    const std::filesystem::path p = path_from_utf8(g_config.screenshotFolder);
    return p.is_absolute() ? p : exe_dir() / p;
}

std::filesystem::path host_log_dir() { return g_logDir.empty() ? std::filesystem::current_path() : g_logDir; }

bool host_window_shot(const std::string& path) { return g_window && g_context && save_window_shot(path); }

std::string host_take_screenshot(bool photo) { return take_screenshot(photo); }

bool host_save_picture(const std::string& path, bool photo) {
    std::error_code ec;
    std::filesystem::create_directories(std::filesystem::path(path).parent_path(), ec);
    std::vector<u8> rgba;
    int w = 0, h = 0;
    read_picture(photo, rgba, w, h);
    return w > 0 && h > 0 && write_png_flipped(path, rgba, w, h);
}

void host_fatal(const char* fmt, ...) {
    char buf[2048];
    va_list args;
    va_start(args, fmt);
    std::vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);
    log_error("%s", buf);
    picture_log::write();
    crash_watch_frames(false);  // the message box waits for the player
    if (!g_config.hidden) SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "MMXCM_PC", buf, g_window);
    shutdown();
    std::exit(1);
}

namespace {

// The wait is over: the game computes its next frame, which its clock had set for g_nextFrame. The controller
// read before the wait is most of a frame old by now, so it is read again, with everything that belongs to it
// (the device in use, the hotkeys, the inputs masked for the menu): what the player pressed during the wait is
// in this frame. The menu, the pause key or a lost focus stop the game here as they do before the wait.
void let_go(u64 period) {
    g_letGo = SDL_GetPerformanceCounter();
    if (g_letGo - g_inputRead > SDL_GetPerformanceFrequency() / 1000 && !g_config.testEarlyInput) {
        perf::phase(perf::kHost);
        pump_events();
        g_inputRead = SDL_GetPerformanceCounter();
        if (game_paused()) {
            pause_loop();
            g_letGo = g_inputRead = g_nextFrame = SDL_GetPerformanceCounter();
            bool unlimited = false;
            period = frame_period(unlimited);  // (the menu may have changed the speed)
        }
        // (a quick save, a screenshot, a new controller: not the time the game's frame takes)
        if (g_inputRead - g_letGo > SDL_GetPerformanceFrequency() / 1000) g_letGo = g_inputRead;
    }
    g_interpRelease = g_nextFrame;
    g_nextFrame += period;
    perf::frame_end(g_frames);
}

}  // namespace

void host_frame() {
    crash_note_frame();
    if (g_config.testHang && g_frames == 60) crash_test_hang(std::exchange(g_config.testHang, 0));
    if (g_testDisplay.on()) {
        g_testDisplay.before_drawing();
        g_testDisplay.compute_frame();
    }
    perf::phase(perf::kHost);
    const u64 frameStart = SDL_GetPerformanceCounter();
    g_frameTime = g_frameStart ? frameStart - g_frameStart : 0;
    g_frameStart = frameStart;
    if (g_letGo) g_pictures.game_frame(to_ms(frameStart - g_letGo), to_ms(field_ticks()));
    {
        // frame interpolation: a game frame completed since the last retrace starts the in-between
        // pictures towards it (from the time the game was let go for it), shown by the present clock
        // here and in the pacing below
        bool unlimited = false;
        const u64 period = frame_period(unlimited);
        const bool newFrame = gx_interp_new_frame();
        interp_update(period, unlimited);
        if (newFrame) {
            g_inputBefore = g_inputFrame;
            g_inputFrame = g_inputRead;
            g_interpFrom = g_interpRelease;
            g_interpSpan = period;
            if (g_interpEase > 0.0) g_interpEase = std::max(0.0, g_interpEase - 1.0 / kEaseFrames);
            if (g_interpOn && g_letGo) {
                g_work[g_workCount++ % 32] = frameStart - g_letGo;
                g_refreshPacing.game_frame(static_cast<double>(frameStart - g_letGo), frameStart > g_nextFrame);
            }
            if (g_config.interpShotSteps > 0) interp_shots();
        }
        // (the frame's time from when the game was actually let go: before the frame's time when it was
        // let go early)
        interp_note(frameStart, false, false, newFrame, false,
                    static_cast<double>(frameStart - g_letGo) * 1000.0 / static_cast<double>(SDL_GetPerformanceFrequency()));
        if (g_refreshPacing.active()) {
            // (the pictures come below, before the game is let go; one that cannot be blended is held)
            if (newFrame && !gx_interp_blendable()) g_interpFrom = 0;
        } else if (g_interpOn && newFrame) {
            // a frame that cannot be blended with the one before (a camera cut, a movie frame...) is
            // shown at once and stays until the next frame, as without frame interpolation
            if (!gx_interp_blendable()) {
                g_interpFrom = 0;
                interp_present(frameStart);
                g_nextPresent = kNoPresent;
            } else if (g_nextPresent == kNoPresent) {
                g_nextPresent = 0;
            }
        } else if (g_interpOn && g_nextPresent == kNoPresent) {
            // a retrace without a new frame (the game loading, waiting for the disc) after a frame
            // that is held: the pictures go on (the display copy, alpha 1: the overlay's messages,
            // the frame rate and the GBA corner keep their time)
            g_nextPresent = 0;
        }
    }
    if (g_interpOn) {
        bool unlimited = false;  // (never with frame interpolation)
        if (!g_refreshPacing.active() && frameStart >= g_nextPresent &&
            (battle_percent() <= 100 || !(g_pictures.leaveOut || (pictures_wait() && leave_out(frame_period(unlimited), true)))))
            interp_present(frameStart);
        gba::present_window();  // (the radar window shows the GBA's frames)
    } else if (present_due()) {
        present_window();
        ++g_presented;
        // (--interp-log: the frames shown at once while frame interpolation is off for now, the
        // newest frame's time as shown)
        if (g_config.frameInterpolation) note_picture(1.0, false, static_cast<double>(g_interpFrom + g_interpSpan));
    }
    if (picture_log::active())
        picture_log::add(picture_log::Frame{g_frames, g_interpRelease, g_letGo, frameStart, g_inputRead});
    overlay::note_frame();
    ++g_frames;
    if (g_config.shotEvery && g_frames >= static_cast<u32>(g_config.shotFrom) &&
        g_frames % static_cast<u32>(g_config.shotEvery) == 0) {
        std::error_code ec;
        std::filesystem::create_directories("shots", ec);
        char name[64];
        std::snprintf(name, sizeof(name), "shots/frame_%05u.png", g_frames);
        save_screenshot(name);
    }
    for (int f : g_config.dumpRamFrames) {
        if (static_cast<u32>(f) != g_frames) continue;
        // the game memory window as it is after this frame, for comparing runs
        std::error_code ec;
        std::filesystem::create_directories("dumps", ec);
        char name[64];
        std::snprintf(name, sizeof(name), "dumps/ram_%05u.bin", g_frames);
        if (FILE* out = std::fopen(name, "wb")) {
            std::fwrite(reinterpret_cast<const void*>(static_cast<std::uintptr_t>(dol::kRamBase)), 1, dol::kRamSize, out);
            std::fclose(out);
        }
    }
    discord_presence::frame();
    input::test_pad_frame(g_frames);  // --test-pad: the virtual controller's presses of this frame
    if (g_config.testQuickLoadDialog >= 0 && g_frames == static_cast<u32>(g_config.testQuickLoadDialog)) {
        log_info("test: quick load key pressed");
        press_hotkey(input::kHotkeyQuickLoad);
        g_testDialogFrame = 0;
    }
    pump_events();
    g_inputRead = SDL_GetPerformanceCounter();
    party_options::frame();  // (between two frames, before the autosave: Spider, a party cut for a battle)
    quicksave::frame();  // (between two frames: test switches, the autosave, a quick load on its way)
    cheats::test_frame();   // (between two frames: --test-cheat-action)
    achievements::frame();  // (reads the game state of the frame that ran)
    pad_feedback::frame(app_focused());  // (the same: light bar, adaptive triggers, trigger rumble)
    lexicon::frame();       // (the same)
    dispatch::frame();      // (the same: the notice when a dispatch's time is over; its test switch)
    bossrush::frame();      // (between two frames: a boss rush's next boss)
    ngplus::frame();        // (between two frames: a New Game+ start on its way)
    sound_pack::frame();    // (its test switch)
    music_shuffle::frame(); // (its test switch)
    randomizer::frame();    // (its test switch)
    story_bosses::frame();  // (between two frames: a boss at another place leaves the battle)
    difficulty::test_frame(g_frames);  // --test-difficulty F:NAME
    challenge::frame();     // (after it: a cheat or easier fights mark a challenge run)
    photo_mode::test_frame(g_frames);  // --test-photo F:FILE
    for (const auto& [at, file] : g_config.windowShotsAt)
        if (static_cast<u32>(at) == g_frames && save_window_shot(file)) log_info("test: %s written", file.c_str());
    // test switches: a live internal resolution, MSAA or widescreen change, the settings menu in a
    // hidden run
    if (g_config.testRescaleFrame >= 0 && g_frames == static_cast<u32>(g_config.testRescaleFrame))
        host_request_scale(g_config.testRescaleScale);
    if (g_config.testMsaaFrame >= 0 && g_frames == static_cast<u32>(g_config.testMsaaFrame)) {
        // a level the menu offers at the internal resolution after this frame (--test-rescale)
        const int scale = (g_requests & kRequestScale) ? g_requestedScale : gx_scale();
        host_request_msaa(
            allowed_msaa("--test-msaa: ", g_config.testMsaaSamples, scale, host_wide_width(g_config.widescreen, scale)));
    }
    if (g_config.testMusicRescanFrame >= 0 && g_frames == static_cast<u32>(g_config.testMusicRescanFrame)) {
        log_info("--test-music-rescan: frame %u", g_frames);
        music_pack::rescan();
    }
    if (g_config.testWidescreenFrame >= 0 && g_frames == static_cast<u32>(g_config.testWidescreenFrame)) {
        // (--test-widescreen F:MODE: that mode; F alone: 16:9 on, or off when it is on)
        g_config.widescreen = g_config.testWidescreenMode >= 0 ? g_config.testWidescreenMode
                              : g_config.widescreen        ? kWideOff
                                                           : kWide16x9;
        host_request(kRequestWidescreen);
    }
    if (g_config.openSettingsFrame >= 0 && g_frames == static_cast<u32>(g_config.openSettingsFrame) &&
        overlay::enabled()) {
        overlay::open_menu();
        g_testMenuFrame = 0;
    }
    if (g_config.testLoadPopup >= 0 && overlay::enabled() &&
        g_frames - static_cast<u32>(g_config.testLoadPopup) <= 1u) {
        overlay::open_menu();
        settings_menu::test_action("gameplay");
        g_testPopupFrame = g_frames == static_cast<u32>(g_config.testLoadPopup) ? 0 : 100;
    }
    if (g_config.testExtras >= 0 && g_frames == static_cast<u32>(g_config.testExtras) && overlay::enabled()) {
        overlay::open_menu();
        g_testExtrasFrame = 0;
    }
    if (g_config.testRandomizerUi >= 0 && g_frames == static_cast<u32>(g_config.testRandomizerUi) &&
        overlay::enabled()) {
        overlay::open_menu();
        g_testRandomizerFrame = 0;
    }
    if (g_config.testAccessibility >= 0 && g_frames == static_cast<u32>(g_config.testAccessibility) &&
        overlay::enabled()) {
        overlay::open_menu();
        g_testAccessFrame = 0;
    }
    if (g_config.testLexicon >= 0 && g_frames == static_cast<u32>(g_config.testLexicon) && overlay::enabled()) {
        overlay::open_menu();
        g_testLexiconFrame = 0;
    }
    if (g_config.testCheats >= 0 && g_frames == static_cast<u32>(g_config.testCheats) && overlay::enabled()) {
        overlay::open_menu();
        g_testCheatsFrame = 0;
    }
    if (g_config.testTextureMenu >= 0 && g_frames == static_cast<u32>(g_config.testTextureMenu) &&
        overlay::enabled()) {
        overlay::open_menu();
        g_testTextureFrame = 0;
    }
    if (g_config.testMenuPad >= 0 && g_frames == static_cast<u32>(g_config.testMenuPad) && overlay::enabled()) {
        overlay::open_menu();
        g_testMenuPadFrame = 0;
    } else if (g_config.testMenuPad >= 0 && g_frames > static_cast<u32>(g_config.testMenuPad) && overlay::menu_open()) {
        // (the script's controller closed the menu and opened it again: the same frames of the script go on in it)
        g_testMenuPadFrame = static_cast<int>(g_frames) - g_config.testMenuPad;
    }
    apply_pending_actions();
    update_battle();
    update_audio();
    update_cursor();
    photo_mode::frame_end();  // (photo mode starts once its recorded frames are there)
    stream_textures();
    if (game_paused()) pause_loop();
    g_testDialogFrame = -1;  // (its confirmation is over, or did not open)
    if (g_testMenuPadFrame >= 0) log_info("test: the settings menu closed after %d frames", g_testMenuPadFrame);
    g_testMenuPadFrame = -1;
    if (quit_now() || (g_config.autoExitFrames && g_frames >= static_cast<u32>(g_config.autoExitFrames))) {
        if (g_config.battleSpeed != 100) log_battle_state("run ends", SDL_GetPerformanceCounter());
        interp_note(SDL_GetPerformanceCounter(), false, false, false, true);
        shutdown();
        picture_log::write();
        std::exit(0);
    }
    // --test-ff F0:F1: the fast-forward key held for frames F0..F1 (frame interpolation tests)
    if (g_config.testFfFrom >= 0) {
        const bool ff = g_frames >= static_cast<u32>(g_config.testFfFrom) && g_frames <= static_cast<u32>(g_config.testFfTo);
        if (ff != g_ffActive) log_info("--test-ff: fast-forward %s at frame %u", ff ? "on" : "off", g_frames);
        g_ffActive = ff;
    }
    // Pacing at the video field rate: 59.94 Hz (EuRGB60), or 50 Hz while a
    // --console-boot run is still in the PAL mode it boots in. Fast-forward runs unpaced, or at
    // ff_speed times the rate; battle_speed multiplies the rate in battles. With frame interpolation
    // the in-between pictures are shown while the game waits (the game's clock stays the same).
    const u64 freq = SDL_GetPerformanceFrequency();
    bool unlimited = false;
    const u64 period = frame_period(unlimited);
    u64 now = SDL_GetPerformanceCounter();
    // (more than 4 fields behind, such as after loading: from now on. Less is made up for, at a higher
    // speed too: a swap that waits for the display takes up to a refresh of it at every speed. Where it
    // waits, the game stays that far behind, so that a PC too slow for the speed goes on choosing its
    // pictures by what they cost (leave_out) instead of switching to and fro. Back at a lower speed nothing is
    // made up for: the timed presses of an Action Trigger must not run faster.)
    static u64 lastPeriod = 0;
    const bool slower = period > lastPeriod && now > g_nextFrame;
    lastPeriod = period;
    if (g_config.turbo || unlimited || g_nextFrame == 0 || slower || now > g_nextFrame + field_ticks() * 4) {
        const bool behind = g_nextFrame && !slower && !g_config.turbo && !unlimited && period < field_ticks() && pictures_wait();
        g_nextFrame = now + period - (behind ? late_room() + field_ticks() / 4 : 0);
        g_refreshPacing.pause();
        g_interpRelease = now;
        g_letGo = now;
        perf::frame_end(g_frames);
        return;
    }
    perf::phase(perf::kWait);
    // (with VSync: a picture for each refresh of the display, and the game is let go between two of them)
    if (g_interpOn && !g_config.interpClock && g_interpHz > g_displayHz - 0.5) {
        if (g_refreshPacing.update(static_cast<double>(now), static_cast<double>(freq) / g_displayHz, g_swapInterval != 0,
                                   g_waitRun >= 8) &&
            refresh_pictures()) {
            let_go(period);
            return;
        }
        now = SDL_GetPerformanceCounter();
    } else {
        g_refreshPacing.pause();
    }
    const bool interp = g_interpOn;
    // (a picture that would still be drawn or shown when the game's next frame is due waits for that
    // frame: it would hold the game back. With VSync the swap may wait for the display's next refresh
    // on top of the time a picture took on average: one refresh period more.)
    const u64 pictureTicks = static_cast<u64>(g_pictureTicks) + freq / 2000 +
                             (g_swapInterval != 0 ? static_cast<u64>(static_cast<double>(freq) / g_displayHz) : 0);
    // (a picture due while the game computes its next frame would come late by up to that frame's
    // time. When a frame (frame_work) and a picture fit into a picture period, the game is let go
    // early instead, right after the picture before: up to a picture period before its time, done
    // before the next picture. Its clock, the next frame's time and the blend's time base stay as
    // scheduled; the next picture, due less than a picture's time before the frame's time, shows the
    // frame before. Without frame interpolation the loop waits for the frame's time as before.)
    const u64 step = interp && g_interpHz > 0.0 ? static_cast<u64>(static_cast<double>(freq) / g_interpHz) : 0;
    const u64 work = interp ? frame_work() + freq / 2000 : 0;
    const bool early = interp && work + pictureTicks < step;
    while (now < g_nextFrame) {
        const bool picture = interp && g_nextPresent != kNoPresent;
        if (picture && now >= g_nextPresent && now + pictureTicks <= g_nextFrame) {
            interp_present(now);
            now = SDL_GetPerformanceCounter();
            continue;
        }
        // (the next picture comes after the frame's time, while the frame would still be computed)
        if (early && picture && g_nextPresent + pictureTicks > g_nextFrame && g_nextPresent < g_nextFrame + work &&
            now + work <= g_nextPresent)
            break;
        const u64 until = picture && g_nextPresent > now ? std::min(g_nextFrame, g_nextPresent) : g_nextFrame;
        u64 remain = until - now;
        if (remain * 1000 / freq > 2) SDL_Delay(static_cast<u32>(remain * 1000 / freq - 1));
        now = SDL_GetPerformanceCounter();
    }
    let_go(period);
}

static bool validate_root(const std::filesystem::path& root, std::string& error) {
    if (root.empty()) {
        error = "No game data configured. Set path=<extracted disc root> in settings.ini or pass --data.";
        return false;
    }
    if (!std::filesystem::exists(root / "sys" / "main.dol") || !std::filesystem::exists(root / "files" / "data")) {
        error = "The game data path must contain sys/main.dol and files/data: " + utf8(root);
        return false;
    }
    std::ifstream boot(root / "sys" / "boot.bin", std::ios::binary);
    char id[6] = {};
    boot.read(id, 6);
    if (std::string(id, 6) != "GXRP08") {
        error = "Unsupported game image (expected Mega Man X Command Mission PAL, GXRP08).";
        return false;
    }
    return true;
}

// ---- First start without game data: the player picks the disc image once, it is extracted
// beside the executable and path= is saved. Automated runs never get here (they keep the plain
// error of validate_root).

namespace {

// Stores path= in settings.ini beside the executable: path= lines are replaced, every other line
// and comment stays as it is (with its own line ending); the key or the file is added if missing.
bool save_settings_path(const std::filesystem::path& root, std::string& error) {
    return settings::save_path(root, error);
}

// The extraction target: absolute, without a trailing separator.
std::filesystem::path normal_folder(const std::filesystem::path& p) {
    std::error_code ec;
    std::filesystem::path out = std::filesystem::absolute(p, ec);
    if (ec) out = p;
    out = out.lexically_normal();
    if (!out.has_filename() && out.has_relative_path()) out = out.parent_path();
    return out;
}

// Logs extraction progress every 10 %.
struct ProgressLog {
    int lastStep = -1;
    void operator()(u64 done, u64 total) {
        if (total == 0) return;
        const int step = static_cast<int>(done * 10 / total);
        if (step == lastStep) return;
        lastStep = step;
        log_info("extracting game data: %d %% (%llu of %llu MB)", step * 10, static_cast<unsigned long long>(done >> 20),
                 static_cast<unsigned long long>(total >> 20));
    }
};

// Names the format of a disc image in the log.
void log_disc_format(const disc::Info& info) {
    if (info.formatName.empty()) return;
    log_info("disc image format: %s", info.formatName.c_str());
    if (info.nkit)
        log_info("NKit image: its files are read from their new places in the shrunk image; files that held only "
                 "padding come out empty, and the disc load timing follows the shrunk layout");
}

// --extract-disc IMAGE [--extract-to DIR]: extraction without any window; saves path= on success.
int extract_disc_command(const std::string& image, const std::string& to) {
    const std::filesystem::path target = normal_folder(to.empty() ? exe_dir() / "GameData" : path_from_utf8(to));
    log_info("extracting %s into %s", image.c_str(), utf8(target).c_str());
    log_disc_format(disc::probe(path_from_utf8(image)));
    ProgressLog progressLog;
    std::string error;
    std::filesystem::path root;
    const bool ok = disc::extract(
        path_from_utf8(image), target,
        [&](u64 done, u64 total, const std::string&) {
            progressLog(done, total);
            return true;
        },
        error, &root);
    if (!ok) {
        log_error("%s", error.c_str());
        return 1;
    }
    if (root != target)
        log_warn("%s could not be renamed to %s (a program still uses it); the game data stays there",
                 utf8(root).c_str(), utf8(target).c_str());
    if (!save_settings_path(root, error)) {
        log_error("the game data is in %s, but settings.ini could not be updated: %s", utf8(root).c_str(), error.c_str());
        return 1;
    }
    log_info("game data extracted to %s; path= saved in settings.ini", utf8(root).c_str());
    return 0;
}

// Window, keyboard and mouse events (and the quit request a closed setup window sends) come off the
// queue; controller events stay queued because the game opens the pads from their "added" events.
int take_ui_events(SDL_Event* events, int max) {
    return SDL_PeepEvents(events, max, SDL_GETEVENT, SDL_EVENT_FIRST, SDL_EVENT_JOYSTICK_AXIS_MOTION - 1);
}

void drop_ui_events() {
    SDL_PumpEvents();
    SDL_Event events[32];
    while (take_ui_events(events, 32) > 0) {
    }
}

// A message box with two buttons; true when the player picks `yes`. The default button (Return)
// is `yes` unless yesIsDefault is false; Escape always picks `no`.
bool ask(SDL_MessageBoxFlags kind, const std::string& text, const char* yes, const char* no, bool yesIsDefault = true,
         SDL_Window* parent = nullptr) {
    const SDL_MessageBoxButtonData buttons[] = {
        {yesIsDefault ? SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT : 0u, 1, yes},
        {SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT | (yesIsDefault ? 0u : SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT), 0, no},
    };
    SDL_MessageBoxData data{};
    data.flags = kind | SDL_MESSAGEBOX_BUTTONS_LEFT_TO_RIGHT;
    data.window = parent;
    data.title = "MMXCM_PC";
    data.message = text.c_str();
    data.numbuttons = 2;
    data.buttons = buttons;
    int choice = -1;
    if (!SDL_ShowMessageBox(&data, &choice)) {
        log_warn("cannot show a message box: %s", SDL_GetError());
        return false;
    }
    return choice == 1;
}

// Result of the file dialog; the callback may run on the dialog's own thread.
struct DialogResult {
    std::mutex mutex;
    bool done = false;
    bool failed = false;
    std::string path;
    std::string error;
};

void SDLCALL on_disc_image_chosen(void* user, const char* const* files, int /*filter*/) {
    auto* result = static_cast<DialogResult*>(user);
    std::lock_guard<std::mutex> lock(result->mutex);
    if (!files) {
        result->failed = true;
        result->error = SDL_GetError();  // the error is per thread: read it here
    } else if (files[0]) {
        result->path = files[0];
    }
    result->done = true;
}

enum class Choice { Chosen, Cancelled, Failed };

// Asks for the disc image with the system file dialog and waits for the answer.
Choice choose_disc_image(const std::filesystem::path& startFolder, std::filesystem::path& chosen, std::string& error) {
    // (NKit images end in .iso or .gcz)
    static const SDL_DialogFileFilter filters[] = {{"GameCube disc image", "iso;gcm;rvz;wia;gcz;ciso"},
                                                   {"All files", "*"}};
    DialogResult result;
    // (a trailing separator makes SDL open the folder instead of taking its last part as a file name)
    std::string start = utf8(startFolder);
    if (!start.empty() && start.back() != '\\' && start.back() != '/') start += '\\';
    SDL_ShowOpenFileDialog(on_disc_image_chosen, &result, nullptr, filters, 2, start.empty() ? nullptr : start.c_str(), false);
    for (;;) {
        {
            std::lock_guard<std::mutex> lock(result.mutex);
            if (result.done) break;
        }
        drop_ui_events();
        SDL_Delay(15);
    }
    if (result.failed) {
        error = result.error;
        return Choice::Failed;
    }
    if (result.path.empty()) return Choice::Cancelled;
    chosen = path_from_utf8(result.path);
    return Choice::Chosen;
}

// The progress window: a bar, the amount copied and the current file (SDL's 8x8 debug font).
void draw_progress(SDL_Renderer* r, u64 done, u64 total, const std::string& file, bool cancelling) {
    constexpr float kWidth = 560, kMargin = 16;
    SDL_SetRenderDrawColor(r, 24, 26, 32, 255);
    SDL_RenderClear(r);
    SDL_SetRenderDrawColor(r, 232, 234, 238, 255);
    SDL_RenderDebugText(r, kMargin, 16, cancelling ? "Cancelling..." : "Extracting the game data from the disc image...");
    const SDL_FRect frame{kMargin, 38, kWidth - 2 * kMargin, 24};
    SDL_SetRenderDrawColor(r, 96, 102, 116, 255);
    SDL_RenderRect(r, &frame);
    const double part = total ? static_cast<double>(done) / static_cast<double>(total) : 0.0;
    const SDL_FRect bar{frame.x + 2, frame.y + 2, static_cast<float>((frame.w - 4) * part), frame.h - 4};
    SDL_SetRenderDrawColor(r, 64, 140, 230, 255);
    SDL_RenderFillRect(r, &bar);
    char line[128];
    if (total)
        std::snprintf(line, sizeof(line), "%d %%   %llu of %llu MB", static_cast<int>(part * 100),
                      static_cast<unsigned long long>(done >> 20), static_cast<unsigned long long>(total >> 20));
    else
        std::snprintf(line, sizeof(line), "Reading the disc's file table...");
    SDL_SetRenderDrawColor(r, 232, 234, 238, 255);
    SDL_RenderDebugText(r, kMargin, 76, line);
    const size_t maxChars = static_cast<size_t>((kWidth - 2 * kMargin) / SDL_DEBUG_TEXT_FONT_CHARACTER_SIZE);
    const std::string shown = file.size() <= maxChars ? file : "..." + file.substr(file.size() - (maxChars - 3));
    SDL_SetRenderDrawColor(r, 150, 156, 170, 255);
    SDL_RenderDebugText(r, kMargin, 96, shown.c_str());
    SDL_RenderDebugText(r, kMargin, 126, "Close this window to cancel.");
    SDL_RenderPresent(r);
}

enum class Extraction { Done, Cancelled, Failed };

// Extracts on a worker thread while this thread shows the progress window. Closing the window asks
// whether to cancel. The window is gone again when this returns. `root` gets the folder that holds
// the data (target, or target + ".partial" if a program kept that folder from being renamed).
Extraction extract_with_window(const std::filesystem::path& image, const std::filesystem::path& target,
                               std::filesystem::path& root, std::string& error) {
    struct Shared {
        std::atomic<u64> done{0}, total{0};
        std::atomic<bool> cancel{false}, finished{false};
        std::mutex mutex;  // guards file, ok, root, error
        std::string file;
        bool ok = false;
        std::filesystem::path root;
        std::string error;
    } shared;
    std::thread worker([&] {
        ProgressLog progressLog;
        std::string err;
        std::filesystem::path used;
        const bool ok = disc::extract(
            image, target,
            [&](u64 done, u64 total, const std::string& file) {
                shared.done = done;
                shared.total = total;
                progressLog(done, total);
                std::lock_guard<std::mutex> lock(shared.mutex);
                shared.file = file;
                return !shared.cancel;
            },
            err, &used);
        {
            std::lock_guard<std::mutex> lock(shared.mutex);
            shared.ok = ok;
            shared.root = used;
            shared.error = err;
        }
        shared.finished = true;
    });

    // integer scale for the 8x8 font on high-DPI displays
    const int scale = std::max(1, static_cast<int>(SDL_GetDisplayContentScale(SDL_GetPrimaryDisplay()) + 0.25f));
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    if (SDL_CreateWindowAndRenderer("MMXCM_PC - Extracting game data", 560 * scale, 150 * scale, 0, &window, &renderer)) {
        SDL_SetRenderScale(renderer, static_cast<float>(scale), static_cast<float>(scale));
    } else {
        log_warn("cannot open the progress window: %s", SDL_GetError());
        window = nullptr;
        renderer = nullptr;
    }
    while (!shared.finished) {
        SDL_PumpEvents();
        SDL_Event events[16];
        bool closeRequested = false;
        for (int n; (n = take_ui_events(events, 16)) > 0;)
            for (int i = 0; i < n; ++i) {
                const SDL_Event& ev = events[i];
                if (ev.type == SDL_EVENT_QUIT || ev.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED ||
                    (ev.type == SDL_EVENT_KEY_DOWN && ev.key.key == SDLK_ESCAPE))
                    closeRequested = true;
            }
        if (closeRequested && !shared.cancel && !shared.finished &&
            ask(SDL_MESSAGEBOX_WARNING,
                "Cancel the extraction?\n\nThe game cannot start without its data; the files extracted so far are "
                "removed.",
                "Cancel extraction", "Continue", false, window))
            shared.cancel = true;
        if (renderer) {
            std::string file;
            {
                std::lock_guard<std::mutex> lock(shared.mutex);
                file = shared.file;
            }
            draw_progress(renderer, shared.done, shared.total, file, shared.cancel);
        }
        SDL_Delay(30);
    }
    worker.join();
    if (renderer) SDL_DestroyRenderer(renderer);
    if (window) SDL_DestroyWindow(window);
    drop_ui_events();
    if (shared.ok) {
        root = shared.root;
        return Extraction::Done;
    }
    if (shared.cancel) return Extraction::Cancelled;
    error = shared.error;
    return Extraction::Failed;
}

void use_game_data(const std::filesystem::path& root) {
    g_config.gameRoot = root;
    std::string error;
    if (save_settings_path(root, error))
        log_info("game data: %s (saved as path= in settings.ini)", utf8(root).c_str());
    else
        log_warn("could not save path= in settings.ini: %s", error.c_str());
}

// Whether new folders and files can be created in `folder` (not so under Program Files without
// administrator rights, in folders Windows' controlled folder access protects, on read-only drives).
bool folder_writable(const std::filesystem::path& folder) {
    const std::filesystem::path probe = folder / ".mmxcm_write_test";
    std::error_code ec;
    std::filesystem::remove_all(probe, ec);
    bool ok = std::filesystem::create_directory(probe, ec) && !ec;
    if (ok) {
        std::ofstream out(probe / "test.bin", std::ios::binary | std::ios::trunc);
        out.put('\0');
        out.close();
        ok = !out.fail();
    }
    std::filesystem::remove_all(probe, ec);
    return ok;
}

// Interactive first start without usable game data. Returns false when the player quits.
bool first_run_setup() {
    const std::filesystem::path dir = normal_folder(exe_dir());
    const std::filesystem::path target = normal_folder(exe_dir() / "GameData");
    std::string error;
    // an earlier extraction beside the executable (path= missing or pointing elsewhere)
    if (validate_root(target, error)) {
        use_game_data(target);
        return true;
    }
    // the data and settings.ini go beside the executable: say so now instead of failing after the
    // image was chosen, again on every new attempt
    if (!folder_writable(dir))
        host_fatal("MMXCM_PC cannot write to its folder:\n%s\n\nThe game data (about 1.4 GB) and settings.ini are "
                   "stored there. Move the MMXCM_PC folder to a folder you can write to (for example C:\\Games) "
                   "and start MMXCM_PC.exe again.\n\nIf Windows Security protects the folder (Ransomware "
                   "protection, Controlled folder access), allow MMXCM_PC.exe there or move the folder.",
                   utf8(dir).c_str());
    std::string text;
    if (!g_config.gameRoot.empty())
        text = "The configured game data folder cannot be used:\n" + utf8(g_config.gameRoot) +
               "\n(it must hold sys\\main.dol and files\\ of the PAL release, GXRP08)\n\n";
    text += "MMXCM_PC needs the game data of Mega Man X Command Mission (GameCube, PAL release, game ID GXRP08).\n\n"
            "Choose your disc image (.iso, .gcm, .rvz, .wia, .gcz or .ciso) once: its files are extracted next to "
            "MMXCM_PC.exe into the folder GameData (about 1.4 GB) and used from then on.";
    if (!ask(SDL_MESSAGEBOX_INFORMATION, text, "Choose disc image...", "Quit")) return false;

    std::filesystem::path folder;
    for (;;) {
        std::filesystem::path image;
        switch (choose_disc_image(folder, image, error)) {
        case Choice::Cancelled: return false;
        case Choice::Failed:
            host_fatal("The file dialog could not be opened: %s\n\nExtract the disc with Dolphin (right-click the game, "
                       "Properties, Filesystem, Extract Entire Disc) and set path= in settings.ini, or run "
                       "MMXCM_PC.exe --extract-disc <disc image>.",
                       error.c_str());
        case Choice::Chosen: break;
        }
        folder = image.parent_path();
        log_info("disc image: %s", utf8(image).c_str());
        const disc::Info info = disc::probe(image);
        log_disc_format(info);
        if (!info.problem.empty()) {
            log_warn("%s", info.problem.c_str());
            if (!ask(SDL_MESSAGEBOX_WARNING, info.problem, "Choose disc image...", "Quit")) return false;
            continue;
        }
        std::filesystem::path root;
        switch (extract_with_window(image, target, root, error)) {
        case Extraction::Done:
            if (root != target)
                log_warn("%s could not be renamed to %s (a program still uses it); the game data stays there",
                         utf8(root).c_str(), utf8(target).c_str());
            use_game_data(root);
            return true;
        case Extraction::Cancelled:
            log_info("extraction cancelled");
            if (!ask(SDL_MESSAGEBOX_INFORMATION,
                     "The extraction was cancelled. MMXCM_PC cannot start without the game data.",
                     "Choose disc image...", "Quit"))
                return false;
            break;
        case Extraction::Failed:
            log_error("extraction failed: %s", error.c_str());
            if (!ask(SDL_MESSAGEBOX_ERROR, "The game data could not be extracted:\n\n" + error, "Choose disc image...",
                     "Quit"))
                return false;
            break;
        }
    }
}

}  // namespace

int main(int argc, char** argv) {
    install_crash_handler();
    {
        std::error_code ec;
        g_logDir = std::filesystem::current_path(ec);  // mmxcm.log goes there (common/log.cpp)
    }
    settings::load();
    bool show = false, testSaveAll = false, widescreen = false, loadEntrance = false, exitEntry = false;
    int aniso = 0, msaa = 0;
    std::string extractImage, extractTo;
    std::string perfLog, perfSample;  // --perf-log, --perf-sample
    u32 perfFrom = 0, perfTo = 0;     // --perf-range
    std::vector<std::pair<const char*, std::string>> optionSwitches;  // settings keys set by test switches
    for (int i = 1; i < argc; ++i) {
        std::string a = argv[i];
        auto next = [&]() -> std::string { return i + 1 < argc ? argv[++i] : std::string(); };
        // two chains: one else-if chain of every switch nests too deeply for MSVC (C1061)
        bool matched = true;
        if (a == "--data") g_config.gameRoot = std::filesystem::u8path(next());
        else if (a == "--scale") g_config.renderScale = std::atoi(next().c_str());
        else if (a == "--fullscreen") g_config.fullscreen = true;
        else if (a == "--language") g_config.language = std::atoi(next().c_str());
        else if (a == "--frames") g_config.autoExitFrames = std::atoi(next().c_str());
        else if (a == "--screenshot") g_config.screenshotPath = next();
        else if (a == "--input") g_config.inputScript = next();
        else if (a == "--turbo") g_config.turbo = true;
        else if (a == "--dvd-timing") g_config.dvdTiming = true;
        else if (a == "--console-boot") g_config.consoleBoot = true;
        else if (a == "--shot-every") g_config.shotEvery = std::atoi(next().c_str());
        else if (a == "--shot-from") g_config.shotFrom = std::atoi(next().c_str());
        else if (a == "--trace-tasks") g_config.traceTasks = std::atoi(next().c_str());
        else if (a == "--trace-draw") g_config.traceDraw = std::atoi(next().c_str());
        else if (a == "--trace-gx") g_config.traceGx = std::atoi(next().c_str());
        else if (a == "--force-seed") g_config.forceSeed = std::strtoll(next().c_str(), nullptr, 0);
        else if (a == "--check-be") be_check_enable();
        else if (a == "--ar") g_config.arFile = next();
        else if (a == "--dump-audio") g_config.dumpAudio = next();
        else if (a == "--dump-ram") g_config.dumpRamFrames.push_back(std::atoi(next().c_str()));
        else if (a == "--boot") g_config.bootTarget = std::atoi(next().c_str());
        else if (a == "--debug-text") g_config.debugText = true;
        else if (a == "--hidden") g_config.hidden = true;
        else if (a == "--show") show = true;
        else if (a == "--extract-disc") extractImage = next();
        else if (a == "--extract-to") extractTo = next();
        // test switches for the settings menu and the picture options
        else if (a == "--test-settings") g_config.testSettings = true;
        else if (a == "--test-save") g_config.testSettings = g_config.testSave = true;
        else if (a == "--test-save-all") g_config.testSettings = g_config.testSave = testSaveAll = true;
        else if (a == "--open-settings") {
            g_config.openSettingsFrame = std::atoi(next().c_str());
            g_config.testSettings = true;
        }
        else if (a == "--window-shot") g_config.windowShot = next();
        else if (a == "--test-rescale") {
            const std::string v = next();
            if (std::sscanf(v.c_str(), "%d:%d", &g_config.testRescaleFrame, &g_config.testRescaleScale) != 2)
                g_config.testRescaleFrame = -1;
        }
        else if (a == "--test-msaa") {
            const std::string v = next();
            if (std::sscanf(v.c_str(), "%d:%d", &g_config.testMsaaFrame, &g_config.testMsaaSamples) != 2)
                g_config.testMsaaFrame = -1;
        }
        else if (a == "--aniso") aniso = std::atoi(next().c_str());
        else if (a == "--msaa") msaa = std::atoi(next().c_str());
        else if (a == "--widescreen") {
            // an optional shape after it (16:9, 21:9, 32:9, auto; as settings.ini's widescreen)
            if (i + 1 < argc && std::strncmp(argv[i + 1], "--", 2) != 0)
                optionSwitches.emplace_back("widescreen", next());
            else
                widescreen = true;
        }
        else if (a == "--widescreen-hud") optionSwitches.emplace_back("widescreen_hud", next());
        else if (a == "--test-widescreen") {
            const std::string v = next();
            g_config.testWidescreenFrame = std::atoi(v.c_str());
            if (const size_t colon = v.find(':'); colon != std::string::npos) {
                g_config.testWidescreenMode = settings::parse_widescreen(v.substr(colon + 1));
                if (g_config.testWidescreenMode < 0)
                    log_warn("--test-widescreen: invalid shape \"%s\"", v.substr(colon + 1).c_str());
            }
        }
        // frame interpolation (host.h): on in an automated run at RATE pictures a second (or auto),
        // the in-between pictures of frames F0..F1 as PNGs, every picture shown as CSV
        else if (a == "--frame-interp") {
            optionSwitches.emplace_back("frame_interpolation", "1");
            optionSwitches.emplace_back("frame_interpolation_rate", next());
        }
        else if (a == "--interp-shots") {
            const std::string v = next();
            if (std::sscanf(v.c_str(), "%d:%d:%d", &g_config.interpShotFrom, &g_config.interpShotTo,
                            &g_config.interpShotSteps) != 3 || g_config.interpShotSteps < 1)
                g_config.interpShotSteps = 0;
        }
        else if (a == "--interp-log") g_config.interpLog = next();
        else if (a == "--interp-timed-inputs") optionSwitches.emplace_back("frame_interpolation_timed_inputs", next());
        // profiling (perf.h): per-frame timings as CSV, a sampling profile, the frames measured
        else if (a == "--perf-log") perfLog = next();
        else if (a == "--perf-sample") perfSample = next();
        else if (a == "--perf-range") {
            if (std::sscanf(next().c_str(), "%u:%u", &perfFrom, &perfTo) != 2) perfFrom = perfTo = 0;
        }
        else if (a == "--test-ff") {
            const std::string v = next();
            if (std::sscanf(v.c_str(), "%d:%d", &g_config.testFfFrom, &g_config.testFfTo) != 2) g_config.testFfFrom = -1;
        }
        else if (a == "--test-swap-block") {
            g_testDisplay.parse(next().c_str());
        }
        else if (a == "--interp-clock") g_config.interpClock = true;
        else if (a == "--test-early-input") g_config.testEarlyInput = true;
        else if (a == "--test-vsync") g_config.testVsync = std::atoi(next().c_str());
        // test switches for the controller detection and the button prompts (input.cpp)
        else if (a == "--glyphs") g_config.glyphs = next();
        else if (a == "--glyph-sheet") g_config.glyphSheet = next();
        else if (a == "--test-pad-family") g_config.testPadFamily = next();
        else if (a == "--test-family-switch") g_config.testFamilySwitch = next();
        else if (a == "--test-pad") g_config.testPad = next();
        else if (a == "--test-pad-input") g_config.testPadInput = next();
        else if (a == "--exit-entry") exitEntry = true;
        else if (a == "--test-pad-feedback") g_config.testPadFeedback = true;
        // test switches for Discord Rich Presence (discord_presence.cpp): a test server's pipe
        else if (a == "--discord-pipe") g_config.discordPipe = next();
        else if (a == "--discord-test") g_config.discordTest = true;
        else if (a == "--discord-interval") g_config.discordInterval = std::atoi(next().c_str());
        // test switches for the GBA radar (gba_view.cpp)
        else if (a == "--gba-radar") {
            const std::string v = next();
            g_config.gbaTestMode = v == "overlay" ? 1 : v == "window" ? 2 : v == "headless" ? 3 : 0;
        }
        else if (a == "--gba-port") g_config.gbaTestPort = std::atoi(next().c_str());
        else if (a == "--gba-connect") g_config.gbaConnectFrame = std::atoi(next().c_str());
        else if (a == "--gba-boot-frames") g_config.gbaBootFrames = std::atoi(next().c_str());
        else if (a == "--gba-shot") g_config.gbaShot = next();
        else if (a == "--gba-shot-every") g_config.gbaShotEvery = std::atoi(next().c_str());
        else if (a == "--gba-window-shot") g_config.gbaWindowShot = next();
        else if (a == "--gba-log") g_config.gbaLog = true;
        else matched = false;
        if (matched) continue;
        // test switches for the speed and sound options (applied after an automated run's defaults)
        if (a == "--battle-speed") optionSwitches.emplace_back("battle_speed", next());
        else if (a == "--text-speed") optionSwitches.emplace_back("text_speed", next());
        else if (a == "--pause-extras") optionSwitches.emplace_back("pause_menu_extras", "on");
        else if (a == "--load-recap") optionSwitches.emplace_back("load_recap", "on");
        else if (a == "--challenge") optionSwitches.emplace_back("challenge_select", "on");
        else if (a == "--ngplus-level-limit") optionSwitches.emplace_back("ngplus_level_limit", next());
        else if (a == "--ngplus-carry") {  // everything, levels, or groups of ngplus_custom ("levels,money")
            const std::string v = next();
            const bool choice = v == "everything" || v == "levels" || v == "custom";
            optionSwitches.emplace_back("ngplus_carry", choice ? v : "custom");
            if (!choice) optionSwitches.emplace_back("ngplus_custom", v);
        }
        else if (a == "--ngplus-enemies") optionSwitches.emplace_back("ngplus_enemies", next());
        else if (a == "--test-ngplus-enemies") g_config.testNgPlusEnemies = next();
        else if (a == "--test-challenge") {  // HEX[:ID[:own][:forms][:true]]
            const std::string v = next();
            char* end = nullptr;
            g_config.testChallengeRules = static_cast<int>(std::strtol(v.c_str(), &end, 16));
            if (*end == ':') g_config.testChallengeFighter = std::atoi(end + 1);
            g_config.testChallengeOwnFinds = v.find(":own") != std::string::npos;
            g_config.testChallengeBossForms = v.find(":forms") != std::string::npos;
            g_config.testChallengeTrue = v.find(":true") != std::string::npos;
        }
        else if (a == "--chest-markers") optionSwitches.emplace_back("chest_markers", "on");
        else if (a == "--objective-log") g_config.objectiveLog = true;
        else if (a == "--checklist-log") g_config.checklistLog = true;
        else if (a == "--battle-info") optionSwitches.emplace_back("battle_info", next());
        else if (a == "--battle-info-enemies") optionSwitches.emplace_back("battle_info_enemies", next());
        else if (a == "--auto-battle") optionSwitches.emplace_back("auto_battle", next());
        else if (a == "--auto-battle-bosses") optionSwitches.emplace_back("auto_battle_bosses", next());
        // test switches for the encounter rate and the difficulty (as the settings keys)
        else if (a == "--encounter-rate") optionSwitches.emplace_back("encounter_rate", next());
        else if (a == "--difficulty") optionSwitches.emplace_back("difficulty", next());
        else if (a == "--fighters") optionSwitches.emplace_back("battle_fighters", next());
        else if (a == "--spider-stays") optionSwitches.emplace_back("spider_stays", next());
        else if (a == "--color-filter") optionSwitches.emplace_back("color_filter", next());
        else if (a == "--color-filter-strength") optionSwitches.emplace_back("color_filter_strength", next());
        else if (a == "--menu-scale") optionSwitches.emplace_back("menu_scale", next());
        else if (a == "--reduce-flashing") optionSwitches.emplace_back("reduce_flashing", "1");
        else if (a == "--action-trigger-time") optionSwitches.emplace_back("action_trigger_time", next());
        else if (a == "--enemy-hp") optionSwitches.emplace_back("enemy_hp", next());
        else if (a == "--enemy-damage") optionSwitches.emplace_back("enemy_damage", next());
        else if (a == "--exp") optionSwitches.emplace_back("exp", next());
        else if (a == "--zenny") optionSwitches.emplace_back("zenny", next());
        else if (a == "--test-encounter-count") g_config.testEncounterCount = true;
        else if (a == "--test-difficulty") {
            const std::string v = next();
            for (size_t at = 0; at < v.size();) {
                const size_t comma = std::min(v.find(',', at), v.size());
                const std::string one = v.substr(at, comma - at);
                const size_t colon = one.find(':');
                g_config.testDifficulty.emplace_back(std::max(0, std::atoi(one.c_str())),
                                                     colon == std::string::npos ? std::string() : one.substr(colon + 1));
                at = comma + 1;
            }
        }
        else if (a == "--music-volume") optionSwitches.emplace_back("music_volume", next());
        else if (a == "--sfx-volume") optionSwitches.emplace_back("sfx_volume", next());
        else if (a == "--voice-volume") optionSwitches.emplace_back("voice_volume", next());
        else if (a == "--movie-volume") optionSwitches.emplace_back("movie_volume", next());
        else if (a == "--music-pack") {
            optionSwitches.emplace_back("music_folder", next());
            optionSwitches.emplace_back("music_pack", "1");
            g_config.musicPackTest = true;
        }
        else if (a == "--dump-movie-audio") g_config.dumpMovieAudio = next();
        else if (a == "--list-music") {
            // (a file may follow)
            g_config.listMusic = true;
            if (i + 1 < argc && std::strncmp(argv[i + 1], "--", 2) != 0) g_config.listMusicFile = next();
        }
        // replacement sounds (sound_pack.h): a folder, changes at a frame, the sounds in the log
        else if (a == "--sound-pack") {
            optionSwitches.emplace_back("sound_folder", next());
            optionSwitches.emplace_back("sound_pack", "1");
            g_config.soundPackTest = true;
        }
        else if (a == "--test-sound-pack") {
            const std::string list = next();
            for (size_t at = 0; at < list.size();) {
                const size_t comma = std::min(list.find(',', at), list.size()), colon = list.find(':', at);
                g_config.testSoundPack.emplace_back(
                    std::atoi(list.c_str() + at),
                    colon < comma ? list.substr(colon + 1, comma - colon - 1) : std::string("rescan"));
                at = comma + 1;
            }
        }
        else if (a == "--log-sounds") g_config.logSounds = true;
        // music shuffle (music_shuffle.h): on with a seed, on or off (0) at a frame, the list of places
        else if (a == "--music-shuffle") {
            optionSwitches.emplace_back("music_shuffle", "1");
            optionSwitches.emplace_back("music_shuffle_seed", next());
        }
        else if (a == "--list-music-shuffle") g_config.listMusicShuffle = std::max(1, std::atoi(next().c_str()));
        else if (a == "--test-music-shuffle") {
            const std::string list = next();
            for (size_t at = 0; at < list.size();) {
                const size_t comma = std::min(list.find(',', at), list.size()), colon = list.find(':', at);
                g_config.testMusicShuffle.emplace_back(
                    std::atoi(list.c_str() + at), colon < comma ? std::atoi(list.c_str() + colon + 1) : 0);
                at = comma + 1;
            }
        }
        else if (a == "--null-audio") g_config.nullAudio = true;
        else if (a == "--music-thread") g_config.musicThread = true;
        else if (a == "--test-music-rescan") g_config.testMusicRescanFrame = std::atoi(next().c_str());
        // test switches for texture packs and dumping (texture_pack.h): a pack folder, dumping into
        // textures_dump/ beside the exe (also in automated runs)
        else if (a == "--texture-pack") {
            optionSwitches.emplace_back("texture_folder", next());
            optionSwitches.emplace_back("texture_pack", "1");
        }
        else if (a == "--shader-cache") optionSwitches.emplace_back("shader_cache", "1");
        else if (a == "--shader-warmup") optionSwitches.emplace_back("shader_warmup", "1");
        else if (a == "--shader-log") g_config.shaderLog = next();
        else if (a == "--test-shader-salt") g_config.testShaderSalt = next();
        else if (a == "--test-shader-fail") g_config.testShaderFail = next();
        else if (a == "--texture-pack-async") optionSwitches.emplace_back("texture_pack_async", "1");
        else if (a == "--texture-dump") optionSwitches.emplace_back("texture_dump", "1");
        else if (a == "--hd-font") {
            // (over_pack may follow)
            const bool value = i + 1 < argc && std::strncmp(argv[i + 1], "--", 2) != 0;
            optionSwitches.emplace_back("hd_font", value ? next() : "on");
        }
        else if (a == "--test-photo") {
            // F:FILE (photo_mode.cpp)
            const std::string v = next();
            const size_t colon = v.find(':');
            g_config.testPhotoFrame = std::atoi(v.c_str());
            if (colon != std::string::npos) g_config.testPhotoScript = v.substr(colon + 1);
        }
        else if (a == "--test-menu-pad") {
            const std::string v = next();
            std::sscanf(v.c_str(), "%d:%d:%d", &g_config.testMenuPad, &g_config.testMenuPadFrames, &g_config.testMenuFps);
            g_config.testSettings = true;
        }
        else if (a == "--test-texture-menu") {
            g_config.testTextureMenu = std::atoi(next().c_str());
            g_config.testSettings = true;
        }
        // test switches for the quick save and autosave (quicksave.cpp)
        else if (a == "--test-quicksave" || a == "--test-quickload") {
            std::vector<std::string>& list = a == "--test-quicksave" ? g_config.testQuickSave : g_config.testQuickLoad;
            const std::string v = next();
            for (size_t pos = 0; pos <= v.size();) {
                const size_t comma = std::min(v.find(',', pos), v.size());
                if (comma > pos) list.push_back(v.substr(pos, comma - pos));
                pos = comma + 1;
            }
        }
        else if (a == "--test-quickload-dialog") {
            const std::string v = next();
            const size_t colon = v.find(':');
            g_config.testQuickLoadDialog = std::atoi(v.c_str());
            if (colon != std::string::npos) g_config.testQuickLoadKeys = v.substr(colon + 1);
            g_config.testSettings = true;  // (the confirmation is part of the overlay)
        }
        else if (a == "--test-load-popup") {
            const std::string v = next();
            const size_t colon = v.find(':');
            g_config.testLoadPopup = std::atoi(v.c_str());
            if (colon != std::string::npos)
                g_config.testLoadPopupSlot = std::clamp(std::atoi(v.c_str() + colon + 1), 0, quicksave::kMenuSlots);
            g_config.testSettings = true;  // (the settings menu)
        }
        else if (a == "--test-autosave") g_config.testAutosave = std::max(0, std::atoi(next().c_str()));
        else if (a == "--test-load-entrance") loadEntrance = true;
        // test switches for the achievements, statistics and the boss rush (achievements.cpp, bossrush.cpp)
        else if (a == "--test-achievements") g_config.testAchievements = g_config.testSettings = true;
        else if (a == "--test-bossrush") {
            const std::string v = next();
            g_config.testBossRush = std::max(0, std::atoi(v.c_str()));
            g_config.testBossRushAll = v.find(":all") != std::string::npos;
            g_config.testBossRushWin = v.find(":win") != std::string::npos;
            if (const size_t n = v.find(":count="); n != std::string::npos)
                g_config.testBossRushCount = std::max(0, std::atoi(v.c_str() + n + 7));
            g_config.testSettings = true;  // (the results window is part of the overlay)
        }
        else if (a == "--test-win") {
            // F is a number; a switch in its place ("--test-win --test-settings") stays a switch
            if (i + 1 < argc && std::strncmp(argv[i + 1], "--", 2) == 0) {
                log_warn("--test-win without a frame number: from frame 0 on");
                g_config.testWin = 0;
            } else {
                g_config.testWin = std::max(0, std::atoi(next().c_str()));
            }
        }
        else if (a == "--test-extras") {
            g_config.testExtras = std::atoi(next().c_str());
            g_config.testSettings = true;
        }
        else if (a == "--randomizer") g_config.testRandomizerFlags = next();
        else if (a == "--test-level-table") g_config.testLevelTable = next();
        else if (a == "--randomizer-tables") g_config.testRandomizerTables = next();
        else if (a == "--test-randomizer-codes") g_config.testRandomizerCodes = true;
        else if (a == "--test-encounter-group") g_config.testEncounterGroup = std::atoi(next().c_str());
        else if (a == "--test-hang") g_config.testHang = std::max(0, std::atoi(next().c_str()));
        else if (a == "--test-randomizer-ui") {
            g_config.testRandomizerUi = std::atoi(next().c_str());
            g_config.testSettings = true;
        }
        else if (a == "--test-randomizer-shop") {
            const std::string v = next();
            g_config.testRandomizerShop = std::max(0, std::atoi(v.c_str()));
            if (const size_t n = v.find(':'); n != std::string::npos)
                g_config.testRandomizerShopKind = std::clamp(std::atoi(v.c_str() + n + 1), 0, 3);
        }
        else if (a == "--test-randomizer-box") {
            const std::string v = next();
            for (size_t at = 0; at < v.size();) {
                g_config.testRandomizerBox.push_back(std::max(0, std::atoi(v.c_str() + at)));
                const size_t comma = v.find(',', at);
                at = comma == std::string::npos ? v.size() : comma + 1;
            }
        }
        else if (a == "--test-ngplus") {
            const std::string v = next();
            g_config.testNgPlus = std::max(0, std::atoi(v.c_str()));
            if (const size_t n = v.find(':'); n != std::string::npos)
                g_config.testNgPlusSlot = std::clamp(std::atoi(v.c_str() + n + 1) - 1, 0, 7);
            g_config.testSettings = true;  // (the notification is part of the overlay)
        }
        else if (a == "--test-ngplus-join") {
            const std::string v = next();
            for (size_t at = 0; at < v.size();) {
                const size_t n = v.find(':', at), comma = std::min(v.find(',', at), v.size());
                const int id = n < comma ? std::clamp(std::atoi(v.c_str() + n + 1), -6, 38) : 1;
                g_config.testNgPlusJoin.emplace_back(std::max(0, std::atoi(v.c_str() + at)), id);
                at = comma + 1;
            }
        }
        else if (a == "--test-accessibility") {
            g_config.testAccessibility = std::max(0, std::atoi(next().c_str()));
            g_config.testSettings = true;
        }
        else if (a == "--test-dispatch") {
            g_config.testDispatch = std::max(0, std::atoi(next().c_str()));
            g_config.testSettings = true;  // (the Game tab and the notice are part of the overlay)
        }
        else if (a == "--test-lexicon") {
            g_config.testLexicon = std::max(0, std::atoi(next().c_str()));
            g_config.testSettings = true;
        }
        else if (a == "--cheat") {
            // NAME[=VALUE][,NAME[=VALUE]...]: built-in toggle and value cheats for this run
            const std::string v = next();
            for (size_t at = 0; at < v.size();) {
                const size_t comma = v.find(',', at);
                const std::string item = v.substr(at, comma == std::string::npos ? std::string::npos : comma - at);
                at = comma == std::string::npos ? v.size() : comma + 1;
                const char* key = nullptr;
                std::string value;
                if (cheats::test_option(item, key, value)) optionSwitches.emplace_back(key, value);
                else log_warn("--cheat: unknown cheat \"%s\"", item.c_str());
            }
        }
        else if (a == "--test-cheat-action") {
            const std::string v = next();
            const size_t colon = v.find(':');
            g_config.testCheatActionFrame = std::max(0, std::atoi(v.c_str()));
            if (colon != std::string::npos) g_config.testCheatActions = v.substr(colon + 1);
        }
        else if (a == "--test-cheats") {
            g_config.testCheats = std::atoi(next().c_str());
            g_config.testSettings = true;
        }
        else if (a == "--window-shot-at") {
            const std::string v = next();
            const size_t colon = v.find(':');
            const bool paused = v[0] == 'P';  // (P12: the 12th paused frame)
            if (paused) g_config.testPausedInput = true;
            if (colon != std::string::npos)
                g_config.windowShotsAt.emplace_back(paused ? static_cast<int>(kPausedFrame) + std::atoi(v.c_str() + 1)
                                                           : std::atoi(v.c_str()),
                                                    v.substr(colon + 1));
        }
    }
    if (g_config.autoExitFrames > 0 && !show) g_config.hidden = true;
    // Scripted, hidden or measuring runs: no settings menu, settings.ini is never written, and the
    // keys added with the menu keep their defaults (--test-settings / --open-settings use them,
    // --aniso, --msaa and --widescreen set one explicitly). The older keys (scale, stretch, deflicker, language,
    // dvd_timing, fullscreen, width, height) apply as before: comparison folders use deflicker=1.
    g_config.automated = g_config.hidden || g_config.autoExitFrames > 0 || !g_config.inputScript.empty() ||
                         g_config.turbo || g_config.shotEvery > 0 || !g_config.screenshotPath.empty() ||
                         !g_config.glyphSheet.empty();
    if (g_config.automated && !g_config.testSettings) settings::use_menu_defaults();
    // automated runs keep the game's own field menu (players get the Extras entry by default):
    // --pause-extras below turns it on; --test-save runs keep the value read (settings.ini round trip)
    if (g_config.automated && !g_config.testSave) g_config.pauseMenuExtras = false;
    // the same for the load recap (--load-recap below turns it on)
    if (g_config.automated && !g_config.testSave) g_config.loadRecap = false;
    // and the chest markers on the minimap (--chest-markers below turns them on)
    if (g_config.automated && !g_config.testSave) g_config.chestMarkers = false;
    // and auto battle (--auto-battle below sets its mode; the C stick still turns it on in battle)
    if (g_config.automated && !g_config.testSave) g_config.autoBattle = 0;
    // and the Challenges window after New Game (--challenge below turns it on)
    if (g_config.automated && !g_config.testSave) g_config.challengeSelect = false;
    if (g_config.automated && !g_config.testSave) g_config.ngplusEnemies = 0;
    // and the title menu's Exit game (--exit-entry)
    if (g_config.automated && !exitEntry) g_config.titleExit = false;
    // and texture packs read in the background (--texture-pack-async below): every run draws the same
    if (g_config.automated && !g_config.testSave) g_config.texturePackAsync = false;
    // and the shader cache file and the warm-up (--shader-cache, --shader-warmup below): test folders stay as
    // they are
    if (g_config.automated && !g_config.testSave) g_config.shaderCache = g_config.shaderWarmup = false;
    // --test-save-all: every key counts as changed, so the exit writes each as it was read (the
    // settings.ini round trip)
    if (testSaveAll) settings::change_all();
    if (aniso > 0) g_config.anisotropy = aniso;
    if (msaa > 0) g_config.msaa = msaa;
    if (widescreen) g_config.widescreen = kWide16x9;
    for (const auto& [key, value] : optionSwitches) {
        if (settings::apply(key, value)) log_info("test switch: %s=%s", key, value.c_str());
        else log_warn("test switch: invalid value \"%s\" for %s", value.c_str(), key);
    }
    if (loadEntrance) g_config.quickLoadPosition = 1;
    if (g_config.hidden) crash_quiet_errors();
    if (!extractImage.empty()) return extract_disc_command(extractImage, extractTo);
    // Controllers: SDL's Wii driver (off by default) for the Wii U Pro Controller; the DolphinBar
    // and original Wii Remotes (057E:0306) stay away from it (it does not work with the DolphinBar
    // and would take them from Dolphin). Every other driver keeps SDL's default. Automated runs
    // (tests: no controller input) keep the drivers of before: no Wii driver and no libusb, so they
    // never claim a GameCube adapter or a Switch 2 Pro Controller (WinUSB allows one program at a
    // time: Dolphin, the game played meanwhile or a parallel test run could not open it).
    if (g_config.automated) {
        SDL_SetHint(SDL_HINT_HIDAPI_LIBUSB, "0");
    } else {
        SDL_SetHint(SDL_HINT_JOYSTICK_HIDAPI_WII, "1");
        SDL_SetHint(SDL_HINT_HIDAPI_IGNORE_DEVICES, "0x057e/0x0306");
    }
    // (--test-pad: a hidden window never has the focus, and SDL drops controller input without it)
    if (!g_config.testPad.empty()) SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");
    // --null-audio: SDL's silent device, which takes the sound at about the real rate (it waits
    // whole milliseconds a period: 441 frames at its 44.1 kHz are 10 ms)
    if (g_config.nullAudio) {
        SDL_SetHint(SDL_HINT_AUDIO_DRIVER, "dummy");
        SDL_SetHint(SDL_HINT_AUDIO_DEVICE_SAMPLE_FRAMES, "441");
    }
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD | SDL_INIT_AUDIO)) {
        std::fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return 1;
    }
    input::init();
    std::string error;
    if (!validate_root(g_config.gameRoot, error)) {
        // automated runs keep the plain error; a player gets the one-time disc image setup
        const bool interactive = !g_config.hidden && g_config.autoExitFrames == 0 && g_config.inputScript.empty();
        if (!interactive) host_fatal("%s", error.c_str());
        log_warn("%s", error.c_str());
        if (!first_run_setup()) {
            log_info("no game data: quit");
            shutdown();
            return 0;
        }
        drop_ui_events();
        if (!validate_root(g_config.gameRoot, error)) host_fatal("%s", error.c_str());
    }
    // --glyph-sheet: the button prompt images of every controller family (default bindings)
    if (!g_config.glyphSheet.empty()) {
        const int rc = glyphs::sheet(g_config.gameRoot, std::filesystem::u8path(g_config.glyphSheet));
        shutdown();
        return rc;
    }
    // the game starts: from here on the main thread presents frames (the setup above did not)
    crash_watch_frames(true);
    if (!dol::load(g_config.gameRoot / "sys" / "main.dol", error)) host_fatal("%s", error.c_str());
    // --list-music: the song ids for music packs, from the game's tables
    if (g_config.listMusic) {
        const int rc = music_pack::list_command(g_config.listMusicFile);
        shutdown();
        return rc;
    }
    if (g_config.listMusicShuffle) {
        const int rc = music_shuffle::list_command(g_config.listMusicShuffle);
        shutdown();
        return rc;
    }
    music_pack::init();
    music_shuffle::init();
    sound_pack::init();
    texture_pack::init();
    if (!g_config.inputScript.empty()) input::load_script(g_config.inputScript);

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    const SDL_WindowFlags windowFlags = SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY |
                                        (g_config.fullscreen ? SDL_WINDOW_FULLSCREEN : 0) |
                                        (g_config.hidden ? SDL_WINDOW_HIDDEN : 0);
    // remember_window's position, if a connected display still shows the top of the window
    // (SDL_GetDisplayForPoint returns the nearest display for a point off every display)
    bool placed = false;
    if (g_config.rememberWindow && g_config.windowX != kNoWindowPos && g_config.windowY != kNoWindowPos) {
        const SDL_Point top{g_config.windowX + g_config.windowWidth / 2, g_config.windowY + 8};
        int count = 0;
        SDL_DisplayID* displays = SDL_GetDisplays(&count);
        for (int i = 0; i < count && !placed; ++i) {
            SDL_Rect r{};
            if (SDL_GetDisplayUsableBounds(displays[i], &r) && SDL_PointInRect(&top, &r)) placed = true;
        }
        SDL_free(displays);
        if (!placed) log_info("window position %d,%d is off every display: centered", g_config.windowX, g_config.windowY);
    }
    if (placed) {
        const SDL_PropertiesID props = SDL_CreateProperties();
        SDL_SetStringProperty(props, SDL_PROP_WINDOW_CREATE_TITLE_STRING, "Mega Man X Command Mission");
        SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_X_NUMBER, g_config.windowX);
        SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_Y_NUMBER, g_config.windowY);
        SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_WIDTH_NUMBER, g_config.windowWidth);
        SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_HEIGHT_NUMBER, g_config.windowHeight);
        SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_FLAGS_NUMBER, static_cast<Sint64>(windowFlags));
        g_window = SDL_CreateWindowWithProperties(props);
        SDL_DestroyProperties(props);
    } else {
        g_window = SDL_CreateWindow("Mega Man X Command Mission", g_config.windowWidth, g_config.windowHeight,
                                    windowFlags);
    }
    if (!g_window) host_fatal("cannot create window: %s", SDL_GetError());
    note_window_rect();
    // (borderless fullscreen comes with the window flag; exclusive needs its display mode)
    if (g_config.fullscreen && g_config.fullscreenMode == 1) apply_display_mode();
    g_context = SDL_GL_CreateContext(g_window);
    if (!g_context) host_fatal("cannot create OpenGL 3.3 context: %s", SDL_GetError());
    SDL_GL_MakeCurrent(g_window, g_context);
    SDL_GL_SetSwapInterval(0);
    if (!gl_load()) host_fatal("OpenGL 3.3 is required");
    {
        // native widescreen: an internal resolution whose wider render targets the graphics card or
        // the memory the menu offers do not allow comes down to one that fits (not written)
        const int scale = std::max(1, g_config.renderScale);
        const int width = host_wide_width(g_config.widescreen, scale);
        int s = scale;
        while (width > 640 && s > 1 && (s > gx_max_scale(width) || gx_target_bytes_w(s, 1, width) > kGxTargetBudget))
            --s;
        if (s != scale) {
            log_warn("internal resolution %dx is not possible in %s: %dx", scale, wide_name(width).c_str(), s);
            g_config.renderScale = s;
        }
        gx_init(g_config.renderScale, width);
    }
    if (g_config.msaa > 1) start_msaa();
    gx_set_display_filter(g_config.deflicker);
    if (g_config.anisotropy > 1) gx_set_anisotropy(g_config.anisotropy);
    gx_set_hd_font(g_config.hdFont);
    gx_warm_shaders(g_config.shaderWarmup, g_config.frameInterpolation);
    if (!g_config.hidden || g_config.nullAudio) audio::init();
    if (!g_config.automated || g_config.testSettings) overlay::init(g_window, g_context);
    gba::init();
    discord_presence::init();
    quicksave::init();
    achievements::init();
    lexicon::init();
    bossrush::init();
    ngplus::init();
    if (!g_config.testNgPlusEnemies.empty()) ngplus_enemies::write_table(g_config.testNgPlusEnemies.c_str());
    randomizer::init();
    cheats::init();
    if (!g_config.testLevelTable.empty()) level_limit::write_table(g_config.testLevelTable.c_str());
    if (!g_config.interpLog.empty()) picture_log::open(g_config.interpLog);
    perf::init(perfLog.c_str(), perfSample.c_str(), perfFrom, perfTo);
    log_info("starting game (data: %s)", utf8(g_config.gameRoot).c_str());
    game_main();
    shutdown();
    return 0;
}
