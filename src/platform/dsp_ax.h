// Emulation of the DSP's AX microcode as MusyX drives it: command lists and
// voice parameter blocks (PBs) in main memory, sample data in ARAM.
#pragma once

#include "common/types.h"

void ax_reset();
// Executes one 5 ms frame's command list starting at `addr`.
void ax_run_command_list(u32 addr);
