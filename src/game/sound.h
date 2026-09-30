// Capcom sound library (slib.a) interface used by the game: sound effects
// through the MusyX sample banks (a_core) and streamed music/voice (.dsp).
#pragma once

#include "common/types.h"

void SoundInit();
void Sound_OutputMode(s32 mode);

// Sound data chunks of archives (MusyX pool/project/sample directory/
// sample table and the sample data).
void set_pool(u8* data, u32 size);
void set_proj(u8* data, u32 size);
void set_sdir(u8* data, u32 size);
void set_sdt(u8* data, u32 size);
void set_samp(u8* data, u32 size, const char* name);
u16 Serch_PushARAM();
void Se_Pop();

// Sound effects.
s32 Se_On(s32 group, s32 id, void* pos);
void Se_Off(s32 group, s32 id);
void Se_Off_Grp(s32 group);
void Se_PanChange(s32 group, s32 id, void* pos);
void Se_Change(s32 group, s32 id, s32 volume, s32 pan = 64, s32 span = 64);
void Se_Master_Vol(s32 volume);

// Streams.
void Stream_Stop_All();
void Stream_Start(s32 id);
s32 Stream_Check(s32 channel);
void Stream_FadeOut_Stereo(s32 ms);
void Stream_Stop_Stereo(s32 channel);
void Stream_Stop_Mono(s32 channel);
void Set_Stream_Status(s32 status);
s32 Check_Stream_Status(s32 channel);
