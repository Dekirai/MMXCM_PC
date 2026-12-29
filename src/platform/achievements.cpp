// Achievements and play statistics (achievements.h). Every frame the host loop hands over, this
// file reads the game state; it never writes game memory and calls no game function with a side
// effect, so the game runs exactly as without it.
//
// What is read, and where it comes from:
// - the task list (gclib.cpp g_taskPool): gamemain (prio 0x24000000, in game), the battle core
//   (prio 0x24200001, a battle on screen), the Action Trigger tasks pl00_act_trg..pl09_act_trg
//   (pl06 is Axl's DNA change, pl07..pl09 are X's armour variants) and b_final_strike;
// - the battle core task's function: battle_event_die (the party fell), battle_event_boss_out,
//   battle_event_result_fin, battle_event_fin, battle_event_s08_01 and battle_event_s10_09 (the
//   battle ends), battle_pause (the game's own pause), battle_core_init after battle_event_die (the
//   game's retry); its byte +25 is the turn phase of b_player_turn (0x41: b_hyper_mode);
// - the battle work (G<s32>(0x805ABDF8), units of 43896 bytes: 0..2 the party, 3..6 the enemies;
//   +0 flags (bit 0 present), +6 state (11: escaped), +336 life energy; +614544 the battle of the
//   table in use, +614712 the acting unit), as b_life_check and b_choice_event_check read them;
// - the master work area: g_gameMode / g_gameMode2, g_scenario, g_word21BC (games cleared), the
//   party list (0x804A3294), the levels (0x804A2CA8 + 212 * id), zenny (0x804A2C94), the event
//   flags of the game's chests and hidden items (game/pickups.h, as the Checklist counts them), the
//   player's position in the field;
// - the Force Metals: the save's Data library flags (0x804A2BEC: 500 + id obtained, 999 + id made
//   at the Force Metal Generator, set by item_add and subwin_fmg_menu), the Force Metal list
//   (0x804A3328), the generator's spent Force Metal Energy (0x804A2AA8) and each party member's Force
//   Metal slots (status +190 the slots open, +192 four slots, -1 empty).
// The boss names come from the game's own enemy dictionary at run time (discord_presence.h).
#include "platform/achievements.h"

#include "common/log.h"
#include "game/battle/battle.h"
#include "game/field.h"
#include "game/game.h"
#include "game/memory.h"
#include "game/pickups.h"
#include "game/subsystems.h"
#include "platform/bossrush.h"
#include "platform/challenge.h"
#include "platform/cheats.h"
#include "platform/difficulty.h"
#include "platform/discord_presence.h"
#include "platform/host.h"
#include "platform/level_limit.h"
#include "platform/menu_ui.h"
#include "platform/mini_json.h"
#include "platform/ngplus_enemies.h"
#include "platform/overlay.h"
#include "platform/settings.h"
#include "platform/story_bosses.h"

#include <SDL3/SDL.h>
#include <imgui.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <fstream>
#include <map>
#include <string>
#include <vector>

