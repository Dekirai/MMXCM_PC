// scl_efc.o: draft translation, see work/tools/dec2cpp.py.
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

// 8003E398 kankyou_oto__FP7task_st
void kankyou_oto(task_st* t) {
    s32 result = 0;

  if ( !t->at<u8>(24) )
  {
    result = (s32)&g_frameCount;
    if ( g_gameMode == 4 )
      return;
    Se_On(0, t->at<s16>(42), 0);
    ++t->at<u8>(24);
  }
  if ( g_pauseCount )
    { Se_Change(0, 494, 0, 64, 64); return; }
  else
    { Se_Change(0, 494, 110, 64, 64); return; }
}

// 8003E458 s0306_d62__FP7task_st
void s0306_d62(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    f64 v17 = 0;
    f64 v18 = 0;
    f64 v19 = 0;
    f64 v20 = 0;
    f64 v21 = 0;
    f64 v23 = 0;
    f64 v24 = 0;
    f64 v25 = 0;
    s32 v26 = 0;
    s32 v27 = 0;
    f64 v28 = 0;
    f64 v29 = 0;
    f64 v30 = 0;
    f64 v31 = 0;
    f64 v32 = 0;
    f64 v34 = 0;
    f64 v35 = 0;
    f64 v36 = 0;
    s32 v37 = 0;
    s32 v38 = 0;
    f64 v39 = 0;
    f64 v40 = 0;
    f64 v41 = 0;
    f64 v42 = 0;
    f64 v43 = 0;
    f64 v45 = 0;
    f64 v46 = 0;
    f64 v47 = 0;
    s32 v48 = 0;
    s32 v49 = 0;
    f64 v50 = 0;
    f64 v51 = 0;
    f64 v52 = 0;
    f64 v53 = 0;
    f64 v54 = 0;
    f64 v56 = 0;
    f64 v57 = 0;
    f64 v58 = 0;
    s32 v59 = 0;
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
    f64 v73 = 0;
    f64 v74 = 0;
    f64 v75 = 0;

  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      v59 = t->at<s16>(42);
      if ( v59 == 3 || v59 == 5 )
      {
        if ( mem<s16>(t->at<u32>(56) + 12) < 30 )
        {
          ++t->at<u32>(36);
          t->at<f32>(44) = t->at<f32>(44) + t->at<f32>(72);
          t->at<f32>(48) = t->at<f32>(48) + t->at<f32>(76);
          t->at<f32>(52) = t->at<f32>(52) + t->at<f32>(80);
        }
      }
      else
      {
        ++t->at<u32>(36);
        t->at<u16>(86) -= 218;
        t->at<f32>(44) = t->at<f32>(44) + t->at<f32>(72);
        t->at<f32>(48) = t->at<f32>(48) + t->at<f32>(76);
        t->at<f32>(52) = t->at<f32>(52) + t->at<f32>(80);
      }
      if ( t->at<u32>(36) > t->at<u32>(32) )
      {
        t->at<f32>(44) = t->at<f32>(60);
        t->at<f32>(48) = t->at<f32>(64);
        t->at<f32>(52) = t->at<f32>(68);
        t->at<u32>(36) = 0;
      }
    }
    else if ( !t->at<u8>(24) )
    {
      v2 = t->at<s16>(42);
      if ( (u16)v2 )
      {
        switch ( v2 )
        {
          case 1:
            { u64 id_ = name2id("d64"); v3 = (u32)(id_ >> 32); v4 = (u32)id_; }
            t->at<u32>(92) = P(v4);
            t->at<u32>(88) = P(v3);
            t->at<u32>(56) = P(alloc_chr_info(mem<u64>(&t->at<u8>(88))));
            mem<u16>(t->at<u32>(56) + 8) = 0;
            mem<u16>(t->at<u32>(56) + 12) = 0;
            mem<u16>(t->at<u32>(56) + 14) = 1;
            set_chr_anim(P(t->at<u32>(56)));
            v5 = 32000.0f;
            v6 = 23000.0f;
            t->at<f32>(60) = 32000.0f;
            v7 = -45000.0f;
            t->at<f32>(44) = v5;
            v8 = 57000.0f;
            t->at<f32>(64) = v6;
            v9 = 28000.0f;
            t->at<f32>(48) = v6;
            t->at<f32>(68) = v7;
            t->at<f32>(52) = v7;
            t->at<u16>(84) = P(get_atan2( (f32)(t->at<f32>(44) - (f32)v8), (f32)(t->at<f32>(52) - (f32)v9)));
            t->at<u32>(32) = 900;
            v10 = 57000.0f;
            t->at<u32>(36) = 0;
            v12 = (f32)((f32)v10 - t->at<f32>(44));
            v13 = -23000.0f;
            v61 = t->at<u32>(32) ^ 0x80000000;
            v14 = 28000.0f;
            t->at<f32>(72) = (f32)v12 / (f32)((f64)(s32)(t->at<u32>(32)));
            v66 = t->at<u32>(32) ^ 0x80000000;
            t->at<f32>(76) = (f32)((f32)v13 - t->at<f32>(48)) / (f32)((f64)(s32)(t->at<u32>(32)));
            v71 = t->at<u32>(32) ^ 0x80000000;
            t->at<f32>(80) = (f32)((f32)v14 - t->at<f32>(52)) / (f32)((f64)(s32)(t->at<u32>(32)));
            t->at<u8>(24) = 1;
            break;
          case 2:
            { u64 id_ = name2id("d64"); v15 = (u32)(id_ >> 32); v16 = (u32)id_; }
            t->at<u32>(92) = P(v16);
            t->at<u32>(88) = P(v15);
            t->at<u32>(56) = P(alloc_chr_info(mem<u64>(&t->at<u8>(88))));
            mem<u16>(t->at<u32>(56) + 8) = 0;
            mem<u16>(t->at<u32>(56) + 12) = 0;
            mem<u16>(t->at<u32>(56) + 14) = 1;
            set_chr_anim(P(t->at<u32>(56)));
            v17 = 60000.0f;
            t->at<u16>(84) = 0;
            v18 = 25000.0f;
            t->at<f32>(60) = v17;
            v19 = -12000.0f;
            t->at<f32>(44) = v17;
            v20 = 12000.0f;
            t->at<f32>(64) = v18;
            t->at<f32>(48) = v18;
            t->at<f32>(68) = v19;
            t->at<f32>(52) = v19;
            t->at<u16>(84) = P(get_atan2( (f32)((f32)v17 + t->at<f32>(44)), (f32)((f32)v20 + t->at<f32>(52))));
            t->at<u32>(32) = 480;
            v21 = -60000.0f;
            t->at<u32>(36) = 0;
            v23 = (f32)((f32)v21 - t->at<f32>(44));
            v24 = 25000.0f;
            v72 = t->at<u32>(32) ^ 0x80000000;
            v25 = -12000.0f;
            t->at<f32>(72) = (f32)v23 / (f32)((f64)(s32)(t->at<u32>(32)));
            v67 = t->at<u32>(32) ^ 0x80000000;
            t->at<f32>(76) = (f32)((f32)v24 - t->at<f32>(48)) / (f32)((f64)(s32)(t->at<u32>(32)));
            v62 = t->at<u32>(32) ^ 0x80000000;
            t->at<f32>(80) = (f32)((f32)v25 - t->at<f32>(52)) / (f32)((f64)(s32)(t->at<u32>(32)));
            t->at<u8>(24) = 1;
            break;
          case 3:
            { u64 id_ = name2id("d65"); v26 = (u32)(id_ >> 32); v27 = (u32)id_; }
            t->at<u32>(92) = P(v27);
            t->at<u32>(88) = P(v26);
            t->at<u32>(56) = P(alloc_chr_info(mem<u64>(&t->at<u8>(88))));
            mem<u16>(t->at<u32>(56) + 8) = 0;
            mem<u16>(t->at<u32>(56) + 12) = 0;
            mem<u16>(t->at<u32>(56) + 14) = 1;
            set_chr_anim(P(t->at<u32>(56)));
            v28 = 5000.0f;
            t->at<u16>(84) = 0;
            v29 = 15000.0f;
            t->at<f32>(60) = v28;
            v30 = 12000.0f;
            t->at<f32>(44) = v28;
            v31 = 30000.0f;
            t->at<f32>(64) = v29;
            t->at<f32>(48) = v29;
            t->at<f32>(68) = v30;
            t->at<f32>(52) = v30;
            t->at<u16>(84) = P(get_atan2( (f32)(t->at<f32>(44) - (f32)v28), (f32)((f32)v31 + t->at<f32>(52))));
            t->at<u32>(32) = 480;
            v32 = 5000.0f;
            t->at<u32>(36) = 0;
            v34 = (f32)((f32)v32 - t->at<f32>(44));
            v35 = 15000.0f;
            v73 = t->at<u32>(32) ^ 0x80000000;
            v36 = -30000.0f;
            t->at<f32>(72) = (f32)v34 / (f32)((f64)(s32)(t->at<u32>(32)));
            v68 = t->at<u32>(32) ^ 0x80000000;
            t->at<f32>(76) = (f32)((f32)v35 - t->at<f32>(48)) / (f32)((f64)(s32)(t->at<u32>(32)));
            v63 = t->at<u32>(32) ^ 0x80000000;
            t->at<f32>(80) = (f32)((f32)v36 - t->at<f32>(52)) / (f32)((f64)(s32)(t->at<u32>(32)));
            t->at<u32>(32) = 1920;
            t->at<u8>(24) = 1;
            break;
          case 4:
            { u64 id_ = name2id("d64"); v37 = (u32)(id_ >> 32); v38 = (u32)id_; }
            t->at<u32>(92) = P(v38);
            t->at<u32>(88) = P(v37);
            t->at<u32>(56) = P(alloc_chr_info(mem<u64>(&t->at<u8>(88))));
            mem<u16>(t->at<u32>(56) + 8) = 0;
            mem<u16>(t->at<u32>(56) + 12) = 0;
            mem<u16>(t->at<u32>(56) + 14) = 1;
            set_chr_anim(P(t->at<u32>(56)));
            v39 = -24000.0f;
            t->at<u16>(84) = 0;
            v40 = 25000.0f;
            t->at<f32>(60) = v39;
            v41 = 10000.0f;
            t->at<f32>(44) = v39;
            v42 = 100000.0f;
            t->at<f32>(64) = v40;
            t->at<f32>(48) = v40;
            t->at<f32>(68) = v41;
            t->at<f32>(52) = v41;
            t->at<u16>(84) = P(get_atan2( (f32)(t->at<f32>(44) - (f32)v42), (f32)(t->at<f32>(52) - (f32)v41)));
            t->at<u32>(32) = 480;
            v43 = 100000.0f;
            t->at<u32>(36) = 0;
            v45 = (f32)((f32)v43 - t->at<f32>(44));
            v46 = 25000.0f;
            v74 = t->at<u32>(32) ^ 0x80000000;
            v47 = 10000.0f;
            t->at<f32>(72) = (f32)v45 / (f32)((f64)(s32)(t->at<u32>(32)));
            v69 = t->at<u32>(32) ^ 0x80000000;
            t->at<f32>(76) = (f32)((f32)v46 - t->at<f32>(48)) / (f32)((f64)(s32)(t->at<u32>(32)));
            v64 = t->at<u32>(32) ^ 0x80000000;
            t->at<f32>(80) = (f32)((f32)v47 - t->at<f32>(52)) / (f32)((f64)(s32)(t->at<u32>(32)));
            t->at<u8>(24) = 1;
            break;
          case 5:
            { u64 id_ = name2id("d65"); v48 = (u32)(id_ >> 32); v49 = (u32)id_; }
            t->at<u32>(92) = P(v49);
            t->at<u32>(88) = P(v48);
            t->at<u32>(56) = P(alloc_chr_info(mem<u64>(&t->at<u8>(88))));
            mem<u16>(t->at<u32>(56) + 8) = 0;
            mem<u16>(t->at<u32>(56) + 12) = 0;
            mem<u16>(t->at<u32>(56) + 14) = 1;
            set_chr_anim(P(t->at<u32>(56)));
            v50 = 3000.0f;
            t->at<u16>(84) = 0;
            v51 = 19000.0f;
            t->at<f32>(60) = v50;
            v52 = 30000.0f;
            t->at<f32>(44) = v50;
            v53 = 23000.0f;
            t->at<f32>(64) = v51;
            t->at<f32>(48) = v51;
            t->at<f32>(68) = v52;
            t->at<f32>(52) = v52;
            t->at<u16>(84) = P(get_atan2( (f32)(t->at<f32>(44) - (f32)v50), (f32)((f32)v53 + t->at<f32>(52))));
            t->at<u32>(32) = 300;
            v54 = 3000.0f;
            t->at<u32>(36) = 0;
            v56 = (f32)((f32)v54 - t->at<f32>(44));
            v57 = 19000.0f;
            v75 = t->at<u32>(32) ^ 0x80000000;
            v58 = -23000.0f;
            t->at<f32>(72) = (f32)v56 / (f32)((f64)(s32)(t->at<u32>(32)));
            v70 = t->at<u32>(32) ^ 0x80000000;
            t->at<f32>(76) = (f32)((f32)v57 - t->at<f32>(48)) / (f32)((f64)(s32)(t->at<u32>(32)));
            v65 = t->at<u32>(32) ^ 0x80000000;
            t->at<f32>(80) = (f32)((f32)v58 - t->at<f32>(52)) / (f32)((f64)(s32)(t->at<u32>(32)));
            t->at<u8>(24) = 1;
            break;
        }
      }
    }
    do_chr_anim(P(t->at<u32>(56)));
  }
  unit_matrix(P(&t->at<u8>(96)));
  rot_z_matrix(t->at<u16>(86), P(&t->at<u8>(96)));
  rot_y_matrix(t->at<u16>(84), P(&t->at<u8>(96)));
  trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(96)));
  return disp_eob( P(&t->at<u8>(96)), P((u8*)(t->at<u32>(56) + 3864)), mem<u64>(&t->at<u8>(88)), 0xFFFFFFFF, 17, 13);
}

// 8003EC40 s1010_panel__FP7task_st
void s1010_panel(task_st* t) {
    f64 v2 = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  if ( mem<u8>(a1 + 24) == 1 )
  {
    v2 = -11000.0f;
    mem<u32>(a1 + 104) = 4;
    v3 = 0.0f;
    mem<u32>(a1 + 108) = 4;
    v4 = -3000.0f;
    mem<u32>(a1 + 112) = 4;
    v5 = 4000.0f;
    mem<u32>(a1 + 116) = 4;
    a1 = P((u32)check_on(v2, v3, v4, v5));
    if ( a1 )
    {
      t->at<u32>(104) = 3;
    }
    else
    {
      a1 = P((u32)check_on(3000.0f, 0.0f, 11000.0f, 4000.0f));
      if ( a1 )
      {
        t->at<u32>(108) = 3;
      }
      else
      {
        a1 = P((u32)check_on(3000.0f, 16000.0f, 11000.0f, 20000.0f));
        if ( a1 )
        {
          t->at<u32>(112) = 3;
        }
        else
        {
          a1 = P((u32)check_on(-11000.0f, 16000.0f, -3000.0f, 20000.0f));
          if ( a1 )
            t->at<u32>(116) = 3;
        }
      }
    }
  }
  else if ( !mem<u8>(a1 + 24) )
  {
    mem<u32>(a1 + 104) = 1;
    mem<u32>(a1 + 108) = 1;
    mem<u32>(a1 + 112) = 1;
    mem<u32>(a1 + 116) = 1;
    if ( !check_flag(1216) )
      make_efc(534, 0, P(&t->at<u8>(104)), 0, P(t), 0.0f, 0.0f, 0.0f, 1.0f);
    if ( !check_flag(1217) )
      make_efc(535, 0, P(&t->at<u8>(108)), 0, P(t), 0.0f, 0.0f, 0.0f, 1.0f);
    if ( !check_flag(1219) )
      make_efc(536, 0, P(&t->at<u8>(112)), 0, P(t), 0.0f, 0.0f, 0.0f, 1.0f);
    if ( !check_flag(1218) )
      make_efc(537, 0, P(&t->at<u8>(116)), 0, P(t), 0.0f, 0.0f, 0.0f, 1.0f);
    ++t->at<u8>(24);
  }
  return;
}

// 8003EE3C s1019_boss_efc__FP7task_st
void s1019_boss_efc(task_st* t) {
    s32 result = 0;
    u8* v3 = nullptr;
    u64 v4 = 0;
    u64 v5 = 0;
    u64 v6 = 0;
    u64 v7 = 0;
    u64 v8 = 0;
    u8* v9 = nullptr;
    s32 i = 0;
    u64 v11 = 0;
    u64 v12 = 0;

  v3 = P(&t->at<u8>(24));
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( *v3 == 1 )
    {
      result = at<s16>(v3, 18);
      if ( (u16)result )
      {
        if ( result == 1 || result == 2 )
          return do_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v3) + 92)));
      }
      else
      {
        return do_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v3) + 40)));
      }
    }
    else if ( !*v3 )
    {
      clg_floor_check(at<f32>(v3, 20), at<f32>(v3, 28), P((f32*)v3 + 6), nullptr, nullptr);
      unit_matrix(P(v3 + 232));
      rot_y_matrix(0x8000, P(v3 + 232));
      trans_matrix(at<f32>(v3, 20), at<f32>(v3, 24), at<f32>(v3, 28), P(v3 + 232));
      at<u32>(v3, 32) = 1;
      result = at<s16>(v3, 18);
      if ( (u16)result )
      {
        if ( result == 1 )
        {
          result = check_flag(1207);
          if ( !result )
          {
            v5 = name2id("f1a");
            at<u32>(v3, 92) = P(alloc_chr_info(v5));
            v6 = name2id("B_MJED00");
            at<u32>(v3, 96) = P(alloc_chr_info(v6));
            v7 = name2id("B_MJED01");
            at<u32>(v3, 100) = P(alloc_chr_info(v7));
            v8 = name2id("B_MJED02");
            at<u32>(v3, 104) = P(alloc_chr_info(v8));
            mem<u16>(at<u32>(v3, 92) + 8) = 0;
            mem<u16>(at<u32>(v3, 92) + 12) = 0;
            mem<u16>(at<u32>(v3, 92) + 14) = 1;
            set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v3) + 92)));
            v9 = P(v3);
            for ( i = 0; i < 3; ++i )
            {
              mem<u16>(at<u32>(v9, 96) + 8) = 0;
              mem<u32>(at<u32>(v9, 96) + 12) = 1;
              set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v9) + 96)));
              v9 += 4;
            }
            make_efc(235, P(v3 + 232), P(v3 + 32), P(v3 + 44), P(t), 0.0f, 0.0f, 0.0f, 1.0f);
            make_efc(236, P(v3 + 232), P(v3 + 32), P(v3 + 44), P(t), 0.0f, 0.0f, 0.0f, 1.0f);
            make_efc(237, P(v3 + 232), P(v3 + 32), P(v3 + 44), P(t), 0.0f, 0.0f, 0.0f, 1.0f);
            result = *v3;
            *v3 = result + 1;
          }
        }
        else if ( result == 2 )
        {
          result = check_flag(1206);
          if ( !result )
          {
            v11 = name2id("fe1");
            at<u32>(v3, 92) = P(alloc_chr_info(v11));
            mem<u16>(at<u32>(v3, 92) + 8) = 0;
            mem<u16>(at<u32>(v3, 92) + 12) = 0;
            mem<u16>(at<u32>(v3, 92) + 14) = 1;
            set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v3) + 92)));
            v12 = name2id("B_MAHD02");
            at<u32>(v3, 100) = P(alloc_chr_info(v12));
            mem<u16>(at<u32>(v3, 100) + 8) = 0;
            mem<u16>(at<u32>(v3, 100) + 12) = 0;
            mem<u16>(at<u32>(v3, 100) + 14) = 1;
            set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v3) + 100)));
            make_efc(531, P(v3 + 232), P(v3 + 32), P(v3 + 44), P(t), 0.0f, 0.0f, 0.0f, 1.0f);
            result = *v3;
            *v3 = result + 1;
          }
        }
      }
      else
      {
        result = check_flag(1208);
        if ( !result )
        {
          v4 = name2id("fe2");
          at<u32>(v3, 40) = P(alloc_chr_info(v4));
          mem<u16>(at<u32>(v3, 40) + 8) = 0;
          mem<u16>(at<u32>(v3, 40) + 12) = 0;
          mem<u16>(at<u32>(v3, 40) + 14) = 1;
          set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v3) + 40)));
          make_efc( 210, P(v3 + 232), P(v3 + 32), P(at<u32>(v3, 40)), P(t), 0.0f, 0.0f, 0.0f, 1.0f);
          result = *v3;
          *v3 = result + 1;
        }
      }
    }
  }
  return;
}

// 8003F1C0 s07_jamming__FP7task_st
void s07_jamming(task_st* t) {
    alignas(8) u8 frame_[80] = {};  // original stack layout
    f32& v23 = *reinterpret_cast<f32*>(frame_ + 8);
    f32& v24 = *reinterpret_cast<f32*>(frame_ + 12);
    f32& v25 = *reinterpret_cast<f32*>(frame_ + 16);
    f64& v26 = *reinterpret_cast<f64*>(frame_ + 24);
    s64& v27 = *reinterpret_cast<s64*>(frame_ + 32);
    s64& v28 = *reinterpret_cast<s64*>(frame_ + 40);
    f64& v29 = *reinterpret_cast<f64*>(frame_ + 48);
    f64& v30 = *reinterpret_cast<f64*>(frame_ + 56);
    s64& v31 = *reinterpret_cast<s64*>(frame_ + 64);
    s16 v2 = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    s32 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    s32 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    s16 v11 = 0;
    f64 v12 = 0;
    s32 v13 = 0;
    s16 v14 = 0;
    f64 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    f64 v19 = 0;
    f64 v20 = 0;
    u64 v21 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v26 = (s32)mem<f32>(a1 + 48);
  v2 = loword(v26);
  if ( !loword(v26) && ((a1 = (u32)&g_frameCount, g_sclCur == 10) || g_sclNext == 10) || (s16)(v26) == 1 && ((a1 = (u32)&g_frameCount, g_sclCur == 2) || g_sclNext == 2) || (s16)(v26) == 2 && ((a1 = (u32)&g_frameCount, g_sclCur == 8) || g_sclNext == 8) || (s16)(v26) == 3 && ((a1 = (u32)&g_frameCount, !g_sclCur) || !g_sclNext) )
  {
    if ( g_pauseCount )
    {
      v25 = 500000.0f;
      v24 = 500000.0f;
      v23 = 500000.0f;
    }
    else
    {
      v23 = t->at<f32>(44);
      v24 = t->at<f32>(48) - 2000.0f;
      v25 = t->at<f32>(52);
      if ( !t->at<u8>(24) )
      {
        unit_matrix(P(&t->at<u8>(56)));
        rot_y_matrix((t->at<u16>(42) + 2) << 14, P(&t->at<u8>(56)));
        trans_matrix(t->at<f32>(44), 0.0f, t->at<f32>(52), P(&t->at<u8>(56)));
        v3 = 0.0f;
        v4 = -1200.0f;
        t->at<f32>(120) = 0.0f;
        t->at<f32>(124) = v3;
        t->at<f32>(128) = v4;
        rot_trans_vect(P(&t->at<u8>(120)), P(&t->at<u8>(120)), P(&t->at<u8>(56)));
        v26 = ((rand() % 360) << 16) ^ 0x80000000;
        v27 = (s32)(((f64)(s32)(((rand() % 360) << 16))) / 360.0);
        t->at<u16>(104) = P(v27);
        v28 = (rand() % 100) ^ 0x80000000 | 0x4330000000000000LL;
        t->at<f32>(112) = 1.0 + (f32)((f32)((f64)(s32)((rand() % 100))) / 100.0f);
        v5 = rand();
        v6 = 0.0f;
        v7 = -1200.0f;
        t->at<u16>(108) = P(v5 % 10 + 20);
        t->at<f32>(132) = v6;
        t->at<f32>(136) = v6;
        t->at<f32>(140) = v7;
        rot_trans_vect(P(&t->at<u8>(132)), P(&t->at<u8>(132)), P(&t->at<u8>(56)));
        v29 = ((rand() % 360) << 16) ^ 0x80000000;
        v30 = (s32)(((f64)(s32)(((rand() % 360) << 16))) / 360.0);
        t->at<u16>(106) = P(loword(v30));
        v31 = (rand() % 100) ^ 0x80000000 | 0x4330000000000000LL;
        t->at<f32>(116) = 1.0 + (f32)((f32)((f64)(s32)((rand() % 100))) / 100.0f);
        v8 = rand();
        v9 = 3000.0f;
        v10 = 1.0f;
        t->at<u16>(110) = P(v8 % 10 + 31);
        t->at<u32>(144) = 4;
        make_efc( 417, 0, 0, P(&t->at<u8>(144)), P(t), t->at<f32>(120), (f32)(t->at<f32>(124) - (f32)v9), t->at<f32>(128), v10);
        if ( v2 == 2 )
        {
          Se_On(0, 634, 0);
          Se_PanChange(0, 634, P(&v23));
        }
        else if ( v2 >= 2 )
        {
          if ( v2 < 4 )
          {
            Se_On(0, 635, 0);
            Se_PanChange(0, 635, P(&v23));
          }
        }
        else if ( v2 )
        {
          if ( v2 >= 0 )
          {
            Se_On(0, 633, 0);
            Se_PanChange(0, 633, P(&v23));
          }
        }
        else
        {
          Se_On(0, 605, 0);
          Se_PanChange(0, 605, P(&v23));
        }
        ++t->at<u8>(24);
      }
      if ( (mem<s32>(gc<u8>(0x804A2060) + 4 * (0)) & 1) != 0 )
      {
        v11 = t->at<u16>(108) + 1;
        t->at<u16>(108) = P(v11);
        if ( v11 > 30 )
        {
          v31 = rnd(400) ^ 0x80000000;
          t->at<f32>(120) = (f64)(s32)(rnd(400));
          v30 = rnd(200) ^ 0x80000000;
          v12 = -1200.0f;
          t->at<f32>(124) = (f64)(s32)(rnd(200));
          t->at<f32>(128) = v12;
          rot_trans_vect(P(&t->at<u8>(120)), P(&t->at<u8>(120)), P(&t->at<u8>(56)));
          t->at<u16>(108) = 20;
          v13 = rand();
          v29 = ((v13 % 360) << 16) ^ 0x80000000;
          v28 = (s32)(((f64)(s32)(((v13 % 360) << 16))) / 360.0);
          t->at<u16>(104) = P(v28);
          v27 = (rand() % 100) ^ 0x80000000 | 0x4330000000000000LL;
          t->at<f32>(112) = 1.0 + (f32)((f32)((f64)(s32)((rand() % 100))) / 100.0f);
        }
        v14 = t->at<u16>(110) + 1;
        t->at<u16>(110) = P(v14);
        if ( v14 > 40 )
        {
          v31 = rnd(400) ^ 0x80000000;
          t->at<f32>(132) = (f64)(s32)(rnd(400));
          v30 = rnd(200) ^ 0x80000000;
          v15 = -1200.0f;
          t->at<f32>(136) = (f64)(s32)(rnd(200));
          t->at<f32>(140) = v15;
          rot_trans_vect(P(&t->at<u8>(132)), P(&t->at<u8>(132)), P(&t->at<u8>(56)));
          t->at<u16>(110) = 31;
          v16 = rand();
          v29 = ((v16 % 360) << 16) ^ 0x80000000;
          v28 = (s32)(((f64)(s32)(((v16 % 360) << 16))) / 360.0);
          t->at<u16>(106) = P(v28);
          v27 = (rand() % 100) ^ 0x80000000 | 0x4330000000000000LL;
          t->at<f32>(116) = 0.5 + (f32)((f32)((f64)(s32)((rand() % 100))) / 100.0f);
        }
      }
      v17 = t->at<u32>(32);
      t->at<u32>(32) = P(v17 - 1);
      if ( v17 - 1 < 0 )
      {
        v18 = rand();
        v19 = 5.0f;
        v20 = 3000.0f;
        t->at<u32>(32) = P(v18 % 60 + 60);
        make_efc( 0, 0, 0, 0, P(t), t->at<f32>(120), (f32)(t->at<f32>(124) - (f32)v20), t->at<f32>(128), (f32)(t->at<f32>(112) / (f32)v19));
        Se_On(0, 604, 0);
      }
    }
    if ( !(mem<s32>(gc<u8>(0x804A2060) + 4 * (0)) % 0xAu) )
    {
      if ( v2 == 2 )
      {
        Se_PanChange(0, 634, P(&v23));
      }
      else if ( v2 >= 2 )
      {
        if ( v2 < 4 )
          Se_PanChange(0, 635, P(&v23));
      }
      else if ( v2 )
      {
        if ( v2 >= 0 )
          Se_PanChange(0, 633, P(&v23));
      }
      else
      {
        Se_PanChange(0, 605, P(&v23));
      }
    }
    v21 = name2id("s0798");
    disp_mdl(P(&t->at<u8>(56)), v21, 0, 0, 0);
    disp_sprite3d2( t->at<f32>(120), (f32)(t->at<f32>(124) - 3000.0f), t->at<f32>(128), 0, t->at<u16>(104), 10, t->at<u16>(108), 1.0f, 1.0f, 0x64FF9BFFu);
    return disp_sprite3d2( t->at<f32>(132), (f32)(t->at<f32>(136) - 3000.0f), t->at<f32>(140), 0, t->at<u16>(106), 10, t->at<u16>(110), 1.0f, 1.0f, 0x64FF9BFFu);
  }
  return;
}

// 8003FA90 s0706_teki__FP7task_st
void s0706_teki(task_st* t) {
    f64 v2 = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  if ( mem<u8>(a1 + 24) == 1 )
  {
    make_efc(136, P(a1 + 56), 0, 0, P(a1), 0.0f, 0.0f, 0.0f, 1.0f);
    Stream_Start(507);
    t->at<u32>(32) = 0;
    ++t->at<u8>(24);
  }
  else if ( !mem<u8>(a1 + 24) )
  {
    mem<u32>(a1 + 32) = 0;
    a1 = P((u32)&g_frameCount);
    if ( g_scenario == 7 )
    {
      if ( check_flag(1045) )
      {
        flag_off(1045);
        v2 = 19000.0f;
        t->at<f32>(44) = 21000.0f;
        t->at<f32>(52) = v2;
        clg_floor_check(t->at<f32>(44), t->at<f32>(52), P(&t->at<u8>(48)), nullptr, nullptr);
        unit_matrix(P(&t->at<u8>(56)));
        trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(56)));
        ++t->at<u8>(24);
      }
      else if ( check_flag(1046) )
      {
        flag_off(1046);
        v3 = -21000.0f;
        t->at<f32>(44) = -34000.0f;
        t->at<f32>(52) = v3;
        clg_floor_check(t->at<f32>(44), t->at<f32>(52), P(&t->at<u8>(48)), nullptr, nullptr);
        unit_matrix(P(&t->at<u8>(56)));
        trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(56)));
        ++t->at<u8>(24);
      }
      else
      {
        a1 = P((u32)check_flag(1047));
        if ( a1 )
        {
          flag_off(1047);
          v4 = -18000.0f;
          t->at<f32>(44) = 21000.0f;
          t->at<f32>(52) = v4;
          clg_floor_check(t->at<f32>(44), t->at<f32>(52), P(&t->at<u8>(48)), nullptr, nullptr);
          unit_matrix(P(&t->at<u8>(56)));
          trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(56)));
          ++t->at<u8>(24);
        }
      }
    }
  }
  return;
}

// 8003FC7C s10_colo__FP7task_st
void s10_colo(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    u64 v4 = 0;
    f64 v6 = 0;
    f64 v7 = 0;

  if ( !t->at<u8>(24) )
  {
    t->at<f32>(44) = mem<f32>((u32)((gc<u8>(0x802C3414))) + 4 * (4 * t->at<s16>(42) + 1));
    t->at<f32>(48) = mem<f32>((u32)((gc<u8>(0x802C3414))) + 4 * (4 * t->at<s16>(42) + 2));
    t->at<f32>(52) = mem<f32>((u32)((gc<u8>(0x802C3414))) + 4 * (4 * t->at<s16>(42) + 3));
    t->at<u16>(56) = P(mem<u16>((u32)((gc<u8>(0x802C3414))) + 2 * (8 * t->at<s16>(42))));
    ++t->at<u8>(24);
  }
  v2 = 1800 * G<s32>(0x805ABCD4) / 30000;
  if ( t->at<f32>(44) <= (f64)0.0f )
  {
    v7 = (v2 << 16) ^ 0x80000000;
    v3 = -(s32)(((f64)(s32)((v2 << 16))) / 360.0);
  }
  else
  {
    v6 = (v2 << 16) ^ 0x80000000;
    v3 = (s32)(((f64)(s32)((v2 << 16))) / 360.0);
  }
  t->at<u16>(58) = P(v3);
  unit_matrix(P(&t->at<u8>(60)));
  rot_z_matrix(t->at<u16>(58), P(&t->at<u8>(60)));
  rot_y_matrix(t->at<u16>(56), P(&t->at<u8>(60)));
  trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(60)));
  v4 = name2id("s10m05");
  return disp_mdl(P(&t->at<u8>(60)), v4, 0, 0, 0);
}

// 8003FE24 s10_elev__FP7task_st
void s10_elev(task_st* t) {
    s8 v2 = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    s32 v7 = 0;
    u64 v8 = 0;
    u64 v9 = 0;
    u64 v11 = 0;
    u64 v12 = 0;
    u64 v13 = 0;
    f64 v14 = 0;

  v2 = t->at<u8>(24);
  if ( v2 == 1 )
  {
    if ( g_gameMode == 4 && g_gameFrames == 70 )
      t->at<u8>(24) = P(v2 + 1);
  }
  else if ( v2 >= 1 )
  {
    if ( v2 < 3 )
    {
      if ( g_gameMode2 == 103 )
      {
        v5 = 1000.0f;
        t->at<f32>(56) = (f32)(4.0f * t->at<f32>(60)) + t->at<f32>(56);
        if ( t->at<f32>(56) >= v5 )
          t->at<f32>(56) = v5;
      }
      else
      {
        v6 = 100.0f;
        t->at<f32>(56) = t->at<f32>(56) + t->at<f32>(60);
        if ( t->at<f32>(56) >= v6 )
          t->at<f32>(56) = v6;
      }
      if ( g_gameMode2 == 99 || (u32)(g_gameMode2 - 100) <= 1 || g_gameMode2 == 102 )
        t->at<f32>(48) = t->at<f32>(48) - t->at<f32>(56);
      else
        t->at<f32>(48) = t->at<f32>(48) + t->at<f32>(56);
      v14 = ((s32)t->at<f32>(48) % 30000) ^ 0x80000000;
      t->at<f32>(48) = (f64)(s32)(((s32)t->at<f32>(48) % 30000));
    }
  }
  else if ( v2 >= 0 )
  {
    v3 = 0.0f;
    v4 = 0.5f;
    t->at<f32>(48) = 0.0f;
    t->at<f32>(56) = v3;
    t->at<f32>(60) = v4;
    ++t->at<u8>(24);
  }
  G<s32>(0x805ABCD4) = P((s32)t->at<f32>(48));
  unit_matrix(P(&t->at<u8>(64)));
  trans_matrix(0.0f, t->at<f32>(48), 0.0f, P(&t->at<u8>(64)));
  unit_matrix(P(&t->at<u8>(112)));
  trans_matrix(0.0f, (f32)(t->at<f32>(48) - 30000.0f), 0.0f, P(&t->at<u8>(112)));
  v7 = t->at<s16>(42);
  if ( (u16)v7 )
  {
    if ( v7 == 1 )
    {
      v11 = name2id("s1017_1");
      disp_mdl(P(&t->at<u8>(64)), v11, 0, 0, 0);
      v12 = name2id("s1017_1");
    }
    else
    {
      v13 = name2id("s1018_1");
      disp_mdl(P(&t->at<u8>(64)), v13, 0, 0, 0);
      v12 = name2id("s1018_1");
    }
    return disp_mdl(P(&t->at<u8>(112)), v12, 0, 0, 0);
  }
  else
  {
    v8 = name2id("s1006_1");
    disp_mdl(P(&t->at<u8>(64)), v8, 0, 0, 0);
    v9 = name2id("s1006_1");
    return disp_mdl(P(&t->at<u8>(112)), v9, 0, 0, 0);
  }
}

