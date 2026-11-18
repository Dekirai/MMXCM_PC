// ef502.o, ef503.o, ef504.o, ef505.o, ef506.o, ef508.o, ef512.o, ef516.o, ef517.o, ef518.o, ef521.o, ef524.o, ef525.o, ef527.o, ef533.o, ef534.o, ef541.o, ef546.o: draft translation, see work/tools/dec2cpp.py.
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

// 80147100 effect502_move__FP7task_st
void effect502_move(task_st* t) {
    s32 result = 0;
    u64 v3 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      result = t->at<s16>(242);
      t->at<u16>(242) = P(result - 7);
    }
    else if ( !t->at<u8>(24) )
    {
      if ( get_efc_num(t->at<u16>(40)) > 1 )
        return kill_task(P(t));
      t->at<u16>(242) = 0;
      ++t->at<u8>(24);
    }
  }
  if ( t->at<u8>(24) )
  {
    unit_matrix(P(&t->at<u8>(88)));
    rot_y_matrix(t->at<u16>(242), P(&t->at<u8>(88)));
    v3 = name2id("S0702_2");
    return disp_mdl(P(&t->at<u8>(88)), v3, 1, 0, 0);
  }
  return;
}

// 801471E0 eparts1943_move__FP7task_st
void eparts1943_move(task_st* t) {
    s32 result = 0;
    f32* v4 = nullptr;
    f64 v5 = 0;
    f64 v6 = 0;
    s32 v7 = 0;

  v4 = P(t->at<u32>(200));
  result = (s32)&g_resetRequest;
  v5 = mem<f32>(v4);
  if ( G<s32>(0x804A391C) < 0 || G<s32>(0x804A3918) < 2 )
    goto LABEL_24;
  if ( !t->at<u8>(25) )
  {
    t->at<u32>(192) = P(set_efc_loop(0, 0x80000000));
    t->at<u16>(42) |= 2u;
    ++t->at<u8>(25);
  }
  v6 = 0.0f;
  if ( v5 > 0.0f )
  {
    t->at<u16>(210) = P((s32)(f32)ppc_fnmsubs(100.0f, (f32)v5, 100.0f));
    v7 = t->at<s16>(40);
    if ( v7 == 2495 )
    {
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 0.3f;
        t->at<u32>(480) = -1;
        t->at<u32>(476) = -924385281;
        t->at<u32>(472) = 2019885055;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 20;
      }
    }
    else
    {
      if ( v7 < 2495 )
      {
        if ( v7 >= 2493 )
        {
          if ( !t->at<u8>(24) )
          {
            t->at<f32>(488) = v6;
            t->at<f32>(484) = v6;
            t->at<f32>(480) = v6;
            t->at<f32>(476) = v6;
            t->at<f32>(472) = v6;
            t->at<f32>(468) = v6;
          }
          result = sp3d_type03_move(P(t), P((gc<u8>(0x803551D8))));
        }
        goto LABEL_24;
      }
      if ( v7 >= 2497 )
        goto LABEL_24;
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 0.8f;
        t->at<u32>(480) = 255;
        t->at<u32>(476) = 255;
        t->at<u32>(472) = -1768488961;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 20;
      }
    }
    result = sp3d_type01_move(P(t), P((gc<u8>(0x803551D8))));
    goto LABEL_24;
  }
  if ( v5 < 0.0f )
    kill_task(P(t));
LABEL_24:
  return;
}

// 801473B4 effect503_move__FP7task_st
void effect503_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x80354FB8))), P(&t->at<u8>(260)));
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

// 80147510 effect504_move__FP7task_st
void effect504_move(task_st* t) {
    alignas(8) u8 frame_[2520] = {};  // original stack layout
    f32 (&v11)[2] = *reinterpret_cast<f32 (*)[2]>(frame_ + 8);
    s32& v12 = *reinterpret_cast<s32*>(frame_ + 16);
    MATRIX (&v13)[52] = *reinterpret_cast<MATRIX (*)[52]>(frame_ + 20);
    f64& v14 = *reinterpret_cast<f64*>(frame_ + 72);
    s32& v16 = *reinterpret_cast<s32*>(frame_ + 84);
    f64& v17 = *reinterpret_cast<f64*>(frame_ + 88);
    f64& v18 = *reinterpret_cast<f64*>(frame_ + 96);
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    s32 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( get_efc_num(t->at<u16>(40)) <= 1 )
    {
      if ( !t->at<u8>(24) )
      {
        t->child_done = 1;
        t->at<u8>(28) = 0;
        ++t->at<u8>(24);
      }
      result = -858980352;
      if ( !(mem<s32>(gc<u8>(0x804A2060) + 4 * (0)) % 5u) )
      {
        v11[0] = mem<f32>(&G<s32>(0x804A40A8));
        v11[1] = 0.0f;
        v12 = G<s32>(0x804A40C8);
        unit_matrix(P(v13));
        v3 = rnd(60);
        v14 = (v3 << 16) ^ 0x80000000;
        v16 = (s32)(((f64)(s32)(((u32)(s64)(v14)) ^ 0x80000000)) / 360.0);
        rot_y_matrix(v16, P(v13));
        rot_vect(P((u8*)v11), P((u8*)v11), P(v13));
        v4 = game_rand();
        v5 = 0.0f;
        v17 = (v4 % 20 + 10) ^ 0x80000000;
        v6 = (f32)(1000.0f * (f32)((f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000)));
        t->at<f32>(44) = ppc_fmadds(v11[0], (f32)(1000.0f * (f32)((f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000))), G<f32>(0x804A4100));
        t->at<f32>(52) = ppc_fmadds(mem<f32>(&v12), (f32)v6, G<f32>(0x804A4108));
        t->at<f32>(48) = v5;
        v7 = game_rand();
        v8 = t->at<f32>(44);
        v9 = t->at<f32>(48);
        v10 = t->at<f32>(52);
        v18 = (v7 % 300) ^ 0x80000000;
        return make_eparts( 1310, v8, v9, v10, (f32)(2.0f + (f32)((f32)((f64)(s32)(((u32)(s64)(v18)) ^ 0x80000000)) / 100.0f)), nullptr, nullptr, P(&t->at<u8>(28)), P(t));
      }
    }
    else
    {
      return kill_task(P(t));
    }
  }
  return;
}