namespace achievements {
namespace {

namespace fs = std::filesystem;
using mini_json::Value;

// ---------------------------------------------------------------- game memory

constexpr u32 kTaskPool = 0x80481678u;  // gclib.cpp g_taskPool: [0] list head, [1] list tail
constexpr u32 kTaskPoolEnd = kTaskPool + 256u * sizeof(task_st);
constexpr u32 kGamemainPrio = 0x24000000u;
constexpr u32 kBattleCorePrio = 0x24200001u;
constexpr u32 kBattleWork = 0x805ABDF8u;  // pointer to the battle work (host buffer, native)
constexpr u32 kUnitSize = 43896u;
constexpr u32 kOffBattleId = 614544u;  // the battle of the table in use (0x10000000 | event battle)
constexpr u32 kOffActing = 614712u;    // the acting unit
constexpr u32 kPartyList = 0x804A3294u;
constexpr u32 kStatus = 0x804A2CA8u;  // + 212 * id: level, ...
constexpr u32 kZenny = 0x804A2C94u;
constexpr u32 kDvFlags = 0x804A2BECu;   // the Data library's bits (native 32-bit words): dv_check_flag
constexpr u32 kFmList = 0x804A3328u;    // 100 x {u16 id, u8 in stock, u8 equipped}
constexpr u32 kFmeSpent = 0x804A2AA8u;  // Force Metal Energy spent at the generator (native s32)
constexpr int kFmCount = 92;            // Force Metal ids 1..92 (the table at 0x80324510, 84 bytes each)
constexpr int kFlagFmObtained = 500;    // + id: item_add of a Force Metal
constexpr int kFlagFmMade = 999;        // + id: made at the Force Metal Generator (subwin_fmg_menu)
constexpr u32 kStatusFmSlots = 190;     // s16: the Force Metal slots open (the Force Metal menu's limit)
constexpr u32 kStatusFm = 192;          // s16[4]: the Force Metals equipped, -1 none
constexpr u8 kPhaseHyper = 0x41;      // b_player_turn: b_hyper_mode
constexpr u16 kStateEscaped = 11;     // a fighter that ran away (b_choice_event_check condition 4/6)
constexpr u32 kSampleFrames = 30;     // levels, zenny, flags: every half second
constexpr u32 kSaveFrames = 60 * 60;  // the file: at most once a minute while something changed
constexpr double kUnitsPerMeter = 1000.0;  // field units per metre (Mega Man X stands about 1600 units tall)
constexpr double kFrameRate = 59.94;  // game frames per second: every time shown or compared is counted in them

const TaskFunc kActTrg[10] = {pl00_act_trg, pl01_act_trg, pl02_act_trg, pl03_act_trg, pl04_act_trg,
                              pl05_act_trg, pl06_act_trg, pl07_act_trg, pl08_act_trg, pl09_act_trg};

const char* const kCharacters[7] = {"X", "Zero", "Spider", "Massimo", "Marino", "Cinnamon", "Axl"};

struct Scan {
    task_st* gamemain = nullptr;
    task_st* core = nullptr;
    int actTrg = -1;  // the pl0N_act_trg task running (N), -1 none
    bool finalStrike = false;
};

Scan scan_tasks() {
    Scan r;
    const auto in_pool = [](const task_st* t) {
        const std::uintptr_t a = reinterpret_cast<std::uintptr_t>(t);
        return a >= kTaskPool && a < kTaskPoolEnd;
    };
    const task_st* const end = reinterpret_cast<const task_st*>(static_cast<std::uintptr_t>(0xFFFFFFFFu));
    task_st* t = G<task_st>(kTaskPool).next;
    for (int n = 0; n < 256 && in_pool(t) && t->next != end; ++n, t = t->next) {
        if (t->prio == kGamemainPrio) r.gamemain = t;
        else if (t->prio == kBattleCorePrio) r.core = t;
        if (t->func == b_final_strike) r.finalStrike = true;
        for (int i = 0; i < 10; ++i)
            if (t->func == kActTrg[i]) r.actTrg = i;
    }
    return r;
}

u32 battle_work() { return static_cast<u32>(G<s32>(kBattleWork)); }
u32 unit(u32 work, int i) { return work + kUnitSize * static_cast<u32>(i); }
bool unit_present(u32 work, int i) { return (mem<u16>(unit(work, i)) & 1) != 0; }
s32 unit_le(u32 work, int i) { return mem<s32>(unit(work, i) + 336); }
bool unit_alive(u32 work, int i) { return unit_present(work, i) && unit_le(work, i) > 0; }

bool end_func(TaskFunc f) {
    return f == battle_event_die || f == battle_event_boss_out || f == battle_event_result_fin ||
           f == battle_event_fin || f == battle_event_s08_01 || f == battle_event_s10_09;
}

// The event flags of the game's chests and hidden items (game/pickups.h, the list the Extras page
// Checklist shows; no two of them share a flag).
struct BoxFlags {
    bool read = false;
    std::vector<s16> hidden, normal;
};
BoxFlags g_boxes;

void read_box_flags() {
    g_boxes.read = true;
    for (const Pickup& p : pickups())
        if (p.flag > 0 && p.flag < 2048) (p.hidden ? g_boxes.hidden : g_boxes.normal).push_back(p.flag);
    log_info("achievements: %zu hidden items (GBA radar) and %zu item boxes in the game", g_boxes.hidden.size(),
             g_boxes.normal.size());
}

int count_flags(const std::vector<s16>& flags) {
    int n = 0;
    for (const s16 f : flags) n += check_flag(f) == 1;
    return n;
}

// ---------------------------------------------------------------- bosses

struct Boss {
    const char* key;
    int battles[4];  // event battles of this boss (0: end of the list)
    int chapter;     // the story chapter (0: not a story boss)
    int nameBattle;  // the battle whose boss name the game shows
};
const Boss kBosses[] = {
    // (neutral keys: the names shown come from the game's own enemy dictionary)
    {"ch1", {2}, 1, 2},      {"ch2a", {3}, 2, 3},         {"ch2b", {10}, 2, 10},           {"ch3", {16}, 3, 16},
    {"ch4", {20, 21}, 4, 21}, {"ch5", {68}, 5, 68},       {"ch6a", {73, 74}, 6, 73},      {"ch6b", {78}, 6, 78},
    {"ch7", {81, 82, 83, 85}, 7, 81}, {"ch8", {87}, 8, 87}, {"ch9a", {88, 89, 95}, 9, 95}, {"ch9b", {96}, 9, 96},
    {"ch10a", {97}, 10, 97}, {"ch10b", {105}, 10, 105},
    {"rematch", {98, 99, 100, 101}, 0, 98},  // (102 too: see boss_of)
    {"secret", {103}, 0, 103},
};
constexpr int kBossCount = static_cast<int>(sizeof(kBosses) / sizeof(kBosses[0]));
constexpr int kRematch = kBossCount - 2, kSecret = kBossCount - 1;
constexpr int kLastBoss = 13;  // (the last enemy of the story)

int boss_of(int battle) {
    if (battle == 102) return kRematch;
    for (int i = 0; i < kBossCount; ++i)
        for (int b : kBosses[i].battles)
            if (b && b == battle) return i;
    return -1;
}

std::string boss_name(int boss) {
    std::string n = discord_presence::event_boss(kBosses[boss].nameBattle);
    return n;
}

// ---------------------------------------------------------------- statistics

struct BossRecord {
    double defeats = 0;
    double bestFrames = 0;  // 0: none
    std::string first;      // date of the first defeat seen
};

struct Stats {
    double playFrames = 0;
    double chapterFrames[11] = {};
    double battlesFought = 0, battlesWon = 0, battlesFled = 0, battlesLost = 0;
    double enemies = 0, bosses = 0, gameOvers = 0;
    double actionTriggers = 0, hyperModes = 0, finalStrikes = 0, dnaChanges = 0;
    double atByCharacter[7] = {};
    double bestLevel[7] = {};
    double zennyEarned = 0, zennySpent = 0;
    double treasuresBest = 0, boxesBest = 0, partyBest = 0;
    double distance = 0;  // field units
    double chapterBest = 0, clears = 0;
    double rushRuns = 0, rushFinished = 0;
    double fmObtainedBest = 0, fmMadeBest = 0, fmeSpentBest = 0;  // (the best save seen)
    bool fmFullParty = false;
    double playthroughBest = 0;   // the highest playthrough finished (2: a New Game+; 0: none but first ones)
    bool strongerFinal = false;   // the last enemy of the story defeated in a New Game+ with stronger enemies on
    BossRecord boss[kBossCount];
};
Stats g_stats;

// ---------------------------------------------------------------- achievements

enum class Metric {
    kChapter,      // value: chapter
    kBoss,         // value: boss index
    kBattlesWon, kEnemies, kFled, kGameOver, kActionTriggers, kHyper, kFinalStrike, kDna,
    kFlawlessBoss, kFastBoss, kLevel, kParty, kZennyEarned, kZennySpent, kTreasures, kTreasuresAll,
    kPlayHours, kRushFirst, kRushFinish, kRushFull, kRushIron,
    kFmObtained, kFmMade, kFmFullParty,
    kPlaythrough, kStrongerFinal, kSoloBadges,
};

struct Def {
    const char* id;
    const char* title;
    const char* desc;  // %s: a boss name from the game's dictionary
    Metric metric;
    int value;       // chapter, boss index, or the target count
    bool hidden;
    bool progress;   // a progress bar while locked
    const char* locked = nullptr;  // the description while locked, if not `desc` (no boss names)
};

// Titles and descriptions are this port's own wording. A boss's name shows only once its
// achievement is unlocked: the game's names would tell the story ahead of the player.
const Def kDefs[] = {
    {"story_1", "Boots on the Ground", "Clear chapter 1.", Metric::kChapter, 1, false, false},
    {"story_2", "Top Floor", "Clear chapter 2.", Metric::kChapter, 2, false, false},
    {"story_3", "Camp Crasher", "Clear chapter 3.", Metric::kChapter, 3, false, false},
    {"story_4", "Lab Work", "Clear chapter 4.", Metric::kChapter, 4, false, false},
    {"story_5", "Better Together", "Clear chapter 5.", Metric::kChapter, 5, false, false},
    {"story_6", "Through Thick and Thin", "Clear chapter 6.", Metric::kChapter, 6, false, false},
    {"story_7", "Static on the Line", "Clear chapter 7.", Metric::kChapter, 7, false, false},
    {"story_8", "Disarmed", "Clear chapter 8.", Metric::kChapter, 8, false, false},
    {"story_9", "Heavyweights", "Clear chapter 9.", Metric::kChapter, 9, false, false},
    {"story_10", "The Last Word", "Clear the final chapter and see the ending.", Metric::kChapter, 10, false, false},
    {"boss_ch1", "Heavy Lifting", "Defeat %s in chapter 1.", Metric::kBoss, 0, false, false,
     "Defeat the boss of chapter 1."},
    {"boss_ch2a", "Read the Cards", "Defeat %s in chapter 2.", Metric::kBoss, 1, false, false,
     "Defeat the first boss of chapter 2."},
    {"boss_ch2b", "Leash Law", "Defeat %s in chapter 2.", Metric::kBoss, 2, false, false,
     "Defeat the second boss of chapter 2."},
    {"boss_ch3", "Dehorned", "Defeat %s in chapter 3.", Metric::kBoss, 3, false, false,
     "Defeat the boss of chapter 3."},
    {"boss_ch4", "Deep End", "Defeat %s in chapter 4.", Metric::kBoss, 4, false, false,
     "Defeat the boss of chapter 4."},
    {"boss_ch5", "Speed Bump", "Defeat %s in chapter 5.", Metric::kBoss, 5, false, false,
     "Defeat the boss of chapter 5."},
    {"boss_ch6a", "Into the Light", "Defeat %s in chapter 6.", Metric::kBoss, 6, false, false,
     "Defeat the first boss of chapter 6."},
    {"boss_ch6b", "Extinguished", "Defeat %s in chapter 6.", Metric::kBoss, 7, false, false,
     "Defeat the second boss of chapter 6."},
    {"boss_ch7", "Signal Lost", "Defeat %s in chapter 7.", Metric::kBoss, 8, false, false,
     "Defeat the boss of chapter 7."},
    {"boss_ch8", "Clipped Wings", "Defeat %s in chapter 8.", Metric::kBoss, 9, false, false,
     "Defeat the boss of chapter 8."},
    {"boss_ch9a", "Face to Face", "Defeat %s in chapter 9.", Metric::kBoss, 10, false, false,
     "Defeat the first boss of chapter 9."},
    {"boss_ch9b", "Chain of Command", "Defeat %s in chapter 9.", Metric::kBoss, 11, false, false,
     "Defeat the second boss of chapter 9."},
    {"boss_ch10a", "Behind the Mask", "Defeat %s in the final chapter.", Metric::kBoss, 12, false, false,
     "Defeat the first boss of the final chapter."},
    {"boss_ch10b", "Curtain Call", "Defeat %s, the last enemy of the story.", Metric::kBoss, 13, false, false,
     "Defeat the last enemy of the story."},
    {"first_win", "First of Many", "Win a battle.", Metric::kBattlesWon, 1, false, false},
    {"wins_100", "Battle-Hardened", "Win 100 battles.", Metric::kBattlesWon, 100, false, true},
    {"enemies_1000", "Scrap Collector", "Defeat 1,000 enemies.", Metric::kEnemies, 1000, false, true},
    {"fled", "Strategic Withdrawal", "Escape from a battle.", Metric::kFled, 1, false, false},
    {"action_trigger", "Pull the Trigger", "Use an Action Trigger.", Metric::kActionTriggers, 1, false, false},
    {"action_trigger_100", "Trigger Discipline", "Use 100 Action Triggers.", Metric::kActionTriggers, 100, false,
     true},
    {"hyper", "Overdrive", "Activate a Hyper Mode.", Metric::kHyper, 1, false, false},
    {"final_strike", "All Hands on Deck", "Land a Final Strike.", Metric::kFinalStrike, 1, false, false},
    {"dna", "Borrowed Shape", "Use Axl's Action Trigger to take on an enemy's form (DNA change).", Metric::kDna, 1,
     false, false},
    {"flawless", "Not a Scratch", "Defeat a story boss without anyone in the party losing life energy.",
     Metric::kFlawlessBoss, 1, false, false},
    {"fast_boss", "Quick Draw", "Defeat a story boss in less than 90 seconds of battle time.", Metric::kFastBoss, 1,
     false, false},
    {"level_20", "Rising Star", "Raise a character to level 20.", Metric::kLevel, 20, false, true},
    {"level_50", "Elite Hunter", "Raise a character to level 50.", Metric::kLevel, 50, false, true},
    {"party_6", "Full Roster", "Have six characters in the party at the same time.", Metric::kParty, 6, false, true},
    {"earn_100k", "Bounty Hunter", "Earn 100,000 zenny in total.", Metric::kZennyEarned, 100000, false, true},
    {"spend_100k", "Retail Therapy", "Spend 100,000 zenny in total.", Metric::kZennySpent, 100000, false, true},
    {"treasure_1", "Blip on the Radar", "Find a hidden treasure with the Game Boy Advance radar.",
     Metric::kTreasures, 1, false, false},
    {"treasure_all", "Nothing Left Behind", "Find every hidden treasure of the GBA radar in one game.",
     Metric::kTreasuresAll, 0, false, true},
    {"fm_obtain_1", "Metal Detector", "Obtain a Force Metal.", Metric::kFmObtained, 1, false, false},
    {"fm_obtain_25", "Alloy Archive", "Obtain 25 different Force Metals.", Metric::kFmObtained, 25, false, true},
    {"fm_obtain_50", "Heavy Metal", "Obtain 50 different Force Metals.", Metric::kFmObtained, 50, false, true},
    {"fm_make_1", "Fresh off the Line", "Make a Force Metal at the Force Metal Generator.", Metric::kFmMade, 1, false,
     false},
    {"fm_make_10", "Workshop Regular", "Make 10 different Force Metals at the Force Metal Generator.",
     Metric::kFmMade, 10, false, true},
    {"fm_make_30", "Master Metallurgist", "Make 30 different Force Metals at the Force Metal Generator.",
     Metric::kFmMade, 30, false, true},
    {"fm_full_party", "Fully Loaded",
     "Fill every open Force Metal slot of every member of a party of three or more.", Metric::kFmFullParty, 1,
     false, false},
    {"play_1h", "Settling In", "Play for one hour (counted on this PC).", Metric::kPlayHours, 1, false, true},
    {"rush_first", "Warm-Up", "Defeat the first boss of a boss rush.", Metric::kRushFirst, 1, false, false},
    {"rush_finish", "Gauntlet", "Finish a boss rush.", Metric::kRushFinish, 1, false, false},
    {"rush_full", "Marathon", "Finish a boss rush against every story boss.", Metric::kRushFull, 1, false, false},
    {"ngplus_2", "Second Helping", "Finish a second playthrough (New Game+).", Metric::kPlaythrough, 2, false, false},
    {"ngplus_5", "Creature of Habit", "Finish a fifth playthrough (New Game+).", Metric::kPlaythrough, 5, false, true},
    {"ngplus_strong", "Raising the Stakes",
     "Defeat the last enemy of the story in a New Game+ with stronger enemies on.", Metric::kStrongerFinal, 1, false,
     false},
    {"level_150", "No Ceiling", "Raise a character to level 150 (New Game+).", Metric::kLevel, 150, false, true},
    {"solo_seven", "Seven Soloists", "Earn the Solo battles badge of all seven characters.", Metric::kSoloBadges,
     challenge::kFighters, false, true},
    {"rush_iron", "Iron Will", "Finish a boss rush against every story boss without healing between battles.",
     Metric::kRushIron, 1, true, false},
    {"level_99", "Off the Charts", "Raise a character to level 99.", Metric::kLevel, 99, true, true},
    {"game_over", "Back on Your Feet", "See the game over screen.", Metric::kGameOver, 1, true, false},
    {"rematch", "Old Rivals", "Defeat a boss that came back for a rematch.", Metric::kBoss, kRematch, true, false},
    {"secret_boss", "Down Deep", "Defeat %s, the game's secret challenge.", Metric::kBoss, kSecret, true, false},
};
constexpr int kDefCount = static_cast<int>(sizeof(kDefs) / sizeof(kDefs[0]));

std::string g_unlocked[kDefCount];  // unlock date ("2026-11-27 14:03"), empty: locked
bool g_flawlessSeen = false, g_fastSeen = false;  // (kept as stats: the feat happened once)
bool g_rushFirst = false, g_rushFinish = false, g_rushFull = false, g_rushIron = false;

// ---------------------------------------------------------------- state of this run

bool g_canWrite = false;  // interactive runs, --test-achievements
bool g_test = false;      // --test-achievements: debug battles count, the log says more
bool g_rushActive = false;
bool g_dirty = false;
u32 g_frames = 0, g_lastSave = 0;
bool g_loaded = false;
std::string g_loadError;

// popups
struct Popup {
    int def;
    u64 start;  // SDL_GetTicks of the first frame shown (0: not shown yet)
    bool shot = false;  // --test-achievements: its window picture was written
};
std::vector<Popup> g_popups;
constexpr u64 kPopupMs = 4500;

// per frame
struct Battle {
    bool active = false;
    bool counted = false;  // counted in the statistics (story or test)
    bool decided = false;
    bool won = false;
    int retries = 0;
    u32 frames = 0;
    bool damaged = false;
    s32 le[3] = {};
    bool enemyAlive[7] = {};
    TaskFunc lastFunc = nullptr;
    u8 lastPhase = 0;
    int battleId = -1;  // event battle (current table), -1 none
    bool cheated = false;  // cheat_blocks held during the battle: it counts for nothing
    bool easier = false;   // the fights were easier than the original ones: no flawless / fast feat
    bool enemiesSeen = false;  // the enemies are set up ...
    bool stronger = false;     // ... with a New Game+'s stronger enemies on (a later change counts from the next battle)
};
Battle g_battle;
bool g_hadGamemain = false;
bool g_actTrgPresent = false, g_fsPresent = false;
s32 g_lastMode = -1;
s32 g_zenny = 0;
bool g_zennyValid = false;
f32 g_lastX = 0, g_lastZ = 0;
s32 g_lastArea = -1;
// A cheat was on or used in the game played: what it did (levels, zenny, items...) stays in the
// game's memory after it is switched off, so the game stays marked until it is left for the title
// (a save loaded, a new game, a quick load) with every cheat off. A save made meanwhile is recorded
// (save/cheat_saves.txt), and loading it marks its game again.
bool g_cheatGame = false;

// The statistics that unlock achievements do not count and nothing unlocks: a cheat is on, or was
// on in the game played.
bool cheat_blocks() { return g_cheatGame || cheats::active(); }

// ---------------------------------------------------------------- saves of a game with a cheat

// save/cheat_saves.txt: "<place> <FNV-1a 64 of the saved master work area>" per line, one per place
// a game with a cheat saved to: "quick", "auto", "slot<N>" (the Extras page's save slots) and
// "card<N>" (memory card slot N), the places of
// save/randomizer/saves.txt. A save replaces its place's line; a save of a game without a cheat
// removes it, unless its bytes are those of a recorded save (a copy keeps the mark). So the file
// holds at most a line per place, and nothing is written before a game with a cheat saves.
constexpr u32 kMasterSize = 0x1898;  // the master work area set_load_data copies
constexpr s32 kCardSlots = 0x4000;   // the first slot's offset in "RockmanX CM"
constexpr s32 kCardSlotSize = 0x2000;
constexpr const char* kCardFile = "RockmanX CM";

std::map<std::string, u64> g_cheatSaves;  // per place
bool g_cheatSavesRead = false;
// The save just loaded is recorded: g_cheatGame holds over the frames without gamemain until its game
// starts (a quick load passes the title).
bool g_loadMark = false;

fs::path cheat_saves_path() { return host_save_dir() / "cheat_saves.txt"; }

u64 fnv64(const u8* p, size_t n) {
    u64 h = 0xCBF29CE484222325ull;
    for (size_t i = 0; i < n; ++i) h = (h ^ p[i]) * 0x100000001B3ull;
    return h;
}

bool cheat_place(const std::string& p) {
    if (p == "quick" || p == "auto") return true;
    const auto numbered = [&](const char* prefix) {  // "card1", "slot10" (the Extras page's save slots)
        return p.size() > 4 && p.size() <= 6 && p.rfind(prefix, 0) == 0 &&
               std::all_of(p.begin() + 4, p.end(), [](char c) { return c >= '0' && c <= '9'; });
    };
    return numbered("card") || numbered("slot");
}

void read_cheat_saves() {
    if (g_cheatSavesRead) return;
    g_cheatSavesRead = true;
    std::ifstream f(cheat_saves_path());
    std::string line;
    while (std::getline(f, line)) {
        char place[16] = {};
        unsigned long long hash = 0;
        if (std::sscanf(line.c_str(), "%15s %llx", place, &hash) == 2 && cheat_place(place)) g_cheatSaves[place] = hash;
    }
    if (!g_cheatSaves.empty()) log_info("achievements: cheat marks of %zu save places read", g_cheatSaves.size());
}

bool cheat_save_known(u64 hash) {
    for (const auto& [place, h] : g_cheatSaves)
        if (h == hash) return true;
    return false;
}

// cheat_saves.txt from g_cheatSaves, only where the achievements file is written (not in automated
// runs, unless --test-achievements).
void write_cheat_saves() {
    if (!g_canWrite) return;
    std::string text;
    char b[48];
    for (const auto& [p, h] : g_cheatSaves) {
        std::snprintf(b, sizeof(b), "%s %016llX\n", p.c_str(), static_cast<unsigned long long>(h));
        text += b;
    }
    std::string error;
    if (!mini_json::write_file(cheat_saves_path(), text, error)) log_warn("achievements: %s", error.c_str());
}

// A save was written to `place`: its line is set (a game with a cheat), kept for a copy of such a
// save, or removed. The file is written only where the achievements file is (not in automated
// runs, unless --test-achievements); the records in memory count all the same.
void remember_save(const std::string& place, const u8* master, const char* what) {
    read_cheat_saves();
    const u64 hash = fnv64(master, kMasterSize);
    const bool cheated = cheat_blocks() || cheat_save_known(hash);
    const auto it = g_cheatSaves.find(place);
    if (!cheated) {
        if (it == g_cheatSaves.end()) return;  // (no cheat, and no record to forget)
        g_cheatSaves.erase(it);
        log_info("achievements: %s of a game without a cheat: the old cheat mark of %s removed", what, place.c_str());
    } else {
        if (it != g_cheatSaves.end() && it->second == hash) return;
        g_cheatSaves[place] = hash;
        log_info("achievements: %s of a game with a cheat: %s marked (%016llX)", what, place.c_str(),
                 static_cast<unsigned long long>(hash));
    }
    write_cheat_saves();
}

// A save place was deleted (a slot of the Extras page "Save slots"): its line goes.
void forget_save(const std::string& place) {
    read_cheat_saves();
    if (!g_cheatSaves.erase(place)) return;
    log_info("achievements: %s was deleted: its cheat mark removed", place.c_str());
    write_cheat_saves();
}

std::string now_text() {
    const std::time_t t = std::time(nullptr);
    std::tm tm{};
    if (localtime_s(&tm, &t) != 0) return "?";
    char buf[32];
    std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M", &tm);
    return buf;
}

fs::path file_path() { return host_save_dir() / "achievements.json"; }

bool tracking() { return host_config().achievements; }

// ---------------------------------------------------------------- the file

void save_file() {
    if (!g_canWrite) return;
    mini_json::Writer w;
    w.begin_object();
    w.number("version", 1);
    w.string("game", "GXRP08");
    w.begin_object("achievements");
    for (int i = 0; i < kDefCount; ++i)
        if (!g_unlocked[i].empty()) w.string(kDefs[i].id, g_unlocked[i]);
    w.end_object();
    const Stats& s = g_stats;
    w.begin_object("statistics");
    w.number("play_frames", s.playFrames);
    w.begin_array("chapter_frames");
    for (int c = 1; c <= 10; ++c) w.number(nullptr, s.chapterFrames[c]);
    w.end_array();
    w.number("battles_fought", s.battlesFought);
    w.number("battles_won", s.battlesWon);
    w.number("battles_fled", s.battlesFled);
    w.number("battles_lost", s.battlesLost);
    w.number("enemies_defeated", s.enemies);
    w.number("bosses_defeated", s.bosses);
    w.number("game_overs", s.gameOvers);
    w.number("action_triggers", s.actionTriggers);
    w.begin_array("action_triggers_by_character");
    for (double v : s.atByCharacter) w.number(nullptr, v);
    w.end_array();
    w.number("hyper_modes", s.hyperModes);
    w.number("final_strikes", s.finalStrikes);
    w.number("dna_changes", s.dnaChanges);
    w.begin_array("best_level");
    for (double v : s.bestLevel) w.number(nullptr, v);
    w.end_array();
    w.number("zenny_earned", s.zennyEarned);
    w.number("zenny_spent", s.zennySpent);
    w.number("hidden_treasures_best", s.treasuresBest);
    w.number("item_boxes_best", s.boxesBest);
    w.number("party_best", s.partyBest);
    w.number("distance_units", s.distance);
    w.number("chapter_best", s.chapterBest);
    w.number("games_cleared", s.clears);
    w.number("boss_rush_runs", s.rushRuns);
    w.number("boss_rush_finished", s.rushFinished);
    w.number("force_metals_obtained_best", s.fmObtainedBest);
    w.number("force_metals_made_best", s.fmMadeBest);
    w.number("force_metal_energy_spent_best", s.fmeSpentBest);
    w.boolean("force_metal_full_party", s.fmFullParty);
    w.number("playthrough_best", s.playthroughBest);
    w.boolean("new_game_plus_stronger_enemies", s.strongerFinal);
    w.boolean("flawless_boss", g_flawlessSeen);
    w.boolean("fast_boss", g_fastSeen);
    w.boolean("rush_first", g_rushFirst);
    w.boolean("rush_finish", g_rushFinish);
    w.boolean("rush_full", g_rushFull);
    w.boolean("rush_iron", g_rushIron);
    w.begin_object("bosses");
    for (int b = 0; b < kBossCount; ++b) {
        const BossRecord& r = s.boss[b];
        if (r.defeats <= 0) continue;
        w.begin_object(kBosses[b].key);
        w.number("defeats", r.defeats);
        w.number("best_frames", r.bestFrames);
        w.string("first", r.first);
        w.end_object();
    }
    w.end_object();
    w.end_object();
    w.end_object();
    std::string error;
    if (!mini_json::write_file(file_path(), w.text, error)) {
        log_warn("achievements: cannot write %s: %s", mini_json::utf8(file_path()).c_str(), error.c_str());
        return;
    }
    g_dirty = false;
    g_lastSave = g_frames;
}

void load_array(const Value* v, double* out, int n) {
    if (!v || v->kind != Value::kArray) return;
    for (int i = 0; i < n && i < static_cast<int>(v->a.size()); ++i)
        if (v->a[static_cast<size_t>(i)].kind == Value::kNumber) out[i] = v->a[static_cast<size_t>(i)].n;
}

void load_file() {
    g_loaded = true;
    Value root;
    std::string error;
    if (!mini_json::read_file(file_path(), root, error)) {
        if (!error.empty()) {
            g_loadError = error;
            log_warn("achievements: %s is %s; it is kept as achievements.json.bad and a new one starts",
                     mini_json::utf8(file_path()).c_str(), error.c_str());
            std::error_code ec;
            fs::path bad = file_path();
            bad += ".bad";
            fs::rename(file_path(), bad, ec);
        }
        return;
    }
    if (const Value* a = root.get("achievements"); a && a->kind == Value::kObject)
        for (int i = 0; i < kDefCount; ++i) g_unlocked[i] = a->str(kDefs[i].id);
    const Value* st = root.get("statistics");
    if (!st || st->kind != Value::kObject) return;
    Stats& s = g_stats;
    s.playFrames = st->num("play_frames");
    if (const Value* c = st->get("chapter_frames")) load_array(c, s.chapterFrames + 1, 10);
    s.battlesFought = st->num("battles_fought");
    s.battlesWon = st->num("battles_won");
    s.battlesFled = st->num("battles_fled");
    s.battlesLost = st->num("battles_lost");
    s.enemies = st->num("enemies_defeated");
    s.bosses = st->num("bosses_defeated");
    s.gameOvers = st->num("game_overs");
    s.actionTriggers = st->num("action_triggers");
    load_array(st->get("action_triggers_by_character"), s.atByCharacter, 7);
    s.hyperModes = st->num("hyper_modes");
    s.finalStrikes = st->num("final_strikes");
    s.dnaChanges = st->num("dna_changes");
    load_array(st->get("best_level"), s.bestLevel, 7);
    s.zennyEarned = st->num("zenny_earned");
    s.zennySpent = st->num("zenny_spent");
    s.treasuresBest = st->num("hidden_treasures_best");
    s.boxesBest = st->num("item_boxes_best");
    s.partyBest = st->num("party_best");
    s.distance = st->num("distance_units");
    s.chapterBest = st->num("chapter_best");
    s.clears = st->num("games_cleared");
    s.rushRuns = st->num("boss_rush_runs");
    s.rushFinished = st->num("boss_rush_finished");
    s.fmObtainedBest = st->num("force_metals_obtained_best");
    s.fmMadeBest = st->num("force_metals_made_best");
    s.fmeSpentBest = st->num("force_metal_energy_spent_best");
    s.fmFullParty = st->boolean("force_metal_full_party");
    s.playthroughBest = st->num("playthrough_best");
    s.strongerFinal = st->boolean("new_game_plus_stronger_enemies");
    g_flawlessSeen = st->boolean("flawless_boss");
    g_fastSeen = st->boolean("fast_boss");
    g_rushFirst = st->boolean("rush_first");
    g_rushFinish = st->boolean("rush_finish");
    g_rushFull = st->boolean("rush_full");
    g_rushIron = st->boolean("rush_iron");
    if (const Value* b = st->get("bosses"); b && b->kind == Value::kObject)
        for (int i = 0; i < kBossCount; ++i)
            if (const Value* r = b->get(kBosses[i].key)) {
                s.boss[i].defeats = r->num("defeats");
                s.boss[i].bestFrames = r->num("best_frames");
                s.boss[i].first = r->str("first");
            }
}

// ---------------------------------------------------------------- unlocking

// The description of an unlocked achievement (a locked one shows `locked` when it has one).
std::string description(const Def& d) {
    if (!std::strstr(d.desc, "%s")) return d.desc;
    std::string name = d.metric == Metric::kBoss ? boss_name(d.value) : std::string();
    if (name.empty()) name = "the boss";  // (the game's enemy names could not be read)
    char buf[256];
    std::snprintf(buf, sizeof(buf), d.desc, name.c_str());
    return buf;
}

// The current value of a definition's metric and its target.
void measure(const Def& d, double& value, double& target) {
    const Stats& s = g_stats;
    target = d.value;
    switch (d.metric) {
    case Metric::kChapter:
        target = 1;
        value = d.value <= 9 ? (s.chapterBest > d.value ? 1 : 0) : (s.clears > 0 ? 1 : 0);
        break;
    case Metric::kBoss: {
        target = 1;
        const Boss& b = kBosses[d.value];
        value = s.boss[d.value].defeats > 0 ||
                        (b.chapter && (s.chapterBest > b.chapter || s.clears > 0))
                    ? 1
                    : 0;
        break;
    }
    case Metric::kBattlesWon: value = s.battlesWon; break;
    case Metric::kEnemies: value = s.enemies; break;
    case Metric::kFled: value = s.battlesFled; break;
    case Metric::kGameOver: value = s.gameOvers; break;
    case Metric::kActionTriggers: value = s.actionTriggers; break;
    case Metric::kHyper: value = s.hyperModes; break;
    case Metric::kFinalStrike: value = s.finalStrikes; break;
    case Metric::kDna: value = s.dnaChanges; break;
    case Metric::kFlawlessBoss: value = g_flawlessSeen; break;
    case Metric::kFastBoss: value = g_fastSeen; break;
    case Metric::kLevel: value = *std::max_element(std::begin(s.bestLevel), std::end(s.bestLevel)); break;
    case Metric::kParty: value = s.partyBest; break;
    case Metric::kZennyEarned: value = s.zennyEarned; break;
    case Metric::kZennySpent: value = s.zennySpent; break;
    case Metric::kTreasures: value = s.treasuresBest; break;
    case Metric::kTreasuresAll:
        // (the area data read at init; without it there is nothing to compare with)
        target = g_boxes.hidden.empty() ? 1.0 : static_cast<double>(g_boxes.hidden.size());
        value = g_boxes.hidden.empty() ? 0.0 : s.treasuresBest;
        break;
    case Metric::kPlayHours:
        value = s.playFrames / (kFrameRate * 3600.0);
        break;
    case Metric::kRushFirst: value = g_rushFirst; break;
    case Metric::kRushFinish: value = g_rushFinish; break;
    case Metric::kRushFull: value = g_rushFull; break;
    case Metric::kRushIron: value = g_rushIron; break;
    case Metric::kFmObtained: value = s.fmObtainedBest; break;
    case Metric::kFmMade: value = s.fmMadeBest; break;
    case Metric::kFmFullParty: value = s.fmFullParty; break;
    case Metric::kPlaythrough: value = s.playthroughBest; break;
    case Metric::kStrongerFinal: value = s.strongerFinal; break;
    case Metric::kSoloBadges: value = challenge::fighter_badges_earned(); break;
    }
}

void check_unlocks() {
    // (nothing unlocks while a cheat is on or the game played had one on)
    if (!tracking() || cheat_blocks()) return;
    bool unlocked = false;
    for (int i = 0; i < kDefCount; ++i) {
        if (!g_unlocked[i].empty()) continue;
        double value = 0, target = 1;
        measure(kDefs[i], value, target);
        if (value + 1e-9 < target) continue;
        g_unlocked[i] = now_text();
        g_dirty = true;
        unlocked = true;
        log_info("achievements: unlocked \"%s\" (%s) at frame %u", kDefs[i].title, kDefs[i].id, host_frame_count());
        const HostConfig& c = host_config();
        if (c.achievementPopups && overlay::enabled() && (!c.automated || g_test)) g_popups.push_back({i, 0});
    }
    if (unlocked) save_file();  // (an unlock is kept at once)
}

// ---------------------------------------------------------------- sampling

void battle_start(bool count) {
    g_battle = Battle{};
    g_battle.active = true;
    count = count && !cheat_blocks();
    g_battle.counted = count;
    if (count) {
        g_stats.battlesFought += 1;
        g_dirty = true;
    }
}

void battle_decide(u32 work, bool partyFell) {
    Battle& b = g_battle;
    b.decided = true;
    if (g_test) {
        char units[256] = {};
        size_t n = 0;
        for (int i = 0; i < 7 && n < sizeof(units) - 32; ++i)
            n += static_cast<size_t>(std::snprintf(units + n, sizeof(units) - n, " %d:%04X/%d/%u", i,
                                                   static_cast<unsigned>(mem<u16>(unit(work, i))), unit_le(work, i),
                                                   static_cast<unsigned>(mem<u16>(unit(work, i) + 6))));
        log_info("achievements: battle %d ends (%s), units%s", b.battleId, partyFell ? "die" : "end", units);
    }
    bool fled = false, anyAlive = false;
    for (int i = 0; i < 3; ++i) {
        if (!unit_alive(work, i)) continue;
        anyAlive = true;
        if (mem<u16>(unit(work, i) + 6) == kStateEscaped) fled = true;
    }
    if (partyFell || !anyAlive) {
        if (b.counted) g_stats.battlesLost += 1;
        if (g_test) log_info("achievements: battle lost (frame %u)", host_frame_count());
        return;
    }
    if (fled) {
        if (b.counted) g_stats.battlesFled += 1;
        if (g_test) log_info("achievements: battle fled (frame %u)", host_frame_count());
        return;
    }
    b.won = true;
    if (!b.counted) return;
    g_stats.battlesWon += 1;
    const int boss = b.battleId >= 0 ? boss_of(b.battleId) : -1;
    if (g_test)
        log_info("achievements: battle won (frame %u, %u battle frames, battle %d%s)", host_frame_count(), b.frames,
                 b.battleId, boss >= 0 ? ", a boss" : "");
    // the turn-limited first battle against the last boss (104) is no defeat of it
    if (boss < 0 || b.battleId == 104) return;
    BossRecord& r = g_stats.boss[boss];
    r.defeats += 1;
    if (r.first.empty()) r.first = now_text();
    if (r.bestFrames <= 0 || b.frames < r.bestFrames) r.bestFrames = b.frames;
    g_stats.bosses += 1;
    if (kBosses[boss].chapter && !b.easier && !story_bosses::weakened(b.battleId)) {
        if (!b.damaged) g_flawlessSeen = true;
        if (b.frames < 90.0 * kFrameRate) g_fastSeen = true;
        if (boss == kLastBoss && b.stronger) g_stats.strongerFinal = true;
    }
}

// One frame of a battle on screen (the battle core task runs).
void battle_frame(const Scan& k, bool count) {
    Battle& b = g_battle;
    if (!b.active) battle_start(count);
    const u32 work = battle_work();
    if (!work) return;
    task_st* core = k.core;
    const TaskFunc func = core->func;
    // the game's retry after a lost event battle starts the battle again
    if (b.decided && !b.won && b.lastFunc == battle_event_die && func == battle_core_init) {
        const int retries = b.retries + 1;
        battle_start(count);
        g_battle.retries = retries;
    }
    // a cheat at any point: the battle counts for nothing (it was counted as fought only)
    if (!b.cheated && cheat_blocks()) {
        b.cheated = true;
        b.counted = false;
        if (g_test) log_info("achievements: a cheat is on: this battle does not count (frame %u)", host_frame_count());
    }
    // easier fights at any point: no flawless / fast boss feat
    if (!b.easier && !difficulty::fights_not_easier()) {
        b.easier = true;
        if (g_test) log_info("achievements: easier fights: no boss feat in this battle (frame %u)", host_frame_count());
    }
    const u32 id = mem<u32>(work + kOffBattleId);
    if (id & 0x10000000u) b.battleId = static_cast<int>(id & 0x0FFFFFFFu);
    if (!b.decided && func != battle_pause && func != battle_core_init) ++b.frames;
    // enemies: alive (present, life energy above 0) to defeated (present, at 0)
    for (int i = 3; i < 7; ++i) {
        const bool present = unit_present(work, i);
        const bool alive = present && unit_le(work, i) > 0;
        if (alive && !b.enemiesSeen) {
            b.enemiesSeen = true;
            b.stronger = ngplus_enemies::mode() != ngplus_enemies::kOff;
        }
        if (b.enemyAlive[i] && present && !alive && b.counted) {
            g_stats.enemies += 1;
            g_dirty = true;
        }
        b.enemyAlive[i] = alive;
    }
    // the party: any life energy lost while the battle is undecided
    for (int i = 0; i < 3; ++i) {
        if (!unit_present(work, i)) continue;
        const s32 le = unit_le(work, i);
        if (!b.decided && b.le[i] > 0 && le < b.le[i]) b.damaged = true;
        b.le[i] = le;
    }
    // Hyper Mode: b_player_turn enters phase 0x41 for a party member
    const u8 phase = func == battle_core ? core->at<u8>(25) : 0;
    if (phase == kPhaseHyper && b.lastPhase != kPhaseHyper && mem<u32>(work + kOffActing) < 3 && b.counted) {
        g_stats.hyperModes += 1;
        g_dirty = true;
        if (g_test) log_info("achievements: Hyper Mode (frame %u)", host_frame_count());
    }
    b.lastPhase = phase;
    if (!b.decided && func != b.lastFunc) {
        if (func == battle_event_die) battle_decide(work, true);
        else if (end_func(func)) battle_decide(work, false);
    }
    b.lastFunc = func;
}

bool dv_flag(int n) { return ((mem<u32>(kDvFlags + 4u * static_cast<u32>(n >> 5)) >> (n & 31)) & 1u) != 0; }

// The Force Metals of the game played (every half second, read only): the kinds obtained (the Data
// library's flag, or in the list now), the kinds made at the generator, the Force Metal Energy spent
// there, and whether every member of a party of three or more has each open slot filled.
void force_metal_sample() {
    Stats& s = g_stats;
    bool have[kFmCount + 1] = {};
    for (int id = 1; id <= kFmCount; ++id) have[id] = dv_flag(kFlagFmObtained + id);
    for (u32 i = 0; i < 100; ++i) {
        const u32 e = kFmList + 4u * i;
        const int id = mem<u16>(e);
        if (id >= 1 && id <= kFmCount && mem<u8>(e + 2) + mem<u8>(e + 3) > 0) have[id] = true;
    }
    int obtained = 0, made = 0;
    for (int id = 1; id <= kFmCount; ++id) {
        obtained += have[id];
        made += dv_flag(kFlagFmMade + id);
    }
    const s32 spent = mem<s32>(kFmeSpent);
    const int count = mem<u8>(kPartyList);
    bool full = count >= 3 && count <= 7;
    for (int i = 0; full && i < count; ++i) {
        const int id = mem<s8>(kPartyList + 1 + static_cast<u32>(i));
        if (id < 0 || id > 6) {
            full = false;
            break;
        }
        const u32 st = kStatus + 212u * static_cast<u32>(id);
        const s16 slots = mem<s16>(st + kStatusFmSlots);
        if (slots < 1 || slots > 4) full = false;
        for (s16 k = 0; full && k < slots; ++k)
            if (mem<s16>(st + kStatusFm + 2u * static_cast<u32>(k)) <= 0) full = false;
    }
    if (g_test) {
        static int lastObtained = -1, lastMade = -1;
        static s32 lastSpent = -1;
        static bool lastFull = false;
        if (obtained != lastObtained || made != lastMade || spent != lastSpent || full != lastFull) {
            std::string party;
            for (int i = 0; i < count && i < 7; ++i) {
                const int id = mem<s8>(kPartyList + 1 + static_cast<u32>(i));
                if (id < 0 || id > 6) continue;
                const u32 st = kStatus + 212u * static_cast<u32>(id);
                char buf[96];
                std::snprintf(buf, sizeof(buf), " %s %d slots [%d %d %d %d]", kCharacters[id],
                              static_cast<int>(mem<s16>(st + kStatusFmSlots)), static_cast<int>(mem<s16>(st + kStatusFm)),
                              static_cast<int>(mem<s16>(st + kStatusFm + 2)), static_cast<int>(mem<s16>(st + kStatusFm + 4)),
                              static_cast<int>(mem<s16>(st + kStatusFm + 6)));
                party += buf;
            }
            log_info("achievements: Force Metals obtained %d, made %d, energy spent %d, party full %d:%s (frame %u)",
                     obtained, made, spent, full ? 1 : 0, party.c_str(), host_frame_count());
            lastObtained = obtained;
            lastMade = made;
            lastSpent = spent;
            lastFull = full;
        }
    }
    if (obtained > s.fmObtainedBest) {
        s.fmObtainedBest = obtained;
        g_dirty = true;
    }
    if (made > s.fmMadeBest) {
        s.fmMadeBest = made;
        g_dirty = true;
    }
    if (spent > s.fmeSpentBest && spent < 100000000) {
        s.fmeSpentBest = spent;
        g_dirty = true;
    }
    if (full && !s.fmFullParty) {
        s.fmFullParty = true;
        g_dirty = true;
    }
}

void story_sample(const Scan& k) {
    Stats& s = g_stats;
    // a cheat is on or was on in this game: play time and distance count, nothing that unlocks
    // an achievement does (the zenny baseline follows, so what the code changed is not counted later)
    const bool cheat = cheat_blocks();
    // play time per chapter
    if (g_scenario >= 1 && g_scenario <= 10) s.chapterFrames[g_scenario] += 1;
    // game over (g_gameMode 10: after a lost battle or the escape timer)
    if (g_gameMode == 10 && g_lastMode != 10 && !cheat) {
        s.gameOvers += 1;
        g_dirty = true;
    }
    g_lastMode = g_gameMode;
    // distance: the player walking or dashing in the field, within one area
    const s32 area = g_stage << 8 | g_area;
    if (g_gameMode == 7 && !g_pauseCount && g_plMode <= 1 && area == g_lastArea) {
        const double dx = g_plX - g_lastX, dz = g_plZ - g_lastZ;
        const double d = std::sqrt(dx * dx + dz * dz);
        if (d < 200.0) s.distance += d;  // (more is a jump of the position, not a step)
    }
    g_lastX = g_plX;
    g_lastZ = g_plZ;
    g_lastArea = g_gameMode == 7 ? area : -1;
    // zenny: what came in and went out since the last sample of this game
    const s32 zenny = mem<s32>(kZenny);
    if (g_zennyValid && zenny != g_zenny && !cheat) {
        const s32 d = zenny - g_zenny;
        if (d > 0) s.zennyEarned += d;
        else s.zennySpent -= d;
        g_dirty = true;
    }
    g_zenny = zenny;
    g_zennyValid = true;
    if (host_frame_count() % kSampleFrames != 0 || cheat) return;
    // the story progress of the game played: chapters cleared, games cleared
    if (g_scenario >= 1 && g_scenario <= 10 && g_scenario > s.chapterBest) {
        s.chapterBest = g_scenario;
        g_dirty = true;
    }
    if (g_word21BC > s.clears && g_word21BC < 1000) {
        s.clears = g_word21BC;
        g_dirty = true;
    }
    // party and levels
    const int count = mem<u8>(kPartyList);
    if (count <= 7) {
        if (count > s.partyBest) s.partyBest = count;
        for (int i = 0; i < count; ++i) {
            const int id = mem<s8>(kPartyList + 1 + static_cast<u32>(i));
            if (id < 0 || id > 6) continue;
            const s32 level = mem<s32>(kStatus + 212u * static_cast<u32>(id));
            if (level >= 1 && level <= level_limit::kRaised && level > s.bestLevel[id]) {
                s.bestLevel[id] = level;
                g_dirty = true;
            }
        }
    }
    // the hidden items of the GBA radar and the item boxes opened in this game
    if (!g_boxes.read) read_box_flags();
    const int treasures = count_flags(g_boxes.hidden), boxes = count_flags(g_boxes.normal);
    if (treasures > s.treasuresBest) {
        s.treasuresBest = treasures;
        g_dirty = true;
    }
    if (boxes > s.boxesBest) {
        s.boxesBest = boxes;
        g_dirty = true;
    }
    force_metal_sample();
    (void)k;
}

// ---------------------------------------------------------------- UI helpers

std::string duration(double frames, bool hundredths = false) {
    const double seconds = frames / kFrameRate;
    const long long total = static_cast<long long>(seconds);
    char buf[48];
    if (hundredths) {
        const int cs = static_cast<int>((seconds - static_cast<double>(total)) * 100.0);
        if (total >= 3600)
            std::snprintf(buf, sizeof(buf), "%lld:%02lld:%02lld.%02d", total / 3600, total / 60 % 60, total % 60, cs);
        else
            std::snprintf(buf, sizeof(buf), "%lld:%02lld.%02d", total / 60, total % 60, cs);
    } else {
        std::snprintf(buf, sizeof(buf), "%lld:%02lld:%02lld", total / 3600, total / 60 % 60, total % 60);
    }
    return buf;
}

std::string number(double v) {
    const long long n = static_cast<long long>(v);
    std::string digits = std::to_string(n < 0 ? -n : n), out;
    for (size_t i = 0; i < digits.size(); ++i) {
        if (i && (digits.size() - i) % 3 == 0) out += ',';
        out += digits[i];
    }
    return n < 0 ? "-" + out : out;
}

int unlocked_count() {
    int n = 0;
    for (const std::string& u : g_unlocked) n += !u.empty();
    return n;
}

bool g_confirmReset = false;
float g_bossRowsY = 0.0f;  // the first story boss's row in the list (window coordinates; test scrolling)
float g_fmRowsY = 0.0f;    // the first Force Metal achievement's row (the same)

// The tracking options and the reset (top of the achievement list).
void draw_options() {
    using namespace menu_ui;
    HostConfig& c = host_config();
    if (begin_options("achievementopts")) {
        const char* trackTip = "Counts the statistics and unlocks achievements while you play. It only watches the "
                               "game and never changes it.";
        row("Track achievements", trackTip);
        if (ImGui::Checkbox("##achievements", &c.achievements)) {
            settings::changed("achievements");
            apply_settings();
        }
        tip(trackTip);
        const char* popupTip = "A small notice in the top right corner for a few seconds when an achievement "
                               "unlocks.";
        row("Unlock popups", popupTip);
        if (ImGui::Checkbox("##achievementpopups", &c.achievementPopups)) {
            settings::changed("achievement_popups");
            apply_settings();
        }
        tip(popupTip);
        row("Reset", "Locks every achievement and sets every statistic and boss time to zero.");
        if (ImGui::SmallButton("Reset achievements and statistics...")) g_confirmReset = true;
        ImGui::EndTable();
    }
    if (g_confirmReset) {
        ImGui::OpenPopup("Reset achievements?");
        g_confirmReset = false;
    }
    const ImVec2 display = ImGui::GetIO().DisplaySize;
    ImGui::SetNextWindowPos(ImVec2(display.x * 0.5f, display.y * 0.5f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    if (ImGui::BeginPopupModal("Reset achievements?", nullptr,
                               ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings)) {
        ImGui::TextUnformatted("Every achievement locks again and every statistic starts at zero.");
        ImGui::TextDisabled("Boss rush best times are kept. This cannot be undone.");
        if (ImGui::Button("Reset")) {
            reset_all();
            overlay::notify("Achievements and statistics reset");
            ImGui::CloseCurrentPopup();
        }
        ImGui::SameLine();
        if (ImGui::Button("Cancel") || overlay::cancel_pressed()) ImGui::CloseCurrentPopup();
        ImGui::EndPopup();
    }
}

}  // namespace

// ---------------------------------------------------------------- interface

void init() {
    const HostConfig& c = host_config();
    g_test = c.testAchievements;
    g_canWrite = !c.automated || g_test;
    load_file();
    read_box_flags();  // (main.dol is loaded: the statistics show the totals before any game ran)
    log_info("achievements: %d of %d unlocked%s%s", unlocked_count(), kDefCount,
             g_canWrite ? "" : " (automated run: nothing is written)", c.achievements ? "" : " (tracking off)");
}

void frame() {
    ++g_frames;
    if (cheats::active() && !g_cheatGame) {
        g_cheatGame = true;
        log_info("achievements: a cheat is on: nothing unlocks in this game (frame %u)", host_frame_count());
    }
    const Scan k = scan_tasks();
    // a new game, a loaded save or a quick load starts the zenny baseline over
    if (!k.gamemain || !g_hadGamemain) g_zennyValid = false;
    // (the game of a save made with a cheat has started: g_cheatGame carries its mark from here)
    if (k.gamemain && !g_hadGamemain) g_loadMark = false;
    // ... and, with every cheat off, a game without a cheat (not during a boss rush: its battles
    // are the chosen save's game); also while nothing is tracked: the challenge rules ask for the mark
    if (!k.gamemain && g_cheatGame && !cheats::active() && !g_loadMark && !g_rushActive) {
        g_cheatGame = false;
        log_info("achievements: every cheat off and the game left: achievements count again (frame %u)",
                 host_frame_count());
    }
    g_hadGamemain = k.gamemain != nullptr;
    if (!tracking()) return;
    const bool debugBoot = g_bootTarget != 0;
    const bool story = k.gamemain && !debugBoot && !g_rushActive;
    if (story) {  // (a game runs, not the logos, the movie or the title; a boss rush keeps its own times)
        g_stats.playFrames += 1;
        g_dirty = true;
    }
    // battles: in the story (gamemain), or the debug battle of a --test-achievements run
    const bool countBattle = story || (g_test && debugBoot && !g_rushActive);
    if (k.core) battle_frame(k, countBattle);
    else g_battle.active = false;
    // Action Triggers (Axl's is his DNA change) and Final Strikes: their tasks start
    const bool counting = k.core && g_battle.counted;
    if (k.actTrg >= 0 && !g_actTrgPresent && counting) {
        g_stats.actionTriggers += 1;
        g_stats.atByCharacter[k.actTrg <= 6 ? k.actTrg : 0] += 1;
        if (k.actTrg == 6) g_stats.dnaChanges += 1;
        g_dirty = true;
        if (g_test) log_info("achievements: Action Trigger of %s (frame %u)", kCharacters[k.actTrg <= 6 ? k.actTrg : 0],
                             host_frame_count());
    }
    g_actTrgPresent = k.actTrg >= 0;
    if (k.finalStrike && !g_fsPresent && counting) {
        g_stats.finalStrikes += 1;
        g_dirty = true;
        if (g_test) log_info("achievements: Final Strike (frame %u)", host_frame_count());
    }
    g_fsPresent = k.finalStrike;
    if (story) story_sample(k);
    else g_lastMode = -1;
    if (g_frames % kSampleFrames == 0) check_unlocks();
    // --test-achievements: a window picture of each popup once it is on screen
    if (g_test && !g_popups.empty() && g_popups.front().start && !g_popups.front().shot &&
        SDL_GetTicks() - g_popups.front().start >= 300) {
        g_popups.front().shot = true;
        const std::string file = std::string("achievement_") + kDefs[g_popups.front().def].id + ".png";
        if (host_window_shot(file)) log_info("test: %s written", file.c_str());
    }
    if (g_dirty && g_frames - g_lastSave >= kSaveFrames) save_file();
}

void shutdown() {
    if (g_dirty || (g_canWrite && g_test)) save_file();
    if (g_test) log_info("achievements: unlocked at exit: %s", unlocked_list().c_str());
}

void apply_settings() {
    if (!tracking()) {
        g_battle = Battle{};
        g_zennyValid = false;
    }
    if (!host_config().achievementPopups) g_popups.clear();
}

bool popup_visible() { return !g_popups.empty(); }

void draw_popup(float dpi) {
    if (g_popups.empty()) return;
    const u64 now = SDL_GetTicks();
    Popup& p = g_popups.front();
    if (!p.start) p.start = now;
    const u64 age = now - p.start;
    if (age >= kPopupMs) {
        g_popups.erase(g_popups.begin());
        return;
    }
    const float alpha = std::min({1.0f, static_cast<float>(age) / 250.0f, static_cast<float>(kPopupMs - age) / 500.0f});
    const Def& d = kDefs[p.def];
    // top right (the field's minimap and the battle's status bars are at the bottom), below the
    // fast-forward mark while it shows (the same margin as the mark)
    const ImVec2 display = ImGui::GetIO().DisplaySize;
    const float pad = 12.0f * dpi;
    const float above = overlay::osd_bottom_right();
    const float top = above > 0.0f ? above + 6.0f * dpi : pad;
    ImGui::SetNextWindowPos(ImVec2(display.x - pad, top), ImGuiCond_Always, ImVec2(1.0f, 0.0f));
    ImGui::SetNextWindowBgAlpha(0.82f * alpha);
    ImGui::PushStyleVar(ImGuiStyleVar_Alpha, alpha);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 1.0f);
    ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.95f, 0.75f, 0.25f, 0.9f));
    const ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoInputs |
                                   ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings |
                                   ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoNav;
    if (ImGui::Begin("##achievement", nullptr, flags)) {
        ImGui::TextColored(ImVec4(0.95f, 0.75f, 0.25f, 1.0f), "Achievement unlocked");
        ImGui::TextUnformatted(d.title);
        ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + 320.0f * dpi);
        ImGui::TextDisabled("%s", description(d).c_str());
        ImGui::PopTextWrapPos();
    }
    ImGui::End();
    ImGui::PopStyleColor();
    ImGui::PopStyleVar(2);
}