// 80040110 s0706_in__FP7task_st
void s0706_in(task_st* t) {
    alignas(8) u8 frame_[32] = {};  // original stack layout
    f32 (&v6)[3] = *reinterpret_cast<f32 (*)[3]>(frame_ + 16);
    u64 v2 = 0;
    u64 v3 = 0;
    u64 v4 = 0;

  if ( !t->at<u8>(24) )
  {
    clg_floor_check(0.0f, -38000.0f, P(v6), nullptr, P(&t->at<u8>(156)));
    ++t->at<u8>(24);
  }
  unit_matrix(P(&t->at<u8>(56)));
  rot_y_matrix(0x8000, P(&t->at<u8>(56)));
  trans_matrix(0.0f, 3990.0f, -38000.0f, P(&t->at<u8>(56)));
  v2 = name2id("k10_00");
  disp_mdl2(P(&t->at<u8>(56)), v2, P(t->at<u32>(156)), 3, 17, 0, 0.0f, 0.0f, 0);
  t->at<u16>(152) += 364;
  unit_matrix(P(&t->at<u8>(104)));
  rot_y_matrix(t->at<u16>(152), P(&t->at<u8>(104)));
  trans_matrix(0.0f, 3990.0f, -38000.0f, P(&t->at<u8>(104)));
  v3 = name2id("k10_01");
  disp_mdl(P(&t->at<u8>(104)), v3, 0, 0, 0);
  v4 = name2id("k10_01");
  return disp_mdl2(P(&t->at<u8>(104)), v4, P(t->at<u32>(156)), 3, 17, 0, 0.0f, 0.0f, 0);
}

// 8004025C s0611_door__FP7task_st
void s0611_door(task_st* t) {
    s16 v6 = 0;
    s16 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s64 v10 = 0;
    s64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    u64 v16 = 0;
    u64 v17 = 0;
    u64 v18 = 0;
    u64 v19 = 0;
    u64 v20 = 0;
    u64 v21 = 0;
    u64 v22 = 0;
    u64 v23 = 0;
    s32 result = 0;
    u64 v25 = 0;
    u64 v26 = 0;
    u64 v27 = 0;
    u64 v28 = 0;
    f64 v33 = 0;

  if ( !t->at<u8>(24) )
  {
    t->at<u16>(200) = 0;
    t->at<u16>(202) = 8;
    t->at<u16>(204) = P(check_flag(957));
    t->at<u16>(206) = P(check_flag(956));
    t->at<u16>(208) = P(check_flag(958));
    ++t->at<u8>(24);
  }
  if ( t->at<u8>(24) == 1 )
  {
    if ( check_flag(957) && !t->at<u16>(204) )
    {
      make_efc(49, 0, P(&t->at<u8>(40)), 0, P(t), 0.0f, -3500.0f, -27700.0f, 1.0f);
      Se_On(0, 7, 0);
      t->at<u16>(204) = 1;
    }
    if ( check_flag(956) && !t->at<u16>(206) )
    {
      make_efc(49, 0, P(&t->at<u8>(40)), 0, P(t), 0.0f, -4700.0f, -27700.0f, 1.0f);
      Se_On(0, 7, 0);
      t->at<u16>(206) = 1;
    }
    if ( check_flag(958) && !t->at<u16>(208) )
    {
      make_efc(49, 0, P(&t->at<u8>(40)), 0, P(t), 0.0f, -2300.0f, -27700.0f, 1.0f);
      Se_On(0, 7, 0);
      t->at<u16>(208) = 1;
    }
  }
  if ( (mem<s32>(gc<u8>(0x804A2060) + 4 * (0)) & 1) != 0 )
  {
    v6 = t->at<u16>(200) + 1;
    t->at<u16>(200) = P(v6);
    if ( v6 > 15 )
      t->at<u16>(200) = 0;
    v7 = t->at<u16>(202) + 1;
    t->at<u16>(202) = P(v7);
    if ( v7 > 15 )
      t->at<u16>(202) = 0;
  }
  v8 = t->at<s16>(200);
  v9 = t->at<s16>(202);
  v10 = (s64)t->at<s16>(200) << 30;
  v11 = (s64)t->at<s16>(202) << 30;
  v33 = (rol32(v10 - ((u32)v8 >> 31), 2) + ((u32)v8 >> 31)) ^ 0x80000000;
  v12 = (f32)((f32)((f64)(s32)((rol32(v10 - ((u32)v8 >> 31), 2) + ((u32)v8 >> 31)))) * 0.25f);
  v13 = (f32)((f32)((f64)(s32)(((u32)((u64)(v10) >> 32) + (v8 < 0 && (v8 & 3) != 0)))) * 0.25f);
  v14 = (f32)((f32)((f64)(s32)((rol32(v11 - ((u32)v9 >> 31), 2) + ((u32)v9 >> 31)))) * 0.25f);
  v15 = (f32)((f32)((f64)(s32)(((u32)((u64)(v11) >> 32) + (v9 < 0 && (v9 & 3) != 0)))) * 0.25f);
  unit_matrix(P(&t->at<u8>(56)));
  trans_matrix(0.0f, -3500.0f, -27700.0f, P(&t->at<u8>(56)));
  unit_matrix(P(&t->at<u8>(104)));
  trans_matrix(0.0f, -2300.0f, -27700.0f, P(&t->at<u8>(104)));
  unit_matrix(P(&t->at<u8>(152)));
  trans_matrix(0.0f, -4700.0f, -27700.0f, P(&t->at<u8>(152)));
  if ( !check_flag(957) )
  {
    v16 = name2id("ELDOOR00");
    disp_mdl2(P(&t->at<u8>(56)), v16, 0xFF0A0032, 3, 20, 0, 0.0f, 0.0f, 0);
    v17 = name2id("ELDOOR01");
    disp_mdl2(P(&t->at<u8>(56)), v17, 0xFF0A0028, 3, 20, 0, 0.0f, 0.0f, 0);
    v18 = name2id("ELDOOR04");
    disp_mdl2(P(&t->at<u8>(56)), v18, 0xFFFFFFFF, 3, 20, 0, v12, v13, 0);
    v19 = name2id("ELDOOR05");
    disp_mdl2(P(&t->at<u8>(56)), v19, 0xFFFFFFFF, 3, 20, 0, v14, v15, 0);
  }
  if ( !check_flag(956) )
  {
    v20 = name2id("ELDOOR00");
    disp_mdl2(P(&t->at<u8>(152)), v20, 0x64780032u, 3, 20, 0, 0.0f, 0.0f, 0);
    v21 = name2id("ELDOOR01");
    disp_mdl2(P(&t->at<u8>(152)), v21, 0x64780028u, 3, 20, 0, 0.0f, 0.0f, 0);
    v22 = name2id("ELDOOR02");
    disp_mdl2(P(&t->at<u8>(56)), v22, 0xC8E6FFFF, 3, 20, 0, v12, v13, 0);
    v23 = name2id("ELDOOR03");
    disp_mdl2(P(&t->at<u8>(56)), v23, 0xC8E6FFFF, 3, 20, 0, v12, v13, 0);
  }
  result = check_flag(958);
  if ( !result )
  {
    v25 = name2id("ELDOOR00");
    disp_mdl2(P(&t->at<u8>(104)), v25, 0xAFF32u, 3, 20, 0, 0.0f, 0.0f, 0);
    v26 = name2id("ELDOOR01");
    disp_mdl2(P(&t->at<u8>(104)), v26, 0xAFF28u, 3, 20, 0, 0.0f, 0.0f, 0);
    v27 = name2id("ELDOOR06");
    disp_mdl2(P(&t->at<u8>(56)), v27, 0xFFFFFFFF, 3, 20, 0, v12, v13, 0);
    v28 = name2id("ELDOOR07");
    disp_mdl2(P(&t->at<u8>(56)), v28, 0xFFFFFFFF, 3, 20, 0, v12, v13, 0);
  }
  return;
}

// 80040880 conveyor_se__FP7task_st
void conveyor_se(task_st* t) {
    alignas(8) u8 frame_[64] = {};  // original stack layout
    f32& v5 = *reinterpret_cast<f32*>(frame_ + 8);
    f32& v6 = *reinterpret_cast<f32*>(frame_ + 12);
    f32& v7 = *reinterpret_cast<f32*>(frame_ + 16);
    f32& v8 = *reinterpret_cast<f32*>(frame_ + 20);
    f32& v9 = *reinterpret_cast<f32*>(frame_ + 24);
    f32& v10 = *reinterpret_cast<f32*>(frame_ + 28);
    f32& v11 = *reinterpret_cast<f32*>(frame_ + 32);
    f32& v12 = *reinterpret_cast<f32*>(frame_ + 36);
    f32& v13 = *reinterpret_cast<f32*>(frame_ + 40);
    u8* result = nullptr;
    s32 j = 0;
    s32 i = 0;

  result = P((s32)&g_frameCount);
  if ( g_pauseCount )
  {
    v7 = 500000.0f;
    v6 = 500000.0f;
    v5 = 500000.0f;
    v10 = 500000.0f;
    v9 = 500000.0f;
    v8 = 500000.0f;
    v13 = 500000.0f;
    v12 = 500000.0f;
    v11 = 500000.0f;
  }
  else
  {
    result = P((s32)&g_plMode);
    v7 = g_plZ;
    v6 = g_eyeY;
    v9 = g_eyeY;
    v12 = g_eyeY;
    v5 = g_plX - 5000.0f;
    v8 = 5000.0f + g_plX;
    v10 = g_plZ;
    v11 = g_plX;
    v13 = g_plZ - 5000.0f;
  }
  if ( t->at<u8>(24) == 1 )
  {
    for ( i = 0; i < 3; ++i )
      result = P((u8*)Se_PanChange(0, (s16)(i + 122), P(&v5)));
  }
  else if ( !t->at<u8>(24) )
  {
    for ( j = 0; j < 3; ++j )
    {
      Se_On(0, (s16)(j + 122), 0);
      Se_PanChange(0, (s16)(j + 122), P(&v5));
    }
    ++t->at<u8>(24);
  }
  return;
}

// 800409CC doorlight__FP7task_st
void doorlight(task_st* t) {
    s32 v2 = 0;
    s16 v3 = 0;
    u32 v4 = 0;
    s32 result = 0;
    u64 v6 = 0;
    u64 v7 = 0;
    u64 v8 = 0;
    u64 v9 = 0;

  if ( !t->at<u8>(24) )
  {
    switch ( t->at<u16>(42) )
    {
      case 0:
        t->at<u32>(108) = -16776961;
        t->at<u16>(106) = 0x4000;
        break;
      case 1:
        t->at<u32>(108) = -16776961;
        t->at<u16>(106) = 0;
        break;
      case 2:
        t->at<u32>(108) = -16776961;
        t->at<u16>(106) = -16384;
        break;
      case 3:
        t->at<u32>(108) = -16776961;
        t->at<u16>(106) = 0x8000;
        break;
      case 4:
        t->at<u32>(108) = 0xFFFF;
        t->at<u16>(106) = 0x4000;
        break;
      case 5:
        t->at<u32>(108) = 0xFFFF;
        t->at<u16>(106) = 0;
        break;
      case 6:
        t->at<u32>(108) = 0xFFFF;
        t->at<u16>(106) = -16384;
        break;
      case 7:
        t->at<u32>(108) = 0xFFFF;
        t->at<u16>(106) = 0x8000;
        break;
      default:
        break;
    }
    t->at<u16>(104) = 0;
    ++t->at<u8>(24);
  }
  ++t->at<u16>(104);
  t->at<s16>(104) %= 120;
  v2 = t->at<s16>(104);
  v3 = 60 - (v2 - 60);
  if ( v2 <= 60 )
    v3 = t->at<u16>(104);
  v4 = set_rgba(P(t->at<u32>(108)), v3);
  unit_matrix(P(&t->at<u8>(56)));
  rot_y_matrix(t->at<u16>(106), P(&t->at<u8>(56)));
  trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(56)));
  result = (s32)&g_frameCount;
  switch ( g_stage )
  {
    case 1:
      v6 = name2id("s01d04_1");
      return disp_mdl2(P(&t->at<u8>(56)), v6, v4, 3, 20, 0, 0.0f, 0.0f, 0);
    case 4:
      if ( g_area == 14 )
        v7 = name2id("s04d01_1");
      else
        v7 = name2id("s04d01_4");
      return disp_mdl2(P(&t->at<u8>(56)), v7, v4, 3, 20, 0, 0.0f, 0.0f, 0);
    case 9:
      v8 = name2id("s09d1_6");
      return disp_mdl2(P(&t->at<u8>(56)), v8, v4, 3, 20, 0, 0.0f, 0.0f, 0);
    case 10:
      v9 = name2id("s10d14_4");
      return disp_mdl2(P(&t->at<u8>(56)), v9, v4, 3, 20, 0, 0.0f, 0.0f, 0);
  }
  return;
}

// 80040D14 s0203_stopper__FP7task_st
void s0203_stopper(task_st* t) {
    s32 result = 0;
    u64 v3 = 0;
    u64 v4 = 0;
    u64 v5 = 0;

  result = t->at<s16>(42);
  if ( (u16)result )
  {
    if ( result == 1 )
    {
      result = (s32)&g_frameCount;
      if ( g_scenario >= 3 )
      {
        unit_matrix(P(&t->at<u8>(56)));
        v4 = name2id("k38");
        return disp_mdl(P(&t->at<u8>(56)), v4, 0, 0, -1);
      }
    }
    else if ( result == 2 )
    {
      result = (s32)&g_frameCount;
      if ( g_scenario >= 3 )
      {
        result = check_flag(368);
        if ( !result )
        {
          unit_matrix(P(&t->at<u8>(56)));
          v5 = name2id("k37");
          return disp_mdl(P(&t->at<u8>(56)), v5, 0, 0, -1);
        }
      }
    }
  }
  else
  {
    result = check_flag(364);
    if ( !result )
    {
      unit_matrix(P(&t->at<u8>(56)));
      trans_matrix(0.0f, -10.0f, 0.0f, P(&t->at<u8>(56)));
      v3 = name2id("s02m28");
      return disp_mdl(P(&t->at<u8>(56)), v3, 0, 0, -1);
    }
  }
  return;
}

// 80040E40 s0907_12345__FP7task_st
void s0907_12345(task_st* t) {
    s16 v1 = 0;
    s16 v2 = 0;
    s32 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    f64 v16 = 0;
    f64 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    f64 v21 = 0;
    bool v22 = 0;
    s16 v23 = 0;
    s16 v24 = 0;
    s16 v25 = 0;
    s32 v27 = 0;
    s16 v28 = 0;
    s16 v29 = 0;
    s16 v30 = 0;
    s32 v32 = 0;
    s32 v33 = 0;
    f64 v34 = 0;
    bool v35 = 0;
    s32 v36 = 0;
    u64 v37 = 0;
    u64 v38 = 0;
    u64 v39 = 0;
    u64 v40 = 0;
    s32 result = 0;
    u64 v42 = 0;
    f64 v43 = 0;
    f64 v44 = 0;
    f64 v45 = 0;
    f64 v46 = 0;
    f64 v47 = 0;
    f64 v48 = 0;

  v1 = 0;
  v2 = 0;
  if ( g_pauseCount )
    goto LABEL_79;
  v4 = (s8)t->at<u8>(24);
  if ( v4 == 2 )
  {
    if ( check_flag(1196) || check_flag(1197) )
    {
      Se_On(0, 607, 0);
      t->at<u32>(76) = -13083137;
      t->at<u32>(32) = 0;
      t->at<u16>(62) = 1;
      ++t->at<u8>(24);
    }
  }
  else
  {
    if ( v4 < 2 )
    {
      if ( t->at<u8>(24) )
      {
        if ( v4 >= 0 && (g_sclCur == 2 || g_sclNext == 2) )
        {
          if ( check_flag(1198) )
          {
            v20 = t->at<u32>(32) + 1;
            t->at<u32>(32) = P(v20);
            if ( v20 >= 30 )
            {
              if ( t->at<u32>(32) == 30 )
                Se_On(0, 530, 0);
              v21 = 0.0f;
              v22 = (f32)(t->at<f32>(68) + 20.0f) > (f64)0.0f;
              t->at<f32>(68) = t->at<f32>(68) + 20.0f;
              if ( v22 )
              {
                t->at<f32>(68) = v21;
                t->at<u16>(60) = 1;
                ++t->at<u8>(24);
              }
            }
          }
          else
          {
            v14 = (s8)t->at<u8>(25);
            if ( v14 == 2 )
            {
              v18 = t->at<u32>(32) + 1;
              t->at<u32>(32) = P(v18);
              if ( v18 <= 60 )
              {
                if ( t->at<u32>(32) == 60 )
                  Se_On(0, 530, 0);
              }
              else if ( t->at<f32>(68) >= (f64)0.0f )
              {
                t->at<f32>(68) = 0.0f;
                t->at<u32>(32) = 0;
                ++t->at<u8>(25);
              }
              else
              {
                t->at<f32>(68) = t->at<f32>(68) + 10.0f;
              }
            }
            else if ( v14 >= 2 )
            {
              if ( v14 < 4 )
              {
                v19 = t->at<u32>(32) + 1;
                t->at<u32>(32) = P(v19);
                if ( v19 < 60 )
                {
                  if ( t->at<u32>(32) == 30 )
                    t->at<u16>(60) = 1;
                }
                else
                {
                  g_plMode = 0;
                  g_plStep = 0;
                  t->at<u16>(62) = 0;
                  flag_on(1198);
                  ++t->at<u8>(24);
                }
              }
            }
            else if ( t->at<u8>(25) )
            {
              if ( v14 >= 0 )
              {
                if ( t->at<f32>(72) <= (f64)0.0f )
                {
                  Se_Off(0, 606);
                  v17 = 0.0f;
                  t->at<f32>(68) = -600.0f;
                  t->at<f32>(72) = v17;
                  t->at<u32>(32) = 0;
                  ++t->at<u8>(25);
                }
                else
                {
                  v16 = 30.0f;
                  t->at<f32>(68) = t->at<f32>(68) - 30.0f;
                  t->at<f32>(72) = t->at<f32>(72) - (f32)v16;
                }
              }
            }
            else
            {
              g_plMode = 2;
              g_plStep = 0;
              t->at<u16>(62) = 1;
              v15 = t->at<u32>(32) + 1;
              t->at<u32>(32) = P(v15);
              if ( v15 > 60 )
              {
                Se_On(0, 606, 0);
                ++t->at<u8>(25);
              }
            }
            eventeye_on( 0, 2070.0f, -2150.0f, 4600.0f, 200.0f, -1650.0f, -150.0f, 55);
          }
        }
      }
      else
      {
        t->at<u8>(25) = 0;
        t->at<u16>(56) = 0;
        t->at<u16>(58) = 0;
        t->at<u32>(32) = 0;
        t->at<u32>(36) = 0;
        t->at<u16>(60) = 0;
        t->at<u16>(62) = 0;
        t->at<u32>(64) = 1;
        t->at<u32>(76) = 1098407423;
        if ( check_flag(1198) )
        {
          v5 = 0.0f;
          t->at<f32>(68) = -600.0f;
        }
        else
        {
          v5 = 8900.0f;
          t->at<f32>(68) = 8300.0f;
        }
        t->at<f32>(72) = v5;
        t->at<u32>(272) = 2;
        v6 = -2500.0f;
        t->at<u32>(276) = 0;
        v7 = -500.0f;
        t->at<f32>(280) = v6;
        v8 = -1500.0f;
        t->at<f32>(284) = v7;
        v9 = 500.0f;
        t->at<f32>(288) = v8;
        t->at<f32>(292) = v9;
        entry_clg_rect(P(&t->at<u8>(272)));
        t->at<u32>(296) = 2;
        v10 = 1500.0f;
        t->at<u32>(300) = 0;
        v11 = -500.0f;
        t->at<f32>(304) = v10;
        v12 = 2500.0f;
        t->at<f32>(308) = v11;
        v13 = 500.0f;
        t->at<f32>(312) = v12;
        t->at<f32>(316) = v13;
        entry_clg_rect(P(&t->at<u8>(296)));
        ++t->at<u8>(24);
      }
      goto LABEL_79;
    }
    if ( v4 == 4 )
    {
      if ( !t->at<u32>(36) )
        Se_On(0, 608, 0);
      v36 = t->at<u32>(36) + 1;
      t->at<u32>(36) = P(v36);
      if ( v36 < 30 )
      {
        if ( t->at<s32>(36) < 10 )
        {
          v1 = rand() % 80;
          v2 = (s16)rand() % 80;
        }
      }
      else
      {
        if ( static_cast<u16>(t->at<u32>(64) >> 16) == 1 )
        {
          t->at<u16>(62) = 0;
          flag_off(1196);
          flag_off(1197);
        }
        else
        {
          Se_On(0, 607, 0);
        }
        t->at<u32>(36) = 0;
        t->at<u8>(24) = 3;
      }
    }
    else
    {
      if ( v4 >= 4 )
        goto LABEL_79;
      if ( check_flag(1196) )
      {
        v23 = t->at<u16>(58) - 1;
        t->at<u16>(58) = P(v23);
        if ( v23 <= -72 )
          t->at<u16>(58) = -72;
        v24 = t->at<u16>(56);
        v25 = t->at<u16>(58);
        t->at<u16>(56) = P(v24 + v25);
        v43 = (2949120 * static_cast<s16>(t->at<u32>(64) >> 0)) ^ 0x80000000;
        if ( (s16)(v24 + v25) < -(s16)(s32)(((f64)(s32)((2949120 * static_cast<s16>(t->at<u32>(64) >> 0)))) / 360.0) )
        {
          ++t->at<u8>(24);
          Se_Off(0, 607);
          v27 = static_cast<s16>(t->at<u32>(64) >> 0);
          t->at<u32>(64) = static_cast<u32>((t->at<u32>(64) & ~(0xFFFFu << 0)) | ((static_cast<u32>(static_cast<u16>(P(v27 + 1))) & 0xFFFFu) << 0));
          if ( v27 == 3 )
          {
            t->at<u16>(56) = 24576;
            t->at<u32>(64) = static_cast<u32>((t->at<u32>(64) & ~(0xFFFFu << 16)) | ((static_cast<u32>(static_cast<u16>(1)) & 0xFFFFu) << 16));
          }
          else
          {
            t->at<u16>(58) = 0;
          }
        }
LABEL_55:
        v2 = (s16)rand() % 50;
        goto LABEL_79;
      }
      if ( check_flag(1197) )
      {
        v28 = t->at<u16>(58) + 1;
        t->at<u16>(58) = P(v28);
        if ( v28 >= 72 )
          t->at<u16>(58) = 72;
        v29 = t->at<u16>(56);
        v30 = t->at<u16>(58);
        t->at<u16>(56) = P(v29 + v30);
        v45 = (2949120 * static_cast<s16>(t->at<u32>(64) >> 0)) ^ 0x80000000;
        if ( (s16)(v29 + v30) > (s16)(s32)(((f64)(s32)((2949120 * static_cast<s16>(t->at<u32>(64) >> 0)))) / 360.0) )
        {
          ++t->at<u8>(24);
          Se_Off(0, 607);
          v32 = static_cast<s16>(t->at<u32>(64) >> 0);
          t->at<u32>(64) = static_cast<u32>((t->at<u32>(64) & ~(0xFFFFu << 0)) | ((static_cast<u32>(static_cast<u16>(P(v32 + 1))) & 0xFFFFu) << 0));
          if ( v32 == 2 )
          {
            t->at<u16>(56) = 0x4000;
            t->at<u32>(64) = static_cast<u32>((t->at<u32>(64) & ~(0xFFFFu << 16)) | ((static_cast<u32>(static_cast<u16>(1)) & 0xFFFFu) << 16));
          }
          else
          {
            t->at<u16>(58) = 0;
          }
        }
        goto LABEL_55;
      }
      v33 = t->at<u32>(32) + 1;
      t->at<u32>(32) = P(v33);
      if ( v33 >= 60 )
      {
        if ( t->at<u32>(32) == 60 )
          Se_On(0, 531, 0);
        v34 = -600.0f;
        v35 = (f32)(t->at<f32>(68) - 10.0f) < (f64)-600.0f;
        t->at<f32>(68) = t->at<f32>(68) - 10.0f;
        if ( v35 )
        {
          t->at<f32>(68) = v34;
          if ( t->at<s32>(32) >= 120 )
            t->at<u16>(56) = 0;
        }
      }
    }
  }
LABEL_79:
  if ( t->at<u16>(62) )
  {
    v46 = (v1 + 2070) ^ 0x80000000;
    v44 = (v2 - 2150) ^ 0x80000000;
    v47 = (v1 + 200) ^ 0x80000000;
    v48 = (v2 - 1650) ^ 0x80000000;
    eventeye_on( 0, (f32)((f64)(s32)((v1 + 2070))), (f32)((f64)(s32)((v2 - 2150))), 4600.0f, (f32)((f64)(s32)((v1 + 200))), (f32)((f64)(s32)((v2 - 1650))), -150.0f, 54);
  }
  unit_matrix(P(&t->at<u8>(80)));
  rot_y_matrix(t->at<u16>(56), P(&t->at<u8>(80)));
  unit_matrix(P(&t->at<u8>(128)));
  trans_matrix(0.0f, t->at<f32>(68), 0.0f, P(&t->at<u8>(128)));
  unit_matrix(P(&t->at<u8>(176)));
  trans_matrix(0.0f, t->at<f32>(72), 0.0f, P(&t->at<u8>(176)));
  unit_matrix(P(&t->at<u8>(224)));
  if ( check_flag(1196) || check_flag(1197) )
  {
    v38 = name2id("s0907_2");
    disp_mdl(P(&t->at<u8>(80)), v38, 0, 0, 0);
  }
  else
  {
    v37 = name2id("s0907_1");
    disp_mdl(P(&t->at<u8>(224)), v37, 0, 0, 0);
  }
  v39 = name2id("s0907_3");
  disp_mdl(P(&t->at<u8>(176)), v39, 0, 0, 0);
  v40 = name2id("s0907_4");
  disp_mdl(P(&t->at<u8>(128)), v40, 0, 0, 0);
  result = check_flag(1186);
  if ( !result )
  {
    result = -1431633920;
    if ( mem<s32>(gc<u8>(0x804A2060) + 4 * (0)) % 3u )
    {
      if ( t->at<u16>(60) )
      {
        v42 = name2id("s0907_5");
        return disp_mdl2( P(&t->at<u8>(176)), v42, P(t->at<u32>(76)), 3, 20, 0, 0.0f, 0.0f, 0);
      }
    }
  }
  return;
}

// 800417D0 s1007m34567__FP7task_st
void s1007m34567(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    s32 v6 = 0;
    u64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
  v2 = t->at<s16>(42);
  if ( v2 == 3 || v2 == 4 || v2 == 7 )
  {
    if ( !g_pauseCount )
    {
      v3 = (s8)t->at<u8>(24);
      if ( v3 == 2 )
      {
        if ( (s32)++t->at<u32>(32) >= 60 )
          ++t->at<u8>(24);
      }
      else if ( v3 >= 2 )
      {
        if ( v3 == 4 )
        {
          if ( (s32)++t->at<u32>(32) >= 60 )
            t->at<u8>(24) = 1;
        }
        else if ( v3 < 4 )
        {
          v14 = 0.0f;
          t->at<f32>(64) = t->at<f32>(64) + t->at<f32>(56);
          if ( t->at<f32>(64) >= v14 )
          {
            t->at<u32>(32) = 0;
            ++t->at<u8>(24);
          }
        }
      }
      else if ( t->at<u8>(24) )
      {
        if ( v3 >= 0 )
        {
          t->at<f32>(64) = t->at<f32>(64) - t->at<f32>(56);
          if ( t->at<f32>(64) < -t->at<f32>(60) )
          {
            t->at<u32>(32) = 0;
            ++t->at<u8>(24);
          }
        }
      }
      else
      {
        if ( v2 == 4 )
        {
          v8 = 400.0f;
          t->at<f32>(56) = 0.8f;
          v9 = 0.0f;
          t->at<f32>(60) = v8;
          t->at<f32>(64) = v9;
          { u64 id_ = name2id("s1007_4"); v10 = (u32)(id_ >> 32); v11 = (u32)id_; }
          t->at<u32>(76) = P(v11);
          t->at<u32>(72) = P(v10);
        }
        else
        {
          if ( v2 >= 4 )
          {
            v12 = 200.0f;
            t->at<f32>(56) = 0.8f;
            v13 = 0.0f;
            t->at<f32>(60) = v12;
            t->at<f32>(64) = v13;
            v7 = name2id("s1007_7");
          }
          else
          {
            v4 = 800.0f;
            t->at<f32>(56) = 0.8f;
            v5 = 0.0f;
            t->at<f32>(60) = v4;
            t->at<f32>(64) = v5;
            { u64 id_ = name2id("s1007_3"); v7 = (u32)(id_ >> 32); v6 = (u32)id_; }
          }
          t->at<u32>(76) = P(v6);
          t->at<u32>(72) = P(v7);
        }
        ++t->at<u8>(24);
      }
    }
    unit_matrix(P(&t->at<u8>(80)));
    trans_matrix( t->at<f32>(44), (f32)(t->at<f32>(48) + t->at<f32>(64)), t->at<f32>(52), P(&t->at<u8>(80)));
    return disp_mdl(P(&t->at<u8>(80)), mem<u64>(&t->at<u8>(72)), 0, 0, 0);
  }
  else if ( v2 == 5 || v2 == 6 )
  {
    if ( !g_pauseCount )
    {
      t->at<u16>(68) += t->at<u16>(70);
      if ( !t->at<u8>(24) )
      {
        v15 = t->at<s16>(42);
        if ( v15 == 6 )
        {
          t->at<u16>(68) = 0;
          t->at<u16>(70) = -9;
          { u64 id_ = name2id("s1007_6"); v18 = (u32)(id_ >> 32); v19 = (u32)id_; }
          t->at<u32>(76) = P(v19);
          t->at<u32>(72) = P(v18);
        }
        else if ( v15 == 5 )
        {
          t->at<u16>(68) = 0;
          t->at<u16>(70) = -18;
          { u64 id_ = name2id("s1007_5"); v16 = (u32)(id_ >> 32); v17 = (u32)id_; }
          t->at<u32>(76) = P(v17);
          t->at<u32>(72) = P(v16);
        }
      }
    }
    unit_matrix(P(&t->at<u8>(80)));
    rot_y_matrix(t->at<u16>(68), P(&t->at<u8>(80)));
    trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(80)));
    return disp_mdl(P(&t->at<u8>(80)), mem<u64>(&t->at<u8>(72)), 0, 0, 0);
  }
  return;
}

// 80041AF8 s01_hasira__FP7task_st
void s01_hasira(task_st* t) {
    s32 result = 0;
    u64 v3 = 0;
    u64 v4 = 0;

  result = (s32)&g_frameCount;
  if ( g_gameMode != 4 )
  {
    unit_matrix(P(&t->at<u8>(56)));
    v3 = name2id("s01m06");
    disp_mdl(P(&t->at<u8>(56)), v3, 0, 0, 0);
    v4 = name2id("s01m07");
    return disp_mdl(P(&t->at<u8>(56)), v4, 0, 0, 0);
  }
  return;
}

// 80041B84 s08_photo__FP7task_st
void s08_photo(task_st* t) {
    s32 result = 0;
    s32 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    u64 v11 = 0;
    u64 v12 = 0;
    s16 v13 = 0;
    u64 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    bool v17 = 0;
    bool v18 = 0;
    f64 v20 = 0;
    f32 FP31 = 0;

  v4 = t->at<u8>(24);
  result = (s32)(gc<u8>(0x802BDD08) + 4 * (2238));
  switch ( v4 )
  {
    case 0u:
      t->at<u32>(80) = 0;
      t->at<u32>(84) = 0;
      t->at<u32>(88) = 0;
      t->at<u32>(92) = 0;
      ++t->at<u8>(24);
      break;
    case 1u:
      result = check_flag(mem<s32>(gc<u8>(0x802C33A4) + 4 * (t->at<s16>(42))));
      if ( result )
      {
        result = check_flag(mem<s32>(gc<u8>(0x802C33C8) + 4 * (t->at<s16>(42))));
        if ( !result )
        {
          v5 = 448.0f;
          t->at<f32>(72) = 448.0f;
          t->at<f32>(76) = v5;
          t->at<u32>(80) = 1;
          t->at<u32>(32) = 0;
          t->at<u8>(25) = 0;
          ++t->at<u8>(24);
        }
      }
      break;
    case 2u:
      switch ( t->at<u8>(25) )
      {
        case 0u:
          v6 = 48.0f;
          t->at<f32>(56) = 168.0f;
          v7 = 148.0f;
          t->at<f32>(60) = v6;
          t->at<f32>(64) = v7;
          t->at<f32>(68) = v6;
          result = t->at<u32>(32);
          t->at<u32>(32) = P(result + 1);
          if ( result >= 40 )
          {
            t->at<u32>(32) = 0;
            ++t->at<u8>(25);
          }
          break;
        case 1u:
          result = t->at<u32>(32);
          t->at<u32>(32) = P(result + 1);
          if ( result >= 20 )
          {
            t->at<u32>(32) = 0;
            ++t->at<u8>(25);
          }
          else
          {
            t->at<f32>(64) = t->at<f32>(64) + 1.5f;
          }
          break;
        case 2u:
          result = t->at<u32>(32);
          t->at<u32>(32) = P(result + 1);
          if ( result >= 20 )
          {
            t->at<u32>(32) = 0;
            ++t->at<u8>(25);
          }
          break;
        case 3u:
          result = t->at<u32>(32);
          t->at<u32>(32) = P(result + 1);
          if ( result >= 20 )
          {
            t->at<u32>(32) = 0;
            ++t->at<u8>(25);
          }
          else
          {
            t->at<f32>(64) = t->at<f32>(64) - 1.0f;
          }
          break;
        case 4u:
          result = t->at<u32>(32);
          t->at<u32>(32) = P(result + 1);
          if ( result >= 10 )
          {
            t->at<u32>(32) = 0;
            ++t->at<u8>(25);
          }
          break;
        case 5u:
          result = t->at<u32>(32);
          t->at<u32>(32) = P(result + 1);
          if ( result >= 20 )
          {
            t->at<u32>(32) = 0;
            ++t->at<u8>(25);
          }
          else
          {
            t->at<f32>(64) = t->at<f32>(64) + 0.5f;
          }
          break;
        case 6u:
          result = t->at<u32>(32);
          t->at<u32>(32) = P(result + 1);
          if ( result >= 20 )
          {
            t->at<u32>(32) = 0;
            t->at<u8>(25) = 0;
            ++t->at<u8>(24);
          }
          break;
        default:
          goto LABEL_72;
      }
      break;
    case 3u:
      v8 = (s8)t->at<u8>(25);
      if ( v8 == 1 )
      {
        result = t->at<u32>(32);
        t->at<u32>(32) = P(result + 1);
        if ( result >= 40 )
        {
          t->at<u32>(84) = 0;
          t->at<u32>(32) = 0;
          ++t->at<u8>(25);
        }
        else
        {
          t->at<u32>(84) = 1;
        }
      }
      else if ( v8 >= 1 )
      {
        if ( v8 < 3 )
        {
          result = t->at<u32>(32);
          t->at<u32>(32) = P(result + 1);
          if ( result >= 20 )
          {
            t->at<u32>(32) = 0;
            t->at<u8>(25) = 0;
            ++t->at<u8>(24);
          }
        }
      }
      else if ( v8 >= 0 )
      {
        Stream_Start(621);
        ++t->at<u8>(25);
      }
      break;
    case 4u:
      if ( t->at<u8>(25) == 1 )
      {
        result = t->at<u32>(32);
        t->at<u32>(32) = P(result + 1);
        if ( result > 20 )
        {
          t->at<u32>(32) = 0;
          t->at<u8>(25) = 0;
          ++t->at<u8>(24);
        }
      }
      else if ( !t->at<u8>(25) )
      {
        v9 = t->at<u32>(32);
        t->at<u32>(32) = P(v9 + 1);
        t->at<u32>(88) = P((((v9 + 1) / 20) & 1 ^ ((u32)((v9 + 1) / 20) >> 31)) == (u32)((v9 + 1) / 20) >> 31);
        if ( t->at<s32>(32) >= 120 )
        {
          t->at<u32>(88) = 0;
          t->at<u32>(92) = 1;
          t->at<u32>(32) = 0;
          ++t->at<u8>(25);
        }
        result = t->at<u32>(32);
        v20 = result ^ 0x80000000;
        FP31 = (f32)((f32)((f64)(s32)(result)) / 120.0f);
      }
      break;
    case 5u:
      v10 = (s8)t->at<u8>(25);
      if ( v10 == 1 )
      {
        result = t->child_done;
        if ( result == 1 )
        {
          t->at<u8>(26) = -1;
          ++t->at<u8>(25);
        }
        else if ( result >= 100 )
        {
          t->child_done = 0;
          v13 = result - 100;
          v14 = name2id("kaiwa08");
          make_kaiwawin(v14, v13, P(t));
        }
      }
      else if ( v10 >= 1 )
      {
        if ( v10 < 3 )
        {
          result = t->at<u32>(32);
          t->at<u32>(32) = P(result + 1);
          if ( result > 20 )
          {
            t->at<u8>(25) = 0;
            t->at<u32>(32) = 0;
            ++t->at<u8>(24);
          }
        }
      }
      else if ( v10 >= 0 )
      {
        if ( t->at<u16>(42) == 6 )
        {
          t->at<u8>(25) = 2;
        }
        else
        {
          t->child_done = 0;
          t->at<u8>(26) = 0x80;
          v11 = name2id("kaiwa08");
          make_kaiwawin(v11, mem<s16>(gc<u8>(0x802C3400) + 2 * (t->at<s16>(42))), P(t));
          v12 = name2id("f09");
          make_npc_face(1, v12, P(&t->at<u8>(26)), P(t->at<u32>(20) + 1), P(t));
          ++t->at<u8>(25);
        }
      }
      break;
    case 6u:
      v15 = (s8)t->at<u8>(25);
      if ( v15 == 1 )
      {
        result = t->at<u32>(32);
        t->at<u32>(32) = P(result + 1);
        if ( result > 5 )
        {
          t->at<u32>(32) = 0;
          ++t->at<u8>(25);
        }
      }
      else if ( v15 >= 1 )
      {
        if ( v15 < 3 )
        {
          result = check_fade();
          if ( !result )
          {
            t->at<u32>(80) = 0;
            t->at<u8>(25) = 0;
            ++t->at<u8>(24);
          }
        }
      }
      else if ( v15 >= 0 )
      {
        flag_on(mem<s32>(gc<u8>(0x802C33C8) + 4 * (t->at<s16>(42))));
        ++t->at<u8>(25);
      }
      break;
    default:
      break;
  }
LABEL_72:
  if ( t->at<u32>(80) )
  {
    eventeye_on(0, 0.0f, 20000.0f, 0.0f, 0.0f, 20000.0f, 0.0f, 54);
    g_dispMode = 3;
    if ( t->at<u32>(84) )
      disp_sprite(234, 135, 1021, 0xFFFFFF96, 18, -1, nullptr);
    if ( t->at<u32>(88) )
      disp_sprite(195, 167, 1018, 0xFFFFFF96, 18, -1, nullptr);
    v16 = t->at<u32>(92);
    if ( v16 )
    {
      t->at<u32>(92) = P(v16 + 1);
      if ( v16 + 1 > 10 )
      {
        t->at<u32>(92) = 10;
        disp_sprite(220, 202, 1019, 0xFFFFFF96, 18, -1, nullptr);
      }
      disp_sprite(212, 196, 1020, 0xFFFFFF96, 18, -1, nullptr);
    }
    if ( t->at<u8>(24) == 4 && !t->at<u8>(25) )
    {
      disp_sprite(178, 326, 1016, 0xFFFFFF96, 18, -1, nullptr);
      disp_panel( 178, 326, (s32)(f32)((f32)(271.0f * (f32)FP31) + 178.0f), 334, 0x9BFF9B96, 18, -1);
    }
    disp_sprite(200, 72, 1015, 0xFFFFFF96, 18, -1, nullptr);
    disp_sprite(235, 82, 1017, 0xFFFFFF96, 18, -1, nullptr);
    disp_sprite(0, 0, 1014, 0xFFFFFFFF, 18, -1, nullptr);
    if ( (s8)t->at<u8>(24) < 5 )
    {
      v17 = (f32)(t->at<f32>(72) + 2.0f) > (f64)488.0f;
      t->at<f32>(72) = t->at<f32>(72) + 2.0f;
      if ( v17 )
        t->at<f32>(72) = -100.0f;
      v18 = (f32)(t->at<f32>(76) + 5.0f) > (f64)488.0f;
      t->at<f32>(76) = t->at<f32>(76) + 5.0f;
      if ( v18 )
        t->at<f32>(76) = -100.0f;
      disp_sprite((s32)t->at<f32>(56), (s32)t->at<f32>(72), 1022, 0xFFFFFF80, 18, -1, nullptr);
      disp_sprite((s32)t->at<f32>(56), (s32)t->at<f32>(76), 1023, 0xFFFFFF80, 18, -1, nullptr);
    }
    disp_sprite( (s32)t->at<f32>(64), (s32)t->at<f32>(68), mem<s16>(gc<u8>(0x802C33EC) + 2 * (t->at<s16>(42))), 0xFFFFFF80, 18, -1, nullptr);
    disp_sprite( (s32)t->at<f32>(56), (s32)t->at<f32>(60), mem<s16>(gc<u8>(0x802C33EC) + 2 * (t->at<s16>(42))), 0xFFFFFFFF, 17, -1, nullptr);
  }
  return;
}

