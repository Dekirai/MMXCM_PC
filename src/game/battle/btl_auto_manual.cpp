// Port: auto battle for levelling (settings.ini auto_battle: off, attack, repeat; HostConfig::autoBattle;
// players get attack, automated runs off unless --auto-battle). It only presses what a player presses:
// get_control hands battle_auto_pad player 1's PADStatus before the game turns it into g_pad[0], and in
// a party member's command input (battle_core step 10, b_player_turn phase 1) it adds one button a
// frame, every third frame, as a player tapping them would. Nothing of the game's memory is written.
//
// Turning it on and off: the C stick (any direction, one push) in battle. It is the one control the
// command input does not read (b_player_turn reads Start, the two sub weapon buttons of 0x805AB880, L,
// Z, B, R, A and the D-pad); battle_core turns a push up or down into the page keys of the battle menus'
// lists (ctrl_cursor), and the analyzer and Cinnamon's Action Trigger read it, so pushes are taken only
// while none of those is on screen (battle_hud_covered: the battle menus, the analyzer, the Action
// Triggers, the Final Strike, the results). On: the game's decide sound (1), off: its cancel sound (2).
// It stays on from battle to battle until it is turned off (not saved: every start begins with it off);
// turning it off is the player's way to take over at any time, also in the middle of a turn. It turns
// itself off when the title screen comes (no gamemain: a game over, a reset, the way to New Game or a
// memory card load) and when a save is loaded (set_load_data: a quick load, a slot of the Extras
// book, the memory card, the boss rush), so a game always begins with the player in command.
//
// What it presses in a command input, 20 frames after it began (the command navigator has slid in):
// - attack: A, the main weapon's normal attack, on the enemy under the game's cursor. b_make_target_list
//   puts the cursor on the first living enemy of the battle's unit order at each turn, so the party
//   attacks one enemy until it falls (chosen over the lowest life energy: no cursor moves, and the
//   target the game shows is the one hit).
// - repeat: the fighter's last command of this battle that the player gave (kept per character; a turn
//   auto battle pressed keeps it and only moves its enemy on to the one hit, so a sub weapon left out
//   for want of Weapon Energy goes again once the energy suffices): the cursor goes back to the enemy
//   it attacked while that one lives
//   (D-pad down, which moves the cursor to the next entry of the list, as often as needed), the sub
//   weapons it fired go again (X / Y as 0x805AB880 maps them) while the sub weapon is still offered
//   this turn (b_player_turn clears its pointer at +208 / +212 of the core work once fired) and the
//   fighter has the Weapon Energy (unit +42824) for its cost (+42868 / +42870), then A. A turn that
//   ended in anything else (the item menu, Hyper Mode, the Z shortcut, a party change, an Action
//   Trigger) becomes a plain attack: auto battle never uses items, never starts Hyper Mode, never
//   presses R and never takes part in an Action Trigger's or a Final Strike's timed presses. So a
//   challenge run's rules (platform/challenge.h: the battle menu's and the Z shortcut's Item, Sub
//   Tank, Hyper Mode and Run) never meet it, and it needs no check of its own.
// - every mode: when an attack makes a Final Strike possible, the game asks (b_fs_check: A starts it,
//   B or its 3 second timer let it go); auto battle presses B after half a second.
// Each press is checked before the next one (the cursor moved, the sub weapon's pointer cleared); a
// press the game did not take ends the plan with A, and an A that does not end the command input in
// 40 frames is tried twice more, then the turn is left to the player (the log says why).
//
// Safety pauses (the badge says which): a party member on the field (units 0..2) with life energy
// below 30 % of its maximum (a fallen one counts), and, unless auto_battle_bosses=continue, a battle
// with a boss (an enemy unit whose entry the enemy lexicon marks as a boss: kind 7 or the boss slot of
// an event battle). While paused nothing is pressed; it goes on by itself once no fighter is low (a
// boss battle stays paused until it ends).
//
// The badge (battle_auto_draw, after battle_info_draw in battle_cockpit): a dark panel in the game's
// font under the left end of the command navigator (x 232..332, y 78..114: below its sub weapon's
// Weapon Energy and left of Menu, and below the band of the action names, which reaches y 75; tagged
// for the right edge like the navigator): "{C} AUTO" in green with the mode, in orange
// with the reason of a pause, and grey without a second line in a command input while it is off (so
// the button can be found). Shown while the game shows its party status panel (as the enemy info) and
// no battle menu, analyzer, Action Trigger, Final Strike or results cover the top of the screen.
//
// mmxcm.log names each choice ("auto battle [frame N]: Zero: repeat: sub weapon X + attack on Preon Spark
// (unit 4, id 0)"), each
// recorded command of the player in repeat mode, the pauses and the toggles.
#include "game/battle/battle.h"
#include "game/battle/battle_manual.h"

