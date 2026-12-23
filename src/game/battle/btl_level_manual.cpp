// The level limit of a New Game+ (platform/level_limit.h) for everything of the game that reads the
// level table 0x803282D8 or shows a level: work/tools/fixups.py inserts the calls (its HOOKS list).
// With the limit at 99 every caller computes and draws what the original does. (At level 99 the
// original reads the next character's first step, 0 EXP, and divides by it: an empty EXP gauge on the
// results screen and in the field menu. pl_level_max and pl_exp_gauge give the same without.)
#include "game/battle/battle.h"

#include "platform/level_limit.h"

bool pl_level_max(s32 level) { return level_limit::reached(level); }
s16* pl_level_row(s32 id, s32 level) { return reinterpret_cast<s16*>(static_cast<uintptr_t>(level_limit::row(id, level))); }
s32 pl_exp_total(s32 id, s32 level) { return level_limit::exp_total(id, level); }
s32 pl_exp_to_next(s32 id, s32 level, s32 exp) { return level_limit::exp_to_next(id, level, exp); }
s32 pl_exp_gauge(s32 id, s32 level, s32 exp) { return level_limit::exp_gauge(id, level, exp); }
s32 pl_level_digits(s32 level) { return level > 99 ? 3 : 2; }
s32 pl_level_x(s32 level, s32 two, s32 three) { return level > 99 ? three : two; }
