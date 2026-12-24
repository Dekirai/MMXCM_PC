// pad_feedback.h: the scene read from game memory once per frame, what the light bar and each
// trigger get in it, the moments that pulse, and the reports to player 1's controller.
//
// What is read (as achievements.cpp and cheats.cpp read it):
// - the task list (gclib.cpp g_taskPool): the battle core task (prio 0x24200001; its function
//   battle_core or battle_pause, its byte +25 the turn phase of b_player_turn: 1 the command input,
//   0x41 b_hyper_mode) and the Action Trigger tasks pl00_act_trg..pl09_act_trg
//   (game_state::input_phase: the steps of their mini games that read the controller);
// - the battle work (G<s32>(0x805ABDF8), units of 43896 bytes, 0..2 the party): +0 bit 0 present,
//   +2 the character id, +336 life energy, +344 its maximum, +584 Hyper Mode (0 off, 1 / 2 on:
//   b_hyper_mode sets it, b_cool_down clears it), +42824 Weapon Energy; +614712 the acting unit;
// - the party list (0x804A3294: the count, then the ids; the first one leads in the field) and the
//   status blocks (0x804A2CA8 + 212 * id: +12 life energy, +20 its maximum);
// - the field: g_gameMode 7 (walking), g_pauseCount and g_dispMode (a menu), g_plMode 0 / 1 (the
//   player has control), g_evEyeOn (an event camera);
// - g_pad[0].trig: the game's new presses of the frame that ran.
//
// What the game does with L, R and Z (the defaults bind L and R to the left and right trigger, Z to
// the right shoulder), which decides the effects:
// - field, walking: L or R turns the camera behind the player (field.cpp, the camera code);
// - battle, command input (b_player_turn phase 1): R starts the Action Trigger, refused with a buzzer
//   below 50 Weapon Energy; L changes party members (b_player_chg, only with more than three
//   members); Z is the shortcut chosen in the options (sub tank, item, Hyper Mode, escape, analyzer
//   or guard);
// - Action Triggers: Spider's card game (pl02) draws new cards with R; the others use the face
//   buttons and the sticks;
// - menus (the field menu, shops, the battle pause): L and R turn pages, so the triggers relax there.
#include "platform/pad_feedback.h"

#include "common/log.h"
#include "game/battle/battle.h"
#include "game/field.h"
#include "game/game.h"
#include "game/memory.h"
#include "platform/game_state.h"
#include "platform/host.h"
#include "platform/input.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <optional>
#include <string>
#include <vector>