// 800424DC s0104_01__FP7task_st
void s0104_01(task_st* t) {
    s32 result = 0;
    u32 v4 = 0;
    f64 v5 = 0;
    s32 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    u64 v9 = 0;
    u64 v10 = 0;
    u64 v11 = 0;
    u32 v12 = 0;
    u64 v13 = 0;

  v4 = 1693843455;
  v5 = t->at<f32>(60);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    result = t->at<s16>(42);
    if ( (u16)result )
    {
      if ( result == 1 )
      {
        if ( t->at<u8>(24) == 1 )
        {
          t->at<u16>(68) = 1;
          result = check_flag(37);
          if ( result )
          {
            flag_off(37);
            result = -10223616;
            t->at<u16>(64) = 128;
            v4 = -10197761;
          }
        }
        else if ( !t->at<u8>(24) )
        {
          t->at<u16>(66) = 50;
          t->at<u16>(64) = 255;
          ++t->at<u8>(24);
        }
        t->at<f32>(60) = t->at<f32>(60) + 0.003;
      }
    }
    else
    {
      v6 = (s8)t->at<u8>(24);
      if ( v6 == 2 )
      {
        t->at<f32>(44) = t->at<f32>(44) - 30.0f;
        result = t->at<u32>(32);
        t->at<u32>(32) = P(result + 1);
        if ( result + 1 > 30 )
        {
          t->at<u32>(32) = 0;
          ++t->at<u8>(24);
          t->at<u16>(68) = 1;
          Se_On(0, 496, 0);
        }
      }
      else if ( v6 >= 2 )
      {
        if ( v6 == 4 )
        {
          t->at<f32>(60) = v5 + 0.003;
        }
        else if ( v6 < 4 )
        {
          t->at<f32>(60) = v5 + 0.003;
          t->at<u16>(64) += 9;
          t->at<u16>(66) += 16;
          if ( t->at<s16>(66) >= 50 )
            t->at<u16>(66) = 50;
          if ( t->at<s16>(64) > 255 || (result = t->at<u32>(32), t->at<u32>(32) = result + 1, result + 1 > 30) )
          {
            t->at<u16>(64) = 255;
            t->at<u16>(66) = 50;
            ++t->at<u8>(24);
          }
        }
      }
      else if ( t->at<u8>(24) )
      {
        if ( v6 >= 0 )
        {
          result = check_flag(27);
          if ( result == 1 )
          {
            result = t->at<u32>(32);
            t->at<u32>(32) = P(result + 1);
            if ( result + 1 > 80 )
            {
              t->at<u32>(32) = 0;
              ++t->at<u8>(24);
              Se_On(0, 495, 0);
            }
          }
        }
      }
      else
      {
        v7 = 0.0f;
        t->at<f32>(56) = t->at<f32>(44);
        t->at<u32>(32) = 0;
        ++t->at<u8>(24);
        t->at<u16>(68) = 0;
        t->at<u16>(64) = 0;
        t->at<u16>(66) = 0;
        t->at<f32>(60) = v7;
        result = check_flag(27);
        if ( result == 1 )
        {
          v8 = -900.0f;
          t->at<u8>(24) = 4;
          result = 105;
          t->at<f32>(44) = v8;
          t->at<u16>(68) = 1;
          t->at<u16>(64) = 105;
          t->at<u16>(66) = 50;
        }
      }
    }
  }
  if ( !t->at<u16>(42) )
  {
    unit_matrix(P(&t->at<u8>(72)));
    scale_matrix(1.0f, 1.0f, 1.0f, P(&t->at<u8>(72)));
    trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(72)));
    v9 = name2id("s0104_1");
    disp_mdl(P(&t->at<u8>(72)), v9, 0, 0, 0);
  }
  if ( t->at<u16>(68) == 1 )
  {
    unit_matrix(P(&t->at<u8>(120)));
    scale_matrix(1.0f, 1.0f, 1.0f, P(&t->at<u8>(120)));
    trans_matrix(0.0f, t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(120)));
    v10 = name2id("s0104_2");
    disp_mdl2(P(&t->at<u8>(120)), v10, t->at<s16>(64) | 0x64F5FF00, 3, 18, 0, 0.0f, v5, 0);
    v11 = name2id("s0104_3");
    disp_mdl2( P(&t->at<u8>(120)), v11, t->at<s16>(64) | 0x64F5FF00, 3, 18, 0, 0.0f, 0.0f, 0);
    v12 = set_rgba(v4, 100 - t->at<u16>(66));
    v13 = name2id("s0104_4");
    disp_mdl2(P(&t->at<u8>(120)), v13, v12, 3, 20, 0, 0.0f, 0.0f, 0);
  }
  return;
}

// 80042910 s0309_panel__FP7task_st
void s0309_panel(task_st* t) {
    s32 v2 = 0;
    s16 v3 = 0;
    u32 v4 = 0;
    u64 v5 = 0;
    u32 v7[8] = {};
    s32 v8 = 0;

  v2 = (s8)t->at<u8>(24);
  v7[0] = mem<s32>(gc<u8>(0x8024DC5C));
  v7[1] = mem<s32>(gc<u8>(0x8024DC60));
  v7[2] = mem<s32>(gc<u8>(0x8024DC64));
  v7[3] = mem<s32>(gc<u8>(0x8024DC68));
  v7[4] = mem<s32>(gc<u8>(0x8024DC6C));
  v7[5] = mem<s32>(gc<u8>(0x8024DC70));
  v7[6] = mem<s32>(gc<u8>(0x8024DC74));
  if ( (s8)v2 == 1 )
  {
    if ( check_flag(t->at<u16>(42)) )
    {
      t->at<u32>(56) = 0;
      ++t->at<u8>(24);
    }
  }
  else if ( (s8)v2 >= 1 )
  {
    if ( v2 < 3 )
    {
      t->at<u32>(56) += 2;
      if ( t->at<s32>(56) >= 100 )
      {
        t->at<u32>(56) = 100;
        flag_off(t->at<u16>(42));
        --t->at<u8>(24);
      }
    }
  }
  else if ( v2 >= 0 )
  {
    clg_floor_check(t->at<f32>(44), t->at<f32>(52), P(&t->at<u8>(108)), nullptr, nullptr);
    t->at<u32>(56) = 100;
    ++t->at<u8>(24);
  }
  unit_matrix(P(&t->at<u8>(60)));
  trans_matrix(t->at<f32>(44), t->at<f32>(108), t->at<f32>(52), P(&t->at<u8>(60)));
  v3 = t->at<u32>(56);
  v8 = (s32)t->at<f32>(48);
  v4 = set_rgba(v7[v8], v3);
  v5 = name2id("PANEL_AD");
  return disp_mdl2(P(&t->at<u8>(60)), v5, v4, 4, 20, 0, 0.0f, 0.0f, 0);
}

// 80042AF8 s0309_nana__FP7task_st
void s0309_nana(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    u32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s16 v8 = 0;
    u64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;

  result = (s32)&g_frameCount;
  if ( g_gameMode != 4 )
  {
    if ( !t->at<u8>(24) )
    {
      v3 = 1500.0f;
      t->at<u32>(108) = 0;
      t->at<u32>(112) = 0;
      t->at<f32>(116) = t->at<f32>(44);
      t->at<f32>(120) = t->at<f32>(52);
      t->at<f32>(124) = v3;
      entry_clg_circle(P(&t->at<u8>(108)));
      clg_floor_check( t->at<f32>(44), t->at<f32>(52), P(&t->at<u8>(48)), nullptr, P(&t->at<u8>(104)));
      t->at<u32>(128) = 2;
      v4 = 1000.0f;
      t->at<u32>(132) = 0;
      t->at<f32>(136) = t->at<f32>(44) - (f32)v4;
      t->at<f32>(140) = t->at<f32>(52) - (f32)v4;
      t->at<f32>(144) = (f32)v4 + t->at<f32>(44);
      t->at<f32>(148) = (f32)v4 + t->at<f32>(52);
      entry_clg_rect(P(&t->at<u8>(128)));
      v5 = t->at<u32>(104);
      v10 = hibyte(v5);
      v11 = (s16)(s32)(f32)(5.0f * (f32)((f64)(u32)(hibyte(v5)))) ^ 0x80000000;
      v12 = (s16)(s32)(f32)(5.0f * (f32)((f64)(u32)(byte1(v5)))) ^ 0x80000000;
      v13 = (s16)(s32)(f32)(5.0f * (f32)((f64)(u32)(byte2(v5)))) ^ 0x80000000;
      v6 = (s16)(s32)(f32)((f32)((f64)(s32)((s16)(s32)(f32)(5.0f * (f32)((f32)v10 - (f32)4503599627370496.0)))) + 1275.0f) / 10;
      v7 = (s16)(s32)(f32)((f32)((f64)(s32)((s16)(s32)(f32)(5.0f * (f32)((f32)(f64)(u32)(byte1(v5)))))) + 1275.0f) / 10;
      v8 = (s16)(s32)(f32)((f32)((f64)(s32)((s16)(s32)(f32)(5.0f * (f32)((f32)(f64)(u32)(byte2(v5)))))) + 1275.0f) / 10;
      if ( v6 > 255 )
        v6 = 255;
      if ( v7 > 255 )
        v7 = 255;
      if ( (s16)(s32)(f32)((f32)((f64)(s32)((s16)(s32)(f32)(5.0f * (f32)((f32)(f64)(u32)(byte2(v5)))))) + 1275.0f) / 10 > 255 )
        v8 = 255;
      if ( (v6 & 0x8000u) != 0 )
        v6 = 0;
      if ( (v7 & 0x8000u) != 0 )
        v7 = 0;
      if ( v8 < 0 )
        v8 = 0;
      t->at<u32>(104) = P((v8 << 8) | (v6 << 24) | (v7 << 16) | 0xFF);
      ++t->at<u8>(24);
    }
    result = check_flag(808);
    if ( result )
    {
      unit_matrix(P(&t->at<u8>(56)));
      v14 = (t->at<s16>(42) << 16) ^ 0x80000000;
      rot_y_matrix((s32)(((f64)(s32)((t->at<s16>(42) << 16))) / 360.0), P(&t->at<u8>(56)));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(56)));
      v9 = name2id("ff7");
      return disp_obj(P(&t->at<u8>(56)), v9, P(t->at<u32>(104)), 17, 13);
    }
  }
  return;
}

// 80042E34 s0206_d60__FP7task_st
void s0206_d60(task_st* t) {
    s32 v2 = 0;
    u64 v3 = 0;
    s32 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    f64 v16 = 0;
    f64 v17 = 0;
    f64 v18 = 0;
    s16 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;
    s16 v22 = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    s32 v25 = 0;
    u64 v26 = 0;
    f64 v28 = 0;
    f64 v29 = 0;
    f64 v30 = 0;
    f64 v31 = 0;
    f64 v32 = 0;
    f64 v33 = 0;
  if ( g_gameMode != 4 )
  {
    if ( g_scenario == 2 )
    {
      if ( !g_pauseCount )
      {
        v2 = (s8)t->at<u8>(24);
        if ( v2 == 3 )
        {
          v21 = t->at<s16>(68);
          if ( v21 > 0 )
            t->at<u16>(68) = P(v21 - 8);
          t->at<f32>(44) = t->at<f32>(44) + t->at<f32>(124);
          t->at<f32>(48) = t->at<f32>(48) + t->at<f32>(128);
          t->at<f32>(52) = t->at<f32>(52) + t->at<f32>(132);
          if ( t->at<s16>(68) <= 0 )
          {
            t->at<f32>(44) = t->at<f32>(136);
            t->at<f32>(48) = t->at<f32>(140);
            t->at<f32>(52) = t->at<f32>(144);
            t->at<u16>(68) = 0;
            t->at<u16>(62) = -16384;
            t->at<u8>(24) = 2;
          }
        }
        else if ( v2 >= 3 )
        {
          if ( v2 == 5 )
          {
            v24 = t->at<s16>(68);
            if ( v24 > 0 )
              t->at<u16>(68) = P(v24 - 8);
            t->at<u16>(62) += t->at<u16>(64);
            if ( t->at<s16>(68) <= 0 )
            {
              t->at<u16>(68) = 0;
              t->at<u16>(62) = P(t->at<u16>(70));
              t->at<u8>(24) = 4;
              t->at<u32>(36) = 0;
            }
          }
          else if ( v2 < 5 )
          {
            v22 = t->at<u16>(68) + 8;
            t->at<u16>(68) = P(v22);
            if ( v22 >= 255 )
            {
              if ( t->at<u16>(42) == 1 )
                t->at<u16>(66) = 17;
              t->at<u16>(68) = 255;
            }
            t->at<u16>(62) += t->at<u16>(64);
            v23 = t->at<u32>(36);
            t->at<u32>(36) = P(v23 + 1);
            if ( v23 > t->at<u32>(32) )
            {
              if ( t->at<u16>(42) == 1 )
                t->at<u16>(66) = 18;
              t->at<u8>(24) = 5;
            }
          }
        }
        else if ( v2 != 1 )
        {
          if ( v2 >= 1 )
          {
            v19 = t->at<u16>(68) + 8;
            t->at<u16>(68) = P(v19);
            if ( v19 >= 255 )
            {
              t->at<u16>(66) = 17;
              t->at<u16>(68) = 255;
            }
            t->at<f32>(44) = t->at<f32>(44) + t->at<f32>(124);
            t->at<f32>(48) = t->at<f32>(48) + t->at<f32>(128);
            t->at<f32>(52) = t->at<f32>(52) + t->at<f32>(132);
            v20 = t->at<u32>(36);
            t->at<u32>(36) = P(v20 + 1);
            if ( v20 > t->at<u32>(32) )
            {
              t->at<u16>(66) = 18;
              t->at<u8>(24) = 3;
              t->at<u32>(36) = 0;
            }
          }
          else if ( v2 >= 0 )
          {
            v3 = name2id("d60");
            t->at<u32>(56) = P(alloc_chr_info(v3));
            mem<u16>(t->at<u32>(56) + 8) = 0;
            mem<u16>(t->at<u32>(56) + 12) = 0;
            mem<u16>(t->at<u32>(56) + 14) = 1;
            set_chr_anim(P(t->at<u32>(56)));
            v4 = t->at<s16>(42);
            if ( (u16)v4 )
            {
              switch ( v4 )
              {
                case 1:
                  t->at<u16>(60) = 0;
                  t->at<u16>(62) = -16384;
                  t->at<u16>(70) = -16384;
                  t->at<u16>(64) = 18;
                  t->at<u32>(32) = 1800;
                  t->at<u16>(66) = 17;
                  t->at<u16>(68) = 255;
                  t->at<u8>(24) = 4;
                  break;
                case 2:
                  v5 = 37000.0f;
                  t->at<f32>(136) = t->at<f32>(44);
                  v6 = 25000.0f;
                  t->at<f32>(140) = t->at<f32>(48);
                  t->at<f32>(144) = t->at<f32>(52);
                  t->at<u16>(60) = P(get_atan2( (f32)(t->at<f32>(136) - (f32)v5), (f32)(t->at<f32>(144) - (f32)v6)));
                  v7 = 37000.0f;
                  t->at<u32>(32) = 600;
                  v9 = (f32)((f32)v7 - t->at<f32>(44));
                  v10 = -14000.0f;
                  v28 = t->at<u32>(32) ^ 0x80000000;
                  v11 = 25000.0f;
                  t->at<f32>(124) = (f32)v9 / (f32)((f64)(s32)(t->at<u32>(32)));
                  v30 = t->at<u32>(32) ^ 0x80000000;
                  t->at<f32>(128) = (f32)((f32)v10 - t->at<f32>(48)) / (f32)((f64)(s32)(t->at<u32>(32)));
                  v32 = t->at<u32>(32) ^ 0x80000000;
                  t->at<f32>(132) = (f32)((f32)v11 - t->at<f32>(52)) / (f32)((f64)(s32)(t->at<u32>(32)));
                  t->at<u16>(66) = 17;
                  t->at<u16>(68) = 255;
                  t->at<u8>(24) = 2;
                  break;
                case 3:
                  t->at<u16>(60) = 2730;
                  t->at<u16>(68) = 255;
                  t->at<u16>(66) = 19;
                  t->at<u8>(24) = 1;
                  break;
                case 4:
                  t->at<u16>(60) = -13654;
                  t->at<u16>(68) = 255;
                  t->at<u16>(66) = 17;
                  t->at<u8>(24) = 1;
                  break;
                case 5:
                  v12 = 57000.0f;
                  t->at<f32>(136) = t->at<f32>(44);
                  v13 = 50000.0f;
                  t->at<f32>(140) = t->at<f32>(48);
                  t->at<f32>(144) = t->at<f32>(52);
                  t->at<u16>(60) = P(get_atan2( (f32)(t->at<f32>(136) - (f32)v12), (f32)(t->at<f32>(144) - (f32)v13)));
                  v14 = 57000.0f;
                  t->at<u32>(32) = 900;
                  v16 = (f32)((f32)v14 - t->at<f32>(44));
                  v17 = -41000.0f;
                  v33 = t->at<u32>(32) ^ 0x80000000;
                  v18 = 50000.0f;
                  t->at<f32>(124) = (f32)v16 / (f32)((f64)(s32)(t->at<u32>(32)));
                  v31 = t->at<u32>(32) ^ 0x80000000;
                  t->at<f32>(128) = (f32)((f32)v17 - t->at<f32>(48)) / (f32)((f64)(s32)(t->at<u32>(32)));
                  v29 = t->at<u32>(32) ^ 0x80000000;
                  t->at<f32>(132) = (f32)((f32)v18 - t->at<f32>(52)) / (f32)((f64)(s32)(t->at<u32>(32)));
                  t->at<u16>(66) = 19;
                  t->at<u16>(68) = 255;
                  t->at<u8>(24) = 2;
                  break;
                case 6:
                  t->at<u16>(60) = 2730;
                  t->at<u16>(68) = 255;
                  t->at<u16>(66) = 19;
                  t->at<u8>(24) = 1;
                  break;
                case 7:
                  t->at<u16>(60) = 0;
                  t->at<u16>(62) = 0;
                  t->at<u16>(70) = 0;
                  t->at<u16>(64) = 18;
                  t->at<u32>(32) = 2700;
                  t->at<u16>(66) = 19;
                  t->at<u16>(68) = 255;
                  t->at<u8>(24) = 4;
                  break;
              }
            }
            else
            {
              t->at<u16>(60) = 0;
              t->at<u16>(68) = 255;
              t->at<u16>(66) = 19;
              t->at<u8>(24) = 1;
            }
            t->at<u32>(36) = 0;
          }
        }
        do_chr_anim(P(t->at<u32>(56)));
      }
      unit_matrix(P(&t->at<u8>(76)));
      v25 = t->at<s16>(42);
      if ( v25 == 1 )
      {
        trans_matrix(9000.0f, 0.0f, 0.0f, P(&t->at<u8>(76)));
        rot_y_matrix(t->at<u16>(62), P(&t->at<u8>(76)));
      }
      else if ( v25 == 7 )
      {
        rot_y_matrix(0x4000, P(&t->at<u8>(76)));
        trans_matrix(-21000.0f, 0.0f, -57000.0f, P(&t->at<u8>(76)));
        rot_y_matrix(t->at<u16>(62), P(&t->at<u8>(76)));
      }
      rot_y_matrix(t->at<u16>(60), P(&t->at<u8>(76)));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(76)));
      v26 = name2id("d60");
      return disp_eob( P(&t->at<u8>(76)), P((u8*)(t->at<u32>(56) + 3864)), v26, t->at<s16>(68) | 0xFFFFFF00, t->at<s16>(66), 13);
    }
    else
    {
      return kill_task(P(t));
    }
  }
  return;
}

// 800434D0 s0224_post__FP7task_st
void s0224_post(task_st* t) {
    s32 v1 = 0;
    s8 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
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

  v3 = t->at<u8>(24);
  if ( v3 == 1 )
  {
    t->at<u8>(24) = P(v3 + 1);
  }
  else if ( v3 >= 1 )
  {
    if ( v3 < 3 )
    {
      switch ( G<u8>(0x804A29BA) )
      {
        case 0:
          { u64 id_ = name2id("p01m"); v10 = (u32)id_; }
          v1 = v10;
          break;
        case 1:
          { u64 id_ = name2id("p02m"); v11 = (u32)id_; }
          v1 = v11;
          break;
        case 2:
          { u64 id_ = name2id("p03m"); v12 = (u32)id_; }
          v1 = v12;
          break;
        case 3:
          { u64 id_ = name2id("p04m"); v13 = (u32)id_; }
          v1 = v13;
          break;
        case 4:
          { u64 id_ = name2id("p05m"); v14 = (u32)id_; }
          v1 = v14;
          break;
        case 5:
          { u64 id_ = name2id("p06m"); v15 = (u32)id_; }
          v1 = v15;
          break;
        case 6:
          { u64 id_ = name2id("p07m"); v16 = (u32)id_; }
          v1 = v16;
          break;
        case 7:
          { u64 id_ = name2id("p08m"); v17 = (u32)id_; }
          v1 = v17;
          break;
        case 8:
          { u64 id_ = name2id("p09m"); v18 = (u32)id_; }
          v1 = v18;
          break;
        case 9:
          { u64 id_ = name2id("p10m"); v19 = (u32)id_; }
          v1 = v19;
          break;
        default:
          break;
      }
    }
  }
  else if ( v3 >= 0 )
  {
    v4 = -1400.0f;
    G<u8>(0x805ABCD0) = 0;
    v5 = -975.0f;
    v6 = 0.0f;
    v7 = 1.0f;
    ++t->at<u8>(24);
    v8 = 1400.0f;
    t->at<f32>(104) = v4;
    v9 = 975.0f;
    t->at<f32>(108) = v5;
    t->at<f32>(112) = v6;
    t->at<u32>(116) = -1;
    t->at<f32>(120) = v6;
    t->at<f32>(124) = v7;
    t->at<f32>(128) = v8;
    t->at<f32>(132) = v5;
    t->at<f32>(136) = v6;
    t->at<u32>(140) = -1;
    t->at<f32>(144) = v7;
    t->at<f32>(148) = v7;
    t->at<f32>(152) = v4;
    t->at<f32>(156) = v9;
    t->at<f32>(160) = v6;
    t->at<u32>(164) = -1;
    t->at<f32>(168) = v6;
    t->at<f32>(172) = v6;
    t->at<f32>(176) = v8;
    t->at<f32>(180) = v9;
    t->at<f32>(184) = v6;
    t->at<u32>(188) = -1;
    t->at<f32>(192) = v7;
    t->at<f32>(196) = v6;
  }
  unit_matrix(P(&t->at<u8>(56)));
  rot_x_matrix(0x8000, P(&t->at<u8>(56)));
  rot_y_matrix(23938, P(&t->at<u8>(56)));
  trans_matrix(3460.0f, -2450.0f, -4003.5f, P(&t->at<u8>(56)));
  return disp_free_poly(P(&t->at<u8>(104)), 1, P(&t->at<u8>(56)), v1, 3, 7, 17);
}

// 800436F8 s0208_d63__FP7task_st
void s0208_d63(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    u64 v4 = 0;
    s32 v5 = 0;
    u64 v6 = 0;

  if ( g_gameMode != 4 || (result = (s32)&g_plMode, 300000.0f != g_plX) || 300000.0f != g_plZ )
  {
    if ( g_scenario == 2 )
    {
      return kill_task(P(t));
    }
    else
    {
      if ( !g_pauseCount )
      {
        v3 = (s8)t->at<u8>(24);
        if ( v3 != 1 )
        {
          if ( v3 >= 1 )
          {
            if ( v3 < 3 )
            {
              if ( mem<s16>(t->at<u32>(56) + 12) < 30 )
                t->at<f32>(48) = t->at<f32>(48) - t->at<f32>(60);
              if ( t->at<f32>(48) <= (f64)-180000.0f )
                t->at<f32>(48) = 60000.0f;
            }
          }
          else if ( v3 >= 0 )
          {
            v4 = name2id("d63");
            t->at<u32>(56) = P(alloc_chr_info(v4));
            v5 = t->at<s16>(42);
            if ( (u16)v5 )
            {
              mem<u16>(t->at<u32>(56) + 8) = 1;
              mem<u16>(t->at<u32>(56) + 12) = 0;
              mem<u16>(t->at<u32>(56) + 14) = 1;
              if ( v5 == 1 )
              {
                set_chr_anim(P(t->at<u32>(56)));
                t->at<f32>(60) = 500.0f;
              }
              else
              {
                set_chr_anim(P(t->at<u32>(56)));
                t->at<f32>(60) = 1000.0f;
              }
              t->at<u8>(24) = 2;
            }
            else
            {
              mem<u16>(t->at<u32>(56) + 8) = 0;
              mem<u16>(t->at<u32>(56) + 12) = 0;
              mem<u16>(t->at<u32>(56) + 14) = 1;
              set_chr_anim(P(t->at<u32>(56)));
              t->at<f32>(60) = 0.0f;
              t->at<u8>(24) = 1;
            }
          }
        }
        do_chr_anim(P(t->at<u32>(56)));
      }
      unit_matrix(P(&t->at<u8>(64)));
      if ( t->at<u16>(42) == 2 )
        scale_matrix(2.0f, 2.0f, 2.0f, P(&t->at<u8>(64)));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(64)));
      v6 = name2id("d63");
      return disp_eob(P(&t->at<u8>(64)), P((u8*)(t->at<u32>(56) + 3864)), v6, 0xFFFFFFFF, 17, 13);
    }
  }
  return;
}

// 80043934 s0208_flag__FP7task_st
void s0208_flag(task_st* t) {
    s32 result = 0;
    u64 v3 = 0;
    u64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( g_gameMode == 4 )
  {
    if ( !g_pauseCount )
    {
      if ( t->at<u8>(24) == 1 )
      {
        do_chr_anim(P(t->at<u32>(56)));
        if ( t->at<u32>(32) )
        {
          do_chr_anim(P(t->at<u32>(56)));
          --t->at<u32>(32);
        }
        else if ( !(rand() % 180) )
        {
          t->at<u32>(32) = P(30 * (rand() % 3 + 1));
        }
      }
      else if ( !t->at<u8>(24) )
      {
        v3 = name2id("s00m05");
        t->at<u32>(56) = P(alloc_chr_info(v3));
        mem<u16>(t->at<u32>(56) + 8) = 0;
        mem<u16>(t->at<u32>(56) + 12) = 0;
        mem<u16>(t->at<u32>(56) + 14) = 1;
        set_chr_anim(P(t->at<u32>(56)));
        t->at<u32>(32) = 0;
        ++t->at<u8>(24);
      }
    }
    unit_matrix(P(&t->at<u8>(64)));
    scale_matrix(5.0f, 5.0f, 5.0f, P(&t->at<u8>(64)));
    v5 = (t->at<s16>(42) << 16) ^ 0x80000000;
    rot_y_matrix((s32)(((f64)(s32)((t->at<s16>(42) << 16))) / 360.0), P(&t->at<u8>(64)));
    trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(64)));
    v4 = name2id("s00m05");
    return disp_eob(P(&t->at<u8>(64)), P((u8*)(t->at<u32>(56) + 3864)), v4, 0xFFFFFFFF, 17, 13);
  }
  return;
}

// 80043B0C efc_set__FP7task_st
void efc_set(task_st* t) {
    u32 a1 = reinterpret_cast<u32>(t);
  if ( mem<u8>(a1 + 24) == 1 )
    return kill_task(P(a1));
  if ( !mem<u8>(a1 + 24) )
  {
    make_efc( mem<s16>(a1 + 42), 0, 0, 0, P(a1), mem<f32>(a1 + 44), mem<f32>(a1 + 48), mem<f32>(a1 + 52), 1.0f);
    ++t->at<u8>(24);
  }
  return;
}

// 80043B90 s0305sea__FP7task_st
void s0305sea(task_st* t) {
    u64 v7 = 0;
    u64 v8 = 0;
    s32 v9 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    f64 v13 = 0;
    s32 v14 = 0;
    f64 v15 = 0;
    f64 v16 = 0;
    s32 v17 = 0;
    f64 v18 = 0;
    s32 v19 = 0;
    f64 v20 = 0;
    f64 v21 = 0;
    f64 v22 = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    s32 v25 = 0;
    u64 v26 = 0;
    u64 v27 = 0;
    u64 v28 = 0;
    u64 v29 = 0;

  if ( t->at<u8>(24) == 1 )
  {
    if ( !g_pauseCount )
    {
      v14 = 0;
      v15 = 65536.0f;
      v16 = 360.0;
      v17 = 0;
      v18 = 150.0f;
      v19 = 0;
      v20 = 4.0f;
      v21 = 360.0f;
      while ( 1 )
      {
        v24 = t->at<u32>(200);
        v25 = mem<u16>(v24 + 28);
        if ( v14 >= v25 )
          break;
        v22 = get_sin((s32)((f32)((f32)v15 * mem<f32>(t->at<u32>(208) + v17)) / v16));
        mem<f32>(mem<u32>(t->at<u32>(200) + 8) + v19 + 4) = -(f32)((f32)((f32)v18 * (f32)v22) - mem<f32>(mem<u32>(t->at<u32>(204) + 8) + v19 + 4));
        mem<f32>(t->at<u32>(208) + v17) = mem<f32>(t->at<u32>(208) + v17) + (f32)v20;
        v23 = t->at<u32>(208);
        if ( mem<f32>(v23 + v17) >= v21 )
          mem<f32>(v23 + v17) = 0.0f;
        v17 += 4;
        v19 += 12;
        ++v14;
      }
      DCFlushRange(P(mem<u32>(v24 + 8)), 12 * v25);
    }
  }
  else if ( !t->at<u8>(24) )
  {
    g_plBlend = 117;
    v7 = name2id("sea2");
    t->at<u32>(204) = P(get_mdl_array(v7));
    v8 = name2id("sea");
    t->at<u32>(200) = P(get_mdl_array(v8));
    v9 = g_word21CE++;
    t->at<u32>(208) = P(alloc_arc_memory(v9, 4 * mem<u16>(t->at<u32>(200) + 28)));
    v11 = 0;
    v12 = 0;
    while ( v11 < mem<u16>(t->at<u32>(200) + 28) )
    {
      ++v11;
      mem<f32>(t->at<u32>(208) + v12) = (f64)(s32)((rand() % 360));
      v12 += 4;
    }
    v13 = 0.0f;
    t->at<f32>(212) = 0.0f;
    t->at<f32>(216) = v13;
    ++t->at<u8>(24);
  }
  if ( g_gameMode != 4 )
  {
    if ( g_stage == 3 )
    {
      if ( g_area == 19 )
      {
        if ( g_plX >= (f64)-20000.0f )
          g_plBlend = 17;
        else
          g_plBlend = 117;
      }
      else if ( g_area == 5 )
      {
        if ( g_plX >= (f64)3500.0f || g_plZ >= (f64)10000.0f )
          g_plBlend = 17;
        else
          g_plBlend = 117;
      }
    }
    if ( mem<u32>(t->at<u32>(12) + 16) == 1 )
      g_plBlend = 17;
    if ( g_plBlend != 17 )
    {
      unit_matrix(P(&t->at<u8>(104)));
      scale_matrix(0.9f, 0.99f, 0.9f, P(&t->at<u8>(104)));
      rot_y_matrix(g_plYaw + 0x8000, P(&t->at<u8>(104)));
      trans_matrix(g_plX, (f32)(g_plY - 5.0f), g_plZ, P(&t->at<u8>(104)));
      v26 = name2id("t00");
      disp_eob(P(&t->at<u8>(104)), P((u8*)(((u32)(g_plChr)) + 3864)), v26, g_plFloorColor, 17, 13);
    }
  }
  t->at<f32>(212) = t->at<f32>(212) + 0.001;
  unit_matrix(P(&t->at<u8>(152)));
  v27 = name2id("WAT00_ST");
  disp_mdl2(P(&t->at<u8>(152)), v27, 0xFFFFFFFF, 4, 18, 0, t->at<f32>(212), t->at<f32>(216), 0);
  v28 = name2id("WAT01_ST");
  disp_mdl2(P(&t->at<u8>(152)), v28, 0xFFFFFFFF, 4, 18, 0, t->at<f32>(212), t->at<f32>(216), 0);
  unit_matrix(P(&t->at<u8>(56)));
  v29 = name2id("sea2");
  disp_mdl2(P(&t->at<u8>(56)), v29, 0xC0C0FFC0, 4, 19, 3, 0.0f, 0.0f, 0);
  return;
}

