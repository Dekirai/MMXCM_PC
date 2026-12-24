// Achievements and play statistics (achievements.cpp): a local, read-only observer of the running
// game. Once per frame it reads what the game shows (the task list, the battle work, the status
// block, the event flags) and counts what happened: play time, battles and their outcome, enemies
// and bosses defeated, Action Triggers, Hyper Modes, Final Strikes, Axl's DNA changes, levels,
// zenny, the hidden treasures of the GBA radar, distance walked. Nothing is written to game memory
// and no game function with a side effect is called, so the game runs exactly as without it.
//
// The achievements unlock from these counters and from the story progress of the saves played;
// an unlocked achievement never locks again (loading an older save changes nothing). Everything is
// kept in save/achievements.json beside the executable (written through a temporary file).
// Automated runs track in memory only and never write the file or show a popup, unless
// --test-achievements asks for both.
#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace achievements {

// After the command line and settings are read: loads save/achievements.json.
void init();
// Every game frame (host_frame): samples the game state, unlocks, queues popups.
void frame();
// Host shutdown: writes the file once more.
void shutdown();

// The settings menu changed achievements / achievement_popups.
void apply_settings();

// The unlock popup over the game (overlay.cpp): true while one is shown.
bool popup_visible();
void draw_popup(float dpi);

// The Extras tab's achievement list and statistics (settings menu).
void draw_achievements();
void draw_statistics();
// --test-extras: where the story bosses' rows of the list drawn last start (window coordinates,
// ImGui::GetCursorPosY), for the page to scroll there.
float boss_rows_y();
float force_metal_rows_y();  // (the same for the first Force Metal achievement)
// Reset button of the Extras tab: every achievement locks and every statistic starts at zero.
void reset_all();

// The boss rush (bossrush.cpp) suspends the story statistics while it runs (its battles use a
// saved game's party, not the story) and reports its own feats.
void set_boss_rush_active(bool active);
struct RushResult {
    int bosses = 0;        // bosses defeated in this run
    int listSize = 0;      // bosses of the run's list
    bool finished = false;  // every boss of the list defeated
    bool full = false;      // the list held every story boss
    bool healed = false;    // the run healed between battles
    int retries = 0;        // the game's own retries used
    uint32_t frames = 0;    // total battle time
};
void boss_rush_progress(const RushResult& r);
// The story has shown the boss of this event battle as far as the statistics know: it was defeated
// in the story, or a game played got past `chapter` (or was cleared). The boss rush's list names a
// boss only then (or once a rush or the chosen save got there).
bool story_boss_seen(int battle, int chapter);

// The ending of a New Game+ (challenge::game_cleared, before s_result counts the clear): which
// playthrough it was (ngplus::current_cycle, 2 or more; 0 for a first one).
void story_cleared(int cycle);

// The cheat lock: a cheat is on, or was on or used in the game played (also in the game that made
// the save it was loaded from). Nothing unlocks and the statistics do not count meanwhile.
bool game_cheated();
// Saves of a game with a cheat (save/cheat_saves.txt, per place as the randomizer's saves.txt):
// a memory card write (sdk/card.cpp CARDWriteAsync), a quick save, autosave or save slot
// (quicksave.cpp: its place "quick", "auto", "slot1".."slot10", the slot image as written: XOR 0x5A;
// a deleted slot loses its line), and a game loaded from a save's master work area (0x1898 bytes:
// set_load_data, New Game+'s source slot), which a recorded save marks (save_loaded returns true
// then).
void card_written(const std::string& file, int32_t offset, const void* data, int32_t length);
void quick_saved(const std::string& place, const uint8_t* image, const char* what);
void save_deleted(const std::string& place);
bool save_loaded(const uint8_t* master, const char* what);

// The field menu's Extras pages (game/menu/pause_ext_manual.cpp): the statistics as counted so far,
// in the units they are shown in.
struct Summary {
    bool tracking = false;  // achievements=1 (nothing counts while it is off)
    bool cheated = false;   // the cheat lock (game_cheated): nothing counts meanwhile
    double playSeconds = 0;
    double chapterSeconds[11] = {};  // chapters 1..10 (10: the final chapter); 0 unused
    double battlesFought = 0, battlesWon = 0, battlesFled = 0, battlesLost = 0;
    double enemies = 0, bosses = 0, gameOvers = 0;
    double actionTriggers = 0, hyperModes = 0, finalStrikes = 0;
    double zennyEarned = 0, zennySpent = 0;
    double fmObtained = 0, fmMade = 0;  // kinds, in the best game seen
    int fmKinds = 0;
    double meters = 0;          // distance walked
    double fastestBoss = 0;     // seconds of the fastest boss win (0: none)
    double clears = 0;          // games cleared
    int unlocked = 0, achievementCount = 0;
};
Summary summary();

// The field menu's Extras page of achievements (game/menu/pause_ext_achievements_manual.cpp): every
// achievement in the F1 list's order, read only. Texts are the English ones (the page has its own
// French and German, found by id); a boss's name is not part of them (bossBattle names it).
struct Info {
    const char* id = "";
    const char* title = "";
    const char* description = "";      // once unlocked; "%s": the boss of bossBattle
    const char* lockedText = nullptr;  // the description while locked (no boss name), null: description
    int bossBattle = 0;                // the event battle whose boss the description names (0: none)
    bool hidden = false;               // its title and description show only once unlocked
    bool progress = false;             // while locked: value of target (F1 shows a progress bar)
    bool hours = false;                // value and target are hours of play
    bool easierBlocks = false;         // fights easier than Normal never unlock it (flawless / fast boss, boss rush, stronger enemies)
    std::string unlocked;              // when it unlocked ("2026-11-27 14:03"), empty: locked
    double value = 0, target = 1;
};
int count();
Info info(int index);

// --test-achievements: the achievement ids unlocked so far (test log).
std::string unlocked_list();

}  // namespace achievements
