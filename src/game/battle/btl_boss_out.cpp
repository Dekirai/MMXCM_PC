// btl_boss_out.o: draft translation, see work/tools/dec2cpp.py.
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

// 800E8F68 get_bonus_exp__FP15B_BOSS_OUT_WORK
s32 get_bonus_exp(u8* a1) {
    s32 v1 = 0;
    s32 v2 = 0;
    s32 v3 = 0;

  at<u32>(a1, 16) = 0;
  v1 = mem<u32>(G<s32>(0x805ABDF8) + 1940960);
  if ( v1 == 1 )
  {
    at<u32>(a1, 16) += 5;
  }
  else if ( v1 == 2 )
  {
    at<u32>(a1, 16) += mem<u32>(G<s32>(0x805ABDF8) + 1921724);
  }
  if ( !mem<u32>(G<s32>(0x805ABDF8) + 1940952) )
    at<u32>(a1, 16) += 10;
  if ( mem<u32>(G<s32>(0x805ABDF8) + 1940948) || story_boss_weak_point() )  // port: randomized story bosses
    at<u32>(a1, 16) += 10;
  if ( !mem<u32>(G<s32>(0x805ABDF8) + 1940956) )
    at<u32>(a1, 16) += 10;
  v2 = story_boss_bonus_turns(mem<u32>(G<s32>(0x805ABDF8) + 1921640));  // port: randomized story bosses
  if ( v2 > 8 )
  {
    if ( v2 > 16 )
    {
      if ( v2 > 24 )
      {
        if ( v2 > 32 )
        {
          if ( v2 > 40 )
          {
            if ( v2 > 48 )
            {
              if ( v2 <= 64 )
                at<u32>(a1, 16) += 5;
            }
            else
            {
              at<u32>(a1, 16) += 10;
            }
          }
          else
          {
            at<u32>(a1, 16) += 20;
          }
        }
        else
        {
          at<u32>(a1, 16) += 30;
        }
      }
      else
      {
        at<u32>(a1, 16) += 40;
      }
    }
    else
    {
      at<u32>(a1, 16) += 50;
    }
  }
  else
  {
    at<u32>(a1, 16) += 100;
  }
  v3 = at<u32>(a1, 16);
  if ( v3 > 10 )
  {
    if ( v3 > 20 )
    {
      if ( v3 > 40 )
      {
        if ( v3 > 60 )
        {
          if ( v3 > 80 )
          {
            if ( v3 > 100 )
              at<u32>(a1, 20) = 100;
            else
              at<u32>(a1, 20) = 75;
          }
          else
          {
            at<u32>(a1, 20) = 50;
          }
        }
        else
        {
          at<u32>(a1, 20) = 30;
        }
      }
      else
      {
        at<u32>(a1, 20) = 20;
      }
    }
    else
    {
      at<u32>(a1, 20) = 10;
    }
  }
  else
  {
    at<u32>(a1, 20) = 0;
  }
  return (s32)a1;
}

// 800E9148 b_boss_out_task3__FP7task_st
void b_boss_out_task3(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = mem<u32>(a1 + 12);
  v3 = (s8)mem<u8>(a1 + 24);
  if ( v3 == 1 )
  {
    a1 = P((u32)arc_sync(0));
    if ( !a1 )
    {
      mem<u16>(G<s32>(0x805ABDF8) + 43896 * (mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 17) + 3) + 6) = 2;
      mem<u16>(G<s32>(0x805ABDF8) + 43896 * (mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 17) + 3) + 8) = P(mem<u16>(v2 + 168) - 4);
      ++t->at<u8>(24);
    }
  }
  else if ( v3 >= 1 )
  {
    if ( v3 < 3 && mem<u16>(G<s32>(0x805ABDF8) + 43896 * (mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 17) + 3) + 6) != 2 )
    {
      mem<u32>(v2 + 16) = 1;
      kill_task(P(a1));
      ++t->at<u8>(24);
    }
  }
  else if ( v3 >= 0 )
  {
    b_make_arc_tbl(0, P(mem<u32>(G<s32>(0x805ABDF8) + 614676)), "b_bout");
    b_make_arc_tbl(1, 99, nullptr);
    load_arc(0);
    ++t->at<u8>(24);
  }
  return;
}

