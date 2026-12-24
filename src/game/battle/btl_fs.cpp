// btl_fs.o: draft translation, see work/tools/dec2cpp.py.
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

// 8010F2EC get_bonus_fme__Fv
s32 get_bonus_fme() {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    f64 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 i = 0;
    s32 v12 = 0;
    s32 result = 0;
    f64 v16 = 0;
    f64 v17 = 0;
    f32 FP31 = 0;

  v2 = 0;
  v3 = 0;
  v4 = 0;
  while ( v3 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 1937804)) )
  {
    v5 = mem<u32>(G<s32>(0x805ABDF8) + v4 + 1937808) + 3;
    if ( !b_life_check(v5) || b_boss_die_check(v5) )
      ++v2;
    v4 += 4;
    ++v3;
  }
  if ( v2 == 2 )
  {
    FP31 = 1.5f;
  }
  else if ( v2 >= 2 )
  {
    if ( v2 == 4 )
    {
      FP31 = 4.0f;
    }
    else if ( v2 < 4 )
    {
      FP31 = 2.5f;
    }
  }
  else if ( v2 )
  {
    if ( v2 >= 0 )
      FP31 = 1.0f;
  }
  else
  {
    FP31 = 0.0f;
  }
  v6 = 0;
  v7 = 0.0f;
  v8 = 0;
  while ( v6 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 1937804)) )
  {
    v9 = mem<u32>(G<s32>(0x805ABDF8) + v8 + 1937808) + 3;
    if ( !b_life_check(v9) )
    {
      v16 = mem<u32>(G<s32>(0x805ABDF8) + 4 * v9 + 1937760) ^ 0x80000000;
      v7 = (f32)ppc_fmadds((f32)(100.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v16)) ^ 0x80000000)) / (f32)((f64)(s32)(mem<u32>(G<s32>(0x805ABDF8) + 43896 * v9 + 344))))), 0.25f, (f32)v7);
    }
    v8 += 4;
    ++v6;
  }
  v17 = mem<u32>(G<s32>(0x805ABDF8) + 1921724) ^ 0x80000000;
  mem<u32>(G<s32>(0x805ABDF8) + 1937836) = P((s32)(f32)((f32)FP31 * (f32)((f32)((f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000)) + (f32)v7)));
  if ( mem<s32>(G<s32>(0x805ABDF8) + 1937836) > 1000 )
    mem<u32>(G<s32>(0x805ABDF8) + 1937836) = 1000;
  v10 = 0;
  for ( i = 0; ; i += 4 )
  {
    result = G<s32>(0x805ABDF8) + 1966080;
    if ( v10 >= (s32)(mem<u32>(G<s32>(0x805ABDF8) + 1937804)) )
      break;
    v12 = mem<u32>(G<s32>(0x805ABDF8) + i + 1937808) + 3;
    if ( !b_life_check(v12) || b_boss_die_check(v12) )
      mem<u16>(G<s32>(0x805ABDF8) + 43896 * v12 + 43860) += mem<u16>(G<s32>(0x805ABDF8) + 1937836);
    ++v10;
  }
  return result;
}

