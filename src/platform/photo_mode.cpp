// Photo mode (photo_mode.h): the free camera, its inputs, the help panel and the --test-photo script.
// The picture itself is gx_photo_render's (gx_interp.cpp).
#include "platform/photo_mode.h"

#include "common/log.h"
#include "platform/gx/gx_present.h"
#include "platform/host.h"
#include "platform/input.h"
#include "platform/overlay.h"

#include <SDL3/SDL.h>
#include <imgui.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

namespace photo_mode {
namespace {

constexpr int kArmFrames = 8;          // game frames photo mode waits for the record at most
constexpr f32 kMoveUnits = 400.0f;     // world units a second at photo_move_speed 100 (a room is about 1500)
// Shift or the left stick's click held: so many times as fast at once, and more while the camera moves on, up to
// kFastest after kFastSeconds (a short push still places it, a long way does not take long)
constexpr f32 kFast = 6.0f, kFastest = 10.0f, kFastSeconds = 1.0f;
constexpr f32 kMouseDegrees = 0.15f;   // per mouse pixel at photo_look_speed 100
constexpr f32 kStickDegrees = 90.0f;   // a second, a stick at full tilt
constexpr f32 kKeyDegrees = 60.0f;     // a second, the arrow keys
constexpr f32 kRollDegrees = 45.0f;    // a second
constexpr f32 kZoomStep = 1.1f;        // a wheel step or a + / - press
constexpr f32 kZoomPerSecond = 2.0f;   // the D-pad held
constexpr f32 kMinZoom = 0.4f, kMaxZoom = 10.0f;
constexpr f32 kDeadzone = 0.15f;       // controller sticks and triggers
constexpr f32 kRad = 0.017453293f;
constexpr u64 kSavedMs = 3000;         // "Saved" in the panel

bool g_active = false;
bool g_arming = false;
int g_armFrames = 0;
bool g_hud = false;
bool g_panel = true;
bool g_drawn = false;    // the last picture is the photo camera's (else the display copy shows)
bool g_dragging = false; // a mouse button is held over the picture: mouse look (relative mouse mode)
GxPhotoInfo g_info;      // the record when photo mode started
// The camera: its axes (columns of a row-major 3x3) and position in the game's eye space (the
// original view: identity, 0), and the focal length factor.
f32 g_rot[9] = {1, 0, 0, 0, 1, 0, 0, 0, 1};
f32 g_pos[3] = {};
f32 g_zoom = 1.0f;
f32 g_fastFor = 0.0f;     // seconds the camera has moved fast without a break
u64 g_last = 0;           // performance counter of the last update (0: none yet)
std::string g_saved;      // the last screenshot (panel)
u64 g_savedUntil = 0;     // SDL_GetTicks
bool g_padHeld[SDL_GAMEPAD_BUTTON_COUNT] = {};
u64 g_comboAt = 0;  // SDL_GetTicks of the last stick click combination (both clicks' events see both held)
// --test-photo
std::vector<std::string> g_script;
size_t g_scriptAt = 0;
int g_scriptWait = 0;
bool g_scriptRunning = false;  // read at its frame and not finished yet

void reset_view() {
    static const f32 kIdentity[9] = {1, 0, 0, 0, 1, 0, 0, 0, 1};
    std::memcpy(g_rot, kIdentity, sizeof(g_rot));
    g_pos[0] = g_pos[1] = g_pos[2] = 0.0f;
    g_fastFor = 0.0f;
    g_zoom = 1.0f;
}

f32 len3(const f32* v) { return std::sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]); }

void cross(const f32* a, const f32* b, f32* out) {
    out[0] = a[1] * b[2] - a[2] * b[1];
    out[1] = a[2] * b[0] - a[0] * b[2];
    out[2] = a[0] * b[1] - a[1] * b[0];
}

