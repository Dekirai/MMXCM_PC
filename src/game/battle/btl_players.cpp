// btl_pl00.o, btl_pl01.o, btl_pl02.o, btl_pl03.o, btl_pl04.o, btl_pl05.o, btl_pl06.o: draft translation, see work/tools/dec2cpp.py.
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

// 8013AE2C pl00_waza093__FP7task_st
void pl00_waza093(task_st* t) {
    s32 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;

  v2 = t->at<u32>(140);
  result = G<s32>(0x805ABDF8);
  v4 = G<s32>(0x805ABDF8) + 43896 * v2;
  if ( !mem<u16>(v4 + 238) )
    do_chr_anim(P(mem<u32>(v4 + 252)));
  if ( t->at<u8>(24) == 1 )
  {
    ++t->at<u32>(132);
    while ( 1 )
    {
      result = b_seq(P(&t->at<u8>(40)), P(t), P(t->at<u32>(140)));
      if ( !result )
        break;
      if ( mem<u16>(result + 2) == 49 )
      {
        result = mem<u32>(G<s32>(0x805ABDF8) + 1921636);
        mem<u32>(G<s32>(0x805ABDF8) + 1921636) = P(result - 1);
        return;
      }
    }
  }
  else if ( !t->at<u8>(24) )
  {
    if ( mem<u16>(v4 + 232) != 19 || (result = mem<u32>(v4 + 252), mem<s16>(result + 12) >= 2) )
    {
      v5 = 0;
      v6 = 0;
      while ( v5 < mem<u32>(G<s32>(0x805ABDF8) + 614720) )
      {
        b_add_judgment_list( P(t->at<u32>(140)), P(mem<u32>(G<s32>(0x805ABDF8) + v6 + 614724)), mem<s16>(v4 + 8), mem<s16>(v4 + 10), P(&t->at<u8>(40)), 100);
        v6 += 4;
        ++v5;
      }
      ++t->at<u8>(24);
    }
  }
  return;
}

// 8013AF7C b_pl_fs_sub_weapon__FP11BTL_FIGHTERP7task_st
s32 b_pl_fs_sub_weapon(u8* a1, task_st* t) {
    u8* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 result = 0;
    u8* v8 = nullptr;
    u8* v9 = nullptr;
    s32 v10 = 0;
    u32* v11 = nullptr;

  v4 = P(a1 + 0x10000);
  v5 = mem<u32>(a1 + 42896);
  if ( v5 )
    mem<u32>((u32)(v4) - 4 * (5660)) = v5 - 1;
  v6 = mem<u32>(a1 + 42900);
  if ( v6 )
    mem<u32>(a1 + 42900) = P(v6 - 1);
  result = G<s32>(0x805ABDF8) + 1966080;
  if ( mem<s32>(G<s32>(0x805ABDF8) + 1937828) > 0 && mem<f32>(a1 + 72) == mem<f32>(a1 + 60) )
  {
    v8 = P(a1);
    v9 = P(a1);
    v10 = 0;
    v11 = P((gc<u8>(0x805AB940)));
    do
    {
      result = (u16)g_pad[0].trig;
      if ( ((u16)g_pad[0].trig & mem<u32>(v11)) != 0 && !at<u32>(v8, 42896) )
      {
        at<u32>(v8, 42896) = 50;
        result = call_fn<s32>(mem<u32>(gc<u8>(0x8034406C) + 2 * (46 * at<s16>(v9, 42850))), v10, at<s16>(v9, 42850), a1, t);
      }
      ++v10;
      v8 += 4;
      v9 += 2;
      ++v11;
    }
    while ( v10 < 2 );
  }
  return result;
}

// 8013B084 b_pl08_final_strike__FP11B_PL00_WORKP11BTL_FIGHTERP7task_st
s32 b_pl08_final_strike(u8* a1, u8* a2, task_st* t) {
    s32 result = 0;
    f32* v7 = nullptr;
    s32 v8 = 0;

  result = *a1;
  if ( (s8)result == 1 )
  {
LABEL_8:
    mem<u32>(a2 + 144) = P(mem<u32>(G<s32>(0x805ABDF8) + 1937832));
    if ( mem<u32>(G<s32>(0x805ABDF8) + 1937828) )
    {
      result = (s32)g_pad[0].held;
      if ( (g_pad[0].trig & 0x100) != 0 )
      {
        v7 = P((f32*)(G<s32>(0x805ABDF8) + 43896 * mem<u32>(a2 + 144)));
        mem<f32>(a2 + 42600) = mem<f32>(v7 + (15)) + mem<f32>(v7 + (21));
        mem<f32>(a2 + 42604) = mem<f32>(v7 + (16)) + mem<f32>(v7 + (22));
        mem<f32>(a2 + 42608) = mem<f32>(v7 + (17)) + mem<f32>(v7 + (23));
        b_seq_init(P(a1 + 16), P((gc<u8>(0x8032C4A4))), P(mem<u32>(a1 + 124)));
        mem<s32>(gc<u8>(0x80339E04)) = P(mem<s32>(gc<u8>(0x80339E08)));
        b_add_judgment_list(P(mem<u32>(a1 + 116)), P(mem<u32>(a2 + 144)), 106, 0, P(a1 + 16), 100);
        result = *a1;
        *a1 = result + 1;
      }
    }
    else
    {
      if ( mem<s16>(a2 + 232) != b_get_pl_fwmt(P(a2)) )
      {
        mem<u16>(a2 + 232) = P(b_get_pl_fwmt(P(a2)));
        mem<u16>(mem<u32>(a2 + 252) + 8) = P(mem<u16>(a2 + 232));
        mem<u16>(mem<u32>(a2 + 252) + 12) = -11;
        mem<u16>(mem<u32>(a2 + 252) + 14) = 1;
        set_chr_anim(P(mem<u32>(a2 + 252)));
      }
      mem<u16>(a2 + 6) = 0;
      mem<u32>(t) = reinterpret_cast<u32>(&player_task);
      return 0x80120000u;
    }
    return result;
  }
  if ( (s8)result < 1 )
  {
    if ( (result & 0x80u) != 0 )
      return result;
    *a1 = result + 1;
    goto LABEL_8;
  }
  if ( (s8)result < 3 )
  {
    if ( !mem<u16>(a1 + 138) && (g_pad[0].trig & 0x100) != 0 )
      mem<u16>(a1 + 138) = 1;
    if ( mem<u32>(a2 + 144) != mem<u32>(G<s32>(0x805ABDF8) + 1937832) || !mem<u32>(G<s32>(0x805ABDF8) + 1937828) )
      mem<u16>(a1 + 138) = 0;
    ++mem<u32>(a1 + 108);
    while ( 1 )
    {
      result = b_seq(P(a1 + 16), P(t), P(mem<u32>(a1 + 116)));
      if ( !result )
        break;
      v8 = mem<s16>(result + 2);
      if ( v8 == 49 )
      {
        *a1 = 1;
        return result;
      }
      if ( v8 == 71 )
      {
        if ( mem<u16>(result + 4) == 1 )
        {
          if ( mem<u16>(a1 + 138) )
          {
            b_seq_init(P(a1 + 16), P((gc<u8>(0x8032C554))), P(mem<u32>(a1 + 124)));
            mem<s32>(gc<u8>(0x80339E04)) = P(mem<s32>(gc<u8>(0x80339E0C)));
            b_add_judgment_list(P(mem<u32>(a1 + 116)), P(mem<u32>(a2 + 144)), 106, 0, P(a1 + 16), 100);
          }
        }
        else if ( !mem<u16>(result + 4) )
        {
          mem<u16>(a1 + 138) = 0;
        }
      }
    }
  }
  return result;
}

// 8013B354 b_pl07_final_strike__FP11B_PL00_WORKP11BTL_FIGHTERP7task_st
s32 b_pl07_final_strike(u8* a1, u8* a2, task_st* t) {
    u8* v5 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;

  v5 = P(a1);
  switch ( *a1 )
  {
    case 0u:
      ++*a1;
      goto LABEL_3;
    case 1u:
LABEL_3:
      mem<u32>(a2 + 144) = P(mem<u32>(G<s32>(0x805ABDF8) + 1937832));
      if ( mem<u32>(G<s32>(0x805ABDF8) + 1937828) )
      {
        a1 = P((u8*)g_pad[0].held);
        if ( (g_pad[0].trig & 0x100) != 0 )
        {
          v6 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(a2 + 144);
          b_get_atk_pos( P(a2 + 132), P((u8*)(v6 + 72)), (f32)(mem<f32>(a2 + 204) + mem<f32>(v6 + 204)), mem<u16>(a2 + 42892));
          mem<f32>(a2 + 42600) = mem<f32>(v6 + 60) + mem<f32>(v6 + 84);
          mem<f32>(a2 + 42604) = mem<f32>(v6 + 64) + mem<f32>(v6 + 88);
          mem<f32>(a2 + 42608) = mem<f32>(v6 + 68) + mem<f32>(v6 + 92);
          b_seq_init(P(v5 + 16), P((gc<u8>(0x8032C224))), at<u32>(v5, 124));
          a1 = P((u8*)*v5);
          *v5 = (u8)a1 + 1;
        }
      }
      else
      {
        if ( mem<s16>(a2 + 232) != b_get_pl_fwmt(P(a2)) )
        {
          mem<u16>(a2 + 232) = P(b_get_pl_fwmt(P(a2)));
          mem<u16>(mem<u32>(a2 + 252) + 8) = P(mem<u16>(a2 + 232));
          mem<u16>(mem<u32>(a2 + 252) + 12) = -11;
          mem<u16>(mem<u32>(a2 + 252) + 14) = 1;
          set_chr_anim(P(mem<u32>(a2 + 252)));
        }
        mem<u16>(a2 + 6) = 0;
        mem<u32>(t) = reinterpret_cast<u32>(&player_task);
        return 0x80120000u;
      }
      return (s32)a1;
    case 2u:
      ++mem<u32>(a1 + 108);
      break;
    case 3u:
      if ( !mem<u16>(a1 + 138) && (g_pad[0].trig & 0x100) != 0 )
        mem<u16>(a1 + 138) = 1;
      if ( mem<u32>(a2 + 144) != mem<u32>(G<s32>(0x805ABDF8) + 1937832) || !mem<u32>(G<s32>(0x805ABDF8) + 1937828) )
        mem<u16>(a1 + 138) = 0;
      ++mem<u32>(a1 + 108);
      while ( 1 )
      {
        a1 = P((u8*)b_seq(P(v5 + 16), P(t), at<u32>(v5, 116)));
        if ( !a1 )
          break;
        v7 = mem<s16>(a1 + 2);
        if ( v7 == 71 )
        {
          if ( mem<u16>(a1 + 4) == 1 )
          {
            if ( at<u16>(v5, 138) )
            {
              b_seq_init(P(v5 + 16), P((gc<u8>(0x8032C3A4))), at<u32>(v5, 124));
              mem<s16>(gc<u8>(0x80339D98)) = 4;
              b_add_judgment_list(at<u32>(v5, 116), P(mem<u32>(a2 + 144)), 105, 0, P(v5 + 16), 100);
              mem<s16>(gc<u8>(0x80339D98)) = 8;
              b_add_judgment_list(at<u32>(v5, 116), P(mem<u32>(a2 + 144)), 105, 0, P(v5 + 16), 100);
              mem<s16>(gc<u8>(0x80339D98)) = 12;
              b_add_judgment_list(at<u32>(v5, 116), P(mem<u32>(a2 + 144)), 105, 0, P(v5 + 16), 100);
            }
          }
          else if ( !mem<u16>(a1 + 4) )
          {
            at<u16>(v5, 138) = 0;
          }
        }
        else if ( v7 == 49 )
        {
          if ( mem<u32>(a2 + 144) == mem<u32>(G<s32>(0x805ABDF8) + 1937832) && mem<u32>(G<s32>(0x805ABDF8) + 1937828) )
          {
            ++*v5;
          }
          else
          {
            b_seq_init(P(v5 + 16), P((gc<u8>(0x8032C2C4))), at<u32>(v5, 124));
            *v5 = 10;
          }
        }
      }
      return (s32)a1;
    case 4u:
      if ( mem<u32>(a2 + 144) == mem<u32>(G<s32>(0x805ABDF8) + 1937832) && mem<u32>(G<s32>(0x805ABDF8) + 1937828) )
      {
        a1 = P((u8*)g_pad[0].held);
        if ( (g_pad[0].trig & 0x100) != 0 )
        {
          b_seq_init(P(v5 + 16), P((gc<u8>(0x8032C334))), at<u32>(v5, 124));
          mem<s16>(gc<u8>(0x80339D98)) = 19;
          b_add_judgment_list(at<u32>(v5, 116), P(mem<u32>(a2 + 144)), 105, 0, P(v5 + 16), 100);
          mem<s16>(gc<u8>(0x80339D98)) = 23;
          b_add_judgment_list(at<u32>(v5, 116), P(mem<u32>(a2 + 144)), 105, 0, P(v5 + 16), 100);
          mem<s16>(gc<u8>(0x80339D98)) = 27;
          b_add_judgment_list(at<u32>(v5, 116), P(mem<u32>(a2 + 144)), 105, 0, P(v5 + 16), 100);
          mem<s16>(gc<u8>(0x80339D98)) = 31;
          b_add_judgment_list(at<u32>(v5, 116), P(mem<u32>(a2 + 144)), 105, 0, P(v5 + 16), 100);
          a1 = P((u8*)*v5);
          *v5 = (u8)a1 - 1;
        }
      }
      else
      {
        a1 = P((u8*)b_seq_init(P(a1 + 16), P((gc<u8>(0x8032C2C4))), P(mem<u32>(a1 + 124))));
        *v5 = 10;
      }
      return (s32)a1;
    case 0xAu:
      ++mem<u32>(a1 + 108);
      while ( 1 )
      {
        a1 = P((u8*)b_seq(P(v5 + 16), P(t), at<u32>(v5, 116)));
        if ( !a1 )
          break;
        if ( mem<u16>(a1 + 2) == 49 )
          *v5 = 1;
      }
      return (s32)a1;
    default:
      return (s32)a1;
  }
  while ( 1 )
  {
    a1 = P((u8*)b_seq(P(v5 + 16), P(t), at<u32>(v5, 116)));
    if ( !a1 )
      break;
    if ( mem<u16>(a1 + 2) == 49 )
    {
      if ( mem<u32>(G<s32>(0x805ABDF8) + 1937828) )
      {
        b_seq_init(P(v5 + 16), P((gc<u8>(0x8032C334))), at<u32>(v5, 124));
        mem<s16>(gc<u8>(0x80339D98)) = 19;
        b_add_judgment_list(at<u32>(v5, 116), P(mem<u32>(a2 + 144)), 105, 0, P(v5 + 16), 100);
        mem<s16>(gc<u8>(0x80339D98)) = 23;
        b_add_judgment_list(at<u32>(v5, 116), P(mem<u32>(a2 + 144)), 105, 0, P(v5 + 16), 100);
        mem<s16>(gc<u8>(0x80339D98)) = 27;
        b_add_judgment_list(at<u32>(v5, 116), P(mem<u32>(a2 + 144)), 105, 0, P(v5 + 16), 100);
        mem<s16>(gc<u8>(0x80339D98)) = 31;
        b_add_judgment_list(at<u32>(v5, 116), P(mem<u32>(a2 + 144)), 105, 0, P(v5 + 16), 100);
        a1 = P((u8*)*v5);
        *v5 = (u8)a1 + 1;
      }
      else
      {
        a1 = P((u8*)b_seq_init(P(v5 + 16), P((gc<u8>(0x8032C2C4))), at<u32>(v5, 124)));
        *v5 = 10;
      }
      return (s32)a1;
    }
  }
  return (s32)a1;
}

// 8013B910 b_pl00_final_strike__FP11B_PL00_WORKP11BTL_FIGHTERP7task_st
s32 b_pl00_final_strike(u8* a1, u8* a2, task_st* t) {
    s32 result = 0;
    s32 v7 = 0;
    s32 v8 = 0;

  result = *a1;
  v7 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(a2 + 144);
  if ( (s8)result == 2 )
  {
    if ( mem<u16>(a1 + 138) )
      b_seq_init(P(a1 + 16), P((gc<u8>(0x8032C714))), P(mem<u32>(a1 + 124)));
    else
      b_seq_init(P(a1 + 16), P((gc<u8>(0x8032C674))), P(mem<u32>(a1 + 124)));
    if ( mem<s32>(G<s32>(0x805ABDF8) + 1937828) > 0 )
      b_add_judgment_list2(P(mem<u32>(a1 + 116)), mem<s16>(v7 + 12), 97, 0, P(a1 + 16), 100);
    mem<f32>(a2 + 42600) = mem<f32>(v7 + 60) + mem<f32>(v7 + 84);
    mem<f32>(a2 + 42604) = mem<f32>(v7 + 64) + mem<f32>(v7 + 88);
    mem<f32>(a2 + 42608) = mem<f32>(v7 + 68) + mem<f32>(v7 + 92);
    mem<u16>(a1 + 138) = 0;
    result = *a1;
    *a1 = result + 1;
  }
  else if ( (s8)result >= 2 )
  {
    if ( (s8)result < 4 )
    {
      if ( (g_pad[0].trig & 0x100) != 0 && mem<s32>(a1 + 108) <= 50 )
        mem<u16>(a1 + 138) = 1;
      ++mem<u32>(a1 + 108);
      while ( 1 )
      {
        result = b_seq(P(a1 + 16), P(t), P(mem<u32>(a1 + 116)));
        if ( !result )
          break;
        v8 = mem<s16>(result + 2);
        if ( v8 == 49 )
        {
          *a1 = 1;
          return result;
        }
        if ( v8 == 71 && mem<u16>(a1 + 138) && mem<s32>(G<s32>(0x805ABDF8) + 1937828) > 0 )
        {
          if ( mem<u32>(a2 + 144) == mem<u32>(G<s32>(0x805ABDF8) + 1937832) )
            --*a1;
          else
            mem<u16>(a1 + 138) = 0;
        }
      }
    }
  }
  else
  {
    if ( (u8)result )
    {
      if ( (result & 0x80u) != 0 )
        return result;
    }
    else
    {
      *a1 = 1;
    }
    mem<u32>(a2 + 144) = P(mem<u32>(G<s32>(0x805ABDF8) + 1937832));
    if ( mem<u32>(G<s32>(0x805ABDF8) + 1937828) )
    {
      result = (s32)g_pad[0].held;
      if ( (g_pad[0].trig & 0x100) != 0 )
      {
        mem<u16>(a1 + 138) = 0;
        result = *a1;
        *a1 = result + 1;
      }
    }
    else
    {
      if ( mem<s16>(a2 + 232) != b_get_pl_fwmt(P(a2)) )
      {
        mem<u16>(a2 + 232) = P(b_get_pl_fwmt(P(a2)));
        mem<u16>(mem<u32>(a2 + 252) + 8) = P(mem<u16>(a2 + 232));
        mem<u16>(mem<u32>(a2 + 252) + 12) = -11;
        mem<u16>(mem<u32>(a2 + 252) + 14) = 1;
        set_chr_anim(P(mem<u32>(a2 + 252)));
      }
      mem<u16>(a2 + 6) = 0;
      mem<u32>(t) = reinterpret_cast<u32>(&player_task);
      return 0x80120000u;
    }
  }
  return result;
}

// 8013BBC8 pl00_final_strike__FP7task_st
void pl00_final_strike(task_st* t) {
    u8* v2 = nullptr;
    s32 v3 = 0;
    s32 result = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    u32* v11 = nullptr;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    u32* v17 = nullptr;
    s32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    u32* v21 = nullptr;

  v2 = P(&t->at<u8>(24));
  v3 = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(140);
  result = b_sub_weapon_motion_check(P((u8*)v3));
  if ( !mem<u16>(v3 + 238) )
    do_chr_anim(P(mem<u32>(v3 + 252)));
  v5 = mem<u32>(v3 + 584);
  if ( v5 == 1 )
  {
    b_pl07_final_strike(P(v2), P((u8*)v3), P(t));
    v12 = mem<u32>(v3 + 42896);
    if ( v12 )
      mem<u32>(v3 + 42896) = P(v12 - 1);
    v13 = mem<u32>(v3 + 42900);
    if ( v13 )
      mem<u32>(v3 + 42900) = P(v13 - 1);
    result = G<s32>(0x805ABDF8) + 1966080;
    if ( mem<s32>(G<s32>(0x805ABDF8) + 1937828) > 0 && mem<f32>(v3 + 72) == mem<f32>(v3 + 60) )
    {
      v14 = v3;
      v15 = v3;
      v16 = 0;
      v17 = P((gc<u8>(0x805AB940)));
      do
      {
        result = (u16)g_pad[0].trig;
        if ( ((u16)g_pad[0].trig & mem<u32>(v17)) != 0 && !mem<u32>(v14 + 42896) )
        {
          mem<u32>(v14 + 42896) = 50;
          result = call_fn<s32>(mem<u32>(gc<u8>(0x8034406C) + 2 * (46 * mem<s16>(v15 + 42850))), v16, mem<s16>(v15 + 42850), v3, t);
        }
        ++v16;
        v14 += 4;
        v15 += 2;
        ++v17;
      }
      while ( v16 < 2 );
    }
  }
  else if ( v5 >= 1 )
  {
    if ( v5 < 3 )
    {
      b_pl08_final_strike(P(v2), P((u8*)v3), P(t));
      v18 = mem<u32>(v3 + 42896);
      if ( v18 )
        mem<u32>(v3 + 42896) = P(v18 - 1);
      result = G<s32>(0x805ABDF8) + 1966080;
      if ( mem<s32>(G<s32>(0x805ABDF8) + 1937828) > 0 && mem<f32>(v3 + 72) == mem<f32>(v3 + 60) )
      {
        v19 = v3;
        v20 = 0;
        v21 = P((gc<u8>(0x805AB940)));
        do
        {
          result = (u16)g_pad[0].trig;
          if ( ((u16)g_pad[0].trig & mem<u32>(v21)) != 0 && !mem<u32>(v3 + 42896) )
          {
            mem<u32>(v3 + 42896) = 50;
            result = call_fn<s32>(mem<u32>(gc<u8>(0x8034406C) + 2 * (46 * mem<s16>(v19 + 42850))), v20, mem<s16>(v19 + 42850), v3, t);
          }
          ++v20;
          v19 += 2;
          ++v21;
        }
        while ( v20 < 2 );
      }
    }
  }
  else if ( v5 >= 0 )
  {
    b_pl00_final_strike(P(v2), P((u8*)v3), P(t));
    v6 = mem<u32>(v3 + 42896);
    if ( v6 )
      mem<u32>(v3 + 42896) = P(v6 - 1);
    v7 = mem<u32>(v3 + 42900);
    if ( v7 )
      mem<u32>(v3 + 42900) = P(v7 - 1);
    result = G<s32>(0x805ABDF8) + 1966080;
    if ( mem<s32>(G<s32>(0x805ABDF8) + 1937828) > 0 && mem<f32>(v3 + 72) == mem<f32>(v3 + 60) )
    {
      v8 = v3;
      v9 = v3;
      v10 = 0;
      v11 = P((gc<u8>(0x805AB940)));
      do
      {
        result = (u16)g_pad[0].trig;
        if ( ((u16)g_pad[0].trig & mem<u32>(v11)) != 0 && !mem<u32>(v8 + 42896) )
        {
          mem<u32>(v8 + 42896) = 50;
          result = call_fn<s32>(mem<u32>(gc<u8>(0x8034406C) + 2 * (46 * mem<s16>(v9 + 42850))), v10, mem<s16>(v9 + 42850), v3, t);
        }
        ++v10;
        v8 += 4;
        v9 += 2;
        ++v11;
      }
      while ( v10 < 2 );
    }
  }
  return;
}

// 8013BEF8 b_pl00_act_trg_lv_init__Fv
s32 b_pl00_act_trg_lv_init() {
  (&G<s16>(0x804A3274))[0] = 0;
  return (s32)&g_frameCount;
}

// 8013BF0C pl00_hyper_mode_status_set__FP11BTL_FIGHTER
s32 pl00_hyper_mode_status_set(u8* a1) {
    s32 v2 = 0;
    s32 result = 0;

  if ( mem<u16>(a1 + 6) != 13 )
    b_speed_reel_cheange_req();
  v2 = mem<u32>(a1 + 584);
  if ( v2 == 1 )
  {
    mem<u32>(a1 + 336) = P(150 * mem<u32>(a1 + 336) / 100);
    mem<u32>(a1 + 344) = P(150 * mem<u32>(a1 + 344) / 100);
    mem<u32>(a1 + 356) = P(150 * mem<u32>(a1 + 356) / 100);
    mem<u32>(a1 + 368) = P(125 * mem<u32>(a1 + 368) / 100);
    mem<u32>(a1 + 42828) = P(125 * mem<u32>(a1 + 42828) / 100);
    mem<u32>(a1 + 372) = 50;
    mem<u32>(a1 + 376) = 100;
    mem<u32>(a1 + 380) = 0;
    mem<u32>(a1 + 384) = 0;
    mem<u32>(a1 + 388) = 2;
    mem<u32>(a1 + 492) = 0;
    mem<u32>(a1 + 496) = 0;
    mem<u32>(a1 + 396) = 0;
    mem<u32>(a1 + 400) = 0;
    mem<u32>(a1 + 404) = 0;
    mem<u32>(a1 + 408) = 0;
    mem<u32>(a1 + 416) = 4;
    mem<u32>(a1 + 420) = 4;
    mem<u32>(a1 + 424) = 2;
    mem<u32>(a1 + 428) = 2;
    mem<u32>(a1 + 432) = 2;
    mem<u32>(a1 + 436) = 2;
    mem<u32>(a1 + 440) = 2;
    mem<u32>(a1 + 444) = 10;
    mem<u32>(a1 + 448) = 10;
    mem<u32>(a1 + 452) = 10;
    mem<u32>(a1 + 456) = 10;
    mem<u32>(a1 + 460) = 10;
    mem<u32>(a1 + 464) = 10;
    mem<u32>(a1 + 468) = 10;
    mem<u32>(a1 + 472) = 10;
    mem<u32>(a1 + 476) = 10;
    mem<u32>(a1 + 480) = 10;
    mem<u32>(a1 + 484) = 10;
    mem<u32>(a1 + 488) = 10;
    mem<u16>(a1 + 42784) = 7;
    mem<f32>(a1 + 42856) = mem<f32>(gc<u8>(0x8032BC18));
    mem<f32>(a1 + 42860) = mem<f32>(gc<u8>(0x8032BC1C));
    mem<f32>(a1 + 42864) = mem<f32>(gc<u8>(0x8032BC20));
    mem<f32>(a1 + 84) = mem<f32>(gc<u8>(0x8032BBF4));
    mem<f32>(a1 + 88) = mem<f32>(gc<u8>(0x8032BBF8));
    mem<f32>(a1 + 92) = mem<f32>(gc<u8>(0x8032BBFC));
    mem<f32>(a1 + 96) = mem<f32>(gc<u8>(0x8032BC00));
    mem<f32>(a1 + 100) = mem<f32>(gc<u8>(0x8032BC04));
    mem<f32>(a1 + 104) = mem<f32>(gc<u8>(0x8032BC08));
    mem<f32>(a1 + 108) = mem<f32>(gc<u8>(0x8032BC0C));
    mem<f32>(a1 + 112) = mem<f32>(gc<u8>(0x8032BC10));
    mem<f32>(a1 + 116) = mem<f32>(gc<u8>(0x8032BC14));
  }
  else if ( v2 )
  {
    mem<u32>(a1 + 356) = P(200 * mem<u32>(a1 + 356) / 100);
    mem<u32>(a1 + 368) = P(150 * mem<u32>(a1 + 368) / 100);
    mem<u32>(a1 + 42828) = P(140 * mem<u32>(a1 + 42828) / 100);
    mem<u32>(a1 + 372) = 100;
    mem<u32>(a1 + 376) = 100;
    mem<u32>(a1 + 380) = 50;
    mem<u32>(a1 + 384) = 0;
    mem<u32>(a1 + 388) = 10;
    mem<u32>(a1 + 492) = 0;
    mem<u32>(a1 + 496) = 0;
    mem<u32>(a1 + 396) = 100;
    mem<u32>(a1 + 400) = 100;
    mem<u32>(a1 + 404) = 100;
    mem<u32>(a1 + 408) = 100;
    mem<u32>(a1 + 416) = 2;
    mem<u32>(a1 + 420) = 2;
    mem<u32>(a1 + 424) = 2;
    mem<u32>(a1 + 428) = 2;
    mem<u32>(a1 + 432) = 2;
    mem<u32>(a1 + 436) = 2;
    mem<u32>(a1 + 440) = 2;
    mem<u32>(a1 + 444) = 10;
    mem<u32>(a1 + 448) = 10;
    mem<u32>(a1 + 452) = 10;
    mem<u32>(a1 + 456) = 10;
    mem<u32>(a1 + 460) = 10;
    mem<u32>(a1 + 464) = 10;
    mem<u32>(a1 + 468) = 10;
    mem<u32>(a1 + 472) = 10;
    mem<u32>(a1 + 476) = 10;
    mem<u32>(a1 + 480) = 10;
    mem<u32>(a1 + 484) = 10;
    mem<u32>(a1 + 488) = 10;
    mem<u16>(a1 + 42784) = 8;
    mem<f32>(a1 + 42856) = mem<f32>(gc<u8>(0x8032BC84));
    mem<f32>(a1 + 42860) = mem<f32>(gc<u8>(0x8032BC88));
    mem<f32>(a1 + 42864) = mem<f32>(gc<u8>(0x8032BC8C));
    mem<f32>(a1 + 84) = mem<f32>(gc<u8>(0x8032BC60));
    mem<f32>(a1 + 88) = mem<f32>(gc<u8>(0x8032BC64));
    mem<f32>(a1 + 92) = mem<f32>(gc<u8>(0x8032BC68));
    mem<f32>(a1 + 96) = mem<f32>(gc<u8>(0x8032BC6C));
    mem<f32>(a1 + 100) = mem<f32>(gc<u8>(0x8032BC70));
    mem<f32>(a1 + 104) = mem<f32>(gc<u8>(0x8032BC74));
    mem<f32>(a1 + 108) = mem<f32>(gc<u8>(0x8032BC78));
    mem<f32>(a1 + 112) = mem<f32>(gc<u8>(0x8032BC7C));
    mem<f32>(a1 + 116) = mem<f32>(gc<u8>(0x8032BC80));
  }
  else
  {
    btl_pl_le_reset(P(a1));
    mem<u32>(a1 + 42828) = P(mem<u32>(a1 + 42832));
    mem<u16>(a1 + 42784) = 0;
    mem<f32>(a1 + 42856) = mem<f32>(gc<u8>(0x8032B924));
    mem<f32>(a1 + 42860) = mem<f32>(gc<u8>(0x8032B928));
    mem<f32>(a1 + 42864) = mem<f32>(gc<u8>(0x8032B92C));
    mem<f32>(a1 + 84) = mem<f32>(gc<u8>(0x8032B900));
    mem<f32>(a1 + 88) = mem<f32>(gc<u8>(0x8032B904));
    mem<f32>(a1 + 92) = mem<f32>(gc<u8>(0x8032B908));
    mem<f32>(a1 + 96) = mem<f32>(gc<u8>(0x8032B90C));
    mem<f32>(a1 + 100) = mem<f32>(gc<u8>(0x8032B910));
    mem<f32>(a1 + 104) = mem<f32>(gc<u8>(0x8032B914));
    mem<f32>(a1 + 108) = mem<f32>(gc<u8>(0x8032B918));
    mem<f32>(a1 + 112) = mem<f32>(gc<u8>(0x8032B91C));
    mem<f32>(a1 + 116) = mem<f32>(gc<u8>(0x8032B920));
  }
  if ( mem<s32>(a1 + 344) > 9999 )
    mem<u32>(a1 + 344) = 9999;
  result = mem<u32>(a1 + 344);
  if ( mem<u32>(a1 + 336) > result )
    mem<u32>(a1 + 336) = P(result);
  return result;
}

// 8013C30C p00_disp_task__FP7task_st
void p00_disp_task(task_st* t) {
    alignas(8) u8 frame_[2568] = {};  // original stack layout
    f32& v23 = *reinterpret_cast<f32*>(frame_ + 8);
    f32& v24 = *reinterpret_cast<f32*>(frame_ + 12);
    f32& v25 = *reinterpret_cast<f32*>(frame_ + 16);
    MATRIX (&v26)[48] = *reinterpret_cast<MATRIX (*)[48]>(frame_ + 20);
    MATRIX (&v27)[52] = *reinterpret_cast<MATRIX (*)[52]>(frame_ + 68);
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    u32 v7 = 0;
    u32 v8 = 0;
    u32 v9 = 0;
    s32 v10 = 0;
    s32 result = 0;
    s32 v12 = 0;
    u64 v13 = 0;
    u64 v14 = 0;
    u8* v15 = nullptr;
    s32 i = 0;
    u8* v17 = nullptr;
    s32 j = 0;
    s32 k = 0;
    u64 v20 = 0;
    u64 v21 = 0;
    u64 v22 = 0;

  v2 = t->at<u32>(12);
  v3 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(v2 + 140);
  v4 = mem<u32>(v3 + 16);
  v5 = mem<u32>(v3 + 24);
  v6 = mem<u32>(v3 + 28);
  v7 = mem<u32>(v3 + 36);
  v8 = mem<u32>(v3 + 32);
  v9 = mem<u32>(v3 + 40);
  v10 = mem<u32>(v3 + 20);
  if ( b_disp_task_kill_check(P((u8*)v3)) )
  {
    mem<u32>(v2 + 176) = 2;
    return kill_task(P(t));
  }
  else
  {
    result = b_obj_disp_check(P((u8*)v3));
    if ( result )
    {
      v12 = mem<u32>(v3 + 584);
      if ( v12 == 1 )
      {
        if ( b_lod_check(P((u8*)v3)) )
          result = btl_normal_disp(P((u8*)v3), "b_p07", "b_p07_o", "b_p07_s");
        else
          result = btl_normal_disp(P((u8*)v3), "b_p07", "b_p07s_o", "b_p07_s");
      }
      else if ( v12 >= 1 )
      {
        if ( v12 < 3 )
        {
          if ( b_lod_check(P((u8*)v3)) )
            btl_normal_disp(P((u8*)v3), "b_p08", "b_p08_o", "b_p08_s");
          else
            btl_normal_disp(P((u8*)v3), "b_p08s", "b_p08s_o", "b_p08_s");
          v15 = P((u8*)&G<u8>(0x80563588));
          mem<u32>(v2 + 176) = 1;
          for ( i = 0; i < 3; ++i )
          {
            mul_matrix( P((u8*)(v3 + 156)), P((u8*)(mem<u32>(v3 + 252) + 48 * mem<u32>(v2 + 180) + 792)), P(v15));
            mul_matrix(P(v15), P((u8*)(mem<u32>(v2 + 164) + 48 * (i + 1) + 792)), P(v15));
            mul_matrix( P((u8*)(v3 + 156)), P((u8*)(mem<u32>(v3 + 252) + 48 * mem<u32>(v2 + 180) + 3864)), P(v27));
            rot_trans_vect(P((gc<u8>(0x80354AD0) + 1 * (12 * i + 36))), P((u8*)&v23), P(v27));
            trans_matrix2(v23, v24, v25, P(v15));
            v15 += 48;
          }
          v17 = P((gc<u8>(0x80354AD0)));
          for ( j = 0; j < 3; ++j )
          {
            mul_matrix( P((u8*)(v3 + 156)), P((u8*)(mem<u32>(v3 + 252) + 48 * mem<u32>(v2 + 184) + 792)), P((u8*)&G<u8>(0x80563588) + 48 * j + 144));
            mul_matrix( P((u8*)&G<u8>(0x80563588) + 48 * j + 144), P((u8*)(mem<u32>(v2 + 168) + 48 * (j + 1) + 792)), P((u8*)&G<u8>(0x80563588) + 48 * j + 144));
            mul_matrix( P((u8*)(v3 + 156)), P((u8*)(mem<u32>(v3 + 252) + 48 * mem<u32>(v2 + 184) + 3864)), P(v27));
            rot_trans_vect(P(v17), P((u8*)&v23), P(v27));
            trans_matrix2(v23, v24, v25, P((u8*)&G<u8>(0x80563588) + 48 * j + 144));
            v17 += 12;
          }
          for ( k = 0; k < 2; ++k )
          {
            mul_matrix( P((u8*)(v3 + 156)), P((u8*)(mem<u32>(v3 + 252) + 48 * mem<u32>(v2 + 188) + 792)), P((u8*)&G<u8>(0x80563588) + 48 * k + 288));
            mul_matrix( P((u8*)&G<u8>(0x80563588) + 48 * k + 288), P((u8*)(mem<u32>(v2 + 172) + 48 * (k + 1) + 792)), P((u8*)&G<u8>(0x80563588) + 48 * k + 288));
          }
        }
      }
      else if ( v12 >= 0 )
      {
        btl_normal_disp(P((u8*)v3), "b_p00", "b_p00_o", "b_p00_s");
        v13 = name2id("b_p00_f0");
        disp_eob_extra( P((u8*)(v3 + 156)), P((u8*)(mem<u32>(v3 + 252) + 3864)), v13, v8, v4, v5, P((u8*)(v3 + 48)));
        v14 = name2id("b_p00_l");
        disp_eob_extra( P((u8*)(v3 + 156)), P((u8*)(mem<u32>(v3 + 252) + 3864)), v14, 0xFFFFFFFF, 17, 12, P((u8*)(v3 + 48)));
      }
      if ( mem<u32>(v3 + 52) )
      {
        mul_matrix( P((u8*)(v3 + 156)), P((u8*)(mem<u32>(v3 + 252) + 48 * mem<s16>(v2 + 160) + 792)), P(&t->at<u8>(152)));
        get_bone_matrix(P(v26), P(mem<u32>(v3 + 252)), mem<s16>(v2 + 160));
        mul_matrix(P(&t->at<u8>(152)), P(v26), P(&t->at<u8>(152)));
        v20 = name2id(P(mem<u32>(gc<u8>(0x80354A70) + 4 * (3 * mem<s16>(v2 + 158)))));
        disp_eob_extra( P(&t->at<u8>(152)), P((u8*)(mem<u32>(v2 + 152) + 3864)), v20, v8, v4, v5, P((u8*)(v3 + 48)));
        if ( v6 )
        {
          v21 = name2id(P(mem<u32>(gc<u8>(0x80354A70) + 4 * (3 * mem<s16>(v2 + 158) + 1))));
          disp_eob_extra( P(&t->at<u8>(152)), P((u8*)(mem<u32>(v2 + 152) + 3864)), v21, v9, v10, 12, nullptr);
        }
        v22 = name2id(P(mem<u32>(gc<u8>(0x80354A70) + 4 * (3 * mem<s16>(v2 + 158) + 2))));
        return disp_eob_extra( P(&t->at<u8>(152)), P((u8*)(mem<u32>(v2 + 152) + 3864)), v22, v7, 17, -1, nullptr);
      }
    }
    else if ( mem<u32>(v3 + 584) == 2 && mem<u32>(v2 + 176) != 2 )
    {
      mem<u32>(v2 + 176) = 0;
    }
  }
  return;
}