// 8010F58C b_final_strike__FP7task_st
void b_final_strike(task_st* t) {
    alignas(8) u8 frame_[48] = {};  // original stack layout
    f32& v46 = *reinterpret_cast<f32*>(frame_ + 8);
    f32& v47 = *reinterpret_cast<f32*>(frame_ + 12);
    f32 (&v48)[2] = *reinterpret_cast<f32 (*)[2]>(frame_ + 16);
    u8* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    u8* v15 = nullptr;
    s32 v16 = 0;
    s32 v17 = 0;
    s32* v18 = nullptr;
    s32 v19 = 0;
    s32 v20 = 0;
    s32 m = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    s32 v25 = 0;
    s32 v26 = 0;
    s32 v27 = 0;
    s32 v28 = 0;
    s32 v29 = 0;
    s32 i = 0;
    s32 v31 = 0;
    f64 v32 = 0;
    f64 v33 = 0;
    f64 v34 = 0;
    f64 v35 = 0;
    f32* v36 = nullptr;
    s32 v37 = 0;
    s32 j = 0;
    s32 v39 = 0;
    s32 v40 = 0;
    s32 v41 = 0;
    s32 k = 0;
    s32 v43 = 0;
    s32 v44 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = P(a1 + 24);
  v3 = (s8)mem<u8>(a1 + 24);
  if ( v3 == 1 )
  {
    v9 = mem<u32>(G<s32>(0x805ABDF8) + 1937828) + trigger_time_strike();  // port: action_trigger_time
    if ( v9 )
      mem<u32>(G<s32>(0x805ABDF8) + 1937828) = P(v9 - 1);
    a1 = P((u32)(G<s32>(0x805ABDF8) + 1966080));
    if ( mem<u32>(G<s32>(0x805ABDF8) + 1937828) || (a1 = (u32)btl_ready_check(), a1 != (u32)1) )
    {
      v12 = (s8)v2[1];
      if ( v12 == 1 )
      {
        if ( (g_pad[0].repeat & 5) != 0 )
          ++mem<u32>(G<s32>(0x805ABDF8) + 1937824);
        if ( (g_pad[0].repeat & 0xA) != 0 )
          --mem<u32>(G<s32>(0x805ABDF8) + 1937824);
        if ( mem<u32>(G<s32>(0x805ABDF8) + 1937824) >= mem<u32>(G<s32>(0x805ABDF8) + 1937804) )
          mem<u32>(G<s32>(0x805ABDF8) + 1937824) = 0;
        if ( mem<s32>(G<s32>(0x805ABDF8) + 1937824) < 0 )
          mem<u32>(G<s32>(0x805ABDF8) + 1937824) = P(mem<u32>(G<s32>(0x805ABDF8) + 1937804) - 1);
        at<u32>(v2, 28) = 0;
        a1 = P((u32)g_pad[0].held);
        at<u32>(v2, 32) = 0;
        at<u32>(v2, 36) = 0;
        at<u32>(v2, 40) = 0;
        mem<u32>(&v2[4 * mem<u32>(G<s32>(0x805ABDF8) + 1966080 + 4 * mem<u32>(G<s32>(0x805ABDF8) + 1937824) - 28272) + 28]) = 1;
        if ( (g_pad[0].trig & 0xD00) != 0 )
        {
          mem<u32>(G<s32>(0x805ABDF8) + 1937832) = P(mem<u32>(G<s32>(0x805ABDF8) + 1966080 + 4 * mem<u32>(G<s32>(0x805ABDF8) + 1937824) - 28272) + 3);
          at<u32>(v2, 28) = 3;
          at<u32>(v2, 32) = 3;
          at<u32>(v2, 36) = 3;
          at<u32>(v2, 40) = 3;
          mem<u32>(&v2[4 * mem<u32>(G<s32>(0x805ABDF8) + 1966080 + 4 * mem<u32>(G<s32>(0x805ABDF8) + 1937824) - 28272) + 28]) = 2;
          at<u32>(v2, 8) = 0;
          ++v2[1];
        }
      }
      else if ( v12 >= 1 )
      {
        if ( v12 < 3 )
        {
          a1 = P(mem<u32>(reinterpret_cast<u8*>(v2) + 8));
          at<u32>(v2, 8) = P(a1 + 1);
          if ( at<s32>(v2, 8) > 30 )
            v2[1] = 0;
        }
      }
      else if ( v12 >= 0 )
      {
        v13 = mem<u32>(G<s32>(0x805ABDF8) + 1937824);
        if ( (g_pad[0].repeat & 5) != 0 )
          mem<u32>(G<s32>(0x805ABDF8) + 1937824) = P(v13 + 1);
        if ( (g_pad[0].repeat & 0xA) != 0 )
          --mem<u32>(G<s32>(0x805ABDF8) + 1937824);
        if ( mem<u32>(G<s32>(0x805ABDF8) + 1937824) >= mem<u32>(G<s32>(0x805ABDF8) + 1937804) )
          mem<u32>(G<s32>(0x805ABDF8) + 1937824) = 0;
        if ( mem<s32>(G<s32>(0x805ABDF8) + 1937824) < 0 )
          mem<u32>(G<s32>(0x805ABDF8) + 1937824) = P(mem<u32>(G<s32>(0x805ABDF8) + 1937804) - 1);
        a1 = P((u32)(G<s32>(0x805ABDF8) + 1966080));
        if ( v13 != mem<u32>(G<s32>(0x805ABDF8) + 1937824) )
        {
          v14 = 0;
          v15 = P(v2);
          do
          {
            b_get_fighter_target_cur_pos(P(v48), P(&v47), P(&v46), v14 + 3);
            at<u32>(v15, 28) = 0;
            make_efc(44, 0, P(v15 + 28), 0, P(t), v48[0], v47, v46, 1.0f);
            ++v14;
            v15 += 4;
          }
          while ( v14 < 4 );
          mem<u32>(&v2[4 * mem<u32>(G<s32>(0x805ABDF8) + 1966080 + 4 * mem<u32>(G<s32>(0x805ABDF8) + 1937824) - 28272) + 28]) = 1;
          ++v2[1];
        }
      }
    }
    else
    {
      v10 = 0;
      at<u32>(v2, 28) = 3;
      v11 = 0;
      at<u32>(v2, 32) = 3;
      at<u32>(v2, 36) = 3;
      at<u32>(v2, 40) = 3;
      at<u32>(v2, 24) = 1;
      at<u32>(v2, 16) = 0;
      at<u32>(v2, 20) = 0;
      while ( v10 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 1937804)) )
      {
        if ( !b_life_check(P(mem<u32>(G<s32>(0x805ABDF8) + v11 + 1937808) + 3)) )
        {
          at<u32>(v2, 16) = 1;
          at<u32>(v2, 20) = 1;
        }
        v11 += 4;
        ++v10;
      }
      a1 = P((u32)(*v2 + 1));
      *v2 = (u8)a1;
      v2[1] = 0;
    }
    goto LABEL_113;
  }
  if ( v3 < 1 )
  {
    if ( v3 >= 0 )
    {
      mem<u32>(G<s32>(0x805ABDF8) + 1921628) = 1;
      mem<u32>(G<s32>(0x805ABDF8) + 1921724) = 0;
      mem<u32>(G<s32>(0x805ABDF8) + 1921728) = 0;
      mem<u32>(G<s32>(0x805ABDF8) + 1921732) = 0;
      mem<u32>(G<s32>(0x805ABDF8) + 1921736) = 0;
      mem<u32>(G<s32>(0x805ABDF8) + 1921740) = 0;
      mem<u32>(G<s32>(0x805ABDF8) + 1921744) = 0;
      mem<u32>(G<s32>(0x805ABDF8) + 1921748) = 0;
      mem<u32>(G<s32>(0x805ABDF8) + 1921752) = 0;
      mem<u32>(G<s32>(0x805ABDF8) + 1921756) = 0;
      mem<u32>(G<s32>(0x805ABDF8) + 1921720) = 1;
      mem<u32>(G<s32>(0x805ABDF8) + 1921716) = 1;
      v4 = mem<u32>(G<s32>(0x805ABDF8) + 42888) != 0;
      if ( mem<u32>(G<s32>(0x805ABDF8) + 86784) )
        ++v4;
      if ( mem<u32>(G<s32>(0x805ABDF8) + 130680) )
        ++v4;
      if ( v4 == 2 )
      {
        v5 = 0;
        if ( !mem<u32>(G<s32>(0x805ABDF8) + 42888) )
        {
          v5 = 1;
          if ( !mem<u32>(G<s32>(0x805ABDF8) + 86784) )
          {
            v5 = 2;
            if ( !mem<u32>(G<s32>(0x805ABDF8) + 130680) )
              v5 = 3;
          }
        }
        mem<u16>(G<s32>(0x805ABDF8) + 0x10000 + 43896 * v5 - 22644) = 5461;
        v6 = v5 + 1;
        v7 = G<s32>(0x805ABDF8) + 43896 * v6;
        v8 = 3 - v6;
        if ( v6 < 3 )
        {
          do
          {
            if ( mem<u32>(v7 + 42888) )
              break;
            ++v6;
            v7 += 43896;
            --v8;
          }
          while ( v8 );
        }
        mem<u16>(G<s32>(0x805ABDF8) + 0x10000 + 43896 * v6 - 22644) = -5461;
      }
      else if ( v4 >= 2 )
      {
        if ( v4 < 4 )
        {
          mem<u16>(G<s32>(0x805ABDF8) + 42892) = 0x2000;
          mem<u16>(G<s32>(0x805ABDF8) + 86788) = 0;
          mem<u16>(G<s32>(0x805ABDF8) + 130684) = -8192;
        }
      }
      else if ( v4 >= 1 )
      {
        mem<u16>(G<s32>(0x805ABDF8) + 42892) = 0;
        mem<u16>(G<s32>(0x805ABDF8) + 86788) = 0;
        mem<u16>(G<s32>(0x805ABDF8) + 130684) = 0;
      }
      mem<u16>(G<s32>(0x805ABDF8) + 6) = 12;
      mem<u16>(G<s32>(0x805ABDF8) + 43902) = 12;
      mem<u16>(G<s32>(0x805ABDF8) + 87798) = 12;
      a1 = P((u32)(*v2 + 1));
      *v2 = (u8)a1;
      v2[1] = 0;
    }
    goto LABEL_113;
  }
  if ( v3 >= 3 )
  {
LABEL_113:
    if ( at<u32>(v2, 20) )
    {
      a1 = P(mem<u32>(G<s32>(0x805ABDF8) + 614712));
      v25 = G<s32>(0x805ABDF8) + 43896 * (u32)a1;
      if ( mem<f32>(v25 + 72) == mem<f32>(v25 + 60) && mem<f32>(v25 + 76) == mem<f32>(v25 + 64) && mem<f32>(v25 + 80) == mem<f32>(v25 + 68) )
      {
        v26 = 0;
        v27 = 0;
        while ( v26 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 1937804)) )
        {
          b_life_check(P(mem<u32>(G<s32>(0x805ABDF8) + v27 + 1937808) + 3));
          v27 += 4;
          ++v26;
        }
        v28 = 0;
        v29 = 1;
        for ( i = 0; ; i += 4 )
        {
          a1 = P((u32)(G<s32>(0x805ABDF8) + 1966080));
          if ( v28 >= (s32)(mem<u32>(G<s32>(0x805ABDF8) + 1937804)) )
            break;
          v31 = mem<u32>(G<s32>(0x805ABDF8) + i + 1937808) + 3;
          if ( !b_life_check(v31) )
          {
            if ( v29 )
            {
              b_add_judgment_list( mem<s16>(v25 + 12), mem<s16>(v25 + 12), 3, 5, P((u8*)(G<s32>(0x805ABDF8) + 1940976)), 100);
              v29 = 0;
            }
            else
            {
              b_add_judgment_list( mem<s16>(v25 + 12), mem<s16>(v25 + 12), 4, 5, P((u8*)(G<s32>(0x805ABDF8) + 1940976)), 100);
            }
            v32 = 0.0f;
            v33 = 0.0f;
            v34 = 0.0f;
            v35 = 1.0f;
            v36 = P((f32*)(G<s32>(0x805ABDF8) + 43896 * v31));
            mem<f32>(v36 + (10685)) = mem<f32>(v36 + (18)) + mem<f32>(v36 + (21));
            mem<f32>(v36 + (10686)) = mem<f32>(v36 + (19)) + mem<f32>(v36 + (22));
            mem<f32>(v36 + (10687)) = mem<f32>(v36 + (20)) + mem<f32>(v36 + (23));
            mem<f32>(v36 + (10688)) = mem<f32>(v25 + 72) + mem<f32>(v25 + 84);
            mem<f32>(v36 + (10689)) = mem<f32>(v25 + 76) + mem<f32>(v25 + 88);
            mem<f32>(v36 + (10690)) = mem<f32>(v25 + 80) + mem<f32>(v25 + 92);
            make_efc(346, P(v36 + 39), 0, P(v36 + 10650), 0, v32, v33, v34, v35);
          }
          ++v28;
        }
        at<u32>(v2, 20) = 0;
      }
    }
    if ( at<u32>(v2, 16) )
    {
      a1 = P((u32)(G<s32>(0x805ABDF8) + 1900544));
      if ( !mem<u32>(G<s32>(0x805ABDF8) + 1921636) )
      {
        v37 = 0;
        for ( j = 0; ; j += 4 )
        {
          a1 = P((u32)(G<s32>(0x805ABDF8) + 1966080));
          if ( v37 >= (s32)(mem<u32>(G<s32>(0x805ABDF8) + 1937804)) )
            break;
          v39 = mem<u32>(G<s32>(0x805ABDF8) + j + 1937808) + 3;
          if ( !b_life_check(v39) )
            mem<u16>(G<s32>(0x805ABDF8) + 43896 * v39 + 6) = 5;
          ++v37;
        }
        at<u32>(v2, 16) = 0;
      }
    }
    if ( at<u32>(v2, 24) )
    {
      v40 = 0;
      v41 = 0;
      for ( k = 0; ; k += 4 )
      {
        a1 = P((u32)(G<s32>(0x805ABDF8) + 1966080));
        if ( v41 >= (s32)(mem<u32>(G<s32>(0x805ABDF8) + 1937804)) )
          break;
        v40 += b_get_judgment_cnt2(P(mem<u32>(G<s32>(0x805ABDF8) + k + 1937808) + 3));
        ++v41;
      }
      if ( !v40 )
      {
        v43 = 0;
        at<u32>(v2, 24) = 0;
        v44 = 0;
        mem<u32>(G<s32>(0x805ABDF8) + 1921720) = 0;
        mem<u32>(G<s32>(0x805ABDF8) + 1921716) = 0;
        while ( 1 )
        {
          a1 = P((u32)(G<s32>(0x805ABDF8) + 1966080));
          if ( v43 >= (s32)(mem<u32>(G<s32>(0x805ABDF8) + 1937804)) )
            break;
          btl_damage( P(mem<u32>(G<s32>(0x805ABDF8) + v44 + 1937808) + 3), P(mem<u32>(G<s32>(0x805ABDF8) + 4 * (mem<u32>(G<s32>(0x805ABDF8) + v44 + 1937808) + 3) + 1921728)), 0, 2);
          v44 += 4;
          ++v43;
        }
      }
    }
    return;
  }
  v16 = (s8)mem<u8>(a1 + 25);
  if ( v16 == 3 )
  {
    a1 = P(mem<u32>(a1 + 32));
    at<u32>(v2, 8) = P(a1 + 1);
    if ( at<s32>(v2, 8) > 30 )
    {
      ++v2[1];
    }
    goto LABEL_113;
  }
  if ( v16 < 3 )
  {
    if ( v16 == 1 )
    {
      a1 = P(mem<u32>(a1 + 32));
      at<u32>(v2, 8) = P(a1 + 1);
      if ( at<s32>(v2, 8) > 30 )
      {
        mem<u32>(G<s32>(0x805ABDF8) + 1921628) = 3;
        at<u32>(v2, 8) = 0;
        ++v2[1];
      }
    }
    else if ( v16 >= 1 )
    {
      a1 = P(mem<u32>(a1 + 32));
      at<u32>(v2, 8) = P(a1 + 1);
      if ( at<s32>(v2, 8) > 30 )
      {
        v17 = 0;
        v18 = P(&g_frameCount);
        v19 = mem<u8>(gc<u8>(0x804A3294));
        if ( mem<u8>(gc<u8>(0x804A3294)) > 0 )
        {
          do
          {
            if ( mem<u8>(reinterpret_cast<u8*>(v18) + 4661) == 5 )
              break;
            v18 = P((s32*)((char*)v18 + 1));
            ++v17;
            --v19;
          }
          while ( v19 );
        }
        if ( v17 != mem<u8>(gc<u8>(0x804A3294)) )
        {
          mem<u32>(G<s32>(0x805ABDF8) + 1921628) = 4;
          at<u32>(v2, 8) = 0;
        }
        ++v2[1];
      }
    }
    else if ( v16 >= 0 )
    {
      a1 = P(mem<u32>(a1 + 32));
      at<u32>(v2, 8) = P(a1 + 1);
      if ( at<s32>(v2, 8) > 30 )
      {
        get_bonus_fme();
        mem<u32>(G<s32>(0x805ABDF8) + 1921628) = 2;
        at<u32>(v2, 8) = 0;
        ++v2[1];
      }
    }
    goto LABEL_113;
  }
  if ( v16 != 5 )
  {
    if ( v16 < 5 && !mem<u32>(a1 + 44) && !mem<u32>(a1 + 40) && !mem<u32>(a1 + 48) )
    {
      mem<u32>(a1 + 32) = 180;
      a1 = P((u32)mem<u8>(a1 + 25));
      v2[1] = (u8)a1 + 1;
    }
    goto LABEL_113;
  }
  v20 = mem<u32>(a1 + 32);
  if ( v20 )
    at<u32>(v2, 8) = P(v20 - 1);
  if ( at<u32>(v2, 8) )
  {
    a1 = P((u32)g_pad[0].held);
    if ( (g_pad[0].trig & 0x100) == 0 )
      goto LABEL_113;
  }
  if ( (s32)(mem<u32>(G<s32>(0x805ABDF8) + 1921724)) > mem<s32>(gc<u8>(0x804A3824)) )
    mem<s32>(gc<u8>(0x804A3824)) = P(mem<u32>(G<s32>(0x805ABDF8) + 1921724));
  if ( (s32)(mem<u32>(G<s32>(0x805ABDF8) + 1921756)) > mem<s32>(gc<u8>(0x804A3828)) )
    mem<s32>(gc<u8>(0x804A3828)) = P(mem<u32>(G<s32>(0x805ABDF8) + 1921756));
  b_max_damage_check(-1, P(mem<u32>(G<s32>(0x805ABDF8) + 1921756)));
  b_max_hit_check(P(mem<u32>(G<s32>(0x805ABDF8) + 1921724)));
  if ( (s32)(mem<u32>(G<s32>(0x805ABDF8) + 1937836)) > mem<s32>(gc<u8>(0x804A382C)) )
    mem<s32>(gc<u8>(0x804A382C)) = P(mem<u32>(G<s32>(0x805ABDF8) + 1937836));
  for ( m = 0; m < 4; ++m )
  {
    if ( b_life_check(m + 3) )
      mem<u16>(G<s32>(0x805ABDF8) + 43896 * (m + 3) + 4) = 1;
  }
  v22 = 0;
  v23 = 0;
  do
  {
    v24 = G<s32>(0x805ABDF8) + v23;
    if ( mem<u32>(G<s32>(0x805ABDF8) + v23 + 580) && mem<u32>(v24 + 584) != 2 )
    {
      mem<u16>(v24 + 232) = 12;
      mem<u16>(mem<u32>(G<s32>(0x805ABDF8) + v23 + 252) + 8) = P(mem<u16>(G<s32>(0x805ABDF8) + v23 + 232));
      mem<u16>(mem<u32>(G<s32>(0x805ABDF8) + v23 + 252) + 12) = -11;
      mem<u16>(mem<u32>(G<s32>(0x805ABDF8) + v23 + 252) + 14) = 1;
      set_chr_anim(P(mem<u32>(G<s32>(0x805ABDF8) + v23 + 252)));
    }
    ++v22;
    v23 += 43896;
  }
  while ( v22 < 3 );
  mem<u32>(t->at<u32>(12) + 16) = 1;
  return kill_task(P(t));
}

