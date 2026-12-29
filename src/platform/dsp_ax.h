// Emulation of the DSP's AX microcode as MusyX drives it: command lists and
// voice parameter blocks (PBs) in main memory, sample data in ARAM.
#pragma once

#include "common/types.h"

#include <memory>
#include <vector>

void ax_reset();
// Executes one 5 ms frame's command list starting at `addr`.
void ax_run_command_list(u32 addr);

// A sound pack's file that plays instead of a voice's own samples (sound_pack.h): mono PCM16 at the
// DSP's rate, never empty. The voice's own samples go on unheard, so the game sees no difference; its
// envelope, volumes and effect sends apply to the file.
struct AxSound {
    std::shared_ptr<const std::vector<s16>> pcm;  // null: the voice plays as in the game
    bool loop = false;     // the game's sample loops, so the file does
    u32 pos = 0;           // the next sample
    int slot = -1;         // the game's sound slot (ax_end_tails)
    bool released = false; // the game is fading the voice out
};

// The port's audio options at the voice level (snd_manual.cpp sets them before each command list;
// ax_run_command_list uses them once). Without them the mix is the original one.
struct AxVoiceOption {
    u32 pb;    // the voice's parameter block
    u16 gain;  // Q15 (0x8000: unchanged): the voice's samples before the mixer (music, sound effect
               // and voice volumes; 0 mutes a stream a music pack replaces)
    s8 tap;    // -1, or 0 / 1: record this voice's volumes as ax_tap(tap)
    AxSound* sound = nullptr;  // a file instead of its samples
};
void ax_set_voice_options(const AxVoiceOption* options, int count);

// A file that is longer than the game's sample plays on after it as a tail, with the volumes the
// voice had at its end (its AxSound is empty from then on). It ends with the file, or within 5 ms
// once the game stops the slot or uses it again (`slots`: a bit for each).
void ax_end_tails(u32 slots);
int ax_tails();
// The tails' volume for the next command list (Q15; 0x8000 unless set).
void ax_set_tail_gain(u16 gain);

constexpr int kAxPbWords = 98;  // a parameter block
// Decodes the sample a parameter block is about to play, once through and at most `limit` samples;
// `rate` gets the samples a second it plays at.
std::vector<s16> ax_decode(const u16* pb, u32 limit, u32& rate);
// The louder of a parameter block's main left and right volume without the envelope (1 = full).
float ax_mix_volume(const u16* pb);

// A tapped voice over the last command list: whether it played, and its volume (envelope times
// mixer, 1.0 = the sample at full scale) on the main left and right bus at the start and the end of
// the 5 ms. A music pack plays its file with the volumes of the game's stream it replaces.
struct AxTap {
    bool running = false;
    float start[2] = {};
    float end[2] = {};
};
const AxTap& ax_tap(int tap);
