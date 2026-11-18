// ep1057.o, ep243.o, ep246.o, ep283.o, ep289.o, ep290.o, ep380.o, ep760.o: draft translation, see work/tools/dec2cpp.py.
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

// 8017DC68 eparts1057_move__FP7task_st
void eparts1057_move(task_st* t) {
    u8* v1 = nullptr;
    f64 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 result = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    u64 v11 = 0;

  if ( !g_pauseCount )
  {
    v1 = P(&t->at<u8>(24));
    if ( t->at<u8>(24) == 1 )
    {
      do_seq(P(&t->at<u8>(260)));
      v4 = t->at<s16>(270);
      if ( (s8)t->at<u8>(25) != v4 )
      {
        t->at<u8>(25) = P(v4);
        v5 = game_rand();
        t->at<f32>(44) = (f64)(s32)((50 * (v5 / 50) - v5));
        v6 = game_rand();
        t->at<f32>(48) = (f64)(s32)((50 * (v6 / 50) - v6));
      }
    }
    else if ( !t->at<u8>(24) )
    {
      set_seq(P((gc<u8>(0x80381D38))), P(&t->at<u8>(260)));
      v3 = 0.0f;
      t->at<f32>(44) = 0.0f;
      t->at<f32>(48) = v3;
      t->at<u8>(25) = P(t->at<u16>(270));
      ++*v1;
    }
  }
  result = t->at<u32>(12);
  if ( mem<u32>(result + 16) )
  {
    v8 = 0.0f;
    at<f32>(v1, 372) = at<f32>(v1, 20);
    v9 = 700.0f;
    v10 = 1.0f;
    at<f32>(v1, 376) = at<f32>(v1, 24);
    at<f32>(v1, 380) = v8;
    at<f32>(v1, 388) = v8;
    at<f32>(v1, 392) = v8;
    at<u32>(v1, 384) = 168430335;
    at<f32>(v1, 396) = (f32)v9 + at<f32>(v1, 20);
    at<f32>(v1, 400) = at<f32>(v1, 24);
    at<f32>(v1, 404) = v8;
    at<f32>(v1, 412) = v10;
    at<f32>(v1, 416) = v8;
    at<u32>(v1, 408) = 168430335;
    at<f32>(v1, 420) = at<f32>(v1, 20);
    at<f32>(v1, 424) = (f32)v9 + at<f32>(v1, 24);
    at<f32>(v1, 428) = v8;
    at<f32>(v1, 436) = v8;
    at<f32>(v1, 440) = v10;
    at<u32>(v1, 432) = 168430335;
    at<f32>(v1, 444) = (f32)v9 + at<f32>(v1, 20);
    at<f32>(v1, 448) = (f32)v9 + at<f32>(v1, 24);
    at<f32>(v1, 452) = v8;
    at<f32>(v1, 460) = v10;
    at<f32>(v1, 464) = v10;
    at<u32>(v1, 456) = 168430335;
    v11 = name2id(P(mem<u32>(gc<u8>(0x80381D88) + 4 * (at<s16>(v1, 246)))));
    return disp_free_sprite(P(v1 + 372), 1, v11, 20, 0);
  }
  return;
}

