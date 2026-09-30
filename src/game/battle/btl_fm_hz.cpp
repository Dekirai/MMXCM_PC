// btl_fm_hz.o: draft translation, see work/tools/dec2cpp.py.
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

// 8010F0FC battle_fm_hz_100__FP7task_st
void battle_fm_hz_100(task_st* t) {
    s32 result = 0;

  result = btl_ready_check();
  if ( result )
  {
    gc_memset(P(G<s32>(0x805ABDF8) + 616964), 0, 14);
    gc_memset(P(G<s32>(0x805ABDF8) + 616978), 0, 14);
    mem<u32>(G<s32>(0x805ABDF8) + 1921536) &= ~0x10u;
    mem<u32>(t->at<u32>(12) + 16) = 1;
    return kill_task(P(t));
  }
  return;
}

// 8010F188 battle_fm_hz__FP7task_st
void battle_fm_hz(task_st* t) {
    s32 result = 0;

  ++t->at<u32>(132);
  while ( 1 )
  {
    result = b_seq(P(&t->at<u8>(40)), P(t), -1);
    if ( !result )
      break;
    if ( mem<u16>(result + 2) == 49 )
    {
      mem<u32>(t) = reinterpret_cast<u32>(&battle_fm_hz_100);
      return;
    }
  }
  return;
}

// 8010F1FC make_fm_hz_task__FP7task_st
void make_fm_hz_task(task_st* t) {
    s32 task__FPFP7task_st_vP7task_stUl = 0;

  task__FPFP7task_st_vP7task_stUl = b_make_task( battle_fm_hz, P(t), 0x242E0000u);
  b_mess_entry(-1, 0, 71, 1);
  vibration_entry(2);
  mem<u16>(G<s32>(0x805ABDF8) + 616964) = P(mem<u16>(G<s32>(0x805ABDF8) + 616978));
  mem<u16>(G<s32>(0x805ABDF8) + 616966) = P(mem<u16>(G<s32>(0x805ABDF8) + 616980));
  mem<u16>(G<s32>(0x805ABDF8) + 616968) = P(mem<u16>(G<s32>(0x805ABDF8) + 616982));
  mem<u16>(G<s32>(0x805ABDF8) + 616970) = P(mem<u16>(G<s32>(0x805ABDF8) + 616984));
  mem<u16>(G<s32>(0x805ABDF8) + 616972) = P(mem<u16>(G<s32>(0x805ABDF8) + 616986));
  mem<u16>(G<s32>(0x805ABDF8) + 616974) = P(mem<u16>(G<s32>(0x805ABDF8) + 616988));
  mem<u16>(G<s32>(0x805ABDF8) + 616976) = P(mem<u16>(G<s32>(0x805ABDF8) + 616990));
  mem<u32>(G<s32>(0x805ABDF8) + 1921536) |= 0x10u;
  { b_seq_init(P((u8*)(task__FPFP7task_st_vP7task_stUl + 40)), P((gc<u8>(0x803244C0))), 512); return; }
}
