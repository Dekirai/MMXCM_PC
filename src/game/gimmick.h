// Field parts created by make_part (gimmick.o, npc.o, transporter.o,
// scl_efc.o, effect.o). Every creator takes its XXX_INFO record (BE, from
// the area tables in DOL data) and the owning field task.
#pragma once

#include "game/engine.h"

void make_door(u8* info, task_st* parent);
void make_door2(u8* info, task_st* parent);
void make_itembox(u8* info, task_st* parent);
void make_ibg_stopper(task_st* parent);
void make_lift(u8* info, task_st* parent);
void make_stopper(u8* info, task_st* parent);
void make_portal(u8* info, task_st* parent);
void make_floortrg(u8* info, task_st* parent);
void make_walltrg(u8* info, task_st* parent);
void make_trans(u8* info, task_st* parent);
void make_recover(u8* info, task_st* parent);
void make_kaijyo(u8* info, task_st* parent);
void make_guard_roid(u8* info, task_st* parent);
void make_conveyor(u8* info, task_st* parent);
void make_foot_panel(u8* info, task_st* parent);
void make_alarm(u8* info, task_st* parent);
void make_emtrans(u8* info, task_st* parent);
void make_gplate(u8* info, task_st* parent);
void make_jamming(u8* info, task_st* parent);
void make_elevator(u8* info, task_st* parent);
void make_vender(u8* info, task_st* parent);
void make_npc0(u8* info, task_st* parent);
void make_gadget(u8* info, task_st* parent);
void clear_texscroll();
void make_texscroll(u8* info, task_st* parent);
void make_part_effect(u8* info, task_st* parent);
s32 check_on(f32 x0, f32 z0, f32 x1, f32 z1);
f32 get_distance(f32 x, f32 z);
