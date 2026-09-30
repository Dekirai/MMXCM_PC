// script*.o: event scripts. Each script task holds its event number at +40
// and runs a per-event state machine in +24 (mode) / +25..+27.
#pragma once

#include "game/engine.h"
#include "game/battle/battle.h"
#include "game/menu/menu.h"
#include "game/snd/snd.h"

void script01(task_st* t);
void script02_000(task_st* t);
void script02_020(task_st* t);
void script02_040(task_st* t);
void script02_060(task_st* t);
void script02_080(task_st* t);
void script02_100(task_st* t);
void script02_120(task_st* t);
void script02_140(task_st* t);
void script02_160(task_st* t);
void script02_180(task_st* t);
void script02_200(task_st* t);
void script03(task_st* t);
void script04(task_st* t);
void script05(task_st* t);
void script06(task_st* t);
void script07(task_st* t);
void script08(task_st* t);
void script09(task_st* t);
void script10(task_st* t);

// script04.o / script06.o helpers
void set_houmotu(task_st* t);
s32 check_kills(s32 enemy);
void set_turuhasi(s32 index);
void set_turuhasi_string();

// Party and event helpers used by the scripts (battle.o, transporter.o,
// minimap.o, subwinhelp.o, shop.o, ...).
