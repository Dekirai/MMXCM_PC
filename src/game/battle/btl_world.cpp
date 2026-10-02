// btl_world.o: draft translation, see work/tools/dec2cpp.py.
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

// 801253CC b_make_b0703_efc__FP7task_stPc
s32 b_make_b0703_efc(task_st* t, const char* a2) {
  return make_efc(495, 0, 0, 0, P(t), 0.0f, 0.0f, 0.0f, 1.0f);
}

// 80125410 b1000_rotor_task__FP7task_st
void b1000_rotor_task(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s16 v5 = 0;
    s16 v6 = 0;
    f64 v8 = 0;
    s32 v9 = 0;
    char* v10 = nullptr;
    s32 v11 = 0;
    u32 v12 = 0;
    u64 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    u32 v16 = 0;
    u64 v17 = 0;
    f64 v18 = 0;
    f64 v19 = 0;
    f64 v20 = 0;
    f64 v21 = 0;
    f64 v22 = 0;
    f64 v23 = 0;
    f64 v24 = 0;
    f64 v25 = 0;
    f64 v26 = 0;

  if ( t->at<u32>(40) != mem<s16>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 2) )
    return kill_task(P(t));
  if ( t->at<u8>(28) )
  {
    if ( mem<u16>(G<s32>(0x805ABDF8) + 43896 * t->at<s16>(124) + 6) != 4 )
      t->at<u8>(28) = 0;
  }
  else
  {
    v3 = 3;
    v4 = 131688;
    do
    {
      if ( b_life_check(v3) && mem<u16>(G<s32>(0x805ABDF8) + v4 + 6) == 4 && mem<u16>(G<s32>(0x805ABDF8) + v4 + 8) == 197 )
      {
        t->at<u16>(124) = P(v3);
        t->at<u8>(28) = 1;
      }
      ++v3;
      v4 += 43896;
    }
    while ( v3 < 7 );
  }
  if ( t->at<u8>(28) )
  {
    if ( !t->at<u16>(122) )
    {
      v6 = t->at<u16>(120) + 40;
      t->at<u16>(120) = P(v6);
      if ( v6 > 2000 )
      {
        t->at<u16>(120) = 2000;
        t->at<u16>(122) = 1;
      }
    }
  }
  else
  {
    v5 = t->at<u16>(120) - 40;
    t->at<u16>(120) = P(v5);
    if ( v5 < 100 )
    {
      t->at<u16>(120) = 100;
      t->at<u16>(122) = 0;
    }
  }
  v19 = t->at<s16>(114) ^ 0x80000000;
  v20 = t->at<s16>(120) ^ 0x80000000;
  v8 = 100.0f;
  v18 = t->at<s16>(108) ^ 0x80000000;
  t->at<u16>(108) = P((s32)(f32)((f32)((f64)(s32)(((u32)(s64)(v18)) ^ 0x80000000)) + (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v19)) ^ 0x80000000)) * (f32)((f64)(s32)(((u32)(s64)(v20)) ^ 0x80000000))) / 100.0f)));
  v22 = t->at<s16>(116) ^ 0x80000000;
  v23 = t->at<s16>(120) ^ 0x80000000;
  v21 = t->at<s16>(110) ^ 0x80000000;
  t->at<u16>(110) = P((s32)(f32)((f32)((f64)(s32)(((u32)(s64)(v21)) ^ 0x80000000)) + (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v22)) ^ 0x80000000)) * (f32)((f64)(s32)(((u32)(s64)(v23)) ^ 0x80000000))) / (f32)v8)));
  v25 = t->at<s16>(118) ^ 0x80000000;
  v26 = t->at<s16>(120) ^ 0x80000000;
  v24 = t->at<s16>(112) ^ 0x80000000;
  t->at<u16>(112) = P((s32)(f32)((f32)((f64)(s32)(((u32)(s64)(v24)) ^ 0x80000000)) + (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v25)) ^ 0x80000000)) * (f32)((f64)(s32)(((u32)(s64)(v26)) ^ 0x80000000))) / (f32)v8)));
  result = G<s32>(0x805ABDF8) + 589824;
  if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 1) != 0 )
  {
    unit_matrix(P(&t->at<u8>(60)));
    rot_z_matrix(t->at<u16>(112), P(&t->at<u8>(60)));
    rot_x_matrix(t->at<u16>(108), P(&t->at<u8>(60)));
    rot_y_matrix(t->at<u16>(110), P(&t->at<u8>(60)));
    trans_matrix(t->at<f32>(48), t->at<f32>(52), t->at<f32>(56), P(&t->at<u8>(60)));
    v9 = t->at<u32>(44);
    v10 = P(mem<u32>(v9 + 24));
    if ( v10 )
    {
      v11 = mem<u32>(G<s32>(0x805ABDF8) + 614608);
      v12 = mem<u32>(G<s32>(0x805ABDF8) + 614612);
      if ( mem<s16>(v9 + 20) != -1 )
      {
        v11 = mem<s16>(v9 + 20);
        v12 = -1;
      }
      v13 = name2id(P(v10));
      disp_mdl3(P(&t->at<u8>(60)), v13, v12, v11, 0, 0, -1);
    }
    v14 = t->at<u32>(44);
    result = mem<u32>(v14 + 28);
    if ( result )
    {
      v15 = mem<u32>(G<s32>(0x805ABDF8) + 614608);
      v16 = mem<u32>(G<s32>(0x805ABDF8) + 614612);
      if ( mem<s16>(v14 + 22) != -1 )
      {
        v15 = mem<s16>(v14 + 22);
        v16 = -1;
      }
      v17 = name2id(P((char*)result));
      return disp_mdl3(P(&t->at<u8>(60)), v17, v16, v15, 0, 0, -1);
    }
  }
  return;
}

