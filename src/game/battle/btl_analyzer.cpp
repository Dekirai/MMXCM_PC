// btl_analyzer.o: draft translation, see work/tools/dec2cpp.py.
#include "game/battle/battle.h"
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

// 800E657C b_z_analyzer_task__FP7task_st
void b_z_analyzer_task(task_st* t) {
    u8* v1 = nullptr;
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    f64 v10 = 0;
    s32 v11 = 0;
    u8* v12 = nullptr;
    s32 i = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    u64 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    s16 a7 = 0;
    u64 v21 = 0;
    f64 v23 = 0;
    u32 a1 = reinterpret_cast<u32>(t);

  v1 = P(a1 + 24);
  v2 = (s8)mem<u8>(a1 + 24);
  if ( v2 == 1 )
  {
    v3 = (s8)mem<u8>(a1 + 25);
    if ( v3 == 2 )
    {
      v7 = G<s32>(0x805ABDF8) + 43896 * mem<s16>((a1 + (2 * mem<s16>(a1 + 74) + 48)));
      if ( g_pad[0].cstickAngle >= 0x2000 && g_pad[0].cstickAngle <= 24576 )
        mem<u16>(a1 + 76) -= 364;
      if ( g_pad[0].cstickAngle <= -8192 && g_pad[0].cstickAngle >= -24576 )
        mem<u16>(a1 + 76) += 364;
      v8 = mem<s16>(v7 + 2);
      v9 = 0x10000;
      switch ( v8 )
      {
        case 38:
          v9 = 45;
          break;
        case 37:
        case 62:
          v9 = 20;
          break;
        case 29:
        case 30:
          v9 = 0;
          break;
      }
      if ( v9 != 0x10000 )
      {
        v23 = (v9 << 16) ^ 0x80000000;
        v10 = ((f64)(s32)(((u32)(s64)(v23)) ^ 0x80000000)) / 360.0;
        if ( at<s16>(v1, 52) > (s16)(s32)v10 )
          at<u16>(v1, 52) = P((s32)v10);
        v11 = -(s16)(s32)v10;
        if ( at<s16>(v1, 52) < v11 )
          at<u16>(v1, 52) = P(v11);
      }
      v12 = P(v1);
      for ( i = 0; i < at<s16>(v1, 40); ++i )
      {
        v14 = at<s16>(v12, 24);
        v12 += 2;
        mem<u16>(G<s32>(0x805ABDF8) + 43896 * v14 + 150) = P(at<u16>(v1, 52) + 0x4000);
      }
      if ( (g_pad[0].trig & 0x300) != 0 )
      {
        at<u16>(v1, 46) = -300;
        ++v1[1];
      }
      v15 = 0x10000;
      v16 = mem<s16>(G<s32>(0x805ABDF8) + 43896 * mem<s16>(&v1[2 * at<s16>(v1, 50) + 24]) + 2);
      switch ( v16 )
      {
        case 38:
          v15 = 45;
          break;
        case 37:
        case 62:
          v15 = 20;
          break;
        case 29:
        case 30:
          v15 = 0;
          break;
      }
      if ( v15 )
      {
        v17 = name2id("battle");
        disp_mes(377, 407, v17, 156, 0, 255, 5);
      }
    }
    else if ( v3 >= 2 )
    {
      if ( v3 < 4 && mem<s16>(a1 + 66) == mem<s16>(a1 + 70) )
      {
        mem<u32>(G<s32>(0x805ABDF8) + 1921536) |= 1u;
        b_camera_reset();
        v18 = 0;
        v19 = 0;
        do
        {
          if ( v18 >= 3 )
          {
            if ( b_life_check(v18) )
            {
              mem<u16>(G<s32>(0x805ABDF8) + v19 + 4) = 1;
              mem<u16>(G<s32>(0x805ABDF8) + v19 + 150) = 0x4000;
            }
          }
          else if ( (mem<u16>(G<s32>(0x805ABDF8) + v19) & 1) != 0 )
          {
            mem<u16>(G<s32>(0x805ABDF8) + v19 + 4) = 1;
          }
          ++v18;
          v19 += 43896;
        }
        while ( v18 < 7 );
        *v1 = 10;
        v1[1] = 0;
      }
    }
    else if ( mem<u8>(a1 + 25) )
    {
      if ( v3 >= 0 && mem<s16>(a1 + 66) == mem<s16>(a1 + 70) )
      {
        mem<u16>(a1 + 76) = 0;
        ++mem<u8>(a1 + 25);
      }
    }
    else
    {
      v4 = 0;
      v5 = 0;
      do
      {
        if ( v4 >= 3 )
        {
          if ( b_life_check(v4) && v4 != mem<s16>(&v1[2 * at<s16>(v1, 50) + 24]) )
            mem<u16>(G<s32>(0x805ABDF8) + v5 + 4) = 0;
        }
        else if ( (mem<u16>(G<s32>(0x805ABDF8) + v5) & 1) != 0 )
        {
          mem<u16>(G<s32>(0x805ABDF8) + v5 + 4) = 0;
        }
        ++v4;
        v5 += 43896;
      }
      while ( v4 < 7 );
      mem<u32>(G<s32>(0x805ABDF8) + 1921536) &= ~1u;
      v6 = mem<s16>(&v1[2 * at<s16>(v1, 50) + 24]);
      b_set_camera3( mem<s16>((u32)((gc<u8>(0x8031D2F0))) + 2 * (52 * mem<s16>(G<s32>(0x805ABDF8) + 43896 * v6 + 2) + 33)), 1, v6, 0);
      at<u16>(v1, 42) = -300;
      at<u16>(v1, 44) = 64;
      at<u16>(v1, 46) = 24;
      at<u16>(v1, 48) = 20;
      ++v1[1];
    }
    b_ana_resut_win_disp(P(v1));
    if ( (mem<u32>(G<s32>(0x805ABDF8) + 614544) & 0x10000000) != 0 )
      a7 = mem<u16>(&v1[2 * at<s16>(v1, 50) + 32]) + 144;
    else
      a7 = mem<u16>(&v1[2 * at<s16>(v1, 50) + 32]) + 140;
    v21 = name2id("battle");
    print_mes2(40, 24, 24, 328, 36, v21, a7, 5);
    return disp_sprite(0, 20, 230, 0xFFFFFFFF, 18, 6, nullptr);
  }
  else if ( v2 >= 1 )
  {
    if ( v2 == 10 )
    {
      mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
      return kill_task(P(a1));
    }
  }
  else if ( v2 >= 0 )
  {
    mem<u16>(a1 + 64) = 1;
    mem<u16>(a1 + 48) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716));
    mem<u16>(a1 + 56) = P(b_get_em_num( mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 16), P(mem<u32>(G<s32>(0x805ABDF8) + 614716) - 3)));
    set_string_dic( at<s16>(v1, 32) + 18, 1, mem<s16>(G<s32>(0x805ABDF8) + 43896 * mem<u32>(G<s32>(0x805ABDF8) + 614716) + 2));
    at<u16>(v1, 50) = 0;
    a1 = P((u32)*v1);
    *v1 = (u8)a1 + 1;
    v1[1] = 0;
  }
  return;
}

