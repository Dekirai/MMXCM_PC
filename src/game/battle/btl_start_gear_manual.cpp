// The randomizer's starting equipment (platform/randomizer.h, option randomizer_start_equipment) in pl_add:
// work/tools/fixups.py inserts the call (its HOOKS list, applied only where this file exists) after the
// joining character's equipment was put into the stock and before pl_add takes it from there. The equipment itself
// comes from the starting status blocks (0x80327C38, 0x80328204), which the randomizer changes in memory; here
// the original things that exist nowhere else in the game come into the stock. With or without the option,
// check for a weapon sold in the meantime, before pl_add takes the equipped copy from the stock.
#include "game/battle/battle_manual.h"
#include "platform/randomizer.h"

void randomizer_on_join(s32 who) { randomizer::joined(who); }