// 801257C0 b_make_b1000_rotor__FP7task_stPc
s32 b_make_b1000_rotor(task_st* t, const char* a2) {
    s32 task__FPFP7task_st_vP7task_stUl = 0;
    u16* v4 = nullptr;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;

  task__FPFP7task_st_vP7task_stUl = b_make_task( b1000_rotor_task, P(t), P(t->at<u32>(20) - 1));
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 44) = P(a2);
  v4 = P((u16*)task__FPFP7task_st_vP7task_stUl);
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 40) = P(mem<s16>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 2));
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 48) = mem<f32>(a2 + 8);
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 52) = mem<f32>(a2 + 12);
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 56) = mem<f32>(a2 + 16);
  if ( (mem<u32>(a2) & 1) != 0 )
    mem<u16>(task__FPFP7task_st_vP7task_stUl + 108) = P(mem<u16>(a2 + 4));
  if ( (mem<u32>(a2) & 2) != 0 )
    mem<u16>(task__FPFP7task_st_vP7task_stUl + 110) = P(mem<u16>(a2 + 4));
  if ( (mem<u32>(a2) & 4) != 0 )
    mem<u16>(task__FPFP7task_st_vP7task_stUl + 112) = P(mem<u16>(a2 + 4));
  if ( (mem<u32>(a2) & 0x10) != 0 )
  {
    v6 = ((game_rand() % 360) << 16) ^ 0x80000000;
    mem<u16>(v4 + (54)) += (s32)(((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) / 360.0);
  }
  if ( (mem<u32>(a2) & 0x20) != 0 )
  {
    v7 = ((game_rand() % 360) << 16) ^ 0x80000000;
    mem<u16>(v4 + (55)) += (s32)(((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000)) / 360.0);
  }
  if ( (mem<u32>(a2) & 0x40) != 0 )
  {
    v8 = ((game_rand() % 360) << 16) ^ 0x80000000;
    mem<u16>(v4 + (56)) += (s32)(((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)) / 360.0);
  }
  if ( (mem<u32>(a2) & 0x100) != 0 )
    mem<u16>(v4 + (57)) = P(mem<u16>(a2 + 6));
  if ( (mem<u32>(a2) & 0x200) != 0 )
    mem<u16>(v4 + (58)) = P(mem<u16>(a2 + 6));
  if ( (mem<u32>(a2) & 0x400) != 0 )
    mem<u16>(v4 + (59)) = P(mem<u16>(a2 + 6));
  mem<u16>(v4 + (60)) = 100;
  mem<u16>(v4 + (61)) = 0;
  return 100;
}

