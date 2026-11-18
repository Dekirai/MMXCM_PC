// ef314.o, ef315.o, ef316.o, ef317.o, ef319.o, ef321.o, ef323.o, ef325.o, ef327.o, ef329.o, ef330.o, ef331.o, ef332.o, ef333.o, ef334.o, ef335.o, ef336.o, ef337.o, ef338.o, ef339.o, ef340.o, ef341.o, ef344.o, ef345.o, ef346.o, ef347.o, ef348.o, ef365.o, ef367.o, ef369.o, ef370.o, ef371.o, ef372.o, ef373.o, ef374.o, ef377.o, ef378.o, ef379.o, ef380.o, ef381.o, ef383.o, ef384.o, ef385.o, ef386.o, ef387.o, ef388.o, ef389.o, ef390.o, ef391.o, ef392.o, ef393.o, ef396.o, ef397.o, ef398.o: draft translation, see work/tools/dec2cpp.py.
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

// 80180584 eparts1446_move__FP7task_st
void eparts1446_move(task_st* t) {
    u8* v1 = nullptr;
    u32* v3 = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 result = 0;
    f64 v12 = 0;

  if ( !t->at<u8>(24) )
  {
    v3 = P(t->at<u32>(196));
    if ( v3 )
    {
      t->at<u8>(28) = P(mem<u32>(v3));
    }
    else
    {
      v4 = game_rand();
      t->at<u8>(28) = P(rol32((v4 << 30) - ((u32)v4 >> 31), 2) + (v4 < 0));
    }
    t->at<u32>(32) = 0;
  }
  v5 = (s8)t->at<u8>(28);
  if ( v5 == 2 )
  {
    if ( !t->at<u8>(24) )
      t->at<f32>(60) = 0.7f;
    v7 = t->at<u32>(32);
    t->at<u32>(32) = P(v7 + 1);
    if ( v7 == 49 )
    {
      t->at<u16>(268) = 39;
    }
    else if ( t->at<u32>(32) == 100 )
    {
      t->at<u16>(268) = 39;
    }
    v1 = P((u8*)(gc<u8>(0x803832B0)));
  }
  else if ( v5 >= 2 )
  {
    if ( v5 == 4 )
    {
      if ( !t->at<u8>(24) )
        t->at<f32>(60) = 2.25f;
      v9 = t->at<u32>(32);
      t->at<u32>(32) = P(v9 + 1);
      if ( v9 == 49 )
      {
        t->at<u16>(268) = 39;
      }
      else
      {
        v10 = t->at<u32>(32);
        if ( v10 == 100 )
        {
          t->at<u16>(268) = 39;
        }
        else if ( v10 == 150 )
        {
          t->at<u16>(268) = 39;
        }
      }
      v1 = P((u8*)(gc<u8>(0x80383490)));
    }
    else if ( v5 < 4 )
    {
      if ( !t->at<u8>(24) )
        t->at<f32>(60) = 1.0f;
      v8 = t->at<u32>(32);
      t->at<u32>(32) = P(v8 + 1);
      if ( v8 == 69 )
        t->at<u16>(268) = 39;
      v1 = P((u8*)(gc<u8>(0x803833A0)));
    }
  }
  else if ( t->at<u8>(28) )
  {
    if ( v5 >= 0 )
    {
      if ( !t->at<u8>(24) )
        t->at<f32>(60) = 0.5f;
      v6 = t->at<u32>(32);
      t->at<u32>(32) = P(v6 + 1);
      if ( v6 == 69 )
        t->at<u16>(268) = 20;
      v1 = P((u8*)(gc<u8>(0x803831C0)));
    }
  }
  else
  {
    if ( !t->at<u8>(24) )
      t->at<f32>(60) = 0.5f;
    v1 = P((u8*)(gc<u8>(0x803831C0)));
  }
  result = t->at<s16>(40);
  switch ( t->at<u16>(40) )
  {
    case 0x7CC:
      { mdl_type00_move(P(t), P(v1)); return; }
    case 0x7CD:
      if ( !t->at<u8>(24) )
      {
        v12 = 0.05f;
        t->at<f32>(72) = 0.05f;
        t->at<f32>(76) = v12;
      }
      { mdl_type00_move(P(t), P(v1)); return; }
    case 0x7CE:
      if ( !t->at<u8>(24) )
        t->at<f32>(76) = 0.15f;
      { mdl_type00_move(P(t), P(v1)); return; }
    case 0x7CF:
    case 0x7D0:
      { mdl_type03_move(P(t), P(v1)); return; }
    case 0x7D1:
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 0.8f;
        t->at<u32>(480) = 255;
        t->at<u32>(476) = -10218241;
        t->at<u32>(472) = -10218241;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 20;
      }
      { mdl_type04_move(P(t), P(v1)); return; }
    case 0x7D2:
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 0.7f;
        t->at<u32>(480) = 255;
        t->at<u32>(476) = 255;
        t->at<u32>(472) = -10218241;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 20;
      }
      { mdl_type04_move(P(t), P(v1)); return; }
    case 0x7D3:
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 0.8f;
        t->at<u32>(480) = 255;
        t->at<u32>(476) = 255;
        t->at<u32>(472) = -10218241;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 20;
      }
      { mdl_type04_move(P(t), P(v1)); return; }
    case 0x7D4:
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 0.9f;
        t->at<u32>(480) = 255;
        t->at<u32>(476) = 255;
        t->at<u32>(472) = -10218241;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 20;
      }
      { mdl_type04_move(P(t), P(v1)); return; }
    case 0x7D5:
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 0.8f;
        t->at<u32>(480) = -1281;
        t->at<u32>(476) = -10218241;
        t->at<u32>(472) = -10218241;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 20;
      }
      goto LABEL_69;
    case 0x7D6:
    case 0x7D7:
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 0.8f;
        t->at<u32>(480) = -1281;
        t->at<u32>(476) = -10218241;
        t->at<u32>(472) = -10218241;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 20;
      }
LABEL_69:
      result = sp3d_type01_move(P(t), P(v1));
      break;
    default:
      return;
  }
  return;
}

// 801809C4 effect314_move__FP7task_st
void effect314_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x80382620))), P(&t->at<u8>(260)));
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

// 80180B04 eparts1462_move__FP7task_st
void eparts1462_move(task_st* t) {
    s32 v1 = 0;

  v1 = t->at<s16>(40);
  if ( v1 < 2015 && v1 >= 2012 )
    { mdl_type00_move(P(t), P((gc<u8>(0x80383720)))); return; }
  return;
}

// 80180B44 effect315_move__FP7task_st
void effect315_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803835B0))), P(&t->at<u8>(260)));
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
          if ( v3 == 1 )
          {
            v5 = t->at<s16>(278) ^ 0x80000000;
            v7 = t->at<s16>(274) ^ 0x80000000;
            v9 = t->at<s16>(272) ^ 0x80000000;
            result = make_efc( result, P(t->at<u32>(184)), 0, P(t->at<u32>(200)), P((s32)t), (f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)));
          }
        }
        else
        {
          v8 = t->at<s16>(278) ^ 0x80000000;
          v6 = t->at<s16>(274) ^ 0x80000000;
          v4 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P(t->at<u32>(200)), P(t));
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

// 80180D1C eparts1465_move__FP7task_st
void eparts1465_move(task_st* t) {
  if ( t->at<u16>(40) == 2015 )
  {
    t->at<u16>(42) |= 2u;
    { mdl_type00_move(P(t), P((gc<u8>(0x803837E0)))); return; }
  }
  return;
}

// 80180D60 effect316_move__FP7task_st
void effect316_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x80383760))), P(&t->at<u8>(260)));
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

// 80180EA0 eparts1466_move__FP7task_st
void eparts1466_move(task_st* t) {
    s32 v1 = 0;

  v1 = t->at<s16>(40);
  if ( v1 == 2018 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 0.5f;
      t->at<u32>(480) = 255;
      t->at<u32>(476) = -7591681;
      t->at<u32>(472) = -7591681;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x80383CF8)))); return; }
  }
  if ( v1 >= 2018 )
  {
    if ( v1 >= 2021 )
      return;
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 0.8f;
      t->at<u32>(480) = -1;
      t->at<u32>(476) = -7591681;
      t->at<u32>(472) = -7591681;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x80383CF8)))); return; }
  }
  if ( v1 >= 2016 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 0.5f;
      t->at<u32>(480) = 255;
      t->at<u32>(476) = -7591681;
      t->at<u32>(472) = -7591681;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { mdl_type04_move(P(t), P((gc<u8>(0x80383CF8)))); return; }
  }
  return;
}

// 80180FBC effect317_move__FP7task_st
void effect317_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803837F8))), P(&t->at<u8>(260)));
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

// 801810FC eparts1481_move__FP7task_st
void eparts1481_move(task_st* t) {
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
  if ( v4 != 2033 )
  {
    if ( v4 >= 2033 )
    {
      if ( v4 >= 2035 )
        return;
    }
    else if ( v4 < 2031 )
    {
      return;
    }
    { mdl_type00_move(P(t), P((gc<u8>(0x80383EB0)))); return; }
  }
  if ( !t->at<u8>(24) )
  {
    t->at<f32>(488) = 1.0f;
    t->at<u32>(480) = -6946561;
    t->at<u32>(476) = 255;
    t->at<u32>(472) = 255;
    t->at<u32>(468) = 255;
    t->at<u32>(484) = 20;
  }
  { sp3d_type01_move(P(t), P((gc<u8>(0x80383EB0)))); return; }
}

// 80181228 effect319_move__FP7task_st
void effect319_move(task_st* t) {
    s32 result = 0;
    u8* v3 = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;
    u8* v6 = nullptr;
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
        if ( at<u16>(v3, 16) == 319 )
          at<u16>(v3, 182) = 0;
        else
          at<u16>(v3, 182) = 2;
        make_eparts( 2031, 0.0f, 0.0f, 0.0f, 1.0f, P(v3 + 268), P(mem<u32>(reinterpret_cast<u8*>(v3) + 172)), P(mem<u32>(reinterpret_cast<u8*>(v3) + 176)), P(t));
        make_eparts( 2032, 0.0f, 0.0f, 0.0f, 1.0f, P(v3 + 268), P(mem<u32>(reinterpret_cast<u8*>(v3) + 172)), P(mem<u32>(reinterpret_cast<u8*>(v3) + 176)), P(t));
        make_eparts( 2033, 0.0f, 0.0f, 0.0f, 1.0f, P(v3 + 268), P(mem<u32>(reinterpret_cast<u8*>(v3) + 172)), P(mem<u32>(reinterpret_cast<u8*>(v3) + 176)), P(t));
        make_eparts( 2034, 0.0f, 0.0f, 0.0f, 1.0f, P(v3 + 316), P(mem<u32>(reinterpret_cast<u8*>(v3) + 172)), P(mem<u32>(reinterpret_cast<u8*>(v3) + 176)), P(t));
        ++*v3;
      }
      v6 = P(v3);
      for ( i = 0; i < 2; ++i )
      {
        at<u32>(v3, 204) = P(mem<s16>(gc<u8>(0x80383F00) + 2 * (10 * at<s16>(v3, 182) + 10 * i)));
        at<u32>(v3, 208) = P(mem<s16>(gc<u8>(0x80383F00) + 2 * (10 * at<s16>(v3, 182) + 1 + 10 * i)));
        at<u32>(v3, 212) = P(mem<s16>(gc<u8>(0x80383F00) + 2 * (10 * at<s16>(v3, 182) + 2 + 10 * i)));
        mul_matrix( P(mem<u32>(reinterpret_cast<u8*>(v3) + 160)), P((u8*)(mem<u32>(v4 + 48) + 48 * at<u32>(v3, 204) + 792)), P(v3 + 112));
        mul_matrix( P(v3 + 112), P((u8*)(mem<u32>(v4 + 4 * at<u32>(v3, 208) + 52) + 48 * at<u32>(v3, 212) + 792)), P(v6 + 268));
        v6 += 48;
      }
      result = at<u32>(v3, 172);
      if ( mem<u32>(result) == 2 )
        *v3 = 10;
    }
  }
  return;
}

// 80181440 eparts1485_move__FP7task_st
void eparts1485_move(task_st* t) {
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
  if ( v4 < 2039 && v4 >= 2035 )
    { mdl_type00_move(P(t), P((gc<u8>(0x80384130)))); return; }
  return;
}

// 80181514 effect321_move__FP7task_st
void effect321_move(task_st* t) {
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
        t->at<u16>(206) = P(t->at<u16>(40) != 321);
        for ( i = 0; i < 4; ++i )
          make_eparts( i + 2035, 0.0f, 0.0f, 0.0f, 1.0f, P(&t->at<u8>(292)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
        ++t->at<u8>(24);
      }
      t->at<u32>(228) = P(mem<s16>(gc<u8>(0x80384180) + 2 * (10 * t->at<s16>(206))));
      t->at<u32>(232) = P(mem<s16>(gc<u8>(0x80384180) + 2 * (10 * t->at<s16>(206) + 1)));
      t->at<u32>(236) = P(mem<s16>(gc<u8>(0x80384180) + 2 * (10 * t->at<s16>(206) + 2)));
      mul_matrix( P(t->at<u32>(184)), P((u8*)(mem<u32>(v3 + 48) + 48 * t->at<u32>(228) + 792)), P(&t->at<u8>(136)));
      mul_matrix( P(&t->at<u8>(136)), P((u8*)(mem<u32>(v3 + 4 * t->at<u32>(232) + 52) + 48 * t->at<u32>(236) + 792)), P(&t->at<u8>(292)));
      result = t->at<u32>(196);
      if ( mem<u32>(result) == 2 )
        t->at<u8>(24) = 10;
    }
  }
  return;
}

// 801816B0 eparts1489_move__FP7task_st
void eparts1489_move(task_st* t) {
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
  if ( v4 != 2041 )
  {
    if ( v4 >= 2041 )
    {
      if ( v4 >= 2043 )
        return;
    }
    else if ( v4 < 2039 )
    {
      return;
    }
    { mdl_type00_move(P(t), P((gc<u8>(0x803842F8)))); return; }
  }
  if ( !t->at<u8>(24) )
  {
    t->at<f32>(488) = 1.0f;
    t->at<u32>(480) = 3342335;
    t->at<u32>(476) = 255;
    t->at<u32>(472) = 255;
    t->at<u32>(468) = 255;
    t->at<u32>(484) = 20;
  }
  { sp3d_type01_move(P(t), P((gc<u8>(0x803842F8)))); return; }
}

// 801817DC effect323_move__FP7task_st
void effect323_move(task_st* t) {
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
        t->at<u16>(206) = P(t->at<u16>(40) != 323);
        for ( i = 0; i < 4; ++i )
          make_eparts( i + 2039, 0.0f, 0.0f, 0.0f, 1.0f, P(&t->at<u8>(292)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
        ++t->at<u8>(24);
      }
      t->at<u32>(228) = P(mem<s16>(gc<u8>(0x80384348) + 2 * (10 * t->at<s16>(206))));
      t->at<u32>(232) = P(mem<s16>(gc<u8>(0x80384348) + 2 * (10 * t->at<s16>(206) + 1)));
      t->at<u32>(236) = P(mem<s16>(gc<u8>(0x80384348) + 2 * (10 * t->at<s16>(206) + 2)));
      mul_matrix( P(t->at<u32>(184)), P((u8*)(mem<u32>(v3 + 48) + 48 * t->at<u32>(228) + 792)), P(&t->at<u8>(136)));
      mul_matrix( P(&t->at<u8>(136)), P((u8*)(mem<u32>(v3 + 4 * t->at<u32>(232) + 52) + 48 * t->at<u32>(236) + 792)), P(&t->at<u8>(292)));
      result = t->at<u32>(196);
      if ( mem<u32>(result) == 2 )
        t->at<u8>(24) = 10;
    }
  }
  return;
}

// 80181978 eparts1493_move__FP7task_st
void eparts1493_move(task_st* t) {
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
  if ( v4 < 2047 && v4 >= 2043 )
    { mdl_type00_move(P(t), P((gc<u8>(0x80384550)))); return; }
  return;
}

// 80181A4C effect325_move__FP7task_st
void effect325_move(task_st* t) {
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
        t->at<u16>(206) = P(t->at<u16>(40) != 325);
        for ( i = 0; i < 4; ++i )
          make_eparts( i + 2043, 0.0f, 0.0f, 0.0f, 1.0f, P(&t->at<u8>(292)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
        ++t->at<u8>(24);
      }
      t->at<u32>(228) = P(mem<s16>(gc<u8>(0x803845A0) + 2 * (10 * t->at<s16>(206))));
      t->at<u32>(232) = P(mem<s16>(gc<u8>(0x803845A0) + 2 * (10 * t->at<s16>(206) + 1)));
      t->at<u32>(236) = P(mem<s16>(gc<u8>(0x803845A0) + 2 * (10 * t->at<s16>(206) + 2)));
      mul_matrix( P(t->at<u32>(184)), P((u8*)(mem<u32>(v3 + 48) + 48 * t->at<u32>(228) + 792)), P(&t->at<u8>(136)));
      mul_matrix( P(&t->at<u8>(136)), P((u8*)(mem<u32>(v3 + 4 * t->at<u32>(232) + 52) + 48 * t->at<u32>(236) + 792)), P(&t->at<u8>(292)));
      result = t->at<u32>(196);
      if ( mem<u32>(result) == 2 )
        t->at<u8>(24) = 10;
    }
  }
  return;
}

// 80181BE8 eparts1497_move__FP7task_st
void eparts1497_move(task_st* t) {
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
  if ( v4 == 2049 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 1.0f;
      t->at<u32>(480) = -13448961;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x803846E8)))); return; }
  }
  else if ( v4 < 2049 && v4 >= 2047 )
  {
    { mdl_type00_move(P(t), P((gc<u8>(0x803846E8)))); return; }
  }
  return;
}

// 80181D0C effect327_move__FP7task_st
void effect327_move(task_st* t) {
    s32 result = 0;
    u8* v3 = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 i = 0;
    u8* v7 = nullptr;
    s32 j = 0;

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
        if ( at<u16>(v3, 16) == 327 )
          at<u16>(v3, 182) = 0;
        else
          at<u16>(v3, 182) = 2;
        for ( i = 0; i < 3; ++i )
          make_eparts( i + 2047, 0.0f, 0.0f, 0.0f, 1.0f, P(v3 + 268), P(mem<u32>(reinterpret_cast<u8*>(v3) + 172)), P(mem<u32>(reinterpret_cast<u8*>(v3) + 176)), P(t));
        make_eparts( 1946, 0.0f, 0.0f, 0.0f, 1.0f, P(v3 + 316), P(mem<u32>(reinterpret_cast<u8*>(v3) + 172)), P(mem<u32>(reinterpret_cast<u8*>(v3) + 176)), P(t));
        ++*v3;
      }
      v7 = P(v3);
      for ( j = 0; j < 2; ++j )
      {
        at<u32>(v3, 204) = P(mem<s16>(gc<u8>(0x80384724) + 2 * (10 * at<s16>(v3, 182) + 10 * j)));
        at<u32>(v3, 208) = P(mem<s16>(gc<u8>(0x80384724) + 2 * (10 * at<s16>(v3, 182) + 1 + 10 * j)));
        at<u32>(v3, 212) = P(mem<s16>(gc<u8>(0x80384724) + 2 * (10 * at<s16>(v3, 182) + 2 + 10 * j)));
        mul_matrix( P(mem<u32>(reinterpret_cast<u8*>(v3) + 160)), P((u8*)(mem<u32>(v4 + 48) + 48 * at<u32>(v3, 204) + 792)), P(v3 + 112));
        mul_matrix( P(v3 + 112), P((u8*)(mem<u32>(v4 + 4 * at<u32>(v3, 208) + 52) + 48 * at<u32>(v3, 212) + 792)), P(v7 + 268));
        v7 += 48;
      }
      result = at<u32>(v3, 172);
      if ( mem<u32>(result) == 2 )
        *v3 = 10;
    }
  }
  return;
}

// 80181EE8 eparts1505_move__FP7task_st
void eparts1505_move(task_st* t) {
    s32 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    s32 v5 = 0;

  v2 = t->at<u32>(200);
  if ( !t->at<u8>(25) )
  {
    t->at<u16>(210) = 100;
    t->at<u32>(192) = P(set_efc_loop(8, 0x80000000));
    ++t->at<u8>(25);
  }
  result = t->at<u32>(196);
  v4 = mem<u32>(result);
  if ( mem<u32>(result) == 1 )
  {
    t->at<u16>(210) += 2;
    if ( t->at<s16>(210) >= 100 )
      t->at<u16>(210) = 100;
  }
  else if ( mem<s32>(result) >= 1 )
  {
    if ( v4 < 3 )
      return kill_task(P(t));
  }
  else if ( v4 >= 0 )
  {
    return;
  }
  result = mem<u32>(v2 + 48);
  if ( mem<u16>(result + 8) == 23 && mem<u16>(result + 12) == 15 )
  {
    t->at<u16>(268) = 0;
    t->at<u16>(210) = 0;
  }
  v5 = t->at<s16>(40);
  if ( v5 == 2057 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 1.0f;
      t->at<u32>(484) = 20;
    }
    t->at<u32>(480) = P(set_rgba(0xFFFF96FF, (s32)t->at<f32>(256)));
    t->at<u32>(476) = P(set_rgba(0xFFu, (s32)t->at<f32>(256)));
    t->at<u32>(472) = P(set_rgba(0xFFu, (s32)t->at<f32>(256)));
    t->at<u32>(468) = P(set_rgba(0xFFu, (s32)t->at<f32>(256)));
    { sp3d_type01_move(P(t), P((gc<u8>(0x80384C78)))); return; }
  }
  else if ( v5 >= 2057 )
  {
    if ( v5 < 2059 )
    {
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 1.0f;
        t->at<u32>(484) = 20;
      }
      t->at<u32>(480) = P(set_rgba(0xFF9600FF, (s32)t->at<f32>(256)));
      t->at<u32>(476) = P(set_rgba(0xFFu, (s32)t->at<f32>(256)));
      t->at<u32>(472) = P(set_rgba(0xFFu, (s32)t->at<f32>(256)));
      t->at<u32>(468) = P(set_rgba(0xFFu, (s32)t->at<f32>(256)));
      { sp3d_type01_move(P(t), P((gc<u8>(0x80384C78)))); return; }
    }
  }
  else if ( v5 >= 2055 )
  {
    { mdl_type00_move(P(t), P((gc<u8>(0x80384C78)))); return; }
  }
  return;
}

// 80182150 eparts1500_move__FP7task_st
void eparts1500_move(task_st* t) {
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
  if ( v4 == 2053 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 1.0f;
      t->at<u32>(480) = 851981055;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x80384C78)))); return; }
  }
  if ( v4 >= 2053 )
  {
    if ( v4 >= 2055 )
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
    { sp3d_type01_move(P(t), P((gc<u8>(0x80384C78)))); return; }
  }
  if ( v4 >= 2050 )
    { mdl_type00_move(P(t), P((gc<u8>(0x80384C78)))); return; }
  return;
}

