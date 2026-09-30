// Audio output: a small software mixer on an SDL audio stream. It plays the
// game's streamed music and voices (Nintendo DSP ADPCM files from the disc)
// and sound effect samples.
#pragma once

#include "common/types.h"

namespace audio {

void init();
void shutdown();

// Streams run in slots (the sound driver uses 0/1 for mono, 2 for stereo).
constexpr int kStreamSlots = 4;
// Loads (decodes) a DSP file, or a left/right pair. Returns false if missing.
bool stream_load(int slot, const char* discNameL, const char* discNameR);
void stream_play(int slot);
void stream_stop(int slot);
// volume 0..1, pan -1 (left) .. 1 (right)
void stream_set_volume(int slot, float volume, float pan);
// Fades to silence over ms and stops.
void stream_fade_out(int slot, int ms);
bool stream_loaded(int slot);
bool stream_playing(int slot);

// Sound effect voices: PCM16 mono samples at a given rate. Returns a voice
// handle (>= 0) or -1.
int voice_play(const s16* pcm, u32 samples, u32 rate, bool loop, u32 loopStart, float volume, float pan,
               float pitch);
void voice_stop(int voice);
void voice_set(int voice, float volume, float pan, float pitch);
bool voice_playing(int voice);

void set_master(float music, float effects);

// A queue of interleaved stereo PCM16 fed while it plays (movie sound).
void queue_start(u32 rate, float volume);
void queue_push(const s16* stereo, u32 frames);
void queue_stop();
// Frames waiting to be played.
u32 queue_buffered();

}  // namespace audio

// Decodes Nintendo DSP ADPCM (the standard 0x60-byte header followed by
// 8-byte frames) into PCM16. Returns false on a malformed header.
struct DspInfo {
    u32 sampleRate = 0;
    u32 numSamples = 0;
    bool loop = false;
    u32 loopStart = 0;  // in samples
    u32 loopEnd = 0;    // in samples (inclusive)
};
bool dsp_decode_file(const u8* file, size_t size, DspInfo* info, s16** pcmOut);
// Raw ADPCM frames with separate coefficients (MusyX samples).
void dsp_decode(const u8* frames, u32 numSamples, const s16 coef[16], s16 hist1, s16 hist2, s16* out);