// 80125A24 b_s10m06_task__FP7task_st
void b_s10m06_task(task_st* t) {
    s32 result = 0;
    f64 v4 = 0;
    bool v5 = 0;
    bool v6 = 0;
    s32 v7 = 0;
    u32 v8 = 0;
    u64 v9 = 0;
    s32 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    u64 v18 = 0;
    f64 v19 = 0;

  if ( t->at<u32>(40) != mem<s16>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 2) )
    return kill_task(P(t));
  t->at<u16>(152) += t->at<u16>(154);
  v19 = t->at<s16>(156) ^ 0x80000000;
  v4 = (f32)(t->at<f32>(48) + (f32)((f64)(s32)(((u32)(s64)(v19)) ^ 0x80000000)));
  v5 = v4 < -10000.0f;
  v6 = v4 == -10000.0f;
  t->at<f32>(48) = t->at<f32>(48) + (f32)((f64)(s32)(((u32)(s64)(v19)) ^ 0x80000000));
  if ( v5 || v6 )
    t->at<f32>(48) = 0.0f;
  result = G<s32>(0x805ABDF8);
  if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 1) != 0 )
  {
    v7 = mem<u32>(G<s32>(0x805ABDF8) + 614608);
    v8 = mem<u32>(G<s32>(0x805ABDF8) + 614612);
    unit_matrix(P(&t->at<u8>(56)));
    rot_y_matrix(t->at<u16>(152), P(&t->at<u8>(56)));
    trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(56)));
    v9 = name2id("s10m06");
    disp_mdl3(P(&t->at<u8>(56)), v9, v8, v7, 0, 0, -1);
    v10 = t->at<u32>(60);
    v11 = 0.0f;
    t->at<u32>(104) = P(t->at<u32>(56));
    v12 = 10000.0f;
    t->at<u32>(108) = P(v10);
    v13 = t->at<u32>(68);
    t->at<u32>(112) = P(t->at<u32>(64));
    t->at<u32>(116) = P(v13);
    v14 = t->at<u32>(76);
    t->at<u32>(120) = P(t->at<u32>(72));
    t->at<u32>(124) = P(v14);
    v15 = t->at<u32>(84);
    t->at<u32>(128) = P(t->at<u32>(80));
    t->at<u32>(132) = P(v15);
    v16 = t->at<u32>(92);
    t->at<u32>(136) = P(t->at<u32>(88));
    t->at<u32>(140) = P(v16);
    v17 = t->at<u32>(100);
    t->at<u32>(144) = P(t->at<u32>(96));
    t->at<u32>(148) = P(v17);
    trans_matrix(v11, v12, v11, P(&t->at<u8>(104)));
    v18 = name2id("s10m06");
    return disp_mdl3(P(&t->at<u8>(104)), v18, v8, v7, 0, 0, -1);
  }
  return;
}

// 80125BEC b_make_s10m06__FP7task_stPc
s32 b_make_s10m06(task_st* t, const char* a2) {
    s32 task__FPFP7task_st_vP7task_stUl = 0;
    s32 result = 0;
    f64 v5 = 0;

  task__FPFP7task_st_vP7task_stUl = b_make_task( b_s10m06_task, P(t), P(t->at<u32>(20) - 1));
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 40) = P(mem<s16>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 2));
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 44) = mem<f32>(a2);
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 48) = mem<f32>(a2 + 4);
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 52) = mem<f32>(a2 + 8);
  v5 = ((game_rand() % 360) << 16) ^ 0x80000000;
  result = (s32)(((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)) / 360.0);
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 152) = P(result);
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 154) = 546;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 156) = -23;
  return result;
}