namespace pad_feedback {

// ---------------------------------------------------------------- the DualSense trigger effects

TriggerEffect effect_off() { return {0x05}; }

TriggerEffect effect_feedback(int zone, int strength) {
    zone = std::clamp(zone, 0, 9);
    const u32 force = static_cast<u32>(std::clamp(strength, 1, 8) - 1);
    u32 active = 0, forces = 0;
    for (int i = zone; i < 10; ++i) {
        active |= 1u << i;
        forces |= force << (3 * i);
    }
    return {0x21,
            static_cast<u8>(active),
            static_cast<u8>(active >> 8),
            static_cast<u8>(forces),
            static_cast<u8>(forces >> 8),
            static_cast<u8>(forces >> 16),
            static_cast<u8>(forces >> 24)};
}

TriggerEffect effect_weapon(int start, int end, int strength) {
    start = std::clamp(start, 2, 7);
    end = std::clamp(end, start + 1, 8);
    const u32 zones = (1u << start) | (1u << end);
    return {0x25, static_cast<u8>(zones), static_cast<u8>(zones >> 8),
            static_cast<u8>(std::clamp(strength, 1, 8) - 1)};
}

TriggerEffect effect_vibration(int zone, int amplitude, int frequency) {
    zone = std::clamp(zone, 0, 9);
    const u32 amp = static_cast<u32>(std::clamp(amplitude, 1, 8) - 1);
    u32 active = 0, amps = 0;
    for (int i = zone; i < 10; ++i) {
        active |= 1u << i;
        amps |= amp << (3 * i);
    }
    TriggerEffect e{0x26,
                    static_cast<u8>(active),
                    static_cast<u8>(active >> 8),
                    static_cast<u8>(amps),
                    static_cast<u8>(amps >> 8),
                    static_cast<u8>(amps >> 16),
                    static_cast<u8>(amps >> 24)};
    e[9] = static_cast<u8>(std::clamp(frequency, 1, 255));
    return e;
}

std::array<u8, kReportSize> trigger_report(const TriggerEffect& right, const TriggerEffect& left) {
    std::array<u8, kReportSize> r{};
    r[0] = kValidRight | kValidLeft;
    std::copy(right.begin(), right.end(), r.begin() + kReportRight);
    std::copy(left.begin(), left.end(), r.begin() + kReportLeft);
    return r;
}

namespace {

// ---------------------------------------------------------------- game memory

constexpr u32 kTaskPool = 0x80481678u;  // gclib.cpp g_taskPool: [0] list head
constexpr u32 kTaskPoolEnd = kTaskPool + 256u * sizeof(task_st);
constexpr u32 kBattleCorePrio = 0x24200001u;
constexpr u32 kBattleWork = 0x805ABDF8u;
constexpr u32 kUnitSize = 43896u;
constexpr u32 kUnitLe = 336, kUnitLeMax = 344, kUnitHyper = 584, kUnitWe = 42824;
constexpr u32 kOffActing = 614712u;
constexpr u32 kPartyList = 0x804A3294u;
constexpr u32 kStatus = 0x804A2CA8u, kStatusSize = 212u, kStatusLe = 12, kStatusLeMax = 20;
constexpr u8 kPhaseCommand = 1, kPhaseHyper = 0x41;
constexpr s32 kActionTriggerWe = 50;  // b_player_turn: R below this plays the buzzer
constexpr s32 kModeField = 7;
constexpr int kSpider = 2;            // pl02_act_trg: R draws new cards

const TaskFunc kActTrg[10] = {pl00_act_trg, pl01_act_trg, pl02_act_trg, pl03_act_trg, pl04_act_trg,
                              pl05_act_trg, pl06_act_trg, pl07_act_trg, pl08_act_trg, pl09_act_trg};

enum class Scene : u8 {
    kNone,           // no game (logos, title, debug menus)
    kField,          // walking in the field: L / R turn the camera
    kFieldBusy,      // the field with a menu, an event, a conversation, a shop...
    kBattle,         // a battle, not the player's input (enemy turns, attacks, results)
    kCommand,        // a party member's command input
    kActionTrigger,  // an Action Trigger's mini game reads the controller
    kBattleMenu,     // the battle's own pause
};

struct State {
    Scene scene = Scene::kNone;
    int character = -1;          // the light bar's character (0 X .. 6 Axl), -1 none
    bool low = false;            // its life energy is at a quarter or less
    bool hyper = false;          // it is in Hyper Mode
    bool actionTrigger = false;  // kCommand: R starts an Action Trigger (enough Weapon Energy)
    bool change = false;         // kCommand: L changes party members
    int actTrg = -1;             // kActionTrigger: the character's mini game (pl0N)
    bool hyperStart = false;     // b_player_turn runs b_hyper_mode for a party member
    bool operator==(const State&) const = default;
};

const char* scene_name(Scene s) {
    static const char* const names[] = {"none", "field", "field (busy)", "battle", "command input", "Action Trigger",
                                        "battle pause"};
    return names[static_cast<int>(s)];
}

int g_lastActor = 0;       // the party unit whose turn it was last (the light bar keeps it in enemy turns)
int g_lastCharacter = -1;  // the light bar's character before (kept while a battle sets up its units)

bool low_life(s32 le, s32 max) { return max > 0 && le > 0 && le * 4 <= max; }

State read_battle(const task_st* core) {
    State s;
    s.scene = Scene::kBattle;
    s.character = g_lastCharacter;
    const u32 work = static_cast<u32>(G<s32>(kBattleWork));
    if (!core || !work) return s;
    const auto unit = [&](u32 i) { return work + kUnitSize * i; };
    const u32 acting = mem<u32>(work + kOffActing);
    if (acting < 3 && (mem<u16>(unit(acting)) & 1)) g_lastActor = static_cast<int>(acting);
    const u32 u = unit(static_cast<u32>(g_lastActor));
    if (mem<u16>(u) & 1) {
        const int id = mem<s16>(u + 2);
        if (id >= 0 && id <= 6) s.character = id;
        s.low = low_life(mem<s32>(u + kUnitLe), mem<s32>(u + kUnitLeMax));
        s.hyper = mem<u32>(u + kUnitHyper) != 0;
    }
    if (core->func == battle_pause) {
        s.scene = Scene::kBattleMenu;
        return s;
    }
    if (core->func != battle_core) return s;
    const u8 phase = core->at<u8>(25);
    if (acting < 3) {
        s.hyperStart = phase == kPhaseHyper;
        if (phase == kPhaseCommand) {
            s.scene = Scene::kCommand;
            s.actionTrigger = mem<s32>(unit(acting) + kUnitWe) >= kActionTriggerWe && !axl_trigger_none(unit(acting));
            s.change = mem<u8>(kPartyList) > 3;
        }
    }
    return s;
}

State read_state() {
    // the battle core task and an Action Trigger task
    const auto in_pool = [](const task_st* t) {
        const std::uintptr_t a = reinterpret_cast<std::uintptr_t>(t);
        return a >= kTaskPool && a < kTaskPoolEnd;
    };
    const task_st* const end = reinterpret_cast<const task_st*>(static_cast<std::uintptr_t>(0xFFFFFFFFu));
    const task_st* core = nullptr;
    int actTrg = -1;
    const task_st* t = G<task_st>(kTaskPool).next;
    for (int n = 0; n < 256 && in_pool(t) && t->next != end; ++n, t = t->next) {
        if (t->prio == kBattleCorePrio) core = t;
        for (int i = 0; i < 10; ++i)
            if (t->func == kActTrg[i]) actTrg = i;
    }
    if (game_state::battle() != game_state::Battle::None) {
        State s = read_battle(core);
        if (actTrg >= 0 && game_state::input_phase()) {
            s.scene = Scene::kActionTrigger;
            s.actTrg = actTrg;
        }
        g_lastCharacter = s.character;
        return s;
    }
    g_lastActor = 0;
    State s;
    if (!game_state::in_game()) {
        g_lastCharacter = -1;
        return s;
    }
    const int count = mem<u8>(kPartyList);
    const int leader = count > 0 && count <= 7 ? mem<s8>(kPartyList + 1) : -1;
    if (leader >= 0 && leader <= 6) {
        s.character = leader;
        const u32 st = kStatus + kStatusSize * static_cast<u32>(leader);
        s.low = low_life(mem<s32>(st + kStatusLe), mem<s32>(st + kStatusLeMax));
    }
    g_lastCharacter = s.character;
    const bool walking = g_gameMode == kModeField && !g_pauseCount && g_dispMode < 2 && g_plMode <= 1 && !g_evEyeOn;
    s.scene = walking ? Scene::kField : Scene::kFieldBusy;
    return s;
}

// ---------------------------------------------------------------- what each part gets

struct Rgb {
    u8 r, g, b;
    bool operator==(const Rgb&) const = default;
};
const Rgb kCharacterColours[7] = {
    {0, 90, 255},     // X: blue
    {230, 20, 20},    // Zero: red
    {120, 40, 220},   // Spider: violet
    {20, 200, 60},    // Massimo: green
    {255, 40, 160},   // Marino: magenta
    {255, 150, 190},  // Cinnamon: pink
    {255, 120, 0},    // Axl: orange
};
const Rgb kHyperColour = {255, 200, 40};  // gold
const Rgb kLowColour = {255, 0, 0};
// Low life energy: red and the colour take turns this long, in real time (the game's frames run
// faster while fast-forwarding and with battle_speed; each change is an output report).
constexpr u64 kFlashMs = 333;
// The colour SDL gives a DualSense / DualShock 4 for its player index (SDL's hidapi drivers, the list
// of the Linux driver): the light bar goes back to it when this file is done with the controller.
const Rgb kSdlPlayerColours[7] = {{0x00, 0x00, 0x40}, {0x40, 0x00, 0x00}, {0x00, 0x40, 0x00}, {0x20, 0x00, 0x20},
                                  {0x20, 0x10, 0x00}, {0x00, 0x10, 0x10}, {0x10, 0x10, 0x10}};

Rgb sdl_colour(SDL_Gamepad* pad) {
    const int i = SDL_GetGamepadPlayerIndex(pad);
    return kSdlPlayerColours[i >= 0 ? i % 7 : 0];
}

// The resistances (DualSense). The game counts L and R as pressed from the analog value 0x40 of 255
// on (get_control in gclib.cpp: a quarter of the travel, inside zone 2 of 0..9; input.cpp's digital
// bit above 200 is not what it reads), and the effect changes the frame the press is taken (the
// scene changes): so they start at zone 2, the first a weapon effect can, and the press comes in
// the first part of their resistance.
TriggerEffect click() { return effect_weapon(2, 3, 3); }       // light click where the game counts the press
TriggerEffect fire() { return effect_weapon(2, 5, 8); }        // the Action Trigger: a firm pull that breaks
TriggerEffect locked() { return effect_feedback(2, 8); }       // not enough Weapon Energy: stiff
TriggerEffect soft() { return effect_feedback(2, 3); }         // party change: an even, soft resistance
TriggerEffect redraw() { return effect_weapon(2, 4, 5); }      // Spider's new cards

// The GameCube control (input::Control) a physical trigger axis is bound to on this controller
// (L, R and Z first), -1 none.
int bound_control(input::Family family, int axis) {
    const input::PadBindings& pb = host_config().controls.profiles[input::profile_of(family)];
    const input::PadSource s{input::PadSource::kAxisPlus, static_cast<u8>(axis)};
    const auto has = [&](int c) { return std::find(pb.pad[c].begin(), pb.pad[c].end(), s) != pb.pad[c].end(); };
    for (int c : {input::kR, input::kL, input::kZ})
        if (has(c)) return c;
    for (int c = 0; c < input::kPadControlCount; ++c)
        if (has(c)) return c;
    return -1;
}

TriggerEffect effect_for(int control, const State& s) {
    switch (s.scene) {
    case Scene::kField:
        if (control == input::kL || control == input::kR) return click();
        break;
    case Scene::kCommand:
        if (control == input::kR) return s.actionTrigger ? fire() : locked();
        if (control == input::kL && s.change) return soft();
        if (control == input::kZ) return click();
        break;
    case Scene::kActionTrigger:
        if (control == input::kR && s.actTrg == kSpider) return redraw();
        break;
    default: break;
    }
    return effect_off();
}

// The moments that pulse: a DualSense trigger vibrates for a few frames, an Xbox trigger motor runs.
enum class Moment { kFire, kRefused, kChange, kHyper, kCamera, kRedraw };
struct Pulse {
    int control;      // the GameCube control whose trigger pulses (-1: see the moment)
    int amplitude;    // DualSense vibration 1..8, 0 none
    int frequency;    // Hz
    int frames;
    double motor;     // Xbox trigger motor: share of the full level at rumble_strength 50, 0 none
    u32 ms;
};
Pulse pulse_of(Moment m) {
    switch (m) {
    case Moment::kFire: return {input::kR, 6, 40, 12, 0.7, 160};
    case Moment::kRefused: return {input::kR, 0, 0, 0, 0.25, 60};  // (the DualSense's stiff trigger said it)
    case Moment::kChange: return {input::kL, 3, 30, 8, 0.45, 100};
    case Moment::kHyper: return {-1, 5, 25, 40, 0.6, 350};       // (both triggers)
    case Moment::kCamera: return {-1, 0, 0, 0, 0.2, 40};         // (L or R; the DualSense's click said it)
    case Moment::kRedraw: return {input::kR, 4, 50, 8, 0.4, 80};
    }
    return {};
}
const char* moment_name(Moment m) {
    static const char* const names[] = {"Action Trigger", "Action Trigger refused", "party change", "Hyper Mode",
                                        "camera", "new cards"};
    return names[static_cast<int>(m)];
}

// ---------------------------------------------------------------- the controller

constexpr int kLeft = 0, kRight = 1;
const int kAxes[2] = {SDL_GAMEPAD_AXIS_LEFT_TRIGGER, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER};
constexpr int kPulledAxis = 8192;  // a trigger past a quarter (get_control: 0x40 of 255): the press came from it

// What player 1's controller has from this file.
struct Sent {
    SDL_JoystickID id = 0;
    bool virtualPad = false;
    std::optional<Rgb> colour;                         // nullopt: SDL's colour
    TriggerEffect effects[2] = {effect_off(), effect_off()};
    u64 motorUntil = 0;                                // SDL ticks: a trigger motor may run until then
    bool logged = false;                               // the log named what the controller gets
    bool sentReal = false;                             // a report went to real hardware (shutdown waits)
};
Sent g_sent;
State g_prev;
bool g_paused = false;
struct Running {
    TriggerEffect effect = effect_off();
    int frames = 0;
};
Running g_pulse[2];  // DualSense: the vibration of each trigger and its frames left

bool allowed() {
    const HostConfig& c = host_config();
    return !c.automated || c.testPadFeedback;
}

bool has_cap(SDL_Gamepad* pad, const char* prop) {
    return SDL_GetBooleanProperty(SDL_GetGamepadProperties(pad), prop, false);
}

struct Caps {
    bool lightBar = false, triggers = false, motors = false;
};
Caps caps_of(SDL_Gamepad* pad, input::Family f) {
    Caps c;
    c.lightBar = (f == input::Family::kPlayStation4 || f == input::Family::kPlayStation5) &&
                 has_cap(pad, SDL_PROP_GAMEPAD_CAP_RGB_LED_BOOLEAN);
    c.triggers = f == input::Family::kPlayStation5;
    c.motors = f == input::Family::kXbox && has_cap(pad, SDL_PROP_GAMEPAD_CAP_TRIGGER_RUMBLE_BOOLEAN);
    return c;
}

void set_colour(SDL_Gamepad* pad, const std::optional<Rgb>& colour) {
    const Rgb c = colour ? *colour : sdl_colour(pad);
    SDL_SetGamepadLED(pad, c.r, c.g, c.b);
    g_sent.colour = colour;
    if (!g_sent.virtualPad) g_sent.sentReal = true;
}

void set_effects(SDL_Gamepad* pad, const TriggerEffect& left, const TriggerEffect& right) {
    const std::array<u8, kReportSize> report = trigger_report(right, left);
    if (!SDL_SendGamepadEffect(pad, report.data(), kReportSize)) {
        static bool warned = false;
        if (!warned) log_warn("controller feedback: the trigger effects were not taken: %s", SDL_GetError());
        warned = true;
    }
    g_sent.effects[kLeft] = left;
    g_sent.effects[kRight] = right;
    if (!g_sent.virtualPad) g_sent.sentReal = true;
}

void stop_motors(SDL_Gamepad* pad) {
    if (!g_sent.motorUntil) return;
    if (SDL_GetTicks() < g_sent.motorUntil) SDL_RumbleGamepadTriggers(pad, 0, 0, 0);
    g_sent.motorUntil = 0;
}

// Everything back as SDL had it: triggers relaxed, SDL's colour, the motors stopped.
void release(SDL_Gamepad* pad) {
    if (g_sent.effects[kLeft] != effect_off() || g_sent.effects[kRight] != effect_off())
        set_effects(pad, effect_off(), effect_off());
    if (g_sent.colour) set_colour(pad, std::nullopt);
    stop_motors(pad);
    g_pulse[kLeft] = g_pulse[kRight] = {};
}

// Player 1's controller, if this file may drive it (automated runs: only a virtual one). A new
// controller there: the one before gets SDL's state back.
SDL_Gamepad* target() {
    SDL_Gamepad* pad = input::pad(0);
    const SDL_JoystickID id = pad ? SDL_GetGamepadID(pad) : 0;
    if (pad && host_config().automated && !SDL_IsJoystickVirtual(id)) pad = nullptr;
    const SDL_JoystickID want = pad ? id : 0;
    if (want != g_sent.id) {
        if (g_sent.id)
            if (SDL_Gamepad* old = SDL_GetGamepadFromID(g_sent.id)) release(old);
        const bool real = g_sent.sentReal;
        g_sent = {};
        g_sent.sentReal = real;
        g_sent.id = want;
        g_sent.virtualPad = want && SDL_IsJoystickVirtual(want);
        g_pulse[kLeft] = g_pulse[kRight] = {};
    }
    return pad;
}

// The moments of the frame that ran: the presses the game took in the scene before it (in the
// command input a press that was taken ends it; a refused Action Trigger keeps it).
std::vector<Moment> moments(const State& prev, const State& now, u16 trig) {
    std::vector<Moment> out;
    const bool command = prev.scene == Scene::kCommand, left = now.scene != Scene::kCommand;
    if (command && (trig & BTN_R) && prev.actionTrigger && left) out.push_back(Moment::kFire);
    if (command && (trig & BTN_R) && !prev.actionTrigger && !left) out.push_back(Moment::kRefused);
    if (command && (trig & BTN_L) && prev.change && left) out.push_back(Moment::kChange);
    if (now.hyperStart && !prev.hyperStart) out.push_back(Moment::kHyper);
    if (prev.scene == Scene::kField && (trig & (BTN_L | BTN_R))) out.push_back(Moment::kCamera);
    if (prev.scene == Scene::kActionTrigger && prev.actTrg == kSpider && (trig & BTN_R)) out.push_back(Moment::kRedraw);
    return out;
}

}  // namespace

void frame(bool focused) {
    if (!allowed()) return;
    const State now = read_state();
    const State prev = g_prev;
    g_prev = now;
    if (host_config().testPadFeedback && !(now == prev))
        log_info("controller feedback: frame %u: %s, character %d%s%s%s%s%s", host_frame_count(), scene_name(now.scene),
                 now.character, now.low ? ", low life energy" : "", now.hyper ? ", Hyper Mode" : "",
                 now.scene == Scene::kCommand ? (now.actionTrigger ? ", Action Trigger ready" : ", Action Trigger not ready") : "",
                 now.change ? ", party change" : "",
                 now.actTrg >= 0 ? (", pl0" + std::to_string(now.actTrg) + "_act_trg").c_str() : "");
    SDL_Gamepad* pad = target();
    if (!pad) return;
    const input::Family family = input::pad_family(0);
    const Caps caps = caps_of(pad, family);
    if (!caps.lightBar && !caps.triggers && !caps.motors) return;  // every other family: nothing is sent
    const input::Bindings& bind = host_config().controls;
    const bool live = focused && !g_paused && now.scene != Scene::kNone;

    if (!g_sent.logged) {
        g_sent.logged = true;
        log_info("controller feedback: %s:%s%s%s", input::family_name(family), caps.lightBar ? " light bar" : "",
                 caps.triggers ? " adaptive triggers" : "", caps.motors ? " trigger rumble" : "");
    }

    // which GameCube control each trigger presses, and whether it is pulled now
    int control[2];
    bool pulled[2];
    for (int side = 0; side < 2; ++side) {
        control[side] = bound_control(family, kAxes[side]);
        pulled[side] = SDL_GetGamepadAxis(pad, static_cast<SDL_GamepadAxis>(kAxes[side])) >= kPulledAxis;
    }

    // the moments: a DualSense trigger vibrates, an Xbox trigger motor runs
    const std::vector<Moment> events = live ? moments(prev, now, g_pad[0].trig) : std::vector<Moment>{};
    u16 motor[2] = {};
    u32 motorMs = 0;
    for (Moment m : events) {
        const Pulse p = pulse_of(m);
        for (int side = 0; side < 2; ++side) {
            // a press pulses the trigger that made it; Hyper Mode both triggers
            bool on = true;
            if (m == Moment::kCamera) on = (control[side] == input::kL || control[side] == input::kR) && pulled[side];
            else if (m != Moment::kHyper) on = control[side] == p.control && pulled[side];
            if (!on) continue;
            if (caps.triggers && bind.adaptiveTriggers && p.amplitude > 0) {
                g_pulse[side].effect = effect_vibration(0, p.amplitude, p.frequency);
                g_pulse[side].frames = p.frames;
            }
            if (caps.motors && bind.triggerRumble && bind.rumble && p.motor > 0) {
                const double level = p.motor * 65535.0 * bind.rumbleStrength / 50.0;
                motor[side] = std::max(motor[side], static_cast<u16>(std::min(65535.0, level)));
                motorMs = std::max(motorMs, p.ms);
            }
        }
        if (host_config().testPadFeedback) log_info("controller feedback: frame %u: %s", host_frame_count(), moment_name(m));
    }

    // the light bar
    if (caps.lightBar) {
        std::optional<Rgb> want;
        if (bind.lightbar && now.scene != Scene::kNone && now.character >= 0) {
            want = now.hyper ? kHyperColour : kCharacterColours[now.character];
            if (now.low && (SDL_GetTicks() / kFlashMs) % 2 == 0) want = kLowColour;
        }
        if (want != g_sent.colour) set_colour(pad, want);
    }

    // the adaptive triggers
    if (caps.triggers) {
        TriggerEffect want[2] = {effect_off(), effect_off()};
        for (int side = 0; side < 2; ++side) {
            if (!live || !bind.adaptiveTriggers) {
                g_pulse[side] = {};
                continue;
            }
            want[side] = effect_for(control[side], now);
            if (g_pulse[side].frames > 0) {
                want[side] = g_pulse[side].effect;
                --g_pulse[side].frames;
            }
        }
        if (want[kLeft] != g_sent.effects[kLeft] || want[kRight] != g_sent.effects[kRight])
            set_effects(pad, want[kLeft], want[kRight]);
    }

    // the trigger motors
    if (caps.motors) {
        if (!live || !bind.triggerRumble || !bind.rumble) {
            stop_motors(pad);
        } else if (motorMs) {
            SDL_RumbleGamepadTriggers(pad, motor[kLeft], motor[kRight], motorMs);
            g_sent.motorUntil = SDL_GetTicks() + motorMs;
            if (!g_sent.virtualPad) g_sent.sentReal = true;
        }
    }
}

void pause(bool paused) {
    g_paused = paused;
    if (!paused || !allowed()) return;
    SDL_Gamepad* pad = target();
    if (!pad) return;
    // the triggers relax at once and the motors stop (the light bar stays)
    g_pulse[kLeft] = g_pulse[kRight] = {};
    if (g_sent.effects[kLeft] != effect_off() || g_sent.effects[kRight] != effect_off())
        set_effects(pad, effect_off(), effect_off());
    stop_motors(pad);
}

void shutdown() {
    if (g_sent.id)
        if (SDL_Gamepad* pad = SDL_GetGamepadFromID(g_sent.id)) release(pad);
    // SDL sends the reports from its rumble thread and drops what is still queued when it quits
    if (g_sent.sentReal) SDL_Delay(60);
    g_sent = {};
}

}  // namespace pad_feedback
