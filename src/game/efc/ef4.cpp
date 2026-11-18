// ef403.o, ef407.o, ef409.o, ef410.o, ef411.o, ef412.o, ef413.o, ef416.o, ef417.o, ef420.o, ef421.o, ef422.o, ef425.o, ef426.o, ef427.o, ef428.o, ef429.o, ef431.o, ef432.o, ef433.o, ef434.o, ef435.o, ef436.o, ef439.o, ef440.o, ef441.o, ef442.o, ef444.o, ef446.o, ef448.o, ef449.o, ef456.o, ef457.o, ef459.o, ef460.o, ef461.o, ef462.o, ef463.o, ef464.o, ef465.o, ef466.o, ef472.o, ef475.o, ef476.o, ef477.o, ef482.o, ef483.o, ef484.o, ef491.o, ef492.o, ef493.o, ef494.o: draft translation, see work/tools/dec2cpp.py.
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

// 8019C84C eparts236_move__FP7task_st
void eparts236_move(task_st* t) {
    s32 v1 = 0;

  v1 = t->at<s16>(40);
  if ( v1 == 788 )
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
    { sp3d_type01_move(P(t), P((gc<u8>(0x803A77E0)))); return; }
  }
  else if ( v1 < 788 && v1 >= 786 )
  {
    { sp3d_type03_move(P(t), P((gc<u8>(0x803A77E0)))); return; }
  }
  return;
}

// 8019C8D8 effect403_move__FP7task_st
void effect403_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803A74C0))), P(&t->at<u8>(260)));
      if ( (t->at<u16>(42) & 0x40) != 0 )
      {
        unit_vector3d(P(&t->at<u8>(216)));
        rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(&t->at<u8>(136)));
        t->at<f32>(44) = t->at<f32>(216);
        t->at<f32>(48) = t->at<f32>(220);
        t->at<f32>(52) = t->at<f32>(224);
      }
      else
      {
        unit_matrix(P(&t->at<u8>(136)));
        trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(136)));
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

// 8019CA74 eparts1749_move__FP7task_st
void eparts1749_move(task_st* t) {
    u8* v7 = nullptr;
    u8* v9 = nullptr;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    s32 v13 = 0;
    f64 v14 = 0;
    s32 v15 = 0;
    u8* v16 = nullptr;
    s16 v17 = 0;
    s32 result = 0;
    s32* v19 = nullptr;
    s32 v20 = 0;
    u8* v21 = nullptr;
    s32 v22 = 0;
    s32 i = 0;
    f64 v24 = 0;
    u32 v25 = 0;
    f64 v31 = 0;
    f64 v32 = 0;
    f64 v33 = 0;
    f64 v34 = 0;

  v7 = P(&t->at<u8>(24));
  if ( t->at<u8>(24) == 1 )
  {
    v15 = 0;
    v16 = P(&t->at<u8>(24));
    while ( 1 )
    {
      v17 = at<u16>(v16, 214);
      at<u16>(v16, 214) = P(v17 - 1);
      if ( v17 )
      {
        if ( at<s16>(v16, 214) < 0 )
        {
          if ( at<u16>(v16, 222) )
          {
            kill_task(P(t));
            goto LABEL_21;
          }
          do_seq2(P(v16 + 216));
          at<f32>(v16, 208) = at<f32>(v16, 208) + 0.16333334f;
          at<f32>(v16, 196) = at<f32>(v16, 196) + at<f32>(v16, 208);
        }
      }
      else
      {
        set_seq2(P((gc<u8>(0x803A7980))), P(v16 + 216));
      }
      ++v15;
      v16 += 48;
      if ( v15 >= 6 )
        goto LABEL_14;
    }
  }
  if ( !t->at<u8>(24) )
  {
    v9 = P(&t->at<u8>(24));
    v10 = 360.0;
    v11 = 2.0f;
    v12 = 350.0f;
    v13 = 0;
    v14 = 0.0f;
    do
    {
      v31 = ((game_rand() % 360) << 16) ^ 0x80000000;
      at<u16>(v9, 212) = P((s32)(((f64)(s32)(((u32)(s64)(v31)) ^ 0x80000000)) / v10));
      at<f32>(v9, 204) = v11;
      v32 = rnd((s32)(f32)((f32)v12 * at<f32>(v7, 32))) ^ 0x80000000;
      at<f32>(v9, 192) = at<f32>(v7, 20) + (f32)((f64)(s32)(((u32)(s64)(v32)) ^ 0x80000000));
      at<f32>(v9, 196) = at<f32>(v7, 24);
      v33 = rnd((s32)(f32)((f32)v12 * at<f32>(v7, 32))) ^ 0x80000000;
      at<f32>(v9, 200) = at<f32>(v7, 28) + (f32)((f64)(s32)(((u32)(s64)(v33)) ^ 0x80000000));
      at<f32>(v9, 208) = v14;
      ++v13;
      at<u16>(v9, 214) = P((s16)game_rand() % 60);
      v9 += 48;
    }
    while ( v13 < 6 );
    at<u32>(v7, 8) = 0;
    ++*v7;
  }
LABEL_14:
  v19 = P(mem<u32>(reinterpret_cast<u8*>(v7) + 176));
  if ( v19 )
    v20 = mem<s32>(v19);
  else
    v20 = 4;
  result = (s32)(gc<u8>(0x80380000));
  v21 = P(v7);
  v22 = v20;
  for ( i = 0; i < 9; ++i )
  {
    if ( at<s16>(v21, 214) < 0 )
    {
      v34 = at<s16>(v21, 228) ^ 0x80000000;
      v24 = (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v34)) ^ 0x80000000)) / 100.0f) * at<f32>(v21, 204));
      v25 = set_rgba(mem<s32>(gc<u8>(0x8037C430) + 4 * (v22)), at<u16>(v21, 236));
      disp_sprite3d2( at<f32>(v21, 192), at<f32>(v21, 196), at<f32>(v21, 200), 0, at<u16>(v21, 212), 42, 0, v24, v24, v25);
    }
    v21 += 48;
  }
LABEL_21:
  return;
}

// 8019CD94 eparts1748_move__FP7task_st
void eparts1748_move(task_st* t) {
    u8* v7 = nullptr;
    u8* v9 = nullptr;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    s32 v13 = 0;
    f64 v14 = 0;
    s32 v15 = 0;
    u8* v16 = nullptr;
    s16 v17 = 0;
    s32 result = 0;
    s32* v19 = nullptr;
    s32 v20 = 0;
    u8* v21 = nullptr;
    s32 v22 = 0;
    s32 i = 0;
    f64 v24 = 0;
    u32 v25 = 0;
    f64 v31 = 0;
    f64 v32 = 0;
    f64 v33 = 0;
    f64 v34 = 0;
    f64 v35 = 0;
    f64 v36 = 0;

  v7 = P(&t->at<u8>(24));
  if ( t->at<u8>(24) == 1 )
  {
    v15 = 0;
    v16 = P(&t->at<u8>(24));
    while ( 1 )
    {
      v17 = at<u16>(v16, 222);
      at<u16>(v16, 222) = P(v17 - 1);
      if ( v17 )
      {
        if ( at<s16>(v16, 222) < 0 )
        {
          if ( at<u16>(v16, 230) )
          {
            kill_task(P(t));
            goto LABEL_21;
          }
          do_seq2(P(v16 + 224));
          at<f32>(v16, 212) = at<f32>(v16, 212) + 0.16333334f;
          at<f32>(v16, 192) = at<f32>(v16, 192) + at<f32>(v16, 208);
          at<f32>(v16, 196) = at<f32>(v16, 196) + at<f32>(v16, 212);
          at<f32>(v16, 200) = at<f32>(v16, 200) + at<f32>(v16, 208);
        }
      }
      else
      {
        set_seq2(P((gc<u8>(0x803A7930))), P(v16 + 224));
      }
      ++v15;
      v16 += 56;
      if ( v15 >= 5 )
        goto LABEL_14;
    }
  }
  if ( !t->at<u8>(24) )
  {
    v9 = P(&t->at<u8>(24));
    v10 = 360.0;
    v11 = 1.0f;
    v12 = 350.0f;
    v13 = 0;
    v14 = 0.0f;
    do
    {
      v31 = ((game_rand() % 360) << 16) ^ 0x80000000;
      at<u16>(v9, 220) = P((s32)(((f64)(s32)(((u32)(s64)(v31)) ^ 0x80000000)) / v10));
      at<f32>(v9, 204) = v11;
      v32 = rnd((s32)(f32)((f32)v12 * at<f32>(v7, 32))) ^ 0x80000000;
      at<f32>(v9, 192) = at<f32>(v7, 20) + (f32)((f64)(s32)(((u32)(s64)(v32)) ^ 0x80000000));
      at<f32>(v9, 196) = at<f32>(v7, 24);
      v33 = rnd((s32)(f32)((f32)v12 * at<f32>(v7, 32))) ^ 0x80000000;
      at<f32>(v9, 200) = at<f32>(v7, 28) + (f32)((f64)(s32)(((u32)(s64)(v33)) ^ 0x80000000));
      v34 = rnd(3) ^ 0x80000000;
      at<f32>(v9, 208) = (f64)(s32)(((u32)(s64)(v34)) ^ 0x80000000);
      at<f32>(v9, 212) = v14;
      v35 = rnd(3) ^ 0x80000000;
      at<f32>(v9, 216) = (f64)(s32)(((u32)(s64)(v35)) ^ 0x80000000);
      ++v13;
      at<u16>(v9, 222) = P((s16)game_rand() % 60);
      v9 += 56;
    }
    while ( v13 < 5 );
    at<u32>(v7, 8) = 0;
    ++*v7;
  }
LABEL_14:
  v19 = P(mem<u32>(reinterpret_cast<u8*>(v7) + 176));
  if ( v19 )
    v20 = mem<s32>(v19);
  else
    v20 = 4;
  result = (s32)(gc<u8>(0x80380000));
  v21 = P(v7);
  v22 = v20;
  for ( i = 0; i < 5; ++i )
  {
    if ( at<s16>(v21, 222) < 0 )
    {
      v36 = at<s16>(v21, 236) ^ 0x80000000;
      v24 = (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v36)) ^ 0x80000000)) / 100.0f) * at<f32>(v21, 204));
      v25 = set_rgba(mem<s32>(gc<u8>(0x8037C430) + 4 * (v22)), at<u16>(v21, 244));
      disp_sprite3d2( at<f32>(v21, 192), at<f32>(v21, 196), at<f32>(v21, 200), 0, at<u16>(v21, 220), 42, 0, v24, v24, v25);
    }
    v21 += 56;
  }
LABEL_21:
  return;
}

// 8019D114 eparts1747_move__FP7task_st
void eparts1747_move(task_st* t) {
    u8* v8 = nullptr;
    f64 v10 = 0;
    u8* v11 = nullptr;
    f64 v12 = 0;
    s32 v13 = 0;
    s32 v15 = 0;
    f64 v17 = 0;
    f32* v18 = nullptr;
    f64 v19 = 0;
    s32 v20 = 0;
    f64 v21 = 0;
    f64 v22 = 0;
    f64 v23 = 0;
    f64 v24 = 0;
    s32* v25 = nullptr;
    s32 v26 = 0;
    f64 v28 = 0;
    u8* v29 = nullptr;
    s32 v30 = 0;
    s32 i = 0;
    f64 v32 = 0;
    u32 v33 = 0;
    f64 v40 = 0;
    f64 v41 = 0;
    f64 v42 = 0;
    s32 v43 = 0;

  v8 = P(&t->at<u8>(24));
  if ( t->at<u8>(24) == 1 )
  {
    do_seq2(P(&t->at<u8>(216)));
    if ( at<u16>(v8, 198) )
    {
      kill_task(P(t));
      goto LABEL_18;
    }
    v15 = 0;
    v17 = 100.0f;
    v18 = P((f32*)v8);
    v19 = 360.0;
    v20 = 0;
    v21 = 0.5f;
    do
    {
      v41 = v20 ^ 0x80000000;
      v42 = at<s16>(v8, 204) ^ 0x80000000;
      v43 = (s32)(((f64)(s32)(((u32)(s64)(v41)) ^ 0x80000000)) / v19);
      v22 = (f32)(at<f32>(v8, 32) * (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v42)) ^ 0x80000000)) / (f32)v17) * mem<f32>(v18 + (63))));
      v23 = get_cos(v43);
      mem<f32>(v18 + (60)) = ppc_fmadds((f32)((f32)((f64)(s32)(at<s16>(v8, 206))) * (f32)v22), (f32)v23, at<f32>(v8, 20));
      mem<f32>(v18 + (61)) = ppc_fnmsubs((f32)((f32)v17 * (f32)v22), (f32)v21, at<f32>(v8, 24));
      v24 = get_sin(v43);
      ++v15;
      v20 += 2621440;
      mem<f32>(v18 + (62)) = ppc_fmadds((f32)((f32)((f64)(s32)(at<s16>(v8, 206))) * (f32)v22), (f32)v24, at<f32>(v8, 28));
      v18 += 5;
    }
    while ( v15 < 9 );
  }
  else if ( !t->at<u8>(24) )
  {
    if ( t->at<u32>(196) )
      set_seq2(P((gc<u8>(0x803A78F0))), P(&t->at<u8>(216)));
    else
      set_seq2(P((gc<u8>(0x803A78A0))), P(&t->at<u8>(216)));
    v10 = 360.0;
    v11 = P(v8);
    v12 = 1.0f;
    v13 = 0;
    do
    {
      ++v13;
      v40 = ((game_rand() % 360) << 16) ^ 0x80000000;
      at<u16>(v11, 258) = P((s32)(((f64)(s32)(((u32)(s64)(v40)) ^ 0x80000000)) / v10));
      at<f32>(v11, 252) = v12;
      v11 += 20;
    }
    while ( v13 < 9 );
    ++*v8;
  }
  v25 = P(mem<u32>(reinterpret_cast<u8*>(v8) + 176));
  if ( v25 )
    v26 = mem<s32>(v25);
  else
    v26 = 4;
  v28 = 100.0f;
  v29 = P(v8);
  v30 = v26;
  for ( i = 0; i < 9; ++i )
  {
    v32 = (f32)(at<f32>(v8, 32) * (f32)((f32)((f32)((f64)(s32)(at<s16>(v8, 204))) / (f32)v28) * at<f32>(v29, 252)));
    v33 = set_rgba(mem<s32>(gc<u8>(0x8037C430) + 4 * (v30)), at<u16>(v8, 212));
    disp_sprite3d2( at<f32>(v29, 240), at<f32>(v29, 244), at<f32>(v29, 248), 0, at<u16>(v29, 258), 42, 0, v32, v32, v33);
    v29 += 20;
  }
LABEL_18:
  return;
}

// 8019D444 effect407_move__FP7task_st
void effect407_move(task_st* t) {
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
    if ( t->at<u8>(24) )
      goto LABEL_12;
    if ( get_efc_num(t->at<u16>(40)) <= 1 )
    {
      if ( t->at<u16>(40) == 407 )
        set_seq3(P((gc<u8>(0x803A7820))), P(&t->at<u8>(260)));
      else
        set_seq3(P((gc<u8>(0x803A7850))), P(&t->at<u8>(260)));
      if ( (t->at<u16>(42) & 0x40) != 0 )
      {
        unit_vector3d(P(&t->at<u8>(216)));
        rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(&t->at<u8>(136)));
        t->at<f32>(44) = t->at<f32>(216);
        t->at<f32>(48) = t->at<f32>(220);
        t->at<f32>(52) = t->at<f32>(224);
        t->at<u32>(332) = P(t->at<s16>(206));
      }
      else
      {
        unit_matrix(P(&t->at<u8>(136)));
        trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(136)));
      }
      ++t->at<u8>(24);
LABEL_12:
      while ( !t->at<u16>(266) )
      {
        do_seq3(P(&t->at<u8>(260)));
        result = t->at<s16>(270);
        if ( (result & 0x8000u) == 0 )
        {
          if ( result < 2574 )
          {
            v4 = t->at<s16>(278) ^ 0x80000000;
            v8 = t->at<s16>(272) ^ 0x80000000;
            v6 = t->at<s16>(274) ^ 0x80000000;
            make_eparts( result, (f32)((f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)) + t->at<f32>(44)), (f32)((f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) + t->at<f32>(48)), (f32)((f32)((f64)(s32)(t->at<s16>(276))) + t->at<f32>(52)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(136)), nullptr, P(&t->at<u8>(332)), P(t));
          }
          else
          {
            v7 = t->at<s16>(278) ^ 0x80000000;
            v3 = t->at<s16>(272) ^ 0x80000000;
            v5 = t->at<s16>(274) ^ 0x80000000;
            result = make_particle( result, (f32)((f32)((f64)(s32)(((u32)(s64)(v3)) ^ 0x80000000)) + t->at<f32>(44)), (f32)((f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)) + t->at<f32>(48)), (f32)((f32)((f64)(s32)(t->at<s16>(276))) + t->at<f32>(52)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(136)), nullptr, P(&t->at<u8>(332)), P(t));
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

// 8019D6E0 eparts1750_move__FP7task_st
void eparts1750_move(task_st* t) {
    s32 v1 = 0;
    f64 v2 = 0;

  if ( !t->at<u8>(24) )
    t->at<f32>(60) = 0.8f;
  v1 = t->at<s16>(40);
  if ( v1 == 2302 )
  {
    if ( !t->at<u8>(24) )
      t->at<f32>(72) = -0.01f;
    { mdl_type00_move(P(t), P((gc<u8>(0x803A7C30)))); return; }
  }
  if ( v1 < 2302 )
  {
    if ( v1 < 2300 )
      return;
    if ( !t->at<u8>(24) )
      t->at<f32>(72) = 0.02f;
    { mdl_type00_move(P(t), P((gc<u8>(0x803A7C30)))); return; }
  }
  if ( v1 < 2305 )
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
    { sp3d_type03_move(P(t), P((gc<u8>(0x803A7C30)))); return; }
  }
  return;
}

// 8019D7B4 effect409_move__FP7task_st
void effect409_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803A79C0))), P(&t->at<u8>(260)));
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

// 8019D8F4 eparts1756_move__FP7task_st
void eparts1756_move(task_st* t) {
    s32* v1 = nullptr;
    s32 v2 = 0;
    s32 v3 = 0;

  if ( !t->at<u8>(25) )
    t->at<u8>(25) = 1;
  v1 = P(t->at<u32>(196));
  v2 = mem<s32>(v1);
  if ( mem<s32>(v1) != 1 )
  {
    if ( mem<s32>(v1) >= 1 )
    {
      if ( v2 < 3 )
        return kill_task(P(t));
    }
    else if ( v2 >= 0 )
    {
      return;
    }
  }
  v3 = t->at<s16>(40);
  if ( v3 == 2309 )
    { mdl_type03_move(P(t), P((gc<u8>(0x803A7EF8)))); return; }
  if ( v3 >= 2309 )
  {
    if ( v3 < 2312 )
      { mdl_type01_move(P(t), P((gc<u8>(0x803A7EF8)))); return; }
  }
  else
  {
    if ( v3 == 2306 )
    {
      if ( !t->at<u8>(24) )
        t->at<f32>(72) = 0.01f;
    }
    else if ( v3 < 2306 )
    {
      return;
    }
    { mdl_type00_move(P(t), P((gc<u8>(0x803A7EF8)))); return; }
  }
  return;
}

// 8019D9D8 effect410_move__FP7task_st
void effect410_move(task_st* t) {
    u8* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    u8* v5 = nullptr;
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
        if ( mem<u16>(a1 + 40) == 410 )
          mem<u16>(a1 + 206) = 0;
        make_eparts( 2306, 0.0f, 0.0f, 0.0f, 1.0f, P(a1 + 372), P(mem<u32>(a1 + 196)), P(mem<u32>(a1 + 200)), P(a1));
        make_eparts( 2307, 0.0f, 0.0f, 0.0f, 1.0f, P(v2 + 204), P(mem<u32>(reinterpret_cast<u8*>(v2) + 172)), P(mem<u32>(reinterpret_cast<u8*>(v2) + 176)), P(t));
        make_eparts( 2308, 0.0f, 0.0f, 0.0f, 1.0f, P(v2 + 204), P(mem<u32>(reinterpret_cast<u8*>(v2) + 172)), P(mem<u32>(reinterpret_cast<u8*>(v2) + 176)), P(t));
        make_eparts( 2309, 0.0f, 0.0f, 0.0f, 1.0f, P(v2 + 204), P(mem<u32>(reinterpret_cast<u8*>(v2) + 172)), P(mem<u32>(reinterpret_cast<u8*>(v2) + 176)), P(t));
        make_eparts( 2310, 0.0f, 0.0f, 0.0f, 1.0f, P(v2 + 252), P(mem<u32>(reinterpret_cast<u8*>(v2) + 172)), P(mem<u32>(reinterpret_cast<u8*>(v2) + 176)), P(t));
        make_eparts( 2311, 0.0f, 0.0f, 0.0f, 1.0f, P(v2 + 252), P(mem<u32>(reinterpret_cast<u8*>(v2) + 172)), P(mem<u32>(reinterpret_cast<u8*>(v2) + 176)), P(t));
        make_eparts( 2310, 0.0f, 0.0f, 0.0f, 1.0f, P(v2 + 300), P(mem<u32>(reinterpret_cast<u8*>(v2) + 172)), P(mem<u32>(reinterpret_cast<u8*>(v2) + 176)), P(t));
        make_eparts( 2311, 0.0f, 0.0f, 0.0f, 1.0f, P(v2 + 300), P(mem<u32>(reinterpret_cast<u8*>(v2) + 172)), P(mem<u32>(reinterpret_cast<u8*>(v2) + 176)), P(t));
        ++*v2;
      }
      v5 = P(v2);
      for ( i = 0; i < 4; ++i )
      {
        at<u32>(v2, 192) = P(mem<s16>(gc<u8>(0x803A7F70) + 2 * (10 * i + 10 * at<s16>(v2, 182))));
        at<u32>(v2, 196) = P(mem<s16>(gc<u8>(0x803A7F70) + 2 * (10 * i + 1 + 10 * at<s16>(v2, 182))));
        at<u32>(v2, 200) = P(mem<s16>(gc<u8>(0x803A7F70) + 2 * (10 * i + 2 + 10 * at<s16>(v2, 182))));
        mul_matrix( P(mem<u32>(reinterpret_cast<u8*>(v2) + 160)), P((u8*)(mem<u32>(v3 + 48) + 48 * at<u32>(v2, 192) + 792)), P(v2 + 112));
        mul_matrix( P(v2 + 112), P((u8*)(mem<u32>(v3 + 4 * at<u32>(v2, 196) + 52) + 48 * at<u32>(v2, 200) + 792)), P(v5 + 204));
        v5 += 48;
      }
      a1 = P(mem<u32>(reinterpret_cast<u8*>(v2) + 172));
      if ( mem<u32>(a1) == 2 )
        *v2 = 10;
    }
  }
  return;
}

