// The Controls tab of the settings menu: keyboard, controller and hotkey bindings. A binding is set
// by clicking a slot and then pressing the key or controller input within 5 seconds. While the
// menu waits, every key, controller button and stick or trigger motion comes here first
// (overlay::capture_event), and the menu's controller navigation stays off until no controller
// button is held any more, so the captured press does not also act in the menu. A mouse click, the
// timeout, or an input of the other kind (a key while a controller input is wanted and the other
// way round) cancels the wait, but a controller button goes from a hotkey's key slot into its controller
// slot; a line under the slot says so. Every change applies at once; the keys are saved when the menu closes.
#include "common/log.h"
#include "platform/host.h"
#include "platform/input.h"
#include "platform/menu_scroll.h"
#include "platform/menu_ui.h"
#include "platform/overlay.h"
#include "platform/settings.h"

#include <SDL3/SDL.h>
#include <imgui.h>
#include <imgui_impl_sdl3.h>

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iterator>
#include <string>

namespace controls_menu {
namespace {

using namespace menu_ui;
using input::PadSource;

constexpr u64 kCaptureMs = 5000, kSayMs = 6000;

// What a row of binding slots belongs to (GbaPad: the GBA radar's controller layer; HotkeyPad: the controller slot
// at the end of a hotkey's row).
enum class Kind { None, Key, Pad, Hotkey, GbaPad, HotkeyPad };

struct Capture {
    Kind kind = Kind::None;
    int index = 0;     // Control or Hotkey
    int slot = 0;
    u64 began = 0, until = 0;  // SDL_GetTicks
    u32 heldButtons = 0, heldAxes = 0;  // held since the wait began (bits): they bind only after a release
};
Capture g_capture;
// What became of the last input, under the slot it was meant for.
struct Said {
    std::string text;
    Kind kind = Kind::None;
    int index = 0, slot = 0;
    u64 until = 0;
};
Said g_said;
bool g_navOff = false;  // the menu's controller navigation is off (during a wait and until released)
int g_selectPage = -1;
int g_page = 0;  // the page shown: 0 Keyboard, 1 Gamepad, 2 Hotkeys
// The controller bindings shown and rebound on the Gamepad and Hotkeys pages (standard or GameCube);
// when the menu opens, the profile of the device used last.
input::Profile g_profile = input::kProfileStandard;

int slot_count(Kind kind) {
    if (kind == Kind::Key) return input::kKeySlots;
    if (kind == Kind::HotkeyPad) return 1;
    return kind == Kind::Pad || kind == Kind::GbaPad ? input::kPadSlots : input::kHotkeySlots;
}

bool is_pad(Kind kind) { return kind == Kind::Pad || kind == Kind::GbaPad || kind == Kind::HotkeyPad; }

const char* setting_of(Kind kind, int index) {
    switch (kind) {
    case Kind::Key: return input::kKeySettings[index];
    case Kind::Pad: return input::kPadSettings[g_profile][index];
    case Kind::Hotkey: return input::kHotkeySettings[index];
    case Kind::GbaPad: return input::kGbaPadSettings[g_profile][index];
    case Kind::HotkeyPad: return input::kHotkeyPadSettings[g_profile][index];
    default: return "";
    }
}

u16* keys_of(Kind kind, int index) {
    input::Bindings& b = host_config().controls;
    return kind == Kind::Key ? b.keys[index].data() : b.hotkeys[index].data();
}

input::PadBindings& profile_bindings() { return host_config().controls.profiles[g_profile]; }

PadSource* sources_of(int index) { return profile_bindings().pad[index].data(); }
PadSource* sources_of(Kind kind, int index) {
    if (kind == Kind::HotkeyPad) return &profile_bindings().hotkeys[index];
    return kind == Kind::GbaPad ? profile_bindings().gba[index].data() : sources_of(index);
}

// The inputs held since the wait began (one of them chose the slot): those that no controller holds any more bind
// again. With more than one controller every input counts as held for the first kEchoMs, because one that SDL sees
// twice reports the press that chose the slot a second time.
void update_held() {
    u32 buttons = 0, axes = 0;
    int pads = 0;
    for (int i = 0; i < 4; ++i)
        if (SDL_Gamepad* p = input::pad(i)) {
            ++pads;
            for (int b = 0; b < SDL_GAMEPAD_BUTTON_COUNT; ++b)
                if (SDL_GetGamepadButton(p, static_cast<SDL_GamepadButton>(b))) buttons |= 1u << b;
            for (int a = 0; a < SDL_GAMEPAD_AXIS_COUNT; ++a)
                if (std::abs(SDL_GetGamepadAxis(p, static_cast<SDL_GamepadAxis>(a))) >= input::kCaptureThreshold)
                    axes |= 1u << a;
        }
    if (pads > 1 && SDL_GetTicks() - g_capture.began < input::kEchoMs) return;
    g_capture.heldButtons &= buttons;
    g_capture.heldAxes &= axes;
}

// The menu's controller navigation stops until before_frame finds nothing held.
void navigation_off() {
    if (g_navOff) return;
    ImGui_ImplSDL3_SetGamepadMode(ImGui_ImplSDL3_GamepadMode_Manual, nullptr, 0);
    g_navOff = true;
}

void begin_capture(Kind kind, int index, int slot) {
    const u64 now = SDL_GetTicks();
    g_capture = {kind, index, slot, now, now + kCaptureMs, ~0u, ~0u};
    update_held();
    g_said.kind = Kind::None;
    navigation_off();  // (the pressed button must not also act in the menu)
}

void end_capture() { g_capture.kind = Kind::None; }

// The wait ends, and a line under the slot that waited says why.
void end_capture(const std::string& text) {
    g_said = {text, g_capture.kind, g_capture.index, g_capture.slot, SDL_GetTicks() + kSayMs};
    log_info("settings menu: %s", text.c_str());
    end_capture();
}

// Filled slots first, empty ones after them.
template <typename T>
void compact(T* slots, int count) {
    int n = 0;
    for (int i = 0; i < count; ++i)
        if (!(slots[i] == T{})) slots[n++] = slots[i];
    for (; n < count; ++n) slots[n] = T{};
}

// `value` into `slot` (once per row: another slot with it is cleared).
template <typename T>
void put(T* slots, int count, int slot, const T& value) {
    for (int i = 0; i < count; ++i)
        if (slots[i] == value) slots[i] = T{};
    slots[std::clamp(slot, 0, count - 1)] = value;
    compact(slots, count);
}

void changed(Kind kind, int index) {
    const char* key = setting_of(kind, index);
    settings::changed(key);
    log_info("settings menu: %s=%s", key, settings::get(key).c_str());
}

// A controls key without a slot row (stick choice, deadzone, rumble).
void changed_other(const char* key) { settings::changed(key); }

void bind_key(u16 scancode) {
    put(keys_of(g_capture.kind, g_capture.index), slot_count(g_capture.kind), g_capture.slot, scancode);
    changed(g_capture.kind, g_capture.index);
    end_capture();
}

void bind_pad(PadSource source) {
    put(sources_of(g_capture.kind, g_capture.index), slot_count(g_capture.kind), g_capture.slot, source);
    changed(g_capture.kind, g_capture.index);
    end_capture();
}

// A controller input while a key is wanted. A hotkey has a slot for it: there it goes, for the kind of the
// controller it came from.
void bind_pad_instead(PadSource source, SDL_JoystickID id) {
    if (g_capture.kind != Kind::Hotkey) {
        end_capture("That was a controller button: this page takes keys. Buttons are set on the Gamepad page.");
        return;
    }
    if (!input::kHotkeyPadSettings[0][g_capture.index]) {
        end_capture(std::string(input::hotkey_name(g_capture.index)) +
                    " takes keys only. With a controller: Display mode on the Graphics tab.");
        return;
    }
    const input::Family family = input::family_of_id(id);
    g_profile = input::profile_of(family);
    if (g_profile == input::kProfileStandard) source = input::physical_source(source, family);
    g_capture.kind = Kind::HotkeyPad;
    g_capture.slot = 0;
    const int index = g_capture.index;
    bind_pad(source);
    g_said = {input::source_label(source, g_profile) + " is now the controller button. The keys stay.", Kind::HotkeyPad,
              index, 0, SDL_GetTicks() + kSayMs};
}

void clear_slot(Kind kind, int index, int slot) {
    if (is_pad(kind)) {
        sources_of(kind, index)[slot] = {};
        compact(sources_of(kind, index), slot_count(kind));
    } else {
        keys_of(kind, index)[slot] = 0;
        compact(keys_of(kind, index), slot_count(kind));
    }
    changed(kind, index);
}

void add_name(std::string& list, const char* name) {
    if (!list.empty()) list += ", ";
    list += name;
}

// What else a key is bound to: GameCube inputs and hotkeys.
std::string key_users(u16 scancode, Kind kind, int index) {
    const input::Bindings& b = host_config().controls;
    std::string users;
    for (int c = 0; c < input::kControlCount; ++c)
        if (!(kind == Kind::Key && c == index) && std::find(b.keys[c].begin(), b.keys[c].end(), scancode) != b.keys[c].end())
            add_name(users, input::control_name(c));
    for (int h = 0; h < input::kHotkeyCount; ++h)
        if (!(kind == Kind::Hotkey && h == index) &&
            std::find(b.hotkeys[h].begin(), b.hotkeys[h].end(), scancode) != b.hotkeys[h].end())
            add_name(users, input::hotkey_name(h));
    return users;
}

bool stick_uses(int stick, PadSource s) {
    const bool axis = s.kind == PadSource::kAxisPlus || s.kind == PadSource::kAxisMinus;
    switch (stick) {
    case input::kLeftStick: return axis && (s.index == SDL_GAMEPAD_AXIS_LEFTX || s.index == SDL_GAMEPAD_AXIS_LEFTY);
    case input::kRightStick: return axis && (s.index == SDL_GAMEPAD_AXIS_RIGHTX || s.index == SDL_GAMEPAD_AXIS_RIGHTY);
    case input::kDpad:
        return s.kind == PadSource::kButton && s.index >= SDL_GAMEPAD_BUTTON_DPAD_UP &&
               s.index <= SDL_GAMEPAD_BUTTON_DPAD_RIGHT;
    default: return false;
    }
}

// What else a controller input is bound to (in the profile shown): GameCube inputs, the sticks and hotkeys;
// a hotkey's input also as the GBA radar's layer button (the layer's own row says it there).
std::string pad_users(PadSource s, Kind kind, int index) {
    const input::PadBindings& b = profile_bindings();
    std::string users;
    for (int c = 0; c < input::kPadControlCount; ++c)
        if (!(kind == Kind::Pad && c == index) && std::find(b.pad[c].begin(), b.pad[c].end(), s) != b.pad[c].end())
            add_name(users, input::control_name(c));
    if (stick_uses(b.stick, s)) add_name(users, "Control stick");
    if (stick_uses(b.cstick, s)) add_name(users, "C stick");
    for (int h = 0; h < input::kHotkeyCount; ++h)
        if (!(kind == Kind::HotkeyPad && h == index) && b.hotkeys[h] == s) add_name(users, input::hotkey_name(h));
    if (kind == Kind::HotkeyPad && b.gba[input::kGbaLayer][0] == s) add_name(users, "GBA layer");
    return users;
}

// What else an input of the GBA layer is bound to among the layer's buttons (the layer shadows the game's
// bindings while it is held, so those are no conflict).
std::string gba_pad_users(PadSource s, int index) {
    const input::PadBindings& b = profile_bindings();
    static const char* const names[input::kGbaPadCount] = {"GBA layer", "GBA A", "GBA B", "GBA L", "GBA R"};
    std::string users;
    for (int c = input::kGbaPadA; c < input::kGbaPadCount; ++c)
        if (c != index && std::find(b.gba[c].begin(), b.gba[c].end(), s) != b.gba[c].end()) add_name(users, names[c]);
    if (b.gba[input::kGbaLayer][0] == s) add_name(users, names[input::kGbaLayer]);
    return users;
}

// ---- binding slots: a table of label + one column per slot

bool begin_slots(const char* id, int count) {
    if (!ImGui::BeginTable(id, 1 + count, ImGuiTableFlags_SizingStretchSame)) return false;
    ImGui::TableSetupColumn(nullptr, ImGuiTableColumnFlags_WidthFixed, 170.0f * dpi);
    for (int i = 0; i < count; ++i) ImGui::TableSetupColumn(nullptr, ImGuiTableColumnFlags_WidthStretch);
    return true;
}

// What the last input became, under the slot just drawn while it is news.
void draw_said(Kind kind, int index, int slot) {
    if (g_said.kind != kind || g_said.index != index || g_said.slot != slot) return;
    // (within the window: to the right from the slot's left edge, in the right half the other way round)
    const ImVec2 min = ImGui::GetItemRectMin(), max = ImGui::GetItemRectMax();
    const bool right = min.x > ImGui::GetWindowPos().x + ImGui::GetWindowSize().x * 0.5f;
    ImGui::SetNextWindowPos(ImVec2(right ? max.x : min.x, max.y + 4.0f * dpi), ImGuiCond_Always, ImVec2(right ? 1.0f : 0.0f, 0.0f));
    ImGui::BeginTooltip();
    const float room = right ? max.x : ImGui::GetMainViewport()->Size.x - min.x;
    ImGui::PushTextWrapPos(std::min(420.0f * dpi, room - ImGui::GetStyle().WindowPadding.x));
    ImGui::TextColored(kWarnColor, "%s", g_said.text.c_str());
    ImGui::PopTextWrapPos();
    ImGui::EndTooltip();
}

// The slots of a row from the table's column `column` on: a button per slot (click: wait for the input) with a
// clear button beside a filled slot. An input that is bound to something else as well is shown in the warning color.
void slot_cells(Kind kind, int index, int column) {
    ImGui::PushID(setting_of(kind, index));
    const ImGuiStyle& style = ImGui::GetStyle();
    for (int i = 0; i < slot_count(kind); ++i) {
        ImGui::TableSetColumnIndex(column + i);
        ImGui::PushID(i);
        std::string text, users;
        bool empty = true;
        if (is_pad(kind)) {
            const PadSource s = sources_of(kind, index)[i];
            empty = s.kind == PadSource::kNone;
            if (!empty) {
                text = input::source_label(s, g_profile);
                users = kind == Kind::GbaPad ? gba_pad_users(s, index) : pad_users(s, kind, index);
            }
        } else {
            const u16 sc = keys_of(kind, index)[i];
            empty = sc == 0;
            if (!empty) {
                text = input::key_label(sc);
                users = key_users(sc, kind, index);
            }
        }
        const bool waiting = g_capture.kind == kind && g_capture.index == index && g_capture.slot == i;
        const float avail = ImGui::GetContentRegionAvail().x;
        if (waiting) {
            const u64 now = SDL_GetTicks();
            const int left = now >= g_capture.until ? 0 : static_cast<int>((g_capture.until - now + 999) / 1000);
            char wait[64];
            const bool either = kind == Kind::Hotkey && input::kHotkeyPadSettings[0][index];
            // (a narrow slot shows fewer words, never fewer seconds)
            for (const char* words : {is_pad(kind) ? "Press a button " : either ? "Key or button " : "Press a key ", "Press... ", ""}) {
                std::snprintf(wait, sizeof(wait), "%s(%d)", words, left);
                if (ImGui::CalcTextSize(wait).x <= avail - 2.0f * style.FramePadding.x) break;
            }
            text = wait;
        } else if (empty) {
            text = "-";
        }
        // (the wait uses the clear button's place as well)
        const float clearWidth = ImGui::GetFrameHeight();
        const float width = waiting ? avail : std::max(40.0f * dpi, avail - clearWidth - style.ItemInnerSpacing.x);
        int colors = 0;
        if (waiting) {
            ImGui::PushStyleColor(ImGuiCol_Button, style.Colors[ImGuiCol_ButtonActive]);
            ++colors;
        } else if (!users.empty()) {
            ImGui::PushStyleColor(ImGuiCol_Text, kWarnColor);
            ++colors;
        } else if (empty) {
            ImGui::PushStyleColor(ImGuiCol_Text, style.Colors[ImGuiCol_TextDisabled]);
            ++colors;
        }
        if (ImGui::Button((text + "###slot").c_str(), ImVec2(width, 0.0f)) && !waiting) begin_capture(kind, index, i);
        ImGui::PopStyleColor(colors);
        draw_said(kind, index, i);
        if (g_said.kind != Kind::None)
            ;  // (that line instead of the tooltips)
        else if (waiting)
            ImGui::SetItemTooltip("A click cancels.");
        else if (!users.empty())
            ImGui::SetItemTooltip("Also bound to: %s", users.c_str());
        else
            ImGui::SetItemTooltip("%s", is_pad(kind) ? "Click, then press a controller button or push a stick or "
                                                             "trigger."
                                                           : "Click, then press a key.");
        if (!empty && !waiting) {
            ImGui::SameLine(0.0f, style.ItemInnerSpacing.x);
            if (ImGui::Button("x", ImVec2(clearWidth, 0.0f))) clear_slot(kind, index, i);
            if (g_said.kind == Kind::None) ImGui::SetItemTooltip("Clear");
        }
        ImGui::PopID();
    }
    ImGui::PopID();
}

void row_label(const char* label, const char* tooltip) {
    ImGui::TableNextRow();
    ImGui::TableSetColumnIndex(0);
    ImGui::AlignTextToFramePadding();
    ImGui::TextUnformatted(label);
    tip(tooltip);
}

// One row: the label and its slots.
void slot_row(const char* label, const char* tooltip, Kind kind, int index) {
    row_label(label, tooltip);
    slot_cells(kind, index, 1);
}

void note(const char* text) {
    ImGui::PushTextWrapPos(0.0f);
    ImGui::TextDisabled("%s", text);
    ImGui::PopTextWrapPos();
}

struct RowDef {
    int control;
    const char* label;
    const char* tooltip;
};

void slot_section(const char* title, const char* id, Kind kind, const RowDef* rows, int count) {
    ImGui::SeparatorText(title);
    if (!begin_slots(id, slot_count(kind))) return;
    for (int i = 0; i < count; ++i) slot_row(rows[i].label, rows[i].tooltip, kind, rows[i].control);
    ImGui::EndTable();
}

void reset_keys(const char* const* keys, int count) {
    for (int i = 0; i < count; ++i) settings::reset(keys[i]);
}

void reset_keyboard() { reset_keys(input::kKeySettings, input::kControlCount); }

// Both binding profiles and the shared options of the Gamepad page.
void reset_gamepad() {
    for (int p = 0; p < input::kProfileCount; ++p) {
        reset_keys(input::kPadSettings[p], input::kPadControlCount);
        reset_keys(input::kStickSettings[p], 2);
    }
    reset_keys(input::kPadOtherSettings, static_cast<int>(std::size(input::kPadOtherSettings)));
    for (int p = 0; p < input::kProfileCount; ++p) reset_keys(input::kGbaPadSettings[p], input::kGbaPadCount);
    input::use_device();
}

void reset_hotkeys() {
    reset_keys(input::kHotkeySettings, input::kHotkeyCount);
    for (const auto& keys : input::kHotkeyPadSettings)
        for (const char* key : keys)
            if (key) settings::reset(key);
    settings::reset("photo_move_speed");
    settings::reset("photo_look_speed");
}

// ---- Keyboard

void draw_keyboard() {
    using namespace input;
    note("Click a slot, then press the key (within 5 seconds; a click cancels). Up to three keys per input. Keys "
         "are stored by their place on the keyboard; the names shown follow your keyboard layout.");
    static const RowDef stick[] = {
        {kStickUp, "Up", nullptr},
        {kStickDown, "Down", nullptr},
        {kStickLeft, "Left", nullptr},
        {kStickRight, "Right", nullptr},
        {kWalk, "Walk (hold)", "While held, the control stick keys tilt the stick only halfway."},
    };
    static const RowDef buttons[] = {
        {kA, "A", nullptr}, {kB, "B", nullptr},         {kX, "X", nullptr}, {kY, "Y", nullptr},
        {kStart, "Start", nullptr}, {kZ, "Z", nullptr}, {kL, "L", nullptr}, {kR, "R", nullptr},
    };
    static const RowDef dpad[] = {
        {kDpadUp, "Up", nullptr},
        {kDpadDown, "Down", nullptr},
        {kDpadLeft, "Left", nullptr},
        {kDpadRight, "Right", nullptr},
    };
    static const RowDef cstick[] = {
        {kCStickUp, "Up", nullptr},
        {kCStickDown, "Down", nullptr},
        {kCStickLeft, "Left", nullptr},
        {kCStickRight, "Right", nullptr},
    };
    slot_section("Control stick", "##kb_stick", Kind::Key, stick, 5);
    slot_section("Buttons", "##kb_buttons", Kind::Key, buttons, 8);
    slot_section("D-pad", "##kb_dpad", Kind::Key, dpad, 4);
    slot_section("C stick", "##kb_cstick", Kind::Key, cstick, 4);
    static const RowDef gba[] = {
        {kGbaA, "A", "The GBA radar's A button: a brighter picture."},
        {kGbaB, "B", "The GBA radar's B button: a darker picture."},
        {kGbaL, "L", "The GBA radar's L button: zoom out."},
        {kGbaR, "R", "The GBA radar's R button: zoom in."},
    };
    slot_section("Game Boy Advance radar", "##kb_gba", Kind::Key, gba, 4);
    ImGui::Spacing();
    if (ImGui::Button("Reset keyboard")) reset_keyboard();
    ImGui::SetItemTooltip("The original keys: WASD / arrows, Enter / Space / K, Backspace / L, J, I, Escape, Z, Q, "
                          "E and the numpad's 8 / 2 / 4 / 6; for the GBA radar the numpad's 3 / 1 / 7 / 9.");
}

// ---- Gamepad

// The GBA radar's controller layer: a button to hold (Back by default, which then opens this menu
// when released alone) and the inputs that press the GBA's buttons meanwhile.
void draw_gba_layer() {
    using namespace input;
    ImGui::SeparatorText("Game Boy Advance radar");
    PadBindings& pb = profile_bindings();
    struct Choice {
        const char* label;
        u8 button;
    };
    static const Choice choices[] = {
        {"None (keyboard only)", 0xFF},
        {"Back / View / Select / Minus", SDL_GAMEPAD_BUTTON_BACK},
        {"Left shoulder", SDL_GAMEPAD_BUTTON_LEFT_SHOULDER},
        {"Right shoulder", SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER},
        {"Left stick click", SDL_GAMEPAD_BUTTON_LEFT_STICK},
        {"Right stick click", SDL_GAMEPAD_BUTTON_RIGHT_STICK},
        {"Share / Capture (misc1)", SDL_GAMEPAD_BUTTON_MISC1},
    };
    const PadSource layer = pb.gba[kGbaLayer][0];
    int now = -1;
    for (int i = 0; i < static_cast<int>(std::size(choices)); ++i) {
        const PadSource s = choices[i].button == 0xFF ? PadSource{}
                                                      : PadSource{PadSource::kButton, choices[i].button};
        if (s == layer) now = i;
    }
    const std::string other = now < 0 ? input::source_label(layer, g_profile) : std::string();
    if (begin_options("##gba_layer")) {
        const char* layerTip = "While this button is held, the inputs below press the GBA radar's buttons and the "
                               "game does not see them. Back stays free for this menu: it opens it when released "
                               "without another button.";
        row("Layer button (hold)", layerTip);
        if (ImGui::BeginCombo("##gbalayer", now >= 0 ? choices[now].label : other.c_str())) {
            for (int i = 0; i < static_cast<int>(std::size(choices)); ++i)
                if (ImGui::Selectable(choices[i].label, i == now)) {
                    pb.gba[kGbaLayer] = {};
                    if (choices[i].button != 0xFF) pb.gba[kGbaLayer][0] = {PadSource::kButton, choices[i].button};
                    changed(Kind::GbaPad, kGbaLayer);
                }
            ImGui::EndCombo();
        }
        tip(layerTip);
        const std::string users =
            layer.kind == PadSource::kNone ? std::string() : pad_users(layer, Kind::GbaPad, kGbaLayer);
        if (!users.empty()) warning_row(("The layer button is also bound to: " + users + ".").c_str());
        ImGui::EndTable();
    }
    static const RowDef rows[] = {
        {kGbaPadA, "A", "With the layer button held: the GBA's A (a brighter picture)."},
        {kGbaPadB, "B", "With the layer button held: the GBA's B (a darker picture)."},
        {kGbaPadL, "L", "With the layer button held: the GBA's L (zoom out)."},
        {kGbaPadR, "R", "With the layer button held: the GBA's R (zoom in)."},
    };
    ImGui::BeginDisabled(layer.kind == PadSource::kNone);
    if (begin_slots("##pad_gba", input::kPadSlots)) {
        for (const RowDef& r : rows) slot_row(r.label, r.tooltip, Kind::GbaPad, r.control);
        ImGui::EndTable();
    }
    ImGui::EndDisabled();
}

// The face buttons for A, B, X and Y.
const SDL_GamepadButton kXboxLayout[4] = {SDL_GAMEPAD_BUTTON_SOUTH, SDL_GAMEPAD_BUTTON_EAST, SDL_GAMEPAD_BUTTON_WEST,
                                          SDL_GAMEPAD_BUTTON_NORTH};
const SDL_GamepadButton kGameCubeLayout[4] = {SDL_GAMEPAD_BUTTON_SOUTH, SDL_GAMEPAD_BUTTON_WEST,
                                              SDL_GAMEPAD_BUTTON_EAST, SDL_GAMEPAD_BUTTON_NORTH};

bool is_layout(const SDL_GamepadButton* layout) {
    const input::PadBindings& b = profile_bindings();
    for (int i = 0; i < 4; ++i)
        if (!(b.pad[i][0] == PadSource{PadSource::kButton, static_cast<u8>(layout[i])}) ||
            b.pad[i][1].kind != PadSource::kNone)
            return false;
    return true;
}

void set_layout(const SDL_GamepadButton* layout) {
    input::PadBindings& b = profile_bindings();
    for (int i = 0; i < 4; ++i) {
        b.pad[i] = {};
        b.pad[i][0] = {PadSource::kButton, static_cast<u8>(layout[i])};
        changed(Kind::Pad, i);
    }
}

// Face button presets of the profile shown; its own default comes first.
void draw_layout_combo(const char* tooltip) {
    const bool gc = g_profile == input::kProfileGameCube;
    const SDL_GamepadButton* first = gc ? kGameCubeLayout : kXboxLayout;
    const SDL_GamepadButton* second = gc ? kXboxLayout : kGameCubeLayout;
    const char* const names[] = {gc ? "As labelled" : "Xbox positions",
                                 gc ? "B and X swapped" : "GameCube positions", "Custom"};
    const int now = is_layout(first) ? 0 : (is_layout(second) ? 1 : 2);
    if (ImGui::BeginCombo("##layout", names[now])) {
        if (ImGui::Selectable(names[0], now == 0)) set_layout(first);
        if (ImGui::Selectable(names[1], now == 1)) set_layout(second);
        ImGui::EndCombo();
    }
    tip(tooltip);
}

std::string guid_of(SDL_JoystickID id) {
    char text[33] = {};
    SDL_GUIDToString(SDL_GetGamepadGUIDForID(id), text, sizeof(text));
    return text;
}

std::string name_of(SDL_JoystickID id) {
    const char* name = SDL_GetGamepadNameForID(id);
    return name && *name ? name : "Controller";
}

// "DualSense Wireless Controller (DualSense)"
std::string device_text(SDL_JoystickID id) {
    return name_of(id) + " (" + input::family_name(input::family_of_id(id)) + ")";
}

void set_device(const std::string& guid) {
    host_config().controls.device = guid;
    settings::changed("pad_device");
    input::use_device();
}

void draw_device_combo(const char* tooltip) {
    const input::Bindings& b = host_config().controls;
    int count = 0;
    SDL_JoystickID* ids = SDL_GetGamepads(&count);
    const char* automatic = "Automatic (the one used last)";
    std::string preview = automatic;
    if (!b.device.empty()) {
        preview = "Saved controller (not connected)";
        for (int i = 0; i < count; ++i)
            if (guid_of(ids[i]) == b.device) {
                preview = device_text(ids[i]);
                break;
            }
    }
    if (ImGui::BeginCombo("##device", preview.c_str())) {
        if (ImGui::Selectable(automatic, b.device.empty())) set_device("");
        for (int i = 0; i < count; ++i) {
            const std::string guid = guid_of(ids[i]);
            const std::string label = device_text(ids[i]) + "##" + std::to_string(i);
            if (ImGui::Selectable(label.c_str(), guid == b.device)) set_device(guid);
        }
        ImGui::EndCombo();
    }
    SDL_free(ids);
    tip(tooltip);
}

// A grey line of its own under a row's control that names a device: "Used last: DualSense" (`none`: said instead when
// there is none to name). It wraps in a narrow window and is always as high as the longest name makes it, so that the
// rows below stay where they are when the player takes another device.
void device_line(const char* what, const input::Family* family, const char* after = "", const char* none = "") {
    const float width = ImGui::GetContentRegionAvail().x;  // (the row above ends in the same column)
    const auto height = [&](const std::string& s) { return ImGui::CalcTextSize(s.c_str(), nullptr, false, width).y; };
    const auto line = [&](input::Family f) { return std::string(what) + input::family_name(f) + after; };
    float tallest = height(none);
    for (int f = 0; f < static_cast<int>(input::Family::kCount); ++f)
        tallest = std::max(tallest, height(line(static_cast<input::Family>(f))));
    ImGui::TableNextRow(ImGuiTableRowFlags_None, tallest + 2.0f * ImGui::GetStyle().CellPadding.y);
    ImGui::TableSetColumnIndex(1);
    ImGui::PushTextWrapPos(0.0f);
    ImGui::TextDisabled("%s", family ? line(*family).c_str() : none);
    ImGui::PopTextWrapPos();
}

// Player 1's controller as detected, and the device used last.
void draw_detected() {
    const char* detectedTip = "The controller playing as player 1 and the kind it was recognised as. The button "
                              "prompts and the bindings follow the controller or keyboard used last.";
    row("Detected controller", detectedTip);
    SDL_Gamepad* p = input::pad(0);
    if (p) {
        const char* name = SDL_GetGamepadName(p);
        ImGui::PushTextWrapPos(0.0f);
        ImGui::TextUnformatted(name && *name ? name : "Controller");
        ImGui::PopTextWrapPos();
    } else {
        ImGui::TextDisabled("No controller connected");
    }
    tip(detectedTip);
    const input::Family kind = input::pad_family(0), last = input::active_family();
    if (p) device_line("Kind: ", &kind);
    device_line("Used last: ", &last, host_config().testPadFamily.empty() ? "" : " (test)");
}

// Which kind of controllers the page shows and changes the bindings of (rows of an options table).
void profile_rows(const char* label, const char* tooltip) {
    using namespace input;
    row(label, tooltip);
    static const char* const profiles[] = {"Standard controllers", "GameCube controllers"};
    int profile = g_profile;
    if (combo("##profile", profile, profiles, kProfileCount, tooltip)) {
        end_capture();
        g_profile = static_cast<Profile>(profile);
    }
    const Family family = active_family();
    device_line("In use: ", active_profile() == g_profile && family != Family::kKeyboard ? &family : nullptr, "",
                "Not in use now");
}

void draw_gamepad() {
    using namespace input;
    Bindings& b = host_config().controls;
    if (begin_options("##pad_options")) {
        draw_detected();

        const char* deviceTip = "The controller that plays. Automatic: the controller used last (pressing a button "
                                "on another controller makes it player 1's). Pick one to keep it, for example when a "
                                "launcher adds a second, virtual controller.";
        row("Controller for player 1", deviceTip);
        draw_device_combo(deviceTip);

        const char* promptsTip = "The button images in the game. Automatic: those of the controller or keyboard used "
                                 "last, switching at once. GameCube: always the game's own images.";
        row("Button prompts", promptsTip);
        static const char* const prompts[] = {"Automatic", "GameCube (original)", "Xbox", "PlayStation", "Nintendo",
                                              "Keyboard"};
        if (combo("##prompts", b.prompts, prompts, kPromptsCount, promptsTip)) changed_other("button_prompts");
        ImGui::TableNextRow();
        ImGui::TableSetColumnIndex(1);
        ImGui::TextDisabled("Shown now: %s", glyph_set_name(glyphs().set));

        const char* nintendoTip = "Switch Pro, Switch 2 Pro and Wii U Pro controllers. By position: the GameCube A is "
                                  "the bottom button (B on these controllers), as on Xbox controllers. By label: the "
                                  "GameCube A is the button labelled A (right), B the one labelled B (bottom), X top "
                                  "and Y left.";
        row("Nintendo controllers", nintendoTip);
        int byLabel = b.nintendoByLabel ? 1 : 0;
        static const char* const nintendo[] = {"Buttons by position", "Buttons by label"};
        if (combo("##nintendo", byLabel, nintendo, 2, nintendoTip)) {
            b.nintendoByLabel = byLabel == 1;
            changed_other("nintendo_buttons");
        }

        const char* deadzoneTip = "Stick movement this close to the center is ignored, for worn sticks that drift. "
                                  "The rest of the range is stretched, so full tilt stays full tilt. The game has a "
                                  "small deadzone of its own; scrolling in this menu needs a tilt of 40 % at least.";
        row("Stick deadzone", deadzoneTip);
        if (ImGui::SliderInt("##deadzone", &b.deadzone, 0, 50, "%d %%", ImGuiSliderFlags_AlwaysClamp))
            changed_other("pad_deadzone");
        tip(deadzoneTip);

        const char* rumbleTip = "The controller rumbles where the game uses the GameCube controller's motor.";
        row("Rumble", rumbleTip);
        if (ImGui::Checkbox("##rumble", &b.rumble)) changed_other("rumble");
        tip(rumbleTip);
        const char* strengthTip = "How strong the rumble is; 50 % is the strength of earlier versions.";
        row("Rumble strength", strengthTip);
        ImGui::BeginDisabled(!b.rumble);
        if (ImGui::SliderInt("##strength", &b.rumbleStrength, 0, 100, "%d %%", ImGuiSliderFlags_AlwaysClamp))
            changed_other("rumble_strength");
        tip(strengthTip);
        ImGui::SameLine();
        ImGui::BeginDisabled(!input::pad(0));
        if (ImGui::Button("Test")) input::test_rumble();
        ImGui::SetItemTooltip("Rumbles player 1's controller briefly.");
        ImGui::EndDisabled();
        ImGui::EndDisabled();

        const char* lightbarTip = "DualSense and DualShock 4: the light bar shows the colour of the character in "
                                  "action (in battle the one whose turn it is, in the field the leader), turns gold "
                                  "in Hyper Mode and flashes red at low life energy.";
        row("Light bar", lightbarTip);
        if (ImGui::Checkbox("##lightbar", &b.lightbar)) changed_other("pad_lightbar");
        tip(lightbarTip);
        const char* triggersTip = "DualSense: the triggers resist where they do something. In battle R (Action "
                                  "Trigger) pulls like a gun's trigger when there is enough Weapon Energy and is "
                                  "stiff when not, L (change party members) is soft; in the field L and R (camera) "
                                  "click. Short pulses when an Action Trigger or Hyper Mode starts. Menus, the "
                                  "pause and the settings menu relax them.";
        row("Adaptive triggers", triggersTip);
        if (ImGui::Checkbox("##adaptive", &b.adaptiveTriggers)) changed_other("pad_adaptive_triggers");
        tip(triggersTip);
        const char* triggerRumbleTip = "Xbox One and Series controllers: the motors in the triggers pulse when the "
                                       "Action Trigger, a party change, Hyper Mode or the field camera's L / R "
                                       "start, at the rumble strength.";
        row("Trigger rumble", triggerRumbleTip);
        ImGui::BeginDisabled(!b.rumble);
        if (ImGui::Checkbox("##trigger_rumble", &b.triggerRumble)) changed_other("pad_trigger_rumble");
        tip(triggerRumbleTip);
        ImGui::EndDisabled();
        ImGui::EndTable();
    }

    ImGui::SeparatorText("Bindings");
    PadBindings& pb = profile_bindings();
    if (begin_options("##pad_profile")) {
        profile_rows("Bindings for",
                     "GameCube controllers (adapter, Mayflash, Switch 2 GameCube controller) have "
                     "bindings of their own, 1:1 as labelled; every other controller (Xbox, PlayStation, "
                     "Switch Pro, Switch 2 Pro, Wii U Pro and others) uses the standard ones. This page "
                     "shows and changes the bindings chosen here.");

        const char* layoutTip = g_profile == kProfileGameCube
                                    ? "Which face buttons are A, B, X and Y on a GameCube controller. As labelled: "
                                      "B left and X right of A, as printed."
                                    : "Which face buttons are A, B, X and Y. Xbox positions: A bottom, B right, X left, "
                                      "Y top (Nintendo controllers: see Nintendo controllers above). GameCube "
                                      "positions: B left and X right of A, as on the GameCube controller.";
        row("Button layout", layoutTip);
        draw_layout_combo(layoutTip);

        const char* stickTip = "What moves the GameCube control stick.";
        row("Control stick", stickTip);
        static const char* const sticks[] = {"Left stick", "Right stick", "D-pad"};
        if (combo("##stick", pb.stick, sticks, 3, stickTip)) changed_other(kStickSettings[g_profile][0]);
        const char* cstickTip = "What moves the GameCube C stick.";
        row("C stick", cstickTip);
        static const char* const csticks[] = {"Left stick", "Right stick", "D-pad", "None"};
        if (combo("##cstick", pb.cstick, csticks, 4, cstickTip)) changed_other(kStickSettings[g_profile][1]);
        if (pb.cstick == pb.stick) warning_row("The control stick and the C stick use the same input.");
        ImGui::EndTable();
    }

    ImGui::Spacing();
    note(g_profile == kProfileGameCube
             ? "Click a slot, then press a button on the controller or push a stick or trigger (within 5 seconds; a "
               "key or a click cancels). L and R are the analog trigger with the click at its end (the digital L / "
               "R). Z + Start held for a second opens this menu."
             : "Click a slot, then press a controller button or push a stick or trigger (within 5 seconds; a key or "
               "a click cancels). Up to two inputs per button; a trigger or stick stays analog on L and R. Back opens "
               "this menu and cannot be bound.");
    static const RowDef buttons[] = {
        {kA, "A", nullptr}, {kB, "B", nullptr},         {kX, "X", nullptr}, {kY, "Y", nullptr},
        {kStart, "Start", nullptr}, {kZ, "Z", nullptr}, {kL, "L", nullptr}, {kR, "R", nullptr},
    };
    static const RowDef dpad[] = {
        {kDpadUp, "Up", nullptr},
        {kDpadDown, "Down", nullptr},
        {kDpadLeft, "Left", nullptr},
        {kDpadRight, "Right", nullptr},
    };
    slot_section("Buttons", "##pad_buttons", Kind::Pad, buttons, 8);
    slot_section("D-pad", "##pad_dpad", Kind::Pad, dpad, 4);
    draw_gba_layer();
    ImGui::Spacing();
    if (ImGui::Button("Reset gamepad")) reset_gamepad();
    ImGui::SetItemTooltip("The original mapping for both kinds of controllers: Xbox positions (GameCube controllers "
                          "as labelled), left stick, right stick as the C stick, the triggers as L and R, the right "
                          "shoulder as Z; prompts automatic, Nintendo buttons by position.");
}

// ---- Hotkeys

// What the two stick clicks together do: photo mode, or nothing while one of them has a use of its own.
std::string stick_clicks_text() {
    for (const u8 button : {SDL_GAMEPAD_BUTTON_LEFT_STICK, SDL_GAMEPAD_BUTTON_RIGHT_STICK}) {
        const PadSource s{PadSource::kButton, button};
        std::string users = pad_users(s, Kind::None, -1);
        if (const std::string gba = gba_pad_users(s, -1); !gba.empty()) add_name(users, gba.c_str());
        if (users.empty()) continue;
        const bool photo = profile_bindings().hotkeys[input::kHotkeyPhoto].kind != PadSource::kNone;
        return "Both stick clicks together do not open photo mode now, because " + input::source_label(s, g_profile) +
               " is used for: " + users + "." + (photo ? "" : " Photo mode can have a button of its own above.");
    }
    return "Both stick clicks together open photo mode too, as long as neither is used for anything else.";
}

void draw_hotkeys() {
    using namespace input;
    note("Click a slot, then press the key or the controller button (within 5 seconds; a click cancels). An orange one "
         "does something else as well.");
    if (begin_options("##hotkey_profile")) {
        profile_rows("Controller buttons for",
                     "GameCube controllers have buttons of their own here, as on the Gamepad page; every other controller "
                     "uses the standard ones. The last column shows and changes those of the kind chosen here.");
        ImGui::EndTable();
    }
    static const RowDef hotkeys[] = {
        {kHotkeyFastForward, "Fast-forward",
         "The game runs faster while the key or button is held, or until it is pressed again (mode and speed: Gameplay "
         "tab)."},
        {kHotkeyScreenshot, "Screenshot", "Saves the game picture as a PNG file in the screenshot folder (Gameplay tab)."},
        {kHotkeyFullscreen, "Fullscreen",
         "Switches between the window and fullscreen (for this session). Keys only: with a controller, use Display mode "
         "on the Graphics tab."},
        {kHotkeyPause, "Pause", "Pauses the game; pressing it again continues."},
        {kHotkeyQuickSave, "Quick save",
         "Saves the game into the quick save slot while Mega Man X walks in the field (not in the memory card's "
         "slots; Gameplay tab)."},
        {kHotkeyQuickLoad, "Quick load",
         "Loads the quick save: on the title screen at once, in the field after a confirmation."},
        {kHotkeyPhoto, "Photo mode",
         "Pauses the game and shows it from a free camera, without the HUD; pressing it again (or Esc) continues. "
         "On a controller also both stick clicks together, while neither is bound to anything; B continues. A button "
         "that photo mode uses itself, such as the left shoulder, only opens it."},
    };
    ImGui::SeparatorText("Hotkeys");
    if (ImGui::BeginTable("##hotkeys", 2 + kHotkeySlots, ImGuiTableFlags_SizingStretchSame)) {
        ImGui::TableSetupColumn(nullptr, ImGuiTableColumnFlags_WidthFixed, 118.0f * dpi);
        for (int i = 0; i < kHotkeySlots; ++i) ImGui::TableSetupColumn(nullptr, ImGuiTableColumnFlags_WidthStretch, 1.0f);
        ImGui::TableSetupColumn(nullptr, ImGuiTableColumnFlags_WidthStretch, 1.75f);
        ImGui::TableNextRow();
        ImGui::TableSetColumnIndex(1);
        ImGui::TextDisabled("Key");
        ImGui::TableSetColumnIndex(2);
        ImGui::TextDisabled("Second key");
        ImGui::TableSetColumnIndex(1 + kHotkeySlots);
        ImGui::TextDisabled("Controller");
        for (const RowDef& r : hotkeys) {
            row_label(r.label, r.tooltip);
            slot_cells(Kind::Hotkey, r.control, 1);
            if (kHotkeyPadSettings[g_profile][r.control]) slot_cells(Kind::HotkeyPad, r.control, 1 + kHotkeySlots);
        }
        ImGui::EndTable();
    }
    if (g_profile == kProfileGameCube)
        note("The game uses every button of a GameCube controller, and there are no stick clicks. But the control stick "
             "does everything the D-pad does: a D-pad direction that you clear on the Gamepad page is free for a "
             "hotkey. The Switch 2 GameCube controller has ZL, C and Capture as well.");
    else
        note(("The game does not use the stick clicks (L3 and R3) or the left shoulder button unless you bind them. " +
              stick_clicks_text())
                 .c_str());
    ImGui::SeparatorText("Photo mode");
    if (menu_ui::begin_options("##photo_mode")) {
        HostConfig& c = host_config();
        const char* moveTip = "How fast the photo mode camera moves (W A S D, Q / E, the left stick and the "
                              "triggers). With Shift or the left stick's click held it moves six times as fast, and "
                              "up to ten times on a long way; with Ctrl a quarter as fast.";
        menu_ui::row("Camera move speed", moveTip);
        if (menu_ui::step_slider("##photo_move", c.photoMoveSpeed, 25, 400, 5))
            changed_other("photo_move_speed");
        menu_ui::tip(moveTip);
        const char* lookTip = "How fast the photo mode camera turns (the mouse while a button is held, the arrow "
                              "keys, the right stick).";
        menu_ui::row("Camera turn speed", lookTip);
        if (menu_ui::step_slider("##photo_look", c.photoLookSpeed, 25, 400, 5))
            changed_other("photo_look_speed");
        menu_ui::tip(lookTip);
        ImGui::EndTable();
    }
    ImGui::SeparatorText("Fixed");
    ImGui::TextDisabled("F1 or the controller's Back button: this menu");
    ImGui::TextDisabled("GameCube controllers: Z + Start held for a second");
    ImGui::TextDisabled("Alt+Enter: fullscreen");
    menu_scroll::buttons_line();
    ImGui::Spacing();
    if (ImGui::Button("Reset hotkeys")) reset_hotkeys();
    ImGui::SetItemTooltip("Tab, F12, F11, Pause, F5, F9 and F10, no controller buttons; photo mode speeds 100 %%.");
}

}  // namespace

void draw() {
    if (!ImGui::BeginTabBar("##controls_pages")) return;
    static const char* const pages[] = {"Keyboard", "Gamepad", "Hotkeys"};
    for (int i = 0; i < 3; ++i) {
        const ImGuiTabItemFlags flags = g_selectPage == i ? ImGuiTabItemFlags_SetSelected : 0;
        if (!ImGui::BeginTabItem(pages[i], nullptr, flags)) continue;
        g_page = i;
        if (i == 0) draw_keyboard();
        else if (i == 1) draw_gamepad();
        else draw_hotkeys();
        ImGui::EndTabItem();
    }
    ImGui::EndTabBar();
    g_selectPage = -1;
}

void reset() {
    end_capture();
    reset_keyboard();
    reset_gamepad();
    reset_hotkeys();
}

void reset_page() {
    end_capture();
    if (g_page == 0) reset_keyboard();
    else if (g_page == 1) reset_gamepad();
    else reset_hotkeys();
}

void opened() {
    g_profile = input::active_profile();
    g_said.kind = Kind::None;
    // (the button or chord that opened the menu, Back or Z + Start, is still held: Z would switch the tab)
    wait_for_release();
}

void wait_for_release() {
    if (input::any_pad_input()) navigation_off();
}

void closed() {
    end_capture();
    if (g_navOff) {
        ImGui_ImplSDL3_SetGamepadMode(ImGui_ImplSDL3_GamepadMode_AutoAll, nullptr, 0);
        g_navOff = false;
    }
}

void before_frame() {
    if (g_capture.kind != Kind::None && SDL_GetTicks() >= g_capture.until) end_capture();
    if (g_capture.kind != Kind::None) update_held();
    if (SDL_GetTicks() >= g_said.until) g_said.kind = Kind::None;
    // controller navigation comes back once nothing is held (else the binding's press would act)
    if (g_navOff && g_capture.kind == Kind::None && !input::any_pad_input()) {
        ImGui_ImplSDL3_SetGamepadMode(ImGui_ImplSDL3_GamepadMode_AutoAll, nullptr, 0);
        g_navOff = false;
    }
}

bool capture_event(const SDL_Event& ev) {
    if (g_capture.kind == Kind::None) return false;
    switch (ev.type) {
    case SDL_EVENT_KEY_DOWN: {
        if (ev.key.repeat) return true;  // held since before the wait (the key that started it)
        if (is_pad(g_capture.kind)) {
            if (ev.key.scancode == SDL_SCANCODE_ESCAPE) end_capture();
            else end_capture("That was a key: this slot takes a controller button.");
            return true;
        }
        const u16 sc = static_cast<u16>(ev.key.scancode);
        if (input::key_bindable(sc)) bind_key(sc);
        return true;
    }
    case SDL_EVENT_GAMEPAD_BUTTON_DOWN: {
        if (g_capture.heldButtons & (1u << ev.gbutton.button)) return true;
        if (ev.gbutton.button == SDL_GAMEPAD_BUTTON_GUIDE) return true;  // Steam and the Game Bar use it
        if (ev.gbutton.button == SDL_GAMEPAD_BUTTON_BACK) {
            end_capture("The Back button opens and closes this menu: it cannot be bound.");
            return true;
        }
        if (!is_pad(g_capture.kind)) {
            bind_pad_instead({PadSource::kButton, ev.gbutton.button}, ev.gbutton.which);
            return true;
        }
        // (nintendo_buttons=label: the button labelled A of a Nintendo controller binds as "a")
        PadSource source{PadSource::kButton, ev.gbutton.button};
        if (g_profile == input::kProfileStandard)
            source = input::physical_source(source, input::family_of_id(ev.gbutton.which));
        bind_pad(source);
        return true;
    }
    case SDL_EVENT_GAMEPAD_AXIS_MOTION: {
        const int axis = ev.gaxis.axis, value = ev.gaxis.value;
        if (g_capture.heldAxes & (1u << axis)) return true;
        const bool trigger = axis == SDL_GAMEPAD_AXIS_LEFT_TRIGGER || axis == SDL_GAMEPAD_AXIS_RIGHT_TRIGGER;
        PadSource source;
        if (value >= input::kCaptureThreshold) source = {PadSource::kAxisPlus, static_cast<u8>(axis)};
        else if (!trigger && value <= -input::kCaptureThreshold) source = {PadSource::kAxisMinus, static_cast<u8>(axis)};
        else return true;
        if (is_pad(g_capture.kind)) bind_pad(source);
        else bind_pad_instead(source, ev.gaxis.which);
        return true;
    }
    case SDL_EVENT_MOUSE_BUTTON_DOWN: end_capture(); return true;
    default: return false;
    }
}

void test_action(const char* action) {
    if (std::strcmp(action, "keyboard") == 0) {
        g_selectPage = 0;
    } else if (std::strcmp(action, "gamepad") == 0) {
        g_selectPage = 1;
    } else if (std::strcmp(action, "hotkeys") == 0) {
        g_selectPage = 2;
    } else if (std::strcmp(action, "capture_walk") == 0) {
        g_selectPage = 0;
        begin_capture(Kind::Key, input::kWalk, 0);
    } else if (std::strcmp(action, "capture_pad_z") == 0) {
        g_selectPage = 1;
        begin_capture(Kind::Pad, input::kZ, 1);
    }
}

}  // namespace controls_menu
