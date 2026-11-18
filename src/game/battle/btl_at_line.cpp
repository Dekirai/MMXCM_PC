// btl_at_line.o: draft translation, see work/tools/dec2cpp.py.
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

// 800E82B0 do_seq2_custom__FP8SEQ_INFO
f32 do_seq2_custom(u8* a1) {
    s32 v1 = 0;
    s16* v3 = nullptr;
    f64 v4 = 0;
    s16* v5 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;
    s16* v8 = nullptr;
    s16* v9 = nullptr;
    s32 v10 = 0;
    s16 v11 = 0;
    s16 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s16* v15 = nullptr;
    s32 v16 = 0;
    s16 v17 = 0;
    s16 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    s16* v21 = nullptr;
    s16* v23 = nullptr;
    s16* v24 = nullptr;
    s32 v25 = 0;
    f64 v26 = 0;
    s32 v27 = 0;
    s32 v28 = 0;
    s32 v29 = 0;
    s32 v30 = 0;
    f64 v32 = 0;
    f64 v33 = 0;
    f64 v34 = 0;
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

  v1 = 0;
  v3 = P(*(__int16 **)a1);
  v4 = 100.0f;
  v5 = P(*(__int16 **)a1);
  ++at<u16>(a1, 8);
  v6 = 256;
  do
  {
    v7 = mem<s16>(v5);
    if ( v7 == -1 )
      break;
    v36 = v7 ^ 0x80000000;
    if ( (f32)((f64)(s32)(at<s16>(a1, 8))) == (f32)((f32)((f64)(s32)(at<s16>(a1, 4))) * (f32)((f32)((f64)(s32)(((u32)(s64)(v36)) ^ 0x80000000)) / (f32)v4)) )
    {
      v8 = P((v3 + (8 * v1)));
      at<u16>(a1, 10) = P(mem<s16>(v8 + (1)));
      at<u16>(a1, 12) = P(mem<s16>(v8 + (2)));
      at<u16>(a1, 14) = P(mem<s16>(v8 + (3)));
      at<u16>(a1, 16) = P(mem<s16>(v8 + (4)));
      at<u16>(a1, 18) = P(mem<s16>(v8 + (5)));
      at<u16>(a1, 20) = P(mem<s16>(v8 + (6)));
      at<u16>(a1, 22) = P(mem<s16>(v8 + (7)));
      return (f32)v4;
    }
    v5 += 8;
    ++v1;
    --v6;
  }
  while ( v6 );
  v9 = P(v3);
  v10 = set_loword(v10, -1);
  v11 = -1;
  v12 = 0;
  v13 = 256;
  do
  {
    v14 = mem<s16>(v9);
    if ( v14 == -1 )
      break;
    v33 = v14 ^ 0x80000000;
    v4 = (f32)((f32)((f64)(s32)(at<s16>(a1, 4))) * (f32)((f32)((f64)(s32)(((u32)(s64)(v33)) ^ 0x80000000)) / 100.0f));
    if ( v4 < (f32)((f64)(s32)(at<s16>(a1, 8))) )
    {
      v37 = (s16)v10 ^ 0x80000000;
      if ( v4 > (f32)((f64)(s32)(((u32)(s64)(v37)) ^ 0x80000000)) )
      {
        v11 = v12;
        v10 = (s32)v4;
      }
    }
    v9 += 8;
    ++v12;
    --v13;
  }
  while ( v13 );
  if ( v11 >= 0 )
  {
    v15 = P(v3);
    v16 = set_loword(v16, 10000);
    v17 = -1;
    v18 = 0;
    v19 = 256;
    do
    {
      v20 = mem<s16>(v15);
      if ( v20 == -1 )
        break;
      v34 = v20 ^ 0x80000000;
      v4 = (f32)((f32)((f64)(s32)(at<s16>(a1, 4))) * (f32)((f32)((f64)(s32)(((u32)(s64)(v34)) ^ 0x80000000)) / 100.0f));
      if ( v4 > (f32)((f64)(s32)(at<s16>(a1, 8))) )
      {
        v38 = (s16)v16 ^ 0x80000000;
        if ( v4 < (f32)((f64)(s32)(((u32)(s64)(v38)) ^ 0x80000000)) )
        {
          v17 = v18;
          v16 = (s32)v4;
        }
      }
      v15 += 8;
      ++v18;
      --v19;
    }
    while ( v19 );
    if ( v17 >= 0 )
    {
      v39 = (at<s16>(a1, 8) - (s16)v10) ^ 0x80000000;
      v23 = P((v3 + (8 * v11)));
      v24 = P((v3 + (8 * v17)));
      v35 = ((s16)v16 - (s16)v10) ^ 0x80000000;
      v25 = mem<s16>(v23 + (2));
      v32 = (mem<s16>(v24 + (2)) - v25) ^ 0x80000000;
      v26 = (f32)((f32)((f64)(s32)(((u32)(s64)(v39)) ^ 0x80000000)) / (f32)((f64)(s32)(((u32)(s64)(v35)) ^ 0x80000000)));
      v40 = v25 ^ 0x80000000;
      at<u16>(a1, 12) = P((s32)(f32)ppc_fmadds((f32)((f32)((f64)(s32)(((u32)(s64)(v39)) ^ 0x80000000)) / (f32)((f64)(s32)(((u32)(s64)(v35)) ^ 0x80000000))), (f32)((f64)(s32)(((u32)(s64)(v32)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v40)) ^ 0x80000000))));
      v27 = mem<s16>(v23 + (3));
      v42 = v27 ^ 0x80000000;
      v41 = (mem<s16>(v24 + (3)) - v27) ^ 0x80000000;
      at<u16>(a1, 14) = P((s32)(f32)ppc_fmadds((f32)v26, (f32)((f64)(s32)(((u32)(s64)(v41)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v42)) ^ 0x80000000))));
      v28 = mem<s16>(v23 + (4));
      v44 = v28 ^ 0x80000000;
      v43 = (mem<s16>(v24 + (4)) - v28) ^ 0x80000000;
      at<u16>(a1, 16) = P((s32)(f32)ppc_fmadds((f32)v26, (f32)((f64)(s32)(((u32)(s64)(v43)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v44)) ^ 0x80000000))));
      v29 = mem<s16>(v23 + (5));
      v46 = v29 ^ 0x80000000;
      v45 = (mem<s16>(v24 + (5)) - v29) ^ 0x80000000;
      at<u16>(a1, 18) = P((s32)(f32)ppc_fmadds((f32)v26, (f32)((f64)(s32)(((u32)(s64)(v45)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v46)) ^ 0x80000000))));
      v30 = mem<s16>(v23 + (6));
      v48 = v30 ^ 0x80000000;
      v47 = (mem<s16>(v24 + (6)) - v30) ^ 0x80000000;
      v4 = (f32)((f64)(s32)(((u32)(s64)(v47)) ^ 0x80000000));
      at<u16>(a1, 20) = P((s32)(f32)ppc_fmadds((f32)v26, (f32)((f64)(s32)(((u32)(s64)(v47)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v48)) ^ 0x80000000))));
    }
    else
    {
      v21 = P((v3 + (8 * v11)));
      at<u16>(a1, 10) = P(mem<s16>(v21 + (1)));
      at<u16>(a1, 12) = P(mem<s16>(v21 + (2)));
      at<u16>(a1, 14) = P(mem<s16>(v21 + (3)));
      at<u16>(a1, 16) = P(mem<s16>(v21 + (4)));
      at<u16>(a1, 18) = P(mem<s16>(v21 + (5)));
      at<u16>(a1, 20) = P(mem<s16>(v21 + (6)));
      at<u16>(a1, 22) = P(mem<s16>(v21 + (7)));
      at<u16>(a1, 6) = 1;
    }
  }
  return (f32)v4;
}

