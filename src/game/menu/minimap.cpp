// minimap.o: draft translation, see work/tools/dec2cpp.py.
#include "game/menu/menu.h"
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

// 8006A92C block_parts_line__FP7task_st
void block_parts_line(task_st* t) {
    s32 v3 = 0;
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

  if ( mem<s8>(t->at<u32>(92)) == -1 )
    return kill_task(P(t));
  if ( g_stage == 4 && g_area == 7 )
  {
    v3 = mem<s16>(t->at<u32>(84) + 2);
    if ( (u16)v3 )
    {
      if ( v3 >= 20 )
      {
        if ( !check_flag(v3 + 1418) )
          return kill_task(P(t));
      }
      else if ( !check_flag(v3 + 1416) )
      {
        return kill_task(P(t));
      }
    }
  }
  else
  {
    v4 = 0;
    v5 = 0;
    v6 = mem<s16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (16 * g_stage + 92) + 2 * (mem<s16>(t->at<u32>(84) + 2)));
    v7 = 2;
    do
    {
      if ( ((v6 >> v5) & 1) != 0 )
        ++v4;
      v8 = v5 + 1;
      if ( ((v6 >> v8) & 1) != 0 )
        ++v4;
      v9 = v8 + 1;
      if ( ((v6 >> v9) & 1) != 0 )
        ++v4;
      v10 = v9 + 1;
      if ( ((v6 >> v10) & 1) != 0 )
        ++v4;
      v11 = v10 + 1;
      if ( ((v6 >> v11) & 1) != 0 )
        ++v4;
      v12 = v11 + 1;
      if ( ((v6 >> v12) & 1) != 0 )
        ++v4;
      v13 = v12 + 1;
      if ( ((v6 >> v13) & 1) != 0 )
        ++v4;
      v14 = v13 + 1;
      if ( ((v6 >> v14) & 1) != 0 )
        ++v4;
      v5 = v14 + 1;
      --v7;
    }
    while ( v7 );
    if ( !v4 )
      return kill_task(P(t));
  }
  unit_matrix(P(&t->at<u8>(36)));
  trans_matrix( (f32)(t->at<f32>(24) + mem<f32>(t->at<u32>(88) + 20)), (f32)(t->at<f32>(28) + mem<f32>(t->at<u32>(88) + 24)), (f32)(t->at<f32>(32) + mem<f32>(t->at<u32>(88) + 28)), P(&t->at<u8>(36)));
  return disp_free_polyline(P(&t->at<u8>(96)), 1, P(&t->at<u8>(36)), 3, 7, 18);
}

// 8006AB28 block_parts_player__FP7task_st
void block_parts_player(task_st* t) {
    alignas(8) u8 frame_[2912] = {};  // original stack layout
    f32& v19 = *reinterpret_cast<f32*>(frame_ + 8);
    f32& v20 = *reinterpret_cast<f32*>(frame_ + 12);
    f32& v21 = *reinterpret_cast<f32*>(frame_ + 16);
    f32& v22 = *reinterpret_cast<f32*>(frame_ + 20);
    f32& v23 = *reinterpret_cast<f32*>(frame_ + 24);
    MATRIX (&v24)[60] = *reinterpret_cast<MATRIX (*)[60]>(frame_ + 28);
    s32 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    s32 result = 0;
    u32* v8 = nullptr;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    f64 v15 = 0;
    u64 v16 = 0;

  v4 = t->at<u32>(12);
  v5 = 0.0f;
  v6 = 24.0f;
  v20 = 0.0f;
  v19 = 0.0f;
  if ( mem<s8>(t->at<u32>(104)) == -1 )
  {
    kill_task(P(t));
  }
  else
  {
    if ( !mem<u8>(v4 + 25) )
    {
      v6 = 16.0f;
      v5 = 10.0f;
    }
    v23 = 0.0f;
    v22 = 0.0f;
    v21 = 0.0f;
    v8 = P(t->at<u32>(36));
    v9 = mem<u32>(v8 + (1));
    t->at<u32>(40) = P(mem<u32>(v8));
    t->at<u32>(44) = P(v9);
    v10 = mem<u32>(v8 + (3));
    t->at<u32>(48) = P(mem<u32>(v8 + (2)));
    t->at<u32>(52) = P(v10);
    v11 = mem<u32>(v8 + (5));
    t->at<u32>(56) = P(mem<u32>(v8 + (4)));
    t->at<u32>(60) = P(v11);
    v12 = mem<u32>(v8 + (7));
    t->at<u32>(64) = P(mem<u32>(v8 + (6)));
    t->at<u32>(68) = P(v12);
    v13 = mem<u32>(v8 + (9));
    t->at<u32>(72) = P(mem<u32>(v8 + (8)));
    t->at<u32>(76) = P(v13);
    v14 = mem<u32>(v8 + (11));
    t->at<u32>(80) = P(mem<u32>(v8 + (10)));
    t->at<u32>(84) = P(v14);
    unit_matrix(P(v24));
    mul_matrix(P(&t->at<u8>(40)), P(v24), P(&t->at<u8>(40)));
    rot_trans_vect(P((u8*)&v21), P((u8*)&v21), P(&t->at<u8>(40)));
    result = get2d_adr(P(&v20), P(&v19), v21, v22, v23);
    v15 = 20.0f;
    t->at<f32>(108) = (f32)-v6 + v20;
    t->at<f32>(112) = (f32)v5 + (f32)((f32)((f32)-v6 + v19) - (f32)v15);
    t->at<f32>(132) = (f32)v6 + v20;
    t->at<f32>(136) = (f32)v5 + (f32)((f32)((f32)-v6 + v19) - (f32)v15);
    t->at<f32>(156) = (f32)-v6 + v20;
    t->at<f32>(160) = (f32)v5 + (f32)((f32)((f32)v6 + v19) - (f32)v15);
    t->at<f32>(180) = (f32)v6 + v20;
    t->at<f32>(184) = (f32)v5 + (f32)((f32)((f32)v6 + v19) - (f32)v15);
    if ( !mem<u32>(v4 + 40) )
    {
      v16 = name2id("BLOC_01E");
      disp_free_sprite(P(&t->at<u8>(108)), 1, v16, 18, 4);
    }
  }
  return;
}

// 8006AD30 make_block_parts_player__FP6MATRIXPcP7task_st
f32 make_block_parts_player(u8* a1, const char* a2, task_st* t) {
    u8* task__FPFP7task_st_vP7task_stUl = nullptr;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;

  task__FPFP7task_st_vP7task_stUl = P((u8*)make_task( block_parts_player, P(t), 0x2429FFF7u));
  if ( task__FPFP7task_st_vP7task_stUl )
  {
    mem<u32>(task__FPFP7task_st_vP7task_stUl + 104) = P(a2);
    v7 = -64.0f;
    mem<u32>(task__FPFP7task_st_vP7task_stUl + 36) = P(a1);
    v8 = 64.0f;
    mem<u32>(task__FPFP7task_st_vP7task_stUl + 100) = -1;
    v6 = 0.0f;
    mem<u32>(task__FPFP7task_st_vP7task_stUl + 96) = 0;
    v9 = 1.0f;
    mem<f32>(task__FPFP7task_st_vP7task_stUl + 108) = v7;
    mem<f32>(task__FPFP7task_st_vP7task_stUl + 112) = v7;
    mem<f32>(task__FPFP7task_st_vP7task_stUl + 132) = v8;
    mem<f32>(task__FPFP7task_st_vP7task_stUl + 136) = v7;
    mem<f32>(task__FPFP7task_st_vP7task_stUl + 156) = v7;
    mem<f32>(task__FPFP7task_st_vP7task_stUl + 160) = v8;
    mem<f32>(task__FPFP7task_st_vP7task_stUl + 180) = v8;
    mem<f32>(task__FPFP7task_st_vP7task_stUl + 184) = v8;
    mem<f32>(task__FPFP7task_st_vP7task_stUl + 116) = v6;
    mem<u32>(task__FPFP7task_st_vP7task_stUl + 120) = -1;
    mem<f32>(task__FPFP7task_st_vP7task_stUl + 124) = v9;
    mem<f32>(task__FPFP7task_st_vP7task_stUl + 128) = v6;
    mem<f32>(task__FPFP7task_st_vP7task_stUl + 140) = v6;
    mem<u32>(task__FPFP7task_st_vP7task_stUl + 144) = -1;
    mem<f32>(task__FPFP7task_st_vP7task_stUl + 148) = v6;
    mem<f32>(task__FPFP7task_st_vP7task_stUl + 152) = v6;
    mem<f32>(task__FPFP7task_st_vP7task_stUl + 164) = v6;
    mem<u32>(task__FPFP7task_st_vP7task_stUl + 168) = -1;
    mem<f32>(task__FPFP7task_st_vP7task_stUl + 172) = v9;
    mem<f32>(task__FPFP7task_st_vP7task_stUl + 176) = v9;
    mem<f32>(task__FPFP7task_st_vP7task_stUl + 188) = v6;
    mem<u32>(task__FPFP7task_st_vP7task_stUl + 192) = -1;
    mem<f32>(task__FPFP7task_st_vP7task_stUl + 196) = v6;
    mem<f32>(task__FPFP7task_st_vP7task_stUl + 200) = v9;
  }
  return (f32)v6;
}

// 8006AE10 block_parts__FP7task_st
void block_parts(task_st* t) {
    s32 v1 = 0;
    u32 v2 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v8 = 0;
    f64 v9 = 0;
    s32 v10 = 0;
    s16* v11 = nullptr;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    s32 v25 = 0;
    u32 v26 = 0;
    s32 v27 = 0;
    u32 v28 = 0;
    s32 v29 = 0;
    u32 v30 = 0;
    s32 v31 = 0;
    u32 v32 = 0;
    s32 v33 = 0;
    u32 v34 = 0;
    s32 v35 = 0;
    u32 v36 = 0;
    s32 v37 = 0;
    u32 v38 = 0;
    s32 v39 = 0;
    u32 v40 = 0;
    s32 v41 = 0;
    u32 v42 = 0;
    s32 v43 = 0;
    u32 v44 = 0;
    s32 v45 = 0;
    u32 v46 = 0;

  v5 = t->at<u32>(140);
  v6 = 0;
  if ( mem<s8>(v5 + 222) == -1 )
  {
    kill_task(P(t));
    goto LABEL_58;
  }
  v8 = mem<s16>(v5 + 224);
  if ( (v8 & 0x8000u) != 0 )
    v8 = -v8;
  if ( g_stage == 4 && g_area == 7 )
  {
    v9 = 0.25f;
    v10 = mem<s16>(t->at<u32>(136) + 2);
    if ( (u16)v10 )
    {
      if ( v10 >= 20 )
      {
        if ( !check_flag(v10 + 1418) )
          goto LABEL_38;
      }
      else if ( !check_flag(v10 + 1416) )
      {
LABEL_38:
        kill_task(P(t));
        goto LABEL_58;
      }
    }
  }
  else
  {
    v11 = P(t->at<u32>(136));
    v12 = mem<s16>(v11 + (3));
    v9 = 0.5f;
    v13 = mem<s16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (16 * g_stage + 92) + 2 * (mem<s16>(v11 + (1))));
    if ( v12 == -1 )
    {
      v6 = 0;
      v14 = 0;
      v15 = 2;
      do
      {
        if ( ((v13 >> v14) & 1) != 0 )
          ++v6;
        v16 = v14 + 1;
        if ( ((v13 >> v16) & 1) != 0 )
          ++v6;
        v17 = v16 + 1;
        if ( ((v13 >> v17) & 1) != 0 )
          ++v6;
        v18 = v17 + 1;
        if ( ((v13 >> v18) & 1) != 0 )
          ++v6;
        v19 = v18 + 1;
        if ( ((v13 >> v19) & 1) != 0 )
          ++v6;
        v20 = v19 + 1;
        if ( ((v13 >> v20) & 1) != 0 )
          ++v6;
        v21 = v20 + 1;
        if ( ((v13 >> v21) & 1) != 0 )
          ++v6;
        v22 = v21 + 1;
        if ( ((v13 >> v22) & 1) != 0 )
          ++v6;
        v14 = v22 + 1;
        --v15;
      }
      while ( v15 );
    }
    else if ( ((v13 >> v12) & 1) != 0 )
    {
      v6 = 1;
    }
    else if ( ((v13 >> mem<s16>(v11 + (4))) & 1) != 0 )
    {
      v6 = 1;
    }
    if ( !v6 )
      goto LABEL_38;
  }
  v23 = t->at<u32>(140);
  v24 = t->at<u32>(136);
  if ( mem<s16>(v23 + 6) == mem<s16>(v24 + 4) )
  {
    t->at<u32>(148) = P((v8 + 50) | 0xFFC83700);
    t->at<u32>(144) = 0;
  }
  else
  {
    if ( mem<f32>(v23 + 68) == (f32)(mem<f32>(v24 + 16) * 0.5f) )
      t->at<u32>(148) = P((v8 + 50) | 0x37C8FF00);
    else
      t->at<u32>(148) = 1694459135;
    t->at<u32>(144) = 0;
  }
  unit_matrix(P(&t->at<u8>(40)));
  scale_matrix(v9, v9, v9, P(&t->at<u8>(40)));
  trans_matrix( (f32)(t->at<f32>(28) + mem<f32>(t->at<u32>(140) + 20)), (f32)(t->at<f32>(32) + mem<f32>(t->at<u32>(140) + 24)), (f32)(t->at<f32>(36) + mem<f32>(t->at<u32>(140) + 28)), P(&t->at<u8>(40)));
  switch ( mem<u16>(t->at<u32>(136)) )
  {
    case 0:
      { u64 id_ = name2id("M_BLOC00"); v25 = (u32)(id_ >> 32); v26 = (u32)id_; }
      v2 = v26;
      v1 = v25;
      break;
    case 1:
      { u64 id_ = name2id("M_BLOC01"); v27 = (u32)(id_ >> 32); v28 = (u32)id_; }
      v2 = v28;
      v1 = v27;
      break;
    case 2:
      { u64 id_ = name2id("M_BLOC02"); v29 = (u32)(id_ >> 32); v30 = (u32)id_; }
      v2 = v30;
      v1 = v29;
      break;
    case 3:
      { u64 id_ = name2id("M_BLOC03"); v31 = (u32)(id_ >> 32); v32 = (u32)id_; }
      v2 = v32;
      v1 = v31;
      break;
    case 4:
      { u64 id_ = name2id("M_BLOC04"); v33 = (u32)(id_ >> 32); v34 = (u32)id_; }
      v2 = v34;
      v1 = v33;
      break;
    case 5:
      { u64 id_ = name2id("M_BLOC05"); v35 = (u32)(id_ >> 32); v36 = (u32)id_; }
      v2 = v36;
      v1 = v35;
      break;
    case 6:
      { u64 id_ = name2id("M_BLOC06"); v37 = (u32)(id_ >> 32); v38 = (u32)id_; }
      v2 = v38;
      v1 = v37;
      break;
    case 7:
      { u64 id_ = name2id("M_BLOC07"); v39 = (u32)(id_ >> 32); v40 = (u32)id_; }
      v2 = v40;
      v1 = v39;
      break;
    case 8:
      { u64 id_ = name2id("M_BLOC08"); v41 = (u32)(id_ >> 32); v42 = (u32)id_; }
      v2 = v42;
      v1 = v41;
      break;
    case 9:
      { u64 id_ = name2id("M_BLOC09"); v43 = (u32)(id_ >> 32); v44 = (u32)id_; }
      v2 = v44;
      v1 = v43;
      break;
    case 0xA:
      { u64 id_ = name2id("M_BLOC10"); v45 = (u32)(id_ >> 32); v46 = (u32)id_; }
      v2 = v46;
      v1 = v45;
      break;
    default:
      break;
  }
  disp_mdl2(P(&t->at<u8>(40)), ((u64)(v1) << 32 | (u32)(v2)), 0, 3, 19, 0, 0.0f, 0.0f, 0);
  disp_mdl2( P(&t->at<u8>(40)), ((u64)(v1) << 32 | (u32)(v2)), P(t->at<u32>(148)), 3, 18, 0, 0.0f, 0.0f, 0);