// 801822CC effect329_move__FP7task_st
void effect329_move(task_st* t) {
    s32 result = 0;
    u8* v3 = nullptr;
    u32* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    u8* v7 = nullptr;
    s32 i = 0;
    u8* v9 = nullptr;
    s16* v10 = nullptr;
    s32 j = 0;

  v3 = P(&t->at<u8>(24));
  v4 = P(t->at<u32>(200));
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
        make_eparts( 2050, 0.0f, 0.0f, 0.0f, 1.0f, P(v3 + 268), P(mem<u32>(reinterpret_cast<u8*>(v3) + 172)), P(v4), P(t));
        make_eparts( 2051, 0.0f, 0.0f, 0.0f, 1.0f, P(v3 + 268), P(mem<u32>(reinterpret_cast<u8*>(v3) + 172)), P(mem<u32>(reinterpret_cast<u8*>(v3) + 176)), P(t));
        make_eparts( 2052, 0.0f, 0.0f, 0.0f, 1.0f, P(v3 + 268), P(mem<u32>(reinterpret_cast<u8*>(v3) + 172)), P(mem<u32>(reinterpret_cast<u8*>(v3) + 176)), P(t));
        make_eparts( 2053, 0.0f, 0.0f, -250.0f, 1.0f, P(v3 + 268), P(mem<u32>(reinterpret_cast<u8*>(v3) + 172)), P(mem<u32>(reinterpret_cast<u8*>(v3) + 176)), P(t));
        make_eparts( 2054, 0.0f, 0.0f, -250.0f, 1.0f, P(v3 + 268), P(mem<u32>(reinterpret_cast<u8*>(v3) + 172)), P(mem<u32>(reinterpret_cast<u8*>(v3) + 176)), P(t));
        v6 = 1;
        v7 = P(v3 + 48);
        while ( v6 < 4 )
        {
          for ( i = 0; i < 4; ++i )
            make_eparts( i + 2055, 0.0f, 0.0f, 0.0f, 1.0f, P(v7 + 268), P(mem<u32>(reinterpret_cast<u8*>(v3) + 172)), P(mem<u32>(reinterpret_cast<u8*>(v3) + 176)), P(t));
          v7 += 48;
          ++v6;
        }
        ++*v3;
      }
      v9 = P(v3);
      v10 = P((s16*)(gc<u8>(0x80384D2C)));
      for ( j = 0; j < 4; ++j )
      {
        at<u32>(v3, 204) = P(mem<s16>(v10));
        at<u32>(v3, 208) = P(mem<s16>(v10 + (1)));
        at<u32>(v3, 212) = P(mem<s16>(v10 + (2)));
        mul_matrix( P(mem<u32>(reinterpret_cast<u8*>(v3) + 160)), P((u8*)(mem<u32>(v4 + (12)) + 48 * at<u32>(v3, 204) + 792)), P(v3 + 112));
        mul_matrix( P(v3 + 112), P((u8*)(mem<u32>(v4 + (at<u32>(v3, 208) + 13)) + 48 * at<u32>(v3, 212) + 792)), P(v9 + 268));
        v9 += 48;
        v10 += 10;
      }
      result = at<u32>(v3, 172);
      if ( mem<u32>(result) == 2 )
        *v3 = 10;
    }
  }
  return;
}

// 80182528 eparts1509_move__FP7task_st
void eparts1509_move(task_st* t) {
    u32 a1 = reinterpret_cast<u32>(t);
  switch ( mem<u16>(a1 + 40) )
  {
    case 0x80B:
    case 0x80C:
    case 0x813:
    case 0x814:
    case 0x817:
    case 0x818:
      { mdl_type01_move(P(a1), P((gc<u8>(0x803858B0)))); return; }
    case 0x80D:
    case 0x811:
    case 0x815:
    case 0x819:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 0.8f;
        mem<u32>(a1 + 480) = 255;
        mem<u32>(a1 + 476) = 848101375;
        mem<u32>(a1 + 472) = 848101375;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      { mdl_type04_move(P(a1), P((gc<u8>(0x803858B0)))); return; }
    case 0x80E:
    case 0x812:
    case 0x816:
    case 0x81A:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 0.8f;
        mem<u32>(a1 + 480) = 255;
        mem<u32>(a1 + 476) = 255;
        mem<u32>(a1 + 472) = -1761632001;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      { mdl_type04_move(P(a1), P((gc<u8>(0x803858B0)))); return; }
    case 0x80F:
    case 0x810:
      { mdl_type00_move(P(a1), P((gc<u8>(0x803858B0)))); return; }
    case 0x81B:
    case 0x81C:
    case 0x81E:
    case 0x81F:
    case 0x821:
    case 0x822:
    case 0x824:
    case 0x825:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 0.8f;
        mem<u32>(a1 + 480) = -1281;
        mem<u32>(a1 + 476) = -1761632001;
        mem<u32>(a1 + 472) = -1761632001;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      goto LABEL_15;
    case 0x81D:
    case 0x820:
    case 0x823:
    case 0x826:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 0.5f;
        mem<u32>(a1 + 480) = 340852735;
        mem<u32>(a1 + 476) = 340852735;
        mem<u32>(a1 + 472) = 340852735;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
LABEL_15:
      a1 = P((u32)sp3d_type01_move(P(a1), P((gc<u8>(0x803858B0)))));
      break;
    default:
      return;
  }
  return;
}

// 801826AC effect330_move__FP7task_st
void effect330_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x80384D80))), P(&t->at<u8>(260)));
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

// 801827EC eparts1565_move__FP7task_st
void eparts1565_move(task_st* t) {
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
  if ( v4 == 2117 )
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
    { sp3d_type01_move(P(t), P((gc<u8>(0x80385E30)))); return; }
  }
  if ( v4 >= 2117 )
  {
    if ( v4 >= 2119 )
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
    { sp3d_type01_move(P(t), P((gc<u8>(0x80385E30)))); return; }
  }
  if ( v4 >= 2115 )
    { mdl_type03_move(P(t), P((gc<u8>(0x80385E30)))); return; }
  return;
}

// 80182964 effect331_move__FP7task_st
void effect331_move(task_st* t) {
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
        make_eparts( 2115, 0.0f, 0.0f, 0.0f, 1.0f, P(&t->at<u8>(292)), P(t->at<u32>(196)), P(v3), P(t));
        make_eparts( 2116, 0.0f, 0.0f, 0.0f, 1.0f, P(&t->at<u8>(292)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
        make_eparts( 2117, 0.0f, -200.0f, 0.0f, 1.0f, P(&t->at<u8>(292)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
        make_eparts( 2118, 0.0f, -200.0f, 0.0f, 1.0f, P(&t->at<u8>(292)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
        ++t->at<u8>(24);
      }
      t->at<u32>(228) = P(mem<s16>(gc<u8>(0x80385E80)));
      t->at<u32>(232) = P(mem<s16>(gc<u8>(0x80385E82)));
      t->at<u32>(236) = P(mem<s16>(gc<u8>(0x80385E84)));
      mul_matrix( P(t->at<u32>(184)), P((u8*)(mem<u32>(v3 + (12)) + 48 * t->at<u32>(228) + 792)), P(&t->at<u8>(136)));
      mul_matrix( P(&t->at<u8>(136)), P((u8*)(mem<u32>(v3 + (t->at<u32>(232) + 13)) + 48 * t->at<u32>(236) + 792)), P(&t->at<u8>(292)));
      result = t->at<u32>(196);
      if ( mem<u32>(result) == 2 )
        t->at<u8>(24) = 10;
    }
  }
  return;
}

// 80182B18 eparts1345_move__FP7task_st
void eparts1345_move(task_st* t) {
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
  if ( v4 < 1897 && v4 >= 1895 )
    { mdl_type00_move(P(t), P((gc<u8>(0x80385F88)))); return; }
  return;
}

// 80182BCC effect332_move__FP7task_st
void effect332_move(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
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
        make_eparts( 1895, 0.0f, 0.0f, 0.0f, 1.0f, P(a1 + 292), P(mem<u32>(a1 + 196)), P(mem<u32>(a1 + 200)), P(a1));
        make_eparts( 1896, 0.0f, 0.0f, 0.0f, 1.0f, P(&t->at<u8>(292)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
        ++t->at<u8>(24);
      }
      t->at<u32>(228) = P(mem<s16>(gc<u8>(0x80385FB0)));
      t->at<u32>(232) = P(mem<s16>(gc<u8>(0x80385FB2)));
      t->at<u32>(236) = P(mem<s16>(gc<u8>(0x80385FB4)));
      mul_matrix( P(t->at<u32>(184)), P((u8*)(mem<u32>(v2 + 48) + 48 * t->at<u32>(228) + 792)), P(&t->at<u8>(136)));
      mul_matrix( P(&t->at<u8>(136)), P((u8*)(mem<u32>(v2 + 4 * t->at<u32>(232) + 52) + 48 * t->at<u32>(236) + 792)), P(&t->at<u8>(292)));
      a1 = P(t->at<u32>(196));
      if ( mem<u32>(a1) == 2 )
        t->at<u8>(24) = 10;
    }
  }
  return;
}

// 80182D20 eparts1569_move__FP7task_st
void eparts1569_move(task_st* t) {
    f64 v1 = 0;
    f64 v2 = 0;
    f64 v3 = 0;

  if ( !t->at<u8>(24) )
  {
    v1 = 0.0f;
    v2 = 5.0f;
    t->at<u16>(42) |= 2u;
    v3 = -3.3f;
    t->at<f32>(488) = v1;
    t->at<f32>(484) = v1;
    t->at<f32>(480) = v2;
    t->at<f32>(476) = v1;
    t->at<f32>(472) = v1;
    t->at<f32>(468) = v3;
  }
  { sp3d_type03_move(P(t), P((gc<u8>(0x80386118)))); return; }
}

// 80182D84 effect333_move__FP7task_st
void effect333_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;

  v3 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      v4 = t->at<u32>(32);
      if ( v4 >= 35 && v4 <= 96 && !(v4 % 3) )
      {
        get_bone_matrix(P(&t->at<u8>(88)), P(mem<u32>(v3 + 48)), 5);
        mul_matrix(P(t->at<u32>(184)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
        mul_matrix(P(t->at<u32>(184)), P((u8*)(mem<u32>(v3 + 48) + 4104)), P(&t->at<u8>(136)));
        rot_trans_vect(P((gc<u8>(0x8038612C))), P(&t->at<u8>(216)), P(&t->at<u8>(136)));
        trans_matrix2(t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), P(&t->at<u8>(88)));
        make_eparts( 2119, 0.0f, 0.0f, 0.0f, t->at<f32>(56), P(&t->at<u8>(88)), nullptr, nullptr, P(t));
      }
      result = t->at<u32>(32);
      if ( result <= 96 )
        t->at<u32>(32) = P(result + 1);
      else
        return kill_task(P(t));
    }
    else if ( !t->at<u8>(24) )
    {
      t->at<u32>(32) = 0;
      ++t->at<u8>(24);
    }
  }
  return;
}

// 80182EDC eparts1570_move__FP7task_st
void eparts1570_move(task_st* t) {
    f32* v2 = nullptr;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = P(mem<u32>(a1 + 200));
  switch ( mem<u16>(a1 + 40) )
  {
    case 0x848:
    case 0x849:
      { mdl_type01_move(P(a1), P((gc<u8>(0x80386698)))); return; }
    case 0x84A:
      { mdl_type00_move(P(a1), P((gc<u8>(0x80386698)))); return; }
    case 0x84B:
    case 0x84C:
    case 0x84D:
      if ( !mem<u8>(a1 + 24) )
      {
        v3 = 0.0f;
        v4 = -1.0f;
        mem<f32>(a1 + 488) = 0.0f;
        v5 = -10.0f;
        mem<f32>(a1 + 484) = v3;
        mem<f32>(a1 + 480) = v4;
        mem<f32>(a1 + 476) = v3;
        mem<f32>(a1 + 472) = v3;
        mem<f32>(a1 + 468) = v5;
        mem<u32>(a1 + 80) = 42;
      }
      a1 = P((u32)mdl_type05_move(P(a1), P((gc<u8>(0x80386698)))));
      if ( t->at<f32>(100) <= (f64)mem<f32>(v2) )
        return kill_task(P(t));
      return;
    case 0x84E:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 1.0f;
        mem<u32>(a1 + 480) = 1694498815;
        mem<u32>(a1 + 476) = 255;
        mem<u32>(a1 + 472) = 255;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      goto LABEL_19;
    case 0x84F:
    case 0x850:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 1.0f;
        mem<u32>(a1 + 480) = 848756735;
        mem<u32>(a1 + 476) = 255;
        mem<u32>(a1 + 472) = 255;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      goto LABEL_19;
    case 0x851:
    case 0x852:
    case 0x853:
    case 0x855:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 1.0f;
        mem<u32>(a1 + 480) = -6946561;
        mem<u32>(a1 + 476) = 255;
        mem<u32>(a1 + 472) = 255;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      goto LABEL_19;
    case 0x854:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 1.0f;
        mem<u32>(a1 + 480) = -6881281;
        mem<u32>(a1 + 476) = 255;
        mem<u32>(a1 + 472) = 255;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
LABEL_19:
      a1 = P((u32)sp3d_type01_move(P(a1), P((gc<u8>(0x80386698)))));
      break;
    default:
      return;
  }
  return;
}

// 801830F0 effect334_move__FP7task_st
void effect334_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x80386138))), P(&t->at<u8>(260)));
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

// 80183230 eparts1584_move__FP7task_st
void eparts1584_move(task_st* t) {
    s32 v2 = 0;
    f32* v3 = nullptr;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = mem<s16>(a1 + 40);
  v3 = P(mem<u32>(a1 + 200));
  if ( v2 >= 2142 )
  {
    if ( v2 == 2148 )
    {
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 1.0f;
        mem<u32>(a1 + 480) = -6946561;
        mem<u32>(a1 + 476) = 255;
        mem<u32>(a1 + 472) = 255;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
    }
    else
    {
      if ( v2 >= 2148 )
        return;
      if ( v2 >= 2147 )
      {
        if ( !mem<u8>(a1 + 24) )
        {
          mem<f32>(a1 + 488) = 1.0f;
          mem<u32>(a1 + 480) = -6881281;
          mem<u32>(a1 + 476) = 255;
          mem<u32>(a1 + 472) = 255;
          mem<u32>(a1 + 468) = 255;
          mem<u32>(a1 + 484) = 20;
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 1.0f;
        mem<u32>(a1 + 480) = 848756735;
        mem<u32>(a1 + 476) = 255;
        mem<u32>(a1 + 472) = 255;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
    }
    { sp3d_type01_move(P(a1), P((gc<u8>(0x80386E18)))); return; }
  }
  if ( v2 == 2136 )
    { mdl_type00_move(P(a1), P((gc<u8>(0x80386E18)))); return; }
  if ( v2 >= 2136 )
  {
    if ( !mem<u8>(a1 + 24) )
    {
      v4 = 0.0f;
      v5 = -1.0f;
      mem<f32>(a1 + 488) = 0.0f;
      v6 = -10.0f;
      mem<f32>(a1 + 484) = v4;
      mem<f32>(a1 + 480) = v5;
      mem<f32>(a1 + 476) = v4;
      mem<f32>(a1 + 472) = v4;
      mem<f32>(a1 + 468) = v6;
      mem<u32>(a1 + 80) = 44;
    }
    a1 = P((u32)mdl_type05_move(P(a1), P((gc<u8>(0x80386E18)))));
    if ( t->at<f32>(100) <= (f64)mem<f32>(v3) )
      return kill_task(P(t));
  }
  else if ( v2 >= 2134 )
  {
    { mdl_type01_move(P(a1), P((gc<u8>(0x80386E18)))); return; }
  }
  return;
}

// 80183408 effect335_move__FP7task_st
void effect335_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803867E8))), P(&t->at<u8>(260)));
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

// 80183548 eparts1599_move__FP7task_st
void eparts1599_move(task_st* t) {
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
    u32 a1 = reinterpret_cast<u32>(t);

  switch ( mem<u16>(a1 + 40) )
  {
    case 0x865:
    case 0x866:
      { mdl_type01_move(P(a1), P((gc<u8>(0x80387618)))); return; }
    case 0x867:
      { mdl_type00_move(P(a1), P((gc<u8>(0x80387618)))); return; }
    case 0x868:
      if ( !mem<u8>(a1 + 24) )
      {
        v1 = 0.0f;
        mem<f32>(a1 + 488) = 1.0f;
        v2 = -1.0f;
        mem<f32>(a1 + 484) = v1;
        v3 = -6.0f;
        mem<f32>(a1 + 480) = v2;
        v4 = -10.0f;
        mem<f32>(a1 + 476) = v3;
        mem<f32>(a1 + 472) = v1;
        mem<f32>(a1 + 468) = v4;
        mem<u32>(a1 + 80) = 44;
      }
      { mdl_type05_move(P(a1), P((gc<u8>(0x80387618)))); return; }
    case 0x869:
      if ( !mem<u8>(a1 + 24) )
      {
        v5 = 0.0f;
        mem<f32>(a1 + 488) = 1.0f;
        v6 = -1.0f;
        mem<f32>(a1 + 484) = v5;
        v7 = -4.0f;
        mem<f32>(a1 + 480) = v6;
        v8 = -10.0f;
        mem<f32>(a1 + 476) = v7;
        mem<f32>(a1 + 472) = v5;
        mem<f32>(a1 + 468) = v8;
        mem<u32>(a1 + 80) = 45;
      }
      { mdl_type05_move(P(a1), P((gc<u8>(0x80387618)))); return; }
    case 0x86A:
      if ( !mem<u8>(a1 + 24) )
      {
        v9 = 0.0f;
        v10 = -1.0f;
        mem<f32>(a1 + 488) = 0.0f;
        v11 = -10.0f;
        mem<f32>(a1 + 484) = v9;
        mem<f32>(a1 + 480) = v10;
        mem<f32>(a1 + 476) = v9;
        mem<f32>(a1 + 472) = v9;
        mem<f32>(a1 + 468) = v11;
        mem<u32>(a1 + 80) = 46;
      }
      { mdl_type05_move(P(a1), P((gc<u8>(0x80387618)))); return; }
    case 0x86B:
      if ( !mem<u8>(a1 + 24) )
      {
        v12 = 0.0f;
        mem<f32>(a1 + 488) = 1.0f;
        v13 = -1.0f;
        mem<f32>(a1 + 484) = v12;
        v14 = 4.0f;
        mem<f32>(a1 + 480) = v13;
        v15 = -10.0f;
        mem<f32>(a1 + 476) = v14;
        mem<f32>(a1 + 472) = v12;
        mem<f32>(a1 + 468) = v15;
        mem<u32>(a1 + 80) = 47;
      }
      { mdl_type05_move(P(a1), P((gc<u8>(0x80387618)))); return; }
    case 0x86C:
      if ( !mem<u8>(a1 + 24) )
      {
        v16 = 0.0f;
        mem<f32>(a1 + 488) = 1.0f;
        v17 = -1.0f;
        mem<f32>(a1 + 484) = v16;
        v18 = 10.0f;
        mem<f32>(a1 + 480) = v17;
        v19 = -10.0f;
        mem<f32>(a1 + 476) = v18;
        mem<f32>(a1 + 472) = v16;
        mem<f32>(a1 + 468) = v19;
        mem<u32>(a1 + 80) = 48;
      }
      { mdl_type05_move(P(a1), P((gc<u8>(0x80387618)))); return; }
    case 0x86D:
    case 0x86E:
    case 0x86F:
    case 0x870:
    case 0x871:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 1.0f;
        mem<u32>(a1 + 480) = 848756735;
        mem<u32>(a1 + 476) = 255;
        mem<u32>(a1 + 472) = 255;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      goto LABEL_27;
    case 0x872:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 1.0f;
        mem<u32>(a1 + 480) = -6881281;
        mem<u32>(a1 + 476) = 255;
        mem<u32>(a1 + 472) = 255;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      goto LABEL_27;
    case 0x873:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 1.0f;
        mem<u32>(a1 + 480) = -6946561;
        mem<u32>(a1 + 476) = 255;
        mem<u32>(a1 + 472) = 255;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
LABEL_27:
      a1 = P((u32)sp3d_type01_move(P(a1), P((gc<u8>(0x80387618)))));
      break;
    default:
      return;
  }
  return;
}

// 80183808 effect336_move__FP7task_st
void effect336_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x80386F48))), P(&t->at<u8>(260)));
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

// 80183948 eparts1614_move__FP7task_st
void eparts1614_move(task_st* t) {
    s32 v1 = 0;

  v1 = t->at<s16>(40);
  if ( v1 == 2167 )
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
    { sp3d_type01_move(P(t), P((gc<u8>(0x80387B70)))); return; }
  }
  if ( v1 >= 2167 )
  {
    if ( v1 >= 2173 )
      return;
    if ( v1 >= 2170 )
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
    }
    else if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 1.0f;
      t->at<u32>(480) = 848756735;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x80387B70)))); return; }
  }
  if ( v1 >= 2164 )
    { mdl_type03_move(P(t), P((gc<u8>(0x80387B70)))); return; }
  return;
}

// 80183A78 effect337_move__FP7task_st
void effect337_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x80387780))), P(&t->at<u8>(260)));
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

// 80183BB8 eparts1623_move__FP7task_st
void eparts1623_move(task_st* t) {
    s32 v1 = 0;

  v1 = t->at<s16>(40);
  if ( v1 == 2185 )
    goto LABEL_11;
  if ( v1 < 2185 )
  {
    if ( v1 != 2183 )
    {
      if ( v1 < 2183 )
      {
        if ( v1 >= 2173 )
          { mdl_type01_move(P(t), P((gc<u8>(0x803882F8)))); return; }
        return;
      }
      goto LABEL_14;
    }
LABEL_11:
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 0.8f;
      t->at<u32>(480) = 255;
      t->at<u32>(476) = 848101375;
      t->at<u32>(472) = 848101375;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { mdl_type04_move(P(t), P((gc<u8>(0x803882F8)))); return; }
  }
  if ( v1 >= 2189 )
    return;
  if ( v1 < 2187 )
  {
LABEL_14:
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 0.8f;
      t->at<u32>(480) = 255;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = -1761632001;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { mdl_type04_move(P(t), P((gc<u8>(0x803882F8)))); return; }
  }
  if ( !t->at<u8>(24) )
  {
    t->at<f32>(488) = 0.7f;
    t->at<u32>(480) = 1687617535;
    t->at<u32>(476) = 845479935;
    t->at<u32>(472) = 845479935;
    t->at<u32>(468) = 255;
    t->at<u32>(484) = 20;
  }
  { sp3d_type01_move(P(t), P((gc<u8>(0x803882F8)))); return; }
}

// 80183CFC effect338_move__FP7task_st
void effect338_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x80387C28))), P(&t->at<u8>(260)));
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

