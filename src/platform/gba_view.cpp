// Where the player sees the GBA radar (gba.h): a small picture in a corner of the game picture
// (drawn into the window after the game picture, under the settings menu, never into the game's
// own picture or its screenshots), or a second, resizable window that shows the GBA screen at a
// whole multiple of its size. Closing that window puts the radar back into the corner; in
// exclusive fullscreen the corner picture stands in for it. Automated runs never open a window:
// there the test switches save the GBA screen and the window's picture as PNG files.
#include "platform/gba.h"

#include "common/log.h"
#include "game/game.h"
#include "platform/gx/gx.h"
#include "platform/gx/gx_present.h"
#include "platform/host.h"
#include "platform/input.h"
#include "platform/overlay.h"
#include "platform/png.h"
#include "platform/settings.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <vector>

namespace gba {
namespace {

constexpr int kHeadless = 3;  // --gba-radar headless: the GBA is connected, nothing is shown

std::vector<u8> g_pixels(static_cast<size_t>(kWidth) * kHeight * 4);
u64 g_pixelsKey = ~0ull;  // what g_pixels show (GBA frame, state)
bool g_inited = false;

SDL_Window* g_win = nullptr;
SDL_Renderer* g_ren = nullptr;
SDL_Texture* g_tex = nullptr;
bool g_winFocused = false;
bool g_winHidden = false;  // hidden for exclusive fullscreen
bool g_winDirty = true;
u64 g_texKey = ~0ull;
bool g_rectChanged = false;  // the window was moved or resized (saved at exit)

int requested_mode() {
    const HostConfig& c = host_config();
    return c.gbaTestMode >= 0 ? c.gbaTestMode : c.gbaRadar;
}

int socket() {
    const HostConfig& c = host_config();
    return std::clamp(c.gbaTestPort > 0 ? c.gbaTestPort : c.gbaPort, 2, 4);
}

// The current screen (rendered once per GBA frame).
const u8* pixels() {
    const u64 key = static_cast<u64>(frame_count()) << 8 | static_cast<u64>(state()) << 1 | (linked() ? 1u : 0u);
    if (key != g_pixelsKey) {
        render(g_pixels.data());
        g_pixelsKey = key;
    }
    return g_pixels.data();
}

// Walking in the field: not in a battle or cut scene, and no menu or message window open (sub-window
// display modes). (The area map is not told apart from walking: the picture stays there.)
bool in_field() { return g_gameMode == 7 && g_dispMode < 2; }

// The corner picture is shown: overlay mode (or window mode without its window), once the GBA
// receives or runs the program; "only in the field" hides it elsewhere, the transfer included
// (that starts in the field menu, which shows its progress itself, and the picture would cover
// the menu's status bar).
bool overlay_shown() {
    const int m = requested_mode();
    const bool corner = m == kModeOverlay || (m == kModeWindow && (!g_win || g_winHidden) && !host_config().automated);
    if (!corner) return false;
    const State s = state();
    if (s != State::kBooting && s != State::kRunning) return false;
    return !host_config().gbaFieldOnly || in_field();
}

// The corner picture in the window (window pixels from the top left) and its size in percent of
// the GBA screen (100 = 1x; 0: no picture to place it in).
struct Placement {
    int x = 0, y = 0, w = 0, h = 0;
    int percent = 0;
};
Placement g_placed;  // where the last window picture put it (overlay_percent)

// The field minimap's panel in the window (window pixels from the top left), when the last frames drew
// it (engine.h minimap_panel): the game's 640x448 screen in the picture's place (gx_present_rect), the
// 640 columns centred in the wide picture and moved to the right edge with the HUD at the edges
// (widescreen_hud edges: the side's width, 16:9: at most 107 of 854, as Placement::shift does).
bool minimap_rect(SDL_Rect& r) {
    s32 m[4];
    if (!minimap_panel(m)) return false;
    int gx = 0, gy = 0, gw = 0, gh = 0;
    gx_present_rect(gx, gy, gw, gh);
    if (gw <= 0 || gh <= 0) return false;
    const double width = gx_ws_on() ? gx_ws_width() : 640.0, off = gx_ws_on() ? gx_ws_off() : 0.0;
    const int hud = gx_ws_on() ? host_config().widescreenHud : 0;
    const double shift = hud == 2 ? std::min(off, (kGxWideWidth - 640) / 2.0) : hud == 1 ? off : 0.0;
    const auto at_x = [&](s32 x) { return gx + static_cast<int>((x + off + shift) * gw / width + 0.5); };
    const auto at_y = [&](s32 y) { return gy + static_cast<int>(y * gh / 448.0 + 0.5); };
    r.x = at_x(m[0]);
    r.y = at_y(m[1]);
    r.w = at_x(m[2]) - r.x;
    r.h = at_y(m[3]) - r.y;
    return r.w > 0 && r.h > 0;
}

// A corner picture that would cover the minimap moves clear of it, with the margin between them:
// up above it (down below it in a top corner), or else beside it, towards the middle; it stays
// inside the area it is placed in (the game picture, or the window with anchor window). When
// neither fits, it stays in its corner.
void avoid_minimap(Placement& p, int corner, int margin, int ax, int ay, int aw, int ah) {
    SDL_Rect m{};
    if (!minimap_rect(m)) return;
    const SDL_Rect r{p.x, p.y, p.w, p.h};
    if (!SDL_HasRectIntersection(&r, &m)) return;
    const int y = (corner & 2) ? m.y - margin - p.h : m.y + m.h + margin;
    if (y >= ay && y + p.h <= ay + ah) {
        p.y = y;
        return;
    }
    const int x = (corner & 1) ? m.x - margin - p.w : m.x + m.w + margin;
    if (x >= ax && x + p.w <= ax + aw) p.x = x;
}

// Its size: the setting (1x to 4x) or automatic (the largest whole multiple up to a quarter of the
// picture height), at most half the picture's width and height but at least 1x. Automatic in the
// window's corner beside a narrower game picture (the bar beside a 4:3 picture in a wide window):
// the largest whole multiple that fits into the bar, else scaled down to the bar's width; a bar
// that would leave less than half size is not used (the picture then reaches into the game's).
Placement place(int windowW, int windowH) {
    const HostConfig& c = host_config();
    int gx = 0, gy = 0, gw = 0, gh = 0;
    gx_present_rect(gx, gy, gw, gh);
    const bool inWindow = c.gbaAnchor != 0;
    const int px = inWindow ? 0 : gx, py = inWindow ? 0 : gy;
    const int pw = inWindow ? windowW : gw, ph = inWindow ? windowH : gh;
    Placement p;
    if (pw <= 0 || ph <= 0) return p;
    int s = c.gbaScale > 0 ? c.gbaScale : std::max(1, ph / 4 / kHeight);
    while (s > 1 && (kWidth * s > pw / 2 || kHeight * s > ph / 2)) --s;
    p.w = kWidth * s;
    p.h = kHeight * s;
    p.percent = 100 * s;
    const int margin = std::max(4, ph / 60);
    int marginX = margin;
    const int corner = std::clamp(c.gbaCorner, 0, 3);
    const int bar = inWindow && gw > 0 ? ((corner & 1) ? windowW - gx - gw : gx) : 0;  // (on the corner's side)
    if (c.gbaScale == 0 && bar >= kWidth) {
        s = std::min(s, bar / kWidth);
        p.w = kWidth * s;
        p.h = kHeight * s;
        p.percent = 100 * s;
        marginX = std::min(margin, (bar - p.w) / 2);
    } else if (c.gbaScale == 0 && bar > 0) {
        const int m = std::min(margin, bar / 20);
        if (bar - 2 * m >= kWidth / 2) {
            marginX = m;
            p.w = bar - 2 * m;
            p.h = p.w * kHeight / kWidth;
            p.percent = p.w * 100 / kWidth;
        }
    }
    p.x = (corner & 1) ? px + pw - p.w - marginX : px + marginX;
    p.y = (corner & 2) ? py + ph - p.h - margin : py + margin;
    avoid_minimap(p, corner, margin, px, py, pw, ph);
    return p;
}

// The GBA screen fitted into w x h: the largest whole multiple, centred (smaller windows: scaled
// down to fit).
SDL_Rect fit(int w, int h) {
    int s = std::min(w / kWidth, h / kHeight);
    SDL_Rect r{};
    if (s >= 1) {
        r.w = kWidth * s;
        r.h = kHeight * s;
    } else if (w * kHeight < h * kWidth) {
        r.w = w;
        r.h = w * kHeight / kWidth;
    } else {
        r.h = h;
        r.w = h * kWidth / kHeight;
    }
    r.x = (w - r.w) / 2;
    r.y = (h - r.h) / 2;
    return r;
}

// ---- the second window

void close_window() {
    if (g_tex) SDL_DestroyTexture(g_tex);
    if (g_ren) SDL_DestroyRenderer(g_ren);
    if (g_win) SDL_DestroyWindow(g_win);
    g_tex = nullptr;
    g_ren = nullptr;
    g_win = nullptr;
    g_winFocused = false;
    g_winHidden = false;
}

void note_window_rect() {
    if (!g_win || (SDL_GetWindowFlags(g_win) & (SDL_WINDOW_MINIMIZED | SDL_WINDOW_MAXIMIZED | SDL_WINDOW_HIDDEN))) return;
    HostConfig& c = host_config();
    int x = 0, y = 0, w = 0, h = 0;
    if (!SDL_GetWindowPosition(g_win, &x, &y) || !SDL_GetWindowSize(g_win, &w, &h) || w <= 0 || h <= 0) return;
    if (x == c.gbaWindowX && y == c.gbaWindowY && w == c.gbaWindowWidth && h == c.gbaWindowHeight) return;
    c.gbaWindowX = x;
    c.gbaWindowY = y;
    c.gbaWindowWidth = w;
    c.gbaWindowHeight = h;
    g_rectChanged = true;
}

void open_window() {
    if (g_win) return;
    HostConfig& c = host_config();
    const int w = std::max(c.gbaWindowWidth, 120), h = std::max(c.gbaWindowHeight, 80);
    // the saved place, if a display still shows the window's top
    bool placed = false;
    if (c.gbaWindowX != kNoWindowPos && c.gbaWindowY != kNoWindowPos) {
        const SDL_Point top{c.gbaWindowX + w / 2, c.gbaWindowY + 8};
        int count = 0;
        SDL_DisplayID* displays = SDL_GetDisplays(&count);
        for (int i = 0; i < count && !placed; ++i) {
            SDL_Rect r{};
            if (SDL_GetDisplayUsableBounds(displays[i], &r) && SDL_PointInRect(&top, &r)) placed = true;
        }
        SDL_free(displays);
    }
    const SDL_PropertiesID props = SDL_CreateProperties();
    SDL_SetStringProperty(props, SDL_PROP_WINDOW_CREATE_TITLE_STRING, "MMXCM_PC - GBA radar");
    SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_WIDTH_NUMBER, w);
    SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_HEIGHT_NUMBER, h);
    if (placed) {
        SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_X_NUMBER, c.gbaWindowX);
        SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_Y_NUMBER, c.gbaWindowY);
    }
    SDL_SetBooleanProperty(props, SDL_PROP_WINDOW_CREATE_RESIZABLE_BOOLEAN, true);
    SDL_SetBooleanProperty(props, SDL_PROP_WINDOW_CREATE_ALWAYS_ON_TOP_BOOLEAN, c.gbaWindowOnTop);
    // (--gba-window-shot in an automated run: the real window, never shown)
    SDL_SetBooleanProperty(props, SDL_PROP_WINDOW_CREATE_HIDDEN_BOOLEAN, c.automated);
    g_win = SDL_CreateWindowWithProperties(props);
    SDL_DestroyProperties(props);
    if (!g_win) {
        log_warn("gba: cannot open the radar window: %s", SDL_GetError());
        return;
    }
    // a renderer of its own that leaves the game's OpenGL context alone (Direct3D, else software)
    for (const char* driver : {"direct3d11", "direct3d12", "direct3d", "software"}) {
        g_ren = SDL_CreateRenderer(g_win, driver);
        if (g_ren) break;
    }
    if (g_ren) g_tex = SDL_CreateTexture(g_ren, SDL_PIXELFORMAT_ABGR8888, SDL_TEXTUREACCESS_STREAMING, kWidth, kHeight);
    if (!g_ren || !g_tex) {
        log_warn("gba: no renderer for the radar window: %s", SDL_GetError());
        close_window();
        return;
    }
    SDL_SetTextureScaleMode(g_tex, SDL_SCALEMODE_NEAREST);
    log_info("gba: radar window %dx%d (%s)", w, h, SDL_GetRendererName(g_ren));
    g_winDirty = true;
    g_texKey = ~0ull;
    // (the game's window keeps the keyboard focus)
    if (SDL_Window* main = host_window(); main && !c.automated) SDL_RaiseWindow(main);
}

