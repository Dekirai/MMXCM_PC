// Audio output on an SDL audio stream: the emulated DSP's mixed output (all
// game music, voices and sound effects run through the sound driver and
// MusyX) plus the sound of THP movies.
#pragma once

#include "common/types.h"

namespace audio {

void init();
void shutdown();
// Holds the output while the game is paused (settings menu).
void set_paused(bool paused);
// A sound output device is open.
bool active();
// Output volume (1 = as the game mixes it). Nothing is called while it stays at 1.
void set_gain(float gain);
// Playback speed and pitch (fast-forward at a fixed speed: the game makes the sound that much
// faster, the output plays it that much faster). Nothing is called while it stays at 1.
void set_speed(float ratio);

// The DSP's mixed output: interleaved stereo PCM16 at 32 kHz, 5 ms blocks.
void output_push(const s16* stereo, u32 frames);

// A queue of interleaved stereo PCM16 fed while it plays (movie sound).
void queue_start(u32 rate, float volume);
void queue_push(const s16* stereo, u32 frames);
void queue_stop();

// The virtual GBA's sounds (gba_radar.cpp): voice 0 the radar's beep, 1 its zoom click. A sample
// is mono signed 8-bit PCM at `rate`, copied once; play starts it from the beginning (a voice that
// plays starts again) at `gain`, which gain changes while it plays.
void gba_sample(int voice, const s8* pcm, u32 samples, u32 rate);
void gba_play(int voice, float gain);
void gba_gain(int voice, float gain);
void gba_stop();

}  // namespace audio

// Decodes raw Nintendo DSP ADPCM frames (8 bytes per 14 samples) into PCM16.
void dsp_decode(const u8* frames, u32 numSamples, const s16 coef[16], s16 hist1, s16 hist2, s16* out);
