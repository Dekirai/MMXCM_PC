// Audio output on an SDL audio stream: the emulated DSP's mixed output (all
// game music, voices and sound effects run through the sound driver and
// MusyX) plus the sound of THP movies.
#pragma once

#include "common/types.h"

#include <vector>

namespace audio {

void init();
void shutdown();
// Holds the output while the game is paused (settings menu).
void set_paused(bool paused);
// A sound output device is open.
bool active();
// Output volume (1 = as the game mixes it). Nothing is called while it stays at 1.
void set_gain(float gain);
// Playback speed and pitch while the game runs faster than the original (fast-forward at a fixed
// speed, battle_speed): `wanted` is the speed asked for, `reached` the speed the frames actually
// come at (host.cpp). The game makes its sound in step with its frames (the AI timer counts
// emulated time), so the output plays it at the reached speed (at most `wanted`), nudged by up to
// 5 % toward 80 ms of waiting sound: a PC that cannot reach the speed asked for gets no gaps of
// silence, and no blocks are dropped. Never below 1; nothing is called while `wanted` stays 1.
// Back at 1 the sound made before still plays at its own speed; not with atOnce (fast-forward without a
// speed limit: more sound comes than is played, it would never end).
void set_speed(float wanted, float reached, bool atOnce);
// For the logs of automated runs (--null-audio): the output frames mixed so far, how many of them
// the game's sound did not fill (gaps of silence) or had to drop (too much waiting), the game's
// sound waiting for the output (frames, smoothed) and the speed it plays at.
struct Stats {
    u64 mixed = 0;
    u64 gaps = 0;
    u64 dropped = 0;
    float waiting = 0.0f;
    float speed = 1.0f;
};
Stats stats();

// The DSP's mixed output: interleaved stereo PCM16 at 32 kHz, 5 ms blocks.
void output_push(const s16* stereo, u32 frames);

// A queue of interleaved stereo PCM16 fed while it plays (movie sound).
void queue_start(u32 rate, float volume);
void queue_push(const s16* stereo, u32 frames);
void queue_stop();
// movie_volume in percent: the queue's sound on top of the movie's own volume (squared, like the
// master volume; 100 leaves it as it is). --dump-movie-audio writes the queue as it is mixed.
void set_movie_volume(int percent);

// Plays a mono sound once at `rate`, on top of the game's sound or over the paused game (the settings
// menu's list of the last sounds); a second one replaces it.
void preview(const std::vector<s16>& pcm, u32 rate, float gain);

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