// 8019DC78 effect411_move__FP7task_st
void effect411_move(task_st* t) {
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
    if ( t->at<u16>(40) == 411 )
      t->at<u32>(304) = P("d00");
    t->at<u16>(204) = 250;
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
        v5 = name2id("D_XMRD00");
        get_demo_chr(v5, P(&t->at<u8>(136)), P(&t->at<u8>(360)), P(&t->at<u8>(300)));
        mem<u16>(t->at<u32>(360) + 8) = 0;
        mem<u16>(t->at<u32>(360) + 12) = 0;
        mem<u16>(t->at<u32>(360) + 14) = 1;
        set_chr_anim(P(t->at<u32>(360)));
        make_efc( 410, P((s32)(&t->at<u8>(88))), P((s32)(&t->at<u8>(292))), P((s32)(&t->at<u8>(308))), P((s32)t), 0.0f, 0.0f, 0.0f, 1.0f);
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

// 8019DE38 eparts1762_move__FP7task_st
void eparts1762_move(task_st* t) {
    s32* v1 = nullptr;
    s32 v2 = 0;
    s32 v3 = 0;

  if ( !t->at<u8>(25) )
    t->at<u8>(25) = 1;
  v1 = P(t->at<u32>(196));
  v2 = mem<s32>(v1);
  if ( mem<s32>(v1) != 1 )
  {
    if ( mem<s32>(v1) >= 1 )
    {
      if ( v2 < 3 )
        return kill_task(P(t));
    }
    else if ( v2 >= 0 )
    {
      return;
    }
  }
  v3 = t->at<s16>(40);
  if ( v3 == 2317 )
  {
    if ( !t->at<u8>(24) )
      t->at<f32>(72) = 0.01f;
    { mdl_type00_move(P(t), P((gc<u8>(0x803A8460)))); return; }
  }
  if ( v3 >= 2317 )
  {
    if ( v3 < 2321 )
    {
      if ( v3 >= 2319 )
        { mdl_type01_move(P(t), P((gc<u8>(0x803A8460)))); return; }
      if ( !t->at<u8>(24) )
        t->at<f32>(76) = -0.005f;
      { mdl_type00_move(P(t), P((gc<u8>(0x803A8460)))); return; }
    }
    return;
  }
  if ( v3 == 2312 )
  {
    if ( !t->at<u8>(24) )
      t->at<f32>(72) = 0.01f;
    { mdl_type00_move(P(t), P((gc<u8>(0x803A8460)))); return; }
  }
  if ( v3 >= 2312 )
  {
    if ( v3 >= 2315 )
      { mdl_type03_move(P(t), P((gc<u8>(0x803A8460)))); return; }
    { mdl_type00_move(P(t), P((gc<u8>(0x803A8460)))); return; }
  }
  return;
}

// 8019DF74 effect412_move__FP7task_st
void effect412_move(task_st* t) {
    u8* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    u8* v5 = nullptr;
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
        if ( mem<u16>(a1 + 40) == 412 )
          mem<u16>(a1 + 206) = 0;
        make_eparts( 2312, 0.0f, 0.0f, 0.0f, 1.0f, P(a1 + 372), P(mem<u32>(a1 + 196)), P(mem<u32>(a1 + 200)), P(a1));
        make_eparts( 2313, 0.0f, 0.0f, 0.0f, 1.0f, P(v2 + 204), P(mem<u32>(reinterpret_cast<u8*>(v2) + 172)), P(mem<u32>(reinterpret_cast<u8*>(v2) + 176)), P(t));
        make_eparts( 2314, 0.0f, 0.0f, 0.0f, 1.0f, P(v2 + 204), P(mem<u32>(reinterpret_cast<u8*>(v2) + 172)), P(mem<u32>(reinterpret_cast<u8*>(v2) + 176)), P(t));
        make_eparts( 2315, 0.0f, 0.0f, 0.0f, 1.0f, P(v2 + 204), P(mem<u32>(reinterpret_cast<u8*>(v2) + 172)), P(mem<u32>(reinterpret_cast<u8*>(v2) + 176)), P(t));
        make_eparts( 2316, 0.0f, 0.0f, 0.0f, 1.0f, P(v2 + 204), P(mem<u32>(reinterpret_cast<u8*>(v2) + 172)), P(mem<u32>(reinterpret_cast<u8*>(v2) + 176)), P(t));
        make_eparts( 2317, 0.0f, 0.0f, 0.0f, 1.0f, P(v2 + 204), P(mem<u32>(reinterpret_cast<u8*>(v2) + 172)), P(mem<u32>(reinterpret_cast<u8*>(v2) + 176)), P(t));
        make_eparts( 2318, 0.0f, 0.0f, 0.0f, 1.0f, P(v2 + 204), P(mem<u32>(reinterpret_cast<u8*>(v2) + 172)), P(mem<u32>(reinterpret_cast<u8*>(v2) + 176)), P(t));
        make_eparts( 2319, 0.0f, 0.0f, 0.0f, 1.0f, P(v2 + 252), P(mem<u32>(reinterpret_cast<u8*>(v2) + 172)), P(mem<u32>(reinterpret_cast<u8*>(v2) + 176)), P(t));
        make_eparts( 2320, 0.0f, 0.0f, 0.0f, 1.0f, P(v2 + 252), P(mem<u32>(reinterpret_cast<u8*>(v2) + 172)), P(mem<u32>(reinterpret_cast<u8*>(v2) + 176)), P(t));
        make_eparts( 2319, 0.0f, 0.0f, 0.0f, 1.0f, P(v2 + 300), P(mem<u32>(reinterpret_cast<u8*>(v2) + 172)), P(mem<u32>(reinterpret_cast<u8*>(v2) + 176)), P(t));
        make_eparts( 2320, 0.0f, 0.0f, 0.0f, 1.0f, P(v2 + 300), P(mem<u32>(reinterpret_cast<u8*>(v2) + 172)), P(mem<u32>(reinterpret_cast<u8*>(v2) + 176)), P(t));
        ++*v2;
      }
      v5 = P(v2);
      for ( i = 0; i < 4; ++i )
      {
        at<u32>(v2, 192) = P(mem<s16>(gc<u8>(0x803A8514) + 2 * (10 * i + 10 * at<s16>(v2, 182))));
        at<u32>(v2, 196) = P(mem<s16>(gc<u8>(0x803A8514) + 2 * (10 * i + 1 + 10 * at<s16>(v2, 182))));
        at<u32>(v2, 200) = P(mem<s16>(gc<u8>(0x803A8514) + 2 * (10 * i + 2 + 10 * at<s16>(v2, 182))));
        mul_matrix( P(mem<u32>(reinterpret_cast<u8*>(v2) + 160)), P((u8*)(mem<u32>(v3 + 48) + 48 * at<u32>(v2, 192) + 792)), P(v2 + 112));
        mul_matrix( P(v2 + 112), P((u8*)(mem<u32>(v3 + 4 * at<u32>(v2, 196) + 52) + 48 * at<u32>(v2, 200) + 792)), P(v5 + 204));
        v5 += 48;
      }
      a1 = P(mem<u32>(reinterpret_cast<u8*>(v2) + 172));
      if ( mem<u32>(a1) == 2 )
        *v2 = 10;
    }
  }
  return;
}

// 8019E28C effect413_move__FP7task_st
void effect413_move(task_st* t) {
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
    if ( t->at<u16>(40) == 413 )
      t->at<u32>(304) = P("d00");
    t->at<u16>(204) = 1410;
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
        v5 = name2id("D_XM2D00");
        get_demo_chr(v5, P(&t->at<u8>(136)), P(&t->at<u8>(360)), P(&t->at<u8>(300)));
        mem<u16>(t->at<u32>(360) + 8) = 0;
        mem<u16>(t->at<u32>(360) + 12) = 0;
        mem<u16>(t->at<u32>(360) + 14) = 1;
        set_chr_anim(P(t->at<u32>(360)));
        make_efc( 412, P((s32)(&t->at<u8>(88))), P((s32)(&t->at<u8>(292))), P((s32)(&t->at<u8>(308))), P((s32)t), 0.0f, 0.0f, 0.0f, 1.0f);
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

// 8019E44C eparts000_move__FP7task_st
void eparts000_move(task_st* t) {
    s32 result = 0;
    u32 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      do_seq(P(&t->at<u8>(260)));
      if ( t->at<u16>(266) )
        return kill_task(P(t));
      v4 = ((game_rand() % 360) << 16) ^ 0x80000000;
      t->at<u16>(244) = P((s32)(((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)) / 360.0));
      v5 = (game_rand() % 40 + 50) ^ 0x80000000;
      t->at<f32>(228) = t->at<f32>(56) * (f32)((f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)) / 100.0f);
      result = game_rand() % 40;
      v6 = (result + 50) ^ 0x80000000;
      t->at<f32>(232) = t->at<f32>(56) * (f32)((f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) / 100.0f);
    }
    else if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803A8858))), t->at<u16>(40)));
      set_seq(P(mem<u32>((u32)((gc<u8>(0x803A8858))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
  }
  if ( t->at<u8>(24) )
  {
    v3 = set_rgba(mem<u32>((u32)((gc<u8>(0x803A8858))) + 4 * (5 * t->at<s16>(496) + 1)), t->at<u16>(272));
    return disp_sprite3d2( t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 0, t->at<u16>(244), mem<u16>((u32)((gc<u8>(0x803A8858))) + 2 * (10 * t->at<s16>(496) + 1)), t->at<u16>(270), t->at<f32>(228), t->at<f32>(232), v3);
  }
  return;
}

// 8019E688 effect416_move__FP7task_st
void effect416_move(task_st* t) {
    f64 v2 = 0;
    s32 v3 = 0;
    u32 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  if ( !g_pauseCount )
  {
    if ( mem<u8>(a1 + 24) == 1 )
    {
      v3 = mem<u32>(a1 + 32);
      mem<u32>(a1 + 32) = P(v3 - 1);
      if ( v3 - 1 >= 0 )
      {
        v4 = mem<u32>(a1 + 32);
        a1 = P((u32)(v4 >> 31));
        if ( (v4 & 1 ^ (v4 >> 31)) == v4 >> 31 )
        {
          v9 = ((game_rand() % 360) << 16) ^ 0x80000000;
          t->at<u16>(242) = P((s32)(((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)) / 360.0));
          v10 = ((game_rand() % 360) << 16) ^ 0x80000000;
          t->at<u16>(240) = P((s32)(((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)) / 360.0));
          v5 = get_cos(t->at<u16>(242));
          v6 = 0.0f;
          t->at<f32>(216) = t->at<f32>(256) * (f32)v5;
          t->at<f32>(220) = v6;
          v7 = get_sin(t->at<u16>(242));
          t->at<f32>(224) = t->at<f32>(256) * (f32)v7;
          unit_matrix(P(&t->at<u8>(88)));
          rot_x_matrix(t->at<u16>(240), P(&t->at<u8>(88)));
          rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(&t->at<u8>(88)));
          rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(&t->at<u8>(136)));
          v11 = rnd(50) ^ 0x80000000;
          return make_eparts( 550, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), (f32)(t->at<f32>(56) + (f32)((f32)((f64)(s32)(((u32)(s64)(v11)) ^ 0x80000000)) / 100.0f)), P(&t->at<u8>(88)), nullptr, nullptr, P(t));
        }
      }
      else
      {
        return kill_task(P(a1));
      }
    }
    else if ( !mem<u8>(a1 + 24) )
    {
      if ( !mem<u16>(a1 + 204) )
        mem<u16>(a1 + 204) = 1;
      v2 = 500.0f;
      mem<u32>(a1 + 32) = P(30 * mem<s16>(a1 + 204));
      mem<f32>(a1 + 256) = (f32)v2 * mem<f32>(a1 + 56);
      a1 = P((u32)mem<u8>(a1 + 24));
      t->at<u8>(24) = P((u8)a1 + 1);
    }
  }
  return;
}

// 8019E8D0 eparts1771_move__FP7task_st
void eparts1771_move(task_st* t) {
    s32 v6 = 0;
    u8* v7 = nullptr;
    u8* v9 = nullptr;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    s32 v13 = 0;
    f64 v14 = 0;
    s16 v15 = 0;
    s16 v16 = 0;
    f64 v17 = 0;
    f64 v18 = 0;
    u8* v19 = nullptr;
    s32 v20 = 0;
    s16 v21 = 0;
    f64 v22 = 0;
    s16 v23 = 0;
    s32 v24 = 0;
    s32 v26 = 0;
    s32 v27 = 0;
    s32* v28 = nullptr;
    s32 v29 = 0;
    u8* v31 = nullptr;
    f64 v32 = 0;
    s32 v33 = 0;
    s32 i = 0;
    f64 v35 = 0;
    f64 v36 = 0;
    f64 v37 = 0;
    f64 v38 = 0;
    f64 v39 = 0;
    f64 v40 = 0;
    u32 v41 = 0;
    s64 v48 = 0;
    s32 v50 = 0;
    f64 v51 = 0;
    s32 v53 = 0;
    s32 v55 = 0;
    f64 v56 = 0;
    s32 v58 = 0;
    s64 v59 = 0;

  v6 = t->at<u32>(12);
  v7 = P(&t->at<u8>(24));
  if ( !g_pauseCount )
  {
    if ( *v7 == 1 )
    {
      v19 = P(&t->at<u8>(24));
      t->at<u8>(29) = 0;
      v20 = 8;
      while ( 1 )
      {
        v21 = at<u16>(v19, 220) - 1;
        at<u16>(v19, 220) = P(v21);
        if ( v21 >= 0 )
        {
          v27 = at<s16>(v19, 220);
          if ( v27 >= 10 )
          {
            v19[224] = 100;
          }
          else
          {
            v59 = v27 ^ 0x80000000;
            v58 = (s32)(f32)(90.0f + (f32)((f64)(s32)(((u32)(s64)(v59)) ^ 0x80000000)));
            v19[224] = v58;
          }
        }
        else
        {
          v22 = 1000.0f;
          at<f32>(v19, 192) = at<f32>(v19, 192) + at<f32>(v19, 204);
          at<f32>(v19, 196) = at<f32>(v19, 196) + at<f32>(v19, 208);
          at<f32>(v19, 200) = at<f32>(v19, 200) + at<f32>(v19, 212);
          at<u16>(v19, 222) += 2;
          if ( at<f32>(v19, 196) <= (f64)(f32)(t->at<f32>(56) * (f32)((f32)v22 + mem<f32>(gc<u8>(0x802731B0) + 4 * (t->at<s16>(40) - 2321)))) )
          {
            v23 = at<u16>(v19, 218) - 1;
            at<u16>(v19, 218) = P(v23);
            if ( v23 >= -20 )
            {
              v26 = at<s16>(v19, 218);
              if ( (v26 & 0x8000u) == 0 )
              {
                v19[224] = 90;
              }
              else
              {
                v59 = (u32)(v26 ^ 0x80000000);
                v58 = (s32)(f32)ppc_fnmsubs((f32)((f64)(s32)(((u32)(s64)(v59)) ^ 0x80000000)), 0.5f, 90.0f);
                v19[224] = v58;
              }
            }
            else
            {
              v19[224] = 100;
              v24 = t->at<u8>(29) + 1;
              t->at<u8>(29) = P(v24);
              if ( v24 == 8 )
              {
                kill_task(P(t));
                goto LABEL_28;
              }
            }
          }
        }
        v19 += 36;
        if ( !--v20 )
          goto LABEL_20;
      }
    }
    if ( !*v7 )
    {
      t->at<f32>(64) = 2.0f;
      v9 = P(&t->at<u8>(24));
      v10 = 360.0;
      v11 = 200.0f;
      v12 = 0.0f;
      v13 = 0;
      v14 = -10.0f;
      v15 = 10;
      do
      {
        v48 = (u32)(((game_rand() % 360) << 16) ^ 0x80000000);
        v50 = (s32)(((f64)(s32)(((u32)(s64)(v48)) ^ 0x80000000)) / v10);
        v16 = v50;
        v51 = ((game_rand() % 360) << 16) ^ 0x80000000;
        v53 = (s32)(((f64)(s32)(((u32)(s64)(v51)) ^ 0x80000000)) / v10);
        at<u16>(v9, 216) = P(v53);
        v9[224] = 100;
        at<u16>(v9, 222) = 400;
        at<u16>(v9, 218) = P((s16)game_rand() % 30 + 30);
        at<u16>(v9, 220) = P(v15);
        v55 = (s32)(f32)((f32)v11 * at<f32>(v7, 32));
        v56 = rnd(v55) ^ 0x80000000;
        at<f32>(v9, 192) = (f64)(s32)(((u32)(s64)(v56)) ^ 0x80000000);
        at<f32>(v9, 196) = v12;
        v58 = (s32)(f32)((f32)v11 * at<f32>(v7, 32));
        v59 = rnd(v58) ^ 0x80000000;
        at<f32>(v9, 200) = (f64)(s32)(((u32)(s64)(v59)) ^ 0x80000000);
        v17 = get_cos(v16);
        at<f32>(v9, 204) = at<f32>(v7, 40) * (f32)v17;
        at<f32>(v9, 208) = v14;
        v18 = get_cos(v16);
        ++v13;
        v15 += 30;
        at<f32>(v9, 212) = at<f32>(v7, 40) * (f32)v18;
        v9 += 36;
      }
      while ( v13 < 8 );
      ++*v7;
    }
  }
LABEL_20:
  v28 = P(mem<u32>(reinterpret_cast<u8*>(v7) + 176));
  if ( v28 )
    v29 = mem<s32>(v28);
  else
    v29 = 4;
  v31 = P(v7);
  v32 = 100.0f;
  v33 = v29;
  for ( i = 0; i < 8; ++i )
  {
    v35 = at<f32>(v7, 24);
    v59 = (u32)(at<s16>(v31, 222) ^ 0x80000000);
    v36 = (f32)(G<f32>(0x804A4104) - (f32)((f32)v35 + at<f32>(v31, 196)));
    v37 = (f32)((f32)((f64)(s32)(((u32)(s64)(v59)) ^ 0x80000000)) / (f32)v32);
    v38 = (f32)(G<f32>(0x804A4100) - (f32)(at<f32>(v7, 20) + at<f32>(v31, 192)));
    v39 = (f32)(G<f32>(0x804A4108) - (f32)(at<f32>(v7, 28) + at<f32>(v31, 200)));
    v40 = get_sqrt((f32)ppc_fmadds((f32)v39, (f32)v39, (f32)ppc_fmadds((f32)v38, (f32)v38, (f32)((f32)v36 * (f32)v36))));
    if ( (mem<u16>(v6 + 42) & 0x40) != 0 || v40 > 2000.0f )
    {
      v41 = set_rgba(mem<s32>(gc<u8>(0x8037C430) + 4 * (v33)), v31[224]);
      disp_sprite3d2( (f32)(at<f32>(v7, 20) + at<f32>(v31, 192)), (f32)(at<f32>(v7, 24) + at<f32>(v31, 196)), (f32)(at<f32>(v7, 28) + at<f32>(v31, 200)), 0, at<u16>(v31, 216), 42, 0, v37, v37, v41);
    }
    v31 += 36;
  }
LABEL_28:
  return;
}

// 8019EE04 effect417_move__FP7task_st
void effect417_move(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  if ( !g_pauseCount )
  {
    if ( mem<u8>(a1 + 24) == 1 )
    {
      v2 = mem<s16>(a1 + 40);
      if ( v2 == 418 )
      {
        a1 = P(set_loword(a1, 2322));
      }
      else if ( v2 >= 418 )
      {
        if ( v2 < 420 )
          a1 = P(set_loword(a1, 2323));
      }
      else if ( v2 >= 417 )
      {
        a1 = P(set_loword(a1, 2321));
      }
      v3 = t->at<u32>(32);
      t->at<u32>(32) = P(v3 + 1);
      if ( !(v3 % 240) )
        make_eparts( (s16)a1, t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), t->at<f32>(56), P(&t->at<u8>(136)), nullptr, P(&t->at<u8>(332)), P(t));
      a1 = P((u32)t->at<s16>(204));
      if ( (u16)a1 )
      {
        v4 = 30 * (u32)a1;
        a1 = P(t->at<u32>(32));
        if ( (s32)a1 > v4 )
          return kill_task(P(t));
      }
    }
    else if ( !mem<u8>(a1 + 24) )
    {
      if ( (mem<u16>(a1 + 42) & 0x40) == 0 )
      {
        unit_matrix(P(a1 + 136));
        trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(136)));
        t->at<u32>(332) = P(mem<u32>(t->at<u32>(200)));
        goto LABEL_8;
      }
      if ( get_efc_num(mem<u16>(a1 + 40)) <= 3 )
      {
        unit_vector3d(P(&t->at<u8>(216)));
        rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(44)), P(&t->at<u8>(136)));
        t->at<u32>(332) = P(t->at<s16>(206));
LABEL_8:
        t->at<u32>(32) = 0;
        a1 = P((u32)t->at<u8>(24));
        t->at<u8>(24) = P((u8)a1 + 1);
        return;
      }
      return kill_task(P(t));
    }
  }
  return;
}

// 8019EFA4 eparts001_move__FP7task_st
void eparts001_move(task_st* t) {
    u8* v4 = nullptr;
    s32 v5 = 0;
    u8* v6 = nullptr;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s16 v10 = 0;
    s16 v11 = 0;
    s16 v12 = 0;
    s32 v13 = 0;
    u8* v14 = nullptr;
    s16 v15 = 0;
    s32 v16 = 0;
    f64 v17 = 0;
    f64 v18 = 0;
    s16 v19 = 0;
    s32 v20 = 0;
    u8* v23 = nullptr;
    f64 v24 = 0;
    s32 i = 0;
    f64 v28 = 0;
    f64 v29 = 0;
    f64 v30 = 0;
    f64 v31 = 0;
    f64 v32 = 0;
    s64 v33 = 0;

  v4 = P(&t->at<u8>(24));
  v5 = t->at<u32>(200);
  if ( !g_pauseCount )
  {
    if ( *v4 == 1 )
    {
      v13 = 0;
      v14 = P(&t->at<u8>(24));
      do
      {
        v15 = at<u16>(v14, 212) - 1;
        at<u16>(v14, 212) = P(v15);
        if ( v15 )
        {
          if ( at<s16>(v14, 212) < 0 )
          {
            v18 = 0.16333334f;
            at<f32>(v14, 196) = at<f32>(v14, 196) + at<f32>(v14, 204);
            at<f32>(v14, 204) = at<f32>(v14, 204) + (f32)v18;
            if ( !(mem<s32>(gc<u8>(0x804A2060) + 4 * (0)) % 5u) )
            {
              v32 = ((game_rand() % 360) << 16) ^ 0x80000000;
              at<u16>(v14, 214) = P((s32)(((f64)(s32)(((u32)(s64)(v32)) ^ 0x80000000)) / 360.0));
            }
            v19 = at<u16>(v14, 208) + at<u16>(v14, 210);
            at<u16>(v14, 208) = P(v19);
            if ( v19 <= 200 )
            {
              if ( at<s16>(v14, 208) < 0 )
              {
                at<u16>(v14, 208) = 0;
                at<u16>(v14, 210) = 0;
                v20 = v4[5] + 1;
                v4[5] = v20;
                if ( v20 == 10 )
                {
                  kill_task(P(t));
                  goto LABEL_22;
                }
              }
            }
            else
            {
              at<u16>(v14, 208) = 200;
              at<u16>(v14, 210) = -2;
            }
          }
        }
        else
        {
          at<u16>(v14, 208) = 0;
          at<u16>(v14, 210) = 2;
          v16 = game_rand();
          v17 = 0.0f;
          v28 = ((v16 % 360) << 16) ^ 0x80000000;
          at<u16>(v14, 214) = P((s32)(((f64)(s32)(((u32)(s64)(v28)) ^ 0x80000000)) / 360.0));
          at<f32>(v14, 204) = v17;
          v29 = rnd(800) ^ 0x80000000;
          at<f32>(v14, 192) = (f64)(s32)(((u32)(s64)(v29)) ^ 0x80000000);
          v30 = rnd(400) ^ 0x80000000;
          at<f32>(v14, 196) = -600.0f + (f32)((f64)(s32)(((u32)(s64)(v30)) ^ 0x80000000));
          v31 = rnd(800) ^ 0x80000000;
          at<f32>(v14, 200) = (f64)(s32)(((u32)(s64)(v31)) ^ 0x80000000);
          mul_matrix(P(mem<u32>(v5 + 12)), P((u8*)(mem<u32>(v5 + 48) + 3912)), P(v4 + 64));
          rot_trans_vect(P(v14 + 192), P(v14 + 192), P(v4 + 64));
        }
        ++v13;
        v14 += 24;
      }
      while ( v13 < 10 );
      ++at<u32>(v4, 8);
    }
    else if ( !*v4 )
    {
      t->at<u32>(32) = 0;
      v6 = P(&t->at<u8>(24));
      v7 = 0;
      v8 = 1;
      t->at<u8>(28) = 0;
      t->at<u8>(29) = 0;
      v9 = 2;
      do
      {
        at<u16>(v6, 212) = P(v8);
        at<u16>(v6, 208) = 0;
        v8 += 10;
        at<u16>(v6, 210) = 2;
        at<u16>(v6, 236) = P(2 * (v7 + 1) + 1);
        v10 = 2 * (v7 + 2) + 1;
        at<u16>(v6, 232) = 0;
        v11 = 2 * (v7 + 3) + 1;
        at<u16>(v6, 234) = 2;
        v12 = 2 * (v7 + 4);
        v7 += 5;
        at<u16>(v6, 260) = P(v10);
        at<u16>(v6, 256) = 0;
        at<u16>(v6, 258) = 2;
        at<u16>(v6, 284) = P(v11);
        at<u16>(v6, 280) = 0;
        at<u16>(v6, 282) = 2;
        at<u16>(v6, 308) = P(v12 + 1);
        at<u16>(v6, 304) = 0;
        at<u16>(v6, 306) = 2;
        v6 += 120;
        --v9;
      }
      while ( v9 );
      ++*v4;
    }
  }
  v23 = P(v4);
  v24 = 100.0f;
  for ( i = 0; i < 10; ++i )
  {
    v33 = (u32)(at<s16>(v23, 208) ^ 0x80000000);
    disp_sprite3d2( at<f32>(v23, 192), at<f32>(v23, 196), at<f32>(v23, 200), -1000, at<u16>(v23, 214), 40, 0, (f32)((f32)((f64)(s32)(((u32)(s64)(v33)) ^ 0x80000000)) / (f32)v24), (f32)((f32)((f64)(s32)(((u32)(s64)(v33)) ^ 0x80000000)) / (f32)v24), 0xFFFFFFFF);
    v23 += 24;
  }
LABEL_22:
  return;
}

