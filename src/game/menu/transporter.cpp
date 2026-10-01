// transporter.o: draft translation, see work/tools/dec2cpp.py.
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

// 80081864 airbus__FP7task_st
void airbus(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    u64 v10 = 0;

  switch ( t->at<u8>(24) )
  {
    case 0u:
      if ( check_on( (f32)(t->at<f32>(44) - 2000.0f), (f32)(t->at<f32>(48) - 2000.0f), (f32)(2000.0f + t->at<f32>(44)), (f32)(2000.0f + t->at<f32>(48))) )
      {
        g_plMode = 2;
        g_plStep = 0;
        if ( check_flag(745) )
        {
          Se_On(0, 301, 0);
          g_plX = 300000.0f;
          g_plZ = 300000.0f;
          g_plCollide = 0;
          flag_off(745);
          mem<u16>(t->at<u32>(144) + 8) = 5;
          mem<u16>(t->at<u32>(144) + 12) = 0;
          mem<u16>(t->at<u32>(144) + 14) = 0;
          set_chr_anim(P(t->at<u32>(144)));
          t->at<u32>(32) = 0;
          t->at<u16>(58) = P(g_area == 4);
          t->at<u8>(24) = 10;
        }
        else
        {
          flag_on(745);
          mem<u16>(t->at<u32>(144) + 8) = 1;
          mem<u16>(t->at<u32>(144) + 12) = 0;
          mem<u16>(t->at<u32>(144) + 14) = 0;
          set_chr_anim(P(t->at<u32>(144)));
          t->at<u32>(32) = 0;
          t->at<u16>(58) = P(g_area != 4);
          ++t->at<u8>(24);
        }
      }
      break;
    case 1u:
      if ( t->at<u16>(40) == 10 )
        eventeye_on( 0, -23100.0f, -5150.0f, -54110.0f, -22100.0f, -3550.0f, -57500.0f, 54);
      else
        eventeye_on( 0, 31350.0f, -1650.0f, 5000.0f, 34300.0f, -450.0f, 7000.0f, 54);
      if ( t->at<u32>(32) == 70 )
        Se_On(0, 298, 0);
      v2 = t->at<u32>(32);
      t->at<u32>(32) = P(v2 + 1);
      if ( v2 > 120 )
      {
        if ( t->at<u16>(40) == 10 )
        {
          g_plTargetX = -22500.0f;
          g_plTargetZ = -62500.0f;
        }
        else
        {
          g_plTargetX = 39000.0f;
          g_plTargetZ = 8000.0f;
        }
        g_plMode = 3;
        g_plStep = 0;
        t->at<u32>(32) = 0;
        ++t->at<u8>(24);
      }
      if ( (g_pad[0].trig & 0x1000) != 0 )
        t->at<u8>(24) = 14;
      break;
    case 2u:
      if ( t->at<u16>(40) == 10 )
        eventeye_on( 0, -23100.0f, -5150.0f, -54110.0f, -22100.0f, -3550.0f, -57500.0f, 54);
      else
        eventeye_on( 0, 31350.0f, -1650.0f, 5000.0f, 34300.0f, -450.0f, 7000.0f, 54);
      if ( g_plMode == 2 )
      {
        mem<u16>(t->at<u32>(144) + 8) = 2;
        mem<u16>(t->at<u32>(144) + 12) = 0;
        mem<u16>(t->at<u32>(144) + 14) = 0;
        set_chr_anim(P(t->at<u32>(144)));
        t->at<u32>(32) = 0;
        ++t->at<u8>(24);
      }
      if ( (g_pad[0].trig & 0x1000) != 0 )
        t->at<u8>(24) = 14;
      break;
    case 3u:
      if ( t->at<u16>(40) == 10 )
        eventeye_on( 0, -23100.0f, -5150.0f, -54110.0f, -22100.0f, -3550.0f, -57500.0f, 54);
      else
        eventeye_on( 0, 31350.0f, -1650.0f, 5000.0f, 34300.0f, -450.0f, 7000.0f, 54);
      if ( t->at<u32>(32) == 20 )
        Se_On(0, 299, 0);
      v3 = t->at<u32>(32);
      t->at<u32>(32) = P(v3 + 1);
      if ( v3 > 120 )
      {
        g_plX = 300000.0f;
        g_plZ = 300000.0f;
        g_plCollide = 0;
        Se_On(0, 300, 0);
        if ( t->at<u16>(40) == 10 )
          mem<u16>(t->at<u32>(144) + 8) = 3;
        else
          mem<u16>(t->at<u32>(144) + 8) = 4;
        mem<u16>(t->at<u32>(144) + 12) = 0;
        mem<u16>(t->at<u32>(144) + 14) = 0;
        set_chr_anim(P(t->at<u32>(144)));
        t->at<u32>(32) = 0;
        ++t->at<u8>(24);
      }
      if ( (g_pad[0].trig & 0x1000) != 0 )
        t->at<u8>(24) = 14;
      break;
    case 4u:
      if ( t->at<u16>(40) == 10 )
        eventeye_on( 0, -23100.0f, -5150.0f, -54110.0f, -22100.0f, -3550.0f, -57500.0f, 54);
      else
        eventeye_on( 0, 31350.0f, -1650.0f, 5000.0f, 34300.0f, -450.0f, 7000.0f, 54);
      v4 = t->at<u32>(32);
      t->at<u32>(32) = P(v4 + 1);
      if ( v4 > 60 )
      {
        last_door_flg_on();
        g_gameMode2 = t->at<u32>(52);
        mem<u32>(t->at<u32>(12) + 16) = 1;
      }
      if ( (g_pad[0].trig & 0x1000) != 0 )
        t->at<u8>(24) = 14;
      break;
    case 0xAu:
      if ( t->at<u16>(40) == 10 )
        eventeye_on( 0, -23100.0f, -5150.0f, -54110.0f, -22100.0f, -3550.0f, -57500.0f, 54);
      else
        eventeye_on( 0, 31350.0f, -1650.0f, 5000.0f, 34300.0f, -450.0f, 7000.0f, 54);
      v5 = t->at<u32>(32);
      t->at<u32>(32) = P(v5 + 1);
      if ( v5 > 120 )
      {
        if ( t->at<u16>(40) == 10 )
        {
          g_plX = -22500.0f;
          g_plYaw = 3640;
          g_plZ = -62500.0f;
        }
        else
        {
          g_plX = 39000.0f;
          g_plYaw = -16384;
          g_plZ = 8000.0f;
        }
        g_plCollide = 1;
        mem<u16>(t->at<u32>(144) + 8) = 1;
        mem<u16>(t->at<u32>(144) + 12) = 0;
        mem<u16>(t->at<u32>(144) + 14) = 0;
        set_chr_anim(P(t->at<u32>(144)));
        t->at<u32>(32) = 0;
        ++t->at<u8>(24);
      }
      if ( (g_pad[0].trig & 0x1000) != 0 )
        t->at<u8>(24) = 14;
      break;
    case 0xBu:
      if ( t->at<u16>(40) == 10 )
        eventeye_on( 0, -23100.0f, -5150.0f, -54110.0f, -22100.0f, -3550.0f, -57500.0f, 54);
      else
        eventeye_on( 0, 31350.0f, -1650.0f, 5000.0f, 34300.0f, -450.0f, 7000.0f, 54);
      if ( t->at<u32>(32) == 70 )
        Se_On(0, 298, 0);
      v6 = t->at<u32>(32);
      t->at<u32>(32) = P(v6 + 1);
      if ( v6 > 120 )
      {
        if ( t->at<u16>(40) == 10 )
        {
          g_plTargetX = -16000.0f;
          g_plTargetZ = -42000.0f;
        }
        else
        {
          g_plTargetX = 25000.0f;
          g_plTargetZ = 8000.0f;
        }
        g_plCollide = 1;
        g_plMode = 3;
        g_plStep = 0;
        t->at<u32>(32) = 0;
        ++t->at<u8>(24);
      }
      if ( (g_pad[0].trig & 0x1000) != 0 )
        t->at<u8>(24) = 14;
      break;
    case 0xCu:
      if ( t->at<u16>(40) == 10 )
        eventeye_on( 0, -23100.0f, -5150.0f, -54110.0f, -22100.0f, -3550.0f, -57500.0f, 54);
      else
        eventeye_on( 0, 31350.0f, -1650.0f, 5000.0f, 34300.0f, -450.0f, 7000.0f, 54);
      v7 = t->at<u32>(32);
      t->at<u32>(32) = P(v7 + 1);
      if ( v7 > 120 )
      {
        mem<u16>(t->at<u32>(144) + 8) = 2;
        mem<u16>(t->at<u32>(144) + 12) = 0;
        mem<u16>(t->at<u32>(144) + 14) = 0;
        set_chr_anim(P(t->at<u32>(144)));
        t->at<u32>(32) = 0;
        ++t->at<u8>(24);
      }
      if ( (g_pad[0].trig & 0x1000) != 0 )
        t->at<u8>(24) = 14;
      break;
    case 0xDu:
      if ( t->at<u16>(40) == 10 )
        eventeye_on( 0, -23100.0f, -5150.0f, -54110.0f, -22100.0f, -3550.0f, -57500.0f, 54);
      else
        eventeye_on( 0, 31350.0f, -1650.0f, 5000.0f, 34300.0f, -450.0f, 7000.0f, 54);
      if ( t->at<u32>(32) == 20 )
        Se_On(0, 299, 0);
      v8 = t->at<u32>(32);
      t->at<u32>(32) = P(v8 + 1);
      if ( v8 > 180 )
        ++t->at<u8>(24);
      if ( (g_pad[0].trig & 0x1000) != 0 )
        t->at<u8>(24) = 14;
      break;
    case 0xEu:
      if ( t->at<u16>(40) == 10 )
        eventeye_on( 0, -23100.0f, -5150.0f, -54110.0f, -22100.0f, -3550.0f, -57500.0f, 54);
      else
        eventeye_on( 0, 31350.0f, -1650.0f, 5000.0f, 34300.0f, -450.0f, 7000.0f, 54);
      last_door_flg_on();
      if ( t->at<u16>(58) )
      {
        if ( g_scenario != 9 || check_flag(1146) )
        {
          g_gameMode2 = 132175;
        }
        else
        {
          flag_on(1146);
          g_gameMode = 4;
          g_gameMode2 = 75;
        }
      }
      else
      {
        g_gameMode2 = 135759;
      }
      mem<u32>(t->at<u32>(12) + 16) = 1;
      ++t->at<u8>(24);
      break;
    case 0xFu:
      if ( t->at<u16>(40) == 10 )
        eventeye_on( 0, -23100.0f, -5150.0f, -54110.0f, -22100.0f, -3550.0f, -57500.0f, 54);
      else
        eventeye_on( 0, 31350.0f, -1650.0f, 5000.0f, 34300.0f, -450.0f, 7000.0f, 54);
      break;
    default:
      break;
  }
  if ( (s8)t->at<u8>(24) > 0 )
  {
    v9 = Stream_Check(2);
    if ( v9 )
      Stream_Stop_All();
  }
  do_chr_anim(P(t->at<u32>(144)));
  unit_matrix(P(&t->at<u8>(96)));
  rot_y_matrix(t->at<u16>(60), P(&t->at<u8>(96)));
  trans_matrix(t->at<f32>(44), t->at<f32>(64), t->at<f32>(48), P(&t->at<u8>(96)));
  v10 = name2id("d61");
  return disp_eob(P(&t->at<u8>(96)), P((u8*)(t->at<u32>(144) + 3864)), v10, 0xFFFFFFFF, 17, 13);
}

