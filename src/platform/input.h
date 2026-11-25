// Controls: the keyboard and controller bindings of the GameCube controller (settings.ini key_*,
// pad_*, hotkey_*), the controller slots, the scripted input of automated runs, the inputs masked
// after the settings menu closed, and host_read_pad / host_rumble (host.h). The default bindings
// are the original fixed mapping, so host_read_pad returns the same PADStatus with them.
#pragma once

#include "common/types.h"

#include <array>
#include <string>

struct SDL_Gamepad;

namespace input {

// The GameCube controller inputs a key can be bound to. The first kPadControlCount can also be
// bound to controller inputs; a controller's sticks are chosen as a whole (pad_stick, pad_cstick).
enum Control : int {
    kA, kB, kX, kY, kStart, kZ, kL, kR,
    kDpadUp, kDpadDown, kDpadLeft, kDpadRight,
    kStickUp, kStickDown, kStickLeft, kStickRight,
    kCStickUp, kCStickDown, kCStickLeft, kCStickRight,
    kWalk,  // keyboard only: the control stick at half tilt while held
    kControlCount
};
constexpr int kPadControlCount = kDpadRight + 1;

enum Hotkey : int { kHotkeyFastForward, kHotkeyScreenshot, kHotkeyFullscreen, kHotkeyPause, kHotkeyCount };

constexpr int kKeySlots = 3;     // keys per GameCube input
constexpr int kPadSlots = 2;     // controller inputs per GameCube input
constexpr int kHotkeySlots = 2;  // keys per hotkey

// A controller input: a button, or one direction of an axis (a stick direction or a trigger).
struct PadSource {
    enum Kind : u8 { kNone, kButton, kAxisPlus, kAxisMinus };
    u8 kind = kNone;
    u8 index = 0;  // SDL_GamepadButton or SDL_GamepadAxis
    bool operator==(const PadSource&) const = default;
};

// What drives the control stick and the C stick of a controller (pad_stick, pad_cstick).
enum StickSource : int { kLeftStick, kRightStick, kDpad, kNoStick };

struct Bindings {
    std::array<std::array<u16, kKeySlots>, kControlCount> keys{};  // SDL scancodes, 0 = empty slot
    std::array<std::array<PadSource, kPadSlots>, kPadControlCount> pad{};
    std::array<std::array<u16, kHotkeySlots>, kHotkeyCount> hotkeys{};
    int stick = kLeftStick;
    int cstick = kRightStick;
    int deadzone = 0;         // percent of the stick range, radial and rescaled (0 = only the game's own)
    bool rumble = true;
    int rumbleStrength = 50;  // percent; 50 is the original strength (0x8000)
    std::string device;       // SDL GUID of player 1's controller; empty = the first one connected
};

// settings.ini keys, in the order of Control and Hotkey.
inline constexpr const char* kKeySettings[kControlCount] = {
    "key_a", "key_b", "key_x", "key_y", "key_start", "key_z", "key_l", "key_r",
    "key_dpad_up", "key_dpad_down", "key_dpad_left", "key_dpad_right",
    "key_stick_up", "key_stick_down", "key_stick_left", "key_stick_right",
    "key_cstick_up", "key_cstick_down", "key_cstick_left", "key_cstick_right", "key_walk"};
inline constexpr const char* kPadSettings[kPadControlCount] = {
    "pad_a", "pad_b", "pad_x", "pad_y", "pad_start", "pad_z", "pad_l", "pad_r",
    "pad_dpad_up", "pad_dpad_down", "pad_dpad_left", "pad_dpad_right"};
inline constexpr const char* kHotkeySettings[kHotkeyCount] = {"hotkey_fast_forward", "hotkey_screenshot",
                                                              "hotkey_fullscreen", "hotkey_pause"};
inline constexpr const char* kPadOtherSettings[] = {"pad_stick", "pad_cstick", "pad_deadzone",
                                                    "rumble", "rumble_strength", "pad_device"};

// Names for the menu and its conflict notes.
const char* control_name(int control);  // "A", "D-pad up", "Control stick left", "Walk"...
const char* hotkey_name(int hotkey);    // "Fast-forward"...

// ---- settings.ini values
// Keys as a comma-separated list of SDL scancode names ("Return,Space,K"; "Comma" and "Keypad
// Comma" for the comma keys). Fills `slots` entries (0 after the last); false when a name is
// unknown or there are more keys than slots.
bool parse_keys(const std::string& text, u16* keys, int slots);
std::string format_keys(const u16* keys, int slots);
// Controller inputs: SDL button names (a, b, x, y = south, east, west, north; start, leftshoulder,
// dpup...), lefttrigger / righttrigger, and stick directions left_up, left_down, left_left,
// left_right, right_up... Back and Guide are reserved for the settings menu.
bool parse_pad(const std::string& text, PadSource* sources, int slots);
std::string format_pad(const PadSource* sources, int slots);
bool parse_guid(const std::string& text);

// ---- labels for the menu
// The key's name on the player's keyboard layout (bindings are physical positions).
std::string key_label(u16 scancode);
// "A (south)", "Right shoulder (RB)", "Left trigger (LT)", "Left stick up"... named for the
// controller of player 1 (or the first one connected).
std::string source_label(PadSource source);
bool key_bindable(u16 scancode);

// ---- controller slots (pad channels 0..3)
// SDL_EVENT_GAMEPAD_ADDED: opens the controller and gives it a slot (pad_device's controller gets
// slot 0). Returns it, or nullptr when it was not taken.
SDL_Gamepad* pad_added(u32 joystickId);
// SDL_EVENT_GAMEPAD_REMOVED: frees its slot; the controller's name, empty when it had none.
std::string pad_removed(u32 joystickId);
SDL_Gamepad* pad(int slot);
std::string pad_guid(SDL_Gamepad* pad);
// pad_device changed: player 1's controller moves to slot 0.
void use_device();
// A controller button is held, or a stick or trigger is past the capture threshold.
bool any_pad_input();
constexpr int kCaptureThreshold = 19661;  // 60 % of the axis range: a stick or trigger binds past it

// ---- hotkeys
bool is_hotkey(int hotkey, u16 scancode);
// Another key of `hotkey` than `except` is held.
bool hotkey_held(int hotkey, u16 except);

// ---- rumble
// While the game is paused (settings menu) the motors stop; they come back as the game left them.
void pause_rumble(bool paused);
void test_rumble();  // 300 ms on player 1's controller at the set strength

// Scripted input of automated runs (--input): "<frame> <BUTTON|STICK:x,y>[+...] <duration>".
void load_script(const std::string& path);

}  // namespace input