LABEL_58:
  return;
}

// 8006B24C entry_blockmini_data__FP13BLOCKMAP_WORKi
f32 entry_blockmini_data(u8* a1, s32 a2) {
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 i = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    f32* v13 = nullptr;
    s32* v14 = nullptr;
    s32 v15 = 0;
    f64 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    char* v19 = nullptr;
    s32* v20 = nullptr;
    s32 v21 = 0;
    f64 v22 = 0;
    char* v24 = nullptr;
    s32* v25 = nullptr;
    s32 v26 = 0;
    s32 v27 = 0;
    f64 v28 = 0;
    s32 v29 = 0;
    f64 v30 = 0;
    s16 v31 = 0;
    f64 v35 = 0;
    f64 v36 = 0;

  v4 = 0;
  v5 = 0;
  if ( g_stage == 10 && at<s16>(a1, 6) >= 20 )
  {
    v6 = mem<u32>(mem<u32>(gc<u8>(0x802BDD08) + 4 * (32 * g_stage + 6)) + 40);
    v7 = mem<u32>(gc<u8>(0x802BDD08) + 4 * (32 * g_stage + 6));
  }
  else
  {
    v8 = mem<u32>(gc<u8>(0x802BDD08) + 4 * (32 * g_stage + at<s16>(a1, 4)));
    v6 = mem<u32>(v8 + 40);
    v7 = v8;
  }
  for ( i = 0; i < mem<s16>(v7 + 44); ++i )
  {
    v10 = mem<u32>(v6);
    if ( mem<u32>(v6) == 2 )
    {
      v17 = mem<u32>(v6 + 4);
      v18 = 0;
      v19 = P((char*)&G<u8>(0x8052F0B8) + v5);
      v20 = P(&(&G<s32>(0x805306D0))[v4]);
      while ( v18 < mem<s16>(v6 + 8) )
      {
        if ( mem<u32>(v17) != 3 && !check_flag(mem<u16>(v17 + 16)) && mem<u32>(v17) != -1 )
        {
          mem<u16>(v19) = 0;
          ++v4;
          v5 += 64;
          mem<u16>(reinterpret_cast<u8*>(v19) + 4) = 0;
          mem<f32>(reinterpret_cast<u8*>(v19) + 8) = mem<f32>(v17 + 4);
          mem<f32>(reinterpret_cast<u8*>(v19) + 12) = mem<f32>(v17 + 8);
          mem<s32>(v20++) = P((s32)v19);
          mem<u16>(reinterpret_cast<u8*>(v19) + 2) = -1;
          v19 += 64;
        }
        ++v18;
        v17 += 20;
      }
    }
    else if ( mem<s32>(v6) >= 2 )
    {
      if ( v10 == 6 )
      {
        v21 = mem<u32>(v6 + 4);
        v22 = 500.0f;
        v24 = P((char*)&G<u8>(0x8052F0B8) + v5);
        v25 = P(&(&G<s32>(0x805306D0))[v4]);
        v26 = 0;
        while ( v26 < mem<s16>(v6 + 8) )
        {
          mem<u16>(v24) = 0;
          v27 = mem<s16>(v21 + 24);
          mem<u16>(reinterpret_cast<u8*>(v24) + 4) = P(v27 != -1 && !check_flag(v27));
          mem<u16>(v24) = 0;
          v28 = get_sin(mem<u16>(v21 + 34) << 14);
          v29 = (s32)(f32)((f32)v22 * (f32)v28);
          v30 = get_cos(mem<u16>(v21 + 34) << 14);
          v35 = v29 ^ 0x80000000;
          ++v4;
          v5 += 64;
          ++v26;
          v36 = (s32)(f32)((f32)v22 * (f32)v30) ^ 0x80000000;
          mem<f32>(reinterpret_cast<u8*>(v24) + 8) = mem<f32>(v21 + 4) + (f32)((f64)(s32)(((u32)(s64)(v35)) ^ 0x80000000));
          v16 = mem<f32>(v21 + 8);
          mem<f32>(reinterpret_cast<u8*>(v24) + 12) = mem<f32>(v21 + 8) + (f32)((f64)(s32)(((u32)(s64)(v36)) ^ 0x80000000));
          v31 = mem<u16>(v21 + 34);
          v21 += 40;
          mem<s32>(v25++) = P((s32)v24);
          mem<u16>(reinterpret_cast<u8*>(v24) + 2) = P(v31);
          v24 += 64;
        }
      }
    }
    else if ( !v10 )
    {
      v11 = mem<u32>(v6 + 4);
      v12 = 0;
      v13 = P((f32*)((char*)&G<u8>(0x8052F0B8) + v5));
      v14 = P(&(&G<s32>(0x805306D0))[v4]);
      while ( v12 < mem<s16>(v6 + 8) )
      {
        mem<u16>(v13) = 0;
        mem<f32>(v13 + (2)) = mem<f32>(v11 + 4);
        mem<f32>(v13 + (3)) = mem<f32>(v11 + 8);
        v15 = mem<u32>(v11 + 28);
        mem<u16>(reinterpret_cast<u8*>(v13) + 4) = P(v15 != -1 && !check_flag(v15));
        mem<u16>(reinterpret_cast<u8*>(v13) + 2) = P(mem<u16>(v11 + 12) == 0x4000);
        mem<s32>(v14) = P((s32)v13);
        v13 += 16;
        ++v14;
        ++v4;
        v5 += 64;
        ++v12;
        v11 += 40;
      }
    }
    v6 += 12;
  }
  return (f32)v16;
}

// 8006B5B0 disp_db_cont__FP13BLOCKMAP_WORK
s32 disp_db_cont(u8* a1) {
    s32 v2 = 0;
    char* v3 = nullptr;
    s32 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    s32 i = 0;
    f32* v8 = nullptr;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    f64 v16 = 0;
    f32* v17 = nullptr;
    s32 v18 = 0;
    s16 v19 = 0;
    u64 v20 = 0;
    s32 result = 0;
    f64 v22 = 0;
    f64 v23 = 0;
    f64 v24 = 0;
    f64 v25 = 0;
    f64 v26 = 0;

  if ( g_stage == 4 && g_area == 7 )
  {
    v2 = 4;
    v3 = P((char*)mem<u32>(gc<u8>(0x802E33E8)));
  }
  else
  {
    v2 = 2;
    v3 = P((char*)mem<u32>(gc<u8>(0x802E3390) + 4 * (2 * g_stage)));
  }
  v4 = a1[1];
  if ( v4 )
  {
    if ( v4 == 1 )
    {
      for ( i = 0; i < at<s16>(a1, 228); ++i )
      {
        v8 = P((f32*)&v3[32 * i]);
        if ( at<s16>(a1, 6) == mem<s16>(reinterpret_cast<u8*>(v8) + 4) && mem<s16>(v8) < 11 )
        {
          v22 = v2 ^ 0x80000000;
          i = 1000;
          v10 = 10.0f;
          v11 = 41800.0f;
          v12 = -31000.0f;
          v24 = v2 ^ 0x80000000;
          v26 = v2 ^ 0x80000000;
          v13 = (f32)((f64)(s32)(((u32)(s64)(v24)) ^ 0x80000000));
          v14 = (f32)((f64)(s32)(((u32)(s64)(v26)) ^ 0x80000000));
          at<f32>(a1, 20) = ppc_fmadds((f32)((f64)(s32)((10 - (s8)a1[2]))), (f32)((f32)((f32)(-3000.0f - (f32)(mem<f32>(v8 + (3)) / (f32)((f64)(s32)(((u32)(s64)(v22)) ^ 0x80000000)))) - at<f32>(a1, 32)) / 10.0f), at<f32>(a1, 32));
          v23 = (10 - (s8)a1[2]) ^ 0x80000000;
          at<f32>(a1, 24) = ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v23)) ^ 0x80000000)), (f32)((f32)((f32)((f32)v11 - (f32)(mem<f32>(v8 + (4)) / (f32)v13)) - at<f32>(a1, 36)) / (f32)v10), at<f32>(a1, 36));
          v25 = (10 - (s8)a1[2]) ^ 0x80000000;
          at<f32>(a1, 28) = ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v25)) ^ 0x80000000)), (f32)((f32)((f32)((f32)v12 - (f32)(mem<f32>(v8 + (5)) / (f32)v14)) - at<f32>(a1, 40)) / (f32)v10), at<f32>(a1, 40));
        }
      }
    }
  }
  else if ( g_stage == 4 && g_area == 7 )
  {
    v5 = 50000.0f;
    at<f32>(a1, 20) = mem<f32>(gc<u8>(0x802EF468));
    at<f32>(a1, 24) = mem<f32>(gc<u8>(0x802EF46C));
    at<f32>(a1, 28) = v5;
  }
  else
  {
    v6 = 50000.0f;
    at<f32>(a1, 20) = mem<f32>(gc<u8>(0x802EF3F0) + 4 * (3 * g_stage - 3));
    at<f32>(a1, 24) = mem<f32>(gc<u8>(0x802EF3F0) + 4 * (3 * g_stage - 2));
    at<f32>(a1, 28) = v6;
  }
  if ( a1[1] == 1 )
  {
    v15 = 0.0f;
    v16 = 1000.0f;
  }
  else if ( g_stage == 4 && g_area == 7 )
  {
    v15 = mem<f32>(gc<u8>(0x802EF470));
    v16 = (f32)(1000.0f + mem<f32>(gc<u8>(0x802EF470)));
  }
  else
  {
    v17 = P((gc<u8>(0x802EF3F0) + 4 * (3 * g_stage)));
    v15 = mem<f32>(v17 - (1));
    v16 = (f32)(1000.0f + mem<f32>(v17 - (1)));
  }
  if ( (s8)a1[8] > 1 )
    eventeye_on( 0, at<f32>(a1, 44), (f32)(200000.0f + at<f32>(a1, 48)), v15, at<f32>(a1, 56), (f32)(200000.0f + at<f32>(a1, 60)), v16, 10);
  if ( g_stage != 4 || g_area != 7 )
  {
    disp_sprite(441, 261, 470, 0xFFFFFFC8, 18, 5, nullptr);
    disp_sprite(454, 264, 535, 0xFFFFFFFF, 18, 6, nullptr);
  }
  unit_matrix(P(a1 + 76));
  trans_matrix( at<f32>(a1, 20), (f32)(200000.0f + at<f32>(a1, 24)), (f32)(200000.0f + at<f32>(a1, 28)), P(a1 + 76));
  disp_sprite(447, 86, 534, 0xFFFFFFFF, 18, 6, nullptr);
  disp_sprite(24, 21, 536, 0xFFFFFFFF, 18, 6, nullptr);
  disp_sprite(536, 21, 537, 0xFFFFFFFF, 18, 6, nullptr);
  disp_sprite(0, 0, 533, 0xFFFFFFFF, 17, -1, nullptr);
  v18 = 0;
  v19 = 93;
  do
  {
    v20 = name2id("common");
    disp_mes(457, v19, v20, v18++ + 160, 0, 255, 4);
    v19 += 29;
  }
  while ( v18 < 4 );
  return result;
}