#include "common/log.h"
#include "game/engine.h"
#include "game/game.h"
#include "game/mdlware.h"
#include "game/memory.h"
#include "game/port_text.h"
#include "game/snd/snd.h"
#include "platform/discord_presence.h"
#include "platform/game_state.h"
#include "platform/host.h"
#include "platform/lexicon.h"

#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <string>
#include <vector>

namespace {

constexpr u32 kTaskPool = 0x80481678u;  // gclib.cpp g_taskPool
constexpr u32 kTaskPoolEnd = kTaskPool + 256u * sizeof(task_st);
constexpr u32 kBattleCorePrio = 0x24200001u;  // make_battle_core's task
constexpr u32 kBattleWork = 0x805ABDF8u;
constexpr u32 kUnitSize = 43896u;
constexpr u32 kUnitLe = 336, kUnitLeMax = 344, kUnitWe = 42824, kUnitSubCost = 42868;  // (+2: the second)
constexpr u32 kActing = 614712;      // battle work: the acting unit
constexpr u32 kTarget = 614716;      // battle work: the unit under the cursor
constexpr u32 kCursor = 614824;      // battle work: s8 the cursor's entry, s8 the entry count, then the
constexpr u32 kTargetList = 614826;  // entries, 7 bytes each (the first byte the unit)
constexpr u32 kHudBits = 614600u;    // battle work: bit 2 the party status panel is drawn
constexpr u32 kSubButtons = 0x805AB880u;  // the two sub weapons' buttons (u16 each)
constexpr u32 kCmdCount = 0x805ABBD0u;    // gclib.cpp g_cmdCount
constexpr int kCmdBudget = 480;
constexpr u8 kStepPlayerTurn = 10, kPhaseCommand = 1;
constexpr u32 kCoreSubWeapon = 24 + 208;  // core task: b_player_turn's work +208 / +212, the sub weapons offered

constexpr int kStartDelay = 20;  // frames from the start of a command input to the first press
constexpr int kPressGap = 3;     // a press, two frames released, then the next one
constexpr int kAttackWait = 40;  // frames an A may take to end the command input
constexpr int kAttackTries = 3;
constexpr int kDeclineDelay = 30;  // frames before B lets a Final Strike go
constexpr int kLowPercent = 30;

const char* const kCharacters[7] = {"X", "Zero", "Spider", "Massimo", "Marino", "Cinnamon", "Axl"};

// mmxcm.log, with the frame: "auto battle [frame N]: ..."
template <typename... Args>
void note(const char* fmt, Args... args) {
    const std::string f = std::string("auto battle [frame %u]: ") + fmt;
    log_info(f.c_str(), host_frame_count(), args...);
}

const char* character_name(int id) { return id >= 0 && id < 7 ? kCharacters[id] : "?"; }

u32 work() { return static_cast<u32>(G<s32>(kBattleWork)); }
u32 unit(u32 i) { return work() + kUnitSize * i; }

std::string enemy_name(u32 u) {
    const int id = mem<s16>(unit(u) + 2);
    std::string n = discord_presence::game_name(discord_presence::NameList::kEnemies, id, 0);
    return (n.empty() ? "enemy" : n) + " (unit " + std::to_string(u) + ", id " + std::to_string(id) + ")";
}

// ---------------------------------------------------------------- what the game shows

struct Scene {
    task_st* core = nullptr;   // the battle core task (battle_core or battle_pause)
    task_st* fsCheck = nullptr;  // b_fs_check: the question whether to start a Final Strike
    bool command = false;      // a party member's command input
    u32 acting = 0;
    int character = -1;
};

bool in_pool(const task_st* t) {
    const std::uintptr_t a = reinterpret_cast<std::uintptr_t>(t);
    return a >= kTaskPool && a < kTaskPoolEnd;
}

Scene read_scene() {
    Scene s;
    const task_st* const end = reinterpret_cast<const task_st*>(static_cast<std::uintptr_t>(0xFFFFFFFFu));
    task_st* t = G<task_st>(kTaskPool).next;
    for (int n = 0; n < 256 && in_pool(t) && t->next != end; ++n, t = t->next) {
        if (t->prio == kBattleCorePrio) s.core = t;
        if (t->func == b_fs_check) s.fsCheck = t;
    }
    if (!s.core || !work() || s.core->func != battle_core) return s;
    s.acting = mem<u32>(work() + kActing);
    if (s.acting < 3 && (mem<u16>(unit(s.acting)) & 1)) {
        s.character = mem<s16>(unit(s.acting) + 2);
        s.command = s.core->at<u8>(24) == kStepPlayerTurn && s.core->at<u8>(25) == kPhaseCommand;
    }
    return s;
}

// ---------------------------------------------------------------- state

// A fighter's last command of this battle (repeat).
struct Record {
    bool valid = false;
    bool attack = false;  // A (else something repeat does not repeat: a plain attack)
    bool sub[2] = {};     // the sub weapons it fired
    u32 target = 0;       // the unit under the cursor
};

enum class Pause { kNone, kLowLife, kBoss };

struct Step {
    enum Kind { kCursor, kSub, kAttack } kind;
    u16 buttons;
    int arg;  // kCursor: the entry the cursor moves to; kSub: 0 / 1
};

struct State {
    bool on = false;         // turned on with the C stick
    bool stickHeld = false;  // the C stick is pushed (hysteresis)
    bool inBattle = false;
    bool boss = false;       // a boss was seen in this battle
    Pause pause = Pause::kNone;
    Record records[7];
    // the command input in progress
    bool inCommand = false;
    u32 commandUnit = 0;
    int commandCharacter = -1;
    int commandFrames = 0;
    bool offered[2] = {};  // sub weapons offered when it began
    u32 lastTarget = 0;
    // the plan for it (auto)
    bool planned = false, done = false;
    std::vector<Step> steps;
    size_t next = 0;
    int wait = 0;         // frames until the next press (or the check of the last one)
    bool checking = false;
    int attackFrames = 0, attackTries = 0;
    int fsFrames = 0;     // frames the Final Strike question was open
};
State g;

void reset_command() {
    g.inCommand = false;
    g.planned = g.done = g.checking = false;
    g.steps.clear();
    g.next = 0;
    g.wait = 0;
    g.attackFrames = g.attackTries = 0;
}

void reset_battle() {
    g.inBattle = false;
    g.boss = false;
    g.pause = Pause::kNone;
    for (Record& r : g.records) r = Record{};
    reset_command();
    g.fsFrames = 0;
}

bool target_alive(u32 u) {
    return u >= 3 && u < 7 && (mem<u16>(unit(u)) & 0x11) == 1 && mem<s32>(unit(u) + kUnitLe) > 0;
}

int target_count() { return mem<s8>(work() + kCursor + 1); }
int cursor() { return mem<s8>(work() + kCursor); }
u32 target_entry(int i) { return static_cast<u32>(mem<s8>(work() + kTargetList + 7u * static_cast<u32>(i))); }

u16 sub_button(int i) { return mem<u16>(kSubButtons + 2u * static_cast<u32>(i)); }
bool sub_offered(const task_st* core, int i) { return core->at<u32>(kCoreSubWeapon + 4u * static_cast<u32>(i)) != 0; }

Pause find_pause() {
    if (!host_config().autoBattleBosses) {
        if (!g.boss) {
            for (u32 u = 3; u < 7; ++u) {
                if (!(mem<u16>(unit(u)) & 1)) continue;
                lexicon::Loot l;
                if (lexicon::loot(mem<s16>(unit(u) + 2), l) && l.boss) {
                    g.boss = true;
                    note("paused, a boss battle (%s)", enemy_name(u).c_str());
                    break;
                }
            }
        }
        if (g.boss) return Pause::kBoss;
    }
    for (u32 u = 0; u < 3; ++u) {
        if (!(mem<u16>(unit(u)) & 1)) continue;
        const s32 le = mem<s32>(unit(u) + kUnitLe), max = mem<s32>(unit(u) + kUnitLeMax);
        if (max > 0 && static_cast<s64>(le) * 100 < static_cast<s64>(max) * kLowPercent) return Pause::kLowLife;
    }
    return Pause::kNone;
}

// The C stick may turn auto battle on or off: a battle on screen (its core task, from the battle's
// entrance on; not its pause menu) and nothing that reads the C stick or covers the badge.
bool stick_free(const Scene& s) { return s.core && s.core->func != battle_pause && !battle_hud_covered(); }

// ---------------------------------------------------------------- the plan of a command input

void plan(const Scene& s) {
    g.planned = true;
    g.steps.clear();
    g.next = 0;
    const int mode = host_config().autoBattle;
    const int c = s.character;
    const u32 u = unit(s.acting);
    std::string what;
    if (mode == 2 && c >= 0 && c < 7 && g.records[c].valid) {
        const Record& r = g.records[c];
        // the same enemy while it lives (else the game's cursor)
        if (target_alive(r.target)) {
            const int count = target_count(), at = cursor();
            for (int i = 0; i < count; ++i)
                if (target_entry(i) == r.target) {
                    for (int k = 1; k <= (i - at + count) % count; ++k)
                        g.steps.push_back({Step::kCursor, PAD_BUTTON_DOWN, (at + k) % count});
                    break;
                }
        }
        // the sub weapons it fired, while they are offered and the Weapon Energy lasts
        s32 we = mem<s32>(u + kUnitWe);
        for (int i = 0; i < 2; ++i) {
            if (!r.sub[i]) continue;
            const s32 cost = mem<s16>(u + kUnitSubCost + 2u * static_cast<u32>(i));
            if (!sub_offered(s.core, i)) {
                what += i ? " (sub weapon Y not offered)" : " (sub weapon X not offered)";
            } else if (we < cost) {
                what += i ? " (Y: not enough WE)" : " (X: not enough WE)";
            } else {
                we -= cost;
                g.steps.push_back({Step::kSub, sub_button(i), i});
            }
        }
        if (!r.attack) what += " (its last command is not repeated: attack)";
    } else if (mode == 2) {
        what += " (no command of its own in this battle yet)";
    }
    g.steps.push_back({Step::kAttack, PAD_BUTTON_A, 0});
    // the log: what is pressed, on whom
    u32 target = mem<u32>(work() + kTarget);
    std::string line;
    for (const Step& st : g.steps) {
        if (st.kind == Step::kCursor) target = target_entry(st.arg);
        if (st.kind == Step::kSub) line += st.arg ? "sub weapon Y + " : "sub weapon X + ";
    }
    const auto moves = std::count_if(g.steps.begin(), g.steps.end(), [](const Step& st) { return st.kind == Step::kCursor; });
    const std::string how = moves ? " (cursor " + std::to_string(moves) + " down)" : " (the game's cursor)";
    note("%s: %s%sattack on %s%s%s", character_name(c), mode == 2 ? "repeat: " : "", line.c_str(),
             enemy_name(target).c_str(), how.c_str(), what.c_str());
}

// The buttons to add this frame in a command input.
u16 drive_command(const Scene& s) {
    if (g.done) return 0;
    if (!g.planned) {
        if (g.commandFrames < kStartDelay) return 0;
        plan(s);
    }
    if (g.wait > 0) {
        --g.wait;
        return 0;
    }
    if (g.checking) {
        g.checking = false;
        const Step& last = g.steps[g.next - 1];
        bool taken = true;
        if (last.kind == Step::kCursor) taken = cursor() == last.arg;
        else if (last.kind == Step::kSub) taken = !sub_offered(s.core, last.arg);
        if (!taken) {
            note("%s: the game did not take %s; attack on the game's cursor",
                     character_name(s.character), last.kind == Step::kCursor ? "the cursor move" : "the sub weapon");
            while (g.next < g.steps.size() && g.steps[g.next].kind != Step::kAttack) ++g.next;
        }
    }
    if (g.next >= g.steps.size()) {
        // A was pressed and the command input goes on: again, then the player's
        if (++g.attackFrames < kAttackWait) return 0;
        if (++g.attackTries >= kAttackTries) {
            note("%s: the command input did not take A; left to the player", character_name(s.character));
            g.done = true;
            return 0;
        }
        g.attackFrames = 0;
        g.wait = kPressGap - 1;
        return PAD_BUTTON_A;
    }
    const Step& st = g.steps[g.next++];
    g.wait = kPressGap - 1;
    g.checking = st.kind != Step::kAttack;
    return st.buttons;
}

// The command input that just ended: what the fighter did, for repeat. A turn auto battle pressed
// (autoTurn) keeps the fighter's record, its sub weapons and whether it attacks, and takes only the
// enemy under the cursor (the one it moved back to, or the game's choice once that one fell): what it
// left out this turn (a sub weapon without the Weapon Energy, or not offered) is still meant for the
// next. A turn of the player's (auto battle off, paused, or the turn left to the player) replaces it.
void record_command(const Scene& s, u8 phase, bool autoTurn) {
    if (g.commandCharacter < 0 || g.commandCharacter >= 7) return;
    Record& r = g.records[g.commandCharacter];
    if (autoTurn && r.valid) {
        r.target = g.lastTarget;
        return;
    }
    r.valid = true;
    r.attack = phase == 10 || phase == 29;  // (b_player_turn's A: the normal attack; 29 Zero's combo start)
    for (int i = 0; i < 2; ++i) r.sub[i] = g.offered[i] && !sub_offered(s.core, i);
    r.target = g.lastTarget;
    if (host_config().autoBattle != 2) return;
    std::string what = std::string(r.sub[0] ? "sub weapon X + " : "") + (r.sub[1] ? "sub weapon Y + " : "");
    what += r.attack ? "attack on " + enemy_name(r.target) : "another command (phase " + std::to_string(phase) + ")";
    note("recorded %s: %s", character_name(g.commandCharacter), what.c_str());
}

}  // namespace

