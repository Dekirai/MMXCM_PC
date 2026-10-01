// Audio output on an SDL audio stream: the emulated DSP's mixed output (all
// game music, voices and sound effects run through the sound driver and
// MusyX) plus the sound of THP movies.
#pragma once

#include "common/types.h"

namespace audio {

void init();
void shutdown();

// The DSP's mixed output: interleaved stereo PCM16 at 32 kHz, 5 ms blocks.
void output_push(const s16* stereo, u32 frames);

// A queue of interleaved stereo PCM16 fed while it plays (movie sound).
void queue_start(u32 rate, float volume);
void queue_push(const s16* stereo, u32 frames);
void queue_stop();

}  // namespace audio

// Decodes raw Nintendo DSP ADPCM frames (8 bytes per 14 samples) into PCM16.
void dsp_decode(const u8* frames, u32 numSamples, const s16 coef[16], s16 hist1, s16 hist2, s16* out);
