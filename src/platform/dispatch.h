// The Mettaur dispatches of the running game (dispatch.cpp), shown in the settings menu's Game tab
// and on the field menu's Extras page (game/menu/pause_ext_manual.cpp): the eight destinations of
// the dispatch center ("haken") with their state, the units sent and, for a dispatch on its way,
// the time left on the game's clock; and a short notice the moment a dispatch's time is over during
// play (dispatch_notify).
//
// Everything is read from the game's memory (the master work area, saved with the game), only while
// a game runs (the gamemain task), with the widths the game uses and checked for plausible values.
// Nothing is written and no game function is called, so the game runs exactly as without it, but for
// the player's "Return now" (recall). What the units bring back is decided by the game when they leave
// and stays hidden here.
#pragma once

#include "common/types.h"

#include <string>

namespace dispatch {

constexpr int kDestinations = 8;
constexpr int kSlots = 3;  // units per dispatch

enum class State {
    Locked,     // not open yet (the game's list leaves it out)
    Explored,   // nothing left to find: no need for further dispatches
    Available,  // units can be sent
    Away,       // units on their way, `left` frames of play time to go
    Over,       // on their way with no time left: back once the dispatch menu opens
    Returned,   // back, the results wait in the dispatch menu
    Invalid     // a value the game never stores (another program's or a cheat's)
};

struct Entry {
    State state = State::Invalid;
    u32 left = 0;   // frames of play time left (Away)
    u32 start = 0;  // the play time when the units left (Away, Over)
    s8 units[kSlots] = {-1, -1, -1};  // unit ids (Away, Over, Returned), -1 none
};

// The dispatches can be read: a game runs (not the title, not a boss rush, whose game state comes
// from a save and goes back afterwards).
bool readable();
// The game's play time in frames (60 a second), the clock of every dispatch.
s32 play_time();
// Destination d (0..7) as the game holds it at play time `now`.
Entry read(int d, s32 now);
// Units are on their way with time left, so recall() would do something.
bool any_away();
// "Return now": every dispatch on its way is over at once, so its units are back the next time the
// dispatch menu opens, with what the game decided when they left. A convenience, no cheat. Returns how
// many it was. Only between two frames while Mega Man X walks freely in the field, or from the field
// menu (the dispatch menu, which reads the records when it opens, is closed then).
int recall();
// Frames of the game's clock as h:mm:ss; roundUp: whole seconds rounded up (0:00:01 until the last
// frame, for a time left).
std::string clock_text(u32 frames, bool roundUp);

// Every game frame (host_frame): the notice when a dispatch's time runs out, and the test switch.
void frame();
// --test-dispatch: the settings menu's paused frames (pictures of the Game tab).
void test_paused_frame();

// The settings menu's Game tab and its Reset tab button.
void draw_tab();
void reset_settings();

}  // namespace dispatch
