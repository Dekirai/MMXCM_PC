// btl_enc.o: draft translation, see work/tools/dec2cpp.py.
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

// 8010E6D0 conline__FP7task_st
void conline(task_st* t) {
    s32 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    s32 v11 = 0;
    f64 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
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
    f64 v37 = 0;
    f64 v38 = 0;
    f64 v39 = 0;
    f64 v40 = 0;
    f64 v41 = 0;
    s32 v42 = 0;
    s32 v43 = 0;
    s32 v44 = 0;
    s32 v45 = 0;
    s32 v46 = 0;
    u32 v49[9] = {};
    s32 v50 = 0;
    s32 v52 = 0;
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
    f64 v66 = 0;
    f64 v67 = 0;
    f64 v68 = 0;
    f64 v69 = 0;
    f64 v70 = 0;
    f64 v71 = 0;
    f64 v72 = 0;
    s64 v73 = 0;
    s64 v74 = 0;
    f64 v75 = 0;
    s64 v76 = 0;

  v49[0] = mem<s32>(gc<u8>(0x8026E310));
  v49[1] = mem<s32>(gc<u8>(0x8026E314));
  v49[2] = mem<s32>(gc<u8>(0x8026E318));
  v49[3] = mem<s32>(gc<u8>(0x8026E31C));
  v49[4] = mem<s32>(gc<u8>(0x8026E320));
  v49[5] = mem<s32>(gc<u8>(0x8026E324));
  v49[6] = mem<s32>(gc<u8>(0x8026E328));
  v49[7] = mem<s32>(gc<u8>(0x8026E32C));
  lens_flare_on();
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      fmb_clear_off();
      G<f32>(0x80563118) = 0.0f;
      G<f32>(0x8056311C) = 0.0f;
      G<f32>(0x80563120) = 0.0f;
      G<f32>(0x80563130) = 640.0f;
      G<f32>(0x80563134) = 0.0f;
      G<f32>(0x80563138) = 0.0f;
      G<f32>(0x80563148) = 0.0f;
      G<f32>(0x8056314C) = 448.0f;
      G<f32>(0x80563150) = 0.0f;
      G<f32>(0x80563160) = 640.0f;
      G<f32>(0x80563164) = 448.0f;
      G<f32>(0x80563168) = 0.0f;
      G<s32>(0x80563124) = -1;
      G<f32>(0x80563128) = 0.0f;
      G<f32>(0x8056312C) = 0.0f;
      G<s32>(0x8056313C) = -1;
      G<f32>(0x80563140) = 1.0f;
      G<f32>(0x80563144) = 0.0f;
      G<s32>(0x80563154) = -1;
      G<f32>(0x80563158) = 0.0f;
      G<f32>(0x8056315C) = 1.0f;
      G<s32>(0x8056316C) = -1;
      G<f32>(0x80563170) = 1.0f;
      G<f32>(0x80563174) = 1.0f;
      if ( (g_pad[0].held & 0x200) != 0 )
        t->at<u16>(52) = 20;
      if ( (g_pad[0].held & 0x20) != 0 )
        t->at<u16>(54) = 1;
      Se_On(0, 14, 0);
      ++t->at<u8>(24);
    }