// The camera's axes orthonormal again (Gram-Schmidt from its back axis), after many small turns.
void orthonormalize() {
    f32 x[3] = {g_rot[0], g_rot[3], g_rot[6]}, y[3] = {g_rot[1], g_rot[4], g_rot[7]}, z[3] = {g_rot[2], g_rot[5], g_rot[8]};
    f32 l = len3(z);
    if (l < 1e-6f) return;
    for (f32& c : z) c /= l;
    cross(y, z, x);
    l = len3(x);
    if (l < 1e-6f) return;
    for (f32& c : x) c /= l;
    cross(z, x, y);
    for (int r = 0; r < 3; ++r) {
        g_rot[r * 3] = x[r];
        g_rot[r * 3 + 1] = y[r];
        g_rot[r * 3 + 2] = z[r];
    }
}

// The rotation by `angle` radians about the unit axis k (row-major 3x3, Rodrigues).
void axis_rotation(const f32* k, f32 angle, f32* m) {
    const f32 c = std::cos(angle), s = std::sin(angle), t = 1.0f - c;
    m[0] = c + t * k[0] * k[0];
    m[1] = t * k[0] * k[1] - s * k[2];
    m[2] = t * k[0] * k[2] + s * k[1];
    m[3] = t * k[1] * k[0] + s * k[2];
    m[4] = c + t * k[1] * k[1];
    m[5] = t * k[1] * k[2] - s * k[0];
    m[6] = t * k[2] * k[0] - s * k[1];
    m[7] = t * k[2] * k[1] + s * k[0];
    m[8] = c + t * k[2] * k[2];
}

void mul3(const f32* a, const f32* b, f32* out) {
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 3; ++c) out[r * 3 + c] = a[r * 3] * b[c] + a[r * 3 + 1] * b[3 + c] + a[r * 3 + 2] * b[6 + c];
}

// Turns the camera: yaw about the world's up axis (in the game's eye space; the panorama stays
// level), pitch and roll about the camera's own right and forward axes. Degrees; positive yaw turns
// left, positive pitch looks up, positive roll tilts the camera's top to the right (the picture turns
// counterclockwise).
void turn(f32 yaw, f32 pitch, f32 roll) {
    f32 m[9], out[9];
    if (yaw != 0.0f) {
        axis_rotation(g_info.up, yaw * kRad, m);
        mul3(m, g_rot, out);
        std::memcpy(g_rot, out, sizeof(g_rot));
    }
    if (pitch != 0.0f) {
        static const f32 kRight[3] = {1, 0, 0};
        axis_rotation(kRight, pitch * kRad, m);
        mul3(g_rot, m, out);
        std::memcpy(g_rot, out, sizeof(g_rot));
    }
    if (roll != 0.0f) {
        static const f32 kBack[3] = {0, 0, 1};
        axis_rotation(kBack, -roll * kRad, m);
        mul3(g_rot, m, out);
        std::memcpy(g_rot, out, sizeof(g_rot));
    }
    orthonormalize();
}

// Moves the camera along its own axes (right, up, forward) and the world's up axis, in world units.
void move(f32 right, f32 up, f32 forward, f32 rise) {
    const f32 local[3] = {right, up, -forward};
    for (int r = 0; r < 3; ++r)
        g_pos[r] += g_rot[r * 3] * local[0] + g_rot[r * 3 + 1] * local[1] + g_rot[r * 3 + 2] * local[2] + g_info.up[r] * rise;
}

void zoom_by(f32 factor) { g_zoom = std::clamp(g_zoom * factor, kMinZoom, kMaxZoom); }

GxPhotoView view() {
    GxPhotoView v;
    // the game's eye space into the camera's: R^T (p - c)
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) v.eye[i * 4 + j] = g_rot[j * 3 + i];
        v.eye[i * 4 + 3] = -(g_rot[i] * g_pos[0] + g_rot[3 + i] * g_pos[1] + g_rot[6 + i] * g_pos[2]);
    }
    v.zoom = g_zoom;
    v.hud = g_hud;
    return v;
}

// The vertical field of view the camera shows (degrees; 0: not known).
f32 fov() {
    if (g_info.fovY <= 0.0f) return 0.0f;
    return 2.0f * std::atan(std::tan(g_info.fovY * 0.5f * kRad) / g_zoom) / kRad;
}

// The controller buttons of the game's A, B, X and Y (screenshot, back, HUD, reset): the binding
// profile's own layout, so they confirm and cancel as in the game: positions on standard
// controllers (nintendo_buttons=label swaps those of Nintendo controllers), the labels on
// GameCube controllers.
enum Face { kFaceA, kFaceB, kFaceX, kFaceY };