// 80147728 eparts077_move__FP7task_st
void eparts077_move(task_st* t) {
    u8* v8 = nullptr;
    f64 v10 = 0;
    u8* v11 = nullptr;
    f64 v12 = 0;
    s32 i = 0;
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
    s32 j = 0;
    f64 v32 = 0;
    u32 v33 = 0;
    f64 v40 = 0;
    f64 v41 = 0;
    s32 v42 = 0;

  v8 = P(&t->at<u8>(24));
  if ( t->at<u8>(24) == 1 )
  {
    do_seq2(P(&t->at<u8>(220)));
    if ( at<u16>(v8, 202) )
    {
      kill_task(P(t));
      goto LABEL_15;
    }
    v15 = 0;
    v17 = 100.0f;
    v18 = P((f32*)v8);
    v19 = 360.0;
    v20 = 0;
    v21 = 0.5f;
    do
    {
      v41 = at<s16>(v8, 208) ^ 0x80000000;
      v42 = (s32)(((f64)(s32)(((at<s16>(v8, 192) + v20) << 16))) / v19);
      v22 = (f32)(at<f32>(v8, 32) * (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v41)) ^ 0x80000000)) / (f32)v17) * mem<f32>(v18 + (64))));
      v23 = get_cos(v42);
      mem<f32>(v18 + (61)) = ppc_fmadds((f32)((f32)((f64)(s32)(at<s16>(v8, 210))) * (f32)v22), (f32)v23, at<f32>(v8, 20));
      mem<f32>(v18 + (62)) = ppc_fnmsubs((f32)((f32)v17 * (f32)v22), (f32)v21, at<f32>(v8, 24));
      v24 = get_sin(v42);
      ++v15;
      v20 += 180;
      mem<f32>(v18 + (63)) = ppc_fmadds((f32)((f32)((f64)(s32)(at<s16>(v8, 210))) * (f32)v22), (f32)v24, at<f32>(v8, 28));
      v18 += 5;
    }
    while ( v15 < 2 );
  }
  else if ( !t->at<u8>(24) )
  {
    set_seq2(P((gc<u8>(0x80355248))), P(&t->at<u8>(220)));
    v10 = 360.0;
    v11 = P(v8);
    v12 = 1.0f;
    for ( i = 0; i < 2; ++i )
    {
      v40 = ((game_rand() % 360) << 16) ^ 0x80000000;
      at<u16>(v11, 262) = P((s32)(((f64)(s32)(((u32)(s64)(v40)) ^ 0x80000000)) / v10));
      at<f32>(v11, 256) = v12;
      v11 += 20;
      at<u16>(v8, 192) = P((s16)game_rand() % 360);
    }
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
  for ( j = 0; j < 2; ++j )
  {
    v32 = (f32)(at<f32>(v8, 32) * (f32)((f32)((f32)((f64)(s32)(at<s16>(v8, 208))) / (f32)v28) * at<f32>(v29, 256)));
    v33 = set_rgba(mem<s32>(gc<u8>(0x8037C430) + 4 * (v30)), at<u16>(v8, 216));
    disp_sprite3d2( at<f32>(v29, 244), at<f32>(v29, 248), at<f32>(v29, 252), 0, at<u16>(v29, 262), 42, 0, v32, v32, v33);
    v29 += 20;
  }
LABEL_15:
  return;
}

// 80147A68 effect505_move__FP7task_st
void effect505_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x80355228))), P(&t->at<u8>(260)));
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
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        v5 = t->at<s16>(278) ^ 0x80000000;
        v3 = t->at<s16>(272) ^ 0x80000000;
        v4 = t->at<s16>(274) ^ 0x80000000;
        make_eparts( result, (f32)((f32)((f64)(s32)(((u32)(s64)(v3)) ^ 0x80000000)) + t->at<f32>(44)), (f32)((f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)) + t->at<f32>(48)), (f32)((f32)((f64)(s32)(t->at<s16>(276))) + t->at<f32>(52)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(136)), nullptr, P(&t->at<u8>(332)), P(t));
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    return kill_task(P(t));
  }
  return;
}

// 80147C18 eparts1947_move__FP7task_st
void eparts1947_move(task_st* t) {
    s32 v1 = 0;

  v1 = t->at<s16>(40);
  if ( v1 < 2503 && v1 >= 2497 )
    { mdl_type03_move(P(t), P((gc<u8>(0x80355718)))); return; }
  return;
}

// 80147C58 effect506_move__FP7task_st
void effect506_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;

  result = t->at<u32>(200);
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      if ( result && (s16)get_efc_setpos_no(mem<u16>(result + 184)) == 123 )
      {
        v3 = t->at<s16>(40);
        if ( v3 == 506 )
        {
          set_seq3(P((gc<u8>(0x80355358))), P(&t->at<u8>(260)));
        }
        else if ( v3 == 507 )
        {
          set_seq3(P((gc<u8>(0x803553B8))), P(&t->at<u8>(260)));
        }
        ++t->at<u8>(24);
      }
      else
      {
        v4 = t->at<s16>(40);
        if ( v4 == 506 )
        {
          set_seq3(P((gc<u8>(0x80355298))), P(&t->at<u8>(260)));
        }
        else if ( v4 == 507 )
        {
          set_seq3(P((gc<u8>(0x803552F8))), P(&t->at<u8>(260)));
        }
        ++t->at<u8>(24);
      }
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

// 80147E28 effect508_move__FP7task_st
void effect508_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    u32* v4 = nullptr;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;

  v3 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x80355790))), P(&t->at<u8>(260)));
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
          rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(mem<u32>(v3 + 12)));
          v9 = t->at<s16>(278) ^ 0x80000000;
          make_eparts( 579, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P(t->at<u32>(200)), P(t));
          v10 = t->at<s16>(278) ^ 0x80000000;
          make_eparts( 580, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), nullptr, nullptr, nullptr, P(t));
          v11 = t->at<s16>(278) ^ 0x80000000;
          make_eparts( 597, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v11)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, nullptr, P(t));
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