void draw_achievements() {
    using namespace menu_ui;
    const int unlocked = unlocked_count();
    ImGui::Text("%d of %d unlocked", unlocked, kDefCount);
    ImGui::SameLine();
    char overlayText[32];
    std::snprintf(overlayText, sizeof(overlayText), "%d %%", unlocked * 100 / kDefCount);
    ImGui::ProgressBar(static_cast<float>(unlocked) / kDefCount, ImVec2(-1.0f, 0.0f), overlayText);
    draw_options();
    ImGui::PushTextWrapPos(0.0f);
    if (!host_config().achievements)
        ImGui::TextColored(kWarnColor, "Tracking is off: nothing new is counted or unlocked.");
    else if (cheats::active())
        ImGui::TextColored(kWarnColor, "A cheat is on (Cheats tab): nothing unlocks and the statistics behind the "
                                       "achievements do not count, in this game also after every cheat is off (until "
                                       "you load a save made without a cheat or start a new game; saves made now "
                                       "keep the mark).");
    else if (g_cheatGame)
        ImGui::TextColored(kWarnColor, "A cheat was on in this game, or in the game that made the save you loaded: "
                                       "nothing unlocks and the statistics behind the achievements do not count "
                                       "until you load a save made without a cheat or start a new game.");
    if (host_config().achievements && !difficulty::fights_not_easier())
        ImGui::TextColored(kWarnColor, "Difficulty %s is easier than Normal: a story boss without damage or in less "
                                       "than 90 seconds and the boss rush unlock no achievements.",
                           difficulty::level_name(host_config().difficulty));
    ImGui::PopTextWrapPos();
    if (!ImGui::BeginTable("achievements", 2, ImGuiTableFlags_RowBg | ImGuiTableFlags_SizingStretchProp)) return;
    ImGui::TableSetupColumn("name", ImGuiTableColumnFlags_WidthStretch, 1.0f);
    ImGui::TableSetupColumn("state", ImGuiTableColumnFlags_WidthFixed, 190.0f * dpi);
    const ImVec4 gold(0.95f, 0.75f, 0.25f, 1.0f);
    for (int i = 0; i < kDefCount; ++i) {
        const Def& d = kDefs[i];
        const bool done = !g_unlocked[i].empty();
        ImGui::TableNextRow();
        ImGui::TableSetColumnIndex(0);
        if (d.metric == Metric::kBoss && d.value == 0) g_bossRowsY = ImGui::GetCursorPosY();
        if (d.metric == Metric::kFmObtained && d.value == 1) g_fmRowsY = ImGui::GetCursorPosY();
        if (!done && d.hidden) {
            ImGui::TextDisabled("Hidden achievement");
            ImGui::PushTextWrapPos(0.0f);
            ImGui::TextDisabled("Keep playing to find out what it is.");
            ImGui::PopTextWrapPos();
        } else {
            if (done) ImGui::TextColored(gold, "%s", d.title);
            else ImGui::TextUnformatted(d.title);
            ImGui::PushTextWrapPos(0.0f);
            ImGui::TextDisabled("%s", !done && d.locked ? d.locked : description(d).c_str());
            ImGui::PopTextWrapPos();
        }
        ImGui::TableSetColumnIndex(1);
        if (done) {
            ImGui::TextColored(gold, "Unlocked");
            ImGui::TextDisabled("%s", g_unlocked[i].c_str());
        } else if (d.progress && !d.hidden) {
            double value = 0, target = 1;
            measure(d, value, target);
            char text[64];
            if (d.metric == Metric::kPlayHours)
                std::snprintf(text, sizeof(text), "%s / 1:00:00", duration(value * kFrameRate * 3600.0).c_str());
            else
                std::snprintf(text, sizeof(text), "%s / %s", number(std::min(value, target)).c_str(),
                              number(target).c_str());
            ImGui::TextDisabled("Locked");
            ImGui::ProgressBar(static_cast<float>(std::clamp(value / target, 0.0, 1.0)), ImVec2(-1.0f, 0.0f), text);
        } else {
            ImGui::TextDisabled("Locked");
        }
    }
    ImGui::EndTable();
}