SDL_GamepadButton face_button(input::Family family, Face face) {
    static const SDL_GamepadButton kStandard[4] = {SDL_GAMEPAD_BUTTON_SOUTH, SDL_GAMEPAD_BUTTON_EAST,
                                                   SDL_GAMEPAD_BUTTON_WEST, SDL_GAMEPAD_BUTTON_NORTH};
    static const SDL_GamepadButton kGameCube[4] = {SDL_GAMEPAD_BUTTON_SOUTH, SDL_GAMEPAD_BUTTON_WEST,
                                                   SDL_GAMEPAD_BUTTON_EAST, SDL_GAMEPAD_BUTTON_NORTH};
    if (input::profile_of(family) == input::kProfileGameCube) return kGameCube[face];
    const input::PadSource s{input::PadSource::kButton, static_cast<u8>(kStandard[face])};
    return static_cast<SDL_GamepadButton>(input::physical_source(s, family).index);
}

// The name printed on a controller input of `family` ("A", "Cross", "ZR", "LB"...).
std::string pad_label(input::Family family, u8 kind, int index) {
    return input::glyph_label(input::glyph_state_for(family).set, {kind, static_cast<u8>(index)});
}
std::string button_label(input::Family family, int button) {
    return pad_label(family, input::PadSource::kButton, button);
}

void set_relative_mouse(bool on) {
    if (g_dragging == on) return;
    g_dragging = on;
    if (SDL_Window* w = host_window()) SDL_SetWindowRelativeMouseMode(w, on);
}

void enter() {
    g_arming = false;
    g_active = true;
    g_info = gx_photo_info();
    reset_view();
    g_hud = false;
    g_drawn = false;
    g_last = 0;
    g_saved.clear();
    std::memset(g_padHeld, 0, sizeof(g_padHeld));
    // (buttons held when it starts act only after they were released)
    if (SDL_Gamepad* pad = input::pad(0))
        for (int b = 0; b < SDL_GAMEPAD_BUTTON_COUNT; ++b)
            g_padHeld[b] = SDL_GetGamepadButton(pad, static_cast<SDL_GamepadButton>(b));
    log_info("photo mode: on (frame %u%s, field of view %.1f degrees, up %.3f %.3f %.3f)", host_frame_count(),
             g_info.drawable ? "" : "; this frame cannot be drawn again: the display copy is shown", g_info.fovY,
             g_info.up[0], g_info.up[1], g_info.up[2]);
    if (input::pad(0)) {
        const input::Family f = input::pad_family(0);
        log_info("photo mode: %s: %s screenshot, %s back, %s HUD, %s reset", input::family_name(f),
                 button_label(f, face_button(f, kFaceA)).c_str(), button_label(f, face_button(f, kFaceB)).c_str(),
                 button_label(f, face_button(f, kFaceX)).c_str(), button_label(f, face_button(f, kFaceY)).c_str());
    }
}

void leave() {
    g_active = false;
    if (g_scriptAt >= g_script.size()) g_scriptRunning = false;
    set_relative_mouse(false);
    host_mask_held_inputs();  // (Esc is the game's Start, B its B: not before they were released)
    log_info("photo mode: off");
}

void save_screenshot() {
    const std::string name = host_take_screenshot(g_drawn);
    if (name.empty()) return;
    g_saved = name;
    g_savedUntil = SDL_GetTicks() + kSavedMs;
}

// Controller inputs: a stick axis or a trigger past the deadzone, -1..1 (0..1 for triggers).
f32 axis(SDL_Gamepad* pad, SDL_GamepadAxis a) {
    const f32 v = std::clamp(SDL_GetGamepadAxis(pad, a) / 32767.0f, -1.0f, 1.0f);
    // (the player's stick deadzone, for a worn stick, where that one is larger)
    const bool trigger = a == SDL_GAMEPAD_AXIS_LEFT_TRIGGER || a == SDL_GAMEPAD_AXIS_RIGHT_TRIGGER;
    const f32 dead = trigger ? kDeadzone : std::max(kDeadzone, static_cast<f32>(host_config().controls.deadzone) / 100.0f);
    if (std::fabs(v) < dead) return 0.0f;
    return (v - std::copysign(dead, v)) / (1.0f - dead);
}

