// Dear ImGui overlay: lifecycle, input routing, frame rate display and notifications. The menu
// itself is in settings_menu.cpp.
#include "platform/overlay.h"

#include "common/log.h"
#include "platform/achievements.h"
#include "platform/bossrush.h"
#include "platform/gl.h"
#include "platform/gx/gx_present.h"
#include "platform/host.h"
#include "platform/menu_scroll.h"
#include "platform/photo_mode.h"
#include "platform/settings.h"

#include <SDL3/SDL.h>
#include <imgui.h>
#include <imgui_impl_opengl3.h>
#include <imgui_impl_sdl3.h>
#include <imgui_internal.h>

#include <algorithm>
#include <cstdarg>
#include <cstdio>
#include <string>
#include <vector>

namespace overlay {
namespace {

constexpr float kFontSize = 18.0f;
constexpr u64 kToastMs = 2500;
constexpr u64 kHintMs = 6000;

SDL_Window* g_window = nullptr;
bool g_enabled = false;
bool g_menuOpen = false;
bool g_closeRequested = false;
bool g_built = false;       // frame() built draw data for this present
bool g_couldClose = false;  // the last menu frame had no open popup or active item: Escape / B close
bool g_padTakesCancel = false;  // ... but B left something of the page there (menu_scroll.h), Escape did not
float g_display = 1.0f;  // the window's display scale
float g_dpi = 1.0f;      // the overlay's scale: the display's times menu_scale
bool g_rescale = false;  // menu_scale changed: the style follows before the next frame
void (*g_dialogDraw)(float) = nullptr;  // open_dialog: a window of its own instead of the settings menu
void (*g_dialogClosed)() = nullptr;

struct Toast {
    std::string text;
    u64 until;  // SDL_GetTicks
    bool hint;
};
std::vector<Toast> g_toasts;

// frame rate display: averaged over half a second of game frames
u64 g_lastFrame = 0, g_accum = 0;
int g_accumFrames = 0;
float g_fps = 0.0f, g_frameMs = 0.0f;
// frame interpolation: its pictures shown in the same half second (0: none, not shown)
int g_accumPresents = 0;
float g_shownFps = 0.0f;

void apply_style() {
    ImGuiStyle& style = ImGui::GetStyle();
    style = ImGuiStyle();
    ImGui::StyleColorsDark(&style);
    style.WindowRounding = 6.0f;
    style.ChildRounding = 4.0f;
    style.FrameRounding = 4.0f;
    style.PopupRounding = 4.0f;
    style.GrabRounding = 4.0f;
    style.TabRounding = 4.0f;
    style.WindowPadding = ImVec2(14.0f, 12.0f);
    style.FramePadding = ImVec2(8.0f, 5.0f);
    style.ItemSpacing = ImVec2(10.0f, 8.0f);
    style.Colors[ImGuiCol_WindowBg].w = 0.96f;
    style.ScaleAllSizes(g_dpi);
    style.FontSizeBase = kFontSize;
    style.FontScaleDpi = g_dpi;
}

void add_toast(const char* text, u64 ms, bool hint) {
    if (g_toasts.size() >= 4) g_toasts.erase(g_toasts.begin());
    g_toasts.push_back({text, SDL_GetTicks() + ms, hint});
}

// The lower edges of the frame rate display and the fast-forward mark this frame (0: not shown).
float g_osdLeft = 0.0f, g_osdRight = 0.0f;

float window_bottom() { return ImGui::GetWindowPos().y + ImGui::GetWindowSize().y; }

void draw_fps() {
    if (!host_config().showFps || g_fps <= 0.0f) return;
    const float pad = 10.0f * g_dpi;
    ImGui::SetNextWindowPos(ImVec2(pad, pad));
    ImGui::SetNextWindowBgAlpha(0.55f);
    const ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoInputs |
                                   ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings |
                                   ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoNav;
    if (ImGui::Begin("##fps", nullptr, flags)) {
        if (g_shownFps > 0.0f)
            ImGui::Text("%.1f FPS \xC2\xB7 %.1f ms \xC2\xB7 %.0f %% \xC2\xB7 %.0f shown", g_fps, g_frameMs,
                        g_fps / 59.94f * 100.0f, g_shownFps);
        else
            ImGui::Text("%.1f FPS \xC2\xB7 %.1f ms \xC2\xB7 %.0f %%", g_fps, g_frameMs, g_fps / 59.94f * 100.0f);
    }
    g_osdLeft = window_bottom();
    ImGui::End();
}

void draw_toasts(u64 now) {
    if (g_toasts.empty()) return;
    const float pad = 12.0f * g_dpi;
    const ImVec2 display = ImGui::GetIO().DisplaySize;
    ImGui::SetNextWindowPos(ImVec2(pad, display.y - pad), ImGuiCond_Always, ImVec2(0.0f, 1.0f));
    ImGui::SetNextWindowBgAlpha(0.7f);
    const ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoInputs |
                                   ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings |
                                   ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoNav;
    if (ImGui::Begin("##toasts", nullptr, flags)) {
        for (const Toast& t : g_toasts) {
            // fade out during the last 400 ms
            const float alpha = std::min(1.0f, static_cast<float>(t.until - now) / 400.0f);
            ImVec4 color = ImGui::GetStyleColorVec4(ImGuiCol_Text);
            color.w *= alpha;
            ImGui::TextColored(color, "%s", t.text.c_str());
        }
    }
    ImGui::End();
}

constexpr ImGuiWindowFlags kOsdFlags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoInputs |
                                       ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings |
                                       ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoNav;

// "Paused" at the top centre (pause key, window in the background) and the fast-forward mark at
// the top right.
void draw_status() {
    const ImVec2 display = ImGui::GetIO().DisplaySize;
    const float pad = 12.0f * g_dpi;
    const HostPause pause = host_player_pause();
    if (pause != kNotPaused && !g_menuOpen) {
        ImGui::SetNextWindowPos(ImVec2(display.x * 0.5f, pad), ImGuiCond_Always, ImVec2(0.5f, 0.0f));
        ImGui::SetNextWindowBgAlpha(0.75f);
        if (ImGui::Begin("##paused", nullptr, kOsdFlags)) {
            ImGui::TextUnformatted("Paused");
            if (pause == kPausedByKey) {
                const input::Bindings& b = host_config().controls;
                const u16 key = b.hotkeys[input::kHotkeyPause][0];
                const input::Profile profile = input::active_profile();
                const std::string button = input::source_label(b.profiles[profile].hotkeys[input::kHotkeyPause], profile);
                std::string keys = key ? input::key_label(key) : std::string();
                if (!button.empty()) keys += (keys.empty() ? "" : " or ") + button;
                if (!keys.empty()) ImGui::TextDisabled("Press %s to continue", keys.c_str());
            } else {
                ImGui::TextDisabled("The game continues when its window is in front");
            }
        }
        ImGui::End();
    }
    if (host_fast_forward() && host_config().notifications) {
        ImGui::SetNextWindowPos(ImVec2(display.x - pad, pad), ImGuiCond_Always, ImVec2(1.0f, 0.0f));
        ImGui::SetNextWindowBgAlpha(0.55f);
        if (ImGui::Begin("##fastforward", nullptr, kOsdFlags)) {
            const int speed = host_config().ffSpeed;
            if (speed >= 2) ImGui::Text("\xC2\xBB Fast-forward %dx", speed);
            else ImGui::TextUnformatted("\xC2\xBB Fast-forward");
        }
        g_osdRight = window_bottom();
        ImGui::End();
    }
}

}  // namespace

bool init(SDL_Window* window, void* glContext) {
    if (g_enabled) return true;
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.IniFilename = nullptr;  // no imgui.ini: everything lives in settings.ini
    io.LogFilename = nullptr;
    // the menu is closed: no mouse or navigation input, the cursor stays as the game had it
    io.ConfigFlags |= ImGuiConfigFlags_NoMouse | ImGuiConfigFlags_NoMouseCursorChange;
    // Ctrl+Tab switches the menu's tabs instead of ImGui's window switcher
    GImGui->ConfigNavWindowingKeyNext = 0;
    GImGui->ConfigNavWindowingKeyPrev = 0;
    if (!ImGui_ImplSDL3_InitForOpenGL(window, glContext)) {
        log_warn("overlay: SDL backend failed, no settings menu");
        ImGui::DestroyContext();
        return false;
    }
    if (!ImGui_ImplOpenGL3_Init("#version 330")) {
        log_warn("overlay: OpenGL backend failed, no settings menu");
        ImGui_ImplSDL3_Shutdown();
        ImGui::DestroyContext();
        return false;
    }
    ImGui_ImplSDL3_SetGamepadMode(ImGui_ImplSDL3_GamepadMode_AutoAll);
    ImFontConfig font;
    font.SizePixels = kFontSize;
    io.Fonts->AddFontDefaultVector(&font);
    g_window = window;
    g_display = SDL_GetWindowDisplayScale(window);
    if (g_display <= 0.0f) g_display = 1.0f;
    g_dpi = g_display * std::clamp(host_config().menuScale, 100, 200) / 100.0f;
    apply_style();
    g_enabled = true;
    if (host_config().menuHint)
        add_toast("Press F1 (or Back on a controller, Z + Start on a GameCube controller) for settings", kHintMs, true);
    log_info("overlay: enabled (Dear ImGui %s, display scale %.2f, menu scale %d %%)", IMGUI_VERSION, g_display,
             host_config().menuScale);
    return true;
}

void shutdown() {
    if (!g_enabled) return;
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();
    g_enabled = false;
    g_menuOpen = false;
}

bool enabled() { return g_enabled; }

bool handle_event(const SDL_Event& ev) {
    if (!g_enabled) return false;
    switch (ev.type) {
    case SDL_EVENT_GAMEPAD_ADDED:
    case SDL_EVENT_GAMEPAD_REMOVED:
        ImGui_ImplSDL3_ProcessEvent(&ev);  // the backend's controller list (menu navigation)
        return false;
    default: break;
    }
    if (!g_menuOpen) return false;
    switch (ev.type) {
    case SDL_EVENT_KEY_DOWN:
    case SDL_EVENT_KEY_UP:
    case SDL_EVENT_TEXT_INPUT:
    case SDL_EVENT_MOUSE_MOTION:
    case SDL_EVENT_MOUSE_WHEEL:
    case SDL_EVENT_MOUSE_BUTTON_DOWN:
    case SDL_EVENT_MOUSE_BUTTON_UP: ImGui_ImplSDL3_ProcessEvent(&ev); return true;
    case SDL_EVENT_WINDOW_MOUSE_ENTER:
    case SDL_EVENT_WINDOW_MOUSE_LEAVE:
    case SDL_EVENT_WINDOW_FOCUS_GAINED:
    case SDL_EVENT_WINDOW_FOCUS_LOST: ImGui_ImplSDL3_ProcessEvent(&ev); return false;
    default: return false;
    }
}

bool capture_event(const SDL_Event& ev) {
    if (!g_enabled || !g_menuOpen) return false;
    return controls_menu::capture_event(ev);
}

void display_scale_changed() {
    if (!g_enabled) return;
    const float dpi = SDL_GetWindowDisplayScale(g_window);
    if (dpi <= 0.0f || dpi == g_display) return;
    g_display = dpi;
    g_dpi = g_display * std::clamp(host_config().menuScale, 100, 200) / 100.0f;
    apply_style();
}

bool menu_open() { return g_menuOpen; }

void menu_scale_changed() { g_rescale = true; }

void open_menu() {
    if (!g_enabled || g_menuOpen) return;
    g_menuOpen = true;
    g_couldClose = g_padTakesCancel = false;
    g_closeRequested = false;
    menu_scroll::opened();
    ImGuiIO& io = ImGui::GetIO();
    // events were not passed on while the menu was closed: start from a clean input state
    io.ClearEventsQueue();
    io.ClearInputKeys();
    io.ClearInputMouse();
    io.ConfigFlags &= ~(ImGuiConfigFlags_NoMouse | ImGuiConfigFlags_NoMouseCursorChange);
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard | ImGuiConfigFlags_NavEnableGamepad;
    float x = 0.0f, y = 0.0f;
    SDL_GetMouseState(&x, &y);
    io.AddMousePosEvent(x, y);
    if (g_dialogDraw) {
        controls_menu::wait_for_release();
        log_info("dialog opened");
        return;
    }
    HostConfig& c = host_config();
    if (c.menuHint) {
        c.menuHint = false;
        settings::changed("menu_hint");
        g_toasts.erase(std::remove_if(g_toasts.begin(), g_toasts.end(), [](const Toast& t) { return t.hint; }),
                       g_toasts.end());
    }
    settings_menu::opened();
    log_info("settings menu opened");
}

void close_menu() {
    if (!g_menuOpen) return;
    g_menuOpen = false;
    g_closeRequested = false;
    void (*dialogClosed)() = g_dialogClosed;
    const bool dialog = g_dialogDraw != nullptr;
    g_dialogDraw = nullptr;
    g_dialogClosed = nullptr;
    if (!dialog) settings_menu::closed();
    else controls_menu::closed();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NoMouse | ImGuiConfigFlags_NoMouseCursorChange;
    io.ConfigFlags &= ~(ImGuiConfigFlags_NavEnableKeyboard | ImGuiConfigFlags_NavEnableGamepad);
    io.ClearInputKeys();
    io.ClearInputMouse();
    // the key or button that closed the menu must not reach the game
    host_mask_held_inputs();
    g_lastFrame = 0;  // the pause is no frame time
    if (dialog) {
        log_info("dialog closed");
        if (dialogClosed) dialogClosed();
        return;
    }
    std::string error;
    if (!settings::save(error)) {
        log_warn("%s", error.c_str());
        notify("Could not save settings.ini: %s", error.c_str());
    }
    log_info("settings menu closed");
}

void toggle_menu() {
    if (g_menuOpen) close_menu();
    else open_menu();
}

void open_dialog(void (*draw)(float dpi), void (*closed)()) {
    if (!g_enabled || g_menuOpen || !draw) return;
    g_dialogDraw = draw;
    g_dialogClosed = closed;
    open_menu();
}

void request_close() { g_closeRequested = true; }

bool cancel_pressed() {
    // (B is the east button; on a GameCube controller the west one)
    const bool gamecubeB =
        input::active_family() == input::Family::kGameCube && ImGui::IsKeyPressed(ImGuiKey_GamepadFaceLeft, false);
    return ImGui::IsKeyPressed(ImGuiKey_Escape, false) || ImGui::IsKeyPressed(ImGuiKey_GamepadFaceRight, false) ||
           gamecubeB;
}

bool paused() { return g_menuOpen; }

void note_frame() {
    if (!g_enabled) return;
    const u64 now = SDL_GetPerformanceCounter(), freq = SDL_GetPerformanceFrequency();
    if (g_lastFrame) {
        g_accum += now - g_lastFrame;
        ++g_accumFrames;
        if (g_accum >= freq / 2) {
            const double seconds = static_cast<double>(g_accum) / static_cast<double>(freq);
            g_fps = static_cast<float>(g_accumFrames / seconds);
            g_frameMs = static_cast<float>(seconds * 1000.0 / g_accumFrames);
            g_shownFps = static_cast<float>(g_accumPresents / seconds);
            g_accum = 0;
            g_accumFrames = 0;
            g_accumPresents = 0;
        }
    }
    g_lastFrame = now;
}

void note_present() { ++g_accumPresents; }

void frame() {
    g_built = false;
    if (!g_enabled) return;
    const u64 now = SDL_GetTicks();
    g_toasts.erase(std::remove_if(g_toasts.begin(), g_toasts.end(), [&](const Toast& t) { return t.until <= now; }),
                   g_toasts.end());
    const bool status = host_player_pause() != kNotPaused || (host_fast_forward() && host_config().notifications);
    const bool extra = achievements::popup_visible() || bossrush::hud_visible();
    // photo mode: its help panel; the frame rate, the status, popups and notifications only with the HUD
    const bool photo = photo_mode::active();
    const bool osd = !photo || photo_mode::hud_shown();
    if (!g_menuOpen && !photo_mode::panel_visible() &&
        (!osd || (!host_config().showFps && g_toasts.empty() && !status && !extra)))
        return;
    if (g_menuOpen) controls_menu::before_frame();
    if (g_rescale) {  // (between two ImGui frames)
        g_rescale = false;
        g_dpi = g_display * std::clamp(host_config().menuScale, 100, 200) / 100.0f;
        apply_style();
    }
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    // (--test-menu-pad: a fixed frame rate, so a slow or fast run measures the same speeds)
    if (g_menuOpen && host_config().testMenuFps > 0) ImGui::GetIO().DeltaTime = 1.0f / static_cast<float>(host_config().testMenuFps);
    if (g_menuOpen) menu_scroll::before_new_frame();
    ImGui::NewFrame();
    if (g_menuOpen) {
        // Escape or the controller's B button closes the menu unless they close a popup or leave a
        // widget (the state of the last frame: ImGui handles both while starting this one)
        if (g_couldClose && cancel_pressed() && (!g_padTakesCancel || ImGui::IsKeyPressed(ImGuiKey_Escape, false)))
            g_closeRequested = true;
        menu_scroll::after_new_frame();
        const ImVec2 display = ImGui::GetIO().DisplaySize;
        ImGui::GetBackgroundDrawList()->AddRectFilled(ImVec2(0, 0), display, IM_COL32(0, 0, 0, 110));
        if (g_dialogDraw) g_dialogDraw(g_dpi);
        else settings_menu::draw(g_dpi);
        g_couldClose = !ImGui::IsAnyItemActive() && !ImGui::IsPopupOpen("", ImGuiPopupFlags_AnyPopup);
        g_padTakesCancel = menu_scroll::takes_cancel();
    }
    g_osdLeft = g_osdRight = 0.0f;
    if (osd) {
        draw_fps();
        if (!photo) draw_status();
        if (bossrush::hud_visible()) bossrush::draw_hud(g_dpi);
        if (achievements::popup_visible()) achievements::draw_popup(g_dpi);
        draw_toasts(now);
    }
    if (photo && !g_menuOpen) photo_mode::draw_panel(g_dpi);
    ImGui::Render();
    g_built = true;
    if (g_menuOpen && host_config().testMenuPad >= 0) menu_scroll::test_row();
    if (g_closeRequested) close_menu();
}

void render(unsigned target) {
    if (!g_built) return;
    gl.BindFramebuffer(GL_FRAMEBUFFER, target);
    // the backend saves and restores most state, but not the logic op a GX draw can leave on
    glDisable(GL_COLOR_LOGIC_OP);
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    gx_rebind();
}

void notify(const char* fmt, ...) {
    if (!g_enabled || !host_config().notifications) return;
    char text[512];
    va_list args;
    va_start(args, fmt);
    std::vsnprintf(text, sizeof(text), fmt, args);
    va_end(args);
    add_toast(text, kToastMs, false);
}

void notice(unsigned ms, const char* fmt, ...) {
    if (!g_enabled) return;
    char text[512];
    va_list args;
    va_start(args, fmt);
    std::vsnprintf(text, sizeof(text), fmt, args);
    va_end(args);
    add_toast(text, ms, false);
}

float osd_bottom_left() { return g_osdLeft; }
float osd_bottom_right() { return g_osdRight; }

}  // namespace overlay
