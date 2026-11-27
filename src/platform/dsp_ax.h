// Emulation of the DSP's AX microcode as MusyX drives it: command lists and
// voice parameter blocks (PBs) in main memory, sample data in ARAM.
#pragma once

#include "common/types.h"

void ax_reset();
// Executes one 5 ms frame's command list starting at `addr`.
void ax_run_command_list(u32 addr);

// The port's audio options at the voice level (snd_manual.cpp sets them before each command list;
// ax_run_command_list uses them once). Without them the mix is the original one.
struct AxVoiceOption {
    u32 pb;    // the voice's parameter block
    u16 gain;  // Q15 (0x8000: unchanged): the voice's samples before the mixer (music, sound effect
               // and voice volumes; 0 mutes a stream a music pack replaces)
    s8 tap;    // -1, or 0 / 1: record this voice's volumes as ax_tap(tap)
};
void ax_set_voice_options(const AxVoiceOption* options, int count);

// A tapped voice over the last command list: whether it played, and its volume (envelope times
// mixer, 1.0 = the sample at full scale) on the main left and right bus at the start and the end of
// the 5 ms. A music pack plays its file with the volumes of the game's stream it replaces.
struct AxTap {
    bool running = false;
    float start[2] = {};
    float end[2] = {};
};
const AxTap& ax_tap(int tap);
