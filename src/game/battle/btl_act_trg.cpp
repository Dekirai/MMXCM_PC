// btl_act_trg.o: draft translation, see work/tools/dec2cpp.py.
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

// 800D9048 b_max_damage_check__Fii
s32 b_max_damage_check(s32 a1, s32 a2) {
  if ( a1 >= 0 )
  {
    a1 = (s32)(gc<u8>(0x804A37D4) + 4 * (a1));
    if ( a2 > (s32)(mem<u32>(a1)) )
      mem<u32>(a1) = a2;
  }
  if ( a2 >= 9999 )
    return check_target_data(32);
  return a1;
}

// 800D909C b_max_hit_check__Fi
s32 b_max_hit_check(s32 a1) {
  if ( mem<s32>(gc<u8>(0x804A3814)) < a1 )
    mem<s32>(gc<u8>(0x804A3814)) = P(a1);
  if ( mem<s32>(gc<u8>(0x804A3814)) >= 150 )
    return check_target_data(31);
  return a1;
}

// 800D90E4 at_sprite__FP7task_st
void at_sprite(task_st* t) {
    s16* v13 = nullptr;
    s32 v14 = 0;
    char* v15 = nullptr;
    f64 v17 = 0;
    f64 v18 = 0;
    f64 v19 = 0;
    f64 v20 = 0;
    f64 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    f64 v25 = 0;
    s32 v26 = 0;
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
    f64 v60 = 0;
    f64 v61 = 0;
    f64 v62 = 0;
    f64 v63 = 0;
    s32 result = 0;
    s64 v76 = 0;
    s64 v77 = 0;
    f64 v78 = 0;
    s64 v79 = 0;

  v14 = t->at<s16>(146);
  v13 = P(t->at<u32>(136));
  v15 = P((char*)(gc<u8>(0x802B7CC0)) + 24 * v14 + 24 * mem<s16>(v13 + (6)));
  v76 = (u32)(mem<s16>(reinterpret_cast<u8*>(v15) + 16) ^ 0x80000000);
  v17 = (f32)((f32)((f32)((f64)(u32)(mem<u16>(reinterpret_cast<u8*>(v15) + 8))) / (f32)((f64)(s32)(((u32)(s64)(v76)) ^ 0x80000000))) + 0.002);
  v77 = (u32)(mem<s16>(reinterpret_cast<u8*>(v15) + 18) ^ 0x80000000);
  v18 = (f32)((f32)((f32)((f64)(u32)(mem<u16>(reinterpret_cast<u8*>(v15) + 10))) / (f32)((f64)(s32)(((u32)(s64)(v77)) ^ 0x80000000))) + 0.002);
  v19 = (f32)((f32)((f32)((f64)(s32)(mem<s16>(reinterpret_cast<u8*>(v15) + 12))) / (f32)((f64)(s32)(((u32)(s64)(v76)) ^ 0x80000000))) - 0.004);
  v20 = (f32)((f32)((f32)((f64)(s32)(mem<s16>(reinterpret_cast<u8*>(v15) + 14))) / (f32)((f64)(s32)(((u32)(s64)(v77)) ^ 0x80000000))) - 0.004);
  v21 = (f32)((f64)(s32)((mem<s16>(v13 + (2)) / 2)));
  v22 = mem<s16>(v13 + (3));
  v23 = mem<s16>(v13);
  v24 = mem<s16>(v13 + (1));
  v25 = 0.0f;
  t->at<f32>(120) = 0.0f;
  t->at<f32>(96) = v25;
  t->at<f32>(72) = v25;
  t->at<f32>(48) = v25;
  t->at<u32>(124) = -1;
  t->at<u32>(100) = -1;
  t->at<u32>(76) = -1;
  t->at<u32>(52) = -1;
  v26 = t->at<s16>(140);
  v78 = (v22 / 2) ^ 0x80000000;
  v79 = (u32)(v23 ^ 0x80000000);
  v27 = (f32)((f64)(s32)(((u32)(s64)(v78)) ^ 0x80000000));
  v28 = (f32)((f64)(s32)(((u32)(s64)(v79)) ^ 0x80000000));
  v29 = (f32)((f64)(s32)(v24));
  if ( v26 == 2 )
  {
    v38 = get_cos(mem<u16>(t->at<u32>(136) + 8));
    v39 = (f32)ppc_fmadds((f32)-v21, (f32)v38, (f32)v28);
    v40 = get_sin(mem<u16>(t->at<u32>(136) + 8));
    t->at<f32>(40) = ppc_fnmsubs((f32)-v27, (f32)v40, (f32)v39);
    v41 = get_sin(mem<u16>(t->at<u32>(136) + 8));
    v42 = (f32)ppc_fmadds((f32)-v21, (f32)v41, (f32)v29);
    v43 = get_cos(mem<u16>(t->at<u32>(136) + 8));
    t->at<f32>(44) = ppc_fmadds((f32)-v27, (f32)v43, (f32)v42);
    t->at<f32>(56) = v17;
    t->at<f32>(60) = v18;
    v44 = get_cos(mem<u16>(t->at<u32>(136) + 8));
    v45 = (f32)ppc_fmadds((f32)v21, (f32)v44, (f32)v28);
    v46 = get_sin(mem<u16>(t->at<u32>(136) + 8));
    t->at<f32>(64) = ppc_fnmsubs((f32)-v27, (f32)v46, (f32)v45);
    v47 = get_sin(mem<u16>(t->at<u32>(136) + 8));
    v48 = (f32)ppc_fmadds((f32)v21, (f32)v47, (f32)v29);
    v49 = get_cos(mem<u16>(t->at<u32>(136) + 8));
    t->at<f32>(68) = ppc_fmadds((f32)-v27, (f32)v49, (f32)v48);
    v50 = (f32)((f32)v17 + (f32)v19);
    t->at<f32>(80) = (f32)v17 + (f32)v19;
    t->at<f32>(84) = v18;
    v51 = get_cos(mem<u16>(t->at<u32>(136) + 8));
    v52 = (f32)ppc_fmadds((f32)-v21, (f32)v51, (f32)v28);
    v53 = get_sin(mem<u16>(t->at<u32>(136) + 8));
    t->at<f32>(88) = ppc_fnmsubs((f32)v27, (f32)v53, (f32)v52);
    v54 = get_sin(mem<u16>(t->at<u32>(136) + 8));
    v55 = (f32)ppc_fmadds((f32)-v21, (f32)v54, (f32)v29);
    v56 = get_cos(mem<u16>(t->at<u32>(136) + 8));
    v57 = (f32)((f32)v18 + (f32)v20);
    t->at<f32>(92) = ppc_fmadds((f32)v27, (f32)v56, (f32)v55);
    t->at<f32>(104) = v17;
    t->at<f32>(108) = (f32)v18 + (f32)v20;
    v58 = get_cos(mem<u16>(t->at<u32>(136) + 8));
    v59 = (f32)ppc_fmadds((f32)v21, (f32)v58, (f32)v28);
    v60 = get_sin(mem<u16>(t->at<u32>(136) + 8));
    t->at<f32>(112) = ppc_fnmsubs((f32)v27, (f32)v60, (f32)v59);
    v61 = get_sin(mem<u16>(t->at<u32>(136) + 8));
    v62 = (f32)ppc_fmadds((f32)v21, (f32)v61, (f32)v29);
    v63 = get_cos(mem<u16>(t->at<u32>(136) + 8));
    t->at<f32>(116) = ppc_fmadds((f32)v27, (f32)v63, (f32)v62);
    t->at<f32>(128) = v50;
    t->at<f32>(132) = v57;
  }
  else if ( v26 >= 2 )
  {
    if ( v26 == 100 )
    {
      t->at<f32>(40) = (f32)((f64)(s32)(((u32)(s64)(v79)) ^ 0x80000000)) - (f32)v21;
      t->at<f32>(44) = (f32)((f64)(s32)(v24)) - (f32)((f64)(s32)(((u32)(s64)(v78)) ^ 0x80000000));
      t->at<f32>(56) = v17;
      t->at<f32>(60) = v18;
      t->at<f32>(64) = (f32)((f64)(s32)(((u32)(s64)(v79)) ^ 0x80000000)) + (f32)v21;
      t->at<f32>(68) = (f32)((f64)(s32)(v24)) - (f32)((f64)(s32)(((u32)(s64)(v78)) ^ 0x80000000));
      t->at<f32>(80) = (f32)v17 + (f32)v19;
      t->at<f32>(84) = v18;
      t->at<f32>(88) = (f32)((f64)(s32)(((u32)(s64)(v79)) ^ 0x80000000)) - (f32)v21;
      t->at<f32>(92) = (f32)((f64)(s32)(v24)) + (f32)((f64)(s32)(((u32)(s64)(v78)) ^ 0x80000000));
      t->at<f32>(104) = v17;
      t->at<f32>(108) = (f32)v18 + (f32)v20;
      t->at<f32>(112) = (f32)((f64)(s32)(((u32)(s64)(v79)) ^ 0x80000000)) + (f32)v21;
      t->at<f32>(116) = (f32)((f64)(s32)(v24)) + (f32)((f64)(s32)(((u32)(s64)(v78)) ^ 0x80000000));
      t->at<f32>(128) = (f32)v17 + (f32)v19;
      t->at<f32>(132) = (f32)v18 + (f32)v20;
    }
  }
  else if ( t->at<u16>(140) )
  {
    if ( v26 >= 0 )
    {
      v32 = get_sin(mem<u16>(t->at<u32>(136) + 8));
      t->at<f32>(40) = ppc_fmadds((f32)-v21, (f32)v32, (f32)v28);
      t->at<f32>(44) = (f32)v29 - (f32)v27;
      t->at<f32>(56) = v17;
      t->at<f32>(60) = v18;
      v33 = get_sin(mem<u16>(t->at<u32>(136) + 8));
      v34 = (f32)((f32)v17 + (f32)v19);
      t->at<f32>(64) = ppc_fmadds((f32)v21, (f32)v33, (f32)v28);
      t->at<f32>(68) = (f32)v29 - (f32)v27;
      t->at<f32>(80) = v34;
      t->at<f32>(84) = v18;
      v35 = get_sin(mem<u16>(t->at<u32>(136) + 8));
      v36 = (f32)((f32)v18 + (f32)v20);
      t->at<f32>(88) = ppc_fmadds((f32)-v21, (f32)v35, (f32)v28);
      t->at<f32>(92) = (f32)v29 + (f32)v27;
      t->at<f32>(104) = v17;
      t->at<f32>(108) = v36;
      v37 = get_sin(mem<u16>(t->at<u32>(136) + 8));
      t->at<f32>(112) = ppc_fmadds((f32)v21, (f32)v37, (f32)v28);
      t->at<f32>(116) = (f32)v29 + (f32)v27;
      t->at<f32>(128) = v34;
      t->at<f32>(132) = v36;
    }
  }
  else
  {
    v30 = get_cos(mem<u16>(t->at<u32>(136) + 8));
    t->at<f32>(44) = ppc_fmadds((f32)-v27, (f32)v30, (f32)v29);
    v31 = get_cos(mem<u16>(t->at<u32>(136) + 8));
    t->at<f32>(68) = ppc_fmadds((f32)-v27, (f32)v31, (f32)v29);
    t->at<f32>(92) = v29;
    t->at<f32>(116) = v29;
    t->at<f32>(40) = (f32)v28 - (f32)v21;
    t->at<f32>(56) = v17;
    t->at<f32>(60) = v18;
    t->at<f32>(64) = (f32)v28 + (f32)v21;
    t->at<f32>(80) = (f32)v17 + (f32)v19;
    t->at<f32>(84) = v18;
    t->at<f32>(88) = (f32)v28 - (f32)v21;
    t->at<f32>(104) = v17;
    t->at<f32>(108) = (f32)v18 + (f32)v20;
    t->at<f32>(112) = (f32)v28 + (f32)v21;
    t->at<f32>(128) = (f32)v17 + (f32)v19;
    t->at<f32>(132) = (f32)v18 + (f32)v20;
  }
  if ( !mem<u16>(t->at<u32>(136) + 10) )
    disp_free_sprite(P(&t->at<u8>(40)), 1, mem<u64>(v15), t->at<s16>(142), t->at<u16>(144));
  result = t->at<u32>(136);
  if ( mem<s16>(result + 10) == -1 )
    kill_task(P(t));
  return;
}

// 800D96F4 disp_at_ready_go__FPlPcP7task_st
s32 disp_at_ready_go(s32* a1, char* a2, task_st* t) {
    s32* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;

  trigger_time_begin();  // port: action_trigger_time
  v4 = P(a1);
  v5 = *a2;
  if ( v5 == 2 )
  {
    v9 = 30 * mem<s32>(a1);
    v10 = (s16)(v9 + 192);
    v11 = (s16)(192 - v9);
    if ( v10 >= 896 )
    {
      v10 = set_loword(v10, 896);
      mem<s32>(v4) = 0;
      ++*a2;
      Se_On(0, 192, 0);
    }
    if ( v11 <= -256 )
      v11 = set_loword(v11, -256);
    disp_sprite(v10, 144, 447, 0xFFFFFFFF, 18, 2, nullptr);
    disp_sprite(v11, 152, 448, 0xFFFFFFFF, 18, 2, nullptr);
    disp_sprite(v10, 160, 449, 0xFFFFFFFF, 18, 2, nullptr);
    disp_sprite(v11, 168, 450, 0xFFFFFFFF, 18, 2, nullptr);
    disp_sprite(v10, 176, 451, 0xFFFFFFFF, 18, 2, nullptr);
    disp_sprite(v11, 184, 452, 0xFFFFFFFF, 18, 2, nullptr);
    disp_sprite(v10, 192, 453, 0xFFFFFFFF, 18, 2, nullptr);
    { disp_sprite(v11, 200, 454, 0xFFFFFFFF, 18, 2, nullptr); return 0; }
  }
  else if ( v5 >= 2 )
  {
    if ( v5 < 4 )
    {
      disp_sprite(224, 144, 455, 0xFFFFFFFF, 18, 2, nullptr);
      if ( mem<s32>(v4) > 30 )
      {
        a1 = P((s32*)(u8)*a2);
        *a2 = (u8)a1 + 1;
      }
    }
  }
  else if ( *a2 )
  {
    if ( v5 >= 0 )
    {
      disp_sprite(192, 144, 447, 0xFFFFFFFF, 18, 2, nullptr);
      disp_sprite(192, 152, 448, 0xFFFFFFFF, 18, 2, nullptr);
      disp_sprite(192, 160, 449, 0xFFFFFFFF, 18, 2, nullptr);
      disp_sprite(192, 168, 450, 0xFFFFFFFF, 18, 2, nullptr);
      disp_sprite(192, 176, 451, 0xFFFFFFFF, 18, 2, nullptr);
      disp_sprite(192, 184, 452, 0xFFFFFFFF, 18, 2, nullptr);
      disp_sprite(192, 192, 453, 0xFFFFFFFF, 18, 2, nullptr);
      disp_sprite(192, 200, 454, 0xFFFFFFFF, 18, 2, nullptr);
      if ( mem<s32>(v4) > 40 )
      {
        a1 = P((s32*)((u8)*a2 + 1));
        *a2 = (s8)a1;
        mem<s32>(v4) = 0;
      }
    }
  }
  else
  {
    v6 = 20 * mem<s32>(a1);
    v7 = (s16)(v6 - 256);
    v8 = (s16)(640 - v6);
    if ( v7 >= 192 )
    {
      v7 = set_loword(v7, 192);
      mem<s32>(v4) = 0;
      ++*a2;
    }
    if ( v8 <= 192 )
      v8 = set_loword(v8, 192);
    disp_sprite(v7, 144, 447, 0xFFFFFFFF, 18, 2, nullptr);
    disp_sprite(v8, 152, 448, 0xFFFFFFFF, 18, 2, nullptr);
    disp_sprite(v7, 160, 449, 0xFFFFFFFF, 18, 2, nullptr);
    disp_sprite(v8, 168, 450, 0xFFFFFFFF, 18, 2, nullptr);
    disp_sprite(v7, 176, 451, 0xFFFFFFFF, 18, 2, nullptr);
    disp_sprite(v8, 184, 452, 0xFFFFFFFF, 18, 2, nullptr);
    disp_sprite(v7, 192, 453, 0xFFFFFFFF, 18, 2, nullptr);
    { disp_sprite(v8, 200, 454, 0xFFFFFFFF, 18, 2, nullptr); return 0; }
  }
  return (s32)a1;
}