void draw_statistics() {
    using namespace menu_ui;
    const Stats& s = g_stats;
    if (!ImGui::BeginTable("statistics", 2, ImGuiTableFlags_RowBg | ImGuiTableFlags_SizingStretchProp)) return;
    ImGui::TableSetupColumn("what", ImGuiTableColumnFlags_WidthFixed, 290.0f * dpi);
    ImGui::TableSetupColumn("value", ImGuiTableColumnFlags_WidthStretch);
    const auto line = [](const char* what, const std::string& value) {
        ImGui::TableNextRow();
        ImGui::TableSetColumnIndex(0);
        ImGui::TextUnformatted(what);
        ImGui::TableSetColumnIndex(1);
        ImGui::TextWrapped("%s", value.c_str());
    };
    line("Time played", duration(s.playFrames));
    std::string chapters;
    for (int c = 1; c <= 10; ++c) {
        if (s.chapterFrames[c] <= 0) continue;
        if (!chapters.empty()) chapters += ", ";
        chapters += (c == 10 ? std::string("final") : "chapter " + std::to_string(c)) + ": " + duration(s.chapterFrames[c]);
    }
    line("Time per chapter", chapters.empty() ? "-" : chapters);
    line("Battles fought", number(s.battlesFought));
    line("Battles won / fled / lost",
         number(s.battlesWon) + " / " + number(s.battlesFled) + " / " + number(s.battlesLost));
    line("Enemies defeated", number(s.enemies));
    line("Bosses defeated", number(s.bosses));
    line("Game overs", number(s.gameOvers));
    std::string at = number(s.actionTriggers);
    std::string per;
    for (int i = 0; i < 7; ++i) {
        if (s.atByCharacter[i] <= 0) continue;
        if (!per.empty()) per += ", ";
        per += std::string(kCharacters[i]) + " " + number(s.atByCharacter[i]);
    }
    if (!per.empty()) at += " (" + per + ")";
    line("Action Triggers", at);
    line("Hyper Modes", number(s.hyperModes));
    line("Final Strikes", number(s.finalStrikes));
    line("DNA changes (Axl)", number(s.dnaChanges));
    std::string levels;
    for (int i = 0; i < 7; ++i) {
        if (s.bestLevel[i] <= 0) continue;
        if (!levels.empty()) levels += ", ";
        levels += std::string(kCharacters[i]) + " " + number(s.bestLevel[i]);
    }
    line("Highest level", levels.empty() ? "-" : levels);
    line("Zenny earned / spent", number(s.zennyEarned) + " / " + number(s.zennySpent));
    const auto of = [](const std::vector<s16>& all) {
        return all.empty() ? std::string() : " of " + number(static_cast<double>(all.size()));
    };
    line("Hidden treasures (GBA radar)", number(s.treasuresBest) + of(g_boxes.hidden) + " (best game)");
    line("Item boxes opened", number(s.boxesBest) + of(g_boxes.normal) + " (best game)");
    line("Force Metals obtained", number(s.fmObtainedBest) + " of " + number(kFmCount) + " kinds (best game)");
    line("Force Metals made",
         number(s.fmMadeBest) + " kinds, " + number(s.fmeSpentBest) + " Force Metal Energy spent (best game)");
    const double meters = s.distance / kUnitsPerMeter;
    char dist[48];
    if (meters < 1000.0) std::snprintf(dist, sizeof(dist), "%.0f m", meters);
    else std::snprintf(dist, sizeof(dist), "%.2f km", meters / 1000.0);
    line("Distance walked", dist);
    ImGui::EndTable();

    ImGui::Spacing();
    const bool anyBoss =
        std::any_of(std::begin(s.boss), std::end(s.boss), [](const BossRecord& r) { return r.defeats > 0; });
    if (anyBoss && ImGui::BeginTable("bosstimes", 3, ImGuiTableFlags_RowBg | ImGuiTableFlags_SizingStretchProp)) {
        ImGui::TableSetupColumn("Boss", ImGuiTableColumnFlags_WidthStretch, 1.4f);
        ImGui::TableSetupColumn("Defeated", ImGuiTableColumnFlags_WidthStretch, 0.6f);
        ImGui::TableSetupColumn("Fastest win", ImGuiTableColumnFlags_WidthStretch, 0.8f);
        ImGui::TableHeadersRow();
        for (int b = 0; b < kBossCount; ++b) {
            const BossRecord& r = s.boss[b];
            if (r.defeats <= 0) continue;
            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0);
            std::string name = boss_name(b);
            if (name.empty())
                name = kBosses[b].chapter ? "Boss of chapter " + std::to_string(kBosses[b].chapter) : std::string("Boss");
            ImGui::TextUnformatted(name.c_str());
            ImGui::TableSetColumnIndex(1);
            ImGui::Text("%s", number(r.defeats).c_str());
            ImGui::TableSetColumnIndex(2);
            ImGui::TextUnformatted(r.bestFrames > 0 ? duration(r.bestFrames, true).c_str() : "-");
        }
        ImGui::EndTable();
    }
    ImGui::PushTextWrapPos(0.0f);
    ImGui::TextDisabled("Counted while you play, on this PC (save\\achievements.json): the story only, without the "
                        "debug menus and the boss rush, which keeps its own times.");
    ImGui::PopTextWrapPos();
}