// 8013C7D4 p00_view_task__FP7task_st
void p00_view_task(task_st* t) {
    alignas(8) u8 frame_[2760] = {};  // original stack layout
    f32& v35 = *reinterpret_cast<f32*>(frame_ + 8);
    f32& v36 = *reinterpret_cast<f32*>(frame_ + 12);
    f32& v37 = *reinterpret_cast<f32*>(frame_ + 16);
    MATRIX (&v38)[48] = *reinterpret_cast<MATRIX (*)[48]>(frame_ + 20);
    MATRIX (&v39)[56] = *reinterpret_cast<MATRIX (*)[56]>(frame_ + 68);
    s32 v2 = 0;
    s32 v3 = 0;
    u64 v4 = 0;
    u64 v5 = 0;
    u64 v6 = 0;
    u64 v7 = 0;
    u64 v8 = 0;
    char* v9 = nullptr;
    s32 m = 0;
    s32 v11 = 0;
    char* v12 = nullptr;
    u64 v13 = 0;
    u32* v14 = nullptr;
    u32* v15 = nullptr;
    u32* v16 = nullptr;
    u32* v17 = nullptr;
    s32 v18 = 0;
    u64 v19 = 0;
    u64 v20 = 0;
    u64 v21 = 0;
    u64 v22 = 0;
    u64 v23 = 0;
    u64 v24 = 0;
    u64 v25 = 0;
    u64 v26 = 0;
    u64 v27 = 0;
    u64 v28 = 0;
    u8* v29 = nullptr;
    s32 i = 0;
    u8* v31 = nullptr;
    s32 j = 0;
    s32 k = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = (s8)mem<u8>(a1 + 24);
  if ( v2 == 1 )
  {
    a1 = P(mem<u32>(a1 + 280));
    if ( mem<u32>(a1) )
    {
      if ( mem<u32>(a1) == 2 )
      {
        v14 = P(t->at<u32>(228));
        mem<u32>(v14 + (1)) = 0;
        mem<u32>(v14) = 0;
        if ( t->at<u32>(276) == 2 )
        {
          t->at<u32>(248) = 2;
          v16 = P(t->at<u32>(236));
          mem<u32>(v16 + (1)) = 0;
          mem<u32>(v16) = 0;
          v17 = P(t->at<u32>(240));
          mem<u32>(v17 + (1)) = 0;
          mem<u32>(v17) = 0;
          v15 = P(t->at<u32>(244));
        }
        else
        {
          v15 = P(t->at<u32>(232));
        }
        mem<u32>(v15 + (1)) = 0;
        mem<u32>(v15) = 0;
        ++t->at<u8>(24);
      }
      else
      {
        do_chr_anim(P(t->at<u32>(228)));
        v18 = t->at<u32>(276);
        if ( v18 == 1 )
        {
          v25 = name2id("b_p07");
          disp_eob_extra( P(t->at<u32>(272)), P((u8*)(t->at<u32>(228) + 3864)), v25, 0xFFFFFFFF, -17, 13, nullptr);
          v26 = name2id("b_p07_o");
          return disp_eob_extra( P(t->at<u32>(272)), P((u8*)(t->at<u32>(228) + 3864)), v26, 0xFFFFFFFF, -17, 12, nullptr);
        }
        else if ( v18 >= 1 )
        {
          if ( v18 < 3 )
          {
            v27 = name2id("b_p08");
            disp_eob_extra( P(t->at<u32>(272)), P((u8*)(t->at<u32>(228) + 3864)), v27, 0xFFFFFFFF, -17, 13, nullptr);
            v28 = name2id("b_p08_o");
            disp_eob_extra( P(t->at<u32>(272)), P((u8*)(t->at<u32>(228) + 3864)), v28, 0xFFFFFFFF, -17, 12, nullptr);
            v29 = P((u8*)&G<u8>(0x80563588));
            for ( i = 0; i < 3; ++i )
            {
              mul_matrix( P(t->at<u32>(272)), P((u8*)(t->at<u32>(228) + 48 * t->at<u32>(252) + 792)), P(v29));
              mul_matrix(P(v29), P((u8*)(t->at<u32>(236) + 48 * (i + 1) + 792)), P(v29));
              mul_matrix( P(t->at<u32>(272)), P((u8*)(t->at<u32>(228) + 48 * t->at<u32>(252) + 3864)), P(v38));
              rot_trans_vect(P((gc<u8>(0x80354AD0) + 1 * (12 * i + 36))), P((u8*)&v35), P(v38));
              trans_matrix2(v35, v36, v37, P(v29));
              v29 += 48;
            }
            v31 = P((gc<u8>(0x80354AD0)));
            for ( j = 0; j < 3; ++j )
            {
              mul_matrix( P(t->at<u32>(272)), P((u8*)(t->at<u32>(228) + 48 * t->at<u32>(256) + 792)), P((u8*)&G<u8>(0x80563588) + 48 * j + 144));
              mul_matrix( P((u8*)&G<u8>(0x80563588) + 48 * j + 144), P((u8*)(t->at<u32>(240) + 48 * (j + 1) + 792)), P((u8*)&G<u8>(0x80563588) + 48 * j + 144));
              mul_matrix( P(t->at<u32>(272)), P((u8*)(t->at<u32>(228) + 48 * t->at<u32>(256) + 3864)), P(v38));
              rot_trans_vect(P(v31), P((u8*)&v35), P(v38));
              trans_matrix2(v35, v36, v37, P((u8*)&G<u8>(0x80563588) + 48 * j + 144));
              v31 += 12;
            }
            for ( k = 0; k < 2; ++k )
            {
              mul_matrix( P(t->at<u32>(272)), P((u8*)(t->at<u32>(228) + 48 * t->at<u32>(260) + 792)), P((u8*)&G<u8>(0x80563588) + 48 * k + 288));
              mul_matrix( P((u8*)&G<u8>(0x80563588) + 48 * k + 288), P((u8*)(t->at<u32>(244) + 48 * (k + 1) + 792)), P((u8*)&G<u8>(0x80563588) + 48 * k + 288));
            }
          }
        }
        else if ( v18 >= 0 )
        {
          v19 = name2id("b_p00");
          disp_eob_extra( P(t->at<u32>(272)), P((u8*)(t->at<u32>(228) + 3864)), v19, 0xFFFFFFFF, -17, 13, nullptr);
          v20 = name2id("b_p00_o");
          disp_eob_extra( P(t->at<u32>(272)), P((u8*)(t->at<u32>(228) + 3864)), v20, 0xFFFFFFFF, -17, 12, nullptr);
          v21 = name2id("b_p00_f0");
          disp_eob_extra( P(t->at<u32>(272)), P((u8*)(t->at<u32>(228) + 3864)), v21, 0xFFFFFFFF, -17, 13, nullptr);
          v22 = name2id("b_p00_l");
          disp_eob_extra( P(t->at<u32>(272)), P((u8*)(t->at<u32>(228) + 3864)), v22, 0xFFFFFFFF, -17, 12, nullptr);
          mul_matrix( P(t->at<u32>(272)), P((u8*)(t->at<u32>(228) + 48 * t->at<s16>(268) + 792)), P(&t->at<u8>(284)));
          get_bone_matrix(P(v39), P(t->at<u32>(228)), t->at<s16>(268));
          mul_matrix(P(&t->at<u8>(284)), P(v39), P(&t->at<u8>(284)));
          v23 = name2id(P(mem<u32>(gc<u8>(0x80354A70) + 4 * (3 * t->at<s16>(266)))));
          disp_eob_extra( P(&t->at<u8>(284)), P((u8*)(t->at<u32>(232) + 3864)), v23, 0xFFFFFFFF, -17, 13, nullptr);
          v24 = name2id(P(mem<u32>(gc<u8>(0x80354A70) + 4 * (3 * t->at<s16>(266) + 1))));
          return disp_eob_extra( P(&t->at<u8>(284)), P((u8*)(t->at<u32>(232) + 3864)), v24, 0xFFFFFFFF, -17, 12, nullptr);
        }
      }
    }
  }
  else if ( v2 >= 1 )
  {
    if ( v2 < 3 )
    {
      mem<u32>(mem<u32>(a1 + 280)) = 3;
      return kill_task(P(a1));
    }
  }
  else if ( v2 >= 0 )
  {
    v3 = mem<u32>(a1 + 276);
    if ( v3 == 1 )
    {
      v5 = name2id("b_p07");
      t->at<u32>(228) = P(alloc_chr_info(v5));
    }
    else
    {
      if ( v3 )
        v4 = name2id("b_p08");
      else
        v4 = name2id("b_p00");
      t->at<u32>(228) = P(alloc_chr_info(v4));
    }
    t->at<u32>(88) = P(t->at<u32>(228));
    t->at<u32>(52) = P(t->at<u32>(272));
    t->at<u16>(224) = 0;
    t->at<u16>(226) = P(mem<u32>((u32)((gc<u8>(0x8034550C))) + 4 * (11 * (&G<s16>(0x804A2D60))[0])));
    mem<u16>(t->at<u32>(228) + 8) = 0;
    mem<u16>(t->at<u32>(228) + 12) = 0;
    mem<u16>(t->at<u32>(228) + 14) = 1;
    set_chr_anim(P(t->at<u32>(228)));
    if ( t->at<u32>(276) == 2 )
    {
      t->at<u32>(252) = 11;
      t->at<u32>(256) = 6;
      t->at<u32>(260) = 14;
      v6 = name2id("P_DXJR00");
      t->at<u32>(236) = P(alloc_chr_info(v6));
      v7 = name2id("P_DXJL00");
      t->at<u32>(240) = P(alloc_chr_info(v7));
      v8 = name2id("P_DXJC00");
      t->at<u32>(244) = P(alloc_chr_info(v8));
      mem<u16>(t->at<u32>(236) + 8) = 0;
      mem<u16>(t->at<u32>(236) + 12) = 0;
      mem<u16>(t->at<u32>(236) + 14) = 1;
      set_chr_anim(P(t->at<u32>(236)));
      mem<u16>(t->at<u32>(240) + 8) = 0;
      mem<u16>(t->at<u32>(240) + 12) = 0;
      mem<u16>(t->at<u32>(240) + 14) = 1;
      set_chr_anim(P(t->at<u32>(240)));
      mem<u16>(t->at<u32>(244) + 8) = 0;
      mem<u16>(t->at<u32>(244) + 12) = 0;
      mem<u16>(t->at<u32>(244) + 14) = 1;
      set_chr_anim(P(t->at<u32>(244)));
      t->at<u32>(248) = 1;
      v9 = P((char*)&G<u8>(0x80563588));
      for ( m = 0; m < 6; ++m )
      {
        make_efc(174, P(v9), P(&t->at<u8>(248)), 0, P(t), 0.0f, 0.0f, 0.0f, 1.0f);
        v9 += 48;
      }
      v11 = 6;
      v12 = P((char*)&G<u8>(0x805636A8));
      do
      {
        make_efc(173, P(v12), P(&t->at<u8>(248)), 0, P(t), 0.0f, 0.0f, 0.0f, 1.0f);
        ++v11;
        v12 += 48;
      }
      while ( v11 < 8 );
    }
    else
    {
      t->at<u16>(266) = P(mem<u32>((u32)((gc<u8>(0x8034550C))) + 4 * (11 * (&G<s16>(0x804A2D60))[0])));
      v13 = name2id(P(mem<u32>(gc<u8>(0x80354A70) + 4 * (3 * t->at<s16>(266)))));
      t->at<u32>(232) = P(alloc_chr_info(v13));
      t->at<u16>(268) = 30;
      mem<u16>(t->at<u32>(232) + 8) = 0;
      mem<u16>(t->at<u32>(232) + 12) = 0;
      mem<u16>(t->at<u32>(232) + 14) = 1;
      set_chr_anim(P(t->at<u32>(232)));
    }
    ++t->at<u8>(24);
  }
  return;
}

// 8013CF94 sub_8013CF94
s32 sub_8013CF94(s32 a1, s32 a2, s32 a3) {
    u32* result = nullptr;

  result = P((u32*)b_make_task(p00_view_task, nullptr, 0x242A0200u));
  mem<u32>(result + (68)) = P(a1);
  mem<u32>(result + (70)) = P(a2);
  mem<u32>(result + (69)) = P(a3);
  return P(result);
}

// 8013CFFC sub_8013CFFC
s32 sub_8013CFFC(u32* result) {
  if ( mem<u32>(G<s32>(0x805ABDF8) + 43896 * mem<u32>(result + (35)) + 584) != 2 )
  {
    result = P((u32*)mem<u32>(result + (38)));
    mem<u32>(result + (1)) = 0;
    mem<u32>(result) = 0;
  }
  return P(result);
}

// 8013D034 pl00_weapon_alloc__FP7task_st
void pl00_weapon_alloc(task_st* t) {
    u64 v2 = 0;

  t->at<u16>(158) = P(mem<u32>((u32)((gc<u8>(0x80345508))) + 4 * (11 * mem<u32>(G<s32>(0x805ABDF8) + 43896 * t->at<u32>(140) + 508) + 1)));
  v2 = name2id(P(mem<u32>(gc<u8>(0x80354A70) + 4 * (3 * t->at<s16>(158)))));
  t->at<u32>(152) = P(alloc_chr_info(v2));
  t->at<u16>(156) = 0;
  t->at<u16>(160) = 30;
  mem<u16>(t->at<u32>(152) + 8) = P(t->at<u16>(156));
  mem<u16>(t->at<u32>(152) + 12) = 0;
  mem<u16>(t->at<u32>(152) + 14) = 1;
  return set_chr_anim(P(t->at<u32>(152)));
}

// 8013D0E8 pl00_chr_alloc__FP7task_st
void pl00_chr_alloc(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    u64 v4 = 0;
    u64 v6 = 0;
    u64 v7 = 0;
    u64 v8 = 0;
    u64 v9 = 0;
    u64 v10 = 0;
    char* v11 = nullptr;
    s32 i = 0;
    s32 v13 = 0;
    char* v14 = nullptr;

  v2 = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(140);
  v3 = mem<u32>(v2 + 584);
  if ( v3 == 1 )
  {
    v6 = name2id("b_p07");
    mem<u32>(v2 + 252) = P(alloc_chr_info(v6));
    mem<u32>(v2 + 42648) = P(mem<u32>(v2 + 252));
    mem<u16>(v2 + 42840) = 93;
    mem<u16>(v2 + 42842) = 51;
    mem<u16>(v2 + 42844) = 52;
    mem<u32>(v2 + 42888) = 1;
    return;
  }
  else if ( v3 )
  {
    v7 = name2id("b_p08");
    mem<u32>(v2 + 252) = P(alloc_chr_info(v7));
    mem<u32>(v2 + 42648) = P(mem<u32>(v2 + 252));
    t->at<u32>(180) = 11;
    t->at<u32>(184) = 6;
    t->at<u32>(188) = 14;
    v8 = name2id("P_DXJR00");
    t->at<u32>(164) = P(alloc_chr_info(v8));
    v9 = name2id("P_DXJL00");
    t->at<u32>(168) = P(alloc_chr_info(v9));
    v10 = name2id("P_DXJC00");
    t->at<u32>(172) = P(alloc_chr_info(v10));
    mem<u16>(t->at<u32>(164) + 8) = 0;
    mem<u16>(t->at<u32>(164) + 12) = 0;
    mem<u16>(t->at<u32>(164) + 14) = 1;
    set_chr_anim(P(t->at<u32>(164)));
    mem<u16>(t->at<u32>(168) + 8) = 0;
    mem<u16>(t->at<u32>(168) + 12) = 0;
    mem<u16>(t->at<u32>(168) + 14) = 1;
    set_chr_anim(P(t->at<u32>(168)));
    mem<u16>(t->at<u32>(172) + 8) = 0;
    mem<u16>(t->at<u32>(172) + 12) = 0;
    mem<u16>(t->at<u32>(172) + 14) = 1;
    set_chr_anim(P(t->at<u32>(172)));
    t->at<u32>(176) = 1;
    v11 = P((char*)&G<u8>(0x80563588));
    for ( i = 0; i < 6; ++i )
    {
      make_efc(174, P(v11), P(&t->at<u8>(176)), 0, P(t), 0.0f, 0.0f, 0.0f, 1.0f);
      v11 += 48;
    }
    v13 = 6;
    v14 = P((char*)&G<u8>(0x805636A8));
    do
    {
      make_efc(173, P(v14), P(&t->at<u8>(176)), 0, P(t), 0.0f, 0.0f, 0.0f, 1.0f);
      ++v13;
      v14 += 48;
    }
    while ( v13 < 8 );
    mem<u16>(v2 + 42840) = 94;
    mem<u16>(v2 + 42842) = 53;
    mem<u16>(v2 + 42844) = 54;
    mem<u16>(v2 + 42850) = 49;
    mem<u16>(v2 + 42852) = 49;
    mem<u32>(v2 + 42888) = 0;
    return;
  }
  else
  {
    v4 = name2id("b_p00");
    mem<u32>(v2 + 252) = P(alloc_chr_info(v4));
    mem<u32>(v2 + 42648) = P(mem<u32>(v2 + 252));
    mem<u16>(v2 + 42840) = P(mem<u32>((u32)((gc<u8>(0x80345508))) + 4 * (11 * mem<u32>(v2 + 508) + 2)));
    mem<u16>(v2 + 42842) = P(mem<u16>(v2 + 512));
    mem<u16>(v2 + 42844) = P(mem<u16>(v2 + 514));
    mem<u16>(v2 + 42848) = 162;
    mem<u16>(v2 + 42850) = 50;
    mem<u16>(v2 + 42852) = 50;
    mem<u32>(v2 + 42888) = 0;
    return;
  }
}

// 8013D3B0 sub_8013D3B0
s32 sub_8013D3B0(u32* a1) {
    s32 v1 = 0;
    s32 v2 = 0;
    u32* result = nullptr;
    u32* v4 = nullptr;
    u32* v5 = nullptr;
    u32* v6 = nullptr;

  v1 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(a1 + (35));
  v2 = mem<u32>(v1 + 584);
  if ( v2 == 1 )
  {
    result = P(mem<u32>(v1 + 252));
    mem<u32>(result + (1)) = 0;
    mem<u32>(result) = 0;
  }
  else
  {
    if ( v2 )
    {
      v4 = P(mem<u32>(v1 + 252));
      mem<u32>(v4 + (1)) = 0;
      mem<u32>(v4) = 0;
      mem<u32>(a1 + (44)) = 2;
      v5 = P((u32*)mem<u32>(a1 + (41)));
      mem<u32>(v5 + (1)) = 0;
      mem<u32>(v5) = 0;
      v6 = P((u32*)mem<u32>(a1 + (42)));
      mem<u32>(v6 + (1)) = 0;
      mem<u32>(v6) = 0;
      result = P((u32*)mem<u32>(a1 + (43)));
    }
    else
    {
      result = P(mem<u32>(v1 + 252));
    }
    mem<u32>(result + (1)) = 0;
    mem<u32>(result) = 0;
  }
  return P(result);
}

// 8013D450 pl00_task_init__FP7task_st
void pl00_task_init(task_st* t) {
    s32 v2 = 0;
    s16 pl_fwmt__FP11BTL_FIGHTER = 0;
    u64 v4 = 0;

  v2 = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(140);
  pl00_chr_alloc(P(t));
  pl_fwmt__FP11BTL_FIGHTER = b_get_pl_fwmt(P((u8*)v2));
  mem<u16>(v2 + 234) = P(pl_fwmt__FP11BTL_FIGHTER);
  mem<u16>(v2 + 232) = P(pl_fwmt__FP11BTL_FIGHTER);
  mem<u16>(mem<u32>(v2 + 252) + 8) = P(mem<u16>(v2 + 232));
  mem<u16>(mem<u32>(v2 + 252) + 12) = 0;
  mem<u16>(mem<u32>(v2 + 252) + 14) = 1;
  set_chr_anim(P(mem<u32>(v2 + 252)));
  t->at<u16>(158) = P(mem<u32>((u32)((gc<u8>(0x80345508))) + 4 * (11 * mem<u32>(G<s32>(0x805ABDF8) + 43896 * t->at<u32>(140) + 508) + 1)));
  v4 = name2id(P(mem<u32>(gc<u8>(0x80354A70) + 4 * (3 * t->at<s16>(158)))));
  t->at<u32>(152) = P(alloc_chr_info(v4));
  t->at<u16>(156) = 0;
  t->at<u16>(160) = 30;
  mem<u16>(t->at<u32>(152) + 8) = P(t->at<u16>(156));
  mem<u16>(t->at<u32>(152) + 12) = 0;
  mem<u16>(t->at<u32>(152) + 14) = 1;
  set_chr_anim(P(t->at<u32>(152)));
  mem<u32>(v2 + 52) = 1;
  b_make_task(p00_disp_task, P(t), 0x24270200u);
  mem<u16>(v2 + 42784) = 0;
  mem<u16>(v2 + 6) = 0;
  mem<u32>(t) = reinterpret_cast<u32>(&player_task);
  return;
}

// 8013D5A0 pl01_absolute__FP7task_st
void pl01_absolute(task_st* t) {
    s32 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    f32* v6 = nullptr;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;

  v2 = t->at<u32>(140);
  result = G<s32>(0x805ABDF8);
  v4 = G<s32>(0x805ABDF8) + 43896 * v2;
  if ( !mem<u16>(v4 + 238) )
    do_chr_anim(P(mem<u32>(v4 + 252)));
  v5 = (s8)t->at<u8>(24);
  if ( v5 == 3 )
  {
    ++t->at<u32>(132);
    while ( 1 )
    {
      result = b_seq(P(&t->at<u8>(40)), P(t), P(t->at<u32>(140)));
      if ( !result )
        break;
      if ( mem<u16>(result + 2) == 49 )
      {
        --mem<u32>(G<s32>(0x805ABDF8) + 1921636);
        ++t->at<u8>(24);
      }
    }
  }
  else if ( v5 >= 3 )
  {
    if ( v5 == 5 )
    {
      v10 = 0;
      v11 = 0;
      while ( v10 < mem<u32>(G<s32>(0x805ABDF8) + 614720) )
      {
        v12 = mem<u32>(G<s32>(0x805ABDF8) + v11 + 614724);
        if ( v12 >= 3 && b_get_judgment_cnt2(v12) )
          mem<u32>(G<s32>(0x805ABDF8) + 1921708) = 1;
        v11 += 4;
        ++v10;
      }
      v13 = 0;
      v14 = 0;
      while ( v13 < mem<u32>(G<s32>(0x805ABDF8) + 614720) )
      {
        v15 = mem<u32>(G<s32>(0x805ABDF8) + v14 + 614724);
        if ( v15 >= 3 )
        {
          if ( mem<u32>(G<s32>(0x805ABDF8) + 1921708) )
          {
            if ( !b_get_judgment_cnt2(v15) )
            {
              v16 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(G<s32>(0x805ABDF8) + v14 + 614724);
              if ( !mem<u32>(v16 + 336) && mem<u16>(v16 + 6) != 2 )
              {
                mem<u16>(v16 + 6) = 2;
                mem<u16>(v16 + 238) |= 0x40u;
              }
            }
          }
        }
        v14 += 4;
        ++v13;
      }
      ++t->at<u32>(132);
      while ( 1 )
      {
        result = b_seq(P(&t->at<u8>(40)), P(t), P(t->at<u32>(140)));
        if ( !result )
          break;
        if ( mem<u16>(result + 2) == 49 )
          t->at<u8>(24) = 2;
      }
    }
  }
  else if ( v5 == 1 )
  {
    ++t->at<u32>(132);
    while ( 1 )
    {
      result = b_seq(P(&t->at<u8>(40)), P(t), P(t->at<u32>(140)));
      if ( !result )
        break;
      if ( mem<u16>(result + 2) == 49 )
        ++t->at<u8>(24);
    }
  }
  else if ( v5 >= 1 )
  {
    v7 = mem<s16>(v4 + 42904);
    if ( v7 >= mem<s16>(v4 + 42906) )
    {
      if ( mem<u16>(v4 + 232) )
      {
        mem<u16>(v4 + 232) = 0;
        mem<u16>(mem<u32>(v4 + 252) + 8) = P(mem<u16>(v4 + 232));
        mem<u16>(mem<u32>(v4 + 252) + 12) = -11;
        mem<u16>(mem<u32>(v4 + 252) + 14) = 1;
        return set_chr_anim(P(mem<u32>(v4 + 252)));
      }
    }
    else
    {
      mem<u16>(v4 + 42904) = P(v7 + 1);
      result = v4 + 0x10000 + 4 * v7;
      v8 = mem<u32>(result - 22628);
      if ( v8 == 1024 )
      {
        b_seq_init(P(&t->at<u8>(40)), P((gc<u8>(0x8032D714))), P(t->at<u32>(148)));
        b_add_judgment_list( P(t->at<u32>(140)), P(mem<u32>(v4 + 144)), mem<s16>(v4 + 42842), 1, P((u8*)(G<s32>(0x805ABDF8) + 1940976)), 100);
        --t->at<u8>(24);
      }
      else if ( v8 >= 1024 )
      {
        if ( v8 == 2048 )
        {
          b_seq_init(P(&t->at<u8>(40)), P((gc<u8>(0x8032D774))), P(t->at<u32>(148)));
          b_add_judgment_list( P(t->at<u32>(140)), P(mem<u32>(v4 + 144)), mem<s16>(v4 + 42844), 2, P((u8*)(G<s32>(0x805ABDF8) + 1940976)), 100);
          --t->at<u8>(24);
        }
      }
      else if ( v8 == 512 )
      {
        b_seq_init(P(&t->at<u8>(40)), P((gc<u8>(0x8032D6A4))), P(t->at<u32>(148)));
        ++t->at<u8>(24);
      }
      else if ( v8 == 256 )
      {
        mem<u32>(G<s32>(0x805ABDF8) + 616944) = 0;
        mem<u32>(G<s32>(0x805ABDF8) + 616948) = 95;
        mem<u32>(G<s32>(0x805ABDF8) + 616952) = P(mem<s16>(v4 + 12));
        b_seq_init(P(&t->at<u8>(40)), P((gc<u8>(0x8032D5C4))), P(t->at<u32>(148)));
        mem<s16>(gc<u8>(0x8033714C) + 2 * (54 * mem<s16>(v4 + 42840))) = P(mem<u16>((u32)((gc<u8>(0x80337100))) + 2 * (54 * mem<s16>(v4 + 42840) + 40)));
        b_add_judgment_list( P(t->at<u32>(140)), P(mem<u32>(v4 + 144)), mem<s16>(v4 + 42840), 0, P(&t->at<u8>(40)), 100);
        v9 = 54 * mem<s16>(v4 + 42840);
        result = mem<s16>((char*)(gc<u8>(0x80337100)) + v9 * 2 + 78);
        mem<s16>(gc<u8>(0x8033714C) + 2 * (v9)) = P(result);
        t->at<u8>(24) = 5;
      }
    }
  }
  else if ( v5 >= 0 )
  {
    v6 = P((f32*)(G<s32>(0x805ABDF8) + 43896 * mem<u32>(v4 + 144)));
    mem<f32>(v4 + 132) = mem<f32>(v6 + (18)) + (f32)(mem<f32>(v6 + (51)) + mem<f32>(v4 + 204));
    mem<f32>(v4 + 136) = mem<f32>(v4 + 76);
    mem<f32>(v4 + 140) = mem<f32>(v6 + (20));
    b_seq_init(P(&t->at<u8>(40)), P((gc<u8>(0x8032D624))), P(t->at<u32>(148)));
    ++t->at<u8>(24);
  }
  return;
}

// 8013DA84 b_pl09_final_strike__FP11B_PL01_WORKP11BTL_FIGHTERP7task_st
s32 b_pl09_final_strike(u8* a1, u8* a2, task_st* t) {
    alignas(8) u8 frame_[64] = {};  // original stack layout
    Vec (&v16)[2] = *reinterpret_cast<Vec (*)[2]>(frame_ + 8);
    u8* v4 = nullptr;
    s16 v7 = 0;
    f32* v8 = nullptr;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    s32 v13 = 0;

  v4 = P(a1);
  switch ( *a1 )
  {
    case 0u:
      ++*a1;
      goto LABEL_3;
    case 1u:
LABEL_3:
      mem<u32>(a2 + 144) = P(mem<u32>(G<s32>(0x805ABDF8) + 1937832));
      if ( mem<u32>(G<s32>(0x805ABDF8) + 1937828) )
      {
        a1 = P((u8*)g_pad[0].held);
        if ( (g_pad[0].trig & 0x100) != 0 )
        {
          v7 = mem<u16>(a2 + 42892);
          v8 = P((f32*)(G<s32>(0x805ABDF8) + 43896 * mem<u32>(a2 + 144)));
          v9 = (f32)(1.3f * (f32)(mem<f32>(a2 + 204) + mem<f32>(v8 + (51))));
          v10 = get_cos(v7);
          v16[0].y = 0.0f;
          v16[0].x = (f32)v9 * (f32)v10;
          v11 = get_sin(v7);
          v16[0].z = (f32)v9 * (f32)v11;
          PSVECNormalize(P(v16), P(v16));
          PSVECScale(P(v16), P(v16), v9);
          v12 = 0.0f;
          mem<f32>(a2 + 132) = mem<f32>(v8 + (18)) + v16[0].x;
          mem<f32>(a2 + 136) = v12;
          mem<f32>(a2 + 140) = mem<f32>(v8 + (20)) + v16[0].z;
          mem<f32>(a2 + 42600) = mem<f32>(v8 + (15)) + mem<f32>(v8 + (21));
          mem<f32>(a2 + 42604) = mem<f32>(v8 + (16)) + mem<f32>(v8 + (22));
          mem<f32>(a2 + 42608) = mem<f32>(v8 + (17)) + mem<f32>(v8 + (23));
          b_seq_init(P(v4 + 16), P((gc<u8>(0x8032D7D4))), at<u32>(v4, 124));
          a1 = P((u8*)*v4);
          *v4 = (u8)a1 + 1;
        }
      }
      else
      {
        if ( mem<s16>(a2 + 232) != b_get_pl_fwmt(P(a2)) )
        {
          mem<u16>(a2 + 232) = P(b_get_pl_fwmt(P(a2)));
          mem<u16>(mem<u32>(a2 + 252) + 8) = P(mem<u16>(a2 + 232));
          mem<u16>(mem<u32>(a2 + 252) + 12) = -11;
          mem<u16>(mem<u32>(a2 + 252) + 14) = 1;
          set_chr_anim(P(mem<u32>(a2 + 252)));
        }
        a1 = P((u8*)0x80120000u);
        mem<u16>(a2 + 6) = 0;
        mem<u32>(t) = reinterpret_cast<u32>(&player_task);
      }
      goto LABEL_45;
    case 2u:
      ++mem<u32>(a1 + 108);
      break;
    case 3u:
      if ( !mem<u16>(a1 + 154) && (g_pad[0].trig & 0x100) != 0 )
        mem<u16>(a1 + 154) = 1;
      if ( mem<u32>(a2 + 144) != mem<u32>(G<s32>(0x805ABDF8) + 1937832) || !mem<u32>(G<s32>(0x805ABDF8) + 1937828) )
        mem<u16>(a1 + 154) = 0;
      ++mem<u32>(a1 + 108);
      while ( 1 )
      {
        a1 = P((u8*)b_seq(P(v4 + 16), P(t), at<u32>(v4, 116)));
        if ( !a1 )
          break;
        v13 = mem<s16>(a1 + 2);
        if ( v13 == 49 )
        {
          if ( mem<u32>(a2 + 144) == mem<u32>(G<s32>(0x805ABDF8) + 1937832) && mem<u32>(G<s32>(0x805ABDF8) + 1937828) )
          {
            ++*v4;
          }
          else
          {
            b_seq_init(P(v4 + 16), P((gc<u8>(0x8032D864))), at<u32>(v4, 124));
            *v4 = 10;
          }
        }
        else if ( v13 == 71 )
        {
          if ( mem<u16>(a1 + 4) == 1 )
          {
            if ( at<u16>(v4, 154) )
            {
              b_seq_init(P(v4 + 16), P((gc<u8>(0x8032D934))), at<u32>(v4, 124));
              b_add_judgment_list2(at<u32>(v4, 116), P(mem<u32>(a2 + 144)), 107, 0, P(v4 + 16), 100);
            }
          }
          else if ( !mem<u16>(a1 + 4) )
          {
            at<u16>(v4, 154) = 0;
          }
        }
      }
      goto LABEL_45;
    case 4u:
      if ( mem<u32>(a2 + 144) == mem<u32>(G<s32>(0x805ABDF8) + 1937832) && mem<u32>(G<s32>(0x805ABDF8) + 1937828) )
      {
        a1 = P((u8*)g_pad[0].held);
        if ( (g_pad[0].trig & 0x100) != 0 )
        {
          b_seq_init(P(v4 + 16), P((gc<u8>(0x8032D8D4))), at<u32>(v4, 124));
          b_add_judgment_list2(at<u32>(v4, 116), P(mem<u32>(a2 + 144)), 107, 0, P(v4 + 16), 100);
          a1 = P((u8*)*v4);
          *v4 = (u8)a1 - 1;
        }
      }
      else
      {
        a1 = P((u8*)b_seq_init(P(a1 + 16), P((gc<u8>(0x8032D864))), P(mem<u32>(a1 + 124))));
        *v4 = 10;
      }
      goto LABEL_45;
    case 0xAu:
      ++mem<u32>(a1 + 108);
      while ( 1 )
      {
        a1 = P((u8*)b_seq(P(v4 + 16), P(t), at<u32>(v4, 116)));
        if ( !a1 )
          break;
        if ( mem<u16>(a1 + 2) == 49 )
          *v4 = 1;
      }
      goto LABEL_45;
    default:
      goto LABEL_45;
  }
  while ( 1 )
  {
    a1 = P((u8*)b_seq(P(v4 + 16), P(t), at<u32>(v4, 116)));
    if ( !a1 )
      break;
    if ( mem<u16>(a1 + 2) == 49 )
    {
      if ( mem<u32>(G<s32>(0x805ABDF8) + 1937828) )
      {
        b_seq_init(P(v4 + 16), P((gc<u8>(0x8032D8D4))), at<u32>(v4, 124));
        b_add_judgment_list2(at<u32>(v4, 116), P(mem<u32>(a2 + 144)), 107, 0, P(v4 + 16), 100);
        a1 = P((u8*)*v4);
        *v4 = (u8)a1 + 1;
      }
      else
      {
        a1 = P((u8*)b_seq_init(P(v4 + 16), P((gc<u8>(0x8032D864))), at<u32>(v4, 124)));
        *v4 = 10;
      }
      break;
    }
  }
LABEL_45:
  return (s32)a1;
}