// The controller's buttons pressed since the last update (edges), and the held ones.
bool pad_pressed(SDL_Gamepad* pad, SDL_GamepadButton b) {
    const bool held = SDL_GetGamepadButton(pad, b);
    const bool pressed = held && !g_padHeld[b];
    g_padHeld[b] = held;
    return pressed;
}

void inputs(f32 dt) {
    const HostConfig& c = host_config();
    const f32 moveSpeed = kMoveUnits * static_cast<f32>(c.photoMoveSpeed) / 100.0f;
    const f32 lookSpeed = static_cast<f32>(c.photoLookSpeed) / 100.0f;
    const bool* keys = SDL_GetKeyboardState(nullptr);
    const bool keyboard = keys && host_window() && (SDL_GetWindowFlags(host_window()) & SDL_WINDOW_INPUT_FOCUS);
    const auto key = [&](SDL_Scancode s) { return keyboard && keys[s] ? 1.0f : 0.0f; };
    bool fast = key(SDL_SCANCODE_LSHIFT) || key(SDL_SCANCODE_RSHIFT);
    const bool slow = key(SDL_SCANCODE_LCTRL) || key(SDL_SCANCODE_RCTRL);
    f32 right = key(SDL_SCANCODE_D) - key(SDL_SCANCODE_A);
    f32 forward = key(SDL_SCANCODE_W) - key(SDL_SCANCODE_S);
    f32 rise = key(SDL_SCANCODE_Q) - key(SDL_SCANCODE_E);
    f32 yaw = (key(SDL_SCANCODE_LEFT) - key(SDL_SCANCODE_RIGHT)) * kKeyDegrees;
    f32 pitch = (key(SDL_SCANCODE_UP) - key(SDL_SCANCODE_DOWN)) * kKeyDegrees;
    f32 roll = (key(SDL_SCANCODE_C) - key(SDL_SCANCODE_Z)) * kRollDegrees;
    f32 zoom = 0.0f;
    if (SDL_Gamepad* pad = input::pad(0)) {
        right += axis(pad, SDL_GAMEPAD_AXIS_LEFTX);
        forward -= axis(pad, SDL_GAMEPAD_AXIS_LEFTY);
        rise += axis(pad, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER) - axis(pad, SDL_GAMEPAD_AXIS_LEFT_TRIGGER);
        yaw -= axis(pad, SDL_GAMEPAD_AXIS_RIGHTX) * kStickDegrees;
        pitch -= axis(pad, SDL_GAMEPAD_AXIS_RIGHTY) * kStickDegrees;
        roll += (SDL_GetGamepadButton(pad, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER) -
                 SDL_GetGamepadButton(pad, SDL_GAMEPAD_BUTTON_LEFT_SHOULDER)) *
                kRollDegrees;
        zoom += SDL_GetGamepadButton(pad, SDL_GAMEPAD_BUTTON_DPAD_UP) - SDL_GetGamepadButton(pad, SDL_GAMEPAD_BUTTON_DPAD_DOWN);
        if (SDL_GetGamepadButton(pad, SDL_GAMEPAD_BUTTON_LEFT_STICK)) fast = true;
        const input::Family family = input::pad_family(0);
        if (pad_pressed(pad, face_button(family, kFaceA))) save_screenshot();
        if (pad_pressed(pad, face_button(family, kFaceX))) g_hud = !g_hud;
        if (pad_pressed(pad, face_button(family, kFaceY))) reset_view();
        if (pad_pressed(pad, SDL_GAMEPAD_BUTTON_START)) g_panel = !g_panel;
        if (pad_pressed(pad, face_button(family, kFaceB))) {
            leave();
            return;
        }
    }
    const bool moves = right != 0.0f || forward != 0.0f || rise != 0.0f;
    g_fastFor = fast && moves ? std::min(g_fastFor + dt, kFastSeconds) : 0.0f;
    if (moves) {
        const f32 way = moveSpeed * dt * (fast ? kFast + (kFastest - kFast) * g_fastFor / kFastSeconds : slow ? 0.25f : 1.0f);
        move(right * way, 0.0f, forward * way, rise * way);
    }
    if (yaw != 0.0f || pitch != 0.0f || roll != 0.0f) {
        // (turning slows down with the zoom, so a long lens can still be aimed)
        const f32 k = lookSpeed * dt / g_zoom;
        turn(yaw * k, pitch * k, roll * lookSpeed * dt);
    }
    if (zoom != 0.0f) zoom_by(std::pow(kZoomPerSecond, zoom * dt));
}