// 800D9B64 pl09_act_trg__FP7task_st
void pl09_act_trg(task_st* t) {
    s32 v1 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    u32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    u16* v12 = nullptr;
    u16* v13 = nullptr;
    u16* v14 = nullptr;
    u16* v15 = nullptr;
    u16* v16 = nullptr;
    u16* v17 = nullptr;
    u16* v18 = nullptr;
    u16* v19 = nullptr;
    s32 v20 = 0;
    s32 v21 = 0;
    u16* v22 = nullptr;
    s32 v23 = 0;
    s32 v24 = 0;
    s32 v25 = 0;
    s32 v26 = 0;
    f64 v27 = 0;
    s32 v28 = 0;
    s32 v29 = 0;
    s32 v30 = 0;
    u32 v31 = 0;
    s32 v32 = 0;
    s32 v33 = 0;
    s32 v34 = 0;
    f64 v35 = 0;
    s32 v36 = 0;
    f64 v37 = 0;
    u16* v38 = nullptr;
    s16 v39 = 0;
    s32 v40 = 0;
    s32 v41 = 0;
    s32 v42 = 0;
    u16* v43 = nullptr;
    s32 v44 = 0;
    s32 v45 = 0;
    s32 v46 = 0;
    u16* v47 = nullptr;
    s32 v48 = 0;
    s32 v49 = 0;
    s32 v50 = 0;
    s32 v51 = 0;
    s32 v52 = 0;
    u32 v53 = 0;
    s32 v54 = 0;
    s32 v55 = 0;
    s32 v56 = 0;
    s32 v57 = 0;
    s32 v58 = 0;
    u16* v59 = nullptr;
    u32* v60 = nullptr;
    s16 v61 = 0;
    s32 v62 = 0;
    s32 v63 = 0;
    s32 v64 = 0;
    s32 v65 = 0;
    s32 v66 = 0;
    s32 v67 = 0;
    s32 v68 = 0;
    u16* v69 = nullptr;
    s32 v70 = 0;
    s32 v71 = 0;
    s32 v72 = 0;
    s32 v73 = 0;
    u16* v74 = nullptr;
    s32 v75 = 0;
    s32 v76 = 0;
    s32 v77 = 0;
    u16* v78 = nullptr;
    s32 v79 = 0;
    s32 v80 = 0;
    s32 v81 = 0;
    u16* v82 = nullptr;
    s32 v83 = 0;
    s32 v84 = 0;
    s32 v85 = 0;
    u16* v86 = nullptr;
    s32 v87 = 0;
    s32 v88 = 0;
    s32 v89 = 0;
    u16* v90 = nullptr;
    s32 v91 = 0;
    s32 v92 = 0;
    s32 v93 = 0;
    u16* v94 = nullptr;
    s32 v95 = 0;
    s32 v96 = 0;
    s32 v97 = 0;
    u16* v98 = nullptr;
    s32 v99 = 0;
    s32 v100 = 0;
    s32 v101 = 0;
    u16* v102 = nullptr;
    s32 v103 = 0;
    s32 v104 = 0;
    s32 v105 = 0;
    u16* v106 = nullptr;
    s32 v107 = 0;
    s32 v108 = 0;
    s32 v109 = 0;
    u16* v110 = nullptr;
    s32 v111 = 0;
    s32 v112 = 0;
    s32 v113 = 0;
    u16* v114 = nullptr;
    s32 v115 = 0;
    s32 v116 = 0;
    s32 v117 = 0;
    u16* v118 = nullptr;
    s32 v119 = 0;
    s32 v120 = 0;
    s32 v121 = 0;
    u16* v122 = nullptr;
    s32 v123 = 0;
    s32 v124 = 0;
    s32 v125 = 0;
    u16* v126 = nullptr;
    s32 v127 = 0;
    s32 v128 = 0;
    s32 v129 = 0;
    u16* v130 = nullptr;
    s32 v131 = 0;
    s32 v132 = 0;
    s32 v133 = 0;
    u16* v134 = nullptr;
    s32 v135 = 0;
    s32 v136 = 0;
    s32 v137 = 0;
    u16* v138 = nullptr;
    s32 v139 = 0;
    s32 v140 = 0;
    s32 v141 = 0;
    u16* v142 = nullptr;
    s32 v143 = 0;
    s32 v144 = 0;
    s32 v145 = 0;
    u16* v146 = nullptr;
    s32 v147 = 0;
    s32 v148 = 0;
    s32 v149 = 0;
    u16* v150 = nullptr;
    s32 v151 = 0;
    s32 v152 = 0;
    s32 v153 = 0;
    u16* v154 = nullptr;
    s32 v155 = 0;
    s32 v156 = 0;
    s32 v157 = 0;
    u16* v158 = nullptr;
    s32 v159 = 0;
    s32 v160 = 0;
    s32 v161 = 0;
    u16* v162 = nullptr;
    s32 v163 = 0;
    s32 v164 = 0;
    s32 v165 = 0;
    u16* v166 = nullptr;
    s32 v167 = 0;
    s32 v168 = 0;
    s32 v169 = 0;
    u16* v170 = nullptr;
    s32 v171 = 0;
    s32 v172 = 0;
    s32 v173 = 0;
    u16* v174 = nullptr;
    s32 v175 = 0;
    s32 v176 = 0;
    s32 v177 = 0;
    u16* v178 = nullptr;
    s32 v179 = 0;
    s32 v180 = 0;
    s32 v181 = 0;
    u16* v182 = nullptr;
    s32 v183 = 0;
    s32 v184 = 0;
    s32 v185 = 0;
    u16* v186 = nullptr;
    s32 v187 = 0;
    s32 v188 = 0;
    s32 v189 = 0;
    u16* v190 = nullptr;
    s32 v191 = 0;
    s32 v192 = 0;
    s32 v193 = 0;
    u16* v194 = nullptr;
    s32 v195 = 0;
    s32 v196 = 0;
    u32 v197 = 0;
    s32 v198 = 0;
    s32 v199 = 0;
    u32 v200 = 0;
    s32 v201 = 0;
    s32 v202 = 0;
    f32 v204 = 0;
    f32 v205 = 0;
    f32 v206[2] = {};
    f32 v207[7] = {};
    f64 v208 = 0;
    s64 v209 = 0;
    f64 v210 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v3 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(a1 + 140);
  v4 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(G<s32>(0x805ABDF8) + 614716);
  switch ( mem<u8>(a1 + 24) )
  {
    case 0u:
      mem<u32>(G<s32>(0x805ABDF8) + 614720) = 1;
      mem<u32>(G<s32>(0x805ABDF8) + 614724) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716));
      mem<u32>(v3 + 144) = P(mem<u32>(G<s32>(0x805ABDF8) + 614724));
      mem<u32>(a1 + 160) = 0;
      mem<u32>(a1 + 164) = 0;
      mem<u16>(a1 + 168) = 0;
      mem<u16>(a1 + 170) = 0;
      mem<u16>(a1 + 172) = 0;
      mem<u16>(a1 + 174) = 0;
      mem<u32>(a1 + 176) = 0;
      mem<u32>(a1 + 180) = 0;
      mem<u32>(a1 + 156) = P(12 * mem<u32>(v3 + 42824));
      mem<u32>(a1 + 32) = P(mem<u32>(a1 + 156));
      v5 = mem<u32>(G<s32>(0x805ABDF8) + 43896 * mem<u32>(a1 + 140) + 42824);
      if ( v5 >= 50 )
      {
        if ( v5 >= 75 )
          mem<u16>(a1 + 172) = 2;
        else
          mem<u16>(a1 + 172) = 1;
      }
      else
      {
        mem<u16>(a1 + 172) = 0;
      }
      b_seq_init(P(a1 + 40), P((gc<u8>(0x80334DC4))), 1);
      a1 = P((u32)t->at<u8>(24));
      t->at<u8>(24) = P((u8)a1 + 1);
      return;
    case 1u:
      ++mem<u32>(a1 + 132);
      while ( 1 )
      {
        a1 = P((u32)b_seq(P(&t->at<u8>(40)), P(t), mem<s16>(v3 + 12)));
        if ( !a1 )
          break;
        if ( mem<u16>(a1 + 2) == 71 )
        {
          if ( mem<u16>(a1 + 4) == 1 )
          {
            t->at<u32>(36) = 0;
            t->at<u8>(28) = 0;
            ++t->at<u8>(24);
          }
          else if ( !mem<u16>(a1 + 4) )
          {
            mem<u32>(G<s32>(0x805ABDF8) + 1921536) &= ~1u;
            t->at<u32>(152) = 0;
            make_at_line(9, P(&t->at<u8>(152)));
          }
        }
      }
      return;
    case 2u:
      if ( mem<u8>(a1 + 28) == 4 )
      {
        mem<u8>(a1 + 25) = 0;
        b_seq_init(P(a1 + 40), P((u8*)(G<s32>(0x805ABDF8) + 1921760)), 1);
        t->at<u32>(176) = P(mem<s32>(gc<u8>(0x80318BEC) + 4 * (t->at<s16>(170) + 5)));
        t->at<u32>(180) = P(mem<s32>(gc<u8>(0x80318BEC) + 4 * (t->at<s16>(170) + 10)));
        mem<f32>(v3 + 132) = mem<f32>(v4 + 72);
        mem<f32>(v3 + 136) = mem<f32>(v3 + 76);
        mem<f32>(v3 + 140) = mem<f32>(v4 + 80);
        t->at<u32>(184) = 1;
        t->at<u32>(188) = 0;
        ++t->at<u8>(24);
      }
      disp_sprite(12, 368, 431, 0xFFFFFFFF, 18, 4, nullptr);
      disp_sprite(470, 328, 433, 0xFFFFFFFF, 18, 4, nullptr);
      disp_sprite(365, 363, 432, 0xFFFFFFFF, 18, 4, nullptr);
      if ( t->at<s32>(32) < 0 )
        t->at<u32>(32) = 0;
      v6 = t->at<u32>(156) ^ 0x80000000;
      v208 = t->at<u32>(32) ^ 0x80000000;
      v209 = (u32)(v6);
      v210 = (s32)(f32)ppc_fmadds(212.0f, (f32)((f32)((f64)(s32)(((u32)(s64)(v208)) ^ 0x80000000)) / (f32)((f64)(s32)(((u32)(s64)(v209)) ^ 0x80000000))), 385.0f);
      disp_panel(385, 383, (s16)(u16)(s64)(v210), 399, 0xFF0000FF, 18, 5);
      disp_panel(385, 383, 597, 399, 0xFFu, 17, 5);
      if ( t->at<u8>(24) == 3 && t->at<u16>(168) == 2 )
      {
        v7 = mem<u32>((u32)((gc<u8>(0x80318B5C))) + 4 * (6 * t->at<u32>(160) + 1));
        if ( v7 != 12 )
          disp_sprite(222, 295, v7 + 434, 0xFFFFFFFF, 18, 4, nullptr);
        if ( !mem<u32>((u32)((gc<u8>(0x80318B5C))) + 4 * (6 * t->at<u32>(160) + 2)) )
          disp_sprite(297, 342, 434, 0xFFFFFFFF, 18, 4, nullptr);
        v8 = mem<u32>((u32)((gc<u8>(0x80318B5C))) + 4 * (6 * t->at<u32>(160) + 3));
        if ( v8 != 12 )
          disp_sprite(372, 295, v8 + 434, 0xFFFFFFFF, 18, 4, nullptr);
      }
      disp_at_ready_go(P(&t->at<u8>(36)), P(&t->at<u8>(28)), P(t));
      v9 = 0;
      v10 = 0;
      ++t->at<u32>(36);
      v11 = 123;
      do
      {
        v12 = P((u16*)(G<s32>(0x805ABDF8) + v10 + 1921760));
        mem<u16>(v12) = -1;
        mem<u16>(v12 + (1)) = 0;
        mem<u16>(v12 + (2)) = 0;
        mem<u16>(v12 + (3)) = 0;
        mem<u16>(v12 + (4)) = 0;
        mem<u16>(v12 + (5)) = 0;
        v13 = P((u16*)(G<s32>(0x805ABDF8) + v10 + 1921776));
        mem<u16>(v13) = -1;
        v9 += 8;
        mem<u16>(v13 + (1)) = 0;
        mem<u16>(v13 + (2)) = 0;
        mem<u16>(v13 + (3)) = 0;
        mem<u16>(v13 + (4)) = 0;
        mem<u16>(v13 + (5)) = 0;
        v14 = P((u16*)(G<s32>(0x805ABDF8) + v10 + 1921792));
        mem<u16>(v14) = -1;
        mem<u16>(v14 + (1)) = 0;
        mem<u16>(v14 + (2)) = 0;
        mem<u16>(v14 + (3)) = 0;
        mem<u16>(v14 + (4)) = 0;
        mem<u16>(v14 + (5)) = 0;
        v15 = P((u16*)(G<s32>(0x805ABDF8) + v10 + 1921808));
        mem<u16>(v15) = -1;
        mem<u16>(v15 + (1)) = 0;
        mem<u16>(v15 + (2)) = 0;
        mem<u16>(v15 + (3)) = 0;
        mem<u16>(v15 + (4)) = 0;
        mem<u16>(v15 + (5)) = 0;
        v16 = P((u16*)(G<s32>(0x805ABDF8) + v10 + 1921824));
        mem<u16>(v16) = -1;
        mem<u16>(v16 + (1)) = 0;
        mem<u16>(v16 + (2)) = 0;
        mem<u16>(v16 + (3)) = 0;
        mem<u16>(v16 + (4)) = 0;
        mem<u16>(v16 + (5)) = 0;
        v17 = P((u16*)(G<s32>(0x805ABDF8) + v10 + 1921840));
        mem<u16>(v17) = -1;
        mem<u16>(v17 + (1)) = 0;
        mem<u16>(v17 + (2)) = 0;
        mem<u16>(v17 + (3)) = 0;
        mem<u16>(v17 + (4)) = 0;
        mem<u16>(v17 + (5)) = 0;
        v18 = P((u16*)(G<s32>(0x805ABDF8) + v10 + 1921856));
        mem<u16>(v18) = -1;
        mem<u16>(v18 + (1)) = 0;
        mem<u16>(v18 + (2)) = 0;
        mem<u16>(v18 + (3)) = 0;
        mem<u16>(v18 + (4)) = 0;
        mem<u16>(v18 + (5)) = 0;
        v19 = P((u16*)(G<s32>(0x805ABDF8) + v10 + 1921872));
        v10 += 128;
        mem<u16>(v19) = -1;
        mem<u16>(v19 + (1)) = 0;
        mem<u16>(v19 + (2)) = 0;
        mem<u16>(v19 + (3)) = 0;
        mem<u16>(v19 + (4)) = 0;
        mem<u16>(v19 + (5)) = 0;
        --v11;
      }
      while ( v11 );
      v20 = 16 * v9;
      v21 = 990 - v9;
      if ( v9 < 990 )
      {
        do
        {
          v22 = P((u16*)(G<s32>(0x805ABDF8) + v20 + 1921760));
          v20 += 16;
          mem<u16>(v22) = -1;
          mem<u16>(v22 + (1)) = 0;
          mem<u16>(v22 + (2)) = 0;
          mem<u16>(v22 + (3)) = 0;
          mem<u16>(v22 + (4)) = 0;
          mem<u16>(v22 + (5)) = 0;
          --v21;
        }
        while ( v21 );
      }
      a1 = P((u32)(G<s32>(0x805ABDF8) + 1900544 + 2 * mem<u32>(v3 + 144)));
      mem<u16>(a1 + 21070) = 1;
      return;
    case 3u:
      ++mem<u32>(a1 + 132);
      while ( 1 )
      {
        v23 = b_seq(P(&t->at<u8>(40)), P(t), mem<s16>(v3 + 12));
        if ( !v23 )
          break;
        if ( mem<u16>(v23 + 2) == 49 )
          ++t->at<u8>(24);
      }
      v24 = t->at<u32>(184);
      if ( t->at<u32>(132) != v24 )
        goto LABEL_130;
      t->at<u32>(184) = P(v24 + 1);
      v25 = t->at<s16>(168);
      if ( v25 == 2 )
      {
        v52 = 0;
        if ( (g_pad[0].trig & 0x100) != 0 )
          t->at<u32>(164) |= 1u;
        if ( (g_pad[0].trig & 0x400) != 0 )
          t->at<u32>(164) |= 2u;
        if ( (g_pad[0].trig & 0x800) != 0 )
          t->at<u32>(164) |= 4u;
        if ( (g_pad[0].trig & 8) != 0 )
          t->at<u32>(164) |= 8u;
        if ( (g_pad[0].trig & 1) != 0 )
          t->at<u32>(164) |= 0x20u;
        if ( (g_pad[0].trig & 4) != 0 )
          t->at<u32>(164) |= 0x80u;
        if ( (g_pad[0].trig & 2) != 0 )
          t->at<u32>(164) |= 0x200u;
        v53 = ((1 << mem<u32>((u32)((gc<u8>(0x80318B5C))) + 4 * (6 * t->at<u32>(160) + 3))) | (1 << mem<u32>((u32)((gc<u8>(0x80318B5C))) + 4 * (6 * t->at<u32>(160) + 1))) | (1 << mem<u32>((u32)((gc<u8>(0x80318B5C))) + 4 * (6 * t->at<u32>(160) + 2)))) & 0xFFFFE7FF;
        if ( v53 == (v53 & t->at<u32>(164)) )
        {
          v52 = 1;
          ++t->at<u16>(174);
        }
        if ( t->at<u32>(164) )
        {
          v54 = t->at<u32>(36) + 1;
          t->at<u32>(36) = P(v54);
          if ( v54 > trigger_time_frames(10) )  // port: action_trigger_time
          {
            t->at<u32>(164) = 0;
            t->at<u32>(36) = 0;
          }
        }
        else
        {
          t->at<u32>(36) = 0;
        }
        if ( v52 )
          t->at<u16>(168) = 4;
        v55 = t->at<u32>(180) + trigger_time_command(t->at<u32>(180));  // port: action_trigger_time
        t->at<u32>(180) = P(v55 - 1);
        if ( v55 - 1 <= 0 )
        {
          v56 = t->at<u32>(188);
          v57 = t->at<u32>(184);
          v58 = G<s32>(0x805ABDF8);
          t->at<u32>(188) = P(v56 + 1);
          v59 = P((u16*)(v58 + 16 * v56 + 1921760));
          mem<u16>(v59) = P(v57);
          mem<u16>(v59 + (1)) = 57;
          mem<u16>(v59 + (2)) = 2;
          mem<u16>(v59 + (3)) = 0;
          mem<u16>(v59 + (4)) = 0;
          mem<u16>(v59 + (5)) = 0;
          t->at<u32>(184) += 32;
          t->at<u16>(168) = 3;
        }
        goto LABEL_130;
      }
      if ( v25 >= 2 )
      {
        if ( v25 == 4 )
        {
          v70 = t->at<u32>(160);
          if ( v70 == 3 )
          {
            v131 = t->at<u32>(188);
            v132 = t->at<u32>(184);
            v133 = G<s32>(0x805ABDF8);
            t->at<u32>(188) = P(v131 + 1);
            v134 = P((u16*)(v133 + 16 * v131 + 1921760));
            mem<u16>(v134) = P(v132);
            mem<u16>(v134 + (1)) = 34;
            v1 = 131;
            mem<u16>(v134 + (2)) = 30;
            mem<u16>(v134 + (3)) = -11;
            mem<u16>(v134 + (4)) = 0;
            mem<u16>(v134 + (5)) = 0;
            v135 = t->at<u32>(188);
            v136 = t->at<u32>(184);
            v137 = G<s32>(0x805ABDF8);
            t->at<u32>(188) = P(v135 + 1);
            v138 = P((u16*)(v137 + 16 * v135 + 1921760));
            mem<u16>(v138) = P(v136);
            mem<u16>(v138 + (1)) = 35;
            mem<u16>(v138 + (2)) = 0;
            mem<u16>(v138 + (3)) = 0;
            mem<u16>(v138 + (4)) = 0;
            mem<u16>(v138 + (5)) = 0;
            v139 = t->at<u32>(188);
            v140 = t->at<u32>(184);
            v141 = G<s32>(0x805ABDF8);
            t->at<u32>(188) = P(v139 + 1);
            v142 = P((u16*)(v141 + 16 * v139 + 1921760));
            mem<u16>(v142) = P(v140);
            mem<u16>(v142 + (1)) = 0;
            mem<u16>(v142 + (2)) = 0;
            mem<u16>(v142 + (3)) = 361;
            mem<u16>(v142 + (4)) = 1;
            mem<u16>(v142 + (5)) = 0;
            v143 = t->at<u32>(188);
            v144 = G<s32>(0x805ABDF8);
            v145 = t->at<u32>(184) + 17;
            t->at<u32>(188) = P(v143 + 1);
            v146 = P((u16*)(v144 + 16 * v143 + 1921760));
            mem<u16>(v146) = P(v145);
            mem<u16>(v146 + (1)) = 57;
            mem<u16>(v146 + (2)) = 2;
            mem<u16>(v146 + (3)) = 0;
            mem<u16>(v146 + (4)) = 0;
            mem<u16>(v146 + (5)) = 0;
            t->at<u32>(184) += 49;
            v147 = t->at<u32>(188);
            v148 = t->at<u32>(184);
            v149 = G<s32>(0x805ABDF8);
            t->at<u32>(188) = P(v147 + 1);
            v150 = P((u16*)(v149 + 16 * v147 + 1921760));
            mem<u16>(v150) = P(v148);
            mem<u16>(v150 + (1)) = 34;
            mem<u16>(v150 + (2)) = 0;
            mem<u16>(v150 + (3)) = -11;
            mem<u16>(v150 + (4)) = 1;
            mem<u16>(v150 + (5)) = 0;
            t->at<u32>(184) += 11;
          }
          else if ( v70 >= 3 )
          {
            if ( v70 == 5 )
            {
              v175 = t->at<u32>(188);
              v176 = t->at<u32>(184);
              v177 = G<s32>(0x805ABDF8);
              t->at<u32>(188) = P(v175 + 1);
              v178 = P((u16*)(v177 + 16 * v175 + 1921760));
              mem<u16>(v178) = P(v176);
              mem<u16>(v178 + (1)) = 34;
              v1 = 133;
              mem<u16>(v178 + (2)) = 24;
              mem<u16>(v178 + (3)) = -11;
              mem<u16>(v178 + (4)) = 0;
              mem<u16>(v178 + (5)) = 0;
              v179 = t->at<u32>(188);
              v180 = t->at<u32>(184);
              v181 = G<s32>(0x805ABDF8);
              t->at<u32>(188) = P(v179 + 1);
              v182 = P((u16*)(v181 + 16 * v179 + 1921760));
              mem<u16>(v182) = P(v180);
              mem<u16>(v182 + (1)) = 35;
              mem<u16>(v182 + (2)) = 0;
              mem<u16>(v182 + (3)) = 0;
              mem<u16>(v182 + (4)) = 0;
              mem<u16>(v182 + (5)) = 0;
              v183 = t->at<u32>(188);
              v184 = t->at<u32>(184);
              v185 = G<s32>(0x805ABDF8);
              t->at<u32>(188) = P(v183 + 1);
              v186 = P((u16*)(v185 + 16 * v183 + 1921760));
              mem<u16>(v186) = P(v184);
              mem<u16>(v186 + (1)) = 0;
              mem<u16>(v186 + (2)) = 0;
              mem<u16>(v186 + (3)) = 363;
              mem<u16>(v186 + (4)) = 1;
              mem<u16>(v186 + (5)) = 0;
              v187 = t->at<u32>(188);
              v188 = G<s32>(0x805ABDF8);
              v189 = t->at<u32>(184) + 10;
              t->at<u32>(188) = P(v187 + 1);
              v190 = P((u16*)(v188 + 16 * v187 + 1921760));
              mem<u16>(v190) = P(v189);
              mem<u16>(v190 + (1)) = 57;
              mem<u16>(v190 + (2)) = 2;
              mem<u16>(v190 + (3)) = 0;
              mem<u16>(v190 + (4)) = 0;
              mem<u16>(v190 + (5)) = 0;
              t->at<u32>(184) += 42;
              v191 = t->at<u32>(188);
              v192 = t->at<u32>(184);
              v193 = G<s32>(0x805ABDF8);
              t->at<u32>(188) = P(v191 + 1);
              v194 = P((u16*)(v193 + 16 * v191 + 1921760));
              mem<u16>(v194) = P(v192);
              mem<u16>(v194 + (1)) = 34;
              mem<u16>(v194 + (2)) = 0;
              mem<u16>(v194 + (3)) = -11;
              mem<u16>(v194 + (4)) = 1;
              mem<u16>(v194 + (5)) = 0;
              t->at<u32>(184) += 11;
            }
            else if ( v70 < 5 )
            {
              v151 = t->at<u32>(188);
              v152 = t->at<u32>(184);
              v153 = G<s32>(0x805ABDF8);
              t->at<u32>(188) = P(v151 + 1);
              v154 = P((u16*)(v153 + 16 * v151 + 1921760));
              mem<u16>(v154) = P(v152);
              mem<u16>(v154 + (1)) = 34;
              v1 = 132;
              mem<u16>(v154 + (2)) = 32;
              mem<u16>(v154 + (3)) = -11;
              mem<u16>(v154 + (4)) = 0;
              mem<u16>(v154 + (5)) = 0;
              v155 = t->at<u32>(188);
              v156 = t->at<u32>(184);
              v157 = G<s32>(0x805ABDF8);
              t->at<u32>(188) = P(v155 + 1);
              v158 = P((u16*)(v157 + 16 * v155 + 1921760));
              mem<u16>(v158) = P(v156);
              mem<u16>(v158 + (1)) = 35;
              mem<u16>(v158 + (2)) = 0;
              mem<u16>(v158 + (3)) = 0;
              mem<u16>(v158 + (4)) = 0;
              mem<u16>(v158 + (5)) = 0;
              v159 = t->at<u32>(188);
              v160 = t->at<u32>(184);
              v161 = G<s32>(0x805ABDF8);
              t->at<u32>(188) = P(v159 + 1);
              v162 = P((u16*)(v161 + 16 * v159 + 1921760));
              mem<u16>(v162) = P(v160);
              mem<u16>(v162 + (1)) = 0;
              mem<u16>(v162 + (2)) = 0;
              mem<u16>(v162 + (3)) = 362;
              mem<u16>(v162 + (4)) = 1;
              mem<u16>(v162 + (5)) = 0;
              v163 = t->at<u32>(188);
              v164 = G<s32>(0x805ABDF8);
              v165 = t->at<u32>(184) + 5;
              t->at<u32>(188) = P(v163 + 1);
              v166 = P((u16*)(v164 + 16 * v163 + 1921760));
              mem<u16>(v166) = P(v165);
              mem<u16>(v166 + (1)) = 57;
              mem<u16>(v166 + (2)) = 2;
              mem<u16>(v166 + (3)) = 0;
              mem<u16>(v166 + (4)) = 0;
              mem<u16>(v166 + (5)) = 0;
              t->at<u32>(184) += 12;
              v167 = t->at<u32>(188);
              v168 = t->at<u32>(184);
              v169 = G<s32>(0x805ABDF8);
              t->at<u32>(188) = P(v167 + 1);
              v170 = P((u16*)(v169 + 16 * v167 + 1921760));
              mem<u16>(v170) = P(v168);
              mem<u16>(v170 + (1)) = 34;
              mem<u16>(v170 + (2)) = 33;
              mem<u16>(v170 + (3)) = 0;
              mem<u16>(v170 + (4)) = 0;
              mem<u16>(v170 + (5)) = 0;
              t->at<u32>(184) += 25;
              v171 = t->at<u32>(188);
              v172 = t->at<u32>(184);
              v173 = G<s32>(0x805ABDF8);
              t->at<u32>(188) = P(v171 + 1);
              v174 = P((u16*)(v173 + 16 * v171 + 1921760));
              mem<u16>(v174) = P(v172);
              mem<u16>(v174 + (1)) = 34;
              mem<u16>(v174 + (2)) = 0;
              mem<u16>(v174 + (3)) = -11;
              mem<u16>(v174 + (4)) = 1;
              mem<u16>(v174 + (5)) = 0;
              t->at<u32>(184) += 11;
            }
          }
          else if ( v70 == 1 )
          {
            v91 = t->at<u32>(188);
            v92 = t->at<u32>(184);
            v93 = G<s32>(0x805ABDF8);
            t->at<u32>(188) = P(v91 + 1);
            v94 = P((u16*)(v93 + 16 * v91 + 1921760));
            mem<u16>(v94) = P(v92);
            mem<u16>(v94 + (1)) = 34;
            v1 = 129;
            mem<u16>(v94 + (2)) = 26;
            mem<u16>(v94 + (3)) = -11;
            mem<u16>(v94 + (4)) = 0;
            mem<u16>(v94 + (5)) = 0;
            v95 = t->at<u32>(188);
            v96 = t->at<u32>(184);
            v97 = G<s32>(0x805ABDF8);
            t->at<u32>(188) = P(v95 + 1);
            v98 = P((u16*)(v97 + 16 * v95 + 1921760));
            mem<u16>(v98) = P(v96);
            mem<u16>(v98 + (1)) = 35;
            mem<u16>(v98 + (2)) = 0;
            mem<u16>(v98 + (3)) = 0;
            mem<u16>(v98 + (4)) = 0;
            mem<u16>(v98 + (5)) = 0;
            v99 = t->at<u32>(188);
            v100 = t->at<u32>(184);
            v101 = G<s32>(0x805ABDF8);
            t->at<u32>(188) = P(v99 + 1);
            v102 = P((u16*)(v101 + 16 * v99 + 1921760));
            mem<u16>(v102) = P(v100);
            mem<u16>(v102 + (1)) = 0;
            mem<u16>(v102 + (2)) = 0;
            mem<u16>(v102 + (3)) = 161;
            mem<u16>(v102 + (4)) = 1;
            mem<u16>(v102 + (5)) = 0;
            v103 = t->at<u32>(188);
            v104 = t->at<u32>(184);
            v105 = G<s32>(0x805ABDF8);
            t->at<u32>(188) = P(v103 + 1);
            v106 = P((u16*)(v105 + 16 * v103 + 1921760));
            mem<u16>(v106) = P(v104);
            mem<u16>(v106 + (1)) = 57;
            mem<u16>(v106 + (2)) = 2;
            mem<u16>(v106 + (3)) = 0;
            mem<u16>(v106 + (4)) = 0;
            mem<u16>(v106 + (5)) = 0;
            t->at<u32>(184) += 30;
            v107 = t->at<u32>(188);
            v108 = t->at<u32>(184);
            v109 = G<s32>(0x805ABDF8);
            t->at<u32>(188) = P(v107 + 1);
            v110 = P((u16*)(v109 + 16 * v107 + 1921760));
            mem<u16>(v110) = P(v108);
            mem<u16>(v110 + (1)) = 34;
            mem<u16>(v110 + (2)) = 0;
            mem<u16>(v110 + (3)) = -11;
            mem<u16>(v110 + (4)) = 1;
            mem<u16>(v110 + (5)) = 0;
            t->at<u32>(184) += 2;
            t->at<u32>(184) += 11;
          }
          else if ( v70 >= 1 )
          {
            v111 = t->at<u32>(188);
            v112 = t->at<u32>(184);
            v113 = G<s32>(0x805ABDF8);
            t->at<u32>(188) = P(v111 + 1);
            v114 = P((u16*)(v113 + 16 * v111 + 1921760));
            mem<u16>(v114) = P(v112);
            mem<u16>(v114 + (1)) = 34;
            v1 = 130;
            mem<u16>(v114 + (2)) = 29;
            mem<u16>(v114 + (3)) = -11;
            mem<u16>(v114 + (4)) = 0;
            mem<u16>(v114 + (5)) = 0;
            v115 = t->at<u32>(188);
            v116 = t->at<u32>(184);
            v117 = G<s32>(0x805ABDF8);
            t->at<u32>(188) = P(v115 + 1);
            v118 = P((u16*)(v117 + 16 * v115 + 1921760));
            mem<u16>(v118) = P(v116);
            mem<u16>(v118 + (1)) = 35;
            mem<u16>(v118 + (2)) = 0;
            mem<u16>(v118 + (3)) = 0;
            mem<u16>(v118 + (4)) = 0;
            mem<u16>(v118 + (5)) = 0;
            v119 = t->at<u32>(188);
            v120 = t->at<u32>(184);
            v121 = G<s32>(0x805ABDF8);
            t->at<u32>(188) = P(v119 + 1);
            v122 = P((u16*)(v121 + 16 * v119 + 1921760));
            mem<u16>(v122) = P(v120);
            mem<u16>(v122 + (1)) = 0;
            mem<u16>(v122 + (2)) = 0;
            mem<u16>(v122 + (3)) = 360;
            mem<u16>(v122 + (4)) = 1;
            mem<u16>(v122 + (5)) = 0;
            v123 = t->at<u32>(188);
            v124 = G<s32>(0x805ABDF8);
            v125 = t->at<u32>(184) + 23;
            t->at<u32>(188) = P(v123 + 1);
            v126 = P((u16*)(v124 + 16 * v123 + 1921760));
            mem<u16>(v126) = P(v125);
            mem<u16>(v126 + (1)) = 57;
            mem<u16>(v126 + (2)) = 2;
            mem<u16>(v126 + (3)) = 0;
            mem<u16>(v126 + (4)) = 0;
            mem<u16>(v126 + (5)) = 0;
            t->at<u32>(184) += 55;
            v127 = t->at<u32>(188);
            v128 = t->at<u32>(184);
            v129 = G<s32>(0x805ABDF8);
            t->at<u32>(188) = P(v127 + 1);
            v130 = P((u16*)(v129 + 16 * v127 + 1921760));
            mem<u16>(v130) = P(v128);
            mem<u16>(v130 + (1)) = 34;
            mem<u16>(v130 + (2)) = 0;
            mem<u16>(v130 + (3)) = -11;
            mem<u16>(v130 + (4)) = 1;
            mem<u16>(v130 + (5)) = 0;
            t->at<u32>(184) += 11;
          }
          else if ( v70 >= 0 )
          {
            v71 = t->at<u32>(188);
            v72 = t->at<u32>(184);
            v73 = G<s32>(0x805ABDF8);
            t->at<u32>(188) = P(v71 + 1);
            v74 = P((u16*)(v73 + 16 * v71 + 1921760));
            mem<u16>(v74) = P(v72);
            mem<u16>(v74 + (1)) = 34;
            v1 = 128;
            mem<u16>(v74 + (2)) = 27;
            mem<u16>(v74 + (3)) = -11;
            mem<u16>(v74 + (4)) = 0;
            mem<u16>(v74 + (5)) = 0;
            v75 = t->at<u32>(188);
            v76 = t->at<u32>(184);
            v77 = G<s32>(0x805ABDF8);
            t->at<u32>(188) = P(v75 + 1);
            v78 = P((u16*)(v77 + 16 * v75 + 1921760));
            mem<u16>(v78) = P(v76);
            mem<u16>(v78 + (1)) = 35;
            mem<u16>(v78 + (2)) = 0;
            mem<u16>(v78 + (3)) = 0;
            mem<u16>(v78 + (4)) = 0;
            mem<u16>(v78 + (5)) = 0;
            v79 = t->at<u32>(188);
            v80 = t->at<u32>(184);
            v81 = G<s32>(0x805ABDF8);
            t->at<u32>(188) = P(v79 + 1);
            v82 = P((u16*)(v81 + 16 * v79 + 1921760));
            mem<u16>(v82) = P(v80);
            mem<u16>(v82 + (1)) = 0;
            mem<u16>(v82 + (2)) = 0;
            mem<u16>(v82 + (3)) = 160;
            mem<u16>(v82 + (4)) = 1;
            mem<u16>(v82 + (5)) = 0;
            v83 = t->at<u32>(188);
            v84 = t->at<u32>(184);
            v85 = G<s32>(0x805ABDF8);
            t->at<u32>(188) = P(v83 + 1);
            v86 = P((u16*)(v85 + 16 * v83 + 1921760));
            mem<u16>(v86) = P(v84);
            mem<u16>(v86 + (1)) = 57;
            mem<u16>(v86 + (2)) = 2;
            mem<u16>(v86 + (3)) = 0;
            mem<u16>(v86 + (4)) = 0;
            mem<u16>(v86 + (5)) = 0;
            t->at<u32>(184) += 30;
            v87 = t->at<u32>(188);
            v88 = t->at<u32>(184);
            v89 = G<s32>(0x805ABDF8);
            t->at<u32>(188) = P(v87 + 1);
            v90 = P((u16*)(v89 + 16 * v87 + 1921760));
            mem<u16>(v90) = P(v88);
            mem<u16>(v90 + (1)) = 34;
            mem<u16>(v90 + (2)) = 0;
            mem<u16>(v90 + (3)) = -11;
            mem<u16>(v90 + (4)) = 1;
            mem<u16>(v90 + (5)) = 0;
            t->at<u32>(184) += 2;
            t->at<u32>(184) += 11;
          }
          v195 = 7;
          mem<u16>((gc<u8>(0x80337100)) + 2 * (54 * v1 + 38)) = P(t->at<u32>(132) + mem<u16>((gc<u8>(0x80337100)) + 2 * (54 * v1 + 39)));
          if ( t->at<s16>(174) < 7 )
            v195 = t->at<s16>(174);
          b_add_judgment_list2( mem<s16>(v3 + 12), P(mem<u32>(G<s32>(0x805ABDF8) + 614716)), v1, 0, P(&t->at<u8>(40)), mem<s16>(gc<u8>(0x80318C28) + 2 * (v195)));
          t->at<u16>(168) = 3;
        }
        else if ( v25 < 4 )
        {
          v60 = P((gc<u8>(0x80318BEC)));
          v61 = 0;
          v62 = 5;
          while ( t->at<s16>(174) >= (s32)(mem<u32>(v60)) )
          {
            ++v60;
            ++v61;
            if ( !--v62 )
              goto LABEL_110;
          }
          t->at<u16>(170) = P(v61 - 1);
LABEL_110:
          t->at<u32>(176) = P(mem<s32>(gc<u8>(0x80318BEC) + 4 * (t->at<s16>(170) + 5)));
          t->at<u32>(180) = P(mem<s32>(gc<u8>(0x80318BEC) + 4 * (t->at<s16>(170) + 10)));
          if ( t->at<u32>(192) == 1 )
          {
            v63 = t->at<u32>(188);
            v64 = t->at<u32>(184);
            v65 = G<s32>(0x805ABDF8);
            t->at<u32>(188) = P(v63 + 1);
            v66 = v65 + 16 * v63 + 1921760;
            mem<u16>(v66) = v64;
            mem<u16>(v66 + 2) = 49;
            mem<u16>(v66 + 4) = 0;
            mem<u16>(v66 + 6) = 65535;
            mem<u16>(v66 + 8) = 0;
            mem<u16>(v66 + 10) = 0;
            v67 = t->at<u32>(188);
            v68 = G<s32>(0x805ABDF8);
            t->at<u32>(188) = P(v67 + 1);
            v69 = P((u16*)(v68 + 16 * v67 + 1921760));
            mem<u16>(v69) = -1;
            mem<u16>(v69 + (1)) = 0;
            mem<u16>(v69 + (2)) = 0;
            mem<u16>(v69 + (3)) = 0;
            mem<u16>(v69 + (4)) = 0;
            mem<u16>(v69 + (5)) = 0;
          }
          else
          {
            t->at<u16>(168) = 1;
          }
        }
      }
      else
      {
        if ( !t->at<u16>(168) )
        {
          mem<u32>(G<s32>(0x805ABDF8) + 1921724) = 0;
          mem<u32>(G<s32>(0x805ABDF8) + 1900544 + 4 * mem<u32>(G<s32>(0x805ABDF8) + 614716) + 21184) = 0;
          mem<u32>(G<s32>(0x805ABDF8) + 1921720) = 1;
          mem<u32>(G<s32>(0x805ABDF8) + 1921716) = 3;
          ++t->at<u16>(168);
          goto LABEL_130;
        }
        if ( v25 >= 0 )
        {
          if ( !t->at<u32>(176) )
            Se_On(0, 365, 0);
          v26 = t->at<u32>(176);
          t->at<u32>(176) = P(v26 - 1);
          if ( v26 - 1 <= 0 )
          {
            t->at<u32>(176) = -1;
            v27 = (f32)(mem<f32>(v4 + 204) + mem<f32>(v3 + 204));
            v206[1] = mem<f32>(gc<u8>(0x8026D9D8));
            v207[2] = mem<f32>(gc<u8>(0x8026D9E4));
            v207[3] = mem<f32>(gc<u8>(0x8026D9E8));
            v207[5] = mem<f32>(gc<u8>(0x8026D9F0));
            v206[0] = v27;
            v207[0] = v27;
            v207[1] = v27;
            v207[4] = v27;
            v207[6] = -v27;
            v204 = mem<f32>(gc<u8>(0x8026D9F8));
            v205 = mem<f32>(gc<u8>(0x8026DA00));
            v28 = game_rand();
            v29 = mem<s16>(v4 + 2);
            v30 = v28 % 3;
            if ( v29 != 25 )
            {
              if ( v29 < 25 )
              {
                if ( v29 < 19 )
                {
                  if ( v29 != 16 )
                  {
                    if ( v29 != 11 )
                      goto LABEL_69;
                    goto LABEL_66;
                  }
LABEL_68:
                  v204 = 500.0f;
                  v205 = 0.0f;
                  goto LABEL_69;
                }
                if ( v29 != 23 )
                {
                  if ( v29 <= 20 )
                    goto LABEL_68;
LABEL_69:
                  if ( v29 == 9 || v29 == 21 )
                  {
                    v31 = game_rand();
                    v30 = (v31 & 1 ^ (v31 >> 31)) - (v31 >> 31) + 1;
                  }
                  v32 = 3 * v30;
                  v33 = t->at<u32>(188);
                  v34 = t->at<u32>(184);
                  v35 = (f32)(v204 + v206[v32]);
                  v36 = G<s32>(0x805ABDF8);
                  v37 = (f32)(v205 + v207[v32]);
                  t->at<u32>(188) = P(v33 + 1);
                  v38 = P((u16*)(v36 + 16 * v33 + 1921760));
                  mem<u16>(v38) = P(v34);
                  v209 = (s32)v35;
                  mem<u16>(v38 + (1)) = 46;
                  v210 = (s32)v37;
                  v39 = v209;
                  mem<u16>(v38 + (2)) = 4;
                  v36 = set_loword(v36, (u16)(s64)(v210));
                  mem<u16>(v38 + (3)) = P(v39);
                  mem<u16>(v38 + (4)) = P(v36);
                  mem<u16>(v38 + (5)) = 0;
                  v40 = t->at<u32>(188);
                  v41 = t->at<u32>(184);
                  v42 = G<s32>(0x805ABDF8);
                  t->at<u32>(188) = P(v40 + 1);
                  v43 = P((u16*)(v42 + 16 * v40 + 1921760));
                  mem<u16>(v43) = P(v41);
                  mem<u16>(v43 + (1)) = 38;
                  mem<u16>(v43 + (2)) = 1;
                  mem<u16>(v43 + (3)) = 0;
                  mem<u16>(v43 + (4)) = 0;
                  mem<u16>(v43 + (5)) = 0;
                  v44 = t->at<u32>(188);
                  v45 = t->at<u32>(184);
                  v46 = G<s32>(0x805ABDF8);
                  t->at<u32>(188) = P(v44 + 1);
                  v47 = P((u16*)(v46 + 16 * v44 + 1921760));
                  mem<u16>(v47) = P(v45);
                  mem<u16>(v47 + (1)) = 43;
                  mem<u16>(v47 + (2)) = 1;
                  mem<u16>(v47 + (3)) = 0;
                  mem<u16>(v47 + (4)) = 0;
                  mem<u16>(v47 + (5)) = 0;
                  v48 = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(140);
                  v49 = 0;
                  v50 = 0;
                  v51 = game_rand() % 100;
                  while ( v50 < 6 )
                  {
                    v49 += mem<s16>((u32)((gc<u8>(0x80318B5C))) + 2 * (12 * v50 + t->at<s16>(172) + 8));
                    if ( v49 >= v51 )
                    {
                      if ( (v50 != 4 || mem<s32>(v48 + 42824) >= 70) && (v50 != 5 || mem<s32>(v48 + 42824) >= 90) )
                      {
                        t->at<u32>(160) = P(v50);
                        break;
                      }
                      v50 = 0;
                      v49 = 0;
                      v51 = game_rand() % 100;
                    }
                    ++v50;
                  }
                  t->at<u32>(164) = 0;
                  ++t->at<u16>(168);
                  goto LABEL_130;
                }
LABEL_67:
                v204 = 700.0f;
                v205 = 0.0f;
                goto LABEL_69;
              }
              if ( v29 < 94 )
              {
                if ( v29 != 91 && v29 > 89 )
                  goto LABEL_68;
                goto LABEL_69;
              }
              if ( v29 != 97 )
              {
                if ( v29 != 96 )
                  goto LABEL_69;
                goto LABEL_67;
              }
            }
LABEL_66:
            v204 = 1000.0f;
            v205 = 0.0f;
            goto LABEL_69;
          }
        }
      }
LABEL_130:
      v196 = t->at<u32>(32) + trigger_time_command_held();  // port: action_trigger_time
      t->at<u32>(32) = P(v196 - 1);
      if ( v196 - 1 < 0 )
        t->at<u32>(192) = 1;
      disp_sprite(12, 368, 431, 0xFFFFFFFF, 18, 4, nullptr);
      disp_sprite(470, 328, 433, 0xFFFFFFFF, 18, 4, nullptr);
      disp_sprite(365, 363, 432, 0xFFFFFFFF, 18, 4, nullptr);
      if ( t->at<s32>(32) < 0 )
        t->at<u32>(32) = 0;
      v197 = t->at<u32>(156) ^ 0x80000000;
      v210 = t->at<u32>(32) ^ 0x80000000;
      v209 = (u32)(v197);
      v208 = (s32)(f32)ppc_fmadds(212.0f, (f32)((f32)((f64)(s32)(((u32)(s64)(v210)) ^ 0x80000000)) / (f32)((f64)(s32)(((u32)(s64)(v209)) ^ 0x80000000))), 385.0f);
      disp_panel(385, 383, (s16)(u16)(s64)(v208), 399, 0xFF0000FF, 18, 5);
      disp_panel(385, 383, 597, 399, 0xFFu, 17, 5);
      if ( t->at<u8>(24) == 3 && t->at<u16>(168) == 2 )
      {
        v198 = mem<u32>((u32)((gc<u8>(0x80318B5C))) + 4 * (6 * t->at<u32>(160) + 1));
        if ( v198 != 12 )
          disp_sprite(222, 295, v198 + 434, 0xFFFFFFFF, 18, 4, nullptr);
        if ( !mem<u32>((u32)((gc<u8>(0x80318B5C))) + 4 * (6 * t->at<u32>(160) + 2)) )
          disp_sprite(297, 342, 434, 0xFFFFFFFF, 18, 4, nullptr);
        a1 = P(mem<u32>((u32)((gc<u8>(0x80318B5C))) + 4 * (6 * t->at<u32>(160) + 3)));
        if ( a1 != (u32)12 )
          return disp_sprite(372, 295, (u16)a1 + 434, 0xFFFFFFFF, 18, 4, nullptr);
      }
      return;
    case 4u:
      a1 = P((u32)b_get_judgment_cnt());
      if ( !a1 )
      {
        b_seq_init(P(&t->at<u8>(40)), P((gc<u8>(0x80334F64))), 1);
        ++t->at<u8>(24);
      }
      return;
    case 5u:
      ++mem<u32>(a1 + 132);
      while ( 1 )
      {
        v199 = b_seq(P(&t->at<u8>(40)), P(t), mem<s16>(v3 + 12));
        if ( !v199 )
          break;
        if ( mem<u16>(v199 + 2) == 71 && mem<u16>(v199 + 4) == 2 )
        {
          t->at<u32>(152) = 1;
          mem<u32>(G<s32>(0x805ABDF8) + 614600) |= 7u;
          ++t->at<u8>(24);
        }
      }
      disp_sprite(12, 368, 431, 0xFFFFFFFF, 18, 4, nullptr);
      disp_sprite(470, 328, 433, 0xFFFFFFFF, 18, 4, nullptr);
      disp_sprite(365, 363, 432, 0xFFFFFFFF, 18, 4, nullptr);
      if ( t->at<s32>(32) < 0 )
        t->at<u32>(32) = 0;
      v200 = t->at<u32>(156) ^ 0x80000000;
      v210 = t->at<u32>(32) ^ 0x80000000;
      v209 = (u32)(v200);
      v208 = (s32)(f32)ppc_fmadds(212.0f, (f32)((f32)((f64)(s32)(((u32)(s64)(v210)) ^ 0x80000000)) / (f32)((f64)(s32)(((u32)(s64)(v209)) ^ 0x80000000))), 385.0f);
      disp_panel(385, 383, (s16)(u16)(s64)(v208), 399, 0xFF0000FF, 18, 5);
      disp_panel(385, 383, 597, 399, 0xFFu, 17, 5);
      if ( t->at<u8>(24) == 3 && t->at<u16>(168) == 2 )
      {
        v201 = mem<u32>((u32)((gc<u8>(0x80318B5C))) + 4 * (6 * t->at<u32>(160) + 1));
        if ( v201 != 12 )
          disp_sprite(222, 295, v201 + 434, 0xFFFFFFFF, 18, 4, nullptr);
        if ( !mem<u32>((u32)((gc<u8>(0x80318B5C))) + 4 * (6 * t->at<u32>(160) + 2)) )
          disp_sprite(297, 342, 434, 0xFFFFFFFF, 18, 4, nullptr);
        a1 = P(mem<u32>((u32)((gc<u8>(0x80318B5C))) + 4 * (6 * t->at<u32>(160) + 3)));
        if ( a1 != (u32)12 )
          return disp_sprite(372, 295, (u16)a1 + 434, 0xFFFFFFFF, 18, 4, nullptr);
      }
      return;
    case 6u:
      ++mem<u32>(a1 + 132);
      while ( 1 )
      {
        a1 = P((u32)b_seq(P(&t->at<u8>(40)), P(t), mem<s16>(v3 + 12)));
        if ( !a1 )
          break;
        if ( mem<u16>(a1 + 2) == 71 && mem<u16>(a1 + 4) == 3 )
          ++t->at<u8>(24);
      }
      return;
    case 7u:
      a1 = P((u32)b_get_judgment_cnt());
      if ( !a1 )
      {
        if ( mem<s32>(gc<u8>(0x804A3814)) < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 1921724)) )
          mem<s32>(gc<u8>(0x804A3814)) = P(mem<u32>(G<s32>(0x805ABDF8) + 1921724));
        if ( mem<s32>(gc<u8>(0x804A3814)) >= 150 )
          check_target_data(31);
        mem<u32>(G<s32>(0x805ABDF8) + 1921720) = 0;
        btl_damage( P(mem<u32>(G<s32>(0x805ABDF8) + 614716)), P(mem<u32>(G<s32>(0x805ABDF8) + 1900544 + 4 * mem<u32>(G<s32>(0x805ABDF8) + 614716) + 21184)), 0, 2);
        v202 = mem<u32>(G<s32>(0x805ABDF8) + 1900544 + 4 * mem<u32>(G<s32>(0x805ABDF8) + 614716) + 21184);
        if ( v202 > mem<s32>(gc<u8>(0x804A37D8)) )
          mem<s32>(gc<u8>(0x804A37D8)) = P(mem<u32>(G<s32>(0x805ABDF8) + 1900544 + 4 * mem<u32>(G<s32>(0x805ABDF8) + 614716) + 21184));
        if ( v202 >= 9999 )
          check_target_data(32);
        if ( !mem<u32>(v4 + 336) && mem<u16>(v4 + 6) != 2 )
        {
          mem<u16>(v4 + 6) = 2;
          mem<u16>(v4 + 238) |= 0x40u;
          mem<u16>(G<s32>(0x805ABDF8) + 1900544 + 2 * mem<s16>(v4 + 12) + 21070) = 0;
        }
        ++t->at<u8>(24);
      }
      return;
    case 8u:
      ++mem<u32>(a1 + 132);
      while ( 1 )
      {
        a1 = P((u32)b_seq(P(&t->at<u8>(40)), P(t), mem<s16>(v3 + 12)));
        if ( !a1 )
          break;
        if ( mem<u16>(a1 + 2) == 49 )
        {
          ++t->at<u8>(24);
          mem<u32>(v3 + 42824) = 0;
        }
      }
      return;
    case 9u:
      if ( !mem<u32>(v3 + 42796) )
      {
        mem<u32>(G<s32>(0x805ABDF8) + 616944) = 0;
        mem<u32>(G<s32>(0x805ABDF8) + 616948) = 120;
        mem<u32>(G<s32>(0x805ABDF8) + 616952) = P(mem<s16>(v3 + 12));
        mem<u32>(G<s32>(0x805ABDF8) + 1921536) |= 1u;
        mem<u32>(G<s32>(0x805ABDF8) + 1921716) = 0;
        mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
        return kill_task(P(a1));
      }
      return;
    default:
      return;
  }
}

// 800DB980 pl08_act_trg_disp__FP13PL08_ACT_WORK
s32 pl08_act_trg_disp(u8* a1) {
    alignas(8) u8 frame_[128] = {};  // original stack layout
    s32& v21 = *reinterpret_cast<s32*>(frame_ + 8);
    s32& v22 = *reinterpret_cast<s32*>(frame_ + 12);
    s32& v23 = *reinterpret_cast<s32*>(frame_ + 16);
    f64& v24 = *reinterpret_cast<f64*>(frame_ + 24);
    s64& v25 = *reinterpret_cast<s64*>(frame_ + 32);
    f64& v26 = *reinterpret_cast<f64*>(frame_ + 40);
    s32& v28 = *reinterpret_cast<s32*>(frame_ + 52);
    s32& v30 = *reinterpret_cast<s32*>(frame_ + 60);
    s32& v32 = *reinterpret_cast<s32*>(frame_ + 68);
    u32 v1 = 0;
    s32 v4 = 0;
    u32 v5 = 0;
    s32 v6 = 0;
    f32* v8 = nullptr;
    s32 i = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    f64 v12 = 0;
    s16 v13 = 0;
    f64 v14 = 0;
    u32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 result = 0;
    s32 v19 = 0;

  v4 = at<u32>(a1, 132);
  v24 = at<u32>(a1, 8) ^ 0x80000000;
  v25 = v4 ^ 0x80000000;
  v26 = (s32)(f32)(100.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v24)) ^ 0x80000000)) / (f32)((f64)(s32)(((u32)(s64)(v25)) ^ 0x80000000))));
  v5 = mem<s32>(gc<u8>(0x804A2060) + 4 * (0)) / (u32)mem<s32>(gc<u8>(0x80317BD0) + 4 * (10 - (s16)(u16)(s64)(v26) / 10));
  v6 = v5 % 3;
  if ( v5 % 3 == 1 )
  {
    v21 = 430;
    v22 = 428;
    v23 = 429;
  }
  else if ( (s32)(v5 % 3) >= 1 )
  {
    if ( v6 < 3 )
    {
      v21 = 429;
      v22 = 430;
      v23 = 428;
    }
  }
  else if ( v6 >= 0 )
  {
    v21 = 428;
    v22 = 429;
    v23 = 430;
  }
  if ( (s16)(u16)(s64)(v26) < 51 )
  {
    if ( (s16)(u16)(s64)(v26) > 25 )
    {
      if ( (s16)(u16)(s64)(v26) <= 50 )
        v1 = -8453889;
    }
    else
    {
      v1 = -16776961;
    }
  }
  else
  {
    v1 = -65281;
  }
  v8 = P((f32*)(gc<u8>(0x80318B44)));
  for ( i = 0; i < 3; ++i )
  {
    v10 = 0;
    v11 = 0;
    do
    {
      v12 = mem<f32>(v8);
      v25 = v11 ^ 0x80000000;
      v13 = *(&v21 + 2 - v10);
      v14 = mem<f32>(v8 + (1));
      v26 = (s32)v12;
      v24 = (s32)(f32)((f32)v14 - (f32)((f64)(s32)(((u32)(s64)(v25)) ^ 0x80000000)));
      disp_sprite((s32)v12, (s16)(u16)(s64)(v24), v13, v1, 17, 4, nullptr);
      ++v10;
      v11 += 10;
    }
    while ( v10 < 3 );
    v8 += 2;
  }
  disp_sprite(297, 345, 420, 0xFFFFFFFF, 17, 4, nullptr);
  disp_sprite(555, 177, 421, 0xFFFFFFFF, 17, 4, nullptr);
  disp_sprite(31, 177, 422, 0xFFFFFFFF, 17, 4, nullptr);
  disp_sprite(524, 28, 423, 0xFFFFFFFF, 17, 4, nullptr);
  disp_sprite(31, 230, 426, 0xFFFFFFFF, 17, 4, nullptr);
  disp_sprite(460, 230, 427, 0xFFFFFFFF, 17, 4, nullptr);
  disp_sprite(135, 365, 424, 0xFFFFFFFF, 17, 4, nullptr);
  disp_sprite(358, 365, 425, 0xFFFFFFFF, 17, 4, nullptr);
  if ( at<s32>(a1, 8) < 0 )
    at<u32>(a1, 8) = 0;
  v15 = at<u32>(a1, 132) ^ 0x80000000;
  v26 = at<u32>(a1, 8) ^ 0x80000000;
  v25 = (u32)(v15);
  v24 = (s32)(f32)ppc_fmadds(208.0f, (f32)((f32)((f64)(s32)(((u32)(s64)(v26)) ^ 0x80000000)) / (f32)((f64)(s32)(((u32)(s64)(v25)) ^ 0x80000000))), 378.0f);
  disp_panel(378, 385, (s16)(u16)(s64)(v24), 401, 0xFF0000FF, 17, 5);
  disp_panel(378, 385, 586, 401, 0xFFu, 17, 5);
  v16 = mem<u32>(G<s32>(0x805ABDF8) + 1921724);
  v17 = v16 % 100 / 10;
  result = (u32)((u64)(1717986919LL * v16) >> 32) >> 31;
  v19 = v16 % 10;
  if ( v16 / 100 )
  {
    v26 = (s32)mem<f32>(gc<u8>(0x80318B2C));
    v25 = (s32)mem<f32>(gc<u8>(0x80318B30));
    disp_sprite((s16)(u16)(s64)(v26), v25, v16 / 100 + 410, 0xFFFFFFFF, 17, 4, nullptr);
    v24 = (s32)mem<f32>(gc<u8>(0x80318B34));
    v28 = (s32)mem<f32>(gc<u8>(0x80318B38));
    disp_sprite((s16)(u16)(s64)(v24), v28, v17 + 410, 0xFFFFFFFF, 17, 4, nullptr);
    v30 = (s32)mem<f32>(gc<u8>(0x80318B3C));
    v32 = (s32)mem<f32>(gc<u8>(0x80318B40));
    disp_sprite(v30, v32, v19 + 410, 0xFFFFFFFF, 17, 4, nullptr);
  }
  else if ( v17 )
  {
    v32 = (s32)mem<f32>(gc<u8>(0x80318B34));
    v30 = (s32)mem<f32>(gc<u8>(0x80318B38));
    disp_sprite(v32, v30, v17 + 410, 0xFFFFFFFF, 17, 4, nullptr);
    v28 = (s32)mem<f32>(gc<u8>(0x80318B3C));
    v26 = (s32)mem<f32>(gc<u8>(0x80318B40));
    disp_sprite(v28, (s16)(u16)(s64)(v26), v19 + 410, 0xFFFFFFFF, 17, 4, nullptr);
  }
  else if ( v19 )
  {
    v32 = (s32)mem<f32>(gc<u8>(0x80318B3C));
    v30 = (s32)mem<f32>(gc<u8>(0x80318B40));
    disp_sprite(v32, v30, v19 + 410, 0xFFFFFFFF, 17, 4, nullptr);
  }
  return result;
}