// 8019F3C0 eparts1774_move__FP7task_st
void eparts1774_move(task_st* t) {
    f64 v1 = 0;
    f64 v2 = 0;
    u32 a1 = reinterpret_cast<u32>(t);

  switch ( mem<u16>(a1 + 40) )
  {
    case 0x914:
    case 0x915:
    case 0x916:
    case 0x917:
    case 0x918:
    case 0x919:
    case 0x91A:
    case 0x91B:
    case 0x91C:
    case 0x91D:
    case 0x91E:
      { mdl_type01_move(P(a1), P((gc<u8>(0x803A94D0)))); return; }
    case 0x91F:
    case 0x920:
    case 0x921:
    case 0x922:
    case 0x923:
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
        mem<u32>(a1 + 80) = 23;
      }
      { mdl_type05_move(P(a1), P((gc<u8>(0x803A94D0)))); return; }
    case 0x924:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 0.8f;
        mem<u32>(a1 + 480) = 255;
        mem<u32>(a1 + 476) = -926351361;
        mem<u32>(a1 + 472) = -926351361;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      { mdl_type04_move(P(a1), P((gc<u8>(0x803A94D0)))); return; }
    case 0x925:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 0.8f;
        mem<u32>(a1 + 480) = 255;
        mem<u32>(a1 + 476) = 255;
        mem<u32>(a1 + 472) = -90794241;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      goto LABEL_26;
    case 0x926:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 0.8f;
        mem<u32>(a1 + 480) = 255;
        mem<u32>(a1 + 476) = 255;
        mem<u32>(a1 + 472) = -6908161;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      goto LABEL_26;
    case 0x927:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 0.8f;
        mem<u32>(a1 + 480) = 255;
        mem<u32>(a1 + 476) = 255;
        mem<u32>(a1 + 472) = -10197761;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      goto LABEL_26;
    case 0x928:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 0.8f;
        mem<u32>(a1 + 480) = -1281;
        mem<u32>(a1 + 476) = -10210561;
        mem<u32>(a1 + 472) = -10210561;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      goto LABEL_26;
    case 0x929:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 0.9f;
        mem<u32>(a1 + 480) = -1281;
        mem<u32>(a1 + 476) = -10210561;
        mem<u32>(a1 + 472) = -10210561;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      goto LABEL_26;
    case 0x92A:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 0.5f;
        mem<u32>(a1 + 480) = 255;
        mem<u32>(a1 + 476) = 852006655;
        mem<u32>(a1 + 472) = 852006655;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 22;
      }
LABEL_26:
      a1 = P((u32)sp3d_type01_move(P(a1), P((gc<u8>(0x803A94D0)))));
      break;
    default:
      return;
  }
  return;
}

// 8019F654 effect420_move__FP7task_st
void effect420_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803A8870))), P(&t->at<u8>(260)));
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

// 8019F794 eparts1797_move__FP7task_st
void eparts1797_move(task_st* t) {
    u32 a1 = reinterpret_cast<u32>(t);
  if ( !mem<u8>(a1 + 24) )
    mem<f32>(a1 + 60) = 1.5f;
  switch ( mem<u16>(a1 + 40) )
  {
    case 0x92B:
    case 0x92C:
    case 0x92D:
    case 0x92E:
    case 0x92F:
    case 0x930:
      { mdl_type01_move(P(a1), P((gc<u8>(0x803A9D18)))); return; }
    case 0x931:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 0.8f;
        mem<u32>(a1 + 480) = 255;
        mem<u32>(a1 + 476) = 255;
        mem<u32>(a1 + 472) = -16776961;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      goto LABEL_22;
    case 0x932:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 0.8f;
        mem<u32>(a1 + 480) = 255;
        mem<u32>(a1 + 476) = 255;
        mem<u32>(a1 + 472) = -6933761;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      goto LABEL_22;
    case 0x933:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 0.8f;
        mem<u32>(a1 + 480) = 255;
        mem<u32>(a1 + 476) = 255;
        mem<u32>(a1 + 472) = -13497601;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      goto LABEL_22;
    case 0x934:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 0.8f;
        mem<u32>(a1 + 480) = -1281;
        mem<u32>(a1 + 476) = -6933761;
        mem<u32>(a1 + 472) = -6933761;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      goto LABEL_22;
    case 0x935:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 0.9f;
        mem<u32>(a1 + 480) = -1281;
        mem<u32>(a1 + 476) = -6933761;
        mem<u32>(a1 + 472) = -6933761;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      goto LABEL_22;
    case 0x936:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 0.5f;
        mem<u32>(a1 + 480) = 255;
        mem<u32>(a1 + 476) = 852033535;
        mem<u32>(a1 + 472) = 852033535;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 22;
      }
LABEL_22:
      a1 = P((u32)sp3d_type01_move(P(a1), P((gc<u8>(0x803A9D18)))));
      break;
    default:
      return;
  }
  return;
}

// 8019F9B0 effect421_move__FP7task_st
void effect421_move(task_st* t) {
    alignas(8) u8 frame_[64] = {};  // original stack layout
    f32 (&v18)[4] = *reinterpret_cast<f32 (*)[4]>(frame_ + 8);
    f64& v19 = *reinterpret_cast<f64*>(frame_ + 24);
    s64& v20 = *reinterpret_cast<s64*>(frame_ + 32);
    s64& v21 = *reinterpret_cast<s64*>(frame_ + 40);
    f64& v22 = *reinterpret_cast<f64*>(frame_ + 48);
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    f64 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    f64 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    f64 v15 = 0;
    u8* v16 = nullptr;
    u8* v17 = nullptr;

  result = mem<s32>(gc<u8>(0x802731C4));
  v18[0] = mem<f32>(gc<u8>(0x802731C0));
  v18[1] = mem<f32>(gc<u8>(0x802731C4));
  v18[2] = mem<f32>(gc<u8>(0x802731C8));
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803A96F8))), P(&t->at<u8>(260)));
      rot_trans_vect(P((u8*)v18), P((u8*)v18), P(t->at<u32>(184)));
      t->at<u8>(28) = P(v18[0] >= (f64)0.0f);
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( (u16)(result - 201) <= 1u || result == 203 )
        {
          v3 = t->at<s16>(272);
          v4 = t->at<s16>(274);
          if ( t->at<u8>(28) )
          {
            v19 = t->at<s16>(278) ^ 0x80000000;
            v9 = t->at<s16>(276);
            v21 = v4 ^ 0x80000000;
            v10 = t->at<f32>(56);
            v11 = t->at<u32>(184);
            v22 = -v3 ^ 0x80000000;
            v20 = (u32)(v9 ^ 0x80000000);
            result = make_efc( result, P(v11), 0, P(t->at<u32>(200)), P((s32)t), (f32)((f64)(s32)(((u32)(s64)(v22)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v21)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v20)) ^ 0x80000000)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v19)) ^ 0x80000000)) / 100.0f) * (f32)v10));
          }
          else
          {
            v22 = t->at<s16>(278) ^ 0x80000000;
            v5 = t->at<s16>(276);
            v20 = v4 ^ 0x80000000;
            v6 = t->at<f32>(56);
            v7 = t->at<u32>(184);
            v19 = v3 ^ 0x80000000;
            v8 = t->at<u32>(200);
            v21 = (u32)(v5 ^ 0x80000000);
            result = make_efc( result, P(v7), 0, P(v8), P((s32)t), (f32)((f64)(s32)(((u32)(s64)(v19)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v20)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v21)) ^ 0x80000000)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v22)) ^ 0x80000000)) / 100.0f) * (f32)v6));
          }
        }
        else if ( !t->at<u16>(282) )
        {
          v12 = t->at<s16>(272);
          v13 = t->at<s16>(274);
          v19 = t->at<s16>(278) ^ 0x80000000;
          v14 = t->at<s16>(276);
          v21 = v13 ^ 0x80000000;
          v15 = t->at<f32>(56);
          v16 = P(t->at<u32>(184));
          v22 = v12 ^ 0x80000000;
          v17 = P(t->at<u32>(200));
          v20 = (u32)(v14 ^ 0x80000000);
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v22)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v21)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v20)) ^ 0x80000000)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v19)) ^ 0x80000000)) / 100.0f) * (f32)v15), P(v16), nullptr, P(v17), P(t));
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

// 8019FC8C eparts1809_move__FP7task_st
void eparts1809_move(task_st* t) {
    u32 a1 = reinterpret_cast<u32>(t);
  if ( !mem<u8>(a1 + 24) )
    mem<f32>(a1 + 60) = 2.0f;
  switch ( mem<u16>(a1 + 40) )
  {
    case 0x937:
    case 0x938:
    case 0x939:
    case 0x93A:
    case 0x93B:
    case 0x93C:
      { mdl_type01_move(P(a1), P((gc<u8>(0x803AA478)))); return; }
    case 0x93D:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 0.8f;
        mem<u32>(a1 + 480) = 255;
        mem<u32>(a1 + 476) = 255;
        mem<u32>(a1 + 472) = 842203135;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      goto LABEL_22;
    case 0x93E:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 0.8f;
        mem<u32>(a1 + 480) = 255;
        mem<u32>(a1 + 476) = 255;
        mem<u32>(a1 + 472) = 1690894335;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      goto LABEL_22;
    case 0x93F:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 0.8f;
        mem<u32>(a1 + 480) = 255;
        mem<u32>(a1 + 476) = 255;
        mem<u32>(a1 + 472) = 845479935;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      goto LABEL_22;
    case 0x940:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 0.8f;
        mem<u32>(a1 + 480) = -1281;
        mem<u32>(a1 + 476) = -6933761;
        mem<u32>(a1 + 472) = -6933761;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      goto LABEL_22;
    case 0x941:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 0.9f;
        mem<u32>(a1 + 480) = -1281;
        mem<u32>(a1 + 476) = -6933761;
        mem<u32>(a1 + 472) = -6933761;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      goto LABEL_22;
    case 0x942:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 0.5f;
        mem<u32>(a1 + 480) = 255;
        mem<u32>(a1 + 476) = -1761634561;
        mem<u32>(a1 + 472) = -1761634561;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 22;
      }
LABEL_22:
      a1 = P((u32)sp3d_type01_move(P(a1), P((gc<u8>(0x803AA478)))));
      break;
    default:
      return;
  }
  return;
}

// 8019FEA8 effect422_move__FP7task_st
void effect422_move(task_st* t) {
    s32 result = 0;
    f32* v3 = nullptr;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;

  v3 = P(t->at<u32>(200));
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      if ( t->at<u16>(40) == 422 )
        set_seq3(P((gc<u8>(0x803A9E38))), P(&t->at<u8>(260)));
      else
        set_seq3(P((gc<u8>(0x803A9F38))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( result == 198 )
        {
          result = get_efc_num(423);
          if ( !result )
          {
            v9 = t->at<s16>(278) ^ 0x80000000;
            v4 = t->at<s16>(272) ^ 0x80000000;
            v7 = t->at<s16>(274) ^ 0x80000000;
            result = make_efc( t->at<s16>(270), P(t->at<u32>(184)), 0, P(t->at<u32>(200)), P((s32)t), (f32)((f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)) + mem<f32>(v3)), (f32)((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000)), (f32)((f32)((f64)(s32)(t->at<s16>(276))) + mem<f32>(v3 + (2))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)));
          }
        }
        else if ( result == 197 || result == 199 )
        {
          v5 = t->at<s16>(278) ^ 0x80000000;
          result = make_efc( result, P(t->at<u32>(184)), 0, P(t->at<u32>(200)), P((s32)t), (f32)((f32)((f64)(s32)(t->at<s16>(272))) + mem<f32>(v3)), (f32)((f64)(s32)(t->at<s16>(274))), (f32)((f32)((f64)(s32)(t->at<s16>(276))) + mem<f32>(v3 + (2))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)));
        }
        else if ( !t->at<u16>(282) )
        {
          v6 = t->at<s16>(278) ^ 0x80000000;
          v8 = t->at<s16>(274) ^ 0x80000000;
          v10 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P(t->at<u32>(200)), P(t));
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

// 801A0180 eparts163_move__FP7task_st
void eparts163_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    f64 v5 = 0;

  if ( !t->at<u8>(25) )
  {
    t->at<u32>(192) = P(set_efc_loop(16, 0x80000000));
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
      t->at<u16>(210) = P(result + 3);
      if ( t->at<s16>(210) > 100 )
        t->at<u16>(210) = 100;
    }
  }
  else if ( !v3 )
  {
    return;
  }
  v4 = t->at<s16>(40);
  if ( v4 == 714 )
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
    { sp3d_type01_move(P(t), P((gc<u8>(0x803AA728)))); return; }
  }
  else if ( v4 == 713 )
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
    { sp3d_type03_move(P(t), P((gc<u8>(0x803AA728)))); return; }
  }
  return;
}

// 801A02CC effect425_move__FP7task_st
void effect425_move(task_st* t) {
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
        make_eparts( 713, 0.0f, 0.0f, 0.0f, mem<f32>(a1 + 56), P(a1 + 240), P(mem<u32>(a1 + 196)), P(mem<u32>(a1 + 200)), P(a1));
        make_eparts( 714, 0.0f, 0.0f, 0.0f, t->at<f32>(56), P(&t->at<u8>(240)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
        ++t->at<u8>(24);
      }
      t->at<u32>(216) = 10;
      mul_matrix( P(t->at<u32>(184)), P((u8*)(mem<u32>(v2 + 48) + 48 * t->at<u32>(216) + 3864)), P(&t->at<u8>(88)));
      rot_trans_vect(P((gc<u8>(0x803AA750))), P(&t->at<u8>(228)), P(&t->at<u8>(88)));
      unit_matrix(P(&t->at<u8>(240)));
      trans_matrix2(t->at<f32>(228), t->at<f32>(232), t->at<f32>(236), P(&t->at<u8>(240)));
      a1 = P(t->at<u32>(196));
      if ( mem<u32>(a1) == 2 )
        t->at<u8>(24) = 10;
    }
  }
  return;
}

// 801A041C eparts1821_move__FP7task_st
void eparts1821_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;

  if ( !t->at<u8>(25) )
  {
    t->at<u32>(192) = P(set_efc_loop(0, 0x80000000));
    ++t->at<u8>(25);
  }
  result = mem<u32>(t->at<u32>(196));
  if ( result != 1 )
  {
    if ( result >= 1 )
    {
      if ( result < 3 )
        return kill_task(P(t));
    }
    else if ( result >= 0 )
    {
      return;
    }
  }
  v3 = t->at<s16>(40);
  if ( v3 == 2372 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 1.0f;
      if ( result == 3 )
        t->at<u32>(480) = 1694473060;
      else
        t->at<u32>(480) = 9895935;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x803AA848)))); return; }
  }
  if ( v3 < 2372 )
  {
    if ( v3 < 2371 )
      return;
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 1.0f;
      t->at<u32>(480) = -1;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x803AA848)))); return; }
  }
  if ( v3 == 2409 )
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
    { sp3d_type01_move(P(t), P((gc<u8>(0x803AA848)))); return; }
  }
  return;
}

// 801A05E4 effect426_move__FP7task_st
void effect426_move(task_st* t) {
    alignas(8) u8 frame_[32] = {};  // original stack layout
    f32 (&v11)[5] = *reinterpret_cast<f32 (*)[5]>(frame_ + 8);
    s32 v2 = 0;
    s32 v3 = 0;
    s32 result = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    u64 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;

  v2 = t->at<u8>(24);
  if ( v2 )
  {
    if ( v2 == 10 )
      return kill_task(P(t));
  }
  else
  {
    if ( get_efc_num(t->at<u16>(40)) > 1 )
    {
      v3 = t->at<s16>(40);
      if ( v3 != 426 && v3 != 458 )
        return kill_task(P(t));
    }
    v5 = t->at<s16>(40);
    if ( v5 == 469 )
    {
      if ( !t->at<u16>(204) )
        t->at<u16>(204) = 1;
    }
    else if ( v5 == 473 )
    {
      if ( t->at<u16>(204) )
        t->at<u16>(204) *= 10;
      else
        t->at<u16>(204) = 10;
    }
    else if ( t->at<u16>(204) )
    {
      t->at<u16>(204) *= 30;
    }
    else
    {
      t->at<u16>(204) = 30;
    }
    switch ( t->at<u16>(40) )
    {
      case 0x1C2:
        t->at<u32>(292) = P("d15_1");
        break;
      case 0x1C3:
        t->at<u32>(292) = P("d11_1");
        break;
      case 0x1C4:
        if ( g_gameMode2 == 81 )
          t->at<u16>(204) = -1;
        t->at<u32>(292) = P("d00_5");
        break;
      case 0x1C5:
        t->at<u16>(204) = -1;
        t->at<u32>(292) = P("d0b");
        break;
      case 0x1D3:
        t->at<u32>(292) = P("d00_4");
        break;
      case 0x1D4:
        t->at<u32>(292) = P("d0C_2");
        break;
      case 0x1D5:
        t->at<u32>(292) = P(gc<u8>(0x805B5A70));
        break;
      case 0x1D6:
        t->at<u32>(292) = P(gc<u8>(0x805B5A78));
        break;
      case 0x1D9:
        t->at<u32>(292) = P(gc<u8>(0x805B5A80));
        break;
      default:
        break;
    }
    t->at<u16>(496) = P(get_set_no2(P((gc<u8>(0x803AA884))), 0x10u, t->at<u16>(40)));
  }
  v6 = t->at<s16>(40);
  if ( v6 == 426 || v6 == 458 )
  {
    t->at<u32>(280) = 1;
  }
  else
  {
    t->at<u32>(344) = 0;
    v7 = name2id(P(t->at<u32>(292)));
    get_demo_chr(v7, P(&t->at<u8>(88)), P(&t->at<u8>(344)), P(&t->at<u8>(284)));
    if ( !t->at<u32>(344) )
    {
      t->at<u32>(280) = 2;
      t->at<u8>(24) = 10;
      return;
    }
    if ( mem<u32>(t->at<u32>(284)) )
    {
      t->at<u32>(280) = 1;
      v8 = t->at<s16>(40);
      if ( v8 == 452 )
      {
        if ( g_gameMode2 == 81 )
        {
          if ( mem<s16>(G<s32>(0x805ABCE4)) <= 2300 )
            t->at<u32>(280) = 0;
          if ( mem<s16>(G<s32>(0x805ABCE4)) >= 4338 )
            t->at<u32>(280) = 0;
        }
      }
      else if ( v8 == 453 )
      {
        if ( mem<s16>(G<s32>(0x805ABCE4)) < 4338 )
          t->at<u32>(280) = 0;
        if ( mem<s16>(G<s32>(0x805ABCE4)) > 4890 )
          t->at<u32>(280) = 0;
      }
    }
    else
    {
      t->at<u32>(280) = 0;
    }
    t->at<u32>(216) = P(mem<s16>(gc<u8>(0x803AA884) + 2 * (8 * t->at<s16>(496) + 1)));
    mul_matrix( P(&t->at<u8>(88)), P((u8*)(t->at<u32>(344) + 48 * t->at<u32>(216) + 3864)), P(&t->at<u8>(136)));
    rot_trans_vect( P((u8*)(gc<u8>(0x803AA884) + 2 * (8 * t->at<s16>(496) + 2))), P((u8*)v11), P(&t->at<u8>(136)));
    unit_matrix(P(&t->at<u8>(136)));
    trans_matrix2(v11[0], v11[1], v11[2], P(&t->at<u8>(136)));
  }
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) != 1 )
    {
      if ( t->at<u8>(24) )
        return;
      make_eparts( 2371, 0.0f, 0.0f, 0.0f, t->at<f32>(56), P(&t->at<u8>(136)), P(&t->at<u8>(280)), nullptr, P(t));
      v9 = t->at<s16>(40);
      if ( v9 == 458 )
        goto LABEL_65;
      if ( v9 >= 458 )
      {
        if ( v9 == 473 )
          goto LABEL_65;
        if ( v9 > 470 || v9 < 467 )
          goto LABEL_66;
      }
      else if ( v9 != 450 )
      {
        if ( v9 < 450 )
        {
          if ( v9 != 426 )
            goto LABEL_66;
          goto LABEL_64;
        }
        if ( v9 >= 454 )
        {
LABEL_66:
          result = t->at<u8>(24);
          t->at<u8>(24) = P(result + 1);
          return;
        }
LABEL_65:
        make_eparts( 2409, 0.0f, 0.0f, 0.0f, t->at<f32>(56), P(&t->at<u8>(136)), P(&t->at<u8>(280)), nullptr, P(t));
        goto LABEL_66;
      }
LABEL_64:
      make_eparts( 2372, 0.0f, 0.0f, 0.0f, t->at<f32>(56), P(&t->at<u8>(136)), P(&t->at<u8>(280)), nullptr, P(t));
      goto LABEL_66;
    }
    v10 = t->at<s16>(204);
    if ( v10 >= 0 )
    {
      result = v10 - 1;
      t->at<u16>(204) = P(v10 - 1);
      if ( !(u16)v10 )
      {
        t->at<u32>(280) = 2;
        t->at<u8>(24) = 10;
        return;
      }
    }
  }
  return;
}

// 801A0A68 eparts1823_move__FP7task_st
void eparts1823_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;

  if ( !t->at<u8>(24) )
  {
    t->at<u32>(192) = P(set_efc_loop(0, 0x80000000));
    t->at<u16>(204) = P(t->at<u32>(200));
  }
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    v3 = t->at<s16>(204);
    result = v3 - 1;
    t->at<u16>(204) = P(v3 - 1);
    if ( !(u16)v3 )
      return kill_task(P(t));
  }
  v4 = t->at<s16>(40);
  if ( v4 == 2374 )
  {
    if ( !t->at<u8>(24) )
      t->at<f32>(76) = 0.05f;
    { mdl_type00_move(P(t), P((gc<u8>(0x803AAB18)))); return; }
  }
  if ( v4 >= 2374 )
  {
    if ( v4 >= 2376 )
      return;
    if ( !t->at<u8>(24) )
      t->at<f32>(76) = 0.06f;
    { mdl_type00_move(P(t), P((gc<u8>(0x803AAB18)))); return; }
  }
  if ( v4 >= 2373 )
    { mdl_type00_move(P(t), P((gc<u8>(0x803AAB18)))); return; }
  return;
}

// 801A0B70 effect427_move__FP7task_st
void effect427_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803AA9E8))), P(&t->at<u8>(260)));
      unit_matrix(P(&t->at<u8>(88)));
      v3 = (t->at<s16>(206) << 16) ^ 0x80000000;
      rot_y_matrix((s32)(((f64)(s32)(((u32)(s64)(v3)) ^ 0x80000000)) / 360.0), P(&t->at<u8>(88)));
      mul_matrix(P(&t->at<u8>(136)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
      if ( !t->at<u16>(204) )
        t->at<u16>(204) = 60;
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
          v4 = t->at<s16>(274) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(88)), nullptr, P((void *)t->at<s16>(204)), P(t));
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