void reset_all() {
    for (std::string& u : g_unlocked) u.clear();
    g_stats = Stats{};
    g_flawlessSeen = g_fastSeen = false;
    g_rushFirst = g_rushFinish = g_rushFull = g_rushIron = false;
    g_popups.clear();
    g_battle = Battle{};
    g_zennyValid = false;
    g_dirty = true;
    save_file();
    log_info("achievements: reset");
}

void set_boss_rush_active(bool active) {
    g_rushActive = active;
    g_battle = Battle{};
    g_zennyValid = false;
    if (active && tracking()) {
        g_stats.rushRuns += 1;
        g_dirty = true;
    }
}

bool game_cheated() { return cheat_blocks(); }

bool save_loaded(const uint8_t* master, const char* what) {
    if (bossrush::active()) {  // (the rush's way back to the title: no game is loaded)
        g_loadMark = false;
        return false;
    }
    read_cheat_saves();
    const bool marked = cheat_save_known(fnv64(master, kMasterSize));
    g_loadMark = marked;
    if (marked) {
        g_cheatGame = true;
        log_info("achievements: %s was made in a game with a cheat: nothing unlocks in this game (frame %u)", what,
                 host_frame_count());
    } else if (g_cheatGame && !cheats::active()) {
        g_cheatGame = false;
        log_info("achievements: %s has no cheat mark: achievements count again (frame %u)", what, host_frame_count());
    }
    return marked;
}