// 800DBF50 pl08_act_trg__FP7task_st
void pl08_act_trg(task_st* t) {
    alignas(8) u8 frame_[112] = {};  // original stack layout
    f32& v54 = *reinterpret_cast<f32*>(frame_ + 8);
    f32& v55 = *reinterpret_cast<f32*>(frame_ + 12);
    f32& v56 = *reinterpret_cast<f32*>(frame_ + 16);
    f32& v57 = *reinterpret_cast<f32*>(frame_ + 20);
    f32 (&v58)[2] = *reinterpret_cast<f32 (*)[2]>(frame_ + 24);
    f64& v59 = *reinterpret_cast<f64*>(frame_ + 32);
    s32& v61 = *reinterpret_cast<s32*>(frame_ + 44);
    f64& v62 = *reinterpret_cast<f64*>(frame_ + 48);
    s32& v64 = *reinterpret_cast<s32*>(frame_ + 60);
    u8* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 boss_id__Fv = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    f64 v9 = 0;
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
    s32 i = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    u8* v25 = nullptr;
    u32* v26 = nullptr;
    s32 v27 = 0;
    s32 v28 = 0;
    s32 v29 = 0;
    s16* v30 = nullptr;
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
    u8* v41 = nullptr;
    s32 j = 0;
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
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = P(a1 + 24);
  v3 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(a1 + 140);
  switch ( mem<u8>(a1 + 24) )
  {
    case 0u:
      mem<u32>(G<s32>(0x805ABDF8) + 614720) = 1;
      mem<u32>(G<s32>(0x805ABDF8) + 614724) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716));
      mem<u32>(v3 + 144) = P(mem<u32>(G<s32>(0x805ABDF8) + 614724));
      mem<u32>(G<s32>(0x805ABDF8) + 1921724) = 0;
      mem<u32>(a1 + 156) = P(5 * mem<u32>(v3 + 42824));
      mem<u32>(a1 + 32) = P(mem<u32>(a1 + 156));
      b_seq_init(P(a1 + 40), P((gc<u8>(0x80334B94))), 1);
      a1 = P((u32)*v2);
      *v2 = (u8)a1 + 1;
      break;
    case 1u:
      ++mem<u32>(a1 + 132);
      while ( 1 )
      {
        a1 = P((u32)b_seq(P(v2 + 16), P(t), mem<s16>(v3 + 12)));
        if ( !a1 )
          break;
        if ( mem<u16>(a1 + 2) == 71 )
        {
          v4 = mem<s16>(a1 + 4);
          if ( v4 != 2 )
          {
            if ( v4 >= 2 )
            {
              if ( v4 < 4 )
              {
                boss_id__Fv = b_get_boss_id();
                if ( boss_id__Fv == 37 || boss_id__Fv == 62 || boss_id__Fv == 29 || boss_id__Fv == 30 )
                {
                  b_set_camera3(178, 1, mem<s16>(v3 + 12), P(mem<u32>(v3 + 144)));
                }
                else
                {
                  v6 = mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 16);
                  if ( v6 == 2 )
                  {
                    b_set_camera3(176, 1, mem<s16>(v3 + 12), P(mem<u32>(v3 + 144)));
                  }
                  else if ( v6 >= 2 )
                  {
                    if ( v6 < 5 )
                      b_set_camera3(177, 1, mem<s16>(v3 + 12), P(mem<u32>(v3 + 144)));
                  }
                  else if ( v6 >= 1 )
                  {
                    b_set_camera3(175, 1, mem<s16>(v3 + 12), P(mem<u32>(v3 + 144)));
                  }
                }
                mem<u32>(G<s32>(0x805ABDF8) + 1921536) &= ~1u;
              }
            }
            else if ( mem<u16>(a1 + 4) )
            {
              if ( v4 >= 0 )
              {
                v12 = 0;
                v13 = 0;
                while ( v12 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
                {
                  ++v12;
                  v14 = mem<u32>(G<s32>(0x805ABDF8) + v13 + 614724);
                  v13 += 4;
                  mem<u16>(G<s32>(0x805ABDF8) + 2 * v14 + 1921614) = 1;
                }
                at<u32>(v2, 12) = 0;
                v2[4] = 0;
                ++*v2;
              }
            }
            else
            {
              at<u32>(v2, 128) = 0;
              make_at_line(8, P((s32*)v2 + 32));
              v7 = 3;
              v8 = 131688;
              mem<u32>(G<s32>(0x805ABDF8) + 614720) = 0;
              do
              {
                if ( (mem<u16>(G<s32>(0x805ABDF8) + v8) & 0x10) == 0 && mem<u16>(G<s32>(0x805ABDF8) + v8) )
                {
                  b_get_fighter_target_cur_pos(P(v58), P(&v57), P(&v56), v7);
                  v9 = 1.0f;
                  mem<u32>(&v2[4 * mem<u32>(G<s32>(0x805ABDF8) + 614720) + 140]) = 0;
                  make_efc(44, 0, P(&v2[4 * mem<u32>(G<s32>(0x805ABDF8) + 614720) + 140]), 0, P(t), v58[0], v57, v56, v9);
                  if ( mem<u32>(v3 + 144) == v7 )
                    at<u32>(v2, 156) = P(mem<u32>(G<s32>(0x805ABDF8) + 614720));
                  v10 = G<s32>(0x805ABDF8);
                  v11 = mem<u32>(G<s32>(0x805ABDF8) + 614720);
                  mem<u32>(G<s32>(0x805ABDF8) + 614720) = P(v11 + 1);
                  mem<u32>(v10 + 4 * v11 + 614724) = P(v7);
                }
                ++v7;
                v8 += 43896;
              }
              while ( v7 < 7 );
              mem<u32>(&v2[4 * at<u32>(v2, 156) + 140]) = 1;
            }
          }
        }
      }
      break;
    case 2u:
      if ( mem<u8>(a1 + 28) == 4 )
      {
        mem<u8>(a1 + 25) = 0;
        v15 = P((u32*)(gc<u8>(0x80318B20)));
        v16 = 0;
        v17 = v3;
        v18 = v3;
        do
        {
          b_seq_init(P((u8*)(v17 + 42936)), P(mem<u32>(v15)), 1);
          ++v16;
          mem<u32>(v18 + 43236) = 0;
          ++v15;
          v17 += 100;
          v18 += 4;
        }
        while ( v16 < 3 );
        mem<u32>(G<s32>(0x805ABDF8) + 1921716) = 1;
        mem<u32>(G<s32>(0x805ABDF8) + 1921720) = 1;
        mem<u32>(G<s32>(0x805ABDF8) + 1921724) = 0;
        mem<u32>(G<s32>(0x805ABDF8) + 1921728) = 0;
        mem<u32>(G<s32>(0x805ABDF8) + 1921732) = 0;
        mem<u32>(G<s32>(0x805ABDF8) + 1921736) = 0;
        mem<u32>(G<s32>(0x805ABDF8) + 1921740) = 0;
        mem<u32>(G<s32>(0x805ABDF8) + 1921744) = 0;
        mem<u32>(G<s32>(0x805ABDF8) + 1921748) = 0;
        mem<u32>(G<s32>(0x805ABDF8) + 1921752) = 0;
        mem<u32>(G<s32>(0x805ABDF8) + 1921756) = 0;
        ++*v2;
      }
      pl08_act_trg_disp(P(v2));
      disp_at_ready_go(P((s32*)v2 + 3), P((char*)v2 + 4), P(t));
      a1 = P(mem<u32>(reinterpret_cast<u8*>(v2) + 12));
      at<u32>(v2, 12) = P(a1 + 1);
      break;
    case 3u:
      v19 = trigger_time_volley(mem<u32>(a1 + 32), v3 + 43236);  // port: action_trigger_time
      if ( v19 )
        at<u32>(v2, 8) = P(v19 - 1);
      v20 = v3;
      v21 = v3;
      for ( i = 0; i < 3; ++i )
      {
        ++mem<u32>(v20 + 43028);
        if ( mem<u32>(v21 + 43236) == 1 )
        {
          while ( 1 )
          {
            v23 = b_seq(P((u8*)(v20 + 42936)), P(t), mem<s16>(v3 + 12));
            if ( !v23 )
              break;
            if ( mem<u16>(v23 + 2) == 49 )
            {
              mem<u32>(v21 + 43236) = 0;
              break;
            }
          }
        }
        v21 += 4;
        v20 += 100;
      }
      if ( at<s32>(v2, 8) > 0 )
      {
        if ( (g_pad[0].repeat & 5) != 0 )
          ++at<u32>(v2, 156);
        if ( (g_pad[0].repeat & 0xA) != 0 )
          --at<u32>(v2, 156);
        if ( at<s32>(v2, 156) < 0 )
          at<u32>(v2, 156) = P(mem<u32>(G<s32>(0x805ABDF8) + 614720) - 1);
        if ( at<u32>(v2, 156) >= mem<u32>(G<s32>(0x805ABDF8) + 614720) )
          at<u32>(v2, 156) = 0;
        v24 = 0;
        v25 = P(v2);
        while ( v24 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
        {
          at<u32>(v25, 140) = 0;
          v25 += 4;
          ++v24;
        }
        v26 = P((u32*)(gc<u8>(0x80318B20)));
        v27 = v3;
        mem<u32>(&v2[4 * at<u32>(v2, 156) + 140]) = 1;
        v28 = v3;
        v29 = 0;
        v30 = P((s16*)(gc<u8>(0x805AB848)));
        mem<u32>(v3 + 144) = P(mem<u32>(G<s32>(0x805ABDF8) + 589824 + 4 * at<u32>(v2, 156) + 24900));
        do
        {
          if ( ((u16)g_pad[0].trig & mem<s16>(v30)) != 0 && !mem<u32>(v27 + 43236) )
          {
            mem<u32>(v27 + 43236) = 1;
            b_seq_init(P((u8*)(v28 + 42936)), P(mem<u32>(v26)), 1);
            if ( v29 )
            {
              b_add_judgment_list( mem<s16>(v3 + 12), P(mem<u32>(v3 + 144)), v29 + 108, 0, P((u8*)(v28 + 42936)), 100);
            }
            else
            {
              v31 = 0;
              v32 = 0;
              while ( v31 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
              {
                b_add_judgment_list( mem<s16>(v3 + 12), P(mem<u32>(G<s32>(0x805ABDF8) + v32 + 614724)), 108, 0, P((u8*)(v28 + 42936)), 100);
                v32 += 4;
                ++v31;
              }
              make_efc( 313, P(v3 + 156), 0, P(v3 + 42600), P(t), (f32)(mem<f32>(v3 + 72) + mem<f32>(v3 + 84)), (f32)(mem<f32>(v3 + 76) + mem<f32>(v3 + 88)), (f32)(mem<f32>(v3 + 80) + mem<f32>(v3 + 92)), 0.0f);
            }
          }
          ++v29;
          v27 += 4;
          ++v26;
          v28 += 100;
          ++v30;
        }
        while ( v29 < 3 );
      }
      v33 = 0;
      v34 = 0;
      while ( v33 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
      {
        v35 = mem<u32>(G<s32>(0x805ABDF8) + v34 + 614724);
        if ( mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 17) + 3 != v35 )
        {
          v36 = G<s32>(0x805ABDF8) + 43896 * v35;
          if ( !mem<u32>(v36 + 336) )
          {
            if ( b_get2d_adr( (f32)(mem<f32>(v36 + 72) + mem<f32>(v36 + 84)), (f32)(mem<f32>(v36 + 76) + mem<f32>(v36 + 88)), (f32)(mem<f32>(v36 + 80) + mem<f32>(v36 + 92)), P(&v55), P(&v54)) )
            {
              v59 = (mem<s16>(gc<u8>(0x802B8E6C)) / 2) ^ 0x80000000;
              v62 = (mem<s16>(gc<u8>(0x802B8E6E)) / 2) ^ 0x80000000;
              v61 = (s32)(f32)(v55 - (f32)((f64)(s32)(((u32)(s64)(v59)) ^ 0x80000000)));
              v64 = (s32)(f32)(v54 - (f32)((f64)(s32)(((u32)(s64)(v62)) ^ 0x80000000)));
              disp_sprite(v61, v64, 188, 0xFFFFFFFF, 18, 5, nullptr);
            }
          }
        }
        v34 += 4;
        ++v33;
      }
      v37 = 0;
      v38 = 0;
      v39 = 0;
      while ( v37 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
      {
        v38 += b_get_judgment_cnt2(P(mem<u32>(G<s32>(0x805ABDF8) + v39 + 614724)));
        v39 += 4;
        ++v37;
      }
      v40 = v38 + mem<u32>(v3 + 43236) + mem<u32>(v3 + 43240) + mem<u32>(v3 + 43244);
      if ( !at<u32>(v2, 8) && !v40 )
      {
        v41 = P(v2);
        for ( j = 0; j < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)); ++j )
        {
          at<u32>(v41, 140) = 3;
          v41 += 4;
        }
        v43 = 0;
        v44 = 0;
        while ( v43 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
        {
          v45 = mem<u32>(G<s32>(0x805ABDF8) + v44 + 614724);
          if ( v45 >= 3 )
          {
            v46 = G<s32>(0x805ABDF8) + 43896 * v45;
            if ( !mem<u32>(v46 + 336) && mem<u16>(v46 + 6) != 2 )
            {
              mem<u16>(v46 + 6) = 2;
              mem<u16>(v46 + 238) |= 0x40u;
              mem<u16>(G<s32>(0x805ABDF8) + 2 * mem<s16>(v46 + 12) + 1921614) = 0;
            }
          }
          v44 += 4;
          ++v43;
        }
        ++*v2;
      }
      a1 = P((u32)pl08_act_trg_disp(P(v2)));
      break;
    case 4u:
      ++mem<u32>(a1 + 132);
      while ( 1 )
      {
        v47 = b_seq(P(v2 + 16), P(t), mem<s16>(v3 + 12));
        if ( !v47 )
          break;
        if ( mem<u16>(v47 + 2) == 71 && mem<u16>(v47 + 4) == 2 )
        {
          at<u32>(v2, 128) = 1;
          mem<u32>(G<s32>(0x805ABDF8) + 614600) |= 7u;
          ++*v2;
        }
      }
      a1 = P((u32)pl08_act_trg_disp(P(v2)));
      break;
    case 5u:
      ++mem<u32>(a1 + 132);
      while ( 1 )
      {
        a1 = P((u32)b_seq(P(v2 + 16), P(t), mem<s16>(v3 + 12)));
        if ( !a1 )
          break;
        if ( mem<u16>(a1 + 2) == 71 && mem<u16>(a1 + 4) == 4 )
        {
          v48 = 0;
          v49 = 0;
          mem<u32>(G<s32>(0x805ABDF8) + 1921720) = 0;
          mem<u32>(G<s32>(0x805ABDF8) + 1921716) = 0;
          while ( v48 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
          {
            v50 = mem<u32>(G<s32>(0x805ABDF8) + v49 + 614724);
            v51 = 4 * v50;
            btl_damage(v50, P(mem<u32>(G<s32>(0x805ABDF8) + 4 * v50 + 1921728)), 0, 2);
            v52 = mem<u32>(G<s32>(0x805ABDF8) + v51 + 1921728);
            if ( v52 > mem<s32>(gc<u8>(0x804A37D4) + 4 * (0)) )
              mem<s32>(gc<u8>(0x804A37D4) + 4 * (0)) = P(mem<u32>(G<s32>(0x805ABDF8) + v51 + 1921728));
            if ( v52 >= 9999 )
              check_target_data(32);
            v49 += 4;
            ++v48;
          }
          ++*v2;
        }
      }
      break;
    case 6u:
      ++mem<u32>(a1 + 132);
      while ( 1 )
      {
        a1 = P((u32)b_seq(P(v2 + 16), P(t), mem<s16>(v3 + 12)));
        if ( !a1 )
          break;
        if ( mem<u16>(a1 + 2) == 49 )
        {
          if ( mem<s32>(gc<u8>(0x804A3814)) < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 1921724)) )
            mem<s32>(gc<u8>(0x804A3814)) = P(mem<u32>(G<s32>(0x805ABDF8) + 1921724));
          if ( mem<s32>(gc<u8>(0x804A3814)) >= 150 )
            check_target_data(31);
          ++*v2;
        }
      }
      break;
    case 7u:
      if ( !mem<u32>(v3 + 42796) )
      {
        mem<u32>(G<s32>(0x805ABDF8) + 616944) = 0;
        mem<u32>(G<s32>(0x805ABDF8) + 616948) = 119;
        mem<u32>(G<s32>(0x805ABDF8) + 616952) = P(mem<s16>(v3 + 12));
        mem<u32>(G<s32>(0x805ABDF8) + 1921536) |= 1u;
        mem<u32>(v3 + 42824) = 0;
        mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
        kill_task(P(a1));
      }
      break;
    default:
      return;
  }
  return;
}

// 800DCB8C pl07_act_trg__FP7task_st
void pl07_act_trg(task_st* t) {
    u8* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 result = 0;
    s32 v6 = 0;
    f32* v7 = nullptr;
    s32 v8 = 0;
    u8* v9 = nullptr;
    u32 v10 = 0;
    u32 v11 = 0;
    u32 v12 = 0;
    u8* v13 = nullptr;
    u8* v14 = nullptr;
    u8* v15 = nullptr;
    s16 v16 = 0;
    u8* v17 = nullptr;
    s32 v18 = 0;
    s32 v19 = 0;
    s32 boss_id__Fv = 0;
    f64 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    s32 v25 = 0;

  v2 = P(&t->at<u8>(24));
  v3 = 43896 * t->at<u32>(140);
  v4 = (s8)t->at<u8>(24);
  result = 43896 * mem<u32>(G<s32>(0x805ABDF8) + 614716);
  v6 = G<s32>(0x805ABDF8) + v3;
  v7 = P((f32*)(G<s32>(0x805ABDF8) + result));
  switch ( v4 )
  {
    case 0:
      mem<u32>(G<s32>(0x805ABDF8) + 614720) = 1;
      mem<u32>(G<s32>(0x805ABDF8) + 614724) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716));
      mem<u32>(v6 + 144) = P(mem<u32>(G<s32>(0x805ABDF8) + 614724));
      at<u32>(v2, 140) = P(mem<u32>(v6 + 42824));
      at<u32>(v2, 136) = 0;
      b_seq_init(P(v2 + 16), P((gc<u8>(0x803346B4))), 1);
      at<f32>(v2, 200) = 1.0f;
      at<u32>(v2, 204) = 0;
      v8 = (100 - at<u32>(v2, 140)) | (at<u32>(v2, 140) - 100);
      v9 = P(&v2[((u32)v8 >> 27) & 0x10]);
      v10 = 3 - ((u32)v8 >> 31);
      v11 = v10 >> 3;
      if ( !(v10 >> 3) )
        goto LABEL_5;
      do
      {
        at<u16>(v9, 162) = 1;
        at<u16>(v9, 164) = 0;
        at<u16>(v9, 178) = 1;
        at<u16>(v9, 180) = 0;
        at<u16>(v9, 194) = 1;
        at<u16>(v9, 196) = 0;
        at<u16>(v9, 210) = 1;
        at<u16>(v9, 212) = 0;
        at<u16>(v9, 226) = 1;
        at<u16>(v9, 228) = 0;
        at<u16>(v9, 242) = 1;
        at<u16>(v9, 244) = 0;
        at<u16>(v9, 258) = 1;
        at<u16>(v9, 260) = 0;
        at<u16>(v9, 274) = 1;
        at<u16>(v9, 276) = 0;
        v9 += 128;
        --v11;
      }
      while ( v11 );
      v10 &= 7u;
      if ( v10 )
      {
LABEL_5:
        v12 = v10;
        do
        {
          at<u16>(v9, 162) = 1;
          at<u16>(v9, 164) = 0;
          v9 += 16;
          --v12;
        }
        while ( v12 );
      }
      if ( v8 < 0 )
      {
        v16 = at<u32>(v2, 140) / 10 + 257;
        v17 = P((u8*)make_task(at_sprite, P(t), P(t->at<u32>(20) + 1)) + 24);
        gc_memset(P(v17), 0, 124);
        mem<u32>(v17 + 112) = P(v2 + 168);
        mem<u16>(v17 + 122) = P(v16);
        mem<u16>(v17 + 116) = 100;
        mem<u16>(v17 + 118) = 18;
        mem<u16>(v17 + 120) = 4;
        v17 = P(set_loword(v17, at<u32>(v2, 140) % 10 + 257));
        v15 = P((u8*)make_task(at_sprite, P(t), P(t->at<u32>(20) + 1)) + 24);
        gc_memset(P(v15), 0, 124);
        mem<u32>(v15 + 112) = P(v2 + 184);
        mem<u16>(v15 + 122) = P(v17);
      }
      else
      {
        v13 = P((u8*)make_task(at_sprite, P(t), P(t->at<u32>(20) + 1)) + 24);
        gc_memset(P(v13), 0, 124);
        mem<u32>(v13 + 112) = P(v2 + 152);
        mem<u16>(v13 + 122) = 258;
        mem<u16>(v13 + 116) = 100;
        mem<u16>(v13 + 118) = 18;
        mem<u16>(v13 + 120) = 4;
        v14 = P((u8*)make_task(at_sprite, P(t), P(t->at<u32>(20) + 1)) + 24);
        gc_memset(P(v14), 0, 124);
        mem<u32>(v14 + 112) = P(v2 + 168);
        mem<u16>(v14 + 122) = 257;
        mem<u16>(v14 + 116) = 100;
        mem<u16>(v14 + 118) = 18;
        mem<u16>(v14 + 120) = 4;
        v15 = P((u8*)make_task(at_sprite, P(t), P(t->at<u32>(20) + 1)) + 24);
        gc_memset(P(v15), 0, 124);
        mem<u32>(v15 + 112) = P(v2 + 184);
        mem<u16>(v15 + 122) = 257;
      }
      mem<u16>(v15 + 116) = 100;
      mem<u16>(v15 + 118) = 18;
      mem<u16>(v15 + 120) = 4;
      result = *v2;
      *v2 = result + 1;
      break;
    case 1:
      ++at<u32>(v2, 108);
      while ( 1 )
      {
        result = b_seq(P(v2 + 16), P(t), mem<s16>(v6 + 12));
        if ( !result )
          break;
        if ( mem<u16>(result + 2) == 71 )
        {
          if ( mem<u16>(result + 4) == 1 )
          {
            ++*v2;
          }
          else if ( !mem<u16>(result + 4) )
          {
            at<u32>(v2, 132) = 0;
            make_at_line(mem<s16>(v6 + 2), P((s32*)v2 + 33));
          }
        }
      }
      break;
    case 2:
      if ( (g_pad[0].trig & 0x100) != 0 )
      {
        Se_On(0, 137, 0);
        make_efc(371, P(v6 + 156), P(v2 + 128), P(v6 + 42600), P(t), 0.0f, 0.0f, 0.0f, 1.0f);
        at<u32>(v2, 128) = 0;
        at<u32>(v2, 136) = 1;
        ++*v2;
      }
      goto LABEL_21;
    case 3:
      if ( (g_pad[0].held & 0x100) != 0 )
      {
        ++at<u32>(v2, 136);
        v18 = at<u32>(v2, 140);
        if ( (s32)(at<u32>(v2, 136)) > v18 )
          at<u32>(v2, 136) = P(v18);
        at<u32>(v2, 128) = P(at<u32>(v2, 136));
      }
      else
      {
        mem<u16>(G<s32>(0x805ABDF8) + 1900544 + 2 * mem<u32>(v6 + 144) + 21070) = 1;
        mem<u32>(v6 + 43248) = P(at<u32>(v2, 136));
        at<u32>(v2, 128) = -3;
        ++*v2;
      }
LABEL_21:
      result = pl00_act_trg_disp(P(v2));
      break;
    case 4:
      ++at<u32>(v2, 108);
      while ( 1 )
      {
        result = b_seq(P(v2 + 16), P(t), mem<s16>(v6 + 12));
        if ( !result )
          break;
        if ( mem<u16>(result + 2) == 71 )
        {
          v19 = mem<s16>(result + 4);
          if ( v19 == 4 )
          {
            v22 = at<u32>(v2, 136);
            if ( v22 )
            {
              if ( v22 > 90 )
              {
                if ( v22 >= 100 )
                  at<u32>(v2, 212) = 12;
                else
                  at<u32>(v2, 212) = 10;
              }
              else
              {
                at<u32>(v2, 212) = P(v22 / 10 + 1);
              }
            }
            else
            {
              at<u32>(v2, 212) = 1;
            }
            mem<u32>(G<s32>(0x805ABDF8) + 1921724) = 0;
            mem<u32>(G<s32>(0x805ABDF8) + 4 * mem<u32>(v6 + 144) + 1921728) = 0;
            mem<u32>(G<s32>(0x805ABDF8) + 1921720) = 1;
            mem<u32>(G<s32>(0x805ABDF8) + 1921716) = 3;
            at<u32>(v2, 128) = -2;
            at<u32>(v2, 8) = 0;
            ++*v2;
            v2[1] = 0;
          }
          else if ( v19 >= 4 )
          {
            if ( v19 < 6 )
            {
              boss_id__Fv = b_get_boss_id();
              if ( boss_id__Fv == 37 || boss_id__Fv == 62 || boss_id__Fv == 21 )
              {
                if ( (mem<u16>(G<s32>(0x805ABDF8) + 131688) & 1) != 0 )
                  mem<u16>(G<s32>(0x805ABDF8) + 131692) = 1;
                if ( (mem<u16>(G<s32>(0x805ABDF8) + 0x2ADE0) & 1) != 0 )
                  mem<u16>(G<s32>(0x805ABDF8) + 0x2ADE0 + 4) = 1;
                if ( (mem<u16>(G<s32>(0x805ABDF8) + 0x35958) & 1) != 0 )
                  mem<u16>(G<s32>(0x805ABDF8) + 0x35958 + 4) = 1;
                if ( (mem<u16>(G<s32>(0x805ABDF8) + 0x404D0) & 1) != 0 )
                  mem<u16>(G<s32>(0x805ABDF8) + 0x404D0 + 4) = 1;
              }
            }
          }
          else if ( v19 == 2 )
          {
            at<u32>(v2, 132) = 1;
            at<u16>(v2, 162) = -1;
            at<u16>(v2, 178) = -1;
            at<u16>(v2, 194) = -1;
            mem<f32>(v6 + 132) = mem<f32>(v7 + (18)) + (f32)(mem<f32>(v7 + (51)) + mem<f32>(v6 + 204));
            mem<f32>(v6 + 136) = mem<f32>(v6 + 76);
            mem<f32>(v6 + 140) = mem<f32>(v7 + (20));
          }
          else if ( v19 >= 2 )
          {
            v21 = 0.0f;
            at<u32>(v2, 208) = 0;
            make_efc(273, P(v6 + 156), P(v2 + 208), P(v6 + 42600), P(t), v21, v21, v21, 1.0f);
          }
        }
      }
      break;
    case 5:
      result = at<u32>(v2, 8);
      at<u32>(v2, 8) = P(result + 1);
      v23 = (s8)v2[1];
      if ( v23 == 2 )
      {
        if ( mem<s32>(gc<u8>(0x804A3814)) < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 1921724)) )
          mem<s32>(gc<u8>(0x804A3814)) = P(mem<u32>(G<s32>(0x805ABDF8) + 1921724));
        if ( mem<s32>(gc<u8>(0x804A3814)) >= 150 )
          check_target_data(31);
        mem<u32>(G<s32>(0x805ABDF8) + 1921720) = 0;
        mem<u32>(G<s32>(0x805ABDF8) + 1921716) = 0;
        btl_damage( P(mem<u32>(G<s32>(0x805ABDF8) + 614716)), P(mem<u32>(G<s32>(0x805ABDF8) + 1900544 + 4 * mem<u32>(v6 + 144) + 21184)), 0, 2);
        v24 = mem<u32>(G<s32>(0x805ABDF8) + 1900544 + 4 * mem<u32>(v6 + 144) + 21184);
        if ( v24 > mem<s32>(gc<u8>(0x804A37D4) + 4 * (0)) )
          mem<s32>(gc<u8>(0x804A37D4) + 4 * (0)) = P(mem<u32>(G<s32>(0x805ABDF8) + 1900544 + 4 * mem<u32>(v6 + 144) + 21184));
        if ( v24 >= 9999 )
          check_target_data(32);
        v25 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(v6 + 144);
        if ( !mem<u32>(v25 + 336) && mem<u16>(v25 + 6) != 2 )
        {
          mem<u16>(v25 + 6) = 2;
          mem<u16>(v25 + 238) |= 0x40u;
          mem<u16>(G<s32>(0x805ABDF8) + 1900544 + 2 * mem<s16>(v25 + 12) + 21070) = 0;
        }
        ++v2[1];
      }
      else if ( v23 >= 2 )
      {
        if ( v23 < 4 )
        {
          result = at<u32>(v2, 212);
          if ( (s32)(at<u32>(v2, 8)) >= 10 * (result + 1) )
          {
            at<u32>(v2, 208) = 1;
            b_seq_init(P(v2 + 16), P((gc<u8>(0x80334A64))), 1);
            result = *v2 + 1;
            *v2 = result;
            v2[1] = 0;
          }
        }
      }
      else if ( v2[1] )
      {
        if ( v23 >= 0 )
        {
          ++at<u32>(v2, 108);
          result = b_get_judgment_cnt2(P(mem<u32>(v6 + 144)));
          if ( !result )
          {
            ++v2[1];
          }
        }
      }
      else
      {
        mem<s16>(gc<u8>(0x803369D2)) = P(at<u32>(v2, 212));
        b_add_judgment_list(mem<s16>(v6 + 12), P(mem<u32>(v6 + 144)), 118, 0, P(v2 + 16), 100);
        at<u32>(v2, 108) = 1;
        ++v2[1];
      }
      break;
    case 6:
      ++at<u32>(v2, 108);
      while ( 1 )
      {
        result = b_seq(P(v2 + 16), P(t), mem<s16>(v6 + 12));
        if ( !result )
          break;
        if ( mem<u16>(result + 2) == 49 )
        {
          mem<u32>(v6 + 42824) -= at<u32>(v2, 136);
          ++*v2;
        }
      }
      break;
    case 7:
      result = v6 + 0x10000;
      if ( !mem<u32>(v6 + 42796) )
      {
        result = btl_ready_check();
        if ( result == 1 )
        {
          mem<u32>(G<s32>(0x805ABDF8) + 616944) = 0;
          mem<u32>(G<s32>(0x805ABDF8) + 616948) = 118;
          mem<u32>(G<s32>(0x805ABDF8) + 616952) = P(mem<s16>(v6 + 12));
          mem<u32>(t->at<u32>(12) + 16) = 1;
          kill_task(P(t));
        }
      }
      break;
    default:
      return;
  }
  return;
}

// 800DD5BC pl06_act_trg_disp__FP13PL06_ACT_WORK
s32 pl06_act_trg_disp(u8* a1) {
    alignas(8) u8 frame_[160] = {};  // original stack layout
    s16 (&v49)[4] = *reinterpret_cast<s16 (*)[4]>(frame_ + 16);
    f64& v50 = *reinterpret_cast<f64*>(frame_ + 24);
    s64& v51 = *reinterpret_cast<s64*>(frame_ + 32);
    f64& v52 = *reinterpret_cast<f64*>(frame_ + 40);
    s32 v6 = 0;
    s32 v7 = 0;
    u32 v8 = 0;
    s16* v9 = nullptr;
    s32 v10 = 0;
    s16 v11 = 0;
    s16 v12 = 0;
    s32 result = 0;
    s32 v14 = 0;
    u32* v15 = nullptr;
    f64 v16 = 0;
    u32* v18 = nullptr;
    f64 v19 = 0;
    u8* v20 = nullptr;
    f64 v21 = 0;
    s32 i = 0;
    u32* v23 = nullptr;
    s32 v24 = 0;
    s32 v25 = 0;
    s16 v26 = 0;
    s16 v27 = 0;
    s32 v28 = 0;
    s16 v29 = 0;
    s32 v30 = 0;
    s32 v31 = 0;
    s32* v32 = nullptr;
    s16 v33 = 0;
    s32 v34 = 0;
    s16 v35 = 0;
    s16 v36 = 0;
    f64 v37 = 0;
    u8* v38 = nullptr;
    s32 v40 = 0;
    f64 v41 = 0;
    f64 v42 = 0;
    s16 v43 = 0;
    s32 v44 = 0;

  v6 = 8;
  v7 = G<s32>(0x805ABDF8) + 43896 * at<u32>(a1, 116);
  if ( (at<u32>(a1, 140) & 0x1000) != 0 && (mem<s32>(gc<u8>(0x804A2060) + 4 * (0)) & 4) != 0 )
    disp_sprite2(7, 77, P((gc<u8>(0x80318AD0))), 0xFFFFFF7D, 20, 4);
  else
    disp_sprite2(7, 77, P((gc<u8>(0x80318AD0))), 0xFFFFFFFF, 18, 4);
  disp_sprite2(0, 15, P((gc<u8>(0x80318AF0))), 0xFFFFFFFF, 18, 4);
  disp_sprite2(431, 44, P((gc<u8>(0x80318B08))), 0xFFFFFFFF, 18, 4);
  disp_sprite(272, 280, 395, 0xFFFFFFFF, 18, 4, nullptr);
  if ( at<s32>(a1, 8) < 0 )
    at<u32>(a1, 8) = 0;
  v8 = at<u32>(a1, 132) ^ 0x80000000;
  v50 = at<u32>(a1, 8) ^ 0x80000000;
  v51 = (u32)(v8);
  v52 = (s32)(f32)ppc_fmadds(212.0f, (f32)((f32)((f64)(s32)(((u32)(s64)(v50)) ^ 0x80000000)) / (f32)((f64)(s32)(((u32)(s64)(v51)) ^ 0x80000000))), 292.0f);
  disp_panel(292, 300, (s16)(u16)(s64)(v52), 316, 0xFF0000FF, 18, 5);
  disp_panel(292, 300, 504, 316, 0xFFu, 17, 5);
  v9 = P((s16*)(gc<u8>(0x803188C8)));
  v10 = 0;
  v11 = 77;
  v12 = 81;
  do
  {
    if ( (at<u32>(a1, 140) & mem<u32>(reinterpret_cast<u8*>(v9) + 4)) != 0 && (mem<s32>(gc<u8>(0x804A2060) + 4 * (0)) & 4) != 0 && at<s16>(a1, 156) == v10 )
    {
      disp_sprite(431, v11, 394, 0xFFFFFF7D, 18, 5, nullptr);
    }
    else
    {
      disp_sprite(431, v11, 394, 0xFFFFFFFF, 18, 5, nullptr);
    }
    if ( (mem<u16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (1157) + 2 * (mem<s16>(v7 + 2))) & ~axl_forms_locked()  // port: Axl's forms
          & mem<u32>(reinterpret_cast<u8*>(v9) + 4)) != 0 )
    {
      disp_dic2(439, v12, 6, mem<s16>(v9), 0, 255, 4, 16, 16);
    }
    else
    {
      get_dic(6, mem<s16>(v9), P(v49));
      if ( v49[0] >= 10 )
        v49[0] = 10;
      disp_dic2(439, v12, 10, v49[0] + 89, 0, 255, 4, 16, 16);
    }
    ++v10;
    v11 += 24;
    v12 += 24;
    v9 += 20;
  }
  while ( v10 < 8 );
  if ( *a1 == 2 )
  {
    v14 = at<u32>(a1, 12);
    result = (u64)(1431655766LL * (v14 + 1)) >> 32;
    at<u32>(a1, 12) = P(v14 + 1);
    v6 = (v14 + 1) / 3;
    if ( v6 > 8 )
      v6 = 8;
  }
  v15 = P((int **)(gc<u8>(0x80318AB0)));
  v16 = 24.0f;
  v18 = P((u32*)(gc<u8>(0x80318AB0)));
  v19 = 0.5f;
  v20 = P(a1);
  v21 = 77.0f;
  for ( i = 0; i < v6; ++i )
  {
    v23 = P(mem<u32>(v18));
    v24 = 0;
    v25 = 0;
    result = 8 - mem<u32>(v23);
    v52 = result ^ 0x80000000;
    v26 = 401 - 27 * result;
    v51 = (s32)(f32)ppc_fmadds((f32)v16, (f32)((f32)((f64)(s32)(((u32)(s64)(v52)) ^ 0x80000000)) * (f32)v19), (f32)v21);
    v27 = v51;
    while ( v24 < (s32)(mem<u32>(mem<u32>(v18))) )
    {
      v28 = at<s16>(a1, 158);
      v29 = 0;
      if ( i == v28 )
      {
        v30 = at<s16>(a1, 156);
        if ( v24 == v30 || v24 == v30 + 1 )
          v29 = 2;
      }
      if ( i < v28 && v24 == at<s16>(v20, 160) )
        v29 = 1;
      disp_sprite(v26, v27, (s16)(mem<u32>(mem<u32>(v18) + 4 * (++v25)) + 4 * v29 + 396), 0xFFFFFFFF, 18, 5, nullptr);
      v27 += 24;
      ++v24;
    }
    ++v18;
    v20 += 2;
  }
  v31 = at<s16>(a1, 158);
  if ( v31 < 8 )
  {
    v32 = P((s32*)mem<u32>(gc<u8>(0x80318AB0) + 4 * (v31)));
    v33 = at<u16>(a1, 156);
    v34 = mem<s32>(v32);
    v34 = 8 - v34;
    v52 = v34 ^ 0x80000000;
    v35 = 401 - 27 * v34;
    v51 = (s32)(f32)ppc_fmadds(24.0f, (f32)((f32)((f64)(s32)(((u32)(s64)(v52)) ^ 0x80000000)) * 0.5f), 77.0f);
    v36 = v51;
    disp_sprite(v35, v51 + 24 * v33, 409, 0xFFFFFFFF, 18, 4, nullptr);
    if ( at<u16>(a1, 158) )
      disp_sprite(v35, v36 + 24 * (at<u16>(a1, 156) + 1), 409, 0xFFFFFFFF, 18, 4, nullptr);
  }
  v37 = 24.0f;
  v38 = P(a1);
  v40 = 0;
  v41 = 0.5f;
  v42 = 77.0f;
  while ( v40 < at<s16>(a1, 158) )
  {
    v43 = at<u16>(v38, 160);
    v44 = mem<s32>(mem<u32>(v15));
    v52 = (8 - v44) ^ 0x80000000;
    v51 = (s32)(f32)ppc_fmadds((f32)v37, (f32)((f32)((f64)(s32)(((u32)(s64)(v52)) ^ 0x80000000)) * (f32)v41), (f32)v42);
    disp_sprite(401 - 27 * (8 - v44), v51 + 24 * v43, 408, 0xFFFFFFFF, 18, 4, nullptr);
    ++v15;
    v38 += 2;
    ++v40;
  }
  return result;
}