// 80148060 eparts1953_move__FP7task_st
void eparts1953_move(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    u64 v5 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  if ( !mem<u8>(a1 + 25) )
  {
    mem<u32>(a1 + 192) = P(set_efc_loop(0, 0x80000000));
    v2 = t->at<s16>(40);
    if ( v2 != 2507 )
    {
      if ( get_efc_num(v2) > 1 )
        return kill_task(P(t));
      t->at<u16>(42) |= 2u;
      unit_matrix(P(&t->at<u8>(136)));
    }
    ++t->at<u8>(25);
  }
  if ( t->at<u16>(40) == 2507 )
  {
    a1 = P(t->at<u32>(196));
    v3 = mem<u32>(a1);
    if ( mem<u32>(a1) == 1 )
    {
      t->at<u16>(210) = 0;
    }
    else if ( mem<s32>(a1) >= 1 )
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
  if ( v4 == 2503 )
  {
    v5 = name2id("S_DEKI00");
    disp_mdl(P(&t->at<u8>(136)), v5, 0, 0, 0);
    { mdl_type03_move(P(t), P((gc<u8>(0x80355E30)))); return; }
  }
  if ( v4 >= 2503 && v4 < 2508 )
    { mdl_type03_move(P(t), P((gc<u8>(0x80355E30)))); return; }
  return;
}

// 80148190 effect512_move__FP7task_st
void effect512_move(task_st* t) {
    alignas(8) u8 frame_[2696] = {};  // original stack layout
    MATRIX (&v12)[56] = *reinterpret_cast<MATRIX (*)[56]>(frame_ + 8);
    u8* v2 = nullptr;
    s32 v3 = 0;
    u64 v5 = 0;
    u64 v6 = 0;
    u64 v7 = 0;
    s32 i = 0;
    u8* v9 = nullptr;
    s16* v10 = nullptr;
    s32 j = 0;

  v2 = P(&t->at<u8>(24));
  v3 = t->at<u8>(24);
  if ( v3 )
  {
    if ( v3 == 10 )
      return kill_task(P(t));
  }
  else if ( get_efc_num(t->at<u16>(40)) > 1 )
  {
    return kill_task(P(t));
  }
  at<u32>(v2, 328) = 0;
  v5 = name2id("d1b");
  get_demo_chr(v5, P(v2 + 64), P((u32*)v2 + 82), P((int **)v2 + 53));
  if ( at<u32>(v2, 328) )
  {
    if ( mem<u32>(mem<u32>(reinterpret_cast<u8*>(v2) + 212)) )
      at<u32>(v2, 204) = 1;
    else
      at<u32>(v2, 204) = 0;
    if ( !*v2 )
    {
      v6 = name2id("D_MMMD00");
      get_demo_chr(v6, P(v12), P((u32*)v2 + 83), P((int **)v2 + 52));
      v7 = name2id("D_MMMD01");
      get_demo_chr(v7, P(v12), P((u32*)v2 + 84), P((int **)v2 + 52));
      mem<u16>(at<u32>(v2, 332) + 8) = 0;
      mem<u16>(at<u32>(v2, 332) + 12) = 0;
      mem<u16>(at<u32>(v2, 332) + 14) = 1;
      set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v2) + 332)));
      mem<u16>(at<u32>(v2, 336) + 8) = 0;
      mem<u16>(at<u32>(v2, 336) + 12) = 0;
      mem<u16>(at<u32>(v2, 336) + 14) = 1;
      set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v2) + 336)));
      for ( i = 0; i < 4; ++i )
        make_eparts( i + 2503, 0.0f, 0.0f, 0.0f, 1.0f, nullptr, P((s32*)v2 + 51), nullptr, P(t));
      make_eparts( 2507, 0.0f, 0.0f, 0.0f, 1.0f, P(v2 + 232), P((s32*)v2 + 51), nullptr, P(t));
      make_eparts( 2507, 0.0f, 0.0f, 0.0f, 1.0f, P(v2 + 280), P((s32*)v2 + 51), nullptr, P(t));
      ++*v2;
    }
    v9 = P(v2);
    v10 = P((s16*)(gc<u8>(0x80355E94)));
    for ( j = 0; j < 2; ++j )
    {
      at<u32>(v2, 220) = P(mem<s16>(v10));
      at<u32>(v2, 224) = P(mem<s16>(v10 + (1)));
      at<u32>(v2, 228) = P(mem<s16>(v10 + (2)));
      mul_matrix( P(v2 + 64), P((u8*)(at<u32>(v2, 328) + 48 * at<u32>(v2, 220) + 792)), P(v2 + 112));
      mul_matrix( P(v2 + 112), P((u8*)(mem<u32>(&v2[4 * at<u32>(v2, 224) + 332]) + 48 * at<u32>(v2, 228) + 792)), P(v9 + 232));
      v9 += 48;
      v10 += 10;
    }
  }
  else
  {
    at<u32>(v2, 204) = 2;
    *v2 = 10;
    return;
  }
  return;
}

// 8014842C eparts1963_move__FP7task_st
void eparts1963_move(task_st* t) {
    alignas(8) u8 frame_[32] = {};  // original stack layout
    f32 (&v10)[5] = *reinterpret_cast<f32 (*)[5]>(frame_ + 8);
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  if ( !g_pauseCount )
  {
    if ( mem<u8>(a1 + 24) == 1 )
    {
      v2 = mem<u32>(a1 + 32);
      mem<u32>(a1 + 32) = P(v2 - 1);
      if ( !v2 )
        return kill_task(P(a1));
      mem<f32>(a1 + 224) = mem<f32>(a1 + 224) + mem<f32>(a1 + 236);
    }
    else if ( !mem<u8>(a1 + 24) )
    {
      mem<f32>(a1 + 236) = -160.0f;
      mem<u32>(a1 + 32) = 180;
      a1 = P((u32)mem<u8>(a1 + 24));
      t->at<u8>(24) = P((u8)a1 + 1);
    }
  }
  if ( t->at<u8>(24) )
  {
    rot_trans_vect(P(&t->at<u8>(216)), P((u8*)v10), P(&t->at<u8>(136)));
    v3 = t->at<u32>(140);
    t->at<u32>(88) = P(t->at<u32>(136));
    t->at<u32>(92) = P(v3);
    v4 = t->at<u32>(148);
    t->at<u32>(96) = P(t->at<u32>(144));
    t->at<u32>(100) = P(v4);
    v5 = t->at<u32>(156);
    t->at<u32>(104) = P(t->at<u32>(152));
    t->at<u32>(108) = P(v5);
    v6 = t->at<u32>(164);
    t->at<u32>(112) = P(t->at<u32>(160));
    t->at<u32>(116) = P(v6);
    v7 = t->at<u32>(172);
    t->at<u32>(120) = P(t->at<u32>(168));
    t->at<u32>(124) = P(v7);
    v8 = t->at<u32>(180);
    t->at<u32>(128) = P(t->at<u32>(176));
    t->at<u32>(132) = P(v8);
    trans_matrix2(v10[0], v10[1], v10[2], P(&t->at<u8>(88)));
    { disp_mdl2_custom2(P(&t->at<u8>(88)), 918, 0, 0xFFFFFFFF, 4, 0.0f, 0.0f, 0); return; }
  }
  return;
}

// 80148588 eparts1958_move__FP7task_st
void eparts1958_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    f64 v4 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(25) == 1 )
    {
      if ( t->at<u16>(40) == 2508 )
      {
        result = t->at<u32>(32);
        t->at<u32>(32) = P(result - 1);
        if ( !result )
          make_eparts( 2513, 0.0f, 0.0f, 0.0f, t->at<f32>(56), P(&t->at<u8>(136)), nullptr, nullptr, P(t));
      }
    }
    else if ( !t->at<u8>(25) )
    {
      t->at<u16>(42) |= 2u;
      t->at<u32>(32) = 515;
      ++t->at<u8>(25);
    }
  }
  v3 = t->at<s16>(40);
  if ( v3 == 2510 )
    goto LABEL_17;
  if ( v3 >= 2510 )
  {
    if ( v3 != 2512 )
    {
      if ( v3 >= 2512 )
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
      { sp3d_type01_move(P(t), P((gc<u8>(0x80356270)))); return; }
    }
LABEL_17:
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 1.0f;
      t->at<u32>(480) = 842203135;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x80356270)))); return; }
  }
  if ( v3 == 2508 )
    { mdl_type03_move(P(t), P((gc<u8>(0x80356270)))); return; }
  if ( v3 >= 2508 )
  {
    if ( !t->at<u8>(24) )
    {
      v4 = 0.0f;
      t->at<f32>(488) = 0.0f;
      t->at<f32>(484) = v4;
      t->at<f32>(480) = v4;
      t->at<f32>(476) = v4;
      t->at<f32>(472) = v4;
      t->at<f32>(468) = v4;
    }
    { sp3d_type03_move(P(t), P((gc<u8>(0x80356270)))); return; }
  }
  return;
}