// Opens or closes the window for the mode. Automated runs never show one: with --gba-window-shot
// it is opened hidden, so the shot is the window's own picture.
void sync_window() {
    const HostConfig& c = host_config();
    const bool want = requested_mode() == kModeWindow && g_inited && (!c.automated || !c.gbaWindowShot.empty());
    if (want && !g_win) open_window();
    if (!want && g_win) {
        note_window_rect();
        close_window();
    }
}

void save_png(const std::string& path, const u8* rgba, int w, int h) {
    std::error_code ec;
    const std::filesystem::path p = std::filesystem::u8path(path);
    if (p.has_parent_path()) std::filesystem::create_directories(p.parent_path(), ec);
    if (png_write_rgba(p, rgba, w, h)) log_info("gba: %s written", path.c_str());
    else log_warn("gba: cannot write %s", path.c_str());
}

// The radar window's picture at w x h (black around the GBA screen), as the window draws it.
std::vector<u8> window_picture(int w, int h) {
    std::vector<u8> out(static_cast<size_t>(w) * h * 4, 0);
    for (size_t i = 3; i < out.size(); i += 4) out[i] = 255;
    const SDL_Rect r = fit(w, h);
    const u8* src = pixels();
    for (int y = 0; y < r.h; ++y) {
        const int sy = y * kHeight / r.h;
        for (int x = 0; x < r.w; ++x) {
            const int sx = x * kWidth / r.w;
            std::memcpy(&out[(static_cast<size_t>(r.y + y) * w + r.x + x) * 4], &src[(static_cast<size_t>(sy) * kWidth + sx) * 4], 4);
        }
    }
    return out;
}

}  // namespace

