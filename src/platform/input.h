// Controls: the keyboard and controller bindings of the GameCube controller (settings.ini key_*,
// pad_*, pad_gc_*) and of the hotkeys (hotkey_*, pad_hotkey_*, pad_gc_hotkey_*), the controller
// slots and families, the device used last (it drives player 1 and names the button prompts), the
// scripted input of automated runs, the inputs masked after the settings menu closed, and
// host_read_pad / host_rumble (host.h). The default bindings are the original fixed mapping, so
// host_read_pad returns the same PADStatus with them.
#pragma once

#include "common/types.h"

#include <array>
#include <string>

struct SDL_Gamepad;
union SDL_Event;

namespace input {

// The GameCube controller inputs a key can be bound to. The first kPadControlCount can also be
// bound to controller inputs; a controller's sticks are chosen as a whole (pad_stick, pad_cstick).
enum Control : int {
    kA, kB, kX, kY, kStart, kZ, kL, kR,
    kDpadUp, kDpadDown, kDpadLeft, kDpadRight,
    kStickUp, kStickDown, kStickLeft, kStickRight,
    kCStickUp, kCStickDown, kCStickLeft, kCStickRight,
    kWalk,  // keyboard only: the control stick at half tilt while held
    // keyboard only: the buttons of the Game Boy Advance radar (gba.h), not GameCube inputs
    kGbaA, kGbaB, kGbaL, kGbaR,
    kControlCount
};
constexpr int kPadControlCount = kDpadRight + 1;

// The GBA radar's controller layer (pad_gba_*, pad_gc_gba_*): while the layer button is held on
// player 1's controller, these inputs press the GBA's buttons instead of the game's (each stays
// away from the game until released). The layer button itself is never a game input by default
// (Back, which then opens the settings menu when released without another button).
enum GbaPadControl : int { kGbaLayer, kGbaPadA, kGbaPadB, kGbaPadL, kGbaPadR, kGbaPadCount };

enum Hotkey : int {
    kHotkeyFastForward,
    kHotkeyScreenshot,
    kHotkeyFullscreen,
    kHotkeyPause,
    kHotkeyQuickSave,
    kHotkeyQuickLoad,
    kHotkeyPhoto,  // photo mode (photo_mode.h)
    kHotkeyCount
};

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

// The kinds of devices the port tells apart. A controller's family is found when it connects
// (SDL's controller type, the USB vendor and product IDs, SDL's GUID, the name); kKeyboard stands
// for the keyboard as the device used last.
enum class Family : u8 {
    kKeyboard,
    kXbox,          // Xbox 360, Xbox One / Series (XInput)
    kPlayStation4,  // DualShock 4 (also DualShock 3)
    kPlayStation5,  // DualSense, DualSense Edge
    kSwitchPro,     // Switch Pro Controller, Joy-Con pairs
    kSwitch2Pro,    // Switch 2 Pro Controller (USB, through libusb)
    kWiiUPro,       // Wii U Pro Controller (Bluetooth)
    kGameCube,      // GameCube controller: Nintendo / Mayflash adapter, Switch 2 GameCube controller
    kGeneric,       // any other controller
    kCount
};
const char* family_name(Family f);  // "DualSense", "GameCube controller", "Keyboard"...
const char* family_key(Family f);   // "ps5", "gamecube", "keyboard"... (the test switches)
bool parse_family(const std::string& text, Family& out);
// Switch Pro, Switch 2 Pro and Wii U Pro: B bottom, A right, Y left, X top.
bool nintendo_layout(Family f);

// Controller binding profiles: GameCube controllers have bindings of their own (pad_gc_*, by
// default 1:1 by label: B is the left and X the right face button there), every other controller
// uses the standard ones (pad_*, by position). The menu rebinds the profile of the page shown.
enum Profile : int { kProfileStandard, kProfileGameCube, kProfileCount };
Profile profile_of(Family f);
const char* profile_name(Profile p);  // "Standard controllers", "GameCube controllers"

struct PadBindings {
    std::array<std::array<PadSource, kPadSlots>, kPadControlCount> pad{};
    int stick = kLeftStick;
    int cstick = kRightStick;
    std::array<std::array<PadSource, kPadSlots>, kGbaPadCount> gba{};  // the GBA layer (only slot 0 of the layer)
    std::array<PadSource, kHotkeyCount> hotkeys{};  // one input per hotkey (none by default)
};

// button_prompts: which button images the game shows (the glyph code).
enum Prompts : int {
    kPromptsAutomatic,  // those of the device used last
    kPromptsGameCube,   // the game's own (nothing is replaced)
    kPromptsXbox,
    kPromptsPlayStation,
    kPromptsNintendo,
    kPromptsKeyboard,
    kPromptsCount
};

struct Bindings {
    std::array<std::array<u16, kKeySlots>, kControlCount> keys{};  // SDL scancodes, 0 = empty slot
    std::array<PadBindings, kProfileCount> profiles{};
    std::array<std::array<u16, kHotkeySlots>, kHotkeyCount> hotkeys{};
    int deadzone = 0;         // percent of the stick range, radial and rescaled (0 = only the game's own)
    bool rumble = true;
    int rumbleStrength = 50;  // percent; 50 is the original strength (0x8000)
    // Controller feedback beyond the motor (pad_feedback.h): the DualSense / DualShock 4 light bar,
    // the DualSense's adaptive triggers, the Xbox One / Series trigger motors (also need rumble).
    bool lightbar = true;          // pad_lightbar
    bool adaptiveTriggers = true;  // pad_adaptive_triggers
    bool triggerRumble = true;     // pad_trigger_rumble
    std::string device;       // SDL GUID of player 1's controller; empty = the one used last
    // nintendo_buttons=label: on Switch Pro, Switch 2 Pro and Wii U Pro controllers the names a, b,
    // x, y of the standard bindings mean the printed letters instead of the positions (A right,
    // B bottom, X top, Y left), so the GameCube A is the button labelled A.
    bool nintendoByLabel = false;
    int prompts = kPromptsAutomatic;  // button_prompts
};

// settings.ini keys, in the order of Control, Profile and Hotkey.
inline constexpr const char* kKeySettings[kControlCount] = {
    "key_a", "key_b", "key_x", "key_y", "key_start", "key_z", "key_l", "key_r",
    "key_dpad_up", "key_dpad_down", "key_dpad_left", "key_dpad_right",
    "key_stick_up", "key_stick_down", "key_stick_left", "key_stick_right",
    "key_cstick_up", "key_cstick_down", "key_cstick_left", "key_cstick_right", "key_walk",
    "gba_key_a", "gba_key_b", "gba_key_l", "gba_key_r"};
inline constexpr const char* kPadSettings[kProfileCount][kPadControlCount] = {
    {"pad_a", "pad_b", "pad_x", "pad_y", "pad_start", "pad_z", "pad_l", "pad_r", "pad_dpad_up", "pad_dpad_down",
     "pad_dpad_left", "pad_dpad_right"},
    {"pad_gc_a", "pad_gc_b", "pad_gc_x", "pad_gc_y", "pad_gc_start", "pad_gc_z", "pad_gc_l", "pad_gc_r",
     "pad_gc_dpad_up", "pad_gc_dpad_down", "pad_gc_dpad_left", "pad_gc_dpad_right"}};
inline constexpr const char* kGbaPadSettings[kProfileCount][kGbaPadCount] = {
    {"pad_gba_layer", "pad_gba_a", "pad_gba_b", "pad_gba_l", "pad_gba_r"},
    {"pad_gc_gba_layer", "pad_gc_gba_a", "pad_gc_gba_b", "pad_gc_gba_l", "pad_gc_gba_r"}};
inline constexpr const char* kStickSettings[kProfileCount][2] = {{"pad_stick", "pad_cstick"},
                                                                 {"pad_gc_stick", "pad_gc_cstick"}};
inline constexpr const char* kHotkeySettings[kHotkeyCount] = {"hotkey_fast_forward", "hotkey_screenshot",
                                                              "hotkey_fullscreen", "hotkey_pause",
                                                              "hotkey_quick_save", "hotkey_quick_load",
                                                              "hotkey_photo_mode"};
// The hotkeys' controller inputs. None for fullscreen (nullptr): a controller reaches it in the menu
// (Graphics), and an accidental press would switch the display in the middle of the game.
inline constexpr const char* kHotkeyPadSettings[kProfileCount][kHotkeyCount] = {
    {"pad_hotkey_fast_forward", "pad_hotkey_screenshot", nullptr, "pad_hotkey_pause", "pad_hotkey_quick_save",
     "pad_hotkey_quick_load", "pad_hotkey_photo_mode"},
    {"pad_gc_hotkey_fast_forward", "pad_gc_hotkey_screenshot", nullptr, "pad_gc_hotkey_pause",
     "pad_gc_hotkey_quick_save", "pad_gc_hotkey_quick_load", "pad_gc_hotkey_photo_mode"}};
// The other keys of the Gamepad page (shared by both profiles).
inline constexpr const char* kPadOtherSettings[] = {"pad_deadzone",       "rumble",           "rumble_strength",
                                                    "pad_device",         "nintendo_buttons", "button_prompts",
                                                    "pad_lightbar",       "pad_adaptive_triggers",
                                                    "pad_trigger_rumble"};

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
// dpup, misc3 / misc4 = the GameCube trigger clicks...), lefttrigger / righttrigger, and stick
// directions left_up, left_down, left_left, left_right, right_up... Back and Guide are reserved
// for the settings menu.
bool parse_pad(const std::string& text, PadSource* sources, int slots);
std::string format_pad(const PadSource* sources, int slots);
// The GBA layer button: one input, which may also be Back ("back"); empty: no layer.
bool parse_gba_layer(const std::string& text, PadSource& source);
std::string format_gba_layer(PadSource source);
bool parse_guid(const std::string& text);

// ---- labels for the menu
// The key's name on the player's keyboard layout (bindings are physical positions).
std::string key_label(u16 scancode);
// "A (south)", "Cross (south)", "Right shoulder (RB)", "Left trigger (ZL)", "Z", "L (click)"...:
// a binding of `profile` named for the controller it is shown for (label_family).
std::string source_label(PadSource source, Profile profile);
// The family whose button names the menu uses for a profile: player 1's controller when it uses
// that profile, else the profile's own kind (GameCube, or a generic controller).
Family label_family(Profile profile);
// What a binding of the standard profile is on a device of `family`: with nintendo_buttons=label
// the face buttons of Nintendo controllers swap (south <-> east, west <-> north). The same call
// turns a pressed button back into the binding (capture).
PadSource physical_source(PadSource source, Family family);
bool key_bindable(u16 scancode);

// ---- controller slots (pad channels 0..3)
// SDL_EVENT_GAMEPAD_ADDED: opens the controller and gives it a slot (pad_device's controller gets
// slot 0). Returns it, or nullptr when it was not taken.
SDL_Gamepad* pad_added(u32 joystickId);
// SDL_EVENT_GAMEPAD_REMOVED: frees its slot; the controller's name, empty when it had none.
std::string pad_removed(u32 joystickId);
SDL_Gamepad* pad(int slot);
Family pad_family(int slot);          // kGeneric for an empty slot
Family family_of_id(u32 joystickId);  // of an open controller; kGeneric when unknown
std::string pad_guid(SDL_Gamepad* pad);
// pad_device changed: player 1's controller moves to slot 0.
void use_device();
// A controller button is held, or a stick or trigger is past the capture threshold.
bool any_pad_input();
constexpr int kCaptureThreshold = 19661;  // 60 % of the axis range: a stick or trigger binds past it
// A controller that SDL sees twice (DS4Windows, BetterJoy...) reports an input a second time within this time.
constexpr u64 kEchoMs = 150;

// ---- the device used last
// Every event goes here first (host.cpp): a key press (not a repeat), a controller button, a
// stick or trigger pushed past half, or a touchpad touch makes its device the one used last. A
// controller that is used becomes player 1's (slot 0) unless pad_device keeps another one there.
void note_event(const SDL_Event& ev);
// Once per frame after the events (host.cpp; also while paused): refreshes the prompt state and
// watches the menu chord of GameCube controllers (they have no Back button): Z and Start held
// together for one second. True when the chord asks to open or close the settings menu.
bool frame_update();
Family active_family();    // the device used last (--test-pad-family overrides it)
Profile active_profile();  // the profile that device uses (keyboard: player 1's controller's)

// ---- button prompts (for the glyph code that replaces the game's button images)
// The image set to show. kGameCube is the game's own art: nothing is replaced. Automated runs
// (--frames, --hidden, --input...) always get kGameCube unless --glyphs names another set.
enum class GlyphSet : u8 { kGameCube, kXbox, kPlayStation, kNintendo, kKeyboard };
const char* glyph_set_name(GlyphSet set);  // "GameCube", "Xbox", "PlayStation", "Nintendo", "Keyboard"

struct GlyphState {
    GlyphSet set = GlyphSet::kGameCube;
    Family family = Family::kKeyboard;  // the device used last (the prompts are for it)
    // Per GameCube button / D-pad direction: its bindings on that device, already resolved to the
    // physical controller input (profile, nintendo_buttons). kNone: not bound. With the keyboard
    // as the device these are the bindings player 1's controller (or a standard one) would use.
    std::array<std::array<PadSource, kPadSlots>, kPadControlCount> pad{};
    int stick = kLeftStick;  // what moves the control stick / C stick on that device
    int cstick = kRightStick;
    // Per GameCube input (kControlCount, sticks and walk included): its first key, 0 = none.
    std::array<u16, kControlCount> key{};
    bool operator==(const GlyphState&) const = default;
};
// Refreshed by frame_update (once per frame); reading it is free.
const GlyphState& glyphs();
// Changes whenever the images of glyphs() change (set, a binding, an option; not for another device
// that gets the same images): textures patched for an older generation are rebuilt.
u32 glyph_generation();
// The short name printed on a controller input in a glyph set: "A", "Cross", "ZR", "+", "LB",
// "L", "Z"... (the sticks "LS" / "RS"; empty for kNone).
std::string glyph_label(GlyphSet set, PadSource source);
// The prompt state a device of `family` gets with the current bindings (--glyph-sheet).
GlyphState glyph_state_for(Family family);

// ---- the GBA radar's buttons (gba.h)
// Once per frame while the GBA is connected: its buttons held (gba::Key bits) from the keyboard,
// the --input script (GBA_A, GBA_B, GBA_L, GBA_R) and player 1's controller layer; the layer's
// inputs pressed now are kept from the game until released.
u16 gba_buttons(u32 frame);
// Back is the GBA layer button of this controller's bindings (then the settings menu opens when
// Back is released without another button pressed meanwhile).
bool gba_layer_is_back(u32 joystickId);
// An input of the GBA layer pressed a GBA button since the last call, which clears it (a trigger
// is an axis, and an input already held when the layer button went down sends no event): Back
// then opens no settings menu.
bool gba_layer_used();

// ---- hotkeys
bool is_hotkey(int hotkey, u16 scancode);
// Another key of `hotkey` than `except` is held.
bool hotkey_held(int hotkey, u16 except);
// The hotkeys (bits, 1 << Hotkey) that a controller button going down or a trigger or stick pushed past
// kCaptureThreshold presses. Every event of these goes through here once, after note_event, also those that no
// hotkey may act on (the settings menu is open): the triggers and sticks are followed here. Only player 1's
// controller presses hotkeys; one controller that SDL sees twice presses each once. Nothing for the GBA
// layer's inputs while its button is held, nor for Z and Start of a GameCube controller together (the menu chord).
u32 pad_hotkeys(const SDL_Event& ev);
// `hotkey`, one of those pad_hotkeys just returned, is held from now on, until its input is released, its
// controller is gone or it is bound to something else (read from the controller's state: no release is missed).
void hold_pad_hotkey(int hotkey);
bool pad_hotkey_held(int hotkey);
// The last hold of `hotkey` ended since the last call.
bool pad_hotkey_let_go(int hotkey);

// ---- rumble
// While the game is paused (settings menu) the motors stop; they come back as the game left them.
void pause_rumble(bool paused);
void test_rumble();  // 300 ms on player 1's controller at the set strength

// After SDL_Init: logs whether SDL can use libusb, attaches the controller of --test-pad.
void init();
// Scripted input of automated runs (--input): "<frame> <BUTTON|STICK:x,y>[+...] <duration>".
void load_script(const std::string& path);
// --test-pad FAMILY: a virtual controller of that family (with its USB IDs and name, so it is
// detected as the real one; F@D,F@D...: several, each pressing the script D frames late);
// --test-pad-input FILE presses its inputs: "<frame> <input>[+...]
// <duration>" with SDL names (a, b, x, y = south, east, west, north; start, rightshoulder, misc3,
// dpup...; lefttrigger / righttrigger fully pulled; leftx=-32768 style axis values; the frame P12 is
// the run's 12th paused one), and besides key:NAME (a key of the keyboard held), unplug (the controllers are
// gone) and unfocus (the window is not in front). Called once per frame before the events, like the --input script.
void test_pad_frame(u32 frame);

}  // namespace input
