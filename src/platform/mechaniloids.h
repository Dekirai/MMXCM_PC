// The Mechaniloids of the Deployment Center (the game's "metto"): 24 units, three of them there from the start, the
// others standing in the field, and the eight parts some of them need before they move. One table of what belongs
// together (mechaniloids.cpp), for the cheat "All Mechaniloids" and for the group "Mechaniloids" of a New Game+.
//
// A unit is owned when its record says so (set_metto, called by the talk in the field); an event flag of its own takes
// it out of the field. A part is a key item (an event flag); the box, the person or the thing on the ground that gives
// it has another one. Unit, part and place go together here, so that nobody finds a unit twice or a part that starts
// nothing any more.
#pragma once

#include "common/types.h"

namespace mechaniloids {

constexpr int kUnits = 24;

// The units the running game owns (also the ones on a deployment).
int owned();

// The cheat: every unit the game does not own yet joins with the values it has when found; the owned ones keep their
// level and their deployment. All parts are used up and their places empty, also in the area on screen. Only between
// two frames while Mega Man X walks freely in the field. Returns how many units it was.
int give_all();

// New Game+: the units of the source save (`master`: its master work area) with their levels, the parts in the bag and
// the empty places, onto the new game that was just set up. Units on a deployment are home again; the units the source
// never found stand in the field as ever. Returns how many units came along (without the three of a new game).
int carry(const u8* master);

// Whether `flag` is that of a place that gives a part: both of the above set it for a player who was never there.
bool part_place(s16 flag);

}  // namespace mechaniloids