Mode mode() {
    const int m = requested_mode();
    return m == kModeWindow ? kModeWindow : (m == kModeOff ? kModeOff : kModeOverlay);
}

void init() {
    HostConfig& c = host_config();
    if (c.gbaTestMode >= 0)
        log_info("gba: test switch: radar %s", c.gbaTestMode == kHeadless ? "headless" : (c.gbaTestMode == kModeWindow ? "window" : (c.gbaTestMode == kModeOverlay ? "overlay" : "off")));
    if (c.automated && requested_mode() == kModeWindow)
        log_info(c.gbaWindowShot.empty() ? "gba: automated run: no radar window (corner picture off)"
                                         : "gba: automated run: the radar window stays hidden (--gba-window-shot)");
    g_inited = true;
    apply_settings();
}

void shutdown() {
    const HostConfig& c = host_config();
    if (!c.gbaShot.empty() && state() != State::kUnplugged) save_png(c.gbaShot, pixels(), kWidth, kHeight);
    if (!c.gbaWindowShot.empty() && state() != State::kUnplugged) {
        bool done = false;
        if (g_ren) {
            // the window's own picture, read back from its renderer
            g_winDirty = true;
            g_winHidden = false;
            present_window();
            g_winDirty = true;
            int w = 0, h = 0;
            SDL_GetCurrentRenderOutputSize(g_ren, &w, &h);
            const SDL_FRect dst = [&] {
                const SDL_Rect r = fit(w, h);
                return SDL_FRect{static_cast<float>(r.x), static_cast<float>(r.y), static_cast<float>(r.w), static_cast<float>(r.h)};
            }();
            SDL_SetRenderDrawColor(g_ren, 0, 0, 0, 255);
            SDL_RenderClear(g_ren);
            SDL_RenderTexture(g_ren, g_tex, nullptr, &dst);
            if (SDL_Surface* shot = SDL_RenderReadPixels(g_ren, nullptr)) {
                if (SDL_Surface* rgba = SDL_ConvertSurface(shot, SDL_PIXELFORMAT_ABGR8888)) {
                    std::vector<u8> out(static_cast<size_t>(rgba->w) * rgba->h * 4);
                    for (int y = 0; y < rgba->h; ++y)
                        std::memcpy(&out[static_cast<size_t>(y) * rgba->w * 4], static_cast<const u8*>(rgba->pixels) + static_cast<size_t>(y) * rgba->pitch,
                                    static_cast<size_t>(rgba->w) * 4);
                    log_info("gba: radar window picture read back (%s, %dx%d)", SDL_GetRendererName(g_ren), rgba->w, rgba->h);
                    save_png(c.gbaWindowShot, out.data(), rgba->w, rgba->h);
                    done = true;
                    SDL_DestroySurface(rgba);
                }
                SDL_DestroySurface(shot);
            }
        }
        if (!done) {
            const int w = std::max(c.gbaWindowWidth, 120), h = std::max(c.gbaWindowHeight, 80);
            save_png(c.gbaWindowShot, window_picture(w, h).data(), w, h);
        }
    }
    note_window_rect();
    if (g_rectChanged && !c.automated)
        for (const char* key : {"gba_window_x", "gba_window_y", "gba_window_width", "gba_window_height"}) settings::changed(key);
    close_window();
}