// 80148760 effect516_move__FP7task_st
void effect516_move(task_st* t) {
    alignas(8) u8 frame_[48] = {};  // original stack layout
    f32 (&v14)[4] = *reinterpret_cast<f32 (*)[4]>(frame_ + 8);
    s32 v2 = 0;
    s32 v3 = 0;
    f64 v4 = 0;
    s32 v5 = 0;
    u8* v6 = nullptr;
    s32 v7 = 0;
    s16* v8 = nullptr;
    s32 v9 = 0;
    s32 i = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = mem<u32>(a1 + 200);
  if ( !g_pauseCount )
  {
    v3 = (s8)mem<u8>(a1 + 24);
    if ( v3 == 2 )
    {
      if ( mem<s32>(a1 + 36) > 515 )
      {
        mem<u32>(a1 + 188) = 3;
        ++mem<u8>(a1 + 24);
      }
    }
    else if ( v3 >= 2 )
    {
      if ( v3 < 4 && mem<s32>(a1 + 36) > 575 )
        return kill_task(P(a1));
    }
    else if ( mem<u8>(a1 + 24) )
    {
      if ( v3 >= 0 )
      {
        v5 = mem<u32>(a1 + 32);
        t->at<u32>(32) = P(v5 - 1);
        if ( !v5 )
        {
          v6 = P((u8*)(gc<u8>(0x803562D4)));
          v7 = 0;
          v8 = P((s16*)(gc<u8>(0x8035631C)));
          do
          {
            v9 = 4;
            if ( v7 < 3 )
              v9 = 12;
            mul_matrix( P(t->at<u32>(184)), P((u8*)(mem<u32>(v2 + 48) + 48 * v9 + 3864)), P(&t->at<u8>(88)));
            rot_trans_vect(P(v6), P(&t->at<u8>(216)), P(&t->at<u8>(88)));
            unit_matrix(P(&t->at<u8>(136)));
            trans_matrix(t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), P(&t->at<u8>(136)));
            unit_matrix(P(&t->at<u8>(88)));
            rot_x_matrix(-1820, P(&t->at<u8>(88)));
            rot_y_matrix(mem<s16>(v8), P(&t->at<u8>(88)));
            mul_matrix(P(&t->at<u8>(136)), P(&t->at<u8>(88)), P(&t->at<u8>(136)));
            for ( i = 0; i < 5; ++i )
              make_eparts( i + 2508, 0.0f, 0.0f, 0.0f, t->at<f32>(56), P(&t->at<u8>(136)), nullptr, P(t->at<u32>(200)), P(t));
            ++v7;
            ++v8;
            v6 += 12;
          }
          while ( v7 < 6 );
          ++t->at<u8>(24);
        }
      }
    }
    else
    {
      v4 = 100.0f;
      mem<u32>(a1 + 188) = 1;
      make_eparts( 1948, v4, -1600.0f, -750.0f, mem<f32>(a1 + 56), P(mem<u32>(a1 + 184)), P((s32*)a1 + 47), P(mem<u32>(a1 + 200)), P(a1));
      make_eparts( 1949, 100.0f, -1600.0f, -750.0f, t->at<f32>(56), P(t->at<u32>(184)), P(&t->at<u8>(188)), P(t->at<u32>(200)), P(t));
      make_eparts( 1952, 0.0f, -1600.0f, -750.0f, t->at<f32>(56), P(t->at<u32>(184)), P(&t->at<u8>(188)), P(t->at<u32>(200)), P(t));
      t->at<u32>(32) = 60;
      t->at<u32>(36) = 0;
      t->at<u32>(332) = 1;
      ++t->at<u8>(24);
    }
    v11 = t->at<u32>(36);
    if ( v11 >= 30 && v11 <= 515 )
    {
      v12 = t->at<u32>(332);
      t->at<u32>(332) = P(v12 - 1);
      if ( v12 <= 0 )
      {
        t->at<u32>(332) = P(game_rand() % 15 + 5);
        unit_matrix(P(&t->at<u8>(136)));
        trans_matrix(0.0f, -1600.0f, -750.0f, P(&t->at<u8>(136)));
        mul_matrix(P(t->at<u32>(184)), P(&t->at<u8>(136)), P(&t->at<u8>(136)));
        unit_vector3d(P((u8*)v14));
        rot_trans_vect(P((u8*)v14), P((u8*)v14), P(&t->at<u8>(136)));
        make_particle( 2581, v14[0], v14[1], v14[2], 1.0f, P(&t->at<u8>(136)), nullptr, nullptr, P(t));
      }
    }
    a1 = P(t->at<u32>(36));
    t->at<u32>(36) = P(a1 + 1);
  }
  return;
}