// 800DDB9C pl06_act_trg__FP7task_st
void pl06_act_trg(task_st* t) {
    u8* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    f32* v5 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    u32* v10 = nullptr;
    s32 v11 = 0;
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
    f64 v23 = 0;
    f64 v24 = 0;
    f64 v25 = 0;
    f64 v26 = 0;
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
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = P(a1 + 24);
  v3 = mem<u32>(G<s32>(0x805ABDF8) + 614716);
  v4 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(a1 + 140);
  v5 = P((f32*)(G<s32>(0x805ABDF8) + 43896 * v3));
  switch ( mem<u8>(a1 + 24) )
  {
    case 0u:
      mem<u32>(G<s32>(0x805ABDF8) + 616944) = 0;
      mem<u32>(G<s32>(0x805ABDF8) + 616948) = 117;
      mem<u32>(G<s32>(0x805ABDF8) + 616952) = P(mem<s16>(v4 + 12));
      mem<u32>(G<s32>(0x805ABDF8) + 614720) = 0;
      mem<u32>(a1 + 156) = P(5 * mem<u32>(v4 + 42824));
      mem<u16>(a1 + 182) = 0;
      mem<u16>(a1 + 180) = 0;
      mem<u32>(a1 + 32) = P(mem<u32>(a1 + 156));
      mem<u32>(a1 + 36) = 0;
      b_seq_init(P(a1 + 40), P((gc<u8>(0x80334444))), 1);
      a1 = P((u32)*v2);
      *v2 = (u8)a1 + 1;
      return;
    case 1u:
      ++mem<u32>(a1 + 132);
      while ( 1 )
      {
        a1 = P((u32)b_seq(P(v2 + 16), P(t), mem<s16>(v4 + 12)));
        if ( !a1 )
          break;
        if ( mem<u16>(a1 + 2) == 71 )
        {
          if ( mem<u16>(a1 + 4) == 1 )
          {
            at<u32>(v2, 12) = 0;
            ++*v2;
          }
          else if ( !mem<u16>(a1 + 4) )
          {
            at<u32>(v2, 128) = 0;
            make_at_line(mem<s16>(v4 + 2), P((s32*)v2 + 32));
          }
        }
      }
      return;
    case 2u:
      ++mem<u32>(a1 + 132);
      while ( 1 )
      {
        v6 = b_seq(P(v2 + 16), P(t), mem<s16>(v4 + 12));
        if ( !v6 )
          break;
        if ( mem<u16>(v6 + 2) == 71 && mem<u16>(v6 + 4) == 2 )
        {
          at<u32>(v2, 12) = 0;
          v2[4] = 0;
          ++*v2;
        }
      }
      goto LABEL_47;
    case 3u:
      if ( mem<u8>(a1 + 28) == 4 )
      {
        mem<u8>(a1 + 25) = 0;
        ++*v2;
      }
      pl06_act_trg_disp(P(v2));
      disp_at_ready_go(P((s32*)v2 + 3), P((char*)v2 + 4), P(t));
      a1 = P(mem<u32>(reinterpret_cast<u8*>(v2) + 12));
      at<u32>(v2, 12) = P(a1 + 1);
      return;
    case 4u:
      mem<u32>(a1 + 160) = -1;
      if ( (g_pad[0].trig & 0x100) != 0 )
        mem<u32>(a1 + 160) = 0;
      if ( (g_pad[0].trig & 0x200) != 0 )
        mem<u32>(a1 + 160) = 1;
      if ( (g_pad[0].trig & 0x400) != 0 )
        mem<u32>(a1 + 160) = 2;
      if ( (g_pad[0].trig & 0x800) != 0 )
        mem<u32>(a1 + 160) = 3;
      if ( (g_pad[0].trig & 0x1000) != 0 )
      {
        mem<u16>(a1 + 182) = 0;
        mem<u16>(a1 + 180) = 0;
      }
      v7 = mem<u32>(a1 + 160);
      if ( v7 != -1 )
      {
        v8 = mem<s16>(a1 + 182);
        v9 = mem<s16>(a1 + 180);
        v10 = P(mem<u32>(gc<u8>(0x80318AB0) + 4 * (v8)));
        if ( v7 == mem<u32>(v10 + (v9 + 1)) && v9 < (s32)(mem<u32>(v10)) )
        {
          mem<u16>(&v2[2 * v8 + 160]) = v9;
          ++mem<u16>(a1 + 182);
          Se_On(0, 148, 0);
        }
        else if ( v7 == mem<u32>(v10 + (v9 + 2)) && v9 + 1 < (s32)(mem<u32>(v10)) )
        {
          mem<u16>(&v2[2 * v8 + 160]) = v9 + 1;
          ++mem<u16>(a1 + 182);
          ++mem<u16>(a1 + 180);
          Se_On(0, 148, 0);
        }
        else
        {
          Se_On(0, 3, 0);
        }
      }
      if ( at<s16>(v2, 158) < 8 )
      {
        v12 = at<u32>(v2, 8) + trigger_time_hold(false, 0);  // port: action_trigger_time
        at<u32>(v2, 8) = P(v12 - 1);
        if ( v12 - 1 <= 0 )
        {
          at<u32>(v2, 140) = 4096;
          at<u32>(v2, 144) = 153;
          at<u32>(v2, 12) = 0;
          ++*v2;
        }
      }
      else
      {
        v11 = mem<u32>((u32)((gc<u8>(0x803188C8))) + 4 * (10 * at<s16>(v2, 156) + 1));
        if ( (mem<u16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (1157) + 2 * (mem<s16>(v4 + 2))) & ~axl_forms_locked()  // port: Axl's forms
              & (u16)v11) != 0 )
        {
          at<u32>(v2, 140) |= v11;
          at<u32>(v2, 144) = P(mem<s16>((u32)((gc<u8>(0x803188C8))) + 2 * (20 * at<s16>(v2, 156))));
          at<u32>(v2, 12) = 0;
          *v2 = 5;
          Se_On(0, 149, 0);
        }
        else
        {
          at<u32>(v2, 140) = 4096;
          at<u32>(v2, 144) = 153;
          Se_On(0, 3, 0);
          at<u32>(v2, 12) = 0;
          *v2 = 5;
        }
      }
      goto LABEL_47;
    case 5u:
      v13 = mem<u32>(a1 + 36) + 1;
      mem<u32>(a1 + 36) = P(v13);
      if ( v13 >= 60 )
      {
        mem<u32>(a1 + 36) = 0;
        ++*v2;
      }
LABEL_47:
      a1 = P((u32)pl06_act_trg_disp(P(v2)));
      break;
    case 6u:
      ++mem<u32>(a1 + 132);
      while ( 1 )
      {
        a1 = P((u32)b_seq(P(v2 + 16), P(t), mem<s16>(v4 + 12)));
        if ( !a1 )
          break;
        v14 = mem<s16>(a1 + 2);
        if ( v14 == 71 )
        {
          if ( mem<u16>(a1 + 4) == 4 )
            at<u32>(v2, 128) = 1;
        }
        else if ( v14 == 49 )
        {
          mem<u32>(v4 + 42824) = 0;
          ++*v2;
          v2[1] = 0;
        }
      }
      break;
    case 7u:
      if ( mem<u8>(a1 + 25) == 1 )
      {
        v16 = 0;
        v17 = 0;
        while ( v16 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
        {
          v18 = mem<u32>(G<s32>(0x805ABDF8) + v17 + 614724);
          if ( v18 >= 3 && b_get_judgment_cnt2(v18) )
            mem<u32>(G<s32>(0x805ABDF8) + 1921708) = 1;
          v17 += 4;
          ++v16;
        }
        v19 = 0;
        v20 = 0;
        while ( v19 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
        {
          v21 = mem<u32>(G<s32>(0x805ABDF8) + v20 + 614724);
          if ( v21 >= 3 )
          {
            if ( mem<u32>(G<s32>(0x805ABDF8) + 1921708) )
            {
              if ( !b_get_judgment_cnt2(v21) )
              {
                v22 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(G<s32>(0x805ABDF8) + v20 + 614724);
                if ( !mem<u32>(v22 + 336) && mem<u16>(v22 + 6) != 2 )
                {
                  mem<u16>(v22 + 6) = 2;
                  mem<u16>(v22 + 238) |= 0x40u;
                  mem<u16>(G<s32>(0x805ABDF8) + 2 * mem<s16>(v22 + 12) + 1921614) = 0;
                }
              }
            }
          }
          v20 += 4;
          ++v19;
        }
        a1 = P((u32)(v4 + 0x10000));
        if ( !mem<u32>(v4 + 42796) )
          *v2 = 10;
      }
      else if ( !mem<u8>(a1 + 25) )
      {
        v15 = mem<u32>(a1 + 168);
        if ( v15 == 153 )
        {
          mem<u32>(G<s32>(0x805ABDF8) + 614720) = 1;
          mem<u32>(G<s32>(0x805ABDF8) + 614724) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716));
          mem<u16>(G<s32>(0x805ABDF8) + 1900544 + 2 * mem<u32>(G<s32>(0x805ABDF8) + 614716) + 21070) = 1;
          mem<u16>(v4 + 6) = 2;
          mem<u16>(v4 + 8) = P(mem<u32>(a1 + 168));
          mem<u16>(v4 + 10) = 0;
          if ( (mem<u16>(G<s32>(0x805ABDF8)) & 1) != 0 )
            mem<u16>(G<s32>(0x805ABDF8) + 4) = 1;
          if ( (mem<u16>(G<s32>(0x805ABDF8) + 43896) & 1) != 0 )
            mem<u16>(G<s32>(0x805ABDF8) + 43900) = 1;
          if ( (mem<u16>(G<s32>(0x805ABDF8) + 87792) & 1) != 0 )
            mem<u16>(G<s32>(0x805ABDF8) + 87796) = 1;
          if ( (mem<u16>(G<s32>(0x805ABDF8) + 131688) & 1) != 0 )
            mem<u16>(G<s32>(0x805ABDF8) + 131692) = 1;
          if ( (mem<u16>(G<s32>(0x805ABDF8) + 175584) & 1) != 0 )
            mem<u16>(G<s32>(0x805ABDF8) + 175588) = 1;
          if ( (mem<u16>(G<s32>(0x805ABDF8) + 219480) & 1) != 0 )
            mem<u16>(G<s32>(0x805ABDF8) + 219484) = 1;
          if ( (mem<u16>(G<s32>(0x805ABDF8) + 263376) & 1) != 0 )
            mem<u16>(G<s32>(0x805ABDF8) + 263380) = 1;
          a1 = P((u32)mem<u8>(a1 + 25));
          v2[1] = (u8)a1 + 1;
        }
        else
        {
          if ( loword(mem<s32>(gc<u8>(0x80335918) + 4 * (9 * v15 + 6))) == 1 )
          {
            mem<u16>(G<s32>(0x805ABDF8) + 1900544 + 2 * v3 + 21070) = 1;
          }
          else
          {
            if ( v15 == 155 || v15 == 157 || v15 == 159 )
              mem<u32>(G<s32>(0x805ABDF8) + 1921536) |= 0x20u;
            if ( (mem<u16>(G<s32>(0x805ABDF8) + 131688) & 0x10) == 0 && mem<u16>(G<s32>(0x805ABDF8) + 131688) )
              mem<u16>(G<s32>(0x805ABDF8) + 0x1D5254) = 1;
            if ( (mem<u16>(G<s32>(0x805ABDF8) + 175584) & 0x10) == 0 && mem<u16>(G<s32>(0x805ABDF8) + 175584) )
              mem<u16>(G<s32>(0x805ABDF8) + 0x1D5256) = 1;
            if ( (mem<u16>(G<s32>(0x805ABDF8) + 219480) & 0x10) == 0 && mem<u16>(G<s32>(0x805ABDF8) + 219480) )
              mem<u16>(G<s32>(0x805ABDF8) + 0x1D5258) = 1;
            if ( (mem<u16>(G<s32>(0x805ABDF8) + 263376) & 0x10) == 0 && mem<u16>(G<s32>(0x805ABDF8) + 263376) )
              mem<u16>(G<s32>(0x805ABDF8) + 0x1D525A) = 1;
          }
          a1 = P((u32)(*v2 + 1));
          *v2 = (u8)a1;
          v2[1] = 0;
        }
      }
      break;
    case 8u:
      switch ( mem<u8>(a1 + 25) )
      {
        case 0u:
          mem<u32>(a1 + 172) = P(btl_make_skill_file( 0, P(mem<u32>(a1 + 168)), -1, P(mem<u32>(G<s32>(0x805ABDF8) + 614676))));
          if ( at<u32>(v2, 148) )
          {
            load_arc(0);
            ++v2[1];
          }
          else
          {
            a1 = P((u32)v2[1]);
            v2[1] = (u8)a1 + 2;
          }
          break;
        case 1u:
          a1 = P((u32)arc_sync(0));
          if ( !a1 )
          {
            ++v2[1];
            a1 = P((u32)btl_out_memory_info(P(mem<u32>(G<s32>(0x805ABDF8) + 614676) + at<u32>(v2, 148))));
          }
          break;
        case 2u:
          v23 = 0.0f;
          v24 = -1000.0f;
          v25 = 0.0f;
          v26 = 1.0f;
          mem<u32>(v4 + 42764) = P(g_arcBase[mem<u32>(G<s32>(0x805ABDF8) + 614676) + mem<u32>(a1 + 172)]);
          mem<u32>(a1 + 176) = 0;
          make_efc(184, P(v4 + 156), P(a1 + 176), P(v4 + 42600), 0, v23, v24, v25, v26);
          at<u32>(v2, 8) = 64;
          b_stream_start(103);
          ++v2[1];
          break;
        case 3u:
          a1 = P(mem<u32>(a1 + 32));
          if ( a1 )
            at<u32>(v2, 8) = P(a1 - 1);
          if ( !at<u32>(v2, 8) )
          {
            set_fade_color(0xFFu, 0xFFu, 0xFFu);
            set_fade_out();
            ++v2[1];
          }
          break;
        case 4u:
          a1 = P((u32)check_fade());
          if ( !a1 )
          {
            mem<f32>(v4 + 43432) = mem<f32>(v4 + 60);
            mem<f32>(v4 + 43436) = mem<f32>(v4 + 64);
            mem<f32>(v4 + 43440) = mem<f32>(v4 + 68);
            mem<f32>(v4 + 60) = mem<f32>((u32)(mem<u32>(gc<u8>(0x80335310) + 4 * (0))));
            mem<f32>(v4 + 64) = mem<f32>((u32)(mem<u32>(gc<u8>(0x80335310) + 4 * (0))) + 4 * (1));
            mem<f32>(v4 + 68) = mem<f32>((u32)(mem<u32>(gc<u8>(0x80335310) + 4 * (0))) + 4 * (2));
            mem<f32>(v4 + 72) = mem<f32>(v4 + 60);
            mem<f32>(v4 + 76) = mem<f32>(v4 + 64);
            mem<f32>(v4 + 80) = mem<f32>(v4 + 68);
            if ( mem<u16>(v4 + 12) )
              mem<u16>(G<s32>(0x805ABDF8) + 4) = 0;
            if ( mem<u16>(v4 + 12) != 1 )
              mem<u16>(G<s32>(0x805ABDF8) + 43900) = 0;
            if ( mem<u16>(v4 + 12) != 2 )
              mem<u16>(G<s32>(0x805ABDF8) + 87796) = 0;
            at<u32>(v2, 152) = 2;
            ++v2[1];
          }
          break;
        case 5u:
          mem<u16>(v4 + 238) = 0;
          mem<u16>(v4 + 4) = 0;
          mem<u32>(v4 + 43260) = P(mem<u32>(v4 + 252));
          mem<u32>(v4 + 43252) = P(mem<u32>(a1 + 168));
          mem<u32>(v4 + 43248) = 1;
          pl06_syokan_alloc(P((u8*)v4));
          ++v2[1];
          break;
        case 6u:
          mem<u16>(v4 + 4) = 1;
          set_fade_in();
          ++v2[1];
          break;
        case 7u:
          a1 = P((u32)check_fade());
          if ( !a1 )
          {
            ++v2[1];
          }
          break;
        case 8u:
          v27 = loword(mem<s32>(gc<u8>(0x80335918) + 4 * (9 * mem<u32>(a1 + 168) + 6)));
          if ( v27 == 1 )
          {
            mem<u32>(G<s32>(0x805ABDF8) + 614720) = 1;
            mem<u32>(G<s32>(0x805ABDF8) + 614724) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716));
            mem<f32>(v4 + 132) = mem<f32>(v5 + (18)) + (f32)(mem<f32>(v5 + (51)) + mem<f32>(v4 + 204));
            mem<f32>(v4 + 136) = mem<f32>(v4 + 76);
            mem<f32>(v4 + 140) = mem<f32>(v5 + (20));
          }
          else if ( v27 == 5 )
          {
            mem<u32>(G<s32>(0x805ABDF8) + 614720) = 0;
            v28 = 131688;
            v29 = 3;
            v30 = 2;
            do
            {
              v31 = G<s32>(0x805ABDF8);
              if ( (mem<u16>(G<s32>(0x805ABDF8) + v28) & 0x10) == 0 && mem<u16>(G<s32>(0x805ABDF8) + v28) )
              {
                v32 = mem<u32>(G<s32>(0x805ABDF8) + 614720);
                mem<u32>(G<s32>(0x805ABDF8) + 614720) = P(v32 + 1);
                mem<u32>(v31 + 4 * v32 + 614724) = P(v29);
              }
              v33 = G<s32>(0x805ABDF8);
              v34 = v28 + 43896;
              v35 = v29 + 1;
              if ( (mem<u16>(G<s32>(0x805ABDF8) + v34) & 0x10) == 0 && mem<u16>(G<s32>(0x805ABDF8) + v34) )
              {
                v36 = mem<u32>(G<s32>(0x805ABDF8) + 614720);
                mem<u32>(G<s32>(0x805ABDF8) + 614720) = P(v36 + 1);
                mem<u32>(v33 + 4 * v36 + 614724) = P(v35);
              }
              v29 = v35 + 1;
              v28 = v34 + 43896;
              --v30;
            }
            while ( v30 );
          }
          mem<u16>(v4 + 6) = 2;
          mem<u16>(v4 + 8) = P(at<u32>(v2, 144));
          mem<u16>(v4 + 10) = 0;
          ++v2[1];
          break;
        case 9u:
          if ( mem<u16>(v4 + 8) != 155 )
          {
            v37 = 0;
            v38 = 0;
            while ( v37 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
            {
              v39 = mem<u32>(G<s32>(0x805ABDF8) + v38 + 614724);
              if ( v39 >= 3 && b_get_judgment_cnt2(v39) )
                mem<u32>(G<s32>(0x805ABDF8) + 1921708) = 1;
              v38 += 4;
              ++v37;
            }
            v40 = 0;
            v41 = 0;
            while ( v40 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
            {
              v42 = mem<u32>(G<s32>(0x805ABDF8) + v41 + 614724);
              if ( v42 >= 3 )
              {
                if ( mem<u32>(G<s32>(0x805ABDF8) + 1921708) )
                {
                  if ( !b_get_judgment_cnt2(v42) )
                  {
                    v43 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(G<s32>(0x805ABDF8) + v41 + 614724);
                    if ( !mem<u32>(v43 + 336) && mem<u16>(v43 + 6) != 2 )
                    {
                      mem<u16>(v43 + 6) = 2;
                      mem<u16>(v43 + 238) |= 0x40u;
                      mem<u16>(G<s32>(0x805ABDF8) + 2 * mem<s16>(v43 + 12) + 1921614) = 0;
                    }
                  }
                }
              }
              v41 += 4;
              ++v40;
            }
          }
          a1 = P((u32)(v4 + 0x10000));
          if ( !mem<u32>(v4 + 42796) )
          {
            if ( mem<u16>(v4 + 4) )
            {
              mem<u16>(v4 + 44) = 2;
              mem<u16>(v4 + 46) = 255;
            }
            ++v2[1];
          }
          break;
        case 0xAu:
          if ( !mem<u16>(v4 + 4) )
          {
            b_camera_reset();
            if ( (mem<u16>(G<s32>(0x805ABDF8) + 131688) & 1) != 0 )
              mem<u16>(G<s32>(0x805ABDF8) + 131692) = 1;
            if ( (mem<u16>(G<s32>(0x805ABDF8) + 0x2ADE0) & 1) != 0 )
              mem<u16>(G<s32>(0x805ABDF8) + 0x2ADE0 + 4) = 1;
            if ( (mem<u16>(G<s32>(0x805ABDF8) + 0x35958) & 1) != 0 )
              mem<u16>(G<s32>(0x805ABDF8) + 0x35958 + 4) = 1;
            if ( (mem<u16>(G<s32>(0x805ABDF8) + 0x404D0) & 1) != 0 )
              mem<u16>(G<s32>(0x805ABDF8) + 0x404D0 + 4) = 1;
            mem<f32>(v4 + 60) = mem<f32>(v4 + 43432);
            mem<f32>(v4 + 64) = mem<f32>(v4 + 43436);
            mem<f32>(v4 + 68) = mem<f32>(v4 + 43440);
            mem<f32>(v4 + 72) = mem<f32>(v4 + 60);
            mem<f32>(v4 + 76) = mem<f32>(v4 + 64);
            mem<f32>(v4 + 80) = mem<f32>(v4 + 68);
            pl06_syokan_free(P((u8*)v4));
            mem<u32>(v4 + 252) = P(mem<u32>(v4 + 43260));
            mem<u32>(v4 + 42648) = P(mem<u32>(v4 + 252));
            mem<u16>(v4 + 232) = P(b_get_pl_fwmt(P((u8*)v4)));
            mem<u16>(mem<u32>(v4 + 252) + 8) = P(mem<u16>(v4 + 232));
            mem<u16>(mem<u32>(v4 + 252) + 12) = 0;
            mem<u16>(mem<u32>(v4 + 252) + 14) = 1;
            set_chr_anim(P(mem<u32>(v4 + 252)));
            mem<u32>(v4 + 43248) = 0;
            mem<u16>(G<s32>(0x805ABDF8) + 4) = 1;
            mem<u16>(G<s32>(0x805ABDF8) + 43900) = 1;
            mem<u16>(G<s32>(0x805ABDF8) + 87796) = 1;
            ++v2[1];
          }
          break;
        case 0xBu:
          if ( !mem<u16>(v4 + 44) )
            *v2 = 10;
          break;
        default:
          return;
      }
      break;
    case 0xAu:
      mem<u32>(G<s32>(0x805ABDF8) + 616944) = 0;
      mem<u32>(G<s32>(0x805ABDF8) + 616948) = 117;
      mem<u32>(G<s32>(0x805ABDF8) + 616952) = P(mem<s16>(v4 + 12));
      mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
      kill_task(P(a1));
      break;
    default:
      return;
  }
  return;
}

// 800DEB94 pl05_act_trg_disp__FP13PL05_ACT_WORK
s32 pl05_act_trg_disp(u8* a1) {
    u32 v2 = 0;
    s16 v3 = 0;
    s16 v4 = 0;
    s32 v5 = 0;
    s32 result = 0;
    u8* v7 = nullptr;
    u16* v8 = nullptr;
    s32 i = 0;
    u32 v10 = 0;
    s32 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    f64 v16 = 0;

  disp_sprite(330, 280, 377, 0xFFFFFFFF, 18, 4, nullptr);
  if ( at<s32>(a1, 8) < 0 )
    at<u32>(a1, 8) = 0;
  v14 = at<u32>(a1, 8) ^ 0x80000000;
  disp_panel( 346, 300, (s32)(f32)ppc_fmadds(212.0f, (f32)((f32)((f64)(s32)(((u32)(s64)(v14)) ^ 0x80000000)) / (f32)((f64)(s32)(at<u32>(a1, 132)))), 346.0f), 316, 0xFF0000FF, 18, 5);
  disp_panel(346, 300, 558, 316, 0xFFu, 17, 5);
  disp_sprite(382, 248, 378, 0xFFFFFFFF, 18, 4, nullptr);
  disp_sprite(269, 194, 382, 0xFFFFFFFF, 18, 4, nullptr);
  if ( (s8)*a1 < 4 )
  {
    disp_sprite(260, 186, 387, 0xFFFFFFFF, 18, 3, nullptr);
    goto LABEL_17;
  }
  v2 = (mem<s32>(gc<u8>(0x804A2060) + 4 * (0)) % 0x50u) >> 4;
  if ( (s16)v2 != 2 )
  {
    if ( (s16)v2 >= 2 )
    {
      if ( (s16)v2 < 4 )
      {
        v3 = -1;
        v4 = 0;
        goto LABEL_14;
      }
    }
    else
    {
      if ( !(u16)v2 )
      {
        v3 = -7;
        v4 = -1;
        goto LABEL_14;
      }
      if ( (v2 & 0x8000u) == 0 )
      {
        v3 = 0;
        v4 = -1;
        goto LABEL_14;
      }
    }
  }
  v3 = 0;
  v4 = 0;
LABEL_14:
  if ( (s16)v2 < 4 )
    disp_sprite(v3 + 261, v4 + 186, v2 + 384, 0xFFFFFFFF, 18, 3, nullptr);
LABEL_17:
  disp_sprite2(44, 218, P((gc<u8>(0x80318860))), 0xFFFFFFFF, 18, 4);
  v5 = at<s16>(a1, 316) / 4 + 1;
  if ( v5 >= at<s16>(a1, 140) )
    v5 = at<s16>(a1, 140);
  result = (s32)(gc<u8>(0x80320000));
  v7 = P(a1);
  v8 = P((gc<u8>(0x80318878)));
  for ( i = 0; i < v5; ++i )
  {
    if ( i != v5 - 1 || (v10 = at<s16>(a1, 316), v10 == 4 * at<s16>(a1, 140)) )
    {
      if ( i >= 9 )
        disp_sprite(mem<u32>(v8) + 12, P(mem<u32>(v8 + (2)) + 6), 383, 0xFFFFFFFF, 18, 4, nullptr);
      else
        disp_sprite(mem<u32>(v8) + 28, P(mem<u32>(v8 + (2)) + 20), i + 368, 0xFFFFFFFF, 18, 4, nullptr);
      at<u16>(v7, 166) = 0;
      result = 88;
      at<u16>(v7, 164) = 0x4000;
      at<u16>(v7, 156) = P(mem<u32>(v8) + 44);
      at<u16>(v7, 158) = P(mem<u32>(v8 + (2)) + 36);
      at<u16>(v7, 160) = 88;
      at<u16>(v7, 162) = 72;
      at<u16>(v7, 168) = 0;
    }
    else
    {
      if ( v10 == at<s16>(a1, 142) )
      {
        v16 = (rol32((v10 << 30) - (v10 >> 31), 2) + (v10 >> 31)) ^ 0x80000000;
        at<f32>(a1, 324) = (f32)((f64)(s32)(((u32)(s64)(v16)) ^ 0x80000000)) * 0.25f;
      }
      else
      {
        v11 = rol32((v10 << 30) - (v10 >> 31), 2) + (v10 >> 31);
        if ( v11 == 3 )
        {
          if ( !at<u32>(a1, 136) )
          {
            at<u32>(a1, 136) = 1;
            Se_On(0, 393, 0);
          }
          v15 = (rol32((at<s16>(a1, 316) << 30) - ((u32)at<s16>(a1, 316) >> 31), 2) + ((u32)at<s16>(a1, 316) >> 31) + 1) ^ 0x80000000;
          at<f32>(a1, 320) = ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v15)) ^ 0x80000000)), 0.25f, 0.4f);
        }
        else
        {
          at<f32>(a1, 320) = (f32)((f64)(s32)((v11 + 1))) * 0.25f;
        }
        if ( at<f32>(a1, 324) >= (f64)at<f32>(a1, 320) )
        {
          at<f32>(a1, 324) = (f32)((f64)(s32)((rol32( (at<s16>(a1, 316) << 30) - ((u32)at<s16>(a1, 316) >> 31), 2) + ((u32)at<s16>(a1, 316) >> 31)))) * 0.25f;
        }
        else
        {
          if ( rol32((at<s16>(a1, 316) << 30) - ((u32)at<s16>(a1, 316) >> 31), 2) + ((u32)at<s16>(a1, 316) >> 31) == 3 )
            at<f32>(a1, 324) = at<f32>(a1, 324) + 0.06f;
          else
            at<f32>(a1, 324) = at<f32>(a1, 324) + 0.02f;
          if ( at<f32>(a1, 324) >= (f64)at<f32>(a1, 320) )
          {
            at<f32>(a1, 324) = at<f32>(a1, 320);
            ++at<u16>(a1, 316);
            at<u32>(a1, 136) = 0;
          }
        }
      }
      at<u16>(v7, 166) = 0;
      v12 = 88.0f;
      at<u16>(v7, 164) = 0x4000;
      v13 = 72.0f;
      at<u16>(v7, 156) = P(mem<u32>(v8) + 44);
      result = mem<u32>(reinterpret_cast<u8*>(v8) + 4);
      at<u16>(v7, 158) = P(result + 36);
      at<u16>(v7, 160) = P((s32)(f32)((f32)v12 * at<f32>(a1, 324)));
      at<u16>(v7, 162) = P((s32)(f32)((f32)v13 * at<f32>(a1, 324)));
      at<u16>(v7, 168) = 0;
    }
    v7 += 16;
    v8 += 4;
  }
  return result;
}

// 800DF108 pl05_act_trg__FP7task_st
void pl05_act_trg(task_st* t) {
    u8* v2 = nullptr;
    s32 v3 = 0;
    s16 v4 = 0;
    u8* v5 = nullptr;
    s32 v6 = 0;
    u8* v7 = nullptr;
    s32 v8 = 0;
    s32 v9 = 0;
    s16 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 i = 0;
    s32 v20 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = P(a1 + 24);
  v3 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(a1 + 140);
  switch ( mem<u8>(a1 + 24) )
  {
    case 0u:
      mem<u32>(G<s32>(0x805ABDF8) + 616944) = 0;
      mem<u32>(G<s32>(0x805ABDF8) + 616948) = 116;
      mem<u32>(G<s32>(0x805ABDF8) + 616952) = P(mem<s16>(v3 + 12));
      mem<u32>(G<s32>(0x805ABDF8) + 614720) = 0;
      mem<u32>(a1 + 156) = P(6 * mem<u32>(v3 + 42824));
      mem<u16>(a1 + 166) = 0;
      mem<u16>(a1 + 340) = 0;
      mem<u32>(a1 + 168) = 0;
      mem<u32>(a1 + 32) = P(mem<u32>(a1 + 156));
      v4 = mem<u16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (1157) + 2 * (mem<s16>(v3 + 2)));
      if ( (v4 & 0x200) != 0 )
      {
        at<u16>(v2, 140) = 10;
      }
      else if ( (mem<u16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (1157) + 2 * (mem<s16>(v3 + 2))) & 0x100) != 0 )
      {
        at<u16>(v2, 140) = 9;
      }
      else if ( (v4 & 0x80) != 0 )
      {
        at<u16>(v2, 140) = 8;
      }
      else if ( (v4 & 0x40) != 0 )
      {
        at<u16>(v2, 140) = 7;
      }
      else if ( (v4 & 0x20) != 0 )
      {
        at<u16>(v2, 140) = 6;
      }
      else if ( (v4 & 0x10) != 0 )
      {
        at<u16>(v2, 140) = 5;
      }
      else if ( (v4 & 8) != 0 )
      {
        at<u16>(v2, 140) = 4;
      }
      else if ( (v4 & 4) != 0 )
      {
        at<u16>(v2, 140) = 3;
      }
      else if ( (v4 & 2) != 0 )
      {
        at<u16>(v2, 140) = 2;
      }
      else
      {
        at<u16>(v2, 140) = 1;
      }
      b_seq_init(P(v2 + 16), P((gc<u8>(0x80334144))), 1);
      a1 = P((u32)*v2);
      *v2 = (u8)a1 + 1;
      return;
    case 1u:
      ++mem<u32>(a1 + 132);
      while ( 1 )
      {
        a1 = P((u32)b_seq(P(v2 + 16), P(t), mem<s16>(v3 + 12)));
        if ( !a1 )
          break;
        if ( mem<u16>(a1 + 2) == 71 )
        {
          if ( mem<u16>(a1 + 4) == 1 )
          {
            at<u32>(v2, 12) = 0;
            v5 = P(v2);
            v6 = 0;
            do
            {
              at<u16>(v5, 166) = 1;
              v7 = P((u8*)make_task(at_sprite, P(t), P(t->at<u32>(20) + 1)) + 24);
              gc_memset(P(v7), 0, 124);
              ++v6;
              mem<u32>(v7 + 112) = P(v5 + 156);
              mem<u16>(v7 + 122) = 381;
              v5 += 16;
              mem<u16>(v7 + 116) = 100;
              mem<u16>(v7 + 118) = 18;
              mem<u16>(v7 + 120) = 4;
            }
            while ( v6 < 10 );
            ++*v2;
          }
          else if ( !mem<u16>(a1 + 4) )
          {
            at<u32>(v2, 128) = 0;
            make_at_line(mem<s16>(v3 + 2), P((s32*)v2 + 32));
          }
        }
      }
      return;
    case 2u:
      ++mem<u32>(a1 + 132);
      while ( 1 )
      {
        v8 = b_seq(P(v2 + 16), P(t), mem<s16>(v3 + 12));
        if ( !v8 )
          break;
        if ( mem<u16>(v8 + 2) == 71 && mem<u16>(v8 + 4) == 2 )
        {
          at<u32>(v2, 12) = 0;
          v2[4] = 0;
          ++*v2;
        }
      }
      goto LABEL_70;
    case 3u:
      if ( mem<u8>(a1 + 28) == 4 )
      {
        mem<u8>(a1 + 25) = 0;
        ++*v2;
      }
      pl05_act_trg_disp(P(v2));
      disp_at_ready_go(P((s32*)v2 + 3), P((char*)v2 + 4), P(t));
      a1 = P(mem<u32>(reinterpret_cast<u8*>(v2) + 12));
      at<u32>(v2, 12) = P(a1 + 1);
      return;
    case 4u:
      if ( (&G<s16>(0x8047858C))[0] < 5 )
      {
        mem<u32>(a1 + 168) = 0;
      }
      else
      {
        v9 = (g_pad[0].cstickAngle + 0xFFFF) % 0xFFFF;
        if ( v9 < 61440 && v9 >= 4096 )
        {
          if ( v9 >= 12288 )
          {
            if ( v9 >= 20480 )
            {
              if ( v9 >= 28672 )
              {
                if ( v9 >= 36864 )
                {
                  if ( v9 >= 45056 )
                  {
                    if ( v9 >= 53248 )
                      mem<u32>(a1 + 168) |= 0x80u;
                    else
                      mem<u32>(a1 + 168) |= 0x40u;
                  }
                  else
                  {
                    mem<u32>(a1 + 168) |= 0x20u;
                  }
                }
                else
                {
                  mem<u32>(a1 + 168) |= 0x10u;
                }
              }
              else
              {
                mem<u32>(a1 + 168) |= 8u;
              }
            }
            else
            {
              mem<u32>(a1 + 168) |= 4u;
            }
          }
          else
          {
            mem<u32>(a1 + 168) |= 2u;
          }
        }
        else
        {
          mem<u32>(a1 + 168) |= 1u;
        }
        if ( mem<u32>(a1 + 168) == 255 )
        {
          v10 = mem<u16>(a1 + 166) + 1;
          mem<u16>(a1 + 166) = P(v10);
          v11 = v10;
          v12 = 4 * at<s16>(v2, 140);
          if ( v11 > v12 )
            at<u16>(v2, 142) = P(v12);
          at<u32>(v2, 144) = 0;
        }
      }
      v13 = 4 * at<s16>(v2, 140);
      if ( at<s16>(v2, 316) < v13 )
      {
        v14 = at<u32>(v2, 8) + trigger_time_turn(mem<u16>(a1 + 166));  // port: action_trigger_time
        at<u32>(v2, 8) = P(v14 - 1);
        if ( v14 - 1 <= 0 )
        {
          at<u32>(v2, 12) = 0;
          ++*v2;
        }
      }
      else
      {
        at<u16>(v2, 316) = P(v13);
        at<u32>(v2, 12) = 0;
        ++*v2;
      }
      goto LABEL_70;
    case 5u:
      v15 = mem<u32>(a1 + 36) + 1;
      mem<u32>(a1 + 36) = P(v15);
      if ( v15 >= 60 )
      {
        mem<u32>(a1 + 36) = 0;
        ++*v2;
      }
