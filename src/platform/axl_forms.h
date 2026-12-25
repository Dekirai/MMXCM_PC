// The forms of Axl's Action Trigger (DNA Change) in a Solo battles run with him as the chosen fighter: he can learn
// all of them boss by boss (challenge.h boss_forms), instead of having the first three from the start.
//
// The game keeps them as a bit each in the u16 at 0x804A3280. b_pl06_act_trg_lv_init sets the lowest three, because in
// the story Axl joins after their bosses; the other five come from b_pl06_act_trg_lv_check: when a battle is won it
// notes the form of a boss in 0x804A328E, and the results screen adds the note to the word and tells the player.
// The word's high byte is free. In such a run it says which forms of the low byte are still locked: a form counts
// when its low bit is set and its high bit is not. So the low byte is at any time what the original game would have,
// and Axl never has fewer than that anywhere the choice does not count: Solo battles switched off, a boss rush, a save
// without its record, an older version of the port, the original game.
//
// A locked form is learned as the game's own five: its boss is beaten, the form is noted, the next results screen (a
// battle may have none of its own) unlocks it with the game's own message. Event battle 88 goes on with the story when it
// is lost, and then too the form of a boss shuffled there is noted, as the original does: no other battle of the story has
// that boss, so the form would be lost for the rest of the run. Without any form the Action Trigger is not
// available: the navigator shows it grey and R gives the buzzer, as with too little Weapon Energy
// (battle/btl_axl_forms_manual.cpp).
#pragma once

#include "common/types.h"

#include <string>

namespace axl_forms {

constexpr int kForms = 8;

u32 locked();        // the forms he has to learn first, a bit each (0 in every other game)
int count();         // how many he has
bool none(s32 id);   // character `id` is Axl and has no form yet: no Action Trigger

// ---- hooks
void start();                        // a new game's party is complete (also New Game+): every form is locked
bool beaten(s32 enemy);              // b_pl06_act_trg_lv_check: enemy `enemy` is beaten; true: a locked form is noted
void learned(s32 id, u32 forms);     // the results screen gives character `id` these
void all();                          // from now on he has what the original game gives (challenge.cpp)

// --test-randomizer-codes, for the battles' records in memory (story bosses at their places, or shuffled): a whole
// playthrough's battles give every form once, and at any point the original's are there. "" or what is wrong.
std::string check();

}  // namespace axl_forms