void battle_auto_pad(PADStatus* status) {
    const int mode = host_config().autoBattle;
    if (mode <= 0) {
        if (g.on || g.inBattle) {
            g.on = false;
            reset_battle();
        }
        return;
    }
    const Scene s = read_scene();
    if (!s.core) {
        if (g.inBattle) reset_battle();
        g.stickHeld = false;
        // the title screen (no game runs): the next game begins with the player in command
        if (g.on && !game_state::in_game()) {
            g.on = false;
            note("off, the title screen");
        }
        return;
    }
    g.inBattle = true;

    // the C stick: one push turns it on or off (PADClamp leaves at most 44 of it: past 24 pushed, below
    // 10 released again)
    const int cx = status->substickX, cy = status->substickY;
    const int push = cx * cx + cy * cy;
    const bool pushed = push >= 24 * 24;
    const bool edge = pushed && !g.stickHeld;
    if (pushed) g.stickHeld = true;
    else if (push < 10 * 10) g.stickHeld = false;
    if (edge && stick_free(s)) {
        g.on = !g.on;
        Se_On(0, g.on ? 1 : 2, nullptr);
        note("%s (%s)", g.on ? "on" : "off, the player takes over", mode == 2 ? "repeat" : "attack");
        reset_command();
        g.fsFrames = 0;
    }

    // the command input: its start, what the fighter did (repeat), and the plan
    if (s.command && (!g.inCommand || g.commandUnit != s.acting)) {
        reset_command();
        g.inCommand = true;
        g.commandUnit = s.acting;
        g.commandCharacter = s.character;
        g.commandFrames = 0;
        for (int i = 0; i < 2; ++i) g.offered[i] = sub_offered(s.core, i);
    }
    if (s.command) {
        ++g.commandFrames;
        g.lastTarget = mem<u32>(work() + kTarget);
    } else if (g.inCommand && s.core->func == battle_core) {
        // (the battle's pause keeps the command input; it goes on after it)
        const bool autoTurn = g.on && g.planned && !g.done && g.pause == Pause::kNone;
        if (s.core->at<u8>(24) == kStepPlayerTurn) record_command(s, s.core->at<u8>(25), autoTurn);
        reset_command();
    }

    if (!g.on) return;
    const Pause pause = find_pause();
    if (pause != g.pause) {
        if (pause == Pause::kLowLife) note("paused, a fighter's life energy is below %d %%", kLowPercent);
        else if (pause == Pause::kNone) note("goes on");
        g.pause = pause;
    }
    if (pause != Pause::kNone) return;

    u16 add = 0;
    if (s.command) add = drive_command(s);
    // the Final Strike question: let it go
    if (s.fsCheck && s.fsCheck->mode == 1) {
        if (++g.fsFrames == kDeclineDelay || (g.fsFrames > kDeclineDelay && (g.fsFrames - kDeclineDelay) % 30 == 0)) {
            note("lets the Final Strike go (B)");
            add |= PAD_BUTTON_B;
        }
    } else {
        g.fsFrames = 0;
    }
    status->button |= add;
}

