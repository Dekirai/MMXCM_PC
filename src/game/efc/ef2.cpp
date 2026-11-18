// ef200.o, ef201.o, ef202.o, ef203.o, ef204.o, ef205.o, ef206.o, ef207.o, ef208.o, ef209.o, ef210.o, ef211.o, ef212.o, ef213.o, ef214.o, ef215.o, ef216.o, ef217.o, ef218.o, ef219.o, ef220.o, ef221.o, ef222.o, ef223.o, ef224.o, ef227.o, ef228.o, ef229.o, ef230.o, ef231.o, ef232.o, ef233.o, ef234.o, ef235.o, ef238.o, ef239.o, ef240.o, ef241.o, ef242.o, ef243.o, ef244.o, ef245.o, ef247.o, ef248.o, ef249.o, ef250.o, ef251.o, ef252.o, ef259.o, ef260.o, ef261.o, ef263.o, ef264.o, ef265.o, ef266.o, ef267.o, ef268.o, ef269.o, ef271.o, ef272.o, ef273.o, ef276.o, ef278.o, ef279.o, ef282.o: draft translation, see work/tools/dec2cpp.py.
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

// 8018B89C eparts958_move__FP7task_st
void eparts958_move(task_st* t) {
    s32 v1 = 0;
    f64 v2 = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;

  v1 = t->at<s16>(40);
  if ( v1 == 1510 )
  {
    if ( !t->at<u8>(24) )
    {
      v8 = 0.0f;
      t->at<f32>(76) = 0.02f;
      v9 = -20.0f;
      t->at<f32>(488) = v8;
      v10 = -1.0f;
      t->at<f32>(484) = v8;
      t->at<f32>(480) = v9;
      t->at<f32>(476) = v8;
      t->at<f32>(472) = v8;
      t->at<f32>(468) = v10;
    }
    { mdl_type05_move(P(t), P((gc<u8>(0x8038E010)))); return; }
  }
  if ( v1 < 1510 )
  {
    if ( v1 == 1508 )
    {
      if ( !t->at<u8>(24) )
      {
        v2 = 0.0f;
        t->at<f32>(76) = -0.05f;
        v3 = -20.0f;
        t->at<f32>(488) = v2;
        v4 = -1.0f;
        t->at<f32>(484) = v2;
        t->at<f32>(480) = v3;
        t->at<f32>(476) = v2;
        t->at<f32>(472) = v2;
        t->at<f32>(468) = v4;
      }
    }
    else
    {
      if ( v1 < 1508 )
        return;
      if ( !t->at<u8>(24) )
      {
        v5 = 0.0f;
        t->at<f32>(76) = 0.07f;
        v6 = -20.0f;
        t->at<f32>(488) = v5;
        v7 = -1.0f;
        t->at<f32>(484) = v5;
        t->at<f32>(480) = v6;
        t->at<f32>(476) = v5;
        t->at<f32>(472) = v5;
        t->at<f32>(468) = v7;
      }
    }
    { mdl_type05_move(P(t), P((gc<u8>(0x8038E010)))); return; }
  }
  if ( v1 < 1514 )
  {
    if ( v1 >= 1512 )
    {
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 1.0f;
        t->at<u32>(480) = 1694498815;
        t->at<u32>(476) = 255;
        t->at<u32>(472) = 255;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 20;
      }
      { sp3d_type01_move(P(t), P((gc<u8>(0x8038E010)))); return; }
    }
    else
    {
      if ( !t->at<u8>(24) )
        t->at<f32>(76) = 0.015f;
      { mdl_type01_move(P(t), P((gc<u8>(0x8038E010)))); return; }
    }
  }
  return;
}

// 8018BA28 effect200_move__FP7task_st
void effect200_move(task_st* t) {
    s32 result = 0;
    u64 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    u32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      v4 = t->at<u32>(36);
      t->at<u32>(36) = P(v4 + 1);
      if ( v4 == 180 )
      {
        t->at<u32>(32) = 0;
        t->at<u32>(36) = 0;
        ++t->at<u8>(24);
      }
      else
      {
        v5 = t->at<u32>(32);
        t->at<u32>(32) = P(v5 + 1);
        if ( v5 == 16 )
        {
          v6 = game_rand();
          t->at<u32>(32) = P(rol32((v6 << 29) - (v6 >> 31), 3) + (v6 >> 31));
          v7 = t->at<u32>(36);
          if ( v7 >= 30 && v7 < 100 )
            t->at<u32>(308) = 1;
          v8 = t->at<u32>(36);
          if ( v8 >= 110 && v8 <= 180 )
            t->at<u32>(308) = 0;
          make_eparts( 1622, 0.0f, -2200.0f, -500.0f, t->at<f32>(56), P(t->at<u32>(184)), P((s32*)(t->at<u32>(308) & 1)), P(t->at<u32>(200)), P(t));
          ++t->at<u32>(308);
        }
      }
    }
    else if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x8038DCB0))), P(&t->at<u8>(216)));
      v3 = name2id("C_ONSA03");
      t->at<u32>(304) = P(alloc_chr_info(v3));
      mem<u16>(t->at<u32>(304) + 8) = 0;
      mem<u16>(t->at<u32>(304) + 12) = 0;
      mem<u16>(t->at<u32>(304) + 14) = 0;
      set_chr_anim(P(t->at<u32>(304)));
      t->at<u32>(32) = 0;
      t->at<u32>(36) = 0;
      t->at<u32>(308) = 0;
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(222) )
    {
      do_seq3(P(&t->at<u8>(216)));
      result = t->at<s16>(226);
      if ( (result & 0x8000u) == 0 )
      {
        v9 = t->at<s16>(238);
        if ( (u16)v9 )
        {
          if ( v9 == 1 && mem<u32>(t->at<u32>(196)) != 1 )
          {
            v13 = t->at<s16>(228) ^ 0x80000000;
            make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v13)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(230))), (f32)((f64)(s32)(t->at<s16>(232))), (f32)((f32)((f32)((f64)(s32)(t->at<s16>(234))) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), P(t->at<u32>(304)), P(t->at<u32>(200)), P(t));
          }
        }
        else
        {
          v12 = t->at<s16>(234) ^ 0x80000000;
          v11 = t->at<s16>(230) ^ 0x80000000;
          v10 = t->at<s16>(228) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v11)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(232))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v12)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(226) = -1;
      }
      if ( !t->at<u16>(220) )
        return;
    }
    return kill_task(P(t));
  }
  return;
}

// 8018BD3C eparts967_move__FP7task_st
void eparts967_move(task_st* t) {
    f64 v1 = 0;
    u32 a1 = reinterpret_cast<u32>(t);

  switch ( mem<u16>(a1 + 40) )
  {
    case 0x5ED:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = 0.05f;
      goto LABEL_22;
    case 0x5EE:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = 0.07f;
      goto LABEL_22;
    case 0x5EF:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = -0.07f;
      goto LABEL_22;
    case 0x5F0:
    case 0x5F5:
      { mdl_type02_move(P(a1), P((gc<u8>(0x8038E7C8)))); return; }
    case 0x5F1:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = -0.05f;
      goto LABEL_22;
    case 0x5F2:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = -0.04f;
      goto LABEL_22;
    case 0x5F3:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = -0.03f;
      goto LABEL_22;
    case 0x5F4:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = -0.02f;
LABEL_22:
      a1 = P((u32)mdl_type00_move(P(a1), P((gc<u8>(0x8038E7C8)))));
      break;
    case 0x5F6:
      if ( !mem<u8>(a1 + 24) )
      {
        v1 = 0.0f;
        mem<f32>(a1 + 488) = 0.0f;
        mem<f32>(a1 + 484) = v1;
        mem<f32>(a1 + 480) = v1;
        mem<f32>(a1 + 476) = v1;
        mem<f32>(a1 + 472) = v1;
        mem<f32>(a1 + 468) = v1;
      }
      a1 = P((u32)sp3d_type03_move(P(a1), P((gc<u8>(0x8038E7C8)))));
      break;
    default:
      return;
  }
  return;
}

// 8018BEC0 effect201_move__FP7task_st
void effect201_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x8038E088))), P(&t->at<u8>(260)));
      unit_matrix(P(&t->at<u8>(88)));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        v3 = t->at<s16>(282);
        if ( (u16)v3 )
        {
          if ( v3 == 32 )
            result = b_set_camera_vibration(result, t->at<u16>(272), t->at<u16>(274));
        }
        else
        {
          v6 = t->at<s16>(278) ^ 0x80000000;
          v4 = t->at<s16>(272) ^ 0x80000000;
          v5 = t->at<s16>(274) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(88)), nullptr, P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    return kill_task(P(t));
  }
  return;
}

// 8018C034 eparts977_move__FP7task_st
void eparts977_move(task_st* t) {
    f64 v1 = 0;
    u32 a1 = reinterpret_cast<u32>(t);

  switch ( mem<u16>(a1 + 40) )
  {
    case 0x5F7:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = 0.05f;
      goto LABEL_22;
    case 0x5F8:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = 0.07f;
      goto LABEL_22;
    case 0x5F9:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = -0.07f;
      goto LABEL_22;
    case 0x5FA:
    case 0x5FE:
      { mdl_type02_move(P(a1), P((gc<u8>(0x8038EFF8)))); return; }
    case 0x5FB:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = -0.04f;
      goto LABEL_22;
    case 0x5FC:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = -0.03f;
      goto LABEL_22;
    case 0x5FD:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = -0.02f;
      goto LABEL_22;
    case 0x5FF:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = 0.01f;
LABEL_22:
      a1 = P((u32)mdl_type00_move(P(a1), P((gc<u8>(0x8038EFF8)))));
      break;
    case 0x600:
      if ( !mem<u8>(a1 + 24) )
      {
        v1 = 0.0f;
        mem<f32>(a1 + 488) = 0.0f;
        mem<f32>(a1 + 484) = v1;
        mem<f32>(a1 + 480) = v1;
        mem<f32>(a1 + 476) = v1;
        mem<f32>(a1 + 472) = v1;
        mem<f32>(a1 + 468) = v1;
      }
      a1 = P((u32)sp3d_type03_move(P(a1), P((gc<u8>(0x8038EFF8)))));
      break;
    default:
      return;
  }
  return;
}

// 8018C1B8 effect202_move__FP7task_st
void effect202_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x8038E8B8))), P(&t->at<u8>(260)));
      unit_matrix(P(&t->at<u8>(88)));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        v3 = t->at<s16>(282);
        if ( (u16)v3 )
        {
          if ( v3 == 32 )
            result = b_set_camera_vibration(result, t->at<u16>(272), t->at<u16>(274));
        }
        else
        {
          v6 = t->at<s16>(278) ^ 0x80000000;
          v4 = t->at<s16>(272) ^ 0x80000000;
          v5 = t->at<s16>(274) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(88)), nullptr, P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    return kill_task(P(t));
  }
  return;
}

// 8018C32C eparts987_move__FP7task_st
void eparts987_move(task_st* t) {
    f64 v1 = 0;
    u32 a1 = reinterpret_cast<u32>(t);

  switch ( mem<u16>(a1 + 40) )
  {
    case 0x601:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = 0.05f;
      goto LABEL_16;
    case 0x602:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = 0.07f;
      goto LABEL_16;
    case 0x603:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = -0.07f;
      goto LABEL_16;
    case 0x604:
    case 0x606:
      { mdl_type02_move(P(a1), P((gc<u8>(0x80390438)))); return; }
    case 0x605:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = -0.02f;
      goto LABEL_16;
    case 0x607:
    case 0x608:
    case 0x609:
    case 0x60A:
    case 0x60B:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = 0.02f;
      { mdl_type01_move(P(a1), P((gc<u8>(0x80390438)))); return; }
    case 0x60C:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = 0.01f;
LABEL_16:
      a1 = P((u32)mdl_type00_move(P(a1), P((gc<u8>(0x80390438)))));
      break;
    case 0x60D:
    case 0x60E:
    case 0x60F:
    case 0x610:
    case 0x611:
      if ( !mem<u8>(a1 + 24) )
      {
        v1 = 0.0f;
        mem<f32>(a1 + 488) = 0.0f;
        mem<f32>(a1 + 484) = v1;
        mem<f32>(a1 + 480) = v1;
        mem<f32>(a1 + 476) = v1;
        mem<f32>(a1 + 472) = v1;
        mem<f32>(a1 + 468) = v1;
      }
      a1 = P((u32)sp3d_type03_move(P(a1), P((gc<u8>(0x80390438)))));
      break;
    default:
      return;
  }
  return;
}

// 8018C48C effect203_move__FP7task_st
void effect203_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x8038F0E8))), P(&t->at<u8>(260)));
      unit_matrix(P(&t->at<u8>(88)));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        v3 = t->at<s16>(282);
        if ( (u16)v3 )
        {
          if ( v3 == 32 )
            result = b_set_camera_vibration(result, t->at<u16>(272), t->at<u16>(274));
        }
        else
        {
          v6 = t->at<s16>(278) ^ 0x80000000;
          v4 = t->at<s16>(272) ^ 0x80000000;
          v5 = t->at<s16>(274) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(88)), nullptr, P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    return kill_task(P(t));
  }
  return;
}

// 8018C600 eparts1004_move__FP7task_st
void eparts1004_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    f64 v4 = 0;
    f64 v6 = 0;
    s32 v7 = 0;
    f64 v8 = 0;

  if ( !t->at<u8>(25) )
  {
    if ( g_dispMode >= 2 )
      t->at<u16>(42) |= 0x80u;
    t->at<u32>(192) = P(set_efc_loop(0, 0x80000000));
    ++t->at<u8>(25);
  }
  result = t->at<u32>(196);
  v3 = mem<u32>(result);
  if ( mem<u32>(result) == 2 )
    return kill_task(P(t));
  if ( mem<s32>(result) >= 2 )
  {
    if ( v3 == 4 )
    {
      v6 = 0.0f;
      t->at<f32>(56) = t->at<f32>(56) - 0.05f;
      v8 = t->at<s16>(210) ^ 0x80000000;
      if ( (f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)) < v6 )
        t->at<f32>(56) = v6;
    }
    else if ( v3 < 4 )
    {
      result = t->at<s16>(210);
      t->at<u16>(210) = P(result + 5);
      if ( t->at<s16>(210) > 100 )
        t->at<u16>(210) = 100;
    }
  }
  else
  {
    if ( !v3 )
      return;
    if ( v3 >= 0 )
    {
      v4 = 1.0f;
      t->at<u16>(210) = 0;
      t->at<f32>(56) = v4;
    }
  }
  v7 = t->at<s16>(40);
  if ( v7 < 1556 && v7 >= 1554 )
    { mdl_type00_move(P(t), P((gc<u8>(0x80390670)))); return; }
  return;
}

// 8018C754 effect204_move__FP7task_st
void effect204_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 i = 0;
    s32 v6 = 0;

  v3 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount || g_dispMode >= 2 )
  {
    v4 = (s8)t->at<u8>(24);
    if ( v4 == 10 )
    {
      return kill_task(P(t));
    }
    else
    {
      if ( v4 < 10 && !t->at<u8>(24) )
      {
        for ( i = 0; i < 2; ++i )
          make_eparts( i + 1554, 0.0f, 0.0f, 0.0f, 1.0f, P(&t->at<u8>(228)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
        ++t->at<u8>(24);
      }
      v6 = t->at<s16>(40);
      if ( v6 == 204 )
      {
        t->at<u16>(276) = 0;
      }
      else if ( v6 == 274 )
      {
        t->at<u16>(276) = 1;
      }
      t->at<u32>(216) = P(mem<s16>(gc<u8>(0x80390698) + 2 * (10 * t->at<s16>(276))));
      t->at<u32>(220) = P(mem<s16>(gc<u8>(0x80390698) + 2 * (10 * t->at<s16>(276) + 1)));
      t->at<u32>(224) = P(mem<s16>(gc<u8>(0x80390698) + 2 * (10 * t->at<s16>(276) + 2)));
      mul_matrix( P(t->at<u32>(184)), P((u8*)(mem<u32>(v3 + 48) + 48 * t->at<u32>(216) + 792)), P(&t->at<u8>(136)));
      mul_matrix(P(&t->at<u8>(136)), P((u8*)(mem<u32>(v3 + 52) + 792)), P(&t->at<u8>(136)));
      mul_matrix( P(&t->at<u8>(136)), P((u8*)(mem<u32>(v3 + 4 * t->at<u32>(220) + 52) + 48 * t->at<u32>(224) + 792)), P(&t->at<u8>(228)));
      result = t->at<u32>(196);
      if ( mem<u32>(result) == 2 )
        t->at<u8>(24) = 10;
    }
  }
  return;
}

// 8018C90C effect205_move__FP7task_st
void effect205_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    s32 v12 = 0;
    f64 v13 = 0;
    f64 v15 = 0;
    f64 v16 = 0;
    u32* v17 = nullptr;
    s32 v18 = 0;
    f64 v19 = 0;
    f64 v20 = 0;
    f64 v21 = 0;
    f64 v22 = 0;
    f64 v23 = 0;
    f64 v24 = 0;
    f64 v25 = 0;
    f64 v26 = 0;
    f64 v27 = 0;

  v3 = t->at<u32>(200);
  result = (s32)&G<s32>(0x80574E68);
  if ( !g_pauseCount )
  {
    v4 = (s8)t->at<u8>(24);
    if ( v4 == 2 )
    {
      mul_matrix(P(mem<u32>(v3 + 12)), P((u8*)(mem<u32>(v3 + 48) + 4536)), P(&t->at<u8>(88)));
      rot_trans_vect(P((gc<u8>(0x803907C0))), P(&t->at<u8>(44)), P(&t->at<u8>(88)));
      if ( t->at<u16>(268) == 128 )
      {
        t->at<u32>(32) = 12;
        { u64 id_ = name2id("white"); v8 = (u32)(id_ >> 32); v9 = (u32)id_; }
        G<s32>(0x80574E8C) = P(v9);
        G<s32>(0x80574E88) = P(v8);
        G<s32>(0x80574EA8) = 1684288255;
        G<s16>(0x80574EAC) = 0;
        G<s16>(0x80574EAE) = 4;
        G<s16>(0x80574EB0) = 90;
        t->at<u32>(332) += make_zanzou02(P((u8*)&G<s32>(0x80574E88)), P(t));
        set_seq2(P((gc<u8>(0x80390780))), P(&t->at<u8>(284)));
        do_seq2(P(&t->at<u8>(284)));
        v10 = (f32)(mem<f32>(v3) - 2000.0f);
        G<f32>(0x80574E9C) = mem<f32>(v3) - 2000.0f;
        G<f32>(0x80574EA0) = 0.0f;
        G<f32>(0x80574E74) = v10;
        G<f32>(0x80574E78) = 0.0f;
        v11 = (f32)(2000.0f + mem<f32>(v3 + 8));
        G<f32>(0x80574EA4) = 2000.0f + mem<f32>(v3 + 8);
        G<f32>(0x80574E7C) = v11;
        ++t->at<u8>(24);
      }
    }
    else if ( v4 >= 2 )
    {
      if ( v4 < 4 )
      {
        do_seq2(P(&t->at<u8>(284)));
        v12 = t->at<u32>(32);
        t->at<u32>(32) = P(v12 - 1);
        if ( !v12 )
          G<s16>(0x80574EAC) = 1;
        mul_matrix(P(mem<u32>(v3 + 12)), P((u8*)(mem<u32>(v3 + 48) + 4536)), P(&t->at<u8>(88)));
        rot_trans_vect(P((gc<u8>(0x803907C0))), P(&t->at<u8>(44)), P(&t->at<u8>(88)));
        v13 = 0.0f;
        t->at<f32>(44) = t->at<f32>(44) - 5000.0f;
        v15 = mem<f32>(v3);
        G<f32>(0x80574E74) = mem<f32>(v3);
        G<f32>(0x80574E78) = v13;
        v16 = mem<f32>(v3 + 8);
        G<f32>(0x80574E7C) = mem<f32>(v3 + 8);
        G<f32>(0x80574E90) = t->at<f32>(44);
        G<f32>(0x80574E94) = t->at<f32>(48);
        G<f32>(0x80574E98) = t->at<f32>(52);
        v24 = t->at<s16>(296) ^ 0x80000000;
        G<f32>(0x80574E9C) = (f32)v15 + (f32)((f64)(s32)(((u32)(s64)(v24)) ^ 0x80000000));
        v22 = t->at<s16>(298) ^ 0x80000000;
        G<f32>(0x80574EA0) = (f32)v13 + (f32)((f64)(s32)(((u32)(s64)(v22)) ^ 0x80000000));
        v20 = t->at<s16>(300) ^ 0x80000000;
        G<f32>(0x80574EA4) = (f32)v16 + (f32)((f64)(s32)(((u32)(s64)(v20)) ^ 0x80000000));
      }
    }
    else if ( t->at<u8>(24) )
    {
      if ( v4 >= 0 )
      {
        do_seq2(P(&t->at<u8>(284)));
        if ( t->at<u16>(268) == 50 )
        {
          t->at<u32>(32) = 4;
          G<s32>(0x80574EB4) = P(mem<u32>(v3 + 172) + t->at<u32>(336));
          { u64 id_ = name2id("white"); v5 = (u32)(id_ >> 32); v6 = (u32)id_; }
          G<s32>(0x80574E8C) = P(v6);
          G<s32>(0x80574E88) = P(v5);
          G<s32>(0x80574EA8) = 1684288255;
          G<s16>(0x80574EAC) = 0;
          G<s16>(0x80574EAE) = 12;
          G<s16>(0x80574EB0) = 90;
          t->at<u32>(336) += make_zanzou02(P((u8*)&G<s32>(0x80574E88)), P(t));
        }
        v7 = t->at<u32>(32);
        t->at<u32>(32) = P(v7 - 1);
        if ( !v7 )
        {
          G<s16>(0x80574EAC) = 1;
          t->at<u32>(32) = -1;
          ++t->at<u8>(24);
        }
        mul_matrix(P(mem<u32>(v3 + 12)), P((u8*)(mem<u32>(v3 + 48) + 4536)), P(&t->at<u8>(88)));
        rot_trans_vect(P((gc<u8>(0x803907C0))), P(&t->at<u8>(44)), P(&t->at<u8>(88)));
        G<f32>(0x80574E90) = t->at<f32>(44);
        G<f32>(0x80574E94) = t->at<f32>(48);
        G<f32>(0x80574E98) = t->at<f32>(52);
        G<f32>(0x80574E9C) = G<f32>(0x80574E74);
        G<f32>(0x80574EA0) = G<f32>(0x80574E78);
        G<f32>(0x80574EA4) = G<f32>(0x80574E7C);
        v19 = t->at<s16>(296) ^ 0x80000000;
        G<f32>(0x80574E74) = mem<f32>(G<s32>(0x80574E68)) + (f32)((f64)(s32)(((u32)(s64)(v19)) ^ 0x80000000));
        v21 = t->at<s16>(298) ^ 0x80000000;
        G<f32>(0x80574E78) = mem<f32>(G<s32>(0x80574E6C)) + (f32)((f64)(s32)(((u32)(s64)(v21)) ^ 0x80000000));
        v23 = t->at<s16>(300) ^ 0x80000000;
        G<f32>(0x80574E7C) = mem<f32>(G<s32>(0x80574E70)) + (f32)((f64)(s32)(((u32)(s64)(v23)) ^ 0x80000000));
      }
    }
    else
    {
      set_seq3(P((gc<u8>(0x803906C0))), P(&t->at<u8>(260)));
      set_seq2(P((gc<u8>(0x80390750))), P(&t->at<u8>(284)));
      t->at<u32>(332) = 0;
      t->at<u32>(336) = 0;
      t->at<u32>(32) = -1;
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        switch ( result )
        {
          case 205:
            G<s32>(0x80574E84) = P(mem<u32>(v3 + 164) + t->at<u32>(332));
            G<s32>(0x80574E68) = P((s32)(&t->at<u8>(44)));
            G<s32>(0x80574E6C) = P((s32)(&t->at<u8>(48)));
            G<s32>(0x80574E70) = P((s32)(&t->at<u8>(52)));
            G<s32>(0x80574E80) = P((s32)(gc<u8>(0x80390750)));
            result = make_laser(205, P((u8*)&G<s32>(0x80574E68)), P(t));
            t->at<u32>(332) += result;
            break;
          case 204:
            G<s32>(0x80574E84) = P(mem<u32>(v3 + 164) + t->at<u32>(332));
            G<s32>(0x80574E68) = P((s32)(&t->at<u8>(44)));
            G<s32>(0x80574E6C) = P((s32)(&t->at<u8>(48)));
            G<s32>(0x80574E70) = P((s32)(&t->at<u8>(52)));
            G<s32>(0x80574E80) = P((s32)(gc<u8>(0x80390780)));
            result = make_laser(204, P((u8*)&G<s32>(0x80574E68)), P(t));
            t->at<u32>(332) += result;
            break;
          case 201:
            v18 = t->at<s16>(282);
            if ( (u16)v18 )
            {
              if ( v18 == 1 )
              {
                v26 = t->at<s16>(278) ^ 0x80000000;
                result = make_efc( 201, 0, 0, 0, P((s32)t), (f32)(mem<f32>(v3) - 750.0f), 0.0f, (f32)(1000.0f + mem<f32>(v3 + 8)), (f32)((f32)((f64)(s32)(((u32)(s64)(v26)) ^ 0x80000000)) / 100.0f));
              }
              else
              {
                v27 = t->at<s16>(278) ^ 0x80000000;
                if ( v18 == 2 )
                  result = make_efc( 201, 0, 0, 0, P((s32)t), (f32)(1500.0f + mem<f32>(v3)), 0.0f, mem<f32>(v3 + 8), (f32)((f32)((f64)(s32)(((u32)(s64)(v27)) ^ 0x80000000)) / 100.0f));
                else
                  result = make_efc( 201, 0, 0, 0, P((s32)t), (f32)(3750.0f + mem<f32>(v3)), 0.0f, (f32)(mem<f32>(v3 + 8) - 1000.0f), (f32)((f32)((f64)(s32)(((u32)(s64)(v27)) ^ 0x80000000)) / 100.0f));
              }
            }
            else
            {
              v25 = t->at<s16>(278) ^ 0x80000000;
              result = make_efc( 201, 0, 0, 0, P((s32)t), (f32)(mem<f32>(v3) - 3000.0f), 0.0f, (f32)(2000.0f + mem<f32>(v3 + 8)), (f32)((f32)((f64)(s32)(((u32)(s64)(v25)) ^ 0x80000000)) / 100.0f));
            }
            break;
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    v17 = P(t->at<u32>(196));
    if ( v17 )
      mem<u32>(v17) = 1;
    return kill_task(P(t));
  }
  return;
}

// 8018CFF8 effect206_move__FP7task_st
void effect206_move(task_st* t) {
    s32 result = 0;
    u32* v3 = nullptr;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803907D8))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( result == 597 )
        {
          t->at<f32>(216) = (f64)(s32)(t->at<s16>(272));
          v5 = t->at<s16>(274) ^ 0x80000000;
          t->at<f32>(220) = (f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000);
          v6 = t->at<s16>(276) ^ 0x80000000;
          t->at<f32>(224) = (f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000);
          unit_matrix(P(&t->at<u8>(88)));
          rot_x_matrix(3522, P(&t->at<u8>(88)));
          v7 = t->at<s16>(272) ^ 0x80000000;
          trans_matrix( (f32)((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(274))), (f32)((f64)(s32)(t->at<s16>(276))), P(&t->at<u8>(88)));
          mul_matrix(P(t->at<u32>(184)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
          unit_vector3d(P(&t->at<u8>(216)));
          rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(&t->at<u8>(88)));
          v8 = t->at<s16>(278) ^ 0x80000000;
          make_eparts( 579, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(88)), nullptr, P(t->at<u32>(200)), P(t));
          v9 = t->at<s16>(278) ^ 0x80000000;
          make_eparts( 580, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), nullptr, nullptr, nullptr, P(t));
          v10 = t->at<s16>(278) ^ 0x80000000;
          make_eparts( 597, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(88)), nullptr, nullptr, P(t));
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    v3 = P(t->at<u32>(196));
    if ( v3 )
      mem<u32>(v3) = 1;
    return kill_task(P(t));
  }
  return;
}

// 8018D2A8 effect207_move__FP7task_st
void effect207_move(task_st* t) {
    s32 result = 0;
    u32* v3 = nullptr;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803909A8))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( result == 1556 )
        {
          t->at<f32>(216) = (f64)(s32)(t->at<s16>(272));
          v5 = t->at<s16>(274) ^ 0x80000000;
          t->at<f32>(220) = (f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000);
          v6 = t->at<s16>(276) ^ 0x80000000;
          t->at<f32>(224) = (f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000);
          unit_matrix(P(&t->at<u8>(88)));
          v7 = t->at<s16>(272) ^ 0x80000000;
          trans_matrix( (f32)((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(274))), (f32)((f64)(s32)(t->at<s16>(276))), P(&t->at<u8>(88)));
          mul_matrix(P(t->at<u32>(184)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
          unit_vector3d(P(&t->at<u8>(216)));
          rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(&t->at<u8>(88)));
          v8 = t->at<s16>(278) ^ 0x80000000;
          make_eparts( 579, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(88)), nullptr, P(t->at<u32>(200)), P(t));
          v9 = t->at<s16>(278) ^ 0x80000000;
          make_eparts( 580, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), nullptr, nullptr, nullptr, P(t));
          v10 = t->at<s16>(278) ^ 0x80000000;
          make_eparts( 1556, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(88)), nullptr, nullptr, P(t));
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    v3 = P(t->at<u32>(196));
    if ( v3 )
      mem<u32>(v3) = 1;
    return kill_task(P(t));
  }
  return;
}

// 8018D54C effect208_move__FP7task_st
void effect208_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    u32* v4 = nullptr;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;

  v3 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803909F8))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( result == 597 )
        {
          v6 = t->at<s16>(272) ^ 0x80000000;
          t->at<f32>(216) = (f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000);
          v7 = t->at<s16>(274) ^ 0x80000000;
          t->at<f32>(220) = (f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000);
          v8 = t->at<s16>(276) ^ 0x80000000;
          t->at<f32>(224) = (f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000);
          mul_matrix( P(mem<u32>(v3 + 12)), P((u8*)(mem<u32>(v3 + 48) + 48 * t->at<s16>(282) + 3864)), P(&t->at<u8>(88)));
          rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(&t->at<u8>(88)));
          v9 = t->at<s16>(280) ^ 0x80000000;
          rot_x_matrix( (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)) / 10.0f)) / 360.0), P(&t->at<u8>(88)));
          v10 = t->at<s16>(278) ^ 0x80000000;
          make_eparts( 579, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(88)), nullptr, P(t->at<u32>(200)), P(t));
          v11 = t->at<s16>(278) ^ 0x80000000;
          make_eparts( 580, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v11)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), nullptr, nullptr, nullptr, P(t));
          v12 = t->at<s16>(278) ^ 0x80000000;
          make_eparts( 597, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v12)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(88)), nullptr, nullptr, P(t));
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    v4 = P(t->at<u32>(196));
    if ( v4 )
      mem<u32>(v4) = 1;
    return kill_task(P(t));
  }
  return;
}

// 8018D7F0 eparts1007_move__FP7task_st
void eparts1007_move(task_st* t) {
    f64 v1 = 0;
    u32 a1 = reinterpret_cast<u32>(t);

  switch ( mem<u16>(a1 + 40) )
  {
    case 0x615:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = 0.02f;
      { mdl_type01_move(P(a1), P((gc<u8>(0x80390FA8)))); return; }
    case 0x616:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = 0.03f;
      { mdl_type01_move(P(a1), P((gc<u8>(0x80390FA8)))); return; }
    case 0x617:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 72) = -0.04f;
      { mdl_type01_move(P(a1), P((gc<u8>(0x80390FA8)))); return; }
    case 0x618:
      { mdl_type01_move(P(a1), P((gc<u8>(0x80390FA8)))); return; }
    case 0x619:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 0.7f;
        mem<u32>(a1 + 480) = -1657601;
        mem<u32>(a1 + 476) = -258592001;
        mem<u32>(a1 + 472) = -258592001;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      goto LABEL_13;
    case 0x61A:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 0.9f;
        mem<u32>(a1 + 480) = 255;
        mem<u32>(a1 + 476) = -926352641;
        mem<u32>(a1 + 472) = -926352641;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
LABEL_13:
      a1 = P((u32)mdl_type04_move(P(a1), P((gc<u8>(0x80390FA8)))));
      break;
    case 0x61B:
      if ( !mem<u8>(a1 + 24) )
      {
        v1 = 0.0f;
        mem<f32>(a1 + 488) = 0.0f;
        mem<f32>(a1 + 484) = v1;
        mem<f32>(a1 + 480) = v1;
        mem<f32>(a1 + 476) = v1;
        mem<f32>(a1 + 472) = v1;
        mem<f32>(a1 + 468) = v1;
      }
      a1 = P((u32)sp3d_type03_move(P(a1), P((gc<u8>(0x80390FA8)))));
      break;
    default:
      return;
  }
  return;
}

// 8018D97C effect209_move__FP7task_st
void effect209_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x80390B18))), P(&t->at<u8>(260)));
      unit_matrix(P(&t->at<u8>(88)));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( !t->at<u16>(282) )
        {
          v5 = t->at<s16>(278) ^ 0x80000000;
          v3 = t->at<s16>(272) ^ 0x80000000;
          v4 = t->at<s16>(274) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v3)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(88)), nullptr, P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    return kill_task(P(t));
  }
  return;
}

// 8018DAD8 eparts1014_move__FP7task_st
void eparts1014_move(task_st* t) {
    alignas(8) u8 frame_[48] = {};  // original stack layout
    f32 (&v11)[6] = *reinterpret_cast<f32 (*)[6]>(frame_ + 8);
    u32* v2 = nullptr;
    u32 v3 = 0;
    u8* v4 = nullptr;
    s32 v5 = 0;
    u8* v6 = nullptr;
    s32 result = 0;
    s32 v8 = 0;
    s16 v9 = 0;
    s32 v10 = 0;

  v2 = P(t->at<u32>(200));
  v3 = P(&t->at<u8>(332));
  v4 = P(&t->at<u8>(348));
  t->at<u16>(42) &= ~0x80u;
  if ( g_dispMode >= 2 )
    t->at<u16>(42) |= 0x80u;
  v5 = t->at<u8>(25);
  if ( v5 )
  {
    if ( v5 == 10 )
    {
      t->at<u32>(192) = P(set_efc_loop(0, 0x7FFFFFFFu));
      at<u32>(v4, 8) = P((gc<u8>(0x80391980)));
      t->at<u8>(24) = 0;
      ++t->at<u8>(25);
    }
  }
  else
  {
    mem<u32>(v3) = mem<u32>(v2);
    at<u32>(v3, 4) = P(mem<u32>(v2 + (1)));
    at<u32>(v3, 8) = P(mem<u32>(v2 + (2)));
    t->at<u32>(344) = P(at<u32>(v3, 8));
    if ( mem<u32>(t->at<u32>(344)) == 16 )
    {
      t->at<u16>(496) = P(get_set_no(P((gc<u8>(0x80391A28))), t->at<u16>(40)));
      at<u16>(v4, 2) = 588;
    }
    else
    {
      t->at<u16>(496) = P(get_set_no(P((gc<u8>(0x803919B0))), t->at<u16>(40)));
    }
    t->at<u16>(496) = P(get_set_no(P((gc<u8>(0x803919B0))), t->at<u16>(40)));
    v6 = P((gc<u8>(0x803919B0) + 1 * (20 * t->at<s16>(496))));
    mem<u16>(v4) = mem<u16>(v6);
    at<u16>(v4, 2) = P(at<u16>(v6, 2));
    at<u32>(v4, 4) = P(at<u32>(v6, 4));
    at<u32>(v4, 8) = P(at<u32>(v6, 8));
    at<u32>(v4, 12) = P(at<u32>(v6, 12));
    at<u32>(v4, 16) = P(at<u32>(v6, 16));
    if ( mem<u32>(v3) == 2 )
    {
      at<u16>(v4, 2) = 590;
    }
    else if ( mem<u32>(v3) == 1 )
    {
      at<u16>(v4, 2) = 589;
    }
    t->at<u16>(42) |= 2u;
    t->at<u16>(42) |= 1u;
    unit_matrix(P(&t->at<u8>(136)));
    t->at<u16>(206) = P(t->at<u16>(40) - 1564);
    t->at<f32>(216) = t->at<f32>(44);
    t->at<f32>(220) = t->at<f32>(48);
    t->at<f32>(224) = t->at<f32>(52);
    t->at<u32>(192) = P(set_efc_loop(10, 0x80000000));
    t->at<u32>(196) = 0;
    ++t->at<u8>(25);
  }
  if ( (s8)t->at<u8>(25) < 10 )
  {
    result = t->at<u32>(344);
    v8 = mem<u32>(result);
    if ( mem<u32>(result) == 2 )
    {
      t->at<u8>(25) = 10;
    }
    else if ( mem<s32>(result) >= 2 )
    {
      if ( v8 == 17 )
        return kill_task(P(t));
      if ( v8 == 16 )
        at<u16>(v4, 2) = 588;
    }
    else if ( !v8 )
    {
      return;
    }
  }
  mul_matrix( P(t->at<u32>(184)), P((u8*)(at<u32>(v3, 4) + 48 * mem<s16>(gc<u8>(0x80391AA0) + 2 * (t->at<s16>(206))) + 792)), P(&t->at<u8>(88)));
  rot_trans_vect(P(&t->at<u8>(216)), P((u8*)v11), P(&t->at<u8>(88)));
  t->at<f32>(44) = v11[0];
  t->at<f32>(48) = v11[1];
  t->at<f32>(52) = v11[2];
  if ( mem<u32>(v3) )
  {
    if ( t->at<u8>(24) )
    {
      result = (s32)&g_frameCount;
      if ( !g_pauseCount )
      {
        result = t->at<u32>(32) + 1;
        t->at<u32>(32) = P(result);
        if ( (result & 1) != 0 )
          v9 = t->at<u16>(42) | 8;
        else
          v9 = t->at<u16>(42) & 0xFFF7;
        t->at<u16>(42) = P(v9);
      }
    }
  }
  v10 = t->at<s16>(40);
  if ( v10 < 1570 && v10 >= 1564 )
    { mdl_type02_move(P(t), P(v4)); return; }
  return;
}