// 8013DF68 b_pl01_final_strike__FP11B_PL01_WORKP11BTL_FIGHTERP7task_st
s32 b_pl01_final_strike(u8* a1, u8* a2, task_st* t) {
    alignas(8) u8 frame_[64] = {};  // original stack layout
    Vec (&v15)[2] = *reinterpret_cast<Vec (*)[2]>(frame_ + 8);
    u8* v4 = nullptr;
    s16 v7 = 0;
    f32* v8 = nullptr;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;

  v4 = P(a1);
  switch ( *a1 )
  {
    case 0u:
      ++*a1;
      goto LABEL_3;
    case 1u:
LABEL_3:
      mem<u32>(a2 + 144) = P(mem<u32>(G<s32>(0x805ABDF8) + 1937832));
      if ( mem<u32>(G<s32>(0x805ABDF8) + 1937828) )
      {
        a1 = P((u8*)g_pad[0].held);
        if ( (g_pad[0].trig & 0x100) != 0 )
        {
          v7 = mem<u16>(a2 + 42892);
          v8 = P((f32*)(G<s32>(0x805ABDF8) + 43896 * mem<u32>(a2 + 144)));
          v9 = (f32)(1.3f * (f32)(mem<f32>(a2 + 204) + mem<f32>(v8 + (51))));
          v10 = get_cos(v7);
          v15[0].y = 0.0f;
          v15[0].x = (f32)v9 * (f32)v10;
          v11 = get_sin(v7);
          v15[0].z = (f32)v9 * (f32)v11;
          PSVECNormalize(P(v15), P(v15));
          PSVECScale(P(v15), P(v15), v9);
          v12 = 0.0f;
          mem<f32>(a2 + 132) = mem<f32>(v8 + (18)) + v15[0].x;
          mem<f32>(a2 + 136) = v12;
          mem<f32>(a2 + 140) = mem<f32>(v8 + (20)) + v15[0].z;
          mem<f32>(a2 + 42600) = mem<f32>(v8 + (15)) + mem<f32>(v8 + (21));
          mem<f32>(a2 + 42604) = mem<f32>(v8 + (16)) + mem<f32>(v8 + (22));
          mem<f32>(a2 + 42608) = mem<f32>(v8 + (17)) + mem<f32>(v8 + (23));
          b_seq_init(P(v4 + 16), P((gc<u8>(0x8032E1A4))), at<u32>(v4, 124));
          a1 = P((u8*)*v4);
          *v4 = (u8)a1 + 1;
        }
      }
      else
      {
        if ( mem<s16>(a2 + 232) != b_get_pl_fwmt(P(a2)) )
        {
          mem<u16>(a2 + 232) = P(b_get_pl_fwmt(P(a2)));
          mem<u16>(mem<u32>(a2 + 252) + 8) = P(mem<u16>(a2 + 232));
          mem<u16>(mem<u32>(a2 + 252) + 12) = -11;
          mem<u16>(mem<u32>(a2 + 252) + 14) = 1;
          set_chr_anim(P(mem<u32>(a2 + 252)));
        }
        a1 = P((u8*)0x80120000u);
        mem<u16>(a2 + 6) = 0;
        mem<u32>(t) = reinterpret_cast<u32>(&player_task);
      }
      goto LABEL_35;
    case 2u:
      ++mem<u32>(a1 + 108);
      break;
    case 3u:
      ++mem<u32>(a1 + 108);
      while ( 1 )
      {
        a1 = P((u8*)b_seq(P(v4 + 16), P(t), at<u32>(v4, 116)));
        if ( !a1 )
          break;
        if ( mem<u16>(a1 + 2) == 49 )
        {
          if ( mem<u32>(a2 + 144) == mem<u32>(G<s32>(0x805ABDF8) + 1937832) && mem<u32>(G<s32>(0x805ABDF8) + 1937828) )
          {
            ++*v4;
          }
          else
          {
            b_seq_init(P(v4 + 16), P((gc<u8>(0x8032E2A4))), at<u32>(v4, 124));
            *v4 = 10;
          }
        }
      }
      goto LABEL_35;
    case 4u:
      if ( mem<u32>(a2 + 144) == mem<u32>(G<s32>(0x805ABDF8) + 1937832) && mem<u32>(G<s32>(0x805ABDF8) + 1937828) )
      {
        a1 = P((u8*)g_pad[0].held);
        if ( (g_pad[0].trig & 0x100) != 0 )
        {
          b_seq_init(P(v4 + 16), P((gc<u8>(0x8032E224))), at<u32>(v4, 124));
          b_add_judgment_list2(at<u32>(v4, 116), P(mem<u32>(a2 + 144)), 98, 0, P(v4 + 16), 100);
          a1 = P((u8*)*v4);
          *v4 = (u8)a1 - 1;
        }
      }
      else
      {
        a1 = P((u8*)b_seq_init(P(a1 + 16), P((gc<u8>(0x8032E2A4))), P(mem<u32>(a1 + 124))));
        *v4 = 10;
      }
      goto LABEL_35;
    case 0xAu:
      ++mem<u32>(a1 + 108);
      while ( 1 )
      {
        a1 = P((u8*)b_seq(P(v4 + 16), P(t), at<u32>(v4, 116)));
        if ( !a1 )
          break;
        if ( mem<u16>(a1 + 2) == 49 )
          *v4 = 1;
      }
      goto LABEL_35;
    default:
      goto LABEL_35;
  }
  while ( 1 )
  {
    a1 = P((u8*)b_seq(P(v4 + 16), P(t), at<u32>(v4, 116)));
    if ( !a1 )
      break;
    if ( mem<u16>(a1 + 2) == 49 )
    {
      if ( mem<u32>(G<s32>(0x805ABDF8) + 1937828) )
      {
        b_seq_init(P(v4 + 16), P((gc<u8>(0x8032E224))), at<u32>(v4, 124));
        if ( mem<s32>(G<s32>(0x805ABDF8) + 1937828) > 0 )
          b_add_judgment_list2(at<u32>(v4, 116), P(mem<u32>(a2 + 144)), 98, 0, P(v4 + 16), 100);
        a1 = P((u8*)*v4);
        *v4 = (u8)a1 + 1;
      }
      else
      {
        a1 = P((u8*)b_seq_init(P(v4 + 16), P((gc<u8>(0x8032E2A4))), at<u32>(v4, 124)));
        *v4 = 10;
      }
      break;
    }
  }
LABEL_35:
  return (s32)a1;
}

// 8013E39C pl01_final_strike__FP7task_st
void pl01_final_strike(task_st* t) {
    u8* v2 = nullptr;
    s32 v3 = 0;
    u32 v4 = 0;

  v2 = P(&t->at<u8>(24));
  v3 = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(140);
  b_sub_weapon_motion_check(P((u8*)v3));
  if ( !mem<u16>(v3 + 238) )
    do_chr_anim(P(mem<u32>(v3 + 252)));
  v4 = mem<u32>(v3 + 584);
  if ( v4 == 2 )
  {
    b_pl09_final_strike(P(v2), P((u8*)v3), P(t));
  }
  else if ( v4 <= 1 )
  {
    b_pl01_final_strike(P(v2), P((u8*)v3), P(t));
  }
  { b_pl_fs_sub_weapon(P((u8*)v3), P(t)); return; }
}

// 8013E458 b_get_atk_pos__FP8VECTOR3DP8VECTOR3Dfs
f32 b_get_atk_pos(u8* a1, u8* a2, f64 a3, s16 a4) {
    alignas(8) u8 frame_[64] = {};  // original stack layout
    Vec (&v15)[2] = *reinterpret_cast<Vec (*)[2]>(frame_ + 8);
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;

  v8 = (f32)(1.3f * (f32)a3);
  v9 = get_cos(a4);
  v15[0].y = 0.0f;
  v15[0].x = (f32)v8 * (f32)v9;
  v10 = get_sin(a4);
  v15[0].z = (f32)v8 * (f32)v10;
  PSVECNormalize(P(v15), P(v15));
  PSVECScale(P(v15), P(v15), v8);
  v11 = 0.0f;
  mem<f32>(a1) = mem<f32>(a2) + v15[0].x;
  mem<f32>(a1 + 4) = v11;
  v12 = mem<f32>(a2 + 8);
  mem<f32>(a1 + 8) = mem<f32>(a2 + 8) + v15[0].z;
  return reinterpret_cast<f32*>(&v12)[1];
}

// 8013E51C b_pl01_act_trg_lv_check__Fi
s32 b_pl01_act_trg_lv_check(s32 a1) {
    s32 result = 0;

  G<s32>(0x804A3290) += a1;
  if ( G<s32>(0x804A3290) > 0xFFFF )
    G<s32>(0x804A3290) = 0xFFFF;
  result = (s32)&g_frameCount;
  if ( (G<s16>(0x804A3276) & 8) == 0 && G<s32>(0x804A3290) >= 300 )
    G<s16>(0x804A3284) |= 8u;
  if ( (G<s16>(0x804A3276) & 0x10) == 0 && G<s32>(0x804A3290) >= 999 )
  {
    G<s16>(0x804A3284) |= 0x10u;
    return (s32)&g_frameCount;
  }
  return result;
}

// 8013E5A0 b_pl01_act_trg_lv_init__Fv
s32 b_pl01_act_trg_lv_init() {
  G<s16>(0x804A3276) = 7;
  return (s32)&g_frameCount;
}

// 8013E5B4 pl01_hyper_mode_status_set__FP11BTL_FIGHTER
s32 pl01_hyper_mode_status_set(u8* a1) {
    s32 v2 = 0;
    s32 result = 0;

  if ( mem<u16>(a1 + 6) != 13 )
    b_speed_reel_cheange_req();
  v2 = mem<u32>(a1 + 584);
  if ( v2 == 1 )
  {
    mem<u32>(a1 + 356) = P(200 * mem<u32>(a1 + 356) / 100);
    mem<u32>(a1 + 368) = P(150 * mem<u32>(a1 + 368) / 100);
    mem<u32>(a1 + 42828) = P(125 * mem<u32>(a1 + 42828) / 100);
    mem<u32>(a1 + 372) = 0;
    mem<u32>(a1 + 376) = 100;
    mem<u32>(a1 + 380) = 25;
    mem<u32>(a1 + 384) = 25;
    mem<u32>(a1 + 388) = 3;
    mem<u32>(a1 + 492) = 5;
    mem<u32>(a1 + 496) = 0;
    mem<u32>(a1 + 396) = 0;
    mem<u32>(a1 + 400) = 0;
    mem<u32>(a1 + 404) = 0;
    mem<u32>(a1 + 408) = 0;
    mem<u32>(a1 + 416) = 2;
    mem<u32>(a1 + 420) = 2;
    mem<u32>(a1 + 424) = 2;
    mem<u32>(a1 + 428) = 2;
    mem<u32>(a1 + 432) = 3;
    mem<u32>(a1 + 436) = 2;
    mem<u32>(a1 + 440) = 2;
    mem<u32>(a1 + 444) = 10;
    mem<u32>(a1 + 448) = 10;
    mem<u32>(a1 + 452) = 10;
    mem<u32>(a1 + 456) = 10;
    mem<u32>(a1 + 460) = 10;
    mem<u32>(a1 + 464) = 10;
    mem<u32>(a1 + 468) = 10;
    mem<u32>(a1 + 472) = 10;
    mem<u32>(a1 + 476) = 10;
    mem<u32>(a1 + 480) = 10;
    mem<u32>(a1 + 484) = 10;
    mem<u32>(a1 + 488) = 10;
    mem<u16>(a1 + 42784) = 1;
    mem<f32>(a1 + 42856) = mem<f32>(gc<u8>(0x8032B990));
    mem<f32>(a1 + 42860) = mem<f32>(gc<u8>(0x8032B994));
    mem<f32>(a1 + 42864) = mem<f32>(gc<u8>(0x8032B998));
    mem<f32>(a1 + 84) = mem<f32>(gc<u8>(0x8032B96C));
    mem<f32>(a1 + 88) = mem<f32>(gc<u8>(0x8032B970));
    mem<f32>(a1 + 92) = mem<f32>(gc<u8>(0x8032B974));
    mem<f32>(a1 + 96) = mem<f32>(gc<u8>(0x8032B978));
    mem<f32>(a1 + 100) = mem<f32>(gc<u8>(0x8032B97C));
    mem<f32>(a1 + 104) = mem<f32>(gc<u8>(0x8032B980));
    mem<f32>(a1 + 108) = mem<f32>(gc<u8>(0x8032B984));
    mem<f32>(a1 + 112) = mem<f32>(gc<u8>(0x8032B988));
    mem<f32>(a1 + 116) = mem<f32>(gc<u8>(0x8032B98C));
  }
  else if ( v2 )
  {
    mem<u32>(a1 + 336) = P(150 * mem<u32>(a1 + 336) / 100);
    mem<u32>(a1 + 344) = P(150 * mem<u32>(a1 + 344) / 100);
    mem<u32>(a1 + 356) = P(200 * mem<u32>(a1 + 356) / 100);
    mem<u32>(a1 + 368) = P(150 * mem<u32>(a1 + 368) / 100);
    mem<u32>(a1 + 42828) = P(150 * mem<u32>(a1 + 42828) / 100);
    mem<u32>(a1 + 372) = 100;
    mem<u32>(a1 + 376) = 100;
    mem<u32>(a1 + 380) = 50;
    mem<u32>(a1 + 384) = 50;
    mem<u32>(a1 + 388) = 0;
    mem<u32>(a1 + 492) = 0;
    mem<u32>(a1 + 496) = 0;
    mem<u32>(a1 + 396) = 0;
    mem<u32>(a1 + 400) = 0;
    mem<u32>(a1 + 404) = 0;
    mem<u32>(a1 + 408) = 0;
    mem<u32>(a1 + 416) = 2;
    mem<u32>(a1 + 420) = 2;
    mem<u32>(a1 + 424) = 2;
    mem<u32>(a1 + 428) = 2;
    mem<u32>(a1 + 432) = 2;
    mem<u32>(a1 + 436) = 4;
    mem<u32>(a1 + 440) = 2;
    mem<u32>(a1 + 444) = 10;
    mem<u32>(a1 + 448) = 10;
    mem<u32>(a1 + 452) = 10;
    mem<u32>(a1 + 456) = 10;
    mem<u32>(a1 + 460) = 10;
    mem<u32>(a1 + 464) = 10;
    mem<u32>(a1 + 468) = 10;
    mem<u32>(a1 + 472) = 10;
    mem<u32>(a1 + 476) = 10;
    mem<u32>(a1 + 480) = 10;
    mem<u32>(a1 + 484) = 10;
    mem<u32>(a1 + 488) = 10;
    mem<u16>(a1 + 42784) = 9;
    mem<f32>(a1 + 42856) = mem<f32>(gc<u8>(0x8032BCF0));
    mem<f32>(a1 + 42860) = mem<f32>(gc<u8>(0x8032BCF4));
    mem<f32>(a1 + 42864) = mem<f32>(gc<u8>(0x8032BCF8));
    mem<f32>(a1 + 84) = mem<f32>(gc<u8>(0x8032BCCC));
    mem<f32>(a1 + 88) = mem<f32>(gc<u8>(0x8032BCD0));
    mem<f32>(a1 + 92) = mem<f32>(gc<u8>(0x8032BCD4));
    mem<f32>(a1 + 96) = mem<f32>(gc<u8>(0x8032BCD8));
    mem<f32>(a1 + 100) = mem<f32>(gc<u8>(0x8032BCDC));
    mem<f32>(a1 + 104) = mem<f32>(gc<u8>(0x8032BCE0));
    mem<f32>(a1 + 108) = mem<f32>(gc<u8>(0x8032BCE4));
    mem<f32>(a1 + 112) = mem<f32>(gc<u8>(0x8032BCE8));
    mem<f32>(a1 + 116) = mem<f32>(gc<u8>(0x8032BCEC));
  }
  else
  {
    btl_pl_le_reset(P(a1));
    mem<u32>(a1 + 42828) = P(mem<u32>(a1 + 42832));
    mem<u16>(a1 + 42784) = 1;
    mem<f32>(a1 + 42856) = mem<f32>(gc<u8>(0x8032B990));
    mem<f32>(a1 + 42860) = mem<f32>(gc<u8>(0x8032B994));
    mem<f32>(a1 + 42864) = mem<f32>(gc<u8>(0x8032B998));
    mem<f32>(a1 + 84) = mem<f32>(gc<u8>(0x8032B96C));
    mem<f32>(a1 + 88) = mem<f32>(gc<u8>(0x8032B970));
    mem<f32>(a1 + 92) = mem<f32>(gc<u8>(0x8032B974));
    mem<f32>(a1 + 96) = mem<f32>(gc<u8>(0x8032B978));
    mem<f32>(a1 + 100) = mem<f32>(gc<u8>(0x8032B97C));
    mem<f32>(a1 + 104) = mem<f32>(gc<u8>(0x8032B980));
    mem<f32>(a1 + 108) = mem<f32>(gc<u8>(0x8032B984));
    mem<f32>(a1 + 112) = mem<f32>(gc<u8>(0x8032B988));
    mem<f32>(a1 + 116) = mem<f32>(gc<u8>(0x8032B98C));
  }
  if ( mem<s32>(a1 + 344) > 9999 )
    mem<u32>(a1 + 344) = 9999;
  result = mem<u32>(a1 + 344);
  if ( mem<u32>(a1 + 336) > result )
    mem<u32>(a1 + 336) = P(result);
  return result;
}

// 8013E9CC p01_disp_task_kage__FP7task_st
void p01_disp_task_kage(task_st* t) {
    s32 v2 = 0;
    u64 v3 = 0;
    u64 v4 = 0;
    u64 v5 = 0;
    u64 v6 = 0;
    u32* v7 = nullptr;
    u32* v8 = nullptr;
    u32* v9 = nullptr;
    u32* v10 = nullptr;
    s32 result = 0;
    u32* v12 = nullptr;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    u64 v19 = 0;
    u64 v20 = 0;
    u64 v21 = 0;

  v2 = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(140);
  if ( t->at<u32>(252) )
  {
    t->at<u32>(252) = 0;
    v3 = name2id("b_p01");
    t->at<u32>(260) = P(alloc_chr_info(v3));
    v4 = name2id("b_ph1");
    t->at<u32>(264) = P(alloc_chr_info(v4));
    t->at<u16>(258) = P(mem<u32>((u32)((gc<u8>(0x80345508))) + 4 * (11 * mem<u32>(v2 + 508) + 1)) - 8);
    v5 = name2id(P(mem<u32>(gc<u8>(0x80354B48) + 4 * (4 * t->at<s16>(258)))));
    t->at<u32>(268) = P(alloc_chr_info(v5));
    v6 = name2id(P(mem<u32>(gc<u8>(0x80354B48) + 4 * (4 * t->at<s16>(258) + 1))));
    t->at<u32>(272) = P(alloc_chr_info(v6));
    mem<u16>(t->at<u32>(268) + 8) = 0;
    mem<u16>(t->at<u32>(268) + 12) = 0;
    mem<u16>(t->at<u32>(268) + 14) = 1;
    set_chr_anim(P(t->at<u32>(268)));
    mem<u16>(t->at<u32>(272) + 8) = 0;
    mem<u16>(t->at<u32>(272) + 12) = 0;
    mem<u16>(t->at<u32>(272) + 14) = 1;
    set_chr_anim(P(t->at<u32>(272)));
  }
  if ( mem<u16>(v2 + 42800) )
  {
    result = b_obj_disp_check(P((u8*)v2));
    if ( result )
    {
      result = v2 + 0x10000;
      if ( mem<u16>(v2 + 42802) )
      {
        v12 = P((u32*)(G<s32>(0x805ABDF8) + 480 * (t->at<s16>(256) + 1) + 1938112));
        v13 = mem<u32>(v12 + (1));
        t->at<u32>(200) = P(mem<u32>(v12));
        t->at<u32>(204) = P(v13);
        v14 = mem<u32>(v12 + (3));
        t->at<u32>(208) = P(mem<u32>(v12 + (2)));
        t->at<u32>(212) = P(v14);
        v15 = mem<u32>(v12 + (5));
        t->at<u32>(216) = P(mem<u32>(v12 + (4)));
        t->at<u32>(220) = P(v15);
        v16 = mem<u32>(v12 + (7));
        t->at<u32>(224) = P(mem<u32>(v12 + (6)));
        t->at<u32>(228) = P(v16);
        v17 = mem<u32>(v12 + (9));
        t->at<u32>(232) = P(mem<u32>(v12 + (8)));
        t->at<u32>(236) = P(v17);
        v18 = mem<u32>(v12 + (11));
        t->at<u32>(240) = P(mem<u32>(v12 + (10)));
        t->at<u32>(244) = P(v18);
        mem<u16>(t->at<u32>(260) + 8) = P(mem<u16>(G<s32>(0x805ABDF8) + 1966080 + 20 * (t->at<s16>(256) + 1) - 28208));
        mem<u16>(t->at<u32>(260) + 12) = P(mem<u16>(G<s32>(0x805ABDF8) + 1966080 + 20 * (t->at<s16>(256) + 1) - 28096));
        mem<u16>(t->at<u32>(260) + 14) = 1;
        set_chr_anim(P(t->at<u32>(260)));
        mem<u16>(t->at<u32>(264) + 8) = P(mem<u16>(G<s32>(0x805ABDF8) + 1966080 + 20 * (t->at<s16>(256) + 1) - 28208));
        mem<u16>(t->at<u32>(264) + 12) = P(mem<u16>(t->at<u32>(260) + 12));
        mem<u16>(t->at<u32>(264) + 14) = P(mem<u16>(t->at<u32>(260) + 14));
        set_chr_anim(P(t->at<u32>(264)));
        v19 = name2id("b_p01s");
        disp_eob_extra( P(&t->at<u8>(200)), P((u8*)(t->at<u32>(260) + 3864)), v19, 0xFF808080, 18, 12, P(&t->at<u8>(248)));
        v20 = name2id("b_ph1s");
        disp_eob_extra( P(&t->at<u8>(200)), P((u8*)(t->at<u32>(264) + 3864)), v20, 0xFF808080, 18, 12, P(&t->at<u8>(248)));
        mul_matrix(P(&t->at<u8>(200)), P((u8*)(t->at<u32>(260) + 1656)), P(&t->at<u8>(152)));
        v21 = name2id(P(mem<u32>(gc<u8>(0x80354B48) + 4 * (4 * t->at<s16>(258) + 1))));
        return disp_eob_extra( P(&t->at<u8>(152)), P((u8*)(t->at<u32>(268) + 3864)), v21, 0xFF808080, 18, 12, P(&t->at<u8>(248)));
      }
    }
  }
  else
  {
    v7 = P(t->at<u32>(260));
    mem<u32>(v7 + (1)) = 0;
    mem<u32>(v7) = 0;
    v8 = P(t->at<u32>(264));
    mem<u32>(v8 + (1)) = 0;
    mem<u32>(v8) = 0;
    v9 = P(t->at<u32>(268));
    mem<u32>(v9 + (1)) = 0;
    mem<u32>(v9) = 0;
    v10 = P(t->at<u32>(272));
    mem<u32>(v10 + (1)) = 0;
    mem<u32>(v10) = 0;
    return kill_task(P(t));
  }
  return;
}

// 8013ED54 make_p01_kagerou__Fii
s32 make_p01_kagerou(s32 a1, s32 a2) {
    s16 v3 = 0;
    s32 result = 0;

  v3 = a1;
  result = b_make_task(p01_disp_task_kage, nullptr, 0x24270202u);
  mem<u32>(result + 252) = 1;
  mem<u16>(result + 256) = P(v3);
  mem<u32>(result + 140) = P(a2);
  mem<u8>(result + 248) = 7;
  mem<u8>(result + 249) = 0;
  mem<u8>(result + 250) = 0;
  mem<u8>(result + 251) = 0;
  return result;
}

// 8013EDCC zero_disp_task__FP7task_st
void zero_disp_task(task_st* t) {
    u8* v1 = nullptr;
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    u32 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    u32* v13 = nullptr;
    u32* v14 = nullptr;
    u32* v15 = nullptr;
    u32* v16 = nullptr;
    s32 v17 = 0;
    u64 v18 = 0;
    u64 v19 = 0;
    u64 v20 = 0;
    u32 a1 = reinterpret_cast<u32>(t);

  v1 = P(a1 + 24);
  v2 = mem<s16>(a1 + 324);
  v3 = G<s32>(0x805ABDF8) + 43896 * mem<s16>(a1 + 326);
  v4 = mem<u32>(v3 + 16);
  v5 = mem<u32>(v3 + 24);
  v6 = mem<u32>(v3 + 32);
  if ( v2 == 3 )
  {
    do_chr_anim(P(mem<u32>(a1 + 308)));
    v12 = at<u32>(v1, 284);
    a1 = P((u32)mem<s16>(v12 + 16));
    if ( mem<s16>(v12 + 12) >= (s32)(a1 - 20) )
    {
      at<u32>(v1, 304) = 247;
      at<u32>(v1, 308) = 3;
      a1 = P((u32)at<s16>(v1, 300));
      at<u16>(v1, 300) = P((u16)a1 + 1);
    }
  }
  else if ( v2 >= 3 )
  {
    if ( v2 == 5 )
    {
      v13 = P(mem<u32>(a1 + 308));
      mem<u32>(v13 + (1)) = 0;
      mem<u32>(v13) = 0;
      v14 = P(mem<u32>(a1 + 316));
      mem<u32>(v14 + (1)) = 0;
      mem<u32>(v14) = 0;
      v15 = P(mem<u32>(a1 + 320));
      mem<u32>(v15 + (1)) = 0;
      mem<u32>(v15) = 0;
      v16 = P(mem<u32>(a1 + 312));
      mem<u32>(v16 + (1)) = 0;
      mem<u32>(v16) = 0;
      return kill_task(P(a1));
    }
    if ( v2 < 5 )
    {
      do_chr_anim(P(mem<u32>(a1 + 308)));
      a1 = P(mem<u32>(reinterpret_cast<u8*>(v1) + 304));
      at<u32>(v1, 304) = P(a1 - 8);
      if ( at<s32>(v1, 304) < 0 )
        at<u32>(v1, 304) = 0;
      if ( !at<u32>(v1, 304) )
      {
        at<u32>(v1, 308) = 2;
        a1 = P((u32)at<s16>(v1, 300));
        at<u16>(v1, 300) = P((u16)a1 + 1);
        return;
      }
    }
  }
  else if ( v2 == 1 )
  {
    do_chr_anim(P(mem<u32>(a1 + 308)));
    a1 = P(mem<u32>(reinterpret_cast<u8*>(v1) + 284));
    if ( mem<u16>(a1 + 18) )
    {
      a1 = P((u32)at<s16>(v1, 300));
      at<u16>(v1, 300) = P((u16)a1 + 1);
    }
  }
  else if ( v2 >= 1 )
  {
    v11 = mem<u32>(a1 + 340);
    if ( v11 == 34 )
    {
      mem<u32>(a1 + 340) = 35;
      mem<u16>(mem<u32>(a1 + 308) + 8) = P(mem<u32>(a1 + 340));
      mem<u16>(mem<u32>(a1 + 308) + 12) = 0;
      mem<u16>(mem<u32>(a1 + 308) + 14) = 0;
      set_chr_anim(P(mem<u32>(a1 + 308)));
      a1 = P((u32)at<s16>(v1, 300));
      at<u16>(v1, 300) = P((u16)a1 - 1);
    }
    else if ( v11 == 35 )
    {
      mem<u32>(a1 + 340) = 36;
      mem<u16>(mem<u32>(a1 + 308) + 8) = P(mem<u32>(a1 + 340));
      mem<u16>(mem<u32>(a1 + 308) + 12) = 0;
      mem<u16>(mem<u32>(a1 + 308) + 14) = 0;
      set_chr_anim(P(mem<u32>(a1 + 308)));
      a1 = P((u32)at<s16>(v1, 300));
      at<u16>(v1, 300) = P((u16)a1 + 1);
    }
  }
  else if ( v2 >= 0 )
  {
    mem<u32>(a1 + 328) = 255;
    v7 = 0.0f;
    if ( mem<u32>(a1 + 340) == 34 )
    {
      mem<u32>(a1 + 336) = 64;
      make_efc(70, P(a1 + 212), P(a1 + 336), P(a1 + 24), P(a1), v7, v7, v7, 1.0f);
      a1 = P((u32)at<s16>(v1, 300));
      at<u16>(v1, 300) = P((u16)a1 + 1);
    }
    else
    {
      v8 = 0.0f;
      v9 = 1.0f;
      v10 = 0.0f;
      mem<u32>(a1 + 336) = P(mem<s16>(mem<u32>(a1 + 308) + 16));
      make_efc(70, P(a1 + 212), P(a1 + 336), P(a1 + 24), P(a1), v7, v8, v10, v9);
      a1 = P((u32)at<s16>(v1, 300));
      at<u16>(v1, 300) = P((u16)a1 + 3);
    }
  }
  v17 = at<u32>(v1, 304);
  if ( v17 != 255 )
  {
    v4 = 19;
    v6 = v17 | v6 & 0xFFFFFF00;
  }
  if ( v4 == 19 )
  {
    if ( b_lod_check(P((u8*)v3)) )
      v18 = name2id("b_p01");
    else
      v18 = name2id("b_p01s");
    disp_eob_extra( P(v1 + 188), P((u8*)(at<u32>(v1, 284) + 3864)), v18, v6, 19, v5, P((u8*)(v3 + 48)));
    mul_matrix( P(v1 + 188), P((u8*)(at<u32>(v1, 284) + 48 * at<s16>(v1, 326) + 792)), P(v1 + 236));
    v19 = name2id(P(mem<u32>(gc<u8>(0x80354B48) + 4 * (4 * at<s16>(v1, 324)))));
    disp_eob_extra( P(v1 + 236), P((u8*)(at<u32>(v1, 292) + 3864)), v19, v6, 19, v5, P((u8*)(v3 + 48)));
    mem<u16>(at<u32>(v1, 288) + 8) = P(at<u32>(v1, 316));
    mem<u16>(at<u32>(v1, 288) + 12) = P(mem<u16>(at<u32>(v1, 284) + 12));
    mem<u16>(at<u32>(v1, 288) + 14) = P(mem<u16>(at<u32>(v1, 284) + 14));
    set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v1) + 288)));
    if ( b_lod_check(P((u8*)v3)) )
      v20 = name2id("b_ph1");
    else
      v20 = name2id("b_ph1s");
    return disp_eob_extra( P(v1 + 188), P((u8*)(at<u32>(v1, 288) + 3864)), v20, v6, 19, v5, P((u8*)(v3 + 48)));
  }
  return;
}

// 8013F210 b_make_zero_disp_task__Fiiii
s32 b_make_zero_disp_task(s32 a1, s32 a2, s32 a3, s32 a4) {
    s16 v4 = 0;
    s16 v7 = 0;
    u32* v8 = nullptr;
    u16* task__FPFP7task_st_vP7task_stUl = nullptr;
    u16* v10 = nullptr;
    u64 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    u64 v18 = 0;
    u64 v19 = 0;
    s32 v20 = 0;
    u64 v21 = 0;

  v4 = a2;
  v7 = a4;
  v8 = P((u32*)(G<s32>(0x805ABDF8) + 43896 * a2));
  task__FPFP7task_st_vP7task_stUl = P((u16*)b_make_task( zero_disp_task, nullptr, 0x24270300u));
  v10 = P(task__FPFP7task_st_vP7task_stUl + 12);
  mem<u16>(task__FPFP7task_st_vP7task_stUl + (162)) = 0;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + (163)) = P(v4);
  mem<u16>(task__FPFP7task_st_vP7task_stUl + (174)) = P(mem<u32>((u32)((gc<u8>(0x8034550C))) + 4 * (11 * mem<u32>(v8 + (127)))) - 8);
  v11 = name2id("b_p01");
  mem<u32>(reinterpret_cast<u8*>(v10) + 284) = P(alloc_chr_info(v11));
  mem<u32>(reinterpret_cast<u8*>(v10) + 48) = P(mem<u32>(reinterpret_cast<u8*>(v10) + 284));
  mem<u32>(reinterpret_cast<u8*>(v10) + 172) = P(G<s32>(0x805ABDF8) + 51200 * a1 + 1323520);
  mem<u32>(reinterpret_cast<u8*>(v10) + 12) = P(v10 + 94);
  mem<u16>(v10 + (92)) = 1;
  mem<u16>(v10 + (93)) = P(mem<u32>((u32)((gc<u8>(0x8034550C))) + 4 * (11 * mem<u32>(v8 + (127)))));
  mem<u32>(reinterpret_cast<u8*>(v10) + 316) = P(a3);
  mem<u16>(mem<u32>(reinterpret_cast<u8*>(v10) + 284) + 8) = P(mem<u32>(reinterpret_cast<u8*>(v10) + 316));
  mem<u16>(mem<u32>(reinterpret_cast<u8*>(v10) + 284) + 12) = P(v7);
  mem<u16>(mem<u32>(reinterpret_cast<u8*>(v10) + 284) + 14) = 0;
  set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v10) + 284)));
  v12 = mem<u32>(v8 + (40));
  mem<u32>(reinterpret_cast<u8*>(v10) + 188) = P(mem<u32>(v8 + (39)));
  mem<u32>(reinterpret_cast<u8*>(v10) + 192) = P(v12);
  v13 = mem<u32>(v8 + (42));
  mem<u32>(reinterpret_cast<u8*>(v10) + 196) = P(mem<u32>(v8 + (41)));
  mem<u32>(reinterpret_cast<u8*>(v10) + 200) = P(v13);
  v14 = mem<u32>(v8 + (44));
  mem<u32>(reinterpret_cast<u8*>(v10) + 204) = P(mem<u32>(v8 + (43)));
  mem<u32>(reinterpret_cast<u8*>(v10) + 208) = P(v14);
  v15 = mem<u32>(v8 + (46));
  mem<u32>(reinterpret_cast<u8*>(v10) + 212) = P(mem<u32>(v8 + (45)));
  mem<u32>(reinterpret_cast<u8*>(v10) + 216) = P(v15);
  v16 = mem<u32>(v8 + (48));
  mem<u32>(reinterpret_cast<u8*>(v10) + 220) = P(mem<u32>(v8 + (47)));
  mem<u32>(reinterpret_cast<u8*>(v10) + 224) = P(v16);
  v17 = mem<u32>(v8 + (50));
  mem<u32>(reinterpret_cast<u8*>(v10) + 228) = P(mem<u32>(v8 + (49)));
  mem<u32>(reinterpret_cast<u8*>(v10) + 232) = P(v17);
  mem<u16>(v10 + (162)) = P(mem<u32>((u32)((gc<u8>(0x8034550C))) + 4 * (11 * mem<u32>(v8 + (127)))) - 8);
  v18 = name2id(P(mem<u32>(gc<u8>(0x80354B48) + 4 * (4 * (s16)mem<u16>(v10 + (162))))));
  mem<u32>(reinterpret_cast<u8*>(v10) + 292) = P(alloc_chr_info(v18));
  mem<u16>(v10 + (163)) = 18;
  mem<u16>(mem<u32>(reinterpret_cast<u8*>(v10) + 292) + 8) = 0;
  mem<u16>(mem<u32>(reinterpret_cast<u8*>(v10) + 292) + 12) = 0;
  mem<u16>(mem<u32>(reinterpret_cast<u8*>(v10) + 292) + 14) = 1;
  set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v10) + 292)));
  v19 = name2id(P(mem<u32>(gc<u8>(0x80354B48) + 4 * (4 * (s16)mem<u16>(v10 + (162)) + 2))));
  mem<u32>(reinterpret_cast<u8*>(v10) + 296) = P(alloc_chr_info(v19));
  mem<u16>(mem<u32>(reinterpret_cast<u8*>(v10) + 296) + 8) = 0;
  mem<u16>(mem<u32>(reinterpret_cast<u8*>(v10) + 296) + 12) = 0;
  mem<u16>(mem<u32>(reinterpret_cast<u8*>(v10) + 296) + 14) = 0;
  set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v10) + 296)));
  mem<u32>(reinterpret_cast<u8*>(v10) + 52) = P(mem<u32>(reinterpret_cast<u8*>(v10) + 292));
  mem<u32>(reinterpret_cast<u8*>(v10) + 56) = P(mem<u32>(reinterpret_cast<u8*>(v10) + 296));
  mem<u32>(reinterpret_cast<u8*>(v10) + 308) = 1;
  v20 = shiword(P(mem<u32>(gc<u8>(0x80354B48) + 4 * (4 * (s16)mem<u16>(v10 + (162)) + 3))));
  if ( (v20 & 0x8000u) == 0 )
    make_efc(v20, P(v10 + 94), P(v10 + 154), P(v10), 0, 0.0f, 0.0f, 0.0f, 1.0f);
  v21 = name2id("b_ph1");
  mem<u32>(reinterpret_cast<u8*>(v10) + 288) = P(alloc_chr_info(v21));
  mem<u16>(mem<u32>(reinterpret_cast<u8*>(v10) + 288) + 8) = P(mem<u32>(reinterpret_cast<u8*>(v10) + 316));
  mem<u16>(mem<u32>(reinterpret_cast<u8*>(v10) + 288) + 12) = P(mem<u16>(mem<u32>(reinterpret_cast<u8*>(v10) + 284) + 12));
  mem<u16>(mem<u32>(reinterpret_cast<u8*>(v10) + 288) + 14) = P(mem<u16>(mem<u32>(reinterpret_cast<u8*>(v10) + 284) + 14));
  { set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v10) + 288))); return 0; }
}

