// btl_mess.o: draft translation, see work/tools/dec2cpp.py.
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

// 8011B224 make_battle_mess__FP7task_st
void make_battle_mess(task_st* t) {
  { b_make_task(b_mess, P(t), 0x24270000u); return; }
}

// 8011B254 b_mess__FP7task_st
void b_mess(task_st* t) {
    s32 v1 = 0;
    u32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    u16* v7 = nullptr;
    u16* v8 = nullptr;
    s32 result = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    u32 v13 = 0;
    s32 v14 = 0;
    u32 v15 = 0;
    s32 v16 = 0;
    u32 v17 = 0;

  v3 = mem<u32>(G<s32>(0x805ABDF8) + 616736);
  if ( v3 )
  {
    mem<u32>(G<s32>(0x805ABDF8) + 616736) = P(v3 - 1);
    if ( !mem<u32>(G<s32>(0x805ABDF8) + 616736) )
    {
      v4 = 0;
      v5 = 0;
      --mem<u32>(G<s32>(0x805ABDF8) + 616740);
      while ( v4 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 616740)) )
      {
        v6 = 10 * ++v4;
        v7 = P((u16*)(G<s32>(0x805ABDF8) + v5 + 616744));
        v5 += 10;
        v8 = P((u16*)(G<s32>(0x805ABDF8) + v6 + 616744));
        mem<u16>(v7) = P(mem<u16>(v8));
        mem<u16>(v7 + (1)) = P(mem<u16>(v8 + (1)));
        mem<u16>(v7 + (2)) = P(mem<u16>(v8 + (2)));
        mem<u16>(v7 + (3)) = P(mem<u16>(v8 + (3)));
        mem<u16>(v7 + (4)) = P(mem<u16>(v8 + (4)));
      }
    }
  }
  if ( !mem<u32>(G<s32>(0x805ABDF8) + 616736) && mem<s32>(G<s32>(0x805ABDF8) + 616740) > 0 )
    mem<u32>(G<s32>(0x805ABDF8) + 616736) = P(mem<s16>(G<s32>(0x805ABDF8) + 616752));
  result = G<s32>(0x805ABDF8) + 589824;
  if ( mem<u32>(G<s32>(0x805ABDF8) + 616736) )
  {
    v10 = mem<s16>(G<s32>(0x805ABDF8) + 616744);
    if ( (v10 & 0x8000u) == 0 )
    {
      if ( v10 >= 3 )
        set_string_dic(0, 1, mem<s16>(G<s32>(0x805ABDF8) + 43896 * (s16)v10 + 2));
      else
        set_string_dic(4, 0, mem<s16>(G<s32>(0x805ABDF8) + 43896 * (s16)v10 + 2));
    }
    v11 = mem<s16>(G<s32>(0x805ABDF8) + 616746);
    if ( (u16)v11 )
    {
      if ( v11 == 1 )
      {
        { u64 id_ = name2id("emcap"); v14 = (u32)(id_ >> 32); v15 = (u32)id_; }
        v2 = v15;
        v1 = v14;
      }
      else if ( v11 == 2 )
      {
        { u64 id_ = name2id("btlevent"); v16 = (u32)(id_ >> 32); v17 = (u32)id_; }
        v2 = v17;
        v1 = v16;
      }
    }
    else
    {
      { u64 id_ = name2id("battle"); v12 = (u32)(id_ >> 32); v13 = (u32)id_; }
      v2 = v13;
      v1 = v12;
    }
    if ( mem<u16>(G<s32>(0x805ABDF8) + 616750) )
    {
      print_mes2(32, 24, 24, 320, 48, ((u64)(v1) << 32 | (u32)(v2)), mem<u16>(G<s32>(0x805ABDF8) + 616748), 2);
      return disp_sprite(0, 22, 540, 0xFFFFFFFF, 18, 2, nullptr);
    }
    else
    {
      print_mes2(40, 24, 24, 328, 36, ((u64)(v1) << 32 | (u32)(v2)), mem<u16>(G<s32>(0x805ABDF8) + 616748), 2);
      return disp_sprite(0, 20, 230, 0xFFFFFFFF, 18, 2, nullptr);
    }
  }
  return;
}