// 801A0D1C effect428_move__FP7task_st
void effect428_move(task_st* t) {
    s32 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    u64 v5 = 0;
    s32 v6 = 0;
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
    if ( v4 == 443 || v4 == 428 )
      t->at<u32>(300) = P("d47");
    if ( t->at<u16>(204) )
      t->at<u16>(204) *= 30;
    else
      t->at<u16>(204) = 30;
  }
  t->at<u32>(352) = 0;
  v5 = name2id(P(t->at<u32>(300)));
  get_demo_chr(v5, P(&t->at<u8>(88)), P(&t->at<u8>(352)), P(&t->at<u8>(296)));
  if ( t->at<u32>(352) )
  {
    if ( mem<u32>(t->at<u32>(296)) )
    {
      if ( t->at<u8>(24) == 20 )
        t->at<u32>(292) = 3;
      else
        t->at<u32>(292) = 1;
    }
    else
    {
      t->at<u32>(292) = 0;
    }
    result = (s32)&g_frameCount;
    if ( !g_pauseCount )
    {
      v6 = (s8)t->at<u8>(24);
      if ( v6 == 1 )
      {
        v7 = t->at<s16>(204);
        result = v7 - 1;
        t->at<u16>(204) = P(v7 - 1);
        if ( !(u16)v7 )
        {
          if ( t->at<u16>(40) == 443 )
          {
            t->at<u32>(292) = 3;
            t->at<u32>(32) = 30;
            t->at<u8>(24) = 20;
            return;
          }
          else
          {
            t->at<u32>(292) = 2;
            t->at<u8>(24) = 10;
            return;
          }
        }
      }
      else if ( v6 >= 1 )
      {
        if ( v6 == 20 )
        {
          result = t->at<u32>(32);
          t->at<u32>(32) = P(result - 1);
          if ( !result )
          {
            t->at<u32>(292) = 2;
            t->at<u8>(24) = 10;
            return;
          }
        }
      }
      else if ( v6 >= 0 )
      {
        make_efc( 425, P((s32)(&t->at<u8>(88))), P((s32)(&t->at<u8>(292))), P((s32)(&t->at<u8>(304))), P((s32)t), 0.0f, 0.0f, 0.0f, t->at<f32>(56));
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

// 801A0F30 effect429_move__FP7task_st
void effect429_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    u64 v4 = 0;
    u64 v5 = 0;
    u64 v6 = 0;
    u32* v7 = nullptr;
    f32 v8 = 0;
    f32 v9 = 0;
    f32 v10 = 0;
    f32 v11 = 0;
    f32 v12 = 0;
    f32 v13 = 0;
    f32 v14 = 0;
    f32 v15 = 0;
    f32 v16 = 0;
    f32 v17 = 0;
    f32 v18 = 0;
    f32 v19 = 0;
    f32 v20 = 0;
    f32 v21 = 0;
    f32 v22 = 0;
    f32 v23 = 0;
    f32 v24 = 0;
    f32 v25 = 0;

  result = mem<s32>(gc<u8>(0x80273210));
  v17 = mem<f32>(gc<u8>(0x802731D0));
  v18 = mem<f32>(gc<u8>(0x802731D4));
  v19 = mem<f32>(gc<u8>(0x802731D8));
  v20 = mem<f32>(gc<u8>(0x802731DC));
  v21 = mem<f32>(gc<u8>(0x802731E0));
  v22 = mem<f32>(gc<u8>(0x802731E4));
  v23 = mem<f32>(gc<u8>(0x802731E8));
  v24 = mem<f32>(gc<u8>(0x802731EC));
  v25 = mem<f32>(gc<u8>(0x802731F0));
  v8 = mem<f32>(gc<u8>(0x802731F4));
  v9 = mem<f32>(gc<u8>(0x802731F8));
  v10 = mem<f32>(gc<u8>(0x802731FC));
  v11 = mem<f32>(gc<u8>(0x80273200));
  v12 = mem<f32>(gc<u8>(0x80273204));
  v13 = mem<f32>(gc<u8>(0x80273208));
  v14 = mem<f32>(gc<u8>(0x8027320C));
  v15 = mem<f32>(gc<u8>(0x80273210));
  v16 = mem<f32>(gc<u8>(0x80273214));
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) )
      goto LABEL_14;
    if ( get_efc_num(t->at<u16>(40)) <= 1 )
    {
      v3 = t->at<s16>(40);
      if ( v3 == 437 )
      {
        set_seq3(P((gc<u8>(0x803AAB98))), P(&t->at<u8>(260)));
        t->at<f32>(44) = v20;
        t->at<f32>(48) = v21;
        t->at<f32>(52) = v22;
        G<s32>(0x805751F8) = P((s32)(&t->at<u8>(44)));
        G<s32>(0x805751FC) = P((s32)(&t->at<u8>(48)));
        G<s32>(0x80575200) = P((s32)(&t->at<u8>(52)));
        G<f32>(0x80575204) = v11;
        G<f32>(0x80575208) = v12;
        G<f32>(0x8057520C) = v13;
        G<s32>(0x80575210) = P((s32)(gc<u8>(0x803AAC58)));
        v5 = name2id("ef437lsr");
        G<s32>(0x80575214) = P(mem<u32>(reinterpret_cast<u8*>(get_mdl_array(v5)) + 8));
      }
      else if ( v3 >= 437 )
      {
        if ( v3 < 439 )
        {
          set_seq3(P((gc<u8>(0x803AABD8))), P(&t->at<u8>(260)));
          t->at<f32>(44) = v23;
          t->at<f32>(48) = v24;
          t->at<f32>(52) = v25;
          G<s32>(0x805751F8) = P((s32)(&t->at<u8>(44)));
          G<s32>(0x805751FC) = P((s32)(&t->at<u8>(48)));
          G<s32>(0x80575200) = P((s32)(&t->at<u8>(52)));
          G<f32>(0x80575204) = v14;
          G<f32>(0x80575208) = v15;
          G<f32>(0x8057520C) = v16;
          G<s32>(0x80575210) = P((s32)(gc<u8>(0x803AAC98)));
          v6 = name2id("ef438lsr");
          G<s32>(0x80575214) = P(mem<u32>(reinterpret_cast<u8*>(get_mdl_array(v6)) + 8));
        }
      }
      else if ( v3 == 429 )
      {
        set_seq3(P((gc<u8>(0x803AAB58))), P(&t->at<u8>(260)));
        t->at<f32>(44) = v17;
        t->at<f32>(48) = v18;
        t->at<f32>(52) = v19;
        G<s32>(0x805751F8) = P((s32)(&t->at<u8>(44)));
        G<s32>(0x805751FC) = P((s32)(&t->at<u8>(48)));
        G<s32>(0x80575200) = P((s32)(&t->at<u8>(52)));
        G<f32>(0x80575204) = v8;
        G<f32>(0x80575208) = v9;
        G<f32>(0x8057520C) = v10;
        G<s32>(0x80575210) = P((s32)(gc<u8>(0x803AAC18)));
        v4 = name2id("ef429lsr");
        G<s32>(0x80575214) = P(mem<u32>(reinterpret_cast<u8*>(get_mdl_array(v4)) + 8));
      }
      ++t->at<u8>(24);
LABEL_14:
      while ( !t->at<u16>(266) )
      {
        do_seq3(P(&t->at<u8>(260)));
        if ( t->at<s16>(270) >= 0 )
        {
          result = make_laser(t->at<u16>(40), P((u8*)&G<s32>(0x805751F8)), P(t));
          t->at<u32>(32) = P(result);
        }
        t->at<u16>(270) = -1;
        if ( !t->at<u16>(264) )
          return;
      }
      v7 = P(t->at<u32>(196));
      if ( v7 )
        mem<u32>(v7) = 1;
    }
    return kill_task(P(t));
  }
  return;
}

// 801A1248 effect431_move__FP7task_st
void effect431_move(task_st* t) {
    s16 v2 = 0;
    s32 v3 = 0;
    f64 v5 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  if ( !g_pauseCount )
  {
    if ( mem<u8>(a1 + 24) == 1 )
    {
      v2 = mem<u16>(a1 + 204);
      mem<u16>(a1 + 204) = P(v2 - 1);
      if ( v2 )
      {
        v3 = mem<s16>(a1 + 204) % 5;
        a1 = P((u32)((u32)((u64)(1717986919LL * mem<s16>(a1 + 204)) >> 32) >> 31));
        if ( !v3 )
        {
          unit_vector3d(P(&t->at<u8>(216)));
          rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(t->at<u32>(184)));
          unit_matrix(P(&t->at<u8>(88)));
          v5 = (t->at<s16>(206) << 16) ^ 0x80000000;
          rot_y_matrix((s32)(((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)) / 360.0), P(&t->at<u8>(88)));
          make_eparts( 579, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), t->at<f32>(56), P(&t->at<u8>(88)), nullptr, P(t->at<u32>(200)), P(t));
          make_eparts( 580, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), t->at<f32>(56), nullptr, nullptr, nullptr, P(t));
          return make_eparts( 597, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), t->at<f32>(56), P(&t->at<u8>(88)), nullptr, nullptr, P(t));
        }
      }
      else
      {
        return kill_task(P(a1));
      }
    }
    else if ( !mem<u8>(a1 + 24) )
    {
      if ( !mem<u16>(a1 + 204) )
        mem<u16>(a1 + 204) = 30;
      a1 = P((u32)mem<u8>(a1 + 24));
      t->at<u8>(24) = P((u8)a1 + 1);
    }
  }
  return;
}

// 801A13E4 effect432_move__FP7task_st
void effect432_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803AACC8))), P(&t->at<u8>(260)));
      unit_matrix(P(&t->at<u8>(88)));
      rot_x_matrix(0x4000, P(&t->at<u8>(88)));
      mul_matrix(P(&t->at<u8>(136)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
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
          v3 = t->at<s16>(278) ^ 0x80000000;
          make_eparts( result, 0.0f, 0.0f, 0.0f, (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v3)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(88)), nullptr, nullptr, P(t));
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

// 801A150C eparts1826_move__FP7task_st
void eparts1826_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;

  if ( !t->at<u8>(24) )
  {
    t->at<u32>(192) = P(set_efc_loop(0, 0x80000000));
    t->at<u16>(204) = P(t->at<u32>(200));
  }
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    v3 = t->at<s16>(204);
    result = v3 - 1;
    t->at<u16>(204) = P(v3 - 1);
    if ( !(u16)v3 )
      return kill_task(P(t));
  }
  v4 = t->at<s16>(40);
  if ( v4 < 2378 && v4 >= 2376 )
    { mdl_type03_move(P(t), P((gc<u8>(0x803AAF68)))); return; }
  return;
}

// 801A15B4 effect433_move__FP7task_st
void effect433_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) )
      goto LABEL_9;
    if ( get_efc_num(t->at<u16>(40)) <= 1 )
    {
      set_seq3(P((gc<u8>(0x803AAD58))), P(&t->at<u8>(260)));
      if ( t->at<u16>(204) )
        t->at<u16>(204) *= 10;
      else
        t->at<u16>(204) = 10;
      ++t->at<u8>(24);
LABEL_9:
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
            make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v3)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P((void *)t->at<s16>(204)), P(t));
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

// 801A1730 eparts1828_move__FP7task_st
void eparts1828_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;

  if ( !t->at<u8>(24) )
  {
    t->at<u32>(192) = P(set_efc_loop(0, 0x80000000));
    t->at<u16>(204) = P(t->at<u32>(200));
  }
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    v3 = t->at<s16>(204);
    result = v3 - 1;
    t->at<u16>(204) = P(v3 - 1);
    if ( !(u16)v3 )
      return kill_task(P(t));
  }
  v4 = t->at<s16>(40);
  if ( v4 < 2380 && v4 >= 2378 )
    { mdl_type03_move(P(t), P((gc<u8>(0x803AB1A0)))); return; }
  return;
}

// 801A17D8 effect434_move__FP7task_st
void effect434_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) )
      goto LABEL_9;
    if ( get_efc_num(t->at<u16>(40)) <= 1 )
    {
      set_seq3(P((gc<u8>(0x803AAF90))), P(&t->at<u8>(260)));
      if ( t->at<u16>(204) )
        t->at<u16>(204) *= 10;
      else
        t->at<u16>(204) = 10;
      ++t->at<u8>(24);
LABEL_9:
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
            make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v3)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P((void *)t->at<s16>(204)), P(t));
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

// 801A1954 eparts1830_move__FP7task_st
void eparts1830_move(task_st* t) {
    s32 v1 = 0;
    f64 v2 = 0;
    f64 v3 = 0;

  v1 = t->at<s16>(40);
  if ( v1 == 2384 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 0.6f;
      t->at<u32>(480) = 255;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = 0xFFFF;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x803AB9E8)))); return; }
  }
  else if ( v1 < 2384 && v1 >= 2380 )
  {
    if ( !t->at<u8>(24) )
    {
      v2 = 0.0f;
      v3 = -5.0f;
      t->at<f32>(488) = 0.0f;
      t->at<f32>(484) = v3;
      t->at<f32>(480) = v2;
      t->at<f32>(476) = v2;
      t->at<f32>(472) = v2;
      t->at<f32>(468) = v2;
    }
    { sp3d_type03_move(P(t), P((gc<u8>(0x803AB9E8)))); return; }
  }
  return;
}

// 801A1A0C effect435_move__FP7task_st
void effect435_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803AB1C8))), P(&t->at<u8>(260)));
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

// 801A1B68 eparts1835_move__FP7task_st
void eparts1835_move(task_st* t) {
    s32 v1 = 0;
    f64 v2 = 0;

  v1 = t->at<s16>(40);
  if ( v1 == 2387 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 0.6f;
      t->at<u32>(480) = 255;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = 16711935;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x803ABEF0)))); return; }
  }
  if ( v1 >= 2387 )
  {
    if ( v1 >= 2389 )
      return;
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 0.5f;
      t->at<u32>(480) = -10172161;
      t->at<u32>(476) = -10172161;
      t->at<u32>(472) = -10172161;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 22;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x803ABEF0)))); return; }
  }
  if ( v1 >= 2385 )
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
    { sp3d_type03_move(P(t), P((gc<u8>(0x803ABEF0)))); return; }
  }
  return;
}

// 801A1C70 effect436_move__FP7task_st
void effect436_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803ABA50))), P(&t->at<u8>(260)));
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

// 801A1DCC eparts005_move__FP7task_st
void eparts005_move(task_st* t) {
    s32* v2 = nullptr;
    s32 v3 = 0;
    u32 v4 = 0;
    f64 v5 = 0;
    s32 v6 = 0;
    u32 v7 = 0;
    u32 v8 = 0;
    s32 v9 = 0;
    u32 v10 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = P(mem<u32>(a1 + 196));
  v3 = mem<s32>(v2);
  if ( mem<s32>(v2) != 1 )
  {
    if ( mem<s32>(v2) >= 1 )
    {
      if ( v3 < 3 )
        return kill_task(P(a1));
    }
    else if ( v3 >= 0 )
    {
      return;
    }
  }
  a1 = P((u32)&g_frameCount);
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      v5 = 1000.0f;
      t->at<f32>(48) = t->at<f32>(48) + t->at<f32>(232);
      if ( t->at<f32>(48) >= v5 )
        return kill_task(P(t));
    }
    else if ( !t->at<u8>(24) )
    {
      t->at<f32>(232) = (f64)(s32)((rnd(50) + 250));
      v4 = game_rand();
      t->at<u16>(496) = P(rol32((v4 << 30) - (v4 >> 31), 2) + (v4 >> 31));
      ++t->at<u8>(24);
    }
  }
  if ( t->at<u8>(24) )
  {
    v6 = mem<s16>(G<s32>(0x805ABCE4));
    if ( v6 >= 2850 )
    {
      v8 = (s32)((u64)(2290649225LL * (v6 - 2850)) >> 32) >> 5;
      v9 = (s16)(v8 + (v8 >> 31));
      if ( v9 > 3 )
        v9 = set_loword(v9, 3);
      v10 = set_rgba(0x60606060u, 0);
      return disp_sprite3d2( t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 0, 0, t->at<u16>(496) + 91, v9, 1.0f, 1.0f, v10);
    }
    else
    {
      v7 = set_rgba(0x60606060u, 0);
      return disp_sprite3d2( t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 0, 0, t->at<u16>(496) + 87, 0, 1.0f, 1.0f, v7);
    }
  }
  return;
}

// 801A1FC8 effect439_move__FP7task_st
void effect439_move(task_st* t) {
    s32 result = 0;
    s32 v9 = 0;
    f64 v10 = 0;
    s32 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    s32 v15 = 0;
    f64 v16 = 0;
    f64 v18 = 0;
    f64 v19 = 0;
    f64 v26 = 0;
    f64 v27 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      if ( get_efc_num(t->at<u16>(40)) > 1 )
      {
LABEL_4:
        kill_task(P(t));
        goto LABEL_33;
      }
      t->at<f32>(292) = -50.0f;
      ++t->at<u8>(24);
    }
    result = G<s32>(0x805ABCE4);
    v9 = mem<s16>(G<s32>(0x805ABCE4));
    if ( v9 == 640 )
    {
      t->at<u32>(188) = 2;
    }
    else if ( v9 >= 640 )
    {
      if ( v9 == 3259 )
      {
        t->at<u32>(188) = 2;
      }
      else if ( v9 >= 3259 )
      {
        if ( v9 < 3261 )
          goto LABEL_4;
      }
      else if ( v9 == 2260 )
      {
        v10 = -50.0f;
        t->at<u32>(188) = 1;
        t->at<f32>(292) = v10;
      }
    }
    else if ( v9 == 322 )
    {
      t->at<u32>(188) = 3;
    }
    else if ( (u32)v9 < 2 )
    {
      t->at<u32>(188) = 1;
    }
    v11 = t->at<u32>(188);
    if ( v11 == 1 )
    {
      v12 = 10.0f;
      v13 = 50.0f;
      v14 = 65536.0f;
      v15 = 0;
      v16 = 360.0;
      v18 = 3000.0f;
      while ( 1 )
      {
        result = (mem<u16>(G<s32>(0x805ABCE4)) & 1 ^ ((u32)mem<s16>(G<s32>(0x805ABCE4)) >> 31)) - ((u32)mem<s16>(G<s32>(0x805ABCE4)) >> 31);
        if ( v15 >= result + 1 )
          break;
        t->at<f32>(292) = t->at<f32>(292) + (f32)v12;
        if ( t->at<f32>(292) > v13 )
          t->at<f32>(292) = -50.0f;
        unit_matrix(P(&t->at<u8>(88)));
        rot_y_matrix((s32)((f32)((f32)v14 * t->at<f32>(292)) / v16), P(&t->at<u8>(88)));
        mul_matrix(P((u8*)&G<s32>(0x804A40A0)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
        v27 = rnd(2100) ^ 0x80000000;
        set_vector3d( P(&t->at<u8>(216)), 0.0f, -2100.0f, (f32)((f32)v18 + (f32)((f64)(s32)(((u32)(s64)(v27)) ^ 0x80000000))));
        rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(&t->at<u8>(88)));
        make_eparts( 555, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), 1.0f, nullptr, P(&t->at<u8>(188)), nullptr, P(t));
        ++v15;
      }
    }
    else if ( v11 == 3 )
    {
      v19 = 80.0f;
      t->at<f32>(292) = t->at<f32>(292) + 10.0f;
      if ( t->at<f32>(292) > v19 )
        t->at<f32>(292) = -20.0f;
      unit_matrix(P(&t->at<u8>(88)));
      rot_y_matrix((s32)((f32)(65536.0f * t->at<f32>(292)) / 360.0), P(&t->at<u8>(88)));
      mul_matrix(P((u8*)&G<s32>(0x804A40A0)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
      v26 = rnd(2000) ^ 0x80000000;
      set_vector3d( P(&t->at<u8>(216)), 0.0f, -2100.0f, (f32)(2500.0f + (f32)((f64)(s32)(((u32)(s64)(v26)) ^ 0x80000000))));
      rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(&t->at<u8>(88)));
      make_eparts( 555, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), 1.0f, nullptr, P(&t->at<u8>(188)), nullptr, P(t));
    }
  }
LABEL_33:
  return;
}

// 801A2370 eparts1839_move__FP7task_st
void eparts1839_move(task_st* t) {
    s32 v1 = 0;

  if ( !t->at<u8>(24) )
    t->at<f32>(60) = 2.0f;
  v1 = t->at<s16>(40);
  if ( v1 < 2393 && v1 >= 2389 )
    { mdl_type00_move(P(t), P((gc<u8>(0x803AC0F0)))); return; }
  return;
}

// 801A23C4 effect440_move__FP7task_st
void effect440_move(task_st* t) {
    s32 result = 0;
    u64 v3 = 0;
    u64 v4 = 0;
    u64 v5 = 0;
    s16 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803ABF40))), P(&t->at<u8>(216)));
      if ( t->at<u16>(204) )
        t->at<u16>(204) *= 30;
      else
        t->at<u16>(204) = 30;
      ++t->at<u8>(24);
    }
    t->at<u32>(324) = 0;
    v3 = name2id("D15");
    get_demo_chr(v3, P(&t->at<u8>(88)), P(&t->at<u8>(324)), P(&t->at<u8>(264)));
    if ( !t->at<u32>(324) )
    {
      v4 = name2id("D15_1");
      get_demo_chr(v4, P(&t->at<u8>(88)), P(&t->at<u8>(324)), P(&t->at<u8>(264)));
      if ( !t->at<u32>(324) )
      {
        v5 = name2id("D15_2");
        get_demo_chr(v5, P(&t->at<u8>(88)), P(&t->at<u8>(324)), P(&t->at<u8>(264)));
        if ( !t->at<u32>(324) )
          return kill_task(P(t));
      }
    }
    set_vector3d(P(&t->at<u8>(240)), 0.0f, 0.0f, 0.0f);
    rot_trans_vect(P(&t->at<u8>(240)), P(&t->at<u8>(240)), P(&t->at<u8>(88)));
    t->at<f32>(244) = -21000.0f;
    unit_matrix(P(&t->at<u8>(136)));
    rot_y_matrix(t->at<u16>(464), P(&t->at<u8>(136)));
    trans_matrix(t->at<f32>(240), t->at<f32>(244), t->at<f32>(248), P(&t->at<u8>(136)));
    v6 = t->at<u16>(204);
    t->at<u16>(204) = P(v6 - 1);
    if ( v6 >= 0 )
    {
      do
      {
        if ( t->at<u16>(222) )
        {
          set_seq3(P((gc<u8>(0x803ABF40))), P(&t->at<u8>(216)));
          v7 = ((game_rand() % 360) << 16) ^ 0x80000000;
          t->at<u16>(464) = P((s32)(((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000)) / 360.0));
        }
        else
        {
          do_seq3(P(&t->at<u8>(216)));
        }
        result = t->at<s16>(226);
        if ( (result & 0x8000u) == 0 )
        {
          v8 = t->at<s16>(234) ^ 0x80000000;
          make_eparts( result, t->at<f32>(240), t->at<f32>(244), t->at<f32>(248), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), nullptr, P(&t->at<u8>(260)), nullptr, P(t));
          t->at<u16>(226) = -1;
        }
      }
      while ( t->at<u16>(220) );
    }
    else
    {
      return kill_task(P(t));
    }
  }
  return;
}

// 801A2638 effect441_move__FP7task_st
void effect441_move(task_st* t) {
    s32 result = 0;
    u64 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    u64 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    u64 v9 = 0;

  if ( !t->at<u8>(24) )
  {
    if ( get_efc_num(t->at<u16>(40)) > 1 )
      return kill_task(P(t));
    ++t->at<u8>(24);
  }
  v3 = name2id("D00");
  get_demo_chr(v3, P(&t->at<u8>(216)), P(&t->at<u8>(360)), P(&t->at<u8>(372)));
  v4 = t->at<u32>(360);
  if ( !mem<u16>(v4 + 8) )
  {
    v5 = mem<s16>(v4 + 12);
    if ( (u16)v5 )
    {
      if ( v5 == 20 )
      {
        rot_trans_vect(P((gc<u8>(0x803AC14C))), P(&t->at<u8>(44)), P(&t->at<u8>(216)));
        make_efc(368, 0, 0, 0, P((s32)t), t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 1.0f);
      }
    }
    else
    {
      rot_trans_vect(P((gc<u8>(0x803AC140))), P(&t->at<u8>(44)), P(&t->at<u8>(216)));
      make_efc(368, 0, 0, 0, P((s32)t), t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 1.0f);
    }
  }
  v6 = name2id("D01");
  get_demo_chr(v6, P(&t->at<u8>(264)), P(&t->at<u8>(364)), P(&t->at<u8>(372)));
  v7 = t->at<u32>(364);
  if ( mem<u16>(v7 + 8) == 2 )
  {
    v8 = mem<s16>(v7 + 12);
    if ( (u16)v8 )
    {
      if ( v8 == 20 )
      {
        rot_trans_vect(P((gc<u8>(0x803AC14C))), P(&t->at<u8>(44)), P(&t->at<u8>(264)));
        make_efc(368, 0, 0, 0, P((s32)t), t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 1.0f);
      }
    }
    else
    {
      rot_trans_vect(P((gc<u8>(0x803AC140))), P(&t->at<u8>(44)), P(&t->at<u8>(264)));
      make_efc(368, 0, 0, 0, P((s32)t), t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 1.0f);
    }
  }
  v9 = name2id("D0a");
  get_demo_chr(v9, P(&t->at<u8>(312)), P(&t->at<u8>(368)), P(&t->at<u8>(372)));
  result = t->at<u32>(368);
  if ( mem<u16>(result + 8) == 1 )
  {
    result = mem<s16>(result + 12);
    if ( (u16)result )
    {
      if ( result == 20 )
      {
        rot_trans_vect(P((gc<u8>(0x803AC14C))), P(&t->at<u8>(44)), P(&t->at<u8>(312)));
        { make_efc( 368, 0, 0, 0, P((s32)t), t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 1.0f); return; }
      }
    }
    else
    {
      rot_trans_vect(P((gc<u8>(0x803AC140))), P(&t->at<u8>(44)), P(&t->at<u8>(312)));
      { make_efc( 368, 0, 0, 0, P((s32)t), t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 1.0f); return; }
    }
  }
  return;
}

// 801A28C8 eparts036_move__FP7task_st
void eparts036_move(task_st* t) {
  if ( t->at<u16>(40) == 586 )
    { mdl_type00_move(P(t), P((gc<u8>(0x803AC1F8)))); return; }
  return;
}

// 801A2900 effect442_move__FP7task_st
void effect442_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803AC158))), P(&t->at<u8>(260)));
      if ( t->at<u16>(204) )
        t->at<u16>(204) *= 10;
      else
        t->at<u16>(204) = 10;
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
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v3)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P((void *)t->at<s16>(204)), P(t));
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

