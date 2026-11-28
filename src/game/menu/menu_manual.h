// Menu-side functions reconstructed by hand (menu_manual.cpp, minimap_manual.cpp).
#pragma once

#include "game/engine.h"

void gbaradar();
s32 DoCommunicate(u8* param);
s32 DoProbe(u8* param);
void sub_800976B8(s32 chan, s32 ret);
void entry_gba_item(f32 x, f32 z);
void init_gbaradar_status();
void init_gbaradar();
void load_gba_image(char* state);

// minimap_manual.cpp
void minimap(task_st* t);