// 80183E3C eparts245_move__FP7task_st
void eparts245_move(task_st* t) {
    s32 result = 0;
    f64 v4 = 0;
    u32* v5 = nullptr;
    f64 v7 = 0;
    f64 v8 = 0;
    u32 v9 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;

  result = (s32)&g_frameCount;
  if ( g_pauseCount )
    goto LABEL_27;
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x80388DC8))), t->at<u16>(40)));
      t->at<u16>(244) = P(game_rand() % 360);
      v11 = (game_rand() % 40) ^ 0x80000000;
      t->at<u16>(250) = P((s32)(f32)(0.8f + (f32)((f32)((f64)(s32)(((u32)(s64)(v11)) ^ 0x80000000)) / 100.0f)));
      t->at<u32>(332) = P(mem<u32>(t->at<u32>(200)));
      if ( t->at<u32>(332) )
      {
        v4 = 25.0f;
        t->at<f32>(228) = -25.0f;
      }
      else
      {
        v4 = -15.0f;
        t->at<f32>(228) = 25.0f;
      }
      t->at<f32>(232) = v4;
      if ( (game_rand() & 1) != 0 )
      {
        v12 = t->at<s16>(250) ^ 0x80000000;
        t->at<u16>(250) = P((s32)(f32)((f32)((f64)(s32)(((u32)(s64)(v12)) ^ 0x80000000)) * -1.0f));
      }
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x80388DC8))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
      unit_matrix(P(&t->at<u8>(88)));
      unit_vector3d(P(&t->at<u8>(216)));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
      mul_matrix(P(&t->at<u8>(136)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
      rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(&t->at<u8>(88)));
    }
    goto LABEL_27;
  }
  if ( t->at<u32>(332) )
  {
    t->at<f32>(228) = t->at<f32>(228) >= (f64)0.0f ? 0.0f : t->at<f32>(228) + 1.8f;
    t->at<f32>(232) = t->at<f32>(232) <= (f64)0.0f ? 0.0f : t->at<f32>(232) - 1.0f;
  }
  else
  {
    t->at<f32>(228) = t->at<f32>(228) <= (f64)0.0f ? 0.0f : t->at<f32>(228) - 1.0f;
    t->at<f32>(232) = t->at<f32>(232) >= (f64)0.0f ? 0.0f : t->at<f32>(232) + 0.2f;
  }
  do_seq2(P(&t->at<u8>(260)));
  if ( !t->at<u16>(266) )
  {
LABEL_27:
    if ( t->at<u8>(24) )
    {
      v7 = 100.0f;
      t->at<f32>(216) = t->at<f32>(216) + t->at<f32>(228);
      t->at<f32>(220) = t->at<f32>(220) + t->at<f32>(232);
      v13 = t->at<s16>(272) ^ 0x80000000;
      v8 = (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v13)) ^ 0x80000000)) / (f32)v7) * t->at<f32>(56));
      v9 = set_rgba(mem<u32>((u32)((gc<u8>(0x80388DC8))) + 4 * (5 * t->at<s16>(496) + 1)), t->at<u16>(276));
      v15 = t->at<s16>(274) ^ 0x80000000;
      v14 = t->at<s16>(244) ^ 0x80000000;
      disp_sprite3d2( t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), 0, (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(t->at<s16>(250))) * (f32)((f32)((f64)(s32)(((u32)(s64)(v14)) ^ 0x80000000)) + (f32)((f32)((f64)(s32)(((u32)(s64)(v15)) ^ 0x80000000)) / 10.0f)))) / 360.0), mem<u16>((u32)((gc<u8>(0x80388DC8))) + 2 * (10 * t->at<s16>(496) + 1)), t->at<u16>(270), v8, v8, v9);
    }
    goto LABEL_29;
  }
  v5 = P(t->at<u32>(196));
  if ( v5 )
    mem<u32>(v5) = 1;
  kill_task(P(t));
LABEL_29:
  return;
}

// 80184244 eparts1639_move__FP7task_st
void eparts1639_move(task_st* t) {
    s32 v1 = 0;

  v1 = t->at<s16>(40);
  if ( v1 == 2201 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 0.8f;
      t->at<u32>(480) = 255;
      t->at<u32>(476) = 848101375;
      t->at<u32>(472) = 848101375;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { mdl_type04_move(P(t), P((gc<u8>(0x80388DC8)))); return; }
  }
  if ( v1 >= 2201 )
  {
    if ( v1 == 2204 )
    {
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 0.5f;
        t->at<u32>(480) = 6619135;
        t->at<u32>(476) = 6619135;
        t->at<u32>(472) = 6619135;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 20;
      }
      { sp3d_type01_move(P(t), P((gc<u8>(0x80388DC8)))); return; }
    }
    if ( v1 >= 2204 )
    {
      if ( v1 >= 2207 )
        return;
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 0.8f;
        t->at<u32>(480) = -84213761;
        t->at<u32>(476) = -91473921;
        t->at<u32>(472) = -91473921;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 20;
      }
      { sp3d_type01_move(P(t), P((gc<u8>(0x80388DC8)))); return; }
    }
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 0.8f;
      t->at<u32>(480) = 255;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = -1761632001;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { mdl_type04_move(P(t), P((gc<u8>(0x80388DC8)))); return; }
  }
  if ( v1 >= 2191 )
    { mdl_type01_move(P(t), P((gc<u8>(0x80388DC8)))); return; }
  if ( v1 >= 2189 )
    { mdl_type00_move(P(t), P((gc<u8>(0x80388DC8)))); return; }
  return;
}

// 801843E0 effect339_move__FP7task_st
void effect339_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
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
      set_seq3(P((gc<u8>(0x80388438))), P(&t->at<u8>(260)));
      t->at<u32>(340) = 1;
      t->at<u32>(344) = 0;
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( result == 2588 )
        {
          unit_matrix(P(&t->at<u8>(88)));
          rot_x_matrix(-7281, P(&t->at<u8>(88)));
          v3 = (t->at<s16>(280) << 16) ^ 0x80000000;
          rot_y_matrix((s32)(((f64)(s32)(((u32)(s64)(v3)) ^ 0x80000000)) / 360.0), P(&t->at<u8>(88)));
          v5 = t->at<s16>(272) ^ 0x80000000;
          trans_matrix( (f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(274))), (f32)((f64)(s32)(t->at<s16>(276))), P(&t->at<u8>(88)));
          mul_matrix(P(&t->at<u8>(136)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
          unit_vector3d(P(&t->at<u8>(216)));
          rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(&t->at<u8>(88)));
          result = make_particle( t->at<u16>(270), t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), 1.0f, P(&t->at<u8>(88)), nullptr, nullptr, P(t));
        }
        else if ( result == 795 )
        {
          unit_matrix(P(&t->at<u8>(88)));
          v8 = (t->at<s16>(280) << 16) ^ 0x80000000;
          rot_x_matrix((s32)(((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)) / 360.0), P(&t->at<u8>(88)));
          v6 = t->at<s16>(272) ^ 0x80000000;
          trans_matrix( (f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(274))), (f32)((f64)(s32)(t->at<s16>(276))), P(&t->at<u8>(88)));
          mul_matrix(P(&t->at<u8>(136)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
          v9 = t->at<s16>(278) ^ 0x80000000;
          if ( t->at<u16>(282) )
            make_eparts( t->at<u16>(270), 0.0f, 0.0f, 0.0f, (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(88)), nullptr, P(&t->at<u8>(344)), P(t));
          else
            make_eparts( t->at<u16>(270), 0.0f, 0.0f, 0.0f, (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(88)), nullptr, P(&t->at<u8>(340)), P(t));
        }
        else if ( !t->at<u16>(282) )
        {
          v4 = t->at<s16>(278) ^ 0x80000000;
          v7 = t->at<s16>(274) ^ 0x80000000;
          v10 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P(t->at<u32>(200)), P(t));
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

// 801847AC eparts1657_move__FP7task_st
void eparts1657_move(task_st* t) {
    s32 v1 = 0;
    f64 v2 = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  v1 = t->at<s16>(40);
  if ( v1 >= 2212 )
  {
    if ( v1 < 2215 )
    {
      if ( !t->at<u8>(24) )
      {
        v4 = 0.0f;
        v5 = 15.0f;
        t->at<f32>(488) = 0.0f;
        t->at<f32>(484) = v5;
        t->at<f32>(480) = v4;
        t->at<f32>(476) = v4;
        t->at<f32>(472) = v4;
        t->at<f32>(468) = v4;
      }
      { sp3d_type03_move(P(t), P((gc<u8>(0x803893C8)))); return; }
    }
  }
  else
  {
    if ( v1 != 2207 )
    {
      if ( v1 < 2207 )
        return;
      if ( !t->at<u8>(24) )
      {
        v2 = 0.0f;
        v3 = 20.0f;
        t->at<f32>(488) = 0.0f;
        t->at<f32>(484) = v3;
        t->at<f32>(480) = v2;
        t->at<f32>(476) = v2;
        t->at<f32>(472) = v2;
        t->at<f32>(468) = v2;
      }
      { sp3d_type03_move(P(t), P((gc<u8>(0x803893C8)))); return; }
    }
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 0.8f;
      t->at<u32>(480) = -1;
      t->at<u32>(476) = 1690894335;
      t->at<u32>(472) = 1690894335;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 22;
    }
    { mdl_type04_move(P(t), P((gc<u8>(0x803893C8)))); return; }
  }
  return;
}

// 801848B0 effect340_move__FP7task_st
void effect340_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x80388F48))), P(&t->at<u8>(260)));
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

// 801849F0 effect341_move__FP7task_st
void effect341_move(task_st* t) {
    s32 v2 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  if ( !g_pauseCount )
  {
    if ( mem<u8>(a1 + 24) == 1 )
    {
      return kill_task(P(a1));
    }
    else if ( !mem<u8>(a1 + 24) )
    {
      v2 = mem<s16>(a1 + 40);
      if ( v2 == 342 )
      {
        make_hahen( 1, P((gc<u8>(0x80389584))), mem<f32>(a1 + 44), mem<f32>(a1 + 48), mem<f32>(a1 + 52), 0.0f, 0xFFFFFFFF, P(a1));
      }
      else if ( v2 >= 342 )
      {
        if ( v2 < 344 )
          make_hahen( 1, P((gc<u8>(0x803896A0))), mem<f32>(a1 + 44), mem<f32>(a1 + 48), mem<f32>(a1 + 52), 0.0f, 0xFFFFFFFF, P(a1));
      }
      else if ( v2 >= 341 )
      {
        make_hahen( 1, P((gc<u8>(0x80389468))), mem<f32>(a1 + 44), (f32)(mem<f32>(a1 + 48) - 500.0f), mem<f32>(a1 + 52), -500.0f, 0xFFFFFFFF, P(a1));
      }
      ++t->at<u8>(24);
    }
  }
  return;
}

// 80184B0C effect344_move__FP7task_st
void effect344_move(task_st* t) {
    s32 result = 0;
    u64 v3 = 0;
    s32 v4 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    s32 v11 = 0;
    u32* v12 = nullptr;
    f64 v13 = 0;
    f64 v14 = 0;
    s32 v15 = 0;
    f64 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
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
    s32 v30 = 0;
    s32 v31 = 0;
    s32 v32 = 0;
    s32 v33 = 0;
    s32 v34 = 0;
    s32 v35 = 0;
    u64 v36 = 0;
    s32 v37 = 0;
    s32 v38 = 0;
    u64 v39 = 0;
    s32 v40 = 0;
    s32 v41 = 0;
    u64 v42 = 0;
    f64 v43 = 0;
    f64 v44 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      v4 = game_rand();
      v6 = 360.0;
      t->at<u32>(32) += v4 % 3 + 3;
      v43 = ((t->at<u32>(32) % 360) << 16) ^ 0x80000000;
      v7 = get_sin((s32)(((f64)(s32)(((u32)(s64)(v43)) ^ 0x80000000)) / v6));
      v9 = 360.0;
      t->at<u8>(293) = P((s32)(f32)(10.0f * (f32)v7));
      v44 = ((t->at<u32>(32) % 360) << 16) ^ 0x80000000;
      v10 = get_cos((s32)(((f64)(s32)(((u32)(s64)(v44)) ^ 0x80000000)) / v9));
      t->at<u8>(294) = P((s32)(f32)(10.0f * (f32)v10));
      do_chr_anim(P(t->at<u32>(288)));
      v11 = (s8)t->at<u8>(25);
      if ( v11 == 2 )
      {
        result = t->at<s16>(298);
        t->at<u16>(298) = P(result + 2);
        if ( t->at<s16>(298) >= 96 )
        {
          ++t->at<u8>(25);
        }
      }
      else if ( v11 >= 2 )
      {
        if ( v11 < 4 )
        {
          result = t->at<s16>(298);
          t->at<u16>(298) = P(result - 2);
          if ( t->at<s16>(298) < 0 )
          {
            v12 = P(t->at<u32>(288));
            mem<u32>(v12 + (1)) = 0;
            mem<u32>(v12) = 0;
            return kill_task(P(t));
          }
        }
      }
      else if ( t->at<u8>(25) )
      {
        if ( v11 >= 0 )
        {
          result = t->at<s16>(298);
          t->at<u16>(298) = P(result - 2);
          if ( t->at<s16>(298) <= 30 )
          {
            ++t->at<u8>(25);
          }
        }
      }
      else
      {
        result = t->at<s16>(298);
        t->at<u16>(298) = P(result + 2);
        if ( t->at<s16>(298) >= 96 )
        {
          ++t->at<u8>(25);
        }
      }
    }
    else if ( !t->at<u8>(24) )
    {
      make_eparts( 839, 15.0f, 0.0f, 0.0f, 0.0f, nullptr, nullptr, nullptr, P(t));
      v3 = name2id("C_KNRN00");
      t->at<u32>(288) = P(alloc_chr_info(v3));
      mem<u16>(t->at<u32>(288) + 8) = 0;
      mem<u16>(t->at<u32>(288) + 12) = 0;
      mem<u16>(t->at<u32>(288) + 14) = 0;
      set_chr_anim(P(t->at<u32>(288)));
      t->at<u8>(292) = 1;
      t->at<u8>(293) = 13;
      t->at<u8>(294) = 13;
      t->at<u8>(295) = -1;
      t->at<u16>(296) = 120;
      t->at<u16>(298) = 0;
      t->at<u32>(32) = 0;
      ++t->at<u8>(24);
    }
  }
  if ( t->at<u8>(24) )
  {
    unit_matrix(P(&t->at<u8>(88)));
    unit_matrix(P(&t->at<u8>(136)));
    unit_matrix(P(&t->at<u8>(240)));
    v13 = 2000.0f;
    v14 = -700.0f;
    v15 = G<s32>(0x804A40A4);
    v16 = -3000.0f;
    t->at<u32>(88) = P(G<s32>(0x804A40A0));
    t->at<u32>(92) = P(v15);
    v17 = G<s32>(0x804A40AC);
    t->at<u32>(96) = P(G<s32>(0x804A40A8));
    t->at<u32>(100) = P(v17);
    v18 = G<s32>(0x804A40B4);
    t->at<u32>(104) = P(G<s32>(0x804A40B0));
    t->at<u32>(108) = P(v18);
    v19 = G<s32>(0x804A40BC);
    t->at<u32>(112) = P(G<s32>(0x804A40B8));
    t->at<u32>(116) = P(v19);
    v20 = G<s32>(0x804A40C4);
    t->at<u32>(120) = P(G<s32>(0x804A40C0));
    t->at<u32>(124) = P(v20);
    v21 = G<s32>(0x804A40CC);
    t->at<u32>(128) = P(G<s32>(0x804A40C8));
    t->at<u32>(132) = P(v21);
    v22 = G<s32>(0x804A40A4);
    t->at<u32>(136) = P(G<s32>(0x804A40A0));
    t->at<u32>(140) = P(v22);
    v23 = G<s32>(0x804A40AC);
    t->at<u32>(144) = P(G<s32>(0x804A40A8));
    t->at<u32>(148) = P(v23);
    v24 = G<s32>(0x804A40B4);
    t->at<u32>(152) = P(G<s32>(0x804A40B0));
    t->at<u32>(156) = P(v24);
    v25 = G<s32>(0x804A40BC);
    t->at<u32>(160) = P(G<s32>(0x804A40B8));
    t->at<u32>(164) = P(v25);
    v26 = G<s32>(0x804A40C4);
    t->at<u32>(168) = P(G<s32>(0x804A40C0));
    t->at<u32>(172) = P(v26);
    v27 = G<s32>(0x804A40CC);
    t->at<u32>(176) = P(G<s32>(0x804A40C8));
    t->at<u32>(180) = P(v27);
    v28 = G<s32>(0x804A40A4);
    t->at<u32>(240) = P(G<s32>(0x804A40A0));
    t->at<u32>(244) = P(v28);
    v29 = G<s32>(0x804A40AC);
    t->at<u32>(248) = P(G<s32>(0x804A40A8));
    t->at<u32>(252) = P(v29);
    v30 = G<s32>(0x804A40B4);
    t->at<u32>(256) = P(G<s32>(0x804A40B0));
    t->at<u32>(260) = P(v30);
    v31 = G<s32>(0x804A40BC);
    t->at<u32>(264) = P(G<s32>(0x804A40B8));
    t->at<u32>(268) = P(v31);
    v32 = G<s32>(0x804A40C4);
    t->at<u32>(272) = P(G<s32>(0x804A40C0));
    t->at<u32>(276) = P(v32);
    v33 = G<s32>(0x804A40CC);
    t->at<u32>(280) = P(G<s32>(0x804A40C8));
    t->at<u32>(284) = P(v33);
    trans_matrix2(v13, v14, v16, P(&t->at<u8>(88)));
    trans_matrix2(3000.0f, -700.0f, 0.0f, P(&t->at<u8>(136)));
    trans_matrix2(2000.0f, -700.0f, 3000.0f, P(&t->at<u8>(240)));
    v34 = t->at<s16>(296);
    v35 = -v34;
    if ( (v34 & 0x8000u) == 0 )
      v35 = set_loword(v35, t->at<u16>(296));
    v36 = name2id("C_KNRN00");
    disp_eob_extra( P(&t->at<u8>(88)), P((u8*)(t->at<u32>(288) + 3864)), v36, v35 | 0xFFFFFF00, 18, 12, P(&t->at<u8>(292)));
    v37 = t->at<s16>(296);
    v38 = -v37;
    if ( (v37 & 0x8000u) == 0 )
      v38 = set_loword(v38, t->at<u16>(296));
    v39 = name2id("C_KNRN00");
    disp_eob_extra( P(&t->at<u8>(136)), P((u8*)(t->at<u32>(288) + 3864)), v39, v38 | 0xFFFFFF00, 18, 12, P(&t->at<u8>(292)));
    v40 = t->at<s16>(296);
    v41 = -v40;
    if ( (v40 & 0x8000u) == 0 )
      v41 = set_loword(v41, t->at<u16>(296));
    v42 = name2id("C_KNRN00");
    return disp_eob_extra( P(&t->at<u8>(240)), P((u8*)(t->at<u32>(288) + 3864)), v42, v41 | 0xFFFFFF00, 18, 12, P(&t->at<u8>(292)));
  }
  return;
}

// 80185080 eparts1671_move__FP7task_st
void eparts1671_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    f64 v4 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    u64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      if ( t->at<s32>(32) <= 16 )
        t->at<u16>(248) += 9;
      if ( t->at<s32>(32) >= 130 )
        t->at<u16>(248) -= 4;
      if ( t->at<s16>(248) > 120 )
        t->at<u16>(248) = 120;
      if ( t->at<s16>(248) < 0 )
        t->at<u16>(248) = 0;
      v3 = t->at<u32>(32);
      t->at<u32>(32) = P(v3 + 1);
      if ( v3 >= 160 )
        return kill_task(P(t));
      v11 = ((3 * t->at<u32>(32) % 360) << 16) ^ 0x80000000;
      v4 = get_sin((s32)(((f64)(s32)(((u32)(s64)(v11)) ^ 0x80000000)) / 360.0));
      v6 = 360.0;
      t->at<u8>(245) = P((s32)(f32)(13.0f * (f32)v4));
      v12 = ((3 * t->at<u32>(32) % 360) << 16) ^ 0x80000000;
      v7 = get_cos((s32)(((f64)(s32)(((u32)(s64)(v12)) ^ 0x80000000)) / v6));
      t->at<u8>(246) = P((s32)(f32)(13.0f * (f32)v7));
      do_chr_anim(P(t->at<u32>(240)));
    }
    else if ( !t->at<u8>(24) )
    {
      unit_vector3d(P(&t->at<u8>(44)));
      rot_trans_vect(P(&t->at<u8>(44)), P(&t->at<u8>(44)), P(t->at<u32>(184)));
      t->at<u32>(240) = P(t->at<u32>(196));
      t->at<u8>(244) = 1;
      t->at<u8>(245) = 0;
      t->at<u8>(246) = 0;
      t->at<u8>(247) = -1;
      t->at<u16>(248) = 0;
      t->at<u32>(32) = 0;
      ++t->at<u8>(24);
    }
  }
  if ( t->at<u8>(24) )
  {
    unit_matrix(P(&t->at<u8>(88)));
    trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
    v8 = t->at<s16>(248);
    v9 = -v8;
    if ( (v8 & 0x8000u) == 0 )
      v9 = set_loword(v9, t->at<u16>(248));
    v10 = name2id("C_BRER01");
    return disp_eob_extra( P(t->at<u32>(184)), P((u8*)(t->at<u32>(240) + 3864)), v10, v9 | 0xFFFFFF00, 18, 12, P(&t->at<u8>(244)));
  }
  return;
}

// 80185324 eparts1666_move__FP7task_st
void eparts1666_move(task_st* t) {
    s32 v1 = 0;
    f64 v2 = 0;

  v1 = t->at<s16>(40);
  if ( v1 == 2218 )
  {
    if ( !t->at<u8>(24) )
    {
      v2 = 0.005f;
      t->at<f32>(72) = -0.005f;
      t->at<f32>(76) = v2;
    }
    { mdl_type01_move(P(t), P((gc<u8>(0x80389A10)))); return; }
  }
  if ( v1 < 2218 )
  {
    if ( v1 == 2216 )
    {
      if ( !t->at<u8>(24) )
        t->at<f32>(76) = -0.004f;
    }
    else
    {
      if ( v1 < 2216 )
        return;
      if ( !t->at<u8>(24) )
        t->at<f32>(72) = 0.005f;
    }
    { mdl_type01_move(P(t), P((gc<u8>(0x80389A10)))); return; }
  }
  if ( v1 == 2220 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 1.0f;
      t->at<u32>(480) = -936181761;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x80389A10)))); return; }
  }
  if ( v1 < 2220 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 1.0f;
      t->at<u32>(480) = 1681063935;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x80389A10)))); return; }
  }
  return;
}

