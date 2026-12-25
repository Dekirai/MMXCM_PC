// btl_die.o: draft translation, see work/tools/dec2cpp.py.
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

// 8010A400 b_die_task__FP7task_st
void b_die_task(task_st* t) {
    s8 v2 = 0;
    s32 v3 = 0;
    s32 v5 = 0;
    s16* v6 = nullptr;
    s16* v7 = nullptr;
    u64 v8 = 0;

  v2 = t->at<u8>(24);
  if ( v2 == 2 )
  {
    t->at<u8>(24) = P(v2 + 1);
  }
  else if ( v2 >= 2 )
  {
    if ( v2 == 4 )
    {
      if ( !check_fade() )
      {
        ex_kill_task(0x24200011u, 0x242F0000u);
        mem<u32>(t->at<u32>(12) + 16) = P(t->at<u32>(40) + 1);
        return kill_task(P(t));
      }
    }
    else if ( v2 < 4 )
    {
      v3 = t->at<u32>(40);
      if ( (g_pad[0].repeat & 8) != 0 )
      {
        t->at<u32>(40) = P(v3 - 1);
      }
      else if ( (g_pad[0].repeat & 4) != 0 )
      {
        t->at<u32>(40) = P(v3 + 1);
      }
      if ( t->at<s32>(40) > 2 )
        t->at<u32>(40) = 0;
      if ( t->at<s32>(40) < 0 )
        t->at<u32>(40) = 2;
      if ( v3 != t->at<u32>(40) )
        Se_On(0, 0, 0);
      if ( (g_pad[0].trig & 0x100) != 0 && !challenge_retry_refused(t->at<s32>(40)) )  // port: challenge runs (Ironman)
      {
        Se_On(0, 1, 0);
        set_fade_out();
        ++t->at<u8>(24);
      }
    }
  }
  else if ( v2 )
  {
    if ( v2 >= 0 )
    {
      t->at<u32>(32) += 3;
      if ( t->at<s32>(32) >= 192 )
      {
        ++t->at<u8>(24);
        t->at<u8>(25) = 0;
      }
    }
  }
  else
  {
    t->at<u32>(40) = challenge_die_choice();  // port: challenge runs (True Ironman)
    t->at<u32>(32) = 0;
    ++t->at<u8>(24);
  }
  if ( (s8)t->at<u8>(24) >= 2 )
  {
    disp_sprite( mem<s16>(gc<u8>(0x8031D0E4) + 2 * (2 * t->at<u32>(40))), mem<s16>(gc<u8>(0x8031D0E4) + 2 * (2 * t->at<u32>(40) + 1)), 183, 0xFFFFFFFF, 18, 2, nullptr);
    v5 = 0;
    v6 = P((s16*)(gc<u8>(0x8031D0D8)));
    v7 = P((s16*)(gc<u8>(0x805AB888)));
    do
    {
      disp_sprite(mem<s16>(v6), mem<s16>(v6 + (1)), v5 + 184, challenge_retry_color(v5), 18, 2, nullptr);  // port: challenge runs (Ironman)
      if ( t->at<u32>(40) == v5 && !challenge_retry_note(v5) )  // port: challenge runs (Ironman)
      {
        v8 = name2id("battle");
        print_mes2(40, 24, 24, 328, 36, v8, mem<s16>(v7), 2);
      }
      ++v5;
      ++v7;
      v6 += 2;
    }
    while ( v5 < 3 );
    disp_sprite(176, 111, 182, 0xFFFFFFFF, 18, 2, nullptr);
  }
  return disp_panel( 0, 0, 640, 448, (t->at<u32>(32) << 8) | (t->at<u32>(32) << 24) | (t->at<u32>(32) << 16) | 0xFF, 22, 2);
}

// 8010A6DC b_make_die_task__FP7task_st
void b_make_die_task(task_st* t) {
  { b_make_task(b_die_task, P(t), P(t->at<u32>(20) + 1)); return; }
}