// 8018DE30 effect210_move__FP7task_st
void effect210_move(task_st* t) {
    s32 result = 0;
    u8* v3 = nullptr;
    s32 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;

  v3 = P(&t->at<u8>(332));
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x80391050))), P(&t->at<u8>(260)));
      v4 = t->at<s16>(40);
      if ( v4 == 225 )
      {
        mem<u32>(v3) = 1;
      }
      else if ( v4 >= 225 )
      {
        if ( v4 < 227 )
          mem<u32>(v3) = 2;
      }
      else if ( v4 == 210 )
      {
        mem<u32>(v3) = 0;
      }
      at<u32>(v3, 4) = P(t->at<u32>(200));
      at<u32>(v3, 8) = P(t->at<u32>(196));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( !t->at<u16>(282) )
        {
          v6 = t->at<s16>(278) ^ 0x80000000;
          v5 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(274))), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P(v3), P(t));
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    return kill_task(P(t));
  }
  return;
}

// 8018DFD4 eparts1058_move__FP7task_st
void eparts1058_move(task_st* t) {
    u32 a1 = reinterpret_cast<u32>(t);
  switch ( mem<u16>(a1 + 40) )
  {
    case 0x648:
    case 0x649:
    case 0x64A:
    case 0x651:
    case 0x652:
    case 0x653:
      { mdl_type01_move(P(a1), P((gc<u8>(0x80392160)))); return; }
    case 0x64B:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = 0.05f;
      { mdl_type00_move(P(a1), P((gc<u8>(0x80392160)))); return; }
    case 0x64C:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = 0.01f;
      { mdl_type00_move(P(a1), P((gc<u8>(0x80392160)))); return; }
    case 0x64D:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 72) = -0.01f;
      { mdl_type00_move(P(a1), P((gc<u8>(0x80392160)))); return; }
    case 0x64E:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 72) = 0.005f;
      { mdl_type00_move(P(a1), P((gc<u8>(0x80392160)))); return; }
    case 0x64F:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 72) = 0.004f;
      { mdl_type00_move(P(a1), P((gc<u8>(0x80392160)))); return; }
    case 0x650:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 72) = 0.004f;
      { mdl_type01_move(P(a1), P((gc<u8>(0x80392160)))); return; }
    case 0x654:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 1.0f;
        mem<u32>(a1 + 480) = -1;
        mem<u32>(a1 + 476) = 255;
        mem<u32>(a1 + 472) = 255;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      goto LABEL_25;
    case 0x655:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 1.0f;
        mem<u32>(a1 + 480) = 9895935;
        mem<u32>(a1 + 476) = 255;
        mem<u32>(a1 + 472) = 255;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
LABEL_25:
      a1 = P((u32)sp3d_type01_move(P(a1), P((gc<u8>(0x80392160)))));
      break;
    default:
      return;
  }
  return;
}

// 8018E188 effect211_move__FP7task_st
void effect211_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;

  v3 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x80391AB0))), P(&t->at<u8>(260)));
      if ( (t->at<u16>(42) & 0x40) == 0 && v3 )
        t->at<f32>(56) = t->at<f32>(56) * mem<f32>(gc<u8>(0x8037C4D4) + 4 * (7 * (s16)get_efc_setpos_no(mem<u16>(v3 + 184)) + 6));
      v4 = -1000.0f;
      t->at<u32>(32) = 0;
      t->at<f32>(232) = (f32)v4 * t->at<f32>(56);
      unit_matrix(P(&t->at<u8>(88)));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
      ++t->at<u8>(24);
    }
    if ( ++t->at<u32>(32) == 160 )
    {
      scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
      make_particle( 2599, t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 1.0f, P(&t->at<u8>(88)), nullptr, P(&t->at<u8>(232)), P(t));
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( !t->at<u16>(282) )
        {
          v7 = t->at<s16>(278) ^ 0x80000000;
          v6 = t->at<s16>(274) ^ 0x80000000;
          v5 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    return kill_task(P(t));
  }
  return;
}

// 8018E39C eparts1026_move__FP7task_st
void eparts1026_move(task_st* t) {
    s32 v1 = 0;
    u32 a1 = reinterpret_cast<u32>(t);

  mem<f32>(a1 + 60) = 1.5f;
  v1 = mem<s16>(a1 + 40);
  if ( v1 == 1584 )
    goto LABEL_7;
  if ( v1 < 1584 )
  {
    if ( v1 != 1582 )
      goto LABEL_8;
LABEL_7:
    mem<u16>(a1 + 42) |= 1u;
    goto LABEL_8;
  }
  if ( v1 < 1591 && v1 >= 1587 )
    goto LABEL_7;
LABEL_8:
  switch ( mem<u16>(a1 + 40) )
  {
    case 0x628:
    case 0x629:
    case 0x62A:
    case 0x634:
    case 0x635:
    case 0x636:
    case 0x637:
      { mdl_type03_move(P(a1), P((gc<u8>(0x80393290)))); return; }
    case 0x62B:
    case 0x62C:
    case 0x62E:
    case 0x630:
      { mdl_type01_move(P(a1), P((gc<u8>(0x80393290)))); return; }
    case 0x62D:
    case 0x62F:
    case 0x633:
      { mdl_type00_move(P(a1), P((gc<u8>(0x80393290)))); return; }
    case 0x631:
    case 0x638:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 1.0f;
        mem<u32>(a1 + 480) = -1;
        mem<u32>(a1 + 476) = 255;
        mem<u32>(a1 + 472) = 255;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      goto LABEL_20;
    case 0x632:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 1.0f;
        mem<u32>(a1 + 480) = -6882561;
        mem<u32>(a1 + 476) = 255;
        mem<u32>(a1 + 472) = 255;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      goto LABEL_20;
    case 0x639:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 1.0f;
        mem<u32>(a1 + 480) = -6946561;
        mem<u32>(a1 + 476) = 255;
        mem<u32>(a1 + 472) = 255;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
LABEL_20:
      a1 = P((u32)sp3d_type01_move(P(a1), P((gc<u8>(0x80393290)))));
      break;
    default:
      return;
  }
  return;
}

// 8018E524 effect212_move__FP7task_st
void effect212_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803922B0))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( !t->at<u16>(282) )
        {
          v5 = t->at<s16>(278) ^ 0x80000000;
          v4 = t->at<s16>(274) ^ 0x80000000;
          v3 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v3)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    return kill_task(P(t));
  }
  return;
}

// 8018E664 eparts1044_move__FP7task_st
void eparts1044_move(task_st* t) {
    u8* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 result = 0;
    f64 v7 = 0;
    f64 v8 = 0;

  v2 = P(&t->at<u8>(332));
  if ( !t->at<u8>(24) )
  {
    t->at<u8>(25) = 0;
    t->at<u32>(32) = 0;
    v3 = t->at<s16>(40);
    if ( v3 < 1594 || v3 > 1602 || t->at<u8>(25) )
    {
      if ( (u16)(v3 - 1603) <= 2u || v3 == 1606 )
        t->at<u32>(192) = P(set_efc_loop(0, 0x80000000));
    }
    else
    {
      t->at<u32>(192) = P(set_efc_loop(120, 0x80000000));
    }
  }
  v4 = t->at<u8>(25);
  if ( v4 == 1 )
  {
    v5 = t->at<s16>(210);
    if ( v5 >= 100 )
      return kill_task(P(t));
    t->at<u16>(210) = P(v5 + 1);
    if ( t->at<s16>(210) > 100 )
      t->at<u16>(210) = 100;
  }
  else if ( !v4 && mem<u32>(t->at<u32>(196)) == 1 )
  {
    t->at<u8>(25) = 1;
  }
  ++t->at<u32>(32);
  result = t->at<s16>(40);
  switch ( t->at<u16>(40) )
  {
    case 0x63A:
    case 0x63D:
      if ( !t->at<u8>(24) )
        t->at<f32>(76) = 0.01f;
      { mdl_type00_move(P(t), P((gc<u8>(0x80394340)))); return; }
    case 0x63B:
      if ( !t->at<u8>(24) )
        t->at<f32>(76) = 0.007f;
      { mdl_type00_move(P(t), P((gc<u8>(0x80394340)))); return; }
    case 0x63C:
      if ( !t->at<u8>(24) )
        t->at<f32>(76) = 0.005f;
      { mdl_type00_move(P(t), P((gc<u8>(0x80394340)))); return; }
    case 0x63E:
      if ( t->at<u8>(25) )
      {
        at<u16>(v2, 2) = 597;
      }
      else
      {
        mem<u16>(v2) = mem<s16>(gc<u8>(0x80394390));
        at<u16>(v2, 2) = P(mem<s16>(gc<u8>(0x80394392)));
        at<u32>(v2, 4) = P(mem<s32>(gc<u8>(0x80394394)));
        at<u32>(v2, 8) = P(mem<u32>(gc<u8>(0x80394398)));
        at<u32>(v2, 12) = P(mem<u32>(gc<u8>(0x8039439C)));
        at<u32>(v2, 16) = P(mem<u32>(gc<u8>(0x803943A0)));
      }
      { mdl_type03_move(P(t), P(v2)); return; }
    case 0x63F:
    case 0x640:
    case 0x641:
    case 0x642:
    case 0x645:
    case 0x646:
      { mdl_type03_move(P(t), P((gc<u8>(0x80394340)))); return; }
    case 0x643:
      if ( !t->at<u8>(24) )
      {
        v7 = 1.0f;
        mem<u16>(v2) = mem<s16>(gc<u8>(0x803943F4));
        at<u16>(v2, 2) = P(mem<s16>(gc<u8>(0x803943F6)));
        at<u32>(v2, 4) = P(mem<s32>(gc<u8>(0x803943F8)));
        at<u32>(v2, 8) = P(mem<u32>(gc<u8>(0x803943FC)));
        at<u32>(v2, 12) = P(mem<s32>(gc<u8>(0x80394400)));
        at<u32>(v2, 16) = P(mem<s32>(gc<u8>(0x80394404)));
        t->at<f32>(488) = v7;
        t->at<u32>(480) = -10223361;
        t->at<u32>(476) = 255;
        t->at<u32>(472) = 255;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 20;
      }
      goto LABEL_37;
    case 0x644:
      if ( !t->at<u8>(24) )
      {
        v8 = 1.0f;
        mem<u16>(v2) = mem<s16>(gc<u8>(0x80394408));
        at<u16>(v2, 2) = P(mem<s16>(gc<u8>(0x8039440A)));
        at<u32>(v2, 4) = P(mem<s32>(gc<u8>(0x8039440C)));
        at<u32>(v2, 8) = P(mem<u32>(gc<u8>(0x80394410)));
        at<u32>(v2, 12) = P(mem<s32>(gc<u8>(0x80394414)));
        at<u32>(v2, 16) = P(mem<s32>(gc<u8>(0x80394418)));
        t->at<f32>(488) = v8;
        t->at<u32>(480) = -1;
        t->at<u32>(476) = 255;
        t->at<u32>(472) = 255;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 20;
      }
LABEL_37:
      result = sp3d_type01_move(P(t), P(v2));
      break;
    default:
      return;
  }
  return;
}

// 8018E998 effect213_move__FP7task_st
void effect213_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    u32* v4 = nullptr;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x80393440))), P(&t->at<u8>(260)));
      trans_matrix(0.0f, -1000.0f, 0.0f, P(&t->at<u8>(136)));
      t->at<u32>(32) = 0;
      t->at<u32>(36) = 0;
      ++t->at<u8>(24);
    }
    while ( 1 )
    {
      v3 = t->at<u32>(36);
      if ( v3 > 110 )
        break;
      v4 = P(t->at<u32>(196));
      if ( mem<u32>(v4) == 1 )
      {
        if ( !(v3 % 10) && v3 < 40 )
          make_efc( 416, P((s32)(&t->at<u8>(136))), P((s32)v4), P(t->at<u32>(200)), P((s32)t), 0.0f, 0.0f, 0.0f, 2.5f);
        ++t->at<u32>(36);
      }
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( !t->at<u16>(282) )
        {
          v5 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(274))), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(t->at<s16>(278))) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    return kill_task(P(t));
  }
  return;
}

// 8018EB64 effect214_move__FP7task_st
void effect214_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    f64 v4 = 0;
    u32* v5 = nullptr;

  v3 = t->at<u32>(200);
  result = (s32)&G<s32>(0x80574EB8);
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      mul_matrix(P(mem<u32>(v3 + 12)), P((u8*)(mem<u32>(v3 + 48) + 4680)), P(&t->at<u8>(88)));
      rot_trans_vect(P((gc<u8>(0x80394510))), P(&t->at<u8>(44)), P(&t->at<u8>(88)));
      v4 = (f32)(mem<f32>(v3 + 8) + (f32)(mem<f32>(v3 + 8) - mem<f32>(G<s32>(0x80574EC0))));
      G<f32>(0x80574EC4) = mem<f32>(v3) + (f32)(mem<f32>(v3) - mem<f32>(G<s32>(0x80574EB8)));
      G<f32>(0x80574EC8) = mem<f32>(v3 + 4);
      G<f32>(0x80574ECC) = v4;
    }
    else if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803944A0))), P(&t->at<u8>(260)));
      t->at<u32>(332) = 0;
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      if ( t->at<s16>(270) >= 0 )
      {
        G<s32>(0x80574ED4) = P(mem<u32>(v3 + 164) + t->at<u32>(332));
        G<s32>(0x80574EB8) = P((s32)(&t->at<u8>(44)));
        G<s32>(0x80574EBC) = P((s32)(&t->at<u8>(48)));
        G<s32>(0x80574EC0) = P((s32)(&t->at<u8>(52)));
        G<s32>(0x80574ED0) = P((s32)(gc<u8>(0x803944E0)));
        result = t->at<u32>(332) + make_laser(214, P((u8*)&G<s32>(0x80574EB8)), P(t));
        t->at<u32>(332) = P(result);
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    v5 = P(t->at<u32>(196));
    if ( v5 )
      mem<u32>(v5) = 1;
    return kill_task(P(t));
  }
  return;
}

// 8018ED10 effect215_move__FP7task_st
void effect215_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    u32* v4 = nullptr;

  v3 = t->at<u32>(200);
  result = (s32)&G<s32>(0x80574ED8);
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      mul_matrix(P(mem<u32>(v3 + 12)), P((u8*)(mem<u32>(v3 + 48) + 4152)), P(&t->at<u8>(88)));
      rot_trans_vect(P((gc<u8>(0x80394598))), P(&t->at<u8>(44)), P(&t->at<u8>(88)));
      t->at<f32>(216) = mem<f32>(v3) - t->at<f32>(44);
      t->at<f32>(220) = mem<f32>(v3 + 4) - t->at<f32>(48);
      t->at<f32>(224) = mem<f32>(v3 + 8) - t->at<f32>(52);
      G<f32>(0x80574EE4) = mem<f32>(v3) + t->at<f32>(216);
      G<f32>(0x80574EE8) = mem<f32>(v3 + 4) + t->at<f32>(220);
      G<f32>(0x80574EEC) = mem<f32>(v3 + 8) + t->at<f32>(224);
    }
    else if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x80394528))), P(&t->at<u8>(260)));
      t->at<u32>(332) = 0;
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( result == 215 )
        {
          G<s32>(0x80574EF4) = P(mem<u32>(v3 + 164) + t->at<u32>(332));
          G<s32>(0x80574ED8) = P((s32)(&t->at<u8>(44)));
          G<s32>(0x80574EDC) = P((s32)(&t->at<u8>(48)));
          G<s32>(0x80574EE0) = P((s32)(&t->at<u8>(52)));
          G<s32>(0x80574EF0) = P((s32)(gc<u8>(0x80394568)));
          result = make_laser(215, P((u8*)&G<s32>(0x80574ED8)), P(t));
          t->at<u32>(332) += result;
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    v4 = P(t->at<u32>(196));
    if ( v4 )
      mem<u32>(v4) = 1;
    return kill_task(P(t));
  }
  return;
}

// 8018EEEC calc_epoint03__FP7task_st
void calc_epoint03(task_st* t) {
    f64 v1 = 0;
    f64 v2 = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    f64 v16 = 0;

  v1 = mem<f32>(mem<u32>(gc<u8>(0x80335318)) + 4 * (3));
  G<f32>(0x80574F04) = mem<f32>(mem<u32>(gc<u8>(0x80335318)) + 4 * (3));
  v2 = (f32)(mem<f32>(mem<u32>(gc<u8>(0x80335318)) + 4 * (4)) - 1000.0f);
  G<f32>(0x80574F08) = mem<f32>(mem<u32>(gc<u8>(0x80335318)) + 4 * (4)) - 1000.0f;
  v3 = mem<f32>(mem<u32>(gc<u8>(0x80335318)) + 4 * (5));
  G<f32>(0x80574F0C) = mem<f32>(mem<u32>(gc<u8>(0x80335318)) + 4 * (5));
  v4 = (f32)ppc_fmadds(2.0f, (f32)((f32)v2 - mem<f32>(G<s32>(0x80574EFC))), (f32)v2);
  v5 = (f32)ppc_fmadds(2.0f, (f32)((f32)v3 - mem<f32>(G<s32>(0x80574F00))), (f32)v3);
  G<f32>(0x80574F04) = ppc_fmadds(2.0f, (f32)((f32)v1 - mem<f32>(G<s32>(0x80574EF8))), (f32)v1);
  G<f32>(0x80574F08) = v4;
  G<f32>(0x80574F0C) = v5;
  v6 = mem<f32>(mem<u32>(gc<u8>(0x80335318)) + 4 * (6));
  G<f32>(0x80574F24) = mem<f32>(mem<u32>(gc<u8>(0x80335318)) + 4 * (6));
  v7 = (f32)(mem<f32>(mem<u32>(gc<u8>(0x80335318)) + 4 * (7)) - 1000.0f);
  G<f32>(0x80574F28) = mem<f32>(mem<u32>(gc<u8>(0x80335318)) + 4 * (7)) - 1000.0f;
  v8 = mem<f32>(mem<u32>(gc<u8>(0x80335318)) + 4 * (8));
  G<f32>(0x80574F2C) = mem<f32>(mem<u32>(gc<u8>(0x80335318)) + 4 * (8));
  v9 = (f32)ppc_fmadds(2.0f, (f32)((f32)v8 - mem<f32>(G<s32>(0x80574F20))), (f32)v8);
  v10 = (f32)ppc_fmadds(2.0f, (f32)((f32)v6 - mem<f32>(G<s32>(0x80574F18))), (f32)v6);
  G<f32>(0x80574F28) = ppc_fmadds(2.0f, (f32)((f32)v7 - mem<f32>(G<s32>(0x80574F1C))), (f32)v7);
  G<f32>(0x80574F24) = v10;
  G<f32>(0x80574F2C) = v9;
  v11 = mem<f32>(mem<u32>(gc<u8>(0x80335318)) + 4 * (0));
  G<f32>(0x80574F44) = mem<f32>(mem<u32>(gc<u8>(0x80335318)) + 4 * (0));
  v12 = (f32)(mem<f32>(mem<u32>(gc<u8>(0x80335318)) + 4 * (1)) - 1000.0f);
  G<f32>(0x80574F48) = mem<f32>(mem<u32>(gc<u8>(0x80335318)) + 4 * (1)) - 1000.0f;
  v13 = mem<f32>(mem<u32>(gc<u8>(0x80335318)) + 4 * (2));
  G<f32>(0x80574F4C) = mem<f32>(mem<u32>(gc<u8>(0x80335318)) + 4 * (2));
  v14 = (f32)ppc_fmadds(2.0f, (f32)((f32)v12 - mem<f32>(G<s32>(0x80574F3C))), (f32)v12);
  v15 = (f32)ppc_fmadds(2.0f, (f32)((f32)v13 - mem<f32>(G<s32>(0x80574F40))), (f32)v13);
  v16 = (f32)ppc_fmadds(2.0f, (f32)((f32)v11 - mem<f32>(G<s32>(0x80574F38))), (f32)v11);
  G<f32>(0x80574F48) = ppc_fmadds(2.0f, (f32)((f32)v12 - mem<f32>(G<s32>(0x80574F3C))), (f32)v12);
  G<f32>(0x80574F44) = v16;
  G<f32>(0x80574F4C) = v15;
  return;
}

// 8018F024 effect216_move__FP7task_st
void effect216_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    f32* v6 = nullptr;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    f64 v16 = 0;
    f64 v17 = 0;
    f64 v18 = 0;
    f64 v19 = 0;
    f64 v20 = 0;
    f64 v21 = 0;
    f64 v22 = 0;
    f64 v23 = 0;
    f64 v24 = 0;
    f64 v25 = 0;
    f64 v26 = 0;
    f64 v27 = 0;
    u32* v28 = nullptr;

  v3 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) != 1 )
    {
      if ( t->at<u8>(24) )
        goto LABEL_20;
      v4 = t->at<s16>(40);
      if ( v4 != 216 )
      {
        if ( v4 != 246 )
        {
LABEL_11:
          t->at<u32>(332) = 0;
          ++t->at<u8>(24);
          goto LABEL_20;
        }
        if ( mem<u8>(gc<u8>(0x804A3294)) == 1 )
        {
          set_seq3(P((gc<u8>(0x80394608))), P(&t->at<u8>(260)));
          goto LABEL_11;
        }
        if ( mem<u8>(gc<u8>(0x804A3294)) == 2 )
        {
          set_seq3(P((gc<u8>(0x80394648))), P(&t->at<u8>(260)));
          goto LABEL_11;
        }
      }
      set_seq3(P((gc<u8>(0x803945A8))), P(&t->at<u8>(260)));
      goto LABEL_11;
    }
    mul_matrix(P(mem<u32>(v3 + 12)), P((u8*)(mem<u32>(v3 + 48) + 4152)), P(&t->at<u8>(88)));
    rot_trans_vect(P((gc<u8>(0x803946C8))), P(&t->at<u8>(44)), P(&t->at<u8>(88)));
    mul_matrix(P(mem<u32>(v3 + 12)), P((u8*)(mem<u32>(v3 + 48) + 4344)), P(&t->at<u8>(88)));
    rot_trans_vect(P((gc<u8>(0x803946D4))), P(&t->at<u8>(228)), P(&t->at<u8>(88)));
    mul_matrix(P(mem<u32>(v3 + 12)), P((u8*)(mem<u32>(v3 + 48) + 4584)), P(&t->at<u8>(88)));
    rot_trans_vect(P((gc<u8>(0x803946E0))), P(&t->at<u8>(216)), P(&t->at<u8>(88)));
    v5 = t->at<s16>(40);
    if ( v5 == 216 )
    {
      v6 = P(t->at<u32>(200));
      v7 = mem<f32>(v6 + (1));
      v8 = (f32)(mem<f32>(v6) + (f32)(2.0f * (f32)(mem<f32>(v6) - mem<f32>(G<s32>(0x80574EF8)))));
      v9 = (f32)(mem<f32>(v6 + (1)) + (f32)(mem<f32>(v6 + (1)) - mem<f32>(G<s32>(0x80574EFC))));
      v10 = (f32)(mem<f32>(v6 + (2)) + (f32)(2.0f * (f32)(mem<f32>(v6 + (2)) - mem<f32>(G<s32>(0x80574F00)))));
      G<f32>(0x80574F04) = mem<f32>(v6) + (f32)(2.0f * (f32)(mem<f32>(v6) - mem<f32>(G<s32>(0x80574EF8))));
      G<f32>(0x80574F08) = v9;
      G<f32>(0x80574F0C) = v10;
      v11 = (f32)((f32)v7 - mem<f32>(G<s32>(0x80574F1C)));
      G<f32>(0x80574F24) = v8;
      G<f32>(0x80574F2C) = v10;
      G<f32>(0x80574F28) = ppc_fmadds(2.0f, (f32)v11, (f32)v7);
      v12 = (f32)((f32)v7 - mem<f32>(G<s32>(0x80574F3C)));
      G<f32>(0x80574F44) = v8;
      G<f32>(0x80574F4C) = v10;
      G<f32>(0x80574F48) = ppc_fmadds(2.0f, (f32)v12, (f32)v7);
    }
    else if ( v5 == 246 )
    {
      if ( mem<u8>(gc<u8>(0x804A3294)) == 1 )
      {
        v13 = mem<f32>((u32)(mem<u32>(gc<u8>(0x80335310) + 4 * (0))));
        G<f32>(0x80574F04) = mem<f32>((u32)(mem<u32>(gc<u8>(0x80335310) + 4 * (0))));
        v14 = (f32)(mem<f32>((u32)(mem<u32>(gc<u8>(0x80335310) + 4 * (0))) + 4 * (1)) - 1000.0f);
        G<f32>(0x80574F08) = mem<f32>((u32)(mem<u32>(gc<u8>(0x80335310) + 4 * (0))) + 4 * (1)) - 1000.0f;
        v15 = mem<f32>((u32)(mem<u32>(gc<u8>(0x80335310) + 4 * (0))) + 4 * (2));
        G<f32>(0x80574F0C) = mem<f32>((u32)(mem<u32>(gc<u8>(0x80335310) + 4 * (0))) + 4 * (2));
        v16 = (f32)ppc_fmadds(2.0f, (f32)((f32)v15 - mem<f32>(G<s32>(0x80574F00))), (f32)v15);
        v17 = (f32)ppc_fmadds(2.0f, (f32)((f32)v13 - mem<f32>(G<s32>(0x80574EF8))), (f32)v13);
        G<f32>(0x80574F08) = ppc_fmadds(2.0f, (f32)((f32)v14 - mem<f32>(G<s32>(0x80574EFC))), (f32)v14);
        G<f32>(0x80574F04) = v17;
        G<f32>(0x80574F0C) = v16;
      }
      else if ( mem<u8>(gc<u8>(0x804A3294)) == 2 )
      {
        v18 = mem<f32>((u32)(mem<u32>(gc<u8>(0x80335314) + 4 * (0))) + 4 * (3));
        G<f32>(0x80574F24) = mem<f32>((u32)(mem<u32>(gc<u8>(0x80335314) + 4 * (0))) + 4 * (3));
        v19 = (f32)(mem<f32>((u32)(mem<u32>(gc<u8>(0x80335314) + 4 * (0))) + 4 * (4)) - 1000.0f);
        G<f32>(0x80574F28) = mem<f32>((u32)(mem<u32>(gc<u8>(0x80335314) + 4 * (0))) + 4 * (4)) - 1000.0f;
        v20 = mem<f32>((u32)(mem<u32>(gc<u8>(0x80335314) + 4 * (0))) + 4 * (5));
        G<f32>(0x80574F2C) = mem<f32>((u32)(mem<u32>(gc<u8>(0x80335314) + 4 * (0))) + 4 * (5));
        v21 = (f32)ppc_fmadds(2.0f, (f32)((f32)v20 - mem<f32>(G<s32>(0x80574F20))), (f32)v20);
        v22 = (f32)ppc_fmadds(2.0f, (f32)((f32)v18 - mem<f32>(G<s32>(0x80574F18))), (f32)v18);
        G<f32>(0x80574F28) = ppc_fmadds(2.0f, (f32)((f32)v19 - mem<f32>(G<s32>(0x80574F1C))), (f32)v19);
        G<f32>(0x80574F24) = v22;
        G<f32>(0x80574F2C) = v21;
        v23 = mem<f32>((u32)(mem<u32>(gc<u8>(0x80335314) + 4 * (0))));
        G<f32>(0x80574F44) = mem<f32>((u32)(mem<u32>(gc<u8>(0x80335314) + 4 * (0))));
        v24 = (f32)(mem<f32>((u32)(mem<u32>(gc<u8>(0x80335314) + 4 * (0))) + 4 * (1)) - 1000.0f);
        G<f32>(0x80574F48) = mem<f32>((u32)(mem<u32>(gc<u8>(0x80335314) + 4 * (0))) + 4 * (1)) - 1000.0f;
        v25 = mem<f32>((u32)(mem<u32>(gc<u8>(0x80335314) + 4 * (0))) + 4 * (2));
        G<f32>(0x80574F4C) = mem<f32>((u32)(mem<u32>(gc<u8>(0x80335314) + 4 * (0))) + 4 * (2));
        v26 = (f32)ppc_fmadds(2.0f, (f32)((f32)v25 - mem<f32>(G<s32>(0x80574F40))), (f32)v25);
        v27 = (f32)ppc_fmadds(2.0f, (f32)((f32)v23 - mem<f32>(G<s32>(0x80574F38))), (f32)v23);
        G<f32>(0x80574F48) = ppc_fmadds(2.0f, (f32)((f32)v24 - mem<f32>(G<s32>(0x80574F3C))), (f32)v24);
        G<f32>(0x80574F44) = v27;
        G<f32>(0x80574F4C) = v26;
      }
      else
      {
        calc_epoint03(P(t));
      }
    }
LABEL_20:
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( result == 216 )
        {
          G<s32>(0x80574F14) = P(mem<u32>(v3 + 164) + t->at<u32>(332));
          G<s32>(0x80574EF8) = P((s32)(&t->at<u8>(44)));
          G<s32>(0x80574EFC) = P((s32)(&t->at<u8>(48)));
          G<s32>(0x80574F00) = P((s32)(&t->at<u8>(52)));
          G<s32>(0x80574F10) = P((s32)(gc<u8>(0x80394698)));
          result = make_laser(216, P((u8*)&G<s32>(0x80574EF8)), P(t));
          t->at<u32>(332) += result;
        }
        if ( t->at<u16>(270) == 206 )
        {
          if ( t->at<u16>(282) )
          {
            G<s32>(0x80574F54) = P(mem<u32>(v3 + 164) + t->at<u32>(332));
            G<s32>(0x80574F38) = P((s32)(&t->at<u8>(216)));
            G<s32>(0x80574F3C) = P((s32)(&t->at<u8>(220)));
            G<s32>(0x80574F40) = P((s32)(&t->at<u8>(224)));
            G<s32>(0x80574F50) = P((s32)(gc<u8>(0x80394698)));
            result = make_laser(206, P((u8*)&G<s32>(0x80574F38)), P(t));
          }
          else
          {
            G<s32>(0x80574F34) = P(mem<u32>(v3 + 164) + t->at<u32>(332));
            G<s32>(0x80574F18) = P((s32)(&t->at<u8>(228)));
            G<s32>(0x80574F1C) = P((s32)(&t->at<u8>(232)));
            G<s32>(0x80574F20) = P((s32)(&t->at<u8>(236)));
            G<s32>(0x80574F30) = P((s32)(gc<u8>(0x80394698)));
            result = make_laser(206, P((u8*)&G<s32>(0x80574F18)), P(t));
          }
          t->at<u32>(332) += result;
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    v28 = P(t->at<u32>(196));
    if ( v28 )
      mem<u32>(v28) = 1;
    return kill_task(P(t));
  }
  return;
}

// 8018F51C eparts1074_move__FP7task_st
void eparts1074_move(task_st* t) {
    u32* v1 = nullptr;
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    f64 v16 = 0;
    f64 v17 = 0;
    f64 v18 = 0;
    f64 v19 = 0;
    f64 v20 = 0;
    f64 v21 = 0;
    f64 v22 = 0;
    f64 v23 = 0;
    f64 v24 = 0;
    f64 v25 = 0;
    f64 v26 = 0;

  if ( ++t->at<u8>(25) == 35 )
  {
    v1 = P(t->at<u32>(184));
    v2 = mem<u32>(v1 + (1));
    t->at<u32>(136) = P(mem<u32>(v1));
    t->at<u32>(140) = P(v2);
    v3 = mem<u32>(v1 + (3));
    t->at<u32>(144) = P(mem<u32>(v1 + (2)));
    t->at<u32>(148) = P(v3);
    v4 = mem<u32>(v1 + (5));
    t->at<u32>(152) = P(mem<u32>(v1 + (4)));
    t->at<u32>(156) = P(v4);
    v5 = mem<u32>(v1 + (7));
    t->at<u32>(160) = P(mem<u32>(v1 + (6)));
    t->at<u32>(164) = P(v5);
    v6 = mem<u32>(v1 + (9));
    t->at<u32>(168) = P(mem<u32>(v1 + (8)));
    t->at<u32>(172) = P(v6);
    v7 = mem<u32>(v1 + (11));
    t->at<u32>(176) = P(mem<u32>(v1 + (10)));
    t->at<u32>(180) = P(v7);
    t->at<u16>(42) |= 2u;
  }
  v8 = t->at<s16>(40);
  if ( v8 == 1627 )
  {
    if ( !t->at<u8>(24) )
    {
      v18 = 0.0f;
      t->at<f32>(72) = -0.04f;
      v19 = -1.0f;
      t->at<f32>(488) = v18;
      v20 = -10.0f;
      t->at<f32>(484) = v18;
      t->at<f32>(480) = v19;
      t->at<f32>(476) = v18;
      t->at<f32>(472) = v18;
      t->at<f32>(468) = v20;
    }
    { mdl_type05_move(P(t), P((gc<u8>(0x80394B40)))); return; }
  }
  if ( v8 < 1627 )
  {
    if ( v8 == 1625 )
    {
      if ( !t->at<u8>(24) )
      {
        v12 = 0.0f;
        t->at<f32>(76) = -0.05f;
        v13 = -1.0f;
        t->at<f32>(488) = v12;
        v14 = -10.0f;
        t->at<f32>(484) = v12;
        t->at<f32>(480) = v13;
        t->at<f32>(476) = v12;
        t->at<f32>(472) = v12;
        t->at<f32>(468) = v14;
      }
    }
    else if ( v8 >= 1625 )
    {
      if ( !t->at<u8>(24) )
      {
        v15 = 0.0f;
        t->at<f32>(76) = 0.07f;
        v16 = -1.0f;
        t->at<f32>(488) = v15;
        v17 = -10.0f;
        t->at<f32>(484) = v15;
        t->at<f32>(480) = v16;
        t->at<f32>(476) = v15;
        t->at<f32>(472) = v15;
        t->at<f32>(468) = v17;
      }
    }
    else
    {
      if ( v8 < 1624 )
        return;
      if ( !t->at<u8>(24) )
      {
        v9 = 0.0f;
        t->at<f32>(76) = 0.08f;
        v10 = -1.0f;
        t->at<f32>(488) = v9;
        v11 = -10.0f;
        t->at<f32>(484) = v9;
        t->at<f32>(480) = v10;
        t->at<f32>(476) = v9;
        t->at<f32>(472) = v9;
        t->at<f32>(468) = v11;
      }
    }
    { mdl_type05_move(P(t), P((gc<u8>(0x80394B40)))); return; }
  }
  if ( v8 == 1629 )
  {
    if ( !t->at<u8>(24) )
    {
      v24 = 0.0f;
      t->at<f32>(72) = -0.1f;
      v25 = -1.0f;
      t->at<f32>(488) = v24;
      v26 = -10.0f;
      t->at<f32>(484) = v24;
      t->at<f32>(480) = v25;
      t->at<f32>(476) = v24;
      t->at<f32>(472) = v24;
      t->at<f32>(468) = v26;
    }
    { mdl_type05_move(P(t), P((gc<u8>(0x80394B40)))); return; }
  }
  if ( v8 < 1629 )
  {
    if ( !t->at<u8>(24) )
    {
      v21 = 0.0f;
      t->at<f32>(72) = -0.07f;
      v22 = -1.0f;
      t->at<f32>(488) = v21;
      v23 = -10.0f;
      t->at<f32>(484) = v21;
      t->at<f32>(480) = v22;
      t->at<f32>(476) = v21;
      t->at<f32>(472) = v21;
      t->at<f32>(468) = v23;
    }
    { mdl_type05_move(P(t), P((gc<u8>(0x80394B40)))); return; }
  }
  return;
}

// 8018F7A4 effect217_move__FP7task_st
void effect217_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803946F0))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( !t->at<u16>(282) )
        {
          v5 = t->at<s16>(278) ^ 0x80000000;
          v4 = t->at<s16>(274) ^ 0x80000000;
          v3 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v3)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    return kill_task(P(t));
  }
  return;
}

// 8018F8E4 eparts1086_move__FP7task_st
void eparts1086_move(task_st* t) {
    s32 v1 = 0;
    f64 v2 = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    f64 v16 = 0;
    f64 v17 = 0;
    f64 v18 = 0;
    f64 v19 = 0;

  v1 = t->at<s16>(40);
  if ( v1 == 1639 )
  {
    if ( !t->at<u8>(24) )
    {
      v11 = 0.0f;
      t->at<f32>(72) = -0.07f;
      v12 = -1.0f;
      t->at<f32>(488) = v11;
      v13 = -10.0f;
      t->at<f32>(484) = v11;
      t->at<f32>(480) = v12;
      t->at<f32>(476) = v11;
      t->at<f32>(472) = v11;
      t->at<f32>(468) = v13;
    }
    { mdl_type05_move(P(t), P((gc<u8>(0x803950E8)))); return; }
  }
  if ( v1 < 1639 )
  {
    if ( v1 == 1637 )
    {
      if ( !t->at<u8>(24) )
      {
        v5 = 0.0f;
        t->at<f32>(76) = -0.05f;
        v6 = -1.0f;
        t->at<f32>(488) = v5;
        v7 = -10.0f;
        t->at<f32>(484) = v5;
        t->at<f32>(480) = v6;
        t->at<f32>(476) = v5;
        t->at<f32>(472) = v5;
        t->at<f32>(468) = v7;
      }
    }
    else if ( v1 >= 1637 )
    {
      if ( !t->at<u8>(24) )
      {
        v8 = 0.0f;
        t->at<f32>(76) = 0.07f;
        v9 = -1.0f;
        t->at<f32>(488) = v8;
        v10 = -10.0f;
        t->at<f32>(484) = v8;
        t->at<f32>(480) = v9;
        t->at<f32>(476) = v8;
        t->at<f32>(472) = v8;
        t->at<f32>(468) = v10;
      }
    }
    else
    {
      if ( v1 < 1636 )
        return;
      if ( !t->at<u8>(24) )
      {
        v2 = 0.0f;
        t->at<f32>(76) = 0.1f;
        v3 = -1.0f;
        t->at<f32>(488) = v2;
        v4 = -10.0f;
        t->at<f32>(484) = v2;
        t->at<f32>(480) = v3;
        t->at<f32>(476) = v2;
        t->at<f32>(472) = v2;
        t->at<f32>(468) = v4;
      }
    }
    { mdl_type05_move(P(t), P((gc<u8>(0x803950E8)))); return; }
  }
  if ( v1 == 1641 )
  {
    if ( !t->at<u8>(24) )
    {
      v17 = 0.0f;
      v18 = -1.0f;
      t->at<f32>(488) = 0.0f;
      v19 = -10.0f;
      t->at<f32>(484) = v17;
      t->at<f32>(480) = v18;
      t->at<f32>(476) = v17;
      t->at<f32>(472) = v17;
      t->at<f32>(468) = v19;
    }
    { sp3d_type03_move(P(t), P((gc<u8>(0x803950E8)))); return; }
  }
  else if ( v1 < 1641 )
  {
    if ( !t->at<u8>(24) )
    {
      v14 = 0.0f;
      t->at<f32>(72) = -0.09f;
      v15 = -1.0f;
      t->at<f32>(488) = v14;
      v16 = -10.0f;
      t->at<f32>(484) = v14;
      t->at<f32>(480) = v15;
      t->at<f32>(476) = v14;
      t->at<f32>(472) = v14;
      t->at<f32>(468) = v16;
    }
    { mdl_type05_move(P(t), P((gc<u8>(0x803950E8)))); return; }
  }
  return;
}

