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
// chapter 6. He takes his equipment from the stock; when his weapon was sold meanwhile he gets his
// starting weapon. With the option off he leaves again the same way the story takes him out. The rule
// only looks at the option and the game's state, never at how a save was made, so every save loads
// with the option on or off (and in a version without it, where he simply stays in the list).
//
// Fighters in battle. When a battle's party is built (make_battle_core and the retry after a defeat,
// right after b_player_layout) the count of the list is cut to the option's number, and the game's own
// checks do the rest: only those fight, share the EXP and show on the results screen, there is no
// Rotation and, below three, no Final Strike. The full list is back as soon as the battle hands over
// (battle_in_fin), before the story adds anybody; the results screen, which can still run then, sees
// the fighters only (PartyResults). A battle that ends any other way (the game is reset) gets the full
// list back between two frames. Event battles that put members in front themselves (Zero in battles 2
// and 73, Spider in battle 10) keep the game's lineup, and the boss rush ignores the option.
#pragma once

#include "common/types.h"

namespace party_options {

// Every frame (host_frame), between two game frames: Spider joins or leaves, a cut list left behind
// by a reset comes back.
void frame();

// Spider joins or leaves as soon as Mega Man X walks freely again (the option's row says so).
bool spider_pending();

// ---- hooks in the game code (btl_party_manual.cpp; inert with the options at their defaults)

// pl_add: Spider joins again with the status block he has.
bool keep_on_join(s32 id);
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
