// Action Replay codes (test aid, --ar FILE): the same code file drives the
// port and a Dolphin reference run, e.g. to set story flags or redirect the
// next game mode on both sides.
#pragma once

#include <string>

// Loads codes in Dolphin's decrypted text format: "$Name" starts a code,
// then lines "XXXXXXXX YYYYYYYY"; blank lines and lines starting with '#'
// or '[' are ignored. Returns false (and logs why) on a malformed file.
bool ar_load(const std::string& path);
// Runs every loaded code once; call once per frame after the retrace, where
// Dolphin's patch engine runs them (at the VI interrupt).
void ar_run();
