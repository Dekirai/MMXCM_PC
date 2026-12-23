// Solo battles with a chosen fighter (platform/party_options.h) in the translated code:
// work/tools/fixups.py inserts both calls (its HOOKS list). At the start of pl_del, party_keeps_member
// returns true when the character the story takes out of the party stays in it: they are the fighter of
// the run. pl_add does nothing for a character who is in the party already; there, party_rejoins gives
// such a fighter the equipment of Zero's return. In every other game the first returns false before
// anything else and the second does nothing: pl_del and pl_add run as the original.
#include "game/battle/battle.h"

#include "platform/party_options.h"

bool party_keeps_member(s32 id) { return party_options::keeps_member(id); }
void party_rejoins(s32 code) { party_options::rejoins(code); }