// 80148A90 effect517_move__FP7task_st
void effect517_move(task_st* t) {
    alignas(8) u8 frame_[32] = {};  // original stack layout
    f32 (&v25)[4] = *reinterpret_cast<f32 (*)[4]>(frame_ + 8);
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    u64 v5 = 0;
    f64 v6 = 0;
    s32 v7 = 0;
    s16 v8 = 0;
    s32 v9 = 0;
    f64 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    u32* v13 = nullptr;
    s32 v14 = 0;
    f64 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;
    u64 v22 = 0;
    u64 v23 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = mem<u32>(a1 + 200);
  v3 = (s8)mem<u8>(a1 + 24);
  if ( v3 == 2 )
  {
    if ( mem<u16>(mem<u32>(a1 + 216) + 12) != 45 )
      goto LABEL_40;
    v11 = mem<s16>(a1 + 40);
    if ( v11 != 539 )
    {
      if ( v11 >= 539 )
      {
        if ( v11 >= 541 )
          goto LABEL_40;
      }
      else if ( v11 != 517 )
      {
LABEL_40:
        v12 = mem<s16>(t->at<u32>(216) + 12);
        if ( v12 > 16 && v12 <= 47 )
        {
          t->at<f32>(44) = t->at<f32>(44) + t->at<f32>(224);
          t->at<f32>(52) = t->at<f32>(52) + t->at<f32>(232);
          ++t->at<u32>(32);
        }
        if ( t->at<s32>(32) > 240 )
        {
          t->at<u32>(236) = 0;
          ++t->at<u8>(24);
        }
        goto LABEL_30;
      }
      Se_On(0, 430, 0);
      goto LABEL_40;
    }
    Se_On(0, 431, 0);
    goto LABEL_40;
  }
  if ( v3 >= 2 )
  {
    if ( v3 == 4 )
    {
      v13 = P(mem<u32>(a1 + 216));
      mem<u32>(v13 + (1)) = 0;
      mem<u32>(v13) = 0;
      return kill_task(P(a1));
    }
    if ( v3 < 4 )
    {
      make_efc(4, 0, 0, 0, P(a1), mem<f32>(a1 + 44), mem<f32>(a1 + 48), mem<f32>(a1 + 52), 1.0f);
      Se_On(0, 30, 0);
      ++t->at<u8>(24);
    }
    goto LABEL_47;
  }
  if ( !mem<u8>(a1 + 24) )
  {
    v4 = mem<s16>(v2 + 184);
    if ( v4 == 106 )
    {
      mem<u32>(a1 + 220) = P("e5a");
    }
    else if ( v4 == 35 )
    {
      mem<u32>(a1 + 220) = P("e13");
    }
    v5 = name2id(P(mem<u32>(a1 + 220)));
    t->at<u32>(216) = P(alloc_chr_info(v5));
    mem<u16>(t->at<u32>(216) + 8) = 14;
    mem<u16>(t->at<u32>(216) + 12) = 0;
    mem<u16>(t->at<u32>(216) + 14) = 1;
    set_chr_anim(P(t->at<u32>(216)));
    t->at<u32>(236) = 1;
    rot_trans_vect(P((gc<u8>(0x80356328))), P(&t->at<u8>(44)), P(&t->at<u8>(136)));
    rot_trans_vect(P((gc<u8>(0x80356334))), P((u8*)v25), P(&t->at<u8>(136)));
    v6 = 0.03125f;
    t->at<f32>(224) = (f32)(v25[0] - t->at<f32>(44)) * 0.03125f;
    t->at<f32>(228) = (f32)(v25[1] - t->at<f32>(48)) * (f32)v6;
    t->at<f32>(232) = (f32)(v25[2] - t->at<f32>(52)) * (f32)v6;
    t->at<u32>(244) = P(mem<u32>(t->at<u32>(196)));
    t->at<u32>(248) = P(b_get_color(P(t->at<u32>(244)), 0x707070FFu));
    t->at<u16>(240) = 0;
    t->at<u32>(32) = 0;
    ++t->at<u8>(24);
    goto LABEL_47;
  }
  if ( v3 >= 0 )
  {
    if ( mem<u16>(mem<u32>(a1 + 216) + 12) == 45 )
    {
      v7 = mem<s16>(a1 + 40);
      if ( v7 == 539 )
      {
        Se_On(0, 431, 0);
        goto LABEL_23;
      }
      if ( v7 < 539 )
      {
        if ( v7 != 517 )
          goto LABEL_23;
        goto LABEL_20;
      }
      if ( v7 < 541 )
LABEL_20:
        Se_On(0, 430, 0);
    }
LABEL_23:
    v8 = t->at<u16>(240) + 10;
    t->at<u16>(240) = P(v8);
    if ( v8 > 255 )
      t->at<u16>(240) = 255;
    v9 = mem<s16>(t->at<u32>(216) + 12);
    if ( v9 > 16 && v9 <= 47 )
    {
      t->at<f32>(44) = t->at<f32>(44) + t->at<f32>(224);
      t->at<f32>(48) = t->at<f32>(48) + t->at<f32>(228);
      t->at<f32>(52) = t->at<f32>(52) + t->at<f32>(232);
      ++t->at<u32>(32);
    }
    if ( t->at<s32>(32) >= 32 )
    {
      rot_trans_vect(P((gc<u8>(0x80356334))), P(&t->at<u8>(44)), P(&t->at<u8>(136)));
      v10 = 240.0f;
      t->at<f32>(224) = (f32)(mem<f32>(v2) - t->at<f32>(44)) / 240.0f;
      t->at<f32>(232) = (f32)(mem<f32>(v2 + 8) - t->at<f32>(52)) / (f32)v10;
      t->at<u32>(32) = 0;
      ++t->at<u8>(24);
    }
LABEL_30:
    do_chr_anim(P(t->at<u32>(216)));
  }
LABEL_47:
  if ( t->at<u32>(236) )
  {
    v14 = t->at<u32>(140);
    v15 = 0.2f;
    t->at<u32>(88) = P(t->at<u32>(136));
    t->at<u32>(92) = P(v14);
    v16 = t->at<u32>(148);
    t->at<u32>(96) = P(t->at<u32>(144));
    t->at<u32>(100) = P(v16);
    v17 = t->at<u32>(156);
    t->at<u32>(104) = P(t->at<u32>(152));
    t->at<u32>(108) = P(v17);
    v18 = t->at<u32>(164);
    t->at<u32>(112) = P(t->at<u32>(160));
    t->at<u32>(116) = P(v18);
    v19 = t->at<u32>(172);
    t->at<u32>(120) = P(t->at<u32>(168));
    t->at<u32>(124) = P(v19);
    v20 = t->at<u32>(180);
    t->at<u32>(128) = P(t->at<u32>(176));
    t->at<u32>(132) = P(v20);
    scale_matrix(v15, v15, v15, P(&t->at<u8>(88)));
    trans_matrix2(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
    v21 = t->at<s16>(240);
    v22 = name2id(P(t->at<u32>(220)));
    if ( v21 == 255 )
    {
      disp_eob( P(&t->at<u8>(88)), P((u8*)(t->at<u32>(216) + 3864)), v22, P(t->at<u32>(244)), 17, 13);
      v23 = name2id("e13_kag0");
      return disp_eob( P(&t->at<u8>(88)), P((u8*)(t->at<u32>(216) + 3864)), v23, P(t->at<u32>(248)), 17, -1);
    }
    else
    {
      return disp_eob( P(&t->at<u8>(88)), P((u8*)(t->at<u32>(216) + 3864)), v22, v21 | (u16)((u8)byte2(t->at<u32>(244)) << 8) | t->at<u32>(244) & 0xFFFF0000, 18, 13);
    }
  }
  return;
}

// 80148FE0 eparts1964_move__FP7task_st
void eparts1964_move(task_st* t) {
    s16 v2 = 0;
    s32 v3 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  if ( !g_pauseCount )
  {
    if ( mem<u8>(a1 + 25) == 1 )
    {
      v2 = mem<u16>(a1 + 204);
      mem<u16>(a1 + 204) = P(v2 - 1);
      if ( !v2 )
        return kill_task(P(a1));
    }
    else if ( !mem<u8>(a1 + 25) )
    {
      mem<u32>(a1 + 192) = P(set_efc_loop(60, 0x80000000));
      t->at<u16>(204) = P(mem<u16>(t->at<u32>(200)));
      ++t->at<u8>(25);
    }
  }
  v3 = t->at<s16>(40);
  if ( v3 == 2515 )
  {
    if ( !t->at<u8>(24) )
      t->at<f32>(76) = 0.01f;
    { mdl_type00_move(P(t), P((gc<u8>(0x80356410)))); return; }
  }
  if ( v3 == 2514 )
  {
    if ( !t->at<u8>(24) )
      t->at<f32>(76) = 0.02f;
    { mdl_type00_move(P(t), P((gc<u8>(0x80356410)))); return; }
  }
  return;
}

// 801490EC effect518_move__FP7task_st
void effect518_move(task_st* t) {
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
      set_seq3(P((gc<u8>(0x80356340))), P(&t->at<u8>(260)));
      unit_matrix(P(&t->at<u8>(88)));
      v3 = (t->at<s16>(206) << 16) ^ 0x80000000;
      rot_y_matrix((s32)(((f64)(s32)(((u32)(s64)(v3)) ^ 0x80000000)) / 360.0), P(&t->at<u8>(88)));
      mul_matrix(P(&t->at<u8>(136)), P(&t->at<u8>(88)), P(&t->at<u8>(136)));
      if ( !t->at<u16>(204) )
        t->at<u16>(204) = 1;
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
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(136)), nullptr, P(&t->at<u8>(204)), P(t));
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