// 8013F4D4 p01_disp_task__FP7task_st
void p01_disp_task(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    u32 v7 = 0;
    u32 v8 = 0;
    s32 result = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;
    u32* v22 = nullptr;
    u32* v23 = nullptr;
    s32 v24 = 0;
    s32 v25 = 0;
    s32 v26 = 0;
    s32 v27 = 0;
    s32 v28 = 0;
    s32 v29 = 0;
    s32 v30 = 0;
    s32 v31 = 0;
    s32 v32 = 0;
    s32 v33 = 0;
    u32* v34 = nullptr;
    u32* v35 = nullptr;
    s32 v36 = 0;
    s32 v37 = 0;
    s32 v38 = 0;
    s32 v39 = 0;
    s32 v40 = 0;
    s32 v41 = 0;
    s32 v42 = 0;
    s32 v43 = 0;
    s32 v44 = 0;
    s32 v45 = 0;
    s32 v46 = 0;
    s32 v47 = 0;
    s32 v48 = 0;
    u64 v49 = 0;
    u64 v50 = 0;
    u64 v51 = 0;
    u64 v52 = 0;
    u64 v53 = 0;
    u64 v54 = 0;

  v2 = t->at<u32>(12);
  v3 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(v2 + 140);
  v4 = mem<u32>(v3 + 16);
  v5 = mem<u32>(v3 + 24);
  v6 = mem<u32>(v3 + 28);
  v7 = mem<u32>(v3 + 36);
  v8 = mem<u32>(v3 + 32);
  if ( b_disp_task_kill_check(P((u8*)v3)) )
  {
    mem<u32>(v2 + 160) = 2;
    return kill_task(P(t));
  }
  else
  {
    if ( t->at<u32>(252) )
    {
      t->at<u32>(252) = 0;
      v10 = 1;
      v11 = 2;
      v12 = 48;
      mem<u16>(G<s32>(0x805ABDF8) + 1937872) = P(mem<u16>(v3 + 232));
      mem<u16>(G<s32>(0x805ABDF8) + 1937984) = P(mem<u16>(mem<u32>(v3 + 252) + 12));
      v13 = mem<u32>(v3 + 160);
      v14 = G<s32>(0x805ABDF8) + 1966080;
      mem<u32>(G<s32>(0x805ABDF8) + 1938112) = P(mem<u32>(v3 + 156));
      mem<u32>(v14 - 27964) = P(v13);
      v15 = mem<u32>(v3 + 168);
      mem<u32>(v14 - 27960) = P(mem<u32>(v3 + 164));
      mem<u32>(v14 - 27956) = P(v15);
      v16 = mem<u32>(v3 + 176);
      mem<u32>(v14 - 27952) = P(mem<u32>(v3 + 172));
      mem<u32>(v14 - 27948) = P(v16);
      v17 = mem<u32>(v3 + 184);
      mem<u32>(v14 - 27944) = P(mem<u32>(v3 + 180));
      mem<u32>(v14 - 27940) = P(v17);
      v18 = mem<u32>(v3 + 192);
      mem<u32>(v14 - 27936) = P(mem<u32>(v3 + 188));
      mem<u32>(v14 - 27932) = P(v18);
      v19 = mem<u32>(v3 + 200);
      mem<u32>(v14 - 27928) = P(mem<u32>(v3 + 196));
      mem<u32>(v14 - 27924) = P(v19);
      v20 = 20;
      do
      {
        v21 = 48 * (v10++ - 1);
        mem<u16>(G<s32>(0x805ABDF8) + v11 + 1937872) = P(mem<u16>(G<s32>(0x805ABDF8) + v11 + 1937870));
        mem<u16>(G<s32>(0x805ABDF8) + v11 + 1937984) = P(mem<u16>(G<s32>(0x805ABDF8) + v11 + 1937982));
        v11 += 2;
        v22 = P((u32*)(G<s32>(0x805ABDF8) + v21 + 1938112));
        v23 = P((u32*)(G<s32>(0x805ABDF8) + v12 + 1938112));
        v12 += 48;
        v24 = mem<u32>(v22 + (1));
        mem<u32>(v23) = P(mem<u32>(v22));
        mem<u32>(v23 + (1)) = P(v24);
        v25 = mem<u32>(v22 + (3));
        mem<u32>(v23 + (2)) = P(mem<u32>(v22 + (2)));
        mem<u32>(v23 + (3)) = P(v25);
        v26 = mem<u32>(v22 + (5));
        mem<u32>(v23 + (4)) = P(mem<u32>(v22 + (4)));
        mem<u32>(v23 + (5)) = P(v26);
        v27 = mem<u32>(v22 + (7));
        mem<u32>(v23 + (6)) = P(mem<u32>(v22 + (6)));
        mem<u32>(v23 + (7)) = P(v27);
        v28 = mem<u32>(v22 + (9));
        mem<u32>(v23 + (8)) = P(mem<u32>(v22 + (8)));
        mem<u32>(v23 + (9)) = P(v28);
        v29 = mem<u32>(v22 + (11));
        mem<u32>(v23 + (10)) = P(mem<u32>(v22 + (10)));
        mem<u32>(v23 + (11)) = P(v29);
        --v20;
      }
      while ( v20 );
    }
    else
    {
      v30 = 20;
      v31 = 40;
      v32 = 960;
      v33 = 20;
      do
      {
        --v30;
        mem<u16>(G<s32>(0x805ABDF8) + v31 + 1937872) = P(mem<u16>(G<s32>(0x805ABDF8) + v31 + 1937870));
        mem<u16>(G<s32>(0x805ABDF8) + v31 + 1937984) = P(mem<u16>(G<s32>(0x805ABDF8) + v31 + 1937982));
        v31 -= 2;
        v34 = P((u32*)(G<s32>(0x805ABDF8) + 48 * v30 + 1938112));
        v35 = P((u32*)(G<s32>(0x805ABDF8) + v32 + 1938112));
        v32 -= 48;
        v36 = mem<u32>(v34 + (1));
        mem<u32>(v35) = P(mem<u32>(v34));
        mem<u32>(v35 + (1)) = P(v36);
        v37 = mem<u32>(v34 + (3));
        mem<u32>(v35 + (2)) = P(mem<u32>(v34 + (2)));
        mem<u32>(v35 + (3)) = P(v37);
        v38 = mem<u32>(v34 + (5));
        mem<u32>(v35 + (4)) = P(mem<u32>(v34 + (4)));
        mem<u32>(v35 + (5)) = P(v38);
        v39 = mem<u32>(v34 + (7));
        mem<u32>(v35 + (6)) = P(mem<u32>(v34 + (6)));
        mem<u32>(v35 + (7)) = P(v39);
        v40 = mem<u32>(v34 + (9));
        mem<u32>(v35 + (8)) = P(mem<u32>(v34 + (8)));
        mem<u32>(v35 + (9)) = P(v40);
        v41 = mem<u32>(v34 + (11));
        mem<u32>(v35 + (10)) = P(mem<u32>(v34 + (10)));
        mem<u32>(v35 + (11)) = P(v41);
        --v33;
      }
      while ( v33 );
      mem<u16>(G<s32>(0x805ABDF8) + 1937872) = P(mem<u16>(v3 + 232));
      mem<u16>(G<s32>(0x805ABDF8) + 1937984) = P(mem<u16>(mem<u32>(v3 + 252) + 12));
      v42 = mem<u32>(v3 + 160);
      v43 = G<s32>(0x805ABDF8) + 1966080;
      mem<u32>(G<s32>(0x805ABDF8) + 1938112) = P(mem<u32>(v3 + 156));
      mem<u32>(v43 - 27964) = P(v42);
      v44 = mem<u32>(v3 + 168);
      mem<u32>(v43 - 27960) = P(mem<u32>(v3 + 164));
      mem<u32>(v43 - 27956) = P(v44);
      v45 = mem<u32>(v3 + 176);
      mem<u32>(v43 - 27952) = P(mem<u32>(v3 + 172));
      mem<u32>(v43 - 27948) = P(v45);
      v46 = mem<u32>(v3 + 184);
      mem<u32>(v43 - 27944) = P(mem<u32>(v3 + 180));
      mem<u32>(v43 - 27940) = P(v46);
      v47 = mem<u32>(v3 + 192);
      mem<u32>(v43 - 27936) = P(mem<u32>(v3 + 188));
      mem<u32>(v43 - 27932) = P(v47);
      v48 = mem<u32>(v3 + 200);
      mem<u32>(v43 - 27928) = P(mem<u32>(v3 + 196));
      mem<u32>(v43 - 27924) = P(v48);
    }
    result = b_obj_disp_check(P((u8*)v3));
    if ( result )
    {
      if ( mem<u32>(v3 + 584) == 2 )
      {
        if ( b_lod_check(P((u8*)v3)) )
          btl_normal_disp(P((u8*)v3), "b_p09", "b_p09_o", "b_p09_s");
        else
          btl_normal_disp(P((u8*)v3), "b_p09s", "b_p09s_o", "b_p09_s");
        mem<u16>(mem<u32>(v2 + 156) + 8) = P(mem<u16>(v3 + 232));
        mem<u16>(mem<u32>(v2 + 156) + 12) = P(mem<u16>(mem<u32>(v3 + 252) + 12));
        mem<u16>(mem<u32>(v2 + 156) + 14) = P(mem<u16>(mem<u32>(v3 + 252) + 14));
        set_chr_anim(P(mem<u32>(v2 + 156)));
        v53 = name2id("b_pw9");
        disp_eob_extra( P((u8*)(v3 + 156)), P((u8*)(mem<u32>(v2 + 156) + 3864)), v53, v8, v4, v5, P((u8*)(v3 + 48)));
        v54 = name2id("b_pw9_s");
        disp_eob_extra( P((u8*)(v3 + 156)), P((u8*)(mem<u32>(v2 + 156) + 3864)), v54, v7, 17, -1, nullptr);
      }
      else
      {
        if ( b_lod_check(P((u8*)v3)) )
          btl_normal_disp(P((u8*)v3), "b_p01", "b_p01_o", "b_p01_s");
        else
          btl_normal_disp(P((u8*)v3), "b_p01s", "b_p01s_o", "b_p01_s");
        mem<u16>(mem<u32>(v2 + 156) + 8) = P(mem<u16>(v3 + 232));
        mem<u16>(mem<u32>(v2 + 156) + 12) = P(mem<u16>(mem<u32>(v3 + 252) + 12));
        mem<u16>(mem<u32>(v2 + 156) + 14) = P(mem<u16>(mem<u32>(v3 + 252) + 14));
        set_chr_anim(P(mem<u32>(v2 + 156)));
        if ( b_lod_check(P((u8*)v3)) )
          v49 = name2id("b_ph1");
        else
          v49 = name2id("b_ph1s");
        disp_eob_extra( P((u8*)(v3 + 156)), P((u8*)(mem<u32>(v2 + 156) + 3864)), v49, v8, v4, v5, P((u8*)(v3 + 48)));
        if ( v6 )
        {
          if ( b_lod_check(P((u8*)v3)) )
            v50 = name2id("b_ph1_o");
          else
            v50 = name2id("b_ph1s_o");
          disp_eob_extra( P((u8*)(v3 + 156)), P((u8*)(mem<u32>(v2 + 156) + 3864)), v50, v8, v4, 12, P((u8*)(v3 + 48)));
        }
        v51 = name2id("b_ph1_s");
        disp_eob_extra( P((u8*)(v3 + 156)), P((u8*)(mem<u32>(v2 + 156) + 3864)), v51, v7, 17, -1, nullptr);
        if ( mem<u32>(v3 + 52) )
        {
          mul_matrix( P((u8*)(v3 + 156)), P((u8*)(mem<u32>(v3 + 252) + 48 * mem<s16>(v2 + 176) + 792)), P(&t->at<u8>(152)));
          v52 = name2id(P(mem<u32>(gc<u8>(0x80354B48) + 4 * (4 * mem<s16>(v2 + 174)))));
          disp_eob_extra( P(&t->at<u8>(152)), P((u8*)(mem<u32>(v2 + 164) + 3864)), v52, v8, v4, v5, P((u8*)(v3 + 48)));
        }
      }
    }
    if ( mem<u32>(v2 + 160) != 2 )
    {
      result = b_obj_disp_check(P((u8*)v3));
      mem<u32>(v2 + 160) = P(result && mem<u32>(v3 + 52));
    }
  }
  return;
}

// 8013FB50 p01_view_task__FP7task_st
void p01_view_task(task_st* t) {
    s32 v2 = 0;
    u64 v3 = 0;
    u64 v4 = 0;
    u64 v5 = 0;
    s32 v6 = 0;
    u32* v7 = nullptr;
    u64 v8 = 0;
    u64 v9 = 0;
    s32 v10 = 0;
    u32 v11 = 0;
    u64 v12 = 0;
    u64 v13 = 0;
    u64 v14 = 0;
    u64 v15 = 0;
    u64 v16 = 0;
    u64 v17 = 0;
    u64 v18 = 0;
    u64 v19 = 0;
    u32* v20 = nullptr;
    u32* v21 = nullptr;
    u32* v22 = nullptr;
    u32* v23 = nullptr;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = (s8)mem<u8>(a1 + 24);
  if ( v2 == 1 )
  {
    a1 = P(mem<u32>(a1 + 264));
    if ( mem<u32>(a1) )
    {
      if ( mem<u32>(a1) == 2 )
      {
        t->at<u32>(244) = 2;
        ++t->at<u8>(24);
      }
      else
      {
        t->at<u32>(244) = 1;
        do_chr_anim(P(t->at<u32>(228)));
        do_chr_anim(P(t->at<u32>(232)));
        v11 = t->at<u32>(260);
        if ( v11 == 2 )
        {
          v17 = name2id("b_p09");
          disp_eob_extra( P(t->at<u32>(256)), P((u8*)(t->at<u32>(228) + 3864)), v17, 0xFFFFFFFF, -17, 13, nullptr);
          v18 = name2id("b_p09_o");
          disp_eob_extra( P(t->at<u32>(256)), P((u8*)(t->at<u32>(228) + 3864)), v18, 0xFFFFFFFF, -17, 12, nullptr);
          v19 = name2id("b_pw9");
          return disp_eob_extra( P(t->at<u32>(256)), P((u8*)(t->at<u32>(232) + 3864)), v19, 0xFFFFFFFF, -17, 13, nullptr);
        }
        else if ( v11 <= 1 )
        {
          v12 = name2id("b_p01");
          disp_eob_extra( P(t->at<u32>(256)), P((u8*)(t->at<u32>(228) + 3864)), v12, 0xFFFFFFFF, -17, 13, nullptr);
          v13 = name2id("b_p01_o");
          disp_eob_extra( P(t->at<u32>(256)), P((u8*)(t->at<u32>(228) + 3864)), v13, 0xFFFFFFFF, -17, 12, nullptr);
          v14 = name2id("b_ph1");
          disp_eob_extra( P(t->at<u32>(256)), P((u8*)(t->at<u32>(232) + 3864)), v14, 0xFFFFFFFF, -17, 13, nullptr);
          v15 = name2id("b_ph1_o");
          disp_eob_extra( P(t->at<u32>(256)), P((u8*)(t->at<u32>(232) + 3864)), v15, 0xFFFFFFFF, -17, 12, nullptr);
          mul_matrix( P(t->at<u32>(256)), P((u8*)(t->at<u32>(228) + 48 * t->at<s16>(252) + 792)), P(&t->at<u8>(268)));
          v16 = name2id(P(mem<u32>(gc<u8>(0x80354B48) + 4 * (4 * t->at<s16>(250)))));
          return disp_eob_extra( P(&t->at<u8>(268)), P((u8*)(t->at<u32>(236) + 3864)), v16, 0xFFFFFFFF, -17, 13, nullptr);
        }
      }
    }
  }
  else if ( v2 >= 1 )
  {
    if ( v2 < 3 )
    {
      v20 = P(mem<u32>(a1 + 228));
      mem<u32>(v20 + (1)) = 0;
      mem<u32>(v20) = 0;
      v21 = P(mem<u32>(a1 + 232));
      mem<u32>(v21 + (1)) = 0;
      mem<u32>(v21) = 0;
      v22 = P(mem<u32>(a1 + 236));
      mem<u32>(v22 + (1)) = 0;
      mem<u32>(v22) = 0;
      v23 = P(mem<u32>(a1 + 240));
      mem<u32>(v23 + (1)) = 0;
      mem<u32>(v23) = 0;
      mem<u32>(mem<u32>(a1 + 264)) = 3;
      return kill_task(P(a1));
    }
  }
  else if ( v2 >= 0 )
  {
    if ( mem<u32>(a1 + 260) > 1u )
    {
      v5 = name2id("b_p09");
      t->at<u32>(228) = P(alloc_chr_info(v5));
      v4 = name2id("b_pw9");
    }
    else
    {
      v3 = name2id("b_p01");
      t->at<u32>(228) = P(alloc_chr_info(v3));
      v4 = name2id("b_ph1");
    }
    t->at<u32>(232) = P(alloc_chr_info(v4));
    v6 = G<s16>(0x804A2E34);
    t->at<u32>(88) = P(t->at<u32>(228));
    t->at<u32>(52) = P(t->at<u32>(256));
    t->at<u16>(224) = 1;
    v7 = P((u32*)((char*)(gc<u8>(0x8034550C)) + 44 * v6));
    t->at<u16>(226) = P(mem<u32>(v7));
    mem<u16>(t->at<u32>(228) + 8) = 0;
    mem<u16>(t->at<u32>(228) + 12) = 0;
    mem<u16>(t->at<u32>(228) + 14) = 1;
    set_chr_anim(P(t->at<u32>(228)));
    mem<u16>(t->at<u32>(232) + 8) = 0;
    mem<u16>(t->at<u32>(232) + 12) = 0;
    mem<u16>(t->at<u32>(232) + 14) = 1;
    set_chr_anim(P(t->at<u32>(232)));
    t->at<u16>(250) = P(mem<u32>(v7) - 8);
    v8 = name2id(P(mem<u32>(gc<u8>(0x80354B48) + 4 * (4 * t->at<s16>(250)))));
    t->at<u32>(236) = P(alloc_chr_info(v8));
    t->at<u16>(248) = 0;
    t->at<u16>(252) = 18;
    mem<u16>(t->at<u32>(236) + 8) = P(t->at<u16>(248));
    mem<u16>(t->at<u32>(236) + 12) = 0;
    mem<u16>(t->at<u32>(236) + 14) = 1;
    set_chr_anim(P(t->at<u32>(236)));
    v9 = name2id(P(mem<u32>(gc<u8>(0x80354B48) + 4 * (4 * t->at<s16>(250) + 2))));
    t->at<u32>(240) = P(alloc_chr_info(v9));
    mem<u16>(t->at<u32>(240) + 8) = 0;
    mem<u16>(t->at<u32>(240) + 12) = 0;
    mem<u16>(t->at<u32>(240) + 14) = 0;
    set_chr_anim(P(t->at<u32>(240)));
    t->at<u32>(92) = P(t->at<u32>(236));
    t->at<u32>(96) = P(t->at<u32>(240));
    if ( t->at<u32>(260) != 2 )
    {
      t->at<u32>(244) = 0;
      v10 = shiword(P(mem<u32>(gc<u8>(0x80354B48) + 4 * (4 * t->at<s16>(250) + 3))));
      if ( (v10 & 0x8000u) == 0 )
        make_efc( v10, P(t->at<u32>(256)), P(&t->at<u8>(244)), P(&t->at<u8>(40)), 0, 0.0f, 0.0f, 0.0f, 1.0f);
    }
    ++t->at<u8>(24);
  }
  return;
}

// 80140040 b_make_pl01_view_task__FP6MATRIXPii
s32 b_make_pl01_view_task(u8* a1, s32* a2, s32 a3) {
    s32 result = 0;

  result = b_make_task(p01_view_task, nullptr, 0x242A0200u);
  mem<u32>(result + 256) = P(a1);
  mem<u32>(result + 264) = P(a2);
  mem<u32>(result + 260) = P(a3);
  return result;
}

// 801400A8 sub_801400A8
s32 sub_801400A8(u32* result) {
    u32* v1 = nullptr;
    u32* v2 = nullptr;

  v1 = P((u32*)mem<u32>(result + (41)));
  mem<u32>(v1 + (1)) = 0;
  mem<u32>(v1) = 0;
  v2 = P((u32*)mem<u32>(result + (42)));
  mem<u32>(v2 + (1)) = 0;
  mem<u32>(v2) = 0;
  mem<u32>(result + (40)) = 2;
  return P(result);
}

// 801400D0 pl01_chr_alloc__FP7task_st
void pl01_chr_alloc(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    u64 v4 = 0;
    u64 v5 = 0;
    u8* result = nullptr;
    u64 v7 = 0;
    u64 v8 = 0;
    u64 v9 = 0;
    u64 v10 = 0;

  v2 = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(140);
  v3 = mem<u32>(v2 + 584);
  if ( v3 == 1 )
  {
    v7 = name2id("b_p01");
    mem<u32>(v2 + 252) = P(alloc_chr_info(v7));
    mem<u32>(v2 + 42648) = P(mem<u32>(v2 + 252));
    v8 = name2id("b_ph1");
    result = P((u8*)alloc_chr_info(v8));
    t->at<u32>(156) = P(result);
  }
  else if ( v3 )
  {
    v9 = name2id("b_p09");
    mem<u32>(v2 + 252) = P(alloc_chr_info(v9));
    mem<u32>(v2 + 42648) = P(mem<u32>(v2 + 252));
    v10 = name2id("b_pw9");
    t->at<u32>(156) = P(alloc_chr_info(v10));
    t->at<u32>(152) = 0;
    mem<u16>(t->at<u32>(156) + 8) = P(t->at<u32>(152));
    mem<u16>(t->at<u32>(156) + 12) = 0;
    mem<u16>(t->at<u32>(156) + 14) = 1;
    set_chr_anim(P(t->at<u32>(156)));
    mem<u16>(v2 + 42840) = 95;
    mem<u16>(v2 + 42842) = 55;
    mem<u16>(v2 + 42844) = 56;
    mem<u16>(v2 + 42848) = 169;
    return;
  }
  else
  {
    v4 = name2id("b_p01");
    mem<u32>(v2 + 252) = P(alloc_chr_info(v4));
    mem<u32>(v2 + 42648) = P(mem<u32>(v2 + 252));
    v5 = name2id("b_ph1");
    t->at<u32>(156) = P(alloc_chr_info(v5));
    mem<u16>(v2 + 42840) = P(mem<u32>((u32)((gc<u8>(0x80345508))) + 4 * (11 * mem<u32>(v2 + 508) + 2)));
    mem<u16>(v2 + 42842) = P(mem<u16>(v2 + 512));
    mem<u16>(v2 + 42844) = P(mem<u16>(v2 + 514));
    mem<u16>(v2 + 42848) = 163;
    mem<u16>(v2 + 42850) = 50;
    mem<u16>(v2 + 42852) = 50;
    mem<u32>(v2 + 42888) = 1;
    return;
  }
  return;
}

// 80140264 sub_80140264
s32 sub_80140264(s32 a1) {
    u32* v1 = nullptr;
    u32* result = nullptr;

  v1 = P(mem<u32>(G<s32>(0x805ABDF8) + 43896 * mem<u32>(a1 + 140) + 252));
  mem<u32>(v1 + (1)) = 0;
  mem<u32>(v1) = 0;
  result = P(mem<u32>(a1 + 156));
  mem<u32>(result + (1)) = 0;
  mem<u32>(result) = 0;
  return P(result);
}

// 801402FC pl01_task_init__FP7task_st
void pl01_task_init(task_st* t) {
    s32 v2 = 0;
    s16 pl_fwmt__FP11BTL_FIGHTER = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    u64 v7 = 0;
    u64 v8 = 0;
    s32 v9 = 0;

  v2 = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(140);
  pl01_chr_alloc(P(t));
  pl_fwmt__FP11BTL_FIGHTER = b_get_pl_fwmt(P((u8*)v2));
  mem<u16>(v2 + 234) = P(pl_fwmt__FP11BTL_FIGHTER);
  mem<u16>(v2 + 232) = P(pl_fwmt__FP11BTL_FIGHTER);
  mem<u16>(mem<u32>(v2 + 252) + 8) = P(mem<u16>(v2 + 232));
  mem<u16>(mem<u32>(v2 + 252) + 12) = 0;
  mem<u16>(mem<u32>(v2 + 252) + 14) = 1;
  set_chr_anim(P(mem<u32>(v2 + 252)));
  v4 = G<s32>(0x805ABDF8);
  v5 = t->at<u32>(140);
  t->at<u16>(174) = P(mem<u32>((u32)((gc<u8>(0x80345508))) + 4 * (11 * mem<u32>(v2 + 508) + 1)) - 8);
  v6 = v4 + 43896 * v5;
  v7 = name2id(P(mem<u32>(gc<u8>(0x80354B48) + 4 * (4 * t->at<s16>(174)))));
  t->at<u32>(164) = P(alloc_chr_info(v7));
  t->at<u16>(172) = 0;
  t->at<u16>(176) = 18;
  mem<u16>(t->at<u32>(164) + 8) = P(t->at<u16>(172));
  mem<u16>(t->at<u32>(164) + 12) = 0;
  mem<u16>(t->at<u32>(164) + 14) = 1;
  set_chr_anim(P(t->at<u32>(164)));
  v8 = name2id(P(mem<u32>(gc<u8>(0x80354B48) + 4 * (4 * t->at<s16>(174) + 2))));
  t->at<u32>(168) = P(alloc_chr_info(v8));
  mem<u16>(t->at<u32>(168) + 8) = 0;
  mem<u16>(t->at<u32>(168) + 12) = 0;
  mem<u16>(t->at<u32>(168) + 14) = 0;
  set_chr_anim(P(t->at<u32>(168)));
  mem<u32>(v6 + 42652) = P(t->at<u32>(164));
  mem<u32>(v6 + 42656) = P(t->at<u32>(168));
  t->at<u32>(160) = 1;
  v9 = shiword(P(mem<u32>(gc<u8>(0x80354B48) + 4 * (4 * t->at<s16>(174) + 3))));
  if ( (v9 & 0x8000u) == 0 )
    make_efc(v9, P(v6 + 156), P(&t->at<u8>(160)), P(v6 + 42600), 0, 0.0f, 0.0f, 0.0f, 1.0f);
  mem<u32>(v2 + 52) = 1;
  mem<u32>(b_make_task(p01_disp_task, P(t), 0x24270200u) + 252) = 1;
  mem<u16>(v2 + 6) = 0;
  mem<u32>(t) = reinterpret_cast<u32>(&player_task);
  mem<u16>(t->at<u32>(156) + 8) = P(mem<u16>(v2 + 232));
  mem<u16>(t->at<u32>(156) + 12) = P(mem<u16>(mem<u32>(v2 + 252) + 12));
  mem<u16>(t->at<u32>(156) + 14) = P(mem<u16>(mem<u32>(v2 + 252) + 14));
  return set_chr_anim(P(t->at<u32>(156)));
}

// 80140534 b_pl02_final_strike__FP11B_PL02_WORKP11BTL_FIGHTERP7task_st
s32 b_pl02_final_strike(u8* a1, u8* a2, task_st* t) {
    s32 result = 0;
    f32* v7 = nullptr;
    s32 v8 = 0;

  result = *a1;
  if ( (s8)result == 1 )
  {
LABEL_8:
    mem<u32>(a2 + 144) = P(mem<u32>(G<s32>(0x805ABDF8) + 1937832));
    if ( mem<u32>(G<s32>(0x805ABDF8) + 1937828) )
    {
      result = (s32)g_pad[0].held;
      if ( (g_pad[0].trig & 0x100) != 0 )
      {
        v7 = P((f32*)(G<s32>(0x805ABDF8) + 43896 * mem<u32>(a2 + 144)));
        mem<f32>(a2 + 42600) = mem<f32>(v7 + (15)) + mem<f32>(v7 + (21));
        mem<f32>(a2 + 42604) = mem<f32>(v7 + (16)) + mem<f32>(v7 + (22));
        mem<f32>(a2 + 42608) = mem<f32>(v7 + (17)) + mem<f32>(v7 + (23));
        b_seq_init(P(a1 + 16), P((gc<u8>(0x8032EEB4))), P(mem<u32>(a1 + 124)));
        mem<s32>(gc<u8>(0x80339B10)) = P(mem<s32>(gc<u8>(0x80339B14)));
        b_add_judgment_list(P(mem<u32>(a1 + 116)), P(mem<u32>(a2 + 144)), 99, 0, P(a1 + 16), 100);
        result = *a1;
        *a1 = result + 1;
      }
    }
    else
    {
      if ( mem<s16>(a2 + 232) != b_get_pl_fwmt(P(a2)) )
      {
        mem<u16>(a2 + 232) = P(b_get_pl_fwmt(P(a2)));
        mem<u16>(mem<u32>(a2 + 252) + 8) = P(mem<u16>(a2 + 232));
        mem<u16>(mem<u32>(a2 + 252) + 12) = -11;
        mem<u16>(mem<u32>(a2 + 252) + 14) = 1;
        set_chr_anim(P(mem<u32>(a2 + 252)));
      }
      mem<u16>(a2 + 6) = 0;
      mem<u32>(t) = reinterpret_cast<u32>(&player_task);
      return 0x80120000u;
    }
    return result;
  }
  if ( (s8)result < 1 )
  {
    if ( (result & 0x80u) != 0 )
      return result;
    *a1 = result + 1;
    goto LABEL_8;
  }
  if ( (s8)result < 3 )
  {
    if ( !mem<u16>(a1 + 140) && (g_pad[0].trig & 0x100) != 0 )
      mem<u16>(a1 + 140) = 1;
    if ( mem<u32>(a2 + 144) != mem<u32>(G<s32>(0x805ABDF8) + 1937832) || !mem<u32>(G<s32>(0x805ABDF8) + 1937828) )
      mem<u16>(a1 + 140) = 0;
    ++mem<u32>(a1 + 108);
    while ( 1 )
    {
      result = b_seq(P(a1 + 16), P(t), P(mem<u32>(a1 + 116)));
      if ( !result )
        break;
      v8 = mem<s16>(result + 2);
      if ( v8 == 49 )
      {
        *a1 = 1;
        return result;
      }
      if ( v8 == 71 )
      {
        if ( mem<u16>(result + 4) == 1 )
        {
          if ( mem<u16>(a1 + 140) )
          {
            b_seq_init(P(a1 + 16), P((gc<u8>(0x8032EF64))), P(mem<u32>(a1 + 124)));
            mem<s32>(gc<u8>(0x80339B10)) = P(mem<s32>(gc<u8>(0x80339B18)));
            b_add_judgment_list(P(mem<u32>(a1 + 116)), P(mem<u32>(a2 + 144)), 99, 0, P(a1 + 16), 100);
          }
        }
        else if ( !mem<u16>(result + 4) )
        {
          mem<u16>(a1 + 140) = 0;
        }
      }
    }
  }
  return result;
}

// 80140804 pl02_final_strike__FP7task_st
void pl02_final_strike(task_st* t) {
    u8* v2 = nullptr;
    s32 v3 = 0;

  v2 = P(&t->at<u8>(24));
  v3 = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(140);
  b_sub_weapon_motion_check(P((u8*)v3));
  if ( !mem<u16>(v3 + 238) )
    do_chr_anim(P(mem<u32>(v3 + 252)));
  b_pl02_final_strike(P(v2), P((u8*)v3), P(t));
  { b_pl_fs_sub_weapon(P((u8*)v3), P(t)); return; }
}

// 80140890 p02_motion_adjust__FP11BTL_FIGHTER
s32 p02_motion_adjust(u8* a1) {
    alignas(8) u8 frame_[448] = {};  // original stack layout
    u32 (&v28)[3] = *reinterpret_cast<u32 (*)[3]>(frame_ + 8);
    u32 (&v29)[3] = *reinterpret_cast<u32 (*)[3]>(frame_ + 20);
    f32& v30 = *reinterpret_cast<f32*>(frame_ + 32);
    f32& v31 = *reinterpret_cast<f32*>(frame_ + 36);
    f32& v32 = *reinterpret_cast<f32*>(frame_ + 40);
    u32 (&v33)[3] = *reinterpret_cast<u32 (*)[3]>(frame_ + 44);
    u32 (&v34)[3] = *reinterpret_cast<u32 (*)[3]>(frame_ + 56);
    f32& v35 = *reinterpret_cast<f32*>(frame_ + 68);
    f32& v36 = *reinterpret_cast<f32*>(frame_ + 72);
    f32& v37 = *reinterpret_cast<f32*>(frame_ + 76);
    u32 (&v38)[3] = *reinterpret_cast<u32 (*)[3]>(frame_ + 80);
    u32 (&v39)[3] = *reinterpret_cast<u32 (*)[3]>(frame_ + 92);
    f32& v40 = *reinterpret_cast<f32*>(frame_ + 104);
    f32& v41 = *reinterpret_cast<f32*>(frame_ + 108);
    f32& v42 = *reinterpret_cast<f32*>(frame_ + 112);
    f32 (&v43)[3] = *reinterpret_cast<f32 (*)[3]>(frame_ + 116);
    VECTOR3D (&v44)[4] = *reinterpret_cast<VECTOR3D (*)[4]>(frame_ + 128);
    f32& v45 = *reinterpret_cast<f32*>(frame_ + 132);
    VECTOR3D (&v46)[4] = *reinterpret_cast<VECTOR3D (*)[4]>(frame_ + 140);
    f32& v47 = *reinterpret_cast<f32*>(frame_ + 144);
    u32 (&v48)[12] = *reinterpret_cast<u32 (*)[12]>(frame_ + 152);
    u32 (&v49)[12] = *reinterpret_cast<u32 (*)[12]>(frame_ + 200);
    u32 (&v50)[12] = *reinterpret_cast<u32 (*)[12]>(frame_ + 248);
    s32& v51 = *reinterpret_cast<s32*>(frame_ + 296);
    s32& v52 = *reinterpret_cast<s32*>(frame_ + 300);
    s32& v53 = *reinterpret_cast<s32*>(frame_ + 304);
    s32& v54 = *reinterpret_cast<s32*>(frame_ + 308);
    s32& v55 = *reinterpret_cast<s32*>(frame_ + 312);
    s32& v56 = *reinterpret_cast<s32*>(frame_ + 316);
    s32& v57 = *reinterpret_cast<s32*>(frame_ + 320);
    s32& v58 = *reinterpret_cast<s32*>(frame_ + 324);
    s32& v59 = *reinterpret_cast<s32*>(frame_ + 328);
    s32& v60 = *reinterpret_cast<s32*>(frame_ + 332);
    s32& v61 = *reinterpret_cast<s32*>(frame_ + 336);
    s32& v62 = *reinterpret_cast<s32*>(frame_ + 340);
    s32& v64 = *reinterpret_cast<s32*>(frame_ + 348);
    f64 v4 = 0;
    s32 v5 = 0;
    u32* v6 = nullptr;
    s32 i = 0;
    s32 result = 0;
    f64 v9 = 0;
    s16 atan2__Fff = 0;
    s16 v11 = 0;
    s16 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    f64 v16 = 0;
    s16 v17 = 0;
    s16 v18 = 0;
    s16 v19 = 0;
    s16 v20 = 0;
    f64 v21 = 0;
    f64 v22 = 0;
    s16 v23 = 0;
    s16 v24 = 0;
    s16 v25 = 0;

  v4 = 0.0f;
  v5 = mem<u32>(a1 + 252) + 24;
  v6 = P((gc<u8>(0x80354C34)));
  for ( i = 1; i < 7; ++i )
  {
    if ( i == 5 || i == 6 )
    {
      if ( i == 5 )
        v43[0] = 246.17f;
      else
        v43[0] = -246.17f;
      v43[1] = -160.65f;
      v43[2] = 211.32f;
      unit_matrix(P((u8*)&v51));
      mul_matrix( P(a1 + 156), P((u8*)(mem<u32>(a1 + 252) + 48 * mem<u32>(v6) + 3864)), P((u8*)&v51));
      rot_trans_vect(P((u8*)v43), P(v46), P((u8*)&v51));
    }
    else
    {
      mul_matrix( P(a1 + 156), P((u8*)(mem<u32>(a1 + 252) + 48 * (i + 25) + 792)), P((u8*)&v51));
      rot_trans_vect(P((gc<u8>(0x80354C4C))), P(v46), P((u8*)&v51));
    }
    if ( v47 > v4 )
    {
      mul_matrix(P(a1 + 156), P((u8*)(mem<u32>(a1 + 252) + 48 * mem<u32>(v6) + 792)), P((u8*)&v51));
      rot_trans_vect(P((gc<u8>(0x80354C4C))), P(v44), P((u8*)&v51));
      mul_matrix(P(a1 + 156), P((u8*)(mem<u32>(a1 + 252) + 48 * mem<u32>(v6) + 792)), P((u8*)&v51));
      v38[0] = mem<s32>(gc<u8>(0x8026FB88));
      v38[1] = mem<s32>(gc<u8>(0x8026FB8C));
      v38[2] = mem<s32>(gc<u8>(0x8026FB90));
      v39[0] = mem<s32>(gc<u8>(0x8026FB94));
      v39[1] = mem<s32>(gc<u8>(0x8026FB98));
      v39[2] = mem<s32>(gc<u8>(0x8026FB9C));
      v50[0] = v51;
      v50[1] = v52;
      v50[2] = v53;
      v50[3] = v54;
      v50[4] = v55;
      v50[5] = v56;
      v50[6] = v57;
      v50[7] = v58;
      v50[8] = v59;
      v50[9] = v60;
      v50[10] = v61;
      v50[11] = v62;
      rot_vect(P((u8*)v38), P((u8*)&v40), P((u8*)v50));
      v9 = get_sqrt((f32)((f32)(v40 * v40) + (f32)(v42 * v42)));
      atan2__Fff = get_atan2(-v41, v9);
      v11 = get_atan2(v40, v42);
      rot_y_matrix(-v11, P((u8*)v50));
      v12 = atan2__Fff;
      rot_x_matrix(-atan2__Fff, P((u8*)v50));
      rot_vect(P((u8*)v39), P((u8*)&v40), P((u8*)v50));
      get_atan2(v41, v40);
      v13 = v45;
      v14 = get_cos(atan2__Fff);
      v15 = (f32)acos((f32)((f32)((f32)-v13 * (f32)v14) / (f32)(v47 - (f32)v13)));
      unit_matrix(P((u8*)&v51));
      rot_z_matrix(mem<u16>(v5 + 12 * mem<u32>(v6) + 4), P((u8*)&v51));
      rot_y_matrix(mem<u16>(v5 + 12 * mem<u32>(v6) + 2), P((u8*)&v51));
      rot_x_matrix(mem<u16>(v5 + 12 * mem<u32>(v6)), P((u8*)&v51));
      v33[0] = mem<s32>(gc<u8>(0x8026FB88));
      v33[1] = mem<s32>(gc<u8>(0x8026FB8C));
      v33[2] = mem<s32>(gc<u8>(0x8026FB90));
      v34[0] = mem<s32>(gc<u8>(0x8026FB94));
      v34[1] = mem<s32>(gc<u8>(0x8026FB98));
      v34[2] = mem<s32>(gc<u8>(0x8026FB9C));
      v49[0] = v51;
      v49[1] = v52;
      v49[2] = v53;
      v49[3] = v54;
      v49[4] = v55;
      v49[5] = v56;
      v49[6] = v57;
      v49[7] = v58;
      v49[8] = v59;
      v49[9] = v60;
      v49[10] = v61;
      v49[11] = v62;
      rot_vect(P((u8*)v33), P((u8*)&v35), P((u8*)v49));
      v16 = get_sqrt((f32)((f32)(v35 * v35) + (f32)(v37 * v37)));
      v17 = get_atan2(-v36, v16);
      v18 = get_atan2(v35, v37);
      rot_y_matrix(-v18, P((u8*)v49));
      v19 = v17;
      rot_x_matrix(-v17, P((u8*)v49));
      rot_vect(P((u8*)v34), P((u8*)&v35), P((u8*)v49));
      v20 = get_atan2(v36, v35);
      unit_matrix(P((u8*)&v51));
      rot_z_matrix(v20, P((u8*)&v51));
      v64 = (s32)(f32)((f32)(32768.0f * (f32)v15) / 3.1415927f);
      rot_x_matrix(v19 + v64 - v12, P((u8*)&v51));
      rot_y_matrix(v18, P((u8*)&v51));
      v28[0] = mem<s32>(gc<u8>(0x8026FBA0));
      v28[1] = mem<s32>(gc<u8>(0x8026FBA4));
      v28[2] = mem<s32>(gc<u8>(0x8026FBA8));
      v29[0] = mem<s32>(gc<u8>(0x8026FBAC));
      v29[1] = mem<s32>(gc<u8>(0x8026FBB0));
      v29[2] = mem<s32>(gc<u8>(0x8026FBB4));
      v48[0] = v51;
      v48[1] = v52;
      v48[2] = v53;
      v48[3] = v54;
      v48[4] = v55;
      v48[5] = v56;
      v48[6] = v57;
      v48[7] = v58;
      v48[8] = v59;
      v48[9] = v60;
      v48[10] = v61;
      v48[11] = v62;
      rot_vect(P((u8*)v28), P((u8*)&v30), P((u8*)v48));
      v21 = get_sqrt((f32)((f32)(v31 * v31) + (f32)(v32 * v32)));
      v22 = v21;
      v23 = get_atan2(-v31, v32);
      v24 = get_atan2(v30, v22);
      rot_x_matrix(-v23, P((u8*)v48));
      rot_y_matrix(-v24, P((u8*)v48));
      rot_vect(P((u8*)v29), P((u8*)&v30), P((u8*)v48));
      v25 = get_atan2(v31, v30);
      mem<u16>(v5 + 12 * mem<u32>(v6)) = P(v23);
      mem<u16>(v5 + 12 * mem<u32>(v6) + 2) = P(v24);
      mem<u16>(v5 + 12 * mem<u32>(v6) + 4) = P(v25);
      set_bone(P(mem<u32>(a1 + 252)));
    }
    ++v6;
  }
  return result;
}

// 80140E78 b_pl02_act_trg_lv_init__Fv
s32 b_pl02_act_trg_lv_init() {
  G<s16>(0x804A3278) = 0;
  return (s32)&g_frameCount;
}