// 8006BA00 disp_block_minimap__FP13BLOCKMAP_WORKi
s32 disp_block_minimap(u8* a1, s32 a2) {
    u32 v2 = 0;
    s32* v6 = nullptr;
    f32* v7 = nullptr;
    s32 i = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    u64 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    f64 v16 = 0;
    f64 v17 = 0;
    f64 v18 = 0;
    s32 v19 = 0;
    u64 v20 = 0;
    f64 v21 = 0;
    f64 v22 = 0;
    f64 v23 = 0;
    f64 v24 = 0;
    f64 v25 = 0;
    s32 v26 = 0;
    u64 v27 = 0;
    s32 v28 = 0;
    s32 v29 = 0;
    s32 result = 0;
    f64 v32 = 0;
    f32 FP31 = 0;

  g_gameDisp2 = 1;
  disp_panel(444, 264, 604, 408, 0x8000u, -2, 12);
  v6 = P(&G<s32>(0x805306D0));
  (&G<s32>(0x805306D0))[0] = 0;
  G<s32>(0x805306D4) = 0;
  G<s32>(0x805306D8) = 0;
  G<s32>(0x805306DC) = 0;
  G<s32>(0x805306E0) = 0;
  G<s32>(0x805306E4) = 0;
  G<s32>(0x805306E8) = 0;
  G<s32>(0x805306EC) = 0;
  G<s32>(0x805306F0) = 0;
  G<s32>(0x805306F4) = 0;
  G<s32>(0x805306F8) = 0;
  G<s32>(0x805306FC) = 0;
  G<s32>(0x80530700) = 0;
  G<s32>(0x80530704) = 0;
  G<s32>(0x80530708) = 0;
  G<s32>(0x8053070C) = 0;
  G<s32>(0x80530710) = 0;
  G<s32>(0x80530714) = 0;
  G<s32>(0x80530718) = 0;
  G<s32>(0x8053071C) = 0;
  G<s32>(0x80530720) = 0;
  G<s32>(0x80530724) = 0;
  G<s32>(0x80530728) = 0;
  G<s32>(0x8053072C) = 0;
  G<s32>(0x80530730) = 0;
  G<s32>(0x80530734) = 0;
  G<s32>(0x80530738) = 0;
  G<s32>(0x8053073C) = 0;
  G<s32>(0x80530740) = 0;
  G<s32>(0x80530744) = 0;
  G<s32>(0x80530748) = 0;
  G<s32>(0x8053074C) = 0;
  entry_blockmini_data(P(a1), a2);
  v7 = P((f32*)&G<u8>(0x8052F938));
  for ( i = 0; i < 32; ++i )
  {
    v9 = mem<s32>(v6);
    if ( mem<s32>(v6) && !mem<u16>(v9) )
    {
      unit_matrix(P((u8*)(v9 + 16)));
      v10 = mem<s32>(v6);
      v11 = mem<s16>(mem<s32>(v6) + 4);
      if ( (u16)v11 )
      {
        switch ( v11 )
        {
          case 1:
            FP31 = 1.0f;
            v2 = at<s16>(a1, 226) | 0xFF404000;
            break;
          case 2:
            FP31 = 1.25f;
            v2 = at<s16>(a1, 226) | 0xFFFF00;
            break;
          case 3:
            FP31 = 1.25f;
            v2 = at<s16>(a1, 226) | 0xFF404000;
            break;
          case 4:
            FP31 = 2.0f;
            v2 = at<s16>(a1, 226) | 0xFFFF00;
            break;
        }
      }
      else
      {
        FP31 = 1.0f;
        v2 = at<s16>(a1, 226) | 0xFFFF00;
      }
      if ( v11 == 4 )
      {
        unit_matrix(P((u8*)(v10 + 16)));
        scale_matrix(2.0f, 2.0f, 2.0f, P((u8*)(mem<s32>(v6) + 16)));
        rot_x_matrix(0x4000, P((u8*)(mem<s32>(v6) + 16)));
        trans_matrix(mem<f32>(mem<s32>(v6) + 8), -100.0f, mem<f32>(mem<s32>(v6) + 12), P((u8*)(mem<s32>(v6) + 16)));
        v12 = name2id("min_map");
        v13 = -1000.0f;
        v14 = 0.0f;
        mem<f32>(v7) = -1000.0f;
        v15 = 0.333f;
        mem<f32>(v7 + (1)) = v13;
        v16 = 1000.0f;
        mem<f32>(v7 + (2)) = v14;
        v17 = 1.0f;
        mem<f32>(v7 + (3)) = bits_f32(0xFFFFFFFFu);
        v18 = 0.666f;
        mem<f32>(v7 + (4)) = v15;
        mem<f32>(v7 + (5)) = v14;
        mem<f32>(v7 + (6)) = v16;
        mem<f32>(v7 + (7)) = v13;
        mem<f32>(v7 + (8)) = v14;
        mem<f32>(v7 + (9)) = bits_f32(0xFFFFFFFFu);
        mem<f32>(v7 + (10)) = v15;
        mem<f32>(v7 + (11)) = v17;
        mem<f32>(v7 + (12)) = v13;
        mem<f32>(v7 + (13)) = v16;
        mem<f32>(v7 + (14)) = v14;
        mem<f32>(v7 + (15)) = bits_f32(0xFFFFFFFFu);
        mem<f32>(v7 + (16)) = v18;
        mem<f32>(v7 + (17)) = v14;
        mem<f32>(v7 + (18)) = v16;
        mem<f32>(v7 + (19)) = v16;
        mem<f32>(v7 + (20)) = v14;
        mem<f32>(v7 + (21)) = bits_f32(0xFFFFFFFFu);
        mem<f32>(v7 + (22)) = v18;
        mem<f32>(v7 + (23)) = v17;
        disp_free_poly(P((u8*)v7), 1, P((u8*)(mem<s32>(v6) + 16)), v12, 3, 6, -18);
      }
      else if ( v11 == 1 || v11 == 3 )
      {
        if ( g_stage == 2 && g_area == 13 )
          v19 = -1500;
        else
          v19 = 0;
        FP31 = -9000.0f;
        v2 = at<s16>(a1, 226) | 0xFF00;
        unit_matrix(P((u8*)(v10 + 16)));
        scale_matrix(1.902f, 1.902f, 1.902f, P((u8*)(mem<s32>(v6) + 16)));
        rot_z_matrix(-16384, P((u8*)(mem<s32>(v6) + 16)));
        rot_x_matrix(0x4000, P((u8*)(mem<s32>(v6) + 16)));
        v32 = v19 ^ 0x80000000;
        trans_matrix( (f32)((f32)((f32)4.503601774854144e15 - (f32)4503601774854144.0) + mem<f32>(mem<s32>(v6) + 8)), -100.0f, (f32)((f32)((f64)(s32)(((u32)(s64)(v32)) ^ 0x80000000)) + mem<f32>(mem<s32>(v6) + 12)), P((u8*)(mem<s32>(v6) + 16)));
        v20 = name2id("min_map");
        v21 = -2000.0f;
        v22 = 0.0f;
        mem<f32>(v7) = -2000.0f;
        v23 = 0.666f;
        mem<f32>(v7 + (1)) = v21;
        v24 = 2000.0f;
        mem<f32>(v7 + (2)) = v22;
        v25 = 1.0f;
        mem<f32>(v7 + (3)) = bits_f32(0xFFFFFFFFu);
        mem<f32>(v7 + (4)) = v23;
        mem<f32>(v7 + (5)) = v22;
        mem<f32>(v7 + (6)) = v24;
        mem<f32>(v7 + (7)) = v21;
        mem<f32>(v7 + (8)) = v22;
        mem<f32>(v7 + (9)) = bits_f32(0xFFFFFFFFu);
        mem<f32>(v7 + (10)) = v23;
        mem<f32>(v7 + (11)) = v25;
        mem<f32>(v7 + (12)) = v21;
        mem<f32>(v7 + (13)) = v24;
        mem<f32>(v7 + (14)) = v22;
        mem<f32>(v7 + (15)) = bits_f32(0xFFFFFFFFu);
        mem<f32>(v7 + (16)) = v25;
        mem<f32>(v7 + (17)) = v22;
        mem<f32>(v7 + (18)) = v24;
        mem<f32>(v7 + (19)) = v24;
        mem<f32>(v7 + (20)) = v22;
        mem<f32>(v7 + (21)) = bits_f32(0xFFFFFFFFu);
        mem<f32>(v7 + (22)) = v25;
        mem<f32>(v7 + (23)) = v25;
        disp_free_poly(P((u8*)v7), 1, P((u8*)(mem<s32>(v6) + 16)), v20, 3, 6, -18);
      }
      else
      {
        v26 = mem<s16>(v10 + 2);
        if ( v26 == 1 || v26 == 3 )
        {
          scale_matrix(FP31, 0.0f, (f32)(2.0f * (f32)FP31), P((u8*)(v10 + 16)));
        }
        else if ( (u16)v26 && v26 != 2 )
        {
          scale_matrix(FP31, 0.0f, FP31, P((u8*)(v10 + 16)));
        }
        else
        {
          scale_matrix((f32)(2.0f * (f32)FP31), 0.0f, FP31, P((u8*)(v10 + 16)));
        }
        trans_matrix(mem<f32>(mem<s32>(v6) + 8), -100.0f, mem<f32>(mem<s32>(v6) + 12), P((u8*)(mem<s32>(v6) + 16)));
        v27 = name2id("cube");
        disp_mdl2(P((u8*)(mem<s32>(v6) + 16)), v27, v2, 3, -17, 0, 0.0f, 0.0f, 0);
      }
    }
    v7 += 24;
    ++v6;
  }
  if ( g_stage == 10 && at<s16>(a1, 6) >= 20 )
  {
    disp_scm(6, i);
  }
  else
  {
    v28 = 0;
    v29 = mem<s16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (16 * g_stage + 92) + 2 * (at<s16>(a1, 4)));
    do
    {
      if ( ((v29 >> v28) & 1) != 0 )
        disp_scm(at<u16>(a1, 4) - 1, v28);
      ++v28;
    }
    while ( v28 < 16 );
  }
  result = disp_db_cont(P(a1));
  return result;
}