// 80125CD8 b_s10m05_task__FP7task_st
void b_s10m05_task(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    u32 v6 = 0;
    u64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;

  if ( t->at<u32>(40) != mem<s16>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 2) )
    return kill_task(P(t));
  v3 = (s32)(1800 * mem<u32>(G<s32>(0x805ABDF8) + 614588)) / 30000;
  if ( t->at<f32>(48) <= (f64)0.0f )
  {
    v9 = (v3 << 16) ^ 0x80000000;
    v4 = -(s32)(((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)) / 360.0);
  }
  else
  {
    v8 = (v3 << 16) ^ 0x80000000;
    v4 = (s32)(((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)) / 360.0);
  }
  t->at<u16>(46) = P(v4);
  result = G<s32>(0x805ABDF8);
  if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 1) != 0 )
  {
    v5 = mem<u32>(G<s32>(0x805ABDF8) + 614608);
    v6 = mem<u32>(G<s32>(0x805ABDF8) + 614612);
    unit_matrix(P(&t->at<u8>(60)));
    rot_z_matrix(t->at<u16>(46), P(&t->at<u8>(60)));
    rot_y_matrix(t->at<u16>(44), P(&t->at<u8>(60)));
    trans_matrix(t->at<f32>(48), t->at<f32>(52), t->at<f32>(56), P(&t->at<u8>(60)));
    v7 = name2id("s10m05");
    return disp_mdl3(P(&t->at<u8>(60)), v7, v6, v5, 0, 0, -1);
  }
  return;
}

// 80125E5C b_make_s10m05__FP7task_stPc
s32 b_make_s10m05(task_st* t, const char* a2) {
    s32 result = 0;

  result = b_make_task(b_s10m05_task, P(t), P(t->at<u32>(20) - 1));
  mem<u32>(result + 40) = P(mem<s16>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 2));
  mem<f32>(result + 48) = mem<f32>(a2 + 4);
  mem<f32>(result + 52) = mem<f32>(a2 + 8);
  mem<f32>(result + 56) = mem<f32>(a2 + 12);
  mem<u16>(result + 44) = P(mem<u16>(a2));
  return result;
}

// 80125ED4 b_b1003_1_task__FP7task_st
void b_b1003_1_task(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    s32 v6 = 0;
    u32 v7 = 0;
    u64 v8 = 0;
    u64 v9 = 0;
    f64 v10 = 0;

  if ( t->at<u32>(40) != mem<s16>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 2) )
    return kill_task(P(t));
  if ( t->at<u8>(24) == 1 )
  {
    v4 = 100.0f;
    t->at<f32>(48) = t->at<f32>(48) + t->at<f32>(44);
    if ( t->at<f32>(48) >= v4 )
      t->at<f32>(48) = v4;
    t->at<f32>(56) = t->at<f32>(56) + t->at<f32>(48);
    v10 = ((s32)t->at<f32>(56) % 30000) ^ 0x80000000;
    t->at<f32>(56) = (f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000);
  }
  else if ( !t->at<u8>(24) && mem<u32>(G<s32>(0x805ABDF8) + 614584) == 1 )
  {
    v3 = 0.0f;
    t->at<f32>(44) = 0.5f;
    t->at<f32>(48) = v3;
    ++t->at<u8>(24);
  }
  mem<u32>(G<s32>(0x805ABDF8) + 614588) = P((s32)t->at<f32>(56));
  result = G<s32>(0x805ABDF8);
  if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 1) != 0 )
  {
    v6 = mem<u32>(G<s32>(0x805ABDF8) + 614608);
    v7 = mem<u32>(G<s32>(0x805ABDF8) + 614612);
    unit_matrix(P(&t->at<u8>(64)));
    trans_matrix(0.0f, t->at<f32>(56), 0.0f, P(&t->at<u8>(64)));
    unit_matrix(P(&t->at<u8>(112)));
    trans_matrix(0.0f, (f32)(t->at<f32>(56) - 30000.0f), 0.0f, P(&t->at<u8>(112)));
    v8 = name2id("b1003_1");
    disp_mdl3(P(&t->at<u8>(64)), v8, v7, v6, 0, 0, -1);
    v9 = name2id("b1003_1");
    return disp_mdl3(P(&t->at<u8>(112)), v9, v7, v6, 0, 0, -1);
  }
  return;
}