// The controller buttons that inputs() reads (the sticks and triggers move the camera, a GameCube controller's
// triggers with their clicks).
bool is_own_button(u8 button) {
    switch (button) {
    case SDL_GAMEPAD_BUTTON_SOUTH:
    case SDL_GAMEPAD_BUTTON_EAST:
    case SDL_GAMEPAD_BUTTON_WEST:
    case SDL_GAMEPAD_BUTTON_NORTH:
    case SDL_GAMEPAD_BUTTON_START:
    case SDL_GAMEPAD_BUTTON_LEFT_SHOULDER:
    case SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER:
    case SDL_GAMEPAD_BUTTON_LEFT_STICK:
    case SDL_GAMEPAD_BUTTON_DPAD_UP:
    case SDL_GAMEPAD_BUTTON_DPAD_DOWN: return true;
    case SDL_GAMEPAD_BUTTON_MISC3:
    case SDL_GAMEPAD_BUTTON_MISC4: return input::pad_family(0) == input::Family::kGameCube;
    default: return false;
    }
}

bool is_free_stick_click(input::Profile profile, u8 button) {
    const input::PadBindings& b = host_config().controls.profiles[profile];
    for (const auto& slots : b.pad)
        for (const input::PadSource& s : slots)
            if (s.kind == input::PadSource::kButton && s.index == button) return false;
    for (const auto& slots : b.gba)
        for (const input::PadSource& s : slots)
            if (s.kind == input::PadSource::kButton && s.index == button) return false;
    for (const input::PadSource& s : b.hotkeys)
        if (s.kind == input::PadSource::kButton && s.index == button) return false;
    return true;
}

// --test-photo: pushes a key press and release (SDL scancode name) through the event queue.
void push_key(SDL_Scancode sc, bool down) {
    SDL_Event ev{};
    ev.type = down ? SDL_EVENT_KEY_DOWN : SDL_EVENT_KEY_UP;
    ev.key.windowID = host_window() ? SDL_GetWindowID(host_window()) : 0;
    ev.key.scancode = sc;
    ev.key.key = SDL_GetKeyFromScancode(sc, SDL_KMOD_NONE, false);
    ev.key.down = down;
    SDL_PushEvent(&ev);
}

void press_key(SDL_Scancode sc) {
    push_key(sc, true);
    push_key(sc, false);
}

}  // namespace

void toggle() {
    if (g_active) {
        leave();
        return;
    }
    if (g_arming) {
        // (pressed again before it started: it does not start)
        g_arming = false;
        log_info("photo mode: not started");
        return;
    }
    g_arming = true;
    g_armFrames = 0;
    // (the next frame is recorded: frame interpolation's record, gx_present.h; host.cpp interp_update
    // keeps it on while recording() is true)
    gx_interp_enable(true);
    log_info("photo mode: asked for at frame %u", host_frame_count());
}

bool recording() { return g_arming || g_active; }
bool arming() { return g_arming; }
bool active() { return g_active; }
bool hud_shown() { return g_hud; }
bool panel_visible() { return g_active && g_panel; }

void frame_end() {
    if (!g_arming) return;
    if (gx_photo_info().ready || ++g_armFrames > kArmFrames) enter();
}

bool update() {
    if (!g_active) return false;
    const u64 now = SDL_GetPerformanceCounter();
    const f32 dt = g_last ? std::min(0.1f, static_cast<f32>(static_cast<double>(now - g_last) /
                                                          static_cast<double>(SDL_GetPerformanceFrequency())))
                          : 0.0f;
    g_last = now;
    if (!overlay::menu_open()) inputs(dt);
    if (!g_active) return false;  // (left with the controller's B)
    g_drawn = gx_photo_render(view());
    return g_drawn;
}