// 80140E8C pl02_hyper_mode_status_set__FP11BTL_FIGHTER
s32 pl02_hyper_mode_status_set(u8* a1) {
    s32 v2 = 0;
    s32 result = 0;

  if ( mem<u16>(a1 + 6) != 13 )
    b_speed_reel_cheange_req();
  v2 = mem<u32>(a1 + 584);
  if ( v2 == 1 )
  {
    mem<u32>(a1 + 356) = P(200 * mem<u32>(a1 + 356) / 100);
    mem<u32>(a1 + 368) = P(75 * mem<u32>(a1 + 368) / 100);
    mem<u32>(a1 + 372) = 40;
    mem<u32>(a1 + 376) = 100;
    mem<u32>(a1 + 380) = 0;
    mem<u32>(a1 + 384) = 0;
    mem<u32>(a1 + 388) = 50;
    mem<u32>(a1 + 492) = 0;
    mem<u32>(a1 + 496) = 5;
    mem<u32>(a1 + 396) = 0;
    mem<u32>(a1 + 400) = 0;
    mem<u32>(a1 + 404) = 0;
    mem<u32>(a1 + 408) = 0;
    mem<u32>(a1 + 416) = 6;
    mem<u32>(a1 + 420) = 6;
    mem<u32>(a1 + 424) = 6;
    mem<u32>(a1 + 428) = 6;
    mem<u32>(a1 + 432) = 2;
    mem<u32>(a1 + 436) = 2;
    mem<u32>(a1 + 440) = 3;
    mem<u32>(a1 + 444) = 10;
    mem<u32>(a1 + 448) = 10;
    mem<u32>(a1 + 452) = 10;
    mem<u32>(a1 + 456) = 10;
    mem<u32>(a1 + 460) = 10;
    mem<u32>(a1 + 464) = 10;
    mem<u32>(a1 + 468) = 10;
    mem<u32>(a1 + 472) = 10;
    mem<u32>(a1 + 476) = 10;
    mem<u32>(a1 + 480) = 10;
    mem<u32>(a1 + 484) = 10;
    mem<u32>(a1 + 488) = 10;
    mem<u16>(a1 + 42784) = 10;
  }
  else if ( !v2 )
  {
    btl_pl_le_reset(P(a1));
    mem<u32>(a1 + 42828) = P(mem<u32>(a1 + 42832));
    mem<u16>(a1 + 42784) = 2;
  }
  if ( mem<s32>(a1 + 344) > 9999 )
    mem<u32>(a1 + 344) = 9999;
  result = mem<u32>(a1 + 344);
  if ( mem<u32>(a1 + 336) > result )
    mem<u32>(a1 + 336) = P(result);
  return result;
}

// 8014101C p02_disp_task__FP7task_st
void p02_disp_task(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    u32 v5 = 0;
    s32 result = 0;
    u64 v7 = 0;
    u64 v8 = 0;

  v2 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(t->at<u32>(12) + 140);
  v3 = mem<u32>(v2 + 16);
  v4 = mem<u32>(v2 + 24);
  v5 = mem<u32>(v2 + 36);
  if ( b_disp_task_kill_check(P((u8*)v2)) )
    return kill_task(P(t));
  if ( !mem<u16>(v2 + 238) )
    p02_motion_adjust(P((u8*)v2));
  result = b_obj_disp_check(P((u8*)v2));
  if ( result )
  {
    if ( mem<u8>(v2 + 48) )
    {
      v7 = name2id("b_p02");
      disp_eob_extra( P((u8*)(v2 + 156)), P((u8*)(mem<u32>(v2 + 252) + 3864)), v7, 0x808080FF, v3, v4, P((u8*)(v2 + 48)));
      v8 = name2id("b_p02_s");
      return disp_eob_extra( P((u8*)(v2 + 156)), P((u8*)(mem<u32>(v2 + 252) + 3864)), v8, v5, 17, -1, nullptr);
    }
    else
    {
      { btl_normal_disp(P((u8*)v2), "b_p02", "b_p02_o", "b_p02_s"); return; }
    }
  }
  return;
}

// 80141134 p02_view_task__FP7task_st
void p02_view_task(task_st* t) {
    s32 v2 = 0;
    u64 v3 = 0;
    s32 v4 = 0;
    u16* v5 = nullptr;
    u64 v6 = 0;
    u32* v7 = nullptr;
    u32* v8 = nullptr;
    u64 v9 = 0;
    u64 v10 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = (s8)mem<u8>(a1 + 24);
  if ( v2 == 1 )
  {
    a1 = P(mem<u32>(a1 + 252));
    if ( mem<u32>(a1) )
    {
      if ( mem<u32>(a1) == 2 )
      {
        v7 = P(t->at<u32>(228));
        mem<u32>(v7 + (1)) = 0;
        mem<u32>(v7) = 0;
        v8 = P(t->at<u32>(232));
        mem<u32>(v8 + (1)) = 0;
        mem<u32>(v8) = 0;
        ++t->at<u8>(24);
      }
      else
      {
        do_chr_anim(P(t->at<u32>(228)));
        v9 = name2id("b_p02");
        disp_eob_extra( P(t->at<u32>(244)), P((u8*)(t->at<u32>(228) + 3864)), v9, 0xFFFFFFFF, -17, 13, nullptr);
        v10 = name2id("b_p02_o");
        return disp_eob_extra( P(t->at<u32>(244)), P((u8*)(t->at<u32>(228) + 3864)), v10, 0xFFFFFFFF, -17, 12, nullptr);
      }
    }
  }
  else if ( v2 >= 1 )
  {
    if ( v2 < 3 )
    {
      mem<u32>(mem<u32>(a1 + 252)) = 3;
      return kill_task(P(a1));
    }
  }
  else if ( v2 >= 0 )
  {
    v3 = name2id("b_p02");
    t->at<u32>(228) = P(alloc_chr_info(v3));
    v4 = 44 * G<s16>(0x804A2F08);
    t->at<u32>(88) = P(t->at<u32>(228));
    t->at<u32>(52) = P(t->at<u32>(244));
    t->at<u16>(224) = 2;
    v5 = P((u16*)((char*)(gc<u8>(0x8034550C)) + v4));
    t->at<u16>(226) = P(mem<u32>((char*)(gc<u8>(0x8034550C)) + v4));
    mem<u16>(t->at<u32>(228) + 8) = 0;
    mem<u16>(t->at<u32>(228) + 12) = 0;
    mem<u16>(t->at<u32>(228) + 14) = 1;
    set_chr_anim(P(t->at<u32>(228)));
    t->at<u16>(238) = P(mem<u16>(v5) - 18);
    v6 = name2id("p02_wep0");
    t->at<u32>(232) = P(alloc_chr_info(v6));
    t->at<u16>(240) = 30;
    mem<u16>(t->at<u32>(232) + 8) = 0;
    mem<u16>(t->at<u32>(232) + 12) = 0;
    mem<u16>(t->at<u32>(232) + 14) = 1;
    set_chr_anim(P(t->at<u32>(232)));
    ++t->at<u8>(24);
  }
  return;
}

// 80141324 b_make_pl02_view_task__FP6MATRIXPii
s32 b_make_pl02_view_task(u8* a1, s32* a2, s32 a3) {
    s32 result = 0;

  result = b_make_task(p02_view_task, nullptr, 0x242A0200u);
  mem<u32>(result + 244) = P(a1);
  mem<u32>(result + 252) = P(a2);
  mem<u32>(result + 248) = P(a3);
  return result;
}

// 8014138C sub_8014138C
s32 sub_8014138C(s32 a1) {
    u32* result = nullptr;

  result = P(mem<u32>(a1 + 152));
  mem<u32>(result + (1)) = 0;
  mem<u32>(result) = 0;
  return P(result);
}

// 801413A0 pl02_chr_alloc__FP7task_st
void pl02_chr_alloc(task_st* t) {
    s32 v1 = 0;
    u64 v2 = 0;

  v1 = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(140);
  v2 = name2id("b_p02");
  mem<u32>(v1 + 252) = P(alloc_chr_info(v2));
  mem<u32>(v1 + 42648) = P(mem<u32>(v1 + 252));
  mem<u16>(v1 + 42840) = P(mem<u32>((u32)((gc<u8>(0x80345508))) + 4 * (11 * mem<u32>(v1 + 508) + 2)));
  mem<u16>(v1 + 42842) = P(mem<u16>(v1 + 512));
  mem<u16>(v1 + 42844) = P(mem<u16>(v1 + 514));
  mem<u16>(v1 + 42848) = 164;
  mem<u16>(v1 + 42850) = 50;
  mem<u16>(v1 + 42852) = 50;
  mem<u32>(v1 + 42888) = 0;
  return;
}

// 80141440 sub_80141440
s32 sub_80141440(s32 a1) {
    u32* result = nullptr;

  result = P(mem<u32>(G<s32>(0x805ABDF8) + 43896 * mem<u32>(a1 + 140) + 252));
  mem<u32>(result + (1)) = 0;
  mem<u32>(result) = 0;
  return P(result);
}

// 8014146C pl02_task_init__FP7task_st
void pl02_task_init(task_st* t) {
    s32 v2 = 0;
    u64 v3 = 0;
    s16 pl_fwmt__FP11BTL_FIGHTER = 0;
    u64 v5 = 0;

  v2 = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(140);
  v3 = name2id("b_p02");
  mem<u32>(v2 + 252) = P(alloc_chr_info(v3));
  mem<u32>(v2 + 42648) = P(mem<u32>(v2 + 252));
  mem<u16>(v2 + 42840) = P(mem<u32>((u32)((gc<u8>(0x80345508))) + 4 * (11 * mem<u32>(v2 + 508) + 2)));
  mem<u16>(v2 + 42842) = P(mem<u16>(v2 + 512));
  mem<u16>(v2 + 42844) = P(mem<u16>(v2 + 514));
  mem<u16>(v2 + 42848) = 164;
  mem<u16>(v2 + 42850) = 50;
  mem<u16>(v2 + 42852) = 50;
  mem<u32>(v2 + 42888) = 0;
  pl_fwmt__FP11BTL_FIGHTER = b_get_pl_fwmt(P((u8*)v2));
  mem<u16>(v2 + 234) = P(pl_fwmt__FP11BTL_FIGHTER);
  mem<u16>(v2 + 232) = P(pl_fwmt__FP11BTL_FIGHTER);
  mem<u16>(mem<u32>(v2 + 252) + 8) = P(mem<u16>(v2 + 232));
  mem<u16>(mem<u32>(v2 + 252) + 12) = 0;
  mem<u16>(mem<u32>(v2 + 252) + 14) = 1;
  set_chr_anim(P(mem<u32>(v2 + 252)));
  t->at<u16>(160) = P(mem<u32>((u32)((gc<u8>(0x80345508))) + 4 * (11 * mem<u32>(v2 + 508) + 1)) - 18);
  v5 = name2id("p02_wep0");
  t->at<u32>(152) = P(alloc_chr_info(v5));
  t->at<u16>(158) = 0;
  t->at<u16>(162) = 30;
  mem<u16>(t->at<u32>(152) + 8) = P(t->at<u16>(158));
  mem<u16>(t->at<u32>(152) + 12) = 0;
  mem<u16>(t->at<u32>(152) + 14) = 1;
  set_chr_anim(P(t->at<u32>(152)));
  mem<u32>(v2 + 52) = 1;
  b_make_task(p02_disp_task, P(t), 0x24270200u);
  t->at<u16>(156) = 0;
  mem<u16>(v2 + 6) = 0;
  mem<u32>(t) = reinterpret_cast<u32>(&player_task);
  return;
}

// 801415F8 b_pl03_final_strike__FP11B_PL03_WORKP11BTL_FIGHTERP7task_st
s32 b_pl03_final_strike(u8* a1, u8* a2, task_st* t) {
    u8* v5 = nullptr;
    s32 v6 = 0;

  v5 = P(a1);
  switch ( *a1 )
  {
    case 0u:
      ++*a1;
      goto LABEL_3;
    case 1u:
LABEL_3:
      mem<u32>(a2 + 144) = P(mem<u32>(G<s32>(0x805ABDF8) + 1937832));
      if ( mem<u32>(G<s32>(0x805ABDF8) + 1937828) )
      {
        a1 = P((u8*)g_pad[0].held);
        if ( (g_pad[0].trig & 0x100) != 0 )
        {
          v6 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(a2 + 144);
          b_get_atk_pos( P(a2 + 132), P((u8*)(v6 + 72)), (f32)(mem<f32>(a2 + 204) + mem<f32>(v6 + 204)), mem<u16>(a2 + 42892));
          mem<f32>(a2 + 42600) = mem<f32>(v6 + 60) + mem<f32>(v6 + 84);
          mem<f32>(a2 + 42604) = mem<f32>(v6 + 64) + mem<f32>(v6 + 88);
          mem<f32>(a2 + 42608) = mem<f32>(v6 + 68) + mem<f32>(v6 + 92);
          b_seq_init(P(v5 + 16), P((gc<u8>(0x8032F7C4))), at<u32>(v5, 124));
          a1 = P((u8*)*v5);
          *v5 = (u8)a1 + 1;
        }
      }
      else
      {
        if ( mem<s16>(a2 + 232) != b_get_pl_fwmt(P(a2)) )
        {
          mem<u16>(a2 + 232) = P(b_get_pl_fwmt(P(a2)));
          mem<u16>(mem<u32>(a2 + 252) + 8) = P(mem<u16>(a2 + 232));
          mem<u16>(mem<u32>(a2 + 252) + 12) = -11;
          mem<u16>(mem<u32>(a2 + 252) + 14) = 1;
          set_chr_anim(P(mem<u32>(a2 + 252)));
        }
        mem<u16>(a2 + 6) = 0;
        mem<u32>(t) = reinterpret_cast<u32>(&player_task);
        return 0x80120000u;
      }
      return (s32)a1;
    case 2u:
      ++mem<u32>(a1 + 108);
      break;
    case 3u:
      ++mem<u32>(a1 + 108);
      while ( 1 )
      {
        a1 = P((u8*)b_seq(P(v5 + 16), P(t), at<u32>(v5, 116)));
        if ( !a1 )
          break;
        if ( mem<u16>(a1 + 2) == 49 )
        {
          if ( mem<u32>(a2 + 144) == mem<u32>(G<s32>(0x805ABDF8) + 1937832) && mem<u32>(G<s32>(0x805ABDF8) + 1937828) )
          {
            ++*v5;
          }
          else
          {
            b_seq_init(P(v5 + 16), P((gc<u8>(0x8032F864))), at<u32>(v5, 124));
            *v5 = 10;
          }
        }
      }
      return (s32)a1;
    case 4u:
      if ( mem<u32>(a2 + 144) == mem<u32>(G<s32>(0x805ABDF8) + 1937832) && mem<u32>(G<s32>(0x805ABDF8) + 1937828) )
      {
        a1 = P((u8*)g_pad[0].held);
        if ( (g_pad[0].trig & 0x100) != 0 )
        {
          b_seq_init(P(v5 + 16), P((gc<u8>(0x8032F8E4))), at<u32>(v5, 124));
          b_add_judgment_list(at<u32>(v5, 116), P(mem<u32>(a2 + 144)), 100, 0, P(v5 + 16), 100);
          a1 = P((u8*)*v5);
          *v5 = (u8)a1 - 1;
        }
      }
      else
      {
        a1 = P((u8*)b_seq_init(P(a1 + 16), P((gc<u8>(0x8032F864))), P(mem<u32>(a1 + 124))));
        *v5 = 10;
      }
      return (s32)a1;
    case 0xAu:
      ++mem<u32>(a1 + 108);
      while ( 1 )
      {
        a1 = P((u8*)b_seq(P(v5 + 16), P(t), at<u32>(v5, 116)));
        if ( !a1 )
          break;
        if ( mem<u16>(a1 + 2) == 49 )
          *v5 = 1;
      }
      return (s32)a1;
    default:
      return (s32)a1;
  }
  while ( 1 )
  {
    a1 = P((u8*)b_seq(P(v5 + 16), P(t), at<u32>(v5, 116)));
    if ( !a1 )
      break;
    if ( mem<u16>(a1 + 2) == 49 )
    {
      if ( mem<u32>(G<s32>(0x805ABDF8) + 1937828) )
      {
        b_seq_init(P(v5 + 16), P((gc<u8>(0x8032F8E4))), at<u32>(v5, 124));
        b_add_judgment_list(at<u32>(v5, 116), P(mem<u32>(a2 + 144)), 100, 0, P(v5 + 16), 100);
        a1 = P((u8*)*v5);
        *v5 = (u8)a1 + 1;
      }
      else
      {
        a1 = P((u8*)b_seq_init(P(v5 + 16), P((gc<u8>(0x8032F864))), at<u32>(v5, 124)));
        *v5 = 10;
      }
      return (s32)a1;
    }
  }
  return (s32)a1;
}

// 80141998 pl03_final_strike__FP7task_st
void pl03_final_strike(task_st* t) {
    u8* v2 = nullptr;
    s32 v3 = 0;

  v2 = P(&t->at<u8>(24));
  v3 = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(140);
  b_sub_weapon_motion_check(P((u8*)v3));
  if ( !mem<u16>(v3 + 238) )
    do_chr_anim(P(mem<u32>(v3 + 252)));
  b_pl03_final_strike(P(v2), P((u8*)v3), P(t));
  { b_pl_fs_sub_weapon(P((u8*)v3), P(t)); return; }
}

// 80141A24 b_pl03_act_trg_lv_check__Fi
s32 b_pl03_act_trg_lv_check(s32 a1) {
  if ( (G<s16>(0x804A327A) & 4) == 0 && a1 > 3000 )
    G<s16>(0x804A3288) |= 4u;
  if ( (G<s16>(0x804A327A) & 8) == 0 && a1 > 10000 )
  {
    G<s16>(0x804A3288) |= 8u;
    return (s32)&g_frameCount;
  }
  return a1;
}

// 80141A78 b_pl03_act_trg_lv_init__Fv
s32 b_pl03_act_trg_lv_init() {
  G<s16>(0x804A327A) = 3;
  return (s32)&g_frameCount;
}

// 80141A8C pl03_hyper_mode_status_set__FP11BTL_FIGHTER
s32 pl03_hyper_mode_status_set(u8* a1) {
    s32 v2 = 0;
    s32 result = 0;

  if ( mem<u16>(a1 + 6) != 13 )
    b_speed_reel_cheange_req();
  v2 = mem<u32>(a1 + 584);
  if ( v2 == 1 )
  {
    mem<u32>(a1 + 336) = P(150 * mem<u32>(a1 + 336) / 100);
    mem<u32>(a1 + 344) = P(150 * mem<u32>(a1 + 344) / 100);
    mem<u32>(a1 + 356) = P(150 * mem<u32>(a1 + 356) / 100);
    mem<u32>(a1 + 360) = P(125 * mem<u32>(a1 + 360) / 100);
    mem<u32>(a1 + 364) = P(125 * mem<u32>(a1 + 364) / 100);
    mem<u32>(a1 + 42828) = P(150 * mem<u32>(a1 + 42828) / 100);
    mem<u32>(a1 + 372) = 30;
    mem<u32>(a1 + 376) = 100;
    mem<u32>(a1 + 380) = 0;
    mem<u32>(a1 + 384) = 0;
    mem<u32>(a1 + 388) = 2;
    mem<u32>(a1 + 492) = 100;
    mem<u32>(a1 + 496) = 100;
    mem<u32>(a1 + 396) = 0;
    mem<u32>(a1 + 400) = 0;
    mem<u32>(a1 + 404) = 0;
    mem<u32>(a1 + 408) = 0;
    mem<u32>(a1 + 416) = 2;
    mem<u32>(a1 + 420) = 2;
    mem<u32>(a1 + 424) = 2;
    mem<u32>(a1 + 428) = 2;
    mem<u32>(a1 + 432) = 1;
    mem<u32>(a1 + 436) = 1;
    mem<u32>(a1 + 440) = 1;
    mem<u32>(a1 + 444) = 10;
    mem<u32>(a1 + 448) = 10;
    mem<u32>(a1 + 452) = 10;
    mem<u32>(a1 + 456) = 10;
    mem<u32>(a1 + 460) = 10;
    mem<u32>(a1 + 464) = 10;
    mem<u32>(a1 + 468) = 10;
    mem<u32>(a1 + 472) = 10;
    mem<u32>(a1 + 476) = 10;
    mem<u32>(a1 + 480) = 10;
    mem<u32>(a1 + 484) = 10;
    mem<u32>(a1 + 488) = 10;
    mem<u16>(a1 + 42784) = 11;
  }
  else if ( !v2 )
  {
    btl_pl_le_reset(P(a1));
    mem<u32>(a1 + 42828) = P(mem<u32>(a1 + 42832));
    mem<u16>(a1 + 42784) = 3;
  }
  if ( mem<s32>(a1 + 344) > 9999 )
    mem<u32>(a1 + 344) = 9999;
  result = mem<u32>(a1 + 344);
  if ( mem<u32>(a1 + 336) > result )
    mem<u32>(a1 + 336) = P(result);
  return result;
}

// 80141C74 p03_disp_task__FP7task_st
void p03_disp_task(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    u32 v6 = 0;
    s32 result = 0;
    u64 v8 = 0;

  v2 = t->at<u32>(12);
  v3 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(v2 + 140);
  v4 = mem<u32>(v3 + 16);
  v5 = mem<u32>(v3 + 24);
  v6 = mem<u32>(v3 + 32);
  if ( b_disp_task_kill_check(P((u8*)v3)) )
    return kill_task(P(t));
  result = b_obj_disp_check(P((u8*)v3));
  if ( result )
  {
    result = mem<u32>(v3 + 584) ? btl_normal_disp(P((u8*)v3), "b_p0b", "b_p03_o", "b_p03_s") : btl_normal_disp(P((u8*)v3), "b_p03", "b_p03_o", "b_p03_s");
    if ( mem<u32>(v3 + 52) )
    {
      mul_matrix( P((u8*)(v3 + 156)), P((u8*)(mem<u32>(v3 + 252) + 48 * mem<s16>(v2 + 168) + 792)), P(&t->at<u8>(152)));
      v8 = name2id(P(mem<u32>(gc<u8>(0x80354C58) + 4 * (4 * mem<s16>(v2 + 166)))));
      disp_eob_extra( P(&t->at<u8>(152)), P((u8*)(mem<u32>(v2 + 156) + 3864)), v8, v6, v4, v5, P((u8*)(v3 + 48)));
    }
  }
  if ( mem<u32>(v2 + 152) != 2 )
  {
    result = b_obj_disp_check(P((u8*)v3));
    mem<u32>(v2 + 152) = P(result && mem<u32>(v3 + 52));
  }
  return;
}

// 80141DD0 p03_view_task__FP7task_st
void p03_view_task(task_st* t) {
    s32 v2 = 0;
    u64 v3 = 0;
    s32 v4 = 0;
    u32* v5 = nullptr;
    u64 v6 = 0;
    char* v7 = nullptr;
    u64 v8 = 0;
    s32 v9 = 0;
    u64 v10 = 0;
    u64 v11 = 0;
    u64 v12 = 0;
    u32* v13 = nullptr;
    u32* v14 = nullptr;
    u32* v15 = nullptr;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = (s8)mem<u8>(a1 + 24);
  if ( v2 == 1 )
  {
    a1 = P(mem<u32>(a1 + 260));
    if ( mem<u32>(a1) )
    {
      if ( mem<u32>(a1) == 2 )
      {
        t->at<u32>(240) = 2;
        ++t->at<u8>(24);
      }
      else
      {
        t->at<u32>(240) = 1;
        do_chr_anim(P(t->at<u32>(228)));
        if ( t->at<u32>(256) )
          v10 = name2id("b_p0b");
        else
          v10 = name2id("b_p03");
        disp_eob_extra( P(t->at<u32>(252)), P((u8*)(t->at<u32>(228) + 3864)), v10, 0xFFFFFFFF, -17, 13, nullptr);
        v11 = name2id("b_p03_o");
        disp_eob_extra( P(t->at<u32>(252)), P((u8*)(t->at<u32>(228) + 3864)), v11, 0xFFFFFFFF, -17, 12, nullptr);
        mul_matrix( P(t->at<u32>(252)), P((u8*)(t->at<u32>(228) + 48 * t->at<s16>(248) + 792)), P(&t->at<u8>(264)));
        v12 = name2id(P(mem<u32>(gc<u8>(0x80354C58) + 4 * (4 * t->at<s16>(246)))));
        return disp_eob_extra( P(&t->at<u8>(264)), P((u8*)(t->at<u32>(232) + 3864)), v12, 0xFFFFFFFF, -17, 13, nullptr);
      }
    }
  }
  else if ( v2 >= 1 )
  {
    if ( v2 < 3 )
    {
      v13 = P(mem<u32>(a1 + 228));
      mem<u32>(v13 + (1)) = 0;
      mem<u32>(v13) = 0;
      v14 = P(mem<u32>(a1 + 232));
      mem<u32>(v14 + (1)) = 0;
      mem<u32>(v14) = 0;
      if ( mem<u32>(gc<u8>(0x80354C58) + 4 * (4 * mem<s16>(a1 + 246) + 2)) )
      {
        v15 = P(mem<u32>(a1 + 236));
        mem<u32>(v15 + (1)) = 0;
        mem<u32>(v15) = 0;
      }
      mem<u32>(t->at<u32>(260)) = 3;
      return kill_task(P(t));
    }
  }
  else if ( v2 >= 0 )
  {
    v3 = name2id("b_p03");
    t->at<u32>(228) = P(alloc_chr_info(v3));
    v4 = 44 * G<s16>(0x804A2FDC);
    t->at<u32>(88) = P(t->at<u32>(228));
    t->at<u32>(52) = P(t->at<u32>(252));
    t->at<u16>(224) = 3;
    v5 = P((u32*)((char*)(gc<u8>(0x8034550C)) + v4));
    t->at<u16>(226) = P(mem<u32>((char*)(gc<u8>(0x8034550C)) + v4));
    mem<u16>(t->at<u32>(228) + 8) = 0;
    mem<u16>(t->at<u32>(228) + 12) = 0;
    mem<u16>(t->at<u32>(228) + 14) = 1;
    set_chr_anim(P(t->at<u32>(228)));
    t->at<u16>(246) = P(mem<u32>(v5) - 18);
    v6 = name2id(P(mem<u32>(gc<u8>(0x80354C58) + 4 * (4 * t->at<s16>(246)))));
    t->at<u32>(232) = P(alloc_chr_info(v6));
    t->at<u16>(248) = 11;
    mem<u16>(t->at<u32>(232) + 8) = 0;
    mem<u16>(t->at<u32>(232) + 12) = 0;
    mem<u16>(t->at<u32>(232) + 14) = 1;
    set_chr_anim(P(t->at<u32>(232)));
    v7 = P(mem<u32>(gc<u8>(0x80354C58) + 4 * (4 * t->at<s16>(246) + 2)));
    if ( v7 )
    {
      v8 = name2id(P(v7));
      t->at<u32>(236) = P(alloc_chr_info(v8));
      mem<u16>(t->at<u32>(236) + 8) = 0;
      mem<u16>(t->at<u32>(236) + 12) = 0;
      mem<u16>(t->at<u32>(236) + 14) = 0;
      set_chr_anim(P(t->at<u32>(236)));
      t->at<u32>(92) = P(t->at<u32>(236));
    }
    t->at<u32>(240) = 0;
    v9 = shiword(P(mem<u32>(gc<u8>(0x80354C58) + 4 * (4 * t->at<s16>(246) + 3))));
    if ( (v9 & 0x8000u) == 0 )
      make_efc( v9, P(t->at<u32>(252)), P(&t->at<u8>(240)), P(&t->at<u8>(40)), 0, 0.0f, 0.0f, 0.0f, 1.0f);
    ++t->at<u8>(24);
  }
  return;
}

// 80142150 sub_80142150
s32 sub_80142150(s32 a1, s32 a2, s32 a3) {
    u32* result = nullptr;

  result = P((u32*)b_make_task(p03_view_task, nullptr, 0x242A0200u));
  mem<u32>(result + (63)) = P(a1);
  mem<u32>(result + (65)) = P(a2);
  mem<u32>(result + (64)) = P(a3);
  return P(result);
}

// 801421B8 sub_801421B8
s32 sub_801421B8(s32 result) {
    u32* v1 = nullptr;
    u32* v2 = nullptr;

  v1 = P(mem<u32>(result + 156));
  mem<u32>(v1 + (1)) = 0;
  mem<u32>(v1) = 0;
  if ( mem<u32>(gc<u8>(0x80354C58) + 4 * (4 * mem<s16>(result + 166) + 2)) )
  {
    v2 = P(mem<u32>(result + 160));
    mem<u32>(v2 + (1)) = 0;
    mem<u32>(v2) = 0;
  }
  mem<u32>(result + 152) = 2;
  return result;
}

// 80142200 pl03_chr_alloc__FP7task_st
void pl03_chr_alloc(task_st* t) {
    s32 v1 = 0;
    u64 v2 = 0;

  v1 = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(140);
  v2 = name2id("b_p03");
  mem<u32>(v1 + 252) = P(alloc_chr_info(v2));
  mem<u32>(v1 + 42648) = P(mem<u32>(v1 + 252));
  mem<u16>(v1 + 42840) = P(mem<u32>((u32)((gc<u8>(0x80345508))) + 4 * (11 * mem<u32>(v1 + 508) + 2)));
  mem<u16>(v1 + 42842) = P(mem<u16>(v1 + 512));
  mem<u16>(v1 + 42844) = P(mem<u16>(v1 + 514));
  mem<u16>(v1 + 42848) = 165;
  mem<u16>(v1 + 42850) = 50;
  mem<u16>(v1 + 42852) = 50;
  mem<u32>(v1 + 42888) = 1;
  return;
}

// 801422A0 sub_801422A0
s32 sub_801422A0(s32 a1) {
    u32* result = nullptr;

  result = P(mem<u32>(G<s32>(0x805ABDF8) + 43896 * mem<u32>(a1 + 140) + 252));
  mem<u32>(result + (1)) = 0;
  mem<u32>(result) = 0;
  return P(result);
}

// 801422CC pl03_task_init__FP7task_st
void pl03_task_init(task_st* t) {
    s32 v2 = 0;
    u64 v3 = 0;
    s16 pl_fwmt__FP11BTL_FIGHTER = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    u64 v8 = 0;
    char* v9 = nullptr;
    u64 v10 = 0;
    s32 v11 = 0;

  v2 = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(140);
  v3 = name2id("b_p03");
  mem<u32>(v2 + 252) = P(alloc_chr_info(v3));
  mem<u32>(v2 + 42648) = P(mem<u32>(v2 + 252));
  mem<u16>(v2 + 42840) = P(mem<u32>((u32)((gc<u8>(0x80345508))) + 4 * (11 * mem<u32>(v2 + 508) + 2)));
  mem<u16>(v2 + 42842) = P(mem<u16>(v2 + 512));
  mem<u16>(v2 + 42844) = P(mem<u16>(v2 + 514));
  mem<u16>(v2 + 42848) = 165;
  mem<u16>(v2 + 42850) = 50;
  mem<u16>(v2 + 42852) = 50;
  mem<u32>(v2 + 42888) = 1;
  pl_fwmt__FP11BTL_FIGHTER = b_get_pl_fwmt(P((u8*)v2));
  mem<u16>(v2 + 234) = P(pl_fwmt__FP11BTL_FIGHTER);
  mem<u16>(v2 + 232) = P(pl_fwmt__FP11BTL_FIGHTER);
  mem<u16>(mem<u32>(v2 + 252) + 8) = P(mem<u16>(v2 + 232));
  mem<u16>(mem<u32>(v2 + 252) + 12) = 0;
  mem<u16>(mem<u32>(v2 + 252) + 14) = 1;
  set_chr_anim(P(mem<u32>(v2 + 252)));
  v5 = G<s32>(0x805ABDF8);
  v6 = t->at<u32>(140);
  t->at<u16>(166) = P(mem<u32>((u32)((gc<u8>(0x80345508))) + 4 * (11 * mem<u32>(v2 + 508) + 1)) - 18);
  v7 = v5 + 43896 * v6;
  v8 = name2id(P(mem<u32>(gc<u8>(0x80354C58) + 4 * (4 * t->at<s16>(166)))));
  t->at<u32>(156) = P(alloc_chr_info(v8));
  t->at<u16>(164) = 0;
  t->at<u16>(168) = 11;
  mem<u16>(t->at<u32>(156) + 8) = P(t->at<u16>(164));
  mem<u16>(t->at<u32>(156) + 12) = 0;
  mem<u16>(t->at<u32>(156) + 14) = 1;
  set_chr_anim(P(t->at<u32>(156)));
  v9 = P(mem<u32>(gc<u8>(0x80354C58) + 4 * (4 * t->at<s16>(166) + 2)));
  if ( v9 )
  {
    v10 = name2id(P(v9));
    t->at<u32>(160) = P(alloc_chr_info(v10));
    mem<u16>(t->at<u32>(160) + 8) = 0;
    mem<u16>(t->at<u32>(160) + 12) = 0;
    mem<u16>(t->at<u32>(160) + 14) = 0;
    set_chr_anim(P(t->at<u32>(160)));
    mem<u32>(v7 + 42652) = P(t->at<u32>(160));
  }
  t->at<u32>(152) = 1;
  v11 = shiword(P(mem<u32>(gc<u8>(0x80354C58) + 4 * (4 * t->at<s16>(166) + 3))));
  if ( (v11 & 0x8000u) == 0 )
    make_efc(v11, P(v7 + 156), P(&t->at<u8>(152)), P(v7 + 42600), 0, 0.0f, 0.0f, 0.0f, 1.0f);
  mem<u32>(v2 + 52) = 1;
  b_make_task(p03_disp_task, P(t), 0x24270200u);
  mem<u16>(v2 + 6) = 0;
  mem<u32>(t) = reinterpret_cast<u32>(&player_task);
  return;
}

// 8014252C p04_bun_task__FP7task_st
void p04_bun_task(task_st* t) {
    u8* v2 = nullptr;
    s8 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    f64 v7 = 0;
    u64 v8 = 0;
    u64 v9 = 0;
    u64 v10 = 0;
    u8* v11 = nullptr;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    u64 v16 = 0;
    f64 v19 = 0;
    u32 a1 = reinterpret_cast<u32>(t);

  v2 = P(a1 + 24);
  v3 = mem<u8>(a1 + 24);
  v4 = mem<u32>(a1 + 12);
  v5 = v4 + 24;
  v6 = G<s32>(0x805ABDF8) + 43896 * mem<s16>(a1 + 266);
  if ( v3 == 1 )
  {
    if ( mem<s16>(v4 + 180) == -1 )
    {
      mem<u32>(a1 + 248) = 2;
      mem<u32>(a1 + 252) = 2;
      a1 = P((u32)*v2);
      *v2 = (u8)a1 + 1;
    }
    else
    {
      v19 = mem<s16>(a1 + 264) ^ 0x80000000;
      v7 = (f32)(mem<f32>(v4 + 184) * (f32)((f64)(s32)(mem<s16>(a1 + 264))));
      unit_matrix(P(a1 + 268));
      scale_matrix( (f32)(mem<f32>(v6 + 216) * (f32)(mem<f32>(v6 + 208) * mem<f32>(v6 + 212))), (f32)(mem<f32>(v6 + 220) * (f32)(mem<f32>(v6 + 208) * mem<f32>(v6 + 212))), (f32)(mem<f32>(v6 + 224) * (f32)(mem<f32>(v6 + 208) * mem<f32>(v6 + 212))), P(v2 + 244));
      rot_y_matrix(0x8000, P(v2 + 244));
      rot_x_matrix(mem<u16>(v6 + 148), P(v2 + 244));
      rot_y_matrix(mem<u16>(v6 + 150) + mem<u16>(v6 + 152), P(v2 + 244));
      trans_matrix( (f32)(mem<f32>(v6 + 72) + mem<f32>(v6 + 120)), (f32)(mem<f32>(v6 + 76) + mem<f32>(v6 + 124)), (f32)((f32)v7 + (f32)(mem<f32>(v6 + 80) + mem<f32>(v6 + 128))), P(v2 + 244));
      v8 = name2id("b_p04");
      disp_eob_extra( P(v2 + 244), P((u8*)(mem<u32>(v6 + 252) + 3864)), v8, P(mem<u32>(v6 + 32)), 17, 13, nullptr);
      v9 = name2id("b_p04_o");
      disp_eob_extra( P(v2 + 244), P((u8*)(mem<u32>(v6 + 252) + 3864)), v9, P(mem<u32>(v6 + 40)), 17, 12, nullptr);
      v10 = name2id("b_p04_f0");
      disp_eob_extra( P(v2 + 244), P((u8*)(mem<u32>(v6 + 252) + 3864)), v10, P(mem<u32>(v6 + 32)), 17, 13, nullptr);
      v11 = P(v2);
      v12 = v5;
      v13 = v5;
      v14 = 0;
      v15 = 0;
      do
      {
        mul_matrix( P(v2 + 244), P((u8*)(mem<u32>(v6 + 252) + 48 * mem<s16>(v12 + 148) + 792)), P(v11 + 292));
        v16 = name2id(P(((gc<u8>(0x80354CF8) + 4 * (5 * at<s16>(v2, 234))))[v15]));
        disp_eob_extra( P(v11 + 292), P((u8*)(mem<u32>(v13 + 136) + 3864)), v16, P(mem<u32>(v6 + 32)), 17, 13, nullptr);
        ++v14;
        v12 += 2;
        ++v15;
        v13 += 4;
        v11 += 48;
      }
      while ( v14 < 2 );
    }
  }
  else if ( v3 >= 1 )
  {
    if ( v3 < 3 )
      kill_task(P(a1));
  }
  else if ( v3 >= 0 )
  {
    *v2 = v3 + 1;
  }
  return;
}

