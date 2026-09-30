// Functions of the snd modules.
#pragma once

#include "game/engine.h"

s32 GetSdtInfo(u8* result, s32 a2, u32* a3, s32* a4);
s32 TransrateSEPackToSEREQ(u8* a1, s32 a2);
s32 ClearSlotStatus(s32 result);
s32 Sound_OutputMode(s16 a1);
s32 Serch_PushARAM();
s32 Stream_Span_Check_Stereo();
s32 Stream_Pan_Check_Stereo();
s32 Stream_Vol_Check_Stereo();
s32 Stream_Vol_Check(s16 a1);
s32 Stream_Vol_Mono(s32* result);
s32 Stream_Vol_Stereo(s32* result);
s32 Stream_Vol_All(s16 a1);
s32 Stream_Check(s16 a1);
s32* Stream_Stop_All();
s32 Stream_Stop_Mono(s32 a1);
s32 Stream_FadeOut_Stereo(s32 a1);
s32 Stream_Stop_Stereo();
s32* Stream_Start_Stereo();
s16 Set_Stream_Status(s16 result);
s32 Check_Stream_Status(s16 a1);
s32 Stream_Load_Start_Stereo(s16 a1);
s32 Stream_Start_Task_Mono(s16 a1, s16 a2);
bool Stream_Load_Task_Wait(s16 a1);
s32 Stream_Load_Task_Stereo(s16 a1);
s32 Stream_Load_Task_Mono(s16 a1);
s32 Se_Master_Vol(s16 a1);
s32 Se_Pop();
s32 set_samp(s32 a1, s32 a2, u8* a3);
s32 set_sdt(s32 result, s32 a2);
s32 set_sdir(s32 result, s32 a2);
s32 set_proj(s32 result, s32 a2);
s32 set_pool(s32 result, s32 a2);
s32 Se_Off_Grp(s16 a1);
s32 Se_Off(s16 a1, s16 a2);
s32 Se_Change(s32 a1, s16 a2, s16 a3, s16 a4, s16 a5);
s32 Se_PanChange(s32* result, s16 a2, f32* a3);
void Se_On(s16 a1, s16 a2, f32* a3);
s32 SoundInit();

#include "game/snd/snd_manual.h"