void card_written(const std::string& file, int32_t offset, const void* data, int32_t length) {
    if (file != kCardFile || length < static_cast<s32>(kMasterSize) || offset < kCardSlots ||
        (offset - kCardSlots) % kCardSlotSize != 0)
        return;
    std::vector<u8> master(static_cast<const u8*>(data), static_cast<const u8*>(data) + kMasterSize);
    for (u8& b : master) b ^= 0x5A;
    const int slot = (offset - kCardSlots) / kCardSlotSize + 1;
    const std::string what = "memory card slot " + std::to_string(slot);
    remember_save("card" + std::to_string(slot), master.data(), what.c_str());
}

void quick_saved(const std::string& place, const uint8_t* image, const char* what) {
    std::vector<u8> master(image, image + kMasterSize);
    for (u8& b : master) b ^= 0x5A;
    remember_save(place, master.data(), what);
}

void save_deleted(const std::string& place) { forget_save(place); }

void story_cleared(int cycle) {
    if (!tracking() || cheat_blocks() || cycle <= g_stats.playthroughBest) return;
    g_stats.playthroughBest = cycle;
    g_dirty = true;
    log_info("achievements: playthrough %d finished (New Game+)", cycle);
}

float boss_rows_y() { return g_bossRowsY; }
float force_metal_rows_y() { return g_fmRowsY; }

