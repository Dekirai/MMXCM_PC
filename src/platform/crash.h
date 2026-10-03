// Unhandled exception reporting (stack trace into the log).
#pragma once

void install_crash_handler();
// Scripted runs: no system error dialogs (crashes, critical errors).
void crash_quiet_errors();
// Called once per presented frame (hang watchdog).
void crash_note_frame();