// 800E6B60 b_ana_resut_win_disp__FP10B_ANA_WORK
s32 b_ana_resut_win_disp(u8* a1) {
    s32 v1 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    bool v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    u64 v11 = 0;
    u64 v12 = 0;
    s16 v13 = 0;
    s16 v14 = 0;
    s16 v15 = 0;
    s32 v16 = 0;
    s16 v17 = 0;
    s16* v18 = nullptr;
    s16 v19 = 0;
    s16 v20 = 0;
    s16 v21 = 0;
    s32 atr_d_atr__FiP11BTL_FIGHTER = 0;
    u64 v23 = 0;
    u64 v24 = 0;
    u64 v25 = 0;
    u64 v26 = 0;
    u64 v27 = 0;
    u64 v28 = 0;
    u64 v29 = 0;
    u64 v30 = 0;
    u64 v31 = 0;
    u64 v32 = 0;
    u64 v33 = 0;
    u64 v34 = 0;
    u64 v35 = 0;
    u64 v36 = 0;
    u64 v37 = 0;
    u64 v38 = 0;
    u64 v39 = 0;
    u64 v40 = 0;
    u64 v41 = 0;
    s16 v42 = 0;
    s32 v43 = 0;
    s32 v44 = 0;
    u16* v45 = nullptr;
    s16 v46 = 0;
    s32 v47 = 0;
    s32 v48 = 0;

  v3 = at<s16>(a1, 46);
  v4 = at<s16>(a1, 42);
  v5 = at<s16>(a1, 48);
  v6 = v4 - v3;
  v7 = G<s32>(0x805ABDF8) + 43896 * mem<s16>(&a1[2 * at<s16>(a1, 50) + 24]);
  if ( v3 - v4 >= 0 )
    v6 = v3 - v4;
  if ( v6 >= v5 )
  {
    v8 = v4 <= v3;
    v3 = set_loword(v3, v4 + v5);
    if ( !v8 )
      v3 = set_loword(v3, v4 - v5);
  }
  at<u16>(a1, 42) = P(v3);
  v9 = at<s16>(a1, 42);
  v10 = at<s16>(a1, 44);
  b_disp_menu_num(v9 + pl_level_x(mem<u32>(v7 + 324), 40, 34), v10 + 13, pl_level_digits(mem<u32>(v7 + 324)), P(mem<u32>(v7 + 324)), 0xFFFFFFFF, 18, 5);  // port: level limit
  disp_dic(v9 + 123, v10 + 9, 10, P(mem<u32>(v7 + 43016) + 23), 0, 255, 5);
  v11 = name2id("battle");
  disp_mes(v9 + 16, v10 + 38, v11, 157, 0, 255, 5);
  v12 = name2id("battle");
  disp_mes(v9 + 120, v10 + 38, v12, 158, 0, 255, 5);
  v13 = v9 + 91;
  if ( !mem<u16>(v7 + 236) )
    v13 = v9 + 7;
  disp_sprite(v13, v10 + 35, 254, 0xFFFFFFFF, 18, 4, nullptr);
  disp_sprite(v9, v10, 251, 0xFFFFFFFF, 18, 6, nullptr);
  v14 = at<u16>(a1, 42);
  v15 = at<u16>(a1, 44);
  v16 = 0;
  v17 = v15 + 72;
  v18 = P((s16*)(gc<u8>(0x805AB850)));
  v19 = v15 + 81;
  v20 = v14 + 102;
  do
  {
    v21 = v19 + 1;
    atr_d_atr__FiP11BTL_FIGHTER = b_get_atr_d_atr(mem<s16>(v18), P((u8*)v7));
    switch ( atr_d_atr__FiP11BTL_FIGHTER )
    {
      case 0:
        v23 = name2id("subgamen");
        print_mes2(v20, v21, 24, -1, -1, v23, 181, 5);
        v24 = name2id("subgamen");
        print_mes2(v14 + 114, v21, 24, -1, -1, v24, 179, 5);
        v25 = name2id("subgamen");
        print_mes2(v14 + 126, v21, 24, -1, -1, v25, 179, 5);
        break;
      case 1:
        v26 = name2id("subgamen");
        print_mes2(v20, v21, 24, -1, -1, v26, 180, 5);
        v27 = name2id("subgamen");
        print_mes2(v14 + 114, v21, 24, -1, -1, v27, 182, 5);
        v28 = name2id("subgamen");
        print_mes2(v14 + 126, v21, 24, -1, -1, v28, 179, 5);
        break;
      case 2:
        v29 = name2id("subgamen");
        print_mes2(v20, v21, 24, -1, -1, v29, 180, 5);
        v30 = name2id("subgamen");
        print_mes2(v14 + 114, v21, 24, -1, -1, v30, 179, 5);
        v31 = name2id("subgamen");
        print_mes2(v14 + 126, v21, 24, -1, -1, v31, 179, 5);
        break;
      case 3:
        v32 = name2id("subgamen");
        print_mes2(v14 + 114, v21, 24, -1, -1, v32, 183, 5);
        v33 = name2id("subgamen");
        print_mes2(v14 + 126, v21, 24, -1, -1, v33, 182, 5);
        break;
      case 4:
        v34 = name2id("subgamen");
        print_mes2(v14 + 114, v21, 24, -1, -1, v34, 182, 5);
        v35 = name2id("subgamen");
        print_mes2(v14 + 126, v21, 24, -1, -1, v35, 179, 5);
        break;
      case 5:
        v36 = name2id("subgamen");
        print_mes2(v14 + 114, v21, 24, -1, -1, v36, 181, 5);
        v37 = name2id("subgamen");
        print_mes2(v14 + 126, v21, 24, -1, -1, v37, 182, 5);
        break;
      case 6:
        v38 = name2id("subgamen");
        print_mes2(v20, v21, 24, -1, -1, v38, 184, 5);
        break;
      case 7:
        v39 = name2id("subgamen");
        print_mes2(v20, v21, 24, -1, -1, v39, 185, 5);
        break;
      default:
        break;
    }
    if ( atr_d_atr__FiP11BTL_FIGHTER < 6 )
    {
      v40 = name2id("subgamen");
      print_mes2(v14 + 140, v21, 24, -1, -1, v40, 178, 5);
    }
    v41 = name2id("subgamen");
    print_mes2(v14 + 9, v19, 24, v14 + 45, v19 + 12, v41, v16++ + 175, 5);
    ++v18;
    v19 += 29;
  }
  while ( v16 < 3 );
  disp_sprite(v14, v17, 252, 0xFFFFFFFF, 18, 6, nullptr);
  v42 = at<u16>(a1, 42);
  v43 = v7;
  v44 = 0;
  v45 = P((gc<u8>(0x805AB858)));
  v46 = at<u16>(a1, 44) + 173;
  do
  {
    if ( mem<s32>(v43 + 43024) > 0 )
    {
      v47 = mem<u32>(v43 + 43040);
      v48 = v47 & 0xF0000;
      if ( (v47 & 0xF0000) == 0x20000 )
      {
        v1 = 5;
      }
      else if ( (v47 & 0xF0000u) >= 0x20000 )
      {
        if ( v48 == 0x40000 )
        {
          v1 = 12;
        }
        else if ( (v47 & 0xF0000u) < 0x40000 && v48 == 196608 )
        {
          v1 = 11;
        }
      }
      else if ( v48 == 0x10000 )
      {
        v1 = 4;
      }
      else if ( (v47 & 0xF0000u) < 0x10000 && !v48 )
      {
        v1 = 3;
      }
      disp_dic(v42 + 9, v46 + mem<u16>(v45), v1, (u16)mem<u32>(v43 + 43040), 0, 255, 5);
    }
    ++v44;
    v43 += 4;
    ++v45;
  }
  while ( v44 < 4 );
  { disp_sprite(v42, v46, 253, 0xFFFFFFFF, 18, 6, nullptr); return 0; }
}