// 801260DC b_make_b1003_1__FP7task_stPc
s32 b_make_b1003_1(task_st* t, const char* a2) {
    s32 result = 0;
    f64 v3 = 0;

  result = b_make_task(b_b1003_1_task, P(t), P(t->at<u32>(20) + 1));
  v3 = 0.0f;
  mem<u32>(result + 40) = P(mem<s16>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 2));
  mem<f32>(result + 56) = v3;
  return result;
}

// 8012612C b_b1000_347_task__FP7task_st
void b_b1000_347_task(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    f64 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    u64 v7 = 0;

  if ( t->at<u32>(40) != mem<s16>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 2) )
    return kill_task(P(t));
  v3 = (s8)t->at<u8>(24);
  if ( v3 == 2 )
  {
    v4 = 0.0f;
    t->at<f32>(100) = t->at<f32>(100) + t->at<f32>(92);
    if ( t->at<f32>(100) >= v4 )
    {
      t->at<u32>(32) = 0;
      ++t->at<u8>(24);
    }
  }
  else if ( v3 >= 2 )
  {
    if ( v3 < 4 && (s32)++t->at<u32>(32) >= 60 )
      t->at<u8>(24) = 0;
  }
  else if ( t->at<u8>(24) )
  {
    if ( v3 >= 0 && (s32)++t->at<u32>(32) >= 60 )
      ++t->at<u8>(24);
  }
  else
  {
    t->at<f32>(100) = t->at<f32>(100) - t->at<f32>(92);
    if ( t->at<f32>(100) < -t->at<f32>(96) )
    {
      t->at<u32>(32) = 0;
      ++t->at<u8>(24);
    }
  }
  result = G<s32>(0x805ABDF8) + 589824;
  if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 1) != 0 )
  {
    unit_matrix(P(&t->at<u8>(44)));
    trans_matrix(0.0f, t->at<f32>(100), 0.0f, P(&t->at<u8>(44)));
    v5 = G<s32>(0x805ABDF8);
    v6 = mem<u32>(G<s32>(0x805ABDF8) + 614608);
    v7 = name2id(P(t->at<u32>(104)));
    return disp_mdl3(P(&t->at<u8>(44)), v7, P(mem<u32>(v5 + 614612)), v6, 0, 0, -1);
  }
  return;
}

// 801262E8 b_make_b1000_347__FP7task_stPc
f32 b_make_b1000_347(task_st* t, const char* a2) {
    s32 task__FPFP7task_st_vP7task_stUl = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  task__FPFP7task_st_vP7task_stUl = b_make_task( b_b1000_347_task, P(t), P(t->at<u32>(20) - 1));
  v4 = 0.0f;
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 40) = P(mem<s16>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 2));
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 92) = mem<f32>(a2);
  v5 = mem<f32>(a2 + 4);
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 96) = mem<f32>(a2 + 4);
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 100) = v4;
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 104) = P(mem<u32>(a2 + 8));
  return (f32)v5;
}

// 80126360 lensf_task__FP7task_st
void lensf_task(task_st* t) {
  if ( t->at<u32>(40) != mem<s16>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 2) )
    return kill_task(P(t));
  if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 1) != 0 )
    return fog_disable();
  return;
}

