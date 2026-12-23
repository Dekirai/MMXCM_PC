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
// Solo battles with a chosen fighter (challenge::solo_fighter). The character is in the party from the
// start of the new game: fighter_joins calls the game's pl_add, which gives them their own starting
// values and equipment, but with an EXP that fits the beginning (the story brings Axl at level 17, Marino
// at 15, Spider at 9): the first level, by the game's own growth, at which their normal attack does at
// least what that of Mega Man X does at level 1 to the first story enemy (143 of its 600 life energy). That
// is level 1 for Massimo and Axl, 2 for Spider and Marino, 4 for Cinnamon and 5 for Zero, the level he
// joins with in that same chapter; at level 1 a hit of Zero or Cinnamon would do 1 damage. What a New
// Game+ carried over stays as it is.
//
// They stay in the list for the whole run: pl_add does nothing for a member who is there already, so the
// story's own joining neither doubles nor resets them, and pl_del leaves them in (keeps_member). Zero's
// return in chapter 5 brings equipment that is found nowhere else (weapon 51): it goes into the stock
// (rejoins). In a battle the list is that one character, wherever the formation has them. In the three
// event battles with a lineup of their own the story's partner (Zero, Spider) fights beside them, and they
// take the place of Mega Man X (nothing in those battles asks who fights). After the battle the whole list
// is back. Rule switched off: the character stays in the party as an ordinary member, and the story can
// take them out again.
#pragma once

#include "common/types.h"

namespace party_options {

// Every frame (host_frame), between two game frames: Spider joins or leaves, a cut list left behind
// by a reset comes back.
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