LABEL_70:
      a1 = P((u32)pl05_act_trg_disp(P(v2)));
      break;
    case 6u:
      ++mem<u32>(a1 + 132);
      while ( 1 )
      {
        a1 = P((u32)b_seq(P(v2 + 16), P(t), mem<s16>(v3 + 12)));
        if ( !a1 )
          break;
        v16 = mem<s16>(a1 + 2);
        if ( v16 == 71 )
        {
          v17 = mem<s16>(a1 + 4);
          if ( v17 == 5 )
          {
            v18 = 10 * at<s16>(v2, 142) / 4;
            if ( v18 > 100 )
              v18 = 100;
            mem<s32>(gc<u8>(0x80343380)) = P(v18);
            mem<s32>(gc<u8>(0x803433A4)) = P(v18);
            if ( v18 > 30 )
            {
              if ( v18 > 60 )
                mem<s16>(gc<u8>(0x8033733A)) = 15;
              else
                mem<s16>(gc<u8>(0x8033733A)) = 14;
            }
            else
            {
              mem<s16>(gc<u8>(0x8033733A)) = 13;
            }
            for ( i = 0; i < 3; ++i )
            {
              if ( b_life_check(i) )
              {
                v20 = mem<s16>(v3 + 12);
                if ( v20 == i )
                  b_add_judgment_list(v20, i, 6, 5, P((u8*)(G<s32>(0x805ABDF8) + 1940976)), 100);
                else
                  b_add_judgment_list(v20, i, 5, 5, P((u8*)(G<s32>(0x805ABDF8) + 1940976)), 100);
              }
            }
          }
          else if ( v17 == 4 )
          {
            at<u32>(v2, 128) = 1;
            at<u16>(v2, 166) = -1;
            at<u16>(v2, 182) = -1;
            at<u16>(v2, 198) = -1;
            at<u16>(v2, 214) = -1;
            at<u16>(v2, 230) = -1;
            at<u16>(v2, 246) = -1;
            at<u16>(v2, 262) = -1;
            at<u16>(v2, 278) = -1;
            at<u16>(v2, 294) = -1;
            at<u16>(v2, 310) = -1;
          }
        }
        else if ( v16 == 49 )
        {
          ++*v2;
        }
      }
      break;
    case 7u:
      mem<u32>(v3 + 42824) = 0;
      mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
      kill_task(P(a1));
      break;
    default:
      return;
  }
  return;
}

// 800DF84C pl04_act_trg_disp__FP13PL04_ACT_WORK
s32 pl04_act_trg_disp(u8* a1) {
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
    s32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    f64 v21 = 0;
    f64 v22 = 0;
    f64 v23 = 0;
    f64 v24 = 0;
    f64 v25 = 0;
    f64 v26 = 0;
    f64 v27 = 0;
    f64 v28 = 0;
    s16 atan2__Fff = 0;
    s32 v30 = 0;
    u16 v31 = 0;
    u32 v32 = 0;
    u32 v33 = 0;
    u16 v34 = 0;
    u32 v35 = 0;
    u32 v36 = 0;
    u16 v37 = 0;
    u32 v38 = 0;
    u32 v39 = 0;
    s32 v40 = 0;
    u8* v41 = nullptr;
    s32 v42 = 0;
    u8* v43 = nullptr;
    u8* v44 = nullptr;
    s32 v45 = 0;
    s32 v46 = 0;
    s32 v47 = 0;
    u64 v48 = 0;
    u64 v49 = 0;
    u64 v50 = 0;
    s32 v51 = 0;
    u8* v52 = nullptr;
    u8* v53 = nullptr;
    s32 v54 = 0;
    s32 result = 0;
    u64 v56 = 0;
    s32 v57 = 0;

  v8 = 0;
  v9 = 0;
  v10 = 1;
  if ( !G<u8>(0x805ABDD8) )
  {
    { u64 id_ = name2id("REEL_1-1"); mem<s32>(gc<u8>(0x80318808) + 4 * (0)) = (u32)(id_ >> 32); v11 = (u32)id_; }
    mem<s32>(gc<u8>(0x8031880C)) = P(v11);
    { u64 id_ = name2id("REEL_1-2"); mem<s32>(gc<u8>(0x80318810)) = (u32)(id_ >> 32); v12 = (u32)id_; }
    mem<s32>(gc<u8>(0x80318814)) = P(v12);
    { u64 id_ = name2id("REEL_1-3"); mem<s32>(gc<u8>(0x80318818)) = (u32)(id_ >> 32); v13 = (u32)id_; }
    mem<s32>(gc<u8>(0x8031881C)) = P(v13);
    { u64 id_ = name2id("REEL_2-1"); mem<s32>(gc<u8>(0x80318820)) = (u32)(id_ >> 32); v14 = (u32)id_; }
    mem<s32>(gc<u8>(0x80318824)) = P(v14);
    { u64 id_ = name2id("REEL_2-2"); mem<s32>(gc<u8>(0x80318828)) = (u32)(id_ >> 32); v15 = (u32)id_; }
    mem<s32>(gc<u8>(0x8031882C)) = P(v15);
    { u64 id_ = name2id("REEL_2-3"); mem<s32>(gc<u8>(0x80318830)) = (u32)(id_ >> 32); v16 = (u32)id_; }
    mem<s32>(gc<u8>(0x80318834)) = P(v16);
    { u64 id_ = name2id("REEL_3-1"); mem<s32>(gc<u8>(0x80318838)) = (u32)(id_ >> 32); v17 = (u32)id_; }
    mem<s32>(gc<u8>(0x8031883C)) = P(v17);
    { u64 id_ = name2id("REEL_3-2"); mem<s32>(gc<u8>(0x80318840)) = (u32)(id_ >> 32); v18 = (u32)id_; }
    mem<s32>(gc<u8>(0x80318844)) = P(v18);
    { u64 id_ = name2id("REEL_3-3"); v19 = (u32)(id_ >> 32); v20 = (u32)id_; }
    G<u8>(0x805ABDD8) = 1;
    mem<s32>(gc<u8>(0x8031884C)) = P(v20);
    mem<s32>(gc<u8>(0x80318848)) = P(v19);
  }
  v21 = -mem<f32>(&G<s32>(0x804A40A8));
  v22 = -mem<f32>(&G<s32>(0x804A40C8));
  v23 = (f32)ppc_fnmsubs(1000.0f, (f32)v21, G<f32>(0x804A4100));
  v24 = (f32)(G<f32>(0x804A4104) - 145.0f);
  v25 = (f32)ppc_fnmsubs(1000.0f, (f32)v22, G<f32>(0x804A4108));
  v26 = (f32)ppc_fnmsubs(500.0f, (f32)v21, G<f32>(0x804A4100));
  v27 = (f32)(G<f32>(0x804A4104) - 64.0f);
  v28 = (f32)ppc_fnmsubs(500.0f, (f32)v22, G<f32>(0x804A4108));
  atan2__Fff = get_atan2(v21, v22);
  if ( *a1 == 2 )
  {
    if ( a1[1] == 1 )
    {
      v9 = 1;
      v31 = at<u16>(a1, 436) + 18;
      at<u16>(a1, 436) = P(v31);
      v32 = v31;
      v33 = at<u16>(a1, 430);
      if ( v32 >= v33 )
        at<u16>(a1, 436) = P(v33);
      at<u16>(a1, 424) -= at<u16>(a1, 436);
      v34 = at<u16>(a1, 438) + 18;
      at<u16>(a1, 438) = P(v34);
      v35 = v34;
      v36 = at<u16>(a1, 432);
      if ( v35 >= v36 )
        at<u16>(a1, 438) = P(v36);
      at<u16>(a1, 426) -= at<u16>(a1, 438);
      v37 = at<u16>(a1, 440) + 18;
      at<u16>(a1, 440) = P(v37);
      v38 = v37;
      v39 = at<u16>(a1, 434);
      if ( v38 >= v39 )
        at<u16>(a1, 440) = P(v39);
      at<u16>(a1, 428) -= at<u16>(a1, 440);
    }
    else if ( !a1[1] )
    {
      v8 = 1;
      v10 = 0;
      at<f32>(a1, 464) = at<f32>(a1, 464) + 0.026666667f;
      v30 = at<u32>(a1, 12) + 1;
      at<u32>(a1, 12) = P(v30);
      if ( v30 >= 30 )
        ++a1[1];
    }
  }
  else
  {
    v9 = 1;
    at<u16>(a1, 424) -= at<u16>(a1, 430);
    at<u16>(a1, 426) -= at<u16>(a1, 432);
    at<u16>(a1, 428) -= at<u16>(a1, 434);
  }
  v40 = at<s16>(a1, 448);
  if ( v40 < 3 )
  {
    v41 = P(&a1[2 * v40]);
    v42 = at<s16>(v41, 442);
    if ( v42 != -1 )
    {
      if ( (u16)v42 )
      {
        if ( at<u16>(v41, 424) <= v42 << 12 )
        {
          a1[5] = 1;
          mem<u16>(&a1[2 * at<s16>(a1, 448) + 430]) = 0;
          v44 = P(&a1[2 * at<s16>(a1, 448)]);
          at<u16>(v44, 424) = P(at<u16>(v44, 442) << 12);
          v44 = P(set_loword(v44, at<u16>(a1, 448) + 1));
          at<u16>(a1, 448) = P((u16)v44);
          if ( (s16)v44 > 3 )
            at<u16>(a1, 448) = 3;
        }
      }
      else if ( at<u16>(v41, 424) >= 0xF000u )
      {
        a1[5] = 1;
        mem<u16>(&a1[2 * at<s16>(a1, 448) + 430]) = 0;
        v43 = P(&a1[2 * at<s16>(a1, 448)]);
        at<u16>(v43, 424) = P(at<u16>(v43, 442) << 12);
        v43 = P(set_loword(v43, at<u16>(a1, 448) + 1));
        at<u16>(a1, 448) = P((u16)v43);
        if ( (s16)v43 > 3 )
          at<u16>(a1, 448) = 3;
      }
    }
  }
  if ( at<u16>(a1, 448) == 3 )
  {
    if ( !at<u16>(a1, 472) )
    {
      v45 = (s32)mem<u32>(gc<u8>(0x803187F8) + 4 * (at<s16>(a1, 134)));
      v46 = mem<u32>(v45 + 12 * at<s16>(a1, 444) + 4);
      v47 = mem<u32>(v45 + 12 * at<s16>(a1, 442));
      if ( v47 == v46 && v46 == mem<u32>(v45 + 12 * at<s16>(a1, 446) + 8) )
      {
        at<u16>(a1, 132) = P(v47);
        if ( at<u16>(a1, 132) == 6 )
          at<u16>(a1, 132) = 0;
      }
      else
      {
        at<u16>(a1, 132) = 0;
      }
    }
    at<u16>(a1, 448) = 100;
    v10 = 0;
    at<u32>(a1, 12) = 0;
    ++*a1;
  }
  if ( v8 )
  {
    unit_matrix(P(a1 + 280));
    scale_matrix( at<f32>(a1, 464), (f32)(0.8f * at<f32>(a1, 464)), at<f32>(a1, 464), P(a1 + 280));
    rot_y_matrix(atan2__Fff + 0x8000, P(a1 + 280));
    trans_matrix(v26, v27, v28, P(a1 + 280));
    v48 = name2id("at_p04");
    disp_eob_extra( P(a1 + 280), P((u8*)(at<u32>(a1, 452) + 3864)), v48, 0xFFFFFFFF, 17, 12, P(a1 + 460));
  }
  unit_matrix(P(a1 + 328));
  rot_y_matrix(atan2__Fff + 0x8000, P(a1 + 328));
  trans_matrix(v26, (f32)((f32)v27 - 468.0f), v28, P(a1 + 328));
  v49 = name2id("at_p04_1");
  disp_eob_extra( P(a1 + 328), P((u8*)(at<u32>(a1, 456) + 3864)), v49, 0xFFFFFFFF, 17, 12, P(a1 + 460));
  unit_matrix(P(a1 + 376));
  rot_y_matrix(atan2__Fff + 0x8000, P(a1 + 376));
  trans_matrix(v26, (f32)(468.0f + (f32)v27), v28, P(a1 + 376));
  v50 = name2id("at_p04_1");
  disp_eob_extra( P(a1 + 376), P((u8*)(at<u32>(a1, 456) + 3864)), v50, 0xFFFFFFFF, 17, 12, P(a1 + 460));
  v51 = 0;
  v52 = P(a1);
  v53 = P(a1);
  v54 = 0;
  do
  {
    unit_matrix(P(v52 + 136));
    scale_matrix(0.31f, 0.31f, 0.31f, P(v52 + 136));
    rot_y_matrix(0x8000, P(v52 + 136));
    rot_x_matrix(at<u16>(v53, 424) - 2048, P(v52 + 136));
    rot_y_matrix(atan2__Fff, P(v52 + 136));
    trans_matrix(v23, v24, v25, P(v52 + 136));
    disp_mdl3( P(v52 + 136), mem<u64>(gc<u8>(0x80318808) + 4 * (6 * at<s16>(a1, 134) + v54)), 0xFFFFFFFF, 17, 0, 0, -2);
    ++v51;
    v53 += 2;
    v54 += 2;
    v52 += 48;
  }
  while ( v51 < 3 );
  if ( v9 )
  {
    disp_sprite(110, 110, 365, 0xFFFFFFFF, 18, 4, nullptr);
    disp_sprite(8, 106, 366, 0xFFFFFFFF, 18, 4, nullptr);
    disp_sprite(494, 106, 367, 0xFFFFFFFF, 18, 4, nullptr);
    disp_sprite(0, 24, 230, 0xFFFFFFFF, 18, 5, nullptr);
    v56 = name2id("battle");
    disp_mes(32, 28, v56, 160, 0, 255, 4);
  }
  if ( v10 )
  {
    v57 = at<s16>(a1, 448);
    if ( v57 < 3 )
      disp_sprite( 100 * v57 + 204, 64, mem<u16>((char*)(gc<u8>(0x805AB838)) + (((u32)((3435973837u * (u64)(mem<s32>(gc<u8>(0x804A2060) + 4 * (0)) % 0x14u)) >> 32) >> 1) & 0x7FFFFFFE)), 0xFFFFFFFF, 17, 3, nullptr);
  }
  return result;
}

// 800E001C pl04_act_trg__FP7task_st
void pl04_act_trg(task_st* t) {
    u8* v4 = nullptr;
    s32 v5 = 0;
    f32* v6 = nullptr;
    f64 v7 = 0;
    u8* v8 = nullptr;
    s32 v10 = 0;
    f64 v11 = 0;
    u32 v12 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    f64 v16 = 0;
    f64 v17 = 0;
    f64 v18 = 0;
    s16 v19 = 0;
    u64 v20 = 0;
    u64 v21 = 0;
    s32 v22 = 0;
    u8* v23 = nullptr;
    u32 v24 = 0;
    s32 v25 = 0;
    s32 v26 = 0;
    u32 v27 = 0;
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
    u32* v47 = nullptr;
    u32* v48 = nullptr;
    f64 v52 = 0;
    f64 v53 = 0;
    f64 v54 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v4 = P(a1 + 24);
  v5 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(a1 + 140);
  v6 = P((f32*)(G<s32>(0x805ABDF8) + 43896 * mem<u32>(G<s32>(0x805ABDF8) + 614716)));
  switch ( mem<u8>(a1 + 24) )
  {
    case 0u:
      mem<u32>(G<s32>(0x805ABDF8) + 616944) = 0;
      v7 = 0.2f;
      v8 = P(a1 + 24);
      v10 = 0;
      v11 = 360.0;
      mem<u32>(G<s32>(0x805ABDF8) + 616948) = 115;
      mem<u32>(G<s32>(0x805ABDF8) + 616952) = P(mem<s16>(v5 + 12));
      mem<u32>(G<s32>(0x805ABDF8) + 614720) = 0;
      mem<u16>(a1 + 472) = 0;
      mem<f32>(a1 + 488) = v7;
      mem<u16>(a1 + 492) = 0;
      mem<u16>(a1 + 494) = 0;
      mem<u8>(a1 + 484) = 1;
      mem<u8>(a1 + 485) = 0;
      mem<u8>(a1 + 486) = 0;
      mem<u8>(a1 + 487) = 255;
      mem<u16>(a1 + 496) = 0;
      mem<u8>(a1 + 29) = 1;
      do
      {
        v12 = game_rand();
        ++v10;
        v52 = (1441792 * (rol32((v12 << 28) - (v12 >> 31), 4) + (v12 >> 31))) ^ 0x80000000;
        at<u16>(v8, 424) = P((s32)(((f64)(s32)(((u32)(s64)(v52)) ^ 0x80000000)) / v11));
        at<u16>(v8, 442) = -1;
        v8 += 2;
      }
      while ( v10 < 3 );
      v14 = 360.0f;
      v15 = 65536.0f;
      v16 = 360.0;
      v17 = 100.0f;
      v18 = 140.0f;
      at<u16>(v4, 430) = P((s32)((f32)(65536.0f * (f32)(360.0f / (f32)(120.0f + (f32)((f64)(s32)(mem<u32>(v5 + 42824)))))) / 360.0));
      v53 = mem<u32>(v5 + 42824) ^ 0x80000000;
      at<u16>(v4, 432) = P((s32)((f32)((f32)v15 * (f32)((f32)v14 / (f32)((f32)v17 + (f32)((f64)(s32)(((u32)(s64)(v53)) ^ 0x80000000))))) / v16));
      v54 = mem<u32>(v5 + 42824) ^ 0x80000000;
      at<u16>(v4, 434) = P((s32)((f32)((f32)v15 * (f32)((f32)v14 / (f32)((f32)v18 + (f32)((f64)(s32)(((u32)(s64)(v54)) ^ 0x80000000))))) / v16));
      trigger_time_reels(P(v4 + 430));  // port: action_trigger_time
      v19 = mem<u16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (1157) + 2 * (mem<s16>(v5 + 2)));
      if ( (v19 & 4) != 0 )
        at<u16>(v4, 134) = 2;
      else
        at<u16>(v4, 134) = P((v19 & 2) != 0);
      v20 = name2id("at_p04");
      at<u32>(v4, 452) = P(alloc_chr_info(v20));
      v21 = name2id("at_p04_1");
      at<u32>(v4, 456) = P(alloc_chr_info(v21));
      mem<u16>(at<u32>(v4, 452) + 8) = 0;
      mem<u16>(at<u32>(v4, 452) + 12) = 0;
      mem<u16>(at<u32>(v4, 452) + 14) = 0;
      set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v4) + 452)));
      mem<u16>(at<u32>(v4, 456) + 8) = 0;
      mem<u16>(at<u32>(v4, 456) + 12) = 0;
      mem<u16>(at<u32>(v4, 456) + 14) = 0;
      set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v4) + 456)));
      b_seq_init(P(v4 + 16), P((gc<u8>(0x80333F54))), 1);
      a1 = P((u32)*v4);
      *v4 = (u8)a1 + 1;
      break;
    case 1u:
      ++mem<u32>(a1 + 132);
      while ( 1 )
      {
        a1 = P((u32)b_seq(P(v4 + 16), P(t), mem<s16>(v5 + 12)));
        if ( !a1 )
          break;
        if ( mem<u16>(a1 + 2) == 71 )
        {
          if ( mem<u16>(a1 + 4) == 1 )
          {
            at<u32>(v4, 12) = 0;
            ++*v4;
          }
          else if ( !mem<u16>(a1 + 4) )
          {
            at<u32>(v4, 128) = 0;
            make_at_line(mem<s16>(v5 + 2), P((s32*)v4 + 32));
          }
        }
      }
      break;
    case 2u:
      ++mem<u32>(a1 + 132);
      while ( 1 )
      {
        v22 = b_seq(P(v4 + 16), P(t), mem<s16>(v5 + 12));
        if ( !v22 )
          break;
        if ( mem<u16>(v22 + 2) == 71 && mem<u16>(v22 + 4) == 2 )
          ++*v4;
      }
      goto LABEL_23;
    case 3u:
      if ( (g_pad[0].trig & 0x100) != 0 && mem<u8>(a1 + 29) )
      {
        Se_On(0, 365, 0);
        Se_On(0, 559, 0);
        v23 = P(&v4[2 * at<s16>(v4, 448)]);
        v24 = (at<u16>(v23, 424) >> 12) + 16;
        at<u16>(v23, 442) = P(rol32((v24 << 28) - (v24 >> 31), 4) + (v24 >> 31));
        v4[5] = 0;
      }
      goto LABEL_23;
    case 4u:
      v25 = mem<s16>(a1 + 494);
      if ( v25 == 1 )
      {
        if ( !arc_sync(0) )
        {
          ++at<u16>(v4, 470);
          btl_out_memory_info(P(mem<u32>(G<s32>(0x805ABDF8) + 614676) + at<s16>(v4, 468) + 1));
        }
      }
      else if ( v25 >= 1 )
      {
        if ( v25 < 3 )
        {
          v26 = mem<u32>(a1 + 36) + 1;
          mem<u32>(a1 + 36) = P(v26);
          if ( v26 >= 60 )
          {
            mem<u32>(v5 + 42764) = P(g_arcBase[mem<u32>(G<s32>(0x805ABDF8) + 614676) + 1 + mem<s16>(a1 + 492)]);
            v27 = mem<s16>(a1 + 156);
            if ( v27 == 5 )
            {
              v28 = 131688;
              mem<u32>(G<s32>(0x805ABDF8) + 614720) = 0;
              v29 = 3;
              v30 = 2;
              do
              {
                v31 = G<s32>(0x805ABDF8);
                if ( (mem<u16>(G<s32>(0x805ABDF8) + v28) & 0x10) == 0 && mem<u16>(G<s32>(0x805ABDF8) + v28) )
                {
                  v32 = mem<u32>(G<s32>(0x805ABDF8) + 614720);
                  mem<u32>(G<s32>(0x805ABDF8) + 614720) = P(v32 + 1);
                  mem<u32>(v31 + 4 * v32 + 614724) = P(v29);
                }
                v33 = G<s32>(0x805ABDF8);
                v34 = v28 + 43896;
                v35 = v29 + 1;
                if ( (mem<u16>(G<s32>(0x805ABDF8) + v34) & 0x10) == 0 && mem<u16>(G<s32>(0x805ABDF8) + v34) )
                {
                  v36 = mem<u32>(G<s32>(0x805ABDF8) + 614720);
                  mem<u32>(G<s32>(0x805ABDF8) + 614720) = P(v36 + 1);
                  mem<u32>(v33 + 4 * v36 + 614724) = P(v35);
                }
                v29 = v35 + 1;
                v28 = v34 + 43896;
                --v30;
              }
              while ( v30 );
            }
            else if ( v27 <= 4 )
            {
              mem<u32>(G<s32>(0x805ABDF8) + 614720) = 1;
              mem<u32>(G<s32>(0x805ABDF8) + 614724) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716));
              mem<u32>(v5 + 144) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716));
              mem<f32>(v5 + 132) = mem<f32>(v6 + (18)) + (f32)(mem<f32>(v6 + (51)) + mem<f32>(v5 + 204));
              mem<f32>(v5 + 136) = mem<f32>(v5 + 76);
              mem<f32>(v5 + 140) = mem<f32>(v6 + (20));
            }
            v37 = 0;
            mem<u16>(v5 + 6) = 2;
            v38 = 0;
            mem<u16>(v5 + 8) = P(at<u16>(v4, 132) + 145);
            mem<u16>(v5 + 10) = 0;
            at<u32>(v4, 12) = 0;
            while ( v37 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
            {
              ++v37;
              v39 = mem<u32>(G<s32>(0x805ABDF8) + v38 + 614724);
              v38 += 4;
              mem<u16>(G<s32>(0x805ABDF8) + 2 * v39 + 1921614) = 1;
            }
            ++*v4;
          }
        }
      }
      else if ( v25 >= 0 )
      {
        mem<u16>(a1 + 492) = P(btl_make_skill_file( 0, mem<s16>(a1 + 156) + 145, -1, P(mem<u32>(G<s32>(0x805ABDF8) + 614676) + 1)));
        if ( at<u16>(v4, 468) )
        {
          load_arc(0);
          ++at<u16>(v4, 470);
        }
        else
        {
          at<u16>(v4, 470) += 2;
        }
      }
LABEL_23:
      a1 = P((u32)pl04_act_trg_disp(P(v4)));
      break;
    case 5u:
      v40 = 0;
      v41 = 0;
      while ( v40 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
      {
        v42 = mem<u32>(G<s32>(0x805ABDF8) + v41 + 614724);
        if ( v42 >= 3 && b_get_judgment_cnt2(v42) )
          mem<u32>(G<s32>(0x805ABDF8) + 1921708) = 1;
        v41 += 4;
        ++v40;
      }
      v43 = 0;
      v44 = 0;
      while ( v43 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
      {
        v45 = mem<u32>(G<s32>(0x805ABDF8) + v44 + 614724);
        if ( v45 >= 3 )
        {
          if ( mem<u32>(G<s32>(0x805ABDF8) + 1921708) )
          {
            if ( !b_get_judgment_cnt2(v45) )
            {
              v46 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(G<s32>(0x805ABDF8) + v44 + 614724);
              if ( !mem<u32>(v46 + 336) && mem<u16>(v46 + 6) != 2 )
              {
                mem<u16>(v46 + 6) = 2;
                mem<u16>(v46 + 238) |= 0x40u;
                mem<u16>(G<s32>(0x805ABDF8) + 2 * mem<s16>(v46 + 12) + 1921614) = 0;
              }
            }
          }
        }
        v44 += 4;
        ++v43;
      }
      a1 = P((u32)(v5 + 0x10000));
      at<u32>(v4, 128) = 1;
      if ( !mem<u32>(v5 + 42796) )
      {
        ++at<u32>(v4, 108);
        while ( 1 )
        {
          a1 = P((u32)b_seq(P(v4 + 16), P(t), mem<s16>(v5 + 12)));
          if ( !a1 )
            break;
          if ( mem<u16>(a1 + 2) == 49 )
            ++*v4;
        }
      }
      break;
    case 6u:
      mem<u32>(G<s32>(0x805ABDF8) + 616944) = 0;
      mem<u32>(G<s32>(0x805ABDF8) + 616948) = 115;
      mem<u32>(G<s32>(0x805ABDF8) + 616952) = P(mem<s16>(v5 + 12));
      mem<u32>(v5 + 42824) = 0;
      v47 = P(mem<u32>(a1 + 476));
      mem<u32>(v47 + (1)) = 0;
      mem<u32>(v47) = 0;
      v48 = P(mem<u32>(a1 + 480));
      mem<u32>(v48 + (1)) = 0;
      mem<u32>(v48) = 0;
      mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
      kill_task(P(a1));
      break;
    default:
      break;
  }
  return;
}

// 800E0904 pl03_disp_meter__FP13PL03_ACT_WORKi
s32 pl03_disp_meter(u8* a1, s32 a2) {
    s32 v2 = 0;
    u8* v3 = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;
    f64 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s16 v9 = 0;
    s32 v10 = 0;
    u8* v11 = nullptr;
    s16 v12 = 0;
    s32 v13 = 0;
    u8* v14 = nullptr;
    u8* v15 = nullptr;
    u8* v16 = nullptr;
    u8* v17 = nullptr;
    u8* v18 = nullptr;
    u8* v19 = nullptr;
    u8* v20 = nullptr;
    s32 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    u8* v24 = nullptr;
    s32 v25 = 0;
    s32 v26 = 0;
    u8* v27 = nullptr;
    f64 v29 = 0;
    f64 v30 = 0;

  v2 = 4 * a2;
  v3 = P(&a1[4 * a2]);
  v4 = at<u32>(v3, 172);
  v5 = at<u32>(v3, 188);
  if ( v4 == v5 )
  {
    v7 = at<u32>(v3, 156);
    v8 = mem<u32>(mem<u32>(gc<u8>(0x80318500) + 4 * (a2)) + 4 * (2 * v4));
    if ( v7 <= v8 )
      v6 = (f32)(1.0f - (f32)((f32)((f64)(s32)(v7)) / (f32)((f64)(s32)(v8))));
    else
      v6 = 0.0f;
  }
  else
  {
    v6 = 0.0f;
    if ( at<u32>(v3, 268) == mem<s16>(&a1[8 * a2 + 206]) )
      at<u32>(v3, 188) = P(v5 + 1);
  }
  v9 = 115 * a2;
  v10 = 8 * a2;
  v11 = P(&a1[v10]);
  v12 = v9 + 123;
  at<u16>(v11, 204) = P(v9 + 123);
  v9 += 271;
  at<u16>(v11, 208) = P(v9);
  at<u16>(v11, 210) = 245;
  at<u16>(v11, 238) = 41;
  at<u16>(v11, 236) = P(v12);
  at<u16>(v11, 240) = P(v9);
  v13 = at<u32>(v3, 188);
  if ( v13 == 2 )
  {
    v16 = P(&a1[v2]);
    at<u32>(v16, 268) = P((s32)(f32)ppc_fmadds(52.0f, (f32)v6, 89.0f));
    at<u32>(v16, 284) = 89;
  }
  else if ( v13 >= 2 )
  {
    if ( v13 == 4 )
    {
      v18 = P(&a1[v2]);
      at<u32>(v18, 268) = 41;
      at<u32>(v18, 284) = 41;
    }
    else if ( v13 < 4 )
    {
      v17 = P(&a1[v2]);
      at<u32>(v17, 268) = P((s32)(f32)ppc_fmadds(48.0f, (f32)v6, 41.0f));
      at<u32>(v17, 284) = 41;
    }
  }
  else if ( v13 )
  {
    if ( v13 >= 0 )
    {
      v15 = P(&a1[v2]);
      at<u32>(v15, 268) = P((s32)(f32)ppc_fmadds(48.0f, (f32)v6, 141.0f));
      at<u32>(v15, 284) = 141;
    }
  }
  else
  {
    v14 = P(&a1[v2]);
    at<u32>(v14, 268) = P((s32)(f32)ppc_fmadds(56.0f, (f32)v6, 189.0f));
    at<u32>(v14, 284) = 189;
  }
  v19 = P(&a1[v2]);
  v20 = P(&a1[v10]);
  v21 = mem<u32>(&a1[v2 + 268]);
  v22 = mem<s16>(&a1[v10 + 206]);
  if ( v21 >= v22 )
  {
    at<u16>(v20, 206) = P(v21);
  }
  else
  {
    v30 = (v21 - v22) ^ 0x80000000;
    v29 = v22 ^ 0x80000000;
    at<u16>(v20, 206) = P((s32)(f32)ppc_fmadds(0.4f, (f32)((f64)(s32)(((u32)(s64)(v30)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v29)) ^ 0x80000000))));
    v23 = at<u32>(v19, 268) - at<s16>(v20, 206);
    if ( (s32)(at<s16>(v20, 206) - at<u32>(v19, 268)) >= 0 )
      v23 = at<s16>(v20, 206) - at<u32>(v19, 268);
    if ( v23 <= 5 )
    {
      a1[5] = 0;
      at<u16>(v20, 206) = P(at<u32>(v19, 268));
    }
  }
  v24 = P(&a1[v10]);
  v25 = mem<u32>(&a1[v2 + 284]);
  v26 = mem<s16>(&a1[v10 + 242]);
  if ( v25 >= v26 )
    at<u16>(v24, 242) = P(v25);
  else
    at<u16>(v24, 242) = P(v26 - 4);
  v27 = P(&a1[v10]);
  disp_sprite(v12, 41, 359, 0xFFFFFFFF, 18, 5, P(&a1[v10 + 204]));
  disp_sprite(v12, 41, 360, 0xFFFFFFFF, 17, 5, P(v27 + 236));
  { disp_sprite(v12, 41, 360, 0xFFFFFF80, 18, 5, nullptr); return 0; }
}

// 800E0C18 pl03_act_trg_disp__FP13PL03_ACT_WORK
s32 pl03_act_trg_disp(u8* a1) {
    s32 v2 = 0;
    f64 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 result = 0;
    u8* v8 = nullptr;
    u32* v9 = nullptr;
    s32 v10 = 0;
    s16 v11 = 0;
    s16 v12 = 0;
    s16 v13 = 0;
    s16 v14 = 0;
    s16 v15 = 0;
    s32 v16 = 0;

  disp_sprite(160, 284, 352, 0xFFFFFFFF, 18, 5, nullptr);
  disp_sprite(324, 278, 357, 0xFFFFFFFF, 18, 4, nullptr);
  v2 = at<u32>(a1, 8);
  if ( v2 >= 0 )
  {
    v3 = (f32)((f32)((f64)(s32)(v2)) / (f32)((f64)(s32)(at<u32>(a1, 148))));
  }
  else
  {
    v3 = 0.0f;
    at<u32>(a1, 8) = 0;
  }
  disp_panel( 344, 302, (s32)(f32)ppc_fmadds(212.0f, (f32)v3, 344.0f), 318, 0xFF0000FF, 18, 5);
  disp_panel(344, 302, 556, 318, 0xFFu, 17, 5);
  if ( at<s32>(a1, 152) >= 0 )
  {
    v4 = at<u32>(a1, 128);
    disp_sprite(200, 19, v4 / 100 + 330, 0xFFFFFFFF, 18, 3, nullptr);
    disp_sprite(216, 19, 340, 0xFFFFFFFF, 18, 3, nullptr);
    disp_sprite(232, 19, v4 % 100 / 10 + 330, 0xFFFFFFFF, 18, 3, nullptr);
    disp_sprite(248, 19, v4 % 10 + 330, 0xFFFFFFFF, 18, 3, nullptr);
  }
  if ( at<s32>(a1, 152) >= 1 )
  {
    if ( at<s32>(a1, 132) >= 1 )
      disp_sprite(283, 19, 344, 0xFFFFFFFF, 17, 3, nullptr);
    if ( at<s32>(a1, 132) >= 2 )
      disp_sprite(307, 19, 345, 0xFFFFFFFF, 17, 3, nullptr);
    if ( at<s32>(a1, 132) >= 3 )
      disp_sprite(331, 19, 346, 0xFFFFFFFF, 17, 3, nullptr);
    if ( at<s32>(a1, 132) >= 4 )
      disp_sprite(355, 19, 347, 0xFFFFFFFF, 17, 3, nullptr);
  }
  if ( at<s32>(a1, 152) >= 2 )
  {
    v5 = at<u32>(a1, 136);
    if ( v5 >= 10 )
      disp_sprite(422, 19, v5 / 10 + 330, 0xFFFFFFFF, 18, 3, nullptr);
    disp_sprite(438, 19, at<u32>(a1, 136) % 10 + 330, 0xFFFFFFFF, 18, 3, nullptr);
  }
  if ( at<s32>(a1, 152) >= 3 )
  {
    v6 = at<u32>(a1, 140);
    if ( v6 >= 10 )
      disp_sprite(517, 19, v6 / 10 + 330, 0xFFFFFFFF, 18, 3, nullptr);
    disp_sprite(533, 19, at<u32>(a1, 140) % 10 + 330, 0xFFFFFFFF, 18, 3, nullptr);
  }
  result = (s32)(gc<u8>(0x80320000));
  v8 = P(a1);
  v9 = P((u32*)(gc<u8>(0x803185A8)));
  v10 = 0;
  v11 = 183;
  v12 = 152;
  v13 = 127;
  v14 = 99;
  v15 = 80;
  while ( v10 <= (s32)(at<u32>(a1, 152)) )
  {
    pl03_disp_meter(P(a1), v10);
    v16 = at<u32>(v8, 172);
    if ( v16 < 4 )
    {
      if ( v16 < 3 )
      {
        if ( v16 < 2 )
        {
          if ( v16 >= 1 )
            disp_sprite(v14, 200, 353, 0xFFFFFFFF, 18, v10, nullptr);
        }
        else
        {
          disp_sprite(v13, 149, 354, 0xFFFFFFFF, 18, v10, nullptr);
        }
      }
      else
      {
        disp_sprite(v12, 99, 355, 0xFFFFFFFF, 18, v10, nullptr);
      }
    }
    else
    {
      disp_sprite(v11, 50, 356, 0xFFFFFFFF, 18, v10, nullptr);
    }
    disp_sprite2(v15, 17, P(mem<u32>(v9)), 0xFFFFFFFF, 18, 4);
    v8 += 4;
    v11 += 115;
    v12 += 115;
    v13 += 115;
    v14 += 115;
    ++v9;
    v15 += 115;
    ++v10;
  }
  return result;
}

