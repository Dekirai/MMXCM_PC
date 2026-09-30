// ptcl_demo.o: draft translation, see work/tools/dec2cpp.py.
#include "game/efc/efc.h"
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

// 8016F8B4 ptcl_demo__FP7task_st
void ptcl_demo(task_st* t) {
    s32 result = 0;

  if ( !t->at<u8>(24) )
  {
    t->at<u16>(496) = P(get_set_no2(P((gc<u8>(0x803761E0))), 4u, t->at<u16>(40)));
    t->at<u32>(32) = P(mem<s16>(gc<u8>(0x803761E0) + 2 * (2 * t->at<s16>(496) + 1)));
    rot_trans_vect(P(&t->at<u8>(44)), P(&t->at<u8>(44)), P(&t->at<u8>(136)));
    make_particle( t->at<u16>(40), t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 0.0f, P(&t->at<u8>(136)), nullptr, nullptr, P(t));
    ++t->at<u8>(24);
  }
  result = t->at<u32>(32);
  t->at<u32>(32) = P(result - 1);
  if ( !result )
    return kill_task(P(t));
  return;
}
