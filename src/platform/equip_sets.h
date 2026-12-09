// Equipment sets of the field menu's Extras book (menu/pause_ext_equip_manual.cpp): per character
// three sets of a weapon, two sub weapons and four Force Metals, kept with the saves of a game.
//
// The sets are the port's own data and never part of the memory card data: save/equipsets/saves.txt
// holds "<place> <FNV-1a 64 of the saved master work area> <sets>" per line for the places a game
// with sets saved to ("quick", "auto", "slot<N>", "card<N>": the places of save/randomizer/saves.txt). A save
// replaces its place's line; a save of a game without sets removes it, unless its bytes are those of
// a recorded save (a copy keeps that save's sets). Loading a save looks its bytes up: a record brings
// its sets back, no record gives none. The title and a new game start without sets. Nothing is
// written while there is nothing to change, so a game that never stores a set creates no file.
#pragma once

#include "common/types.h"

#include <string>

namespace equip_sets {

constexpr int kCharacters = 7;  // status ids 0 X ... 6 Axl
constexpr int kSlots = 3;       // sets per character
constexpr int kSubs = 2, kFms = 4;

struct Set {
    bool used = false;
    s16 weapon = -1;              // nambuki id
    s16 sub[kSubs] = {-1, -1};    // namsubw ids, -1 none (the X and Y sub weapons)
    s16 fm[kFms] = {-1, -1, -1, -1};  // namforce ids, -1 none
    bool operator==(const Set&) const = default;
};

// The set `slot` (0..2) of character `id` (0..6) in the game in play.
const Set& get(int id, int slot);
void put(int id, int slot, const Set& set);  // (an unused set clears the place)

// ---- hooks
void new_game();                // start_new_game (the title's New Game, New Game+), the debug stage select
void title();                   // the title task starts
void loaded(const u8* master);  // set_load_data: the master work area being loaded (0x1898 bytes)
// CARDWriteAsync: a write to a memory card file (the game's slots: "RockmanX CM", 0x2000 bytes at
// 0x4000 + slot * 0x2000, XOR 0x5A).
void card_written(const std::string& file, s32 offset, const void* data, s32 length);
// A slot of quicksave.cpp was written with this slot image (XOR 0x5A): its place ("quick", "auto",
// "slot1".."slot10": quicksave::place) and its name for the log.
void quick_saved(const std::string& place, const u8* image, const char* what);
// A slot of the Extras page "Save slots" was deleted: its place's line goes.
void save_deleted(const std::string& place);

// The sets as the file's text ("<id>.<slot>=<weapon>,<sub>,<sub>,<fm>,<fm>,<fm>,<fm>" joined by
// spaces; empty without sets), for the log.
std::string text();

}  // namespace equip_sets
