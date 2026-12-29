// Two options for the party, both off by default and neutral for badges and achievements: Spider stays
// after chapter 6 (spider_stays) and how many of the party fight (battle_fighters). Rows on the field
// menu's Extras page "More options" (menu/pause_ext_manual.cpp) and keys of settings.ini.
//
// The party is a list in the save data: 0x804A3294 its count, then the character ids in the order of
// the field menu's formation. The first three fight, the others are the reserves.
//
// Spider stays. The result screen of chapter 6 takes Spider out of the party (s_result: pl_del(2), which
// puts his equipment back into the stock) and says so. That stays as it is. His status block (level,
// EXP, stats) stays in the save data anyway, so with the option on he joins again with it as soon as
// Mega Man X walks freely in the field in chapter 7 or later, which also covers saves made long after
// chapter 6. He takes his equipment from the stock; when his weapon was sold meanwhile he takes his
// starting weapon, which cannot be sold. Switched off again in the running game (spider_switched) he
// leaves the same way the story takes him out. Off by itself changes nothing: a save that has him in
// its party (made with the option on, or on a console with a cheat code) keeps him, as in the original
// and in a version without the option.
//
// Fighters in battle. When a battle's party is built (make_battle_core and the retry after a defeat,
// right after b_player_layout) the count of the list is cut to the option's number, and the game's own
// checks do the rest: only those fight, share the EXP and show on the results screen, there is no
// Rotation and, below three, no Final Strike. The full list is back as soon as the battle hands over
// (battle_in_fin), before the story adds anybody; the results screen, which can still run then, sees
// the fighters only (PartyResults). A battle that ends any other way (the game is reset) gets the full
// list back between two frames. Event battles that put members in front themselves (Zero in battles 2
// and 73, Spider in battle 10) keep the game's lineup, and the boss rush ignores the option. A
// challenge run with the rule Solo battles (challenge.h) fights as at 1, whatever the option says.
//
// Solo battles with a chosen fighter (challenge::solo_fighter): that character is the whole party, in the menus, the
// shops, the battles and on the save screen, from the start of the new game: fighter_joins calls the game's pl_add, which gives them their own starting
// values and equipment, but with an EXP that fits the beginning (the story brings Axl at level 17, Marino
// at 15, Spider at 9): the first level, by the game's own growth, at which their normal attack does at
// least what that of Mega Man X does at level 1 to the first story enemy (143 of its 600 life energy). That
// is level 1 for Massimo and Axl, 2 for Spider and Marino, 4 for Cinnamon and 5 for Zero, the level he
// joins with in that same chapter; at level 1 a hit of Zero or Cinnamon would do 1 damage. What a New
// Game+ carried over stays as it is.
//
// The others, whom the story brings and takes away as always, are kept aside. The list in memory then has a
// count of 1, the fighter, the others in the story's order and the fighter's id up to the end: the game reads
// a party of one, and what copies the list with the work area (the battle's Retry) copies the others too.
// follow_rule brings the list into this form in the first frame in the game and back when the rule is switched
// off. Whoever goes aside puts sub weapons and Force Metals into the stock, where the fighter can use them; the
// weapon, which nobody else can wield, stays with them. The game's code that works on the story's party gets
// the whole list for the length of the call (WholeParty in btl_alone_manual.cpp: pl_add, pl_del, the lineup of
// an event battle, Cinnamon's recipes). Saves hold the whole list (whole_image), so another version, and the
// original game, load the full party.
//
// The pages that list the stock (the field menu's, and the shop's for selling) leave out what the fighter has no use
// for at all (his_lists_begin): what the others aside wear, and what only they can equip and no shop takes: their
// starting weapons, Heat Haze (Zero), X Heart (Mega Man X), Bluff (Spider), Massimo Plus and Fat Slicer (Marino).
// Nothing is taken away: the lists themselves, a save and every count keep them, and they are on the pages again once
// the rule is off. No shop takes a starting weapon in any game, since a character who comes back must always find one;
// that stays. What a shop does take stays in view.
//
// In the whole list pl_add does nothing for a member who is there already, so the story's own joining neither
// doubles nor resets the fighter, and pl_del leaves them in (keeps_member). Zero's return in chapter 5 brings
// equipment that is found nowhere else (weapon 51): it goes into the stock (rejoins).
//
// Three event battles have a lineup of their own; nothing in them asks who fights. 10 (Spider, X) and 73 (Zero)
// are fought alone: at the level of the chapter, with the weapons on sale and a few recoveries, each of the seven
// wins them with plain attacks. The boss of chapter 1 (2: Zero, X) is too much for one character at that point
// (docs/ARCHITECTURE.md has the measurements), so Zero stays beside the fighter there, unless he is the fighter: a
// guest who is in the list for that battle only and gets no EXP, also when he is the only one standing at its end.
// From his joining until the story takes him out again he keeps his sub weapons and Force Metals, as in the original;
// they go into the stock when he leaves (pl_del). If he has none at all (the New Game+ of a run in which he was aside)
// he is lent those he starts the story with, for the battle: they are in his status block only, never in the stock.
//
// Rule switched off: the whole list is back at once, the fighter is an ordinary member, and the story can take
// them out again.
#pragma once