// 80044020 s0221_croud__FP7task_st
void s0221_croud(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    s32 i = 0;
    s32 j = 0;

  result = (s32)&g_frameCount;
  if ( g_gameMode != 4 && !g_pauseCount && !t->at<u8>(24) )
  {
    if ( g_stage == 2 && g_area == 24 )
    {
      t->at<u8>(28) = 2;
      v3 = 0;
      t->child_done = 1;
    }
    else
    {
      v3 = 2;
      t->at<u8>(28) = 1;
      t->child_done = 1;
    }
    for ( i = 0; i < v3; ++i )
      make_eparts( 840, 0.0f, 0.0f, 0.0f, 1.0f, nullptr, nullptr, P(&t->at<u8>(28)), P(t));
    for ( j = 0; j < 10; ++j )
      make_eparts( 1310, 0.0f, 0.0f, 0.0f, 1.0f, nullptr, nullptr, P(&t->at<u8>(28)), P(t));
    ++t->at<u8>(24);
  }
  return;
}

// 8004416C s08m03__FP7task_st
void s08m03(task_st* t) {
    alignas(8) u8 frame_[32] = {};  // original stack layout
    f32& v14 = *reinterpret_cast<f32*>(frame_ + 8);
    f32& v15 = *reinterpret_cast<f32*>(frame_ + 12);
    f32& v16 = *reinterpret_cast<f32*>(frame_ + 16);
    s32 v2 = 0;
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

  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      v14 = t->at<f32>(44);
      v15 = t->at<f32>(48);
      v16 = t->at<f32>(52);
      Se_PanChange(0, 525, P(&v14));
      t->at<u16>(66) += t->at<u16>(68);
    }
    else if ( !t->at<u8>(24) )
    {
      v2 = t->at<s16>(42);
      if ( v2 == 2 )
      {
        { u64 id_ = name2id("s08m03"); v7 = (u32)(id_ >> 32); v8 = (u32)id_; }
        t->at<u32>(60) = P(v8);
        t->at<u32>(56) = P(v7);
        t->at<u16>(64) = 0;
        t->at<u16>(68) = -54;
      }
      else if ( v2 >= 2 )
      {
        if ( v2 == 4 )
        {
          { u64 id_ = name2id("s08m02"); v11 = (u32)(id_ >> 32); v12 = (u32)id_; }
          t->at<u32>(60) = P(v12);
          t->at<u32>(56) = P(v11);
          t->at<u16>(64) = 0;
          t->at<u16>(68) = 54;
        }
        else if ( v2 < 4 )
        {
          { u64 id_ = name2id("s08m03"); v9 = (u32)(id_ >> 32); v10 = (u32)id_; }
          t->at<u32>(60) = P(v10);
          t->at<u32>(56) = P(v9);
          t->at<u16>(64) = 0x8000;
          t->at<u16>(68) = -54;
        }
      }
      else if ( t->at<u16>(42) )
      {
        if ( v2 >= 0 )
        {
          { u64 id_ = name2id("s08m03"); v5 = (u32)(id_ >> 32); v6 = (u32)id_; }
          t->at<u32>(60) = P(v6);
          t->at<u32>(56) = P(v5);
          t->at<u16>(64) = 0x8000;
          t->at<u16>(68) = 54;
        }
      }
      else
      {
        { u64 id_ = name2id("s08m03"); v3 = (u32)(id_ >> 32); v4 = (u32)id_; }
        t->at<u32>(60) = P(v4);
        t->at<u32>(56) = P(v3);
        t->at<u16>(64) = 0;
        t->at<u16>(68) = 54;
      }
      v14 = t->at<f32>(44);
      v15 = t->at<f32>(48);
      v16 = t->at<f32>(52);
      Se_On(0, 525, 0);
      Se_PanChange(0, 525, P(&v14));
      t->at<u16>(66) = 0;
      ++t->at<u8>(24);
    }
  }
  unit_matrix(P(&t->at<u8>(72)));
  rot_x_matrix(t->at<u16>(66), P(&t->at<u8>(72)));
  rot_y_matrix(t->at<u16>(64), P(&t->at<u8>(72)));
  trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(72)));
  return disp_mdl(P(&t->at<u8>(72)), mem<u64>(&t->at<u8>(56)), 0, 0, 0);
}

// 80044388 moyamoya__FP7task_st
void moyamoya(task_st* t) {
    u8* v7 = nullptr;
    s32 v8 = 0;
    u8* v9 = nullptr;
    s32 i = 0;
    u32 v11 = 0;
    f64 v12 = 0;
    bool v13 = 0;
    f64 v14 = 0;
    bool v15 = 0;
    u8* v16 = nullptr;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    f64 v20 = 0;
    u8* v21 = nullptr;
    f64 v23 = 0;
    s32 v24 = 0;
    f64 v25 = 0;
    f64 v26 = 0;
    f64 v27 = 0;
    f64 v28 = 0;
    u32 v29 = 0;
    u32 v30 = 0;
    u8* result = nullptr;
    f64 v38 = 0;
    f64 v39 = 0;
    f64 v40 = 0;
    f64 v41 = 0;
    f64 v42 = 0;
    f64 v43 = 0;
    f64 v44 = 0;
    f64 v45 = 0;

  v7 = P(&t->at<u8>(24));
  if ( t->at<u8>(24) == 1 )
  {
    if ( !g_pauseCount )
    {
      if ( check_on( (f32)(at<f32>(v7, 20) - (f32)(at<f32>(v7, 24) * 0.5f)), (f32)(at<f32>(v7, 28) - (f32)(at<f32>(v7, 24) * 0.5f)), (f32)(at<f32>(v7, 20) + (f32)(at<f32>(v7, 24) * 0.5f)), (f32)(at<f32>(v7, 28) + (f32)(at<f32>(v7, 24) * 0.5f))) )
      {
        v12 = 32.0f;
        v13 = (f32)(at<f32>(v7, 356) + 0.5f) > (f64)32.0f;
        at<f32>(v7, 356) = at<f32>(v7, 356) + 0.5f;
        if ( v13 )
          at<f32>(v7, 356) = v12;
      }
      else
      {
        v14 = 0.0f;
        v15 = (f32)(at<f32>(v7, 356) - 0.5f) < (f64)0.0f;
        at<f32>(v7, 356) = at<f32>(v7, 356) - 0.5f;
        if ( v15 )
          at<f32>(v7, 356) = v14;
      }
      v16 = P(v7);
      v17 = 0;
      v18 = 16;
      do
      {
        at<u16>(v16, 34) -= v7[v17 + 288];
        if ( at<s16>(v16, 34) < 74 )
          at<u16>(v16, 34) = 560;
        at<u16>(v16, 38) -= v7[v17 + 289];
        if ( at<s16>(v16, 38) < 74 )
          at<u16>(v16, 38) = 560;
        at<u16>(v16, 42) -= v7[v17 + 290];
        if ( at<s16>(v16, 42) < 74 )
          at<u16>(v16, 42) = 560;
        at<u16>(v16, 46) -= v7[v17 + 291];
        if ( at<s16>(v16, 46) < 74 )
          at<u16>(v16, 46) = 560;
        v16 += 16;
        v17 += 4;
        --v18;
      }
      while ( v18 );
    }
    v19 = at<u32>(v7, 352);
    v20 = 486.0f;
    v21 = P(v7);
    v23 = 0.0f;
    v24 = 0;
    v25 = 639.0f;
    v26 = -16.0f;
    v27 = 447.0f;
    do
    {
      v28 = (f32)(at<f32>(v7, 356) / (f32)v20);
      v38 = at<s16>(v21, 32) ^ 0x80000000;
      v29 = (at<s16>(v21, 34) - 74) ^ 0x80000000;
      mem<f32>(v19) = (f64)(s32)(at<s16>(v21, 32));
      v39 = (at<s16>(v21, 34) - 112) ^ 0x80000000;
      mem<f32>(v19 + 4) = (f64)(s32)((at<s16>(v21, 34) - 112));
      mem<f32>(v19 + 80) = v23;
      mem<f32>(v19 + 56) = v23;
      mem<f32>(v19 + 32) = v23;
      mem<f32>(v19 + 8) = v23;
      v40 = (at<s16>(v21, 32) + 112) ^ 0x80000000;
      mem<f32>(v19 + 24) = (f64)(s32)((at<s16>(v21, 32) + 112));
      v41 = at<s16>(v21, 34) ^ 0x80000000;
      v30 = (s32)(f32)((f32)v28 * (f32)((f64)(s32)((v29) ^ 0x80000000))) | 0xFFFFFF00;
      mem<f32>(v19 + 28) = (f64)(s32)(at<s16>(v21, 34));
      v42 = (at<s16>(v21, 32) - 112) ^ 0x80000000;
      mem<f32>(v19 + 48) = (f64)(s32)((at<s16>(v21, 32) - 112));
      v43 = at<s16>(v21, 34) ^ 0x80000000;
      mem<f32>(v19 + 52) = (f64)(s32)(at<s16>(v21, 34));
      v44 = at<s16>(v21, 32) ^ 0x80000000;
      mem<f32>(v19 + 72) = (f64)(s32)(at<s16>(v21, 32));
      v45 = (at<s16>(v21, 34) + 112) ^ 0x80000000;
      mem<f32>(v19 + 76) = (f64)(s32)((at<s16>(v21, 34) + 112));
      mem<u32>(v19 + 12) = P(v30);
      mem<f32>(v19 + 16) = mem<f32>(v19) / (f32)v25;
      mem<f32>(v19 + 20) = (f32)(mem<f32>(v19 + 4) - (f32)v26) / (f32)v27;
      mem<u32>(v19 + 36) = P(v30);
      mem<f32>(v19 + 40) = (f32)((f32)v26 + mem<f32>(v19 + 24)) / (f32)v25;
      mem<f32>(v19 + 44) = mem<f32>(v19 + 28) / (f32)v27;
      mem<u32>(v19 + 60) = P(v30);
      mem<f32>(v19 + 64) = (f32)(mem<f32>(v19 + 48) - (f32)v26) / (f32)v25;
      mem<f32>(v19 + 68) = mem<f32>(v19 + 52) / (f32)v27;
      mem<u32>(v19 + 84) = P(v30);
      mem<f32>(v19 + 88) = mem<f32>(v19 + 72) / (f32)v25;
      mem<f32>(v19 + 92) = (f32)((f32)v26 + mem<f32>(v19 + 76)) / (f32)v27;
      if ( !g_gameDisp2 )
        disp_free_sprite(P((u8*)v19), 1, 0x75BCD15u, 18, 12);
      ++v24;
      v19 += 96;
      v21 += 4;
    }
    while ( v24 < 64 );
  }
  else if ( !t->at<u8>(24) )
  {
    v8 = g_word21CE++;
    at<u32>(v7, 352) = P(alloc_arc_memory(v8, 6144));
    v9 = P(v7);
    for ( i = 0; i < 64; ++i )
    {
      v11 = rand();
      at<u16>(v9, 32) = P((s16)(i * (rol32((v11 << 26) - (v11 >> 31), 6) + (v11 >> 31))) % 640);
      at<u16>(v9, 34) = P(rand() % 486 + 74);
      v9 += 4;
      v7[i + 288] = 2 * (rand() % 3) + 6;
    }
    at<f32>(v7, 356) = 0.0f;
    Se_On(0, 502, 0);
    ++*v7;
  }
  if ( g_pauseCount )
    result = P((u8*)Se_Change(0, 502, 0, 64, 64));
  else
    result = P((u8*)Se_Change(0, 502, (s32)(3.4375 * at<f32>(v7, 356)), 64, 64));
  return;
}

// 800448F4 s05m03p__FP7task_st
void s05m03p(task_st* t) {
    s32 result = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      result = t->at<u32>(32);
      t->at<u32>(32) = P(result + 1);
      if ( result + 1 >= 30 )
        t->at<u8>(24) = 0;
    }
    else if ( !t->at<u8>(24) )
    {
      unit_matrix(P(&t->at<u8>(56)));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(56)));
      make_particle( 2598, 0.0f, 0.0f, 0.0f, 1.0f, P(&t->at<u8>(56)), nullptr, P(&t->at<u8>(42)), P(t));
      t->at<u32>(32) = 0;
      t->at<u8>(24) = 1;
      return;
    }
  }
  return;
}

// 800449C4 s10m06__FP7task_st
void s10m06(task_st* t) {
    s32 v2 = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    s32 result = 0;
    u64 v7 = 0;
    s32 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    u64 v16 = 0;
    f64 v17 = 0;

  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      v4 = -10000.0f;
      t->at<u16>(56) += t->at<u16>(58);
      v5 = (f32)(t->at<f32>(48) + t->at<f32>(60));
      t->at<f32>(48) = t->at<f32>(48) + t->at<f32>(60);
      if ( v5 <= v4 )
        t->at<f32>(48) = 0.0f;
    }
    else if ( !t->at<u8>(24) )
    {
      v2 = rand();
      v3 = -23.809525f;
      v17 = ((v2 % 360) << 16) ^ 0x80000000;
      t->at<u16>(56) = P((s32)(((f64)(s32)(((v2 % 360) << 16))) / 360.0));
      t->at<u16>(58) = 546;
      t->at<f32>(60) = v3;
      ++t->at<u8>(24);
    }
  }
  result = (s32)&g_frameCount;
  if ( g_gameMode != 4 || g_gameMode2 || (u32)g_gameFrames >= 0x281 && (u32)g_gameFrames <= 0x8D3 )
  {
    unit_matrix(P(&t->at<u8>(64)));
    rot_y_matrix(t->at<u16>(56), P(&t->at<u8>(64)));
    trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(64)));
    v7 = name2id("s10m06");
    disp_mdl(P(&t->at<u8>(64)), v7, 0, 0, 0);
    v8 = t->at<u32>(68);
    v9 = 0.0f;
    t->at<u32>(112) = P(t->at<u32>(64));
    v10 = 10000.0f;
    t->at<u32>(116) = P(v8);
    v11 = t->at<u32>(76);
    t->at<u32>(120) = P(t->at<u32>(72));
    t->at<u32>(124) = P(v11);
    v12 = t->at<u32>(84);
    t->at<u32>(128) = P(t->at<u32>(80));
    t->at<u32>(132) = P(v12);
    v13 = t->at<u32>(92);
    t->at<u32>(136) = P(t->at<u32>(88));
    t->at<u32>(140) = P(v13);
    v14 = t->at<u32>(100);
    t->at<u32>(144) = P(t->at<u32>(96));
    t->at<u32>(148) = P(v14);
    v15 = t->at<u32>(108);
    t->at<u32>(152) = P(t->at<u32>(104));
    t->at<u32>(156) = P(v15);
    trans_matrix(v9, v10, v9, P(&t->at<u8>(112)));
    v16 = name2id("s10m06");
    return disp_mdl(P(&t->at<u8>(112)), v16, 0, 0, 0);
  }
  return;
}

// 80044BF4 s10m07__FP7task_st
void s10m07(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    f64 v5 = 0;

  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      t->at<u16>(64) -= 136;
    }
    else if ( !t->at<u8>(24) )
    {
      { u64 id_ = name2id("s10m07"); v2 = (u32)(id_ >> 32); v3 = (u32)id_; }
      t->at<u32>(60) = P(v3);
      t->at<u32>(56) = P(v2);
      v5 = ((rand() % 360) << 16) ^ 0x80000000;
      t->at<u16>(64) = P((s32)(((f64)(s32)(((rand() % 360) << 16))) / 360.0));
      ++t->at<u8>(24);
    }
  }
  unit_matrix(P(&t->at<u8>(68)));
  rot_y_matrix(t->at<u16>(64), P(&t->at<u8>(68)));
  trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(68)));
  return disp_mdl2( P(&t->at<u8>(68)), mem<u64>(&t->at<u8>(56)), 0xFFFFFFFF, 4, 18, 0, 0.0f, 0.0f, 0);
}

// 80044D34 custom_fog2__FP7task_st
void custom_fog2(task_st* t) {
    s32 v6 = 0;
    s32 result = 0;
    s32 v8 = 0;
    f32* v9 = nullptr;
    f32* v10 = nullptr;
    s32 v11 = 0;
    f32* i = nullptr;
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

  v6 = t->at<s16>(42);
  v8 = t->at<u8>(24);
  result = (s32)(gc<u8>(0x802C2EB4));
  v9 = P((f32*)((gc<u8>(0x802C2EB4) + 4 * (4 * v6))));
  v10 = P(mem<u32>(v9));
  if ( !v8 )
  {
    t->at<u32>(60) = -1;
    t->at<u8>(28) = -1;
    t->at<u8>(29) = 0;
    t->at<u32>(32) = 0;
    t->at<u32>(64) = -1;
    t->at<u32>(68) = 0;
    ++t->at<u8>(24);
  }
  v11 = 0;
  for ( i = v10; mem<s8>(i) != -1; i += 6 )
  {
    result = check_on(mem<f32>(i + (1)), mem<f32>(i + (2)), mem<f32>(i + (3)), mem<f32>(i + (4)));
    if ( result )
    {
      v13 = t->at<u32>(60);
      if ( v13 != v11 )
      {
        result = 24 * v13;
        if ( hibyte(mem<f32>(v10 + (6 * v13))) == 2 && hibyte(mem<f32>(v10 + (6 * v11))) == 1 )
        {
          result = check_on( mem<f32>((char*)v10 + result + 4), mem<f32>((char*)v10 + result + 8), mem<f32>((char*)v10 + result + 12), mem<f32>((char*)v10 + result + 16));
          if ( !result )
          {
            t->at<u32>(60) = P(v11);
            t->at<u8>(29) = 1;
          }
        }
        else
        {
          t->at<u32>(60) = P(v11);
          t->at<u8>(29) = 1;
        }
        break;
      }
    }
    ++v11;
  }
  if ( t->at<u32>(68) )
  {
    result = t->at<u32>(32);
    t->at<u32>(32) = P(result + 1);
    if ( result + 1 > 30 )
      t->at<u32>(68) = 0;
  }
  if ( t->at<u8>(29) && !t->at<u32>(68) )
  {
    v14 = shibyte(mem<f32>(v10 + (6 * t->at<u32>(60))));
    if ( v14 == 1 )
    {
      if ( t->at<u32>(64) == 2 )
      {
        t->at<u32>(68) = 1;
        t->at<u32>(32) = 0;
        set_fog(mem<f32>(v9 + (1)), mem<f32>(v9 + (2)), P(mem<u32>(reinterpret_cast<u8*>(v9) + 12)), 30);
      }
      else
      {
        set_fog(mem<f32>(v9 + (1)), mem<f32>(v9 + (2)), P(mem<u32>(reinterpret_cast<u8*>(v9) + 12)), 1);
        ++t->at<u8>(24);
      }
      result = 0;
      t->at<u8>(29) = 0;
      t->at<u32>(64) = 1;
    }
    else if ( v14 >= 1 )
    {
      if ( v14 < 3 )
      {
        v16 = -mem<f32>(&G<s32>(0x804A40C8));
        v17 = -mem<f32>(&G<s32>(0x804A40A8));
        v18 = get_sqrt((f32)((f32)((f32)v17 * (f32)v17) + (f32)((f32)v16 * (f32)v16)));
        v19 = (f32)((f32)v17 / (f32)v18);
        v20 = (f32)((f32)v16 / (f32)v18);
        v21 = get_cos(hiword(mem<f32>(v10 + (6 * t->at<u32>(60) + 5))));
        v22 = v21;
        v23 = get_sin(hiword(mem<f32>(v10 + (6 * t->at<u32>(60) + 5))));
        v24 = v23;
        v25 = get_sqrt((f32)((f32)((f32)v22 * (f32)v22) + (f32)((f32)v23 * (f32)v23)));
        v26 = (f32)((f32)((f32)v19 * (f32)((f32)v22 / (f32)v25)) + (f32)((f32)v20 * (f32)((f32)v24 / (f32)v25)));
        if ( t->at<u32>(64) == 1 )
        {
          v27 = 2.0;
          t->at<u32>(68) = 1;
          v28 = 8000.0;
          t->at<u32>(32) = 0;
          set_fog((f32)(v28 * (v27 + v26) + mem<f32>(v9 + (1))), mem<f32>(v9 + (2)), P(mem<u32>(reinterpret_cast<u8*>(v9) + 12)), 30);
        }
        else
        {
          set_fog((f32)(8000.0 * (2.0 + v26) + mem<f32>(v9 + (1))), mem<f32>(v9 + (2)), P(mem<u32>(reinterpret_cast<u8*>(v9) + 12)), 1);
        }
        t->at<u32>(64) = 2;
      }
    }
    else if ( v14 >= 0 )
    {
      v15 = mem<u32>(gc<u8>(0x802BDD08) + 4 * (32 * g_stage + g_area));
      set_fog(mem<f32>(v15 + 48), mem<f32>(v15 + 52), P(mem<u32>(v15 + 56)), 1);
      t->at<u8>(29) = 0;
      t->at<u32>(64) = 0;
      ++t->at<u8>(24);
    }
  }
  return;
}

// 800450C4 s04mdl_disp__FP7task_st
void s04mdl_disp(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  if ( mem<u8>(a1 + 24) == 1 )
  {
    a1 = P((u32)check_on( mem<f32>(mem<u32>(a1 + 116)), mem<f32>(mem<u32>(a1 + 116) + 4), mem<f32>(mem<u32>(a1 + 116) + 8), mem<f32>(mem<u32>(a1 + 116) + 12)));
    if ( a1 )
    {
      a1 = P((u32)&g_frameCount);
      t->at<u32>(64) = P(g_word21AC != 1);
    }
    else
    {
      t->at<u32>(64) = 0;
    }
  }
  else if ( !mem<u8>(a1 + 24) )
  {
    mem<u32>(a1 + 116) = P((char*)(gc<u8>(0x802C3264)) + 20 * mem<s16>(a1 + 42));
    { u64 id_ = name2id(P(mem<u32>(mem<u32>(a1 + 116) + 16))); v2 = (u32)(id_ >> 32); v3 = (u32)id_; }
    t->at<u32>(60) = P(v3);
    t->at<u32>(56) = P(v2);
    t->at<u32>(64) = 0;
    ++t->at<u8>(24);
  }
  if ( t->at<u32>(64) )
  {
    unit_matrix(P(&t->at<u8>(68)));
    trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(68)));
    return disp_mdl(P(&t->at<u8>(68)), mem<u64>(&t->at<u8>(56)), 0, 0, 0);
  }
  return;
}

// 800451E8 s05m03__FP7task_st
void s05m03(task_st* t) {
    s32 v2 = 0;
    f64 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
  if ( g_gameMode != 4 )
  {
    if ( !g_pauseCount )
    {
      if ( t->at<u8>(24) == 1 )
      {
        t->at<u16>(64) += t->at<u16>(66);
        t->at<u16>(68) += t->at<u16>(70);
      }
      else if ( !t->at<u8>(24) )
      {
        v2 = t->at<s16>(42);
        if ( v2 == 1 )
        {
          t->at<u16>(66) = 546;
          v6 = -31000.0f;
          t->at<u16>(70) = -218;
          v7 = 100.0f;
          t->at<f32>(72) = v6;
          v8 = 16000.0f;
          t->at<f32>(76) = v7;
          t->at<f32>(80) = v8;
          t->at<f32>(44) = t->at<f32>(44) - t->at<f32>(72);
          t->at<f32>(48) = t->at<f32>(48) - t->at<f32>(76);
          t->at<f32>(52) = t->at<f32>(52) - t->at<f32>(80);
          { u64 id_ = name2id("s05m03_2"); v9 = (u32)(id_ >> 32); v10 = (u32)id_; }
          t->at<u32>(60) = P(v10);
          t->at<u32>(56) = P(v9);
        }
        else if ( v2 >= 1 )
        {
          if ( v2 < 3 )
          {
            t->at<u16>(66) = -364;
            v11 = -31000.0f;
            t->at<u16>(70) = -218;
            v12 = 100.0f;
            t->at<f32>(72) = v11;
            v13 = 16000.0f;
            t->at<f32>(76) = v12;
            t->at<f32>(80) = v13;
            t->at<f32>(44) = t->at<f32>(44) - t->at<f32>(72);
            t->at<f32>(48) = t->at<f32>(48) - t->at<f32>(76);
            t->at<f32>(52) = t->at<f32>(52) - t->at<f32>(80);
            { u64 id_ = name2id("s05m03_3"); v14 = (u32)(id_ >> 32); v15 = (u32)id_; }
            t->at<u32>(60) = P(v15);
            t->at<u32>(56) = P(v14);
          }
        }
        else if ( v2 >= 0 )
        {
          t->at<u16>(66) = -218;
          v3 = 0.0f;
          t->at<u16>(70) = 0;
          t->at<f32>(72) = v3;
          t->at<f32>(76) = v3;
          t->at<f32>(80) = v3;
          { u64 id_ = name2id("s05m03_1"); v4 = (u32)(id_ >> 32); v5 = (u32)id_; }
          t->at<u32>(60) = P(v5);
          t->at<u32>(56) = P(v4);
        }
        t->at<u16>(64) = 0;
        t->at<u16>(68) = 0;
        ++t->at<u8>(24);
      }
    }
    unit_matrix(P(&t->at<u8>(84)));
    rot_y_matrix(t->at<u16>(64), P(&t->at<u8>(84)));
    trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(84)));
    rot_y_matrix(t->at<u16>(68), P(&t->at<u8>(84)));
    trans_matrix(t->at<f32>(72), t->at<f32>(76), t->at<f32>(80), P(&t->at<u8>(84)));
    return disp_mdl(P(&t->at<u8>(84)), mem<u64>(&t->at<u8>(56)), 0, 0, 0);
  }
  return;
}

// 80045428 s0706_03__FP7task_st
void s0706_03(task_st* t) {
    s16 v1 = 0;
    f64 v2 = 0;
    f64 v3 = 0;
    s32 v5 = 0;
    u64 v6 = 0;

  if ( !t->at<u8>(24) )
    t->at<u8>(24) = 1;
  v5 = t->at<s16>(42);
  if ( v5 == 2 )
  {
    v1 = 0x8000;
    v3 = t->at<f32>(44);
    v2 = (f32)(2000.0f + t->at<f32>(52));
  }
  else if ( v5 >= 2 )
  {
    if ( v5 < 4 )
    {
      v1 = 0x8000;
      v3 = t->at<f32>(44);
      v2 = (f32)(2000.0f + t->at<f32>(52));
    }
  }
  else if ( t->at<u16>(42) )
  {
    if ( v5 >= 0 )
    {
      v1 = 0;
      v3 = t->at<f32>(44);
      v2 = (f32)(t->at<f32>(52) - 2000.0f);
    }
  }
  else
  {
    v1 = 0x4000;
    v2 = t->at<f32>(52);
    v3 = (f32)(t->at<f32>(44) - 2000.0f);
  }
  clg_floor_check(v3, v2, P(&t->at<u8>(48)), nullptr, nullptr);
  unit_matrix(P(&t->at<u8>(56)));
  trans_matrix(0.0f, 0.0f, -200.0f, P(&t->at<u8>(56)));
  rot_y_matrix(v1, P(&t->at<u8>(56)));
  trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(56)));
  v6 = name2id("k04");
  return disp_mdl2(P(&t->at<u8>(56)), v6, 0xFFFFFFFF, 3, 17, 0, 0.0f, 0.0f, 0);
}

// 80045594 s0706_02__FP7task_st
void s0706_02(task_st* t) {
    s16 v1 = 0;
    s32 v3 = 0;
    u64 v4 = 0;

  v3 = t->at<s16>(42);
  if ( v3 == 1 )
  {
    v1 = -16384;
  }
  else if ( v3 >= 1 )
  {
    if ( v3 < 3 )
      v1 = 0;
  }
  else if ( v3 >= 0 )
  {
    v1 = 0x8000;
  }
  unit_matrix(P(&t->at<u8>(56)));
  rot_y_matrix(v1, P(&t->at<u8>(56)));
  trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(56)));
  v4 = name2id("k20");
  return disp_mdl(P(&t->at<u8>(56)), v4, 0, 0, -1);
}

// 80045654 s0706_01__FP7task_st
void s0706_01(task_st* t) {
    u64 v1 = 0;
    s16 v2 = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    u64 v6 = 0;
    u64 v7 = 0;
    u64 v8 = 0;
    u64 v9 = 0;
    u64 v10 = 0;
    u64 v11 = 0;

  switch ( t->at<u16>(42) )
  {
    case 0:
    case 8:
      v6 = name2id("k05");
      v1 = v6;
      v3 = t->at<f32>(52);
      v2 = 0x4000;
      v4 = (f32)(t->at<f32>(44) - 2000.0f);
      break;
    case 1:
      v7 = name2id("k06");
      v1 = v7;
      v4 = t->at<f32>(44);
      v2 = 0;
      v3 = (f32)(t->at<f32>(52) - 2000.0f);
      break;
    case 2:
      v8 = name2id("k05");
      v1 = v8;
      v3 = t->at<f32>(52);
      v2 = -16384;
      v4 = (f32)(2000.0f + t->at<f32>(44));
      break;
    case 3:
    case 4:
    case 6:
    case 9:
      v11 = name2id("k06");
      v1 = v11;
      v3 = t->at<f32>(52);
      v2 = 0x4000;
      v4 = (f32)(t->at<f32>(44) - 2000.0f);
      break;
    case 5:
      v9 = name2id("k05");
      v1 = v9;
      v4 = t->at<f32>(44);
      v2 = 0;
      v3 = (f32)(t->at<f32>(52) - 2000.0f);
      break;
    case 7:
      v10 = name2id("k06");
      v1 = v10;
      v4 = t->at<f32>(44);
      v3 = (f32)(2000.0f + t->at<f32>(52));
      v2 = 0x8000;
      break;
    default:
      break;
  }
  clg_floor_check(v4, v3, P(&t->at<u8>(48)), nullptr, nullptr);
  unit_matrix(P(&t->at<u8>(56)));
  trans_matrix(0.0f, 0.0f, -200.0f, P(&t->at<u8>(56)));
  rot_y_matrix(v2, P(&t->at<u8>(56)));
  trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(56)));
  return disp_mdl2(P(&t->at<u8>(56)), v1, 0xFFFFFFFF, 3, 17, 0, 0.0f, 0.0f, 0);
}

// 800458C4 s0706_00__FP7task_st
void s0706_00(task_st* t) {
    alignas(8) u8 frame_[176] = {};  // original stack layout
    f32 (&v60)[4] = *reinterpret_cast<f32 (*)[4]>(frame_ + 8);
    f64& v61 = *reinterpret_cast<f64*>(frame_ + 24);
    f64& v62 = *reinterpret_cast<f64*>(frame_ + 32);
    f64& v63 = *reinterpret_cast<f64*>(frame_ + 40);
    f64& v64 = *reinterpret_cast<f64*>(frame_ + 48);
    s32& v66 = *reinterpret_cast<s32*>(frame_ + 60);
    f64& v67 = *reinterpret_cast<f64*>(frame_ + 64);
    f64& v68 = *reinterpret_cast<f64*>(frame_ + 72);
    s32& v70 = *reinterpret_cast<s32*>(frame_ + 84);
    f64& v71 = *reinterpret_cast<f64*>(frame_ + 88);
    s16 v1 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    s32 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    s32 v14 = 0;
    f64 v15 = 0;
    f64 v16 = 0;
    f64 v17 = 0;
    f64 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;
    u64 v22 = 0;
    s16 v24 = 0;
    s16 v25 = 0;
    s16 v26 = 0;
    s16 v27 = 0;
    f64 v28 = 0;
    s32 v29 = 0;
    s32 v30 = 0;
    f64 v31 = 0;
    f64 v32 = 0;
    f64 v33 = 0;
    f64 v34 = 0;
    f64 v35 = 0;
    f64 v36 = 0;
    f64 v38 = 0;
    f64 v39 = 0;
    s32 v40 = 0;
    s32 v41 = 0;
    s32 v42 = 0;
    f64 v43 = 0;
    f64 v44 = 0;
    f64 v45 = 0;
    s16 v46 = 0;
    s32 v47 = 0;
    f64 v48 = 0;
    f64 v49 = 0;
    f64 v50 = 0;
    s16 v51 = 0;
    s32 v52 = 0;
    f64 v53 = 0;
    f64 v54 = 0;
    f64 v55 = 0;
    s16 v56 = 0;

  v6 = (s8)t->at<u8>(24);
  if ( v6 == 1 )
  {
    v19 = t->at<s16>(42);
    if ( v19 == 2 )
    {
      if ( check_flag(1050) && (g_sclCur == 1 || g_sclNext == 1) )
      {
        t->at<u32>(212) = 3;
        Se_On(0, 593, 0);
        Se_PanChange(0, 593, P(&t->at<u8>(188)));
        ++t->at<u8>(24);
      }
    }
    else if ( v19 >= 2 )
    {
      if ( v19 < 4 && check_flag(1051) && (!g_sclCur || !g_sclNext) )
      {
        t->at<u32>(212) = 3;
        Se_On(0, 594, 0);
        Se_PanChange(0, 594, P(&t->at<u8>(188)));
        ++t->at<u8>(24);
      }
    }
    else if ( t->at<u16>(42) )
    {
      if ( v19 >= 0 && check_flag(1049) && (g_sclCur == 2 || g_sclNext == 2) )
      {
        t->at<u32>(212) = 3;
        Se_On(0, 518, 0);
        Se_PanChange(0, 518, P(&t->at<u8>(188)));
        ++t->at<u8>(24);
      }
    }
    else if ( check_flag(1048) && (g_sclCur == 3 || g_sclNext == 3) )
    {
      t->at<u32>(212) = 3;
      Se_On(0, 517, 0);
      Se_PanChange(0, 517, P(&t->at<u8>(188)));
      ++t->at<u8>(24);
    }
  }
  else if ( v6 >= 1 )
  {
    if ( v6 < 3 && !(mem<s32>(gc<u8>(0x804A2060) + 4 * (0)) % 0xAu) )
    {
      if ( g_pauseCount )
      {
        v60[2] = 500000.0f;
        v60[1] = 500000.0f;
        v60[0] = 500000.0f;
        v20 = t->at<s16>(42);
        if ( v20 == 2 )
        {
          Se_PanChange(0, 593, P(v60));
        }
        else if ( v20 >= 2 )
        {
          if ( v20 < 4 )
            Se_PanChange(0, 594, P(v60));
        }
        else if ( t->at<u16>(42) )
        {
          if ( v20 >= 0 )
            Se_PanChange(0, 518, P(v60));
        }
        else
        {
          Se_PanChange(0, 517, P(v60));
        }
      }
      else
      {
        v21 = t->at<s16>(42);
        if ( v21 == 2 )
        {
          Se_PanChange(0, 593, P(&t->at<u8>(188)));
        }
        else if ( v21 >= 2 )
        {
          if ( v21 < 4 )
            Se_PanChange(0, 594, P(&t->at<u8>(188)));
        }
        else if ( t->at<u16>(42) )
        {
          if ( v21 >= 0 )
            Se_PanChange(0, 518, P(&t->at<u8>(188)));
        }
        else
        {
          Se_PanChange(0, 517, P(&t->at<u8>(188)));
        }
      }
    }
  }
  else if ( v6 >= 0 )
  {
    t->at<u32>(212) = 0;
    v7 = t->at<s16>(42);
    if ( v7 == 2 )
    {
      v1 = 0x4000;
    }
    else if ( v7 >= 2 )
    {
      if ( v7 < 4 )
        v1 = -16384;
    }
    else if ( t->at<u16>(42) )
    {
      if ( v7 >= 0 )
        v1 = 0;
    }
    else
    {
      v1 = -16384;
    }
    unit_matrix(P(&t->at<u8>(56)));
    rot_y_matrix(v1, P(&t->at<u8>(56)));
    trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(56)));
    v8 = 0.0f;
    t->at<f32>(152) = -500.0f;
    v9 = -50.0f;
    t->at<f32>(156) = v8;
    t->at<f32>(160) = v9;
    rot_trans_vect(P(&t->at<u8>(152)), P(&t->at<u8>(152)), P(&t->at<u8>(56)));
    t->at<f32>(176) = t->at<f32>(152);
    t->at<f32>(180) = t->at<f32>(156);
    t->at<f32>(184) = t->at<f32>(160);
    t->at<f32>(164) = t->at<f32>(176);
    t->at<f32>(168) = t->at<f32>(180);
    t->at<f32>(172) = t->at<f32>(184);
    t->at<u16>(224) = P(rand() % 12);
    t->at<u16>(226) = P(rand() % 12);
    v10 = rand();
    v11 = 0.0f;
    v12 = -2000.0f;
    v13 = -200.0f;
    t->at<u16>(228) = P(v10 % 12);
    t->at<f32>(188) = v11;
    t->at<f32>(192) = v12;
    t->at<f32>(196) = v13;
    rot_trans_vect(P(&t->at<u8>(188)), P(&t->at<u8>(188)), P(&t->at<u8>(56)));
    t->at<u16>(230) = 20;
    t->at<u32>(216) = 1;
    t->at<u32>(220) = 0;
    v14 = rand();
    v15 = 0.0f;
    v16 = 0.0f;
    v17 = 0.0f;
    v18 = 2.0f;
    v61 = ((v14 % 360) << 16) ^ 0x80000000;
    v62 = (s32)(((f64)(s32)(((v14 % 360) << 16))) / 360.0);
    t->at<u16>(232) = P(loword(v62));
    make_eparts(2372, v15, v16, v17, v18, P(&t->at<u8>(104)), P(&t->at<u8>(212)), nullptr, P(t));
    ++t->at<u8>(24);
  }
  v22 = name2id("k23");
  disp_mdl(P(&t->at<u8>(56)), v22, 0, 0, -1);
  if ( t->at<u32>(212) )
  {
    if ( (mem<s32>(gc<u8>(0x804A2060) + 4 * (0)) & 1) != 0 )
    {
      v24 = t->at<u16>(224) + 1;
      t->at<u16>(224) = P(v24);
      if ( v24 > 12 )
        t->at<u16>(224) = 0;
      v25 = t->at<u16>(226) + 1;
      t->at<u16>(226) = P(v25);
      if ( v25 > 12 )
        t->at<u16>(226) = 0;
      v26 = t->at<u16>(228) + 1;
      t->at<u16>(228) = P(v26);
      if ( v26 > 12 )
        t->at<u16>(228) = 0;
      if ( t->at<u32>(216) == 1 )
      {
        v27 = t->at<u16>(230) + 1;
        t->at<u16>(230) = P(v27);
        if ( v27 > 30 )
        {
          v62 = rnd(200) ^ 0x80000000;
          t->at<f32>(188) = (f64)(s32)(rnd(200));
          v61 = (rnd(200) - 2000) ^ 0x80000000;
          v28 = -200.0f;
          t->at<f32>(192) = (f64)(s32)((rnd(200) - 2000));
          t->at<f32>(196) = v28;
          rot_trans_vect(P(&t->at<u8>(188)), P(&t->at<u8>(188)), P(&t->at<u8>(56)));
          t->at<u32>(216) = 0;
          t->at<u32>(220) = P(rand() % 10);
          t->at<u16>(230) = 20;
          v29 = rand();
          v63 = ((v29 % 360) << 16) ^ 0x80000000;
          v64 = (s32)(((f64)(s32)(((v29 % 360) << 16))) / 360.0);
          t->at<u16>(232) = P(loword(v64));
        }
      }
    }
    if ( !t->at<u32>(216) )
    {
      v30 = t->at<u32>(220);
      t->at<u32>(220) = P(v30 - 1);
      if ( v30 - 1 <= 0 )
      {
        t->at<u32>(216) = 1;
        t->at<u32>(220) = 0;
      }
    }
    v31 = 5000.0f;
    v32 = (f32)(t->at<f32>(156) - 50.0f);
    t->at<f32>(156) = t->at<f32>(156) - 50.0f;
    if ( v32 < (f32)(t->at<f32>(48) - (f32)v31) )
      t->at<f32>(156) = t->at<f32>(48) - 600.0f;
    v33 = 5000.0f;
    v34 = (f32)(t->at<f32>(168) - 100.0f);
    t->at<f32>(168) = t->at<f32>(168) - 100.0f;
    if ( v34 < (f32)(t->at<f32>(48) - (f32)v33) )
      t->at<f32>(168) = t->at<f32>(48) - 600.0f;
    v35 = 5000.0f;
    v36 = (f32)(t->at<f32>(180) - 120.0f);
    t->at<f32>(180) = t->at<f32>(180) - 120.0f;
    if ( v36 < (f32)(t->at<f32>(48) - (f32)v35) )
      t->at<f32>(180) = t->at<f32>(48) - 600.0f;
    v38 = 360.0;
    v39 = 1500.0f;
    v40 = 0;
    v41 = 0;
    do
    {
      v42 = rand();
      v43 = (f32)(t->at<f32>(156) - (f32)v39);
      v62 = v41 ^ 0x80000000;
      v44 = t->at<f32>(152);
      v45 = t->at<f32>(160);
      v64 = ((v42 % 360) << 16) ^ 0x80000000;
      v46 = t->at<u16>(224);
      v63 = (s32)(((f64)(s32)(((v42 % 360) << 16))) / v38);
      disp_sprite3d2( v44, (f32)((f32)v43 - (f32)((f64)(s32)(v41))), v45, 0, (s16)(v63), 10, v46, 1.5f, 1.5f, 0x64FF9BFFu);
      v47 = rand();
      v48 = (f32)(t->at<f32>(168) - (f32)v39);
      v67 = v41 ^ 0x80000000;
      v49 = t->at<f32>(164);
      v50 = t->at<f32>(172);
      v61 = ((v47 % 360) << 16) ^ 0x80000000;
      v51 = t->at<u16>(226);
      v66 = (s32)(((f64)(s32)(((v47 % 360) << 16))) / v38);
      disp_sprite3d2( v49, (f32)((f32)v48 - (f32)((f64)(s32)(v41))), v50, 0, v66, 10, v51, 1.5f, 1.5f, 0x64FF9BFFu);
      v52 = rand();
      v53 = (f32)(t->at<f32>(180) - (f32)v39);
      v71 = v41 ^ 0x80000000;
      v54 = t->at<f32>(176);
      v55 = t->at<f32>(184);
      v68 = ((v52 % 360) << 16) ^ 0x80000000;
      v56 = t->at<u16>(228);
      v70 = (s32)(((f64)(s32)(((v52 % 360) << 16))) / v38);
      disp_sprite3d2( v54, (f32)((f32)v53 - (f32)((f64)(s32)(v41))), v55, 0, v70, 10, v56, 1.5f, 1.5f, 0x64FF9BFFu);
      if ( t->at<u32>(216) )
        disp_sprite3d2( t->at<f32>(188), t->at<f32>(192), t->at<f32>(196), 0, t->at<u16>(232), 10, t->at<u16>(230), 1.0f, 1.0f, 0x64FF9BFFu);
      unit_matrix(P(&t->at<u8>(104)));
      trans_matrix( t->at<f32>(164), (f32)(t->at<f32>(168) - (f32)v39), t->at<f32>(172), P(&t->at<u8>(104)));
      ++v40;
      v41 += 100;
    }
    while ( v40 < 2 );
  }
  return;
}

