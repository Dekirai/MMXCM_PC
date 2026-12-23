// Stronger enemies in New Game+ (settings.ini ngplus_enemies: off, cycle, level; the line "Enemies" of
// the window that opens before a New Game+ starts, the Extras book's page "More options" and the Extras
// tab's New Game+ section). Only a running New Game+ game (ngplus::current_cycle() 2 or more) outside a
// boss rush has it; everywhere else, and with off, every enemy is the original one.
//
// An enemy is raised to a higher level when the battle sets it up (btl_ngplus_enemies_manual.cpp): its values
// grow as the values of the game's own enemies grow from its own level to the new one, so what makes it
// special beside others of its level stays, and it is never lowered.
// - level: a regular enemy to 5 levels below the fighting party (its average), a boss to a third above it,
//   at most 15 levels (the distances of the original game's chapters);
// - cycle: by the cycle alone: cycle 2 brings the weakest enemies to level 40, the regular enemies of
//   the last chapter; 55, 70, 85 and from cycle 6 on 99 follow. A stronger enemy is raised less (level =
//   the root of own level squared + step squared), so the order of the enemies stays; a boss is raised to
//   at least 15 above the step. A party far below the step (levels left behind at the start) limits it:
//   up to level 20 to what "level" gives, then to half a level more for each of its levels.
// The curves are fits of the game's enemy table (docs/ARCHITECTURE.md): life energy, attack base damage
// and the damage that interrupts an enemy grow by a factor, power, armor and shield by an amount. Speed
// stays. A regular enemy's life energy is raised to at most 1.5 times the curve (what the toughest one of
// level 40 has). EXP and zenny grow by the factor of the life energy, so a fight pays per point of life energy
// what it did.
#pragma once

#include "common/types.h"

namespace ngplus_enemies {

enum Mode : int { kOff, kCycle, kLevel, kModes };

// The values of an enemy's record the option changes (the battle unit's +324 and on).
struct Stats {
    s32 level = 0, exp = 0, life = 0, power = 0, armor = 0, shield = 0;
    s32 base = 0;   // the attack base damage (+392), added to a hit by the level difference
    s32 guard = 0;  // the damage in one turn that interrupts it (+412)
    s32 zenny = 0;
};

// A New Game+ game runs (the option has a meaning now), and the mode at work in it: kOff otherwise.
bool available();
int mode();
// The average level of the characters who fight (the first three of the party).
int party_level();

// The level enemy level `level` is raised to by `mode` (never below it, at most 99).
int target_level(int mode, int level, bool boss, int cycle, int party);
// The values of enemy `id` grown along its curve from level `from` to level `to`; the level shown is
// raised by as many. Fights that count hits or run against a clock keep the life energy.
Stats grow(int id, const Stats& own, bool boss, int from, int to);
// Both together at the mode, cycle and party of the running game (own values with kOff).
Stats raised(int id, const Stats& own, bool boss);

// "off", "cycle", "level".
const char* mode_name(int mode);

// --test-ngplus-enemies FILE: the table of the raised values of every enemy (party levels 10 to 99,
// cycles 2 to 6) as text, with the checks (never below the original, monotone, within the limits).
void write_table(const char* path);

}  // namespace ngplus_enemies