// 8017DE9C eparts243_move__FP7task_st
void eparts243_move(task_st* t) {
    u64 v4 = 0;
    u64 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    f32* v9 = nullptr;
    f32* v10 = nullptr;
    u32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    f32* v15 = nullptr;
    s32 v17 = 0;
    f64 v18 = 0;
    u32 v19 = 0;
    f64 v23 = 0;
    f64 v24 = 0;
    f64 v25 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  if ( !g_pauseCount )
  {
    if ( mem<u8>(a1 + 24) == 1 )
    {
      v13 = mem<u32>(a1 + 32);
      mem<u32>(a1 + 32) = P(v13 - 1);
      if ( !v13 )
      {
        kill_task(P(a1));
        goto LABEL_20;
      }
      v14 = mem<u32>(a1 + 224);
      v15 = P(mem<u32>(v14 + 8));
      DCFlushRange(P(v15), 12 * mem<u16>(v14 + 28));
      v17 = 0;
      v18 = 0.0f;
      while ( 1 )
      {
        a1 = P(t->at<u32>(224));
        if ( v17 >= mem<u16>(a1 + 28) )
          break;
        v23 = rnd(10) ^ 0x80000000;
        mem<f32>(v15) = mem<f32>(v15) + (f32)((f64)(s32)(((u32)(s64)(v23)) ^ 0x80000000));
        v24 = game_rand() & 0x1F ^ 0x80000000;
        mem<f32>(v15 + (1)) = mem<f32>(v15 + (1)) + (f32)((f64)(s32)(((u32)(s64)(v24)) ^ 0x80000000));
        if ( mem<f32>(v15 + (1)) > v18 )
          mem<f32>(v15 + (1)) = v18;
        ++v17;
        v25 = rnd(10) ^ 0x80000000;
        mem<f32>(v15 + (2)) = mem<f32>(v15 + (2)) + (f32)((f64)(s32)(((u32)(s64)(v25)) ^ 0x80000000));
        v15 += 3;
      }
    }
    else if ( !mem<u8>(a1 + 24) )
    {
      mem<u16>(a1 + 216) = P(get_set_no(P((u8*)(gc<u8>(0x80381DA0))), mem<u16>(a1 + 40)));
      v4 = name2id("TSAST_MA");
      t->at<u32>(220) = P(get_mdl_array(v4));
      v5 = name2id("TSAST_00");
      t->at<u32>(224) = P(get_mdl_array(v5));
      v6 = 0;
      v7 = t->at<u32>(220);
      v8 = mem<u16>(v7 + 28);
      v9 = P(mem<u32>(t->at<u32>(224) + 8));
      v10 = P(mem<u32>(v7 + 8));
      if ( mem<u16>(v7 + 28) )
      {
        if ( mem<u16>(v7 + 28) > 8u )
        {
          v11 = (u32)(v8 - 8 + 7) >> 3;
          do
          {
            v6 += 8;
            mem<f32>(v9) = mem<f32>(v10);
            mem<f32>(v9 + (1)) = mem<f32>(v10 + (1));
            mem<f32>(v9 + (2)) = mem<f32>(v10 + (2));
            mem<f32>(v9 + (3)) = mem<f32>(v10 + (3));
            mem<f32>(v9 + (4)) = mem<f32>(v10 + (4));
            mem<f32>(v9 + (5)) = mem<f32>(v10 + (5));
            mem<f32>(v9 + (6)) = mem<f32>(v10 + (6));
            mem<f32>(v9 + (7)) = mem<f32>(v10 + (7));
            mem<f32>(v9 + (8)) = mem<f32>(v10 + (8));
            mem<f32>(v9 + (9)) = mem<f32>(v10 + (9));
            mem<f32>(v9 + (10)) = mem<f32>(v10 + (10));
            mem<f32>(v9 + (11)) = mem<f32>(v10 + (11));
            mem<f32>(v9 + (12)) = mem<f32>(v10 + (12));
            mem<f32>(v9 + (13)) = mem<f32>(v10 + (13));
            mem<f32>(v9 + (14)) = mem<f32>(v10 + (14));
            mem<f32>(v9 + (15)) = mem<f32>(v10 + (15));
            mem<f32>(v9 + (16)) = mem<f32>(v10 + (16));
            mem<f32>(v9 + (17)) = mem<f32>(v10 + (17));
            mem<f32>(v9 + (18)) = mem<f32>(v10 + (18));
            mem<f32>(v9 + (19)) = mem<f32>(v10 + (19));
            mem<f32>(v9 + (20)) = mem<f32>(v10 + (20));
            mem<f32>(v9 + (21)) = mem<f32>(v10 + (21));
            mem<f32>(v9 + (22)) = mem<f32>(v10 + (22));
            mem<f32>(v9 + (23)) = mem<f32>(v10 + (23));
            v10 += 24;
            v9 += 24;
            --v11;
          }
          while ( v11 );
        }
        v12 = v8 - v6;
        if ( v6 < v8 )
        {
          do
          {
            mem<f32>(v9) = mem<f32>(v10);
            mem<f32>(v9 + (1)) = mem<f32>(v10 + (1));
            mem<f32>(v9 + (2)) = mem<f32>(v10 + (2));
            v10 += 3;
            v9 += 3;
            --v12;
          }
          while ( v12 );
        }
      }
      t->at<u32>(32) = 180;
      ++t->at<u8>(24);
    }
  }
  if ( t->at<u8>(24) )
  {
    unit_matrix(P(&t->at<u8>(88)));
    mul_matrix(P(t->at<u32>(184)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
    v19 = set_rgba(mem<u32>((u32)((gc<u8>(0x80381DA0))) + 4 * (5 * t->at<s16>(216) + 1)), 0);
    a1 = P((u32)disp_mdl2_custom( P(&t->at<u8>(88)), mem<u16>((u32)((gc<u8>(0x80381DA0))) + 2 * (10 * t->at<s16>(216) + 1)), 0, v19, 3, 0.0f, 0.0f, 0));
  }
LABEL_20:
  return;
}

// 8017E22C eparts247_move__FP7task_st
void eparts247_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    u64 v4 = 0;

  v3 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    result = t->at<u8>(24);
    if ( !t->at<u8>(24) )
      t->at<u8>(24) = P(result + 1);
  }
  if ( t->at<u8>(24) )
  {
    unit_matrix(P(&t->at<u8>(88)));
    mul_matrix(P((u8*)(v3 + 4104)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
    mul_matrix(P(t->at<u32>(184)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
    v4 = name2id("E_RART00");
    return disp_mdl2(P(&t->at<u8>(88)), v4, 0xFFFFFFFF, 3, 20, 0, 0.0f, 0.0f, 0);
  }
  return;
}

// 8017E2FC eparts246_move__FP7task_st
void eparts246_move(task_st* t) {
    alignas(8) u8 frame_[48] = {};  // original stack layout
    f32 (&v7)[6] = *reinterpret_cast<f32 (*)[6]>(frame_ + 16);
    s32 result = 0;
    s32 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    u64 v6 = 0;

  v3 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      t->at<f32>(256) = t->at<f32>(256) + 2.0f;
    }
    else if ( !t->at<u8>(24) )
    {
      v4 = 0.0f;
      v5 = -1205.5801f;
      t->at<f32>(256) = 0.0f;
      t->at<f32>(216) = v4;
      t->at<f32>(220) = v5;
      t->at<f32>(224) = v4;
      ++t->at<u8>(24);
    }
  }
  if ( t->at<u8>(24) )
  {
    mul_matrix(P(t->at<u32>(184)), P((u8*)(v3 + 3960)), P(&t->at<u8>(88)));
    rot_trans_vect(P(&t->at<u8>(216)), P((u8*)v7), P(&t->at<u8>(88)));
    unit_matrix(P(&t->at<u8>(88)));
    rot_y_matrix(0x8000, P(&t->at<u8>(88)));
    mul_matrix(P((u8*)(v3 + 3912)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
    mul_matrix(P(t->at<u32>(184)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
    trans_matrix2(v7[0], v7[1], v7[2], P(&t->at<u8>(88)));
    v6 = name2id("E_RADA00");
    return disp_mdl2( P(&t->at<u8>(88)), v6, 0xFFFFFFFF, 3, 20, 0, 0.0f, (f32)(t->at<f32>(256) * 0.0078125f), 0);
  }
  return;
}

// 8017E458 eparts283_move__FP7task_st
void eparts283_move(task_st* t) {
    u32 v3 = 0;
    s32 v4 = 0;
    f64 v5 = 0;
    u32 v6 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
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
      if ( mem<s32>(a1 + 32) > 35 )
      {
        a1 = P((u32)mem<s16>(a1 + 230));
        if ( t->at<u16>(230) )
          t->at<u16>(230) = P((u16)a1 - 10);
      }
      else
      {
        a1 = P((u32)mem<s16>(a1 + 230));
        t->at<u16>(230) = P((u16)a1 + 3);
        if ( t->at<s16>(230) >= 100 )
          t->at<u16>(230) = 100;
      }
      t->at<f32>(48) = t->at<f32>(48) + t->at<f32>(220);
      t->at<f32>(56) = t->at<f32>(56) + t->at<f32>(224);
    }
    else if ( !mem<u8>(a1 + 24) )
    {
      mem<u16>(a1 + 206) = P(mem<u32>(a1 + 200));
      mem<u16>(a1 + 216) = P(get_set_no(P((u8*)(gc<u8>(0x80381DB8))), mem<u16>(a1 + 40)));
      t->at<u16>(228) = P(game_rand() % 360);
      t->at<u32>(32) = P(game_rand() % 45 + 30);
      t->at<f32>(48) = t->at<f32>(48) - (f32)((f64)(s32)(rnd(100)));
      v9 = -(game_rand() % 10 + 23) ^ 0x80000000;
      t->at<f32>(220) = (f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000);
      t->at<f32>(56) = 2.0f + (f32)((f64)(s32)((game_rand() % 50 / 100)));
      v3 = (s32)((u64)(1759218605LL * (game_rand() % 500)) >> 32) >> 12;
      t->at<f32>(224) = 0.11f + (f32)((f64)(s32)((v3 + (v3 >> 31))));
      t->at<u16>(230) = 100;
      if ( t->at<u16>(206) )
        t->at<u32>(232) = -2139062017;
      else
        t->at<u32>(232) = 1429683711;
      ++t->at<u8>(24);
    }
  }
  if ( t->at<u8>(24) )
  {
    v5 = t->at<f32>(56);
    v6 = set_rgba(P(t->at<u32>(232)), t->at<u16>(230));
    v10 = (t->at<s16>(228) << 16) ^ 0x80000000;
    disp_sprite3d2( t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 0, (s32)(((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)) / 360.0), mem<u16>((u32)((gc<u8>(0x80381DB8))) + 2 * (10 * t->at<s16>(216) + 1)), 0, v5, v5, v6);
  }
LABEL_18:
  return;
}

// 8017E7CC eparts289_move__FP7task_st
void eparts289_move(task_st* t) {
    u32 a1 = reinterpret_cast<u32>(t);
  if ( !g_pauseCount )
  {
    if ( mem<u8>(a1 + 24) == 1 )
    {
      do_seq2(P(a1 + 260));
      if ( t->at<u16>(266) )
        return kill_task(P(t));
    }
    else if ( !mem<u8>(a1 + 24) )
    {
      if ( g_gameMode == 4 )
        return kill_task(P(a1));
      if ( get_efc_num(mem<u16>(a1 + 40)) > 1 )
        return kill_task(P(t));
      t->at<u16>(496) = P((s32)t->at<f32>(44));
      set_seq2(P((u8*)mem<u32>(gc<u8>(0x80382270) + 4 * (t->at<s16>(496)))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
  }
  if ( t->at<u8>(24) )
    return disp_panel( 0, 0, 640, 448, t->at<s16>(278) | (t->at<s16>(276) << 8) | (t->at<s16>(272) << 24) | (t->at<s16>(274) << 16), t->at<s16>(270), 6);
  return;
}

// 8017E908 eparts290_move__FP7task_st
void eparts290_move(task_st* t) {
    alignas(8) u8 frame_[2544] = {};  // original stack layout
    char& v59 = *reinterpret_cast<char*>(frame_ + 8);
    u8 (&v60)[8] = *reinterpret_cast<u8 (*)[8]>(frame_ + 16);
    u8 (&v61)[8] = *reinterpret_cast<u8 (*)[8]>(frame_ + 24);
    f32 (&v62)[2] = *reinterpret_cast<f32 (*)[2]>(frame_ + 32);
    s32& v63 = *reinterpret_cast<s32*>(frame_ + 40);
    MATRIX (&v64)[52] = *reinterpret_cast<MATRIX (*)[52]>(frame_ + 44);
    f64& v65 = *reinterpret_cast<f64*>(frame_ + 96);
    s32& v67 = *reinterpret_cast<s32*>(frame_ + 108);
    f64& v68 = *reinterpret_cast<f64*>(frame_ + 112);
    f64& v69 = *reinterpret_cast<f64*>(frame_ + 120);
    u8* v9 = nullptr;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    u8* v15 = nullptr;
    f64 v16 = 0;
    f32* v17 = nullptr;
    f64 v18 = 0;
    f64 v19 = 0;
    f64 v20 = 0;
    s32 v21 = 0;
    f64 v22 = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    f64 v25 = 0;
    f64 v26 = 0;
    s32 v27 = 0;
    f64 v28 = 0;
    f64 v29 = 0;
    f64 v30 = 0;
    f32* v31 = nullptr;
    f64 v32 = 0;
    f32* v33 = nullptr;
    f32* v34 = nullptr;
    s32 v35 = 0;
    s32 v36 = 0;
    f64 v37 = 0;
    f64 v38 = 0;
    f64 v39 = 0;
    s32 v40 = 0;
    f64 v41 = 0;
    s32 result = 0;
    f64 v43 = 0;
    u8* v44 = nullptr;
    f64 v45 = 0;
    u8* v46 = nullptr;
    f64 v47 = 0;
    f32* v48 = nullptr;
    f32* v49 = nullptr;
    s32 v50 = 0;
    u64 v51 = 0;

  v9 = P(&t->at<u8>(24));
  if ( !g_pauseCount )
  {
    if ( *v9 != 1 )
    {
      if ( !*v9 )
      {
        v10 = get_cos(-12743);
        at<f32>(v9, 16) = 200.0f * (f32)v10;
        v11 = get_cos(0x4000);
        at<f32>(v9, 20) = 200.0f * (f32)v11;
        v12 = get_sin(-12743);
        v13 = 0.0f;
        v15 = P(v9);
        v16 = 360.0;
        v17 = P((f32*)&v59);
        at<f32>(v9, 24) = 200.0f * (f32)v12;
        v18 = 1000.0f;
        v19 = 5000.0f;
        v20 = 2.0f;
        v21 = 0;
        v22 = 10000.0f;
        do
        {
          v62[0] = mem<f32>(&G<s32>(0x804A40A8));
          v62[1] = v13;
          v63 = G<s32>(0x804A40C8);
          unit_matrix(P(v64));
          v23 = rnd(90);
          v65 = (v23 << 16) ^ 0x80000000;
          v67 = (s32)(((f64)(s32)(((u32)(s64)(v65)) ^ 0x80000000)) / v16);
          rot_y_matrix(v67, P(v64));
          rot_vect(P((u8*)v62), P((u8*)v62), P(v64));
          v24 = game_rand();
          v25 = v62[0];
          v26 = G<f32>(0x804A4100);
          v68 = (v24 % 10 + 5) ^ 0x80000000;
          mem<f32>(v17) = (f32)v18 * (f32)((f64)(s32)(((u32)(s64)(v68)) ^ 0x80000000));
          at<f32>(v15, 28) = ppc_fmadds((f32)v25, mem<f32>(v17), (f32)v26);
          v27 = game_rand();
          v28 = mem<f32>(v17);
          v29 = (f32)((f32)v20 - (f32)(mem<f32>(v17) / (f32)v22));
          v69 = (1000 * (v27 % 3)) ^ 0x80000000;
          at<f32>(v15, 32) = -(f32)((f32)v19 + (f32)((f64)(s32)(((u32)(s64)(v69)) ^ 0x80000000)));
          at<f32>(v15, 36) = ppc_fmadds(mem<f32>(&v63), (f32)v28, G<f32>(0x804A4108));
          at<f32>(v15, 40) = v29;
          ++v21;
          ++v17;
          at<u16>(v15, 44) = P(game_rand() % 3);
          v15 += 20;
        }
        while ( v21 < 2 );
        v9[4] = 0;
        ++*v9;
      }
      goto LABEL_22;
    }
    t->at<f32>(52) = t->at<f32>(52) + t->at<f32>(40);
    t->at<f32>(56) = t->at<f32>(56) + t->at<f32>(44);
    t->at<f32>(60) = t->at<f32>(60) + t->at<f32>(48);
    t->at<f32>(72) = t->at<f32>(72) + t->at<f32>(40);
    t->at<f32>(76) = t->at<f32>(76) + t->at<f32>(44);
    t->at<f32>(80) = t->at<f32>(80) + t->at<f32>(48);
  }
  v30 = 548.0f;
  v31 = P(&t->at<u8>(24));
  v32 = -20000.0f;
  v33 = P((f32*)v60);
  v34 = P((f32*)v61);
  v35 = 0;
  do
  {
    get2d_adr((s32)v34, (s32)v33, mem<f32>(v31 + (7)), mem<f32>(v31 + (8)), mem<f32>(v31 + (9)));
    if ( mem<f32>(v33) > v30 || mem<f32>(v31 + (8)) > (f64)-50.0f )
    {
      v36 = v9[4] + 1;
      v9[4] = v36;
      if ( v36 == 2 )
        *v9 = 0;
      v37 = -500.0f;
      mem<f32>(v33) = -500.0f;
      mem<f32>(v34) = v37;
    }
    v38 = mem<f32>(v31 + (7));
    if ( v32 >= v38 || v38 >= 20000.0f || (v39 = mem<f32>(v31 + (9)), 0.0f >= v39) || v39 >= 40000.0f )
    {
      v40 = v9[4] + 1;
      v9[4] = v40;
      if ( v40 == 2 )
        *v9 = 0;
      v41 = -500.0f;
      mem<f32>(v33) = -500.0f;
      mem<f32>(v34) = v41;
    }
    ++v35;
    ++v34;
    v31 += 5;
    ++v33;
  }
  while ( v35 < 2 );
LABEL_22:
  result = t->at<u32>(12);
  if ( mem<u32>(result + 16) )
  {
    v43 = 0.0f;
    v44 = P(v9);
    v45 = 100.0f;
    v46 = P(v9);
    v47 = 1.0f;
    v48 = P((f32*)v61);
    v49 = P((f32*)v60);
    v50 = 0;
    do
    {
      at<f32>(v44, 68) = mem<f32>(v48);
      at<f32>(v44, 72) = mem<f32>(v49);
      at<f32>(v44, 76) = v43;
      at<f32>(v44, 84) = v43;
      at<f32>(v44, 88) = v43;
      at<u32>(v44, 80) = 757935615;
      at<f32>(v44, 92) = ppc_fmadds((f32)v45, at<f32>(v46, 40), mem<f32>(v48));
      at<f32>(v44, 96) = mem<f32>(v49);
      at<f32>(v44, 100) = v43;
      at<f32>(v44, 108) = v47;
      at<f32>(v44, 112) = v43;
      at<u32>(v44, 104) = 757935615;
      at<f32>(v44, 116) = mem<f32>(v48);
      at<f32>(v44, 120) = ppc_fmadds((f32)v45, at<f32>(v46, 40), mem<f32>(v49));
      at<f32>(v44, 124) = v43;
      at<f32>(v44, 132) = v43;
      at<f32>(v44, 136) = v47;
      at<u32>(v44, 128) = 757935615;
      at<f32>(v44, 140) = ppc_fmadds((f32)v45, at<f32>(v46, 40), mem<f32>(v48));
      at<f32>(v44, 144) = ppc_fmadds((f32)v45, at<f32>(v46, 40), mem<f32>(v49));
      at<f32>(v44, 148) = v43;
      at<f32>(v44, 156) = v47;
      at<f32>(v44, 160) = v47;
      at<u32>(v44, 152) = 757935615;
      v51 = name2id(P(mem<u32>(gc<u8>(0x803822B0) + 4 * (at<s16>(v46, 44)))));
      disp_free_sprite(P(v44 + 68), 1, v51, 20, 14);
      ++v50;
      v44 += 96;
      ++v49;
      v46 += 20;
      ++v48;
    }
    while ( v50 < 2 );
  }
  return;
}

// 8017EE28 eparts380_move__FP7task_st
void eparts380_move(task_st* t) {
    alignas(8) u8 frame_[80] = {};  // original stack layout
    f32 (&v26)[4] = *reinterpret_cast<f32 (*)[4]>(frame_ + 8);
    f64& v27 = *reinterpret_cast<f64*>(frame_ + 24);
    s32& v29 = *reinterpret_cast<s32*>(frame_ + 36);
    s64& v30 = *reinterpret_cast<s64*>(frame_ + 40);
    f64& v31 = *reinterpret_cast<f64*>(frame_ + 48);
    s32 v3 = 0;
    s32 v4 = 0;
    f64 v5 = 0;
    s32 v6 = 0;
    f64 v7 = 0;
    s32 v8 = 0;
    s16 v9 = 0;
    f64 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    s32 v16 = 0;
    f64 v17 = 0;
    u32 v18 = 0;
    s32 v19 = 0;
    f64 v20 = 0;
    s16 v21 = 0;
    f64 v22 = 0;
    f64 v23 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  if ( !g_pauseCount )
  {
    if ( mem<u8>(a1 + 24) != 1 )
    {
      if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 256) = P(mem<u32>(a1 + 200));
        mem<u16>(a1 + 254) = P(mem<u16>(mem<u32>(a1 + 256) + 6));
        unit_matrix(P(a1 + 88));
        v3 = t->at<u32>(256);
        v27 = (mem<s16>(v3 + 2) << 16) ^ 0x80000000;
        v29 = (s32)(((f64)(s32)(((u32)(s64)(v27)) ^ 0x80000000)) / 360.0);
        rot_x_matrix(v29, P(&t->at<u8>(88)));
        v4 = t->at<u32>(256);
        v30 = (mem<s16>(v4 + 4) << 16) ^ 0x80000000;
        v31 = (s32)(((f64)(s32)(((u32)(s64)(v30)) ^ 0x80000000)) / 360.0);
        rot_y_matrix((s16)(u16)(s64)(v31), P(&t->at<u8>(88)));
        v5 = 0.0f;
        t->at<f32>(232) = t->at<f32>(44);
        t->at<f32>(236) = t->at<f32>(48);
        t->at<f32>(240) = t->at<f32>(52);
        t->at<f32>(44) = v5;
        t->at<f32>(48) = v5;
        t->at<f32>(52) = v5;
        t->at<u16>(252) = P(mem<u16>(t->at<u32>(256)));
        if ( t->at<u16>(252) )
        {
          t->at<f32>(220) = v5;
          v31 = rnd(3) ^ 0x80000000;
          t->at<f32>(224) = (f64)(s32)(((u32)(s64)(v31)) ^ 0x80000000);
          v30 = (u32)((-3 * (rnd(3) + 30)) ^ 0x80000000);
          t->at<f32>(228) = (f64)(s32)(((u32)(s64)(v30)) ^ 0x80000000);
          v8 = rnd(10);
          v7 = 0.2f;
          t->at<u32>(32) = P(v8 + 30);
        }
        else
        {
          t->at<f32>(220) = v5;
          t->at<f32>(224) = v5;
          v31 = (-(game_rand() % 10 + 23) / 2) ^ 0x80000000;
          t->at<f32>(228) = (f64)(s32)(((u32)(s64)(v31)) ^ 0x80000000);
          v6 = game_rand();
          v7 = 0.1f;
          t->at<u32>(32) = P(v6 % 45 + 30);
        }
        t->at<f32>(244) = v7;
        t->at<u16>(216) = P(get_set_no(P((gc<u8>(0x803822C0))), t->at<u16>(40)));
        v9 = game_rand();
        v10 = 2.0f;
        t->at<u16>(248) = P(v9 % 360);
        t->at<f32>(56) = v10;
        t->at<u16>(250) = 100;
        ++t->at<u8>(24);
      }
      goto LABEL_28;
    }
    --mem<u16>(a1 + 254);
    if ( mem<u16>(a1 + 252) )
    {
      v12 = mem<u32>(a1 + 32);
      mem<u32>(a1 + 32) = P(v12 - 1);
      if ( v12 <= 0 )
        goto LABEL_10;
      if ( mem<s32>(a1 + 32) > 20 )
      {
        a1 = P((u32)mem<s16>(a1 + 250));
        if ( (s32)a1 >= 60 )
        {
          v16 = t->at<s16>(254);
          if ( v16 > 30 )
          {
            t->at<u16>(250) = P((u16)a1 - 4);
          }
          else if ( (s32)a1 >= 3 * (30 - v16) )
          {
            t->at<u16>(250) = P((u16)a1 - 2);
          }
        }
      }
      else
      {
        a1 = P((u32)mem<s16>(a1 + 250));
        v13 = 0.95f;
        v14 = 0.1f;
        t->at<u16>(250) = P((u16)a1 + 2);
        v15 = 1.05f;
        t->at<f32>(228) = t->at<f32>(228) * (f32)v13;
        t->at<f32>(224) = t->at<f32>(224) - (f32)v14;
        t->at<f32>(244) = t->at<f32>(244) * (f32)v15;
        if ( t->at<s16>(250) >= 100 )
          t->at<u16>(250) = 100;
      }
    }
    else
    {
      v11 = mem<u32>(a1 + 32);
      mem<u32>(a1 + 32) = P(v11 - 1);
      if ( v11 <= 0 )
      {
LABEL_10:
        kill_task(P(a1));
        goto LABEL_30;
      }
      if ( mem<s32>(a1 + 32) > 35 )
      {
        a1 = P((u32)mem<s16>(a1 + 250));
        if ( (s32)a1 >= 80 )
          t->at<u16>(250) = P((u16)a1 - 10);
      }
      else
      {
        a1 = P((u32)mem<s16>(a1 + 250));
        t->at<u16>(250) = P((u16)a1 + 3);
        if ( t->at<s16>(250) >= 100 )
          t->at<u16>(250) = 100;
      }
    }
    t->at<f32>(44) = t->at<f32>(44) + t->at<f32>(220);
    t->at<f32>(48) = t->at<f32>(48) + t->at<f32>(224);
    t->at<f32>(52) = t->at<f32>(52) + t->at<f32>(228);
    t->at<f32>(56) = t->at<f32>(56) + t->at<f32>(244);
    if ( t->at<u16>(252) )
      t->at<f32>(224) = t->at<f32>(224) - 0.01f;
    else
      t->at<f32>(224) = t->at<f32>(224) - 0.5f;
  }
LABEL_28:
  if ( t->at<u8>(24) )
  {
    set_vector3d(P((u8*)v26), t->at<f32>(44), t->at<f32>(48), t->at<f32>(52));
    rot_vect(P((u8*)v26), P((u8*)v26), P(&t->at<u8>(88)));
    v17 = t->at<f32>(56);
    v18 = set_rgba(P(mem<u32>(t->at<u32>(256) + 8)), t->at<u16>(250));
    v19 = 20 * t->at<s16>(216);
    v31 = (t->at<s16>(248) << 16) ^ 0x80000000;
    v20 = (f32)(v26[0] + t->at<f32>(232));
    v21 = mem<u16>(gc<u8>(0x803822C0) + 1 * (v19 + 2));
    v22 = (f32)(v26[1] + t->at<f32>(236));
    v23 = (f32)(v26[2] + t->at<f32>(240));
    v30 = (s32)(((f64)(s32)(((u32)(s64)(v31)) ^ 0x80000000)) / 360.0);
    disp_sprite3d2(v20, v22, v23, 0, v30, v21, 0, v17, v17, v18);
  }
LABEL_30:
  return;
}

// 8017F360 eparts760_move__FP7task_st
void eparts760_move(task_st* t) {
    u8* v6 = nullptr;
    u8* v7 = nullptr;
    s32 v8 = 0;
    s32 v9 = 0;
    char* v10 = nullptr;
    s32 v11 = 0;
    f64 v14 = 0;
    f64 v16 = 0;
    f64 v17 = 0;
    f64 v18 = 0;
    f64 v19 = 0;
    s8 v20 = 0;
    f64 v21 = 0;
    f64 v22 = 0;
    s16 v23 = 0;
    f64 v24 = 0;
    u32 v25 = 0;
    u8* v26 = nullptr;
    s32 v27 = 0;
    f64 v29 = 0;
    u8* v30 = nullptr;
    f64 v31 = 0;
    s32 v32 = 0;
    f64 v33 = 0;
    f64 v35 = 0;
    u8* v36 = nullptr;
    f64 v37 = 0;
    s32 v38 = 0;
    u8* v40 = nullptr;
    f64 v41 = 0;
    s32 v42 = 0;
    f64 v43 = 0;
    f64 v44 = 0;
    f64 v45 = 0;
    f64 v46 = 0;
    f64 v47 = 0;
    f64 v48 = 0;
    f64 v50 = 0;
    u8* v51 = nullptr;
    f64 v52 = 0;
    s32 v53 = 0;
    u8* v55 = nullptr;
    f64 v56 = 0;
    f64 v57 = 0;
    s32 v58 = 0;
    u8* v59 = nullptr;
    s32 i = 0;
    f64 v61 = 0;
    s32 v62 = 0;
    f64 v63 = 0;
    u32 v64 = 0;
    u32 v65 = 0;
    f64 v71 = 0;
    f64 v72 = 0;
    f64 v73 = 0;
    f64 v74 = 0;
    f64 v75 = 0;
    f64 v76 = 0;
    f64 v77 = 0;
    f64 v78 = 0;
    f64 v79 = 0;
    f64 v80 = 0;
    f64 v81 = 0;
    f64 v82 = 0;
    f64 v83 = 0;
    f64 v84 = 0;
    f64 v85 = 0;
    f64 v86 = 0;
    f64 v87 = 0;
    f64 v88 = 0;
    f64 v89 = 0;
    f64 v90 = 0;
    f64 v91 = 0;
    f64 v92 = 0;
    f64 v93 = 0;
    f64 v94 = 0;
    f64 v95 = 0;
    f64 v96 = 0;
    f64 v97 = 0;
    f64 v98 = 0;
    f64 v99 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  if ( g_dispMode != 3 )
  {
    v6 = P(a1 + 24);
    v7 = P(mem<u32>(a1 + 200));
    v8 = mem<u32>(a1 + 12);
    v9 = (s8)*v7;
    v10 = P((char*)gc<u8>(0x803825C8) + 28 * v9);
    if ( *v7 )
    {
      v26 = P(&t->at<u8>(24));
      if ( !g_pauseCount )
      {
        v27 = (s8)*v6;
        if ( v27 == 1 )
        {
          do_seq2(P(&t->at<u8>(216)));
          do_seq(P(v6 + 216));
          if ( at<u16>(v6, 198) )
            *v6 = 2;
          v40 = P(v6);
          v41 = 100.0f;
          v42 = 0;
          v43 = 65536.0f;
          v44 = 360.0;
          do
          {
            v82 = at<s16>(v40, 256) ^ 0x80000000;
            v91 = static_cast<s16>(t->at<u32>(232) >> 16) ^ 0x80000000;
            t->at<f32>(60) = (f32)((f64)(s32)(((u32)(s64)(v91)) ^ 0x80000000)) * (f32)((f32)((f64)(s32)(((u32)(s64)(v82)) ^ 0x80000000)) / (f32)v41);
            v74 = at<s16>(v40, 256) ^ 0x80000000;
            v77 = t->at<s16>(204) ^ 0x80000000;
            v45 = get_cos((s32)((f32)((f32)v43 * (f32)((f32)((f64)(s32)(((u32)(s64)(v77)) ^ 0x80000000)) * (f32)((f32)((f64)(s32)(((u32)(s64)(v74)) ^ 0x80000000)) / (f32)v41))) / v44));
            at<f32>(v40, 240) = ppc_fmadds(t->at<f32>(60), (f32)v45, at<f32>(v40, 240));
            v92 = at<s16>(v40, 256) ^ 0x80000000;
            v71 = t->at<s16>(204) ^ 0x80000000;
            v46 = get_sin((s32)((f32)((f32)v43 * (f32)((f32)((f64)(s32)(((u32)(s64)(v71)) ^ 0x80000000)) * (f32)((f32)((f64)(s32)(((u32)(s64)(v92)) ^ 0x80000000)) / (f32)v41))) / v44));
            at<f32>(v40, 248) = ppc_fmadds(t->at<f32>(60), (f32)v46, at<f32>(v40, 248));
            v47 = at<f32>(v40, 240);
            if ( mem<f32>(reinterpret_cast<u8*>(v10) + 4) >= v47 || v47 >= mem<f32>(reinterpret_cast<u8*>(v10) + 12) || (v48 = at<f32>(v40, 248), mem<f32>(reinterpret_cast<u8*>(v10) + 8) >= v48) || v48 >= mem<f32>(reinterpret_cast<u8*>(v10) + 16) )
            {
              *v26 = 2;
            }
            ++v42;
            v40 += 20;
          }
          while ( v42 < 10 );
        }
        else if ( v27 >= 1 )
        {
          if ( v27 < 3 )
          {
            if ( v9 == 2 )
            {
              v96 = rnd(5) ^ 0x80000000;
              t->at<f32>(44) = 2000.0f * (f32)((f64)(s32)(((u32)(s64)(v96)) ^ 0x80000000));
              v93 = rnd(2) ^ 0x80000000;
              t->at<f32>(48) = ppc_fmadds(1000.0f, (f32)((f64)(s32)(((u32)(s64)(v93)) ^ 0x80000000)), 8000.0f);
              t->at<f32>(52) = ppc_fmadds(2000.0f, (f32)((f64)(s32)(rnd(5))), 10000.0f);
              v83 = (game_rand() % 300) ^ 0x80000000;
              t->at<f32>(56) = 2.0f + (f32)((f32)((f64)(s32)(((u32)(s64)(v83)) ^ 0x80000000)) / 100.0f);
              t->at<u16>(204) = P(mem<u16>(reinterpret_cast<u8*>(v10) + 24));
              set_seq2(P((gc<u8>(0x80382378))), P(&t->at<u8>(216)));
              set_seq(P((gc<u8>(0x803824C8))), P(&t->at<u8>(240)));
              v55 = P(&t->at<u8>(24));
              v56 = 100.0f;
              v57 = 360.0;
              v58 = 0;
              do
              {
                at<u16>(v55, 256) = P(rnd(5) + 100);
                v97 = at<s16>(v55, 256) ^ 0x80000000;
                at<f32>(v55, 252) = t->at<f32>(56) * (f32)((f32)((f64)(s32)(((u32)(s64)(v97)) ^ 0x80000000)) / (f32)v56);
                v94 = rnd(2000) ^ 0x80000000;
                at<f32>(v55, 240) = t->at<f32>(44) + (f32)((f64)(s32)(((u32)(s64)(v94)) ^ 0x80000000));
                at<f32>(v55, 244) = t->at<f32>(48) + (f32)((f64)(s32)((game_rand() % 1000)));
                v84 = rnd(2000) ^ 0x80000000;
                at<f32>(v55, 248) = t->at<f32>(52) + (f32)((f64)(s32)(((u32)(s64)(v84)) ^ 0x80000000));
                ++v58;
                v79 = ((game_rand() % 360) << 16) ^ 0x80000000;
                at<u16>(v55, 258) = P((s32)(((f64)(s32)(((u32)(s64)(v79)) ^ 0x80000000)) / v57));
                v55 += 20;
              }
              while ( v58 < 10 );
            }
            else if ( v9 == 1 )
            {
              t->at<f32>(44) = (f64)(s32)((rnd(10000) - 5000));
              t->at<f32>(48) = -50.0f - (f32)((f64)(s32)((2000 * (game_rand() % 3))));
              t->at<f32>(52) = 20000.0f + (f32)((f64)(s32)(rnd(20000)));
              t->at<f32>(56) = 2.0f + (f32)((f32)((f64)(s32)((game_rand() % 300))) / 100.0f);
              t->at<u16>(204) = -70;
              set_seq2(P((gc<u8>(0x80382328))), P(&t->at<u8>(216)));
              set_seq(P((gc<u8>(0x803823C8))), P(&t->at<u8>(240)));
              v50 = 100.0f;
              v51 = P(&t->at<u8>(24));
              v52 = 360.0;
              v53 = 0;
              do
              {
                at<u16>(v51, 256) = P(rnd(20) + 100);
                v95 = at<s16>(v51, 256) ^ 0x80000000;
                at<f32>(v51, 252) = t->at<f32>(56) * (f32)((f32)((f64)(s32)(((u32)(s64)(v95)) ^ 0x80000000)) / (f32)v50);
                at<f32>(v51, 240) = t->at<f32>(44) + (f32)((f64)(s32)((game_rand() % 5000)));
                at<f32>(v51, 244) = t->at<f32>(48) - (f32)((f64)(s32)((game_rand() % 2000)));
                at<f32>(v51, 248) = t->at<f32>(52) + (f32)((f64)(s32)((game_rand() % 5000)));
                ++v53;
                v78 = ((game_rand() % 360) << 16) ^ 0x80000000;
                at<u16>(v51, 258) = P((s32)(((f64)(s32)(((u32)(s64)(v78)) ^ 0x80000000)) / v52));
                v51 += 20;
              }
              while ( v53 < 10 );
            }
            t->at<u16>(222) = 0;
            *v26 = 1;
          }
        }
        else if ( v27 >= 0 )
        {
          if ( v9 == 2 )
          {
            v89 = rnd(10000) ^ 0x80000000;
            v33 = 6000.0f;
            t->at<f32>(44) = (f64)(s32)(((u32)(s64)(v89)) ^ 0x80000000);
            t->at<f32>(48) = v33;
            t->at<f32>(52) = (f64)(s32)(rnd(10000));
            v76 = (game_rand() % 300) ^ 0x80000000;
            t->at<f32>(56) = 2.0f + (f32)((f32)((f64)(s32)(((u32)(s64)(v76)) ^ 0x80000000)) / 100.0f);
            t->at<u16>(204) = P(mem<u16>(reinterpret_cast<u8*>(v10) + 24));
            set_seq2(P((gc<u8>(0x80382378))), P(&t->at<u8>(216)));
            set_seq(P((gc<u8>(0x803824C8))), P(&t->at<u8>(240)));
            v35 = 100.0f;
            v36 = P(&t->at<u8>(24));
            v37 = 360.0;
            v38 = 0;
            do
            {
              at<u16>(v36, 256) = P(rnd(20) + 100);
              v90 = at<s16>(v36, 256) ^ 0x80000000;
              at<f32>(v36, 252) = t->at<f32>(56) * (f32)((f32)((f64)(s32)(((u32)(s64)(v90)) ^ 0x80000000)) / (f32)v35);
              at<f32>(v36, 240) = t->at<f32>(44);
              at<f32>(v36, 244) = t->at<f32>(48);
              at<f32>(v36, 248) = t->at<f32>(52);
              ++v38;
              v81 = ((game_rand() % 360) << 16) ^ 0x80000000;
              at<u16>(v36, 258) = P((s32)(((f64)(s32)(((u32)(s64)(v81)) ^ 0x80000000)) / v37));
              v36 += 20;
            }
            while ( v38 < 10 );
          }
          else if ( v9 == 1 )
          {
            t->at<f32>(44) = (f64)(s32)((rnd(10000) - 5000));
            t->at<f32>(48) = -50.0f - (f32)((f64)(s32)((2000 * (game_rand() % 3))));
            t->at<f32>(52) = 20000.0f + (f32)((f64)(s32)(rnd(20000)));
            t->at<f32>(56) = 2.0f + (f32)((f32)((f64)(s32)((game_rand() % 300))) / 100.0f);
            t->at<u16>(204) = -70;
            set_seq2(P((gc<u8>(0x80382328))), P(&t->at<u8>(216)));
            set_seq(P((gc<u8>(0x803823C8))), P(&t->at<u8>(240)));
            v29 = 100.0f;
            v30 = P(&t->at<u8>(24));
            v31 = 360.0;
            v32 = 0;
            do
            {
              at<u16>(v30, 256) = P(rnd(20) + 100);
              v88 = at<s16>(v30, 256) ^ 0x80000000;
              at<f32>(v30, 252) = t->at<f32>(56) * (f32)((f32)((f64)(s32)(((u32)(s64)(v88)) ^ 0x80000000)) / (f32)v29);
              at<f32>(v30, 240) = t->at<f32>(44) + (f32)((f64)(s32)((game_rand() % 5000)));
              at<f32>(v30, 244) = t->at<f32>(48) - (f32)((f64)(s32)((game_rand() % 2000)));
              at<f32>(v30, 248) = t->at<f32>(52) + (f32)((f64)(s32)((game_rand() % 5000)));
              ++v32;
              v73 = ((game_rand() % 360) << 16) ^ 0x80000000;
              at<u16>(v30, 258) = P((s32)(((f64)(s32)(((u32)(s64)(v73)) ^ 0x80000000)) / v31));
              v30 += 20;
            }
            while ( v32 < 10 );
          }
          ++*v26;
        }
      }
      v59 = P(&t->at<u8>(24));
      for ( i = 0; i < 10; ++i )
      {
        a1 = P(t->at<u32>(12));
        if ( mem<u32>(a1 + 16) )
        {
          v61 = get_sqrt((f32)ppc_fmadds((f32)(G<f32>(0x804A4100) - at<f32>(v59, 240)), (f32)(G<f32>(0x804A4100) - at<f32>(v59, 240)), (f32)((f32)(G<f32>(0x804A4108) - at<f32>(v59, 248)) * (f32)(G<f32>(0x804A4108) - at<f32>(v59, 248)))));
          if ( *v7 == 1 )
          {
            if ( v61 > 5000.0f )
            {
              if ( v61 > 10000.0f )
                v62 = set_loword(v62, t->at<u16>(236));
              else
                v62 = (s32)(f32)ppc_fmadds(10.0f, (f32)((f32)(10000.0f - (f32)v61) / 5000.0f), 90.0f);
            }
            else
            {
              v62 = set_loword(v62, 100);
            }
          }
          else
          {
            v62 = set_loword(v62, t->at<u16>(236));
          }
          v63 = at<f32>(v59, 252);
          if ( at<s16>(v59, 256) <= 100 )
          {
            v65 = set_rgba(P(mem<u32>(reinterpret_cast<u8*>(v10) + 20)), v62);
            v99 = t->at<s16>(228) ^ 0x80000000;
            disp_sprite3d2( at<f32>(v59, 240), at<f32>(v59, 244), at<f32>(v59, 248), 0, at<u16>(v59, 258), 65, t->at<u16>(250), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v99)) ^ 0x80000000)) / 100.0f) * (f32)v63), (f32)((f32)((f32)((f64)(s32)(t->at<s16>(230))) / 100.0f) * (f32)v63), v65);
          }
          else
          {
            v64 = set_rgba(P(mem<u32>(reinterpret_cast<u8*>(v10) + 20)), v62);
            v98 = t->at<s16>(228) ^ 0x80000000;
            disp_sprite3d2( at<f32>(v59, 240), at<f32>(v59, 244), at<f32>(v59, 248), 0, at<u16>(v59, 258), 42, 0, (f32)(2.0f * (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v98)) ^ 0x80000000)) / 100.0f) * (f32)v63)), (f32)(2.0f * (f32)((f32)((f32)((f64)(s32)(t->at<s16>(230))) / 100.0f) * (f32)v63)), v64);
          }
        }
        v59 += 20;
      }
    }
    else
    {
      if ( !g_pauseCount )
      {
        if ( *v6 == 1 )
        {
          do_seq2(P(&t->at<u8>(260)));
          if ( t->at<u16>(266) )
            goto LABEL_8;
          v85 = t->at<s16>(276) ^ 0x80000000;
          t->at<f32>(252) = (f32)((f64)(s32)(((u32)(s64)(v85)) ^ 0x80000000)) * t->at<f32>(256);
          if ( mem<u16>(v8 + 42) == 64 )
          {
            v18 = 0.5f;
            t->at<f32>(48) = -700.0f;
            t->at<f32>(44) = ppc_fnmsubs((f32)v18, (f32)(t->at<f32>(252) * mem<f32>(&G<s32>(0x804A40A0))), t->at<f32>(44));
            t->at<f32>(52) = ppc_fnmsubs((f32)v18, (f32)(t->at<f32>(252) * mem<f32>(&G<s32>(0x804A40C0))), t->at<f32>(52));
          }
          else
          {
            clg_floor_check(t->at<f32>(44), t->at<f32>(52), P(&t->at<u8>(48)), nullptr, nullptr);
            t->at<f32>(48) = -500.0f;
            v86 = (t->at<s16>(242) << 16) ^ 0x80000000;
            v14 = get_cos((s32)(((f64)(s32)(((u32)(s64)(v86)) ^ 0x80000000)) / 360.0));
            v16 = 360.0;
            t->at<f32>(44) = ppc_fmadds(t->at<f32>(252), (f32)v14, t->at<f32>(44));
            t->at<f32>(232) = t->at<f32>(232) + mem<f32>(v10);
            v75 = (t->at<s16>(242) << 16) ^ 0x80000000;
            v17 = get_sin((s32)(((f64)(s32)(((u32)(s64)(v75)) ^ 0x80000000)) / v16));
            t->at<f32>(52) = ppc_fmadds(t->at<f32>(252), (f32)v17, t->at<f32>(52));
          }
          v19 = get_sqrt((f32)ppc_fmadds((f32)(G<f32>(0x804A4100) - t->at<f32>(44)), (f32)(G<f32>(0x804A4100) - t->at<f32>(44)), (f32)((f32)(G<f32>(0x804A4108) - t->at<f32>(52)) * (f32)(G<f32>(0x804A4108) - t->at<f32>(52)))));
          if ( v19 > 3000.0f || t->at<u8>(28) )
          {
            if ( v19 >= 10000.0f && t->at<u8>(28) == 1 )
              t->at<u8>(28) = 0;
          }
          else
          {
            t->at<u8>(28) = 1;
            t->at<u8>(26) = P(t->at<u16>(280));
          }
          if ( t->at<u8>(28) == 1 )
          {
            v20 = t->at<u8>(26) + 10;
            t->at<u8>(26) = P(v20);
            if ( v20 > 100 )
              t->at<u8>(26) = 100;
          }
          v21 = t->at<f32>(44);
          if ( mem<f32>(reinterpret_cast<u8*>(v10) + 4) >= v21 || v21 >= mem<f32>(reinterpret_cast<u8*>(v10) + 12) || (v22 = t->at<f32>(52), mem<f32>(reinterpret_cast<u8*>(v10) + 8) >= v22) || v22 >= mem<f32>(reinterpret_cast<u8*>(v10) + 16) )
          {
            if ( mem<u16>(v8 + 42) != 64 )
            {
LABEL_8:
              kill_task(P(t));
              goto LABEL_77;
            }
          }
        }
        else if ( !*v6 )
        {
          v11 = rnd(20);
          t->at<f32>(256) = (f32)((f64)(s32)((v11 + 100))) / 100.0f;
          t->at<f32>(232) = t->at<f32>(48);
          v72 = mem<s16>(reinterpret_cast<u8*>(v10) + 24) ^ 0x80000000;
          t->at<u16>(242) = P((s32)(f32)((f32)((f64)(s32)(((u32)(s64)(v72)) ^ 0x80000000)) * t->at<f32>(256)));
          t->at<f32>(56) = 2.0f + (f32)((f32)((f64)(s32)((game_rand() % 300))) / 100.0f);
          v80 = ((game_rand() % 360) << 16) ^ 0x80000000;
          t->at<u16>(244) = P((s32)(((f64)(s32)(((u32)(s64)(v80)) ^ 0x80000000)) / 360.0));
          set_seq2(P((gc<u8>(0x803822D8))), P(&t->at<u8>(260)));
          ++*v6;
        }
      }
      a1 = P(t->at<u32>(12));
      if ( mem<u32>(a1 + 16) )
      {
        if ( t->at<u8>(28) == 1 )
          v23 = (s8)t->at<u8>(26);
        else
          v23 = t->at<u16>(280);
        v24 = t->at<f32>(56);
        v25 = set_rgba(P(mem<u32>(reinterpret_cast<u8*>(v10) + 20)), v23);
        v87 = t->at<s16>(272) ^ 0x80000000;
        disp_sprite3d2( t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 0, t->at<u16>(244), 55, t->at<u16>(294), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v87)) ^ 0x80000000)) / 100.0f) * (f32)v24), (f32)((f32)((f32)((f64)(s32)(t->at<s16>(274))) / 100.0f) * (f32)v24), v25);
      }
    }
  }
LABEL_77:
  return;
}