// 8004632C s07_evt__FP7task_st
void s07_evt(task_st* t) {
    s32 v2 = 0;
    s8 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    s32 v7 = 0;
    f64 v8 = 0;
    s32 v9 = 0;
    u64 v10 = 0;

  v2 = (s8)t->at<u8>(24);
  if ( v2 == 2 )
  {
    t->at<f32>(48) = t->at<f32>(48) + t->at<f32>(104);
    v6 = (f32)(t->at<f32>(48) + t->at<f32>(104));
    g_plY = t->at<f32>(48) + t->at<f32>(104);
    g_plFloorY = v6;
    if ( check_flag(1062) )
    {
      v7 = t->at<u8>(25) + 1;
      t->at<u8>(25) = P(v7);
      if ( v7 == 50 )
      {
        flag_off(1063);
        flag_off(1064);
        v8 = t->at<f32>(48);
        g_plY = t->at<f32>(48);
        g_plFloorY = v8;
        t->at<u8>(25) = 0;
        --t->at<u8>(24);
      }
    }
  }
  else if ( v2 >= 2 )
  {
    if ( v2 < 4 )
    {
      v9 = t->at<u8>(25) + 1;
      t->at<u8>(25) = P(v9);
      if ( v9 == 2 )
      {
        g_plY = t->at<f32>(48) + t->at<f32>(104);
      }
      else if ( (s8)t->at<u8>(25) > 2 )
      {
        t->at<f32>(48) = t->at<f32>(48) + t->at<f32>(104);
        g_plY = t->at<f32>(48) + t->at<f32>(104);
      }
    }
  }
  else if ( t->at<u8>(24) )
  {
    if ( v2 >= 0 )
    {
      if ( check_flag(1062) && (v3 = t->at<u8>(25) + 1, t->at<u8>(25) = v3, v3 >= 2) || !check_flag(1062) )
      {
        t->at<f32>(104) = 0.0f;
        t->at<u8>(25) = 0;
        clg_floor_check(t->at<f32>(44), t->at<f32>(52), P(&t->at<u8>(48)), nullptr, nullptr);
        if ( check_flag(1062) )
        {
          if ( check_flag(1063) )
          {
            v4 = -40.0f;
            t->at<f32>(48) = t->at<f32>(48) + 2000.0f;
            t->at<f32>(104) = v4;
            g_plY = t->at<f32>(48) + t->at<f32>(104);
            ++t->at<u8>(24);
          }
          if ( check_flag(1064) )
          {
            v5 = 40.0f;
            t->at<f32>(48) = t->at<f32>(48) - 2000.0f;
            t->at<f32>(104) = v5;
            g_plY = t->at<f32>(48) + t->at<f32>(104);
            ++t->at<u8>(24);
          }
        }
        else
        {
          if ( check_flag(1063) )
          {
            t->at<f32>(104) = -40.0f;
            t->at<u8>(24) = 3;
          }
          if ( check_flag(1064) )
          {
            t->at<f32>(104) = 40.0f;
            t->at<u8>(24) = 3;
          }
        }
      }
    }
  }
  else
  {
    if ( g_gameMode == 4 )
      t->at<u8>(24) = 4;
    t->at<u8>(25) = 0;
    ++t->at<u8>(24);
  }
  unit_matrix(P(&t->at<u8>(56)));
  trans_matrix( t->at<f32>(44), (f32)(150.0f + t->at<f32>(48)), t->at<f32>(52), P(&t->at<u8>(56)));
  v10 = name2id("s07m01");
  return disp_mdl(P(&t->at<u8>(56)), v10, 0, 0, 0);
}

// 8004664C s0401_door__FP7task_st
void s0401_door(task_st* t) {
    s32 v2 = 0;
    s32 result = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    bool v12 = 0;
    bool v13 = 0;
    u64 v14 = 0;
    u32 v15[2] = {};
    f64 v16 = 0;
    s32 v18 = 0;

  v2 = t->at<u8>(24);
  result = mem<u8>(gc<u8>(0x805AE3E4));
  v15[0] = mem<u8>(gc<u8>(0x805AE3E0));
  v15[1] = mem<u8>(gc<u8>(0x805AE3E4));
  if ( v2 == 1 )
  {
    if ( t->at<u32>(128) != check_flag(P(t->at<u32>(132))) )
    {
      if ( check_flag(P(t->at<u32>(132))) )
      {
        if ( !t->at<u16>(120) )
        {
          Se_On(0, 534, 0);
          t->at<u16>(120) = 1;
        }
        v9 = (f32)(t->at<f32>(104) + t->at<f32>(108));
        t->at<f32>(104) = t->at<f32>(104) + t->at<f32>(108);
        if ( v9 >= t->at<f32>(112) )
        {
          t->at<f32>(104) = t->at<f32>(112);
          t->at<u32>(128) = P(check_flag(P(t->at<u32>(132))));
          t->at<u16>(120) = 0;
        }
      }
      else
      {
        if ( !t->at<u16>(120) )
        {
          Se_On(0, 535, 0);
          t->at<u16>(120) = 1;
        }
        v10 = 0.0f;
        v11 = (f32)(t->at<f32>(104) - t->at<f32>(108));
        v12 = v11 < 0.0f;
        v13 = v11 == 0.0f;
        t->at<f32>(104) = t->at<f32>(104) - t->at<f32>(108);
        if ( v12 || v13 )
        {
          t->at<f32>(104) = v10;
          t->at<u32>(128) = P(check_flag(P(t->at<u32>(132))));
          t->at<u16>(120) = 0;
        }
      }
    }
    unit_matrix(P(&t->at<u8>(56)));
    trans_matrix(0.0f, -t->at<f32>(104), 0.0f, P(&t->at<u8>(56)));
    rot_y_matrix(t->at<u16>(118), P(&t->at<u8>(56)));
    trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(56)));
    v14 = name2id(P(t->at<u32>(124)));
    return disp_mdl(P(&t->at<u8>(56)), v14, 0, 0, 0);
  }
  else if ( !v2 )
  {
    v4 = 0.0f;
    t->at<u16>(116) = P(mem<s32>(gc<u8>(0x802C1EC0) + 4 * (6 * t->at<s16>(42))));
    t->at<u32>(124) = P(mem<s32>(gc<u8>(0x802C1EC0) + 4 * (6 * t->at<s16>(42) + 1)));
    t->at<f32>(104) = v4;
    if ( t->at<u16>(116) )
      t->at<f32>(112) = 1990.0f;
    else
      t->at<f32>(112) = 2990.0f;
    v5 = 0.0f;
    t->at<f32>(108) = 100.0f;
    v6 = 50.0f;
    t->at<f32>(104) = v5;
    clg_floor_check( t->at<f32>(44), (f32)(t->at<f32>(52) - (f32)v6), P(&t->at<u8>(48)), nullptr, nullptr);
    v7 = 0;
    t->at<f32>(48) = t->at<f32>(48) - 50.0f;
    if ( g_area != 3 )
    {
      if ( g_area >= 3 )
      {
        if ( g_area == 5 )
        {
          v7 = 3;
        }
        else if ( g_area < 5 )
        {
          v7 = 2;
        }
      }
      else if ( g_area == 1 )
      {
        v7 = 0;
      }
      else if ( g_area >= 1 )
      {
        v7 = 1;
      }
    }
    v8 = mem<s16>((u32)(v15) + 2 * (v7));
    v16 = (5898240 * v8) ^ 0x80000000;
    v18 = (s32)(((f64)(s32)((5898240 * v8))) / 360.0);
    t->at<u16>(118) = P(v18);
    t->at<u32>(132) = 918;
    t->at<u32>(128) = P(check_flag(P(t->at<u32>(132))));
    t->at<u16>(120) = 0;
    ++t->at<u8>(24);
  }
  return;
}

// 8004695C s0703_door__FP7task_st
void s0703_door(task_st* t) {
    alignas(8) u8 frame_[208] = {};  // original stack layout
    u32 (&v32)[3] = *reinterpret_cast<u32 (*)[3]>(frame_ + 16);
    u32 (&v33)[7] = *reinterpret_cast<u32 (*)[7]>(frame_ + 28);
    f64 (&v34)[5] = *reinterpret_cast<f64 (*)[5]>(frame_ + 56);
    f64& v35 = *reinterpret_cast<f64*>(frame_ + 96);
    char& v36 = *reinterpret_cast<char*>(frame_ + 104);
    u32* v1 = nullptr;
    s32* v3 = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    u64 v7 = 0;
    u64 v8 = 0;
    u64 v9 = 0;
    u64 v10 = 0;
    u64 v11 = 0;
    u64 v12 = 0;
    u8* v13 = nullptr;
    s32 v14 = 0;
    u8* v15 = nullptr;
    u8* v16 = nullptr;
    u32* v17 = nullptr;
    s16* v18 = nullptr;
    f32* v19 = nullptr;
    s32 v20 = 0;
    s32 v21 = 0;
    u8* v22 = nullptr;
    u32* v23 = nullptr;
    u8* v24 = nullptr;
    u8* v25 = nullptr;
    u8* v26 = nullptr;
    s32 v27 = 0;
    s32 v28 = 0;
    s16 v29 = 0;
    s32 result = 0;
    u64 v31 = 0;

  v1 = P((u32*)&v35 + 1);
  v3 = P((s32*)(gc<u8>(0x8024DAE0)));
  v4 = 9;
  do
  {
    v5 = mem<s32>(v3 + (1));
    v3 += 2;
    v6 = mem<s32>(v3);
    mem<u32>(v1 + (1)) = P(v5);
    v1 += 2;
    mem<u32>(v1) = P(v6);
    --v4;
  }
  while ( v4 );
  v32[0] = mem<s32>(gc<u8>(0x8024DB2C));
  v32[1] = mem<s32>(gc<u8>(0x8024DB30));
  v32[2] = mem<s32>(gc<u8>(0x8024DB34));
  v35 = mem<f64>(gc<u8>(0x8024DB60));
  v7 = name2id("s07e02");
  v34[0] = v7;
  v8 = name2id("s07e01");
  v34[1] = v8;
  v9 = name2id("s07e01");
  v34[2] = v9;
  v10 = name2id("s07e00");
  v34[3] = v10;
  v11 = name2id("s07e00");
  v34[4] = v11;
  v12 = name2id("s07e00");
  v13 = P(&t->at<u8>(24));
  v14 = (s8)t->at<u8>(24);
  v35 = v12;
  v33[0] = mem<s32>(gc<u8>(0x8024DB68));
  v33[1] = mem<s32>(gc<u8>(0x8024DB6C));
  v33[2] = mem<s32>(gc<u8>(0x8024DB70));
  v33[3] = mem<s32>(gc<u8>(0x8024DB74));
  v33[4] = mem<s32>(gc<u8>(0x8024DB78));
  v33[5] = mem<s32>(gc<u8>(0x8024DB7C));
  if ( v14 == 1 )
  {
    v21 = 0;
    v22 = P(&t->at<u8>(24));
    v23 = P(v33);
    do
    {
      if ( check_flag(P(mem<u32>(v23))) && at<s16>(v22, 368) == -1 )
      {
        at<u16>(v22, 368) = 0;
        Se_On(0, 509, 0);
      }
      ++v21;
      v22 += 2;
      ++v23;
    }
    while ( v21 < 6 );
  }
  else if ( !v14 )
  {
    v15 = P(&t->at<u8>(24));
    v16 = P(&t->at<u8>(24));
    v17 = P(v33);
    v18 = P((s16*)v32);
    v19 = P((f32*)&v36);
    v20 = 0;
    do
    {
      if ( check_flag(P(mem<u32>(v17))) )
        at<u16>(v15, 368) = 1;
      else
        at<u16>(v15, 368) = -1;
      at<u16>(v15, 380) = 255;
      unit_matrix(P(v13 + 320));
      unit_matrix(P(v16 + 32));
      rot_y_matrix(mem<s16>(v18), P(v16 + 32));
      trans_matrix(mem<f32>(v19), mem<f32>(v19 + (1)), mem<f32>(v19 + (2)), P(v16 + 32));
      ++v20;
      v15 += 2;
      v16 += 48;
      ++v18;
      v19 += 3;
      ++v17;
    }
    while ( v20 < 6 );
    ++*v13;
  }
  v24 = P(v13);
  v25 = P(v13);
  v26 = P((u64*)v34);
  v27 = 0;
  do
  {
    v28 = at<s16>(v24, 368);
    if ( (u16)v28 )
    {
      if ( v28 == 1 )
        at<u16>(v24, 380) = 0;
    }
    else
    {
      v29 = at<u16>(v24, 380) - 5;
      at<u16>(v24, 380) = P(v29);
      if ( v29 < 0 )
      {
        at<u16>(v24, 380) = 0;
        at<u16>(v24, 368) = 1;
        if ( check_flag(1053) && !v27 )
          Se_On(0, 50, 0);
        if ( check_flag(1054) && v27 >= 1 && v27 <= 2 )
          Se_On(0, 50, 0);
        if ( check_flag(1055) && v27 >= 3 )
          Se_On(0, 50, 0);
      }
    }
    disp_mdl2( P(v25 + 32), mem<u64>(v26), at<s16>(v24, 380) | (at<s16>(v24, 380) << 8) | (at<s16>(v24, 380) << 24) | (at<s16>(v24, 380) << 16), 4, 20, 0, 0.0f, 0.0f, 0);
    ++v27;
    ++v26;
    v25 += 48;
    v24 += 2;
  }
  while ( v27 < 6 );
  result = (s32)&g_frameCount;
  if ( g_area == 3 )
  {
    v31 = name2id("s0704_1");
    return disp_mdl(P(v13 + 320), v31, 0, 0, 0);
  }
  return;
}

// 80046D20 s1005_sky__FP7task_st
void s1005_sky(task_st* t) {
  return set_bg3d_projection(1.0f);
}

// 80046D44 s0105_kaminari__FP7task_st
void s0105_kaminari(task_st* t) {
    alignas(8) u8 frame_[592] = {};  // original stack layout
    f64& v54 = *reinterpret_cast<f64*>(frame_ + 496);
    s32& v56 = *reinterpret_cast<s32*>(frame_ + 508);
    s32& v58 = *reinterpret_cast<s32*>(frame_ + 516);
    s32& v60 = *reinterpret_cast<s32*>(frame_ + 524);
    s32& v62 = *reinterpret_cast<s32*>(frame_ + 532);
    f64& v63 = *reinterpret_cast<f64*>(frame_ + 536);
    s16 v13 = 0;
    s16 v14 = 0;
    s32 v15 = 0;
    s16 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    f64 v21 = 0;
    u32 v22 = 0;
    u64 v23 = 0;
    u32 v24 = 0;
    u64 v25 = 0;
    u32 v26 = 0;
    u64 v27 = 0;
    u32 v28 = 0;
    u64 v29 = 0;
    u32 v30 = 0;
    u64 v31 = 0;
    f64 v32 = 0;
    u32 v33 = 0;
    u64 v34 = 0;
    u32 v35 = 0;
    u64 v36 = 0;
    u32 v37 = 0;
    u64 v38 = 0;
    u32 v39 = 0;
    u64 v40 = 0;
    u32 v41 = 0;
    u64 v42 = 0;
    u32 v43 = 0;
    u64 v44 = 0;
    u64 v45 = 0;
    u8 v46 = 0;
    s32 v47 = 0;
    u64 v48 = 0;
    u64 v50 = 0;
  v13 = 0;
  v14 = 0;
  v15 = (s8)t->at<u8>(24);
  if ( v15 == 2 )
  {
    if ( !g_pauseCount )
    {
      if ( !(rand() % 240) )
        t->at<u32>(32) = 0;
      if ( (s32)++t->at<u32>(32) >= 40 )
      {
        t->at<u32>(32) = 0;
        t->at<u8>(24) = 1;
      }
    }
    v17 = 3 * t->at<u32>(32);
    v14 = (u8)mem<u32>(gc<u8>(0x8024D900) + 4 * (v17 + 4));
    v13 = (u8)mem<u32>(gc<u8>(0x8024D900) + 4 * (v17 + 5));
  }
  else if ( v15 >= 2 )
  {
    if ( v15 < 4 )
    {
      if ( !g_pauseCount )
      {
        if ( !(rand() % 240) )
          t->at<u32>(32) = 0;
        if ( (s32)++t->at<u32>(32) >= 80 )
        {
          t->at<u32>(32) = 0;
          t->at<u8>(24) = 1;
        }
      }
      v18 = 3 * t->at<u32>(32);
      v14 = (u8)mem<u32>(gc<u8>(0x8024D9F0) + 4 * (v18 + 4));
      v13 = (u8)mem<u32>(gc<u8>(0x8024D9F0) + 4 * (v18 + 5));
    }
  }
  else if ( t->at<u8>(24) )
  {
    if ( v15 >= 0 )
    {
      v16 = rand();
      if ( v16 % 180 )
      {
        if ( (s16)(v16 % 180) == 1 )
        {
          t->at<u32>(32) = 0;
          t->at<u8>(24) = 3;
        }
      }
      else
      {
        t->at<u32>(32) = 0;
        t->at<u8>(24) = 2;
      }
    }
  }
  else
  {
    Se_On(0, 494, 0);
    Se_Change(0, 494, 110, 64, 64);
    t->at<u16>(156) = 0;
    t->at<u8>(24) = 1;
  }
  v19 = t->at<u32>(32);
  if ( v19 == 7 || v19 == 26 )
  {
    Se_On(0, 493, 0);
    Se_Change(0, 493, 120, 64, 64);
  }
  if ( g_pauseCount )
  {
    Se_Change(0, 494, 0, 64, 64);
    t->at<u16>(156) = 1;
  }
  else if ( t->at<u16>(156) )
  {
    Se_Change(0, 494, 110, 64, 64);
    t->at<u16>(156) = 0;
  }
  unit_matrix(P(&t->at<u8>(60)));
  v20 = t->at<s16>(42);
  if ( (u16)v20 )
  {
    v63 = v13 ^ 0x80000000;
    v32 = -(0.39215686274509803 * ((f64)(s32)(v13)) - 100.0);
    v62 = (s32)v32;
    if ( v20 == 1 )
    {
      v33 = set_rgba(0xFFFFFFFF, (s32)v32);
      v34 = name2id("S_PIKA00");
      disp_mdl2(P(&t->at<u8>(60)), v34, v33, 3, 20, 0, 0.0f, 0.0f, 0);
      v60 = (s32)v32;
    }
    else
    {
      v37 = set_rgba(0xFFFFFFFF, (s32)v32);
      v38 = name2id("S_PIKA01");
      disp_mdl2(P(&t->at<u8>(60)), v38, v37, 3, 20, 0, 0.0f, 0.0f, 0);
      v60 = (s32)v32;
      v39 = set_rgba(0xFFFFFFFF, (s32)v32);
      v40 = name2id("S_PIKA02");
      disp_mdl2(P(&t->at<u8>(60)), v40, v39, 3, 20, 0, 0.0f, 0.0f, 0);
      v58 = (s32)v32;
      v41 = set_rgba(0xFFFFFFFF, (s32)v32);
      v42 = name2id("S_PIKA03");
      disp_mdl2(P(&t->at<u8>(60)), v42, v41, 3, 20, 0, 0.0f, 0.0f, 0);
      v56 = (s32)v32;
    }
    v35 = set_rgba(0xFFFFFFFF, (s32)v32);
    v36 = name2id("S_PIKA04");
    disp_mdl2(P(&t->at<u8>(60)), v36, v35, 3, 20, 0, 0.0f, 0.0f, 0);
  }
  else
  {
    v54 = v13 ^ 0x80000000;
    v21 = -(0.39215686274509803 * ((f64)(s32)(v13)) - 100.0);
    v56 = (s32)v21;
    v22 = set_rgba(0xFFFFFFFF, (s32)v21);
    v23 = name2id("S_PIKA00");
    disp_mdl2(P(&t->at<u8>(60)), v23, v22, 3, 20, 0, 0.0f, 0.0f, 0);
    v58 = (s32)v21;
    v24 = set_rgba(0xFFFFFFFF, (s32)v21);
    v25 = name2id("S_PIKA01");
    disp_mdl2(P(&t->at<u8>(60)), v25, v24, 3, 20, 0, 0.0f, 0.0f, 0);
    v60 = (s32)v21;
    v26 = set_rgba(0xFFFFFFFF, (s32)v21);
    v27 = name2id("S_PIKA02");
    disp_mdl2(P(&t->at<u8>(60)), v27, v26, 3, 20, 0, 0.0f, 0.0f, 0);
    v62 = (s32)v21;
    v28 = set_rgba(0xFFFFFFFF, (s32)v21);
    v29 = name2id("S_PIKA03");
    disp_mdl2(P(&t->at<u8>(60)), v29, v28, 3, 20, 0, 0.0f, 0.0f, 0);
    v63 = (s32)v21;
    v30 = set_rgba(0xFFFFFFFF, (s32)v21);
    v31 = name2id("S_PIKA04");
    disp_mdl2(P(&t->at<u8>(60)), v31, v30, 3, 20, 0, 0.0f, 0.0f, 0);
  }
  v63 = v14 ^ 0x80000000;
  v62 = (s32)-(0.39215686274509803 * ((f64)(s32)(v14)) - 100.0);
  v43 = set_rgba(0xFFFFFFFF, v62);
  v44 = name2id("S_PIKA05");
  disp_mdl2(P(&t->at<u8>(60)), v44, v43, 3, 20, 0, 0.0f, 0.0f, 0);
  t->at<f32>(56) = t->at<f32>(56) - 0.05;
  v45 = name2id("S_RAIN00");
  disp_mdl2(P(&t->at<u8>(60)), v45, 0xFFFFFFFF, 3, 20, 0, 0.0f, t->at<f32>(56), 0);
  v46 = 0x80;
  if ( v14 >= 128 )
    v46 = v14;
  set_clg_color(v46, v46, v46);
  v47 = t->at<s16>(42);
  if ( (u16)v47 )
  {
    if ( v47 == 1 )
      v50 = name2id("s0111b00");
    else
      v50 = name2id("s0116b00");
    disp_mdl3( P(&t->at<u8>(60)), v50, ((255 - v13 / 2) << 8) | ((255 - v13 / 2) << 24) | ((255 - v13 / 2) << 16) | 0xFF, 16, 0, 0, -1);
  }
  else
  {
    v48 = name2id("s0105b00");
    disp_mdl3( P(&t->at<u8>(60)), v48, ((255 - v13 / 2) << 8) | ((255 - v13 / 2) << 24) | ((255 - v13 / 2) << 16) | 0xFF, 16, 0, 0, -1);
  }
  return;
}

// 8004767C s0221_2__FP7task_st
void s0221_2(task_st* t) {
    u64 v2 = 0;

  unit_matrix(P(&t->at<u8>(56)));
  trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(56)));
  v2 = name2id("s0221_2");
  return disp_eob(P(&t->at<u8>(56)), nullptr, v2, 0xFFFFFFFF, 18, -1);
}

// 800476E8 s07_enpipe__FP7task_st
void s07_enpipe(task_st* t) {
    s32 v2 = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    u64 v5 = 0;
    u64 v6 = 0;
    f64 v8 = 0;

  if ( !g_pauseCount )
  {
    v2 = (s8)t->at<u8>(24);
    if ( v2 == 1 )
    {
      entry_lockon(nullptr, P(&t->at<u8>(44)), P(&t->at<u8>(108)), P(&t->at<u8>(52)), P(&t->at<u8>(104)));
      if ( t->at<u32>(104) == 1 )
      {
        t->child_done = 0;
        v5 = name2id("kaiwa07");
        make_kaiwawin(v5, mem<s16>(gc<u8>(0x802C322C) + 2 * (2 * t->at<s16>(42))), P(t));
        g_plMode = 2;
        ++t->at<u8>(24);
      }
    }
    else if ( v2 >= 1 )
    {
      if ( v2 < 3 && t->child_done )
      {
        g_plMode = 0;
        t->at<u32>(104) = 0;
        t->at<u8>(24) = 1;
      }
    }
    else if ( v2 >= 0 )
    {
      unit_matrix(P(&t->at<u8>(56)));
      v8 = (mem<s16>(gc<u8>(0x802C322C) + 2 * (2 * t->at<s16>(42) + 1)) << 16) ^ 0x80000000;
      rot_y_matrix((s32)(((f64)(s32)((mem<s16>(gc<u8>(0x802C322C) + 2 * (2 * t->at<s16>(42) + 1)) << 16))) / 360.0), P(&t->at<u8>(56)));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(56)));
      v3 = 1400.0f;
      t->at<f32>(108) = t->at<f32>(48) - 1000.0f;
      t->at<u32>(104) = 0;
      t->at<u32>(112) = 2;
      t->at<u32>(116) = 0;
      t->at<f32>(120) = t->at<f32>(44);
      t->at<f32>(124) = t->at<f32>(52);
      t->at<f32>(128) = v3;
      entry_clg_circle(P(&t->at<u8>(112)));
      t->at<u32>(132) = 2;
      v4 = 800.0f;
      t->at<u32>(136) = 0;
      t->at<f32>(140) = t->at<f32>(44) - (f32)v4;
      t->at<f32>(144) = t->at<f32>(52) - (f32)v4;
      t->at<f32>(148) = (f32)v4 + t->at<f32>(44);
      t->at<f32>(152) = (f32)v4 + t->at<f32>(52);
      entry_clg_rect(P(&t->at<u8>(132)));
      ++t->at<u8>(24);
    }
  }
  v6 = name2id("k03");
  return disp_mdl(P(&t->at<u8>(56)), v6, 0, 0, -1);
}

// 80047914 sand_storm__FP7task_st
void sand_storm(task_st* t) {
    alignas(8) u8 frame_[2520] = {};  // original stack layout
    f32 (&v15)[2] = *reinterpret_cast<f32 (*)[2]>(frame_ + 8);
    s32& v16 = *reinterpret_cast<s32*>(frame_ + 16);
    MATRIX (&v17)[52] = *reinterpret_cast<MATRIX (*)[52]>(frame_ + 20);
    s64& v18 = *reinterpret_cast<s64*>(frame_ + 72);
    s32& v20 = *reinterpret_cast<s32*>(frame_ + 84);
    f64& v21 = *reinterpret_cast<f64*>(frame_ + 88);
    s32& v23 = *reinterpret_cast<s32*>(frame_ + 100);
    f64& v24 = *reinterpret_cast<f64*>(frame_ + 104);
    f64& v25 = *reinterpret_cast<f64*>(frame_ + 112);
    f64& v26 = *reinterpret_cast<f64*>(frame_ + 120);
    f64 v2 = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    s32 v5 = 0;
    f64 v6 = 0;
    s32 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    u64 v11 = 0;
    u64 v12 = 0;
    u64 v13 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  if ( mem<u8>(a1 + 24) == 1 )
  {
    if ( g_pauseCount )
    {
      Se_Off(0, 622);
      t->at<u16>(178) = 1;
    }
    else
    {
      if ( mem<u16>(a1 + 178) == 1 )
      {
        Se_On(0, 622, 0);
        t->at<u16>(178) = 0;
      }
      if ( !(rand() % 10) )
      {
        v15[0] = mem<f32>(&G<s32>(0x804A40A8));
        v15[1] = 0.0f;
        v16 = G<s32>(0x804A40C8);
        unit_matrix(P(v17));
        v18 = ((rand() % 181 - 90) << 16) ^ 0x80000000 | 0x4330000000000000LL;
        v20 = (s32)(((f64)(s32)(((rand() % 181 - 90) << 16))) / 360.0);
        rot_y_matrix(v20, P(v17));
        rot_vect(P((u8*)v15), P((u8*)v15), P(v17));
        v5 = rand();
        v21 = (v5 % 10 + 10) ^ 0x80000000;
        v23 = (s32)(f32)(1000.0f * (f32)((f64)(s32)((v5 % 10 + 10))));
        v24 = (s16)v23 ^ 0x80000000;
        v25 = ((s16)v23 ^ 0x80000000);
        v6 = (f32)((f64)(s32)((((s16)v23 ^ 0x80000000)) ^ 0x80000000));
        t->at<f32>(44) = (f32)(v15[0] * (f32)((f64)(s32)((s16)v23))) + G<f32>(0x804A4100);
        t->at<f32>(52) = (f32)(mem<f32>(&v16) * (f32)v6) + G<f32>(0x804A4108);
        clg_floor_check(t->at<f32>(44), t->at<f32>(52), P(&t->at<u8>(48)), nullptr, nullptr);
        v7 = rand();
        v8 = t->at<f32>(44);
        v9 = t->at<f32>(48);
        v10 = t->at<f32>(52);
        v26 = (v7 % 300) ^ 0x80000000;
        make_eparts( 1310, v8, v9, v10, (f32)(2.0f + (f32)((f32)((f64)(s32)((v7 % 300))) / 100.0f)), nullptr, nullptr, P(&t->at<u8>(28)), P(t));
      }
      if ( check_flag(1027) )
        t->at<u16>(176) += 364;
    }
    if ( !check_flag(1027) )
    {
      v11 = name2id("k11");
      disp_mdl(P(&t->at<u8>(80)), v11, 0, 0, 0);
    }
    unit_matrix(P(&t->at<u8>(128)));
    rot_y_matrix(t->at<u16>(176), P(&t->at<u8>(128)));
    trans_matrix(27500.0f, 0.0f, 30500.0f, P(&t->at<u8>(128)));
    v12 = name2id("k10_00");
    disp_mdl(P(&t->at<u8>(80)), v12, 0, 0, 0);
    v13 = name2id("k10_01");
    return disp_mdl(P(&t->at<u8>(128)), v13, 0, 0, 0);
  }
  else if ( !mem<u8>(a1 + 24) )
  {
    v2 = 16000.0f;
    mem<f32>(a1 + 72) = 5000.0f;
    mem<f32>(a1 + 76) = v2;
    mem<u32>(a1 + 68) = -1265542401;
    mem<u8>(a1 + 25) = 0;
    mem<u8>(a1 + 28) = 0;
    mem<u32>(a1 + 16) = 1;
    v3 = get_cos(21845);
    t->at<f32>(56) = v3;
    t->at<f32>(60) = 0.0f;
    v4 = get_sin(21845);
    t->at<f32>(64) = v4;
    set_fog(t->at<f32>(72), t->at<f32>(76), P(t->at<u32>(68)), 1);
    make_efc(182, 0, 0, P(&t->at<u8>(56)), P(t), 0.0f, 0.0f, 0.0f, 1.0f);
    make_efc(495, 0, 0, 0, P(t), 0.0f, 0.0f, 0.0f, 1.0f);
    unit_matrix(P(&t->at<u8>(80)));
    trans_matrix(27500.0f, -10.0f, 30500.0f, P(&t->at<u8>(80)));
    t->at<u16>(176) = 0;
    t->at<u16>(178) = 0;
    Se_On(0, 622, 0);
    ++t->at<u8>(24);
  }
  return;
}

