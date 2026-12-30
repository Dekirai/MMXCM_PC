// Stronger enemies in New Game+ (settings.ini ngplus_enemies: off, cycle, level; the line "Enemies" of
// the window that opens before a New Game+ starts, the Extras book's page "More options" and the Extras
// tab's New Game+ section). Only a running New Game+ game (ngplus::current_cycle() 2 or more) outside a
// boss rush has it; everywhere else, and with off, every enemy is the original one.
//
// An enemy is raised to a higher level when the battle sets it up (btl_ngplus_enemies_manual.cpp): its values
// grow as the values of the game's own enemies grow from its own level to the new one, so what makes it
// special beside others of its level stays, and it is never lowered. The highest level is the characters'
// own limit (level_limit::now(): 99, or 150 with ngplus_level_limit).
// - level: a regular enemy to 5 levels below the fighting party (its average), a boss to a third above it,
//   at most 15 levels (the distances of the original game's chapters);
// - cycle: by the cycle alone: cycle 2 brings the weakest enemies to level 40, the regular enemies of
//   the last chapter; 55, 70, 85 and in cycle 6 99 follow, with the limit at 150 also 115, 130 and 150 in
//   cycles 7 to 9. A stronger enemy is raised less (level = the root of own level squared + step
//   squared), so the order of the enemies stays; a boss is raised to at least 15 above the step. A party far
//   below the step (levels left behind at the start) limits it: up to level 20 to what "level" gives, then
//   to half a level more for each of its levels. A party far above the step (levels brought along) meets a
//   floor: a regular enemy is raised at least to 25 levels below the party, a boss to 10 below it. It counts
//   from a party 26 levels above the step on, so never up to party level 60. With two fighters the floor
//   is two thirds of the way from the original enemy level to that target, with one fighter half.
//   At the limit of 99 the cycle's own increase still counts in full.
// The curves are fits of the game's enemy table (docs/ARCHITECTURE.md): life energy, attack base damage
// and the damage that interrupts an enemy grow by a factor, power, armor and shield by an amount. Speed
// stays. A regular enemy's life energy is raised to at most 1.5 times the curve (what the toughest one of
// level 40 has). EXP and zenny grow by the factor of the life energy, so a fight pays per point of life energy
// what it did.
//
// Above level 99 the life energy grows at a quarter of the pace (ngplus_enemies.cpp).
//
// The level limit of 150 changes three more things; at 99 every value is that of the first version but for the
// floor above (--test-ngplus-enemies checks it):
// - by cycle, a regular enemy is raised at most to the party's own level (5 above what "level" gives): its
//   last chapters' groups are deadly for a party a few levels below them;
// - EXP grows as that of the game's own enemies does (level^2.10, above level 75 at a quarter of that
//   exponent), with three quarters on top from 20 levels on (less below), so that a party gains about 5 to 15
//   levels in the first cycles, up to 20 in later ones, and keeps up with the steps above;
// - fewer than three fighters meet enemies raised by fewer levels, two by two thirds and one by half: the
//   groups are made for three, and chapter 1 of a late cycle is played by one or two. Those give two thirds
//   and half of the EXP, which fewer characters share.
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

// What the raised level depends on beside the enemy.
struct Game {
    int cycle = 2;
    int party = 1;     // the average level of the characters who fight
    int fighters = 3;  // how many they are (1 to 3)
    int limit = 99;    // the level limit in force (level_limit::now(): 99 or 150)
};
// The running game's: those who fight are the first three of the party, or as few as Fighters in battle and
// the rule Solo battles leave.
Game game();

// The level enemy level `level` is raised to by `mode` (never below it, at most the limit).
int target_level(int mode, int level, bool boss, const Game& g);
// The values of enemy `id` grown along its curve from level `from` to level `to`; the level shown is
// raised by as many. Fights that count hits or run against a clock keep the life energy.
Stats grow(int id, const Stats& own, bool boss, int from, int to, const Game& g);
// Both together at the mode, cycle and party of the running game (own values with kOff).
Stats raised(int id, const Stats& own, bool boss);

// "off", "cycle", "level".
const char* mode_name(int mode);

// --test-ngplus-enemies FILE: the table of the raised values of every enemy at both level limits (party
// levels 10 to 99 and to 150, cycles 2 to 10) as text, with the checks (never below the original, monotone,
// never stronger against fewer fighters, within the limits, the values at the limit of 99 and those the floor
// of "cycle" does not reach unchanged, the floor itself).
void write_table(const char* path);

}  // namespace ngplus_enemies