bool story_boss_seen(int battle, int chapter) {
    const Stats& s = g_stats;
    if (s.clears > 0 || s.chapterBest > chapter) return true;
    const int boss = boss_of(battle);
    return boss >= 0 && s.boss[boss].defeats > 0;
}

void boss_rush_progress(const RushResult& r) {
    // (bossrush.cpp reports no run that had a cheat or easier fights; a code on now counts too)
    if (!tracking() || cheat_blocks()) return;
    if (r.bosses >= 1) g_rushFirst = true;
    if (r.finished) {
        g_stats.rushFinished += 1;
        g_rushFinish = true;
        if (r.full) g_rushFull = true;
        if (r.full && !r.healed) g_rushIron = true;
    }
    g_dirty = true;
    check_unlocks();
}

Summary summary() {
    const Stats& s = g_stats;
    Summary r;
    r.tracking = tracking();
    r.cheated = cheat_blocks();
    r.playSeconds = s.playFrames / kFrameRate;
    for (int c = 1; c <= 10; ++c) r.chapterSeconds[c] = s.chapterFrames[c] / kFrameRate;
    r.battlesFought = s.battlesFought;
    r.battlesWon = s.battlesWon;
    r.battlesFled = s.battlesFled;
    r.battlesLost = s.battlesLost;
    r.enemies = s.enemies;
    r.bosses = s.bosses;
    r.gameOvers = s.gameOvers;
    r.actionTriggers = s.actionTriggers;
    r.hyperModes = s.hyperModes;
    r.finalStrikes = s.finalStrikes;
    r.zennyEarned = s.zennyEarned;
    r.zennySpent = s.zennySpent;
    r.fmObtained = s.fmObtainedBest;
    r.fmMade = s.fmMadeBest;
    r.fmKinds = kFmCount;
    r.meters = s.distance / kUnitsPerMeter;
    for (const BossRecord& b : s.boss)
        if (b.bestFrames > 0 && (r.fastestBoss <= 0 || b.bestFrames / kFrameRate < r.fastestBoss))
            r.fastestBoss = b.bestFrames / kFrameRate;
    r.clears = s.clears;
    r.unlocked = unlocked_count();
    r.achievementCount = kDefCount;
    return r;
}