// 80047D60 s10m04__FP7task_st
void s10m04(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    f64 v5 = 0;

  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      t->at<u16>(64) -= 136;
    }
    else if ( !t->at<u8>(24) )
    {
      { u64 id_ = name2id("s10m04"); v2 = (u32)(id_ >> 32); v3 = (u32)id_; }
      t->at<u32>(60) = P(v3);
      t->at<u32>(56) = P(v2);
      v5 = ((rand() % 360) << 16) ^ 0x80000000;
      t->at<u16>(64) = P((s32)(((f64)(s32)(((rand() % 360) << 16))) / 360.0));
      ++t->at<u8>(24);
    }
  }
  unit_matrix(P(&t->at<u8>(68)));
  rot_z_matrix(t->at<u16>(64), P(&t->at<u8>(68)));
  trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(68)));
  return disp_mdl(P(&t->at<u8>(68)), mem<u64>(&t->at<u8>(56)), 0, 0, 0);
}

// 80047E8C sub_80047E8C
f32* sub_80047E8C(f32* result) {
  if ( g_dispMode != 3 )
  {
    G<f32>(0x804A4158) = mem<f32>(result + (11));
    G<f32>(0x804A415C) = mem<f32>(result + (12));
    G<f32>(0x804A4160) = mem<f32>(result + (13));
    g_toonLightWorld = 1;
  }
  return result;
}

// 80047ECC s09m11_13__FP7task_st
void s09m11_13(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    u64 v5 = 0;
    u32 v6 = 0;
    s32 v7 = 0;
    f64 v9 = 0;
    s32 v10 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;

  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      v12 = t->at<u32>(32) ^ 0x80000000;
      v9 = 1.0f;
      t->at<f32>(44) = (f32)((f32)(1.0f / (f32)((f64)(s32)(t->at<u32>(32)))) * (f32)(t->at<f32>(64) - t->at<f32>(44))) + t->at<f32>(44);
      v13 = t->at<u32>(32) ^ 0x80000000;
      t->at<f32>(48) = (f32)((f32)((f32)v9 / (f32)((f64)(s32)(t->at<u32>(32)))) * (f32)(t->at<f32>(68) - t->at<f32>(48))) + t->at<f32>(48);
      v14 = t->at<u32>(32) ^ 0x80000000;
      t->at<f32>(52) = (f32)((f32)((f32)v9 / (f32)((f64)(s32)(t->at<u32>(32)))) * (f32)(t->at<f32>(72) - t->at<f32>(52))) + t->at<f32>(52);
      v10 = t->at<u32>(32);
      t->at<u32>(32) = P(v10 - 1);
      if ( v10 == 1 )
        t->at<u8>(24) = 0;
    }
    else if ( !t->at<u8>(24) )
    {
      if ( rand() % 3 )
      {
        if ( rand() % 3 == 1 )
          v5 = name2id("s09m12");
        else
          { u64 id_ = name2id("s09m13"); v5 = (u32)(id_ >> 32); v4 = (u32)id_; }
        t->at<u32>(60) = P(v4);
        t->at<u32>(56) = P(v5);
      }
      else
      {
        { u64 id_ = name2id("s09m11"); v2 = (u32)(id_ >> 32); v3 = (u32)id_; }
        t->at<u32>(60) = P(v3);
        t->at<u32>(56) = P(v2);
      }
      t->at<f32>(44) = mem<f32>((u32)((gc<u8>(0x802C2EE4))) + 4 * (7 * t->at<s16>(42) + 1));
      t->at<f32>(48) = mem<f32>((u32)((gc<u8>(0x802C2EE4))) + 4 * (7 * t->at<s16>(42) + 2));
      t->at<f32>(52) = mem<f32>((u32)((gc<u8>(0x802C2EE4))) + 4 * (7 * t->at<s16>(42) + 3));
      t->at<f32>(64) = mem<f32>((u32)((gc<u8>(0x802C2EE4))) + 4 * (7 * t->at<s16>(42) + 4));
      t->at<f32>(68) = mem<f32>((u32)((gc<u8>(0x802C2EE4))) + 4 * (7 * t->at<s16>(42) + 5));
      t->at<f32>(72) = mem<f32>((u32)((gc<u8>(0x802C2EE4))) + 4 * (7 * t->at<s16>(42) + 6));
      v6 = rand();
      v7 = (s16)(rol32((v6 << 30) - (v6 >> 31), 2) + (v6 >> 31));
      if ( v7 )
      {
        if ( v7 == 1 )
        {
          t->at<u32>(32) = 300;
        }
        else if ( v7 == 2 )
        {
          t->at<u32>(32) = 360;
        }
        else
        {
          t->at<u32>(32) = 480;
        }
      }
      else
      {
        t->at<u32>(32) = 240;
      }
      ++t->at<u8>(24);
    }
  }
  unit_matrix(P(&t->at<u8>(76)));
  v15 = (mem<s16>((u32)((gc<u8>(0x802C2EE4))) + 2 * (14 * t->at<s16>(42))) << 16) ^ 0x80000000;
  rot_y_matrix((s32)(((f64)(s32)((mem<s16>((u32)((gc<u8>(0x802C2EE4))) + 2 * (14 * t->at<s16>(42))) << 16))) / 360.0), P(&t->at<u8>(76)));
  trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(76)));
  return disp_mdl(P(&t->at<u8>(76)), mem<u64>(&t->at<u8>(56)), 0, 0, 0);
}

// 800481D4 s03kingyo__FP7task_st
void s03kingyo(task_st* t) {
    s32 result = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount && !t->at<u8>(24) )
  {
    if ( !check_flag(770) )
      make_efc( 115, P(&G<u8>(0x803E75C4)), 0, 0, P(t), t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 1.0f);
    ++t->at<u8>(24);
  }
  return;
}

// 8004827C s09m5_8__FP7task_st
void s09m5_8(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;

  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      t->at<u16>(64) += t->at<u16>(66);
    }
    else if ( !t->at<u8>(24) )
    {
      v2 = t->at<s16>(42);
      if ( v2 == 2 )
      {
        t->at<u16>(66) = -136;
        { u64 id_ = name2id("s09m07"); v7 = (u32)(id_ >> 32); v8 = (u32)id_; }
        t->at<u32>(60) = P(v8);
        t->at<u32>(56) = P(v7);
      }
      else if ( v2 >= 2 )
      {
        if ( v2 < 4 )
        {
          t->at<u16>(66) = 273;
          { u64 id_ = name2id("s09m08"); v9 = (u32)(id_ >> 32); v10 = (u32)id_; }
          t->at<u32>(60) = P(v10);
          t->at<u32>(56) = P(v9);
        }
      }
      else if ( t->at<u16>(42) )
      {
        if ( v2 >= 0 )
        {
          t->at<u16>(66) = 364;
          { u64 id_ = name2id("s09m06"); v5 = (u32)(id_ >> 32); v6 = (u32)id_; }
          t->at<u32>(60) = P(v6);
          t->at<u32>(56) = P(v5);
        }
      }
      else
      {
        t->at<u16>(66) = -182;
        { u64 id_ = name2id("s09m05"); v3 = (u32)(id_ >> 32); v4 = (u32)id_; }
        t->at<u32>(60) = P(v4);
        t->at<u32>(56) = P(v3);
      }
      t->at<u16>(64) = 0;
      ++t->at<u8>(24);
    }
  }
  unit_matrix(P(&t->at<u8>(68)));
  rot_y_matrix(t->at<u16>(64), P(&t->at<u8>(68)));
  trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(68)));
  return disp_mdl(P(&t->at<u8>(68)), mem<u64>(&t->at<u8>(56)), 0, 0, 0);
}

// 800483DC s09m02__FP7task_st
void s09m02(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;

  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      t->at<u16>(66) += 68;
    }
    else if ( !t->at<u8>(24) )
    {
      v2 = t->at<s16>(42);
      if ( v2 == 2 )
      {
        t->at<u16>(64) = 0x8000;
      }
      else if ( v2 >= 2 )
      {
        if ( v2 < 4 )
          t->at<u16>(64) = -16384;
      }
      else if ( t->at<u16>(42) )
      {
        if ( v2 >= 0 )
          t->at<u16>(64) = 0x4000;
      }
      else
      {
        t->at<u16>(64) = 0;
      }
      { u64 id_ = name2id("s09m02"); v3 = (u32)(id_ >> 32); v4 = (u32)id_; }
      t->at<u32>(60) = P(v4);
      t->at<u32>(56) = P(v3);
      t->at<u16>(66) = 0;
      ++t->at<u8>(24);
    }
  }
  unit_matrix(P(&t->at<u8>(68)));
  rot_z_matrix(t->at<u16>(66), P(&t->at<u8>(68)));
  rot_y_matrix(t->at<u16>(64), P(&t->at<u8>(68)));
  trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(68)));
  return disp_mdl(P(&t->at<u8>(68)), mem<u64>(&t->at<u8>(56)), 0, 0, 0);
}

// 80048518 s09m010304__FP7task_st
void s09m010304(task_st* t) {
    s32 v2 = 0;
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
    s32 v15 = 0;

  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      t->at<u16>(64) += t->at<u16>(66);
    }
    else if ( !t->at<u8>(24) )
    {
      switch ( t->at<u16>(42) )
      {
        case 0:
          t->at<u16>(66) = 54;
          { u64 id_ = name2id("s09m01"); v2 = (u32)(id_ >> 32); v3 = (u32)id_; }
          t->at<u32>(60) = P(v3);
          t->at<u32>(56) = P(v2);
          break;
        case 1:
          t->at<u16>(66) = -109;
          { u64 id_ = name2id("s09m03"); v4 = (u32)(id_ >> 32); v5 = (u32)id_; }
          t->at<u32>(60) = P(v5);
          t->at<u32>(56) = P(v4);
          break;
        case 2:
          t->at<u16>(66) = 54;
          { u64 id_ = name2id("s09m04"); v6 = (u32)(id_ >> 32); v7 = (u32)id_; }
          t->at<u32>(60) = P(v7);
          t->at<u32>(56) = P(v6);
          break;
        case 3:
          t->at<u16>(66) = -182;
          { u64 id_ = name2id("s10m01"); v8 = (u32)(id_ >> 32); v9 = (u32)id_; }
          t->at<u32>(60) = P(v9);
          t->at<u32>(56) = P(v8);
          break;
        case 4:
          t->at<u16>(66) = 120;
          { u64 id_ = name2id("s10m02"); v10 = (u32)(id_ >> 32); v11 = (u32)id_; }
          t->at<u32>(60) = P(v11);
          t->at<u32>(56) = P(v10);
          break;
        case 5:
          t->at<u16>(66) = -91;
          { u64 id_ = name2id("s10m03"); v12 = (u32)(id_ >> 32); v13 = (u32)id_; }
          t->at<u32>(60) = P(v13);
          t->at<u32>(56) = P(v12);
          break;
        case 6:
          t->at<u16>(66) = -27;
          { u64 id_ = name2id("s09m10"); v14 = (u32)(id_ >> 32); v15 = (u32)id_; }
          t->at<u32>(60) = P(v15);
          t->at<u32>(56) = P(v14);
          break;
        default:
          break;
      }
      t->at<u16>(64) = 0;
      ++t->at<u8>(24);
    }
  }
  unit_matrix(P(&t->at<u8>(68)));
  rot_y_matrix(t->at<u16>(64), P(&t->at<u8>(68)));
  trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(68)));
  return disp_mdl(P(&t->at<u8>(68)), mem<u64>(&t->at<u8>(56)), 0, 0, 0);
}

// 800486C4 security_block__FP7task_st
void security_block(task_st* t) {
    alignas(8) u8 frame_[400] = {};  // original stack layout
    f32& v59 = *reinterpret_cast<f32*>(frame_ + 8);
    f32& v60 = *reinterpret_cast<f32*>(frame_ + 12);
    f32& v61 = *reinterpret_cast<f32*>(frame_ + 16);
    u32 (&v62)[6] = *reinterpret_cast<u32 (*)[6]>(frame_ + 20);
    u32 (&v63)[4] = *reinterpret_cast<u32 (*)[4]>(frame_ + 44);
    u16 (&v64)[46] = *reinterpret_cast<u16 (*)[46]>(frame_ + 60);
    f64& v66 = *reinterpret_cast<f64*>(frame_ + 320);
    f64& v67 = *reinterpret_cast<f64*>(frame_ + 328);
    f64& v68 = *reinterpret_cast<f64*>(frame_ + 336);
    u32* v9 = nullptr;
    u32* v10 = nullptr;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    f64 v14 = 0;
    s32 v15 = 0;
    f64 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    f64 v19 = 0;
    f64 v20 = 0;
    s32 v21 = 0;
    s32 v22 = 0;
    f32* v23 = nullptr;
    f64 v24 = 0;
    f64 v25 = 0;
    u64 v26 = 0;
    s16 v28 = 0;
    s16 v29 = 0;
    s32 v30 = 0;
    s32 v31 = 0;
    f64 v32 = 0;
    u16* v33 = nullptr;
    s32 v34 = 0;
    s32 v35 = 0;
    f64 v36 = 0;
    f64 v37 = 0;
    u16* v39 = nullptr;
    s32 v40 = 0;
    s32 v41 = 0;
    s16 v42 = 0;
    s16 v43 = 0;
    f64 v44 = 0;
    f64 v45 = 0;
    f64 v46 = 0;
    f64 v47 = 0;
    s8 v48 = 0;
    s8 v49 = 0;
    f64 v50 = 0;
    s32 v51 = 0;
    s32 v53 = 0;
    s32 v54 = 0;
    s32 v55 = 0;
    u64 v56 = 0;
  v9 = P(v64);
  v10 = P("E廖");
  v11 = 11;
  do
  {
    v12 = mem<u32>(v10 + (1));
    v10 += 2;
    v13 = mem<u32>(v10);
    mem<u32>(v9 + (1)) = P(v12);
    v9 += 2;
    mem<u32>(v9) = P(v13);
    --v11;
  }
  while ( v11 );
  v14 = 0.0f;
  mem<u16>(reinterpret_cast<u8*>(v9) + 4) = P(mem<u16>(reinterpret_cast<u8*>(v10) + 4));
  v15 = 0;
  v16 = v14;
  v17 = 17;
  v63[0] = mem<s32>(gc<u8>(0x8024D8D8));
  v63[1] = mem<s32>(gc<u8>(0x8024D8DC));
  v63[2] = mem<s32>(gc<u8>(0x8024D8E0));
  v63[3] = mem<s32>(gc<u8>(0x8024D8E4));
  v64[0] = mem<s16>(gc<u8>(0x8024D8E8));
  v62[0] = mem<s32>(gc<u8>(0x8024D8EC));
  v62[1] = mem<s32>(gc<u8>(0x8024D8F0));
  v62[2] = mem<s32>(gc<u8>(0x8024D8F4));
  v62[3] = mem<s32>(gc<u8>(0x8024D8F8));
  v62[4] = mem<s32>(gc<u8>(0x8024D8FC));
  v62[5] = mem<s32>(gc<u8>(0x8024D900));
  if ( g_pauseCount )
  {
    if ( !t->at<u16>(168) )
    {
      v61 = 500000.0f;
      v60 = 500000.0f;
      v59 = 500000.0f;
      Se_PanChange(0, (s16)v62[t->at<s16>(156)], P(&v59));
      t->at<u16>(168) = 1;
    }
    goto LABEL_94;
  }
  t->at<u16>(168) = 0;
  if ( (s8)t->at<u8>(24) > 0 )
  {
    v18 = t->at<s16>(166);
    if ( v18 < 255 )
      t->at<u16>(166) = P(v18 + 5);
    if ( g_areaTimer < 240 || g_areaTimer >= 420 )
    {
      if ( g_areaTimer > 420 )
      {
        t->at<u16>(164) += 8;
        if ( t->at<s16>(164) > 255 )
          t->at<u16>(164) = 255;
        v17 = 19;
      }
    }
    else
    {
      t->at<u16>(164) -= 8;
      if ( t->at<s16>(164) < 80 )
        t->at<u16>(164) = 80;
      v17 = 19;
    }
    v16 = (f32)(g_plZ - t->at<f32>(52));
    v14 = (f32)(g_plX - t->at<f32>(44));
    get_sqrt((f32)((f32)((f32)(g_plX - t->at<f32>(44)) * (f32)(g_plX - t->at<f32>(44))) + (f32)((f32)(g_plZ - t->at<f32>(52)) * (f32)(g_plZ - t->at<f32>(52)))));
    if ( !t->at<u16>(162) && g_areaTimer < 240 && !t->at<u32>(176) )
    {
      v19 = 550.0f;
      t->at<u32>(180) = P(t->at<s16>(40));
      t->at<u32>(184) = 0;
      t->at<f32>(188) = t->at<f32>(44) - (f32)v19;
      t->at<f32>(192) = t->at<f32>(52) - (f32)v19;
      t->at<f32>(196) = (f32)v19 + t->at<f32>(44);
      t->at<f32>(200) = (f32)v19 + t->at<f32>(52);
      entry_clg_rect(P(&t->at<u8>(180)));
      t->at<u16>(162) = 1;
    }
    v20 = get_sqrt((f32)((f32)((f32)(g_eyeX - t->at<f32>(44)) * (f32)(g_eyeX - t->at<f32>(44))) + (f32)((f32)(g_eyeZ - t->at<f32>(52)) * (f32)(g_eyeZ - t->at<f32>(52)))));
    if ( v20 <= 1000.0f )
      v15 = 1;
  }
  v21 = (s8)t->at<u8>(24);
  if ( v21 == 10 )
  {
    v48 = t->at<u8>(28) + 1;
    t->at<u8>(28) = P(v48);
    if ( v48 >= 28 )
    {
      mem<u16>(t->at<u32>(204) + 8) = 2;
      mem<u16>(t->at<u32>(204) + 12) = 0;
      mem<u16>(t->at<u32>(204) + 14) = 1;
      set_chr_anim(P(t->at<u32>(204)));
      t->at<u8>(24) = 100;
    }
    goto LABEL_92;
  }
  if ( v21 >= 10 )
  {
    if ( v21 == 20 )
    {
      v49 = t->at<u8>(28) + 1;
      t->at<u8>(28) = P(v49);
      if ( v49 >= 38 )
      {
        mem<u16>(t->at<u32>(204) + 8) = 0;
        mem<u16>(t->at<u32>(204) + 12) = 0;
        mem<u16>(t->at<u32>(204) + 14) = 1;
        set_chr_anim(P(t->at<u32>(204)));
        t->at<u8>(24) = 100;
      }
    }
    goto LABEL_92;
  }
  if ( v21 == 2 )
  {
    if ( g_plMode == 1 || g_plMode == 3 || g_plMode == 7 )
    {
      v28 = t->at<u16>(160) + 1;
      t->at<u16>(160) = P(v28);
      if ( v28 > mem<s16>((u32)(v63) + 2 * (t->at<s16>(42))) )
        t->at<u16>(160) = 0;
      t->at<u8>(24) = 10;
    }
    else
    {
      t->at<u32>(172) = 0;
      if ( (s8)++t->at<u8>(28) >= 28 )
      {
        mem<u16>(t->at<u32>(204) + 8) = 2;
        mem<u16>(t->at<u32>(204) + 12) = 0;
        mem<u16>(t->at<u32>(204) + 14) = 1;
        set_chr_anim(P(t->at<u32>(204)));
        ++t->at<u8>(24);
        t->at<u8>(28) = 0;
        if ( !t->at<u32>(176) )
          make_efc(525, P(&t->at<u8>(104)), P(&t->at<u8>(172)), 0, P(t), 0.0f, 0.0f, 0.0f, 1.0f);
      }
    }
    goto LABEL_92;
  }
  if ( v21 >= 2 )
  {
    if ( v21 == 4 )
    {
      if ( g_plMode == 1 || g_plMode == 3 || g_plMode == 7 )
      {
        v43 = t->at<u16>(160) + 1;
        t->at<u16>(160) = P(v43);
        if ( v43 > mem<s16>((u32)(v63) + 2 * (t->at<s16>(42))) )
          t->at<u16>(160) = 0;
        t->at<u8>(24) = 20;
      }
      else
      {
        if ( t->at<u8>(152) == 1 )
        {
LABEL_93:
          v59 = t->at<f32>(44);
          v60 = t->at<f32>(48);
          v61 = t->at<f32>(52);
          Se_PanChange(0, (s16)v62[t->at<s16>(156)], P(&v59));
          do_chr_anim(P(t->at<u32>(204)));
LABEL_94:
          unit_matrix(P(&t->at<u8>(56)));
          scale_matrix(1.0f, 1.0f, 1.0f, P(&t->at<u8>(56)));
          trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(56)));
          if ( !v15 && t->at<u32>(176) != 2 )
          {
            v56 = name2id("si05");
            disp_eob( P(&t->at<u8>(56)), P((u8*)(t->at<u32>(204) + 3864)), v56, t->at<s16>(166) | (t->at<s16>(164) << 16) | 0xFF000000 | (t->at<s16>(164) << 8), v17, 13);
          }
          unit_matrix(P(&t->at<u8>(104)));
          mul_matrix(P(&t->at<u8>(56)), P((u8*)(t->at<u32>(204) + 888)), P(&t->at<u8>(104)));
          trans_matrix(0.0f, 300.0f, 0.0f, P(&t->at<u8>(104)));
          goto LABEL_98;
        }
        if ( !t->at<u8>(28) )
        {
          mem<u16>(t->at<u32>(204) + 8) = 3;
          mem<u16>(t->at<u32>(204) + 12) = 0;
          mem<u16>(t->at<u32>(204) + 14) = 1;
          set_chr_anim(P(t->at<u32>(204)));
          t->at<u32>(172) = 1;
        }
        v44 = (f32)((f32)((f32)v14 * (f32)v14) + (f32)((f32)v16 * (f32)v16));
        ++t->at<u8>(28);
        v45 = get_sqrt(v44);
        if ( v45 < 900.0f && !t->at<u32>(176) )
        {
          t->at<u32>(176) = 1;
          mem<u16>(t->at<u32>(204) + 8) = 2;
          mem<u16>(t->at<u32>(204) + 12) = 0;
          mem<u16>(t->at<u32>(204) + 14) = 1;
          set_chr_anim(P(t->at<u32>(204)));
          v46 = 0.0f;
          t->at<u8>(152) = 1;
          g_areaTimer = -g_areaTimer;
          make_efc(524, P(&t->at<u8>(104)), P(&t->at<u8>(172)), 0, P(t), v46, v46, v46, 1.0f);
          t->at<u8>(24) = 100;
        }
        if ( (s8)t->at<u8>(28) >= 38 )
        {
          mem<u16>(t->at<u32>(204) + 8) = 0;
          mem<u16>(t->at<u32>(204) + 12) = 0;
          mem<u16>(t->at<u32>(204) + 14) = 1;
          set_chr_anim(P(t->at<u32>(204)));
          t->at<u8>(24) = 1;
          t->at<u8>(28) = 0;
          v47 = get_sqrt(v44);
          if ( v47 >= 900.0f )
          {
            if ( t->at<u32>(176) )
              t->at<u16>(166) = 0;
            t->at<u32>(176) = 0;
          }
          else
          {
            t->at<u32>(176) = 2;
          }
        }
      }
    }
    else if ( v21 < 4 )
    {
      if ( g_plMode == 1 || g_plMode == 3 || g_plMode == 7 )
      {
        v29 = t->at<u16>(160) + 1;
        t->at<u16>(160) = P(v29);
        if ( v29 > mem<s16>((u32)(v63) + 2 * (t->at<s16>(42))) )
          t->at<u16>(160) = 0;
        t->at<u8>(24) = 100;
      }
      else
      {
        --t->at<u32>(32);
        t->at<u16>(162) = 0;
        remove_clg_rect(P(&t->at<u8>(180)));
        v30 = t->at<s16>(42);
        v31 = t->at<s16>(160);
        v32 = 114.0f;
        v33 = P(&v64[5 * v30 + 2]);
        v34 = (v31 + 1) & ~(~((v31 - mem<s16>((u32)(v63) + 2 * (v30))) | (mem<s16>((u32)(v63) + 2 * (v30)) - v31)) >> 31);
        v31 *= 2;
        v35 = v34;
        v36 = mem<f32>((gc<u8>(0x8024D7D0) + 8) + (8 * mem<s16>((char*)v33 + v31) + 4));
        v37 = mem<f32>((gc<u8>(0x8024D7D0) + 8) + (8 * (s16)mem<u16>(v33 + (v35)) + 4));
        v68 = (114 - t->at<u32>(32)) ^ 0x80000000;
        t->at<f32>(44) = (f32)((f32)((f64)(s32)((114 - t->at<u32>(32)))) * (f32)((f32)((f32)v37 - (f32)v36) / 114.0f)) + (f32)v36;
        v39 = P(&v64[5 * t->at<s16>(42) + 2]);
        v40 = (s16)mem<u16>(v39 + (v35));
        v41 = 8 * mem<s16>((char*)v39 + v31);
        v67 = (114 - t->at<u32>(32)) ^ 0x80000000;
        t->at<f32>(52) = (f32)((f32)((f64)(s32)((114 - t->at<u32>(32)))) * (f32)((f32)(mem<f32>((gc<u8>(0x8024D7D0) + 8) + (8 * v40 + 8)) - mem<f32>((gc<u8>(0x8024D7D0) + 8) + (v41 + 8))) / (f32)v32)) + mem<f32>((gc<u8>(0x8024D7D0) + 8) + (v41 + 8));
        if ( !t->at<u32>(32) )
        {
          t->at<f32>(44) = mem<f32>((gc<u8>(0x8024D7D0) + 8) + (8 * (s16)v64[5 * t->at<s16>(42) + 2 + v35] + 4));
          t->at<f32>(52) = mem<f32>((gc<u8>(0x8024D7D0) + 8) + (8 * (s16)v64[5 * t->at<s16>(42) + 2 + v35] + 8));
          ++t->at<u8>(24);
          v42 = t->at<u16>(160) + 1;
          t->at<u16>(160) = P(v42);
          if ( v42 > mem<s16>((u32)(v63) + 2 * (t->at<s16>(42))) )
            t->at<u16>(160) = 0;
        }
      }
    }
LABEL_92:
    v50 = t->at<f32>(44);
    v51 = 4 * t->at<s16>(156);
    (&G<f32>(0x8051DC60))[v51] = v50;
    v53 = t->at<s16>(156);
    v68 = t->at<s16>(166) ^ 0x80000000;
    (&G<f32>(0x8051DC60))[4 * v53 + 1] = (f64)(s32)(t->at<s16>(166));
    v54 = t->at<s16>(156);
    v67 = t->at<s16>(160) ^ 0x80000000;
    (&G<f32>(0x8051DC60))[4 * v54 + 2] = (f64)(s32)(t->at<s16>(160));
    v55 = t->at<s16>(156);
    v66 = t->at<u32>(176) ^ 0x80000000;
    (&G<f32>(0x8051DC60))[4 * v55 + 3] = (f64)(s32)(t->at<u32>(176));
    goto LABEL_93;
  }
  if ( t->at<u8>(24) )
  {
    if ( v21 >= 0 && g_areaTimer >= 240 && g_areaTimer < 420 )
    {
      mem<u16>(t->at<u32>(204) + 8) = 1;
      mem<u16>(t->at<u32>(204) + 12) = 0;
      mem<u16>(t->at<u32>(204) + 14) = 1;
      set_chr_anim(P(t->at<u32>(204)));
      t->at<u32>(32) = 114;
      ++t->at<u8>(24);
      v59 = t->at<f32>(44);
      v60 = t->at<f32>(48);
      v61 = t->at<f32>(52);
    }
    goto LABEL_92;
  }
  v66 = (s32)t->at<f32>(48);
  v22 = ((s32)t->at<f32>(48));
  if ( check_flag(loword(v66) + 944) == 1 )
  {
    v23 = P(&(&G<f32>(0x8051DC60))[4 * v22]);
    v66 = (s32)mem<f32>(v23 + (1));
    t->at<u16>(166) = P(loword(v66));
    v67 = (s32)mem<f32>(v23 + (2));
    t->at<u16>(160) = P(loword(v67));
    v68 = (s32)mem<f32>(v23 + (3));
    t->at<u32>(176) = P(((s32)mem<f32>(v23 + (3))));
    if ( t->at<u32>(176) == 2 && t->at<u16>(166) == 255 )
    {
      t->at<u32>(176) = 0;
      t->at<u16>(166) = 255;
    }
    if ( t->at<u32>(176) == 1 )
      t->at<u32>(176) = 2;
    t->at<f32>(44) = mem<f32>((gc<u8>(0x8024D7D0) + 8) + (8 * (s16)v64[5 * t->at<s16>(42) + 2 + t->at<s16>(160)] + 4));
    t->at<f32>(52) = mem<f32>((gc<u8>(0x8024D7D0) + 8) + (8 * (s16)v64[5 * t->at<s16>(42) + 2 + t->at<s16>(160)] + 8));
  }
  else
  {
    t->at<u16>(160) = 0;
    t->at<u32>(176) = 0;
    flag_on(v22 + 944);
  }
  t->at<u16>(168) = 0;
  v24 = -50.0f;
  t->at<u32>(172) = 0;
  t->at<u16>(164) = 255;
  t->at<u16>(166) = 255;
  t->at<u8>(152) = 0;
  t->at<u16>(162) = 0;
  t->at<u16>(154) = 0;
  t->at<u16>(156) = P(v22);
  t->at<f32>(48) = v24;
  t->at<u32>(32) = 0;
  t->at<u8>(28) = 0;
  ++t->at<u8>(24);
  Se_On(0, (s16)v62[t->at<s16>(156)], 0);
  v61 = 500000.0f;
  v60 = 500000.0f;
  v59 = 500000.0f;
  Se_PanChange(0, (s16)v62[t->at<s16>(156)], P(&v59));
  v25 = get_sqrt((f32)((f32)((f32)(g_plX - t->at<f32>(44)) * (f32)(g_plX - t->at<f32>(44))) + (f32)((f32)(g_plZ - t->at<f32>(52)) * (f32)(g_plZ - t->at<f32>(52)))));
  if ( v25 < 900.0f )
  {
    t->at<u32>(176) = 2;
    t->at<u16>(166) = 0;
  }
  v26 = name2id("si05");
  t->at<u32>(204) = P(alloc_chr_info(v26));
  mem<u16>(t->at<u32>(204) + 8) = 0;
  mem<u16>(t->at<u32>(204) + 12) = 0;
  mem<u16>(t->at<u32>(204) + 14) = 1;
  set_chr_anim(P(t->at<u32>(204)));
LABEL_98:
  return;
}

// 800493AC s05m01_02__FP7task_st
void s05m01_02(task_st* t) {
    s32 v2 = 0;
    u64 v3 = 0;

  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      if ( g_areaTimer < 240 || g_areaTimer >= 420 )
      {
        if ( g_areaTimer > 420 )
        {
          t->at<u16>(56) += 8;
          if ( t->at<s16>(56) > 255 )
            t->at<u16>(56) = 255;
        }
      }
      else
      {
        t->at<u16>(56) -= 8;
        if ( t->at<s16>(56) < 80 )
          t->at<u16>(56) = 80;
      }
      set_clg_color(t->at<u16>(56), t->at<u16>(56), t->at<u16>(56));
    }
    else if ( !t->at<u8>(24) )
    {
      t->at<u16>(56) = 255;
      if ( t->at<u16>(42) )
        v3 = name2id("s0502_0");
      else
        { u64 id_ = name2id("s0501_0"); v3 = (u32)(id_ >> 32); v2 = (u32)id_; }
      t->at<u32>(116) = P(v2);
      t->at<u32>(112) = P(v3);
      ++t->at<u8>(24);
    }
  }
  unit_matrix(P(&t->at<u8>(60)));
  trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(60)));
  return disp_mdl3( P(&t->at<u8>(60)), mem<u64>(&t->at<u8>(112)), (t->at<s16>(56) << 16) | 0xFF000000 | (t->at<s16>(56) << 8) | 0xFF, 16, 0, 0, -1);
}

// 8004951C s02m06p__FP7task_st
void s02m06p(task_st* t) {
    s32 result = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      result = t->at<u32>(32);
      t->at<u32>(32) = P(result + 1);
      if ( result + 1 >= 30 )
        t->at<u8>(24) = 0;
    }
    else if ( !t->at<u8>(24) )
    {
      unit_matrix(P(&t->at<u8>(56)));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(56)));
      make_particle( 2592, 0.0f, 0.0f, 0.0f, 1.0f, P(&t->at<u8>(56)), nullptr, nullptr, P(t));
      t->at<u32>(32) = 0;
      t->at<u8>(24) = 1;
      return;
    }
  }
  return;
}

// 800495EC s0510door__FP7task_st
void s0510door(task_st* t) {
    u64 v2 = 0;
    u64 v3 = 0;
    u64 v4 = 0;
    u64 v5 = 0;
  if ( g_gameMode != 4 )
  {
    unit_matrix(P(&t->at<u8>(56)));
    trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(56)));
    v2 = name2id("s05d03_0");
    disp_mdl(P(&t->at<u8>(56)), v2, 0, 0, 0);
    v3 = name2id("s05d03_1");
    disp_mdl(P(&t->at<u8>(56)), v3, 0, 0, 0);
    v4 = name2id("s05d03_2");
    disp_mdl(P(&t->at<u8>(56)), v4, 0, 0, 0);
    v5 = name2id("s05d03_3");
    return disp_mdl(P(&t->at<u8>(56)), v5, 0, 0, 0);
  }
  return;
}

// 800496E4 s05m02__FP7task_st
void s05m02(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;

  v2 = 0;
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      if ( !check_flag(934) || g_area != 7 )
      {
        switch ( g_area )
        {
          case 4:
            v2 = check_flag(941);
            break;
          case 5:
            v2 = check_flag(942);
            break;
          case 7:
            v2 = check_flag(943);
            break;
        }
        if ( v2 )
          t->at<u16>(66) -= 1092;
        else
          t->at<u16>(66) += 1092;
      }
    }
    else if ( !t->at<u8>(24) )
    {
      v3 = t->at<s16>(42);
      if ( v3 == 2 )
      {
        t->at<u16>(64) = 0x8000;
      }
      else if ( v3 >= 2 )
      {
        if ( v3 < 4 )
          t->at<u16>(64) = -16384;
      }
      else if ( t->at<u16>(42) )
      {
        if ( v3 >= 0 )
          t->at<u16>(64) = 0x4000;
      }
      else
      {
        t->at<u16>(64) = 0;
      }
      { u64 id_ = name2id("s05m02"); v4 = (u32)(id_ >> 32); v5 = (u32)id_; }
      t->at<u32>(60) = P(v5);
      t->at<u32>(56) = P(v4);
      t->at<u16>(66) = 0;
      ++t->at<u8>(24);
    }
  }
  unit_matrix(P(&t->at<u8>(68)));
  rot_x_matrix(t->at<u16>(66), P(&t->at<u8>(68)));
  rot_y_matrix(t->at<u16>(64), P(&t->at<u8>(68)));
  trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(68)));
  return disp_mdl(P(&t->at<u8>(68)), mem<u64>(&t->at<u8>(56)), 0, 0, 0);
}

// 800498B8 s06m01__FP7task_st
void s06m01(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;

  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      t->at<u16>(66) += 273;
    }
    else if ( !t->at<u8>(24) )
    {
      v2 = t->at<s16>(42);
      if ( v2 == 3 )
      {
        t->at<u16>(64) = -16384;
      }
      else if ( v2 >= 3 )
      {
        if ( v2 == 5 )
        {
          t->at<u16>(64) = -24576;
        }
        else if ( v2 < 5 )
        {
          t->at<u16>(64) = -8192;
        }
      }
      else if ( v2 == 1 )
      {
        t->at<u16>(64) = 0x4000;
      }
      else if ( v2 >= 1 )
      {
        t->at<u16>(64) = 0x8000;
      }
      else if ( v2 >= 0 )
      {
        t->at<u16>(64) = 0;
      }
      { u64 id_ = name2id("s06m01"); v3 = (u32)(id_ >> 32); v4 = (u32)id_; }
      t->at<u32>(60) = P(v4);
      t->at<u32>(56) = P(v3);
      t->at<u16>(66) = 0;
      ++t->at<u8>(24);
    }
  }
  unit_matrix(P(&t->at<u8>(68)));
  rot_z_matrix(t->at<u16>(66), P(&t->at<u8>(68)));
  rot_y_matrix(t->at<u16>(64), P(&t->at<u8>(68)));
  trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(68)));
  return disp_mdl(P(&t->at<u8>(68)), mem<u64>(&t->at<u8>(56)), 0, 0, 0);
}

