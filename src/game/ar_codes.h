// Action Replay and Gecko codes on the game's memory. The --ar test aid (the same code file drives
// the port and a Dolphin reference run, e.g. to set story flags or redirect the next game mode on
// both sides) and the settings menu's Cheats tab (platform/cheats.cpp) share the engine.
#pragma once

#include "common/types.h"

#include <string>
#include <utility>
#include <vector>

// The lines of one code: (address word, data word).
using CodeLines = std::vector<std::pair<u32, u32>>;

// Loads codes in Dolphin's decrypted text format: "$Name" starts a code,
// then lines "XXXXXXXX YYYYYYYY"; blank lines and lines starting with '#'
// or '[' are ignored. Returns false (and logs why) on a malformed file.
bool ar_load(const std::string& path);
// Runs every loaded code once; call once per frame after the retrace, where
// Dolphin's patch engine runs them (at the VI interrupt).
void ar_run();

// One Action Replay code (decrypted lines), run once with Dolphin's semantics.
void ar_run_code(const CodeLines& lines, const std::string& name);
// Empty when the port runs every line of the Action Replay code as Dolphin does; else the reason
// it does not (master codes, zero codes other than "end" and "back to normal execution").
std::string ar_check(const CodeLines& lines);

// One Gecko code, run once: the code types that need no PowerPC code (RAM writes and fills,
// string and serial writes, 16/32-bit conditions, base address and pointer loads, sets and
// stores, address range checks, endif / else / terminators). Each code starts with the base
// address and the pointer at 0x80000000 and every condition true.
void gecko_run_code(const CodeLines& lines, const std::string& name);
// Empty when the port can run the Gecko code; else the reason (assembly, branches, registers...).
std::string gecko_check(const CodeLines& lines);

// True when the code reads or writes 8 or 16 bits in the part of the save header the port keeps
// in its own byte order and whose field sizes it does not know (0x804A21C8..0x804A2C93, but
// 0x804A21CE): such an access may reach a different byte than on the console. 8/16-bit accesses
// to the header's known fields (0x804A2060..0x804A21C7, 0x804A21CE) act as on the console.
bool ar_header_caveat(const CodeLines& lines);
bool gecko_header_caveat(const CodeLines& lines);