// 80185470 effect345_move__FP7task_st
void effect345_move(task_st* t) {
    s32 result = 0;
    u64 v3 = 0;
    u32* v4 = nullptr;
    s32 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803897C0))), P(&t->at<u8>(216)));
      v3 = name2id("C_BRER01");
      t->at<u32>(240) = P(alloc_chr_info(v3));
      mem<u16>(t->at<u32>(240) + 8) = 0;
      mem<u16>(t->at<u32>(240) + 12) = 0;
      mem<u16>(t->at<u32>(240) + 14) = 0;
      set_chr_anim(P(t->at<u32>(240)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(222) )
    {
      do_seq3(P(&t->at<u8>(216)));
      result = t->at<s16>(226);
      if ( (result & 0x8000u) == 0 )
      {
        v5 = t->at<s16>(238);
        if ( (u16)v5 )
        {
          if ( v5 == 1 )
          {
            v9 = t->at<s16>(228) ^ 0x80000000;
            make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(230))), (f32)((f64)(s32)(t->at<s16>(232))), (f32)((f32)((f32)((f64)(s32)(t->at<s16>(234))) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), P(t->at<u32>(240)), P(t->at<u32>(200)), P(t));
          }
        }
        else
        {
          v8 = t->at<s16>(234) ^ 0x80000000;
          v7 = t->at<s16>(230) ^ 0x80000000;
          v6 = t->at<s16>(228) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(232))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(226) = -1;
      }
      if ( !t->at<u16>(220) )
        return;
    }
    v4 = P(t->at<u32>(240));
    mem<u32>(v4 + (1)) = 0;
    mem<u32>(v4) = 0;
    return kill_task(P(t));
  }
  return;
}

// 80185690 effect346_move__FP7task_st
void effect346_move(task_st* t) {
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    f32* v10 = nullptr;
    f32* v11 = nullptr;
    s32 v12 = 0;
    s32 v13 = 0;
    s16 v14 = 0;
    f64 v15 = 0;
    f64 v16 = 0;
    f64 v18 = 0;
    s32 v19 = 0;
    s16 v20 = 0;
    s32 v21 = 0;
    f64 v22 = 0;
    f64 v23 = 0;
    s32 v24 = 0;
    s32 v25 = 0;
    s32 v26 = 0;
    f64 v32 = 0;
    f64 v33 = 0;
    f64 v34 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v6 = mem<u32>(a1 + 200);
  if ( !g_pauseCount )
  {
    v7 = (s8)mem<u8>(a1 + 24);
    if ( v7 == 1 )
    {
      v12 = mem<u32>(a1 + 228);
      v13 = 0;
      v14 = game_rand();
      v15 = 0.3f;
      v16 = 0.7f;
      v18 = 0.5;
      v19 = 0;
      v20 = v14 % 360;
      do
      {
        mem<u16>(v12) = 1;
        mem<u16>(v12 + 2) = P(v20 + rnd(20));
        mem<f32>(v12 + 28) = v15;
        mem<f32>(v12 + 32) = v16;
        v32 = (rnd(300) + 1000) ^ 0x80000000;
        mem<f32>(v12 + 36) = (f64)(s32)(((u32)(s64)(v32)) ^ 0x80000000);
        v33 = (rnd(400) + 700) ^ 0x80000000;
        mem<f32>(v12 + 40) = (f64)(s32)(((u32)(s64)(v33)) ^ 0x80000000);
        v21 = rnd(20);
        v22 = 0.1f;
        v34 = (v21 + 130) ^ 0x80000000;
        mem<f32>(v12 + 44) = (f64)(s32)(((u32)(s64)(v34)) ^ 0x80000000);
        v23 = frnd(v22, 1000);
        mem<f32>(v12 + 48) = v18 - v23;
        mem<u16>(v12 + 52) = 2;
        mem<u16>(v12 + 54) = 76;
        { u64 id_ = name2id("ZAZO_00E"); v24 = (u32)(id_ >> 32); v25 = (u32)id_; }
        mem<u32>(v12 + 60) = P(v25);
        mem<u32>(v12 + 56) = P(v24);
        mem<u32>(v12 + 64) = P(mem<s32>(gc<u8>(0x80389A78) + 4 * (game_rand() % 3)));
        mem<u32>(v12 + 68) = P(t->at<u32>(232) + v13);
        ++v19;
        v13 += make_beam00(P((u8*)v12), P(t));
        v20 += 120;
        v12 += 72;
      }
      while ( v19 < 3 );
      t->at<u32>(32) = 0;
      ++t->at<u8>(24);
    }
    else if ( v7 >= 1 )
    {
      if ( v7 < 3 )
      {
        v26 = mem<u32>(a1 + 32);
        mem<u32>(a1 + 32) = P(v26 + 1);
        if ( v26 >= 60 )
          kill_task(P(a1));
      }
    }
    else if ( v7 >= 0 )
    {
      v8 = mem<s16>(a1 + 40);
      v9 = mem<u32>(v6 + 168);
      if ( v8 == 486 )
      {
        v9 += 30000;
      }
      else if ( v8 == 485 )
      {
        v9 += 15000;
      }
      t->at<u32>(228) = P(v9);
      t->at<u32>(232) = P(v9 + 216);
      v10 = P(t->at<u32>(228));
      mem<f32>(v10 + (4)) = mem<f32>(v6 + 152);
      mem<f32>(v10 + (5)) = mem<f32>(v6 + 156);
      mem<f32>(v10 + (6)) = mem<f32>(v6 + 160);
      mem<f32>(v10 + (22)) = mem<f32>(v6 + 152);
      mem<f32>(v10 + (23)) = mem<f32>(v6 + 156);
      mem<f32>(v10 + (24)) = mem<f32>(v6 + 160);
      mem<f32>(v10 + (40)) = mem<f32>(v6 + 152);
      mem<f32>(v10 + (41)) = mem<f32>(v6 + 156);
      mem<f32>(v10 + (42)) = mem<f32>(v6 + 160);
      v11 = P(t->at<u32>(228));
      mem<f32>(v11 + (1)) = mem<f32>(v6 + 140);
      mem<f32>(v11 + (2)) = mem<f32>(v6 + 144);
      mem<f32>(v11 + (3)) = mem<f32>(v6 + 148);
      mem<f32>(v11 + (19)) = mem<f32>(v6 + 140);
      mem<f32>(v11 + (20)) = mem<f32>(v6 + 144);
      mem<f32>(v11 + (21)) = mem<f32>(v6 + 148);
      mem<f32>(v11 + (37)) = mem<f32>(v6 + 140);
      mem<f32>(v11 + (38)) = mem<f32>(v6 + 144);
      mem<f32>(v11 + (39)) = mem<f32>(v6 + 148);
      ++t->at<u8>(24);
    }
  }
  return;
}

// 801859C8 eparts1672_move__FP7task_st
void eparts1672_move(task_st* t) {
    alignas(8) u8 frame_[96] = {};  // original stack layout
    f32 (&v31)[4] = *reinterpret_cast<f32 (*)[4]>(frame_ + 8);
    f64& v32 = *reinterpret_cast<f64*>(frame_ + 24);
    s32& v34 = *reinterpret_cast<s32*>(frame_ + 36);
    s64& v35 = *reinterpret_cast<s64*>(frame_ + 40);
    f64& v36 = *reinterpret_cast<f64*>(frame_ + 48);
    f64& v37 = *reinterpret_cast<f64*>(frame_ + 56);
    s32 result = 0;
    s32 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    s32 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    s32 v16 = 0;
    f64 v17 = 0;
    f64 v18 = 0;
    f64 v19 = 0;
    u32* v20 = nullptr;
    s32 v21 = 0;
    s32 v22 = 0;
    f64 v23 = 0;
    f64 v24 = 0;
    u32 v25 = 0;
    s32 v26 = 0;
    s32 v27 = 0;
    s16 v28 = 0;
    s16 v29 = 0;

  result = (s32)&g_frameCount;
  if ( g_pauseCount )
    goto LABEL_18;
  v4 = (s8)t->at<u8>(24);
  if ( v4 == 1 )
  {
    t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x80389B18))), t->at<u16>(40)));
    set_seq3(P(mem<u32>((u32)((gc<u8>(0x80389B18))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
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
      v32 = (rnd(15) + 90) ^ 0x80000000;
      v5 = 0.0f;
      v6 = 500.0f;
      v7 = 65536.0f;
      v8 = 360.0;
      t->at<f32>(256) = (f64)(s32)(((u32)(s64)(v32)) ^ 0x80000000);
      t->at<f32>(52) = v5;
      t->at<f32>(44) = v5;
      t->at<f32>(48) = t->at<f32>(48) - (f32)v6;
      v34 = (s32)((f32)((f32)v7 * t->at<f32>(256)) / v8);
      v9 = get_cos(v34);
      v10 = v9;
      v11 = game_rand();
      v12 = 65536.0f;
      v13 = 360.0;
      v35 = (u32)((v11 % 5 + 50) ^ 0x80000000);
      t->at<f32>(216) = (f32)((f64)(s32)(((u32)(s64)(v35)) ^ 0x80000000)) * (f32)v10;
      v36 = (s32)((f32)((f32)v12 * t->at<f32>(256)) / v13);
      v14 = get_sin((s16)(u16)(s64)(v36));
      v15 = v14;
      v37 = (game_rand() % 5 + 30) ^ 0x80000000;
      t->at<f32>(224) = (f32)((f64)(s32)(((u32)(s64)(v37)) ^ 0x80000000)) * (f32)v15;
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
      v21 = t->at<s16>(496);
      v22 = mem<u32>(t->at<u32>(196));
      v36 = t->at<s16>(272) ^ 0x80000000;
      v37 = v22 ^ 0x80000000;
      v23 = t->at<f32>(56);
      v24 = (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v37)) ^ 0x80000000)) / 100.0f) * (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v36)) ^ 0x80000000)) / 100.0f) * (f32)v23));
      v25 = set_rgba(P(mem<u32>((gc<u8>(0x80389B18)) + 4 * (5 * v21 + 1))), t->at<u16>(276));
      v26 = t->at<s16>(242);
      v27 = t->at<s16>(496);
      v35 = (v26 << 16) ^ 0x80000000;
      v28 = static_cast<u16>(t->at<u32>(332)) + mem<u16>((gc<u8>(0x80389B18)) + 2 * (10 * v27 + 1));
      v29 = t->at<u16>(270);
      v34 = (s32)(((f64)(s32)(((u32)(s64)(v35)) ^ 0x80000000)) / 360.0);
      disp_sprite3d2(v31[0], v31[1], v31[2], 0, v34, v28, v29, v24, v24, v25);
    }
    goto LABEL_20;
  }
  v16 = t->at<u32>(32);
  t->at<u32>(32) = P(v16 + 1);
  if ( v16 <= 15 )
  {
    v19 = 5.0f;
    t->at<f32>(44) = ppc_fmadds(5.0f, t->at<f32>(216), t->at<f32>(44));
    t->at<f32>(52) = ppc_fmadds((f32)v19, t->at<f32>(224), t->at<f32>(52));
  }
  else
  {
    v17 = 2.0f;
    v18 = 1.02f;
    t->at<f32>(44) = ppc_fmadds(2.0f, t->at<f32>(216), t->at<f32>(44));
    t->at<f32>(52) = ppc_fmadds((f32)v17, t->at<f32>(224), t->at<f32>(52));
    t->at<f32>(216) = t->at<f32>(216) / (f32)v18;
    t->at<f32>(224) = t->at<f32>(224) / (f32)v18;
  }
  do_seq2(P(&t->at<u8>(260)));
  if ( !t->at<u16>(266) )
  {
    t->at<f32>(48) = t->at<f32>(48) - 5.0f;
    unit_matrix(P(&t->at<u8>(88)));
    trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
    mul_matrix(P(&t->at<u8>(136)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
    unit_vector3d(P((u8*)v31));
    rot_trans_vect(P((u8*)v31), P((u8*)v31), P(&t->at<u8>(88)));
    goto LABEL_18;
  }
  v20 = P(t->at<u32>(196));
  if ( v20 )
    mem<u32>(v20) = 1;
  kill_task(P(t));
LABEL_20:
  return;
}

// 80185DF4 effect347_move__FP7task_st
void effect347_move(task_st* t) {
    s32 result = 0;
    u32* v5 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v13 = 0;
    f64 v14 = 0;
    f64 v17 = 0;
    f64 v18 = 0;
    f64 v19 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x80389A88))), P(&t->at<u8>(260)));
      t->at<u32>(32) = 0;
      t->at<u32>(332) = 180;
      ++t->at<u8>(24);
      v5 = P(t->at<u32>(184));
      v6 = mem<u32>(v5 + (1));
      t->at<u32>(136) = P(mem<u32>(v5));
      t->at<u32>(140) = P(v6);
      v7 = mem<u32>(v5 + (3));
      t->at<u32>(144) = P(mem<u32>(v5 + (2)));
      t->at<u32>(148) = P(v7);
      v8 = mem<u32>(v5 + (5));
      t->at<u32>(152) = P(mem<u32>(v5 + (4)));
      t->at<u32>(156) = P(v8);
      v9 = mem<u32>(v5 + (7));
      t->at<u32>(160) = P(mem<u32>(v5 + (6)));
      t->at<u32>(164) = P(v9);
      v10 = mem<u32>(v5 + (9));
      t->at<u32>(168) = P(mem<u32>(v5 + (8)));
      t->at<u32>(172) = P(v10);
      v11 = mem<u32>(v5 + (11));
      t->at<u32>(176) = P(mem<u32>(v5 + (10)));
      t->at<u32>(180) = P(v11);
    }
    ++t->at<u32>(32);
    t->at<u32>(332) = 90;
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      if ( t->at<s16>(270) >= 0 )
      {
        v13 = 0;
        v14 = 100.0f;
        do
        {
          v19 = t->at<s16>(278) ^ 0x80000000;
          v17 = t->at<s16>(272) ^ 0x80000000;
          v18 = t->at<s16>(274) ^ 0x80000000;
          make_eparts( 2222, (f32)((f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v18)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v19)) ^ 0x80000000)) / (f32)v14) * t->at<f32>(56)), P(&t->at<u8>(136)), P(t->at<u32>(196)), nullptr, P(t));
          ++v13;
        }
        while ( v13 < 10 );
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        goto LABEL_12;
    }
    kill_task(P(t));
  }
LABEL_12:
  return;
}

// 80185FF4 effect348_move__FP7task_st
void effect348_move(task_st* t) {
    s32 result = 0;
    u8* v3 = nullptr;
    s32 v4 = 0;
    f64 v7 = 0;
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

  v3 = P(&t->at<u8>(24));
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( *v3 )
      goto LABEL_6;
    at<u16>(v3, 472) = P(get_set_no2(P((gc<u8>(0x8038A6B0))), 8u, at<u16>(v3, 16)));
    v4 = at<s16>(v3, 472);
    if ( v4 != -1 )
    {
      set_seq3(P(mem<u32>((u32)((gc<u8>(0x8038A6B0))) + 4 * (2 * v4 + 1))), P(v3 + 236));
      ++*v3;
LABEL_6:
      while ( !at<u16>(v3, 242) )
      {
        do_seq3(P(v3 + 236));
        result = at<s16>(v3, 246);
        if ( (result & 0x8000u) == 0 )
        {
          switch ( result )
          {
            case 32:
              v9 = at<s16>(v3, 248) ^ 0x80000000;
              at<f32>(v3, 192) = (f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000);
              v14 = at<s16>(v3, 250) ^ 0x80000000;
              at<f32>(v3, 196) = (f64)(s32)(((u32)(s64)(v14)) ^ 0x80000000);
              v16 = at<s16>(v3, 252) ^ 0x80000000;
              at<f32>(v3, 200) = (f64)(s32)(((u32)(s64)(v16)) ^ 0x80000000);
              rot_trans_vect(P(v3 + 192), P(v3 + 192), P(mem<u32>(reinterpret_cast<u8*>(v3) + 160)));
              unit_matrix(P(v3 + 64));
              trans_matrix2(at<f32>(v3, 192), -10.0f, at<f32>(v3, 200), P(v3 + 64));
              v20 = at<s16>(v3, 254) ^ 0x80000000;
              result = make_efc( at<s16>(v3, 246), P((s32)(v3 + 64)), 0, 0, P((s32)t), 0.0f, 0.0f, 0.0f, (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v20)) ^ 0x80000000)) / 100.0f) * at<f32>(v3, 32)));
              break;
            case 347:
              v7 = 100.0f;
              mem<u32>(&v3[4 * at<s16>(v3, 258) + 308]) = 100;
              v10 = at<s16>(v3, 254) ^ 0x80000000;
              v17 = at<s16>(v3, 250) ^ 0x80000000;
              result = make_efc( at<s16>(v3, 246), P(at<u32>(v3, 160)), P((s32)&v3[4 * at<s16>(v3, 258) + 308]), 0, P((s32)t), (f32)((f64)(s32)(at<s16>(v3, 248))), (f32)((f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000)), (f32)((f64)(s32)(at<s16>(v3, 252))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)) / (f32)v7) * at<f32>(v3, 32)));
              break;
            case 571:
              v11 = at<s16>(v3, 254) ^ 0x80000000;
              v21 = at<s16>(v3, 248) ^ 0x80000000;
              make_eparts( 571, (f32)((f64)(s32)(((u32)(s64)(v21)) ^ 0x80000000)), (f32)((f64)(s32)(at<s16>(v3, 250))), (f32)((f64)(s32)(at<s16>(v3, 252))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v11)) ^ 0x80000000)) / 100.0f) * at<f32>(v3, 32)), P(mem<u32>(reinterpret_cast<u8*>(v3) + 160)), nullptr, nullptr, P(t));
              break;
            case 265:
              v22 = at<s16>(v3, 248) ^ 0x80000000;
              at<f32>(v3, 192) = (f64)(s32)(((u32)(s64)(v22)) ^ 0x80000000);
              v18 = at<s16>(v3, 250) ^ 0x80000000;
              at<f32>(v3, 196) = (f64)(s32)(((u32)(s64)(v18)) ^ 0x80000000);
              v15 = at<s16>(v3, 252) ^ 0x80000000;
              at<f32>(v3, 200) = (f64)(s32)(((u32)(s64)(v15)) ^ 0x80000000);
              rot_trans_vect(P(v3 + 192), P(v3 + 192), P(mem<u32>(reinterpret_cast<u8*>(v3) + 160)));
              unit_matrix(P(v3 + 64));
              trans_matrix(at<f32>(v3, 192), at<f32>(v3, 196), at<f32>(v3, 200), P(v3 + 64));
              v12 = at<s16>(v3, 254) ^ 0x80000000;
              result = make_efc( at<s16>(v3, 246), P((s32)(v3 + 64)), 0, 0, P((s32)t), 0.0f, 0.0f, 0.0f, (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v12)) ^ 0x80000000)) / 100.0f) * at<f32>(v3, 32)));
              break;
            default:
              if ( at<u16>(v3, 258) == 1 )
              {
                v13 = at<s16>(v3, 254) ^ 0x80000000;
                v23 = at<s16>(v3, 248) ^ 0x80000000;
                v19 = at<s16>(v3, 250) ^ 0x80000000;
                result = make_efc( result, 0, 0, 0, P((s32)t), (f32)((f64)(s32)(((u32)(s64)(v23)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v19)) ^ 0x80000000)), (f32)((f64)(s32)(at<s16>(v3, 252))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v13)) ^ 0x80000000)) / 100.0f) * at<f32>(v3, 32)));
              }
              else
              {
                v24 = at<s16>(v3, 248) ^ 0x80000000;
                make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v24)) ^ 0x80000000)), (f32)((f64)(s32)(at<s16>(v3, 250))), (f32)((f64)(s32)(at<s16>(v3, 252))), (f32)((f32)((f32)((f64)(s32)(at<s16>(v3, 254))) / 100.0f) * at<f32>(v3, 32)), P(mem<u32>(reinterpret_cast<u8*>(v3) + 160)), P(mem<u32>(reinterpret_cast<u8*>(v3) + 172)), P(mem<u32>(reinterpret_cast<u8*>(v3) + 176)), P(t));
              }
              break;
          }
          at<u16>(v3, 246) = -1;
        }
        if ( !at<u16>(v3, 240) )
          return;
      }
    }
    return kill_task(P(t));
  }
  return;
}

// 80186530 effect365_move__FP7task_st
void effect365_move(task_st* t) {
    u32* v2 = nullptr;
    s32 result = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    u64 v6 = 0;
    u64 v7 = 0;

  v2 = P(t->at<u32>(200));
  if ( !t->at<u8>(24) )
    t->at<u8>(24) = 1;
  result = t->at<u32>(196);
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
  v5 = 17;
  if ( g_dispMode >= 2 )
    v5 = -17;
  if ( t->at<u16>(40) == 365 )
  {
    mul_matrix(P(t->at<u32>(184)), P((u8*)(mem<u32>(v2 + (12)) + 2760)), P(&t->at<u8>(88)));
    v6 = name2id("P_MWEH00");
    return disp_eob(P(&t->at<u8>(88)), P((u8*)(mem<u32>(v2 + (13)) + 3864)), v6, 0xFFFFFFFF, v5, 13);
  }
  else
  {
    mul_matrix(P(t->at<u32>(184)), P((u8*)(mem<u32>(v2 + (12)) + 3144)), P(&t->at<u8>(88)));
    v7 = name2id("P_MWEH01");
    return disp_eob(P(&t->at<u8>(88)), P((u8*)(mem<u32>(v2 + (14)) + 3864)), v7, 0xFFFFFFFF, v5, 13);
  }
}

// 80186674 eparts1673_move__FP7task_st
void eparts1673_move(task_st* t) {
    u8* v2 = nullptr;
    u8* v3 = nullptr;
    s32 result = 0;
    s32 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;

  v2 = P(&t->at<u8>(332));
  t->at<u16>(42) |= 2u;
  t->at<u16>(496) = P(get_set_no(P((gc<u8>(0x8038A970))), t->at<u16>(40)));
  v3 = P((gc<u8>(0x8038A970) + 1 * (20 * t->at<s16>(496))));
  mem<u16>(v2) = mem<u16>(v3);
  at<u16>(v2, 2) = P(at<u16>(v3, 2));
  at<u32>(v2, 4) = P(at<u32>(v3, 4));
  at<u32>(v2, 8) = P(at<u32>(v3, 8));
  at<u32>(v2, 12) = P(at<u32>(v3, 12));
  at<u32>(v2, 16) = P(at<u32>(v3, 16));
  if ( g_plBlend > 100 )
    at<u16>(v2, 2) += 2;
  result = get_set_no(P(v2), t->at<u16>(40));
  t->at<u16>(496) = P(result);
  v5 = t->at<s16>(40);
  if ( v5 == 2225 )
  {
    if ( !t->at<u8>(24) )
    {
      v6 = 0.0f;
      v7 = -5.0f;
      t->at<f32>(488) = 0.0f;
      t->at<f32>(484) = v7;
      t->at<f32>(480) = v6;
      t->at<f32>(476) = v6;
      t->at<f32>(472) = v6;
      t->at<f32>(468) = v6;
    }
    { sp3d_type03_move(P(t), P(v2)); return; }
  }
  if ( v5 >= 2225 )
  {
    if ( v5 >= 2227 )
      return;
    if ( !t->at<u8>(24) )
    {
      v8 = 0.0f;
      v9 = -25.0f;
      t->at<f32>(488) = 0.0f;
      v10 = 1.0f;
      t->at<f32>(484) = v9;
      t->at<f32>(480) = v8;
      t->at<f32>(476) = v8;
      t->at<f32>(472) = v10;
      t->at<f32>(468) = v8;
    }
    { sp3d_type03_move(P(t), P(v2)); return; }
  }
  if ( v5 == 2223 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 0.9f;
      t->at<u32>(480) = 255;
      t->at<u32>(476) = -252641281;
      t->at<u32>(472) = -252641281;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { mdl_type04_move(P(t), P((gc<u8>(0x8038A970)))); return; }
  }
  return;
}