#include "common/types.h"

namespace party_options {

// Every frame (host_frame), between two game frames: the list follows the rule Solo battles, Spider joins or
// leaves, a cut list left behind by a reset comes back.
void frame();

// The player changed spider_stays in the running game (the option's row): switched off, he leaves.
void spider_switched();
// Spider joins or leaves as soon as Mega Man X walks freely again (the option's row says so).
bool spider_pending();
// The option is off, but the loaded save has him in its party, where he stays (the row says so too).
bool spider_kept();

// ---- hooks in the game code (btl_party_manual.cpp; inert with the options at their defaults)

// pl_add: Spider joins again with the status block he has.
bool keep_on_join(s32 id);
// pl_del: the chosen fighter of a Solo battles run stays in the party.
bool keeps_member(s32 id);
// pl_add for a member who is in the list already: `code` as the story gives it (17: Zero's return, with equipment).
void rejoins(s32 code);
// pl_add, before pl_status_set works out the level: the chosen fighter starts with this EXP.
void joining(s32 id);
s32 fighter_start_exp(s32 id);
// A new game (game.cpp begin_new_game): the chosen fighter of a Solo battles run joins.
void fighter_joins();

// ---- the chosen fighter's run (btl_alone_manual.cpp; each does nothing in every other game)

// The chosen fighter while the others are aside, else -1.
s32 alone();
// The character is one of the story's party, in the list or aside.
bool belongs(s32 id);
// The whole list for the length of a call; false: it is there already, and whole_end is not to be called.
bool whole_begin();
void whole_end();
// A copy of the master work area that goes into a save: the whole list.
void whole_image(u8* master);
// set_load_data replaced the master work area.
void loaded();
// b_make_exp_haibun, who gets how much of a battle's EXP: the list without a guest, for the length of the call; at
// its end nobody but the fighter has a share.
bool only_fighter_begin();
void only_fighter_end();
// The pages that list weapons, sub weapons and Force Metals, for the length of the call: the lists without what the
// fighter has no use for, the rest in its order without gaps. What the page does to it (sorting, moving, equipping,
// selling) is taken over into the whole lists at the end. false: nothing to leave out (or the call is inside another
// one), and his_lists_end is not to be called.
bool his_lists_begin();
void his_lists_end();

// ---- how many of the party fight

// make_battle_core, battle_event_die: after b_player_layout built the party of `battle`.
void battle_party(s32 battle);
// battle_in_fin: the battle hands over to the field, a cut scene or the title.
void battle_over();
// battle_result, for the length of one call: the list holds the fighters only.
void results_begin();
void results_end();

// The party list holds the fighters only right now (nothing may save it).
bool list_cut();

}  // namespace party_options