// 800E1140 pl03_act_trg__FP7task_st
void pl03_act_trg(task_st* t) {
    u8* v2 = nullptr;
    s32 v3 = 0;
    s32 result = 0;
    s32 v5 = 0;
    s16 v6 = 0;
    s32 v7 = 0;
    u8* v8 = nullptr;
    u32* v9 = nullptr;
    s32 i = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    u8* v15 = nullptr;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s16 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;
    u16* v22 = nullptr;
    s32 v23 = 0;
    s32 v24 = 0;
    s32 v25 = 0;
    s32 v26 = 0;
    s32 v27 = 0;
    s32 j = 0;
    s32 v29 = 0;
    s32 v30 = 0;

  v2 = P(&t->at<u8>(24));
  v3 = t->at<u8>(24);
  result = 43896 * t->at<u32>(140);
  v5 = G<s32>(0x805ABDF8) + result;
  switch ( v3 )
  {
    case 0u:
      mem<u32>(G<s32>(0x805ABDF8) + 616944) = 0;
      mem<u32>(G<s32>(0x805ABDF8) + 616948) = 114;
      mem<u32>(G<s32>(0x805ABDF8) + 616952) = P(mem<s16>(v5 + 12));
      mem<u32>(G<s32>(0x805ABDF8) + 614720) = 1;
      mem<u32>(G<s32>(0x805ABDF8) + 614724) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716));
      mem<u32>(v5 + 144) = P(mem<u32>(G<s32>(0x805ABDF8) + 614724));
      v2[1] = 0;
      at<u32>(v2, 148) = P(6 * mem<u32>(v5 + 42824));
      at<u32>(v2, 8) = P(at<u32>(v2, 148));
      at<u32>(v2, 12) = 0;
      at<u32>(v2, 128) = 100;
      at<u32>(v2, 132) = 0;
      at<u32>(v2, 136) = 0;
      at<u32>(v2, 140) = 1;
      at<u32>(v2, 156) = 0;
      at<u32>(v2, 172) = 0;
      at<u32>(v2, 188) = 0;
      at<u16>(v2, 206) = 0;
      at<u16>(v2, 242) = 250;
      at<u32>(v2, 160) = 0;
      at<u32>(v2, 176) = 0;
      at<u32>(v2, 192) = 0;
      at<u16>(v2, 214) = 0;
      at<u16>(v2, 250) = 250;
      at<u32>(v2, 164) = 0;
      at<u32>(v2, 180) = 0;
      at<u32>(v2, 196) = 0;
      at<u16>(v2, 222) = 0;
      at<u16>(v2, 258) = 250;
      at<u32>(v2, 168) = 0;
      at<u32>(v2, 184) = 0;
      at<u32>(v2, 200) = 0;
      at<u16>(v2, 230) = 0;
      at<u16>(v2, 266) = 250;
      v6 = mem<u16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (1157) + 2 * (mem<s16>(v5 + 2)));
      if ( (v6 & 8) != 0 )
      {
        at<u32>(v2, 152) = 3;
      }
      else if ( (v6 & 4) != 0 )
      {
        at<u32>(v2, 152) = 2;
      }
      else
      {
        at<u32>(v2, 152) = P((v6 & 2) != 0);
      }
      b_seq_init(P(v2 + 16), P((gc<u8>(0x80333584))), 1);
      result = *v2;
      *v2 = result + 1;
      return;
    case 1u:
      ++at<u32>(v2, 108);
      while ( 1 )
      {
        result = b_seq(P(v2 + 16), P(t), mem<s16>(v5 + 12));
        if ( !result )
          break;
        if ( mem<u16>(result + 2) == 71 )
        {
          v7 = mem<s16>(result + 4);
          if ( v7 == 1 )
          {
            v2[2] = 0;
          }
          else if ( v7 >= 1 )
          {
            if ( v7 < 3 )
            {
              at<u32>(v2, 12) = 0;
              v2[4] = 0;
              ++*v2;
            }
          }
          else if ( v7 >= 0 )
          {
            at<u32>(v2, 144) = 0;
            make_at_line(mem<s16>(v5 + 2), P((s32*)v2 + 36));
          }
        }
      }
      return;
    case 2u:
      if ( v2[4] == 4 )
      {
        v2[1] = 0;
        ++*v2;
      }
      pl03_act_trg_disp(P(v2));
      disp_at_ready_go(P((s32*)v2 + 3), P((char*)v2 + 4), P(t));
      result = at<u32>(v2, 12);
      at<u32>(v2, 12) = P(result + 1);
      return;
    case 3u:
      if ( (g_pad[0].trig & 0x100) != 0 )
      {
        ++at<u32>(v2, 156);
      }
      else if ( (g_pad[0].trig & 0x200) != 0 )
      {
        ++at<u32>(v2, 160);
      }
      else if ( (g_pad[0].trig & 0x800) != 0 && at<s32>(v2, 152) >= 2 )
      {
        ++at<u32>(v2, 164);
      }
      else if ( (g_pad[0].trig & 0x400) != 0 && at<s32>(v2, 152) >= 3 )
      {
        ++at<u32>(v2, 168);
      }
      v8 = P(v2);
      v9 = P((gc<u8>(0x80318500)));
      for ( i = 0; ; ++i )
      {
        v12 = at<u32>(v2, 152);
        if ( i > v12 )
          break;
        v11 = at<u32>(v8, 172);
        if ( at<u32>(v8, 156) >= mem<u32>(mem<u32>(v9) + 8 * v11) )
        {
          at<u32>(v8, 172) = P(v11 + 1);
          if ( v11 + 1 <= 4 )
          {
            at<u32>(v8, 156) = 0;
            if ( i == 2 )
            {
              Se_On(0, 559, 0);
            }
            else if ( i >= 2 )
            {
              if ( i < 4 )
                Se_On(0, 560, 0);
            }
            else if ( i )
            {
              if ( i >= 0 )
                Se_On(0, 558, 0);
            }
            else
            {
              Se_On(0, 364, 0);
            }
          }
          else
          {
            at<u32>(v8, 172) = 4;
          }
          at<u32>(v8, 128) = P(mem<u32>(mem<u32>(v9) + 8 * at<u32>(v8, 172) - 4));
        }
        ++v9;
        v8 += 4;
      }
      if ( at<u32>(v2, 172) + at<u32>(v2, 176) + at<u32>(v2, 180) + at<u32>(v2, 184) == 4 * (v12 + 1) )
      {
        at<u32>(v2, 12) = 0;
        ++*v2;
      }
      else
      {
        v13 = at<u32>(v2, 8) + trigger_time_hold(false, 0);  // port: action_trigger_time
        at<u32>(v2, 8) = P(v13 - 1);
        if ( v13 - 1 <= 0 )
        {
          at<u32>(v2, 12) = 0;
          ++*v2;
        }
      }
      { pl03_act_trg_disp(P(v2)); return; }
    case 4u:
      pl03_act_trg_disp(P(v2));
      v14 = at<u32>(v2, 152);
      v15 = P(v2);
      v16 = v14 + 1;
      if ( v14 < 0 )
      {
LABEL_60:
        result = at<u32>(v2, 12);
        at<u32>(v2, 12) = P(result + 1);
        if ( result + 1 >= 30 )
        {
          ++at<u32>(v2, 108);
          while ( 1 )
          {
            result = b_seq(P(v2 + 16), P(t), mem<s16>(v5 + 12));
            if ( !result )
              break;
            if ( mem<u16>(result + 2) == 49 )
            {
              mem<u16>(G<s32>(0x805ABDF8) + 2 * mem<u32>(v5 + 144) + 1921614) = 1;
              b_stream_start(268);
              at<u32>(v2, 12) = 0;
              at<u32>(v2, 144) = 1;
              v17 = at<u32>(v2, 172) + at<u32>(v2, 176) + at<u32>(v2, 180) + at<u32>(v2, 184);
              if ( v17 < 12 )
              {
                if ( v17 < 9 )
                {
                  if ( v17 < 6 )
                  {
                    if ( v17 < 3 )
                    {
                      b_seq_init(P(v2 + 16), P((gc<u8>(0x80333744))), 1);
                      at<u32>(v2, 300) = 0;
                    }
                    else
                    {
                      b_seq_init(P(v2 + 16), P((gc<u8>(0x80333894))), 1);
                      at<u32>(v2, 300) = 1;
                    }
                  }
                  else
                  {
                    b_seq_init(P(v2 + 16), P((gc<u8>(0x803339D4))), 1);
                    at<u32>(v2, 300) = 2;
                  }
                }
                else
                {
                  b_seq_init(P(v2 + 16), P((gc<u8>(0x80333B24))), 1);
                  at<u32>(v2, 300) = 3;
                }
              }
              else
              {
                b_seq_init(P(v2 + 16), P((gc<u8>(0x80333C64))), 1);
                at<u32>(v2, 300) = 4;
              }
              ++*v2;
            }
          }
        }
      }
      else
      {
        while ( 1 )
        {
          result = at<u32>(v15, 172);
          if ( result != at<u32>(v15, 188) )
            break;
          v15 += 4;
          if ( !--v16 )
            goto LABEL_60;
        }
      }
      return;
    case 5u:
      ++at<u32>(v2, 108);
      break;
    case 6u:
      result = v5 + 0x10000;
      if ( !mem<u32>(v5 + 42796) )
      {
        ++at<u32>(v2, 108);
        while ( 1 )
        {
          result = b_seq(P(v2 + 16), P(t), mem<s16>(v5 + 12));
          if ( !result )
            break;
          if ( mem<u16>(result + 2) == 49 )
          {
            mem<u32>(G<s32>(0x805ABDF8) + 616944) = 0;
            mem<u32>(G<s32>(0x805ABDF8) + 616948) = 114;
            mem<u32>(G<s32>(0x805ABDF8) + 616952) = P(mem<s16>(v5 + 12));
            mem<u32>(v5 + 42824) = 0;
            mem<u32>(t->at<u32>(12) + 16) = 1;
            kill_task(P(t));
          }
        }
      }
      return;
    default:
      return;
  }
  while ( 1 )
  {
    v23 = b_seq(P(v2 + 16), P(t), mem<s16>(v5 + 12));
    if ( !v23 )
      break;
    v18 = mem<s16>(v23 + 2);
    if ( v18 == 71 )
    {
      if ( mem<u16>(v23 + 4) == 1 )
      {
        mem<s32>(gc<u8>(0x80336924)) = P(at<u32>(v2, 128));
        mem<s16>(gc<u8>(0x8033A12E)) = P(at<u32>(v2, 136));
        v19 = mem<s16>(gc<u8>(0x80336938)) & 0xFF27;
        mem<s16>(gc<u8>(0x80336942)) = P(at<u32>(v2, 140));
        mem<s16>(gc<u8>(0x8033693C)) &= ~4u;
        mem<s16>(gc<u8>(0x80336938)) &= 0xFF27u;
        v20 = at<u32>(v2, 132);
        if ( v20 == 3 )
          goto LABEL_87;
        if ( v20 < 3 )
        {
          if ( v20 != 1 )
          {
            if ( v20 < 1 )
              goto LABEL_90;
            goto LABEL_88;
          }
          goto LABEL_89;
        }
        if ( v20 < 5 )
        {
          mem<s16>(gc<u8>(0x80336938)) = P(v19 | 8);
LABEL_87:
          mem<s16>(gc<u8>(0x80336938)) |= 0x40u;
LABEL_88:
          mem<s16>(gc<u8>(0x80336938)) |= 0x80u;
LABEL_89:
          mem<s16>(gc<u8>(0x80336938)) |= 0x10u;
          mem<s16>(gc<u8>(0x8033693C)) |= 4u;
        }
LABEL_90:
        v21 = 0;
        v22 = P((gc<u8>(0x80337100)));
        while ( v21 < (s32)(at<u32>(v2, 140)) )
        {
          ++v21;
          mem<u16>(v22 + (6194)) = P(at<u32>(v2, 108) + 2);
          ++v22;
        }
        b_add_judgment_list(mem<s16>(v5 + 12), P(mem<u32>(v5 + 144)), 114, 0, P(v2 + 16), 100);
        if ( mem<s32>(gc<u8>(0x804A3814)) < (s32)(at<u32>(v2, 136)) )
          mem<s32>(gc<u8>(0x804A3814)) = P(at<u32>(v2, 136));
        if ( mem<s32>(gc<u8>(0x804A3814)) >= 150 )
          check_target_data(31);
      }
      else if ( !mem<u16>(v23 + 4) )
      {
        make_efc(314, P(v5 + 156), P(v2 + 300), P(v5 + 42600), 0, 0.0f, 0.0f, 0.0f, 1.0f);
      }
    }
    else if ( v18 == 49 )
    {
      b_seq_init(P(v2 + 16), P((gc<u8>(0x80333DE4))), 1);
      ++*v2;
    }
  }
  v24 = 0;
  v25 = 0;
  while ( v24 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
  {
    v26 = mem<u32>(G<s32>(0x805ABDF8) + v25 + 614724);
    if ( v26 >= 3 && b_get_judgment_cnt2(v26) )
      mem<u32>(G<s32>(0x805ABDF8) + 1921708) = 1;
    v25 += 4;
    ++v24;
  }
  v27 = 0;
  for ( j = 0; ; j += 4 )
  {
    result = G<s32>(0x805ABDF8) + 589824;
    if ( v27 >= (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
      break;
    v29 = mem<u32>(G<s32>(0x805ABDF8) + j + 614724);
    if ( v29 >= 3 )
    {
      if ( mem<u32>(G<s32>(0x805ABDF8) + 1921708) )
      {
        if ( !b_get_judgment_cnt2(v29) )
        {
          v30 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(G<s32>(0x805ABDF8) + j + 614724);
          if ( !mem<u32>(v30 + 336) && mem<u16>(v30 + 6) != 2 )
          {
            mem<u16>(v30 + 6) = 2;
            mem<u16>(v30 + 238) |= 0x40u;
            mem<u16>(G<s32>(0x805ABDF8) + 2 * mem<s16>(v30 + 12) + 1921614) = 0;
          }
        }
      }
    }
    ++v27;
  }
  return;
}

// 800E1AF0 pl02_act_trg_disp__FP7task_st
void pl02_act_trg_disp(task_st* t) {
    u8* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    u8* v6 = nullptr;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    u16* v10 = nullptr;
    s32 v11 = 0;
    u8* v12 = nullptr;
    u8* v13 = nullptr;
    s32 v14 = 0;
    s32 v15 = 0;
    s16 v16 = 0;
    u8* v17 = nullptr;
    u8* v18 = nullptr;
    s32 i = 0;
    s32 v20 = 0;
    s16 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    u8* v25 = nullptr;
    u8* v26 = nullptr;
    s32 v27 = 0;
    s32 v28 = 0;
    s32 v29 = 0;
    s32 v30 = 0;
    s32 v31 = 0;
    s16 v32 = 0;
    s32 v33 = 0;
    char v34 = 0;
    u8* v35 = nullptr;
    s32 v36 = 0;
    s16 v37 = 0;
    u8* v38 = nullptr;
    char v39 = 0;
    s32 v40 = 0;
    s16 v41 = 0;
    u8* v42 = nullptr;
    s32 v43 = 0;
    s32 v44 = 0;
    s16 v45 = 0;
    s32 v46 = 0;
    s32 v47 = 0;
    s32 v48 = 0;
    u64 v49 = 0;
    u64 v50 = 0;
    s32 result = 0;
    u8* v52 = nullptr;
    s16* v53 = nullptr;
    s32 j = 0;
    s16 v55 = 0;
    s32 v56 = 0;
    s32 v57 = 0;
    f64 v58 = 0;
    f64 v59 = 0;

  v2 = P(&t->at<u8>(24));
  v4 = 0;
  v5 = 0;
  v6 = P(&t->at<u8>(192));
  v7 = 0;
  v8 = 0;
  v9 = t->at<u8>(26);
  v3 = 0;
  switch ( v9 )
  {
    case 0u:
      v10 = P(v6 + 64);
      v11 = 4;
      do
      {
        mem<u16>(v10) = -110;
        mem<u16>(v10 + (1)) = 242;
        mem<u16>(v10 + (2)) = 104;
        mem<u16>(v10 + (3)) = 144;
        mem<u16>(v10 + (4)) = 0x4000;
        mem<u16>(v10 + (5)) = 0;
        mem<u16>(v10 + (6)) = 0;
        v12 = P((u8*)make_task(at_sprite, P(t), P(t->at<u32>(20) + 1)) + 24);
        gc_memset(P(v12), 0, 124);
        mem<u32>(v12 + 112) = P(v10);
        mem<u16>(v12 + 122) = 303;
        --v11;
        v10 -= 8;
        mem<u16>(v12 + 116) = 1;
        mem<u16>(v12 + 118) = 18;
        mem<u16>(v12 + 120) = 3;
      }
      while ( v11 >= 0 );
      ++v2[2];
      break;
    case 1u:
      v13 = P(v6);
      v14 = 100;
      v15 = 5;
      do
      {
        v16 = mem<u16>(v13) + 16;
        mem<u16>(v13) = v16;
        if ( v16 >= v14 )
        {
          ++v3;
          mem<u16>(v13) = v14;
          if ( v3 >= 5 )
            ++v2[2];
        }
        v14 += 108;
        v13 += 16;
        --v15;
      }
      while ( v15 );
      break;
    case 2u:
      v17 = P(v2);
      v18 = P(v6);
      for ( i = 0; i < 5; ++i )
      {
        v20 = at<u32>(v17, 148);
        if ( (v20 & 0x80000) != 0 )
        {
          v21 = 311;
        }
        else if ( (v20 & 0x10000) != 0 )
        {
          v21 = 305;
        }
        else if ( (v20 & 0x20000) != 0 )
        {
          v21 = 323;
        }
        else
        {
          v21 = 317;
        }
        if ( (v20 & 1) == 0 )
        {
          if ( (v20 & 2) != 0 )
          {
            ++v21;
          }
          else if ( (v20 & 4) != 0 )
          {
            v21 += 2;
          }
          else if ( (v20 & 8) != 0 )
          {
            v21 += 3;
          }
          else if ( (v20 & 0x10) != 0 )
          {
            v21 += 4;
          }
          else if ( (v20 & 0x20) != 0 )
          {
            v21 += 5;
          }
          else
          {
            --v21;
          }
        }
        v22 = (u16)(at<u16>(v18, 8) + 728);
        at<u16>(v18, 8) += 728;
        if ( v22 >= 0x8000 )
        {
          at<u16>(v18, 12) = P(v21 - 303);
          at<u16>(v18, 8) = 0;
        }
        if ( at<u16>(v18, 8) >= 0x4000u )
        {
          if ( at<u16>(v18, 12) )
          {
            ++v4;
            at<u16>(v18, 8) = 0x4000;
            if ( v4 >= 5 )
            {
              ++v2[2];
              at<u32>(v2, 8) = 0;
              v2[4] = 20;
              pl02_check_card(P(v2));
            }
          }
        }
        v18 += 16;
        v17 += 4;
      }
      break;
    case 3u:
      if ( *v2 == 4 )
        v2[2] = v9 + 1;
      v23 = v2[4];
      if ( v23 )
      {
        v24 = v23 - 1;
        v2[4] = v24;
        if ( !v24 )
          v7 = 1;
      }
      else
      {
        v7 = 1;
      }
      v25 = P(v6);
      v26 = P(v2);
      v27 = 0;
      v28 = 5;
      do
      {
        v29 = 1 << v27;
        if ( (at<s16>(v2, 142) & (1 << v27)) != 0 )
        {
          if ( (at<s16>(v2, 140) & v29) != 0 )
          {
            v30 = (u16)(at<u16>(v25, 8) + 2912);
            at<u16>(v25, 8) += 2912;
            if ( v30 >= 0x8000 )
            {
              at<u16>(v25, 12) = 0;
              at<u16>(v25, 8) = 0;
            }
            if ( at<u16>(v25, 8) >= 0x4000u && !at<u16>(v25, 12) )
            {
              at<u16>(v25, 8) = 0x4000;
              at<u16>(v2, 142) &= ~(u16)v29;
            }
          }
          else
          {
            v31 = at<u32>(v26, 148);
            if ( (v31 & 0x80000) != 0 )
            {
              v32 = 311;
            }
            else if ( (v31 & 0x10000) != 0 )
            {
              v32 = 305;
            }
            else if ( (v31 & 0x20000) != 0 )
            {
              v32 = 323;
            }
            else
            {
              v32 = 317;
            }
            if ( (v31 & 1) == 0 )
            {
              if ( (v31 & 2) != 0 )
              {
                ++v32;
              }
              else if ( (v31 & 4) != 0 )
              {
                v32 += 2;
              }
              else if ( (v31 & 8) != 0 )
              {
                v32 += 3;
              }
              else if ( (v31 & 0x10) != 0 )
              {
                v32 += 4;
              }
              else if ( (v31 & 0x20) != 0 )
              {
                v32 += 5;
              }
              else
              {
                --v32;
              }
            }
            v33 = (u16)(at<u16>(v25, 8) + 2912);
            at<u16>(v25, 8) += 2912;
            if ( v33 >= 0x8000 )
            {
              at<u16>(v25, 12) = P(v32 - 303);
              at<u16>(v25, 8) = 0;
            }
            if ( at<u16>(v25, 8) >= 0x4000u && at<u16>(v25, 12) )
            {
              at<u16>(v25, 8) = 0x4000;
              at<u16>(v2, 142) &= ~(u16)v29;
            }
          }
        }
        v25 += 16;
        v26 += 4;
        ++v27;
        --v28;
      }
      while ( v28 );
      v8 = 1;
      v5 = 1;
      break;
    case 4u:
      v34 = 0;
      v35 = P(v6);
      v36 = 5;
      do
      {
        if ( (at<s16>(v2, 140) & (1 << v34)) != 0 )
        {
          v37 = at<u16>(v35, 2) + 20;
          at<u16>(v35, 2) = P(v37);
          if ( v37 >= 632 )
          {
            at<u16>(v35, 2) = -144;
            ++v3;
            at<u16>(v35, 12) = 0;
          }
        }
        v35 += 16;
        ++v34;
        --v36;
      }
      while ( v36 );
      if ( v3 >= at<s16>(v2, 144) )
        ++v2[2];
      break;
    case 5u:
      v38 = P(v6);
      v39 = 0;
      v40 = 5;
      do
      {
        if ( (at<s16>(v2, 140) & (1 << v39)) != 0 )
        {
          v41 = at<u16>(v38, 2) + 20;
          at<u16>(v38, 2) = P(v41);
          if ( v41 >= 242 )
          {
            at<u16>(v38, 2) = 242;
            ++v3;
            at<u16>(v38, 8) = 0x4000;
          }
        }
        v38 += 16;
        ++v39;
        --v40;
      }
      while ( v40 );
      if ( v3 >= at<s16>(v2, 144) )
        ++v2[2];
      break;
    case 6u:
      v42 = P(v2);
      v43 = 5;
      do
      {
        v44 = at<u32>(v42, 148);
        if ( (v44 & 0x80000) != 0 )
        {
          v45 = 311;
        }
        else if ( (v44 & 0x10000) != 0 )
        {
          v45 = 305;
        }
        else if ( (v44 & 0x20000) != 0 )
        {
          v45 = 323;
        }
        else
        {
          v45 = 317;
        }
        if ( (v44 & 1) == 0 )
        {
          if ( (v44 & 2) != 0 )
          {
            ++v45;
          }
          else if ( (v44 & 4) != 0 )
          {
            v45 += 2;
          }
          else if ( (v44 & 8) != 0 )
          {
            v45 += 3;
          }
          else if ( (v44 & 0x10) != 0 )
          {
            v45 += 4;
          }
          else if ( (v44 & 0x20) != 0 )
          {
            v45 += 5;
          }
          else
          {
            --v45;
          }
        }
        v46 = (u16)(at<u16>(v6, 8) + 728);
        at<u16>(v6, 8) += 728;
        if ( v46 >= 0x8000 )
        {
          at<u16>(v6, 12) = P(v45 - 303);
          at<u16>(v6, 8) = 0;
        }
        if ( at<u16>(v6, 8) >= 0x4000u && at<u16>(v6, 12) )
        {
          ++v4;
          at<u16>(v6, 8) = 0x4000;
        }
        v42 += 4;
        v6 += 16;
        --v43;
      }
      while ( v43 );
      if ( v4 >= 5 )
      {
        ++v2[2];
        at<u32>(v2, 8) = 0;
        v2[4] = 20;
      }
      break;
    case 7u:
      pl02_check_card(P(v2));
      v47 = v2[4];
      if ( v47 )
      {
        v48 = v47 - 1;
        v2[4] = v48;
        v7 = v48 == 0;
      }
      else
      {
        v7 = 1;
      }
      v8 = 1;
      break;
    default:
      break;
  }
  disp_sprite(0, 24, 230, 0xFFFFFFFF, 18, 5, nullptr);
  if ( at<u16>(v2, 144) )
  {
    v50 = name2id("battle");
    disp_mes(32, 28, v50, 114, 0, 255, 4);
  }
  else
  {
    v49 = name2id("battle");
    disp_mes(32, 28, v49, 113, 0, 255, 4);
  }
  disp_sprite(32, 64, 301, 0xFFFFFFFF, 18, 5, nullptr);
  if ( v7 )
    disp_dic(68, 78, 6, at<s16>(v2, 136) + 135, 0, 255, 4);
  if ( v8 )
  {
    v52 = P(v2);
    v53 = P((s16*)(gc<u8>(0x80318438)));
    for ( j = 0; j < 5; ++j )
    {
      if ( at<u32>(v2, 8) == mem<s16>(v53) )
      {
        at<u16>(v52, 258) = 0;
        v58 = ((game_rand() % 360) << 16) ^ 0x80000000;
        at<u16>(v52, 256) = P((s32)(((f64)(s32)(((u32)(s64)(v58)) ^ 0x80000000)) / 360.0));
        at<u16>(v52, 248) = P(mem<s16>(v53 + (1)) + 32);
        at<u16>(v52, 250) = P(mem<s16>(v53 + (2)) + 64);
        at<u16>(v52, 252) = 0;
        at<u16>(v52, 254) = 0;
        at<u16>(v52, 260) = 0;
      }
      if ( !at<u16>(v52, 258) )
      {
        at<u16>(v52, 248) += mem<s16>(v53 + (3));
        at<u16>(v52, 250) += mem<s16>(v53 + (4));
        if ( !(mem<s32>(gc<u8>(0x804A2060) + 4 * (0)) % 5u) )
        {
          v59 = ((game_rand() % 360) << 16) ^ 0x80000000;
          at<u16>(v52, 256) = P((s32)(((f64)(s32)(((u32)(s64)(v59)) ^ 0x80000000)) / 360.0));
        }
        v55 = at<u16>(v52, 252) + mem<s16>(v53 + (6));
        at<u16>(v52, 252) = P(v55);
        v56 = v55;
        v57 = mem<s16>(v53 + (5));
        if ( v56 <= v57 )
        {
          if ( at<s16>(v52, 252) < 0 )
          {
            at<u16>(v52, 252) = 0;
            at<u16>(v52, 258) = 1;
            mem<s16>(v53 + (6)) = P(-mem<s16>(v53 + (6)));
          }
        }
        else
        {
          at<u16>(v52, 252) = P(v57);
          mem<s16>(v53 + (6)) = P(-mem<s16>(v53 + (6)));
        }
        at<u16>(v52, 254) = P(at<u16>(v52, 252));
      }
      v52 += 16;
      v53 += 7;
    }
    result = at<u32>(v2, 8);
    at<u32>(v2, 8) = P(result + 1);
  }
  if ( v5 )
    return disp_sprite( 108 * at<u16>(v2, 138) + 84, 138, mem<u16>((char*)(gc<u8>(0x805AB838)) + (((u32)((3435973837u * (u64)(mem<s32>(gc<u8>(0x804A2060) + 4 * (0)) % 0x14u)) >> 32) >> 1) & 0x7FFFFFFE)), 0xFFFFFFFF, 17, 3, nullptr);
  return;
}

// 800E24D8 pl02_check_card__FP13PL02_ACT_WORK
s32 pl02_check_card(u8* a1) {
    u8* v1 = nullptr;
    s32 v2 = 0;
    s32 v3 = 0;
    s32 i = 0;
    s32 v5 = 0;
    u8* v6 = nullptr;
    s32 v7 = 0;
    u8* v8 = nullptr;
    s32 v9 = 0;
    s32 v10 = 0;
    u8* v11 = nullptr;
    s32 v12 = 0;
    u8* v13 = nullptr;
    s32 v14 = 0;
    u8* v15 = nullptr;
    s32 v16 = 0;
    u8* v17 = nullptr;
    s32 v18 = 0;
    s32 v19 = 0;
    u32 v20 = 0;

  if ( at<u16>(a1, 334) != 1 )
  {
    v1 = P(a1);
    v2 = 0;
    v3 = 0;
    for ( i = 0; i < 3; ++i )
    {
      v5 = i + 1;
      v6 = P(&a1[4 * i + 4]);
      while ( v5 < 4 )
      {
        if ( (at<u32>(v1, 148) & 0x7F) == (at<u32>(v6, 148) & 0x7F) )
        {
          v7 = v5 + 1;
          v8 = P(&a1[4 * v5 + 4]);
          v9 = 5 - (v5 + 1);
          if ( v5 + 1 < 5 )
          {
            while ( (at<u32>(v6, 148) & 0x7F) != (at<u32>(v8, 148) & 0x7F) )
            {
              v8 += 4;
              ++v7;
              if ( !--v9 )
                goto LABEL_9;
            }
            v3 = 3;
          }
        }
LABEL_9:
        v6 += 4;
        ++v5;
      }
      v1 += 4;
    }
    v10 = 0;
    v11 = P(a1);
    do
    {
      v12 = v10 + 1;
      v13 = P(&a1[4 * v10 + 4]);
      while ( v12 < 3 )
      {
        if ( (at<u32>(v11, 148) & 0x7F) == (at<u32>(v13, 148) & 0x7F) )
        {
          v14 = v12 + 1;
          v15 = P(&a1[4 * v12 + 4]);
          while ( v14 < 4 )
          {
            if ( (at<u32>(v13, 148) & 0x7F) == (at<u32>(v15, 148) & 0x7F) )
            {
              v16 = v14 + 1;
              v17 = P(&a1[4 * v14 + 4]);
              v18 = 5 - (v14 + 1);
              if ( v14 + 1 < 5 )
              {
                while ( (at<u32>(v15, 148) & 0x7F) != (at<u32>(v17, 148) & 0x7F) )
                {
                  v17 += 4;
                  ++v16;
                  if ( !--v18 )
                    goto LABEL_21;
                }
                v3 = 7;
              }
            }
LABEL_21:
            v15 += 4;
            ++v14;
          }
        }
        v13 += 4;
        ++v12;
      }
      ++v10;
      v11 += 4;
    }
    while ( v10 < 2 );
    v19 = at<u32>(a1, 148) | at<u32>(a1, 152) | at<u32>(a1, 156) | at<u32>(a1, 160) | at<u32>(a1, 164);
    if ( (v19 & 1) != 0 )
      v2 = 1;
    if ( (v19 & 2) != 0 )
      ++v2;
    if ( (v19 & 4) != 0 )
      ++v2;
    if ( (v19 & 8) != 0 )
      ++v2;
    if ( (v19 & 0x10) != 0 )
      ++v2;
    if ( (v19 & 0x20) != 0 )
      ++v2;
    if ( (v19 & 0x40) != 0 )
      ++v2;
    switch ( v2 )
    {
      case 5:
        v3 = 0;
        break;
      case 4:
        v3 = 1;
        break;
      case 3:
        if ( v3 != 3 )
          v3 = 2;
        break;
      default:
        if ( v2 == 2 && v3 != 7 )
          v3 = 6;
        break;
    }
    if ( !v3 )
    {
      if ( (v19 & 0x1F) == 0x1F || (v19 & 0x3E) == 0x3E || (v19 & 0x7C) == 0x7C )
        v3 = 4;
      v20 = v19 & 0xFFFF0000;
      if ( (v19 & 0xFFFF0000) == 0x10000 || v20 == 0x20000 || v20 == 0x40000 || v20 == 0x80000 )
      {
        if ( v3 == 4 )
        {
          if ( v19 == 65660 )
            v3 = set_loword(v3, 9);
          else
            v3 = set_loword(v3, 8);
        }
        else
        {
          v3 = set_loword(v3, 5);
        }
      }
    }
    at<u16>(a1, 136) = P(v3);
  }
  return (s32)a1;
}

// 800E2800 pl02_sort_card__FP13PL02_ACT_WORK
s32 pl02_sort_card(u8* a1) {
    s32 i = 0;
    u8* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    u8* v8 = nullptr;
    s32 v9 = 0;
    s32 j = 0;
    s32 v11 = 0;
    u8* v12 = nullptr;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;

  for ( i = 1; i < 5; ++i )
  {
    v2 = P(a1);
    v3 = 5 - i;
    if ( 5 - i > 0 )
    {
      do
      {
        v4 = at<u32>(v2, 148);
        if ( (u16)v4 > (s32)(u16)at<u32>(v2, 152) )
        {
          at<u32>(v2, 148) = P(at<u32>(v2, 152));
          at<u32>(v2, 152) = P(v4);
        }
        v2 += 4;
        --v3;
      }
      while ( v3 );
    }
  }
  v5 = 0;
  v6 = 0;
  while ( v5 != 5 )
  {
    v7 = v5;
    v8 = P(&a1[4 * v5]);
    v9 = 4 - v5;
    if ( v5 < 4 )
    {
      do
      {
        if ( (u16)at<u32>(v8, 148) != (u16)at<u32>(v8, 152) )
          break;
        ++v6;
        v8 += 4;
        ++v7;
        --v9;
      }
      while ( v9 );
    }
    for ( j = 0; j < v6 - v5; ++j )
    {
      v11 = v5;
      v12 = P(&a1[4 * v5]);
      v13 = v6 - j - v5;
      if ( v5 < v6 - j )
      {
        do
        {
          v14 = at<u32>(v12, 148);
          v15 = at<u32>(v12, 152);
          if ( (v14 & 0xFFFF0000) > (v15 & 0xFFFF0000) )
          {
            at<u32>(v12, 148) = P(v15);
            at<u32>(v12, 152) = P(v14);
          }
          v12 += 4;
          ++v11;
          --v13;
        }
        while ( v13 );
      }
    }
    v5 = ++v6;
  }
  return (s32)a1;
}

// 800E2924 pl02_act_trg__FP7task_st
void pl02_act_trg(task_st* t) {
    alignas(8) u8 frame_[64] = {};  // original stack layout
    s32& v76 = *reinterpret_cast<s32*>(frame_ + 8);
    s32& v77 = *reinterpret_cast<s32*>(frame_ + 12);
    s32& v78 = *reinterpret_cast<s32*>(frame_ + 16);
    s32& v79 = *reinterpret_cast<s32*>(frame_ + 20);
    s32& v80 = *reinterpret_cast<s32*>(frame_ + 24);
    u8* v2 = nullptr;
    s32 v3 = 0;
    u8* v4 = nullptr;
    s32 v5 = 0;
    u8* v6 = nullptr;
    s32 v7 = 0;
    s16* v8 = nullptr;
    s32* v9 = nullptr;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    u8* v13 = nullptr;
    s32 v14 = 0;
    u32* v15 = nullptr;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    char v19 = 0;
    s32 i = 0;
    s32 v21 = 0;
    u32 v22 = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    s16 v25 = 0;
    s16 v26 = 0;
    s32* v27 = nullptr;
    u8* v28 = nullptr;
    s32 v29 = 0;
    s32 v30 = 0;
    s32 v31 = 0;
    s32 v32 = 0;
    char v33 = 0;
    s32 j = 0;
    s32 v35 = 0;
    u32 v36 = 0;
    s32 v37 = 0;
    s32 k = 0;
    s32 v39 = 0;
    s32 v40 = 0;
    s32 v41 = 0;
    char v42 = 0;
    s32 m = 0;
    s32 v44 = 0;
    u32 v45 = 0;
    s32 v46 = 0;
    s32 v47 = 0;
    s32 v48 = 0;
    s32 v49 = 0;
    s32 v50 = 0;
    s32 v51 = 0;
    s32 v52 = 0;
    s32 v53 = 0;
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
    s32 v67 = 0;
    s32 v68 = 0;
    s32 v69 = 0;
    s32 v70 = 0;
    s32 v71 = 0;
    s32 v72 = 0;
    s32 v73 = 0;
    s32 v74 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = P(a1 + 24);
  v3 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(a1 + 140);
  switch ( mem<u8>(a1 + 24) )
  {
    case 0u:
      mem<u32>(G<s32>(0x805ABDF8) + 616944) = 0;
      mem<u32>(G<s32>(0x805ABDF8) + 616948) = 113;
      mem<u32>(G<s32>(0x805ABDF8) + 616952) = P(mem<s16>(v3 + 12));
      mem<u32>(G<s32>(0x805ABDF8) + 614720) = 0;
      mem<u16>(a1 + 162) = 0;
      mem<u16>(a1 + 164) = 0;
      mem<u16>(a1 + 168) = 0;
      mem<u16>(a1 + 160) = 0;
      mem<u8>(a1 + 25) = 0;
      mem<u8>(a1 + 26) = 0;
      mem<u32>(a1 + 32) = 0;
      mem<u32>(a1 + 36) = 0;
      mem<u16>(a1 + 356) = 0;
      mem<u16>(a1 + 358) = 0;
      b_seq_init(P(a1 + 40), P((gc<u8>(0x80333384))), 1);
      v4 = P(v2);
      v5 = 0;
      do
      {
        at<u16>(v4, 258) = 1;
        v6 = P((u8*)make_task(at_sprite, P(t), P(t->at<u32>(20) + 1)) + 24);
        gc_memset(P(v6), 0, 124);
        ++v5;
        mem<u32>(v6 + 112) = P(v4 + 248);
        mem<u16>(v6 + 122) = 329;
        v4 += 16;
        mem<u16>(v6 + 116) = 2;
        mem<u16>(v6 + 118) = 20;
        mem<u16>(v6 + 120) = 3;
      }
      while ( v5 < 5 );
      a1 = P((u32)*v2);
      *v2 = (u8)a1 + 1;
      return;
    case 1u:
      ++mem<u32>(a1 + 132);
      while ( 1 )
      {
        a1 = P((u32)b_seq(P(v2 + 16), P(t), mem<s16>(v3 + 12)));
        if ( !a1 )
          break;
        if ( mem<u16>(a1 + 2) == 71 )
        {
          if ( mem<u16>(a1 + 4) == 1 )
          {
            v7 = 10 - ((s32)(mem<u32>(G<s32>(0x805ABDF8) + 43896 * at<u32>(v2, 116) + 42824) - 50)) / 5;
            if ( (u32)v7 > 0xA )
              v7 = 10;
            v8 = P((s16*)((char*)(gc<u8>(0x803183BC)) + 12 * v7));
            while ( v7 < 10 && game_rand() % 100 >= mem<s16>(v8) )
              ++v7;
            v9 = P((s32*)((gc<u8>(0x803183B4) + 4 * (3 * v7))));
            v10 = mem<s32>(v9);
            v11 = game_rand();
            v12 = mem<s16>(reinterpret_cast<u8*>(v9) + 4);
            v13 = P(v2);
            v14 = 0;
            v15 = P((u32*)(v10 + 20 * (v11 % v12)));
            do
            {
              if ( mem<u32>(v15) == 0x10000000 )
              {
                v16 = game_rand() % 7;
                v17 = game_rand();
                v18 = 65600;
                v19 = rol32((v17 << 30) - ((u32)v17 >> 31), 2) + (v17 < 0) + 16;
                if ( v16 != 6 )
                  v18 = (1 << v16) | (1 << v19);
                for ( i = 0; i < 5; ++i )
                {
                  if ( v18 == mem<u32>(&v2[4 * i + 148]) )
                  {
                    i = -1;
                    v21 = game_rand() % 7;
                    v22 = game_rand();
                    v23 = rol32((v22 << 30) - (v22 >> 31), 2) + (v22 >> 31) + 16;
                    if ( v21 == 6 )
                      v18 = 65600;
                    else
                      v18 = (1 << v21) | (1 << v23);
                  }
                }
                at<u32>(v13, 148) = P(v18);
              }
              else
              {
                at<u32>(v13, 148) = P(mem<u32>(v15));
              }
              ++v14;
              v13 += 4;
              ++v15;
            }
            while ( v14 < 5 );
            pl02_sort_card(P(v2));
            v2[2] = 0;
            ++*v2;
          }
          else if ( !mem<u16>(a1 + 4) )
          {
            at<u32>(v2, 128) = 0;
            make_at_line(mem<s16>(v3 + 2), P((s32*)v2 + 32));
          }
        }
      }
      return;
    case 2u:
      ++mem<u32>(a1 + 132);
      while ( 1 )
      {
        v24 = b_seq(P(v2 + 16), P(t), mem<s16>(v3 + 12));
        if ( !v24 )
          break;
        if ( mem<u16>(v24 + 2) == 71 && mem<u16>(v24 + 4) == 2 )
          ++*v2;
      }
      goto LABEL_38;
    case 3u:
      if ( (g_pad[0].trig & 1) != 0 )
      {
        Se_On(0, 558, 0);
        v25 = at<u16>(v2, 138) - 1;
        at<u16>(v2, 138) = P(v25);
        if ( v25 < 0 )
          at<u16>(v2, 138) = 4;
      }
      else if ( (g_pad[0].trig & 2) != 0 )
      {
        Se_On(0, 558, 0);
        v26 = at<u16>(v2, 138) + 1;
        at<u16>(v2, 138) = P(v26);
        if ( v26 > 4 )
          at<u16>(v2, 138) = 0;
      }
      if ( (g_pad[0].trig & 0x20) == 0 || (at<s16>(v2, 142) & (1 << at<u16>(v2, 138))) != 0 )
      {
        if ( (g_pad[0].trig & 0x100) != 0 && (at<s16>(v2, 142) & (1 << at<u16>(v2, 138))) == 0 )
        {
          Se_On(0, 391, 0);
          v51 = at<s16>(v2, 140);
          v52 = 1 << at<u16>(v2, 138);
          if ( (v51 & v52) != 0 )
          {
            at<u16>(v2, 140) = P(v51 & ~(u16)v52);
            at<u16>(v2, 142) |= 1 << at<u16>(v2, 138);
            --at<u16>(v2, 144);
          }
          else
          {
            at<u16>(v2, 140) = P(v51 | v52);
            at<u16>(v2, 142) |= 1 << at<u16>(v2, 138);
            ++at<u16>(v2, 144);
          }
        }
      }
      else
      {
        v27 = P(&v76);
        v28 = P(v2);
        v29 = 0;
        v76 = mem<s32>(gc<u8>(0x8026D9C0));
        v77 = mem<s32>(gc<u8>(0x8026D9C4));
        v78 = mem<s32>(gc<u8>(0x8026D9C8));
        v79 = mem<s32>(gc<u8>(0x8026D9CC));
        v80 = mem<s32>(gc<u8>(0x8026D9D0));
        do
        {
          if ( (at<s16>(v2, 140) & (1 << v29)) != 0 )
          {
            v30 = game_rand() % 7;
            v31 = game_rand();
            v32 = 65600;
            v33 = rol32((v31 << 30) - ((u32)v31 >> 31), 2) + (v31 < 0) + 16;
            if ( v30 != 6 )
              v32 = (1 << v30) | (1 << v33);
            for ( j = 0; j < 5; ++j )
            {
              if ( v32 == mem<u32>(&v2[4 * j + 148]) )
              {
                j = -1;
                v35 = game_rand() % 7;
                v36 = game_rand();
                v37 = rol32((v36 << 30) - (v36 >> 31), 2) + (v36 >> 31) + 16;
                if ( v35 == 6 )
                  v32 = 65600;
                else
                  v32 = (1 << v35) | (1 << v37);
              }
            }
            mem<s32>(v27) = P(v32);
            for ( k = 0; k < v29; ++k )
            {
              if ( mem<s32>(v27) == *(&v76 + k) )
              {
                v39 = game_rand() % 7;
                v40 = game_rand();
                v41 = 65600;
                v42 = rol32((v40 << 30) - ((u32)v40 >> 31), 2) + (v40 < 0) + 16;
                if ( v39 != 6 )
                  v41 = (1 << v39) | (1 << v42);
                for ( m = 0; m < 5; ++m )
                {
                  if ( v41 == mem<u32>(&v2[4 * m + 148]) )
                  {
                    m = -1;
                    v44 = game_rand() % 7;
                    v45 = game_rand();
                    v46 = rol32((v45 << 30) - (v45 >> 31), 2) + (v45 >> 31) + 16;
                    if ( v44 == 6 )
                      v41 = 65600;
                    else
                      v41 = (1 << v44) | (1 << v46);
                  }
                }
                mem<s32>(v27) = P(v41);
                k = -1;
              }
            }
          }
          else
          {
            mem<s32>(v27) = P(at<u32>(v28, 148));
          }
          ++v29;
          v28 += 4;
          ++v27;
        }
        while ( v29 < 5 );
        v47 = v77;
        at<u32>(v2, 148) = P(v76);
        v48 = v78;
        at<u32>(v2, 152) = P(v47);
        v49 = v79;
        at<u32>(v2, 156) = P(v48);
        v50 = v80;
        at<u32>(v2, 160) = P(v49);
        at<u32>(v2, 164) = P(v50);
        b_stream_start(560);
        ++*v2;
      }
      return pl02_act_trg_disp(P(t));
    case 4u:
      if ( mem<u8>(a1 + 26) == 7 )
      {
        mem<u32>(a1 + 36) = 0;
        ++*v2;
      }
      goto LABEL_38;
    case 5u:
      v53 = mem<s16>(a1 + 356);
      if ( v53 == 1 )
      {
        if ( !arc_sync(0) )
        {
          ++at<u16>(v2, 332);
          btl_out_memory_info(P(mem<u32>(G<s32>(0x805ABDF8) + 614676) + at<s16>(v2, 330) + 1));
        }
      }
      else if ( v53 >= 1 )
      {
        if ( v53 < 3 )
        {
          v54 = mem<u32>(a1 + 36) + 1;
          mem<u32>(a1 + 36) = P(v54);
          if ( v54 >= 60 )
          {
            mem<u32>(v3 + 42764) = P(g_arcBase[mem<u32>(G<s32>(0x805ABDF8) + 614676) + 1 + mem<s16>(a1 + 354)]);
            v55 = mem<s16>(a1 + 160);
            if ( v55 >= 5 )
            {
              if ( v55 < 10 )
              {
                v56 = 131688;
                mem<u32>(G<s32>(0x805ABDF8) + 614720) = 0;
                v57 = 3;
                v58 = 2;
                do
                {
                  v59 = G<s32>(0x805ABDF8);
                  if ( (mem<u16>(G<s32>(0x805ABDF8) + v56) & 0x10) == 0 && mem<u16>(G<s32>(0x805ABDF8) + v56) )
                  {
                    v60 = mem<u32>(G<s32>(0x805ABDF8) + 614720);
                    mem<u32>(G<s32>(0x805ABDF8) + 614720) = P(v60 + 1);
                    mem<u32>(v59 + 4 * v60 + 614724) = P(v57);
                  }
                  v61 = G<s32>(0x805ABDF8);
                  v62 = v56 + 43896;
                  v63 = v57 + 1;
                  if ( (mem<u16>(G<s32>(0x805ABDF8) + v62) & 0x10) == 0 && mem<u16>(G<s32>(0x805ABDF8) + v62) )
                  {
                    v64 = mem<u32>(G<s32>(0x805ABDF8) + 614720);
                    mem<u32>(G<s32>(0x805ABDF8) + 614720) = P(v64 + 1);
                    mem<u32>(v61 + 4 * v64 + 614724) = P(v63);
                  }
                  v57 = v63 + 1;
                  v56 = v62 + 43896;
                  --v58;
                }
                while ( v58 );
              }
            }
            else if ( v55 >= 0 )
            {
              mem<u32>(G<s32>(0x805ABDF8) + 614720) = 1;
              mem<u32>(G<s32>(0x805ABDF8) + 614724) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716));
            }
            v65 = 0;
            mem<u16>(v3 + 6) = 2;
            v66 = 0;
            mem<u16>(v3 + 8) = P(at<u16>(v2, 136) + 135);
            mem<u16>(v3 + 10) = 0;
            while ( v65 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
            {
              ++v65;
              v67 = mem<u32>(G<s32>(0x805ABDF8) + v66 + 614724);
              v66 += 4;
              mem<u16>(G<s32>(0x805ABDF8) + 2 * v67 + 1921614) = 1;
            }
            ++*v2;
          }
        }
      }
      else if ( v53 >= 0 )
      {
        mem<u16>(a1 + 354) = P(btl_make_skill_file( 0, mem<s16>(a1 + 160) + 135, -1, P(mem<u32>(G<s32>(0x805ABDF8) + 614676) + 1)));
        if ( at<u16>(v2, 330) )
        {
          load_arc(0);
          ++at<u16>(v2, 332);
        }
        else
        {
          at<u16>(v2, 332) += 2;
        }
      }
LABEL_38:
      pl02_act_trg_disp(P(t));
      break;
    case 6u:
      v68 = 0;
      v69 = 0;
      while ( v68 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
      {
        v70 = mem<u32>(G<s32>(0x805ABDF8) + v69 + 614724);
        if ( v70 >= 3 && b_get_judgment_cnt2(v70) )
          mem<u32>(G<s32>(0x805ABDF8) + 1921708) = 1;
        v69 += 4;
        ++v68;
      }
      v71 = 0;
      v72 = 0;
      while ( v71 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
      {
        v73 = mem<u32>(G<s32>(0x805ABDF8) + v72 + 614724);
        if ( v73 >= 3 )
        {
          if ( mem<u32>(G<s32>(0x805ABDF8) + 1921708) )
          {
            if ( !b_get_judgment_cnt2(v73) )
            {
              v74 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(G<s32>(0x805ABDF8) + v72 + 614724);
              if ( !mem<u32>(v74 + 336) && mem<u16>(v74 + 6) != 2 )
              {
                mem<u16>(v74 + 6) = 2;
                mem<u16>(v74 + 238) |= 0x40u;
                mem<u16>(G<s32>(0x805ABDF8) + 2 * mem<s16>(v74 + 12) + 1921614) = 0;
              }
            }
          }
        }
        v72 += 4;
        ++v71;
      }
      at<u32>(v2, 128) = 1;
      a1 = P((u32)(v3 + 0x10000));
      at<u16>(v2, 178) = -1;
      at<u16>(v2, 258) = -1;
      at<u16>(v2, 194) = -1;
      at<u16>(v2, 274) = -1;
      at<u16>(v2, 210) = -1;
      at<u16>(v2, 290) = -1;
      at<u16>(v2, 226) = -1;
      at<u16>(v2, 306) = -1;
      at<u16>(v2, 242) = -1;
      at<u16>(v2, 322) = -1;
      if ( !mem<u32>(v3 + 42796) )
      {
        ++at<u32>(v2, 108);
        while ( 1 )
        {
          a1 = P((u32)b_seq(P(v2 + 16), P(t), mem<s16>(v3 + 12)));
          if ( !a1 )
            break;
          if ( mem<u16>(a1 + 2) == 49 )
            ++*v2;
        }
      }
      break;
    case 7u:
      mem<u32>(G<s32>(0x805ABDF8) + 616944) = 0;
      mem<u32>(G<s32>(0x805ABDF8) + 616948) = 113;
      mem<u32>(G<s32>(0x805ABDF8) + 616952) = P(mem<s16>(v3 + 12));
      mem<u32>(v3 + 42824) = 0;
      mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
      kill_task(P(a1));
      break;
    default:
      return;
  }
  return;
}

// 800E3618 pl01_act_trg_disp__FP13PL01_ACT_WORK
s32 pl01_act_trg_disp(u8* a1) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 result = 0;
    u8* v6 = nullptr;
    u32* v7 = nullptr;
    s32 v8 = 0;
    s16 v9 = 0;
    s16 v10 = 0;
    s16 v11 = 0;
    s16 v12 = 0;
    s32 v13 = 0;
    s16 v14 = 0;
    s16 v15 = 0;
    s16 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    s16 i = 0;
    s32* v21 = nullptr;
    s32 v22 = 0;
    s32 v23 = 0;
    f64 v24 = 0;

  v2 = 0;
  disp_sprite(492, 72, 287, 0xFFFFFFFF, 18, 5, nullptr);
  disp_sprite(346, 175, 286, 0xFFFFFFFF, 18, 5, nullptr);
  disp_sprite(308, 242, 299, 0xFFFFFFFF, 18, 4, nullptr);
  v3 = at<s16>(a1, 140);
  if ( v3 < at<s16>(a1, 138) && !(mem<s32>(gc<u8>(0x804A2060) + 4 * (0)) % 0xAu) )
    at<u16>(a1, 140) = P(v3 + 1);
  if ( at<s16>(a1, 140) >= 100 )
    at<u16>(a1, 140) = 99;
  v4 = at<s16>(a1, 140);
  if ( v4 < 10 )
  {
    if ( (u16)v4 )
      disp_sprite(348, 38, at<s16>(a1, 140) % 10 + 275, 0xFFFFFFFF, 18, 4, nullptr);
  }
  else
  {
    disp_sprite(248, 38, at<s16>(a1, 140) / 10 + 275, 0xFFFFFFFF, 18, 4, nullptr);
    disp_sprite(348, 38, at<s16>(a1, 140) % 10 + 275, 0xFFFFFFFF, 18, 4, nullptr);
  }
  if ( at<s32>(a1, 8) < 0 )
    at<u32>(a1, 8) = 0;
  v24 = at<u32>(a1, 8) ^ 0x80000000;
  disp_panel( 328, 262, (s32)(f32)ppc_fmadds(212.0f, (f32)((f32)((f64)(s32)(((u32)(s64)(v24)) ^ 0x80000000)) / (f32)((f64)(s32)(at<u32>(a1, 132)))), 328.0f), 278, 0xFF0000FF, 18, 5);
  disp_panel(328, 262, 540, 278, 0xFFu, 17, 5);
  result = (s32)(gc<u8>(0x80310000));
  v6 = P(a1);
  v7 = P((int **)(gc<u8>(0x80317C88)));
  v8 = 0;
  v9 = 0;
  v10 = 36;
  v11 = 60;
  v12 = 48;
  while ( v8 < at<s16>(a1, 136) )
  {
    v13 = (s8)a1[2];
    if ( v13 == 1 )
    {
      v14 = at<u16>(v6, 366) + 16;
      at<u16>(v6, 366) = P(v14);
      if ( v14 >= 0 )
      {
        ++v2;
        at<u16>(v6, 366) = 0;
        if ( v2 >= at<s16>(a1, 136) )
          a1[2] = 2;
      }
    }
    else if ( v13 >= 1 )
    {
      if ( v13 < 3 )
        at<u16>(v6, 366) = 0;
    }
    else if ( v13 >= 0 )
    {
      at<u16>(v6, 366) = P(-96 - v9);
      if ( v8 == at<s16>(a1, 136) - 1 )
        a1[2] = 1;
    }
    v15 = 192;
    if ( (at<s16>(a1, 376) & (1 << v8)) != 0 )
    {
      v16 = 125;
      if ( (mem<s32>(gc<u8>(0x804A2060) + 4 * (0)) & 1) != 0 )
        v16 = 255;
      v15 = v16;
      v17 = at<u32>(a1, 12) + 1;
      at<u32>(a1, 12) = P(v17);
      if ( v17 >= 30 )
      {
        at<u16>(a1, 376) = 0;
        at<u32>(a1, 12) = 0;
      }
    }
    disp_sprite(12, at<u16>(v6, 366) + v10, 298, v15 | 0xFFFFFF00, 18, 5, nullptr);
    v18 = 0;
    v19 = 0;
    for ( i = 76; ; i += 24 )
    {
      v21 = P(mem<u32>(v7));
      v22 = mem<s32>(mem<u32>(v7));
      if ( v18 >= v22 )
        break;
      if ( at<s16>(v6, 352) <= v18 )
        disp_sprite( i, at<u16>(v6, 366) + v11, mem<s32>(v21 + (v19 + 1)) + 288, 0xFFFFFFFF, 18, 4, nullptr);
      else
        disp_sprite(i, at<u16>(v6, 366) + v11, mem<s32>(v21 + (v19 + 1)) + 288, 0xFFFF00FF, 18, 4, nullptr);
      ++v19;
      ++v18;
    }
    disp_sprite(24 * v22 + 76, at<u16>(v6, 366) + v11, 285, 0xFFFFFFFF, 18, 4, nullptr);
    if ( a1[2] == 2 )
      disp_dic(76, v10, 6, v8 + 122, 0, 255, 4);
    v23 = at<s16>(v6, 352);
    if ( v23 == 100 )
    {
      disp_sprite(29, v12, 296, 0xFFFFFFFF, 18, 4, nullptr);
    }
    else if ( v23 == -1 )
    {
      disp_sprite(29, v12, 297, 0xFFFFFFFF, 18, 4, nullptr);
    }
    v9 += 60;
    v6 += 2;
    v10 += 60;
    ++v7;
    v11 += 60;
    v12 += 60;
    ++v8;
  }
  return result;
}

// 800E3B3C pl01_act_trg__FP7task_st
void pl01_act_trg(task_st* t) {
    u8* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s16 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    u32* v10 = nullptr;
    u8* v11 = nullptr;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    u32* v15 = nullptr;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    u8* v21 = nullptr;
    s32 v22 = 0;
    u8* i = nullptr;
    s32 v24 = 0;
    s32 v25 = 0;
    s32 v26 = 0;
    u8* v27 = nullptr;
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
    s32 k = 0;
    u8* v41 = nullptr;
    s32 v42 = 0;
    s32 v43 = 0;
    u8* v44 = nullptr;
    s32 v45 = 0;
    u8* v46 = nullptr;
    u8* v47 = nullptr;
    u8* v48 = nullptr;
    u8* v49 = nullptr;
    u8* v50 = nullptr;
    s32 v51 = 0;
    u8* v52 = nullptr;
    u8* v53 = nullptr;
    u8* v54 = nullptr;
    u8* v55 = nullptr;
    s32 v56 = 0;
    u8* v57 = nullptr;
    u8* v58 = nullptr;
    u8* v59 = nullptr;
    s32 v60 = 0;
    u8* v61 = nullptr;
    u8* v62 = nullptr;
    u8* v63 = nullptr;
    s32 v64 = 0;
    u8* v65 = nullptr;
    u8* v66 = nullptr;
    u8* v67 = nullptr;
    s32 v68 = 0;
    u8* v69 = nullptr;
    u8* v70 = nullptr;
    s32 v71 = 0;
    u8* v72 = nullptr;
    u8* v73 = nullptr;
    s32 v74 = 0;
    s32 v75 = 0;
    s32 v76 = 0;
    u16* v77 = nullptr;
    s32 v78 = 0;
    s16 v79 = 0;
    s32 j = 0;
    s32 v81 = 0;
    s32 v82 = 0;
    s16 v83 = 0;
    s16 v84 = 0;
    s16 v85 = 0;
    s32 v86 = 0;
    s32 v87 = 0;
    s32 v88 = 0;
    s32 v89 = 0;
    s32 v90 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = P(a1 + 24);
  v3 = 0;
  v4 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(a1 + 140);
  v5 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(G<s32>(0x805ABDF8) + 614716);
  switch ( mem<u8>(a1 + 24) )
  {
    case 0u:
      if ( mem<u32>(v4 + 584) == 2 )
      {
        mem<u32>(a1) = reinterpret_cast<u32>(&pl09_act_trg);
        return;
      }
      else
      {
        mem<u32>(G<s32>(0x805ABDF8) + 616944) = 0;
        mem<u32>(G<s32>(0x805ABDF8) + 616948) = 112;
        mem<u32>(G<s32>(0x805ABDF8) + 616952) = P(mem<s16>(v4 + 12));
        mem<u32>(G<s32>(0x805ABDF8) + 614720) = 1;
        mem<u32>(G<s32>(0x805ABDF8) + 614724) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716));
        mem<u32>(v4 + 144) = P(mem<u32>(G<s32>(0x805ABDF8) + 614724));
        mem<u32>(a1 + 156) = P(6 * mem<u32>(v4 + 42824));
        mem<u32>(a1 + 32) = P(mem<u32>(a1 + 156));
        mem<u32>(a1 + 36) = 0;
        mem<u8>(a1 + 25) = 0;
        mem<u8>(a1 + 26) = 255;
        mem<u8>(a1 + 28) = 0;
        mem<u16>(a1 + 162) = 0;
        mem<u16>(a1 + 164) = 0;
        mem<u16>(a1 + 166) = 0;
        mem<u16>(a1 + 386) = -1;
        mem<u16>(a1 + 388) = -1;
        mem<u16>(a1 + 400) = 0;
        v6 = mem<u16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (1157) + 2 * (mem<s16>(v4 + 2)));
        if ( (v6 & 0x10) != 0 )
        {
          at<u16>(v2, 136) = 5;
        }
        else if ( (v6 & 8) != 0 )
        {
          at<u16>(v2, 136) = 4;
        }
        else if ( (v6 & 4) != 0 )
        {
          at<u16>(v2, 136) = 3;
        }
        else if ( (v6 & 2) != 0 )
        {
          at<u16>(v2, 136) = 2;
        }
        else
        {
          at<u16>(v2, 136) = 1;
        }
        if ( at<s16>(v2, 136) > 0 )
          at<u16>(v2, 352) = 0;
        else
          at<u16>(v2, 352) = -1;
        if ( at<s16>(v2, 136) > 1 )
          at<u16>(v2, 354) = 0;
        else
          at<u16>(v2, 354) = -1;
        if ( at<s16>(v2, 136) > 2 )
          at<u16>(v2, 356) = 0;
        else
          at<u16>(v2, 356) = -1;
        if ( at<s16>(v2, 136) > 3 )
          at<u16>(v2, 358) = 0;
        else
          at<u16>(v2, 358) = -1;
        if ( at<s16>(v2, 136) > 4 )
          at<u16>(v2, 360) = 0;
        else
          at<u16>(v2, 360) = -1;
        b_seq_init(P(v2 + 16), P((gc<u8>(0x80333124))), 1);
        a1 = P((u32)*v2);
        *v2 = (u8)a1 + 1;
      }
      return;
    case 1u:
      ++mem<u32>(a1 + 132);
      while ( 1 )
      {
        a1 = P((u32)b_seq(P(v2 + 16), P(t), mem<s16>(v4 + 12)));
        if ( !a1 )
          break;
        if ( mem<u16>(a1 + 2) == 71 )
        {
          if ( mem<u16>(a1 + 4) == 1 )
          {
            v2[2] = 0;
            ++*v2;
            if ( at<s16>(v2, 136) > 0 )
              at<u16>(v2, 352) = 0;
            else
              at<u16>(v2, 352) = -1;
            if ( at<s16>(v2, 136) > 1 )
              at<u16>(v2, 354) = 0;
            else
              at<u16>(v2, 354) = -1;
            if ( at<s16>(v2, 136) > 2 )
              at<u16>(v2, 356) = 0;
            else
              at<u16>(v2, 356) = -1;
            if ( at<s16>(v2, 136) > 3 )
              at<u16>(v2, 358) = 0;
            else
              at<u16>(v2, 358) = -1;
            if ( at<s16>(v2, 136) > 4 )
              at<u16>(v2, 360) = 0;
            else
              at<u16>(v2, 360) = -1;
          }
          else if ( !mem<u16>(a1 + 4) )
          {
            at<u32>(v2, 128) = 0;
            make_at_line(mem<s16>(v4 + 2), P((s32*)v2 + 32));
          }
        }
      }
      return;
    case 2u:
      ++mem<u32>(a1 + 132);
      while ( 1 )
      {
        v7 = b_seq(P(v2 + 16), P(t), mem<s16>(v4 + 12));
        if ( !v7 )
          break;
        if ( mem<u16>(v7 + 2) == 71 && mem<u16>(v7 + 4) == 2 )
        {
          at<u32>(v2, 12) = 0;
          v2[4] = 0;
          ++*v2;
        }
      }
      { pl01_act_trg_disp(P(v2)); return; }
    case 3u:
      if ( mem<u8>(a1 + 28) == 4 )
      {
        mem<u8>(a1 + 25) = 0;
        ++*v2;
      }
      pl01_act_trg_disp(P(v2));
      disp_at_ready_go(P((s32*)v2 + 3), P((char*)v2 + 4), P(t));
      a1 = P(mem<u32>(reinterpret_cast<u8*>(v2) + 12));
      at<u32>(v2, 12) = P(a1 + 1);
      return;
    case 4u:
      v8 = (s8)mem<u8>(a1 + 25);
      if ( v8 == 1 )
      {
        if ( !mem<u16>(a1 + 400) )
        {
          if ( (g_pad[0].trig & 0xF) != 0 )
          {
            mem<u16>(a1 + 388) = -1;
            mem<u16>(a1 + 386) = -1;
          }
          switch ( g_pad[0].held )
          {
            case 9:
              mem<u16>(a1 + 386) = 7;
              break;
            case 5:
              mem<u16>(a1 + 386) = 1;
              break;
            case 0xA:
              mem<u16>(a1 + 386) = 5;
              break;
            case 6:
              mem<u16>(a1 + 386) = 3;
              break;
            default:
              if ( (g_pad[0].held & 1) != 0 )
              {
                mem<u16>(a1 + 386) = 0;
              }
              else if ( (g_pad[0].held & 2) != 0 )
              {
                mem<u16>(a1 + 386) = 4;
              }
              else if ( (g_pad[0].held & 8) != 0 )
              {
                mem<u16>(a1 + 386) = 6;
              }
              else if ( (g_pad[0].held & 4) != 0 )
              {
                mem<u16>(a1 + 386) = 2;
              }
              break;
          }
        }
        v9 = mem<s16>(a1 + 386);
        if ( mem<s16>(a1 + 388) != v9 )
        {
          v10 = P((u32*)(gc<u8>(0x80317C88)));
          v11 = P(a1 + 24);
          mem<u16>(a1 + 388) = P(v9);
          v12 = 0;
          v13 = 5;
          do
          {
            v14 = at<s16>(v11, 352);
            if ( v14 != -1 && v14 != 100 )
            {
              v15 = P(mem<u32>(v10));
              v16 = at<s16>(v2, 362);
              v17 = mem<u32>(mem<u32>(v10) + 4 * (v14 + 1));
              if ( v16 == v17 )
              {
                at<u16>(v11, 352) = P(v14 + 1);
                if ( (s16)(v14 + 1) == mem<u32>(v15) )
                {
                  mem<u16>(&v2[2 * v12 + 352]) = 100;
                  mem<u16>(&v2[2 * (s16)(at<u16>(v2, 142))++ + 342]) = 1 << v12;
                  ++v2[1];
                  goto LABEL_176;
                }
              }
              else
              {
                v18 = v17 - v16;
                v19 = -v18;
                if ( v18 >= 0 )
                  v19 = v18;
                if ( v19 > 1 )
                  at<u16>(v11, 352) = -1;
              }
            }
            v11 += 2;
            ++v10;
            ++v12;
            --v13;
          }
          while ( v13 );
        }
        v20 = 0;
        v21 = P(v2);
        do
        {
          if ( at<s16>(v21, 352) == -1 && ++v3 >= 5 )
          {
            if ( at<s16>(v2, 136) > 0 )
            {
              if ( at<u16>(v2, 352) != 100 )
                at<u16>(v2, 352) = 0;
            }
            else
            {
              at<u16>(v2, 352) = -1;
            }
            if ( at<s16>(v2, 136) > 1 )
            {
              if ( at<u16>(v2, 354) != 100 )
                at<u16>(v2, 354) = 0;
            }
            else
            {
              at<u16>(v2, 354) = -1;
            }
            if ( at<s16>(v2, 136) > 2 )
            {
              if ( at<u16>(v2, 356) != 100 )
                at<u16>(v2, 356) = 0;
            }
            else
            {
              at<u16>(v2, 356) = -1;
            }
            if ( at<s16>(v2, 136) > 3 )
            {
              if ( at<u16>(v2, 358) != 100 )
                at<u16>(v2, 358) = 0;
            }
            else
            {
              at<u16>(v2, 358) = -1;
            }
            if ( at<s16>(v2, 136) > 4 )
            {
              if ( at<u16>(v2, 360) != 100 )
                at<u16>(v2, 360) = 0;
            }
            else
            {
              at<u16>(v2, 360) = -1;
            }
            Se_On(0, 3, 0);
          }
          ++v20;
          v21 += 2;
        }
        while ( v20 < 5 );
        if ( (g_pad[0].repeat & 0x100) != 0 && !at<u16>(v2, 376) )
        {
          if ( at<s16>(v2, 136) > 0 )
            at<u16>(v2, 352) = 0;
          else
            at<u16>(v2, 352) = -1;
          if ( at<s16>(v2, 136) > 1 )
            at<u16>(v2, 354) = 0;
          else
            at<u16>(v2, 354) = -1;
          if ( at<s16>(v2, 136) > 2 )
            at<u16>(v2, 356) = 0;
          else
            at<u16>(v2, 356) = -1;
          if ( at<s16>(v2, 136) > 3 )
            at<u16>(v2, 358) = 0;
          else
            at<u16>(v2, 358) = -1;
          if ( at<s16>(v2, 136) > 4 )
            at<u16>(v2, 360) = 0;
          else
            at<u16>(v2, 360) = -1;
          at<u16>(v2, 364) = -1;
          at<u16>(v2, 362) = -1;
          Se_On(0, 3, 0);
          v2[1] = 0;
        }
      }
      else if ( v8 >= 1 )
      {
        if ( v8 < 3 && (g_pad[0].repeat & 0x100) != 0 )
        {
          Se_On(0, 44, 0);
          v22 = 0;
          for ( i = v2; ; i += 2 )
          {
            v25 = at<s16>(v2, 142);
            if ( v22 >= v25 )
              break;
            v24 = v22 + at<s16>(v2, 138);
            ++v22;
            mem<u16>(&v2[2 * v24 + 144]) = at<u16>(i, 342);
            v24 = set_loword(v24, at<u16>(i, 342));
            at<u16>(v2, 376) |= v24;
            at<u32>(v2, 12) = 0;
          }
          at<u16>(v2, 138) += v25;
          at<u16>(v2, 142) = 0;
          if ( at<s16>(v2, 136) > 0 )
            at<u16>(v2, 352) = 0;
          else
            at<u16>(v2, 352) = -1;
          if ( at<s16>(v2, 136) > 1 )
            at<u16>(v2, 354) = 0;
          else
            at<u16>(v2, 354) = -1;
          if ( at<s16>(v2, 136) > 2 )
            at<u16>(v2, 356) = 0;
          else
            at<u16>(v2, 356) = -1;
          if ( at<s16>(v2, 136) > 3 )
            at<u16>(v2, 358) = 0;
          else
            at<u16>(v2, 358) = -1;
          if ( at<s16>(v2, 136) > 4 )
            at<u16>(v2, 360) = 0;
          else
            at<u16>(v2, 360) = -1;
          at<u16>(v2, 364) = -1;
          at<u16>(v2, 362) = -1;
          v2[1] = 0;
        }
      }
      else if ( v8 >= 0 )
      {
        if ( mem<s16>(a1 + 160) > 0 )
          mem<u16>(a1 + 376) = 0;
        else
          mem<u16>(a1 + 376) = -1;
        if ( mem<s16>(a1 + 160) > 1 )
          mem<u16>(a1 + 378) = 0;
        else
          mem<u16>(a1 + 378) = -1;
        if ( mem<s16>(a1 + 160) > 2 )
          mem<u16>(a1 + 380) = 0;
        else
          mem<u16>(a1 + 380) = -1;
        if ( mem<s16>(a1 + 160) > 3 )
          mem<u16>(a1 + 382) = 0;
        else
          mem<u16>(a1 + 382) = -1;
        if ( mem<s16>(a1 + 160) > 4 )
          mem<u16>(a1 + 384) = 0;
        else
          mem<u16>(a1 + 384) = -1;
        ++mem<u8>(a1 + 25);
      }
LABEL_176:
      pl01_act_trg_disp(P(v2));
      a1 = P(mem<u32>(reinterpret_cast<u8*>(v2) + 8));
      a1 += trigger_time_hold((g_pad[0].trig & 0x10F) != 0 || at<u16>(v2, 376), 6);  // port: action_trigger_time
      at<u32>(v2, 8) = P(a1 - 1);
      if ( (s32)(a1 - 1) <= 0 )
      {
        mem<u32>(v4 + 43252) = P(at<s16>(v2, 138));
        at<u32>(v2, 12) = 0;
        a1 = P((u32)*v2);
        *v2 = (u8)a1 + 1;
      }
      return;
    case 5u:
      if ( mem<s16>(a1 + 164) == mem<s16>(a1 + 162) )
      {
        v26 = mem<u32>(a1 + 36) + 1;
        mem<u32>(a1 + 36) = P(v26);
        if ( v26 >= 60 )
        {
          v27 = P(a1 + 24);
          v28 = v4;
          mem<u32>(v4 + 43252) = P(mem<s16>(a1 + 162));
          v29 = 0;
          while ( v29 < mem<s16>(a1 + 162) )
          {
            v30 = at<s16>(v27, 144);
            ++v29;
            v27 += 2;
            mem<u32>(v28 + 43256) = P(v30);
            v28 += 4;
          }
          mem<u32>(v4 + 42824) = 0;
          mem<u32>(a1 + 36) = 0;
          ++*v2;
        }
      }
      { pl01_act_trg_disp(P(v2)); return; }
    case 6u:
      ++mem<u32>(a1 + 132);
      while ( 1 )
      {
        a1 = P((u32)b_seq(P(v2 + 16), P(t), mem<s16>(v4 + 12)));
        if ( !a1 )
          break;
        v31 = mem<s16>(a1 + 2);
        if ( v31 == 71 )
        {
          v32 = mem<s16>(a1 + 4);
          if ( v32 == 5 )
          {
            if ( mem<u32>(v4 + 43252) )
            {
              ++*v2;
              v2[1] = 0;
            }
          }
          else if ( v32 == 4 )
          {
            at<u32>(v2, 128) = 1;
          }
        }
        else if ( v31 == 49 )
        {
          ++*v2;
          v2[1] = 0;
        }
      }
      return;
    case 7u:
      v33 = (s8)mem<u8>(a1 + 25);
      if ( v33 == 2 )
      {
        do_chr_anim(P(mem<u32>(v4 + 252)));
        ++at<u32>(v2, 108);
        while ( 1 )
        {
          a1 = P((u32)b_seq(P(v2 + 16), P(t), mem<s16>(v4 + 12)));
          if ( !a1 )
            break;
          v87 = mem<s16>(a1 + 2);
          if ( v87 == 49 )
          {
            mem<u16>(v4 + 238) = 0;
            mem<u32>(v4 + 43248) = 1;
            b_seq_init(P(v2 + 16), P((gc<u8>(0x8032E074))), 1);
            a1 = P((u32)v2[1]);
            v2[1] = (u8)a1 + 1;
            return;
          }
          if ( v87 == 71 )
            b_make_zero_disp_task(mem<u16>(a1 + 6) & 3, mem<s16>(v4 + 12), mem<s16>(a1 + 4), 0);
        }
      }
      else
      {
        if ( v33 < 2 )
        {
          if ( mem<u8>(a1 + 25) )
          {
            if ( v33 < 0 )
              return;
            ++mem<u32>(a1 + 132);
            do
            {
              a1 = P((u32)b_seq(P(v2 + 16), P(t), mem<s16>(v4 + 12)));
              if ( !a1 )
                return;
            }
            while ( mem<u16>(a1 + 2) != 49 );
            v78 = v4;
            v79 = 1;
            for ( j = 0; j < (s32)(mem<u32>(v4 + 43252)); ++j )
            {
              v81 = mem<u32>(v78 + 43256);
              if ( (v81 & 0x20) != 0 )
              {
                v82 = 127;
                v83 = 44;
                mem<s16>(gc<u8>(0x8033A6E0)) = P(v79 + mem<s16>(gc<u8>(0x8033A6E2)));
              }
              else if ( (v81 & 0x10) != 0 )
              {
                v82 = 126;
                v83 = 44;
                mem<s16>(gc<u8>(0x8033A674)) = P(v79 + mem<s16>(gc<u8>(0x8033A676)));
              }
              else if ( (v81 & 8) != 0 )
              {
                v82 = 125;
                v83 = 29;
                mem<s16>(gc<u8>(0x8033A608)) = P(v79 + mem<s16>(gc<u8>(0x8033A60A)));
              }
              else if ( (v81 & 4) != 0 )
              {
                v82 = 124;
                v83 = 13;
                mem<s16>(gc<u8>(0x8033A59C)) = P(v79 + mem<s16>(gc<u8>(0x8033A59E)));
              }
              else if ( (v81 & 2) != 0 )
              {
                v82 = 123;
                v83 = 27;
                mem<s16>(gc<u8>(0x8033A530)) = P(v79 + mem<s16>(gc<u8>(0x8033A532)));
              }
              else
              {
                v82 = 122;
                if ( (j & 1) != 0 )
                {
                  v83 = 27;
                  v84 = mem<s16>(gc<u8>(0x8033A4A6));
                  v85 = v79 + mem<s16>(gc<u8>(0x8033A4C6));
                }
                else
                {
                  v83 = 30;
                  v84 = mem<s16>(gc<u8>(0x8033A4A8));
                  v85 = v79 + mem<s16>(gc<u8>(0x8033A4C8));
                }
                mem<s16>(gc<u8>(0x8033A4A4)) = P(v84);
                mem<s16>(gc<u8>(0x8033A4C4)) = P(v85);
              }
              v79 += v83;
              v86 = 6;
              if ( j < 6 )
                v86 = j;
              b_add_judgment_list2( mem<s16>(v4 + 12), P(mem<u32>(G<s32>(0x805ABDF8) + 614716)), v82, 0, P(v2 + 16), mem<s16>(gc<u8>(0x80317C9C) + 2 * (v86)));
              v78 += 4;
            }
            b_seq_init(P(v2 + 16), P((u8*)(G<s32>(0x805ABDF8) + 1921760)), 1);
            a1 = P((u32)v2[1]);
            v2[1] = (u8)a1 + 1;
            return;
          }
          mem<u16>(G<s32>(0x805ABDF8) + 1900544 + 2 * mem<u32>(v4 + 144) + 21070) = 1;
          b_pl01_act_trg_lv_check(P(mem<u32>(v4 + 43252)));
          v34 = mem<u32>(v4 + 43252);
          if ( !v34 )
          {
            mem<u16>(v4 + 6) = 2;
            mem<u16>(v4 + 8) = 134;
            mem<u16>(v4 + 10) = 0;
            a1 = P((u32)*v2);
            *v2 = (u8)a1 + 1;
            return;
          }
          if ( v34 >= 16 )
            flag_on(1322);
          mem<u32>(G<s32>(0x805ABDF8) + 1921724) = 0;
          mem<u32>(G<s32>(0x805ABDF8) + 1900544 + 4 * mem<u32>(G<s32>(0x805ABDF8) + 614716) + 21184) = 0;
          mem<u32>(G<s32>(0x805ABDF8) + 1921720) = 1;
          mem<u32>(G<s32>(0x805ABDF8) + 1921716) = 3;
          mem<f32>(v4 + 132) = mem<f32>(v5 + 72) + (f32)(mem<f32>(v5 + 204) + mem<f32>(v4 + 204));
          mem<f32>(v4 + 136) = mem<f32>(v4 + 76);
          mem<f32>(v4 + 140) = mem<f32>(v5 + 80);
          b_seq_init(P(v2 + 16), P((u8*)(gc<u8>(0x8032DF54))), 1);
          v35 = mem<s16>(v5 + 2);
          v36 = 1;
          if ( v35 == 117 || v35 == 13 || v35 == 107 || (u16)(v35 - 25) <= 1u || (u16)(v35 - 97) <= 1u || v35 == 32 )
          {
            b_seq_set(P((u8*)(G<s32>(0x805ABDF8) + 1921760)), 1, 17, 101, 1, 0, 0);
          }
          else if ( v35 == 37 || v35 == 62 || v35 == 29 || v35 == 30 )
          {
            b_seq_set(P((u8*)(G<s32>(0x805ABDF8) + 1921760)), 1, 17, 88, 1, 0, 0);
          }
          else
          {
            b_seq_set(P((u8*)(G<s32>(0x805ABDF8) + 1921760)), 1, 17, 100, 1, 0, 0);
          }
          b_seq_set(P((u8*)(G<s32>(0x805ABDF8) + 1921776)), 1, 52, 1, 2, 0, 0);
          b_seq_set(P((u8*)(G<s32>(0x805ABDF8) + 1921792)), 1, 22, 0, 0, 0, 0);
          b_seq_set(P((u8*)(G<s32>(0x805ABDF8) + 1921808)), 1, 43, 1, 0, 0, 0);
          b_seq_set(P((u8*)(G<s32>(0x805ABDF8) + 1921824)), 1, 25, 0, 0, 0, 0);
          b_seq_set(P((u8*)(G<s32>(0x805ABDF8) + 1921840)), 1, 67, 1, 0, 0, 0);
          b_seq_set(P((u8*)(G<s32>(0x805ABDF8) + 1921856)), 1, 26, 37, 1, 0, 0);
          b_seq_set(P((u8*)(G<s32>(0x805ABDF8) + 1921872)), 1, 26, 62, 1, 0, 0);
          b_seq_set(P((u8*)(G<s32>(0x805ABDF8) + 1921888)), 1, 26, 29, 1, 0, 0);
          b_seq_set(P((u8*)(G<s32>(0x805ABDF8) + 1921904)), 1, 26, 30, 1, 0, 0);
          b_seq_set(P((u8*)(G<s32>(0x805ABDF8) + 1921920)), 1, 26, 21, 1, 0, 0);
          v37 = 12;
          b_seq_set(P((u8*)(G<s32>(0x805ABDF8) + 1921936)), 1, 26, 117, 1, 0, 0);
          v38 = v4;
          v39 = 192;
          for ( k = 0; ; ++k )
          {
            v74 = mem<u32>(v4 + 43252);
            if ( k >= v74 )
            {
              v75 = 16 * v37;
              v76 = 0;
              mem<u16>(G<s32>(0x805ABDF8) + 1900544 + 16 * v37 + 21216) = P(v36 + 10 * mem<u16>(v4 + 42800) + 20);
              v77 = P((gc<u8>(0x8032DF54)));
              mem<u16>(G<s32>(0x805ABDF8) + 1900544 + v75 + 21218) = 49;
              mem<u16>(G<s32>(0x805ABDF8) + 1900544 + v75 + 21220) = 0;
              mem<u16>(G<s32>(0x805ABDF8) + 1900544 + v75 + 21222) = -1;
              mem<u16>(G<s32>(0x805ABDF8) + 1900544 + v75 + 21224) = 0;
              mem<u16>(G<s32>(0x805ABDF8) + 1900544 + 16 * (v37 + 1) + 21216) = -1;
              while ( mem<u16>(v77 + (1)) != 31 || mem<u16>(v77 + (2)) != 70 )
              {
                v77 += 8;
                ++v76;
              }
              mem<u16>((gc<u8>(0x8032DF54)) + 2 * (8 * v76 + 3)) = P(v36 + 10 * mem<u16>(v4 + 42800) + 110);
              a1 = P((u32)v2[1]);
              v2[1] = (u8)a1 + 1;
              return;
            }
            if ( k == v74 - 1 )
            {
              v41 = P((u8*)(G<s32>(0x805ABDF8) + v39 + 1921760));
              ++v37;
              v39 += 16;
              b_seq_set(P(v41), v36, 15, 221, 0, 0, 0);
            }
            v42 = mem<u32>(v38 + 43256);
            if ( (v42 & 0x20) != 0 )
            {
              v43 = 44;
              v44 = P((u8*)(G<s32>(0x805ABDF8) + v39 + 1921760));
              v45 = v39 + 16;
              b_seq_set(P(v44), v36, 71, 34, k, 0, 0);
              v46 = P((u8*)(G<s32>(0x805ABDF8) + v45 + 1921760));
              v45 += 16;
              b_seq_set(P(v46), v36, 34, 34, 0, 0, 0);
              v47 = P((u8*)(G<s32>(0x805ABDF8) + v45 + 1921760));
              v45 += 16;
              b_seq_set(P(v47), v36 + 9, 34, 35, 0, 0, 0);
              v48 = P((u8*)(G<s32>(0x805ABDF8) + v45 + 1921760));
              v45 += 16;
              b_seq_set(P(v48), v36 + 20, 34, 36, 0, 0, 0);
              v49 = P((u8*)(G<s32>(0x805ABDF8) + v45 + 1921760));
              v37 += 5;
              v39 = v45 + 16;
              if ( mem<u32>(v4 + 508) == 67 )
                goto LABEL_226;
LABEL_230:
              b_seq_set(P(v49), v36 + 20, 0, 0, 443, 1, 0);
              goto LABEL_249;
            }
            if ( (v42 & 0x10) != 0 )
            {
              v43 = 44;
              v50 = P((u8*)(G<s32>(0x805ABDF8) + v39 + 1921760));
              v51 = v39 + 16;
              b_seq_set(P(v50), v36, 71, 34, k, 0, 0);
              v52 = P((u8*)(G<s32>(0x805ABDF8) + v51 + 1921760));
              v51 += 16;
              b_seq_set(P(v52), v36, 34, 34, 0, 0, 0);
              v53 = P((u8*)(G<s32>(0x805ABDF8) + v51 + 1921760));
              v51 += 16;
              b_seq_set(P(v53), v36 + 9, 34, 35, 0, 0, 0);
              v54 = P((u8*)(G<s32>(0x805ABDF8) + v51 + 1921760));
              v51 += 16;
              b_seq_set(P(v54), v36 + 20, 34, 36, 0, 0, 0);
              v49 = P((u8*)(G<s32>(0x805ABDF8) + v51 + 1921760));
              v37 += 5;
              v39 = v51 + 16;
              if ( mem<u32>(v4 + 508) == 67 )
              {
LABEL_226:
                b_seq_set(P(v49), v36 + 20, 0, 0, 626, 1, 0);
                goto LABEL_249;
              }
              goto LABEL_230;
            }
            if ( (v42 & 8) != 0 )
            {
              v43 = 29;
              v55 = P((u8*)(G<s32>(0x805ABDF8) + v39 + 1921760));
              v56 = v39 + 16;
              b_seq_set(P(v55), v36, 71, 32, k, 0, 0);
              v57 = P((u8*)(G<s32>(0x805ABDF8) + v56 + 1921760));
              v56 += 16;
              b_seq_set(P(v57), v36, 34, 32, 0, 0, 0);
              v58 = P((u8*)(G<s32>(0x805ABDF8) + v56 + 1921760));
              v37 += 3;
              v39 = v56 + 16;
              if ( mem<u32>(v4 + 508) == 67 )
                b_seq_set(P(v58), v36, 0, 0, 626, 1, 0);
              else
                b_seq_set(P(v58), v36, 0, 0, 443, 1, 0);
            }
            else
            {
              if ( (v42 & 4) != 0 )
              {
                v43 = 13;
                v59 = P((u8*)(G<s32>(0x805ABDF8) + v39 + 1921760));
                v60 = v39 + 16;
                b_seq_set(P(v59), v36, 71, 33, k, 0, 0);
                v61 = P((u8*)(G<s32>(0x805ABDF8) + v60 + 1921760));
                v60 += 16;
                b_seq_set(P(v61), v36, 34, 33, 0, 0, 0);
                v62 = P((u8*)(G<s32>(0x805ABDF8) + v60 + 1921760));
                v37 += 3;
                v39 = v60 + 16;
                if ( mem<u32>(v4 + 508) == 67 )
                  goto LABEL_237;
LABEL_245:
                b_seq_set(P(v62), v36, 0, 0, 143, 1, 0);
                goto LABEL_249;
              }
              if ( (v42 & 2) != 0 )
              {
                v43 = 27;
                v63 = P((u8*)(G<s32>(0x805ABDF8) + v39 + 1921760));
                v64 = v39 + 16;
                b_seq_set(P(v63), v36, 71, 31, k, 0, 0);
                v65 = P((u8*)(G<s32>(0x805ABDF8) + v64 + 1921760));
                v64 += 16;
                b_seq_set(P(v65), v36, 34, 31, 0, 0, 0);
                v66 = P((u8*)(G<s32>(0x805ABDF8) + v64 + 1921760));
                v37 += 3;
                v39 = v64 + 16;
                if ( mem<u32>(v4 + 508) == 67 )
                  b_seq_set(P(v66), v36, 0, 0, 625, 1, 0);
                else
                  b_seq_set(P(v66), v36, 0, 0, 144, 1, 0);
              }
              else
              {
                if ( (k & 1) != 0 )
                {
                  v43 = 27;
                  v67 = P((u8*)(G<s32>(0x805ABDF8) + v39 + 1921760));
                  v68 = v39 + 16;
                  b_seq_set(P(v67), v36, 71, 29, k, 0, 0);
                  v69 = P((u8*)(G<s32>(0x805ABDF8) + v68 + 1921760));
                  v68 += 16;
                  b_seq_set(P(v69), v36, 34, 29, 0, 0, 0);
                  v62 = P((u8*)(G<s32>(0x805ABDF8) + v68 + 1921760));
                  v37 += 3;
                  v39 = v68 + 16;
                  if ( mem<u32>(v4 + 508) == 67 )
                  {
LABEL_237:
                    b_seq_set(P(v62), v36, 0, 0, 624, 1, 0);
                    goto LABEL_249;
                  }
                  goto LABEL_245;
                }
                v43 = 30;
                v70 = P((u8*)(G<s32>(0x805ABDF8) + v39 + 1921760));
                v71 = v39 + 16;
                b_seq_set(P(v70), v36, 71, 30, k, 0, 0);
                v72 = P((u8*)(G<s32>(0x805ABDF8) + v71 + 1921760));
                v71 += 16;
                b_seq_set(P(v72), v36, 34, 30, 0, 0, 0);
                v73 = P((u8*)(G<s32>(0x805ABDF8) + v71 + 1921760));
                v37 += 3;
                v39 = v71 + 16;
                if ( mem<u32>(v4 + 508) == 67 )
                  b_seq_set(P(v73), v36, 0, 0, 623, 1, 0);
                else
                  b_seq_set(P(v73), v36, 0, 0, 142, 1, 0);
              }
            }
LABEL_249:
            v36 += v43;
            v38 += 4;
          }
        }
        if ( v33 == 4 )
        {
          if ( mem<u32>(v4 + 43248) && !b_get_judgment_cnt() )
          {
            mem<u32>(G<s32>(0x805ABDF8) + 1921720) = 0;
            mem<u32>(G<s32>(0x805ABDF8) + 1921716) = 0;
            mem<u32>(v4 + 43248) = 0;
            btl_damage( P(mem<u32>(G<s32>(0x805ABDF8) + 614716)), P(mem<u32>(G<s32>(0x805ABDF8) + 1900544 + 4 * mem<u32>(G<s32>(0x805ABDF8) + 614716) + 21184)), 0, 2);
            b_max_damage_check( 1, P(mem<u32>(G<s32>(0x805ABDF8) + 1900544 + 4 * mem<u32>(G<s32>(0x805ABDF8) + 614716) + 21184)));
          }
          if ( !mem<u32>(v4 + 43248) )
          {
            v90 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(G<s32>(0x805ABDF8) + 614716);
            if ( !mem<u32>(v90 + 336) && mem<u16>(v90 + 6) != 2 )
            {
              mem<u16>(v90 + 6) = 2;
              mem<u16>(v90 + 238) |= 0x40u;
              mem<u16>(G<s32>(0x805ABDF8) + 1900544 + 2 * mem<s16>(v90 + 12) + 21070) = 0;
            }
          }
          a1 = P((u32)(v4 + 0x10000));
          if ( !mem<u32>(v4 + 42796) )
          {
            a1 = P((u32)btl_ready_check());
            if ( a1 == (u32)1 )
            {
              a1 = P((u32)(v4 + 0x10000));
              if ( !mem<u32>(v4 + 43248) )
              {
                a1 = P((u32)*v2);
                *v2 = (u8)a1 + 1;
              }
            }
          }
        }
        else
        {
          if ( v33 >= 4 )
            return;
          ++mem<u32>(a1 + 132);
          while ( 1 )
          {
            v88 = b_seq(P(v2 + 16), P(t), mem<s16>(v4 + 12));
            if ( !v88 )
              break;
            if ( mem<u16>(v88 + 2) == 49 )
            {
              ++*v2;
              break;
            }
          }
          if ( mem<u32>(v4 + 43248) && !b_get_judgment_cnt() )
          {
            if ( mem<s32>(gc<u8>(0x804A3814)) < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 1921724)) )
              mem<s32>(gc<u8>(0x804A3814)) = P(mem<u32>(G<s32>(0x805ABDF8) + 1921724));
            if ( mem<s32>(gc<u8>(0x804A3814)) >= 150 )
              check_target_data(31);
            mem<u32>(G<s32>(0x805ABDF8) + 1921720) = 0;
            mem<u32>(G<s32>(0x805ABDF8) + 1921716) = 0;
            mem<u32>(v4 + 43248) = 0;
            btl_damage( P(mem<u32>(G<s32>(0x805ABDF8) + 614716)), P(mem<u32>(G<s32>(0x805ABDF8) + 1900544 + 4 * mem<u32>(G<s32>(0x805ABDF8) + 614716) + 21184)), 0, 2);
            b_max_damage_check( 1, P(mem<u32>(G<s32>(0x805ABDF8) + 1900544 + 4 * mem<u32>(G<s32>(0x805ABDF8) + 614716) + 21184)));
          }
          a1 = P((u32)(v4 + 0x10000));
          if ( !mem<u32>(v4 + 43248) )
          {
            a1 = P(mem<u32>(G<s32>(0x805ABDF8) + 614716));
            v89 = G<s32>(0x805ABDF8) + 43896 * (u32)a1;
            if ( !mem<u32>(v89 + 336) && mem<u16>(v89 + 6) != 2 )
            {
              mem<u16>(v89 + 6) = 2;
              mem<u16>(v89 + 238) |= 0x40u;
              a1 = P((u32)(G<s32>(0x805ABDF8) + 1900544 + 2 * mem<s16>(v89 + 12)));
              mem<u16>(a1 + 21070) = 0;
            }
          }
        }
      }
      return;
    case 8u:
      if ( !mem<u32>(v4 + 42796) )
      {
        mem<u32>(G<s32>(0x805ABDF8) + 616944) = 0;
        mem<u32>(G<s32>(0x805ABDF8) + 616948) = 112;
        mem<u32>(G<s32>(0x805ABDF8) + 616952) = P(mem<s16>(v4 + 12));
        mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
        return kill_task(P(a1));
      }
      return;
    default:
      return;
  }
}