void apply_settings() {
    link_plug(requested_mode() != kModeOff, socket() - 1);
    sync_window();
    if (g_win) SDL_SetWindowAlwaysOnTop(g_win, host_config().gbaWindowOnTop);
}

u16 keys() { return input::gba_buttons(host_frame_count()); }

void draw_overlay(int windowW, int windowH, unsigned target) {
    g_placed = place(windowW, windowH);
    if (!overlay_shown() || g_placed.w <= 0) return;
    // (a whole multiple keeps the GBA's pixels sharp; scaled down into a bar it is filtered)
    gx_draw_image(pixels(), kWidth, kHeight, g_placed.x, g_placed.y, g_placed.w, g_placed.h, windowW, windowH,
                  host_config().gbaOpacity / 100.0f, g_placed.percent % 100 == 0, target);
}

int overlay_percent() { return g_placed.percent; }

void present_window() {
    sync_window();
    if (!g_win) return;
    // exclusive fullscreen: the corner picture stands in (a second window would take the display)
    const bool hide = host_display_mode() == 2;
    if (hide != g_winHidden) {
        g_winHidden = hide;
        if (hide) {
            SDL_HideWindow(g_win);
        } else {
            SDL_ShowWindow(g_win);
            if (SDL_Window* main = host_window()) SDL_RaiseWindow(main);  // (the game keeps the focus)
        }
        g_winDirty = true;
    }
    if (hide) return;
    const u8* src = pixels();
    if (g_pixelsKey != g_texKey) {
        SDL_UpdateTexture(g_tex, nullptr, src, kWidth * 4);
        g_texKey = g_pixelsKey;
        g_winDirty = true;
    }
    if (!g_winDirty) return;
    g_winDirty = false;
    int w = 0, h = 0;
    SDL_GetCurrentRenderOutputSize(g_ren, &w, &h);
    const SDL_Rect r = fit(w, h);
    const SDL_FRect dst{static_cast<float>(r.x), static_cast<float>(r.y), static_cast<float>(r.w), static_cast<float>(r.h)};
    SDL_SetRenderDrawColor(g_ren, 0, 0, 0, 255);
    SDL_RenderClear(g_ren);
    SDL_RenderTexture(g_ren, g_tex, nullptr, &dst);
    SDL_RenderPresent(g_ren);
}

