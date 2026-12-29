// Native replacements of the MusyX hardware layer (snd_manual.cpp): the audio
// interface DMA and the DSP task. Everything above them (the MusyX synth and
// Capcom's slib driver) is translated; the DSP's AX microcode is emulated in
// platform/dsp_ax.cpp.
#pragma once

#include "game/engine.h"
#include "game/memory.h"

s32 salInitAi(CodeAddr callback, s32 flags, u32* outputRate);
s32 salStartAi();
s32 salExitAi();
u32 salAiGetDest();
void salCallback();
void dspResumeCallback();
void dspDoneCallback();
void sub_80228A34();
s32 salInitDsp(s32 flags = 0);
s32 salExitDsp();
s32 salCtrlDsp(u32 dest);
u32 salGetStartDelay();

// The sound driver's heap. The DSP shares these structures with the CPU
// through mixed 16/32-bit accesses, so the heap keeps the console's byte
// order (see be_region in memory.h); slib's OSAllocFromHeap calls use it.
u8* snd_heap_alloc(s32 heap, u32 size);
void snd_heap_free(s32 heap, void* ptr);

// Paired-single (Gekko SIMD) routines of MusyX, written out
f64 sndCos(f64 x);
u32* DoCrossTalk(u32* left, u32* right, f64 a, f64 b);
u32 sub_8022E284(u32 offset, u32 size);

// Music shuffle (music_shuffle_manual.cpp, platform/music_shuffle.h)
void music_start_original();      // the next Stream_Start plays the game's own song
void music_start_again();         // ... the song it played before (back from the save screen)
void music_start(s16 song);       // Stream_Start(song)
void music_fade_out();            // Stream_FadeOut_Stereo
bool music_other_file(s16 song);  // the song that plays has to be loaded again from another file
s32 music_file(s16 song);         // the BGM table entry whose stream files the song plays

// Replacement sound effects (sound_pack_manual.cpp, platform/sound_pack.h)
struct AxSound;
void sound_voices_starting();         // before the command list is built: the voices that start
bool sound_voices_started();          // after it: their files; true while a file plays anywhere
AxSound* sound_of_voice(int voice);   // the file that voice plays, null: none
void sound_key_off(s32 slots);        // CpSetSWVoiceKeyOff: the game stops these sound slots
