// New Game+ (platform/new_game_plus.h) and Spider after chapter 6 (platform/party_options.h) in pl_add:
// work/tools/fixups.py inserts the call (its HOOKS
// list) at the start of pl_add. When it returns true, pl_add keeps the joining character's status
// block (no starting values from the table at 0x80327C38, no default equipment added, the Action
// Trigger level kept), the way pl_add(19), pl_add(17) and pl_add(33) keep a rejoining character's
// (pl_add(33), Zero's later return, is not hooked: it keeps a carried block by itself), and its end
// takes the block's equipment from the stock as always. Outside a New Game+ cycle (the games-cleared
// count 0, or flag 1926 set) it returns false before anything else, and pl_add runs as the original;
// the other caller is party_options.cpp, which adds Spider again with the block he left with.
#include "game/battle/battle.h"

#include "platform/new_game_plus.h"
#include "platform/party_options.h"

bool ngplus_keep_on_join(s32 id) { return party_options::keep_on_join(id) || ngplus::keep_on_join(id); }