// 8018FADC effect218_move__FP7task_st
void effect218_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x80394BB8))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( !t->at<u16>(282) )
        {
          v5 = t->at<s16>(278) ^ 0x80000000;
          v4 = t->at<s16>(274) ^ 0x80000000;
          v3 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v3)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    return kill_task(P(t));
  }
  return;
}

// 8018FC1C eparts1092_move__FP7task_st
void eparts1092_move(task_st* t) {
    s32 v1 = 0;
    f64 v2 = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    f64 v16 = 0;
    f64 v17 = 0;
    f64 v18 = 0;
    f64 v19 = 0;

  v1 = t->at<s16>(40);
  if ( v1 == 1645 )
  {
    if ( !t->at<u8>(24) )
    {
      v11 = 0.0f;
      t->at<f32>(72) = -0.04f;
      v12 = -1.0f;
      t->at<f32>(488) = v11;
      v13 = -10.0f;
      t->at<f32>(484) = v11;
      t->at<f32>(480) = v12;
      t->at<f32>(476) = v11;
      t->at<f32>(472) = v11;
      t->at<f32>(468) = v13;
    }
    { mdl_type05_move(P(t), P((gc<u8>(0x803955B0)))); return; }
  }
  if ( v1 < 1645 )
  {
    if ( v1 == 1643 )
    {
      if ( !t->at<u8>(24) )
      {
        v5 = 0.0f;
        t->at<f32>(76) = -0.05f;
        v6 = -1.0f;
        t->at<f32>(488) = v5;
        v7 = -10.0f;
        t->at<f32>(484) = v5;
        t->at<f32>(480) = v6;
        t->at<f32>(476) = v5;
        t->at<f32>(472) = v5;
        t->at<f32>(468) = v7;
      }
    }
    else if ( v1 >= 1643 )
    {
      if ( !t->at<u8>(24) )
      {
        v8 = 0.0f;
        t->at<f32>(76) = 0.07f;
        v9 = -1.0f;
        t->at<f32>(488) = v8;
        v10 = -10.0f;
        t->at<f32>(484) = v8;
        t->at<f32>(480) = v9;
        t->at<f32>(476) = v8;
        t->at<f32>(472) = v8;
        t->at<f32>(468) = v10;
      }
    }
    else
    {
      if ( v1 < 1642 )
        return;
      if ( !t->at<u8>(24) )
      {
        v2 = 0.0f;
        t->at<f32>(76) = 0.08f;
        v3 = -1.0f;
        t->at<f32>(488) = v2;
        v4 = -10.0f;
        t->at<f32>(484) = v2;
        t->at<f32>(480) = v3;
        t->at<f32>(476) = v2;
        t->at<f32>(472) = v2;
        t->at<f32>(468) = v4;
      }
    }
    { mdl_type05_move(P(t), P((gc<u8>(0x803955B0)))); return; }
  }
  if ( v1 == 1647 )
  {
    if ( !t->at<u8>(24) )
    {
      v17 = 0.0f;
      t->at<f32>(72) = -0.1f;
      v18 = -1.0f;
      t->at<f32>(488) = v17;
      v19 = -10.0f;
      t->at<f32>(484) = v17;
      t->at<f32>(480) = v18;
      t->at<f32>(476) = v17;
      t->at<f32>(472) = v17;
      t->at<f32>(468) = v19;
    }
    { mdl_type05_move(P(t), P((gc<u8>(0x803955B0)))); return; }
  }
  if ( v1 < 1647 )
  {
    if ( !t->at<u8>(24) )
    {
      v14 = 0.0f;
      t->at<f32>(72) = -0.07f;
      v15 = -1.0f;
      t->at<f32>(488) = v14;
      v16 = -10.0f;
      t->at<f32>(484) = v14;
      t->at<f32>(480) = v15;
      t->at<f32>(476) = v14;
      t->at<f32>(472) = v14;
      t->at<f32>(468) = v16;
    }
    { mdl_type05_move(P(t), P((gc<u8>(0x803955B0)))); return; }
  }
  return;
}

// 8018FE1C effect219_move__FP7task_st
void effect219_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x80395160))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( !t->at<u16>(282) )
        {
          v5 = t->at<s16>(278) ^ 0x80000000;
          v4 = t->at<s16>(274) ^ 0x80000000;
          v3 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v3)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    return kill_task(P(t));
  }
  return;
}

// 8018FF5C eparts1073_move__FP7task_st
void eparts1073_move(task_st* t) {
    alignas(8) u8 frame_[32] = {};  // original stack layout
    f32 (&v6)[4] = *reinterpret_cast<f32 (*)[4]>(frame_ + 8);
    s32 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    f64 v5 = 0;

  v2 = t->at<u32>(200);
  if ( !t->at<u8>(25) )
  {
    t->at<u16>(42) |= 2u;
    unit_matrix(P(&t->at<u8>(136)));
    t->at<f32>(216) = t->at<f32>(44);
    t->at<f32>(220) = t->at<f32>(48);
    t->at<f32>(224) = t->at<f32>(52);
    t->at<u32>(192) = P(set_efc_loop(0, 0x80000000));
    t->at<u32>(332) = P(t->at<u32>(196));
    t->at<u32>(196) = 0;
    ++t->at<u8>(25);
  }
  result = t->at<u32>(332);
  v4 = mem<u32>(result);
  if ( mem<u32>(result) != 1 )
  {
    if ( mem<s32>(result) >= 1 )
    {
      if ( v4 < 3 )
        return kill_task(P(t));
    }
    else if ( v4 >= 0 )
    {
      return;
    }
  }
  mul_matrix(P(t->at<u32>(184)), P((u8*)(mem<u32>(v2 + 48) + 4584)), P(&t->at<u8>(88)));
  rot_trans_vect(P(&t->at<u8>(216)), P((u8*)v6), P(&t->at<u8>(88)));
  t->at<f32>(44) = v6[0];
  t->at<f32>(48) = v6[1];
  t->at<f32>(52) = v6[2];
  if ( t->at<u16>(40) == 1623 )
  {
    if ( !t->at<u8>(24) )
    {
      v5 = 0.0f;
      t->at<f32>(488) = 0.0f;
      t->at<f32>(484) = v5;
      t->at<f32>(480) = v5;
      t->at<f32>(476) = v5;
      t->at<f32>(472) = v5;
      t->at<f32>(468) = v5;
    }
    { sp3d_type03_move(P(t), P((gc<u8>(0x803957C8)))); return; }
  }
  return;
}

// 801900B4 effect220_move__FP7task_st
void effect220_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x80395628))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( !t->at<u16>(282) )
        {
          v3 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v3)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(274))), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(t->at<s16>(278))) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    return kill_task(P(t));
  }
  return;
}

// 801901F4 eparts1083_move__FP7task_st
void eparts1083_move(task_st* t) {
    alignas(8) u8 frame_[144] = {};  // original stack layout
    f32& v80 = *reinterpret_cast<f32*>(frame_ + 8);
    f32& v81 = *reinterpret_cast<f32*>(frame_ + 12);
    f32& v82 = *reinterpret_cast<f32*>(frame_ + 16);
    f64& v83 = *reinterpret_cast<f64*>(frame_ + 24);
    s32 v8 = 0;
    s32 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    f64 v16 = 0;
    f64 v17 = 0;
    f64 v18 = 0;
    f64 v19 = 0;
    f64 v20 = 0;
    f64 v21 = 0;
    f64 v22 = 0;
    f64 v23 = 0;
    f64 v24 = 0;
    f64 v25 = 0;
    f64 v26 = 0;
    f32* v27 = nullptr;
    f64 v28 = 0;
    f64 v29 = 0;
    f64 v30 = 0;
    s8 v31 = 0;
    s32 v32 = 0;
    f32* v33 = nullptr;
    s32 v34 = 0;
    f64 v35 = 0;
    f64 v36 = 0;
    f64 v37 = 0;
    f64 v38 = 0;
    f64 v39 = 0;
    f64 v40 = 0;
    f64 v41 = 0;
    f64 v42 = 0;
    f64 v43 = 0;
    f64 v44 = 0;
    f64 v45 = 0;
    f64 v46 = 0;
    f64 v47 = 0;
    f64 v48 = 0;
    f64 v49 = 0;
    f64 v50 = 0;
    f64 v51 = 0;
    f64 v52 = 0;
    f64 v53 = 0;
    f64 v54 = 0;
    f64 v55 = 0;
    f64 v56 = 0;
    f64 v57 = 0;
    f64 v58 = 0;
    f64 v59 = 0;
    s32 result = 0;
    s32 v61 = 0;
    f64 v62 = 0;
    s32 v63 = 0;
    s32 v64 = 0;
    s32* v65 = nullptr;
    s32 v66 = 0;
    s32 v67 = 0;
    f64 v68 = 0;
    f64 v69 = 0;
    f64 v70 = 0;
    f64 v71 = 0;
    f64 v72 = 0;
    f64 v73 = 0;

  v8 = t->at<u32>(12);
  v9 = mem<u32>(v8 + 200);
  v80 = mem<f32>(gc<u8>(0x80273148));
  v81 = mem<f32>(gc<u8>(0x8027314C));
  v82 = mem<f32>(gc<u8>(0x80273150));
  if ( !G<u8>(0x805ABE50) )
  {
    v10 = get_cos(49152);
    mem<f32>(gc<u8>(0x80395FA0)) = v10;
    v11 = get_sin(49152);
    mem<f32>(gc<u8>(0x80395FA4)) = v11;
    v12 = get_cos(0x4000);
    mem<f32>(gc<u8>(0x80395FD0)) = v12;
    v13 = get_sin(0x4000);
    mem<f32>(gc<u8>(0x80395FD4)) = v13;
    v14 = get_cos(54613);
    mem<f32>(gc<u8>(0x80396000)) = v14;
    v15 = get_sin(54613);
    mem<f32>(gc<u8>(0x80396004)) = v15;
    v16 = get_cos(10922);
    mem<f32>(gc<u8>(0x80396030)) = v16;
    v17 = get_sin(10922);
    mem<f32>(gc<u8>(0x80396034)) = v17;
    v18 = get_cos(60074);
    mem<f32>(gc<u8>(0x80396060)) = v18;
    v19 = get_sin(60074);
    mem<f32>(gc<u8>(0x80396064)) = v19;
    v20 = get_cos(5461);
    mem<f32>(gc<u8>(0x80396090)) = v20;
    v21 = get_sin(5461);
    mem<f32>(gc<u8>(0x80396094)) = v21;
    v22 = get_cos(54613);
    mem<f32>(gc<u8>(0x803960C0)) = v22;
    v23 = get_sin(54613);
    mem<f32>(gc<u8>(0x803960C4)) = v23;
    v24 = get_cos(10922);
    mem<f32>(gc<u8>(0x803960F0)) = v24;
    v25 = get_sin(10922);
    mem<f32>(gc<u8>(0x803960F4)) = v25;
    G<u8>(0x805ABE50) = 1;
  }
  if ( (mem<u32>(mem<u32>(v8 + 196)) & 0x10) != 0 )
  {
    mem<s16>(gc<u8>(0x80395C56)) = -2700;
    mem<s16>(gc<u8>(0x80395C66)) = -2700;
    mem<s16>(gc<u8>(0x80395C76)) = -2700;
    mem<s16>(gc<u8>(0x80395CB6)) = -2700;
    mem<s16>(gc<u8>(0x80395CC6)) = -2700;
    mem<s16>(gc<u8>(0x80395CD6)) = -2700;
    mem<s16>(gc<u8>(0x80395E16)) = -2700;
    mem<s16>(gc<u8>(0x80395E26)) = -2700;
    mem<s16>(gc<u8>(0x80395E36)) = -2700;
  }
  else
  {
    mem<s16>(gc<u8>(0x80395C56)) = -900;
    mem<s16>(gc<u8>(0x80395C66)) = -900;
    mem<s16>(gc<u8>(0x80395C76)) = -900;
    mem<s16>(gc<u8>(0x80395CB6)) = -900;
    mem<s16>(gc<u8>(0x80395CC6)) = -900;
    mem<s16>(gc<u8>(0x80395CD6)) = -900;
    mem<s16>(gc<u8>(0x80395E16)) = -900;
    mem<s16>(gc<u8>(0x80395E26)) = -900;
    mem<s16>(gc<u8>(0x80395E36)) = -900;
  }
  if ( !t->at<u8>(24) )
  {
    v26 = 0.0f;
    t->at<f32>(60) = 2.0f;
    t->at<u8>(28) = P(mem<u32>(t->at<u32>(196)));
    t->at<u8>(29) = P(static_cast<u8>(mem<u32>(mem<u32>(v8 + 196))) & 0xEF);
    t->at<f32>(44) = v26;
    t->at<f32>(48) = v26;
    t->at<f32>(52) = v26;
  }
  v27 = P((f32*)((char*)(gc<u8>(0x80395F78)) + 48 * (s8)t->at<u8>(28)));
  if ( (mem<u32>(mem<u32>(v8 + 196)) & 0x10) != 0 )
  {
    v28 = -mem<f32>(v27);
    v29 = mem<f32>(v27 + (1));
    v30 = -mem<f32>(v27 + (2));
  }
  else
  {
    v28 = mem<f32>(v27);
    v29 = mem<f32>(v27 + (1));
    v30 = mem<f32>(v27 + (2));
  }
  v31 = t->at<u8>(28);
  v32 = (s8)t->at<u8>(29);
  v83 = (t->at<s16>(268) + 1) ^ 0x80000000;
  v34 = 48 * v31;
  v33 = P((f32*)(v9 + 12 * v32));
  v35 = (f32)((f32)((f64)(s32)(((u32)(s64)(v83)) ^ 0x80000000)) / 40.0f);
  v36 = mem<f32>((char*)(gc<u8>(0x80395F78)) + v34 + 24);
  v37 = mem<f32>((char*)(gc<u8>(0x80395F78)) + v34 + 28);
  v38 = mem<f32>((char*)(gc<u8>(0x80395F78)) + v34 + 32);
  v39 = (f32)(mem<f32>(v33 + (29)) + mem<f32>((char*)(gc<u8>(0x80395F78)) + v34 + 12));
  v40 = mem<f32>((char*)(gc<u8>(0x80395F78)) + v34 + 36);
  v41 = (f32)(mem<f32>(v33 + (30)) + mem<f32>((char*)(gc<u8>(0x80395F78)) + v34 + 16));
  v42 = (f32)(3.0f * (f32)((f32)v35 * (f32)v35));
  v43 = mem<f32>((char*)(gc<u8>(0x80395F78)) + v34 + 40);
  v44 = mem<f32>((char*)(gc<u8>(0x80395F78)) + v34 + 44);
  v45 = (f32)(mem<f32>(v33 + (31)) + mem<f32>((char*)(gc<u8>(0x80395F78)) + v34 + 20));
  v46 = (f32)ppc_fmsubs(2.0f, (f32)((f32)v35 * (f32)((f32)v35 * (f32)v35)), (f32)(3.0f * (f32)((f32)v35 * (f32)v35)));
  v47 = 1.0f;
  v48 = (f32)ppc_fnmsubs(2.0f, (f32)((f32)v35 * (f32)v35), (f32)((f32)v35 * (f32)((f32)v35 * (f32)v35)));
  t->at<f32>(216) = t->at<f32>(228);
  v49 = (f32)((f32)((f32)v35 * (f32)((f32)v35 * (f32)v35)) - (f32)((f32)v35 * (f32)v35));
  v50 = (f32)((f32)v47 + (f32)v46);
  v51 = (f32)((f32)v35 + (f32)v48);
  v52 = -2.0f;
  t->at<f32>(220) = t->at<f32>(232);
  v53 = (f32)((f32)v28 * (f32)v50);
  v54 = (f32)ppc_fmadds((f32)v52, (f32)((f32)v35 * (f32)((f32)v35 * (f32)v35)), (f32)v42);
  v55 = 100.0f;
  v56 = 15000.0f;
  t->at<f32>(224) = t->at<f32>(236);
  t->at<f32>(44) = v53;
  t->at<f32>(44) = ppc_fmadds((f32)v39, (f32)v54, t->at<f32>(44));
  t->at<f32>(44) = ppc_fmadds((f32)((f32)v55 * (f32)v36), (f32)v51, t->at<f32>(44));
  t->at<f32>(44) = ppc_fmadds((f32)((f32)v56 * (f32)v40), (f32)v49, t->at<f32>(44));
  t->at<f32>(48) = (f32)v29 * (f32)v50;
  t->at<f32>(48) = ppc_fmadds((f32)v41, (f32)v54, t->at<f32>(48));
  t->at<f32>(48) = ppc_fmadds((f32)((f32)v55 * (f32)v37), (f32)v51, t->at<f32>(48));
  t->at<f32>(48) = ppc_fmadds((f32)((f32)v56 * (f32)v43), (f32)v49, t->at<f32>(48));
  t->at<f32>(52) = (f32)v30 * (f32)v50;
  t->at<f32>(52) = ppc_fmadds((f32)v45, (f32)v54, t->at<f32>(52));
  t->at<f32>(52) = ppc_fmadds((f32)((f32)v55 * (f32)v38), (f32)v51, t->at<f32>(52));
  t->at<f32>(52) = ppc_fmadds((f32)((f32)v56 * (f32)v44), (f32)v49, t->at<f32>(52));
  v57 = (f32)(t->at<f32>(228) - t->at<f32>(216));
  v58 = (f32)(t->at<f32>(232) - t->at<f32>(220));
  v59 = (f32)(t->at<f32>(236) - t->at<f32>(224));
  unit_matrix(P(&t->at<u8>(136)));
  v61 = t->at<s16>(40);
  if ( v61 == 1634 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(42) |= 2u;
      t->at<u8>(25) = 0;
    }
    result = mdl_type03_move(P(t), P((gc<u8>(0x80395E40))));
  }
  else if ( v61 >= 1634 )
  {
    if ( v61 < 1636 )
    {
      if ( !t->at<u8>(24) )
      {
        v73 = 0.02f;
        t->at<u16>(42) |= 2u;
        t->at<f32>(76) = v73;
        t->at<u8>(25) = 0;
      }
      result = mdl_type01_move(P(t), P((gc<u8>(0x80395E40))));
    }
  }
  else if ( v61 >= 1633 )
  {
    if ( !t->at<u8>(24) )
    {
      v62 = -0.05f;
      t->at<u16>(42) |= 2u;
      t->at<f32>(76) = v62;
      t->at<u8>(25) = 0;
    }
    v63 = t->at<s16>(268);
    if ( v63 == 5 )
    {
      t->at<u32>(32) = 34;
      mem<u32>((u32)(&G<u8>(0x80574F58)) + 4 * (12 * (s8)t->at<u8>(28) + 11)) = mem<u32>(v9 + 164) + mem<u32>(v8 + 332);
      { u64 id_ = name2id("enro_03e"); v64 = (u32)(id_ >> 32); v66 = (u32)id_; }
      v65 = P((s32*)((char*)&G<u8>(0x80574F58) + 48 * (s8)t->at<u8>(28)));
      mem<s32>(v65 + (1)) = P(v66);
      mem<s32>(v65) = P(v64);
      mem<u32>((u32)(&G<u8>(0x80574F58)) + 4 * (12 * (s8)t->at<u8>(28) + 8)) = -1;
      mem<u16>((u32)(&G<u8>(0x80574F58)) + 2 * (24 * (s8)t->at<u8>(28) + 18)) = 0;
      mem<u16>((u32)(&G<u8>(0x80574F58)) + 2 * (24 * (s8)t->at<u8>(28) + 19)) = 48;
      mem<u16>((u32)(&G<u8>(0x80574F58)) + 2 * (24 * (s8)t->at<u8>(28) + 20)) = 0;
      mem<u32>(v8 + 332) += sub_80169EA4((s32)&G<u8>(0x80574F58) + 48 * (s8)t->at<u8>(28), (s32)t);
    }
    else if ( v63 > 5 )
    {
      v67 = t->at<u32>(32);
      t->at<u32>(32) = P(v67 - 1);
      if ( !v67 )
        mem<u16>((u32)(&G<u8>(0x80574F58)) + 2 * (24 * (s8)t->at<u8>(28) + 18)) = 1;
      set_vector3d(P((u8*)&v80), 0.0f, 0.0f, 0.0f);
      rot_trans_vect(P((u8*)&v80), P((u8*)&v80), P(&t->at<u8>(88)));
      v68 = (f32)(v80 + (f32)v57);
      v69 = 200.0f;
      v70 = (f32)(v81 + (f32)v58);
      v71 = 250.0f;
      v72 = (f32)(v82 + (f32)v59);
      mem<f32>((u32)(&G<u8>(0x80574F58)) + 4 * (12 * (s8)t->at<u8>(28) + 2)) = v80 + (f32)v57;
      mem<f32>((u32)(&G<u8>(0x80574F58)) + 4 * (12 * (s8)t->at<u8>(28) + 3)) = (f32)v71 + (f32)v70;
      mem<f32>((u32)(&G<u8>(0x80574F58)) + 4 * (12 * (s8)t->at<u8>(28) + 4)) = v72;
      mem<f32>((u32)(&G<u8>(0x80574F58)) + 4 * (12 * (s8)t->at<u8>(28) + 5)) = (f32)v69 + (f32)v68;
      mem<f32>((u32)(&G<u8>(0x80574F58)) + 4 * (12 * (s8)t->at<u8>(28) + 6)) = (f32)v70 - (f32)v71;
      mem<f32>((u32)(&G<u8>(0x80574F58)) + 4 * (12 * (s8)t->at<u8>(28) + 7)) = v72;
    }
    result = mdl_type01_move(P(t), P((gc<u8>(0x80395E40))));
  }
  return;
}

// 80190970 eparts1080_move__FP7task_st
void eparts1080_move(task_st* t) {
    alignas(8) u8 frame_[32] = {};  // original stack layout
    f32 (&v22)[2] = *reinterpret_cast<f32 (*)[2]>(frame_ + 8);
    f32& v23 = *reinterpret_cast<f32*>(frame_ + 16);
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32* v9 = nullptr;
    s32 v10 = 0;
    s32 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    f64 v16 = 0;
    f64 v17 = 0;
    f64 v18 = 0;
    f64 v19 = 0;
    f64 v20 = 0;
  v2 = t->at<s16>(40);
  v3 = t->at<u32>(12);
  v4 = mem<u32>(v3 + 200);
  if ( v2 == 1631 )
  {
    if ( !t->at<u8>(24) )
    {
      v17 = 0.0f;
      v18 = -300.0f;
      t->at<f32>(488) = 0.0f;
      t->at<f32>(484) = v17;
      t->at<f32>(480) = v18;
      t->at<f32>(476) = v17;
      t->at<f32>(472) = v17;
      t->at<f32>(468) = v17;
      t->at<u32>(80) = 55;
    }
    { mdl_type05_move(P(t), P((gc<u8>(0x80395E40)))); return; }
  }
  if ( v2 >= 1631 )
  {
    if ( v2 >= 1633 )
      return;
    if ( !t->at<u8>(24) )
    {
      v19 = 0.0f;
      t->at<f32>(76) = 0.02f;
      v20 = -300.0f;
      t->at<f32>(488) = v19;
      t->at<f32>(484) = v19;
      t->at<f32>(480) = v20;
      t->at<f32>(476) = v19;
      t->at<f32>(472) = v19;
      t->at<f32>(468) = v19;
      t->at<u32>(80) = 55;
    }
    { mdl_type05_move(P(t), P((gc<u8>(0x80395E40)))); return; }
  }
  if ( v2 >= 1630 )
  {
    if ( !t->at<u8>(24) )
    {
      v5 = 0.0f;
      t->at<f32>(76) = -0.05f;
      v6 = -300.0f;
      t->at<f32>(488) = v5;
      t->at<f32>(484) = v5;
      t->at<f32>(480) = v6;
      t->at<f32>(476) = v5;
      t->at<f32>(472) = v5;
      t->at<f32>(468) = v5;
      t->at<u32>(80) = 55;
      t->at<u8>(28) = P(mem<u32>(t->at<u32>(196)));
    }
    v7 = t->at<s16>(268);
    if ( v7 == 1 )
    {
      t->at<u32>(32) = 63;
      mem<u32>((u32)(&G<u8>(0x80574F58)) + 4 * (12 * (s8)t->at<u8>(28) + 11)) = mem<u32>(v4 + 164) + mem<u32>(v3 + 332);
      { u64 id_ = name2id("enro_03e"); v8 = (u32)(id_ >> 32); v10 = (u32)id_; }
      v9 = P((s32*)((char*)&G<u8>(0x80574F58) + 48 * (s8)t->at<u8>(28)));
      mem<s32>(v9 + (1)) = P(v10);
      mem<s32>(v9) = P(v8);
      mem<u32>((u32)(&G<u8>(0x80574F58)) + 4 * (12 * (s8)t->at<u8>(28) + 8)) = -1;
      mem<u16>((u32)(&G<u8>(0x80574F58)) + 2 * (24 * (s8)t->at<u8>(28) + 18)) = 0;
      mem<u16>((u32)(&G<u8>(0x80574F58)) + 2 * (24 * (s8)t->at<u8>(28) + 19)) = 16;
      mem<u16>((u32)(&G<u8>(0x80574F58)) + 2 * (24 * (s8)t->at<u8>(28) + 20)) = 0;
      mem<u32>(v3 + 332) += sub_80169EA4((s32)&G<u8>(0x80574F58) + 48 * (s8)t->at<u8>(28), (s32)t);
    }
    else if ( v7 > 1 )
    {
      v11 = t->at<u32>(32);
      t->at<u32>(32) = P(v11 - 1);
      if ( !v11 )
        mem<u16>((u32)(&G<u8>(0x80574F58)) + 2 * (24 * (s8)t->at<u8>(28) + 18)) = 1;
      set_vector3d(P((u8*)v22), 0.0f, 0.0f, 0.0f);
      rot_trans_vect(P((u8*)v22), P((u8*)v22), P(&t->at<u8>(88)));
      v12 = v22[0];
      v13 = v22[1];
      v14 = 100.0f;
      v15 = v23;
      v16 = (f32)(100.0f + v23);
      mem<f32>((u32)(&G<u8>(0x80574F58)) + 4 * (12 * (s8)t->at<u8>(28) + 2)) = v22[0];
      mem<f32>((u32)(&G<u8>(0x80574F58)) + 4 * (12 * (s8)t->at<u8>(28) + 3)) = v13;
      mem<f32>((u32)(&G<u8>(0x80574F58)) + 4 * (12 * (s8)t->at<u8>(28) + 4)) = v16;
      mem<f32>((u32)(&G<u8>(0x80574F58)) + 4 * (12 * (s8)t->at<u8>(28) + 5)) = v12;
      mem<f32>((u32)(&G<u8>(0x80574F58)) + 4 * (12 * (s8)t->at<u8>(28) + 6)) = v13;
      mem<f32>((u32)(&G<u8>(0x80574F58)) + 4 * (12 * (s8)t->at<u8>(28) + 7)) = (f32)v15 - (f32)v14;
    }
    { mdl_type05_move(P(t), P((gc<u8>(0x80395E40)))); return; }
  }
  return;
}

// 80190CA0 effect221_move__FP7task_st
void effect221_move(task_st* t) {
    s32 result = 0;
    u8* v3 = nullptr;
    s32 v4 = 0;
    u8* v5 = nullptr;
    f64 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    f32* v10 = nullptr;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    f64 v16 = 0;
    f64 v17 = 0;
    f64 v18 = 0;

  v3 = P(&t->at<u8>(24));
  v4 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !*v3 )
    {
      if ( at<u16>(v3, 16) == 133 )
        set_seq3(P((gc<u8>(0x803957E0))), P(v3 + 236));
      else
        set_seq3(P((gc<u8>(0x80395930))), P(v3 + 236));
      v5 = P(mem<u32>(reinterpret_cast<u8*>(v3) + 172));
      if ( v5 )
        v3[4] = *v5 & 0xEF;
      else
        v3[4] = 0;
      at<u32>(v3, 308) = P(12424 * (s8)v3[4]);
      ++*v3;
    }
    while ( !at<u16>(v3, 242) )
    {
      do_seq3(P(v3 + 236));
      result = at<s16>(v3, 246);
      if ( (result & 0x8000u) == 0 )
      {
        if ( result == 3 )
        {
          v7 = 100.0f;
          mem<u32>(&v3[4 * at<s16>(v3, 258) + 312]) = at<s16>(v3, 258) + 2 * (s8)v3[4];
          v8 = at<s16>(v3, 258);
          v16 = at<s16>(v3, 254) ^ 0x80000000;
          v9 = mem<u32>(&v3[4 * v8 + 312]);
          v11 = (s32)&v3[4 * v8 + 312];
          v10 = P((f32*)(v4 + 12 * (s8)v3[4]));
          result = make_efc( at<s16>(v3, 246), 0, P(v11), 0, P((s32)t), (f32)(mem<f32>(v10 + (29)) + mem<f32>(gc<u8>(0x80395F18) + 4 * (3 * v9))), (f32)(mem<f32>(v10 + (30)) + mem<f32>(gc<u8>(0x80395F18) + 4 * (3 * v9 + 1))), (f32)(mem<f32>(v10 + (31)) + mem<f32>(gc<u8>(0x80395F18) + 4 * (3 * v9 + 2))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v16)) ^ 0x80000000)) / (f32)v7) * at<f32>(v3, 32)));
        }
        else if ( result < 1633 )
        {
          mem<u32>(&v3[4 * at<s16>(v3, 258) + 312]) = at<s16>(v3, 258);
          v14 = at<s16>(v3, 258);
          v18 = at<s16>(v3, 254) ^ 0x80000000;
          v15 = 12 * mem<u32>(&v3[4 * v14 + 312]);
          if ( (mem<u32>(mem<u32>(reinterpret_cast<u8*>(v3) + 172)) & 0x10) != 0 )
            make_eparts( at<u16>(v3, 246), -mem<f32>((char*)(gc<u8>(0x80395EB8)) + v15), mem<f32>((char*)(gc<u8>(0x80395EB8)) + v15 + 4), -mem<f32>((char*)(gc<u8>(0x80395EB8)) + v15 + 8), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v18)) ^ 0x80000000)) / 100.0f) * at<f32>(v3, 32)), P(mem<u32>(reinterpret_cast<u8*>(v3) + 160)), P((s32*)&v3[4 * v14 + 312]), nullptr, P(t));
          else
            make_eparts( at<u16>(v3, 246), mem<f32>((char*)(gc<u8>(0x80395EB8)) + v15), mem<f32>((char*)(gc<u8>(0x80395EB8)) + v15 + 4), mem<f32>((char*)(gc<u8>(0x80395EB8)) + v15 + 8), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v18)) ^ 0x80000000)) / 100.0f) * at<f32>(v3, 32)), P(mem<u32>(reinterpret_cast<u8*>(v3) + 160)), P((s32*)&v3[4 * v14 + 312]), nullptr, P(t));
        }
        else
        {
          mem<u32>(&v3[4 * at<s16>(v3, 258) + 312]) = at<s16>(v3, 258) + 2 * (s8)v3[4];
          v12 = at<s16>(v3, 258);
          v17 = at<s16>(v3, 254) ^ 0x80000000;
          v13 = 12 * mem<u32>(&v3[4 * v12 + 312]);
          if ( (mem<u32>(mem<u32>(reinterpret_cast<u8*>(v3) + 172)) & 0x10) != 0 )
            make_eparts( at<u16>(v3, 246), -mem<f32>((char*)(gc<u8>(0x80395EB8)) + v13), mem<f32>((char*)(gc<u8>(0x80395EB8)) + v13 + 4), -mem<f32>((char*)(gc<u8>(0x80395EB8)) + v13 + 8), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000)) / 100.0f) * at<f32>(v3, 32)), nullptr, P((s32*)&v3[4 * v12 + 312]), nullptr, P(t));
          else
            make_eparts( at<u16>(v3, 246), mem<f32>((char*)(gc<u8>(0x80395EB8)) + v13), mem<f32>((char*)(gc<u8>(0x80395EB8)) + v13 + 4), mem<f32>((char*)(gc<u8>(0x80395EB8)) + v13 + 8), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000)) / 100.0f) * at<f32>(v3, 32)), nullptr, P((s32*)&v3[4 * v12 + 312]), nullptr, P(t));
        }
        at<u16>(v3, 246) = -1;
      }
      if ( !at<u16>(v3, 240) )
        return;
    }
    return kill_task(P(t));
  }
  return;
}

// 801910F0 eparts1099_move__FP7task_st
void eparts1099_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;

  if ( !t->at<u8>(25) )
  {
    t->at<u32>(192) = P(set_efc_loop(0, 0x80000000));
    ++t->at<u8>(25);
  }
  result = t->at<u32>(196);
  v3 = mem<u32>(result);
  if ( mem<u32>(result) != 1 )
  {
    if ( mem<s32>(result) >= 1 )
    {
      if ( v3 < 3 )
        return kill_task(P(t));
    }
    else if ( v3 >= 0 )
    {
      return;
    }
  }
  result = t->at<s16>(40);
  switch ( t->at<u16>(40) )
  {
    case 0x671:
    case 0x674:
    case 0x677:
    case 0x67A:
    case 0x67D:
    case 0x680:
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 1.0f;
        t->at<u32>(480) = -1;
        t->at<u32>(476) = 255;
        t->at<u32>(472) = 255;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 20;
      }
      goto LABEL_15;
    case 0x672:
    case 0x675:
    case 0x678:
    case 0x67B:
    case 0x67E:
    case 0x681:
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 1.0f;
        t->at<u32>(480) = 13172735;
        t->at<u32>(476) = 255;
        t->at<u32>(472) = 255;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 20;
      }
LABEL_15:
      result = sp3d_type01_move(P(t), P((gc<u8>(0x80396F88))));
      break;
    default:
      return;
  }
  return;
}

// 80191234 eparts1098_move__FP7task_st
void eparts1098_move(task_st* t) {
    s32 v2 = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    s32 result = 0;
    s32 v6 = 0;

  v2 = t->at<u32>(200);
  if ( !t->at<u8>(25) )
  {
    t->at<u32>(192) = P(set_efc_loop(0, 0x80000000));
    v3 = 0.0f;
    v4 = 0.0f;
    t->at<u16>(206) = P((s32)t->at<f32>(44));
    t->at<f32>(44) = v3;
    t->at<u16>(42) |= 2u;
    t->at<u32>(336) = P(mem<s16>(gc<u8>(0x803970F0) + 2 * (10 * t->at<s16>(206))));
    t->at<u32>(340) = P(mem<s16>(gc<u8>(0x803970F0) + 2 * (10 * t->at<s16>(206) + 1)));
    t->at<u32>(344) = P(mem<s16>(gc<u8>(0x803970F0) + 2 * (10 * t->at<s16>(206) + 2)));
    make_eparts( t->at<u16>(40) + 1, v3, v3, v4, t->at<f32>(56), P(&t->at<u8>(136)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
    make_eparts( t->at<u16>(40) + 2, 0.0f, 0.0f, 0.0f, t->at<f32>(56), P(&t->at<u8>(136)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
    ++t->at<u8>(25);
  }
  result = t->at<u32>(196);
  v6 = mem<u32>(result);
  if ( mem<u32>(result) != 1 )
  {
    if ( mem<s32>(result) >= 1 )
    {
      if ( v6 < 3 )
        return kill_task(P(t));
    }
    else if ( v6 >= 0 )
    {
      return;
    }
  }
  mul_matrix( P(t->at<u32>(184)), P((u8*)(mem<u32>(v2 + 48) + 48 * t->at<u32>(336) + 792)), P(&t->at<u8>(136)));
  mul_matrix( P(&t->at<u8>(136)), P((u8*)(mem<u32>(v2 + 4 * t->at<u32>(340) + 52) + 48 * t->at<u32>(344) + 792)), P(&t->at<u8>(136)));
  mul_matrix( P(t->at<u32>(184)), P((u8*)(mem<u32>(v2 + 48) + 48 * t->at<u32>(336) + 3864)), P(&t->at<u8>(88)));
  rot_trans_vect( P((u8*)(gc<u8>(0x803970F0) + 2 * (10 * t->at<s16>(206) + 4))), P(&t->at<u8>(216)), P(&t->at<u8>(88)));
  trans_matrix2(t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), P(&t->at<u8>(136)));
  result = t->at<s16>(40);
  switch ( t->at<u16>(40) )
  {
    case 0x670:
    case 0x673:
    case 0x676:
    case 0x679:
    case 0x67C:
    case 0x67F:
      result = mdl_type00_move(P(t), P((gc<u8>(0x80396F88))));
      break;
    default:
      return;
  }
  return;
}

// 8019146C effect222_move__FP7task_st
void effect222_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803960F8))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( !t->at<u16>(282) )
        {
          v3 = t->at<s16>(280) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v3)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(274))), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(t->at<s16>(278))) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    return kill_task(P(t));
  }
  return;
}

// 801915AC eparts1116_move__FP7task_st
void eparts1116_move(task_st* t) {
    s32 v1 = 0;

  v1 = t->at<s16>(40);
  if ( v1 < 1670 && v1 >= 1666 )
    { mdl_type00_move(P(t), P((gc<u8>(0x80397478)))); return; }
  return;
}