bool handle_event(const SDL_Event& ev) {
    if (!g_win || ev.type < SDL_EVENT_WINDOW_FIRST || ev.type > SDL_EVENT_WINDOW_LAST) return false;
    if (ev.window.windowID != SDL_GetWindowID(g_win)) return false;
    switch (ev.type) {
    case SDL_EVENT_WINDOW_CLOSE_REQUESTED: {
        // closing the window puts the radar into the corner of the game picture
        note_window_rect();
        close_window();
        HostConfig& c = host_config();
        if (c.gbaTestMode < 0) {
            c.gbaRadar = kModeOverlay;
            settings::changed("gba_radar");
        } else {
            c.gbaTestMode = kModeOverlay;
        }
        overlay::notify("GBA radar: shown in the corner (settings: Gameplay)");
        log_info("gba: radar window closed: corner picture");
        break;
    }
    case SDL_EVENT_WINDOW_FOCUS_GAINED: g_winFocused = true; break;
    case SDL_EVENT_WINDOW_FOCUS_LOST: g_winFocused = false; break;
    case SDL_EVENT_WINDOW_MOVED:
    case SDL_EVENT_WINDOW_RESIZED:
        note_window_rect();
        g_winDirty = true;
        break;
    default: g_winDirty = true; break;
    }
    return true;
}

bool window_focused() { return g_win && g_winFocused; }

const char* status_text() {
    static char text[96];
    switch (state()) {
    case State::kUnplugged: return "Off";
    case State::kWaiting: return "Waiting: choose the Treasure Radar in the field menu";
    case State::kBooting: std::snprintf(text, sizeof(text), "Receiving the radar program: %d %%", boot_percent()); return text;
    case State::kRunning: return linked() ? "Radar on" : "Radar program running, not linked";
    }
    return "";
}

void view_frame() {
    const HostConfig& c = host_config();
    const u32 frame = host_frame_count();
    if (c.gbaConnectFrame >= 0 && frame == static_cast<u32>(c.gbaConnectFrame)) {
        // the field menu's "Treasure Radar" (subwin_main_menu): the radar's start request
        if (g_gbaRequest == 0) {
            g_gbaRequest = 1;
            log_info("gba: test switch: Treasure Radar chosen at frame %u", frame);
        }
    }
    if (c.gbaShotEvery > 0 && frame % static_cast<u32>(c.gbaShotEvery) == 0 && state() != State::kUnplugged) {
        char name[64];
        std::snprintf(name, sizeof(name), "shots/gba_%05u.png", frame);
        save_png(name, pixels(), kWidth, kHeight);
    }
}

}  // namespace gba