// 801427D4 pl04_waza150__FP7task_st
void pl04_waza150(task_st* t) {
    s32 v2 = 0;
    f64 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    f64 v6 = 0;
    s32 v7 = 0;
    s32 task__FPFP7task_st_vP7task_stUl = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s16* v13 = nullptr;
    f64 v15 = 0;
    f64 v16 = 0;

  v2 = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(140);
  if ( !mem<u16>(v2 + 238) )
    do_chr_anim(P(mem<u32>(v2 + 252)));
  if ( t->at<u8>(24) == 1 )
  {
    ++t->at<u32>(132);
    while ( 1 )
    {
      v13 = P((s16*)b_seq(P(&t->at<u8>(40)), P(t), P(t->at<u32>(140))));
      if ( !v13 )
        break;
      v11 = mem<s16>(v13 + (1));
      if ( v11 == 49 )
      {
        --mem<u32>(G<s32>(0x805ABDF8) + 1921636);
        break;
      }
      if ( v11 == 71 )
      {
        v12 = mem<s16>(v13 + (2));
        if ( v12 == 1 )
        {
          t->at<u16>(178) = 0;
          v16 = mem<s16>(v13 + (3)) ^ 0x80000000;
          t->at<f32>(184) = (f64)(s32)(mem<s16>(v13 + (3)));
        }
        else if ( v12 >= 1 )
        {
          if ( v12 < 3 )
            t->at<u16>(180) = -1;
        }
        else if ( v12 >= 0 )
        {
          t->at<u16>(178) = 1;
          v15 = mem<s16>(v13 + (3)) ^ 0x80000000;
          t->at<f32>(188) = (f32)((f64)(s32)(mem<s16>(v13 + (3)))) / (f32)((f64)(s32)(mem<s16>(v13 + (4))));
        }
      }
    }
    if ( t->at<u16>(178) == 1 )
    {
      v3 = t->at<f32>(184);
      t->at<f32>(184) = t->at<f32>(184) + t->at<f32>(188);
    }
  }
  else if ( !t->at<u8>(24) )
  {
    v4 = 0;
    v5 = 0;
    while ( v4 < mem<u32>(G<s32>(0x805ABDF8) + 614720) )
    {
      b_add_judgment_list( P(t->at<u32>(140)), P(mem<u32>(G<s32>(0x805ABDF8) + v5 + 614724)), mem<s16>(v2 + 8), mem<s16>(v2 + 10), P(&t->at<u8>(40)), 100);
      v5 += 4;
      ++v4;
    }
    t->at<u16>(180) = 0;
    v6 = 0.0f;
    t->at<u16>(178) = 0;
    t->at<f32>(184) = v6;
    v7 = t->at<u32>(140);
    task__FPFP7task_st_vP7task_stUl = b_make_task( p04_bun_task, P(t), 0x242A0200u);
    mem<u16>(task__FPFP7task_st_vP7task_stUl + 264) = 1;
    mem<u16>(task__FPFP7task_st_vP7task_stUl + 266) = P(v7);
    v9 = t->at<u32>(140);
    v10 = b_make_task(p04_bun_task, P(t), 0x242A0200u);
    mem<u16>(v10 + 264) = -1;
    mem<u16>(v10 + 266) = P(v9);
    ++t->at<u8>(24);
  }
  return;
}

// 80142A40 b_pl04_final_strike__FP11B_PL04_WORKP11BTL_FIGHTERP7task_st
s32 b_pl04_final_strike(u8* a1, u8* a2, task_st* t) {
    u8* v5 = nullptr;
    s32 v6 = 0;

  v5 = P(a1);
  switch ( *a1 )
  {
    case 0u:
      ++*a1;
      goto LABEL_3;
    case 1u:
LABEL_3:
      mem<u32>(a2 + 144) = P(mem<u32>(G<s32>(0x805ABDF8) + 1937832));
      if ( mem<u32>(G<s32>(0x805ABDF8) + 1937828) )
      {
        a1 = P((u8*)g_pad[0].held);
        if ( (g_pad[0].trig & 0x100) != 0 )
        {
          v6 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(a2 + 144);
          b_get_atk_pos( P(a2 + 132), P((u8*)(v6 + 72)), (f32)(mem<f32>(a2 + 204) + mem<f32>(v6 + 204)), mem<u16>(a2 + 42892));
          mem<f32>(a2 + 42600) = mem<f32>(v6 + 60) + mem<f32>(v6 + 84);
          mem<f32>(a2 + 42604) = mem<f32>(v6 + 64) + mem<f32>(v6 + 88);
          mem<f32>(a2 + 42608) = mem<f32>(v6 + 68) + mem<f32>(v6 + 92);
          b_seq_init(P(v5 + 16), P((gc<u8>(0x80330E14))), at<u32>(v5, 124));
          a1 = P((u8*)*v5);
          *v5 = (u8)a1 + 1;
        }
      }
      else
      {
        if ( mem<s16>(a2 + 232) != b_get_pl_fwmt(P(a2)) )
        {
          mem<u16>(a2 + 232) = P(b_get_pl_fwmt(P(a2)));
          mem<u16>(mem<u32>(a2 + 252) + 8) = P(mem<u16>(a2 + 232));
          mem<u16>(mem<u32>(a2 + 252) + 12) = -11;
          mem<u16>(mem<u32>(a2 + 252) + 14) = 1;
          set_chr_anim(P(mem<u32>(a2 + 252)));
        }
        mem<u16>(a2 + 6) = 0;
        mem<u32>(t) = reinterpret_cast<u32>(&player_task);
        return 0x80120000u;
      }
      return (s32)a1;
    case 2u:
      ++mem<u32>(a1 + 108);
      break;
    case 3u:
      ++mem<u32>(a1 + 108);
      while ( 1 )
      {
        a1 = P((u8*)b_seq(P(v5 + 16), P(t), at<u32>(v5, 116)));
        if ( !a1 )
          break;
        if ( mem<u16>(a1 + 2) == 49 )
        {
          if ( mem<u32>(a2 + 144) == mem<u32>(G<s32>(0x805ABDF8) + 1937832) && mem<u32>(G<s32>(0x805ABDF8) + 1937828) )
          {
            ++*v5;
          }
          else
          {
            b_seq_init(P(v5 + 16), P((gc<u8>(0x80330EA4))), at<u32>(v5, 124));
            *v5 = 10;
          }
        }
      }
      return (s32)a1;
    case 4u:
      if ( mem<u32>(a2 + 144) == mem<u32>(G<s32>(0x805ABDF8) + 1937832) && mem<u32>(G<s32>(0x805ABDF8) + 1937828) )
      {
        a1 = P((u8*)g_pad[0].held);
        if ( (g_pad[0].trig & 0x100) != 0 )
        {
          b_seq_init(P(v5 + 16), P((gc<u8>(0x80330F24))), at<u32>(v5, 124));
          b_add_judgment_list(at<u32>(v5, 116), P(mem<u32>(a2 + 144)), 101, 0, P(v5 + 16), 100);
          a1 = P((u8*)*v5);
          *v5 = (u8)a1 - 1;
        }
      }
      else
      {
        a1 = P((u8*)b_seq_init(P(a1 + 16), P((gc<u8>(0x80330EA4))), P(mem<u32>(a1 + 124))));
        *v5 = 10;
      }
      return (s32)a1;
    case 0xAu:
      ++mem<u32>(a1 + 108);
      while ( 1 )
      {
        a1 = P((u8*)b_seq(P(v5 + 16), P(t), at<u32>(v5, 116)));
        if ( !a1 )
          break;
        if ( mem<u16>(a1 + 2) == 49 )
          *v5 = 1;
      }
      return (s32)a1;
    default:
      return (s32)a1;
  }
  while ( 1 )
  {
    a1 = P((u8*)b_seq(P(v5 + 16), P(t), at<u32>(v5, 116)));
    if ( !a1 )
      break;
    if ( mem<u16>(a1 + 2) == 49 )
    {
      if ( mem<u32>(G<s32>(0x805ABDF8) + 1937828) )
      {
        b_seq_init(P(v5 + 16), P((gc<u8>(0x80330F24))), at<u32>(v5, 124));
        b_add_judgment_list(at<u32>(v5, 116), P(mem<u32>(a2 + 144)), 101, 0, P(v5 + 16), 100);
        a1 = P((u8*)*v5);
        *v5 = (u8)a1 + 1;
      }
      else
      {
        a1 = P((u8*)b_seq_init(P(v5 + 16), P((gc<u8>(0x80330EA4))), at<u32>(v5, 124)));
        *v5 = 10;
      }
      return (s32)a1;
    }
  }
  return (s32)a1;
}

// 80142DE0 pl04_final_strike__FP7task_st
void pl04_final_strike(task_st* t) {
    u8* v2 = nullptr;
    s32 v3 = 0;

  v2 = P(&t->at<u8>(24));
  v3 = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(140);
  b_sub_weapon_motion_check(P((u8*)v3));
  if ( !mem<u16>(v3 + 238) )
    do_chr_anim(P(mem<u32>(v3 + 252)));
  b_pl04_final_strike(P(v2), P((u8*)v3), P(t));
  { b_pl_fs_sub_weapon(P((u8*)v3), P(t)); return; }
}

// 80142E6C b_pl04_act_trg_lv_check__Fi
s32 b_pl04_act_trg_lv_check(s32 a1) {
  if ( (G<s16>(0x804A327C) & 2) == 0 && a1 >= 20 )
    G<s16>(0x804A328A) |= 2u;
  if ( (G<s16>(0x804A327C) & 4) == 0 && a1 >= 30 )
  {
    G<s16>(0x804A328A) |= 4u;
    return (s32)&g_frameCount;
  }
  return a1;
}

// 80142EC0 b_pl04_act_trg_lv_init__Fv
s32 b_pl04_act_trg_lv_init() {
  G<s16>(0x804A327C) = 1;
  return (s32)&g_frameCount;
}

// 80142ED4 pl04_hyper_mode_status_set__FP11BTL_FIGHTER
s32 pl04_hyper_mode_status_set(u8* a1) {
    s32 v2 = 0;
    s32 result = 0;

  if ( mem<u16>(a1 + 6) != 13 )
    b_speed_reel_cheange_req();
  v2 = mem<u32>(a1 + 584);
  if ( v2 == 1 )
  {
    mem<u32>(a1 + 336) = P(150 * mem<u32>(a1 + 336) / 100);
    mem<u32>(a1 + 344) = P(150 * mem<u32>(a1 + 344) / 100);
    mem<u32>(a1 + 356) = P(120 * mem<u32>(a1 + 356) / 100);
    mem<u32>(a1 + 368) = P(300 * mem<u32>(a1 + 368) / 100);
    mem<u32>(a1 + 372) = 100;
    mem<u32>(a1 + 376) = 100;
    mem<u32>(a1 + 380) = 25;
    mem<u32>(a1 + 384) = 25;
    mem<u32>(a1 + 388) = 16;
    mem<u32>(a1 + 492) = 0;
    mem<u32>(a1 + 496) = 0;
    mem<u32>(a1 + 396) = 0;
    mem<u32>(a1 + 400) = 0;
    mem<u32>(a1 + 404) = 0;
    mem<u32>(a1 + 408) = 0;
    mem<u32>(a1 + 416) = 2;
    mem<u32>(a1 + 420) = 2;
    mem<u32>(a1 + 424) = 2;
    mem<u32>(a1 + 428) = 2;
    mem<u32>(a1 + 432) = 2;
    mem<u32>(a1 + 436) = 3;
    mem<u32>(a1 + 440) = 2;
    mem<u32>(a1 + 444) = 10;
    mem<u32>(a1 + 448) = 10;
    mem<u32>(a1 + 452) = 10;
    mem<u32>(a1 + 456) = 10;
    mem<u32>(a1 + 460) = 10;
    mem<u32>(a1 + 464) = 10;
    mem<u32>(a1 + 468) = 10;
    mem<u32>(a1 + 472) = 10;
    mem<u32>(a1 + 476) = 10;
    mem<u32>(a1 + 480) = 10;
    mem<u32>(a1 + 484) = 10;
    mem<u32>(a1 + 488) = 10;
    mem<u16>(a1 + 42784) = 12;
  }
  else if ( !v2 )
  {
    btl_pl_le_reset(P(a1));
    mem<u32>(a1 + 42828) = P(mem<u32>(a1 + 42832));
    mem<u16>(a1 + 42784) = 4;
  }
  if ( mem<s32>(a1 + 344) > 9999 )
    mem<u32>(a1 + 344) = 9999;
  result = mem<u32>(a1 + 344);
  if ( mem<u32>(a1 + 336) > result )
    mem<u32>(a1 + 336) = P(result);
  return result;
}

// 80143090 p04_disp_task__FP7task_st
void p04_disp_task(task_st* t) {
    u8* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    u32 v8 = 0;
    s32 result = 0;
    u64 v10 = 0;
    u8* v11 = nullptr;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s16* v15 = nullptr;
    s32 v16 = 0;
    u64 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    s16* v20 = nullptr;

  v2 = P(&t->at<u8>(24));
  v3 = t->at<u32>(12);
  v4 = v3 + 24;
  v5 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(v3 + 140);
  v6 = mem<u32>(v5 + 16);
  v7 = mem<u32>(v5 + 24);
  v8 = mem<u32>(v5 + 32);
  if ( b_disp_task_kill_check(P((u8*)v5)) )
    return kill_task(P(t));
  result = b_obj_disp_check(P((u8*)v5));
  if ( result )
  {
    if ( b_lod_check(P((u8*)v5)) )
      btl_normal_disp(P((u8*)v5), "b_p04", "b_p04_o", "b_p04_s");
    else
      btl_normal_disp(P((u8*)v5), "b_p04s", "b_p04s_o", "b_p04_s");
    v10 = name2id("b_p04_f0");
    disp_eob_extra( P((u8*)(v5 + 156)), P((u8*)(mem<u32>(v5 + 252) + 3864)), v10, v8, v6, v7, P((u8*)(v5 + 48)));
    if ( mem<u32>(v5 + 52) )
    {
      v11 = P(v2);
      v12 = v4;
      v13 = v4;
      v14 = 0;
      v15 = P((s16*)(gc<u8>(0x805AB948)));
      v16 = 0;
      do
      {
        result = mem<u32>(v5 + 52);
        if ( (result & mem<s16>(v15)) == 0 )
        {
          mul_matrix( P((u8*)(v5 + 156)), P((u8*)(mem<u32>(v5 + 252) + 48 * mem<s16>(v12 + 148) + 792)), P(v11 + 128));
          v17 = name2id(P(((gc<u8>(0x80354CF8) + 4 * (5 * mem<s16>(v4 + 146))))[v16]));
          disp_eob_extra( P(v11 + 128), P((u8*)(mem<u32>(v13 + 136) + 3864)), v17, v8, v6, v7, P((u8*)(v5 + 48)));
        }
        ++v14;
        v11 += 48;
        v12 += 2;
        ++v16;
        v13 += 4;
        ++v15;
      }
      while ( v14 < 2 );
    }
  }
  v18 = 0;
  v19 = v4;
  v20 = P((s16*)(gc<u8>(0x805AB948)));
  do
  {
    if ( mem<u32>(v19 + 128) != 2 )
    {
      result = b_obj_disp_check(P((u8*)v5));
      mem<u32>(v19 + 128) = P(result && (result = mem<u32>(v5 + 52), (result & mem<s16>(v20)) != 0));
    }
    ++v18;
    ++v20;
    v19 += 4;
  }
  while ( v18 < 2 );
  return;
}

// 801432A0 p04_view_task__FP7task_st
void p04_view_task(task_st* t) {
    u8* v1 = nullptr;
    s32 v2 = 0;
    u64 v3 = 0;
    s32 v4 = 0;
    u32* v5 = nullptr;
    u64 v6 = 0;
    u64 v7 = 0;
    s32 v8 = 0;
    u8* v9 = nullptr;
    s32 v10 = 0;
    s32 v11 = 0;
    char* v12 = nullptr;
    u64 v13 = 0;
    s32 v14 = 0;
    u64 v15 = 0;
    u64 v16 = 0;
    u64 v17 = 0;
    u32* v18 = nullptr;
    u32* v19 = nullptr;
    u32* v20 = nullptr;
    u32* v21 = nullptr;
    u32* v22 = nullptr;
    u32 a1 = reinterpret_cast<u32>(t);

  v1 = P(a1 + 24);
  v2 = (s8)mem<u8>(a1 + 24);
  if ( v2 == 1 )
  {
    a1 = P(mem<u32>(a1 + 272));
    if ( mem<u32>(a1) )
    {
      if ( mem<u32>(a1) == 2 )
      {
        at<u32>(v1, 224) = 2;
        at<u32>(v1, 228) = 2;
        a1 = P((u32)*v1);
        *v1 = (u8)a1 + 1;
      }
      else
      {
        at<u32>(v1, 224) = 1;
        at<u32>(v1, 228) = 1;
        do_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v1) + 204)));
        v15 = name2id("b_p04");
        disp_eob_extra( P(mem<u32>(reinterpret_cast<u8*>(v1) + 240)), P((u8*)(at<u32>(v1, 204) + 3864)), v15, 0xFFFFFFFF, -17, 13, nullptr);
        v16 = name2id("b_p04_o");
        disp_eob_extra( P(mem<u32>(reinterpret_cast<u8*>(v1) + 240)), P((u8*)(at<u32>(v1, 204) + 3864)), v16, 0xFFFFFFFF, -17, 12, nullptr);
        v17 = name2id("b_p04_f0");
        return disp_eob_extra( P(mem<u32>(reinterpret_cast<u8*>(v1) + 240)), P((u8*)(at<u32>(v1, 204) + 3864)), v17, 0xFFFFFFFF, -17, 13, nullptr);
      }
    }
  }
  else if ( v2 >= 1 )
  {
    if ( v2 < 3 )
    {
      v18 = P(mem<u32>(a1 + 228));
      mem<u32>(v18 + (1)) = 0;
      mem<u32>(v18) = 0;
      v19 = P(mem<u32>(a1 + 236));
      mem<u32>(v19 + (1)) = 0;
      mem<u32>(v19) = 0;
      v20 = P(mem<u32>(a1 + 240));
      mem<u32>(v20 + (1)) = 0;
      mem<u32>(v20) = 0;
      if ( mem<u32>(gc<u8>(0x80354CF8) + 4 * (5 * mem<s16>(a1 + 258) + 2)) )
      {
        v21 = P(mem<u32>(a1 + 92));
        mem<u32>(v21 + (1)) = 0;
        mem<u32>(v21) = 0;
      }
      if ( mem<u32>(gc<u8>(0x80354CF8) + 4 * (5 * mem<s16>(a1 + 258) + 3)) )
      {
        v22 = P(mem<u32>(a1 + 96));
        mem<u32>(v22 + (1)) = 0;
        mem<u32>(v22) = 0;
      }
      mem<u32>(mem<u32>(a1 + 272)) = 3;
      return kill_task(P(a1));
    }
  }
  else if ( v2 >= 0 )
  {
    v3 = name2id("b_p04");
    at<u32>(v1, 204) = P(alloc_chr_info(v3));
    v4 = 44 * G<s16>(0x804A30B0);
    at<u32>(v1, 64) = P(at<u32>(v1, 204));
    at<u32>(v1, 28) = P(at<u32>(v1, 240));
    at<u16>(v1, 200) = 4;
    v5 = P((u32*)((char*)(gc<u8>(0x8034550C)) + v4));
    at<u16>(v1, 202) = P(mem<u32>((char*)(gc<u8>(0x8034550C)) + v4));
    mem<u16>(at<u32>(v1, 204) + 8) = 0;
    mem<u16>(at<u32>(v1, 204) + 12) = 0;
    mem<u16>(at<u32>(v1, 204) + 14) = 1;
    set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v1) + 204)));
    at<u16>(v1, 234) = P(mem<u32>(v5) - 25);
    v6 = name2id(P(mem<u32>(gc<u8>(0x80354CF8) + 4 * (5 * at<s16>(v1, 234)))));
    at<u32>(v1, 212) = P(alloc_chr_info(v6));
    v7 = name2id(P(mem<u32>(gc<u8>(0x80354CF8) + 4 * (5 * at<s16>(v1, 234) + 1))));
    at<u32>(v1, 216) = P(alloc_chr_info(v7));
    at<u16>(v1, 236) = 15;
    at<u16>(v1, 238) = 15;
    mem<u16>(at<u32>(v1, 212) + 8) = 0;
    mem<u16>(at<u32>(v1, 212) + 12) = 0;
    mem<u16>(at<u32>(v1, 212) + 14) = 0;
    set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v1) + 212)));
    mem<u16>(at<u32>(v1, 216) + 8) = 0;
    mem<u16>(at<u32>(v1, 216) + 12) = 0;
    mem<u16>(at<u32>(v1, 216) + 14) = 0;
    set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v1) + 216)));
    v8 = 0;
    v9 = P(v1);
    v10 = 0;
    v11 = 0;
    do
    {
      v12 = P(((gc<u8>(0x80354CF8) + 4 * (5 * at<s16>(v1, 234))))[v8 + 2]);
      if ( v12 )
      {
        v13 = name2id(P(v12));
        at<u32>(v9, 68) = P(alloc_chr_info(v13));
        mem<u16>(at<u32>(v9, 68) + 8) = 0;
        mem<u16>(at<u32>(v9, 68) + 12) = 0;
        mem<u16>(at<u32>(v9, 68) + 14) = 0;
        set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v9) + 68)));
      }
      at<u32>(v9, 224) = 0;
      v14 = mem<s16>((char*)(gc<u8>(0x80354CF8) + 4 * (5 * at<s16>(v1, 234) + 4)) + v11);
      if ( (v14 & 0x8000u) == 0 )
        make_efc( v14, P(at<u32>(v1, 240)), P(v9 + 224), P(v1 + 16), 0, 0.0f, 0.0f, 0.0f, 1.0f);
      ++v10;
      v9 += 4;
      v11 += 2;
      ++v8;
    }
    while ( v10 < 2 );
    a1 = P((u32)*v1);
    *v1 = (u8)a1 + 1;
  }
  return;
}

// 80143648 sub_80143648
s32 sub_80143648(s32 a1, s32 a2, s32 a3) {
    u32* result = nullptr;

  result = P((u32*)b_make_task(p04_view_task, nullptr, 0x242A0200u));
  mem<u32>(result + (66)) = P(a1);
  mem<u32>(result + (68)) = P(a2);
  mem<u32>(result + (67)) = P(a3);
  return P(result);
}

// 801436B0 sub_801436B0
s32 sub_801436B0(s32 result) {
    s32 v1 = 0;
    s32 v2 = 0;
    u32* v3 = nullptr;
    u32* v4 = nullptr;
    s32 v5 = 0;
    u32* v6 = nullptr;
    s32 v7 = 0;
    u32* v8 = nullptr;

  v1 = G<s32>(0x805ABDF8);
  v2 = mem<u32>(result + 140);
  v3 = P(mem<u32>(result + 160));
  mem<u32>(v3 + (1)) = 0;
  mem<u32>(v3) = 0;
  v4 = P(mem<u32>(result + 164));
  v5 = v1 + 43896 * v2;
  mem<u32>(v4 + (1)) = 0;
  mem<u32>(v4) = 0;
  if ( mem<u32>(gc<u8>(0x80354CF8) + 4 * (5 * mem<s16>(result + 170) + 2)) )
  {
    v6 = P(mem<u32>(v5 + 42652));
    mem<u32>(v6 + (1)) = 0;
    mem<u32>(v6) = 0;
  }
  mem<u32>(result + 152) = 2;
  v7 = v5 + 4;
  if ( mem<u32>(gc<u8>(0x80354CF8) + 4 * (5 * mem<s16>(result + 170) + 3)) )
  {
    v8 = P(mem<u32>(v7 + 42652));
    mem<u32>(v8 + (1)) = 0;
    mem<u32>(v8) = 0;
  }
  mem<u32>(result + 156) = 2;
  return result;
}

// 80143754 pl04_chr_alloc__FP7task_st
void pl04_chr_alloc(task_st* t) {
    s32 v1 = 0;
    u64 v2 = 0;

  v1 = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(140);
  v2 = name2id("b_p04");
  mem<u32>(v1 + 252) = P(alloc_chr_info(v2));
  mem<u32>(v1 + 42648) = P(mem<u32>(v1 + 252));
  mem<u16>(v1 + 42840) = P(mem<u32>((u32)((gc<u8>(0x80345508))) + 4 * (11 * mem<u32>(v1 + 508) + 2)));
  mem<u16>(v1 + 42842) = P(mem<u16>(v1 + 512));
  mem<u16>(v1 + 42844) = P(mem<u16>(v1 + 514));
  mem<u16>(v1 + 42848) = 166;
  mem<u16>(v1 + 42850) = 50;
  mem<u16>(v1 + 42852) = 50;
  mem<u32>(v1 + 42888) = 1;
  return;
}

// 801437F4 sub_801437F4
s32 sub_801437F4(s32 a1) {
    u32* result = nullptr;

  result = P(mem<u32>(G<s32>(0x805ABDF8) + 43896 * mem<u32>(a1 + 140) + 252));
  mem<u32>(result + (1)) = 0;
  mem<u32>(result) = 0;
  return P(result);
}

// 80143820 pl04_task_init__FP7task_st
void pl04_task_init(task_st* t) {
    u8* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    u64 v5 = 0;
    s16 pl_fwmt__FP11BTL_FIGHTER = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    u64 v10 = 0;
    u64 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    u8* v15 = nullptr;
    s32 v16 = 0;
    char* v17 = nullptr;
    u64 v18 = 0;
    s32 v19 = 0;

  v2 = P(&t->at<u8>(24));
  v3 = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(140);
  v4 = v3;
  v5 = name2id("b_p04");
  mem<u32>(v3 + 252) = P(alloc_chr_info(v5));
  mem<u32>(v3 + 42648) = P(mem<u32>(v3 + 252));
  mem<u16>(v3 + 42840) = P(mem<u32>((u32)((gc<u8>(0x80345508))) + 4 * (11 * mem<u32>(v3 + 508) + 2)));
  mem<u16>(v3 + 42842) = P(mem<u16>(v3 + 512));
  mem<u16>(v3 + 42844) = P(mem<u16>(v3 + 514));
  mem<u16>(v3 + 42848) = 166;
  mem<u16>(v3 + 42850) = 50;
  mem<u16>(v3 + 42852) = 50;
  mem<u32>(v3 + 42888) = 1;
  pl_fwmt__FP11BTL_FIGHTER = b_get_pl_fwmt(P((u8*)v3));
  mem<u16>(v3 + 234) = P(pl_fwmt__FP11BTL_FIGHTER);
  mem<u16>(v3 + 232) = P(pl_fwmt__FP11BTL_FIGHTER);
  mem<u16>(mem<u32>(v3 + 252) + 8) = P(mem<u16>(v3 + 232));
  mem<u16>(mem<u32>(v3 + 252) + 12) = 0;
  mem<u16>(mem<u32>(v3 + 252) + 14) = 1;
  set_chr_anim(P(mem<u32>(v3 + 252)));
  v7 = G<s32>(0x805ABDF8);
  v8 = at<u32>(v2, 116);
  at<u16>(v2, 146) = P(mem<u32>((u32)((gc<u8>(0x80345508))) + 4 * (11 * mem<u32>(v3 + 508) + 1)) - 25);
  v9 = v7 + 43896 * v8;
  v10 = name2id(P(mem<u32>(gc<u8>(0x80354CF8) + 4 * (5 * at<s16>(v2, 146)))));
  at<u32>(v2, 136) = P(alloc_chr_info(v10));
  v11 = name2id(P(mem<u32>(gc<u8>(0x80354CF8) + 4 * (5 * at<s16>(v2, 146) + 1))));
  at<u32>(v2, 140) = P(alloc_chr_info(v11));
  at<u16>(v2, 144) = 0;
  at<u16>(v2, 148) = 15;
  at<u16>(v2, 150) = 15;
  mem<u16>(at<u32>(v2, 136) + 8) = P(at<u16>(v2, 144));
  mem<u16>(at<u32>(v2, 136) + 12) = 0;
  mem<u16>(at<u32>(v2, 136) + 14) = 0;
  set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v2) + 136)));
  mem<u16>(at<u32>(v2, 140) + 8) = P(at<u16>(v2, 144));
  mem<u16>(at<u32>(v2, 140) + 12) = 0;
  mem<u16>(at<u32>(v2, 140) + 14) = 0;
  set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v2) + 140)));
  v12 = 0;
  v13 = 0;
  v14 = v9;
  v15 = P(v2);
  v16 = 0;
  do
  {
    v17 = P(((gc<u8>(0x80354CF8) + 4 * (5 * at<s16>(v2, 146))))[v13 + 2]);
    if ( v17 )
    {
      v18 = name2id(P(v17));
      mem<u32>(v14 + 42652) = P(alloc_chr_info(v18));
      mem<u16>(mem<u32>(v14 + 42652) + 8) = 0;
      mem<u16>(mem<u32>(v14 + 42652) + 12) = 0;
      mem<u16>(mem<u32>(v14 + 42652) + 14) = 0;
      set_chr_anim(P(mem<u32>(v14 + 42652)));
    }
    at<u32>(v15, 128) = 1;
    v19 = mem<s16>((char*)(gc<u8>(0x80354CF8) + 4 * (5 * at<s16>(v2, 146) + 4)) + v16);
    if ( (v19 & 0x8000u) == 0 )
      make_efc(v19, P(v9 + 156), P(v15 + 128), P(v9 + 42600), 0, 0.0f, 0.0f, 0.0f, 1.0f);
    ++v12;
    v14 += 4;
    v15 += 4;
    v16 += 2;
    ++v13;
  }
  while ( v12 < 2 );
  mem<u32>(v4 + 52) = 1;
  b_make_task(p04_disp_task, P(t), 0x24270200u);
  mem<u16>(v4 + 6) = 0;
  mem<u32>(t) = reinterpret_cast<u32>(&player_task);
  return;
}

// 80143AF4 b_pl05_final_strike__FP11B_PL05_WORKP11BTL_FIGHTERP7task_st
s32 b_pl05_final_strike(u8* a1, u8* a2, task_st* t) {
    u8* v3 = nullptr;
    s32 v6 = 0;
    f32* v7 = nullptr;
    s32 v8 = 0;
    s16 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s16 v12 = 0;

  v3 = P(a1);
  v6 = (s8)*a1;
  if ( v6 == 1 )
  {
LABEL_8:
    mem<u32>(a2 + 144) = P(mem<u32>(G<s32>(0x805ABDF8) + 1937832));
    if ( mem<u32>(G<s32>(0x805ABDF8) + 1937828) )
    {
      a1 = P((u8*)g_pad[0].held);
      if ( (g_pad[0].trig & 0x100) != 0 )
      {
        v7 = P((f32*)(G<s32>(0x805ABDF8) + 43896 * mem<u32>(a2 + 144)));
        mem<f32>(a2 + 42600) = mem<f32>(v7 + (15)) + mem<f32>(v7 + (21));
        mem<f32>(a2 + 42604) = mem<f32>(v7 + (16)) + mem<f32>(v7 + (22));
        mem<f32>(a2 + 42608) = mem<f32>(v7 + (17)) + mem<f32>(v7 + (23));
        b_seq_init(P(v3 + 16), P((gc<u8>(0x80331994))), at<u32>(v3, 124));
        v8 = 0;
        v9 = 2;
        do
        {
          mem<s16>(gc<u8>(0x80339C54)) = P(v9);
          mem<s16>(gc<u8>(0x80339C56)) = P(v9);
          b_add_judgment_list(at<u32>(v3, 116), P(mem<u32>(a2 + 144)), 102, 0, P(v3 + 16), 100);
          ++v8;
          v9 += 30;
        }
        while ( v8 < 3 );
        a1 = P((u8*)*v3);
        *v3 = (u8)a1 + 1;
      }
    }
    else
    {
      if ( mem<s16>(a2 + 232) != b_get_pl_fwmt(P(a2)) )
      {
        mem<u16>(a2 + 232) = P(b_get_pl_fwmt(P(a2)));
        mem<u16>(mem<u32>(a2 + 252) + 8) = P(mem<u16>(a2 + 232));
        mem<u16>(mem<u32>(a2 + 252) + 12) = -11;
        mem<u16>(mem<u32>(a2 + 252) + 14) = 1;
        set_chr_anim(P(mem<u32>(a2 + 252)));
      }
      mem<u16>(a2 + 6) = 0;
      mem<u32>(t) = reinterpret_cast<u32>(&player_task);
      return 0x80120000u;
    }
    return (s32)a1;
  }
  if ( v6 < 1 )
  {
    if ( v6 < 0 )
      return (s32)a1;
    mem<u16>(a1 + 146) = 1;
    ++*a1;
    goto LABEL_8;
  }
  if ( v6 < 3 )
  {
    if ( !mem<u16>(a1 + 144) && (g_pad[0].trig & 0x100) != 0 )
      mem<u16>(a1 + 144) = 1;
    if ( mem<u32>(a2 + 144) != mem<u32>(G<s32>(0x805ABDF8) + 1937832) || !mem<u32>(G<s32>(0x805ABDF8) + 1937828) )
      mem<u16>(a1 + 144) = 0;
    ++mem<u32>(a1 + 108);
    while ( 1 )
    {
      a1 = P((u8*)b_seq(P(v3 + 16), P(t), at<u32>(v3, 116)));
      if ( !a1 )
        break;
      v10 = mem<s16>(a1 + 2);
      if ( v10 == 49 )
      {
        *v3 = 1;
        return (s32)a1;
      }
      if ( v10 == 71 )
      {
        if ( mem<u16>(a1 + 4) == 1 )
        {
          if ( at<u16>(v3, 144) )
          {
            b_seq_init(P(v3 + 16), P((gc<u8>(0x80331A04))), at<u32>(v3, 124));
            v11 = 0;
            v12 = 2;
            do
            {
              mem<s16>(gc<u8>(0x80339C54)) = P(v12);
              mem<s16>(gc<u8>(0x80339C56)) = P(v12);
              b_add_judgment_list(at<u32>(v3, 116), P(mem<u32>(a2 + 144)), 102, 0, P(v3 + 16), 100);
              ++v11;
              v12 += 30;
            }
            while ( v11 < 3 );
          }
        }
        else if ( !mem<u16>(a1 + 4) )
        {
          at<u16>(v3, 144) = 0;
        }
      }
    }
  }
  return (s32)a1;
}

// 80143DD8 pl05_final_strike__FP7task_st
void pl05_final_strike(task_st* t) {
    u8* v2 = nullptr;
    s32 v3 = 0;

  v2 = P(&t->at<u8>(24));
  v3 = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(140);
  b_sub_weapon_motion_check(P((u8*)v3));
  if ( !mem<u16>(v3 + 238) )
    do_chr_anim(P(mem<u32>(v3 + 252)));
  b_pl05_final_strike(P(v2), P((u8*)v3), P(t));
  { b_pl_fs_sub_weapon(P((u8*)v3), P(t)); return; }
}

// 80143E64 b_pl05_act_trg_lv_check__Fi
s32 b_pl05_act_trg_lv_check(s32 a1) {
  if ( (G<s16>(0x804A327E) & 0x200) == 0 && a1 >= 420000 )
    G<s16>(0x804A328C) |= 0x200u;
  if ( (G<s16>(0x804A327E) & 0x100) == 0 && a1 >= 330000 )
    G<s16>(0x804A328C) |= 0x100u;
  if ( (G<s16>(0x804A327E) & 0x80) == 0 && a1 >= 240000 )
    G<s16>(0x804A328C) |= 0x80u;
  if ( (G<s16>(0x804A327E) & 0x40) == 0 && a1 >= 160000 )
    G<s16>(0x804A328C) |= 0x40u;
  if ( (G<s16>(0x804A327E) & 0x20) == 0 && a1 >= 110000 )
    G<s16>(0x804A328C) |= 0x20u;
  if ( (G<s16>(0x804A327E) & 0x10) == 0 && a1 >= 70000 )
    G<s16>(0x804A328C) |= 0x10u;
  if ( (G<s16>(0x804A327E) & 8) == 0 && a1 >= 40000 )
    G<s16>(0x804A328C) |= 8u;
  if ( (G<s16>(0x804A327E) & 4) == 0 && a1 >= 20000 )
  {
    G<s16>(0x804A328C) |= 4u;
    return (s32)&g_frameCount;
  }
  return a1;
}

// 80143FE0 b_pl05_act_trg_lv_init__Fv
s32 b_pl05_act_trg_lv_init() {
    s32 result = 0;

  result = 393216;
  if ( (&G<s32>(0x804A2CA4))[0] < 420000 )
  {
    result = 327680;
    if ( (&G<s32>(0x804A2CA4))[0] < 330000 )
    {
      result = 0x40000;
      if ( (&G<s32>(0x804A2CA4))[0] < 240000 )
      {
        result = 0x20000;
        if ( (&G<s32>(0x804A2CA4))[0] < 160000 )
        {
          if ( (&G<s32>(0x804A2CA4))[0] < 110000 )
          {
            result = 0x10000;
            if ( (&G<s32>(0x804A2CA4))[0] < 70000 )
            {
              if ( (&G<s32>(0x804A2CA4))[0] < 40000 )
              {
                if ( (&G<s32>(0x804A2CA4))[0] < 20000 )
                  G<s16>(0x804A327E) = 3;
                else
                  G<s16>(0x804A327E) = 7;
              }
              else
              {
                G<s16>(0x804A327E) = 15;
              }
            }
            else
            {
              G<s16>(0x804A327E) = 31;
            }
          }
          else
          {
            G<s16>(0x804A327E) = 63;
          }
        }
        else
        {
          G<s16>(0x804A327E) = 127;
        }
      }
      else
      {
        G<s16>(0x804A327E) = 255;
      }
    }
    else
    {
      G<s16>(0x804A327E) = 511;
    }
  }
  else
  {
    G<s16>(0x804A327E) = 1023;
  }
  return result;
}