// 801263B0 b_make_lensf__FP7task_stPc
s32 b_make_lensf(task_st* t, const char* a2) {
    s32 task__FPFP7task_st_vP7task_stUl = 0;

  task__FPFP7task_st_vP7task_stUl = b_make_task( lensf_task, P(t), P(t->at<u32>(20) - 1));
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 40) = P(mem<s16>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 2));
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 44) = mem<f32>(a2);
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 48) = mem<f32>(a2 + 4);
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 52) = mem<f32>(a2 + 8);
  return init_lens_flare( mem<f32>(task__FPFP7task_st_vP7task_stUl + 44), mem<f32>(task__FPFP7task_st_vP7task_stUl + 48), mem<f32>(task__FPFP7task_st_vP7task_stUl + 52));
}

// 80126430 rotor_task__FP7task_st
void rotor_task(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    char* v4 = nullptr;
    s32 v5 = 0;
    u32 v6 = 0;
    u64 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    u32 v10 = 0;
    u64 v11 = 0;

  if ( t->at<u32>(40) != mem<s16>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 2) )
    return kill_task(P(t));
  t->at<u16>(108) += t->at<u16>(114);
  t->at<u16>(110) += t->at<u16>(116);
  t->at<u16>(112) += t->at<u16>(118);
  result = G<s32>(0x805ABDF8) + 589824;
  if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 1) != 0 )
  {
    unit_matrix(P(&t->at<u8>(60)));
    rot_z_matrix(t->at<u16>(112), P(&t->at<u8>(60)));
    rot_x_matrix(t->at<u16>(108), P(&t->at<u8>(60)));
    rot_y_matrix(t->at<u16>(110), P(&t->at<u8>(60)));
    trans_matrix(t->at<f32>(48), t->at<f32>(52), t->at<f32>(56), P(&t->at<u8>(60)));
    v3 = t->at<u32>(44);
    v4 = P(mem<u32>(v3 + 24));
    if ( v4 )
    {
      v5 = mem<u32>(G<s32>(0x805ABDF8) + 614608);
      v6 = mem<u32>(G<s32>(0x805ABDF8) + 614612);
      if ( mem<s16>(v3 + 20) != -1 )
      {
        v5 = mem<s16>(v3 + 20);
        v6 = -1;
      }
      v7 = name2id(P(v4));
      disp_mdl3(P(&t->at<u8>(60)), v7, v6, v5, 0, 0, -1);
    }
    v8 = t->at<u32>(44);
    result = mem<u32>(v8 + 28);
    if ( result )
    {
      v9 = mem<u32>(G<s32>(0x805ABDF8) + 614608);
      v10 = mem<u32>(G<s32>(0x805ABDF8) + 614612);
      if ( mem<s16>(v8 + 22) != -1 )
      {
        v9 = mem<s16>(v8 + 22);
        v10 = -1;
      }
      v11 = name2id(P((char*)result));
      return disp_mdl3(P(&t->at<u8>(60)), v11, v10, v9, 0, 0, -1);
    }
  }
  return;
}

