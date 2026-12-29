// The built-in cheats and the Cheats tab (cheats.h).
#include "platform/cheats.h"

#include "common/log.h"
#include "game/battle/battle.h"
#include "game/memory.h"
#include "platform/dispatch.h"
#include "platform/host.h"
#include "platform/level_limit.h"
#include "platform/mechaniloids.h"
#include "platform/menu_ui.h"
#include "platform/overlay.h"
#include "platform/quicksave.h"
#include "platform/settings.h"

#include <imgui.h>

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <string>
#include <vector>

namespace cheats {
namespace {

// ---------------------------------------------------------------- game memory
// The status area (0x804A2C94.., big-endian, saved) and the dispatch records of the MASTER_WORK
// header (native); mem<T> picks the byte order, each field is accessed with the game's own width.
constexpr u32 kSavedWork = 0x804A2060;  // the whole of it: the header ..
constexpr u32 kSavedWorkSize = 0x1898;  // .. and the status area up to 0x804A38F8
constexpr u32 kZenny = 0x804A2C94;      // s32, cap 9,999,999 (item_add)
constexpr u32 kFmEnergy = 0x804A2C98;   // s32, cap 9,999,999
constexpr u32 kStatus = 0x804A2CA8;     // + 212 * id: s32 level, s32 id, s32 EXP, ...
constexpr u32 kStatusSize = 212;
constexpr u32 kParty = 0x804A3294;      // u8 count, then the character ids
constexpr u32 kTankCount = 0x804A329C;  // u8, max 10
constexpr u32 kTankPieces = 0x804A329D; // u8, 4 make a tank
constexpr u32 kTankEnergy = 0x804A329E; // s16, max 100 x count
constexpr u32 kWeaponList = 0x804A34B8; // 120 x {u16 id, u8 stock, u8 equipped}
constexpr int kWeaponSlots = 120;
constexpr u32 kWeaponIds = 0x802699F0;  // DOL: the 118 weapon ids of the game's debug routine
constexpr int kWeaponIdCount = 118;
constexpr s32 kMaxMoney = 9999999;
const char* const kCharacters[7] = {"X", "Zero", "Spider", "Massimo", "Marino", "Cinnamon", "Axl"};

// ---------------------------------------------------------------- the table

// NoCheat: conveniences that were cheats once. They mark no game and stand in other tabs (the walking
// speed in Gameplay, the dispatches in Game); here only for --cheat and --test-cheat-action.
enum class Group { Battle, Rewards, Party, Items, Debug, NoCheat };
const char* const kGroupNames[] = {"Battle", "Rewards", "Party", "Items & money", "Original debug inputs"};
constexpr int kGroupCount = 5;  // (the groups the tab shows)

enum class Kind {
    Toggle,  // a settings key 0/1
    Value,   // a settings key with a few choices
    Action,  // buttons (one or more choices) that run once
};

// A one-shot action: `choice` is the button pressed; returns the text for the notification.
using ActionFn = std::string (*)(int choice);

struct Def {
    const char* id;  // --cheat / --test-cheat-action name, log
    Group group;
    const char* name;
    const char* description;
    Kind kind;
    const char* key;                     // Toggle / Value: the settings key
    std::vector<const char*> labels;     // Value: the choices shown; Action: the buttons
    std::vector<const char*> values;     // Value: the settings values of the choices
    ActionFn run = nullptr;              // Action
    bool confirm = false;                // Action: asks first (changes the save)
    std::vector<const char*> testNames;  // Action: --test-cheat-action names per button
};

// ---- actions (field only, between two frames)

std::string act_heal(int) {
    b_pl_recover_bed();
    return "the party's life energy, Hyper Mode and sub tanks are full";
}

std::string act_level(int choice) {
    const int count = mem<u8>(kParty);
    const s32 limit = level_limit::now();
    std::string text;
    int raised = 0;
    for (int i = 0; i < count && i < 7; ++i) {
        const int id = mem<s8>(kParty + 1 + static_cast<u32>(i));
        if (id < 0 || id > 6) continue;
        const u32 st = kStatus + kStatusSize * static_cast<u32>(id);
        const s32 level = mem<s32>(st);
        if (level < 1 || level >= limit || mem<s32>(st + 4) != id) continue;  // (not set up, or nothing to gain)
        const s32 target = choice == 0 ? level + 1 : choice == 1 ? std::min(limit, level + 10) : limit;
        const s32 need = level_limit::exp_total(id, target);
        if (mem<s32>(st + 8) < need) mem<s32>(st + 8) = need;
        pl_status_set(id);  // (the game's level-up loop: stats, max LE with Force Metals, LE, Hyper)
        const s32 now = mem<s32>(st);
        log_info("cheats: %s level %d -> %d (EXP %d)", kCharacters[id], level, now, static_cast<s32>(mem<s32>(st + 8)));
        if (now > level) ++raised;
    }
    char buf[64];
    if (!raised) {
        std::snprintf(buf, sizeof(buf), "every party member has reached the level limit (%d)", static_cast<int>(limit));
        return buf;
    }
    std::snprintf(buf, sizeof(buf), "%d party member%s raised", raised, raised == 1 ? "" : "s");
    return buf;
}

std::string act_sub_tanks(int) {
    mem<u8>(kTankCount) = 10;
    mem<u8>(kTankPieces) = 0;
    mem<s16>(kTankEnergy) = 1000;
    return "10 sub tanks, full";
}

std::string act_zenny(int) {
    mem<s32>(kZenny) = kMaxMoney;
    return "9,999,999 zenny";
}

std::string act_fm_energy(int) {
    mem<s32>(kFmEnergy) = kMaxMoney;
    return "9,999,999 Force Metal Energy";
}

// item_add(code) up to `max` times (it refuses at 9 carried); the number added.
int add_up_to(s32 code, int max) {
    int n = 0;
    while (n < max && item_add(code)) ++n;
    return n;
}

std::string counted(int added, int kinds, const char* what) {
    char buf[96];
    if (!added) std::snprintf(buf, sizeof(buf), "every %s is there already", what);
    else std::snprintf(buf, sizeof(buf), "%d %ss added (%d kinds)", added, what, kinds);
    return buf;
}

// The item kinds 0..3 only: never 4 (special items: sub tank parts, tokens), 7 (key items, story
// flags) or 8 (X's room figures, Data library).
std::string act_items(int) {
    int added = 0, kinds = 0;
    for (int id = 1; id <= 31; ++id) {
        const int n = add_up_to(id, 9);
        added += n;
        kinds += n > 0;
    }
    return counted(added, kinds, "item");
}

std::string act_force_metals(int) {
    int added = 0, kinds = 0;
    for (int id = 1; id <= 92; ++id) {
        const int n = add_up_to(0x20000 | id, 9);
        added += n;
        kinds += n > 0;
    }
    return counted(added, kinds, "Force Metal");
}

// One of each weapon the player does not have yet (each can only be equipped by its owner).
std::string act_weapons(int) {
    int added = 0;
    for (int i = 0; i < kWeaponIdCount; ++i) {
        const s32 id = mem<s16>(kWeaponIds + 2u * static_cast<u32>(i));
        if (id <= 0) continue;
        bool have = false;
        for (int k = 0; k < kWeaponSlots && !have; ++k) {
            const u32 e = kWeaponList + 4u * static_cast<u32>(k);
            have = mem<u16>(e) == id && mem<u8>(e + 2) + mem<u8>(e + 3) > 0;
        }
        if (!have) added += add_up_to(0x10000 | id, 1);
    }
    return counted(added, added, "weapon");
}

std::string act_sub_weapons(int) {
    int added = 0, kinds = 0;
    for (int id = 1; id <= 43; ++id) {
        const int n = add_up_to(0x30000 | id, 9);
        added += n;
        kinds += n > 0;
    }
    return counted(added, kinds, "sub weapon");
}

std::string act_mechaniloids(int) {
    const int n = mechaniloids::give_all();
    if (!n) return "every Mechaniloid is there already";
    char buf[64];
    std::snprintf(buf, sizeof(buf), "%d Mechaniloid%s added", n, n == 1 ? "" : "s");
    return buf;
}

std::string act_dispatch(int) {
    const int n = dispatch::recall();
    if (!n) return "no team is under way";
    char buf[96];
    std::snprintf(buf, sizeof(buf), "%d team%s back: see the dispatch center", n, n == 1 ? " is" : "s are");
    return buf;
}

const std::vector<Def>& table() {
    static const std::vector<Def> defs = {
        // ---- Battle (run() every frame of a battle, game/battle/btl_cheats_manual.cpp at the hooks)
        {"invincible", Group::Battle, "Invincible party",
         "Party members take no damage and are immune to instant death; healing still works. The damage numbers "
         "show 0.",
         Kind::Toggle, "cheat_invincible"},
        {"damage", Group::Battle, "Damage to enemies",
         "The damage the party deals, in times the original (at most 99,999 a hit), or One-hit kills: every hit that "
         "deals damage defeats the enemy. Story bosses that cannot be defeated in a fight still end it the way the "
         "story wants.",
         Kind::Value, "cheat_damage", {"Original", "2x", "4x", "10x", "One-hit kills"}, {"1", "2", "4", "10", "kill"}},
        {"infinite_we", Group::Battle, "Infinite Weapon Energy",
         "Weapon Energy stays at 100 %: Action Triggers, sub weapons and specials are always ready at full power.",
         Kind::Toggle, "cheat_infinite_we"},
        {"unlimited_hyper", Group::Battle, "Unlimited Hyper Mode",
         "Hyper Mode can always be used and does not run out; after a battle the Hyper gauge is full.", Kind::Toggle,
         "cheat_unlimited_hyper"},
        {"status_immune", Group::Battle, "Immune to status effects",
         "Virus, bind, freeze, berserk, blind, instant death, drains and stat-down effects no longer affect the "
         "party. Effects already on stay until they end.",
         Kind::Toggle, "cheat_status_immune"},
        {"always_escape", Group::Battle, "Escape always works",
         "Escaping from a battle always succeeds where the game allows escaping; story and boss battles still cannot "
         "be escaped.",
         Kind::Toggle, "cheat_always_escape"},
        {"no_fm_overload", Group::Battle, "No Force Metal overload",
         "Carrying more Force Metal load than a character can bear causes no penalty at the start of a battle (the "
         "Force Metal menu still shows the overload).",
         Kind::Toggle, "cheat_no_fm_overload"},
        // ---- Rewards
        {"rewards", Group::Rewards, "Battle rewards",
         "EXP, zenny and Force Metal Energy of a battle, in times the original (the game's limits stay). Works on "
         "top of the difficulty's EXP and zenny.",
         Kind::Value, "cheat_rewards", {"Original", "2x", "5x", "10x"}, {"1", "2", "5", "10"}},
        {"always_drop", Group::Rewards, "Enemies always drop",
         "Items an enemy can drop are always obtained when it is defeated (as long as there is room for them).",
         Kind::Toggle, "cheat_always_drop"},
        {"always_steal", Group::Rewards, "Stealing always works",
         "Stealing always takes an item the enemy still holds, with a skill or a sub weapon.",
         Kind::Toggle, "cheat_always_steal"},
        // ---- Party
        {"heal", Group::Party, "Full heal",
         "Life energy, Hyper Mode and sub tanks of the whole party filled up, as a bed does.", Kind::Action, nullptr,
         {"Heal now"}, {}, act_heal, false, {"heal"}},
        {"level", Group::Party, "Party level",
         "Raises every party member's level, as winning the EXP would: stats grow by the game's own tables, life "
         "energy and Hyper Mode are refilled. Members who have not joined yet are not changed. The limit is level "
         "99, or 150 in a New Game+ with that level limit; EXP already gathered beyond level 99 counts there, so +1 "
         "can give more than one level.",
         Kind::Action, nullptr, {"+1", "+10", "To the limit"}, {}, act_level, true, {"level1", "level10", "level99"}},
        {"sub_tanks", Group::Party, "Max sub tanks", "10 sub tanks (the game's maximum), all full.", Kind::Action,
         nullptr, {"Fill up"}, {}, act_sub_tanks, true, {"sub_tanks"}},
        {"sub_tanks_full", Group::Party, "Sub tanks always full",
         "The sub tanks you have are refilled all the time, in battles and in the field menu.", Kind::Toggle,
         "cheat_sub_tanks_full"},
        // ---- Items & money
        {"zenny", Group::Items, "Max zenny", "Sets the zenny to 9,999,999 (the game's limit).", Kind::Action, nullptr,
         {"Set"}, {}, act_zenny, true, {"zenny"}},
        {"fm_energy", Group::Items, "Max Force Metal Energy",
         "Sets the Force Metal Energy to 9,999,999 (the game's limit), for the Force Metal Generator.", Kind::Action,
         nullptr, {"Set"}, {}, act_fm_energy, true, {"fm_energy"}},
        {"items", Group::Items, "All items",
         "Every item (Cure One, Cure All, ...) up to 9 each, as the game's own debug menu gives them. Key items are "
         "never added or taken.",
         Kind::Action, nullptr, {"Give"}, {}, act_items, true, {"items"}},
        {"force_metals", Group::Items, "All Force Metals",
         "Every Force Metal up to 9 each. The Data library counts them as obtained.", Kind::Action, nullptr, {"Give"},
         {}, act_force_metals, true, {"force_metals"}},
        {"weapons", Group::Items, "All weapons",
         "One of every weapon you do not have yet; each can only be equipped by its owner.", Kind::Action, nullptr,
         {"Give"}, {}, act_weapons, true, {"weapons"}},
        {"sub_weapons", Group::Items, "All sub weapons", "Every sub weapon up to 9 each.", Kind::Action, nullptr,
         {"Give"}, {}, act_sub_weapons, true, {"sub_weapons"}},
        {"mechaniloids", Group::Items, "All Mechaniloids",
         "Every Mechaniloid for the Deployment Center you do not have yet, as if you had found it; the ones you have "
         "keep their level. None of them stands in the field any more, and the parts some of them need (Mini Battery, "
         "Bone Key, ...) are used up, their boxes open. The Deployment Center itself opens in chapter 4 as ever.",
         Kind::Action, nullptr, {"Give"}, {}, act_mechaniloids, true, {"mechaniloids"}},
        // ---- the original game's debug inputs
        {"debug_controller2", Group::Debug, "Controller 2 debug",
         "The game still holds its developers' test inputs for a second controller, which the released game never "
         "reads. On: controller 2 reaches them. In battles L held makes every hit take 75 % of the target's life "
         "energy and B held makes every hit critical; in the field R starts a battle and A lets Mega Man X walk "
         "through walls; Start opens debug pages. They can break your save: for testing only.",
         Kind::Toggle, "debug_controller2"},
        // ---- no cheats (any more)
        {"walk_speed", Group::NoCheat, "Walking speed", "", Kind::Value, "walk_speed", {"Original", "1.5x", "2x"},
         {"1", "1.5", "2"}},
        {"dispatch", Group::NoCheat, "Dispatches return now", "", Kind::Action, nullptr, {"Return now"}, {},
         act_dispatch, false, {"dispatch"}},
    };
    return defs;
}

// ---------------------------------------------------------------- battle cheats every frame
// While the battle core task (prio 0x24200001) runs battle_core (the units are set up), once a
// frame: the party units 0..2 that are alive (b_life_check) and the enemy units 3..6 that are
// present (+0 bit 0). Everything written here is battle-local (the battle end writes back only
// life energy, the status flags and the Hyper Mode turns), so the save keeps the real values.
//
// Random numbers: the drop roll (b_enemy_bonus) is drawn whatever the chance, so Enemies always
// drop changes no other random outcome. Exceptions: a resistance of 10 (Immune to status effects,
// and instant death for Invincible party) makes the game's own checks report "immune" before they
// roll, and Stealing always works lets the Item Capture sub weapon succeed at its first roll, so
// both draw fewer random numbers than the original in that battle.
constexpr u32 kTaskPool = 0x80481678u;  // gclib.cpp g_taskPool: [0] list head
constexpr u32 kTaskPoolEnd = kTaskPool + 256u * sizeof(task_st);
constexpr u32 kBattleWork = 0x805ABDF8u;
constexpr u32 kUnitSize = 43896u;
constexpr u32 kUnitWe = 42824;         // party: Weapon Energy 0..100
constexpr u32 kUnitHyper = 588;        // Hyper Mode turns left (counted down while it is on)
constexpr u32 kUnitResist = 444;       // 12 resistance words 0..10 (10 immune): virus, bind, freeze,
                                       // berserk, blind, instant death (+464), LE drain, WE drain,
                                       // power, armor, shield, speed down
constexpr u32 kUnitInstantDeath = 464;
constexpr u32 kUnitDrop = 43024;       // enemy: drop chances 1 / 2 (b_enemy_bonus: rand % 101 <= chance)
constexpr u32 kUnitSteal = 43032;      // enemy: steal chances 1 / 2 (-1 once stolen)

task_st* battle_core_task() {
    const auto in_pool = [](const task_st* t) {
        const std::uintptr_t a = reinterpret_cast<std::uintptr_t>(t);
        return a >= kTaskPool && a < kTaskPoolEnd;
    };
    const task_st* const end = reinterpret_cast<const task_st*>(static_cast<std::uintptr_t>(0xFFFFFFFFu));
    task_st* t = G<task_st>(kTaskPool).next;
    for (int n = 0; n < 256 && in_pool(t) && t->next != end; ++n, t = t->next)
        if (t->prio == 0x24200001u) return t;
    return nullptr;
}

struct BattleCount {
    bool on = false;
    int we = 0, hyper = 0, resist = 0;  // party writes in this battle (log)
};
BattleCount g_battle;

// Raises a chance above 0 to 100 (0: nothing to drop or steal, -1: stolen already); true if one changed.
bool certain(u32 at) {
    const s32 v = mem<s32>(at);
    if (v <= 0 || v >= 100) return false;
    mem<s32>(at) = 100;
    return true;
}

void run_battle(const HostConfig& c) {
    const bool party = c.cheatInvincible || c.cheatInfiniteWe || c.cheatUnlimitedHyper || c.cheatStatusImmune;
    const bool enemies = c.cheatAlwaysDrop || c.cheatAlwaysSteal;
    const task_st* core = party || enemies ? battle_core_task() : nullptr;
    const u32 work = static_cast<u32>(G<s32>(kBattleWork));
    if (!core || !work) {
        if (g_battle.on && (g_battle.we || g_battle.hyper || g_battle.resist))
            log_info("cheats: battle over: Weapon Energy refilled %d times, Hyper Mode turns %d times, resistances set "
                     "%d times",
                     g_battle.we, g_battle.hyper, g_battle.resist);
        g_battle = {};
        return;
    }
    if (core->func != battle_core) return;
    g_battle.on = true;
    for (s32 i = 0; i < 3 && party; ++i) {
        if (!b_life_check(i)) continue;  // (a member who is down stays down)
        const u32 u = work + kUnitSize * static_cast<u32>(i);
        if (c.cheatInfiniteWe && mem<s32>(u + kUnitWe) != 100) {
            mem<s32>(u + kUnitWe) = 100;
            ++g_battle.we;
        }
        const int id = mem<s16>(u + 2);
        if (c.cheatUnlimitedHyper && id >= 0 && id <= 6) {
            const s32 max = mem<s16>(kStatus + kStatusSize * static_cast<u32>(id) + 210);  // (the gauge's size)
            if (max > 0 && mem<s32>(u + kUnitHyper) < max) {
                mem<s32>(u + kUnitHyper) = max;
                ++g_battle.hyper;
            }
        }
        for (u32 k = 0; k < 12; ++k) {
            const u32 at = u + kUnitResist + 4 * k;
            if (!(c.cheatStatusImmune || (c.cheatInvincible && at == u + kUnitInstantDeath))) continue;
            if (mem<s32>(at) == 10) continue;
            mem<s32>(at) = 10;
            ++g_battle.resist;
        }
    }
    for (s32 i = 3; i < 7 && enemies; ++i) {
        const u32 u = work + kUnitSize * static_cast<u32>(i);
        if (!(mem<u16>(u) & 1)) continue;
        const s32 d1 = mem<s32>(u + kUnitDrop), d2 = mem<s32>(u + kUnitDrop + 4);
        const s32 s1 = mem<s32>(u + kUnitSteal), s2 = mem<s32>(u + kUnitSteal + 4);
        bool changed = false;
        if (c.cheatAlwaysDrop) changed |= certain(u + kUnitDrop) | certain(u + kUnitDrop + 4);
        if (c.cheatAlwaysSteal) changed |= certain(u + kUnitSteal) | certain(u + kUnitSteal + 4);
        if (changed)
            log_info("cheats: enemy %d (unit %d): drop chances %d/%d -> %d/%d, steal chances %d/%d -> %d/%d (items %05X %05X / "
                     "%05X %05X)",
                     static_cast<int>(mem<s16>(u + 2)), i, d1, d2, static_cast<s32>(mem<s32>(u + kUnitDrop)),
                     static_cast<s32>(mem<s32>(u + kUnitDrop + 4)), s1, s2, static_cast<s32>(mem<s32>(u + kUnitSteal)),
                     static_cast<s32>(mem<s32>(u + kUnitSteal + 4)), static_cast<u32>(mem<u32>(u + 43040)),
                     static_cast<u32>(mem<u32>(u + 43044)), static_cast<u32>(mem<u32>(u + 43048)),
                     static_cast<u32>(mem<u32>(u + 43052)));
    }
}

// ---------------------------------------------------------------- state

int g_usedFrames = 0;          // frames a one-shot use still counts as "a cheat is on"
float g_testScroll = -1.0f;     // --test-cheats: the page scrolls to this part of its height
int g_testScrollFrames = 0;
const Def* g_confirm = nullptr;  // the action asking for confirmation
int g_confirmChoice = 0;
bool g_openConfirm = false;
struct TestAction {
    const Def* def;
    int choice;
    std::string name;
    u32 at = 0;             // NAME@F: not before frame F
    bool reported = false;  // its blocker was logged
};
std::vector<TestAction> g_testActions;

// --test-cheat-action: what the cheats change, in the log (before and after each action).
void log_state(const char* when) {
    std::string levels;
    const int count = mem<u8>(kParty);
    for (int i = 0; i < count && i < 7; ++i) {
        const int id = mem<s8>(kParty + 1 + static_cast<u32>(i));
        if (id < 0 || id > 6) continue;
        const u32 st = kStatus + kStatusSize * static_cast<u32>(id);
        char buf[80];
        std::snprintf(buf, sizeof(buf), "%s%s %d (EXP %d, LE %d/%d)", levels.empty() ? "" : ", ", kCharacters[id],
                      static_cast<s32>(mem<s32>(st)), static_cast<s32>(mem<s32>(st + 8)),
                      static_cast<s32>(mem<s32>(st + 12)), static_cast<s32>(mem<s32>(st + 20)));
        levels += buf;
    }
    // the lists {u16 id, u8 stock, u8 equipped}: kinds held and the sum of stock + equipped
    const auto list = [](u32 base, int slots, int& kinds, int& total) {
        kinds = total = 0;
        for (int k = 0; k < slots; ++k) {
            const u32 e = base + 4u * static_cast<u32>(k);
            const int n = mem<u8>(e + 2) + mem<u8>(e + 3);
            if (!n) continue;
            ++kinds;
            total += n;
        }
    };
    int ik, it, fk, ft, wk, wt, sk, st;
    list(0x804A32A8, 32, ik, it);
    list(0x804A3328, 100, fk, ft);
    list(kWeaponList, kWeaponSlots, wk, wt);
    list(0x804A3698, 50, sk, st);
    std::string away;
    const s32 now = dispatch::play_time();
    for (int d = 0; d < dispatch::kDestinations; ++d) {
        const dispatch::Entry e = dispatch::read(d, now);
        away += " " + std::to_string(d) + ":";
        if (e.state == dispatch::State::Away) away += "under way " + dispatch::clock_text(e.left, true);
        else away += std::to_string(static_cast<int>(e.state));  // (dispatch::State)
    }
    const std::string blocker = quicksave::save_blocker();
    log_info("test: cheats state %s (frame %u, %s): zenny %d, Force Metal Energy %d, sub tanks %d (+%d parts, energy %d); "
             "%s; items %d kinds/%d, Force Metals %d/%d, weapons %d/%d, sub weapons %d/%d, Mechaniloids %d; dispatch%s; cheat lock %s",
             when, host_frame_count(), blocker.empty() ? "free in the field" : blocker.c_str(),
             static_cast<s32>(mem<s32>(kZenny)), static_cast<s32>(mem<s32>(kFmEnergy)), static_cast<int>(mem<u8>(kTankCount)),
             static_cast<int>(mem<u8>(kTankPieces)), static_cast<int>(mem<s16>(kTankEnergy)), levels.c_str(), ik, it, fk, ft, wk, wt, sk, st,
             mechaniloids::owned(), away.c_str(), active() ? "on" : "off");
}

bool on(const Def& d) {
    if (d.kind == Kind::Action || !d.key || d.group == Group::NoCheat) return false;
    const settings::Def* s = settings::find(d.key);
    return s && settings::get(d.key) != s->defaultValue;
}

// The MASTER_WORK: header and status area, everything a save holds.
std::vector<u8> saved_work() {
    const u8* p = gc<u8>(kSavedWork);
    return std::vector<u8>(p, p + kSavedWorkSize);
}

// Runs the action now (between two frames); the notification text, or why it cannot run.
bool run_action(const Def& d, int choice, std::string& text) {
    const std::string blocker = quicksave::save_blocker();
    if (!blocker.empty()) {
        text = "not now (" + blocker + ")";
        return false;
    }
    // Only an action that changed something marks the game (note_used): "no team is under way" or a full
    // heal of a healthy party leaves it as it was. What the actions write lies in the saved work area.
    const std::vector<u8> before = saved_work();
    text = d.run(choice);
    const bool changed = saved_work() != before;
    if (changed && d.group != Group::NoCheat) note_used(d.id);
    log_info("cheats: %s (%s) at frame %u: %s%s", d.name, d.labels[static_cast<size_t>(choice)], host_frame_count(),
             text.c_str(), changed ? "" : " (nothing changed)");
    return true;
}

void draw_confirm_popup() {
    using namespace menu_ui;
    static const char* const kPopup = "Use this cheat?";
    if (g_openConfirm) {
        ImGui::OpenPopup(kPopup);
        g_openConfirm = false;
    }
    if (ImGui::BeginPopupModal(kPopup, nullptr, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings)) {
        if (g_confirm) {
            ImGui::Text("%s: %s", g_confirm->name, g_confirm->labels[static_cast<size_t>(g_confirmChoice)]);
            ImGui::PushTextWrapPos(ImGui::GetFontSize() * 28.0f);
            ImGui::TextDisabled("%s", g_confirm->description);
            ImGui::TextColored(kWarnColor, "This changes your game for good once it is saved. Achievements stop "
                                           "counting in this game, and a challenge run earns no badges any more. "
                                           "Saving to another slot first keeps the old one.");
            ImGui::PopTextWrapPos();
        }
        if (ImGui::Button("Use it") && g_confirm) {
            std::string text;
            run_action(*g_confirm, g_confirmChoice, text);
            overlay::notify("Cheats: %s", text.c_str());
            g_confirm = nullptr;
            ImGui::CloseCurrentPopup();
        }
        ImGui::SameLine();
        if (ImGui::Button("Cancel") || overlay::cancel_pressed() || !g_confirm) {
            g_confirm = nullptr;
            ImGui::CloseCurrentPopup();
        }
        ImGui::SetItemTooltip("Esc or the controller's B button cancel as well.");
        ImGui::EndPopup();
    }
}

}  // namespace

// ---------------------------------------------------------------- interface

void init() {
    std::string on_list;
    for (const Def& d : table())
        if (on(d)) on_list += std::string(on_list.empty() ? "" : ", ") + d.key + "=" + settings::get(d.key);
    const HostConfig& c = host_config();
    const auto count = std::count_if(table().begin(), table().end(), [](const Def& d) { return d.group != Group::NoCheat; });
    log_info("cheats: %d built-in cheats, %s%s", static_cast<int>(count), on_list.empty() ? "none on" : "on: ",
             on_list.c_str());
    if (c.debugController2) log_info("cheats: controller 2 debug inputs on (g_pad[1] is read)");
    std::error_code ec;
    if (std::filesystem::is_directory(host_exe_dir() / "cheats", ec))
        log_info("cheats: the folder cheats/ (code files of older versions) is not used any more");
    // --test-cheat-action F:NAME[,NAME...]
    const std::string& list = c.testCheatActions;
    for (size_t at = 0; at < list.size();) {
        const size_t comma = list.find(',', at);
        std::string name = list.substr(at, comma == std::string::npos ? std::string::npos : comma - at);
        at = comma == std::string::npos ? list.size() : comma + 1;
        u32 from = 0;
        if (const size_t sign = name.find('@'); sign != std::string::npos) {
            from = static_cast<u32>(std::atoi(name.c_str() + sign + 1));
            name.resize(sign);
        }
        bool found = name == "state";  // (only the state in the log)
        if (found) g_testActions.push_back({nullptr, 0, name, from});
        for (const Def& d : table())
            for (size_t k = 0; k < d.testNames.size(); ++k)
                if (name == d.testNames[k]) {
                    g_testActions.push_back({&d, static_cast<int>(k), name, from});
                    found = true;
                }
        if (!found) log_warn("--test-cheat-action: unknown cheat \"%s\"", name.c_str());
    }
}

void run() {
    if (g_usedFrames > 0) --g_usedFrames;
    const HostConfig& c = host_config();
    if (c.cheatSubTanksFull) {
        const u8 count = mem<u8>(kTankCount);
        if (count >= 1 && count <= 10 && mem<s16>(kTankEnergy) != 100 * count) mem<s16>(kTankEnergy) = static_cast<s16>(100 * count);
    }
    run_battle(c);
}

bool active() {
    const HostConfig& c = host_config();
    return g_usedFrames > 0 || c.cheatSubTanksFull || c.debugController2 ||
           c.cheatInvincible || c.cheatInfiniteWe || c.cheatUnlimitedHyper || c.cheatStatusImmune ||
           c.cheatAlwaysEscape || c.cheatNoFmOverload || c.cheatAlwaysDrop || c.cheatAlwaysSteal ||
           c.cheatPartyDamage != 100 || c.cheatRewards != 100;
}

void note_used(const char* what) {
    // a few frames, so achievements::frame() and the boss rush see it after the menu closes; the
    // achievements keep the game marked from then on (g_cheatGame)
    g_usedFrames = 4;
    (void)what;
}

void reset() {
    bool any = false;
    for (const Def& d : table())
        if (on(d)) {
            settings::reset(d.key);
            any = true;
        }
    if (any) log_info("cheats: every cheat switched off");
}

bool test_option(const std::string& item, const char*& key, std::string& value) {
    const size_t eq = item.find('=');
    const std::string name = item.substr(0, eq);
    for (const Def& d : table()) {
        if (d.kind == Kind::Action || name != d.id) continue;
        key = d.key;
        value = eq == std::string::npos ? (d.kind == Kind::Toggle ? "1" : d.values.back()) : item.substr(eq + 1);
        return true;
    }
    return false;
}

void test_frame() {
    const HostConfig& c = host_config();
    if (g_testActions.empty() || c.testCheatActionFrame < 0 || host_frame_count() < static_cast<u32>(c.testCheatActionFrame))
        return;
    TestAction& a = g_testActions.front();
    if (host_frame_count() < a.at) return;
    if (!a.def) {
        log_state("now");
        g_testActions.erase(g_testActions.begin());
        return;
    }
    const std::string blocker = quicksave::save_blocker();
    if (!blocker.empty()) {
        if (!a.reported) log_info("test: cheat %s waits: %s (frame %u)", a.name.c_str(), blocker.c_str(), host_frame_count());
        a.reported = true;
        return;
    }
    log_state(("before " + a.name).c_str());
    std::string text;
    run_action(*a.def, a.choice, text);
    log_info("test: cheat %s: %s", a.name.c_str(), text.c_str());
    log_state(("after " + a.name).c_str());
    g_testActions.erase(g_testActions.begin());
}

void test_scroll(float part) {
    g_testScroll = part;
    g_testScrollFrames = 4;
}

void test_confirm(const char* id) {
    g_confirm = nullptr;
    if (!id) return;
    for (const Def& d : table())
        if (std::strcmp(d.id, id) == 0 && d.kind == Kind::Action) {
            g_confirm = &d;
            g_confirmChoice = static_cast<int>(d.labels.size()) - 1;
            g_openConfirm = true;
        }
}

void draw_tab() {
    using namespace menu_ui;
    ImGui::PushTextWrapPos(0.0f);
    ImGui::TextColored(kWarnColor,
                       "Cheats change your game. The buttons change it for good once you save: keep a copy of the save "
                       "folder, or save to another slot first.");
    ImGui::TextColored(kWarnColor,
                       "While any cheat is on, and in a game where one was used until you load a save made without a "
                       "cheat or start a new game with every cheat off, achievements do not unlock and their "
                       "statistics do not count; a boss rush keeps no best times. A challenge run in which a cheat "
                       "was on or used earns no badges. A save made after a cheat keeps what the cheat changed and "
                       "the mark: loading it (or a boss rush or New Game+ from it) counts as a game with a cheat.");
    ImGui::PopTextWrapPos();
    const HostConfig& cfg = host_config();
    if (cfg.automated && !cfg.testSettings) ImGui::TextDisabled("(Automated run: the remembered cheats are not used.)");
    const std::string blocker = quicksave::save_blocker();

    int onCount = 0;
    for (const Def& d : table()) onCount += on(d);
    ImGui::Spacing();
    ImGui::BeginDisabled(onCount == 0);
    if (ImGui::Button("All off")) reset();
    ImGui::EndDisabled();
    ImGui::SetItemTooltip("Switches every cheat off (the buttons' changes stay).");
    ImGui::SameLine();
    ImGui::AlignTextToFramePadding();
    if (onCount) ImGui::TextColored(kWarnColor, "%d cheat%s on", onCount, onCount == 1 ? "" : "s");
    else ImGui::TextDisabled("No cheat on");
    ImGui::PushTextWrapPos(0.0f);
    // (save_blocker's general reason, e.g. on the title screen, only repeats the rule: no "now")
    if (blocker == "only possible while you walk in the field")
        ImGui::TextDisabled("The buttons work while Mega Man X walks freely in the field.");
    else if (!blocker.empty())
        ImGui::TextDisabled("The buttons work while Mega Man X walks freely in the field (now: %s).", blocker.c_str());
    else
        ImGui::TextDisabled("The buttons work now (Mega Man X walks freely in the field).");
    ImGui::PopTextWrapPos();

    for (int g = 0; g < kGroupCount; ++g) {
        bool header = false;
        for (const Def& d : table()) {
            if (static_cast<int>(d.group) != g) continue;
            if (!header) {
                ImGui::SeparatorText(kGroupNames[g]);
                header = true;
            }
            ImGui::PushID(d.id);
            if (begin_options("cheat")) {
                row(d.name, d.description);
                switch (d.kind) {
                case Kind::Toggle: {
                    bool value = on(d);
                    if (ImGui::Checkbox("##on", &value)) {
                        settings::set(d.key, value ? "1" : "0");
                        log_info("cheats: %s switched %s", d.name, value ? "on" : "off");
                    }
                    tip(d.description);
                    break;
                }
                case Kind::Value: {
                    const std::string now = settings::get(d.key);
                    int index = 0;
                    for (size_t k = 0; k < d.values.size(); ++k)
                        if (now == d.values[k]) index = static_cast<int>(k);
                    if (combo("##value", index, d.labels.data(), static_cast<int>(d.labels.size()), d.description)) {
                        settings::set(d.key, d.values[static_cast<size_t>(index)]);
                        log_info("cheats: %s set to %s", d.name, d.labels[static_cast<size_t>(index)]);
                    }
                    break;
                }
                case Kind::Action:
                    ImGui::BeginDisabled(!blocker.empty());
                    for (size_t k = 0; k < d.labels.size(); ++k) {
                        if (k) ImGui::SameLine();
                        if (ImGui::Button(d.labels[k])) {
                            if (d.confirm) {
                                g_confirm = &d;
                                g_confirmChoice = static_cast<int>(k);
                                g_openConfirm = true;
                            } else {
                                std::string text;
                                run_action(d, static_cast<int>(k), text);
                                overlay::notify("Cheats: %s", text.c_str());
                            }
                        }
                        if (blocker.empty()) tip(d.description);
                    }
                    ImGui::EndDisabled();
                    if (!blocker.empty()) ImGui::SetItemTooltip("Only while Mega Man X walks in the field (now: %s).", blocker.c_str());
                    break;
                }
                ImGui::EndTable();
            }
            ImGui::PopID();
        }
    }
    ImGui::Spacing();
    ImGui::PushTextWrapPos(0.0f);
    ImGui::TextDisabled("Also in the settings, and no cheats: the walking speed, battle speed, text speed and "
                        "fast-forward, the random battles and the difficulty (Gameplay); the Mettaur dispatches back at "
                        "once (Game).");
    ImGui::PopTextWrapPos();
    draw_confirm_popup();
    if (g_testScrollFrames > 0) {
        ImGui::SetScrollY(ImGui::GetScrollMaxY() * g_testScroll);
        --g_testScrollFrames;
    }
}

}  // namespace cheats