// 801440C8 pl05_hyper_mode_status_set__FP11BTL_FIGHTER
s32 pl05_hyper_mode_status_set(u8* a1) {
    s32 v2 = 0;
    s32 result = 0;

  if ( mem<u16>(a1 + 6) != 13 )
    b_speed_reel_cheange_req();
  v2 = mem<u32>(a1 + 584);
  if ( v2 == 1 )
  {
    mem<u32>(a1 + 336) = P(150 * mem<u32>(a1 + 336) / 100);
    mem<u32>(a1 + 344) = P(150 * mem<u32>(a1 + 344) / 100);
    mem<u32>(a1 + 356) = P(150 * mem<u32>(a1 + 356) / 100);
    mem<u32>(a1 + 372) = 80;
    mem<u32>(a1 + 376) = 100;
    mem<u32>(a1 + 380) = 0;
    mem<u32>(a1 + 384) = 0;
    mem<u32>(a1 + 388) = 0;
    mem<u32>(a1 + 492) = 0;
    mem<u32>(a1 + 496) = 0;
    mem<u32>(a1 + 396) = 75;
    mem<u32>(a1 + 400) = 75;
    mem<u32>(a1 + 404) = 75;
    mem<u32>(a1 + 408) = 75;
    mem<u32>(a1 + 416) = 2;
    mem<u32>(a1 + 420) = 2;
    mem<u32>(a1 + 424) = 2;
    mem<u32>(a1 + 428) = 2;
    mem<u32>(a1 + 432) = 4;
    mem<u32>(a1 + 436) = 4;
    mem<u32>(a1 + 440) = 4;
    mem<u32>(a1 + 444) = 10;
    mem<u32>(a1 + 448) = 10;
    mem<u32>(a1 + 452) = 10;
    mem<u32>(a1 + 456) = 10;
    mem<u32>(a1 + 460) = 10;
    mem<u32>(a1 + 464) = 10;
    mem<u32>(a1 + 468) = 10;
    mem<u32>(a1 + 472) = 10;
    mem<u32>(a1 + 476) = 10;
    mem<u32>(a1 + 480) = 10;
    mem<u32>(a1 + 484) = 10;
    mem<u32>(a1 + 488) = 10;
    mem<u16>(a1 + 42784) = 13;
  }
  else if ( !v2 )
  {
    btl_pl_le_reset(P(a1));
    mem<u32>(a1 + 42828) = P(mem<u32>(a1 + 42832));
    mem<u16>(a1 + 42784) = 5;
  }
  if ( mem<s32>(a1 + 344) > 9999 )
    mem<u32>(a1 + 344) = 9999;
  result = mem<u32>(a1 + 344);
  if ( mem<u32>(a1 + 336) > result )
    mem<u32>(a1 + 336) = P(result);
  return result;
}

// 80144268 p05_disp_task__FP7task_st
void p05_disp_task(task_st* t) {
    alignas(8) u8 frame_[2312] = {};  // original stack layout
    MATRIX (&v20)[48] = *reinterpret_cast<MATRIX (*)[48]>(frame_ + 8);
    u8* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    u32 v9 = 0;
    u32 v10 = 0;
    s32 v11 = 0;
    s32 result = 0;
    u8* v13 = nullptr;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    u64 v18 = 0;
    u64 v19 = 0;

  v2 = P(&t->at<u8>(24));
  v3 = t->at<u32>(12);
  v4 = v3 + 24;
  v5 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(v3 + 140);
  v6 = mem<u32>(v5 + 16);
  v7 = mem<u32>(v5 + 24);
  v8 = mem<u32>(v5 + 28);
  v9 = mem<u32>(v5 + 32);
  v10 = mem<u32>(v5 + 40);
  v11 = mem<u32>(v5 + 20);
  if ( b_disp_task_kill_check(P((u8*)v5)) )
    return kill_task(P(t));
  result = b_obj_disp_check(P((u8*)v5));
  if ( result )
  {
    result = b_lod_check(P((u8*)v5)) ? btl_normal_disp(P((u8*)v5), "b_p05", "b_p05_o", "b_p05_s") : btl_normal_disp(P((u8*)v5), "b_p05s", "b_p05s_o", "b_p05_s");
    if ( !mem<u32>(v5 + 584) || (result = (s32)(gc<u8>(0x80345508)) + 44 * mem<u32>(v5 + 508), mem<u32>(result + 4) != 39) )
    {
      if ( mem<u32>(v5 + 52) )
      {
        if ( !g_pauseCount )
        {
          do_chr_anim(P(mem<u32>(v4 + 128)));
          do_chr_anim(P(mem<u32>(v4 + 132)));
        }
        v13 = P(v2);
        v14 = v4;
        v15 = v4;
        v16 = 0;
        v17 = 0;
        do
        {
          mul_matrix( P((u8*)(v5 + 156)), P((u8*)(mem<u32>(v5 + 252) + 48 * mem<s16>(v14 + 140) + 792)), P(v13 + 128));
          get_bone_matrix(P(v20), P(mem<u32>(v5 + 252)), mem<s16>(v14 + 140));
          mul_matrix(P(v13 + 128), P(v20), P(v13 + 128));
          v18 = name2id(P(((gc<u8>(0x80354DC8) + 4 * (6 * mem<s16>(v4 + 138))))[v17]));
          disp_eob_extra( P(v13 + 128), P((u8*)(mem<u32>(v15 + 128) + 3864)), v18, v9, v6, v7, P((u8*)(v5 + 48)));
          if ( v8 )
          {
            v19 = name2id(P(((gc<u8>(0x80354DC8) + 4 * (6 * mem<s16>(v4 + 138))))[v17 + 1]));
            disp_eob_extra( P(v13 + 128), P((u8*)(mem<u32>(v15 + 128) + 3864)), v19, v10, v11, 12, nullptr);
          }
          ++v16;
          v14 += 2;
          v17 += 3;
          v15 += 4;
          v13 += 48;
        }
        while ( v16 < 2 );
      }
    }
  }
  return;
}

// 80144498 p05_view_task__FP7task_st
void p05_view_task(task_st* t) {
    alignas(8) u8 frame_[2888] = {};  // original stack layout
    MATRIX (&v22)[60] = *reinterpret_cast<MATRIX (*)[60]>(frame_ + 8);
    u8* v1 = nullptr;
    s32 v2 = 0;
    u64 v3 = 0;
    s32 v4 = 0;
    u32* v5 = nullptr;
    u64 v6 = 0;
    u64 v7 = 0;
    s32 v8 = 0;
    u32* v9 = nullptr;
    u32* v10 = nullptr;
    u32* v11 = nullptr;
    u64 v12 = 0;
    u64 v13 = 0;
    u8* v14 = nullptr;
    u8* v15 = nullptr;
    u8* v16 = nullptr;
    s32 v17 = 0;
    s32 v18 = 0;
    u64 v19 = 0;
    u64 v20 = 0;
    u32 a1 = reinterpret_cast<u32>(t);

  v1 = P(a1 + 24);
  v2 = (s8)mem<u8>(a1 + 24);
  if ( v2 == 1 )
  {
    a1 = P(mem<u32>(a1 + 256));
    v8 = G<s16>(0x804A3184);
    if ( mem<u32>(a1) )
    {
      if ( mem<u32>(a1) == 2 )
      {
        v9 = P(mem<u32>(reinterpret_cast<u8*>(v1) + 204));
        mem<u32>(v9 + (1)) = 0;
        mem<u32>(v9) = 0;
        v10 = P(mem<u32>(reinterpret_cast<u8*>(v1) + 208));
        mem<u32>(v10 + (1)) = 0;
        mem<u32>(v10) = 0;
        v11 = P(mem<u32>(reinterpret_cast<u8*>(v1) + 212));
        mem<u32>(v11 + (1)) = 0;
        mem<u32>(v11) = 0;
        a1 = P((u32)*v1);
        *v1 = (u8)a1 + 1;
      }
      else
      {
        do_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v1) + 204)));
        v12 = name2id("b_p05");
        disp_eob_extra( P(mem<u32>(reinterpret_cast<u8*>(v1) + 224)), P((u8*)(at<u32>(v1, 204) + 3864)), v12, 0xFFFFFFFF, -17, 13, nullptr);
        v13 = name2id("b_p05_o");
        disp_eob_extra( P(mem<u32>(reinterpret_cast<u8*>(v1) + 224)), P((u8*)(at<u32>(v1, 204) + 3864)), v13, 0xFFFFFFFF, -17, 12, nullptr);
        if ( !at<u32>(v1, 228) || (a1 = (u32)(gc<u8>(0x80345508)) + 44 * v8, mem<u32>(a1 + 4) != 39) )
        {
          do_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v1) + 208)));
          do_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v1) + 212)));
          v14 = P(v1);
          v15 = P(v1);
          v16 = P(v1);
          v17 = 0;
          v18 = 0;
          do
          {
            mul_matrix( P(mem<u32>(reinterpret_cast<u8*>(v1) + 224)), P((u8*)(at<u32>(v1, 204) + 48 * at<s16>(v15, 220) + 792)), P(v14 + 236));
            get_bone_matrix(P(v22), P(mem<u32>(reinterpret_cast<u8*>(v1) + 204)), at<s16>(v15, 220));
            mul_matrix(P(v14 + 236), P(v22), P(v14 + 236));
            v19 = name2id(P(((gc<u8>(0x80354DC8) + 4 * (6 * at<s16>(v1, 218))))[v18]));
            disp_eob_extra( P(v14 + 236), P((u8*)(at<u32>(v16, 208) + 3864)), v19, 0xFFFFFFFF, -17, 13, nullptr);
            v20 = name2id(P(((gc<u8>(0x80354DC8) + 4 * (6 * at<s16>(v1, 218))))[v18 + 1]));
            disp_eob_extra( P(v14 + 236), P((u8*)(at<u32>(v16, 208) + 3864)), v20, 0xFFFFFFFF, -17, 12, nullptr);
            ++v17;
            v15 += 2;
            v18 += 3;
            v16 += 4;
            v14 += 48;
          }
          while ( v17 < 2 );
        }
      }
    }
  }
  else if ( v2 >= 1 )
  {
    if ( v2 < 3 )
    {
      mem<u32>(mem<u32>(a1 + 256)) = 3;
      return kill_task(P(a1));
    }
  }
  else if ( v2 >= 0 )
  {
    v3 = name2id("b_p05");
    at<u32>(v1, 204) = P(alloc_chr_info(v3));
    v4 = 44 * G<s16>(0x804A3184);
    at<u32>(v1, 64) = P(at<u32>(v1, 204));
    at<u32>(v1, 28) = P(at<u32>(v1, 224));
    at<u16>(v1, 200) = 5;
    v5 = P((u32*)((char*)(gc<u8>(0x8034550C)) + v4));
    at<u16>(v1, 202) = P(mem<u32>((char*)(gc<u8>(0x8034550C)) + v4));
    mem<u16>(at<u32>(v1, 204) + 8) = 0;
    mem<u16>(at<u32>(v1, 204) + 12) = 0;
    mem<u16>(at<u32>(v1, 204) + 14) = 1;
    set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v1) + 204)));
    at<u16>(v1, 218) = P(mem<u32>(v5) - 33);
    v6 = name2id(P(mem<u32>(gc<u8>(0x80354DC8) + 4 * (6 * at<s16>(v1, 218)))));
    at<u32>(v1, 208) = P(alloc_chr_info(v6));
    v7 = name2id(P(mem<u32>(gc<u8>(0x80354DC8) + 4 * (6 * at<s16>(v1, 218) + 3))));
    at<u32>(v1, 212) = P(alloc_chr_info(v7));
    at<u16>(v1, 220) = 17;
    at<u16>(v1, 222) = 24;
    mem<u16>(at<u32>(v1, 208) + 8) = 0;
    mem<u16>(at<u32>(v1, 208) + 12) = 0;
    mem<u16>(at<u32>(v1, 208) + 14) = 1;
    set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v1) + 208)));
    mem<u16>(at<u32>(v1, 212) + 8) = 0;
    mem<u16>(at<u32>(v1, 212) + 12) = 0;
    mem<u16>(at<u32>(v1, 212) + 14) = 1;
    set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v1) + 212)));
    a1 = P((u32)*v1);
    *v1 = (u8)a1 + 1;
  }
  return;
}

// 80144824 b_make_pl05_view_task__FP6MATRIXPii
s32 b_make_pl05_view_task(u8* a1, s32* a2, s32 a3) {
    s32 result = 0;

  result = b_make_task(p05_view_task, nullptr, 0x242A0200u);
  mem<u32>(result + 248) = P(a1);
  mem<u32>(result + 256) = P(a2);
  mem<u32>(result + 252) = P(a3);
  return result;
}

// 8014488C sub_8014488C
s32 sub_8014488C(s32 a1) {
    u32* v1 = nullptr;
    u32* result = nullptr;

  v1 = P(mem<u32>(a1 + 152));
  mem<u32>(v1 + (1)) = 0;
  mem<u32>(v1) = 0;
  result = P(mem<u32>(a1 + 156));
  mem<u32>(result + (1)) = 0;
  mem<u32>(result) = 0;
  return P(result);
}

// 801448AC pl05_chr_alloc__FP7task_st
void pl05_chr_alloc(task_st* t) {
    s32 v1 = 0;
    u64 v2 = 0;

  v1 = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(140);
  v2 = name2id("b_p05");
  mem<u32>(v1 + 252) = P(alloc_chr_info(v2));
  mem<u32>(v1 + 42648) = P(mem<u32>(v1 + 252));
  mem<u16>(v1 + 42840) = P(mem<u32>((u32)((gc<u8>(0x80345508))) + 4 * (11 * mem<u32>(v1 + 508) + 2)));
  mem<u16>(v1 + 42842) = P(mem<u16>(v1 + 512));
  mem<u16>(v1 + 42844) = P(mem<u16>(v1 + 514));
  mem<u16>(v1 + 42848) = 167;
  mem<u16>(v1 + 42850) = 50;
  mem<u16>(v1 + 42852) = 50;
  mem<u32>(v1 + 42888) = 0;
  return;
}

// 8014494C sub_8014494C
s32 sub_8014494C(s32 a1) {
    u32* result = nullptr;

  result = P(mem<u32>(G<s32>(0x805ABDF8) + 43896 * mem<u32>(a1 + 140) + 252));
  mem<u32>(result + (1)) = 0;
  mem<u32>(result) = 0;
  return P(result);
}

// 80144978 pl05_task_init__FP7task_st
void pl05_task_init(task_st* t) {
    s32 v2 = 0;
    u64 v3 = 0;
    s16 pl_fwmt__FP11BTL_FIGHTER = 0;
    u64 v5 = 0;
    u64 v6 = 0;

  v2 = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(140);
  v3 = name2id("b_p05");
  mem<u32>(v2 + 252) = P(alloc_chr_info(v3));
  mem<u32>(v2 + 42648) = P(mem<u32>(v2 + 252));
  mem<u16>(v2 + 42840) = P(mem<u32>((u32)((gc<u8>(0x80345508))) + 4 * (11 * mem<u32>(v2 + 508) + 2)));
  mem<u16>(v2 + 42842) = P(mem<u16>(v2 + 512));
  mem<u16>(v2 + 42844) = P(mem<u16>(v2 + 514));
  mem<u16>(v2 + 42848) = 167;
  mem<u16>(v2 + 42850) = 50;
  mem<u16>(v2 + 42852) = 50;
  mem<u32>(v2 + 42888) = 0;
  pl_fwmt__FP11BTL_FIGHTER = b_get_pl_fwmt(P((u8*)v2));
  mem<u16>(v2 + 234) = P(pl_fwmt__FP11BTL_FIGHTER);
  mem<u16>(v2 + 232) = P(pl_fwmt__FP11BTL_FIGHTER);
  mem<u16>(mem<u32>(v2 + 252) + 8) = P(mem<u16>(v2 + 232));
  mem<u16>(mem<u32>(v2 + 252) + 12) = 0;
  mem<u16>(mem<u32>(v2 + 252) + 14) = 1;
  set_chr_anim(P(mem<u32>(v2 + 252)));
  t->at<u16>(162) = P(mem<u32>((u32)((gc<u8>(0x80345508))) + 4 * (11 * mem<u32>(v2 + 508) + 1)) - 33);
  v5 = name2id(P(mem<u32>(gc<u8>(0x80354DC8) + 4 * (6 * t->at<s16>(162)))));
  t->at<u32>(152) = P(alloc_chr_info(v5));
  v6 = name2id(P(mem<u32>(gc<u8>(0x80354DC8) + 4 * (6 * t->at<s16>(162) + 3))));
  t->at<u32>(156) = P(alloc_chr_info(v6));
  t->at<u16>(160) = 0;
  t->at<u16>(164) = 17;
  t->at<u16>(166) = 24;
  mem<u16>(t->at<u32>(152) + 8) = P(t->at<u16>(160));
  mem<u16>(t->at<u32>(152) + 12) = 0;
  mem<u16>(t->at<u32>(152) + 14) = 1;
  set_chr_anim(P(t->at<u32>(152)));
  mem<u16>(t->at<u32>(156) + 8) = P(t->at<u16>(160));
  mem<u16>(t->at<u32>(156) + 12) = 0;
  mem<u16>(t->at<u32>(156) + 14) = 1;
  set_chr_anim(P(t->at<u32>(156)));
  mem<u32>(v2 + 52) = 1;
  b_make_task(p05_disp_task, P(t), 0x24270200u);
  mem<u16>(v2 + 6) = 0;
  mem<u32>(t) = reinterpret_cast<u32>(&player_task);
  return;
}

// 80144B64 pl06_final_strike__FP7task_st
void pl06_final_strike(task_st* t) {
    s32 v2 = 0;
    s8 v3 = 0;
    f32* v4 = nullptr;
    s32 v5 = 0;
    s8 v6 = 0;
    f32* v7 = nullptr;
    s32 v8 = 0;

  v2 = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(140);
  b_sub_weapon_motion_check(P((u8*)v2));
  if ( !mem<u16>(v2 + 238) )
    do_chr_anim(P(mem<u32>(v2 + 252)));
  if ( !mem<u32>(gc<u8>(0x80354E70) + 4 * (4 * t->at<s16>(162))) )
  {
    v6 = t->at<u8>(24);
    if ( v6 != 1 )
    {
      if ( v6 >= 1 )
      {
        if ( v6 < 3 )
        {
          ++t->at<u32>(132);
          while ( 1 )
          {
            v8 = b_seq(P(&t->at<u8>(40)), P(t), P(t->at<u32>(140)));
            if ( !v8 )
              break;
            if ( mem<u16>(v8 + 2) == 49 )
            {
              t->at<u8>(24) = 1;
              { b_pl_fs_sub_weapon(P((u8*)v2), P(t)); return; }
            }
          }
        }
        { b_pl_fs_sub_weapon(P((u8*)v2), P(t)); return; }
      }
      if ( v6 < 0 )
        { b_pl_fs_sub_weapon(P((u8*)v2), P(t)); return; }
      t->at<u8>(24) = P(v6 + 1);
    }
    mem<u32>(v2 + 144) = P(mem<u32>(G<s32>(0x805ABDF8) + 1937832));
    if ( mem<u32>(G<s32>(0x805ABDF8) + 1937828) )
    {
      if ( (g_pad[0].trig & 0x100) != 0 )
      {
        v7 = P((f32*)(G<s32>(0x805ABDF8) + 43896 * mem<u32>(v2 + 144)));
        mem<f32>(v2 + 42600) = mem<f32>(v7 + (15)) + mem<f32>(v7 + (21));
        mem<f32>(v2 + 42604) = mem<f32>(v7 + (16)) + mem<f32>(v7 + (22));
        mem<f32>(v2 + 42608) = mem<f32>(v7 + (17)) + mem<f32>(v7 + (23));
        b_seq_init(P(&t->at<u8>(40)), P((gc<u8>(0x80331FE4))), P(t->at<u32>(148)));
        b_add_judgment_list(P(t->at<u32>(140)), P(mem<u32>(v2 + 144)), 104, 0, P(&t->at<u8>(40)), 100);
        ++t->at<u8>(24);
      }
    }
    else
    {
      if ( mem<s16>(v2 + 232) != b_get_pl_fwmt(P((u8*)v2)) )
      {
        mem<u16>(v2 + 232) = P(b_get_pl_fwmt(P((u8*)v2)));
        mem<u16>(mem<u32>(v2 + 252) + 8) = P(mem<u16>(v2 + 232));
        mem<u16>(mem<u32>(v2 + 252) + 12) = -11;
        mem<u16>(mem<u32>(v2 + 252) + 14) = 1;
        set_chr_anim(P(mem<u32>(v2 + 252)));
      }
      mem<u16>(v2 + 6) = 0;
      mem<u32>(t) = reinterpret_cast<u32>(&player_task);
    }
    { b_pl_fs_sub_weapon(P((u8*)v2), P(t)); return; }
  }
  v3 = t->at<u8>(24);
  if ( v3 == 1 )
  {
LABEL_11:
    mem<u32>(v2 + 144) = P(mem<u32>(G<s32>(0x805ABDF8) + 1937832));
    if ( mem<u32>(G<s32>(0x805ABDF8) + 1937828) )
    {
      if ( (g_pad[0].trig & 0x100) != 0 )
      {
        v4 = P((f32*)(G<s32>(0x805ABDF8) + 43896 * mem<u32>(v2 + 144)));
        mem<f32>(v2 + 42600) = mem<f32>(v4 + (15)) + mem<f32>(v4 + (21));
        mem<f32>(v2 + 42604) = mem<f32>(v4 + (16)) + mem<f32>(v4 + (22));
        mem<f32>(v2 + 42608) = mem<f32>(v4 + (17)) + mem<f32>(v4 + (23));
        b_seq_init(P(&t->at<u8>(40)), P((gc<u8>(0x80331F44))), P(t->at<u32>(148)));
        b_add_judgment_list(P(t->at<u32>(140)), P(mem<u32>(v2 + 144)), 103, 0, P(&t->at<u8>(40)), 100);
        ++t->at<u8>(24);
      }
    }
    else
    {
      if ( mem<s16>(v2 + 232) != b_get_pl_fwmt(P((u8*)v2)) )
      {
        mem<u16>(v2 + 232) = P(b_get_pl_fwmt(P((u8*)v2)));
        mem<u16>(mem<u32>(v2 + 252) + 8) = P(mem<u16>(v2 + 232));
        mem<u16>(mem<u32>(v2 + 252) + 12) = -11;
        mem<u16>(mem<u32>(v2 + 252) + 14) = 1;
        set_chr_anim(P(mem<u32>(v2 + 252)));
      }
      mem<u16>(v2 + 6) = 0;
      mem<u32>(t) = reinterpret_cast<u32>(&player_task);
    }
    { b_pl_fs_sub_weapon(P((u8*)v2), P(t)); return; }
  }
  if ( v3 < 1 )
  {
    if ( v3 < 0 )
      { b_pl_fs_sub_weapon(P((u8*)v2), P(t)); return; }
    t->at<u8>(24) = P(v3 + 1);
    goto LABEL_11;
  }
  if ( v3 < 3 )
  {
    ++t->at<u32>(132);
    while ( 1 )
    {
      v5 = b_seq(P(&t->at<u8>(40)), P(t), P(t->at<u32>(140)));
      if ( !v5 )
        break;
      if ( mem<u16>(v5 + 2) == 49 )
      {
        t->at<u8>(24) = 1;
        { b_pl_fs_sub_weapon(P((u8*)v2), P(t)); return; }
      }
    }
  }
  { b_pl_fs_sub_weapon(P((u8*)v2), P(t)); return; }
}

// 80144F24 pl06_waza158__FP7task_st
void pl06_waza158(task_st* t) {
    s32 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    f64 v12 = 0;
    s32 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    f64 v16 = 0;
    f32* v17 = nullptr;
    s32 v18 = 0;

  v2 = t->at<u32>(140);
  result = G<s32>(0x805ABDF8);
  v4 = G<s32>(0x805ABDF8) + 43896 * v2;
  if ( !mem<u16>(v4 + 238) )
    do_chr_anim(P(mem<u32>(v4 + 252)));
  if ( t->at<u8>(24) == 1 )
  {
    ++t->at<u32>(132);
    while ( 1 )
    {
      result = b_seq(P(&t->at<u8>(40)), P(t), P(t->at<u32>(140)));
      if ( !result )
        break;
      v7 = mem<s16>(result + 2);
      if ( v7 == 49 )
      {
        result = mem<u32>(G<s32>(0x805ABDF8) + 1921636);
        mem<u32>(G<s32>(0x805ABDF8) + 1921636) = P(result - 1);
        return;
      }
      if ( v7 == 71 )
      {
        v8 = mem<s16>(result + 4);
        if ( v8 == 1 )
        {
          v9 = 0;
          v10 = 0;
          v11 = v4;
          while ( v9 < mem<u32>(G<s32>(0x805ABDF8) + 614720) )
          {
            v12 = 0.0f;
            v13 = mem<u32>(G<s32>(0x805ABDF8) + v10 + 614724);
            v14 = 0.0f;
            v15 = 1.0f;
            v16 = 0.0f;
            mem<u32>(v11 + 43348) = P((v13 - 3) | 0x10);
            v17 = P((f32*)(G<s32>(0x805ABDF8) + 43896 * v13));
            v18 = v4 + 12 * v13 + 0x10000;
            mem<f32>(v18 - 22856) = mem<f32>(v17 + (18)) + mem<f32>(v17 + (21));
            mem<f32>(v18 - 22852) = mem<f32>(v17 + (19)) + mem<f32>(v17 + (22));
            mem<f32>(v18 - 22848) = mem<f32>(v17 + (20)) + mem<f32>(v17 + (23));
            make_efc(221, P(v4 + 156), P(v11 + 43348), P(v4 + 42600), P(t), v12, v14, v16, v15);
            v10 += 4;
            v11 += 4;
            ++v9;
          }
        }
        else if ( v8 >= 1 )
        {
          if ( v8 < 3 )
            mem<u16>(v4 + 43430) = 1;
        }
        else if ( v8 >= 0 )
        {
          mem<u16>(v4 + 43430) = 0;
        }
      }
    }
  }
  else if ( !t->at<u8>(24) )
  {
    v5 = 0;
    v6 = 0;
    while ( v5 < mem<u32>(G<s32>(0x805ABDF8) + 614720) )
    {
      b_add_judgment_list( P(t->at<u32>(140)), P(mem<u32>(G<s32>(0x805ABDF8) + v6 + 614724)), mem<s16>(v4 + 8), mem<s16>(v4 + 10), P(&t->at<u8>(40)), 100);
      v6 += 4;
      ++v5;
    }
    ++t->at<u8>(24);
  }
  return;
}

// 80145154 pl06_waza156__FP7task_st
void pl06_waza156(task_st* t) {
    alignas(8) u8 frame_[64] = {};  // original stack layout
    s32& v30 = *reinterpret_cast<s32*>(frame_ + 8);
    s32& v31 = *reinterpret_cast<s32*>(frame_ + 12);
    s32& v32 = *reinterpret_cast<s32*>(frame_ + 16);
    s32& v33 = *reinterpret_cast<s32*>(frame_ + 20);
    s32 v2 = 0;
    s32 result = 0;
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
    s32 v15 = 0;
    u32 v16 = 0;
    char* v17 = nullptr;
    s32 v18 = 0;
    s32 v19 = 0;
    u32 v20 = 0;
    s32 v21 = 0;
    s32 v22 = 0;
    s32* v23 = nullptr;
    s32 i = 0;
    f64 v25 = 0;
    s32 v26 = 0;
    f64 v27 = 0;
    f32* v28 = nullptr;
    f32* v29 = nullptr;

  v2 = t->at<u32>(140);
  result = G<s32>(0x805ABDF8);
  v4 = G<s32>(0x805ABDF8) + 43896 * v2;
  if ( !mem<u16>(v4 + 238) )
    do_chr_anim(P(mem<u32>(v4 + 252)));
  if ( t->at<u8>(24) == 1 )
  {
    ++t->at<u32>(132);
    while ( 1 )
    {
      result = b_seq(P(&t->at<u8>(40)), P(t), P(t->at<u32>(140)));
      if ( !result )
        break;
      v14 = mem<s16>(result + 2);
      if ( v14 == 49 )
      {
        result = mem<u32>(G<s32>(0x805ABDF8) + 1921636);
        mem<u32>(G<s32>(0x805ABDF8) + 1921636) = P(result - 1);
        return;
      }
      if ( v14 == 71 )
      {
        v15 = mem<u32>(v4 + 43328);
        if ( v15 == 3 )
        {
          v19 = 0;
          v20 = rand();
          v21 = rol32((v20 << 30) - (v20 >> 31), 2) + (v20 >> 31);
          if ( v21 )
          {
            v30 = 0;
            v19 = 4;
          }
          if ( v21 != 1 )
          {
            mem<s32>((char*)&v30 + v19) = 1;
            v19 += 4;
          }
          if ( v21 != 2 )
          {
            mem<s32>((char*)&v30 + v19) = 2;
            v19 += 4;
          }
          if ( v21 != 3 )
            mem<s32>((char*)&v30 + v19) = 3;
        }
        else if ( v15 >= 3 )
        {
          if ( v15 < 5 )
          {
            v30 = 0;
            v31 = 1;
            v32 = 2;
            v33 = 3;
          }
        }
        else if ( v15 == 1 )
        {
          v16 = rand();
          v30 = rol32((v16 << 30) - (v16 >> 31), 2) + (v16 >> 31);
        }
        else if ( v15 >= 1 )
        {
          v17 = P((char*)(gc<u8>(0x80354F30)) + 2 * (rand() % 6));
          v18 = v17[1];
          v30 = *v17;
          v31 = v18;
        }
        v22 = v4;
        v23 = P(&v30);
        for ( i = 0; i < mem<u32>(v4 + 43328); ++i )
        {
          v25 = 0.0f;
          v26 = 3 - mem<s32>(v23);
          v27 = 1.0f;
          mem<u32>(v22 + 43348) = P(v26);
          v28 = P((f32*)(v4 + 12 * v26));
          v29 = P((f32*)(G<s32>(0x805ABDF8) + 43896 * mem<u32>(v22 + 43332)));
          mem<f32>(v28 + (10679)) = mem<f32>(v29 + (18)) + mem<f32>(v29 + (21));
          mem<f32>(v28 + (10680)) = mem<f32>(v29 + (19)) + mem<f32>(v29 + (22));
          mem<f32>(v28 + (10681)) = mem<f32>(v29 + (20)) + mem<f32>(v29 + (23));
          make_efc( (s16)(mem<u8>(gc<u8>(0x80354ED0) + 1 * (4 * mem<u32>(v4 + 43324) + i)) + 128), P(v4 + 156), P(v22 + 43348), P(v4 + 42600), P(t), v25, v25, v25, v27);
          ++v23;
          v22 += 4;
        }
      }
    }
  }
  else if ( !t->at<u8>(24) )
  {
    mem<u32>(v4 + 43328) = 0;
    v5 = 131688;
    v6 = 3;
    v7 = 2;
    do
    {
      if ( (mem<u16>(G<s32>(0x805ABDF8) + v5) & 0x10) == 0 && mem<u16>(G<s32>(0x805ABDF8) + v5) )
      {
        v8 = mem<u32>(v4 + 43328);
        mem<u32>(v4 + 43328) = P(v8 + 1);
        mem<u32>(v4 + 4 * v8 + 43332) = P(v6);
      }
      v9 = v5 + 43896;
      v10 = v6 + 1;
      if ( (mem<u16>(G<s32>(0x805ABDF8) + v9) & 0x10) == 0 && mem<u16>(G<s32>(0x805ABDF8) + v9) )
      {
        v11 = mem<u32>(v4 + 43328);
        mem<u32>(v4 + 43328) = P(v11 + 1);
        mem<u32>(v4 + 4 * v11 + 43332) = P(v10);
      }
      v6 = v10 + 1;
      v5 = v9 + 43896;
      --v7;
    }
    while ( v7 );
    v12 = v4;
    v13 = 0;
    mem<u32>(v4 + 43324) = P(rand() % 24);
    while ( v13 < mem<u32>(v4 + 43328) )
    {
      mem<s32>(gc<u8>(0x80335918) + 4 * (9 * mem<s16>(v4 + 8) + 6)) = P(set_hiword(P(mem<s32>(gc<u8>(0x80335918) + 4 * (9 * mem<s16>(v4 + 8) + 6))), mem<s16>(gc<u8>(0x805AB950) + 2 * (mem<u8>(gc<u8>(0x80354ED0) + 1 * (4 * mem<u32>(v4 + 43324) + v13))))));
      b_add_judgment_list( P(t->at<u32>(140)), P(mem<u32>(v12 + 43332)), mem<s16>(v4 + 8), mem<s16>(v4 + 10), P(&t->at<u8>(40)), 100);
      v12 += 4;
      ++v13;
    }
    ++t->at<u8>(24);
  }
  return;
}

// 80145584 pl06_waza155__FP7task_st
void pl06_waza155(task_st* t) {
    s32 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    f64 v9 = 0;

  v2 = t->at<u32>(140);
  result = G<s32>(0x805ABDF8);
  v4 = G<s32>(0x805ABDF8) + 43896 * v2;
  if ( !mem<u16>(v4 + 238) )
    do_chr_anim(P(mem<u32>(v4 + 252)));
  if ( t->at<u8>(24) == 1 )
  {
    ++t->at<u32>(132);
    while ( 1 )
    {
      v8 = b_seq(P(&t->at<u8>(40)), P(t), P(t->at<u32>(140)));
      if ( !v8 )
        break;
      v7 = mem<s16>(v8 + 2);
      if ( v7 == 49 )
      {
        --mem<u32>(G<s32>(0x805ABDF8) + 1921636);
        break;
      }
      if ( v7 == 71 )
      {
        if ( mem<u16>(v8 + 4) == 1 )
        {
          mem<u32>(v4 + 43312) = 0;
          mem<u32>(v4 + 43316) = 1;
        }
        else if ( !mem<u16>(v8 + 4) )
        {
          mem<u32>(v4 + 43312) = 1;
          mem<u32>(v4 + 43316) = 0;
        }
      }
    }
    result = v4 + 0x10000;
    if ( mem<u32>(v4 + 43312) )
    {
      v9 = 80.0f;
      if ( mem<u16>(G<s32>(0x805ABDF8) + 131688) )
        mem<f32>(G<s32>(0x805ABDF8) + 131760) = mem<f32>(G<s32>(0x805ABDF8) + 131760) - 80.0f;
      if ( mem<u16>(G<s32>(0x805ABDF8) + 0x2ADE0) )
        mem<f32>(G<s32>(0x805ABDF8) + 0x2ADE0 + 72) = mem<f32>(G<s32>(0x805ABDF8) + 0x2ADE0 + 72) - (f32)v9;
      if ( mem<u16>(G<s32>(0x805ABDF8) + 0x35958) )
        mem<f32>(G<s32>(0x805ABDF8) + 0x35958 + 72) = mem<f32>(G<s32>(0x805ABDF8) + 0x35958 + 72) - (f32)v9;
      result = 0x404D0u;
      if ( mem<u16>(G<s32>(0x805ABDF8) + 0x404D0) )
        mem<f32>(G<s32>(0x805ABDF8) + 0x404D0 + 72) = mem<f32>(G<s32>(0x805ABDF8) + 0x404D0 + 72) - (f32)v9;
    }
    if ( mem<u32>(v4 + 43316) )
    {
      result = 0x20000;
      if ( mem<u16>(G<s32>(0x805ABDF8) + 131688) )
      {
        mem<f32>(G<s32>(0x805ABDF8) + 131760) = mem<f32>(G<s32>(0x805ABDF8) + 131748);
        mem<u16>(G<s32>(0x805ABDF8) + 131732) = 1;
        result = G<s32>(0x805ABDF8);
        mem<u16>(G<s32>(0x805ABDF8) + 131734) = 0;
      }
      mem<u32>(v4 + 43316) = 0;
      if ( mem<u16>(G<s32>(0x805ABDF8) + 0x2ADE0) )
      {
        mem<f32>(G<s32>(0x805ABDF8) + 0x2ADE0 + 72) = mem<f32>(G<s32>(0x805ABDF8) + 0x2ADE0 + 60);
        mem<u16>(G<s32>(0x805ABDF8) + 0x2AE0C) = 1;
        result = G<s32>(0x805ABDF8);
        mem<u16>(G<s32>(0x805ABDF8) + 0x2AE0E) = 0;
      }
      mem<u32>(v4 + 43316) = 0;
      if ( mem<u16>(G<s32>(0x805ABDF8) + 0x35958) )
      {
        mem<f32>(G<s32>(0x805ABDF8) + 0x35958 + 72) = mem<f32>(G<s32>(0x805ABDF8) + 0x35958 + 60);
        mem<u16>(G<s32>(0x805ABDF8) + 0x35984) = 1;
        result = G<s32>(0x805ABDF8);
        mem<u16>(G<s32>(0x805ABDF8) + 0x35986) = 0;
      }
      mem<u32>(v4 + 43316) = 0;
      if ( mem<u16>(G<s32>(0x805ABDF8) + 0x404D0) )
      {
        mem<f32>(G<s32>(0x805ABDF8) + 0x404D0 + 72) = mem<f32>(G<s32>(0x805ABDF8) + 0x404D0 + 60);
        mem<u16>(G<s32>(0x805ABDF8) + 0x404FC) = 1;
        result = G<s32>(0x805ABDF8);
        mem<u16>(G<s32>(0x805ABDF8) + 0x404FE) = 0;
      }
      mem<u32>(v4 + 43316) = 0;
    }
  }
  else if ( !t->at<u8>(24) )
  {
    v5 = 0;
    v6 = 0;
    while ( v5 < mem<u32>(G<s32>(0x805ABDF8) + 614720) )
    {
      b_add_judgment_list( P(t->at<u32>(140)), P(mem<u32>(G<s32>(0x805ABDF8) + v6 + 614724)), mem<s16>(v4 + 8), mem<s16>(v4 + 10), P(&t->at<u8>(40)), 100);
      v6 += 4;
      ++v5;
    }
    mem<u32>(v4 + 43312) = 0;
    mem<u32>(v4 + 43316) = 0;
    ++t->at<u8>(24);
  }
  return;
}

// 801458E4 pl06_waza154__FP7task_st
void pl06_waza154(task_st* t) {
    s32 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;

  v2 = t->at<u32>(140);
  result = G<s32>(0x805ABDF8);
  v4 = G<s32>(0x805ABDF8) + 43896 * v2;
  if ( !mem<u16>(v4 + 238) )
    do_chr_anim(P(mem<u32>(v4 + 252)));
  if ( t->at<u8>(24) == 1 )
  {
    ++t->at<u32>(132);
    while ( 1 )
    {
      result = b_seq(P(&t->at<u8>(40)), P(t), P(t->at<u32>(140)));
      if ( !result )
        break;
      if ( mem<u16>(result + 2) == 49 )
      {
        result = mem<u32>(G<s32>(0x805ABDF8) + 1921636);
        mem<u32>(G<s32>(0x805ABDF8) + 1921636) = P(result - 1);
        break;
      }
    }
  }
  else if ( !t->at<u8>(24) )
  {
    v5 = 0;
    v6 = 0;
    while ( v5 < mem<u32>(G<s32>(0x805ABDF8) + 614720) )
    {
      b_add_judgment_list( P(t->at<u32>(140)), P(mem<u32>(G<s32>(0x805ABDF8) + v6 + 614724)), mem<s16>(v4 + 8), mem<s16>(v4 + 10), P(&t->at<u8>(40)), 100);
      v6 += 4;
      ++v5;
    }
    ++t->at<u8>(24);
  }
  if ( mem<u16>(v4 + 232) == 3 )
    mem<f32>(v4 + 124) = -1291.2358f;
  else
    mem<f32>(v4 + 124) = 0.0f;
  return;
}