// 801915EC effect223_move__FP7task_st
void effect223_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803972C8))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( !t->at<u16>(282) )
        {
          v5 = t->at<s16>(278) ^ 0x80000000;
          v4 = t->at<s16>(274) ^ 0x80000000;
          v3 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v3)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    return kill_task(P(t));
  }
  return;
}

// 8019172C eparts1120_move__FP7task_st
void eparts1120_move(task_st* t) {
    f64 v1 = 0;
    f64 v2 = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    f64 v16 = 0;
    f64 v17 = 0;
    f64 v18 = 0;
    f64 v19 = 0;
    f64 v20 = 0;
    u32 a1 = reinterpret_cast<u32>(t);

  switch ( mem<u16>(a1 + 40) )
  {
    case 0x686:
      if ( !mem<u8>(a1 + 24) )
      {
        v1 = 0.0f;
        v2 = -120.0f;
        mem<f32>(a1 + 488) = 0.0f;
        mem<f32>(a1 + 484) = v1;
        mem<f32>(a1 + 480) = v2;
      }
      goto LABEL_31;
    case 0x687:
      if ( !mem<u8>(a1 + 24) )
      {
        v3 = 0.0f;
        mem<f32>(a1 + 488) = 20.0f;
        v4 = -100.0f;
        mem<f32>(a1 + 484) = v3;
        mem<f32>(a1 + 480) = v4;
      }
      goto LABEL_31;
    case 0x688:
      if ( !mem<u8>(a1 + 24) )
      {
        v5 = 0.0f;
        mem<f32>(a1 + 488) = -20.0f;
        v6 = -100.0f;
        mem<f32>(a1 + 484) = v5;
        mem<f32>(a1 + 480) = v6;
      }
      goto LABEL_31;
    case 0x689:
      if ( !mem<u8>(a1 + 24) )
      {
        v7 = -30.0f;
        mem<f32>(a1 + 488) = 15.0f;
        v8 = -80.0f;
        mem<f32>(a1 + 484) = v7;
        mem<f32>(a1 + 480) = v8;
      }
      goto LABEL_31;
    case 0x68A:
      if ( !mem<u8>(a1 + 24) )
      {
        v9 = -30.0f;
        mem<f32>(a1 + 488) = -15.0f;
        v10 = -80.0f;
        mem<f32>(a1 + 484) = v9;
        mem<f32>(a1 + 480) = v10;
      }
      goto LABEL_31;
    case 0x68B:
      if ( !mem<u8>(a1 + 24) )
      {
        v11 = -20.0f;
        mem<f32>(a1 + 488) = 40.0f;
        v12 = -50.0f;
        mem<f32>(a1 + 484) = v11;
        mem<f32>(a1 + 480) = v12;
      }
      goto LABEL_31;
    case 0x68C:
      if ( !mem<u8>(a1 + 24) )
      {
        v13 = -20.0f;
        mem<f32>(a1 + 488) = -40.0f;
        v14 = -50.0f;
        mem<f32>(a1 + 484) = v13;
        mem<f32>(a1 + 480) = v14;
      }
      goto LABEL_31;
    case 0x68D:
      if ( !mem<u8>(a1 + 24) )
      {
        v15 = -40.0f;
        mem<f32>(a1 + 488) = 10.0f;
        v16 = -20.0f;
        mem<f32>(a1 + 484) = v15;
        mem<f32>(a1 + 480) = v16;
      }
      goto LABEL_31;
    case 0x68E:
      if ( !mem<u8>(a1 + 24) )
      {
        v17 = -40.0f;
        mem<f32>(a1 + 488) = -10.0f;
        v18 = -20.0f;
        mem<f32>(a1 + 484) = v17;
        mem<f32>(a1 + 480) = v18;
      }
      goto LABEL_31;
    case 0x68F:
      if ( !mem<u8>(a1 + 24) )
      {
        v19 = -20.0f;
        mem<f32>(a1 + 488) = 0.0f;
        v20 = -10.0f;
        mem<f32>(a1 + 484) = v19;
        mem<f32>(a1 + 480) = v20;
      }
LABEL_31:
      a1 = P((u32)sp3d_type03_move(P(a1), P((gc<u8>(0x803987B8)))));
      break;
    default:
      return;
  }
  return;
}

// 80191970 effect224_move__FP7task_st
void effect224_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803974C8))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( !t->at<u16>(282) )
        {
          v5 = t->at<s16>(278) ^ 0x80000000;
          v4 = t->at<s16>(274) ^ 0x80000000;
          v3 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v3)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    return kill_task(P(t));
  }
  return;
}

// 80191AB0 eparts1136_move__FP7task_st
void eparts1136_move(task_st* t) {
    s32 result = 0;

  if ( !t->at<u8>(25) )
  {
    t->at<u16>(42) |= 2u;
    t->at<u32>(192) = P(set_efc_loop(0, 0x80000000));
    ++t->at<u8>(25);
  }
  result = t->at<s16>(40);
  switch ( t->at<u16>(40) )
  {
    case 0x696:
    case 0x697:
    case 0x6A1:
      goto LABEL_21;
    case 0x698:
    case 0x699:
      { mdl_type01_move(P(t), P((gc<u8>(0x80399018)))); return; }
    case 0x69A:
    case 0x69F:
    case 0x6A0:
    case 0x6A4:
      if ( !t->at<u8>(24) )
        t->at<f32>(76) = -0.005f;
      goto LABEL_21;
    case 0x69B:
      if ( !t->at<u8>(24) )
        t->at<f32>(76) = -0.003f;
      goto LABEL_21;
    case 0x69C:
      if ( !t->at<u8>(24) )
        t->at<f32>(76) = -0.007f;
      goto LABEL_21;
    case 0x69D:
      if ( !t->at<u8>(24) )
        t->at<f32>(76) = -0.004f;
      goto LABEL_21;
    case 0x69E:
      if ( !t->at<u8>(24) )
        t->at<f32>(76) = -0.002f;
      goto LABEL_21;
    case 0x6A2:
    case 0x6A3:
      { mdl_type03_move(P(t), P((gc<u8>(0x80399018)))); return; }
    case 0x6A5:
      if ( !t->at<u8>(24) )
        t->at<f32>(76) = -0.001f;
LABEL_21:
      result = mdl_type00_move(P(t), P((gc<u8>(0x80399018))));
      break;
    default:
      return;
  }
  return;
}

// 80191C5C effect227_move__FP7task_st
void effect227_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803988A8))), P(&t->at<u8>(260)));
      unit_matrix(P(&t->at<u8>(136)));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(136)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( !t->at<u16>(282) )
        {
          v5 = t->at<s16>(278) ^ 0x80000000;
          v3 = t->at<s16>(272) ^ 0x80000000;
          v4 = t->at<s16>(274) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v3)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(136)), nullptr, P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    return kill_task(P(t));
  }
  return;
}

// 80191DB8 eparts1156_move__FP7task_st
void eparts1156_move(task_st* t) {
    s32 v1 = 0;
    f64 v2 = 0;
    f64 v3 = 0;

  v1 = t->at<s16>(40);
  if ( v1 >= 1710 )
  {
    if ( v1 < 1714 )
      { mdl_type00_move(P(t), P((gc<u8>(0x80399548)))); return; }
  }
  else if ( v1 >= 1706 )
  {
    if ( !t->at<u8>(24) )
    {
      v2 = 0.0f;
      v3 = -300.0f;
      t->at<f32>(488) = 0.0f;
      t->at<f32>(484) = v2;
      t->at<f32>(480) = v3;
      t->at<f32>(476) = v2;
      t->at<f32>(472) = v2;
      t->at<f32>(468) = v2;
      t->at<u32>(80) = 30;
    }
    { mdl_type05_move(P(t), P((gc<u8>(0x80399548)))); return; }
  }
  return;
}

// 80191E44 effect228_move__FP7task_st
void effect228_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x80399198))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( !t->at<u16>(282) )
        {
          v5 = t->at<s16>(278) ^ 0x80000000;
          v4 = t->at<s16>(274) ^ 0x80000000;
          v3 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v3)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    return kill_task(P(t));
  }
  return;
}

// 80191F84 eparts1167_move__FP7task_st
void eparts1167_move(task_st* t) {
    s32 v2 = 0;

  v2 = t->at<u32>(200);
  unit_matrix(P(&t->at<u8>(88)));
  mul_matrix(P(mem<u32>(v2 + 12)), P((u8*)(mem<u32>(v2 + 48) + 4488)), P(&t->at<u8>(88)));
  rot_trans_vect(P((gc<u8>(0x8039A308))), P(&t->at<u8>(44)), P(&t->at<u8>(88)));
  if ( t->at<u16>(40) == 1714 )
  {
    if ( !t->at<u8>(24) )
    {
      unit_matrix(P(&t->at<u8>(136)));
      t->at<u16>(42) |= 2u;
    }
    { mdl_type02_move(P(t), P((gc<u8>(0x8039A1A8)))); return; }
  }
  return;
}

// 80192028 eparts1164_move__FP7task_st
void eparts1164_move(task_st* t) {
    s32 v1 = 0;
    f64 v2 = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    f64 v16 = 0;
    f64 v17 = 0;
    f64 v18 = 0;
    f64 v19 = 0;
    f64 v20 = 0;
    f64 v21 = 0;
    f64 v22 = 0;

  v1 = t->at<s16>(40);
  if ( v1 == 1937 )
  {
    if ( !t->at<u8>(24) )
    {
      v17 = 1.4f;
      t->at<f32>(76) = 0.05f;
      v18 = 0.0f;
      t->at<f32>(60) = v17;
      v19 = -600.0f;
      t->at<f32>(488) = v18;
      t->at<f32>(484) = v18;
      t->at<f32>(480) = v19;
      t->at<f32>(476) = v18;
      t->at<f32>(472) = v18;
      t->at<f32>(468) = v18;
      t->at<u32>(80) = 70;
    }
    { mdl_type05_move(P(t), P((gc<u8>(0x8039A1A8)))); return; }
  }
  if ( v1 < 1937 )
  {
    if ( v1 != 1843 )
    {
      if ( v1 < 1843 )
      {
        if ( v1 == 1717 )
        {
          if ( !t->at<u8>(24) )
          {
            v10 = 0.8f;
            t->at<f32>(60) = 1.4f;
            t->at<f32>(488) = v10;
            t->at<u32>(480) = 255;
            t->at<u32>(476) = 846790655;
            t->at<u32>(472) = 846790655;
            t->at<u32>(468) = 255;
            t->at<u32>(484) = 20;
          }
        }
        else
        {
          if ( v1 < 1717 )
          {
            if ( v1 >= 1715 )
            {
              if ( !t->at<u8>(24) )
                t->at<f32>(60) = 1.4f;
              { mdl_type01_move(P(t), P((gc<u8>(0x8039A1A8)))); return; }
            }
            return;
          }
          if ( v1 >= 1719 )
            return;
          if ( !t->at<u8>(24) )
          {
            v11 = 0.4f;
            t->at<f32>(60) = 1.4f;
            t->at<f32>(488) = v11;
            t->at<u32>(480) = -1;
            t->at<u32>(476) = -92784641;
            t->at<u32>(472) = -92784641;
            t->at<u32>(468) = 255;
            t->at<u32>(484) = 20;
          }
        }
        { mdl_type04_move(P(t), P((gc<u8>(0x8039A1A8)))); return; }
      }
      if ( v1 == 1935 )
      {
        if ( !t->at<u8>(24) )
        {
          v12 = 1.4f;
          t->at<f32>(76) = -0.08f;
          v13 = 0.0f;
          t->at<f32>(60) = v12;
          v14 = -600.0f;
          t->at<f32>(488) = v13;
          t->at<f32>(484) = v13;
          t->at<f32>(480) = v14;
          t->at<f32>(476) = v13;
          t->at<f32>(472) = v13;
          t->at<f32>(468) = v13;
          t->at<u32>(80) = 70;
        }
      }
      else
      {
        if ( v1 < 1935 )
          return;
        if ( !t->at<u8>(24) )
        {
          v15 = 0.0f;
          t->at<f32>(60) = 1.4f;
          v16 = -600.0f;
          t->at<f32>(488) = v15;
          t->at<f32>(484) = v15;
          t->at<f32>(480) = v16;
          t->at<f32>(476) = v15;
          t->at<f32>(472) = v15;
          t->at<f32>(468) = v15;
          t->at<u32>(80) = 70;
        }
      }
      { mdl_type05_move(P(t), P((gc<u8>(0x8039A1A8)))); return; }
    }
    if ( !t->at<u8>(24) )
    {
      v2 = 1.4f;
      t->at<f32>(76) = -0.07f;
      t->at<f32>(60) = v2;
    }
    { mdl_type00_move(P(t), P((gc<u8>(0x8039A1A8)))); return; }
  }
  if ( v1 == 1941 )
  {
    if ( !t->at<u8>(24) )
    {
      v8 = 0.06f;
      v9 = 1.4f;
      t->at<f32>(72) = 0.06f;
      t->at<f32>(76) = v8;
      t->at<f32>(60) = v9;
    }
    { mdl_type00_move(P(t), P((gc<u8>(0x8039A1A8)))); return; }
  }
  if ( v1 < 1941 )
  {
    if ( v1 == 1939 )
    {
      if ( !t->at<u8>(24) )
      {
        v4 = -0.06f;
        t->at<f32>(72) = 0.04f;
        v5 = 1.4f;
        t->at<f32>(76) = v4;
        t->at<f32>(60) = v5;
      }
    }
    else if ( v1 >= 1939 )
    {
      if ( !t->at<u8>(24) )
      {
        v6 = -0.04f;
        t->at<f32>(72) = 0.03f;
        v7 = 1.4f;
        t->at<f32>(76) = v6;
        t->at<f32>(60) = v7;
      }
    }
    else if ( !t->at<u8>(24) )
    {
      v3 = 1.4f;
      t->at<f32>(76) = -0.03f;
      t->at<f32>(60) = v3;
    }
    { mdl_type00_move(P(t), P((gc<u8>(0x8039A1A8)))); return; }
  }
  if ( v1 == 1945 )
  {
    if ( !t->at<u8>(24) )
    {
      v22 = 0.9f;
      t->at<f32>(60) = 1.4f;
      t->at<f32>(488) = v22;
      t->at<u32>(480) = 255;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = -6931201;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x8039A1A8)))); return; }
  }
  if ( v1 >= 1945 )
    return;
  if ( v1 >= 1944 )
  {
    if ( !t->at<u8>(24) )
    {
      v20 = 0.8f;
      t->at<f32>(60) = 1.4f;
      t->at<f32>(488) = v20;
      t->at<u32>(480) = -1281;
      t->at<u32>(476) = -7586561;
      t->at<u32>(472) = -7586561;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x8039A1A8)))); return; }
  }
  if ( !t->at<u8>(24) )
  {
    v21 = 0.0f;
    t->at<f32>(60) = 1.4f;
    t->at<f32>(488) = v21;
    t->at<f32>(484) = v21;
    t->at<f32>(480) = v21;
    t->at<f32>(476) = v21;
    t->at<f32>(472) = v21;
    t->at<f32>(468) = v21;
  }
  { sp3d_type03_move(P(t), P((gc<u8>(0x8039A1A8)))); return; }
}

// 80192454 effect229_move__FP7task_st
void effect229_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    f64 v4 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;

  v3 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      unit_matrix(P(&t->at<u8>(88)));
      mul_matrix(P(mem<u32>(v3 + 12)), P((u8*)(mem<u32>(v3 + 48) + 4488)), P(&t->at<u8>(88)));
      rot_trans_vect(P((gc<u8>(0x8039A2FC))), P(&t->at<u8>(44)), P(&t->at<u8>(88)));
      unit_matrix(P(&t->at<u8>(88)));
      rot_y_matrix(0x4000, P(&t->at<u8>(88)));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
    }
    else if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803995E8))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( t->at<u16>(282) == 32 )
        {
          result = b_set_camera_vibration(result, t->at<u16>(272), t->at<u16>(274));
        }
        else if ( result == 2586 )
        {
          v4 = 0.0f;
          v6 = 0.0f;
          v9 = t->at<s16>(280) ^ 0x80000000;
          v7 = 0.0f;
          v8 = 1.0f;
          t->at<f32>(228) = (f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000);
          v11 = t->at<s16>(278) ^ 0x80000000;
          t->at<f32>(232) = (f64)(s32)(((u32)(s64)(v11)) ^ 0x80000000);
          result = make_particle( t->at<u16>(270), v4, v6, v7, v8, P(&t->at<u8>(88)), nullptr, P(&t->at<u8>(228)), P(t));
        }
        else
        {
          v13 = t->at<s16>(278) ^ 0x80000000;
          v10 = t->at<s16>(274) ^ 0x80000000;
          v12 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v12)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v13)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    return kill_task(P(t));
  }
  return;
}

// 80192690 eparts1169_move__FP7task_st
void eparts1169_move(task_st* t) {
    f64 v1 = 0;
    f64 v2 = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    u32 a1 = reinterpret_cast<u32>(t);

  switch ( mem<u16>(a1 + 40) )
  {
    case 0x6B7:
    case 0x6BC:
      { mdl_type00_move(P(a1), P((gc<u8>(0x8039A668)))); return; }
    case 0x6B8:
      if ( !mem<u8>(a1 + 24) )
      {
        v1 = 0.0f;
        v2 = -120.0f;
        mem<f32>(a1 + 488) = 0.0f;
        mem<f32>(a1 + 484) = v2;
        mem<f32>(a1 + 480) = v1;
        mem<f32>(a1 + 476) = v1;
        mem<f32>(a1 + 472) = v1;
        mem<f32>(a1 + 468) = v1;
        mem<u32>(a1 + 80) = 57;
      }
      goto LABEL_17;
    case 0x6B9:
      if ( !mem<u8>(a1 + 24) )
      {
        v3 = 0.0f;
        v4 = -90.0f;
        mem<f32>(a1 + 488) = 0.0f;
        mem<f32>(a1 + 484) = v4;
        mem<f32>(a1 + 480) = v3;
        mem<f32>(a1 + 476) = v3;
        mem<f32>(a1 + 472) = v3;
        mem<f32>(a1 + 468) = v3;
        mem<u32>(a1 + 80) = 57;
      }
      goto LABEL_17;
    case 0x6BA:
      if ( !mem<u8>(a1 + 24) )
      {
        v5 = 0.0f;
        v6 = -60.0f;
        mem<f32>(a1 + 488) = 0.0f;
        mem<f32>(a1 + 484) = v6;
        mem<f32>(a1 + 480) = v5;
        mem<f32>(a1 + 476) = v5;
        mem<f32>(a1 + 472) = v5;
        mem<f32>(a1 + 468) = v5;
        mem<u32>(a1 + 80) = 57;
      }
      goto LABEL_17;
    case 0x6BB:
      if ( !mem<u8>(a1 + 24) )
      {
        v7 = 0.0f;
        v8 = -5.0f;
        mem<f32>(a1 + 488) = 0.0f;
        mem<f32>(a1 + 484) = v8;
        mem<f32>(a1 + 480) = v7;
        mem<f32>(a1 + 476) = v7;
        mem<f32>(a1 + 472) = v7;
        mem<f32>(a1 + 468) = v7;
        mem<u32>(a1 + 80) = 57;
      }
LABEL_17:
      a1 = P((u32)mdl_type05_move(P(a1), P((gc<u8>(0x8039A668)))));
      break;
    case 0x6BD:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 0.7f;
        mem<u32>(a1 + 480) = -1;
        mem<u32>(a1 + 476) = -6278401;
        mem<u32>(a1 + 472) = -6278401;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      a1 = P((u32)mdl_type04_move(P(a1), P((gc<u8>(0x8039A668)))));
      break;
    default:
      return;
  }
  return;
}

// 8019283C effect230_move__FP7task_st
void effect230_move(task_st* t) {
    s32 result = 0;
    f32* v3 = nullptr;
    s32 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;

  v3 = P(t->at<u32>(200));
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x8039A318))), P(&t->at<u8>(260)));
      t->at<u32>(32) = 0;
      ++t->at<u8>(24);
    }
    v4 = t->at<u32>(32);
    t->at<u32>(32) = P(v4 + 1);
    if ( v4 == 60 && v3 )
    {
      v5 = t->at<s16>(278) ^ 0x80000000;
      make_efc( 202, 0, 0, 0, P((s32)t), mem<f32>(v3), 0.0f, mem<f32>(v3 + (2)), (f32)((f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)) / 100.0f));
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( !t->at<u16>(282) )
        {
          v8 = t->at<s16>(278) ^ 0x80000000;
          v7 = t->at<s16>(274) ^ 0x80000000;
          v6 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    return kill_task(P(t));
  }
  return;
}

// 801929F8 eparts1179_move__FP7task_st
void eparts1179_move(task_st* t) {
    s32 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    s32 v5 = 0;

  v2 = t->at<u32>(200);
  if ( !t->at<u8>(25) )
  {
    t->at<u32>(332) = P(t->at<u32>(196));
    t->at<u32>(192) = P(set_efc_loop(0, 0x80000000));
    t->at<u16>(42) |= 2u;
    t->at<u32>(336) = 32;
    t->at<u32>(340) = 0;
    t->at<u32>(344) = 1;
    t->at<u16>(206) = P(t->at<s16>(40) > 1730);
    ++t->at<u8>(25);
  }
  result = t->at<u32>(332);
  v4 = mem<u32>(result);
  if ( mem<u32>(result) != 1 )
  {
    if ( mem<s32>(result) >= 1 )
    {
      if ( v4 < 3 )
        return kill_task(P(t));
    }
    else if ( v4 >= 0 )
    {
      return;
    }
  }
  mul_matrix( P(t->at<u32>(184)), P((u8*)(mem<u32>(v2 + 48) + 48 * t->at<u32>(336) + 792)), P(&t->at<u8>(136)));
  mul_matrix( P(&t->at<u8>(136)), P((u8*)(mem<u32>(v2 + 4 * t->at<u32>(340) + 52) + 48 * t->at<u32>(344) + 792)), P(&t->at<u8>(136)));
  mul_matrix( P(t->at<u32>(184)), P((u8*)(mem<u32>(v2 + 48) + 48 * t->at<u32>(336) + 3864)), P(&t->at<u8>(88)));
  rot_trans_vect(P((gc<u8>(0x8039AF90) + 1 * (12 * t->at<s16>(206)))), P(&t->at<u8>(216)), P(&t->at<u8>(88)));
  trans_matrix2(t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), P(&t->at<u8>(136)));
  v5 = t->at<s16>(40);
  if ( v5 == 1740 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 1.0f;
      t->at<u32>(480) = -1;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x8039AF40)))); return; }
  }
  if ( v5 >= 1740 )
  {
    if ( v5 >= 1742 )
      return;
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 1.0f;
      t->at<u32>(480) = 9895935;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x8039AF40)))); return; }
  }
  if ( v5 < 1731 && v5 >= 1729 )
    { mdl_type00_move(P(t), P((gc<u8>(0x8039AF40)))); return; }
  return;
}

// 80192C48 effect231_move__FP7task_st
void effect231_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x8039A710))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( !t->at<u16>(282) )
        {
          v3 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v3)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(274))), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(t->at<s16>(278))) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    return kill_task(P(t));
  }
  return;
}

// 80192D88 eparts1181_move__FP7task_st
void eparts1181_move(task_st* t) {
    u32* v1 = nullptr;
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;

  if ( ++t->at<u8>(25) == 60 )
  {
    v1 = P(t->at<u32>(184));
    v2 = mem<u32>(v1 + (1));
    t->at<u32>(136) = P(mem<u32>(v1));
    t->at<u32>(140) = P(v2);
    v3 = mem<u32>(v1 + (3));
    t->at<u32>(144) = P(mem<u32>(v1 + (2)));
    t->at<u32>(148) = P(v3);
    v4 = mem<u32>(v1 + (5));
    t->at<u32>(152) = P(mem<u32>(v1 + (4)));
    t->at<u32>(156) = P(v4);
    v5 = mem<u32>(v1 + (7));
    t->at<u32>(160) = P(mem<u32>(v1 + (6)));
    t->at<u32>(164) = P(v5);
    v6 = mem<u32>(v1 + (9));
    t->at<u32>(168) = P(mem<u32>(v1 + (8)));
    t->at<u32>(172) = P(v6);
    v7 = mem<u32>(v1 + (11));
    t->at<u32>(176) = P(mem<u32>(v1 + (10)));
    t->at<u32>(180) = P(v7);
    t->at<u16>(42) |= 2u;
  }
  v8 = t->at<s16>(40);
  if ( v8 == 1738 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 1.0f;
      t->at<u32>(480) = -1;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x8039B398)))); return; }
  }
  if ( v8 >= 1738 )
  {
    if ( v8 >= 1740 )
      return;
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 1.0f;
      t->at<u32>(480) = -6946561;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x8039B398)))); return; }
  }
  if ( v8 >= 1733 )
    { mdl_type00_move(P(t), P((gc<u8>(0x8039B398)))); return; }
  if ( v8 >= 1731 )
  {
    if ( !t->at<u8>(24) )
    {
      v9 = 0.0f;
      v10 = -10.0f;
      t->at<f32>(488) = 0.0f;
      v11 = -20.0f;
      t->at<f32>(484) = v9;
      t->at<f32>(480) = v10;
      t->at<f32>(476) = v9;
      t->at<f32>(472) = v9;
      t->at<f32>(468) = v11;
      t->at<u32>(80) = 75;
    }
    { mdl_type05_move(P(t), P((gc<u8>(0x8039B398)))); return; }
  }
  return;
}

// 80192F3C effect232_move__FP7task_st
void effect232_move(task_st* t) {
    s32 result = 0;
    f32* v3 = nullptr;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;

  v3 = P(t->at<u32>(200));
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x8039AFA8))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( result == 2562 )
        {
          if ( t->at<u16>(282) )
          {
            v5 = -10.0f;
            t->at<f32>(216) = mem<f32>(v3);
            v6 = 0.0f;
            t->at<f32>(220) = mem<f32>(v3 + (1));
            t->at<f32>(224) = mem<f32>(v3 + (2));
            make_hahen( 0, P((gc<u8>(0x8039B4DC))), t->at<f32>(216), v5, t->at<f32>(224), v6, 0x968C8CFF, P(t));
          }
          else
          {
            v7 = t->at<s16>(272) ^ 0x80000000;
            t->at<f32>(216) = (f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000);
            v8 = t->at<s16>(274) ^ 0x80000000;
            t->at<f32>(220) = (f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000);
            v10 = t->at<s16>(276) ^ 0x80000000;
            t->at<f32>(224) = (f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000);
            rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(t->at<u32>(184)));
            make_hahen( 0, P((gc<u8>(0x8039B44C))), t->at<f32>(216), -10.0f, t->at<f32>(224), 0.0f, 0x968C8CFF, P(t));
          }
        }
        else if ( !t->at<u16>(282) )
        {
          v12 = t->at<s16>(278) ^ 0x80000000;
          v9 = t->at<s16>(274) ^ 0x80000000;
          v11 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v11)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v12)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    return kill_task(P(t));
  }
  return;
}

// 80193184 eparts1194_move__FP7task_st
void eparts1194_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;

  v3 = t->at<u32>(200);
  result = (s32)&G<s32>(0x805750D8);
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      mul_matrix(P(mem<u32>(v3 + 12)), P((u8*)(mem<u32>(v3 + 48) + 4056)), P(&t->at<u8>(88)));
      rot_trans_vect(P((gc<u8>(0x8039B72C))), P(&t->at<u8>(44)), P(&t->at<u8>(88)));
      t->at<f32>(216) = mem<f32>(v3) - mem<f32>(G<s32>(0x805751D8));
      t->at<f32>(220) = mem<f32>(v3 + 4) - mem<f32>(G<s32>(0x805751DC));
      t->at<f32>(224) = mem<f32>(v3 + 8) - mem<f32>(G<s32>(0x805751E0));
      G<f32>(0x805751E4) = mem<f32>(v3) + t->at<f32>(216);
      G<f32>(0x805751E8) = mem<f32>(v3 + 4) + t->at<f32>(220);
      G<f32>(0x805751EC) = mem<f32>(v3 + 8) + t->at<f32>(224);
    }
    else if ( !t->at<u8>(24) )
    {
      G<s32>(0x805751F4) = P(mem<u32>(v3 + 164) + 211596);
      G<s32>(0x805751D8) = P((s32)(&t->at<u8>(44)));
      G<s32>(0x805751DC) = P((s32)(&t->at<u8>(48)));
      G<s32>(0x805751E0) = P((s32)(&t->at<u8>(52)));
      G<s32>(0x805751F0) = P((s32)(gc<u8>(0x8039B690)));
      make_laser(1744, P((u8*)&G<s32>(0x805751D8)), P(t));
      ++t->at<u8>(24);
    }
    result = t->at<u32>(196);
    if ( mem<u32>(result) )
      return kill_task(P(t));
  }
  return;
}

// 80193300 eparts1193_move__FP7task_st
void eparts1193_move(task_st* t) {
    s32 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    char* v6 = nullptr;
    f32* v7 = nullptr;

  v2 = (s32)t->at<f32>(56);
  v4 = t->at<u32>(200);
  v5 = v2;
  result = (s32)&G<s32>(0x805750D8);
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      mul_matrix(P(mem<u32>(v4 + 12)), P((u8*)(mem<u32>(v4 + 48) + 4488)), P(&t->at<u8>(88)));
      rot_trans_vect(P((gc<u8>(0x8039B6CC) + 1 * (12 * v5))), P(&t->at<u8>(44)), P(&t->at<u8>(88)));
      mul_matrix(P(mem<u32>(v4 + 12)), P((u8*)(mem<u32>(v4 + 48) + 4056)), P(&t->at<u8>(88)));
      rot_trans_vect(P((gc<u8>(0x8039B720))), P(&t->at<u8>(228)), P(&t->at<u8>(88)));
      v7 = P((f32*)((char*)&G<u8>(0x805750F8) + 32 * v5));
      mem<f32>(v7 + (3)) = t->at<f32>(228);
      mem<f32>(v7 + (4)) = t->at<f32>(232);
      mem<f32>(v7 + (5)) = t->at<f32>(236);
    }
    else if ( !t->at<u8>(24) )
    {
      v6 = P((char*)&G<u8>(0x805750F8) + 32 * v2);
      mem<u32>(reinterpret_cast<u8*>(v6) + 28) = P(mem<u32>(v4 + 164) + 30228 * v2);
      mem<u32>(v6) = &t->at<u8>(44);
      mem<u32>(reinterpret_cast<u8*>(v6) + 4) = P(&t->at<u8>(48));
      mem<u32>(reinterpret_cast<u8*>(v6) + 8) = P(&t->at<u8>(52));
      mem<u32>(reinterpret_cast<u8*>(v6) + 24) = P((gc<u8>(0x8039B660)));
      make_laser(1743, P((u8*)v6), P(t));
      ++t->at<u8>(24);
    }
    result = t->at<u32>(196);
    if ( mem<u32>(result) )
      return kill_task(P(t));
  }
  return;
}

// 80193480 eparts1192_move__FP7task_st
void eparts1192_move(task_st* t) {
    s32 result = 0;

  result = t->at<u32>(200);
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      mul_matrix( P(mem<u32>(result + 12)), P((u8*)(mem<u32>(result + 48) + 4488)), P(&t->at<u8>(88)));
      rot_trans_vect(P((gc<u8>(0x8039B6C0))), P(&t->at<u8>(44)), P(&t->at<u8>(88)));
      G<f32>(0x805750E4) = 1000.0f + t->at<f32>(44);
      G<f32>(0x805750E8) = t->at<f32>(48) - 500.0f;
      G<f32>(0x805750EC) = t->at<f32>(52);
    }
    else if ( !t->at<u8>(24) )
    {
      G<s32>(0x805750F4) = P(mem<u32>(result + 164));
      G<s32>(0x805750D8) = P((s32)(&t->at<u8>(44)));
      G<s32>(0x805750DC) = P((s32)(&t->at<u8>(48)));
      G<s32>(0x805750E0) = P((s32)(&t->at<u8>(52)));
      G<s32>(0x805750F0) = P((s32)(gc<u8>(0x8039B630)));
      make_laser(1742, P((u8*)&G<s32>(0x805750D8)), P(t));
      ++t->at<u8>(24);
    }
    result = t->at<u32>(196);
    if ( mem<u32>(result) )
      return kill_task(P(t));
  }
  return;
}

// 801935A4 effect233_move__FP7task_st
void effect233_move(task_st* t) {
    s32 result = 0;
    u32* v3 = nullptr;
    f64 v4 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x8039B570))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        v4 = t->at<s16>(282) ^ 0x80000000;
        make_eparts( result, 0.0f, 0.0f, 0.0f, (f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)), nullptr, P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    v3 = P(t->at<u32>(196));
    if ( v3 )
      mem<u32>(v3) = 1;
    return kill_task(P(t));
  }
  return;
}

// 801936B0 eparts1195_move__FP7task_st
void eparts1195_move(task_st* t) {
    u8* v1 = nullptr;
    s32 v3 = 0;
    s32 result = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    f64 v9 = 0;

  v3 = t->at<u32>(12);
  if ( mem<u32>(t->at<u32>(196)) == 1 && t->at<u16>(40) == 1745 )
    { mdl_type03_move(P(t), P((gc<u8>(0x8039D050)))); return; }
  if ( !t->at<u8>(24) )
  {
    if ( t->at<u8>(25) != 1 )
      t->at<u8>(25) = 0;
    if ( t->at<u8>(26) != 1 )
      t->at<u8>(26) = 0;
    t->at<u8>(27) = 0;
    t->at<u32>(32) = 0;
    v5 = t->at<s16>(40);
    if ( v5 >= 1754 && v5 <= 1757 && !t->at<u8>(25) || v5 == 1763 || v5 == 1764 )
      t->at<u32>(192) = P(set_efc_loop(240, 0x80000000));
  }
  ++t->at<u32>(32);
  if ( !t->at<u8>(27) )
  {
    if ( mem<u32>(t->at<u32>(196)) == 1 )
    {
      if ( !mem<u8>(v3 + 25) )
        mem<u8>(v3 + 25) = 1;
      t->at<u8>(27) = 1;
    }
    v1 = P((u8*)(gc<u8>(0x8039CE98)));
  }
  if ( t->at<u8>(27) == 1 )
  {
    t->at<u8>(25) = 1;
    v1 = P((gc<u8>(0x8039D050)));
    v6 = t->at<u8>(26);
    if ( v6 || (v7 = t->at<s16>(40), v7 < 1754) || v7 > 1757 )
    {
      if ( !v6 )
      {
        v8 = t->at<s16>(40);
        if ( v8 == 1763 || v8 == 1764 )
        {
          t->at<u8>(26) = 1;
          t->at<u8>(24) = 0;
          t->at<u16>(316) = 0;
          t->at<u16>(292) = 0;
          t->at<u16>(268) = 0;
        }
      }
    }
    else
    {
      t->at<u8>(26) = 1;
      t->at<u8>(24) = 0;
      t->at<u16>(316) = 0;
      t->at<u16>(292) = 0;
      t->at<u16>(268) = 0;
    }
    t->at<u32>(192) = P(set_efc_loop(0, 0x7FFFFFFFu));
  }
  result = t->at<s16>(40);
  switch ( t->at<u16>(40) )
  {
    case 0x6D1:
    case 0x6D2:
    case 0x6D4:
    case 0x6D5:
    case 0x6DA:
    case 0x6DB:
    case 0x6DE:
    case 0x6DF:
    case 0x6E0:
    case 0x6E1:
      { mdl_type03_move(P(t), P(v1)); return; }
    case 0x6D3:
      if ( !t->at<u8>(24) )
        t->at<f32>(76) = 0.01f;
      { mdl_type03_move(P(t), P(v1)); return; }
    case 0x6D6:
      if ( !t->at<u8>(24) )
        t->at<f32>(76) = 0.03f;
      { mdl_type03_move(P(t), P(v1)); return; }
    case 0x6D7:
    case 0x6D9:
      if ( !t->at<u8>(24) )
        t->at<f32>(76) = 0.02f;
      { mdl_type03_move(P(t), P(v1)); return; }
    case 0x6D8:
      if ( !t->at<u8>(24) )
        t->at<f32>(76) = 0.04f;
      { mdl_type03_move(P(t), P(v1)); return; }
    case 0x6DC:
      if ( t->at<u8>(24) )
      {
        t->at<f32>(256) = t->at<f32>(256) + 52.0f;
      }
      else
      {
        v9 = -0.005f;
        t->at<u16>(42) |= 2u;
        t->at<f32>(76) = v9;
      }
      goto LABEL_48;
    case 0x6DD:
      if ( t->at<u8>(24) )
        t->at<f32>(256) = t->at<f32>(256) + -52.0f;
      else
        t->at<u16>(42) |= 2u;
LABEL_48:
      unit_matrix(P(&t->at<u8>(136)));
      rot_y_matrix( (s32)((f32)(65536.0f * (f32)(t->at<f32>(256) / 100.0f)) / 360.0), P(&t->at<u8>(136)));
      mul_matrix(P(t->at<u32>(184)), P(&t->at<u8>(136)), P(&t->at<u8>(136)));
      { mdl_type03_move(P(t), P(v1)); return; }
    case 0x6E2:
      { mdl_type00_move(P(t), P(v1)); return; }
    case 0x6E3:
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 1.0f;
        t->at<u32>(480) = -1;
        t->at<u32>(476) = 255;
        t->at<u32>(472) = 255;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 20;
      }
      goto LABEL_63;
    case 0x6E4:
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 1.0f;
        t->at<u32>(480) = -13434881;
        t->at<u32>(476) = 255;
        t->at<u32>(472) = 255;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 20;
      }
      goto LABEL_63;
    case 0x6E5:
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 1.0f;
        t->at<u32>(480) = -16776961;
        t->at<u32>(476) = 255;
        t->at<u32>(472) = 255;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 20;
      }
      goto LABEL_63;
    case 0x6E6:
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 1.0f;
        t->at<u32>(480) = -13487361;
        t->at<u32>(476) = 255;
        t->at<u32>(472) = 255;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 20;
      }
LABEL_63:
      result = sp3d_type01_move(P(t), P(v1));
      break;
    default:
      return;
  }
  return;
}

