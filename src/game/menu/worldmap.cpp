// worldmap.o: draft translation, see work/tools/dec2cpp.py.
#include "game/menu/menu.h"
#if __has_include("game/battle/battle.h")
#include "game/battle/battle.h"
#endif
#if __has_include("game/efc/efc.h")
#include "game/efc/efc.h"
#endif
#if __has_include("game/menu/menu.h")
#include "game/menu/menu.h"
#endif
#if __has_include("game/snd/snd.h")
#include "game/snd/snd.h"
#endif

#include "game/decl_auto.h"
#include "game/field.h"
#include "game/gimmick.h"
#include "game/mdlware.h"
#include "game/memory.h"
#include "game/script.h"
#include "game/sound.h"
#include "game/subsystems.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

// 8007FC80 disp_wld_world__FP13WORLDMAP_WORK
s32 disp_wld_world(u8* a1) {
    alignas(8) u8 frame_[128] = {};  // original stack layout
    f32& v40 = *reinterpret_cast<f32*>(frame_ + 16);
    f32& v41 = *reinterpret_cast<f32*>(frame_ + 20);
    f32& v42 = *reinterpret_cast<f32*>(frame_ + 24);
    f32& v43 = *reinterpret_cast<f32*>(frame_ + 28);
    f32& v44 = *reinterpret_cast<f32*>(frame_ + 32);
    f32* v6 = nullptr;
    f64 v7 = 0;
    s32 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    u64 v15 = 0;
    u64 v16 = 0;
    u64 v17 = 0;
    u64 v18 = 0;
    u64 v19 = 0;
    u64 v20 = 0;
    u64 v21 = 0;
    u8* v22 = nullptr;
    s32 v23 = 0;
    u32* v24 = nullptr;
    u64 v25 = 0;
    u64 v26 = 0;
    u64 v27 = 0;
    u64 v28 = 0;
    s32 v29 = 0;
    u64 v30 = 0;
    u64 v31 = 0;
    s32 v32 = 0;
    s32 v33 = 0;
    u64 v34 = 0;
    s32 result = 0;

  if ( *a1 == 2 )
  {
    at<u16>(a1, 48) = 0;
    v6 = P((f32*)gc<u8>(0x802FCD98));
    v7 = 320.0f;
    v8 = 0;
    v9 = 160.0f;
    v10 = 32.0f;
    v11 = 0.0f;
    do
    {
      v12 = mem<f32>(v6 + (1));
      v13 = mem<f32>(v6 + (2));
      v42 = mem<f32>(v6);
      v43 = v12;
      v44 = v13;
      rot_trans_vect(P((u8*)&v42), P((u8*)&v42), P(a1 + 52));
      get2d_adr(P(&v41), P(&v40), v42, v43, v44);
      v14 = get_sqrt((f32)((f32)((f32)((f32)v7 - v41) * (f32)((f32)v7 - v41)) + (f32)((f32)((f32)v9 - v40) * (f32)((f32)v9 - v40))));
      if ( (f32)((f32)v10 - (f32)v14) > v11 )
        at<u16>(a1, 48) = P(v8 + 1);
      ++v8;
      v6 += 7;
    }
    while ( v8 < 9 );
  }
  at<u16>(a1, 30) -= 2;
  unit_matrix(P(a1 + 100));
  rot_z_matrix(at<u16>(a1, 34) + at<u16>(a1, 30), P(a1 + 100));
  rot_x_matrix(at<u16>(a1, 28), P(a1 + 100));
  trans_matrix(at<f32>(a1, 16), at<f32>(a1, 20), at<f32>(a1, 24), P(a1 + 100));
  v15 = name2id("base7");
  disp_mdl2(P(a1 + 100), v15, 0xFFFFFFFF, 4, 19, 0, 0.0f, 0.0f, 0);
  unit_matrix(P(a1 + 52));
  rot_z_matrix(at<u16>(a1, 34), P(a1 + 52));
  rot_x_matrix(at<u16>(a1, 28), P(a1 + 52));
  trans_matrix(at<f32>(a1, 16), at<f32>(a1, 20), at<f32>(a1, 24), P(a1 + 52));
  v16 = name2id("base_8");
  disp_mdl(P(a1 + 52), v16, 0, 0, 0);
  v17 = name2id("base6");
  disp_mdl(P(a1 + 52), v17, 0, 0, 0);
  v18 = name2id("base4");
  disp_mdl(P(a1 + 52), v18, 0, 0, 0);
  v19 = name2id("base3");
  disp_mdl(P(a1 + 52), v19, 0, 0, 0);
  v20 = name2id("base2");
  disp_mdl(P(a1 + 52), v20, 0, 0, 0);
  v21 = name2id("base1");
  disp_mdl(P(a1 + 52), v21, 0, 0, 0);
  disp_panel(0, 0, 640, 448, 0x115BFFu, 17, -1);
  v22 = P((u8*)&G<u8>(0x80530F90));
  v23 = 0;
  v24 = P((char **)gc<u8>(0x802FCD98));
  do
  {
    unit_matrix(P(v22));
    rot_z_matrix(at<u16>(a1, 34), P(v22));
    rot_x_matrix(at<u16>(a1, 28), P(v22));
    trans_matrix(at<f32>(a1, 16), at<f32>(a1, 20), at<f32>(a1, 24), P(v22));
    if ( v23 + 1 < g_scenario )
    {
      if ( at<s16>(a1, 48) == v23 + 1 )
      {
        v26 = name2id(P(mem<u32>(v24 + (4))));
        disp_mdl(P(a1 + 52), v26, 0, 0, 0);
      }
      else
      {
        v27 = name2id(P(mem<u32>(v24 + (5))));
        disp_mdl(P(a1 + 52), v27, 0, 0, 0);
        v28 = name2id(P(mem<u32>(v24 + (5))));
        disp_obj(P(a1 + 52), v28, 0xF4ECFFu, 20, -2);
      }
    }
    else
    {
      v25 = name2id(P(mem<u32>(v24 + (6))));
      disp_mdl(P(a1 + 52), v25, 0, 0, 0);
    }
    ++v23;
    v24 += 7;
    v22 += 48;
  }
  while ( v23 < 9 );
  v29 = at<s16>(a1, 48);
  if ( (u16)v29 )
  {
    if ( v29 < g_scenario )
    {
      v31 = name2id("worldmap");
      print_mes2(160, 32, 0, 160, 48, v31, v29, 4);
    }
    else
    {
      v30 = name2id("worldmap");
      print_mes2(160, 32, 0, 160, 48, v30, 11, 4);
    }
    disp_sprite(32, 32, 532, 0xFFFFFFFF, 18, 5, nullptr);
    if ( at<u16>(a1, 44) == 112 )
      Se_On(0, 532, 0);
    v32 = at<s16>(a1, 44);
    if ( v32 < 320 )
      at<u16>(a1, 44) = P(v32 + 32);
  }
  else
  {
    if ( at<u16>(a1, 44) == 320 )
      Se_On(0, 533, 0);
    v33 = at<s16>(a1, 44);
    if ( v33 > 112 )
      at<u16>(a1, 44) = P(v33 - 32);
  }
  if ( at<s16>(a1, 44) > 320 )
    at<u16>(a1, 44) = 320;
  if ( at<s16>(a1, 44) < 112 )
    at<u16>(a1, 44) = 112;
  G<f32>(0x80531170) = 320.0f;
  G<f32>(0x80531174) = 0.0f;
  G<f32>(0x80531178) = 0.0f;
  G<s32>(0x8053117C) = 505950848;
  G<f32>(0x80531180) = 1.0f;
  G<f32>(0x80531184) = 0.0f;
  G<f32>(0x80531188) = 320.0f;
  G<f32>(0x8053118C) = 224.0f;
  G<f32>(0x80531190) = 0.0f;
  G<s32>(0x80531194) = 0;
  G<f32>(0x80531198) = 1.0f;
  G<f32>(0x8053119C) = 1.0f;
  G<f32>(0x805311A0) = 0.0f;
  G<f32>(0x805311A4) = 0.0f;
  G<f32>(0x805311A8) = 0.0f;
  G<s32>(0x805311AC) = 843474048;
  G<f32>(0x805311B0) = 0.0f;
  G<f32>(0x805311B4) = 0.0f;
  G<f32>(0x805311B8) = 0.0f;
  G<f32>(0x805311BC) = 224.0f;
  G<f32>(0x805311C0) = 0.0f;
  G<s32>(0x805311C4) = 128;
  G<f32>(0x805311C8) = 0.0f;
  G<f32>(0x805311CC) = 1.0f;
  G<f32>(0x805311D0) = 320.0f;
  G<f32>(0x805311D4) = 0.0f;
  G<f32>(0x805311D8) = 0.0f;
  G<s32>(0x805311DC) = 505950848;
  G<f32>(0x805311E0) = 0.0f;
  G<f32>(0x805311E4) = 0.0f;
  G<f32>(0x805311E8) = 640.0f;
  G<f32>(0x805311EC) = 0.0f;
  G<f32>(0x805311F0) = 0.0f;
  G<s32>(0x805311F4) = 337520768;
  G<f32>(0x805311F8) = 1.0f;
  G<f32>(0x805311FC) = 0.0f;
  G<f32>(0x80531200) = 320.0f;
  G<f32>(0x80531204) = 224.0f;
  G<f32>(0x80531208) = 0.0f;
  G<s32>(0x8053120C) = 0;
  G<f32>(0x80531210) = 0.0f;
  G<f32>(0x80531214) = 1.0f;
  G<f32>(0x80531218) = 640.0f;
  G<f32>(0x8053121C) = 224.0f;
  G<f32>(0x80531220) = 0.0f;
  G<s32>(0x80531224) = 128;
  G<f32>(0x80531228) = 1.0f;
  G<f32>(0x8053122C) = 1.0f;
  G<f32>(0x80531230) = 0.0f;
  G<f32>(0x80531234) = 224.0f;
  G<f32>(0x80531238) = 0.0f;
  G<s32>(0x8053123C) = 128;
  G<f32>(0x80531240) = 0.0f;
  G<f32>(0x80531244) = 0.0f;
  G<f32>(0x80531248) = 320.0f;
  G<f32>(0x8053124C) = 224.0f;
  G<f32>(0x80531250) = 0.0f;
  G<s32>(0x80531254) = 0;
  G<f32>(0x80531258) = 1.0f;
  G<f32>(0x8053125C) = 0.0f;
  G<f32>(0x80531260) = 0.0f;
  G<f32>(0x80531264) = 448.0f;
  G<f32>(0x80531268) = 0.0f;
  G<s32>(0x8053126C) = 128;
  G<f32>(0x80531270) = 0.0f;
  G<f32>(0x80531274) = 1.0f;
  G<f32>(0x80531278) = 320.0f;
  G<f32>(0x8053127C) = 448.0f;
  G<f32>(0x80531280) = 0.0f;
  G<s32>(0x80531284) = 128;
  G<f32>(0x80531288) = 1.0f;
  G<f32>(0x8053128C) = 1.0f;
  G<f32>(0x80531290) = 640.0f;
  G<f32>(0x80531294) = 224.0f;
  G<f32>(0x80531298) = 0.0f;
  G<s32>(0x8053129C) = 128;
  G<f32>(0x805312A0) = 1.0f;
  G<f32>(0x805312A4) = 0.0f;
  G<f32>(0x805312A8) = 640.0f;
  G<f32>(0x805312AC) = 448.0f;
  G<f32>(0x805312B0) = 0.0f;
  G<s32>(0x805312B4) = 128;
  G<f32>(0x805312B8) = 1.0f;
  G<f32>(0x805312BC) = 1.0f;
  G<f32>(0x805312C0) = 320.0f;
  G<f32>(0x805312C4) = 224.0f;
  G<f32>(0x805312C8) = 0.0f;
  G<s32>(0x805312CC) = 0;
  G<f32>(0x805312D0) = 0.0f;
  G<f32>(0x805312D4) = 0.0f;
  G<f32>(0x805312D8) = 320.0f;
  G<f32>(0x805312DC) = 448.0f;
  G<f32>(0x805312E0) = 0.0f;
  G<s32>(0x805312E4) = 128;
  G<f32>(0x805312E8) = 0.0f;
  G<f32>(0x805312EC) = 1.0f;
  v34 = name2id("white");
  disp_free_sprite(P((u8*)&G<f32>(0x80531170)), 4, v34, 20, 6);
  return result;
}

