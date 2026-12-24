// Difficulty and random encounter rate (settings.ini difficulty, enemy_hp, enemy_damage, exp, zenny,
// encounter_rate; the Gameplay tab's Difficulty section). The game code reads the percents through
// these functions: btl_difficulty_manual.cpp scales the enemies' life energy when they are set up,
// the damage the party takes and the EXP and zenny of the results screen; field.cpp check_encount
// scales the distances between two random encounter rolls. 100 is the original everywhere.
#pragma once

namespace difficulty {

enum Level { kEasy = 0, kNormal = 1, kHard = 2, kCustom = 3 };
enum Value { kEnemyHp = 0, kEnemyDamage = 1, kExp = 2, kZenny = 3 };

// The percent of `v` at difficulty `level` (the preset's, or the custom value for kCustom).
int percent(int level, Value v);
// The percent of `v` at the current difficulty (HostConfig::difficulty).
int percent(Value v);
// The fights themselves are the original ones: enemy life energy and damage at 100 (normal, or
// custom with both at 100). The boss rush keeps best times only then.
bool fights_original();
// The fights are not easier than the original ones: enemy life energy and damage at 100 or more
// (normal, hard, or custom with both at least 100). The feat achievements (a story boss without
// damage or in less than 90 seconds, the boss rush's) count only then.
bool fights_not_easier();
// The most EXP and zenny, in percent, that enemies with `life` and `damage` percent are worth: the higher of
// the two. More makes a challenge run easier (challenge.h).
int reward_limit(int life, int damage);
// "Easy", "Normal", "Hard", "Custom".
const char* level_name(int level);
// The ranges of the custom values (settings.ini clamps to them).
int min_percent(Value v);
int max_percent(Value v);

// --test-difficulty F:NAME[,...]: called once a frame by the host loop.
void test_frame(unsigned frame);

}  // namespace difficulty