// 800E8748 entry_line__FP7task_stP13B_AT_LINE_SEQ
s32 entry_line(task_st* t, u8* a2) {
    s32 v4 = 0;
    u8* i = nullptr;
    s32 task__FPFP7task_st_vP7task_stUl = 0;
    s32 v7 = 0;
    u8* v9 = nullptr;
    f64 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s16 v14 = 0;
    s32 result = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    s32 v21 = 0;
    f64 v22 = 0;
    s16* v23 = nullptr;
    s32 v24 = 0;
    s16 v25 = 0;
    f64 v26 = 0;
    f64 v27 = 0;
    f64 v28 = 0;
    f64 v29 = 0;
    f64 v30 = 0;
    f64 v31 = 0;
    f64 v32 = 0;
    f64 v33 = 0;

  v4 = 0;
  for ( i = a2; mem<s16>(i) != -1; i += 16 )
  {
    if ( v4 % 10 == 9 )
    {
      task__FPFP7task_st_vP7task_stUl = b_make_task( b_at_line_disp, P(t), 0x24270000u);
      v7 = P(task__FPFP7task_st_vP7task_stUl + 24);
      mem<u16>(task__FPFP7task_st_vP7task_stUl + 364) = 10;
      v9 = P(i);
      v10 = 0.0f;
      v11 = P(task__FPFP7task_st_vP7task_stUl + 24);
      v12 = P(task__FPFP7task_st_vP7task_stUl + 24);
      v13 = 0;
      while ( v13 < mem<s16>(v7 + 340) )
      {
        ++v13;
        v26 = mem<s16>((u32)(v9) - 2 * (70)) ^ 0x80000000;
        mem<f32>(v11) = (f64)(s32)(((u32)(s64)(v26)) ^ 0x80000000);
        v28 = mem<s16>((u32)(v9) - 2 * (69)) ^ 0x80000000;
        mem<f32>(v11 + 4) = (f64)(s32)(((u32)(s64)(v28)) ^ 0x80000000);
        mem<f32>(v11 + 8) = v10;
        mem<u32>(v11 + 12) = P(mem<s32>(gc<u8>(0x8031B1B4) + 4 * (2 * t->at<u32>(28))));
        v30 = mem<s16>((u32)(v9) - 2 * (68)) ^ 0x80000000;
        mem<f32>(v11 + 16) = (f64)(s32)(((u32)(s64)(v30)) ^ 0x80000000);
        v32 = mem<s16>((u32)(v9) - 2 * (67)) ^ 0x80000000;
        mem<f32>(v11 + 20) = (f64)(s32)(((u32)(s64)(v32)) ^ 0x80000000);
        mem<f32>(v11 + 24) = v10;
        mem<u32>(v11 + 28) = P(mem<s32>(gc<u8>(0x8031B1B4) + 4 * (2 * t->at<u32>(28))));
        v11 += 32;
        v14 = mem<u16>((u32)(v9) - 2 * (66));
        v9 += 16;
        mem<u16>(v12 + 320) = P(v14);
        v12 += 2;
      }
    }
    ++v4;
  }
  result = (u32)((u64)(1717986919LL * v4) >> 32) >> 31;
  v16 = v4 % 10;
  if ( v4 != 10 * (v4 / 10) )
  {
    v17 = b_make_task(b_at_line_disp, P(t), 0x24270000u);
    v18 = v17 + 24;
    mem<u16>(v17 + 364) = P(v16);
    v19 = v17 + 24;
    v21 = v17 + 24;
    v22 = 0.0f;
    v23 = P((s16*)&a2[16 * (v4 - v16)]);
    result = (s32)(gc<u8>(0x8031B1B4));
    v24 = 0;
    while ( v24 < mem<s16>(v18 + 340) )
    {
      ++v24;
      v33 = mem<s16>(v23 + (2)) ^ 0x80000000;
      mem<f32>(v19) = (f64)(s32)(((u32)(s64)(v33)) ^ 0x80000000);
      v31 = mem<s16>(v23 + (3)) ^ 0x80000000;
      mem<f32>(v19 + 4) = (f64)(s32)(((u32)(s64)(v31)) ^ 0x80000000);
      mem<f32>(v19 + 8) = v22;
      mem<u32>(v19 + 12) = P(mem<s32>(gc<u8>(0x8031B1B4) + 4 * (2 * t->at<u32>(28))));
      v29 = mem<s16>(v23 + (4)) ^ 0x80000000;
      mem<f32>(v19 + 16) = (f64)(s32)(((u32)(s64)(v29)) ^ 0x80000000);
      v27 = mem<s16>(v23 + (5)) ^ 0x80000000;
      mem<f32>(v19 + 20) = (f64)(s32)(((u32)(s64)(v27)) ^ 0x80000000);
      mem<f32>(v19 + 24) = v22;
      mem<u32>(v19 + 28) = P(mem<s32>(gc<u8>(0x8031B1B4) + 4 * (2 * t->at<u32>(28))));
      v19 += 32;
      v25 = mem<s16>(v23 + (6));
      v23 += 8;
      mem<u16>(v21 + 320) = P(v25);
      v21 += 2;
    }
  }
  return result;
}