// 801A2A60 effect444_move__FP7task_st
void effect444_move(task_st* t) {
    s32 result = 0;
    u64 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;

  if ( !t->at<u8>(24) )
  {
    t->at<u16>(206) = 0;
    if ( get_efc_num(t->at<u16>(40)) > 1 )
    {
      kill_task(P(t));
      goto LABEL_13;
    }
    ++t->at<u8>(24);
  }
  t->at<u16>(272) = -1;
  v6 = name2id("D02_4");
  get_demo_chr(v6, P(&t->at<u8>(216)), P(&t->at<u8>(264)), P(&t->at<u8>(268)));
  result = t->at<u32>(268);
  if ( mem<u32>(result) )
  {
    result = t->at<u32>(264);
    v7 = mem<s16>(result + 8);
    if ( (u16)v7 )
    {
      if ( v7 == 1 )
      {
        t->at<u16>(272) = P(get_set_no2(P((gc<u8>(0x803AC21C))), 4u, mem<u16>(result + 12)));
        result = (s32)(gc<u8>(0x803AC21C)) + 4 * t->at<s16>(272);
        t->at<u16>(274) = P(mem<u16>(result + 2));
      }
    }
    else
    {
      t->at<u16>(272) = P(get_set_no2(P((gc<u8>(0x803AC210))), 4u, mem<u16>(result + 12)));
      result = (s32)(gc<u8>(0x803AC210)) + 4 * t->at<s16>(272);
      t->at<u16>(274) = P(mem<u16>(result + 2));
    }
    if ( t->at<s16>(272) != -1 )
    {
      v8 = 12 * t->at<s16>(274);
      v9 = mem<f32>((char*)gc<u8>(0x803AC248) + v8);
      v10 = mem<f32>((char*)gc<u8>(0x803AC248) + v8 + 4);
      v11 = mem<f32>((char*)gc<u8>(0x803AC248) + v8 + 8);
      make_eparts( 801, v9, v10, v11, 1.0f, P(&t->at<u8>(216)), P((s32*)t->at<s16>(206)), P(t->at<u32>(200)), P(t));
      make_eparts( 802, v9, v10, (f32)(-110.0f + (f32)v11), 1.0f, P(&t->at<u8>(216)), P((s32*)t->at<s16>(206)), P(t->at<u32>(200)), P(t));
      make_eparts( 803, v9, v10, (f32)(-10.0f + (f32)v11), 1.0f, P(&t->at<u8>(216)), P((s32*)t->at<s16>(206)), P(t->at<u32>(200)), P(t));
      v12 = (f32)(-100.0f + (f32)v11);
      make_eparts( 836, v9, v10, v12, 1.0f, P(&t->at<u8>(216)), P((s32*)t->at<s16>(206)), P(t->at<u32>(200)), P(t));
      make_eparts( 1401, v9, v10, v12, 1.0f, P(&t->at<u8>(216)), P((s32*)t->at<s16>(206)), P(t->at<u32>(200)), P(t));
      result = (s32)&g_frameCount;
      if ( g_gameMode2 == 82 )
        Se_On(0, 136, 0);
    }
  }
LABEL_13:
  return;
}

// 801A2CCC effect446_move__FP7task_st
void effect446_move(task_st* t) {
    s32 v2 = 0;
    s32 result = 0;
    u64 v4 = 0;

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
    if ( t->at<u16>(40) == 446 )
      t->at<u32>(304) = P("d10");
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
    if ( !g_pauseCount && !t->at<u8>(24) )
    {
      make_efc( 210, P((s32)(&t->at<u8>(88))), P((s32)(&t->at<u8>(292))), P(t->at<u32>(356)), P((s32)t), 0.0f, 0.0f, 0.0f, 1.0f);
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

// 801A2E08 effect448_move__FP7task_st
void effect448_move(task_st* t) {
    s32 v3 = 0;
    s32 result = 0;
    u64 v5 = 0;
    u64 v6 = 0;
    u64 v7 = 0;
    u64 v8 = 0;
    u64 v9 = 0;
    u64 v10 = 0;
    u64 v11 = 0;
    u64 v12 = 0;
    u64 v13 = 0;
    u64 v14 = 0;
    s16* i = nullptr;
    s32 v17 = 0;
    s32 v18 = 0;
    f64 v20 = 0;

  v3 = t->at<u8>(24);
  if ( v3 )
  {
    if ( v3 == 10 )
    {
      kill_task(P(t));
      goto LABEL_25;
    }
  }
  else
  {
    if ( get_efc_num(t->at<u16>(40)) > 1 )
    {
      kill_task(P(t));
      goto LABEL_25;
    }
    if ( t->at<u16>(40) == 448 )
      t->at<u32>(304) = P("d14");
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
        v18 = t->at<s16>(204);
        result = v18 - 1;
        t->at<u16>(204) = P(v18 - 1);
        if ( !(u16)v18 )
        {
          result = 2;
          t->at<u32>(292) = 2;
          t->at<u8>(24) = 10;
        }
      }
      else if ( !t->at<u8>(24) )
      {
        v6 = name2id("B_IPDY00");
        get_demo_chr(v6, P(&t->at<u8>(136)), P(&t->at<u8>(360)), P(&t->at<u8>(300)));
        v7 = name2id("B_IPDY01");
        get_demo_chr(v7, P(&t->at<u8>(136)), P(&t->at<u8>(364)), P(&t->at<u8>(300)));
        v8 = name2id("B_IPDY02");
        get_demo_chr(v8, P(&t->at<u8>(136)), P(&t->at<u8>(368)), P(&t->at<u8>(300)));
        v9 = name2id("B_IPDY03");
        get_demo_chr(v9, P(&t->at<u8>(136)), P(&t->at<u8>(372)), P(&t->at<u8>(300)));
        v10 = name2id("B_IPDY04");
        get_demo_chr(v10, P(&t->at<u8>(136)), P(&t->at<u8>(376)), P(&t->at<u8>(300)));
        v11 = name2id("B_IPDY05");
        get_demo_chr(v11, P(&t->at<u8>(136)), P(&t->at<u8>(380)), P(&t->at<u8>(300)));
        v12 = name2id("B_IPDY06");
        get_demo_chr(v12, P(&t->at<u8>(136)), P(&t->at<u8>(384)), P(&t->at<u8>(300)));
        v13 = name2id("B_IPDY07");
        get_demo_chr(v13, P(&t->at<u8>(136)), P(&t->at<u8>(388)), P(&t->at<u8>(300)));
        v14 = name2id("B_IPDY08");
        get_demo_chr(v14, P(&t->at<u8>(136)), P(&t->at<u8>(392)), P(&t->at<u8>(300)));
        for ( i = (s16*)(gc<u8>(0x803AC270)); ; i += 2 )
        {
          v17 = mem<s16>(i);
          if ( v17 == -1 )
            break;
          v20 = mem<s16>(i + (1)) ^ 0x80000000;
          make_eparts( v17, (f32)((f64)(s32)(((u32)(s64)(v20)) ^ 0x80000000)), 0.0f, 0.0f, 1.0f, P(&t->at<u8>(88)), P(&t->at<u8>(292)), P(&t->at<u8>(308)), P(t));
        }
        ++t->at<u8>(24);
      }
    }
  }
  else
  {
    result = 2;
    t->at<u32>(292) = 2;
    t->at<u8>(24) = 10;
  }
LABEL_25:
  return;
}

// 801A30D0 eparts1843_move__FP7task_st
void eparts1843_move(task_st* t) {
    f64 v1 = 0;
    u32 a1 = reinterpret_cast<u32>(t);

  switch ( mem<u16>(a1 + 40) )
  {
    case 0x959:
    case 0x95A:
    case 0x95C:
    case 0x95F:
    case 0x960:
      { mdl_type01_move(P(a1), P((gc<u8>(0x803AD1E8)))); return; }
    case 0x95B:
    case 0x95D:
    case 0x95E:
      { mdl_type03_move(P(a1), P((gc<u8>(0x803AD1E8)))); return; }
    case 0x961:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = -0.007f;
      goto LABEL_13;
    case 0x962:
      if ( !mem<u8>(a1 + 24) )
      {
        v1 = -0.003f;
        mem<f32>(a1 + 72) = -0.002f;
        mem<f32>(a1 + 76) = v1;
      }
      goto LABEL_13;
    case 0x963:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 72) = 0.001f;
      goto LABEL_13;
    case 0x964:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 72) = -0.001f;
LABEL_13:
      a1 = P((u32)mdl_type00_move(P(a1), P((gc<u8>(0x803AD1E8)))));
      break;
    case 0x965:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 0.8f;
        mem<u32>(a1 + 480) = -1;
        mem<u32>(a1 + 476) = 1690894335;
        mem<u32>(a1 + 472) = 1690894335;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 22;
      }
      a1 = P((u32)mdl_type04_move(P(a1), P((gc<u8>(0x803AD1E8)))));
      break;
    case 0x966:
    case 0x967:
      a1 = P((u32)sp3d_type03_move(P(a1), P((gc<u8>(0x803AD1E8)))));
      break;
    case 0x968:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 1.0f;
        mem<u32>(a1 + 480) = 1682360575;
        mem<u32>(a1 + 476) = 255;
        mem<u32>(a1 + 472) = 255;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      a1 = P((u32)sp3d_type01_move(P(a1), P((gc<u8>(0x803AD1E8)))));
      break;
    default:
      return;
  }
  return;
}

// 801A326C effect449_move__FP7task_st
void effect449_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    u8* v6 = nullptr;
    char* v7 = nullptr;
    f64 v8 = 0;
    f64 v9 = 0;
    s32 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    f64 v16 = 0;

  v3 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803AC2B8))), P(&t->at<u8>(260)));
      t->at<u32>(332) = 0;
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        v4 = t->at<s16>(282);
        if ( v4 == 32 )
        {
          result = b_set_camera_vibration(result, t->at<u16>(272), t->at<u16>(274));
        }
        else if ( result == 449 )
        {
          v11 = t->at<s16>(272) ^ 0x80000000;
          v6 = P((u8*)&G<u8>(0x805752F8) + 12 * v4);
          t->at<f32>(216) = (f64)(s32)(((u32)(s64)(v11)) ^ 0x80000000);
          v12 = t->at<s16>(274) ^ 0x80000000;
          t->at<f32>(220) = (f64)(s32)(((u32)(s64)(v12)) ^ 0x80000000);
          v14 = t->at<s16>(276) ^ 0x80000000;
          t->at<f32>(224) = (f64)(s32)(((u32)(s64)(v14)) ^ 0x80000000);
          rot_trans_vect(P(&t->at<u8>(216)), P(v6), P(mem<u32>(v3 + 12)));
          v7 = P((char*)&G<u8>(0x80575218) + 32 * v4);
          v8 = 3000.0f;
          mem<u32>(reinterpret_cast<u8*>(v7) + 28) = P(mem<u32>(v3 + 164) + t->at<u32>(332));
          v9 = 0.0f;
          mem<u32>(v7) = v6;
          v10 = (s32)mem<u32>(gc<u8>(0x803AD328) + 4 * (v4));
          mem<u32>(reinterpret_cast<u8*>(v7) + 4) = P(v6 + 4);
          mem<u32>(reinterpret_cast<u8*>(v7) + 8) = P(v6 + 8);
          mem<f32>(reinterpret_cast<u8*>(v7) + 12) = v8;
          mem<f32>(reinterpret_cast<u8*>(v7) + 16) = v9;
          mem<f32>(reinterpret_cast<u8*>(v7) + 20) = v9;
          mem<u32>(reinterpret_cast<u8*>(v7) + 24) = P(v10);
          result = make_laser(449, P((u8*)v7), P(t));
          t->at<u32>(332) += result;
        }
        else
        {
          v16 = t->at<s16>(278) ^ 0x80000000;
          v13 = t->at<s16>(274) ^ 0x80000000;
          v15 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v15)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v13)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v16)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P(t->at<u32>(200)), P(t));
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

// 801A3898 eparts1860_move__FP7task_st
void eparts1860_move(task_st* t) {
    alignas(8) u8 frame_[32] = {};  // original stack layout
    f32 (&v6)[4] = *reinterpret_cast<f32 (*)[4]>(frame_ + 8);
    s32 v2 = 0;
    s32 v3 = 0;
    s32 result = 0;
    s32 v5 = 0;

  v2 = t->at<u32>(12);
  if ( t->at<u8>(24) && (mem<u16>(v2 + 42) & 0x40) == 0 && t->at<u8>(28) == 1 )
  {
    if ( g_pauseCount )
    {
      v6[2] = 500000.0f;
      v6[1] = 500000.0f;
      v6[0] = 500000.0f;
      Se_PanChange(0, 526, P(v6));
    }
    else if ( !(mem<s32>(gc<u8>(0x804A2060) + 4 * (0)) % 0xAu) )
    {
      unit_vector3d(P((u8*)v6));
      rot_trans_vect(P((u8*)v6), P((u8*)v6), P(t->at<u32>(184)));
      Se_PanChange(0, 526, P(v6));
    }
  }
  if ( !t->at<u8>(24) )
  {
    t->at<u8>(25) = 0;
    t->at<u8>(28) = P(mem<u8>(v2 + 28));
    v3 = game_rand();
    t->at<u32>(192) = P(set_efc_loop(v3 % 10, 0x80000000));
    if ( (mem<u16>(v2 + 42) & 0x40) != 0 )
      t->at<u32>(32) = P(30 * mem<s16>(t->at<u32>(200)));
  }
  if ( (mem<u16>(v2 + 42) & 0x40) != 0 )
  {
    result = t->at<u32>(32);
    t->at<u32>(32) = P(result - 1);
    if ( result < 0 )
      return kill_task(P(t));
  }
  else
  {
    result = check_flag(1140);
    if ( result && !t->at<u8>(25) )
    {
      result = 20;
      t->at<u32>(32) = 20;
      t->at<u8>(25) = 1;
    }
    if ( t->at<u8>(25) == 1 )
    {
      t->at<u16>(210) = P(5 * (20 - t->at<u32>(32)));
      result = t->at<u32>(32);
      t->at<u32>(32) = P(result - 1);
      if ( result - 1 < 0 )
      {
        Se_Off(0, 526);
        return kill_task(P(t));
      }
    }
  }
  v5 = t->at<s16>(40);
  if ( v5 == 2413 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 0.4f;
      t->at<u32>(480) = -1;
      t->at<u32>(476) = -10210561;
      t->at<u32>(472) = -10210561;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x803AD638)))); return; }
  }
  if ( v5 >= 2413 )
  {
    if ( v5 >= 2415 )
      return;
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 0.4f;
      t->at<u32>(480) = -1;
      t->at<u32>(476) = -10210561;
      t->at<u32>(472) = -10210561;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x803AD638)))); return; }
  }
  if ( v5 == 2410 )
    { mdl_type02_move(P(t), P((gc<u8>(0x803AD638)))); return; }
  if ( v5 >= 2410 )
    { mdl_type03_move(P(t), P((gc<u8>(0x803AD638)))); return; }
  return;
}

// 801A3B68 effect456_move__FP7task_st
void effect456_move(task_st* t) {
    alignas(8) u8 frame_[64] = {};  // original stack layout
    f32& v8 = *reinterpret_cast<f32*>(frame_ + 8);
    f32& v9 = *reinterpret_cast<f32*>(frame_ + 12);
    f32& v10 = *reinterpret_cast<f32*>(frame_ + 16);
    f64& v11 = *reinterpret_cast<f64*>(frame_ + 24);
    f64& v12 = *reinterpret_cast<f64*>(frame_ + 32);
    s64& v13 = *reinterpret_cast<s64*>(frame_ + 40);
    f64& v14 = *reinterpret_cast<f64*>(frame_ + 48);
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    f64 v7 = 0;

  result = mem<s32>(gc<u8>(0x802732B4));
  v8 = mem<f32>(gc<u8>(0x802732B0));
  v9 = mem<f32>(gc<u8>(0x802732B4));
  v10 = mem<f32>(gc<u8>(0x802732B8));
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      if ( (t->at<u16>(42) & 0x40) != 0 )
      {
        unit_vector3d(P(&t->at<u8>(216)));
        rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(&t->at<u8>(136)));
        unit_matrix(P(&t->at<u8>(136)));
        v3 = t->at<s16>(206);
        if ( v3 >= 360 )
        {
          rot_z_matrix(0x4000, P(&t->at<u8>(136)));
        }
        else
        {
          v11 = (v3 << 16) ^ 0x80000000;
          v12 = (s32)(((f64)(s32)(((u32)(s64)(v11)) ^ 0x80000000)) / 360.0);
          rot_y_matrix((s16)(u16)(s64)(v12), P(&t->at<u8>(136)));
        }
        trans_matrix(t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), P(&t->at<u8>(136)));
      }
      else
      {
        unit_matrix(P(&t->at<u8>(136)));
        trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(136)));
        if ( t->at<f32>(48) < (f64)-1000.0f )
        {
          t->at<u8>(28) = 0;
        }
        else
        {
          t->at<u8>(28) = 1;
          v8 = t->at<f32>(44);
          v9 = t->at<f32>(48);
          v10 = t->at<f32>(52);
          Se_On(0, 526, 0);
          Se_PanChange(0, 526, P(&v8));
        }
        if ( check_flag(1140) )
        {
          Se_Off(0, 526);
          return kill_task(P(t));
        }
      }
      set_seq3(P((gc<u8>(0x803AD388))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    do
    {
      if ( !t->at<u16>(266) )
        do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( !t->at<u16>(282) )
        {
          v4 = t->at<s16>(272);
          v5 = t->at<s16>(274);
          v14 = t->at<s16>(278) ^ 0x80000000;
          v6 = t->at<s16>(276);
          v12 = v4 ^ 0x80000000;
          v7 = t->at<f32>(56);
          v11 = v5 ^ 0x80000000;
          v13 = (u32)(v6 ^ 0x80000000);
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v12)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v11)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v13)) ^ 0x80000000)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v14)) ^ 0x80000000)) / 100.0f) * (f32)v7), P(&t->at<u8>(136)), nullptr, P(&t->at<u8>(204)), P(t));
        }
        t->at<u16>(270) = -1;
      }
    }
    while ( t->at<u16>(264) );
  }
  return;
}

// 801A3DF8 eparts1870_move__FP7task_st
void eparts1870_move(task_st* t) {
    s32 v1 = 0;

  if ( g_gameMode == 4 )
  {
    t->at<u16>(206) = P(g_gameMode2 == 54 && mem<s16>(G<s32>(0x805ABCE4)) >= 720);
  }
  else if ( g_gameMode == 7 )
  {
    t->at<u16>(206) = 0;
  }
  v1 = t->at<s16>(40);
  if ( v1 == 2460 )
  {
LABEL_16:
    t->at<u16>(42) |= 0x20u;
    { mdl_type00_move(P(t), P((gc<u8>(0x803ADA20) + 1 * (180 * t->at<s16>(206))))); return; }
  }
  if ( v1 >= 2460 )
  {
    if ( v1 >= 2462 )
      return;
  }
  else if ( v1 != 2421 )
  {
    if ( v1 != 2420 )
      return;
    goto LABEL_16;
  }
  if ( !t->at<u8>(24) )
    t->at<f32>(76) = -0.04f;
  { mdl_type00_move(P(t), P((gc<u8>(0x803ADA20) + 1 * (180 * t->at<s16>(206))))); return; }
}

// 801A3F00 eparts1865_move__FP7task_st
void eparts1865_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;

  if ( !t->at<u8>(25) )
  {
    t->at<u32>(192) = P(set_efc_loop(0, 0x80000000));
    ++t->at<u8>(25);
  }
  result = (s32)&g_frameCount;
  if ( g_gameMode == 4 )
  {
    if ( g_gameMode2 == 54 )
    {
      result = G<s32>(0x805ABCE4);
      t->at<u16>(206) = P(mem<s16>(G<s32>(0x805ABCE4)) >= 720);
    }
    else
    {
      t->at<u16>(206) = 0;
    }
  }
  else if ( g_gameMode == 7 )
  {
    t->at<u16>(206) = 0;
  }
  v3 = t->at<s16>(40);
  if ( v3 == 2417 )
    { mdl_type03_move(P(t), P((gc<u8>(0x803ADA20) + 1 * (180 * t->at<s16>(206))))); return; }
  if ( v3 < 2417 )
  {
    if ( v3 == 2415 )
    {
      if ( (mem<s32>(gc<u8>(0x804A2060) + 4 * (0)) & 1) != 0 )
        t->at<u16>(210) = 60;
      else
        t->at<u16>(210) = 80;
    }
    else
    {
      if ( v3 < 2415 )
        return;
      if ( !t->at<u8>(24) )
        t->at<f32>(72) = 0.015f;
    }
    { mdl_type00_move(P(t), P((gc<u8>(0x803ADA20) + 1 * (180 * t->at<s16>(206))))); return; }
  }
  if ( v3 < 2420 )
    { mdl_type01_move(P(t), P((gc<u8>(0x803ADA20) + 1 * (180 * t->at<s16>(206))))); return; }
  return;
}

// 801A4094 effect457_move__FP7task_st
void effect457_move(task_st* t) {
    u8* v4 = nullptr;
    s32 v5 = 0;
    f64 v7 = 0;
    s16* i = nullptr;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s16* v12 = nullptr;
    u32 v13 = 0;
    s32 v14 = 0;
    s16* v15 = nullptr;
    f64 v19 = 0;
    f64 v20 = 0;
    f64 v21 = 0;
    f64 v22 = 0;
    f64 v23 = 0;
    f64 v24 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v4 = P(a1 + 24);
  if ( g_pauseCount )
    goto LABEL_35;
  v5 = (s8)*v4;
  if ( v5 != 1 )
  {
    if ( v5 < 1 )
    {
      if ( v5 >= 0 )
      {
        if ( g_gameMode == 4 && mem<u16>(a1 + 40) == 542 )
        {
          kill_task(P(a1));
        }
        else if ( get_efc_num(mem<u16>(a1 + 40)) <= 1 )
        {
          a1 = P((u32)(gc<u8>(0x803B0000)));
          v7 = 100.0f;
          for ( i = (s16*)(gc<u8>(0x803AD6A0)); mem<s16>(i) != -1; i += 8 )
          {
            v22 = mem<s16>(i + (5)) ^ 0x80000000;
            v19 = mem<s16>(i + (2)) ^ 0x80000000;
            make_eparts( mem<s16>(i + (1)), (f32)((f64)(s32)(((u32)(s64)(v19)) ^ 0x80000000)), (f32)((f64)(s32)(mem<s16>(i + (3)))), (f32)((f64)(s32)(mem<s16>(i + (4)))), (f32)(at<f32>(v4, 32) * (f32)((f32)((f64)(s32)(((u32)(s64)(v22)) ^ 0x80000000)) / (f32)v7)), P(mem<u32>(reinterpret_cast<u8*>(v4) + 160)), nullptr, P(mem<u32>(reinterpret_cast<u8*>(v4) + 176)), P(t));
          }
          at<u32>(v4, 8) = 70;
          if ( g_gameMode == 4 )
          {
            a1 = P((u32)*v4);
            if ( g_gameMode2 == 54 )
              *v4 = (u8)a1 + 1;
            else
              *v4 = (u8)a1 + 2;
          }
          else if ( g_gameMode == 7 )
          {
            a1 = P((u32)*v4);
            *v4 = (u8)a1 + 2;
          }
        }
        else
        {
          kill_task(P(t));
        }
      }
      goto LABEL_35;
    }
    if ( v5 >= 3 )
      goto LABEL_35;
    a1 = P(mem<u32>(a1 + 32));
    if ( mem<s32>(gc<u8>(0x804A2064) + 4 * (0)) % (u32)a1 )
      goto LABEL_35;
    v9 = game_rand() % 6;
    v10 = 4 * v9;
    a1 = P(&v4[4 * v9]);
    if ( mem<u32>(a1 + 308) )
    {
      at<u32>(v4, 8) = 6;
      goto LABEL_35;
    }
LABEL_33:
    v14 = 6 * v9;
    v15 = P((s16*)((char*)(gc<u8>(0x803ADB88)) + 6 * v9));
    v24 = mem<s16>(v15) ^ 0x80000000;
    make_eparts( 2420, (f32)((f64)(s32)(((u32)(s64)(v24)) ^ 0x80000000)), (f32)((f64)(s32)(mem<s16>(v15 + (1)))), (f32)((f64)(s32)(mem<s16>(v15 + (2)))), at<f32>(v4, 32), P(mem<u32>(reinterpret_cast<u8*>(v4) + 160)), P((s32*)&v4[v10 + 308]), P(mem<u32>(reinterpret_cast<u8*>(v4) + 176)), P(t));
    v21 = mem<s16>((char*)(gc<u8>(0x803ADB88)) + v14) ^ 0x80000000;
    make_eparts( 2421, (f32)((f64)(s32)(((u32)(s64)(v21)) ^ 0x80000000)), (f32)((f64)(s32)(mem<s16>(v15 + (1)))), (f32)((f64)(s32)(mem<s16>(v15 + (2)))), at<f32>(v4, 32), P(mem<u32>(reinterpret_cast<u8*>(v4) + 160)), nullptr, P(mem<u32>(reinterpret_cast<u8*>(v4) + 176)), P(t));
    at<u32>(v4, 8) = 70;
    goto LABEL_35;
  }
  if ( g_gameMode == 4 && mem<u16>(G<s32>(0x805ABCE4)) == 720 )
    mem<u32>(a1 + 32) = 2;
  a1 = P(mem<u32>(a1 + 32));
  if ( !(mem<s32>(gc<u8>(0x804A2064) + 4 * (0)) % (u32)a1) )
  {
    v9 = game_rand() % 6;
    v10 = 4 * v9;
    a1 = P(&v4[4 * v9]);
    if ( mem<u32>(a1 + 308) )
    {
      at<u32>(v4, 8) = 3;
      goto LABEL_35;
    }
    if ( mem<s16>(G<s32>(0x805ABCE4)) >= 720 )
    {
      v11 = 6 * v9;
      v12 = P((s16*)((char*)(gc<u8>(0x803ADB88)) + 6 * v9));
      v23 = mem<s16>(v12) ^ 0x80000000;
      make_eparts( 2460, (f32)((f64)(s32)(((u32)(s64)(v23)) ^ 0x80000000)), (f32)((f64)(s32)(mem<s16>(v12 + (1)))), (f32)((f64)(s32)(mem<s16>(v12 + (2)))), at<f32>(v4, 32), P(mem<u32>(reinterpret_cast<u8*>(v4) + 160)), P((s32*)&v4[v10 + 308]), P(mem<u32>(reinterpret_cast<u8*>(v4) + 176)), P(t));
      v20 = mem<s16>((char*)(gc<u8>(0x803ADB88)) + v11) ^ 0x80000000;
      make_eparts( 2461, (f32)((f64)(s32)(((u32)(s64)(v20)) ^ 0x80000000)), (f32)((f64)(s32)(mem<s16>(v12 + (1)))), (f32)((f64)(s32)(mem<s16>(v12 + (2)))), at<f32>(v4, 32), P(mem<u32>(reinterpret_cast<u8*>(v4) + 160)), nullptr, P(mem<u32>(reinterpret_cast<u8*>(v4) + 176)), P(t));
      v13 = game_rand();
      a1 = P((u32)(rol32((v13 << 30) - (v13 >> 31), 2) + (v13 >> 31)));
      at<u32>(v4, 8) = P(a1 + 8);
      goto LABEL_35;
    }
    goto LABEL_33;
  }
LABEL_35:
  return;
}