// 80145A38 pl06_syokan_free__FP11BTL_FIGHTER
s32 pl06_syokan_free(u8* a1) {
    u32* v1 = nullptr;
    u32* v2 = nullptr;
    f64 v3 = 0;
    u32* v4 = nullptr;
    u32* v5 = nullptr;
    u32* v6 = nullptr;
    u32* v7 = nullptr;
    u32* v8 = nullptr;

  if ( mem<u32>(a1 + 584) )
    a1[48] = 1;
  switch ( mem<u32>(a1 + 43252) )
  {
    case 0x9A:
      v1 = P(mem<u32>(a1 + 42652));
      mem<u32>(v1 + (1)) = 0;
      mem<u32>(v1) = 0;
      break;
    case 0x9D:
      v2 = P(mem<u32>(a1 + 42652));
      v3 = 0.0f;
      mem<u32>(v2 + (1)) = 0;
      mem<u32>(v2) = 0;
      v4 = P(mem<u32>(a1 + 42656));
      mem<u32>(v4 + (1)) = 0;
      mem<u32>(v4) = 0;
      v5 = P(mem<u32>(a1 + 42660));
      mem<u32>(v5 + (1)) = 0;
      mem<u32>(v5) = 0;
      mem<u32>(a1 + 43320) = 2;
      mem<f32>(a1 + 64) = v3;
      mem<f32>(a1 + 76) = v3;
      break;
    case 0x9E:
      v6 = P(mem<u32>(a1 + 43376));
      mem<u32>(v6 + (1)) = 0;
      mem<u32>(v6) = 0;
      mem<u32>(a1 + 43364) = 2;
      break;
    case 0xA0:
      v7 = P(mem<u32>(a1 + 42652));
      mem<u32>(v7 + (1)) = 0;
      mem<u32>(v7) = 0;
      mem<u32>(a1 + 43320) = 2;
      break;
    default:
      break;
  }
  v8 = P(mem<u32>(a1 + 252));
  mem<u32>(v8 + (1)) = 0;
  mem<u32>(v8) = 0;
  mem<f32>(a1 + 208) = mem<f32>(gc<u8>(0x8032BBB8));
  mem<f32>(a1 + 228) = mem<f32>(gc<u8>(0x8032BBBC));
  mem<f32>(a1 + 204) = mem<f32>(gc<u8>(0x8032BB84));
  return (s32)a1;
}

// 80145B34 pl06_syokan_alloc__FP11BTL_FIGHTER
s32 pl06_syokan_alloc(u8* a1) {
    u64 v2 = 0;
    u64 v3 = 0;
    u64 v4 = 0;
    u64 v5 = 0;
    s32 boss_id__Fv = 0;
    u64 v7 = 0;
    f64 v8 = 0;
    u64 v9 = 0;
    u64 v10 = 0;
    u64 v11 = 0;
    s32 v12 = 0;
    u8* v13 = nullptr;
    f64 v14 = 0;
    f64 v15 = 0;
    f64 v16 = 0;
    f64 v17 = 0;
    u64 v18 = 0;
    u64 v19 = 0;
    f64 v20 = 0;
    u64 v21 = 0;
    u64 v22 = 0;
    u64 v23 = 0;
    f64 v24 = 0;
    f64 v25 = 0;
    f64 v26 = 0;
    f64 v27 = 0;
    u64 v28 = 0;
    s32 result = 0;

  a1[48] = 0;
  switch ( mem<u32>(a1 + 43252) )
  {
    case 0x9A:
      mem<u32>(a1 + 43256) = 22;
      v2 = name2id("e16_pl");
      mem<u32>(a1 + 252) = P(alloc_chr_info(v2));
      mem<u16>(mem<u32>(a1 + 252) + 8) = 0;
      mem<u16>(mem<u32>(a1 + 252) + 12) = 0;
      mem<u16>(mem<u32>(a1 + 252) + 14) = 1;
      set_chr_anim(P(mem<u32>(a1 + 252)));
      v3 = name2id("b_wjdj01");
      mem<u32>(a1 + 42652) = P(alloc_chr_info(v3));
      mem<u16>(mem<u32>(a1 + 42652) + 8) = 0;
      mem<u16>(mem<u32>(a1 + 42652) + 12) = 0;
      mem<u16>(mem<u32>(a1 + 42652) + 14) = 1;
      set_chr_anim(P(mem<u32>(a1 + 42652)));
      mem<u32>(a1 + 42616) = P(a1 + 43264);
      b_set_camera3(161, 1, P(mem<u32>(G<s32>(0x805ABDF8) + 614716)), mem<s16>(a1 + 12));
      break;
    case 0x9B:
      mem<u32>(a1 + 43256) = 23;
      v4 = name2id("e17_pl");
      mem<u32>(a1 + 252) = P(alloc_chr_info(v4));
      mem<u16>(mem<u32>(a1 + 252) + 8) = 0;
      mem<u16>(mem<u32>(a1 + 252) + 12) = 0;
      mem<u16>(mem<u32>(a1 + 252) + 14) = 1;
      set_chr_anim(P(mem<u32>(a1 + 252)));
      b_set_camera4(218, 1, P(mem<u32>(G<s32>(0x805ABDF8) + 614716)), mem<s16>(a1 + 12));
      break;
    case 0x9C:
      mem<u32>(a1 + 43256) = 25;
      v5 = name2id("e19_pl");
      mem<u32>(a1 + 252) = P(alloc_chr_info(v5));
      mem<u16>(mem<u32>(a1 + 252) + 8) = 0;
      mem<u16>(mem<u32>(a1 + 252) + 12) = 0;
      mem<u16>(mem<u32>(a1 + 252) + 14) = 1;
      set_chr_anim(P(mem<u32>(a1 + 252)));
      boss_id__Fv = b_get_boss_id();
      if ( boss_id__Fv == 37 || boss_id__Fv == 62 || boss_id__Fv == 29 || boss_id__Fv == 30 )
        b_set_camera3(88, 1, P(mem<u32>(G<s32>(0x805ABDF8) + 614716)), mem<s16>(a1 + 12));
      else
        b_set_camera3(165, 1, P(mem<u32>(G<s32>(0x805ABDF8) + 614716)), mem<s16>(a1 + 12));
      if ( (mem<u16>(G<s32>(0x805ABDF8) + 131688) & 1) != 0 )
        mem<u16>(G<s32>(0x805ABDF8) + 131692) = 1;
      if ( (mem<u16>(G<s32>(0x805ABDF8) + 0x2ADE0) & 1) != 0 )
        mem<u16>(G<s32>(0x805ABDF8) + 0x2ADE0 + 4) = 1;
      if ( (mem<u16>(G<s32>(0x805ABDF8) + 0x35958) & 1) != 0 )
        mem<u16>(G<s32>(0x805ABDF8) + 0x35958 + 4) = 1;
      if ( (mem<u16>(G<s32>(0x805ABDF8) + 0x404D0) & 1) != 0 )
        mem<u16>(G<s32>(0x805ABDF8) + 0x404D0 + 4) = 1;
      break;
    case 0x9D:
      mem<u32>(a1 + 43256) = 26;
      v7 = name2id("e1a_pl");
      mem<u32>(a1 + 252) = P(alloc_chr_info(v7));
      mem<u16>(mem<u32>(a1 + 252) + 8) = 0;
      mem<u16>(mem<u32>(a1 + 252) + 12) = 0;
      mem<u16>(mem<u32>(a1 + 252) + 14) = 1;
      set_chr_anim(P(mem<u32>(a1 + 252)));
      v8 = -1500.0f;
      mem<f32>(a1 + 64) = -1500.0f;
      mem<f32>(a1 + 76) = v8;
      v9 = name2id("B_MJED00");
      mem<u32>(a1 + 42652) = P(alloc_chr_info(v9));
      v10 = name2id("B_MJED01");
      mem<u32>(a1 + 42656) = P(alloc_chr_info(v10));
      v11 = name2id("B_MJED02");
      v12 = 0;
      mem<u32>(a1 + 42660) = P(alloc_chr_info(v11));
      v13 = P(a1);
      do
      {
        mem<u16>(at<u32>(v13, 42652) + 8) = 0;
        mem<u32>(at<u32>(v13, 42652) + 12) = 1;
        set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v13) + 42652)));
        ++v12;
        v13 += 4;
      }
      while ( v12 < 3 );
      v14 = 0.0f;
      v15 = 0.0f;
      v16 = 1.0f;
      v17 = 0.0f;
      mem<u32>(a1 + 43320) = 1;
      make_efc(235, P(a1 + 156), P(a1 + 43320), P(a1 + 42600), 0, v14, v15, v17, v16);
      make_efc(236, P(a1 + 156), P(a1 + 43320), P(a1 + 42600), 0, 0.0f, 0.0f, 0.0f, 1.0f);
      make_efc(237, P(a1 + 156), P(a1 + 43320), P(a1 + 42600), 0, 0.0f, 0.0f, 0.0f, 1.0f);
      b_set_camera4(222, 1, P(mem<u32>(G<s32>(0x805ABDF8) + 614716)), mem<s16>(a1 + 12));
      break;
    case 0x9E:
      mem<u32>(a1 + 43256) = 28;
      v18 = name2id("e1c_pl");
      mem<u32>(a1 + 252) = P(alloc_chr_info(v18));
      mem<u16>(mem<u32>(a1 + 252) + 8) = 2;
      mem<u16>(mem<u32>(a1 + 252) + 12) = 1;
      mem<u16>(mem<u32>(a1 + 252) + 14) = 0;
      set_chr_anim(P(mem<u32>(a1 + 252)));
      mem<u16>(a1 + 238) = 2;
      mem<u16>(a1 + 43430) = 1;
      v19 = name2id("e1c_2");
      mem<u32>(a1 + 43376) = P(alloc_chr_info(v19));
      mem<u16>(mem<u32>(a1 + 43376) + 8) = 0;
      mem<u16>(mem<u32>(a1 + 43376) + 12) = 0;
      mem<u16>(mem<u32>(a1 + 43376) + 14) = 0;
      set_chr_anim(P(mem<u32>(a1 + 43376)));
      mem<u16>(a1 + 43428) = 18;
      v20 = 0.0f;
      mem<u32>(a1 + 43364) = 1;
      make_efc(210, P(a1 + 156), P(a1 + 43364), P(mem<u32>(a1 + 252)), 0, v20, v20, v20, 1.0f);
      b_set_camera4(226, 1, P(mem<u32>(G<s32>(0x805ABDF8) + 614716)), mem<s16>(a1 + 12));
      break;
    case 0x9F:
      mem<u32>(a1 + 43256) = 38;
      v21 = name2id("e26_pl");
      mem<u32>(a1 + 252) = P(alloc_chr_info(v21));
      mem<u16>(mem<u32>(a1 + 252) + 8) = 0;
      mem<u16>(mem<u32>(a1 + 252) + 12) = 0;
      mem<u16>(mem<u32>(a1 + 252) + 14) = 1;
      set_chr_anim(P(mem<u32>(a1 + 252)));
      b_set_camera3(166, 1, P(mem<u32>(G<s32>(0x805ABDF8) + 614716)), mem<s16>(a1 + 12));
      break;
    case 0xA0:
      mem<u32>(a1 + 43256) = 40;
      v22 = name2id("e28_pl");
      mem<u32>(a1 + 252) = P(alloc_chr_info(v22));
      mem<u16>(mem<u32>(a1 + 252) + 8) = 0;
      mem<u16>(mem<u32>(a1 + 252) + 12) = 0;
      mem<u16>(mem<u32>(a1 + 252) + 14) = 1;
      set_chr_anim(P(mem<u32>(a1 + 252)));
      v23 = name2id("B_RFGD01");
      mem<u32>(a1 + 42652) = P(alloc_chr_info(v23));
      mem<u16>(mem<u32>(a1 + 42652) + 8) = 0;
      mem<u16>(mem<u32>(a1 + 42652) + 12) = 0;
      mem<u16>(mem<u32>(a1 + 42652) + 14) = 1;
      set_chr_anim(P(mem<u32>(a1 + 42652)));
      v24 = 0.0f;
      v25 = 0.0f;
      v26 = 1.0f;
      v27 = 0.0f;
      mem<u32>(a1 + 43320) = 1;
      make_efc(247, P(a1 + 156), P(a1 + 43320), P(a1 + 42600), 0, v24, v25, v27, v26);
      b_set_camera4(239, 1, P(mem<u32>(G<s32>(0x805ABDF8) + 614716)), mem<s16>(a1 + 12));
      break;
    case 0xA1:
      mem<u32>(a1 + 43256) = 39;
      v28 = name2id("e27_pl");
      mem<u32>(a1 + 252) = P(alloc_chr_info(v28));
      mem<u16>(mem<u32>(a1 + 252) + 8) = 0;
      mem<u16>(mem<u32>(a1 + 252) + 12) = 0;
      mem<u16>(mem<u32>(a1 + 252) + 14) = 1;
      set_chr_anim(P(mem<u32>(a1 + 252)));
      b_set_camera4(239, 1, P(mem<u32>(G<s32>(0x805ABDF8) + 614716)), mem<s16>(a1 + 12));
      break;
    default:
      break;
  }
  mem<u32>(a1 + 42648) = P(mem<u32>(a1 + 252));
  result = (s32)((gc<u8>(0x8031D2F0) + 4 * (26 * mem<u32>(a1 + 43256))));
  mem<f32>(a1 + 208) = mem<f32>(result + 72);
  mem<f32>(a1 + 228) = mem<f32>(result + 76);
  mem<f32>(a1 + 204) = mem<f32>(result + 68);
  return result;
}

// 801461F8 pl06_hyper_mode_status_set__FP11BTL_FIGHTER
s32 pl06_hyper_mode_status_set(u8* a1) {
    s32 v2 = 0;
    s32 result = 0;

  if ( mem<u16>(a1 + 6) != 13 )
    b_speed_reel_cheange_req();
  v2 = mem<u32>(a1 + 584);
  if ( v2 == 1 )
  {
    mem<u32>(a1 + 356) = P(200 * mem<u32>(a1 + 356) / 100);
    mem<u32>(a1 + 368) = P(75 * mem<u32>(a1 + 368) / 100);
    mem<u32>(a1 + 372) = 70;
    mem<u32>(a1 + 376) = 100;
    mem<u32>(a1 + 380) = 0;
    mem<u32>(a1 + 384) = 0;
    mem<u32>(a1 + 388) = 50;
    mem<u32>(a1 + 492) = 0;
    mem<u32>(a1 + 496) = 0;
    mem<u32>(a1 + 396) = 0;
    mem<u32>(a1 + 400) = 0;
    mem<u32>(a1 + 404) = 0;
    mem<u32>(a1 + 408) = 0;
    mem<u32>(a1 + 416) = 6;
    mem<u32>(a1 + 420) = 6;
    mem<u32>(a1 + 424) = 6;
    mem<u32>(a1 + 428) = 6;
    mem<u32>(a1 + 432) = 2;
    mem<u32>(a1 + 436) = 2;
    mem<u32>(a1 + 440) = 2;
    mem<u32>(a1 + 444) = 10;
    mem<u32>(a1 + 448) = 10;
    mem<u32>(a1 + 452) = 10;
    mem<u32>(a1 + 456) = 10;
    mem<u32>(a1 + 460) = 10;
    mem<u32>(a1 + 464) = 10;
    mem<u32>(a1 + 468) = 10;
    mem<u32>(a1 + 472) = 10;
    mem<u32>(a1 + 476) = 10;
    mem<u32>(a1 + 480) = 10;
    mem<u32>(a1 + 484) = 10;
    mem<u32>(a1 + 488) = 10;
    mem<u16>(a1 + 42784) = 14;
  }
  else if ( !v2 )
  {
    btl_pl_le_reset(P(a1));
    mem<u32>(a1 + 42828) = P(mem<u32>(a1 + 42832));
    mem<u16>(a1 + 42784) = 6;
  }
  if ( mem<s32>(a1 + 344) > 9999 )
    mem<u32>(a1 + 344) = 9999;
  result = mem<u32>(a1 + 344);
  if ( mem<u32>(a1 + 336) > result )
    mem<u32>(a1 + 336) = P(result);
  return result;
}

// 8014637C p06_act_trg_disp__FP7task_st
void p06_act_trg_disp(task_st* t) {
    alignas(8) u8 frame_[2552] = {};  // original stack layout
    MATRIX (&v10)[48] = *reinterpret_cast<MATRIX (*)[48]>(frame_ + 8);
    MATRIX (&v11)[52] = *reinterpret_cast<MATRIX (*)[52]>(frame_ + 56);
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    u32 v5 = 0;
    s32 result = 0;
    s32 v7 = 0;
    char* v8 = nullptr;
    u64 v9 = 0;

  v2 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(t->at<u32>(12) + 140);
  v3 = mem<u32>(v2 + 16);
  v4 = mem<u32>(v2 + 24);
  v5 = mem<u32>(v2 + 32);
  if ( b_disp_task_kill_check(P((u8*)v2)) )
    return kill_task(P(t));
  result = b_obj_disp_check(P((u8*)v2));
  if ( result )
  {
    result = (s32)(gc<u8>(0x8031D2F0));
    v7 = mem<u32>(v2 + 43252);
    v8 = P((char*)mem<u32>(gc<u8>(0x8031D2F0) + 4 * (26 * mem<u32>(v2 + 43256))));
    if ( v7 == 157 )
      { btl_normal_disp(P((u8*)v2), P(v8), P(v8), P(v8)); return; }
    if ( v7 < 157 )
    {
      if ( v7 != 155 )
      {
        if ( v7 >= 155 )
        {
          btl_normal_disp(P((u8*)v2), P(v8), P(v8), P(v8));
          btl_normal_disp(P((u8*)v2), "e19_h", "e19_wakh", nullptr);
          { btl_normal_disp(P((u8*)v2), "e19_k", "e19_wakk", nullptr); return; }
        }
        else if ( v7 >= 154 )
        {
          btl_normal_disp(P((u8*)v2), P(v8), P(v8), P(v8));
          mul_matrix( P((u8*)(v2 + 156)), P((u8*)(mem<u32>(v2 + 252) + 936)), P((u8*)(v2 + 43264)));
          return mul_matrix( P((u8*)(v2 + 43264)), P((u8*)(mem<u32>(v2 + 42652) + 840)), P((u8*)(v2 + 43264)));
        }
        return;
      }
      { btl_normal_disp(P((u8*)v2), P(v8), P(v8), P(v8)); return; }
    }
    if ( v7 >= 162 )
      return;
    if ( v7 >= 159 )
      { btl_normal_disp(P((u8*)v2), P(v8), P(v8), P(v8)); return; }
    btl_normal_disp( P((u8*)v2), "e1c_3", P(v8), P((char*)mem<u32>(gc<u8>(0x8031D2F0) + 4 * (26 * mem<u32>(v2 + 43256)))));
    if ( mem<u16>(v2 + 43430) )
      btl_normal_disp(P((u8*)v2), "e1c_4", nullptr, nullptr);
    unit_matrix(P(v11));
    mul_matrix( P((u8*)(v2 + 156)), P((u8*)(mem<u32>(v2 + 252) + 48 * mem<s16>(v2 + 43428) + 792)), P((u8*)(v2 + 43380)));
    get_bone_matrix(P(v10), P(mem<u32>(v2 + 252)), mem<s16>(v2 + 43428));
    mul_matrix(P((u8*)(v2 + 43380)), P(v10), P((u8*)(v2 + 43380)));
    mul_matrix(P((u8*)(v2 + 43380)), P(v11), P((u8*)(v2 + 43380)));
    v9 = name2id("e1c_2");
    return disp_eob_extra( P((u8*)(v2 + 43380)), P((u8*)(mem<u32>(v2 + 43376) + 3864)), v9, v5, v3, v4, P((u8*)(v2 + 48)));
  }
  return;
}

// 801465BC b_pl06_act_trg_lv_check__Fi
s32 b_pl06_act_trg_lv_check(s32 a1) {
    s32* v1 = nullptr;
    s32 v2 = 0;
    s32 v3 = 0;

  switch ( a1 )
  {
    case 26:
      a1 = (s32)&g_frameCount;
      if ( (G<s16>(0x804A3280) & 8) == 0 )
        G<s16>(0x804A328E) |= 8u;
      break;
    case 27:
    case 29:
    case 30:
    case 31:
    case 32:
    case 33:
    case 34:
    case 35:
    case 36:
    case 37:
      return a1;
    case 28:
      a1 = (s32)&g_frameCount;
      if ( (G<s16>(0x804A3280) & 0x10) == 0 )
        G<s16>(0x804A328E) |= 0x10u;
      break;
    case 38:
      a1 = (s32)&g_frameCount;
      if ( (G<s16>(0x804A3280) & 0x20) == 0 )
        G<s16>(0x804A328E) |= 0x20u;
      break;
    case 39:
      a1 = (s32)&g_frameCount;
      if ( (G<s16>(0x804A3280) & 0x80) == 0 )
        G<s16>(0x804A328E) |= 0x80u;
      break;
    case 40:
      a1 = (s32)&g_frameCount;
      if ( (G<s16>(0x804A3280) & 0x40) == 0 )
      {
        v1 = P(&g_frameCount);
        v2 = 0;
        v3 = G<u8>(0x804A3294);
        if ( G<u8>(0x804A3294) > 0 )
        {
          do
          {
            if ( mem<u8>(reinterpret_cast<u8*>(v1) + 4661) == 6 )
              break;
            v1 = P((s32*)((char*)v1 + 1));
            ++v2;
            --v3;
          }
          while ( v3 );
        }
        if ( v2 == G<u8>(0x804A3294) )
        {
          G<s16>(0x804A3280) |= 0x40u;
        }
        else
        {
          G<s16>(0x804A328E) |= 0x40u;
          a1 = (s32)&g_frameCount;
        }
      }
      break;
  }
  return a1;
}

// 801466E4 b_pl06_act_trg_lv_init__Fv
s32 b_pl06_act_trg_lv_init() {
  G<s16>(0x804A3280) = 7;
  return (s32)&g_frameCount;
}

// 801466F8 p06_disp_task__FP7task_st
void p06_disp_task(task_st* t) {
    u8* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    u32 v8 = 0;
    u32 v9 = 0;
    s32 result = 0;
    char* v11 = nullptr;
    bool v12 = 0;
    char* v13 = nullptr;
    u64 v14 = 0;
    u64 v15 = 0;
    u64 v16 = 0;
    u64 v17 = 0;
    u64 v18 = 0;
    u64 v19 = 0;
    u8* v20 = nullptr;
    s32 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    char* v25 = nullptr;
    u64 v26 = 0;
    u64 v27 = 0;

  v2 = P(&t->at<u8>(24));
  v3 = t->at<u32>(12);
  v4 = v3 + 24;
  v5 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(v3 + 140);
  v6 = mem<u32>(v5 + 16);
  v7 = mem<u32>(v5 + 24);
  v8 = mem<u32>(v5 + 36);
  v9 = mem<u32>(v5 + 32);
  if ( b_disp_task_kill_check(P((u8*)v5)) )
    return kill_task(P(t));
  if ( mem<u32>(v5 + 43248) )
    return p06_act_trg_disp(P(t));
  result = b_obj_disp_check(P((u8*)v5));
  if ( result )
  {
    v12 = b_lod_check(P((u8*)v5)) == 0;
    v11 = P("b_p06s_o");
    if ( !v12 )
      v11 = P((char*)gc<u8>(0x805B391C));
    v13 = P(v11);
    if ( (mem<u8>(v5 + 48) & 1) != 0 )
      v13 = nullptr;
    if ( b_lod_check(P((u8*)v5)) )
    {
      if ( mem<u32>(v5 + 584) )
      {
        v14 = name2id("b_p06");
        disp_eob_extra( P((u8*)(v5 + 156)), P((u8*)(mem<u32>(v5 + 252) + 3864)), v14, 0x8080FFFF, v6, v7, P((u8*)(v5 + 48)));
        v15 = name2id("b_p06_s");
        disp_eob_extra( P((u8*)(v5 + 156)), P((u8*)(mem<u32>(v5 + 252) + 3864)), v15, v8, 17, -1, nullptr);
      }
      else
      {
        btl_normal_disp(P((u8*)v5), "b_p06", P(v13), "b_p06_s");
      }
    }
    else if ( mem<u32>(v5 + 584) )
    {
      v16 = name2id("b_p06s");
      disp_eob_extra( P((u8*)(v5 + 156)), P((u8*)(mem<u32>(v5 + 252) + 3864)), v16, 0x8080FFFF, v6, v7, P((u8*)(v5 + 48)));
      v17 = name2id("b_p06_s");
      disp_eob_extra( P((u8*)(v5 + 156)), P((u8*)(mem<u32>(v5 + 252) + 3864)), v17, v8, 17, -1, nullptr);
    }
    else
    {
      btl_normal_disp(P((u8*)v5), "b_p06s", P(v13), "b_p06_s");
    }
    if ( mem<u32>(v5 + 584) )
    {
      v19 = name2id("b_p06_f0");
      disp_eob_extra( P((u8*)(v5 + 156)), P((u8*)(mem<u32>(v5 + 252) + 3864)), v19, 0x8080FFFF, v6, v7, P((u8*)(v5 + 48)));
    }
    else
    {
      v18 = name2id("b_p06_f0");
      disp_eob_extra( P((u8*)(v5 + 156)), P((u8*)(mem<u32>(v5 + 252) + 3864)), v18, v9, v6, v7, P((u8*)(v5 + 48)));
    }
    if ( mem<u32>(v5 + 584) )
    {
      result = -2139029504;
      v9 = -2139029505;
    }
    if ( mem<u32>(v5 + 52) )
    {
      v20 = P(v2);
      v21 = v4;
      v22 = v4;
      v23 = 0;
      v24 = 0;
      do
      {
        mul_matrix( P((u8*)(v5 + 156)), P((u8*)(mem<u32>(v5 + 252) + 48 * mem<s16>(v21 + 140) + 792)), P(v20 + 128));
        v25 = P(((gc<u8>(0x80354E70) + 4 * (4 * mem<s16>(v4 + 138))))[v24]);
        if ( v25 )
        {
          v26 = name2id(P(v25));
          disp_eob_extra( P(v20 + 128), P((u8*)(mem<u32>(v22 + 128) + 3864)), v26, v9, v6, v7, P((u8*)(v5 + 48)));
        }
        result = (s32)((gc<u8>(0x80354E70) + 4 * (4 * mem<s16>(v4 + 138))))[v24 + 1];
        if ( result )
        {
          v27 = name2id(P((char*)result));
          disp_eob_extra( P(v20 + 128), P((u8*)(mem<u32>(v22 + 128) + 3864)), v27, v8, 17, -1, nullptr);
        }
        ++v23;
        v21 += 2;
        v24 += 2;
        v22 += 4;
        v20 += 48;
      }
      while ( v23 < 2 );
    }
  }
  return;
}

// 80146A68 p06_view_task__FP7task_st
void p06_view_task(task_st* t) {
    u8* v1 = nullptr;
    s32 v2 = 0;
    u64 v3 = 0;
    s32 v4 = 0;
    u16* v5 = nullptr;
    u8* v6 = nullptr;
    s32 v7 = 0;
    s32 v8 = 0;
    char* v9 = nullptr;
    u64 v10 = 0;
    u32* v11 = nullptr;
    u32* v12 = nullptr;
    u32* v13 = nullptr;
    u64 v14 = 0;
    u64 v15 = 0;
    u64 v16 = 0;
    s32 v17 = 0;
    u8* v18 = nullptr;
    u8* v19 = nullptr;
    s32 v20 = 0;
    u8* v21 = nullptr;
    u64 v22 = 0;
    u32 a1 = reinterpret_cast<u32>(t);

  v1 = P(a1 + 24);
  v2 = (s8)mem<u8>(a1 + 24);
  if ( v2 == 1 )
  {
    a1 = P(mem<u32>(a1 + 256));
    if ( mem<u32>(a1) )
    {
      if ( mem<u32>(a1) == 2 )
      {
        v11 = P(mem<u32>(reinterpret_cast<u8*>(v1) + 204));
        mem<u32>(v11 + (1)) = 0;
        mem<u32>(v11) = 0;
        if ( mem<u32>(gc<u8>(0x80354E70) + 4 * (4 * at<s16>(v1, 218))) )
        {
          v12 = P(mem<u32>(reinterpret_cast<u8*>(v1) + 208));
          mem<u32>(v12 + (1)) = 0;
          mem<u32>(v12) = 0;
        }
        if ( mem<u32>(gc<u8>(0x80354E70) + 4 * (4 * at<s16>(v1, 218) + 2)) )
        {
          v13 = P(mem<u32>(reinterpret_cast<u8*>(v1) + 212));
          mem<u32>(v13 + (1)) = 0;
          mem<u32>(v13) = 0;
        }
        a1 = P((u32)*v1);
        *v1 = (u8)a1 + 1;
      }
      else
      {
        do_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v1) + 204)));
        v14 = name2id("b_p06");
        disp_eob_extra( P(mem<u32>(reinterpret_cast<u8*>(v1) + 224)), P((u8*)(at<u32>(v1, 204) + 3864)), v14, 0xFFFFFFFF, -17, 13, nullptr);
        v15 = name2id("b_p06_o");
        disp_eob_extra( P(mem<u32>(reinterpret_cast<u8*>(v1) + 224)), P((u8*)(at<u32>(v1, 204) + 3864)), v15, 0xFFFFFFFF, -17, 12, nullptr);
        v16 = name2id("b_p06_f0");
        disp_eob_extra( P(mem<u32>(reinterpret_cast<u8*>(v1) + 224)), P((u8*)(at<u32>(v1, 204) + 3864)), v16, 0xFFFFFFFF, -17, 13, nullptr);
        v17 = 0;
        v18 = P(v1);
        v19 = P(v1);
        v20 = 0;
        v21 = P(v1);
        do
        {
          mul_matrix( P(mem<u32>(reinterpret_cast<u8*>(v1) + 224)), P((u8*)(at<u32>(v1, 204) + 48 * at<s16>(v19, 220) + 792)), P(v18 + 236));
          a1 = P((u32)((gc<u8>(0x80354E70) + 4 * (4 * at<s16>(v1, 218))))[v20]);
          if ( a1 )
          {
            v22 = name2id(P((char*)a1));
            disp_eob_extra( P(v18 + 236), P((u8*)(at<u32>(v21, 208) + 3864)), v22, 0xFFFFFFFF, -17, 13, nullptr);
          }
          ++v17;
          v19 += 2;
          v20 += 2;
          v21 += 4;
          v18 += 48;
        }
        while ( v17 < 2 );
      }
    }
  }
  else if ( v2 >= 1 )
  {
    if ( v2 < 3 )
    {
      mem<u32>(mem<u32>(a1 + 256)) = 3;
      return kill_task(P(a1));
    }
  }
  else if ( v2 >= 0 )
  {
    v3 = name2id("b_p06");
    at<u32>(v1, 204) = P(alloc_chr_info(v3));
    v4 = 44 * G<s16>(0x804A3258);
    at<u32>(v1, 64) = P(at<u32>(v1, 204));
    at<u32>(v1, 28) = P(at<u32>(v1, 224));
    at<u16>(v1, 200) = 6;
    v5 = P((u16*)((char*)(gc<u8>(0x8034550C)) + v4));
    at<u16>(v1, 202) = P(mem<u32>((char*)(gc<u8>(0x8034550C)) + v4));
    mem<u16>(at<u32>(v1, 204) + 8) = 0;
    mem<u16>(at<u32>(v1, 204) + 12) = 0;
    mem<u16>(at<u32>(v1, 204) + 14) = 1;
    set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v1) + 204)));
    v6 = P(v1);
    v7 = 0;
    at<u16>(v1, 218) = P(mem<u16>(v5) - 40);
    v8 = 0;
    do
    {
      v9 = P(((gc<u8>(0x80354E70) + 4 * (4 * at<s16>(v1, 218))))[v8]);
      if ( v9 )
      {
        v10 = name2id(P(v9));
        at<u32>(v6, 208) = P(alloc_chr_info(v10));
        at<u16>(v1, 216) = 0;
        mem<u16>(at<u32>(v6, 208) + 8) = P(at<u16>(v1, 216));
        mem<u16>(at<u32>(v6, 208) + 12) = 0;
        mem<u16>(at<u32>(v6, 208) + 14) = 1;
        set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v6) + 208)));
      }
      ++v7;
      v6 += 4;
      v8 += 2;
    }
    while ( v7 < 2 );
    at<u16>(v1, 220) = 29;
    at<u16>(v1, 222) = 21;
    a1 = P((u32)*v1);
    *v1 = (u8)a1 + 1;
  }
  return;
}

// 80146DA8 sub_80146DA8
s32 sub_80146DA8(s32 a1, s32 a2, s32 a3) {
    u32* result = nullptr;

  result = P((u32*)b_make_task(p06_view_task, nullptr, 0x242A0200u));
  mem<u32>(result + (62)) = P(a1);
  mem<u32>(result + (64)) = P(a2);
  mem<u32>(result + (63)) = P(a3);
  return P(result);
}

// 80146E10 sub_80146E10
s32 sub_80146E10(s32 result) {
    u32* v1 = nullptr;
    u32* v2 = nullptr;

  if ( mem<u32>(gc<u8>(0x80354E70) + 4 * (4 * mem<s16>(result + 162))) )
  {
    v1 = P(mem<u32>(result + 152));
    mem<u32>(v1 + (1)) = 0;
    mem<u32>(v1) = 0;
  }
  if ( mem<u32>(gc<u8>(0x80354E70) + 4 * (4 * mem<s16>(result + 162) + 2)) )
  {
    v2 = P(mem<u32>(result + 156));
    mem<u32>(v2 + (1)) = 0;
    mem<u32>(v2) = 0;
  }
  return result;
}

// 80146E64 pl06_chr_alloc__FP7task_st
void pl06_chr_alloc(task_st* t) {
    s32 v1 = 0;
    u64 v2 = 0;

  v1 = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(140);
  v2 = name2id("b_p06");
  mem<u32>(v1 + 252) = P(alloc_chr_info(v2));
  mem<u32>(v1 + 42648) = P(mem<u32>(v1 + 252));
  mem<u16>(v1 + 42840) = P(mem<u32>((u32)((gc<u8>(0x80345508))) + 4 * (11 * mem<u32>(v1 + 508) + 2)));
  mem<u16>(v1 + 42842) = P(mem<u16>(v1 + 512));
  mem<u16>(v1 + 42844) = P(mem<u16>(v1 + 514));
  mem<u16>(v1 + 42848) = 168;
  mem<u16>(v1 + 42850) = 50;
  mem<u16>(v1 + 42852) = 50;
  mem<u32>(v1 + 42888) = 0;
  return;
}

// 80146F04 sub_80146F04
s32 sub_80146F04(s32 a1) {
    u32* result = nullptr;

  result = P(mem<u32>(G<s32>(0x805ABDF8) + 43896 * mem<u32>(a1 + 140) + 252));
  mem<u32>(result + (1)) = 0;
  mem<u32>(result) = 0;
  return P(result);
}

// 80146F30 pl06_task_init__FP7task_st
void pl06_task_init(task_st* t) {
    u8* v2 = nullptr;
    s32 v3 = 0;
    u64 v4 = 0;
    s16 pl_fwmt__FP11BTL_FIGHTER = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    u8* v8 = nullptr;
    char* v9 = nullptr;
    u64 v10 = 0;

  v2 = P(&t->at<u8>(24));
  v3 = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(140);
  v4 = name2id("b_p06");
  mem<u32>(v3 + 252) = P(alloc_chr_info(v4));
  mem<u32>(v3 + 42648) = P(mem<u32>(v3 + 252));
  mem<u16>(v3 + 42840) = P(mem<u32>((u32)((gc<u8>(0x80345508))) + 4 * (11 * mem<u32>(v3 + 508) + 2)));
  mem<u16>(v3 + 42842) = P(mem<u16>(v3 + 512));
  mem<u16>(v3 + 42844) = P(mem<u16>(v3 + 514));
  mem<u16>(v3 + 42848) = 168;
  mem<u16>(v3 + 42850) = 50;
  mem<u16>(v3 + 42852) = 50;
  mem<u32>(v3 + 42888) = 0;
  pl_fwmt__FP11BTL_FIGHTER = b_get_pl_fwmt(P((u8*)v3));
  mem<u16>(v3 + 234) = P(pl_fwmt__FP11BTL_FIGHTER);
  mem<u16>(v3 + 232) = P(pl_fwmt__FP11BTL_FIGHTER);
  mem<u16>(mem<u32>(v3 + 252) + 8) = P(mem<u16>(v3 + 232));
  mem<u16>(mem<u32>(v3 + 252) + 12) = 0;
  mem<u16>(mem<u32>(v3 + 252) + 14) = 1;
  set_chr_anim(P(mem<u32>(v3 + 252)));
  v6 = 0;
  v7 = 0;
  v8 = P(v2);
  at<u16>(v2, 138) = P(mem<u32>((u32)((gc<u8>(0x80345508))) + 4 * (11 * mem<u32>(v3 + 508) + 1)) - 40);
  do
  {
    v9 = P(((gc<u8>(0x80354E70) + 4 * (4 * at<s16>(v2, 138))))[v7]);
    if ( v9 )
    {
      v10 = name2id(P(v9));
      at<u32>(v8, 128) = P(alloc_chr_info(v10));
      at<u16>(v2, 136) = 0;
      mem<u16>(at<u32>(v8, 128) + 8) = P(at<u16>(v2, 136));
      mem<u16>(at<u32>(v8, 128) + 12) = 0;
      mem<u16>(at<u32>(v8, 128) + 14) = 1;
      set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v8) + 128)));
    }
    ++v6;
    v8 += 4;
    v7 += 2;
  }
  while ( v6 < 2 );
  at<u16>(v2, 140) = 29;
  at<u16>(v2, 142) = 21;
  mem<u32>(v3 + 52) = 1;
  b_make_task(p06_disp_task, P(t), 0x24270200u);
  mem<u16>(v3 + 6) = 0;
  mem<u32>(t) = reinterpret_cast<u32>(&player_task);
  return;
}
