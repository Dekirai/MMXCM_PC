// The randomizer's option "Story bosses" (randomizer_bosses, experimental): 15 of the 18 story boss fights
// change places. randomizer.cpp draws the order from the seed (draw), writes it for the games that have it and
// puts the originals back for every other one (write); this file knows the bosses, the rule and what of an event
// battle belongs to the boss and what to the place in the story.
//
// A boss brings his song, warning voice, helpers, reactions and attacks. The place keeps its arena, lineup, first
// camera, what follows the fight (a defeat too), and its strength: the boss fights with the level, life energy,
// power, armor, shield, speed and base damage of the one he replaces and pays that one's EXP, zenny, Force Metal
// Energy, drops and steals. The original fights at the places 3 and 74 pay nothing and end without results; another
// boss pays there too. docs/ARCHITECTURE.md, "Shuffled story bosses": how this was found and measured.
//
// The scenes before and after a fight are demos with the original boss's model and stay as they are.
// Not part of it: battles 82 (Botos' three hits), 104 (cannot be won) and 105 (the last one), the rematches
// 98 to 102 and the secret boss 103.
#pragma once

#include "common/types.h"

#include <array>
#include <functional>
#include <string>

namespace story_bosses {

constexpr int kPlaces = 15;                // in the order of the story
using Order = std::array<u8, kPlaces>;     // per place: whose boss fights there (a place's number)

extern const Order kOriginal;
int battle(int place);                     // the event battle
int chapter(int place);
std::string name(int place);               // "Dr. Psyche / Mad Nautilus", "Shadow (first fight)": the original boss there

// Who may fight where: any boss who suits a place well enough (nobody at his own, some fights two to three times as
// hard), or only those whose fight there was measured to be about as hard as the original one, or easier (there
// Epsilon and Redips always stay at their own place).
enum class Rule { kShuffled = 1, kSimilar = 2 };  // (randomizer::StoryBosses)
// The order of a seed; `below(n)` gives a random number 0..n-1. Codes are shared: the same numbers must give the
// same order for ever, with either rule.
Order draw(Rule rule, const std::function<u32(u32)>& below);
u64 orders();  // how many orders kSimilar has (below 2^32: draw takes one number of them)
// How much of the place's life energy the boss has there, in percent: 100 for most, less for one who takes longer.
int life_percent(Rule rule, int place, int boss);
// Why `order` breaks the rule; empty when it does not (the self-test).
std::string broken_rule(Rule rule, const Order& order);

// main.dol is loaded and no game ran yet: keeps a copy of the disc's records.
void read();
// Writes the battles' records for `order`; kOriginal puts the disc's back.
void write(Rule rule, const Order& order);
// The self-test: why the records in memory are not those of `order`, empty when they are.
std::string check_records(const Order& order);

// The boss of event battle `battle` in the original game (an enemy), -1 for a battle that never changes: for
// names that mean the place in the story, whoever fights there in the game in play.
int original_boss(int battle);
// The song of event battle `battle` in the original game, whoever fights there in the game in play.
int original_song(int battle);
// Whoever fights event battle `battle` in the game in play has less life energy than the original boss there
// (life_percent): such a fight does not count for the achievements' feats.
bool weakened(int battle);
// The place whose original boss enemy `enemy` is (in one of his forms), -1 for every other enemy.
int place_of(int enemy);

// ---- hooks of the battle
// b_enemy_add and em24_skill185 (ngplus_enemy_setup, before a New Game+ raises the values): the enemy's record
// was copied into `unit`; a boss at another place gets that place's values.
void enemy_setup(u32 unit);
// The level enemy `enemy` has in the running battle before a New Game+ raises it; `own` is the disc's.
int level(int enemy, int own);
// b_sub_damage_calc: the amount of a sub weapon attack of unit `attacker` on unit `target` (`effect`: the attack's
// flags), fitted to the place.
s32 sub_weapon_amount(s32 attacker, s32 target, u32 effect, s32 amount);
// get_bonus_exp (the results of a boss battle): 10 of the points for the EXP bonus are for a hit on a weak point (150 % or
// more by element or kind of attack). True: another boss fights here who has none, but the place's own one has one. The
// points belong to the place like the EXP, so they count as reached.
bool weak_point_given();
// The same bonus: only for a moved boss, allow one extra turn per eight for each missing fighter.
s32 bonus_turns(s32 turns);
// b_pl06_act_trg_lv_check, for every enemy of a battle that is won: Axl learns the forms of Mach Jentra and Incentas.
// True: one of them fell before Axl joined, and the form is his already (the game forgets it when he joins).
bool early_form(int enemy);
// Its self-test, for the records in memory (without shuffled bosses the game does what it always did): what is
// wrong, empty when nothing is.
std::string check_early_forms();
// Between two frames: the end of Spider's fight at another place.
void frame();

}  // namespace story_bosses