// 801A4674 eparts034_move__FP7task_st
void eparts034_move(task_st* t) {
    u32 v2 = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    u32 v5 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  if ( !g_pauseCount )
  {
    if ( mem<u8>(a1 + 24) == 1 )
    {
      v3 = 25.0f;
      v4 = 1000.0f;
      mem<f32>(a1 + 48) = mem<f32>(a1 + 48) + mem<f32>(a1 + 232);
      mem<f32>(a1 + 44) = mem<f32>(a1 + 44) + (f32)v3;
      if ( mem<f32>(a1 + 48) >= v4 )
        return kill_task(P(a1));
      a1 = P((u32)&G<s32>(0x804A40A0));
      if ( (f32)ppc_fmadds((f32)(G<f32>(0x804A4100) - t->at<f32>(44)), (f32)(G<f32>(0x804A4100) - t->at<f32>(44)), (f32)((f32)(G<f32>(0x804A4108) - t->at<f32>(52)) * (f32)(G<f32>(0x804A4108) - t->at<f32>(52)))) <= (f64)9000000.0f )
        return;
    }
    else if ( !mem<u8>(a1 + 24) )
    {
      v7 = (game_rand() % 40 + 60) ^ 0x80000000;
      t->at<f32>(232) = (f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000);
      v2 = game_rand();
      t->at<u16>(496) = P(rol32((v2 << 30) - (v2 >> 31), 2) + (v2 >> 31));
      t->at<u16>(496) *= 90;
      ++t->at<u8>(24);
    }
  }
  if ( t->at<u8>(24) )
  {
    v5 = set_rgba(0x3C3C3CFFu, 0);
    v8 = (t->at<s16>(496) << 16) ^ 0x80000000;
    return disp_sprite3d2( t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 0, (s32)(((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)) / 360.0), 97, 0, 1.0f, 1.0f, v5);
  }
  return;
}

// 801A4840 effect459_move__FP7task_st
void effect459_move(task_st* t) {
    s32 v2 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  if ( !g_pauseCount )
  {
    if ( !mem<u8>(a1 + 24) )
    {
      if ( g_gameMode == 4 )
        return kill_task(P(a1));
      mem<f32>(a1 + 292) = 0.0f;
      ++mem<u8>(a1 + 24);
    }
    a1 = P((u32)&G<u8>(0x804A0000));
    if ( (mem<s32>(gc<u8>(0x804A2060) + 4 * (0)) & 1) == 0 )
    {
      t->at<f32>(292) = t->at<f32>(292) + 10.0f;
      unit_matrix(P(&t->at<u8>(88)));
      rot_y_matrix((s32)((f32)(65536.0f * t->at<f32>(292)) / 360.0), P(&t->at<u8>(88)));
      trans_matrix2(G<f32>(0x804A4100), G<f32>(0x804A4104), G<f32>(0x804A4108), P(&t->at<u8>(88)));
      v2 = game_rand();
      set_vector3d( P(&t->at<u8>(216)), 0.0f, -4000.0f, (f32)((f64)(s32)((v2 % 8000 + 6000))));
      rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(&t->at<u8>(88)));
      return make_eparts( 584, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), 1.0f, nullptr, nullptr, nullptr, P(t));
    }
  }
  return;
}

// 801A49AC eparts1882_move__FP7task_st
void eparts1882_move(task_st* t) {
    s32 v1 = 0;

  v1 = t->at<s16>(40);
  if ( v1 >= 2436 )
  {
    if ( v1 < 2444 )
    {
      if ( v1 >= 2440 )
      {
        if ( !t->at<u8>(24) )
        {
          t->at<f32>(488) = 0.8f;
          t->at<u32>(480) = -1281;
          t->at<u32>(476) = -1761632001;
          t->at<u32>(472) = -1761632001;
          t->at<u32>(468) = 255;
          t->at<u32>(484) = 22;
        }
      }
      else if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 0.8f;
        t->at<u32>(480) = -1281;
        t->at<u32>(476) = -10197761;
        t->at<u32>(472) = -10197761;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 20;
      }
      { sp3d_type01_move(P(t), P((gc<u8>(0x803AE060)))); return; }
    }
  }
  else
  {
    if ( v1 == 2433 )
    {
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 0.8f;
        t->at<u32>(480) = 255;
        t->at<u32>(476) = 255;
        t->at<u32>(472) = -91473921;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 20;
      }
    }
    else
    {
      if ( v1 < 2432 )
        return;
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 0.8f;
        t->at<u32>(480) = 255;
        t->at<u32>(476) = 255;
        t->at<u32>(472) = -91473921;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 20;
      }
    }
    { mdl_type04_move(P(t), P((gc<u8>(0x803AE060)))); return; }
  }
  return;
}

// 801A4B24 effect460_move__FP7task_st
void effect460_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803ADBB0))), P(&t->at<u8>(260)));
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

// 801A4C64 eparts1894_move__FP7task_st
void eparts1894_move(task_st* t) {
    f64 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;

  switch ( t->at<u16>(40) )
  {
    case 0x98C:
    case 0x98E:
    case 0x990:
    case 0x992:
    case 0x994:
      if ( !t->at<u8>(24) )
        t->at<u8>(25) = 0;
      mdl_type01_move(P(t), P((gc<u8>(0x803AE550))));
      break;
    case 0x98D:
    case 0x98F:
    case 0x991:
    case 0x993:
    case 0x995:
      if ( !t->at<u8>(24) )
      {
        v2 = 0.1f;
        t->at<u8>(25) = 0;
        t->at<f32>(76) = v2;
      }
      mdl_type00_move(P(t), P((gc<u8>(0x803AE550))));
      break;
    default:
      break;
  }
  result = t->at<u32>(196);
  if ( result && mem<u32>(result) == 2 )
    t->at<u8>(25) = 3;
  v4 = (s8)t->at<u8>(25);
  if ( v4 == 2 )
  {
    result = t->at<u32>(196);
    if ( mem<u32>(result) == 3 )
    {
      if ( t->at<u16>(40) == 2445 )
        make_efc(460, P((s32)(&t->at<u8>(136))), 0, 0, P((s32)t), 0.0f, 0.0f, 0.0f, 1.0f);
      ++t->at<u8>(25);
    }
  }
  else if ( v4 >= 2 )
  {
    if ( v4 < 4 )
    {
      result = t->at<s16>(210);
      t->at<u16>(210) = P(result + 5);
      if ( t->at<s16>(210) > 100 )
      {
        t->at<u16>(210) = 100;
        return kill_task(P(t));
      }
    }
  }
  else if ( t->at<u8>(25) )
  {
    if ( v4 >= 0 )
    {
      result = t->at<u32>(196);
      if ( mem<u32>(result) == 1 )
      {
        t->at<u16>(42) &= ~4u;
        t->at<u16>(42) &= ~8u;
        t->at<u16>(42) &= ~0x10u;
        ++t->at<u8>(25);
      }
      else if ( mem<u32>(result) == 3 )
      {
        if ( t->at<u16>(40) == 2445 )
          result = make_efc( 460, P((s32)(&t->at<u8>(136))), 0, 0, P((s32)t), 0.0f, 0.0f, 0.0f, 1.0f);
        t->at<u8>(25) = 3;
      }
    }
  }
  else
  {
    t->at<u32>(192) = P(set_efc_loop(94, 0x80000000));
    t->at<u16>(42) |= 0xFFDFu;
    ++t->at<u8>(25);
  }
  return;
}

// 801A4E98 effect461_move__FP7task_st
void effect461_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803AE150))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( result == 460 )
        {
          result = make_efc( 460, P(t->at<u32>(184)), 0, P(t->at<u32>(200)), P((s32)t), 0.0f, 0.0f, 0.0f, 1.0f);
        }
        else if ( !t->at<u16>(282) )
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

// 801A500C effect462_move__FP7task_st
void effect462_move(task_st* t) {
    s32 v2 = 0;
    s32 result = 0;
    f64 v4 = 0;
    s32 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;

  v2 = (s8)t->at<u8>(24);
  if ( v2 == 10 )
    return kill_task(P(t));
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( v2 == 1 )
    {
      v5 = t->at<s16>(204);
      result = v5 - 1;
      t->at<u16>(204) = P(v5 - 1);
      if ( !(u16)v5 )
      {
        t->at<u32>(216) = 2;
        t->at<u8>(24) = 10;
        return;
      }
    }
    else if ( !v2 )
    {
      unit_matrix(P(&t->at<u8>(88)));
      if ( !t->at<u16>(208) )
        t->at<u16>(208) = 10;
      v6 = t->at<s16>(208) ^ 0x80000000;
      t->at<f32>(56) = (f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) / 10.0f;
      scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
      v7 = (t->at<s16>(206) << 16) ^ 0x80000000;
      rot_y_matrix((s32)(((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000)) / 360.0), P(&t->at<u8>(88)));
      mul_matrix(P(&t->at<u8>(136)), P(&t->at<u8>(88)), P(&t->at<u8>(136)));
      v4 = 0.0f;
      t->at<u32>(216) = 1;
      make_efc(267, P((s32)(&t->at<u8>(136))), P((s32)(&t->at<u8>(216))), 0, P((s32)t), v4, v4, v4, 1.0f);
      if ( !t->at<u16>(204) )
        t->at<u16>(204) = 1;
      ++t->at<u8>(24);
    }
  }
  return;
}

// 801A519C effect463_move__FP7task_st
void effect463_move(task_st* t) {
    s32 v2 = 0;
    f32* v3 = nullptr;
    f32* v4 = nullptr;
    f64 v5 = 0;
    f64 v6 = 0;
    u64 v7 = 0;
    u8* mdl_array__FUx = nullptr;
    char* v9 = nullptr;
    f32* v10 = nullptr;
    f64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    s32 v14 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  if ( !g_pauseCount )
  {
    if ( !mem<u8>(a1 + 24) )
    {
      a1 = P((u32)G<s32>(0x805ABCE4));
      if ( mem<s16>(G<s32>(0x805ABCE4)) >= 6500 )
      {
        set_seq3(P((gc<u8>(0x803AE640))), P(&t->at<u8>(260)));
        mem<s16>(gc<u8>(0x803AE6C0)) = 300;
        mem<s16>(gc<u8>(0x803AE6F0)) = 300;
        mem<s16>(gc<u8>(0x803AE720)) = 300;
        mem<s16>(gc<u8>(0x803AE750)) = 300;
        t->at<u32>(332) = 0;
        ++t->at<u8>(24);
      }
    }
    if ( t->at<u8>(24) )
    {
      while ( !t->at<u16>(266) )
      {
        do_seq3(P(&t->at<u8>(260)));
        a1 = P((u32)t->at<s16>(270));
        if ( (s16)a1 >= 0 )
        {
          if ( a1 == (u32)463 )
          {
            v2 = t->at<s16>(282);
            v3 = P((f32*)((char*)gc<u8>(0x803AE780) + 12 * v2));
            v4 = P((f32*)((char*)&G<u8>(0x805753D0) + 12 * v2));
            v5 = mem<f32>(v3 + (1));
            mem<f32>(v4) = mem<f32>(v3);
            v6 = mem<f32>(v3 + (2));
            mem<f32>(v4 + (1)) = v5;
            mem<f32>(v4 + (2)) = v6;
            v7 = name2id("ef463lsr");
            mdl_array__FUx = P((u8*)get_mdl_array(v7));
            v9 = P((char*)&G<u8>(0x80575350) + 32 * v2);
            mem<u32>(reinterpret_cast<u8*>(v9) + 28) = P(mem<u32>(mdl_array__FUx + 8) + t->at<u32>(332));
            v10 = P((f32*)((char*)(gc<u8>(0x803AE7B0)) + 12 * v2));
            v11 = mem<f32>(v10);
            mem<u32>(v9) = v4;
            v12 = mem<f32>(v10 + (1));
            mem<u32>(reinterpret_cast<u8*>(v9) + 4) = P(v4 + 1);
            v13 = mem<f32>(v10 + (2));
            mem<u32>(reinterpret_cast<u8*>(v9) + 8) = P(v4 + 2);
            v14 = (s32)mem<u32>(gc<u8>(0x803AE770) + 4 * (v2));
            mem<f32>(reinterpret_cast<u8*>(v9) + 12) = v11;
            mem<f32>(reinterpret_cast<u8*>(v9) + 16) = v12;
            mem<f32>(reinterpret_cast<u8*>(v9) + 20) = v13;
            mem<u32>(reinterpret_cast<u8*>(v9) + 24) = P(v14);
            a1 = P((u32)make_laser(463, P((u8*)v9), P(t)));
            t->at<u32>(332) += a1;
          }
          t->at<u16>(270) = -1;
        }
        if ( !t->at<u16>(264) )
          return;
      }
      return kill_task(P(t));
    }
  }
  return;
}

// 801A5358 eparts1904_move__FP7task_st
void eparts1904_move(task_st* t) {
    s32 v1 = 0;

  if ( !t->at<u8>(24) )
  {
    if ( mem<u16>(t->at<u32>(200) + 184) == 3 )
      t->at<f32>(60) = 1.0f;
    else
      t->at<f32>(60) = 0.8f;
  }
  v1 = t->at<s16>(40);
  if ( v1 < 2457 && v1 >= 2454 )
    { mdl_type00_move(P(t), P((gc<u8>(0x803AE8E0)))); return; }
  return;
}

// 801A53C8 effect464_move__FP7task_st
void effect464_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803AE7E0))), P(&t->at<u8>(260)));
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
          v3 = t->at<s16>(278) ^ 0x80000000;
          make_eparts( result, t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v3)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P(t->at<u32>(200)), P(t));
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

// 801A54CC eparts1907_move__FP7task_st
void eparts1907_move(task_st* t) {
    s32 result = 0;
    s32 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    u32 a9 = 0;
    f64 v15 = 0;
    f64 v16 = 0;
    f64 v17 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) != 1 )
    {
      if ( t->at<u8>(24) )
        goto LABEL_18;
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803AED50))), t->at<u16>(40)));
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x803AED50))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x803AED50))) + 4 * (5 * t->at<s16>(496) + 3))), P(&t->at<u8>(284)));
      set_seq(P(mem<u32>((u32)((gc<u8>(0x803AED50))) + 4 * (5 * t->at<s16>(496) + 4))), P(&t->at<u8>(308)));
      v4 = t->at<s16>(40);
      if ( v4 == 2459 )
        goto LABEL_14;
      if ( v4 < 2459 )
      {
        if ( v4 == 2457 )
        {
          v5 = 8.0f;
          t->at<f32>(228) = 48.0f;
          v6 = -1.0f;
          t->at<f32>(232) = v5;
          v7 = 2.0f;
          t->at<f32>(216) = v6;
          t->at<f32>(220) = v7;
          t->at<u16>(206) = 6;
        }
        else if ( v4 >= 2457 )
        {
          v8 = 8.0f;
          t->at<f32>(228) = 48.0f;
          v9 = 1.0f;
          t->at<f32>(232) = v8;
          v10 = 2.0f;
          t->at<f32>(216) = v9;
          t->at<f32>(220) = v10;
          t->at<u16>(206) = 6;
        }
        goto LABEL_15;
      }
      if ( v4 < 2470 && v4 >= 2466 )
      {
LABEL_14:
        v11 = -70.0f;
        t->at<f32>(228) = -70.0f;
        t->at<f32>(232) = v11;
        t->at<u16>(206) = 5;
      }
LABEL_15:
      ++t->at<u8>(24);
      goto LABEL_18;
    }
    t->at<f32>(44) = t->at<f32>(44) + t->at<f32>(216);
    t->at<f32>(48) = t->at<f32>(48) + t->at<f32>(220);
    do_seq2(P(&t->at<u8>(260)));
    do_seq2(P(&t->at<u8>(284)));
    do_seq(P(&t->at<u8>(308)));
    if ( t->at<u16>(266) )
    {
      kill_task(P(t));
      goto LABEL_20;
    }
  }
LABEL_18:
  if ( t->at<u8>(24) )
  {
    v12 = t->at<f32>(56);
    a9 = set_rgba(mem<u32>((u32)((gc<u8>(0x803AED50))) + 4 * (5 * t->at<s16>(496) + 1)), t->at<u16>(278));
    v17 = t->at<s16>(300) ^ 0x80000000;
    v15 = t->at<s16>(272) ^ 0x80000000;
    v16 = t->at<s16>(274) ^ 0x80000000;
    result = disp_sprite_custom2( P(&t->at<u8>(396)), (s32)t->at<f32>(44), (s32)t->at<f32>(48), (s32)(f32)((f32)v12 * (f32)(t->at<f32>(228) * (f32)((f32)((f64)(s32)(((u32)(s64)(v15)) ^ 0x80000000)) / 100.0f))), (s32)(f32)((f32)v12 * (f32)(t->at<f32>(232) * (f32)((f32)((f64)(s32)(((u32)(s64)(v16)) ^ 0x80000000)) / 100.0f))), (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000)) / 10.0f)) / 360.0), mem<u16>((u32)((gc<u8>(0x803AED50))) + 2 * (10 * t->at<s16>(496) + 1)), t->at<u16>(318), a9, t->at<u16>(206));
  }
LABEL_20:
  return;
}

// 801A57DC effect465_move__FP7task_st
void effect465_move(task_st* t) {
    u32 a1 = reinterpret_cast<u32>(t);
  if ( !g_pauseCount )
  {
    if ( mem<u8>(a1 + 24) == 1 )
    {
      return kill_task(P(a1));
    }
    else if ( !mem<u8>(a1 + 24) )
    {
      make_eparts( 2457, (f32)(mem<f32>(a1 + 44) - 48.0f), (f32)(mem<f32>(a1 + 48) - 4.0f), 0.0f, 1.0f, nullptr, nullptr, nullptr, nullptr);
      make_eparts( 2458, t->at<f32>(44), (f32)(t->at<f32>(48) - 4.0f), 0.0f, 1.0f, nullptr, nullptr, nullptr, nullptr);
      make_eparts( 2459, t->at<f32>(44), t->at<f32>(48), 0.0f, 1.0f, nullptr, nullptr, nullptr, nullptr);
      make_eparts( 2466, t->at<f32>(44), t->at<f32>(48), 0.0f, 1.0f, nullptr, nullptr, nullptr, nullptr);
      make_eparts( 2467, t->at<f32>(44), t->at<f32>(48), 0.0f, 1.0f, nullptr, nullptr, nullptr, nullptr);
      make_eparts( 2468, t->at<f32>(44), t->at<f32>(48), 0.0f, 1.0f, nullptr, nullptr, nullptr, nullptr);
      make_eparts( 2469, t->at<f32>(44), t->at<f32>(48), 0.0f, 1.0f, nullptr, nullptr, nullptr, nullptr);
      ++t->at<u8>(24);
    }
  }
  return;
}

// 801A597C effect466_move__FP7task_st
void effect466_move(task_st* t) {
    s16 v1 = 0;

  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      v1 = t->at<u16>(204);
      t->at<u16>(204) = P(v1 - 1);
      if ( !v1 )
        return kill_task(P(t));
      if ( t->at<u8>(25) == 1 )
      {
        t->at<u16>(240) -= 2;
        if ( t->at<s16>(240) <= 30 )
          --t->at<u8>(25);
      }
      else if ( !t->at<u8>(25) )
      {
        t->at<u16>(240) += 2;
        if ( t->at<s16>(240) >= 96 )
          ++t->at<u8>(25);
      }
    }
    else if ( !t->at<u8>(24) )
    {
      t->at<u16>(240) = 30;
      if ( t->at<u16>(204) )
        t->at<u16>(204) *= 30;
      else
        t->at<u16>(204) = 30;
      ++t->at<u8>(24);
    }
  }
  if ( t->at<u8>(24) )
    return disp_panel(0, 0, 640, 448, t->at<s16>(240) | 0x40000000, 18, 5);
  return;
}

// 801A5AB8 eparts1912_move__FP7task_st
void eparts1912_move(task_st* t) {
    f64 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    s32 v5 = 0;

  if ( !t->at<u8>(25) )
  {
    v2 = 1.0f;
    t->at<f32>(60) = t->at<f32>(56);
    t->at<f32>(56) = v2;
    t->at<u32>(192) = P(set_efc_loop(30, 0x80000000));
    ++t->at<u8>(25);
  }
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
  v5 = t->at<s16>(40);
  if ( v5 == 2464 )
  {
    if ( !t->at<u8>(24) )
      t->at<f32>(76) = 0.007f;
    { mdl_type01_move(P(t), P((gc<u8>(0x803AEFF0)))); return; }
  }
  if ( v5 >= 2464 )
  {
    if ( v5 >= 2466 )
      return;
    if ( !t->at<u8>(24) )
      t->at<f32>(76) = 0.005f;
    { mdl_type01_move(P(t), P((gc<u8>(0x803AEFF0)))); return; }
  }
  if ( v5 == 2462 )
  {
    if ( !t->at<u8>(24) )
      t->at<f32>(76) = 0.015f;
    { mdl_type01_move(P(t), P((gc<u8>(0x803AEFF0)))); return; }
  }
  if ( v5 >= 2462 )
  {
    if ( !t->at<u8>(24) )
      t->at<f32>(76) = 0.01f;
    { mdl_type01_move(P(t), P((gc<u8>(0x803AEFF0)))); return; }
  }
  return;
}