// 80149298 eparts288_move__FP7task_st
void eparts288_move(task_st* t) {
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

  v3 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      v11 = ((4 * t->at<u32>(32) % 360) << 16) ^ 0x80000000;
      v4 = get_sin((s32)(((f64)(s32)(((u32)(s64)(v11)) ^ 0x80000000)) / 360.0));
      v6 = 360.0;
      t->at<u8>(221) = P((s32)(f32)(10.0f * (f32)v4));
      v12 = ((4 * t->at<u32>(32) % 360) << 16) ^ 0x80000000;
      v7 = get_cos((s32)(((f64)(s32)(((u32)(s64)(v12)) ^ 0x80000000)) / v6));
      t->at<u8>(222) = P((s32)(f32)(10.0f * (f32)v7));
      t->at<u16>(248) = P(4 * t->at<u32>(32));
      result = t->at<u32>(32);
      t->at<u32>(32) = P(result - 1);
      if ( !result )
        return kill_task(P(t));
    }
    else if ( !t->at<u8>(24) )
    {
      t->at<u32>(216) = P(mem<u32>(v3 + 192));
      t->at<u8>(220) = 1;
      t->at<u8>(221) = 16;
      t->at<u8>(222) = 16;
      t->at<u8>(223) = -1;
      t->at<u16>(248) = 128;
      t->at<u32>(32) = 60;
      ++t->at<u8>(24);
    }
  }
  if ( t->at<u8>(24) )
  {
    v8 = t->at<s16>(248);
    v9 = -v8;
    if ( (v8 & 0x8000u) == 0 )
      v9 = set_loword(v9, t->at<u16>(248));
    v10 = name2id("C_ONSA03");
    return disp_eob_extra( P(&t->at<u8>(136)), P((u8*)(t->at<u32>(216) + 3864)), v10, v9 | 0xFFFFFF00, 18, 12, P(&t->at<u8>(220)));
  }
  return;
}

// 801494C0 eparts287_move__FP7task_st
void eparts287_move(task_st* t) {
    u8* v2 = nullptr;
    f32* v3 = nullptr;
    s32 v4 = 0;
    f64 v5 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 result = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    u64 v17 = 0;
    f64 v18 = 0;
    f64 v19 = 0;

  v2 = P(&t->at<u8>(24));
  v3 = P(t->at<u32>(200));
  if ( !g_pauseCount )
  {
    v4 = (s8)*v2;
    if ( v4 == 1 )
    {
      v7 = 360.0;
      t->at<f32>(224) = t->at<f32>(224) + t->at<f32>(236);
      t->at<f32>(232) = t->at<f32>(232) + t->at<f32>(244);
      v18 = ((4 * t->at<u32>(32) % 360) << 16) ^ 0x80000000;
      v8 = get_sin((s32)(((f64)(s32)(((u32)(s64)(v18)) ^ 0x80000000)) / v7));
      v10 = 360.0;
      v2[197] = (s32)(f32)(10.0f * (f32)v8);
      v19 = ((4 * at<u32>(v2, 8) % 360) << 16) ^ 0x80000000;
      v11 = get_cos((s32)(((f64)(s32)(((u32)(s64)(v19)) ^ 0x80000000)) / v10));
      v2[198] = (s32)(f32)(10.0f * (f32)v11);
      v12 = at<u32>(v2, 8);
      at<u32>(v2, 8) = P(v12 - 1);
      if ( v12 )
      {
        if ( !(at<u32>(v2, 8) % 6) )
          make_eparts( 838, 0.0f, 0.0f, 0.0f, 1.0f, P(v2 + 64), nullptr, P(v2), P(t));
      }
      else
      {
        at<u32>(v2, 8) = 60;
        ++*v2;
      }
    }
    else if ( v4 >= 1 )
    {
      if ( v4 < 3 )
      {
        v13 = t->at<u32>(32);
        t->at<u32>(32) = P(v13 - 1);
        if ( !v13 )
          return kill_task(P(t));
      }
    }
    else if ( v4 >= 0 )
    {
      t->at<u32>(216) = P(t->at<u32>(196));
      rot_trans_vect(P(&t->at<u8>(224)), P(&t->at<u8>(224)), P(t->at<u32>(184)));
      v5 = 75.0f;
      at<f32>(v2, 212) = (f32)(mem<f32>(v3) - at<f32>(v2, 200)) / 75.0f;
      at<f32>(v2, 220) = (f32)(mem<f32>(v3 + (2)) - at<f32>(v2, 208)) / (f32)v5;
      at<u16>(v2, 226) = P(get_atan2((f32)(mem<f32>(v3) - at<f32>(v2, 200)), (f32)(mem<f32>(v3 + (2)) - at<f32>(v2, 208))));
      at<u16>(v2, 226) += 0x8000;
      v2[196] = 1;
      v2[197] = 13;
      v2[198] = 13;
      v2[199] = -1;
      at<u16>(v2, 224) = 120;
      at<u32>(v2, 8) = 75;
      ++*v2;
    }
  }
  result = *v2;
  if ( (u8)result && (s8)result != 2 )
  {
    unit_matrix(P(v2 + 64));
    rot_y_matrix(at<u16>(v2, 226), P(v2 + 64));
    trans_matrix2(at<f32>(v2, 200), -1000.0f, at<f32>(v2, 208), P(v2 + 64));
    v15 = at<s16>(v2, 224);
    v16 = -v15;
    if ( (v15 & 0x8000u) == 0 )
      v16 = set_loword(v16, at<u16>(v2, 224));
    v17 = name2id("C_ONSA03");
    return disp_eob_extra( P(v2 + 64), P((u8*)(at<u32>(v2, 192) + 3864)), v17, v16 | 0xFFFFFF00, 18, 12, P(v2 + 196));
  }
  return;
}