// 8008234C disp_wire_chr__Fffs
s32 disp_wire_chr(f64 a1, f64 a2, s16 a3) {
    u32 v8 = 0;
    u64 v9 = 0;
    s32 result = 0;

  unit_matrix(P(&G<u8>(0x803E75C4)));
  scale_matrix(a1, a2, a1, P(&G<u8>(0x803E75C4)));
  rot_y_matrix(g_plYaw + 0x8000, P(&G<u8>(0x803E75C4)));
  trans_matrix(g_plX, (f32)(g_plY - 5.0f), g_plZ, P(&G<u8>(0x803E75C4)));
  v8 = set_rgba(0xFF00FFu, (s16)(100 * a3) / 255);
  v9 = name2id("p00_enb");
  disp_eob(P(&G<u8>(0x803E75C4)), P((u8*)(((u32)(g_plChr)) + 3864)), v9, v8, 20, -2);
  return result;
}

// 8008247C trans__FP7task_st
void trans(task_st* t) {
    s16 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    s32 v16 = 0;
    u64 v17 = 0;
    u64 v18 = 0;
    s32 v19 = 0;
    f64 v20 = 0;
    f64 v21 = 0;
    f64 v22 = 0;
    f64 v23 = 0;
    s16 v24 = 0;
    u64 v25 = 0;
    f64 v26 = 0;
    f64 v27 = 0;
    f64 v28 = 0;
    s16 v29 = 0;
    s32 v30 = 0;
    f64 v31 = 0;
    s32 v32 = 0;
    f64 v33 = 0;
    s32 v34 = 0;
    f64 v35 = 0;
    s32 v36 = 0;
    s32 v37 = 0;
    f64 v38 = 0;
    u32 v39 = 0;
    s32 v40 = 0;
    f64 v41 = 0;
    s32 v42 = 0;
    f64 v43 = 0;
    f64 v44 = 0;
    u32 v45 = 0;
    s16 v46 = 0;
    s32 v47 = 0;
    f64 v48 = 0;
    f64 v49 = 0;
    f64 v50 = 0;
    f64 v51 = 0;
    u64 v52 = 0;
    s16 v53 = 0;
    f64 v54 = 0;
    f64 v55 = 0;
    u32 v56 = 0;
    u64 v57 = 0;
    u64 v58 = 0;
    u64 v59 = 0;
    u64 v61 = 0;
    u64 v62 = 0;

  v4 = 0;
  get_distance(t->at<f32>(44), t->at<f32>(48));
  v6 = v5;
  if ( v5 <= 1500.0f )
  {
    clg_floor_check(g_plX, g_plZ, P(&g_plY), nullptr, nullptr);
    v7 = (f32)(1500.0f - (f32)v6);
    if ( v7 > 300.0f )
      v7 = 300.0f;
    g_plY = g_plY - (f32)v7;
  }
  if ( !g_pauseCount )
    goto LABEL_20;
  v8 = t->at<u8>(24);
  if ( v8 == 10 || (u8)(v8 - 11) <= 1u || v8 == 13 )
  {
    eventeye_on( 1, t->at<f32>(80), t->at<f32>(84), t->at<f32>(88), g_plX, (f32)(g_plY - 1300.0f), g_plZ, 54);
    if ( t->at<u16>(40) == 3 )
    {
      eventeye_on(0, 41070.0f, -7250.0f, -32050.0f, 36340.0f, -6350.0f, -29620.0f, 54);
    }
    else if ( g_stage == 2 && g_area == 24 )
    {
      eventeye_on(0, 0.0f, -2450.0f, 3000.0f, 0.0f, -1800.0f, 6500.0f, 54);
    }
  }
  v9 = t->at<u8>(24);
  if ( v9 == 6 || v9 == 7 || v9 == 11 || v9 == 10 )
    v4 = 1;
  if ( v9 == 8 )
  {
LABEL_20:
    switch ( t->at<u8>(24) )
    {
      case 0u:
        if ( check_on( (f32)(t->at<f32>(44) - 500.0f), (f32)(t->at<f32>(48) - 500.0f), (f32)(500.0f + t->at<f32>(44)), (f32)(500.0f + t->at<f32>(48))) )
        {
          Se_On(0, 114, 0);
          Se_On(0, 116, 0);
          t->at<u16>(58) -= 728;
          t->at<u32>(100) = P(g_plFloorColor);
          g_plBlend = 19;
          v10 = t->at<u32>(100);
          g_plMode = 2;
          g_plStep = 0;
          g_plFloorColor = v10 & 0xFFFFFF00;
          g_plCollide = 0;
          t->at<u32>(32) = 0;
          v11 = get_sin(g_plYaw - 0x2000);
          t->at<f32>(80) = (f32)(3000.0f * (f32)v11) + t->at<f32>(44);
          v12 = get_cos(g_plYaw - 0x2000);
          v13 = 2000.0f;
          v14 = 1300.0f;
          t->at<f32>(88) = (f32)(3000.0f * (f32)v12) + t->at<f32>(48);
          t->at<f32>(84) = t->at<f32>(64) - (f32)v13;
          eventeye_on( 1, t->at<f32>(80), t->at<f32>(84), t->at<f32>(88), g_plX, (f32)(g_plY - (f32)v14), g_plZ, 54);
          t->at<f32>(68) = -2500.0f;
          t->at<u32>(268) = 3;
          if ( t->at<u16>(40) == 5 )
            make_efc(543, P(&t->at<u8>(104)), 0, P(&t->at<u8>(268)), P(t), 0.0f, 0.0f, 0.0f, 1.0f);
          else
            make_efc(78, P(&t->at<u8>(104)), 0, P(&t->at<u8>(268)), P(t), 0.0f, 0.0f, 0.0f, 1.0f);
          v15 = 2.0f;
          t->at<f32>(72) = 0.01f;
          t->at<f32>(76) = v15;
          if ( t->at<u16>(40) == 3 )
          {
            eventeye_on( 0, 41070.0f, -7250.0f, -32050.0f, 36340.0f, -6350.0f, -29620.0f, 54);
            t->at<u8>(25) = 1;
          }
          t->at<u8>(24) = 10;
        }
        else
        {
          entry_clg_circle(P(&t->at<u8>(248)));
          ++t->at<u8>(24);
        }
        break;
      case 1u:
        if ( t->at<u32>(252) )
        {
          if ( check_flag(t->at<u16>(56)) || t->at<s16>(56) == -1 )
          {
            v16 = t->at<s16>(40);
            if ( v16 == 1 )
            {
              if ( t->at<u32>(252) )
                t->at<u8>(24) = 20;
            }
            else if ( v16 == 4 )
            {
              t->child_done = 0;
              if ( g_stage == 2 && g_area == 24 )
              {
                v17 = name2id("common");
                make_kaiwawin(v17, 89, P(t));
              }
              else
              {
                v18 = name2id("common");
                make_kaiwawin(v18, 91, P(t));
              }
              g_plMode = 2;
              g_plStep = 0;
              ++t->at<u8>(24);
            }
            else
            {
              if ( v16 == 3 )
              {
                eventeye_on( 0, 41070.0f, -7250.0f, -32050.0f, 36340.0f, -6350.0f, -29620.0f, 54);
                t->at<u8>(25) = 1;
              }
              Se_On(0, 114, 0);
              g_plMode = 2;
              g_plStep = 0;
              t->at<u32>(268) = 0;
              if ( t->at<u16>(40) == 5 )
                make_efc(543, P(&t->at<u8>(104)), 0, P(&t->at<u8>(268)), P(t), 0.0f, 0.0f, 0.0f, 1.0f);
              else
                make_efc(78, P(&t->at<u8>(104)), 0, P(&t->at<u8>(268)), P(t), 0.0f, 0.0f, 0.0f, 1.0f);
              t->at<u8>(24) = 3;
            }
          }
          else
          {
            t->at<u8>(24) = 20;
          }
        }
        break;
      case 2u:
        v19 = t->child_done;
        if ( v19 == 1 || v19 == 2 )
        {
          if ( t->at<u16>(40) == 3 )
          {
            eventeye_on( 0, 41070.0f, -7250.0f, -32050.0f, 36340.0f, -6350.0f, -29620.0f, 54);
            t->at<u8>(25) = 1;
          }
          Se_On(0, 114, 0);
          v20 = 0.0f;
          g_plMode = 2;
          v21 = 0.0f;
          g_plStep = 0;
          v22 = 0.0f;
          v23 = 1.0f;
          t->at<u32>(268) = 0;
          make_efc(78, P(&t->at<u8>(104)), 0, P(&t->at<u8>(268)), P(t), v20, v21, v22, v23);
          ++t->at<u8>(24);
        }
        else if ( v19 == 3 )
        {
          g_plMode = 0;
          g_plStep = 0;
          t->at<u8>(24) = 20;
        }
        else if ( v19 >= 100 )
        {
          t->child_done = 0;
          v24 = v19 - 100;
          v25 = name2id("common");
          make_kaiwawin(v25, v24, P(t));
        }
        break;
      case 3u:
        if ( t->at<u16>(40) == 3 )
          eventeye_on( 0, 41070.0f, -7250.0f, -32050.0f, 36340.0f, -6350.0f, -29620.0f, 54);
        v26 = 100.0f;
        v27 = -2500.0f;
        t->at<u16>(58) -= 728;
        t->at<f32>(68) = t->at<f32>(68) - (f32)v26;
        if ( t->at<f32>(68) <= v27 )
        {
          t->at<f32>(68) = v27;
          g_plTargetX = t->at<f32>(44);
          g_plTargetZ = t->at<f32>(48);
          g_plCollide = 0;
          g_plMode = 3;
          g_plStep = 0;
          t->at<u32>(32) = 0;
          t->at<u32>(268) = 1;
          ++t->at<u8>(24);
        }
        break;
      case 4u:
        if ( t->at<u16>(40) == 3 )
          eventeye_on( 0, 41070.0f, -7250.0f, -32050.0f, 36340.0f, -6350.0f, -29620.0f, 54);
        t->at<u16>(58) -= 728;
        if ( g_plMode == 2 )
        {
          g_plMode = 5;
          g_plStep = 0;
          g_plTargetYaw = g_eyeYaw + 0x8000;
          ++t->at<u8>(24);
        }
        break;
      case 5u:
        if ( t->at<u16>(40) == 3 )
          eventeye_on( 0, 41070.0f, -7250.0f, -32050.0f, 36340.0f, -6350.0f, -29620.0f, 54);
        t->at<u16>(58) -= 728;
        if ( g_plMode == 2 )
        {
          Se_On(0, 115, 0);
          v28 = 1.0f;
          t->at<f32>(80) = g_eyeX;
          t->at<f32>(84) = g_eyeY;
          t->at<f32>(88) = g_eyeZ;
          t->at<u32>(92) = P(g_eyeFov);
          g_plBlend = 19;
          g_plCollide = 0;
          t->at<u32>(100) = P(g_plFloorColor);
          t->at<f32>(72) = v28;
          t->at<f32>(76) = v28;
          t->at<u32>(32) = 0;
          t->at<u32>(268) = 2;
          ++t->at<u8>(24);
        }
        break;
      case 6u:
        if ( t->at<u16>(40) == 3 )
          eventeye_on( 0, 41070.0f, -7250.0f, -32050.0f, 36340.0f, -6350.0f, -29620.0f, 54);
        t->at<u16>(58) -= 728;
        t->at<u16>(60) = P(255 - 255 * t->at<u32>(32) / 60);
        if ( t->at<s16>(60) < 0 )
          t->at<u16>(60) = 0;
        v4 = 1;
        v29 = 64 - t->at<s16>(60) / 4;
        g_plFloorColor = t->at<s16>(60) | t->at<u32>(100) & 0xFFFFFF00;
        t->at<u16>(60) = P(v29);
        v30 = t->at<u32>(32);
        t->at<u32>(32) = P(v30 + 1);
        if ( v30 >= 60 )
        {
          v31 = 1.0f;
          t->at<u32>(32) = 0;
          t->at<f32>(72) = v31;
          t->at<f32>(76) = v31;
          if ( t->at<u16>(40) != 5 && g_stage != 10 )
            Stream_FadeOut_Stereo(1000);
          ++t->at<u8>(24);
        }
        break;
      case 7u:
        if ( t->at<u16>(40) == 3 )
          eventeye_on( 0, 41070.0f, -7250.0f, -32050.0f, 36340.0f, -6350.0f, -29620.0f, 54);
        t->at<u16>(58) -= 728;
        t->at<u16>(60) = P(64 - (t->at<u32>(32) << 6) / 30);
        if ( t->at<s16>(60) < 0 )
          t->at<u16>(60) = 0;
        v32 = t->at<u32>(32);
        if ( v32 < 20 )
        {
          if ( v32 >= 10 )
            t->at<f32>(72) = t->at<f32>(72) - 0.1f;
        }
        else
        {
          v33 = 0.1f;
          t->at<f32>(72) = 0.01f;
          t->at<f32>(76) = t->at<f32>(76) + (f32)v33;
        }
        v4 = 1;
        g_plFloorColor = t->at<u32>(100) & 0xFFFFFF00;
        v34 = t->at<u32>(32);
        t->at<u32>(32) = P(v34 + 1);
        if ( v34 >= 30 )
        {
          v35 = 2.0f;
          t->at<f32>(72) = 0.01f;
          t->at<f32>(76) = v35;
          set_fade_color(0xFFu, 0xFFu, 0xFFu);
          last_door_flg_on();
          v36 = t->at<s16>(40);
          switch ( v36 )
          {
            case 2:
              if ( check_flag(359) )
                g_gameMode2 = 137282;
              else
                g_gameMode2 = mem<s32>(gc<u8>(0x802FCEC8) + 4 * (g_scenario - 1));
              break;
            case 3:
              if ( check_flag(385) )
              {
                g_gameMode2 = 70223;
              }
              else if ( check_flag(386) )
              {
                g_gameMode2 = 196929;
              }
              else if ( check_flag(387) )
              {
                g_gameMode2 = 262465;
              }
              else if ( check_flag(388) )
              {
                g_gameMode2 = 328001;
              }
              else if ( check_flag(389) )
              {
                g_gameMode2 = 393537;
              }
              else if ( check_flag(390) )
              {
                g_gameMode2 = 459073;
              }
              else if ( check_flag(391) )
              {
                g_gameMode2 = 524609;
              }
              else if ( check_flag(392) )
              {
                g_gameMode2 = 590145;
              }
              break;
            case 4:
              if ( check_flag(385) || check_flag(386) || check_flag(387) || check_flag(388) || check_flag(389) || check_flag(390) || check_flag(391) || check_flag(392) )
              {
                g_gameMode2 = 132431;
              }
              else
              {
                g_gameMode2 = t->at<u32>(52);
              }
              break;
            default:
              g_gameMode2 = t->at<u32>(52);
              break;
          }
          mem<u32>(t->at<u32>(12) + 16) = 1;
          ++t->at<u8>(24);
        }
        break;
      case 8u:
        if ( t->at<u16>(40) == 3 )
          eventeye_on( 0, 41070.0f, -7250.0f, -32050.0f, 36340.0f, -6350.0f, -29620.0f, 54);
        scale_matrix(t->at<f32>(72), t->at<f32>(76), t->at<f32>(72), P(&G<u8>(0x803E75C4)));
        g_plFloorColor = t->at<u32>(100) & 0xFFFFFF00;
        t->at<u16>(58) -= 728;
        break;
      case 0xAu:
        if ( g_scenario == 3 && g_stage == 3 )
        {
          if ( !check_flag(800) )
          {
            v37 = Stream_Check(2);
            if ( v37 )
LABEL_158:
              Stream_Stop_All();
          }
        }
        else if ( g_scenario == 4 && g_stage == 4 )
        {
          if ( !check_flag(911) )
          {
            v37 = Stream_Check(2);
            if ( v37 )
              goto LABEL_158;
          }
        }
        else if ( g_scenario == 5 && g_stage == 5 )
        {
          if ( !check_flag(937) )
          {
            v37 = Stream_Check(2);
            if ( v37 )
              goto LABEL_158;
          }
        }
        else if ( g_scenario == 6 && g_stage == 6 )
        {
          if ( !check_flag(964) )
          {
            v37 = Stream_Check(2);
            if ( v37 )
              goto LABEL_158;
          }
        }
        else if ( g_scenario == 7 && g_stage == 7 )
        {
          if ( !check_flag(1022) )
          {
            v37 = Stream_Check(2);
            if ( v37 )
              goto LABEL_158;
          }
        }
        else if ( g_scenario == 8 && g_stage == 8 )
        {
          if ( !check_flag(1136) )
          {
            v37 = Stream_Check(2);
            if ( v37 )
              goto LABEL_158;
          }
        }
        else if ( g_scenario == 9 && g_stage == 9 && !check_flag(1148) )
        {
          v37 = Stream_Check(2);
          if ( v37 )
            goto LABEL_158;
        }
        v38 = 1300.0f;
        t->at<u16>(58) -= 728;
        eventeye_on( 1, t->at<f32>(80), t->at<f32>(84), t->at<f32>(88), g_plX, (f32)(g_plY - (f32)v38), g_plZ, 54);
        if ( t->at<u16>(40) == 3 )
        {
          eventeye_on( 0, 41070.0f, -7250.0f, -32050.0f, 36340.0f, -6350.0f, -29620.0f, 54);
        }
        else if ( g_stage == 2 && g_area == 24 )
        {
          eventeye_on( 0, 0.0f, -2450.0f, 3000.0f, 0.0f, -1800.0f, 6500.0f, 54);
        }
        v39 = (s32)((u64)(2290649225LL * (s32)(t->at<u32>(32) << 6)) >> 32) >> 4;
        t->at<u16>(60) = P(v39 + (v39 >> 31));
        if ( t->at<s16>(60) > 64 )
          t->at<u16>(60) = 64;
        v40 = t->at<u32>(32);
        if ( v40 <= 20 )
        {
          if ( v40 >= 10 )
            t->at<f32>(76) = t->at<f32>(76) - 0.1f;
        }
        else
        {
          v41 = 0.1f;
          t->at<f32>(76) = 1.0f;
          t->at<f32>(72) = t->at<f32>(72) + (f32)v41;
        }
        v42 = t->at<u32>(32);
        v4 = 1;
        t->at<u32>(32) = P(v42 + 1);
        if ( v42 >= 30 )
        {
          v43 = 1.0f;
          t->at<f32>(72) = 1.0f;
          t->at<f32>(76) = v43;
          t->at<u32>(32) = 0;
          ++t->at<u8>(24);
        }
        break;
      case 0xBu:
        v44 = 1300.0f;
        t->at<u16>(58) -= 728;
        eventeye_on( 1, t->at<f32>(80), t->at<f32>(84), t->at<f32>(88), g_plX, (f32)(g_plY - (f32)v44), g_plZ, 54);
        if ( t->at<u16>(40) == 3 )
        {
          eventeye_on( 0, 41070.0f, -7250.0f, -32050.0f, 36340.0f, -6350.0f, -29620.0f, 54);
        }
        else if ( g_stage == 2 && g_area == 24 )
        {
          eventeye_on( 0, 0.0f, -2450.0f, 3000.0f, 0.0f, -1800.0f, 6500.0f, 54);
        }
        v45 = (s32)((u64)(584115552375LL * t->at<u32>(32)) >> 32) >> 5;
        t->at<u16>(60) = P(v45 + (v45 >> 31));
        if ( t->at<s16>(60) > 255 )
          t->at<u16>(60) = 255;
        v4 = 1;
        v46 = 64 - t->at<s16>(60) / 4;
        g_plFloorColor = t->at<s16>(60) | t->at<u32>(100) & 0xFFFFFF00;
        t->at<u16>(60) = P(v46);
        v47 = t->at<u32>(32);
        t->at<u32>(32) = P(v47 + 1);
        if ( v47 >= 60 )
        {
          v48 = get_sin(g_plYaw);
          g_plTargetX = (f32)(2500.0f * (f32)v48) + t->at<f32>(44);
          v49 = get_cos(g_plYaw);
          g_plTargetZ = (f32)(2500.0f * (f32)v49) + t->at<f32>(48);
          g_plCollide = 0;
          g_plBlend = 17;
          g_plMode = 3;
          g_plStep = 0;
          ++t->at<u8>(24);
        }
        break;
      case 0xCu:
        v50 = 1300.0f;
        t->at<u16>(58) -= 728;
        eventeye_on( 1, t->at<f32>(80), t->at<f32>(84), t->at<f32>(88), g_plX, (f32)(g_plY - (f32)v50), g_plZ, 54);
        if ( t->at<u16>(40) == 3 )
        {
          eventeye_on( 0, 41070.0f, -7250.0f, -32050.0f, 36340.0f, -6350.0f, -29620.0f, 54);
        }
        else if ( g_stage == 2 && g_area == 24 )
        {
          eventeye_on( 0, 0.0f, -2450.0f, 3000.0f, 0.0f, -1800.0f, 6500.0f, 54);
        }
        if ( g_plMode == 2 )
        {
          if ( -2500.0f == t->at<f32>(68) )
            Se_On(0, 117, 0);
          v51 = 0.0f;
          t->at<f32>(68) = t->at<f32>(68) + 100.0f;
          if ( t->at<f32>(68) >= v51 )
          {
            t->at<f32>(68) = v51;
            ++t->at<u8>(24);
          }
        }
        break;
      case 0xDu:
        if ( t->at<u16>(40) == 3 )
        {
          eventeye_on( 0, 41070.0f, -7250.0f, -32050.0f, 36340.0f, -6350.0f, -29620.0f, 54);
        }
        else if ( g_stage == 2 && g_area == 24 )
        {
          eventeye_on( 0, 0.0f, -2450.0f, 3000.0f, 0.0f, -1800.0f, 6500.0f, 54);
        }
        g_plMode = 0;
        g_plStep = 0;
        g_plCollide = 1;
        g_plBlend = 17;
        t->at<u32>(252) = 0;
        Se_Off(0, 114);
        t->at<u8>(24) = 0;
        break;
      case 0x14u:
        if ( !check_on( (f32)(t->at<f32>(44) - 2000.0f), (f32)(t->at<f32>(48) - 2000.0f), (f32)(2000.0f + t->at<f32>(44)), (f32)(2000.0f + t->at<f32>(48))) )
        {
          t->at<u32>(252) = 0;
          t->at<u8>(24) = 0;
        }
        break;
      default:
        break;
    }
  }
  if ( t->at<u16>(40) == 3 && !t->at<u8>(25) )
  {
    unit_matrix(P(&t->at<u8>(200)));
    v52 = name2id("S_S2DR00");
    disp_mdl(P(&t->at<u8>(200)), v52, 0, 0, -1);
  }
  if ( v4 == 1 )
  {
    v53 = t->at<u16>(60);
    v54 = t->at<f32>(76);
    v55 = t->at<f32>(72);
    unit_matrix(P(&G<u8>(0x803E75C4)));
    scale_matrix(v55, v54, v55, P(&G<u8>(0x803E75C4)));
    rot_y_matrix(g_plYaw + 0x8000, P(&G<u8>(0x803E75C4)));
    trans_matrix(g_plX, (f32)(g_plY - 5.0f), g_plZ, P(&G<u8>(0x803E75C4)));
    v56 = set_rgba(0xFF00FFu, (s16)(100 * v53) / 255);
    v57 = name2id("p00_enb");
    disp_eob(P(&G<u8>(0x803E75C4)), P((u8*)(((u32)(g_plChr)) + 3864)), v57, v56, 20, -2);
  }
  unit_matrix(P(&t->at<u8>(104)));
  trans_matrix(t->at<f32>(44), t->at<f32>(64), t->at<f32>(48), P(&t->at<u8>(104)));
  if ( t->at<u16>(40) == 5 && g_stage == 9 )
  {
    v58 = name2id("s00t02");
    disp_mdl(P(&t->at<u8>(104)), v58, 0, 0, 0);
  }
  else
  {
    v59 = name2id("s00t00_0");
    disp_mdl2(P(&t->at<u8>(104)), v59, P(t->at<u32>(96)), 3, 17, 0, 0.0f, 0.0f, 0);
  }
  unit_matrix(P(&t->at<u8>(152)));
  rot_y_matrix(t->at<u16>(58), P(&t->at<u8>(152)));
  trans_matrix( t->at<f32>(44), (f32)(t->at<f32>(64) + t->at<f32>(68)), t->at<f32>(48), P(&t->at<u8>(152)));
  if ( t->at<u16>(40) != 5 )
  {
    v61 = name2id("s00t00_1");
    disp_mdl2(P(&t->at<u8>(152)), v61, P(t->at<u32>(96)), 3, 17, 0, 0.0f, 0.0f, 0);
    v62 = name2id("s00t00_2");
    disp_mdl2(P(&t->at<u8>(152)), v62, 0xFFFFFF80, 3, 19, 0, 0.0f, 0.0f, 0);
  }
  return;
}

