// The randomizer (platform/randomizer.h) in set_load_data: work/tools/fixups.py inserts the call (its
// HOOKS list) right after set_load_data copied the master work area of the save being loaded (the
// memory card's load, a quick load, the boss rush's start and return). A save a randomized game made
// brings its tables back; any other save gets the original tables. It only changes the treasure
// box, shop and price tables in main.dol's data, never the loaded data itself. The achievements'
// cheat lock looks the save up too (a save made in a game with a cheat marks the loaded game); it
// only reads.
#include "game/battle/battle.h"

#include "platform/achievements.h"
#include "platform/randomizer.h"

void randomizer_loaded(const u8* master) {
    randomizer::loaded(master);
    achievements::save_loaded(master, "the loaded save");
}