// 80110258 make_fs_control_task__FP7task_st
void make_fs_control_task(task_st* t) {
  { b_make_task(b_final_strike, P(t), P(t->at<u32>(20) + 1)); return; }
}

// 8011028C b_fs_check__FP7task_st
void b_fs_check(task_st* t) {
    alignas(8) u8 frame_[1072] = {};  // original stack layout
    f32& v40 = *reinterpret_cast<f32*>(frame_ + 8);
    f32& v41 = *reinterpret_cast<f32*>(frame_ + 12);
    f32& v42 = *reinterpret_cast<f32*>(frame_ + 16);
    u32 (&v43)[2] = *reinterpret_cast<u32 (*)[2]>(frame_ + 20);
    u32 (&v44)[256] = *reinterpret_cast<u32 (*)[256]>(frame_ + 28);
    u8* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    u8* v12 = nullptr;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;
    s32 result = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    s32 v25 = 0;
    s32 v26 = 0;
    s32 v27 = 0;
    s32 v28 = 0;
    s32 i = 0;
    s32 v30 = 0;
    s32 v31 = 0;
    s32 v32 = 0;
    s32 v33 = 0;
    u16* v34 = nullptr;
    u16* v35 = nullptr;
    s16 v36 = 0;
    s32 v37 = 0;
    s32 v38 = 0;
    s16 v39 = 0;

  v2 = P(&t->at<u8>(24));
  switch ( t->at<u8>(24) )
  {
    case 0u:
      b_stream_start(107);
      at<u32>(v2, 16) = 0;
      v3 = 0;
      mem<u32>(G<s32>(0x805ABDF8) + 1937840) = trigger_time_frames(180);  // port: action_trigger_time
      do
      {
        if ( b_life_check(v3 + 3) )
        {
          v4 = 0;
          v5 = G<s32>(0x805ABDF8);
          v6 = mem<u32>(G<s32>(0x805ABDF8) + 1937804);
          v7 = v6;
          if ( v6 > 0 )
          {
            do
            {
              if ( v3 == mem<u32>(v5 + 1937808) )
                break;
              v5 += 4;
              ++v4;
              --v7;
            }
            while ( v7 );
          }
          if ( v4 == v6 )
            mem<u16>(G<s32>(0x805ABDF8) + 43896 * (v3 + 3) + 4) = 0;
        }
        ++v3;
      }
      while ( v3 < 4 );
      v8 = 0;
      v9 = 0;
      while ( v8 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 1937804)) )
      {
        ++v8;
        v10 = mem<u32>(G<s32>(0x805ABDF8) + v9 + 1937808);
        v9 += 4;
        mem<u16>(G<s32>(0x805ABDF8) + 43896 * (v10 + 3) + 238) = 256;
      }
      v11 = 0;
      v12 = P(v2);
      do
      {
        b_get_fighter_target_cur_pos(P(&v42), P(&v41), P(&v40), v11 + 3);
        at<u32>(v12, 20) = 0;
        make_efc(44, 0, P(v12 + 20), 0, P(t), v42, v41, v40, 1.0f);
        ++v11;
        v12 += 4;
      }
      while ( v11 < 4 );
      v13 = 0;
      v14 = G<s32>(0x805ABDF8);
      v15 = mem<u32>(G<s32>(0x805ABDF8) + 1937804);
      v16 = v15;
      if ( v15 > 0 )
      {
        do
        {
          if ( mem<u32>(G<s32>(0x805ABDF8) + 614716) == mem<u32>(v14 + 1937808) + 3 )
            break;
          v14 += 4;
          ++v13;
          --v16;
        }
        while ( v16 );
      }
      if ( v13 == v15 )
      {
        mem<u32>(G<s32>(0x805ABDF8) + 1937824) = 0;
        v17 = 1;
        v18 = 4;
        v19 = mem<u32>(G<s32>(0x805ABDF8) + 43896 * (mem<u32>(G<s32>(0x805ABDF8) + 1966080 + 4 * mem<u32>(G<s32>(0x805ABDF8) + 1937824) - 28272) + 3) + 336);
        while ( v17 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 1937804)) )
        {
          if ( v19 > (s32)(mem<u32>(G<s32>(0x805ABDF8) + 43896 * (mem<u32>(G<s32>(0x805ABDF8) + v18 + 1937808) + 3) + 336)) )
          {
            mem<u32>(G<s32>(0x805ABDF8) + 1937824) = P(v17);
            v19 = mem<u32>(G<s32>(0x805ABDF8) + 43896 * (mem<u32>(G<s32>(0x805ABDF8) + v18 + 1937808) + 3) + 336);
          }
          v18 += 4;
          ++v17;
        }
      }
      else
      {
        mem<u32>(G<s32>(0x805ABDF8) + 1937824) = P(v13);
        mem<u32>(&v2[4 * mem<u32>(G<s32>(0x805ABDF8) + 1966080 + 4 * v13 - 28272) + 20]) = 1;
      }
      ++*v2;
      goto LABEL_70;
    case 1u:
      if ( (s32)++t->at<u32>(40) > 8 )
        t->at<u32>(40) = 8;
      v20 = mem<u32>(G<s32>(0x805ABDF8) + 1937824);
      if ( (g_pad[0].repeat & 5) != 0 )
        mem<u32>(G<s32>(0x805ABDF8) + 1937824) = P(v20 + 1);
      if ( (g_pad[0].repeat & 0xA) != 0 )
        --mem<u32>(G<s32>(0x805ABDF8) + 1937824);
      if ( mem<u32>(G<s32>(0x805ABDF8) + 1937824) >= mem<u32>(G<s32>(0x805ABDF8) + 1937804) )
        mem<u32>(G<s32>(0x805ABDF8) + 1937824) = 0;
      if ( mem<s32>(G<s32>(0x805ABDF8) + 1937824) < 0 )
        mem<u32>(G<s32>(0x805ABDF8) + 1937824) = P(mem<u32>(G<s32>(0x805ABDF8) + 1937804) - 1);
      if ( mem<u32>(G<s32>(0x805ABDF8) + 1937824) != v20 )
        Se_On(0, 0, 0);
      at<u32>(v2, 20) = 0;
      at<u32>(v2, 24) = 0;
      at<u32>(v2, 28) = 0;
      at<u32>(v2, 32) = 0;
      mem<u32>(&v2[4 * mem<u32>(G<s32>(0x805ABDF8) + 1966080 + 4 * mem<u32>(G<s32>(0x805ABDF8) + 1937824) - 28272) + 20]) = 1;
      v21 = mem<u32>(G<s32>(0x805ABDF8) + 1937840);
      if ( v21 )
      {
        mem<u32>(G<s32>(0x805ABDF8) + 1937840) = P(v21 - 1);
        if ( !(mem<u32>(G<s32>(0x805ABDF8) + 1937840) % 60) )
          Se_On(0, 60, 0);
      }
      if ( at<u32>(v2, 16) != 8 )
        goto LABEL_70;
      if ( (g_pad[0].trig & 0x100) != 0 )
      {
        Se_On(0, 188, 0);
        if ( g_scenario < 9 )
          b_stream_start(mem<s16>(gc<u8>(0x80326398) + 2 * (mem<s16>(G<s32>(0x805ABDF8) + 43896 * mem<u32>(G<s32>(0x805ABDF8) + 614712) + 2))));
        else
          b_stream_start(mem<s16>(gc<u8>(0x803263A8) + 2 * (mem<s16>(G<s32>(0x805ABDF8) + 43896 * mem<u32>(G<s32>(0x805ABDF8) + 614712) + 2))));
        result = 0;
        v23 = 0;
        mem<u32>(G<s32>(0x805ABDF8) + 1937832) = P(mem<u32>(G<s32>(0x805ABDF8) + 1966080 + 4 * mem<u32>(G<s32>(0x805ABDF8) + 1937824) - 28272) + 3);
        at<u32>(v2, 20) = 3;
        at<u32>(v2, 24) = 3;
        at<u32>(v2, 28) = 3;
        at<u32>(v2, 32) = 3;
        mem<u32>(&v2[4 * mem<u32>(G<s32>(0x805ABDF8) + 1966080 + 4 * mem<u32>(G<s32>(0x805ABDF8) + 1937824) - 28272) + 20]) = 2;
        while ( result < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 1937804)) )
        {
          ++result;
          v24 = mem<u32>(G<s32>(0x805ABDF8) + v23 + 1937808);
          v23 += 4;
          mem<u16>(G<s32>(0x805ABDF8) + 43896 * (v24 + 3) + 238) &= ~0x100u;
        }
        *v2 = 10;
      }
      else
      {
        if ( !mem<u32>(G<s32>(0x805ABDF8) + 1937840) || (g_pad[0].trig & 0x200) != 0 )
        {
          v25 = 0;
          at<u32>(v2, 20) = 3;
          v26 = 0;
          at<u32>(v2, 24) = 3;
          at<u32>(v2, 28) = 3;
          at<u32>(v2, 32) = 3;
          while ( v25 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 1937804)) )
          {
            ++v25;
            v27 = mem<u32>(G<s32>(0x805ABDF8) + v26 + 1937808);
            v26 += 4;
            mem<u16>(G<s32>(0x805ABDF8) + 43896 * (v27 + 3) + 238) &= ~0x100u;
          }
          ++*v2;
        }