// 8006BFB0 blockmap__FP7task_st
void blockmap(task_st* t) {
    alignas(8) u8 frame_[256] = {};  // original stack layout
    s64& v142 = *reinterpret_cast<s64*>(frame_ + 48);
    f64& v143 = *reinterpret_cast<f64*>(frame_ + 56);
    f64& v144 = *reinterpret_cast<f64*>(frame_ + 64);
    f64& v145 = *reinterpret_cast<f64*>(frame_ + 72);
    s64& v146 = *reinterpret_cast<s64*>(frame_ + 80);
    s64& v147 = *reinterpret_cast<s64*>(frame_ + 88);
    u8* v8 = nullptr;
    s16 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    char* v14 = nullptr;
    u32* v15 = nullptr;
    s16 v16 = 0;
    s16 v17 = 0;
    s16 v18 = 0;
    f32* v19 = nullptr;
    char* v20 = nullptr;
    s32 v21 = 0;
    s16 dic2__Fss = 0;
    s16 v23 = 0;
    s16 v24 = 0;
    s16 v25 = 0;
    s32 v26 = 0;
    f64 v27 = 0;
    f64 v28 = 0;
    s32 v29 = 0;
    f32* v30 = nullptr;
    s32 i = 0;
    f64 v32 = 0;
    f64 v33 = 0;
    f64 v34 = 0;
    f64 v35 = 0;
    f64 v36 = 0;
    f64 v37 = 0;
    u8* task__FPFP7task_st_vP7task_stUl = nullptr;
    s32 j = 0;
    f32* v40 = nullptr;
    f64 v41 = 0;
    f64 v42 = 0;
    f64 v43 = 0;
    s32 v44 = 0;
    s32 v45 = 0;
    s32 v46 = 0;
    f32* v47 = nullptr;
    s32 v48 = 0;
    s32 v49 = 0;
    s16 v50 = 0;
    f64 v51 = 0;
    f64 v52 = 0;
    f64 v53 = 0;
    f64 v54 = 0;
    f64 v55 = 0;
    f64 v56 = 0;
    f32* v57 = nullptr;
    f64 v58 = 0;
    f64 v59 = 0;
    f64 v60 = 0;
    s32 v61 = 0;
    s32 v62 = 0;
    u8* v63 = nullptr;
    f64 v64 = 0;
    f64 v65 = 0;
    f64 v66 = 0;
    s32 v67 = 0;
    f64 v68 = 0;
    f64 v69 = 0;
    s32 v70 = 0;
    s32 v71 = 0;
    s32 v72 = 0;
    s32 v73 = 0;
    u32* v74 = nullptr;
    u32 v75 = 0;
    s32 v76 = 0;
    s32 v77 = 0;
    u32* v78 = nullptr;
    s32 v79 = 0;
    s32 v80 = 0;
    s32 v81 = 0;
    f32* v82 = nullptr;
    f64 v83 = 0;
    f64 v84 = 0;
    f64 v85 = 0;
    u32* v86 = nullptr;
    s32 v87 = 0;
    s32 v88 = 0;
    s32 v89 = 0;
    s32 k = 0;
    f32* v91 = nullptr;
    s32 v92 = 0;
    s32 result = 0;
    f32* v94 = nullptr;
    f32* v95 = nullptr;
    f32* v96 = nullptr;
    f32* v97 = nullptr;
    f32* v98 = nullptr;
    f32* v99 = nullptr;
    s32 v100 = 0;
    s32 m = 0;
    f32* v102 = nullptr;
    f32* v103 = nullptr;
    s32 v104 = 0;
    s32 v105 = 0;
    s32 v106 = 0;
    s32 v107 = 0;
    s32 v108 = 0;
    s32 v109 = 0;
    s32 v110 = 0;
    s32 v111 = 0;
    s32 v112 = 0;
    s32 v113 = 0;
    s32 v114 = 0;
    s32 v115 = 0;
    s32 v116 = 0;
    f64 v117 = 0;
    f32* v118 = nullptr;
    s32 v119 = 0;
    f32* v120 = nullptr;
    f64 v121 = 0;
    f64 v122 = 0;
    f64 v123 = 0;
    s32 v124 = 0;
    s32 v125 = 0;
    f32* v126 = nullptr;
    f64 v127 = 0;
    f64 v128 = 0;
    f64 v129 = 0;
    s8 v130 = 0;
    char* v131 = nullptr;
    char* v132 = nullptr;
    char* v133 = nullptr;
    char* v134 = nullptr;
    f32 FP26 = 0;
    f32 FP27 = 0;
    f32 FP28 = 0;

  v8 = P(&t->at<u8>(24));
  v9 = 0;
  v10 = t->at<s16>(28);
  v11 = 0;
  v12 = 0;
  v13 = 0;
  if ( g_stage == 4 && g_area == 7 )
  {
    v14 = P((char*)(gc<u8>(0x802EF474)) + 128 * g_stage);
    v15 = P((float **)(gc<u8>(0x802E33E8)));
    v16 = mem<u16>(reinterpret_cast<u8*>(v14) + 24);
    v17 = 4;
    v18 = mem<u16>(reinterpret_cast<u8*>(v14) + 26);
    v19 = P((f32*)mem<u32>(gc<u8>(0x802E33E8)));
    if ( (s8)t->at<u8>(32) > 1 )
    {
      t->at<u16>(248) += 6;
      if ( t->at<s16>(248) > 200 )
        t->at<u16>(248) = -200;
      g_gameDisp2 = 1;
      disp_db_cont(P(v8));
    }
  }
  else
  {
    v20 = P((char*)(gc<u8>(0x802EF474)) + 128 * g_stage + 4 * t->at<s16>(28));
    v16 = mem<u16>((u32)(v20) - 2 * (2));
    v18 = mem<u16>((u32)(v20) - 2 * (1));
    if ( g_stage == 10 )
    {
      v21 = at<s16>(v8, 6);
      if ( v21 >= 20 )
      {
        if ( v21 == 22 )
        {
          v18 = 292;
        }
        else if ( v21 >= 22 )
        {
          if ( v21 == 24 )
          {
            v18 = 294;
          }
          else if ( v21 < 24 )
          {
            v18 = 293;
          }
        }
        else if ( v21 == 20 )
        {
          v18 = 290;
        }
        else
        {
          v18 = 291;
        }
      }
    }
    v17 = 2;
    v15 = P((float **)((gc<u8>(0x802E3390) + 4 * (2 * g_stage))));
    v19 = P(mem<u32>(v15));
    if ( (s8)v8[8] > 1 )
    {
      at<u16>(v8, 224) += 6;
      if ( at<s16>(v8, 224) > 200 )
        at<u16>(v8, 224) = -200;
      disp_block_minimap(P(v8), 0);
    }
  }
  if ( v16 > -1 && v18 > -1 && (s8)v8[8] > 1 )
  {
    dic2__Fss = get_dic2(8, v16);
    v23 = get_dic2(9, v18);
    v24 = 606 - dic2__Fss;
    v25 = v23;
    disp_dic(v24, 27, 8, v16, 0, 255, 4);
    disp_dic(606 - v25, 55, 9, v18, 0, 255, 4);
  }
  v26 = (s8)v8[8];
  if ( v26 == 3 )
  {
    unit_matrix(P(v8 + 172));
    scale_matrix(0.5f, 0.5f, 0.5f, P(v8 + 172));
    v119 = at<s16>(v8, 220);
    v146 = v17 ^ 0x80000000;
    v120 = P((v19 + (8 * v119)));
    v121 = mem<f32>(v120 + (4));
    v145 = v146;
    v122 = mem<f32>(v120 + (5));
    v123 = mem<f32>(v120 + (3));
    v147 = v146;
    trans_matrix( (f32)(at<f32>(v8, 20) + (f32)((f32)v123 / (f32)((f64)(s32)(((u32)(s64)(v147)) ^ 0x80000000)))), (f32)(at<f32>(v8, 24) + (f32)(200000.0f + (f32)((f32)v121 / (f32)((f64)(s32)(((u32)(s64)(v146)) ^ 0x80000000))))), (f32)(at<f32>(v8, 28) + (f32)(100000.0f + (f32)((f32)v122 / (f32)((f64)(s32)(((u32)(s64)(v145)) ^ 0x80000000))))), P(v8 + 172));
    v124 = at<u32>(v8, 16);
    at<u32>(v8, 16) = P(v124 - 1);
    if ( v124 == 1 )
      v8[8] = 2;
LABEL_210:
    v130 = v8[2];
    if ( v130 > 0 )
      v8[2] = v130 - 1;
    result = (u16)g_pad[1].held;
    if ( (g_pad[1].held & 8) != 0 )
    {
      v131 = P((char*)(gc<u8>(0x802E33F0) + 4 * (3 * v11)));
      result = mem<u32>(reinterpret_cast<u8*>(v131) + 8);
      mem<u32>(reinterpret_cast<u8*>(v131) + 8) = P(result - 100);
    }
    else if ( (g_pad[1].held & 4) != 0 )
    {
      v132 = P((char*)(gc<u8>(0x802E33F0) + 4 * (3 * v11)));
      result = mem<u32>(reinterpret_cast<u8*>(v132) + 8);
      mem<u32>(reinterpret_cast<u8*>(v132) + 8) = P(result + 100);
    }
    else if ( (g_pad[1].held & 1) != 0 )
    {
      result = mem<s32>(gc<u8>(0x802E33F0) + 4 * (3 * v11));
      mem<s32>(gc<u8>(0x802E33F0) + 4 * (3 * v11)) = P(result + 100);
    }
    else if ( (g_pad[1].held & 2) != 0 )
    {
      result = mem<s32>(gc<u8>(0x802E33F0) + 4 * (3 * v11));
      mem<s32>(gc<u8>(0x802E33F0) + 4 * (3 * v11)) = P(result - 100);
    }
    else if ( (g_pad[1].held & 0x40) != 0 )
    {
      v133 = P((char*)(gc<u8>(0x802E33F0) + 4 * (3 * v11)));
      result = mem<u32>(reinterpret_cast<u8*>(v133) + 4);
      mem<u32>(reinterpret_cast<u8*>(v133) + 4) = P(result - 100);
    }
    else if ( (g_pad[1].held & 0x20) != 0 )
    {
      v134 = P((char*)(gc<u8>(0x802E33F0) + 4 * (3 * v11)));
      result = mem<u32>(reinterpret_cast<u8*>(v134) + 4);
      mem<u32>(reinterpret_cast<u8*>(v134) + 4) = P(result + 100);
    }
    goto LABEL_224;
  }
  if ( v26 >= 3 )
  {
    if ( v26 == 101 )
    {
      g_gameDisp2 = 0;
      Stream_Vol_All(g_bgmVolume);
      set_fade_in();
      g_pauseCount = 0;
      kill_task(P(t));
      goto LABEL_224;
    }
    if ( v26 == 100 )
    {
      unit_matrix(P(v8 + 172));
      scale_matrix(0.5f, 0.5f, 0.5f, P(v8 + 172));
      v125 = at<s16>(v8, 220);
      v146 = v17 ^ 0x80000000;
      v126 = P((v19 + (8 * v125)));
      v127 = mem<f32>(v126 + (4));
      v145 = v146;
      v128 = mem<f32>(v126 + (5));
      v129 = mem<f32>(v126 + (3));
      v147 = v146;
      trans_matrix( (f32)(at<f32>(v8, 20) + (f32)((f32)v129 / (f32)((f64)(s32)(((u32)(s64)(v147)) ^ 0x80000000)))), (f32)(at<f32>(v8, 24) + (f32)(200000.0f + (f32)((f32)v127 / (f32)((f64)(s32)(((u32)(s64)(v146)) ^ 0x80000000))))), (f32)(at<f32>(v8, 28) + (f32)(100000.0f + (f32)((f32)v128 / (f32)((f64)(s32)(((u32)(s64)(v145)) ^ 0x80000000))))), P(v8 + 172));
      if ( !check_fade() )
      {
        g_gameDisp2 = 0;
        set_fog(at<f32>(v8, 232), at<f32>(v8, 236), at<u32>(v8, 240), 1);
        v8[222] = -1;
        ++v8[8];
      }
    }
    goto LABEL_210;
  }
  if ( v26 == 1 )
  {
    if ( check_fade() )
      goto LABEL_210;
    g_pauseCount = 3;
    set_fade_in();
    v8[222] = 0;
    if ( g_stage == 4 && g_area == 7 )
      v29 = 1000;
    else
      v29 = 750;
    v30 = P(v19);
    for ( i = 0; i < mem<s16>(reinterpret_cast<u8*>(v15) + 4); ++i )
    {
      if ( mem<s16>(v30) < 11 )
      {
        v142 = v17 ^ 0x80000000;
        v32 = mem<f32>(v30 + (5));
        v143 = v142;
        v33 = mem<f32>(v30 + (4));
        v34 = mem<f32>(v30 + (3));
        v144 = v142;
        v35 = (f32)(100000.0f + (f32)((f32)v32 / (f32)((f64)(s32)(((u32)(s64)(v142)) ^ 0x80000000))));
        v36 = (f32)((f32)v34 / (f32)((f64)(s32)(((u32)(s64)(v144)) ^ 0x80000000)));
        v37 = (f32)(200000.0f + (f32)((f32)v33 / (f32)((f64)(s32)(((u32)(s64)(v143)) ^ 0x80000000))));
        task__FPFP7task_st_vP7task_stUl = P((u8*)make_task( block_parts, P(t), 0x2429FFF6u));
        if ( task__FPFP7task_st_vP7task_stUl )
        {
          mem<u32>(task__FPFP7task_st_vP7task_stUl + 140) = P(v8);
          mem<u32>(task__FPFP7task_st_vP7task_stUl + 136) = P(v30);
          mem<f32>(task__FPFP7task_st_vP7task_stUl + 28) = v36;
          mem<f32>(task__FPFP7task_st_vP7task_stUl + 32) = v37;
          mem<f32>(task__FPFP7task_st_vP7task_stUl + 36) = v35;
          mem<u16>(task__FPFP7task_st_vP7task_stUl + 24) = 0;
          mem<u32>(task__FPFP7task_st_vP7task_stUl + 148) = -1;
          mem<u32>(task__FPFP7task_st_vP7task_stUl + 144) = 0;
        }
      }
      v30 += 8;
    }
    for ( j = 0; ; ++j )
    {
      if ( j >= mem<s16>(reinterpret_cast<u8*>(v15) + 4) )
      {
        v45 = 0;
        v46 = v29 / 2;
        while ( 1 )
        {
          v67 = mem<s16>(reinterpret_cast<u8*>(v15) + 4);
          if ( v45 >= v67 )
            break;
          v47 = P((v19 + (8 * v45)));
          v48 = mem<s16>(v47);
          if ( v48 >= 11 )
          {
            v49 = v45;
            v144 = v17 ^ 0x80000000;
            v50 = 0;
            v51 = mem<f32>(v47 + (3));
            v143 = (u32)(s64)(v144);
            v52 = mem<f32>(v47 + (4));
            v53 = mem<f32>(v47 + (5));
            v54 = (f32)((f32)v51 / (f32)((f64)(s32)(((u32)(s64)(v144)) ^ 0x80000000)));
            v142 = (u32)(s64)(v144);
            v55 = (f32)((f32)v52 / (f32)((f64)(s32)(((u32)(s64)(v143)) ^ 0x80000000)));
            v56 = (f32)((f32)v53 / (f32)((f64)(s32)(((u32)(s64)(v142)) ^ 0x80000000)));
            while ( v49 < v67 )
            {
              v57 = P((v19 + (8 * v49)));
              if ( v48 == mem<s16>(v57) )
              {
                ++v50;
                v144 = v17 ^ 0x80000000;
                v58 = mem<f32>(v57 + (3));
                v143 = (u32)(s64)(v144);
                v59 = mem<f32>(v57 + (4));
                v60 = mem<f32>(v57 + (5));
                FP28 = (f32)((f32)v58 / (f32)((f64)(s32)(((u32)(s64)(v144)) ^ 0x80000000)));
                v142 = (u32)(s64)(v144);
                FP27 = (f32)((f32)v59 / (f32)((f64)(s32)(((u32)(s64)(v143)) ^ 0x80000000)));
                FP26 = (f32)((f32)v60 / (f32)((f64)(s32)(((u32)(s64)(v142)) ^ 0x80000000)));
              }
              else
              {
                v45 = v49 - 1;
                v49 = 1000;
              }
              ++v49;
            }
            if ( v50 == 1 )
            {
              FP28 = v54;
              v61 = shiword(mem<f32>(v19 + (8 * v45)));
              FP27 = v55;
              FP26 = v56;
              switch ( v61 )
              {
                case 12:
                  v144 = (v29 / v17) ^ 0x80000000;
                  v143 = (u32)(s64)(v144);
                  v54 = (f32)((f32)v54 - (f32)((f64)(s32)(((u32)(s64)(v144)) ^ 0x80000000)));
                  FP28 = (f32)((f32)FP28 + (f32)((f64)(s32)(((u32)(s64)(v143)) ^ 0x80000000)));
                  break;
                case 11:
                  v144 = (v29 / v17) ^ 0x80000000;
                  v143 = (u32)(s64)(v144);
                  v55 = (f32)((f32)v55 - (f32)((f64)(s32)(((u32)(s64)(v144)) ^ 0x80000000)));
                  FP27 = (f32)((f32)FP27 + (f32)((f64)(s32)(((u32)(s64)(v143)) ^ 0x80000000)));
                  break;
                case 13:
                  v144 = (v46 / v17) ^ 0x80000000;
                  v143 = (u32)(s64)(v144);
                  v142 = (v29 / v17) ^ 0x80000000;
                  v54 = (f32)((f32)v54 - (f32)((f64)(s32)(((u32)(s64)(v144)) ^ 0x80000000)));
                  v145 = v142;
                  FP28 = (f32)((f32)FP28 + (f32)((f64)(s32)(((u32)(s64)(v143)) ^ 0x80000000)));
                  v56 = (f32)((f32)v56 - (f32)((f64)(s32)(((u32)(s64)(v142)) ^ 0x80000000)));
                  FP26 = (f32)((f32)FP26 + (f32)((f64)(s32)(((u32)(s64)(v145)) ^ 0x80000000)));
                  break;
              }
            }
            else
            {
              v62 = shiword(mem<f32>(v19 + (8 * v45)));
              switch ( v62 )
              {
                case 12:
                  v145 = (v29 / v17) ^ 0x80000000;
                  v144 = (u32)(s64)(v145);
                  if ( v54 >= FP28 )
                  {
                    v54 = (f32)((f32)v54 + (f32)((f64)(s32)(((u32)(s64)(v145)) ^ 0x80000000)));
                    FP28 = (f32)((f32)FP28 - (f32)((f64)(s32)(((u32)(s64)(v144)) ^ 0x80000000)));
                  }
                  else
                  {
                    v54 = (f32)((f32)v54 - (f32)((f64)(s32)(((u32)(s64)(v145)) ^ 0x80000000)));
                    FP28 = (f32)((f32)FP28 + (f32)((f64)(s32)(((u32)(s64)(v144)) ^ 0x80000000)));
                  }
                  break;
                case 11:
                  v145 = (v29 / v17) ^ 0x80000000;
                  v144 = (u32)(s64)(v145);
                  if ( v55 >= FP27 )
                  {
                    v55 = (f32)((f32)v55 + (f32)((f64)(s32)(((u32)(s64)(v145)) ^ 0x80000000)));
                    FP27 = (f32)((f32)FP27 - (f32)((f64)(s32)(((u32)(s64)(v144)) ^ 0x80000000)));
                  }
                  else
                  {
                    v55 = (f32)((f32)v55 - (f32)((f64)(s32)(((u32)(s64)(v145)) ^ 0x80000000)));
                    FP27 = (f32)((f32)FP27 + (f32)((f64)(s32)(((u32)(s64)(v144)) ^ 0x80000000)));
                  }
                  break;
                case 13:
                  v145 = (v46 / v17) ^ 0x80000000;
                  v144 = (u32)(s64)(v145);
                  v143 = (v29 / v17) ^ 0x80000000;
                  if ( v56 >= FP26 )
                  {
                    v54 = (f32)((f32)v54 + (f32)((f64)(s32)(((u32)(s64)(v145)) ^ 0x80000000)));
                    v142 = (v29 / v17) ^ 0x80000000;
                    FP28 = (f32)((f32)FP28 - (f32)((f64)(s32)(((u32)(s64)(v144)) ^ 0x80000000)));
                    v56 = (f32)((f32)v56 + (f32)((f64)(s32)(((u32)(s64)(v143)) ^ 0x80000000)));
                    FP26 = (f32)((f32)FP26 - (f32)((f64)(s32)(((u32)(s64)(v142)) ^ 0x80000000)));
                  }
                  else
                  {
                    v54 = (f32)((f32)v54 - (f32)((f64)(s32)(((u32)(s64)(v145)) ^ 0x80000000)));
                    v142 = (v29 / v17) ^ 0x80000000;
                    FP28 = (f32)((f32)FP28 + (f32)((f64)(s32)(((u32)(s64)(v144)) ^ 0x80000000)));
                    v56 = (f32)((f32)v56 - (f32)((f64)(s32)(((u32)(s64)(v143)) ^ 0x80000000)));
                    FP26 = (f32)((f32)FP26 + (f32)((f64)(s32)(((u32)(s64)(v142)) ^ 0x80000000)));
                  }
                  break;
              }
            }
            v63 = P((u8*)make_task(block_parts_line, P(t), 0x2429FFF5u));
            if ( v63 )
            {
              v64 = 0.0f;
              mem<u32>(v63 + 84) = P((v19 + (8 * v45)));
              v65 = 200000.0f;
              mem<f32>(v63 + 24) = v64;
              v66 = 100000.0f;
              mem<f32>(v63 + 28) = v65;
              mem<f32>(v63 + 32) = v66;
              mem<f32>(v63 + 96) = v54;
              mem<f32>(v63 + 100) = v55;
              mem<f32>(v63 + 104) = v56;
              mem<f32>(v63 + 112) = FP28;
              mem<f32>(v63 + 116) = FP27;
              mem<f32>(v63 + 120) = FP26;
              mem<u32>(v63 + 108) = 16711935;
              mem<u32>(v63 + 124) = 16711935;
              mem<u32>(v63 + 92) = P(v8 + 222);
              mem<u32>(v63 + 88) = P(v8);
            }
          }
          ++v45;
        }
        v68 = 300000.0f;
        v69 = 300000.0f;
        at<f32>(v8, 232) = G<f32>(0x80477554);
        at<f32>(v8, 236) = G<f32>(0x80477558);
        v144 = (s32)G<f32>(0x8047755C);
        v143 = (s32)G<f32>(0x80477560);
        v145 = (s32)G<f32>(0x80477564);
        at<u32>(v8, 240) = P(((s16)(u16)(s64)(v145) << 8) | ((u32)(s64)(v144) << 24) | ((u32)(s64)(v143) << 16) | 0xFF);
        g_dispMode = 0;
        set_fog(v68, v69, 0, 1);
        ++v8[8];
        goto LABEL_210;
      }
      v40 = P((v19 + (8 * j)));
      if ( mem<s16>(v40) <= 10 && at<s16>(v8, 6) == mem<s16>(reinterpret_cast<u8*>(v40) + 4) )
      {
        at<u16>(v8, 220) = P(j);
        unit_matrix(P(v8 + 172));
        scale_matrix(0.5f, 0.5f, 0.5f, P(v8 + 172));
        v143 = v17 ^ 0x80000000;
        v41 = mem<f32>(v40 + (4));
        v142 = (u32)(s64)(v143);
        v42 = mem<f32>(v40 + (5));
        v43 = mem<f32>(v40 + (3));
        v144 = (u32)(s64)(v143);
        trans_matrix( (f32)(at<f32>(v8, 20) + (f32)((f32)v43 / (f32)((f64)(s32)(((u32)(s64)(v144)) ^ 0x80000000)))), (f32)(at<f32>(v8, 24) + (f32)(200000.0f + (f32)((f32)v41 / (f32)((f64)(s32)(((u32)(s64)(v143)) ^ 0x80000000))))), (f32)(at<f32>(v8, 28) + (f32)(100000.0f + (f32)((f32)v42 / (f32)((f64)(s32)(((u32)(s64)(v142)) ^ 0x80000000))))), P(v8 + 172));
        v44 = mem<s16>(reinterpret_cast<u8*>(v40) + 6);
        if ( v44 == -1 )
          goto LABEL_76;
        if ( g_stage == 8 && g_area == 11 || g_stage == 8 && g_area == 3 )
        {
          if ( !(u16)v44 || mem<u16>(reinterpret_cast<u8*>(v40) + 8) == 2 )
          {
            if ( (u32)G<s32>(0x805ABD38) > 2 )
              continue;
LABEL_76:
            make_block_parts_player(P(v8 + 172), P((char*)v8 + 222), P(t));
            j = 1000;
            continue;
          }
          if ( (u32)(G<s32>(0x805ABD38) - 3) <= 1 || G<s32>(0x805ABD38) == 5 )
            goto LABEL_76;
        }
        else if ( g_stage == 6 && g_area == 12 )
        {
          if ( !(u16)v44 || (u32)(G<s32>(0x805ABD38) - 1) <= 2 || G<s32>(0x805ABD38) == 4 )
            goto LABEL_76;
        }
        else if ( G<s32>(0x805ABD38) == v44 || G<s32>(0x805ABD38) == mem<s16>(reinterpret_cast<u8*>(v40) + 8) )
        {
          goto LABEL_76;
        }
      }
    }
  }
  if ( v26 < 1 )
  {
    if ( v26 >= 0 )
    {
      set_fade_out();
      if ( g_stage == 4 && g_area == 7 )
      {
        v27 = 50000.0f;
        at<f32>(v8, 20) = mem<f32>(gc<u8>(0x802EF468));
        at<f32>(v8, 24) = mem<f32>(gc<u8>(0x802EF46C));
        at<f32>(v8, 28) = v27;
      }
      else
      {
        v28 = 50000.0f;
        at<f32>(v8, 20) = mem<f32>(gc<u8>(0x802EF3F0) + 4 * (3 * g_stage - 3));
        at<f32>(v8, 24) = mem<f32>(gc<u8>(0x802EF3F0) + 4 * (3 * g_stage - 2));
        at<f32>(v8, 28) = v28;
      }
      ++v8[8];
    }
    goto LABEL_210;
  }
  v70 = 0;
  v71 = 0;
  v72 = g_stage - 1;
  if ( g_stage - 1 > 0 )
  {
    v73 = g_stage - 9;
    if ( v72 > 8 )
    {
      v74 = P(gc<u8>(0x8024F114));
      v75 = (u32)(v73 + 7) >> 3;
      if ( v73 > 0 )
      {
        do
        {
          v71 += 8;
          v76 = mem<u32>(v74 + (7));
          v77 = v70 + mem<u32>(v74) + mem<u32>(v74 + (1)) + mem<u32>(v74 + (2)) + mem<u32>(v74 + (3)) + mem<u32>(v74 + (4)) + mem<u32>(v74 + (5)) + mem<u32>(v74 + (6));
          v74 += 8;
          v70 = v77 + v76;
          --v75;
        }
        while ( v75 );
      }
    }
    v78 = P((gc<u8>(0x8024F114) + 4 * (v71)));
    v79 = v72 - v71;
    if ( v71 < v72 )
    {
      do
      {
        v70 += mem<u32>(v78++);
        --v79;
      }
      while ( v79 );
    }
  }
  if ( g_stage == 10 && (v80 = at<s16>(v8, 6), v80 >= 20) )
    v11 = v80 + v70 - 1;
  else
    v11 = at<s16>(v8, 4) + v70 - 1;
  unit_matrix(P(v8 + 172));
  scale_matrix(0.5f, 0.5f, 0.5f, P(v8 + 172));
  v81 = at<s16>(v8, 220);
  v144 = v17 ^ 0x80000000;
  v82 = P((v19 + (8 * v81)));
  v83 = mem<f32>(v82 + (4));
  v143 = (u32)(s64)(v144);
  v84 = mem<f32>(v82 + (5));
  v85 = mem<f32>(v82 + (3));
  v145 = (u32)(s64)(v144);
  trans_matrix( (f32)(at<f32>(v8, 20) + (f32)((f32)v85 / (f32)((f64)(s32)(((u32)(s64)(v145)) ^ 0x80000000)))), (f32)(at<f32>(v8, 24) + (f32)(200000.0f + (f32)((f32)v83 / (f32)((f64)(s32)(((u32)(s64)(v144)) ^ 0x80000000))))), (f32)(at<f32>(v8, 28) + (f32)(100000.0f + (f32)((f32)v84 / (f32)((f64)(s32)(((u32)(s64)(v143)) ^ 0x80000000))))), P(v8 + 172));
  unit_matrix(P(v8 + 124));
  rot_x_matrix(-16384, P(v8 + 124));
  v86 = P((gc<u8>(0x802E33F0) + 4 * (3 * v11)));
  v87 = mem<u32>(v86 + (1));
  v88 = mem<u32>(v86 + (2));
  v142 = (u32)(mem<u32>(v86) ^ 0x80000000);
  v146 = (u32)(v87 ^ 0x80000000);
  v147 = (u32)(v88 ^ 0x80000000);
  trans_matrix( (f32)((f64)(s32)(((u32)(s64)(v142)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v146)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v147)) ^ 0x80000000)), P(v8 + 124));
  set_win_camera(P(v8 + 124), 512.0f);
  v89 = at<u32>(v8, 12);
  if ( v89 > 0 )
    at<u32>(v8, 12) = P(v89 - 1);
  for ( k = 0; k < at<s16>(v8, 228); ++k )
  {
    v91 = P((v19 + (8 * k)));
    if ( at<s16>(v8, 6) == mem<s16>(reinterpret_cast<u8*>(v91) + 4) && mem<s16>(v91) < 11 )
    {
      v9 = k;
      k = at<s16>(v8, 228);
    }
  }
  v92 = 0;
  if ( check_fade() )
    goto LABEL_210;
  if ( (g_pad[0].trig & 0x100) == 0 && (g_pad[0].trig & 0x400) == 0 )
  {
    if ( (g_pad[0].trig & 0x20) != 0 )
    {
      if ( v8[1] )
        v8[1] = 0;
      else
        v8[1] = 1;
      v8[8] = 3;
      at<u32>(v8, 16) = 1;
    }
    else if ( (g_pad[0].repeat & 8) != 0 )
    {
      v94 = P((v19 + (8 * v9)));
      if ( mem<s8>(reinterpret_cast<u8*>(v94) + 26) > -1 )
      {
        v12 = mem<s8>(reinterpret_cast<u8*>(v94) + 26);
        v92 = 1;
      }
    }
    else if ( (g_pad[0].repeat & 4) != 0 )
    {
      v95 = P((v19 + (8 * v9)));
      if ( mem<s8>(reinterpret_cast<u8*>(v95) + 27) > -1 )
      {
        v12 = mem<s8>(reinterpret_cast<u8*>(v95) + 27);
        v92 = 1;
      }
    }
    else if ( (g_pad[0].repeat & 1) != 0 )
    {
      v96 = P((v19 + (8 * v9)));
      if ( mem<s8>(reinterpret_cast<u8*>(v96) + 28) > -1 )
      {
        v12 = mem<s8>(reinterpret_cast<u8*>(v96) + 28);
        v92 = 1;
      }
    }
    else if ( (g_pad[0].repeat & 2) != 0 )
    {
      v97 = P((v19 + (8 * v9)));
      if ( mem<s8>(reinterpret_cast<u8*>(v97) + 29) > -1 )
      {
        v12 = mem<s8>(reinterpret_cast<u8*>(v97) + 29);
        v92 = 1;
      }
    }
    else if ( (&G<s16>(0x8047858C))[0] && !at<u32>(v8, 12) )
    {
      if ( (u16)(g_pad[0].cstickAngle + 0x2000) >> 14 )
      {
        if ( (u16)(g_pad[0].cstickAngle + 0x2000) >> 14 == 2 )
        {
          v99 = P((v19 + (8 * v9)));
          if ( mem<s8>(reinterpret_cast<u8*>(v99) + 25) > -1 )
          {
            v12 = mem<s8>(reinterpret_cast<u8*>(v99) + 25);
            v92 = 1;
          }
          at<u32>(v8, 12) = 20;
        }
      }
      else
      {
        v98 = P((v19 + (8 * v9)));
        if ( mem<s8>(reinterpret_cast<u8*>(v98) + 24) > -1 )
        {
          v12 = mem<s8>(reinterpret_cast<u8*>(v98) + 24);
          v92 = 1;
        }
        at<u32>(v8, 12) = 20;
      }
    }
    if ( v92 == 1 )
    {
      v8[2] = 10;
      at<f32>(v8, 32) = at<f32>(v8, 20);
      at<f32>(v8, 36) = at<f32>(v8, 24);
      at<f32>(v8, 40) = at<f32>(v8, 28);
      if ( g_stage == 4 && g_area == 7 )
      {
        v10 = set_loword(v10, v12);
        if ( v12 )
        {
          if ( v12 >= 20 )
            v100 = check_flag(v12 + 1418);
          else
            v100 = check_flag(v12 + 1416);
        }
        else
        {
          v100 = 1;
        }
      }
      else
      {
        for ( m = 0; m < at<s16>(v8, 228); ++m )
        {
          v102 = P((v19 + (8 * m)));
          if ( v12 == mem<s16>(reinterpret_cast<u8*>(v102) + 4) )
          {
            v10 = mem<s16>(reinterpret_cast<u8*>(v102) + 2);
            v13 = m;
            m = 1000;
          }
        }
        v103 = P((v19 + (8 * v13)));
        v104 = mem<s16>(reinterpret_cast<u8*>(v103) + 6);
        v105 = mem<s16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (16 * g_stage + 92) + 2 * (v10));
        v100 = 0;
        if ( v104 == -1 )
        {
          v106 = 0;
          v107 = 2;
          do
          {
            if ( ((v105 >> v106) & 1) != 0 )
              ++v100;
            v108 = v106 + 1;
            if ( ((v105 >> v108) & 1) != 0 )
              ++v100;
            v109 = v108 + 1;
            if ( ((v105 >> v109) & 1) != 0 )
              ++v100;
            v110 = v109 + 1;
            if ( ((v105 >> v110) & 1) != 0 )
              ++v100;
            v111 = v110 + 1;
            if ( ((v105 >> v111) & 1) != 0 )
              ++v100;
            v112 = v111 + 1;
            if ( ((v105 >> v112) & 1) != 0 )
              ++v100;
            v113 = v112 + 1;
            if ( ((v105 >> v113) & 1) != 0 )
              ++v100;
            v114 = v113 + 1;
            if ( ((v105 >> v114) & 1) != 0 )
              ++v100;
            v106 = v114 + 1;
            --v107;
          }
          while ( v107 );
        }
        else if ( ((v105 >> v104) & 1) != 0 )
        {
          v100 = 1;
        }
        else
        {
          v115 = mem<s16>(reinterpret_cast<u8*>(v103) + 8);
          if ( v115 != -1 )
            v100 = ((v105 >> v115) & 1) != 0;
        }
      }
      if ( v100 )
      {
        at<u16>(v8, 4) = P(v10);
        v116 = 0;
        v117 = 0.5f;
        at<u16>(v8, 6) = P(v12);
        while ( v116 < at<s16>(v8, 228) )
        {
          v118 = P((v19 + (8 * v116)));
          if ( v12 == mem<s16>(reinterpret_cast<u8*>(v118) + 4) && mem<s16>(v118) < 11 )
          {
            v116 = 1000;
            at<f32>(v8, 68) = mem<f32>(v118 + (4)) * (f32)v117;
          }
          ++v116;
        }
      }
    }
    goto LABEL_210;
  }
  v8[8] = 100;
  set_fade_out();