void battle_auto_loaded() {
    if (!g.on) return;
    g.on = false;
    reset_command();
    note("off, a save was loaded");
}

// ---------------------------------------------------------------- the badge

namespace {

constexpr s16 kBadgeX = 232, kBadgeY = 78, kBadgeW = 100;
constexpr s16 kPrioBack = 8, kPrioFront = 7;
constexpr u32 kBackColor = 0x00081CA0u;  // (the enemy info's panel)

const PortText kTitle{{"{C} AUTO", "{C} AUTO", "{C} AUTO"}, kBadgeW - 8};
const PortText kAttack{{"Attack", "Attaque", "Angriff"}, kBadgeW - 8};
const PortText kRepeat{{"Repeat", "Répéter", "Wiederholen"}, kBadgeW - 8};
const PortText kLowLife{{"LE < 30 %", "EV < 30 %", "LE < 30 %"}, kBadgeW - 8};
const PortText kBoss{{"Boss battle", "Boss", "Bosskampf"}, kBadgeW - 8};

}  // namespace

void battle_auto_draw(u32 cockpitFlags) {
    const int mode = host_config().autoBattle;
    if (mode <= 0) return;
    const u32 w = work();
    if (!w || !(cockpitFlags & 1) || (cockpitFlags & 8) || !(mem<u32>(w + kHudBits) & 4)) return;
    if (!g.on && !g.inCommand) return;
    if (mem<u16>(kCmdCount) >= kCmdBudget || battle_hud_covered()) return;
    const PortText* second = nullptr;
    s16 color = 7;
    if (g.on) {
        color = g.pause == Pause::kNone ? 5 : 2;
        second = g.pause == Pause::kLowLife ? &kLowLife : g.pause == Pause::kBoss ? &kBoss : mode == 2 ? &kRepeat : &kAttack;
    }
    const s32 edge = hud_edge(kHudRight);
    const s16 h = second ? 36 : 20;
    disp_panel(kBadgeX, kBadgeY, kBadgeX + kBadgeW, static_cast<s16>(kBadgeY + h), kBackColor, 18, kPrioBack);
    disp_port_text(kBadgeX + 4, kBadgeY + 1, kTitle, color, kPrioFront, 16);
    if (second)
        disp_port_text(kBadgeX + 4, kBadgeY + 17, *second, g.pause == Pause::kNone ? 0 : 2, kPrioFront, 16);
    hud_edge(edge);
}