bool key_down(const SDL_Event& ev) {
    const u16 sc = static_cast<u16>(ev.key.scancode);
    if (input::is_hotkey(input::kHotkeyPhoto, sc)) {
        if (!ev.key.repeat) toggle();
        return true;
    }
    if (!g_active) return false;
    if (ev.key.repeat) return true;
    if (input::is_hotkey(input::kHotkeyScreenshot, sc)) {
        save_screenshot();
        return true;
    }
    switch (ev.key.scancode) {
    case SDL_SCANCODE_ESCAPE: leave(); break;
    case SDL_SCANCODE_H: g_hud = !g_hud; break;
    case SDL_SCANCODE_TAB: g_panel = !g_panel; break;
    case SDL_SCANCODE_R: reset_view(); break;
    case SDL_SCANCODE_EQUALS:
    case SDL_SCANCODE_KP_PLUS: zoom_by(kZoomStep); break;
    case SDL_SCANCODE_MINUS:
    case SDL_SCANCODE_KP_MINUS: zoom_by(1.0f / kZoomStep); break;
    default: break;
    }
    return true;  // (no other hotkey and nothing of the game while photo mode is on)
}

bool mouse_event(const SDL_Event& ev) {
    if (!g_active || overlay::menu_open()) {
        if (g_dragging) set_relative_mouse(false);
        return false;
    }
    switch (ev.type) {
    case SDL_EVENT_MOUSE_BUTTON_DOWN:
        if (ev.button.button == SDL_BUTTON_LEFT || ev.button.button == SDL_BUTTON_RIGHT) set_relative_mouse(true);
        return true;
    case SDL_EVENT_MOUSE_BUTTON_UP:
        if (!(SDL_GetMouseState(nullptr, nullptr) & (SDL_BUTTON_LMASK | SDL_BUTTON_RMASK))) set_relative_mouse(false);
        return true;
    case SDL_EVENT_MOUSE_MOTION:
        if (g_dragging) {
            const f32 k = kMouseDegrees * static_cast<f32>(host_config().photoLookSpeed) / 100.0f / g_zoom;
            turn(-ev.motion.xrel * k, -ev.motion.yrel * k, 0.0f);
        }
        return true;
    case SDL_EVENT_MOUSE_WHEEL:
        if (ev.wheel.y != 0.0f) zoom_by(std::pow(kZoomStep, ev.wheel.y));
        return true;
    default: return false;
    }
}

bool stick_clicks_free(input::Profile profile) {
    return is_free_stick_click(profile, SDL_GAMEPAD_BUTTON_LEFT_STICK) &&
           is_free_stick_click(profile, SDL_GAMEPAD_BUTTON_RIGHT_STICK);
}

bool pad_button(const SDL_Event& ev) {
    const u8 b = ev.gbutton.button;
    if (b != SDL_GAMEPAD_BUTTON_LEFT_STICK && b != SDL_GAMEPAD_BUTTON_RIGHT_STICK) return false;
    SDL_Gamepad* pad = SDL_GetGamepadFromID(ev.gbutton.which);
    const SDL_GamepadButton other = b == SDL_GAMEPAD_BUTTON_LEFT_STICK ? SDL_GAMEPAD_BUTTON_RIGHT_STICK : SDL_GAMEPAD_BUTTON_LEFT_STICK;
    if (!pad || !SDL_GetGamepadButton(pad, other)) return false;
    if (!stick_clicks_free(input::profile_of(input::family_of_id(ev.gbutton.which)))) return false;
    // (both clicks in one event pump: SDL's button state already has both when the first event is read)
    const u64 now = SDL_GetTicks();
    if (g_comboAt && now - g_comboAt < 400) return true;
    g_comboAt = now;
    toggle();
    return true;
}

void pad_hotkey(int hotkey, const SDL_Event& ev) {
    if (ev.type != SDL_EVENT_GAMEPAD_BUTTON_DOWN || is_own_button(ev.gbutton.button)) return;
    if (hotkey == input::kHotkeyPhoto) leave();
    else if (hotkey == input::kHotkeyScreenshot) save_screenshot();
}