// 800803A4 worldmap__FP7task_st
void worldmap(task_st* t) {
    alignas(8) u8 frame_[2312] = {};  // original stack layout
    MATRIX (&v35)[48] = *reinterpret_cast<MATRIX (*)[48]>(frame_ + 8);
    f64& v36 = *reinterpret_cast<f64*>(frame_ + 56);
    f64& v37 = *reinterpret_cast<f64*>(frame_ + 64);
    f64& v38 = *reinterpret_cast<f64*>(frame_ + 72);
    f64& v39 = *reinterpret_cast<f64*>(frame_ + 80);
    f64& v40 = *reinterpret_cast<f64*>(frame_ + 88);
    f64& v41 = *reinterpret_cast<f64*>(frame_ + 96);
    f64& v42 = *reinterpret_cast<f64*>(frame_ + 104);
    s64& v43 = *reinterpret_cast<s64*>(frame_ + 112);
    s64& v44 = *reinterpret_cast<s64*>(frame_ + 120);
    u8* v2 = nullptr;
    f64 v3 = 0;
    f64 v4 = 0;
    s32 v5 = 0;
    u64 v6 = 0;
    s32 v7 = 0;
    u64 v8 = 0;
    u64 v9 = 0;
    s16 v10 = 0;
    f64 v11 = 0;
    s16 v12 = 0;
    f64 v13 = 0;
    s16 v14 = 0;
    s16 v15 = 0;
    s16 v16 = 0;
    s16 v17 = 0;
    s16 v18 = 0;
    u32 v19 = 0;
    u32 v20 = 0;
    s32 v21 = 0;
    f64 v22 = 0;
    s32 v23 = 0;
    u64 v24 = 0;
    s32 v25 = 0;
    s16 v26 = 0;
    u64 v27 = 0;
    s32 v28 = 0;
    s16 v29 = 0;
    u64 v30 = 0;
    s32 v31 = 0;
    s32 v32 = 0;
    u64 v33 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = P(a1 + 24);
  switch ( mem<u8>(a1 + 24) )
  {
    case 0u:
      set_fog(300000.0f, 300000.0f, 0, 1);
      if ( g_language )
      {
        if ( g_language == 1 )
          load_arc(17);
        else
          load_arc(18);
      }
      else
      {
        load_arc(16);
      }
      a1 = P((u32)*v2);
      *v2 = (u8)a1 + 1;
      return;
    case 1u:
      a1 = P((u32)arc_sync(0));
      if ( !a1 )
      {
        v3 = 0.0f;
        v4 = -3100.0f;
        at<f32>(v2, 16) = 0.0f;
        at<f32>(v2, 20) = v4;
        at<f32>(v2, 24) = v3;
        at<u16>(v2, 28) = -350;
        at<u32>(v2, 32) = 5;
        at<u16>(v2, 48) = 0;
        at<u16>(v2, 42) = 12;
        at<u16>(v2, 44) = 112;
        at<u16>(v2, 46) = 60;
        at<u16>(v2, 36) = -9544;
        set_fade_in();
        a1 = P((u32)*v2);
        *v2 = (u8)a1 + 1;
      }
      return;
    case 2u:
      if ( g_resetRequest )
      {
        set_fade_out();
        *v2 = 11;
      }
      if ( (g_pad[0].trig & 0x100) != 0 )
      {
        v5 = at<s16>(v2, 48);
        if ( (u16)v5 && v5 < g_scenario )
        {
          t->child_done = 0;
          v6 = name2id("worldmap");
          make_kaiwawin(v6, at<u16>(v2, 48) + 11, P(t));
          *v2 = 3;
          disp_wld_world(P(v2));
          disp_sprite(0, 0, 530, 0xFFFFFFFF, 17, 5, nullptr);
          G<f32>(0x805312F0) = 160.0f;
          G<f32>(0x805312F8) = 0.0f;
          G<f32>(0x805312F4) = 64.0f;
          G<s32>(0x805312FC) = -1;
          G<f32>(0x80531300) = 160.0f;
          G<f32>(0x80531304) = 160.0f;
          G<f32>(0x80531308) = 0.0f;
          G<s32>(0x8053130C) = -1;
          G<f32>(0x80531310) = 160.0f;
          G<f32>(0x80531314) = 160.0f;
          G<f32>(0x80531318) = 0.0f;
          G<s32>(0x8053131C) = -1;
          v7 = at<s16>(v2, 44);
          v36 = (320 - v7 / 2) ^ 0x80000000;
          v38 = (160 - v7 / 2) ^ 0x80000000;
          v39 = (v7 / 2 + 320) ^ 0x80000000;
          v40 = (u32)(s64)(v38);
          v41 = (u32)(s64)(v36);
          v42 = (v7 / 2 + 160) ^ 0x80000000;
          G<f32>(0x80531320) = (f64)(s32)(((u32)(s64)(v36)) ^ 0x80000000);
          G<f32>(0x80531324) = 160.0f;
          G<f32>(0x80531328) = 0.0f;
          G<s32>(0x8053132C) = -1;
          G<f32>(0x80531330) = (f64)(s32)(((u32)(s64)(v36)) ^ 0x80000000);
          G<f32>(0x80531334) = (f64)(s32)(((u32)(s64)(v38)) ^ 0x80000000);
          G<f32>(0x80531338) = 0.0f;
          G<s32>(0x8053133C) = -1;
          G<f32>(0x80531340) = 0.0f;
          G<f32>(0x80531344) = 0.0f;
          G<f32>(0x80531348) = (f64)(s32)(((u32)(s64)(v39)) ^ 0x80000000);
          G<f32>(0x8053134C) = (f64)(s32)(((u32)(s64)(v40)) ^ 0x80000000);
          G<f32>(0x80531350) = 0.0f;
          G<s32>(0x80531354) = -1;
          G<f32>(0x80531358) = 1.0f;
          G<f32>(0x8053135C) = 0.0f;
          G<f32>(0x80531360) = (f64)(s32)(((u32)(s64)(v41)) ^ 0x80000000);
          G<f32>(0x80531364) = (f64)(s32)(((u32)(s64)(v42)) ^ 0x80000000);
          G<f32>(0x80531368) = 0.0f;
          G<s32>(0x8053136C) = -1;
          G<f32>(0x80531370) = 0.0f;
          G<f32>(0x80531374) = 1.0f;
          v43 = (u32)(s64)(v39);
          v44 = (u32)(s64)(v42);
          G<f32>(0x80531380) = 0.0f;
          G<s32>(0x80531384) = -1;
          G<f32>(0x80531378) = (f64)(s32)(((u32)(s64)(v43)) ^ 0x80000000);
          G<f32>(0x8053137C) = (f64)(s32)(((u32)(s64)(v44)) ^ 0x80000000);
          G<f32>(0x80531388) = 1.0f;
          G<f32>(0x8053138C) = 1.0f;
          v8 = name2id("maru");
          return disp_free_sprite(P((u8*)&G<f32>(0x80531330)), 1, v8, 18, 5);
        }
      }
      else if ( (g_pad[0].trig & 0x200) != 0 )
      {
        t->child_done = 0;
        v9 = name2id("worldmap");
        make_kaiwawin(v9, 23, P(t));
        *v2 = 4;
      }
      if ( (&G<s16>(0x80478588))[0] > 1 )
      {
        v10 = (&G<s16>(0x80478588))[0];
        if ( (&G<s16>(0x80478588))[0] > 5 )
          v10 = 5;
        v11 = get_cos(g_pad[0].stickAngle);
        v44 = v10 ^ 0x80000000;
        v12 = at<u16>(v2, 28);
        v43 = (s32)(f32)((f32)((f64)(s32)(((u32)(s64)(v44)) ^ 0x80000000)) * (f32)v11);
        at<u16>(v2, 28) = P(v12 + v43);
        v13 = get_sin(g_pad[0].stickAngle);
        v42 = v10 ^ 0x80000000;
        v14 = static_cast<u16>(at<u32>(v2, 32) >> 0);
        v41 = (s32)(f32)((f32)((f64)(s32)(((u32)(s64)(v42)) ^ 0x80000000)) * (f32)v13);
        at<u32>(v2, 32) = static_cast<u32>((at<u32>(v2, 32) & ~(0xFFFFu << 0)) | ((static_cast<u32>(static_cast<u16>(P(v14 - (u16)(s64)(v41)))) & 0xFFFFu) << 0));
      }
      if ( (g_pad[1].trig & 8) != 0 )
      {
        v15 = at<u16>(v2, 46) + 1;
        at<u16>(v2, 46) = P(v15);
        if ( v15 > 100 )
          at<u16>(v2, 46) = 100;
      }
      else if ( (g_pad[1].trig & 4) != 0 )
      {
        v16 = at<u16>(v2, 46) - 1;
        at<u16>(v2, 46) = P(v16);
        if ( v16 <= 10 )
          at<u16>(v2, 46) = 10;
      }
      if ( (g_pad[1].held & 0x40) != 0 )
      {
        at<f32>(v2, 20) = at<f32>(v2, 20) + 100.0f;
      }
      else if ( (g_pad[1].held & 0x20) != 0 )
      {
        at<f32>(v2, 20) = at<f32>(v2, 20) - 100.0f;
      }
      if ( g_pad[1].cstickLevel )
      {
        if ( g_pad[1].cstickAngle < -8192 || g_pad[1].cstickAngle > 0x2000 )
        {
          if ( g_pad[1].cstickAngle <= -24576 || g_pad[1].cstickAngle >= 24576 )
          {
            v18 = at<u16>(v2, 36) + 182;
            at<u16>(v2, 36) = P(v18);
            if ( v18 > 0x2000 )
              at<u16>(v2, 36) = 0x2000;
          }
        }
        else
        {
          v17 = at<u16>(v2, 36) - 182;
          at<u16>(v2, 36) = P(v17);
          if ( v17 < -16384 )
            at<u16>(v2, 36) = -16384;
        }
        if ( g_pad[1].cstickAngle >= 0x2000 && g_pad[1].cstickAngle <= 24576 )
          at<u16>(v2, 38) -= 182;
        if ( g_pad[1].cstickAngle <= -8192 && g_pad[1].cstickAngle >= -24576 )
          at<u16>(v2, 38) += 182;
      }
      v19 = static_cast<s16>(at<u32>(v2, 32) >> 0) ^ 0x80000000;
      v44 = (u32)(v19);
      if ( (f64)(s32)(((u32)(s64)(v44)) ^ 0x80000000) <= 1000.0 )
      {
        v44 = (u32)(v19);
        if ( (f64)(s32)(((u32)(s64)(v44)) ^ 0x80000000) < -1000.0 )
          at<u32>(v2, 32) = static_cast<u32>((at<u32>(v2, 32) & ~(0xFFFFu << 0)) | ((static_cast<u32>(static_cast<u16>(-1000)) & 0xFFFFu) << 0));
      }
      else
      {
        at<u32>(v2, 32) = static_cast<u32>((at<u32>(v2, 32) & ~(0xFFFFu << 0)) | ((static_cast<u32>(static_cast<u16>(1000)) & 0xFFFFu) << 0));
      }
      v20 = at<s16>(v2, 28) ^ 0x80000000;
      v44 = (u32)(v20);
      if ( (f64)(s32)(((u32)(s64)(v44)) ^ 0x80000000) <= 500.0 )
      {
        v44 = (u32)(v20);
        if ( (f64)(s32)(((u32)(s64)(v44)) ^ 0x80000000) < -1500.0 )
          at<u16>(v2, 28) = -1500;
      }
      else
      {
        at<u16>(v2, 28) = 500;
      }
      unit_matrix(P(v35));
      rot_x_matrix(at<u16>(v2, 36), P(v35));
      trans_matrix(0.0f, -160000.0f, 0.0f, P(v35));
      v21 = at<s16>(v2, 46);
      v44 = ((v21 / 2) << 16) ^ 0x80000000;
      v43 = (s32)(((f64)(s32)(((u32)(s64)(v44)) ^ 0x80000000)) / 360.0);
      v22 = get_tan(v43);
      set_camera(P(v35), (f32)(448.0f / (f32)(2.0f * (f32)v22)));
      a1 = P((u32)disp_wld_world(P(v2)));
      if ( (g_pad[1].held & 0x100) == 0 )
      {
        disp_sprite(0, 0, 530, 0xFFFFFFFF, 17, 5, nullptr);
        G<f32>(0x805312F0) = 160.0f;
        G<f32>(0x805312F8) = 0.0f;
        G<f32>(0x805312F4) = 64.0f;
        G<s32>(0x805312FC) = -1;
        G<f32>(0x80531300) = 160.0f;
        G<f32>(0x80531304) = 160.0f;
        G<f32>(0x80531308) = 0.0f;
        G<s32>(0x8053130C) = -1;
        G<f32>(0x80531310) = 160.0f;
        G<f32>(0x80531314) = 160.0f;
        G<f32>(0x80531318) = 0.0f;
        G<s32>(0x8053131C) = -1;
        v23 = at<s16>(v2, 44);
        v44 = (320 - v23 / 2) ^ 0x80000000;
        v43 = (u32)((u32)v44);
        v42 = (160 - v23 / 2) ^ 0x80000000;
        v41 = (v23 / 2 + 320) ^ 0x80000000;
        v40 = (u32)(s64)(v42);
        v39 = v44;
        v38 = (v23 / 2 + 160) ^ 0x80000000;
        G<f32>(0x80531320) = (f64)(s32)(((u32)(s64)(v44)) ^ 0x80000000);
        G<f32>(0x80531324) = 160.0f;
        G<f32>(0x80531328) = 0.0f;
        G<s32>(0x8053132C) = -1;
        G<f32>(0x80531330) = (f64)(s32)(((u32)(s64)(v43)) ^ 0x80000000);
        G<f32>(0x80531334) = (f64)(s32)(((u32)(s64)(v42)) ^ 0x80000000);
        G<f32>(0x80531338) = 0.0f;
        G<s32>(0x8053133C) = -1;
        G<f32>(0x80531340) = 0.0f;
        G<f32>(0x80531344) = 0.0f;
        G<f32>(0x80531348) = (f64)(s32)(((u32)(s64)(v41)) ^ 0x80000000);
        G<f32>(0x8053134C) = (f64)(s32)(((u32)(s64)(v40)) ^ 0x80000000);
        G<f32>(0x80531350) = 0.0f;
        G<s32>(0x80531354) = -1;
        G<f32>(0x80531358) = 1.0f;
        G<f32>(0x8053135C) = 0.0f;
        G<f32>(0x80531360) = (f64)(s32)(((u32)(s64)(v39)) ^ 0x80000000);
        G<f32>(0x80531364) = (f64)(s32)(((u32)(s64)(v38)) ^ 0x80000000);
        G<f32>(0x80531368) = 0.0f;
        G<s32>(0x8053136C) = -1;
        G<f32>(0x80531370) = 0.0f;
        G<f32>(0x80531374) = 1.0f;
        v37 = (u32)(s64)(v41);
        v36 = (u32)(s64)(v38);
        G<f32>(0x80531380) = 0.0f;
        G<s32>(0x80531384) = -1;
        G<f32>(0x80531378) = (f64)(s32)(((u32)(s64)(v37)) ^ 0x80000000);
        G<f32>(0x8053137C) = (f64)(s32)(((u32)(s64)(v36)) ^ 0x80000000);
        G<f32>(0x80531388) = 1.0f;
        G<f32>(0x8053138C) = 1.0f;
        v24 = name2id("maru");
        return disp_free_sprite(P((u8*)&G<f32>(0x80531330)), 1, v24, 18, 5);
      }
      return;
    case 3u:
      v25 = mem<u32>(a1 + 16);
      switch ( v25 )
      {
        case 1:
          *v2 = 2;
          break;
        case 2:
          set_fade_out();
          *v2 = 5;
          break;
        case 3:
          *v2 = 2;
          break;
        default:
          if ( v25 >= 100 )
          {
            mem<u32>(a1 + 16) = 0;
            v26 = v25 - 100;
            v27 = name2id("worldmap");
            make_kaiwawin(v27, v26, P(t));
          }
          break;
      }
      goto LABEL_98;
    case 4u:
      v28 = mem<u32>(a1 + 16);
      switch ( v28 )
      {
        case 1:
          *v2 = 2;
          break;
        case 2:
          set_fade_out();
          *v2 = 12;
          break;
        case 3:
          *v2 = 2;
          break;
        default:
          if ( v28 >= 100 )
          {
            mem<u32>(a1 + 16) = 0;
            v29 = v28 - 100;
            v30 = name2id("worldmap");
            make_kaiwawin(v30, v29, P(t));
          }
          break;
      }
      goto LABEL_98;
    case 5u:
      if ( check_fade() )
        goto LABEL_98;
      flag_off(385);
      flag_off(386);
      flag_off(387);
      flag_off(388);
      flag_off(389);
      flag_off(390);
      flag_off(391);
      flag_off(392);
      v31 = at<s16>(v2, 48);
      switch ( v31 )
      {
        case 1:
          flag_on(385);
          break;
        case 3:
          flag_on(386);
          break;
        case 4:
          flag_on(387);
          break;
        case 5:
          flag_on(388);
          break;
        case 6:
          flag_on(389);
          break;
        case 7:
          flag_on(390);
          break;
        case 8:
          flag_on(391);
          break;
        case 9:
          flag_on(392);
          break;
      }
      g_gameMode = 7;
      g_gameMode2 = 132430;
      mem<u32>(t->at<u32>(12) + 16) = 1;
      return kill_task(P(t));
    case 0xBu:
      a1 = P((u32)check_fade());
      if ( !a1 )
      {
        mem<u32>(t->at<u32>(12) + 16) = 1;
        return kill_task(P(t));
      }
      return;
    case 0xCu:
      if ( check_fade() )
      {
LABEL_98:
        disp_wld_world(P(v2));
        disp_sprite(0, 0, 530, 0xFFFFFFFF, 17, 5, nullptr);
        G<f32>(0x805312F0) = 160.0f;
        G<f32>(0x805312F8) = 0.0f;
        G<f32>(0x805312F4) = 64.0f;
        G<s32>(0x805312FC) = -1;
        G<f32>(0x80531300) = 160.0f;
        G<f32>(0x80531304) = 160.0f;
        G<f32>(0x80531308) = 0.0f;
        G<s32>(0x8053130C) = -1;
        G<f32>(0x80531310) = 160.0f;
        G<f32>(0x80531314) = 160.0f;
        G<f32>(0x80531318) = 0.0f;
        G<s32>(0x8053131C) = -1;
        v32 = at<s16>(v2, 44);
        v44 = (320 - v32 / 2) ^ 0x80000000;
        v42 = (160 - v32 / 2) ^ 0x80000000;
        v41 = (v32 / 2 + 320) ^ 0x80000000;
        v40 = (u32)(s64)(v42);
        v39 = v44;
        v38 = (v32 / 2 + 160) ^ 0x80000000;
        G<f32>(0x80531320) = (f64)(s32)(((u32)(s64)(v44)) ^ 0x80000000);
        G<f32>(0x80531324) = 160.0f;
        G<f32>(0x80531328) = 0.0f;
        G<s32>(0x8053132C) = -1;
        G<f32>(0x80531330) = (f64)(s32)(((u32)v44) ^ 0x80000000);
        G<f32>(0x80531334) = (f64)(s32)(((u32)(s64)(v42)) ^ 0x80000000);
        G<f32>(0x80531338) = 0.0f;
        G<s32>(0x8053133C) = -1;
        G<f32>(0x80531340) = 0.0f;
        G<f32>(0x80531344) = 0.0f;
        G<f32>(0x80531348) = (f64)(s32)(((u32)(s64)(v41)) ^ 0x80000000);
        G<f32>(0x8053134C) = (f64)(s32)(((u32)(s64)(v40)) ^ 0x80000000);
        G<f32>(0x80531350) = 0.0f;
        G<s32>(0x80531354) = -1;
        G<f32>(0x80531358) = 1.0f;
        G<f32>(0x8053135C) = 0.0f;
        G<f32>(0x80531360) = (f64)(s32)(((u32)(s64)(v39)) ^ 0x80000000);
        G<f32>(0x80531364) = (f64)(s32)(((u32)(s64)(v38)) ^ 0x80000000);
        G<f32>(0x80531368) = 0.0f;
        G<s32>(0x8053136C) = -1;
        G<f32>(0x80531370) = 0.0f;
        G<f32>(0x80531374) = 1.0f;
        v37 = (u32)(s64)(v41);
        v36 = (u32)(s64)(v38);
        G<f32>(0x80531380) = 0.0f;
        G<s32>(0x80531384) = -1;
        G<f32>(0x80531378) = (f64)(s32)(((u32)(s64)(v37)) ^ 0x80000000);
        G<f32>(0x8053137C) = (f64)(s32)(((u32)(s64)(v36)) ^ 0x80000000);
        G<f32>(0x80531388) = 1.0f;
        G<f32>(0x8053138C) = 1.0f;
        v33 = name2id("maru");
        return disp_free_sprite(P((u8*)&G<f32>(0x80531330)), 1, v33, 18, 5);
      }
      else
      {
        g_gameMode = 7;
        mem<u32>(t->at<u32>(12) + 16) = 1;
        return kill_task(P(t));
      }
    default:
      return;
  }
}

// 8008181C make_worldmap__FP7task_st
void make_worldmap(task_st* t) {
    u8* task__FPFP7task_st_vP7task_stUl = nullptr;

  task__FPFP7task_st_vP7task_stUl = P((u8*)make_task(worldmap, P(t), 0x24200000u));
  clear_chr_info();
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 24) = 0;
  return;
}
