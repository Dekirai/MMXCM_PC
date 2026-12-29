// What the boxes of Tank Energy and Tank Parts hold in a run with the challenge rule No Sub Tanks (challenge.h).
//
// The game has 54 such boxes, 41 yellow ones (Tank Energy) and 13 pink ones (Tank Parts), all in the chapters 1 to
// 10. (One of the pink ones is in the Rare Item Storage Room of chapter 4, behind the last door: script04 writes that
// room's boxes whenever X enters, so no list of the game's boxes has it, and the randomizer leaves it alone.) While
// the rule is on nobody can use what they hold, so each of them that is still closed holds something from the blue
// boxes instead: an item, Force Metal Energy or zenny out of a blue box of the same chapter of the original game
// (never one of the three dearest items: Backup, Gain Hyper, Build Hyper; no Figure Token either, the game's records
// count those), and is blue. What another rule of the run makes useless is left out as well: zenny without shops,
// Force Metal Energy without Force Metals, items for battles only without items in battle.
//
// The contents of a chapter are shuffled and dealt out to its boxes, by the randomizer's seed (0 in a game that is not
// randomized) and by the rules of the run, given up or not. So they are the same after every load, for everybody who
// plays the same run code, and whatever was opened already. Rules can be added until the boss of chapter 1 is beaten
// (challenge::switch_on), so the boxes of chapter 1 hold only what no rule makes useless: what is opened there stays what
// it was, and the other chapters' boxes are dealt anew for the rules with the new one. In a randomized game it goes by
// where the shuffle put the Tank Energy and Tank Parts. There the new color depends on the randomizer's option: blue
// where the color tells what is inside, but the place's own when it tells nothing (the storage room's box is blue there too: it is not shuffled).
//
// Only closed boxes change. A box opened before (a save of v0.6.0 or older) stays what it was; one opened while the
// rule was on stays what the player got, also after the rule was switched off, which turns the closed ones back into
// Tank boxes. The run's save records keep which ones those are (opened, challenge.cpp). The flags are the boxes' own,
// so the checklist, the game's records and every count of boxes stay as they are. Nothing in the story or the
// achievements needs a Sub Tank; two Force Metal recipes do (Auto Recover, Auto Sub Tank: 600 and 800 stored energy).
//
// It lies on top of the randomizer's tables, like solo_finds.h (which changes other boxes): the kind (+0) and the item
// (+12) of the boxes' records in main.dol's data, and of the boxes the area on screen has built.
#pragma once

#include "common/types.h"

#include <string>

namespace tank_finds {

// The blue boxes of the original game (randomizer.cpp read_originals, before any table is changed).
void read_originals();

// A new game or a loaded save is in play: puts its finds into the boxes' tables. `opened`: which of its boxes were
// opened with something else in them (a bit each, in the order of pickups(); 0 in a new game).
void start(u64 opened);
// A box with this record (its address) is about to be built (gimmick.cpp make_itembox): the storage room's, which
// script04 has just written, gets its find.
void room_box(u32 box);
// The rule was switched off (challenge.cpp): the closed boxes hold Tank Energy and Tank Parts again. Or it was switched
// on, or beside it one that makes things useless: the closed boxes hold what the rules give now.
void refresh();
// Takes the finds out of the tables again and forgets the game's boxes: the tables as they were.
void undo();

// Those bits as they are now, for the save's record.
u64 opened();
// How many boxes of Tank Parts were opened with something else in them.
int parts_gone();

// What the box with this record (its address) holds, and its color: `item` and `kind` if it is none of them.
s32 item_in(u32 box, s32 item);
s32 kind_of(u32 box, s32 kind);

// For the randomizer's spoiler log: a line for its head and the list of the boxes (`roomOnly`: the storage room's
// alone, for a log that lists the others already); "" when nothing is changed.
std::string head_line();
std::string spoiler(std::string (*name)(s32 item), bool roomOnly);

// --test-randomizer-codes (randomizer.cpp calls it for the original game and for randomized ones): "" or what is wrong.
std::string check();
// ... its result over all calls.
void check_result();

}  // namespace tank_finds