// 80186828 effect367_move__FP7task_st
void effect367_move(task_st* t) {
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
      if ( (t->at<u16>(42) & 0x40) == 0 )
      {
        unit_matrix(P(&t->at<u8>(136)));
        trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(136)));
        t->at<u32>(184) = P(&t->at<u8>(136));
      }
      v3 = t->at<s16>(40);
      if ( v3 == 367 )
      {
        set_seq3(P((gc<u8>(0x8038A7A0))), P(&t->at<u8>(260)));
      }
      else if ( v3 == 368 )
      {
        set_seq3(P((gc<u8>(0x8038A7E0))), P(&t->at<u8>(260)));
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

// 801869C0 eparts1677_move__FP7task_st
void eparts1677_move(task_st* t) {
    s32 v1 = 0;
    f64 v2 = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;

  v1 = t->at<s16>(40);
  if ( v1 < 2231 )
  {
    if ( v1 < 2227 )
      return;
    if ( !t->at<u8>(24) )
    {
      v2 = 0.0f;
      v3 = -20.0f;
      t->at<f32>(488) = 0.0f;
      t->at<f32>(484) = v3;
      t->at<f32>(480) = v2;
      t->at<f32>(476) = v2;
      t->at<f32>(472) = v2;
      t->at<f32>(468) = v2;
    }
    { sp3d_type03_move(P(t), P((gc<u8>(0x8038ADD0)))); return; }
  }
  if ( v1 < 2234 )
  {
    if ( !t->at<u8>(24) )
    {
      v4 = 0.0f;
      v5 = -50.0f;
      t->at<f32>(488) = 0.0f;
      v6 = 2.0f;
      t->at<f32>(484) = v5;
      t->at<f32>(480) = v4;
      t->at<f32>(476) = v4;
      t->at<f32>(472) = v6;
      t->at<f32>(468) = v4;
    }
    { sp3d_type03_move(P(t), P((gc<u8>(0x8038ADD0)))); return; }
  }
  return;
}

// 80186A78 effect369_move__FP7task_st
void effect369_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x8038A9B0))), P(&t->at<u8>(260)));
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

// 80186BB8 eparts1688_move__FP7task_st
void eparts1688_move(task_st* t) {
    s32 v1 = 0;
    f64 v2 = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;

  v1 = t->at<s16>(40);
  if ( v1 == 2248 )
    { mdl_type00_move(P(t), P((gc<u8>(0x8038B9B0)))); return; }
  if ( v1 >= 2248 )
  {
    if ( v1 < 2255 )
    {
      if ( v1 == 2252 )
      {
        if ( !t->at<u8>(24) )
        {
          t->at<f32>(488) = 1.0f;
          v6 = 0.0f;
          t->at<u32>(480) = 9895935;
          v7 = -1550.0f;
          t->at<u32>(476) = 255;
          t->at<u32>(472) = 255;
          t->at<u32>(468) = 255;
          t->at<u32>(484) = 20;
          t->at<f32>(464) = v6;
          t->at<f32>(460) = v6;
          t->at<f32>(456) = v7;
          t->at<f32>(452) = v6;
          t->at<f32>(448) = v6;
          t->at<f32>(444) = v6;
          t->at<u32>(80) = 20;
        }
      }
      else
      {
        if ( v1 < 2252 )
        {
          if ( v1 >= 2250 )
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
            { sp3d_type01_move(P(t), P((gc<u8>(0x8038B9B0)))); return; }
          }
LABEL_34:
          if ( !t->at<u8>(24) )
          {
            t->at<f32>(488) = 1.0f;
            t->at<u32>(480) = 9895935;
            t->at<u32>(476) = 255;
            t->at<u32>(472) = 255;
            t->at<u32>(468) = 255;
            t->at<u32>(484) = 20;
          }
          { sp3d_type01_move(P(t), P((gc<u8>(0x8038B9B0)))); return; }
        }
        if ( !t->at<u8>(24) )
        {
          t->at<f32>(488) = 1.0f;
          v8 = 0.0f;
          t->at<u32>(480) = -1;
          v9 = -1550.0f;
          t->at<u32>(476) = 255;
          t->at<u32>(472) = 255;
          t->at<u32>(468) = 255;
          t->at<u32>(484) = 20;
          t->at<f32>(464) = v8;
          t->at<f32>(460) = v8;
          t->at<f32>(456) = v9;
          t->at<f32>(452) = v8;
          t->at<f32>(448) = v8;
          t->at<f32>(444) = v8;
          t->at<u32>(80) = 20;
        }
      }
      { sp3d_type04_move(P(t), P((gc<u8>(0x8038B9B0)))); return; }
    }
    if ( v1 != 2305 )
      return;
    goto LABEL_34;
  }
  if ( v1 == 2241 )
  {
    if ( !t->at<u8>(24) )
      t->at<f32>(76) = 0.15f;
  }
  else
  {
    if ( v1 >= 2241 )
    {
      if ( v1 == 2243 )
      {
        if ( !t->at<u8>(24) )
        {
          v4 = 0.0f;
          v5 = -1550.0f;
          t->at<f32>(488) = 0.0f;
          t->at<f32>(484) = v4;
          t->at<f32>(480) = v5;
          t->at<f32>(476) = v4;
          t->at<f32>(472) = v4;
          t->at<f32>(468) = v4;
          t->at<u32>(80) = 20;
        }
      }
      else
      {
        if ( v1 >= 2243 )
          { mdl_type03_move(P(t), P((gc<u8>(0x8038B9B0)))); return; }
        if ( !t->at<u8>(24) )
        {
          v2 = 0.0f;
          t->at<f32>(76) = -0.05f;
          v3 = -1550.0f;
          t->at<f32>(488) = v2;
          t->at<f32>(484) = v2;
          t->at<f32>(480) = v3;
          t->at<f32>(476) = v2;
          t->at<f32>(472) = v2;
          t->at<f32>(468) = v2;
          t->at<u32>(80) = 20;
        }
      }
      { mdl_type05_move(P(t), P((gc<u8>(0x8038B9B0)))); return; }
    }
    if ( v1 == 2239 )
      { mdl_type01_move(P(t), P((gc<u8>(0x8038B9B0)))); return; }
    if ( v1 >= 2239 )
    {
      if ( !t->at<u8>(24) )
        t->at<f32>(76) = -0.1f;
    }
    else if ( v1 < 2238 )
    {
      return;
    }
  }
  { mdl_type00_move(P(t), P((gc<u8>(0x8038B9B0)))); return; }
}

// 80186EA8 effect370_move__FP7task_st
void effect370_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x8038AE60))), P(&t->at<u8>(260)));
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

// 80186FE8 eparts1684_move__FP7task_st
void eparts1684_move(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    f64 v9 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = mem<u32>(a1 + 12);
  if ( (mem<u16>(v2 + 42) & 0x40) == 0 )
  {
    v4 = mem<u32>(a1 + 32) + 1;
    t->at<u32>(32) = P(v4);
    v5 = mem<u32>(v2 + 332);
    if ( v4 >= v5 )
    {
      v9 = v5 ^ 0x80000000;
    }
    else
    {
      v9 = t->at<u32>(32) ^ 0x80000000;
    }
    t->at<f32>(60) = 0.5f + (f32)((f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)) / 100.0f);
    v6 = t->at<s16>(40);
    if ( v6 == 2236 )
    {
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 1.0f;
        t->at<u32>(480) = -2133000193;
        t->at<u32>(476) = 255;
        t->at<u32>(472) = 255;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 20;
        t->at<u32>(192) = P(set_efc_loop(86, 0x80000000));
      }
      sp3d_type01_move(P(t), P((gc<u8>(0x8038BE28))));
    }
    else
    {
      if ( v6 >= 2236 )
      {
        if ( v6 >= 2238 )
          goto LABEL_35;
        goto LABEL_31;
      }
      if ( v6 != 2234 )
      {
        if ( v6 < 2234 )
          goto LABEL_35;
LABEL_31:
        sp3d_type00_move(P(t), P((gc<u8>(0x8038BE28))));
        goto LABEL_35;
      }
      if ( !t->at<u8>(24) )
        t->at<u32>(192) = P(set_efc_loop(0, 0x80000000));
      mdl_type02_move(P(t), P((gc<u8>(0x8038BE28))));
    }
LABEL_35:
    if ( mem<u32>(t->at<u32>(196)) == -1 )
    {
      v7 = t->at<u32>(36) + 1;
      t->at<u32>(36) = P(v7);
      if ( v7 >= 30 )
        return kill_task(P(t));
    }
    a1 = P(t->at<u32>(196));
    if ( mem<u32>(a1) == -2 )
      return kill_task(P(t));
    return;
  }
  v3 = mem<s16>(a1 + 40);
  if ( v3 == 2236 )
  {
    if ( !mem<u8>(a1 + 24) )
    {
      mem<f32>(a1 + 488) = 1.0f;
      mem<u32>(a1 + 480) = -2133000193;
      mem<u32>(a1 + 476) = 255;
      mem<u32>(a1 + 472) = 255;
      mem<u32>(a1 + 468) = 255;
      mem<u32>(a1 + 484) = 20;
      mem<u32>(a1 + 192) = P(set_efc_loop(86, 0x80000000));
    }
    a1 = P((u32)sp3d_type01_move(P(t), P((gc<u8>(0x8038BE28)))));
  }
  else
  {
    if ( v3 >= 2236 )
    {
      if ( v3 >= 2238 )
        goto LABEL_16;
      goto LABEL_12;
    }
    if ( v3 != 2234 )
    {
      if ( v3 < 2234 )
        goto LABEL_16;
LABEL_12:
      a1 = P((u32)sp3d_type00_move(P(a1), P((gc<u8>(0x8038BE28)))));
      goto LABEL_16;
    }
    if ( !mem<u8>(a1 + 24) )
      mem<u32>(a1 + 192) = P(set_efc_loop(0, 0x80000000));
    a1 = P((u32)mdl_type02_move(P(t), P((gc<u8>(0x8038BE28)))));
  }
LABEL_16:
  if ( mem<s16>(v2 + 204) <= 0 )
    return kill_task(P(t));
  return;
}

// 8018728C effect371_move__FP7task_st
void effect371_move(task_st* t) {
    s16 v12 = 0;
    s32 result = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32* v16 = nullptr;
    s32 v17 = 0;
    s32 v18 = 0;
    s16 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;
    s32 v22 = 0;
    s16* v23 = nullptr;
    s32 v24 = 0;
    s16 v25 = 0;
    s16 v26 = 0;
    u32* v27 = nullptr;
    s16 v29 = 0;
    f64 v30 = 0;
    s32 v31 = 0;
    f64 v32 = 0;
    s32 v33 = 0;
    f64 v34 = 0;
    s32 v35 = 0;
    f64 v36 = 0;
    s16* v37 = nullptr;
    f64 v38 = 0;
    f64 v39 = 0;
    s32 v40 = 0;
    f64 v41 = 0;
    s32 v42 = 0;
    f64 v43 = 0;
    f64 v44 = 0;
    f64 v45 = 0;
    s32 v46 = 0;
    s32 v47 = 0;
    s32 v49 = 0;
    f64 v50 = 0;
    f64 v51 = 0;
    s32 v52 = 0;
    f64 v53 = 0;
    s32 v54 = 0;
    f64 v55 = 0;
    f64 v56 = 0;
    f64 v57 = 0;
    f64 v58 = 0;
    f64 v59 = 0;
    f64 v60 = 0;
    f64 v61 = 0;
    s32 v62 = 0;
    s32 v63 = 0;
    f64 v64 = 0;
    f64 v65 = 0;
    s32 v66 = 0;
    f64 v77 = 0;
    f64 v78 = 0;
    f64 v79 = 0;
    s32 v80 = 0;
    s32 v81 = 0;
    f64 v82 = 0;
    f64 v83 = 0;
    f64 v84 = 0;
    f64 v85 = 0;
    f64 v86 = 0;
    f64 v87 = 0;
    f64 v88 = 0;
    f64 v89 = 0;

  if ( (t->at<u16>(42) & 0x40) != 0 )
  {
    if ( t->at<u8>(24) == 1 )
    {
      if ( !(mem<s32>(gc<u8>(0x804A2060) + 4 * (0)) % 0x14u) )
        make_particle( 2581, t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 1.0f, P(&t->at<u8>(88)), P(t->at<u32>(196)), nullptr, P(t));
    }
    else if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x8038BB18))), P(&t->at<u8>(260)));
      unit_vector3d(P(&t->at<u8>(216)));
      rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(&t->at<u8>(136)));
      t->at<f32>(44) = t->at<f32>(216);
      t->at<f32>(48) = t->at<f32>(220);
      t->at<f32>(52) = t->at<f32>(224);
      ++t->at<u8>(24);
    }
    while ( 1 )
    {
      if ( !t->at<u16>(266) )
        do_seq3(P(&t->at<u8>(260)));
      v12 = t->at<u16>(204) - 1;
      t->at<u16>(204) = P(v12);
      if ( v12 < 0 )
        goto LABEL_57;
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        v77 = t->at<s16>(278) ^ 0x80000000;
        make_eparts( result, t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v77)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), nullptr, nullptr, nullptr, P(t));
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        goto LABEL_66;
    }
  }
  result = (s32)&G<u8>(0x804A0000);
  v14 = t->at<u32>(200);
  if ( !g_pauseCount )
  {
    v15 = (s8)t->at<u8>(24);
    if ( v15 == 1 )
    {
      if ( !(mem<s32>(gc<u8>(0x804A2060) + 4 * (0)) % 0x14u) )
      {
        v16 = P(t->at<u32>(196));
        if ( mem<s32>(v16) != -3 )
          make_particle( 2581, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), 1.0f, P(&t->at<u8>(88)), P(v16), nullptr, P(t));
      }
      v17 = mem<u32>(t->at<u32>(196));
      if ( v17 == -1 )
      {
        set_seq3(P((gc<u8>(0x8038BB78))), P(&t->at<u8>(260)));
        ++t->at<u8>(24);
      }
      else
      {
        if ( v17 == -2 )
        {
LABEL_57:
          kill_task(P(t));
          goto LABEL_66;
        }
        if ( v17 != -3 )
          t->at<u32>(332) = P(v17);
      }
    }
    else if ( v15 >= 1 )
    {
      if ( v15 < 3 && t->at<s16>(268) >= 65 )
      {
        v18 = t->at<u32>(332);
        if ( v18 == 100 )
        {
          v19 = 4;
        }
        else if ( v18 <= 74 )
        {
          if ( v18 <= 50 )
            v19 = v18 > 25;
          else
            v19 = 2;
        }
        else
        {
          v19 = 3;
        }
        v20 = mem<u32>(v14 + 164);
        v21 = 12 * v19;
        v22 = 0;
        v23 = P((s16*)((char*)(gc<u8>(0x8038BE84)) + v21));
        v24 = mem<s16>((char*)(gc<u8>(0x8038BE84)) + v21 + 6);
        if ( mem<u16>((char*)(gc<u8>(0x8038BE84)) + v21 + 4) )
          v25 = 90 / mem<s16>(v23 + (2));
        else
          v25 = 0;
        if ( (u16)v24 )
          v26 = 90 / mem<s16>(v23 + (3));
        else
          v26 = 0;
        v27 = P((u32*)((char*)(gc<u8>(0x8038BE84)) + v21));
        v29 = v19 + 76;
        v30 = 360.0;
        v31 = mem<u32>(v14 + 164);
        v32 = 8000.0f;
        v33 = mem<s16>((char*)(gc<u8>(0x8038BE84)) + v21 + 4);
        v34 = 3000.0f;
        v35 = v25;
        v36 = -1000.0f;
        v37 = P((s16*)((char*)(gc<u8>(0x8038BE8C)) + v21));
        v38 = 0.3f;
        v39 = 0.7f;
        v40 = 0;
        v41 = 0.0f;
        v42 = 0;
        v43 = 0.5f;
        while ( v40 < v33 )
        {
          v78 = ((v42 - 135) << 16) ^ 0x80000000;
          mem<f32>(v31 + 4) = t->at<f32>(216);
          mem<f32>(v31 + 8) = t->at<f32>(220);
          mem<f32>(v31 + 12) = t->at<f32>(224);
          v80 = (s32)(((f64)(s32)(((u32)(s64)(v78)) ^ 0x80000000)) / v30);
          v44 = get_sin(v80);
          mem<f32>(v31 + 16) = ppc_fmadds((f32)v32, (f32)v44, (f32)v34);
          mem<f32>(v31 + 20) = v36;
          v45 = get_cos(v80);
          mem<f32>(v31 + 24) = (f32)v32 * (f32)v45;
          mem<u16>(v31) = 1;
          mem<u16>(v31 + 2) = 0;
          mem<f32>(v31 + 28) = v38;
          mem<f32>(v31 + 32) = v39;
          mem<f32>(v31 + 36) = v41;
          mem<f32>(v31 + 40) = v41;
          v82 = mem<s16>(v37) ^ 0x80000000;
          mem<f32>(v31 + 44) = (f64)(s32)(((u32)(s64)(v82)) ^ 0x80000000);
          mem<f32>(v31 + 48) = v43;
          mem<u16>(v31 + 52) = 3;
          mem<u16>(v31 + 54) = P(v29);
          { u64 id_ = name2id("ZAZO_00E"); v46 = (u32)(id_ >> 32); v47 = (u32)id_; }
          mem<u32>(v31 + 60) = P(v47);
          mem<u32>(v31 + 56) = P(v46);
          mem<u32>(v31 + 64) = P(mem<u32>(v27));
          mem<u32>(v31 + 68) = P(v20 + v22 + 936);
          v22 += make_beam00(P((u8*)v31), P(t));
          v42 += v35;
          ++v40;
          v31 += 72;
        }
        v49 = v33;
        v50 = 360.0;
        v51 = 3000.0f;
        v52 = v20 + 72 * v33;
        v53 = 0.0f;
        v54 = v33 + v24;
        v55 = 0.3f;
        v56 = 0.7f;
        v57 = 0.5f;
        while ( v49 < v54 )
        {
          mem<f32>(v52 + 4) = t->at<f32>(216);
          mem<f32>(v52 + 8) = t->at<f32>(220);
          v83 = ((v26 * (v49 - v33) - 135) << 16) ^ 0x80000000;
          mem<f32>(v52 + 12) = t->at<f32>(224);
          v81 = (s32)(((f64)(s32)(((u32)(s64)(v83)) ^ 0x80000000)) / v50);
          v58 = get_sin(v81);
          v59 = v58;
          v79 = (rnd(1000) + 8000) ^ 0x80000000;
          mem<f32>(v52 + 16) = ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v79)) ^ 0x80000000)), (f32)v59, (f32)v51);
          mem<f32>(v52 + 20) = v53;
          v60 = get_cos(v81);
          v61 = v60;
          v85 = (rnd(1000) + 8000) ^ 0x80000000;
          mem<f32>(v52 + 24) = (f32)((f64)(s32)(((u32)(s64)(v85)) ^ 0x80000000)) * (f32)v61;
          mem<u16>(v52) = 1;
          mem<u16>(v52 + 2) = -90;
          mem<f32>(v52 + 28) = v55;
          mem<f32>(v52 + 32) = v56;
          mem<f32>(v52 + 36) = v51;
          mem<f32>(v52 + 40) = v51;
          v86 = mem<s16>(v37) ^ 0x80000000;
          mem<f32>(v52 + 44) = (f64)(s32)(((u32)(s64)(v86)) ^ 0x80000000);
          mem<f32>(v52 + 48) = v57;
          mem<u16>(v52 + 52) = 3;
          mem<u16>(v52 + 54) = P(v29);
          { u64 id_ = name2id("ZAZO_00E"); v62 = (u32)(id_ >> 32); v63 = (u32)id_; }
          mem<u32>(v52 + 60) = P(v63);
          mem<u32>(v52 + 56) = P(v62);
          mem<u32>(v52 + 64) = P(mem<u32>(v27));
          mem<u32>(v52 + 68) = P(v20 + v22 + 936);
          v22 += make_beam00(P((u8*)v52), P(t));
          v52 += 72;
          ++v49;
        }
        ++t->at<u8>(24);
      }
    }
    else if ( v15 >= 0 )
    {
      set_seq3(P((gc<u8>(0x8038BB18))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    unit_matrix(P(&t->at<u8>(88)));
    mul_matrix(P(mem<u32>(v14 + 12)), P((u8*)(mem<u32>(v14 + 48) + 5304)), P(&t->at<u8>(88)));
    rot_trans_vect(P((gc<u8>(0x8038BE78))), P(&t->at<u8>(216)), P(&t->at<u8>(88)));
    unit_matrix(P(&t->at<u8>(88)));
    trans_matrix(t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), P(&t->at<u8>(88)));
    do
    {
      if ( t->at<u8>(24) )
        do_seq3(P(&t->at<u8>(260)));
      if ( t->at<u16>(266) && (s8)t->at<u8>(24) >= 2 )
        goto LABEL_57;
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( result == 63 )
        {
          v87 = t->at<s16>(278) ^ 0x80000000;
          result = make_efc( 63, P(t->at<u32>(184)), 0, 0, P((s32)t), 0.0f, 0.0f, 0.0f, (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v87)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)));
        }
        else if ( result == 1848 )
        {
          v88 = rnd(1000) ^ 0x80000000;
          v64 = (f32)((f32)((f64)(s32)(t->at<s16>(276))) + (f32)((f64)(s32)(((u32)(s64)(v88)) ^ 0x80000000)));
          v84 = rnd(1000) ^ 0x80000000;
          v65 = (f32)((f32)((f64)(s32)(t->at<s16>(274))) + (f32)((f64)(s32)(((u32)(s64)(v84)) ^ 0x80000000)));
          v66 = rnd(1000);
          make_eparts( t->at<u16>(270), (f32)((f32)((f64)(s32)(t->at<s16>(272))) + (f32)((f64)(s32)(v66))), v65, v64, (f32)((f32)((f32)((f64)(s32)(t->at<s16>(278))) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(88)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
        }
        else
        {
          v89 = t->at<s16>(278) ^ 0x80000000;
          make_eparts( result, 0.0f, 0.0f, 0.0f, (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v89)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(88)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(270) = -1;
      }
    }
    while ( t->at<u16>(264) );
  }
LABEL_66:
  return;
}

// 80187BD8 eparts1705_move__FP7task_st
void eparts1705_move(task_st* t) {
    s32 v1 = 0;

  v1 = t->at<s16>(40);
  if ( v1 == 2258 )
  {
    if ( !t->at<u8>(24) )
      t->at<f32>(76) = 0.02f;
    { mdl_type00_move(P(t), P((gc<u8>(0x8038C200)))); return; }
  }
  if ( v1 < 2258 )
  {
    if ( v1 != 2256 )
    {
      if ( v1 >= 2256 )
      {
        if ( !t->at<u8>(24) )
          t->at<f32>(76) = 0.05f;
      }
      else
      {
        if ( v1 < 2255 )
          return;
        if ( !t->at<u8>(24) )
          t->at<f32>(76) = 0.01f;
      }
      { mdl_type00_move(P(t), P((gc<u8>(0x8038C200)))); return; }
    }
    if ( !t->at<u8>(24) )
      t->at<f32>(76) = 0.02f;
    { mdl_type01_move(P(t), P((gc<u8>(0x8038C200)))); return; }
  }
  if ( v1 < 2262 )
  {
    if ( v1 >= 2260 )
      { mdl_type01_move(P(t), P((gc<u8>(0x8038C200)))); return; }
    if ( !t->at<u8>(24) )
      t->at<f32>(76) = 0.04f;
    { mdl_type00_move(P(t), P((gc<u8>(0x8038C200)))); return; }
  }
  return;
}

// 80187CF0 effect372_move__FP7task_st
void effect372_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x8038BEC0))), P(&t->at<u8>(260)));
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

