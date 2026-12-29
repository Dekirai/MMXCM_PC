// New Game+ (new_game_plus.cpp): a new game that starts with what the player built in a cleared
// game: levels, EXP and stats of every character, their equipment, Action Trigger levels, items,
// Force Metals, weapons, sub weapons, sub tanks, zenny, Force Metal Energy and the Mechaniloids of the
// Deployment Center.
//
// The original game has no New Game+. After the ending, s_result counts the game as cleared
// (g_word21BC, the master work area's "games cleared" count, +0x15C), sets event flag 1926 the
// first time and offers the "clear data" save; loading it goes on in the final chapter at the base
// (g_scenario 10, entrance 0x21750), where the vending machines offer two more lines because the
// count is above 0. A new game clears the count (start_new_game).
//
// The source is a memory card save (save/cardA, read only, never written) with a games-cleared
// count above 0 and flag 1926 set: the game's own clear-data save (a save made in a New Game+ cycle
// before its ending has the count but not the flag and is not offered). The Extras tab's Start button asks for it on the
// title screen; the title then starts a new game exactly as its New Game does and, right after
// start_new_game set up the new game's data, the carried fields are copied from the save's master
// work area (apply). Story state (chapter, event flags, area, party, treasure, X's room, records)
// stays that of the new game, but for the flags that belong to a carried Mechaniloid or its parts. The
// games-cleared count is carried too, so the game's own count is the New Game+ cycle: a game with a count
// above 0 and flag 1926 off is cycle count + 1.
//
// What comes along is the player's choice (the first line of the Challenges window that opens before a
// New Game+ starts, challenge_select_manual.cpp; the last choice is kept in ngplus_carry and
// ngplus_custom): everything (the default), the levels only, or any of the groups of CarryGroup. The
// games-cleared count always comes along. A group that stays behind is the new game's own: without the
// equipment everybody starts with what the original game gives (keep_on_join adds it to the stock at the
// character's first join), without the levels every character starts at the original level.
//
// Characters who join later keep their carried data: pl_add (battle.cpp, hooks of
// work/tools/fixups.py, btl_ngplus_manual.cpp) sets a joining character up from the table of
// starting values; in a New Game+ cycle a character whose status block is already set up keeps
// it, as pl_add(19) / pl_add(17) / pl_add(33) keep a rejoining character's, and only takes its
// equipment from the stock again.
#pragma once

#include "common/types.h"

#include <string>
#include <vector>

namespace ngplus {

// The groups a New Game+ can take along (bits of the masks below, ngplus_custom's names).
enum CarryGroup : int {
    kCarryLevels,     // levels, EXP, stats (item boosts too), Action Trigger levels, the Hyper gauge's maximum
    kCarryEquipment,  // weapons, sub weapons, Force Metals (equipped and in stock), open Force Metal slots
    kCarryItems,      // items, sub tanks and their energy
    kCarryMoney,      // zenny, Force Metal Energy, the vending machine tokens
    kCarryLibrary,    // the Data library's records of weapons and Force Metals
    kCarryMechaniloids,  // the units of the Deployment Center, their parts, the places both came from (mechaniloids.h)
    kCarryGroups
};
constexpr u32 kCarryAll = (1u << kCarryGroups) - 1;
extern const char* const kCarryNames[kCarryGroups];  // ("levels" ...: settings.ini, the log)
// ngplus_carry: everything, the levels only, the groups of ngplus_custom.
enum CarryChoice : int { kCarryEverything, kCarryLevelsOnly, kCarryCustom, kCarryChoices };
// The groups of a choice (`custom`: the mask of kCarryCustom).
u32 carry_groups(int choice, u32 custom);
// The groups as text ("levels, items"; "everything", "nothing").
std::string carry_text(u32 groups);

// After the command line was read (test switches).
void init();
// Every frame (host_frame), between two game frames: the test switch, a start request timing out.
void frame();

// Hook in title_task (while the title waits or shows the Challenges window, quicksave::title_ready): a New Game+
// start was asked for and its source save is valid; the title then runs start_new_game, apply and goes on into the
// game as its New Game does.
bool title_start();
// Right after start_new_game: copies the carried fields of the source save onto the new game. True
// when the source save was made in a game with a cheat (achievements::save_loaded).
bool apply();

// pl_add (fixups.py hook): the character `id` joins; true when it keeps its set-up status block
// (a New Game+ cycle and the block holds that character's data). At the first join of a character whose
// equipment stayed behind it adds the starting equipment to the stock, where pl_add's end
// takes it from; a carried weapon that was sold meanwhile is replaced by the starting weapon.
bool keep_on_join(s32 id);
// The same question without the equipment's work: a character that keeps its block would join.
bool carries(s32 id);

// The characters' equipped Force Metals follow another table than the one they were put on with (the
// randomizer's Force Metal values: a New Game+ from a save with other ones, a boss rush): the maximum life
// energy is worked out again and the metals a character cannot bear any more go into the stock.
void fit_force_metals();
void fit_force_metals(s32 id);  // one character

// The running game's New Game+ cycle (2 or more), 0 for a first game or a cleared one.
int current_cycle();

// The Extras tab's New Game+ section (settings menu).
void draw_extras();

}  // namespace ngplus
