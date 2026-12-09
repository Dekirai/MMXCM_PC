// Challenge runs: rules a playthrough is started with (the Challenges window after the title's New
// Game, game.cpp), each enforced by blocking an action the way the game itself blocks one (a greyed
// battle menu entry, the buzzer, the game's own "Cannot run from this battle"), never by a penalty
// afterwards (battle/btl_challenge_manual.cpp holds the game side; docs/ARCHITECTURE.md lists every
// enforcement point).
//
// The rules belong to the playthrough, never to the memory card data: save/challenges/saves.txt holds
// "<place> <FNV-1a 64 of the saved master work area> <rules> <broken>" (two hex masks) per line for
// the places a challenge run saved to ("quick", "auto", "card<N>": the places of
// save/randomizer/saves.txt), kept with the same hooks. A save replaces its place's line; a save of a
// game without rules removes it, unless its bytes are those of a recorded save (a copy). Loading a
// save looks its bytes up: a record brings its rules back, no record gives none. The title and a new
// game without a choice start without rules. A rule can be switched off during the run (the Extras
// page "Challenges"), never on: it is then marked broken for this run. Nothing is written while there
// is nothing to change, so a game without rules creates no file.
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

// ---- hooks
void new_game();                // start_new_game (the title's New Game, New Game+), the debug stage select
void title();                   // the title task starts
void loaded(const u8* master);  // set_load_data: the master work area being loaded (0x1898 bytes)
// CARDWriteAsync: a write to a memory card file (the game's slots: "RockmanX CM", 0x2000 bytes at
// 0x4000 + slot * 0x2000, XOR 0x5A).
void card_written(const std::string& file, s32 offset, const void* data, s32 length);
// The quick save slot `slot` (0 quick, 1 auto) was written with this slot image (XOR 0x5A).
void quick_saved(int slot, const u8* image);

// The rules as text for the log ("no-items no-escape"; "none").
std::string text(u32 rules);

}  // namespace challenge