// 80187E30 eparts1716_move__FP7task_st
void eparts1716_move(task_st* t) {
    s32 v1 = 0;

  if ( !t->at<u8>(25) )
  {
    t->at<u16>(42) |= 1u;
    t->at<u16>(42) |= 2u;
    ++t->at<u8>(25);
  }
  v1 = t->at<s16>(40);
  if ( v1 == 2271 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 1.0f;
      t->at<u32>(480) = -939498241;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x8038C5F0)))); return; }
  }
  else if ( v1 < 2271 && v1 >= 2266 )
  {
    { mdl_type00_move(P(t), P((gc<u8>(0x8038C5F0)))); return; }
  }
  return;
}

// 80187EEC eparts1712_move__FP7task_st
void eparts1712_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;

  if ( !t->at<u8>(25) )
  {
    t->at<u32>(192) = P(set_efc_loop(0, 0x80000000));
    t->at<u16>(42) |= 1u;
    t->at<u16>(42) |= 2u;
    ++t->at<u8>(25);
  }
  result = t->at<u32>(196);
  v3 = mem<u32>(result);
  if ( mem<u32>(result) != 1 )
  {
    if ( mem<s32>(result) >= 1 )
    {
      if ( v3 < 4 )
        return kill_task(P(t));
    }
    else if ( v3 >= 0 )
    {
      return;
    }
  }
  v4 = t->at<s16>(40);
  if ( v4 == 2264 )
    { mdl_type00_move(P(t), P((gc<u8>(0x8038C5F0)))); return; }
  if ( v4 < 2264 )
  {
    if ( v4 != 2262 )
    {
      if ( v4 < 2262 )
        return;
      if ( !t->at<u8>(24) )
        t->at<f32>(76) = -0.05f;
    }
    { mdl_type00_move(P(t), P((gc<u8>(0x8038C5F0)))); return; }
  }
  if ( v4 < 2266 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 1.0f;
      t->at<u32>(480) = 16724735;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x8038C5F0)))); return; }
  }
  return;
}

// 80188040 effect373_move__FP7task_st
void effect373_move(task_st* t) {
    s32 v4 = 0;
    f64 v6 = 0;
    s16* v7 = nullptr;
    s32 j = 0;
    f64 v10 = 0;
    s16* v11 = nullptr;
    s32 i = 0;
    f64 v16 = 0;
    f64 v17 = 0;
    f64 v18 = 0;
    f64 v19 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  if ( !g_pauseCount )
  {
    v4 = (s8)mem<u8>(a1 + 24);
    if ( v4 == 10 )
    {
      v10 = 100.0f;
      v11 = P((s16*)(gc<u8>(0x8038C2D0)));
      for ( i = 0; i < 6; ++i )
      {
        v17 = mem<s16>(v11 + (5)) ^ 0x80000000;
        v19 = mem<s16>(v11 + (2)) ^ 0x80000000;
        make_eparts( mem<s16>(v11 + (1)), (f32)((f64)(s32)(((u32)(s64)(v19)) ^ 0x80000000)), (f32)((f64)(s32)(mem<s16>(v11 + (3)))), (f32)((f64)(s32)(mem<s16>(v11 + (4)))), (f32)(t->at<f32>(56) * (f32)((f32)((f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000)) / (f32)v10)), P(&t->at<u8>(136)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
        v11 += 8;
      }
      ++t->at<u8>(24);
    }
    else if ( v4 >= 10 )
    {
      if ( v4 < 12 )
      {
        kill_task(P(a1));
        goto LABEL_21;
      }
    }
    else if ( !mem<u8>(a1 + 24) )
    {
      unit_matrix(P(a1 + 136));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(136)));
      v6 = 100.0f;
      v7 = P((s16*)(gc<u8>(0x8038C290)));
      for ( j = 0; j < 4; ++j )
      {
        v18 = mem<s16>(v7 + (5)) ^ 0x80000000;
        v16 = mem<s16>(v7 + (2)) ^ 0x80000000;
        make_eparts( mem<s16>(v7 + (1)), (f32)((f64)(s32)(((u32)(s64)(v16)) ^ 0x80000000)), (f32)((f64)(s32)(mem<s16>(v7 + (3)))), (f32)((f64)(s32)(mem<s16>(v7 + (4)))), (f32)(t->at<f32>(56) * (f32)((f32)((f64)(s32)(((u32)(s64)(v18)) ^ 0x80000000)) / (f32)v6)), P(&t->at<u8>(136)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
        v7 += 8;
      }
      ++t->at<u8>(24);
    }
    a1 = P(t->at<u32>(196));
    if ( mem<u32>(a1) == 2 )
    {
      t->at<u8>(24) = 11;
    }
    else if ( mem<s32>(a1) >= 2 && mem<s32>(a1) < 4 && (s8)t->at<u8>(24) < 10 )
    {
      t->at<u8>(24) = 10;
    }
  }
LABEL_21:
  return;
}

// 801882D0 eparts1725_move__FP7task_st
void eparts1725_move(task_st* t) {
    s32 v1 = 0;

  v1 = t->at<s16>(40);
  if ( v1 == 2277 )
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
    { sp3d_type01_move(P(t), P((gc<u8>(0x8038CC48)))); return; }
  }
  if ( v1 >= 2277 )
  {
    if ( v1 >= 2279 )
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
    { sp3d_type01_move(P(t), P((gc<u8>(0x8038CC48)))); return; }
  }
  if ( v1 >= 2275 )
    { mdl_type03_move(P(t), P((gc<u8>(0x8038CC48)))); return; }
  return;
}

// 801883AC eparts1724_move__FP7task_st
void eparts1724_move(task_st* t) {
    f64 v1 = 0;
    f64 v2 = 0;

  if ( t->at<u16>(40) == 2274 )
  {
    if ( !t->at<u8>(24) )
    {
      v1 = 0.0f;
      v2 = -10.0f;
      t->at<f32>(488) = 0.0f;
      t->at<f32>(484) = v2;
      t->at<f32>(480) = v1;
      t->at<f32>(476) = v1;
      t->at<f32>(472) = v1;
      t->at<f32>(468) = v1;
    }
    { mdl_type05_move(P(t), P((gc<u8>(0x8038CC48)))); return; }
  }
  return;
}

// 80188410 eparts1722_move__FP7task_st
void eparts1722_move(task_st* t) {
    s32 v1 = 0;

  v1 = t->at<s16>(40);
  if ( v1 == 2273 )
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
    { sp3d_type01_move(P(t), P((gc<u8>(0x8038CC48)))); return; }
  }
  else if ( v1 == 2272 )
  {
    { mdl_type01_move(P(t), P((gc<u8>(0x8038CC48)))); return; }
  }
  return;
}

// 80188498 effect374_move__FP7task_st
void effect374_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;

  result = (s32)(gc<u8>(0x8038C6B8));
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      v3 = t->at<s16>(40);
      if ( v3 == 375 )
      {
        set_seq3(P((gc<u8>(0x8038C708))), P(&t->at<u8>(260)));
      }
      else if ( v3 >= 375 )
      {
        if ( v3 < 377 )
          set_seq3(P((gc<u8>(0x8038C748))), P(&t->at<u8>(260)));
      }
      else if ( v3 >= 374 )
      {
        set_seq3(P((gc<u8>(0x8038C6B8))), P(&t->at<u8>(260)));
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

// 80188624 effect377_move__FP7task_st
void effect377_move(task_st* t) {
    f32* v2 = nullptr;
    s32 result = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;

  v2 = P((f32*)(gc<u8>(0x8038CCD8)));
  result = g_stage;
  v4 = g_plX;
  v5 = g_plZ;
  v6 = 255;
  while ( mem<u32>(v2) != -1 )
  {
    if ( g_stage != mem<u32>(v2) || g_area != mem<u32>(reinterpret_cast<u8*>(v2) + 4) || mem<f32>(v2 + (2)) > v4 || v4 > mem<f32>(v2 + (4)) || mem<f32>(v2 + (5)) > v5 || v5 > mem<f32>(v2 + (3)) )
    {
      v2 += 6;
      if ( --v6 )
        continue;
    }
    v7 = mem<s16>(((u32)(g_plChr)) + 8);
    switch ( v7 )
    {
      case 1:
        v8 = mem<s16>(((u32)(g_plChr)) + 12);
        if ( v8 == 9 )
        {
          rot_trans_vect(P((gc<u8>(0x8038CD74))), P(&t->at<u8>(44)), P(&G<u8>(0x803E75C4)));
          clg_floor_check(t->at<f32>(44), t->at<f32>(52), P(&t->at<u8>(48)), nullptr, nullptr);
          make_efc( 367, 0, 0, 0, P((s32)t), t->at<f32>(44), (f32)(-200.0f + t->at<f32>(48)), t->at<f32>(52), 1.0f);
        }
        else if ( v8 == 37 )
        {
          rot_trans_vect(P((gc<u8>(0x8038CD80))), P(&t->at<u8>(44)), P(&G<u8>(0x803E75C4)));
          clg_floor_check(t->at<f32>(44), t->at<f32>(52), P(&t->at<u8>(48)), nullptr, nullptr);
          make_efc( 367, 0, 0, 0, P((s32)t), t->at<f32>(44), (f32)(-200.0f + t->at<f32>(48)), t->at<f32>(52), 1.0f);
        }
        break;
      case 2:
        v9 = mem<s16>(((u32)(g_plChr)) + 12);
        if ( (u16)v9 )
        {
          if ( v9 == 20 )
          {
            rot_trans_vect(P((gc<u8>(0x8038CD2C))), P(&t->at<u8>(44)), P(&G<u8>(0x803E75C4)));
            clg_floor_check(t->at<f32>(44), t->at<f32>(52), P(&t->at<u8>(48)), nullptr, nullptr);
            make_efc( 368, 0, 0, 0, P((s32)t), t->at<f32>(44), (f32)(-200.0f + t->at<f32>(48)), t->at<f32>(52), 1.0f);
          }
        }
        else
        {
          rot_trans_vect(P((gc<u8>(0x8038CD20))), P(&t->at<u8>(44)), P(&G<u8>(0x803E75C4)));
          clg_floor_check(t->at<f32>(44), t->at<f32>(52), P(&t->at<u8>(48)), nullptr, nullptr);
          make_efc( 368, 0, 0, 0, P((s32)t), t->at<f32>(44), (f32)(-200.0f + t->at<f32>(48)), t->at<f32>(52), 1.0f);
        }
        break;
      case 3:
        v10 = mem<s16>(((u32)(g_plChr)) + 12);
        if ( v10 == 17 || v10 == 19 )
        {
          rot_trans_vect(P((gc<u8>(0x8038CD38))), P(&t->at<u8>(44)), P(&G<u8>(0x803E75C4)));
          clg_floor_check(t->at<f32>(44), t->at<f32>(52), P(&t->at<u8>(48)), nullptr, nullptr);
          make_efc( 368, 0, 0, 0, P((s32)t), t->at<f32>(44), (f32)(-200.0f + t->at<f32>(48)), t->at<f32>(52), 1.5f);
        }
        break;
      case 4:
        if ( !(mem<s16>(((u32)(g_plChr)) + 12) % 3) )
        {
          rot_trans_vect(P((gc<u8>(0x8038CD44))), P(&t->at<u8>(44)), P(&G<u8>(0x803E75C4)));
          clg_floor_check(t->at<f32>(44), t->at<f32>(52), P(&t->at<u8>(48)), nullptr, nullptr);
          make_efc( 368, 0, 0, 0, P((s32)t), t->at<f32>(44), (f32)(-200.0f + t->at<f32>(48)), t->at<f32>(52), 1.0f);
        }
        break;
      case 5:
        v11 = mem<s16>(((u32)(g_plChr)) + 12);
        if ( v11 == 13 || v11 == 15 )
        {
          rot_trans_vect(P((gc<u8>(0x8038CD50))), P(&t->at<u8>(44)), P(&G<u8>(0x803E75C4)));
          clg_floor_check(t->at<f32>(44), t->at<f32>(52), P(&t->at<u8>(48)), nullptr, nullptr);
          make_efc( 368, 0, 0, 0, P((s32)t), t->at<f32>(44), (f32)(-200.0f + t->at<f32>(48)), t->at<f32>(52), 1.5f);
        }
        break;
    }
    result = t->at<u8>(24);
    if ( !t->at<u8>(24) )
      t->at<u8>(24) = P(result + 1);
    return;
  }
  return;
}

// 80188B24 effect378_move__FP7task_st
void effect378_move(task_st* t) {
    s32 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    u64 v5 = 0;
    s32 v6 = 0;
    u64 v7 = 0;
    u64 v8 = 0;
    s32 v9 = 0;

  v2 = t->at<u8>(24);
  if ( v2 )
  {
    if ( v2 == 10 )
      return kill_task(P(t));
  }
  else
  {
    if ( get_efc_num(t->at<u16>(40)) > 1 )
      return kill_task(P(t));
    v4 = t->at<s16>(40);
    if ( v4 == 471 || v4 == 378 )
      t->at<u32>(304) = P("d01_1");
    if ( !t->at<u16>(204) )
      t->at<u16>(204) = 1;
  }
  t->at<u32>(356) = 0;
  v5 = name2id(P(t->at<u32>(304)));
  get_demo_chr(v5, P(&t->at<u8>(88)), P(&t->at<u8>(356)), P(&t->at<u8>(300)));
  if ( t->at<u32>(356) )
  {
    if ( mem<u32>(t->at<u32>(300)) )
      t->at<u32>(292) = 1;
    else
      t->at<u32>(292) = 0;
    result = (s32)&g_frameCount;
    if ( !g_pauseCount )
    {
      v6 = (s8)t->at<u8>(24);
      if ( v6 == 2 )
      {
        v9 = t->at<s16>(204);
        result = v9 - 1;
        t->at<u16>(204) = P(v9 - 1);
        if ( !(u16)v9 )
        {
          t->at<u32>(32) = 20;
          if ( t->at<u32>(292) == 1 )
            t->at<u32>(292) = 4;
          ++t->at<u8>(24);
        }
      }
      else if ( v6 >= 2 )
      {
        if ( v6 < 4 )
        {
          if ( t->at<u32>(292) == 1 )
            t->at<u32>(292) = 4;
          result = t->at<u32>(32);
          t->at<u32>(32) = P(result - 1);
          if ( !result )
          {
            result = 2;
            t->at<u32>(292) = 2;
            t->at<u8>(24) = 10;
          }
        }
      }
      else if ( !t->at<u8>(24) )
      {
        v7 = name2id("nul_wep9");
        get_demo_chr(v7, P(&t->at<u8>(136)), P(&t->at<u8>(360)), P(&t->at<u8>(296)));
        v8 = name2id("P_ZNSD01");
        get_demo_chr(v8, P(&t->at<u8>(136)), P(&t->at<u8>(364)), P(&t->at<u8>(296)));
        mem<u16>(t->at<u32>(360) + 8) = 0;
        mem<u16>(t->at<u32>(360) + 12) = 0;
        mem<u16>(t->at<u32>(360) + 14) = 1;
        set_chr_anim(P(t->at<u32>(360)));
        mem<u16>(t->at<u32>(364) + 8) = 0;
        mem<u16>(t->at<u32>(364) + 12) = 0;
        mem<u16>(t->at<u32>(364) + 14) = 1;
        set_chr_anim(P(t->at<u32>(364)));
        make_efc( 274, P((s32)(&t->at<u8>(88))), P((s32)(&t->at<u8>(292))), P((s32)(&t->at<u8>(308))), P((s32)t), 0.0f, 0.0f, 0.0f, 1.0f);
        result = t->at<u8>(24);
        if ( t->at<u16>(40) == 471 )
          t->at<u8>(24) = P(result + 2);
        else
          t->at<u8>(24) = P(result + 1);
      }
    }
    if ( t->at<u8>(24) )
      return mul_matrix(P(&t->at<u8>(88)), P((u8*)(t->at<u32>(356) + 1704)), P(&t->at<u8>(136)));
  }
  else
  {
    t->at<u32>(292) = 2;
    t->at<u8>(24) = 10;
    return;
  }
  return;
}

// 80188DDC effect379_move__FP7task_st
void effect379_move(task_st* t) {
    s32 result = 0;
    s32 v5 = 0;
    f64 v7 = 0;
    f32* v8 = nullptr;
    s32 i = 0;

  v5 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x8038CD90))), P(&t->at<u8>(260)));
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
          v7 = 100.0f;
          v8 = P((f32*)gc<u8>(0x8038CDF0));
          for ( i = 0; i < 3; ++i )
          {
            t->at<f32>(216) = mem<f32>(v8);
            t->at<f32>(220) = mem<f32>(v8 + (1));
            t->at<f32>(224) = mem<f32>(v8 + (2));
            mul_matrix( P(mem<u32>(v5 + 12)), P((u8*)(mem<u32>(v5 + 48) + 3864)), P(&t->at<u8>(88)));
            rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(&t->at<u8>(88)));
            make_eparts( 579, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), (f32)((f32)((f32)((f64)(s32)(t->at<s16>(278))) / (f32)v7) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P(t->at<u32>(200)), P(t));
            make_eparts( 580, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), (f32)((f32)((f32)((f64)(s32)(t->at<s16>(278))) / (f32)v7) * t->at<f32>(56)), nullptr, nullptr, nullptr, P(t));
            make_eparts( 597, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), (f32)((f32)((f32)((f64)(s32)(t->at<s16>(278))) / (f32)v7) * t->at<f32>(56)), P(t->at<u32>(184)), P((s32*)t->at<s16>(272)), P((void *)t->at<s16>(274)), P(t));
            v8 += 3;
          }
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        goto LABEL_12;
    }
    kill_task(P(t));
  }
LABEL_12:
  return;
}

// 80188FEC effect380_move__FP7task_st
void effect380_move(task_st* t) {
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
      set_seq3(P((gc<u8>(0x8038CE18))), P(&t->at<u8>(260)));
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
          t->at<f32>(216) = mem<f32>(gc<u8>(0x8038CE78));
          t->at<f32>(220) = mem<f32>(gc<u8>(0x8038CE7C));
          t->at<f32>(224) = mem<f32>(gc<u8>(0x8038CE80));
          mul_matrix(P(mem<u32>(v3 + 12)), P((u8*)(mem<u32>(v3 + 48) + 3864)), P(&t->at<u8>(88)));
          rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(&t->at<u8>(88)));
          v4 = t->at<s16>(278) ^ 0x80000000;
          make_eparts( 579, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P(t->at<u32>(200)), P(t));
          v5 = t->at<s16>(278) ^ 0x80000000;
          make_eparts( 580, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), nullptr, nullptr, nullptr, P(t));
          v6 = t->at<s16>(278) ^ 0x80000000;
          make_eparts( 597, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), P((s32*)t->at<s16>(272)), P((void *)t->at<s16>(274)), P(t));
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

// 801891F4 effect381_move__FP7task_st
void effect381_move(task_st* t) {
    f64 v1 = 0;
    f64 v2 = 0;

  if ( !t->at<u8>(24) )
  {
    v1 = 0.0f;
    v2 = 1.0f;
    t->at<f32>(44) = 0.0f;
    t->at<f32>(48) = v1;
    t->at<f32>(52) = v1;
    t->at<u16>(42) |= 2u;
    t->at<f32>(488) = v2;
    t->at<u32>(480) = P(mem<s32>(gc<u8>(0x8037C430) + 4 * (t->at<s16>(206))));
    t->at<u32>(476) = 255;
    t->at<u32>(472) = 255;
    t->at<u32>(468) = 255;
    t->at<u32>(484) = 20;
  }
  { sp3d_type01_move(P(t), P((gc<u8>(0x8038CF08)))); return; }
}

// 8018927C eparts1729_move__FP7task_st
void eparts1729_move(task_st* t) {
    s32 v1 = 0;
    f64 v2 = 0;
    f64 v3 = 0;

  v1 = t->at<s16>(40);
  if ( v1 == 2288 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 0.8f;
      t->at<u32>(480) = 255;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = -10210561;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x8038D5F0)))); return; }
  }
  if ( v1 >= 2288 )
  {
    if ( v1 == 2291 )
    {
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 0.5f;
        t->at<u32>(480) = 255;
        t->at<u32>(476) = 935918335;
        t->at<u32>(472) = 935918335;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 22;
      }
    }
    else
    {
      if ( v1 >= 2291 )
        return;
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 0.8f;
        t->at<u32>(480) = -1281;
        t->at<u32>(476) = -10210561;
        t->at<u32>(472) = -10210561;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 20;
      }
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x8038D5F0)))); return; }
  }
  if ( v1 >= 2283 )
  {
    if ( v1 >= 2287 )
    {
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 0.8f;
        t->at<u32>(480) = 255;
        t->at<u32>(476) = -926351361;
        t->at<u32>(472) = -926351361;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 20;
      }
      { mdl_type04_move(P(t), P((gc<u8>(0x8038D5F0)))); return; }
    }
    else
    {
      if ( !t->at<u8>(24) )
      {
        v2 = 0.0f;
        v3 = -20.0f;
        t->at<f32>(488) = 0.0f;
        t->at<f32>(484) = v3;
        t->at<f32>(480) = v2;
        t->at<f32>(476) = v2;
        t->at<f32>(472) = v2;
        t->at<f32>(468) = v2;
        t->at<u32>(80) = 18;
      }
      { mdl_type05_move(P(t), P((gc<u8>(0x8038D5F0)))); return; }
    }
  }
  else if ( v1 >= 2279 )
  {
    { mdl_type01_move(P(t), P((gc<u8>(0x8038D5F0)))); return; }
  }
  return;
}

// 8018944C effect383_move__FP7task_st
void effect383_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x8038CF30))), P(&t->at<u8>(260)));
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