// 800E5890 b_seq_set__FP11BTL_SEQ_TBLiiiiii
s32 b_seq_set(u8* a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7) {
  mem<u16>(a1) = a2;
  at<u16>(a1, 2) = P(a3);
  at<u16>(a1, 4) = P(a4);
  at<u16>(a1, 6) = P(a5);
  at<u16>(a1, 8) = P(a6);
  at<u16>(a1, 10) = P(a7);
  return (s32)a1;
}

// 800E58AC pl00_act_trg_disp__FP13PL00_ACT_WORK
s32 pl00_act_trg_disp(u8* a1) {
    alignas(8) u8 frame_[64] = {};  // original stack layout
    s32& v20 = *reinterpret_cast<s32*>(frame_ + 8);
    s32& v21 = *reinterpret_cast<s32*>(frame_ + 12);
    s32& v22 = *reinterpret_cast<s32*>(frame_ + 16);
    s32& v24 = *reinterpret_cast<s32*>(frame_ + 28);
    s32& v26 = *reinterpret_cast<s32*>(frame_ + 36);
    u32 v1 = 0;
    s32 v3 = 0;
    u32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s16 v7 = 0;
    s32 v8 = 0;
    f64 v9 = 0;
    bool v10 = 0;
    bool v11 = 0;
    f64 v12 = 0;
    u32 v13 = 0;
    u8* v14 = nullptr;
    f32* v15 = nullptr;
    s32 v16 = 0;
    s32 v17 = 0;
    u32 v18 = 0;
    s32 result = 0;

  disp_sprite(80, 36, 268, 0xFFFFFFFF, 18, 4, nullptr);
  disp_sprite(227, 119, 273, 0xFFFFFFFF, 18, 5, nullptr);
  disp_sprite(287, 185, 269, 0xFFFFFFFF, 18, 4, nullptr);
  v3 = at<u32>(a1, 136);
  v4 = mem<s32>(gc<u8>(0x804A2060) + 4 * (0)) / (u32)mem<s32>(gc<u8>(0x80317BD0) + 4 * (v3 / 10));
  v5 = v4 % 3;
  if ( v4 % 3 == 1 )
  {
    v20 = 272;
    v21 = 270;
    v22 = 271;
  }
  else if ( (s32)(v4 % 3) >= 1 )
  {
    if ( v5 < 3 )
    {
      v20 = 271;
      v21 = 272;
      v22 = 270;
    }
  }
  else if ( v5 >= 0 )
  {
    v20 = 270;
    v21 = 271;
    v22 = 272;
  }
  if ( v3 == 100 )
  {
    v1 = -16776961;
  }
  else if ( v3 > 50 )
  {
    if ( v3 <= 99 )
      v1 = -8453889;
  }
  else
  {
    v1 = -65281;
  }
  v6 = 0;
  v7 = 0;
  do
  {
    disp_sprite(405, 165 - v7, *(&v20 + 2 - v6++), v1, 17, 4, nullptr);
    v7 += 10;
  }
  while ( v6 < 3 );
  disp_sprite(391, 179, 267, 0xFFFFFFFF, 18, 4, nullptr);
  v8 = at<u32>(a1, 136);
  if ( v8 == at<u32>(a1, 140) )
  {
    if ( !at<u32>(a1, 204) )
    {
      v9 = (f32)(at<f32>(a1, 200) + 0.06f);
      v10 = v9 > 1.6f;
      v11 = v9 == 1.6f;
      at<f32>(a1, 200) = at<f32>(a1, 200) + 0.06f;
      if ( v10 || v11 )
      {
        at<f32>(a1, 200) = 1.0f;
        at<u32>(a1, 204) = 1;
      }
      v12 = 48.0f;
      v13 = (100 - at<u32>(a1, 140)) | (at<u32>(a1, 140) - 100);
      v14 = P(&a1[(v13 >> 27) & 0x10]);
      v15 = P((f32*)((char*)(gc<u8>(0x80317BFC)) + ((v13 >> 28) & 8)));
      v16 = 3 - (v13 >> 31);
      do
      {
        at<u16>(v14, 162) = 0;
        if ( (v13 & 0x80000000) != 0 )
        {
          v26 = (s32)mem<f32>(v15 + (4));
          at<u16>(v14, 152) = P(v26);
          v24 = (s32)mem<f32>(v15 + (5));
          at<u16>(v14, 154) = P(v24);
        }
        else
        {
          v24 = (s32)mem<f32>(v15);
          at<u16>(v14, 152) = P(v24);
          v26 = (s32)mem<f32>(v15 + (1));
          at<u16>(v14, 154) = P(v26);
        }
        v15 += 2;
        v26 = (s32)(f32)((f32)v12 * at<f32>(a1, 200));
        at<u16>(v14, 156) = P(v26);
        v24 = (s32)(f32)((f32)v12 * at<f32>(a1, 200));
        at<u16>(v14, 158) = P(v24);
        v14 += 16;
        --v16;
      }
      while ( v16 );
    }
  }
  else
  {
    if ( v8 < 10 )
    {
      v17 = -1;
    }
    else
    {
      v17 = v8 / 10;
      v8 %= 10;
    }
    if ( v17 != -1 )
      disp_sprite(461, 149, v17 + 257, 0xFFFFFFFF, 18, 4, nullptr);
    disp_sprite(497, 149, v8 + 257, 0xFFFFFFFF, 18, 4, nullptr);
  }
  at<u16>(a1, 144) = 349;
  at<u16>(a1, 146) = 232;
  v18 = (s32)((u64)(349094941890LL * at<u32>(a1, 136)) >> 32) >> 5;
  at<u16>(a1, 148) = P(v18 + (v18 >> 31) + 349);
  at<u16>(a1, 150) = 300;
  if ( at<u32>(a1, 136) != at<u32>(a1, 140) )
    { disp_sprite(349, 232, 274, 0xFFFFFFFF, 18, 6, P(a1 + 144)); return 0; }
  result = (s32)&G<u8>(0x804A0000);
  if ( (mem<s32>(gc<u8>(0x804A2060) + 4 * (0)) & 4) != 0 )
    { disp_sprite(349, 232, 274, 0xFFFFFFFF, 18, 6, P(a1 + 144)); return 0; }
  return result;
}