void draw_panel(float dpi) {
    if (!panel_visible()) return;
    const float pad = 12.0f * dpi;
    // (below the frame rate display when the HUD shows it)
    ImGui::SetNextWindowPos(ImVec2(pad, std::max(pad, overlay::osd_bottom_left() + pad * 0.5f)));
    ImGui::SetNextWindowBgAlpha(0.6f);
    const ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoInputs |
                                   ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings |
                                   ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoNav;
    if (ImGui::Begin("##photo_mode", nullptr, flags)) {
        const auto hotkey = [](int h) {
            const u16 k = host_config().controls.hotkeys[h][0];
            return k ? input::key_label(k) : std::string("(no key)");
        };
        ImGui::TextUnformatted("Photo mode");
        ImGui::SameLine();
        const f32 f = fov();
        if (f > 0.0f) ImGui::TextDisabled("  field of view %.0f\xC2\xB0 \xC2\xB7 zoom %.2fx", f, g_zoom);
        else ImGui::TextDisabled("  zoom %.2fx", g_zoom);
        if (!g_drawn)
            ImGui::TextColored(ImVec4(1.0f, 0.78f, 0.3f, 1.0f),
                               "This frame cannot be drawn again (a movie, or too large): no free camera.");
        ImGui::Separator();
        ImGui::Text("W A S D move \xC2\xB7 Q / E up / down \xC2\xB7 Z / C roll \xC2\xB7 arrow keys turn");
        ImGui::TextUnformatted("Hold a mouse button to look around \xC2\xB7 wheel or + / - zoom");
        ImGui::TextUnformatted("Shift faster \xC2\xB7 Ctrl slower \xC2\xB7 R reset the view");
        ImGui::Text("H %s the HUD \xC2\xB7 Tab hides this panel \xC2\xB7 %s screenshot", g_hud ? "hides" : "shows",
                    hotkey(input::kHotkeyScreenshot).c_str());
        ImGui::Text("%s or Esc: back to the game", hotkey(input::kHotkeyPhoto).c_str());
        if (input::pad(0)) {
            // (named for player 1's controller, whose buttons these are)
            const input::Family f = input::pad_family(0);
            const bool gc = f == input::Family::kGameCube;
            const auto face = [&](Face b) { return button_label(f, face_button(f, b)); };
            ImGui::Separator();
            ImGui::Text("Controller: %s move \xC2\xB7 %s look \xC2\xB7 %s / %s down / up", gc ? "control stick" : "left stick",
                        gc ? "C stick" : "right stick",
                        pad_label(f, input::PadSource::kAxisPlus, SDL_GAMEPAD_AXIS_LEFT_TRIGGER).c_str(),
                        pad_label(f, input::PadSource::kAxisPlus, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER).c_str());
            const std::string lb = button_label(f, SDL_GAMEPAD_BUTTON_LEFT_SHOULDER);
            const std::string rb = button_label(f, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER);
            if (gc)  // (no stick clicks)
                ImGui::Text("%s / %s roll \xC2\xB7 D-pad zoom", lb.c_str(), rb.c_str());
            else
                ImGui::Text("%s / %s roll \xC2\xB7 D-pad zoom \xC2\xB7 %s held faster", lb.c_str(), rb.c_str(),
                            button_label(f, SDL_GAMEPAD_BUTTON_LEFT_STICK).c_str());
            const input::Profile profile = input::profile_of(f);
            // (the photo mode hotkey's own button only where it leaves: pad_hotkey)
            const input::PadSource key = host_config().controls.profiles[profile].hotkeys[input::kHotkeyPhoto];
            const bool leaves = key.kind == input::PadSource::kButton && !is_own_button(key.index);
            const std::string back = face(kFaceB) + (leaves ? " or " + input::source_label(key, profile) : "");
            ImGui::Text("%s screenshot \xC2\xB7 %s HUD \xC2\xB7 %s reset \xC2\xB7 %s panel \xC2\xB7 %s back", face(kFaceA).c_str(),
                        face(kFaceX).c_str(), face(kFaceY).c_str(), button_label(f, SDL_GAMEPAD_BUTTON_START).c_str(),
                        back.c_str());
        }
        if (!g_saved.empty() && SDL_GetTicks() < g_savedUntil) {
            ImGui::Separator();
            ImGui::Text("Saved: %s", g_saved.c_str());
        }
    }
    ImGui::End();
}