LABEL_224:
  return;
}

// 8006D5A4 make_blockmap__FP7task_st
void make_blockmap(task_st* t) {
    s32 v1 = 0;
    u32* v2 = nullptr;
    f32* v3 = nullptr;
    u8* task__FPFP7task_st_vP7task_stUl = nullptr;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    char* v9 = nullptr;
    s32 v10 = 0;
    s32* v11 = nullptr;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    f32* v21 = nullptr;
    s32 v22 = 0;
    s32 result = 0;
    s32 v24 = 0;
    s32 v25 = 0;
    f64 v26 = 0;
    f64 v27 = 0;
    f64 v28 = 0;

  v1 = 0;
  if ( g_stage == 4 && g_area == 7 )
    v2 = P((float **)(gc<u8>(0x802E33E8)));
  else
    v2 = P((float **)((gc<u8>(0x802E3390) + 4 * (2 * g_stage))));
  v3 = P(mem<u32>(v2));
  task__FPFP7task_st_vP7task_stUl = P((u8*)make_task(blockmap, P(t), 0x242A0000u));
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 32) = 0;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 24) = 0;
  v5 = 0.0f;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 25) = 1;
  v6 = 60000.0f;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 26) = 10;
  v7 = -300.0f;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 27) = 0;
  v8 = 300.0f;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 44) = v5;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 48) = v6;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 52) = v5;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 56) = mem<f32>(task__FPFP7task_st_vP7task_stUl + 44);
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 60) = mem<f32>(task__FPFP7task_st_vP7task_stUl + 48);
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 64) = mem<f32>(task__FPFP7task_st_vP7task_stUl + 52);
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 68) = v5;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 72) = v7;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 76) = v5;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 80) = v5;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 84) = v8;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 88) = v5;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 248) = 0;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 250) = 255;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 92) = v5;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 244) = 0;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 28) = P(g_area);
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 30) = P(g_area);
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 36) = 0;
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 40) = 0;
  if ( g_stage == 2 && mem<u16>(task__FPFP7task_st_vP7task_stUl + 28) == 23 )
  {
    mem<u16>(task__FPFP7task_st_vP7task_stUl + 30) = 19;
    mem<u16>(task__FPFP7task_st_vP7task_stUl + 28) = 19;
  }
  else if ( check_flag(747) )
  {
    mem<u16>(task__FPFP7task_st_vP7task_stUl + 30) = 1;
    mem<u16>(task__FPFP7task_st_vP7task_stUl + 28) = 1;
  }
  else if ( g_stage == 9 && mem<u16>(task__FPFP7task_st_vP7task_stUl + 28) == 8 || g_stage == 9 && mem<u16>(task__FPFP7task_st_vP7task_stUl + 28) == 9 || g_stage == 9 && mem<u16>(task__FPFP7task_st_vP7task_stUl + 28) == 10 || g_stage == 9 && mem<u16>(task__FPFP7task_st_vP7task_stUl + 28) == 11 || g_stage == 9 && mem<u16>(task__FPFP7task_st_vP7task_stUl + 28) == 12 || g_stage == 9 && mem<u16>(task__FPFP7task_st_vP7task_stUl + 28) == 13 || g_stage == 9 && mem<u16>(task__FPFP7task_st_vP7task_stUl + 28) == 14 || g_stage == 9 && mem<u16>(task__FPFP7task_st_vP7task_stUl + 28) == 15 )
  {
    mem<u16>(task__FPFP7task_st_vP7task_stUl + 28) = 7;
    mem<u16>(task__FPFP7task_st_vP7task_stUl + 30) = 23;
    G<s32>(0x805ABD38) = 2;
    v9 = P((char*)&(&g_frameCount)[16 * g_stage] + 2 * mem<s16>(task__FPFP7task_st_vP7task_stUl + 28));
    mem<u16>(reinterpret_cast<u8*>(v9) + 368) |= 4u;
  }
  Stream_Vol_All((s16)(2 * (g_bgmVolume / 3)));
  if ( (g_pad[1].held & 0x100) != 0 )
  {
    v10 = 0;
    v11 = P(&g_frameCount);
    do
    {
      v12 = 0;
      v13 = 4;
      do
      {
        mem<s32>(v11 + (16 * g_stage + 92)) = P(set_hiword(mem<s32>(v11 + (16 * g_stage + 92)), hiword(mem<s32>(v11 + (16 * g_stage + 92))) | (1 << v12)));
        v14 = 1 << (v12 + 1);
        v15 = 1 << (v12 + 2);
        v16 = 1 << (v12 + 3);
        v17 = 1 << (v12 + 4);
        v18 = 1 << (v12 + 5);
        v19 = 1 << (v12 + 6);
        v20 = 1 << (v12 + 7);
        v12 += 8;
        mem<s32>(v11 + (16 * g_stage + 92)) = P(set_hiword(mem<s32>(v11 + (16 * g_stage + 92)), hiword(mem<s32>(v11 + (16 * g_stage + 92))) | (v14)));
        mem<s32>(v11 + (16 * g_stage + 92)) = P(set_hiword(mem<s32>(v11 + (16 * g_stage + 92)), hiword(mem<s32>(v11 + (16 * g_stage + 92))) | (v15)));
        mem<s32>(v11 + (16 * g_stage + 92)) = P(set_hiword(mem<s32>(v11 + (16 * g_stage + 92)), hiword(mem<s32>(v11 + (16 * g_stage + 92))) | (v16)));
        mem<s32>(v11 + (16 * g_stage + 92)) = P(set_hiword(mem<s32>(v11 + (16 * g_stage + 92)), hiword(mem<s32>(v11 + (16 * g_stage + 92))) | (v17)));
        mem<s32>(v11 + (16 * g_stage + 92)) = P(set_hiword(mem<s32>(v11 + (16 * g_stage + 92)), hiword(mem<s32>(v11 + (16 * g_stage + 92))) | (v18)));
        mem<s32>(v11 + (16 * g_stage + 92)) = P(set_hiword(mem<s32>(v11 + (16 * g_stage + 92)), hiword(mem<s32>(v11 + (16 * g_stage + 92))) | (v19)));
        mem<s32>(v11 + (16 * g_stage + 92)) = P(set_hiword(mem<s32>(v11 + (16 * g_stage + 92)), hiword(mem<s32>(v11 + (16 * g_stage + 92))) | (v20)));
        --v13;
      }
      while ( v13 );
      ++v10;
      v11 = P((s32*)((char*)v11 + 2));
    }
    while ( v10 < 32 );
  }
  if ( g_stage == 4 && mem<u16>(task__FPFP7task_st_vP7task_stUl + 28) == 7 )
  {
    mem<u16>(task__FPFP7task_st_vP7task_stUl + 28) = P(g_areaTimer);
    mem<u16>(task__FPFP7task_st_vP7task_stUl + 30) = P(g_areaTimer);
  }
  v21 = P(v3);
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 252) = 0;
  v22 = 300;
  do
  {
    result = mem<s16>(v21);
    if ( result == -1 )
      break;
    v24 = mem<s16>(reinterpret_cast<u8*>(v21) + 2);
    if ( mem<s16>(task__FPFP7task_st_vP7task_stUl + 28) == v24 && result < 11 )
    {
      v25 = mem<s16>(reinterpret_cast<u8*>(v21) + 6);
      if ( v25 == -1 )
      {
        if ( !v1 )
        {
          v1 = 1;
          mem<f32>(task__FPFP7task_st_vP7task_stUl + 92) = mem<f32>(v21 + (4)) * 0.5f;
        }
      }
      else if ( g_stage == 8 && g_area == 11 || g_stage == 8 && g_area == 3 )
      {
        if ( (u16)v25 && mem<u16>(reinterpret_cast<u8*>(v21) + 8) != 2 )
        {
          if ( ((u32)(G<s32>(0x805ABD38) - 3) <= 1 || G<s32>(0x805ABD38) == 5) && !v1 )
          {
            mem<u16>(task__FPFP7task_st_vP7task_stUl + 28) = P(v24);
            v1 = 1;
            v27 = 0.5f;
            mem<u16>(task__FPFP7task_st_vP7task_stUl + 30) = P(mem<u16>(reinterpret_cast<u8*>(v21) + 4));
            mem<f32>(task__FPFP7task_st_vP7task_stUl + 92) = mem<f32>(v21 + (4)) * (f32)v27;
          }
        }
        else if ( (u32)G<s32>(0x805ABD38) <= 2 && !v1 )
        {
          mem<u16>(task__FPFP7task_st_vP7task_stUl + 28) = P(v24);
          v1 = 1;
          v26 = 0.5f;
          mem<u16>(task__FPFP7task_st_vP7task_stUl + 30) = P(mem<u16>(reinterpret_cast<u8*>(v21) + 4));
          mem<f32>(task__FPFP7task_st_vP7task_stUl + 92) = mem<f32>(v21 + (4)) * (f32)v26;
        }
      }
      else if ( (G<s32>(0x805ABD38) == v25 || G<s32>(0x805ABD38) == mem<s16>(reinterpret_cast<u8*>(v21) + 8)) && !v1 )
      {
        mem<u16>(task__FPFP7task_st_vP7task_stUl + 28) = P(v24);
        v1 = 1;
        v28 = 0.5f;
        mem<u16>(task__FPFP7task_st_vP7task_stUl + 30) = P(mem<u16>(reinterpret_cast<u8*>(v21) + 4));
        mem<f32>(task__FPFP7task_st_vP7task_stUl + 92) = mem<f32>(v21 + (4)) * (f32)v28;
      }
    }
    result = mem<s16>(task__FPFP7task_st_vP7task_stUl + 252);
    v21 += 8;
    mem<u16>(task__FPFP7task_st_vP7task_stUl + 252) = P(result + 1);
    --v22;
  }
  while ( v22 );
  return;
}