// 801A5C1C effect472_move__FP7task_st
void effect472_move(task_st* t) {
    s32 v4 = 0;
    s32 result = 0;
    u64 v6 = 0;
    f64 v8 = 0;
    s16* i = nullptr;
    s32 v10 = 0;
    f64 v13 = 0;
    f64 v14 = 0;

  v4 = t->at<u8>(24);
  if ( v4 )
  {
    if ( v4 == 10 )
    {
      kill_task(P(t));
      goto LABEL_25;
    }
  }
  else
  {
    if ( get_efc_num(t->at<u16>(40)) > 1 )
    {
      kill_task(P(t));
      goto LABEL_25;
    }
    if ( t->at<u16>(40) == 472 )
      t->at<u32>(300) = P("d11");
    if ( t->at<u16>(204) )
      t->at<u16>(204) *= 30;
    else
      t->at<u16>(204) = 30;
  }
  t->at<u32>(352) = 0;
  v6 = name2id(P(t->at<u32>(300)));
  get_demo_chr(v6, P(&t->at<u8>(88)), P(&t->at<u8>(352)), P(&t->at<u8>(296)));
  if ( t->at<u32>(352) )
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
        v10 = t->at<s16>(204);
        result = v10 - 1;
        t->at<u16>(204) = P(v10 - 1);
        if ( !(u16)v10 )
        {
          result = 2;
          t->at<u32>(292) = 2;
          t->at<u8>(24) = 10;
        }
      }
      else if ( !t->at<u8>(24) )
      {
        v8 = 100.0f;
        for ( i = (s16*)(gc<u8>(0x803AEDE0)); mem<s16>(i) != -1; i += 8 )
        {
          v14 = mem<s16>(i + (5)) ^ 0x80000000;
          v13 = mem<s16>(i + (2)) ^ 0x80000000;
          make_eparts( mem<s16>(i + (1)), (f32)((f64)(s32)(((u32)(s64)(v13)) ^ 0x80000000)), (f32)((f64)(s32)(mem<s16>(i + (3)))), (f32)((f64)(s32)(mem<s16>(i + (4)))), (f32)(t->at<f32>(56) * (f32)((f32)((f64)(s32)(((u32)(s64)(v14)) ^ 0x80000000)) / (f32)v8)), P(&t->at<u8>(88)), P(&t->at<u8>(292)), P(t->at<u32>(200)), P(t));
        }
        ++t->at<u8>(24);
      }
    }
  }
  else
  {
    result = 2;
    t->at<u32>(292) = 2;
    t->at<u8>(24) = 10;
  }
LABEL_25:
  return;
}

// 801A5E64 eparts1920_move__FP7task_st
void eparts1920_move(task_st* t) {
    s32 v1 = 0;
    s32 v2 = 0;
    u8* v3 = nullptr;
    s32 v5 = 0;
    s32 result = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;

  v5 = t->at<u8>(24);
  result = t->at<u32>(12);
  v7 = mem<u32>(result + 200);
  if ( !v5 )
  {
    t->at<u16>(206) = P(mem<u16>(result + 40));
    t->at<u16>(42) |= 2u;
    rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(mem<u32>(v7 + 12)));
    unit_matrix(P(&t->at<u8>(136)));
    trans_matrix(t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), P(&t->at<u8>(136)));
  }
  v8 = t->at<s16>(206);
  if ( v8 == 478 )
  {
    if ( !t->at<u8>(24) )
    {
      result = -1677721600;
      t->at<f32>(60) = 1.0f;
      v1 = 1687617535;
      v2 = -1677721601;
    }
    v3 = P((u8*)(gc<u8>(0x803AF5B4)));
  }
  else if ( v8 >= 478 )
  {
    if ( v8 == 480 )
    {
      if ( !t->at<u8>(24) )
      {
        result = -3670016;
        v1 = -3644161;
        v2 = -25601;
        t->at<f32>(60) = 1.2f;
      }
      v3 = P((u8*)(gc<u8>(0x803AF668)));
    }
  }
  else if ( v8 == 475 )
  {
    if ( !t->at<u8>(24) )
    {
      result = -926351360;
      v1 = -926351361;
      v2 = -1;
      t->at<f32>(60) = 0.8f;
    }
    v3 = P((u8*)(gc<u8>(0x803AF500)));
  }
  v9 = t->at<s16>(40);
  if ( v9 == 2477 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 0.8f;
      t->at<u32>(480) = 255;
      t->at<u32>(476) = P(v1);
      t->at<u32>(472) = P(v1);
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { mdl_type04_move(P(t), P(v3)); return; }
  }
  if ( v9 >= 2477 )
  {
    if ( v9 >= 2479 )
      return;
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 0.4f;
      t->at<u32>(480) = P(v2);
      t->at<u32>(476) = P(v1);
      t->at<u32>(472) = P(v1);
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { mdl_type04_move(P(t), P(v3)); return; }
  }
  if ( v9 == 2470 )
    { mdl_type00_move(P(t), P(v3)); return; }
  if ( v9 >= 2470 )
  {
    if ( v9 >= 2474 )
    {
      if ( !t->at<u8>(24) )
      {
        v10 = 0.0f;
        v11 = -20.0f;
        t->at<f32>(488) = 0.0f;
        t->at<f32>(484) = v11;
        t->at<f32>(480) = v10;
        t->at<f32>(476) = v10;
        t->at<f32>(472) = v10;
        t->at<f32>(468) = v10;
        t->at<u32>(80) = 18;
      }
      { mdl_type05_move(P(t), P(v3)); return; }
    }
    else
    {
      { mdl_type01_move(P(t), P(v3)); return; }
    }
  }
  return;
}

// 801A609C effect475_move__FP7task_st
void effect475_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803AF040))), P(&t->at<u8>(260)));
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

// 801A61DC eparts1929_move__FP7task_st
void eparts1929_move(task_st* t) {
    s32 v1 = 0;
    u8* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;

  if ( !t->at<u8>(24) )
    t->at<u16>(206) = P(mem<u16>(t->at<u32>(12) + 40));
  v3 = t->at<s16>(206);
  if ( v3 == 479 )
  {
    if ( !t->at<u8>(24) )
    {
      v1 = 1687617535;
      t->at<f32>(60) = 1.2f;
    }
    v2 = P((u8*)(gc<u8>(0x803AF930)));
  }
  else if ( v3 >= 479 )
  {
    if ( v3 == 481 )
    {
      if ( !t->at<u8>(24) )
      {
        v1 = -3644161;
        t->at<f32>(60) = 1.4f;
      }
      v2 = P((u8*)(gc<u8>(0x803AF980)));
    }
  }
  else if ( v3 == 476 )
  {
    if ( !t->at<u8>(24) )
    {
      v1 = -926351361;
      t->at<f32>(60) = 1.0f;
    }
    v2 = P((u8*)(gc<u8>(0x803AF8E0)));
  }
  v4 = t->at<s16>(40);
  if ( v4 == 2481 )
  {
    if ( !t->at<u8>(24) )
      t->at<f32>(76) = -0.08f;
    { mdl_type01_move(P(t), P(v2)); return; }
  }
  if ( v4 < 2481 )
  {
    if ( v4 == 2479 )
    {
      if ( !t->at<u8>(24) )
        t->at<f32>(76) = -0.04f;
    }
    else
    {
      if ( v4 < 2479 )
        return;
      if ( !t->at<u8>(24) )
        t->at<f32>(76) = -0.06f;
    }
    { mdl_type01_move(P(t), P(v2)); return; }
  }
  if ( v4 < 2483 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 0.3f;
      t->at<u32>(480) = -1;
      t->at<u32>(476) = P(v1);
      t->at<u32>(472) = P(v1);
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P(v2)); return; }
  }
  return;
}

// 801A6360 effect476_move__FP7task_st
void effect476_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803AF720))), P(&t->at<u8>(260)));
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

// 801A64A0 eparts043_move__FP7task_st
void eparts043_move(task_st* t) {
    f64 v3 = 0;
    s32 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    u32 v8 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  if ( !g_pauseCount )
  {
    if ( mem<u8>(a1 + 24) == 1 )
    {
      v4 = mem<u32>(a1 + 32);
      mem<u32>(a1 + 32) = P(v4 - 1);
      if ( !v4 )
      {
        kill_task(P(a1));
        goto LABEL_18;
      }
      v5 = 0.02;
      mem<f32>(a1 + 48) = mem<f32>(a1 + 48) + mem<f32>(a1 + 232);
      mem<f32>(a1 + 56) = mem<f32>(a1 + 56) + v5;
      if ( mem<s32>(a1 + 32) >= 10 )
        mem<u16>(a1 + 210) -= 10;
      else
        mem<u16>(a1 + 210) += 10;
      v6 = get_sqrt((f32)ppc_fmadds((f32)(mem<f32>(a1 + 52) - G<f32>(0x804A4108)), (f32)(mem<f32>(a1 + 52) - G<f32>(0x804A4108)), (f32)ppc_fmadds((f32)(mem<f32>(a1 + 44) - G<f32>(0x804A4100)), (f32)(mem<f32>(a1 + 44) - G<f32>(0x804A4100)), (f32)((f32)(mem<f32>(a1 + 48) - G<f32>(0x804A4104)) * (f32)(mem<f32>(a1 + 48) - G<f32>(0x804A4104))))));
      if ( v6 <= 6000.0f )
      {
        a1 = P((u32)t->at<s16>(210));
        t->at<u16>(210) = P((u16)a1 + 15);
      }
      if ( t->at<s16>(210) < 0 )
        t->at<u16>(210) = 0;
      if ( t->at<s16>(210) > 100 )
      {
        kill_task(P(t));
        goto LABEL_18;
      }
    }
    else if ( !mem<u8>(a1 + 24) )
    {
      v3 = 1.5;
      mem<u16>(a1 + 210) = 100;
      mem<f32>(a1 + 56) = mem<f32>(a1 + 56) * v3;
      v11 = (game_rand() % 6 + 16) ^ 0x80000000;
      t->at<f32>(232) = (f64)(s32)(((u32)(s64)(v11)) ^ 0x80000000);
      v12 = ((game_rand() % 360) << 16) ^ 0x80000000;
      t->at<u16>(244) = P((s32)(((f64)(s32)(((u32)(s64)(v12)) ^ 0x80000000)) / 360.0));
      t->at<u32>(32) = P(game_rand() % 30 + 150);
      ++t->at<u8>(24);
    }
  }
  if ( t->at<u8>(24) )
  {
    v7 = t->at<f32>(56);
    v8 = set_rgba(0x3C3C3CFFu, t->at<u16>(210));
    disp_sprite3d2( t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 0, t->at<u16>(244), 37, 0, v7, v7, v8);
  }
LABEL_18:
  return;
}

// 801A6744 effect477_move__FP7task_st
void effect477_move(task_st* t) {
    alignas(8) u8 frame_[32] = {};  // original stack layout
    f32 (&v13)[5] = *reinterpret_cast<f32 (*)[5]>(frame_ + 8);
    s32 v2 = 0;
    s32 v3 = 0;
    u32 v4 = 0;
    f64 v5 = 0;
    s32 v6 = 0;
    f64 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  if ( !g_pauseCount )
  {
    v2 = (s8)mem<u8>(a1 + 24);
    if ( v2 == 1 )
    {
      a1 = P(mem<u32>(a1 + 32));
      t->at<u32>(32) = P(a1 - 1);
      if ( !a1 )
      {
        t->at<u16>(234) = P(game_rand() % t->at<s16>(232));
        t->at<u32>(32) = 1;
        v4 = game_rand();
        t->at<u32>(36) = P(rol32((v4 << 30) - (v4 >> 31), 2) + (v4 >> 31) + 9);
        ++t->at<u8>(24);
      }
    }
    else if ( v2 >= 1 )
    {
      if ( v2 < 3 )
      {
        a1 = P(mem<u32>(a1 + 32));
        t->at<u32>(32) = P(a1 - 1);
        if ( !a1 )
        {
          v5 = get_sqrt((f32)ppc_fmadds((f32)(t->at<f32>(52) - G<f32>(0x804A4108)), (f32)(t->at<f32>(52) - G<f32>(0x804A4108)), (f32)ppc_fmadds((f32)(t->at<f32>(44) - G<f32>(0x804A4100)), (f32)(t->at<f32>(44) - G<f32>(0x804A4100)), (f32)((f32)(t->at<f32>(48) - G<f32>(0x804A4104)) * (f32)(t->at<f32>(48) - G<f32>(0x804A4104))))));
          if ( v5 > 6000.0f )
          {
            v6 = game_rand();
            v7 = 1.0f;
            t->at<u32>(32) = P(v6 % 10 + 6);
            make_eparts( 593, mem<f32>(t->at<u32>(228) + 12 * t->at<s16>(234)), mem<f32>(t->at<u32>(228) + 12 * t->at<s16>(234) + 4), mem<f32>(t->at<u32>(228) + 12 * t->at<s16>(234) + 8), v7, nullptr, nullptr, nullptr, P(t));
            v8 = t->at<u32>(228);
            v9 = 12 * t->at<s16>(234);
            v13[0] = mem<f32>(v8 + v9);
            v10 = v8 + v9;
            v13[1] = mem<f32>(v10 + 4);
            v13[2] = mem<f32>(v10 + 8);
            v11 = t->at<s16>(238);
            if ( v11 == 2 )
            {
              Se_On(0, 523, P(v13));
              ++t->at<u16>(238);
            }
            else if ( v11 >= 2 )
            {
              if ( v11 < 4 )
              {
                Se_On(0, 524, P(v13));
                t->at<u16>(238) = 0;
              }
            }
            else if ( t->at<u16>(238) )
            {
              if ( v11 >= 0 )
              {
                Se_On(0, 522, P(v13));
                ++t->at<u16>(238);
              }
            }
            else
            {
              Se_On(0, 521, P(v13));
              ++t->at<u16>(238);
            }
          }
          a1 = P(t->at<u32>(36));
          t->at<u32>(36) = P(a1 - 1);
          if ( !a1 )
          {
            t->at<u32>(32) = P(game_rand() % 10 + 10);
            --t->at<u8>(24);
          }
        }
      }
    }
    else if ( v2 >= 0 )
    {
      if ( g_gameMode == 4 )
      {
        return kill_task(P(a1));
      }
      else
      {
        mem<u16>(a1 + 236) = P(get_set_no2(P((gc<u8>(0x803B0378))), 8u, g_area));
        v3 = t->at<s16>(236);
        if ( v3 == -1 )
        {
          return kill_task(P(t));
        }
        else
        {
          t->at<u16>(232) = P(mem<u16>((gc<u8>(0x803B0378)) + 2 * (4 * v3 + 1)));
          t->at<u32>(228) = P(mem<u32>((u32)((gc<u8>(0x803B0378))) + 4 * (2 * t->at<s16>(236) + 1)));
          t->at<u16>(238) = 0;
          t->at<u32>(32) = 1;
          ++t->at<u8>(24);
        }
      }
    }
  }
  return;
}

// 801A6A7C zan_move00__FP7task_st
void zan_move00(task_st* t) {
    alignas(8) u8 frame_[64] = {};  // original stack layout
    f32& v8 = *reinterpret_cast<f32*>(frame_ + 8);
    f32& v9 = *reinterpret_cast<f32*>(frame_ + 12);
    f32& v10 = *reinterpret_cast<f32*>(frame_ + 16);
    u8* v1 = nullptr;
    s32 v2 = 0;
    s32 v3 = 0;
    f32* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;

  v1 = P(&t->at<u8>(24));
  v2 = 0;
  v3 = 0;
  v4 = P(&t->at<u8>(24));
  v5 = 0;
  v6 = t->at<u32>(200);
  do
  {
    mul_matrix( P(mem<u32>(v6 + 12)), P((u8*)(mem<u32>(v6 + 48) + 48 * mem<s16>((char*)(gc<u8>(0x803B03D0)) + 68 * at<s16>(v1, 288) + v2 + 14) + 3864)), P(v1 + 64));
    rot_trans_vect( P((u8*)(gc<u8>(0x803B03D0)) + 68 * at<s16>(v1, 288) + v3 + 32), P((u8*)&v8), P(v1 + 64));
    mem<f32>(v4 + (50)) = v8;
    mem<f32>(v4 + (51)) = v9;
    mem<f32>(v4 + (52)) = v10;
    rot_trans_vect( P((u8*)(gc<u8>(0x803B03D0)) + 68 * at<s16>(v1, 288) + v3 + 20), P((u8*)&v8), P(v1 + 64));
    ++v5;
    v2 += 2;
    mem<f32>(v4 + (53)) = v8;
    v3 += 24;
    mem<f32>(v4 + (54)) = v9;
    mem<f32>(v4 + (55)) = v10;
    v4 += 12;
  }
  while ( v5 < 2 );
  return;
}

// 801A6B78 effect482_move__FP7task_st
void effect482_move(task_st* t) {
    u8* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    u8* v5 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s16 v11 = 0;
  v2 = P(&t->at<u8>(24));
  v3 = t->at<u32>(200);
  if ( !g_pauseCount )
  {
    v4 = (s8)*v2;
    if ( v4 == 10 )
      return kill_task(P(t));
    if ( v4 < 10 && !*v2 )
    {
      t->at<u16>(312) = P(get_set_no2(P((gc<u8>(0x803B03D0))), 0x44u, mem<u16>(v3 + 186)));
      if ( at<s16>(v2, 288) == -1 )
        return kill_task(P(t));
      v5 = P(v2);
      v6 = 0;
      v7 = 0;
      at<u16>(v2, 180) = P(mem<u32>(mem<u32>(reinterpret_cast<u8*>(v2) + 172)));
      v8 = (~((at<s16>(v2, 16) - 547) | (547 - at<s16>(v2, 16))) >> 31) + 2;
      while ( v7 < v8 )
      {
        { u64 id_ = name2id(P(mem<u32>((u32)((gc<u8>(0x803B03D0))) + 4 * (17 * at<s16>(v2, 288) + 1)))); v9 = (u32)(id_ >> 32); v10 = (u32)id_; }
        at<u32>(v5, 196) = P(v10);
        at<u32>(v5, 192) = P(v9);
        at<u32>(v5, 224) = P(mem<u32>((u32)((gc<u8>(0x803B03D0))) + 4 * (17 * at<s16>(v2, 288) + 2)));
        at<u16>(v5, 230) = P(mem<u16>((u32)((gc<u8>(0x803B03D0))) + 2 * (34 * at<s16>(v2, 288) + 6)));
        at<u16>(v5, 232) = 0;
        at<u16>(v5, 228) = 0;
        at<u32>(v5, 236) = P(mem<u32>(v3 + 172) + v6);
        v6 += make_zanzou02(P(v5 + 192), P(t));
        v5 += 48;
        ++v7;
      }
      ++*v2;
    }
    v11 = at<u16>(v2, 180);
    at<u16>(v2, 180) = P(v11 - 1);
    if ( !v11 )
    {
      at<u16>(v2, 228) = 1;
      at<u16>(v2, 276) = 1;
      *v2 = 10;
    }
    { call_fn<s32>(mem<u32>(gc<u8>(0x805AB960) + 4 * (mem<s16>((u32)((gc<u8>(0x803B03D0))) + 2 * (34 * at<s16>(v2, 288) + 1)))), t); return; }
  }
  return;
}

// 801A6D34 eparts1933_move__FP7task_st
void eparts1933_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;

  result = set_efc_loop(0, 0x80000000);
  t->at<u32>(192) = P(result);
  t->at<u16>(42) |= 2u;
  v3 = t->at<s16>(40);
  if ( v3 == 2486 )
  {
    if ( !t->at<u8>(24) )
      t->at<f32>(76) = -0.007f;
    { mdl_type00_move(P(t), P((gc<u8>(0x803B0A98)))); return; }
  }
  if ( v3 >= 2486 )
  {
    if ( v3 >= 2491 )
      return;
    if ( v3 >= 2488 )
      { mdl_type03_move(P(t), P((gc<u8>(0x803B0A98)))); return; }
    if ( !t->at<u8>(24) )
      t->at<f32>(76) = -0.01f;
    { mdl_type00_move(P(t), P((gc<u8>(0x803B0A98)))); return; }
  }
  if ( v3 == 2484 )
  {
    if ( !t->at<u8>(24) )
      t->at<f32>(76) = -0.005f;
    { mdl_type00_move(P(t), P((gc<u8>(0x803B0A98)))); return; }
  }
  if ( v3 > 2482 )
    { mdl_type00_move(P(t), P((gc<u8>(0x803B0A98)))); return; }
  return;
}

// 801A6E50 effect483_move__FP7task_st
void effect483_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803B0638))), P(&t->at<u8>(260)));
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

// 801A6F90 eparts1941_move__FP7task_st
void eparts1941_move(task_st* t) {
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
  if ( v4 < 2493 && v4 >= 2491 )
    { mdl_type03_move(P(t), P((gc<u8>(0x803B0C38)))); return; }
  return;
}

// 801A7044 effect484_move__FP7task_st
void effect484_move(task_st* t) {
    s32 v2 = 0;
    f64 v3 = 0;
    s32 v4 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  if ( !g_pauseCount )
  {
    v2 = (s8)mem<u8>(a1 + 24);
    if ( v2 == 1 )
    {
      v4 = mem<s16>(a1 + 204);
      a1 = P((u32)(v4 - 1));
      t->at<u16>(204) = P(v4 - 1);
      if ( !(u16)v4 )
      {
        t->at<u32>(188) = 2;
        t->at<u8>(24) = 10;
        return;
      }
    }
    else if ( v2 >= 1 )
    {
      if ( v2 == 10 )
        return kill_task(P(a1));
    }
    else if ( v2 >= 0 )
    {
      if ( get_efc_num(mem<u16>(a1 + 40)) <= 1 )
      {
        v3 = 0.0f;
        t->at<u32>(188) = 1;
        make_eparts( 2491, v3, v3, v3, t->at<f32>(56), P(&t->at<u8>(136)), P(&t->at<u8>(188)), nullptr, P(t));
        make_eparts( 2492, 0.0f, 0.0f, 0.0f, t->at<f32>(56), P(&t->at<u8>(136)), P(&t->at<u8>(188)), nullptr, P(t));
        if ( t->at<u16>(204) )
          t->at<u16>(204) *= 30;
        else
          t->at<u16>(204) = 30;
        ++t->at<u8>(24);
      }
      else
      {
        return kill_task(P(t));
      }
    }
  }
  return;
}

// 801A717C eparts046_move__FP7task_st
void eparts046_move(task_st* t) {
    s32 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    s32 v7 = 0;
    f64 v8 = 0;
    f64 v10 = 0;
    s32 v11 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    f64 v16 = 0;
    f64 v17 = 0;
    f64 v18 = 0;
    f64 v19 = 0;
    f64 v20 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  if ( g_pauseCount )
  {
LABEL_26:
    if ( t->at<u8>(24) )
    {
      unit_matrix(P(&t->at<u8>(88)));
      rot_x_matrix(t->at<u16>(240), P(&t->at<u8>(88)));
      rot_y_matrix(t->at<u16>(242), P(&t->at<u8>(88)));
      scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
      a1 = P((u32)disp_mdl2_custom2( P(&t->at<u8>(88)), t->at<u16>(206) + 910, 0, P(t->at<u32>(332)), 4, 0.0f, 0.0f, 0));
    }
    goto LABEL_28;
  }
  v3 = (s8)mem<u8>(a1 + 24);
  if ( v3 != 1 )
  {
    if ( v3 >= 1 )
    {
      if ( v3 == 10 )
      {
        kill_task(P(a1));
        goto LABEL_28;
      }
    }
    else if ( v3 >= 0 )
    {
      if ( mem<f32>(a1 + 56) >= (f64)7.0f )
        mem<u16>(a1 + 206) = 0;
      else
        mem<u16>(a1 + 206) = P(game_rand() % 3);
      t->at<f32>(44) = -3800.0f;
      v14 = (-30000 - game_rand() % 10000) ^ 0x80000000;
      t->at<f32>(48) = (f64)(s32)(((u32)(s64)(v14)) ^ 0x80000000);
      v16 = (-12000 - game_rand() % 10000) ^ 0x80000000;
      t->at<f32>(52) = (f64)(s32)(((u32)(s64)(v16)) ^ 0x80000000);
      if ( (game_rand() & 1) != 0 )
        t->at<f32>(52) = t->at<f32>(52) * -1.0f;
      if ( t->at<f32>(56) >= (f64)7.0f )
      {
        v6 = 0.0f;
        t->at<f32>(44) = -3800.0f;
        v5 = v6;
        t->at<f32>(48) = -35000.0f;
        t->at<f32>(52) = v6;
      }
      else
      {
        v4 = frnd2(2000.0f, 1);
        v5 = v4;
      }
      v7 = game_rand();
      v8 = 3000.0f;
      v10 = 0.0f;
      t->at<u32>(32) = P(v7 % 15 + 50);
      v17 = t->at<u32>(32) ^ 0x80000000;
      t->at<f32>(228) = (f32)((f32)v8 - t->at<f32>(44)) / (f32)((f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000));
      v15 = t->at<u32>(32) ^ 0x80000000;
      t->at<f32>(232) = (f32)((f32)v10 - t->at<f32>(48)) / (f32)((f64)(s32)(((u32)(s64)(v15)) ^ 0x80000000));
      v18 = t->at<u32>(32) ^ 0x80000000;
      t->at<f32>(236) = (f32)((f32)v5 - t->at<f32>(52)) / (f32)((f64)(s32)(((u32)(s64)(v18)) ^ 0x80000000));
      v19 = ((game_rand() % 360) << 16) ^ 0x80000000;
      t->at<u16>(240) = P((s32)(((f64)(s32)(((u32)(s64)(v19)) ^ 0x80000000)) / 360.0));
      v20 = ((game_rand() % 180) << 16) ^ 0x80000000;
      t->at<u16>(242) = P((s32)(((f64)(s32)(((u32)(s64)(v20)) ^ 0x80000000)) / 360.0));
      t->at<u32>(332) = -1;
      ++t->at<u8>(24);
    }
    goto LABEL_26;
  }
  v11 = mem<u32>(a1 + 32);
  t->at<u32>(32) = P(v11 - 1);
  if ( v11 )
  {
    if ( t->at<s32>(32) <= 40 )
      t->at<u32>(332) = -1;
    a1 = P((u32)t->at<s16>(242));
    t->at<u16>(242) = P((u16)a1 + 546);
    t->at<f32>(44) = t->at<f32>(44) + t->at<f32>(228);
    t->at<f32>(48) = t->at<f32>(48) + t->at<f32>(232);
    t->at<f32>(52) = t->at<f32>(52) + t->at<f32>(236);
    goto LABEL_26;
  }
  if ( t->at<f32>(56) >= (f64)7.0f )
  {
    make_efc(125, 0, 0, 0, P((s32)t), t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 1.0f);
  }
  else
  {
    Se_On(0, 30, 0);
    unit_matrix(P(&t->at<u8>(136)));
    trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(136)));
    make_efc(150, P((s32)(&t->at<u8>(136))), 0, 0, P((s32)t), 0.0f, 0.0f, 0.0f, t->at<f32>(56));
  }
  a1 = P((u32)b_set_camera_vibration(30, 364, 364));
  t->at<u8>(24) = 10;