// 800E7364 b_analyzer_task__FP7task_st
void b_analyzer_task(task_st* t) {
    alignas(8) u8 frame_[80] = {};  // original stack layout
    f32& v41 = *reinterpret_cast<f32*>(frame_ + 16);
    f32& v42 = *reinterpret_cast<f32*>(frame_ + 20);
    f32 (&v43)[2] = *reinterpret_cast<f32 (*)[2]>(frame_ + 24);
    f64& v44 = *reinterpret_cast<f64*>(frame_ + 32);
    s32& v46 = *reinterpret_cast<s32*>(frame_ + 44);
    u8* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 k = 0;
    s32 v6 = 0;
    u8* v7 = nullptr;
    u8* v8 = nullptr;
    s32 v9 = 0;
    u8* v10 = nullptr;
    s32 j = 0;
    u8* v12 = nullptr;
    s32 v13 = 0;
    s32 v14 = 0;
    u8* v15 = nullptr;
    s32 v16 = 0;
    s16 a7 = 0;
    u64 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    s32 v25 = 0;
    s32 v26 = 0;
    f64 v27 = 0;
    s32 v28 = 0;
    s32 v29 = 0;
    u8* v30 = nullptr;
    s32 i = 0;
    s32 v32 = 0;
    s32 v33 = 0;
    s32 v34 = 0;
    u64 v35 = 0;
    s32 v36 = 0;
    s32 v37 = 0;
    s16 v38 = 0;
    u64 v39 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = P(a1 + 24);
  v3 = (s8)mem<u8>(a1 + 24);
  if ( v3 == 2 )
  {
    v19 = (s8)mem<u8>(a1 + 25);
    if ( v19 == 2 )
    {
      v23 = G<s32>(0x805ABDF8) + 43896 * mem<s16>((a1 + (2 * mem<s16>(a1 + 74) + 48)));
      if ( g_pad[0].cstickAngle >= 0x2000 && g_pad[0].cstickAngle <= 24576 )
        mem<u16>(a1 + 76) -= 364;
      if ( g_pad[0].cstickAngle <= -8192 && g_pad[0].cstickAngle >= -24576 )
        mem<u16>(a1 + 76) += 364;
      v24 = mem<s16>(v23 + 2);
      v25 = 0x10000;
      switch ( v24 )
      {
        case 38:
          v25 = 45;
          break;
        case 37:
        case 62:
          v25 = 20;
          break;
        case 29:
        case 30:
          v25 = 0;
          break;
      }
      if ( v25 != 0x10000 )
      {
        v44 = (v25 << 16) ^ 0x80000000;
        v26 = at<s16>(v2, 52);
        v27 = ((f64)(s32)(((u32)(s64)(v44)) ^ 0x80000000)) / 360.0;
        v46 = (s32)v27;
        if ( v26 > (s16)(s32)v27 )
        {
          v46 = (s32)v27;
          at<u16>(v2, 52) = P((s32)v27);
        }
        v28 = at<s16>(v2, 52);
        v46 = (s32)v27;
        v29 = -(s16)(s32)v27;
        if ( v28 < v29 )
          at<u16>(v2, 52) = P(v29);
      }
      v30 = P(v2);
      for ( i = 0; i < at<s16>(v2, 40); ++i )
      {
        v32 = at<s16>(v30, 24);
        v30 += 2;
        mem<u16>(G<s32>(0x805ABDF8) + 43896 * v32 + 150) = P(at<u16>(v2, 52) + 0x4000);
      }
      if ( (g_pad[0].trig & 0x300) != 0 )
      {
        at<u16>(v2, 46) = -300;
        ++v2[1];
      }
      v33 = 0x10000;
      v34 = mem<s16>(G<s32>(0x805ABDF8) + 43896 * mem<s16>(&v2[2 * at<s16>(v2, 50) + 24]) + 2);
      switch ( v34 )
      {
        case 38:
          v33 = 45;
          break;
        case 37:
        case 62:
          v33 = 20;
          break;
        case 29:
        case 30:
          v33 = 0;
          break;
      }
      if ( v33 )
      {
        v35 = name2id("battle");
        disp_mes(377, 407, v35, 156, 0, 255, 5);
      }
    }
    else if ( v19 >= 2 )
    {
      if ( v19 < 4 && mem<s16>(a1 + 66) == mem<s16>(a1 + 70) )
      {
        mem<u32>(G<s32>(0x805ABDF8) + 1921536) |= 1u;
        b_camera_reset();
        v36 = 0;
        v37 = 0;
        do
        {
          if ( v36 >= 3 )
          {
            if ( b_life_check(v36) )
            {
              mem<u16>(G<s32>(0x805ABDF8) + v37 + 4) = 1;
              mem<u16>(G<s32>(0x805ABDF8) + v37 + 150) = 0x4000;
            }
          }
          else if ( (mem<u16>(G<s32>(0x805ABDF8) + v37) & 1) != 0 )
          {
            mem<u16>(G<s32>(0x805ABDF8) + v37 + 4) = 1;
          }
          ++v36;
          v37 += 43896;
        }
        while ( v36 < 7 );
        *v2 = 1;
        v2[1] = 0;
      }
    }
    else if ( mem<u8>(a1 + 25) )
    {
      if ( v19 >= 0 && mem<s16>(a1 + 66) == mem<s16>(a1 + 70) )
      {
        mem<u16>(a1 + 76) = 0;
        ++mem<u8>(a1 + 25);
      }
    }
    else
    {
      v20 = 0;
      v21 = 0;
      do
      {
        if ( v20 >= 3 )
        {
          if ( b_life_check(v20) && v20 != mem<s16>(&v2[2 * at<s16>(v2, 50) + 24]) )
            mem<u16>(G<s32>(0x805ABDF8) + v21 + 4) = 0;
        }
        else if ( (mem<u16>(G<s32>(0x805ABDF8) + v21) & 1) != 0 )
        {
          mem<u16>(G<s32>(0x805ABDF8) + v21 + 4) = 0;
        }
        ++v20;
        v21 += 43896;
      }
      while ( v20 < 7 );
      mem<u32>(G<s32>(0x805ABDF8) + 1921536) &= ~1u;
      v22 = mem<s16>(&v2[2 * at<s16>(v2, 50) + 24]);
      b_set_camera3( mem<s16>((u32)((gc<u8>(0x8031D2F0))) + 2 * (52 * mem<s16>(G<s32>(0x805ABDF8) + 43896 * v22 + 2) + 33)), 1, v22, 0);
      at<u16>(v2, 42) = -300;
      at<u16>(v2, 44) = 64;
      at<u16>(v2, 46) = 24;
      at<u16>(v2, 48) = 20;
      ++v2[1];
    }
    b_ana_resut_win_disp(P(v2));
    if ( (mem<u32>(G<s32>(0x805ABDF8) + 614544) & 0x10000000) != 0 )
      v38 = mem<u16>(&v2[2 * at<s16>(v2, 50) + 32]) + 144;
    else
      v38 = mem<u16>(&v2[2 * at<s16>(v2, 50) + 32]) + 140;
    v39 = name2id("battle");
    print_mes2(40, 24, 24, 328, 36, v39, v38, 5);
    return disp_sprite(0, 20, 230, 0xFFFFFFFF, 18, 6, nullptr);
  }
  else if ( v3 >= 2 )
  {
    if ( v3 == 10 )
    {
      mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
      return kill_task(P(a1));
    }
  }
  else if ( mem<u8>(a1 + 24) )
  {
    if ( v3 >= 0 )
    {
      if ( mem<u8>(a1 + 25) == 1 )
      {
        v9 = mem<s16>(a1 + 74);
        if ( (g_pad[0].repeat & 2) != 0 )
        {
          mem<u16>(a1 + 74) = P(v9 - 1);
        }
        else if ( (g_pad[0].repeat & 1) != 0 )
        {
          mem<u16>(a1 + 74) = P(v9 + 1);
        }
        if ( mem<s16>(a1 + 74) < 0 )
          mem<u16>(a1 + 74) = P(mem<u16>(a1 + 64) - 1);
        if ( mem<s16>(a1 + 74) >= mem<s16>(a1 + 64) )
          mem<u16>(a1 + 74) = 0;
        if ( v9 != mem<s16>(a1 + 74) )
          Se_On(0, 0, 0);
        if ( (g_pad[0].trig & 0x100) != 0 )
        {
          Se_On(0, 1, 0);
          v10 = P(v2);
          for ( j = 0; j < at<s16>(v2, 40); ++j )
          {
            at<u32>(v10, 56) = 3;
            v10 += 4;
          }
          a1 = P((u32)(*v2 + 1));
          *v2 = (u8)a1;
          v2[1] = 0;
        }
        else if ( (g_pad[0].trig & 0x200) != 0 )
        {
          v12 = P(v2);
          v13 = 0;
          a1 = P((u32)3);
          while ( v13 < at<s16>(v2, 40) )
          {
            at<u32>(v12, 56) = 3;
            v12 += 4;
            ++v13;
          }
          *v2 = 10;
        }
        else
        {
          v14 = 0;
          v15 = P(v2);
          while ( v14 < at<s16>(v2, 40) )
          {
            at<u32>(v15, 56) = 0;
            v15 += 4;
            ++v14;
          }
          v16 = 0;
          mem<u32>(&v2[4 * at<s16>(v2, 50) + 56]) = 1;
          do
          {
            if ( mem<s16>(&v2[2 * at<s16>(v2, 50) + 24]) == mem<s8>(G<s32>(0x805ABDF8) + v16 + 1921568) )
              xorder_cursor_disp(v16);
            ++v16;
          }
          while ( v16 < 8 );
          if ( (mem<u32>(G<s32>(0x805ABDF8) + 614544) & 0x10000000) != 0 )
            a7 = mem<u16>(&v2[2 * at<s16>(v2, 50) + 32]) + 152;
          else
            a7 = mem<u16>(&v2[2 * at<s16>(v2, 50) + 32]) + 148;
          v18 = name2id("battle");
          print_mes2(32, 24, 24, -1, -1, v18, a7, 5);
          return disp_sprite(0, 22, 540, 0xFFFFFFFF, 18, 6, nullptr);
        }
      }
      else if ( !mem<u8>(a1 + 25) )
      {
        v6 = 0;
        v7 = P(a1 + 24);
        v8 = P(a1 + 24);
        while ( v6 < at<s16>(v2, 40) )
        {
          b_get_fighter_target_cur_pos(P(v43), P(&v42), P(&v41), at<s16>(v7, 24));
          at<u32>(v8, 56) = 0;
          make_efc(44, 0, P(v8 + 56), 0, P(t), v43[0], v42, v41, 1.0f);
          v7 += 2;
          v8 += 4;
          ++v6;
        }
        ++v2[1];
      }
    }
  }
  else
  {
    mem<u16>(a1 + 64) = 0;
    v4 = 131688;
    for ( k = 3; k < 7; ++k )
    {
      if ( b_life_check(k) )
      {
        mem<u16>(&v2[2 * at<s16>(v2, 40) + 24]) = k;
        mem<u16>(&v2[2 * at<s16>(v2, 40) + 32]) = b_get_em_num( mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 16), k - 3);
        set_string_dic( mem<s16>(&v2[2 * at<s16>(v2, 40) + 32]) + 18, 1, mem<s16>(G<s32>(0x805ABDF8) + v4 + 2));
        ++at<u16>(v2, 40);
      }
      v4 += 43896;
    }
    at<u16>(v2, 50) = 0;
    a1 = P((u32)*v2);
    *v2 = (u8)a1 + 1;
    v2[1] = 0;
  }
  return;
}

// 800E7C54 b_make_z_analyzer_task__FP7task_st
void b_make_z_analyzer_task(task_st* t) {
  { b_make_task(b_z_analyzer_task, P(t), P(t->at<u32>(20) + 1)); return; }
}

// 800E7C88 b_make_analyzer_task__FP7task_st
void b_make_analyzer_task(task_st* t) {
  { b_make_task(b_analyzer_task, P(t), P(t->at<u32>(20) + 1)); return; }
}
