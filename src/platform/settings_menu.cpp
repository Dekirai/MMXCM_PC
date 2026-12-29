// The settings menu (F1 / a controller's Back button): tabs of options over the paused game.
// Options marked (Apply) wait for the Apply button and are carried out between frames by the host
// (a chosen internal resolution also when the menu closes); every other option applies as it is
// changed. Changed keys are saved when the menu closes.
#include "common/log.h"
#include "platform/gx/gx_hdfont.h"
#include "platform/gx/gx_present.h"
#include "platform/cheats.h"
#include "platform/dispatch.h"
#include "platform/host.h"
#include "platform/leave_game.h"
#include "platform/menu_scroll.h"
#include "platform/menu_ui.h"
#include "platform/overlay.h"
#include "platform/settings.h"

#include <SDL3/SDL.h>
#include <imgui.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <span>
#include <string>
#include <vector>

namespace settings_menu {
namespace {

using settings::Apply;
using namespace menu_ui;

bool g_justOpened = false;
int g_tab = 0;
int g_selectTab = -1;
int g_scrollEnd = 0;  // --open-settings: menu frames that scroll the page to its end
int g_scrollTop = 0;  // test actions: menu frames that scroll the page to its top
int g_scrollTextures = 0;  // --test-texture-menu: menu frames that scroll the Graphics tab to its texture packs

// Display mode as the menu shows it: 0 windowed, 1 borderless, 2 exclusive fullscreen. Exclusive
// (and its resolution) waits for Apply, then for "Keep" in the confirmation.
int g_pendingMode = 0;
std::string g_pendingRes;
int g_pendingScale = 2;
int g_pendingMsaa = 1;  // MSAA samples, applied with the internal resolution
int g_seenMode = 0;          // host_display_mode() in the last menu frame (F11 switches it as well)
bool g_confirmOpen = false;  // the "keep this display mode?" confirmation runs
bool g_openConfirm = false;
u64 g_confirmUntil = 0;
struct ModeState {
    bool fullscreen;
    int mode;
    std::string res;
};
ModeState g_previousMode{};
bool g_openResetAll = false;

ModeState current_mode() {
    const HostConfig& c = host_config();
    return {c.fullscreen, c.fullscreenMode, c.fullscreenRes};
}

// Sets the display mode (0 windowed, 1 borderless, 2 exclusive) and lets the host switch it.
void set_mode(const ModeState& m, bool save) {
    HostConfig& c = host_config();
    if (save) {
        if (c.fullscreen != m.fullscreen) settings::changed("fullscreen");
        if (c.fullscreenMode != m.mode) settings::changed("fullscreen_mode");
        if (c.fullscreenRes != m.res) settings::changed("fullscreen_resolution");
    }
    c.fullscreen = m.fullscreen;
    c.fullscreenMode = m.mode;
    c.fullscreenRes = m.res;
    host_request(kRequestDisplayMode);
}

ModeState mode_state(int menuMode, const std::string& res) {
    ModeState m = current_mode();
    m.fullscreen = menuMode != 0;
    if (menuMode != 0) m.mode = menuMode == 2 ? 1 : 0;  // windowed keeps the kind F11 switches to
    if (menuMode == 2) m.res = res;
    return m;
}

bool exclusive_pending() {
    const HostConfig& c = host_config();
    return g_pendingMode == 2 && (host_display_mode() != 2 || g_pendingRes != c.fullscreenRes);
}

bool apply_pending() { return g_pendingScale != gx_scale() || g_pendingMsaa != gx_msaa() || exclusive_pending(); }

// The fullscreen hotkey and Alt+Enter work with the menu open too: the display mode combo follows
// a mode the menu did not set (the menu's own changes set the config and the combo together).
void follow_display_mode() {
    const int mode = host_display_mode();
    if (mode != g_seenMode && !g_confirmOpen) {
        g_pendingMode = mode;
        g_pendingRes = host_config().fullscreenRes;
    }
    g_seenMode = mode;
}

void revert_mode() {
    g_confirmOpen = false;
    set_mode(g_previousMode, false);
    g_pendingMode = host_display_mode();
    g_pendingRes = host_config().fullscreenRes;
    overlay::notify("Display mode reverted");
}

void apply() {
    if (g_pendingScale != gx_scale()) host_request_scale(g_pendingScale);
    if (g_pendingMsaa != gx_msaa()) host_request_msaa(g_pendingMsaa);
    if (exclusive_pending()) {
        g_previousMode = current_mode();
        set_mode(mode_state(2, g_pendingRes), false);
        g_confirmOpen = true;
        g_openConfirm = true;
        g_confirmUntil = SDL_GetTicks() + 15000;
    }
}

std::string mode_text(const SDL_DisplayMode& m) {
    char text[64];
    std::snprintf(text, sizeof(text), "%dx%d@%g", m.w, m.h, std::round(m.refresh_rate * 100.0f) / 100.0f);
    return text;
}

// ---- Graphics

const char* const kGraphicsKeys[] = {"fullscreen", "fullscreen_mode", "fullscreen_resolution", "width", "height",
                                     "vsync", "shader_warmup", "frame_interpolation", "frame_interpolation_rate",
                                     "frame_interpolation_timed_inputs", "scale", "stretch",
                                     "integer_scale", "widescreen", "widescreen_hud", "screen_filter", "brightness",
                                     "gamma", "anisotropy", "hd_font", "msaa", "deflicker", "color_filter",
                                     "color_filter_strength", "menu_scale", "reduce_flashing",
                                     "action_trigger_time"};

void reset_graphics() {
    HostConfig& c = host_config();
    for (const char* key : kGraphicsKeys) {
        // (the internal resolution and MSAA wait for Apply like any change of them)
        if (std::string(key) == "scale" || std::string(key) == "msaa") continue;
        settings::reset(key);
    }
    g_pendingScale = std::atoi(settings::find("scale")->defaultValue);
    g_pendingMsaa = std::atoi(settings::find("msaa")->defaultValue);
    g_pendingMode = host_display_mode();
    g_pendingRes = c.fullscreenRes;
    host_request(kRequestDisplayMode | kRequestWindowSize | kRequestWidescreen);
    gx_set_anisotropy(c.anisotropy);
    gx_set_hd_font(c.hdFont);
    gx_set_display_filter(c.deflicker);
    overlay::menu_scale_changed();
    settings_tabs::reset_texture_pack();
}

void draw_display() {
    HostConfig& c = host_config();
    SDL_Window* window = host_window();
    const SDL_DisplayID display = SDL_GetDisplayForWindow(window);
    if (!begin_options("display")) return;

    const char* modeTip =
        "Windowed, borderless fullscreen (at the desktop resolution) or exclusive fullscreen (switches the "
        "display to the chosen mode). F11 or Alt+Enter switches between the window and fullscreen while playing.";
    row("Display mode", modeTip);
    static const char* const modes[] = {"Windowed", "Borderless fullscreen", "Exclusive fullscreen"};
    int mode = g_pendingMode;
    if (combo("##mode", mode, modes, 3, modeTip)) {
        g_pendingMode = mode;
        if (mode != 2) set_mode(mode_state(mode, c.fullscreenRes), true);
    }
    tag(Apply::OnApply, exclusive_pending());

    if (g_pendingMode == 2) {
        const char* resTip = "The display mode of exclusive fullscreen on the display that shows the window.";
        row("Fullscreen resolution", resTip);
        std::string preview = g_pendingRes.empty() ? "Desktop" : g_pendingRes;
        if (const SDL_DisplayMode* desktop = SDL_GetDesktopDisplayMode(display))
            if (g_pendingRes.empty()) preview = "Desktop (" + mode_text(*desktop) + ")";
        if (ImGui::BeginCombo("##res", preview.c_str())) {
            if (ImGui::Selectable("Desktop", g_pendingRes.empty())) g_pendingRes.clear();
            int count = 0;
            if (SDL_DisplayMode** list = SDL_GetFullscreenDisplayModes(display, &count)) {
                for (int i = 0; i < count; ++i) {
                    const std::string text = mode_text(*list[i]);
                    if (ImGui::Selectable(text.c_str(), text == g_pendingRes)) g_pendingRes = text;
                }
                SDL_free(list);
            }
            ImGui::EndCombo();
        }
        tip(resTip);
        tag(Apply::OnApply, exclusive_pending());
    }

    if (host_display_mode() == 0) {
        const char* sizeTip = "The window size (also the size the next start opens with). The window can be "
                              "resized freely as well.";
        row("Window size", sizeTip);
        // (the picture's shape: 4:3, or native widescreen's; auto: the common 16:9 and ultrawide
        // sizes, the picture follows the window)
        static const int sizes43[][2] = {{640, 480}, {960, 720}, {1280, 960}, {1600, 1200}, {1920, 1440}, {2560, 1920}};
        static const int sizes169[][2] = {{854, 480},   {1280, 720},  {1600, 900},
                                          {1920, 1080}, {2560, 1440}, {3840, 2160}};
        static const int sizes219[][2] = {{1280, 540},  {1720, 720},  {2560, 1080},
                                          {3440, 1440}, {3840, 1600}, {5120, 2160}};
        static const int sizes329[][2] = {{1280, 360},  {1920, 540},  {2560, 720},
                                          {3840, 1080}, {5120, 1440}, {7680, 2160}};
        // (1720 x 720: 21:9 in a window that fits a 1080p display)
        static const int sizesAuto[][2] = {{1280, 720},  {1720, 720},  {1920, 1080}, {2560, 1080},
                                           {3440, 1440}, {3840, 1080}, {5120, 1440}};
        std::span<const int[2]> sizes = sizes43;
        if (c.widescreen == kWide16x9) sizes = sizes169;
        else if (c.widescreen == kWide21x9) sizes = sizes219;
        else if (c.widescreen == kWide32x9) sizes = sizes329;
        else if (c.widescreen == kWideAuto) sizes = sizesAuto;
        int cw = 0, ch = 0;
        SDL_GetWindowSize(window, &cw, &ch);
        SDL_Rect usable{0, 0, 1 << 16, 1 << 16};
        SDL_GetDisplayUsableBounds(display, &usable);
        char preview[64];
        std::snprintf(preview, sizeof(preview), "%d x %d", cw, ch);
        bool preset = false;
        for (const auto& s : sizes) preset = preset || (s[0] == cw && s[1] == ch);
        if (!preset) std::snprintf(preview, sizeof(preview), "Custom (%d x %d)", cw, ch);
        if (ImGui::BeginCombo("##size", preview)) {
            for (const auto& s : sizes) {
                char text[32];
                std::snprintf(text, sizeof(text), "%d x %d", s[0], s[1]);
                const bool fits = s[0] <= usable.w && s[1] <= usable.h;
                if (ImGui::Selectable(text, s[0] == cw && s[1] == ch, fits ? 0 : ImGuiSelectableFlags_Disabled)) {
                    c.windowWidth = s[0];
                    c.windowHeight = s[1];
                    settings::changed("width");
                    settings::changed("height");
                    host_request(kRequestWindowSize);
                }
            }
            ImGui::EndCombo();
        }
        tip(sizeTip);
    }

    const char* vsyncTip = "Waits for the display's refresh before showing a frame (no tearing). The game keeps "
                           "its own 59.94 Hz timing: on a 60 Hz display one frame repeats about every 17 seconds. "
                           "Adaptive does not hold back a late frame (falls back to On if the driver lacks it).";
    row("VSync", vsyncTip);
    static const char* const vsyncs[] = {"Off", "On", "Adaptive"};
    if (combo("##vsync", c.vsync, vsyncs, 3, vsyncTip)) settings::changed("vsync");
    const SDL_DisplayMode* current = SDL_GetCurrentDisplayMode(display);
    if (c.vsync != 0 && current && current->refresh_rate > 0.0f && current->refresh_rate < 59.0f) {
        char text[160];
        std::snprintf(text, sizeof(text),
                      "This display runs at %.2f Hz: with VSync the game runs slower and the sound can crackle.",
                      current->refresh_rate);
        warning_row(text);
    }

    const char* interpTip =
        "In-between pictures for displays faster than 60 Hz (120, 144, 240 Hz): the camera, the characters and "
        "sliding menus move smoothly between two of the game's frames. The game itself keeps its 59.94 frames a "
        "second and reads the controller as before; the picture shows each frame up to one game frame (16.7 ms) "
        "later. Camera cuts, movies and fast-forward show the game's frames as without it.";
    row("Frame interpolation", interpTip);
    static const char* const interpModes[] = {"Off", "On"};
    int interp = c.frameInterpolation ? 1 : 0;
    if (combo("##interp", interp, interpModes, 2, interpTip)) {
        c.frameInterpolation = interp == 1;
        settings::changed("frame_interpolation");
    }
    if (c.frameInterpolation) {
        const float hz = current && current->refresh_rate > 0.0f ? current->refresh_rate : 60.0f;
        const char* rateTip = "The most pictures a second frame interpolation shows. Auto: the display's refresh rate. "
                              "With VSync on it never shows more than the display does, and on a PC that is fast "
                              "enough every refresh gets its own picture; with VSync off a fixed rate "
                              "above the display's tears like any picture without VSync.";
        row("Interpolation rate", rateTip);
        static const int kRates[] = {0, 120, 144, 240};
        char autoText[32], customText[32];
        std::snprintf(autoText, sizeof(autoText), "Auto (%.0f Hz)", hz);
        std::snprintf(customText, sizeof(customText), "%d Hz", c.interpRate);
        int rate = -1;
        for (int i = 0; i < 4; ++i)
            if (kRates[i] == c.interpRate) rate = i;
        // (a rate set in settings.ini that the list does not have shows as a fifth entry)
        const char* rates[] = {autoText, "120 Hz", "144 Hz", "240 Hz", customText};
        const int count = rate < 0 ? 5 : 4;
        if (rate < 0) rate = 4;
        if (combo("##interprate", rate, rates, count, rateTip) && rate < 4) {
            c.interpRate = kRates[rate];
            settings::changed("frame_interpolation_rate");
        }
        const char* timedTip = "Action Triggers and Final Strikes: while their mini game reads your timed presses "
                               "(not the intro before it or the attack after it), Off shows each of the game's "
                               "frames at once, without the latency of the in-between pictures; they resume after "
                               "the presses. On keeps them on there too.";
        row("Action Triggers", timedTip);
        static const char* const timedModes[] = {"Off (newest frame)", "On (interpolated)"};
        int timed = c.interpTimedInputs ? 1 : 0;
        if (combo("##interptimed", timed, timedModes, 2, timedTip)) {
            c.interpTimedInputs = timed == 1;
            settings::changed("frame_interpolation_timed_inputs");
        }
        float shown = c.interpRate > 0 ? static_cast<float>(c.interpRate) : hz;
        if (c.vsync != 0) shown = std::min(shown, hz);
        if (shown < 66.0f) {
            char text[200];
            std::snprintf(text, sizeof(text),
                          "This display runs at %.0f Hz: frame interpolation shows nothing more than the game's own "
                          "frames there (it needs a faster display, or VSync off and a fixed rate).",
                          hz);
            warning_row(text);
        }
    }

    const char* warmTip = "The graphics card's small programs (shaders) are prepared in the background as soon as the "
                          "game starts, so that no picture has to wait for one later. They are kept in "
                          "shader_cache.bin next to MMXCM_PC.exe: the next start has them at once. Off prepares each "
                          "one when it is needed for the first time, which can cause a short stutter.";
    row("Prepare shaders", warmTip);
    if (ImGui::Checkbox("##shaderwarmup", &c.shaderWarmup)) settings::changed("shader_warmup");
    tip(warmTip);
    if (const GxShaderStatus shaders = gx_shader_status(); shaders.total > 0) {
        ImGui::SameLine();
        ImGui::TextDisabled("%d of %d ready", shaders.ready, shaders.total);
    }
    ImGui::EndTable();
}

void draw_picture() {
    HostConfig& c = host_config();
    const GxCaps caps = gx_caps();
    if (!begin_options("picture")) return;

    // (native widescreen applies at once: its wider render targets count for every level below;
    // auto: the width the window's shape asks for at each internal resolution, which is narrower
    // at 7x and 8x in a very wide window, host_wide_width)
    const char* scaleTip = "The resolution the game is drawn at, as a multiple of the console's 640x448 (wider with "
                           "native widescreen: 854x448 in 16:9, 1138x448 in 21:9, 1706x448 in 32:9). Higher is "
                           "sharper and needs more of the graphics card. Changes with the Apply button.";
    row("Internal resolution", scaleTip);
    char preview[64];
    std::snprintf(preview, sizeof(preview), "%dx (%d x %d)", g_pendingScale,
                  host_wide_width(c.widescreen, g_pendingScale) * g_pendingScale, 448 * g_pendingScale);
    if (ImGui::BeginCombo("##scale", preview)) {
        for (int s = 1; s <= 8; ++s) {
            const int w = host_wide_width(c.widescreen, s);
            char text[64];
            std::snprintf(text, sizeof(text), "%dx (%d x %d)%s", s, w * s, 448 * s, s == 1 ? ", original" : "");
            const bool fits = s <= gx_max_scale(w) && gx_target_bytes_w(s, 1, w) <= kGxTargetBudget;
            if (ImGui::Selectable(text, s == g_pendingScale, fits ? 0 : ImGuiSelectableFlags_Disabled)) {
                g_pendingScale = s;
                // (MSAA comes down to what fits next to it; the note under MSAA says so)
                while (g_pendingMsaa > 1 && gx_target_bytes_w(s, g_pendingMsaa, w) > kGxTargetBudget)
                    g_pendingMsaa /= 2;
            }
            if (s == g_pendingScale) ImGui::SetItemDefaultFocus();
        }
        ImGui::EndCombo();
    }
    tip(scaleTip);
    tag(Apply::OnApply, g_pendingScale != gx_scale());

    // the picture's width at the internal resolution chosen (MSAA and the memory line count it)
    const int efbW = host_wide_width(c.widescreen, g_pendingScale);
    const bool wide = efbW > 640;
    char wideName[24] = "";
    std::snprintf(wideName, sizeof(wideName), " in %s", host_wide_shape(efbW).c_str());

    if (caps.maxMsaa >= 2) {
        const char* msaaTip = "Multisample anti-aliasing: smooths the edges of polygons (not the inside of textures "
                              "or cut-out edges such as leaves and fences). Combines with the internal resolution "
                              "and every screen filter; higher levels need more video memory and more of the "
                              "graphics card. Changes with the Apply button.";
        row("Anti-aliasing (MSAA)", msaaTip);
        static const char* const levels[] = {"Off", "2x", "4x", "8x"};
        int index = 0;
        while (index < 3 && (2 << index) <= g_pendingMsaa) ++index;
        if (ImGui::BeginCombo("##msaa", levels[index])) {
            for (int i = 0; i < 4; ++i) {
                const int n = 1 << i;
                const bool supported = n <= caps.maxMsaa,
                           fits = gx_target_bytes_w(g_pendingScale, n, efbW) <= kGxTargetBudget;
                char text[64];
                std::snprintf(text, sizeof(text), "%s%s", levels[i],
                              !supported ? " (not supported)" : !fits ? " (too much video memory)" : "");
                if (ImGui::Selectable(text, n == g_pendingMsaa, supported && fits ? 0 : ImGuiSelectableFlags_Disabled))
                    g_pendingMsaa = n;
                if (n == g_pendingMsaa) ImGui::SetItemDefaultFocus();
            }
            ImGui::EndCombo();
        }
        tip(msaaTip);
        tag(Apply::OnApply, g_pendingMsaa != gx_msaa());
        ImGui::TableNextRow();
        ImGui::TableSetColumnIndex(1);
        ImGui::PushTextWrapPos(0.0f);
        ImGui::TextDisabled("Smooths polygon edges; higher is smoother but slower.");
        ImGui::PopTextWrapPos();
        // the levels the render target budget leaves out at this internal resolution
        int largest = 1;
        while (largest * 2 <= caps.maxMsaa) largest *= 2;
        if (gx_target_bytes_w(g_pendingScale, largest, efbW) > kGxTargetBudget) {
            char text[240];
            std::snprintf(text, sizeof(text),
                          "%dx MSAA would need about %u MB of video memory at %dx internal resolution%s (the limit "
                          "is %u MB): a lower internal resolution%s allows more.",
                          largest, static_cast<unsigned>(gx_target_bytes_w(g_pendingScale, largest, efbW) >> 20),
                          g_pendingScale, wide ? wideName : "", static_cast<unsigned>(kGxTargetBudget >> 20),
                          wide ? " or a narrower picture" : "");
            warning_row(text);
        }
    }
    ImGui::TableNextRow();
    ImGui::TableSetColumnIndex(1);
    ImGui::TextDisabled("About %u MB of video memory",
                        static_cast<unsigned>(gx_target_bytes_w(g_pendingScale, g_pendingMsaa, efbW) >> 20));

    // The picture's shape (4:3 or native widescreen: 16:9, 21:9, 32:9 or the window's) and how it
    // fills the window. Widescreen renders more of the 3D scene at the sides (the same height, Hor+);
    // menus, movies and title cards stay 4:3 in the centre, the HUD too or at the screen edges
    // (widescreen_hud). It switches at once (the render targets change width between frames).
    const char* aspectTip = "4:3 like the console's display, or native widescreen: the 3D scene is drawn wider "
                            "(more at the sides, the same height) while menus and movies stay 4:3 in the centre "
                            "(the HUD as set below). 21:9 fits ultrawide displays (2560 x 1080, 3440 x 1440), 32:9 "
                            "super ultrawide ones (3840 x 1080, 5120 x 1440); Auto follows the shape of the window "
                            "(in fullscreen: the display), from 4:3 up to 32:9 (at 7x and 8x internal resolution "
                            "a very wide window gets a narrower picture, so the render targets fit in 512 MB).";
    row("Aspect ratio", aspectTip);
    {
        static const char* const names[] = {"4:3 (original)", "16:9 widescreen (Hor+)", "21:9 ultrawide (Hor+)",
                                            "32:9 super ultrawide (Hor+)", "Auto (the window's shape)"};
        // auto: the shape the window asks for now, and the narrower one the internal resolution
        // chosen leaves it in a very wide window; the closed field shows only the shape drawn
        // (the long text does not fit it, the open list grows to its entries)
        const int autoFull = host_wide_width(kWideAuto, 1), autoNow = host_wide_width(kWideAuto, g_pendingScale);
        char autoShort[32], autoText[96];
        std::snprintf(autoShort, sizeof(autoShort), "Auto (%s)", host_wide_shape(autoNow).c_str());
        if (autoNow == autoFull)
            std::snprintf(autoText, sizeof(autoText), "Auto (the window's shape: %s)",
                          host_wide_shape(autoFull).c_str());
        else
            std::snprintf(autoText, sizeof(autoText), "Auto (the window's shape: %s, %s at %dx)",
                          host_wide_shape(autoFull).c_str(), host_wide_shape(autoNow).c_str(), g_pendingScale);
        const int mode = std::clamp(c.widescreen, 0, 4);
        // a wider shape needs its wider render targets at the internal resolution in use and the one chosen
        const int scaleNeeded = std::max(gx_scale(), g_pendingScale);
        if (ImGui::BeginCombo("##aspect", mode == kWideAuto ? autoShort : names[mode])) {
            for (int i = 0; i < 5; ++i) {
                const int w = host_wide_width(i, 1);
                // (auto narrows its picture to what fits instead)
                const bool possible = i == mode || i == kWideAuto ||
                                      (scaleNeeded <= gx_max_scale(w) &&
                                       gx_target_bytes_w(scaleNeeded, 1, w) <= kGxTargetBudget);
                char text[144];
                std::snprintf(text, sizeof(text), "%s%s", i == kWideAuto ? autoText : names[i],
                              possible ? "" : " (lower the internal resolution)");
                if (ImGui::Selectable(text, i == mode, possible ? 0 : ImGuiSelectableFlags_Disabled) && i != mode) {
                    settings::changed("widescreen");
                    c.widescreen = i;
                    host_request(kRequestWidescreen);
                    // (MSAA follows the host: without another level chosen and not applied yet, the
                    // one settings.ini asks for as far as it fits next to the new targets, so a level
                    // a wide shape lowered comes back with a narrower one; a chosen one comes down to
                    // what fits)
                    const int width = host_wide_width(i);
                    if (g_pendingMsaa == gx_msaa()) g_pendingMsaa = host_msaa_level(c.msaa, gx_scale(), width);
                    while (g_pendingMsaa > 1 &&
                           gx_target_bytes_w(g_pendingScale, g_pendingMsaa, width) > kGxTargetBudget)
                        g_pendingMsaa /= 2;
                }
                if (i == mode) ImGui::SetItemDefaultFocus();
            }
            ImGui::EndCombo();
        }
    }
    tip(aspectTip);

    // How the picture fills the window: in its shape (as large as fits), stretched, or at a whole
    // multiple of the internal height.
    const char* fitTip = "How the picture fills the window: in its shape (4:3, or the widescreen shape) as large as "
                         "fits, stretched to the whole window, or at a whole multiple of the internal height (even "
                         "scaling of every line; the picture can be smaller than the window).";
    row("Picture scaling", fitTip);
    {
        static const char* const fits[] = {"Keep the shape", "Stretch to the window", "Integer scale"};
        int fit = c.stretch ? 1 : (c.integerScale ? 2 : 0);
        if (combo("##fit", fit, fits, 3, fitTip)) {
            const bool stretch = fit == 1, integer = fit == 2;
            if (c.stretch != stretch) settings::changed("stretch");
            if (c.integerScale != integer) settings::changed("integer_scale");
            c.stretch = stretch;
            c.integerScale = integer;
        }
    }

    // Widescreen only: the HUD in the centred 4:3 picture as on the console, or moved outward with its
    // screen edge so the wider 3D view is framed by it (gx.h gx_ws_hint, engine.h hud_edge). Live.
    const char* hudTip = "Widescreen only. Centred keeps the HUD in the 4:3 middle as on the console. At the "
                         "screen edges moves the battle status panel with the battle menus above it, the turn "
                         "order bar, the command and Final Strike navigators, the area name and the field minimap "
                         "outward to the edges of the wide picture; at the 16:9 edges only as far as the edges of a 16:9 picture in the middle (the "
                         "same in 16:9; in 21:9 and 32:9 the HUD stays nearer the centre of a very wide display). "
                         "Menus, messages, shops, results and cut scenes stay centred either way.";
    row("Widescreen HUD", hudTip);
    static const char* const huds[] = {"Centred (4:3)", "At the screen edges", "At the 16:9 edges"};
    ImGui::BeginDisabled(c.widescreen == kWideOff);
    if (combo("##widescreenhud", c.widescreenHud, huds, 3, hudTip)) settings::changed("widescreen_hud");
    ImGui::EndDisabled();

    const char* filterTip = "How the picture is scaled to the window. Bilinear is smooth, Nearest keeps sharp "
                            "pixel edges, Area averages all covered pixels. For anti-aliasing use Area with an "
                            "internal resolution larger than the window (for example 3x or 4x on a 1080p display).";
    row("Screen filter", filterTip);
    static const char* const filters[] = {"Bilinear", "Nearest (sharp pixels)", "Area (smooth downscaling)"};
    if (combo("##filter", c.screenFilter, filters, 3, filterTip)) settings::changed("screen_filter");

    const char* brightTip = "Brightness of the picture in the window (not in screenshots).";
    row("Brightness", brightTip);
    if (ImGui::SliderInt("##brightness", &c.brightness, 50, 150, "%d %%", ImGuiSliderFlags_AlwaysClamp))
        settings::changed("brightness");
    tip(brightTip);

    const char* gammaTip = "Gamma of the picture in the window (not in screenshots): above 1.00 brightens the dark "
                           "parts, below darkens them.";
    row("Gamma", gammaTip);
    if (step_slider_hundredths("##gamma", c.gamma, 50, 200, 5)) settings::changed("gamma");
    tip(gammaTip);

    if (caps.maxAnisotropy >= 2) {
        const char* afTip = "Sharper textures on surfaces seen at a flat angle (floors, roads). Off is the console's "
                            "filtering.";
        row("Anisotropic filtering", afTip);
        static const char* const levels[] = {"Off", "2x", "4x", "8x", "16x"};
        int count = 1;
        while (count < 5 && (1 << count) <= caps.maxAnisotropy) ++count;
        int index = 0;
        while (index + 1 < count && (1 << (index + 1)) <= c.anisotropy) ++index;
        if (combo("##aniso", index, levels, count, afTip)) {
            c.anisotropy = 1 << index;
            gx_set_anisotropy(c.anisotropy);
            settings::changed("anisotropy");
        }
    }

    std::string fontTip = "The game's own font redrawn at the internal resolution: text stays sharp at 2x and "
                          "above instead of showing the font's large pixels. The letters, their colours, outline, "
                          "sizes and spacing stay the same. Off is the console's font. A texture pack with a font of "
                          "its own wins, unless the third choice puts the HD font over it (from 2x).";
    static const char* const fonts[] = {"Off", "On", "On, over a pack's font"};
    // The pack's font is the one shown: the closed list says so (a line of its own under the row would move the
    // texture pack's rows under the pointer when the pack is switched on or off), and the tooltip in full.
    static const char* const packFonts[] = {"Off (the pack's is shown)", "On (the pack's is shown)",
                                            "On, over a pack's font (2x+)"};
    const bool packFont = hdfont::pack_has_font() && !hdfont::over_pack();
    if (packFont) fontTip += "\n\nThe texture pack in use has a font of its own, and that one is shown now.";
    row("HD font", fontTip.c_str());
    if (combo("##hdfont", c.hdFont, fonts, 3, fontTip.c_str(), packFont ? packFonts[std::clamp(c.hdFont, 0, 2)] : nullptr)) {
        gx_set_hd_font(c.hdFont);
        settings::changed("hd_font");
    }

    const char* flickerTip = "The console's vertical filter on the picture: softer, like on a TV.";
    row("Console display filter", flickerTip);
    if (ImGui::Checkbox("##deflicker", &c.deflicker)) {
        gx_set_display_filter(c.deflicker);
        settings::changed("deflicker");
    }
    tip(flickerTip);
    ImGui::EndTable();
}

// Accessibility (accessibility.h): colour vision filter, menu size, reduced flashing; more time for the
// timed presses of Action Triggers (btl_trigger_time_manual.cpp).
void draw_accessibility() {
    HostConfig& c = host_config();
    if (!begin_options("accessibility")) return;
    const char* filterTip = "Shifts the colours that look alike with a colour vision deficiency into colours "
                            "that can be told apart (daltonize): protanopia (red-blind), deuteranopia "
                            "(green-blind), tritanopia (blue-blind). Only the picture in the window, not "
                            "screenshots or this menu.";
    row("Colour vision filter", filterTip);
    static const char* const filters[] = {"Off", "Protanopia (red)", "Deuteranopia (green)", "Tritanopia (blue)"};
    if (combo("##colorfilter", c.colorFilter, filters, 4, filterTip)) settings::changed("color_filter");

    const char* strengthTip = "How strongly the filter shifts the colours: lower values suit a milder colour "
                              "vision deficiency (protanomaly, deuteranomaly, tritanomaly).";
    row("Filter strength", strengthTip);
    ImGui::BeginDisabled(c.colorFilter == 0);
    if (ImGui::SliderInt("##colorfilterstrength", &c.colorFilterStrength, 10, 100, "%d %%",
                         ImGuiSliderFlags_AlwaysClamp))
        settings::changed("color_filter_strength");
    ImGui::EndDisabled();
    tip(strengthTip);

    const char* scaleTip = "The size of this menu and the other on-screen boxes (frame rate, notices, popups) "
                           "with their text, on top of the display's own scale.";
    row("Menu size", scaleTip);
    static const char* const scales[] = {"100 %", "125 %", "150 %", "175 %", "200 %"};
    int scaleIndex = std::clamp((c.menuScale - 100 + 12) / 25, 0, 4);
    if (combo("##menuscale", scaleIndex, scales, 5, scaleTip)) {
        c.menuScale = 100 + 25 * scaleIndex;
        settings::changed("menu_scale");
        overlay::menu_scale_changed();
    }

    const char* flashTip = "The game's full-screen flashes (white and coloured flashes, fades to white) may brighten "
                           "the picture only slowly, so sudden flashes stay dim, for players sensitive to flashing "
                           "light. Slow fades and white screens that stay reach their full strength; fades to black, "
                           "the battle's dimming and the effects drawn on characters stay as they are.";
    row("Reduced flashing", flashTip);
    if (ImGui::Checkbox("##reduceflashing", &c.reduceFlashing)) settings::changed("reduce_flashing");
    tip(flashTip);

    const char* triggerTip = "More time for the timed presses of Action Triggers and Final Strikes. The clock slows down "
                             "while the game waits for your next press, and Marino's reels turn slower; X's charge and "
                             "Spider's cards have no time limit. The best result stays the original one. The boss rush "
                             "keeps no best times with it on; achievements and challenge badges count as before. Also on "
                             "the field menu's Extras page More options.";
    row("Action Trigger time", triggerTip);
    static const char* const triggerTimes[] = {"Off (original)", "1.5x", "2x"};
    static const int triggerPercents[] = {100, 150, 200};
    int trigger = c.actionTriggerTime >= 200 ? 2 : c.actionTriggerTime >= 150 ? 1 : 0;
    if (combo("##actiontriggertime", trigger, triggerTimes, 3, triggerTip)) {
        c.actionTriggerTime = triggerPercents[trigger];
        settings::changed("action_trigger_time");
    }
    ImGui::EndTable();
}

void draw_graphics() {
    ImGui::SeparatorText("Display");
    draw_display();
    ImGui::SeparatorText("Picture");
    draw_picture();
    ImGui::SeparatorText("Texture packs");
    if (g_scrollTextures > 0) {  // (SetScrollHereY scrolls to the item before it: the section's title)
        ImGui::SetScrollHereY(0.0f);
        --g_scrollTextures;
    }
    settings_tabs::draw_texture_pack();
    ImGui::SeparatorText("Accessibility");
    draw_accessibility();
}

void draw_controls() { controls_menu::draw(); }

struct Tab {
    const char* name;
    void (*draw)();
    void (*reset)();     // Reset tab (nullptr: nothing to reset)
    void (*resetAll)();  // Reset all
};
const Tab kTabs[] = {
    {"Graphics", draw_graphics, reset_graphics, reset_graphics},
    {"Audio", settings_tabs::draw_audio, settings_tabs::reset_audio, settings_tabs::reset_audio},
    // (Reset tab: only the page shown, Keyboard, Gamepad or Hotkeys)
    {"Controls", draw_controls, controls_menu::reset_page, controls_menu::reset},
    {"Gameplay", settings_tabs::draw_gameplay, settings_tabs::reset_gameplay, settings_tabs::reset_gameplay},
    {"Extras", settings_tabs::draw_extras, settings_tabs::reset_extras, settings_tabs::reset_extras},
    // (the running game's state: the Mettaur dispatches)
    {"Game", dispatch::draw_tab, dispatch::reset_settings, dispatch::reset_settings},
    {"Cheats", cheats::draw_tab, cheats::reset, cheats::reset},
    {"About", settings_tabs::draw_about, nullptr, nullptr},
};
constexpr int kTabCount = static_cast<int>(sizeof(kTabs) / sizeof(kTabs[0]));
constexpr int kControlsTab = 2;

void draw_confirm_popup() {
    if (g_openConfirm) {
        ImGui::OpenPopup("Keep display mode?");
        g_openConfirm = false;
    }
    const ImVec2 display = ImGui::GetIO().DisplaySize;
    ImGui::SetNextWindowPos(ImVec2(display.x * 0.5f, display.y * 0.5f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    if (ImGui::BeginPopupModal("Keep display mode?", nullptr,
                               ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings)) {
        const u64 now = SDL_GetTicks();
        const int left = now >= g_confirmUntil ? 0 : static_cast<int>((g_confirmUntil - now + 999) / 1000);
        ImGui::TextUnformatted("Keep this display mode?");
        ImGui::Text("The previous mode comes back in %d s.", left);
        if (ImGui::Button("Keep")) {
            // saved only now
            g_confirmOpen = false;
            settings::changed("fullscreen");
            settings::changed("fullscreen_mode");
            settings::changed("fullscreen_resolution");
            ImGui::CloseCurrentPopup();
        }
        ImGui::SameLine();
        if (ImGui::Button("Revert") || left == 0) {
            revert_mode();
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndPopup();
    } else if (g_confirmOpen) {
        revert_mode();  // the confirmation went away without an answer
    }
}

void draw_reset_popup() {
    if (g_openResetAll) {
        ImGui::OpenPopup("Reset all settings?");
        g_openResetAll = false;
    }
    const ImVec2 display = ImGui::GetIO().DisplaySize;
    ImGui::SetNextWindowPos(ImVec2(display.x * 0.5f, display.y * 0.5f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    if (ImGui::BeginPopupModal("Reset all settings?", nullptr,
                               ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings)) {
        ImGui::TextUnformatted("Every option in this menu goes back to its default.");
        ImGui::TextDisabled("The game data folder (path=) stays as it is. Language and console loading");
        ImGui::TextDisabled("times change the next time you start the game.");
        if (ImGui::Button("Reset all")) {
            for (const Tab& t : kTabs)
                if (t.resetAll) t.resetAll();
            // the internal resolution and MSAA as well, without waiting for Apply
            if (g_pendingScale != gx_scale()) host_request_scale(g_pendingScale);
            if (g_pendingMsaa != gx_msaa()) host_request_msaa(g_pendingMsaa);
            overlay::notify("All settings reset");
            ImGui::CloseCurrentPopup();
        }
        ImGui::SameLine();
        if (ImGui::Button("Cancel")) ImGui::CloseCurrentPopup();
        ImGui::EndPopup();
    }
}

constexpr const char *kApply = "Apply", *kResetTab = "Reset tab", *kResetAll = "Reset all...", *kClose = "Close";

// The footer's buttons in one line, or in two where the last one, Close, would not fit any more (a small window, a
// large menu size): Exit game and Close then have a line of their own.
bool footer_in_two_lines() {
    const ImGuiStyle& style = ImGui::GetStyle();
    float width = -style.ItemSpacing.x;
    for (const char* text : {kApply, kResetTab, kResetAll, leave_game::kButton, kClose})
        width += ImGui::CalcTextSize(text).x + style.FramePadding.x * 2.0f + style.ItemSpacing.x;
    return width > ImGui::GetContentRegionAvail().x;
}

void draw_footer(bool twoLines) {
    ImGui::Separator();
    ImGui::BeginDisabled(!apply_pending());
    if (ImGui::Button(kApply)) apply();
    ImGui::EndDisabled();
    ImGui::SetItemTooltip("Carries out the changes marked (Apply).");
    ImGui::SameLine();
    ImGui::BeginDisabled(kTabs[g_tab].reset == nullptr);
    if (ImGui::Button(kResetTab)) kTabs[g_tab].reset();
    ImGui::EndDisabled();
    ImGui::SetItemTooltip(g_tab == kControlsTab ? "Sets the bindings of the page shown (Keyboard, Gamepad or "
                                                  "Hotkeys) to their defaults."
                                                : "Sets the options of this tab to their defaults.");
    ImGui::SameLine();
    if (ImGui::Button(kResetAll)) g_openResetAll = true;
    if (!twoLines) ImGui::SameLine();
    leave_game::draw_button();
    const float closeWidth = ImGui::CalcTextSize(kClose).x + ImGui::GetStyle().FramePadding.x * 2.0f;
    ImGui::SameLine();
    // (the controller's buttons, between the two)
    const float gap = ImGui::GetStyle().ItemSpacing.x, space = ImGui::GetContentRegionAvail().x - closeWidth;
    if (const std::string help = menu_scroll::help(space - 2.0f * gap); !help.empty()) {
        const float x = ImGui::GetCursorPosX() + (space - ImGui::CalcTextSize(help.c_str()).x) * 0.5f;
        ImGui::SetCursorPosX(x);
        ImGui::AlignTextToFramePadding();
        ImGui::TextDisabled("%s", help.c_str());
        ImGui::SameLine();
    }
    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + std::max(0.0f, ImGui::GetContentRegionAvail().x - closeWidth));
    if (ImGui::Button(kClose)) overlay::request_close();
    ImGui::SetItemTooltip("F1, Esc or the controller's Back button close the menu too. Changes are saved.");
}

}  // namespace

void opened() {
    g_justOpened = true;
    g_pendingScale = gx_scale();
    g_pendingMsaa = gx_msaa();
    g_pendingMode = host_display_mode();
    g_seenMode = g_pendingMode;
    g_pendingRes = host_config().fullscreenRes;
    g_confirmOpen = false;
    g_openConfirm = false;
    g_openResetAll = false;
    controls_menu::opened();
}

void closed() {
    // an unanswered display mode confirmation reverts; a chosen internal resolution or MSAA level is carried out
    // (between frames, as with Apply); exclusive fullscreen needs Apply and its confirmation
    if (g_confirmOpen) revert_mode();
    if (g_pendingScale != gx_scale()) host_request_scale(g_pendingScale);
    if (g_pendingMsaa != gx_msaa()) host_request_msaa(g_pendingMsaa);
    if (exclusive_pending()) overlay::notify("Exclusive fullscreen was not applied");
    controls_menu::closed();
    leave_game::menu_closed();
    settings_tabs::closed();  // (an unanswered Load confirmation does not come back by itself)
}

bool confirm_open() { return g_confirmOpen; }

void test_action(const char* action) {
    // "<tab>_end": the tab scrolled to its end; "gameplay_gba": to the GBA radar's section;
    // "graphics_textures": to the texture pack section; a plain tab name: its top (a page keeps its
    // scroll otherwise)
    std::string name = action;
    const bool end = name.size() > 4 && name.compare(name.size() - 4, 4, "_end") == 0;
    if (end) name.resize(name.size() - 4);
    if (name == "gameplay_gba") {
        name = "gameplay";
        settings_tabs::scroll_to_gba();
    }
    if (name == "graphics_textures") {
        name = "graphics";
        g_scrollTextures = 4;
    }
    if (name == "extras" && !end) settings_tabs::scroll_extras(5);  // (the page keeps its scroll otherwise)
    if (name == "extras_stats" || name == "extras_rush" || name == "extras_list" || name == "extras_bosses" ||
        name == "extras_fm" || name == "extras_lexicon" || name == "extras_lexicon_details" || name == "extras_ngplus" ||
        name == "extras_randomizer") {
        settings_tabs::scroll_extras(name == "extras_stats"            ? 0
                                     : name == "extras_rush"           ? 1
                                     : name == "extras_list"           ? 2
                                     : name == "extras_bosses"         ? 3
                                     : name == "extras_lexicon"        ? 6
                                     : name == "extras_lexicon_details" ? 7
                                     : name == "extras_ngplus"          ? 8
                                     : name == "extras_randomizer"      ? 9
                                                                       : 4);
        name = "extras";
    }
    if (name == "cheats_mid") {
        cheats::test_scroll(0.45f);
        name = "cheats";
    }
    for (int i = 0; i < kTabCount; ++i)
        if (i != kControlsTab && SDL_strcasecmp(name.c_str(), kTabs[i].name) == 0) {
            g_selectTab = i;
            g_scrollEnd = end ? 4 : 0;
            g_scrollTop = name == action ? 2 : 0;
            return;
        }
    g_selectTab = kControlsTab;
    controls_menu::test_action(action);
}

void draw(float dpi) {
    menu_ui::dpi = dpi;
    follow_display_mode();
    const ImGuiIO& io = ImGui::GetIO();
    const ImVec2 size(std::min(760.0f * dpi, io.DisplaySize.x * 0.92f), std::min(600.0f * dpi, io.DisplaySize.y * 0.92f));
    ImGui::SetNextWindowPos(ImVec2(io.DisplaySize.x * 0.5f, io.DisplaySize.y * 0.5f), ImGuiCond_Always,
                            ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSize(size, ImGuiCond_Always);
    if (g_justOpened) ImGui::SetNextWindowFocus();
    g_justOpened = false;
    const ImGuiWindowFlags flags = ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse |
                                   ImGuiWindowFlags_NoSavedSettings;
    if (ImGui::Begin("Settings###settings", nullptr, flags)) {
        // LB / RB or Ctrl+Tab switch tabs
        if (kTabCount > 1 && !ImGui::IsPopupOpen("", ImGuiPopupFlags_AnyPopup)) {
            const bool ctrlTab = io.KeyCtrl && ImGui::IsKeyPressed(ImGuiKey_Tab);
            if (ImGui::IsKeyPressed(ImGuiKey_GamepadL1, false) || (ctrlTab && io.KeyShift))
                g_selectTab = (g_tab + kTabCount - 1) % kTabCount;
            else if (ImGui::IsKeyPressed(ImGuiKey_GamepadR1, false) || ctrlTab)
                g_selectTab = (g_tab + 1) % kTabCount;
        }
        const bool twoLines = footer_in_two_lines();
        const float footer = ImGui::GetFrameHeightWithSpacing() * (twoLines ? 2.0f : 1.0f) +
                             ImGui::GetStyle().ItemSpacing.y + std::max(1.0f, ImGui::GetStyle().SeparatorSize);
        if (ImGui::BeginTabBar("##tabs")) {
            for (int i = 0; i < kTabCount; ++i) {
                const ImGuiTabItemFlags tabFlags = g_selectTab == i ? ImGuiTabItemFlags_SetSelected : 0;
                if (ImGui::BeginTabItem(kTabs[i].name, nullptr, tabFlags)) {
                    g_tab = i;
                    if (ImGui::BeginChild("##page", ImVec2(0.0f, -footer), ImGuiChildFlags_NavFlattened)) {
                        menu_scroll::page(kTabs[i].name);
                        kTabs[i].draw();
                        // (--open-settings: the scroll target applies over the next frames)
                        if (g_scrollEnd > 0 && g_selectTab < 0) {
                            ImGui::SetScrollY(ImGui::GetScrollMaxY());
                            --g_scrollEnd;
                        }
                        if (g_scrollTop > 0 && g_selectTab < 0) {
                            ImGui::SetScrollY(0.0f);
                            --g_scrollTop;
                        }
                    }
                    ImGui::EndChild();
                    ImGui::EndTabItem();
                }
            }
            ImGui::EndTabBar();
        }
        g_selectTab = -1;
        draw_footer(twoLines);
        draw_confirm_popup();
        draw_reset_popup();
        leave_game::draw_popup();
    }
    ImGui::End();
}

}  // namespace settings_menu
