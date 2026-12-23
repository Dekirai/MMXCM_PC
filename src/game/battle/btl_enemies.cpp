// btl_em.o, btl_em00.o, btl_em01.o, btl_em03.o, btl_em07.o, btl_em08.o, btl_em0a.o, btl_em0c.o, btl_em0e.o, btl_em0f.o, btl_em10.o, btl_em13.o, btl_em14.o, btl_em15.o, btl_em16.o, btl_em17.o, btl_em18.o, btl_em19.o, btl_em1a.o, btl_em1b.o, btl_em1c.o, btl_em1f.o, btl_em20.o, btl_em21.o, btl_em22.o, btl_em23.o, btl_em24.o, btl_em25.o, btl_em26.o, btl_em27.o, btl_em28.o, btl_em2b.o, btl_em2e.o, btl_em2f.o, btl_em31.o, btl_em32.o, btl_em33.o, btl_em34.o, btl_em35.o, btl_em37.o, btl_em39.o, btl_em44.o, btl_em45.o, btl_em46.o, btl_em4b.o, btl_em67.o, btl_em71.o, btl_em77.o, btl_em78.o, btl_em79.o, btl_em81.o, btl_em82.o, btl_em83.o, btl_em84.o, btl_em85.o, btl_em86.o, btl_em87.o, btl_em88.o: draft translation, see work/tools/dec2cpp.py.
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

// 8010C4B0 b_enemy_bonus__FP11BTL_FIGHTER
s32 b_enemy_bonus(u8* a1) {
    s32 v1 = 0;
    s32 v2 = 0;
    s32 v3 = 0;
    u8* v4 = nullptr;
    s32 i = 0;
    s32 result = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32* v9 = nullptr;
    s32 v10 = 0;
    char* v11 = nullptr;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    bool v16 = 0;
    s32* v17 = nullptr;
    s32 v18 = 0;
    bool v19 = 0;
    s32* v20 = nullptr;
    s32 v21 = 0;
    bool v22 = 0;
    s32* v23 = nullptr;

  at<u16>(a1, 43856) += at<u16>(a1, 43862);
  at<u16>(a1, 43858) += at<u16>(a1, 43864);
  at<u16>(a1, 43860) += at<u16>(a1, 43866);
  v1 = (s32)(at<u32>(a1, 500) * at<s16>(a1, 43856)) / 100;
  v2 = (s32)(at<u32>(a1, 332) * at<s16>(a1, 43858)) / 100;
  v3 = (s32)(at<u32>(a1, 504) * at<s16>(a1, 43860)) / 100;
  if ( v1 > 0xFFFF )
    v1 = 0xFFFF;
  if ( v2 > 131070 )
    v2 = 131070;
  if ( v3 > 131070 )
    v3 = 131070;
  mem<s32>(gc<u8>(0x804A3834)) += v1;
  mem<s32>(gc<u8>(0x804A3838)) += v2;
  mem<s32>(gc<u8>(0x804A383C)) += v3;
  if ( mem<s32>(gc<u8>(0x804A3834)) > 999999 )
    mem<s32>(gc<u8>(0x804A3834)) = 999999;
  if ( mem<s32>(gc<u8>(0x804A3838)) > 999999 )
    mem<s32>(gc<u8>(0x804A3838)) = 999999;
  if ( mem<s32>(gc<u8>(0x804A383C)) > 999999 )
    mem<s32>(gc<u8>(0x804A383C)) = 999999;
  v4 = P(a1);
  for ( i = 0; i < 2; ++i )
  {
    result = (s32)(v4 + 0x10000);
    v7 = at<u32>(v4, 43024);
    if ( v7 > 0 )
    {
      if ( v7 != 1 )
      {
        v8 = 0;
        v9 = P(&g_frameCount);
        v10 = mem<u8>(gc<u8>(0x804A3294));
        if ( mem<u8>(gc<u8>(0x804A3294)) > 0 )
        {
          do
          {
            v11 = P((char*)v9 + 4661);
            if ( hiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * mem<s8>(reinterpret_cast<u8*>(v9) + 4661) + 834))) == 91 )
              v8 += mem<s32>(gc<u8>(0x803262F8));
            if ( loword(mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * *v11 + 834))) == 91 )
              v8 += mem<s32>(gc<u8>(0x803262F8));
            if ( hiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * *v11 + 835))) == 91 )
              v8 += mem<s32>(gc<u8>(0x803262F8));
            if ( loword(mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * *v11 + 835))) == 91 )
              v8 += mem<s32>(gc<u8>(0x803262F8));
            v9 = P((s32*)((char*)v9 + 1));
            --v10;
          }
          while ( v10 );
        }
        v7 += v8;
      }
      result = game_rand();
      if ( v7 >= result % 101 )
      {
        result = (s32)(v4 + 0x10000);
        v12 = at<u32>(v4, 43040);
        v13 = v12 & 0xF0000;
        if ( (v12 & 0xF0000) == 0x20000 )
        {
          v18 = b_search_fm((u16)at<u32>(v4, 43040));
          v19 = v18 == -1;
          v20 = P(&(&g_frameCount)[v18]);
          result = mem<u8>(reinterpret_cast<u8*>(v20) + 4810);
          if ( v19 || result + mem<u8>(reinterpret_cast<u8*>(v20) + 4811) < 9 )
LABEL_49:
            result = get_item_add(v12, (u16)v12, v12 & 0xF0000);
        }
        else if ( (v12 & 0xF0000u) >= 0x20000 )
        {
          if ( v13 == 0x40000 )
          {
            result = get_item_add(at<u32>(v4, 43040), (u16)at<u32>(v4, 43040), 0x40000);
          }
          else if ( (v12 & 0xF0000u) < 0x40000 && v13 == 196608 )
          {
            v21 = b_search_sub_wep((u16)at<u32>(v4, 43040));
            v22 = v21 == -1;
            v23 = P(&(&g_frameCount)[v21]);
            result = mem<u8>(reinterpret_cast<u8*>(v23) + 5690);
            if ( v22 || result + mem<u8>(reinterpret_cast<u8*>(v23) + 5691) < 9 )
              goto LABEL_49;
          }
        }
        else if ( v13 == 0x10000 )
        {
          v15 = b_search_wep((u16)at<u32>(v4, 43040));
          v16 = v15 == -1;
          v17 = P(&(&g_frameCount)[v15]);
          result = mem<u8>(reinterpret_cast<u8*>(v17) + 5210);
          if ( v16 || result + mem<u8>(reinterpret_cast<u8*>(v17) + 5211) < 9 )
            goto LABEL_49;
        }
        else if ( (v12 & 0xF0000u) < 0x10000 && !v13 )
        {
          v14 = b_search_item((u16)at<u32>(v4, 43040));
          if ( v14 == -1 )
            goto LABEL_49;
          result = (s32)&(&g_frameCount)[v14];
          if ( mem<u8>(result + 4682) < 9u )
            goto LABEL_49;
        }
      }
    }
    v4 += 4;
  }
  return result;
}

// 8010C8B4 get_item_add__Fiii
s32 get_item_add(s32 a1, s32 a2, s32 a3) {
    s32 v3 = 0;
    s32* v4 = nullptr;
    s32 v5 = 0;
    s32* v6 = nullptr;
    s32* v7 = nullptr;

  v3 = 0;
  v4 = P(&g_frameCount);
  v5 = mem<s32>(gc<u8>(0x804A3880));
  if ( mem<s32>(gc<u8>(0x804A3880)) > 0 )
  {
    do
    {
      if ( mem<s32>(v4 + (1545)) == a1 )
        break;
      v4 += 2;
      ++v3;
      --v5;
    }
    while ( v5 );
  }
  if ( v3 == mem<s32>(gc<u8>(0x804A3880)) )
  {
    if ( v3 >= 8 )
      return a1;
    mem<s32>(gc<u8>(0x804A2060) + 4 * (2 * v3 + 1545)) = P(a1);
    ++mem<s32>(gc<u8>(0x804A3880));
  }
  v6 = P(&(&g_frameCount)[2 * v3]);
  ++mem<s32>(v6 + (1546));
  v7 = P((s32*)((char*)(gc<u8>(0x804A3888)) + 8 * v3));
  if ( mem<s32>(v7) > 9 )
    mem<s32>(v7) = 9;
  if ( a3 == 0x20000 )
  {
    a1 = b_search_fm(a2);
    if ( a1 != -1 )
    {
      a1 = byte2(mem<s32>(gc<u8>(0x804A2060) + 4 * (a1 + 1202))) + lobyte(mem<s32>(gc<u8>(0x804A2060) + 4 * (a1 + 1202)));
      if ( mem<s32>(v7) + a1 > 9 )
        mem<s32>(v7) = P(9 - a1);
    }
  }
  else if ( a3 >= 0x20000 )
  {
    if ( a3 == 196608 )
    {
      a1 = b_search_sub_wep(a2);
      if ( a1 != -1 )
      {
        a1 = byte2(mem<s32>(gc<u8>(0x804A2060) + 4 * (a1 + 1422))) + lobyte(mem<s32>(gc<u8>(0x804A2060) + 4 * (a1 + 1422)));
        if ( mem<s32>(v7) + a1 > 9 )
          mem<s32>(v7) = P(9 - a1);
      }
    }
  }
  else if ( a3 == 0x10000 )
  {
    a1 = b_search_wep(a2);
    if ( a1 != -1 )
    {
      a1 = byte2(mem<s32>(gc<u8>(0x804A2060) + 4 * (a1 + 1302))) + lobyte(mem<s32>(gc<u8>(0x804A2060) + 4 * (a1 + 1302)));
      if ( mem<s32>(v7) + a1 > 9 )
        mem<s32>(v7) = P(9 - a1);
    }
  }
  else if ( !a3 )
  {
    a1 = b_search_item(a2);
    if ( a1 != -1 )
    {
      a1 = byte2(mem<s32>(gc<u8>(0x804A2060) + 4 * (a1 + 1170)));
      if ( mem<s32>(v7) + a1 > 9 )
        mem<s32>(v7) = P(9 - a1);
    }
  }
  return a1;
}

// 8010CAC8 enemy_attack__FP7task_stP10ENEMY_WORKP11BTL_FIGHTER
s32 enemy_attack(task_st* t, u8* a2, u8* a3) {
    s32 v6 = 0;
    s32 v7 = 0;
    f32* v8 = nullptr;
    char* v9 = nullptr;
    s32 v10 = 0;
    u8* v11 = nullptr;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    u32 v15 = 0;
    s32 v16 = 0;
    u8* v17 = nullptr;
    s32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    u32* v21 = nullptr;
    u32 v22 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v6 = at<u32>(a3, 144);
  v7 = at<s16>(a3, 8);
  v8 = P((f32*)(G<s32>(0x805ABDF8) + 43896 * v6));
  v9 = P((char*)(gc<u8>(0x8033D73C)) + 108 * v7);
  switch ( a2[1] )
  {
    case 0u:
      if ( (mem<u16>((gc<u8>(0x8033B8B8)) + 2 * (18 * v7 + 8)) & 0x1000) == 0 )
      {
        set_string_dic(10, 7, v7);
        b_mess_entry(at<s16>(a3, 12), 0, 0, 0);
      }
      if ( at<s32>(a3, 144) < 3 )
      {
        at<f32>(a3, 132) = mem<f32>(v8 + (18)) - (f32)(at<f32>(a3, 204) + mem<f32>(v8 + (51)));
        at<f32>(a3, 136) = at<f32>(a3, 76);
        at<f32>(a3, 140) = mem<f32>(v8 + (20));
      }
      at<f32>(a3, 42600) = mem<f32>(v8 + (15)) + mem<f32>(v8 + (21));
      at<f32>(a3, 42604) = mem<f32>(v8 + (16)) + mem<f32>(v8 + (22));
      at<f32>(a3, 42608) = mem<f32>(v8 + (17)) + mem<f32>(v8 + (23));
      v10 = mem<s16>(reinterpret_cast<u8*>(v9) + 16);
      if ( v10 == -1 )
      {
        b_seq_init(P(a2 + 28), P((gc<u8>(0x8031D1F0))), at<u32>(a2, 140));
        at<u32>(a2, 136) = 60;
        ++a2[1];
        a2[2] = 1;
        a2[3] = 0;
      }
      else
      {
        v11 = P(mem<u32>(&a3[4 * v10 + 43824]));
        if ( v11 )
          b_seq_init(P(a2 + 28), P(v11), at<u32>(a2, 140));
        v12 = mem<s16>(reinterpret_cast<u8*>(v9) + 30);
        if ( v12 == -1 )
        {
          at<u32>(a2, 136) = 0;
        }
        else
        {
          v13 = mem<s16>(reinterpret_cast<u8*>(v9) + 74);
          if ( v13 == -1 )
            v13 = mem<u32>(&a3[4 * mem<s16>(reinterpret_cast<u8*>(v9) + 16) + 43136]);
          at<u32>(a2, 136) = P(v12 + v13);
        }
        ++a2[1];
        a2[2] = 0;
        a2[3] = 0;
      }
      return call_fn<s32>(mem<u32>(a3 + 4 * (10951)), t);
    case 1u:
      return call_fn<s32>(mem<u32>(a3 + 4 * (10951)), t);
    case 2u:
      if ( at<s32>(a2, 120) >= 3 )
      {
        v14 = at<u32>(a2, 136);
        if ( v14 )
          at<u32>(a2, 136) = P(v14 - 1);
      }
      if ( (s8)a2[2] > 0 )
        ++at<u32>(a2, 120);
      v15 = mem<u32>(v9 + 4 * 2);
      if ( v15 )
        return call_fn<s32>(v15, P(t));
      a1 = P((u32)(43896 * t->at<u32>(156)));
      v16 = (s8)t->at<u8>(26);
      v17 = P((a1 + (G<s32>(0x805ABDF8))));
      if ( v16 == 1 )
      {
        while ( 1 )
        {
          a1 = P((u32)b_seq(P(&t->at<u8>(52)), P(t), P(t->at<u32>(156))));
          if ( !a1 )
            break;
          if ( mem<u16>(a1 + 2) == 49 )
          {
            a1 = P((u32)t->at<u8>(26));
            t->at<u8>(26) = P((u8)a1 + 1);
            return (s32)a1;
          }
        }
      }
      else if ( v16 >= 1 )
      {
        if ( v16 < 3 && !t->at<u32>(160) )
        {
          a1 = P((u32)b_get_judgment_cnt());
          if ( !a1 )
          {
            a1 = P((u32)(t->at<u8>(25) + 1));
            t->at<u8>(25) = P((u8)a1);
            t->at<u8>(26) = 0;
          }
        }
      }
      else if ( v16 >= 0 )
      {
        v18 = 0;
        v19 = 0;
        while ( v18 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
        {
          b_add_judgment_list2( P(t->at<u32>(156)), P(mem<u32>(G<s32>(0x805ABDF8) + v19 + 614724)), at<s16>(v17, 8), at<s16>(v17, 10), P(&t->at<u8>(52)), 100);
          v19 += 4;
          ++v18;
        }
        ++t->at<u8>(26);
      }
      return (s32)a1;
    case 3u:
      return call_fn<s32>(mem<u32>(a3 + 4 * (10952)), a1, a2, a3);
    case 4u:
      at<u32>(a3, 42796) &= ~at<u32>(a2, 140);
      at<u16>(a3, 6) = 0;
      *a2 = 0;
      a2[1] = 0;
      a2[2] = 0;
      a1 = P(mem<u32>(G<s32>(0x805ABDF8) + 1921636));
      mem<u32>(G<s32>(0x805ABDF8) + 1921636) = P(a1 - 1);
      return (s32)a1;
    case 0xAu:
      at<u32>(a3, 552) = 0;
      b_enemy_bonus(P(a3));
      goto LABEL_44;
    case 0xBu:
LABEL_44:
      mem<u16>(a3) = 0;
      a2[1] = 12;
      return 0;
    case 0xCu:
      v20 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(a1 + 156);
      if ( mem<u32>(a1 + 40) )
      {
        v21 = P(mem<u32>(v20 + 252));
        mem<u32>(v21 + (1)) = 0;
        mem<u32>(v21) = 0;
      }
      v22 = mem<u32>(v20 + 43820);
      if ( v22 )
        call_fn<void>(v22, P(t));
      --mem<u32>(G<s32>(0x805ABDF8) + 614696);
      ++mem<u32>(G<s32>(0x805ABDF8) + 614700);
      --mem<u32>(G<s32>(0x805ABDF8) + 1921636);
      at<u32>(a3, 552) = 0;
      { kill_task(P(t)); return 0; }
    default:
      return (s32)a1;
  }
}

// 8010CF2C sub_8010CF2C
u8* sub_8010CF2C(u8* result) {
  ++result[25];
  result[26] = 0;
  result[27] = 0;
  return result;
}

// 8010CF48 sub_8010CF48
u8* sub_8010CF48(u8* result) {
  ++result[25];
  result[26] = 0;
  result[27] = 0;
  return result;
}

// 8010CF64 b_em_reaction__FP11BTL_FIGHTERP11B_REACT_COMi
s32 b_em_reaction(u8* a1, u8* a2, s32 a3) {
    s32 result = 0;
    u8* v6 = nullptr;
    s32 i = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;

  result = (s32)(a1 + 0x10000);
  mem<u16>(result + 2 * a3 - 21810) = 1;
  switch ( mem<u32>(a2) )
  {
    case 0:
      mem<u32>(result - 22480) = P(at<u32>(a2, 4));
      mem<u32>(result - 22476) = P(at<u32>(a2, 8));
      mem<u32>(result - 22472) = P(at<u32>(a2, 12));
      mem<u32>(result - 22468) = P(at<u32>(a2, 16));
      break;
    case 1:
      mem<u32>(result - 22464) = P(at<u32>(a2, 4));
      break;
    case 2:
      mem<u32>(result - 22460) = P(at<u32>(a2, 4));
      mem<u32>(result - 22456) = P(at<u32>(a2, 8));
      mem<u32>(result - 22452) = P(at<u32>(a2, 12));
      mem<u32>(result - 22448) = P(at<u32>(a2, 16));
      mem<u32>(result - 22444) = P(at<u32>(a2, 20));
      mem<u32>(result - 22440) = P(at<u32>(a2, 24));
      mem<u32>(result - 22436) = P(at<u32>(a2, 28));
      mem<u32>(result - 22432) = P(at<u32>(a2, 32));
      break;
    case 3:
      at<u32>(a1, 396) = P(at<u32>(a2, 4));
      at<u32>(a1, 400) = P(at<u32>(a2, 8));
      at<u32>(a1, 404) = P(at<u32>(a2, 12));
      at<u32>(a1, 408) = P(at<u32>(a2, 16));
      break;
    case 4:
      mem<u8>(G<s32>(0x805ABDF8) + 1921652) = P(at<u32>(a2, 4));
      mem<u8>(G<s32>(0x805ABDF8) + 1921653) = P(at<u32>(a2, 8));
      mem<u8>(G<s32>(0x805ABDF8) + 1921654) = P(at<u32>(a2, 12));
      mem<u8>(G<s32>(0x805ABDF8) + 1921655) = P(at<u32>(a2, 16));
      mem<u8>(G<s32>(0x805ABDF8) + 1921656) = P(at<u32>(a2, 20));
      mem<u8>(G<s32>(0x805ABDF8) + 1921657) = P(at<u32>(a2, 24));
      mem<u8>(G<s32>(0x805ABDF8) + 1921658) = P(at<u32>(a2, 28));
      result = G<s32>(0x805ABDF8) + 1900544;
      mem<u8>(G<s32>(0x805ABDF8) + 1921659) = P(at<u32>(a2, 32));
      break;
    case 5:
      v6 = P(a2);
      for ( i = 0; ; ++i )
      {
        result = mem<u8>(G<s32>(0x805ABDF8) + i + 1921652);
        if ( (s8)result == -1 )
          break;
        switch ( (s8)result )
        {
          case 0:
            at<u32>(a1, 344) = P((s32)(at<u32>(a1, 344) * at<u32>(v6, 4)) / 100);
            if ( at<s32>(a1, 344) > 1000000 )
              at<u32>(a1, 344) = 1000000;
            break;
          case 3:
            at<u32>(a1, 356) = P((s32)(at<u32>(a1, 356) * at<u32>(v6, 4)) / 100);
            if ( at<s32>(a1, 356) > 2000 )
              at<u32>(a1, 356) = 2000;
            break;
          case 4:
            at<u32>(a1, 360) = P((s32)(at<u32>(a1, 360) * at<u32>(v6, 4)) / 100);
            if ( at<s32>(a1, 360) > 2000 )
              at<u32>(a1, 360) = 2000;
            break;
          case 5:
            at<u32>(a1, 364) = P((s32)(at<u32>(a1, 364) * at<u32>(v6, 4)) / 100);
            if ( at<s32>(a1, 364) > 2000 )
              at<u32>(a1, 364) = 2000;
            break;
          case 6:
            at<u32>(a1, 368) = P((s32)(at<u32>(a1, 368) * at<u32>(v6, 4)) / 100);
            if ( at<s32>(a1, 368) > 200 )
              at<u32>(a1, 368) = 200;
            b_speed_set(20, P(a1));
            break;
          case 7:
            at<u32>(a1, 392) = P((s32)(at<u32>(a1, 392) * at<u32>(v6, 4)) / 100);
            if ( at<s32>(a1, 392) > 999 )
              at<u32>(a1, 392) = 999;
            break;
          default:
            break;
        }
        v6 += 4;
      }
      break;
    case 6:
      at<u32>(a1, 416) = P(at<u32>(a2, 4));
      at<u32>(a1, 420) = P(at<u32>(a2, 8));
      at<u32>(a1, 424) = P(at<u32>(a2, 12));
      at<u32>(a1, 428) = P(at<u32>(a2, 16));
      break;
    case 7:
      at<u32>(a1, 432) = P(at<u32>(a2, 4));
      at<u32>(a1, 436) = P(at<u32>(a2, 8));
      at<u32>(a1, 440) = P(at<u32>(a2, 12));
      break;
    case 8:
      at<u32>(a1, 444) = P(at<u32>(a2, 4));
      at<u32>(a1, 448) = P(at<u32>(a2, 8));
      at<u32>(a1, 452) = P(at<u32>(a2, 12));
      at<u32>(a1, 456) = P(at<u32>(a2, 16));
      at<u32>(a1, 460) = P(at<u32>(a2, 20));
      at<u32>(a1, 464) = P(at<u32>(a2, 24));
      break;
    case 9:
      at<u32>(a1, 468) = P(at<u32>(a2, 4));
      at<u32>(a1, 472) = P(at<u32>(a2, 8));
      at<u32>(a1, 476) = P(at<u32>(a2, 12));
      at<u32>(a1, 480) = P(at<u32>(a2, 16));
      at<u32>(a1, 484) = P(at<u32>(a2, 20));
      at<u32>(a1, 488) = P(at<u32>(a2, 24));
      break;
    case 0xA:
      mem<u16>(result - 21822) = P(at<u32>(a2, 4));
      mem<u8>(result - 21824) = 1;
      break;
    case 0xB:
      at<u32>(a1, 508) = P(at<u32>(a2, 4));
      break;
    case 0xC:
      at<u32>(a1, 500) = P((s32)(at<u32>(a1, 500) * at<u32>(a2, 4)) / 100);
      if ( at<s32>(a1, 500) > 0xFFFF )
        at<u32>(a1, 500) = 0xFFFF;
      at<u32>(a1, 332) = P((s32)(at<u32>(a1, 332) * at<u32>(a2, 8)) / 100);
      if ( at<s32>(a1, 332) > 131070 )
        at<u32>(a1, 332) = 131070;
      at<u32>(a1, 504) = P((s32)(at<u32>(a1, 504) * at<u32>(a2, 12)) / 100);
      result = at<u32>(a1, 504);
      if ( result > 131070 )
        at<u32>(a1, 504) = 131070;
      break;
    case 0xD:
    case 0xE:
    case 0xF:
    case 0x10:
      result = (s32)&a1[4 * mem<u32>(a2) + 65484];
      mem<u32>(result - 22512) = P(at<u32>(a2, 4));
      mem<u32>(result - 22496) = P(at<u32>(a2, 8));
      break;
    case 0x11:
      if ( (at<u32>(a2, 4) & 4) != 0 && (at<u32>(a1, 552) & 4) == 0 )
        at<u32>(a1, 556) = 8;
      if ( (at<u32>(a2, 4) & 2) != 0 && (at<u32>(a1, 552) & 2) == 0 )
        at<u32>(a1, 560) = 8;
      if ( (at<u32>(a2, 4) & 0x10) != 0 && (at<u32>(a1, 552) & 0x10) == 0 )
        at<u32>(a1, 564) = 8;
      at<u32>(a1, 552) |= at<u32>(a2, 4);
      result = b_state_check(at<u32>(a1, 552));
      at<u32>(a1, 552) = P(result);
      break;
    case 0x12:
      result = at<u32>(a1, 552);
      at<u32>(a1, 552) = P(result & ~at<u32>(a2, 4));
      break;
    case 0x13:
      result = at<u32>(a1, 568);
      at<u32>(a1, 568) = P(result | at<u32>(a2, 4));
      break;
    case 0x14:
      result = at<u32>(a1, 568);
      at<u32>(a1, 568) = P(result & ~at<u32>(a2, 4));
      break;
    case 0x15:
      v8 = 131688;
      v9 = 3;
      at<u32>(a1, 572) |= at<u32>(a2, 4);
      v10 = at<u32>(a2, 4) & 0x60;
      do
      {
        result = b_life_check(v9);
        if ( result )
        {
          result = v8 + 572;
          mem<u32>(G<s32>(0x805ABDF8) + v8 + 572) |= v10;
        }
        ++v9;
        v8 += 43896;
      }
      while ( v9 < 7 );
      break;
    case 0x16:
      at<u32>(a1, 572) &= ~at<u32>(a2, 4);
      if ( (at<u32>(a2, 4) & 4) != 0 )
        mem<u16>(result - 21762) = 0;
      v11 = 131688;
      v12 = 3;
      v13 = ~(at<u32>(a2, 4) & 0x60);
      do
      {
        result = b_life_check(v12);
        if ( result )
        {
          result = v11 + 572;
          mem<u32>(G<s32>(0x805ABDF8) + v11 + 572) &= v13;
        }
        ++v12;
        v11 += 43896;
      }
      while ( v12 < 7 );
      if ( (at<u32>(a2, 4) & 1) != 0 )
      {
        at<u16>(a1, 43772) = 0;
        result = (s32)(a1 + 0x10000);
      }
      break;
    case 0x17:
      mem<u16>(result - 21766) = P(at<u32>(a2, 4));
      if ( (at<u32>(a1, 572) & 1) != 0 )
        ++mem<u16>(result - 21764);
      break;
    case 0x18:
      mem<u16>(result - 21812) = P(at<u32>(a2, 4));
      mem<f32>(result - 21820) = at<f32>(a2, 8);
      mem<u8>(result - 21823) = 1;
      break;
    default:
      return result;
  }
  return result;
}

// 8010D658 enemy_fade_out__FP7task_st
void enemy_fade_out(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    u32* v6 = nullptr;
    u32 v7 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = G<s32>(0x805ABDF8);
  v3 = (s8)mem<u8>(a1 + 25);
  v4 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(a1 + 156);
  if ( v3 == 2 )
  {
    --mem<u32>(G<s32>(0x805ABDF8) + 614696);
    v5 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(a1 + 156);
    if ( mem<u32>(a1 + 40) )
    {
      v6 = P(mem<u32>(v5 + 252));
      mem<u32>(v6 + (1)) = 0;
      mem<u32>(v6) = 0;
    }
    v7 = mem<u32>(v5 + 43820);
    if ( v7 )
      call_fn<void>(v7, P(t), v5, 43896, v2, v4);
    ++t->at<u8>(25);
  }
  else if ( v3 >= 2 )
  {
    if ( v3 == 4 )
    {
      mem<u32>(v4 + 552) = 0;
      return kill_task(P(a1));
    }
    else if ( v3 < 4 )
    {
      --mem<u32>(G<s32>(0x805ABDF8) + 1921636);
      mem<u16>(v4) = 0;
      a1 = P((u32)mem<u8>(a1 + 25));
      t->at<u8>(25) = P((u8)a1 + 1);
    }
  }
  else if ( mem<u8>(a1 + 25) )
  {
    if ( v3 >= 0 && !mem<u16>(v4 + 4) )
    {
      mem<u32>(v4 + 552) = 0;
      mem<u16>(v4) |= 0x10u;
      a1 = P((u32)mem<u8>(a1 + 25));
      t->at<u8>(25) = P((u8)a1 + 1);
    }
  }
  else
  {
    mem<u16>(v4 + 44) = 2;
    mem<u16>(v4 + 46) = 255;
    a1 = P((u32)mem<u8>(a1 + 25));
    t->at<u8>(25) = P((u8)a1 + 1);
  }
  return;
}

// 8010D7B8 enemy_die__FP7task_st
void enemy_die(task_st* t) {
    s8 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    f64 v5 = 0;
    s32 v6 = 0;
    u32* v7 = nullptr;
    u32 v8 = 0;

  v2 = t->at<u8>(25);
  result = 43896 * t->at<u32>(156);
  v4 = G<s32>(0x805ABDF8) + result;
  if ( v2 == 2 )
  {
    mem<u16>(v4) = 0;
    ++t->at<u8>(25);
  }
  else if ( v2 >= 2 )
  {
    if ( v2 < 4 )
    {
      b_enemy_bonus(P((u8*)(G<s32>(0x805ABDF8) + result)));
      mem<u32>(v4 + 552) = 0;
      return kill_task(P(t));
    }
  }
  else if ( v2 )
  {
    if ( v2 >= 0 )
    {
      result = t->at<u32>(32);
      t->at<u32>(32) = P(result + 1);
      if ( t->at<s32>(32) > 60 )
      {
        --mem<u32>(G<s32>(0x805ABDF8) + 1921636);
        --mem<u32>(G<s32>(0x805ABDF8) + 614696);
        ++mem<u32>(G<s32>(0x805ABDF8) + 614700);
        v6 = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(156);
        if ( t->at<u32>(40) )
        {
          v7 = P(mem<u32>(v6 + 252));
          mem<u32>(v7 + (1)) = 0;
          mem<u32>(v7) = 0;
        }
        v8 = mem<u32>(v6 + 43820);
        if ( v8 )
          call_fn<void>(v8, P(t));
        ++t->at<u8>(25);
      }
    }
  }
  else
  {
    v5 = 1.0f;
    mem<u32>(v4 + 552) = 0;
    mem<u16>(v4) |= 0x10u;
    make_efc( 4, 0, 0, 0, P(t), (f32)(mem<f32>(v4 + 72) + mem<f32>(v4 + 84)), (f32)(mem<f32>(v4 + 76) + mem<f32>(v4 + 88)), (f32)(mem<f32>(v4 + 80) + mem<f32>(v4 + 92)), v5);
    Se_On(0, 30, 0);
    t->at<u32>(32) = 0;
    ++t->at<u8>(25);
  }
  return;
}

// 8010D988 enemy_chg_req__FP7task_st
void enemy_chg_req(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    u8* v4 = nullptr;
    s32 v5 = 0;
    s32 result = 0;

  v2 = t->at<u32>(156);
  v3 = G<s32>(0x805ABDF8) + 43896 * v2;
  if ( mem<u8>(v3 + 43712) )
  {
    v4 = P((u8*)(G<s32>(0x805ABDF8) + 43896 * v2));
    mem<u8>(v3 + 43712) = 0;
    b_em_footwork_type_set(P(v4), mem<s16>(v3 + 43714));
  }
  if ( mem<u8>(v3 + 43713) )
  {
    mem<u8>(v3 + 43713) = 0;
    mem<f32>(v3 + 212) = mem<f32>(v3 + 43716);
    v5 = mem<s16>(v3 + 43724);
    if ( mem<s16>(v3 + 234) != v5 )
      mem<u16>(v3 + 234) = P(v5);
  }
  result = t->at<u8>(25);
  t->at<u8>(25) = P(result + 1);
  return;
}

// 8010DA34 enemy_appear__FP7task_st
void enemy_appear(task_st* t) {
    s32 v1 = 0;
    s32 v2 = 0;
    f32* v3 = nullptr;
    s32 v4 = 0;
    u32 a1 = reinterpret_cast<u32>(t);

  v1 = (s8)mem<u8>(a1 + 25);
  v2 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(a1 + 156);
  if ( v1 == 1 )
  {
    v3 = P((f32*)((char*)gc<u8>(0x8031D160) + 12 * mem<u32>(a1 + 32)));
    mem<f32>(v2 + 216) = mem<f32>(v3);
    mem<f32>(v2 + 220) = mem<f32>(v3 + (1));
    mem<f32>(v2 + 224) = mem<f32>(v3 + (2));
    v4 = mem<u32>(a1 + 32);
    if ( v4 == 11 )
    {
      mem<u16>(v2 + 6) = 0;
      mem<u8>(a1 + 24) = 0;
      mem<u8>(a1 + 25) = 0;
      a1 = P(mem<u32>(G<s32>(0x805ABDF8) + 1921636));
      mem<u32>(G<s32>(0x805ABDF8) + 1921636) = P(a1 - 1);
    }
    else
    {
      mem<u32>(a1 + 32) = P(v4 + 1);
    }
  }
  else if ( v1 >= 1 )
  {
    if ( v1 < 3 )
      return em19_appear_task(P(a1));
  }
  else if ( v1 >= 0 )
  {
    mem<u8>(a1 + 25) = P(mem<u16>(v2 + 8) + 1);
    mem<u32>(a1 + 32) = 0;
  }
  return;
}

// 8010DB1C B_EM_SET_ANIM3__FP8chr_infoiiii
s32 B_EM_SET_ANIM3(u8* a1, s32 a2, s32 a3, s32 a4, s32 a5) {
  at<u16>(a1, 8) = P((u8)a3 + mem<u16>((char*)(gc<u8>(0x8031D2F0)) + 104 * a2 + (((u32)a3 >> 7) & 0x1E) + 80));
  at<u16>(a1, 12) = P(a4);
  at<u16>(a1, 14) = P(a5);
  { set_chr_anim(P(a1)); return 0; }
}

// 8010DB6C B_EM_SET_ANIM2__FP8chr_infoP11BTL_FIGHTERiii
s32 B_EM_SET_ANIM2(u8* a1, u8* a2, s32 a3, s32 a4, s32 a5) {
  at<u16>(a1, 8) = P(mem<u16>(&a2[(((u32)a3 >> 7) & 0x1E) + 43878]) + (u8)a3);
  at<u16>(a1, 12) = P(a4);
  at<u16>(a1, 14) = P(a5);
  { set_chr_anim(P(a1)); return 0; }
}

// 8010DBB0 B_EM_SET_ANIM__FP11BTL_FIGHTERiii
s32 B_EM_SET_ANIM(u8* a1, s32 a2, s32 a3, s32 a4) {
  mem<u16>(at<u32>(a1, 252) + 8) = P(mem<u16>(&a1[(((u32)a2 >> 7) & 0x1E) + 43878]) + (u8)a2);
  mem<u16>(at<u32>(a1, 252) + 12) = P(a3);
  mem<u16>(at<u32>(a1, 252) + 14) = P(a4);
  { set_chr_anim(P(mem<u32>(a1 + 252))); return 0; }
}

// 8010DC04 enemy_disp_task__FP7task_st
void enemy_disp_task(task_st* t) {
    s32 v2 = 0;
    u8* v3 = nullptr;
    s32 result = 0;

  v2 = t->at<u32>(12);
  v3 = P((u8*)(G<s32>(0x805ABDF8) + 43896 * mem<u32>(v2 + 156)));
  if ( b_disp_task_kill_check(P(v3)) )
    return kill_task(P(t));
  result = b_obj_disp_check(P(v3));
  if ( result )
    { btl_normal_disp(P(v3), P(mem<u32>(v2 + 40)), P(mem<u32>(v2 + 44)), P(mem<u32>(v2 + 48))); return; }
  return;
}

// 8010DC98 b_make_enemy_task__FiiP7task_st
s32 b_make_enemy_task(s32 a1, s32 a2, task_st* t) {
    s32 result = 0;

  result = b_make_task(enemy_init_task, P(t), 0x24240000u);
  mem<u32>(result + 156) = P(a1);
  mem<u32>(result + 164) = 1;
  return result;
}

// 8010DCE4 enemy_close__FP7task_st
void enemy_close(task_st* t) {
    s32 v1 = 0;
    u32* v2 = nullptr;
    u32 v3 = 0;

  v1 = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(156);
  if ( t->at<u32>(40) )
  {
    v2 = P(mem<u32>(v1 + 252));
    mem<u32>(v2 + (1)) = 0;
    mem<u32>(v2) = 0;
  }
  v3 = mem<u32>(v1 + 43820);
  if ( v3 )
    { call_fn<s32>(v3, t); return; }
  return;
}

// 8010DD4C enemy_init_task__FP7task_st
void enemy_init_task(task_st* t) {
    s32 v2 = 0;
    char* v3 = nullptr;
    u64 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    u32 v8 = 0;
    u32* v9 = nullptr;

  v2 = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(156);
  mem<u32>(v2 + 43800) = P(reinterpret_cast<u32>(&enemy_appear));
  mem<u32>(v2 + 43788) = P(reinterpret_cast<u32>(&enemy_die));
  mem<u32>(v2 + 43804) = P(0x8010CF48u);
  mem<u32>(v2 + 43808) = P(0x8010CF2Cu);
  mem<u32>(v2 + 43792) = P(reinterpret_cast<u32>(&enemy_chg_req));
  mem<u32>(v2 + 43816) = P(reinterpret_cast<u32>(&enemy_fade_out));
  mem<u32>(v2 + 43820) = 0;
  mem<u32>(v2 + 43812) = 0;
  t->at<u32>(40) = P(mem<u32>(gc<u8>(0x8031D2F0) + 4 * (26 * mem<s16>(v2 + 2))));
  t->at<u32>(44) = P(mem<u32>(gc<u8>(0x8031D2F0) + 4 * (26 * mem<s16>(v2 + 2) + 1)));
  t->at<u32>(48) = P(mem<u32>(gc<u8>(0x8031D2F0) + 4 * (26 * mem<s16>(v2 + 2) + 2)));
  v3 = P(t->at<u32>(40));
  if ( v3 )
  {
    v4 = name2id(P(v3));
    mem<u32>(v2 + 252) = P(alloc_chr_info(v4));
    mem<u32>(v2 + 42648) = P(mem<u32>(v2 + 252));
    mem<u16>(v2 + 232) = P(mem<u16>(v2 + 234));
    mem<u16>(mem<u32>(v2 + 252) + 8) = P(mem<u16>(v2 + 0x10000 + (((u32)mem<s16>(v2 + 232) >> 7) & 0x1E) - 21658) + (u8)mem<u16>(v2 + 232));
    mem<u16>(mem<u32>(v2 + 252) + 12) = 0;
    mem<u16>(mem<u32>(v2 + 252) + 14) = 1;
    set_chr_anim(P(mem<u32>(v2 + 252)));
    v5 = mem<u32>(v2 + 252);
    v6 = mem<s16>(v5 + 16);
    v7 = t->at<u32>(156) - 3;
    mem<u16>(v5 + 8) = P(mem<u16>(v2 + 0x10000 + (((u32)mem<s16>(v2 + 232) >> 7) & 0x1E) - 21658) + (u8)mem<u16>(v2 + 232));
    mem<u16>(mem<u32>(v2 + 252) + 12) = P(v6 / 4 * v7);
    mem<u16>(mem<u32>(v2 + 252) + 14) = 1;
    set_chr_anim(P(mem<u32>(v2 + 252)));
  }
  mem<u16>(v2 + 6) = 0;
  mem<u32>(t) = reinterpret_cast<u32>(&enemy_main_task);
  v8 = mem<u32>(gc<u8>(0x8031D2F0) + 4 * (26 * mem<s16>(v2 + 2) + 13));
  if ( v8 )
    call_fn<void>(v8, P(t));
  v9 = P((void **)mem<u32>(gc<u8>(0x8031D2F0) + 4 * (26 * mem<s16>(v2 + 2) + 12)));
  if ( v9 )
    { b_make_task(P(v9), P(t), 0x24270200u); return; }
  else
    { b_make_task(enemy_disp_task, P(t), 0x24270200u); return; }
}

// 8010DF7C enemy_main_task__FP7task_st
void enemy_main_task(task_st* t) {
    s32 result = 0;
    u8* v3 = nullptr;
    s32 v4 = 0;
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
    s32 v17 = 0;
    u32* v18 = nullptr;
    s32 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    s32 v25 = 0;
    s32 v26 = 0;
    s32 v27 = 0;
    s32 v28 = 0;
    s32 v29 = 0;
    u32* v30 = nullptr;
    u32 v31 = 0;
    u32 v32 = 0;

  v3 = P(&t->at<u8>(24));
  v4 = t->at<u32>(156);
  result = 0x10000;
  v5 = G<s32>(0x805ABDF8) + 43896 * v4;
  if ( !mem<u16>(v5 + 238) )
  {
    result = (s32)&g_frameCount;
    if ( !g_pauseCount )
    {
      if ( at<u32>(v3, 16) )
        do_chr_anim(P(mem<u32>(v5 + 252)));
    }
  }
  switch ( *v3 )
  {
    case 0u:
      if ( mem<u16>(v5 + 6) )
      {
        ++mem<u32>(G<s32>(0x805ABDF8) + 1921636);
        if ( mem<u16>(v5 + 6) == 4 )
          mem<u32>(v5 + 42796) |= at<u32>(v3, 140);
        result = mem<s16>(v5 + 6);
        *v3 = result;
        v3[1] = 0;
        v3[2] = 0;
        v3[3] = 0;
      }
      goto LABEL_95;
    case 1u:
      result = call_fn<s32>(mem<u32>(v5 + 43800), t);
      goto LABEL_95;
    case 2u:
      result = call_fn<s32>(mem<u32>(v5 + 43788), t);
      goto LABEL_95;
    case 4u:
      result = enemy_attack(P(t), P(v3), P((u8*)v5));
      goto LABEL_95;
    case 5u:
      if ( (mem<u16>(v5) & 0x10) != 0 )
      {
        mem<u16>(v5 + 6) = 0;
        *v3 = 0;
        result = mem<u32>(G<s32>(0x805ABDF8) + 1921636);
        mem<u32>(G<s32>(0x805ABDF8) + 1921636) = P(result - 1);
      }
      else if ( b_boss_die_check(at<u32>(v3, 132)) )
      {
        v6 = mem<s16>(v5 + 12);
        if ( v6 == mem<u32>(G<s32>(0x805ABDF8) + 614980) || v6 == mem<u32>(G<s32>(0x805ABDF8) + 614988) )
          b_operation_reset();
        mem<u16>(v5 + 6) = 0;
        *v3 = 0;
        v3[1] = 0;
        v3[2] = 0;
        result = mem<u32>(G<s32>(0x805ABDF8) + 1921636);
        mem<u32>(G<s32>(0x805ABDF8) + 1921636) = P(result - 1);
      }
      else if ( mem<u32>(v5 + 336) )
      {
        result = 43896 * t->at<u32>(156);
        v8 = (s8)t->at<u8>(25);
        v9 = G<s32>(0x805ABDF8) + result;
        if ( v8 == 1 )
          goto LABEL_44;
        if ( v8 >= 1 )
        {
          if ( v8 < 3 )
            goto LABEL_30;
        }
        else if ( v8 >= 0 )
        {
          v10 = 0;
          v11 = P((u32*)(G<s32>(0x805ABDF8) + result));
          do
          {
            if ( (s32)mem<u32>(v11 + (10810)) >= 0 )
            {
              v12 = mem<u32>(v11 + (10806));
              if ( v12 >= 0 )
              {
                if ( b_check_chg_a(P((u8*)v9), v12, P(mem<u32>(v11 + (10807))), P(mem<u32>(v11 + (10808))), P(mem<u32>(v11 + (10809)))) )
                {
                  v13 = 0;
                  v14 = 0;
                  while ( v13 < (s32)(mem<u32>(v11 + (10812))) )
                  {
                    b_em_reaction( P((u8*)v9), P((u8*)(mem<u32>(v11 + (10813)) + v14)), v10);
                    v14 += 36;
                    ++v13;
                  }
                  v15 = mem<u32>(v11 + (10811));
                  if ( v15 > 0 )
                    b_mess_entry(P(t->at<u32>(156)), 1, v15, 1);
                  if ( mem<u32>(v11 + (10810)) == 1 )
                    mem<u32>(v11 + (10810)) = -1;
                }
              }
            }
            ++v10;
            v11 += 8;
          }
          while ( v10 < 15 );
          ++t->at<u8>(25);
          t->at<u8>(26) = 0;
          goto LABEL_44;
        }
      }
      else
      {
        v7 = mem<s16>(v5 + 12);
        result = G<s32>(0x805ABDF8) + 589824;
        if ( v7 == mem<u32>(G<s32>(0x805ABDF8) + 614980) || v7 == mem<u32>(G<s32>(0x805ABDF8) + 614988) )
          result = b_operation_reset();
        *v3 = 2;
      }
      goto LABEL_95;
    case 6u:
      result = 43896 * t->at<u32>(156);
      v16 = (s8)t->at<u8>(25);
      v9 = G<s32>(0x805ABDF8) + result;
      if ( v16 == 1 )
        goto LABEL_44;
      if ( v16 >= 1 )
      {
        if ( v16 < 3 )
        {
LABEL_30:
          mem<u16>(v9 + 6) = 0;
          t->at<u8>(24) = 0;
          t->at<u8>(25) = 0;
          t->at<u8>(26) = 0;
          result = mem<u32>(G<s32>(0x805ABDF8) + 1921636);
          mem<u32>(G<s32>(0x805ABDF8) + 1921636) = P(result - 1);
        }
      }
      else if ( v16 >= 0 )
      {
        v17 = 0;
        v18 = P((u32*)(G<s32>(0x805ABDF8) + result));
        do
        {
          if ( (s32)mem<u32>(v18 + (10810)) >= 0 )
          {
            v19 = mem<u32>(v18 + (10806));
            if ( v19 >= 40 )
            {
              if ( b_check_chg_b(P((u8*)v9), v19, P(mem<u32>(v18 + (10807))), P(mem<u32>(v18 + (10808))), P(mem<u32>(v18 + (10809)))) )
              {
                v20 = 0;
                v21 = 0;
                while ( v20 < (s32)(mem<u32>(v18 + (10812))) )
                {
                  b_em_reaction( P((u8*)v9), P((u8*)(mem<u32>(v18 + (10813)) + v21)), v17);
                  v21 += 36;
                  ++v20;
                }
                v22 = mem<u32>(v18 + (10811));
                if ( v22 > 0 )
                  b_mess_entry(P(t->at<u32>(156)), 1, v22, 1);
                if ( mem<u32>(v18 + (10810)) == 1 )
                  mem<u32>(v18 + (10810)) = -1;
              }
            }
          }
          ++v17;
          v18 += 8;
        }
        while ( v17 < 15 );
        ++t->at<u8>(25);
        t->at<u8>(26) = 0;
LABEL_44:
        result = call_fn<s32>(mem<u32>(v9 + 43792), t);
      }
LABEL_95:
      if ( (mem<u16>(v5) & 1) != 0 )
      {
        result = v5 + 0x10000;
        v32 = mem<u32>(v5 + 43812);
        if ( v32 )
          { call_fn<s32>(v32, P(t)); return; }
      }
      return;
    case 7u:
      result = 43896 * t->at<u32>(156);
      v23 = (s8)t->at<u8>(25);
      v24 = G<s32>(0x805ABDF8) + result;
      if ( v23 == 1 )
      {
        result = t->at<u32>(32);
        t->at<u32>(32) = P(result + 1);
        if ( t->at<u32>(32) == 14 )
          Se_On(0, 28, 0);
        if ( t->at<s32>(32) > 120 )
        {
          ++t->at<u8>(25);
        }
      }
      else if ( v23 >= 1 )
      {
        if ( v23 < 3 )
        {
          v25 = mem<s16>(v24 + 232);
          if ( (v25 & 0xF00) == 0 )
          {
            v26 = mem<s16>(v24 + 234);
            if ( v25 != v26 )
            {
              mem<u16>(v24 + 232) = P(v26);
              mem<u16>(mem<u32>(v24 + 252) + 8) = P(mem<u16>(v24 + 0x10000 + (((u32)mem<s16>(v24 + 232) >> 7) & 0x1E) - 21658) + (u8)mem<u16>(v24 + 232));
              mem<u16>(mem<u32>(v24 + 252) + 12) = -11;
              mem<u16>(mem<u32>(v24 + 252) + 14) = 1;
              set_chr_anim(P(mem<u32>(v24 + 252)));
            }
          }
          mem<u32>(v24 + 580) = 1;
          mem<u16>(v24 + 6) = 0;
          t->at<u8>(24) = 0;
          result = mem<u32>(G<s32>(0x805ABDF8) + 1921636);
          mem<u32>(G<s32>(0x805ABDF8) + 1921636) = P(result - 1);
        }
      }
      else if ( v23 >= 0 )
      {
        make_efc(21, P(v24 + 156), 0, P(v24 + 42600), P(t), 0.0f, 0.0f, 0.0f, 1.0f);
        t->at<u32>(32) = 0;
        ++t->at<u8>(25);
      }
      goto LABEL_95;
    case 8u:
      result = 43896 * t->at<u32>(156);
      v27 = (s8)t->at<u8>(25);
      v28 = G<s32>(0x805ABDF8) + result;
      if ( v27 == 2 )
      {
        mem<u16>(v28) = 0;
        ++t->at<u8>(25);
      }
      else if ( v27 >= 2 )
      {
        if ( v27 < 4 )
        {
          mem<u32>(v28 + 552) = 0;
          kill_task(P(t));
        }
      }
      else if ( t->at<u8>(25) )
      {
        if ( v27 >= 0 )
        {
          --mem<u32>(G<s32>(0x805ABDF8) + 1921636);
          --mem<u32>(G<s32>(0x805ABDF8) + 614696);
          v29 = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(156);
          if ( t->at<u32>(40) )
          {
            v30 = P(mem<u32>(v29 + 252));
            mem<u32>(v30 + (1)) = 0;
            mem<u32>(v30) = 0;
          }
          v31 = mem<u32>(v29 + 43820);
          if ( v31 )
            call_fn<void>(v31, P(t));
          ++t->at<u8>(25);
        }
      }
      else
      {
        mem<u16>(v28) |= 0x10u;
        ++t->at<u8>(25);
      }
      goto LABEL_95;
    case 9u:
      result = call_fn<s32>(mem<u32>(v5 + 43816), t);
      goto LABEL_95;
    default:
      goto LABEL_95;
  }
}

// 8012A3E4 em00_efc_die_task__FP7task_st
void em00_efc_die_task(task_st* t) {
  return kill_task(P(t));
}

// 8012A404 em00_efc_task__FP7task_st
void em00_efc_task(task_st* t) {
    s32 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;

  v2 = t->at<u32>(156);
  v4 = t->at<u32>(12);
  result = G<s32>(0x805ABDF8);
  v5 = G<s32>(0x805ABDF8) + 43896 * v2;
  if ( mem<u16>(v5) )
  {
    t->at<u32>(152) = 0;
    if ( mem<u16>(v5 + 4) && mem<u16>(v5 + 6) == 4 )
    {
      result = (s32)(gc<u8>(0x8033D73C)) + 108 * mem<s16>(v5 + 8);
      v6 = mem<s16>(result + 16);
      if ( v6 == 2 )
      {
        v7 = mem<u32>(v4 + 144);
        if ( v7 < 82 || v7 > 142 )
          t->at<u32>(152) = 1;
        else
          t->at<u32>(152) = 3;
      }
      else if ( v6 == 3 )
      {
        if ( mem<u32>(v4 + 144) == 77 )
          t->at<u32>(152) = 4;
        else
          t->at<u32>(152) = 1;
      }
    }
    if ( t->at<u32>(152) )
      return mul_matrix( P((u8*)(v5 + 156)), P((u8*)(mem<u32>(v5 + 252) + 1368)), P(&t->at<u8>(168)));
  }
  else
  {
    t->at<u32>(152) = 2;
    mem<u32>(t) = reinterpret_cast<u32>(&em00_efc_die_task);
    return;
  }
  return;
}

// 8012A518 em00_efc_init_task__FP7task_st
void em00_efc_init_task(task_st* t) {
    f64 v1 = 0;
    f64 v3 = 0;
    f64 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    f64 v12 = 0;

  v1 = 0.0f;
  v3 = 0.0f;
  v5 = 1.0f;
  v6 = t->at<u32>(12);
  t->at<u32>(156) = P(mem<u32>(v6 + 156));
  t->at<u32>(152) = 1;
  v12 = mem<u32>(v6 + 156) ^ 0x80000000;
  make_eparts( 578, (f32)((f64)(s32)(((u32)(s64)(v12)) ^ 0x80000000)), v1, v3, v5, P(&t->at<u8>(168)), P(&t->at<u8>(152)), nullptr, P(t));
  v7 = t->at<u32>(12);
  v8 = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(156);
  if ( mem<u16>(v8) )
  {
    t->at<u32>(152) = 0;
    if ( mem<u16>(v8 + 4) && mem<u16>(v8 + 6) == 4 )
    {
      v9 = mem<s16>((u32)((gc<u8>(0x8033D73C))) + 2 * (54 * mem<s16>(v8 + 8) + 8));
      if ( v9 == 2 )
      {
        v10 = mem<u32>(v7 + 144);
        if ( v10 < 82 || v10 > 142 )
          t->at<u32>(152) = 1;
        else
          t->at<u32>(152) = 3;
      }
      else if ( v9 == 3 )
      {
        if ( mem<u32>(v7 + 144) == 77 )
          t->at<u32>(152) = 4;
        else
          t->at<u32>(152) = 1;
      }
    }
    if ( t->at<u32>(152) )
      mul_matrix(P((u8*)(v8 + 156)), P((u8*)(mem<u32>(v8 + 252) + 1368)), P(&t->at<u8>(168)));
  }
  else
  {
    t->at<u32>(152) = 2;
    mem<u32>(t) = reinterpret_cast<u32>(&em00_efc_die_task);
  }
  mem<u32>(t) = reinterpret_cast<u32>(&em00_efc_task);
  return;
}

// 8012A698 em00_extra_open__FP7task_st
void em00_extra_open(task_st* t) {
  { b_make_task(em00_efc_init_task, P(t), 0x24270300u); return; }
}

// 8012A6CC em01_efc_task__FP7task_st
void em01_efc_task(task_st* t) {
    alignas(8) u8 frame_[392] = {};  // original stack layout
    MATRIX (&v25)[8] = *reinterpret_cast<MATRIX (*)[8]>(frame_ + 8);
    f32& v26 = *reinterpret_cast<f32*>(frame_ + 16);
    f32& v27 = *reinterpret_cast<f32*>(frame_ + 32);
    f32& v28 = *reinterpret_cast<f32*>(frame_ + 48);
    s64& v29 = *reinterpret_cast<s64*>(frame_ + 56);
    s64& v30 = *reinterpret_cast<s64*>(frame_ + 64);
    s64& v31 = *reinterpret_cast<s64*>(frame_ + 72);
    s32 v6 = 0;
    s32 v7 = 0;
    s32 result = 0;
    f32* v9 = nullptr;
    s32 v10 = 0;
    u32 v11 = 0;
    s32 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    f64 v16 = 0;
    f64 v17 = 0;
    f64 v18 = 0;
    f64 v19 = 0;
    f64 v20 = 0;

  v6 = t->at<u32>(12);
  v7 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(v6 + 156);
  result = 43896 * mem<u32>(v7 + 144);
  v9 = P((f32*)(G<s32>(0x805ABDF8) + result));
  if ( mem<u32>(v7 + 336) && (v10 = mem<s16>(v7 + 6), v10 != 10) )
  {
    if ( v10 == 4 )
    {
      result = (s32)(gc<u8>(0x8033D73C)) + 108 * mem<s16>(v7 + 8);
      if ( !mem<u16>(result + 16) )
      {
        result = mem<u32>(v6 + 144);
        if ( result >= 91 && result <= 111 )
        {
          v11 = result - 91;
          v12 = v11 << 30;
          result = v11 >> 31;
          if ( !(rol32(v12 - result, 2) + result) )
          {
            Se_On(0, 35, 0);
            if ( (game_rand() & 1) != 0 )
            {
              v13 = (f32)(mem<f32>(v9 + (18)) + mem<f32>(v9 + (21)));
              v14 = (f32)(mem<f32>(v9 + (19)) + mem<f32>(v9 + (22)));
              v15 = (f32)(mem<f32>(v9 + (20)) + mem<f32>(v9 + (23)));
              unit_matrix(P(v25));
              v29 = (u32)((game_rand() % 501) ^ 0x80000000);
              v16 = (f32)((f64)(s32)(((u32)(s64)(v29)) ^ 0x80000000));
              v30 = (u32)(((game_rand() % 360) << 16) ^ 0x80000000);
              v31 = (s32)(((f64)(s32)(((u32)(s64)(v30)) ^ 0x80000000)) / 360.0);
              rot_x_matrix(v31, P(v25));
              result = make_efc( 0, P(v9 + 39), P(&t->at<u8>(152)), 0, P(t), v13, (f32)ppc_fmadds(v27, (f32)v16, (f32)v14), (f32)ppc_fmadds(v28, (f32)v16, (f32)v15), 0.5f);
            }
            else
            {
              v17 = 0.0f;
              unit_matrix(P(v25));
              v31 = (u32)((game_rand() % 1001) ^ 0x80000000);
              v18 = (f32)((f64)(s32)(((u32)(s64)(v31)) ^ 0x80000000));
              v30 = (u32)(((game_rand() % 360) << 16) ^ 0x80000000);
              v29 = (s32)(((f64)(s32)(((u32)(s64)(v30)) ^ 0x80000000)) / 360.0);
              rot_y_matrix(v29, P(v25));
              v19 = (f32)ppc_fmadds(v26, (f32)v18, (f32)v17);
              v20 = (f32)ppc_fmadds(v28, (f32)v18, (f32)v17);
              unit_matrix(P(&t->at<u8>(168)));
              rot_y_matrix(-16384, P(&t->at<u8>(168)));
              trans_matrix(mem<f32>(v9 + (18)), mem<f32>(v9 + (19)), mem<f32>(v9 + (20)), P(&t->at<u8>(168)));
              make_eparts( 598, v19, 0.0f, v20, 1.0f, P(&t->at<u8>(168)), P(&t->at<u8>(152)), nullptr, P(t));
            }
          }
        }
      }
    }
  }
  else
  {
    kill_task(P(t));
  }
  return;
}

// 8012AA18 em01_extra_open__FP7task_st
void em01_extra_open(task_st* t) {
  { b_make_task(em01_efc_task, P(t), 0x24270300u); return; }
}

// 8012AA4C em03_atk_c__FP7task_st
void em03_atk_c(task_st* t) {
    s32 v1 = 0;
    s8 v3 = 0;
    s32 result = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    u64 v9 = 0;

  v3 = t->at<u8>(26);
  result = 43896 * t->at<u32>(156);
  v5 = G<s32>(0x805ABDF8) + result;
  if ( v3 == 1 )
  {
    while ( 1 )
    {
      result = b_seq(P(&t->at<u8>(52)), P(t), P(t->at<u32>(156)));
      if ( !result )
        break;
      v8 = mem<s16>(result + 2);
      if ( v8 == 49 )
      {
        ++t->at<u8>(26);
        break;
      }
      if ( v8 == 71 )
      {
        if ( mem<u16>(result + 4) == 1 )
        {
          t->at<u32>(176) = 1;
        }
        else if ( !mem<u16>(result + 4) )
        {
          mem<u16>(t->at<u32>(168) + 8) = 0;
          mem<u16>(t->at<u32>(168) + 12) = 0;
          mem<u16>(t->at<u32>(168) + 14) = 0;
          set_chr_anim(P(t->at<u32>(168)));
          mem<u32>(v5 + 52) = 1;
          t->at<u32>(172) = 0;
          t->at<u32>(176) = 0;
        }
      }
    }
    if ( mem<u32>(v5 + 52) )
    {
      do_chr_anim(P(t->at<u32>(168)));
      if ( t->at<u32>(176) )
      {
        result = t->at<u32>(172);
        if ( result )
          t->at<u32>(172) = P(result - 25);
        if ( t->at<s32>(172) > 0 )
        {
          v1 = 18;
        }
        else
        {
          t->at<u32>(172) = 0;
          mem<u32>(v5 + 52) = 0;
        }
      }
      else
      {
        result = t->at<u32>(172);
        if ( result != 255 )
        {
          t->at<u32>(172) = P(result + 8);
          if ( t->at<s32>(172) > 255 )
            t->at<u32>(172) = 255;
        }
        if ( t->at<u32>(172) == 255 )
          v1 = 17;
        else
          v1 = 18;
      }
      if ( mem<u32>(v5 + 52) )
      {
        v9 = name2id("e_mtat03");
        return disp_eob_extra( P((u8*)(v5 + 156)), P((u8*)(t->at<u32>(168) + 3864)), v9, P(t->at<u32>(172) | 0xFFFFFF00), v1, 12, nullptr);
      }
    }
  }
  else if ( v3 >= 1 )
  {
    if ( v3 < 3 && !t->at<u32>(160) )
    {
      result = b_get_judgment_cnt();
      if ( !result )
      {
        result = t->at<u8>(25) + 1;
        t->at<u8>(25) = P(result);
        t->at<u8>(26) = 0;
      }
    }
  }
  else if ( v3 >= 0 )
  {
    v6 = 0;
    v7 = 0;
    while ( v6 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
    {
      b_add_judgment_list( P(t->at<u32>(156)), P(mem<u32>(G<s32>(0x805ABDF8) + v7 + 614724)), mem<s16>(v5 + 8), mem<s16>(v5 + 10), P(&t->at<u8>(52)), 100);
      v7 += 4;
      ++v6;
    }
    ++t->at<u8>(26);
  }
  return;
}

// 8012ACDC em03_chg_req__FP7task_st
void em03_chg_req(task_st* t) {
    s32 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;

  v2 = t->at<u8>(26);
  result = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(156);
  if ( !v2 )
  {
    if ( mem<u8>(result + 43713) )
    {
      mem<u8>(result + 43713) = 0;
      v4 = mem<s16>(result + 43724);
      if ( mem<s16>(result + 234) != v4 )
      {
        v5 = mem<s16>(result + 232);
        mem<u16>(result + 234) = P(v4);
        v6 = v5 >> 8;
        if ( mem<u16>(result + 234) == 1 )
          mem<u16>(result + 43882) = -1;
        else
          mem<u16>(result + 43882) = P(mem<u16>((u32)((gc<u8>(0x8031D2F0))) + 2 * (52 * mem<s16>(result + 2) + 42)));
        if ( mem<u16>(result + 234) )
        {
          mem<u32>(result + 43824) = P(mem<u32>(gc<u8>(0x8034B030)));
          mem<u32>(result + 43828) = P(mem<u32>(gc<u8>(0x8034B034)));
          mem<u32>(result + 43832) = P(mem<u32>(gc<u8>(0x8034B038)));
          mem<u32>(result + 43836) = P(mem<s32>(gc<u8>(0x8034B03C)));
          mem<u32>(result + 43840) = P(mem<s32>(gc<u8>(0x8034B040)));
          mem<u32>(result + 43844) = P(mem<s32>(gc<u8>(0x8034B044)));
          mem<u32>(result + 43848) = P(mem<s32>(gc<u8>(0x8034B048)));
          mem<u32>(result + 43852) = P(mem<s32>(gc<u8>(0x8034B04C)));
        }
        else
        {
          mem<u32>(result + 43824) = P(mem<u32>(gc<u8>(0x8031D300) + 4 * (26 * mem<s16>(result + 2))));
          mem<u32>(result + 43828) = P(mem<u32>(gc<u8>(0x8031D300) + 4 * (26 * mem<s16>(result + 2) + 1)));
          mem<u32>(result + 43832) = P(mem<u32>(gc<u8>(0x8031D300) + 4 * (26 * mem<s16>(result + 2) + 2)));
          mem<u32>(result + 43836) = P(mem<u32>(gc<u8>(0x8031D300) + 4 * (26 * mem<s16>(result + 2) + 3)));
          mem<u32>(result + 43840) = P(mem<u32>(gc<u8>(0x8031D300) + 4 * (26 * mem<s16>(result + 2) + 4)));
          mem<u32>(result + 43844) = P(mem<u32>(gc<u8>(0x8031D300) + 4 * (26 * mem<s16>(result + 2) + 5)));
          mem<u32>(result + 43848) = P(mem<u32>(gc<u8>(0x8031D300) + 4 * (26 * mem<s16>(result + 2) + 6)));
          mem<u32>(result + 43852) = P(mem<u32>(gc<u8>(0x8031D300) + 4 * (26 * mem<s16>(result + 2) + 7)));
        }
        if ( !v6 )
        {
          mem<u16>(result + 232) = P(mem<u16>(result + 234));
          B_EM_SET_ANIM( P((u8*)result), mem<s16>(result + 232), -mem<s16>((u32)((gc<u8>(0x8031D2F0))) + 2 * (52 * mem<s16>(result + 2) + 29)), 1);
        }
      }
    }
    ++t->at<u8>(25);
  }
  return;
}

// 8012AEE0 em03_idol_task__FP7task_st
void em03_idol_task(task_st* t) {
    s32 v1 = 0;
    s32 result = 0;
    s32 v3 = 0;

  v1 = t->at<u32>(156);
  result = G<s32>(0x805ABDF8);
  v3 = G<s32>(0x805ABDF8) + 43896 * v1;
  if ( mem<u16>(v3 + 2) != 107 && !mem<u16>(v3 + 232) && !mem<u16>(v3 + 6) && !mem<u16>(v3 + 238) )
  {
    result = mem<u32>(v3 + 252);
    if ( !mem<u16>(result + 12) )
    {
      if ( mem<u16>(v3 + 4) )
        return Se_On(0, (s16)(v1 + 128), 0);
    }
  }
  return;
}

// 8012AF74 sub_8012AF74
u32* sub_8012AF74(s32 a1) {
    u32* result = nullptr;

  result = P(mem<u32>(a1 + 168));
  mem<u32>(result + (1)) = 0;
  mem<u32>(result) = 0;
  return result;
}

// 8012AF88 em03_extra_open__FP7task_st
void em03_extra_open(task_st* t) {
    s32 v2 = 0;
    u64 v3 = 0;
    s32 result = 0;

  v2 = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(156);
  v3 = name2id("e_mtat03");
  t->at<u32>(168) = P(alloc_chr_info(v3));
  mem<u16>(t->at<u32>(168) + 8) = 0;
  mem<u16>(t->at<u32>(168) + 12) = 0;
  mem<u16>(t->at<u32>(168) + 14) = 0;
  set_chr_anim(P(t->at<u32>(168)));
  mem<u32>(v2 + 43820) = P(0x8012AF74u);
  mem<u32>(v2 + 43792) = P(reinterpret_cast<u32>(&em03_chg_req));
  mem<u32>(v2 + 43812) = P(reinterpret_cast<u32>(&em03_idol_task));
  mem<u32>(v2 + 52) = 0;
  t->at<u32>(176) = 0;
  if ( mem<u16>(v2 + 234) == 1 )
    mem<u16>(v2 + 43882) = -1;
  else
    mem<u16>(v2 + 43882) = P(mem<u16>((u32)((gc<u8>(0x8031D2F0))) + 2 * (52 * mem<s16>(v2 + 2) + 42)));
  result = v2 + 0x10000;
  if ( mem<u16>(v2 + 234) )
  {
    mem<u32>(v2 + 43824) = P(mem<u32>(gc<u8>(0x8034B030)));
    mem<u32>(v2 + 43828) = P(mem<u32>(gc<u8>(0x8034B034)));
    mem<u32>(v2 + 43832) = P(mem<u32>(gc<u8>(0x8034B038)));
    mem<u32>(v2 + 43836) = P(mem<s32>(gc<u8>(0x8034B03C)));
    mem<u32>(v2 + 43840) = P(mem<s32>(gc<u8>(0x8034B040)));
    mem<u32>(v2 + 43844) = P(mem<s32>(gc<u8>(0x8034B044)));
    mem<u32>(v2 + 43848) = P(mem<s32>(gc<u8>(0x8034B048)));
    mem<u32>(v2 + 43852) = P(mem<s32>(gc<u8>(0x8034B04C)));
  }
  else
  {
    mem<u32>(v2 + 43824) = P(mem<u32>(gc<u8>(0x8031D300) + 4 * (26 * mem<s16>(v2 + 2))));
    mem<u32>(v2 + 43828) = P(mem<u32>(gc<u8>(0x8031D300) + 4 * (26 * mem<s16>(v2 + 2) + 1)));
    mem<u32>(v2 + 43832) = P(mem<u32>(gc<u8>(0x8031D300) + 4 * (26 * mem<s16>(v2 + 2) + 2)));
    mem<u32>(v2 + 43836) = P(mem<u32>(gc<u8>(0x8031D300) + 4 * (26 * mem<s16>(v2 + 2) + 3)));
    mem<u32>(v2 + 43840) = P(mem<u32>(gc<u8>(0x8031D300) + 4 * (26 * mem<s16>(v2 + 2) + 4)));
    mem<u32>(v2 + 43844) = P(mem<u32>(gc<u8>(0x8031D300) + 4 * (26 * mem<s16>(v2 + 2) + 5)));
    mem<u32>(v2 + 43848) = P(mem<u32>(gc<u8>(0x8031D300) + 4 * (26 * mem<s16>(v2 + 2) + 6)));
    mem<u32>(v2 + 43852) = P(mem<u32>(gc<u8>(0x8031D300) + 4 * (26 * mem<s16>(v2 + 2) + 7)));
  }
  return;
}

// 8012B174 sub_8012B174
s32 sub_8012B174(s32 a1) {
    s32 v2 = 0;
    s32 v3 = 0;

  v2 = mem<u32>(a1 + 12);
  v3 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(v2 + 156);
  if ( b_disp_task_kill_check(P((u8*)v3)) )
  {
    Se_Off(0, mem<s16>(v3 + 43868));
    { kill_task(P((u32)a1)); return 0; }
  }
  else
  {
    if ( b_obj_disp_check(P((u8*)v3)) )
      btl_normal_disp( P((u8*)v3), P(mem<u32>(v2 + 40)), P(mem<u32>(v2 + 44)), P(mem<u32>(v2 + 48)));
    return b_em_se_ctrl(P((u8*)v3));
  }
}

// 8012B220 sub_8012B220
s32 sub_8012B220(s32 a1) {
    s32 v1 = 0;
    s32 result = 0;

  v1 = mem<u32>(a1 + 156);
  result = 43896 * v1 + 43868;
  mem<u16>(G<s32>(0x805ABDF8) + result) = P(mem<s16>(gc<u8>(0x805AB8B8) + 2 * ((v1 - 3) % 3)));
  return result;
}

// 8012B270 sub_8012B270
s32 sub_8012B270(s32 a1) {
    s32 v2 = 0;
    s32 v3 = 0;

  v2 = mem<u32>(a1 + 12);
  v3 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(v2 + 156);
  if ( b_disp_task_kill_check(P((u8*)v3)) )
  {
    Se_Off(0, mem<s16>(v3 + 43868));
    { kill_task(P((u32)a1)); return 0; }
  }
  else
  {
    if ( b_obj_disp_check(P((u8*)v3)) )
      btl_normal_disp( P((u8*)v3), P(mem<u32>(v2 + 40)), P(mem<u32>(v2 + 44)), P(mem<u32>(v2 + 48)));
    return b_em_se_ctrl(P((u8*)v3));
  }
}

// 8012B31C sub_8012B31C
s32 sub_8012B31C(s32 a1) {
    s32 v1 = 0;
    s32 result = 0;

  v1 = mem<u32>(a1 + 156);
  result = 43896 * v1 + 43868;
  mem<u16>(G<s32>(0x805ABDF8) + result) = P(mem<s16>(gc<u8>(0x805AB8C0) + 2 * ((v1 - 3) % 3)));
  return result;
}

// 8012B36C em07_idol_task__FP7task_st
void em07_idol_task(task_st* t) {
    s32 v1 = 0;
    s32 result = 0;
    s32 v3 = 0;

  v1 = t->at<u32>(156);
  result = G<s32>(0x805ABDF8);
  v3 = G<s32>(0x805ABDF8) + 43896 * v1;
  if ( !mem<u16>(v3 + 232) && !mem<u16>(v3 + 238) )
  {
    result = mem<u32>(v3 + 252);
    if ( !mem<u16>(result + 12) )
    {
      if ( mem<u16>(v3 + 4) )
        return Se_On(0, mem<s16>(gc<u8>(0x805AB8C8) + 2 * (v1 - 3)), 0);
    }
  }
  return;
}

// 8012B3F0 sub_8012B3F0
s32 sub_8012B3F0(s32 a1) {
    s32 result = 0;

  result = 43896 * mem<u32>(a1 + 156) + 43812;
  mem<u32>(G<s32>(0x805ABDF8) + result) = P(reinterpret_cast<u32>(&em07_idol_task));
  return result;
}

// 8012B41C em08_idol_task__FP7task_st
void em08_idol_task(task_st* t) {
    s32 result = 0;
    s32 v2 = 0;

  result = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(156);
  if ( !mem<u16>(result + 232) && !mem<u16>(result + 6) && !mem<u16>(result + 238) )
  {
    if ( mem<u16>(result + 4) )
    {
      result = mem<u32>(result + 252);
      v2 = mem<s16>(result + 12);
      if ( v2 == 7 || v2 == 42 )
        return Se_On(0, 256, 0);
    }
  }
  return;
}

// 8012B4A8 sub_8012B4A8
s32 sub_8012B4A8(s32 a1) {
    s32 result = 0;

  result = 43896 * mem<u32>(a1 + 156) + 43812;
  mem<u32>(G<s32>(0x805ABDF8) + result) = P(reinterpret_cast<u32>(&em08_idol_task));
  return result;
}

// 8012B4D4 em0a_skill112__FP7task_st
void em0a_skill112(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = (s8)mem<u8>(a1 + 26);
  v3 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(a1 + 156);
  if ( v2 == 2 )
  {
    make_efc( 4, 0, 0, 0, P(a1), (f32)(mem<f32>(v3 + 72) + mem<f32>(v3 + 84)), (f32)(mem<f32>(v3 + 76) + mem<f32>(v3 + 88)), (f32)(mem<f32>(v3 + 80) + mem<f32>(v3 + 92)), 1.0f);
    Se_On(0, 30, 0);
    t->at<u32>(32) = 0;
    mem<u16>(v3 + 46) = 255;
    mem<u16>(v3 + 44) = 2;
    ++t->at<u8>(26);
  }
  else if ( v2 >= 2 )
  {
    if ( v2 == 4 )
    {
      if ( !mem<u32>(a1 + 160) )
      {
        a1 = P((u32)b_get_judgment_cnt());
        if ( !a1 )
        {
          t->at<u8>(25) = 11;
          t->at<u8>(26) = 0;
          return;
        }
      }
    }
    else if ( v2 < 4 && (s32)++mem<u32>(a1 + 32) > 60 && !mem<u16>(v3 + 44) )
    {
      enemy_close(P(a1));
      ++t->at<u8>(26);
    }
  }
  else if ( mem<u8>(a1 + 26) )
  {
    if ( v2 >= 0 )
    {
      while ( 1 )
      {
        a1 = P((u32)b_seq(P(&t->at<u8>(52)), P(t), P(t->at<u32>(156))));
        if ( !a1 )
          break;
        if ( mem<u16>(a1 + 2) == 49 )
        {
          mem<u32>(v3 + 336) = 0;
          ++t->at<u8>(26);
          break;
        }
      }
      if ( t->at<u32>(144) == 15 )
      {
        ++t->at<u8>(26);
      }
    }
  }
  else
  {
    v4 = 0;
    v5 = 0;
    while ( v4 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
    {
      b_add_judgment_list( P(t->at<u32>(156)), P(mem<u32>(G<s32>(0x805ABDF8) + v5 + 614724)), mem<s16>(v3 + 8), mem<s16>(v3 + 10), P(&t->at<u8>(52)), 100);
      v5 += 4;
      ++v4;
    }
    ++t->at<u8>(26);
  }
  return;
}

// 8012B6EC em0a_chg_req__FP7task_st
void em0a_chg_req(task_st* t) {
    s8 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    f64 v5 = 0;
    s32 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;

  v2 = t->at<u8>(26);
  result = 43896 * t->at<u32>(156);
  v4 = G<s32>(0x805ABDF8) + result;
  if ( v2 == 1 )
  {
    v6 = ++t->at<u32>(32);
    if ( v6 < 60 )
    {
      v9 = v6 ^ 0x80000000;
      mem<f32>(v4 + 212) = ppc_fmadds(mem<f32>(v4 + 43716), (f32)(1.0f - (f32)((f32)(60.0f - (f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000))) / 60.0f)), (f32)(mem<f32>(v4 + 43720) * (f32)(1.0f - (f32)(1.0f - (f32)((f32)(60.0f - (f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000))) / 60.0f)))));
      return;
    }
    else
    {
      mem<u16>(v4 + 234) = P(mem<u16>(v4 + 43724));
      mem<u16>(v4 + 232) = P(mem<u16>(v4 + 234));
      B_EM_SET_ANIM(P((u8*)v4), mem<s16>(v4 + 232), -11, 1);
      b_camera_reset();
      v7 = 4.0f;
      mem<f32>(v4 + 212) = mem<f32>(v4 + 43716);
      if ( v7 == mem<f32>(v4 + 212) )
        make_efc(430, P(v4 + 156), 0, 0, 0, 0.0f, 0.0f, 0.0f, 1.0f);
      t->at<u32>(32) = 0;
      ++t->at<u8>(26);
    }
  }
  else if ( v2 >= 1 )
  {
    if ( v2 < 3 )
    {
      result = t->at<u32>(32);
      t->at<u32>(32) = P(result + 1);
      if ( t->at<s32>(32) > 120 )
      {
        v8 = 2.0f;
        ++t->at<u8>(25);
        t->at<u8>(26) = 0;
        result = v4 + 0x10000;
        if ( v8 == mem<f32>(v4 + 212) )
          mem<u32>(v4 + 43824) = P((gc<u8>(0x8034BB40)));
        else
          mem<u32>(v4 + 43824) = P((gc<u8>(0x8034BC40)));
      }
    }
  }
  else if ( v2 >= 0 )
  {
    if ( mem<u8>(v4 + 43713) )
    {
      mem<u8>(v4 + 43713) = 0;
      b_camera_reset();
      v5 = 2.0f;
      mem<f32>(v4 + 43720) = mem<f32>(v4 + 212);
      t->at<u32>(32) = 0;
      if ( v5 == mem<f32>(v4 + 43716) )
        Se_On(0, 424, 0);
      if ( 4.0f == mem<f32>(v4 + 43716) )
        b_stream_start(170);
      ++t->at<u8>(26);
    }
    else
    {
      ++t->at<u8>(25);
    }
  }
  return;
}

// 8012B93C sub_8012B93C
s32 sub_8012B93C(s32 a1) {
    s32 result = 0;

  result = 43896 * mem<u32>(a1 + 156) + 43792;
  mem<u32>(G<s32>(0x805ABDF8) + result) = P(reinterpret_cast<u32>(&em0a_chg_req));
  return result;
}

// 8012B968 em0c_skill115__FP7task_st
void em0c_skill115(task_st* t) {
    s32 v2 = 0;
    s8 v3 = 0;
    s32 result = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    f32* v11 = nullptr;
    s32 v12 = 0;
    u32 v13[4] = {};

  v2 = t->at<u32>(156);
  v3 = t->at<u8>(26);
  result = 43896 * v2;
  v5 = G<s32>(0x805ABDF8) + 43896 * v2;
  if ( v3 == 1 )
  {
    while ( 1 )
    {
      result = b_seq(P(&t->at<u8>(52)), P(t), P(t->at<u32>(156)));
      if ( !result )
        break;
      v12 = mem<s16>(result + 2);
      if ( v12 == 71 )
      {
        if ( !mem<u16>(result + 4) )
        {
          mem<u16>(v5 + 46) = 255;
          mem<u16>(v5 + 44) = 2;
        }
      }
      else if ( v12 == 49 )
      {
        result = t->at<u8>(26);
        t->at<u8>(26) = P(result + 1);
        return;
      }
    }
  }
  else if ( v3 >= 1 )
  {
    if ( v3 < 3 && !t->at<u32>(160) )
    {
      result = b_get_judgment_cnt();
      if ( !result )
        t->at<u8>(25) = 10;
    }
  }
  else if ( v3 >= 0 )
  {
    if ( mem<u32>(G<s32>(0x805ABDF8) + 614724) == v2 )
    {
      v6 = 3;
      v7 = 0;
      v8 = 0;
      do
      {
        if ( v6 != t->at<u32>(156) && b_life_check(v6) )
        {
          v13[v8] = v6;
          ++v7;
          ++v8;
        }
        ++v6;
      }
      while ( v6 < 7 );
      mem<u32>(G<s32>(0x805ABDF8) + 614724) = P(v13[game_rand() % v7]);
    }
    v9 = 0;
    v10 = 0;
    mem<u32>(v5 + 144) = P(mem<u32>(G<s32>(0x805ABDF8) + 614724));
    v11 = P((f32*)(G<s32>(0x805ABDF8) + 43896 * mem<u32>(G<s32>(0x805ABDF8) + 614724)));
    mem<f32>(v5 + 132) = mem<f32>(v11 + (18)) - (f32)(mem<f32>(v5 + 204) + mem<f32>(v11 + (51)));
    mem<f32>(v5 + 136) = mem<f32>(v5 + 76);
    mem<f32>(v5 + 140) = mem<f32>(v11 + (20));
    while ( v9 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
    {
      b_add_judgment_list( P(t->at<u32>(156)), P(mem<u32>(G<s32>(0x805ABDF8) + v10 + 614724)), mem<s16>(v5 + 8), mem<s16>(v5 + 10), P(&t->at<u8>(52)), 100);
      v10 += 4;
      ++v9;
    }
    ++t->at<u8>(26);
  }
  return;
}

// 8012BB84 sub_8012BB84
f32* sub_8012BB84(s32 a1) {
    s32 v1 = 0;
    f32* result = nullptr;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;

  v1 = mem<u32>(a1 + 156);
  result = P((f32*)(G<s32>(0x805ABDF8) + 43896 * v1));
  if ( v1 == 6 )
  {
    v7 = -1500.0f;
    v8 = -1800.0f;
    mem<f32>(result + (19)) = -1500.0f;
    mem<f32>(result + (16)) = v7;
    mem<f32>(result + (20)) = v8;
    mem<f32>(result + (17)) = v8;
  }
  else if ( v1 - 3 < 3 )
  {
    if ( v1 == 3 )
    {
      v3 = -1500.0f;
      v4 = 1800.0f;
      mem<f32>(result + (19)) = -1500.0f;
      mem<f32>(result + (16)) = v3;
      mem<f32>(result + (20)) = v4;
      mem<f32>(result + (17)) = v4;
    }
    else if ( v1 - 3 >= 0 )
    {
      v5 = -2500.0f;
      v6 = 0.0f;
      mem<f32>(result + (19)) = -2500.0f;
      mem<f32>(result + (16)) = v5;
      mem<f32>(result + (20)) = v6;
      mem<f32>(result + (17)) = v6;
    }
  }
  return result;
}

// 8012BC10 sub_8012BC10
s32 sub_8012BC10(s32 a1) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 result = 0;

  v2 = mem<u32>(a1 + 12);
  v3 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(v2 + 156);
  if ( b_disp_task_kill_check(P((u8*)v3)) )
    { kill_task(P((u32)a1)); return 0; }
  result = b_obj_disp_check(P((u8*)v3));
  if ( result )
    result = btl_normal_disp( P((u8*)v3), P(mem<u32>(v2 + 40)), P(mem<u32>(v2 + 44)), P(mem<u32>(v2 + 48)));
  if ( mem<u32>(v2 + 152) != 2 )
  {
    result = b_obj_disp_check(P((u8*)v3));
    if ( result )
      mem<u32>(v2 + 152) = P(mem<u32>(v3 + 52));
    else
      mem<u32>(v2 + 152) = 0;
  }
  return result;
}

// 8012BCD4 sub_8012BCD4
u32* sub_8012BCD4(s32 a1) {
    s32 v1 = 0;
    s32 v2 = 0;
    u32* v3 = nullptr;
    u32* v4 = nullptr;
    u32* v5 = nullptr;
    u32* v6 = nullptr;
    u32* v7 = nullptr;
    u32* result = nullptr;

  v1 = mem<u32>(a1 + 156);
  v2 = G<s32>(0x805ABDF8);
  mem<u32>(a1 + 152) = 2;
  v3 = P(mem<u32>(v2 + 43896 * v1 + 42652));
  mem<u32>(v3 + (1)) = 0;
  mem<u32>(v3) = 0;
  v4 = P(mem<u32>(v2 + 43896 * v1 + 42656));
  mem<u32>(v4 + (1)) = 0;
  mem<u32>(v4) = 0;
  v5 = P(mem<u32>(v2 + 43896 * v1 + 42660));
  mem<u32>(v5 + (1)) = 0;
  mem<u32>(v5) = 0;
  v6 = P(mem<u32>(v2 + 43896 * v1 + 42664));
  mem<u32>(v6 + (1)) = 0;
  mem<u32>(v6) = 0;
  v7 = P(mem<u32>(v2 + 43896 * v1 + 42668));
  mem<u32>(v7 + (1)) = 0;
  mem<u32>(v7) = 0;
  result = P(mem<u32>(v2 + 43896 * v1 + 42672));
  mem<u32>(result + (1)) = 0;
  mem<u32>(result) = 0;
  return result;
}

// 8012BD48 em0e_chg_req__FP7task_st
void em0e_chg_req(task_st* t) {
    s32 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    s32 v5 = 0;

  v2 = t->at<u8>(26);
  result = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(156);
  if ( !v2 )
  {
    if ( mem<u8>(result + 43713) )
    {
      mem<u8>(result + 43713) = 0;
      v4 = mem<s16>(result + 43724);
      if ( mem<s16>(result + 234) != v4 )
      {
        v5 = mem<s16>(result + 232) >> 8;
        mem<u16>(result + 234) = P(v4);
        if ( !v5 )
        {
          mem<u16>(result + 232) = P(mem<u16>(result + 234));
          B_EM_SET_ANIM( P((u8*)result), mem<s16>(result + 232), -mem<s16>((u32)((gc<u8>(0x8031D2F0))) + 2 * (52 * mem<s16>(result + 2) + 29)), 1);
        }
      }
    }
    ++t->at<u8>(25);
  }
  return;
}

// 8012BE0C em0e_extra_open__FP7task_st
void em0e_extra_open(task_st* t) {
    u32* v2 = nullptr;
    u64 v3 = 0;
    u64 v4 = 0;
    u64 v5 = 0;
    u64 v6 = 0;
    u64 v7 = 0;
    u64 v8 = 0;
    u32* v9 = nullptr;
    s32 i = 0;
    f64 v11 = 0;
    f64 v12 = 0;

  v2 = P((u32*)(G<s32>(0x805ABDF8) + 43896 * t->at<u32>(156)));
  v3 = name2id("E_KIMD01");
  mem<u32>(v2 + (10663)) = P(alloc_chr_info(v3));
  v4 = name2id("E_KIMD02");
  mem<u32>(v2 + (10664)) = P(alloc_chr_info(v4));
  v5 = name2id("E_KLJD00");
  mem<u32>(v2 + (10665)) = P(alloc_chr_info(v5));
  v6 = name2id("E_KLJD01");
  mem<u32>(v2 + (10666)) = P(alloc_chr_info(v6));
  v7 = name2id("E_KLJD02");
  mem<u32>(v2 + (10667)) = P(alloc_chr_info(v7));
  v8 = name2id("E_KLJD03");
  v9 = P(v2);
  mem<u32>(v2 + (10668)) = P(alloc_chr_info(v8));
  for ( i = 0; i < 6; ++i )
  {
    mem<u16>(mem<u32>(v9 + (10663)) + 8) = 0;
    mem<u16>(mem<u32>(v9 + (10663)) + 12) = 0;
    mem<u16>(mem<u32>(v9 + (10663)) + 14) = 1;
    set_chr_anim(P((u8*)mem<u32>(v9 + (10663))));
    ++v9;
  }
  v11 = 0.0f;
  mem<u32>(v2 + (13)) = 1;
  v12 = 1.0f;
  t->at<u32>(152) = 1;
  make_efc(261, P(v2 + 39), P(&t->at<u8>(152)), P(v2 + 10650), P(t), v11, v11, v11, v12);
  mem<u32>(v2 + (10955)) = P(0x8012BCD4u);
  mem<u32>(v2 + (10948)) = P(reinterpret_cast<u32>(&em0e_chg_req));
  return;
}

// 8012BF64 em50_disp_task__FP7task_st
void em50_disp_task(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;

  v2 = t->at<u32>(12);
  v3 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(v2 + 156);
  if ( b_disp_task_kill_check(P((u8*)v3)) )
  {
    Se_Off(0, mem<s16>(v3 + 43868));
    return kill_task(P(t));
  }
  else
  {
    if ( b_obj_disp_check(P((u8*)v3)) )
    {
      btl_normal_disp( P((u8*)v3), P(mem<u32>(v2 + 40)), P(mem<u32>(v2 + 44)), P(mem<u32>(v2 + 48)));
      btl_normal_disp(P((u8*)v3), "e50", nullptr, nullptr);
    }
    if ( !mem<u16>(v3 + 43870) )
    {
      mem<u16>(v3 + 43870) = 1;
      mem<u16>(v3 + 43872) = 0;
      mem<u16>(v3 + 43874) = P(mem<u16>(v3 + 232));
    }
    mem<u16>(v3 + 43876) = -1;
    if ( mem<u16>(v3 + 4) && !mem<u16>(v3 + 43872) )
      mem<u16>(v3 + 43876) = 1;
    v5 = mem<s16>(v3 + 232);
    if ( v5 == 256 || v5 == 257 || v5 == 512 )
      mem<u16>(v3 + 43876) = 0;
    v6 = mem<s16>(v3 + 232);
    if ( v6 != 256 && v6 != 512 )
    {
      v7 = mem<s16>(v3 + 43874);
      if ( v7 == 256 || v7 == 512 )
        mem<u16>(v3 + 43876) = 1;
    }
    if ( !mem<u16>(v3 + 4) )
      mem<u16>(v3 + 43876) = 0;
    v8 = mem<s16>(v3 + 43876);
    if ( v8 == 1 )
    {
      Se_On(0, mem<s16>(v3 + 43868), 0);
    }
    else if ( !(u16)v8 )
    {
      Se_Off(0, mem<s16>(v3 + 43868));
    }
    mem<u16>(v3 + 43872) = P(mem<u16>(v3 + 4));
    mem<u16>(v3 + 43874) = P(mem<u16>(v3 + 232));
    return;
  }
}

// 8012C134 em3b_disp_task__FP7task_st
void em3b_disp_task(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;

  v2 = t->at<u32>(12);
  v3 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(v2 + 156);
  if ( b_disp_task_kill_check(P((u8*)v3)) )
  {
    Se_Off(0, mem<s16>(v3 + 43868));
    return kill_task(P(t));
  }
  else
  {
    if ( b_obj_disp_check(P((u8*)v3)) )
    {
      btl_normal_disp( P((u8*)v3), P(mem<u32>(v2 + 40)), P(mem<u32>(v2 + 44)), P(mem<u32>(v2 + 48)));
      btl_normal_disp(P((u8*)v3), "e3b", nullptr, nullptr);
    }
    if ( !mem<u16>(v3 + 43870) )
    {
      mem<u16>(v3 + 43870) = 1;
      mem<u16>(v3 + 43872) = 0;
      mem<u16>(v3 + 43874) = P(mem<u16>(v3 + 232));
    }
    mem<u16>(v3 + 43876) = -1;
    if ( mem<u16>(v3 + 4) && !mem<u16>(v3 + 43872) )
      mem<u16>(v3 + 43876) = 1;
    v5 = mem<s16>(v3 + 232);
    if ( v5 == 256 || v5 == 257 || v5 == 512 )
      mem<u16>(v3 + 43876) = 0;
    v6 = mem<s16>(v3 + 232);
    if ( v6 != 256 && v6 != 512 )
    {
      v7 = mem<s16>(v3 + 43874);
      if ( v7 == 256 || v7 == 512 )
        mem<u16>(v3 + 43876) = 1;
    }
    if ( !mem<u16>(v3 + 4) )
      mem<u16>(v3 + 43876) = 0;
    v8 = mem<s16>(v3 + 43876);
    if ( v8 == 1 )
    {
      Se_On(0, mem<s16>(v3 + 43868), 0);
    }
    else if ( !(u16)v8 )
    {
      Se_Off(0, mem<s16>(v3 + 43868));
    }
    mem<u16>(v3 + 43872) = P(mem<u16>(v3 + 4));
    mem<u16>(v3 + 43874) = P(mem<u16>(v3 + 232));
    return;
  }
}

// 8012C304 em0f_disp_task__FP7task_st
void em0f_disp_task(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    u32 v7 = 0;
    u32 v8 = 0;
    u64 v9 = 0;
    u64 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;

  v2 = t->at<u32>(12);
  v3 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(v2 + 156);
  if ( b_disp_task_kill_check(P((u8*)v3)) )
  {
    Se_Off(0, mem<s16>(v3 + 43868));
    return kill_task(P(t));
  }
  else
  {
    v5 = mem<u32>(v3 + 16);
    v6 = mem<u32>(v3 + 24);
    v7 = mem<u32>(v3 + 36);
    v8 = mem<u32>(v3 + 32);
    if ( b_obj_disp_check(P((u8*)v3)) )
    {
      btl_normal_disp( P((u8*)v3), P(mem<u32>(v2 + 40)), P(mem<u32>(v2 + 44)), P(mem<u32>(v2 + 48)));
      if ( mem<u32>(v3 + 52) == 1 )
        mem<u32>(v3 + 572) &= ~8u;
      if ( !mem<u32>(v3 + 52) )
      {
        v9 = name2id("ewf");
        disp_eob_extra( P((u8*)(v3 + 156)), P((u8*)(mem<u32>(v3 + 252) + 3864)), v9, v8, v5, v6, P((u8*)(v3 + 48)));
        v10 = name2id("ewf_kag0");
        disp_eob_extra( P((u8*)(v3 + 156)), P((u8*)(mem<u32>(v3 + 252) + 3864)), v10, v7, 17, -1, nullptr);
      }
    }
    if ( !mem<u16>(v3 + 43870) )
    {
      mem<u16>(v3 + 43870) = 1;
      mem<u16>(v3 + 43872) = 0;
      mem<u16>(v3 + 43874) = P(mem<u16>(v3 + 232));
    }
    mem<u16>(v3 + 43876) = -1;
    if ( mem<u16>(v3 + 4) && !mem<u16>(v3 + 43872) )
      mem<u16>(v3 + 43876) = 1;
    v11 = mem<s16>(v3 + 232);
    if ( v11 == 256 || v11 == 257 || v11 == 512 )
      mem<u16>(v3 + 43876) = 0;
    v12 = mem<s16>(v3 + 232);
    if ( v12 != 256 && v12 != 512 )
    {
      v13 = mem<s16>(v3 + 43874);
      if ( v13 == 256 || v13 == 512 )
        mem<u16>(v3 + 43876) = 1;
    }
    if ( !mem<u16>(v3 + 4) )
      mem<u16>(v3 + 43876) = 0;
    v14 = mem<s16>(v3 + 43876);
    if ( v14 == 1 )
    {
      Se_On(0, mem<s16>(v3 + 43868), 0);
    }
    else if ( !(u16)v14 )
    {
      Se_Off(0, mem<s16>(v3 + 43868));
    }
    mem<u16>(v3 + 43872) = P(mem<u16>(v3 + 4));
    mem<u16>(v3 + 43874) = P(mem<u16>(v3 + 232));
    return;
  }
}

// 8012C548 b_em_se_ctrl__FP11BTL_FIGHTER
s32 b_em_se_ctrl(u8* a1) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;

  if ( !at<u16>(a1, 43870) )
  {
    at<u16>(a1, 43870) = 1;
    at<u16>(a1, 43872) = 0;
    at<u16>(a1, 43874) = P(at<u16>(a1, 232));
  }
  at<u16>(a1, 43876) = -1;
  if ( at<u16>(a1, 4) && !at<u16>(a1, 43872) )
    at<u16>(a1, 43876) = 1;
  v2 = at<s16>(a1, 232);
  if ( v2 == 256 || v2 == 257 || v2 == 512 )
    at<u16>(a1, 43876) = 0;
  v3 = at<s16>(a1, 232);
  if ( v3 != 256 && v3 != 512 )
  {
    v4 = at<s16>(a1, 43874);
    if ( v4 == 256 || v4 == 512 )
      at<u16>(a1, 43876) = 1;
  }
  if ( !at<u16>(a1, 4) )
    at<u16>(a1, 43876) = 0;
  v5 = at<s16>(a1, 43876);
  if ( v5 == 1 )
  {
    Se_On(0, at<s16>(a1, 43868), 0);
  }
  else if ( !(u16)v5 )
  {
    Se_Off(0, at<s16>(a1, 43868));
  }
  at<u16>(a1, 43872) = P(at<u16>(a1, 4));
  at<u16>(a1, 43874) = P(at<u16>(a1, 232));
  return (s32)(a1 + 0x10000);
}

// 8012C688 sub_8012C688
s32 sub_8012C688(s32 a1) {
    s32 v1 = 0;
    s32 result = 0;

  v1 = mem<u32>(a1 + 156);
  result = 43896 * v1 + 43868;
  mem<u16>(G<s32>(0x805ABDF8) + result) = P(v1 % 3 + 405);
  return result;
}

// 8012C6CC em10_skill120__FP7task_st
void em10_skill120(task_st* t) {
    alignas(8) u8 frame_[48] = {};  // original stack layout
    f32& v10 = *reinterpret_cast<f32*>(frame_ + 8);
    f32& v11 = *reinterpret_cast<f32*>(frame_ + 12);
    f32 (&v12)[2] = *reinterpret_cast<f32 (*)[2]>(frame_ + 16);
    u8* v2 = nullptr;
    s8 v3 = 0;
    s32 result = 0;
    u32* v5 = nullptr;
    s32 le_min_player_pos__Fv = 0;
    s32 v7 = 0;
    u8* v8 = nullptr;
    s32 i = 0;

  v2 = P(&t->at<u8>(24));
  v3 = t->at<u8>(26);
  result = 43896 * t->at<u32>(156);
  v5 = P((u32*)(G<s32>(0x805ABDF8) + result));
  if ( v3 == 1 )
  {
    while ( 1 )
    {
      result = b_seq(P(v2 + 28), P(t), at<u32>(v2, 132));
      if ( !result )
        break;
      v7 = mem<s16>(result + 2);
      if ( v7 == 49 )
      {
        result = v2[2];
        v2[2] = result + 1;
        return;
      }
      if ( v7 == 71 )
      {
        if ( mem<u16>(result + 4) == 1 )
        {
          at<u32>(v2, 144) = 3;
          at<u32>(v2, 148) = 3;
          at<u32>(v2, 152) = 3;
          at<u32>(v2, 156) = 3;
          at<u32>(v2, 160) = 3;
          at<u32>(v2, 164) = 3;
          at<u32>(v2, 168) = 3;
          mem<u32>(&v2[4 * mem<u32>(v5 + (36)) + 144]) = 2;
          Se_On(0, 138, 0);
        }
        else if ( !mem<u16>(result + 4) )
        {
          v8 = P(v2);
          for ( i = 0; i < 7; ++i )
          {
            if ( b_life_check(i) )
            {
              b_get_fighter_target_cur_pos(P(v12), P(&v11), P(&v10), i);
              at<u32>(v8, 144) = 1;
              make_efc(44, 0, P(v8 + 144), 0, P(t), v12[0], v11, v10, 1.0f);
            }
            v8 += 4;
          }
        }
      }
    }
  }
  else if ( v3 >= 1 )
  {
    if ( v3 < 3 && !at<u32>(v2, 136) )
    {
      result = b_get_judgment_cnt();
      if ( !result )
      {
        result = v2[1] + 1;
        v2[1] = result;
        v2[2] = 0;
      }
    }
  }
  else if ( v3 >= 0 )
  {
    le_min_player_pos__Fv = b_get_le_min_player_pos();
    mem<u32>(v5 + (142)) &= 0xFFFFC07F;
    mem<u32>(v5 + (142)) |= b_get_pl_atk_bit(mem<s16>(G<s32>(0x805ABDF8) + 43896 * le_min_player_pos__Fv + 2));
    mem<u32>(v5 + (143)) |= 8u;
    mem<u32>(v5 + (36)) = P(le_min_player_pos__Fv);
    ++v2[2];
  }
  return;
}

// 8012C8D8 em13_atk_pre_task__FP7task_st
void em13_atk_pre_task(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    f32* v5 = nullptr;
    s32 result = 0;

  v2 = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(156);
  v3 = mem<s16>(v2 + 8);
  if ( mem<u16>((gc<u8>(0x8033D73C)) + 2 * (54 * v3 + 8)) == 4 )
  {
    v4 = 100 * mem<u32>(v2 + 336) / mem<u32>(v2 + 344);
    if ( v4 > 33 )
    {
      if ( v4 > 66 )
      {
        mem<u16>((gc<u8>(0x8033B8B8)) + 2 * (18 * v3 + 17)) = 3;
        mem<u32>((u32)((gc<u8>(0x8033B8B8))) + 4 * (9 * mem<s16>(v2 + 8) + 2)) = 33;
        mem<u32>(v2 + 43840) = P((gc<u8>(0x8034C9A0)));
      }
      else
      {
        mem<u16>((gc<u8>(0x8033B8B8)) + 2 * (18 * v3 + 17)) = 2;
        mem<u32>((u32)((gc<u8>(0x8033B8B8))) + 4 * (9 * mem<s16>(v2 + 8) + 2)) = 50;
        mem<u32>(v2 + 43840) = P((gc<u8>(0x8034C8D0)));
      }
    }
    else
    {
      mem<u16>((gc<u8>(0x8033B8B8)) + 2 * (18 * v3 + 17)) = 1;
      mem<u32>((u32)((gc<u8>(0x8033B8B8))) + 4 * (9 * mem<s16>(v2 + 8) + 2)) = 100;
      mem<u32>(v2 + 43840) = P((gc<u8>(0x8034C820)));
    }
    b_seq_init(P(&t->at<u8>(52)), P(mem<u32>(v2 + 43840)), P(t->at<u32>(164)));
    v5 = P((f32*)(G<s32>(0x805ABDF8) + 43896 * mem<u32>(v2 + 144) + 72));
    mem<f32>(v2 + 42600) = mem<f32>(v5);
    mem<f32>(v2 + 42604) = mem<f32>(v5 + (1));
    mem<f32>(v2 + 42608) = mem<f32>(v5 + (2));
  }
  result = t->at<u8>(25) + 1;
  t->at<u8>(25) = P(result);
  t->at<u8>(26) = 0;
  t->at<u8>(27) = 0;
  return;
}

// 8012CA7C sub_8012CA7C
s32 sub_8012CA7C(s32 a1) {
    s32 result = 0;

  result = 43896 * mem<u32>(a1 + 156) + 43804;
  mem<u32>(G<s32>(0x805ABDF8) + result) = P(reinterpret_cast<u32>(&em13_atk_pre_task));
  return result;
}

// 8012CAA8 em14_disp_task__FP7task_st
void em14_disp_task(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 result = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    u32 v8 = 0;
    u32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    u64 v12 = 0;
    u64 v13 = 0;

  v2 = t->at<u32>(12);
  v3 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(v2 + 156);
  if ( b_disp_task_kill_check(P((u8*)v3)) )
    return kill_task(P(t));
  v5 = mem<u32>(v3 + 16);
  v6 = mem<u32>(v3 + 24);
  v7 = mem<u32>(v3 + 28);
  v8 = mem<u32>(v3 + 32);
  v9 = mem<u32>(v3 + 40);
  v10 = mem<u32>(v3 + 20);
  result = b_obj_disp_check(P((u8*)v3));
  if ( result )
  {
    btl_normal_disp( P((u8*)v3), P(mem<u32>(v2 + 40)), P(mem<u32>(v2 + 44)), P(mem<u32>(v2 + 48)));
    if ( mem<s16>(v3 + 232) != mem<u32>(v2 + 172) || mem<s16>(mem<u32>(v3 + 252) + 12) != mem<s16>(mem<u32>(v2 + 168) + 12) )
    {
      do_chr_anim(P(mem<u32>(v2 + 168)));
      v11 = mem<s16>(v3 + 232);
      if ( v11 != mem<u32>(v2 + 172) || mem<s16>(mem<u32>(v3 + 252) + 12) != mem<s16>(mem<u32>(v2 + 168) + 12) )
      {
        mem<u32>(v2 + 172) = P(v11);
        B_EM_SET_ANIM2( P(mem<u32>(v2 + 168)), P((u8*)v3), P(mem<u32>(v2 + 172)), mem<s16>(mem<u32>(v3 + 252) + 12), mem<s16>(mem<u32>(v3 + 252) + 14));
      }
    }
    v12 = name2id("e7a");
    disp_eob_extra( P((u8*)(v3 + 156)), P((u8*)(mem<u32>(v2 + 168) + 3864)), v12, v8, v5, v6, P((u8*)(v3 + 48)));
    if ( v7 )
    {
      v13 = name2id("e7a_wak0");
      disp_eob_extra( P((u8*)(v3 + 156)), P((u8*)(mem<u32>(v2 + 168) + 3864)), v13, v9, v10, 12, nullptr);
    }
  }
  if ( mem<u32>(v2 + 152) != 2 )
  {
    result = b_obj_disp_check(P((u8*)v3));
    if ( result )
      mem<u32>(v2 + 152) = 1;
    else
      mem<u32>(v2 + 152) = 0;
  }
  return;
}

// 8012CC58 sub_8012CC58
u32* sub_8012CC58(u32* a1) {
    s32 v1 = 0;
    s32 v2 = 0;
    u32* v3 = nullptr;
    u32* result = nullptr;

  v1 = G<s32>(0x805ABDF8);
  v2 = mem<u32>(a1 + (39));
  mem<u32>(a1 + (38)) = 2;
  v3 = P((u32*)mem<u32>(a1 + (42)));
  mem<u32>(v3 + (1)) = 0;
  mem<u32>(v3) = 0;
  result = P(mem<u32>(v1 + 43896 * v2 + 42652));
  mem<u32>(result + (1)) = 0;
  mem<u32>(result) = 0;
  return result;
}

// 8012CC9C em14_extra_open__FP7task_st
void em14_extra_open(task_st* t) {
    s32 v2 = 0;
    u64 v3 = 0;
    u64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;

  v2 = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(156);
  v3 = name2id("e7a");
  t->at<u32>(168) = P(alloc_chr_info(v3));
  t->at<u32>(172) = P(mem<s16>(v2 + 232));
  B_EM_SET_ANIM2(P(t->at<u32>(168)), P((u8*)v2), P(t->at<u32>(172)), 0, 1);
  mem<u32>(v2 + 43820) = P(0x8012CC58u);
  v4 = name2id("E_IAHC01");
  mem<u32>(v2 + 42652) = P(alloc_chr_info(v4));
  mem<u16>(mem<u32>(v2 + 42652) + 8) = 0;
  mem<u16>(mem<u32>(v2 + 42652) + 12) = 0;
  mem<u16>(mem<u32>(v2 + 42652) + 14) = 1;
  set_chr_anim(P(mem<u32>(v2 + 42652)));
  v5 = 0.0f;
  mem<u32>(v2 + 42656) = P(t->at<u32>(168));
  v6 = 1.0f;
  t->at<u32>(152) = 1;
  { make_efc(243, P(v2 + 156), P(&t->at<u8>(152)), P(v2 + 42600), P(t), v5, v5, v5, v6); return; }
}

// 8012CDA0 em75_skill144__FP7task_st
void em75_skill144(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 result = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;

  v2 = t->at<u32>(156);
  v3 = (s8)t->at<u8>(26);
  result = 43896 * (v2 - 1);
  v5 = G<s32>(0x805ABDF8) + 43896 * v2;
  v6 = G<s32>(0x805ABDF8) + result;
  if ( (s8)v3 == 1 )
  {
    while ( 1 )
    {
      result = b_seq(P(&t->at<u8>(52)), P(t), P(t->at<u32>(156) - 1));
      if ( !result )
        break;
      if ( mem<u16>(result + 2) == 49 )
      {
        mem<u32>(v5 + 336) = 0;
        result = t->at<u8>(26);
        t->at<u8>(26) = P(result + 1);
        return;
      }
    }
  }
  else if ( (s8)v3 >= 1 )
  {
    if ( v3 < 3 && !t->at<u32>(160) )
    {
      result = b_get_judgment_cnt();
      if ( !result )
        t->at<u8>(25) = 11;
    }
  }
  else if ( v3 >= 0 )
  {
    v7 = 0;
    v8 = 0;
    while ( v7 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
    {
      b_add_judgment_list( P(t->at<u32>(156) - 1), P(mem<u32>(G<s32>(0x805ABDF8) + v8 + 614724)), mem<s16>(v5 + 8), mem<s16>(v5 + 10), P(&t->at<u8>(52)), 100);
      v8 += 4;
      ++v7;
    }
    mem<u32>(v6 + 144) = P(mem<u32>(v5 + 144));
    mem<f32>(v6 + 42600) = mem<f32>(v5 + 42600);
    mem<f32>(v6 + 42604) = mem<f32>(v5 + 42604);
    mem<f32>(v6 + 42608) = mem<f32>(v5 + 42608);
    mem<u32>(v6 + 42764) = P(mem<u32>(v5 + 42764));
    ++t->at<u8>(26);
  }
  return;
}

// 8012CF0C em75_disp_task__FP7task_st
void em75_disp_task(task_st* t) {
    s32 v1 = 0;
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 result = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    u32 v9 = 0;
    u32 v10 = 0;
    s32 v11 = 0;
    u64 v12 = 0;
    u64 v13 = 0;

  v1 = mem<u32>(t->at<u32>(12) + 156);
  v3 = 43896 * (v1 - 1);
  v2 = G<s32>(0x805ABDF8) + 43896 * v1;
  v4 = G<s32>(0x805ABDF8) + v3;
  if ( !mem<u16>(v2) )
    return kill_task(P(t));
  v6 = mem<u32>(v2 + 16);
  v7 = mem<u32>(v2 + 24);
  v8 = mem<u32>(v2 + 28);
  v9 = mem<u32>(v2 + 32);
  v10 = mem<u32>(v2 + 40);
  v11 = mem<u32>(v2 + 20);
  result = b_obj_disp_check(P((u8*)v2));
  if ( result )
  {
    v12 = name2id("e75");
    disp_eob_extra( P((u8*)(v4 + 156)), P((u8*)(mem<u32>(v4 + 252) + 3864)), v12, v9, v6, v7, P((u8*)(v4 + 48)));
    if ( v8 )
    {
      v13 = name2id("e75_wak0");
      return disp_eob_extra( P((u8*)(v4 + 156)), P((u8*)(mem<u32>(v4 + 252) + 3864)), v13, v10, v11, 12, nullptr);
    }
  }
  return;
}

// 8012D000 em75_kill_task__FP7task_st
void em75_kill_task(task_st* t) {
  enemy_close(P(t));
  return kill_task(P(t));
}

// 8012D034 em75_idol_task__FP7task_st
void em75_idol_task(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 result = 0;

  v2 = t->at<u32>(156);
  v3 = G<s32>(0x805ABDF8);
  v4 = 43896 * v2;
  result = b_disp_task_kill_check(P((u8*)(G<s32>(0x805ABDF8) + 43896 * (v2 - 1))));
  if ( result )
  {
    mem<u32>(t) = reinterpret_cast<u32>(&em75_kill_task);
    mem<u16>(v3 + v4) = 0;
    return;
  }
  return;
}

// 8012D0AC em75_die_task__FP7task_st
void em75_die_task(task_st* t) {
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v7 = 0;
    s16* v8 = nullptr;
    u32 a1 = reinterpret_cast<u32>(t);
  v3 = (s8)mem<u8>(a1 + 25);
  v4 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(a1 + 156);
  if ( v3 == 1 )
  {
    ++mem<u32>(a1 + 144);
    while ( 1 )
    {
      a1 = P((u32)b_seq(P(&t->at<u8>(52)), P(t), P(t->at<u32>(156))));
      if ( !a1 )
        break;
      v5 = mem<s16>(a1 + 2);
      if ( v5 == 49 )
      {
        ++t->at<u8>(25);
        break;
      }
      if ( v5 == 71 && !mem<u16>(a1 + 4) )
      {
        v7 = 0;
        v8 = P((s16*)(gc<u8>(0x805AB8D0)));
        do
        {
          make_efc( 4, 0, 0, 0, P(t), (f32)((f32)(mem<f32>(v4 + 72) + mem<f32>(v4 + 84)) + (f32)((f64)(s32)(mem<s16>(v8)))), (f32)(mem<f32>(v4 + 76) + mem<f32>(v4 + 88)), (f32)(mem<f32>(v4 + 80) + mem<f32>(v4 + 92)), 1.0f);
          ++v7;
          ++v8;
        }
        while ( v7 < 2 );
        Se_On(0, 30, 0);
      }
    }
  }
  else if ( v3 >= 1 )
  {
    if ( v3 < 3 )
    {
      mem<u16>(v4) = 0;
      --mem<u32>(G<s32>(0x805ABDF8) + 1921636);
      --mem<u32>(G<s32>(0x805ABDF8) + 614696);
      ++mem<u32>(G<s32>(0x805ABDF8) + 614700);
      enemy_close(P(a1));
      b_enemy_bonus(P((u8*)v4));
      kill_task(P(t));
    }
  }
  else if ( v3 >= 0 )
  {
    b_seq_init(P(a1 + 52), P((gc<u8>(0x8034CFC0))), P(mem<u32>(a1 + 164)));
    ++t->at<u8>(25);
  }
  return;
}

// 8012D28C sub_8012D28C
s32 sub_8012D28C(s32 a1) {
    s32 v1 = 0;
    f64 v2 = 0;
    f32* v3 = nullptr;
    s32 v4 = 0;

  v1 = mem<u32>(a1 + 156);
  v2 = -3500.0f;
  v3 = P((f32*)(G<s32>(0x805ABDF8) + 43896 * (v1 - 1)));
  v4 = G<s32>(0x805ABDF8) + 43896 * v1;
  mem<f32>(v4 + 60) = mem<f32>(v3 + (15));
  mem<f32>(v4 + 64) = mem<f32>(v3 + (16));
  mem<f32>(v4 + 68) = mem<f32>(v3 + (17));
  mem<f32>(v4 + 72) = mem<f32>(v3 + (18));
  mem<f32>(v4 + 76) = mem<f32>(v3 + (19));
  mem<f32>(v4 + 80) = mem<f32>(v3 + (20));
  mem<f32>(v4 + 64) = v2;
  mem<f32>(v4 + 76) = v2;
  mem<u32>(v4 + 43788) = P(reinterpret_cast<u32>(&em75_die_task));
  mem<u32>(v4 + 43812) = P(reinterpret_cast<u32>(&em75_idol_task));
  return v4 + 0x10000;
}

// 8012D30C em15_skill143__FP7task_st
void em15_skill143(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    u32 v6 = 0;
    u32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    u64 v10 = 0;
    u64 v11 = 0;
    u32 v12 = 0;
    u64 v13 = 0;
    u32 v14 = 0;
    u64 v15 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = (s8)mem<u8>(a1 + 26);
  v3 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(a1 + 156);
  v4 = mem<u32>(v3 + 16);
  v5 = mem<u32>(v3 + 24);
  v6 = mem<u32>(v3 + 32);
  v7 = mem<u32>(v3 + 40);
  v8 = mem<u32>(v3 + 20);
  if ( v2 == 1 )
  {
    mem<u32>(a1 + 168) += 3;
    v9 = mem<u32>(a1 + 168);
    if ( v9 < 255 )
    {
      v12 = v9 | v6 & 0xFFFFFF00;
      v13 = name2id("e75");
      disp_eob_extra( P((u8*)(v3 + 156)), P((u8*)(mem<u32>(v3 + 252) + 3864)), v13, v12, 19, v5, P((u8*)(v3 + 48)));
      v14 = t->at<u32>(168) | v7 & 0xFFFFFF00;
      v15 = name2id("e75_wak0");
      return disp_eob_extra( P((u8*)(v3 + 156)), P((u8*)(mem<u32>(v3 + 252) + 3864)), v15, v14, 19, 12, nullptr);
    }
    else
    {
      ngplus_enemy_called(mem<s32>(a1 + 156));  // port: New Game+ enemies
      b_enemy_add(P(a1), P(mem<u32>(a1 + 156) + 1), 117);
      mem<u16>(G<s32>(0x805ABDF8) + 43896 * (t->at<u32>(156) + 1) + 4) = 1;
      v10 = name2id("e75");
      disp_eob_extra( P((u8*)(v3 + 156)), P((u8*)(mem<u32>(v3 + 252) + 3864)), v10, v6, v4, v5, P((u8*)(v3 + 48)));
      v11 = name2id("e75_wak0");
      disp_eob_extra( P((u8*)(v3 + 156)), P((u8*)(mem<u32>(v3 + 252) + 3864)), v11, v7, v8, 12, nullptr);
      ++t->at<u8>(26);
    }
  }
  else if ( v2 >= 1 )
  {
    if ( v2 < 3 && !mem<u32>(a1 + 160) )
    {
      a1 = P((u32)b_get_judgment_cnt());
      if ( !a1 )
      {
        a1 = P((u32)(t->at<u8>(25) + 1));
        t->at<u8>(25) = P((u8)a1);
        t->at<u8>(26) = 0;
      }
    }
  }
  else if ( v2 >= 0 )
  {
    mem<u32>(a1 + 168) = 0;
    a1 = P((u32)mem<u8>(a1 + 26));
    t->at<u8>(26) = P((u8)a1 + 1);
  }
  return;
}

// 8012D51C em15_disp_task__FP7task_st
void em15_disp_task(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 result = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    u32 v8 = 0;
    u32 v9 = 0;
    s32 v10 = 0;
    u64 v11 = 0;
    u64 v12 = 0;

  v2 = t->at<u32>(12);
  v3 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(v2 + 156);
  if ( b_disp_task_kill_check(P((u8*)v3)) )
    return kill_task(P(t));
  v5 = mem<u32>(v3 + 16);
  v6 = mem<u32>(v3 + 24);
  v7 = mem<u32>(v3 + 28);
  v8 = mem<u32>(v3 + 32);
  v9 = mem<u32>(v3 + 40);
  v10 = mem<u32>(v3 + 20);
  result = b_obj_disp_check(P((u8*)v3));
  if ( result )
  {
    result = btl_normal_disp( P((u8*)v3), P(mem<u32>(v2 + 40)), P(mem<u32>(v2 + 44)), P(mem<u32>(v2 + 48)));
    if ( mem<u32>(v3 + 52) == 1 )
    {
      v11 = name2id("e15_1");
      disp_eob_extra( P((u8*)(v3 + 156)), P((u8*)(mem<u32>(v3 + 252) + 3864)), v11, v8, v5, v6, P((u8*)(v3 + 48)));
      if ( v7 )
      {
        v12 = name2id("e15_wak1");
        return disp_eob_extra( P((u8*)(v3 + 156)), P((u8*)(mem<u32>(v3 + 252) + 3864)), v12, v9, v10, 12, nullptr);
      }
    }
  }
  return;
}

// 8012D630 em15_chg_req__FP7task_st
void em15_chg_req(task_st* t) {
    s32 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;

  v2 = t->at<u8>(26);
  result = 43896 * t->at<u32>(156);
  v4 = G<s32>(0x805ABDF8) + result;
  if ( v2 == 1 )
  {
    result = t->at<u32>(32);
    t->at<u32>(32) = P(result + 1);
    if ( t->at<u32>(32) == 15 )
    {
      make_efc( 4, 0, 0, 0, P(t), (f32)(2000.0f + mem<f32>(v4 + 72)), (f32)(mem<f32>(v4 + 76) - 1000.0f), mem<f32>(v4 + 80), 1.0f);
      make_efc( 4, 0, 0, 0, P(t), (f32)(2500.0f + mem<f32>(v4 + 72)), (f32)(mem<f32>(v4 + 76) - 1000.0f), (f32)(500.0f + mem<f32>(v4 + 80)), 1.0f);
      make_efc( 4, 0, 0, 0, P(t), (f32)(2500.0f + mem<f32>(v4 + 72)), (f32)(mem<f32>(v4 + 76) - 1000.0f), (f32)(mem<f32>(v4 + 80) - 500.0f), 1.0f);
      Se_On(0, 30, 0);
      mem<u32>(v4 + 52) = 2;
    }
    if ( t->at<s32>(32) > 60 )
    {
      result = t->at<u8>(25) + 1;
      t->at<u8>(25) = P(result);
      t->at<u8>(26) = 0;
    }
  }
  else if ( !v2 )
  {
    if ( mem<u8>(v4 + 43713) )
    {
      v5 = 2000.0f;
      mem<u8>(v4 + 43713) = 0;
      make_efc( 4, 0, 0, 0, P(t), (f32)((f32)v5 + mem<f32>(v4 + 72)), (f32)(mem<f32>(v4 + 76) - 1000.0f), mem<f32>(v4 + 80), 1.0f);
      make_efc( 4, 0, 0, 0, P(t), (f32)(2500.0f + mem<f32>(v4 + 72)), (f32)(mem<f32>(v4 + 76) - 1000.0f), (f32)(500.0f + mem<f32>(v4 + 80)), 1.0f);
      make_efc( 4, 0, 0, 0, P(t), (f32)(2500.0f + mem<f32>(v4 + 72)), (f32)(mem<f32>(v4 + 76) - 1000.0f), (f32)(mem<f32>(v4 + 80) - 500.0f), 1.0f);
      Se_On(0, 30, 0);
      v6 = 2300.0f;
      t->at<u32>(32) = 0;
      mem<f32>(v4 + 204) = v6;
      mem<f32>(v4 + 84) = mem<f32>(v4 + 43160);
      mem<f32>(v4 + 88) = mem<f32>(v4 + 43164);
      mem<f32>(v4 + 92) = mem<f32>(v4 + 43168);
      ++t->at<u8>(26);
    }
    else
    {
      ++t->at<u8>(25);
    }
  }
  return;
}

// 8012D8CC em15_die_task__FP7task_st
void em15_die_task(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = (s8)mem<u8>(a1 + 25);
  v3 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(a1 + 156);
  if ( v2 == 1 )
  {
    ++mem<u32>(a1 + 144);
    while ( 1 )
    {
      a1 = P((u32)b_seq(P(&t->at<u8>(52)), P(t), P(t->at<u32>(156))));
      if ( !a1 )
        break;
      v4 = mem<s16>(a1 + 2);
      if ( v4 == 49 )
      {
        a1 = P((u32)t->at<u8>(25));
        t->at<u8>(25) = P((u8)a1 + 1);
        return;
      }
      if ( v4 == 71 )
      {
        v5 = mem<s16>(a1 + 4);
        if ( (u16)v5 )
        {
          if ( v5 == 1 )
            mem<u16>(v3 + 6) = 3;
        }
        else
        {
          mem<u16>(v3) |= 0x10u;
        }
      }
    }
  }
  else if ( v2 >= 1 )
  {
    if ( v2 < 3 )
    {
      mem<u16>(v3) = 0;
      --mem<u32>(G<s32>(0x805ABDF8) + 1921636);
      --mem<u32>(G<s32>(0x805ABDF8) + 614696);
      ++mem<u32>(G<s32>(0x805ABDF8) + 614700);
      enemy_close(P(a1));
      b_enemy_bonus(P((u8*)v3));
      return kill_task(P(t));
    }
  }
  else if ( v2 >= 0 )
  {
    b_seq_init(P(a1 + 52), P((gc<u8>(0x8034CEC0))), P(mem<u32>(a1 + 164)));
    ++t->at<u8>(25);
  }
  return;
}

// 8012DA40 em15_extra_open__FP7task_st
void em15_extra_open(task_st* t) {
    u32* v2 = nullptr;
    s32 result = 0;

  v2 = P((u32*)(G<s32>(0x805ABDF8) + 43896 * t->at<u32>(156)));
  mem<u32>(v2 + (13)) = 1;
  mem<u32>(v2 + (10948)) = P(reinterpret_cast<u32>(&em15_chg_req));
  b_enemy_add2(P(t), P(t->at<u32>(156) + 1), 117);
  result = mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 17);
  if ( t->at<u32>(156) == result + 3 )
  {
    mem<u32>(v2 + (10947)) = P(reinterpret_cast<u32>(&em15_die_task));
    return;
  }
  return;
}

// 8012DAE4 em16_skill146__FP7task_st
void em16_skill146(task_st* t) {
    s8 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;

  v2 = t->at<u8>(26);
  result = 43896 * t->at<u32>(156);
  v4 = G<s32>(0x805ABDF8) + result;
  if ( v2 == 1 )
  {
    while ( 1 )
    {
      result = b_seq(P(&t->at<u8>(52)), P(t), P(t->at<u32>(156)));
      if ( !result )
        break;
      if ( mem<u16>(result + 2) == 49 )
      {
        result = t->at<u8>(26);
        t->at<u8>(26) = P(result + 1);
        return;
      }
    }
  }
  else if ( v2 >= 1 )
  {
    if ( v2 < 3 && !t->at<u32>(160) )
    {
      result = b_get_judgment_cnt();
      if ( !result )
      {
        result = t->at<u8>(25) + 1;
        t->at<u8>(25) = P(result);
        t->at<u8>(26) = 0;
      }
    }
  }
  else if ( v2 >= 0 )
  {
    mem<u16>((u32)((gc<u8>(0x8033B8D4))) + 2 * (18 * mem<s16>(v4 + 8))) = 5;
    mem<u16>((u32)((gc<u8>(0x8033D786))) + 2 * (54 * mem<s16>(v4 + 8))) = mem<s16>(gc<u8>(0x8033D788) + 2 * (54 * mem<s16>(v4 + 8)));
    b_add_judgment_list( P(t->at<u32>(156)), P(mem<u32>(v4 + 144)), mem<s16>(v4 + 8), mem<s16>(v4 + 10), P(&t->at<u8>(52)), 100);
    mem<u16>((u32)((gc<u8>(0x8033B8D4))) + 2 * (18 * mem<s16>(v4 + 8))) = 32;
    mem<u16>((u32)((gc<u8>(0x8033D786))) + 2 * (54 * mem<s16>(v4 + 8))) = mem<s16>(gc<u8>(0x8033D788) + 2 * (54 * mem<s16>(v4 + 8))) + 60;
    b_add_judgment_list( P(t->at<u32>(156)), P(t->at<u32>(156)), mem<s16>(v4 + 8), mem<s16>(v4 + 10), P(&t->at<u8>(52)), 100);
    ++t->at<u8>(26);
  }
  return;
}

// 8012DC5C sub_8012DC5C
s32 sub_8012DC5C(s32 a1) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 result = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    u32 v9 = 0;
    u32 v10 = 0;
    u32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    u64 v17 = 0;
    s32 v18 = 0;
    char* v19 = nullptr;
    u64 v20 = 0;
    char* v21 = nullptr;
    u64 v22 = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    u64 v25 = 0;
    s32 v26 = 0;
    char* v27 = nullptr;
    u64 v28 = 0;
    char* v29 = nullptr;
    u64 v30 = 0;

  v2 = mem<u32>(a1 + 12);
  v3 = v2 + 24;
  v4 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(v2 + 156);
  if ( b_disp_task_kill_check(P((u8*)v4)) )
    { kill_task(P((u32)a1)); return 0; }
  v6 = mem<u32>(v4 + 16);
  v7 = mem<u32>(v4 + 24);
  v8 = mem<u32>(v4 + 28);
  v9 = mem<u32>(v4 + 36);
  v10 = mem<u32>(v4 + 32);
  v11 = mem<u32>(v4 + 40);
  v12 = mem<u32>(v4 + 20);
  result = b_obj_disp_check(P((u8*)v4));
  if ( result )
  {
    btl_normal_disp( P((u8*)v4), P(mem<u32>(v3 + 16)), P(mem<u32>(v3 + 20)), P(mem<u32>(v3 + 24)));
    v13 = 0;
    v14 = v3;
    do
    {
      do_chr_anim(P(mem<u32>(v14 + 196)));
      ++v13;
      v14 += 4;
    }
    while ( v13 < 4 );
    v15 = mem<s16>(v3 + 264);
    if ( (v15 & 0x8000u) == 0 )
    {
      unit_matrix(P((u8*)(a1 + 40)));
      mul_matrix( P((u8*)(v4 + 156)), P((u8*)(mem<u32>(v4 + 252) + 1560)), P((u8*)(a1 + 40)));
      v16 = 4 * v15;
      v17 = name2id(P(mem<u32>(v3 + 4 * v15 + 212)));
      disp_eob_extra( P((u8*)(a1 + 40)), P((u8*)(mem<u32>(v3 + 4 * v15 + 196) + 3864)), v17, v10, v6, v7, P((u8*)(v4 + 48)));
      v18 = v3 + 4 * v15;
      v19 = P(mem<u32>(v18 + 228));
      if ( v19 && v8 )
      {
        v20 = name2id(P(v19));
        disp_eob_extra( P((u8*)(a1 + 40)), P((u8*)(mem<u32>(v18 + 196) + 3864)), v20, v11, v12, 12, nullptr);
      }
      v21 = P(mem<u32>(v3 + v16 + 244));
      if ( v21 )
      {
        v22 = name2id(P(v21));
        disp_eob_extra( P((u8*)(v4 + 156)), P((u8*)(mem<u32>(v18 + 196) + 3864)), v22, v9, 17, -1, nullptr);
      }
    }
    v23 = mem<s16>(v3 + 266);
    if ( (v23 & 0x8000u) == 0 )
    {
      unit_matrix(P((u8*)(a1 + 88)));
      mul_matrix( P((u8*)(v4 + 156)), P((u8*)(mem<u32>(v4 + 252) + 1272)), P((u8*)(a1 + 88)));
      v24 = 4 * v23;
      v25 = name2id(P(mem<u32>(v3 + v24 + 212)));
      v26 = v3 + v24;
      disp_eob_extra( P((u8*)(a1 + 88)), P((u8*)(mem<u32>(v3 + v24 + 196) + 3864)), v25, v10, v6, v7, P((u8*)(v4 + 48)));
      v27 = P(mem<u32>(v3 + v24 + 228));
      if ( v27 && v8 )
      {
        v28 = name2id(P(v27));
        disp_eob_extra( P((u8*)(a1 + 88)), P((u8*)(mem<u32>(v26 + 196) + 3864)), v28, v11, v12, 12, nullptr);
      }
      v29 = P(mem<u32>(v3 + v24 + 244));
      if ( v29 )
      {
        v30 = name2id(P(v29));
        disp_eob_extra( P((u8*)(v4 + 156)), P((u8*)(mem<u32>(v26 + 196) + 3864)), v30, v9, 17, -1, nullptr);
      }
    }
    mul_matrix( P((u8*)(v4 + 156)), P((u8*)(mem<u32>(v4 + 252) + 936)), P((u8*)(v3 + 144)));
    { mul_matrix( P((u8*)(v3 + 144)), P((u8*)(mem<u32>(v3 + 192) + 840)), P((u8*)(v3 + 144))); return 0; }
  }
  return result;
}

// 8012DF08 sub_8012DF08
s32 sub_8012DF08(s32 result) {
    s32 v1 = 0;
    s32 v2 = 0;
    s32 v3 = 0;

  v1 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(result + 156);
  v2 = mem<s16>(v1 + 232);
  if ( v2 == 1033 || v2 == 1030 )
    mem<f32>(v1 + 124) = -1291.2358f;
  else
    mem<f32>(v1 + 124) = 0.0f;
  v3 = mem<u32>(v1 + 52);
  if ( v3 != mem<u32>(result + 284) )
  {
    if ( v3 )
    {
      switch ( v3 )
      {
        case 1:
          mem<u32>(result + 40) = P("e16_3");
          mem<u32>(result + 44) = P("e16_wak5");
          mem<u16>(result + 288) = 0;
          mem<u16>(result + 290) = 2;
          break;
        case 2:
          mem<u16>(result + 290) = 3;
          break;
        case 3:
          mem<u16>(result + 288) = 1;
          break;
        case 4:
          { mem<u16>(result + 288) = 0; mem<u16>(result + 290) = 2; }
          break;
      }
    }
    else
    {
      mem<u32>(result + 40) = P(mem<u32>(gc<u8>(0x8031D2F0) + 4 * (26 * mem<s16>(v1 + 2))));
      mem<u32>(result + 44) = P(mem<u32>(gc<u8>(0x8031D2F0) + 4 * (26 * mem<s16>(v1 + 2) + 1)));
      mem<u32>(result + 48) = P(mem<u32>(gc<u8>(0x8031D2F0) + 4 * (26 * mem<s16>(v1 + 2) + 2)));
      mem<u16>(result + 288) = -1;
      mem<u16>(result + 290) = -1;
    }
  }
  mem<u32>(result + 284) = P(mem<u32>(v1 + 52));
  return result;
}

// 8012E02C sub_8012E02C
u32* sub_8012E02C(u32* a1) {
    u32* v1 = nullptr;
    u32* v2 = nullptr;
    u32* v3 = nullptr;
    u32* v4 = nullptr;
    u32* result = nullptr;

  v1 = P((u32*)mem<u32>(a1 + (55)));
  mem<u32>(v1 + (1)) = 0;
  mem<u32>(v1) = 0;
  v2 = P((u32*)mem<u32>(a1 + (56)));
  mem<u32>(v2 + (1)) = 0;
  mem<u32>(v2) = 0;
  v3 = P((u32*)mem<u32>(a1 + (57)));
  mem<u32>(v3 + (1)) = 0;
  mem<u32>(v3) = 0;
  v4 = P((u32*)mem<u32>(a1 + (58)));
  mem<u32>(v4 + (1)) = 0;
  mem<u32>(v4) = 0;
  result = P((u32*)mem<u32>(a1 + (54)));
  mem<u32>(result + (1)) = 0;
  mem<u32>(result) = 0;
  return result;
}

// 8012E070 em16_die_task__FP7task_st
void em16_die_task(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = (s8)mem<u8>(a1 + 25);
  v3 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(a1 + 156);
  if ( v2 == 1 )
  {
    ++mem<u32>(a1 + 144);
    while ( 1 )
    {
      a1 = P((u32)b_seq(P(&t->at<u8>(52)), P(t), P(t->at<u32>(156))));
      if ( !a1 )
        break;
      v5 = mem<s16>(a1 + 2);
      if ( v5 == 49 )
      {
        a1 = P((u32)t->at<u8>(25));
        t->at<u8>(25) = P((u8)a1 + 1);
        return;
      }
      if ( v5 == 71 )
      {
        v6 = mem<s16>(a1 + 4);
        if ( (u16)v6 )
        {
          if ( v6 == 1 )
            mem<u16>(v3 + 6) = 3;
        }
        else
        {
          mem<u16>(v3) |= 0x10u;
        }
      }
    }
  }
  else if ( v2 >= 1 )
  {
    if ( v2 < 3 )
    {
      mem<u16>(v3) = 0;
      --mem<u32>(G<s32>(0x805ABDF8) + 1921636);
      --mem<u32>(G<s32>(0x805ABDF8) + 614696);
      ++mem<u32>(G<s32>(0x805ABDF8) + 614700);
      enemy_close(P(a1));
      b_enemy_bonus(P((u8*)v3));
      return kill_task(P(t));
    }
  }
  else if ( v2 >= 0 )
  {
    v4 = mem<s16>(v3 + 8);
    if ( (u16)v4 )
    {
      if ( v4 == 2 )
        b_seq_init(P(&t->at<u8>(52)), P((gc<u8>(0x8034D790))), P(t->at<u32>(164)));
    }
    else
    {
      b_seq_init(P(&t->at<u8>(52)), P((gc<u8>(0x8034D680))), P(t->at<u32>(164)));
    }
    ++t->at<u8>(25);
  }
  return;
}

// 8012E210 em16_extra_open__FP7task_st
void em16_extra_open(task_st* t) {
    u8* v1 = nullptr;
    s32 v2 = 0;
    u8* v3 = nullptr;
    u32* v4 = nullptr;
    u32* v5 = nullptr;
    u64 v6 = 0;
    u64 v7 = 0;
    s32 result = 0;

  v1 = P(&t->at<u8>(24));
  v2 = 0;
  v3 = P(&t->at<u8>(24));
  v4 = P((gc<u8>(0x8034D870)));
  v5 = P((u32*)(G<s32>(0x805ABDF8) + 43896 * t->at<u32>(156)));
  do
  {
    at<u32>(v3, 212) = P(mem<u32>(v4));
    at<u32>(v3, 228) = P(mem<u32>(v4 + (1)));
    at<u32>(v3, 244) = P(mem<u32>(v4 + (2)));
    v6 = name2id(P(mem<u32>(reinterpret_cast<u8*>(v3) + 212)));
    at<u32>(v3, 196) = P(alloc_chr_info(v6));
    mem<u16>(at<u32>(v3, 196) + 8) = 0;
    mem<u16>(at<u32>(v3, 196) + 12) = 0;
    mem<u16>(at<u32>(v3, 196) + 14) = 1;
    set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v3) + 196)));
    ++v2;
    v3 += 4;
    v4 += 3;
  }
  while ( v2 < 4 );
  at<u16>(v1, 264) = -1;
  at<u16>(v1, 266) = -1;
  v7 = name2id("b_wjdj01");
  at<u32>(v1, 192) = P(alloc_chr_info(v7));
  mem<u16>(at<u32>(v1, 192) + 8) = 0;
  mem<u16>(at<u32>(v1, 192) + 12) = 0;
  mem<u16>(at<u32>(v1, 192) + 14) = 1;
  set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v1) + 192)));
  mem<u32>(v5 + (10654)) = P(v1 + 144);
  mem<u32>(v5 + (10955)) = P(0x8012E02Cu);
  mem<u32>(v5 + (10953)) = P(0x8012DF08u);
  result = mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 17);
  if ( at<u32>(v1, 132) == result + 3 )
  {
    mem<u32>(v5 + (10947)) = P(reinterpret_cast<u32>(&em16_die_task));
    return;
  }
  return;
}

// 8012E360 em17_skill151__FP7task_st
void em17_skill151(task_st* t) {
    s8 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    f64 v8 = 0;

  v2 = t->at<u8>(26);
  result = 43896 * t->at<u32>(156);
  v4 = G<s32>(0x805ABDF8) + result;
  if ( v2 == 1 )
  {
    while ( 1 )
    {
      result = b_seq(P(&t->at<u8>(52)), P(t), P(t->at<u32>(156)));
      if ( !result )
        break;
      v7 = mem<s16>(result + 2);
      if ( v7 == 49 )
      {
        ++t->at<u8>(26);
        break;
      }
      if ( v7 == 71 )
      {
        if ( mem<u16>(result + 4) == 1 )
        {
          t->at<u32>(168) = 0;
          t->at<u32>(172) = 1;
        }
        else if ( !mem<u16>(result + 4) )
        {
          t->at<u32>(168) = 1;
          t->at<u32>(172) = 0;
        }
      }
    }
    if ( t->at<u32>(168) )
    {
      v8 = 80.0f;
      if ( mem<u16>(G<s32>(0x805ABDF8)) )
        mem<f32>(G<s32>(0x805ABDF8) + 72) = mem<f32>(G<s32>(0x805ABDF8) + 72) + 80.0f;
      if ( mem<u16>(G<s32>(0x805ABDF8) + 43896) )
        mem<f32>(G<s32>(0x805ABDF8) + 43968) = mem<f32>(G<s32>(0x805ABDF8) + 43968) + (f32)v8;
      result = G<s32>(0x805ABDF8) + 87792;
      if ( mem<u16>(G<s32>(0x805ABDF8) + 87792) )
        mem<f32>(G<s32>(0x805ABDF8) + 87864) = mem<f32>(G<s32>(0x805ABDF8) + 87864) + (f32)v8;
    }
    if ( t->at<u32>(172) )
    {
      if ( mem<u16>(G<s32>(0x805ABDF8)) )
      {
        mem<f32>(G<s32>(0x805ABDF8) + 72) = mem<f32>(G<s32>(0x805ABDF8) + 60);
        mem<u16>(G<s32>(0x805ABDF8) + 44) = 1;
        mem<u16>(G<s32>(0x805ABDF8) + 46) = 0;
      }
      t->at<u32>(172) = 0;
      if ( mem<u16>(G<s32>(0x805ABDF8) + 43896) )
      {
        mem<f32>(G<s32>(0x805ABDF8) + 43968) = mem<f32>(G<s32>(0x805ABDF8) + 43956);
        mem<u16>(G<s32>(0x805ABDF8) + 43940) = 1;
        mem<u16>(G<s32>(0x805ABDF8) + 43942) = 0;
      }
      t->at<u32>(172) = 0;
      result = mem<u16>(G<s32>(0x805ABDF8) + 87792);
      if ( mem<u16>(G<s32>(0x805ABDF8) + 87792) )
      {
        result = 87838;
        mem<f32>(G<s32>(0x805ABDF8) + 87864) = mem<f32>(G<s32>(0x805ABDF8) + 87852);
        mem<u16>(G<s32>(0x805ABDF8) + 87836) = 1;
        mem<u16>(G<s32>(0x805ABDF8) + 87838) = 0;
      }
      t->at<u32>(172) = 0;
    }
  }
  else if ( v2 >= 1 )
  {
    if ( v2 < 3 && !t->at<u32>(160) )
    {
      result = b_get_judgment_cnt();
      if ( !result )
      {
        result = t->at<u8>(25) + 1;
        t->at<u8>(25) = P(result);
        t->at<u8>(26) = 0;
      }
    }
  }
  else if ( v2 >= 0 )
  {
    v5 = 0;
    v6 = 0;
    while ( v5 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
    {
      b_add_judgment_list( P(t->at<u32>(156)), P(mem<u32>(G<s32>(0x805ABDF8) + v6 + 614724)), mem<s16>(v4 + 8), mem<s16>(v4 + 10), P(&t->at<u8>(52)), 100);
      v6 += 4;
      ++v5;
    }
    ++t->at<u8>(26);
  }
  return;
}

// 8012E638 em17_skill150__FP7task_st
void em17_skill150(task_st* t) {
    s32 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;

  v2 = t->at<u32>(156);
  result = t->at<u8>(26);
  v4 = G<s32>(0x805ABDF8) + 43896 * v2;
  if ( (s8)result == 1 )
  {
    while ( 1 )
    {
      result = b_seq(P(&t->at<u8>(52)), P(t), P(t->at<u32>(156)));
      if ( !result )
        break;
      if ( mem<u16>(result + 2) == 49 )
      {
        b_mess_entry(mem<s16>(v4 + 12), 0, 76, 1);
        result = t->at<u8>(26);
        t->at<u8>(26) = P(result + 1);
        return;
      }
    }
  }
  else if ( (s8)result >= 1 )
  {
    if ( (s8)result < 3 && !t->at<u32>(160) )
    {
      result = b_get_judgment_cnt();
      if ( !result )
      {
        result = t->at<u8>(25) + 1;
        t->at<u8>(25) = P(result);
        t->at<u8>(26) = 0;
      }
    }
  }
  else if ( (result & 0x80u) == 0 )
  {
    t->at<u8>(26) = P(result + 1);
  }
  return;
}

// 8012E730 em17_die_task__FP7task_st
void em17_die_task(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = (s8)mem<u8>(a1 + 25);
  v3 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(a1 + 156);
  if ( v2 == 1 )
  {
    ++mem<u32>(a1 + 144);
    while ( 1 )
    {
      a1 = P((u32)b_seq(P(&t->at<u8>(52)), P(t), P(t->at<u32>(156))));
      if ( !a1 )
        break;
      v5 = mem<s16>(a1 + 2);
      if ( v5 == 49 )
      {
        a1 = P((u32)t->at<u8>(25));
        t->at<u8>(25) = P((u8)a1 + 1);
        return;
      }
      if ( v5 == 71 )
      {
        v6 = mem<s16>(a1 + 4);
        if ( (u16)v6 )
        {
          if ( v6 == 1 )
            mem<u16>(v3 + 6) = 3;
        }
        else
        {
          mem<u16>(v3) |= 0x10u;
        }
      }
    }
  }
  else if ( v2 >= 1 )
  {
    if ( v2 < 3 )
    {
      mem<u16>(v3) = 0;
      --mem<u32>(G<s32>(0x805ABDF8) + 1921636);
      --mem<u32>(G<s32>(0x805ABDF8) + 614696);
      ++mem<u32>(G<s32>(0x805ABDF8) + 614700);
      enemy_close(P(a1));
      b_enemy_bonus(P((u8*)v3));
      return kill_task(P(t));
    }
  }
  else if ( v2 >= 0 )
  {
    v4 = mem<s16>(v3 + 8);
    if ( (u16)v4 )
    {
      if ( v4 == 2 )
        b_seq_init(P(&t->at<u8>(52)), P((gc<u8>(0x8034DD70))), P(t->at<u32>(164)));
    }
    else
    {
      b_seq_init(P(&t->at<u8>(52)), P((gc<u8>(0x8034DC40))), P(t->at<u32>(164)));
    }
    ++t->at<u8>(25);
  }
  return;
}

// 8012E8D0 em17_disp_task__FP7task_st
void em17_disp_task(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 result = 0;

  v2 = t->at<u32>(12);
  v3 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(v2 + 156);
  if ( b_disp_task_kill_check(P((u8*)v3)) )
    return kill_task(P(t));
  result = b_obj_disp_check(P((u8*)v3));
  if ( result )
  {
    if ( mem<u32>(v3 + 52) == 1 )
      { btl_normal_disp(P((u8*)v3), "e17_1", P(mem<u32>(v2 + 44)), P(mem<u32>(v2 + 48))); return; }
    else
      { btl_normal_disp( P((u8*)v3), P(mem<u32>(v2 + 40)), P(mem<u32>(v2 + 44)), P(mem<u32>(v2 + 48))); return; }
  }
  return;
}

// 8012E988 sub_8012E988
s32 sub_8012E988(s32 a1) {
    s32 v1 = 0;
    s32 result = 0;

  v1 = mem<u32>(a1 + 156);
  result = G<s32>(0x805ABDF8) + 43896 * v1;
  if ( v1 == mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 17) + 3 )
  {
    result += 0x10000;
    mem<u32>(result - 21748) = P(reinterpret_cast<u32>(&em17_die_task));
  }
  return result;
}

// 8012E9D0 em11_disp_task__FP7task_st
void em11_disp_task(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    u64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    u32* v7 = nullptr;
    s32 v8 = 0;
    u64 v9 = 0;
    u64 v10 = 0;
    u64 v11 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = (s8)mem<u8>(a1 + 24);
  v3 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(a1 + 156);
  if ( v2 == 2 )
  {
    v6 = 0.0f;
    mem<f32>(a1 + 172) = mem<f32>(a1 + 172) + 166.66667f;
    if ( mem<f32>(a1 + 172) > v6 )
    {
      mem<f32>(a1 + 172) = v6;
      mem<u32>(a1 + 32) = 60;
      a1 = P((u32)mem<u8>(a1 + 24));
      t->at<u8>(24) = P((u8)a1 + 1);
    }
  }
  else if ( v2 >= 2 )
  {
    if ( v2 == 4 )
    {
      v7 = P(mem<u32>(a1 + 236));
      mem<u32>(v7 + (1)) = 0;
      mem<u32>(v7) = 0;
      return kill_task(P(a1));
    }
    if ( v2 < 4 )
    {
      a1 = P(mem<u32>(a1 + 32));
      if ( a1 )
        t->at<u32>(32) = P(a1 - 1);
      if ( !t->at<u32>(32) )
      {
        ++t->at<u8>(24);
      }
    }
  }
  else if ( mem<u8>(a1 + 24) )
  {
    if ( v2 >= 0 )
    {
      a1 = P(mem<u32>(a1 + 180));
      if ( a1 )
        t->at<u32>(180) = P(a1 - 1);
      if ( !t->at<u32>(180) )
      {
        v5 = 5000.0f;
        t->at<f32>(168) = mem<f32>(v3 + 60);
        t->at<f32>(172) = mem<f32>(v3 + 64);
        t->at<f32>(176) = mem<f32>(v3 + 68);
        t->at<f32>(172) = t->at<f32>(172) - (f32)v5;
        ++t->at<u8>(24);
      }
    }
  }
  else
  {
    v4 = name2id("e11");
    t->at<u32>(236) = P(alloc_chr_info(v4));
    B_EM_SET_ANIM3(P(t->at<u32>(236)), 17, 1025, 0, 1);
    ++t->at<u8>(24);
  }
  v8 = (s8)t->at<u8>(24);
  if ( v8 == 2 || v8 == 3 )
  {
    do_chr_anim(P(t->at<u32>(236)));
    unit_matrix(P(&t->at<u8>(188)));
    rot_y_matrix(0x8000, P(&t->at<u8>(188)));
    trans_matrix(t->at<f32>(168), t->at<f32>(172), t->at<f32>(176), P(&t->at<u8>(188)));
    v9 = name2id("e11");
    disp_eob_extra( P(&t->at<u8>(188)), P((u8*)(t->at<u32>(236) + 3864)), v9, 0xFFFFFFFF, 17, 13, nullptr);
    v10 = name2id("e11_wak0");
    disp_eob_extra( P(&t->at<u8>(188)), P((u8*)(t->at<u32>(236) + 3864)), v10, 0xFFFFFFFF, 17, 12, nullptr);
    v11 = name2id("e11_kag0");
    return disp_eob_extra( P(&t->at<u8>(188)), P((u8*)(t->at<u32>(236) + 3864)), v11, P(mem<u32>(v3 + 36)), 17, -1, nullptr);
  }
  return;
}

// 8012EC44 em18_skill156__FP7task_st
void em18_skill156(task_st* t) {
    u8* v3 = nullptr;
    s8 v4 = 0;
    s32 result = 0;
    u8* v6 = nullptr;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 i = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    f64 v15 = 0;
    s32 v16 = 0;
    s32 j = 0;
    u32 v19[7] = {};

  v3 = P(&t->at<u8>(24));
  v4 = t->at<u8>(26);
  result = 43896 * t->at<u32>(156);
  v6 = P((u8*)(G<s32>(0x805ABDF8) + result));
  if ( v4 == 1 )
  {
    while ( 1 )
    {
      result = b_seq(P(v3 + 28), P(t), at<u32>(v3, 132));
      if ( !result )
        break;
      v7 = mem<s16>(result + 2);
      if ( v7 == 49 )
      {
        ++v3[2];
        break;
      }
      if ( v7 == 71 )
      {
        v8 = mem<s16>(result + 4);
        if ( v8 == 1 )
        {
          at<u32>(v3, 148) = 0;
          v9 = 131688;
          for ( i = 3; i < 7; ++i )
          {
            if ( b_life_check(i) && i != at<u32>(v3, 132) )
              mem<u16>(G<s32>(0x805ABDF8) + v9 + 6) = 8;
            v9 += 43896;
          }
        }
        else if ( v8 >= 1 )
        {
          if ( v8 < 11 && v8 - 1 <= (s32)(at<u32>(v3, 144)) )
          {
            v11 = 0;
            v12 = 0;
            v13 = 0;
            do
            {
              if ( b_life_check(v11) )
              {
                v19[v12] = v11;
                ++v13;
                ++v12;
              }
              ++v11;
            }
            while ( v11 < 3 );
            v19[v13] = at<u32>(v3, 132);
            v14 = game_rand();
            em18_skill156_entry(P(v3), P(v6), v19[v14 % (v13 + 1)], P(t));
          }
        }
        else if ( v8 >= 0 )
        {
          at<u32>(v3, 148) = 1;
        }
      }
    }
    if ( at<u32>(v3, 148) )
    {
      v15 = 70.0f;
      v16 = 131688;
      for ( j = 3; j < 7; ++j )
      {
        result = b_life_check(j);
        if ( result && j != at<u32>(v3, 132) )
        {
          result = G<s32>(0x805ABDF8);
          mem<f32>(G<s32>(0x805ABDF8) + v16 + 76) = mem<f32>(G<s32>(0x805ABDF8) + v16 + 76) - (f32)v15;
        }
        v16 += 43896;
      }
    }
  }
  else if ( v4 >= 1 )
  {
    if ( v4 < 3 && !at<u32>(v3, 136) )
    {
      result = b_get_judgment_cnt();
      if ( !result )
      {
        result = v3[1] + 1;
        v3[1] = result;
        v3[2] = 0;
      }
    }
  }
  else if ( v4 >= 0 )
  {
    at<u32>(v3, 144) = P(3 * (mem<u32>(G<s32>(0x805ABDF8) + 614696) - 1));
    at<u32>(v3, 148) = 0;
    ++v3[2];
  }
  return;
}

// 8012EED4 em18_skill156_entry__FP11B_EM18_WORKP11BTL_FIGHTERiP7task_st
s32 em18_skill156_entry(u8* a1, u8* a2, s32 a3, task_st* t) {
    u8* v7 = nullptr;
    s16 v8 = 0;
    s16 v9 = 0;
    s16 v10 = 0;
    s16 v11 = 0;
    s16 v12 = 0;
    s16 v13 = 0;
    s16 v14 = 0;
    s16 v15 = 0;
    s16 v16 = 0;
    s16 v17 = 0;
    u32 v18 = 0;
    s32 v19 = 0;
    s16 v20 = 0;
    s32 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    s32 task__FPFP7task_st_vP7task_stUl = 0;
    u32 v25 = 0;
    s16 v26 = 0;
    s32 judgment_buf__FP11BTL_FIGHTER = 0;
    u32* effect_buf__FP11BTL_FIGHTER = nullptr;
    s32 result = 0;
    s32 v30 = 0;
    s32 v31 = 0;
    s32 v32 = 0;
    s32 v33 = 0;

  v33 = mem<s32>(gc<u8>(0x8033CEA8));
  v7 = P((u8*)(G<s32>(0x805ABDF8) + 43896 * a3));
  v8 = mem<s16>(gc<u8>(0x8033CEB8));
  v32 = mem<s32>(gc<u8>(0x8033CEAC));
  v9 = mem<s16>(gc<u8>(0x8033CEBA));
  v31 = mem<s32>(gc<u8>(0x8033CEB0));
  v10 = mem<s16>(gc<u8>(0x8033CEBC));
  v30 = mem<s32>(gc<u8>(0x8033CEB4));
  v11 = mem<s16>(gc<u8>(0x8033CEBE));
  v12 = mem<s16>(gc<u8>(0x8033CEC0));
  v13 = mem<s16>(gc<u8>(0x8033CEC2));
  v14 = mem<s16>(gc<u8>(0x8033CEC4));
  v15 = mem<s16>(gc<u8>(0x8033CEC6));
  v16 = mem<s16>(gc<u8>(0x8033CEC8));
  v17 = mem<s16>(gc<u8>(0x8033CECA));
  v18 = game_rand();
  if ( (v18 & 1 ^ (v18 >> 31)) == v18 >> 31 )
  {
    v19 = 53;
    v20 = v14 & 0xFFDF;
    v21 = 0;
    v22 = 275;
    v23 = 0;
  }
  else
  {
    v19 = 52;
    v20 = v14 & 0xFFFB;
    v21 = 40;
    v22 = 336;
    v23 = 4;
  }
  task__FPFP7task_st_vP7task_stUl = b_make_task( em11_disp_task, P(t), 0x24270201u);
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 156) = P(a3);
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 180) = P(v21);
  v25 = game_rand();
  v26 = v12 & 0xFFF | mem<s16>(gc<u8>(0x805AB8E0) + 2 * (rol32((v25 << 30) - (v25 >> 31), 2) + (v25 >> 31)));
  judgment_buf__FP11BTL_FIGHTER = get_judgment_buf(P(v7));
  if ( judgment_buf__FP11BTL_FIGHTER )
  {
    mem<u32>(judgment_buf__FP11BTL_FIGHTER) = a1 + 120;
    mem<u32>(judgment_buf__FP11BTL_FIGHTER + 4) = P(at<u32>(a1, 120) + v21 + 30);
    mem<u16>(judgment_buf__FP11BTL_FIGHTER + 48) = P(at<u32>(a1, 132));
    mem<u16>(judgment_buf__FP11BTL_FIGHTER + 50) = P(a3);
    mem<u16>(judgment_buf__FP11BTL_FIGHTER + 52) = 0;
    mem<u16>(judgment_buf__FP11BTL_FIGHTER + 54) = 3;
    mem<u16>(judgment_buf__FP11BTL_FIGHTER + 56) = 156;
    mem<u16>(judgment_buf__FP11BTL_FIGHTER + 58) = 1;
    mem<u16>(judgment_buf__FP11BTL_FIGHTER + 60) = 1;
    mem<u32>(judgment_buf__FP11BTL_FIGHTER + 8) = P(v33);
    mem<u32>(judgment_buf__FP11BTL_FIGHTER + 12) = P(v32);
    mem<u32>(judgment_buf__FP11BTL_FIGHTER + 16) = P(v31);
    mem<u32>(judgment_buf__FP11BTL_FIGHTER + 20) = P(v30);
    mem<u16>(judgment_buf__FP11BTL_FIGHTER + 24) = P(v8);
    mem<u16>(judgment_buf__FP11BTL_FIGHTER + 26) = P(v9);
    mem<u16>(judgment_buf__FP11BTL_FIGHTER + 28) = P(v10);
    mem<u16>(judgment_buf__FP11BTL_FIGHTER + 30) = P(v11);
    mem<u16>(judgment_buf__FP11BTL_FIGHTER + 32) = P(v26);
    mem<u16>(judgment_buf__FP11BTL_FIGHTER + 34) = P(v13);
    mem<u16>(judgment_buf__FP11BTL_FIGHTER + 36) = P(v20);
    mem<u16>(judgment_buf__FP11BTL_FIGHTER + 38) = P(v15);
    mem<u16>(judgment_buf__FP11BTL_FIGHTER + 40) = P(v16);
    mem<u16>(judgment_buf__FP11BTL_FIGHTER + 42) = P(v17);
    mem<u16>(judgment_buf__FP11BTL_FIGHTER + 72) = 3;
    mem<u16>(judgment_buf__FP11BTL_FIGHTER + 74) = 0;
    mem<u16>(judgment_buf__FP11BTL_FIGHTER + 76) = 65535;
    mem<u32>(judgment_buf__FP11BTL_FIGHTER + 44) = P(mem<u32>(gc<u8>(0x8033D788) + 2 * (8392)));
    mem<u32>(judgment_buf__FP11BTL_FIGHTER + 64) = 156;
    mem<u16>(judgment_buf__FP11BTL_FIGHTER + 30) = 0;
    effect_buf__FP11BTL_FIGHTER = P((u32*)get_effect_buf(P(v7)));
    if ( effect_buf__FP11BTL_FIGHTER )
    {
      mem<u32>(effect_buf__FP11BTL_FIGHTER) = P(a1 + 120);
      mem<u32>(effect_buf__FP11BTL_FIGHTER + (1)) = P(at<u32>(a1, 120) + 30);
      mem<u32>(effect_buf__FP11BTL_FIGHTER + (2)) = P(v19);
    }
  }
  result = get_se_buf(P(v7));
  if ( result )
  {
    mem<u32>(result) = a1 + 120;
    mem<u32>(result + 4) = P(at<u32>(a1, 120) + v23 + 30);
    mem<u32>(result + 8) = P(v22);
  }
  return result;
}

// 8012F12C em18_skill155__FP7task_st
void em18_skill155(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s16* v5 = nullptr;

  result = t->at<u8>(26);
  if ( (s8)result == 1 )
  {
    while ( 1 )
    {
      result = b_seq(P(&t->at<u8>(52)), P(t), P(t->at<u32>(156)));
      if ( !result )
        break;
      v3 = mem<s16>(result + 2);
      if ( v3 == 49 )
      {
        result = t->at<u8>(26);
        t->at<u8>(26) = P(result + 1);
        return;
      }
      if ( v3 == 71 )
      {
        v4 = 0;
        v5 = P((s16*)(gc<u8>(0x805AB8D8)));
        do
        {
          b_enemy_add2(P(t), P(t->at<u32>(156) + mem<s16>(v5)), 13);
          ++v4;
          ++v5;
        }
        while ( v4 < 3 );
      }
    }
  }
  else if ( (s8)result >= 1 )
  {
    if ( (s8)result < 3 && !t->at<u32>(160) )
    {
      result = b_get_judgment_cnt();
      if ( !result )
      {
        result = t->at<u8>(25) + 1;
        t->at<u8>(25) = P(result);
        t->at<u8>(26) = 0;
      }
    }
  }
  else if ( (result & 0x80u) == 0 )
  {
    t->at<u8>(26) = P(result + 1);
  }
  return;
}

// 8012F23C em18_skill153__FP7task_st
void em18_skill153(task_st* t) {
    s8 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s16* v10 = nullptr;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;

  v2 = t->at<u8>(26);
  result = 43896 * t->at<u32>(156);
  v4 = G<s32>(0x805ABDF8) + result;
  if ( v2 == 1 )
  {
    while ( 1 )
    {
      result = b_seq(P(&t->at<u8>(52)), P(t), P(t->at<u32>(156)));
      if ( !result )
        break;
      v13 = mem<s16>(result + 2);
      if ( v13 == 49 )
      {
        result = t->at<u8>(26);
        t->at<u8>(26) = P(result + 1);
        return;
      }
      if ( v13 == 71 )
        make_efc(107, P(v4 + 156), P(v4 + 42596), P(v4 + 42600), P(t), 0.0f, 0.0f, 0.0f, 1.0f);
    }
  }
  else if ( v2 >= 1 )
  {
    if ( v2 < 3 && !t->at<u32>(160) )
    {
      result = b_get_judgment_cnt();
      if ( !result )
      {
        result = t->at<u8>(25) + 1;
        t->at<u8>(25) = P(result);
        t->at<u8>(26) = 0;
      }
    }
  }
  else if ( v2 >= 0 )
  {
    mem<u32>(v4 + 42596) = P(game_rand() % 6 + 1);
    if ( mem<u32>(v4 + 42596) == 1 )
    {
      b_seq_init(P(&t->at<u8>(52)), P((gc<u8>(0x8034E170))), P(t->at<u32>(164)));
      v5 = 0;
      mem<u32>(G<s32>(0x805ABDF8) + 614720) = 0;
      do
      {
        if ( b_life_check(v5) )
        {
          v6 = G<s32>(0x805ABDF8);
          v7 = mem<u32>(G<s32>(0x805ABDF8) + 614720);
          mem<u32>(G<s32>(0x805ABDF8) + 614720) = P(v7 + 1);
          mem<u32>(v6 + 4 * v7 + 614724) = P(v5);
        }
        ++v5;
      }
      while ( v5 < 3 );
    }
    v8 = 0;
    v9 = 0;
    while ( v8 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
    {
      b_add_judgment_list( P(t->at<u32>(156)), P(mem<u32>(G<s32>(0x805ABDF8) + v9 + 614724)), mem<s16>(gc<u8>(0x8034E2E0) + 2 * (mem<u32>(v4 + 42596) - 1)), mem<s16>(v4 + 10), P(&t->at<u8>(52)), 100);
      v9 += 4;
      ++v8;
    }
    v10 = P((s16*)((char*)(gc<u8>(0x8033D73C)) + 108 * mem<s16>(gc<u8>(0x8034E2E0) + 2 * (mem<u32>(v4 + 42596) - 1))));
    v11 = mem<s16>(v10 + (15));
    if ( v11 == -1 )
    {
      t->at<u32>(160) = 0;
    }
    else
    {
      v12 = mem<s16>(v10 + (37));
      if ( v12 == -1 )
        v12 = mem<u32>(v4 + 0x10000 + 4 * mem<s16>(v10 + (8)) - 22400);
      t->at<u32>(160) = P(v11 + v12);
    }
    ++t->at<u8>(26);
  }
  return;
}

// 8012F4C4 em18to19_disp_task__FP7task_st
void em18to19_disp_task(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s16* v6 = nullptr;
    u64 v7 = 0;
    char* v8 = nullptr;
    u64 v9 = 0;
    u64 v10 = 0;

  do_chr_anim(P(t->at<u32>(416)));
  v3 = (s8)t->at<u8>(24);
  if ( v3 == 1 )
  {
    ++t->at<u32>(144);
    while ( 1 )
    {
      result = b_seq(P(&t->at<u8>(52)), P(t), -1);
      v6 = P((s16*)result);
      if ( !result )
        break;
      v4 = mem<s16>(result + 2);
      if ( v4 == 49 )
      {
        ++t->at<u8>(24);
        break;
      }
      if ( v4 == 71 )
      {
        v5 = mem<s16>(result + 4);
        if ( (u16)v5 )
        {
          if ( v5 == 1 )
            mem<u32>(G<s32>(0x805ABDF8) + 614568) = 3;
        }
        else
        {
          B_EM_SET_ANIM3(P(t->at<u32>(416)), 24, mem<s16>(v6 + (3)), mem<s16>(v6 + (4)), mem<s16>(v6 + (5)));
        }
      }
    }
  }
  else if ( v3 >= 1 )
  {
    if ( v3 < 3 )
    {
      result = G<s32>(0x805ABDF8) + 589824;
      if ( mem<u32>(G<s32>(0x805ABDF8) + 614568) == 4 )
      {
        t->at<u32>(152) = 2;
        return kill_task(P(t));
      }
    }
  }
  else if ( v3 >= 0 )
  {
    result = G<s32>(0x805ABDF8) + 589824;
    if ( mem<u32>(G<s32>(0x805ABDF8) + 614568) == 1 )
    {
      b_seq_init(P(&t->at<u8>(52)), P((gc<u8>(0x8034E1F0))), 1024);
      ++t->at<u8>(24);
    }
  }
  if ( (s8)t->at<u8>(24) >= 1 )
  {
    unit_matrix(P(&t->at<u8>(368)));
    rot_y_matrix(0x8000, P(&t->at<u8>(368)));
    rot_y_matrix(t->at<u16>(432), P(&t->at<u8>(368)));
    trans_matrix(t->at<f32>(356), t->at<f32>(360), t->at<f32>(364), P(&t->at<u8>(368)));
    v7 = name2id(P(t->at<u32>(40)));
    disp_eob_extra( P(&t->at<u8>(368)), P((u8*)(t->at<u32>(416) + 3864)), v7, P(t->at<u32>(420)), 17, 13, nullptr);
    v8 = P(t->at<u32>(44));
    if ( v8 )
    {
      v9 = name2id(P(v8));
      disp_eob_extra( P(&t->at<u8>(368)), P((u8*)(t->at<u32>(416) + 3864)), v9, P(t->at<u32>(424)), 17, 12, nullptr);
    }
    result = t->at<u32>(48);
    if ( result )
    {
      v10 = name2id(P((char*)result));
      disp_eob_extra( P(&t->at<u8>(368)), P((u8*)(t->at<u32>(416) + 3864)), v10, P(t->at<u32>(428)), 17, -1, nullptr);
    }
    t->at<u32>(152) = 1;
  }
  return;
}

// 8012F700 make_em18to19_disp_task__FP7task_sti
s32 make_em18to19_disp_task(task_st* t, s32 a2) {
    s32 v4 = 0;
    s32 task__FPFP7task_st_vP7task_stUl = 0;
    u64 v6 = 0;
    s32* v7 = nullptr;
    s32 v8 = 0;
    s32 v9 = 0;
    s32* v10 = nullptr;
    u32* v11 = nullptr;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    u32* v15 = nullptr;
    s32* v16 = nullptr;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    u32* v20 = nullptr;
    s32* v21 = nullptr;
    s32 v22 = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    u64 v25 = 0;
    f64 v26 = 0;

  v4 = G<s32>(0x805ABDF8) + 43896 * a2;
  task__FPFP7task_st_vP7task_stUl = b_make_task( em18to19_disp_task, P(t), 0x24270200u);
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 156) = P(a2);
  v6 = name2id("e18");
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 416) = P(alloc_chr_info(v6));
  v7 = P(mem<u32>(v4 + 252));
  v8 = mem<u32>(task__FPFP7task_st_vP7task_stUl + 416);
  v9 = mem<s32>(v7);
  v10 = P(v7 + 5);
  v11 = P((u32*)(v8 + 20));
  mem<u32>(v8 + 4) = P(mem<s32>(v7 + (1)));
  mem<u32>(v8) = v9;
  mem<u16>(v8 + 8) = P(mem<u16>(reinterpret_cast<u8*>(v7) + 8));
  mem<u16>(v8 + 10) = P(mem<u16>(reinterpret_cast<u8*>(v7) + 10));
  mem<u16>(v8 + 12) = P(mem<u16>(reinterpret_cast<u8*>(v7) + 12));
  mem<u16>(v8 + 14) = P(mem<u16>(reinterpret_cast<u8*>(v7) + 14));
  mem<u16>(v8 + 16) = P(mem<u16>(reinterpret_cast<u8*>(v7) + 16));
  mem<u16>(v8 + 18) = P(mem<u16>(reinterpret_cast<u8*>(v7) + 18));
  mem<u32>(v8 + 20) = P(mem<s32>(v7 + (5)));
  v12 = 96;
  do
  {
    v13 = mem<s32>(v10 + (1));
    v10 += 2;
    v14 = mem<s32>(v10);
    mem<u32>(v11 + (1)) = P(v13);
    v11 += 2;
    mem<u32>(v11) = P(v14);
    --v12;
  }
  while ( v12 );
  v15 = P((u32*)(v8 + 788));
  v16 = P(v7 + 197);
  v17 = 384;
  do
  {
    v18 = mem<s32>(v16 + (1));
    v16 += 2;
    v19 = mem<s32>(v16);
    mem<u32>(v15 + (1)) = P(v18);
    v15 += 2;
    mem<u32>(v15) = P(v19);
    --v17;
  }
  while ( v17 );
  v20 = P((u32*)(v8 + 3860));
  v21 = P(v7 + 965);
  v22 = 384;
  do
  {
    v23 = mem<s32>(v21 + (1));
    v21 += 2;
    v24 = mem<s32>(v21);
    mem<u32>(v20 + (1)) = P(v23);
    v20 += 2;
    mem<u32>(v20) = P(v24);
    --v22;
  }
  while ( v22 );
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 356) = mem<f32>(v4 + 60);
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 360) = mem<f32>(v4 + 64);
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 364) = mem<f32>(v4 + 68);
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 432) = P(mem<u16>(v4 + 150));
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 40) = P(mem<u32>(gc<u8>(0x8031DCB0)));
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 44) = P(mem<u32>(gc<u8>(0x8031DCB4) + 4 * (0)));
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 48) = P(mem<u32>(gc<u8>(0x8031DCB8) + 4 * (0)));
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 420) = P(mem<u32>(v4 + 32));
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 424) = P(mem<u32>(v4 + 40));
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 428) = P(mem<u32>(v4 + 36));
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 216) = P(mem<u32>(task__FPFP7task_st_vP7task_stUl + 416));
  v25 = name2id("B_SADD00");
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 220) = P(alloc_chr_info(v25));
  mem<u16>(mem<u32>(task__FPFP7task_st_vP7task_stUl + 220) + 8) = 0;
  mem<u16>(mem<u32>(task__FPFP7task_st_vP7task_stUl + 220) + 12) = 0;
  mem<u16>(mem<u32>(task__FPFP7task_st_vP7task_stUl + 220) + 14) = 1;
  set_chr_anim(P(mem<u32>(task__FPFP7task_st_vP7task_stUl + 220)));
  v26 = 0.0f;
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 152) = 0;
  return make_efc( 269, P(v4 + 156), P(task__FPFP7task_st_vP7task_stUl + 152), P(task__FPFP7task_st_vP7task_stUl + 168), P(t), v26, v26, v26, 1.0f);
}

// 8012F910 em18_disp_task__FP7task_st
void em18_disp_task(task_st* t) {
    s32 v2 = 0;
    u8* v3 = nullptr;
    s32 result = 0;

  v2 = t->at<u32>(12);
  v3 = P((u8*)(G<s32>(0x805ABDF8) + 43896 * mem<u32>(v2 + 156)));
  if ( b_disp_task_kill_check(P(v3)) )
    return kill_task(P(t));
  result = b_obj_disp_check(P(v3));
  if ( result )
    result = btl_normal_disp(P(v3), P(mem<u32>(v2 + 40)), P(mem<u32>(v2 + 44)), P(mem<u32>(v2 + 48)));
  if ( mem<u32>(v2 + 152) != 2 )
  {
    result = b_obj_disp_check(P(v3));
    if ( result )
      mem<u32>(v2 + 152) = 1;
    else
      mem<u32>(v2 + 152) = 0;
  }
  return;
}

// 8012F9D4 sub_8012F9D4
s32 sub_8012F9D4(s32 result) {
    u32* v1 = nullptr;

  v1 = P(mem<u32>(G<s32>(0x805ABDF8) + 43896 * mem<u32>(result + 156) + 42652));
  mem<u32>(v1 + (1)) = 0;
  mem<u32>(v1) = 0;
  mem<u32>(result + 152) = 2;
  return result;
}

// 8012FA0C em18_extra_open__FP7task_st
void em18_extra_open(task_st* t) {
    f64 v1 = 0;
    s32 v3 = 0;
    u64 v4 = 0;
    f64 v5 = 0;

  v1 = 0.0f;
  v3 = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(156);
  mem<f32>(v3 + 80) = 0.0f;
  mem<f32>(v3 + 68) = v1;
  v4 = name2id("B_SADD00");
  mem<u32>(v3 + 42652) = P(alloc_chr_info(v4));
  mem<u16>(mem<u32>(v3 + 42652) + 8) = 0;
  mem<u16>(mem<u32>(v3 + 42652) + 12) = 0;
  mem<u16>(mem<u32>(v3 + 42652) + 14) = 1;
  set_chr_anim(P(mem<u32>(v3 + 42652)));
  v5 = 0.0f;
  t->at<u32>(152) = 1;
  make_efc(269, P(v3 + 156), P(&t->at<u8>(152)), P(v3 + 42600), P(t), v5, v5, v5, 1.0f);
  mem<u32>(v3 + 43820) = P(0x8012F9D4u);
  return;
}

// 8012FAE4 em19_atk_pre_task__FP7task_st
void em19_atk_pre_task(task_st* t) {
    alignas(8) u8 frame_[64] = {};  // original stack layout
    s32& v23 = *reinterpret_cast<s32*>(frame_ + 8);
    s32& v24 = *reinterpret_cast<s32*>(frame_ + 12);
    s32& v25 = *reinterpret_cast<s32*>(frame_ + 16);
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 i = 0;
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
    s32 v17 = 0;
    s32 v18 = 0;
    f32* j = nullptr;
    s32 v20 = 0;
    s32 v21 = 0;
    s32 result = 0;

  v2 = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(156);
  v3 = game_rand() % 100;
  if ( mem<u16>(v2 + 8) == 159 )
  {
    v4 = 0;
    v5 = 0;
    for ( i = 0; i < 3; ++i )
    {
      if ( b_life_check(i) )
      {
        mem<s32>((char*)&v23 + v5) = P(i);
        ++v4;
        v5 += 4;
      }
    }
    if ( v4 == 3 )
    {
      if ( v3 > 25 )
      {
        if ( v3 > 50 )
          v7 = 2;
        else
          v7 = 1;
      }
      else
      {
        v7 = 0;
      }
    }
    else
    {
      v7 = v4 == 2 && v3 > 33;
    }
    if ( v7 == 1 )
    {
      mem<u16>((u32)((gc<u8>(0x8033B8B8))) + 2 * (18 * mem<s16>(v2 + 8) + 17)) = 3;
      if ( v4 == 3 )
      {
        mem<u16>((u32)((gc<u8>(0x8033B8B8))) + 2 * (18 * mem<s16>(v2 + 8) + 13)) = 1;
        b_make_em_target_list( P((u8*)(gc<u8>(0x8033B8B8)) + 36 * mem<s16>(v2 + 8)), P((u8*)v2));
        v8 = G<s32>(0x805ABDF8);
        v9 = 0;
        v10 = G<s32>(0x805ABDF8) + 589824;
        if ( mem<u32>(G<s32>(0x805ABDF8) + 614724) )
        {
          v23 = 0;
          v9 = 4;
        }
        if ( mem<u32>(G<s32>(0x805ABDF8) + 614724) != 1 )
        {
          mem<s32>((char*)&v23 + v9) = 1;
          v9 += 4;
        }
        if ( mem<u32>(v10 + 24900) != 2 )
          mem<s32>((char*)&v23 + v9) = 2;
        v11 = v24;
        mem<u32>(v8 + 614724) = P(v23);
        mem<u32>(G<s32>(0x805ABDF8) + 614728) = P(v11);
      }
      else
      {
        v12 = v24;
        mem<u32>(G<s32>(0x805ABDF8) + 614724) = P(v23);
        mem<u32>(G<s32>(0x805ABDF8) + 614728) = P(v12);
      }
      mem<u32>(G<s32>(0x805ABDF8) + 614720) = 2;
      mem<u32>(v2 + 43832) = P((gc<u8>(0x8034E470)));
    }
    else if ( v7 >= 1 )
    {
      v13 = G<s32>(0x805ABDF8) + 589824;
      v14 = v23;
      v15 = v24;
      v16 = v25;
      mem<u16>((u32)((gc<u8>(0x8033B8B8))) + 2 * (18 * mem<s16>(v2 + 8) + 17)) = 2;
      mem<u32>(v13 + 24896) = 3;
      mem<u32>(G<s32>(0x805ABDF8) + 614724) = P(v14);
      mem<u32>(G<s32>(0x805ABDF8) + 614728) = P(v15);
      mem<u32>(G<s32>(0x805ABDF8) + 614732) = P(v16);
      mem<u32>(v2 + 43832) = P((gc<u8>(0x8034E500)));
    }
    else
    {
      mem<u16>((u32)((gc<u8>(0x8033B8B8))) + 2 * (18 * mem<s16>(v2 + 8) + 17)) = 6;
      mem<u16>((u32)((gc<u8>(0x8033B8B8))) + 2 * (18 * mem<s16>(v2 + 8) + 13)) = 1;
      b_make_em_target_list( P((u8*)(gc<u8>(0x8033B8B8)) + 36 * mem<s16>(v2 + 8)), P((u8*)v2));
      mem<u32>(G<s32>(0x805ABDF8) + 614720) = 1;
      mem<u32>(v2 + 43832) = P((gc<u8>(0x8034E3B0)));
    }
    mem<u32>(v2 + 144) = P(mem<u32>(G<s32>(0x805ABDF8) + 614724));
    b_seq_init(P(&t->at<u8>(52)), P(mem<u32>(v2 + 43832)), P(t->at<u32>(164)));
    v17 = 0;
    v18 = 0;
    for ( j = (f32*)v2; ; j += 3 )
    {
      v21 = G<s32>(0x805ABDF8);
      if ( v17 >= (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
        break;
      v20 = mem<u32>(G<s32>(0x805ABDF8) + v18 + 614724);
      v18 += 4;
      ++v17;
      v20 *= 43896;
      mem<f32>(j + (10679)) = mem<f32>(G<s32>(0x805ABDF8) + v20 + 72) + mem<f32>(G<s32>(0x805ABDF8) + v20 + 84);
      mem<f32>(j + (10680)) = mem<f32>(v21 + v20 + 76) + mem<f32>(v21 + v20 + 88);
      mem<f32>(j + (10681)) = mem<f32>(v21 + v20 + 80) + mem<f32>(v21 + v20 + 92);
    }
  }
  result = t->at<u8>(25) + 1;
  t->at<u8>(25) = P(result);
  t->at<u8>(26) = 0;
  t->at<u8>(27) = 0;
  return;
}

// 8012FE8C em19_skill158__FP7task_st
void em19_skill158(task_st* t) {
    alignas(8) u8 frame_[64] = {};  // original stack layout
    u32 (&v26)[6] = *reinterpret_cast<u32 (*)[6]>(frame_ + 8);
    u8* v2 = nullptr;
    s8 v3 = 0;
    s32 result = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    u8* v8 = nullptr;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    u32 v12 = 0;
    char* v13 = nullptr;
    s32 v14 = 0;
    s32 v15 = 0;
    u32 v16 = 0;
    s32 v17 = 0;
    u8* v18 = nullptr;
    s32* v19 = nullptr;
    s32 i = 0;
    s32 v21 = 0;
    f64 v22 = 0;
    f64 v23 = 0;
    f32* v24 = nullptr;
    f32* v25 = nullptr;

  v2 = P(&t->at<u8>(24));
  v3 = t->at<u8>(26);
  result = 43896 * t->at<u32>(156);
  v5 = G<s32>(0x805ABDF8) + result;
  if ( v3 == 1 )
  {
    while ( 1 )
    {
      result = b_seq(P(v2 + 28), P(t), at<u32>(v2, 132));
      if ( !result )
        break;
      v10 = mem<s16>(result + 2);
      if ( v10 == 49 )
      {
        result = v2[2];
        v2[2] = result + 1;
        return;
      }
      if ( v10 == 71 )
      {
        v11 = at<u32>(v2, 148);
        if ( v11 == 2 )
        {
          v13 = P((char*)(gc<u8>(0x8034E820)) + 2 * (game_rand() % 6));
          v14 = v13[1];
          v26[0] = *v13;
          v26[1] = v14;
        }
        else if ( v11 >= 2 )
        {
          if ( v11 < 4 )
          {
            v15 = 0;
            v16 = game_rand();
            v17 = rol32((v16 << 30) - (v16 >> 31), 2) + (v16 >> 31);
            if ( v17 )
            {
              v26[0] = 0;
              v15 = 1;
            }
            if ( v17 != 1 )
              v26[v15++] = 1;
            if ( v17 != 2 )
              v26[v15++] = 2;
            if ( v17 != 3 )
              v26[v15] = 3;
          }
        }
        else if ( v11 >= 1 )
        {
          v12 = game_rand();
          v26[0] = rol32((v12 << 30) - (v12 >> 31), 2) + (v12 >> 31);
        }
        v18 = P(v2);
        v19 = P(v26);
        for ( i = 0; i < (s32)(at<u32>(v2, 148)); ++i )
        {
          v21 = mem<s32>(v19);
          v22 = 0.0f;
          at<u32>(v18, 164) = P(mem<s32>(v19));
          v23 = 1.0f;
          v24 = P((f32*)(v5 + 12 * v21));
          v25 = P((f32*)(G<s32>(0x805ABDF8) + 43896 * at<u32>(v18, 152)));
          mem<f32>(v24 + (10679)) = mem<f32>(v25 + (18)) + mem<f32>(v25 + (21));
          mem<f32>(v24 + (10680)) = mem<f32>(v25 + (19)) + mem<f32>(v25 + (22));
          mem<f32>(v24 + (10681)) = mem<f32>(v25 + (20)) + mem<f32>(v25 + (23));
          make_efc( (s16)(mem<u8>(gc<u8>(0x8034E7C0) + 1 * (4 * at<u32>(v2, 144) + i)) + 128), P(v5 + 156), P(v18 + 164), P(v5 + 42600), P(t), v22, v22, v22, v23);
          ++v19;
          v18 += 4;
        }
      }
    }
  }
  else if ( v3 >= 1 )
  {
    if ( v3 < 3 && !at<u32>(v2, 136) )
    {
      result = b_get_judgment_cnt();
      if ( !result )
      {
        result = v2[1] + 1;
        v2[1] = result;
        v2[2] = 0;
      }
    }
  }
  else if ( v3 >= 0 )
  {
    v6 = 0;
    at<u32>(v2, 148) = 0;
    do
    {
      if ( b_life_check(v6) )
      {
        v7 = at<u32>(v2, 148);
        at<u32>(v2, 148) = P(v7 + 1);
        mem<u32>(&v2[4 * v7 + 152]) = v6;
      }
      ++v6;
    }
    while ( v6 < 3 );
    v8 = P(v2);
    v9 = 0;
    at<u32>(v2, 144) = P(game_rand() % 24);
    while ( v9 < (s32)(at<u32>(v2, 148)) )
    {
      mem<u16>((u32)((gc<u8>(0x8033B8B8))) + 2 * (18 * mem<s16>(v5 + 8) + 12)) = mem<s16>(gc<u8>(0x805AB8E8) + 2 * (mem<u8>(gc<u8>(0x8034E7C0) + 1 * (4 * at<u32>(v2, 144) + v9))));
      b_add_judgment_list( at<u32>(v2, 132), at<u32>(v8, 152), mem<s16>(v5 + 8), mem<s16>(v5 + 10), P(v2 + 28), 100);
      v8 += 4;
      ++v9;
    }
    ++v2[2];
  }
  return;
}

// 80130230 em19_appear_task__FP7task_st
void em19_appear_task(task_st* t) {
    s32 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    f64 v5 = 0;
    char v6 = 0;
    char v7 = 0;
    s32 v8 = 0;
    f64 v9 = 0;

  v2 = t->at<u8>(26);
  result = 43896 * t->at<u32>(156);
  v4 = G<s32>(0x805ABDF8) + result;
  switch ( v2 )
  {
    case 0u:
      mem<u16>(v4 + 238) = 2;
      ++t->at<u8>(26);
      break;
    case 1u:
      result = G<s32>(0x805ABDF8) + 589824;
      if ( mem<u32>(G<s32>(0x805ABDF8) + 614568) == 3 )
      {
        mem<u16>(v4 + 4) = 1;
        v5 = -5000.0f;
        mem<u8>(v4 + 48) = 5;
        mem<u8>(v4 + 49) = 0;
        mem<u8>(v4 + 50) = 0;
        mem<u8>(v4 + 51) = 0;
        mem<f32>(v4 + 76) = v5;
        mem<f32>(v4 + 64) = v5;
        ++t->at<u8>(26);
        t->at<u32>(32) = 0;
      }
      break;
    case 2u:
      result = G<s32>(0x805ABDF8) + 589824;
      if ( mem<u32>(G<s32>(0x805ABDF8) + 614568) == 4 )
        t->at<u8>(26) = P(v2 + 1);
      break;
    case 3u:
      result = t->at<u32>(32);
      t->at<u32>(32) = P(result + 1);
      if ( t->at<s32>(32) >= 120 )
      {
        result = t->at<u8>(26) + 1;
        t->at<u8>(26) = P(result);
        t->at<u32>(32) = 0;
      }
      break;
    case 4u:
      result = (s32)&G<u8>(0x804A0000);
      if ( (mem<s32>(gc<u8>(0x804A2060) + 4 * (0)) & 3) == 0 )
      {
        ++mem<u8>(v4 + 49);
        result = mem<u8>(v4 + 50);
        mem<u8>(v4 + 50) = P(result + 1);
      }
      if ( mem<s8>(v4 + 49) > 16 )
        mem<u8>(v4 + 49) = 16;
      if ( mem<s8>(v4 + 50) > 16 )
        mem<u8>(v4 + 50) = 16;
      if ( mem<u8>(v4 + 49) == 16 )
      {
        mem<u16>(v4 + 238) &= ~2u;
        ++t->at<u8>(26);
      }
      break;
    case 5u:
      if ( (mem<s32>(gc<u8>(0x804A2060) + 4 * (0)) & 1) != 0 )
      {
        v6 = mem<u8>(v4 + 49);
        if ( v6 )
          mem<u8>(v4 + 49) = P(v6 - 1);
        v7 = mem<u8>(v4 + 50);
        if ( v7 )
        {
          mem<u8>(v4 + 50) = P(v7 - 1);
          if ( !mem<u8>(v4 + 50) )
            b_stream_start(504);
        }
      }
      result = mem<u8>(v4 + 51);
      mem<u8>(v4 + 51) = P(result + 3);
      if ( result + 3 > 255 )
      {
        mem<u8>(v4 + 51) = -1;
        mem<u8>(v4 + 48) = 6;
        ++t->at<u8>(26);
      }
      break;
    case 6u:
      v8 = mem<u8>(v4 + 51);
      result = v8 - 3;
      mem<u8>(v4 + 51) = P(v8 - 3);
      if ( v8 - 3 <= 0 )
      {
        mem<u8>(v4 + 51) = 0;
        ++t->at<u8>(26);
      }
      break;
    case 7u:
      result = mem<u8>(v4 + 51);
      mem<u8>(v4 + 51) = P(result + 3);
      if ( result + 3 > 255 )
      {
        mem<u8>(v4 + 51) = -1;
        b_camera_reset();
        mem<u8>(v4 + 48) = 0;
        if ( (mem<u16>(G<s32>(0x805ABDF8)) & 1) != 0 )
          mem<u16>(G<s32>(0x805ABDF8) + 4) = 1;
        if ( (mem<u16>(G<s32>(0x805ABDF8) + 43896) & 1) != 0 )
          mem<u16>(G<s32>(0x805ABDF8) + 43900) = 1;
        if ( (mem<u16>(G<s32>(0x805ABDF8) + 87792) & 1) != 0 )
          mem<u16>(G<s32>(0x805ABDF8) + 87796) = 1;
        ++t->at<u8>(26);
      }
      break;
    case 8u:
      v9 = 0.0f;
      mem<f32>(v4 + 76) = mem<f32>(v4 + 76) + 100.0f;
      if ( mem<f32>(v4 + 76) >= v9 )
      {
        ++t->at<u8>(26);
        mem<f32>(v4 + 76) = v9;
      }
      mem<f32>(v4 + 64) = mem<f32>(v4 + 76);
      break;
    case 9u:
      mem<u32>(G<s32>(0x805ABDF8) + 614568) = 5;
      mem<u16>(v4 + 6) = 0;
      t->at<u8>(24) = 0;
      t->at<u8>(25) = 0;
      result = mem<u32>(G<s32>(0x805ABDF8) + 1921636);
      mem<u32>(G<s32>(0x805ABDF8) + 1921636) = P(result - 1);
      break;
    default:
      return;
  }
  return;
}

// 80130580 em19_disp_task__FP7task_st
void em19_disp_task(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 result = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    u32 v8 = 0;
    u32 v9 = 0;
    s32 v10 = 0;
    u64 v11 = 0;
    u64 v12 = 0;
    u64 v13 = 0;
    u64 v14 = 0;

  v2 = t->at<u32>(12);
  v3 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(v2 + 156);
  if ( b_disp_task_kill_check(P((u8*)v3)) )
    return kill_task(P(t));
  v5 = mem<u32>(v3 + 28);
  v6 = mem<u32>(v3 + 16);
  v7 = mem<u32>(v3 + 24);
  v8 = mem<u32>(v3 + 32);
  v9 = mem<u32>(v3 + 40);
  v10 = mem<u32>(v3 + 20);
  if ( v5 && (mem<u8>(v3 + 48) & 1) != 0 && mem<u8>(v3 + 51) != 255 )
    v5 = 0;
  result = b_obj_disp_check(P((u8*)v3));
  if ( result )
  {
    if ( mem<u8>(v3 + 48) )
    {
      if ( (mem<u8>(v3 + 48) & 4) != 0 )
        btl_normal_disp(P((u8*)v3), P(mem<u32>(v2 + 40)), nullptr, nullptr);
    }
    else
    {
      btl_normal_disp( P((u8*)v3), P(mem<u32>(v2 + 40)), P(mem<u32>(v2 + 44)), P(mem<u32>(v2 + 48)));
    }
    v11 = name2id("e19_h");
    disp_eob_extra( P((u8*)(v3 + 156)), P((u8*)(mem<u32>(v3 + 252) + 3864)), v11, v8, v6, v7, nullptr);
    if ( v5 )
    {
      v12 = name2id("e19_wakh");
      disp_eob_extra( P((u8*)(v3 + 156)), P((u8*)(mem<u32>(v3 + 252) + 3864)), v12, v9, v10, 12, nullptr);
    }
    v13 = name2id("e19_k");
    disp_eob_extra( P((u8*)(v3 + 156)), P((u8*)(mem<u32>(v3 + 252) + 3864)), v13, v8, v6, v7, P((u8*)(v3 + 48)));
    if ( v5 )
    {
      v14 = name2id("e19_wakk");
      disp_eob_extra( P((u8*)(v3 + 156)), P((u8*)(mem<u32>(v3 + 252) + 3864)), v14, v9, v10, 12, nullptr);
    }
  }
  if ( mem<u32>(v2 + 152) != 2 )
  {
    result = b_obj_disp_check(P((u8*)v3));
    if ( result )
      mem<u32>(v2 + 152) = 1;
    else
      mem<u32>(v2 + 152) = 0;
  }
  return;
}

// 80130774 em19_chg_req__FP7task_st
void em19_chg_req(task_st* t) {
    s8 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    s16 v5 = 0;
    u64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    u32* v11 = nullptr;

  v2 = t->at<u8>(26);
  result = 43896 * t->at<u32>(156);
  v4 = G<s32>(0x805ABDF8) + result;
  if ( v2 == 1 )
  {
    result = mem<u32>(v4 + 252);
    if ( mem<s16>(result + 12) >= 0 )
    {
      ++t->at<u8>(25);
    }
  }
  else if ( v2 >= 1 )
  {
    if ( v2 == 10 )
    {
      result = t->at<u32>(32);
      t->at<u32>(32) = P(result + 1);
      if ( result + 1 > 180 )
      {
        mem<u32>(v4 + 42596) = 2;
        v11 = P(mem<u32>(v4 + 42652));
        mem<u32>(v11 + (1)) = 0;
        mem<u32>(v11) = 0;
        ++t->at<u8>(25);
        t->at<u8>(26) = 0;
      }
    }
  }
  else if ( v2 >= 0 )
  {
    if ( mem<u8>(v4 + 43713) )
    {
      mem<u8>(v4 + 43713) = 0;
      v5 = mem<u16>(v4 + 43724);
      if ( v5 )
      {
        mem<u16>(v4 + 234) = P(v5);
        v6 = name2id("B_MDND00");
        mem<u32>(v4 + 42652) = P(alloc_chr_info(v6));
        mem<u16>(mem<u32>(v4 + 42652) + 8) = 0;
        mem<u16>(mem<u32>(v4 + 42652) + 12) = 0;
        mem<u16>(mem<u32>(v4 + 42652) + 14) = 1;
        set_chr_anim(P(mem<u32>(v4 + 42652)));
        v7 = 0.0f;
        v8 = 0.0f;
        v9 = 1.0f;
        v10 = 0.0f;
        mem<u32>(v4 + 42596) = 1;
        make_efc(268, P(v4 + 156), P(v4 + 42596), P(v4 + 42600), P(t), v7, v8, v10, v9);
        t->at<u8>(26) = 10;
        t->at<u32>(32) = 0;
        return;
      }
      else
      {
        mem<u16>(v4 + 234) = 0;
        mem<u16>(v4 + 232) = P(mem<u16>(v4 + 234));
        B_EM_SET_ANIM(P((u8*)v4), mem<s16>(v4 + 232), -11, 1);
        ++t->at<u8>(26);
      }
    }
    else
    {
      ++t->at<u8>(25);
    }
  }
  return;
}

// 80130938 em19_die_task__FP7task_st
void em19_die_task(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = (s8)mem<u8>(a1 + 25);
  v3 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(a1 + 156);
  if ( v2 == 1 )
  {
    ++mem<u32>(a1 + 144);
    while ( 1 )
    {
      a1 = P((u32)b_seq(P(&t->at<u8>(52)), P(t), P(t->at<u32>(156))));
      if ( !a1 )
        break;
      v5 = mem<s16>(a1 + 2);
      if ( v5 == 49 )
      {
        a1 = P((u32)t->at<u8>(25));
        t->at<u8>(25) = P((u8)a1 + 1);
        return;
      }
      if ( v5 == 71 )
      {
        v6 = mem<s16>(a1 + 4);
        if ( (u16)v6 )
        {
          if ( v6 == 1 )
            mem<u16>(v3 + 6) = 3;
        }
        else
        {
          mem<u16>(v3) |= 0x10u;
        }
      }
    }
  }
  else if ( v2 >= 1 )
  {
    if ( v2 < 3 )
    {
      mem<u16>(v3) = 0;
      --mem<u32>(G<s32>(0x805ABDF8) + 1921636);
      --mem<u32>(G<s32>(0x805ABDF8) + 614696);
      ++mem<u32>(G<s32>(0x805ABDF8) + 614700);
      enemy_close(P(a1));
      b_enemy_bonus(P((u8*)v3));
      return kill_task(P(t));
    }
  }
  else if ( v2 >= 0 )
  {
    v4 = mem<s16>(v3 + 8);
    if ( (u16)v4 )
    {
      if ( v4 == 2 )
        b_seq_init(P(&t->at<u8>(52)), P((gc<u8>(0x8034E6F0))), P(t->at<u32>(164)));
    }
    else
    {
      b_seq_init(P(&t->at<u8>(52)), P((gc<u8>(0x8034E5F0))), P(t->at<u32>(164)));
    }
    ++t->at<u8>(25);
  }
  return;
}

// 80130AD8 sub_80130AD8
u32* sub_80130AD8(s32 a1) {
    s32 v1 = 0;
    s32 v2 = 0;
    u32* result = nullptr;

  v1 = G<s32>(0x805ABDF8);
  v2 = 43896 * mem<u32>(a1 + 156);
  mem<u32>(a1 + 152) = 2;
  result = P(mem<u32>(v1 + v2 + 42656));
  mem<u32>(result + (1)) = 0;
  mem<u32>(result) = 0;
  return result;
}

// 80130B10 em19_extra_open__FP7task_st
void em19_extra_open(task_st* t) {
    s32 v2 = 0;
    u64 v3 = 0;
    f64 v4 = 0;

  v2 = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(156);
  mem<u32>(v2 + 43792) = P(reinterpret_cast<u32>(&em19_chg_req));
  v3 = name2id("B_MAHD02");
  mem<u32>(v2 + 42656) = P(alloc_chr_info(v3));
  mem<u16>(mem<u32>(v2 + 42656) + 8) = 0;
  mem<u16>(mem<u32>(v2 + 42656) + 12) = 0;
  mem<u16>(mem<u32>(v2 + 42656) + 14) = 1;
  set_chr_anim(P(mem<u32>(v2 + 42656)));
  v4 = 0.0f;
  t->at<u32>(152) = 1;
  make_efc(531, P(v2 + 156), P(&t->at<u8>(152)), P(v2 + 42600), P(t), v4, v4, v4, 1.0f);
  if ( t->at<u32>(156) == mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 17) + 3 )
    mem<u32>(v2 + 43788) = P(reinterpret_cast<u32>(&em19_die_task));
  mem<u32>(v2 + 43820) = P(0x80130AD8u);
  mem<u32>(v2 + 43804) = P(reinterpret_cast<u32>(&em19_atk_pre_task));
  return;
}

// 80130C2C em1a_skill160__FP7task_st
void em1a_skill160(task_st* t) {
    s32 result = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    f32* v11 = nullptr;
    f64 v12 = 0;
    f64 v13 = 0;
    f32* v14 = nullptr;
    f64 v15 = 0;
    f64 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    f32* v19 = nullptr;
    f64 v20 = 0;
    f64 v21 = 0;

  result = t->at<u8>(26);
  if ( (s8)result == 1 )
  {
    while ( 1 )
    {
      result = b_seq(P(&t->at<u8>(52)), P(t), P(t->at<u32>(156)));
      if ( !result )
        break;
      v5 = mem<s16>(result + 2);
      if ( v5 == 49 )
      {
        ++t->at<u8>(26);
        break;
      }
      if ( v5 == 71 )
      {
        if ( mem<u16>(result + 4) == 1 )
        {
          if ( mem<u32>(G<s32>(0x805ABDF8) + 614696) == 1 )
          {
            v11 = P((f32*)((char*)mem<u32>(gc<u8>(0x80335394) + 4 * (mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 16) - 1)) + 12 * t->at<u32>(156) - 48));
            v12 = mem<f32>(v11);
            v13 = mem<f32>(v11 + (2));
            unit_matrix(P(&t->at<u8>(168)));
            trans_matrix(v12, -10.0f, v13, P(&t->at<u8>(168)));
            make_efc(136, P(&t->at<u8>(168)), P(&t->at<u8>(152)), 0, P(t), 0.0f, 0.0f, 0.0f, 1.0f);
            v14 = P((f32*)((char*)mem<u32>(gc<u8>(0x80335394) + 4 * (mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 16) - 1)) + 12 * t->at<u32>(156) - 24));
            v15 = mem<f32>(v14);
            v16 = mem<f32>(v14 + (2));
            unit_matrix(P(&t->at<u8>(216)));
            trans_matrix(v15, -10.0f, v16, P(&t->at<u8>(216)));
            make_efc(136, P(&t->at<u8>(216)), P(&t->at<u8>(152)), 0, P(t), 0.0f, 0.0f, 0.0f, 1.0f);
            if ( t->at<s32>(160) < 130 )
              t->at<u32>(160) = 130;
          }
          else
          {
            v17 = t->at<u32>(156);
            v18 = v17 + 1;
            if ( !mem<u16>(G<s32>(0x805ABDF8) + 43896 * (v17 - 1)) )
              v18 = v17 - 1;
            v19 = P((f32*)((char*)mem<u32>(gc<u8>(0x80335394) + 4 * (mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 16) - 1)) + 12 * v18 - 36));
            v20 = mem<f32>(v19);
            v21 = mem<f32>(v19 + (2));
            unit_matrix(P(&t->at<u8>(168)));
            trans_matrix(v20, -10.0f, v21, P(&t->at<u8>(168)));
            make_efc(136, P(&t->at<u8>(168)), P(&t->at<u8>(152)), 0, P(t), 0.0f, 0.0f, 0.0f, 1.0f);
            if ( t->at<s32>(160) < 130 )
              t->at<u32>(160) = 130;
          }
        }
        else if ( !mem<u16>(result + 4) )
        {
          if ( mem<u32>(G<s32>(0x805ABDF8) + 614696) == 1 )
          {
            v6 = game_rand();
            b_enemy_add2(P(t), P(t->at<u32>(156) - 1), mem<s16>(gc<u8>(0x805AB8F0) + 2 * (v6 % 3)));
            v7 = game_rand();
            b_enemy_add2(P(t), P(t->at<u32>(156) + 1), mem<s16>(gc<u8>(0x805AB8F0) + 2 * (v7 % 3)));
          }
          else
          {
            v8 = t->at<u32>(156);
            v9 = v8 + 1;
            if ( !mem<u16>(G<s32>(0x805ABDF8) + 43896 * (v8 - 1)) )
              v9 = v8 - 1;
            v10 = game_rand();
            b_enemy_add2(P(t), v9, mem<s16>(gc<u8>(0x805AB8F0) + 2 * (v10 % 3)));
          }
        }
      }
    }
  }
  else if ( (s8)result >= 1 )
  {
    if ( (s8)result < 3 && !t->at<u32>(160) )
    {
      result = b_get_judgment_cnt();
      if ( !result )
      {
        result = t->at<u8>(25) + 1;
        t->at<u8>(25) = P(result);
        t->at<u8>(26) = 0;
      }
    }
  }
  else if ( (result & 0x80u) == 0 )
  {
    t->at<u8>(26) = P(result + 1);
  }
  return;
}

// 80131018 em1a_disp_task__FP7task_st
void em1a_disp_task(task_st* t) {
    s32 v2 = 0;
    u8* v3 = nullptr;
    s32 result = 0;

  v2 = t->at<u32>(12);
  v3 = P((u8*)(G<s32>(0x805ABDF8) + 43896 * mem<u32>(v2 + 156)));
  if ( b_disp_task_kill_check(P(v3)) )
    return kill_task(P(t));
  result = b_obj_disp_check(P(v3));
  if ( result )
    result = btl_normal_disp(P(v3), P(mem<u32>(v2 + 40)), P(mem<u32>(v2 + 44)), P(mem<u32>(v2 + 48)));
  if ( mem<s32>(v2 + 152) < 2 )
  {
    result = b_obj_disp_check(P(v3));
    if ( result )
      mem<u32>(v2 + 152) = 1;
    else
      mem<u32>(v2 + 152) = 0;
  }
  return;
}

// 801310DC sub_801310DC
u32* sub_801310DC(s32 a1) {
    s32 v1 = 0;
    s32 v2 = 0;
    u32* v3 = nullptr;
    u32* v4 = nullptr;
    u32* result = nullptr;

  v1 = mem<u32>(a1 + 156);
  v2 = G<s32>(0x805ABDF8);
  mem<u32>(a1 + 152) = 2;
  v3 = P(mem<u32>(v2 + 43896 * v1 + 42652));
  mem<u32>(v3 + (1)) = 0;
  mem<u32>(v3) = 0;
  v4 = P(mem<u32>(v2 + 43896 * v1 + 42656));
  mem<u32>(v4 + (1)) = 0;
  mem<u32>(v4) = 0;
  result = P(mem<u32>(v2 + 43896 * v1 + 42660));
  mem<u32>(result + (1)) = 0;
  mem<u32>(result) = 0;
  return result;
}

// 8013112C em1a_chg_req__FP7task_st
void em1a_chg_req(task_st* t) {
    s32 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    f64 v8 = 0;

  v2 = t->at<u8>(26);
  result = 43896 * t->at<u32>(156);
  v4 = G<s32>(0x805ABDF8) + result;
  if ( v2 == 1 )
  {
    ++t->at<u32>(144);
    while ( 1 )
    {
      do
      {
        result = b_seq(P(&t->at<u8>(52)), P(t), P(t->at<u32>(156)));
        if ( !result )
          return;
        v6 = mem<s16>(result + 2);
        if ( v6 == 49 )
        {
          result = t->at<u8>(25);
          t->at<u8>(25) = P(result + 1);
          return;
        }
      }
      while ( v6 != 71 );
      v7 = mem<s16>(result + 4);
      if ( v7 == 3 )
      {
LABEL_22:
        t->at<u32>(152) = P(v7);
      }
      else if ( v7 >= 3 )
      {
        if ( v7 == 101 )
        {
          mem<u16>(v4 + 232) = P(mem<u16>(v4 + 234));
          B_EM_SET_ANIM( P((u8*)v4), mem<s16>(v4 + 232), -mem<s16>((u32)((gc<u8>(0x8031D2F0))) + 2 * (52 * mem<s16>(v4 + 2) + 29)), 1);
        }
        else if ( v7 == 100 )
        {
          if ( mem<u16>(v4 + 43714) == 1 )
          {
            v8 = -1500.0f;
            mem<f32>(v4 + 64) = -1500.0f;
          }
          else
          {
            v8 = 0.0f;
            mem<f32>(v4 + 64) = 0.0f;
          }
          mem<f32>(v4 + 76) = v8;
        }
      }
      else if ( v7 == 1 )
      {
        goto LABEL_22;
      }
    }
  }
  if ( !v2 )
  {
    if ( mem<u8>(v4 + 43712) )
    {
      mem<u8>(v4 + 43712) = 0;
      v5 = mem<s16>(v4 + 43714);
      if ( mem<s16>(v4 + 236) == v5 )
      {
        ++t->at<u8>(25);
      }
      else
      {
        b_em_footwork_type_set(P((u8*)v4), v5);
        if ( mem<u16>(v4 + 43714) == 1 )
        {
          mem<u16>(v4 + 234) = 0;
          mem<u16>(v4 + 232) = P(mem<u16>(v4 + 234));
          b_seq_init(P(&t->at<u8>(52)), P((gc<u8>(0x8034EFB8))), P(t->at<u32>(164)));
        }
        else
        {
          mem<u16>(v4 + 234) = 1;
          mem<u16>(v4 + 232) = P(mem<u16>(v4 + 234));
          b_seq_init(P(&t->at<u8>(52)), P((gc<u8>(0x8034EF58))), P(t->at<u32>(164)));
        }
        ++t->at<u8>(26);
      }
    }
    else
    {
      ++t->at<u8>(25);
    }
  }
  return;
}

// 8013133C em1a_die_task__FP7task_st
void em1a_die_task(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    u16* v7 = nullptr;
    u16* v8 = nullptr;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = (s8)mem<u8>(a1 + 25);
  v3 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(a1 + 156);
  if ( v2 == 1 )
  {
    ++mem<u32>(a1 + 144);
    while ( 1 )
    {
      a1 = P((u32)b_seq(P(&t->at<u8>(52)), P(t), P(t->at<u32>(156))));
      if ( !a1 )
        break;
      v5 = mem<s16>(a1 + 2);
      if ( v5 == 49 )
      {
        a1 = P((u32)t->at<u8>(25));
        t->at<u8>(25) = P((u8)a1 + 1);
        return;
      }
      if ( v5 == 71 )
      {
        v6 = mem<s16>(a1 + 4);
        if ( (u16)v6 )
        {
          if ( v6 == 1 )
          {
            mem<u16>(v3 + 6) = 3;
          }
          else if ( v6 == 100 )
          {
            t->at<u32>(152) = 3;
          }
        }
        else
        {
          mem<u16>(v3) |= 0x10u;
          t->at<u32>(152) = 2;
          v7 = P((u16*)(G<s32>(0x805ABDF8) + 43896 * (t->at<u32>(156) - 1)));
          if ( mem<u16>(v7) )
            mem<u16>(v7 + (3)) = 9;
          v8 = P((u16*)(G<s32>(0x805ABDF8) + 43896 * (t->at<u32>(156) + 1)));
          if ( mem<u16>(v8) )
            mem<u16>(v8 + (3)) = 9;
        }
      }
    }
  }
  else if ( v2 >= 1 )
  {
    if ( v2 < 3 )
    {
      mem<u16>(v3) = 0;
      --mem<u32>(G<s32>(0x805ABDF8) + 1921636);
      --mem<u32>(G<s32>(0x805ABDF8) + 614696);
      ++mem<u32>(G<s32>(0x805ABDF8) + 614700);
      enemy_close(P(a1));
      b_enemy_bonus(P((u8*)v3));
      return kill_task(P(t));
    }
  }
  else if ( v2 >= 0 )
  {
    v4 = mem<s16>(v3 + 8);
    if ( (u16)v4 )
    {
      if ( v4 == 1 )
      {
        if ( mem<u16>(v3 + 236) )
          b_seq_init(P(&t->at<u8>(52)), P((gc<u8>(0x8034EBD8))), P(t->at<u32>(164)));
        else
          b_seq_init(P(&t->at<u8>(52)), P((gc<u8>(0x8034ECD8))), P(t->at<u32>(164)));
      }
      else if ( v4 == 2 )
      {
        if ( mem<u16>(v3 + 236) )
          b_seq_init(P(&t->at<u8>(52)), P((gc<u8>(0x8034EDA8))), P(t->at<u32>(164)));
        else
          b_seq_init(P(&t->at<u8>(52)), P((gc<u8>(0x8034EE98))), P(t->at<u32>(164)));
      }
    }
    else if ( mem<u16>(v3 + 236) )
    {
      b_seq_init(P(&t->at<u8>(52)), P((gc<u8>(0x8034EA98))), P(t->at<u32>(164)));
    }
    else
    {
      b_seq_init(P(&t->at<u8>(52)), P((gc<u8>(0x8034EB48))), P(t->at<u32>(164)));
    }
    ++t->at<u8>(25);
  }
  return;
}

// 801315CC em1a_extra_open__FP7task_st
void em1a_extra_open(task_st* t) {
    f64 v1 = 0;
    s32 v3 = 0;
    u64 v4 = 0;
    u64 v5 = 0;
    u64 v6 = 0;
    s32 v7 = 0;
    s32 i = 0;
    f64 v9 = 0;
    s32 result = 0;

  v1 = -1500.0f;
  v3 = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(156);
  mem<f32>(v3 + 64) = -1500.0f;
  mem<f32>(v3 + 76) = v1;
  v4 = name2id("B_MJED00");
  mem<u32>(v3 + 42652) = P(alloc_chr_info(v4));
  v5 = name2id("B_MJED01");
  mem<u32>(v3 + 42656) = P(alloc_chr_info(v5));
  v6 = name2id("B_MJED02");
  v7 = v3;
  mem<u32>(v3 + 42660) = P(alloc_chr_info(v6));
  for ( i = 0; i < 3; ++i )
  {
    mem<u16>(mem<u32>(v7 + 42652) + 8) = 0;
    mem<u16>(mem<u32>(v7 + 42652) + 12) = 0;
    mem<u16>(mem<u32>(v7 + 42652) + 14) = 1;
    set_chr_anim(P(mem<u32>(v7 + 42652)));
    v7 += 4;
  }
  v9 = 0.0f;
  t->at<u32>(152) = 1;
  make_efc(235, P(v3 + 156), P(&t->at<u8>(152)), P(v3 + 42600), P(t), v9, v9, v9, 1.0f);
  make_efc(236, P(v3 + 156), P(&t->at<u8>(152)), P(v3 + 42600), P(t), 0.0f, 0.0f, 0.0f, 1.0f);
  make_efc(237, P(v3 + 156), P(&t->at<u8>(152)), P(v3 + 42600), P(t), 0.0f, 0.0f, 0.0f, 1.0f);
  mem<u32>(v3 + 43792) = P(reinterpret_cast<u32>(&em1a_chg_req));
  mem<u32>(v3 + 43820) = P(0x801310DCu);
  result = mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 17);
  if ( t->at<u32>(156) == result + 3 )
  {
    mem<u32>(v3 + 43788) = P(reinterpret_cast<u32>(&em1a_die_task));
    return;
  }
  return;
}

// 80131778 em1b_ken_die_task__FP7task_st
void em1b_ken_die_task(task_st* t) {
    u32* v1 = nullptr;

  v1 = P(t->at<u32>(52));
  mem<u32>(v1 + (1)) = 0;
  mem<u32>(v1) = 0;
  return kill_task(P(t));
}

// 801317A8 em1b_ken_task__FP7task_st
void em1b_ken_task(task_st* t) {
    alignas(8) u8 frame_[2888] = {};  // original stack layout
    MATRIX (&v9)[60] = *reinterpret_cast<MATRIX (*)[60]>(frame_ + 8);
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 result = 0;
    s32 v6 = 0;
    u8* v7 = nullptr;
    s32 i = 0;

  v2 = G<s32>(0x805ABDF8);
  v3 = mem<u32>(t->at<u32>(12) + 156);
  t->at<u32>(48) = 1;
  v4 = v2 + 43896 * v3;
  if ( b_disp_task_kill_check(P((u8*)v4)) )
  {
    t->at<u32>(48) = 2;
    mem<u32>(t) = reinterpret_cast<u32>(&em1b_ken_die_task);
    return;
  }
  else
  {
    result = b_obj_disp_check(P((u8*)v4));
    if ( !result )
      t->at<u32>(48) = 0;
    if ( t->at<u32>(48) )
    {
      mul_matrix( P((u8*)(v4 + 156)), P((u8*)(mem<u32>(v4 + 252) + 48 * t->at<u32>(40) + 792)), P(&t->at<u8>(56)));
      mul_matrix( P(&t->at<u8>(56)), P((u8*)(t->at<u32>(52) + 48 * t->at<u32>(44) + 792)), P(&t->at<u8>(56)));
      mul_matrix( P((u8*)(v4 + 156)), P((u8*)(mem<u32>(v4 + 252) + 48 * t->at<u32>(40) + 3864)), P(v9));
      v6 = v4;
      v7 = P((u8*)gc<u8>(0x8034F378));
      for ( i = 0; i < 2; ++i )
      {
        rot_trans_vect(P(v7), P((u8*)(v6 + 42716)), P(v9));
        v7 += 12;
        v6 += 12;
      }
    }
  }
  return;
}

// 801318E8 em1b_ken_init_task__FP7task_st
void em1b_ken_init_task(task_st* t) {
    alignas(8) u8 frame_[2888] = {};  // original stack layout
    MATRIX (&v9)[60] = *reinterpret_cast<MATRIX (*)[60]>(frame_ + 8);
    u64 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 result = 0;
    s32 v7 = 0;
    u8* v8 = nullptr;

  t->at<u32>(40) = 21;
  t->at<u32>(44) = 1;
  v2 = name2id("b_shdu00");
  t->at<u32>(52) = P(alloc_chr_info(v2));
  mem<u16>(t->at<u32>(52) + 8) = 0;
  mem<u16>(t->at<u32>(52) + 12) = 0;
  mem<u16>(t->at<u32>(52) + 14) = 1;
  set_chr_anim(P(t->at<u32>(52)));
  make_efc(137, P(&t->at<u8>(56)), P(&t->at<u8>(48)), 0, P(t), 0.0f, 0.0f, 0.0f, 1.0f);
  mem<u32>(t) = reinterpret_cast<u32>(&em1b_ken_task);
  v3 = G<s32>(0x805ABDF8);
  v4 = mem<u32>(t->at<u32>(12) + 156);
  t->at<u32>(48) = 1;
  v5 = v3 + 43896 * v4;
  if ( b_disp_task_kill_check(P((u8*)v5)) )
  {
    t->at<u32>(48) = 2;
    mem<u32>(t) = reinterpret_cast<u32>(&em1b_ken_die_task);
    return;
  }
  else
  {
    result = b_obj_disp_check(P((u8*)v5));
    if ( !result )
      t->at<u32>(48) = 0;
    if ( t->at<u32>(48) )
    {
      mul_matrix( P((u8*)(v5 + 156)), P((u8*)(mem<u32>(v5 + 252) + 48 * t->at<u32>(40) + 792)), P(&t->at<u8>(56)));
      mul_matrix( P(&t->at<u8>(56)), P((u8*)(t->at<u32>(52) + 48 * t->at<u32>(44) + 792)), P(&t->at<u8>(56)));
      mul_matrix( P((u8*)(v5 + 156)), P((u8*)(mem<u32>(v5 + 252) + 48 * t->at<u32>(40) + 3864)), P(v9));
      v7 = 0;
      v8 = P((u8*)gc<u8>(0x8034F378));
      do
      {
        rot_trans_vect(P(v8), P((u8*)(v5 + 42716)), P(v9));
        ++v7;
        v8 += 12;
        v5 += 12;
      }
      while ( v7 < 2 );
    }
  }
  return;
}

// 80131AA4 em1b_die_task__FP7task_st
void em1b_die_task(task_st* t) {
    s8 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    u8* v7 = nullptr;

  v2 = t->at<u8>(25);
  result = 43896 * t->at<u32>(156);
  v4 = G<s32>(0x805ABDF8) + result;
  if ( v2 == 2 )
  {
    v7 = P((u8*)(G<s32>(0x805ABDF8) + result));
    --mem<u32>(G<s32>(0x805ABDF8) + 1921636);
    b_enemy_bonus(P(v7));
    ++t->at<u8>(25);
  }
  else if ( v2 < 2 )
  {
    if ( v2 )
    {
      if ( v2 >= 0 )
      {
        ++t->at<u32>(144);
        while ( 1 )
        {
          result = b_seq(P(&t->at<u8>(52)), P(t), P(t->at<u32>(156)));
          if ( !result )
            break;
          v5 = mem<s16>(result + 2);
          if ( v5 == 49 )
          {
            result = t->at<u8>(25);
            t->at<u8>(25) = P(result + 1);
            return;
          }
          if ( v5 == 71 )
          {
            v6 = mem<s16>(result + 4);
            if ( (u16)v6 )
            {
              if ( v6 == 1 )
                mem<u16>(v4 + 6) = 3;
            }
          }
        }
      }
    }
    else
    {
      b_seq_init(P(&t->at<u8>(52)), P((gc<u8>(0x8034F308))), P(t->at<u32>(164)));
      ++t->at<u8>(25);
    }
  }
  return;
}

// 80131BD0 em1b_skill164__FP7task_st
void em1b_skill164(task_st* t) {
    s8 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    f64 v6 = 0;

  v2 = t->at<u8>(26);
  result = 43896 * t->at<u32>(156);
  v4 = G<s32>(0x805ABDF8) + result;
  if ( v2 == 1 )
  {
    while ( 1 )
    {
      result = b_seq(P(&t->at<u8>(52)), P(t), P(t->at<u32>(156)));
      if ( !result )
        break;
      v5 = mem<s16>(result + 2);
      if ( v5 == 49 )
      {
        result = t->at<u8>(26);
        t->at<u8>(26) = P(result + 1);
        return;
      }
      if ( v5 == 71 )
      {
        v6 = 0.0f;
        t->at<u32>(168) = 1;
        make_efc(171, P(v4 + 156), P(&t->at<u8>(168)), P(v4 + 42600), P(t), v6, v6, v6, 1.0f);
      }
    }
  }
  else if ( v2 >= 1 )
  {
    if ( v2 < 3 && !t->at<u32>(160) )
    {
      result = b_get_judgment_cnt();
      if ( !result )
      {
        result = t->at<u8>(25) + 1;
        t->at<u8>(25) = P(result);
        t->at<u8>(26) = 0;
      }
    }
  }
  else if ( v2 >= 0 )
  {
    b_mess_entry(mem<s16>(v4 + 12), 0, 77, 1);
    mem<u32>(v4 + 572) |= 8u;
    mem<u32>(v4 + 552) |= 0x40u;
    ++t->at<u8>(26);
  }
  return;
}

// 80131D2C em1b_skill163__FP7task_st
void em1b_skill163(task_st* t) {
    s8 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;

  v2 = t->at<u8>(26);
  result = 43896 * t->at<u32>(156);
  v4 = G<s32>(0x805ABDF8) + result;
  if ( v2 == 1 )
  {
    while ( 1 )
    {
      result = b_seq(P(&t->at<u8>(52)), P(t), P(t->at<u32>(156)));
      if ( !result )
        break;
      if ( mem<u16>(result + 2) == 49 )
      {
        result = t->at<u8>(26);
        t->at<u8>(26) = P(result + 1);
        return;
      }
    }
  }
  else if ( v2 >= 1 )
  {
    if ( v2 < 3 && !t->at<u32>(160) )
    {
      result = b_get_judgment_cnt();
      if ( !result )
      {
        result = t->at<u8>(25) + 1;
        t->at<u8>(25) = P(result);
        t->at<u8>(26) = 0;
      }
    }
  }
  else if ( v2 >= 0 )
  {
    v5 = 0;
    v6 = 0;
    mem<u32>(v4 + 572) &= ~8u;
    mem<u32>(v4 + 552) &= ~0x40u;
    while ( v5 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
    {
      b_add_judgment_list2( P(t->at<u32>(156)), P(mem<u32>(G<s32>(0x805ABDF8) + v6 + 614724)), mem<s16>(v4 + 8), mem<s16>(v4 + 10), P(&t->at<u8>(52)), 100);
      v6 += 4;
      ++v5;
    }
    ++t->at<u8>(26);
  }
  return;
}

// 80131E88 sub_80131E88
s32 sub_80131E88(s32 result) {
    s32 v1 = 0;

  v1 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(result + 156);
  if ( mem<u16>(mem<u32>(v1 + 252) + 8) != 1 )
    mem<u32>(result + 168) = 2;
  if ( mem<u32>(result + 168) != 2 )
    mem<u32>(result + 168) = P(mem<s16>(v1 + 4));
  return result;
}

// 80131ED0 em1b_extra_open__FP7task_st
void em1b_extra_open(task_st* t) {
    s32 v2 = 0;

  v2 = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(156);
  b_make_task(em1b_ken_init_task, P(t), 0x24270200u);
  if ( t->at<u32>(156) == mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 17) + 3 )
    mem<u32>(v2 + 43788) = P(reinterpret_cast<u32>(&em1b_die_task));
  mem<u32>(v2 + 43812) = P(0x80131E88u);
  return;
}

// 80131F74 em1c_skill211__FP7task_st
void em1c_skill211(task_st* t) {
    u8* v2 = nullptr;
    s8 v3 = 0;
    s32 result = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    u8* v9 = nullptr;
    f32* v10 = nullptr;
    s32 v11 = 0;
    s32 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    f32* v16 = nullptr;
    f64 v17 = 0;

  v2 = P(&t->at<u8>(24));
  v3 = t->at<u8>(26);
  result = 43896 * t->at<u32>(156);
  v5 = G<s32>(0x805ABDF8) + result;
  if ( v3 == 1 )
  {
    while ( 1 )
    {
      result = b_seq(P(v2 + 28), P(t), at<u32>(v2, 132));
      if ( !result )
        break;
      v8 = mem<s16>(result + 2);
      if ( v8 == 49 )
      {
        result = v2[2];
        v2[2] = result + 1;
        return;
      }
      if ( v8 == 71 )
      {
        v9 = P(v2);
        v10 = P((f32*)v5);
        v11 = 0;
        v12 = 43896 * mem<u32>(G<s32>(0x805ABDF8) + 614724);
        do
        {
          at<u32>(v9, 156) = P(v11);
          v13 = 0.0f;
          v14 = 0.0f;
          v15 = 1.0f;
          v16 = P((f32*)(G<s32>(0x805ABDF8) + v12));
          v17 = 0.0f;
          mem<f32>(v10 + (10679)) = mem<f32>(G<s32>(0x805ABDF8) + v12 + 72) + mem<f32>(G<s32>(0x805ABDF8) + v12 + 84);
          mem<f32>(v10 + (10680)) = mem<f32>(v16 + (19)) + mem<f32>(v16 + (22));
          mem<f32>(v10 + (10681)) = mem<f32>(v16 + (20)) + mem<f32>(v16 + (23));
          make_efc(221, P(v5 + 156), P(v9 + 156), P(v5 + 42600), P(t), v13, v14, v17, v15);
          ++v11;
          v10 += 3;
          v9 += 4;
        }
        while ( v11 < 3 );
      }
    }
  }
  else if ( v3 >= 1 )
  {
    if ( v3 < 3 && !at<u32>(v2, 136) )
    {
      result = b_get_judgment_cnt();
      if ( !result )
      {
        result = v2[1] + 1;
        v2[1] = result;
        v2[2] = 0;
      }
    }
  }
  else if ( v3 >= 0 )
  {
    v6 = 0;
    v7 = 0;
    while ( v6 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
    {
      b_add_judgment_list( at<u32>(v2, 132), P(mem<u32>(G<s32>(0x805ABDF8) + v7 + 614724)), mem<s16>(v5 + 8), mem<s16>(v5 + 10), P(v2 + 28), 100);
      v7 += 4;
      ++v6;
    }
    ++v2[2];
  }
  return;
}

// 80132154 em1c_skill168__FP7task_st
void em1c_skill168(task_st* t) {
    u8* v2 = nullptr;
    s8 v3 = 0;
    s32 result = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    u8* v11 = nullptr;
    f64 v12 = 0;
    s32 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    f64 v16 = 0;
    f32* v17 = nullptr;
    s32 v18 = 0;

  v2 = P(&t->at<u8>(24));
  v3 = t->at<u8>(26);
  result = 43896 * t->at<u32>(156);
  v5 = G<s32>(0x805ABDF8) + result;
  if ( v3 == 1 )
  {
    while ( 1 )
    {
      result = b_seq(P(v2 + 28), P(t), at<u32>(v2, 132));
      if ( !result )
        break;
      v8 = mem<s16>(result + 2);
      if ( v8 == 49 )
      {
        result = v2[2];
        v2[2] = result + 1;
        return;
      }
      if ( v8 == 71 )
      {
        v9 = 0;
        v10 = 0;
        v11 = P(v2);
        while ( v9 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
        {
          v12 = 0.0f;
          v13 = mem<u32>(G<s32>(0x805ABDF8) + v10 + 614724);
          v14 = 0.0f;
          v15 = 0.0f;
          v16 = 1.0f;
          at<u32>(v11, 156) = P(v13);
          v17 = P((f32*)(G<s32>(0x805ABDF8) + 43896 * v13));
          v18 = v5 + 12 * v13 + 0x10000;
          mem<f32>(v18 - 22820) = mem<f32>(v17 + (18)) + mem<f32>(v17 + (21));
          mem<f32>(v18 - 22816) = mem<f32>(v17 + (19)) + mem<f32>(v17 + (22));
          mem<f32>(v18 - 22812) = mem<f32>(v17 + (20)) + mem<f32>(v17 + (23));
          make_efc(221, P(v5 + 156), P(v11 + 156), P(v5 + 42600), P(t), v12, v14, v15, v16);
          v10 += 4;
          v11 += 4;
          ++v9;
        }
      }
    }
  }
  else if ( v3 >= 1 )
  {
    if ( v3 < 3 && !at<u32>(v2, 136) )
    {
      result = b_get_judgment_cnt();
      if ( !result )
      {
        result = v2[1] + 1;
        v2[1] = result;
        v2[2] = 0;
      }
    }
  }
  else if ( v3 >= 0 )
  {
    v6 = 0;
    v7 = 0;
    while ( v6 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
    {
      b_add_judgment_list( at<u32>(v2, 132), P(mem<u32>(G<s32>(0x805ABDF8) + v7 + 614724)), mem<s16>(v5 + 8), mem<s16>(v5 + 10), P(v2 + 28), 100);
      v7 += 4;
      ++v6;
    }
    ++v2[2];
  }
  return;
}

// 8013234C em1c_disp_task__FP7task_st
void em1c_disp_task(task_st* t) {
    alignas(8) u8 frame_[2744] = {};  // original stack layout
    MATRIX (&v17)[48] = *reinterpret_cast<MATRIX (*)[48]>(frame_ + 8);
    MATRIX (&v18)[56] = *reinterpret_cast<MATRIX (*)[56]>(frame_ + 56);
    char* v1 = nullptr;
    char* v2 = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 result = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    u32 v10 = 0;
    s32 v11 = 0;
    u64 v12 = 0;
    u64 v13 = 0;
    u64 v14 = 0;
    s32 v15 = 0;
    s32 i = 0;

  v4 = t->at<u32>(12);
  v5 = v4 + 24;
  v6 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(v4 + 156);
  if ( b_disp_task_kill_check(P((u8*)v6)) )
    return kill_task(P(t));
  v8 = mem<u32>(v6 + 16);
  v9 = mem<u32>(v6 + 24);
  v10 = mem<u32>(v6 + 32);
  result = b_obj_disp_check(P((u8*)v6));
  if ( result )
  {
    v11 = mem<s16>(v5 + 188);
    if ( v11 == 1 )
    {
      v2 = P((char*)gc<u8>(0x805B3500));
      v1 = P((char*)gc<u8>(0x805B3508));
    }
    else if ( v11 >= 1 )
    {
      if ( v11 < 3 )
      {
        v2 = P((char*)gc<u8>(0x805B3510));
        v1 = P((char*)gc<u8>(0x805B3514));
      }
    }
    else if ( v11 >= 0 )
    {
      v2 = P((char*)gc<u8>(0x805B34F0));
      v1 = P((char*)gc<u8>(0x805B34F8));
    }
    btl_normal_disp(P((u8*)v6), P(v2), P(mem<u32>(v5 + 20)), P(mem<u32>(v5 + 24)));
    if ( mem<u32>(v6 + 52) )
      btl_normal_disp(P((u8*)v6), P(v1), nullptr, nullptr);
    unit_matrix(P(v18));
    rot_y_matrix(mem<u16>(v5 + 182), P(v18));
    mul_matrix( P((u8*)(v6 + 156)), P((u8*)(mem<u32>(v6 + 252) + 48 * mem<s16>(v5 + 180) + 792)), P(&t->at<u8>(168)));
    get_bone_matrix(P(v17), P(mem<u32>(v6 + 252)), mem<s16>(v5 + 180));
    mul_matrix(P(&t->at<u8>(168)), P(v17), P(&t->at<u8>(168)));
    mul_matrix(P(&t->at<u8>(168)), P(v18), P(&t->at<u8>(168)));
    if ( mem<u16>(v5 + 152) )
    {
      v12 = name2id("e1c_2");
      disp_eob_extra( P(&t->at<u8>(168)), P((u8*)(mem<u32>(v5 + 144) + 3864)), v12, P(mem<u32>(G<s32>(0x805ABDF8) + 614648)), 17, 13, P((u8*)(v6 + 48)));
    }
    else
    {
      v13 = name2id("e1c_2");
      disp_eob_extra( P(&t->at<u8>(168)), P((u8*)(mem<u32>(v5 + 144) + 3864)), v13, v10, v8, v9, P((u8*)(v6 + 48)));
    }
  }
  else if ( mem<u16>(v5 + 152) )
  {
    v14 = name2id("e1c_2");
    disp_eob_extra( P(&t->at<u8>(168)), P((u8*)(mem<u32>(v5 + 144) + 3864)), v14, P(mem<u32>(G<s32>(0x805ABDF8) + 614648)), 17, 13, P((u8*)(v6 + 48)));
  }
  v15 = v5;
  for ( i = 0; i < 3; ++i )
  {
    if ( mem<u32>(v15 + 168) != 2 )
    {
      result = b_obj_disp_check(P((u8*)v6));
      if ( result )
      {
        mem<u32>(v15 + 168) = 1;
      }
      else if ( mem<u16>(v5 + 152) )
      {
        mem<u32>(v15 + 168) = 1;
      }
      else
      {
        mem<u32>(v15 + 168) = 0;
      }
    }
    v15 += 4;
  }
  return;
}

// 801325C8 em1c_chg_req__FP7task_st
void em1c_chg_req(task_st* t) {
    char* v1 = nullptr;
    char* v2 = nullptr;
    u8* v4 = nullptr;
    s8 v5 = 0;
    s32 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    s32 v9 = 0;
    s16 v10 = 0;
    s32 result = 0;
    u32 v12 = 0;
    s32 color__FUlUl = 0;
    s32 v14 = 0;
    u32 v15 = 0;
    u64 v16 = 0;
    u64 v17 = 0;
    u64 v18 = 0;
    u64 v19 = 0;
    f64 v20 = 0;
    f64 v21 = 0;

  v4 = P(&t->at<u8>(24));
  v5 = t->at<u8>(26);
  v6 = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(156);
  if ( v5 == 1 )
  {
    if ( !mem<u16>(v6 + 4) && t->at<u16>(172) == 255 && t->at<u16>(174) == 1 )
    {
      mem<u16>(v6 + 4) = 1;
      t->at<u16>(212) = P(mem<u16>(v6 + 234));
      t->at<u16>(174) = 0;
      mem<u8>(v6 + 48) = 0;
    }
    v9 = ++t->at<u32>(32);
    if ( v9 < 110 )
    {
      v21 = v9 ^ 0x80000000;
      v10 = t->at<u16>(210);
      v20 = (s16)(t->at<u16>(208) - v10) ^ 0x80000000;
      t->at<u16>(206) = P(v10 + (s32)(f32)((f32)((f64)(s32)(((u32)(s64)(v20)) ^ 0x80000000)) * (f32)(1.0f - (f32)((f32)(110.0f - (f32)((f64)(s32)(((u32)(s64)(v21)) ^ 0x80000000))) / 110.0f))));
    }
    else
    {
      t->at<u16>(206) = P(t->at<u16>(208));
      b_camera_reset();
      at<u32>(v4, 8) = 0;
      ++v4[2];
    }
  }
  else if ( v5 >= 1 )
  {
    if ( v5 < 3 && (s32)++t->at<u32>(32) > 90 )
    {
      t->at<u16>(176) = 0;
      ++t->at<u8>(25);
      t->at<u8>(26) = 0;
    }
  }
  else if ( v5 >= 0 )
  {
    if ( !mem<u8>(v6 + 43713) || (mem<u8>(v6 + 43713) = 0, mem<s16>(v6 + 234) == mem<s16>(v6 + 43724)) )
    {
      ++t->at<u8>(25);
    }
    else
    {
      b_set_camera3(82, 1, 0, 0);
      b_stream_start(339);
      b_stream_start(mem<s16>(gc<u8>(0x805AB908) + 2 * (mem<s16>(v6 + 43724))));
      v7 = 0.0f;
      mem<u32>(&v4[4 * mem<s16>(v6 + 234) + 168]) = 2;
      v8 = 1.0f;
      mem<u32>(&v4[4 * mem<s16>(v6 + 43724) + 168]) = 1;
      make_efc( mem<s16>(gc<u8>(0x805AB8F8) + 2 * (mem<s16>(v6 + 43724))), P(v6 + 156), P(&v4[4 * mem<s16>(v6 + 43724) + 168]), P(mem<u32>(v6 + 252)), P(t), v7, v7, v7, v8);
      mem<u16>(v6 + 234) = P(mem<u16>(v6 + 43724));
      mem<u16>(v6 + 232) = P(mem<u16>(v6 + 234));
      B_EM_SET_ANIM(P((u8*)v6), mem<s16>(v6 + 232), -110, 1);
      mem<u32>(v6 + 43824) = P(mem<u32>(gc<u8>(0x8034F8B0) + 4 * (mem<s16>(v6 + 234))));
      mem<u32>(v6 + 43828) = P(mem<u32>(gc<u8>(0x8034F8B0) + 4 * (mem<s16>(v6 + 234))));
      mem<u32>(v6 + 43136) = P(mem<s16>(gc<u8>(0x805AB900) + 2 * (mem<s16>(v6 + 234))));
      mem<u32>(v6 + 43140) = P(mem<s16>(gc<u8>(0x805AB900) + 2 * (mem<s16>(v6 + 234))));
      at<u16>(v4, 184) = P(21845 * mem<u16>(v6 + 234));
      at<u16>(v4, 186) = P(at<u16>(v4, 182));
      at<u32>(v4, 8) = 0;
      ++v4[2];
      mem<u16>(v6 + 44) = 2;
      mem<u16>(v6 + 46) = 255;
      at<u16>(v4, 148) = 0;
      at<u16>(v4, 150) = 1;
      at<u16>(v4, 152) = 1;
      mem<u8>(v6 + 48) = 16;
    }
  }
  result = at<s16>(v4, 148);
  at<u16>(v4, 148) = P(result + 8);
  if ( at<s16>(v4, 148) > 255 )
    at<u16>(v4, 148) = 255;
  if ( at<u16>(v4, 150) )
  {
    v12 = at<s16>(v4, 148) | mem<u32>(v6 + 32) & 0xFFFFFF00;
    color__FUlUl = b_get_color(P(mem<u32>(G<s32>(0x805ABDF8) + 614648)), 0x707070FFu);
    v14 = mem<s16>(v6 + 234);
    v15 = color__FUlUl;
    if ( v14 == 1 )
    {
      v2 = P((char*)gc<u8>(0x805B3500));
      v1 = P((char*)gc<u8>(0x805B3508));
    }
    else if ( v14 >= 1 )
    {
      if ( v14 < 3 )
      {
        v2 = P((char*)gc<u8>(0x805B3510));
        v1 = P((char*)gc<u8>(0x805B3514));
      }
    }
    else if ( v14 >= 0 )
    {
      v2 = P((char*)gc<u8>(0x805B34F0));
      v1 = P((char*)gc<u8>(0x805B34F8));
    }
    v16 = name2id(P(v2));
    disp_eob_extra( P((u8*)(v6 + 156)), P((u8*)(mem<u32>(v6 + 252) + 3864)), v16, v12, 19, 13, P((u8*)(v6 + 48)));
    v17 = name2id(P(v1));
    disp_eob_extra( P((u8*)(v6 + 156)), P((u8*)(mem<u32>(v6 + 252) + 3864)), v17, v12, 19, 13, P((u8*)(v6 + 48)));
    v18 = name2id(P(mem<u32>(reinterpret_cast<u8*>(v4) + 20)));
    disp_eob_extra( P((u8*)(v6 + 156)), P((u8*)(mem<u32>(v6 + 252) + 3864)), v18, v12 | 0xFFFFFF00, 19, 12, nullptr);
    v19 = name2id(P(mem<u32>(reinterpret_cast<u8*>(v4) + 24)));
    return disp_eob_extra( P((u8*)(v6 + 156)), P((u8*)(mem<u32>(v6 + 252) + 3864)), v19, v15, 17, -1, nullptr);
  }
  return;
}

// 80132A68 sub_80132A68
u32* sub_80132A68(u32* result) {
    u32* v1 = nullptr;

  v1 = P((u32*)mem<u32>(result + (42)));
  mem<u32>(v1 + (1)) = 0;
  mem<u32>(v1) = 0;
  mem<u32>(result + (48)) = 2;
  mem<u32>(result + (49)) = 2;
  mem<u32>(result + (50)) = 2;
  return result;
}

// 80132A8C em1c_die_task__FP7task_st
void em1c_die_task(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = (s8)mem<u8>(a1 + 25);
  v3 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(a1 + 156);
  if ( v2 == 1 )
  {
    ++mem<u32>(a1 + 144);
    while ( 1 )
    {
      a1 = P((u32)b_seq(P(&t->at<u8>(52)), P(t), P(t->at<u32>(156))));
      if ( !a1 )
        break;
      v5 = mem<s16>(a1 + 2);
      if ( v5 == 49 )
      {
        a1 = P((u32)t->at<u8>(25));
        t->at<u8>(25) = P((u8)a1 + 1);
        return;
      }
      if ( v5 == 71 )
      {
        v6 = mem<s16>(a1 + 4);
        if ( (u16)v6 )
        {
          if ( v6 == 1 )
            mem<u16>(v3 + 6) = 3;
        }
        else
        {
          mem<u16>(v3) |= 0x10u;
          t->at<u32>(192) = 2;
          t->at<u32>(196) = 2;
          t->at<u32>(200) = 2;
        }
      }
    }
  }
  else if ( v2 >= 1 )
  {
    if ( v2 < 3 )
    {
      mem<u16>(v3) = 0;
      --mem<u32>(G<s32>(0x805ABDF8) + 1921636);
      --mem<u32>(G<s32>(0x805ABDF8) + 614696);
      ++mem<u32>(G<s32>(0x805ABDF8) + 614700);
      enemy_close(P(a1));
      b_enemy_bonus(P((u8*)v3));
      return kill_task(P(t));
    }
  }
  else if ( v2 >= 0 )
  {
    v4 = mem<s16>(v3 + 8);
    if ( (u16)v4 )
    {
      if ( v4 == 1 )
      {
        b_seq_init(P(&t->at<u8>(52)), P((gc<u8>(0x8034F710))), P(t->at<u32>(164)));
      }
      else if ( v4 == 2 )
      {
        b_seq_init(P(&t->at<u8>(52)), P((gc<u8>(0x8034F7E0))), P(t->at<u32>(164)));
      }
    }
    else
    {
      b_seq_init(P(&t->at<u8>(52)), P((gc<u8>(0x8034F680))), P(t->at<u32>(164)));
    }
    ++t->at<u8>(25);
  }
  return;
}

// 80132C50 em1c_extra_open__FP7task_st
void em1c_extra_open(task_st* t) {
    u32* v2 = nullptr;
    u64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    s32 result = 0;

  v2 = P((u32*)(G<s32>(0x805ABDF8) + 43896 * t->at<u32>(156)));
  mem<u32>(v2 + (13)) = 1;
  v3 = name2id("e1c_2");
  t->at<u32>(168) = P(alloc_chr_info(v3));
  mem<u16>(t->at<u32>(168) + 8) = 0;
  mem<u16>(t->at<u32>(168) + 12) = 0;
  mem<u16>(t->at<u32>(168) + 14) = 0;
  set_chr_anim(P(t->at<u32>(168)));
  v4 = 0.0f;
  t->at<u16>(206) = 0;
  t->at<u16>(204) = 18;
  v5 = 1.0f;
  t->at<u16>(212) = 0;
  t->at<u16>(174) = 0;
  t->at<u16>(176) = 0;
  t->at<u32>(192) = 1;
  make_efc(210, P(v2 + 39), P(&t->at<u8>(192)), P(mem<u32>(v2 + (63))), P(t), v4, v4, v4, v5);
  mem<u32>(v2 + (10948)) = P(reinterpret_cast<u32>(&em1c_chg_req));
  mem<u32>(v2 + (10955)) = P(0x80132A68u);
  result = mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 17);
  if ( t->at<u32>(156) == result + 3 )
  {
    mem<u32>(v2 + (10947)) = P(reinterpret_cast<u32>(&em1c_die_task));
    return;
  }
  return;
}

// 80132D6C sub_80132D6C
s32 sub_80132D6C(s32 a1) {
    s32 v2 = 0;
    s32 v3 = 0;
    u16* v4 = nullptr;
    s32 result = 0;

  v2 = mem<u32>(a1 + 156);
  v3 = G<s32>(0x805ABDF8);
  v4 = P((u16*)(G<s32>(0x805ABDF8) + 43896 * v2));
  mem<u16>(v4) |= 0x10u;
  b_mess_entry(P(mem<u32>(a1 + 156)), 0, 135, 1);
  mem<u16>(G<s32>(0x805ABDF8) + 1940930) = 8;
  mem<u16>(v4 + (2)) = 0;
  mem<u32>(v3 + 43896 * (v2 - 1) + 552) &= ~0x80u;
  --mem<u32>(G<s32>(0x805ABDF8) + 1921636);
  --mem<u32>(G<s32>(0x805ABDF8) + 614696);
  result = mem<u32>(G<s32>(0x805ABDF8) + 614700);
  mem<u32>(G<s32>(0x805ABDF8) + 614700) = P(result + 1);
  mem<u16>(v4 + (3)) = 0;
  mem<u8>(a1 + 24) = 0;
  mem<u8>(a1 + 25) = 0;
  mem<u8>(a1 + 26) = 0;
  return result;
}

// 80132E68 sub_80132E68
s32 sub_80132E68(s32 a1) {
    s32 v1 = 0;
    s32 v2 = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    s32 v5 = 0;
    f64 v6 = 0;

  v1 = mem<u32>(a1 + 156);
  v2 = G<s32>(0x805ABDF8);
  v3 = -9700.0f;
  v4 = -2000.0f;
  v5 = G<s32>(0x805ABDF8) + 43896 * v1;
  v6 = -3600.0f;
  mem<f32>(v5 + 64) = -9700.0f;
  mem<f32>(v5 + 76) = v3;
  mem<f32>(v5 + 60) = v4;
  mem<f32>(v5 + 72) = v4;
  mem<f32>(v5 + 68) = v6;
  mem<f32>(v5 + 80) = v6;
  mem<u16>(v5 + 238) = 512;
  mem<u32>(v2 + 43896 * (v1 - 1) + 552) |= 0x80u;
  mem<u32>(v5 + 43788) = P(0x80132D6Cu);
  return v5 + 0x10000;
}

// 80132ED8 sub_80132ED8
s32 sub_80132ED8(s32 a1) {
    s32 v2 = 0;
    s32 v3 = 0;
    u16* v4 = nullptr;
    u32* v5 = nullptr;
    s32 result = 0;

  v2 = mem<u32>(a1 + 156);
  v3 = G<s32>(0x805ABDF8);
  v4 = P((u16*)(G<s32>(0x805ABDF8) + 43896 * v2));
  mem<u16>(v4) |= 0x10u;
  v5 = P((u32*)(v3 + 43896 * (v2 + 1)));
  b_mess_entry(P(mem<u32>(a1 + 156)), 0, 136, 1);
  mem<u16>(G<s32>(0x805ABDF8) + 1940932) = 8;
  mem<u16>(v4 + (2)) = 0;
  mem<u32>(v5 + (99)) = 0;
  mem<u32>(v5 + (100)) = 0;
  mem<u32>(v5 + (101)) = 0;
  mem<u32>(v5 + (102)) = 0;
  --mem<u32>(G<s32>(0x805ABDF8) + 1921636);
  --mem<u32>(G<s32>(0x805ABDF8) + 614696);
  result = mem<u32>(G<s32>(0x805ABDF8) + 614700);
  mem<u32>(G<s32>(0x805ABDF8) + 614700) = P(result + 1);
  mem<u16>(v4 + (3)) = 0;
  mem<u8>(a1 + 24) = 0;
  mem<u8>(a1 + 25) = 0;
  mem<u8>(a1 + 26) = 0;
  return result;
}

// 80132FC8 sub_80132FC8
s32 sub_80132FC8(s32 a1) {
    s32 v1 = 0;
    s32 v2 = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    s32 v5 = 0;
    f64 v6 = 0;
    u32* v8 = nullptr;

  v1 = mem<u32>(a1 + 156);
  v2 = G<s32>(0x805ABDF8);
  v3 = -9700.0f;
  v4 = -2000.0f;
  v5 = G<s32>(0x805ABDF8) + 43896 * v1;
  v6 = 3600.0f;
  mem<f32>(v5 + 64) = -9700.0f;
  mem<f32>(v5 + 76) = v3;
  mem<f32>(v5 + 60) = v4;
  mem<f32>(v5 + 72) = v4;
  v8 = P((u32*)(v2 + 43896 * (v1 + 1)));
  mem<f32>(v5 + 68) = v6;
  mem<f32>(v5 + 80) = v6;
  mem<u16>(v5 + 238) = 512;
  mem<u32>(v8 + (99)) = 100;
  mem<u32>(v8 + (100)) = 100;
  mem<u32>(v8 + (101)) = 100;
  mem<u32>(v8 + (102)) = 100;
  mem<u32>(v5 + 43788) = P(0x80132ED8u);
  return v5 + 0x10000;
}

// 80133040 em1f_skill171__FP7task_st
void em1f_skill171(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s16* v5 = nullptr;
    s32 v6 = 0;

  result = t->at<u8>(26);
  if ( (s8)result == 1 )
  {
    while ( 1 )
    {
      result = b_seq(P(&t->at<u8>(52)), P(t), P(t->at<u32>(156)));
      if ( !result )
        break;
      v3 = mem<s16>(result + 2);
      if ( v3 == 49 )
      {
        result = t->at<u8>(26);
        t->at<u8>(26) = P(result + 1);
        return;
      }
      if ( v3 == 71 )
      {
        v4 = 0;
        v5 = P((s16*)(gc<u8>(0x805AB910)));
        do
        {
          v6 = t->at<u32>(156) + mem<s16>(v5);
          if ( !mem<u16>(G<s32>(0x805ABDF8) + 43896 * v6) )
            b_enemy_add2(P(t), v6, 75);
          ++v4;
          ++v5;
        }
        while ( v4 < 2 );
      }
    }
  }
  else if ( (s8)result >= 1 )
  {
    if ( (s8)result < 3 && !t->at<u32>(160) )
    {
      result = b_get_judgment_cnt();
      if ( !result )
      {
        result = t->at<u8>(25) + 1;
        t->at<u8>(25) = P(result);
        t->at<u8>(26) = 0;
      }
    }
  }
  else if ( (result & 0x80u) == 0 )
  {
    t->at<u8>(26) = P(result + 1);
  }
  return;
}

// 80133174 em1f_jet_die_task__FP7task_st
void em1f_jet_die_task(task_st* t) {
    u32* v1 = nullptr;
    u32* v2 = nullptr;

  v1 = P(t->at<u32>(140));
  mem<u32>(v1 + (1)) = 0;
  mem<u32>(v1) = 0;
  v2 = P(t->at<u32>(144));
  mem<u32>(v2 + (1)) = 0;
  mem<u32>(v2) = 0;
  return kill_task(P(t));
}

// 801331B0 em1f_jet_task__FP7task_st
void em1f_jet_task(task_st* t) {
    alignas(8) u8 frame_[2712] = {};  // original stack layout
    f32 (&v10)[3] = *reinterpret_cast<f32 (*)[3]>(frame_ + 8);
    MATRIX (&v11)[56] = *reinterpret_cast<MATRIX (*)[56]>(frame_ + 20);
    u8* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 result = 0;
    u8* v7 = nullptr;
    u8* v8 = nullptr;
    s32 v9 = 0;

  v2 = P(&t->at<u8>(24));
  v3 = G<s32>(0x805ABDF8);
  v4 = mem<u32>(t->at<u32>(12) + 156);
  t->at<u32>(136) = 1;
  v5 = v3 + 43896 * v4;
  if ( b_disp_task_kill_check(P((u8*)v5)) )
  {
    at<u32>(v2, 112) = 2;
    mem<u32>(t) = reinterpret_cast<u32>(&em1f_jet_die_task);
    return;
  }
  else
  {
    result = b_obj_disp_check(P((u8*)v5));
    if ( !result )
      at<u32>(v2, 112) = 0;
    if ( at<u32>(v2, 112) )
    {
      v7 = P(v2);
      v8 = P((u8*)gc<u8>(0x8034FD80));
      v9 = 0;
      do
      {
        mul_matrix( P((u8*)(v5 + 156)), P((u8*)(mem<u32>(v5 + 252) + 48 * at<u32>(v2, 124) + 792)), P(v7 + 16));
        mul_matrix(P(v7 + 16), P((u8*)(at<u32>(v2, 116) + 840)), P(v7 + 16));
        mul_matrix( P((u8*)(v5 + 156)), P((u8*)(mem<u32>(v5 + 252) + 48 * at<u32>(v2, 124) + 3864)), P(v11));
        rot_trans_vect(P(v8), P((u8*)v10), P(v11));
        trans_matrix2(v10[0], v10[1], v10[2], P(v7 + 16));
        ++v9;
        v2 += 4;
        v8 += 12;
        v7 += 48;
      }
      while ( v9 < 2 );
    }
  }
  return;
}

// 801332EC em1f_jet_init_task__FP7task_st
void em1f_jet_init_task(task_st* t) {
    alignas(8) u8 frame_[2712] = {};  // original stack layout
    f32 (&v12)[3] = *reinterpret_cast<f32 (*)[3]>(frame_ + 8);
    MATRIX (&v13)[56] = *reinterpret_cast<MATRIX (*)[56]>(frame_ + 20);
    u64 v2 = 0;
    u64 v3 = 0;
    u8* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 result = 0;
    u8* v9 = nullptr;
    u8* v10 = nullptr;
    s32 v11 = 0;

  t->at<u32>(148) = 33;
  t->at<u32>(152) = 34;
  v2 = name2id("e_brdm00");
  t->at<u32>(140) = P(alloc_chr_info(v2));
  v3 = name2id("e_brdm01");
  t->at<u32>(144) = P(alloc_chr_info(v3));
  mem<u16>(t->at<u32>(140) + 8) = 0;
  mem<u16>(t->at<u32>(140) + 12) = 0;
  mem<u16>(t->at<u32>(140) + 14) = 1;
  set_chr_anim(P(t->at<u32>(140)));
  mem<u16>(t->at<u32>(144) + 8) = 0;
  mem<u16>(t->at<u32>(144) + 12) = 0;
  mem<u16>(t->at<u32>(144) + 14) = 1;
  set_chr_anim(P(t->at<u32>(144)));
  make_efc(116, P(&t->at<u8>(40)), P(&t->at<u8>(136)), 0, P(t), 0.0f, 0.0f, 0.0f, 1.0f);
  make_efc(116, P(&t->at<u8>(88)), P(&t->at<u8>(136)), 0, P(t), 0.0f, 0.0f, 0.0f, 1.0f);
  v4 = P(&t->at<u8>(24));
  mem<u32>(t) = reinterpret_cast<u32>(&em1f_jet_task);
  v5 = G<s32>(0x805ABDF8);
  v6 = mem<u32>(t->at<u32>(12) + 156);
  t->at<u32>(136) = 1;
  v7 = v5 + 43896 * v6;
  if ( b_disp_task_kill_check(P((u8*)v7)) )
  {
    t->at<u32>(136) = 2;
    mem<u32>(t) = reinterpret_cast<u32>(&em1f_jet_die_task);
    return;
  }
  else
  {
    result = b_obj_disp_check(P((u8*)v7));
    if ( !result )
      t->at<u32>(136) = 0;
    if ( t->at<u32>(136) )
    {
      v9 = P(&t->at<u8>(24));
      v10 = P((u8*)gc<u8>(0x8034FD80));
      v11 = 0;
      do
      {
        mul_matrix( P((u8*)(v7 + 156)), P((u8*)(mem<u32>(v7 + 252) + 48 * at<u32>(v9, 124) + 792)), P(v4 + 16));
        mul_matrix(P(v4 + 16), P((u8*)(at<u32>(v9, 116) + 840)), P(v4 + 16));
        mul_matrix( P((u8*)(v7 + 156)), P((u8*)(mem<u32>(v7 + 252) + 48 * at<u32>(v9, 124) + 3864)), P(v13));
        rot_trans_vect(P(v10), P((u8*)v12), P(v13));
        trans_matrix2(v12[0], v12[1], v12[2], P(v4 + 16));
        ++v11;
        v9 += 4;
        v10 += 12;
        v4 += 48;
      }
      while ( v11 < 2 );
    }
  }
  return;
}

// 8013350C em1f_die_task__FP7task_st
void em1f_die_task(task_st* t) {
    s8 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    u8* v7 = nullptr;

  v2 = t->at<u8>(25);
  result = 43896 * t->at<u32>(156);
  v4 = G<s32>(0x805ABDF8) + result;
  if ( v2 == 2 )
  {
    v7 = P((u8*)(G<s32>(0x805ABDF8) + result));
    --mem<u32>(G<s32>(0x805ABDF8) + 1921636);
    b_enemy_bonus(P(v7));
    ++t->at<u8>(25);
  }
  else if ( v2 < 2 )
  {
    if ( v2 )
    {
      if ( v2 >= 0 )
      {
        ++t->at<u32>(144);
        while ( 1 )
        {
          result = b_seq(P(&t->at<u8>(52)), P(t), P(t->at<u32>(156)));
          if ( !result )
            break;
          v5 = mem<s16>(result + 2);
          if ( v5 == 49 )
          {
            result = t->at<u8>(25);
            t->at<u8>(25) = P(result + 1);
            return;
          }
          if ( v5 == 71 )
          {
            v6 = mem<s16>(result + 4);
            if ( (u16)v6 )
            {
              if ( v6 == 1 )
                mem<u16>(v4 + 6) = 3;
            }
          }
        }
      }
    }
    else
    {
      b_seq_init(P(&t->at<u8>(52)), P((gc<u8>(0x8034FCB0))), P(t->at<u32>(164)));
      ++t->at<u8>(25);
    }
  }
  return;
}

// 80133638 em1f_esc_task__FP7task_st
void em1f_esc_task(task_st* t) {
    s32 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;

  v2 = t->at<u8>(25);
  result = 43896 * t->at<u32>(156);
  v4 = G<s32>(0x805ABDF8) + result;
  if ( v2 == 1 )
  {
    result = t->at<u32>(32);
    t->at<u32>(32) = P(result + 1);
    if ( result + 1 > 90 )
    {
      mem<u32>(v4 + 43816) = P(reinterpret_cast<u32>(&enemy_fade_out));
      t->at<u8>(25) = 0;
      return;
    }
  }
  else if ( !v2 )
  {
    b_stream_start(348);
    t->at<u32>(32) = 0;
    ++t->at<u8>(25);
  }
  return;
}

// 801336E4 em1f_atk_pre_task__FP7task_st
void em1f_atk_pre_task(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    char* v4 = nullptr;
    s32 v5 = 0;
    s32 result = 0;

  v2 = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(156);
  v3 = mem<s16>(v2 + 8);
  if ( mem<u16>((gc<u8>(0x8033D73C)) + 2 * (54 * v3 + 8)) == 3 )
  {
    v4 = P((char*)(gc<u8>(0x8033B8B8)) + 36 * v3);
    v5 = mem<u16>(reinterpret_cast<u8*>(v4) + 26);
    if ( v5 != 5 )
    {
      if ( mem<u16>(reinterpret_cast<u8*>(v4) + 26) >= 5u )
      {
        if ( mem<u16>(reinterpret_cast<u8*>(v4) + 26) >= 7u )
        {
LABEL_12:
          b_seq_init(P(&t->at<u8>(52)), P(mem<u32>(v2 + 43836)), P(t->at<u32>(164)));
          goto LABEL_13;
        }
      }
      else if ( v5 != 2 )
      {
        if ( mem<u16>(reinterpret_cast<u8*>(v4) + 26) >= 2u || !mem<u16>(reinterpret_cast<u8*>(v4) + 26) )
          goto LABEL_12;
        goto LABEL_10;
      }
      mem<u32>(v2 + 43836) = P((gc<u8>(0x8034FC30)));
      goto LABEL_12;
    }
LABEL_10:
    mem<u32>(v2 + 43836) = P((gc<u8>(0x8034FBB0)));
    goto LABEL_12;
  }
LABEL_13:
  result = t->at<u8>(25) + 1;
  t->at<u8>(25) = P(result);
  t->at<u8>(26) = 0;
  t->at<u8>(27) = 0;
  return;
}

// 801337D8 em1f_extra_open__FP7task_st
void em1f_extra_open(task_st* t) {
    s32 v2 = 0;

  v2 = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(156);
  b_make_task(em1f_jet_init_task, P(t), 0x24270200u);
  if ( mem<u16>(v2 + 2) == 101 )
  {
    b_enemy_add2(P(t), P(t->at<u32>(156) - 1), 75);
    b_enemy_add2(P(t), P(t->at<u32>(156) + 1), 75);
  }
  if ( t->at<u32>(156) == mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 17) + 3 )
    mem<u32>(v2 + 43788) = P(reinterpret_cast<u32>(&em1f_die_task));
  mem<u32>(v2 + 43816) = P(reinterpret_cast<u32>(&em1f_esc_task));
  mem<u32>(v2 + 43804) = P(reinterpret_cast<u32>(&em1f_atk_pre_task));
  return;
}

// 801338BC em20_skill177__FP7task_st
void em20_skill177(task_st* t) {
    s8 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;

  v2 = t->at<u8>(26);
  result = 43896 * t->at<u32>(156);
  v4 = G<s32>(0x805ABDF8) + result;
  if ( v2 == 1 )
  {
    while ( 1 )
    {
      result = b_seq(P(&t->at<u8>(52)), P(t), P(t->at<u32>(156)));
      if ( !result )
        break;
      if ( mem<u16>(result + 2) == 49 )
      {
        result = t->at<u8>(26);
        t->at<u8>(26) = P(result + 1);
        return;
      }
    }
  }
  else if ( v2 >= 1 )
  {
    if ( v2 < 3 && !t->at<u32>(160) )
    {
      result = b_get_judgment_cnt();
      if ( !result )
      {
        result = t->at<u8>(25) + 1;
        t->at<u8>(25) = P(result);
        t->at<u8>(26) = 0;
      }
    }
  }
  else if ( v2 >= 0 )
  {
    v5 = 0;
    v6 = 0;
    while ( v5 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
    {
      b_add_judgment_list2( P(t->at<u32>(156)), P(mem<u32>(G<s32>(0x805ABDF8) + v6 + 614724)), mem<s16>(v4 + 8), mem<s16>(v4 + 10), P(&t->at<u8>(52)), 100);
      v6 += 4;
      ++v5;
    }
    mem<u32>(v4 + 572) |= 8u;
    mem<u32>(v4 + 552) |= 0x40u;
    mem<u16>(v4 + 42800) = 2;
    ++t->at<u8>(26);
  }
  return;
}

// 80133A24 em20_disp_task__FP7task_st
void em20_disp_task(task_st* t) {
    u8* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    u32 v5 = 0;
    u32* v6 = nullptr;
    u32* v7 = nullptr;
    u32* v8 = nullptr;
    u32* v9 = nullptr;
    u32* v10 = nullptr;
    s32 result = 0;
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
    s32 v22 = 0;
    s32 v23 = 0;
    u32* v24 = nullptr;
    u32* v25 = nullptr;
    s32 v26 = 0;
    s32 v27 = 0;
    s32 v28 = 0;
    s32 v29 = 0;
    s32 v30 = 0;
    s32 v31 = 0;
    s32 v32 = 0;
    s32 v33 = 0;
    u64 v34 = 0;
    u64 v35 = 0;
    u64 v36 = 0;
    u64 v37 = 0;
    u64 v38 = 0;
    u64 v39 = 0;
    s32 v40 = 0;
    s32 v41 = 0;
    s32 v42 = 0;
    s32 v43 = 0;
    u32* v44 = nullptr;
    u32* v45 = nullptr;
    s32 v46 = 0;
    s32 v47 = 0;
    s32 v48 = 0;
    s32 v49 = 0;
    s32 v50 = 0;
    s32 v51 = 0;
    s32 v52 = 0;
    s32 v53 = 0;
    s32 v54 = 0;
    s32 v55 = 0;
    s32 v56 = 0;
    s32 v57 = 0;
    s32 v58 = 0;
    s32 v59 = 0;
    u64 v60 = 0;
    u64 v61 = 0;
    u8* v62 = nullptr;
    u32* v63 = nullptr;
    s32 i = 0;
    u32* v65 = nullptr;
    s32 v66 = 0;
    s32 v67 = 0;
    s32 v68 = 0;
    s32 v69 = 0;
    s32 v70 = 0;
    s32 v71 = 0;
    s32 v72 = 0;
    u64 v73 = 0;
    s32 v74 = 0;
    u64 v75 = 0;
    u64 v76 = 0;

  v2 = P(&t->at<u8>(24));
  v3 = t->at<u32>(12);
  v4 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(v3 + 156);
  v5 = mem<u32>(v4 + 32);
  if ( b_disp_task_kill_check(P((u8*)v4)) )
  {
    kill_task(P(t));
    v6 = P(mem<u32>(reinterpret_cast<u8*>(v2) + 388));
    mem<u32>(v6 + (1)) = 0;
    mem<u32>(v6) = 0;
    v7 = P(mem<u32>(reinterpret_cast<u8*>(v2) + 392));
    mem<u32>(v7 + (1)) = 0;
    mem<u32>(v7) = 0;
    v8 = P(mem<u32>(reinterpret_cast<u8*>(v2) + 396));
    mem<u32>(v8 + (1)) = 0;
    mem<u32>(v8) = 0;
    v9 = P(mem<u32>(reinterpret_cast<u8*>(v2) + 400));
    mem<u32>(v9 + (1)) = 0;
    mem<u32>(v9) = 0;
    v10 = P(mem<u32>(reinterpret_cast<u8*>(v2) + 404));
    mem<u32>(v10 + (1)) = 0;
    mem<u32>(v10) = 0;
    result = at<u32>(v2, 408);
    mem<u32>(result + 4) = 0;
    mem<u32>(result) = 0;
  }
  else
  {
    if ( mem<u32>(v3 + 176) )
    {
      mem<u32>(v3 + 176) = 0;
      v12 = 1;
      v13 = 2;
      v14 = 48;
      mem<u16>(G<s32>(0x805ABDF8) + 1937928) = P(mem<u16>(v4 + 232));
      mem<u16>(G<s32>(0x805ABDF8) + 1938040) = P(mem<u16>(mem<u32>(v4 + 252) + 12));
      v15 = mem<u32>(v4 + 160);
      v16 = G<s32>(0x805ABDF8) + 1966080;
      mem<u32>(G<s32>(0x805ABDF8) + 1939456) = P(mem<u32>(v4 + 156));
      mem<u32>(v16 - 26620) = P(v15);
      v17 = mem<u32>(v4 + 168);
      mem<u32>(v16 - 26616) = P(mem<u32>(v4 + 164));
      mem<u32>(v16 - 26612) = P(v17);
      v18 = mem<u32>(v4 + 176);
      mem<u32>(v16 - 26608) = P(mem<u32>(v4 + 172));
      mem<u32>(v16 - 26604) = P(v18);
      v19 = mem<u32>(v4 + 184);
      mem<u32>(v16 - 26600) = P(mem<u32>(v4 + 180));
      mem<u32>(v16 - 26596) = P(v19);
      v20 = mem<u32>(v4 + 192);
      mem<u32>(v16 - 26592) = P(mem<u32>(v4 + 188));
      mem<u32>(v16 - 26588) = P(v20);
      v21 = mem<u32>(v4 + 200);
      mem<u32>(v16 - 26584) = P(mem<u32>(v4 + 196));
      mem<u32>(v16 - 26580) = P(v21);
      v22 = 20;
      do
      {
        v23 = 48 * (v12++ - 1);
        mem<u16>(G<s32>(0x805ABDF8) + v13 + 1937928) = P(mem<u16>(G<s32>(0x805ABDF8) + v13 + 1937926));
        mem<u16>(G<s32>(0x805ABDF8) + v13 + 1938040) = P(mem<u16>(G<s32>(0x805ABDF8) + v13 + 1938038));
        v13 += 2;
        v24 = P((u32*)(G<s32>(0x805ABDF8) + v23 + 1939456));
        v25 = P((u32*)(G<s32>(0x805ABDF8) + v14 + 1939456));
        v14 += 48;
        v26 = mem<u32>(v24 + (1));
        mem<u32>(v25) = P(mem<u32>(v24));
        mem<u32>(v25 + (1)) = P(v26);
        v27 = mem<u32>(v24 + (3));
        mem<u32>(v25 + (2)) = P(mem<u32>(v24 + (2)));
        mem<u32>(v25 + (3)) = P(v27);
        v28 = mem<u32>(v24 + (5));
        mem<u32>(v25 + (4)) = P(mem<u32>(v24 + (4)));
        mem<u32>(v25 + (5)) = P(v28);
        v29 = mem<u32>(v24 + (7));
        mem<u32>(v25 + (6)) = P(mem<u32>(v24 + (6)));
        mem<u32>(v25 + (7)) = P(v29);
        v30 = mem<u32>(v24 + (9));
        mem<u32>(v25 + (8)) = P(mem<u32>(v24 + (8)));
        mem<u32>(v25 + (9)) = P(v30);
        v31 = mem<u32>(v24 + (11));
        mem<u32>(v25 + (10)) = P(mem<u32>(v24 + (10)));
        mem<u32>(v25 + (11)) = P(v31);
        --v22;
      }
      while ( v22 );
      v32 = 0;
      v33 = 3;
      do
      {
        mem<u16>(G<s32>(0x805ABDF8) + v32 + 1940800) = 0;
        mem<u16>(G<s32>(0x805ABDF8) + v32 + 1940802) = 0;
        mem<u16>(G<s32>(0x805ABDF8) + v32 + 1940804) = 0;
        mem<u16>(G<s32>(0x805ABDF8) + v32 + 1940806) = 0;
        mem<u16>(G<s32>(0x805ABDF8) + v32 + 1940808) = 0;
        mem<u16>(G<s32>(0x805ABDF8) + v32 + 1940810) = 0;
        mem<u16>(G<s32>(0x805ABDF8) + v32 + 1940812) = 0;
        v32 += 14;
        --v33;
      }
      while ( v33 );
      v2[384] = 7;
      v2[385] = 0;
      v2[386] = 0;
      v2[387] = 0;
      v34 = name2id("e20");
      at<u32>(v2, 388) = P(alloc_chr_info(v34));
      v35 = name2id("e20");
      at<u32>(v2, 392) = P(alloc_chr_info(v35));
      v36 = name2id("B_FERM01");
      at<u32>(v2, 396) = P(alloc_chr_info(v36));
      v37 = name2id("B_FERM01");
      at<u32>(v2, 400) = P(alloc_chr_info(v37));
      v38 = name2id("B_FERM02");
      at<u32>(v2, 404) = P(alloc_chr_info(v38));
      v39 = name2id("B_FERM02");
      at<u32>(v2, 408) = P(alloc_chr_info(v39));
    }
    else
    {
      v40 = 20;
      v41 = 40;
      v42 = 960;
      v43 = 20;
      do
      {
        --v40;
        mem<u16>(G<s32>(0x805ABDF8) + v41 + 1937928) = P(mem<u16>(G<s32>(0x805ABDF8) + v41 + 1937926));
        mem<u16>(G<s32>(0x805ABDF8) + v41 + 1938040) = P(mem<u16>(G<s32>(0x805ABDF8) + v41 + 1938038));
        v44 = P((u32*)(G<s32>(0x805ABDF8) + 48 * v40 + 1939456));
        v45 = P((u32*)(G<s32>(0x805ABDF8) + v42 + 1939456));
        v42 -= 48;
        v46 = mem<u32>(v44 + (1));
        mem<u32>(v45) = P(mem<u32>(v44));
        mem<u32>(v45 + (1)) = P(v46);
        v47 = mem<u32>(v44 + (3));
        mem<u32>(v45 + (2)) = P(mem<u32>(v44 + (2)));
        mem<u32>(v45 + (3)) = P(v47);
        v48 = mem<u32>(v44 + (5));
        mem<u32>(v45 + (4)) = P(mem<u32>(v44 + (4)));
        mem<u32>(v45 + (5)) = P(v48);
        v49 = mem<u32>(v44 + (7));
        mem<u32>(v45 + (6)) = P(mem<u32>(v44 + (6)));
        mem<u32>(v45 + (7)) = P(v49);
        v50 = mem<u32>(v44 + (9));
        mem<u32>(v45 + (8)) = P(mem<u32>(v44 + (8)));
        mem<u32>(v45 + (9)) = P(v50);
        v51 = mem<u32>(v44 + (11));
        mem<u32>(v45 + (10)) = P(mem<u32>(v44 + (10)));
        mem<u32>(v45 + (11)) = P(v51);
        mem<u16>(G<s32>(0x805ABDF8) + v41 + 1940800) = P(mem<u16>(G<s32>(0x805ABDF8) + v41 + 1940798));
        v41 -= 2;
        --v43;
      }
      while ( v43 );
      mem<u16>(G<s32>(0x805ABDF8) + 1937928) = P(mem<u16>(v4 + 232));
      mem<u16>(G<s32>(0x805ABDF8) + 1938040) = P(mem<u16>(mem<u32>(v4 + 252) + 12));
      v52 = mem<u32>(v4 + 160);
      v53 = G<s32>(0x805ABDF8) + 1966080;
      mem<u32>(G<s32>(0x805ABDF8) + 1939456) = P(mem<u32>(v4 + 156));
      mem<u32>(v53 - 26620) = P(v52);
      v54 = mem<u32>(v4 + 168);
      mem<u32>(v53 - 26616) = P(mem<u32>(v4 + 164));
      mem<u32>(v53 - 26612) = P(v54);
      v55 = mem<u32>(v4 + 176);
      mem<u32>(v53 - 26608) = P(mem<u32>(v4 + 172));
      mem<u32>(v53 - 26604) = P(v55);
      v56 = mem<u32>(v4 + 184);
      mem<u32>(v53 - 26600) = P(mem<u32>(v4 + 180));
      mem<u32>(v53 - 26596) = P(v56);
      v57 = mem<u32>(v4 + 192);
      mem<u32>(v53 - 26592) = P(mem<u32>(v4 + 188));
      mem<u32>(v53 - 26588) = P(v57);
      v58 = mem<u32>(v4 + 200);
      mem<u32>(v53 - 26584) = P(mem<u32>(v4 + 196));
      mem<u32>(v53 - 26580) = P(v58);
      mem<u16>(G<s32>(0x805ABDF8) + 1940800) = P(mem<u32>(v4 + 52));
    }
    result = b_obj_disp_check(P((u8*)v4));
    if ( result )
    {
      result = btl_normal_disp( P((u8*)v4), P(mem<u32>(v3 + 40)), P(mem<u32>(v3 + 44)), P(mem<u32>(v3 + 48)));
      v59 = mem<u32>(v4 + 52);
      if ( v59 == 1 )
      {
        mem<u16>(mem<u32>(v3 + 168) + 8) = 0;
        mem<u16>(mem<u32>(v3 + 168) + 12) = P(mem<u16>(mem<u32>(v4 + 252) + 12));
        mem<u16>(mem<u32>(v3 + 168) + 14) = P(mem<u16>(mem<u32>(v4 + 252) + 14));
        set_chr_anim(P(mem<u32>(v3 + 168)));
        mul_matrix(P((u8*)(v4 + 156)), P((u8*)(mem<u32>(v4 + 252) + 2328)), P(v2 + 144));
        v60 = name2id("B_FERM01");
        disp_eob_extra( P(v2 + 144), P((u8*)(mem<u32>(v3 + 168) + 3864)), v60, v5, 20, 12, nullptr);
        result = G<s32>(0x805ABDF8) + 1966080;
        mem<u16>(G<s32>(0x805ABDF8) + 1940800) = 1;
      }
      else if ( v59 == 2 )
      {
        mem<u16>(mem<u32>(v3 + 172) + 8) = 0;
        mem<u16>(mem<u32>(v3 + 172) + 12) = P(mem<u16>(mem<u32>(v4 + 252) + 12));
        mem<u16>(mem<u32>(v3 + 172) + 14) = P(mem<u16>(mem<u32>(v4 + 252) + 14));
        set_chr_anim(P(mem<u32>(v3 + 172)));
        mul_matrix(P((u8*)(v4 + 156)), P((u8*)(mem<u32>(v4 + 252) + 2328)), P(v2 + 144));
        v61 = name2id("B_FERM02");
        disp_eob_extra( P(v2 + 144), P((u8*)(mem<u32>(v3 + 172) + 3864)), v61, v5, 20, 12, nullptr);
      }
      v62 = P(v2);
      v63 = P((u32*)v2);
      for ( i = 0; i < mem<s16>(v4 + 42800); ++i )
      {
        v65 = P((u32*)(G<s32>(0x805ABDF8) + 480 * (i + 1) + 1939456));
        v66 = 20 * (i + 1);
        v67 = mem<u32>(v65 + (1));
        at<u32>(v62, 192) = P(mem<u32>(v65));
        at<u32>(v62, 196) = P(v67);
        v68 = mem<u32>(v65 + (3));
        at<u32>(v62, 200) = P(mem<u32>(v65 + (2)));
        at<u32>(v62, 204) = P(v68);
        v69 = mem<u32>(v65 + (5));
        at<u32>(v62, 208) = P(mem<u32>(v65 + (4)));
        at<u32>(v62, 212) = P(v69);
        v70 = mem<u32>(v65 + (7));
        at<u32>(v62, 216) = P(mem<u32>(v65 + (6)));
        at<u32>(v62, 220) = P(v70);
        v71 = mem<u32>(v65 + (9));
        at<u32>(v62, 224) = P(mem<u32>(v65 + (8)));
        at<u32>(v62, 228) = P(v71);
        v72 = mem<u32>(v65 + (11));
        at<u32>(v62, 232) = P(mem<u32>(v65 + (10)));
        at<u32>(v62, 236) = P(v72);
        B_EM_SET_ANIM3( P(mem<u32>(v63 + (97))), mem<s16>(v4 + 2), mem<s16>(G<s32>(0x805ABDF8) + v66 + 1937928), mem<s16>(G<s32>(0x805ABDF8) + v66 + 1938040), 1);
        v73 = name2id("e20");
        disp_eob_extra( P(v62 + 192), P(mem<u32>(v63 + (97)) + 3864), v73, 0xFF808080, 18, 12, P(v2 + 384));
        result = v66 + 1940800;
        v74 = mem<s16>(G<s32>(0x805ABDF8) + v66 + 1940800);
        if ( v74 == 2 )
        {
          mem<u16>(mem<u32>(v63 + (101)) + 2 * (4)) = 0;
          mem<u16>(mem<u32>(v63 + (101)) + 2 * (6)) = P(mem<u16>(G<s32>(0x805ABDF8) + v66 + 1938040));
          mem<u16>(mem<u32>(v63 + (101)) + 2 * (7)) = 1;
          set_chr_anim(P(mem<u32>(v63 + (101))));
          mul_matrix(P(v62 + 192), P(mem<u32>(v63 + (97)) + 2328), P(v62 + 288));
          v76 = name2id("e20_m2");
          disp_eob_extra( P(v62 + 288), P(mem<u32>(v63 + (101)) + 3864), v76, 0xFF808080, 18, 12, P(v2 + 384));
        }
        else if ( v74 == 1 )
        {
          mem<u16>(mem<u32>(v63 + (99)) + 2 * (4)) = 0;
          mem<u16>(mem<u32>(v63 + (99)) + 2 * (6)) = P(mem<u16>(G<s32>(0x805ABDF8) + v66 + 1938040));
          mem<u16>(mem<u32>(v63 + (99)) + 2 * (7)) = 1;
          set_chr_anim(P(mem<u32>(v63 + (99))));
          mul_matrix(P(v62 + 192), P(mem<u32>(v63 + (97)) + 2328), P(v62 + 288));
          v75 = name2id("e20_m1");
          disp_eob_extra( P(v62 + 288), P(mem<u32>(v63 + (99)) + 3864), v75, 0xFF808080, 18, 12, P(v2 + 384));
        }
        v62 += 48;
        ++v63;
      }
    }
    if ( mem<u32>(v3 + 152) != 2 )
    {
      result = b_obj_disp_check(P((u8*)v4));
      if ( result )
        mem<u32>(v3 + 152) = 1;
      else
        mem<u32>(v3 + 152) = 0;
    }
  }
  return;
}

// 80134278 sub_80134278
s32 sub_80134278(s32 a1) {
    s32 result = 0;

  result = G<s32>(0x805ABDF8) + 43896 * mem<u32>(a1 + 156);
  if ( (mem<u32>(result + 572) & 8) == 0 )
  {
    result += 0x10000;
    mem<u16>(result - 22736) = 0;
  }
  return result;
}

// 801342AC sub_801342AC
u32* sub_801342AC(u32* a1) {
    s32 v1 = 0;
    s32 v2 = 0;
    u32* v3 = nullptr;
    u32* v4 = nullptr;
    u32* result = nullptr;

  v1 = mem<u32>(a1 + (39));
  v2 = G<s32>(0x805ABDF8);
  mem<u32>(a1 + (38)) = 2;
  v3 = P(mem<u32>(v2 + 43896 * v1 + 42652));
  mem<u32>(v3 + (1)) = 0;
  mem<u32>(v3) = 0;
  v4 = P((u32*)mem<u32>(a1 + (42)));
  mem<u32>(v4 + (1)) = 0;
  mem<u32>(v4) = 0;
  result = P((u32*)mem<u32>(a1 + (43)));
  mem<u32>(result + (1)) = 0;
  mem<u32>(result) = 0;
  return result;
}

// 801342FC em20_die_task__FP7task_st
void em20_die_task(task_st* t) {
    s8 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    u8* v7 = nullptr;

  v2 = t->at<u8>(25);
  result = 43896 * t->at<u32>(156);
  v4 = G<s32>(0x805ABDF8) + result;
  if ( v2 == 2 )
  {
    v7 = P((u8*)(G<s32>(0x805ABDF8) + result));
    --mem<u32>(G<s32>(0x805ABDF8) + 1921636);
    b_enemy_bonus(P(v7));
    ++t->at<u8>(25);
  }
  else if ( v2 < 2 )
  {
    if ( v2 )
    {
      if ( v2 >= 0 )
      {
        ++t->at<u32>(144);
        while ( 1 )
        {
          result = b_seq(P(&t->at<u8>(52)), P(t), P(t->at<u32>(156)));
          if ( !result )
            break;
          v5 = mem<s16>(result + 2);
          if ( v5 == 49 )
          {
            result = t->at<u8>(25);
            t->at<u8>(25) = P(result + 1);
            return;
          }
          if ( v5 == 71 )
          {
            v6 = mem<s16>(result + 4);
            if ( (u16)v6 )
            {
              if ( v6 == 1 )
                mem<u16>(v4 + 6) = 3;
            }
          }
        }
      }
    }
    else
    {
      mem<u16>(v4 + 42800) = 0;
      b_seq_init(P(&t->at<u8>(52)), P((gc<u8>(0x80350028))), P(t->at<u32>(164)));
      ++t->at<u8>(25);
    }
  }
  return;
}

// 80134434 em20_extra_open__FP7task_st
void em20_extra_open(task_st* t) {
    f64 v1 = 0;
    s32 v3 = 0;
    u64 v4 = 0;
    u64 v5 = 0;
    u64 v6 = 0;
    f64 v7 = 0;

  v1 = -1500.0f;
  v3 = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(156);
  mem<f32>(v3 + 64) = -1500.0f;
  mem<f32>(v3 + 76) = v1;
  v4 = name2id("B_FERM01");
  t->at<u32>(168) = P(alloc_chr_info(v4));
  v5 = name2id("B_FERM02");
  t->at<u32>(172) = P(alloc_chr_info(v5));
  mem<u16>(t->at<u32>(168) + 8) = 0;
  mem<u16>(t->at<u32>(168) + 12) = 0;
  mem<u16>(t->at<u32>(168) + 14) = 1;
  set_chr_anim(P(t->at<u32>(168)));
  mem<u16>(t->at<u32>(172) + 8) = 0;
  mem<u16>(t->at<u32>(172) + 12) = 0;
  mem<u16>(t->at<u32>(172) + 14) = 1;
  set_chr_anim(P(t->at<u32>(172)));
  v6 = name2id("B_FEDM00");
  mem<u32>(v3 + 42652) = P(alloc_chr_info(v6));
  mem<u16>(mem<u32>(v3 + 42652) + 8) = 0;
  mem<u16>(mem<u32>(v3 + 42652) + 12) = 0;
  mem<u16>(mem<u32>(v3 + 42652) + 14) = 1;
  set_chr_anim(P(mem<u32>(v3 + 42652)));
  v7 = 0.0f;
  t->at<u32>(152) = 1;
  make_efc(231, P(v3 + 156), P(&t->at<u8>(152)), P(v3 + 42600), P(t), v7, v7, v7, 1.0f);
  mem<u32>(v3 + 43820) = P(0x801342ACu);
  if ( t->at<u32>(156) == mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 17) + 3 )
    mem<u32>(v3 + 43788) = P(reinterpret_cast<u32>(&em20_die_task));
  t->at<u32>(176) = 1;
  mem<u32>(v3 + 43812) = P(0x80134278u);
  return;
}

// 801345D0 em21_ken_die_task__FP7task_st
void em21_ken_die_task(task_st* t) {
    u32* v1 = nullptr;

  v1 = P(t->at<u32>(240));
  mem<u32>(v1 + (1)) = 0;
  mem<u32>(v1) = 0;
  return kill_task(P(t));
}

// 80134600 em21_ken_task__FP7task_st
void em21_ken_task(task_st* t) {
    alignas(8) u8 frame_[2712] = {};  // original stack layout
    f32 (&v13)[3] = *reinterpret_cast<f32 (*)[3]>(frame_ + 8);
    MATRIX (&v14)[56] = *reinterpret_cast<MATRIX (*)[56]>(frame_ + 20);
    u8* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 result = 0;
    u8* v7 = nullptr;
    u8* v8 = nullptr;
    s32 i = 0;
    s32 v10 = 0;
    u8* v11 = nullptr;
    s32 j = 0;

  v2 = P(&t->at<u8>(24));
  v3 = G<s32>(0x805ABDF8);
  v4 = mem<u32>(t->at<u32>(12) + 156);
  t->at<u32>(136) = 1;
  v5 = v3 + 43896 * v4;
  if ( b_disp_task_kill_check(P((u8*)v5)) )
  {
    at<u32>(v2, 112) = 2;
    mem<u32>(t) = reinterpret_cast<u32>(&em21_ken_die_task);
    return;
  }
  else
  {
    result = b_obj_disp_check(P((u8*)v5));
    if ( !result )
      at<u32>(v2, 112) = 0;
    if ( at<u32>(v2, 112) )
    {
      v7 = P(v2);
      v8 = P((u8*)gc<u8>(0x803505D8));
      for ( i = 0; i < 2; ++i )
      {
        mul_matrix( P((u8*)(v5 + 156)), P((u8*)(mem<u32>(v5 + 252) + 48 * at<u32>(v2, 116) + 792)), P(v7 + 16));
        mul_matrix(P(v7 + 16), P((u8*)(at<u32>(v2, 216) + 48 * (i + 1) + 792)), P(v7 + 16));
        mul_matrix( P((u8*)(v5 + 156)), P((u8*)(mem<u32>(v5 + 252) + 48 * at<u32>(v2, 116) + 3864)), P(v14));
        rot_trans_vect(P(v8), P((u8*)v13), P(v14));
        trans_matrix2(v13[0], v13[1], v13[2], P(v7 + 16));
        v8 += 12;
        v7 += 48;
      }
      mul_matrix( P((u8*)(v5 + 156)), P((u8*)(mem<u32>(v5 + 252) + 48 * at<u32>(v2, 116) + 3864)), P(v14));
      if ( mem<u16>(v5 + 6) )
      {
        v10 = v5;
        v11 = P((u8*)gc<u8>(0x803505F0));
        for ( j = 0; j < 4; ++j )
        {
          rot_trans_vect(P(v11), P((u8*)(v10 + 42716)), P(v14));
          v11 += 12;
          v10 += 12;
        }
      }
    }
  }
  return;
}

// 801347A8 em21_ken_init_task__FP7task_st
void em21_ken_init_task(task_st* t) {
    alignas(8) u8 frame_[2712] = {};  // original stack layout
    f32 (&v13)[3] = *reinterpret_cast<f32 (*)[3]>(frame_ + 8);
    MATRIX (&v14)[56] = *reinterpret_cast<MATRIX (*)[56]>(frame_ + 20);
    u64 v2 = 0;
    u8* v3 = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 result = 0;
    u8* v8 = nullptr;
    u8* v9 = nullptr;
    s32 i = 0;
    s32 v11 = 0;
    u8* v12 = nullptr;

  v2 = name2id("b_sfdm00");
  t->at<u32>(240) = P(alloc_chr_info(v2));
  mem<u16>(t->at<u32>(240) + 8) = 0;
  mem<u16>(t->at<u32>(240) + 12) = 0;
  mem<u16>(t->at<u32>(240) + 14) = 1;
  set_chr_anim(P(t->at<u32>(240)));
  make_efc(105, P(&t->at<u8>(40)), P(&t->at<u8>(136)), 0, P(t), 0.0f, 0.0f, 0.0f, 1.0f);
  make_efc(105, P(&t->at<u8>(88)), P(&t->at<u8>(136)), 0, P(t), 0.0f, 0.0f, 0.0f, 1.0f);
  t->at<u32>(140) = 14;
  v3 = P(&t->at<u8>(24));
  mem<u32>(t) = reinterpret_cast<u32>(&em21_ken_task);
  v4 = G<s32>(0x805ABDF8);
  v5 = mem<u32>(t->at<u32>(12) + 156);
  t->at<u32>(136) = 1;
  v6 = v4 + 43896 * v5;
  if ( b_disp_task_kill_check(P((u8*)v6)) )
  {
    t->at<u32>(136) = 2;
    mem<u32>(t) = reinterpret_cast<u32>(&em21_ken_die_task);
    return;
  }
  else
  {
    result = b_obj_disp_check(P((u8*)v6));
    if ( !result )
      t->at<u32>(136) = 0;
    if ( t->at<u32>(136) )
    {
      v8 = P(&t->at<u8>(24));
      v9 = P((u8*)gc<u8>(0x803505D8));
      for ( i = 0; i < 2; ++i )
      {
        mul_matrix( P((u8*)(v6 + 156)), P((u8*)(mem<u32>(v6 + 252) + 48 * at<u32>(v3, 116) + 792)), P(v8 + 16));
        mul_matrix(P(v8 + 16), P((u8*)(at<u32>(v3, 216) + 48 * (i + 1) + 792)), P(v8 + 16));
        mul_matrix( P((u8*)(v6 + 156)), P((u8*)(mem<u32>(v6 + 252) + 48 * at<u32>(v3, 116) + 3864)), P(v14));
        rot_trans_vect(P(v9), P((u8*)v13), P(v14));
        trans_matrix2(v13[0], v13[1], v13[2], P(v8 + 16));
        v9 += 12;
        v8 += 48;
      }
      mul_matrix( P((u8*)(v6 + 156)), P((u8*)(mem<u32>(v6 + 252) + 48 * at<u32>(v3, 116) + 3864)), P(v14));
      if ( mem<u16>(v6 + 6) )
      {
        v11 = 0;
        v12 = P((u8*)gc<u8>(0x803505F0));
        do
        {
          rot_trans_vect(P(v12), P((u8*)(v6 + 42716)), P(v14));
          ++v11;
          v12 += 12;
          v6 += 12;
        }
        while ( v11 < 4 );
      }
    }
  }
  return;
}

// 801349EC em21_die_task__FP7task_st
void em21_die_task(task_st* t) {
    s8 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    u8* v7 = nullptr;

  v2 = t->at<u8>(25);
  result = 43896 * t->at<u32>(156);
  v4 = G<s32>(0x805ABDF8) + result;
  if ( v2 == 2 )
  {
    v7 = P((u8*)(G<s32>(0x805ABDF8) + result));
    --mem<u32>(G<s32>(0x805ABDF8) + 1921636);
    b_enemy_bonus(P(v7));
    ++t->at<u8>(25);
  }
  else if ( v2 < 2 )
  {
    if ( v2 )
    {
      if ( v2 >= 0 )
      {
        ++t->at<u32>(144);
        while ( 1 )
        {
          result = b_seq(P(&t->at<u8>(52)), P(t), P(t->at<u32>(156)));
          if ( !result )
            break;
          v5 = mem<s16>(result + 2);
          if ( v5 == 49 )
          {
            result = t->at<u8>(25);
            t->at<u8>(25) = P(result + 1);
            return;
          }
          if ( v5 == 71 )
          {
            v6 = mem<s16>(result + 4);
            if ( (u16)v6 )
            {
              if ( v6 == 1 )
                mem<u16>(v4 + 6) = 3;
            }
          }
        }
      }
    }
    else
    {
      if ( mem<u16>(v4 + 2) == 33 )
        b_seq_init(P(&t->at<u8>(52)), P((gc<u8>(0x80350498))), P(t->at<u32>(164)));
      else
        b_seq_init(P(&t->at<u8>(52)), P((gc<u8>(0x80350568))), P(t->at<u32>(164)));
      ++t->at<u8>(25);
    }
  }
  return;
}

// 80134B3C em21_extra_open__FP7task_st
void em21_extra_open(task_st* t) {
    s32 v2 = 0;
    s32 result = 0;

  v2 = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(156);
  b_make_task(em21_ken_init_task, P(t), 0x24270200u);
  result = mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 17);
  if ( t->at<u32>(156) == result + 3 )
  {
    mem<u32>(v2 + 43788) = P(reinterpret_cast<u32>(&em21_die_task));
    return;
  }
  return;
}

// 80134BD0 em22_skill184__FP7task_st
void em22_skill184(task_st* t) {
    s32 result = 0;
    s8 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    f64 v10 = 0;
    s32 v11 = 0;
    f64 v12 = 0;

  v3 = t->at<u8>(26);
  result = t->at<u32>(156);
  v4 = G<s32>(0x805ABDF8) + 43896 * result;
  v5 = mem<u32>(v4 + 144);
  v6 = G<s32>(0x805ABDF8) + 43896 * v5;
  if ( v3 == 1 )
  {
    while ( 1 )
    {
      result = b_seq(P(&t->at<u8>(52)), P(t), P(t->at<u32>(156)));
      v11 = result;
      if ( !result )
        break;
      v7 = mem<s16>(result + 2);
      if ( v7 == 49 )
      {
        ++t->at<u8>(26);
        break;
      }
      if ( v7 == 71 )
      {
        v8 = mem<s16>(result + 4);
        if ( v8 == 2 )
        {
          v10 = 10.0f;
          t->at<f32>(184) = -(f32)(10.0f * t->at<f32>(184));
          t->at<f32>(188) = -(f32)((f32)v10 * t->at<f32>(188));
          t->at<u32>(180) = 1;
        }
        else if ( v8 >= 2 )
        {
          if ( v8 < 4 )
          {
            t->at<u32>(180) = 0;
            mem<f32>(v6 + 72) = mem<f32>(v6 + 60);
            mem<f32>(v6 + 76) = mem<f32>(v6 + 64);
            mem<f32>(v6 + 80) = mem<f32>(v6 + 68);
            mem<u16>(v6 + 44) = 1;
            mem<u16>(v6 + 46) = 0;
            mem<u16>(v6 + 150) = -16384;
          }
        }
        else if ( mem<u16>(result + 4) )
        {
          if ( v8 >= 0 )
            t->at<u32>(180) = 0;
        }
        else
        {
          t->at<u32>(168) = P(mem<s16>(v6 + 232));
          t->at<u32>(172) = P(mem<s16>(mem<u32>(v6 + 252) + 12));
          t->at<u32>(176) = P(mem<s16>(mem<u32>(v6 + 252) + 14));
          mem<u16>(v6 + 150) = P(get_atan2( (f32)(mem<f32>(v4 + 72) - mem<f32>(v6 + 72)), (f32)(mem<f32>(v4 + 80) - mem<f32>(v6 + 80))));
          t->at<f32>(184) = (f32)(mem<f32>(v4 + 132) - mem<f32>(v6 + 72)) / (f32)((f64)(s32)(mem<s16>(v11 + 6)));
          v12 = mem<s16>(v11 + 6) ^ 0x80000000;
          t->at<f32>(188) = (f32)(mem<f32>(v4 + 140) - mem<f32>(v6 + 80)) / (f32)((f64)(s32)(((u32)(s64)(v12)) ^ 0x80000000));
          t->at<u32>(180) = 1;
        }
      }
    }
    if ( t->at<u32>(180) )
    {
      mem<f32>(v6 + 72) = mem<f32>(v6 + 72) + t->at<f32>(184);
      mem<f32>(v6 + 80) = mem<f32>(v6 + 80) + t->at<f32>(188);
      mem<f32>(v4 + 42600) = mem<f32>(v6 + 72) + mem<f32>(v6 + 84);
      mem<f32>(v4 + 42604) = mem<f32>(v6 + 76) + mem<f32>(v6 + 88);
      mem<f32>(v4 + 42608) = mem<f32>(v6 + 80) + mem<f32>(v6 + 92);
      return;
    }
  }
  else if ( v3 >= 1 )
  {
    if ( v3 < 3 && !t->at<u32>(160) )
    {
      result = b_get_judgment_cnt();
      if ( !result )
      {
        result = t->at<u8>(25) + 1;
        t->at<u8>(25) = P(result);
        t->at<u8>(26) = 0;
      }
    }
  }
  else if ( v3 >= 0 )
  {
    b_add_judgment_list2(result, v5, mem<s16>(v4 + 8), mem<s16>(v4 + 10), P(&t->at<u8>(52)), 100);
    mem<f32>(v4 + 132) = 800.0f + (f32)(mem<f32>(v4 + 72) + (f32)(mem<f32>(v6 + 204) + mem<f32>(v4 + 204)));
    mem<f32>(v4 + 136) = mem<f32>(v4 + 76);
    mem<f32>(v4 + 140) = mem<f32>(v4 + 80);
    ++t->at<u8>(26);
  }
  return;
}

// 80134ECC sub_80134ECC
s32 sub_80134ECC(s32 a1) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 result = 0;

  v2 = mem<u32>(a1 + 12);
  v3 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(v2 + 156);
  if ( b_disp_task_kill_check(P((u8*)v3)) )
    { kill_task(P((u32)a1)); return 0; }
  result = b_obj_disp_check(P((u8*)v3));
  if ( result )
  {
    result = btl_normal_disp( P((u8*)v3), P(mem<u32>(v2 + 40)), P(mem<u32>(v2 + 44)), P(mem<u32>(v2 + 48)));
    if ( mem<u32>(v3 + 52) )
      result = btl_normal_disp(P((u8*)v3), "e24_1", "e24_wak1", "e24_kag1");
  }
  if ( mem<u32>(v2 + 152) != 2 )
  {
    result = b_obj_disp_check(P((u8*)v3));
    if ( result )
      mem<u32>(v2 + 152) = 1;
    else
      mem<u32>(v2 + 152) = 0;
  }
  return result;
}

// 80134FB8 sub_80134FB8
u32* sub_80134FB8(s32 a1) {
    s32 v1 = 0;
    s32 v2 = 0;
    u32* v3 = nullptr;
    s32 v4 = 0;
    u32* v5 = nullptr;
    u32* v6 = nullptr;
    u32* v7 = nullptr;
    u32* v8 = nullptr;
    u32* v9 = nullptr;
    u32* v10 = nullptr;
    u32* v11 = nullptr;
    u32* v12 = nullptr;
    u32* result = nullptr;

  v1 = G<s32>(0x805ABDF8);
  v2 = 43896 * mem<u32>(a1 + 156);
  mem<u32>(a1 + 152) = 2;
  v3 = P((u32*)(v1 + v2));
  v4 = v1 + v2 + 0x10000;
  v5 = P(mem<u32>(v4 - 22884));
  v3 += 3;
  mem<u32>(v5 + (1)) = 0;
  mem<u32>(v5) = 0;
  v6 = P(mem<u32>(v4 - 22880));
  mem<u32>(v6 + (1)) = 0;
  mem<u32>(v6) = 0;
  v7 = P(mem<u32>(v4 - 22876));
  mem<u32>(v7 + (1)) = 0;
  mem<u32>(v7) = 0;
  v8 = P((u32*)mem<u32>(v3 + (10663)));
  mem<u32>(v8 + (1)) = 0;
  mem<u32>(v8) = 0;
  v9 = P((u32*)mem<u32>(v3 + (10664)));
  mem<u32>(v9 + (1)) = 0;
  mem<u32>(v9) = 0;
  v10 = P((u32*)mem<u32>(v3 + (10665)));
  v3 += 3;
  mem<u32>(v10 + (1)) = 0;
  mem<u32>(v10) = 0;
  v11 = P((u32*)mem<u32>(v3 + (10663)));
  mem<u32>(v11 + (1)) = 0;
  mem<u32>(v11) = 0;
  v12 = P((u32*)mem<u32>(v3 + (10664)));
  mem<u32>(v12 + (1)) = 0;
  mem<u32>(v12) = 0;
  result = P((u32*)mem<u32>(v3 + (10665)));
  mem<u32>(result + (1)) = 0;
  mem<u32>(result) = 0;
  return result;
}

// 80135060 em22_die_task__FP7task_st
void em22_die_task(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = (s8)mem<u8>(a1 + 25);
  v3 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(a1 + 156);
  if ( v2 == 1 )
  {
    ++mem<u32>(a1 + 144);
    while ( 1 )
    {
      a1 = P((u32)b_seq(P(&t->at<u8>(52)), P(t), P(t->at<u32>(156))));
      if ( !a1 )
        break;
      v4 = mem<s16>(a1 + 2);
      if ( v4 == 49 )
      {
        a1 = P((u32)t->at<u8>(25));
        t->at<u8>(25) = P((u8)a1 + 1);
        return;
      }
      if ( v4 == 71 )
      {
        v5 = mem<s16>(a1 + 4);
        if ( (u16)v5 )
        {
          if ( v5 == 1 )
            mem<u16>(v3 + 6) = 3;
        }
        else
        {
          mem<u16>(v3) |= 0x10u;
        }
      }
    }
  }
  else if ( v2 >= 1 )
  {
    if ( v2 < 3 )
    {
      mem<u16>(v3) = 0;
      --mem<u32>(G<s32>(0x805ABDF8) + 1921636);
      --mem<u32>(G<s32>(0x805ABDF8) + 614696);
      ++mem<u32>(G<s32>(0x805ABDF8) + 614700);
      enemy_close(P(a1));
      b_enemy_bonus(P((u8*)v3));
      return kill_task(P(t));
    }
  }
  else if ( v2 >= 0 )
  {
    b_seq_init(P(a1 + 52), P((gc<u8>(0x80350910))), P(mem<u32>(a1 + 164)));
    ++t->at<u8>(25);
  }
  return;
}

// 801351D4 em22_extra_open__FP7task_st
void em22_extra_open(task_st* t) {
    u32* v2 = nullptr;
    u32* v3 = nullptr;
    u32* v4 = nullptr;
    s32 v5 = 0;
    u64 v6 = 0;
    s32 v7 = 0;
    u32* v8 = nullptr;
    f64 v9 = 0;

  v2 = P((u32*)(G<s32>(0x805ABDF8) + 43896 * t->at<u32>(156)));
  mem<u32>(v2 + (13)) = 1;
  if ( t->at<u32>(156) == mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 17) + 3 )
    mem<u32>(v2 + (10947)) = P(reinterpret_cast<u32>(&em22_die_task));
  v3 = P(v2);
  v4 = P((gc<u8>(0x803509B0)));
  v5 = 0;
  do
  {
    v6 = name2id(P(mem<u32>(v4)));
    ++v5;
    mem<u32>(v3 + (10663)) = P(alloc_chr_info(v6));
    ++v4;
    ++v3;
  }
  while ( v5 < 9 );
  v7 = 0;
  v8 = P(v2);
  do
  {
    mem<u16>(mem<u32>(v8 + (10663)) + 8) = 0;
    mem<u16>(mem<u32>(v8 + (10663)) + 12) = 0;
    mem<u16>(mem<u32>(v8 + (10663)) + 14) = 1;
    set_chr_anim(P((u8*)mem<u32>(v8 + (10663))));
    ++v7;
    ++v8;
  }
  while ( v7 < 9 );
  v9 = 0.0f;
  t->at<u32>(152) = 1;
  make_efc(222, P(v2 + 39), P(&t->at<u8>(152)), P(v2 + 10650), P(t), v9, v9, v9, 1.0f);
  mem<u32>(v2 + (10955)) = P(0x80134FB8u);
  return;
}

// 80135314 em23_skill191__FP7task_st
void em23_skill191(task_st* t) {
    s32 result = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    f32* v8 = nullptr;
    f64 v9 = 0;
    f64 v10 = 0;
    f32* v11 = nullptr;
    f64 v12 = 0;
    f64 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    f32* v16 = nullptr;
    f64 v17 = 0;
    f64 v18 = 0;

  result = t->at<u8>(26);
  if ( (s8)result == 1 )
  {
    while ( 1 )
    {
      result = b_seq(P(&t->at<u8>(52)), P(t), P(t->at<u32>(156)));
      if ( !result )
        break;
      v5 = mem<s16>(result + 2);
      if ( v5 == 49 )
      {
        ++t->at<u8>(26);
        break;
      }
      if ( v5 == 71 )
      {
        if ( mem<u16>(result + 4) == 1 )
        {
          if ( mem<u32>(G<s32>(0x805ABDF8) + 614696) == 1 )
          {
            v8 = P((f32*)((char*)mem<u32>(gc<u8>(0x80335394) + 4 * (mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 16) - 1)) + 12 * t->at<u32>(156) - 48));
            v9 = mem<f32>(v8);
            v10 = mem<f32>(v8 + (2));
            unit_matrix(P(&t->at<u8>(168)));
            trans_matrix(v9, -10.0f, v10, P(&t->at<u8>(168)));
            make_efc(136, P(&t->at<u8>(168)), P(&t->at<u8>(152)), 0, P(t), 0.0f, 0.0f, 0.0f, 1.0f);
            v11 = P((f32*)((char*)mem<u32>(gc<u8>(0x80335394) + 4 * (mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 16) - 1)) + 12 * t->at<u32>(156) - 24));
            v12 = mem<f32>(v11);
            v13 = mem<f32>(v11 + (2));
            unit_matrix(P(&t->at<u8>(216)));
            trans_matrix(v12, -10.0f, v13, P(&t->at<u8>(216)));
            make_efc(136, P(&t->at<u8>(216)), P(&t->at<u8>(152)), 0, P(t), 0.0f, 0.0f, 0.0f, 1.0f);
            if ( t->at<s32>(160) < 130 )
              t->at<u32>(160) = 130;
          }
          else
          {
            v14 = t->at<u32>(156);
            v15 = v14 + 1;
            if ( !mem<u16>(G<s32>(0x805ABDF8) + 43896 * (v14 - 1)) )
              v15 = v14 - 1;
            v16 = P((f32*)((char*)mem<u32>(gc<u8>(0x80335394) + 4 * (mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 16) - 1)) + 12 * v15 - 36));
            v17 = mem<f32>(v16);
            v18 = mem<f32>(v16 + (2));
            unit_matrix(P(&t->at<u8>(168)));
            trans_matrix(v17, -10.0f, v18, P(&t->at<u8>(168)));
            make_efc(136, P(&t->at<u8>(168)), P(&t->at<u8>(152)), 0, P(t), 0.0f, 0.0f, 0.0f, 1.0f);
            if ( t->at<s32>(160) < 130 )
              t->at<u32>(160) = 130;
          }
          b_stream_start(507);
        }
        else if ( !mem<u16>(result + 4) )
        {
          if ( mem<u32>(G<s32>(0x805ABDF8) + 614696) == 1 )
          {
            game_rand();
            b_enemy_add2(P(t), P(t->at<u32>(156) - 1), mem<s16>(gc<u8>(0x805AB918)));
            game_rand();
            b_enemy_add2(P(t), P(t->at<u32>(156) + 1), mem<s16>(gc<u8>(0x805AB918)));
          }
          else
          {
            v6 = t->at<u32>(156);
            v7 = v6 + 1;
            if ( !mem<u16>(G<s32>(0x805ABDF8) + 43896 * (v6 - 1)) )
              v7 = v6 - 1;
            game_rand();
            b_enemy_add2(P(t), v7, mem<s16>(gc<u8>(0x805AB918)));
          }
        }
      }
    }
  }
  else if ( (s8)result >= 1 )
  {
    if ( (s8)result < 3 && !t->at<u32>(160) )
    {
      result = b_get_judgment_cnt();
      if ( !result )
      {
        result = t->at<u8>(25) + 1;
        t->at<u8>(25) = P(result);
        t->at<u8>(26) = 0;
      }
    }
  }
  else if ( (result & 0x80u) == 0 )
  {
    t->at<u8>(26) = P(result + 1);
  }
  return;
}

// 801356B0 em23_die_task__FP7task_st
void em23_die_task(task_st* t) {
    s8 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    u8* v7 = nullptr;

  v2 = t->at<u8>(25);
  result = 43896 * t->at<u32>(156);
  v4 = G<s32>(0x805ABDF8) + result;
  if ( v2 == 2 )
  {
    v7 = P((u8*)(G<s32>(0x805ABDF8) + result));
    --mem<u32>(G<s32>(0x805ABDF8) + 1921636);
    b_enemy_bonus(P(v7));
    ++t->at<u8>(25);
  }
  else if ( v2 < 2 )
  {
    if ( v2 )
    {
      if ( v2 >= 0 )
      {
        ++t->at<u32>(144);
        while ( 1 )
        {
          result = b_seq(P(&t->at<u8>(52)), P(t), P(t->at<u32>(156)));
          if ( !result )
            break;
          v5 = mem<s16>(result + 2);
          if ( v5 == 49 )
          {
            result = t->at<u8>(25);
            t->at<u8>(25) = P(result + 1);
            return;
          }
          if ( v5 == 71 )
          {
            v6 = mem<s16>(result + 4);
            if ( (u16)v6 )
            {
              if ( v6 == 1 )
                mem<u16>(v4 + 6) = 3;
            }
          }
        }
      }
    }
    else
    {
      b_seq_init(P(&t->at<u8>(52)), P((gc<u8>(0x80350C38))), P(t->at<u32>(164)));
      ++t->at<u8>(25);
    }
  }
  return;
}

// 801357DC sub_801357DC
s32 sub_801357DC(s32 a1) {
    s32 v1 = 0;
    s32 result = 0;

  v1 = mem<u32>(a1 + 156);
  result = G<s32>(0x805ABDF8) + 43896 * v1;
  if ( v1 == mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 17) + 3 )
  {
    result += 0x10000;
    mem<u32>(result - 21748) = P(reinterpret_cast<u32>(&em23_die_task));
  }
  return result;
}

// 80135824 em24_skill185__FP7task_st
void em24_skill185(task_st* t) {
    s8 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    u32* enemy_dat__Fi = nullptr;
    u32* v8 = nullptr;
    s32* v9 = nullptr;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    u32* v14 = nullptr;
    s32* v15 = nullptr;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    s32 v25 = 0;
    u32* v26 = nullptr;
    s32* v27 = nullptr;
    s32 v28 = 0;
    s32 v29 = 0;
    s32 v30 = 0;
    s32 v31 = 0;
    s32 v32 = 0;
    s32 v33 = 0;
    s32 v34 = 0;
    s32 v35 = 0;
    s32 v36 = 0;
    s32 v37 = 0;
    s32 v38 = 0;
    s32 v39 = 0;

  v2 = t->at<u8>(26);
  result = 43896 * t->at<u32>(156);
  v4 = G<s32>(0x805ABDF8) + result;
  if ( v2 == 1 )
  {
    while ( 1 )
    {
      result = b_seq(P(&t->at<u8>(52)), P(t), P(t->at<u32>(156)));
      if ( !result )
        break;
      if ( mem<u16>(result + 2) == 49 )
      {
        result = t->at<u8>(26);
        t->at<u8>(26) = P(result + 1);
        return;
      }
    }
  }
  else if ( v2 >= 1 )
  {
    if ( v2 < 3 )
    {
      set_string_dic(12, 1, mem<s16>(v4 + 2));
      b_mess_entry(P(t->at<u32>(156)), 0, 137, 1);
      result = t->at<u8>(25) + 1;
      t->at<u8>(25) = P(result);
      t->at<u8>(26) = 0;
    }
  }
  else if ( v2 >= 0 )
  {
    v5 = 0;
    v6 = 0;
    while ( v5 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
    {
      b_add_judgment_list( P(t->at<u32>(156)), P(mem<u32>(G<s32>(0x805ABDF8) + v6 + 614724)), mem<s16>(v4 + 8), mem<s16>(v4 + 10), P(&t->at<u8>(52)), 100);
      v6 += 4;
      ++v5;
    }
    mem<u32>(v4 + 312) = P(b_get_base_time(P((u8*)v4)));
    b_format(P((u8*)v4));
    mem<u16>(v4 + 2) = 36;
    enemy_dat__Fi = P((u32*)get_enemy_dat(36));
    v8 = P((u32*)(v4 + 42820));
    v9 = P(enemy_dat__Fi - 1);
    v10 = 29;
    do
    {
      v11 = mem<s32>(v9 + (1));
      v9 += 2;
      v12 = mem<s32>(v9);
      mem<u32>(v8 + (1)) = P(v11);
      v8 += 2;
      mem<u32>(v8) = P(v12);
      --v10;
    }
    while ( v10 );
    v13 = mem<u32>(enemy_dat__Fi + (59));
    v14 = P((u32*)(v4 + 43116));
    v15 = P(enemy_dat__Fi + 73);
    mem<u32>(v4 + 43056) = P(mem<u32>(enemy_dat__Fi + (58)));
    mem<u32>(v4 + 43060) = P(v13);
    v16 = mem<u32>(enemy_dat__Fi + (61));
    mem<u32>(v4 + 43064) = P(mem<u32>(enemy_dat__Fi + (60)));
    mem<u32>(v4 + 43068) = P(v16);
    v17 = mem<u32>(enemy_dat__Fi + (63));
    mem<u32>(v4 + 43072) = P(mem<u32>(enemy_dat__Fi + (62)));
    mem<u32>(v4 + 43076) = P(v17);
    v18 = mem<u32>(enemy_dat__Fi + (65));
    mem<u32>(v4 + 43080) = P(mem<u32>(enemy_dat__Fi + (64)));
    mem<u32>(v4 + 43084) = P(v18);
    v19 = mem<u32>(enemy_dat__Fi + (67));
    mem<u32>(v4 + 43088) = P(mem<u32>(enemy_dat__Fi + (66)));
    mem<u32>(v4 + 43092) = P(v19);
    v20 = mem<u32>(enemy_dat__Fi + (69));
    mem<u32>(v4 + 43096) = P(mem<u32>(enemy_dat__Fi + (68)));
    mem<u32>(v4 + 43100) = P(v20);
    v21 = mem<u32>(enemy_dat__Fi + (71));
    mem<u32>(v4 + 43104) = P(mem<u32>(enemy_dat__Fi + (70)));
    mem<u32>(v4 + 43108) = P(v21);
    v22 = mem<u32>(enemy_dat__Fi + (73));
    mem<u32>(v4 + 43112) = P(mem<u32>(enemy_dat__Fi + (72)));
    mem<u32>(v4 + 43116) = P(v22);
    v23 = 13;
    do
    {
      v24 = mem<s32>(v15 + (1));
      v15 += 2;
      v25 = mem<s32>(v15);
      mem<u32>(v14 + (1)) = P(v24);
      v14 += 2;
      mem<u32>(v14) = P(v25);
      --v23;
    }
    while ( v23 );
    v26 = P((u32*)(v4 + 43220));
    v27 = P(enemy_dat__Fi + 99);
    v28 = 60;
    do
    {
      v29 = mem<s32>(v27 + (1));
      v27 += 2;
      v30 = mem<s32>(v27);
      mem<u32>(v26 + (1)) = P(v29);
      v26 += 2;
      mem<u32>(v26) = P(v30);
      --v28;
    }
    while ( v28 );
    mem<u32>(v4 + 324) = P(mem<u32>(enemy_dat__Fi));
    mem<u32>(v4 + 328) = P(mem<u32>(enemy_dat__Fi + (1)));
    mem<u32>(v4 + 332) = P(mem<u32>(enemy_dat__Fi + (2)));
    mem<u32>(v4 + 336) = P(mem<u32>(enemy_dat__Fi + (3)));
    mem<u32>(v4 + 340) = P(mem<u32>(enemy_dat__Fi + (4)));
    mem<u32>(v4 + 344) = P(mem<u32>(enemy_dat__Fi + (5)));
    mem<u32>(v4 + 348) = P(mem<u32>(enemy_dat__Fi + (6)));
    mem<u32>(v4 + 352) = P(mem<u32>(enemy_dat__Fi + (7)));
    mem<u32>(v4 + 356) = P(mem<u32>(enemy_dat__Fi + (8)));
    mem<u32>(v4 + 360) = P(mem<u32>(enemy_dat__Fi + (9)));
    mem<u32>(v4 + 364) = P(mem<u32>(enemy_dat__Fi + (10)));
    mem<u32>(v4 + 368) = P(mem<u32>(enemy_dat__Fi + (11)));
    mem<u32>(v4 + 372) = P(mem<u32>(enemy_dat__Fi + (12)));
    mem<u32>(v4 + 376) = P(mem<u32>(enemy_dat__Fi + (13)));
    mem<u32>(v4 + 380) = P(mem<u32>(enemy_dat__Fi + (14)));
    mem<u32>(v4 + 384) = P(mem<u32>(enemy_dat__Fi + (15)));
    mem<u32>(v4 + 388) = P(mem<u32>(enemy_dat__Fi + (16)));
    mem<u32>(v4 + 392) = P(mem<u32>(enemy_dat__Fi + (17)));
    mem<u32>(v4 + 396) = P(mem<u32>(enemy_dat__Fi + (18)));
    mem<u32>(v4 + 400) = P(mem<u32>(enemy_dat__Fi + (19)));
    mem<u32>(v4 + 404) = P(mem<u32>(enemy_dat__Fi + (20)));
    mem<u32>(v4 + 408) = P(mem<u32>(enemy_dat__Fi + (21)));
    mem<u32>(v4 + 412) = P(mem<u32>(enemy_dat__Fi + (22)));
    v31 = mem<u32>(enemy_dat__Fi + (24));
    mem<u32>(v4 + 416) = P(mem<u32>(enemy_dat__Fi + (23)));
    mem<u32>(v4 + 420) = P(v31);
    v32 = mem<u32>(enemy_dat__Fi + (26));
    mem<u32>(v4 + 424) = P(mem<u32>(enemy_dat__Fi + (25)));
    mem<u32>(v4 + 428) = P(v32);
    v33 = mem<u32>(enemy_dat__Fi + (28));
    mem<u32>(v4 + 432) = P(mem<u32>(enemy_dat__Fi + (27)));
    mem<u32>(v4 + 436) = P(v33);
    mem<u32>(v4 + 440) = P(mem<u32>(enemy_dat__Fi + (29)));
    v34 = mem<u32>(enemy_dat__Fi + (31));
    mem<u32>(v4 + 444) = P(mem<u32>(enemy_dat__Fi + (30)));
    mem<u32>(v4 + 448) = P(v34);
    v35 = mem<u32>(enemy_dat__Fi + (33));
    mem<u32>(v4 + 452) = P(mem<u32>(enemy_dat__Fi + (32)));
    mem<u32>(v4 + 456) = P(v35);
    v36 = mem<u32>(enemy_dat__Fi + (35));
    mem<u32>(v4 + 460) = P(mem<u32>(enemy_dat__Fi + (34)));
    mem<u32>(v4 + 464) = P(v36);
    v37 = mem<u32>(enemy_dat__Fi + (37));
    mem<u32>(v4 + 468) = P(mem<u32>(enemy_dat__Fi + (36)));
    mem<u32>(v4 + 472) = P(v37);
    v38 = mem<u32>(enemy_dat__Fi + (39));
    mem<u32>(v4 + 476) = P(mem<u32>(enemy_dat__Fi + (38)));
    mem<u32>(v4 + 480) = P(v38);
    v39 = mem<u32>(enemy_dat__Fi + (41));
    mem<u32>(v4 + 484) = P(mem<u32>(enemy_dat__Fi + (40)));
    mem<u32>(v4 + 488) = P(v39);
    mem<u32>(v4 + 492) = P(mem<u32>(enemy_dat__Fi + (42)));
    mem<u32>(v4 + 496) = P(mem<u32>(enemy_dat__Fi + (43)));
    mem<u32>(v4 + 500) = P(mem<u32>(enemy_dat__Fi + (44)));
    mem<u32>(v4 + 504) = P(mem<u32>(enemy_dat__Fi + (45)));
    mem<u32>(v4 + 508) = P(mem<u32>(enemy_dat__Fi + (47)));
    mem<u32>(v4 + 552) = P(b_state_check(P(mem<u32>(enemy_dat__Fi + (71)))));
    mem<u32>(v4 + 568) = P(mem<u32>(enemy_dat__Fi + (72)));
    ngplus_enemy_setup((u32)v4);  // port: New Game+ enemies
    mem<u32>(v4 + 572) = P(mem<u32>(enemy_dat__Fi + (73)));
    difficulty_enemy_setup((u32)v4);  // port: difficulty
    ++mem<u32>(G<s32>(0x805ABDF8) + 614564);
    ++t->at<u8>(26);
  }
  return;
}

// 80135C3C em25_skill196__FP7task_st
void em25_skill196(task_st* t) {
    u8* v2 = nullptr;
    s8 v3 = 0;
    s32 result = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    f32* v13 = nullptr;
    f32* v14 = nullptr;
    f32* v15 = nullptr;
    f32* v16 = nullptr;
    s32 v17 = 0;
    s32 v18 = 0;

  v2 = P(&t->at<u8>(24));
  v3 = t->at<u8>(26);
  result = 43896 * t->at<u32>(156);
  v5 = G<s32>(0x805ABDF8) + result;
  if ( v3 == 1 )
  {
    while ( 1 )
    {
      result = b_seq(P(v2 + 28), P(t), at<u32>(v2, 132));
      if ( !result )
        break;
      v8 = mem<s16>(result + 2);
      if ( v8 == 49 )
      {
        ++v2[2];
        break;
      }
      if ( v8 == 71 )
      {
        v9 = mem<s16>(result + 4);
        if ( v9 == 2 )
        {
          at<u32>(v2, 148) = 0;
          v13 = P((f32*)G<s32>(0x805ABDF8));
          if ( mem<u16>(G<s32>(0x805ABDF8)) )
          {
            mem<f32>(G<s32>(0x805ABDF8) + 72) = mem<f32>(G<s32>(0x805ABDF8) + 60);
            mem<f32>(v13 + (19)) = mem<f32>(v13 + (16));
            mem<f32>(v13 + (20)) = mem<f32>(v13 + (17));
          }
          v14 = P((f32*)(G<s32>(0x805ABDF8) + 43896));
          if ( mem<u16>(G<s32>(0x805ABDF8) + 43896) )
          {
            mem<f32>(G<s32>(0x805ABDF8) + 43968) = mem<f32>(G<s32>(0x805ABDF8) + 43956);
            mem<f32>(v14 + (19)) = mem<f32>(v14 + (16));
            mem<f32>(v14 + (20)) = mem<f32>(v14 + (17));
          }
          v15 = P((f32*)(G<s32>(0x805ABDF8) + 87792));
          if ( mem<u16>(G<s32>(0x805ABDF8) + 87792) )
          {
            mem<f32>(G<s32>(0x805ABDF8) + 87864) = mem<f32>(G<s32>(0x805ABDF8) + 87852);
            mem<f32>(v15 + (19)) = mem<f32>(v15 + (16));
            mem<f32>(v15 + (20)) = mem<f32>(v15 + (17));
          }
        }
        else if ( v9 == 1 )
        {
          v10 = 3000.0f;
          at<u32>(v2, 148) = 1;
          v11 = 140.0f;
          v12 = 15.0f;
          at<f32>(v2, 152) = (f32)((f32)v10 - mem<f32>(G<s32>(0x805ABDF8) + 72)) / 140.0f;
          at<f32>(v2, 156) = v12;
          at<f32>(v2, 160) = (f32)-mem<f32>(G<s32>(0x805ABDF8) + 80) / (f32)v11;
          at<f32>(v2, 164) = (f32)((f32)v10 - mem<f32>(G<s32>(0x805ABDF8) + 43968)) / (f32)v11;
          at<f32>(v2, 168) = v12;
          at<f32>(v2, 172) = (f32)-mem<f32>(G<s32>(0x805ABDF8) + 43976) / (f32)v11;
          at<f32>(v2, 176) = (f32)((f32)v10 - mem<f32>(G<s32>(0x805ABDF8) + 87864)) / (f32)v11;
          at<f32>(v2, 180) = v12;
          at<f32>(v2, 184) = (f32)-mem<f32>(G<s32>(0x805ABDF8) + 87872) / (f32)v11;
        }
      }
    }
    if ( at<u32>(v2, 148) )
    {
      v16 = P((f32*)v2);
      v17 = 0;
      v18 = 3;
      do
      {
        if ( mem<u16>(G<s32>(0x805ABDF8) + v17) )
        {
          mem<f32>(G<s32>(0x805ABDF8) + v17 + 72) = mem<f32>(G<s32>(0x805ABDF8) + v17 + 72) + mem<f32>(v16 + (38));
          mem<f32>(G<s32>(0x805ABDF8) + v17 + 76) = mem<f32>(G<s32>(0x805ABDF8) + v17 + 76) + mem<f32>(v16 + (39));
          result = G<s32>(0x805ABDF8);
          mem<f32>(G<s32>(0x805ABDF8) + v17 + 80) = mem<f32>(G<s32>(0x805ABDF8) + v17 + 80) + mem<f32>(v16 + (40));
        }
        v16 += 3;
        v17 += 43896;
        --v18;
      }
      while ( v18 );
    }
  }
  else if ( v3 >= 1 )
  {
    if ( v3 < 3 && !at<u32>(v2, 136) )
    {
      result = b_get_judgment_cnt();
      if ( !result )
      {
        result = v2[1] + 1;
        v2[1] = result;
        v2[2] = 0;
      }
    }
  }
  else if ( v3 >= 0 )
  {
    v6 = 0;
    v7 = 0;
    while ( v6 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
    {
      b_add_judgment_list( at<u32>(v2, 132), P(mem<u32>(G<s32>(0x805ABDF8) + v7 + 614724)), mem<s16>(v5 + 8), mem<s16>(v5 + 10), P(v2 + 28), 100);
      v7 += 4;
      ++v6;
    }
    ++v2[2];
  }
  return;
}

// 80135F70 em25_disp_task__FP7task_st
void em25_disp_task(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    u8* v4 = nullptr;
    u16* v5 = nullptr;
    u16* v6 = nullptr;
    s32 result = 0;

  v2 = t->at<u32>(12);
  v3 = mem<u32>(v2 + 156);
  v4 = P((u8*)(G<s32>(0x805ABDF8) + 43896 * v3));
  v5 = P((u16*)(G<s32>(0x805ABDF8) + 43896 * (v3 - 1)));
  v6 = P((u16*)(G<s32>(0x805ABDF8) + 43896 * (v3 + 1)));
  if ( b_disp_task_kill_check(P(v4)) )
    return kill_task(P(t));
  result = b_obj_disp_check(P(v4));
  if ( result )
    result = btl_normal_disp(P(v4), P(mem<u32>(v2 + 40)), P(mem<u32>(v2 + 44)), P(mem<u32>(v2 + 48)));
  if ( mem<u32>(v2 + 168) != 4 )
  {
    result = 0;
    if ( mem<u16>(v5 + (2)) == 1 )
      result = (mem<u16>(v5) & 0x10) == 0;
    if ( mem<u16>(v6 + (2)) == 1 && (mem<u16>(v6) & 0x10) == 0 )
      result |= 2u;
    mem<u32>(v2 + 168) = P(result);
  }
  return;
}

// 80136058 sub_80136058
u32* sub_80136058(s32 a1) {
    s32 v1 = 0;
    s32 v2 = 0;
    u32* v3 = nullptr;
    u32* v4 = nullptr;
    u32* result = nullptr;

  v1 = mem<u32>(a1 + 156);
  v2 = G<s32>(0x805ABDF8);
  mem<u32>(a1 + 168) = 4;
  v3 = P(mem<u32>(v2 + 43896 * v1 + 42652));
  mem<u32>(v3 + (1)) = 0;
  mem<u32>(v3) = 0;
  v4 = P(mem<u32>(v2 + 43896 * v1 + 42656));
  mem<u32>(v4 + (1)) = 0;
  mem<u32>(v4) = 0;
  result = P(mem<u32>(v2 + 43896 * v1 + 42660));
  mem<u32>(result + (1)) = 0;
  mem<u32>(result) = 0;
  return result;
}

// 801360A8 em25_extra_open__FP7task_st
void em25_extra_open(task_st* t) {
    s32 v2 = 0;
    u32* v3 = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;
    u64 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    f64 v9 = 0;

  v2 = 0;
  v3 = P((gc<u8>(0x803511E8)));
  v4 = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(156);
  v5 = v4;
  do
  {
    v6 = name2id(P(mem<u32>(v3)));
    ++v2;
    mem<u32>(v5 + 42652) = P(alloc_chr_info(v6));
    ++v3;
    v5 += 4;
  }
  while ( v2 < 3 );
  v7 = 0;
  v8 = v4;
  do
  {
    mem<u16>(mem<u32>(v8 + 42652) + 8) = 0;
    mem<u16>(mem<u32>(v8 + 42652) + 12) = 0;
    mem<u16>(mem<u32>(v8 + 42652) + 14) = 1;
    set_chr_anim(P(mem<u32>(v8 + 42652)));
    ++v7;
    v8 += 4;
  }
  while ( v7 < 3 );
  if ( mem<u16>(v4 + 2) == 37 )
  {
    b_enemy_add2(P(t), P(t->at<u32>(156) - 1), 30);
    b_enemy_add2(P(t), P(t->at<u32>(156) + 1), 29);
  }
  else
  {
    b_enemy_add2(P(t), P(t->at<u32>(156) - 1), 30);
  }
  v9 = 0.0f;
  t->at<u32>(168) = 0;
  make_efc(522, P(v4 + 156), P(&t->at<u8>(168)), P(v4 + 42600), P(t), v9, v9, v9, 1.0f);
  mem<u32>(v4 + 43820) = P(0x80136058u);
  return;
}

// 801361F8 em26_die_task__FP7task_st
void em26_die_task(task_st* t) {
    s8 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    u8* v7 = nullptr;

  v2 = t->at<u8>(25);
  result = 43896 * t->at<u32>(156);
  v4 = G<s32>(0x805ABDF8) + result;
  if ( v2 == 2 )
  {
    v7 = P((u8*)(G<s32>(0x805ABDF8) + result));
    --mem<u32>(G<s32>(0x805ABDF8) + 1921636);
    b_enemy_bonus(P(v7));
    ++t->at<u8>(25);
  }
  else if ( v2 < 2 )
  {
    if ( v2 )
    {
      if ( v2 >= 0 )
      {
        ++t->at<u32>(144);
        while ( 1 )
        {
          result = b_seq(P(&t->at<u8>(52)), P(t), P(t->at<u32>(156)));
          if ( !result )
            break;
          v5 = mem<s16>(result + 2);
          if ( v5 == 49 )
          {
            result = t->at<u8>(25);
            t->at<u8>(25) = P(result + 1);
            return;
          }
          if ( v5 == 71 )
          {
            v6 = mem<s16>(result + 4);
            if ( (u16)v6 )
            {
              if ( v6 == 1 )
                mem<u16>(v4 + 6) = 3;
            }
          }
        }
      }
    }
    else
    {
      b_seq_init(P(&t->at<u8>(52)), P((gc<u8>(0x803514C8))), P(t->at<u32>(164)));
      ++t->at<u8>(25);
    }
  }
  return;
}

// 80136324 sub_80136324
s32 sub_80136324(s32 a1) {
    f64 v1 = 0;
    s32 v2 = 0;
    s32 v3 = 0;
    s32 result = 0;

  v1 = -1000.0f;
  v2 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(a1 + 156);
  mem<f32>(v2 + 72) = -1000.0f;
  mem<f32>(v2 + 60) = v1;
  v3 = mem<u32>(a1 + 156);
  result = mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 17);
  if ( v3 == result + 3 )
  {
    mem<u32>(v2 + 43788) = P(reinterpret_cast<u32>(&em26_die_task));
    return v2 + 0x10000;
  }
  return result;
}

// 80136380 em_skill061__FP7task_st
void em_skill061(task_st* t) {
    s8 v2 = 0;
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

  v2 = t->at<u8>(26);
  result = 43896 * t->at<u32>(156);
  v4 = G<s32>(0x805ABDF8) + result;
  if ( v2 == 1 )
  {
    while ( 1 )
    {
      result = b_seq(P(&t->at<u8>(52)), P(t), P(t->at<u32>(156)));
      if ( !result )
        break;
      if ( mem<u16>(result + 2) == 49 )
      {
        result = t->at<u8>(26);
        t->at<u8>(26) = P(result + 1);
        return;
      }
    }
  }
  else if ( v2 >= 1 )
  {
    if ( v2 < 3 && !t->at<u32>(160) )
    {
      result = b_get_judgment_cnt();
      if ( !result )
      {
        result = t->at<u8>(25) + 1;
        t->at<u8>(25) = P(result);
        t->at<u8>(26) = 0;
      }
    }
  }
  else if ( v2 >= 0 )
  {
    mem<u32>(G<s32>(0x805ABDF8) + 614720) = 0;
    v5 = G<s32>(0x805ABDF8);
    if ( (mem<u16>(G<s32>(0x805ABDF8)) & 0x11) == 0x11 )
    {
      v6 = mem<u32>(G<s32>(0x805ABDF8) + 614720);
      mem<u32>(G<s32>(0x805ABDF8) + 614720) = P(v6 + 1);
      mem<u32>(v5 + 4 * v6 + 614724) = 0;
    }
    v7 = G<s32>(0x805ABDF8);
    if ( (mem<u16>(G<s32>(0x805ABDF8) + 43896) & 0x11) == 0x11 )
    {
      v8 = mem<u32>(G<s32>(0x805ABDF8) + 614720);
      mem<u32>(G<s32>(0x805ABDF8) + 614720) = P(v8 + 1);
      mem<u32>(v7 + 4 * v8 + 614724) = 1;
    }
    v9 = G<s32>(0x805ABDF8);
    if ( (mem<u16>(G<s32>(0x805ABDF8) + 87792) & 0x11) == 0x11 )
    {
      v10 = mem<u32>(G<s32>(0x805ABDF8) + 614720);
      mem<u32>(G<s32>(0x805ABDF8) + 614720) = P(v10 + 1);
      mem<u32>(v9 + 4 * v10 + 614724) = 2;
    }
    v11 = 0;
    v12 = 0;
    mem<u32>(v4 + 144) = P(mem<u32>(G<s32>(0x805ABDF8) + 614724));
    while ( v11 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
    {
      b_add_judgment_list2( P(t->at<u32>(156)), P(mem<u32>(G<s32>(0x805ABDF8) + v12 + 614724)), mem<s16>(v4 + 8), mem<s16>(v4 + 10), P(&t->at<u8>(52)), 100);
      v12 += 4;
      ++v11;
    }
    ++t->at<u8>(26);
  }
  return;
}

// 80136598 em27_extra_open__FP7task_st
void em27_extra_open(task_st* t) {
  return;
}

// 8013659C em28_disp_task__FP7task_st
void em28_disp_task(task_st* t) {
    s32 v2 = 0;
    u8* v3 = nullptr;
    s32 result = 0;

  v2 = t->at<u32>(12);
  v3 = P((u8*)(G<s32>(0x805ABDF8) + 43896 * mem<u32>(v2 + 156)));
  if ( b_disp_task_kill_check(P(v3)) )
    return kill_task(P(t));
  result = b_obj_disp_check(P(v3));
  if ( result )
    result = btl_normal_disp(P(v3), P(mem<u32>(v2 + 40)), P(mem<u32>(v2 + 44)), P(mem<u32>(v2 + 48)));
  if ( mem<u32>(v2 + 152) != 2 )
  {
    result = b_obj_disp_check(P(v3));
    if ( result )
      mem<u32>(v2 + 152) = 1;
    else
      mem<u32>(v2 + 152) = 0;
  }
  return;
}

// 80136660 sub_80136660
u32* sub_80136660(s32 a1) {
    s32 v1 = 0;
    s32 v2 = 0;
    u32* result = nullptr;

  v1 = G<s32>(0x805ABDF8);
  v2 = 43896 * mem<u32>(a1 + 156);
  mem<u32>(a1 + 152) = 2;
  result = P(mem<u32>(v1 + v2 + 42652));
  mem<u32>(result + (1)) = 0;
  mem<u32>(result) = 0;
  return result;
}

// 80136698 em28_extra_open__FP7task_st
void em28_extra_open(task_st* t) {
    s32 v2 = 0;
    u64 v3 = 0;
    f64 v4 = 0;

  v2 = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(156);
  v3 = name2id(P(mem<u32>(gc<u8>(0x805AB920))));
  mem<u32>(v2 + 42652) = P(alloc_chr_info(v3));
  mem<u16>(mem<u32>(v2 + 42652) + 8) = 0;
  mem<u16>(mem<u32>(v2 + 42652) + 12) = 0;
  mem<u16>(mem<u32>(v2 + 42652) + 14) = 1;
  set_chr_anim(P(mem<u32>(v2 + 42652)));
  v4 = 0.0f;
  t->at<u32>(152) = 1;
  make_efc(247, P(v2 + 156), P(&t->at<u8>(152)), P(v2 + 42600), P(t), v4, v4, v4, 1.0f);
  mem<u32>(v2 + 43820) = P(0x80136660u);
  return;
}

// 80136764 nullsub_3
void nullsub_3() {
  ;
}

// 80136768 em2b_skill087__FP7task_st
void em2b_skill087(task_st* t) {
    s8 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;

  v2 = t->at<u8>(26);
  result = 43896 * t->at<u32>(156);
  v4 = G<s32>(0x805ABDF8) + result;
  if ( v2 == 1 )
  {
    while ( 1 )
    {
      result = b_seq(P(&t->at<u8>(52)), P(t), P(t->at<u32>(156)));
      if ( !result )
        break;
      v7 = mem<s16>(result + 2);
      if ( v7 == 49 )
      {
        result = t->at<u8>(26);
        t->at<u8>(26) = P(result + 1);
        return;
      }
      if ( v7 == 71 )
        t->at<u32>(168) = 3;
    }
  }
  else if ( v2 >= 1 )
  {
    if ( v2 < 3 && !t->at<u32>(160) )
    {
      result = b_get_judgment_cnt();
      if ( !result )
      {
        result = t->at<u8>(25) + 1;
        t->at<u8>(25) = P(result);
        t->at<u8>(26) = 0;
      }
    }
  }
  else if ( v2 >= 0 )
  {
    v5 = 0;
    v6 = 0;
    while ( v5 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
    {
      b_add_judgment_list( P(t->at<u32>(156)), P(mem<u32>(G<s32>(0x805ABDF8) + v6 + 614724)), mem<s16>(v4 + 8), mem<s16>(v4 + 10), P(&t->at<u8>(52)), 100);
      v6 += 4;
      ++v5;
    }
    mem<u32>(v4 + 496) = 0;
    mem<u32>(v4 + 400) = 0;
    mem<u32>(v4 + 408) = 0;
    mem<u32>(v4 + 572) &= ~8u;
    mem<u16>(v4 + 234) = 0;
    mem<u32>(v4 + 568) &= ~2u;
    ++t->at<u8>(26);
  }
  return;
}

// 801368EC em2b_skill086__FP7task_st
void em2b_skill086(task_st* t) {
    s8 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    f64 v6 = 0;

  v2 = t->at<u8>(26);
  result = 43896 * t->at<u32>(156);
  v4 = G<s32>(0x805ABDF8) + result;
  if ( v2 == 1 )
  {
    while ( 1 )
    {
      result = b_seq(P(&t->at<u8>(52)), P(t), P(t->at<u32>(156)));
      if ( !result )
        break;
      v5 = mem<s16>(result + 2);
      if ( v5 == 49 )
      {
        result = t->at<u8>(26);
        t->at<u8>(26) = P(result + 1);
        return;
      }
      if ( v5 == 71 )
      {
        v6 = 0.0f;
        t->at<u32>(168) = 1;
        make_efc(279, P(v4 + 156), P(&t->at<u8>(168)), P(v4 + 42600), P(t), v6, v6, v6, 1.0f);
      }
    }
  }
  else if ( v2 >= 1 )
  {
    if ( v2 < 3 && !t->at<u32>(160) )
    {
      result = b_get_judgment_cnt();
      if ( !result )
      {
        result = t->at<u8>(25) + 1;
        t->at<u8>(25) = P(result);
        t->at<u8>(26) = 0;
      }
    }
  }
  else if ( v2 >= 0 )
  {
    mem<u16>(v4 + 234) = 1;
    mem<u32>(v4 + 400) = 100;
    mem<u32>(v4 + 408) = 100;
    mem<u32>(v4 + 496) = 100;
    mem<u32>(v4 + 572) |= 8u;
    mem<u32>(v4 + 568) |= 2u;
    ++t->at<u8>(26);
  }
  return;
}

// 80136A4C em2b_chg_req__FP7task_st
void em2b_chg_req(task_st* t) {
    s32 v2 = 0;
    s32 result = 0;

  v2 = t->at<u8>(26);
  result = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(156);
  if ( !v2 )
  {
    if ( mem<u8>(result + 43713) )
    {
      mem<u8>(result + 43713) = 0;
      t->at<u32>(168) = 2;
      mem<u32>(result + 496) = 0;
      mem<u16>(result + 234) = P(mem<u16>(result + 43724));
      mem<u16>(result + 232) = P(mem<u16>(result + 234));
      B_EM_SET_ANIM(P((u8*)result), mem<s16>(result + 232), -22, 1);
      result = t->at<u8>(25) + 1;
      t->at<u8>(25) = P(result);
      t->at<u8>(26) = 0;
    }
    else
    {
      ++t->at<u8>(25);
    }
  }
  return;
}

// 80136B04 em2b_disp_task__FP7task_st
void em2b_disp_task(task_st* t) {
    s32 v2 = 0;
    u8* v3 = nullptr;
    s32 result = 0;

  v2 = t->at<u32>(12);
  v3 = P((u8*)(G<s32>(0x805ABDF8) + 43896 * mem<u32>(v2 + 156)));
  if ( b_disp_task_kill_check(P(v3)) )
    return kill_task(P(t));
  result = b_obj_disp_check(P(v3));
  if ( result )
    result = btl_normal_disp(P(v3), P(mem<u32>(v2 + 40)), P(mem<u32>(v2 + 44)), P(mem<u32>(v2 + 48)));
  if ( mem<s32>(v2 + 168) < 2 )
  {
    result = b_obj_disp_check(P(v3));
    if ( result )
      mem<u32>(v2 + 168) = 1;
    else
      mem<u32>(v2 + 168) = 0;
  }
  return;
}

// 80136BD4 sub_80136BD4
s32 sub_80136BD4(s32 a1) {
    s32 result = 0;

  result = G<s32>(0x805ABDF8) + 43896 * mem<u32>(a1 + 156) + 0x10000;
  mem<u32>(result - 21744) = P(reinterpret_cast<u32>(&em2b_chg_req));
  mem<u32>(result - 21716) = P(0x80136BC8u);
  return result;
}

// 80136C0C em_skill041__FP7task_st
void em_skill041(task_st* t) {
    alignas(8) u8 frame_[48] = {};  // original stack layout
    f32& v28 = *reinterpret_cast<f32*>(frame_ + 8);
    f32& v29 = *reinterpret_cast<f32*>(frame_ + 12);
    f32 (&v30)[3] = *reinterpret_cast<f32 (*)[3]>(frame_ + 16);
    s8 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    f64 v5 = 0;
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
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;
    s32 i = 0;
    f64 v23 = 0;
    s32 v24 = 0;
    s32 v25 = 0;
    s32 v26 = 0;
    s32 v27 = 0;

  v2 = t->at<u8>(26);
  result = 43896 * t->at<u32>(156);
  v4 = G<s32>(0x805ABDF8) + result;
  if ( v2 == 3 )
  {
    v26 = t->at<u32>(36);
    if ( v26 )
      t->at<u32>(36) = P(v26 - 1);
    if ( mem<u16>(G<s32>(0x805ABDF8) + 1940928) )
    {
      while ( 1 )
      {
        v27 = b_seq(P(&t->at<u8>(52)), P(t), P(t->at<u32>(156)));
        if ( !v27 )
          break;
        if ( mem<u16>(v27 + 2) == 49 )
        {
          mem<u16>(G<s32>(0x805ABDF8) + 1940928) = 0;
          break;
        }
      }
    }
    result = G<s32>(0x805ABDF8) + 1966080;
    if ( !mem<u16>(G<s32>(0x805ABDF8) + 1940928) )
    {
      ++t->at<u8>(26);
    }
  }
  else if ( v2 >= 3 )
  {
    if ( v2 == 5 )
    {
      result = t->at<u32>(36);
      t->at<u32>(36) = P(result - 1);
      if ( result == 1 )
      {
        result = t->at<u8>(25) + 1;
        t->at<u8>(25) = P(result);
        t->at<u8>(26) = 0;
      }
    }
    else if ( v2 < 5 )
    {
      result = t->at<u32>(36);
      if ( result )
        t->at<u32>(36) = P(result - 1);
      if ( !t->at<u32>(36) )
      {
        mem<u32>(G<s32>(0x805ABDF8) + 1940880) = 2;
        if ( mem<u16>(G<s32>(0x805ABDF8) + 1940926) )
          b_mess_entry(mem<s16>(v4 + 12), 0, 24, 1);
        else
          b_mess_entry(mem<s16>(v4 + 12), 0, 22, 1);
        t->at<u32>(36) = 120;
        ++t->at<u8>(26);
      }
    }
  }
  else if ( v2 == 1 )
  {
    if ( mem<u16>(G<s32>(0x805ABDF8) + 1940928) )
    {
      while ( 1 )
      {
        v18 = b_seq(P(&t->at<u8>(52)), P(t), P(t->at<u32>(156)));
        if ( !v18 )
          break;
        if ( mem<u16>(v18 + 2) == 49 )
        {
          mem<u16>(G<s32>(0x805ABDF8) + 1940928) = 0;
          break;
        }
      }
    }
    result = v4 + 0x10000;
    if ( t->at<u32>(144) == mem<u32>(v4 + 43140) )
    {
      Se_On(0, 426, 0);
      mem<u32>(G<s32>(0x805ABDF8) + 1940880) = 1;
      t->at<u32>(36) = 60;
      ++t->at<u8>(26);
    }
  }
  else if ( v2 >= 1 )
  {
    if ( mem<u16>(G<s32>(0x805ABDF8) + 1940928) )
    {
      while ( 1 )
      {
        v19 = b_seq(P(&t->at<u8>(52)), P(t), P(t->at<u32>(156)));
        if ( !v19 )
          break;
        if ( mem<u16>(v19 + 2) == 49 )
        {
          mem<u16>(G<s32>(0x805ABDF8) + 1940928) = 0;
          break;
        }
      }
    }
    result = t->at<u32>(36);
    t->at<u32>(36) = P(result - 1);
    if ( result == 1 )
    {
      v20 = 0;
      v21 = 0;
      for ( i = 0; ; i += 4 )
      {
        v25 = G<s32>(0x805ABDF8);
        if ( v20 >= mem<s16>(G<s32>(0x805ABDF8) + 1940926) )
          break;
        v23 = 0.0f;
        v24 = 43896 * mem<s16>(G<s32>(0x805ABDF8) + v21 + 1940912);
        mem<u32>(G<s32>(0x805ABDF8) + i + 1940884) = 1;
        make_efc( 513, P(v25 + v24 + 156), P(G<s32>(0x805ABDF8) + i + 1940884), P(v25 + v24 + 42600), P(t), v23, v23, v23, 1.0f);
        v21 += 2;
        ++v20;
      }
      t->at<u32>(36) = 120;
      ++t->at<u8>(26);
    }
  }
  else if ( v2 >= 0 )
  {
    t->at<u32>(32) = P(mem<u32>(G<s32>(0x805ABDF8) + 614724));
    b_get_fighter_target_cur_pos(P(v30), P(&v29), P(&v28), P(t->at<u32>(32)));
    v5 = 1.0f;
    mem<u32>(G<s32>(0x805ABDF8) + 1940880) = 0;
    make_efc(373, 0, P(G<s32>(0x805ABDF8) + 1940880), 0, P(t), v30[0], v29, v28, v5);
    v6 = 0;
    mem<u32>(G<s32>(0x805ABDF8) + 614976) = 1;
    v7 = 0;
    mem<u32>(G<s32>(0x805ABDF8) + 614980) = P(t->at<u32>(156));
    mem<u32>(G<s32>(0x805ABDF8) + 614984) = P(mem<s16>(v4 + 2));
    mem<u32>(G<s32>(0x805ABDF8) + 614988) = P(t->at<u32>(32));
    mem<u32>(G<s32>(0x805ABDF8) + 614992) = P(mem<s16>(G<s32>(0x805ABDF8) + 43896 * t->at<u32>(32) + 2));
    mem<u16>(G<s32>(0x805ABDF8) + 1940926) = 0;
    v8 = 3;
    do
    {
      if ( v7 != t->at<u32>(32) && (mem<u32>(G<s32>(0x805ABDF8) + v6 + 552) & 0x10) != 0 )
      {
        mem<u32>(G<s32>(0x805ABDF8) + v6 + 576) = 1;
        v9 = G<s32>(0x805ABDF8);
        v10 = mem<s16>(G<s32>(0x805ABDF8) + 1940926);
        mem<u16>(G<s32>(0x805ABDF8) + 1940926) = P(v10 + 1);
        mem<u16>(v9 + 2 * v10 + 1940912) = P(v7);
      }
      ++v7;
      v6 += 43896;
      --v8;
    }
    while ( v8 );
    v11 = 3;
    v12 = 131688;
    do
    {
      if ( v11 != t->at<u32>(156) && b_life_check(v11) )
      {
        v13 = G<s32>(0x805ABDF8) + v12;
        if ( (mem<u32>(G<s32>(0x805ABDF8) + v12 + 552) & 0x10) != 0 )
        {
          mem<u32>(v13 + 576) = 1;
          v14 = G<s32>(0x805ABDF8);
          v15 = mem<s16>(G<s32>(0x805ABDF8) + 1940926);
          mem<u16>(G<s32>(0x805ABDF8) + 1940926) = P(v15 + 1);
          mem<u16>(v14 + 2 * v15 + 1940912) = P(v11);
        }
        else if ( (mem<u32>(v13 + 568) & 0x20) != 0 )
        {
          mem<u32>(v13 + 576) = 1;
          v16 = G<s32>(0x805ABDF8);
          v17 = mem<s16>(G<s32>(0x805ABDF8) + 1940926);
          mem<u16>(G<s32>(0x805ABDF8) + 1940926) = P(v17 + 1);
          mem<u16>(v16 + 2 * v17 + 1940912) = P(v11);
        }
      }
      ++v11;
      v12 += 43896;
    }
    while ( v11 < 7 );
    mem<u16>(G<s32>(0x805ABDF8) + 1940928) = 1;
    ++t->at<u8>(26);
  }
  return;
}

// 8013716C em2f_skill089__FP7task_st
void em2f_skill089(task_st* t) {
    s32 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;

  v2 = t->at<u32>(156);
  result = t->at<u8>(26);
  v4 = G<s32>(0x805ABDF8) + 43896 * v2;
  if ( (s8)result == 2 )
  {
    if ( mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 16) > (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614696)) )
    {
      t->at<u16>(174) = P(b_get_enemy_entry_pos());
      v7 = t->at<s16>(174);
      if ( v7 != -1 )
      {
        b_enemy_add2(P(t), v7, 48);
        unit_matrix(P(&t->at<u8>(228)));
        trans_matrix( mem<f32>(G<s32>(0x805ABDF8) + 43896 * t->at<s16>(174) + 72), -10.0f, mem<f32>(G<s32>(0x805ABDF8) + 43896 * t->at<s16>(174) + 80), P(&t->at<u8>(228)));
        make_efc(136, P(&t->at<u8>(228)), P(&t->at<u8>(152)), 0, P(t), 0.0f, 0.0f, 0.0f, 1.0f);
        if ( t->at<s32>(160) < 130 )
          t->at<u32>(160) = 130;
        b_stream_start(507);
      }
    }
    else
    {
      t->at<u16>(174) = -1;
    }
    result = t->at<u8>(26) + 1;
    t->at<u8>(26) = P(result);
    t->at<u32>(32) = 0;
  }
  else if ( (s8)result >= 2 )
  {
    if ( (s8)result == 4 )
    {
      if ( !t->at<u32>(160) )
      {
        result = b_get_judgment_cnt();
        if ( !result )
        {
          result = t->at<u8>(25) + 1;
          t->at<u8>(25) = P(result);
          t->at<u8>(26) = 0;
        }
      }
    }
    else if ( (s8)result < 4 )
    {
      if ( t->at<s16>(174) == -1 )
      {
        t->at<u8>(26) = P(result + 1);
      }
      else
      {
        result = t->at<u32>(32);
        t->at<u32>(32) = P(result + 1);
        if ( result + 1 > 60 )
        {
          mem<u16>(G<s32>(0x805ABDF8) + 43896 * t->at<s16>(174) + 4) = 1;
          ++t->at<u8>(26);
        }
      }
    }
  }
  else if ( (u8)result )
  {
    if ( (result & 0x80u) == 0 )
    {
      while ( 1 )
      {
        result = b_seq(P(&t->at<u8>(52)), P(t), P(t->at<u32>(156)));
        if ( !result )
          break;
        if ( mem<u16>(result + 2) == 49 )
        {
          result = t->at<u8>(26);
          t->at<u8>(26) = P(result + 1);
          return;
        }
      }
    }
  }
  else
  {
    v5 = 0;
    v6 = 0;
    while ( v5 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
    {
      b_add_judgment_list( P(t->at<u32>(156)), P(mem<u32>(G<s32>(0x805ABDF8) + v6 + 614724)), mem<s16>(v4 + 8), mem<s16>(v4 + 10), P(&t->at<u8>(52)), 100);
      v6 += 4;
      ++v5;
    }
    ++t->at<u8>(26);
  }
  return;
}

// 801373E4 sub_801373E4
u32* sub_801373E4(s32 a1) {
    u32* result = nullptr;

  result = P(mem<u32>(a1 + 224));
  mem<u32>(result + (1)) = 0;
  mem<u32>(result) = 0;
  return result;
}

// 801373F8 em2f_disp_task__FP7task_st
void em2f_disp_task(task_st* t) {
    alignas(8) u8 frame_[2744] = {};  // original stack layout
    MATRIX (&v13)[48] = *reinterpret_cast<MATRIX (*)[48]>(frame_ + 8);
    MATRIX (&v14)[56] = *reinterpret_cast<MATRIX (*)[56]>(frame_ + 56);
    s32 v2 = 0;
    s32 v3 = 0;
    s32 result = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    u32 v8 = 0;
    u32 v9 = 0;
    s32 v10 = 0;
    u64 v11 = 0;
    u64 v12 = 0;

  v2 = t->at<u32>(12);
  v3 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(v2 + 156);
  if ( b_disp_task_kill_check(P((u8*)v3)) )
    return kill_task(P(t));
  v5 = mem<u32>(v3 + 16);
  v6 = mem<u32>(v3 + 24);
  v7 = mem<u32>(v3 + 28);
  v8 = mem<u32>(v3 + 32);
  v9 = mem<u32>(v3 + 40);
  v10 = mem<u32>(v3 + 20);
  result = b_obj_disp_check(P((u8*)v3));
  if ( result )
  {
    btl_normal_disp( P((u8*)v3), P(mem<u32>(v2 + 40)), P(mem<u32>(v2 + 44)), P(mem<u32>(v2 + 48)));
    mem<u16>(v2 + 172) -= 728;
    unit_matrix(P(v14));
    rot_y_matrix(mem<u16>(v2 + 172), P(v14));
    mul_matrix( P((u8*)(v3 + 156)), P((u8*)(mem<u32>(v3 + 252) + 48 * mem<u32>(v2 + 168) + 792)), P((u8*)(v2 + 176)));
    get_bone_matrix(P(v13), P(mem<u32>(v3 + 252)), P(mem<u32>(v2 + 168)));
    mul_matrix(P((u8*)(v2 + 176)), P(v13), P((u8*)(v2 + 176)));
    mul_matrix(P((u8*)(v2 + 176)), P(v14), P((u8*)(v2 + 176)));
    v11 = name2id("e2fl");
    disp_eob_extra( P((u8*)(v2 + 176)), P((u8*)(mem<u32>(v2 + 224) + 3864)), v11, v8, v5, v6, P((u8*)(v3 + 48)));
    if ( v7 )
    {
      v12 = name2id("e2f_wakl");
      return disp_eob_extra( P((u8*)(v2 + 176)), P((u8*)(mem<u32>(v2 + 224) + 3864)), v12, v9, v10, 12, nullptr);
    }
  }
  return;
}

// 80137570 em2f_extra_open__FP7task_st
void em2f_extra_open(task_st* t) {
    s32 v2 = 0;
    u64 v3 = 0;

  v2 = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(156);
  v3 = name2id("e2fl");
  t->at<u32>(224) = P(alloc_chr_info(v3));
  mem<u16>(t->at<u32>(224) + 8) = 0;
  mem<u16>(t->at<u32>(224) + 12) = 0;
  mem<u16>(t->at<u32>(224) + 14) = 0;
  set_chr_anim(P(t->at<u32>(224)));
  t->at<u16>(172) = 0;
  t->at<u32>(168) = 9;
  mem<u32>(v2 + 43820) = P(0x801373E4u);
  return;
}

// 8013760C sub_8013760C
f32* sub_8013760C(s32 a1) {
    f64 v1 = 0;
    f64 v2 = 0;
    f32* result = nullptr;

  v1 = -1000.0f;
  v2 = -500.0f;
  result = P((f32*)(G<s32>(0x805ABDF8) + 43896 * mem<u32>(a1 + 156)));
  mem<f32>(result + (19)) = -1000.0f;
  mem<f32>(result + (16)) = v1;
  mem<f32>(result + (31)) = v2;
  return result;
}

// 8013763C em31_ken_die_task__FP7task_st
void em31_ken_die_task(task_st* t) {
    u32* v1 = nullptr;

  v1 = P(t->at<u32>(188));
  mem<u32>(v1 + (1)) = 0;
  mem<u32>(v1) = 0;
  return kill_task(P(t));
}

// 8013766C em31_ken_task__FP7task_st
void em31_ken_task(task_st* t) {
    alignas(8) u8 frame_[3096] = {};  // original stack layout
    f32 (&v9)[3] = *reinterpret_cast<f32 (*)[3]>(frame_ + 8);
    MATRIX (&v10)[64] = *reinterpret_cast<MATRIX (*)[64]>(frame_ + 20);
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 result = 0;
    s32 v6 = 0;
    u8* v7 = nullptr;
    s32 i = 0;

  v2 = G<s32>(0x805ABDF8);
  v3 = mem<u32>(t->at<u32>(12) + 156);
  t->at<u32>(88) = 1;
  v4 = v2 + 43896 * v3;
  if ( b_disp_task_kill_check(P((u8*)v4)) )
  {
    t->at<u32>(88) = 2;
    mem<u32>(t) = reinterpret_cast<u32>(&em31_ken_die_task);
    return;
  }
  else
  {
    result = b_obj_disp_check(P((u8*)v4));
    if ( !result )
      t->at<u32>(88) = 0;
    if ( t->at<u32>(88) )
    {
      mul_matrix(P((u8*)(v4 + 156)), P((u8*)(mem<u32>(v4 + 252) + 1176)), P(&t->at<u8>(40)));
      mul_matrix(P(&t->at<u8>(40)), P((u8*)(t->at<u32>(188) + 840)), P(&t->at<u8>(40)));
      mul_matrix(P((u8*)(v4 + 156)), P((u8*)(mem<u32>(v4 + 252) + 4248)), P(v10));
      rot_trans_vect(P((gc<u8>(0x80352940))), P((u8*)v9), P(v10));
      trans_matrix2(v9[0], v9[1], v9[2], P(&t->at<u8>(40)));
      mul_matrix(P((u8*)(v4 + 156)), P((u8*)(mem<u32>(v4 + 252) + 4248)), P(v10));
      v6 = v4;
      v7 = P((u8*)gc<u8>(0x80352928));
      for ( i = 0; i < 2; ++i )
      {
        rot_trans_vect(P(v7), P((u8*)(v6 + 42716)), P(v10));
        v7 += 12;
        v6 += 12;
      }
    }
  }
  return;
}

// 801377C4 em31_ken_init_task__FP7task_st
void em31_ken_init_task(task_st* t) {
    alignas(8) u8 frame_[3096] = {};  // original stack layout
    f32 (&v9)[3] = *reinterpret_cast<f32 (*)[3]>(frame_ + 8);
    MATRIX (&v10)[64] = *reinterpret_cast<MATRIX (*)[64]>(frame_ + 20);
    u64 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 result = 0;
    s32 v7 = 0;
    u8* v8 = nullptr;

  v2 = name2id("e_psds00");
  t->at<u32>(188) = P(alloc_chr_info(v2));
  mem<u16>(t->at<u32>(188) + 8) = 0;
  mem<u16>(t->at<u32>(188) + 12) = 0;
  mem<u16>(t->at<u32>(188) + 14) = 1;
  set_chr_anim(P(t->at<u32>(188)));
  make_efc(96, P(&t->at<u8>(40)), P(&t->at<u8>(88)), 0, P(t), 0.0f, 0.0f, 0.0f, 1.0f);
  mem<u32>(t) = reinterpret_cast<u32>(&em31_ken_task);
  v3 = G<s32>(0x805ABDF8);
  v4 = mem<u32>(t->at<u32>(12) + 156);
  t->at<u32>(88) = 1;
  v5 = v3 + 43896 * v4;
  if ( b_disp_task_kill_check(P((u8*)v5)) )
  {
    t->at<u32>(88) = 2;
    mem<u32>(t) = reinterpret_cast<u32>(&em31_ken_die_task);
    return;
  }
  else
  {
    result = b_obj_disp_check(P((u8*)v5));
    if ( !result )
      t->at<u32>(88) = 0;
    if ( t->at<u32>(88) )
    {
      mul_matrix(P((u8*)(v5 + 156)), P((u8*)(mem<u32>(v5 + 252) + 1176)), P(&t->at<u8>(40)));
      mul_matrix(P(&t->at<u8>(40)), P((u8*)(t->at<u32>(188) + 840)), P(&t->at<u8>(40)));
      mul_matrix(P((u8*)(v5 + 156)), P((u8*)(mem<u32>(v5 + 252) + 4248)), P(v10));
      rot_trans_vect(P((gc<u8>(0x80352940))), P((u8*)v9), P(v10));
      trans_matrix2(v9[0], v9[1], v9[2], P(&t->at<u8>(40)));
      mul_matrix(P((u8*)(v5 + 156)), P((u8*)(mem<u32>(v5 + 252) + 4248)), P(v10));
      v7 = 0;
      v8 = P((u8*)gc<u8>(0x80352928));
      do
      {
        rot_trans_vect(P(v8), P((u8*)(v5 + 42716)), P(v10));
        ++v7;
        v8 += 12;
        v5 += 12;
      }
      while ( v7 < 2 );
    }
  }
  return;
}

// 80137988 em31_extra_open__FP7task_st
void em31_extra_open(task_st* t) {
  { b_make_task(em31_ken_init_task, P(t), 0x24270200u); return; }
}

// 801379BC em32_ken_die_task__FP7task_st
void em32_ken_die_task(task_st* t) {
    u32* v1 = nullptr;

  v1 = P(t->at<u32>(188));
  mem<u32>(v1 + (1)) = 0;
  mem<u32>(v1) = 0;
  return kill_task(P(t));
}

// 801379EC em32_ken_task__FP7task_st
void em32_ken_task(task_st* t) {
    alignas(8) u8 frame_[3096] = {};  // original stack layout
    f32 (&v9)[3] = *reinterpret_cast<f32 (*)[3]>(frame_ + 8);
    MATRIX (&v10)[64] = *reinterpret_cast<MATRIX (*)[64]>(frame_ + 20);
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 result = 0;
    s32 v6 = 0;
    u8* v7 = nullptr;
    s32 i = 0;

  v2 = G<s32>(0x805ABDF8);
  v3 = mem<u32>(t->at<u32>(12) + 156);
  t->at<u32>(88) = 1;
  v4 = v2 + 43896 * v3;
  if ( b_disp_task_kill_check(P((u8*)v4)) )
  {
    t->at<u32>(88) = 2;
    mem<u32>(t) = reinterpret_cast<u32>(&em32_ken_die_task);
    return;
  }
  else
  {
    result = b_obj_disp_check(P((u8*)v4));
    if ( !result )
      t->at<u32>(88) = 0;
    if ( t->at<u32>(88) )
    {
      mul_matrix(P((u8*)(v4 + 156)), P((u8*)(mem<u32>(v4 + 252) + 1176)), P(&t->at<u8>(40)));
      mul_matrix(P(&t->at<u8>(40)), P((u8*)(t->at<u32>(188) + 840)), P(&t->at<u8>(40)));
      mul_matrix(P((u8*)(v4 + 156)), P((u8*)(mem<u32>(v4 + 252) + 4248)), P(v10));
      rot_trans_vect(P((gc<u8>(0x80352BE8))), P((u8*)v9), P(v10));
      trans_matrix2(v9[0], v9[1], v9[2], P(&t->at<u8>(40)));
      mul_matrix(P((u8*)(v4 + 156)), P((u8*)(mem<u32>(v4 + 252) + 4248)), P(v10));
      v6 = v4;
      v7 = P((u8*)gc<u8>(0x80352BD0));
      for ( i = 0; i < 2; ++i )
      {
        rot_trans_vect(P(v7), P((u8*)(v6 + 42716)), P(v10));
        v7 += 12;
        v6 += 12;
      }
    }
  }
  return;
}

// 80137B44 em32_ken_init_task__FP7task_st
void em32_ken_init_task(task_st* t) {
    alignas(8) u8 frame_[3096] = {};  // original stack layout
    f32 (&v9)[3] = *reinterpret_cast<f32 (*)[3]>(frame_ + 8);
    MATRIX (&v10)[64] = *reinterpret_cast<MATRIX (*)[64]>(frame_ + 20);
    u64 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 result = 0;
    s32 v7 = 0;
    u8* v8 = nullptr;

  v2 = name2id("e_psds00");
  t->at<u32>(188) = P(alloc_chr_info(v2));
  mem<u16>(t->at<u32>(188) + 8) = 0;
  mem<u16>(t->at<u32>(188) + 12) = 0;
  mem<u16>(t->at<u32>(188) + 14) = 1;
  set_chr_anim(P(t->at<u32>(188)));
  make_efc(97, P(&t->at<u8>(40)), P(&t->at<u8>(88)), 0, P(t), 0.0f, 0.0f, 0.0f, 1.0f);
  mem<u32>(t) = reinterpret_cast<u32>(&em32_ken_task);
  v3 = G<s32>(0x805ABDF8);
  v4 = mem<u32>(t->at<u32>(12) + 156);
  t->at<u32>(88) = 1;
  v5 = v3 + 43896 * v4;
  if ( b_disp_task_kill_check(P((u8*)v5)) )
  {
    t->at<u32>(88) = 2;
    mem<u32>(t) = reinterpret_cast<u32>(&em32_ken_die_task);
    return;
  }
  else
  {
    result = b_obj_disp_check(P((u8*)v5));
    if ( !result )
      t->at<u32>(88) = 0;
    if ( t->at<u32>(88) )
    {
      mul_matrix(P((u8*)(v5 + 156)), P((u8*)(mem<u32>(v5 + 252) + 1176)), P(&t->at<u8>(40)));
      mul_matrix(P(&t->at<u8>(40)), P((u8*)(t->at<u32>(188) + 840)), P(&t->at<u8>(40)));
      mul_matrix(P((u8*)(v5 + 156)), P((u8*)(mem<u32>(v5 + 252) + 4248)), P(v10));
      rot_trans_vect(P((gc<u8>(0x80352BE8))), P((u8*)v9), P(v10));
      trans_matrix2(v9[0], v9[1], v9[2], P(&t->at<u8>(40)));
      mul_matrix(P((u8*)(v5 + 156)), P((u8*)(mem<u32>(v5 + 252) + 4248)), P(v10));
      v7 = 0;
      v8 = P((u8*)gc<u8>(0x80352BD0));
      do
      {
        rot_trans_vect(P(v8), P((u8*)(v5 + 42716)), P(v10));
        ++v7;
        v8 += 12;
        v5 += 12;
      }
      while ( v7 < 2 );
    }
  }
  return;
}

// 80137D08 em32_skill093__FP7task_st
void em32_skill093(task_st* t) {
    s8 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;

  v2 = t->at<u8>(26);
  result = 43896 * t->at<u32>(156);
  v4 = G<s32>(0x805ABDF8) + result;
  if ( v2 == 1 )
  {
    while ( 1 )
    {
      result = b_seq(P(&t->at<u8>(52)), P(t), P(t->at<u32>(156)));
      if ( !result )
        break;
      if ( mem<u16>(result + 2) == 49 )
      {
        result = t->at<u8>(26);
        t->at<u8>(26) = P(result + 1);
        return;
      }
    }
  }
  else if ( v2 >= 1 )
  {
    if ( v2 < 3 && !t->at<u32>(160) )
    {
      result = b_get_judgment_cnt();
      if ( !result )
      {
        result = t->at<u8>(25) + 1;
        t->at<u8>(25) = P(result);
        t->at<u8>(26) = 0;
      }
    }
  }
  else if ( v2 >= 0 )
  {
    v5 = 0;
    v6 = 0;
    while ( v5 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
    {
      b_add_judgment_list( P(t->at<u32>(156)), P(mem<u32>(G<s32>(0x805ABDF8) + v6 + 614724)), mem<s16>(v4 + 8), mem<s16>(v4 + 10), P(&t->at<u8>(52)), 100);
      v6 += 4;
      ++v5;
    }
    mem<u32>(v4 + 572) &= ~8u;
    mem<u32>(v4 + 552) &= ~0x40u;
    mem<u32>(v4 + 400) = 0;
    mem<u32>(v4 + 408) = 0;
    ++t->at<u8>(26);
  }
  return;
}

// 80137E70 em32_skill092__FP7task_st
void em32_skill092(task_st* t) {
    s8 v2 = 0;
    s32 result = 0;
    u32* v4 = nullptr;

  v2 = t->at<u8>(26);
  result = 43896 * t->at<u32>(156);
  v4 = P((u32*)(G<s32>(0x805ABDF8) + result));
  if ( v2 == 1 )
  {
    while ( 1 )
    {
      result = b_seq(P(&t->at<u8>(52)), P(t), P(t->at<u32>(156)));
      if ( !result )
        break;
      if ( mem<u16>(result + 2) == 49 )
      {
        result = t->at<u8>(26);
        t->at<u8>(26) = P(result + 1);
        return;
      }
    }
  }
  else if ( v2 >= 1 )
  {
    if ( v2 < 3 && !t->at<u32>(160) )
    {
      result = b_get_judgment_cnt();
      if ( !result )
      {
        result = t->at<u8>(25) + 1;
        t->at<u8>(25) = P(result);
        t->at<u8>(26) = 0;
      }
    }
  }
  else if ( v2 >= 0 )
  {
    mem<u32>(v4 + (143)) |= 8u;
    mem<u32>(v4 + (138)) |= 0x40u;
    mem<u32>(v4 + (100)) = 100;
    mem<u32>(v4 + (102)) = 100;
    mem<u32>(v4 + (14)) = 0;
    ++t->at<u8>(26);
  }
  return;
}

// 80137F7C em32_extra_open__FP7task_st
void em32_extra_open(task_st* t) {
  { b_make_task(em32_ken_init_task, P(t), 0x24270200u); return; }
}

// 80137FB0 em33_skill090__FP7task_st
void em33_skill090(task_st* t) {
    s8 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 enemy_entry_pos__Fv = 0;

  v2 = t->at<u8>(26);
  result = 43896 * t->at<u32>(156);
  v4 = G<s32>(0x805ABDF8) + result;
  if ( v2 == 2 )
  {
    if ( mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 16) != mem<u32>(G<s32>(0x805ABDF8) + 614696) )
    {
      enemy_entry_pos__Fv = b_get_enemy_entry_pos();
      if ( enemy_entry_pos__Fv != -1 )
      {
        b_enemy_add2(P(t), enemy_entry_pos__Fv, 74);
        unit_matrix(P(&t->at<u8>(168)));
        trans_matrix( mem<f32>(G<s32>(0x805ABDF8) + 43896 * enemy_entry_pos__Fv + 72), -10.0f, mem<f32>(G<s32>(0x805ABDF8) + 43896 * enemy_entry_pos__Fv + 80), P(&t->at<u8>(168)));
        make_efc(136, P(&t->at<u8>(168)), P(&t->at<u8>(152)), 0, P(t), 0.0f, 0.0f, 0.0f, 1.0f);
        if ( t->at<s32>(160) < 130 )
          t->at<u32>(160) = 130;
        b_stream_start(507);
      }
    }
    ++t->at<u8>(26);
  }
  else if ( v2 >= 2 )
  {
    if ( v2 < 4 && !t->at<u32>(160) )
    {
      result = b_get_judgment_cnt();
      if ( !result )
      {
        result = t->at<u8>(25) + 1;
        t->at<u8>(25) = P(result);
        t->at<u8>(26) = 0;
      }
    }
  }
  else if ( v2 )
  {
    if ( v2 >= 0 )
    {
      while ( 1 )
      {
        result = b_seq(P(&t->at<u8>(52)), P(t), P(t->at<u32>(156)));
        if ( !result )
          break;
        if ( mem<u16>(result + 2) == 49 )
        {
          result = t->at<u8>(26);
          t->at<u8>(26) = P(result + 1);
          return;
        }
      }
    }
  }
  else
  {
    v5 = 0;
    v6 = 0;
    while ( v5 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
    {
      b_add_judgment_list( P(t->at<u32>(156)), P(mem<u32>(G<s32>(0x805ABDF8) + v6 + 614724)), mem<s16>(v4 + 8), mem<s16>(v4 + 10), P(&t->at<u8>(52)), 100);
      v6 += 4;
      ++v5;
    }
    ++t->at<u8>(26);
  }
  return;
}

// 801381B8 b_get_enemy_entry_pos__Fv
s32 b_get_enemy_entry_pos() {
    s32 v0 = 0;

  v0 = mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 16);
  if ( v0 == 3 )
  {
    if ( mem<u16>(G<s32>(0x805ABDF8) + 175584) )
    {
      if ( mem<u16>(G<s32>(0x805ABDF8) + 219480) )
      {
        if ( mem<u16>(G<s32>(0x805ABDF8) + 131688) )
          return -1;
        else
          return 3;
      }
      else
      {
        return 5;
      }
    }
    else
    {
      return 4;
    }
  }
  else
  {
    if ( v0 >= 3 )
      goto LABEL_30;
    if ( v0 == 1 )
      return -1;
    if ( v0 >= 1 )
    {
      if ( mem<u16>(G<s32>(0x805ABDF8) + 131688) )
      {
        if ( mem<u16>(G<s32>(0x805ABDF8) + 175584) )
          return -1;
        else
          return 4;
      }
      else
      {
        return 3;
      }
    }
    else
    {
LABEL_30:
      if ( mem<u16>(G<s32>(0x805ABDF8) + 175584) )
      {
        if ( mem<u16>(G<s32>(0x805ABDF8) + 219480) )
        {
          if ( mem<u16>(G<s32>(0x805ABDF8) + 263376) )
          {
            if ( mem<u16>(G<s32>(0x805ABDF8) + 131688) )
              return -1;
            else
              return 3;
          }
          else
          {
            return 6;
          }
        }
        else
        {
          return 5;
        }
      }
      else
      {
        return 4;
      }
    }
  }
}

// 801382DC em33_ken_die_task__FP7task_st
void em33_ken_die_task(task_st* t) {
    u32* v1 = nullptr;

  v1 = P(t->at<u32>(52));
  mem<u32>(v1 + (1)) = 0;
  mem<u32>(v1) = 0;
  return kill_task(P(t));
}

// 8013830C em33_ken_task__FP7task_st
void em33_ken_task(task_st* t) {
    alignas(8) u8 frame_[3096] = {};  // original stack layout
    f32 (&v9)[3] = *reinterpret_cast<f32 (*)[3]>(frame_ + 8);
    MATRIX (&v10)[64] = *reinterpret_cast<MATRIX (*)[64]>(frame_ + 20);
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 result = 0;
    s32 v6 = 0;
    u8* v7 = nullptr;
    s32 i = 0;

  v2 = G<s32>(0x805ABDF8);
  v3 = mem<u32>(t->at<u32>(12) + 156);
  t->at<u32>(48) = 1;
  v4 = v2 + 43896 * v3;
  if ( b_disp_task_kill_check(P((u8*)v4)) )
  {
    t->at<u32>(48) = 2;
    mem<u32>(t) = reinterpret_cast<u32>(&em33_ken_die_task);
    return;
  }
  else
  {
    result = b_obj_disp_check(P((u8*)v4));
    if ( !result )
      t->at<u32>(48) = 0;
    if ( t->at<u32>(48) )
    {
      mul_matrix(P((u8*)(v4 + 156)), P((u8*)(mem<u32>(v4 + 252) + 1176)), P(&t->at<u8>(56)));
      mul_matrix(P(&t->at<u8>(56)), P((u8*)(t->at<u32>(52) + 840)), P(&t->at<u8>(56)));
      mul_matrix(P((u8*)(v4 + 156)), P((u8*)(mem<u32>(v4 + 252) + 4248)), P(v10));
      rot_trans_vect(P((gc<u8>(0x80352CF0))), P((u8*)v9), P(v10));
      trans_matrix2(v9[0], v9[1], v9[2], P(&t->at<u8>(56)));
      mul_matrix( P((u8*)(v4 + 156)), P((u8*)(mem<u32>(v4 + 252) + 48 * t->at<u32>(40) + 3864)), P(v10));
      v6 = v4;
      v7 = P((u8*)gc<u8>(0x80352CD8));
      for ( i = 0; i < 2; ++i )
      {
        rot_trans_vect(P(v7), P((u8*)(v6 + 42716)), P(v10));
        v7 += 12;
        v6 += 12;
      }
    }
  }
  return;
}

// 80138470 em33_ken_init_task__FP7task_st
void em33_ken_init_task(task_st* t) {
    alignas(8) u8 frame_[3096] = {};  // original stack layout
    f32 (&v9)[3] = *reinterpret_cast<f32 (*)[3]>(frame_ + 8);
    MATRIX (&v10)[64] = *reinterpret_cast<MATRIX (*)[64]>(frame_ + 20);
    u64 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 result = 0;
    s32 v7 = 0;
    u8* v8 = nullptr;

  t->at<u32>(40) = 8;
  t->at<u32>(44) = 1;
  v2 = name2id("e_psds00");
  t->at<u32>(52) = P(alloc_chr_info(v2));
  mem<u16>(t->at<u32>(52) + 8) = 0;
  mem<u16>(t->at<u32>(52) + 12) = 0;
  mem<u16>(t->at<u32>(52) + 14) = 1;
  set_chr_anim(P(t->at<u32>(52)));
  make_efc(147, P(&t->at<u8>(56)), P(&t->at<u8>(48)), 0, P(t), 0.0f, 0.0f, 0.0f, 1.0f);
  mem<u32>(t) = reinterpret_cast<u32>(&em33_ken_task);
  v3 = G<s32>(0x805ABDF8);
  v4 = mem<u32>(t->at<u32>(12) + 156);
  t->at<u32>(48) = 1;
  v5 = v3 + 43896 * v4;
  if ( b_disp_task_kill_check(P((u8*)v5)) )
  {
    t->at<u32>(48) = 2;
    mem<u32>(t) = reinterpret_cast<u32>(&em33_ken_die_task);
    return;
  }
  else
  {
    result = b_obj_disp_check(P((u8*)v5));
    if ( !result )
      t->at<u32>(48) = 0;
    if ( t->at<u32>(48) )
    {
      mul_matrix(P((u8*)(v5 + 156)), P((u8*)(mem<u32>(v5 + 252) + 1176)), P(&t->at<u8>(56)));
      mul_matrix(P(&t->at<u8>(56)), P((u8*)(t->at<u32>(52) + 840)), P(&t->at<u8>(56)));
      mul_matrix(P((u8*)(v5 + 156)), P((u8*)(mem<u32>(v5 + 252) + 4248)), P(v10));
      rot_trans_vect(P((gc<u8>(0x80352CF0))), P((u8*)v9), P(v10));
      trans_matrix2(v9[0], v9[1], v9[2], P(&t->at<u8>(56)));
      mul_matrix( P((u8*)(v5 + 156)), P((u8*)(mem<u32>(v5 + 252) + 48 * t->at<u32>(40) + 3864)), P(v10));
      v7 = 0;
      v8 = P((u8*)gc<u8>(0x80352CD8));
      do
      {
        rot_trans_vect(P(v8), P((u8*)(v5 + 42716)), P(v10));
        ++v7;
        v8 += 12;
        v5 += 12;
      }
      while ( v7 < 2 );
    }
  }
  return;
}

// 80138650 em33_extra_open__FP7task_st
void em33_extra_open(task_st* t) {
  { b_make_task(em33_ken_init_task, P(t), 0x24270200u); return; }
}

// 80138684 em_skill008__FP7task_st
void em_skill008(task_st* t) {
    s8 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;

  v2 = t->at<u8>(26);
  result = 43896 * t->at<u32>(156);
  v4 = G<s32>(0x805ABDF8) + result;
  if ( v2 == 1 )
  {
    while ( 1 )
    {
      v7 = b_seq(P(&t->at<u8>(52)), P(t), P(t->at<u32>(156)));
      if ( !v7 )
        break;
      if ( mem<u16>(v7 + 2) == 49 )
      {
        mem<u32>(v4 + 336) = 0;
        break;
      }
    }
    result = v4 + 0x10000;
    if ( t->at<u32>(144) == mem<u32>(v4 + 43136) )
    {
      make_efc( 4, 0, 0, 0, P(t), mem<f32>(v4 + 72), (f32)(mem<f32>(v4 + 76) - 1000.0f), mem<f32>(v4 + 80), 1.0f);
      Se_On(0, 30, 0);
      t->at<u32>(32) = 0;
      mem<u16>(v4 + 4) = 0;
      ++t->at<u8>(26);
    }
  }
  else if ( v2 >= 1 )
  {
    if ( v2 < 3 )
    {
      result = t->at<u32>(32);
      t->at<u32>(32) = P(result + 1);
      if ( t->at<s32>(32) > 60 && !t->at<u32>(160) )
      {
        result = b_get_judgment_cnt();
        if ( !result )
        {
          if ( mem<u16>(v4 + 2) == 134 )
            t->at<u8>(25) = 10;
          else
            t->at<u8>(25) = 11;
          t->at<u8>(26) = 0;
        }
      }
    }
  }
  else if ( v2 >= 0 )
  {
    v5 = 0;
    v6 = 0;
    while ( v5 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
    {
      b_add_judgment_list( P(t->at<u32>(156)), P(mem<u32>(G<s32>(0x805ABDF8) + v6 + 614724)), mem<s16>(v4 + 8), mem<s16>(v4 + 10), P(&t->at<u8>(52)), 100);
      v6 += 4;
      ++v5;
    }
    ++t->at<u8>(26);
  }
  return;
}

// 8013885C em34_ken_die_task__FP7task_st
void em34_ken_die_task(task_st* t) {
    u32* v1 = nullptr;

  v1 = P(t->at<u32>(188));
  mem<u32>(v1 + (1)) = 0;
  mem<u32>(v1) = 0;
  return kill_task(P(t));
}

// 8013888C em34_ken_task__FP7task_st
void em34_ken_task(task_st* t) {
    alignas(8) u8 frame_[3096] = {};  // original stack layout
    f32 (&v9)[3] = *reinterpret_cast<f32 (*)[3]>(frame_ + 8);
    MATRIX (&v10)[64] = *reinterpret_cast<MATRIX (*)[64]>(frame_ + 20);
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 result = 0;
    s32 v6 = 0;
    u8* v7 = nullptr;
    s32 i = 0;

  v2 = G<s32>(0x805ABDF8);
  v3 = mem<u32>(t->at<u32>(12) + 156);
  t->at<u32>(88) = 1;
  v4 = v2 + 43896 * v3;
  if ( b_disp_task_kill_check(P((u8*)v4)) )
  {
    t->at<u32>(88) = 2;
    mem<u32>(t) = reinterpret_cast<u32>(&em34_ken_die_task);
    return;
  }
  else
  {
    result = b_obj_disp_check(P((u8*)v4));
    if ( !result )
      t->at<u32>(88) = 0;
    if ( t->at<u32>(88) )
    {
      mul_matrix(P((u8*)(v4 + 156)), P((u8*)(mem<u32>(v4 + 252) + 1176)), P(&t->at<u8>(40)));
      mul_matrix(P(&t->at<u8>(40)), P((u8*)(t->at<u32>(188) + 840)), P(&t->at<u8>(40)));
      mul_matrix(P((u8*)(v4 + 156)), P((u8*)(mem<u32>(v4 + 252) + 4248)), P(v10));
      rot_trans_vect(P((gc<u8>(0x80352EE8))), P((u8*)v9), P(v10));
      trans_matrix2(v9[0], v9[1], v9[2], P(&t->at<u8>(40)));
      mul_matrix(P((u8*)(v4 + 156)), P((u8*)(mem<u32>(v4 + 252) + 4248)), P(v10));
      v6 = v4;
      v7 = P((u8*)gc<u8>(0x80352ED0));
      for ( i = 0; i < 2; ++i )
      {
        rot_trans_vect(P(v7), P((u8*)(v6 + 42716)), P(v10));
        v7 += 12;
        v6 += 12;
      }
    }
  }
  return;
}

// 801389E4 em34_ken_init_task__FP7task_st
void em34_ken_init_task(task_st* t) {
    alignas(8) u8 frame_[3096] = {};  // original stack layout
    f32 (&v9)[3] = *reinterpret_cast<f32 (*)[3]>(frame_ + 8);
    MATRIX (&v10)[64] = *reinterpret_cast<MATRIX (*)[64]>(frame_ + 20);
    u64 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 result = 0;
    s32 v7 = 0;
    u8* v8 = nullptr;

  v2 = name2id("e_psds00");
  t->at<u32>(188) = P(alloc_chr_info(v2));
  mem<u16>(t->at<u32>(188) + 8) = 0;
  mem<u16>(t->at<u32>(188) + 12) = 0;
  mem<u16>(t->at<u32>(188) + 14) = 1;
  set_chr_anim(P(t->at<u32>(188)));
  make_efc(98, P(&t->at<u8>(40)), P(&t->at<u8>(88)), 0, P(t), 0.0f, 0.0f, 0.0f, 1.0f);
  mem<u32>(t) = reinterpret_cast<u32>(&em34_ken_task);
  v3 = G<s32>(0x805ABDF8);
  v4 = mem<u32>(t->at<u32>(12) + 156);
  t->at<u32>(88) = 1;
  v5 = v3 + 43896 * v4;
  if ( b_disp_task_kill_check(P((u8*)v5)) )
  {
    t->at<u32>(88) = 2;
    mem<u32>(t) = reinterpret_cast<u32>(&em34_ken_die_task);
    return;
  }
  else
  {
    result = b_obj_disp_check(P((u8*)v5));
    if ( !result )
      t->at<u32>(88) = 0;
    if ( t->at<u32>(88) )
    {
      mul_matrix(P((u8*)(v5 + 156)), P((u8*)(mem<u32>(v5 + 252) + 1176)), P(&t->at<u8>(40)));
      mul_matrix(P(&t->at<u8>(40)), P((u8*)(t->at<u32>(188) + 840)), P(&t->at<u8>(40)));
      mul_matrix(P((u8*)(v5 + 156)), P((u8*)(mem<u32>(v5 + 252) + 4248)), P(v10));
      rot_trans_vect(P((gc<u8>(0x80352EE8))), P((u8*)v9), P(v10));
      trans_matrix2(v9[0], v9[1], v9[2], P(&t->at<u8>(40)));
      mul_matrix(P((u8*)(v5 + 156)), P((u8*)(mem<u32>(v5 + 252) + 4248)), P(v10));
      v7 = 0;
      v8 = P((u8*)gc<u8>(0x80352ED0));
      do
      {
        rot_trans_vect(P(v8), P((u8*)(v5 + 42716)), P(v10));
        ++v7;
        v8 += 12;
        v5 += 12;
      }
      while ( v7 < 2 );
    }
  }
  return;
}

// 80138BA8 em34_extra_open__FP7task_st
void em34_extra_open(task_st* t) {
  { b_make_task(em34_ken_init_task, P(t), 0x24270200u); return; }
}

// 80138BDC em35_ken_die_task__FP7task_st
void em35_ken_die_task(task_st* t) {
    u32* v1 = nullptr;

  v1 = P(t->at<u32>(52));
  mem<u32>(v1 + (1)) = 0;
  mem<u32>(v1) = 0;
  return kill_task(P(t));
}

// 80138C0C em35_ken_task__FP7task_st
void em35_ken_task(task_st* t) {
    alignas(8) u8 frame_[3096] = {};  // original stack layout
    f32 (&v9)[3] = *reinterpret_cast<f32 (*)[3]>(frame_ + 8);
    MATRIX (&v10)[64] = *reinterpret_cast<MATRIX (*)[64]>(frame_ + 20);
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 result = 0;
    s32 v6 = 0;
    u8* v7 = nullptr;
    s32 i = 0;

  v2 = G<s32>(0x805ABDF8);
  v3 = mem<u32>(t->at<u32>(12) + 156);
  t->at<u32>(48) = 1;
  v4 = v2 + 43896 * v3;
  if ( b_disp_task_kill_check(P((u8*)v4)) )
  {
    t->at<u32>(48) = 2;
    mem<u32>(t) = reinterpret_cast<u32>(&em35_ken_die_task);
    return;
  }
  else
  {
    result = b_obj_disp_check(P((u8*)v4));
    if ( !result )
      t->at<u32>(48) = 0;
    if ( t->at<u32>(48) )
    {
      mul_matrix(P((u8*)(v4 + 156)), P((u8*)(mem<u32>(v4 + 252) + 1176)), P(&t->at<u8>(56)));
      mul_matrix(P(&t->at<u8>(56)), P((u8*)(t->at<u32>(52) + 840)), P(&t->at<u8>(56)));
      mul_matrix(P((u8*)(v4 + 156)), P((u8*)(mem<u32>(v4 + 252) + 4248)), P(v10));
      rot_trans_vect(P((gc<u8>(0x80353180))), P((u8*)v9), P(v10));
      trans_matrix2(v9[0], v9[1], v9[2], P(&t->at<u8>(56)));
      mul_matrix( P((u8*)(v4 + 156)), P((u8*)(mem<u32>(v4 + 252) + 48 * t->at<u32>(40) + 3864)), P(v10));
      v6 = v4;
      v7 = P((u8*)gc<u8>(0x80353168));
      for ( i = 0; i < 2; ++i )
      {
        rot_trans_vect(P(v7), P((u8*)(v6 + 42716)), P(v10));
        v7 += 12;
        v6 += 12;
      }
    }
  }
  return;
}

// 80138D70 em35_ken_init_task__FP7task_st
void em35_ken_init_task(task_st* t) {
    alignas(8) u8 frame_[3096] = {};  // original stack layout
    f32 (&v9)[3] = *reinterpret_cast<f32 (*)[3]>(frame_ + 8);
    MATRIX (&v10)[64] = *reinterpret_cast<MATRIX (*)[64]>(frame_ + 20);
    u64 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 result = 0;
    s32 v7 = 0;
    u8* v8 = nullptr;

  t->at<u32>(40) = 8;
  t->at<u32>(44) = 1;
  v2 = name2id("e_psds00");
  t->at<u32>(52) = P(alloc_chr_info(v2));
  mem<u16>(t->at<u32>(52) + 8) = 0;
  mem<u16>(t->at<u32>(52) + 12) = 0;
  mem<u16>(t->at<u32>(52) + 14) = 1;
  set_chr_anim(P(t->at<u32>(52)));
  make_efc(144, P(&t->at<u8>(56)), P(&t->at<u8>(48)), 0, P(t), 0.0f, 0.0f, 0.0f, 1.0f);
  mem<u32>(t) = reinterpret_cast<u32>(&em35_ken_task);
  v3 = G<s32>(0x805ABDF8);
  v4 = mem<u32>(t->at<u32>(12) + 156);
  t->at<u32>(48) = 1;
  v5 = v3 + 43896 * v4;
  if ( b_disp_task_kill_check(P((u8*)v5)) )
  {
    t->at<u32>(48) = 2;
    mem<u32>(t) = reinterpret_cast<u32>(&em35_ken_die_task);
    return;
  }
  else
  {
    result = b_obj_disp_check(P((u8*)v5));
    if ( !result )
      t->at<u32>(48) = 0;
    if ( t->at<u32>(48) )
    {
      mul_matrix(P((u8*)(v5 + 156)), P((u8*)(mem<u32>(v5 + 252) + 1176)), P(&t->at<u8>(56)));
      mul_matrix(P(&t->at<u8>(56)), P((u8*)(t->at<u32>(52) + 840)), P(&t->at<u8>(56)));
      mul_matrix(P((u8*)(v5 + 156)), P((u8*)(mem<u32>(v5 + 252) + 4248)), P(v10));
      rot_trans_vect(P((gc<u8>(0x80353180))), P((u8*)v9), P(v10));
      trans_matrix2(v9[0], v9[1], v9[2], P(&t->at<u8>(56)));
      mul_matrix( P((u8*)(v5 + 156)), P((u8*)(mem<u32>(v5 + 252) + 48 * t->at<u32>(40) + 3864)), P(v10));
      v7 = 0;
      v8 = P((u8*)gc<u8>(0x80353168));
      do
      {
        rot_trans_vect(P(v8), P((u8*)(v5 + 42716)), P(v10));
        ++v7;
        v8 += 12;
        v5 += 12;
      }
      while ( v7 < 2 );
    }
  }
  return;
}

// 80138F50 em35_extra_open__FP7task_st
void em35_extra_open(task_st* t) {
  { b_make_task(em35_ken_init_task, P(t), 0x24270200u); return; }
}

// 80138F84 em37_skill139__FP7task_st
void em37_skill139(task_st* t) {
    s32 result = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    f32* v8 = nullptr;
    f64 v9 = 0;
    f64 v10 = 0;
    f32* v11 = nullptr;
    f64 v12 = 0;
    f64 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    f32* v16 = nullptr;
    f64 v17 = 0;
    f64 v18 = 0;

  result = t->at<u8>(26);
  if ( (s8)result == 1 )
  {
    while ( 1 )
    {
      result = b_seq(P(&t->at<u8>(52)), P(t), P(t->at<u32>(156)));
      if ( !result )
        break;
      v5 = mem<s16>(result + 2);
      if ( v5 == 49 )
      {
        ++t->at<u8>(26);
        break;
      }
      if ( v5 == 71 )
      {
        if ( mem<u16>(result + 4) == 1 )
        {
          if ( mem<u32>(G<s32>(0x805ABDF8) + 614696) == 1 )
          {
            v8 = P((f32*)((char*)mem<u32>(gc<u8>(0x80335394) + 4 * (mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 16) - 1)) + 12 * t->at<u32>(156) - 48));
            v9 = mem<f32>(v8);
            v10 = mem<f32>(v8 + (2));
            unit_matrix(P(&t->at<u8>(168)));
            trans_matrix(v9, -10.0f, v10, P(&t->at<u8>(168)));
            make_efc(136, P(&t->at<u8>(168)), P(&t->at<u8>(152)), 0, P(t), 0.0f, 0.0f, 0.0f, 1.0f);
            v11 = P((f32*)((char*)mem<u32>(gc<u8>(0x80335394) + 4 * (mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 16) - 1)) + 12 * t->at<u32>(156) - 24));
            v12 = mem<f32>(v11);
            v13 = mem<f32>(v11 + (2));
            unit_matrix(P(&t->at<u8>(216)));
            trans_matrix(v12, -10.0f, v13, P(&t->at<u8>(216)));
            make_efc(136, P(&t->at<u8>(216)), P(&t->at<u8>(152)), 0, P(t), 0.0f, 0.0f, 0.0f, 1.0f);
            if ( t->at<s32>(160) < 130 )
              t->at<u32>(160) = 130;
          }
          else
          {
            v14 = t->at<u32>(156);
            v15 = v14 + 1;
            if ( !mem<u16>(G<s32>(0x805ABDF8) + 43896 * (v14 - 1)) )
              v15 = v14 - 1;
            v16 = P((f32*)((char*)mem<u32>(gc<u8>(0x80335394) + 4 * (mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 16) - 1)) + 12 * v15 - 36));
            v17 = mem<f32>(v16);
            v18 = mem<f32>(v16 + (2));
            unit_matrix(P(&t->at<u8>(168)));
            trans_matrix(v17, -10.0f, v18, P(&t->at<u8>(168)));
            make_efc(136, P(&t->at<u8>(168)), P(&t->at<u8>(152)), 0, P(t), 0.0f, 0.0f, 0.0f, 1.0f);
            if ( t->at<s32>(160) < 130 )
              t->at<u32>(160) = 130;
          }
          b_stream_start(507);
        }
        else if ( !mem<u16>(result + 4) )
        {
          if ( mem<u32>(G<s32>(0x805ABDF8) + 614696) == 1 )
          {
            game_rand();
            b_enemy_add2(P(t), P(t->at<u32>(156) - 1), mem<s16>(gc<u8>(0x805AB928)));
            game_rand();
            b_enemy_add2(P(t), P(t->at<u32>(156) + 1), mem<s16>(gc<u8>(0x805AB928)));
          }
          else
          {
            v6 = t->at<u32>(156);
            v7 = v6 + 1;
            if ( !mem<u16>(G<s32>(0x805ABDF8) + 43896 * (v6 - 1)) )
              v7 = v6 - 1;
            game_rand();
            b_enemy_add2(P(t), v7, mem<s16>(gc<u8>(0x805AB928)));
          }
        }
      }
    }
  }
  else if ( (s8)result >= 1 )
  {
    if ( (s8)result < 3 && !t->at<u32>(160) )
    {
      result = b_get_judgment_cnt();
      if ( !result )
      {
        result = t->at<u8>(25) + 1;
        t->at<u8>(25) = P(result);
        t->at<u8>(26) = 0;
      }
    }
  }
  else if ( (result & 0x80u) == 0 )
  {
    t->at<u8>(26) = P(result + 1);
  }
  return;
}

// 80139320 em37_disp_task__FP7task_st
void em37_disp_task(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;

  v2 = t->at<u32>(12);
  v3 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(v2 + 156);
  if ( b_disp_task_kill_check(P((u8*)v3)) )
  {
    Se_Off(0, mem<s16>(v3 + 43868));
    return kill_task(P(t));
  }
  else
  {
    if ( b_obj_disp_check(P((u8*)v3)) )
      btl_normal_disp( P((u8*)v3), P(mem<u32>(v2 + 40)), P(mem<u32>(v2 + 44)), P(mem<u32>(v2 + 48)));
    { b_em_se_ctrl(P((u8*)v3)); return; }
  }
}

// 801393CC sub_801393CC
s32 sub_801393CC(s32 a1) {
    s32 v1 = 0;

  v1 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(a1 + 156);
  mem<f32>(v1 + 60) = mem<f32>(v1 + 60) + 1000.0f;
  mem<f32>(v1 + 72) = mem<f32>(v1 + 60);
  mem<u16>(v1 + 43868) = 435;
  return v1 + 0x10000;
}

// 8013940C em39_skill140__FP7task_st
void em39_skill140(task_st* t) {
    s32 result = 0;
    s32 v5 = 0;
    u32 v6 = 0;
    u32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    u32 v10 = 0;
    f32* v11 = nullptr;
    f64 v12 = 0;
    f64 v13 = 0;
    f32* v14 = nullptr;
    f64 v15 = 0;
    f64 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    f32* v19 = nullptr;
    f64 v20 = 0;
    f64 v21 = 0;

  result = t->at<u8>(26);
  if ( (s8)result == 1 )
  {
    while ( 1 )
    {
      result = b_seq(P(&t->at<u8>(52)), P(t), P(t->at<u32>(156)));
      if ( !result )
        break;
      v5 = mem<s16>(result + 2);
      if ( v5 == 49 )
      {
        ++t->at<u8>(26);
        break;
      }
      if ( v5 == 71 )
      {
        if ( mem<u16>(result + 4) == 1 )
        {
          if ( mem<u32>(G<s32>(0x805ABDF8) + 614696) == 1 )
          {
            v11 = P((f32*)((char*)mem<u32>(gc<u8>(0x80335394) + 4 * (mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 16) - 1)) + 12 * t->at<u32>(156) - 48));
            v12 = mem<f32>(v11);
            v13 = mem<f32>(v11 + (2));
            unit_matrix(P(&t->at<u8>(168)));
            trans_matrix(v12, -10.0f, v13, P(&t->at<u8>(168)));
            make_efc(136, P(&t->at<u8>(168)), P(&t->at<u8>(152)), 0, P(t), 0.0f, 0.0f, 0.0f, 1.0f);
            v14 = P((f32*)((char*)mem<u32>(gc<u8>(0x80335394) + 4 * (mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 16) - 1)) + 12 * t->at<u32>(156) - 24));
            v15 = mem<f32>(v14);
            v16 = mem<f32>(v14 + (2));
            unit_matrix(P(&t->at<u8>(216)));
            trans_matrix(v15, -10.0f, v16, P(&t->at<u8>(216)));
            make_efc(136, P(&t->at<u8>(216)), P(&t->at<u8>(152)), 0, P(t), 0.0f, 0.0f, 0.0f, 1.0f);
            if ( t->at<s32>(160) < 130 )
              t->at<u32>(160) = 130;
          }
          else
          {
            v17 = t->at<u32>(156);
            v18 = v17 + 1;
            if ( !mem<u16>(G<s32>(0x805ABDF8) + 43896 * (v17 - 1)) )
              v18 = v17 - 1;
            v19 = P((f32*)((char*)mem<u32>(gc<u8>(0x80335394) + 4 * (mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 16) - 1)) + 12 * v18 - 36));
            v20 = mem<f32>(v19);
            v21 = mem<f32>(v19 + (2));
            unit_matrix(P(&t->at<u8>(168)));
            trans_matrix(v20, -10.0f, v21, P(&t->at<u8>(168)));
            make_efc(136, P(&t->at<u8>(168)), P(&t->at<u8>(152)), 0, P(t), 0.0f, 0.0f, 0.0f, 1.0f);
            if ( t->at<s32>(160) < 130 )
              t->at<u32>(160) = 130;
          }
          b_stream_start(507);
        }
        else if ( !mem<u16>(result + 4) )
        {
          if ( mem<u32>(G<s32>(0x805ABDF8) + 614696) == 1 )
          {
            v6 = game_rand();
            b_enemy_add2( P(t), P(t->at<u32>(156) - 1), mem<s16>(gc<u8>(0x805AB930) + 2 * (rol32((v6 << 30) - (v6 >> 31), 2) + (v6 >> 31))));
            v7 = game_rand();
            b_enemy_add2( P(t), P(t->at<u32>(156) + 1), mem<s16>(gc<u8>(0x805AB930) + 2 * (rol32((v7 << 30) - (v7 >> 31), 2) + (v7 >> 31))));
          }
          else
          {
            v8 = t->at<u32>(156);
            v9 = v8 + 1;
            if ( !mem<u16>(G<s32>(0x805ABDF8) + 43896 * (v8 - 1)) )
              v9 = v8 - 1;
            v10 = game_rand();
            b_enemy_add2(P(t), v9, mem<s16>(gc<u8>(0x805AB930) + 2 * (rol32((v10 << 30) - (v10 >> 31), 2) + (v10 >> 31))));
          }
        }
      }
    }
  }
  else if ( (s8)result >= 1 )
  {
    if ( (s8)result < 3 && !t->at<u32>(160) )
    {
      result = b_get_judgment_cnt();
      if ( !result )
      {
        result = t->at<u8>(25) + 1;
        t->at<u8>(25) = P(result);
        t->at<u8>(26) = 0;
      }
    }
  }
  else if ( (result & 0x80u) == 0 )
  {
    t->at<u8>(26) = P(result + 1);
  }
  return;
}

// 80139870 sub_80139870
s32 sub_80139870(s32 a1) {
    char v2 = 0;
    s32 result = 0;
    u32* v4 = nullptr;
    s32 v5 = 0;
    f64 v6 = 0;

  v2 = mem<u8>(a1 + 26);
  result = 43896 * mem<u32>(a1 + 156);
  v4 = P((u32*)(G<s32>(0x805ABDF8) + result));
  if ( v2 == 1 )
  {
    while ( 1 )
    {
      result = b_seq(P((u8*)(a1 + 52)), P((u32)a1), P(mem<u32>(a1 + 156)));
      if ( !result )
        break;
      v5 = mem<s16>(result + 2);
      if ( v5 == 49 )
      {
        result = mem<u8>(a1 + 26);
        mem<u8>(a1 + 26) = P(result + 1);
        return result;
      }
      if ( v5 == 71 )
      {
        v6 = 0.0f;
        mem<u32>(a1 + 168) = 1;
        make_efc(461, P(v4 + 39), P(a1 + 168), P(v4 + 10650), P(a1), v6, v6, v6, 1.0f);
      }
    }
  }
  else if ( v2 >= 1 )
  {
    if ( v2 < 3 && !mem<u32>(a1 + 160) )
    {
      result = b_get_judgment_cnt();
      if ( !result )
      {
        result = mem<u8>(a1 + 25) + 1;
        mem<u8>(a1 + 25) = P(result);
        mem<u8>(a1 + 26) = 0;
      }
    }
  }
  else if ( v2 >= 0 )
  {
    mem<u32>(v4 + (100)) = 100;
    mem<u32>(v4 + (102)) = 100;
    mem<u32>(v4 + (124)) = 100;
    mem<u32>(v4 + (143)) |= 8u;
    mem<u32>(v4 + (142)) |= 2u;
    result = mem<u8>(a1 + 26);
    mem<u8>(a1 + 26) = P(result + 1);
  }
  return result;
}

// 80139A34 sub_80139A34
s32 sub_80139A34(s32 a1) {
    s32 result = 0;

  result = G<s32>(0x805ABDF8) + 43896 * mem<u32>(a1 + 156) + 0x10000;
  mem<u32>(result - 21744) = P(0x801399C8u);
  mem<u32>(result - 21732) = P(0x801397F0u);
  return result;
}

// 80139A6C sub_80139A6C
s32 sub_80139A6C(s32 a1) {
    s32 result = 0;

  result = 43896 * mem<u32>(a1 + 156);
  mem<f32>(G<s32>(0x805ABDF8) + result + 124) = -1000.0f;
  return result;
}

// 80139A90 em_skill062__FP7task_st
void em_skill062(task_st* t) {
    s32 result = 0;
    s8 v3 = 0;
    s16* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 enemy_entry_pos__Fv = 0;

  v3 = t->at<u8>(26);
  result = t->at<u32>(156);
  v4 = P((s16*)(G<s32>(0x805ABDF8) + 43896 * result));
  if ( v3 == 2 )
  {
    v7 = mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 16);
    if ( v7 == mem<u32>(G<s32>(0x805ABDF8) + 614696) )
      goto LABEL_17;
    v8 = 3;
    if ( mem<u16>(G<s32>(0x805ABDF8) + 131688) )
    {
      v8 = 4;
      if ( mem<u16>(G<s32>(0x805ABDF8) + 175584) )
      {
        v8 = 5;
        if ( mem<u16>(G<s32>(0x805ABDF8) + 219480) )
        {
          v8 = 6;
          if ( mem<u16>(G<s32>(0x805ABDF8) + 263376) )
            v8 = 7;
        }
      }
    }
    if ( v8 == 7 || v8 - 3 >= v7 )
    {
LABEL_17:
      b_mess_entry(result, 0, 35, 1);
    }
    else
    {
      enemy_entry_pos__Fv = b_get_enemy_entry_pos();
      if ( enemy_entry_pos__Fv != -1 )
      {
        b_enemy_add2(P(t), enemy_entry_pos__Fv, mem<s16>(v4 + (1)));
        unit_matrix(P(&t->at<u8>(168)));
        trans_matrix( mem<f32>(G<s32>(0x805ABDF8) + 43896 * enemy_entry_pos__Fv + 72), -10.0f, mem<f32>(G<s32>(0x805ABDF8) + 43896 * enemy_entry_pos__Fv + 80), P(&t->at<u8>(168)));
        make_efc(136, P(&t->at<u8>(168)), P(&t->at<u8>(152)), 0, P(t), 0.0f, 0.0f, 0.0f, 1.0f);
        if ( t->at<s32>(160) < 130 )
          t->at<u32>(160) = 130;
        b_stream_start(507);
      }
    }
    ++t->at<u8>(26);
  }
  else if ( v3 >= 2 )
  {
    if ( v3 < 4 && !t->at<u32>(160) )
    {
      result = b_get_judgment_cnt();
      if ( !result )
      {
        result = t->at<u8>(25) + 1;
        t->at<u8>(25) = P(result);
        t->at<u8>(26) = 0;
      }
    }
  }
  else if ( v3 )
  {
    if ( v3 >= 0 )
    {
      while ( 1 )
      {
        result = b_seq(P(&t->at<u8>(52)), P(t), P(t->at<u32>(156)));
        if ( !result )
          break;
        if ( mem<u16>(result + 2) == 49 )
        {
          result = t->at<u8>(26);
          t->at<u8>(26) = P(result + 1);
          return;
        }
      }
    }
  }
  else
  {
    v5 = 0;
    v6 = 0;
    while ( v5 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
    {
      b_add_judgment_list( P(t->at<u32>(156)), P(mem<u32>(G<s32>(0x805ABDF8) + v6 + 614724)), mem<s16>(v4 + (4)), mem<s16>(v4 + (5)), P(&t->at<u8>(52)), 100);
      v6 += 4;
      ++v5;
    }
    b_mess_entry(P(t->at<u32>(156)), 0, 34, 1);
    ++t->at<u8>(26);
  }
  return;
}

// 80139D3C em45_disp_task__FP7task_st
void em45_disp_task(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 result = 0;
    u32 v5 = 0;
    u32 v6 = 0;
    u32 color__FUlUl = 0;
    u64 v8 = 0;

  v2 = t->at<u32>(12);
  v3 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(v2 + 156);
  if ( b_disp_task_kill_check(P((u8*)v3)) )
    return kill_task(P(t));
  v5 = mem<u32>(v3 + 32);
  result = b_obj_disp_check(P((u8*)v3));
  if ( result )
  {
    if ( mem<u32>(v3 + 16) == 19 )
    {
      v6 = set_rgba(v5, 10);
      color__FUlUl = b_get_color( v6, (u8)v5 | (v5 << 8) & 0xFF00 | (v5 << 24) | (v5 << 16) & 0xFF0000);
    }
    else
    {
      color__FUlUl = set_rgba(v5, 10);
    }
    v8 = name2id("e78_3");
    disp_eob_extra( P((u8*)(v3 + 156)), P((u8*)(mem<u32>(v3 + 252) + 3864)), v8, color__FUlUl, 20, 12, nullptr);
    { btl_normal_disp( P((u8*)v3), P(mem<u32>(v2 + 40)), P(mem<u32>(v2 + 44)), P(mem<u32>(v2 + 48))); return; }
  }
  return;
}

// 80139E78 em46_disp_task__FP7task_st
void em46_disp_task(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 result = 0;
    u32 v5 = 0;
    u32 v6 = 0;
    u32 color__FUlUl = 0;
    u64 v8 = 0;

  v2 = t->at<u32>(12);
  v3 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(v2 + 156);
  if ( b_disp_task_kill_check(P((u8*)v3)) )
    return kill_task(P(t));
  v5 = mem<u32>(v3 + 32);
  result = b_obj_disp_check(P((u8*)v3));
  if ( result )
  {
    v6 = set_rgba(v5, 0);
    color__FUlUl = b_get_color(v6, (u8)v5 | (v5 << 8) & 0xFF00 | (v5 << 24) | (v5 << 16) & 0xFF0000);
    v8 = name2id("e78_2");
    disp_eob_extra( P((u8*)(v3 + 156)), P((u8*)(mem<u32>(v3 + 252) + 3864)), v8, color__FUlUl, 20, 12, nullptr);
    result = btl_normal_disp( P((u8*)v3), P(mem<u32>(v2 + 40)), P(mem<u32>(v2 + 44)), P(mem<u32>(v2 + 48)));
  }
  if ( mem<u32>(v2 + 152) != 2 )
  {
    result = b_obj_disp_check(P((u8*)v3));
    if ( result )
      mem<u32>(v2 + 152) = 1;
    else
      mem<u32>(v2 + 152) = 0;
  }
  return;
}

// 80139F94 sub_80139F94
s32 sub_80139F94(s32 result) {
  mem<u32>(result + 152) = 2;
  return result;
}

// 80139FA0 em46_extra_open__FP7task_st
void em46_extra_open(task_st* t) {
    f64 v1 = 0;
    f64 v2 = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;

  v1 = 0.0f;
  v2 = 0.0f;
  v3 = 1.0f;
  v4 = 0.0f;
  v5 = G<s32>(0x805ABDF8);
  v6 = 43896 * t->at<u32>(156);
  t->at<u32>(152) = 1;
  v7 = v5 + v6;
  make_efc(220, P(v5 + v6 + 156), P(&t->at<u8>(152)), P(v5 + v6 + 42600), P(t), v1, v2, v4, v3);
  mem<u32>(v7 + 43820) = P(0x80139F94u);
  return;
}

// 8013A020 em4b_idol_task__FP7task_st
void em4b_idol_task(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 result = 0;
    s32 v7 = 0;
    s32 v8 = 0;

  v3 = t->at<u32>(156);
  v2 = t->at<u32>(172);
  v4 = G<s32>(0x805ABDF8) + 43896 * v2;
  v5 = G<s32>(0x805ABDF8) + 43896 * v3;
  result = b_life_check(v2);
  if ( result )
  {
    if ( !mem<u16>(v5 + 238) )
    {
      if ( mem<u16>(v4 + 232) == 1033 )
      {
        if ( t->at<u32>(168) == 1033 )
        {
          result = mem<u32>(v5 + 252);
          if ( mem<u16>(result + 18) )
          {
            if ( mem<u16>(v5 + 232) == 1024 )
            {
              mem<u16>(v5 + 232) = 1025;
              result = B_EM_SET_ANIM(P((u8*)v5), mem<s16>(v5 + 232), 0, 1);
            }
          }
        }
        else
        {
          mem<u16>(v5 + 232) = 1024;
          result = B_EM_SET_ANIM(P((u8*)v5), mem<s16>(v5 + 232), -3, 0);
        }
      }
      else if ( !mem<u16>(v5 + 6) )
      {
        v7 = mem<s16>(v5 + 232);
        if ( v7 == 1025 && (v8 = mem<u32>(v5 + 252), result = mem<s16>(v8 + 16), mem<s16>(v8 + 12) == result - 1) )
        {
          mem<u16>(v5 + 232) = 1026;
          result = B_EM_SET_ANIM(P((u8*)v5), mem<s16>(v5 + 232), 0, 0);
        }
        else if ( v7 == 1026 )
        {
          result = mem<u32>(v5 + 252);
          if ( mem<u16>(result + 18) )
          {
            mem<u16>(v5 + 232) = P(mem<u16>(v5 + 234));
            result = B_EM_SET_ANIM( P((u8*)v5), mem<s16>(v5 + 232), -mem<s16>((u32)((gc<u8>(0x8031D2F0))) + 2 * (52 * mem<s16>(v5 + 2) + 29)), 1);
          }
        }
      }
    }
    t->at<u32>(168) = P(mem<s16>(v4 + 232));
  }
  return;
}

// 8013A1AC sub_8013A1AC
u32* sub_8013A1AC(u32* result) {
    s32 v1 = 0;
    f64 v2 = 0;
    f64 v3 = 0;
    s32 v4 = 0;

  v1 = mem<u32>(result + (3));
  v2 = -1000.0f;
  v3 = -500.0f;
  v4 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(result + (39));
  mem<f32>(v4 + 76) = -1000.0f;
  mem<f32>(v4 + 64) = v2;
  mem<f32>(v4 + 124) = v3;
  mem<u32>(v4 + 43812) = P(reinterpret_cast<u32>(&em4b_idol_task));
  mem<u32>(result + (43)) = P(mem<u32>(v1 + 156));
  return result;
}

// 8013A1F8 em67_skill074__FP7task_st
void em67_skill074(task_st* t) {
    s8 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;

  v2 = t->at<u8>(26);
  result = 43896 * t->at<u32>(156);
  v4 = G<s32>(0x805ABDF8) + result;
  if ( v2 == 1 )
  {
    if ( !mem<u16>(v4 + 4) )
    {
      mem<u32>(v4 + 500) = 0;
      mem<u32>(v4 + 332) = 0;
      mem<u32>(v4 + 504) = 0;
      ++t->at<u8>(26);
    }
  }
  else if ( v2 >= 1 )
  {
    if ( v2 < 3 && !t->at<u32>(160) )
    {
      result = b_get_judgment_cnt();
      if ( !result )
      {
        t->at<u8>(25) = 10;
        t->at<u8>(26) = 0;
        return;
      }
    }
  }
  else if ( v2 >= 0 )
  {
    mem<u16>(v4 + 44) = 2;
    mem<u16>(v4 + 46) = 255;
    Se_On(0, 29, 0);
    ++t->at<u8>(26);
  }
  return;
}

// 8013A2E8 sub_8013A2E8
s32 sub_8013A2E8(s32 a1) {
    s32 v2 = 0;
    u8* v3 = nullptr;
    s32 result = 0;

  v2 = mem<u32>(a1 + 12);
  v3 = P((u8*)(G<s32>(0x805ABDF8) + 43896 * mem<u32>(v2 + 156)));
  if ( b_disp_task_kill_check(P(v3)) )
    { kill_task(P((u32)a1)); return 0; }
  result = b_obj_disp_check(P(v3));
  if ( result )
    result = btl_normal_disp(P(v3), P(mem<u32>(v2 + 40)), P(mem<u32>(v2 + 44)), P(mem<u32>(v2 + 48)));
  if ( mem<u32>(v2 + 152) != 2 )
  {
    result = b_obj_disp_check(P(v3));
    if ( result )
      mem<u32>(v2 + 152) = 1;
    else
      mem<u32>(v2 + 152) = 0;
  }
  return result;
}

// 8013A3AC sub_8013A3AC
u32* sub_8013A3AC(s32 a1) {
    s32 v1 = 0;
    s32 v2 = 0;
    u32* result = nullptr;

  v1 = G<s32>(0x805ABDF8);
  v2 = 43896 * mem<u32>(a1 + 156);
  mem<u32>(a1 + 152) = 2;
  result = P(mem<u32>(v1 + v2 + 42652));
  mem<u32>(result + (1)) = 0;
  mem<u32>(result) = 0;
  return result;
}

// 8013A3E4 sub_8013A3E4
s32 sub_8013A3E4(s32 result) {
  if ( mem<u32>(G<s32>(0x805ABDF8) + 43896 * mem<u32>(result + 156) + 52) )
    mem<u32>(result + 40) = P("e71_1");
  else
    mem<u32>(result + 40) = P("e71");
  return result;
}

// 8013A420 em71_extra_open__FP7task_st
void em71_extra_open(task_st* t) {
    s32 v2 = 0;
    u64 v3 = 0;
    f64 v4 = 0;

  v2 = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(156);
  v3 = name2id("E_KNED00");
  mem<u32>(v2 + 42652) = P(alloc_chr_info(v3));
  mem<u16>(mem<u32>(v2 + 42652) + 8) = 0;
  mem<u16>(mem<u32>(v2 + 42652) + 12) = 0;
  mem<u16>(mem<u32>(v2 + 42652) + 14) = 1;
  set_chr_anim(P(mem<u32>(v2 + 42652)));
  v4 = 0.0f;
  t->at<u32>(152) = 1;
  make_efc(332, P(v2 + 156), P(&t->at<u8>(152)), P(v2 + 42600), P(t), v4, v4, v4, 1.0f);
  mem<u32>(v2 + 43820) = P(0x8013A3ACu);
  mem<u32>(v2 + 43812) = P(0x8013A3E4u);
  return;
}

// 8013A4F8 em77_skill130__FP7task_st
void em77_skill130(task_st* t) {
    s8 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;

  v2 = t->at<u8>(26);
  result = 43896 * t->at<u32>(156);
  v4 = G<s32>(0x805ABDF8) + result;
  if ( v2 == 2 )
  {
    make_efc( 209, 0, 0, 0, P(t), (f32)(mem<f32>(v4 + 72) + mem<f32>(v4 + 84)), -10.0f, (f32)(mem<f32>(v4 + 80) + mem<f32>(v4 + 92)), 1.0f);
    make_efc( 4, 0, 0, 0, P(t), (f32)(mem<f32>(v4 + 72) + mem<f32>(v4 + 84)), (f32)(mem<f32>(v4 + 76) + mem<f32>(v4 + 88)), (f32)(mem<f32>(v4 + 80) + mem<f32>(v4 + 92)), 1.0f);
    Se_On(0, 30, 0);
    t->at<u32>(32) = 0;
    ++t->at<u8>(26);
  }
  else if ( v2 >= 2 )
  {
    if ( v2 == 4 )
    {
      if ( !t->at<u32>(160) )
      {
        result = b_get_judgment_cnt();
        if ( !result )
        {
          t->at<u8>(25) = 11;
          t->at<u8>(26) = 0;
          return;
        }
      }
    }
    else if ( v2 < 4 )
    {
      result = t->at<u32>(32);
      t->at<u32>(32) = P(result + 1);
      if ( t->at<u32>(32) == 30 )
        mem<u16>(v4 + 4) = 0;
      if ( t->at<s32>(32) > 60 )
      {
        enemy_close(P(t));
        ++t->at<u8>(26);
      }
    }
  }
  else if ( v2 )
  {
    if ( v2 >= 0 )
    {
      while ( 1 )
      {
        result = b_seq(P(&t->at<u8>(52)), P(t), P(t->at<u32>(156)));
        if ( !result )
          break;
        if ( mem<u16>(result + 2) == 49 )
        {
          mem<u32>(v4 + 336) = 0;
          result = t->at<u8>(26);
          t->at<u8>(26) = P(result + 1);
          return;
        }
      }
    }
  }
  else
  {
    v5 = 0;
    v6 = 0;
    while ( v5 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
    {
      v7 = mem<u32>(G<s32>(0x805ABDF8) + v6 + 614724);
      if ( mem<s16>(v4 + 12) != v7 )
        b_add_judgment_list( P(t->at<u32>(156)), v7, mem<s16>(v4 + 8), mem<s16>(v4 + 10), P(&t->at<u8>(52)), 100);
      v6 += 4;
      ++v5;
    }
    ++t->at<u8>(26);
  }
  return;
}

// 8013A738 em77_skill129__FP7task_st
void em77_skill129(task_st* t) {
    s32 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    s32 v5 = 0;

  v2 = t->at<u32>(156);
  result = t->at<u8>(26);
  v4 = G<s32>(0x805ABDF8) + 43896 * v2;
  if ( (s8)result == 1 )
  {
    while ( 1 )
    {
      result = b_seq(P(&t->at<u8>(52)), P(t), P(t->at<u32>(156)));
      if ( !result )
        break;
      v5 = mem<s16>(result + 2);
      if ( v5 == 49 )
      {
        result = t->at<u8>(26);
        t->at<u8>(26) = P(result + 1);
        return;
      }
      if ( v5 == 71 )
        mem<u16>(v4 + 234) = 4;
    }
  }
  else if ( (s8)result >= 1 )
  {
    if ( (s8)result < 3 && !t->at<u32>(160) )
    {
      result = b_get_judgment_cnt();
      if ( !result )
      {
        result = t->at<u8>(25) + 1;
        t->at<u8>(25) = P(result);
        t->at<u8>(26) = 0;
      }
    }
  }
  else if ( (result & 0x80u) == 0 )
  {
    t->at<u8>(26) = P(result + 1);
  }
  return;
}

// 8013A838 em77_skill128__FP7task_st
void em77_skill128(task_st* t) {
    s32 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    s32 v5 = 0;

  v2 = t->at<u32>(156);
  result = t->at<u8>(26);
  v4 = G<s32>(0x805ABDF8) + 43896 * v2;
  if ( (s8)result == 1 )
  {
    while ( 1 )
    {
      result = b_seq(P(&t->at<u8>(52)), P(t), P(t->at<u32>(156)));
      if ( !result )
        break;
      v5 = mem<s16>(result + 2);
      if ( v5 == 49 )
      {
        result = t->at<u8>(26);
        t->at<u8>(26) = P(result + 1);
        return;
      }
      if ( v5 == 71 )
        mem<u16>(v4 + 234) = 3;
    }
  }
  else if ( (s8)result >= 1 )
  {
    if ( (s8)result < 3 && !t->at<u32>(160) )
    {
      result = b_get_judgment_cnt();
      if ( !result )
      {
        result = t->at<u8>(25) + 1;
        t->at<u8>(25) = P(result);
        t->at<u8>(26) = 0;
      }
    }
  }
  else if ( (result & 0x80u) == 0 )
  {
    t->at<u8>(26) = P(result + 1);
  }
  return;
}

// 8013A938 em77_skill127__FP7task_st
void em77_skill127(task_st* t) {
    s32 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    s32 v5 = 0;

  v2 = t->at<u32>(156);
  result = t->at<u8>(26);
  v4 = G<s32>(0x805ABDF8) + 43896 * v2;
  if ( (s8)result == 1 )
  {
    while ( 1 )
    {
      result = b_seq(P(&t->at<u8>(52)), P(t), P(t->at<u32>(156)));
      if ( !result )
        break;
      v5 = mem<s16>(result + 2);
      if ( v5 == 49 )
      {
        result = t->at<u8>(26);
        t->at<u8>(26) = P(result + 1);
        return;
      }
      if ( v5 == 71 )
        mem<u16>(v4 + 234) = 2;
    }
  }
  else if ( (s8)result >= 1 )
  {
    if ( (s8)result < 3 && !t->at<u32>(160) )
    {
      result = b_get_judgment_cnt();
      if ( !result )
      {
        result = t->at<u8>(25) + 1;
        t->at<u8>(25) = P(result);
        t->at<u8>(26) = 0;
      }
    }
  }
  else if ( (result & 0x80u) == 0 )
  {
    t->at<u8>(26) = P(result + 1);
  }
  return;
}

// 8013AA38 em78_disp_task__FP7task_st
void em78_disp_task(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 result = 0;
    u32 v5 = 0;
    u32 v6 = 0;
    u32 color__FUlUl = 0;
    u64 v8 = 0;

  v2 = t->at<u32>(12);
  v3 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(v2 + 156);
  if ( b_disp_task_kill_check(P((u8*)v3)) )
    return kill_task(P(t));
  v5 = mem<u32>(v3 + 32);
  result = b_obj_disp_check(P((u8*)v3));
  if ( result )
  {
    v6 = set_rgba(v5, 60);
    color__FUlUl = b_get_color(v6, (u8)v5 | (v5 << 8) & 0xFF00 | (v5 << 24) | (v5 << 16) & 0xFF0000);
    v8 = name2id("e78_1");
    disp_eob_extra( P((u8*)(v3 + 156)), P((u8*)(mem<u32>(v3 + 252) + 3864)), v8, color__FUlUl, 20, 12, nullptr);
    { btl_normal_disp( P((u8*)v3), P(mem<u32>(v2 + 40)), P(mem<u32>(v2 + 44)), P(mem<u32>(v2 + 48))); return; }
  }
  return;
}

// 8013AB24 em79_disp_task__FP7task_st
void em79_disp_task(task_st* t) {
    s32 v2 = 0;
    u8* v3 = nullptr;
    s32 result = 0;

  v2 = t->at<u32>(12);
  v3 = P((u8*)(G<s32>(0x805ABDF8) + 43896 * mem<u32>(v2 + 156)));
  if ( b_disp_task_kill_check(P(v3)) )
    return kill_task(P(t));
  result = b_obj_disp_check(P(v3));
  if ( result )
    result = btl_normal_disp(P(v3), P(mem<u32>(v2 + 40)), P(mem<u32>(v2 + 44)), P(mem<u32>(v2 + 48)));
  if ( mem<s32>(v2 + 152) < 2 )
  {
    result = b_obj_disp_check(P(v3));
    if ( result )
      mem<u32>(v2 + 152) = 1;
    else
      mem<u32>(v2 + 152) = 0;
  }
  return;
}

// 8013ABE8 sub_8013ABE8
u32* sub_8013ABE8(s32 a1) {
    s32 v1 = 0;
    s32 v2 = 0;
    u32* result = nullptr;

  v1 = G<s32>(0x805ABDF8);
  v2 = 43896 * mem<u32>(a1 + 156);
  mem<u32>(a1 + 152) = 2;
  result = P(mem<u32>(v1 + v2 + 42652));
  mem<u32>(result + (1)) = 0;
  mem<u32>(result) = 0;
  return result;
}

// 8013AC20 em79_extra_open__FP7task_st
void em79_extra_open(task_st* t) {
    s32 v2 = 0;
    u64 v3 = 0;
    f64 v4 = 0;

  v2 = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(156);
  v3 = name2id(P(mem<u32>(gc<u8>(0x805AB938))));
  mem<u32>(v2 + 42652) = P(alloc_chr_info(v3));
  mem<u16>(mem<u32>(v2 + 42652) + 8) = 0;
  mem<u16>(mem<u32>(v2 + 42652) + 12) = 0;
  mem<u16>(mem<u32>(v2 + 42652) + 14) = 1;
  set_chr_anim(P(mem<u32>(v2 + 42652)));
  v4 = 0.0f;
  t->at<u32>(152) = 1;
  make_efc(247, P(v2 + 156), P(&t->at<u8>(152)), P(v2 + 42600), P(t), v4, v4, v4, 1.0f);
  mem<u32>(v2 + 43820) = P(0x8013ABE8u);
  return;
}

// 8013ACEC em81_extra_open__FP7task_st
void em81_extra_open(task_st* t) {
  t->at<u32>(40) = P("e81");
  return em27_extra_open(P(t));
}

// 8013AD14 em82_extra_open__FP7task_st
void em82_extra_open(task_st* t) {
  t->at<u32>(40) = P("e82");
  return em27_extra_open(P(t));
}

// 8013AD3C em83_extra_open__FP7task_st
void em83_extra_open(task_st* t) {
  t->at<u32>(40) = P("e83");
  return em27_extra_open(P(t));
}

// 8013AD64 em84_extra_open__FP7task_st
void em84_extra_open(task_st* t) {
  t->at<u32>(40) = P("e84");
  return em27_extra_open(P(t));
}

// 8013AD8C em85_extra_open__FP7task_st
void em85_extra_open(task_st* t) {
  t->at<u32>(40) = P("e85");
  return em27_extra_open(P(t));
}

// 8013ADB4 em86_extra_open__FP7task_st
void em86_extra_open(task_st* t) {
  t->at<u32>(40) = P("e86");
  return em27_extra_open(P(t));
}

// 8013ADDC em87_extra_open__FP7task_st
void em87_extra_open(task_st* t) {
  t->at<u32>(40) = P("e87");
  return em27_extra_open(P(t));
}

// 8013AE04 em88_extra_open__FP7task_st
void em88_extra_open(task_st* t) {
  t->at<u32>(40) = P("e88");
  return em27_extra_open(P(t));
}