// 80193BA4 effect234_move__FP7task_st
void effect234_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    s32* v4 = nullptr;
    f64 v5 = 0;
    f64 v6 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x8039B738))), P(&t->at<u8>(260)));
      t->at<u32>(332) = 0;
      t->at<u32>(32) = 0;
      t->at<u32>(36) = 0;
      t->at<u8>(25) = 0;
      t->at<u32>(332) = 0;
      ++t->at<u8>(24);
    }
    ++t->at<u32>(32);
    do
    {
      v3 = t->at<u32>(36);
      if ( v3 > 130 )
        return kill_task(P(t));
      if ( t->at<u32>(332) == 1 )
        t->at<u32>(36) = P(v3 + 1);
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( !t->at<u16>(282) )
        {
          v6 = t->at<s16>(278) ^ 0x80000000;
          v5 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(274))), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), P(&t->at<u8>(332)), P(&t->at<u8>(44)), P(t));
        }
        t->at<u16>(270) = -1;
      }
    }
    while ( t->at<u16>(264) );
    if ( t->at<s32>(32) > 250 )
    {
      result = t->at<u32>(196);
      if ( mem<u32>(result) == 1 )
        t->at<u32>(332) = 1;
    }
    v4 = P(t->at<u32>(196));
    if ( mem<s32>(v4) == 1 && t->at<u8>(25) == 1 )
    {
      make_eparts( 1745, 0.0f, -1000.0f, 0.0f, t->at<f32>(56), P(t->at<u32>(184)), P(v4), P(t->at<u32>(200)), P(t));
      ++t->at<u8>(25);
    }
  }
  return;
}

// 80193D8C eparts1217_move__FP7task_st
void eparts1217_move(task_st* t) {
    s32 result = 0;
    u8* v3 = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;
    f64 v6 = 0;

  t->at<u16>(42) &= ~0x80u;
  if ( g_dispMode >= 2 )
    t->at<u16>(42) |= 0x80u;
  if ( !t->at<u8>(25) )
  {
    t->at<u32>(192) = P(set_efc_loop(0, 0x80000000));
    ++t->at<u8>(25);
  }
  result = t->at<u32>(196);
  v3 = P((u8*)(gc<u8>(0x8039D608)));
  v4 = mem<u32>(result);
  if ( mem<u32>(result) == 3 )
  {
    result = t->at<s16>(210);
    t->at<u16>(210) = P(result + 3);
    if ( t->at<s16>(210) > 100 )
      t->at<u16>(210) = 100;
  }
  else if ( mem<s32>(result) >= 3 )
  {
    if ( v4 == 16 )
    {
      result = (s32)(gc<u8>(0x803A0000));
      v3 = P((u8*)(gc<u8>(0x8039D680)));
    }
  }
  else if ( v4 == 1 )
  {
    t->at<u16>(210) = 0;
  }
  else
  {
    if ( v4 >= 1 )
      return kill_task(P(t));
    if ( v4 >= 0 )
      return;
  }
  v5 = t->at<s16>(40);
  if ( v5 == 1769 )
  {
    if ( !t->at<u8>(24) )
      t->at<f32>(76) = -0.05f;
    { mdl_type00_move(P(t), P(v3)); return; }
  }
  if ( v5 >= 1769 )
  {
    if ( v5 == 1772 )
    {
      if ( !t->at<u8>(24) )
      {
        v6 = 1.5f;
        t->at<f32>(76) = -0.07f;
        t->at<f32>(60) = v6;
      }
    }
    else
    {
      if ( v5 >= 1772 )
        return;
      if ( !t->at<u8>(24) )
        t->at<f32>(60) = 1.5f;
    }
    { mdl_type00_move(P(t), P(v3)); return; }
  }
  if ( v5 >= 1767 )
    { mdl_type00_move(P(t), P(v3)); return; }
  return;
}

// 80193F30 effect235_move__FP7task_st
void effect235_move(task_st* t) {
    alignas(8) u8 frame_[80] = {};  // original stack layout
    f32 (&v13)[4] = *reinterpret_cast<f32 (*)[4]>(frame_ + 8);
    f64& v14 = *reinterpret_cast<f64*>(frame_ + 24);
    f64& v15 = *reinterpret_cast<f64*>(frame_ + 32);
    s64& v16 = *reinterpret_cast<s64*>(frame_ + 40);
    f64& v17 = *reinterpret_cast<f64*>(frame_ + 48);
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    f64 v9 = 0;
    s32* v10 = nullptr;
    u8* v11 = nullptr;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = mem<u32>(a1 + 200);
  if ( !g_pauseCount )
  {
    v3 = (s8)mem<u8>(a1 + 24);
    if ( v3 == 10 )
    {
      return kill_task(P(a1));
    }
    else
    {
      if ( v3 < 10 && !mem<u8>(a1 + 24) )
      {
        v4 = mem<s16>(a1 + 40);
        if ( v4 == 237 )
        {
          set_seq3(P((gc<u8>(0x8039D198))), P(a1 + 216));
          t->at<u16>(206) = 2;
        }
        else if ( v4 >= 237 )
        {
          if ( v4 == 400 )
          {
            set_seq3(P((gc<u8>(0x8039D138))), P(a1 + 216));
            t->at<u16>(206) = 4;
          }
          else if ( v4 == 399 )
          {
            set_seq3(P((gc<u8>(0x8039D138))), P(a1 + 216));
            t->at<u16>(206) = 3;
          }
        }
        else if ( v4 == 235 )
        {
          set_seq3(P((gc<u8>(0x8039D138))), P(a1 + 216));
          t->at<u16>(206) = 0;
        }
        else if ( v4 >= 235 )
        {
          set_seq3(P((gc<u8>(0x8039D138))), P(a1 + 216));
          t->at<u16>(206) = 1;
        }
        t->at<u32>(304) = P(mem<s16>((u32)((gc<u8>(0x8039D6F8))) + 2 * (10 * t->at<s16>(206))));
        t->at<u32>(308) = P(mem<s16>((u32)((gc<u8>(0x8039D6F8))) + 2 * (10 * t->at<s16>(206) + 1)));
        t->at<u32>(312) = P(mem<s16>((u32)((gc<u8>(0x8039D6F8))) + 2 * (10 * t->at<s16>(206) + 2)));
        t->at<u32>(288) = P(t->at<u32>(200));
        ++t->at<u8>(24);
      }
      mul_matrix( P(t->at<u32>(184)), P((u8*)(mem<u32>(v2 + 48) + 48 * t->at<u32>(304) + 792)), P(&t->at<u8>(136)));
      mul_matrix( P(&t->at<u8>(136)), P((u8*)(mem<u32>(v2 + 4 * t->at<u32>(308) + 52) + 48 * t->at<u32>(312) + 792)), P(&t->at<u8>(136)));
      if ( t->at<u16>(206) != 2 )
      {
        mul_matrix( P(t->at<u32>(184)), P((u8*)(mem<u32>(v2 + 48) + 48 * t->at<u32>(304) + 3864)), P(&t->at<u8>(88)));
        rot_trans_vect( P((u8*)(gc<u8>(0x8039D6F8)) + 20 * t->at<s16>(206) + 8), P((u8*)v13), P(&t->at<u8>(88)));
        trans_matrix2(v13[0], v13[1], v13[2], P(&t->at<u8>(136)));
      }
      a1 = P(t->at<u32>(196));
      v5 = mem<u32>(a1);
      if ( mem<u32>(a1) != 1 )
      {
        if ( mem<s32>(a1) >= 1 )
        {
          if ( v5 < 3 )
          {
            t->at<u8>(24) = 10;
            return;
          }
        }
        else if ( v5 >= 0 )
        {
          return;
        }
      }
      do
      {
        do_seq3(P(&t->at<u8>(216)));
        a1 = P((u32)t->at<s16>(226));
        if ( (s16)a1 >= 0 )
        {
          if ( !t->at<u16>(238) )
          {
            v6 = t->at<s16>(228);
            v7 = t->at<s16>(230);
            v17 = t->at<s16>(234) ^ 0x80000000;
            v8 = t->at<s16>(232);
            v14 = v6 ^ 0x80000000;
            v9 = t->at<f32>(56);
            v15 = v7 ^ 0x80000000;
            v10 = P(t->at<u32>(196));
            v11 = P(t->at<u32>(200));
            v16 = (u32)(v8 ^ 0x80000000);
            make_eparts( (s16)a1, (f32)((f64)(s32)(((u32)(s64)(v14)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v15)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v16)) ^ 0x80000000)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000)) / 100.0f) * (f32)v9), P(&t->at<u8>(136)), P(v10), P(v11), P(t));
          }
          t->at<u16>(226) = -1;
        }
      }
      while ( t->at<u16>(220) );
    }
  }
  return;
}

// 80194258 eparts1237_move__FP7task_st
void eparts1237_move(task_st* t) {
    u8* v1 = nullptr;

  v1 = P(&t->at<u8>(332));
  if ( !t->at<u8>(24) )
  {
    t->at<u8>(25) = P(mem<u32>(t->at<u32>(200)));
    if ( (s8)t->at<u8>(25) <= 4 )
    {
      t->at<u8>(26) = 1;
      mem<u16>(v1) = mem<s16>(gc<u8>(0x8039E058));
      t->at<u16>(334) = P(mem<s16>(gc<u8>(0x8039E05A)));
      t->at<u32>(336) = P(mem<s32>(gc<u8>(0x8039E05C)));
      t->at<u32>(340) = P(mem<u32>(gc<u8>(0x8039E060)));
      t->at<u32>(344) = P(mem<u32>(gc<u8>(0x8039E064)));
      t->at<u32>(348) = P(mem<u32>(gc<u8>(0x8039E068)));
      t->at<u16>(334) = 704;
    }
    else
    {
      t->at<u8>(26) = 0;
      mem<u16>(v1) = mem<s16>(gc<u8>(0x8039E058));
      t->at<u16>(334) = P(mem<s16>(gc<u8>(0x8039E05A)));
      t->at<u32>(336) = P(mem<s32>(gc<u8>(0x8039E05C)));
      t->at<u32>(340) = P(mem<u32>(gc<u8>(0x8039E060)));
      t->at<u32>(344) = P(mem<u32>(gc<u8>(0x8039E064)));
      t->at<u32>(348) = P(mem<u32>(gc<u8>(0x8039E068)));
      t->at<u16>(334) = 703;
    }
    t->at<f32>(72) = 0.01f;
  }
  { mdl_type03_move(P(t), P(v1)); return; }
}

// 80194340 eparts1223_move__FP7task_st
void eparts1223_move(task_st* t) {
    s32 v1 = 0;
    f64 v2 = 0;

  if ( !t->at<u8>(24) )
    t->at<u8>(25) = P(mem<u16>(t->at<u32>(12) + 280));
  v1 = t->at<s16>(40);
  if ( v1 == 1782 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 0.8f;
      t->at<u32>(480) = 255;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = -7586561;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { mdl_type04_move(P(t), P((gc<u8>(0x8039DF40)))); return; }
  }
  else if ( v1 >= 1782 )
  {
    if ( v1 < 1787 )
    {
      if ( v1 >= 1785 )
      {
        if ( !t->at<u8>(24) )
        {
          v2 = 0.0f;
          t->at<f32>(488) = 0.0f;
          t->at<f32>(484) = v2;
          t->at<f32>(480) = v2;
          t->at<f32>(476) = v2;
          t->at<f32>(472) = v2;
          t->at<f32>(468) = v2;
        }
        { sp3d_type03_move(P(t), P((gc<u8>(0x8039DF40)))); return; }
      }
      else
      {
        if ( !t->at<u8>(24) )
        {
          t->at<f32>(488) = 0.8f;
          t->at<u32>(480) = -1281;
          t->at<u32>(476) = -7586561;
          t->at<u32>(472) = -7586561;
          t->at<u32>(468) = 255;
          t->at<u32>(484) = 20;
        }
        { sp3d_type01_move(P(t), P((gc<u8>(0x8039DF40)))); return; }
      }
    }
  }
  else if ( v1 >= 1773 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(72) = 0.01f;
      t->at<u32>(84) = P(3 * (t->at<s16>(40) - 1773) + 80);
    }
    { mdl_type00_move(P(t), P((gc<u8>(0x8039DF40)))); return; }
  }
  return;
}

// 801944A4 effect238_move__FP7task_st
void effect238_move(task_st* t) {
    alignas(8) u8 frame_[96] = {};  // original stack layout
    f32 (&v23)[4] = *reinterpret_cast<f32 (*)[4]>(frame_ + 8);
    f64& v24 = *reinterpret_cast<f64*>(frame_ + 24);
    s64& v25 = *reinterpret_cast<s64*>(frame_ + 32);
    s64& v26 = *reinterpret_cast<s64*>(frame_ + 40);
    f64& v27 = *reinterpret_cast<f64*>(frame_ + 48);
    s32 result = 0;
    f32* v5 = nullptr;
    s32 v6 = 0;
    f64 v7 = 0;
    s32 v8 = 0;
    f64 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    f64 v18 = 0;
    u8* v19 = nullptr;
    u8* v20 = nullptr;

  v5 = P(t->at<u32>(200));
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x8039D760))), P(&t->at<u8>(260)));
      unit_matrix(P(&t->at<u8>(88)));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
      t->at<u32>(32) = 0;
      t->at<u8>(28) = 0;
      ++t->at<u8>(24);
      t->at<u8>(27) = 2;
    }
    ++t->at<u32>(32);
    ++t->at<u8>(28);
    v6 = t->at<u32>(32);
    if ( v6 > 30 && v6 < 70 && (s8)t->at<u8>(28) > 3 && v5 )
    {
      t->at<u32>(332) = P(game_rand() % 10);
      t->at<u8>(28) = 0;
      v24 = rnd(3500) ^ 0x80000000;
      v7 = (f32)((f64)(s32)(((u32)(s64)(v24)) ^ 0x80000000));
      v8 = rnd(500);
      v26 = (u32)(t->at<s16>(278) ^ 0x80000000);
      v25 = v8 ^ 0x80000000;
      v9 = mem<f32>(v5);
      make_eparts( 1787, (f32)((f32)v9 + (f32)((f64)(s32)(((u32)(s64)(v25)) ^ 0x80000000))), -5000.0f, v7, (f32)((f32)((f64)(s32)(((u32)(s64)(v26)) ^ 0x80000000)) / 100.0f), P(&t->at<u8>(88)), nullptr, P(&t->at<u8>(332)), P(t));
    }
    v10 = t->at<u32>(32);
    if ( v10 > 19 && v10 < 50 && (t->at<u32>(32) & 1 ^ (t->at<u32>(32) >> 31)) == t->at<u32>(32) >> 31 )
    {
      t->at<u32>(332) = P(game_rand() % 10);
      unit_vector3d(P((u8*)v23));
      rot_trans_vect(P((u8*)v23), P((u8*)v23), P(&t->at<u8>(136)));
      make_particle( 2600, (f32)(v23[0] - 350.0f), -2030.0f, (f32)(80.0f + v23[2]), 1.0f, P(&t->at<u8>(136)), nullptr, nullptr, P(t));
    }
    v11 = t->at<u32>(32);
    if ( v11 > 160 && v11 < 190 && (t->at<u32>(32) & 1 ^ (t->at<u32>(32) >> 31)) == t->at<u32>(32) >> 31 && v5 )
    {
      t->at<u32>(336) = 0;
      v26 = rnd(3500) ^ 0x80000000;
      v12 = (f32)((f64)(s32)(((u32)(s64)(v26)) ^ 0x80000000));
      v25 = rnd(500) ^ 0x80000000;
      make_eparts( 816, (f32)(mem<f32>(v5) + (f32)((f64)(s32)(((u32)(s64)(v25)) ^ 0x80000000))), 1500.0f, v12, 2.0f, nullptr, nullptr, P(&t->at<u8>(336)), P(t));
      v24 = rnd(1000) ^ 0x80000000;
      v13 = (f32)((f32)((f64)(s32)(((u32)(s64)(v24)) ^ 0x80000000)) - 500.0f);
      v27 = rnd(500) ^ 0x80000000;
      make_eparts( 817, (f32)(mem<f32>(v5) + (f32)((f64)(s32)(((u32)(s64)(v27)) ^ 0x80000000))), v13, v12, 2.0f, nullptr, nullptr, P(&t->at<u8>(336)), P(t));
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        v14 = t->at<s16>(282);
        if ( v14 == 32 )
        {
          result = b_set_camera_vibration(result, t->at<u16>(272), t->at<u16>(274));
        }
        else if ( !(u16)v14 )
        {
          v15 = t->at<s16>(272);
          v16 = t->at<s16>(274);
          v24 = t->at<s16>(278) ^ 0x80000000;
          v17 = t->at<s16>(276);
          v26 = v16 ^ 0x80000000;
          v18 = t->at<f32>(56);
          v19 = P(t->at<u32>(184));
          v27 = v15 ^ 0x80000000;
          v20 = P(t->at<u32>(200));
          v25 = (u32)(v17 ^ 0x80000000);
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v27)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v26)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v25)) ^ 0x80000000)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v24)) ^ 0x80000000)) / 100.0f) * (f32)v18), P(v19), nullptr, P(v20), P(t));
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        goto LABEL_27;
    }
    kill_task(P(t));
  }
LABEL_27:
  return;
}

// 80194924 eparts1238_move__FP7task_st
void eparts1238_move(task_st* t) {
    u32* v1 = nullptr;
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    u32* v8 = nullptr;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    u32* v15 = nullptr;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;
    u32* v22 = nullptr;
    s32 v23 = 0;
    s32 v24 = 0;
    s32 v25 = 0;
    s32 v26 = 0;
    s32 v27 = 0;
    s32 v28 = 0;
    u32 a1 = reinterpret_cast<u32>(t);

  switch ( mem<u16>(a1 + 40) )
  {
    case 0x6FC:
    case 0x6FD:
    case 0x701:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = -0.07f;
      { mdl_type00_move(P(a1), P((gc<u8>(0x8039E608)))); return; }
    case 0x6FE:
    case 0x6FF:
    case 0x700:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = -0.1f;
      { mdl_type00_move(P(a1), P((gc<u8>(0x8039E608)))); return; }
    case 0x702:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 1.0f;
        mem<u32>(a1 + 480) = 845479935;
        mem<u32>(a1 + 476) = 255;
        mem<u32>(a1 + 472) = 255;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      goto LABEL_25;
    case 0x703:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 1.0f;
        mem<u32>(a1 + 480) = -1;
        mem<u32>(a1 + 476) = 255;
        mem<u32>(a1 + 472) = 255;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      goto LABEL_25;
    case 0x704:
    case 0x705:
    case 0x709:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 76) = -0.07f;
        v1 = P(mem<u32>(a1 + 184));
        v2 = mem<u32>(v1 + (1));
        mem<u32>(a1 + 136) = P(mem<u32>(v1));
        mem<u32>(a1 + 140) = P(v2);
        v3 = mem<u32>(v1 + (3));
        mem<u32>(a1 + 144) = P(mem<u32>(v1 + (2)));
        mem<u32>(a1 + 148) = P(v3);
        v4 = mem<u32>(v1 + (5));
        mem<u32>(a1 + 152) = P(mem<u32>(v1 + (4)));
        mem<u32>(a1 + 156) = P(v4);
        v5 = mem<u32>(v1 + (7));
        mem<u32>(a1 + 160) = P(mem<u32>(v1 + (6)));
        mem<u32>(a1 + 164) = P(v5);
        v6 = mem<u32>(v1 + (9));
        mem<u32>(a1 + 168) = P(mem<u32>(v1 + (8)));
        mem<u32>(a1 + 172) = P(v6);
        v7 = mem<u32>(v1 + (11));
        mem<u32>(a1 + 176) = P(mem<u32>(v1 + (10)));
        mem<u32>(a1 + 180) = P(v7);
        mem<u16>(a1 + 42) |= 2u;
      }
      { mdl_type00_move(P(a1), P((gc<u8>(0x8039E608)))); return; }
    case 0x706:
    case 0x707:
    case 0x708:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 76) = -0.1f;
        v8 = P(mem<u32>(a1 + 184));
        v9 = mem<u32>(v8 + (1));
        mem<u32>(a1 + 136) = P(mem<u32>(v8));
        mem<u32>(a1 + 140) = P(v9);
        v10 = mem<u32>(v8 + (3));
        mem<u32>(a1 + 144) = P(mem<u32>(v8 + (2)));
        mem<u32>(a1 + 148) = P(v10);
        v11 = mem<u32>(v8 + (5));
        mem<u32>(a1 + 152) = P(mem<u32>(v8 + (4)));
        mem<u32>(a1 + 156) = P(v11);
        v12 = mem<u32>(v8 + (7));
        mem<u32>(a1 + 160) = P(mem<u32>(v8 + (6)));
        mem<u32>(a1 + 164) = P(v12);
        v13 = mem<u32>(v8 + (9));
        mem<u32>(a1 + 168) = P(mem<u32>(v8 + (8)));
        mem<u32>(a1 + 172) = P(v13);
        v14 = mem<u32>(v8 + (11));
        mem<u32>(a1 + 176) = P(mem<u32>(v8 + (10)));
        mem<u32>(a1 + 180) = P(v14);
        mem<u16>(a1 + 42) |= 2u;
      }
      { mdl_type00_move(P(a1), P((gc<u8>(0x8039E608)))); return; }
    case 0x70A:
    case 0x70C:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 1.0f;
        mem<u32>(a1 + 480) = 845479935;
        mem<u32>(a1 + 476) = 255;
        mem<u32>(a1 + 472) = 255;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
        v15 = P(mem<u32>(a1 + 184));
        v16 = mem<u32>(v15 + (1));
        mem<u32>(a1 + 136) = P(mem<u32>(v15));
        mem<u32>(a1 + 140) = P(v16);
        v17 = mem<u32>(v15 + (3));
        mem<u32>(a1 + 144) = P(mem<u32>(v15 + (2)));
        mem<u32>(a1 + 148) = P(v17);
        v18 = mem<u32>(v15 + (5));
        mem<u32>(a1 + 152) = P(mem<u32>(v15 + (4)));
        mem<u32>(a1 + 156) = P(v18);
        v19 = mem<u32>(v15 + (7));
        mem<u32>(a1 + 160) = P(mem<u32>(v15 + (6)));
        mem<u32>(a1 + 164) = P(v19);
        v20 = mem<u32>(v15 + (9));
        mem<u32>(a1 + 168) = P(mem<u32>(v15 + (8)));
        mem<u32>(a1 + 172) = P(v20);
        v21 = mem<u32>(v15 + (11));
        mem<u32>(a1 + 176) = P(mem<u32>(v15 + (10)));
        mem<u32>(a1 + 180) = P(v21);
        mem<u16>(a1 + 42) |= 2u;
      }
      goto LABEL_25;
    case 0x70B:
    case 0x70D:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 1.0f;
        mem<u32>(a1 + 480) = -1;
        mem<u32>(a1 + 476) = 255;
        mem<u32>(a1 + 472) = 255;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
        v22 = P(mem<u32>(a1 + 184));
        v23 = mem<u32>(v22 + (1));
        mem<u32>(a1 + 136) = P(mem<u32>(v22));
        mem<u32>(a1 + 140) = P(v23);
        v24 = mem<u32>(v22 + (3));
        mem<u32>(a1 + 144) = P(mem<u32>(v22 + (2)));
        mem<u32>(a1 + 148) = P(v24);
        v25 = mem<u32>(v22 + (5));
        mem<u32>(a1 + 152) = P(mem<u32>(v22 + (4)));
        mem<u32>(a1 + 156) = P(v25);
        v26 = mem<u32>(v22 + (7));
        mem<u32>(a1 + 160) = P(mem<u32>(v22 + (6)));
        mem<u32>(a1 + 164) = P(v26);
        v27 = mem<u32>(v22 + (9));
        mem<u32>(a1 + 168) = P(mem<u32>(v22 + (8)));
        mem<u32>(a1 + 172) = P(v27);
        v28 = mem<u32>(v22 + (11));
        mem<u32>(a1 + 176) = P(mem<u32>(v22 + (10)));
        mem<u32>(a1 + 180) = P(v28);
        mem<u16>(a1 + 42) |= 2u;
      }
LABEL_25:
      a1 = P((u32)sp3d_type01_move(P(a1), P((gc<u8>(0x8039E608)))));
      break;
    default:
      return;
  }
  return;
}

// 80194CCC effect239_move__FP7task_st
void effect239_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;

  v3 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u32>(184) = P(mem<u32>(v3 + 12));
      set_seq3(P((gc<u8>(0x8039E098))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( !t->at<u16>(282) )
        {
          v6 = t->at<s16>(278) ^ 0x80000000;
          v5 = t->at<s16>(274) ^ 0x80000000;
          v4 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    return kill_task(P(t));
  }
  return;
}

// 80194E18 eparts1256_move__FP7task_st
void eparts1256_move(task_st* t) {
    s32 v1 = 0;

  t->at<u16>(42) |= 2u;
  v1 = t->at<s16>(40);
  if ( v1 == 1810 )
  {
    if ( !t->at<u8>(24) )
      t->at<f32>(76) = -0.06f;
    { mdl_type01_move(P(t), P((gc<u8>(0x8039EED8)))); return; }
  }
  else if ( v1 >= 1810 )
  {
    if ( v1 < 1812 )
    {
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 0.7f;
        t->at<u32>(480) = -923729921;
        t->at<u32>(476) = 1687617535;
        t->at<u32>(472) = 1687617535;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 20;
      }
      { mdl_type04_move(P(t), P((gc<u8>(0x8039EED8)))); return; }
    }
  }
  else if ( v1 >= 1806 )
  {
    { mdl_type03_move(P(t), P((gc<u8>(0x8039EED8)))); return; }
  }
  return;
}

// 80194EE8 effect240_move__FP7task_st
void effect240_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x8039E7B8))), P(&t->at<u8>(260)));
      unit_matrix(P(&t->at<u8>(136)));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(136)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( !t->at<u16>(282) )
        {
          v5 = t->at<s16>(278) ^ 0x80000000;
          v3 = t->at<s16>(272) ^ 0x80000000;
          v4 = t->at<s16>(274) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v3)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(136)), nullptr, P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    return kill_task(P(t));
  }
  return;
}

// 80195044 eparts1262_move__FP7task_st
void eparts1262_move(task_st* t) {
    u32 a1 = reinterpret_cast<u32>(t);
  switch ( mem<u16>(a1 + 40) )
  {
    case 0x714:
    case 0x715:
    case 0x716:
    case 0x717:
    case 0x718:
    case 0x719:
      goto LABEL_17;
    case 0x71A:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 0.9f;
        mem<u32>(a1 + 480) = 255;
        mem<u32>(a1 + 476) = 255;
        mem<u32>(a1 + 472) = -6278401;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      { mdl_type04_move(P(a1), P((gc<u8>(0x8039F4C0)))); return; }
    case 0x71B:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 0.8f;
        mem<u32>(a1 + 480) = -6926081;
        mem<u32>(a1 + 476) = -6926081;
        mem<u32>(a1 + 472) = -6926081;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      { mdl_type04_move(P(a1), P((gc<u8>(0x8039F4C0)))); return; }
    case 0x71C:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 0.2f;
        mem<u32>(a1 + 480) = -1;
        mem<u32>(a1 + 476) = -6926081;
        mem<u32>(a1 + 472) = -6926081;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      goto LABEL_10;
    case 0x71D:
    case 0x71E:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 0.8f;
        mem<u32>(a1 + 480) = -1;
        mem<u32>(a1 + 476) = -6926081;
        mem<u32>(a1 + 472) = -6926081;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
LABEL_10:
      a1 = P((u32)sp3d_type01_move(P(a1), P((gc<u8>(0x8039F4C0)))));
      break;
    case 0x71F:
      a1 = P((u32)sp3d_type03_move(P(a1), P((gc<u8>(0x8039F4C0)))));
      break;
    case 0x720:
      if ( !mem<u8>(a1 + 24) )
        mem<u16>(a1 + 42) |= 2u;
LABEL_17:
      a1 = P((u32)mdl_type00_move(P(a1), P((gc<u8>(0x8039F4C0)))));
      break;
    default:
      return;
  }
  return;
}

// 801951F4 effect241_move__FP7task_st
void effect241_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x8039EF50))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( !t->at<u16>(282) )
        {
          v5 = t->at<s16>(278) ^ 0x80000000;
          v4 = t->at<s16>(274) ^ 0x80000000;
          v3 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v3)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    return kill_task(P(t));
  }
  return;
}

// 80195334 eparts1275_move__FP7task_st
void eparts1275_move(task_st* t) {
    s32 v1 = 0;

  v1 = t->at<s16>(40);
  if ( v1 == 1826 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 0.9f;
      t->at<u32>(480) = 255;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = -16776961;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { mdl_type04_move(P(t), P((gc<u8>(0x8039F788)))); return; }
  }
  else if ( v1 >= 1826 )
  {
    if ( v1 < 1829 )
    {
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 0.8f;
        t->at<u32>(480) = -16776961;
        t->at<u32>(476) = -16776961;
        t->at<u32>(472) = -16776961;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 20;
      }
      { sp3d_type01_move(P(t), P((gc<u8>(0x8039F788)))); return; }
    }
  }
  else if ( v1 >= 1825 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(72) = 0.01f;
      t->at<u32>(84) = 45;
    }
    { mdl_type00_move(P(t), P((gc<u8>(0x8039F788)))); return; }
  }
  return;
}

// 80195430 effect242_move__FP7task_st
void effect242_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x8039F5F8))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( !t->at<u16>(282) )
        {
          v5 = t->at<s16>(278) ^ 0x80000000;
          v4 = t->at<s16>(274) ^ 0x80000000;
          v3 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v3)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    return kill_task(P(t));
  }
  return;
}

// 80195570 eparts1279_move__FP7task_st
void eparts1279_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;

  if ( !t->at<u8>(25) )
  {
    t->at<u32>(192) = P(set_efc_loop(0, 0x80000000));
    ++t->at<u8>(25);
  }
  result = t->at<u32>(196);
  v3 = mem<u32>(result);
  if ( mem<u32>(result) != 1 )
  {
    if ( mem<s32>(result) >= 1 )
    {
      if ( v3 < 3 )
        return kill_task(P(t));
    }
    else if ( v3 >= 0 )
    {
      return;
    }
  }
  v4 = t->at<s16>(40);
  if ( v4 == 1830 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 1.0f;
      t->at<u32>(480) = 855638015;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x8039FE08)))); return; }
  }
  if ( v4 >= 1830 )
  {
    if ( v4 >= 1832 )
      return;
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 1.0f;
      t->at<u32>(480) = 842203135;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x8039FE08)))); return; }
  }
  if ( v4 >= 1829 )
    { mdl_type00_move(P(t), P((gc<u8>(0x8039FE08)))); return; }
  return;
}

// 801956CC effect243_move__FP7task_st
void effect243_move(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = mem<u32>(a1 + 200);
  if ( !g_pauseCount )
  {
    v3 = (s8)mem<u8>(a1 + 24);
    if ( v3 == 10 )
    {
      return kill_task(P(a1));
    }
    else
    {
      if ( v3 < 10 && !mem<u8>(a1 + 24) )
      {
        set_seq3(P((gc<u8>(0x8039F7D8))), P(a1 + 216));
        t->at<u16>(206) = 0;
        t->at<u32>(300) = P(mem<s16>(gc<u8>(0x8039FE44) + 2 * (10 * t->at<s16>(206))));
        t->at<u32>(304) = P(mem<s16>(gc<u8>(0x8039FE44) + 2 * (10 * t->at<s16>(206) + 1)));
        t->at<u32>(308) = P(mem<s16>(gc<u8>(0x8039FE44) + 2 * (10 * t->at<s16>(206) + 2)));
        ++t->at<u8>(24);
      }
      mul_matrix( P(t->at<u32>(184)), P((u8*)(mem<u32>(v2 + 48) + 48 * t->at<u32>(300) + 792)), P(&t->at<u8>(136)));
      mul_matrix( P(&t->at<u8>(136)), P((u8*)(mem<u32>(v2 + 4 * t->at<u32>(304) + 52) + 48 * t->at<u32>(308) + 792)), P(&t->at<u8>(136)));
      mul_matrix( P(t->at<u32>(184)), P((u8*)(mem<u32>(v2 + 48) + 48 * t->at<u32>(300) + 3864)), P(&t->at<u8>(88)));
      rot_trans_vect( P((u8*)(gc<u8>(0x8039FE44) + 2 * (10 * t->at<s16>(206) + 4))), P(&t->at<u8>(288)), P(&t->at<u8>(88)));
      trans_matrix2(t->at<f32>(288), t->at<f32>(292), t->at<f32>(296), P(&t->at<u8>(136)));
      a1 = P(t->at<u32>(196));
      v4 = mem<u32>(a1);
      if ( mem<u32>(a1) != 1 )
      {
        if ( mem<s32>(a1) >= 1 )
        {
          if ( v4 < 3 )
          {
            t->at<u8>(24) = 10;
            return;
          }
        }
        else if ( v4 >= 0 )
        {
          return;
        }
      }
      do
      {
        do_seq3(P(&t->at<u8>(216)));
        a1 = P((u32)t->at<s16>(226));
        if ( (s16)a1 >= 0 )
        {
          if ( !t->at<u16>(238) )
          {
            v8 = t->at<s16>(234) ^ 0x80000000;
            v6 = t->at<s16>(228) ^ 0x80000000;
            v7 = t->at<s16>(230) ^ 0x80000000;
            make_eparts( (s16)a1, (f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(232))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(136)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
          }
          t->at<u16>(226) = -1;
        }
      }
      while ( t->at<u16>(220) );
    }
  }
  return;
}

// 80195944 eparts1282_move__FP7task_st
void eparts1282_move(task_st* t) {
    u32 a1 = reinterpret_cast<u32>(t);
  switch ( mem<u16>(a1 + 40) )
  {
    case 0x728:
    case 0x72D:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = -0.07f;
      { mdl_type01_move(P(a1), P((gc<u8>(0x803A0238)))); return; }
    case 0x729:
    case 0x72E:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = -0.1f;
      { mdl_type01_move(P(a1), P((gc<u8>(0x803A0238)))); return; }
    case 0x72A:
    case 0x72F:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = -0.1f;
      { mdl_type00_move(P(a1), P((gc<u8>(0x803A0238)))); return; }
    case 0x72B:
    case 0x730:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 1.0f;
        mem<u32>(a1 + 480) = -10158081;
        mem<u32>(a1 + 476) = 255;
        mem<u32>(a1 + 472) = 255;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      goto LABEL_16;
    case 0x72C:
    case 0x731:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 1.0f;
        mem<u32>(a1 + 480) = -1;
        mem<u32>(a1 + 476) = 255;
        mem<u32>(a1 + 472) = 255;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
LABEL_16:
      a1 = P((u32)sp3d_type01_move(P(a1), P((gc<u8>(0x803A0238)))));
      break;
    default:
      return;
  }
  return;
}

// 80195A7C effect244_move__FP7task_st
void effect244_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;

  v3 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u32>(184) = P(mem<u32>(v3 + 12));
      set_seq3(P((gc<u8>(0x8039FE58))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( !t->at<u16>(282) )
        {
          v6 = t->at<s16>(278) ^ 0x80000000;
          v5 = t->at<s16>(274) ^ 0x80000000;
          v4 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    return kill_task(P(t));
  }
  return;
}

// 80195BC8 effect245_move__FP7task_st
void effect245_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    f32* v6 = nullptr;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    s32 v15 = 0;
    s32* v16 = nullptr;
    s32 v17 = 0;

  v3 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      v4 = mem<u32>(v3 + 164);
      t->at<u32>(228) = P(v4);
      t->at<u32>(232) = P(v4 + 432);
      v5 = t->at<s16>(40);
      v6 = P(t->at<u32>(228));
      if ( v5 == 519 )
      {
        set_seq3(P((gc<u8>(0x803A03B8))), P(&t->at<u8>(236)));
        mem<f32>(v6 + (4)) = mem<f32>(v3 + 116);
        mem<f32>(v6 + (5)) = mem<f32>(v3 + 120);
        mem<f32>(v6 + (6)) = mem<f32>(v3 + 124);
        mem<f32>(v6 + (22)) = mem<f32>(v3 + 128);
        mem<f32>(v6 + (23)) = mem<f32>(v3 + 132);
        mem<f32>(v6 + (24)) = mem<f32>(v3 + 136);
        mem<f32>(v6 + (40)) = mem<f32>(v3 + 116);
        mem<f32>(v6 + (41)) = mem<f32>(v3 + 120);
        mem<f32>(v6 + (42)) = mem<f32>(v3 + 124);
        mem<f32>(v6 + (58)) = mem<f32>(v3 + 128);
        mem<f32>(v6 + (59)) = mem<f32>(v3 + 132);
        mem<f32>(v6 + (60)) = mem<f32>(v3 + 136);
        mem<f32>(v6 + (76)) = mem<f32>(v3 + 116);
        mem<f32>(v6 + (77)) = mem<f32>(v3 + 120);
        mem<f32>(v6 + (78)) = mem<f32>(v3 + 124);
        mem<f32>(v6 + (94)) = mem<f32>(v3 + 128);
        mem<f32>(v6 + (95)) = mem<f32>(v3 + 132);
        mem<f32>(v6 + (96)) = mem<f32>(v3 + 136);
      }
      else if ( v5 >= 519 )
      {
        if ( v5 < 521 )
        {
          set_seq3(P((gc<u8>(0x803A0448))), P(&t->at<u8>(236)));
          mem<f32>(v6 + (4)) = mem<f32>(v3 + 116);
          mem<f32>(v6 + (5)) = mem<f32>(v3 + 120);
          mem<f32>(v6 + (6)) = mem<f32>(v3 + 124);
          mem<f32>(v6 + (22)) = mem<f32>(v3 + 128);
          mem<f32>(v6 + (23)) = mem<f32>(v3 + 132);
          mem<f32>(v6 + (24)) = mem<f32>(v3 + 136);
          mem<f32>(v6 + (40)) = mem<f32>(v3 + 140);
          mem<f32>(v6 + (41)) = mem<f32>(v3 + 144);
          mem<f32>(v6 + (42)) = mem<f32>(v3 + 148);
          mem<f32>(v6 + (58)) = mem<f32>(v3 + 116);
          mem<f32>(v6 + (59)) = mem<f32>(v3 + 120);
          mem<f32>(v6 + (60)) = mem<f32>(v3 + 124);
          mem<f32>(v6 + (76)) = mem<f32>(v3 + 128);
          mem<f32>(v6 + (77)) = mem<f32>(v3 + 132);
          mem<f32>(v6 + (78)) = mem<f32>(v3 + 136);
          mem<f32>(v6 + (94)) = mem<f32>(v3 + 140);
          mem<f32>(v6 + (95)) = mem<f32>(v3 + 144);
          mem<f32>(v6 + (96)) = mem<f32>(v3 + 148);
        }
      }
      else if ( v5 == 245 )
      {
        set_seq3(P((gc<u8>(0x803A0328))), P(&t->at<u8>(236)));
        mem<f32>(v6 + (4)) = mem<f32>(v3 + 116);
        mem<f32>(v6 + (5)) = mem<f32>(v3 + 120);
        mem<f32>(v6 + (6)) = mem<f32>(v3 + 124);
        mem<f32>(v6 + (22)) = mem<f32>(v3 + 116);
        mem<f32>(v6 + (23)) = mem<f32>(v3 + 120);
        mem<f32>(v6 + (24)) = mem<f32>(v3 + 124);
        mem<f32>(v6 + (40)) = mem<f32>(v3 + 116);
        mem<f32>(v6 + (41)) = mem<f32>(v3 + 120);
        mem<f32>(v6 + (42)) = mem<f32>(v3 + 124);
        mem<f32>(v6 + (58)) = mem<f32>(v3 + 116);
        mem<f32>(v6 + (59)) = mem<f32>(v3 + 120);
        mem<f32>(v6 + (60)) = mem<f32>(v3 + 124);
        mem<f32>(v6 + (76)) = mem<f32>(v3 + 116);
        mem<f32>(v6 + (77)) = mem<f32>(v3 + 120);
        mem<f32>(v6 + (78)) = mem<f32>(v3 + 124);
        mem<f32>(v6 + (94)) = mem<f32>(v3 + 116);
        mem<f32>(v6 + (95)) = mem<f32>(v3 + 120);
        mem<f32>(v6 + (96)) = mem<f32>(v3 + 124);
      }
      t->at<u32>(260) = 0;
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(242) )
    {
      do_seq3(P(&t->at<u8>(236)));
      if ( t->at<s16>(246) >= 0 )
      {
        v7 = t->at<u32>(228);
        mul_matrix(P(t->at<u32>(184)), P((u8*)(mem<u32>(v3 + 48) + 3864)), P(&t->at<u8>(88)));
        rot_trans_vect(P((gc<u8>(0x803A04D8) + 1 * (12 * t->at<s16>(246)))), P(&t->at<u8>(216)), P(&t->at<u8>(88)));
        mem<f32>(v7 + 72 * t->at<s16>(246) + 4) = t->at<f32>(216);
        mem<f32>(v7 + 72 * t->at<s16>(246) + 8) = t->at<f32>(220);
        mem<f32>(v7 + 72 * t->at<s16>(246) + 12) = t->at<f32>(224);
        v8 = t->at<u32>(228);
        mem<u16>(v8 + 72 * t->at<s16>(246)) = 1;
        v9 = game_rand();
        v10 = 0.3f;
        v11 = 0.7f;
        v12 = 2000.0f;
        v13 = 130.0f;
        v14 = 0.35f;
        mem<u16>(v8 + 72 * t->at<s16>(246) + 2) = P(v9 % 360);
        mem<f32>(v8 + 72 * t->at<s16>(246) + 28) = v10;
        mem<f32>(v8 + 72 * t->at<s16>(246) + 32) = v11;
        mem<f32>(v8 + 72 * t->at<s16>(246) + 36) = v12;
        mem<f32>(v8 + 72 * t->at<s16>(246) + 40) = v12;
        mem<f32>(v8 + 72 * t->at<s16>(246) + 44) = v13;
        mem<f32>(v8 + 72 * t->at<s16>(246) + 48) = v14;
        mem<u16>(v8 + 72 * t->at<s16>(246) + 52) = 1;
        mem<u16>(v8 + 72 * t->at<s16>(246) + 54) = 70;
        { u64 id_ = name2id("mdms_02e"); v15 = (u32)(id_ >> 32); v17 = (u32)id_; }
        v16 = P((s32*)(v8 + 72 * t->at<s16>(246) + 56));
        mem<s32>(v16 + (1)) = P(v17);
        mem<s32>(v16) = P(v15);
        mem<u32>(v8 + 72 * t->at<s16>(246) + 64) = -1;
        mem<u32>(v8 + 72 * t->at<s16>(246) + 68) = P(t->at<u32>(232) + t->at<u32>(260));
        result = t->at<u32>(260) + make_beam00(P((u8*)(v8 + 72 * t->at<s16>(246))), P(t));
        t->at<u32>(260) = P(result);
        t->at<u16>(246) = -1;
      }
      if ( !t->at<u16>(240) )
        return;
    }
    return kill_task(P(t));
  }
  return;
}

