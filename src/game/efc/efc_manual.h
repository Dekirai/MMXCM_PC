// Effect functions reconstructed by hand (efc_manual.cpp).
#pragma once

#include "game/engine.h"

f32 draw_part(u8* list, s16 count, s32 mode, s32 texOffset);
void eparts282_move(task_st* t);
s32 make_efc(s16 id, void* matrix, void* a, void* b, task_st* parent, f32 x, f32 y, f32 z, f32 scale);
void make_eparts(s16 id, f32 x, f32 y, f32 z, f32 scale, void* matrix, s32* a, void* b, task_st* parent);
s32 make_part_effect(u8* info, task_st* parent);
void efc_static_init();