LABEL_37:
    disp_free_sprite( P((u8*)&G<f32>(0x80563118)), 1, 0x75BCD15u, t->at<s16>(52), 3);
    goto LABEL_38;
  }
  fmb_clear_off();
  if ( t->at<u16>(52) != 20 )
    t->at<u16>(42) -= 45;
  if ( t->at<u16>(52) != 20 )
  {
    v3 = mem<s16>((u32)(&v49[2 * (s8)t->at<u8>(26)]) + 2 * (t->at<u32>(36)));
    if ( v3 == 2 )
    {
      t->at<f32>(68) = t->at<f32>(68) - 10.0f;
    }
    else if ( v3 >= 2 )
    {
      if ( v3 < 4 )
        t->at<f32>(68) = t->at<f32>(68) + 10.0f;
    }
    else if ( mem<u16>((u32)(&v49[2 * (s8)t->at<u8>(26)]) + 2 * (t->at<u32>(36))) )
    {
      if ( v3 >= 0 )
        t->at<f32>(72) = t->at<f32>(72) + 7.0f;
    }
    else
    {
      t->at<f32>(72) = t->at<f32>(72) - 7.0f;
    }
  }
  if ( t->at<u16>(54) )
  {
    v8 = 28.0f;
    v9 = 0.0f;
    t->at<f32>(60) = t->at<f32>(60) - 40.0f;
    t->at<f32>(64) = t->at<f32>(64) - (f32)v8;
    if ( t->at<f32>(64) < v9 )
    {
      v10 = 448.0f;
      t->at<f32>(60) = 640.0f;
      t->at<f32>(64) = v10;
      t->at<f32>(68) = v9;
      t->at<f32>(72) = v9;
      ++t->at<u32>(36);
    }
  }
  else
  {
    v4 = 56.0f;
    v5 = 1792.0f;
    t->at<f32>(60) = t->at<f32>(60) + 80.0f;
    t->at<f32>(64) = t->at<f32>(64) + (f32)v4;
    if ( t->at<f32>(64) > v5 )
    {
      v6 = 448.0f;
      t->at<f32>(60) = 640.0f;
      v7 = 0.0f;
      t->at<f32>(64) = v6;
      t->at<f32>(68) = v7;
      t->at<f32>(72) = v7;
      ++t->at<u32>(36);
    }
  }
  if ( t->at<s32>(36) > 4 )
    t->at<u32>(36) = 0;
  v50 = (s32)t->at<f32>(60);
  t->at<u16>(56) = P(v50);
  v52 = (s32)t->at<f32>(64);
  t->at<u16>(58) = P(v52);
  t->at<u16>(44) = 0;
  t->at<u16>(46) = 0;
  t->at<u16>(48) = P(t->at<u16>(56));
  t->at<u16>(50) = P(t->at<u16>(58));
  v11 = t->at<s16>(48) - t->at<s16>(44);
  v12 = t->at<f32>(68);
  v13 = t->at<s16>(50) - t->at<s16>(46);
  G<f32>(0x80563160) = t->at<f32>(68);
  G<f32>(0x80563148) = v12;
  G<f32>(0x80563130) = v12;
  v14 = (s16)(v11 / 2);
  G<f32>(0x80563118) = v12;
  v15 = (s16)(v13 / 2);
  v16 = t->at<f32>(72);
  G<f32>(0x80563164) = t->at<f32>(72);
  G<f32>(0x8056314C) = v16;
  G<f32>(0x80563134) = v16;
  G<f32>(0x8056311C) = v16;
  v17 = get_sin(t->at<u16>(42));
  v53 = -v15 ^ 0x80000000;
  v18 = (f32)((f32)((f64)(s32)(-v15)) * (f32)v17);
  v19 = get_cos(t->at<u16>(42));
  v54 = -v14 ^ 0x80000000;
  G<f32>(0x80563118) = G<f32>(0x80563118) + (f32)((f32)((f32)((f64)(s32)(-v14)) * (f32)v19) - (f32)v18);
  v20 = get_cos(t->at<u16>(42));
  v55 = -v15 ^ 0x80000000;
  v21 = (f32)((f32)((f64)(s32)(-v15)) * (f32)v20);
  v22 = get_sin(t->at<u16>(42));
  v56 = -v14 ^ 0x80000000;
  G<f32>(0x80563120) = 0.0f;
  G<f32>(0x8056311C) = G<f32>(0x8056311C) + (f32)((f32)((f32)((f64)(s32)(-v14)) * (f32)v22) + (f32)v21);
  v23 = get_sin(t->at<u16>(42));
  v57 = -v15 ^ 0x80000000;
  v24 = (f32)((f32)((f64)(s32)(-v15)) * (f32)v23);
  v25 = get_cos(t->at<u16>(42));
  v58 = v14 ^ 0x80000000;
  G<f32>(0x80563130) = G<f32>(0x80563130) + (f32)((f32)((f32)((f64)(s32)(v14)) * (f32)v25) - (f32)v24);
  v26 = get_cos(t->at<u16>(42));
  v59 = -v15 ^ 0x80000000;
  v27 = (f32)((f32)((f64)(s32)(-v15)) * (f32)v26);
  v28 = get_sin(t->at<u16>(42));
  v60 = v14 ^ 0x80000000;
  G<f32>(0x80563138) = 0.0f;
  G<f32>(0x80563134) = G<f32>(0x80563134) + (f32)((f32)((f32)((f64)(s32)(v14)) * (f32)v28) + (f32)v27);
  v29 = get_sin(t->at<u16>(42));
  v61 = v15 ^ 0x80000000;
  v30 = (f32)((f32)((f64)(s32)(v15)) * (f32)v29);
  v31 = get_cos(t->at<u16>(42));
  v62 = -v14 ^ 0x80000000;
  G<f32>(0x80563148) = G<f32>(0x80563148) + (f32)((f32)((f32)((f64)(s32)(-v14)) * (f32)v31) - (f32)v30);
  v32 = get_cos(t->at<u16>(42));
  v63 = v15 ^ 0x80000000;
  v33 = (f32)((f32)((f64)(s32)(v15)) * (f32)v32);
  v34 = get_sin(t->at<u16>(42));
  v64 = -v14 ^ 0x80000000;
  G<f32>(0x80563150) = 0.0f;
  G<f32>(0x8056314C) = G<f32>(0x8056314C) + (f32)((f32)((f32)((f64)(s32)(-v14)) * (f32)v34) + (f32)v33);
  v35 = get_sin(t->at<u16>(42));
  v65 = v15 ^ 0x80000000;
  v36 = (f32)((f32)((f64)(s32)(v15)) * (f32)v35);
  v37 = get_cos(t->at<u16>(42));
  v66 = v14 ^ 0x80000000;
  G<f32>(0x80563160) = G<f32>(0x80563160) + (f32)((f32)((f32)((f64)(s32)(v14)) * (f32)v37) - (f32)v36);
  v38 = get_cos(t->at<u16>(42));
  v67 = v15 ^ 0x80000000;
  v39 = (f32)((f32)((f64)(s32)(v15)) * (f32)v38);
  v40 = get_sin(t->at<u16>(42));
  v68 = v14 ^ 0x80000000;
  G<f32>(0x80563168) = 0.0f;
  v41 = (f32)(G<f32>(0x80563164) + (f32)((f32)((f32)((f64)(s32)(v14)) * (f32)v40) + (f32)v39));
  G<f32>(0x80563164) = G<f32>(0x80563164) + (f32)((f32)((f32)((f64)(s32)(v14)) * (f32)v40) + (f32)v39);
  v42 = t->at<s16>(56);
  v43 = t->at<s16>(48) + t->at<s16>(44);
  v69 = (320 - v42 / 2 + v43 / 2) ^ 0x80000000;
  *(u64*)&v70 = ((320 - v42 / 2 + v43 / 2) ^ 0x80000000) | 0x4330000000000000LL;
  v71 = v70;
  v72 = v70;
  G<f32>(0x80563118) = G<f32>(0x80563118) + (f32)((f64)(s32)((320 - v42 / 2 + v43 / 2)));
  G<f32>(0x80563130) = G<f32>(0x80563130) + (f32)((f64)(s32)((((320 - v42 / 2 + v43 / 2) ^ 0x80000000)) ^ 0x80000000));
  G<f32>(0x80563148) = G<f32>(0x80563148) + (f32)((f64)(s32)((((320 - v42 / 2 + v43 / 2) ^ 0x80000000)) ^ 0x80000000));
  G<f32>(0x80563160) = G<f32>(0x80563160) + (f32)((f64)(s32)((((320 - v42 / 2 + v43 / 2) ^ 0x80000000)) ^ 0x80000000));
  v44 = t->at<s16>(58);
  v45 = t->at<s16>(50);
  v46 = t->at<s16>(46);
  v73 = (224 - v44 / 2 + (v45 + v46) / 2) ^ 0x80000000 | 0x4330000000000000LL;
  v74 = v73;
  v75 = (224 - v44 / 2 + (v45 + v46) / 2) ^ 0x80000000;
  v76 = ((224 - v44 / 2 + (v45 + v46) / 2) ^ 0x80000000) | 0x4330000000000000LL;
  G<f32>(0x8056311C) = G<f32>(0x8056311C) + (f32)((f64)(s32)((224 - v44 / 2 + (v45 + v46) / 2)));
  G<f32>(0x80563134) = G<f32>(0x80563134) + (f32)((f64)(s32)((224 - v44 / 2 + (v45 + v46) / 2)));
  G<f32>(0x8056314C) = G<f32>(0x8056314C) + (f32)((f64)(s32)((224 - v44 / 2 + (v45 + v46) / 2)));
  G<f32>(0x80563164) = (f32)v41 + (f32)((f64)(s32)((((224 - v44 / 2 + (v45 + v46) / 2) ^ 0x80000000)) ^ 0x80000000));
  if ( t->at<u16>(52) == 18 )
  {
    G<s32>(0x8056316C) = -244;
    G<s32>(0x80563154) = -244;
    G<s32>(0x8056313C) = -244;
    G<s32>(0x80563124) = -244;
  }
  else
  {
    G<s32>(0x8056316C) = 134744072;
    G<s32>(0x80563154) = 134744072;
    G<s32>(0x8056313C) = 134744072;
    G<s32>(0x80563124) = 134744072;
  }
  G<f32>(0x80563128) = 0.0f;
  G<f32>(0x8056312C) = 0.0f;
  G<f32>(0x80563140) = 1.0f;
  G<f32>(0x80563144) = 0.0f;
  G<f32>(0x80563158) = 0.0f;
  G<f32>(0x8056315C) = 1.0f;
  G<f32>(0x80563170) = 1.0f;
  G<f32>(0x80563174) = 1.0f;
  if ( g_word2090 == 1 && !t->at<u8>(25) )
  {
    t->at<u8>(25) = 1;
    set_fade_out();
  }
  if ( t->at<u8>(25) != 1 || check_fade() )
    goto LABEL_37;
  g_word2090 = 2;
  kill_task(P(t));
LABEL_38:
  return;
}

// 8010F048 make_conline__FP7task_st
void make_conline(task_st* t) {
    s32 task__FPFP7task_st_vP7task_stUl = 0;
    f64 v2 = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    u32 v5 = 0;
    s32 result = 0;

  task__FPFP7task_st_vP7task_stUl = b_make_task( conline, P(t), 0x24290000u);
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 44) = 0;
  v2 = 0.0f;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 46) = 0;
  v3 = 640.0f;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 48) = 640;
  v4 = 448.0f;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 50) = 448;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 42) = 0;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 68) = v2;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 72) = v2;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 60) = v3;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 64) = v4;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 52) = 18;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 54) = 0;
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 32) = 0;
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 36) = 0;
  v5 = rand();
  result = rol32((v5 << 30) - (v5 >> 31), 2) + (v5 >> 31);
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 26) = P(result);
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 24) = 0;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 25) = 0;
  return;
}
