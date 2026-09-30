// Declarations of game modules used across object files.
#pragma once

#include "game/engine.h"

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
void disp_loading();
void make_demoview(task_st* parent);
void check_target_data(s32 which);
void make_worldmap(task_st* parent);

// script.o / kaiwawin.o
s16 set_flag_npc();
void make_script(s16 id, task_st* parent);
void make_kaiwawin(u64 id, s16 index, task_st* parent);
void make_kaiwawin2(u64 id, s16 index, task_st* parent, s16 prio);
void make_framewin(u8 style, s16 x, s16 y, s16 w, s16 h, u8* state, s16 prio, u32 taskPrio, task_st* parent);
void disp_mask();
void disp_caption(u64 id, s16 index);

// minimap.o / cockpit.o / subwindow.o / dbgwin.o
void clear_minimap_tbl();
void minimap_flag_on(s16 scl);
void last_door_flg_clear();
void make_minimap(task_st* parent);
void make_blockmap(task_st* parent);
void disp_stage_name(f32 x, f32 y, f32 a, f32 b, s16 alpha);
void make_lockon(task_st* parent);
void make_stage_name(task_st* parent);
void make_cockpit(task_st* parent);
void make_dbgwin(task_st* parent);

// effects (effect.o, particle.o, efc_muffler.o, scl_efc.o)
void make_efc(s16 id, MATRIX* m, void* a, void* b, task_st* parent, f32 x, f32 y, f32 z, f32 scale);
void init_particle(task_st* parent, u32 prio);
void make_muffler(task_st* player);
void make_eparts(s16 id, f32 x, f32 y, f32 z, f32 scale, MATRIX* m, s32* handle, void* chr, task_st* parent);

// npc.o
void make_npc_face(s16 face, u64 id, s8* flag, u32 prio, task_st* parent);
void disp_scl_mdl(u8* info, s16 count);
void disp_scl_mdl2(u8* info, s16 count);
void make_effectdemo(s16 id, s16 a, s16 mode, s16 b, MATRIX* m);

// haken.o
void set_hakensaki(s32 index);

// battle.o items / btl_lib0.o
s32 item_add(s32 item);

// shop.o
void make_vender_sys(s32 type, task_st* parent, u8* remain);
s32 vender_flag_check(u32* flags, s32 line, s32 slot);
void set_string_num(s32 index, s32 value);

// minimap / cockpit / gbaradar tables
void entry_minimap_tbl(u8* entry);
void remove_minimap_tbl(u8* entry);
void last_door_flg_on();
void entry_lockon(s16* id, f32* x, f32* y, f32* z, s32* state);
void entry_gba_item(f32 x, f32 z);

// effectcore.o
s32 rnd(s32 n);
void make_particle(s16 id, f32 x, f32 y, f32 z, f32 scale, MATRIX* m, s32* handle, void* chr, task_st* parent);
void disp_sprite_custom3(POLY_DIRECT* v, s16 x, s16 y, s16 w, s16 h, s16 angle, s16 pattern, s16 a8, u32 color, s16 prio);

// memcard.o
void init_card();
void make_memcard(u32 mode, task_st* parent);

// gbaradar.o
void init_gbaradar_status();
void init_gbaradar();
void gbaradar();
void load_gba_image(s8* state);

// minimap.o
void init_minimap();

// config (option menu)
void make_config(task_st* parent);

// status initialization (haken.o, heya)
void haken_status_init();
void heya_status_init();

// battle.o
void battle_status_init();
void make_battle(task_st* parent);
void b_pl_recover_bed();
s32 b_get_range(s32 range);
void make_conline(task_st* parent);

// movie.o / movie.a
void make_movie(task_st* parent, s32 which);
void movie_stop();
void movie_close();

// scl_efc.o / efc_lens_flare.o
void lens_flare();

// Mdlware.o
void init_clp();
void do_anten();
