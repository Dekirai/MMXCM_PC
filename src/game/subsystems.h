// Declarations of game modules used across object files.
#pragma once

#include "platform/movie.h"

#include "game/engine.h"
#include "game/battle/battle.h"
#include "game/menu/menu.h"
#include "game/snd/snd.h"
#include "game/efc/efc.h"

// system.o
void make_system();
void system_task(task_st* t);

// game.o
void make_game(task_st* parent);
void game_task(task_st* t);
void title_task(task_st* t);
void make_play(task_st* parent);
void set_flag_on();

// gamemain.o
void make_gamemain(task_st* parent);
void make_part(u8* info, s16 count, task_st* parent);
void s_title(task_st* t);
void s_result(task_st* t);
void thankyou(task_st* t);
void mdemo(task_st* t);
void staff(task_st* t);
void gameover(task_st* t);

// demo.o / demoview.o / worldmap.o
void make_demo(task_st* parent);
// Model/matrix/visibility of a cut scene character by id (demo.cpp).
s32 get_demo_chr(u64 id, u8* matrix, u8* chrOut, u8* visibleOut);
void disp_loading();

// script.o / kaiwawin.o
s16 set_flag_npc();
void make_script(s16 id, task_st* parent);
void make_kaiwawin(u64 id, s16 index, task_st* parent);
void make_kaiwawin2(u64 id, s16 index, task_st* parent, s16 prio);
void make_framewin(u8 style, s16 x, s16 y, s16 w, s16 h, u8* state, s16 prio, u32 taskPrio, task_st* parent);
void disp_mask();
void disp_caption(u64 id, s16 index);
// Port: what a task is, for the quick save's checks (platform/quicksave.cpp): the field task, an
// event script, a message window (kaiwawin, framewin).
bool is_field_task(const task_st* t);
bool is_script_task(const task_st* t);
bool is_message_task(const task_st* t);

// minimap.o / cockpit.o / subwindow.o / dbgwin.o
void make_lockon(task_st* parent);
void make_stage_name(task_st* parent);
void make_dbgwin(task_st* parent);

// effects (effect.o, particle.o, efc_muffler.o, scl_efc.o)

// npc.o
void disp_scl_mdl(u8* info, s16 count);
void disp_scl_mdl2(u8* info, s16 count);

// haken.o

// battle.o items / btl_lib0.o

// shop.o

// minimap / cockpit / gbaradar tables
void entry_lockon(s16* id, f32* x, f32* y, f32* z, s32* state);

// effectcore.o
s32 rnd(s32 n);

// memcard.o

// gbaradar.o

// minimap.o

// config (option menu)

// status initialization (haken.o, heya)

// battle.o

// movie.o (the player library is platform/movie.h)
task_st* make_movie(task_st* parent, s32 which);
void movie(task_st* t);
void draw_movie(cmd_st* c);
void disp_movie(u32 renderMode, s32 x, s32 y, s32 w, s32 h, s32* frameOut);

// scl_efc.o / efc_lens_flare.o

// Mdlware.o
void init_clp();
void do_anten();
