// The Mettaur dispatches of the running game (dispatch.cpp), shown in the settings menu's Game tab:
// the eight destinations of the dispatch center ("haken") with their state, the units sent and,
// for a dispatch on its way, the time left on the game's clock; and a short notice the moment a
// dispatch's time is over during play (dispatch_notify).
//
// Everything is read from the game's memory (the master work area, saved with the game), only while
// a game runs (the gamemain task), with the widths the game uses and checked for plausible values.
// Nothing is written and no game function is called, so the game runs exactly as without it. What
// the units bring back is decided by the game when they leave and stays hidden here.
#pragma once

namespace dispatch {

// Every game frame (host_frame): the notice when a dispatch's time runs out, and the test switch.
void frame();
// --test-dispatch: the settings menu's paused frames (pictures of the Game tab).
void test_paused_frame();

// The settings menu's Game tab and its Reset tab button.
void draw_tab();
void reset_settings();

}  // namespace dispatch
