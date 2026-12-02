// Cheats: Action Replay and Gecko codes from the folder cheats/ beside the executable, switched on
// and off in the settings menu's Cheats tab. The folder holds Dolphin game INI files (GXRP08.ini:
// [ActionReplay] and [Gecko] sections, "$Name [author]" lines, "*" note lines, the code lines) and
// plain text files in the --ar format; no codes ship with the port. The codes switched on are kept
// in cheats/enabled.ini (written at once on every change). The engine is game/ar_codes.cpp (Dolphin's
// Action Replay semantics, the Gecko code types that need no PowerPC code); codes that need more
// (assembly, encrypted Action Replay codes, ...) are listed as not supported and cannot be switched on.
//
// The enabled codes run once a frame where Dolphin runs them (game_main, after the retrace, as
// --ar). While any code is on, achievements do not unlock and a boss rush keeps no best times.
// Automated runs never use the remembered codes (tests stay the same), unless --cheats DIR names
// the folder: then DIR/enabled.ini counts, but is only written in a --test-save run.
#pragma once

#include <filesystem>

namespace cheats {

// After the settings and the command line: reads the folder and the codes switched on.
void init();
// Once a frame (game_main): runs the codes switched on.
void run();
// A code is switched on.
bool active();
// The settings menu's Cheats tab; Reset tab / Reset all switch every code off.
void draw_tab();
void reset();
std::filesystem::path folder();
// --test-cheats: the Cheats page scrolls to `part` (0..1) of its height.
void test_scroll(float part);

}  // namespace cheats