// 80196074 eparts1294_move__FP7task_st
void eparts1294_move(task_st* t) {
    u8* v2 = nullptr;
    u8* v3 = nullptr;
    s32 result = 0;
    s32 v5 = 0;

  v2 = P(&t->at<u8>(332));
  t->at<u16>(496) = P(get_set_no(P((gc<u8>(0x803A0590))), t->at<u16>(40)));
  v3 = P((gc<u8>(0x803A0590) + 1 * (20 * t->at<s16>(496))));
  mem<u16>(v2) = mem<u16>(v3);
  at<u16>(v2, 2) = P(at<u16>(v3, 2));
  at<u32>(v2, 4) = P(at<u32>(v3, 4));
  at<u32>(v2, 8) = P(at<u32>(v3, 8));
  at<u32>(v2, 12) = P(at<u32>(v3, 12));
  at<u32>(v2, 16) = P(at<u32>(v3, 16));
  t->at<u16>(496) = P(get_set_no(P(v2), t->at<u16>(40)));
  t->at<u16>(42) &= ~0x80u;
  if ( g_dispMode >= 2 )
    t->at<u16>(42) |= 0x80u;
  if ( !t->at<u8>(25) )
  {
    t->at<u32>(192) = P(set_efc_loop(0, 0x80000000));
    ++t->at<u8>(25);
  }
  result = t->at<u32>(196);
  v5 = mem<u32>(result);
  if ( mem<u32>(result) == 2 )
    return kill_task(P(t));
  if ( mem<s32>(result) < 2 )
  {
    if ( !v5 )
      return;
    goto LABEL_15;
  }
  if ( v5 == 17 )
    return kill_task(P(t));
  if ( v5 == 16 )
    at<u16>(v2, 2) = 712;
LABEL_15:
  if ( t->at<u16>(40) == 1844 )
    { mdl_type00_move(P(t), P(v2)); return; }
  return;
}

// 801961E0 effect247_move__FP7task_st
void effect247_move(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = mem<u32>(a1 + 200);
  if ( g_pauseCount )
    return;
  v3 = (s8)mem<u8>(a1 + 24);
  if ( v3 == 10 )
    return kill_task(P(a1));
  if ( v3 < 10 && !mem<u8>(a1 + 24) )
  {
    set_seq3(P((gc<u8>(0x803A0520))), P(a1 + 216));
    t->at<u16>(206) = 0;
    t->at<u32>(300) = P(mem<s16>(gc<u8>(0x803A05A4) + 2 * (10 * t->at<s16>(206))));
    t->at<u32>(304) = P(mem<s16>(gc<u8>(0x803A05A4) + 2 * (10 * t->at<s16>(206) + 1)));
    t->at<u32>(308) = P(mem<s16>(gc<u8>(0x803A05A4) + 2 * (10 * t->at<s16>(206) + 2)));
    ++t->at<u8>(24);
  }
  mul_matrix( P(t->at<u32>(184)), P((u8*)(mem<u32>(v2 + 48) + 48 * t->at<u32>(300) + 792)), P(&t->at<u8>(136)));
  mul_matrix( P(&t->at<u8>(136)), P((u8*)(mem<u32>(v2 + 4 * t->at<u32>(304) + 52) + 48 * t->at<u32>(308) + 792)), P(&t->at<u8>(136)));
  mul_matrix( P(t->at<u32>(184)), P((u8*)(mem<u32>(v2 + 48) + 48 * t->at<u32>(300) + 3864)), P(&t->at<u8>(88)));
  rot_trans_vect( P((u8*)(gc<u8>(0x803A05A4) + 2 * (10 * t->at<s16>(206) + 4))), P(&t->at<u8>(288)), P(&t->at<u8>(88)));
  trans_matrix2(t->at<f32>(288), t->at<f32>(292), t->at<f32>(296), P(&t->at<u8>(136)));
  a1 = P(t->at<u32>(196));
  v4 = mem<u32>(a1);
  if ( mem<u32>(a1) == 2 )
    goto LABEL_12;
  if ( mem<s32>(a1) < 2 )
  {
    if ( !v4 )
      return;
    goto LABEL_13;
  }
  if ( v4 == 17 )
  {
LABEL_12:
    t->at<u8>(24) = 10;
    return;
  }
  do
  {
LABEL_13:
    do_seq3(P(&t->at<u8>(216)));
    a1 = P((u32)t->at<s16>(226));
    if ( (s16)a1 >= 0 )
    {
      if ( !t->at<u16>(238) )
      {
        v8 = t->at<s16>(234) ^ 0x80000000;
        v6 = t->at<s16>(228) ^ 0x80000000;
        v7 = t->at<s16>(230) ^ 0x80000000;
        make_eparts( (s16)a1, (f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(232))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(136)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
      }
      t->at<u16>(226) = -1;
    }
  }
  while ( t->at<u16>(220) );
  return;
}

// 80196458 eparts1298_move__FP7task_st
void eparts1298_move(task_st* t) {
    u8* v2 = nullptr;
    u8* v3 = nullptr;

  v2 = P(&t->at<u8>(332));
  if ( t->at<u8>(24) )
  {
    do_seq(P(&t->at<u8>(260)));
    if ( t->at<u16>(266) )
      return kill_task(P(t));
  }
  else
  {
    t->at<f32>(60) = 18.0f;
    t->at<u16>(496) = P(get_set_no(P((gc<u8>(0x803A0828))), t->at<u16>(40)));
    v3 = P((gc<u8>(0x803A0828) + 1 * (20 * t->at<s16>(496))));
    mem<u16>(v2) = mem<u16>(v3);
    at<u16>(v2, 2) = P(at<u16>(v3, 2));
    at<u32>(v2, 4) = P(at<u32>(v3, 4));
    at<u32>(v2, 8) = P(at<u32>(v3, 8));
    at<u32>(v2, 12) = P(at<u32>(v3, 12));
    at<u32>(v2, 16) = P(at<u32>(v3, 16));
    t->at<u16>(42) |= 4u;
    set_seq(P(mem<u32>(reinterpret_cast<u8*>(v2) + 8)), P(&t->at<u8>(260)));
    t->at<u16>(244) = P((s16)game_rand() % 3600);
  }
  t->at<u16>(276) = P(t->at<u16>(244));
  { sp3d_type00_move(P(t), P((gc<u8>(0x803A0828)))); return; }
}

// 80196578 effect248_move__FP7task_st
void effect248_move(task_st* t) {
    s32 result = 0;
    s32 v7 = 0;
    s32 v9 = 0;
    f64 v10 = 0;
    s32 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    f64 v16 = 0;
    f64 v17 = 0;
    f64 v22 = 0;
    f64 v23 = 0;
    f64 v24 = 0;
    f64 v25 = 0;
    f64 v26 = 0;
    f64 v27 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803A05B8))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        v7 = t->at<s16>(282);
        if ( v7 == 32 )
        {
          result = b_set_camera_vibration(result, t->at<u16>(272), t->at<u16>(274));
        }
        else if ( (u16)v7 )
        {
          if ( v7 == 1 )
          {
            v9 = 0;
            v10 = 100.0f;
            v11 = 0;
            while ( v9 < t->at<s16>(280) )
            {
              v26 = (4300 - v11) ^ 0x80000000;
              v12 = frnd2(100.0f, 1);
              v13 = (f32)((f32)((f64)(s32)(((u32)(s64)(v26)) ^ 0x80000000)) + (f32)v12);
              v14 = frnd2(100.0f, 1);
              v23 = t->at<s16>(278) ^ 0x80000000;
              make_eparts( t->at<u16>(270), (f32)((f32)((f64)(s32)(t->at<s16>(272))) + (f32)v14), (f32)((f64)(s32)(t->at<s16>(274))), v13, (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v23)) ^ 0x80000000)) / (f32)v10) * t->at<f32>(56)), nullptr, nullptr, nullptr, P(t));
              v15 = frnd2(100.0f, 1);
              v16 = (f32)((f32)-(f32)((f64)(s32)(((u32)(s64)(v26)) ^ 0x80000000)) + (f32)v15);
              v17 = frnd2(100.0f, 1);
              v27 = t->at<s16>(278) ^ 0x80000000;
              make_eparts( t->at<u16>(270), (f32)((f32)((f64)(s32)(t->at<s16>(272))) + (f32)v17), (f32)((f64)(s32)(t->at<s16>(274))), v16, (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v27)) ^ 0x80000000)) / (f32)v10) * t->at<f32>(56)), nullptr, nullptr, nullptr, P(t));
              v11 += 1000;
              ++v9;
            }
          }
        }
        else
        {
          v25 = t->at<s16>(278) ^ 0x80000000;
          v24 = t->at<s16>(274) ^ 0x80000000;
          v22 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v22)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v24)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v25)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        goto LABEL_17;
    }
    kill_task(P(t));
  }
LABEL_17:
  return;
}

// 8019689C eparts1297_move__FP7task_st
void eparts1297_move(task_st* t) {
    s32 result = 0;
    s32 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    u32 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    u32* v11 = nullptr;
    f64 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    u32 v15 = 0;
    f64 v16 = 0;
    s32 v17 = 0;
    u32 v18 = 0;
    f64 v20 = 0;
    s32 v21 = 0;
    f64 v22 = 0;
    f64 v23 = 0;
    f64 v24 = 0;
    f64 v25 = 0;
    f64 v26 = 0;
    f64 v27 = 0;
    f64 v28 = 0;

  result = (s32)&g_frameCount;
  if ( g_pauseCount )
    goto LABEL_15;
  v4 = (s8)t->at<u8>(24);
  if ( v4 == 1 )
  {
    t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803A0920))), t->at<u16>(40)));
    set_seq3(P(mem<u32>((u32)((gc<u8>(0x803A0920))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
    t->at<f32>(228) = t->at<f32>(44);
    t->at<f32>(232) = t->at<f32>(48);
    t->at<f32>(236) = t->at<f32>(52);
    v8 = (s32)((u64)(1374389535LL * (game_rand() % 90)) >> 32) >> 5;
    v22 = (v8 + (v8 >> 31)) ^ 0x80000000;
    t->at<f32>(256) = 1.0f + (f32)((f64)(s32)(((u32)(s64)(v22)) ^ 0x80000000));
    t->at<u32>(332) = 0;
    ++t->at<u8>(24);
    goto LABEL_15;
  }
  if ( v4 < 1 )
  {
    if ( v4 >= 0 )
    {
      v21 = (s32)(((f64)(s32)(((game_rand() % 360) << 16))) / 360.0);
      v5 = get_cos(v21);
      t->at<f32>(216) = 40.0f * (f32)v5;
      v6 = get_sin(v21);
      v7 = 15.0f;
      t->at<f32>(224) = 40.0f * (f32)v6;
      t->at<f32>(252) = v7;
      t->at<u32>(32) = 0;
      ++t->at<u8>(24);
    }
    goto LABEL_15;
  }
  if ( v4 >= 3 )
  {
LABEL_15:
    if ( t->at<u8>(24) )
    {
      v23 = t->at<s16>(272) ^ 0x80000000;
      v14 = (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v23)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56));
      v15 = set_rgba(mem<s32>(gc<u8>(0x803A0924) + 4 * (5 * t->at<s16>(496))), t->at<u16>(276));
      v20 = (t->at<s16>(242) << 16) ^ 0x80000000;
      disp_sprite3d2( t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 0, (s32)(((f64)(s32)(((u32)(s64)(v20)) ^ 0x80000000)) / 360.0), static_cast<u16>(t->at<u32>(332)) + mem<u16>((u32)((gc<u8>(0x803A0922))) + 2 * (10 * t->at<s16>(496))), t->at<u16>(270), v14, v14, v15);
      v16 = t->at<f32>(56);
      v17 = t->at<u32>(348);
      v18 = set_rgba(mem<s32>(gc<u8>(0x803A0924) + 4 * (5 * t->at<s16>(496))), t->at<u16>(278));
      v24 = (t->at<s16>(244) << 16) ^ 0x80000000;
      v26 = t->at<s16>(272) ^ 0x80000000;
      v28 = t->at<s16>(274) ^ 0x80000000;
      v25 = v17 ^ 0x80000000;
      v27 = v17 ^ 0x80000000;
      disp_sprite3d2( t->at<f32>(228), t->at<f32>(232), t->at<f32>(236), 0, (s32)(((f64)(s32)(((u32)(s64)(v24)) ^ 0x80000000)) / 360.0), P(t->at<u32>(336) + mem<u16>((u32)((gc<u8>(0x803A0922))) + 2 * (10 * t->at<s16>(496)))), t->at<u16>(270), (f32)((f32)((f64)(s32)(((u32)(s64)(v25)) ^ 0x80000000)) * (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v26)) ^ 0x80000000)) / 100.0f) * (f32)v16)), (f32)((f32)((f64)(s32)(((u32)(s64)(v27)) ^ 0x80000000)) * (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v28)) ^ 0x80000000)) / 100.0f) * (f32)v16)), v18);
    }
    goto LABEL_17;
  }
  v9 = 0.5f;
  t->at<u32>(32) = 0;
  v10 = 1.01f;
  t->at<f32>(44) = t->at<f32>(44) + t->at<f32>(216);
  t->at<f32>(52) = t->at<f32>(52) + t->at<f32>(224);
  t->at<f32>(228) = ppc_fmadds((f32)v9, t->at<f32>(216), t->at<f32>(228));
  t->at<f32>(236) = ppc_fmadds((f32)v9, t->at<f32>(224), t->at<f32>(236));
  t->at<f32>(216) = t->at<f32>(216) / (f32)v10;
  t->at<f32>(224) = t->at<f32>(224) / (f32)v10;
  do_seq2(P(&t->at<u8>(260)));
  if ( !t->at<u16>(266) )
  {
    v12 = 0.3;
    v13 = 7.0f;
    t->at<f32>(48) = t->at<f32>(48) - t->at<f32>(252);
    t->at<f32>(252) = t->at<f32>(252) + v12;
    t->at<f32>(44) = t->at<f32>(44) + (f32)v13;
    goto LABEL_15;
  }
  v11 = P(t->at<u32>(196));
  if ( v11 )
    mem<u32>(v11) = 1;
  kill_task(P(t));
LABEL_17:
  return;
}

// 80196D44 eparts1296_move__FP7task_st
void eparts1296_move(task_st* t) {
    s32 result = 0;
    s32 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    s32 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    s32 v14 = 0;
    f64 v15 = 0;
    f64 v16 = 0;
    f64 v17 = 0;
    f64 v18 = 0;
    s32 v19 = 0;
    f64 v20 = 0;
    f64 v21 = 0;
    f64 v22 = 0;
    f64 v23 = 0;
    s32 v24 = 0;
    f64 v25 = 0;
    f64 v26 = 0;
    f64 v27 = 0;
    f64 v28 = 0;
    u32* v29 = nullptr;
    f64 v30 = 0;
    u32 v31 = 0;
    f64 v32 = 0;
    s32 v33 = 0;
    u32 v34 = 0;
    f64 v36 = 0;
    f64 v37 = 0;
    f64 v38 = 0;
    f64 v39 = 0;
    f64 v40 = 0;
    f64 v41 = 0;
    f64 v42 = 0;
    f64 v43 = 0;
    f64 v44 = 0;

  result = (s32)&g_frameCount;
  if ( g_pauseCount )
    goto LABEL_18;
  v4 = (s8)t->at<u8>(24);
  if ( v4 == 1 )
  {
    t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803A0920))), t->at<u16>(40)));
    set_seq3(P(mem<u32>((u32)((gc<u8>(0x803A0920))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
    t->at<f32>(228) = t->at<f32>(44);
    t->at<f32>(232) = t->at<f32>(48);
    t->at<f32>(236) = t->at<f32>(52);
    t->at<u32>(332) = 0;
    ++t->at<u8>(24);
    goto LABEL_18;
  }
  if ( v4 < 1 )
  {
    if ( v4 >= 0 )
    {
      game_rand();
      v5 = 65536.0f;
      v36 = mem<u32>(t->at<u32>(200)) ^ 0x80000000;
      v6 = 360.0;
      t->at<f32>(256) = (f64)(s32)(((u32)(s64)(v36)) ^ 0x80000000);
      v7 = get_cos((s32)((f32)((f32)v5 * t->at<f32>(256)) / v6));
      v8 = v7;
      v9 = game_rand();
      v10 = 65536.0f;
      v11 = 360.0;
      t->at<f32>(44) = ppc_fmadds((f32)(380.0f + (f32)((f64)(s32)((v9 % 20)))), (f32)v8, t->at<f32>(44));
      v12 = get_sin((s32)((f32)((f32)v10 * t->at<f32>(256)) / v11));
      v13 = v12;
      v14 = game_rand();
      v15 = 65536.0f;
      v16 = 360.0;
      t->at<f32>(52) = ppc_fmadds((f32)(380.0f + (f32)((f64)(s32)((v14 % 20)))), (f32)v13, t->at<f32>(52));
      v17 = get_cos((s32)((f32)((f32)v15 * t->at<f32>(256)) / v16));
      v18 = v17;
      v19 = game_rand();
      v20 = 65536.0f;
      v21 = 360.0;
      t->at<f32>(216) = (f32)((f64)(s32)((v19 % 20 + 15))) * (f32)v18;
      v22 = get_sin((s32)((f32)((f32)v20 * t->at<f32>(256)) / v21));
      v23 = v22;
      v43 = (game_rand() % 20 + 15) ^ 0x80000000;
      t->at<f32>(224) = (f32)((f64)(s32)(((u32)(s64)(v43)) ^ 0x80000000)) * (f32)v23;
      t->at<u32>(32) = 0;
      ++t->at<u8>(24);
    }
    goto LABEL_18;
  }
  if ( v4 >= 3 )
  {
LABEL_18:
    if ( t->at<u8>(24) )
    {
      v44 = t->at<s16>(272) ^ 0x80000000;
      v30 = (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v44)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56));
      v31 = set_rgba(mem<s32>(gc<u8>(0x803A0924) + 4 * (5 * t->at<s16>(496))), t->at<u16>(276));
      v42 = (t->at<s16>(242) << 16) ^ 0x80000000;
      disp_sprite3d2( t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 0, (s32)(((f64)(s32)(((u32)(s64)(v42)) ^ 0x80000000)) / 360.0), static_cast<u16>(t->at<u32>(332)) + mem<u16>((u32)((gc<u8>(0x803A0922))) + 2 * (10 * t->at<s16>(496))), t->at<u16>(270), v30, v30, v31);
      v32 = t->at<f32>(56);
      v33 = t->at<u32>(348);
      v34 = set_rgba(mem<s32>(gc<u8>(0x803A0924) + 4 * (5 * t->at<s16>(496))), t->at<u16>(278));
      v41 = (t->at<s16>(244) << 16) ^ 0x80000000;
      v39 = t->at<s16>(272) ^ 0x80000000;
      v37 = t->at<s16>(274) ^ 0x80000000;
      v40 = v33 ^ 0x80000000;
      v38 = v33 ^ 0x80000000;
      disp_sprite3d2( t->at<f32>(228), t->at<f32>(232), t->at<f32>(236), 0, (s32)(((f64)(s32)(((u32)(s64)(v41)) ^ 0x80000000)) / 360.0), P(t->at<u32>(336) + mem<u16>((u32)((gc<u8>(0x803A0922))) + 2 * (10 * t->at<s16>(496)))), t->at<u16>(270), (f32)((f32)((f64)(s32)(((u32)(s64)(v40)) ^ 0x80000000)) * (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v39)) ^ 0x80000000)) / 100.0f) * (f32)v32)), (f32)((f32)((f64)(s32)(((u32)(s64)(v38)) ^ 0x80000000)) * (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v37)) ^ 0x80000000)) / 100.0f) * (f32)v32)), v34);
    }
    goto LABEL_20;
  }
  v24 = t->at<u32>(32);
  t->at<u32>(32) = P(v24 + 1);
  if ( v24 <= 5 )
  {
    v27 = 5.0f;
    v28 = 1.5f;
    t->at<f32>(44) = t->at<f32>(44) + (f32)(t->at<f32>(216) / 5.0f);
    t->at<f32>(52) = t->at<f32>(52) + (f32)(t->at<f32>(224) / (f32)v27);
    t->at<f32>(228) = t->at<f32>(228) + (f32)((f32)((f32)v28 * t->at<f32>(216)) / (f32)v27);
    t->at<f32>(236) = t->at<f32>(236) + (f32)((f32)((f32)v28 * t->at<f32>(224)) / (f32)v27);
  }
  else
  {
    v25 = 1.5f;
    v26 = 1.02f;
    t->at<f32>(44) = t->at<f32>(44) + t->at<f32>(216);
    t->at<f32>(52) = t->at<f32>(52) + t->at<f32>(224);
    t->at<f32>(228) = ppc_fmadds((f32)v25, t->at<f32>(216), t->at<f32>(228));
    t->at<f32>(236) = ppc_fmadds((f32)v25, t->at<f32>(224), t->at<f32>(236));
    t->at<f32>(216) = t->at<f32>(216) / (f32)v26;
    t->at<f32>(224) = t->at<f32>(224) / (f32)v26;
  }
  do_seq2(P(&t->at<u8>(260)));
  if ( !t->at<u16>(266) )
  {
    t->at<f32>(48) = t->at<f32>(48) - 4.0f;
    goto LABEL_18;
  }
  v29 = P(t->at<u32>(196));
  if ( v29 )
    mem<u32>(v29) = 1;
  kill_task(P(t));
LABEL_20:
  return;
}

// 8019734C effect249_move__FP7task_st
void effect249_move(task_st* t) {
    alignas(8) u8 frame_[104] = {};  // original stack layout
    VECTOR3D (&v7)[8] = *reinterpret_cast<VECTOR3D (*)[8]>(frame_ + 8);
    f32& v8 = *reinterpret_cast<f32*>(frame_ + 16);
    s32 result = 0;
    f32* v3 = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 i = 0;

  v3 = P(t->at<u32>(200));
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803A0840))), P(&t->at<u8>(260)));
      t->at<u32>(32) = 0;
      t->at<u32>(332) = 180;
      ++t->at<u8>(24);
    }
    v4 = ++t->at<u32>(32);
    if ( v4 > 30 && v4 < 70 )
    {
      t->at<u32>(332) += 30;
      unit_vector3d(P(v7));
      rot_trans_vect(P(v7), P(v7), P(t->at<u32>(184)));
      make_eparts( 1846, -1000.0f, 0.0f, v8, t->at<f32>(56), P(t->at<u32>(184)), nullptr, P(&t->at<u8>(332)), P(t));
    }
    v5 = t->at<u32>(32);
    if ( v5 > 172 && v5 < 180 )
    {
      for ( i = 0; i < 5; ++i )
        make_eparts( 1847, mem<f32>(v3), 0.0f, mem<f32>(v3 + (2)), t->at<f32>(56), P(t->at<u32>(184)), nullptr, P(t->at<u32>(200)), P(t));
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( t->at<u16>(282) == 32 )
          result = b_set_camera_vibration(result, t->at<u16>(272), t->at<u16>(274));
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    return kill_task(P(t));
  }
  return;
}

// 801974E8 eparts1299_move__FP7task_st
void eparts1299_move(task_st* t) {
    f64 v1 = 0;
    f64 v2 = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    u32 a1 = reinterpret_cast<u32>(t);

  switch ( mem<u16>(a1 + 40) )
  {
    case 0x739:
    case 0x73A:
      { mdl_type01_move(P(a1), P((gc<u8>(0x803A0DB8)))); return; }
    case 0x73B:
      if ( !mem<u8>(a1 + 24) )
      {
        v1 = 0.0f;
        v2 = -20.0f;
        mem<f32>(a1 + 488) = 0.0f;
        mem<f32>(a1 + 484) = v2;
        mem<f32>(a1 + 480) = v1;
        mem<f32>(a1 + 476) = v1;
        mem<f32>(a1 + 472) = v1;
        mem<f32>(a1 + 468) = v1;
      }
      { mdl_type05_move(P(a1), P((gc<u8>(0x803A0DB8)))); return; }
    case 0x73C:
      if ( !mem<u8>(a1 + 24) )
      {
        v3 = 0.0f;
        v4 = 20.0f;
        mem<f32>(a1 + 488) = 0.0f;
        mem<f32>(a1 + 484) = v4;
        mem<f32>(a1 + 480) = v3;
        mem<f32>(a1 + 476) = v3;
        mem<f32>(a1 + 472) = v3;
        mem<f32>(a1 + 468) = v3;
      }
      { mdl_type05_move(P(a1), P((gc<u8>(0x803A0DB8)))); return; }
    case 0x73D:
      if ( !mem<u8>(a1 + 24) )
      {
        v5 = 0.0f;
        v6 = -10.0f;
        mem<f32>(a1 + 488) = 0.0f;
        mem<f32>(a1 + 484) = v6;
        mem<f32>(a1 + 480) = v5;
        mem<f32>(a1 + 476) = v5;
        mem<f32>(a1 + 472) = v5;
        mem<f32>(a1 + 468) = v5;
      }
      { mdl_type05_move(P(a1), P((gc<u8>(0x803A0DB8)))); return; }
    case 0x73E:
      if ( !mem<u8>(a1 + 24) )
      {
        v7 = 0.0f;
        v8 = 10.0f;
        mem<f32>(a1 + 488) = 0.0f;
        mem<f32>(a1 + 484) = v8;
        mem<f32>(a1 + 480) = v7;
        mem<f32>(a1 + 476) = v7;
        mem<f32>(a1 + 472) = v7;
        mem<f32>(a1 + 468) = v7;
      }
      { mdl_type05_move(P(a1), P((gc<u8>(0x803A0DB8)))); return; }
    case 0x73F:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 0.8f;
        mem<u32>(a1 + 480) = 255;
        mem<u32>(a1 + 476) = 255;
        mem<u32>(a1 + 472) = -90818561;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      { mdl_type04_move(P(a1), P((gc<u8>(0x803A0DB8)))); return; }
    case 0x740:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 0.8f;
        mem<u32>(a1 + 480) = 1687617535;
        mem<u32>(a1 + 476) = 1687617535;
        mem<u32>(a1 + 472) = 1687617535;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      { mdl_type04_move(P(a1), P((gc<u8>(0x803A0DB8)))); return; }
    case 0x741:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 0.8f;
        mem<u32>(a1 + 480) = -84213761;
        mem<u32>(a1 + 476) = 1685650175;
        mem<u32>(a1 + 472) = 1685650175;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      goto LABEL_29;
    case 0x742:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 0.5f;
        mem<u32>(a1 + 480) = 845479935;
        mem<u32>(a1 + 476) = 845479935;
        mem<u32>(a1 + 472) = 845479935;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      goto LABEL_29;
    case 0x743:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 0.8f;
        mem<u32>(a1 + 480) = -1281;
        mem<u32>(a1 + 476) = -7586561;
        mem<u32>(a1 + 472) = -7586561;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
LABEL_29:
      a1 = P((u32)sp3d_type01_move(P(a1), P((gc<u8>(0x803A0DB8)))));
      break;
    default:
      return;
  }
  return;
}

// 8019779C effect250_move__FP7task_st
void effect250_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;

  v3 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803A0948))), P(&t->at<u8>(260)));
      if ( (t->at<u16>(42) & 0x40) == 0 && v3 )
        t->at<f32>(56) = t->at<f32>(56) * mem<f32>(gc<u8>(0x8037C4D4) + 4 * (7 * (s16)get_efc_setpos_no(mem<u16>(v3 + 184)) + 6));
      unit_matrix(P(&t->at<u8>(88)));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( !t->at<u16>(282) )
        {
          v6 = t->at<s16>(278) ^ 0x80000000;
          v4 = t->at<s16>(272) ^ 0x80000000;
          v5 = t->at<s16>(274) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(88)), nullptr, P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    return kill_task(P(t));
  }
  return;
}

// 80197944 eparts1310_move__FP7task_st
void eparts1310_move(task_st* t) {
    s32 v2 = 0;
    s32 result = 0;

  v2 = t->at<s16>(40);
  result = t->at<u32>(200);
  if ( v2 < 1862 && v2 >= 1860 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(42) |= 2u;
      if ( (s16)get_efc_setpos_no(mem<u16>(result + 184)) == 12 )
        t->at<u16>(212) = 2;
    }
    { mdl_type00_move(P(t), P((gc<u8>(0x803A0F90)))); return; }
  }
  return;
}

// 801979CC effect251_move__FP7task_st
void effect251_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803A0EC0))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( !t->at<u16>(282) )
        {
          v5 = t->at<s16>(278) ^ 0x80000000;
          v4 = t->at<s16>(274) ^ 0x80000000;
          v3 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v3)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    return kill_task(P(t));
  }
  return;
}

// 80197B0C eparts1312_move__FP7task_st
void eparts1312_move(task_st* t) {
    u32 a1 = reinterpret_cast<u32>(t);
  if ( !mem<u8>(a1 + 24) )
  {
    switch ( mem<u32>(mem<u32>(a1 + 200)) )
    {
      case 0xFC:
        mem<f32>(a1 + 60) = 1.6f;
        break;
      case 0xFD:
        mem<f32>(a1 + 60) = 1.0f;
        break;
      case 0xFE:
        mem<f32>(a1 + 60) = 1.4f;
        break;
      case 0xFF:
        mem<f32>(a1 + 60) = 1.6f;
        break;
      case 0x100:
        mem<f32>(a1 + 60) = 1.0f;
        break;
      case 0x101:
        mem<f32>(a1 + 60) = 1.0f;
        break;
      case 0x102:
        mem<f32>(a1 + 60) = 1.6f;
        break;
      default:
        break;
    }
  }
  switch ( mem<u16>(a1 + 40) )
  {
    case 0x746:
    case 0x747:
    case 0x748:
    case 0x749:
      { mdl_type02_move(P(a1), P((gc<u8>(0x803A2338)))); return; }
    case 0x74A:
    case 0x74B:
    case 0x74C:
    case 0x74D:
      { mdl_type03_move(P(a1), P((gc<u8>(0x803A2338)))); return; }
    case 0x74E:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 0.8f;
        mem<u32>(a1 + 480) = 255;
        mem<u32>(a1 + 476) = 255;
        mem<u32>(a1 + 472) = -90818561;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      { mdl_type04_move(P(a1), P((gc<u8>(0x803A2338)))); return; }
    case 0x74F:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 0.6f;
        mem<u32>(a1 + 480) = 255;
        mem<u32>(a1 + 476) = -90819841;
        mem<u32>(a1 + 472) = -90819841;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      { mdl_type04_move(P(a1), P((gc<u8>(0x803A2338)))); return; }
    case 0x750:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 0.9f;
        mem<u32>(a1 + 480) = 255;
        mem<u32>(a1 + 476) = 255;
        mem<u32>(a1 + 472) = -331521;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      { mdl_type04_move(P(a1), P((gc<u8>(0x803A2338)))); return; }
    case 0x751:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 0.8f;
        mem<u32>(a1 + 480) = 1687617535;
        mem<u32>(a1 + 476) = 1687617535;
        mem<u32>(a1 + 472) = 1687617535;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      { mdl_type04_move(P(a1), P((gc<u8>(0x803A2338)))); return; }
    case 0x752:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 0.9f;
        mem<u32>(a1 + 480) = 255;
        mem<u32>(a1 + 476) = -84878081;
        mem<u32>(a1 + 472) = -84878081;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      { mdl_type04_move(P(a1), P((gc<u8>(0x803A2338)))); return; }
    case 0x753:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 0.6f;
        mem<u32>(a1 + 480) = -1;
        mem<u32>(a1 + 476) = 1348796415;
        mem<u32>(a1 + 472) = 1348796415;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      goto LABEL_42;
    case 0x754:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 0.8f;
        mem<u32>(a1 + 480) = -1281;
        mem<u32>(a1 + 476) = -7586561;
        mem<u32>(a1 + 472) = -7586561;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      goto LABEL_42;
    case 0x755:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 0.5f;
        mem<u32>(a1 + 480) = -84215041;
        mem<u32>(a1 + 476) = -85564161;
        mem<u32>(a1 + 472) = -85564161;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      goto LABEL_42;
    case 0x756:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 0.4f;
        mem<u32>(a1 + 480) = -84227841;
        mem<u32>(a1 + 476) = -90807041;
        mem<u32>(a1 + 472) = -90807041;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      goto LABEL_42;
    case 0x757:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 0.5f;
        mem<u32>(a1 + 480) = 845479935;
        mem<u32>(a1 + 476) = 845479935;
        mem<u32>(a1 + 472) = 845479935;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
LABEL_42:
      a1 = P((u32)sp3d_type01_move(P(a1), P((gc<u8>(0x803A2338)))));
      break;
    default:
      return;
  }
  return;
}

