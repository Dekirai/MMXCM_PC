// Challenge runs: rules a playthrough is started with (the Challenges window after the title's New
// Game, game.cpp) or gets before its first boss (switch_on, below), each enforced by blocking an
// action the way the game itself blocks one (a greyed battle menu entry, the buzzer, the game's own
// "Cannot run from this battle"), never by a penalty afterwards (battle/btl_challenge_manual.cpp holds
// the game side; docs/ARCHITECTURE.md lists every enforcement point).
//
// The rules belong to the playthrough, never to the memory card data: save/challenges/saves.txt holds
// "<place> <FNV-1a 64 of the saved master work area> <rules> <broken> <marks>" (hex masks; more fields
// below) per line for
// the places a challenge run saved to ("quick", "auto", "slot<N>": the Extras page "Save slots",
// "card<N>": the places of save/randomizer/saves.txt), kept with the same hooks (a deleted save slot
// loses its line). A save replaces its place's line; a save of a
// game without rules removes it, unless its bytes are those of a recorded save (a copy). Loading a
// save looks its bytes up: a record brings its rules back, no record gives none. The title and a new
// game without a choice start without rules. A rule can be switched off during the run (the Extras
// page "Challenges"): it is then marked broken for this run and never comes back. Nothing is written
// while there is nothing to change, so a game without rules creates no file.
//
// A rule that is off can be switched on on that page until the boss of chapter 1 is beaten (open_for_rules), also in a
// game that has no rule yet and in chapter 1 of a New Game+. From then on it is a rule like any other: the same bit in the
// same records (v0.6.0 and older read it as one), the same price, the same badge. That badge says that the whole game was
// played by the rule, so what the save itself proves to be broken already is refused (not_added): the game counts the
// battles, the EXP gained in battles, the successful escapes and the purchases, all from 0 in every new game, New Game+
// included. It does not count items used in battle, Sub Tanks, Hyper Mode or battles with a Force Metal on: there the
// player's word counts, for the one chapter. A rule given up or lost in this run is refused as well.
// No Force Metals takes the ones that are worn off into the stock, as at the start of a New Game+; Ironman gets the run's id
// at that moment. What shapes a run from its first minute can only be chosen in the window: the chosen fighter of Solo
// battles with his finds and Axl's forms (added later it is the first of the formation) and True Ironman (the saves made
// before could not be locked). A save made before a rule was added has it off, and the page offers it there again.
//
// No Sub Tanks also puts something else into the boxes of Tank Energy and Tank Parts that are still closed
// (platform/tank_finds.h). The save records name the ones opened that way: " tank=" and a mask in hex at the end of the
// line, which v0.6.0 and older pass over, and forget when they write the file again (there the boxes are Tank boxes).
//
// Two rules fix a setting instead of blocking an action: Solo battles fights every battle as
// battle_fighters=1 does (its exceptions stay: party_options.h), No random battles walks as
// encounter_rate=0 does. The settings keep the player's values (battle_fighters() and
// encounter_rate() below give the ones in force); their rows on the Extras page "More options" and in
// F1 show the fixed value and cannot be changed meanwhile. Rule switched off: the settings count
// again, the fighters from the next battle, the encounters at once.
//
// Solo battles can name its fighter (solo_fighter): one of the seven characters instead of the first of
// the formation. That character is in the party from the start of the new game, stays when the story
// takes them out, fights every battle and is the only member: the others are kept aside until the rule is
// switched off (party_options.h). The choice is a sixth field of the save
// record, the character id + 1; a record without it (the first of the formation, every record of
// v0.3.0 and older) has five as before, and those versions ignore the sixth. The Solo battles badge is
// the same for all of them; a chosen character earns one of their own beside it. What the weapon shops
// hold for a chosen character: platform/solo_shop.h. Such a run also has the choice whose weapons are found
// (finds_fighter): everyone's, as in the original game, or only the ones this character can use, the others'
// being replaced (platform/solo_finds.h). The Challenges window chooses it, the field menu's page changes it at
// any time, and it costs no badge. It is the ninth field of the save record, 1 for only the character's (the
// seventh and eighth are 0 then in a run without Ironman); a record without it, every one of v0.5.0 and older,
// means everyone's. Those versions read the fields they know, so there the run finds everyone's weapons, and
// they forget the choice when they write the file again.
//
// With Axl as the chosen fighter there is one more choice, made in the Challenges window: the forms of his Action
// Trigger as in the original, three from the start, or none and boss by boss (boss_forms, platform/axl_forms.h).
// The field menu's page can only give it up, for the original's forms at once (all_forms); it costs no badge either.
// It is the tenth field of the save record, 1 for boss by boss (the ninth is 0 then in a run that finds everyone's
// weapons). A version that does not know it, or a save without its record, has the original's forms.
//
// Ironman: the first battle lost ends the rule (battle_lost, from the game's own defeat,
// battle_event_die; the one story battle that goes on after a defeat, event battle 88, never gets there).
// It is then broken like a rule switched off and marked as lost; that is the whole price: Retry, Load and the title
// work as after any defeat, and the text under Retry says what happened (battle/btl_ironman_manual.cpp; versions up
// to 0.6.0 refused Retry). The rules are no part of the work area that Retry puts back, so it cannot bring the rule
// back. The saves themselves stay as they are, but every record of the same run
// loses the rule with it, so an older save of the run does not bring it back: a run with Ironman gets an id
// at its start, the seventh field (hex) of its records, and an eighth, 1 once it is lost (the sixth is 0
// then without a chosen character). v0.4.0 and older read the first six fields: they load such a save
// with the rules they know, and forget the rest when they write the file again.
//
// True Ironman is the harder kind of that rule, chosen in the Challenges window as its third value (true_ironman):
// the first battle lost ends the whole run. The defeat offers neither Retry nor Load, and the saves of the run that
// still have the rule are locked (save_locked): they stay where they are, untouched, but nothing loads them any more,
// and the place is free to be saved over or deleted. Every way to a saved game asks: the memory card screen
// (memcard.cpp mc_selection), quicksave::request_load (keys, buttons, F1, the Extras page Save slots) and
// read_master (the boss rush), and New Game+ (new_game_plus.cpp). It is no rule of its own: the same bit, the same
// badge. The records have it as an eleventh field, 1 (the ninth and tenth are 0 then if they are not used); locked
// is a record with that field and the eighth. It is written at the first frame of the defeat, so closing the game
// there changes nothing. The rule switched off by the player ends it for the saves made from then on; the ending
// ends it for all of them (game_cleared), so a finished run is never locked, and a New Game+ is a run with an
// id of its own. v0.5.0 and older do not know the field: there such a save loads as one whose Ironman is lost, and
// they forget the lock when they write the file again.
//
// No EXP: a battle's EXP is 0 on the results screen (btl_difficulty_manual.cpp), the game's own case of a
// battle without EXP. Characters still join with the EXP the story gives them.
//
// Badges: one per rule, earned when the game is cleared (s_result counts the clear after the ending
// and the staff roll) by a run that still has that rule on (after the first boss a rule can only be switched off, so
// it was on since then at least), one for a clear with three or more rules on and one per chosen character of
// Solo battles. A run in which a cheat was on or used, or that was played with easier settings, earns none:
// it is marked (its records keep the mark, a fifth hex field). Easier (easier() below): enemy life energy or
// damage below 100, EXP or zenny above what such enemies are worth (difficulty::reward_limit: the higher of
// the two, so 400 % EXP goes with enemies of 400 % life energy; until v0.5.0 above 100), or random
// encounters below the original rate (encounter_rate; not while No random battles is on: a run without their
// EXP and zenny is the harder one, so the rule earns its badge and lets the others earn theirs, whatever
// the setting says meanwhile; the same goes for the EXP with No EXP).
//
// The settings count where they are used, not while they are set, so the order in which a player moves the
// sliders is no matter: the enemies' life energy when they are set up (enemy_set_up), the damage in every
// frame of the battle played after that (frame), EXP and zenny when the battle is won (battle_won), measured
// against the lowest life energy and damage of that battle. Values raised in F1 during a battle therefore do
// not make up for how it was fought so far. The encounter rate counts in every frame played, but not while the
// field menu is open. A run marked by v0.4.0 or v0.5.0, whose rule was stricter, stays marked. A New Game+
// whose source save was made in a game with a cheat (the achievements' save/cheat_saves.txt) is marked from
// its start.
// A boss rush has no rules (boss_rush_started; its way back to the title loads no game). Earned
// badges are global, with their date, in save/challenges/badges.json (written through a temporary
// file; a file that cannot be read is kept as badges.json.bad). v0.4.0 and older ignore the badges they
// do not know and drop them when one is earned there.
#pragma once