// 8006DB1C disp_stage_name__Fffffs
s32 disp_stage_name(f64 a1, f64 a2, f64 a3, f64 a4, s16 a5) {
    s32 v10 = 0;
    s32 result = 0;
    s16 v12 = 0;
    s16 dic2__Fss = 0;
    s16 v14 = 0;
    s16 v15 = 0;
    s16 v16 = 0;

  v10 = mem<s16>(gc<u8>(0x802EF474) + 2 * (64 * g_stage - 2 + 2 * g_area));
  if ( check_flag(747) )
  {
    result = (s32)(gc<u8>(0x802EF474) + 2 * (64 * g_stage));
    v12 = mem<u16>(result + 2);
  }
  else
  {
    result = (s32)(gc<u8>(0x802EF474) + 2 * (64 * g_stage + 2 * g_area));
    v12 = mem<u16>(result - 2);
  }
  if ( v10 > -1 && v12 > -1 )
  {
    dic2__Fss = get_dic2(8, v10);
    v14 = get_dic2(9, v12);
    v15 = 608 - dic2__Fss;
    v16 = v14;
    disp_dic(v15, (s32)a2, 8, v10, 0, a5, 6);
    disp_dic(608 - v16, (s32)(f32)((f32)a2 + (f32)a4), 9, v12, 0, a5, 6);
  }
  return result;
}

// 8006DC7C remove_minimap_tbl__FP11MINIMAP_TBL
s32 remove_minimap_tbl(u8* a1) {
    s32* v1 = nullptr;
    s32 v2 = 0;
    s32 v3 = 0;
    u32* v4 = nullptr;
    u32* v5 = nullptr;
    u32* v6 = nullptr;
    u32* v7 = nullptr;
    u32* v8 = nullptr;
    u32* v9 = nullptr;
    u32* v10 = nullptr;

  v1 = P(&G<s32>(0x8052F8B8));
  v2 = 0;
  v3 = 4;
  do
  {
    if ( (u8*)mem<s32>(v1) == a1 )
      mem<s32>(v1) = 0;
    v4 = P(v1 + 1);
    if ( (u8*)mem<u32>(v4) == a1 )
      mem<u32>(v4) = 0;
    v5 = P(v4 + 1);
    if ( (u8*)mem<u32>(v5) == a1 )
      mem<u32>(v5) = 0;
    v6 = P(v5 + 1);
    if ( (u8*)mem<u32>(v6) == a1 )
      mem<u32>(v6) = 0;
    v7 = P(v6 + 1);
    if ( (u8*)mem<u32>(v7) == a1 )
      mem<u32>(v7) = 0;
    v8 = P(v7 + 1);
    if ( (u8*)mem<u32>(v8) == a1 )
      mem<u32>(v8) = 0;
    v9 = P(v8 + 1);
    if ( (u8*)mem<u32>(v9) == a1 )
      mem<u32>(v9) = 0;
    v10 = P(v9 + 1);
    if ( (u8*)mem<u32>(v10) == a1 )
      mem<u32>(v10) = 0;
    v1 = P(v10 + 1);
    v2 += 7;
    --v3;
  }
  while ( v3 );
  return (s32)a1;
}

// 8006DD24 entry_minimap_tbl__FP11MINIMAP_TBL
s32 entry_minimap_tbl(u8* a1) {
    s32* v1 = nullptr;
    s32 v2 = 0;
    s32 v3 = 0;

  v1 = P(&G<s32>(0x8052F8B8));
  v2 = 0;
  v3 = 32;
  while ( mem<s32>(v1) )
  {
    ++v1;
    ++v2;
    if ( !--v3 )
      return (s32)a1;
  }
  (&G<s32>(0x8052F8B8))[v2] = P((s32)a1);
  return (s32)a1;
}

// 8006DD68 clear_minimap_tbl__Fv
s32 clear_minimap_tbl() {
  (&G<s32>(0x8052F8B8))[0] = 0;
  G<s32>(0x8052F8BC) = 0;
  G<s32>(0x8052F8C0) = 0;
  G<s32>(0x8052F8C4) = 0;
  G<s32>(0x8052F8C8) = 0;
  G<s32>(0x8052F8CC) = 0;
  G<s32>(0x8052F8D0) = 0;
  G<s32>(0x8052F8D4) = 0;
  G<s32>(0x8052F8D8) = 0;
  G<s32>(0x8052F8DC) = 0;
  G<s32>(0x8052F8E0) = 0;
  G<s32>(0x8052F8E4) = 0;
  G<s32>(0x8052F8E8) = 0;
  G<s32>(0x8052F8EC) = 0;
  G<s32>(0x8052F8F0) = 0;
  G<s32>(0x8052F8F4) = 0;
  G<s32>(0x8052F8F8) = 0;
  G<s32>(0x8052F8FC) = 0;
  G<s32>(0x8052F900) = 0;
  G<s32>(0x8052F904) = 0;
  G<s32>(0x8052F908) = 0;
  G<s32>(0x8052F90C) = 0;
  G<s32>(0x8052F910) = 0;
  G<s32>(0x8052F914) = 0;
  G<s32>(0x8052F918) = 0;
  G<s32>(0x8052F91C) = 0;
  G<s32>(0x8052F920) = 0;
  G<s32>(0x8052F924) = 0;
  G<s32>(0x8052F928) = 0;
  G<s32>(0x8052F92C) = 0;
  G<s32>(0x8052F930) = 0;
  G<s32>(0x8052F934) = 0;
  return (s32)G<s32>(0x8052F8B8);
}

// 8006DDF4 init_minimap__Fv
s32 init_minimap() {
  (&G<s32>(0x8052F8B8))[0] = 0;
  G<s32>(0x8052F8BC) = 0;
  G<s32>(0x8052F8C0) = 0;
  G<s32>(0x8052F8C4) = 0;
  G<s32>(0x8052F8C8) = 0;
  G<s32>(0x8052F8CC) = 0;
  G<s32>(0x8052F8D0) = 0;
  G<s32>(0x8052F8D4) = 0;
  G<s32>(0x8052F8D8) = 0;
  G<s32>(0x8052F8DC) = 0;
  G<s32>(0x8052F8E0) = 0;
  G<s32>(0x8052F8E4) = 0;
  G<s32>(0x8052F8E8) = 0;
  G<s32>(0x8052F8EC) = 0;
  G<s32>(0x8052F8F0) = 0;
  G<s32>(0x8052F8F4) = 0;
  G<s32>(0x8052F8F8) = 0;
  G<s32>(0x8052F8FC) = 0;
  G<s32>(0x8052F900) = 0;
  G<s32>(0x8052F904) = 0;
  G<s32>(0x8052F908) = 0;
  G<s32>(0x8052F90C) = 0;
  G<s32>(0x8052F910) = 0;
  G<s32>(0x8052F914) = 0;
  G<s32>(0x8052F918) = 0;
  G<s32>(0x8052F91C) = 0;
  G<s32>(0x8052F920) = 0;
  G<s32>(0x8052F924) = 0;
  G<s32>(0x8052F928) = 0;
  G<s32>(0x8052F92C) = 0;
  G<s16>(0x80530598) = 0;
  G<s32>(0x8052F930) = 0;
  G<s32>(0x8052F934) = 0;
  G<f32>(0x8053059C) = 0.0f;
  G<f32>(0x805305A0) = 0.0f;
  G<f32>(0x805305A4) = 0.0f;
  G<s32>(0x805305A8) = 0;
  G<s32>(0x805305AC) = 0;
  return (s32)&G<s16>(0x80530598);
}

// 8006DEA0 minimap_flag_on2__Fss
s32 minimap_flag_on2(s16 a1, s16 a2) {
    s32 result = 0;

  result = (s32)&(&g_frameCount)[16 * g_stage] + 2 * a1;
  mem<u16>(result + 368) |= 1 << a2;
  return result;
}

// 8006DEDC minimap_flag_on__Fs
s32 minimap_flag_on(s16 a1) {
    s32 v1 = 0;
    s32 result = 0;

  v1 = 1 << a1;
  result = (s32)&(&g_frameCount)[16 * g_stage] + 2 * g_area;
  mem<u16>(result + 368) |= v1;
  return result;
}