void test_frame(u32 frame) {
    const HostConfig& c = host_config();
    if (c.testPhotoFrame < 0 || frame != static_cast<u32>(c.testPhotoFrame)) return;
    g_script.clear();
    g_scriptAt = 0;
    g_scriptWait = 0;
    g_scriptRunning = true;
    std::ifstream in(c.testPhotoScript);
    if (!in) log_warn("--test-photo: cannot read %s", c.testPhotoScript.c_str());
    for (std::string line; std::getline(in, line);) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty() || line[0] == '#') continue;
        g_script.push_back(line);
    }
    // (not when the controller combination of --test-pad-input asked for it already)
    const bool asked = g_arming || g_active;
    log_info("--test-photo: %s at frame %u (%u commands)", asked ? "photo mode asked for already" : "photo mode key",
             frame, static_cast<unsigned>(g_script.size()));
    const u16 k = c.controls.hotkeys[input::kHotkeyPhoto][0];
    if (k && !asked) press_key(static_cast<SDL_Scancode>(k));
}

void test_picture() {
    if (!g_active || !g_scriptRunning) return;
    if (g_scriptWait > 0) {
        --g_scriptWait;
        return;
    }
    if (g_scriptAt >= g_script.size()) {
        // (an automated run would wait in the pause loop for ever: nothing else ends photo mode)
        g_scriptRunning = false;
        if (host_config().automated) {
            log_warn("--test-photo: the script ended without \"exit\": photo mode ends");
            leave();
        }
        return;
    }
    const std::string line = g_script[g_scriptAt++];
    std::istringstream s(line);
    std::string cmd, arg;
    s >> cmd;
    log_info("--test-photo: %s", line.c_str());
    if (cmd == "dump") {
        gx_photo_dump();
    } else if (cmd == "shot" && (s >> arg)) {
        const std::string path = "shots/photo_" + arg + ".png";
        if (!host_save_picture(path, g_drawn)) log_warn("--test-photo: cannot write %s", path.c_str());
    } else if (cmd == "window" && (s >> arg)) {
        std::error_code ec;
        std::filesystem::create_directories("shots", ec);
        const std::string path = "shots/photo_" + arg + "_window.png";
        if (!host_window_shot(path)) log_warn("--test-photo: no window picture %s", path.c_str());
    } else if (cmd == "reset") {
        reset_view();
    } else if (cmd == "move") {
        f32 x = 0, y = 0, z = 0;
        s >> x >> y >> z;
        move(x, y, z, 0.0f);
    } else if (cmd == "rise") {
        f32 u = 0;
        s >> u;
        move(0.0f, 0.0f, 0.0f, u);
    } else if (cmd == "turn") {
        f32 yaw = 0, pitch = 0, roll = 0;
        s >> yaw >> pitch >> roll;
        turn(yaw, pitch, roll);
    } else if (cmd == "zoom") {
        f32 z = 1;
        s >> z;
        g_zoom = std::clamp(z, kMinZoom, kMaxZoom);
    } else if (cmd == "hud") {
        int on = 0;
        s >> on;
        g_hud = on != 0;
    } else if (cmd == "panel") {
        int on = 0;
        s >> on;
        g_panel = on != 0;
    } else if (cmd == "key" && (s >> arg)) {
        const SDL_Scancode sc = SDL_GetScancodeFromName(arg.c_str());
        if (sc == SDL_SCANCODE_UNKNOWN) log_warn("--test-photo: unknown key %s", arg.c_str());
        else press_key(sc);
    } else if (cmd == "where") {
        log_info("--test-photo: camera at %.1f %.1f %.1f after %llu ms", g_pos[0], g_pos[1], g_pos[2],
                 static_cast<unsigned long long>(SDL_GetTicks()));
    } else if (cmd == "wait") {
        s >> g_scriptWait;
    } else if (cmd == "exit") {
        const u16 k = host_config().controls.hotkeys[input::kHotkeyPhoto][0];
        if (k) press_key(static_cast<SDL_Scancode>(k));
        else leave();
    } else {
        log_warn("--test-photo: unknown command \"%s\"", line.c_str());
    }
}

}  // namespace photo_mode