// 80049A1C custom_fog__FP7task_st
void custom_fog(task_st* t) {
    s32 result = 0;
    s32 v7 = 0;
    f32* v8 = nullptr;
    f32* v9 = nullptr;
    s32 v10 = 0;
    f32* i = nullptr;
    s32 v12 = 0;
    s32 v13 = 0;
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
    s32 v27 = 0;

  v7 = t->at<u8>(24);
  v8 = P((f32*)((gc<u8>(0x802C2EB4) + 4 * (4 * t->at<s16>(42)))));
  result = (s32)(gc<u8>(0x802C2EB4));
  v9 = P(mem<u32>(v8));
  if ( !v7 )
  {
    t->at<u8>(28) = -1;
    t->at<u8>(29) = 0;
    t->at<u32>(32) = 0;
    ++t->at<u8>(24);
  }
  v10 = 0;
  for ( i = v9; mem<s8>(i) != -1; i += 6 )
  {
    result = check_on(mem<f32>(i + (1)), mem<f32>(i + (2)), mem<f32>(i + (3)), mem<f32>(i + (4)));
    if ( result && t->at<u32>(60) != v10 )
    {
      t->at<u32>(60) = P(v10);
      t->at<u8>(29) = 1;
      break;
    }
    ++v10;
  }
  if ( t->at<u8>(29) )
  {
    v12 = shibyte(mem<f32>(v9 + (6 * t->at<u32>(60))));
    if ( v12 == 1 )
    {
      set_fog(mem<f32>(v8 + (1)), mem<f32>(v8 + (2)), P(mem<u32>(reinterpret_cast<u8*>(v8) + 12)), 1);
      t->at<u8>(29) = 0;
    }
    else if ( v12 >= 1 )
    {
      if ( v12 < 3 )
      {
        v14 = -mem<f32>(&G<s32>(0x804A40C8));
        v15 = -mem<f32>(&G<s32>(0x804A40A8));
        v16 = get_sqrt((f32)((f32)((f32)v15 * (f32)v15) + (f32)((f32)v14 * (f32)v14)));
        v17 = (f32)((f32)v15 / (f32)v16);
        v18 = (f32)((f32)v14 / (f32)v16);
        v19 = get_cos(hiword(mem<f32>(v9 + (6 * t->at<u32>(60) + 5))));
        v20 = v19;
        v21 = get_sin(hiword(mem<f32>(v9 + (6 * t->at<u32>(60) + 5))));
        v22 = v21;
        v23 = get_sqrt((f32)((f32)((f32)v20 * (f32)v20) + (f32)((f32)v22 * (f32)v22)));
        v24 = (f32)((f32)v20 / (f32)v23);
        v25 = (f32)((f32)v22 / (f32)v23);
        v26 = get_cos(10922);
        if ( (f32)((f32)((f32)v17 * (f32)v24) + (f32)((f32)v18 * (f32)v25)) < v26 )
        {
          set_fog(mem<f32>(v8 + (1)), mem<f32>(v8 + (2)), P(mem<u32>(reinterpret_cast<u8*>(v8) + 12)), 1);
        }
        else
        {
          v27 = mem<u32>(gc<u8>(0x802BDD08) + 4 * (32 * g_stage + g_area));
          set_fog(mem<f32>(v27 + 48), mem<f32>(v27 + 52), P(mem<u32>(v27 + 56)), 1);
        }
      }
    }
    else if ( v12 >= 0 )
    {
      v13 = mem<u32>(gc<u8>(0x802BDD08) + 4 * (32 * g_stage + g_area));
      set_fog(mem<f32>(v13 + 48), mem<f32>(v13 + 52), P(mem<u32>(v13 + 56)), 1);
      t->at<u8>(29) = 0;
    }
  }
  return;
}

// 80049CB0 s05m01__FP7task_st
void s05m01(task_st* t) {
    alignas(8) u8 frame_[32] = {};  // original stack layout
    f32& v12 = *reinterpret_cast<f32*>(frame_ + 8);
    f32& v13 = *reinterpret_cast<f32*>(frame_ + 12);
    f32& v14 = *reinterpret_cast<f32*>(frame_ + 16);
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;

  if ( g_pauseCount )
  {
    v14 = 500000.0f;
    v13 = 500000.0f;
    v12 = 500000.0f;
  }
  else
  {
    v12 = t->at<f32>(44);
    v13 = t->at<f32>(48);
    v14 = t->at<f32>(52);
  }
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      t->at<u16>(66) += 1092;
    }
    else if ( !t->at<u8>(24) )
    {
      t->at<u32>(68) = -1;
      switch ( g_area )
      {
        case 1:
          { u64 id_ = name2id("s05m01"); v2 = (u32)(id_ >> 32); v3 = (u32)id_; }
          t->at<u32>(60) = P(v3);
          t->at<u32>(56) = P(v2);
          switch ( t->at<u16>(42) )
          {
            case 0:
              Se_On(0, 498, 0);
              t->at<u32>(68) = 498;
              Se_PanChange(0, 498, P(&v12));
              t->at<u16>(64) = -16384;
              break;
            case 1:
              t->at<u16>(64) = -16384;
              break;
            case 2:
              goto LABEL_11;
            case 3:
              t->at<u16>(64) = -16384;
              break;
            case 4:
              Se_On(0, 500, 0);
              t->at<u32>(68) = 500;
              Se_PanChange(0, 500, P(&v12));
              t->at<u16>(64) = -16384;
              break;
            case 5:
              t->at<u16>(64) = -16384;
              break;
            case 6:
              Se_On(0, 577, 0);
              t->at<u32>(68) = 577;
              Se_PanChange(0, 577, P(&v12));
              t->at<u16>(64) = -16384;
              break;
            case 7:
              t->at<u16>(64) = -16384;
              break;
            case 8:
              Se_On(0, 578, 0);
              t->at<u32>(68) = 578;
              Se_PanChange(0, 578, P(&v12));
              t->at<u16>(64) = 0x8000;
              break;
            case 9:
              t->at<u16>(64) = 0x8000;
              break;
            case 0xA:
              Se_On(0, 579, 0);
              t->at<u32>(68) = 579;
              Se_PanChange(0, 579, P(&v12));
              t->at<u16>(64) = 0x8000;
              break;
            case 0xB:
              t->at<u16>(64) = 0x8000;
              break;
            case 0xC:
              { u64 id_ = name2id("s05m05"); v4 = (u32)(id_ >> 32); v5 = (u32)id_; }
              t->at<u32>(60) = P(v5);
              t->at<u32>(56) = P(v4);
              Se_On(0, 580, 0);
              t->at<u32>(68) = 580;
              Se_PanChange(0, 580, P(&v12));
              t->at<u16>(64) = 0x8000;
              break;
            default:
              goto LABEL_71;
          }
          break;
        case 2:
          { u64 id_ = name2id("s05m01"); v6 = (u32)(id_ >> 32); v7 = (u32)id_; }
          t->at<u32>(60) = P(v7);
          t->at<u32>(56) = P(v6);
          switch ( t->at<u16>(42) )
          {
            case 0:
              Se_On(0, 498, 0);
              t->at<u32>(68) = 498;
              Se_PanChange(0, 498, P(&v12));
              t->at<u16>(64) = 0;
              break;
            case 1:
              t->at<u16>(64) = 0;
              break;
            case 2:
LABEL_11:
              Se_On(0, 499, 0);
              t->at<u32>(68) = 499;
              Se_PanChange(0, 499, P(&v12));
              t->at<u16>(64) = -16384;
              break;
            case 3:
              t->at<u16>(64) = -16384;
              break;
            case 4:
              Se_On(0, 500, 0);
              t->at<u32>(68) = 500;
              Se_PanChange(0, 500, P(&v12));
              t->at<u16>(64) = 0x4000;
              break;
            case 5:
              t->at<u16>(64) = 0x4000;
              break;
            case 6:
              t->at<u16>(64) = 0;
              break;
            case 7:
              t->at<u16>(64) = 0;
              break;
            case 8:
              Se_On(0, 577, 0);
              t->at<u32>(68) = 577;
              Se_PanChange(0, 577, P(&v12));
              t->at<u16>(64) = 0;
              break;
            case 9:
              t->at<u16>(64) = 0;
              break;
            case 0xA:
              t->at<u16>(64) = 0;
              break;
            case 0xB:
              t->at<u16>(64) = 0;
              break;
            case 0xC:
              Se_On(0, 578, 0);
              t->at<u32>(68) = 578;
              Se_PanChange(0, 578, P(&v12));
              t->at<u16>(64) = 0;
              break;
            case 0xD:
              t->at<u16>(64) = 0;
              break;
            case 0xE:
              Se_On(0, 579, 0);
              t->at<u32>(68) = 579;
              Se_PanChange(0, 579, P(&v12));
              t->at<u16>(64) = 0x4000;
              break;
            case 0xF:
              t->at<u16>(64) = 0x4000;
              break;
            case 0x10:
              Se_On(0, 580, 0);
              t->at<u32>(68) = 580;
              Se_PanChange(0, 580, P(&v12));
              t->at<u16>(64) = -16384;
              break;
            case 0x11:
              t->at<u16>(64) = -16384;
              break;
            case 0x12:
              t->at<u16>(64) = -16384;
              break;
            case 0x13:
              t->at<u16>(64) = -16384;
              break;
            case 0x14:
              Se_On(0, 581, 0);
              t->at<u32>(68) = 581;
              Se_PanChange(0, 581, P(&v12));
              t->at<u16>(64) = -16384;
              break;
            case 0x15:
              t->at<u16>(64) = -16384;
              break;
            case 0x16:
              t->at<u16>(64) = -16384;
              break;
            case 0x17:
              t->at<u16>(64) = -16384;
              break;
            case 0x18:
              Se_On(0, 582, 0);
              t->at<u32>(68) = 582;
              Se_PanChange(0, 582, P(&v12));
              t->at<u16>(64) = 0x8000;
              break;
            case 0x19:
              t->at<u16>(64) = 0x8000;
              break;
            case 0x1A:
              t->at<u16>(64) = 0x8000;
              break;
            case 0x1B:
              t->at<u16>(64) = 0x8000;
              break;
            case 0x1C:
              Se_On(0, 583, 0);
              t->at<u32>(68) = 583;
              Se_PanChange(0, 583, P(&v12));
              t->at<u16>(64) = 0x4000;
              break;
            case 0x1D:
              t->at<u16>(64) = 0x4000;
              break;
            case 0x1E:
              t->at<u16>(64) = 0x4000;
              break;
            case 0x1F:
              t->at<u16>(64) = 0x4000;
              break;
            case 0x20:
              t->at<u16>(64) = 0x4000;
              break;
            case 0x21:
              t->at<u16>(64) = 0x4000;
              break;
            default:
              goto LABEL_71;
          }
          break;
        case 3:
          { u64 id_ = name2id("s05m01"); v8 = (u32)(id_ >> 32); v9 = (u32)id_; }
          t->at<u32>(60) = P(v9);
          t->at<u32>(56) = P(v8);
          switch ( t->at<u16>(42) )
          {
            case 0:
              Se_On(0, 583, 0);
              t->at<u32>(68) = 583;
              Se_PanChange(0, 583, P(&v12));
              t->at<u16>(64) = 0x8000;
              break;
            case 1:
              t->at<u16>(64) = 0x8000;
              break;
            case 2:
              Se_On(0, 584, 0);
              t->at<u32>(68) = 584;
              Se_PanChange(0, 584, P(&v12));
              t->at<u16>(64) = 0x8000;
              break;
            case 3:
              t->at<u16>(64) = 0x8000;
              break;
            case 4:
              Se_On(0, 585, 0);
              t->at<u32>(68) = 585;
              Se_PanChange(0, 585, P(&v12));
              t->at<u16>(64) = -16384;
              break;
            case 5:
              t->at<u16>(64) = -16384;
              break;
            case 6:
              Se_On(0, 586, 0);
              t->at<u32>(68) = 586;
              Se_PanChange(0, 586, P(&v12));
              t->at<u16>(64) = -16384;
              break;
            case 7:
              t->at<u16>(64) = -16384;
              break;
            case 8:
              Se_On(0, 587, 0);
              t->at<u32>(68) = 587;
              Se_PanChange(0, 587, P(&v12));
              t->at<u16>(64) = -16384;
              break;
            case 9:
              t->at<u16>(64) = -16384;
              break;
            case 0xA:
              Se_On(0, 588, 0);
              t->at<u32>(68) = 588;
              Se_PanChange(0, 588, P(&v12));
              t->at<u16>(64) = -16384;
              break;
            case 0xB:
              t->at<u16>(64) = -16384;
              break;
            default:
              goto LABEL_71;
          }
          break;
      }
LABEL_71:
      t->at<u16>(66) = 0;
      ++t->at<u8>(24);
    }
  }
  v10 = t->at<u32>(68);
  if ( v10 > 0 && !(mem<s32>(gc<u8>(0x804A2060) + 4 * (0)) % (u32)(t->at<s16>(40) + 10)) )
    Se_PanChange(0, (s16)v10, P(&v12));
  unit_matrix(P(&t->at<u8>(72)));
  rot_z_matrix(t->at<u16>(66), P(&t->at<u8>(72)));
  rot_y_matrix(t->at<u16>(64), P(&t->at<u8>(72)));
  trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(72)));
  return disp_mdl(P(&t->at<u8>(72)), mem<u64>(&t->at<u8>(56)), 0, 0, 0);
}

// 8004A558 steam2__FP7task_st
void steam2(task_st* t) {
    u32* v1 = nullptr;
    s32 result = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    bool v10 = 0;
    bool v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    v5 = get_sqrt((f32)((f32)((f32)(g_plX - t->at<f32>(44)) * (f32)(g_plX - t->at<f32>(44))) + (f32)((f32)(g_plZ - t->at<f32>(52)) * (f32)(g_plZ - t->at<f32>(52)))));
    v6 = v5;
    if ( v5 < 30000.0f )
    {
      result = (s32)&g_frameCount;
      if ( g_stage == 2 )
      {
        if ( g_area == 9 )
        {
          result = (s32)(gc<u8>(0x802C2D24));
          v1 = P((gc<u8>(0x802C2D2C)));
        }
        else if ( g_area == 3 )
        {
          result = (s32)(gc<u8>(0x802BDD08) + 4 * (2238));
          v1 = P((gc<u8>(0x802C2D24)));
        }
      }
      else
      {
        result = (s32)(gc<u8>(0x802BDD08) + 4 * (2238));
        v1 = P((gc<u8>(0x802C2D24)));
      }
      if ( t->at<u8>(24) == 1 )
      {
        t->at<u16>(78) = P(t->at<u32>(36));
        v8 = t->at<u32>(36);
        t->at<u32>(36) = P(v8 - 1);
        if ( !v8 )
        {
          if ( t->at<u16>(72) == 1 )
          {
            t->at<u32>(36) = P(rand() % 60 + 180);
            t->at<u16>(72) = 0;
          }
          else
          {
            v9 = rand();
            v10 = v6 > 5000.0f;
            v11 = v6 == 5000.0f;
            t->at<u32>(36) = P(v9 % 30 + 90);
            if ( v10 || v11 )
              t->at<u16>(72) = 1;
          }
        }
        result = t->at<u32>(32);
        t->at<u32>(32) = P(result - 1);
        if ( !result )
        {
          v12 = 1.0f;
          t->at<f32>(60) = t->at<f32>(44);
          t->at<f32>(64) = t->at<f32>(48);
          t->at<f32>(68) = t->at<f32>(52);
          make_eparts( 930, t->at<f32>(60), t->at<f32>(64), t->at<f32>(68), v12, nullptr, nullptr, P(&t->at<u8>(72)), P(t));
          if ( t->at<u16>(72) == 1 )
          {
            v13 = 1.0f;
            t->at<u32>(32) = 5;
            make_eparts( 930, t->at<f32>(60), t->at<f32>(64), t->at<f32>(68), v13, nullptr, nullptr, P(&t->at<u8>(72)), P(t));
          }
          else
          {
            result = rand() % 5;
            t->at<u32>(32) = P(2 * (result + 10));
          }
        }
      }
      else if ( !t->at<u8>(24) )
      {
        t->at<u32>(32) = P(rand() % 5 + 10);
        v7 = 90 * rand() % 3;
        t->at<u32>(36) = P(rand() % 60 + v7);
        t->at<u16>(72) = 0;
        t->at<u16>(74) = P(mem<u16>(mem<u32>(v1 + (1)) + 4 * t->at<s16>(42)));
        t->at<u16>(76) = P(mem<u16>(mem<u32>(v1 + (1)) + 4 * t->at<s16>(42) + 2));
        t->at<u32>(80) = P(mem<u32>(v1));
        ++t->at<u8>(24);
      }
    }
  }
  return;
}

// 8004A8B0 s02m17__FP7task_st
void s02m17(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;

  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      t->at<u32>(64) = static_cast<u32>((t->at<u32>(64) & ~(0xFFFFu << 16)) | ((static_cast<u32>(static_cast<u16>(static_cast<u16>(t->at<u32>(64) >> 16) + (static_cast<u16>(t->at<u32>(64) >> 0)))) & 0xFFFFu) << 16));
    }
    else if ( !t->at<u8>(24) )
    {
      v2 = t->at<s16>(42);
      if ( v2 == 2 )
      {
        { u64 id_ = name2id("s02m17_1"); v7 = (u32)(id_ >> 32); v8 = (u32)id_; }
        t->at<u32>(60) = P(v8);
        t->at<u32>(56) = P(v7);
        t->at<u32>(64) = static_cast<u32>((t->at<u32>(64) & ~(0xFFFFu << 16)) | ((static_cast<u32>(static_cast<u16>(0x8000)) & 0xFFFFu) << 16));
        t->at<u32>(64) = static_cast<u32>((t->at<u32>(64) & ~(0xFFFFu << 0)) | ((static_cast<u32>(static_cast<u16>(-1092)) & 0xFFFFu) << 0));
      }
      else if ( v2 >= 2 )
      {
        if ( v2 < 4 )
        {
          { u64 id_ = name2id("s02m17_1"); v9 = (u32)(id_ >> 32); v10 = (u32)id_; }
          t->at<u32>(60) = P(v10);
          t->at<u32>(56) = P(v9);
          t->at<u32>(64) = 1092;
        }
      }
      else if ( t->at<u16>(42) )
      {
        if ( v2 >= 0 )
        {
          { u64 id_ = name2id("s02m17"); v5 = (u32)(id_ >> 32); v6 = (u32)id_; }
          t->at<u32>(60) = P(v6);
          t->at<u32>(56) = P(v5);
          t->at<u32>(64) = 64444;
        }
      }
      else
      {
        { u64 id_ = name2id("s02m17"); v3 = (u32)(id_ >> 32); v4 = (u32)id_; }
        t->at<u32>(60) = P(v4);
        t->at<u32>(56) = P(v3);
        t->at<u32>(64) = static_cast<u32>((t->at<u32>(64) & ~(0xFFFFu << 16)) | ((static_cast<u32>(static_cast<u16>(0x8000)) & 0xFFFFu) << 16));
        t->at<u32>(64) = static_cast<u32>((t->at<u32>(64) & ~(0xFFFFu << 0)) | ((static_cast<u32>(static_cast<u16>(1092)) & 0xFFFFu) << 0));
      }
      ++t->at<u8>(24);
    }
  }
  unit_matrix(P(&t->at<u8>(68)));
  rot_y_matrix(static_cast<u16>(t->at<u32>(64) >> 16), P(&t->at<u8>(68)));
  trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(68)));
  return disp_mdl(P(&t->at<u8>(68)), mem<u64>(&t->at<u8>(56)), 0, 0, -1);
}

// 8004AA38 s02m16__FP7task_st
void s02m16(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;

  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      t->at<u32>(66) = static_cast<u32>((t->at<u32>(66) & ~(0xFFFFu << 16)) | ((static_cast<u32>(static_cast<u16>(static_cast<u16>(t->at<u32>(66) >> 16) + (static_cast<u16>(t->at<u32>(66) >> 0)))) & 0xFFFFu) << 16));
    }
    else if ( !t->at<u8>(24) )
    {
      v2 = t->at<s16>(42);
      if ( v2 == 2 )
      {
        { u64 id_ = name2id("s02m16_1"); v7 = (u32)(id_ >> 32); v8 = (u32)id_; }
        t->at<u32>(60) = P(v8);
        t->at<u32>(56) = P(v7);
        t->at<u16>(64) = -24576;
        t->at<u32>(66) = static_cast<u32>((t->at<u32>(66) & ~(0xFFFFu << 16)) | ((static_cast<u32>(static_cast<u16>(-21845)) & 0xFFFFu) << 16));
        t->at<u32>(66) = static_cast<u32>((t->at<u32>(66) & ~(0xFFFFu << 0)) | ((static_cast<u32>(static_cast<u16>(-182)) & 0xFFFFu) << 0));
      }
      else if ( v2 >= 2 )
      {
        if ( v2 < 4 )
        {
          { u64 id_ = name2id("s02m16_1"); v9 = (u32)(id_ >> 32); v10 = (u32)id_; }
          t->at<u32>(60) = P(v10);
          t->at<u32>(56) = P(v9);
          t->at<u16>(64) = -8192;
          t->at<u32>(66) = 182;
        }
      }
      else if ( t->at<u16>(42) )
      {
        if ( v2 >= 0 )
        {
          { u64 id_ = name2id("s02m16"); v5 = (u32)(id_ >> 32); v6 = (u32)id_; }
          t->at<u32>(60) = P(v6);
          t->at<u32>(56) = P(v5);
          t->at<u16>(64) = -8192;
          t->at<u32>(66) = 65263;
        }
      }
      else
      {
        { u64 id_ = name2id("s02m16"); v3 = (u32)(id_ >> 32); v4 = (u32)id_; }
        t->at<u32>(60) = P(v4);
        t->at<u32>(56) = P(v3);
        t->at<u16>(64) = -24576;
        t->at<u32>(66) = static_cast<u32>((t->at<u32>(66) & ~(0xFFFFu << 16)) | ((static_cast<u32>(static_cast<u16>(0x4000)) & 0xFFFFu) << 16));
        t->at<u32>(66) = static_cast<u32>((t->at<u32>(66) & ~(0xFFFFu << 0)) | ((static_cast<u32>(static_cast<u16>(273)) & 0xFFFFu) << 0));
      }
      ++t->at<u8>(24);
    }
  }
  unit_matrix(P(&t->at<u8>(72)));
  rot_z_matrix(static_cast<u16>(t->at<u32>(66) >> 16), P(&t->at<u8>(72)));
  rot_y_matrix(t->at<u16>(64), P(&t->at<u8>(72)));
  trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(72)));
  return disp_mdl(P(&t->at<u8>(72)), mem<u64>(&t->at<u8>(56)), 0, 0, -1);
}

// 8004ABE4 s02m15__FP7task_st
void s02m15(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;

  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      t->at<u16>(64) += 218;
    }
    else if ( !t->at<u8>(24) )
    {
      { u64 id_ = name2id("s02m15"); v2 = (u32)(id_ >> 32); v3 = (u32)id_; }
      t->at<u32>(60) = P(v3);
      t->at<u32>(56) = P(v2);
      t->at<u16>(64) = 0;
      ++t->at<u8>(24);
    }
  }
  unit_matrix(P(&t->at<u8>(68)));
  rot_y_matrix(t->at<u16>(64), P(&t->at<u8>(68)));
  trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(68)));
  return disp_mdl(P(&t->at<u8>(68)), mem<u64>(&t->at<u8>(56)), 0, 0, -1);
}

// 8004ACB8 s02m18__FP7task_st
void s02m18(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;

  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      t->at<u16>(64) += 1092;
    }
    else if ( !t->at<u8>(24) )
    {
      { u64 id_ = name2id("s02m18"); v2 = (u32)(id_ >> 32); v3 = (u32)id_; }
      t->at<u32>(60) = P(v3);
      t->at<u32>(56) = P(v2);
      t->at<u16>(64) = 0;
      ++t->at<u8>(24);
    }
  }
  unit_matrix(P(&t->at<u8>(68)));
  rot_y_matrix(t->at<u16>(64), P(&t->at<u8>(68)));
  trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(68)));
  return disp_mdl(P(&t->at<u8>(68)), mem<u64>(&t->at<u8>(56)), 0, 0, 0);
}

// 8004AD8C s02m14__FP7task_st
void s02m14(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;

  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      t->at<u16>(72) += 1092;
    }
    else if ( !t->at<u8>(24) )
    {
      { u64 id_ = name2id("s02m14"); v2 = (u32)(id_ >> 32); v3 = (u32)id_; }
      t->at<u32>(60) = P(v3);
      t->at<u32>(56) = P(v2);
      { u64 id_ = name2id("s02m14_1"); v4 = (u32)(id_ >> 32); v5 = (u32)id_; }
      t->at<u32>(68) = P(v5);
      t->at<u32>(64) = P(v4);
      t->at<u16>(72) = 0;
      ++t->at<u8>(24);
    }
  }
  unit_matrix(P(&t->at<u8>(76)));
  rot_x_matrix(t->at<u16>(72), P(&t->at<u8>(76)));
  trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(76)));
  disp_mdl(P(&t->at<u8>(76)), mem<u64>(&t->at<u8>(56)), 0, 0, 0);
  return disp_mdl(P(&t->at<u8>(76)), mem<u64>(&t->at<u8>(64)), 0, 0, -1);
}

// 8004AE94 s08m01__FP7task_st
void s08m01(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;

  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      t->at<u16>(64) += 54;
    }
    else if ( !t->at<u8>(24) )
    {
      { u64 id_ = name2id("s08m01"); v2 = (u32)(id_ >> 32); v3 = (u32)id_; }
      t->at<u32>(60) = P(v3);
      t->at<u32>(56) = P(v2);
      t->at<u16>(64) = 0;
      ++t->at<u8>(24);
    }
  }
  unit_matrix(P(&t->at<u8>(68)));
  rot_x_matrix(t->at<u16>(64), P(&t->at<u8>(68)));
  trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(68)));
  return disp_mdl(P(&t->at<u8>(68)), mem<u64>(&t->at<u8>(56)), 0, 0, 0);
}

// 8004AF68 steam__FP7task_st
void steam(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    v3 = get_sqrt((f32)((f32)((f32)(g_plX - t->at<f32>(44)) * (f32)(g_plX - t->at<f32>(44))) + (f32)((f32)(g_plZ - t->at<f32>(52)) * (f32)(g_plZ - t->at<f32>(52)))));
    result = t->at<s16>(42);
    if ( (u16)result || v3 < 20000.0f )
    {
      if ( t->at<u8>(24) == 1 )
      {
        result = t->at<u32>(32);
        t->at<u32>(32) = P(result - 1);
        if ( !result )
        {
          v4 = 1.0f;
          t->at<f32>(60) = t->at<f32>(44);
          t->at<f32>(64) = t->at<f32>(48);
          t->at<f32>(68) = t->at<f32>(52);
          make_eparts( 833, t->at<f32>(60), t->at<f32>(64), t->at<f32>(68), v4, nullptr, nullptr, P((void *)t->at<s16>(42)), P(t));
          t->at<u8>(24) = 0;
        }
      }
      else if ( !t->at<u8>(24) )
      {
        if ( result == 2 )
          t->at<u32>(32) = P(rand() % 15 + 30);
        else
          t->at<u32>(32) = P(rand() % 5 + 10);
        ++t->at<u8>(24);
      }
    }
  }
  return;
}

// 8004B0E0 ring03__FP7task_st
void ring03(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;

  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      t->at<u16>(66) += t->at<u16>(68);
    }
    else if ( !t->at<u8>(24) )
    {
      v2 = t->at<s16>(42);
      if ( v2 == 2 )
      {
        t->at<u16>(64) = 0x4000;
        t->at<u16>(68) = 273;
      }
      else if ( v2 >= 2 )
      {
        if ( v2 < 4 )
        {
          t->at<u16>(64) = 0x4000;
          t->at<u16>(68) = -273;
        }
      }
      else if ( t->at<u16>(42) )
      {
        if ( v2 >= 0 )
        {
          t->at<u16>(64) = 0;
          t->at<u16>(68) = -273;
        }
      }
      else
      {
        t->at<u16>(64) = 0;
        t->at<u16>(68) = 273;
      }
      t->at<u16>(66) = 0;
      { u64 id_ = name2id("s03m05"); v3 = (u32)(id_ >> 32); v4 = (u32)id_; }
      t->at<u32>(60) = P(v4);
      t->at<u32>(56) = P(v3);
      ++t->at<u8>(24);
    }
  }
  unit_matrix(P(&t->at<u8>(72)));
  rot_z_matrix(t->at<u16>(66), P(&t->at<u8>(72)));
  rot_y_matrix(t->at<u16>(64), P(&t->at<u8>(72)));
  trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(72)));
  return disp_mdl(P(&t->at<u8>(72)), mem<u64>(&t->at<u8>(56)), 0, 0, 0);
}

// 8004B23C s03m07__FP7task_st
void s03m07(task_st* t) {
    u64 v2 = 0;

  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      t->at<u16>(56) += 109;
    }
    else if ( !t->at<u8>(24) )
    {
      t->at<u16>(56) = 0;
      ++t->at<u8>(24);
    }
  }
  unit_matrix(P(&t->at<u8>(60)));
  rot_y_matrix(t->at<u16>(56), P(&t->at<u8>(60)));
  trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(60)));
  v2 = name2id("s03m07");
  return disp_mdl(P(&t->at<u8>(60)), v2, 0, 0, 0);
}

// 8004B308 neji03__FP7task_st
void neji03(task_st* t) {
    f64 v4 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    s32 v14 = 0;
    f32* v15 = nullptr;
    s16 v16 = 0;
    f64 v17 = 0;
    f64 v18 = 0;
    s16 v19 = 0;
    f64 v20 = 0;
    f64 v21 = 0;
    s16 v22 = 0;
    f64 v23 = 0;
    f64 v24 = 0;
    s32 v25 = 0;
    f64 v26 = 0;
    f64 v27 = 0;
    s32 v28 = 0;
    f32* v29 = nullptr;
    s16 atan2__Fff = 0;
    f64 v31 = 0;
    f64 v32 = 0;
    s16 v33 = 0;
    f64 v34 = 0;
    f64 v35 = 0;
    s16 v36 = 0;
    f64 v37 = 0;
    f64 v38 = 0;
    s32 v39 = 0;
    f64 v40 = 0;
    f64 v41 = 0;
    s32 v42 = 0;
    u64 v43 = 0;
    f64 v48 = 0;
    f64 v49 = 0;
    f64 v50 = 0;

  v4 = 0.0f;
  v6 = 0.0f;
  v7 = 0.0f;
  if ( !g_pauseCount )
  {
    v8 = (s8)t->at<u8>(24);
    if ( v8 == 2 )
    {
      v28 = 28 * t->at<s16>(42);
      v29 = P((f32*)((char*)(gc<u8>(0x802C298C)) + v28));
      if ( mem<f32>((char*)(gc<u8>(0x802C2990)) + v28) == mem<f32>((char*)(gc<u8>(0x802C298C)) + v28 + 16) )
      {
        atan2__Fff = get_atan2((f32)(mem<f32>(v29 + (2)) - t->at<f32>(48)), (f32)(mem<f32>(v29 + (3)) - t->at<f32>(52)));
        v31 = get_sin(atan2__Fff);
        v6 = (f32)((f32)(t->at<f32>(68) * (f32)v31) + (f32)v6);
        v32 = get_cos(atan2__Fff);
        v7 = (f32)((f32)(t->at<f32>(68) * (f32)v32) + (f32)v7);
      }
      else if ( mem<f32>(v29 + (2)) == mem<f32>(v29 + (5)) )
      {
        v33 = get_atan2( (f32)(mem<f32>((char*)(gc<u8>(0x802C2990)) + v28) - t->at<f32>(44)), (f32)(mem<f32>(v29 + (3)) - t->at<f32>(52)));
        v34 = get_sin(v33);
        v4 = (f32)((f32)(t->at<f32>(68) * (f32)v34) + (f32)v4);
        v35 = get_cos(v33);
        v7 = (f32)((f32)(t->at<f32>(68) * (f32)v35) + (f32)v7);
      }
      else
      {
        v36 = get_atan2( (f32)(mem<f32>((char*)(gc<u8>(0x802C2990)) + v28) - t->at<f32>(44)), (f32)(mem<f32>(v29 + (2)) - t->at<f32>(48)));
        v37 = get_sin(v36);
        v4 = (f32)((f32)(t->at<f32>(68) * (f32)v37) + (f32)v4);
        v38 = get_cos(v36);
        v6 = (f32)((f32)(t->at<f32>(68) * (f32)v38) + (f32)v6);
      }
      v39 = t->at<u32>(32);
      v49 = v39 ^ 0x80000000;
      v40 = 210.0;
      v41 = (f64)(s32)(v39);
      t->at<u32>(32) = P(v39 + 1);
      if ( v41 < v40 )
      {
        if ( t->at<u32>(32) == t->at<u32>(36) )
        {
          t->at<u32>(36) = 0;
          t->at<u8>(25) = P(t->at<u8>(24));
          t->at<u8>(24) = 3;
        }
      }
      else
      {
        t->at<f32>(44) = mem<f32>((u32)((gc<u8>(0x802C2990))) + 4 * (7 * t->at<s16>(42)));
        t->at<f32>(48) = mem<f32>((u32)((gc<u8>(0x802C298C))) + 4 * (7 * t->at<s16>(42) + 2));
        t->at<f32>(52) = mem<f32>((u32)((gc<u8>(0x802C298C))) + 4 * (7 * t->at<s16>(42) + 3));
        t->at<u32>(32) = 0;
        t->at<u32>(36) = P(rand() % 210);
        --t->at<u8>(24);
      }
    }
    else if ( v8 >= 2 )
    {
      if ( v8 < 4 )
      {
        v42 = t->at<u32>(36);
        t->at<u32>(36) = P(v42 + 1);
        if ( v42 > 60 )
        {
          t->at<u32>(36) = 0;
          t->at<u8>(24) = P(t->at<u8>(25));
        }
      }
    }
    else if ( t->at<u8>(24) )
    {
      if ( v8 >= 0 )
      {
        v14 = 7 * t->at<s16>(42);
        v15 = P((f32*)((char*)(gc<u8>(0x802C298C)) + v14 * 4));
        if ( mem<f32>((char*)(gc<u8>(0x802C298C)) + v14 * 4 + 4) == mem<f32>(gc<u8>(0x802C299C) + 4 * (v14)) )
        {
          v16 = get_atan2((f32)(mem<f32>(v15 + (5)) - t->at<f32>(48)), (f32)(mem<f32>(v15 + (6)) - t->at<f32>(52)));
          v17 = get_sin(v16);
          v6 = (f32)((f32)(t->at<f32>(68) * (f32)v17) + (f32)v6);
          v18 = get_cos(v16);
          v7 = (f32)((f32)(t->at<f32>(68) * (f32)v18) + (f32)v7);
        }
        else if ( mem<f32>(v15 + (2)) == mem<f32>(v15 + (5)) )
        {
          v19 = get_atan2((f32)(mem<f32>(gc<u8>(0x802C299C) + 4 * (v14)) - t->at<f32>(44)), (f32)(mem<f32>(v15 + (6)) - t->at<f32>(52)));
          v20 = get_sin(v19);
          v4 = (f32)((f32)(t->at<f32>(68) * (f32)v20) + (f32)v4);
          v21 = get_cos(v19);
          v7 = (f32)((f32)(t->at<f32>(68) * (f32)v21) + (f32)v7);
        }
        else
        {
          v22 = get_atan2((f32)(mem<f32>(gc<u8>(0x802C299C) + 4 * (v14)) - t->at<f32>(44)), (f32)(mem<f32>(v15 + (5)) - t->at<f32>(48)));
          v23 = get_sin(v22);
          v4 = (f32)((f32)(t->at<f32>(68) * (f32)v23) + (f32)v4);
          v24 = get_cos(v22);
          v6 = (f32)((f32)(t->at<f32>(68) * (f32)v24) + (f32)v6);
        }
        v25 = t->at<u32>(32);
        v48 = v25 ^ 0x80000000;
        v26 = 210.0;
        v27 = (f64)(s32)(v25);
        t->at<u32>(32) = P(v25 + 1);
        if ( v27 < v26 )
        {
          if ( t->at<u32>(32) == t->at<u32>(36) )
          {
            t->at<u32>(36) = 0;
            t->at<u8>(25) = P(t->at<u8>(24));
            t->at<u8>(24) = 3;
          }
        }
        else
        {
          t->at<f32>(44) = mem<f32>(gc<u8>(0x802C299C) + 4 * (7 * t->at<s16>(42)));
          t->at<f32>(48) = mem<f32>((u32)((gc<u8>(0x802C298C))) + 4 * (7 * t->at<s16>(42) + 5));
          t->at<f32>(52) = mem<f32>((u32)((gc<u8>(0x802C298C))) + 4 * (7 * t->at<s16>(42) + 6));
          t->at<u32>(32) = 0;
          t->at<u32>(36) = P(rand() % 210);
          ++t->at<u8>(24);
        }
      }
    }
    else
    {
      t->at<f32>(44) = mem<f32>((u32)((gc<u8>(0x802C2990))) + 4 * (7 * t->at<s16>(42)));
      t->at<f32>(48) = mem<f32>((u32)(gc<u8>(0x802C2994)) + 4 * (7 * t->at<s16>(42)));
      t->at<f32>(52) = mem<f32>((u32)(gc<u8>(0x802C2998)) + 4 * (7 * t->at<s16>(42)));
      v9 = 28 * t->at<s16>(42);
      v10 = (f32)(mem<f32>((char*)gc<u8>(0x802C2994) + v9) - mem<f32>((char*)(gc<u8>(0x802C298C)) + v9 + 20));
      v11 = (f32)(mem<f32>((char*)(gc<u8>(0x802C2990)) + v9) - mem<f32>((char*)(gc<u8>(0x802C298C)) + v9 + 16));
      v12 = (f32)(mem<f32>((char*)gc<u8>(0x802C2998) + v9) - mem<f32>((char*)(gc<u8>(0x802C298C)) + v9 + 24));
      v13 = get_sqrt((f32)((f32)((f32)v12 * (f32)v12) + (f32)((f32)((f32)v11 * (f32)v11) + (f32)((f32)v10 * (f32)v10))));
      v7 = 0.0f;
      v6 = 0.0f;
      v4 = 0.0f;
      t->at<f32>(68) = v13 / 210.0;
      t->at<u32>(32) = 0;
      t->at<u32>(36) = P(rand() % 210);
      ++t->at<u8>(24);
    }
    t->at<f32>(44) = t->at<f32>(44) + (f32)v4;
    t->at<f32>(48) = t->at<f32>(48) + (f32)v6;
    t->at<f32>(52) = t->at<f32>(52) + (f32)v7;
  }
  unit_matrix(P(&t->at<u8>(72)));
  v50 = (mem<s16>((u32)((gc<u8>(0x802C298C))) + 2 * (14 * t->at<s16>(42))) << 16) ^ 0x80000000;
  rot_y_matrix((s32)(((f64)(s32)((mem<s16>((u32)((gc<u8>(0x802C298C))) + 2 * (14 * t->at<s16>(42))) << 16))) / 360.0), P(&t->at<u8>(72)));
  trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(72)));
  v43 = name2id("s03m03");
  disp_mdl(P(&t->at<u8>(72)), v43, 0, 0, 0);
  return;
}