// 8014982C effect521_move__FP7task_st
void effect521_move(task_st* t) {
    u64 v2 = 0;
    s32 v3 = 0;
    u32* v4 = nullptr;
    u32 a1 = reinterpret_cast<u32>(t);
  if ( !g_pauseCount )
  {
    if ( mem<u8>(a1 + 24) == 1 )
    {
      v3 = mem<u32>(a1 + 32);
      mem<u32>(a1 + 32) = P(v3 - 1);
      if ( !v3 )
      {
        v4 = P(mem<u32>(a1 + 492));
        mem<u32>(v4 + (1)) = 0;
        mem<u32>(v4) = 0;
        return kill_task(P(a1));
      }
    }
    else if ( !mem<u8>(a1 + 24) )
    {
      v2 = name2id("C_ONSA03");
      t->at<u32>(492) = P(alloc_chr_info(v2));
      mem<u16>(t->at<u32>(492) + 8) = 0;
      mem<u16>(t->at<u32>(492) + 12) = 0;
      mem<u16>(t->at<u32>(492) + 14) = 0;
      set_chr_anim(P(t->at<u32>(492)));
      make_eparts( 837, 0.0f, 0.0f, 0.0f, t->at<f32>(56), P(t->at<u32>(184)), P(t->at<u32>(492)), P(t->at<u32>(200)), P(t));
      t->at<u32>(32) = 300;
      ++t->at<u8>(24);
    }
  }
  return;
}

// 80149928 eparts1966_move__FP7task_st
void eparts1966_move(task_st* t) {
  if ( t->at<u16>(40) == 2516 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(76) = 0.03f;
      t->at<u32>(84) = 0;
    }
    { mdl_type00_move(P(t), P((gc<u8>(0x803564A8)))); return; }
  }
  return;
}

// 8014997C effect524_move__FP7task_st
void effect524_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x80356438))), P(&t->at<u8>(260)));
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

// 80149ABC eparts1967_move__FP7task_st
void eparts1967_move(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
  v2 = t->at<s16>(40);
  if ( v2 == 2518 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 0.1f;
      t->at<u32>(480) = -16776961;
      t->at<u32>(476) = -16776961;
      t->at<u32>(472) = -16776961;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
      t->at<u32>(32) = 0;
      t->at<u32>(192) = P(set_efc_loop(20, 0x80000000));
    }
    if ( mem<u32>(t->at<u32>(196)) == 1 && !t->at<u32>(32) )
      t->at<u32>(32) = 1;
    v5 = t->at<u32>(32);
    if ( v5 )
    {
      t->at<u32>(32) = P(v5 + 2);
      v6 = t->at<u32>(32);
      if ( v6 >= 100 )
        return kill_task(P(t));
      t->at<u32>(480) = P(set_rgba(0xFF0000FF, v6));
      t->at<u32>(476) = P(set_rgba(0xFF0000FF, P(t->at<u32>(32))));
      t->at<u32>(472) = P(set_rgba(0xFF0000FF, P(t->at<u32>(32))));
      t->at<u32>(468) = P(set_rgba(0xFFu, P(t->at<u32>(32))));
    }
    { sp3d_type01_move(P(t), P((u8*)(gc<u8>(0x803565C0)))); return; }
  }
  if ( v2 == 2517 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(332) = P(mem<s16>(gc<u8>(0x803565C0)));
      t->at<u16>(334) = P(mem<s16>(gc<u8>(0x803565C2)));
      t->at<u32>(336) = P(mem<s32>(gc<u8>(0x803565C4)));
      t->at<u32>(340) = P(mem<u32>(gc<u8>(0x803565C8)));
      t->at<u32>(344) = P(mem<u32>(gc<u8>(0x803565CC)));
      t->at<u32>(348) = P(mem<s32>(gc<u8>(0x803565D0)));
      t->at<u32>(32) = 255;
      t->at<u32>(192) = P(set_efc_loop(20, 0x80000000));
    }
    if ( mem<u32>(t->at<u32>(196)) == 1 && t->at<u32>(32) == 255 )
      t->at<u32>(32) = 250;
    v3 = t->at<u32>(32);
    if ( v3 == 255 )
      { mdl_type01_move(P(t), P(&t->at<u8>(332))); return; }
    t->at<u32>(32) = P(v3 - 5);
    v4 = t->at<u32>(32);
    if ( v4 > 0 )
    {
      t->at<u32>(336) = P(v4 | (v4 << 8) | (v4 << 24) | (v4 << 16));
      { mdl_type01_move(P(t), P(&t->at<u8>(332))); return; }
    }
    return kill_task(P(t));
  }
  return;
}

// 80149CE8 effect525_move__FP7task_st
void effect525_move(task_st* t) {
    s32 result = 0;
    s16 v3 = 0;
    f64 v4 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803564C0))), P(&t->at<u8>(260)));
      t->at<u32>(32) = 0;
      ++t->at<u8>(24);
    }
    do
    {
      if ( t->at<u16>(266) )
        return kill_task(P(t));
      do_seq3(P(&t->at<u8>(260)));
      v3 = t->at<u16>(270);
      if ( v3 >= 0 )
      {
        if ( !t->at<u16>(282) )
        {
          v4 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( v3, (f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(274))), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(t->at<s16>(278))) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(270) = -1;
      }
    }
    while ( t->at<u16>(264) );
    result = t->at<u32>(196);
    if ( mem<u32>(result) == 1 )
    {
      result = t->at<u32>(32);
      t->at<u32>(32) = P(result + 1);
      if ( result + 1 > 1 )
        return kill_task(P(t));
    }
  }
  return;
}

// 80149E5C effect527_move__FP7task_st
void effect527_move(task_st* t) {
    s32 result = 0;
    u8* v3 = nullptr;
    u32* v4 = nullptr;
    f64 v5 = 0;
    f64 v6 = 0;

  v3 = P(t->at<u32>(200));
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803565E8))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        v6 = t->at<s16>(278) ^ 0x80000000;
        v5 = t->at<s16>(272) ^ 0x80000000;
        make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(274))), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P(v3), P(t));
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

