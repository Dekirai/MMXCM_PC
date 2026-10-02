// btl_appear.o: draft translation, see work/tools/dec2cpp.py.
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

// 800E7CBC sensei_check__Fv
s32 sensei_check() {
    s32 result = 0;
    s32 v1 = 0;
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;

  result = 0;
  v1 = mem<u32>(G<s32>(0x805ABDF8) + 614548);
  v2 = mem<s16>(v1 + 44);
  v3 = mem<s16>(v1 + 46);
  if ( v2 == 100 )
  {
    result = 1;
  }
  else if ( v3 == 100 )
  {
    result = 2;
  }
  else if ( v2 == -1 && v3 == -1 )
  {
    result = 3;
  }
  if ( result )
  {
    if ( result == 3 )
      return 0;
  }
  else
  {
    if ( party_fm_equip_check(83) )
      v2 *= 2;
    if ( v2 > 50 )
      v2 = 50;
    v4 = 100 - (v2 + v3);
    v5 = v4 + v2;
    v6 = game_rand() % 100;
    if ( v4 <= v6 )
    {
      if ( v5 <= v6 )
        return 2;
      else
        return 1;
    }
    else
    {
      return 0;
    }
  }
  return result;
}

// 800E7DC0 battle_appear_400__FP7task_st
void battle_appear_400(task_st* t) {
  mem<u32>(t->at<u32>(12) + 16) = 1;
  return kill_task(P(t));
}

// 800E7DEC battle_appear_310__FP7task_st
void battle_appear_310(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = (s8)mem<u8>(a1 + 24);
  if ( v2 == 1 )
  {
    v3 = mem<u32>(a1 + 32) + 1;
    mem<u32>(a1 + 32) = P(v3);
    if ( v3 <= 300 )
    {
      a1 = P((u32)Stream_Check(0));
      if ( a1 == (u32)1 )
      {
        ++t->at<u8>(24);
      }
    }
    else
    {
      a1 = P((u32)mem<u8>(a1 + 24));
      t->at<u8>(24) = P((u8)a1 + 1);
    }
  }
  else if ( v2 >= 1 )
  {
    if ( v2 < 3 )
    {
      a1 = P((u32)Stream_Check(0));
      if ( !a1 )
      {
        mem<u32>(t) = reinterpret_cast<u32>(&battle_appear_400);
        t->at<u8>(24) = 0;
        return;
      }
    }
  }
  else if ( v2 >= 0 )
  {
    a1 = P((u32)Stream_Check(0));
    if ( !a1 )
    {
      b_stream_start(mem<s16>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 6));
      ++t->at<u8>(24);
    }
  }
  return;
}

// 800E7F20 battle_appear_210__FP7task_st
void battle_appear_210(task_st* t) {
    s32 v2 = 0;
    f64 v3 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = (s8)mem<u8>(a1 + 24);
  if ( v2 == 1 )
  {
    a1 = P((u32)arc_sync(0));
    if ( !a1 )
    {
      v3 = 0.0f;
      t->at<u32>(140) = 1;
      make_efc(152, 0, P(&t->at<u8>(140)), 0, 0, v3, v3, v3, 1.0f);
      Se_On(0, 141, 0);
      ++t->at<u8>(24);
    }
  }
  else if ( v2 >= 1 )
  {
    if ( v2 < 3 && !mem<u32>(a1 + 140) )
    {
      Stream_Stop_Stereo();
      b_stream_start(mem<s16>(mem<u32>(G<s32>(0x805ABDF8) + 614548)));
      Se_Off_Grp(-1);
      mem<u32>(t) = 0x800E7EDCu;
      return;
    }
  }
  else if ( v2 >= 0 )
  {
    b_make_arc_tbl2(0, P(mem<u32>(G<s32>(0x805ABDF8) + 614676)), "b_warn");
    b_make_arc_tbl(1, 99, nullptr);
    load_arc(0);
    ++t->at<u8>(24);
  }
  return;
}

// 800E8090 battle_appear_100__FP7task_st
void battle_appear_100(task_st* t) {
    s32 v2 = 0;
    s32 result = 0;

  ++t->at<u32>(132);
  while ( 1 )
  {
    result = b_seq(P(&t->at<u8>(40)), P(t), -1);
    if ( !result )
      break;
    v2 = mem<s16>(result + 2);
    if ( v2 == 71 )
    {
      mem<u32>(G<s32>(0x805ABDF8) + 614584) = P(mem<s16>(result + 4));
    }
    else if ( v2 == 49 )
    {
      mem<u32>(t) = 0x800E8050u;
    }
  }
  return;
}

// 800E811C battle_appear__FP7task_st
void battle_appear(task_st* t) {
    s32 v2 = 0;
    char* v3 = nullptr;
    s32 result = 0;

  ++t->at<u32>(132);
  while ( 1 )
  {
    result = b_seq(P(&t->at<u8>(40)), P(t), -1);
    if ( !result )
      break;
    v2 = mem<s16>(result + 2);
    if ( v2 == 71 )
    {
      mem<u32>(G<s32>(0x805ABDF8) + 614568) = P(mem<s16>(result + 4));
    }
    else if ( v2 == 49 )
    {
      v3 = P(mem<u32>(gc<u8>(0x80348228) + 4 * (21 * mem<s16>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 2) + 11)));
      if ( v3 == (char*)-1 )
      {
        mem<u32>(t) = 0x800E8050u;
      }
      else
      {
        b_seq_init(P(&t->at<u8>(40)), P((u8*)mem<u32>(gc<u8>(0x803193C8) + 4 * ((u32)v3))), 256);
        mem<u32>(t) = reinterpret_cast<u32>(&battle_appear_100);
        t->at<u8>(24) = 0;
      }
    }
  }
  return;
}

// 800E8200 make_appear_task__FP7task_st
void make_appear_task(task_st* t) {
    s32 task__FPFP7task_st_vP7task_stUl = 0;
    s32 v2 = 0;

  task__FPFP7task_st_vP7task_stUl = b_make_task( battle_appear, P(t), 0x242E0000u);
  mem<u32>(G<s32>(0x805ABDF8) + 614692) = P(sensei_check());
  v2 = mem<u32>(G<s32>(0x805ABDF8) + 614548);
  if ( mem<s16>(v2 + 12) == -1 )
    mem<u16>(v2 + 12) = P(mem<u32>(G<s32>(0x805ABDF8) + 614692) == 1);
  { b_seq_init( P((u8*)(task__FPFP7task_st_vP7task_stUl + 40)), P((u8*)mem<u32>(gc<u8>(0x803193C8) + 4 * (mem<s16>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 12)))), 256); return; }
}
