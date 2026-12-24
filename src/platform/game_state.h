// What the running game shows, read from game memory for the host's options (battle_speed,
// frame_interpolation_timed_inputs) and the Game tab (dispatch.h). Only reads: no game function is called and nothing is
// written, so the game runs as without it.
#pragma once

namespace game_state {

enum class Battle {
    None,      // no battle on screen
    OnScreen,  // a battle is on screen
    // ... and the player's timing counts: an Action Trigger (the acting character's
    // pl00_act_trg..pl09_act_trg task: its press windows, gauges and roulettes count frames) or a
    // Final Strike (the b_final_strike task: the frames left for the attack presses) reads the
    // player's presses, as input_phase, or is about to: the last half second before them counts too
    // (the "Go" of the mini games, the end of the camera's move), and the Final Strike's question with
    // its 3 seconds to choose and accept. Not the rest of the intro and not the attack after the presses.
    TimedInput,
};

// A battle is on screen from the encounter to the end of the results screen (g_gameMode 8 while
// gamemain runs: battle_in and its result screen), or while the battle core task runs (the debug
// battle of --boot 4 runs it without gamemain).
Battle battle();

// The player's timed presses are read now (frame_interpolation_timed_inputs): an Action Trigger in the
// steps of its mini game that read the controller (not its intro or the attack after it), or a
// Final Strike while targets are chosen and its timer runs (not the results count after it).
bool input_phase();

// A game runs: the gamemain task (prio 0x24000000) is in the task list, from New Game or a load
// until the title comes back (not on the title, the logos or the debug menus' battles).
bool in_game();

// The same for a game started from the title, not from the debug stage select.
bool story_game();

// The game works on its memory card (mounts, reads, writes): its own mark, which holds its reset button back
// until the step is done. Clear while the card screens wait for the player.
bool card_busy();

// In the field, what keeps the walking speed option at the original speed right now (field.h
// walk_speed_held), or nullptr.
const char* walk_speed_held();

}  // namespace game_state