// 801265D0 b_make_rotor2__FP7task_stPc
s32 b_make_rotor2(task_st* t, const char* a2) {
    s32 task__FPFP7task_st_vP7task_stUl = 0;
    s32 v4 = 0;
    s32 result = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;

  task__FPFP7task_st_vP7task_stUl = b_make_task( rotor_task, P(t), P(t->at<u32>(20) + 1));
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 44) = P(a2);
  v4 = task__FPFP7task_st_vP7task_stUl;
  result = mem<u32>(G<s32>(0x805ABDF8) + 614548);
  mem<u32>(v4 + 40) = P(mem<s16>(result + 2));
  mem<f32>(v4 + 48) = mem<f32>(a2 + 8);
  mem<f32>(v4 + 52) = mem<f32>(a2 + 12);
  mem<f32>(v4 + 56) = mem<f32>(a2 + 16);
  if ( (mem<u32>(a2) & 1) != 0 )
    mem<u16>(v4 + 108) = P(mem<u16>(a2 + 4));
  if ( (mem<u32>(a2) & 2) != 0 )
    mem<u16>(v4 + 110) = P(mem<u16>(a2 + 4));
  if ( (mem<u32>(a2) & 4) != 0 )
    mem<u16>(v4 + 112) = P(mem<u16>(a2 + 4));
  if ( (mem<u32>(a2) & 0x10) != 0 )
  {
    v6 = ((game_rand() % 360) << 16) ^ 0x80000000;
    result = (s32)(((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) / 360.0);
    mem<u16>(v4 + 108) += result;
  }
  if ( (mem<u32>(a2) & 0x20) != 0 )
  {
    v7 = ((game_rand() % 360) << 16) ^ 0x80000000;
    result = (s32)(((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000)) / 360.0);
    mem<u16>(v4 + 110) += result;
  }
  if ( (mem<u32>(a2) & 0x40) != 0 )
  {
    v8 = ((game_rand() % 360) << 16) ^ 0x80000000;
    result = (s32)(((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)) / 360.0);
    mem<u16>(v4 + 112) += result;
  }
  if ( (mem<u32>(a2) & 0x100) != 0 )
    mem<u16>(v4 + 114) = P(mem<u16>(a2 + 6));
  if ( (mem<u32>(a2) & 0x200) != 0 )
    mem<u16>(v4 + 116) = P(mem<u16>(a2 + 6));
  if ( (mem<u32>(a2) & 0x400) != 0 )
    mem<u16>(v4 + 118) = P(mem<u16>(a2 + 6));
  return result;
}

// 80126824 b_make_rotor__FP7task_stPc
s32 b_make_rotor(task_st* t, const char* a2) {
    s32 task__FPFP7task_st_vP7task_stUl = 0;
    s32 v4 = 0;
    s32 result = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;

  task__FPFP7task_st_vP7task_stUl = b_make_task( rotor_task, P(t), P(t->at<u32>(20) - 1));
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 44) = P(a2);
  v4 = task__FPFP7task_st_vP7task_stUl;
  result = mem<u32>(G<s32>(0x805ABDF8) + 614548);
  mem<u32>(v4 + 40) = P(mem<s16>(result + 2));
  mem<f32>(v4 + 48) = mem<f32>(a2 + 8);
  mem<f32>(v4 + 52) = mem<f32>(a2 + 12);
  mem<f32>(v4 + 56) = mem<f32>(a2 + 16);
  if ( (mem<u32>(a2) & 1) != 0 )
    mem<u16>(v4 + 108) = P(mem<u16>(a2 + 4));
  if ( (mem<u32>(a2) & 2) != 0 )
    mem<u16>(v4 + 110) = P(mem<u16>(a2 + 4));
  if ( (mem<u32>(a2) & 4) != 0 )
    mem<u16>(v4 + 112) = P(mem<u16>(a2 + 4));
  if ( (mem<u32>(a2) & 0x10) != 0 )
  {
    v6 = ((game_rand() % 360) << 16) ^ 0x80000000;
    result = (s32)(((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) / 360.0);
    mem<u16>(v4 + 108) += result;
  }
  if ( (mem<u32>(a2) & 0x20) != 0 )
  {
    v7 = ((game_rand() % 360) << 16) ^ 0x80000000;
    result = (s32)(((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000)) / 360.0);
    mem<u16>(v4 + 110) += result;
  }
  if ( (mem<u32>(a2) & 0x40) != 0 )
  {
    v8 = ((game_rand() % 360) << 16) ^ 0x80000000;
    result = (s32)(((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)) / 360.0);
    mem<u16>(v4 + 112) += result;
  }
  if ( (mem<u32>(a2) & 0x100) != 0 )
    mem<u16>(v4 + 114) = P(mem<u16>(a2 + 6));
  if ( (mem<u32>(a2) & 0x200) != 0 )
    mem<u16>(v4 + 116) = P(mem<u16>(a2 + 6));
  if ( (mem<u32>(a2) & 0x400) != 0 )
    mem<u16>(v4 + 118) = P(mem<u16>(a2 + 6));
  return result;
}

