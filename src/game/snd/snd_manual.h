// Native sound driver (snd_manual.cpp).
#pragma once

#include "game/engine.h"

s32* CpCall_SndDriver(s32 command, u32 block);
void sndAuxCallbackReverbHI();
void sndAuxCallbackChorus();
