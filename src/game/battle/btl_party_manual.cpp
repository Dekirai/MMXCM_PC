// The party options (platform/party_options.h: Spider after chapter 6, how many of the party fight) in
// the translated code: work/tools/fixups.py inserts the calls (its HOOKS list). make_battle_core and
// battle_event_die (the retry after a defeat) hand over the battle whose party b_player_layout just
// built, battle_in_fin says that the battle hands over to the next mode, and battle_result, which can
// still run then, works on the fighters only. With the options at their defaults every call returns
// before it does anything. (Spider's way back into the party is a call of pl_add: btl_ngplus_manual.cpp.)
#include "game/battle/battle.h"

#include "platform/party_options.h"

void party_battle_built(s32 battle) { party_options::battle_party(battle); }
void party_battle_over() { party_options::battle_over(); }
PartyResults::PartyResults() { party_options::results_begin(); }
PartyResults::~PartyResults() { party_options::results_end(); }