// 80083C18 make_trans__FP10TRANS_INFOP7task_st
s32 make_trans(u8* a1, task_st* t) {
    s32 v3 = 0;
    u8* task__FPFP7task_st_vP7task_stUl = nullptr;
    u64 v5 = 0;
    s32 result = 0;
    u8* v7 = nullptr;
    f64 v8 = 0;
    f64 v9 = 0;
    u32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s16 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    f64 v16 = 0;
    f64 v17 = 0;
    f64 v18 = 0;

  v3 = mem<s16>(a1);
  if ( v3 == 10 || v3 == 11 )
  {
    task__FPFP7task_st_vP7task_stUl = P((u8*)make_task(airbus, P(t), 0x24260000u));
    mem<u16>(task__FPFP7task_st_vP7task_stUl + 40) = P(mem<u16>(a1));
    mem<f32>(task__FPFP7task_st_vP7task_stUl + 44) = at<f32>(a1, 4);
    mem<f32>(task__FPFP7task_st_vP7task_stUl + 48) = at<f32>(a1, 8);
    mem<u32>(task__FPFP7task_st_vP7task_stUl + 52) = P(at<u32>(a1, 12));
    mem<u16>(task__FPFP7task_st_vP7task_stUl + 56) = P(at<u16>(a1, 16));
    v5 = name2id("d61");
    mem<u32>(task__FPFP7task_st_vP7task_stUl + 144) = P(alloc_chr_info(v5));
    mem<u16>(mem<u32>(task__FPFP7task_st_vP7task_stUl + 144) + 8) = 0;
    mem<u16>(mem<u32>(task__FPFP7task_st_vP7task_stUl + 144) + 12) = 0;
    mem<u16>(mem<u32>(task__FPFP7task_st_vP7task_stUl + 144) + 14) = 1;
    set_chr_anim(P(mem<u32>(task__FPFP7task_st_vP7task_stUl + 144)));
    result = 0x10000;
    if ( mem<u16>(a1) == 10 )
    {
      mem<f32>(task__FPFP7task_st_vP7task_stUl + 64) = -2000.0f;
      mem<u16>(task__FPFP7task_st_vP7task_stUl + 60) = -13290;
    }
    else
    {
      mem<f32>(task__FPFP7task_st_vP7task_stUl + 64) = 1000.0f;
      mem<u16>(task__FPFP7task_st_vP7task_stUl + 60) = 0x8000;
    }
    mem<u8>(task__FPFP7task_st_vP7task_stUl + 24) = 0;
  }
  else
  {
    v7 = P((u8*)make_task(trans, P(t), 0x24260000u));
    v8 = 1500.0f;
    mem<u16>(v7 + 40) = P(mem<u16>(a1));
    v9 = 500.0f;
    mem<f32>(v7 + 44) = at<f32>(a1, 4);
    mem<f32>(v7 + 48) = at<f32>(a1, 8);
    mem<u32>(v7 + 52) = P(at<u32>(a1, 12));
    mem<u16>(v7 + 56) = P(at<u16>(a1, 16));
    mem<u32>(v7 + 248) = 0;
    mem<u32>(v7 + 252) = 0;
    mem<f32>(v7 + 256) = mem<f32>(v7 + 44);
    mem<f32>(v7 + 260) = mem<f32>(v7 + 48);
    mem<f32>(v7 + 264) = v8;
    if ( check_on( (f32)(mem<f32>(v7 + 44) - (f32)v9), (f32)(mem<f32>(v7 + 48) - (f32)v9), (f32)((f32)v9 + mem<f32>(v7 + 44)), (f32)((f32)v9 + mem<f32>(v7 + 48))) )
    {
      g_plMode = 2;
    }
    clg_floor_check( mem<f32>(v7 + 44), mem<f32>(v7 + 48), P((f32*)(v7 + 64)), nullptr, P((u32*)(v7 + 96)));
    v10 = mem<u32>(v7 + 96);
    v15 = hibyte(v10);
    v16 = (s16)(s32)(f32)(5.0f * (f32)((f64)(u32)(hibyte(v10)))) ^ 0x80000000;
    v17 = (s16)(s32)(f32)(5.0f * (f32)((f64)(u32)(byte1(v10)))) ^ 0x80000000;
    v18 = (s16)(s32)(f32)(5.0f * (f32)((f64)(u32)(byte2(v10)))) ^ 0x80000000;
    v11 = (s16)(s32)(f32)((f32)((f64)(s32)((s16)(s32)(f32)(5.0f * (f32)((f32)v15 - (f32)4503599627370496.0)))) + 1275.0f) / 10;
    v12 = (s16)(s32)(f32)((f32)((f64)(s32)((s16)(s32)(f32)(5.0f * (f32)((f32)(f64)(u32)(byte1(v10)))))) + 1275.0f) / 10;
    v13 = (s16)(s32)(f32)((f32)((f64)(s32)((s16)(s32)(f32)(5.0f * (f32)((f32)(f64)(u32)(byte2(v10)))))) + 1275.0f) / 10;
    if ( v11 > 255 )
      v11 = 255;
    if ( v12 > 255 )
      v12 = 255;
    if ( (s16)(s32)(f32)((f32)((f64)(s32)((s16)(s32)(f32)(5.0f * (f32)((f32)(f64)(u32)(byte2(v10)))))) + 1275.0f) / 10 > 255 )
      v13 = 255;
    if ( (v11 & 0x8000u) != 0 )
      v11 = 0;
    if ( (v12 & 0x8000u) != 0 )
      v12 = 0;
    if ( v13 < 0 )
      v13 = 0;
    v14 = 0.0f;
    result = (v13 << 8) | (v11 << 24) | (v12 << 16) | 0xFF;
    mem<u32>(v7 + 96) = P(result);
    mem<f32>(v7 + 68) = v14;
    mem<u16>(v7 + 58) = 0;
    mem<u8>(v7 + 24) = 0;
    mem<u8>(v7 + 25) = 0;
  }
  return result;
}
