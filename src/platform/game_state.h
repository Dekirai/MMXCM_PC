// What the running game shows, read from game memory for the host's options (battle_speed). Only
// reads: no game function is called and nothing is written, so the game runs as without it.
#pragma once

namespace game_state {

enum class Battle {
    None,      // no battle on screen
    OnScreen,  // a battle is on screen
    // ... and the player's timing counts: an Action Trigger (the acting character's
    // pl00_act_trg..pl09_act_trg task: its press windows, gauges and roulettes count frames) or a
    // Final Strike (the b_final_strike task: the frames left for the attack presses)
    TimedInput,
};

// A battle is on screen from the encounter to the end of the results screen (g_gameMode 8 while
// gamemain runs: battle_in and its result screen), or while the battle core task runs (the debug
// battle of --boot 4 runs it without gamemain).
Battle battle();

}  // namespace game_state
