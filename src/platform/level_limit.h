// The level limit of a New Game+ (settings.ini ngplus_level_limit: 99, the original's, or 150; the F1
// menu's Extras tab, New Game+). A running New Game+ game (ngplus::current_cycle() 2 or more) has the
// higher one and keeps it after its ending, where the strongest optional bosses wait, once a character is
// above level 99. A first game, also a cleared one, and the option at 99 play as the original.
//
// The game's level table (0x803282D8) has 99 steps of 20 bytes for each of the seven characters, one
// after the other: a step past the 99th is read from the next character's. So everything that reads the
// table takes its steps from here: the original row up to level 99, a computed one above it.
//
// The steps above level 99 are made of the character's own: power, armor and shield of the steps to
// levels 41..60 once more (so level 100 gives what level 50 gave, 110 what 60 gave, 111 what 41 gave ...);
// life energy of the steps to levels 51..70; speed and the Force Metal erosion borne of the steps to
// levels 80..99, the game's slow end. So a level is about as noticeable as in the middle of the game, the
// characters keep what sets them apart, and at 150 everybody stays below the game's limits (life 9999,
// power, armor and shield 999, speed 200).
//
// Each costs 65,535 EXP, what every step of the original costs from level 50 on. It is meant for the
// stronger enemies of a New Game+ (ngplus_enemies.h), whose EXP grows with their level: about 15 to
// 20 random battles a level from cycle 5 on. The original's enemies give a level in about 200 battles.
//
// The limit only ends the gaining: a character above it (the option switched off later, a cleared game)
// keeps level, EXP and stats. EXP goes on counting at the limit, as in the original at 99, so with a
// higher limit the next battle won (or pl_add, when the character joins) gives the levels it is worth, all
// at once.
#pragma once

#include "common/types.h"

namespace level_limit {

constexpr s32 kOriginal = 99, kRaised = 150;

// The limit in force now: kRaised with the option in a running New Game+ or in a cleared one with a
// character above level 99, else kOriginal.
s32 now();
// The option has a meaning in this game: a running New Game+, or a cleared one with a character above
// level 99 (the Extras book lists it only then).
bool available();
// Nothing more to gain at `level`.
bool reached(s32 level);

// The step from `level` to the next one as the game's table has it: u32 EXP of the step, then s16 gains
// (index 2 life energy, 4 power, 5 armor, 6 shield, 7 speed, 9 the erosion borne). The address of the
// table's row up to level 98, of a computed one above; read field by field (mem<>: the table is
// big-endian). A level outside 0..149 gives the nearest step.
u32 row(s32 id, s32 level);
// The EXP at which character `id` reaches `level` (0..150).
s32 exp_total(s32 id, s32 level);
// The EXP missing to the next level: 0 at the limit, never negative.
s32 exp_to_next(s32 id, s32 level, s32 exp);
// The length of the EXP gauge (0..160): empty at the limit.
s32 exp_gauge(s32 id, s32 level, s32 exp);

// --test-level-table FILE: the steps, EXP and stats of every character at levels 1 to 150 as text, with
// the checks (the original rows untouched, within the limits, the level-up loop and single level-ups
// agree, damaged levels). The master work area is put back afterwards.
void write_table(const char* path);

}  // namespace level_limit
