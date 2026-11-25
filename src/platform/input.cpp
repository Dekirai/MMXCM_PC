// Controls: bindings, controller slots, scripted input, the inputs masked after the settings menu,
// and host_read_pad / host_rumble.
#include "platform/input.h"

#include "common/log.h"
#include "platform/host.h"
#include "platform/sdk/dolphin.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <map>
#include <sstream>
#include <vector>

namespace input {
namespace {

SDL_Gamepad* g_pads[4] = {};
bool g_rumble[4] = {};  // the game's motor state per channel (PADControlMotor)
bool g_rumblePaused = false;

// Inputs held when the settings menu closed (or at Alt+Enter): host_read_pad ignores each until it
// was released once.
std::vector<SDL_Scancode> g_maskedKeys;
u32 g_maskedButtons[4] = {};  // per pad slot: SDL_GamepadButton bits
u8 g_maskedAxes[4] = {};      // per pad slot: SDL_GamepadAxis bits
constexpr int kAxisReleased = 8000;  // a masked stick or trigger counts as released below this

struct ScriptEvent {
    u32 frame;
    u16 buttons;
    s8 stickX, stickY;
    u32 duration;
};
std::vector<ScriptEvent> g_script;

const char* const kControlNames[kControlCount] = {
    "A", "B", "X", "Y", "Start", "Z", "L", "R",
    "D-pad up", "D-pad down", "D-pad left", "D-pad right",
    "Control stick up", "Control stick down", "Control stick left", "Control stick right",
    "C stick up", "C stick down", "C stick left", "C stick right", "Walk"};
const char* const kHotkeyNames[kHotkeyCount] = {"Fast-forward", "Screenshot", "Fullscreen", "Pause"};

// The PADStatus bit of each GameCube input that has one (in Control order).
const u16 kControlBits[kPadControlCount] = {
    PAD_BUTTON_A, PAD_BUTTON_B, PAD_BUTTON_X, PAD_BUTTON_Y, PAD_BUTTON_START, PAD_TRIGGER_Z, PAD_TRIGGER_L,
    PAD_TRIGGER_R, PAD_BUTTON_UP, PAD_BUTTON_DOWN, PAD_BUTTON_LEFT, PAD_BUTTON_RIGHT};

// Stick directions and triggers as controller sources (settings.ini names).
struct AxisSource {
    const char* name;
    SDL_GamepadAxis axis;
    u8 kind;
};
const AxisSource kAxisSources[] = {
    {"lefttrigger", SDL_GAMEPAD_AXIS_LEFT_TRIGGER, PadSource::kAxisPlus},
    {"righttrigger", SDL_GAMEPAD_AXIS_RIGHT_TRIGGER, PadSource::kAxisPlus},
    {"left_up", SDL_GAMEPAD_AXIS_LEFTY, PadSource::kAxisMinus},
    {"left_down", SDL_GAMEPAD_AXIS_LEFTY, PadSource::kAxisPlus},
    {"left_left", SDL_GAMEPAD_AXIS_LEFTX, PadSource::kAxisMinus},
    {"left_right", SDL_GAMEPAD_AXIS_LEFTX, PadSource::kAxisPlus},
    {"right_up", SDL_GAMEPAD_AXIS_RIGHTY, PadSource::kAxisMinus},
    {"right_down", SDL_GAMEPAD_AXIS_RIGHTY, PadSource::kAxisPlus},
    {"right_left", SDL_GAMEPAD_AXIS_RIGHTX, PadSource::kAxisMinus},
    {"right_right", SDL_GAMEPAD_AXIS_RIGHTX, PadSource::kAxisPlus},
};

std::string trim(const std::string& s) {
    size_t a = 0, b = s.size();
    while (a < b && (s[a] == ' ' || s[a] == '\t')) ++a;
    while (b > a && (s[b - 1] == ' ' || s[b - 1] == '\t')) --b;
    return s.substr(a, b - a);
}

bool same_text(const std::string& a, const char* b) { return SDL_strcasecmp(a.c_str(), b) == 0; }

std::vector<std::string> split_list(const std::string& text) {
    std::vector<std::string> parts;
    size_t pos = 0;
    for (;;) {
        const size_t comma = text.find(',', pos);
        const std::string part = trim(text.substr(pos, comma == std::string::npos ? std::string::npos : comma - pos));
        if (!part.empty()) parts.push_back(part);
        if (comma == std::string::npos) break;
        pos = comma + 1;
    }
    return parts;
}

// settings.ini key names are SDL's scancode names (the US layout), except the two comma keys (the
// list separator) and the second Return key, which shares its name with the first.
u16 scancode_from_name(const std::string& name) {
    if (same_text(name, "Comma")) return SDL_SCANCODE_COMMA;
    if (same_text(name, "Keypad Comma")) return SDL_SCANCODE_KP_COMMA;
    if (same_text(name, "Return2")) return SDL_SCANCODE_RETURN2;
    if (name.size() > 9 && SDL_strncasecmp(name.c_str(), "Scancode ", 9) == 0) {
        char* end = nullptr;
        const long n = std::strtol(name.c_str() + 9, &end, 10);
        return *end == '\0' && n > 0 && n < SDL_SCANCODE_COUNT ? static_cast<u16>(n) : 0;
    }
    return static_cast<u16>(SDL_GetScancodeFromName(name.c_str()));
}

std::string scancode_name(u16 sc) {
    switch (sc) {
    case SDL_SCANCODE_COMMA: return "Comma";
    case SDL_SCANCODE_KP_COMMA: return "Keypad Comma";
    case SDL_SCANCODE_RETURN2: return "Return2";
    default: break;
    }
    const char* name = SDL_GetScancodeName(static_cast<SDL_Scancode>(sc));
    return name && *name ? std::string(name) : "Scancode " + std::to_string(sc);
}

bool parse_source(const std::string& name, PadSource& out) {
    for (const AxisSource& a : kAxisSources)
        if (same_text(name, a.name)) {
            out = {a.kind, static_cast<u8>(a.axis)};
            return true;
        }
    const SDL_GamepadButton b = SDL_GetGamepadButtonFromString(name.c_str());
    // Back opens the settings menu; Guide belongs to Steam and the Xbox Game Bar
    if (b == SDL_GAMEPAD_BUTTON_INVALID || b == SDL_GAMEPAD_BUTTON_BACK || b == SDL_GAMEPAD_BUTTON_GUIDE) return false;
    out = {PadSource::kButton, static_cast<u8>(b)};
    return true;
}

std::string source_name(PadSource s) {
    if (s.kind == PadSource::kButton) {
        const char* name = SDL_GetGamepadStringForButton(static_cast<SDL_GamepadButton>(s.index));
        return name ? name : "";
    }
    for (const AxisSource& a : kAxisSources)
        if (a.axis == s.index && a.kind == s.kind) return a.name;
    return "";
}

// Up to `slots` distinct entries of a comma-separated list; the rest of the slots empty.
template <typename T, typename ParseOne>
bool parse_list(const std::string& text, T* out, int slots, ParseOne parse_one) {
    std::vector<T> items;
    for (const std::string& part : split_list(text)) {
        T item{};
        if (!parse_one(part, item)) return false;
        if (std::find(items.begin(), items.end(), item) == items.end()) items.push_back(item);
    }
    if (static_cast<int>(items.size()) > slots) return false;
    for (int i = 0; i < slots; ++i) out[i] = i < static_cast<int>(items.size()) ? items[i] : T{};
    return true;
}

// The controller whose type names the buttons in the menu: player 1's, or the first one connected.
SDL_GamepadType label_type() {
    if (g_pads[0]) return SDL_GetGamepadType(g_pads[0]);
    for (SDL_Gamepad* p : g_pads)
        if (p) return SDL_GetGamepadType(p);
    int count = 0;
    SDL_GamepadType type = SDL_GAMEPAD_TYPE_STANDARD;
    if (SDL_JoystickID* ids = SDL_GetGamepads(&count)) {
        if (count > 0) type = SDL_GetGamepadTypeForID(ids[0]);
        SDL_free(ids);
    }
    return type;
}

// The button names printed on Xbox, PlayStation and Nintendo controllers.
struct Family {
    const char *back, *start, *lb, *rb, *lt, *rt;
};
Family family(SDL_GamepadType type) {
    switch (type) {
    case SDL_GAMEPAD_TYPE_PS3:
    case SDL_GAMEPAD_TYPE_PS4:
    case SDL_GAMEPAD_TYPE_PS5: return {"Share", "Options", "L1", "R1", "L2", "R2"};
    case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_PRO:
    case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_LEFT:
    case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_RIGHT:
    case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_PAIR: return {"-", "+", "L", "R", "ZL", "ZR"};
    default: return {"View", "Menu", "LB", "RB", "LT", "RT"};
    }
}

const char* face_label(SDL_GamepadButtonLabel label) {
    switch (label) {
    case SDL_GAMEPAD_BUTTON_LABEL_A: return "A";
    case SDL_GAMEPAD_BUTTON_LABEL_B: return "B";
    case SDL_GAMEPAD_BUTTON_LABEL_X: return "X";
    case SDL_GAMEPAD_BUTTON_LABEL_Y: return "Y";
    case SDL_GAMEPAD_BUTTON_LABEL_CROSS: return "Cross";
    case SDL_GAMEPAD_BUTTON_LABEL_CIRCLE: return "Circle";
    case SDL_GAMEPAD_BUTTON_LABEL_SQUARE: return "Square";
    case SDL_GAMEPAD_BUTTON_LABEL_TRIANGLE: return "Triangle";
    default: return nullptr;
    }
}

std::string with_label(const char* text, const char* label) { return std::string(text) + " (" + label + ")"; }

void swap_slots(int a, int b) {
    std::swap(g_pads[a], g_pads[b]);
    std::swap(g_maskedButtons[a], g_maskedButtons[b]);
    std::swap(g_maskedAxes[a], g_maskedAxes[b]);
}

u16 rumble_level() {
    const Bindings& c = host_config().controls;
    if (!c.rumble) return 0;
    return static_cast<u16>(std::min(0xFFFF, c.rumbleStrength * 0x10000 / 100));
}

// PAD_MOTOR_RUMBLE runs until PADControlMotor stops it; SDL ends a rumble after its duration, so
// request the longest one (SDL caps it at 0xFFFF ms).
void set_motor(SDL_Gamepad* pad, bool on) {
    const u16 level = on ? rumble_level() : 0;
    SDL_RumbleGamepad(pad, level, level, level ? 0xFFFFu : 0);
}

// The motors after controllers changed slots: each as its channel's state says.
void refresh_motors() {
    if (g_rumblePaused) return;
    for (int i = 0; i < 4; ++i)
        if (g_pads[i]) set_motor(g_pads[i], g_rumble[i]);
}

// The keyboard state without the keys still masked after the settings menu closed.
const bool* keyboard_state() {
    int count = 0;
    const bool* k = SDL_GetKeyboardState(&count);
    if (g_maskedKeys.empty()) return k;
    static bool masked[SDL_SCANCODE_COUNT];
    std::memcpy(masked, k, sizeof(bool) * static_cast<size_t>(std::min<int>(count, SDL_SCANCODE_COUNT)));
    std::erase_if(g_maskedKeys, [&](SDL_Scancode sc) { return !k[sc]; });
    for (SDL_Scancode sc : g_maskedKeys) masked[sc] = false;
    return masked;
}

bool pad_button(int chan, SDL_Gamepad* pad, SDL_GamepadButton b) {
    const bool down = SDL_GetGamepadButton(pad, b);
    u32& mask = g_maskedButtons[chan];
    if (mask & (1u << b)) {
        if (down) return false;
        mask &= ~(1u << b);
    }
    return down;
}

Sint16 pad_axis(int chan, SDL_Gamepad* pad, SDL_GamepadAxis a) {
    const Sint16 v = SDL_GetGamepadAxis(pad, a);
    u8& mask = g_maskedAxes[chan];
    if (mask & (1u << a)) {
        if (std::abs(v) >= kAxisReleased) return 0;
        mask = static_cast<u8>(mask & ~(1u << a));
    }
    return v;
}

// One controller's buttons and axes as the game may see them (masked inputs read as released).
struct PadState {
    bool buttons[SDL_GAMEPAD_BUTTON_COUNT];
    int axes[SDL_GAMEPAD_AXIS_COUNT];
};

void read_pad_state(int chan, SDL_Gamepad* pad, PadState& st) {
    for (int b = 0; b < SDL_GAMEPAD_BUTTON_COUNT; ++b)
        st.buttons[b] = pad_button(chan, pad, static_cast<SDL_GamepadButton>(b));
    for (int a = 0; a < SDL_GAMEPAD_AXIS_COUNT; ++a) st.axes[a] = pad_axis(chan, pad, static_cast<SDL_GamepadAxis>(a));
}

// An axis direction or trigger of a source, 0..32768.
int axis_part(const PadState& st, PadSource s) {
    const int v = st.axes[s.index];
    return s.kind == PadSource::kAxisMinus ? std::max(0, -v) : std::max(0, v);
}

// Radial deadzone with the rest of the range rescaled to the full range.
void apply_deadzone(int& x, int& y, int percent) {
    const double length = std::sqrt(static_cast<double>(x) * x + static_cast<double>(y) * y);
    const double dead = 32767.0 * percent / 100.0;
    if (length <= dead) {
        x = y = 0;
        return;
    }
    const double scale = (length - dead) / (32767.0 - dead) * 32767.0 / length;
    x = std::clamp(static_cast<int>(std::lround(x * scale)), -32768, 32767);
    y = std::clamp(static_cast<int>(std::lround(y * scale)), -32768, 32767);
}

// A controller stick as GameCube stick values: +-110 at full tilt, Y up; the D-pad as a stick
// gives +-100 like the keys. False for "no stick".
bool stick_value(const PadState& st, int source, int deadzone, int& x, int& y) {
    int rx = 0, ry = 0;
    switch (source) {
    case kLeftStick:
        rx = st.axes[SDL_GAMEPAD_AXIS_LEFTX];
        ry = st.axes[SDL_GAMEPAD_AXIS_LEFTY];
        break;
    case kRightStick:
        rx = st.axes[SDL_GAMEPAD_AXIS_RIGHTX];
        ry = st.axes[SDL_GAMEPAD_AXIS_RIGHTY];
        break;
    case kDpad:
        x = (st.buttons[SDL_GAMEPAD_BUTTON_DPAD_RIGHT] ? 100 : 0) - (st.buttons[SDL_GAMEPAD_BUTTON_DPAD_LEFT] ? 100 : 0);
        y = (st.buttons[SDL_GAMEPAD_BUTTON_DPAD_UP] ? 100 : 0) - (st.buttons[SDL_GAMEPAD_BUTTON_DPAD_DOWN] ? 100 : 0);
        return true;
    default: return false;
    }
    if (deadzone > 0) apply_deadzone(rx, ry, deadzone);
    x = rx * 110 / 32767;
    y = -ry * 110 / 32767;
    return true;
}

// The PADStatus of a channel from the keyboard (`keys`: channel 0 only, else nullptr), the input
// script and a controller (`pad`, nullptr: none). With the default bindings this is the original
// fixed mapping.
void compose(int chan, const bool* keys, const PadState* pad, u32 frame, PADStatus* s) {
    std::memset(s, 0, sizeof(*s));
    const Bindings& bind = host_config().controls;
    int sx = 0, sy = 0, cx = 0, cy = 0;
    u16 b = 0;
    if (keys) {
        auto held = [&](int control) {
            for (u16 sc : bind.keys[control])
                if (sc && keys[sc]) return true;
            return false;
        };
        const int tilt = held(kWalk) ? 50 : 100;
        if (held(kStickLeft)) sx -= tilt;
        if (held(kStickRight)) sx += tilt;
        if (held(kStickUp)) sy += tilt;
        if (held(kStickDown)) sy -= tilt;
        if (held(kCStickLeft)) cx -= 100;
        if (held(kCStickRight)) cx += 100;
        if (held(kCStickUp)) cy += 100;
        if (held(kCStickDown)) cy -= 100;
        for (int c = 0; c < kPadControlCount; ++c)
            if (held(c)) b |= kControlBits[c];
    }
    if (chan == 0) {
        for (const ScriptEvent& e : g_script) {
            if (frame >= e.frame && frame < e.frame + e.duration) {
                b |= e.buttons;
                if (e.stickX) sx = e.stickX;
                if (e.stickY) sy = e.stickY;
            }
        }
    }
    u8 tl = (b & PAD_TRIGGER_L) ? 200 : 0, tr = (b & PAD_TRIGGER_R) ? 200 : 0;
    if (pad) {
        // a controller stick replaces the keys' tilt when it is tilted further
        int ax = 0, ay = 0;
        if (stick_value(*pad, bind.stick, bind.deadzone, ax, ay) && ax * ax + ay * ay > sx * sx + sy * sy) {
            sx = ax;
            sy = ay;
        }
        if (stick_value(*pad, bind.cstick, bind.deadzone, ax, ay) && ax * ax + ay * ay > cx * cx + cy * cy) {
            cx = ax;
            cy = ay;
        }
        for (int c = 0; c < kPadControlCount; ++c) {
            for (const PadSource& src : bind.pad[c]) {
                if (src.kind == PadSource::kButton) {
                    if (!pad->buttons[src.index]) continue;
                    // a button on L or R is a full digital press: analog 200, like the keyboard
                    b |= kControlBits[c];
                    if (c == kL && tl < 200) tl = 200;
                    if (c == kR && tr < 200) tr = 200;
                } else if (src.kind != PadSource::kNone) {
                    // a trigger or stick direction: its analog value, digital above 200 of 255
                    const int v = axis_part(*pad, src) * 255 / 32767;
                    if (c == kL && v > tl) tl = static_cast<u8>(v);
                    if (c == kR && v > tr) tr = static_cast<u8>(v);
                    if (v > 200) b |= kControlBits[c];
                }
            }
        }
    }
    auto clamp8 = [](int v) { return static_cast<s8>(v < -127 ? -127 : (v > 127 ? 127 : v)); };
    s->button = b;
    s->stickX = clamp8(sx);
    s->stickY = clamp8(sy);
    s->substickX = clamp8(cx);
    s->substickY = clamp8(cy);
    s->triggerL = tl;
    s->triggerR = tr;
    s->analogA = (b & PAD_BUTTON_A) ? 255 : 0;
    s->analogB = (b & PAD_BUTTON_B) ? 255 : 0;
    s->err = 0;
}

u16 button_from_name(const std::string& n) {
    static const std::map<std::string, u16> names = {
        {"LEFT", PAD_BUTTON_LEFT}, {"RIGHT", PAD_BUTTON_RIGHT}, {"DOWN", PAD_BUTTON_DOWN}, {"UP", PAD_BUTTON_UP},
        {"Z", PAD_TRIGGER_Z},      {"R", PAD_TRIGGER_R},        {"L", PAD_TRIGGER_L},      {"A", PAD_BUTTON_A},
        {"B", PAD_BUTTON_B},       {"X", PAD_BUTTON_X},         {"Y", PAD_BUTTON_Y},       {"START", PAD_BUTTON_START}};
    auto it = names.find(n);
    return it == names.end() ? 0 : it->second;
}

}  // namespace

const char* control_name(int control) { return control >= 0 && control < kControlCount ? kControlNames[control] : ""; }
const char* hotkey_name(int hotkey) { return hotkey >= 0 && hotkey < kHotkeyCount ? kHotkeyNames[hotkey] : ""; }

bool key_bindable(u16 scancode) {
    // F1 opens the settings menu
    return scancode > SDL_SCANCODE_UNKNOWN && scancode < SDL_SCANCODE_COUNT && scancode != SDL_SCANCODE_F1;
}

bool parse_keys(const std::string& text, u16* keys, int slots) {
    return parse_list<u16>(text, keys, slots, [](const std::string& name, u16& sc) {
        sc = scancode_from_name(name);
        return key_bindable(sc);
    });
}

std::string format_keys(const u16* keys, int slots) {
    std::string out;
    for (int i = 0; i < slots; ++i) {
        if (!keys[i]) continue;
        if (!out.empty()) out += ',';
        out += scancode_name(keys[i]);
    }
    return out;
}

bool parse_pad(const std::string& text, PadSource* sources, int slots) {
    return parse_list<PadSource>(text, sources, slots, parse_source);
}

std::string format_pad(const PadSource* sources, int slots) {
    std::string out;
    for (int i = 0; i < slots; ++i) {
        if (sources[i].kind == PadSource::kNone) continue;
        if (!out.empty()) out += ',';
        out += source_name(sources[i]);
    }
    return out;
}

bool parse_guid(const std::string& text) {
    if (text.empty()) return true;
    return text.size() == 32 &&
           std::all_of(text.begin(), text.end(), [](char c) { return std::isxdigit(static_cast<unsigned char>(c)) != 0; });
}

std::string key_label(u16 scancode) {
    const SDL_Keycode key = SDL_GetKeyFromScancode(static_cast<SDL_Scancode>(scancode), SDL_KMOD_NONE, false);
    const char* name = key != SDLK_UNKNOWN ? SDL_GetKeyName(key) : nullptr;
    if (name && *name) return name;
    return scancode_name(scancode);
}

std::string source_label(PadSource s) {
    const SDL_GamepadType type = label_type();
    const Family f = family(type);
    if (s.kind == PadSource::kButton) {
        const auto b = static_cast<SDL_GamepadButton>(s.index);
        switch (b) {
        case SDL_GAMEPAD_BUTTON_SOUTH:
        case SDL_GAMEPAD_BUTTON_EAST:
        case SDL_GAMEPAD_BUTTON_WEST:
        case SDL_GAMEPAD_BUTTON_NORTH: {
            static const char* const positions[] = {"south", "east", "west", "north"};
            const char* position = positions[b - SDL_GAMEPAD_BUTTON_SOUTH];
            const char* label = face_label(SDL_GetGamepadButtonLabelForType(type, b));
            if (label) return with_label(label, position);
            return std::string(1, static_cast<char>(position[0] - 'a' + 'A')) + (position + 1) + " button";
        }
        case SDL_GAMEPAD_BUTTON_BACK: return with_label("Back", f.back);
        case SDL_GAMEPAD_BUTTON_GUIDE: return "Guide";
        case SDL_GAMEPAD_BUTTON_START: return with_label("Start", f.start);
        case SDL_GAMEPAD_BUTTON_LEFT_STICK: return "Left stick press";
        case SDL_GAMEPAD_BUTTON_RIGHT_STICK: return "Right stick press";
        case SDL_GAMEPAD_BUTTON_LEFT_SHOULDER: return with_label("Left shoulder", f.lb);
        case SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER: return with_label("Right shoulder", f.rb);
        case SDL_GAMEPAD_BUTTON_DPAD_UP: return "D-pad up";
        case SDL_GAMEPAD_BUTTON_DPAD_DOWN: return "D-pad down";
        case SDL_GAMEPAD_BUTTON_DPAD_LEFT: return "D-pad left";
        case SDL_GAMEPAD_BUTTON_DPAD_RIGHT: return "D-pad right";
        case SDL_GAMEPAD_BUTTON_MISC1: return "Misc 1";
        case SDL_GAMEPAD_BUTTON_RIGHT_PADDLE1: return "Right paddle 1";
        case SDL_GAMEPAD_BUTTON_LEFT_PADDLE1: return "Left paddle 1";
        case SDL_GAMEPAD_BUTTON_RIGHT_PADDLE2: return "Right paddle 2";
        case SDL_GAMEPAD_BUTTON_LEFT_PADDLE2: return "Left paddle 2";
        case SDL_GAMEPAD_BUTTON_TOUCHPAD: return "Touchpad";
        default: return "Misc " + std::to_string(b - SDL_GAMEPAD_BUTTON_MISC2 + 2);
        }
    }
    if (s.kind == PadSource::kNone) return "";
    const bool minus = s.kind == PadSource::kAxisMinus;
    switch (s.index) {
    case SDL_GAMEPAD_AXIS_LEFT_TRIGGER: return with_label("Left trigger", f.lt);
    case SDL_GAMEPAD_AXIS_RIGHT_TRIGGER: return with_label("Right trigger", f.rt);
    case SDL_GAMEPAD_AXIS_LEFTX: return minus ? "Left stick left" : "Left stick right";
    case SDL_GAMEPAD_AXIS_LEFTY: return minus ? "Left stick up" : "Left stick down";
    case SDL_GAMEPAD_AXIS_RIGHTX: return minus ? "Right stick left" : "Right stick right";
    case SDL_GAMEPAD_AXIS_RIGHTY: return minus ? "Right stick up" : "Right stick down";
    default: return "";
    }
}

SDL_Gamepad* pad_added(u32 joystickId) {
    SDL_Gamepad* pad = SDL_OpenGamepad(joystickId);
    if (!pad) return nullptr;
    int slot = -1;
    for (int i = 0; i < 4; ++i)
        if (!g_pads[i]) {
            slot = i;
            break;
        }
    if (slot < 0) {
        SDL_CloseGamepad(pad);  // four controllers are in use
        return nullptr;
    }
    g_pads[slot] = pad;
    g_maskedButtons[slot] = 0;
    g_maskedAxes[slot] = 0;
    // pad_device: player 1's controller takes slot 0 whenever it connects
    const std::string& device = host_config().controls.device;
    if (slot != 0 && !device.empty() && pad_guid(pad) == device && pad_guid(g_pads[0]) != device) {
        swap_slots(0, slot);
        refresh_motors();
    }
    return pad;
}

std::string pad_removed(u32 joystickId) {
    std::string name;
    for (int i = 0; i < 4; ++i)
        if (g_pads[i] && SDL_GetGamepadID(g_pads[i]) == joystickId) {
            const char* n = SDL_GetGamepadName(g_pads[i]);
            name = n && *n ? n : "controller";
            SDL_CloseGamepad(g_pads[i]);
            g_pads[i] = nullptr;
            g_maskedButtons[i] = 0;
            g_maskedAxes[i] = 0;
        }
    return name;
}

SDL_Gamepad* pad(int slot) { return slot >= 0 && slot < 4 ? g_pads[slot] : nullptr; }

std::string pad_guid(SDL_Gamepad* pad) {
    if (!pad) return {};
    char text[33] = {};
    SDL_GUIDToString(SDL_GetGamepadGUIDForID(SDL_GetGamepadID(pad)), text, sizeof(text));
    return text;
}

void use_device() {
    const std::string& device = host_config().controls.device;
    if (device.empty() || pad_guid(g_pads[0]) == device) return;
    for (int i = 1; i < 4; ++i)
        if (g_pads[i] && pad_guid(g_pads[i]) == device) {
            swap_slots(0, i);
            refresh_motors();
            return;
        }
}

bool any_pad_input() {
    for (SDL_Gamepad* p : g_pads) {
        if (!p) continue;
        for (int b = 0; b < SDL_GAMEPAD_BUTTON_COUNT; ++b)
            if (SDL_GetGamepadButton(p, static_cast<SDL_GamepadButton>(b))) return true;
        for (int a = 0; a < SDL_GAMEPAD_AXIS_COUNT; ++a)
            if (std::abs(SDL_GetGamepadAxis(p, static_cast<SDL_GamepadAxis>(a))) >= kCaptureThreshold) return true;
    }
    return false;
}

bool is_hotkey(int hotkey, u16 scancode) {
    for (u16 k : host_config().controls.hotkeys[hotkey])
        if (k && k == scancode) return true;
    return false;
}

bool hotkey_held(int hotkey, u16 except) {
    int count = 0;
    const bool* state = SDL_GetKeyboardState(&count);
    for (u16 k : host_config().controls.hotkeys[hotkey])
        if (k && k != except && k < count && state[k]) return true;
    return false;
}

void pause_rumble(bool paused) {
    if (paused == g_rumblePaused) return;
    g_rumblePaused = paused;
    for (int i = 0; i < 4; ++i)
        if (g_pads[i] && g_rumble[i]) set_motor(g_pads[i], !paused);
}

void test_rumble() {
    const u16 level = rumble_level();
    if (g_pads[0] && level) SDL_RumbleGamepad(g_pads[0], level, level, 300);
}

void load_script(const std::string& path) {
    std::ifstream in(path);
    if (!in) {
        log_warn("cannot open input script %s", path.c_str());
        return;
    }
    std::string line;
    while (std::getline(in, line)) {
        if (line.empty() || line[0] == '#') continue;
        std::istringstream ss(line);
        ScriptEvent e{};
        std::string what;
        ss >> e.frame >> what >> e.duration;
        if (e.duration == 0) e.duration = 1;
        std::istringstream parts(what);
        std::string part;
        while (std::getline(parts, part, '+')) {
            if (part.rfind("STICK:", 0) == 0) {
                int x = 0, y = 0;
                std::sscanf(part.c_str() + 6, "%d,%d", &x, &y);
                e.stickX = static_cast<s8>(x);
                e.stickY = static_cast<s8>(y);
            } else {
                e.buttons |= button_from_name(part);
            }
        }
        g_script.push_back(e);
    }
    log_info("input script: %zu events", g_script.size());
}

}  // namespace input

