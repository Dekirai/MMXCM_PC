// btl_in.o: draft translation, see work/tools/dec2cpp.py.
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

// 80110BA8 battle_in_fin__FP7task_st
void battle_in_fin(task_st* t) {
    s32 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;

  party_battle_over();  // port: fighters in battle
  v2 = t->at<u32>(44);
  if ( v2 == 7 || (result = (s32)&g_frameCount, !g_word2090) )
  {
    g_gameMode = v2;
    v4 = t->at<u32>(48);
    g_gameMode2 = v4;
    if ( v2 == 4 && v4 == 51 )
      pl_add(33);
    mem<u32>(t->at<u32>(12) + 16) = 1;
    return kill_task(P(t));
  }
  return;
}

// 80110C30 battle_in__FP7task_st
void battle_in(task_st* t) {
  if ( t->child_done )
  {
    ex_kill_task(0x24200001u, 0x242F0000u);
    if ( t->at<u32>(52) )
    {
      t->child_done = 0;
      make_result(P(t));
    }
    else
    {
      Stream_FadeOut_Stereo(2000);
    }
    mem<u32>(t) = reinterpret_cast<u32>(&battle_in_fin);
    return;
  }
  return;
}

// 80110CA8 battle_in_init__FP7task_st
void battle_in_init(task_st* t) {
    alignas(8) u8 frame_[48] = {};  // original stack layout
    u64& v14 = *reinterpret_cast<u64*>(frame_ + 8);
    u8*& v15 = *reinterpret_cast<u8**>(frame_ + 16);
    s32 v1 = 0;
    s32 battle_back__FUx = 0;
    u8* v3 = nullptr;
    s32 result = 0;
    s32 v6 = 0;
    u32 v7 = 0;
    u32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    u8* v12 = nullptr;
    s32 v13 = 0;

  g_pauseCount = 0;
  result = arc_sync(0);
  if ( !result )
  {
    v6 = t->at<u32>(56);
    if ( (v6 & 0x10000000) == 0 )
    {
      v7 = game_rand();
      v8 = v7 >> 31;
      v9 = (v7 << 24) - (v7 >> 31);
      v10 = (u8)v6;
      v11 = rol32(v9, 8) + v8;
      if ( !get_enc_info(v10, P((u8*)&v14)) )
      {
        t->at<u32>(56) &= 0xFFFFFF00;
        get_enc_info(0, P((u8*)&v14));
      }
      v3 = P(v15);
      v1 = 0;
      v12 = P(v15);
      v13 = 2;
      do
      {
        if ( *v12 >= v11 )
          break;
        ++v1;
        if ( v12[16] >= v11 )
          break;
        ++v1;
        if ( v12[32] >= v11 )
          break;
        ++v1;
        if ( v12[48] >= v11 )
          break;
        ++v1;
        if ( v12[64] >= v11 )
          break;
        ++v1;
        if ( v12[80] >= v11 )
          break;
        ++v1;
        if ( v12[96] >= v11 )
          break;
        ++v1;
        if ( v12[112] >= v11 )
          break;
        v12 += 128;
        ++v1;
        --v13;
      }
      while ( v13 );
      battle_back__FUx = get_battle_back(v14);
    }
    t->child_done = 0;
    make_battle_core(P(t), P(t->at<u32>(56)), P(&v3[16 * v1]), battle_back__FUx);
    mem<u32>(t) = reinterpret_cast<u32>(&battle_in);
    return;
  }
  return;
}

// 80110F00 battle_status_init__Fv
s32 battle_status_init() {
  gc_memset(P((s32)(gc<u8>(0x804A2C94))), 0, 3172);
  pl_add(0);
  b_pl06_act_trg_lv_init();
  item_add(1);
  item_add(8);
  mem<s32>(gc<u8>(0x804A2C94)) = 1000;
  mem<u8>(gc<u8>(0x804A329C)) = 2;
  mem<u8>(gc<u8>(0x804A329D)) = 0;
  mem<s16>(gc<u8>(0x804A329E)) = 200;
  mem<s16>(gc<u8>(0x804A32A0)) = 32;
  mem<s16>(gc<u8>(0x804A32A4)) = 120;
  mem<s16>(gc<u8>(0x804A32A6)) = 50;
  mem<s16>(gc<u8>(0x804A32A2)) = 100;
  flag_on(1918);
  { flag_on(1919); return 0; }
}
