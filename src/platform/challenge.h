// Challenge runs: rules a playthrough is started with (the Challenges window after the title's New
// Game, game.cpp), each enforced by blocking an action the way the game itself blocks one (a greyed
// battle menu entry, the buzzer, the game's own "Cannot run from this battle"), never by a penalty
// afterwards (battle/btl_challenge_manual.cpp holds the game side; docs/ARCHITECTURE.md lists every
// enforcement point).
//
// The rules belong to the playthrough, never to the memory card data: save/challenges/saves.txt holds
// "<place> <FNV-1a 64 of the saved master work area> <rules> <broken> <marks>" (hex masks) per line for
// the places a challenge run saved to ("quick", "auto", "slot<N>": the Extras page "Save slots",
// "card<N>": the places of save/randomizer/saves.txt), kept with the same hooks (a deleted save slot
// loses its line). A save replaces its place's line; a save of a
// game without rules removes it, unless its bytes are those of a recorded save (a copy). Loading a
// save looks its bytes up: a record brings its rules back, no record gives none. The title and a new
// game without a choice start without rules. A rule can be switched off during the run (the Extras
// page "Challenges"), never on: it is then marked broken for this run. Nothing is written while there
// is nothing to change, so a game without rules creates no file.
//
// Badges: one per rule, earned when the game is cleared (s_result counts the clear after the ending
// and the staff roll) by a run that still has that rule on (a rule can only ever be switched off, so
// it was on from the start), and one for a clear with three or more rules on. A run in which a cheat
// was on or used, or the settings were easier than Normal at any time, earns none: frame() marks the
// run (its records keep the mark, a fifth hex field). Easier than Normal: enemy life energy or damage
// below 100 (difficulty::fights_not_easier, the rule of the boss achievements), EXP or zenny above
// 100, or random encounters below the original rate (encounter_rate). A New Game+ whose source save
// was made in a game with a cheat (the achievements' save/cheat_saves.txt) is marked from its start.
// A boss rush has no rules (boss_rush_started; its way back to the title loads no game). Earned
// badges are global, with their date, in save/challenges/badges.json (written through a temporary
// file; a file that cannot be read is kept as badges.json.bad).
#pragma once

#include "common/types.h"

#include <string>

namespace challenge {

enum Rule : int {
    kNoBattleItems,  // the battle menu's Item, the Z shortcut's Item
    kNoSubTanks,     // the battle menu's Sub Tank, the Z shortcut's Sub Tank, the field menu's Sub Tank page
    kNoHyperMode,    // the battle menu's Hyper Mode, the Z shortcut's Hyper Mode
    kNoEscape,       // the battle menu's Run, the Z shortcut's Run (the game's own "Cannot run")
    kNoShopping,     // a shop's Buy and the weapon trade-in
    kNoForceMetals,  // the field menu's Force Metal page puts none on; joining characters bring none
    kRules
};
constexpr u32 kAllRules = (1u << kRules) - 1;

u32 rules();   // the rules of the game in play (bit per Rule)
u32 broken();  // the rules switched off during this run
bool blocks(Rule r);
// The game in play is a challenge run (rules, or rules switched off): the Extras page is listed.
bool active();
// Switches a rule of the game in play off for the rest of the run (it is marked broken).
void switch_off(Rule r);

// The Challenges window's choice, taken by the next new game (new_game), then cleared.
void choose(u32 rules);

// What keeps the game in play from earning badges (bits, kept for the rest of the run).
enum Mark : u32 { kMarkCheat = 1, kMarkEasier = 2 };
u32 marks();
// Marks the game in play if it has rules (`why` for the log).
void mark(Mark m, const char* why);

// The badges: kRules (one per rule, in Rule order), then the clear with three or more rules on.
constexpr int kBadgeThreeRules = kRules;
constexpr int kBadges = kRules + 1;
constexpr int kThreeRules = 3;
// When badge `b` was earned ("2026-12-09 19:40"), empty: not earned.
std::string badge_date(int b);
int badges_earned();

// ---- hooks
void frame();                   // host_frame: a cheat or easier fights mark the run
void game_cleared();            // s_result (gamemain.cpp): the clear of the final chapter is counted
void new_game();                // start_new_game (the title's New Game, New Game+), the debug stage select
void title();                   // the title task starts
// set_load_data: the master work area being loaded (0x1898 bytes; the boss rush's way back to the
// title loads no game: no rules)
void loaded(const u8* master);
void boss_rush_started();  // bossrush::title_start, after set_load_data: a boss rush has no rules
// CARDWriteAsync: a write to a memory card file (the game's slots: "RockmanX CM", 0x2000 bytes at
// 0x4000 + slot * 0x2000, XOR 0x5A).
void card_written(const std::string& file, s32 offset, const void* data, s32 length);
// A slot of quicksave.cpp was written with this slot image (XOR 0x5A): its place ("quick", "auto",
// "slot1".."slot10": quicksave::place) and its name for the log.
void quick_saved(const std::string& place, const u8* image, const char* what);
// A slot of the Extras page "Save slots" was deleted: its place's line goes.
void save_deleted(const std::string& place);

// The rules as text for the log ("no-items no-escape"; "none").
std::string text(u32 rules);

}  // namespace challenge