// 8006DF18 disp_minimap_2d_cocpit__FP12MINIMAP_WORK
s32 disp_minimap_2d_cocpit(u8* a1) {
    alignas(8) u8 frame_[216] = {};  // original stack layout
    char (&v105)[48] = *reinterpret_cast<char (*)[48]>(frame_ + 24);
    s64& v106 = *reinterpret_cast<s64*>(frame_ + 72);
    s64& v107 = *reinterpret_cast<s64*>(frame_ + 80);
    s32 v7 = 0;
    s32 v8 = 0;
    u32 v9 = 0;
    u32 v10 = 0;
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
    f64 v28 = 0;
    f64 v29 = 0;
    f64 v30 = 0;
    f64 v31 = 0;
    f64 v32 = 0;
    f64 v33 = 0;
    f64 v34 = 0;
    f64 v35 = 0;
    f64 v36 = 0;
    s16 v37 = 0;
    u64 v38 = 0;
    f64 v40 = 0;
    f64 v41 = 0;
    f64 v42 = 0;
    f64 v43 = 0;
    f64 v44 = 0;
    f64 v45 = 0;
    f64 v46 = 0;
    s32 v47 = 0;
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
    f64 v60 = 0;
    f64 v61 = 0;
    f64 v62 = 0;
    f64 v63 = 0;
    f64 v64 = 0;
    f64 v65 = 0;
    s32 v66 = 0;
    u64 v67 = 0;
    s32 v68 = 0;
    u32 v69 = 0;
    u64 v70 = 0;
    f64 v71 = 0;
    f64 v72 = 0;
    f64 v73 = 0;
    f64 v74 = 0;
    f64 v75 = 0;
    f64 v76 = 0;
    f64 v77 = 0;
    f64 v78 = 0;
    u32 v79 = 0;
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
    s32 result = 0;

  v7 = at<s16>(a1, 8) / 2;
  strcpy(P(v105), "!\"#$%&'())**++,,--..//001122233344455556666");
  { u64 id_ = name2id("noiz4"); v8 = (u32)(id_ >> 32); v9 = (u32)id_; }
  v106 = (u32)(at<s16>(a1, 4) ^ 0x80000000);
  v10 = v9;
  v11 = (f32)((f32)((f64)(s32)(((u32)(s64)(v106)) ^ 0x80000000)) / 100.0f);
  v12 = (f32)(0.5f + (f32)((f32)((f64)(s32)(((u32)(s64)(v106)) ^ 0x80000000)) / 100.0f));
  v13 = get_sin(0);
  v14 = (f32)(-64.0f * (f32)v13);
  v15 = get_cos(0);
  G<f32>(0x805305B0) = 524.0f + (f32)ppc_fmsubs(-64.0f, (f32)v15, (f32)v14);
  v16 = get_cos(0);
  v17 = (f32)(-64.0f * (f32)v16);
  v18 = get_sin(0);
  G<f32>(0x805305B8) = 0.0f;
  G<f32>(0x805305C0) = 0.0f;
  G<f32>(0x805305B4) = 336.0f + (f32)ppc_fmadds(-64.0f, (f32)v18, (f32)v17);
  G<s32>(0x805305BC) = P(v7 | (v7 << 8) | (v7 << 24) | (v7 << 16));
  G<f32>(0x805305C4) = v11;
  v19 = get_sin(0);
  v20 = (f32)(-64.0f * (f32)v19);
  v21 = get_cos(0);
  G<f32>(0x805305C8) = 524.0f + (f32)ppc_fmsubs(64.0f, (f32)v21, (f32)v20);
  v22 = get_cos(0);
  v23 = (f32)(-64.0f * (f32)v22);
  v24 = get_sin(0);
  G<f32>(0x805305D0) = 0.0f;
  G<s32>(0x805305D4) = P(v7 | (v7 << 8) | (v7 << 24) | (v7 << 16));
  G<f32>(0x805305CC) = 336.0f + (f32)ppc_fmadds(64.0f, (f32)v24, (f32)v23);
  G<f32>(0x805305D8) = 1.0f;
  G<f32>(0x805305DC) = v11;
  v25 = get_sin(0);
  v26 = (f32)(64.0f * (f32)v25);
  v27 = get_cos(0);
  G<f32>(0x805305E0) = 524.0f + (f32)ppc_fmsubs(-64.0f, (f32)v27, (f32)v26);
  v28 = get_cos(0);
  v29 = (f32)(64.0f * (f32)v28);
  v30 = get_sin(0);
  G<f32>(0x805305E8) = 0.0f;
  G<s32>(0x805305EC) = P(v7 | (v7 << 8) | (v7 << 24) | (v7 << 16));
  G<f32>(0x805305F0) = 0.0f;
  G<f32>(0x805305E4) = 336.0f + (f32)ppc_fmadds(-64.0f, (f32)v30, (f32)v29);
  G<f32>(0x805305F4) = v12;
  v31 = get_sin(0);
  v32 = (f32)(64.0f * (f32)v31);
  v33 = get_cos(0);
  G<f32>(0x805305F8) = 524.0f + (f32)ppc_fmsubs(64.0f, (f32)v33, (f32)v32);
  v34 = get_cos(0);
  v35 = (f32)(64.0f * (f32)v34);
  v36 = get_sin(0);
  G<f32>(0x80530600) = 0.0f;
  G<s32>(0x80530604) = P(v7 | (v7 << 8) | (v7 << 24) | (v7 << 16));
  G<f32>(0x80530608) = 1.0f;
  G<f32>(0x805305FC) = 336.0f + (f32)ppc_fmadds(64.0f, (f32)v36, (f32)v35);
  G<f32>(0x8053060C) = v12;
  disp_free_sprite(P((u8*)&G<f32>(0x805305B0)), 1, ((u64)(v8) << 32 | (u32)(v10)), 20, 6);
  v37 = mem<u16>(a1);
  if ( mem<u16>(a1) )
  {
    v38 = name2id("noiz6");
    v107 = (u32)((64 - mem<s16>(a1)) ^ 0x80000000);
    v106 = v107;
    v40 = (f32)((f64)(s32)(((u32)(s64)(v107)) ^ 0x80000000));
    v41 = get_sin(0);
    v42 = (f32)((f32)-v40 * (f32)v41);
    v43 = get_cos(0);
    G<f32>(0x80530610) = 522.0f + (f32)ppc_fmsubs((f32)-v40, (f32)v43, (f32)v42);
    v44 = get_cos(0);
    v45 = (f32)((f32)-v40 * (f32)v44);
    v46 = get_sin(0);
    G<f32>(0x80530618) = 0.0f;
    v47 = (s16)(2 * v37) | ((s16)(2 * v37) << 8) | ((s16)(2 * v37) << 24) | ((s16)(2 * v37) << 16);
    G<f32>(0x80530614) = 337.0f + (f32)ppc_fmadds((f32)-v40, (f32)v46, (f32)v45);
    G<s32>(0x8053061C) = P(v47);
    G<f32>(0x80530620) = 0.0f;
    G<f32>(0x80530624) = 0.0f;
    v48 = get_sin(0);
    v49 = (f32)((f32)-v40 * (f32)v48);
    v50 = get_cos(0);
    G<f32>(0x80530628) = 522.0f + (f32)ppc_fmsubs((f32)v40, (f32)v50, (f32)v49);
    v51 = get_cos(0);
    v52 = (f32)((f32)-v40 * (f32)v51);
    v53 = get_sin(0);
    G<f32>(0x80530630) = 0.0f;
    G<s32>(0x80530634) = P(v47);
    G<f32>(0x8053062C) = 337.0f + (f32)ppc_fmadds((f32)v40, (f32)v53, (f32)v52);
    G<f32>(0x80530638) = 1.0f;
    G<f32>(0x8053063C) = 0.0f;
    v54 = get_sin(0);
    v55 = (f32)((f32)v40 * (f32)v54);
    v56 = get_cos(0);
    G<f32>(0x80530640) = 522.0f + (f32)ppc_fmsubs((f32)-v40, (f32)v56, (f32)v55);
    v57 = get_cos(0);
    v58 = (f32)((f32)v40 * (f32)v57);
    v59 = get_sin(0);
    G<f32>(0x80530648) = 0.0f;
    G<s32>(0x8053064C) = P(v47);
    G<f32>(0x80530644) = 337.0f + (f32)ppc_fmadds((f32)-v40, (f32)v59, (f32)v58);
    G<f32>(0x80530650) = 0.0f;
    G<f32>(0x80530654) = 1.0f;
    v60 = get_sin(0);
    v61 = (f32)((f32)v40 * (f32)v60);
    v62 = get_cos(0);
    G<f32>(0x80530658) = 522.0f + (f32)ppc_fmsubs((f32)v40, (f32)v62, (f32)v61);
    v63 = get_cos(0);
    v64 = (f32)((f32)v40 * (f32)v63);
    v65 = get_sin(0);
    G<s32>(0x80530664) = P(v47);
    G<f32>(0x80530668) = 1.0f;
    G<f32>(0x8053065C) = 337.0f + (f32)ppc_fmadds((f32)v40, (f32)v65, (f32)v64);
    G<f32>(0x80530660) = 0.0f;
    G<f32>(0x8053066C) = 1.0f;
    disp_free_sprite(P((u8*)&G<f32>(0x80530610)), 1, v38, 20, 6);
  }
  v66 = at<s16>(a1, 2);
  if ( v66 < 60 )
  {
    v67 = name2id("noiz5");
    v68 = at<s16>(a1, 2);
    v69 = mem<u8>(gc<u8>(0x8024F0D8) + 1 * (v68));
    v70 = v67;
    v107 = (u32)(mem<u8>(gc<u8>(0x8024F0D8) + 1 * (v68)));
    v106 = (u32)(v69);
    v71 = (f32)((f64)(u32)((u32)(s64)(v106)));
    v72 = (f32)((f64)(u32)((u32)(s64)(v107)));
    v73 = get_sin(0);
    v74 = (f32)((f32)-v71 * (f32)v73);
    v75 = get_cos(0);
    G<f32>(0x80530670) = 522.0f + (f32)ppc_fmsubs((f32)-v71, (f32)v75, (f32)v74);
    v76 = get_cos(0);
    v77 = (f32)((f32)-v72 * (f32)v76);
    v78 = get_sin(0);
    G<f32>(0x80530678) = 0.0f;
    v79 = (128 - 2 * (u16)v66) | 0xFFFFFF00;
    G<f32>(0x80530674) = 337.0f + (f32)ppc_fmadds((f32)-v72, (f32)v78, (f32)v77);
    G<s32>(0x8053067C) = P(v79);
    G<f32>(0x80530680) = 0.0f;
    G<f32>(0x80530684) = 0.0f;
    v80 = get_sin(0);
    v81 = (f32)((f32)-v71 * (f32)v80);
    v82 = get_cos(0);
    G<f32>(0x80530688) = 522.0f + (f32)ppc_fmsubs((f32)v71, (f32)v82, (f32)v81);
    v83 = get_cos(0);
    v84 = (f32)((f32)-v72 * (f32)v83);
    v85 = get_sin(0);
    G<f32>(0x80530690) = 0.0f;
    G<s32>(0x80530694) = P(v79);
    G<f32>(0x8053068C) = 337.0f + (f32)ppc_fmadds((f32)v72, (f32)v85, (f32)v84);
    G<f32>(0x80530698) = 1.0f;
    G<f32>(0x8053069C) = 0.0f;
    v86 = get_sin(0);
    v87 = (f32)((f32)v71 * (f32)v86);
    v88 = get_cos(0);
    G<f32>(0x805306A0) = 522.0f + (f32)ppc_fmsubs((f32)-v71, (f32)v88, (f32)v87);
    v89 = get_cos(0);
    v90 = (f32)((f32)v72 * (f32)v89);
    v91 = get_sin(0);
    G<f32>(0x805306A8) = 0.0f;
    G<s32>(0x805306AC) = P(v79);
    G<f32>(0x805306A4) = 337.0f + (f32)ppc_fmadds((f32)-v72, (f32)v91, (f32)v90);
    G<f32>(0x805306B0) = 0.0f;
    G<f32>(0x805306B4) = 1.0f;
    v92 = get_sin(0);
    v93 = (f32)((f32)v71 * (f32)v92);
    v94 = get_cos(0);
    G<f32>(0x805306B8) = 522.0f + (f32)ppc_fmsubs((f32)v71, (f32)v94, (f32)v93);
    v95 = get_cos(0);
    v96 = (f32)((f32)v72 * (f32)v95);
    v97 = get_sin(0);
    G<s32>(0x805306C4) = P(v79);
    G<f32>(0x805306C8) = 1.0f;
    G<f32>(0x805306BC) = 337.0f + (f32)ppc_fmadds((f32)v72, (f32)v97, (f32)v96);
    G<f32>(0x805306C0) = 0.0f;
    G<f32>(0x805306CC) = 1.0f;
    disp_free_sprite(P((u8*)&G<f32>(0x80530670)), 1, v70, 18, 6);
  }
  disp_sprite(444, 264, 470, at<s16>(a1, 8) | 0xFFFFFF00, 18, 6, nullptr);
  return result;
}