LABEL_28:
  return;
}

// 801A7654 effect491_move__FP7task_st
void effect491_move(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  if ( !g_pauseCount )
  {
    v2 = (s8)mem<u8>(a1 + 24);
    if ( v2 == 2 )
    {
      a1 = P(mem<u32>(a1 + 32));
      t->at<u32>(32) = P(a1 - 1);
      if ( !a1 )
      {
        v8 = 0.0f;
        t->at<f32>(56) = 7.0f;
        make_eparts(596, v8, v8, v8, t->at<f32>(56), nullptr, nullptr, nullptr, P(t));
        ++t->at<u8>(24);
      }
    }
    else if ( v2 >= 2 )
    {
      if ( v2 < 4 )
        return kill_task(P(a1));
    }
    else if ( mem<u8>(a1 + 24) )
    {
      if ( v2 >= 0 )
      {
        if ( mem<u32>(a1 + 32) == 55 )
          b_set_camera_vibration(115, 145, 145);
        v3 = t->at<u32>(32);
        t->at<u32>(32) = P(v3 - 1);
        if ( v3 )
        {
          a1 = P(t->at<u32>(36));
          t->at<u32>(36) = P(a1 - 1);
          if ( !a1 )
          {
            v4 = game_rand();
            v5 = 2.0f;
            t->at<u32>(36) = P(v4 % 5 + 10);
            v6 = frnd(v5, 1000);
            v7 = 0.0f;
            t->at<f32>(56) = 2.0f + (f32)v6;
            return make_eparts( 596, v7, v7, v7, t->at<f32>(56), nullptr, nullptr, nullptr, P(t));
          }
        }
        else
        {
          t->at<u32>(32) = 60;
          ++t->at<u8>(24);
        }
      }
    }
    else
    {
      mem<u32>(a1 + 32) = 120;
      mem<u32>(a1 + 36) = 1;
      a1 = P((u32)mem<u8>(a1 + 24));
      t->at<u8>(24) = P((u8)a1 + 1);
    }
  }
  return;
}

// 801A7804 effect492_move__FP7task_st
void effect492_move(task_st* t) {
    f64 v3 = 0;
    f64 v4 = 0;
    u32 v5 = 0;
    u64 v6 = 0;
    u32 v7 = 0;
    u64 v8 = 0;

  if ( !t->at<u8>(24) )
  {
    if ( get_efc_num(t->at<u16>(40)) > 1 )
      return kill_task(P(t));
    v3 = 0.0f;
    t->at<f32>(48) = 0.0f;
    t->at<f32>(232) = v3;
    ++t->at<u8>(24);
  }
  if ( !g_pauseCount )
  {
    v4 = 0.003f;
    t->at<f32>(48) = t->at<f32>(48) + 0.001f;
    t->at<f32>(232) = t->at<f32>(232) + (f32)v4;
  }
  unit_matrix(P(&t->at<u8>(88)));
  v5 = set_rgba(0xFFFFFFFF, 20);
  v6 = name2id("S_SASN01");
  disp_mdl2(P(&t->at<u8>(88)), v6, v5, 4, 20, 0, 0.0f, t->at<f32>(48), 0);
  v7 = set_rgba(0xFA9664FF, 85);
  v8 = name2id("S_SASN02");
  return disp_mdl2(P(&t->at<u8>(88)), v8, v7, 4, 20, 0, 0.0f, t->at<f32>(232), 0);
}

// 801A794C eparts138_move__FP7task_st
void eparts138_move(task_st* t) {
    s32 v1 = 0;
    u32 v2 = 0;
    u32* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    u32 v15 = 0;
    s32 v16 = 0;
    u32 v17 = 0;
    s32 v18 = 0;
    u32 v19 = 0;
    u32 v20 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  if ( !g_pauseCount )
  {
    if ( mem<u8>(a1 + 24) == 1 )
    {
      v11 = mem<u32>(a1 + 32);
      mem<u32>(a1 + 32) = P(v11 - 1);
      if ( !v11 )
        return kill_task(P(a1));
      v12 = mem<u32>(a1 + 32);
      if ( v12 < 100 )
        mem<u32>(a1 + 36) = P(100 - v12);
    }
    else if ( !mem<u8>(a1 + 24) )
    {
      mem<u16>(a1 + 206) = P(mem<u32>(a1 + 196));
      mem<u32>(a1 + 32) = 180;
      v4 = P(mem<u32>(a1 + 184));
      v5 = mem<u32>(v4 + (1));
      mem<u32>(a1 + 88) = P(mem<u32>(v4));
      mem<u32>(a1 + 92) = P(v5);
      v6 = mem<u32>(v4 + (3));
      mem<u32>(a1 + 96) = P(mem<u32>(v4 + (2)));
      mem<u32>(a1 + 100) = P(v6);
      v7 = mem<u32>(v4 + (5));
      mem<u32>(a1 + 104) = P(mem<u32>(v4 + (4)));
      mem<u32>(a1 + 108) = P(v7);
      v8 = mem<u32>(v4 + (7));
      mem<u32>(a1 + 112) = P(mem<u32>(v4 + (6)));
      mem<u32>(a1 + 116) = P(v8);
      v9 = mem<u32>(v4 + (9));
      mem<u32>(a1 + 120) = P(mem<u32>(v4 + (8)));
      mem<u32>(a1 + 124) = P(v9);
      v10 = mem<u32>(v4 + (11));
      mem<u32>(a1 + 128) = P(mem<u32>(v4 + (10)));
      mem<u32>(a1 + 132) = P(v10);
      if ( mem<u16>(a1 + 206) == 1 )
      {
        unit_matrix(P(a1 + 136));
        rot_z_matrix(0x8000, P(&t->at<u8>(136)));
        mul_matrix(P(&t->at<u8>(88)), P(&t->at<u8>(136)), P(&t->at<u8>(88)));
      }
      trans_matrix2(t->at<f32>(44), -50.0f, t->at<f32>(52), P(&t->at<u8>(88)));
      t->at<u32>(36) = 0;
      ++t->at<u8>(24);
    }
  }
  if ( t->at<u8>(24) )
  {
    v13 = t->at<s16>(40);
    if ( v13 == 794 )
    {
      { u64 id_ = name2id("D_ZAHI00"); v16 = (u32)(id_ >> 32); v17 = (u32)id_; }
      v2 = v17;
      v1 = v16;
    }
    else if ( v13 >= 794 )
    {
      if ( v13 == 799 )
      {
        { u64 id_ = name2id("D_MAHI00"); v18 = (u32)(id_ >> 32); v19 = (u32)id_; }
        v2 = v19;
        v1 = v18;
      }
    }
    else if ( v13 == 688 )
    {
      { u64 id_ = name2id("D_XAHI00"); v14 = (u32)(id_ >> 32); v15 = (u32)id_; }
      v2 = v15;
      v1 = v14;
    }
    v20 = set_rgba2(0xFFFFFFC8, P(t->at<u32>(36)));
    return disp_mdl2(P(&t->at<u8>(88)), ((u64)(v1) << 32 | (u32)(v2)), v20, 3, 18, 0, 0.0f, 0.0f, 0);
  }
  return;
}

// 801A7B78 effect493_move__FP7task_st
void effect493_move(task_st* t) {
    s32 result = 0;
    u64 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    u64 v18 = 0;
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
    s32 v36 = 0;
    s32 v37 = 0;
    s32 v38 = 0;
    s32 v39 = 0;
    s32 v40 = 0;
    s32 v41 = 0;
    s32 v42 = 0;
    s32 v43 = 0;
    s32 v44 = 0;
    s32 v45 = 0;
    s32 v46 = 0;
    s32 v47 = 0;
    s32 v48 = 0;
    s32 v49 = 0;
    s32 v50 = 0;
    s32 v51 = 0;
    s32 v52 = 0;
    u64 v53 = 0;
    s32 v54 = 0;
    s32 v55 = 0;
    s32 v56 = 0;
    s32 v57 = 0;
    s32 v58 = 0;
    s32 v59 = 0;
    s32 v60 = 0;
    s32 v61 = 0;
    s32 v62 = 0;
    s32 v63 = 0;
    s32 v64 = 0;
    s32 v65 = 0;
    s32 v66 = 0;

  if ( !t->at<u8>(24) )
  {
    if ( get_efc_num(t->at<u16>(40)) > 1 )
      return kill_task(P(t));
    ++t->at<u8>(24);
  }
  result = mem<s16>(G<s32>(0x805ABCE4));
  if ( (u16)result && (result < 220 || result > 950) && result < 1400 )
  {
    v3 = name2id("D00");
    get_demo_chr(v3, P(&t->at<u8>(216)), P(&t->at<u8>(408)), P(&t->at<u8>(420)));
    v4 = t->at<u32>(408);
    if ( !mem<u16>(v4 + 8) )
    {
      v5 = mem<s16>(v4 + 12);
      if ( v5 == 25 )
      {
        rot_trans_vect(P((gc<u8>(0x803B0C60))), P(&t->at<u8>(44)), P(&t->at<u8>(216)));
        make_eparts( 688, t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 1.0f, P(&t->at<u8>(216)), nullptr, nullptr, P(t));
        unit_matrix(P(&t->at<u8>(360)));
        v6 = t->at<u32>(220);
        t->at<u32>(360) = P(t->at<u32>(216));
        t->at<u32>(364) = P(v6);
        v7 = t->at<u32>(228);
        t->at<u32>(368) = P(t->at<u32>(224));
        t->at<u32>(372) = P(v7);
        v8 = t->at<u32>(236);
        t->at<u32>(376) = P(t->at<u32>(232));
        t->at<u32>(380) = P(v8);
        v9 = t->at<u32>(244);
        t->at<u32>(384) = P(t->at<u32>(240));
        t->at<u32>(388) = P(v9);
        v10 = t->at<u32>(252);
        t->at<u32>(392) = P(t->at<u32>(248));
        t->at<u32>(396) = P(v10);
        v11 = t->at<u32>(260);
        t->at<u32>(400) = P(t->at<u32>(256));
        t->at<u32>(404) = P(v11);
        trans_matrix2(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(360)));
        make_effectdemo(505, 10, 50, 0, P(&t->at<u8>(360)));
      }
      else if ( v5 == 70 )
      {
        rot_trans_vect(P((gc<u8>(0x803B0C6C))), P(&t->at<u8>(44)), P(&t->at<u8>(216)));
        make_eparts( 688, t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 1.0f, P(&t->at<u8>(216)), P((s32*)1), nullptr, P(t));
        unit_matrix(P(&t->at<u8>(360)));
        v12 = t->at<u32>(220);
        t->at<u32>(360) = P(t->at<u32>(216));
        t->at<u32>(364) = P(v12);
        v13 = t->at<u32>(228);
        t->at<u32>(368) = P(t->at<u32>(224));
        t->at<u32>(372) = P(v13);
        v14 = t->at<u32>(236);
        t->at<u32>(376) = P(t->at<u32>(232));
        t->at<u32>(380) = P(v14);
        v15 = t->at<u32>(244);
        t->at<u32>(384) = P(t->at<u32>(240));
        t->at<u32>(388) = P(v15);
        v16 = t->at<u32>(252);
        t->at<u32>(392) = P(t->at<u32>(248));
        t->at<u32>(396) = P(v16);
        v17 = t->at<u32>(260);
        t->at<u32>(400) = P(t->at<u32>(256));
        t->at<u32>(404) = P(v17);
        trans_matrix2(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(360)));
        make_effectdemo(505, 10, 50, 0, P(&t->at<u8>(360)));
      }
    }
    v18 = name2id("D01");
    get_demo_chr(v18, P(&t->at<u8>(264)), P(&t->at<u8>(412)), P(&t->at<u8>(420)));
    v19 = t->at<u32>(412);
    v20 = mem<s16>(v19 + 8);
    if ( (u16)v20 )
    {
      if ( v20 == 1 )
      {
        v34 = mem<s16>(v19 + 12);
        switch ( v34 )
        {
          case 1:
            rot_trans_vect(P((gc<u8>(0x803B0CA8))), P(&t->at<u8>(44)), P(&t->at<u8>(264)));
            make_eparts( 794, t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 1.0f, P(&t->at<u8>(264)), P((s32*)1), nullptr, P(t));
            unit_matrix(P(&t->at<u8>(360)));
            v35 = t->at<u32>(268);
            t->at<u32>(360) = P(t->at<u32>(264));
            t->at<u32>(364) = P(v35);
            v36 = t->at<u32>(276);
            t->at<u32>(368) = P(t->at<u32>(272));
            t->at<u32>(372) = P(v36);
            v37 = t->at<u32>(284);
            t->at<u32>(376) = P(t->at<u32>(280));
            t->at<u32>(380) = P(v37);
            v38 = t->at<u32>(292);
            t->at<u32>(384) = P(t->at<u32>(288));
            t->at<u32>(388) = P(v38);
            v39 = t->at<u32>(300);
            t->at<u32>(392) = P(t->at<u32>(296));
            t->at<u32>(396) = P(v39);
            v40 = t->at<u32>(308);
            t->at<u32>(400) = P(t->at<u32>(304));
            t->at<u32>(404) = P(v40);
            trans_matrix2(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(360)));
            make_effectdemo(505, 10, 50, 0, P(&t->at<u8>(360)));
            break;
          case 7:
            rot_trans_vect(P((gc<u8>(0x803B0CB4))), P(&t->at<u8>(44)), P(&t->at<u8>(264)));
            make_eparts( 794, t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 1.0f, P(&t->at<u8>(264)), nullptr, nullptr, P(t));
            unit_matrix(P(&t->at<u8>(360)));
            v41 = t->at<u32>(268);
            t->at<u32>(360) = P(t->at<u32>(264));
            t->at<u32>(364) = P(v41);
            v42 = t->at<u32>(276);
            t->at<u32>(368) = P(t->at<u32>(272));
            t->at<u32>(372) = P(v42);
            v43 = t->at<u32>(284);
            t->at<u32>(376) = P(t->at<u32>(280));
            t->at<u32>(380) = P(v43);
            v44 = t->at<u32>(292);
            t->at<u32>(384) = P(t->at<u32>(288));
            t->at<u32>(388) = P(v44);
            v45 = t->at<u32>(300);
            t->at<u32>(392) = P(t->at<u32>(296));
            t->at<u32>(396) = P(v45);
            v46 = t->at<u32>(308);
            t->at<u32>(400) = P(t->at<u32>(304));
            t->at<u32>(404) = P(v46);
            trans_matrix2(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(360)));
            make_effectdemo(505, 10, 50, 0, P(&t->at<u8>(360)));
            break;
          case 67:
            rot_trans_vect(P((gc<u8>(0x803B0CC0))), P(&t->at<u8>(44)), P(&t->at<u8>(264)));
            make_eparts( 794, t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 1.0f, P(&t->at<u8>(264)), P((s32*)1), nullptr, P(t));
            unit_matrix(P(&t->at<u8>(360)));
            v47 = t->at<u32>(268);
            t->at<u32>(360) = P(t->at<u32>(264));
            t->at<u32>(364) = P(v47);
            v48 = t->at<u32>(276);
            t->at<u32>(368) = P(t->at<u32>(272));
            t->at<u32>(372) = P(v48);
            v49 = t->at<u32>(284);
            t->at<u32>(376) = P(t->at<u32>(280));
            t->at<u32>(380) = P(v49);
            v50 = t->at<u32>(292);
            t->at<u32>(384) = P(t->at<u32>(288));
            t->at<u32>(388) = P(v50);
            v51 = t->at<u32>(300);
            t->at<u32>(392) = P(t->at<u32>(296));
            t->at<u32>(396) = P(v51);
            v52 = t->at<u32>(308);
            t->at<u32>(400) = P(t->at<u32>(304));
            t->at<u32>(404) = P(v52);
            trans_matrix2(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(360)));
            make_effectdemo(505, 10, 50, 0, P(&t->at<u8>(360)));
            break;
        }
      }
    }
    else
    {
      v21 = mem<s16>(v19 + 12);
      if ( v21 == 12 )
      {
        rot_trans_vect(P((gc<u8>(0x803B0C78))), P(&t->at<u8>(44)), P(&t->at<u8>(264)));
        make_eparts( 794, t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 1.0f, P(&t->at<u8>(264)), nullptr, nullptr, P(t));
        unit_matrix(P(&t->at<u8>(360)));
        v22 = t->at<u32>(268);
        t->at<u32>(360) = P(t->at<u32>(264));
        t->at<u32>(364) = P(v22);
        v23 = t->at<u32>(276);
        t->at<u32>(368) = P(t->at<u32>(272));
        t->at<u32>(372) = P(v23);
        v24 = t->at<u32>(284);
        t->at<u32>(376) = P(t->at<u32>(280));
        t->at<u32>(380) = P(v24);
        v25 = t->at<u32>(292);
        t->at<u32>(384) = P(t->at<u32>(288));
        t->at<u32>(388) = P(v25);
        v26 = t->at<u32>(300);
        t->at<u32>(392) = P(t->at<u32>(296));
        t->at<u32>(396) = P(v26);
        v27 = t->at<u32>(308);
        t->at<u32>(400) = P(t->at<u32>(304));
        t->at<u32>(404) = P(v27);
        trans_matrix2(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(360)));
        make_effectdemo(505, 10, 50, 0, P(&t->at<u8>(360)));
      }
      else if ( v21 == 58 )
      {
        rot_trans_vect(P((gc<u8>(0x803B0C84))), P(&t->at<u8>(44)), P(&t->at<u8>(264)));
        make_eparts( 794, t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 1.0f, P(&t->at<u8>(264)), P((s32*)1), nullptr, P(t));
        unit_matrix(P(&t->at<u8>(360)));
        v28 = t->at<u32>(268);
        t->at<u32>(360) = P(t->at<u32>(264));
        t->at<u32>(364) = P(v28);
        v29 = t->at<u32>(276);
        t->at<u32>(368) = P(t->at<u32>(272));
        t->at<u32>(372) = P(v29);
        v30 = t->at<u32>(284);
        t->at<u32>(376) = P(t->at<u32>(280));
        t->at<u32>(380) = P(v30);
        v31 = t->at<u32>(292);
        t->at<u32>(384) = P(t->at<u32>(288));
        t->at<u32>(388) = P(v31);
        v32 = t->at<u32>(300);
        t->at<u32>(392) = P(t->at<u32>(296));
        t->at<u32>(396) = P(v32);
        v33 = t->at<u32>(308);
        t->at<u32>(400) = P(t->at<u32>(304));
        t->at<u32>(404) = P(v33);
        trans_matrix2(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(360)));
        make_effectdemo(505, 10, 50, 0, P(&t->at<u8>(360)));
      }
    }
    v53 = name2id("D04_1");
    get_demo_chr(v53, P(&t->at<u8>(312)), P(&t->at<u8>(416)), P(&t->at<u8>(420)));
    result = t->at<u32>(416);
    if ( mem<u16>(result + 8) == 1 )
    {
      v54 = mem<s16>(result + 12);
      if ( v54 == 61 || v54 == 162 )
      {
        rot_trans_vect(P((gc<u8>(0x803B0C90))), P(&t->at<u8>(44)), P(&t->at<u8>(312)));
        make_eparts( 799, t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 1.0f, P(&t->at<u8>(312)), nullptr, nullptr, P(t));
        unit_matrix(P(&t->at<u8>(360)));
        v55 = t->at<u32>(316);
        t->at<u32>(360) = P(t->at<u32>(312));
        t->at<u32>(364) = P(v55);
        v56 = t->at<u32>(324);
        t->at<u32>(368) = P(t->at<u32>(320));
        t->at<u32>(372) = P(v56);
        v57 = t->at<u32>(332);
        t->at<u32>(376) = P(t->at<u32>(328));
        t->at<u32>(380) = P(v57);
        v58 = t->at<u32>(340);
        t->at<u32>(384) = P(t->at<u32>(336));
        t->at<u32>(388) = P(v58);
        v59 = t->at<u32>(348);
        t->at<u32>(392) = P(t->at<u32>(344));
        t->at<u32>(396) = P(v59);
        v60 = t->at<u32>(356);
        t->at<u32>(400) = P(t->at<u32>(352));
        t->at<u32>(404) = P(v60);
        trans_matrix2(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(360)));
        make_effectdemo(505, 10, 80, 0, P(&t->at<u8>(360)));
      }
      else if ( v54 == 14 || v54 == 111 )
      {
        rot_trans_vect(P((gc<u8>(0x803B0C9C))), P(&t->at<u8>(44)), P(&t->at<u8>(312)));
        make_eparts( 799, t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 1.0f, P(&t->at<u8>(312)), P((s32*)1), nullptr, P(t));
        unit_matrix(P(&t->at<u8>(360)));
        v61 = t->at<u32>(316);
        t->at<u32>(360) = P(t->at<u32>(312));
        t->at<u32>(364) = P(v61);
        v62 = t->at<u32>(324);
        t->at<u32>(368) = P(t->at<u32>(320));
        t->at<u32>(372) = P(v62);
        v63 = t->at<u32>(332);
        t->at<u32>(376) = P(t->at<u32>(328));
        t->at<u32>(380) = P(v63);
        v64 = t->at<u32>(340);
        t->at<u32>(384) = P(t->at<u32>(336));
        t->at<u32>(388) = P(v64);
        v65 = t->at<u32>(348);
        t->at<u32>(392) = P(t->at<u32>(344));
        t->at<u32>(396) = P(v65);
        v66 = t->at<u32>(356);
        t->at<u32>(400) = P(t->at<u32>(352));
        t->at<u32>(404) = P(v66);
        trans_matrix2(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(360)));
        make_effectdemo(505, 10, 80, 0, P(&t->at<u8>(360)));
      }
    }
  }
  return;
}

// 801A846C effect494_move__FP7task_st
void effect494_move(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  if ( !g_pauseCount )
  {
    v2 = (s8)mem<u8>(a1 + 24);
    if ( v2 == 1 )
    {
      v3 = mem<u32>(a1 + 32);
      t->at<u32>(32) = P(v3 - 1);
      if ( !v3 )
      {
        t->at<u32>(32) = 23;
        if ( t->at<u16>(40) == 494 )
          t->at<f32>(44) = 3000.0f;
        else
          t->at<f32>(44) = -3000.0f;
        t->at<f32>(48) = -50.0f;
        v4 = (s8)t->at<u8>(25);
        if ( v4 == 1 )
        {
          v7 = (game_rand() % 600 + 2700) ^ 0x80000000;
          t->at<f32>(52) = (f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000);
          ++t->at<u8>(25);
        }
        else if ( v4 >= 1 )
        {
          if ( v4 < 3 )
          {
            t->at<f32>(52) = (f64)(s32)(-(game_rand() % 600 + 2700));
            t->at<u8>(25) = 0;
          }
        }
        else if ( v4 >= 0 )
        {
          v6 = (100 - game_rand() % 200) ^ 0x80000000;
          t->at<f32>(52) = (f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000);
          ++t->at<u8>(25);
        }
        if ( game_rand() % 3 )
          make_efc( 197, 0, 0, 0, P((s32)t), t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), t->at<f32>(56));
        else
          make_efc( 198, 0, 0, 0, P((s32)t), t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), t->at<f32>(56));
      }
    }
    else if ( v2 >= 1 )
    {
      if ( v2 == 10 )
        return kill_task(P(a1));
    }
    else if ( v2 >= 0 )
    {
      set_seq3(P((gc<u8>(0x803B0CD0))), P(a1 + 260));
      t->at<u32>(32) = 1;
      t->at<u32>(36) = 140;
      t->at<u8>(25) = 0;
      ++t->at<u8>(24);
    }
    a1 = P(t->at<u32>(36));
    t->at<u32>(36) = P(a1 - 1);
    if ( !a1 )
      t->at<u8>(24) = 10;
  }
  return;
}
