// Field parts created by make_part (gimmick.o, npc.o, transporter.o,
// scl_efc.o, effect.o). Every creator takes its XXX_INFO record (BE, from
// the area tables in DOL data) and the owning field task.
#pragma once

#include "game/engine.h"
#include "game/battle/battle.h"
#include "game/menu/menu.h"
#include "game/snd/snd.h"
#include "game/efc/efc.h"

void make_door(u8* info, task_st* parent);
void make_door2(u8* info, task_st* parent);
void make_itembox(u8* info, task_st* parent);
// port: an item box's task (itembox; closed: its chest not opened yet, +216 = 1) and a hidden item's
// (gba_itembox), told by the task function
bool itembox_task(const task_st* t);
bool itembox_closed(const task_st* t);
bool gba_itembox_task(const task_st* t);
// port: a closed box is an opened one from now on, its item not handed out (platform/mechaniloids.h; the caller sets
// its flag, which only a box that is built later reads)
void itembox_empty(task_st* t);
// port: the main weapon an event gives, which a Solo battles run may have replaced (platform/solo_finds.h): the item
// that is given; the weapon's name in the event's message (the part in the item colour) becomes its name
s32 gift_weapon(s32 item, u64 mes, s16 index);
// port: the part of this area that times the player's walk right now (field.cpp walk_speed_held), in
// English for the menu and the log; nullptr: none
const char* timed_gimmick();
void make_ibg_stopper(task_st* parent);
void make_lift(u8* info, task_st* parent);
void make_stopper(u8* info, task_st* parent);
void make_portal(u8* info, task_st* parent);
void make_floortrg(u8* info, task_st* parent);
void make_walltrg(u8* info, task_st* parent);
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
s32 check_on(f32 x0, f32 z0, f32 x1, f32 z1);
f32 get_distance(f32 x, f32 z);
