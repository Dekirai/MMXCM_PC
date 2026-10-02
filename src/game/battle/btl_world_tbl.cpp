// btl_world_tbl.o: draft translation, see work/tools/dec2cpp.py.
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

// 80126CF0 __sinit_btl_world_tbl_cpp
s32 _sinit_btl_world_tbl_cpp() {
    s32 result = 0;
    f64 v1 = 0;
    f64 v2 = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
  v1 = ((game_rand() % 360) << 16) ^ 0x80000000;
  mem<s16>(gc<u8>(0x80348080)) = P((s32)(((f64)(s32)(((u32)(s64)(v1)) ^ 0x80000000)) / 360.0));
  v2 = ((game_rand() % 360) << 16) ^ 0x80000000;
  mem<s16>(gc<u8>(0x803480A0)) = P((s32)(((f64)(s32)(((u32)(s64)(v2)) ^ 0x80000000)) / 360.0));
  v3 = ((game_rand() % 360) << 16) ^ 0x80000000;
  mem<s16>(gc<u8>(0x803480C0)) = P((s32)(((f64)(s32)(((u32)(s64)(v3)) ^ 0x80000000)) / 360.0));
  v4 = ((game_rand() % 360) << 16) ^ 0x80000000;
  mem<s16>(gc<u8>(0x803480E0)) = P((s32)(((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)) / 360.0));
  v5 = ((game_rand() % 360) << 16) ^ 0x80000000;
  mem<s16>(gc<u8>(0x80348164)) = P((s32)(((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)) / 360.0));
  v6 = ((game_rand() % 360) << 16) ^ 0x80000000;
  mem<s16>(gc<u8>(0x80348184)) = P((s32)(((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) / 360.0));
  v7 = ((game_rand() % 360) << 16) ^ 0x80000000;
  mem<s16>(gc<u8>(0x803481A4)) = P((s32)(((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000)) / 360.0));
  result = game_rand();
  v8 = ((result % 360) << 16) ^ 0x80000000;
  mem<s16>(gc<u8>(0x803481C4)) = P((s32)(((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)) / 360.0));
  return result;
}