// 8004B91C taki03__FP7task_st
void taki03(task_st* t) {
    f64 v2 = 0;
    s32 v3 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  if ( !g_pauseCount )
  {
    if ( mem<u8>(a1 + 24) == 1 )
    {
      v3 = mem<u32>(a1 + 32);
      mem<u32>(a1 + 32) = P(v3 - 1);
      if ( !v3 )
        return kill_task(P(a1));
    }
    else if ( !mem<u8>(a1 + 24) )
    {
      v2 = 1.0f;
      mem<u16>(a1 + 56) = P(mem<u16>(a1 + 42));
      make_efc(75, 0, 0, P(a1 + 56), P(a1), mem<f32>(a1 + 44), mem<f32>(a1 + 48), mem<f32>(a1 + 52), v2);
      t->at<u32>(32) = 5;
      ++t->at<u8>(24);
    }
  }
  return;
}

// 8004B9D8 lensf__FP7task_st
void lensf(task_st* t) {
  if ( !t->at<u8>(24) )
  {
    init_lens_flare(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52));
    ++t->at<u8>(24);
  }
  return fog_disable();
}

// 8004BA30 ring0221__FP7task_st
void ring0221(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    f64 v6 = 0;

  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      t->at<u16>(64) += t->at<u16>(68);
    }
    else if ( !t->at<u8>(24) )
    {
      { u64 id_ = name2id("s02m08"); v2 = (u32)(id_ >> 32); v3 = (u32)id_; }
      t->at<u32>(60) = P(v3);
      t->at<u32>(56) = P(v2);
      v4 = t->at<s16>(42);
      if ( v4 == 3 )
      {
        t->at<u16>(66) = 910;
        t->at<u16>(68) = -4369;
      }
      else if ( v4 >= 3 )
      {
        if ( v4 == 5 )
        {
          t->at<u16>(66) = 2730;
          t->at<u16>(68) = -4369;
        }
        else if ( v4 < 5 )
        {
          t->at<u16>(66) = 3276;
          t->at<u16>(68) = 4369;
        }
      }
      else if ( v4 == 1 )
      {
        t->at<u16>(66) = 2184;
        t->at<u16>(68) = -4369;
      }
      else if ( v4 >= 1 )
      {
        t->at<u16>(66) = 2730;
        t->at<u16>(68) = 4369;
      }
      else if ( v4 >= 0 )
      {
        t->at<u16>(66) = 910;
        t->at<u16>(68) = 4369;
      }
      v6 = ((rand() % 360) << 16) ^ 0x80000000;
      t->at<u16>(64) = P((s32)(((f64)(s32)(((rand() % 360) << 16))) / 360.0));
      ++t->at<u8>(24);
    }
  }
  unit_matrix(P(&t->at<u8>(72)));
  rot_x_matrix(t->at<u16>(66), P(&t->at<u8>(72)));
  rot_y_matrix(t->at<u16>(64), P(&t->at<u8>(72)));
  trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(72)));
  return disp_mdl(P(&t->at<u8>(72)), mem<u64>(&t->at<u8>(56)), 0, 0, 0);
}

// 8004BC18 propera02__FP7task_st
void propera02(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    u64 v8 = 0;
    f64 v9 = 0;

  if ( g_pauseCount )
    goto LABEL_15;
  if ( t->at<u8>(24) != 1 )
  {
    if ( t->at<u8>(24) )
      goto LABEL_15;
    { u64 id_ = name2id("s02m06"); v2 = (u32)(id_ >> 32); v3 = (u32)id_; }
    t->at<u32>(60) = P(v3);
    t->at<u32>(56) = P(v2);
    { u64 id_ = name2id("s02m06_1"); v4 = (u32)(id_ >> 32); v5 = (u32)id_; }
    t->at<u32>(68) = P(v5);
    t->at<u32>(64) = P(v4);
    v6 = t->at<s16>(42);
    if ( v6 != 2 )
    {
      if ( v6 >= 2 )
      {
        if ( v6 < 4 )
LABEL_12:
          t->at<u16>(72) = 3495;
LABEL_13:
        v9 = ((rand() % 360) << 16) ^ 0x80000000;
        t->at<u16>(74) = P((s32)(((f64)(s32)(((rand() % 360) << 16))) / 360.0));
        ++t->at<u8>(24);
        goto LABEL_15;
      }
      if ( t->at<u16>(42) )
      {
        if ( v6 < 0 )
          goto LABEL_13;
        goto LABEL_12;
      }
    }
    t->at<u16>(72) = 2876;
    goto LABEL_13;
  }
  t->at<u16>(74) += 546;
LABEL_15:
  unit_matrix(P(&t->at<u8>(76)));
  rot_z_matrix(t->at<u16>(74), P(&t->at<u8>(76)));
  rot_y_matrix(t->at<u16>(72), P(&t->at<u8>(76)));
  trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(76)));
  disp_mdl(P(&t->at<u8>(76)), mem<u64>(&t->at<u8>(56)), 0, 0, 0);
  disp_mdl2( P(&t->at<u8>(76)), mem<u64>(&t->at<u8>(64)), 0xFFFFFFFF, 4, 20, 0, 0.0f, 0.0f, 0);
  if ( t->at<s16>(42) < 2 )
  {
    v8 = name2id("s0221_3");
    return disp_eob(P(&t->at<u8>(76)), nullptr, v8, 0xFFFFFFFF, 18, -1);
  }
  return;
}

// 8004BE0C s02m07__FP7task_st
void s02m07(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;

  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      t->at<u16>(72) -= 364;
    }
    else if ( !t->at<u8>(24) )
    {
      t->at<u16>(72) = 0;
      { u64 id_ = name2id("s02m07_0"); v2 = (u32)(id_ >> 32); v3 = (u32)id_; }
      t->at<u32>(60) = P(v3);
      t->at<u32>(56) = P(v2);
      { u64 id_ = name2id("s02m07_1"); v4 = (u32)(id_ >> 32); v5 = (u32)id_; }
      t->at<u32>(68) = P(v5);
      t->at<u32>(64) = P(v4);
      ++t->at<u8>(24);
    }
  }
  unit_matrix(P(&t->at<u8>(76)));
  rot_y_matrix(t->at<u16>(72), P(&t->at<u8>(76)));
  trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(76)));
  disp_mdl(P(&t->at<u8>(76)), mem<u64>(&t->at<u8>(56)), 0, 0, 0);
  return disp_mdl2( P(&t->at<u8>(76)), mem<u64>(&t->at<u8>(64)), 0xFFFFFFFF, 4, 20, 0, 0.0f, 0.0f, 0);
}

// 8004BF2C rotor03__FP7task_st
void rotor03(task_st* t) {
    u64 v2 = 0;

  if ( !g_pauseCount && !t->at<u16>(42) )
    t->at<u16>(56) += 136;
  unit_matrix(P(&t->at<u8>(60)));
  rot_y_matrix(t->at<u16>(56), P(&t->at<u8>(60)));
  trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(60)));
  v2 = name2id("s0302_1");
  return disp_mdl(P(&t->at<u8>(60)), v2, 0, 0, 0);
}

// 8004BFD0 hane02__FP7task_st
void hane02(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;

  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      t->at<u16>(66) += t->at<u16>(68);
    }
    else if ( !t->at<u8>(24) )
    {
      v2 = t->at<s16>(42);
      if ( v2 == 1 )
      {
        t->at<u16>(64) = -16384;
        t->at<u16>(68) = 655;
        { u64 id_ = name2id("s02m04"); v5 = (u32)(id_ >> 32); v6 = (u32)id_; }
        t->at<u32>(60) = P(v6);
        t->at<u32>(56) = P(v5);
      }
      else if ( v2 >= 1 )
      {
        if ( v2 < 3 )
        {
          t->at<u16>(64) = -8192;
          t->at<u16>(68) = 655;
          { u64 id_ = name2id("s02m05"); v7 = (u32)(id_ >> 32); v8 = (u32)id_; }
          t->at<u32>(60) = P(v8);
          t->at<u32>(56) = P(v7);
        }
      }
      else if ( v2 >= 0 )
      {
        t->at<u16>(64) = 0x4000;
        t->at<u16>(68) = 655;
        { u64 id_ = name2id("s02m04"); v3 = (u32)(id_ >> 32); v4 = (u32)id_; }
        t->at<u32>(60) = P(v4);
        t->at<u32>(56) = P(v3);
      }
      t->at<u16>(66) = 0;
      ++t->at<u8>(24);
    }
  }
  unit_matrix(P(&t->at<u8>(72)));
  rot_z_matrix(t->at<u16>(66), P(&t->at<u8>(72)));
  rot_y_matrix(t->at<u16>(64), P(&t->at<u8>(72)));
  trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(72)));
  return disp_mdl(P(&t->at<u8>(72)), mem<u64>(&t->at<u8>(56)), 0, 0, 0);
}

// 8004C134 hashira02__FP7task_st
void hashira02(task_st* t) {
    u32 v2 = 0;
    f64 v3 = 0;
    u64 v4 = 0;

  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      v3 = -12000.0f;
      t->at<f32>(56) = t->at<f32>(56) + t->at<f32>(60);
      if ( t->at<f32>(56) <= v3 )
        t->at<f32>(56) = 0.0f;
    }
    else if ( !t->at<u8>(24) )
    {
      t->at<f32>(56) = 0.0f;
      if ( (t->at<u16>(42) & 1) != 0 )
        t->at<f32>(60) = -33.333332f;
      else
        t->at<f32>(60) = -66.666664f;
      v2 = (u64)(1431655766LL * t->at<s16>(42)) >> 32;
      t->at<u16>(64) = P(((u16)v2 + (v2 >> 31)) << 14);
      ++t->at<u8>(24);
    }
  }
  unit_matrix(P(&t->at<u8>(68)));
  rot_y_matrix(t->at<u16>(64), P(&t->at<u8>(68)));
  trans_matrix( t->at<f32>(44), (f32)(t->at<f32>(48) + t->at<f32>(56)), t->at<f32>(52), P(&t->at<u8>(68)));
  v4 = name2id("s02m03");
  return disp_mdl(P(&t->at<u8>(68)), v4, 0, 0, 0);
}

// 8004C268 rotor02__FP7task_st
void rotor02(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;

  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      t->at<u16>(66) += t->at<u16>(68);
    }
    else if ( !t->at<u8>(24) )
    {
      if ( t->at<u16>(42) == 1 )
      {
        t->at<u16>(64) = -2184;
        t->at<u16>(68) = -218;
      }
      else if ( !t->at<u16>(42) )
      {
        t->at<u16>(64) = -2184;
        t->at<u16>(68) = 218;
      }
      { u64 id_ = name2id("s0218_ma"); v2 = (u32)(id_ >> 32); v3 = (u32)id_; }
      t->at<u32>(60) = P(v3);
      t->at<u32>(56) = P(v2);
      t->at<u16>(66) = 0;
      ++t->at<u8>(24);
    }
  }
  unit_matrix(P(&t->at<u8>(72)));
  rot_y_matrix(t->at<u16>(66), P(&t->at<u8>(72)));
  rot_x_matrix(t->at<u16>(64), P(&t->at<u8>(72)));
  trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(72)));
  return disp_mdl(P(&t->at<u8>(72)), mem<u64>(&t->at<u8>(56)), 0, 0, 0);
}

// 8004C390 ring02__FP7task_st
void ring02(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    u64 v4 = 0;
    u64 v5 = 0;

  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      v3 = t->at<s16>(42);
      if ( v3 == 1 || v3 == 3 || v3 == 5 )
      {
        t->at<u16>(58) += 72;
        t->at<u16>(60) += 218;
      }
      else
      {
        t->at<u16>(58) -= 72;
        t->at<u16>(60) -= 218;
      }
    }
    else if ( !t->at<u8>(24) )
    {
      v2 = t->at<s16>(42);
      if ( v2 == 3 )
      {
        t->at<u16>(56) = -28307;
      }
      else if ( v2 >= 3 )
      {
        if ( v2 == 5 )
        {
          t->at<u16>(56) = -21208;
        }
        else if ( v2 < 5 )
        {
          t->at<u16>(56) = -24576;
        }
      }
      else if ( v2 == 1 )
      {
        t->at<u16>(56) = -8192;
      }
      else if ( v2 >= 1 )
      {
        t->at<u16>(56) = -11832;
      }
      else if ( v2 >= 0 )
      {
        t->at<u16>(56) = -4824;
      }
      t->at<u16>(58) = 0;
      t->at<u16>(60) = 0;
      ++t->at<u8>(24);
    }
  }
  unit_matrix(P(&t->at<u8>(64)));
  rot_z_matrix(t->at<u16>(58), P(&t->at<u8>(64)));
  rot_y_matrix(t->at<u16>(56), P(&t->at<u8>(64)));
  trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(64)));
  v4 = name2id("s0207_2");
  disp_mdl(P(&t->at<u8>(64)), v4, 0, 0, 0);
  unit_matrix(P(&t->at<u8>(112)));
  rot_z_matrix(t->at<u16>(60), P(&t->at<u8>(112)));
  rot_y_matrix(t->at<u16>(56), P(&t->at<u8>(112)));
  trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(112)));
  v5 = name2id("s0207_3");
  return disp_mdl2(P(&t->at<u8>(112)), v5, 0xFFFFFF80, 4, 19, 0, 0.0f, 0.0f, 0);
}

// 8004C598 hashira03__FP7task_st
void hashira03(task_st* t) {
    u64 v2 = 0;
    u64 v3 = 0;

  if ( !g_pauseCount && !t->at<u16>(42) )
  {
    t->at<u16>(56) += 364;
    t->at<u16>(58) -= 218;
  }
  unit_matrix(P(&t->at<u8>(60)));
  rot_y_matrix(t->at<u16>(56), P(&t->at<u8>(60)));
  trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(60)));
  v2 = name2id("s03m04_0");
  disp_mdl(P(&t->at<u8>(60)), v2, 0, 0, 0);
  unit_matrix(P(&t->at<u8>(108)));
  rot_y_matrix(t->at<u16>(58), P(&t->at<u8>(108)));
  trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(108)));
  v3 = name2id("s03m04_1");
  return disp_mdl(P(&t->at<u8>(108)), v3, 0, 0, 0);
}

// 8004C6A8 nullsub_2
void nullsub_2() {
  ;
}

// 8004C6AC rotor__FP7task_st
void rotor(task_st* t) {
    u32 v2 = 0;
    u32 v3 = 0;
    u64 v4 = 0;
    u64 v5 = 0;

  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      t->at<u16>(56) -= 218;
      t->at<u16>(58) += 156;
    }
    else if ( !t->at<u8>(24) )
    {
      v2 = rand();
      t->at<u16>(56) = P(((u16)rol32((v2 << 28) - (v2 >> 31), 4) + (v2 >> 31)) << 12);
      v3 = rand();
      t->at<u16>(58) = P(((u16)rol32((v3 << 28) - (v3 >> 31), 4) + (v3 >> 31)) << 12);
      ++t->at<u8>(24);
    }
  }
  unit_matrix(P(&t->at<u8>(60)));
  rot_z_matrix(t->at<u16>(56), P(&t->at<u8>(60)));
  rot_y_matrix((t->at<u16>(42) << 14) + 0x8000, P(&t->at<u8>(60)));
  trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(60)));
  v4 = name2id("rotor00");
  disp_mdl(P(&t->at<u8>(60)), v4, 0, 0, 0);
  unit_matrix(P(&t->at<u8>(108)));
  rot_z_matrix(t->at<u16>(58), P(&t->at<u8>(108)));
  rot_y_matrix((t->at<u16>(42) << 14) + 0x8000, P(&t->at<u8>(108)));
  trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(108)));
  v5 = name2id("rotor01");
  return disp_mdl(P(&t->at<u8>(108)), v5, 0, 0, 0);
}

// 8004C840 gadget__FP7task_st
void gadget(task_st* t) {
  return;
}

// 8004C878 make_gadget__FP11GADGET_INFOP7task_st
s32 make_gadget(u8* a1, task_st* t) {
    u8* result = nullptr;

  result = P((u8*)make_task(gadget, P(t), 0x24280000u));
  mem<u16>(result + 40) = P(mem<u16>(a1));
  mem<u16>(result + 42) = P(at<u16>(a1, 2));
  mem<f32>(result + 44) = at<f32>(a1, 4);
  mem<f32>(result + 48) = at<f32>(a1, 8);
  mem<f32>(result + 52) = at<f32>(a1, 12);
  mem<u8>(result + 24) = 0;
  return P(result);
}

// 8004CCD0 get_ta_offset__FsPs
s32 get_ta_offset(s16 a1, s16* a2) {
    s32 v2 = 0;
    s32 result = 0;

  v2 = a1;
  result = (s32)(gc<u8>(0x802BDD08) + 4 * (2238));
  switch ( v2 )
  {
    case 0:
      mem<s16>(a2) = P(g_gameFrames % 0x3Cu / 0x1E);
      result = -2004318071;
      break;
    case 2:
      mem<s16>(a2) = P(g_gameFrames % 0xF0u / 0x3C);
      result = -2004318071;
      break;
    case 3:
      mem<s16>(a2) = P(mem<s16>(gc<u8>(0x805AB460) + 2 * (g_gameFrames % 0xA0u / 0x28)));
      result = (s32)(gc<u8>(0x805AB460));
      break;
    case 5:
      mem<s16>(a2) = P(g_gameFrames % 0xFu);
      result = -2004287488;
      break;
    case 6:
      mem<s16>(a2) = P((g_gameFrames % 0x1Eu) >> 1);
      result = -2004287488;
      break;
    case 7:
      mem<s16>(a2) = P(mem<s16>(gc<u8>(0x802C2808) + 2 * (g_gameFrames % 0xF0u / 0x28)));
      result = (s32)(gc<u8>(0x802C2808));
      break;
    case 8:
      mem<s16>(a2) = P(mem<s16>(gc<u8>(0x802C2814) + 2 * (g_gameFrames % 0x21Cu / 0x3C)));
      result = (s32)(gc<u8>(0x802C2814));
      break;
    case 9:
      mem<s16>(a2) = P(g_gameFrames % 6u / 3);
      result = -1431655765;
      break;
    case 10:
      result = (s32)&g_frameCount;
      if ( (u32)&g_gameFrames < 0xAD3 )
      {
        if ( (u32)&g_gameFrames < 0x9B4 )
        {
          if ( (u32)&g_gameFrames < 0x909 )
          {
            mem<s16>(a2) = 57;
          }
          else
          {
            mem<s16>(a2) = P((g_gameFrames - 2313) / 3u);
            result = -1431655765;
          }
        }
        else
        {
          mem<s16>(a2) = 56;
        }
      }
      else
      {
        mem<s16>(a2) = 57;
      }
      break;
    case 60:
      mem<s16>(a2) = P(g_gameFrames % 0x28u / 0xA);
      result = -858993459;
      break;
    case 61:
      mem<s16>(a2) = P(mem<s16>(gc<u8>(0x805AB468) + 2 * (g_gameFrames % 0x28u / 0xA)));
      result = (s32)(gc<u8>(0x805AB468));
      break;
    case 62:
      mem<s16>(a2) = P(mem<s16>(gc<u8>(0x805AB470) + 2 * (g_gameFrames % 0x28u / 0xA)));
      result = (s32)(gc<u8>(0x805AB470));
      break;
    case 63:
      mem<s16>(a2) = P(mem<s16>(gc<u8>(0x805AB478) + 2 * (g_gameFrames % 0x28u / 0xA)));
      result = (s32)(gc<u8>(0x805AB478));
      break;
    case 64:
      mem<s16>(a2) = P(mem<s16>(gc<u8>(0x805AB480) + 2 * (g_gameFrames % 0x28u / 0xA)));
      result = (s32)(gc<u8>(0x805AB480));
      break;
    case 71:
      mem<s16>(a2) = P(g_gameFrames % 0x3Cu / 0x1E);
      result = -2004318071;
      break;
    case 72:
      mem<s16>(a2) = P(g_gameFrames % 0x3Cu / 0x1E);
      result = -2004318071;
      break;
    case 73:
      mem<s16>(a2) = P(g_gameFrames % 0x3Cu / 0x1E);
      result = -2004318071;
      break;
    case 74:
      mem<s16>(a2) = P(g_gameFrames % 0x3Cu / 0x1E);
      result = -2004318071;
      break;
    case 75:
      result = (2249744775u * (u64)(g_gameFrames % 0x7Eu)) >> 32;
      mem<s16>(a2) = P(g_gameFrames % 0x7Eu / 0x2A);
      break;
    case 76:
      mem<s16>(a2) = P(mem<s16>(gc<u8>(0x805AB488) + 2 * (g_gameFrames % 0x7Eu / 0x2A)));
      result = (s32)(gc<u8>(0x805AB488));
      break;
    case 77:
      mem<s16>(a2) = P(mem<s16>(gc<u8>(0x805AB490) + 2 * (g_gameFrames % 0x7Eu / 0x2A)));
      result = (s32)(gc<u8>(0x805AB490));
      break;
    case 78:
      result = (2249744775u * (u64)(g_gameFrames % 0x7Eu)) >> 32;
      mem<s16>(a2) = P(g_gameFrames % 0x7Eu / 0x2A);
      break;
    case 79:
      mem<s16>(a2) = P(mem<s16>(gc<u8>(0x805AB488) + 2 * (g_gameFrames % 0x7Eu / 0x2A)));
      result = (s32)(gc<u8>(0x805AB488));
      break;
    case 80:
      mem<s16>(a2) = P(mem<s16>(gc<u8>(0x805AB490) + 2 * (g_gameFrames % 0x7Eu / 0x2A)));
      result = (s32)(gc<u8>(0x805AB490));
      break;
    case 81:
      mem<s16>(a2) = P(g_gameFrames % 6u / 3);
      result = -1431655765;
      break;
    case 82:
      mem<s16>(a2) = P(g_gameFrames % 0x1E0u / 0x78);
      result = -2004318071;
      break;
    case 83:
      mem<s16>(a2) = P(mem<s16>(gc<u8>(0x802C2828) + 2 * (g_gameFrames % 0x168u / 0x48)));
      result = (s32)(gc<u8>(0x802C2828));
      break;
    case 84:
      mem<s16>(a2) = P(mem<s16>(gc<u8>(0x805AB498) + 2 * (g_gameFrames % 0x10Eu / 0x5A)));
      result = (s32)(gc<u8>(0x805AB498));
      break;
    case 85:
      mem<s16>(a2) = P(mem<s16>(gc<u8>(0x805AB4A0) + 2 * (g_gameFrames % 0xD8u / 0x48)));
      result = (s32)(gc<u8>(0x805AB4A0));
      break;
    case 100:
      mem<s16>(a2) = P(((u32)&g_gameFrames >> 3) & 7);
      result = (s32)&g_frameCount;
      break;
    case 101:
      mem<s16>(a2) = P(G<u8>(0x805ABCD0));
      break;
    default:
      mem<s16>(a2) = 0;
      break;
  }
  return result;
}

// 8004D524 get_ts_offset__FsPfPf
f32 get_ts_offset(s16 a1, f32* a2, f32* a3) {
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v8 = 0;
    f64 v10 = 0;
    f64 v12 = 0;
    f64 v14 = 0;
    f64 v16 = 0;
    f64 v18 = 0;
    f64 v20 = 0;
    f64 v22 = 0;
    f64 v24 = 0;
    f64 v26 = 0;
    f64 v28 = 0;
    f64 v30 = 0;
    f64 v31 = 0;
    f64 v34 = 0;
    f64 v35 = 0;
    f64 v36 = 0;
    f64 v39 = 0;
    f64 v40 = 0;
    f64 v41 = 0;
    f64 v42 = 0;
    f64 v44 = 0;
    f64 v47 = 0;
    f64 v48 = 0;
    f64 v49 = 0;
    f64 v52 = 0;
    f64 v53 = 0;
    f64 v55 = 0;
    f64 v57 = 0;
    f64 v59 = 0;
    f64 v61 = 0;
    f64 v63 = 0;
    s32 v64 = 0;
    f64 v65 = 0;
    f64 v66 = 0;
    f64 v68 = 0;
    f64 v69 = 0;
    f64 v70 = 0;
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

  switch ( a1 )
  {
    case 0:
      mem<f32>(a2) = 0.0f;
      v5 = 0.0f;
      v6 = 0.004166666883975267 * ((f64)(u32)((u32)&g_gameFrames));
      v84 = (s32)v6 ^ 0x80000000;
      mem<f32>(a3) = v6 - ((f64)(s32)((s32)v6));
      break;
    case 1:
      mem<f32>(a2) = 0.0f;
      v5 = 0.0f;
      v8 = 0.004999999888241291 * ((f64)(u32)((u32)&g_gameFrames));
      v68 = (s32)v8 ^ 0x80000000;
      mem<f32>(a3) = v8 - ((f64)(s32)((s32)v8));
      break;
    case 2:
      mem<f32>(a2) = 0.0f;
      v5 = 0.0f;
      v10 = 0.0055555556900799274 * ((f64)(u32)((u32)&g_gameFrames));
      v69 = (s32)v10 ^ 0x80000000;
      mem<f32>(a3) = v10 - ((f64)(s32)((s32)v10));
      break;
    case 3:
      mem<f32>(a2) = 0.0f;
      v5 = 0.0f;
      v12 = 0.0016700000269338489 * ((f64)(u32)((u32)&g_gameFrames));
      v70 = (s32)v12 ^ 0x80000000;
      mem<f32>(a3) = v12 - ((f64)(s32)((s32)v12));
      break;
    case 4:
      mem<f32>(a2) = 0.0f;
      v5 = 0.0f;
      v14 = 0.008333333767950535 * ((f64)(u32)((u32)&g_gameFrames));
      v71 = (s32)v14 ^ 0x80000000;
      mem<f32>(a3) = v14 - ((f64)(s32)((s32)v14));
      break;
    case 5:
      mem<f32>(a2) = 0.0f;
      v5 = 0.0f;
      v16 = 0.00027777778450399637 * ((f64)(u32)((u32)&g_gameFrames));
      v72 = (s32)v16 ^ 0x80000000;
      mem<f32>(a3) = v16 - ((f64)(s32)((s32)v16));
      break;
    case 6:
      mem<f32>(a2) = 0.0f;
      v5 = 0.0f;
      v18 = 0.0005555555690079927 * ((f64)(u32)((u32)&g_gameFrames));
      v73 = (s32)v18 ^ 0x80000000;
      mem<f32>(a3) = v18 - ((f64)(s32)((s32)v18));
      break;
    case 7:
      mem<f32>(a2) = 0.0f;
      v5 = 0.0f;
      v20 = 0.0011111111380159855 * ((f64)(u32)((u32)&g_gameFrames));
      v74 = (s32)v20 ^ 0x80000000;
      mem<f32>(a3) = v20 - ((f64)(s32)((s32)v20));
      break;
    case 8:
    case 10:
      mem<f32>(a2) = 0.0f;
      v5 = 0.0f;
      v22 = 0.01666666753590107 * ((f64)(u32)((u32)&g_gameFrames));
      v75 = (s32)v22 ^ 0x80000000;
      mem<f32>(a3) = v22 - ((f64)(s32)((s32)v22));
      break;
    case 11:
      mem<f32>(a2) = 0.0f;
      v5 = 0.0f;
      v24 = 0.03500000014901161 * ((f64)(u32)((u32)&g_gameFrames));
      v76 = (s32)v24 ^ 0x80000000;
      mem<f32>(a3) = v24 - ((f64)(s32)((s32)v24));
      break;
    case 12:
      mem<f32>(a2) = 0.0f;
      v5 = 0.0f;
      v26 = 0.002222222276031971 * ((f64)(u32)((u32)&g_gameFrames));
      v77 = (s32)v26 ^ 0x80000000;
      mem<f32>(a3) = v26 - ((f64)(s32)((s32)v26));
      break;
    case 13:
      mem<f32>(a2) = 0.0f;
      v5 = 0.0f;
      v28 = 0.0001851851848186925 * ((f64)(u32)((u32)&g_gameFrames));
      v78 = (s32)v28 ^ 0x80000000;
      mem<f32>(a3) = v28 + (f64)(s32)((s32)v28);
      break;
    case 15:
      mem<f32>(a2) = 0.0f;
      v30 = -1.0f;
      v31 = 0.05000000074505806 * ((f64)(u32)((u32)&g_gameFrames));
      v79 = (s32)v31 ^ 0x80000000;
      mem<f32>(a3) = v31 + (f64)(s32)((s32)v31);
      v5 = mem<f32>(a3);
      mem<f32>(a3) = mem<f32>(a3) * (f32)v30;
      break;
    case 16:
      v34 = -1.0f;
      v35 = 0.0010000000474974513 * ((f64)(u32)((u32)&g_gameFrames));
      v36 = 0.0020000000949949026;
      v80 = (s32)v35 ^ 0x80000000;
      mem<f32>(a2) = v35 + (f64)(s32)((s32)v35);
      mem<f32>(a2) = mem<f32>(a2) * (f32)v34;
      v5 = v36 * ((f64)(u32)((u32)&g_gameFrames));
      v95 = (s32)v5 ^ 0x80000000;
      mem<f32>(a3) = v5 + (f64)(s32)((s32)v5);
      mem<f32>(a3) = mem<f32>(a3) * (f32)v34;
      break;
    case 17:
      v39 = 0.003000000026077032;
      v40 = 0.0020000000949949026 * ((f64)(u32)((u32)&g_gameFrames));
      v41 = -1.0f;
      v85 = (s32)v40 ^ 0x80000000;
      mem<f32>(a2) = v40 + (f64)(s32)((s32)v40);
      v42 = v39 * ((f64)(u32)((u32)&g_gameFrames));
      v81 = (s32)v42 ^ 0x80000000;
      mem<f32>(a3) = v42 + (f64)(s32)((s32)v42);
      v5 = mem<f32>(a3);
      mem<f32>(a3) = mem<f32>(a3) * (f32)v41;
      break;
    case 18:
      mem<f32>(a2) = 0.0f;
      v5 = 0.0f;
      v44 = 0.0055555556900799274 * ((f64)(u32)((u32)&g_gameFrames));
      v86 = (s32)v44 ^ 0x80000000;
      mem<f32>(a3) = v44 + (f64)(s32)((s32)v44);
      break;
    case 19:
      v47 = -1.0f;
      v48 = 0.07999999821186066 * ((f64)(u32)((u32)&g_gameFrames));
      v49 = 0.029999999329447746;
      v87 = (s32)v48 ^ 0x80000000;
      mem<f32>(a2) = v48 + (f64)(s32)((s32)v48);
      mem<f32>(a2) = mem<f32>(a2) * (f32)v47;
      v5 = v49 * ((f64)(u32)((u32)&g_gameFrames));
      v82 = (s32)v5 ^ 0x80000000;
      mem<f32>(a3) = v5 + (f64)(s32)((s32)v5);
      mem<f32>(a3) = mem<f32>(a3) * (f32)v47;
      break;
    case 20:
      v52 = 0.07999999821186066;
      v53 = 0.029999999329447746 * ((f64)(u32)((u32)&g_gameFrames));
      v88 = (s32)v53 ^ 0x80000000;
      mem<f32>(a2) = v53 + (f64)(s32)((s32)v53);
      v5 = v52 * ((f64)(u32)((u32)&g_gameFrames));
      v83 = (s32)v5 ^ 0x80000000;
      mem<f32>(a3) = v5 + (f64)(s32)((s32)v5);
      break;
    case 60:
      mem<f32>(a2) = 0.0f;
      v5 = 0.0f;
      v55 = 0.004166666883975267 * ((f64)(u32)((u32)&g_gameFrames));
      v89 = (s32)v55 ^ 0x80000000;
      mem<f32>(a3) = v55 + (f64)(s32)((s32)v55);
      break;
    case 61:
      mem<f32>(a2) = 0.0f;
      v5 = 0.0f;
      v57 = 0.0010416667209938169 * ((f64)(u32)((u32)&g_gameFrames));
      v90 = (s32)v57 ^ 0x80000000;
      mem<f32>(a3) = v57 + (f64)(s32)((s32)v57);
      break;
    case 62:
      mem<f32>(a2) = 0.0f;
      v5 = 0.0f;
      v59 = 0.0027777778450399637 * ((f64)(u32)((u32)&g_gameFrames));
      v91 = (s32)v59 ^ 0x80000000;
      mem<f32>(a3) = v59 + (f64)(s32)((s32)v59);
      break;
    case 63:
      mem<f32>(a2) = 0.0f;
      v5 = 0.0f;
      v61 = 0.0016666667070239782 * ((f64)(u32)((u32)&g_gameFrames));
      v92 = (s32)v61 ^ 0x80000000;
      mem<f32>(a3) = v61 + (f64)(s32)((s32)v61);
      break;
    case 64:
      mem<f32>(a2) = 0.0f;
      v5 = 0.0f;
      v63 = 0.0011904762359336019 * ((f64)(u32)((u32)&g_gameFrames));
      v93 = (s32)v63 ^ 0x80000000;
      mem<f32>(a3) = v63 + (f64)(s32)((s32)v63);
      break;
    case 100:
      v64 = 0;
      mem<f32>(a2) = 0.0f;
      if ( !check_flag(934) || g_area != 7 )
      {
        v5 = 0.0f;
        v65 = 0.06666667014360428 * ((f64)(u32)((u32)&g_gameFrames));
        v94 = (s32)v65 ^ 0x80000000;
        mem<f32>(a3) = v65 + (f64)(s32)((s32)v65);
        switch ( g_area )
        {
          case 4:
            v64 = check_flag(941);
            break;
          case 5:
            v64 = check_flag(942);
            break;
          case 7:
            v64 = check_flag(943);
            break;
        }
        if ( v64 )
        {
          v5 = mem<f32>(a3);
          mem<f32>(a3) = mem<f32>(a3) * -1.0f;
        }
      }
      break;
    default:
      v66 = 0.0f;
      mem<f32>(a3) = 0.0f;
      mem<f32>(a2) = v66;
      break;
  }
  return reinterpret_cast<f32*>(&v5)[1];
}