// 800E89F4 b_at_line_disp__FP7task_st
void b_at_line_disp(task_st* t) {
    u8* v1 = nullptr;
    s32 v2 = 0;
    u8* v3 = nullptr;
    u8* v4 = nullptr;
    s32 i = 0;
    s32 v6 = 0;
    u32 a1 = reinterpret_cast<u32>(t);

  v1 = P(a1 + 24);
  v2 = mem<u32>(a1 + 12);
  if ( mem<u32>(mem<u32>(v2 + 24)) == 1 )
    return kill_task(P(a1));
  v3 = P(a1 + 24);
  v4 = P(a1 + 24);
  for ( i = 0; i < at<s16>(v1, 340); ++i )
  {
    v6 = mem<u32>(v2 + 28);
    if ( v6 == 8 || v6 == 9 )
      disp_free_line(P(v4), 1, at<u16>(v3, 320), 17, 5);
    else
      disp_free_line(P(v4), 1, -at<u16>(v3, 320), 17, 0);
    v3 += 2;
    v4 += 32;
  }
  return;
}

// 800E8AB0 b_at_line_part__FP7task_st
void b_at_line_part(task_st* t) {
    s32 v2 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    f64 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    f64 v12 = 0;
    s32 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    f64 v16 = 0;
    f64 v17 = 0;
    f64 v18 = 0;
    f64 v19 = 0;
    f64 v20 = 0;

  v2 = t->at<u32>(12);
  if ( mem<u32>(mem<u32>(v2 + 24)) == 1 || mem<u32>(v2 + 36) == 2 )
    return kill_task(P(t));
  if ( t->at<u16>(78) )
  {
    t->at<f32>(24) = (f64)(s32)(mem<s16>(t->at<u32>(36) + 8));
    v18 = mem<s16>(t->at<u32>(36) + 10) ^ 0x80000000;
    t->at<f32>(28) = (f64)(s32)(((u32)(s64)(v18)) ^ 0x80000000);
  }
  else
  {
    do_seq2_custom(P(&t->at<u8>(72)));
    v4 = t->at<u32>(36);
    v5 = mem<s16>(v4 + 4);
    v7 = 100.0f;
    v14 = (mem<s16>(v4 + 8) - v5) ^ 0x80000000;
    v15 = v5 ^ 0x80000000;
    t->at<f32>(24) = ppc_fmadds((f32)((f32)((f64)(s32)(t->at<s16>(84))) / 100.0f), (f32)((f64)(s32)(((u32)(s64)(v14)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v15)) ^ 0x80000000)));
    v8 = t->at<u32>(36);
    v16 = t->at<s16>(84) ^ 0x80000000;
    v9 = mem<s16>(v8 + 6);
    v20 = v9 ^ 0x80000000;
    v17 = (mem<s16>(v8 + 10) - v9) ^ 0x80000000;
    t->at<f32>(28) = ppc_fmadds((f32)((f32)((f64)(s32)(((u32)(s64)(v16)) ^ 0x80000000)) / (f32)v7), (f32)((f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v20)) ^ 0x80000000)));
  }
  v12 = 0.0f;
  t->at<f32>(40) = (f64)(s32)(mem<s16>(t->at<u32>(36) + 4));
  v19 = mem<s16>(t->at<u32>(36) + 6) ^ 0x80000000;
  t->at<f32>(44) = (f64)(s32)(((u32)(s64)(v19)) ^ 0x80000000);
  t->at<f32>(48) = v12;
  t->at<u32>(52) = P(mem<s32>(gc<u8>(0x8031B1B4) + 4 * (2 * mem<u32>(v2 + 28))));
  t->at<f32>(56) = t->at<f32>(24);
  t->at<f32>(60) = t->at<f32>(28);
  t->at<f32>(64) = v12;
  t->at<u32>(68) = P(mem<s32>(gc<u8>(0x8031B1B4) + 4 * (2 * mem<u32>(v2 + 28))));
  v13 = mem<u32>(v2 + 28);
  if ( v13 == 8 || v13 == 9 )
    return disp_free_line(P(&t->at<u8>(40)), 1, mem<u16>(t->at<u32>(36) + 12), 17, 5);
  else
    return disp_free_line(P(&t->at<u8>(40)), 1, -mem<u16>(t->at<u32>(36) + 12), 17, 0);
}