// 80197EDC effect252_move__FP7task_st
void effect252_move(task_st* t) {
    u32* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  if ( !g_pauseCount )
  {
    if ( !mem<u8>(a1 + 24) )
    {
      switch ( mem<u16>(a1 + 40) )
      {
        case 0xFC:
          set_seq3(P((gc<u8>(0x803A0FB8))), P(a1 + 260));
          break;
        case 0xFD:
          set_seq3(P((gc<u8>(0x803A1108))), P(a1 + 260));
          break;
        case 0xFE:
          set_seq3(P((gc<u8>(0x803A1258))), P(a1 + 260));
          break;
        case 0xFF:
          set_seq3(P((gc<u8>(0x803A13A8))), P(a1 + 260));
          break;
        case 0x100:
          set_seq3(P((gc<u8>(0x803A14F8))), P(a1 + 260));
          break;
        case 0x101:
          set_seq3(P((gc<u8>(0x803A1648))), P(a1 + 260));
          break;
        case 0x102:
          set_seq3(P((gc<u8>(0x803A1798))), P(a1 + 260));
          break;
        default:
          break;
      }
      t->at<u32>(332) = P(t->at<s16>(40));
      v2 = P(t->at<u32>(184));
      v3 = mem<u32>(v2 + (1));
      t->at<u32>(88) = P(mem<u32>(v2));
      t->at<u32>(92) = P(v3);
      v4 = mem<u32>(v2 + (3));
      t->at<u32>(96) = P(mem<u32>(v2 + (2)));
      t->at<u32>(100) = P(v4);
      v5 = mem<u32>(v2 + (5));
      t->at<u32>(104) = P(mem<u32>(v2 + (4)));
      t->at<u32>(108) = P(v5);
      v6 = mem<u32>(v2 + (7));
      t->at<u32>(112) = P(mem<u32>(v2 + (6)));
      t->at<u32>(116) = P(v6);
      v7 = mem<u32>(v2 + (9));
      t->at<u32>(120) = P(mem<u32>(v2 + (8)));
      t->at<u32>(124) = P(v7);
      v8 = mem<u32>(v2 + (11));
      t->at<u32>(128) = P(mem<u32>(v2 + (10)));
      t->at<u32>(132) = P(v8);
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      a1 = P((u32)t->at<s16>(270));
      if ( (s16)a1 >= 0 )
      {
        if ( !t->at<u16>(282) )
        {
          v12 = t->at<s16>(278) ^ 0x80000000;
          v10 = t->at<s16>(272) ^ 0x80000000;
          v11 = t->at<s16>(274) ^ 0x80000000;
          make_eparts( (s16)a1, (f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v11)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v12)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(88)), nullptr, P(&t->at<u8>(332)), P(t));
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    return kill_task(P(t));
  }
  return;
}

// 80198114 eparts1330_move__FP7task_st
void eparts1330_move(task_st* t) {
    s32 v1 = 0;

  v1 = t->at<s16>(40);
  if ( v1 == 1887 )
    goto LABEL_11;
  if ( v1 < 1887 )
  {
    if ( v1 != 1885 )
    {
      if ( v1 >= 1885 )
      {
        if ( !t->at<u8>(24) )
          t->at<f32>(76) = 0.1f;
      }
      else if ( v1 < 1880 )
      {
        return;
      }
      { mdl_type00_move(P(t), P((gc<u8>(0x803A2880)))); return; }
    }
LABEL_11:
    if ( !t->at<u8>(24) )
      t->at<f32>(76) = 0.15f;
    { mdl_type00_move(P(t), P((gc<u8>(0x803A2880)))); return; }
  }
  if ( v1 == 1889 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 1.0f;
      t->at<u32>(480) = -6946561;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x803A2880)))); return; }
  }
  if ( v1 < 1889 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 1.0f;
      t->at<u32>(480) = -65281;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x803A2880)))); return; }
  }
  return;
}

// 8019824C effect259_move__FP7task_st
void effect259_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803A2520))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        v3 = t->at<s16>(282);
        if ( v3 == 32 )
        {
          result = b_set_camera_vibration(result, t->at<u16>(272), t->at<u16>(274));
        }
        else if ( !(u16)v3 )
        {
          v6 = t->at<s16>(278) ^ 0x80000000;
          v5 = t->at<s16>(274) ^ 0x80000000;
          v4 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    return kill_task(P(t));
  }
  return;
}

// 801983A4 eparts1340_move__FP7task_st
void eparts1340_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;

  if ( !t->at<u8>(25) )
  {
    if ( g_dispMode >= 2 )
      t->at<u16>(42) |= 0x80u;
    t->at<u32>(192) = P(set_efc_loop(0, 0x80000000));
    ++t->at<u8>(25);
  }
  result = t->at<u32>(196);
  v3 = mem<u32>(result);
  if ( mem<u32>(result) != 1 )
  {
    if ( mem<s32>(result) >= 1 )
    {
      if ( v3 < 3 )
        return kill_task(P(t));
    }
    else if ( v3 >= 0 )
    {
      return;
    }
  }
  v4 = t->at<s16>(40);
  if ( v4 == 1946 || v4 < 1892 && v4 >= 1890 )
    { mdl_type00_move(P(t), P((gc<u8>(0x803A2AF8)))); return; }
  return;
}

// 80198484 effect260_move__FP7task_st
void effect260_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;

  v3 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount || g_dispMode >= 2 )
  {
    v4 = (s8)t->at<u8>(24);
    if ( v4 == 10 )
    {
      return kill_task(P(t));
    }
    else
    {
      if ( v4 < 10 && !t->at<u8>(24) )
      {
        t->at<u16>(206) = P(t->at<u16>(40) != 260);
        make_eparts( 1890, 0.0f, 0.0f, 0.0f, 1.0f, P(&t->at<u8>(292)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
        make_eparts( 1891, 0.0f, 0.0f, 0.0f, 1.0f, P(&t->at<u8>(292)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
        make_eparts( 1946, 0.0f, 0.0f, 0.0f, 1.0f, P(&t->at<u8>(292)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
        ++t->at<u8>(24);
      }
      t->at<u32>(228) = P(mem<s16>(gc<u8>(0x803A2B34) + 2 * (10 * t->at<s16>(206))));
      t->at<u32>(232) = P(mem<s16>(gc<u8>(0x803A2B34) + 2 * (10 * t->at<s16>(206) + 1)));
      t->at<u32>(236) = P(mem<s16>(gc<u8>(0x803A2B34) + 2 * (10 * t->at<s16>(206) + 2)));
      mul_matrix( P(t->at<u32>(184)), P((u8*)(mem<u32>(v3 + 48) + 48 * t->at<u32>(228) + 792)), P(&t->at<u8>(136)));
      mul_matrix( P(&t->at<u8>(136)), P((u8*)(mem<u32>(v3 + 4 * t->at<u32>(232) + 52) + 48 * t->at<u32>(236) + 792)), P(&t->at<u8>(292)));
      mul_matrix( P(t->at<u32>(184)), P((u8*)(mem<u32>(v3 + 48) + 48 * t->at<u32>(228) + 3864)), P(&t->at<u8>(88)));
      rot_trans_vect( P((u8*)(gc<u8>(0x803A2B34) + 2 * (10 * t->at<s16>(206) + 4))), P(&t->at<u8>(216)), P(&t->at<u8>(88)));
      trans_matrix2(t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), P(&t->at<u8>(292)));
      result = t->at<u32>(196);
      if ( mem<u32>(result) == 2 )
        t->at<u8>(24) = 10;
    }
  }
  return;
}

// 801986AC eparts1342_move__FP7task_st
void eparts1342_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;

  if ( !t->at<u8>(25) )
  {
    t->at<u32>(192) = P(set_efc_loop(0, 0x80000000));
    ++t->at<u8>(25);
  }
  result = t->at<u32>(196);
  v3 = mem<u32>(result);
  if ( mem<u32>(result) == 2 )
    return kill_task(P(t));
  if ( mem<s32>(result) >= 2 || v3 && (v3 < 0 || t->at<u16>(40) == 1892) )
  {
    v4 = t->at<s16>(40);
    if ( v4 == 1892 )
    {
      { mdl_type03_move(P(t), P((gc<u8>(0x803A3080)))); return; }
    }
    else if ( v4 >= 1892 && v4 < 1895 )
    {
      { mdl_type00_move(P(t), P((gc<u8>(0x803A3080)))); return; }
    }
  }
  return;
}

// 80198780 effect261_move__FP7task_st
void effect261_move(task_st* t) {
    alignas(8) u8 frame_[64] = {};  // original stack layout
    f32 (&v14)[6] = *reinterpret_cast<f32 (*)[6]>(frame_ + 8);
    u8* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    u8* v6 = nullptr;
    u8* v7 = nullptr;
    u8* v8 = nullptr;
    s32 i = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = P(a1 + 24);
  v3 = mem<u32>(a1 + 200);
  if ( !g_pauseCount )
  {
    v4 = (s8)*v2;
    if ( v4 == 10 )
    {
      return kill_task(P(a1));
    }
    else
    {
      if ( v4 < 10 && !*v2 )
      {
        make_eparts( 1892, 0.0f, 0.0f, 0.0f, 1.0f, P(a1 + 216), P(mem<u32>(a1 + 196)), P(mem<u32>(a1 + 200)), P(a1));
        make_eparts( 1892, 0.0f, 0.0f, 0.0f, 1.0f, P(v2 + 240), P(mem<u32>(reinterpret_cast<u8*>(v2) + 172)), P(mem<u32>(reinterpret_cast<u8*>(v2) + 176)), P(t));
        v5 = 2;
        v6 = P(v2 + 96);
        do
        {
          make_eparts( 1893, 0.0f, 0.0f, 0.0f, 1.0f, P(v6 + 192), P(mem<u32>(reinterpret_cast<u8*>(v2) + 172)), P(mem<u32>(reinterpret_cast<u8*>(v2) + 176)), P(t));
          make_eparts( 1894, 0.0f, 0.0f, 0.0f, 1.0f, P(v6 + 192), P(mem<u32>(reinterpret_cast<u8*>(v2) + 172)), P(mem<u32>(reinterpret_cast<u8*>(v2) + 176)), P(t));
          ++v5;
          v6 += 48;
        }
        while ( v5 < 6 );
        ++*v2;
      }
      v7 = P(v2);
      v8 = P((u8*)(gc<u8>(0x803A30BC)));
      for ( i = 0; i < 6; ++i )
      {
        v10 = 48 * mem<s16>(v8);
        v11 = at<s16>(v8, 2);
        v12 = at<s16>(v8, 4);
        mul_matrix( P(mem<u32>(reinterpret_cast<u8*>(v2) + 160)), P((u8*)(mem<u32>(v3 + 48) + v10 + 792)), P(v2 + 112));
        mul_matrix( P(v2 + 112), P((u8*)(mem<u32>(v3 + 4 * v11 + 52) + 48 * v12 + 792)), P(v7 + 192));
        mul_matrix( P(mem<u32>(reinterpret_cast<u8*>(v2) + 160)), P((u8*)(mem<u32>(v3 + 48) + v10 + 3864)), P(v2 + 64));
        rot_trans_vect(P(v8 + 8), P((u8*)v14), P(v2 + 64));
        trans_matrix2(v14[0], v14[1], v14[2], P(v7 + 192));
        v7 += 48;
        v8 += 20;
      }
      a1 = P(mem<u32>(reinterpret_cast<u8*>(v2) + 172));
      if ( mem<u32>(a1) == 2 )
        *v2 = 10;
    }
  }
  return;
}

// 8019897C eparts1347_move__FP7task_st
void eparts1347_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    f64 v5 = 0;

  if ( !t->at<u8>(25) )
  {
    if ( g_dispMode >= 2 )
      t->at<u16>(42) |= 0x80u;
    t->at<u32>(192) = P(set_efc_loop(0, 0x80000000));
    ++t->at<u8>(25);
  }
  result = t->at<u32>(196);
  v3 = mem<u32>(result);
  if ( mem<u32>(result) != 1 )
  {
    if ( mem<s32>(result) >= 1 )
    {
      if ( v3 < 3 )
        return kill_task(P(t));
    }
    else if ( v3 >= 0 )
    {
      return;
    }
  }
  v4 = t->at<s16>(40);
  if ( v4 == 1899 )
    { mdl_type03_move(P(t), P((gc<u8>(0x803A3308)))); return; }
  if ( v4 < 1899 )
  {
    if ( v4 == 1897 )
    {
      if ( !t->at<u8>(24) )
        t->at<f32>(76) = -0.2f;
    }
    else
    {
      if ( v4 < 1897 )
        return;
      if ( !t->at<u8>(24) )
      {
        v5 = 0.02f;
        t->at<f32>(72) = 0.02f;
        t->at<f32>(76) = v5;
      }
    }
    { mdl_type00_move(P(t), P((gc<u8>(0x803A3308)))); return; }
  }
  if ( v4 < 1901 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 1.0f;
      t->at<u32>(480) = 1681063935;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = 255;
      if ( g_dispMode >= 2 )
        t->at<u32>(484) = -20;
      else
        t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x803A3308)))); return; }
  }
  return;
}

// 80198B24 effect263_move__FP7task_st
void effect263_move(task_st* t) {
    alignas(8) u8 frame_[48] = {};  // original stack layout
    f32 (&v5)[7] = *reinterpret_cast<f32 (*)[7]>(frame_ + 8);
    s32 result = 0;
    u32* v3 = nullptr;
    s32 v4 = 0;

  v3 = P(t->at<u32>(200));
  result = (s32)&g_frameCount;
  if ( !g_pauseCount || g_dispMode >= 2 )
  {
    v4 = (s8)t->at<u8>(24);
    if ( v4 == 10 )
    {
      return kill_task(P(t));
    }
    else
    {
      if ( v4 < 10 && !t->at<u8>(24) )
      {
        make_eparts( 1897, 0.0f, 0.0f, 0.0f, 1.0f, P(&t->at<u8>(228)), P(t->at<u32>(196)), P(v3), P(t));
        make_eparts( 1898, 0.0f, 0.0f, 0.0f, 1.0f, P(&t->at<u8>(228)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
        make_eparts( 1899, 0.0f, 0.0f, 0.0f, 1.0f, P(&t->at<u8>(228)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
        make_eparts( 1900, 0.0f, -900.0f, 0.0f, 1.0f, P(&t->at<u8>(228)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
        ++t->at<u8>(24);
      }
      t->at<u32>(216) = P(mem<s16>(gc<u8>(0x803A3358)));
      t->at<u32>(220) = P(mem<s16>(gc<u8>(0x803A335A)));
      t->at<u32>(224) = P(mem<s16>(gc<u8>(0x803A335C)));
      mul_matrix( P(t->at<u32>(184)), P((u8*)(mem<u32>(v3 + (12)) + 48 * t->at<u32>(216) + 792)), P(&t->at<u8>(136)));
      mul_matrix( P(&t->at<u8>(136)), P((u8*)(mem<u32>(v3 + (t->at<u32>(220) + 13)) + 48 * t->at<u32>(224) + 792)), P(&t->at<u8>(228)));
      mul_matrix( P(t->at<u32>(184)), P((u8*)(mem<u32>(v3 + (12)) + 48 * t->at<u32>(216) + 3864)), P(&t->at<u8>(88)));
      rot_trans_vect(P((gc<u8>(0x803A3360))), P((u8*)v5), P(&t->at<u8>(88)));
      trans_matrix2(v5[0], v5[1], v5[2], P(&t->at<u8>(228)));
      result = t->at<u32>(196);
      if ( mem<u32>(result) == 2 )
        t->at<u8>(24) = 10;
    }
  }
  return;
}

// 80198D28 eparts1352_move__FP7task_st
void eparts1352_move(task_st* t) {
    u8* v2 = nullptr;
    s32 v3 = 0;
    char* v4 = nullptr;
    s32 v5 = 0;
    s32* v6 = nullptr;
    s32 v7 = 0;
    s32 v8 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = P(a1 + 332);
  if ( mem<u16>(a1 + 40) != 1902 )
  {
    v6 = P(mem<u32>(a1 + 196));
    v7 = mem<s32>(v6);
    if ( mem<s32>(v6) != 1 )
    {
      if ( mem<s32>(v6) >= 1 )
      {
        if ( v7 < 3 )
          return kill_task(P(a1));
      }
      else if ( v7 >= 0 )
      {
        return;
      }
    }
    goto LABEL_23;
  }
  v3 = (s8)mem<u8>(a1 + 25);
  if ( v3 == 10 )
    goto LABEL_8;
  if ( v3 < 10 && !mem<u8>(a1 + 25) )
  {
    if ( g_dispMode >= 2 )
      mem<u16>(a1 + 42) |= 0x80u;
    mem<u16>(a1 + 496) = P(get_set_no(P((u8*)(gc<u8>(0x803A3420))), mem<u16>(a1 + 40)));
    v4 = P((char*)(gc<u8>(0x803A3420)) + 20 * t->at<s16>(496));
    mem<u16>(v2) = mem<u16>(v4);
    at<u16>(v2, 2) = P(mem<u16>(reinterpret_cast<u8*>(v4) + 2));
    at<u32>(v2, 4) = P(mem<u32>(reinterpret_cast<u8*>(v4) + 4));
    at<u32>(v2, 8) = P(mem<u32>(reinterpret_cast<u8*>(v4) + 8));
    at<u32>(v2, 12) = P(mem<u32>(reinterpret_cast<u8*>(v4) + 12));
    at<u32>(v2, 16) = P(mem<u32>(reinterpret_cast<u8*>(v4) + 16));
    t->at<u32>(192) = P(set_efc_loop(0, 0x80000000));
    ++t->at<u8>(25);
LABEL_8:
    t->at<u32>(32) += 10;
    if ( t->at<s32>(32) >= 100 )
      return kill_task(P(t));
    t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803A3420))), t->at<u16>(40)));
    at<u32>(v2, 4) = P(set_rgba( mem<u32>((u32)((gc<u8>(0x803A3420))) + 4 * (5 * t->at<s16>(496) + 1)), P(t->at<u32>(32))));
    t->at<u16>(496) = P(get_set_no(P(v2), t->at<u16>(40)));
  }
  a1 = P(t->at<u32>(196));
  v5 = mem<u32>(a1);
  if ( mem<u32>(a1) != 1 )
  {
    if ( mem<s32>(a1) >= 1 )
    {
      if ( v5 < 3 )
        return kill_task(P(t));
    }
    else if ( v5 >= 0 )
    {
      return;
    }
  }
LABEL_23:
  v8 = t->at<s16>(40);
  if ( v8 == 1903 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 1.0f;
      t->at<u32>(480) = -1;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((u8*)(gc<u8>(0x803A3420)))); return; }
  }
  if ( v8 >= 1903 )
  {
    if ( v8 >= 1905 )
      return;
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 1.0f;
      t->at<u32>(480) = -6946561;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((u8*)(gc<u8>(0x803A3420)))); return; }
  }
  if ( v8 >= 1902 )
    { mdl_type00_move(P(t), P(v2)); return; }
  return;
}

// 80198FC8 effect264_move__FP7task_st
void effect264_move(task_st* t) {
    s32 result = 0;
    u8* v3 = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    u8* v7 = nullptr;
    u8* v8 = nullptr;
    s16* v9 = nullptr;
    s32 i = 0;

  v3 = P(&t->at<u8>(24));
  v4 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount || g_dispMode >= 2 )
  {
    v5 = (s8)*v3;
    if ( v5 == 10 )
    {
      return kill_task(P(t));
    }
    else
    {
      if ( v5 < 10 && !*v3 )
      {
        v6 = 0;
        v7 = P(v3);
        do
        {
          make_eparts( 1902, 0.0f, 0.0f, 0.0f, 1.0f, P(v7 + 204), P(mem<u32>(reinterpret_cast<u8*>(v3) + 172)), P(mem<u32>(reinterpret_cast<u8*>(v3) + 176)), P(t));
          ++v6;
          v7 += 48;
        }
        while ( v6 < 5 );
        ++*v3;
      }
      v8 = P(v3);
      v9 = P((s16*)(gc<u8>(0x803A345C)));
      for ( i = 0; i < 5; ++i )
      {
        at<u32>(v3, 192) = P(mem<s16>(v9));
        at<u32>(v3, 196) = P(mem<s16>(v9 + (1)));
        at<u32>(v3, 200) = P(mem<s16>(v9 + (2)));
        mul_matrix( P(mem<u32>(reinterpret_cast<u8*>(v3) + 160)), P((u8*)(mem<u32>(v4 + 48) + 48 * at<u32>(v3, 192) + 792)), P(v3 + 112));
        mul_matrix( P(v3 + 112), P((u8*)(mem<u32>(v4 + 4 * at<u32>(v3, 196) + 52) + 48 * at<u32>(v3, 200) + 792)), P(v8 + 204));
        v8 += 48;
        v9 += 10;
      }
      result = at<u32>(v3, 172);
      if ( mem<u32>(result) == 2 )
        *v3 = 10;
    }
  }
  return;
}

// 80199138 eparts1351_move__FP7task_st
void eparts1351_move(task_st* t) {
  if ( t->at<u16>(40) == 1901 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 1.0f;
      t->at<u32>(480) = -1;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
      t->at<u16>(42) |= 2u;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x803A3550)))); return; }
  }
  return;
}

// 801991B0 effect265_move__FP7task_st
void effect265_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;

  v3 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803A34C0))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( result < 2574 )
        {
          if ( v3 )
          {
            v12 = t->at<s16>(278) ^ 0x80000000;
            v8 = t->at<s16>(274) ^ 0x80000000;
            v10 = t->at<s16>(272) ^ 0x80000000;
            make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v12)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(mem<u32>(v3 + 12)), nullptr, P(t->at<u32>(200)), P(t));
          }
          else
          {
            v5 = t->at<s16>(278) ^ 0x80000000;
            v13 = t->at<s16>(272) ^ 0x80000000;
            v11 = t->at<s16>(274) ^ 0x80000000;
            make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v13)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v11)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(136)), nullptr, P(t->at<u32>(200)), P(t));
          }
        }
        else if ( v3 )
        {
          v4 = t->at<s16>(272) ^ 0x80000000;
          v6 = t->at<s16>(274) ^ 0x80000000;
          result = make_particle( result, (f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), 0.0f, P(mem<u32>(v3 + 12)), nullptr, P(t->at<u32>(200)), P(t));
        }
        else
        {
          v9 = t->at<s16>(272) ^ 0x80000000;
          v7 = t->at<s16>(274) ^ 0x80000000;
          result = make_particle( result, (f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), 0.0f, P(&t->at<u8>(136)), nullptr, P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    return kill_task(P(t));
  }
  return;
}

// 80199470 eparts1355_move__FP7task_st
void eparts1355_move(task_st* t) {
    s32 v2 = 0;
  v2 = t->at<s16>(40);
  if ( v2 == 1905 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(42) |= 2u;
      t->at<u32>(192) = P(set_efc_loop(0, 0x80000000));
      t->at<f32>(76) = 0.001f;
    }
    { mdl_type00_move(P(t), P((gc<u8>(0x803A36B8)))); return; }
  }
  else if ( v2 >= 1905 && v2 < 1908 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(42) |= 2u;
      t->at<u32>(192) = P(set_efc_loop(0, 0x80000000));
      t->at<f32>(76) = 0.002f;
    }
    { mdl_type01_move(P(t), P((gc<u8>(0x803A36B8)))); return; }
  }
  return;
}

// 80199538 effect266_move__FP7task_st
void effect266_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803A3568))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( !t->at<u16>(282) )
        {
          v5 = t->at<s16>(278) ^ 0x80000000;
          v3 = t->at<s16>(272) ^ 0x80000000;
          v4 = t->at<s16>(274) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v3)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), nullptr, nullptr, P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    return kill_task(P(t));
  }
  return;
}

// 80199678 eparts1358_move__FP7task_st
void eparts1358_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;

  t->at<u32>(192) = P(set_efc_loop(0, 0x80000000));
  result = t->at<u32>(196);
  v3 = mem<u32>(result);
  if ( mem<u32>(result) != 1 )
  {
    if ( mem<s32>(result) >= 1 )
    {
      if ( v3 < 3 )
        return kill_task(P(t));
    }
    else if ( v3 >= 0 )
    {
      return;
    }
  }
  v4 = t->at<s16>(40);
  if ( v4 == 1910 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 1.0f;
      t->at<u32>(480) = -6946561;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x803A3B08)))); return; }
  }
  else if ( v4 < 1910 && v4 >= 1908 )
  {
    { mdl_type00_move(P(t), P((gc<u8>(0x803A3B08)))); return; }
  }
  return;
}

// 80199764 effect267_move__FP7task_st
void effect267_move(task_st* t) {
    alignas(8) u8 frame_[2896] = {};  // original stack layout
    s32*& v7 = *reinterpret_cast<s32**>(frame_ + 8);
    MATRIX (&v8)[60] = *reinterpret_cast<MATRIX (*)[60]>(frame_ + 12);
    s32 result = 0;
    u32* v3 = nullptr;
    u64 v4 = 0;
    s32 v5 = 0;
    u64 v6 = 0;

  v3 = P(t->at<u32>(200));
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      make_eparts( 1908, 0.0f, 0.0f, 0.0f, 1.0f, P(t->at<u32>(184)), P(t->at<u32>(196)), P(v3), P(t));
      make_eparts( 1909, 0.0f, 0.0f, 0.0f, 1.0f, P(t->at<u32>(184)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
      make_eparts( 1910, 0.0f, 0.0f, 0.0f, 1.0f, P(t->at<u32>(184)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
      if ( t->at<u16>(40) == 267 )
      {
        v4 = name2id("C_FSMK00");
        get_demo_chr(v4, P(v8), P(&t->at<u8>(492)), P(&v7));
        mem<u16>(t->at<u32>(492) + 8) = 0;
        mem<u16>(t->at<u32>(492) + 12) = 0;
        mem<u16>(t->at<u32>(492) + 14) = 1;
        set_chr_anim(P(t->at<u32>(492)));
      }
      else
      {
        t->at<u32>(492) = P(mem<u32>(v3 + (15)));
      }
      ++t->at<u8>(24);
    }
    result = t->at<u32>(196);
    v5 = mem<u32>(result);
    if ( mem<u32>(result) != 1 )
    {
      if ( mem<s32>(result) >= 1 )
      {
        if ( v5 < 3 )
          return kill_task(P(t));
      }
      else if ( v5 >= 0 )
      {
        return;
      }
    }
  }
  if ( t->at<u8>(24) )
  {
    v6 = name2id("C_FSMK00");
    return disp_eob( P(t->at<u32>(184)), P((u8*)(t->at<u32>(492) + 3864)), v6, 0xFFFFFFFF, 17, 13);
  }
  return;
}

// 80199914 eparts1361_move__FP7task_st
void eparts1361_move(task_st* t) {
    u8* v2 = nullptr;
    s32 v3 = 0;
    char* v4 = nullptr;
    s32 result = 0;
    s32 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;

  v2 = P(&t->at<u8>(332));
  v3 = (s8)t->at<u8>(25);
  if ( v3 == 1 )
    goto LABEL_8;
  if ( v3 < 1 )
  {
    if ( v3 < 0 )
      goto LABEL_19;
    t->at<u32>(192) = P(set_efc_loop(0, 0x80000000));
    t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803A3F28))), t->at<u16>(40)));
    v4 = P((char*)(gc<u8>(0x803A3F28)) + 20 * t->at<s16>(496));
    mem<u16>(v2) = mem<u16>(v4);
    at<u16>(v2, 2) = P(mem<u16>(reinterpret_cast<u8*>(v4) + 2));
    at<u32>(v2, 4) = P(mem<u32>(reinterpret_cast<u8*>(v4) + 4));
    at<u32>(v2, 8) = P(mem<u32>(reinterpret_cast<u8*>(v4) + 8));
    at<u32>(v2, 12) = P(mem<u32>(reinterpret_cast<u8*>(v4) + 12));
    at<u32>(v2, 16) = P(mem<u32>(reinterpret_cast<u8*>(v4) + 16));
    t->at<u32>(32) = 100;
    ++t->at<u8>(25);
LABEL_8:
    result = t->at<u32>(196);
    v6 = mem<u32>(result);
    if ( mem<u32>(result) == 2 )
    {
      result = t->at<u8>(25);
      t->at<u8>(25) = P(result + 1);
      return;
    }
    if ( mem<s32>(result) >= 2 )
    {
      if ( v6 < 4 )
        t->at<u32>(32) += 3;
    }
    else
    {
      if ( !v6 )
        return;
      if ( v6 >= 0 )
        t->at<u32>(32) -= 3;
    }
    goto LABEL_19;
  }
  if ( v3 < 3 )
  {
    t->at<u32>(32) += 3;
    if ( t->at<s32>(32) >= 100 )
      return kill_task(P(t));
  }
LABEL_19:
  if ( t->at<s32>(32) < 0 )
    t->at<u32>(32) = 0;
  if ( t->at<s32>(32) > 100 )
    t->at<u32>(32) = 100;
  t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803A3F28))), t->at<u16>(40)));
  at<u32>(v2, 4) = P(set_rgba(mem<u32>((u32)((gc<u8>(0x803A3F28))) + 4 * (5 * t->at<s16>(496) + 1)), P(t->at<u32>(32))));
  t->at<u16>(496) = P(get_set_no(P(v2), t->at<u16>(40)));
  result = t->at<s16>(40);
  switch ( t->at<u16>(40) )
  {
    case 0x777:
      if ( !t->at<u8>(24) )
        t->at<f32>(76) = -0.02f;
      goto LABEL_38;
    case 0x778:
      if ( !t->at<u8>(24) )
      {
        v7 = 0.1f;
        t->at<f32>(72) = 0.1f;
        t->at<f32>(76) = v7;
      }
      goto LABEL_38;
    case 0x779:
      if ( !t->at<u8>(24) )
      {
        v8 = -0.1f;
        t->at<f32>(72) = -0.1f;
        t->at<f32>(76) = v8;
      }
      goto LABEL_38;
    case 0x77A:
      if ( !t->at<u8>(24) )
      {
        v9 = -0.05f;
        t->at<f32>(72) = -0.03f;
        t->at<f32>(76) = v9;
      }
      goto LABEL_38;
    case 0x77B:
      if ( !t->at<u8>(24) )
      {
        v10 = -0.05f;
        t->at<f32>(72) = -0.01f;
        t->at<f32>(76) = v10;
      }
LABEL_38:
      result = mdl_type00_move(P(t), P(v2));
      break;
    case 0x77C:
    case 0x77D:
      result = mdl_type03_move(P(t), P(v2));
      break;
    case 0x77E:
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 1.0f;
        t->at<u32>(476) = 255;
        t->at<u32>(472) = 255;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 20;
      }
      t->at<u32>(480) = P(set_rgba(0x6432FFFFu, P(t->at<u32>(32))));
      result = sp3d_type01_move(P(t), P(v2));
      break;
    default:
      return;
  }
  return;
}

// 80199C3C effect268_move__FP7task_st
void effect268_move(task_st* t) {
    alignas(8) u8 frame_[48] = {};  // original stack layout
    f32 (&v7)[7] = *reinterpret_cast<f32 (*)[7]>(frame_ + 8);
    s32 v2 = 0;
    s32 v3 = 0;
    s32 i = 0;
    s32 v5 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = mem<u32>(a1 + 200);
  if ( !g_pauseCount )
  {
    v3 = (s8)mem<u8>(a1 + 24);
    if ( v3 == 10 )
    {
      v5 = mem<u32>(a1 + 32);
      t->at<u32>(32) = P(v5 - 1);
      if ( !v5 )
        ++t->at<u8>(24);
    }
    else if ( v3 >= 10 )
    {
      if ( v3 < 12 )
        return kill_task(P(a1));
    }
    else if ( !mem<u8>(a1 + 24) )
    {
      for ( i = 0; i < 8; ++i )
        make_eparts( i + 1911, 0.0f, 0.0f, 0.0f, 1.0f, P(&t->at<u8>(228)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
      ++t->at<u8>(24);
    }
    t->at<u32>(216) = P(mem<s16>(gc<u8>(0x803A3FC8)));
    t->at<u32>(220) = P(mem<s16>(gc<u8>(0x803A3FCA)));
    t->at<u32>(224) = P(mem<s16>(gc<u8>(0x803A3FCC)));
    mul_matrix( P(t->at<u32>(184)), P((u8*)(mem<u32>(v2 + 48) + 48 * t->at<u32>(216) + 792)), P(&t->at<u8>(136)));
    mul_matrix( P(&t->at<u8>(136)), P((u8*)(mem<u32>(v2 + 4 * t->at<u32>(220) + 52) + 48 * t->at<u32>(224) + 792)), P(&t->at<u8>(228)));
    mul_matrix( P(t->at<u32>(184)), P((u8*)(mem<u32>(v2 + 48) + 48 * t->at<u32>(216) + 3864)), P(&t->at<u8>(88)));
    rot_trans_vect(P((gc<u8>(0x803A3FD0))), P((u8*)v7), P(&t->at<u8>(88)));
    trans_matrix2(v7[0], v7[1], v7[2], P(&t->at<u8>(228)));
    a1 = P(t->at<u32>(196));
    if ( mem<u32>(a1) == 2 && (s8)t->at<u8>(24) < 10 )
    {
      t->at<u8>(24) = 10;
      t->at<u32>(32) = 60;
      return;
    }
  }
  return;
}

// 80199E14 eparts1372_move__FP7task_st
void eparts1372_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    u8* v5 = nullptr;
    s32 v6 = 0;

  t->at<u16>(42) &= ~0x80u;
  if ( g_dispMode >= 2 )
    t->at<u16>(42) |= 0x80u;
  if ( !t->at<u8>(25) )
  {
    if ( g_gameMode == 4 )
    {
      t->at<u16>(206) = 1;
      t->at<u16>(214) = -1500;
    }
    else
    {
      t->at<u16>(206) = 0;
    }
    t->at<u32>(192) = P(set_efc_loop(0, 0x80000000));
    if ( t->at<u16>(40) == 1923 )
      t->at<u16>(42) |= 1u;
    ++t->at<u8>(25);
  }
  result = t->at<u32>(196);
  v3 = mem<u32>(result);
  v4 = 80 * t->at<s16>(206);
  v5 = P((u8*)(gc<u8>(0x803A42D0)) + v4);
  if ( mem<u32>(result) == 2 )
    return kill_task(P(t));
  if ( mem<s32>(result) >= 2 )
  {
    if ( v3 == 16 )
    {
      result = (s32)(gc<u8>(0x803A0000));
      v5 = P((u8*)(gc<u8>(0x803A4370)) + v4);
    }
  }
  else if ( !v3 )
  {
    return;
  }
  v6 = t->at<s16>(40);
  if ( v6 == 1924 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 1.0f;
      t->at<u32>(480) = -6881281;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = 255;
      if ( g_dispMode >= 2 )
      {
        if ( mem<u32>(t->at<u32>(196)) == 16 )
          t->at<u32>(484) = -20;
      }
      else
      {
        t->at<u32>(484) = 20;
      }
    }
    { sp3d_type01_move(P(t), P(v5)); return; }
  }
  if ( v6 >= 1924 )
  {
    if ( v6 >= 1926 )
      return;
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 1.0f;
      t->at<u32>(480) = -13434881;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = 255;
      if ( g_dispMode >= 2 )
      {
        if ( mem<u32>(t->at<u32>(196)) == 16 )
          t->at<u32>(484) = -20;
      }
      else
      {
        t->at<u32>(484) = 20;
      }
    }
    { sp3d_type01_move(P(t), P(v5)); return; }
  }
  if ( v6 >= 1922 )
    { mdl_type00_move(P(t), P(v5)); return; }
  return;
}