// 8018958C effect384_move__FP7task_st
void effect384_move(task_st* t) {
    alignas(8) u8 frame_[2504] = {};  // original stack layout
    MATRIX (&v6)[52] = *reinterpret_cast<MATRIX (*)[52]>(frame_ + 8);
    s32 v2 = 0;
    u64 v4 = 0;
    u64 v5 = 0;

  v2 = t->at<u8>(24);
  if ( v2 )
  {
    if ( v2 == 10 )
      return kill_task(P(t));
  }
  else
  {
    if ( get_efc_num(t->at<u16>(40)) > 1 )
      return kill_task(P(t));
    if ( t->at<u16>(40) == 384 )
      t->at<u32>(304) = P("d0a");
  }
  t->at<u32>(356) = 0;
  v4 = name2id(P(t->at<u32>(304)));
  get_demo_chr(v4, P(&t->at<u8>(88)), P(&t->at<u8>(356)), P(&t->at<u8>(300)));
  if ( t->at<u32>(356) )
  {
    if ( mem<u32>(t->at<u32>(300)) )
      t->at<u32>(292) = 1;
    else
      t->at<u32>(292) = 0;
    if ( !t->at<u8>(24) )
    {
      v5 = name2id("b_shdu00");
      get_demo_chr(v5, P(v6), P(&t->at<u8>(360)), P(&t->at<u8>(296)));
      mem<u16>(t->at<u32>(360) + 8) = 0;
      mem<u16>(t->at<u32>(360) + 12) = 0;
      mem<u16>(t->at<u32>(360) + 14) = 1;
      set_chr_anim(P(t->at<u32>(360)));
      make_efc( 137, P((s32)(&t->at<u8>(136))), P((s32)(&t->at<u8>(292))), 0, P((s32)t), 0.0f, 0.0f, 0.0f, 1.0f);
      ++t->at<u8>(24);
    }
    mul_matrix(P(&t->at<u8>(88)), P((u8*)(t->at<u32>(356) + 1800)), P(&t->at<u8>(136)));
    return mul_matrix(P(&t->at<u8>(136)), P((u8*)(t->at<u32>(360) + 840)), P(&t->at<u8>(136)));
  }
  else
  {
    t->at<u32>(292) = 2;
    t->at<u8>(24) = 10;
    return;
  }
}

// 80189720 effect385_move__FP7task_st
void effect385_move(task_st* t) {
    alignas(8) u8 frame_[2952] = {};  // original stack layout
    f32 (&v12)[3] = *reinterpret_cast<f32 (*)[3]>(frame_ + 8);
    MATRIX (&v13)[48] = *reinterpret_cast<MATRIX (*)[48]>(frame_ + 20);
    MATRIX (&v14)[60] = *reinterpret_cast<MATRIX (*)[60]>(frame_ + 68);
    u8* v2 = nullptr;
    s32 v3 = 0;
    s32 v5 = 0;
    u64 v6 = 0;
    s32 v7 = 0;
    u64 v8 = 0;
    u8* v9 = nullptr;
    u8* v10 = nullptr;
    s32 i = 0;

  v2 = P(&t->at<u8>(24));
  v3 = t->at<u8>(24);
  if ( v3 )
  {
    if ( v3 == 10 )
      return kill_task(P(t));
  }
  else
  {
    if ( get_efc_num(t->at<u16>(40)) > 1 )
      return kill_task(P(t));
    v5 = at<s16>(v2, 16);
    if ( v5 == 424 )
    {
      at<u32>(v2, 192) = P("lance");
    }
    else if ( v5 == 385 )
    {
      at<u32>(v2, 192) = P("d13");
    }
  }
  at<u32>(v2, 344) = 0;
  v6 = name2id(P(mem<u32>(reinterpret_cast<u8*>(v2) + 192)));
  get_demo_chr(v6, P(v2 + 64), P((u32*)v2 + 86), P((int **)v2 + 43));
  if ( at<u32>(v2, 344) )
  {
    v7 = mem<u32>(mem<u32>(reinterpret_cast<u8*>(v2) + 172));
    if ( !v7 || at<u32>(v2, 292) )
      at<u32>(v2, 164) = P(v7 && at<u32>(v2, 292));
    else
      at<u32>(v2, 164) = 3;
    at<u32>(v2, 292) = P(mem<u32>(mem<u32>(reinterpret_cast<u8*>(v2) + 172)));
    if ( !*v2 )
    {
      v8 = name2id("B_SFDM00");
      get_demo_chr(v8, P(v13), P((u32*)v2 + 87), P((int **)v2 + 44));
      mem<u16>(at<u32>(v2, 348) + 8) = 0;
      mem<u16>(at<u32>(v2, 348) + 12) = 0;
      mem<u16>(at<u32>(v2, 348) + 14) = 1;
      set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v2) + 348)));
      make_efc( 105, P((s32)(v2 + 196)), P((s32)(v2 + 164)), 0, P((s32)t), 0.0f, 0.0f, 0.0f, 1.0f);
      make_efc( 105, P((s32)(v2 + 244)), P((s32)(v2 + 164)), 0, P((s32)t), 0.0f, 0.0f, 0.0f, 1.0f);
      ++*v2;
    }
    v9 = P(v2);
    v10 = P((u8*)gc<u8>(0x8038D6F8));
    for ( i = 0; i < 2; ++i )
    {
      mul_matrix(P(v2 + 64), P((u8*)(at<u32>(v2, 344) + 1464)), P(v9 + 196));
      mul_matrix(P(v9 + 196), P((u8*)(at<u32>(v2, 348) + 48 * (i + 1) + 792)), P(v9 + 196));
      mul_matrix(P(v2 + 64), P((u8*)(at<u32>(v2, 344) + 4536)), P(v14));
      rot_trans_vect(P(v10), P((u8*)v12), P(v14));
      trans_matrix2(v12[0], v12[1], v12[2], P(v9 + 196));
      v10 += 12;
      v9 += 48;
    }
  }
  else
  {
    at<u32>(v2, 164) = 2;
    *v2 = 10;
    return;
  }
  return;
}

// 801899B0 effect386_move__FP7task_st
void effect386_move(task_st* t) {
    u8* v2 = nullptr;
    s32 v3 = 0;
    s32 result = 0;
    u64 v5 = 0;
    u64 v6 = 0;
    u64 v7 = 0;
    s32 v8 = 0;
    u8* v9 = nullptr;
    u8* v10 = nullptr;
    s32 i = 0;

  v2 = P(&t->at<u8>(24));
  v3 = t->at<u8>(24);
  if ( v3 )
  {
    if ( v3 == 10 )
      return kill_task(P(t));
  }
  else
  {
    if ( get_efc_num(t->at<u16>(40)) > 1 )
      return kill_task(P(t));
    if ( at<u16>(v2, 16) == 386 )
      at<u32>(v2, 192) = P("d11");
    if ( at<u16>(v2, 180) )
      at<u16>(v2, 180) *= 30;
    else
      at<u16>(v2, 180) = 30;
  }
  at<u32>(v2, 340) = 0;
  v5 = name2id(P(mem<u32>(reinterpret_cast<u8*>(v2) + 192)));
  get_demo_chr(v5, P(v2 + 64), P((u32*)v2 + 85), P((int **)v2 + 43));
  if ( !at<u32>(v2, 340) )
  {
    at<u32>(v2, 164) = 2;
    *v2 = 10;
    return;
  }
  if ( mem<u32>(mem<u32>(reinterpret_cast<u8*>(v2) + 172)) )
    at<u32>(v2, 164) = 1;
  else
    at<u32>(v2, 164) = 0;
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( *v2 == 1 )
    {
      v8 = at<s16>(v2, 180);
      result = v8 - 1;
      at<u16>(v2, 180) = P(v8 - 1);
      if ( !(u16)v8 )
      {
        at<u32>(v2, 164) = 2;
        *v2 = 10;
        return;
      }
    }
    else if ( !*v2 )
    {
      v6 = name2id("e_brdm00");
      get_demo_chr(v6, P(v2 + 112), P((u32*)v2 + 86), P((int **)v2 + 44));
      v7 = name2id("e_brdm01");
      get_demo_chr(v7, P(v2 + 112), P((u32*)v2 + 87), P((int **)v2 + 44));
      mem<u16>(at<u32>(v2, 344) + 8) = 0;
      mem<u16>(at<u32>(v2, 344) + 12) = 0;
      mem<u16>(at<u32>(v2, 344) + 14) = 1;
      set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v2) + 344)));
      mem<u16>(at<u32>(v2, 348) + 8) = 0;
      mem<u16>(at<u32>(v2, 348) + 12) = 0;
      mem<u16>(at<u32>(v2, 348) + 14) = 1;
      set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v2) + 348)));
      make_efc( 116, P((s32)(v2 + 196)), P((s32)(v2 + 164)), 0, P((s32)t), 0.0f, 0.0f, 0.0f, 1.0f);
      make_efc( 116, P((s32)(v2 + 244)), P((s32)(v2 + 164)), 0, P((s32)t), 0.0f, 0.0f, 0.0f, 1.0f);
      result = *v2;
      *v2 = result + 1;
    }
  }
  if ( *v2 )
  {
    v9 = P(v2);
    v10 = P(v2);
    for ( i = 0; i < 2; ++i )
    {
      mul_matrix(P(v2 + 64), P((u8*)(at<u32>(v2, 340) + 48 * (i + 33) + 792)), P(v9 + 196));
      mul_matrix(P(v9 + 196), P((u8*)(at<u32>(v10, 344) + 840)), P(v9 + 196));
      v10 += 4;
      v9 += 48;
    }
  }
  return;
}

// 80189C74 effect387_move__FP7task_st
void effect387_move(task_st* t) {
    s32 v2 = 0;
    s32 result = 0;
    u64 v4 = 0;
    u64 v5 = 0;

  v2 = t->at<u8>(24);
  if ( v2 )
  {
    if ( v2 == 10 )
      return kill_task(P(t));
  }
  else
  {
    if ( get_efc_num(t->at<u16>(40)) > 1 )
      return kill_task(P(t));
    if ( t->at<u16>(40) == 387 )
      t->at<u32>(304) = P("d0e");
  }
  t->at<u32>(356) = 0;
  v4 = name2id(P(t->at<u32>(304)));
  get_demo_chr(v4, P(&t->at<u8>(88)), P(&t->at<u8>(356)), P(&t->at<u8>(296)));
  if ( t->at<u32>(356) )
  {
    result = t->at<u32>(296);
    if ( mem<u32>(result) )
      t->at<u32>(292) = 1;
    else
      t->at<u32>(292) = 0;
    if ( !t->at<u8>(24) )
    {
      v5 = name2id("B_SADD00");
      get_demo_chr(v5, P(&t->at<u8>(136)), P(&t->at<u8>(360)), P(&t->at<u8>(300)));
      mem<u16>(t->at<u32>(360) + 8) = 0;
      mem<u16>(t->at<u32>(360) + 12) = 0;
      mem<u16>(t->at<u32>(360) + 14) = 1;
      set_chr_anim(P(t->at<u32>(360)));
      make_efc( 269, P((s32)(&t->at<u8>(88))), P((s32)(&t->at<u8>(292))), P((s32)(&t->at<u8>(308))), P((s32)t), 0.0f, 0.0f, 0.0f, 1.0f);
      ++t->at<u8>(24);
    }
  }
  else
  {
    t->at<u32>(292) = 2;
    t->at<u8>(24) = 10;
    return;
  }
  return;
}

// 80189DE0 effect388_move__FP7task_st
void effect388_move(task_st* t) {
    s32 v2 = 0;
    s32 result = 0;
    u64 v4 = 0;
    s32 v5 = 0;
    u64 v6 = 0;
    u64 v7 = 0;
    u64 v8 = 0;
    s32 v9 = 0;

  v2 = t->at<u8>(24);
  if ( v2 )
  {
    if ( v2 == 10 )
      return kill_task(P(t));
  }
  else
  {
    if ( get_efc_num(t->at<u16>(40)) > 1 )
      return kill_task(P(t));
    if ( t->at<u16>(40) == 388 )
      t->at<u32>(300) = P("d0f");
    if ( t->at<u16>(204) )
      t->at<u16>(204) *= 10;
    else
      t->at<u16>(204) = 10;
  }
  t->at<u32>(356) = 0;
  v4 = name2id(P(t->at<u32>(300)));
  get_demo_chr(v4, P(&t->at<u8>(88)), P(&t->at<u8>(356)), P(&t->at<u8>(292)));
  if ( t->at<u32>(356) )
  {
    result = t->at<u32>(292);
    if ( mem<u32>(result) )
      t->at<u32>(304) = 1;
    else
      t->at<u32>(304) = 0;
    v5 = (s8)t->at<u8>(24);
    if ( v5 == 1 )
    {
      v9 = t->at<s16>(204);
      result = v9 - 1;
      t->at<u16>(204) = P(v9 - 1);
      if ( !(u16)v9 )
      {
        t->at<u32>(32) = 30;
        if ( t->at<u32>(304) == 1 )
          t->at<u32>(304) = 3;
        ++t->at<u8>(24);
      }
    }
    else if ( v5 >= 1 )
    {
      if ( v5 < 3 )
      {
        if ( t->at<u32>(304) == 1 )
          t->at<u32>(304) = 3;
        result = t->at<u32>(32);
        t->at<u32>(32) = P(result - 1);
        if ( !result )
        {
          t->at<u32>(304) = 2;
          t->at<u8>(24) = 10;
          return;
        }
      }
    }
    else if ( v5 >= 0 )
    {
      v6 = name2id("B_MJED00");
      get_demo_chr(v6, P(&t->at<u8>(136)), P(&t->at<u8>(360)), P(&t->at<u8>(296)));
      v7 = name2id("B_MJED01");
      get_demo_chr(v7, P(&t->at<u8>(136)), P(&t->at<u8>(364)), P(&t->at<u8>(296)));
      v8 = name2id("B_MJED02");
      get_demo_chr(v8, P(&t->at<u8>(136)), P(&t->at<u8>(368)), P(&t->at<u8>(296)));
      mem<u16>(t->at<u32>(360) + 8) = 0;
      mem<u16>(t->at<u32>(360) + 12) = 0;
      mem<u16>(t->at<u32>(360) + 14) = 1;
      set_chr_anim(P(t->at<u32>(360)));
      mem<u16>(t->at<u32>(364) + 8) = 0;
      mem<u16>(t->at<u32>(364) + 12) = 0;
      mem<u16>(t->at<u32>(364) + 14) = 1;
      set_chr_anim(P(t->at<u32>(364)));
      mem<u16>(t->at<u32>(368) + 8) = 0;
      mem<u16>(t->at<u32>(368) + 12) = 0;
      mem<u16>(t->at<u32>(368) + 14) = 1;
      set_chr_anim(P(t->at<u32>(368)));
      make_efc( 399, P((s32)(&t->at<u8>(88))), P((s32)(&t->at<u8>(304))), P((s32)(&t->at<u8>(308))), P((s32)t), 1.0f, 0.0f, 0.0f, 1.0f);
      make_efc( 400, P((s32)(&t->at<u8>(88))), P((s32)(&t->at<u8>(304))), P((s32)(&t->at<u8>(308))), P((s32)t), 1.0f, 0.0f, 0.0f, 1.0f);
      make_efc( 237, P((s32)(&t->at<u8>(88))), P((s32)(&t->at<u8>(304))), P((s32)(&t->at<u8>(308))), P((s32)t), 0.0f, 0.0f, 0.0f, 1.0f);
      ++t->at<u8>(24);
    }
  }
  else
  {
    t->at<u32>(304) = 2;
    t->at<u8>(24) = 10;
    return;
  }
  return;
}

// 8018A0E0 effect522_move__FP7task_st
void effect522_move(task_st* t) {
    u8* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    u8* v5 = nullptr;
    u8* v6 = nullptr;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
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
        make_efc( 523, P((s32)(a1 + 232)), P((s32)(a1 + 224)), P(mem<u32>(a1 + 200)), P((s32)a1), 0.0f, 0.0f, 0.0f, 1.0f);
        make_efc( 523, P((s32)(v2 + 256)), P((s32)(v2 + 204)), P(at<u32>(v2, 176)), P((s32)t), 0.0f, 0.0f, 0.0f, 1.0f);
        at<u32>(v2, 192) = 10;
        at<u32>(v2, 196) = 17;
        ++*v2;
      }
      v5 = P(v2);
      v6 = P(v2);
      v7 = v3;
      v8 = 0;
      do
      {
        mul_matrix( P(mem<u32>(reinterpret_cast<u8*>(v2) + 160)), P((u8*)(mem<u32>(v3 + 48) + 48 * at<u32>(v6, 192) + 792)), P(v5 + 208));
        mul_matrix(P(v5 + 208), P((u8*)(mem<u32>(v7 + 52) + 840)), P(v5 + 208));
        ++v8;
        v6 += 4;
        v7 += 4;
        v5 += 48;
      }
      while ( v8 < 2 );
      a1 = P(mem<u32>(reinterpret_cast<u8*>(v2) + 172));
      v9 = mem<u32>(a1);
      if ( mem<u32>(a1) == 2 )
      {
        at<u32>(v2, 200) = 0;
        at<u32>(v2, 204) = 1;
        return;
      }
      else if ( mem<s32>(a1) >= 2 )
      {
        if ( v9 == 4 )
        {
          at<u32>(v2, 200) = 2;
          at<u32>(v2, 204) = 2;
          *v2 = 10;
          return;
        }
        else if ( v9 < 4 )
        {
          at<u32>(v2, 200) = 1;
          at<u32>(v2, 204) = 1;
        }
      }
      else if ( v9 )
      {
        if ( v9 >= 0 )
        {
          at<u32>(v2, 200) = 1;
          at<u32>(v2, 204) = 0;
          return;
        }
      }
      else
      {
        at<u32>(v2, 200) = 0;
        at<u32>(v2, 204) = 0;
      }
    }
  }
  return;
}

// 8018A2A8 effect389_move__FP7task_st
void effect389_move(task_st* t) {
    alignas(8) u8 frame_[48] = {};  // original stack layout
    u32 (&v12)[5] = *reinterpret_cast<u32 (*)[5]>(frame_ + 8);
    u8* v2 = nullptr;
    s32 v3 = 0;
    u64 v5 = 0;
    u64 v6 = 0;
    u64 v7 = 0;
    u8* v8 = nullptr;
    u8* v9 = nullptr;
    u32* v10 = nullptr;
    s32 v11 = 0;

  v2 = P(&t->at<u8>(24));
  v3 = t->at<u8>(24);
  if ( v3 )
  {
    if ( v3 == 10 )
      return kill_task(P(t));
  }
  else
  {
    if ( get_efc_num(t->at<u16>(40)) > 1 )
      return kill_task(P(t));
    if ( at<u16>(v2, 16) == 389 )
      at<u32>(v2, 200) = P("d3f");
  }
  at<u32>(v2, 348) = 0;
  v5 = name2id(P(mem<u32>(reinterpret_cast<u8*>(v2) + 200)));
  get_demo_chr(v5, P(v2 + 64), P((u32*)v2 + 87), P((int **)v2 + 43));
  if ( at<u32>(v2, 348) )
  {
    if ( mem<u32>(mem<u32>(reinterpret_cast<u8*>(v2) + 172)) )
    {
      at<u32>(v2, 192) = 1;
      at<u32>(v2, 196) = 1;
    }
    else
    {
      at<u32>(v2, 192) = 0;
      at<u32>(v2, 196) = 0;
    }
    if ( mem<s16>(G<s32>(0x805ABCE4)) >= 4060 )
      at<u32>(v2, 196) = 0;
    if ( !*v2 )
    {
      v6 = name2id("D_FTHL00");
      get_demo_chr(v6, P(v2 + 112), P((u32*)v2 + 88), P((int **)v2 + 44));
      v7 = name2id("D_FTHR00");
      get_demo_chr(v7, P(v2 + 112), P((u32*)v2 + 89), P((int **)v2 + 44));
      mem<u16>(at<u32>(v2, 352) + 8) = 0;
      mem<u16>(at<u32>(v2, 352) + 12) = 0;
      mem<u16>(at<u32>(v2, 352) + 14) = 1;
      set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v2) + 352)));
      mem<u16>(at<u32>(v2, 356) + 8) = 0;
      mem<u16>(at<u32>(v2, 356) + 12) = 0;
      mem<u16>(at<u32>(v2, 356) + 14) = 1;
      set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v2) + 356)));
      make_efc( 267, P((s32)(v2 + 204)), P((s32)(v2 + 192)), 0, P((s32)t), 0.0f, 0.0f, 0.0f, 1.0f);
      make_efc( 267, P((s32)(v2 + 252)), P((s32)(v2 + 196)), 0, P((s32)t), 0.0f, 0.0f, 0.0f, 1.0f);
      ++*v2;
    }
    v12[0] = 10;
    v8 = P(v2);
    v9 = P(v2);
    v10 = P(v12);
    v12[1] = 17;
    v11 = 0;
    do
    {
      mul_matrix(P(v2 + 64), P((u8*)(at<u32>(v2, 348) + 48 * mem<u32>(v10) + 792)), P(v8 + 204));
      mul_matrix(P(v8 + 204), P((u8*)(at<u32>(v9, 352) + 840)), P(v8 + 204));
      ++v11;
      ++v10;
      v9 += 4;
      v8 += 48;
    }
    while ( v11 < 2 );
  }
  else
  {
    at<u32>(v2, 192) = 2;
    at<u32>(v2, 196) = 2;
    *v2 = 10;
    return;
  }
  return;
}

// 8018A514 effect390_move__FP7task_st
void effect390_move(task_st* t) {
    s32 v2 = 0;
    u64 v4 = 0;
    u64 v5 = 0;

  v2 = t->at<u8>(24);
  if ( v2 )
  {
    if ( v2 == 10 )
      return kill_task(P(t));
  }
  else
  {
    if ( get_efc_num(t->at<u16>(40)) > 1 )
      return kill_task(P(t));
    if ( t->at<u16>(40) == 390 )
      t->at<u32>(248) = P("d12_2");
  }
  t->at<u32>(348) = 0;
  v4 = name2id(P(t->at<u32>(248)));
  get_demo_chr(v4, P(&t->at<u8>(88)), P(&t->at<u8>(348)), P(&t->at<u8>(240)));
  if ( t->at<u32>(348) )
  {
    if ( mem<u32>(t->at<u32>(240)) )
      t->at<u32>(236) = 1;
    else
      t->at<u32>(236) = 0;
    if ( !t->at<u8>(24) )
    {
      v5 = name2id("D_FFHR00");
      get_demo_chr(v5, P(&t->at<u8>(136)), P(&t->at<u8>(352)), P(&t->at<u8>(244)));
      mem<u16>(t->at<u32>(352) + 8) = 0;
      mem<u16>(t->at<u32>(352) + 12) = 0;
      mem<u16>(t->at<u32>(352) + 14) = 1;
      set_chr_anim(P(t->at<u32>(352)));
      make_efc( 267, P((s32)(&t->at<u8>(252))), P((s32)(&t->at<u8>(236))), 0, P((s32)t), 0.0f, 0.0f, 0.0f, 1.0f);
      t->at<u32>(228) = 21;
      ++t->at<u8>(24);
    }
    mul_matrix( P(&t->at<u8>(88)), P((u8*)(t->at<u32>(348) + 48 * t->at<u32>(228) + 792)), P(&t->at<u8>(252)));
    return mul_matrix(P(&t->at<u8>(252)), P((u8*)(t->at<u32>(352) + 840)), P(&t->at<u8>(252)));
  }
  else
  {
    t->at<u32>(236) = 2;
    t->at<u8>(24) = 10;
    return;
  }
}

