// Controls: bindings and their profiles, controller slots and families, the device used last, the
// button prompt state, scripted input (and the virtual test controller), the inputs masked after
// the settings menu, and host_read_pad / host_rumble.
#include "platform/input.h"

#include "common/log.h"
#include "platform/gba.h"
#include "platform/host.h"
#include "platform/sdk/dolphin.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <map>
#include <optional>
#include <sstream>
#include <utility>
#include <vector>

namespace input {
namespace {

constexpr u16 kVendorNintendo = 0x057E;
constexpr u16 kProductSwitch2Pro = 0x2069;
constexpr u16 kProductWiiRemotePlus = 0x0330;  // also the Wii U Pro Controller
constexpr u8 kWiiUProExtension = 131;          // GUID byte 15 of SDL's Wii driver (EWiiExtensionControllerType)
constexpr u8 kWiiNoExtension = 128, kWiiNunchuk = 129;
constexpr int kUseThreshold = 16000;  // a stick or trigger past this makes its controller the one used last
constexpr u64 kChordMs = 1000;        // GameCube controllers: Z + Start held this long open the menu
// Another controller takes over player 1 only when player 1's has been idle this long: tools that
// mirror a controller as a virtual Xbox one (DS4Windows, BetterJoy...) make SDL see both, and the
// two report every input at the same moment, a real hand-over does not. And when the controller it
// replaced reports an input within kEchoMs (input.h), that was the same controller seen twice (its
// report came a little later): the change is undone.
constexpr u64 kHandOverMs = 400;

SDL_Gamepad* g_pads[4] = {};
// What the port knows about the controller in each slot (found once when it connects).
struct PadInfo {
    Family family = Family::kGeneric;
    GlyphSet generic = GlyphSet::kXbox;  // a generic controller's prompts: SDL's face labels
    bool clicks = false;                 // reports the trigger clicks as misc3 / misc4 (GameCube)
};
PadInfo g_info[4];
bool g_rumble[4] = {};  // the game's motor state per channel (PADControlMotor)
bool g_rumblePaused = false;

// The device used last: the keyboard, or the controller in slot 0.
bool g_activePad = false;
bool g_anyInput = false;  // an input came from any device (until then the first controller counts)
std::optional<Family> g_testFamily;  // --test-pad-family
std::vector<std::pair<u32, Family>> g_familySwitch;  // --test-family-switch: from frame N, family F
int g_glyphOverride = -1;            // --glyphs (a Prompts value)
GlyphState g_glyphs;
u32 g_glyphGeneration = 0;
// The menu chord of GameCube controllers, per slot: since when Z and Start are held together.
u64 g_chordSince[4] = {};
bool g_chordDone[4] = {};
// Per slot: when its controller was used last (SDL ticks of a press, or a stick or trigger past
// kUseThreshold). A controller that just took slot 0 (at g_takenAt) from g_takenFrom keeps it once
// kEchoMs passed without an input from that one (the prompts and the log wait as long).
u64 g_lastUse[4] = {};
SDL_JoystickID g_takenFrom = 0;
u64 g_takenAt = 0;

// Inputs held when the settings menu closed (or at Alt+Enter): host_read_pad ignores each until it
// was released once.
std::vector<SDL_Scancode> g_maskedKeys;
u32 g_maskedButtons[4] = {};  // per pad slot: SDL_GamepadButton bits
u8 g_maskedAxes[4] = {};      // per pad slot: SDL_GamepadAxis bits
constexpr int kAxisReleased = 8000;  // a masked stick or trigger counts as released below this

// Hotkeys on a controller (pad_hotkeys). Per slot: the stick directions and triggers that are pushed (bits
// 2 * axis, + 1 for the negative direction): from kCaptureThreshold on, until they are back below this.
constexpr int kPushReleased = 14000;
u16 g_pushed[4] = {};
// The input that pressed hotkeys last (a controller SDL sees twice presses the same ones within kEchoMs).
struct {
    SDL_JoystickID id = 0;
    PadSource source;
    u32 hotkeys = 0;
    u64 at = 0;
} g_padHotkey;
// The hotkeys held (hold_pad_hotkey), with the controller's physical input.
struct PadHold {
    int hotkey;
    SDL_JoystickID id;
    PadSource source;
};
std::vector<PadHold> g_padHolds;
bool g_padLetGo[kHotkeyCount] = {};

struct ScriptEvent {
    u32 frame;
    u16 buttons;
    s8 stickX, stickY;
    u32 duration;
    u16 gba;  // GBA radar buttons (gba::Key bits)
    u16 pad2;  // controller 2's buttons (P2_ names: the developers' debug inputs, debug_controller2)
    s8 cstickX, cstickY;  // CSTICK:x,y (the C stick: auto battle's toggle)
};
std::vector<ScriptEvent> g_script;
bool g_scriptPad2 = false;  // the script presses controller 2's buttons: it counts as connected

// --test-pad: the virtual controller and its script.
struct TestPadInput {
    bool axis;
    int index;  // SDL_GamepadButton / SDL_GamepadAxis (the virtual controller's raw order)
    int value;  // raw axis value
};
struct TestPadEvent {
    u32 frame, duration;
    std::vector<TestPadInput> inputs;
};
// Each virtual controller presses the script `delay` frames late (--test-pad F@D,...: one
// controller seen twice, or a hand-over).
struct TestPad {
    SDL_Joystick* joystick;  // (nullptr while unplugged)
    Family family;
    u32 delay;
    bool buttons[SDL_GAMEPAD_BUTTON_COUNT];
    int axes[SDL_GAMEPAD_AXIS_COUNT];
};
std::vector<TestPad> g_testPads;
std::vector<TestPadEvent> g_testScript;
// What the script does besides: a key of the keyboard held (key:NAME), every controller unplugged, the window
// not in front, the mouse (mouse:X,Y the pointer there, click:X,Y with its left button held, wheel:N turned by N),
// a text typed (text:ABC).
struct TestEvent {
    enum What { kKey, kUnplug, kUnfocus, kMouse, kClick, kWheel, kText } what;
    u32 frame, duration;
    SDL_Scancode key;
    bool on;
    float x = 0.0f, y = 0.0f;  // the mouse: window pixels (kWheel: y)
    std::string text;
};
std::vector<TestEvent> g_testEvents;

const char* const kControlNames[kControlCount] = {
    "A", "B", "X", "Y", "Start", "Z", "L", "R",
    "D-pad up", "D-pad down", "D-pad left", "D-pad right",
    "Control stick up", "Control stick down", "Control stick left", "Control stick right",
    "C stick up", "C stick down", "C stick left", "C stick right", "Walk",
    "GBA A", "GBA B", "GBA L", "GBA R"};
const char* const kHotkeyNames[kHotkeyCount] = {"Fast-forward", "Screenshot", "Fullscreen", "Pause", "Quick save",
                                                "Quick load", "Photo mode"};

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

// ---- families

struct FamilyDef {
    const char* key;
    const char* name;
    // the --test-pad controller: USB IDs and name of a real one
    u16 vendor, product;
    const char* deviceName;
};
const FamilyDef kFamilies[static_cast<int>(Family::kCount)] = {
    {"keyboard", "Keyboard", 0, 0, nullptr},
    {"xbox", "Xbox controller", 0x045E, 0x0B12, "Xbox Series X Controller"},
    {"ps4", "DualShock 4", 0x054C, 0x09CC, "PS4 Controller"},
    {"ps5", "DualSense", 0x054C, 0x0CE6, "DualSense Wireless Controller"},
    {"switchpro", "Switch Pro Controller", kVendorNintendo, 0x2009, "Nintendo Switch Pro Controller"},
    {"switch2pro", "Switch 2 Pro Controller", kVendorNintendo, kProductSwitch2Pro, "Nintendo Switch 2 Pro Controller"},
    {"wiiupro", "Wii U Pro Controller", kVendorNintendo, kProductWiiRemotePlus, "Nintendo Wii U Pro Controller"},
    {"gamecube", "GameCube controller", kVendorNintendo, 0x0337, "Nintendo GameCube Controller"},
    {"generic", "Controller", 0x16C0, 0x05E1, "Generic USB Gamepad"},
};

const FamilyDef& def_of(Family f) { return kFamilies[std::min(static_cast<int>(f), static_cast<int>(Family::kCount) - 1)]; }

bool name_has(const char* name, const char* part) { return name && SDL_strcasestr(name, part) != nullptr; }

// SDL's controller type first (it also knows the real controller behind Steam Input), then the
// USB IDs and SDL's GUID, then the name.
Family detect_family(SDL_JoystickID id) {
    const u16 vendor = SDL_GetGamepadVendorForID(id), product = SDL_GetGamepadProductForID(id);
    switch (SDL_GetGamepadTypeForID(id)) {
    case SDL_GAMEPAD_TYPE_PS5: return Family::kPlayStation5;
    case SDL_GAMEPAD_TYPE_PS3:
    case SDL_GAMEPAD_TYPE_PS4: return Family::kPlayStation4;
    case SDL_GAMEPAD_TYPE_XBOX360:
    case SDL_GAMEPAD_TYPE_XBOXONE: return Family::kXbox;
    case SDL_GAMEPAD_TYPE_GAMECUBE: return Family::kGameCube;
    case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_PRO:
    case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_LEFT:
    case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_RIGHT:
    case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_PAIR:
        // (SDL names the Switch 2 Pro Controller "Nintendo Switch Pro Controller" as well)
        return vendor == kVendorNintendo && product == kProductSwitch2Pro ? Family::kSwitch2Pro : Family::kSwitchPro;
    default: break;
    }
    // the Wii U Pro Controller has the Wii Remote Plus's IDs and no SDL type of its own
    const SDL_GUID guid = SDL_GetGamepadGUIDForID(id);
    if (vendor == kVendorNintendo && product == kProductWiiRemotePlus && guid.data[15] == kWiiUProExtension)
        return Family::kWiiUPro;
    const char* name = SDL_GetGamepadNameForID(id);
    if (name_has(name, "Wii U Pro") || name_has(name, "WiiU Pro")) return Family::kWiiUPro;
    if (name_has(name, "DualSense")) return Family::kPlayStation5;
    if (name_has(name, "DualShock") || name_has(name, "PS4")) return Family::kPlayStation4;
    if (name_has(name, "Xbox") || name_has(name, "XInput")) return Family::kXbox;
    if (name_has(name, "GameCube")) return Family::kGameCube;
    if (name_has(name, "Switch 2 Pro")) return Family::kSwitch2Pro;
    if (name_has(name, "Pro Controller")) return Family::kSwitchPro;
    return Family::kGeneric;
}

// A Wii Remote (Plus) without a controller attached: SDL's Wii driver offers it as a gamepad, but
// it is no GameCube controller substitute (and Dolphin may want it).
bool is_bare_wii_remote(SDL_JoystickID id) {
    if (SDL_GetGamepadVendorForID(id) != kVendorNintendo || SDL_GetGamepadProductForID(id) != kProductWiiRemotePlus)
        return false;
    const SDL_GUID guid = SDL_GetGamepadGUIDForID(id);
    return guid.data[14] == 'h' && (guid.data[15] == kWiiNoExtension || guid.data[15] == kWiiNunchuk);
}

// ---- button names per family

struct Names {
    const char* face[4];  // south, east, west, north
    const char *back, *start, *lb, *rb, *lt, *rt, *misc1;
};
const Names& names_of(Family f) {
    static const Names xbox{{"A", "B", "X", "Y"}, "View", "Menu", "LB", "RB", "LT", "RT", "Share"};
    static const Names ps4{{"Cross", "Circle", "Square", "Triangle"}, "Share", "Options", "L1", "R1", "L2", "R2", ""};
    static const Names ps5{{"Cross", "Circle", "Square", "Triangle"}, "Create", "Options", "L1", "R1", "L2", "R2", "Mute"};
    static const Names nintendo{{"B", "A", "Y", "X"}, "-", "+", "L", "R", "ZL", "ZR", "Capture"};
    static const Names gamecube{{"A", "X", "B", "Y"}, "", "Start", "ZL", "Z", "L", "R", "Capture"};
    static const Names generic{{"A", "B", "X", "Y"}, "Back", "Start", "LB", "RB", "LT", "RT", ""};
    switch (f) {
    case Family::kXbox: return xbox;
    case Family::kPlayStation4: return ps4;
    case Family::kPlayStation5: return ps5;
    case Family::kSwitchPro:
    case Family::kSwitch2Pro:
    case Family::kWiiUPro: return nintendo;
    case Family::kGameCube: return gamecube;
    default: return generic;
    }
}

std::string with_label(const char* text, const char* label) {
    if (!label || !*label || std::strcmp(text, label) == 0) return text;
    return std::string(text) + " (" + label + ")";
}

// The menu's name of a physical controller input on a device of `family`.
std::string label_for(PadSource s, Family family) {
    const Names& n = names_of(family);
    const bool gc = family == Family::kGameCube;
    if (s.kind == PadSource::kButton) {
        const auto b = static_cast<SDL_GamepadButton>(s.index);
        switch (b) {
        case SDL_GAMEPAD_BUTTON_SOUTH:
        case SDL_GAMEPAD_BUTTON_EAST:
        case SDL_GAMEPAD_BUTTON_WEST:
        case SDL_GAMEPAD_BUTTON_NORTH: {
            static const char* const positions[] = {"south", "east", "west", "north"};
            return with_label(n.face[b - SDL_GAMEPAD_BUTTON_SOUTH], positions[b - SDL_GAMEPAD_BUTTON_SOUTH]);
        }
        case SDL_GAMEPAD_BUTTON_BACK: return with_label("Back", n.back);
        case SDL_GAMEPAD_BUTTON_GUIDE: return "Guide";
        case SDL_GAMEPAD_BUTTON_START: return with_label("Start", n.start);
        case SDL_GAMEPAD_BUTTON_LEFT_STICK: return "Left stick press (L3)";
        case SDL_GAMEPAD_BUTTON_RIGHT_STICK: return "Right stick press (R3)";
        case SDL_GAMEPAD_BUTTON_LEFT_SHOULDER: return with_label("Left shoulder", n.lb);
        case SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER: return gc ? "Z" : with_label("Right shoulder", n.rb);
        case SDL_GAMEPAD_BUTTON_DPAD_UP: return "D-pad up";
        case SDL_GAMEPAD_BUTTON_DPAD_DOWN: return "D-pad down";
        case SDL_GAMEPAD_BUTTON_DPAD_LEFT: return "D-pad left";
        case SDL_GAMEPAD_BUTTON_DPAD_RIGHT: return "D-pad right";
        case SDL_GAMEPAD_BUTTON_MISC1: return with_label("Misc 1", n.misc1);
        case SDL_GAMEPAD_BUTTON_RIGHT_PADDLE1: return "Right paddle 1";
        case SDL_GAMEPAD_BUTTON_LEFT_PADDLE1: return "Left paddle 1";
        case SDL_GAMEPAD_BUTTON_RIGHT_PADDLE2: return "Right paddle 2";
        case SDL_GAMEPAD_BUTTON_LEFT_PADDLE2: return "Left paddle 2";
        case SDL_GAMEPAD_BUTTON_TOUCHPAD: return "Touchpad";
        case SDL_GAMEPAD_BUTTON_MISC2:  // (the Switch 2 controllers' C button)
            if (gc || family == Family::kSwitch2Pro) return "Misc 2 (C)";
            break;
        case SDL_GAMEPAD_BUTTON_MISC3:
            if (gc) return "L (click)";
            break;
        case SDL_GAMEPAD_BUTTON_MISC4:
            if (gc) return "R (click)";
            break;
        default: break;
        }
        return "Misc " + std::to_string(b - SDL_GAMEPAD_BUTTON_MISC2 + 2);
    }
    if (s.kind == PadSource::kNone) return "";
    const bool minus = s.kind == PadSource::kAxisMinus;
    switch (s.index) {
    case SDL_GAMEPAD_AXIS_LEFT_TRIGGER: return gc ? "L (analog)" : with_label("Left trigger", n.lt);
    case SDL_GAMEPAD_AXIS_RIGHT_TRIGGER: return gc ? "R (analog)" : with_label("Right trigger", n.rt);
    case SDL_GAMEPAD_AXIS_LEFTX: return minus ? "Left stick left" : "Left stick right";
    case SDL_GAMEPAD_AXIS_LEFTY: return minus ? "Left stick up" : "Left stick down";
    case SDL_GAMEPAD_AXIS_RIGHTX: return gc ? (minus ? "C stick left" : "C stick right") : (minus ? "Right stick left" : "Right stick right");
    case SDL_GAMEPAD_AXIS_RIGHTY: return gc ? (minus ? "C stick up" : "C stick down") : (minus ? "Right stick up" : "Right stick down");
    default: return "";
    }
}

// ---- settings.ini syntax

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

// ---- slots

int slot_of(SDL_JoystickID id) {
    for (int i = 0; i < 4; ++i)
        if (g_pads[i] && SDL_GetGamepadID(g_pads[i]) == id) return i;
    return -1;
}

const char* pad_name(SDL_Gamepad* pad) {
    const char* n = pad ? SDL_GetGamepadName(pad) : nullptr;
    return n && *n ? n : "controller";
}

void swap_slots(int a, int b) {
    std::swap(g_pads[a], g_pads[b]);
    std::swap(g_info[a], g_info[b]);
    std::swap(g_maskedButtons[a], g_maskedButtons[b]);
    std::swap(g_maskedAxes[a], g_maskedAxes[b]);
    std::swap(g_chordSince[a], g_chordSince[b]);
    std::swap(g_chordDone[a], g_chordDone[b]);
    std::swap(g_lastUse[a], g_lastUse[b]);
    std::swap(g_pushed[a], g_pushed[b]);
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

// The input of a use event (a press, a stick or trigger past the threshold) is held on `pad` too.
bool holds_same_input(SDL_Gamepad* pad, const SDL_Event& ev) {
    if (ev.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN)
        return SDL_GetGamepadButton(pad, static_cast<SDL_GamepadButton>(ev.gbutton.button));
    if (ev.type == SDL_EVENT_GAMEPAD_AXIS_MOTION) {
        const int v = SDL_GetGamepadAxis(pad, static_cast<SDL_GamepadAxis>(ev.gaxis.axis));
        return std::abs(v) > kUseThreshold && (v < 0) == (ev.gaxis.value < 0);
    }
    return false;
}

// A controller was used: it becomes player 1's unless pad_device keeps its own one in slot 0, or
// player 1's is in use as well (pressed a moment ago, or holding this very input: the same
// controller seen twice, or two used at once).
void use_pad(SDL_JoystickID id, const SDL_Event& ev) {
    const int slot = slot_of(id);
    if (slot < 0) return;
    g_anyInput = true;
    const u64 now = SDL_GetTicks();
    if (slot != 0) {
        g_lastUse[slot] = now;
        const std::string& device = host_config().controls.device;
        if (!device.empty() && g_pads[0] && pad_guid(g_pads[0]) == device) return;
        if (id == g_takenFrom && now - g_takenAt < kEchoMs) {
            // the controller replaced a moment ago reports too: it was the same one, it stays
            swap_slots(0, slot);
            refresh_motors();
            g_takenFrom = 0;
        } else if (g_pads[0] && ((g_lastUse[0] && now - g_lastUse[0] < kHandOverMs) || holds_same_input(g_pads[0], ev))) {
            return;
        } else {
            g_takenFrom = g_pads[0] ? SDL_GetGamepadID(g_pads[0]) : 0;
            g_takenAt = now;
            swap_slots(0, slot);
            refresh_motors();
            if (!g_takenFrom) log_info("player 1: %s (%s)", pad_name(g_pads[0]), family_name(g_info[0].family));
        }
    }
    g_lastUse[0] = now;
    g_activePad = true;
}

// ---- reading a controller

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

bool row_has(const std::array<PadSource, kPadSlots>& row, PadSource s) {
    return std::find(row.begin(), row.end(), s) != row.end();
}

// A trigger and its click in one row (lefttrigger + misc3, righttrigger + misc4) on a controller
// that reports the clicks, as GameCube controllers do: the trigger gives only the analog value and
// the click only the digital press, as on the console.
bool paired_click(const std::array<PadSource, kPadSlots>& row, PadSource s) {
    if (s.kind != PadSource::kButton) return false;
    const int axis = s.index == SDL_GAMEPAD_BUTTON_MISC3   ? SDL_GAMEPAD_AXIS_LEFT_TRIGGER
                     : s.index == SDL_GAMEPAD_BUTTON_MISC4 ? SDL_GAMEPAD_AXIS_RIGHT_TRIGGER
                                                           : -1;
    return axis >= 0 && row_has(row, {PadSource::kAxisPlus, static_cast<u8>(axis)});
}
bool paired_trigger(const std::array<PadSource, kPadSlots>& row, PadSource s) {
    if (s.kind != PadSource::kAxisPlus) return false;
    const int click = s.index == SDL_GAMEPAD_AXIS_LEFT_TRIGGER    ? SDL_GAMEPAD_BUTTON_MISC3
                      : s.index == SDL_GAMEPAD_AXIS_RIGHT_TRIGGER ? SDL_GAMEPAD_BUTTON_MISC4
                                                                  : -1;
    return click >= 0 && row_has(row, {PadSource::kButton, static_cast<u8>(click)});
}

bool swaps_faces(Family family) {
    return host_config().controls.nintendoByLabel && nintendo_layout(family);
}

// The PADStatus of a channel from the keyboard (`keys`: channel 0 only, else nullptr), the input
// script and a controller (`pad`, nullptr: none; its family picks the binding profile). With the
// default bindings this is the original fixed mapping.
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
                if (e.cstickX) cx = e.cstickX;
                if (e.cstickY) cy = e.cstickY;
            }
        }
    }
    if (chan == 1) {
        for (const ScriptEvent& e : g_script)
            if (frame >= e.frame && frame < e.frame + e.duration) b |= e.pad2;
    }
    u8 tl = (b & PAD_TRIGGER_L) ? 200 : 0, tr = (b & PAD_TRIGGER_R) ? 200 : 0;
    if (pad) {
        const PadInfo& info = g_info[chan];
        const Profile profile = profile_of(info.family);
        const PadBindings& pb = bind.profiles[profile];
        const bool swap = profile == kProfileStandard && swaps_faces(info.family);
        // a controller stick replaces the keys' tilt when it is tilted further
        int ax = 0, ay = 0;
        if (stick_value(*pad, pb.stick, bind.deadzone, ax, ay) && ax * ax + ay * ay > sx * sx + sy * sy) {
            sx = ax;
            sy = ay;
        }
        if (stick_value(*pad, pb.cstick, bind.deadzone, ax, ay) && ax * ax + ay * ay > cx * cx + cy * cy) {
            cx = ax;
            cy = ay;
        }
        for (int c = 0; c < kPadControlCount; ++c) {
            const auto& row = pb.pad[c];
            for (const PadSource& bound : row) {
                const PadSource src = swap ? physical_source(bound, info.family) : bound;
                if (src.kind == PadSource::kButton) {
                    if (!pad->buttons[src.index]) continue;
                    b |= kControlBits[c];
                    if (info.clicks && paired_click(row, bound)) continue;  // the trigger gives the analog value
                    // a button on L or R is a full digital press: analog 200, like the keyboard
                    if (c == kL && tl < 200) tl = 200;
                    if (c == kR && tr < 200) tr = 200;
                } else if (src.kind != PadSource::kNone) {
                    // a trigger or stick direction: its analog value, digital above 200 of 255
                    const int v = axis_part(*pad, src) * 255 / 32767;
                    if (c == kL && v > tl) tl = static_cast<u8>(v);
                    if (c == kR && v > tr) tr = static_cast<u8>(v);
                    if (v > 200 && !(info.clicks && paired_trigger(row, bound))) b |= kControlBits[c];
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

// ---- button prompts

GlyphSet set_of_family(Family f, GlyphSet generic) {
    switch (f) {
    case Family::kKeyboard: return GlyphSet::kKeyboard;
    case Family::kXbox: return GlyphSet::kXbox;
    case Family::kPlayStation4:
    case Family::kPlayStation5: return GlyphSet::kPlayStation;
    case Family::kSwitchPro:
    case Family::kSwitch2Pro:
    case Family::kWiiUPro: return GlyphSet::kNintendo;
    case Family::kGameCube: return GlyphSet::kGameCube;
    default: return generic;
    }
}

// The controller whose bindings the prompts show: the device used last, or with the keyboard
// player 1's controller (a standard one when none is connected).
Family binding_family(Family active) {
    if (active != Family::kKeyboard) return active;
    return g_pads[0] ? g_info[0].family : Family::kGeneric;
}

// The bindings of a device of `device`'s family, resolved to its physical inputs.
void resolve_bindings(GlyphState& g, Family device) {
    const Bindings& bind = host_config().controls;
    const Profile profile = profile_of(device);
    const PadBindings& pb = bind.profiles[profile];
    for (int c = 0; c < kPadControlCount; ++c)
        for (int i = 0; i < kPadSlots; ++i)
            g.pad[c][i] = profile == kProfileStandard ? physical_source(pb.pad[c][i], device) : pb.pad[c][i];
    g.stick = pb.stick;
    g.cstick = pb.cstick;
    for (int c = 0; c < kControlCount; ++c) g.key[c] = bind.keys[c][0];
}

GlyphState compute_glyphs() {
    const HostConfig& config = host_config();
    const Bindings& bind = config.controls;
    GlyphState g;
    g.family = active_family();
    int prompts = g_glyphOverride >= 0 ? g_glyphOverride : bind.prompts;
    // automated runs keep the game's own images (comparison screenshots), unless --glyphs
    if (config.automated && g_glyphOverride < 0) prompts = kPromptsGameCube;
    switch (prompts) {
    case kPromptsGameCube: g.set = GlyphSet::kGameCube; break;
    case kPromptsXbox: g.set = GlyphSet::kXbox; break;
    case kPromptsPlayStation: g.set = GlyphSet::kPlayStation; break;
    case kPromptsNintendo: g.set = GlyphSet::kNintendo; break;
    case kPromptsKeyboard: g.set = GlyphSet::kKeyboard; break;
    default: {
        const bool real = !g_testFamily && g_activePad && g_pads[0];
        g.set = set_of_family(g.family, real ? g_info[0].generic : GlyphSet::kXbox);
        break;
    }
    }
    resolve_bindings(g, binding_family(g.family));
    return g;
}

// "button prompts: PlayStation, device DualSense: A=Cross B=Circle..." (the bindings named as on
// the device used last; keys for the keyboard)
void log_glyphs(const GlyphState& g) {
    std::string text;
    const GlyphSet names = set_of_family(binding_family(g.family), g_activePad && g_pads[0] ? g_info[0].generic : GlyphSet::kXbox);
    for (int c : {kA, kB, kX, kY, kZ, kL, kR, kStart}) {
        std::string what = "-";
        if (g.family == Family::kKeyboard) {
            if (g.key[c]) what = key_label(g.key[c]);
        } else if (g.pad[c][0].kind != PadSource::kNone) {
            what = glyph_label(names, g.pad[c][0]);
        }
        text += std::string(" ") + kControlNames[c] + "=" + what;
    }
    log_info("button prompts: %s, device %s:%s", glyph_set_name(g.set), family_name(g.family), text.c_str());
}

// ---- the virtual test controller (--test-pad)

bool parse_test_input(const std::string& part, TestPadInput& out) {
    const size_t eq = part.find('=');
    const std::string name = part.substr(0, eq);
    const SDL_GamepadAxis axis = SDL_GetGamepadAxisFromString(name.c_str());
    if (axis != SDL_GAMEPAD_AXIS_INVALID) {
        const bool trigger = axis == SDL_GAMEPAD_AXIS_LEFT_TRIGGER || axis == SDL_GAMEPAD_AXIS_RIGHT_TRIGGER;
        int v = 32767;
        if (eq != std::string::npos) v = std::atoi(part.c_str() + eq + 1);
        // a virtual trigger's raw range is the full axis; the gamepad value 0..32767 maps onto it
        if (trigger) v = std::clamp(v, 0, 32767) * 2 - 32767;
        out = {true, axis, std::clamp(v, -32768, 32767)};
        return true;
    }
    const SDL_GamepadButton b = SDL_GetGamepadButtonFromString(name.c_str());
    if (b == SDL_GAMEPAD_BUTTON_INVALID) return false;
    out = {false, b, 1};
    return true;
}

void load_test_script(const std::string& path) {
    std::ifstream in(path);
    if (!in) {
        log_warn("cannot open test controller script %s", path.c_str());
        return;
    }
    std::string line;
    while (std::getline(in, line)) {
        if (line.empty() || line[0] == '#') continue;
        std::istringstream ss(line);
        TestPadEvent e{};
        std::string what;
        if (line[0] == 'P') {  // (P12: the 12th paused frame)
            ss.ignore();
            host_config().testPausedInput = true;
        }
        ss >> e.frame >> what >> e.duration;
        if (line[0] == 'P') e.frame += kPausedFrame;
        if (e.duration == 0) e.duration = 1;
        std::istringstream parts(what);
        std::string part;
        while (std::getline(parts, part, '+')) {
            if (part.rfind("key:", 0) == 0) {
                std::replace(part.begin(), part.end(), '_', ' ');  // (Left_Ctrl)
                g_testEvents.push_back({TestEvent::kKey, e.frame, e.duration, SDL_GetScancodeFromName(part.c_str() + 4), false});
                continue;
            }
            if (float x = 0.0f, y = 0.0f; std::sscanf(part.c_str(), "mouse:%f,%f", &x, &y) == 2 ||
                                          std::sscanf(part.c_str(), "click:%f,%f", &x, &y) == 2 ||
                                          std::sscanf(part.c_str(), "wheel:%f", &y) == 1) {
                g_testEvents.push_back({part[0] == 'm' ? TestEvent::kMouse : part[0] == 'c' ? TestEvent::kClick : TestEvent::kWheel,
                                        e.frame, e.duration, SDL_SCANCODE_UNKNOWN, false, x, y, {}});
                continue;
            }
            if (part.rfind("text:", 0) == 0) {
                g_testEvents.push_back({TestEvent::kText, e.frame, e.duration, SDL_SCANCODE_UNKNOWN, false, 0.0f, 0.0f,
                                        part.substr(5)});
                continue;
            }
            if (part == "unplug" || part == "unfocus") {
                g_testEvents.push_back({part == "unplug" ? TestEvent::kUnplug : TestEvent::kUnfocus, e.frame, e.duration,
                                        SDL_SCANCODE_UNKNOWN, false});
                continue;
            }
            TestPadInput input{};
            if (parse_test_input(part, input)) e.inputs.push_back(input);
            else log_warn("test controller script: unknown input %s", part.c_str());
        }
        g_testScript.push_back(e);
    }
    log_info("test controller script: %zu events", g_testScript.size());
}

// --test-pad-feedback: what a virtual controller gets from pad_feedback.h, in the log (the
// controller's slot in the order of --test-pad is the userdata).
const char* test_pad_tag(void* userdata) {
    static const char* const tags[] = {"#1", "#2", "#3", "#4"};
    return tags[reinterpret_cast<std::uintptr_t>(userdata) & 3];
}
bool SDLCALL test_pad_led(void* userdata, Uint8 r, Uint8 g, Uint8 b) {
    log_info("test controller %s: frame %u: light bar %u %u %u", test_pad_tag(userdata), host_frame_count(), r, g, b);
    return true;
}
bool SDLCALL test_pad_effect(void* userdata, const void* data, int size) {
    const u8* d = static_cast<const u8*>(data);
    std::string hex;
    char byte[4];
    for (int i = 0; i < size; ++i) {
        std::snprintf(byte, sizeof(byte), "%02x", d[i]);
        if (i == 10 || i == 21 || i == 32) hex += " |";  // the right and the left trigger effect
        if (i) hex += ' ';
        hex += byte;
    }
    log_info("test controller %s: frame %u: effect report (%d bytes) %s", test_pad_tag(userdata), host_frame_count(),
             size, hex.c_str());
    return true;
}
bool SDLCALL test_pad_trigger_rumble(void* userdata, Uint16 left, Uint16 right) {
    log_info("test controller %s: frame %u: trigger rumble %u %u", test_pad_tag(userdata), host_frame_count(), left,
             right);
    return true;
}

// The virtual controller of `family`, plugged in as the `index`th of --test-pad.
SDL_Joystick* plug_test_pad(Family family, u32 delay, size_t index) {
    const FamilyDef& d = def_of(family == Family::kKeyboard ? Family::kGeneric : family);
    SDL_VirtualJoystickDesc desc;
    SDL_INIT_INTERFACE(&desc);
    desc.type = SDL_JOYSTICK_TYPE_GAMEPAD;
    desc.vendor_id = d.vendor;
    desc.product_id = d.product;
    // every button and axis, so the raw indices are the SDL_GamepadButton / SDL_GamepadAxis values;
    // the trigger clicks (misc3 / misc4, the last ones) only on a GameCube controller
    const int buttons = family == Family::kGameCube ? SDL_GAMEPAD_BUTTON_COUNT : SDL_GAMEPAD_BUTTON_MISC3;
    desc.naxes = SDL_GAMEPAD_AXIS_COUNT;
    desc.nbuttons = static_cast<Uint16>(buttons);
    desc.button_mask = (1u << buttons) - 1;
    desc.axis_mask = (1u << SDL_GAMEPAD_AXIS_COUNT) - 1;
    desc.name = d.deviceName;
    if (host_config().testPadFeedback) {
        // (the light bar, the trigger effects and the trigger motors only then: SDL reports the
        // capabilities from these callbacks)
        desc.userdata = reinterpret_cast<void*>(static_cast<std::uintptr_t>(index));
        desc.SetLED = test_pad_led;
        desc.SendEffect = test_pad_effect;
        desc.RumbleTriggers = test_pad_trigger_rumble;
    }
    const SDL_JoystickID id = SDL_AttachVirtualJoystick(&desc);
    if (!id) {
        log_warn("test controller: %s", SDL_GetError());
        return nullptr;
    }
    log_info("test controller: %s (%04x:%04x)%s", d.deviceName, d.vendor, d.product,
             delay ? (" " + std::to_string(delay) + " frames late").c_str() : "");
    return SDL_OpenJoystick(id);
}

// Nothing pressed, as a controller comes.
void release_test_pad(TestPad& pad) {
    std::memset(pad.buttons, 0, sizeof(pad.buttons));
    for (int a = 0; a < SDL_GAMEPAD_AXIS_COUNT; ++a)
        pad.axes[a] = a == SDL_GAMEPAD_AXIS_LEFT_TRIGGER || a == SDL_GAMEPAD_AXIS_RIGHT_TRIGGER ? -32768 : 0;
}

void attach_test_pad(Family family, u32 delay) {
    TestPad pad{plug_test_pad(family, delay, g_testPads.size()), family, delay, {}, {}};
    if (!pad.joystick) return;
    release_test_pad(pad);
    g_testPads.push_back(pad);
}

// A line of the script that is no controller input begins or ends.
void test_event(const TestEvent& e, u32 frame) {
    SDL_Event ev{};
    switch (e.what) {
    case TestEvent::kKey:
        ev.type = e.on ? SDL_EVENT_KEY_DOWN : SDL_EVENT_KEY_UP;
        ev.key.windowID = SDL_GetWindowID(host_window());
        ev.key.scancode = e.key;
        ev.key.key = SDL_GetKeyFromScancode(e.key, SDL_KMOD_NONE, false);
        ev.key.down = e.on;
        if (e.on && e.key == SDL_SCANCODE_LCTRL) ev.key.mod = SDL_KMOD_LCTRL;    // (the settings menu reads them)
        if (e.on && e.key == SDL_SCANCODE_LSHIFT) ev.key.mod = SDL_KMOD_LSHIFT;
        SDL_PushEvent(&ev);
        log_info("test: frame %u: key %s %s", frame, SDL_GetScancodeName(e.key), e.on ? "down" : "up");
        break;
    case TestEvent::kUnplug:
        for (TestPad& pad : g_testPads) {
            if (e.on == !pad.joystick) continue;
            if (e.on) {
                const SDL_JoystickID id = SDL_GetJoystickID(pad.joystick);
                SDL_CloseJoystick(pad.joystick);
                SDL_DetachVirtualJoystick(id);
                pad.joystick = nullptr;
            } else {
                pad.joystick = plug_test_pad(pad.family, pad.delay, static_cast<size_t>(&pad - g_testPads.data()));
                release_test_pad(pad);
            }
        }
        log_info("test: frame %u: controllers %s", frame, e.on ? "unplugged" : "plugged in");
        break;
    case TestEvent::kUnfocus:
        ev.type = e.on ? SDL_EVENT_WINDOW_FOCUS_LOST : SDL_EVENT_WINDOW_FOCUS_GAINED;
        ev.window.windowID = SDL_GetWindowID(host_window());
        SDL_PushEvent(&ev);
        log_info("test: frame %u: the window %s", frame, e.on ? "lost the focus" : "has the focus again");
        break;
    case TestEvent::kMouse:
    case TestEvent::kClick:
        if (e.on) {
            ev.type = SDL_EVENT_MOUSE_MOTION;
            ev.motion.windowID = SDL_GetWindowID(host_window());
            ev.motion.x = e.x;
            ev.motion.y = e.y;
            SDL_PushEvent(&ev);
        }
        if (e.what == TestEvent::kMouse) break;
        ev = {};
        ev.type = e.on ? SDL_EVENT_MOUSE_BUTTON_DOWN : SDL_EVENT_MOUSE_BUTTON_UP;
        ev.button.windowID = SDL_GetWindowID(host_window());
        ev.button.button = SDL_BUTTON_LEFT;
        ev.button.down = e.on;
        ev.button.clicks = 1;
        ev.button.x = e.x;
        ev.button.y = e.y;
        SDL_PushEvent(&ev);
        break;
    case TestEvent::kWheel:
        if (!e.on) break;
        ev.type = SDL_EVENT_MOUSE_WHEEL;
        ev.wheel.windowID = SDL_GetWindowID(host_window());
        ev.wheel.y = e.y;
        SDL_PushEvent(&ev);
        break;
    case TestEvent::kText:
        if (!e.on) break;
        ev.type = SDL_EVENT_TEXT_INPUT;
        ev.text.windowID = SDL_GetWindowID(host_window());
        ev.text.text = e.text.c_str();  // (g_testEvents keeps it)
        SDL_PushEvent(&ev);
        break;
    }
}

}  // namespace

// ---- families and profiles

const char* family_name(Family f) { return def_of(f).name; }
const char* family_key(Family f) { return def_of(f).key; }

bool parse_family(const std::string& text, Family& out) {
    for (int i = 0; i < static_cast<int>(Family::kCount); ++i)
        if (same_text(text, kFamilies[i].key)) {
            out = static_cast<Family>(i);
            return true;
        }
    return false;
}

bool nintendo_layout(Family f) {
    return f == Family::kSwitchPro || f == Family::kSwitch2Pro || f == Family::kWiiUPro;
}

Profile profile_of(Family f) { return f == Family::kGameCube ? kProfileGameCube : kProfileStandard; }

const char* profile_name(Profile p) { return p == kProfileGameCube ? "GameCube controllers" : "Standard controllers"; }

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

bool parse_gba_layer(const std::string& text, PadSource& source) {
    const std::string t = trim(text);
    if (t.empty()) {
        source = {};
        return true;
    }
    if (same_text(t, "back")) {
        source = {PadSource::kButton, static_cast<u8>(SDL_GAMEPAD_BUTTON_BACK)};
        return true;
    }
    return parse_source(t, source);
}

std::string format_gba_layer(PadSource source) { return source.kind == PadSource::kNone ? std::string() : source_name(source); }

bool parse_guid(const std::string& text) {
    if (text.empty()) return true;
    return text.size() == 32 &&
           std::all_of(text.begin(), text.end(), [](char c) { return std::isxdigit(static_cast<unsigned char>(c)) != 0; });
}

std::string key_label(u16 scancode) {
    SDL_Keycode key = SDL_GetKeyFromScancode(static_cast<SDL_Scancode>(scancode), SDL_KMOD_NONE, false);
    if (key == 0xFFFD) key = host_key_character(scancode);  // (SDL found no single character)
    const char* name = key != SDLK_UNKNOWN ? SDL_GetKeyName(key) : nullptr;
    if (name && *name) return name;
    return scancode_name(scancode);
}

Family label_family(Profile profile) {
    if (g_testFamily && *g_testFamily != Family::kKeyboard && profile_of(*g_testFamily) == profile) return *g_testFamily;
    for (int i = 0; i < 4; ++i)
        if (g_pads[i] && profile_of(g_info[i].family) == profile) return g_info[i].family;
    return profile == kProfileGameCube ? Family::kGameCube : Family::kGeneric;
}

PadSource physical_source(PadSource s, Family family) {
    if (s.kind == PadSource::kButton && s.index <= SDL_GAMEPAD_BUTTON_NORTH && swaps_faces(family))
        s.index ^= 1;  // south <-> east, west <-> north
    return s;
}

std::string source_label(PadSource s, Profile profile) {
    const Family family = label_family(profile);
    return label_for(profile == kProfileStandard ? physical_source(s, family) : s, family);
}

// ---- controller slots

SDL_Gamepad* pad_added(u32 joystickId) {
    if (slot_of(joystickId) >= 0) return nullptr;  // (already open)
    if (is_bare_wii_remote(joystickId)) {
        log_info("controller ignored: %s (a Wii Remote without a controller attached)",
                 SDL_GetGamepadNameForID(joystickId) ? SDL_GetGamepadNameForID(joystickId) : "Wii Remote");
        return nullptr;
    }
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
    PadInfo& info = g_info[slot];
    info.family = detect_family(joystickId);
    info.clicks = SDL_GamepadHasButton(pad, SDL_GAMEPAD_BUTTON_MISC3) && SDL_GamepadHasButton(pad, SDL_GAMEPAD_BUTTON_MISC4);
    info.generic = SDL_GetGamepadButtonLabel(pad, SDL_GAMEPAD_BUTTON_SOUTH) == SDL_GAMEPAD_BUTTON_LABEL_CROSS
                       ? GlyphSet::kPlayStation
                       : GlyphSet::kXbox;
    g_maskedButtons[slot] = 0;
    g_maskedAxes[slot] = 0;
    g_chordSince[slot] = 0;
    g_chordDone[slot] = false;
    g_lastUse[slot] = 0;
    g_pushed[slot] = 0;
    log_info("controller: %s (%04x:%04x, %s%s), slot %d", pad_name(pad), SDL_GetGamepadVendor(pad),
             SDL_GetGamepadProduct(pad), family_name(info.family), info.clicks ? ", trigger clicks" : "", slot);
    // pad_device: player 1's controller takes slot 0 whenever it connects
    const std::string& device = host_config().controls.device;
    if (slot != 0 && !device.empty() && pad_guid(pad) == device && pad_guid(g_pads[0]) != device) {
        swap_slots(0, slot);
        refresh_motors();
        slot = 0;
    }
    // before any input the first controller counts as the device used last
    if (slot == 0 && !g_anyInput) g_activePad = true;
    return pad;
}

std::string pad_removed(u32 joystickId) {
    std::string name;
    for (int i = 0; i < 4; ++i)
        if (g_pads[i] && SDL_GetGamepadID(g_pads[i]) == joystickId) {
            name = pad_name(g_pads[i]);
            SDL_CloseGamepad(g_pads[i]);
            g_pads[i] = nullptr;
            g_info[i] = {};
            g_maskedButtons[i] = 0;
            g_maskedAxes[i] = 0;
            g_chordSince[i] = 0;
            g_chordDone[i] = false;
            g_lastUse[i] = 0;
            g_pushed[i] = 0;
        }
    if (joystickId == g_takenFrom) g_takenFrom = 0;
    return name;
}

SDL_Gamepad* pad(int slot) { return slot >= 0 && slot < 4 ? g_pads[slot] : nullptr; }

Family pad_family(int slot) { return slot >= 0 && slot < 4 && g_pads[slot] ? g_info[slot].family : Family::kGeneric; }

Family family_of_id(u32 joystickId) {
    const int slot = slot_of(joystickId);
    return slot >= 0 ? g_info[slot].family : Family::kGeneric;
}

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

// ---- hotkeys on a controller: what the functions of the end of this file need

namespace {
// An input of a controller is pressed, a stick direction or trigger past `threshold`.
bool source_held(SDL_Gamepad* pad, PadSource s, int threshold) {
    if (s.kind == PadSource::kButton) return SDL_GetGamepadButton(pad, static_cast<SDL_GamepadButton>(s.index));
    if (s.kind == PadSource::kNone) return false;
    const Sint16 v = SDL_GetGamepadAxis(pad, static_cast<SDL_GamepadAxis>(s.index));
    return (s.kind == PadSource::kAxisMinus ? -v : v) > threshold;
}

// The physical input that a hotkey has on controllers of `family`.
PadSource hotkey_source(int hotkey, Family family) {
    const Profile profile = profile_of(family);
    const PadSource s = host_config().controls.profiles[profile].hotkeys[hotkey];
    return profile == kProfileStandard ? physical_source(s, family) : s;
}

// The direction of a stick or trigger that this motion pushes past the threshold (kNone: none, or it was before).
PadSource newly_pushed(int slot, int axis, int value) {
    PadSource pushed;
    for (const u8 kind : {PadSource::kAxisPlus, PadSource::kAxisMinus}) {
        const u16 bit = static_cast<u16>(1u << (2 * axis + (kind == PadSource::kAxisMinus ? 1 : 0)));
        const int part = kind == PadSource::kAxisMinus ? -value : value;
        if (part >= kCaptureThreshold && !(g_pushed[slot] & bit)) {
            g_pushed[slot] |= bit;
            pushed = {kind, static_cast<u8>(axis)};
        } else if (part < kPushReleased) {
            g_pushed[slot] = static_cast<u16>(g_pushed[slot] & ~bit);
        }
    }
    return pushed;
}

template <typename Ended>
void end_holds(Ended ended) {
    std::erase_if(g_padHolds, [&](const PadHold& h) {
        const bool over = ended(h);
        if (over) g_padLetGo[h.hotkey] = true;
        return over;
    });
}

// Z or Start of a GameCube controller: held together they open the settings menu.
bool in_menu_chord(PadSource s) {
    return s.kind == PadSource::kButton && (s.index == SDL_GAMEPAD_BUTTON_START || s.index == SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER);
}
}  // namespace

// ---- the device used last

void note_event(const SDL_Event& ev) {
    switch (ev.type) {
    case SDL_EVENT_KEY_DOWN: {
        // only keys that play: F1, F12, fast-forward and the other hotkeys keep the prompts as they are
        if (ev.key.repeat) break;
        const u16 sc = static_cast<u16>(ev.key.scancode);
        const Bindings& bind = host_config().controls;
        // (the GBA radar's keys are no game input)
        const bool plays = std::any_of(bind.keys.begin(), bind.keys.begin() + kGbaA, [&](const std::array<u16, kKeySlots>& keys) {
            return std::find(keys.begin(), keys.end(), sc) != keys.end();
        });
        if (!plays || sc == 0) break;
        g_anyInput = true;
        g_activePad = false;
        break;
    }
    case SDL_EVENT_GAMEPAD_BUTTON_DOWN: use_pad(ev.gbutton.which, ev); break;
    case SDL_EVENT_GAMEPAD_AXIS_MOTION:
        if (std::abs(static_cast<int>(ev.gaxis.value)) > kUseThreshold) use_pad(ev.gaxis.which, ev);
        break;
    case SDL_EVENT_GAMEPAD_TOUCHPAD_DOWN: use_pad(ev.gtouchpad.which, ev); break;
    default: break;
    }
}

bool frame_update() {
    bool chord = false;
    const u64 now = SDL_GetTicks();
    for (int i = 0; i < 4; ++i) {
        if (!g_pads[i] || g_info[i].family != Family::kGameCube) continue;
        const bool held = SDL_GetGamepadButton(g_pads[i], SDL_GAMEPAD_BUTTON_START) &&
                          SDL_GetGamepadButton(g_pads[i], SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER);
        if (!held) {
            g_chordSince[i] = 0;
            g_chordDone[i] = false;
            continue;
        }
        if (!g_chordSince[i]) {
            // the chord is no game input: Z and Start count as released until each is let go
            g_chordSince[i] = now;
            g_maskedButtons[i] |= (1u << SDL_GAMEPAD_BUTTON_START) | (1u << SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER);
            // (a hotkey held with one of them ends)
            end_holds([id = SDL_GetGamepadID(g_pads[i])](const PadHold& h) { return h.id == id && in_menu_chord(h.source); });
        }
        if (!g_chordDone[i] && now - g_chordSince[i] >= kChordMs) {
            g_chordDone[i] = true;
            chord = true;
            log_info("settings menu chord (Z + Start) on %s", pad_name(g_pads[i]));
        }
    }
    // a controller that took player 1's slot: kept once the one it replaced stayed quiet (until
    // then the prompts stay as they are)
    if (g_takenFrom) {
        if (now - g_takenAt < kEchoMs) return chord;
        g_takenFrom = 0;
        if (g_pads[0]) log_info("player 1: %s (%s)", pad_name(g_pads[0]), family_name(g_info[0].family));
    }
    const GlyphState g = compute_glyphs();
    const bool first = g_glyphGeneration == 0;
    if (first || !(g == g_glyphs)) {
        const bool announce = first || g.set != g_glyphs.set || g.family != g_glyphs.family;
        // another device whose images are the same (DualShock 4 and DualSense, Switch Pro and
        // Switch 2 Pro...): nothing to redraw
        const bool redraw = first || g.set != g_glyphs.set || g.pad != g_glyphs.pad || g.stick != g_glyphs.stick ||
                            g.cstick != g_glyphs.cstick || g.key != g_glyphs.key;
        g_glyphs = g;
        if (redraw) ++g_glyphGeneration;
        if (announce) log_glyphs(g);
    }
    return chord;
}

Family active_family() {
    if (g_testFamily) return *g_testFamily;
    return g_activePad && g_pads[0] ? g_info[0].family : Family::kKeyboard;
}

Profile active_profile() { return profile_of(binding_family(active_family())); }

// ---- the GBA radar's buttons

namespace {
bool g_gbaLayerUsed = false;  // an input of the GBA layer pressed a GBA button (gba_layer_used)

// The GBA layer of player 1's controller: while its button is held, the GBA bits of the layer's
// inputs that are pressed, each masked for the game until it is released.
u16 gba_layer() {
    SDL_Gamepad* pad = g_pads[0];
    if (!pad) return 0;
    const Profile profile = profile_of(g_info[0].family);
    const PadBindings& pb = host_config().controls.profiles[profile];
    const bool swap = profile == kProfileStandard && swaps_faces(g_info[0].family);
    if (!source_held(pad, pb.gba[kGbaLayer][0], kCaptureThreshold)) return 0;
    static const u16 kPadBits[kGbaPadCount] = {0, 0x001, 0x002, 0x200, 0x100};
    u16 keys = 0;
    for (int c = kGbaPadA; c < kGbaPadCount; ++c)
        for (const PadSource& bound : pb.gba[c]) {
            const PadSource src = swap ? physical_source(bound, g_info[0].family) : bound;
            if (src.kind == PadSource::kNone || !source_held(pad, src, kCaptureThreshold)) continue;
            keys |= kPadBits[c];
            if (src.kind == PadSource::kButton) g_maskedButtons[0] |= 1u << src.index;
            else g_maskedAxes[0] = static_cast<u8>(g_maskedAxes[0] | (1u << src.index));
        }
    if (keys) g_gbaLayerUsed = true;
    return keys;
}

// Player 1's controller holds the layer button, and this input presses a GBA button meanwhile (no hotkey).
bool gba_layer_takes(PadSource s) {
    const Profile profile = profile_of(g_info[0].family);
    const PadBindings& pb = host_config().controls.profiles[profile];
    if (!source_held(g_pads[0], pb.gba[kGbaLayer][0], kCaptureThreshold)) return false;
    for (int c = kGbaPadA; c < kGbaPadCount; ++c)
        for (const PadSource& bound : pb.gba[c])
            if ((profile == kProfileStandard ? physical_source(bound, g_info[0].family) : bound) == s) return true;
    return false;
}
}  // namespace

bool gba_layer_used() {
    const bool used = g_gbaLayerUsed;
    g_gbaLayerUsed = false;
    return used;
}

u16 gba_buttons(u32 frame) {
    const Bindings& bind = host_config().controls;
    u16 keys = 0;
    const bool* k = keyboard_state();
    static const u16 kKeyBits[4] = {0x001, 0x002, 0x200, 0x100};  // A, B, L, R
    for (int c = kGbaA; c <= kGbaR; ++c)
        for (u16 sc : bind.keys[c])
            if (sc && k[sc]) keys |= kKeyBits[c - kGbaA];
    for (const ScriptEvent& e : g_script)
        if (frame >= e.frame && frame < e.frame + e.duration) keys |= e.gba;
    return keys | gba_layer();
}

bool gba_layer_is_back(u32 joystickId) {
    const PadSource layer = host_config().controls.profiles[profile_of(family_of_id(joystickId))].gba[kGbaLayer][0];
    return layer == PadSource{PadSource::kButton, static_cast<u8>(SDL_GAMEPAD_BUTTON_BACK)};
}

// ---- button prompts

const char* glyph_set_name(GlyphSet set) {
    switch (set) {
    case GlyphSet::kXbox: return "Xbox";
    case GlyphSet::kPlayStation: return "PlayStation";
    case GlyphSet::kNintendo: return "Nintendo";
    case GlyphSet::kKeyboard: return "Keyboard";
    default: return "GameCube";
    }
}

const GlyphState& glyphs() { return g_glyphs; }

u32 glyph_generation() { return g_glyphGeneration; }

GlyphState glyph_state_for(Family family) {
    GlyphState g;
    g.family = family;
    g.set = set_of_family(family, GlyphSet::kXbox);
    resolve_bindings(g, family == Family::kKeyboard ? Family::kGeneric : family);
    return g;
}

std::string glyph_label(GlyphSet set, PadSource s) {
    const Family f = set == GlyphSet::kPlayStation ? Family::kPlayStation4
                     : set == GlyphSet::kNintendo  ? Family::kSwitchPro
                     : set == GlyphSet::kGameCube  ? Family::kGameCube
                                                   : Family::kXbox;
    const Names& n = names_of(f);
    const bool gc = set == GlyphSet::kGameCube;
    if (s.kind == PadSource::kButton) {
        switch (s.index) {
        case SDL_GAMEPAD_BUTTON_SOUTH:
        case SDL_GAMEPAD_BUTTON_EAST:
        case SDL_GAMEPAD_BUTTON_WEST:
        case SDL_GAMEPAD_BUTTON_NORTH: return n.face[s.index];
        case SDL_GAMEPAD_BUTTON_BACK: return n.back;
        case SDL_GAMEPAD_BUTTON_GUIDE: return "Home";
        case SDL_GAMEPAD_BUTTON_START: return n.start;
        case SDL_GAMEPAD_BUTTON_LEFT_STICK: return set == GlyphSet::kPlayStation ? "L3" : "LS";
        case SDL_GAMEPAD_BUTTON_RIGHT_STICK: return set == GlyphSet::kPlayStation ? "R3" : "RS";
        case SDL_GAMEPAD_BUTTON_LEFT_SHOULDER: return n.lb;
        case SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER: return n.rb;
        case SDL_GAMEPAD_BUTTON_DPAD_UP: return "Up";
        case SDL_GAMEPAD_BUTTON_DPAD_DOWN: return "Down";
        case SDL_GAMEPAD_BUTTON_DPAD_LEFT: return "Left";
        case SDL_GAMEPAD_BUTTON_DPAD_RIGHT: return "Right";
        case SDL_GAMEPAD_BUTTON_TOUCHPAD: return "Touchpad";
        case SDL_GAMEPAD_BUTTON_MISC1: return "M1";
        case SDL_GAMEPAD_BUTTON_RIGHT_PADDLE1: return "P1";
        case SDL_GAMEPAD_BUTTON_RIGHT_PADDLE2: return "P2";
        case SDL_GAMEPAD_BUTTON_LEFT_PADDLE1: return "P3";
        case SDL_GAMEPAD_BUTTON_LEFT_PADDLE2: return "P4";
        case SDL_GAMEPAD_BUTTON_MISC3: return gc ? "L" : "M3";
        case SDL_GAMEPAD_BUTTON_MISC4: return gc ? "R" : "M4";
        default: return "M" + std::to_string(s.index - SDL_GAMEPAD_BUTTON_MISC2 + 2);
        }
    }
    if (s.kind == PadSource::kNone) return "";
    switch (s.index) {
    case SDL_GAMEPAD_AXIS_LEFT_TRIGGER: return n.lt;
    case SDL_GAMEPAD_AXIS_RIGHT_TRIGGER: return n.rt;
    case SDL_GAMEPAD_AXIS_LEFTX:
    case SDL_GAMEPAD_AXIS_LEFTY: return gc ? "Stick" : "LS";
    default: return gc ? "C" : "RS";
    }
}

// ---- hotkeys, rumble

bool is_hotkey(int hotkey, u16 scancode) {
    for (u16 k : host_config().controls.hotkeys[hotkey])
        if (k && k == scancode) return true;
    return false;
}

bool hotkey_held(int hotkey, u16 except) {
    int count = 0;
    const bool* state = SDL_GetKeyboardState(&count);
    for (u16 k : host_config().controls.hotkeys[hotkey]) {
        if (!k || k == except) continue;
        if (k < count && state[k]) return true;
        for (const TestEvent& e : g_testEvents)  // (SDL's state does not know the script's keys)
            if (e.on && e.what == TestEvent::kKey && e.key == static_cast<SDL_Scancode>(k)) return true;
    }
    return false;
}

u32 pad_hotkeys(const SDL_Event& ev) {
    const bool button = ev.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN;
    const SDL_JoystickID id = button ? ev.gbutton.which : ev.gaxis.which;
    const int slot = slot_of(id);
    if (slot < 0) return 0;
    const PadSource source = button ? PadSource{PadSource::kButton, ev.gbutton.button}
                                    : newly_pushed(slot, ev.gaxis.axis, ev.gaxis.value);
    if (slot != 0 || source.kind == PadSource::kNone) return 0;
    u32 hotkeys = 0;
    for (int h = 0; h < kHotkeyCount; ++h)
        if (hotkey_source(h, g_info[0].family) == source) hotkeys |= 1u << h;
    if (!hotkeys) return 0;
    if (g_info[0].family == Family::kGameCube && in_menu_chord(source) &&
        SDL_GetGamepadButton(g_pads[0], SDL_GAMEPAD_BUTTON_START) &&
        SDL_GetGamepadButton(g_pads[0], SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER))
        return 0;
    if (gba::state() != gba::State::kUnplugged && gba_layer_takes(source)) return 0;
    const u64 now = SDL_GetTicks();
    if (g_padHotkey.id != id && now - g_padHotkey.at < kEchoMs) hotkeys &= ~g_padHotkey.hotkeys;
    if (hotkeys) g_padHotkey = {id, source, hotkeys, now};
    return hotkeys;
}

void hold_pad_hotkey(int hotkey) { g_padHolds.push_back({hotkey, g_padHotkey.id, g_padHotkey.source}); }

bool pad_hotkey_held(int hotkey) {
    end_holds([](const PadHold& h) {
        const int slot = slot_of(h.id);
        return slot < 0 || !(hotkey_source(h.hotkey, g_info[slot].family) == h.source) ||
               !source_held(g_pads[slot], h.source, kPushReleased);
    });
    return std::any_of(g_padHolds.begin(), g_padHolds.end(), [&](const PadHold& h) { return h.hotkey == hotkey; });
}

bool pad_hotkey_let_go(int hotkey) { return !pad_hotkey_held(hotkey) && std::exchange(g_padLetGo[hotkey], false); }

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

// ---- start-up, scripts

void init() {
    const HostConfig& config = host_config();
#ifdef MMXCM_PC_LIBUSB
    if (config.automated) {
        log_info("libusb: off in automated runs (no Switch 2 Pro controller, no GameCube controller adapter)");
    } else if (SDL_SharedObject* lib = SDL_LoadObject("libusb-1.0.dll")) {
        SDL_UnloadObject(lib);
        log_info("libusb: found (Switch 2 Pro controller, GameCube controller adapter)");
    } else {
        log_info("libusb-1.0.dll not found next to the executable: no Switch 2 Pro controller, no GameCube "
                 "controller adapter");
    }
#else
    log_info("this build has no libusb: no Switch 2 Pro controller, no GameCube controller adapter");
#endif
    if (!config.glyphs.empty()) {
        static const char* const names[kPromptsCount] = {"automatic", "gamecube",  "xbox",
                                                         "playstation", "nintendo", "keyboard"};
        for (int i = 0; i < kPromptsCount; ++i)
            if (same_text(config.glyphs, names[i])) g_glyphOverride = i;
        // a controller family (ps4, ps5, switch, switch2, wiiu... as --test-pad-family) stands for
        // the automatic prompts of that family as the device used last
        static const std::pair<const char*, Family> aliases[] = {
            {"switch", Family::kSwitchPro}, {"switch2", Family::kSwitch2Pro}, {"wiiu", Family::kWiiUPro}};
        Family f{};
        bool family = g_glyphOverride < 0 && parse_family(config.glyphs, f);
        for (const auto& [name, fam] : aliases)
            if (g_glyphOverride < 0 && same_text(config.glyphs, name)) {
                f = fam;
                family = true;
            }
        if (family) {
            g_glyphOverride = kPromptsAutomatic;
            g_testFamily = f;
        }
        if (g_glyphOverride < 0)
            log_warn("--glyphs %s: unknown (automatic, gamecube, xbox, playstation, nintendo, keyboard, or a family: "
                     "ps4, ps5, switch, switch2, wiiu...)",
                     config.glyphs.c_str());
    }
    // --test-family-switch FRAME:FAMILY[,FRAME:FAMILY...]
    for (size_t pos = 0; pos < config.testFamilySwitch.size();) {
        size_t comma = config.testFamilySwitch.find(',', pos);
        if (comma == std::string::npos) comma = config.testFamilySwitch.size();
        const std::string part = config.testFamilySwitch.substr(pos, comma - pos);
        const size_t colon = part.find(':');
        Family f{};
        if (colon != std::string::npos && parse_family(part.substr(colon + 1), f))
            g_familySwitch.push_back({static_cast<u32>(std::strtoul(part.c_str(), nullptr, 10)), f});
        else
            log_warn("--test-family-switch: %s is not FRAME:FAMILY", part.c_str());
        pos = comma + 1;
    }
    if (!config.testPadFamily.empty()) {
        Family f{};
        if (parse_family(config.testPadFamily, f)) g_testFamily = f;
        else log_warn("--test-pad-family %s: unknown", config.testPadFamily.c_str());
    }
    // --test-pad FAMILY[@DELAY][,FAMILY[@DELAY]...]
    for (const std::string& part : split_list(config.testPad)) {
        const size_t at = part.find('@');
        Family f{};
        if (parse_family(part.substr(0, at), f))
            attach_test_pad(f, at == std::string::npos ? 0 : static_cast<u32>(std::atoi(part.c_str() + at + 1)));
        else
            log_warn("--test-pad %s: unknown", part.c_str());
    }
    if (!g_testPads.empty() && !config.testPadInput.empty()) load_test_script(config.testPadInput);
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
            if (part.rfind("CSTICK:", 0) == 0) {
                int x = 0, y = 0;
                std::sscanf(part.c_str() + 7, "%d,%d", &x, &y);
                e.cstickX = static_cast<s8>(x);
                e.cstickY = static_cast<s8>(y);
            } else if (part.rfind("STICK:", 0) == 0) {
                int x = 0, y = 0;
                std::sscanf(part.c_str() + 6, "%d,%d", &x, &y);
                e.stickX = static_cast<s8>(x);
                e.stickY = static_cast<s8>(y);
            } else if (part.rfind("GBA_", 0) == 0) {
                const std::string k = part.substr(4);
                e.gba |= k == "A" ? 0x001 : k == "B" ? 0x002 : k == "R" ? 0x100 : k == "L" ? 0x200 : 0;
            } else if (part.rfind("P2_", 0) == 0) {
                e.pad2 |= button_from_name(part.substr(3));
                g_scriptPad2 = true;
            } else {
                e.buttons |= button_from_name(part);
            }
        }
        g_script.push_back(e);
    }
    log_info("input script: %zu events", g_script.size());
}

void test_pad_frame(u32 frame) {
    for (const auto& [at, family] : g_familySwitch)
        if (frame == at) {
            g_testFamily = family;
            log_info("test: frame %u: the device used last is now %s", frame, family_name(family));
        }
    for (TestEvent& e : g_testEvents)
        if (const bool on = frame >= e.frame && frame < e.frame + e.duration; on != e.on) {
            e.on = on;
            test_event(e, frame);
        }
    for (TestPad& pad : g_testPads) {
        if (!pad.joystick) continue;
        bool buttons[SDL_GAMEPAD_BUTTON_COUNT] = {};
        int axes[SDL_GAMEPAD_AXIS_COUNT] = {};
        axes[SDL_GAMEPAD_AXIS_LEFT_TRIGGER] = axes[SDL_GAMEPAD_AXIS_RIGHT_TRIGGER] = -32768;
        const u32 f = frame - pad.delay;
        for (const TestPadEvent& e : g_testScript) {
            if (frame < pad.delay || f < e.frame || f >= e.frame + e.duration) continue;
            for (const TestPadInput& in : e.inputs) {
                if (in.axis) axes[in.index] = in.value;
                else buttons[in.index] = true;
            }
        }
        for (int b = 0; b < SDL_GAMEPAD_BUTTON_COUNT; ++b)
            if (buttons[b] != pad.buttons[b]) {
                SDL_SetJoystickVirtualButton(pad.joystick, b, buttons[b]);
                pad.buttons[b] = buttons[b];
            }
        for (int a = 0; a < SDL_GAMEPAD_AXIS_COUNT; ++a)
            if (axes[a] != pad.axes[a]) {
                SDL_SetJoystickVirtualAxis(pad.joystick, a, static_cast<Sint16>(axes[a]));
                pad.axes[a] = axes[a];
            }
    }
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

bool host_pad_connected(int chan) { return chan >= 0 && chan < 4 && input::g_pads[chan] != nullptr; }

void host_read_pad(int chan, PADStatus* s) {
    using namespace input;
    SDL_Gamepad* pad = g_pads[chan];
    // (the radar's virtual GBA sits in that socket: the pad library sees no controller there)
    // (an --input script with P2_ presses: a controller in socket 2)
    if ((chan != 0 && !pad && !(chan == 1 && g_scriptPad2)) || chan == gba::channel()) {
        std::memset(s, 0, sizeof(*s));
        s->err = -1;  // PAD_ERR_NO_CONTROLLER
        return;
    }
    const bool* keys = chan == 0 ? keyboard_state() : nullptr;
    // the GBA radar's controller layer: its inputs pressed right now never reach the game
    if (chan == 0 && pad && gba::state() != gba::State::kUnplugged) gba_layer();
    PadState st;
    if (pad) read_pad_state(chan, pad, st);
    compose(chan, keys, pad ? &st : nullptr, host_frame_count(), s);
    // --test-pad: every change of player 1's state in the log (the mapping without hardware)
    if (chan == 0 && !g_testPads.empty()) {
        static PADStatus last{};
        if (std::memcmp(&last, s, sizeof(last)) != 0) {
            last = *s;
            log_info("test controller: frame %u: buttons %04x stick %d,%d C %d,%d L %u R %u (%s)", host_frame_count(),
                     s->button, s->stickX, s->stickY, s->substickX, s->substickY, s->triggerL, s->triggerR,
                     pad ? family_name(g_info[0].family) : "no controller");
        }
    }
}

void host_rumble(int chan, bool on) {
    using namespace input;
    if (chan < 0 || chan >= 4) return;
    g_rumble[chan] = on;
    if (g_pads[chan] && !g_rumblePaused) set_motor(g_pads[chan], on);
}