// 8019A044 effect269_move__FP7task_st
void effect269_move(task_st* t) {
    alignas(8) u8 frame_[32] = {};  // original stack layout
    f32& v16 = *reinterpret_cast<f32*>(frame_ + 8);
    f32& v17 = *reinterpret_cast<f32*>(frame_ + 12);
    f32& v18 = *reinterpret_cast<f32*>(frame_ + 16);
    s32 v2 = 0;
    s32 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = mem<u32>(a1 + 200);
  if ( !g_pauseCount )
  {
    v3 = (s8)mem<u8>(a1 + 24);
    if ( v3 == 10 )
    {
      return kill_task(P(a1));
    }
    else
    {
      if ( v3 < 10 && !mem<u8>(a1 + 24) )
      {
        v4 = 0.0f;
        v5 = -1669.0f;
        mem<f32>(a1 + 324) = 0.0f;
        v6 = -1527.0f;
        mem<f32>(a1 + 328) = v5;
        v7 = 1.0f;
        mem<f32>(a1 + 332) = v6;
        make_eparts( 1922, v4, v4, v4, v7, P(a1 + 228), P(mem<u32>(a1 + 196)), P(mem<u32>(a1 + 200)), P(a1));
        make_eparts( 1923, 0.0f, 0.0f, 0.0f, 1.0f, P(&t->at<u8>(276)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
        make_eparts( 1924, 0.0f, 0.0f, 0.0f, 1.0f, P(&t->at<u8>(276)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
        make_eparts( 1925, 0.0f, 0.0f, 0.0f, 1.0f, P(&t->at<u8>(276)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
        v8 = t->at<s16>(40);
        if ( v8 == 269 )
        {
          t->at<u16>(206) = 0;
        }
        else if ( v8 == 531 )
        {
          t->at<u16>(206) = 1;
        }
        ++t->at<u8>(24);
      }
      t->at<u32>(216) = P(mem<s16>(gc<u8>(0x803A4410) + 2 * (10 * t->at<s16>(206))));
      t->at<u32>(220) = P(mem<s16>(gc<u8>(0x803A4410) + 2 * (10 * t->at<s16>(206) + 1)));
      t->at<u32>(224) = P(mem<s16>(gc<u8>(0x803A4410) + 2 * (10 * t->at<s16>(206) + 2)));
      mul_matrix( P(t->at<u32>(184)), P((u8*)(mem<u32>(v2 + 48) + 48 * t->at<u32>(216) + 792)), P(&t->at<u8>(136)));
      mul_matrix( P(&t->at<u8>(136)), P((u8*)(mem<u32>(v2 + 4 * t->at<u32>(220) + 52) + 48 * t->at<u32>(224) + 792)), P(&t->at<u8>(228)));
      v9 = t->at<u32>(232);
      t->at<u32>(276) = P(t->at<u32>(228));
      t->at<u32>(280) = P(v9);
      v10 = t->at<u32>(240);
      t->at<u32>(284) = P(t->at<u32>(236));
      t->at<u32>(288) = P(v10);
      v11 = t->at<u32>(248);
      t->at<u32>(292) = P(t->at<u32>(244));
      t->at<u32>(296) = P(v11);
      v12 = t->at<u32>(256);
      t->at<u32>(300) = P(t->at<u32>(252));
      t->at<u32>(304) = P(v12);
      v13 = t->at<u32>(264);
      t->at<u32>(308) = P(t->at<u32>(260));
      t->at<u32>(312) = P(v13);
      v14 = t->at<u32>(272);
      t->at<u32>(316) = P(t->at<u32>(268));
      t->at<u32>(320) = P(v14);
      mul_matrix( P(t->at<u32>(184)), P((u8*)(mem<u32>(v2 + 48) + 48 * t->at<u32>(216) + 3864)), P(&t->at<u8>(88)));
      rot_trans_vect( P((u8*)(gc<u8>(0x803A4410) + 2 * (10 * t->at<s16>(206) + 4))), P((u8*)&v16), P(&t->at<u8>(88)));
      trans_matrix2(v16, v17, v18, P(&t->at<u8>(276)));
      if ( t->at<u16>(40) == 531 )
      {
        rot_trans_vect(P(&t->at<u8>(324)), P((u8*)&v16), P(&t->at<u8>(88)));
        trans_matrix2(v16, v17, v18, P(&t->at<u8>(228)));
      }
      a1 = P(t->at<u32>(196));
      if ( mem<u32>(a1) == 2 )
        t->at<u8>(24) = 10;
    }
  }
  return;
}

// 8019A330 eparts1369_move__FP7task_st
void eparts1369_move(task_st* t) {
    s32 v2 = 0;
  v2 = t->at<s16>(40);
  if ( v2 == 1920 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(42) |= 2u;
      t->at<u32>(192) = P(set_efc_loop(0, 0x80000000));
      t->at<f32>(76) = 0.0002f;
    }
    { mdl_type00_move(P(t), P((gc<u8>(0x803A4528)))); return; }
  }
  if ( v2 < 1920 )
  {
    if ( v2 < 1919 )
      return;
    goto LABEL_6;
  }
  if ( v2 < 1922 )
  {
LABEL_6:
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(42) |= 2u;
      t->at<u32>(192) = P(set_efc_loop(0, 0x80000000));
      t->at<f32>(76) = 0.0003f;
    }
    { mdl_type00_move(P(t), P((gc<u8>(0x803A4528)))); return; }
  }
  return;
}

// 8019A400 effect271_move__FP7task_st
void effect271_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      switch ( g_area )
      {
        case 1:
        case 2:
          mem<s16>(gc<u8>(0x803A452A)) = 762;
          mem<s16>(gc<u8>(0x803A453E)) = 763;
          v3 = 0.0f;
          mem<s16>(gc<u8>(0x803A4552)) = 764;
          t->at<f32>(44) = -14000.0f;
          t->at<f32>(48) = v3;
          t->at<f32>(52) = v3;
          break;
        case 4:
          mem<s16>(gc<u8>(0x803A452A)) = 756;
          v4 = 0.0f;
          mem<s16>(gc<u8>(0x803A453E)) = 757;
          mem<s16>(gc<u8>(0x803A4552)) = 758;
          t->at<f32>(44) = 0.0f;
          t->at<f32>(48) = v4;
          t->at<f32>(52) = v4;
          break;
        case 5:
          mem<s16>(gc<u8>(0x803A452A)) = 759;
          v5 = 0.0f;
          mem<s16>(gc<u8>(0x803A453E)) = 760;
          mem<s16>(gc<u8>(0x803A4552)) = 761;
          t->at<f32>(44) = 0.0f;
          t->at<f32>(48) = v5;
          t->at<f32>(52) = v5;
          break;
        case 7:
          mem<s16>(gc<u8>(0x803A452A)) = 768;
          v6 = 0.0f;
          mem<s16>(gc<u8>(0x803A453E)) = 769;
          mem<s16>(gc<u8>(0x803A4552)) = 770;
          t->at<f32>(44) = 0.0f;
          t->at<f32>(48) = v6;
          t->at<f32>(52) = v6;
          break;
        case 11:
          mem<s16>(gc<u8>(0x803A452A)) = 765;
          v7 = 0.0f;
          mem<s16>(gc<u8>(0x803A453E)) = 766;
          mem<s16>(gc<u8>(0x803A4552)) = 767;
          t->at<f32>(44) = 0.0f;
          t->at<f32>(48) = v7;
          t->at<f32>(52) = v7;
          break;
        default:
          break;
      }
      set_seq3(P((gc<u8>(0x803A4438))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( !t->at<u16>(282) )
        {
          v8 = t->at<s16>(278) ^ 0x80000000;
          make_eparts( result, t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), nullptr, nullptr, P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    return kill_task(P(t));
  }
  return;
}

// 8019A62C eparts1873_move__FP7task_st
void eparts1873_move(task_st* t) {
    u32 v3 = 0;
    f64 v4 = 0;
    u32 v5 = 0;

  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      do_seq(P(&t->at<u8>(260)));
      if ( t->at<u16>(266) )
        set_seq(P(mem<u32>((u32)(gc<u8>(0x803A4A48)) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
    }
    else if ( !t->at<u8>(24) )
    {
      t->at<f32>(56) = 1.0f + (f32)((f32)((f64)(s32)((game_rand() % 50))) / 100.0f);
      v3 = game_rand();
      t->at<u16>(496) = P((v3 & 1 ^ (v3 >> 31)) - (v3 >> 31) + 4);
      set_seq(P(mem<u32>((u32)(gc<u8>(0x803A4A48)) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
      t->at<u16>(242) = 0;
      ++t->at<u8>(24);
    }
  }
  v4 = t->at<f32>(56);
  v5 = set_rgba(mem<u32>((u32)(gc<u8>(0x803A4A48)) + 4 * (5 * t->at<s16>(496) + 1)), t->at<u16>(272));
  disp_sprite3d2( t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 0, t->at<u16>(242), mem<u16>((u32)(gc<u8>(0x803A4A48)) + 2 * (10 * t->at<s16>(496) + 1)), t->at<u16>(270), v4, v4, v5);
  return;
}

// 8019A7D8 eparts1872_move__FP7task_st
void eparts1872_move(task_st* t) {
    s32 result = 0;
    s32 v4 = 0;
    u32 v5 = 0;
    f64 v6 = 0;
    u32 v7 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    v4 = (s8)t->at<u8>(24);
    if ( v4 == 1 )
    {
      do_seq(P(&t->at<u8>(260)));
      if ( t->at<u16>(266) )
      {
        t->at<u32>(32) = P(game_rand() % 60);
        ++t->at<u8>(24);
      }
    }
    else if ( v4 >= 1 )
    {
      if ( v4 < 3 )
      {
        result = t->at<u32>(32);
        t->at<u32>(32) = P(result - 1);
        if ( result - 1 < 0 )
        {
          v11 = ((game_rand() % 360) << 16) ^ 0x80000000;
          t->at<u16>(242) = P((s32)(((f64)(s32)(((u32)(s64)(v11)) ^ 0x80000000)) / 360.0));
          v10 = (game_rand() % 200) ^ 0x80000000;
          t->at<f32>(56) = 1.0f + (f32)((f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)) / 100.0f);
          t->at<u8>(24) = 1;
          set_seq(P(mem<u32>((u32)(gc<u8>(0x803A4A48)) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
        }
      }
    }
    else if ( v4 >= 0 )
    {
      v9 = ((game_rand() % 360) << 16) ^ 0x80000000;
      t->at<u16>(242) = P((s32)(((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)) / 360.0));
      t->at<f32>(56) = 1.0f + (f32)((f32)((f64)(s32)((game_rand() % 50))) / 100.0f);
      v5 = game_rand();
      t->at<u16>(496) = P((v5 & 1 ^ (v5 >> 31)) - (v5 >> 31) + 2);
      set_seq(P(mem<u32>((u32)(gc<u8>(0x803A4A48)) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
  }
  if ( t->at<u8>(24) != 2 )
  {
    v6 = t->at<f32>(56);
    v7 = set_rgba(mem<u32>((u32)(gc<u8>(0x803A4A48)) + 4 * (5 * t->at<s16>(496) + 1)), t->at<u16>(272));
    disp_sprite3d2( t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 0, t->at<u16>(242), mem<u16>((u32)(gc<u8>(0x803A4A48)) + 2 * (10 * t->at<s16>(496) + 1)), t->at<u16>(270), v6, v6, v7);
  }
  return;
}

// 8019AAFC effect272_move__FP7task_st
void effect272_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) )
      goto LABEL_6;
    if ( !check_flag(926) )
    {
      set_seq3(P((gc<u8>(0x803A4598))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
LABEL_6:
      while ( !t->at<u16>(266) )
      {
        do_seq3(P(&t->at<u8>(260)));
        result = t->at<s16>(270);
        if ( (result & 0x8000u) == 0 )
        {
          v4 = t->at<s16>(278) ^ 0x80000000;
          make_eparts( result, t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), nullptr, nullptr, nullptr, P(t));
          result = game_rand();
          if ( !(result % 3) )
          {
            v3 = 0.2f;
            t->at<u32>(332) = 4;
            result = make_efc( 417, 0, 0, P((s32)(&t->at<u8>(332))), P((s32)t), t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), (f32)((f32)v3 * t->at<f32>(56)));
          }
          t->at<u16>(270) = -1;
        }
        if ( !t->at<u16>(264) )
          return;
      }
    }
    return kill_task(P(t));
  }
  return;
}

// 8019AC7C eparts1874_move__FP7task_st
void eparts1874_move(task_st* t) {
    s32 v1 = 0;
    s32 v2 = 0;

  v1 = mem<u32>(t->at<u32>(196));
  if ( v1 == 1 )
  {
    if ( !t->at<u8>(26) )
    {
      t->at<u16>(268) = 90;
      ++t->at<u8>(26);
    }
  }
  else if ( !v1 && t->at<s16>(268) >= 89 )
  {
    t->at<u16>(268) = 40;
  }
  v2 = t->at<s16>(40);
  if ( v2 == 2426 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 0.8f;
      t->at<u32>(480) = 255;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 842072063;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { mdl_type04_move(P(t), P((gc<u8>(0x803A5130)))); return; }
  }
  if ( v2 < 2426 )
  {
    if ( v2 == 2424 )
    {
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 0.7f;
        t->at<u32>(480) = 255;
        t->at<u32>(476) = 844169215;
        t->at<u32>(472) = 844169215;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 20;
      }
    }
    else
    {
      if ( v2 < 2424 )
        return;
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 0.8f;
        t->at<u32>(480) = 255;
        t->at<u32>(476) = 1688272895;
        t->at<u32>(472) = 1688272895;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 20;
      }
    }
    { mdl_type04_move(P(t), P((gc<u8>(0x803A5130)))); return; }
  }
  if ( v2 == 2431 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 0.7f;
      t->at<u32>(480) = -1;
      t->at<u32>(476) = -1259275521;
      t->at<u32>(472) = -1259275521;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x803A5130)))); return; }
  }
  if ( v2 < 2431 )
  {
    if ( v2 < 2430 )
      { sp3d_type03_move(P(t), P((gc<u8>(0x803A5130)))); return; }
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 0.8f;
      t->at<u32>(480) = -1;
      t->at<u32>(476) = -1259275521;
      t->at<u32>(472) = -1259275521;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x803A5130)))); return; }
  }
  return;
}

// 8019AE9C effect273_move__FP7task_st
void effect273_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803A4AC0))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( !t->at<u16>(282) )
        {
          v3 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v3)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(274))), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(t->at<s16>(278))) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    return kill_task(P(t));
  }
  return;
}

// 8019AFDC eparts1376_move__FP7task_st
void eparts1376_move(task_st* t) {
    s32 v1 = 0;

  v1 = t->at<s16>(40);
  if ( v1 == 1931 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 0.8f;
      t->at<u32>(480) = 255;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = -6931201;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x803A5690)))); return; }
  }
  if ( v1 >= 1931 )
  {
    if ( v1 == 1934 )
    {
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 0.5f;
        t->at<u32>(480) = 340852735;
        t->at<u32>(476) = 340852735;
        t->at<u32>(472) = 340852735;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 20;
      }
    }
    else
    {
      if ( v1 >= 1934 )
        return;
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 0.8f;
        t->at<u32>(480) = -1281;
        t->at<u32>(476) = -7586561;
        t->at<u32>(472) = -7586561;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 20;
      }
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x803A5690)))); return; }
  }
  if ( v1 == 1929 )
    { mdl_type01_move(P(t), P((gc<u8>(0x803A5690)))); return; }
  if ( v1 >= 1929 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 0.8f;
      t->at<u32>(480) = 255;
      t->at<u32>(476) = -6270721;
      t->at<u32>(472) = -6270721;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { mdl_type04_move(P(t), P((gc<u8>(0x803A5690)))); return; }
  }
  else if ( v1 >= 1926 )
  {
    { mdl_type02_move(P(t), P((gc<u8>(0x803A5690)))); return; }
  }
  return;
}

// 8019B170 effect276_move__FP7task_st
void effect276_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803A51D0))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( !t->at<u16>(282) )
        {
          v5 = t->at<s16>(278) ^ 0x80000000;
          v4 = t->at<s16>(274) ^ 0x80000000;
          v3 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v3)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    return kill_task(P(t));
  }
  return;
}

// 8019B2B0 eparts1409_move__FP7task_st
void eparts1409_move(task_st* t) {
    alignas(8) u8 frame_[248] = {};  // original stack layout
    VECTOR3D (&v19)[20] = *reinterpret_cast<VECTOR3D (*)[20]>(frame_ + 8);
    u32* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    s32 v16 = 0;
    f64 v17 = 0;
    f64 v18 = 0;

  if ( t->at<u8>(25) != 1 )
  {
    if ( !t->at<u8>(25) )
    {
      t->at<u16>(42) |= 2u;
      v2 = P(t->at<u32>(184));
      v3 = mem<u32>(v2 + (1));
      t->at<u32>(136) = P(mem<u32>(v2));
      t->at<u32>(140) = P(v3);
      v4 = mem<u32>(v2 + (3));
      t->at<u32>(144) = P(mem<u32>(v2 + (2)));
      t->at<u32>(148) = P(v4);
      v5 = mem<u32>(v2 + (5));
      t->at<u32>(152) = P(mem<u32>(v2 + (4)));
      t->at<u32>(156) = P(v5);
      v6 = mem<u32>(v2 + (7));
      t->at<u32>(160) = P(mem<u32>(v2 + (6)));
      t->at<u32>(164) = P(v6);
      v7 = mem<u32>(v2 + (9));
      t->at<u32>(168) = P(mem<u32>(v2 + (8)));
      t->at<u32>(172) = P(v7);
      v8 = mem<u32>(v2 + (11));
      t->at<u32>(176) = P(mem<u32>(v2 + (10)));
      t->at<u32>(180) = P(v8);
      unit_matrix(P(&t->at<u8>(88)));
      rot_x_matrix(3640, P(&t->at<u8>(88)));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
      mul_matrix(P(&t->at<u8>(136)), P(&t->at<u8>(88)), P(&t->at<u8>(136)));
      v9 = 0.0f;
      t->at<f32>(52) = 0.0f;
      t->at<f32>(48) = v9;
      t->at<f32>(44) = v9;
      unit_vector3d(P(v19));
      rot_trans_vect(P(v19), P(&t->at<u8>(216)), P(&t->at<u8>(136)));
      t->at<f32>(228) = 1.0f;
      ++t->at<u8>(25);
    }
    goto LABEL_8;
  }
  v10 = 10.0f;
  v11 = 3000.0f;
  v12 = 5250.0f;
  v13 = -1600.0f;
  t->at<f32>(216) = t->at<f32>(216) + t->at<f32>(228);
  t->at<f32>(228) = t->at<f32>(228) + (f32)v10;
  t->at<f32>(220) = (f32)v13 * (f32)((f32)((f32)v11 - t->at<f32>(216)) / (f32)v12);
  v14 = t->at<f32>(216);
  if ( v14 < v11 )
  {
LABEL_8:
    trans_matrix2(t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), P(&t->at<u8>(136)));
    v16 = t->at<s16>(40);
    if ( v16 == 1962 )
    {
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 1.0f;
        t->at<u32>(480) = 842203135;
        t->at<u32>(476) = 255;
        t->at<u32>(472) = 255;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 20;
      }
      { sp3d_type01_move(P(t), P((gc<u8>(0x803A63B8)))); return; }
    }
    else if ( v16 < 1962 )
    {
      if ( v16 == 1959 )
      {
        if ( !t->at<u8>(24) )
        {
          v17 = 0.0f;
          t->at<f32>(76) = -0.1f;
          t->at<f32>(488) = v17;
          t->at<f32>(484) = v17;
          t->at<f32>(480) = v17;
          t->at<f32>(476) = v17;
          t->at<f32>(472) = v17;
          t->at<f32>(468) = v17;
        }
        { mdl_type05_move(P(t), P((gc<u8>(0x803A63B8)))); return; }
      }
      else if ( v16 >= 1959 )
      {
        if ( !t->at<u8>(24) )
        {
          v18 = 0.0f;
          t->at<f32>(488) = 0.0f;
          t->at<f32>(484) = v18;
          t->at<f32>(480) = v18;
          t->at<f32>(476) = v18;
          t->at<f32>(472) = v18;
          t->at<f32>(468) = v18;
        }
        { sp3d_type03_move(P(t), P((gc<u8>(0x803A63B8)))); return; }
      }
    }
    return;
  }
  if ( t->at<u16>(40) == 1959 )
    make_efc(209, 0, 0, 0, P((s32)t), v14, -10.0f, t->at<f32>(224), 1.0f);
  return kill_task(P(t));
}

// 8019B568 eparts1407_move__FP7task_st
void eparts1407_move(task_st* t) {
    s32 v2 = 0;
    s32 v4 = 0;
    f64 v5 = 0;

  v2 = t->at<u32>(200);
  if ( !t->at<u8>(25) )
  {
    t->at<u16>(206) = P(t->at<u32>(196));
    if ( t->at<u16>(206) )
      t->at<u32>(332) = 8;
    else
      t->at<u32>(332) = 16;
    t->at<u16>(42) |= 2u;
    ++t->at<u8>(25);
  }
  mul_matrix( P(t->at<u32>(184)), P((u8*)(mem<u32>(v2 + 48) + 48 * t->at<u32>(332) + 3864)), P(&t->at<u8>(88)));
  rot_trans_vect(P((gc<u8>(0x803A64F8) + 1 * (12 * t->at<s16>(206)))), P(&t->at<u8>(216)), P(&t->at<u8>(88)));
  trans_matrix2(t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), P(&t->at<u8>(136)));
  v4 = t->at<s16>(40);
  if ( v4 == 1958 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 1.0f;
      t->at<u32>(480) = 842203135;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x803A63B8)))); return; }
  }
  else if ( v4 == 1957 )
  {
    if ( !t->at<u8>(24) )
    {
      v5 = 0.0f;
      t->at<f32>(488) = 0.0f;
      t->at<f32>(484) = v5;
      t->at<f32>(480) = v5;
      t->at<f32>(476) = v5;
      t->at<f32>(472) = v5;
      t->at<f32>(468) = v5;
    }
    { sp3d_type03_move(P(t), P((gc<u8>(0x803A63B8)))); return; }
  }
  return;
}

// 8019B6D4 eparts1397_move__FP7task_st
void eparts1397_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;

  if ( t->at<u32>(196) )
  {
    if ( !t->at<u8>(25) )
    {
      if ( t->at<u16>(40) == 1948 )
        t->at<u32>(192) = P(set_efc_loop(30, 0x80000000));
      t->at<u32>(192) = P(set_efc_loop(60, 0x80000000));
      ++t->at<u8>(25);
    }
    result = t->at<u32>(196);
    v3 = mem<u32>(result);
    if ( mem<u32>(result) == 2 )
      return kill_task(P(t));
    if ( mem<s32>(result) < 2 )
    {
      if ( !v3 )
        return;
      if ( v3 >= 0 )
        t->at<u16>(210) = 0;
      goto LABEL_17;
    }
    if ( v3 < 4 )
    {
      t->at<u16>(210) += 3;
      if ( t->at<s16>(210) > 100 )
        return kill_task(P(t));
    }
  }
LABEL_17:
  result = t->at<s16>(40);
  switch ( t->at<u16>(40) )
  {
    case 0x79B:
      { mdl_type03_move(P(t), P((gc<u8>(0x803A63B8)))); return; }
    case 0x79C:
    case 0x79D:
    case 0x7A0:
      t->at<u16>(42) |= 1u;
      { mdl_type01_move(P(t), P((gc<u8>(0x803A63B8)))); return; }
    case 0x79E:
      { mdl_type01_move(P(t), P((gc<u8>(0x803A63B8)))); return; }
    case 0x79F:
      if ( !t->at<u8>(24) )
      {
        v4 = 0.0f;
        t->at<f32>(76) = -0.1f;
        v5 = -1.0f;
        t->at<f32>(488) = v4;
        v6 = -10.0f;
        t->at<f32>(484) = v4;
        t->at<f32>(480) = v5;
        t->at<f32>(476) = v4;
        t->at<f32>(472) = v4;
        t->at<f32>(468) = v6;
        t->at<u32>(80) = 145;
      }
      { mdl_type05_move(P(t), P((gc<u8>(0x803A63B8)))); return; }
    case 0x7A1:
    case 0x7A2:
      if ( !t->at<u8>(24) )
      {
        v7 = 0.0f;
        v8 = -1.0f;
        t->at<f32>(488) = 0.0f;
        v9 = -10.0f;
        t->at<f32>(484) = v7;
        t->at<f32>(480) = v8;
        t->at<f32>(476) = v7;
        t->at<f32>(472) = v7;
        t->at<f32>(468) = v9;
        t->at<u32>(80) = 145;
      }
      { sp3d_type03_move(P(t), P((gc<u8>(0x803A63B8)))); return; }
    case 0x7A3:
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 1.0f;
        t->at<u32>(480) = 842203135;
        t->at<u32>(476) = 255;
        t->at<u32>(472) = 255;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 20;
      }
      goto LABEL_26;
    case 0x7A4:
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 1.0f;
        t->at<u32>(480) = 1681063935;
        t->at<u32>(476) = 255;
        t->at<u32>(472) = 255;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 20;
      }
LABEL_26:
      result = sp3d_type01_move(P(t), P((gc<u8>(0x803A63B8))));
      break;
    default:
      return;
  }
  return;
}

// 8019B96C effect278_move__FP7task_st
void effect278_move(task_st* t) {
    alignas(8) u8 frame_[64] = {};  // original stack layout
    f32 (&v17)[4] = *reinterpret_cast<f32 (*)[4]>(frame_ + 8);
    f64& v18 = *reinterpret_cast<f64*>(frame_ + 24);
    s64& v19 = *reinterpret_cast<s64*>(frame_ + 32);
    s64& v20 = *reinterpret_cast<s64*>(frame_ + 40);
    s64& v21 = *reinterpret_cast<s64*>(frame_ + 48);
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    u32 v6 = 0;
    u32 v7 = 0;
    f64 v8 = 0;
    u8* v9 = nullptr;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    f64 v13 = 0;
    u8* v14 = nullptr;
    u8* v15 = nullptr;
    s32 v16 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803A5748))), P(&t->at<u8>(260)));
      t->at<u32>(32) = 1;
      ++t->at<u8>(24);
    }
    do
    {
      if ( t->at<u16>(266) )
        return kill_task(P(t));
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        v3 = t->at<s16>(282);
        if ( v3 == 32 )
        {
          result = b_set_camera_vibration(result, t->at<u16>(272), t->at<u16>(274));
        }
        else if ( (u16)v3 )
        {
          if ( v3 == 1 )
          {
            v10 = t->at<s16>(272);
            v11 = t->at<s16>(274);
            v18 = t->at<s16>(278) ^ 0x80000000;
            v12 = t->at<s16>(276);
            v20 = v11 ^ 0x80000000;
            v13 = t->at<f32>(56);
            v14 = P(t->at<u32>(184));
            v21 = v10 ^ 0x80000000;
            v15 = P(t->at<u32>(200));
            v19 = (u32)(v12 ^ 0x80000000);
            make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v21)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v20)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v19)) ^ 0x80000000)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v18)) ^ 0x80000000)) / 100.0f) * (f32)v13), P(v14), nullptr, P(v15), P(t));
          }
        }
        else
        {
          v4 = t->at<s16>(272);
          v5 = t->at<s16>(274);
          v21 = (u32)(t->at<s16>(278) ^ 0x80000000);
          v7 = t->at<s16>(276) ^ 0x80000000;
          v18 = v4 ^ 0x80000000;
          v6 = v5 ^ 0x80000000;
          v8 = t->at<f32>(56);
          v9 = P(t->at<u32>(184));
          v19 = (u32)(v6);
          v20 = (u32)(v7);
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v18)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v19)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v20)) ^ 0x80000000)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v21)) ^ 0x80000000)) / 100.0f) * (f32)v8), P(v9), P((s32*)t->at<s16>(280)), P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(270) = -1;
      }
    }
    while ( t->at<u16>(264) );
    v16 = t->at<s16>(268);
    if ( v16 >= 34 && v16 <= 119 )
    {
      result = t->at<u32>(32);
      t->at<u32>(32) = P(result - 1);
      if ( result <= 0 )
      {
        t->at<u32>(32) = P(game_rand() % 15 + 5);
        unit_matrix(P(&t->at<u8>(136)));
        trans_matrix(0.0f, -1600.0f, -750.0f, P(&t->at<u8>(136)));
        mul_matrix(P(t->at<u32>(184)), P(&t->at<u8>(136)), P(&t->at<u8>(136)));
        unit_vector3d(P((u8*)v17));
        rot_trans_vect(P((u8*)v17), P((u8*)v17), P(&t->at<u8>(136)));
        { make_particle( 2581, v17[0], v17[1], v17[2], 1.0f, P(&t->at<u8>(136)), nullptr, nullptr, P(t)); return; }
      }
    }
  }
  return;
}

// 8019BC28 eparts1423_move__FP7task_st
void eparts1423_move(task_st* t) {
    alignas(8) u8 frame_[64] = {};  // original stack layout
    f32 (&v23)[4] = *reinterpret_cast<f32 (*)[4]>(frame_ + 8);
    f64& v24 = *reinterpret_cast<f64*>(frame_ + 24);
    f64& v25 = *reinterpret_cast<f64*>(frame_ + 32);
    u8* v2 = nullptr;
    f32* v3 = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;
    u32* v6 = nullptr;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    f64 v13 = 0;
    s32 v14 = 0;
    f64 v15 = 0;
    f64 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    char* v20 = nullptr;
    s32 v21 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = P(a1 + 332);
  v3 = P(mem<u32>(a1 + 200));
  v4 = mem<u32>(mem<u32>(a1 + 196));
  if ( v4 != 1 )
  {
    if ( v4 >= 1 )
    {
      if ( v4 < 3 )
        return kill_task(P(a1));
    }
    else if ( v4 >= 0 )
    {
      return;
    }
  }
  v5 = (s8)mem<u8>(a1 + 25);
  if ( v5 == 2 )
  {
    if ( v4 == 3 )
    {
      mem<u16>(a1 + 42) |= 2u;
      v6 = P(mem<u32>(a1 + 184));
      v7 = mem<u32>(v6 + (1));
      mem<u32>(a1 + 136) = P(mem<u32>(v6));
      mem<u32>(a1 + 140) = P(v7);
      v8 = mem<u32>(v6 + (3));
      mem<u32>(a1 + 144) = P(mem<u32>(v6 + (2)));
      mem<u32>(a1 + 148) = P(v8);
      v9 = mem<u32>(v6 + (5));
      mem<u32>(a1 + 152) = P(mem<u32>(v6 + (4)));
      mem<u32>(a1 + 156) = P(v9);
      v10 = mem<u32>(v6 + (7));
      mem<u32>(a1 + 160) = P(mem<u32>(v6 + (6)));
      mem<u32>(a1 + 164) = P(v10);
      v11 = mem<u32>(v6 + (9));
      mem<u32>(a1 + 168) = P(mem<u32>(v6 + (8)));
      mem<u32>(a1 + 172) = P(v11);
      v12 = mem<u32>(v6 + (11));
      mem<u32>(a1 + 176) = P(mem<u32>(v6 + (10)));
      mem<u32>(a1 + 180) = P(v12);
      unit_matrix(P(a1 + 88));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
      mul_matrix(P(&t->at<u8>(136)), P(&t->at<u8>(88)), P(&t->at<u8>(136)));
      v13 = 0.0f;
      t->at<f32>(52) = 0.0f;
      t->at<f32>(48) = v13;
      t->at<f32>(44) = v13;
      unit_vector3d(P((u8*)v23));
      rot_trans_vect(P((u8*)v23), P(&t->at<u8>(216)), P(&t->at<u8>(136)));
      trans_matrix2(t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), P(&t->at<u8>(136)));
      t->at<u32>(36) = 20;
      unit_vector3d(P((u8*)v23));
      rot_trans_vect(P((u8*)v23), P((u8*)v23), P(t->at<u32>(184)));
      v14 = t->at<u32>(36);
      v15 = mem<f32>(v3);
      v24 = v14 ^ 0x80000000;
      t->at<f32>(228) = (f32)((f32)v15 - v23[0]) / (f32)((f64)(s32)(((u32)(s64)(v24)) ^ 0x80000000));
      v17 = (f32)(mem<f32>(v3 + (2)) - v23[2]);
      v25 = t->at<u32>(36) ^ 0x80000000;
      t->at<f32>(236) = (f32)v17 / (f32)((f64)(s32)(((u32)(s64)(v25)) ^ 0x80000000));
      ++t->at<u8>(25);
    }
  }
  else if ( v5 >= 2 )
  {
    if ( v5 < 4 )
    {
      v18 = mem<u32>(a1 + 36);
      t->at<u32>(36) = P(v18 - 1);
      if ( v18 <= 0 )
        return kill_task(P(t));
      v19 = t->at<s16>(40);
      if ( v19 == 1973 || v19 == 1974 )
      {
        t->at<f32>(216) = t->at<f32>(216) + t->at<f32>(228);
        t->at<f32>(224) = t->at<f32>(224) + t->at<f32>(236);
      }
      else if ( t->at<s32>(36) <= 10 )
      {
        t->at<u32>(32) += 10;
        if ( t->at<s32>(32) > 100 )
          t->at<u32>(32) = 100;
      }
      trans_matrix2(t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), P(&t->at<u8>(136)));
    }
  }
  else if ( mem<u8>(a1 + 25) )
  {
    if ( v5 >= 0 )
    {
      mem<u32>(a1 + 32) -= 3;
      if ( mem<s32>(a1 + 32) <= 0 )
      {
        mem<u32>(a1 + 32) = 0;
        ++mem<u8>(a1 + 25);
      }
    }
  }
  else
  {
    mem<u32>(a1 + 192) = P(set_efc_loop(0, 0x80000000));
    t->at<u32>(32) = 100;
    ++t->at<u8>(25);
  }
  t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803A6C68))), t->at<u16>(40)));
  v20 = P((char*)(gc<u8>(0x803A6C68)) + 20 * t->at<s16>(496));
  mem<u16>(v2) = mem<u16>(v20);
  at<u16>(v2, 2) = P(mem<u16>(reinterpret_cast<u8*>(v20) + 2));
  at<u32>(v2, 4) = P(mem<u32>(reinterpret_cast<u8*>(v20) + 4));
  at<u32>(v2, 8) = P(mem<u32>(reinterpret_cast<u8*>(v20) + 8));
  at<u32>(v2, 12) = P(mem<u32>(reinterpret_cast<u8*>(v20) + 12));
  at<u32>(v2, 16) = P(mem<u32>(reinterpret_cast<u8*>(v20) + 16));
  at<u32>(v2, 4) = P(set_rgba(mem<u32>((u32)((gc<u8>(0x803A6C68))) + 4 * (5 * t->at<s16>(496) + 1)), P(t->at<u32>(32))));
  a1 = P((u32)get_set_no(P(v2), t->at<u16>(40)));
  t->at<u16>(496) = P((u16)a1);
  v21 = t->at<s16>(40);
  if ( v21 == 1975 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 0.5f;
      t->at<u32>(484) = 20;
    }
    t->at<u32>(480) = P(set_rgba(0xC8FAFFFF, P(t->at<u32>(32))));
    t->at<u32>(476) = P(set_rgba(0x1450FFFFu, P(t->at<u32>(32))));
    t->at<u32>(472) = P(set_rgba(0x1450FFFFu, P(t->at<u32>(32))));
    t->at<u32>(468) = P(set_rgba(0xFFu, P(t->at<u32>(32))));
    { sp3d_type01_move(P(t), P(v2)); return; }
  }
  else if ( v21 >= 1975 )
  {
    if ( v21 < 1977 )
    {
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 0.5f;
        t->at<u32>(484) = 20;
      }
      t->at<u32>(480) = P(set_rgba(0xFAFAF0FF, P(t->at<u32>(32))));
      t->at<u32>(476) = P(set_rgba(0xFAA032FF, P(t->at<u32>(32))));
      t->at<u32>(472) = P(set_rgba(0xFAA032FF, P(t->at<u32>(32))));
      t->at<u32>(468) = P(set_rgba(0xFFu, P(t->at<u32>(32))));
      { sp3d_type01_move(P(t), P(v2)); return; }
    }
  }
  else if ( v21 >= 1973 )
  {
    { mdl_type02_move(P(t), P(v2)); return; }
  }
  return;
}

// 8019C0FC eparts1418_move__FP7task_st
void eparts1418_move(task_st* t) {
    s32 v1 = 0;

  v1 = t->at<s16>(40);
  if ( v1 == 1969 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 0.8f;
      t->at<u32>(480) = 255;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = -6931201;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x803A6C68)))); return; }
  }
  if ( v1 >= 1969 )
  {
    if ( v1 == 1972 )
    {
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 0.5f;
        t->at<u32>(480) = 340852735;
        t->at<u32>(476) = 340852735;
        t->at<u32>(472) = 340852735;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 20;
      }
    }
    else
    {
      if ( v1 >= 1972 )
        return;
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 0.8f;
        t->at<u32>(480) = -1281;
        t->at<u32>(476) = -7586561;
        t->at<u32>(472) = -7586561;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 20;
      }
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x803A6C68)))); return; }
  }
  if ( v1 >= 1968 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 0.8f;
      t->at<u32>(480) = 255;
      t->at<u32>(476) = -6270721;
      t->at<u32>(472) = -6270721;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { mdl_type04_move(P(t), P((gc<u8>(0x803A6C68)))); return; }
  }
  return;
}

// 8019C264 eparts1413_move__FP7task_st
void eparts1413_move(task_st* t) {
    s32 v1 = 0;

  v1 = t->at<s16>(40);
  if ( v1 == 1964 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 0.8f;
      t->at<u32>(480) = 255;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = -6931201;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x803A6C68)))); return; }
  }
  if ( v1 >= 1964 )
  {
    if ( v1 == 1967 )
    {
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 0.5f;
        t->at<u32>(480) = 340852735;
        t->at<u32>(476) = 340852735;
        t->at<u32>(472) = 340852735;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 20;
      }
    }
    else
    {
      if ( v1 >= 1967 )
        return;
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 0.8f;
        t->at<u32>(480) = -1281;
        t->at<u32>(476) = -7586561;
        t->at<u32>(472) = -7586561;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 20;
      }
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x803A6C68)))); return; }
  }
  if ( v1 >= 1963 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 0.8f;
      t->at<u32>(480) = 255;
      t->at<u32>(476) = -6270721;
      t->at<u32>(472) = -6270721;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { mdl_type04_move(P(t), P((gc<u8>(0x803A6C68)))); return; }
  }
  return;
}

// 8019C3CC effect279_move__FP7task_st
void effect279_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    f64 v4 = 0;

  result = (s32)(gc<u8>(0x803A6538));
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      v3 = t->at<s16>(40);
      switch ( v3 )
      {
        case 279:
          set_seq3(P((gc<u8>(0x803A6538))), P(&t->at<u8>(260)));
          break;
        case 280:
          set_seq3(P((gc<u8>(0x803A65F8))), P(&t->at<u8>(260)));
          break;
        case 402:
          set_seq3(P((gc<u8>(0x803A6678))), P(&t->at<u8>(260)));
          break;
      }
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( !t->at<u16>(282) )
        {
          v4 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(274))), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(t->at<s16>(278))) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    return kill_task(P(t));
  }
  return;
}

// 8019C54C eparts1432_move__FP7task_st
void eparts1432_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;

  if ( !t->at<u8>(25) )
  {
    if ( g_dispMode >= 2 )
      t->at<u16>(42) |= 0x80u;
    t->at<u32>(192) = P(set_efc_loop(0, 0x80000000));
    ++t->at<u8>(25);
  }
  result = t->at<u32>(196);
  v3 = mem<u32>(result);
  if ( mem<u32>(result) == 2 )
    return kill_task(P(t));
  if ( mem<s32>(result) >= 2 )
  {
    if ( v3 < 4 )
    {
      result = t->at<s16>(210);
      t->at<u16>(210) = P(result + 5);
      if ( t->at<s16>(210) > 100 )
        t->at<u16>(210) = 100;
    }
  }
  else
  {
    if ( !v3 )
      return;
    if ( v3 >= 0 )
      t->at<u16>(210) = 0;
  }
  v4 = t->at<s16>(40);
  if ( v4 == 1987 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 1.0f;
      t->at<u32>(480) = -1;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x803A7420)))); return; }
  }
  if ( v4 >= 1987 )
  {
    if ( v4 >= 1989 )
      return;
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 1.0f;
      t->at<u32>(480) = -6946561;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x803A7420)))); return; }
  }
  if ( v4 >= 1982 )
    { mdl_type03_move(P(t), P((gc<u8>(0x803A7420)))); return; }
  return;
}

// 8019C6F4 effect282_move__FP7task_st
void effect282_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 i = 0;

  v3 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount || g_dispMode >= 2 )
  {
    v4 = (s8)t->at<u8>(24);
    if ( v4 == 10 )
    {
      return kill_task(P(t));
    }
    else
    {
      if ( v4 < 10 && !t->at<u8>(24) )
      {
        for ( i = 0; i < 7; ++i )
          make_eparts( i + 1982, 0.0f, 0.0f, 0.0f, 1.0f, P(&t->at<u8>(228)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
        ++t->at<u8>(24);
      }
      t->at<u32>(216) = P(mem<s16>(gc<u8>(0x803A74AC)));
      t->at<u32>(220) = P(mem<s16>(gc<u8>(0x803A74AE)));
      t->at<u32>(224) = P(mem<s16>(gc<u8>(0x803A74B0)));
      mul_matrix( P(t->at<u32>(184)), P((u8*)(mem<u32>(v3 + 48) + 48 * t->at<u32>(216) + 792)), P(&t->at<u8>(136)));
      mul_matrix( P(&t->at<u8>(136)), P((u8*)(mem<u32>(v3 + 4 * t->at<u32>(220) + 52) + 48 * t->at<u32>(224) + 792)), P(&t->at<u8>(228)));
      result = t->at<u32>(196);
      if ( mem<u32>(result) == 2 )
        t->at<u8>(24) = 10;
    }
  }
  return;
}