// 8018A6BC effect391_move__FP7task_st
void effect391_move(task_st* t) {
    s32 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    u64 v5 = 0;
    u64 v6 = 0;
    s32 v7 = 0;

  v2 = t->at<u8>(24);
  if ( v2 )
  {
    if ( v2 == 10 )
      return kill_task(P(t));
  }
  else
  {
    if ( get_efc_num(t->at<u16>(40)) > 1 )
      return kill_task(P(t));
    v4 = t->at<s16>(40);
    if ( v4 == 405 )
    {
      t->at<u32>(304) = P("d47");
    }
    else if ( v4 == 391 )
    {
      t->at<u32>(304) = P("d14");
    }
  }
  t->at<u32>(356) = 0;
  v5 = name2id(P(t->at<u32>(304)));
  get_demo_chr(v5, P(&t->at<u8>(88)), P(&t->at<u8>(356)), P(&t->at<u8>(296)));
  if ( t->at<u32>(356) )
  {
    result = t->at<u32>(296);
    if ( mem<u32>(result) )
      t->at<u32>(292) = 1;
    else
      t->at<u32>(292) = 0;
    if ( !t->at<u8>(24) )
    {
      v6 = name2id("D_IPGS00");
      get_demo_chr(v6, P(&t->at<u8>(136)), P(&t->at<u8>(360)), P(&t->at<u8>(300)));
      mem<u16>(t->at<u32>(360) + 8) = 0;
      mem<u16>(t->at<u32>(360) + 12) = 0;
      mem<u16>(t->at<u32>(360) + 14) = 1;
      set_chr_anim(P(t->at<u32>(360)));
      v7 = t->at<s16>(40);
      if ( v7 == 405 )
      {
        make_efc( 404, P((s32)(&t->at<u8>(88))), P((s32)(&t->at<u8>(292))), P((s32)(&t->at<u8>(308))), P((s32)t), 0.0f, 0.0f, 0.0f, 1.0f);
      }
      else if ( v7 == 391 )
      {
        make_efc( 141, P((s32)(&t->at<u8>(88))), P((s32)(&t->at<u8>(292))), P((s32)(&t->at<u8>(308))), P((s32)t), 0.0f, 0.0f, 0.0f, 1.0f);
      }
      ++t->at<u8>(24);
    }
  }
  else
  {
    t->at<u32>(292) = 2;
    t->at<u8>(24) = 10;
    return;
  }
  return;
}

// 8018A888 effect392_move__FP7task_st
void effect392_move(task_st* t) {
    s32 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    u64 v5 = 0;
    u64 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;

  v2 = t->at<u8>(24);
  if ( v2 )
  {
    if ( v2 == 10 )
      return kill_task(P(t));
  }
  else
  {
    if ( get_efc_num(t->at<u16>(40)) > 1 )
      return kill_task(P(t));
    v4 = t->at<s16>(40);
    if ( v4 == 406 )
    {
      t->at<u32>(304) = P("d47");
    }
    else if ( v4 == 392 )
    {
      t->at<u32>(304) = P("d14");
    }
    if ( t->at<u16>(204) )
      t->at<u16>(204) *= 30;
    else
      t->at<u16>(204) = 30;
  }
  t->at<u32>(356) = 0;
  v5 = name2id(P(t->at<u32>(304)));
  get_demo_chr(v5, P(&t->at<u8>(88)), P(&t->at<u8>(356)), P(&t->at<u8>(296)));
  if ( t->at<u32>(356) )
  {
    if ( mem<u32>(t->at<u32>(296)) )
      t->at<u32>(292) = 1;
    else
      t->at<u32>(292) = 0;
    result = (s32)&g_frameCount;
    if ( !g_pauseCount )
    {
      if ( t->at<u8>(24) == 1 )
      {
        v8 = t->at<s16>(204);
        result = v8 - 1;
        t->at<u16>(204) = P(v8 - 1);
        if ( !(u16)v8 )
        {
          t->at<u32>(292) = 2;
          t->at<u8>(24) = 10;
          return;
        }
      }
      else if ( !t->at<u8>(24) )
      {
        v6 = name2id("B_IPDY07");
        get_demo_chr(v6, P(&t->at<u8>(136)), P(&t->at<u8>(388)), P(&t->at<u8>(300)));
        mem<u16>(t->at<u32>(388) + 8) = 0;
        mem<u16>(t->at<u32>(388) + 12) = 0;
        mem<u16>(t->at<u32>(388) + 14) = 1;
        set_chr_anim(P(t->at<u32>(388)));
        v7 = t->at<s16>(40);
        if ( v7 == 406 )
        {
          make_eparts( 1654, 16.0f, 0.0f, 0.0f, 1.0f, P(&t->at<u8>(88)), P(&t->at<u8>(292)), P(&t->at<u8>(308)), P(t));
          make_eparts( 1655, 16.0f, 0.0f, 0.0f, 1.0f, P(&t->at<u8>(88)), P(&t->at<u8>(292)), P(&t->at<u8>(308)), P(t));
          make_eparts( 1656, 16.0f, 0.0f, 0.0f, 1.0f, P(&t->at<u8>(88)), P(&t->at<u8>(292)), P(&t->at<u8>(308)), P(t));
        }
        else if ( v7 == 392 )
        {
          make_eparts( 1654, 5.0f, 0.0f, 0.0f, 1.0f, P(&t->at<u8>(88)), P(&t->at<u8>(292)), P(&t->at<u8>(308)), P(t));
          make_eparts( 1655, 5.0f, 0.0f, 0.0f, 1.0f, P(&t->at<u8>(88)), P(&t->at<u8>(292)), P(&t->at<u8>(308)), P(t));
          make_eparts( 1656, 5.0f, 0.0f, 0.0f, 1.0f, P(&t->at<u8>(88)), P(&t->at<u8>(292)), P(&t->at<u8>(308)), P(t));
        }
        ++t->at<u8>(24);
      }
    }
  }
  else
  {
    t->at<u32>(292) = 2;
    t->at<u8>(24) = 10;
    return;
  }
  return;
}

// 8018AB60 effect496_move__FP7task_st
void effect496_move(task_st* t) {
    s32 v2 = 0;
    s32 result = 0;
    u32* v4 = nullptr;
    u64 v5 = 0;
    s32 v6 = 0;
    u32 v7 = 0;
    s16 v8 = 0;
    u32 v9 = 0;
    u64 v10 = 0;
    f64 v11 = 0;

  v2 = t->at<u8>(24);
  if ( v2 )
  {
    if ( v2 == 10 )
    {
      v4 = P(t->at<u32>(364));
      if ( v4 )
      {
        mem<u32>(v4 + (1)) = 0;
        mem<u32>(v4) = 0;
      }
      return kill_task(P(t));
    }
  }
  else if ( get_efc_num(t->at<u16>(40)) > 1 )
  {
    return kill_task(P(t));
  }
  if ( t->at<u8>(24) == 1 )
  {
    if ( !g_pauseCount )
    {
      v8 = t->at<u16>(204);
      t->at<u16>(204) = P(v8 - 1);
      if ( !v8 )
      {
        t->at<u32>(296) = 2;
        t->at<u8>(24) = 10;
        return;
      }
      do_chr_anim(P(t->at<u32>(364)));
    }
  }
  else if ( !t->at<u8>(24) )
  {
    if ( t->at<u16>(40) == 496 )
    {
      t->at<u32>(228) = P("D_FIPP00");
      t->at<u32>(296) = 1;
    }
    v5 = name2id(P(t->at<u32>(228)));
    t->at<u32>(364) = P(alloc_chr_info(v5));
    mem<u16>(t->at<u32>(364) + 8) = 0;
    mem<u16>(t->at<u32>(364) + 12) = 0;
    mem<u16>(t->at<u32>(364) + 14) = 1;
    set_chr_anim(P(t->at<u32>(364)));
    v6 = t->at<s16>(204);
    if ( (u16)v6 )
    {
      v7 = (s32)((u64)(1374389535LL * (mem<s16>(t->at<u32>(364) + 16) - 1) * v6) >> 32) >> 5;
      t->at<u16>(204) = P(v7 + (v7 >> 31));
    }
    else
    {
      t->at<u16>(204) = P(mem<u16>(t->at<u32>(364) + 16) - 1);
    }
    ++t->at<u8>(24);
  }
  unit_matrix(P(&t->at<u8>(88)));
  v11 = (t->at<s16>(206) << 16) ^ 0x80000000;
  rot_y_matrix((s32)(((f64)(s32)(((u32)(s64)(v11)) ^ 0x80000000)) / 360.0), P(&t->at<u8>(88)));
  mul_matrix(P(&t->at<u8>(136)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
  if ( (mem<s32>(gc<u8>(0x804A2064) + 4 * (0)) & 1) != 0 )
    result = set_rgba(0xFFFFFFFF, 50);
  else
    result = set_rgba(0xFFFFFFFF, 0);
  v9 = result;
  if ( t->at<u32>(296) == 1 )
  {
    v10 = name2id(P(t->at<u32>(228)));
    return disp_eob(P(&t->at<u8>(88)), P((u8*)(t->at<u32>(364) + 3864)), v10, v9, 20, 100);
  }
  return;
}

// 8018ADCC effect393_move__FP7task_st
void effect393_move(task_st* t) {
    s32 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    u32* v5 = nullptr;
    u64 v6 = 0;
    s32 v7 = 0;
    u64 v8 = 0;
    s32 v9 = 0;
    u32 v10 = 0;
    s16 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    u32 v14 = 0;
    u64 v15 = 0;

  v2 = t->at<u8>(24);
  if ( v2 )
  {
    if ( v2 == 10 )
    {
      v5 = P(t->at<u32>(364));
      if ( v5 )
      {
        mem<u32>(v5 + (1)) = 0;
        mem<u32>(v5) = 0;
      }
      return kill_task(P(t));
    }
  }
  else
  {
    if ( get_efc_num(t->at<u16>(40)) > 1 )
      return kill_task(P(t));
    v4 = t->at<s16>(40);
    if ( v4 >= 454 )
    {
      if ( v4 == 474 || v4 < 456 )
        goto LABEL_13;
    }
    else
    {
      if ( v4 < 414 )
      {
        if ( v4 >= 396 || v4 < 393 )
          goto LABEL_18;
LABEL_13:
        t->at<u32>(308) = P("d12_1");
        goto LABEL_18;
      }
      if ( v4 < 416 )
        t->at<u32>(308) = P("d01_1");
    }
  }
LABEL_18:
  t->at<u32>(360) = 0;
  v6 = name2id(P(t->at<u32>(308)));
  get_demo_chr(v6, P(&t->at<u8>(88)), P(&t->at<u8>(360)), P(&t->at<u8>(300)));
  if ( !t->at<u32>(360) )
  {
    t->at<u32>(296) = 2;
    t->at<u8>(24) = 10;
    return;
  }
  if ( mem<u32>(t->at<u32>(300)) )
    t->at<u32>(296) = 1;
  else
    t->at<u32>(296) = 0;
  if ( t->at<u8>(24) == 1 )
  {
    if ( !g_pauseCount )
    {
      v11 = t->at<u16>(204);
      t->at<u16>(204) = P(v11 - 1);
      if ( !v11 )
      {
        t->at<u32>(296) = 2;
        t->at<u8>(24) = 10;
        return;
      }
      v12 = t->at<s16>(40);
      if ( v12 == 474 )
      {
        if ( mem<s16>(t->at<u32>(360) + 12) <= 0 )
        {
          t->at<u32>(296) = 0;
          ++t->at<u16>(204);
        }
        else
        {
          v13 = t->at<u32>(364);
          if ( mem<s16>(v13 + 12) > 153 )
          {
            t->at<u32>(296) = 2;
            t->at<u8>(24) = 10;
            return;
          }
          do_chr_anim(P((u8*)v13));
        }
      }
      else if ( v12 == 455 && mem<s16>(t->at<u32>(360) + 12) <= 0 )
      {
        t->at<u32>(296) = 0;
        ++t->at<u16>(204);
      }
      else
      {
        do_chr_anim(P(t->at<u32>(364)));
      }
    }
  }
  else if ( !t->at<u8>(24) )
  {
    v7 = t->at<s16>(40);
    if ( v7 == 415 )
    {
      t->at<u32>(228) = P("D_FZUP00");
      t->at<u32>(500) = 18;
    }
    else if ( v7 >= 415 )
    {
      if ( v7 == 455 )
      {
        t->at<u32>(228) = P("D_FODM01");
        t->at<u32>(500) = 32;
      }
      else if ( v7 >= 455 )
      {
        if ( v7 == 474 )
        {
          t->at<u32>(228) = P("D_FT8M00");
          t->at<u32>(500) = 32;
        }
      }
      else if ( v7 >= 454 )
      {
        t->at<u32>(228) = P("D_FODM00");
        t->at<u32>(500) = 32;
      }
    }
    else if ( v7 == 395 )
    {
      t->at<u32>(228) = P("D_FMRP00");
      t->at<u32>(500) = 32;
    }
    else if ( v7 >= 395 )
    {
      if ( v7 >= 414 )
      {
        t->at<u32>(228) = P("D_FZRP00");
        t->at<u32>(500) = 18;
      }
    }
    else if ( v7 == 393 )
    {
      t->at<u32>(228) = P("D_FZPP00");
      t->at<u32>(500) = 32;
    }
    else if ( v7 >= 393 )
    {
      t->at<u32>(228) = P("D_FZPP01");
      t->at<u32>(500) = 32;
    }
    v8 = name2id(P(t->at<u32>(228)));
    t->at<u32>(364) = P(alloc_chr_info(v8));
    mem<u16>(t->at<u32>(364) + 8) = 0;
    mem<u16>(t->at<u32>(364) + 12) = 0;
    mem<u16>(t->at<u32>(364) + 14) = 1;
    set_chr_anim(P(t->at<u32>(364)));
    v9 = t->at<s16>(204);
    if ( (u16)v9 )
    {
      v10 = (s32)((u64)(1374389535LL * (mem<s16>(t->at<u32>(364) + 16) - 1) * v9) >> 32) >> 5;
      t->at<u16>(204) = P(v10 + (v10 >> 31));
    }
    else
    {
      t->at<u16>(204) = P(mem<u16>(t->at<u32>(364) + 16) - 1);
    }
    ++t->at<u8>(24);
  }
  if ( t->at<u16>(40) == 455 )
    unit_matrix(P(&t->at<u8>(136)));
  else
    mul_matrix( P(&t->at<u8>(88)), P((u8*)(t->at<u32>(360) + 48 * t->at<u32>(500) + 792)), P(&t->at<u8>(136)));
  if ( (mem<s32>(gc<u8>(0x804A2064) + 4 * (0)) & 1) != 0 )
    result = set_rgba(0xFFFFFFFF, 50);
  else
    result = set_rgba(0xFFFFFFFF, 0);
  v14 = result;
  if ( t->at<u32>(296) == 1 )
  {
    v15 = name2id(P(t->at<u32>(228)));
    return disp_eob(P(&t->at<u8>(136)), P((u8*)(t->at<u32>(364) + 3864)), v15, v14, 20, 100);
  }
  return;
}

// 8018B254 effect396_move__FP7task_st
void effect396_move(task_st* t) {
    s32 v2 = 0;
    s32 result = 0;
    u64 v4 = 0;
    u64 v5 = 0;

  v2 = t->at<u8>(24);
  if ( v2 )
  {
    if ( v2 == 10 )
      return kill_task(P(t));
  }
  else
  {
    if ( get_efc_num(t->at<u16>(40)) > 1 )
      return kill_task(P(t));
    if ( t->at<u16>(40) == 396 )
      t->at<u32>(304) = P("d12_1");
  }
  t->at<u32>(356) = 0;
  v4 = name2id(P(t->at<u32>(304)));
  get_demo_chr(v4, P(&t->at<u8>(88)), P(&t->at<u8>(356)), P(&t->at<u8>(296)));
  if ( t->at<u32>(356) )
  {
    result = t->at<u32>(296);
    if ( mem<u32>(result) )
      t->at<u32>(292) = 1;
    else
      t->at<u32>(292) = 0;
    if ( !t->at<u8>(24) )
    {
      v5 = name2id("B_FEDM00");
      get_demo_chr(v5, P(&t->at<u8>(136)), P(&t->at<u8>(360)), P(&t->at<u8>(300)));
      mem<u16>(t->at<u32>(360) + 8) = 0;
      mem<u16>(t->at<u32>(360) + 12) = 0;
      mem<u16>(t->at<u32>(360) + 14) = 1;
      set_chr_anim(P(t->at<u32>(360)));
      make_efc( 231, P((s32)(&t->at<u8>(88))), P((s32)(&t->at<u8>(292))), P((s32)(&t->at<u8>(308))), P((s32)t), 0.0f, 0.0f, 0.0f, 1.0f);
      ++t->at<u8>(24);
    }
  }
  else
  {
    t->at<u32>(292) = 2;
    t->at<u8>(24) = 10;
    return;
  }
  return;
}

// 8018B3D0 eparts1742_move__FP7task_st
void eparts1742_move(task_st* t) {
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
  if ( v4 >= 2295 )
  {
    if ( v4 < 2297 )
    {
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 1.0f;
        t->at<u32>(480) = 9895935;
        t->at<u32>(476) = 255;
        t->at<u32>(472) = 255;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 20;
      }
      { sp3d_type01_move(P(t), P((gc<u8>(0x8038DC10)))); return; }
    }
  }
  else if ( v4 >= 2292 )
  {
    { mdl_type00_move(P(t), P((gc<u8>(0x8038DC10)))); return; }
  }
  return;
}

// 8018B4DC effect397_move__FP7task_st
void effect397_move(task_st* t) {
    u8* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    u8* v5 = nullptr;
    s16* v6 = nullptr;
    s32 i = 0;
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
        make_eparts( 2292, 0.0f, 0.0f, 0.0f, 1.0f, P(a1 + 228), P(mem<u32>(a1 + 196)), P(mem<u32>(a1 + 200)), P(a1));
        make_eparts( 2293, 0.0f, 0.0f, 0.0f, 1.0f, P(v2 + 252), P(mem<u32>(reinterpret_cast<u8*>(v2) + 172)), P(mem<u32>(reinterpret_cast<u8*>(v2) + 176)), P(t));
        make_eparts( 2294, 0.0f, 0.0f, 0.0f, 1.0f, P(v2 + 300), P(mem<u32>(reinterpret_cast<u8*>(v2) + 172)), P(mem<u32>(reinterpret_cast<u8*>(v2) + 176)), P(t));
        make_eparts( 2295, 0.0f, 0.0f, 0.0f, 1.0f, P(v2 + 252), P(mem<u32>(reinterpret_cast<u8*>(v2) + 172)), P(mem<u32>(reinterpret_cast<u8*>(v2) + 176)), P(t));
        make_eparts( 2296, 0.0f, 0.0f, 0.0f, 1.0f, P(v2 + 252), P(mem<u32>(reinterpret_cast<u8*>(v2) + 172)), P(mem<u32>(reinterpret_cast<u8*>(v2) + 176)), P(t));
        ++*v2;
      }
      v5 = P(v2);
      v6 = P((s16*)(gc<u8>(0x8038DC74)));
      for ( i = 0; i < 3; ++i )
      {
        at<u32>(v2, 192) = P(mem<s16>(v6));
        at<u32>(v2, 196) = P(mem<s16>(v6 + (1)));
        at<u32>(v2, 200) = P(mem<s16>(v6 + (2)));
        mul_matrix( P(mem<u32>(reinterpret_cast<u8*>(v2) + 160)), P((u8*)(mem<u32>(v3 + 48) + 48 * at<u32>(v2, 192) + 792)), P(v2 + 112));
        mul_matrix( P(v2 + 112), P((u8*)(mem<u32>(v3 + 4 * at<u32>(v2, 196) + 52) + 48 * at<u32>(v2, 200) + 792)), P(v5 + 204));
        v5 += 48;
        v6 += 10;
      }
      a1 = P(mem<u32>(reinterpret_cast<u8*>(v2) + 172));
      if ( mem<u32>(a1) == 2 )
        *v2 = 10;
    }
  }
  return;
}

// 8018B6C4 effect398_move__FP7task_st
void effect398_move(task_st* t) {
    s32 v2 = 0;
    s32 result = 0;
    u64 v4 = 0;
    u64 v5 = 0;
    s32 v6 = 0;

  v2 = t->at<u8>(24);
  if ( v2 )
  {
    if ( v2 == 10 )
      return kill_task(P(t));
  }
  else
  {
    if ( get_efc_num(t->at<u16>(40)) > 1 )
      return kill_task(P(t));
    if ( t->at<u16>(40) == 398 )
      t->at<u32>(304) = P("d01_1");
    if ( t->at<u16>(204) )
      t->at<u16>(204) *= 30;
    else
      t->at<u16>(204) = 30;
  }
  t->at<u32>(356) = 0;
  v4 = name2id(P(t->at<u32>(304)));
  get_demo_chr(v4, P(&t->at<u8>(88)), P(&t->at<u8>(356)), P(&t->at<u8>(296)));
  if ( t->at<u32>(356) )
  {
    if ( mem<u32>(t->at<u32>(296)) )
      t->at<u32>(292) = 1;
    else
      t->at<u32>(292) = 0;
    result = (s32)&g_frameCount;
    if ( !g_pauseCount )
    {
      if ( t->at<u8>(24) == 1 )
      {
        v6 = t->at<s16>(204);
        result = v6 - 1;
        t->at<u16>(204) = P(v6 - 1);
        if ( !(u16)v6 )
        {
          t->at<u32>(292) = 2;
          t->at<u8>(24) = 10;
          return;
        }
      }
      else if ( !t->at<u8>(24) )
      {
        v5 = name2id("D_FMMD00");
        get_demo_chr(v5, P(&t->at<u8>(136)), P(&t->at<u8>(360)), P(&t->at<u8>(300)));
        mem<u16>(t->at<u32>(360) + 8) = 0;
        mem<u16>(t->at<u32>(360) + 12) = 0;
        mem<u16>(t->at<u32>(360) + 14) = 1;
        set_chr_anim(P(t->at<u32>(360)));
        make_efc( 397, P((s32)(&t->at<u8>(88))), P((s32)(&t->at<u8>(292))), P((s32)(&t->at<u8>(308))), P((s32)t), 0.0f, 0.0f, 0.0f, 1.0f);
        ++t->at<u8>(24);
      }
    }
  }
  else
  {
    t->at<u32>(292) = 2;
    t->at<u8>(24) = 10;
    return;
  }
  return;
}