// 800E8D14 make_at_line__FiPi
s32 make_at_line(s32 a1, s32* a2) {
    s32 result = 0;

  result = b_make_task(b_at_line, nullptr, 0x24270000u);
  mem<u32>(result + 28) = P(a1 % 11);
  mem<u32>(result + 24) = P(a2);
  return result;
}

// 800E8D88 b_at_line__FP7task_st
void b_at_line(task_st* t) {
    s32 v2 = 0;
    u8* v3 = nullptr;
    s32 result = 0;
    s32 v5 = 0;
    s16* j = nullptr;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 task__FPFP7task_st_vP7task_stUl = 0;
    s32 v11 = 0;
    u16* v12 = nullptr;
    s32 v13 = 0;
    u8* i = nullptr;
    f64 v15 = 0;
    f64 v16 = 0;

  v2 = t->at<u32>(28);
  v3 = P((u8*)mem<s32>(gc<u8>(0x8031B1B4) + 4 * (2 * v2 + 1)));
  if ( mem<u32>(t->at<u32>(24)) == 1 )
    return kill_task(P(t));
  v5 = t->at<u32>(36);
  if ( v5 )
  {
    if ( v5 == 1 )
    {
      v13 = 0;
      for ( i = v3; mem<s16>(i) != -1; i += 16 )
        ++v13;
      if ( (s32)(t->at<u32>(32)) >= mem<s16>(&v3[16 * v13 - 14]) )
      {
        entry_line(P(t), P(v3));
        t->at<u32>(36) = 2;
      }
    }
  }
  else
  {
    for ( j = (s16*)mem<s32>(gc<u8>(0x8031B1B4) + 4 * (2 * v2 + 1)); ; j += 8 )
    {
      v7 = mem<s16>(j);
      v8 = t->at<u32>(32);
      if ( v7 > v8 )
        break;
      if ( v7 == -1 )
      {
        t->at<u32>(36) = 1;
        break;
      }
      if ( v8 == v7 )
      {
        task__FPFP7task_st_vP7task_stUl = b_make_task( b_at_line_part, P(t), 0x24270000u);
        mem<u32>(task__FPFP7task_st_vP7task_stUl + 36) = P(j);
        mem<u32>(task__FPFP7task_st_vP7task_stUl + 32) = P(mem<s16>(mem<u32>(task__FPFP7task_st_vP7task_stUl + 36) + 2) - mem<s16>(mem<u32>(task__FPFP7task_st_vP7task_stUl + 36)));
        v15 = mem<s16>(mem<u32>(task__FPFP7task_st_vP7task_stUl + 36) + 4) ^ 0x80000000;
        mem<f32>(task__FPFP7task_st_vP7task_stUl + 24) = (f64)(s32)(((u32)(s64)(v15)) ^ 0x80000000);
        v16 = mem<s16>(mem<u32>(task__FPFP7task_st_vP7task_stUl + 36) + 6) ^ 0x80000000;
        mem<f32>(task__FPFP7task_st_vP7task_stUl + 28) = (f64)(s32)(((u32)(s64)(v16)) ^ 0x80000000);
        v11 = mem<u32>(task__FPFP7task_st_vP7task_stUl + 32);
        mem<u32>(task__FPFP7task_st_vP7task_stUl + 72) = P(mem<u32>(gc<u8>(0x803194F8) + 4 * (mem<s16>(mem<u32>(task__FPFP7task_st_vP7task_stUl + 36) + 14))));
        v12 = P(mem<u32>(task__FPFP7task_st_vP7task_stUl + 72));
        mem<u16>(task__FPFP7task_st_vP7task_stUl + 80) = 0;
        mem<u16>(task__FPFP7task_st_vP7task_stUl + 78) = 0;
        mem<u16>(task__FPFP7task_st_vP7task_stUl + 76) = P(v11);
        mem<u16>(task__FPFP7task_st_vP7task_stUl + 82) = P(mem<u16>(v12 + (1)));
        mem<u16>(task__FPFP7task_st_vP7task_stUl + 84) = P(mem<u16>(v12 + (2)));
        mem<u16>(task__FPFP7task_st_vP7task_stUl + 86) = P(mem<u16>(v12 + (3)));
        mem<u16>(task__FPFP7task_st_vP7task_stUl + 88) = P(mem<u16>(v12 + (4)));
        mem<u16>(task__FPFP7task_st_vP7task_stUl + 90) = P(mem<u16>(v12 + (5)));
        mem<u16>(task__FPFP7task_st_vP7task_stUl + 92) = P(mem<u16>(v12 + (6)));
        mem<u16>(task__FPFP7task_st_vP7task_stUl + 94) = P(mem<u16>(v12 + (7)));
      }
    }
  }
  result = t->at<u32>(32);
  t->at<u32>(32) = P(result + 1);
  return;
}
