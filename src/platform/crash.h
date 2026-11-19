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