// 800E92B4 b_boss_out_task__FP7task_st
void b_boss_out_task(task_st* t) {
    u8* v1 = nullptr;
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s16* v5 = nullptr;
    s32 v6 = 0;
    s16 i = 0;
    u64 v8 = 0;
    s32 v9 = 0;
    u32 a1 = reinterpret_cast<u32>(t);

  v1 = P(a1 + 24);
  v2 = mem<u8>(a1 + 24);
  v3 = mem<u32>(a1 + 12);
  switch ( v2 )
  {
    case 0u:
      b_make_arc_tbl(0, P(mem<u32>(G<s32>(0x805ABDF8) + 614676)), "b_bout");
      b_make_arc_tbl(1, 99, nullptr);
      load_arc(0);
      set_string_num(5, g_scenario);
      set_string_dic( 6, 1, mem<s16>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 2 * mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 17) + 20));
      v4 = mem<u32>(G<s32>(0x805ABDF8) + 616944);
      if ( v4 )
      {
        switch ( v4 )
        {
          case 1:
          case 2:
            set_string_dic(7, 11, P(mem<u32>(G<s32>(0x805ABDF8) + 616948)));
            break;
          case 4:
            set_string_dic(7, 3, P(mem<u32>(G<s32>(0x805ABDF8) + 616948)));
            break;
          case 3:
            set_string_dic(7, 7, P(mem<u32>(G<s32>(0x805ABDF8) + 616948)));
            break;
          default:
            set_string_dic(7, 6, 0);
            break;
        }
      }
      else
      {
        set_string_dic(7, 6, P(mem<u32>(G<s32>(0x805ABDF8) + 616948)));
      }
      get_bonus_exp(P(v1));
      set_string_num(8, P(mem<u32>(G<s32>(0x805ABDF8) + 1921640)));
      set_string_num(9, at<u32>(v1, 20));
      if ( at<u32>(v1, 20) )
        at<u32>(v1, 32) = 5;
      else
        at<u32>(v1, 32) = 4;
      a1 = P((u32)*v1);
      *v1 = (u8)a1 + 1;
      goto LABEL_30;
    case 1u:
      a1 = P((u32)arc_sync(0));
      if ( !a1 )
      {
        a1 = P((u32)*v1);
        *v1 = (u8)a1 + 1;
      }
      goto LABEL_30;
    case 2u:
      mem<u16>(G<s32>(0x805ABDF8) + 43896 * (mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 17) + 3) + 6) = 2;
      mem<u16>(G<s32>(0x805ABDF8) + 43896 * (mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 17) + 3) + 8) = P(mem<u16>(v3 + 168) - 4);
      a1 = P((u32)*v1);
      *v1 = (u8)a1 + 1;
      goto LABEL_30;
    case 3u:
      a1 = P((u32)(G<s32>(0x805ABDF8) + 43896 * (mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 17) + 3)));
      if ( mem<u16>(a1 + 6) != 2 )
        *v1 = v2 + 1;
      goto LABEL_30;
    case 4u:
      mem<u32>(a1 + 48) = 1;
      mem<u32>(a1 + 52) = 0;
      a1 = P((u32)*v1);
      *v1 = (u8)a1 + 1;
      goto LABEL_30;
    case 5u:
      a1 = P(mem<u32>(a1 + 48));
      at<u32>(v1, 24) = P(a1 + 1);
      if ( at<s32>(v1, 24) >= 9 )
      {
        a1 = P((u32)*v1);
        *v1 = (u8)a1 + 1;
      }
      goto LABEL_30;
    case 6u:
      a1 = P((u32)++mem<u32>(a1 + 52));
      if ( (s32)a1 >= 10 * at<u32>(v1, 32) )
      {
        a1 = P((u32)*v1);
        *v1 = (u8)a1 + 1;
      }
      goto LABEL_30;
    case 7u:
      a1 = P((u32)g_pad[0].held);
      if ( (g_pad[0].trig & 0x100) != 0 )
      {
        Stream_Stop_All();
        at<u32>(v1, 28) = 0;
        a1 = P((u32)*v1);
        *v1 = (u8)a1 + 1;
      }
      goto LABEL_30;
    case 8u:
      if ( --mem<u32>(a1 + 48) )
        goto LABEL_30;
      mem<s32>(gc<u8>(0x804A3838)) += mem<s32>(gc<u8>(0x804A3838)) * mem<u32>(a1 + 44) / 100;
      mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
      kill_task(P(a1));
      break;
    default:
LABEL_30:
      if ( (s8)*v1 >= 5 )
      {
        v5 = P((s16*)(gc<u8>(0x8031B224)));
        v6 = 0;
        for ( i = 164; ; i += 24 )
        {
          a1 = P((u32)((u32)((u64)(1717986919LL * at<s32>(v1, 28)) >> 32) >> 31));
          if ( v6 >= (s32)(at<u32>(v1, 28) / 10) )
            break;
          v8 = name2id("battle");
          print_mes2(135, i, 24, -1, -1, v8, mem<s16>(v5++), 2);
          ++v6;
        }
        v9 = at<u32>(v1, 24);
        if ( v9 > 0 )
          disp_sprite(0, 149, mem<s16>(gc<u8>(0x8031B210) + 2 * (v9 - 1)), 0xFFFFFFFF, 18, 2, nullptr);
      }
      break;
  }
  return;
}

// 800E9708 b_make_boss_out_task3__FP7task_st
void b_make_boss_out_task3(task_st* t) {
  { b_make_task(b_boss_out_task3, P(t), P(t->at<u32>(20) + 1)); return; }
}

// 800E973C b_make_boss_out_task__FP7task_st
void b_make_boss_out_task(task_st* t) {
  { b_make_task(b_boss_out_task, P(t), P(t->at<u32>(20) + 1)); return; }
}
