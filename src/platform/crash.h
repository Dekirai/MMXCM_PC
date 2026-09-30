// Unhandled exception reporting (stack trace into the log).
#pragma once

void install_crash_handler();
// Called once per presented frame (hang watchdog).
void crash_note_frame();
