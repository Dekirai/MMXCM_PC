// Unhandled exception reporting (stack trace into the log).
#pragma once

void install_crash_handler();
// Scripted runs: no system error dialogs (crashes, critical errors).
void crash_quiet_errors();
// Called once per presented frame (hang watchdog).
void crash_note_frame();
// Switches the hang watchdog on once the game starts and off again before the main thread waits
// for the player (a message box). It is off at first: the first-start setup (dialogs, the disc
// extraction) and --extract-disc present no frames.
void crash_watch_frames(bool on);
// The function and source line of a code return address, "name (file:line)" or "name+0x12";
// false when the PDB does not know it.
bool describe_code_address(void* pc, char* out, unsigned size);
// The return addresses on the current stack, innermost first (the caller of this function first).
int capture_return_addresses(void** frames, int max);
