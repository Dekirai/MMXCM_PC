// Battle functions reconstructed by hand (btl_manual.cpp, btl_cockpit_manual.cpp).
#pragma once

#include "game/engine.h"
#include "game/memory.h"

s32 b_make_task(CodeAddr func, task_st* parent, u32 prio);
void make_battle(task_st* t);
void battle_appear_300(task_st* t);
void battle_appear_200(task_st* t);
void player_task_idle(task_st* t);
void player_task_appear_wait(task_st* t);
void battle_sensei_wait(task_st* t);
void damage_mess_disp(task_st* t);

// btl_cockpit_manual.cpp
void battle_cockpit(task_st* t);
s32 disp_fs_navi(u8* a1);
s32 disp_navi(u8* a1);
s32 xorder_cursor_disp(s32 a1);
