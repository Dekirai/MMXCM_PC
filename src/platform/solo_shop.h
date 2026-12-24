// The weapon shops of a Solo battles run with a chosen fighter (challenge.h solo_fighter).
//
// The game's weapon shops hold weapons for a character from the chapter in which the story brings
// them (0x80317300, row = chapter - 2: Spider from chapter 3, Massimo 4, Marino and Cinnamon 5, Zero
// and Axl 6), and none that is new for Spider after chapter 6, in which he dies. A run with a chosen
// fighter plays with that one from the first shop on, so its shops hold more:
//
// - weapons the game sells later (or never) are sold in the chapters before the fighter's first own
//   row, for about what Mega Man X's weapons cost there. Chosen by the damage of a normal attack
//   against the chapter's random enemies, compared with the fighter's starting weapon: X's shop
//   weapons are worth 1.1 to 1.4 times his X Buster in chapters 2 to 5, an elemental one more against
//   enemies that do not resist it.
// - Spider's four Aces and the Joker, which no shop sells and which are hardly stronger than his Kings,
//   are his weapons of chapters 6 to 10, one per chapter, with about the power X's weapons have there
//   (docs/ARCHITECTURE.md has the numbers), in the order in which the game itself gives them away: one
//   that a box, a drop or a theft brings earlier is no stronger than X's weapon of that chapter, or
//   hardly. The exception is the Joker: it also lies in the Rare Item Storage Room of chapter 4, at the
//   end of one way through its doors, and found there it has three times the power of X's weapons.
//   Every page reads the weapon table, so they all show the raised power.
//
// The rows change while the rule is on; switched off, the shops hold the original stock. The power and
// the prices stay for the rest of the run (challenge::chosen_fighter), so a weapon bought before stays
// what it was bought as. Everything comes on top of the randomizer's tables (stock first, power and
// price in proportion to its values) and is taken out before the randomizer reads or writes them.
// Nothing is written in any other game.
#pragma once

#include "common/types.h"

#include <string>

namespace solo_shop {

// Puts the additions of the game in play into the tables (challenge.cpp: a new game, a loaded save, the
// rule switched off), after taking out the ones of the game before.
void refresh();
// Takes them out: the tables as they were. True: there were any.
bool undo();
// The additions for the randomizer's spoiler log, with their prices and powers in the tables now; empty
// without any. `name` gives an item code's name.
std::string spoiler(std::string (*name)(s32 item));

}  // namespace solo_shop