LABEL_70:
        v31 = at<u32>(v2, 16);
        if ( v31 )
        {
          mem<u32>(G<s32>(0x805ABDF8) + 614616) = 16;
          mem<u32>(G<s32>(0x805ABDF8) + 614620) = P(((255 - 16 * v31) << 8) | ((255 - 16 * v31) << 24) | ((255 - 16 * v31) << 16));
        }
        else
        {
          mem<u32>(G<s32>(0x805ABDF8) + 614616) = 14;
          mem<u32>(G<s32>(0x805ABDF8) + 614620) = -1;
        }
        v32 = 0;
        v33 = mem<u32>(G<s32>(0x805ABDF8) + 1937840);
        v43[0] = 0;
        v34 = P(v44);
        v35 = P(v43);
        v36 = 210;
        v43[1] = v33 / 60;
        v37 = 100 * (v33 % 60) / 60;
        v44[0] = v37 / 10;
        v44[1] = v37 % 10;
        do
        {
          disp_sprite(v36, 24, mem<u16>(v35) + 208, 0xFFFFFFFF, 18, 5, nullptr);
          ++v32;
          v36 += 20;
          v35 += 2;
        }
        while ( v32 < 2 );
        disp_sprite(252, 24, 201, 0xFFFFFFFF, 18, 5, nullptr);
        v38 = 2;
        v39 = 259;
        do
        {
          disp_sprite(v39, 24, mem<u16>(v34) + 208, 0xFFFFFFFF, 18, 5, nullptr);
          ++v38;
          v39 += 20;
          v34 += 2;
        }
        while ( v38 < 4 );
        return disp_sprite(315, 24, 200, 0xFFFFFFFF, 18, 5, nullptr);
      }
      return;
    case 2u:
      v28 = t->at<u32>(40);
      if ( v28 )
        at<u32>(v2, 16) = P(v28 - 1);
      if ( !at<u32>(v2, 16) )
        ++*v2;
      goto LABEL_70;
    case 3u:
      for ( i = 0; i < 4; ++i )
      {
        if ( b_life_check(i + 3) )
          mem<u16>(G<s32>(0x805ABDF8) + 43896 * (i + 3) + 4) = 1;
      }
      mem<u32>(t->at<u32>(12) + 16) = 2;
      return kill_task(P(t));
    case 0xAu:
      v30 = t->at<u32>(40);
      if ( v30 )
        at<u32>(v2, 16) = P(v30 - 1);
      if ( !at<u32>(v2, 16) )
        ++*v2;
      goto LABEL_70;
    case 0xBu:
      mem<u32>(t->at<u32>(12) + 16) = 1;
      return kill_task(P(t));
    default:
      goto LABEL_70;
  }
}

// 80110B74 make_fs_check_task__FP7task_st
void make_fs_check_task(task_st* t) {
  { b_make_task(b_fs_check, P(t), P(t->at<u32>(20) + 1)); return; }
}