// 8011B4D8 b_mess_busy_check__Fv
s32 b_mess_busy_check() {
  return ((u32)-mem<u32>(G<s32>(0x805ABDF8) + 616736) | mem<u32>(G<s32>(0x805ABDF8) + 616736)) >> 31;
}

// 8011B4F4 b_mess_entry2__Fiiiii
s32 b_mess_entry2(s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;

  v5 = mem<u32>(G<s32>(0x805ABDF8) + 616740);
  if ( v5 < 20 )
  {
    v6 = G<s32>(0x805ABDF8);
    v7 = 0;
    v8 = mem<u32>(G<s32>(0x805ABDF8) + 616740);
    if ( v5 > 0 )
    {
      do
      {
        if ( mem<s16>(v6 + 616746) == a2 && mem<s16>(v6 + 616748) == a3 )
          break;
        v6 += 10;
        ++v7;
        --v8;
      }
      while ( v8 );
    }
    if ( v7 == v5 )
    {
      mem<u16>(G<s32>(0x805ABDF8) + 589824 + 10 * v5 + 26920) = P(a1);
      mem<u16>(G<s32>(0x805ABDF8) + 589824 + 10 * mem<u32>(G<s32>(0x805ABDF8) + 616740) + 26922) = P(a2);
      mem<u16>(G<s32>(0x805ABDF8) + 589824 + 10 * mem<u32>(G<s32>(0x805ABDF8) + 616740) + 26924) = P(a3);
      mem<u16>(G<s32>(0x805ABDF8) + 589824 + 10 * mem<u32>(G<s32>(0x805ABDF8) + 616740) + 26926) = P(a4);
      mem<u16>(G<s32>(0x805ABDF8) + 589824 + 10 * mem<u32>(G<s32>(0x805ABDF8) + 616740) + 26928) = P(a5);
      a1 = mem<u32>(G<s32>(0x805ABDF8) + 616740);
      mem<u32>(G<s32>(0x805ABDF8) + 616740) = P(a1 + 1);
    }
  }
  return a1;
}

// 8011B5D4 b_mess_entry__Fiiii
s32 b_mess_entry(s32 a1, s32 a2, s32 a3, s32 a4) {
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;

  v4 = mem<u32>(G<s32>(0x805ABDF8) + 616740);
  if ( v4 < 20 )
  {
    v5 = G<s32>(0x805ABDF8);
    v6 = 0;
    v7 = mem<u32>(G<s32>(0x805ABDF8) + 616740);
    if ( v4 > 0 )
    {
      do
      {
        if ( mem<s16>(v5 + 616746) == a2 && mem<s16>(v5 + 616748) == a3 )
          break;
        v5 += 10;
        ++v6;
        --v7;
      }
      while ( v7 );
    }
    if ( v6 == v4 )
    {
      mem<u16>(G<s32>(0x805ABDF8) + 589824 + 10 * v4 + 26920) = P(a1);
      mem<u16>(G<s32>(0x805ABDF8) + 589824 + 10 * mem<u32>(G<s32>(0x805ABDF8) + 616740) + 26922) = P(a2);
      mem<u16>(G<s32>(0x805ABDF8) + 589824 + 10 * mem<u32>(G<s32>(0x805ABDF8) + 616740) + 26924) = P(a3);
      mem<u16>(G<s32>(0x805ABDF8) + 589824 + 10 * mem<u32>(G<s32>(0x805ABDF8) + 616740) + 26926) = P(a4);
      mem<u16>(G<s32>(0x805ABDF8) + 589824 + 10 * mem<u32>(G<s32>(0x805ABDF8) + 616740) + 26928) = 120;
      a1 = mem<u32>(G<s32>(0x805ABDF8) + 616740);
      mem<u32>(G<s32>(0x805ABDF8) + 616740) = P(a1 + 1);
    }
  }
  return a1;
}