// 800E5CD8 pl00_act_trg__FP7task_st
void pl00_act_trg(task_st* t) {
    u8* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    u8* v7 = nullptr;
    u32 v8 = 0;
    u32 v9 = 0;
    u32 v10 = 0;
    u8* v11 = nullptr;
    u8* v12 = nullptr;
    u8* v13 = nullptr;
    s16 v14 = 0;
    u8* v15 = nullptr;
    u8* v16 = nullptr;
    u32 v17 = 0;
    s16 v18 = 0;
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
    s32 i = 0;
    s32 v37 = 0;
    s32 v38 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = P(a1 + 24);
  v3 = (s8)mem<u8>(a1 + 24);
  v4 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(a1 + 140);
  if ( v3 == 3 )
  {
    if ( (g_pad[0].held & 0x100) != 0 )
    {
      ++mem<u32>(a1 + 160);
      v19 = mem<u32>(a1 + 164);
      if ( (s32)(at<u32>(v2, 136)) > v19 )
        at<u32>(v2, 136) = P(v19);
      at<u32>(v2, 128) = P(at<u32>(v2, 136));
    }
    else
    {
      b_stream_start(238);
      if ( mem<u16>(G<s32>(0x805ABDF8) + 131688) )
        mem<u16>(G<s32>(0x805ABDF8) + 0x1D5254) = 1;
      if ( mem<u16>(G<s32>(0x805ABDF8) + 175584) )
        mem<u16>(G<s32>(0x805ABDF8) + 0x1D5256) = 1;
      if ( mem<u16>(G<s32>(0x805ABDF8) + 219480) )
        mem<u16>(G<s32>(0x805ABDF8) + 0x1D5258) = 1;
      if ( mem<u16>(G<s32>(0x805ABDF8) + 263376) )
        mem<u16>(G<s32>(0x805ABDF8) + 0x1D525A) = 1;
      mem<u32>(v4 + 42824) -= at<u32>(v2, 136);
      mem<u32>(v4 + 43248) = P(at<u32>(v2, 136));
      at<u32>(v2, 128) = -1;
      ++*v2;
    }
    { pl00_act_trg_disp(P(v2)); return; }
  }
  if ( v3 >= 3 )
  {
    if ( v3 == 5 )
    {
      if ( !mem<u32>(v4 + 42796) )
      {
        mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
        return kill_task(P(a1));
      }
    }
    else if ( v3 < 5 )
    {
      ++mem<u32>(a1 + 132);
      while ( 1 )
      {
        v31 = b_seq(P(v2 + 16), P(t), mem<s16>(v4 + 12));
        if ( !v31 )
          break;
        v20 = mem<s16>(v31 + 2);
        if ( v20 == 71 )
        {
          v21 = mem<s16>(v31 + 4);
          if ( v21 == 3 )
          {
            v22 = 131688;
            mem<u32>(G<s32>(0x805ABDF8) + 614720) = 0;
            v23 = 3;
            v24 = 2;
            do
            {
              v25 = G<s32>(0x805ABDF8);
              if ( (mem<u16>(G<s32>(0x805ABDF8) + v22) & 0x10) == 0 && mem<u16>(G<s32>(0x805ABDF8) + v22) )
              {
                v26 = mem<u32>(G<s32>(0x805ABDF8) + 614720);
                mem<u32>(G<s32>(0x805ABDF8) + 614720) = P(v26 + 1);
                mem<u32>(v25 + 4 * v26 + 614724) = P(v23);
              }
              v27 = G<s32>(0x805ABDF8);
              v28 = v22 + 43896;
              v29 = v23 + 1;
              if ( (mem<u16>(G<s32>(0x805ABDF8) + v28) & 0x10) == 0 && mem<u16>(G<s32>(0x805ABDF8) + v28) )
              {
                v30 = mem<u32>(G<s32>(0x805ABDF8) + 614720);
                mem<u32>(G<s32>(0x805ABDF8) + 614720) = P(v30 + 1);
                mem<u32>(v27 + 4 * v30 + 614724) = P(v29);
              }
              v23 = v29 + 1;
              v22 = v28 + 43896;
              --v24;
            }
            while ( v24 );
            mem<u16>(v4 + 6) = 2;
            mem<u16>(v4 + 8) = 111;
            mem<u16>(v4 + 10) = 0;
            mem<u32>(G<s32>(0x805ABDF8) + 616944) = P(mem<s16>(v4 + 10));
            mem<u32>(G<s32>(0x805ABDF8) + 616948) = P(mem<s16>(v4 + 8));
            mem<u32>(G<s32>(0x805ABDF8) + 616952) = P(mem<s16>(v4 + 12));
          }
          else if ( v21 == 2 )
          {
            at<u32>(v2, 132) = 1;
            at<u16>(v2, 162) = -1;
            at<u16>(v2, 178) = -1;
            at<u16>(v2, 194) = -1;
          }
        }
        else if ( v20 == 49 )
        {
          ++*v2;
          break;
        }
      }
      v32 = 0;
      v33 = 0;
      while ( v32 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
      {
        v34 = mem<u32>(G<s32>(0x805ABDF8) + v33 + 614724);
        if ( v34 >= 3 && b_get_judgment_cnt2(v34) )
          mem<u32>(G<s32>(0x805ABDF8) + 1921708) = 1;
        v33 += 4;
        ++v32;
      }
      v35 = 0;
      for ( i = 0; ; i += 4 )
      {
        a1 = P((u32)(G<s32>(0x805ABDF8) + 589824));
        if ( v35 >= (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
          break;
        v37 = mem<u32>(G<s32>(0x805ABDF8) + i + 614724);
        if ( v37 >= 3 )
        {
          if ( mem<u32>(G<s32>(0x805ABDF8) + 1921708) )
          {
            if ( !b_get_judgment_cnt2(v37) )
            {
              v38 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(G<s32>(0x805ABDF8) + i + 614724);
              if ( !mem<u32>(v38 + 336) && mem<u16>(v38 + 6) != 2 )
              {
                mem<u16>(v38 + 6) = 2;
                mem<u16>(v38 + 238) |= 0x40u;
                mem<u16>(G<s32>(0x805ABDF8) + 2 * mem<s16>(v38 + 12) + 1921614) = 0;
              }
            }
          }
        }
        ++v35;
      }
    }
  }
  else
  {
    if ( v3 != 1 )
    {
      if ( v3 < 1 )
      {
        if ( v3 >= 0 )
        {
          v5 = mem<u32>(v4 + 584);
          if ( v5 == 1 )
          {
            mem<u32>(a1) = reinterpret_cast<u32>(&pl07_act_trg);
            return;
          }
          else if ( v5 == 2 )
          {
            mem<u32>(a1) = reinterpret_cast<u32>(&pl08_act_trg);
            return;
          }
          else
          {
            mem<u32>(G<s32>(0x805ABDF8) + 614720) = 1;
            mem<u32>(G<s32>(0x805ABDF8) + 614724) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716));
            mem<u32>(a1 + 164) = P(mem<u32>(v4 + 42824));
            mem<u32>(a1 + 160) = 0;
            b_seq_init(P(a1 + 40), P((gc<u8>(0x80332E24))), 1);
            at<f32>(v2, 200) = 1.0f;
            at<u32>(v2, 204) = 0;
            v6 = (100 - at<u32>(v2, 140)) | (at<u32>(v2, 140) - 100);
            v7 = P(&v2[((u32)v6 >> 27) & 0x10]);
            v8 = 3 - ((u32)v6 >> 31);
            v9 = v8 >> 3;
            if ( !(v8 >> 3) )
              goto LABEL_17;
            do
            {
              at<u16>(v7, 162) = 1;
              at<u16>(v7, 164) = 0;
              at<u16>(v7, 178) = 1;
              at<u16>(v7, 180) = 0;
              at<u16>(v7, 194) = 1;
              at<u16>(v7, 196) = 0;
              at<u16>(v7, 210) = 1;
              at<u16>(v7, 212) = 0;
              at<u16>(v7, 226) = 1;
              at<u16>(v7, 228) = 0;
              at<u16>(v7, 242) = 1;
              at<u16>(v7, 244) = 0;
              at<u16>(v7, 258) = 1;
              at<u16>(v7, 260) = 0;
              at<u16>(v7, 274) = 1;
              at<u16>(v7, 276) = 0;
              v7 += 128;
              --v9;
            }
            while ( v9 );
            v8 &= 7u;
            if ( v8 )
            {
LABEL_17:
              v10 = v8;
              do
              {
                at<u16>(v7, 162) = 1;
                at<u16>(v7, 164) = 0;
                v7 += 16;
                --v10;
              }
              while ( v10 );
            }
            if ( v6 < 0 )
            {
              v14 = at<u32>(v2, 140) / 10 + 257;
              v15 = P((u8*)make_task(at_sprite, P(t), P(t->at<u32>(20) + 1)) + 24);
              gc_memset(P(v15), 0, 124);
              mem<u32>(v15 + 112) = P(v2 + 168);
              mem<u16>(v15 + 122) = P(v14);
              mem<u16>(v15 + 116) = 100;
              v16 = P(t);
              mem<u16>(v15 + 118) = 18;
              mem<u16>(v15 + 120) = 4;
              v17 = t->at<u32>(20) + 1;
              v18 = at<u32>(v2, 140) % 10 + 257;
              v13 = P((u8*)make_task(at_sprite, P(v16), v17) + 24);
              gc_memset(P(v13), 0, 124);
              mem<u32>(v13 + 112) = P(v2 + 184);
              mem<u16>(v13 + 122) = P(v18);
            }
            else
            {
              v11 = P((u8*)make_task(at_sprite, P(t), P(t->at<u32>(20) + 1)) + 24);
              gc_memset(P(v11), 0, 124);
              mem<u32>(v11 + 112) = P(v2 + 152);
              mem<u16>(v11 + 122) = 258;
              mem<u16>(v11 + 116) = 100;
              mem<u16>(v11 + 118) = 18;
              mem<u16>(v11 + 120) = 4;
              v12 = P((u8*)make_task(at_sprite, P(t), P(t->at<u32>(20) + 1)) + 24);
              gc_memset(P(v12), 0, 124);
              mem<u32>(v12 + 112) = P(v2 + 168);
              mem<u16>(v12 + 122) = 257;
              mem<u16>(v12 + 116) = 100;
              mem<u16>(v12 + 118) = 18;
              mem<u16>(v12 + 120) = 4;
              v13 = P((u8*)make_task(at_sprite, P(t), P(t->at<u32>(20) + 1)) + 24);
              gc_memset(P(v13), 0, 124);
              mem<u32>(v13 + 112) = P(v2 + 184);
              mem<u16>(v13 + 122) = 257;
            }
            mem<u16>(v13 + 116) = 100;
            mem<u16>(v13 + 118) = 18;
            mem<u16>(v13 + 120) = 4;
            b_stream_start(210);
            a1 = P((u32)*v2);
            *v2 = (u8)a1 + 1;
          }
        }
        return;
      }
      if ( (g_pad[0].trig & 0x100) != 0 )
      {
        Se_On(0, 137, 0);
        make_efc(371, P(v4 + 156), P(v2 + 128), P(v4 + 42600), P(t), 0.0f, 0.0f, 0.0f, 1.0f);
        at<u32>(v2, 128) = 0;
        at<u32>(v2, 136) = 1;
        ++*v2;
      }
      { pl00_act_trg_disp(P(v2)); return; }
    }
    ++mem<u32>(a1 + 132);
    while ( 1 )
    {
      a1 = P((u32)b_seq(P(v2 + 16), P(t), mem<s16>(v4 + 12)));
      if ( !a1 )
        break;
      if ( mem<u16>(a1 + 2) == 71 )
      {
        if ( mem<u16>(a1 + 4) == 1 )
        {
          ++*v2;
        }
        else if ( !mem<u16>(a1 + 4) )
        {
          at<u32>(v2, 132) = 0;
          make_at_line(mem<s16>(v4 + 2), P((s32*)v2 + 33));
        }
      }
    }
  }
  return;
}