int count() { return kDefCount; }

Info info(int index) {
    Info r;
    if (index < 0 || index >= kDefCount) return r;
    const Def& d = kDefs[index];
    r.id = d.id;
    r.title = d.title;
    r.description = d.desc;
    r.lockedText = d.locked;
    if (d.metric == Metric::kBoss && std::strstr(d.desc, "%s")) r.bossBattle = kBosses[d.value].nameBattle;
    r.hidden = d.hidden;
    r.progress = d.progress && !d.hidden;
    r.hours = d.metric == Metric::kPlayHours;
    r.easierBlocks = d.metric == Metric::kFlawlessBoss || d.metric == Metric::kFastBoss ||
                     d.metric == Metric::kRushFirst || d.metric == Metric::kRushFinish ||
                     d.metric == Metric::kRushFull || d.metric == Metric::kRushIron ||
                     d.metric == Metric::kStrongerFinal;
    r.unlocked = g_unlocked[index];
    if (r.progress) measure(d, r.value, r.target);
    return r;
}

std::string unlocked_list() {
    std::string s;
    for (int i = 0; i < kDefCount; ++i)
        if (!g_unlocked[i].empty()) s += std::string(s.empty() ? "" : ", ") + kDefs[i].id;
    return s.empty() ? "none" : s;
}

}  // namespace achievements
