// Cheats: the port's own built-in cheats, switched on in the settings menu's Cheats tab. One table
// (cheats.cpp) lists each cheat with its group, name, description and kind:
//
// - toggles and values: settings.ini keys (cheat_*), applied every frame or at one hook in the game
//   code; automated runs keep them off (menu keys), unless --cheat switches one on;
// - one-shot actions: buttons that call the game's own functions (item_add, pl_status_set,
//   b_pl_recover_bed) or write a field with a value the game itself produces; they run between two
//   frames and only while Mega Man X walks freely in the field (quicksave::save_blocker()), and
//   those that change the save ask first.
//
// While a toggle is on, and in that game until a save is loaded or a new game starts with every
// cheat off (achievements.cpp g_cheatGame), achievements do not unlock and a boss rush keeps no best
// times: active() reports the toggles on and, for a few frames, each one-shot use (note_used).
//
// The walking speed (walk_speed, Gameplay tab and the Extras book) and the dispatches' return
// (dispatch::recall, Game tab and the Extras book) are conveniences and mark nothing.
//
// The Action Replay / Gecko engine (game/ar_codes.cpp) stays a developer tool (--ar); the code files
// of the folder cheats/ that older versions read are not used any more.
#pragma once

#include "common/types.h"

#include <string>

namespace cheats {

// After the settings and the command line.
void init();
// Once a frame (game_main, after the retrace), while active(): the toggles that write every frame.
void run();
// A cheat is on, or a one-shot cheat was used in the last frames.
bool active();
// A one-shot cheat changed the game (marks it for the achievements and the boss rush).
void note_used(const char* what);

// The settings menu's Cheats tab; Reset tab / Reset all switch every cheat off.
void draw_tab();
void reset();

// --cheat NAME[=VALUE]: the settings key and value of a toggle or value cheat, or of the walking speed
// (once a cheat; false: unknown).
bool test_option(const std::string& item, const char*& key, std::string& value);
// host_frame, between two frames: --test-cheat-action.
void test_frame();
// --test-cheats: the Cheats page scrolls to `part` (0..1) of its height; the confirmation of the
// action `id` opens (nullptr: closes).
void test_scroll(float part);
void test_confirm(const char* id);

}  // namespace cheats
