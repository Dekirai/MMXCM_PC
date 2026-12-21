// port: every treasure chest and hidden item of the game, read from the game's own tables in main.dol
// (pickups.cpp). One list for the Extras page Checklist (menu/pause_ext_checklist_manual.cpp) and the
// achievements' statistics (platform/achievements.cpp), so both count the same.
#pragma once

#include "common/types.h"

#include <vector>

struct Pickup {
    s16 stage, area;
    s16 flag;     // the event flag set when it is taken
    bool hidden;  // kind 3: found with the GBA Treasure Radar
    u32 box;      // the box's 20 bytes in the table (the item at +12)
};

// In the order of the area table (stage, area, box). Built on first use, after main.dol was loaded.
const std::vector<Pickup>& pickups();