// 8006E6DC disp_minimap_3d__FP12MINIMAP_WORK
s32 disp_minimap_3d(u8* a1) {
    u32 v1 = 0;
    u64 v4 = 0;
    u64 v5 = 0;
    s32* v6 = nullptr;
    f32* v7 = nullptr;
    s32 i = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    u64 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    f64 v16 = 0;
    f64 v17 = 0;
    f64 v18 = 0;
    s32 v19 = 0;
    u64 v20 = 0;
    f64 v21 = 0;
    f64 v22 = 0;
    f64 v23 = 0;
    f64 v24 = 0;
    f64 v25 = 0;
    s32 v26 = 0;
    u64 v27 = 0;
    f64 v28 = 0;
    u64 v29 = 0;
    u64 v30 = 0;
    s32 result = 0;
    s32 v32 = 0;
    s32 v33 = 0;
    f64 v35 = 0;
    f32 FP31 = 0;

  unit_matrix(P(a1 + 160));
  scale_matrix(2.5f, 0.0f, 2.5f, P(a1 + 160));
  rot_y_matrix(g_plYaw, P(a1 + 160));
  trans_matrix(g_plX, -100.0f, g_plZ, P(a1 + 160));
  v4 = name2id("M_ICON00");
  disp_mdl2( P(a1 + 160), v4, at<s16>(a1, 8) | 0xFFFFFF00, 3, -18, 0, 0.0f, 0.0f, 0);
  unit_matrix(P(a1 + 208));
  scale_matrix(2.5f, 0.0f, 2.5f, P(a1 + 208));
  rot_y_matrix(g_eyeYaw, P(a1 + 208));
  trans_matrix(g_plX, -100.0f, g_plZ, P(a1 + 208));
  v5 = name2id("M_ICON01");
  disp_mdl2( P(a1 + 208), v5, (at<s16>(a1, 8) << 8) | (at<s16>(a1, 8) << 24) | (at<s16>(a1, 8) << 16) | 0xFF, 3, -20, 0, 0.0f, 0.0f, 0);
  v6 = P(&G<s32>(0x8052F8B8));
  v7 = P((f32*)&G<u8>(0x8052F938));
  for ( i = 0; i < 32; ++i )
  {
    v9 = mem<s32>(v6);
    if ( mem<s32>(v6) && !mem<u16>(v9) )
    {
      unit_matrix(P((u8*)(v9 + 16)));
      v10 = mem<s32>(v6);
      v11 = mem<s16>(mem<s32>(v6) + 4);
      if ( (u16)v11 )
      {
        switch ( v11 )
        {
          case 1:
            FP31 = 1.0f;
            v1 = at<s16>(a1, 8) | 0xFF404000;
            break;
          case 2:
            FP31 = 1.25f;
            v1 = at<s16>(a1, 8) | 0xFFFF00;
            break;
          case 3:
            FP31 = 1.25f;
            v1 = at<s16>(a1, 8) | 0xFF404000;
            break;
          case 4:
            FP31 = 2.0f;
            v1 = at<s16>(a1, 8) | 0xFFFF00;
            break;
        }
      }
      else
      {
        FP31 = 1.0f;
        v1 = at<s16>(a1, 8) | 0xFFFF00;
      }
      if ( v11 == 4 )
      {
        unit_matrix(P((u8*)(v10 + 16)));
        scale_matrix(2.0f, 2.0f, 2.0f, P((u8*)(mem<s32>(v6) + 16)));
        rot_x_matrix(0x4000, P((u8*)(mem<s32>(v6) + 16)));
        trans_matrix(mem<f32>(mem<s32>(v6) + 8), -100.0f, mem<f32>(mem<s32>(v6) + 12), P((u8*)(mem<s32>(v6) + 16)));
        v12 = name2id("min_map");
        v13 = -1000.0f;
        v14 = 0.0f;
        mem<f32>(v7) = -1000.0f;
        v15 = 0.333f;
        mem<f32>(v7 + (1)) = v13;
        v16 = 1000.0f;
        mem<f32>(v7 + (2)) = v14;
        v17 = 1.0f;
        mem<f32>(v7 + (3)) = bits_f32(0xFFFFFFFFu);
        v18 = 0.666f;
        mem<f32>(v7 + (4)) = v15;
        mem<f32>(v7 + (5)) = v14;
        mem<f32>(v7 + (6)) = v16;
        mem<f32>(v7 + (7)) = v13;
        mem<f32>(v7 + (8)) = v14;
        mem<f32>(v7 + (9)) = bits_f32(0xFFFFFFFFu);
        mem<f32>(v7 + (10)) = v15;
        mem<f32>(v7 + (11)) = v17;
        mem<f32>(v7 + (12)) = v13;
        mem<f32>(v7 + (13)) = v16;
        mem<f32>(v7 + (14)) = v14;
        mem<f32>(v7 + (15)) = bits_f32(0xFFFFFFFFu);
        mem<f32>(v7 + (16)) = v18;
        mem<f32>(v7 + (17)) = v14;
        mem<f32>(v7 + (18)) = v16;
        mem<f32>(v7 + (19)) = v16;
        mem<f32>(v7 + (20)) = v14;
        mem<f32>(v7 + (21)) = bits_f32(0xFFFFFFFFu);
        mem<f32>(v7 + (22)) = v18;
        mem<f32>(v7 + (23)) = v17;
        disp_free_poly(P((u8*)v7), 1, P((u8*)(mem<s32>(v6) + 16)), v12, 3, 6, -18);
      }
      else
      {
        if ( g_stage == 2 && g_area == 13 )
          v19 = -1500;
        else
          v19 = 0;
        if ( v11 == 1 || v11 == 3 )
        {
          FP31 = (f32)(9000.0f * at<f32>(a1, 12));
          v1 = at<s16>(a1, 8) | 0xFF00;
          unit_matrix(P((u8*)(v10 + 16)));
          scale_matrix( (f32)(1.5f + (f32)(-0.0134f * (f32)((f32)FP31 / 300.0f))), (f32)(1.5f + (f32)(-0.0134f * (f32)((f32)FP31 / 300.0f))), (f32)(1.5f + (f32)(-0.0134f * (f32)((f32)FP31 / 300.0f))), P((u8*)(mem<s32>(v6) + 16)));
          rot_z_matrix(-16384, P((u8*)(mem<s32>(v6) + 16)));
          rot_x_matrix(0x4000, P((u8*)(mem<s32>(v6) + 16)));
          v35 = v19 ^ 0x80000000;
          trans_matrix( (f32)((f32)((f32)4.503601774854144e15 - (f32)4503601774854144.0) + mem<f32>(mem<s32>(v6) + 8)), -100.0f, (f32)((f32)((f64)(s32)(((u32)(s64)(v35)) ^ 0x80000000)) + mem<f32>(mem<s32>(v6) + 12)), P((u8*)(mem<s32>(v6) + 16)));
          v20 = name2id("min_map");
          v21 = -2000.0f;
          v22 = 0.0f;
          mem<f32>(v7) = -2000.0f;
          v23 = 0.666f;
          mem<f32>(v7 + (1)) = v21;
          v24 = 2000.0f;
          mem<f32>(v7 + (2)) = v22;
          v25 = 1.0f;
          mem<f32>(v7 + (3)) = bits_f32(0xFFFFFFFFu);
          mem<f32>(v7 + (4)) = v23;
          mem<f32>(v7 + (5)) = v22;
          mem<f32>(v7 + (6)) = v24;
          mem<f32>(v7 + (7)) = v21;
          mem<f32>(v7 + (8)) = v22;
          mem<f32>(v7 + (9)) = bits_f32(0xFFFFFFFFu);
          mem<f32>(v7 + (10)) = v23;
          mem<f32>(v7 + (11)) = v25;
          mem<f32>(v7 + (12)) = v21;
          mem<f32>(v7 + (13)) = v24;
          mem<f32>(v7 + (14)) = v22;
          mem<f32>(v7 + (15)) = bits_f32(0xFFFFFFFFu);
          mem<f32>(v7 + (16)) = v25;
          mem<f32>(v7 + (17)) = v22;
          mem<f32>(v7 + (18)) = v24;
          mem<f32>(v7 + (19)) = v24;
          mem<f32>(v7 + (20)) = v22;
          mem<f32>(v7 + (21)) = bits_f32(0xFFFFFFFFu);
          mem<f32>(v7 + (22)) = v25;
          mem<f32>(v7 + (23)) = v25;
          disp_free_poly(P((u8*)v7), 1, P((u8*)(mem<s32>(v6) + 16)), v20, 3, 6, -18);
        }
        else
        {
          v26 = mem<s16>(v10 + 2);
          if ( v26 == 1 || v26 == 3 )
          {
            scale_matrix(FP31, 0.0f, (f32)(2.0f * (f32)FP31), P((u8*)(v10 + 16)));
          }
          else if ( (u16)v26 && v26 != 2 )
          {
            scale_matrix(FP31, 0.0f, FP31, P((u8*)(v10 + 16)));
          }
          else
          {
            scale_matrix((f32)(2.0f * (f32)FP31), 0.0f, FP31, P((u8*)(v10 + 16)));
          }
          trans_matrix(mem<f32>(mem<s32>(v6) + 8), -100.0f, mem<f32>(mem<s32>(v6) + 12), P((u8*)(mem<s32>(v6) + 16)));
          v27 = name2id("cube");
          disp_mdl2(P((u8*)(mem<s32>(v6) + 16)), v27, v1, 3, -17, 0, 0.0f, 0.0f, 0);
        }
      }
    }
    v7 += 24;
    ++v6;
  }
  v28 = (f32)(-0.0134f * (f32)((f32)(9000.0f * at<f32>(a1, 12)) / 300.0f));
  if ( G<s32>(0x805305A8) == g_stage && G<s32>(0x805305AC) == g_area )
  {
    unit_matrix(P(a1 + 112));
    scale_matrix( (f32)(1.5f + (f32)v28), (f32)(1.5f + (f32)v28), (f32)(1.5f + (f32)v28), P(a1 + 112));
    rot_z_matrix(-16384, P(a1 + 112));
    rot_x_matrix(0x4000, P(a1 + 112));
    trans_matrix(G<f32>(0x8053059C), -100.0f, G<f32>(0x805305A0), P(a1 + 112));
    v29 = name2id("min_map");
    G<f32>(0x80530538) = -2000.0f;
    G<f32>(0x8053053C) = -2000.0f;
    G<f32>(0x80530540) = 0.0f;
    G<s32>(0x80530544) = -1;
    G<f32>(0x80530548) = 0.0f;
    G<f32>(0x8053054C) = 0.0f;
    G<f32>(0x80530550) = 2000.0f;
    G<f32>(0x80530554) = -2000.0f;
    G<f32>(0x80530558) = 0.0f;
    G<s32>(0x8053055C) = -1;
    G<f32>(0x80530560) = 0.0f;
    G<f32>(0x80530564) = 1.0f;
    G<f32>(0x80530568) = -2000.0f;
    G<f32>(0x8053056C) = 2000.0f;
    G<f32>(0x80530570) = 0.0f;
    G<s32>(0x80530574) = -1;
    G<f32>(0x80530578) = 0.333f;
    G<f32>(0x8053057C) = 0.0f;
    G<f32>(0x80530580) = 2000.0f;
    G<f32>(0x80530584) = 2000.0f;
    G<f32>(0x80530588) = 0.0f;
    G<s32>(0x8053058C) = -1;
    G<f32>(0x80530590) = 0.333f;
    G<f32>(0x80530594) = 1.0f;
    disp_free_poly(P((u8*)&G<f32>(0x80530538)), 1, P(a1 + 112), v29, 3, 6, -18);
  }
  unit_matrix(P(a1 + 64));
  trans_matrix(0.0f, -1000.0f, 0.0f, P(a1 + 64));
  v30 = name2id("win_nb3");
  disp_mdl2( P(a1 + 64), v30, at<s16>(a1, 8) | 0xFFFF00, 3, -18, 0, 0.0f, 0.0f, 0);
  if ( at<u32>(a1, 256) )
  {
    v32 = 0;
    v33 = mem<s16>(gc<u8>(0x804A21D0) + 2 * (32 * g_stage + g_area));
    do
    {
      if ( ((v33 >> v32) & 1) != 0 )
        disp_scm(g_area - 1, v32);
      ++v32;
    }
    while ( v32 < 16 );
    result = g_stage << 6;
    mem<s16>(gc<u8>(0x804A21D0) + 2 * (32 * g_stage + g_area)) = P(v33);
  }
  return result;
}

// 8006EE98 minimap__FP7task_st
void minimap(task_st* t) {
    u8* v2 = nullptr;
    s32 result = 0;
    s32 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    s16 v7 = 0;
    s16 v8 = 0;

  v2 = P(&t->at<u8>(24));
  if ( g_dispMode == 1 )
  {
    if ( !g_plMode || g_plMode == 1 )
    {
      v4 = t->at<s16>(32);
      if ( v4 < 255 )
      {
        at<u16>(v2, 8) = P(v4 + 31);
        if ( at<s16>(v2, 8) > 255 )
          at<u16>(v2, 8) = 255;
      }
      result = (s32)&g_frameCount;
      if ( g_pauseCount != 3 )
      {
        if ( g_pauseCount )
        {
          v5 = (f32)(9000.0f * at<f32>(v2, 12));
        }
        else
        {
          if ( (g_pad[0].trig & 0x10) != 0 )
          {
            v6 = 0.0f;
            at<f32>(v2, 12) = at<f32>(v2, 12) + 1.0f;
            if ( at<f32>(v2, 12) > v6 )
              at<f32>(v2, 12) = -1.0f;
          }
          v5 = (f32)(9000.0f * at<f32>(v2, 12));
          if ( at<u16>(v2, 6) )
          {
            --at<u16>(v2, 6);
          }
          else
          {
            v7 = at<u16>(v2, 4) - 1;
            at<u16>(v2, 4) = P(v7);
            if ( v7 <= 0 )
            {
              at<u16>(v2, 4) = 100;
              at<u16>(v2, 6) = 90;
            }
            if ( at<u16>(v2, 4) == 76 )
            {
              mem<u16>(v2) = 40;
              at<u16>(v2, 2) = 0;
            }
          }
          if ( mem<u16>(v2) )
            --mem<u16>(v2);
          v8 = at<u16>(v2, 2) + 1;
          at<u16>(v2, 2) = P(v8);
          if ( v8 >= 60 )
            at<u16>(v2, 2) = 60;
        }
        unit_matrix(P(v2 + 16));
        rot_x_matrix(-16384, P(v2 + 16));
        trans_matrix(g_plX, (f32)((f32)v5 - 30000.0f), g_plZ, P(v2 + 16));
        set_win_camera(P(v2 + 16), 512.0f);
        disp_panel(444, 264, 604, 408, 0x8000u, -2, 12);
        disp_minimap_3d(P(v2));
        result = disp_minimap_2d_cocpit(P(v2));
      }
    }
    else
    {
      result = 0;
      at<u16>(v2, 8) = 0;
      g_dispMode = 1;
    }
  }
  else
  {
    result = 0;
    at<u16>(v2, 8) = 0;
    g_dispMode = 1;
  }
  return;
}

// 8006F0C8 make_minimap__FP7task_st
void make_minimap(task_st* t) {
    alignas(8) u8 frame_[32] = {};  // original stack layout
    s16& v4 = *reinterpret_cast<s16*>(frame_ + 8);
    s16 (&v5)[3] = *reinterpret_cast<s16 (*)[3]>(frame_ + 10);
    f64& v6 = *reinterpret_cast<f64*>(frame_ + 16);
    u8* task__FPFP7task_st_vP7task_stUl = nullptr;
    f64 v2 = 0;
    s32 result = 0;

  task__FPFP7task_st_vP7task_stUl = P((u8*)make_task(minimap, P(t), 0x242A0000u));
  get_arc_index(2, 21, P(v5), P(&v4));
  v2 = 0.0f;
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 280) = P(v4 - v5[0] + 1);
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 28) = 100;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 30) = 0;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 24) = 0;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 26) = 60;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 32) = 0;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 36) = v2;
  result = g_sclCur;
  G<s32>(0x805ABD38) = P(g_sclCur);
  if ( G<s32>(0x805ABD30) == 1 )
  {
    v6 = g_plYaw ^ 0x80000000;
    G<s16>(0x80530598) = 0;
    result = g_stage;
    G<f32>(0x8053059C) = g_plX;
    G<f32>(0x805305A0) = g_plZ;
    G<f32>(0x805305A4) = (f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000);
    G<s32>(0x805305A8) = P(g_stage);
    G<s32>(0x805305AC) = P(g_area);
  }
  G<s32>(0x805ABD30) = 0;
  return;
}

// 8006F1CC last_door_flg_clear__Fv
s32 last_door_flg_clear() {
  G<s32>(0x805ABD30) = 0;
  G<s32>(0x805ABD34) = 0;
  G<s32>(0x805305A8) = 0;
  return (s32)&G<s16>(0x80530598);
}

// 8006F1E8 last_door_flg_seton__Fi
f32 last_door_flg_seton(s32 a1) {
    s32 v1 = 0;
    s32 v2 = 0;
    s32 v3 = 0;
    f64 v5 = 0;
    f64 v6 = 0;

  v1 = mem<u32>((char*)(gc<u8>(0x802BDD08)) + (((u32)a1 >> 9) & 0x7F80) + (((u32)a1 >> 6) & 0x3FC));
  v2 = mem<u32>(v1 + 8);
  v3 = mem<s16>(v1 + 12);
  if ( v3 > 0 )
  {
    do
    {
      if ( mem<u32>(v2) == (u8)a1 )
        break;
      v2 += 24;
      --v3;
    }
    while ( v3 );
  }
  G<s16>(0x80530598) = 0;
  G<f32>(0x8053059C) = 0.1 + mem<f32>(v2 + 4);
  v5 = 0.1 + mem<f32>(v2 + 8);
  G<s32>(0x805305A8) = P(byte1(a1));
  G<s32>(0x805305AC) = P(byte2(a1));
  G<f32>(0x805305A0) = v5;
  v6 = mem<s16>(v2 + 12) ^ 0x80000000;
  G<f32>(0x805305A4) = (f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000);
  return 0.0f;
}

// 8006F29C last_door_flg_on__Fv
s32 last_door_flg_on() {
  G<s32>(0x805ABD30) = 1;
  G<s32>(0x805ABD34) = P(g_area);
  return (s32)&g_frameCount;
}
