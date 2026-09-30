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

// gamemain.o
void make_gamemain(task_st* parent);

// memcard.o
void init_card();
void make_memcard(u32 mode, task_st* parent);

// gbaradar.o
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

// movie.o / movie.a
void make_movie(task_st* parent, s32 which);
void movie_stop();
void movie_close();

// scl_efc.o / efc_lens_flare.o
void lens_flare();

// Mdlware.o
void init_clp();
void do_anten();
