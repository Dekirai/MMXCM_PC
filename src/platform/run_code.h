// Run codes: one code for everything a playthrough was started with, to share it: the randomizer (or none) with
// its seed and options, the rules of the Challenges window with Solo battles' fighter, whose weapons are found and
// Axl's forms, New Game or New Game+ with how strong its enemies are, the difficulty and the encounter rate.
//
// "MMXCMRUN1-" and 9 to 29 characters in groups of 5: the alphabet (but U for Q, which looks like a 0 in the
// game's font) and the loose reading of a randomizer code (randomizer.h), which goes on meaning the randomizer
// alone. The last three characters are the check: up to three wrong characters are always found, anything else is
// missed once in 32768 times. The layout is in run_code.cpp and docs/ARCHITECTURE.md; whatever this version would
// not write itself is refused ("newer").
//
// The code of the game in play tells how it started: a rule switched off or added later (challenge::switch_on),
// Ironman lost or another difficulty do not change it. A game has one if it is randomized or began with a rule.
// save/runs/saves.txt keeps it per save ("<place> <FNV-1a 64 of the saved master work area> <code>", the places and the hooks of
// save/randomizer/saves.txt); versions without run codes never touch that file. A save without a line there (made
// by such a version) gets its code from the randomizer's and the challenge run's records, which do not know the
// difficulty and the New Game+ choice: the code then says so instead of guessing them. A game without a code whose first
// rule was added later has a "-" there, so that nobody takes that rule for one it began with.
//
// The code chosen for the next new game is the setting run_code (F1's Paste and Use in the randomizer's section,
// settings.ini, --randomizer). It changes nothing by itself: the Challenges window opens with what it says
// (challenge_select_manual.cpp), and Start takes it, the difficulty as the settings themselves. It stays chosen,
// like the randomizer's seed, until it is removed there (X) or in F1. The setting takes a randomizer code as well.
#pragma once

#include "common/types.h"
#include "platform/randomizer.h"

#include <string>

namespace run_code {

// (kAnyGame: not known, a cleared save of a version without run codes; it goes with both, as a randomizer code)
enum Game : int { kNewGame, kNgPlus, kAnyGame };

struct Run {
    bool randomized = false;
    randomizer::Options options;  // (randomized: the seed is never 0)
    u32 rules = 0;                // challenge::Rule bits at the start
    int fighter = -1;             // Solo battles: the chosen character, -1 the first of the party
    bool ownFinds = false;        // ... and only his weapons are found (solo_finds.h)
    bool bossForms = false;       // ... and Axl learns his forms boss by boss (axl_forms.h)
    bool trueIronman = false;     // Ironman: a lost battle ends the run (challenge::true_ironman)
    int game = kNewGame;          // Game
    int enemies = -1;             // kNgPlus: its ngplus_enemies::Mode, -1: not known
    bool strength = false;        // the four percents and the encounter rate are known
    int percent[4] = {100, 100, 100, 100};  // difficulty::Value
    int encounterRate = 100;
};

enum class Problem {
    kNone,
    kNotACode,
    kMistyped,    // the check fails (a wrong, a missing or an extra character)
    kNewer,       // a newer version's code, or it holds what this version does not know
    kForNgPlus,   // the code of a New Game+, used for a New Game
    kForNewGame,  // the other way round
};
const char* problem_text(Problem p);  // (English: F1, the log)

std::string encode(const Run& r);
Problem decode(const std::string& text, Run& out);
bool is_run_code(const std::string& text);  // it starts like one (MMXCMRUN)
// What a run starts with, in one English line (F1, the spoiler log, the log).
std::string describe(const Run& r);

// ---- the code of the game in play
const std::string& active();  // empty: neither randomized nor started with a rule
std::string active_text();    // describe()

// ---- the code for the next new game (the setting run_code)
struct Choice {
    std::string code;            // as encode writes it, or the text itself if it is no code
    Run run;                     // (default unless problem is kNone)
    bool randomizerOnly = false;  // a randomizer code: it goes with New Game and New Game+
    Problem problem = Problem::kNone;
};
bool chosen();
Choice choice();             // whatever game it is for (none chosen: an empty code, the default Run)
Choice choice(bool ngPlus);  // for this kind of game: kForNgPlus, kForNewGame
Problem take(const std::string& text);  // the setting becomes this code; a text with a problem changes nothing
void drop();                            // no code
void test_switch(const std::string& text);  // --randomizer CODE
int level_of(const Run& r);  // the difficulty::Level with its four percents
// The settings already have the difficulty and the encounter rate of `r` (or it does not know them).
bool strength_set(const Run& r);
// The Challenges window's Start: the next new game is this one's (its randomizer), and its difficulty is set.
void accept(const Run& r);

// ---- hooks
void starting(bool ngPlus);  // begin_new_game (game.cpp), before start_new_game
void debug_start();          // the debug stage select: no window, a chosen code is taken as it is
// randomizer::new_game: an accepted code's randomizer instead of the settings'.
void next_randomizer(bool& randomized, randomizer::Options& o);
void new_game();                // after randomizer::new_game and challenge::new_game
void title();                   // the title task starts
void loaded(const u8* master);  // set_load_data, after randomizer::loaded and challenge::loaded
void boss_rush_started();
void card_written(const std::string& file, s32 offset, const void* data, s32 length);
void quick_saved(const std::string& place, const u8* image, const char* what);
void save_deleted(const std::string& place);

void test_codes();  // --test-randomizer-codes

}  // namespace run_code