void host_mask_held_inputs() {
    using namespace input;
    int count = 0;
    const bool* k = SDL_GetKeyboardState(&count);
    g_maskedKeys.clear();
    for (int i = 0; i < count && i < SDL_SCANCODE_COUNT; ++i)
        if (k[i]) g_maskedKeys.push_back(static_cast<SDL_Scancode>(i));
    for (int c = 0; c < 4; ++c) {
        g_maskedButtons[c] = 0;
        g_maskedAxes[c] = 0;
        if (!g_pads[c]) continue;
        for (int b = 0; b < SDL_GAMEPAD_BUTTON_COUNT; ++b)
            if (SDL_GetGamepadButton(g_pads[c], static_cast<SDL_GamepadButton>(b))) g_maskedButtons[c] |= 1u << b;
        for (int a = 0; a < SDL_GAMEPAD_AXIS_COUNT; ++a)
            if (std::abs(SDL_GetGamepadAxis(g_pads[c], static_cast<SDL_GamepadAxis>(a))) >= kAxisReleased)
                g_maskedAxes[c] = static_cast<u8>(g_maskedAxes[c] | (1u << a));
    }
}

void host_read_pad(int chan, PADStatus* s) {
    using namespace input;
    SDL_Gamepad* pad = g_pads[chan];
    if (chan != 0 && !pad) {
        std::memset(s, 0, sizeof(*s));
        s->err = -1;  // PAD_ERR_NO_CONTROLLER
        return;
    }
    const bool* keys = chan == 0 ? keyboard_state() : nullptr;
    PadState st;
    if (pad) read_pad_state(chan, pad, st);
    compose(chan, keys, pad ? &st : nullptr, host_frame_count(), s);
}

void host_rumble(int chan, bool on) {
    using namespace input;
    if (chan < 0 || chan >= 4) return;
    g_rumble[chan] = on;
    if (g_pads[chan] && !g_rumblePaused) set_motor(g_pads[chan], on);
}