// 80149FB0 effect533_move__FP7task_st
void effect533_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;

  v3 = t->at<u32>(200);
  result = (s32)&G<s32>(0x80563708);
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      mul_matrix(P(mem<u32>(v3 + 12)), P((u8*)(mem<u32>(v3 + 48) + 4632)), P(&t->at<u8>(88)));
      rot_trans_vect(P((gc<u8>(0x80356A18))), P(&t->at<u8>(44)), P(&t->at<u8>(88)));
      G<f32>(0x80563714) = mem<f32>(v3);
      G<f32>(0x80563718) = mem<f32>(v3 + 4);
      G<f32>(0x8056371C) = mem<f32>(v3 + 8);
    }
    else if ( !t->at<u8>(24) )
    {
      t->at<u32>(332) = 0;
      set_seq3(P((gc<u8>(0x80356998))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      if ( t->at<s16>(270) >= 0 )
      {
        G<s32>(0x80563724) = P(mem<u32>(v3 + 164));
        G<s32>(0x80563708) = P((s32)(&t->at<u8>(44)));
        G<s32>(0x8056370C) = P((s32)(&t->at<u8>(48)));
        G<s32>(0x80563710) = P((s32)(&t->at<u8>(52)));
        G<s32>(0x80563720) = P((s32)(gc<u8>(0x803569D8)));
        result = t->at<u32>(332) + make_laser(533, P((u8*)&G<s32>(0x80563708)), P(t));
        t->at<u32>(332) = P(result);
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    return kill_task(P(t));
  }
  return;
}

// 8014A120 eparts1969_move__FP7task_st
void eparts1969_move(task_st* t) {
    s32 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    s32 v5 = 0;

  if ( !t->at<u8>(25) )
  {
    t->at<u16>(42) |= 2u;
    t->at<u16>(206) = P(t->at<u32>(200));
    t->at<u32>(192) = P(set_efc_loop(0, 0x80000000));
    if ( t->at<u16>(40) == 2522 )
    {
      v2 = t->at<s16>(206);
      if ( v2 == 536 )
      {
        t->at<u16>(212) = 2;
      }
      else if ( v2 >= 536 )
      {
        if ( v2 < 538 )
          t->at<u16>(212) = 3;
      }
      else if ( v2 == 534 )
      {
        t->at<u16>(212) = 1;
      }
      else if ( v2 >= 534 )
      {
        t->at<u16>(212) = 0;
      }
    }
    ++t->at<u8>(25);
  }
  result = t->at<u32>(196);
  v4 = mem<u32>(result);
  if ( mem<u32>(result) == 2 )
    return kill_task(P(t));
  if ( mem<s32>(result) >= 2 )
  {
    if ( v4 == 4 )
    {
      result = t->at<s16>(210);
      t->at<u16>(210) = P(result - 3);
      if ( t->at<s16>(210) < 0 )
        t->at<u16>(210) = 0;
    }
    else if ( v4 < 4 )
    {
      result = t->at<s16>(210);
      t->at<u16>(210) = P(result + 3);
      if ( t->at<s16>(210) > 100 )
        t->at<u16>(210) = 100;
    }
  }
  else
  {
    if ( !v4 )
      return;
    if ( v4 >= 0 )
      t->at<u16>(210) = 0;
  }
  v5 = t->at<s16>(40);
  if ( v5 == 2521 )
    { mdl_type03_move(P(t), P((gc<u8>(0x80356DE8)))); return; }
  if ( v5 >= 2521 )
  {
    if ( v5 >= 2523 )
      return;
    { mdl_type00_move(P(t), P((gc<u8>(0x80356DE8)))); return; }
  }
  if ( v5 >= 2519 )
  {
    if ( !t->at<u8>(24) )
      t->at<f32>(76) = 0.005f;
    { mdl_type00_move(P(t), P((gc<u8>(0x80356DE8)))); return; }
  }
  return;
}

// 8014A2EC effect534_move__FP7task_st
void effect534_move(task_st* t) {
    s32 v2 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  if ( !g_pauseCount )
  {
    if ( !mem<u8>(a1 + 24) )
    {
      unit_matrix(P(a1 + 88));
      v2 = t->at<s16>(40);
      if ( v2 == 536 )
      {
        set_seq3(P((gc<u8>(0x80356B08))), P(&t->at<u8>(260)));
        rot_y_matrix(0x4000, P(&t->at<u8>(88)));
        trans_matrix(4086.0f, 46.0f, 18030.0f, P(&t->at<u8>(88)));
      }
      else if ( v2 >= 536 )
      {
        if ( v2 < 538 )
        {
          set_seq3(P((gc<u8>(0x80356B78))), P(&t->at<u8>(260)));
          rot_y_matrix(-16384, P(&t->at<u8>(88)));
          trans_matrix(-4086.0f, 46.0f, 18030.0f, P(&t->at<u8>(88)));
        }
      }
      else if ( v2 == 534 )
      {
        set_seq3(P((gc<u8>(0x80356A28))), P(&t->at<u8>(260)));
        rot_y_matrix(-16384, P(&t->at<u8>(88)));
        trans_matrix(-4086.0f, 46.0f, 2014.0f, P(&t->at<u8>(88)));
      }
      else if ( v2 >= 534 )
      {
        set_seq3(P((gc<u8>(0x80356A98))), P(&t->at<u8>(260)));
        rot_y_matrix(0x4000, P(&t->at<u8>(88)));
        trans_matrix(4086.0f, 46.0f, 2014.0f, P(&t->at<u8>(88)));
      }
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
          v6 = t->at<s16>(278) ^ 0x80000000;
          v4 = t->at<s16>(272) ^ 0x80000000;
          v5 = t->at<s16>(274) ^ 0x80000000;
          make_eparts( (s16)a1, (f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(88)), P(t->at<u32>(196)), P((void *)t->at<s16>(40)), P(t));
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

// 8014A51C effect541_move__FP7task_st
void effect541_move(task_st* t) {
    s32 result = 0;
    u32* v3 = nullptr;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x80356E38))), P(&t->at<u8>(260)));
      if ( get_efc_num(t->at<u16>(40)) == 1 )
      {
        Se_On(0, 514, 0);
      }
      else if ( get_efc_num(t->at<u16>(40)) == 2 )
      {
        Se_On(0, 513, 0);
      }
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( result == 2562 )
          make_hahen( 0, P((gc<u8>(0x80356E68))), t->at<f32>(44), (f32)(t->at<f32>(48) - 500.0f), t->at<f32>(52), t->at<f32>(48), 0xFFFFFFFF, P(t));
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

// 8014A650 eparts1973_move__FP7task_st
void eparts1973_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;

  if ( !t->at<u8>(25) )
  {
    t->at<u16>(42) |= 2u;
    if ( g_dispMode >= 2 )
      t->at<u16>(42) |= 0x80u;
    ++t->at<u8>(25);
  }
  unit_vector3d(P(&t->at<u8>(216)));
  rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(t->at<u32>(184)));
  unit_matrix(P(&t->at<u8>(136)));
  trans_matrix2( t->at<f32>(216), (f32)(t->at<f32>(220) + t->at<f32>(48)), t->at<f32>(224), P(&t->at<u8>(136)));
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
  if ( v4 == 2524 )
    { mdl_type01_move(P(t), P((gc<u8>(0x80357188)))); return; }
  if ( v4 >= 2524 )
  {
    if ( v4 >= 2528 )
      return;
    { mdl_type00_move(P(t), P((gc<u8>(0x80357188)))); return; }
  }
  if ( v4 >= 2523 )
    { mdl_type00_move(P(t), P((gc<u8>(0x80357188)))); return; }
  return;
}

// 8014A77C effect546_move__FP7task_st
void effect546_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount || g_dispMode >= 2 )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x80356F88))), P(&t->at<u8>(260)));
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
          make_eparts( result, t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v3)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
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
