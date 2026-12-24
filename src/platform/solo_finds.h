// The finds of a Solo battles run with a chosen fighter (challenge.h finds_fighter): "Only <fighter>'s".
//
// The game's boxes, enemies and scripts give 49 things that only one character can equip: 47 main weapons, the
// sub weapons Heat Haze (Zero) and Energy Field (Cinnamon). In a run that finds only the fighter's, each of them
// that this fighter cannot use is something else, and it is the same something wherever it lies: find() is a fixed
// table (solo_finds.cpp), a row per thing and a column per fighter. So it needs no seed, a run code or a
// randomized game has the same finds for everyone who plays it, the choice can be changed at any time, and
// applying it twice changes nothing (what the table gives, the fighter can use). The randomizer never makes new
// things, it only deals out these ones, so the table fits every randomized game as well.
//
// What the table gives: the fighter's weapon of about the same place in the game (a box or boss of chapter n gives
// Mega Man X what the shops of chapter n + 1 sell, so the others get theirs of that row, in the later chapters
// the ones no shop sells); a character has 10 to 20 weapons, so where none is left, a sub weapon everyone can use
// of about the same price, and for the two bosses after the story and for a steal of 3 % a Force Metal. Green
// boxes hold those three kinds anyway, so the colours stay true. The starting weapons and Z Saber+ (the story gives
// it with Zero's return) are never given. docs/ARCHITECTURE.md has the numbers.
//
// Where it is applied:
// - the treasure boxes' tables in main.dol (refresh, undo; the same layer on top of the randomizer's tables as
//   solo_shop.h), so every page that reads them shows what is found, and make_itembox, which also builds the
//   Rare Item Storage Room's boxes out of script04's own records;
// - the drops and steals in the enemy table every battle loads (battle_data_loaded): the story bosses' and the
//   Analyzer's come from there;
// - the weapon the dead Mechaniloid of chapter 7 holds (gimmick.h gift_weapon, script07).
// Everything else that gives equipment gives none of the 49: the dispatches, the Force Metal Generator, the figure
// machines, the other gifts of the story, the characters' own equipment and New Game+. Force Metals and items
// stay: X Heart is the one Force Metal with an owner that is found, and nobody sells it.
#pragma once

#include "common/types.h"

#include <string>

namespace solo_finds {

// What a place gives that has this item code, in the game in play (the same code: it stays).
s32 find(s32 item);

// Puts the finds of the game in play into the boxes' tables, and into the boxes the area on screen has built
// (challenge.cpp: a new game, a loaded save, the rule switched off, the choice changed).
void refresh();
// Takes them out of the tables again: the tables as they were. True: there were any.
bool undo();
// set_arc, after randomizer::battle_data_loaded: the enemy table of battle/b_enc.arc is in g_enemyDat.
void battle_data_loaded();

// For the randomizer's spoiler log: a line for its head ("" unless the run has a chosen fighter) and the list of
// what is replaced by what ("" with everyone's). `name` gives an item code's name.
std::string head_line();
std::string spoiler(std::string (*name)(s32 item));

// --test-randomizer-codes (randomizer.cpp calls it for the original game and for randomized ones, with the enemy
// table a battle loads): "" or what is wrong. `enemies`: the table with its `count` entries.
std::string check(u8* enemies, s32 count);
// ... its result over all calls.
void check_table(std::string (*name)(s32 item));

}  // namespace solo_finds