// 80126A78 battle_world__FP7task_st
void battle_world(task_st* t) {
    u8* v2 = nullptr;
    u8* v3 = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    u32 v7 = 0;
    s32 v8 = 0;
    u64 v9 = 0;
    s32 result = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;

  v2 = P(&t->at<u8>(24));
  if ( !G<u8>(0x805ABDEC) && mem<u32>(G<s32>(0x805ABDF8) + 614624) )
  {
    if ( (g_pad[1].trig & 8) != 0 )
    {
      ++mem<u32>(G<s32>(0x805ABDF8) + 614600);
      mem<u32>(G<s32>(0x805ABDF8) + 614600) &= 7u;
    }
    else if ( (g_pad[1].trig & 4) != 0 )
    {
      mem<u32>(G<s32>(0x805ABDF8) + 614600) = 7;
    }
  }
  if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 1) != 0 )
  {
    v3 = P(&t->at<u8>(24));
    v4 = 0;
    v5 = 0;
    t->at<u32>(40) = P((gc<u8>(0x80348228) + 4 * (21 * mem<s16>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 2))));
    v6 = mem<u32>(G<s32>(0x805ABDF8) + 614608);
    v7 = mem<u32>(G<s32>(0x805ABDF8) + 614612);
    while ( v4 < (s32)(mem<u32>(at<u32>(v2, 16) + 48)) )
    {
      unit_matrix(P(v3 + 20));
      v8 = at<u32>(v2, 16) + v5;
      v9 = name2id(P(mem<u32>(v8 + 52)));
      disp_mdl3(P(v3 + 20), v9, v7, v6, mem<s16>(v8 + 56), mem<s16>(v8 + 58), -1);
      v3 += 48;
      v5 += 8;
      ++v4;
    }
  }
  result = G<s32>(0x805ABDF8) + 589824;
  if ( mem<u32>(G<s32>(0x805ABDF8) + 614604) )
  {
    v11 = 0;
    v12 = 0;
    at<u32>(v2, 16) = P((gc<u8>(0x80348228) + 4 * (21 * mem<s16>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 2))));
    while ( 1 )
    {
      v15 = at<u32>(v2, 16);
      if ( v11 >= (s32)(mem<u32>(v15 + 36)) )
        break;
      v13 = 0;
      v14 = mem<u32>(v15 + 40) + v12;
      while ( v13 < mem<s16>(v14 + 10) )
      {
        (*(void (__fastcall **)(task_st *, int))v14)(t, mem<u32>(v14 + 4) + v13 * mem<s16>(v14 + 8));
        ++v13;
      }
      v12 += 12;
      ++v11;
    }
    result = G<s32>(0x805ABDF8) + 589824;
    mem<u32>(G<s32>(0x805ABDF8) + 614604) = 0;
  }
  return;
}

// 80126C5C make_battle_world__FP7task_st
void make_battle_world(task_st* t) {
    s32 result = 0;

  b_make_task(battle_world, P(t), 0x242E0001u);
  mem<u32>(G<s32>(0x805ABDF8) + 614608) = 14;
  mem<u32>(G<s32>(0x805ABDF8) + 614612) = -1;
  mem<u32>(G<s32>(0x805ABDF8) + 614616) = 14;
  mem<u32>(G<s32>(0x805ABDF8) + 614620) = -1;
  mem<u32>(G<s32>(0x805ABDF8) + 614600) &= ~1u;
  result = G<s32>(0x805ABDF8) + 589824;
  mem<u32>(G<s32>(0x805ABDF8) + 614600) |= 2u;
  return;
}
