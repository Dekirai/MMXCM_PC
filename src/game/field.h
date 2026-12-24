// field.o: walking around a stage area (player, cameras, encounters) and
// the stage/area tables it reads.
#pragma once

#include "game/engine.h"
#include "game/game.h"
#include "game/mdlware.h"

// Save data fields around the current location.
MMX_BSS(s32, g_stage, 0x804A2074);
MMX_BSS(s32, g_prevStage, 0x804A2078);
MMX_BSS(s32, g_area, 0x804A207C);
MMX_BSS(s32, g_startPos, 0x804A2080);
MMX_BSS(s32, g_scenario, 0x804A2084);
MMX_BSS(s32, g_areaTimer, 0x804A21B4);   // countdown / escape timer
MMX_BSS(s32, g_word21AC, 0x804A21AC);
MMX_BSS(s16, g_sclCur, 0x804A21B0);      // visible scl section
MMX_BSS(s16, g_sclNext, 0x804A21B2);
MMX_BSS(s16, g_word21CE, 0x804A21CE);

// Player.
MMX_BSS(u8, g_plMode, 0x803E75A0);       // 0 free, 1 dash, 2 stop, 3 walk to, 4 run to, 5 turn, 6/7 animation
MMX_BSS(u8, g_plStep, 0x803E75A1);
MMX_BSS(s32, g_plTimer, 0x803E75A8);
MMX_BSS(s32, g_plFrames, 0x803E75AC);
MMX_BSS(f32, g_plX, 0x803E75B0);
MMX_BSS(f32, g_plY, 0x803E75B4);
MMX_BSS(f32, g_plZ, 0x803E75B8);
MMX_BSS(f32, g_plFloorY, 0x803E75BC);
MMX_BSS(s16, g_plInputYaw, 0x803E75C0);  // camera yaw that stick directions are relative to
MMX_BSS(s16, g_plYaw, 0x803E75C2);
MMX_BSS(MATRIX, g_plMatrix, 0x803E75C4);
MMX_BSS(chr_info*, g_plChr, 0x803E75F4);
MMX_BSS(s16, g_plFloorAttr, 0x803E75F8);
MMX_BSS(u32, g_plFloorColor, 0x803E75FC);
MMX_BSS(f32, g_plDash, 0x803E7600);
MMX_BSS(f32, g_encWalk, 0x803E7604);     // distance walked since the last encounter check
MMX_BSS(f32, g_encWalk2, 0x803E7608);
MMX_BSS(s32, g_encRate, 0x803E760C);
MMX_BSS(f32, g_fld7610, 0x803E7610);
MMX_BSS(f32, g_fld7614, 0x803E7614);
MMX_BSS(s32, g_fld7618, 0x803E7618);
MMX_BSS(f32, g_plTargetX, 0x803E7620);
MMX_BSS(f32, g_plTargetZ, 0x803E7624);
MMX_BSS(s16, g_plTargetYaw, 0x803E7628);
MMX_BSS(s16, g_plAnim, 0x803E762A);
MMX_BSS(s32, g_plCollide, 0x803E762C);
MMX_BSS(s32, g_plBlend, 0x803E7630);
MMX_BSS(f32, g_plPushX, 0x803E7634);
MMX_BSS(f32, g_plPushZ, 0x803E7638);
MMX_BSS(s32, g_plShake, 0x803E763C);

// Field camera (eye).
MMX_BSS(u8, g_eyeB7658, 0x803E7658);
MMX_BSS(s32, g_eyeFrames, 0x803E7660);
MMX_BSS(f32, g_eyeX, 0x803E7668);
MMX_BSS(f32, g_eyeY, 0x803E766C);
MMX_BSS(f32, g_eyeZ, 0x803E7670);
MMX_BSS(f32, g_eyeDist, 0x803E7674);
MMX_BSS(f32, g_eyeHeight, 0x803E7678);
MMX_BSS(f32, g_eyeHeightTarget, 0x803E767C);
MMX_BSS(s16, g_eyePitch, 0x803E7680);
MMX_BSS(s16, g_eyeYaw, 0x803E7682);
MMX_BSS(s16, g_eyeTurnFrom, 0x803E7684);
MMX_BSS(s16, g_eyeTurnTo, 0x803E7686);
MMX_BSS(MATRIX, g_eyeMatrix, 0x803E7688);
MMX_BSS(s32, g_eyeFov, 0x803E76B8);
MMX_BSS(u32, g_eyeFlags, 0x803E76BC);
MMX_BSS(f32, g_eyeSlope, 0x803E76C0);
MMX_BSS(u8, g_subeyeLock, 0x803E76C4);
MMX_BSS(s16, g_subeyePitch, 0x803E76D4);
MMX_BSS(s16, g_subeyeYaw, 0x803E76D6);
MMX_BSS(f32, g_subeyeDist, 0x803E76D8);
MMX_BSS(MATRIX, g_subeyeMatrix, 0x803E76DC);
MMX_BSS(s32, g_subeyeFov, 0x803E770C);
MMX_BSS(u8, g_fldB7710, 0x803E7710);
MMX_BSS(s16, g_evEyeId, 0x803E7720);
MMX_BSS(f32[6], g_evEye, 0x803E7724);    // eye x, y, z, target x, y, z
MMX_BSS(s32, g_evEyeFov, 0x803E773C);
MMX_BSS(MATRIX, g_evEyeMatrix, 0x803E7740);
MMX_BSS(s32, g_evEyeOn, 0x803E7770);
MMX_BSS(POLY_DIRECT[16], g_cellFilter, 0x803E7774);

// Stage/area table: 32 areas per stage, AREA_INFO pointers (BE, DOL data).
inline u8* area_info(s32 stage, s32 area) { return gc<u8>(rd32(gc<u8>(0x802BDD08) + 4 * (32 * stage + area))); }
inline u8* cur_area() { return area_info(g_stage, g_area); }

// Camera field of view (degrees) to set_camera's perspective distance.
f32 fov_persp(s32 fov);

void make_field(task_st* parent);
void eventeye_on(s16 id, f32 x, f32 y, f32 z, f32 tx, f32 ty, f32 tz, s32 fov);
void check_encount(task_st* t, s32 force);
// port: the walking speed option (HostConfig::walkSpeed) keeps the original speed where a faster walk
// would beat a clock, a guard or an alarm: what holds it back right now, in English for the settings
// menu and the log; nullptr: nothing.
const char* walk_speed_held();
const char* walk_speed_timed();  // the same without the conveyor belts: a clock, a guard or an alarm
void walk_notice_title();        // the title: the notice about it (field.cpp) may show again in the next game
void cell_filter();