#include "common/types.h"

#include <string>

namespace challenge {

enum Rule : int {
    kNoBattleItems,  // the battle menu's Item, the Z shortcut's Item
    kNoSubTanks,     // the battle menu's Sub Tank, the Z shortcut's Sub Tank, the field menu's Sub Tank page; the boxes
    kNoHyperMode,    // the battle menu's Hyper Mode, the Z shortcut's Hyper Mode
    kNoEscape,       // the battle menu's Run, the Z shortcut's Run (the game's own "Cannot run")
    kNoShopping,     // a shop's Buy and the weapon trade-in
    kNoForceMetals,  // the field menu's Force Metal page puts none on; joining characters bring none
    kSoloBattles,    // one fighter, the first of the formation (party_options.cpp battle_party)
    kNoRandomBattles,  // no random encounter in the field (field.cpp check_encount)
    kIronman,        // a lost battle ends the rule (btl_ironman_manual.cpp), or the run (true_ironman)
    kNoExp,          // battles give no EXP (btl_difficulty_manual.cpp)
    kRules           // (the records hold the bits: a new rule goes at the end)
};
constexpr u32 kAllRules = (1u << kRules) - 1;

u32 rules();   // the rules of the game in play (bit per Rule)
u32 broken();  // the rules switched off during this run
bool blocks(Rule r);
// The game in play is a challenge run (rules, or rules switched off): the Extras page shows them.
bool active();
// Switches a rule of the game in play off for the rest of the run (it is marked broken).
void switch_off(Rule r);

// Rules can still be switched on in the game in play: the boss of chapter 1 is not beaten.
bool open_for_rules();
// Why a rule that is off cannot be switched on.
enum class NotAdded {
    kNo,            // it can be
    kGivenUp,       // it was switched off in this run
    kLost,          // ... or lost (Ironman)
    kTooLate,       // the first boss is beaten
    kRan,           // broken already, as the game's own counts say: an escape from a battle,
    kBought,        // ... a purchase,
    kRandomBattle,  // ... a random battle,
    kGainedExp,     // ... EXP from a battle
};
NotAdded not_added(Rule r);
// Switches it on for the rest of the run, if not_added allows it: Solo battles with the first of the formation, Ironman
// as Standard. The field menu is open (No Force Metals changes the party's equipment).
void switch_on(Rule r);

// The settings the rules fix, as they count in the game in play: battle_fighters (1 with Solo
// battles) and encounter_rate (0 with No random battles).
int battle_fighters();
int encounter_rate();
// Solo battles with a chosen character: who fights (0 X, 1 Zero, 2 Spider, 3 Massimo, 4 Marino,
// 5 Cinnamon, 6 Axl); -1: the first of the formation, or the rule is off.
constexpr int kFighters = 7;
constexpr int kAxl = 6;
int solo_fighter();
// The character this run was started with, also after the rule was switched off.
int chosen_fighter();
// The character whose weapons alone are found (solo_finds.h): solo_fighter() in a run that finds only his;
// -1: everyone's.
int finds_fighter();
// The run's choice itself, also after the rule was switched off (which brings back everyone's), and the field
// menu's change of it: from now on, in the boxes not opened yet and in the next battle.
bool own_finds();
void set_own_finds(bool own);
// Axl, the chosen fighter, learns the forms of his Action Trigger boss by boss (axl_forms.h), and the field menu's end
// of that, for the rest of the run: the original's forms at once. Solo battles switched off ends it too.
bool boss_forms();
void all_forms();
// Ironman was lost in a battle of this run (not switched off by the player).
bool ironman_lost();
// The defeat on screen is the one that ended Ironman (until the next one, the title, a load or a new game).
bool ironman_lost_now();
// Ironman is on in the game in play, and it is the kind whose defeat ends the run (True Ironman).
bool true_ironman();
// The defeat on screen ended the run (True Ironman): there is only the way back to the title.
bool run_over();
// The run of a save is over (True Ironman), so it must not be loaded: the save at `place` ("quick", "card1" ...)
// with the master work area whose fingerprint is `hash`; a slot (0..7) of the memory card file as it is on the disk.
u64 fingerprint(const u8* master);  // (0x1898 bytes, as set_load_data takes them)
bool save_locked(const std::string& place, u64 hash);
bool card_locked(int slot);
// "This run is over (True Ironman)." in the game's language and in English (F1, the log).
const char* run_over_text();
constexpr const char* kRunOverText = "This run is over (True Ironman).";

// The Challenges window's choice, taken by the next new game (new_game), then cleared. `fighter`:
// solo_fighter() of the run (-1 the first of the formation). `ownFinds`: only his weapons are found. `bossForms`:
// boss_forms(), only with Axl (kAxl). `trueIronman`: true_ironman(), only with that rule.
void choose(u32 rules, int fighter = -1, bool ownFinds = false, bool bossForms = false, bool trueIronman = false);

// What keeps the game in play from earning badges (bits, kept for the rest of the run).
enum Mark : u32 { kMarkCheat = 1, kMarkEasier = 2 };
u32 marks();
// Marks the game in play if it has rules (`why` for the log).
void mark(Mark m, const char* why);

// What makes settings too easy for the badges of a run with `rules` (the first that does): the enemies' life
// energy or damage, the EXP, the zenny, the random encounters.
enum class Easier { kNo, kFights, kExp, kZenny, kEncounters };
Easier easier(const int (&percent)[4], int encounterRate, u32 rules);  // (percent: by difficulty::Value)
// The current settings in the game in play: what they cost it once they count (above), kNo also when it has
// no badges to lose (no rules, or marked already). `added`: with these rules too (a question about switching one on).
Easier outlook(u32 added = 0);
// A battle of a run that can still earn badges is under way: the most EXP and zenny in percent that keep them
// when it is won; -1: no such battle.
int battle_limit();

// The badges: kRules (one per rule, in Rule order), the clear with three or more rules on, then one per
// character who fought a whole run alone (Solo battles with that chosen character).
constexpr int kBadgeThreeRules = kRules;
constexpr int kBadgeFighters = kBadgeThreeRules + 1;
constexpr int kBadges = kBadgeFighters + kFighters;
constexpr int kThreeRules = 3;
// When badge `b` was earned ("2026-12-09 19:40"), empty: not earned.
std::string badge_date(int b);
int badges_earned();
int fighter_badges_earned();  // of the seven characters

// ---- hooks
void frame();                   // host_frame: a cheat, the enemies' damage or the encounter rate mark the run
void enemy_set_up();            // difficulty_enemy_setup: an enemy of a battle got its life energy
void battle_won(int exp, int zenny);  // difficulty_results: a battle gives this much (before the options)
void game_cleared();            // s_result (gamemain.cpp): the clear of the final chapter is counted
void battle_lost();             // battle_event_die: the party fell in a battle (Ironman)
void new_game();                // start_new_game (the title's New Game, New Game+), the debug stage select
void title();                   // the title task starts
// set_load_data: the master work area being loaded (0x1898 bytes; the boss rush's way back to the
// title loads no game: no rules)
void loaded(const u8* master);
void boss_rush_started();  // bossrush::title_start, after set_load_data: a boss rush has no rules
// CARDWriteAsync: a write to a memory card file (the game's slots: "RockmanX CM", 0x2000 bytes at
// 0x4000 + slot * 0x2000, XOR 0x5A).
void card_written(const std::string& file, s32 offset, const void* data, s32 length);
// A slot of quicksave.cpp was written with this slot image (XOR 0x5A): its place ("quick", "auto",
// "slot1".."slot10": quicksave::place) and its name for the log.
void quick_saved(const std::string& place, const u8* image, const char* what);
// A slot of the Extras page "Save slots" was deleted: its place's line goes.
void save_deleted(const std::string& place);

// The rules as text for the log ("no-items no-escape"; "none"), with a chosen fighter behind Solo
// battles ("solo-battles=zero").
std::string text(u32 rules, int fighter = -1);

}  // namespace challenge
