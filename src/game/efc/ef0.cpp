// ef000.o, ef001.o, ef002.o, ef003.o, ef004.o, ef005.o, ef006.o, ef007.o, ef009.o, ef011.o, ef012.o, ef016.o, ef018.o, ef019.o, ef020.o, ef021.o, ef022.o, ef024.o, ef025.o, ef026.o, ef027.o, ef028.o, ef029.o, ef030.o, ef031.o, ef032.o, ef033.o, ef034.o, ef035.o, ef036.o, ef037.o, ef039.o, ef040.o, ef041.o, ef042.o, ef043.o, ef044.o, ef045.o, ef047.o, ef048.o, ef049.o, ef050.o, ef051.o, ef052.o, ef053.o, ef054.o, ef055.o, ef056.o, ef057.o, ef058.o, ef059.o, ef060.o, ef061.o, ef062.o, ef064.o, ef065.o, ef066.o, ef067.o, ef068.o, ef070.o, ef071.o, ef072.o, ef073.o, ef074.o, ef075.o, ef077.o, ef078.o, ef083.o, ef084.o, ef085.o, ef086.o, ef087.o, ef088.o, ef089.o, ef090.o, ef091.o, ef092.o, ef093.o, ef094.o, ef095.o, ef096.o, ef097.o, ef098.o, ef099.o: draft translation, see work/tools/dec2cpp.py.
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

// 801A8720 eparts239_move__FP7task_st
void eparts239_move(task_st* t) {
    s32 v1 = 0;
    f64 v2 = 0;

  if ( g_gameMode != 4 )
    t->at<f32>(60) = 2.0f;
  v1 = t->at<s16>(40);
  if ( v1 == 791 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 0.6f;
      t->at<u32>(480) = 255;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = -3631361;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x803B0FC0)))); return; }
  }
  if ( v1 >= 791 )
  {
    if ( v1 >= 793 )
      return;
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 0.9f;
      t->at<u32>(480) = -1;
      t->at<u32>(476) = -90819841;
      t->at<u32>(472) = -90819841;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x803B0FC0)))); return; }
  }
  if ( v1 >= 789 )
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
    { sp3d_type03_move(P(t), P((gc<u8>(0x803B0FC0)))); return; }
  }
  return;
}

// 801A8848 effect000_move__FP7task_st
void effect000_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    f64 v7 = 0;
    u8* v8 = nullptr;
    s64 v10 = 0;
    f64 v11 = 0;
    s64 v12 = 0;
    f64 v13 = 0;

  result = mem<s32>(gc<u8>(0x8027335C));
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      if ( (t->at<u16>(42) & 0x40) != 0 )
      {
        rot_trans_vect(P(&t->at<u8>(44)), P(&t->at<u8>(44)), P(&t->at<u8>(136)));
        if ( g_gameMode2 == 82 && mem<s16>(G<s32>(0x805ABCE4)) >= 4800 )
        {
          v3 = 2 * (G<s32>(0x805ABE58) % 6);
          ++G<s32>(0x805ABE58);
          Se_On(0, mem<s16>((char*)gc<u8>(0x80273358) + v3), 0);
        }
      }
      else
      {
        unit_matrix(P(&t->at<u8>(136)));
        trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(136)));
      }
      set_seq3(P((gc<u8>(0x803B0D40))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( result < 2574 )
        {
          if ( !t->at<u16>(282) )
          {
            v4 = t->at<s16>(272);
            v5 = t->at<s16>(274);
            v13 = t->at<s16>(278) ^ 0x80000000;
            v6 = t->at<s16>(276);
            v11 = v4 ^ 0x80000000;
            v7 = t->at<f32>(56);
            v8 = P(t->at<u32>(200));
            v10 = v5 ^ 0x80000000;
            v12 = (u32)(v6 ^ 0x80000000);
            make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v11)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v12)) ^ 0x80000000)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v13)) ^ 0x80000000)) / 100.0f) * (f32)v7), P(&t->at<u8>(136)), nullptr, P(v8), P(t));
          }
        }
        else
        {
          unit_matrix(P(&t->at<u8>(88)));
          if ( (t->at<u16>(42) & 0x40) != 0 )
          {
            v10 = (u32)(((game_rand() % 360) << 16) ^ 0x80000000);
            v11 = (s32)(((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)) / 360.0);
            rot_y_matrix((s16)(u16)(s64)(v11), P(&t->at<u8>(88)));
          }
          else if ( t->at<f32>(44) <= (f64)0.0f )
          {
            rot_y_matrix(0x4000, P(&t->at<u8>(88)));
          }
          else
          {
            rot_y_matrix(-16384, P(&t->at<u8>(88)));
          }
          scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
          result = make_particle( t->at<u16>(270), t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 0.0f, P(&t->at<u8>(88)), nullptr, nullptr, P(t));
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

// 801A8B34 eparts195_move__FP7task_st
void eparts195_move(task_st* t) {
  if ( !t->at<u8>(24) )
  {
    t->at<f32>(488) = 1.0f;
    t->at<u32>(484) = 20;
    t->at<u32>(480) = -2139074305;
    t->at<u32>(476) = 255;
    t->at<u32>(472) = 255;
    t->at<u32>(468) = 255;
  }
  { mdl_type04_move(P(t), P((gc<u8>(0x803B1200)))); return; }
}

// 801A8B94 eparts194_move__FP7task_st
void eparts194_move(task_st* t) {
  if ( !t->at<u8>(24) )
  {
    t->at<f32>(488) = 1.0f;
    t->at<u32>(484) = 20;
    t->at<u32>(480) = -1600101121;
    t->at<u32>(476) = 255;
    t->at<u32>(472) = 255;
    t->at<u32>(468) = 255;
  }
  { sp3d_type01_move(P(t), P((gc<u8>(0x803B1200)))); return; }
}

// 801A8BF4 eparts084_move__FP7task_st
void eparts084_move(task_st* t) {
    s32 result = 0;
    u32* v3 = nullptr;
    u32 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;

  result = (s32)&g_frameCount;
  if ( g_pauseCount )
    goto LABEL_9;
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((gc<u8>(0x803B1200))), t->at<u16>(40)));
      set_seq2(P(mem<u32>(gc<u8>(0x803B1200) + 1 * (20 * t->at<s16>(496) + 8))), P(&t->at<u8>(260)));
      t->at<u32>(32) = 0;
      t->at<u16>(242) = 0;
      ++t->at<u8>(24);
    }
    goto LABEL_9;
  }
  do_seq2(P(&t->at<u8>(260)));
  if ( !t->at<u16>(266) )
  {
LABEL_9:
    if ( t->at<u8>(24) )
    {
      unit_matrix(P(&t->at<u8>(88)));
      v5 = (t->at<s16>(242) << 16) ^ 0x80000000;
      rot_y_matrix((s32)(((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)) / 360.0), P(&t->at<u8>(88)));
      v6 = t->at<s16>(272) ^ 0x80000000;
      scale_matrix( (f32)((f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) / 100.0f), (f32)((f32)((f64)(s32)(t->at<s16>(274))) / 100.0f), (f32)((f32)((f64)(s32)(t->at<s16>(276))) / 100.0f), P(&t->at<u8>(88)));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
      scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
      mul_matrix(P(t->at<u32>(184)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
      v4 = set_rgba(P(mem<u32>(gc<u8>(0x803B1200) + 1 * (20 * t->at<s16>(496) + 4))), t->at<u16>(278));
      { disp_mdl2_custom( P(&t->at<u8>(88)), mem<u16>(gc<u8>(0x803B1200) + 1 * (20 * t->at<s16>(496) + 2)), t->at<u16>(270), v4, 3, 0.0f, 0.0f, 0); return; }
    }
    return;
  }
  v3 = P(t->at<u32>(196));
  if ( v3 )
    mem<u32>(v3) = 1;
  return kill_task(P(t));
}

// 801A8E20 effect001_move__FP7task_st
void effect001_move(task_st* t) {
    alignas(8) u8 frame_[168] = {};  // original stack layout
    f32 (&v15)[3] = *reinterpret_cast<f32 (*)[3]>(frame_ + 8);
    VECTOR3D (&v16)[12] = *reinterpret_cast<VECTOR3D (*)[12]>(frame_ + 20);
    f64& v17 = *reinterpret_cast<f64*>(frame_ + 32);
    s64& v18 = *reinterpret_cast<s64*>(frame_ + 40);
    s64& v19 = *reinterpret_cast<s64*>(frame_ + 48);
    f64& v20 = *reinterpret_cast<f64*>(frame_ + 56);
    s32 result = 0;
    u32* v3 = nullptr;
    s32 v4 = 0;
    u32 v5 = 0;
    s32 v6 = 0;
    u32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    u32 v11 = 0;
    s32 v12 = 0;
    f64 v13 = 0;
    u8* v14 = nullptr;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803B1010))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( result == 32 )
        {
          unit_matrix(P(&t->at<u8>(88)));
          v4 = t->at<s16>(276);
          v5 = t->at<s16>(274) ^ 0x80000000;
          v17 = t->at<s16>(272) ^ 0x80000000;
          v18 = (u32)(v5);
          v19 = (u32)(v4 ^ 0x80000000);
          trans_matrix( (f32)((f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v18)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v19)) ^ 0x80000000)), P(&t->at<u8>(88)));
          scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
          mul_matrix(P(t->at<u32>(184)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
          v20 = t->at<s16>(278) ^ 0x80000000;
          result = make_efc( t->at<s16>(270), P((s32)(&t->at<u8>(88))), 0, 0, P((s32)t), 0.0f, 0.0f, 0.0f, (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v20)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)));
        }
        else if ( t->at<u16>(282) )
        {
          v9 = t->at<s16>(272);
          v10 = t->at<s16>(274);
          v17 = t->at<s16>(278) ^ 0x80000000;
          v11 = v10 ^ 0x80000000;
          v12 = t->at<s16>(276);
          v20 = v9 ^ 0x80000000;
          v13 = t->at<f32>(56);
          v14 = P(t->at<u32>(184));
          v19 = (u32)(v11);
          v18 = (u32)(v12 ^ 0x80000000);
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v20)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v19)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v18)) ^ 0x80000000)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000)) / 100.0f) * (f32)v13), P(v14), nullptr, nullptr, P(t));
        }
        else
        {
          unit_matrix(P(&t->at<u8>(88)));
          v6 = t->at<s16>(276);
          v7 = t->at<s16>(274) ^ 0x80000000;
          v20 = t->at<s16>(272) ^ 0x80000000;
          v19 = (u32)(v7);
          v18 = (u32)(v6 ^ 0x80000000);
          trans_matrix( (f32)((f64)(s32)(((u32)(s64)(v20)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v19)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v18)) ^ 0x80000000)), P(&t->at<u8>(88)));
          scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
          mul_matrix(P(t->at<u32>(184)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
          unit_vector3d(P(v16));
          rot_trans_vect(P(v16), P((u8*)v15), P(&t->at<u8>(88)));
          v8 = t->at<s16>(278);
          v17 = v8 ^ 0x80000000;
          make_eparts( t->at<u16>(270), v15[0], v15[1], v15[2], (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), nullptr, nullptr, nullptr, P(t));
        }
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

// 801A914C effect002_move__FP7task_st
void effect002_move(task_st* t) {
    u32* v2 = nullptr;
    f64 v3 = 0;
    s32 v4 = 0;

  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803B1240))), P(&t->at<u8>(260)));
      t->at<f32>(232) = -1600.0f * t->at<f32>(56);
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      v4 = t->at<s16>(270);
      if ( v4 == 2578 )
      {
        unit_matrix(P(&t->at<u8>(88)));
        make_particle( t->at<u16>(270), t->at<f32>(44), (f32)(t->at<f32>(48) + t->at<f32>(232)), t->at<f32>(52), 1.0f, P(&t->at<u8>(88)), nullptr, nullptr, P(t));
        rot_y_matrix(0x8000, P(&t->at<u8>(88)));
        make_particle( t->at<u16>(270), t->at<f32>(44), (f32)(t->at<f32>(48) + t->at<f32>(232)), t->at<f32>(52), 1.0f, P(&t->at<u8>(88)), nullptr, nullptr, P(t));
      }
      else if ( v4 == 2563 )
      {
        make_hahen( 0, P((gc<u8>(0x803B12D0))), t->at<f32>(44), (f32)(t->at<f32>(48) + t->at<f32>(232)), t->at<f32>(52), t->at<f32>(48), 0xFFFFFFFF, P(t));
        v3 = t->at<f32>(56);
        t->at<f32>(232) = ppc_fmadds(400.0f, t->at<f32>(56), t->at<f32>(232));
      }
      t->at<u16>(270) = -1;
      if ( !t->at<u16>(264) )
        return;
    }
    v2 = P(t->at<u32>(196));
    if ( v2 )
      mem<u32>(v2) = 1;
    kill_task(P(t));
  }
  return;
}

// 801A92DC eparts009_move__FP7task_st
void eparts009_move(task_st* t) {
    s32 result = 0;
    f64 v4 = 0;
    u32 v5 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      t->at<f32>(48) = t->at<f32>(48) - 3.0f;
      do_seq2(P(&t->at<u8>(260)));
      if ( t->at<u16>(266) )
      {
        kill_task(P(t));
        goto LABEL_11;
      }
    }
    else if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803B1710))), t->at<u16>(40)));
      t->at<u16>(244) = P(game_rand() % 360);
      v7 = (game_rand() % 40) ^ 0x80000000;
      t->at<u16>(250) = P((s32)(f32)(0.8f + (f32)((f32)((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000)) / 100.0f)));
      if ( (game_rand() & 1) != 0 )
      {
        v8 = t->at<s16>(250) ^ 0x80000000;
        t->at<u16>(250) = P((s32)(f32)((f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)) * -1.0f));
      }
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x803B1710))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
  }
  if ( t->at<u8>(24) )
  {
    v9 = t->at<s16>(272) ^ 0x80000000;
    v4 = (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56));
    v5 = set_rgba(mem<u32>((u32)((gc<u8>(0x803B1710))) + 4 * (5 * t->at<s16>(496) + 1)), t->at<u16>(276));
    v11 = t->at<s16>(274) ^ 0x80000000;
    v10 = t->at<s16>(244) ^ 0x80000000;
    disp_sprite3d2( t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 0, (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(t->at<s16>(250))) * (f32)((f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)) + (f32)((f32)((f64)(s32)(((u32)(s64)(v11)) ^ 0x80000000)) / 10.0f)))) / 360.0), mem<u16>((u32)((gc<u8>(0x803B1710))) + 2 * (10 * t->at<s16>(496) + 1)), t->at<u16>(270), v4, v4, v5);
  }
LABEL_11:
  return;
}

// 801A95A0 eparts004_move__FP7task_st
void eparts004_move(task_st* t) {
    s32 result = 0;
    s16 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    u32 v10 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      if ( t->at<u16>(280) )
      {
        v7 = (f32)ppc_fmadds(t->at<f32>(56), (f32)((f64)(s32)(rnd(50))), t->at<f32>(52));
        v8 = (f32)ppc_fnmsubs(t->at<f32>(56), (f32)((f64)(s32)((game_rand() % 100 + 150))), t->at<f32>(48));
        v14 = rnd(50) ^ 0x80000000;
        make_eparts( t->at<u16>(280), (f32)ppc_fmadds(t->at<f32>(56), (f32)((f64)(s32)(((u32)(s64)(v14)) ^ 0x80000000)), t->at<f32>(44)), v8, v7, t->at<f32>(56), nullptr, nullptr, nullptr, P(t));
      }
      do_seq(P(&t->at<u8>(260)));
      if ( t->at<u16>(266) )
      {
        kill_task(P(t));
        goto LABEL_12;
      }
      t->at<f32>(232) = t->at<f32>(232) - 4.0f;
    }
    else if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803B1710))), t->at<u16>(40)));
      set_seq(P(mem<u32>((u32)((gc<u8>(0x803B1710))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
      v5 = game_rand();
      v6 = 0.0f;
      t->at<u16>(244) = P(v5 % 3600);
      t->at<f32>(232) = v6;
      ++t->at<u8>(24);
    }
  }
  if ( t->at<u8>(24) )
  {
    v9 = t->at<f32>(56);
    v10 = set_rgba(mem<u32>((u32)((gc<u8>(0x803B1710))) + 4 * (5 * t->at<s16>(496) + 1)), t->at<u16>(278));
    v15 = (t->at<s16>(244) + t->at<s16>(276)) ^ 0x80000000;
    v13 = t->at<s16>(272) ^ 0x80000000;
    disp_sprite3d2( t->at<f32>(44), (f32)(t->at<f32>(48) + t->at<f32>(232)), t->at<f32>(52), 0, (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v15)) ^ 0x80000000)) / 10.0f)) / 360.0), mem<u16>((u32)((gc<u8>(0x803B1710))) + 2 * (10 * t->at<s16>(496) + 1)), t->at<u16>(270), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v13)) ^ 0x80000000)) / 100.0f) * (f32)v9), (f32)((f32)((f32)((f64)(s32)(t->at<s16>(274))) / 100.0f) * (f32)v9), v10);
  }
LABEL_12:
  return;
}

// 801A989C eparts002_move__FP7task_st
void eparts002_move(task_st* t) {
    s32 result = 0;
    f64 v4 = 0;
    u32 v5 = 0;
    f64 v7 = 0;
    f64 v8 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      do_seq(P(&t->at<u8>(260)));
      if ( t->at<u16>(266) )
      {
        kill_task(P(t));
        goto LABEL_9;
      }
    }
    else if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803B1710))), t->at<u16>(40)));
      set_seq(P(mem<u32>((u32)((gc<u8>(0x803B1710))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
      t->at<u16>(244) = P((s16)game_rand() % 360);
      ++t->at<u8>(24);
    }
  }
  if ( t->at<u8>(24) )
  {
    v4 = t->at<f32>(56);
    v5 = set_rgba(mem<u32>((u32)((gc<u8>(0x803B1710))) + 4 * (5 * t->at<s16>(496) + 1)), t->at<u16>(278));
    v7 = t->at<s16>(276) ^ 0x80000000;
    v8 = t->at<s16>(272) ^ 0x80000000;
    disp_sprite3d2( t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 0, (s32)((f32)(65536.0f * (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000)) / 10.0f) + (f32)((f64)(s32)(t->at<s16>(244))))) / 360.0), mem<s16>(gc<u8>(0x803B1712)), t->at<u16>(270), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)) / 100.0f) * (f32)v4), (f32)((f32)((f32)((f64)(s32)(t->at<s16>(274))) / 100.0f) * (f32)v4), v5);
  }
LABEL_9:
  return;
}

// 801A9A94 effect003_move__FP7task_st
void effect003_move(task_st* t) {
    s32 result = 0;
    u32* v5 = nullptr;
    f64 v6 = 0;
    f64 v7 = 0;
    s32 v8 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    f64 v16 = 0;
    f64 v17 = 0;
    f64 v18 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803B13F0))), P(&t->at<u8>(260)));
      v5 = P(t->at<u32>(200));
      if ( v5 )
        t->at<u32>(332) = P(mem<u32>(v5));
      else
        t->at<u32>(332) = 0;
      ++t->at<u8>(24);
    }
    while ( 1 )
    {
      if ( t->at<u16>(266) )
      {
        kill_task(P(t));
        goto LABEL_29;
      }
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
        break;
LABEL_28:
      if ( !t->at<u16>(264) )
        goto LABEL_29;
    }
    if ( result >= 2574 )
    {
      unit_matrix(P(&t->at<u8>(88)));
      result = make_particle( t->at<u16>(270), t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 1.0f, P(&t->at<u8>(88)), nullptr, nullptr, P(t));
      goto LABEL_27;
    }
    switch ( result )
    {
      case 554:
      case 559:
        v11 = rnd(150) ^ 0x80000000;
        v6 = (f32)(t->at<f32>(52) + (f32)ppc_fmadds(t->at<f32>(56), (f32)((f64)(s32)(((u32)(s64)(v11)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276)))));
        v12 = rnd(150) ^ 0x80000000;
        v7 = (f32)(t->at<f32>(48) + (f32)ppc_fmadds(t->at<f32>(56), (f32)((f64)(s32)(((u32)(s64)(v12)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(274)))));
        v8 = rnd(150);
        v14 = t->at<s16>(272) ^ 0x80000000;
        make_eparts( t->at<u16>(270), (f32)(t->at<f32>(44) + (f32)ppc_fmadds(t->at<f32>(56), (f32)((f64)(s32)(v8)), (f32)((f64)(s32)(((u32)(s64)(v14)) ^ 0x80000000)))), v7, v6, (f32)((f32)((f32)((f64)(s32)(t->at<s16>(278))) / 1000.0f) * t->at<f32>(56)), nullptr, nullptr, P(t->at<u32>(200)), P(t));
        goto LABEL_27;
      case 553:
        if ( (t->at<u32>(332) & 1) == 0 )
          goto LABEL_27;
        break;
      case 581:
        if ( (t->at<u32>(332) & 0x10) != 0 )
        {
          unit_matrix(P(&t->at<u8>(88)));
          trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
          v16 = t->at<s16>(278) ^ 0x80000000;
          make_eparts( t->at<u16>(270), 0.0f, 0.0f, 0.0f, (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v16)) ^ 0x80000000)) / 1000.0f) * t->at<f32>(56)), P(&t->at<u8>(88)), nullptr, P(t->at<u32>(200)), P(t));
        }
        goto LABEL_27;
      case 582:
        if ( (t->at<u32>(332) & 0x100) != 0 )
        {
          unit_matrix(P(&t->at<u8>(88)));
          trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
          v17 = t->at<s16>(278) ^ 0x80000000;
          make_eparts( t->at<u16>(270), 0.0f, -50.0f, 0.0f, (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000)) / 1000.0f) * t->at<f32>(56)), P(&t->at<u8>(88)), nullptr, P(t->at<u32>(200)), P(t));
        }
        goto LABEL_27;
      default:
        if ( result == 633 && (t->at<u32>(332) & 0x1000) == 0 )
        {
LABEL_27:
          t->at<u16>(270) = -1;
          goto LABEL_28;
        }
        break;
    }
    v13 = t->at<s16>(278) ^ 0x80000000;
    v15 = t->at<s16>(274) ^ 0x80000000;
    v18 = t->at<s16>(272) ^ 0x80000000;
    make_eparts( result, (f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v18)) ^ 0x80000000)), t->at<f32>(56), t->at<f32>(44)), (f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v15)) ^ 0x80000000)), t->at<f32>(56), t->at<f32>(48)), (f32)ppc_fmadds((f32)((f64)(s32)(t->at<s16>(276))), t->at<f32>(56), t->at<f32>(52)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v13)) ^ 0x80000000)) / 1000.0f) * t->at<f32>(56)), nullptr, nullptr, P(t->at<u32>(200)), P(t));
    goto LABEL_27;
  }
LABEL_29:
  return;
}

// 801AA020 effect004_move__FP7task_st
void effect004_move(task_st* t) {
    alignas(8) u8 frame_[200] = {};  // original stack layout
    VECTOR3D (&v16)[16] = *reinterpret_cast<VECTOR3D (*)[16]>(frame_ + 8);
    f64& v17 = *reinterpret_cast<f64*>(frame_ + 24);
    s32& v19 = *reinterpret_cast<s32*>(frame_ + 36);
    f64& v20 = *reinterpret_cast<f64*>(frame_ + 40);
    s32& v22 = *reinterpret_cast<s32*>(frame_ + 52);
    f64& v23 = *reinterpret_cast<f64*>(frame_ + 56);
    s64& v24 = *reinterpret_cast<s64*>(frame_ + 64);
    s32 result = 0;
    u8* v4 = nullptr;
    u32* v5 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    s32 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;

  v4 = P(&t->at<u8>(24));
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !*v4 )
    {
      set_seq3(P((gc<u8>(0x803B1750))), P(v4 + 236));
      at<u16>(v4, 220) = P(game_rand() % 360);
      at<u16>(v4, 218) = P((s16)game_rand() % 360);
      ++*v4;
    }
    while ( !at<u16>(v4, 242) )
    {
      do_seq3(P(v4 + 236));
      result = at<s16>(v4, 246);
      if ( (result & 0x8000u) == 0 )
      {
        if ( result == 2562 )
        {
          make_hahen( 0, P((gc<u8>(0x803B17B0))), at<f32>(v4, 20), at<f32>(v4, 24), at<f32>(v4, 28), 0.0f, 0x968C8CFF, P(t));
        }
        else
        {
          unit_matrix(P(v4 + 112));
          v6 = at<s16>(v4, 218);
          v17 = (v6 << 16) ^ 0x80000000;
          v19 = (s32)(((f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000)) / 360.0);
          rot_y_matrix(v19, P(v4 + 112));
          v7 = at<s16>(v4, 220);
          v20 = (v7 << 16) ^ 0x80000000;
          v22 = (s32)(((f64)(s32)(((u32)(s64)(v20)) ^ 0x80000000)) / 360.0);
          rot_z_matrix(v22, P(v4 + 112));
          at<u16>(v4, 218) += rnd(15) + 60;
          at<u16>(v4, 220) += rnd(30) + 120;
          v8 = game_rand();
          v9 = at<f32>(v4, 32);
          v23 = (v8 % 150 + 300) ^ 0x80000000;
          v10 = (f32)((f32)v9 * (f32)((f64)(s32)(((u32)(s64)(v23)) ^ 0x80000000)));
          v11 = game_rand();
          v12 = at<f32>(v4, 32);
          v24 = (u32)((v11 % 150 + 300) ^ 0x80000000);
          set_vector3d( P(v16), v10, 0.0f, (f32)((f32)v12 * (f32)((f64)(s32)(((u32)(s64)(v24)) ^ 0x80000000))));
          rot_trans_vect(P(v16), P(v4 + 192), P(v4 + 112));
          v13 = 1.6f;
          v14 = 3.0f;
          mem<u32>(&v4[4 * at<s16>(v4, 248) + 308]) = at<s16>(v4, 250);
          result = make_efc( at<s16>(v4, 246), 0, 0, P((s32)&v4[4 * at<s16>(v4, 248) + 308]), P((s32)t), (f32)(at<f32>(v4, 20) + at<f32>(v4, 192)), (f32)(at<f32>(v4, 24) + at<f32>(v4, 196)), (f32)(at<f32>(v4, 28) + at<f32>(v4, 200)), (f32)((f32)v14 * (f32)((f32)v13 * at<f32>(v4, 32))));
        }
        at<u16>(v4, 246) = -1;
      }
      if ( !at<u16>(v4, 240) )
        goto LABEL_14;
    }
    v5 = P(mem<u32>(reinterpret_cast<u8*>(v4) + 172));
    if ( v5 )
      mem<u32>(v5) = 1;
    kill_task(P(t));
  }
LABEL_14:
  return;
}

// 801AA368 eparts078_move__FP7task_st
void eparts078_move(task_st* t) {
    s32 v1 = 0;
    f64 v2 = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;

  v1 = t->at<s16>(40);
  if ( v1 == 631 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 0.6f;
      t->at<u32>(480) = 255;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = -10223361;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x803B1D60)))); return; }
  }
  if ( v1 >= 631 )
  {
    if ( v1 == 672 )
    {
      if ( !t->at<u8>(24) )
      {
        v4 = 0.0f;
        t->at<f32>(60) = 5.0f;
        v5 = -15.0f;
        t->at<f32>(488) = v4;
        v6 = -0.3f;
        t->at<f32>(484) = v5;
        t->at<f32>(480) = v4;
        t->at<f32>(476) = v4;
        t->at<f32>(472) = v6;
        t->at<f32>(468) = v4;
        t->at<u32>(80) = 20;
      }
      { sp3d_type03_move(P(t), P((gc<u8>(0x803B1D60)))); return; }
    }
    if ( v1 > 632 )
      return;
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 0.5f;
      t->at<u32>(480) = -16776961;
      t->at<u32>(476) = -16776961;
      t->at<u32>(472) = -16776961;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x803B1D60)))); return; }
  }
  if ( v1 != 629 && v1 >= 628 )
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
    }
    { sp3d_type03_move(P(t), P((gc<u8>(0x803B1D60)))); return; }
  }
  return;
}

// 801AA4DC effect005_move__FP7task_st
void effect005_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803B1840))), P(&t->at<u8>(260)));
      if ( (t->at<u16>(42) & 0x40) == 0 )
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

// 801AA644 eparts123_move__FP7task_st
void eparts123_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    u32* v4 = nullptr;
    u32 v5 = 0;
    u32 v6 = 0;
    f64 v7 = 0;

  v3 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( g_pauseCount )
    goto LABEL_9;
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803B2078))), t->at<u16>(40)));
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x803B2078))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    goto LABEL_9;
  }
  do_seq2(P(&t->at<u8>(260)));
  if ( !t->at<u16>(266) )
  {
LABEL_9:
    if ( t->at<u8>(24) )
    {
      unit_matrix(P(&t->at<u8>(88)));
      mul_matrix(P(mem<u32>(v3 + 12)), P((u8*)(mem<u32>(v3 + 48) + 5304)), P(&t->at<u8>(88)));
      rot_trans_vect(P((gc<u8>(0x803B20C8))), P(&t->at<u8>(216)), P(&t->at<u8>(88)));
      v5 = set_rgba(0, t->at<u16>(274));
      v6 = set_rgba(mem<u32>((u32)((gc<u8>(0x803B2078))) + 4 * (5 * t->at<s16>(496) + 1)), t->at<u16>(274));
      v7 = t->at<s16>(272) ^ 0x80000000;
      return disp_sprite3d3( t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), 0, (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000)) * t->at<f32>(56)) / 200.0f), 1.0f, v6, v5, 0, 0, 20);
    }
    return;
  }
  v4 = P(t->at<u32>(196));
  if ( v4 )
    mem<u32>(v4) = 1;
  return kill_task(P(t));
}

// 801AA7EC eparts007_move__FP7task_st
void eparts007_move(task_st* t) {
    s32 result = 0;
    u32* v4 = nullptr;
    f64 v5 = 0;
    u32 v6 = 0;
    u32 v7 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;

  result = (s32)&g_frameCount;
  if ( g_pauseCount )
    goto LABEL_9;
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803B2078))), t->at<u16>(40)));
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x803B2078))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
      t->at<u16>(242) = P((s16)game_rand() % 3600);
      ++t->at<u8>(24);
    }
    goto LABEL_9;
  }
  do_seq2(P(&t->at<u8>(260)));
  if ( !t->at<u16>(266) )
  {
LABEL_9:
    if ( t->at<u8>(24) )
    {
      v5 = t->at<f32>(56);
      if ( t->at<u16>(40) == 557 )
      {
        v7 = set_rgba(mem<u32>((u32)((gc<u8>(0x803B2078))) + 4 * (5 * t->at<s16>(496) + 1)), t->at<u16>(278));
        v12 = t->at<s16>(276) ^ 0x80000000;
        v10 = t->at<s16>(272) ^ 0x80000000;
        disp_sprite3d2( t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), -50, (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v12)) ^ 0x80000000)) / 10.0f)) / 360.0), mem<u16>((u32)((gc<u8>(0x803B2078))) + 2 * (10 * t->at<s16>(496) + 1)), t->at<u16>(270), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)) / 100.0f) * (f32)v5), (f32)((f32)((f32)((f64)(s32)(t->at<s16>(274))) / 100.0f) * (f32)v5), v7);
      }
      else
      {
        v6 = set_rgba(mem<u32>((u32)((gc<u8>(0x803B2078))) + 4 * (5 * t->at<s16>(496) + 1)), t->at<u16>(278));
        v9 = (t->at<s16>(276) + t->at<s16>(242)) ^ 0x80000000;
        v11 = t->at<s16>(272) ^ 0x80000000;
        disp_sprite3d2( t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), -50, (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)) / 10.0f)) / 360.0), mem<u16>((u32)((gc<u8>(0x803B2078))) + 2 * (10 * t->at<s16>(496) + 1)), t->at<u16>(270), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v11)) ^ 0x80000000)) / 100.0f) * (f32)v5), (f32)((f32)((f32)((f64)(s32)(t->at<s16>(274))) / 100.0f) * (f32)v5), v6);
      }
    }
    goto LABEL_13;
  }
  v4 = P(t->at<u32>(196));
  if ( v4 )
    mem<u32>(v4) = 1;
  kill_task(P(t));
LABEL_13:
  return;
}

// 801AAAE0 eparts006_move__FP7task_st
void eparts006_move(task_st* t) {
    s32 result = 0;
    u32* v3 = nullptr;
    u32 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( g_pauseCount )
    goto LABEL_9;
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803B2078))), t->at<u16>(40)));
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x803B2078))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
      set_seq(P(mem<u32>((u32)((gc<u8>(0x803B2078))) + 4 * (5 * t->at<s16>(496) + 3))), P(&t->at<u8>(284)));
      t->at<u16>(244) = 0;
      ++t->at<u8>(24);
    }
    goto LABEL_9;
  }
  do_seq2(P(&t->at<u8>(260)));
  do_seq(P(&t->at<u8>(284)));
  if ( !t->at<u16>(290) )
  {
LABEL_9:
    if ( t->at<u8>(24) )
    {
      unit_matrix(P(&t->at<u8>(88)));
      v5 = t->at<s16>(272) ^ 0x80000000;
      scale_matrix( (f32)((f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)) / 100.0f), (f32)((f32)((f64)(s32)(t->at<s16>(274))) / 100.0f), (f32)((f32)((f64)(s32)(t->at<s16>(276))) / 100.0f), P(&t->at<u8>(88)));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
      scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
      mul_matrix(P(t->at<u32>(184)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
      v4 = set_rgba(mem<u32>((u32)((gc<u8>(0x803B2078))) + 4 * (5 * t->at<s16>(496) + 1)), t->at<u16>(278));
      { disp_mdl2_custom( P(&t->at<u8>(88)), mem<u16>((u32)((gc<u8>(0x803B2078))) + 2 * (10 * t->at<s16>(496) + 1)), t->at<u16>(294), v4, 3, 0.0f, 0.0f, 0); return; }
    }
    return;
  }
  v3 = P(t->at<u32>(196));
  if ( v3 )
    mem<u32>(v3) = 1;
  return kill_task(P(t));
}

// 801AACF0 effect006_move__FP7task_st
void effect006_move(task_st* t) {
    alignas(8) u8 frame_[80] = {};  // original stack layout
    f32& v18 = *reinterpret_cast<f32*>(frame_ + 8);
    f32& v19 = *reinterpret_cast<f32*>(frame_ + 12);
    f32& v20 = *reinterpret_cast<f32*>(frame_ + 16);
    f32& v21 = *reinterpret_cast<f32*>(frame_ + 20);
    f32& v22 = *reinterpret_cast<f32*>(frame_ + 24);
    f32& v23 = *reinterpret_cast<f32*>(frame_ + 28);
    s64& v24 = *reinterpret_cast<s64*>(frame_ + 32);
    s64& v25 = *reinterpret_cast<s64*>(frame_ + 40);
    s64& v26 = *reinterpret_cast<s64*>(frame_ + 48);
    f64& v27 = *reinterpret_cast<f64*>(frame_ + 56);
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    u32 v5 = 0;
    u32* v6 = nullptr;
    s32 v7 = 0;
    u32 v8 = 0;
    s32 v9 = 0;
    u32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    u32 v14 = 0;
    s32 v15 = 0;
    f64 v16 = 0;
    u8* v17 = nullptr;

  v3 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    v4 = (s8)t->at<u8>(24);
    if ( v4 == 1 )
    {
      if ( t->at<u16>(268) == 60 )
      {
        mem<s16>(gc<u8>(0x803B212C)) = 0;
        mem<s32>(gc<u8>(0x803B2134)) = P(mem<u32>(v3 + 164));
        v5 = sub_80169EA4((s32)(gc<u8>(0x803B2108)), (s32)t);
        unit_matrix(P(&t->at<u8>(88)));
        mul_matrix(P(mem<u32>(v3 + 12)), P((u8*)(mem<u32>(v3 + 48) + 5304)), P(&t->at<u8>(88)));
        rot_trans_vect(P((gc<u8>(0x803B20D4))), P((u8*)&v21), P(&t->at<u8>(88)));
        rot_trans_vect(P((gc<u8>(0x803B20E0))), P((u8*)&v18), P(&t->at<u8>(88)));
        mem<f32>(gc<u8>(0x803B2110)) = v21;
        mem<f32>(gc<u8>(0x803B2114)) = v22;
        mem<f32>(gc<u8>(0x803B2118)) = v23;
        mem<f32>(gc<u8>(0x803B211C)) = v18;
        mem<f32>(gc<u8>(0x803B2120)) = v19;
        mem<f32>(gc<u8>(0x803B2124)) = v20;
        mem<s16>(gc<u8>(0x803B215C)) = 0;
        mem<s32>(gc<u8>(0x803B2164)) = P(mem<u32>(v3 + 164) + v5);
        sub_80169EA4((s32)(gc<u8>(0x803B2138)), (s32)t);
        rot_trans_vect(P((gc<u8>(0x803B20EC))), P((u8*)&v21), P(&t->at<u8>(88)));
        rot_trans_vect(P((gc<u8>(0x803B20F8))), P((u8*)&v18), P(&t->at<u8>(88)));
        mem<f32>(gc<u8>(0x803B2140)) = v21;
        mem<f32>(gc<u8>(0x803B2144)) = v22;
        mem<f32>(gc<u8>(0x803B2148)) = v23;
        mem<f32>(gc<u8>(0x803B214C)) = v18;
        mem<f32>(gc<u8>(0x803B2150)) = v19;
        mem<f32>(gc<u8>(0x803B2154)) = v20;
        ++t->at<u8>(24);
      }
    }
    else if ( v4 >= 1 )
    {
      if ( v4 < 3 )
      {
        unit_matrix(P(&t->at<u8>(88)));
        mul_matrix(P(mem<u32>(v3 + 12)), P((u8*)(mem<u32>(v3 + 48) + 5304)), P(&t->at<u8>(88)));
        rot_trans_vect(P((gc<u8>(0x803B20D4))), P((u8*)&v21), P(&t->at<u8>(88)));
        rot_trans_vect(P((gc<u8>(0x803B20E0))), P((u8*)&v18), P(&t->at<u8>(88)));
        mem<f32>(gc<u8>(0x803B2110)) = v21;
        mem<f32>(gc<u8>(0x803B2114)) = v22;
        mem<f32>(gc<u8>(0x803B2118)) = v23;
        mem<f32>(gc<u8>(0x803B211C)) = v18;
        mem<f32>(gc<u8>(0x803B2120)) = v19;
        mem<f32>(gc<u8>(0x803B2124)) = v20;
        rot_trans_vect(P((gc<u8>(0x803B20EC))), P((u8*)&v21), P(&t->at<u8>(88)));
        rot_trans_vect(P((gc<u8>(0x803B20F8))), P((u8*)&v18), P(&t->at<u8>(88)));
        mem<f32>(gc<u8>(0x803B2140)) = v21;
        mem<f32>(gc<u8>(0x803B2144)) = v22;
        mem<f32>(gc<u8>(0x803B2148)) = v23;
        mem<f32>(gc<u8>(0x803B214C)) = v18;
        mem<f32>(gc<u8>(0x803B2150)) = v19;
        mem<f32>(gc<u8>(0x803B2154)) = v20;
        if ( t->at<u16>(268) == 147 )
        {
          mem<s16>(gc<u8>(0x803B212C)) = 1;
          mem<s16>(gc<u8>(0x803B215C)) = 1;
          ++t->at<u8>(24);
        }
      }
    }
    else if ( v4 >= 0 )
    {
      set_seq3(P((gc<u8>(0x803B1DC8))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( result < 2574 )
        {
          if ( t->at<u16>(282) )
          {
            v12 = t->at<s16>(272);
            v13 = t->at<s16>(274);
            v24 = t->at<s16>(278) ^ 0x80000000;
            v14 = v13 ^ 0x80000000;
            v15 = t->at<s16>(276);
            v27 = v12 ^ 0x80000000;
            v16 = t->at<f32>(56);
            v17 = P(t->at<u32>(184));
            v26 = (u32)(v14);
            v25 = (u32)(v15 ^ 0x80000000);
            make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v27)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v26)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v25)) ^ 0x80000000)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v24)) ^ 0x80000000)) / 100.0f) * (f32)v16), P(v17), nullptr, nullptr, P(t));
          }
          else
          {
            unit_matrix(P(&t->at<u8>(88)));
            v9 = t->at<s16>(276);
            v10 = t->at<s16>(274) ^ 0x80000000;
            v26 = t->at<s16>(272) ^ 0x80000000;
            v25 = (u32)(v10);
            v24 = (u32)(v9 ^ 0x80000000);
            trans_matrix( (f32)((f64)(s32)(((u32)(s64)(v26)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v25)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v24)) ^ 0x80000000)), P(&t->at<u8>(88)));
            scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
            mul_matrix(P(t->at<u32>(184)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
            unit_vector3d(P((u8*)&v21));
            rot_trans_vect(P((u8*)&v21), P((u8*)&v18), P(&t->at<u8>(88)));
            v11 = t->at<s16>(278);
            v27 = v11 ^ 0x80000000;
            make_eparts( t->at<u16>(270), v18, v19, v20, (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v27)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), nullptr, nullptr, P(t->at<u32>(200)), P(t));
          }
        }
        else
        {
          unit_matrix(P(&t->at<u8>(88)));
          v7 = t->at<s16>(276);
          v8 = t->at<s16>(274) ^ 0x80000000;
          v24 = t->at<s16>(272) ^ 0x80000000;
          v25 = (u32)(v8);
          v26 = (u32)(v7 ^ 0x80000000);
          trans_matrix( (f32)((f64)(s32)(((u32)(s64)(v24)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v25)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v26)) ^ 0x80000000)), P(&t->at<u8>(88)));
          scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
          mul_matrix(P(t->at<u32>(184)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
          unit_vector3d(P((u8*)&v21));
          rot_trans_vect(P((u8*)&v21), P((u8*)&v18), P(&t->at<u8>(88)));
          result = make_particle( t->at<u16>(270), v18, v19, v20, 1.0f, P(&t->at<u8>(88)), nullptr, nullptr, P(t));
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    v6 = P(t->at<u32>(196));
    if ( v6 )
      mem<u32>(v6) = 1;
    return kill_task(P(t));
  }
  return;
}

// 801AB274 __sinit_ef006_cpp
s32 _sinit_ef006_cpp() {
    s32 v0 = 0;
    s32 result = 0;
    s32 v2 = 0;

  { u64 id_ = name2id("white"); mem<s32>(gc<u8>(0x803B2108)) = (u32)(id_ >> 32); v0 = (u32)id_; }
  mem<s32>(gc<u8>(0x803B210C)) = P(v0);
  { u64 id_ = name2id("white"); result = (u32)(id_ >> 32); v2 = (u32)id_; }
  mem<s32>(gc<u8>(0x803B213C)) = P(v2);
  mem<s32>(gc<u8>(0x803B2138)) = P(result);
  return result;
}

// 801AB2BC eparts079_move__FP7task_st
void eparts079_move(task_st* t) {
    s32 result = 0;
    u32* v4 = nullptr;
    f64 v5 = 0;
    u32 v6 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;

  result = (s32)&g_frameCount;
  if ( g_pauseCount )
    goto LABEL_11;
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803B2698))), t->at<u16>(40)));
      t->at<u16>(244) = P(game_rand() % 360);
      v8 = (game_rand() % 40) ^ 0x80000000;
      t->at<u16>(250) = P((s32)(f32)(0.8f + (f32)((f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)) / 100.0f)));
      if ( (game_rand() & 1) != 0 )
      {
        v9 = t->at<s16>(250) ^ 0x80000000;
        t->at<u16>(250) = P((s32)(f32)((f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)) * -1.0f));
      }
      set_seq(P(mem<u32>((u32)((gc<u8>(0x803B2698))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x803B2698))) + 4 * (5 * t->at<s16>(496) + 3))), P(&t->at<u8>(284)));
      v10 = t->at<s16>(302) ^ 0x80000000;
      t->at<f32>(232) = (f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000);
      t->at<f32>(232) = t->at<f32>(232) * t->at<f32>(56);
      ++t->at<u8>(24);
    }
    goto LABEL_11;
  }
  t->at<f32>(48) = t->at<f32>(48) + t->at<f32>(232);
  do_seq(P(&t->at<u8>(260)));
  do_seq2(P(&t->at<u8>(284)));
  if ( !t->at<u16>(290) )
  {
LABEL_11:
    if ( t->at<u8>(24) )
    {
      v11 = t->at<s16>(296) ^ 0x80000000;
      v5 = (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v11)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56));
      v6 = set_rgba(mem<u32>((u32)((gc<u8>(0x803B2698))) + 4 * (5 * t->at<s16>(496) + 1)), t->at<u16>(300));
      v13 = t->at<s16>(298) ^ 0x80000000;
      v12 = t->at<s16>(244) ^ 0x80000000;
      disp_sprite3d2( t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 0, (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(t->at<s16>(250))) * (f32)((f32)((f64)(s32)(((u32)(s64)(v12)) ^ 0x80000000)) + (f32)((f32)((f64)(s32)(((u32)(s64)(v13)) ^ 0x80000000)) / 10.0f)))) / 360.0), mem<u16>((u32)((gc<u8>(0x803B2698))) + 2 * (10 * t->at<s16>(496) + 1)), t->at<u16>(270), v5, v5, v6);
    }
    goto LABEL_13;
  }
  v4 = P(t->at<u32>(196));
  if ( v4 )
    mem<u32>(v4) = 1;
  kill_task(P(t));
LABEL_13:
  return;
}

// 801AB5F0 eparts018_move__FP7task_st
void eparts018_move(task_st* t) {
    s32 v1 = 0;
    f64 v2 = 0;

  v1 = t->at<s16>(40);
  if ( v1 >= 570 )
  {
    if ( v1 == 573 )
    {
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 0.8f;
        t->at<u32>(480) = -6932481;
        t->at<u32>(476) = -6932481;
        t->at<u32>(472) = -6932481;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 22;
      }
    }
    else
    {
      if ( v1 != 572 )
        return;
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 0.9f;
        t->at<u32>(480) = 255;
        t->at<u32>(476) = 255;
        t->at<u32>(472) = 1689583615;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 20;
      }
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x803B2698)))); return; }
  }
  if ( v1 == 563 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 0.8f;
      t->at<u32>(480) = 255;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = -1765212161;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x803B2698)))); return; }
  }
  if ( v1 >= 568 )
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
    { sp3d_type03_move(P(t), P((gc<u8>(0x803B2698)))); return; }
  }
  return;
}

// 801AB754 effect007_move__FP7task_st
void effect007_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;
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
      if ( (t->at<u16>(42) & 0x40) != 0 )
      {
        rot_trans_vect(P(&t->at<u8>(44)), P(&t->at<u8>(44)), P(&t->at<u8>(136)));
      }
      else
      {
        unit_matrix(P(&t->at<u8>(136)));
        trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(136)));
      }
      set_seq3(P((gc<u8>(0x803B2168))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( result < 2574 )
        {
          v4 = t->at<s16>(282);
          if ( v4 == 1 )
          {
            v9 = t->at<s16>(278) ^ 0x80000000;
            v5 = t->at<s16>(274) ^ 0x80000000;
            v7 = t->at<s16>(272) ^ 0x80000000;
            make_eparts( result, (f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000)), t->at<f32>(56), t->at<f32>(44)), (f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)), t->at<f32>(56), t->at<f32>(48)), (f32)ppc_fmadds((f32)((f64)(s32)(t->at<s16>(276))), t->at<f32>(56), t->at<f32>(52)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), nullptr, nullptr, P(t->at<u32>(200)), P(t));
          }
          else if ( !(u16)v4 )
          {
            v6 = t->at<s16>(278) ^ 0x80000000;
            v10 = t->at<s16>(272) ^ 0x80000000;
            v8 = t->at<s16>(274) ^ 0x80000000;
            make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(136)), nullptr, P(t->at<u32>(200)), P(t));
          }
        }
        else
        {
          unit_matrix(P(&t->at<u8>(88)));
          if ( (t->at<u16>(42) & 0x40) != 0 )
          {
            v3 = game_rand();
            rot_y_matrix( (s32)(((f64)(s32)(((v3 % 360) << 16))) / 360.0), P(&t->at<u8>(88)));
          }
          else if ( t->at<f32>(44) <= (f64)0.0f )
          {
            rot_y_matrix(0x4000, P(&t->at<u8>(88)));
          }
          else
          {
            rot_y_matrix(-16384, P(&t->at<u8>(88)));
          }
          scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
          result = make_particle( t->at<u16>(270), t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 1.0f, P(&t->at<u8>(88)), nullptr, nullptr, P(t));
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

// 801ABA70 eparts037_move__FP7task_st
void eparts037_move(task_st* t) {
    s32 v1 = 0;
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

  v1 = t->at<s16>(40);
  if ( v1 == 591 )
  {
    if ( !t->at<u8>(24) )
    {
      v2 = 0.0f;
      v3 = 20.0f;
      t->at<f32>(488) = 0.0f;
      v4 = 1.0f;
      t->at<f32>(484) = v2;
      t->at<f32>(480) = v3;
      t->at<f32>(476) = v2;
      t->at<f32>(472) = v2;
      t->at<f32>(468) = v4;
    }
    { mdl_type05_move(P(t), P((gc<u8>(0x803B2CA0)))); return; }
  }
  if ( v1 < 591 )
  {
    if ( v1 < 587 )
    {
      if ( v1 != 574 )
        return;
      if ( !t->at<u8>(24) )
      {
        v8 = 0.0f;
        v9 = -10.0f;
        t->at<f32>(488) = 0.0f;
        t->at<f32>(484) = v8;
        t->at<f32>(480) = v9;
        t->at<f32>(476) = v8;
        t->at<f32>(472) = v8;
        t->at<f32>(468) = v8;
      }
      { mdl_type05_move(P(t), P((gc<u8>(0x803B2CA0)))); return; }
    }
    if ( v1 != 589 )
      { mdl_type00_move(P(t), P((gc<u8>(0x803B2CA0)))); return; }
    return;
  }
  if ( v1 == 612 )
  {
    if ( !t->at<u8>(24) )
    {
      v10 = 0.0f;
      v11 = -30.0f;
      t->at<f32>(488) = 0.0f;
      v12 = -1.0f;
      t->at<f32>(484) = v10;
      t->at<f32>(480) = v11;
      t->at<f32>(476) = v10;
      t->at<f32>(472) = v10;
      t->at<f32>(468) = v12;
    }
    { mdl_type05_move(P(t), P((gc<u8>(0x803B2CA0)))); return; }
  }
  if ( v1 < 612 )
  {
    if ( v1 >= 593 )
      return;
    if ( !t->at<u8>(24) )
    {
      v5 = 0.0f;
      v6 = 10.0f;
      t->at<f32>(488) = 0.0f;
      v7 = 1.0f;
      t->at<f32>(484) = v5;
      t->at<f32>(480) = v6;
      t->at<f32>(476) = v5;
      t->at<f32>(472) = v5;
      t->at<f32>(468) = v7;
    }
    { mdl_type05_move(P(t), P((gc<u8>(0x803B2CA0)))); return; }
  }
  if ( v1 == 749 )
    { mdl_type00_move(P(t), P((gc<u8>(0x803B2CA0)))); return; }
  return;
}

// 801ABBE8 effect009_move__FP7task_st
void effect009_move(task_st* t) {
    s32 result = 0;
    u32* v3 = nullptr;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;

  result = t->at<u32>(12);
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      if ( t->at<u16>(40) == 9 )
      {
        set_seq3(P((gc<u8>(0x803B2710))), P(&t->at<u8>(260)));
      }
      else if ( mem<u16>(result + 40) == 371 )
      {
        set_seq3(P((gc<u8>(0x803B28A0))), P(&t->at<u8>(260)));
      }
      else
      {
        set_seq3(P((gc<u8>(0x803B27D0))), P(&t->at<u8>(260)));
      }
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( t->at<u16>(282) )
        {
          v5 = t->at<s16>(278) ^ 0x80000000;
          v7 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(274))), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, nullptr, P(t));
        }
        else
        {
          unit_matrix(P(&t->at<u8>(88)));
          v4 = t->at<s16>(272) ^ 0x80000000;
          trans_matrix( (f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(274))), (f32)((f64)(s32)(t->at<s16>(276))), P(&t->at<u8>(88)));
          scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
          mul_matrix(P(t->at<u32>(184)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
          unit_vector3d(P(&t->at<u8>(216)));
          rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(&t->at<u8>(88)));
          v6 = t->at<s16>(278) ^ 0x80000000;
          make_eparts( t->at<u16>(270), t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), nullptr, nullptr, nullptr, P(t));
        }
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

// 801ABE70 eparts100_move__FP7task_st
void eparts100_move(task_st* t) {
    s32 v2 = 0;
    u32 v3 = 0;
    u32 v4 = 0;
    u32 v5 = 0;
    u32 v6 = 0;
    f64 v8 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  if ( !g_pauseCount )
  {
    v2 = (s8)mem<u8>(a1 + 24);
    if ( v2 == 1 )
    {
      if ( mem<u16>(a1 + 266) )
        set_seq2(P(mem<u32>((u32)((gc<u8>(0x803B34B0))) + 4 * (5 * mem<s16>(a1 + 496) + 2))), P(a1 + 260));
      if ( t->at<u16>(290) )
        set_seq2(P(mem<u32>((u32)((gc<u8>(0x803B34B0))) + 4 * (5 * t->at<s16>(496) + 3))), P(&t->at<u8>(284)));
      do_seq2(P(&t->at<u8>(260)));
      do_seq2(P(&t->at<u8>(284)));
      t->at<u32>(32) = 24;
      ++t->at<u8>(24);
    }
    else if ( v2 >= 1 )
    {
      if ( v2 < 3 )
      {
        if ( mem<u16>(a1 + 266) )
          return kill_task(P(a1));
        if ( mem<u16>(a1 + 290) )
          set_seq2(P(mem<u32>((u32)((gc<u8>(0x803B34B0))) + 4 * (5 * mem<s16>(a1 + 496) + 3))), P(a1 + 284));
        do_seq2(P(&t->at<u8>(260)));
        do_seq2(P(&t->at<u8>(284)));
      }
    }
    else if ( v2 >= 0 )
    {
      mem<u16>(a1 + 496) = P(get_set_no(P((u8*)(gc<u8>(0x803B34B0))), mem<u16>(a1 + 40)));
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x803B34B0))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x803B34B0))) + 4 * (5 * t->at<s16>(496) + 3))), P(&t->at<u8>(284)));
      ++t->at<u8>(24);
    }
  }
  if ( t->at<u8>(24) )
  {
    v3 = set_rgba(0xFFu, t->at<u16>(296));
    v4 = set_rgba(0x202080FFu, t->at<u16>(296));
    v5 = set_rgba(0x202080FFu, t->at<u16>(296));
    v6 = set_rgba(0xFFu, t->at<u16>(296));
    v8 = t->at<s16>(272) ^ 0x80000000;
    return disp_sprite3d3( t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), -500, (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)) * t->at<f32>(56)) / 200.0f), 0.7f, v6, v5, v4, v3, 20);
  }
  return;
}

// 801AC0D0 eparts058_move__FP7task_st
void eparts058_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    s32 v4 = 0;
    u32 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      do_seq2(P(&t->at<u8>(260)));
      if ( t->at<u16>(266) )
        return kill_task(P(t));
    }
    else if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803B34B0))), t->at<u16>(40)));
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x803B34B0))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
      t->at<u32>(32) = 0;
      t->at<u16>(242) = 0;
      v6 = rnd(600) ^ 0x80000000;
      v3 = 0.0f;
      t->at<f32>(44) = t->at<f32>(56) * (f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000));
      t->at<f32>(48) = v3;
      t->at<f32>(52) = t->at<f32>(56) * (f32)((f64)(s32)(rnd(600)));
      v4 = t->at<s16>(40);
      if ( v4 == 608 || v4 == 609 )
        t->at<u16>(242) = P((s16)game_rand() % 360);
      ++t->at<u8>(24);
    }
  }
  if ( t->at<u8>(24) )
  {
    unit_matrix(P(&t->at<u8>(88)));
    v7 = (t->at<s16>(242) << 16) ^ 0x80000000;
    rot_y_matrix((s32)(((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000)) / 360.0), P(&t->at<u8>(88)));
    v8 = t->at<s16>(272) ^ 0x80000000;
    scale_matrix( (f32)((f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)) / 100.0f), (f32)((f32)((f64)(s32)(t->at<s16>(274))) / 100.0f), (f32)((f32)((f64)(s32)(t->at<s16>(276))) / 100.0f), P(&t->at<u8>(88)));
    trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
    scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
    mul_matrix(P(t->at<u32>(184)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
    v5 = set_rgba(mem<u32>((u32)((gc<u8>(0x803B34B0))) + 4 * (5 * t->at<s16>(496) + 1)), t->at<u16>(278));
    { disp_mdl2_custom( P(&t->at<u8>(88)), mem<u16>((u32)((gc<u8>(0x803B34B0))) + 2 * (10 * t->at<s16>(496) + 1)), t->at<u16>(270), v5, 3, 0.0f, 0.0f, 0); return; }
  }
  return;
}

// 801AC394 eparts057_move__FP7task_st
void eparts057_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    u32 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;

  v3 = t->at<u8>(24);
  result = (s32)(gc<u8>(0x803B0000));
  if ( v3 == 1 )
  {
    do_seq2(P(&t->at<u8>(260)));
    result = t->at<u32>(32);
    if ( result )
      t->at<u32>(32) = P(result - 1);
    else
      do_seq(P(&t->at<u8>(284)));
    if ( t->at<u16>(266) )
      return kill_task(P(t));
    if ( t->at<u16>(290) )
    {
      set_seq(P(mem<u32>((u32)((gc<u8>(0x803B34B0))) + 4 * (5 * t->at<s16>(496) + 3))), P(&t->at<u8>(284)));
      v5 = t->at<s16>(240);
      if ( v5 == -90 )
      {
        t->at<u32>(32) = 3;
      }
      else if ( v5 >= -90 )
      {
        if ( !t->at<u16>(240) )
          t->at<u32>(32) = 0;
      }
      else if ( v5 == -180 )
      {
        t->at<u32>(32) = 8;
      }
      else if ( v5 == -270 )
      {
        t->at<u32>(32) = 13;
      }
    }
  }
  else if ( !v3 )
  {
    t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803B34B0))), t->at<u16>(40)));
    set_seq2(P(mem<u32>((u32)((gc<u8>(0x803B34B0))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
    set_seq(P(mem<u32>((u32)((gc<u8>(0x803B34B0))) + 4 * (5 * t->at<s16>(496) + 3))), P(&t->at<u8>(284)));
    t->at<u16>(240) = P(mem<u32>(t->at<u32>(200)));
    v4 = t->at<s16>(240);
    if ( v4 == -90 )
    {
      t->at<u32>(32) = 3;
    }
    else if ( v4 >= -90 )
    {
      if ( !t->at<u16>(240) )
        t->at<u32>(32) = 0;
    }
    else if ( v4 == -180 )
    {
      t->at<u32>(32) = 8;
    }
    else if ( v4 == -270 )
    {
      t->at<u32>(32) = 13;
    }
    ++t->at<u8>(24);
  }
  if ( t->at<u8>(24) )
  {
    unit_matrix(P(&t->at<u8>(88)));
    v7 = t->at<s16>(272) ^ 0x80000000;
    scale_matrix( (f32)((f32)((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000)) / 100.0f), (f32)((f32)((f64)(s32)(t->at<s16>(274))) / 100.0f), (f32)((f32)((f64)(s32)(t->at<s16>(276))) / 100.0f), P(&t->at<u8>(88)));
    v8 = (t->at<s16>(240) << 16) ^ 0x80000000;
    rot_y_matrix((s32)(((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)) / 360.0), P(&t->at<u8>(88)));
    trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
    scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
    mul_matrix(P(t->at<u32>(184)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
    v6 = set_rgba(mem<u32>((u32)((gc<u8>(0x803B34B0))) + 4 * (5 * t->at<s16>(496) + 1)), t->at<u16>(278));
    { disp_mdl2_custom( P(&t->at<u8>(88)), mem<u16>((u32)((gc<u8>(0x803B34B0))) + 2 * (10 * t->at<s16>(496) + 1)), t->at<u16>(294), v6, 3, 0.0f, 0.0f, 0); return; }
  }
  return;
}

// 801AC6A8 eparts053_move__FP7task_st
void eparts053_move(task_st* t) {
  { mdl_type02_move(P(t), P((gc<u8>(0x803B34B0)))); return; }
}

// 801AC6D0 effect011_move__FP7task_st
void effect011_move(task_st* t) {
    alignas(8) u8 frame_[200] = {};  // original stack layout
    VECTOR3D (&v19)[16] = *reinterpret_cast<VECTOR3D (*)[16]>(frame_ + 8);
    s64& v20 = *reinterpret_cast<s64*>(frame_ + 24);
    s64& v21 = *reinterpret_cast<s64*>(frame_ + 32);
    s64& v22 = *reinterpret_cast<s64*>(frame_ + 40);
    f64& v23 = *reinterpret_cast<f64*>(frame_ + 48);
    s32 result = 0;
    u8* v3 = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    s32 v10 = 0;
    u32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    u32 v15 = 0;
    u32 v16 = 0;
    f64 v17 = 0;
    u8* v18 = nullptr;

  v3 = P(&t->at<u8>(24));
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( *v3 == 1 )
    {
      v4 = at<u32>(v3, 12);
      at<u32>(v3, 12) = P(v4 + 1);
      if ( v4 >= 8 )
      {
        at<u32>(v3, 12) = 0;
        v5 = at<u32>(v3, 8);
        at<u32>(v3, 8) = P(v5 + 1);
        if ( v5 >= 3 )
          ++*v3;
      }
    }
    else if ( !*v3 )
    {
      set_seq(P((gc<u8>(0x803B2D40))), P(v3 + 236));
      make_eparts( 839, 6.0f, 0.0f, 0.0f, 0.0f, nullptr, nullptr, nullptr, P(t));
      at<u32>(v3, 164) = 1;
      at<u32>(v3, 8) = 0;
      at<u32>(v3, 12) = 0;
      ++*v3;
    }
    while ( 1 )
    {
      if ( at<u16>(v3, 242) )
        return kill_task(P(t));
      v6 = at<s16>(v3, 248);
      if ( (v6 & 0x8000u) == 0 )
      {
        if ( v6 == 607 )
        {
          v7 = 0.0f;
          v8 = 0.0f;
          v9 = 0.0f;
          mem<u32>(&v3[4 * at<s16>(v3, 250) + 308]) = -90 * at<s16>(v3, 250);
          make_eparts( at<u16>(v3, 248), v7, v8, v9, at<f32>(v3, 32), P(mem<u32>(reinterpret_cast<u8*>(v3) + 160)), P(mem<u32>(reinterpret_cast<u8*>(v3) + 172)), P(&v3[4 * at<s16>(v3, 250) + 308]), P(t));
        }
        else if ( v6 == 650 )
        {
          unit_matrix(P(v3 + 64));
          v10 = at<s16>(v3, 254);
          v11 = at<s16>(v3, 252) ^ 0x80000000;
          v20 = at<s16>(v3, 250) ^ 0x80000000;
          v21 = (u32)(v11);
          v22 = (u32)(v10 ^ 0x80000000);
          trans_matrix( (f32)((f64)(s32)(((u32)(s64)(v20)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v21)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v22)) ^ 0x80000000)), P(v3 + 64));
          scale_matrix(at<f32>(v3, 32), at<f32>(v3, 32), at<f32>(v3, 32), P(v3 + 64));
          mul_matrix(P(mem<u32>(reinterpret_cast<u8*>(v3) + 160)), P(v3 + 64), P(v3 + 64));
          unit_vector3d(P(v19));
          rot_trans_vect(P(v19), P(v3 + 192), P(v3 + 64));
          v12 = at<s16>(v3, 256);
          v23 = v12 ^ 0x80000000;
          make_eparts( at<u16>(v3, 248), at<f32>(v3, 192), at<f32>(v3, 196), at<f32>(v3, 200), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v23)) ^ 0x80000000)) / 100.0f) * at<f32>(v3, 32)), P(mem<u32>(reinterpret_cast<u8*>(v3) + 160)), P(mem<u32>(reinterpret_cast<u8*>(v3) + 172)), P(mem<u32>(reinterpret_cast<u8*>(v3) + 176)), P(t));
        }
        else
        {
          v13 = at<s16>(v3, 250);
          v14 = at<s16>(v3, 252);
          v20 = (u32)(at<s16>(v3, 256) ^ 0x80000000);
          v16 = at<s16>(v3, 254) ^ 0x80000000;
          v23 = v13 ^ 0x80000000;
          v15 = v14 ^ 0x80000000;
          v17 = at<f32>(v3, 32);
          v18 = P(mem<u32>(reinterpret_cast<u8*>(v3) + 160));
          v22 = (u32)(v15);
          v21 = (u32)(v16);
          make_eparts( v6, (f32)((f32)((f64)(s32)(((u32)(s64)(v23)) ^ 0x80000000)) * (f32)v17), (f32)((f32)((f64)(s32)(((u32)(s64)(v22)) ^ 0x80000000)) * (f32)v17), (f32)((f32)((f64)(s32)(((u32)(s64)(v21)) ^ 0x80000000)) * (f32)v17), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v20)) ^ 0x80000000)) / 100.0f) * (f32)v17), P(v18), P(mem<u32>(reinterpret_cast<u8*>(v3) + 172)), P(mem<u32>(reinterpret_cast<u8*>(v3) + 176)), P(t));
        }
      }
      if ( !at<u16>(v3, 246) )
        break;
      do_seq(P(v3 + 236));
    }
    return do_seq(P(v3 + 236));
  }
  return;
}

// 801ACA00 eparts381_move__FP7task_st
void eparts381_move(task_st* t) {
    f64 v2 = 0;
    s32 v3 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  mem<f32>(a1 + 60) = 1.1f;
  if ( !mem<u8>(a1 + 24) )
  {
    unit_matrix(P(a1 + 136));
    trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(136)));
    v2 = 0.0f;
    t->at<u32>(184) = P(&t->at<u8>(136));
    t->at<f32>(52) = v2;
    t->at<f32>(48) = v2;
    t->at<f32>(44) = v2;
  }
  v3 = t->at<s16>(40);
  if ( v3 == 934 )
    { mdl_type00_move(P(t), P((gc<u8>(0x803B3CE0)))); return; }
  if ( v3 < 934 )
  {
    if ( v3 < 933 )
    {
      if ( v3 < 931 )
        return;
      { mdl_type00_move(P(t), P((gc<u8>(0x803B3CE0)))); return; }
    }
    { mdl_type01_move(P(t), P((gc<u8>(0x803B3CE0)))); return; }
  }
  if ( v3 < 938 )
  {
    if ( v3 < 936 )
      { mdl_type01_move(P(t), P((gc<u8>(0x803B3CE0)))); return; }
    { mdl_type00_move(P(t), P((gc<u8>(0x803B3CE0)))); return; }
  }
  return;
}

// 801ACACC eparts355_move__FP7task_st
void eparts355_move(task_st* t) {
    alignas(8) u8 frame_[80] = {};  // original stack layout
    f32& v32 = *reinterpret_cast<f32*>(frame_ + 8);
    f32& v33 = *reinterpret_cast<f32*>(frame_ + 12);
    f32& v34 = *reinterpret_cast<f32*>(frame_ + 16);
    s32& v36 = *reinterpret_cast<s32*>(frame_ + 28);
    f64& v37 = *reinterpret_cast<f64*>(frame_ + 32);
    f64& v38 = *reinterpret_cast<f64*>(frame_ + 40);
    f64& v39 = *reinterpret_cast<f64*>(frame_ + 48);
    f32* v3 = nullptr;
    f32 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    s32 v13 = 0;
    f64 v15 = 0;
    f64 v16 = 0;
    f64 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;
    f64 v22 = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    f64 v25 = 0;
    f64 v26 = 0;
    f64 v27 = 0;
    f64 v28 = 0;
    u32 v29 = 0;

  v3 = P(t->at<u32>(200));
  v4 = mem<f32>(v3);
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      v23 = t->at<u32>(32);
      t->at<u32>(32) = P(v23 - 1);
      if ( !v23 )
      {
        t->at<u16>(292) = 1;
        t->at<u16>(340) = 1;
        kill_task(P(t));
        goto LABEL_12;
      }
      v24 = t->at<u32>(32);
      if ( v24 <= 10 )
      {
        v25 = 0.25;
        v26 = 100.0;
        v39 = (10 * (10 - v24)) ^ 0x80000000;
        v27 = 1.0;
        t->at<f32>(248) = (f64)(s32)(((u32)(s64)(v39)) ^ 0x80000000);
        t->at<f32>(252) = v27 - v25 * t->at<f32>(248) / v26;
      }
      t->at<f32>(216) = t->at<f32>(216) - t->at<f32>(220);
      t->at<f32>(220) = t->at<f32>(220) + t->at<f32>(244);
      t->at<f32>(224) = t->at<f32>(224) + t->at<f32>(228);
      v22 = t->at<f32>(232);
      t->at<f32>(232) = t->at<f32>(232) + t->at<f32>(236);
    }
    else if ( !t->at<u8>(24) )
    {
      v5 = 1800.0f;
      v6 = -10.0f;
      v7 = 1200.0f;
      v36 = (s32)t->at<f32>(56);
      v8 = 80.0f;
      v9 = 2.0f;
      t->at<u32>(352) = P(v36);
      v10 = 6400.0f;
      v11 = 0.0f;
      t->at<f32>(56) = mem<f32>(v3 + (1));
      v12 = -1400.0f;
      v13 = t->at<u32>(196);
      t->at<u16>(206) = P(v13);
      v15 = 1.0f;
      t->at<u32>(32) = 80;
      v16 = (f32)((f32)v5 * t->at<f32>(56));
      t->at<f32>(216) = v16;
      t->at<f32>(220) = (f32)v6 * t->at<f32>(56);
      t->at<f32>(244) = (f32)((f32)v9 * (f32)ppc_fnmsubs(t->at<f32>(220), (f32)v8, (f32)((f32)v7 * t->at<f32>(56)))) / (f32)v10;
      t->at<f32>(224) = v11;
      v17 = (f32)((f32)v12 * t->at<f32>(56));
      v37 = t->at<u32>(32) ^ 0x80000000;
      t->at<f32>(228) = (f32)v17 / (f32)((f64)(s32)(((u32)(s64)(v37)) ^ 0x80000000));
      v38 = t->at<s16>(206) ^ 0x80000000;
      t->at<f32>(232) = (f64)(s32)(((u32)(s64)(v38)) ^ 0x80000000);
      v39 = (200 / t->at<u32>(32)) ^ 0x80000000;
      t->at<f32>(236) = (f64)(s32)(((u32)(s64)(v39)) ^ 0x80000000);
      t->at<f32>(248) = v11;
      t->at<f32>(252) = v15;
      t->at<u32>(300) = P(mem<u32>(lodword(v4) + 168) + 6216 * t->at<u32>(352));
      t->at<u16>(292) = 0;
      t->at<u32>(288) = -1;
      { u64 id_ = name2id("STUP_05E"); v18 = (u32)(id_ >> 32); v19 = (u32)id_; }
      t->at<u32>(260) = P(v19);
      t->at<u32>(256) = P(v18);
      t->at<u16>(294) = 24;
      sub_80169EA4((s32)(&t->at<u8>(256)), (s32)t);
      t->at<u32>(348) = P(mem<u32>(lodword(v4) + 168) + 3108 * (2 * t->at<u32>(352) + 1));
      t->at<u16>(340) = 0;
      t->at<u32>(336) = -1;
      { u64 id_ = name2id("STUP_05E"); v20 = (u32)(id_ >> 32); v21 = (u32)id_; }
      t->at<u32>(308) = P(v21);
      t->at<u32>(304) = P(v20);
      t->at<u16>(342) = 24;
      sub_80169EA4((s32)(&t->at<u8>(304)), (s32)t);
      ++t->at<u8>(24);
    }
  }
  if ( t->at<u8>(24) )
  {
    unit_matrix(P(&t->at<u8>(88)));
    v39 = (s32)((f32)(65536.0f * t->at<f32>(232)) / 360.0);
    rot_y_matrix((s16)(u16)(s64)(v39), P(&t->at<u8>(88)));
    trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
    set_vector3d(P((u8*)&v32), t->at<f32>(216), t->at<f32>(224), 0.0f);
    rot_trans_vect(P((u8*)&v32), P((u8*)&v32), P(&t->at<u8>(88)));
    v28 = t->at<f32>(252);
    v38 = (s32)t->at<f32>(248);
    v29 = set_rgba(0xFFFFFFFF, (s16)(u16)(s64)(v38));
    disp_sprite3d2(v32, v33, v34, -1000, 0, 41, 0, v28, v28, v29);
    v22 = 100.0f;
    t->at<f32>(264) = v32;
    t->at<f32>(268) = v33 - (f32)v22;
    t->at<f32>(272) = v34;
    t->at<f32>(276) = v32;
    t->at<f32>(280) = (f32)v22 + v33;
    t->at<f32>(284) = v34;
    v37 = (s32)t->at<f32>(248);
    t->at<u16>(296) = P((u16)(s64)(v37));
    t->at<f32>(312) = v32;
    t->at<f32>(316) = v33;
    t->at<f32>(320) = v34 - (f32)v22;
    t->at<f32>(324) = v32;
    t->at<f32>(328) = v33;
    t->at<f32>(332) = (f32)v22 + v34;
    v36 = (s32)t->at<f32>(248);
    t->at<u16>(344) = P(v36);
  }
LABEL_12:
  return;
}

// 801ACF10 eparts086_move__FP7task_st
void eparts086_move(task_st* t) {
    s32 result = 0;
    s32 v5 = 0;
    u32 v6 = 0;
    u32 v7 = 0;
    s32 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    u32* v13 = nullptr;
    f64 v14 = 0;
    f64 v15 = 0;
    u32 v16 = 0;
    f64 v19 = 0;
    f64 v20 = 0;

  v5 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( g_pauseCount )
  {
LABEL_18:
    if ( t->at<u8>(24) )
    {
      v14 = t->at<f32>(56);
      v15 = (f32)(t->at<f32>(220) * t->at<f32>(56));
      v16 = set_rgba(P(mem<u32>(v5 + 4)), t->at<u16>(224));
      v20 = (t->at<s16>(226) << 16) ^ 0x80000000;
      disp_sprite3d2( t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), (s32)(f32)(-1000.0f * (f32)v14), (s32)(((f64)(s32)(((u32)(s64)(v20)) ^ 0x80000000)) / 360.0), 40, 0, v15, v15, v16);
    }
    goto LABEL_20;
  }
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u32>(32) = P(game_rand() % 24 + 10);
      t->at<u16>(224) = P(100 - (game_rand() % 40 + 60));
      v19 = -(game_rand() % 15 + 15) ^ 0x80000000;
      t->at<f32>(216) = (f64)(s32)(((u32)(s64)(v19)) ^ 0x80000000);
      t->at<u16>(226) = P(game_rand() % 360);
      if ( (game_rand() & 1) != 0 )
      {
        v6 = game_rand();
        t->at<u16>(228) = P((v6 & 1 ^ (v6 >> 31)) - (v6 >> 31) + 1);
      }
      else
      {
        v7 = game_rand();
        t->at<u16>(228) = P(-1 - ((v7 & 1 ^ (v7 >> 31)) - (v7 >> 31)));
      }
      t->at<f32>(220) = 0.1f;
      ++t->at<u8>(24);
    }
    goto LABEL_18;
  }
  v8 = t->at<u32>(32);
  if ( v8 )
  {
    v9 = 0.2f;
    t->at<u32>(32) = P(v8 - 1);
    v10 = 1.0f;
    t->at<f32>(48) = ppc_fmadds(t->at<f32>(216), t->at<f32>(56), t->at<f32>(48));
    t->at<f32>(220) = t->at<f32>(220) + (f32)v9;
    if ( t->at<f32>(220) >= v10 )
      t->at<f32>(220) = v10;
LABEL_17:
    result = t->at<s16>(226);
    t->at<u16>(226) = P(result + t->at<u16>(228));
    goto LABEL_18;
  }
  v11 = 0.1;
  v12 = 0.0f;
  t->at<f32>(48) = ppc_fmadds(t->at<f32>(216), t->at<f32>(56), t->at<f32>(48));
  t->at<u16>(224) += 5;
  t->at<f32>(220) = t->at<f32>(220) - v11;
  if ( t->at<f32>(56) <= v12 )
    t->at<f32>(56) = 0.1f;
  if ( t->at<s16>(224) < 100 )
    goto LABEL_17;
  v13 = P(t->at<u32>(196));
  if ( v13 )
    mem<u32>(v13) = 1;
  kill_task(P(t));
LABEL_20:
  return;
}

// 801AD244 eparts085_move__FP7task_st
void eparts085_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    u32* v4 = nullptr;
    u32 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;

  v3 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( g_pauseCount )
  {
LABEL_12:
    if ( t->at<u8>(24) )
    {
      unit_matrix(P(&t->at<u8>(88)));
      scale_matrix( (f32)(t->at<f32>(224) * t->at<f32>(56)), (f32)(t->at<f32>(220) * t->at<f32>(56)), (f32)(t->at<f32>(224) * t->at<f32>(56)), P(&t->at<u8>(88)));
      trans_matrix2(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
      v5 = set_rgba(P(mem<u32>(v3 + 4)), t->at<u16>(228));
      { disp_mdl2_custom(P(&t->at<u8>(88)), 24, 0, v5, 3, 0.0f, 0.0f, 0); return; }
    }
    return;
  }
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u32>(32) = P(game_rand() % 20 + 10);
      t->at<u16>(228) = P(100 - (game_rand() % 40 + 60));
      v6 = -(game_rand() % 20 + 20) ^ 0x80000000;
      t->at<f32>(216) = (f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000);
      v7 = (game_rand() % 30 + 70) ^ 0x80000000;
      t->at<f32>(224) = (f32)((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000)) / 100.0f;
      v8 = (game_rand() % 30 + 70) ^ 0x80000000;
      t->at<f32>(220) = (f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)) / 100.0f;
      ++t->at<u8>(24);
    }
    goto LABEL_12;
  }
  t->at<f32>(48) = ppc_fmadds(t->at<f32>(216), t->at<f32>(56), t->at<f32>(48));
  result = t->at<u32>(32);
  if ( result )
  {
    t->at<u32>(32) = P(result - 1);
  }
  else
  {
    result = t->at<s16>(228);
    t->at<u16>(228) = P(result + 5);
  }
  if ( t->at<s16>(228) < 100 )
    goto LABEL_12;
  v4 = P(t->at<u32>(196));
  if ( v4 )
    mem<u32>(v4) = 1;
  return kill_task(P(t));
}

// 801AD4E8 eparts060_move__FP7task_st
void eparts060_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    u32* v7 = nullptr;
    u32 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;

  v3 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( g_pauseCount )
  {
LABEL_19:
    if ( t->at<u8>(24) )
    {
      unit_matrix(P(&t->at<u8>(88)));
      v9 = ((t->at<s16>(304) + t->at<s16>(248)) << 16) ^ 0x80000000;
      rot_y_matrix((s32)(((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)) / 360.0), P(&t->at<u8>(88)));
      v10 = t->at<s16>(296) ^ 0x80000000;
      scale_matrix( (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)) * t->at<f32>(56)) / 100.0f), (f32)((f32)((f32)((f64)(s32)(t->at<s16>(298))) * t->at<f32>(56)) / 100.0f), (f32)((f32)((f32)((f64)(s32)(t->at<s16>(300))) * t->at<f32>(56)) / 100.0f), P(&t->at<u8>(88)));
      trans_matrix2(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
      v8 = set_rgba(P(t->at<u32>(332)), t->at<u16>(302));
      { disp_mdl2_custom( P(&t->at<u8>(88)), mem<u16>(gc<u8>(0x803B3CE0) + 1 * (20 * t->at<s16>(496) + 2)), t->at<u16>(270), v8, 3, t->at<f32>(232), 0.0f, 0); return; }
    }
    return;
  }
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((gc<u8>(0x803B3CE0))), t->at<u16>(40)));
      set_seq(P(mem<u32>(gc<u8>(0x803B3CE0) + 1 * (20 * t->at<s16>(496) + 8))), P(&t->at<u8>(260)));
      set_seq2(P(mem<u32>(gc<u8>(0x803B3CE0) + 1 * (20 * t->at<s16>(496) + 12))), P(&t->at<u8>(284)));
      v4 = 0.0f;
      t->at<u32>(332) = P(mem<u32>(v3));
      v5 = 0.014285714f;
      t->at<u16>(248) = P(mem<u16>(v3 + 8));
      t->at<f32>(232) = v4;
      t->at<f32>(336) = v5;
      ++t->at<u8>(24);
    }
    goto LABEL_19;
  }
  do_seq(P(&t->at<u8>(260)));
  do_seq2(P(&t->at<u8>(284)));
  v6 = t->at<f32>(232);
  if ( v6 > 0.2f )
  {
    if ( v6 > 0.3f )
    {
      if ( v6 < 0.5f )
        t->at<f32>(336) = t->at<f32>(336) + -0.00016666666f;
    }
    else
    {
      t->at<f32>(336) = 0.008333334f;
    }
  }
  else
  {
    t->at<f32>(336) = 0.016666668f;
  }
  if ( 0.5f != t->at<f32>(232) )
    t->at<f32>(232) = t->at<f32>(232) + t->at<f32>(336);
  if ( t->at<f32>(232) > (f64)0.5f )
    t->at<f32>(232) = 0.5f;
  if ( !t->at<u16>(290) )
    goto LABEL_19;
  v7 = P(t->at<u32>(196));
  if ( v7 )
    mem<u32>(v7) = 1;
  return kill_task(P(t));
}

// 801AD7D0 effect012_move__FP7task_st
void effect012_move(task_st* t) {
    alignas(8) u8 frame_[200] = {};  // original stack layout
    VECTOR3D (&v44)[16] = *reinterpret_cast<VECTOR3D (*)[16]>(frame_ + 8);
    s64& v45 = *reinterpret_cast<s64*>(frame_ + 24);
    s64& v46 = *reinterpret_cast<s64*>(frame_ + 32);
    s64& v47 = *reinterpret_cast<s64*>(frame_ + 40);
    s64& v48 = *reinterpret_cast<s64*>(frame_ + 48);
    s32 result = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    u32* v6 = nullptr;
    s32 v7 = 0;
    u32 v8 = 0;
    s16 v9 = 0;
    f64 v10 = 0;
    s32 v11 = 0;
    u32 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    s32 v16 = 0;
    u32 v17 = 0;
    f64 v18 = 0;
    f64 v19 = 0;
    f64 v20 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    u32 v24 = 0;
    s8 v25 = 0;
    u32 v26 = 0;
    s32 v27 = 0;
    s32 v28 = 0;
    u32 v29 = 0;
    f64 v30 = 0;
    f64 v31 = 0;
    f64 v32 = 0;
    s32 v33 = 0;
    s32 v34 = 0;
    f64 v35 = 0;
    s32 v36 = 0;
    s32 v37 = 0;
    f64 v38 = 0;
    f64 v39 = 0;
    f64 v40 = 0;
    f64 v41 = 0;
    s32 v42 = 0;

  v4 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      v5 = t->at<s16>(40);
      if ( v5 == 14 )
      {
        set_seq3(P((gc<u8>(0x803B3770))), P(&t->at<u8>(260)));
        t->at<f32>(56) = t->at<f32>(56) * 1.2f;
      }
      else if ( v5 >= 14 )
      {
        if ( v5 < 16 )
          set_seq3(P((gc<u8>(0x803B3870))), P(&t->at<u8>(260)));
      }
      else if ( v5 == 12 )
      {
        set_seq3(P((gc<u8>(0x803B3550))), P(&t->at<u8>(260)));
        t->at<f32>(56) = t->at<f32>(56) * 0.8f;
      }
      else if ( v5 >= 12 )
      {
        if ( (t->at<u16>(42) & 0x40) != 0 )
          set_seq3(P((gc<u8>(0x803B36D0))), P(&t->at<u8>(260)));
        else
          set_seq3(P((gc<u8>(0x803B3600))), P(&t->at<u8>(260)));
      }
      if ( (t->at<u16>(42) & 0x40) != 0 )
      {
        rot_trans_vect(P(&t->at<u8>(44)), P(&t->at<u8>(44)), P(&t->at<u8>(136)));
      }
      else
      {
        if ( v4 )
          t->at<f32>(56) = t->at<f32>(56) * mem<f32>(gc<u8>(0x8037C4D4) + 4 * (7 * (s16)get_efc_setpos_no(mem<u16>(v4 + 184)) + 6));
        Se_On(0, 49, 0);
      }
      unit_matrix(P(&t->at<u8>(136)));
      t->at<u16>(242) = P(game_rand() % 360);
      t->at<u32>(332) = 0;
      t->at<u32>(336) = P(game_rand() & 1);
      t->at<u32>(32) = 4;
      t->at<u32>(36) = 2;
      t->at<u8>(25) = 0;
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        switch ( result )
        {
          case 622:
            unit_matrix(P(&t->at<u8>(88)));
            if ( (t->at<u16>(42) & 0x40) != 0 )
              trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
            else
              trans_matrix(t->at<f32>(44), -10.0f, t->at<f32>(52), P(&t->at<u8>(88)));
            v7 = t->at<s16>(276);
            v8 = t->at<s16>(274) ^ 0x80000000;
            v45 = t->at<s16>(272) ^ 0x80000000;
            v9 = t->at<u16>(270);
            v46 = (u32)(v8);
            v10 = t->at<f32>(56);
            v47 = (u32)(v7 ^ 0x80000000);
            make_eparts( v9, (f32)((f64)(s32)(((u32)(s64)(v45)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v46)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v47)) ^ 0x80000000)), v10, P(&t->at<u8>(88)), nullptr, nullptr, P(t));
            break;
          case 635:
            t->at<u32>(332) ^= 1u;
            break;
          case 610:
            if ( t->at<u32>(336) )
            {
              t->at<u32>(336) = 0;
              v16 = t->at<s16>(276);
              v17 = t->at<s16>(274) ^ 0x80000000;
              v47 = t->at<s16>(272) ^ 0x80000000;
              v18 = t->at<f32>(44);
              v19 = t->at<f32>(48);
              v46 = (u32)(v17);
              v20 = t->at<f32>(52);
              v17 = set_loword(v17, t->at<u16>(270));
              v45 = (u32)(v16 ^ 0x80000000);
              make_eparts( v17, (f32)((f32)v18 + (f32)((f64)(s32)(((u32)(s64)(v47)) ^ 0x80000000))), (f32)((f32)v19 + (f32)((f64)(s32)(((u32)(s64)(v46)) ^ 0x80000000))), (f32)((f32)v20 + (f32)((f64)(s32)(((u32)(s64)(v45)) ^ 0x80000000))), t->at<f32>(56), nullptr, nullptr, P((gc<u8>(0x803B3DA0))), P(t));
            }
            else
            {
              t->at<u32>(336) = 1;
              v11 = t->at<s16>(276);
              v12 = t->at<s16>(274) ^ 0x80000000;
              v47 = t->at<s16>(272) ^ 0x80000000;
              v13 = t->at<f32>(44);
              v14 = t->at<f32>(48);
              v46 = (u32)(v12);
              v15 = t->at<f32>(52);
              v12 = set_loword(v12, t->at<u16>(270));
              v45 = (u32)(v11 ^ 0x80000000);
              make_eparts( v12, (f32)((f32)v13 + (f32)((f64)(s32)(((u32)(s64)(v47)) ^ 0x80000000))), (f32)((f32)v14 + (f32)((f64)(s32)(((u32)(s64)(v46)) ^ 0x80000000))), (f32)((f32)v15 + (f32)((f64)(s32)(((u32)(s64)(v45)) ^ 0x80000000))), t->at<f32>(56), nullptr, nullptr, P((gc<u8>(0x803B3D94))), P(t));
            }
            break;
          case 905:
            v22 = 0;
            t->at<u32>(332) = P(t->at<u32>(200));
            v23 = 0;
            t->at<f32>(336) = t->at<f32>(56);
            do
            {
              v24 = t->at<s16>(274) ^ 0x80000000;
              v25 = t->at<u8>(25);
              v26 = t->at<s16>(276) ^ 0x80000000;
              v47 = t->at<s16>(272) ^ 0x80000000;
              v27 = v25;
              v28 = t->at<s16>(278);
              v29 = v27 ^ 0x80000000;
              v30 = t->at<f32>(44);
              v46 = (u32)(v24);
              v31 = t->at<f32>(48);
              v32 = t->at<f32>(52);
              v45 = (u32)(v26);
              v27 = set_loword(v27, t->at<u16>(270));
              v48 = (u32)(v29);
              make_eparts( v27, (f32)((f32)v30 + (f32)((f64)(s32)(((u32)(s64)(v47)) ^ 0x80000000))), (f32)((f32)v31 + (f32)((f64)(s32)(((u32)(s64)(v46)) ^ 0x80000000))), (f32)((f32)v32 + (f32)((f64)(s32)(((u32)(s64)(v45)) ^ 0x80000000))), (f32)((f64)(s32)(((u32)(s64)(v48)) ^ 0x80000000)), nullptr, P((s32*)(v28 + v23)), P(&t->at<u8>(332)), P(t));
              result = t->at<u8>(25);
              ++v22;
              v23 += 180;
              t->at<u8>(25) = P(result + 1);
            }
            while ( v22 < 2 );
            break;
          case 839:
            v33 = t->at<s16>(274);
            v34 = t->at<s16>(276);
            v48 = t->at<s16>(272) ^ 0x80000000;
            v35 = t->at<f32>(56);
            v47 = v33 ^ 0x80000000;
            v46 = (u32)(v34 ^ 0x80000000);
            make_eparts( 839, (f32)((f64)(s32)(((u32)(s64)(v48)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v47)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v46)) ^ 0x80000000)), v35, nullptr, nullptr, nullptr, P(t));
            break;
          default:
            v36 = t->at<s16>(276);
            v37 = t->at<s16>(274);
            v48 = t->at<s16>(272) ^ 0x80000000;
            v38 = t->at<f32>(44);
            v47 = v37 ^ 0x80000000;
            v39 = t->at<f32>(48);
            v40 = t->at<f32>(52);
            v46 = (u32)(v36 ^ 0x80000000);
            make_eparts( result, (f32)((f32)v38 + (f32)((f64)(s32)(((u32)(s64)(v48)) ^ 0x80000000))), (f32)((f32)v39 + (f32)((f64)(s32)(((u32)(s64)(v47)) ^ 0x80000000))), (f32)((f32)v40 + (f32)((f64)(s32)(((u32)(s64)(v46)) ^ 0x80000000))), t->at<f32>(56), nullptr, nullptr, P((gc<u8>(0x803B3D94))), P(t));
            break;
        }
        t->at<u16>(270) = -1;
      }
      if ( t->at<u32>(332) )
      {
        t->at<u16>(242) += game_rand() % 90;
        rot_y_matrix(t->at<u16>(242), P(&t->at<u8>(136)));
        v48 = (u32)((game_rand() % 120 + 330) ^ 0x80000000);
        v41 = (f32)((f64)(s32)(((u32)(s64)(v48)) ^ 0x80000000));
        v47 = rnd(250) ^ 0x80000000;
        set_vector3d( P(v44), 0.0f, (f32)(-500.0f + (f32)((f64)(s32)(((u32)(s64)(v47)) ^ 0x80000000))), v41);
        rot_trans_vect(P(v44), P(&t->at<u8>(216)), P(&t->at<u8>(136)));
        v42 = t->at<u32>(32);
        t->at<u32>(32) = P(v42 - 1);
        if ( !v42 )
        {
          t->at<u32>(32) = 4;
          make_eparts( 635, (f32)(t->at<f32>(44) + t->at<f32>(216)), (f32)(t->at<f32>(48) + t->at<f32>(220)), (f32)(t->at<f32>(52) + t->at<f32>(224)), t->at<f32>(56), nullptr, nullptr, P((gc<u8>(0x803B3D94))), P(t));
        }
        result = t->at<u32>(36);
        t->at<u32>(36) = P(result - 1);
        if ( !result )
        {
          t->at<u32>(36) = 2;
          make_eparts( 636, (f32)(t->at<f32>(44) + t->at<f32>(216)), (f32)(t->at<f32>(48) + t->at<f32>(220)), (f32)(t->at<f32>(52) + t->at<f32>(224)), t->at<f32>(56), nullptr, nullptr, P((gc<u8>(0x803B3D94))), P(t));
        }
      }
      if ( !t->at<u16>(264) )
        goto LABEL_51;
    }
    v6 = P(t->at<u32>(196));
    if ( v6 )
      mem<u32>(v6) = 1;
    kill_task(P(t));
  }
LABEL_51:
  return;
}

// 801ADF7C eparts354_move__FP7task_st
void eparts354_move(task_st* t) {
    s32 result = 0;
    f32* v3 = nullptr;
    u32* v4 = nullptr;
    u32 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;

  v3 = P(&t->at<u8>(332));
  result = (s32)&g_frameCount;
  if ( g_pauseCount )
    goto LABEL_10;
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803B4D80))), t->at<u16>(40)));
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x803B4D80))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x803B4D80))) + 4 * (5 * t->at<s16>(496) + 3))), P(&t->at<u8>(284)));
      mem<f32>(v3) = 0.0f;
      ++t->at<u8>(24);
    }
    goto LABEL_10;
  }
  do_seq2(P(&t->at<u8>(260)));
  do_seq2(P(&t->at<u8>(284)));
  if ( !t->at<u16>(266) )
  {
    mem<f32>(v3) = mem<f32>(v3) + 0.035f;
LABEL_10:
    if ( t->at<u8>(24) )
    {
      unit_matrix(P(&t->at<u8>(88)));
      v6 = t->at<s16>(272) ^ 0x80000000;
      scale_matrix( (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) * t->at<f32>(60)) / 100.0f), (f32)((f32)((f32)((f64)(s32)(t->at<s16>(274))) * t->at<f32>(60)) / 100.0f), (f32)((f32)((f32)((f64)(s32)(t->at<s16>(276))) * t->at<f32>(60)) / 100.0f), P(&t->at<u8>(88)));
      v7 = t->at<s16>(296) ^ 0x80000000;
      rot_x_matrix( (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000)) / 10.0f)) / 360.0), P(&t->at<u8>(88)));
      v8 = t->at<s16>(298) ^ 0x80000000;
      rot_y_matrix( (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)) / 10.0f)) / 360.0), P(&t->at<u8>(88)));
      v9 = t->at<s16>(300) ^ 0x80000000;
      rot_z_matrix( (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)) / 10.0f)) / 360.0), P(&t->at<u8>(88)));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
      scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
      mul_matrix(P(t->at<u32>(184)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
      v5 = set_rgba(mem<u32>((u32)((gc<u8>(0x803B4D80))) + 4 * (5 * t->at<s16>(496) + 1)), t->at<u16>(278));
      { disp_mdl2_custom( P(&t->at<u8>(88)), mem<u16>((u32)((gc<u8>(0x803B4D80))) + 2 * (10 * t->at<s16>(496) + 1)), 0, v5, 3, 0.0f, mem<f32>(v3), 0); return; }
    }
    return;
  }
  v4 = P(t->at<u32>(196));
  if ( v4 )
    mem<u32>(v4) = 0;
  return kill_task(P(t));
}

// 801AE29C eparts353_move__FP7task_st
void eparts353_move(task_st* t) {
  if ( !t->at<u8>(24) )
  {
    t->at<f32>(488) = 1.0f;
    t->at<u32>(484) = 20;
    t->at<u32>(480) = -1;
    t->at<u32>(476) = 255;
    t->at<u32>(472) = 255;
    t->at<u32>(468) = 255;
  }
  { sp3d_type01_move(P(t), P((gc<u8>(0x803B4D80)))); return; }
}

// 801AE2F8 eparts340_move__FP7task_st
void eparts340_move(task_st* t) {
    alignas(8) u8 frame_[200] = {};  // original stack layout
    VECTOR3D (&v11)[16] = *reinterpret_cast<VECTOR3D (*)[16]>(frame_ + 8);
    f64& v12 = *reinterpret_cast<f64*>(frame_ + 24);
    s64& v13 = *reinterpret_cast<s64*>(frame_ + 32);
    s64& v14 = *reinterpret_cast<s64*>(frame_ + 40);
    f64& v15 = *reinterpret_cast<f64*>(frame_ + 48);
    s32& v17 = *reinterpret_cast<s32*>(frame_ + 60);
    f64& v18 = *reinterpret_cast<f64*>(frame_ + 64);
    s32& v20 = *reinterpret_cast<s32*>(frame_ + 76);
    f64& v21 = *reinterpret_cast<f64*>(frame_ + 80);
    s32& v23 = *reinterpret_cast<s32*>(frame_ + 92);
    s32 result = 0;
    u32* v3 = nullptr;
    s32 v4 = 0;
    u32 v5 = 0;
    f64 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    u32 v10 = 0;

  result = (s32)&g_frameCount;
  if ( g_pauseCount )
    goto LABEL_9;
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((gc<u8>(0x803B4D80))), t->at<u16>(40)));
      set_seq2(P(mem<u32>(gc<u8>(0x803B4D80) + 1 * (20 * t->at<s16>(496) + 8))), P(&t->at<u8>(260)));
      set_seq2(P(mem<u32>(gc<u8>(0x803B4D80) + 1 * (20 * t->at<s16>(496) + 12))), P(&t->at<u8>(284)));
      ++t->at<u8>(24);
    }
    goto LABEL_9;
  }
  do_seq2(P(&t->at<u8>(260)));
  do_seq2(P(&t->at<u8>(284)));
  if ( !t->at<u16>(266) )
  {
LABEL_9:
    if ( t->at<u8>(24) )
    {
      set_vector3d(P(v11), t->at<f32>(44), t->at<f32>(48), t->at<f32>(52));
      rot_trans_vect(P(v11), P(&t->at<u8>(216)), P(t->at<u32>(184)));
      unit_matrix(P(&t->at<u8>(88)));
      v4 = t->at<s16>(276);
      v5 = t->at<s16>(274) ^ 0x80000000;
      v12 = t->at<s16>(272) ^ 0x80000000;
      v6 = t->at<f32>(60);
      v13 = (u32)(v5);
      v14 = (u32)(v4 ^ 0x80000000);
      scale_matrix( (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v12)) ^ 0x80000000)) * (f32)v6) / 100.0f), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v13)) ^ 0x80000000)) * (f32)v6) / 100.0f), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v14)) ^ 0x80000000)) * (f32)v6) / 100.0f), P(&t->at<u8>(88)));
      v7 = t->at<s16>(296);
      v15 = v7 ^ 0x80000000;
      v17 = (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v15)) ^ 0x80000000)) / 10.0f)) / 360.0);
      rot_x_matrix(v17, P(&t->at<u8>(88)));
      v8 = t->at<s16>(298);
      v18 = v8 ^ 0x80000000;
      v20 = (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v18)) ^ 0x80000000)) / 10.0f)) / 360.0);
      rot_y_matrix(v20, P(&t->at<u8>(88)));
      v9 = t->at<s16>(300);
      v21 = v9 ^ 0x80000000;
      v23 = (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v21)) ^ 0x80000000)) / 10.0f)) / 360.0);
      rot_z_matrix(v23, P(&t->at<u8>(88)));
      rot_y_matrix(8556, P(&t->at<u8>(88)));
      scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
      trans_matrix(t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), P(&t->at<u8>(88)));
      v10 = set_rgba(P(mem<u32>(gc<u8>(0x803B4D80) + 1 * (20 * t->at<s16>(496) + 4))), t->at<u16>(278));
      { disp_mdl2_custom2( P(&t->at<u8>(88)), mem<u16>(gc<u8>(0x803B4D80) + 1 * (20 * t->at<s16>(496) + 2)), 0, v10, 3, 0.0f, 0.0f, 0); return; }
    }
    return;
  }
  v3 = P(t->at<u32>(196));
  if ( v3 )
    mem<u32>(v3) = 0;
  return kill_task(P(t));
}

// 801AE614 eparts338_move__FP7task_st
void eparts338_move(task_st* t) {
    s32 v1 = 0;

  v1 = t->at<s16>(40);
  if ( v1 >= 896 )
  {
    if ( v1 < 903 )
    {
      t->at<u16>(42) |= 1u;
      { mdl_type01_move(P(t), P((gc<u8>(0x803B4D80)))); return; }
    }
  }
  else if ( v1 < 890 && v1 >= 888 )
  {
    { mdl_type03_move(P(t), P((gc<u8>(0x803B4D80)))); return; }
  }
  return;
}

// 801AE684 effect016_move__FP7task_st
void effect016_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    u32* v4 = nullptr;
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
      v3 = t->at<s16>(40);
      if ( v3 == 17 )
      {
        set_seq3(P((gc<u8>(0x803B3EF0))), P(&t->at<u8>(260)));
      }
      else if ( v3 == 16 )
      {
        set_seq3(P((gc<u8>(0x803B3DB0))), P(&t->at<u8>(260)));
      }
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
        if ( result == 903 )
        {
          v9 = t->at<s16>(278) ^ 0x80000000;
          v5 = t->at<s16>(272) ^ 0x80000000;
          v7 = t->at<s16>(274) ^ 0x80000000;
          make_eparts( 903, (f32)(t->at<f32>(44) + (f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000))), (f32)(t->at<f32>(48) + (f32)((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000))), (f32)(t->at<f32>(52) + (f32)((f64)(s32)(t->at<s16>(276)))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), nullptr, nullptr, nullptr, P(t));
        }
        else
        {
          v6 = t->at<s16>(278) ^ 0x80000000;
          v10 = t->at<s16>(272) ^ 0x80000000;
          if ( t->at<u16>(282) )
          {
            make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(274))), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, nullptr, P(t));
          }
          else
          {
            v8 = t->at<s16>(274) ^ 0x80000000;
            make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(88)), nullptr, nullptr, P(t));
          }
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

// 801AE964 eparts087_move__FP7task_st
void eparts087_move(task_st* t) {
    s32 result = 0;
    s32 v4 = 0;
    u32* v5 = nullptr;
    f64 v6 = 0;
    u32 v7 = 0;

  v4 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( g_pauseCount )
  {
LABEL_11:
    if ( t->at<u8>(24) && (t->at<u32>(32) & 1) == 0 )
    {
      unit_matrix(P(&t->at<u8>(88)));
      mul_matrix(P(mem<u32>(v4 + 12)), P((u8*)(mem<u32>(v4 + 48) + 4440)), P(&t->at<u8>(88)));
      rot_trans_vect(P((gc<u8>(0x803B5168) + 1 * (12 * t->at<u32>(36)))), P(&t->at<u8>(216)), P(&t->at<u8>(88)));
      t->at<u32>(36) = P(rol32( ((t->at<u32>(36) + 1) << 30) - ((u32)(t->at<u32>(36) + 1) >> 31), 2) + ((u32)(t->at<u32>(36) + 1) >> 31));
      v6 = t->at<f32>(56);
      v7 = set_rgba(mem<u32>((u32)((gc<u8>(0x803B5118))) + 4 * (5 * t->at<s16>(496) + 1)), t->at<u16>(272));
      disp_sprite3d2( t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), 0, 0, mem<u16>((u32)((gc<u8>(0x803B5118))) + 2 * (10 * t->at<s16>(496) + 1)), t->at<u16>(270), v6, v6, v7);
    }
    goto LABEL_14;
  }
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803B5118))), t->at<u16>(40)));
      set_seq(P(mem<u32>((u32)((gc<u8>(0x803B5118))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
      t->at<u32>(32) = 236;
      t->at<u32>(36) = 0;
      ++t->at<u8>(24);
    }
    goto LABEL_11;
  }
  if ( (mem<s32>(gc<u8>(0x804A2064) + 4 * (0)) & 1) == 0 )
    do_seq(P(&t->at<u8>(260)));
  result = t->at<u32>(32);
  t->at<u32>(32) = P(result - 1);
  if ( result != 1 )
    goto LABEL_11;
  v5 = P(t->at<u32>(196));
  if ( v5 )
    mem<u32>(v5) = 1;
  kill_task(P(t));
LABEL_14:
  return;
}

// 801AEB4C eparts033_move__FP7task_st
void eparts033_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    u32* v5 = nullptr;
    s32 v6 = 0;
    u32* v7 = nullptr;
    u32 v8 = 0;
    u32 v9 = 0;
    f64 v10 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    v3 = (s8)t->at<u8>(24);
    if ( v3 == 1 )
    {
      v4 = t->at<u32>(32);
      t->at<u32>(32) = P(v4 - 1);
      if ( v4 )
      {
        do_seq(P(&t->at<u8>(260)));
        if ( t->at<u16>(266) )
        {
          t->at<u32>(36) = P(game_rand() % 5);
          ++t->at<u8>(24);
        }
        goto LABEL_21;
      }
      v5 = P(t->at<u32>(196));
      if ( v5 )
        mem<u32>(v5) = 1;
      return kill_task(P(t));
    }
    if ( v3 < 1 )
    {
      if ( v3 >= 0 )
      {
        t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803B5118))), t->at<u16>(40)));
        set_seq(P(mem<u32>((u32)((gc<u8>(0x803B5118))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
        t->at<u32>(32) = 120;
        ++t->at<u8>(24);
      }
      goto LABEL_21;
    }
    if ( v3 < 3 )
    {
      v6 = t->at<u32>(32);
      t->at<u32>(32) = P(v6 - 1);
      if ( v6 )
      {
        result = t->at<u32>(36);
        t->at<u32>(36) = P(result - 1);
        if ( !result )
        {
          set_seq(P(mem<u32>((u32)((gc<u8>(0x803B5118))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
          --t->at<u8>(24);
        }
        goto LABEL_21;
      }
      v7 = P(t->at<u32>(196));
      if ( v7 )
        mem<u32>(v7) = 1;
      return kill_task(P(t));
    }
  }
LABEL_21:
  if ( t->at<u8>(24) )
  {
    unit_matrix(P(&t->at<u8>(88)));
    v10 = t->at<s16>(272) ^ 0x80000000;
    scale_matrix( (f32)((f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)) / 100.0f), (f32)((f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)) / 100.0f), (f32)((f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)) / 100.0f), P(&t->at<u8>(88)));
    trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
    scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
    mul_matrix(P(t->at<u32>(184)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
    if ( t->at<u16>(276) )
    {
      v9 = set_rgba(mem<u32>((u32)((gc<u8>(0x803B5118))) + 4 * (5 * t->at<s16>(496) + 1)), t->at<u16>(274));
      { disp_mdl2_custom( P(&t->at<u8>(88)), 27, t->at<u16>(270), v9, 3, 0.0f, 0.0f, 0); return; }
    }
    else
    {
      v8 = set_rgba(mem<u32>((u32)((gc<u8>(0x803B5118))) + 4 * (5 * t->at<s16>(496) + 1)), t->at<u16>(274));
      { disp_mdl2_custom( P(&t->at<u8>(88)), mem<u16>((u32)((gc<u8>(0x803B5118))) + 2 * (10 * t->at<s16>(496) + 1)), t->at<u16>(270), v8, 3, 0.0f, 0.0f, 0); return; }
    }
  }
  return;
}

// 801AEE24 eparts028_move__FP7task_st
void eparts028_move(task_st* t) {
    s32 v4 = 0;
    s32 v6 = 0;
    f64 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    u32 v12 = 0;
    u32 v13 = 0;
    u32 v14 = 0;
    f64 v18 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  if ( !g_pauseCount )
  {
    v4 = (s8)mem<u8>(a1 + 24);
    if ( v4 == 2 )
    {
      v9 = mem<u32>(a1 + 32);
      t->at<u32>(32) = P(v9 - 1);
      if ( !v9 )
      {
        t->at<u32>(332) = 1;
        --t->at<u8>(24);
      }
      do_seq2(P(&t->at<u8>(260)));
      if ( !t->at<u16>(266) )
        goto LABEL_31;
    }
    else if ( v4 >= 2 )
    {
      if ( v4 >= 4 )
        goto LABEL_31;
      v10 = mem<u32>(a1 + 32);
      t->at<u32>(32) = P(v10 - 1);
      if ( !v10 )
      {
        t->at<u32>(332) = 1;
        t->at<u8>(24) -= 2;
      }
      do_seq2(P(&t->at<u8>(260)));
      if ( !t->at<u16>(266) )
        goto LABEL_31;
    }
    else
    {
      if ( !mem<u8>(a1 + 24) )
      {
        mem<u16>(a1 + 496) = P(get_set_no(P((u8*)(gc<u8>(0x803B5118))), mem<u16>(a1 + 40)));
        set_seq2(P(mem<u32>((u32)((gc<u8>(0x803B5118))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
        v6 = 0;
        v7 = 4.0f;
        while ( 1 )
        {
          v18 = v6 ^ 0x80000000;
          if ( (f32)((f64)(s32)(((u32)(s64)(v18)) ^ 0x80000000)) >= (f64)(f32)((f32)v7 * t->at<f32>(44)) )
            break;
          do_seq2(P(&t->at<u8>(260)));
          ++v6;
        }
        t->at<u32>(36) = 0;
        t->at<u32>(332) = 1;
        ++t->at<u8>(24);
        goto LABEL_31;
      }
      if ( v4 < 0 )
        goto LABEL_31;
      mem<u32>(a1 + 332) = 1;
      v8 = mem<u32>(mem<u32>(a1 + 196));
      if ( v8 == 2 )
      {
        kill_task(P(a1));
        goto LABEL_41;
      }
      if ( v8 == 3 )
      {
        mem<u32>(a1 + 332) = 3;
        mem<u32>(a1 + 32) = 21;
        ++mem<u8>(a1 + 24);
      }
      else if ( v8 )
      {
        if ( v8 == 4 )
        {
          mem<u32>(a1 + 332) = 4;
          mem<u32>(a1 + 32) = 136;
          mem<u8>(a1 + 24) += 2;
        }
      }
      else
      {
        mem<u32>(a1 + 332) = 0;
      }
      do_seq2(P(a1 + 260));
      if ( !t->at<u16>(266) )
        goto LABEL_31;
    }
    set_seq2(P(mem<u32>((u32)((gc<u8>(0x803B5118))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
LABEL_31:
    a1 = P(t->at<u32>(36));
    t->at<u32>(36) = P(((u8)a1 + 1) & 1);
  }
  if ( t->at<u8>(24) )
  {
    v11 = t->at<u32>(332);
    if ( v11 == 3 )
    {
      v13 = set_rgba(mem<u32>((u32)((gc<u8>(0x803B5118))) + 4 * (5 * t->at<s16>(496) + 1)), 0);
      disp_mdl2( P(t->at<u32>(184)), mem<u64>(gc<u8>(0x80376280) + 4 * (6 * mem<s16>((u32)((gc<u8>(0x803B5118))) + 2 * (10 * t->at<s16>(496) + 1)))), v13, 3, 20, 2, 0.0f, 0.0f, (t->at<u32>(32) & 1) + 1);
    }
    else if ( v11 >= 3 )
    {
      if ( v11 < 5 )
      {
        v14 = set_rgba(0xFFFFFFFF, 0);
        disp_mdl2( P(t->at<u32>(184)), mem<u64>(gc<u8>(0x80376568)), v14, 3, 20, 2, 0.0f, 0.0f, P(t->at<u32>(36)));
      }
    }
    else if ( v11 == 1 )
    {
      v12 = set_rgba(mem<u32>((u32)((gc<u8>(0x803B5118))) + 4 * (5 * t->at<s16>(496) + 1)), t->at<u16>(272));
      disp_mdl2( P(t->at<u32>(184)), mem<u64>(gc<u8>(0x80376280) + 4 * (6 * mem<s16>((u32)((gc<u8>(0x803B5118))) + 2 * (10 * t->at<s16>(496) + 1)))), v12, 3, 20, 2, 0.0f, 0.0f, 0);
    }
  }
LABEL_41:
  return;
}

// 801AF250 eparts014_move__FP7task_st
void eparts014_move(task_st* t) {
    s32 result = 0;
    u32* v4 = nullptr;
    f64 v5 = 0;
    u32 v6 = 0;

  result = (s32)&g_frameCount;
  if ( g_pauseCount )
  {
LABEL_11:
    if ( t->at<u8>(24) && (t->at<u32>(32) & 1) != 0 )
    {
      v5 = t->at<f32>(56);
      v6 = set_rgba(mem<u32>((u32)((gc<u8>(0x803B5118))) + 4 * (5 * t->at<s16>(496) + 1)), t->at<u16>(272));
      disp_sprite3d2( t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 0, 0, mem<u16>((u32)((gc<u8>(0x803B5118))) + 2 * (10 * t->at<s16>(496) + 1)), t->at<u16>(270), v5, v5, v6);
    }
    goto LABEL_14;
  }
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803B5118))), t->at<u16>(40)));
      set_seq(P(mem<u32>((u32)((gc<u8>(0x803B5118))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
      t->at<u32>(32) = 0;
      ++t->at<u8>(24);
    }
    goto LABEL_11;
  }
  result = t->at<u32>(32) + 1;
  t->at<u32>(32) = P(result);
  if ( (result & 1) != 0 )
    do_seq(P(&t->at<u8>(260)));
  if ( !t->at<u16>(266) )
    goto LABEL_11;
  v4 = P(t->at<u32>(196));
  if ( v4 )
    mem<u32>(v4) = 1;
  kill_task(P(t));
LABEL_14:
  return;
}

// 801AF3CC effect018_move__FP7task_st
void effect018_move(task_st* t) {
    alignas(8) u8 frame_[168] = {};  // original stack layout
    f32 (&v31)[3] = *reinterpret_cast<f32 (*)[3]>(frame_ + 8);
    VECTOR3D (&v32)[12] = *reinterpret_cast<VECTOR3D (*)[12]>(frame_ + 20);
    f64& v33 = *reinterpret_cast<f64*>(frame_ + 32);
    s64& v34 = *reinterpret_cast<s64*>(frame_ + 40);
    s64& v35 = *reinterpret_cast<s64*>(frame_ + 48);
    f64& v36 = *reinterpret_cast<f64*>(frame_ + 56);
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    u32* v7 = nullptr;
    s32* v8 = nullptr;
    f64 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    f64 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    f64 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    s32 v25 = 0;
    s32 v26 = 0;
    u32 v27 = 0;
    s32 v28 = 0;
    f64 v29 = 0;
    u8* v30 = nullptr;

  v3 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      v4 = t->at<s16>(268);
      if ( ((s16)v4 > 0 && v4 < 77 || v4 > 153 && v4 < 230) && (mem<s32>(gc<u8>(0x804A2064) + 4 * (0)) & 1) != 0 )
      {
        v5 = t->at<u32>(32);
        t->at<u32>(32) = P(v5 - 1);
        if ( !v5 )
        {
          game_rand();
          t->at<u32>(32) = 2;
          unit_matrix(P(&t->at<u8>(88)));
          mul_matrix(P(mem<u32>(v3 + 12)), P((u8*)(mem<u32>(v3 + 48) + 4440)), P(&t->at<u8>(88)));
          v6 = game_rand();
          rot_trans_vect(P((gc<u8>(0x803B5198) + 1 * (12 * (v6 % 10)))), P(&t->at<u8>(216)), P(&t->at<u8>(88)));
          make_eparts( 564, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), 0.75f, nullptr, nullptr, nullptr, P(t));
          make_eparts( 565, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), 0.75f, nullptr, nullptr, nullptr, P(t));
        }
      }
    }
    else if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803B4ED8))), P(&t->at<u8>(260)));
      t->at<u32>(32) = P(game_rand() % 10 + 10);
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        switch ( result )
        {
          case 32:
            v8 = P(t->at<u32>(184));
            v9 = 0.0f;
            v10 = mem<s32>(v8);
            v11 = mem<s32>(v8 + (1));
            v12 = 0.0f;
            v13 = 0.0f;
            t->at<u32>(136) = P(v10);
            v15 = 100.0f;
            t->at<u32>(140) = P(v11);
            v16 = mem<s32>(v8 + (3));
            t->at<u32>(144) = P(mem<s32>(v8 + (2)));
            t->at<u32>(148) = P(v16);
            v17 = mem<s32>(v8 + (5));
            t->at<u32>(152) = P(mem<s32>(v8 + (4)));
            t->at<u32>(156) = P(v17);
            v18 = mem<s32>(v8 + (7));
            t->at<u32>(160) = P(mem<s32>(v8 + (6)));
            t->at<u32>(164) = P(v18);
            v19 = mem<s32>(v8 + (9));
            t->at<u32>(168) = P(mem<s32>(v8 + (8)));
            t->at<u32>(172) = P(v19);
            v20 = mem<s32>(v8 + (11));
            t->at<u32>(176) = P(mem<s32>(v8 + (10)));
            t->at<u32>(180) = P(v20);
            v21 = t->at<f32>(56);
            v22 = t->at<s16>(270);
            v33 = t->at<s16>(278) ^ 0x80000000;
            result = make_efc( v22, P((s32)(&t->at<u8>(136))), 0, 0, P((s32)t), v9, v12, v13, (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v33)) ^ 0x80000000)) / (f32)v15) * (f32)v21));
            break;
          case 637:
            v33 = t->at<s16>(278) ^ 0x80000000;
            make_eparts( 637, 0.0f, 0.0f, 0.0f, (f32)((f32)(15.0f * (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v33)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56))) / 20.0f), nullptr, nullptr, P(t->at<u32>(200)), P(t));
            break;
          case 560:
          case 561:
            unit_matrix(P(&t->at<u8>(88)));
            mul_matrix( P(mem<u32>(v3 + 12)), P((u8*)(mem<u32>(v3 + 48) + 4440)), P(&t->at<u8>(88)));
            rot_trans_vect(P((gc<u8>(0x803B518C))), P(&t->at<u8>(216)), P(&t->at<u8>(88)));
            v23 = t->at<s16>(278);
            v33 = v23 ^ 0x80000000;
            make_eparts( t->at<u16>(270), t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v33)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), nullptr, nullptr, nullptr, P(t));
            break;
          default:
            if ( t->at<u16>(282) )
            {
              v25 = t->at<s16>(272);
              v26 = t->at<s16>(274);
              v36 = t->at<s16>(278) ^ 0x80000000;
              v27 = v26 ^ 0x80000000;
              v28 = t->at<s16>(276);
              v33 = v25 ^ 0x80000000;
              v29 = t->at<f32>(56);
              v30 = P(t->at<u32>(184));
              v34 = (u32)(v27);
              v35 = (u32)(v28 ^ 0x80000000);
              make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v33)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v34)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v35)) ^ 0x80000000)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v36)) ^ 0x80000000)) / 100.0f) * (f32)v29), P(v30), nullptr, nullptr, P(t));
            }
            else
            {
              unit_vector3d(P(v32));
              rot_trans_vect(P(v32), P((u8*)v31), P(t->at<u32>(184)));
              v24 = t->at<s16>(278);
              v33 = v24 ^ 0x80000000;
              make_eparts( t->at<u16>(270), v31[0], v31[1], v31[2], (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v33)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), nullptr, nullptr, nullptr, P(t));
            }
            break;
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    v7 = P(t->at<u32>(196));
    if ( v7 )
      mem<u32>(v7) = 1;
    return kill_task(P(t));
  }
  return;
}

// 801AF8B4 eparts064_move__FP7task_st
void eparts064_move(task_st* t) {
  if ( !t->at<u8>(24) )
  {
    t->at<f32>(488) = 1.0f;
    t->at<u32>(480) = 809513215;
    t->at<u32>(476) = -1258310401;
    t->at<u32>(472) = 255;
    t->at<u32>(468) = 255;
    t->at<u32>(484) = 20;
  }
  { sp3d_type01_move(P(t), P((gc<u8>(0x803B5380)))); return; }
}

// 801AF91C eparts063_move__FP7task_st
void eparts063_move(task_st* t) {
    s16* v2 = nullptr;
    u8* v3 = nullptr;
    u8* v4 = nullptr;
    f64 v5 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    s32 v11 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    f64 v16 = 0;

  v2 = P(t->at<u32>(200));
  v3 = P(&t->at<u8>(332));
  if ( !t->at<u8>(24) )
  {
    t->at<u16>(206) = P(t->at<u32>(196));
    t->at<u32>(196) = 0;
    t->at<u16>(496) = P(get_set_no(P((gc<u8>(0x803B5380))), t->at<u16>(40)));
    v4 = P((gc<u8>(0x803B5380) + 1 * (20 * t->at<s16>(496))));
    mem<u16>(v3) = mem<u16>(v4);
    at<u16>(v3, 2) = P(at<u16>(v4, 2));
    at<u32>(v3, 4) = P(at<u32>(v4, 4));
    at<u32>(v3, 8) = P(at<u32>(v4, 8));
    at<u32>(v3, 12) = P(at<u32>(v4, 12));
    at<u32>(v3, 16) = P(at<u32>(v4, 16));
    if ( t->at<u16>(206) == 19 )
    {
      at<u32>(v3, 4) = 855600895;
    }
    else
    {
      at<u32>(v3, 8) = P((gc<u8>(0x803B5260)));
      at<u32>(v3, 12) = P((gc<u8>(0x803B52D0)));
      at<u32>(v3, 4) = 1342201855;
      t->at<u32>(32) = 0;
    }
    v13 = (mem<s16>(v2) << 16) ^ 0x80000000;
    v5 = get_sin((s32)(((f64)(s32)(((u32)(s64)(v13)) ^ 0x80000000)) / 360.0));
    v14 = mem<s16>(v2 + (1)) ^ 0x80000000;
    v7 = 0.0f;
    v8 = 360.0;
    t->at<f32>(488) = (f32)((f32)((f64)(s32)(((u32)(s64)(v14)) ^ 0x80000000)) * (f32)v5) / 10.0f;
    t->at<f32>(484) = v7;
    v15 = (mem<s16>(v2) << 16) ^ 0x80000000;
    v9 = get_cos((s32)(((f64)(s32)(((u32)(s64)(v15)) ^ 0x80000000)) / v8));
    v16 = mem<s16>(v2 + (1)) ^ 0x80000000;
    v10 = 0.0f;
    t->at<f32>(480) = (f32)((f32)((f64)(s32)(((u32)(s64)(v16)) ^ 0x80000000)) * (f32)v9) / 10.0f;
    t->at<f32>(476) = v10;
    t->at<f32>(472) = v10;
    t->at<f32>(468) = v10;
    if ( t->at<u16>(206) == 178 )
    {
      t->at<f32>(488) = v10;
      t->at<f32>(484) = v10;
      t->at<f32>(480) = v10;
    }
  }
  if ( t->at<u16>(206) == 178 )
  {
    v11 = t->at<u32>(32);
    t->at<u32>(32) = P(v11 + 1);
    if ( v11 > 20 )
      t->at<f32>(472) = -0.1f;
  }
  { sp3d_type03_move(P(t), P(v3)); return; }
}

// 801AFB4C effect019_move__FP7task_st
void effect019_move(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s16* v4 = nullptr;
    s32* v5 = nullptr;
    s32 v6 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  if ( !g_pauseCount )
  {
    if ( mem<u8>(a1 + 24) == 1 )
    {
      v6 = mem<u32>(a1 + 32);
      mem<u32>(a1 + 32) = P(v6 - 1);
      if ( !v6 )
        return kill_task(P(a1));
    }
    else if ( !mem<u8>(a1 + 24) )
    {
      unit_matrix(P(a1 + 88));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
      make_eparts( 562, 0.0f, 0.0f, 0.0f, (f32)(2.0f * t->at<f32>(56)), P(&t->at<u8>(88)), nullptr, nullptr, P(t));
      if ( t->at<u16>(40) == 19 )
      {
        make_eparts( 614, 0.0f, 0.0f, 0.0f, (f32)(1.5f * t->at<f32>(56)), P(&t->at<u8>(88)), nullptr, nullptr, P(t));
        v2 = 6;
      }
      else
      {
        v2 = 7;
      }
      v3 = 0;
      v4 = P((s16*)(gc<u8>(0x803B53BC)));
      while ( v3 < v2 )
      {
        v5 = P((s32*)t->at<s16>(40));
        if ( v5 == (s32*)19 )
        {
          v8 = mem<s16>(v4 + (2)) ^ 0x80000000;
          make_eparts( 613, (f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)), (f32)((f64)(s32)(mem<s16>(v4 + (3)))), (f32)((f64)(s32)(mem<s16>(v4 + (4)))), (f32)(5.0f * t->at<f32>(56)), P(&t->at<u8>(88)), P((s32*)0x13), P(v4), P(t));
        }
        else
        {
          v10 = (2 * mem<s16>(v4 + (2))) ^ 0x80000000;
          v9 = (2 * mem<s16>(v4 + (3))) ^ 0x80000000;
          make_eparts( 613, (f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)), (f32)((f64)(s32)((2 * mem<s16>(v4 + (4))))), (f32)(5.0f * t->at<f32>(56)), P(&t->at<u8>(88)), P(v5), P(v4), P(t));
        }
        v4 += 5;
        ++v3;
      }
      t->at<u32>(32) = 50;
      ++t->at<u8>(24);
    }
  }
  return;
}

// 801AFDA0 eparts069_move__FP7task_st
void eparts069_move(task_st* t) {
    s32 result = 0;
    u32* v4 = nullptr;
    s32 v5 = 0;
    s16 v6 = 0;
    f64 v7 = 0;
    u32 v8 = 0;
    f64 v10 = 0;

  result = (s32)&g_frameCount;
  if ( g_pauseCount )
    goto LABEL_9;
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803B5678))), t->at<u16>(40)));
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x803B5678))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(284)));
      ++t->at<u8>(24);
    }
    goto LABEL_9;
  }
  do_seq2(P(&t->at<u8>(284)));
  if ( !t->at<u16>(290) )
  {
LABEL_9:
    if ( t->at<u8>(24) )
    {
      v5 = t->at<s16>(292);
      v6 = 0;
      if ( v5 > 5 && v5 < 43 )
        v6 = (s16)game_rand() % 100;
      v10 = t->at<s16>(296) ^ 0x80000000;
      v7 = (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56));
      v8 = set_rgba(mem<u32>((u32)((gc<u8>(0x803B5678))) + 4 * (5 * t->at<s16>(496) + 1)), t->at<u16>(298) + v6);
      disp_sprite3d2( t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 0, 0, mem<u16>((u32)((gc<u8>(0x803B5678))) + 2 * (10 * t->at<s16>(496) + 1)), t->at<u16>(294), v7, v7, v8);
    }
    goto LABEL_14;
  }
  v4 = P(t->at<u32>(196));
  if ( v4 )
    mem<u32>(v4) = 1;
  kill_task(P(t));
LABEL_14:
  return;
}

// 801AFF68 eparts068_move__FP7task_st
void eparts068_move(task_st* t) {
    s32 result = 0;
    u32* v4 = nullptr;
    s32 v5 = 0;
    s16 v6 = 0;
    f64 v7 = 0;
    u32 v8 = 0;
    f64 v10 = 0;

  result = (s32)&g_frameCount;
  if ( g_pauseCount )
    goto LABEL_9;
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803B5678))), t->at<u16>(40)));
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x803B5678))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(284)));
      ++t->at<u8>(24);
    }
    goto LABEL_9;
  }
  do_seq2(P(&t->at<u8>(284)));
  if ( !t->at<u16>(290) )
  {
LABEL_9:
    if ( t->at<u8>(24) )
    {
      v5 = t->at<s16>(292);
      v6 = 0;
      if ( v5 > 5 && v5 < 43 )
        v6 = (s16)game_rand() % 100;
      v10 = t->at<s16>(296) ^ 0x80000000;
      v7 = (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56));
      v8 = set_rgba(mem<u32>((u32)((gc<u8>(0x803B5678))) + 4 * (5 * t->at<s16>(496) + 1)), t->at<u16>(298) + v6);
      disp_sprite3d2( t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 0, 0, mem<u16>((u32)((gc<u8>(0x803B5678))) + 2 * (10 * t->at<s16>(496) + 1)), t->at<u16>(294), v7, v7, v8);
    }
    goto LABEL_14;
  }
  v4 = P(t->at<u32>(196));
  if ( v4 )
    mem<u32>(v4) = 1;
  kill_task(P(t));
LABEL_14:
  return;
}

// 801B0130 eparts067_move__FP7task_st
void eparts067_move(task_st* t) {
    s32 result = 0;
    u32* v4 = nullptr;
    f64 v5 = 0;
    u32 v6 = 0;
    f64 v8 = 0;

  result = (s32)&g_frameCount;
  if ( g_pauseCount )
    goto LABEL_9;
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803B5678))), t->at<u16>(40)));
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x803B5678))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(284)));
      ++t->at<u8>(24);
    }
    goto LABEL_9;
  }
  do_seq2(P(&t->at<u8>(284)));
  if ( !t->at<u16>(290) )
  {
LABEL_9:
    if ( t->at<u8>(24) )
    {
      v5 = t->at<f32>(56);
      v6 = set_rgba(mem<u32>((u32)((gc<u8>(0x803B5678))) + 4 * (5 * t->at<s16>(496) + 1)), t->at<u16>(300));
      v8 = t->at<s16>(296) ^ 0x80000000;
      disp_sprite3d2( t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 0, 0, mem<u16>((u32)((gc<u8>(0x803B5678))) + 2 * (10 * t->at<s16>(496) + 1)), t->at<u16>(294), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)) / 100.0f) * (f32)v5), (f32)((f32)((f32)((f64)(s32)(t->at<s16>(298))) / 100.0f) * (f32)v5), v6);
    }
    goto LABEL_11;
  }
  v4 = P(t->at<u32>(196));
  if ( v4 )
    mem<u32>(v4) = 1;
  kill_task(P(t));
LABEL_11:
  return;
}

// 801B02C8 eparts066_move__FP7task_st
void eparts066_move(task_st* t) {
    s32 result = 0;
    u32* v4 = nullptr;
    s16 v5 = 0;
    s32 v6 = 0;
    f64 v7 = 0;
    s16 v8 = 0;
    s32 v9 = 0;
    u32 v10 = 0;
    f64 v12 = 0;
    f64 v13 = 0;

  result = (s32)&g_frameCount;
  if ( g_pauseCount )
    goto LABEL_9;
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803B5678))), t->at<u16>(40)));
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x803B5678))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(284)));
      ++t->at<u8>(24);
    }
    goto LABEL_9;
  }
  do_seq2(P(&t->at<u8>(284)));
  if ( !t->at<u16>(290) )
  {
LABEL_9:
    if ( t->at<u8>(24) )
    {
      v5 = game_rand() % 250;
      v6 = game_rand();
      v7 = t->at<f32>(56);
      v8 = t->at<u16>(300) - v5;
      v12 = ((v6 % 360) << 16) ^ 0x80000000;
      v9 = (s32)(((f64)(s32)(((u32)(s64)(v12)) ^ 0x80000000)) / 360.0);
      v10 = set_rgba(mem<u32>((u32)((gc<u8>(0x803B5678))) + 4 * (5 * t->at<s16>(496) + 1)), v8);
      v13 = t->at<s16>(296) ^ 0x80000000;
      disp_sprite3d2( t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 0, v9, mem<u16>((u32)((gc<u8>(0x803B5678))) + 2 * (10 * t->at<s16>(496) + 1)), t->at<u16>(294), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v13)) ^ 0x80000000)) / 100.0f) * (f32)v7), (f32)((f32)((f32)((f64)(s32)(t->at<s16>(298))) / 100.0f) * (f32)v7), v10);
    }
    goto LABEL_11;
  }
  v4 = P(t->at<u32>(196));
  if ( v4 )
    mem<u32>(v4) = 1;
  kill_task(P(t));
LABEL_11:
  return;
}

// 801B04F4 eparts065_move__FP7task_st
void eparts065_move(task_st* t) {
    s32 result = 0;
    u32* v3 = nullptr;
    u32 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;

  result = (s32)&g_frameCount;
  if ( g_pauseCount )
    goto LABEL_9;
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803B5678))), t->at<u16>(40)));
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x803B5678))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    goto LABEL_9;
  }
  do_seq2(P(&t->at<u8>(260)));
  if ( !t->at<u16>(266) )
  {
LABEL_9:
    if ( t->at<u8>(24) )
    {
      unit_matrix(P(&t->at<u8>(136)));
      v5 = t->at<s16>(278) ^ 0x80000000;
      trans_matrix( t->at<f32>(44), (f32)(t->at<f32>(48) + (f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000))), t->at<f32>(52), P(&t->at<u8>(136)));
      unit_matrix(P(&t->at<u8>(88)));
      v6 = t->at<s16>(270) ^ 0x80000000;
      scale_matrix( (f32)((f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) / 100.0f), (f32)((f32)((f64)(s32)(t->at<s16>(272))) / 100.0f), (f32)((f32)((f64)(s32)(t->at<s16>(274))) / 100.0f), P(&t->at<u8>(88)));
      mul_matrix(P(&t->at<u8>(136)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
      v4 = set_rgba(mem<u32>((u32)((gc<u8>(0x803B5678))) + 4 * (5 * t->at<s16>(496) + 1)), t->at<u16>(276));
      { disp_mdl2_custom( P(&t->at<u8>(88)), mem<u16>((u32)((gc<u8>(0x803B5678))) + 2 * (10 * t->at<s16>(496) + 1)), 0, v4, 3, 0.0f, 0.0f, 0); return; }
    }
    return;
  }
  v3 = P(t->at<u32>(196));
  if ( v3 )
    mem<u32>(v3) = 1;
  return kill_task(P(t));
}

// 801B06EC effect020_move__FP7task_st
void effect020_move(task_st* t) {
    alignas(8) u8 frame_[168] = {};  // original stack layout
    f32 (&v14)[3] = *reinterpret_cast<f32 (*)[3]>(frame_ + 8);
    VECTOR3D (&v15)[12] = *reinterpret_cast<VECTOR3D (*)[12]>(frame_ + 20);
    f64& v16 = *reinterpret_cast<f64*>(frame_ + 32);
    s64& v17 = *reinterpret_cast<s64*>(frame_ + 40);
    s64& v18 = *reinterpret_cast<s64*>(frame_ + 48);
    f64& v19 = *reinterpret_cast<f64*>(frame_ + 56);
    s32 result = 0;
    u32* v3 = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    u32 v10 = 0;
    s32 v11 = 0;
    f64 v12 = 0;
    u8* v13 = nullptr;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803B5418))), P(&t->at<u8>(260)));
      unit_vector3d(P(v15));
      rot_trans_vect(P(v15), P((u8*)v14), P(t->at<u32>(184)));
      t->at<f32>(44) = v14[0];
      t->at<f32>(48) = v14[1];
      t->at<f32>(52) = v14[2];
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        v4 = t->at<s16>(272);
        v5 = t->at<s16>(274);
        if ( t->at<u16>(282) )
        {
          v16 = t->at<s16>(278) ^ 0x80000000;
          v10 = v5 ^ 0x80000000;
          v11 = t->at<s16>(276);
          v19 = v4 ^ 0x80000000;
          v12 = t->at<f32>(56);
          v13 = P(t->at<u32>(184));
          v18 = (u32)(v10);
          v17 = (u32)(v11 ^ 0x80000000);
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v19)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v18)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v16)) ^ 0x80000000)) / 100.0f) * (f32)v12), P(v13), nullptr, nullptr, P(t));
        }
        else
        {
          v19 = t->at<s16>(278) ^ 0x80000000;
          v6 = t->at<s16>(276);
          v16 = v4 ^ 0x80000000;
          v7 = t->at<f32>(56);
          v17 = v5 ^ 0x80000000;
          v8 = t->at<f32>(44);
          v9 = (f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000)), (f32)v7, t->at<f32>(48));
          v18 = (u32)(v6 ^ 0x80000000);
          make_eparts( result, (f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v16)) ^ 0x80000000)), (f32)v7, (f32)v8), v9, (f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v18)) ^ 0x80000000)), (f32)v7, t->at<f32>(52)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v19)) ^ 0x80000000)) / 100.0f) * (f32)v7), nullptr, nullptr, nullptr, P(t));
        }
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

// 801B0918 eparts044_move__FP7task_st
void eparts044_move(task_st* t) {
    s32 result = 0;
    u32* v3 = nullptr;
    u32 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;

  result = (s32)&g_frameCount;
  if ( g_pauseCount )
    goto LABEL_9;
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803B5A20))), t->at<u16>(40)));
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x803B5A20))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
      t->at<f32>(256) = 0.0f;
      ++t->at<u8>(24);
    }
    goto LABEL_9;
  }
  do_seq2(P(&t->at<u8>(260)));
  result = t->at<s16>(282);
  v5 = result ^ 0x80000000;
  t->at<f32>(256) = t->at<f32>(256) + (f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000));
  if ( !t->at<u16>(266) )
  {
LABEL_9:
    if ( t->at<u8>(24) )
    {
      unit_matrix(P(&t->at<u8>(88)));
      v6 = t->at<s16>(272) ^ 0x80000000;
      scale_matrix( (f32)((f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) / 100.0f), (f32)((f32)((f64)(s32)(t->at<s16>(274))) / 100.0f), (f32)((f32)((f64)(s32)(t->at<s16>(276))) / 100.0f), P(&t->at<u8>(88)));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
      scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
      mul_matrix(P(t->at<u32>(184)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
      v4 = set_rgba(mem<u32>((u32)((gc<u8>(0x803B5A20))) + 4 * (5 * t->at<s16>(496) + 1)), t->at<u16>(278));
      return disp_mdl2( P(&t->at<u8>(88)), mem<u64>(gc<u8>(0x80376280) + 4 * (6 * mem<s16>((u32)((gc<u8>(0x803B5A20))) + 2 * (10 * t->at<s16>(496) + 1)))), v4, 3, 20, 0, (f32)((f32)-t->at<f32>(256) * 0.0009765625f), 0.0f, 0);
    }
    return;
  }
  v3 = P(t->at<u32>(196));
  if ( v3 )
    mem<u32>(v3) = 1;
  return kill_task(P(t));
}

// 801B0B58 effect021_move__FP7task_st
void effect021_move(task_st* t) {
    alignas(8) u8 frame_[168] = {};  // original stack layout
    f32 (&v9)[3] = *reinterpret_cast<f32 (*)[3]>(frame_ + 8);
    VECTOR3D (&v10)[12] = *reinterpret_cast<VECTOR3D (*)[12]>(frame_ + 20);
    f64& v11 = *reinterpret_cast<f64*>(frame_ + 32);
    s32 result = 0;
    s32 v3 = 0;
    u32* v4 = nullptr;
    f64 v5 = 0;
    f64 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;

  v3 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803B56E0))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      if ( t->at<s16>(270) >= 0 )
      {
        v5 = 0.0f;
        v6 = -500.0f;
        t->at<f32>(216) = 0.0f;
        t->at<f32>(220) = v6;
        t->at<f32>(224) = v5;
        if ( (t->at<u16>(42) & 0x40) == 0 && v3 )
        {
          switch ( (u16)get_efc_setpos_no(mem<u16>(v3 + 184)) )
          {
            case 1u:
              t->at<f32>(220) = -700.0f;
              break;
            case 2u:
            case 0xAu:
              t->at<f32>(220) = -700.0f;
              break;
            case 3u:
            case 0xBu:
              t->at<f32>(220) = -1000.0f;
              break;
            case 4u:
            case 0xCu:
              t->at<f32>(224) = -300.0f;
              break;
            case 6u:
            case 0xEu:
              t->at<f32>(224) = -300.0f;
              break;
            case 8u:
              t->at<f32>(220) = -1000.0f;
              break;
            case 9u:
              t->at<f32>(220) = -1000.0f;
              break;
            case 0x1Eu:
              t->at<f32>(220) = -1000.0f;
              break;
            case 0x33u:
              t->at<f32>(220) = -1000.0f;
              break;
            default:
              break;
          }
        }
        if ( t->at<u16>(282) )
        {
          v8 = t->at<s16>(278);
          v11 = v8 ^ 0x80000000;
          make_eparts( t->at<u16>(270), t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v11)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, nullptr, P(t));
        }
        else
        {
          unit_matrix(P(&t->at<u8>(88)));
          scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
          trans_matrix(t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), P(&t->at<u8>(88)));
          mul_matrix(P(t->at<u32>(184)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
          unit_vector3d(P(v10));
          rot_trans_vect(P(v10), P((u8*)v9), P(&t->at<u8>(88)));
          v7 = t->at<s16>(278);
          v11 = v7 ^ 0x80000000;
          make_eparts( t->at<u16>(270), v9[0], v9[1], v9[2], (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v11)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), nullptr, nullptr, nullptr, P(t));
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

// 801B0DEC eparts049_move__FP7task_st
void eparts049_move(task_st* t) {
    alignas(8) u8 frame_[168] = {};  // original stack layout
    VECTOR3D (&v33)[4] = *reinterpret_cast<VECTOR3D (*)[4]>(frame_ + 8);
    f32& v34 = *reinterpret_cast<f32*>(frame_ + 12);
    VECTOR3D (&v35)[12] = *reinterpret_cast<VECTOR3D (*)[12]>(frame_ + 20);
    f64& v36 = *reinterpret_cast<f64*>(frame_ + 32);
    s32& v38 = *reinterpret_cast<s32*>(frame_ + 44);
    s64& v39 = *reinterpret_cast<s64*>(frame_ + 48);
    s64& v40 = *reinterpret_cast<s64*>(frame_ + 56);
    f64& v41 = *reinterpret_cast<f64*>(frame_ + 64);
    s32 result = 0;
    s32 v3 = 0;
    f64 v4 = 0;
    s32 v5 = 0;
    f64 v6 = 0;
    s32 v7 = 0;
    f64 v8 = 0;
    u32* v9 = nullptr;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    u32* v16 = nullptr;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;
    s32 v22 = 0;
    f64 v23 = 0;
    f64 v24 = 0;
    u32* v25 = nullptr;
    s32 v26 = 0;
    s32 v27 = 0;
    s32 v28 = 0;
    s32 v29 = 0;
    s32 v30 = 0;
    s32 v31 = 0;
    u32 v32 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    v3 = (s8)t->at<u8>(24);
    if ( v3 == 1 )
    {
      t->at<u16>(242) += t->at<u16>(248);
      t->at<u16>(240) += t->at<u16>(246);
      t->at<f32>(44) = t->at<f32>(44) + t->at<f32>(228);
      t->at<f32>(336) = t->at<f32>(336) + t->at<f32>(232);
      t->at<f32>(52) = t->at<f32>(52) + t->at<f32>(236);
      t->at<f32>(232) = t->at<f32>(232) + t->at<f32>(332);
      unit_matrix(P(&t->at<u8>(88)));
      rot_x_matrix(t->at<u16>(240), P(&t->at<u8>(88)));
      rot_y_matrix(t->at<u16>(242), P(&t->at<u8>(88)));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
      v16 = P(t->at<u32>(184));
      v17 = mem<u32>(v16 + (1));
      t->at<u32>(136) = P(mem<u32>(v16));
      t->at<u32>(140) = P(v17);
      v18 = mem<u32>(v16 + (3));
      t->at<u32>(144) = P(mem<u32>(v16 + (2)));
      t->at<u32>(148) = P(v18);
      v19 = mem<u32>(v16 + (5));
      t->at<u32>(152) = P(mem<u32>(v16 + (4)));
      t->at<u32>(156) = P(v19);
      v20 = mem<u32>(v16 + (7));
      t->at<u32>(160) = P(mem<u32>(v16 + (6)));
      t->at<u32>(164) = P(v20);
      v21 = mem<u32>(v16 + (9));
      t->at<u32>(168) = P(mem<u32>(v16 + (8)));
      t->at<u32>(172) = P(v21);
      v22 = mem<u32>(v16 + (11));
      t->at<u32>(176) = P(mem<u32>(v16 + (10)));
      t->at<u32>(180) = P(v22);
      trans_matrix2(t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), P(&t->at<u8>(136)));
      mul_matrix(P(&t->at<u8>(136)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
      trans_matrix(0.0f, t->at<f32>(336), 0.0f, P(&t->at<u8>(88)));
      set_vector3d(P(v35), 0.0f, 0.0f, 0.0f);
      rot_trans_vect(P(v35), P(v33), P(&t->at<u8>(88)));
      if ( v34 >= (f64)0.0f )
      {
        v23 = 60.0f;
        v24 = 100.0f;
        t->at<f32>(336) = t->at<f32>(336) - v34;
        t->at<f32>(232) = (f32)((f32)v23 * (f32)-t->at<f32>(232)) / (f32)v24;
        v41 = rnd(300) ^ 0x80000000;
        v40 = (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v41)) ^ 0x80000000)) / 100.0f)) / 360.0);
        t->at<u16>(246) = P(v40);
        v39 = rnd(300) ^ 0x80000000;
        v38 = (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v39)) ^ 0x80000000)) / 100.0f)) / 360.0);
        t->at<u16>(248) = P(v38);
        ++t->at<u8>(24);
      }
    }
    else if ( v3 >= 1 )
    {
      if ( v3 < 3 )
      {
        t->at<u16>(242) += t->at<u16>(248);
        t->at<u16>(240) += t->at<u16>(246);
        t->at<f32>(44) = t->at<f32>(44) + t->at<f32>(228);
        t->at<f32>(336) = t->at<f32>(336) + t->at<f32>(232);
        t->at<f32>(52) = t->at<f32>(52) + t->at<f32>(236);
        t->at<f32>(232) = t->at<f32>(232) + t->at<f32>(332);
        unit_matrix(P(&t->at<u8>(88)));
        rot_x_matrix(t->at<u16>(240), P(&t->at<u8>(88)));
        rot_y_matrix(t->at<u16>(242), P(&t->at<u8>(88)));
        trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
        v25 = P(t->at<u32>(184));
        v26 = mem<u32>(v25 + (1));
        t->at<u32>(136) = P(mem<u32>(v25));
        t->at<u32>(140) = P(v26);
        v27 = mem<u32>(v25 + (3));
        t->at<u32>(144) = P(mem<u32>(v25 + (2)));
        t->at<u32>(148) = P(v27);
        v28 = mem<u32>(v25 + (5));
        t->at<u32>(152) = P(mem<u32>(v25 + (4)));
        t->at<u32>(156) = P(v28);
        v29 = mem<u32>(v25 + (7));
        t->at<u32>(160) = P(mem<u32>(v25 + (6)));
        t->at<u32>(164) = P(v29);
        v30 = mem<u32>(v25 + (9));
        t->at<u32>(168) = P(mem<u32>(v25 + (8)));
        t->at<u32>(172) = P(v30);
        v31 = mem<u32>(v25 + (11));
        t->at<u32>(176) = P(mem<u32>(v25 + (10)));
        t->at<u32>(180) = P(v31);
        trans_matrix2(t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), P(&t->at<u8>(136)));
        mul_matrix(P(&t->at<u8>(136)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
        trans_matrix(0.0f, t->at<f32>(336), 0.0f, P(&t->at<u8>(88)));
        set_vector3d(P(v35), 0.0f, 0.0f, 0.0f);
        rot_trans_vect(P(v35), P(v33), P(&t->at<u8>(88)));
        result = t->at<u32>(340);
        t->at<u32>(340) = P(result + 2);
        if ( t->at<s32>(340) > 100 )
          t->at<u32>(340) = 100;
        if ( v34 >= (f64)0.0f || t->at<u32>(340) == 100 )
          return kill_task(P(t));
      }
    }
    else if ( v3 >= 0 )
    {
      v4 = 0.0f;
      t->at<f32>(216) = t->at<f32>(44);
      t->at<f32>(220) = t->at<f32>(48);
      t->at<f32>(224) = t->at<f32>(52);
      t->at<f32>(44) = v4;
      t->at<f32>(48) = v4;
      t->at<f32>(52) = v4;
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803B60A8))), t->at<u16>(40)));
      t->at<u16>(240) = 0;
      t->at<u16>(242) = 0;
      v5 = game_rand();
      v6 = 2.2f;
      v36 = (100 - v5 % 100) ^ 0x80000000;
      v38 = (s32)((f32)(65536.0f * (f32)(1.5f + (f32)((f32)((f64)(s32)(((u32)(s64)(v36)) ^ 0x80000000)) / 100.0f))) / 360.0);
      t->at<u16>(246) = P(-(s16)v38);
      t->at<u16>(248) = 0;
      t->at<u32>(340) = 0;
      t->at<f32>(332) = v6;
      v39 = (u32)((game_rand() % 15) ^ 0x80000000);
      t->at<f32>(228) = 10.0f + (f32)((f64)(s32)(((u32)(s64)(v39)) ^ 0x80000000));
      v40 = (u32)((game_rand() % 30) ^ 0x80000000);
      t->at<f32>(232) = -15.0f - (f32)((f64)(s32)(((u32)(s64)(v40)) ^ 0x80000000));
      v7 = game_rand();
      v8 = 0.0f;
      v41 = (v7 % 15) ^ 0x80000000;
      t->at<f32>(236) = 10.0f + (f32)((f64)(s32)(((u32)(s64)(v41)) ^ 0x80000000));
      t->at<f32>(336) = v8;
      if ( !t->at<u32>(196) )
        t->at<f32>(228) = t->at<f32>(228) * -1.0f;
      unit_matrix(P(&t->at<u8>(88)));
      rot_x_matrix(t->at<u16>(240), P(&t->at<u8>(88)));
      rot_y_matrix(t->at<u16>(242), P(&t->at<u8>(88)));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
      v9 = P(t->at<u32>(184));
      v10 = mem<u32>(v9 + (1));
      t->at<u32>(136) = P(mem<u32>(v9));
      t->at<u32>(140) = P(v10);
      v11 = mem<u32>(v9 + (3));
      t->at<u32>(144) = P(mem<u32>(v9 + (2)));
      t->at<u32>(148) = P(v11);
      v12 = mem<u32>(v9 + (5));
      t->at<u32>(152) = P(mem<u32>(v9 + (4)));
      t->at<u32>(156) = P(v12);
      v13 = mem<u32>(v9 + (7));
      t->at<u32>(160) = P(mem<u32>(v9 + (6)));
      t->at<u32>(164) = P(v13);
      v14 = mem<u32>(v9 + (9));
      t->at<u32>(168) = P(mem<u32>(v9 + (8)));
      t->at<u32>(172) = P(v14);
      v15 = mem<u32>(v9 + (11));
      t->at<u32>(176) = P(mem<u32>(v9 + (10)));
      t->at<u32>(180) = P(v15);
      trans_matrix2(t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), P(&t->at<u8>(136)));
      mul_matrix(P(&t->at<u8>(136)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
      trans_matrix(0.0f, t->at<f32>(336), 0.0f, P(&t->at<u8>(88)));
      ++t->at<u8>(24);
    }
  }
  if ( t->at<u8>(24) )
  {
    v32 = set_rgba(mem<u32>((u32)((gc<u8>(0x803B60A8))) + 4 * (5 * t->at<s16>(496) + 1)), P(t->at<u32>(340)));
    { disp_mdl2_custom( P(&t->at<u8>(88)), mem<u16>((u32)((gc<u8>(0x803B60A8))) + 2 * (10 * t->at<s16>(496) + 1)), 0, v32, 3, 0.0f, 0.0f, 0); return; }
  }
  return;
}

// 801B155C eparts048_move__FP7task_st
void eparts048_move(task_st* t) {
    s32 result = 0;
    u32 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      do_seq2(P(&t->at<u8>(260)));
      if ( t->at<u16>(266) )
        return kill_task(P(t));
    }
    else if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803B60A8))), t->at<u16>(40)));
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x803B60A8))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
      t->at<u16>(242) = 0;
      t->at<u32>(32) = 0;
      ++t->at<u8>(24);
    }
  }
  if ( t->at<u8>(24) )
  {
    unit_matrix(P(&t->at<u8>(88)));
    v4 = (t->at<s16>(242) << 16) ^ 0x80000000;
    rot_y_matrix((s32)(((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)) / 360.0), P(&t->at<u8>(88)));
    v5 = t->at<s16>(272) ^ 0x80000000;
    scale_matrix( (f32)((f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)) / 100.0f), (f32)((f32)((f64)(s32)(t->at<s16>(274))) / 100.0f), (f32)((f32)((f64)(s32)(t->at<s16>(276))) / 100.0f), P(&t->at<u8>(88)));
    trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
    scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
    mul_matrix(P(t->at<u32>(184)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
    v3 = set_rgba(mem<u32>((u32)((gc<u8>(0x803B60A8))) + 4 * (5 * t->at<s16>(496) + 1)), t->at<u16>(278));
    { disp_mdl2_custom( P(&t->at<u8>(88)), mem<u16>((u32)((gc<u8>(0x803B60A8))) + 2 * (10 * t->at<s16>(496) + 1)), t->at<u16>(270), v3, 3, 0.0f, 0.0f, 0); return; }
  }
  return;
}

// 801B1774 eparts047_move__FP7task_st
void eparts047_move(task_st* t) {
    s32 result = 0;
    f64 v4 = 0;
    u32 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      do_seq2(P(&t->at<u8>(260)));
      if ( t->at<u16>(266) )
        return kill_task(P(t));
    }
    else if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803B60A8))), t->at<u16>(40)));
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x803B60A8))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
      v4 = 360.0;
      v6 = (((s16)t->at<u32>(196) / 10) << 16) ^ 0x80000000;
      t->at<u16>(240) = P((s32)(((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) / 360.0));
      v7 = (((s16)t->at<u32>(200) / 10) << 16) ^ 0x80000000;
      t->at<u16>(242) = P((s32)(((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000)) / v4));
      ++t->at<u8>(24);
    }
  }
  if ( t->at<u8>(24) )
  {
    unit_matrix(P(&t->at<u8>(88)));
    rot_y_matrix(t->at<u16>(242), P(&t->at<u8>(88)));
    rot_x_matrix(t->at<u16>(240), P(&t->at<u8>(88)));
    v8 = t->at<s16>(272) ^ 0x80000000;
    scale_matrix( (f32)((f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)) / 100.0f), (f32)((f32)((f64)(s32)(t->at<s16>(274))) / 100.0f), (f32)((f32)((f64)(s32)(t->at<s16>(276))) / 100.0f), P(&t->at<u8>(88)));
    scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
    trans_matrix2(0.0f, 0.0f, 0.0f, P(&t->at<u8>(136)));
    mul_matrix(P(&t->at<u8>(136)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
    trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
    v5 = set_rgba(mem<u32>((u32)((gc<u8>(0x803B60A8))) + 4 * (5 * t->at<s16>(496) + 1)), t->at<u16>(278));
    { disp_mdl2_custom( P(&t->at<u8>(88)), mem<u16>((u32)((gc<u8>(0x803B60A8))) + 2 * (10 * t->at<s16>(496) + 1)), t->at<u16>(270), v5, 3, 0.0f, 0.0f, 0); return; }
  }
  return;
}

// 801B1A08 eparts029_move__FP7task_st
void eparts029_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    u32 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      do_seq2(P(&t->at<u8>(260)));
      if ( t->at<u16>(266) )
        return kill_task(P(t));
    }
    else if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803B60A8))), t->at<u16>(40)));
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x803B60A8))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
  }
  if ( t->at<u8>(24) )
  {
    unit_matrix(P(&t->at<u8>(88)));
    v5 = (t->at<s16>(276) << 16) ^ 0x80000000;
    rot_x_matrix((s32)(((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)) / 360.0), P(&t->at<u8>(88)));
    v6 = (t->at<s16>(278) << 16) ^ 0x80000000;
    rot_y_matrix((s32)(((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) / 360.0), P(&t->at<u8>(88)));
    v7 = t->at<s16>(272) ^ 0x80000000;
    scale_matrix( (f32)((f32)((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000)) / 100.0f), (f32)((f32)((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000)) / 100.0f), (f32)((f32)((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000)) / 100.0f), P(&t->at<u8>(88)));
    scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
    trans_matrix(t->at<f32>(44), -10.0f, t->at<f32>(52), P(&t->at<u8>(88)));
    v3 = t->at<s16>(274);
    v4 = mem<u32>((u32)((gc<u8>(0x803B60A8))) + 4 * (5 * t->at<s16>(496) + 1));
    v11 = ((100 - v3) * byte1(v4)) ^ 0x80000000;
    v10 = ((100 - v3) * hibyte(v4)) ^ 0x80000000;
    v9 = ((100 - v3) * byte2(v4)) ^ 0x80000000;
    v8 = ((100 - v3) * (u8)v4) ^ 0x80000000;
    return disp_free_circle( P(&t->at<u8>(88)), 1.0f, (u8)(s32)(f32)((f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)) / 100.0f) | ((s32)(f32)((f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)) / 100.0f) << 8) & 0xFF00 | ((s32)(f32)((f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)) / 100.0f) << 24) | ((s32)(f32)((f32)((f64)(s32)(((u32)(s64)(v11)) ^ 0x80000000)) / 100.0f) << 16) & 0xFF0000, 0xFFu, 0, 0, 20);
  }
  return;
}

// 801B1CC4 eparts030_move__FP7task_st
void eparts030_move(task_st* t) {
    f64 v1 = 0;

  if ( !t->at<u8>(24) )
  {
    v1 = 1.0f;
    t->at<f32>(60) = t->at<f32>(56);
    t->at<f32>(56) = v1;
    t->at<f32>(488) = v1;
    t->at<u32>(484) = 20;
    t->at<u32>(480) = 1684301055;
    t->at<u32>(476) = 255;
    t->at<u32>(472) = 255;
    t->at<u32>(468) = 255;
  }
  { sp3d_type01_move(P(t), P((gc<u8>(0x803B60A8)))); return; }
}

// 801B1D30 eparts020_move__FP7task_st
void eparts020_move(task_st* t) {
    alignas(8) u8 frame_[168] = {};  // original stack layout
    f32& v14 = *reinterpret_cast<f32*>(frame_ + 8);
    f32& v15 = *reinterpret_cast<f32*>(frame_ + 12);
    f32& v16 = *reinterpret_cast<f32*>(frame_ + 16);
    VECTOR3D (&v17)[12] = *reinterpret_cast<VECTOR3D (*)[12]>(frame_ + 20);
    f64& v18 = *reinterpret_cast<f64*>(frame_ + 32);
    f64& v19 = *reinterpret_cast<f64*>(frame_ + 40);
    f64& v20 = *reinterpret_cast<f64*>(frame_ + 48);
    s32 result = 0;
    s16* v4 = nullptr;
    s32 v5 = 0;
    f64 v6 = 0;
    u32 v7 = 0;
    s32 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    s16 v12 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      do_seq2(P(&t->at<u8>(260)));
      if ( t->at<u16>(266) )
      {
        kill_task(P(t));
        goto LABEL_10;
      }
      v20 = t->at<s16>(278) ^ 0x80000000;
      set_vector3d(P(v17), 0.0f, 0.0f, (f32)((f64)(s32)(((u32)(s64)(v20)) ^ 0x80000000)));
      rot_trans_vect(P(v17), P((u8*)&v14), P(&t->at<u8>(88)));
      t->at<f32>(44) = v14;
      t->at<f32>(48) = v15;
      t->at<f32>(52) = v16;
    }
    else if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((gc<u8>(0x803B60A8))), t->at<u16>(40)));
      set_seq2(P(mem<u32>(gc<u8>(0x803B60A8) + 1 * (20 * t->at<s16>(496) + 8))), P(&t->at<u8>(260)));
      unit_matrix(P(&t->at<u8>(88)));
      v4 = P(t->at<u32>(200));
      v18 = (mem<s16>(v4) << 16) ^ 0x80000000;
      v19 = (s32)(((f64)(s32)(((u32)(s64)(v18)) ^ 0x80000000)) / 360.0);
      rot_y_matrix((s16)(u16)(s64)(v19), P(&t->at<u8>(88)));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
      mul_matrix(P(&t->at<u8>(136)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
      v20 = t->at<s16>(278) ^ 0x80000000;
      set_vector3d(P(v17), 0.0f, 0.0f, (f32)((f64)(s32)(((u32)(s64)(v20)) ^ 0x80000000)));
      rot_trans_vect(P(v17), P((u8*)&v14), P(&t->at<u8>(88)));
      t->at<f32>(44) = v14;
      t->at<f32>(48) = v15;
      t->at<f32>(52) = v16;
      ++t->at<u8>(24);
    }
  }
  if ( t->at<u8>(24) )
  {
    v5 = 20 * t->at<s16>(496);
    v20 = t->at<s16>(272) ^ 0x80000000;
    v6 = (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v20)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56));
    v7 = set_rgba(P(mem<u32>(gc<u8>(0x803B60A8) + 1 * (v5 + 4))), t->at<u16>(276));
    v8 = t->at<s16>(496);
    v19 = t->at<s16>(274) ^ 0x80000000;
    v9 = t->at<f32>(44);
    v10 = t->at<f32>(48);
    v11 = t->at<f32>(52);
    v12 = mem<u16>(gc<u8>(0x803B60A8) + 1 * (20 * v8 + 2));
    v18 = (s32)((f32)(65536.0f * (f32)((f64)(s32)(((u32)(s64)(v19)) ^ 0x80000000))) / 360.0);
    disp_sprite3d2(v9, v10, v11, 0, (s16)(u16)(s64)(v18), v12, 32, v6, v6, v7);
  }
LABEL_10:
  return;
}

// 801B1FF4 effect022_move__FP7task_st
void effect022_move(task_st* t) {
    alignas(8) u8 frame_[168] = {};  // original stack layout
    f32 (&v47)[3] = *reinterpret_cast<f32 (*)[3]>(frame_ + 8);
    VECTOR3D (&v48)[12] = *reinterpret_cast<VECTOR3D (*)[12]>(frame_ + 20);
    f64& v49 = *reinterpret_cast<f64*>(frame_ + 32);
    s64& v50 = *reinterpret_cast<s64*>(frame_ + 40);
    s64& v51 = *reinterpret_cast<s64*>(frame_ + 48);
    s64& v52 = *reinterpret_cast<s64*>(frame_ + 56);
    s32 result = 0;
    s32 v5 = 0;
    char* v7 = nullptr;
    f64 v8 = 0;
    s32 i = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    u32 v13 = 0;
    f64 v14 = 0;
    u8* v15 = nullptr;
    s32 v16 = 0;
    u32 v17 = 0;
    s32 v18 = 0;
    u8* v19 = nullptr;
    f64 v21 = 0;
    u8* v22 = nullptr;
    s32 j = 0;
    f64 v24 = 0;
    u8* v26 = nullptr;
    f64 v27 = 0;
    s32 k = 0;
    f64 v29 = 0;
    s32 v31 = 0;
    f64 v32 = 0;
    f64 v33 = 0;
    f64 v35 = 0;
    s32 v36 = 0;
    u8* v37 = nullptr;
    f64 v38 = 0;
    s32 v39 = 0;
    s32 v40 = 0;
    s32 v41 = 0;
    f64 v42 = 0;
    u8* v43 = nullptr;
    u8* v44 = nullptr;

  v5 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      if ( t->at<u16>(40) == 22 )
        set_seq3(P((gc<u8>(0x803B5B08))), P(&t->at<u8>(260)));
      else
        set_seq3(P((gc<u8>(0x803B5C58))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( result == 570 )
        {
          v7 = P((char*)(gc<u8>(0x803B6164)));
          v8 = 100.0f;
          for ( i = 0; i < 11; ++i )
          {
            v10 = t->at<s16>(272);
            v11 = t->at<s16>(274);
            v52 = t->at<s16>(278) ^ 0x80000000;
            v12 = t->at<s16>(276);
            v13 = v11 ^ 0x80000000;
            v14 = t->at<f32>(56);
            v49 = v10 ^ 0x80000000;
            v11 = set_loword(v11, t->at<u16>(270));
            v15 = P(t->at<u32>(184));
            v50 = (u32)(v13);
            v51 = (u32)(v12 ^ 0x80000000);
            make_eparts( v11, (f32)((f64)(s32)(((u32)(s64)(v49)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v50)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v51)) ^ 0x80000000)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v52)) ^ 0x80000000)) / (f32)v8) * (f32)v14), P(v15), nullptr, P(v7), P(t));
            v7 += 2;
          }
        }
        else if ( t->at<u16>(282) )
        {
          if ( result == 597 )
          {
            v19 = P((u8*)gc<u8>(0x803B6134));
            v21 = 100.0f;
            v22 = P((u8*)gc<u8>(0x803B6134));
            for ( j = 0; j < 2; ++j )
            {
              unit_matrix(P(&t->at<u8>(88)));
              if ( j )
                mul_matrix( P(mem<u32>(v5 + 12)), P((u8*)(mem<u32>(v5 + 48) + 4296)), P(&t->at<u8>(88)));
              else
                mul_matrix( P(mem<u32>(v5 + 12)), P((u8*)(mem<u32>(v5 + 48) + 4104)), P(&t->at<u8>(88)));
              rot_trans_vect(P(v22), P(&t->at<u8>(216)), P(&t->at<u8>(88)));
              v24 = t->at<f32>(56);
              v52 = (u32)(t->at<s16>(278) ^ 0x80000000);
              make_eparts( 579, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v52)) ^ 0x80000000)) / (f32)v21) * (f32)v24), P(t->at<u32>(184)), nullptr, P(t->at<u32>(200)), P(t));
              v22 += 12;
            }
            v26 = P((u8*)gc<u8>(0x803B6134));
            v27 = 100.0f;
            for ( k = 0; k < 2; ++k )
            {
              unit_matrix(P(&t->at<u8>(88)));
              if ( k )
                mul_matrix( P(mem<u32>(v5 + 12)), P((u8*)(mem<u32>(v5 + 48) + 4296)), P(&t->at<u8>(88)));
              else
                mul_matrix( P(mem<u32>(v5 + 12)), P((u8*)(mem<u32>(v5 + 48) + 4104)), P(&t->at<u8>(88)));
              rot_trans_vect(P(v26), P(&t->at<u8>(216)), P(&t->at<u8>(88)));
              v29 = t->at<f32>(56);
              v52 = (u32)(t->at<s16>(278) ^ 0x80000000);
              make_eparts( 580, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v52)) ^ 0x80000000)) / (f32)v27) * (f32)v29), nullptr, nullptr, nullptr, P(t));
              v26 += 12;
            }
            v31 = 0;
            v32 = 100.0f;
            do
            {
              unit_matrix(P(&t->at<u8>(88)));
              if ( v31 )
                mul_matrix( P(mem<u32>(v5 + 12)), P((u8*)(mem<u32>(v5 + 48) + 4296)), P(&t->at<u8>(88)));
              else
                mul_matrix( P(mem<u32>(v5 + 12)), P((u8*)(mem<u32>(v5 + 48) + 4104)), P(&t->at<u8>(88)));
              rot_trans_vect(P(v19), P(&t->at<u8>(216)), P(&t->at<u8>(88)));
              v33 = t->at<f32>(56);
              v52 = (u32)(t->at<s16>(278) ^ 0x80000000);
              make_eparts( 597, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v52)) ^ 0x80000000)) / (f32)v32) * (f32)v33), P(t->at<u32>(184)), nullptr, P((void *)t->at<s16>(274)), P(t));
              ++v31;
              v19 += 12;
            }
            while ( v31 < 2 );
            v35 = 100.0f;
            v36 = 2;
            v37 = P((u8*)gc<u8>(0x803B614C));
            do
            {
              unit_matrix(P(&t->at<u8>(88)));
              if ( v36 && v36 != 2 )
                mul_matrix( P(mem<u32>(v5 + 12)), P((u8*)(mem<u32>(v5 + 48) + 4296)), P(&t->at<u8>(88)));
              else
                mul_matrix( P(mem<u32>(v5 + 12)), P((u8*)(mem<u32>(v5 + 48) + 4104)), P(&t->at<u8>(88)));
              rot_trans_vect(P(v37), P(&t->at<u8>(216)), P(&t->at<u8>(88)));
              v38 = t->at<f32>(56);
              v52 = (u32)(t->at<s16>(278) ^ 0x80000000);
              make_eparts( 599, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v52)) ^ 0x80000000)) / (f32)v35) * (f32)v38), P(t->at<u32>(184)), P((s32*)(v36 - 2)), P((void *)t->at<s16>(274)), P(t));
              ++v36;
              v37 += 12;
            }
            while ( v36 < 4 );
          }
          else
          {
            v39 = t->at<s16>(272);
            v40 = t->at<s16>(274);
            v49 = t->at<s16>(278) ^ 0x80000000;
            v41 = t->at<s16>(276);
            v51 = v40 ^ 0x80000000;
            v42 = t->at<f32>(56);
            v43 = P(t->at<u32>(184));
            v52 = v39 ^ 0x80000000;
            v44 = P(t->at<u32>(200));
            v50 = (u32)(v41 ^ 0x80000000);
            make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v52)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v51)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v50)) ^ 0x80000000)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v49)) ^ 0x80000000)) / 100.0f) * (f32)v42), P(v43), nullptr, P(v44), P(t));
          }
        }
        else
        {
          unit_matrix(P(&t->at<u8>(88)));
          v16 = t->at<s16>(276);
          v17 = t->at<s16>(274) ^ 0x80000000;
          v52 = t->at<s16>(272) ^ 0x80000000;
          v51 = (u32)(v17);
          v50 = (u32)(v16 ^ 0x80000000);
          trans_matrix( (f32)((f64)(s32)(((u32)(s64)(v52)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v51)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v50)) ^ 0x80000000)), P(&t->at<u8>(88)));
          scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
          mul_matrix(P(t->at<u32>(184)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
          unit_vector3d(P(v48));
          rot_trans_vect(P(v48), P((u8*)v47), P(&t->at<u8>(88)));
          v18 = t->at<s16>(278);
          v49 = v18 ^ 0x80000000;
          make_eparts( t->at<u16>(270), v47[0], v47[1], v47[2], (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v49)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), nullptr, nullptr, nullptr, P(t));
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        goto LABEL_42;
    }
    kill_task(P(t));
  }
LABEL_42:
  return;
}

// 801B2630 eparts120_move__FP7task_st
void eparts120_move(task_st* t) {
    s32 v1 = 0;
    u32 v2 = 0;
    u32 v4 = 0;
    u32 v5 = 0;
    u32 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    u32* v12 = nullptr;
    f64 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    f64 v16 = 0;
    f64 v17 = 0;
    f64 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    u32 v21 = 0;
    s32 v22 = 0;
    u32 v23 = 0;
    s32 v24 = 0;
    u32 v25 = 0;
    s32 v26 = 0;
    u32 v27 = 0;
    u32 v28 = 0;
    f64 v30 = 0;
    f64 v31 = 0;
    f64 v32 = 0;
    f64 v33 = 0;
    f64 v34 = 0;
    f64 v35 = 0;
    f64 v36 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  if ( g_pauseCount )
  {
LABEL_10:
    if ( t->at<u8>(24) )
    {
      v19 = t->at<u32>(332);
      if ( v19 == 2 )
      {
        { u64 id_ = name2id("C_ICEH02"); v24 = (u32)(id_ >> 32); v25 = (u32)id_; }
        v2 = v25;
        v1 = v24;
      }
      else if ( v19 >= 2 )
      {
        if ( v19 < 4 )
        {
          { u64 id_ = name2id("C_ICEH03"); v26 = (u32)(id_ >> 32); v27 = (u32)id_; }
          v2 = v27;
          v1 = v26;
        }
      }
      else if ( v19 )
      {
        if ( v19 >= 0 )
        {
          { u64 id_ = name2id("C_ICEH01"); v22 = (u32)(id_ >> 32); v23 = (u32)id_; }
          v2 = v23;
          v1 = v22;
        }
      }
      else
      {
        { u64 id_ = name2id("C_ICEH00"); v20 = (u32)(id_ >> 32); v21 = (u32)id_; }
        v2 = v21;
        v1 = v20;
      }
      unit_matrix(P(&t->at<u8>(88)));
      rot_x_matrix(t->at<u16>(244), P(&t->at<u8>(88)));
      rot_y_matrix(t->at<u16>(240), P(&t->at<u8>(88)));
      rot_z_matrix(t->at<u16>(242), P(&t->at<u8>(88)));
      scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
      v28 = set_rgba(0xFFFFFFFF, t->at<u16>(272));
      return disp_mdl2(P(&t->at<u8>(88)), ((u64)(v1) << 32 | (u32)(v2)), v28, 3, 20, 0, 0.0f, 0.0f, 0);
    }
    return;
  }
  if ( mem<u8>(a1 + 24) != 1 )
  {
    if ( !mem<u8>(a1 + 24) )
    {
      mem<u16>(a1 + 496) = P(get_set_no(P((u8*)(gc<u8>(0x803B6390))), mem<u16>(a1 + 40)));
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x803B6390))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
      v30 = ((360 * mem<u32>(t->at<u32>(200)) / 5) << 16) ^ 0x80000000;
      { const u32 mw_ = static_cast<u32>(P((u16)(s32)(((f64)(s32)(((u32)(s64)(v30)) ^ 0x80000000)) / 360.0))); t->at<u16>(240) = static_cast<u16>(mw_ >> 16); t->at<u16>(242) = static_cast<u16>(mw_ >> 0); }
      t->at<u16>(244) = 0x4000;
      v4 = game_rand();
      v31 = (rol32((v4 << 30) - (v4 >> 31), 2) + (v4 >> 31) + 1) ^ 0x80000000;
      t->at<f32>(256) = (f64)(s32)(((u32)(s64)(v31)) ^ 0x80000000);
      v32 = ((game_rand() % 7 + 6) << 16) ^ 0x80000000;
      t->at<u16>(246) = P((s32)(((f64)(s32)(((u32)(s64)(v32)) ^ 0x80000000)) / 360.0));
      t->at<u16>(250) = P((s32)(((f64)(s32)((rnd(2) << 16))) / 360.0));
      v5 = game_rand();
      v35 = (100 * ((v5 & 1 ^ (v5 >> 31)) - (v5 >> 31)) + 200) ^ 0x80000000;
      t->at<f32>(56) = t->at<f32>(56) * (f32)((f32)((f64)(s32)(((u32)(s64)(v35)) ^ 0x80000000)) / 100.0f);
      v6 = game_rand();
      t->at<u32>(332) = P(rol32((v6 << 30) - (v6 >> 31), 2) + (v6 >> 31));
      v7 = get_cos(t->at<u16>(242));
      t->at<f32>(228) = t->at<f32>(252) * (f32)v7;
      v8 = get_sin(t->at<u16>(242));
      v9 = 0.0f;
      t->at<f32>(232) = t->at<f32>(252) * (f32)v8;
      t->at<f32>(236) = v9;
      v10 = get_cos(t->at<u16>(242));
      t->at<f32>(44) = ppc_fmadds((f32)(50.0f * (f32)(4.0f - t->at<f32>(56))), (f32)v10, t->at<f32>(44));
      v11 = get_sin(t->at<u16>(242));
      t->at<f32>(48) = ppc_fmadds((f32)(50.0f * (f32)(4.0f - t->at<f32>(56))), (f32)v11, t->at<f32>(48));
      ++t->at<u8>(24);
    }
    goto LABEL_10;
  }
  do_seq2(P(a1 + 260));
  if ( !t->at<u16>(266) )
  {
    v36 = t->at<s16>(274) ^ 0x80000000;
    v13 = 0.05f;
    t->at<f32>(252) = (f32)((f32)((f64)(s32)(((u32)(s64)(v36)) ^ 0x80000000)) * (f32)(25.0f * t->at<f32>(256))) / 100.0f;
    t->at<f32>(56) = t->at<f32>(56) - (f32)v13;
    v14 = get_cos(t->at<u16>(242));
    t->at<f32>(228) = t->at<f32>(252) * (f32)v14;
    v15 = get_sin(t->at<u16>(242));
    t->at<f32>(232) = ppc_fmadds(t->at<f32>(252), (f32)v15, t->at<f32>(236));
    v16 = get_cos(t->at<u16>(242));
    v34 = t->at<s16>(276) ^ 0x80000000;
    t->at<f32>(44) = t->at<f32>(44) + (f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v34)) ^ 0x80000000)), (f32)v16, t->at<f32>(228));
    v17 = get_sin(t->at<u16>(242));
    v33 = t->at<s16>(276) ^ 0x80000000;
    v18 = 0.48f;
    t->at<f32>(48) = t->at<f32>(48) + (f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v33)) ^ 0x80000000)), (f32)v17, t->at<f32>(232));
    t->at<u16>(240) += t->at<u16>(246);
    a1 = P((u32)t->at<s16>(244));
    t->at<u16>(244) = P((u16)a1 + t->at<u16>(250));
    t->at<f32>(236) = t->at<f32>(236) + (f32)v18;
    goto LABEL_10;
  }
  v12 = P(t->at<u32>(196));
  if ( v12 )
    mem<u32>(v12) = 1;
  return kill_task(P(t));
}

// 801B2B8C eparts045_move__FP7task_st
void eparts045_move(task_st* t) {
    s32 result = 0;
    u32* v4 = nullptr;
    f64 v5 = 0;
    u32 v6 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;

  result = (s32)&g_frameCount;
  if ( g_pauseCount )
    goto LABEL_9;
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803B6390))), t->at<u16>(40)));
      set_seq(P(mem<u32>((u32)((gc<u8>(0x803B6390))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    goto LABEL_9;
  }
  do_seq(P(&t->at<u8>(260)));
  if ( !t->at<u16>(266) )
  {
LABEL_9:
    if ( t->at<u8>(24) )
    {
      v5 = t->at<f32>(56);
      v6 = set_rgba(mem<u32>((u32)((gc<u8>(0x803B6390))) + 4 * (5 * t->at<s16>(496) + 1)), t->at<u16>(278));
      v8 = t->at<s16>(276) ^ 0x80000000;
      v9 = t->at<s16>(272) ^ 0x80000000;
      v10 = t->at<s16>(274) ^ 0x80000000;
      disp_sprite3d2( t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 0, (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)) / 10.0f)) / 360.0), t->at<u16>(280) + mem<u16>((u32)((gc<u8>(0x803B6390))) + 2 * (10 * t->at<s16>(496) + 1)), t->at<u16>(270), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)) / 100.0f) * (f32)v5), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)) / 100.0f) * (f32)v5), v6);
    }
    goto LABEL_11;
  }
  v4 = P(t->at<u32>(196));
  if ( v4 )
    mem<u32>(v4) = 1;
  kill_task(P(t));
LABEL_11:
  return;
}

// 801B2D68 effect024_move__FP7task_st
void effect024_move(task_st* t) {
    s32 result = 0;
    u8* v5 = nullptr;
    u32* v6 = nullptr;
    s32 v7 = 0;
    s32 v8 = 0;
    u8* v10 = nullptr;
    f64 v11 = 0;
    s32 i = 0;
    f64 v15 = 0;
    f64 v16 = 0;
    f64 v17 = 0;
    f64 v18 = 0;
    f64 v19 = 0;
    f64 v20 = 0;

  v5 = P(&t->at<u8>(24));
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !*v5 )
    {
      set_seq(P((gc<u8>(0x803B6180))), P(v5 + 236));
      at<f32>(v5, 32) = at<f32>(v5, 32) * 1.5f;
      ++*v5;
      at<u32>(v5, 8) = 0;
    }
    while ( !at<u16>(v5, 242) )
    {
      v7 = at<s16>(v5, 248);
      if ( (v7 & 0x8000u) == 0 )
      {
        if ( v7 < 2574 )
        {
          if ( v7 >= 550 )
          {
            v8 = 1;
            if ( v7 == 670 )
              v8 = 5;
            v10 = P(v5);
            v11 = 100.0f;
            for ( i = 0; i < v8; ++i )
            {
              at<u32>(v10, 308) = P(i);
              at<u32>(v5, 176) = P(v10 + 308);
              v16 = at<s16>(v5, 256) ^ 0x80000000;
              v20 = at<s16>(v5, 250) ^ 0x80000000;
              v18 = at<s16>(v5, 252) ^ 0x80000000;
              make_eparts( at<u16>(v5, 248), (f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v20)) ^ 0x80000000)), at<f32>(v5, 32), at<f32>(v5, 20)), (f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v18)) ^ 0x80000000)), at<f32>(v5, 32), at<f32>(v5, 24)), (f32)ppc_fmadds((f32)((f64)(s32)(at<s16>(v5, 254))), at<f32>(v5, 32), at<f32>(v5, 28)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v16)) ^ 0x80000000)) / (f32)v11) * at<f32>(v5, 32)), nullptr, nullptr, P(mem<u32>(reinterpret_cast<u8*>(v5) + 176)), P(t));
              v10 += 4;
            }
          }
          else
          {
            v19 = at<s16>(v5, 256) ^ 0x80000000;
            v17 = at<s16>(v5, 252) ^ 0x80000000;
            v15 = at<s16>(v5, 250) ^ 0x80000000;
            make_efc( v7, 0, 0, P(at<u32>(v5, 176)), P((s32)t), (f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v15)) ^ 0x80000000)), at<f32>(v5, 32), at<f32>(v5, 20)), (f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000)), at<f32>(v5, 32), at<f32>(v5, 24)), (f32)ppc_fmadds((f32)((f64)(s32)(at<s16>(v5, 254))), at<f32>(v5, 32), at<f32>(v5, 28)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v19)) ^ 0x80000000)) / 100.0f) * at<f32>(v5, 32)));
          }
        }
        else
        {
          unit_matrix(P(v5 + 64));
          make_particle( at<u16>(v5, 248), at<f32>(v5, 20), at<f32>(v5, 24), at<f32>(v5, 28), 1.0f, P(v5 + 64), nullptr, nullptr, P(t));
        }
      }
      if ( !at<u16>(v5, 246) )
      {
        do_seq(P(v5 + 236));
        goto LABEL_21;
      }
      do_seq(P(v5 + 236));
    }
    v6 = P(mem<u32>(reinterpret_cast<u8*>(v5) + 172));
    if ( v6 )
      mem<u32>(v6) = 1;
    kill_task(P(t));
  }
LABEL_21:
  return;
}

// 801B3030 eparts025_move__FP7task_st
void eparts025_move(task_st* t) {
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
      t->at<f32>(228) = (f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)) / 100.0f;
      result = game_rand() % 40;
      v6 = (result + 50) ^ 0x80000000;
      t->at<f32>(232) = (f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) / 100.0f;
    }
    else if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803B6728))), t->at<u16>(40)));
      set_seq(P(mem<u32>((u32)((gc<u8>(0x803B6728))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
  }
  if ( t->at<u8>(24) )
  {
    result = t->at<u32>(196);
    if ( mem<u32>(result) == 1 )
    {
      v3 = set_rgba(mem<u32>((u32)((gc<u8>(0x803B6728))) + 4 * (5 * t->at<s16>(496) + 1)), t->at<u16>(272));
      return disp_sprite3d2( t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 0, t->at<u16>(244), mem<u16>((u32)((gc<u8>(0x803B6728))) + 2 * (10 * t->at<s16>(496) + 1)), t->at<u16>(270), (f32)(2.0f * t->at<f32>(228)), (f32)(2.0f * t->at<f32>(232)), v3);
    }
  }
  return;
}

// 801B3278 effect025_move__FP7task_st
void effect025_move(task_st* t) {
    alignas(8) u8 frame_[168] = {};  // original stack layout
    f32 (&v21)[3] = *reinterpret_cast<f32 (*)[3]>(frame_ + 8);
    VECTOR3D (&v22)[12] = *reinterpret_cast<VECTOR3D (*)[12]>(frame_ + 20);
    f64& v23 = *reinterpret_cast<f64*>(frame_ + 32);
    f64& v24 = *reinterpret_cast<f64*>(frame_ + 40);
    s32& v26 = *reinterpret_cast<s32*>(frame_ + 52);
    f64& v27 = *reinterpret_cast<f64*>(frame_ + 56);
    f64& v28 = *reinterpret_cast<f64*>(frame_ + 64);
    s32& v30 = *reinterpret_cast<s32*>(frame_ + 76);
    f64& v31 = *reinterpret_cast<f64*>(frame_ + 80);
    s32 v4 = 0;
    s32 result = 0;
    s32 v7 = 0;
    s16 v8 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    s32 v13 = 0;
    f64 v14 = 0;
    s32 v15 = 0;
    f64 v16 = 0;
    f64 v17 = 0;
    s32 v18 = 0;

  v4 = t->at<u32>(200);
  if ( mem<u32>(t->at<u32>(196)) == 2 )
  {
    kill_task(P(t));
  }
  else
  {
    result = (s32)&g_frameCount;
    if ( !g_pauseCount )
    {
      if ( !t->at<u8>(24) )
      {
        set_seq(P((gc<u8>(0x803B63B8))), P(&t->at<u8>(260)));
        t->at<u16>(496) = P(get_efc_setpos_no(mem<u16>(v4 + 184)));
        v7 = t->at<s16>(496);
        v23 = (s16)loword(mem<f32>(gc<u8>(0x8037C4D4) + 4 * (7 * v7))) ^ 0x80000000;
        t->at<f32>(256) = (f64)(s32)(((u32)(s64)(v23)) ^ 0x80000000);
        v24 = shiword(mem<f32>(gc<u8>(0x8037C4D4) + 4 * (7 * t->at<s16>(496)))) ^ 0x80000000;
        t->at<f32>(232) = (f64)(s32)(((u32)(s64)(v24)) ^ 0x80000000);
        ++t->at<u8>(24);
      }
      while ( 1 )
      {
        if ( t->at<u16>(266) )
        {
          kill_task(P(t));
          goto LABEL_13;
        }
        if ( t->at<s16>(272) >= 0 )
        {
          unit_matrix(P(&t->at<u8>(88)));
          v8 = game_rand();
          v10 = 360.0;
          t->at<u16>(244) = P(v8 % 360);
          v24 = (t->at<s16>(244) << 16) ^ 0x80000000;
          v23 = (s32)(((f64)(s32)(((u32)(s64)(v24)) ^ 0x80000000)) / v10);
          v11 = get_sin((s16)(u16)(s64)(v23));
          v12 = (f32)(t->at<f32>(256) * (f32)v11);
          v13 = game_rand();
          v14 = t->at<f32>(232);
          v15 = t->at<s16>(244) << 16;
          v28 = v15 ^ 0x80000000;
          v26 = (s32)v14;
          v27 = -(v13 % (s16)(s32)v14) ^ 0x80000000;
          v30 = (s32)(((f64)(s32)(((u32)(s64)(v28)) ^ 0x80000000)) / 360.0);
          v16 = (f32)((f64)(s32)(((u32)(s64)(v27)) ^ 0x80000000));
          v17 = get_cos(v30);
          trans_matrix((f32)(t->at<f32>(256) * (f32)v17), v16, v12, P(&t->at<u8>(88)));
          mul_matrix(P(t->at<u32>(184)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
          unit_vector3d(P(v22));
          rot_trans_vect(P(v22), P((u8*)v21), P(&t->at<u8>(88)));
          v18 = t->at<s16>(280);
          v31 = v18 ^ 0x80000000;
          make_eparts( t->at<u16>(272), v21[0], v21[1], v21[2], (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v31)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), nullptr, P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
        }
        if ( !t->at<u16>(270) )
          break;
        do_seq(P(&t->at<u8>(260)));
      }
      do_seq(P(&t->at<u8>(260)));
    }
  }
LABEL_13:
  return;
}

// 801B3554 eparts027_move__FP7task_st
void eparts027_move(task_st* t) {
    alignas(8) u8 frame_[200] = {};  // original stack layout
    VECTOR3D (&v25)[16] = *reinterpret_cast<VECTOR3D (*)[16]>(frame_ + 8);
    s64& v26 = *reinterpret_cast<s64*>(frame_ + 24);
    f64& v27 = *reinterpret_cast<f64*>(frame_ + 32);
    f64& v28 = *reinterpret_cast<f64*>(frame_ + 40);
    f64& v29 = *reinterpret_cast<f64*>(frame_ + 48);
    s32& v31 = *reinterpret_cast<s32*>(frame_ + 60);
    s32 result = 0;
    s32 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    s32 v13 = 0;
    f64 v14 = 0;
    u32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    f64 v19 = 0;
    f64 v20 = 0;
    f64 v21 = 0;
    s16 v22 = 0;
    s16 v23 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    v4 = (s8)t->at<u8>(24);
    if ( v4 == 1 )
    {
      do_seq2(P(&t->at<u8>(260)));
      if ( !t->at<u16>(266) )
      {
        t->at<f32>(48) = t->at<f32>(48) + t->at<f32>(232);
        unit_matrix(P(&t->at<u8>(88)));
        trans_matrix(t->at<f32>(332), t->at<f32>(336), t->at<f32>(340), P(&t->at<u8>(88)));
        mul_matrix(P(&t->at<u8>(136)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
        trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
        set_vector3d(P(v25), 0.0f, 0.0f, 0.0f);
        rot_trans_vect(P(v25), P(&t->at<u8>(216)), P(&t->at<u8>(88)));
        if ( t->at<f32>(220) >= (f64)0.0f )
        {
          v8 = game_rand();
          v9 = 1.0f;
          v10 = 0.2f;
          v27 = ((v8 % 360) << 16) ^ 0x80000000;
          v26 = (s32)(((f64)(s32)(((u32)(s64)(v27)) ^ 0x80000000)) / 360.0);
          t->at<u16>(242) = P(v26);
          t->at<f32>(228) = v9;
          t->at<f32>(232) = v10;
          t->at<f32>(236) = v9;
          ++t->at<u8>(24);
        }
        goto LABEL_17;
      }
      goto LABEL_12;
    }
    if ( v4 < 1 )
    {
      if ( v4 >= 0 )
      {
        t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803B6810))), t->at<u16>(40)));
        set_seq2(P(mem<u32>((u32)((gc<u8>(0x803B6810))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
        v5 = 2.0f;
        v6 = 0.0f;
        t->at<f32>(56) = t->at<f32>(56) * 2.0f;
        t->at<f32>(332) = t->at<f32>(44);
        t->at<f32>(336) = t->at<f32>(48);
        t->at<f32>(340) = t->at<f32>(52);
        t->at<f32>(44) = v6;
        t->at<f32>(48) = v6;
        t->at<f32>(52) = v6;
        t->at<f32>(232) = v5;
        t->at<u16>(244) = P((s16)game_rand() % 360);
        v26 = (game_rand() % 40) ^ 0x80000000;
        v27 = (s32)(f32)(0.8f + (f32)((f32)((f64)(s32)(((u32)(s64)(v26)) ^ 0x80000000)) / 100.0f));
        t->at<u16>(250) = P((u16)(s64)(v27));
        if ( (game_rand() & 1) != 0 )
        {
          v7 = t->at<s16>(250);
          v27 = v7 ^ 0x80000000;
          v26 = (s32)(f32)((f32)((f64)(s32)(((u32)(s64)(v27)) ^ 0x80000000)) * -1.0f);
          t->at<u16>(250) = P(v26);
        }
        unit_matrix(P(&t->at<u8>(88)));
        trans_matrix(t->at<f32>(332), t->at<f32>(336), t->at<f32>(340), P(&t->at<u8>(88)));
        mul_matrix(P(&t->at<u8>(136)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
        trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
        set_vector3d(P(v25), 0.0f, 0.0f, 0.0f);
        rot_trans_vect(P(v25), P(&t->at<u8>(216)), P(&t->at<u8>(88)));
        ++t->at<u8>(24);
      }
      goto LABEL_17;
    }
    if ( v4 < 3 )
    {
      do_seq2(P(&t->at<u8>(260)));
      if ( !t->at<u16>(266) )
      {
        v11 = get_sin(t->at<u16>(242));
        t->at<f32>(44) = ppc_fmadds(t->at<f32>(228), (f32)v11, t->at<f32>(44));
        v12 = get_cos(t->at<u16>(242));
        t->at<f32>(52) = ppc_fmadds(t->at<f32>(236), (f32)v12, t->at<f32>(52));
        t->at<f32>(48) = t->at<f32>(48) + t->at<f32>(232);
        unit_matrix(P(&t->at<u8>(88)));
        trans_matrix(t->at<f32>(332), t->at<f32>(336), t->at<f32>(340), P(&t->at<u8>(88)));
        mul_matrix(P(&t->at<u8>(136)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
        trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
        set_vector3d(P(v25), 0.0f, 0.0f, 0.0f);
        rot_trans_vect(P(v25), P(&t->at<u8>(216)), P(&t->at<u8>(88)));
        goto LABEL_17;
      }
LABEL_12:
      kill_task(P(t));
      goto LABEL_20;
    }
  }
LABEL_17:
  if ( t->at<u8>(24) )
  {
    result = t->at<u32>(196);
    if ( mem<u32>(result) )
    {
      v13 = 20 * t->at<s16>(496);
      v27 = t->at<s16>(272) ^ 0x80000000;
      v14 = (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v27)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56));
      v15 = set_rgba(P(mem<u32>((char*)(gc<u8>(0x803B6810)) + v13 + 4)), t->at<u16>(276));
      v16 = t->at<s16>(244);
      v17 = t->at<s16>(250);
      v29 = t->at<s16>(274) ^ 0x80000000;
      v18 = t->at<s16>(496);
      v28 = v16 ^ 0x80000000;
      v26 = (u32)(v17 ^ 0x80000000);
      v19 = t->at<f32>(216);
      v20 = t->at<f32>(220);
      v21 = t->at<f32>(224);
      v22 = mem<u16>((gc<u8>(0x803B6810)) + 2 * (10 * v18 + 1));
      v23 = t->at<u16>(270);
      v31 = (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v26)) ^ 0x80000000)) * (f32)((f32)((f64)(s32)(((u32)(s64)(v28)) ^ 0x80000000)) + (f32)((f32)((f64)(s32)(((u32)(s64)(v29)) ^ 0x80000000)) / 10.0f)))) / 360.0);
      disp_sprite3d2(v19, v20, v21, 0, v31, v22, v23, v14, v14, v15);
    }
  }
LABEL_20:
  return;
}

// 801B3A98 effect026_move__FP7task_st
void effect026_move(task_st* t) {
    s32 v3 = 0;
    s32 result = 0;
    s16 v6 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    f64 v16 = 0;
    f64 v17 = 0;
    f64 v18 = 0;

  v3 = t->at<u32>(200);
  if ( v3 && mem<u32>(t->at<u32>(196)) == 2 )
  {
    kill_task(P(t));
  }
  else
  {
    result = (s32)&g_frameCount;
    if ( !g_pauseCount )
    {
      if ( !t->at<u8>(24) )
      {
        set_seq(P((gc<u8>(0x803B6740))), P(&t->at<u8>(260)));
        t->at<u16>(496) = P(get_efc_setpos_no(mem<u16>(v3 + 184)));
        v13 = (s16)loword(mem<f32>(gc<u8>(0x8037C4D4) + 4 * (7 * t->at<s16>(496) + 1))) ^ 0x80000000;
        t->at<f32>(256) = (f64)(s32)(((u32)(s64)(v13)) ^ 0x80000000);
        v14 = shiword(mem<f32>(gc<u8>(0x8037C4D4) + 4 * (7 * t->at<s16>(496) + 1))) ^ 0x80000000;
        t->at<f32>(232) = (f64)(s32)(((u32)(s64)(v14)) ^ 0x80000000);
        ++t->at<u8>(24);
      }
      while ( 1 )
      {
        if ( t->at<u16>(266) )
        {
          kill_task(P(t));
          goto LABEL_17;
        }
        if ( t->at<s16>(272) >= 0 )
        {
          unit_matrix(P(&t->at<u8>(88)));
          if ( t->at<u16>(272) == 577 )
          {
            v6 = game_rand();
            v8 = 360.0;
            t->at<u16>(244) = P(v6 % 360);
            v15 = (t->at<s16>(244) << 16) ^ 0x80000000;
            v9 = get_sin((s32)(((f64)(s32)(((u32)(s64)(v15)) ^ 0x80000000)) / v8));
            v16 = (t->at<s16>(244) << 16) ^ 0x80000000;
            v10 = (f32)(t->at<f32>(256) * (f32)v9);
            v11 = get_cos((s32)(((f64)(s32)(((u32)(s64)(v16)) ^ 0x80000000)) / 360.0));
            trans_matrix((f32)(t->at<f32>(256) * (f32)v11), -t->at<f32>(232), v10, P(&t->at<u8>(88)));
          }
          else
          {
            v17 = t->at<s16>(274) ^ 0x80000000;
            trans_matrix( (f32)((f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f64)(s32)(t->at<s16>(278))), P(&t->at<u8>(88)));
          }
          scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
          mul_matrix(P(t->at<u32>(184)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
          v18 = t->at<s16>(280) ^ 0x80000000;
          make_eparts( t->at<u16>(272), 0.0f, 0.0f, 0.0f, (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v18)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(88)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
        }
        if ( !t->at<u16>(270) )
          break;
        do_seq(P(&t->at<u8>(260)));
      }
      do_seq(P(&t->at<u8>(260)));
    }
  }
LABEL_17:
  return;
}

// 801B3D9C eparts137_move__FP7task_st
void eparts137_move(task_st* t) {
    s32 result = 0;
    u32* v3 = nullptr;
    char* v4 = nullptr;

  result = (s32)&g_frameCount;
  if ( g_pauseCount )
    goto LABEL_9;
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803B6938))), t->at<u16>(40)));
      set_seq(P(mem<u32>((u32)((gc<u8>(0x803B6938))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    goto LABEL_9;
  }
  do_seq(P(&t->at<u8>(260)));
  if ( !t->at<u16>(266) )
  {
LABEL_9:
    if ( t->at<u8>(24) )
    {
      v4 = P((char*)(gc<u8>(0x803B6938)) + 20 * t->at<s16>(496));
      return disp_sprite3d2( t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 0, 0, mem<u16>(reinterpret_cast<u8*>(v4) + 2), t->at<u16>(270), 1.0f, 1.0f, P(mem<u32>(reinterpret_cast<u8*>(v4) + 4)));
    }
    return;
  }
  v3 = P(t->at<u32>(196));
  if ( v3 )
    mem<u32>(v3) = 1;
  return kill_task(P(t));
}

// 801B3EBC eparts136_move__FP7task_st
void eparts136_move(task_st* t) {
    s32 result = 0;
    u32 v5 = 0;
    s16* v6 = nullptr;
    u32* v7 = nullptr;
    f64 v9 = 0;
    f64 v10 = 0;
    s32 v11 = 0;
    s16* v13 = nullptr;
    f64 v14 = 0;
    s32 v15 = 0;
    u32* v16 = nullptr;
    s16* v17 = nullptr;
    s32 v18 = 0;
    f64 v20 = 0;
    f64 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    s16* v24 = nullptr;
    f64 v25 = 0;
    u32 v26 = 0;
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

  v5 = 392071423;
  v6 = P(&t->at<u8>(332));
  result = (s32)&g_frameCount;
  if ( g_pauseCount )
  {
LABEL_19:
    if ( t->at<u8>(24) )
    {
      v23 = 0;
      v24 = P(v6);
      do
      {
        result = mem<s16>(v24 + (4)) - 1;
        mem<s16>(v24 + (4)) = P(result);
        if ( (s16)result <= 0 )
        {
          v36 = t->at<s16>(272) ^ 0x80000000;
          v25 = (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v36)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56));
          v26 = set_rgba(v5, t->at<u16>(276));
          v38 = t->at<s16>(276) ^ 0x80000000;
          v37 = t->at<s16>(250) ^ 0x80000000;
          v34 = mem<s16>(v24 + (1)) ^ 0x80000000;
          v30 = mem<s16>(v24 + (3)) ^ 0x80000000;
          disp_sprite3d2( (f32)(t->at<f32>(44) + (f32)((f64)(s32)(((u32)(s64)(v34)) ^ 0x80000000))), (f32)(t->at<f32>(48) + (f32)((f64)(s32)(mem<s16>(v24 + (2))))), (f32)(t->at<f32>(52) + (f32)((f64)(s32)(((u32)(s64)(v30)) ^ 0x80000000))), 0, (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v37)) ^ 0x80000000)) * (f32)((f32)((f64)(s32)(t->at<s16>(244))) + (f32)((f32)((f64)(s32)(((u32)(s64)(v38)) ^ 0x80000000)) / 10.0f)))) / 360.0), mem<u16>((u32)((gc<u8>(0x803B6938))) + 2 * (10 * t->at<s16>(496) + 1)), t->at<u16>(270), v25, v25, v26);
        }
        ++v23;
        v24 += 5;
      }
      while ( v23 < 6 );
    }
    goto LABEL_24;
  }
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      v7 = P(t->at<u32>(200));
      t->at<u16>(248) = P(mem<u32>(v7));
      v9 = 100.0f;
      v10 = 50.0f;
      v29 = mem<u32>(v7 + (1)) ^ 0x80000000;
      t->at<f32>(232) = (f32)((f64)(s32)(((u32)(s64)(v29)) ^ 0x80000000)) / 100.0f;
      v31 = mem<u32>(v7 + (2)) ^ 0x80000000;
      t->at<f32>(252) = (f32)((f64)(s32)(((u32)(s64)(v31)) ^ 0x80000000)) / (f32)v9;
      t->at<f32>(256) = v10;
      v11 = game_rand();
      v13 = P(v6);
      v14 = 360.0;
      v15 = 0;
      t->at<u32>(32) = P(v11 % 60);
      t->at<u32>(36) = -1;
      do
      {
        v32 = ((game_rand() % 360) << 16) ^ 0x80000000;
        mem<s16>(v13) = P((s32)(((f64)(s32)(((u32)(s64)(v32)) ^ 0x80000000)) / v14));
        mem<s16>(v13 + (2)) = 0;
        mem<s16>(v13 + (1)) = 0;
        mem<s16>(v13 + (3)) = 0;
        ++v15;
        mem<s16>(v13 + (4)) = P((s16)game_rand() % 10);
        v13 += 5;
      }
      while ( v15 < 6 );
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803B6938))), t->at<u16>(40)));
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x803B6938))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    goto LABEL_19;
  }
  do_seq2(P(&t->at<u8>(260)));
  if ( !t->at<u16>(266) )
  {
    v17 = P(v6);
    v18 = 0;
    t->at<f32>(256) = t->at<f32>(256) + t->at<f32>(252);
    do
    {
      if ( mem<s16>(v17 + (4)) <= 0 )
      {
        mem<s16>(v17) += t->at<u16>(248);
        v33 = mem<s16>(v17 + (2)) ^ 0x80000000;
        mem<s16>(v17 + (2)) = P((s32)(f32)((f32)((f64)(s32)(((u32)(s64)(v33)) ^ 0x80000000)) + t->at<f32>(232)));
        v20 = get_sin(mem<s16>(v17));
        mem<s16>(v17 + (1)) = P((u32)(s32)(f32)(t->at<f32>(256) * (f32)v20) >> 16);
        v21 = get_cos(mem<s16>(v17));
        mem<s16>(v17 + (3)) = P((u32)(s32)(f32)(t->at<f32>(256) * (f32)v21) >> 16);
      }
      ++v18;
      v17 += 5;
    }
    while ( v18 < 6 );
    v22 = t->at<u32>(32);
    t->at<u32>(32) = P(v22 - 1);
    if ( v22 == 1 )
    {
      v35 = mem<s16>(v6 + (1)) ^ 0x80000000;
      make_eparts( 687, (f32)(t->at<f32>(44) + (f32)((f64)(s32)(((u32)(s64)(v35)) ^ 0x80000000))), (f32)(t->at<f32>(48) + (f32)((f64)(s32)(mem<s16>(v6 + (2))))), (f32)(t->at<f32>(52) + (f32)((f64)(s32)(mem<s16>(v6 + (3))))), t->at<f32>(56), nullptr, nullptr, nullptr, P(t));
      t->at<u32>(36) = 11;
    }
    result = t->at<u32>(36);
    if ( result != -1 )
    {
      t->at<u32>(36) = P(result - 1);
      result = 784138240;
      v5 = 784138239;
    }
    goto LABEL_19;
  }
  v16 = P(t->at<u32>(196));
  if ( v16 )
    mem<u32>(v16) = 1;
  kill_task(P(t));
LABEL_24:
  return;
}

// 801B43F4 effect027_move__FP7task_st
void effect027_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    f64 v5 = 0;
    s32 v6 = 0;
    u32* v7 = nullptr;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u32>(32) = 0;
      t->at<u32>(36) = 10;
      ++t->at<u8>(24);
    }
    result = t->at<u32>(32);
    t->at<u32>(32) = P(result + 1);
    if ( result + 1 >= 1 )
    {
      result = t->at<u32>(36);
      t->at<u32>(36) = P(result - 1);
      if ( result == 1 )
      {
        t->at<u32>(36) = 10;
        v8 = (game_rand() % 400) ^ 0x80000000;
        v9 = (s16)(s32)(f32)ppc_fmadds(1.0f, (f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)), 0.0f) ^ 0x80000000;
        t->at<u32>(332) = P((s16)(s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)) / 100.0f)) / 360.0));
        v3 = game_rand();
        v5 = 0.3;
        v10 = (v3 % -1600) ^ 0x80000000;
        t->at<u32>(336) = P((s16)(s32)(f32)ppc_fmadds(0.3f, (f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)), -1120.0f));
        v11 = t->at<u32>(336) ^ 0x80000000;
        v6 = (s32)(v5 * ((f64)(s32)(((u32)(s64)(v11)) ^ 0x80000000)));
        v13 = (s16)v6 ^ 0x80000000;
        v12 = (game_rand() % (s16)v6) ^ 0x80000000;
        t->at<u32>(340) = P((s16)(s32)(f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v13)) ^ 0x80000000)), 0.0f, (f32)(1.0f * (f32)((f64)(s32)(((u32)(s64)(v12)) ^ 0x80000000)))));
        t->at<u32>(200) = P(&t->at<u8>(332));
        make_eparts( 686, t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), t->at<f32>(56), nullptr, nullptr, P(t->at<u32>(200)), P(t));
      }
      if ( t->at<s32>(32) >= 120 )
      {
        v7 = P(t->at<u32>(196));
        if ( v7 )
          mem<u32>(v7) = 1;
        return kill_task(P(t));
      }
    }
  }
  return;
}

// 801B4678 eparts088_move__FP7task_st
void eparts088_move(task_st* t) {
    s32 result = 0;
    u32* v5 = nullptr;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    u32 v10 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    f64 v16 = 0;
    f64 v17 = 0;

  result = (s32)&g_frameCount;
  if ( g_pauseCount )
    goto LABEL_9;
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803B6C60))), t->at<u16>(40)));
      set_seq(P(mem<u32>((u32)((gc<u8>(0x803B6C60))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
      v13 = ((game_rand() % 360) << 16) ^ 0x80000000;
      t->at<u16>(242) = P((s32)(((f64)(s32)(((u32)(s64)(v13)) ^ 0x80000000)) / 360.0));
      v15 = rnd(500) ^ 0x80000000;
      t->at<f32>(44) = t->at<f32>(44) + (f32)((f64)(s32)(((u32)(s64)(v15)) ^ 0x80000000));
      result = rnd(500) ^ 0x80000000;
      t->at<f32>(48) = t->at<f32>(48) + (f32)((f64)(s32)(((u32)result) ^ 0x80000000));
    }
    goto LABEL_9;
  }
  do_seq(P(&t->at<u8>(260)));
  if ( !t->at<u16>(266) )
  {
LABEL_9:
    if ( t->at<u8>(24) )
    {
      v7 = 100.0f;
      t->at<f32>(48) = t->at<f32>(48) - 5.0f;
      v8 = t->at<f32>(56);
      v16 = t->at<s16>(272) ^ 0x80000000;
      v9 = (f32)((f32)((f64)(s32)(((u32)(s64)(v16)) ^ 0x80000000)) / (f32)v7);
      v10 = set_rgba(mem<u32>((u32)((gc<u8>(0x803B6C60))) + 4 * (5 * t->at<s16>(496) + 1)), t->at<u16>(278));
      v14 = (t->at<s16>(242) << 16) ^ 0x80000000;
      v17 = t->at<s16>(274) ^ 0x80000000;
      disp_sprite3d2( t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), (s32)(f32)((f32)(-2000.0f * (f32)v9) * (f32)v8), (s32)(((f64)(s32)(((u32)(s64)(v14)) ^ 0x80000000)) / 360.0), t->at<u16>(280) + mem<u16>((u32)((gc<u8>(0x803B6C60))) + 2 * (10 * t->at<s16>(496) + 1)), t->at<u16>(270), (f32)((f32)v9 * (f32)v8), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000)) / 100.0f) * (f32)v8), v10);
    }
    goto LABEL_11;
  }
  v5 = P(t->at<u32>(196));
  if ( v5 )
    mem<u32>(v5) = 1;
  kill_task(P(t));
LABEL_11:
  return;
}

// 801B4948 effect028_move__FP7task_st
void effect028_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    u32* v4 = nullptr;
    s32 v5 = 0;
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
      set_seq(P((gc<u8>(0x803B6960))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
      t->at<u32>(32) = 0;
      t->at<u32>(332) = 0;
    }
    while ( !t->at<u16>(266) )
    {
      v5 = t->at<s16>(272);
      if ( (v5 & 0x8000u) == 0 )
      {
        if ( v5 < 2574 )
        {
          if ( v5 >= 550 )
          {
            if ( v5 == 2569 )
            {
              mem<f32>(gc<u8>(0x803B6C78)) = t->at<f32>(44);
              mem<f32>(gc<u8>(0x803B6C7C)) = t->at<f32>(48);
              mem<f32>(gc<u8>(0x803B6C80)) = t->at<f32>(52);
              mem<s32>(gc<u8>(0x803B6C8C)) = P(mem<u32>(v3 + 164) + t->at<u32>(332));
              t->at<u32>(332) += make_ray02(P((gc<u8>(0x803B6C74))), P(t));
            }
            else if ( v5 == 2570 )
            {
              mem<f32>(gc<u8>(0x803B6CC4)) = t->at<f32>(44);
              mem<f32>(gc<u8>(0x803B6CC8)) = t->at<f32>(48);
              mem<f32>(gc<u8>(0x803B6CCC)) = t->at<f32>(52);
              mem<s32>(gc<u8>(0x803B6CD8)) = P(mem<u32>(v3 + 164) + t->at<u32>(332));
              t->at<u32>(332) += make_ray02(P((gc<u8>(0x803B6CC0))), P(t));
            }
            else
            {
              v7 = t->at<s16>(280) ^ 0x80000000;
              v9 = t->at<s16>(276) ^ 0x80000000;
              v11 = t->at<s16>(274) ^ 0x80000000;
              make_eparts( v5, (f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v11)) ^ 0x80000000)), t->at<f32>(56), t->at<f32>(44)), (f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)), t->at<f32>(56), t->at<f32>(48)), (f32)ppc_fmadds((f32)((f64)(s32)(t->at<s16>(278))), t->at<f32>(56), t->at<f32>(52)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P(t->at<u32>(200)), P(t));
            }
          }
          else
          {
            v10 = t->at<s16>(280) ^ 0x80000000;
            v8 = t->at<s16>(276) ^ 0x80000000;
            v6 = t->at<s16>(274) ^ 0x80000000;
            make_efc( v5, P(t->at<u32>(184)), 0, P(t->at<u32>(200)), P((s32)t), (f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)), t->at<f32>(56), t->at<f32>(44)), (f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)), t->at<f32>(56), t->at<f32>(48)), (f32)ppc_fmadds((f32)((f64)(s32)(t->at<s16>(278))), t->at<f32>(56), t->at<f32>(52)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)));
          }
        }
        else
        {
          unit_matrix(P(&t->at<u8>(88)));
          make_particle( t->at<u16>(272), t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 1.0f, P(&t->at<u8>(88)), nullptr, nullptr, P(t));
        }
      }
      if ( !t->at<u16>(270) )
        return do_seq(P(&t->at<u8>(260)));
      do_seq(P(&t->at<u8>(260)));
    }
    v4 = P(t->at<u32>(196));
    if ( v4 )
      mem<u32>(v4) = 1;
    return kill_task(P(t));
  }
  return;
}

// 801B4C4C effect029_move__FP7task_st
void effect029_move(task_st* t) {
    alignas(8) u8 frame_[200] = {};  // original stack layout
    VECTOR3D (&v18)[16] = *reinterpret_cast<VECTOR3D (*)[16]>(frame_ + 8);
    f64& v19 = *reinterpret_cast<f64*>(frame_ + 24);
    f64& v20 = *reinterpret_cast<f64*>(frame_ + 32);
    s64& v21 = *reinterpret_cast<s64*>(frame_ + 40);
    f64& v22 = *reinterpret_cast<f64*>(frame_ + 48);
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    u32* v9 = nullptr;
    s16 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    f64 v16 = 0;
    s32 v17 = 0;

  v3 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    v4 = (s8)t->at<u8>(24);
    if ( v4 == 2 )
    {
      v5 = t->at<u32>(36);
      t->at<u32>(36) = P(v5 - 1);
      if ( !v5 )
      {
        t->at<u32>(36) = 8;
        unit_matrix(P(&t->at<u8>(88)));
        rot_z_matrix(0x4000, P(&t->at<u8>(88)));
        set_vector3d(P(v18), 80.92f, -884.93f, -498.47f);
        rot_trans_vect(P(v18), P(&t->at<u8>(216)), P(&t->at<u8>(136)));
        make_particle( 2574, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), 1.0f, P(&t->at<u8>(88)), nullptr, nullptr, P(t));
      }
      v6 = t->at<u32>(32);
      t->at<u32>(32) = P(v6 - 1);
      if ( !v6 )
        ++t->at<u8>(24);
    }
    else if ( v4 >= 2 )
    {
      if ( v4 < 4 )
      {
        v7 = t->at<u32>(36);
        t->at<u32>(36) = P(v7 - 1);
        if ( !v7 )
        {
          t->at<u32>(36) = 8;
          unit_matrix(P(&t->at<u8>(88)));
          rot_z_matrix(0x4000, P(&t->at<u8>(88)));
          set_vector3d(P(v18), 80.92f, -884.93f, -498.47f);
          rot_trans_vect(P(v18), P(&t->at<u8>(216)), P(&t->at<u8>(136)));
          make_particle( 2585, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), 1.0f, P(&t->at<u8>(88)), nullptr, nullptr, P(t));
        }
        v8 = t->at<u32>(32);
        t->at<u32>(32) = P(v8 - 1);
        if ( !v8 )
          ++t->at<u8>(24);
      }
    }
    else if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803B6D10))), P(&t->at<u8>(260)));
      t->at<u32>(36) = P(game_rand() % 3 + 3);
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        switch ( result )
        {
          case 2564:
            if ( !G<u8>(0x805ABE60) )
            {
              { u64 id_ = name2id("RXHT_01E"); v10 = (u32)id_; }
              mem<s16>(gc<u8>(0x803B6DE4)) = P(v10);
              G<u8>(0x805ABE60) = 1;
            }
            set_vector3d(P(v18), 53.92f, -884.93f, -398.47f);
            rot_trans_vect(P(v18), P(&t->at<u8>(216)), P(&t->at<u8>(136)));
            mem<f32>(gc<u8>(0x803B6DB4)) = t->at<f32>(216);
            mem<f32>(gc<u8>(0x803B6DB8)) = t->at<f32>(220);
            mem<f32>(gc<u8>(0x803B6DBC)) = t->at<f32>(224);
            mem<f32>(gc<u8>(0x803B6DC0)) = mem<f32>(v3);
            mem<f32>(gc<u8>(0x803B6DC4)) = mem<f32>(v3 + 4);
            mem<f32>(gc<u8>(0x803B6DC8)) = mem<f32>(v3 + 8);
            mem<s32>(gc<u8>(0x803B6DF4)) = P(mem<u32>(v3 + 164) + 12800);
            result = make_beam00(P((gc<u8>(0x803B6DB0))), P(t));
            break;
          case 2574:
            result = 62;
            t->at<u32>(32) = 62;
            t->at<u8>(24) = 2;
            break;
          case 2585:
            result = 62;
            t->at<u32>(32) = 62;
            t->at<u8>(24) = 3;
            break;
          default:
            if ( (u16)(result - 652) <= 1u || result == 661 || result == 669 )
            {
              unit_matrix(P(&t->at<u8>(88)));
              rot_z_matrix(0x4000, P(&t->at<u8>(88)));
              set_vector3d(P(v18), 80.92f, -884.93f, -498.47f);
              rot_trans_vect(P(v18), P(&t->at<u8>(216)), P(&t->at<u8>(136)));
              v11 = t->at<s16>(272);
              v12 = t->at<s16>(274);
              v22 = t->at<s16>(278) ^ 0x80000000;
              v13 = t->at<s16>(276);
              v19 = v11 ^ 0x80000000;
              v14 = t->at<f32>(56);
              v15 = t->at<f32>(216);
              v20 = v12 ^ 0x80000000;
              v16 = t->at<f32>(220);
              v21 = (u32)(v13 ^ 0x80000000);
              make_eparts( t->at<u16>(270), (f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v19)) ^ 0x80000000)), (f32)v14, (f32)v15), (f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v20)) ^ 0x80000000)), (f32)v14, (f32)v16), (f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v21)) ^ 0x80000000)), (f32)v14, t->at<f32>(224)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v22)) ^ 0x80000000)) / 100.0f) * (f32)v14), nullptr, nullptr, nullptr, P(t));
            }
            else if ( result == 31 )
            {
              v17 = t->at<s16>(278);
              v22 = v17 ^ 0x80000000;
              result = make_efc( 31, 0, 0, 0, P((s32)t), mem<f32>(v3), mem<f32>(v3 + 4), mem<f32>(v3 + 8), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v22)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)));
            }
            break;
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    v9 = P(t->at<u32>(196));
    if ( v9 )
      mem<u32>(v9) = 1;
    return kill_task(P(t));
  }
  return;
}

// 801B50DC eparts095_move__FP7task_st
void eparts095_move(task_st* t) {
    s32 result = 0;
    u32* v4 = nullptr;
    s32 v5 = 0;
    s16 v6 = 0;
    f64 v7 = 0;
    u32 v8 = 0;
    f64 v10 = 0;

  result = (s32)&g_frameCount;
  if ( g_pauseCount )
    goto LABEL_9;
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803B7128))), t->at<u16>(40)));
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x803B7128))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(284)));
      ++t->at<u8>(24);
    }
    goto LABEL_9;
  }
  do_seq2(P(&t->at<u8>(284)));
  if ( !t->at<u16>(290) )
  {
LABEL_9:
    if ( t->at<u8>(24) )
    {
      v5 = t->at<s16>(292);
      v6 = 0;
      if ( v5 < 5 || v5 > 43 )
        v6 = (s16)game_rand() % 100;
      v10 = t->at<s16>(296) ^ 0x80000000;
      v7 = (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56));
      v8 = set_rgba(mem<u32>((u32)((gc<u8>(0x803B7128))) + 4 * (5 * t->at<s16>(496) + 1)), t->at<u16>(298) + v6);
      disp_sprite3d2( t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 0, 0, mem<u16>((u32)((gc<u8>(0x803B7128))) + 2 * (10 * t->at<s16>(496) + 1)), t->at<u16>(294), v7, v7, v8);
    }
    goto LABEL_14;
  }
  v4 = P(t->at<u32>(196));
  if ( v4 )
    mem<u32>(v4) = 1;
  kill_task(P(t));
LABEL_14:
  return;
}

// 801B52A4 eparts094_move__FP7task_st
void eparts094_move(task_st* t) {
    s32 result = 0;
    u32* v4 = nullptr;
    s32 v5 = 0;
    s16 v6 = 0;
    f64 v7 = 0;
    u32 v8 = 0;
    f64 v10 = 0;

  result = (s32)&g_frameCount;
  if ( g_pauseCount )
    goto LABEL_9;
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803B7128))), t->at<u16>(40)));
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x803B7128))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(284)));
      ++t->at<u8>(24);
    }
    goto LABEL_9;
  }
  do_seq2(P(&t->at<u8>(284)));
  if ( !t->at<u16>(290) )
  {
LABEL_9:
    if ( t->at<u8>(24) )
    {
      v5 = t->at<s16>(292);
      v6 = 0;
      if ( v5 < 5 || v5 > 43 )
        v6 = (s16)game_rand() % 100;
      v10 = t->at<s16>(296) ^ 0x80000000;
      v7 = (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56));
      v8 = set_rgba(mem<u32>((u32)((gc<u8>(0x803B7128))) + 4 * (5 * t->at<s16>(496) + 1)), t->at<u16>(298) + v6);
      disp_sprite3d2( t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 0, 0, mem<u16>((u32)((gc<u8>(0x803B7128))) + 2 * (10 * t->at<s16>(496) + 1)), t->at<u16>(294), v7, v7, v8);
    }
    goto LABEL_14;
  }
  v4 = P(t->at<u32>(196));
  if ( v4 )
    mem<u32>(v4) = 1;
  kill_task(P(t));
LABEL_14:
  return;
}

// 801B546C eparts093_move__FP7task_st
void eparts093_move(task_st* t) {
    s32 result = 0;
    u32* v4 = nullptr;
    f64 v5 = 0;
    u32 v6 = 0;
    f64 v8 = 0;

  result = (s32)&g_frameCount;
  if ( g_pauseCount )
    goto LABEL_9;
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803B7128))), t->at<u16>(40)));
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x803B7128))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(284)));
      ++t->at<u8>(24);
    }
    goto LABEL_9;
  }
  do_seq2(P(&t->at<u8>(284)));
  if ( !t->at<u16>(290) )
  {
LABEL_9:
    if ( t->at<u8>(24) )
    {
      v5 = t->at<f32>(56);
      v6 = set_rgba(mem<u32>((u32)((gc<u8>(0x803B7128))) + 4 * (5 * t->at<s16>(496) + 1)), t->at<u16>(300));
      v8 = t->at<s16>(296) ^ 0x80000000;
      disp_sprite3d2( t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 0, 0, mem<u16>((u32)((gc<u8>(0x803B7128))) + 2 * (10 * t->at<s16>(496) + 1)), t->at<u16>(294), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)) / 100.0f) * (f32)v5), (f32)((f32)((f32)((f64)(s32)(t->at<s16>(298))) / 100.0f) * (f32)v5), v6);
    }
    goto LABEL_11;
  }
  v4 = P(t->at<u32>(196));
  if ( v4 )
    mem<u32>(v4) = 1;
  kill_task(P(t));
LABEL_11:
  return;
}

// 801B5604 eparts092_move__FP7task_st
void eparts092_move(task_st* t) {
    s32 result = 0;
    u32* v4 = nullptr;
    s16 v5 = 0;
    s32 v6 = 0;
    f64 v7 = 0;
    s16 v8 = 0;
    s32 v9 = 0;
    u32 v10 = 0;
    f64 v12 = 0;
    f64 v13 = 0;

  result = (s32)&g_frameCount;
  if ( g_pauseCount )
    goto LABEL_9;
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803B7128))), t->at<u16>(40)));
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x803B7128))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(284)));
      ++t->at<u8>(24);
    }
    goto LABEL_9;
  }
  do_seq2(P(&t->at<u8>(284)));
  if ( !t->at<u16>(290) )
  {
LABEL_9:
    if ( t->at<u8>(24) )
    {
      v5 = game_rand() % 250;
      v6 = game_rand();
      v7 = t->at<f32>(56);
      v8 = t->at<u16>(300) - v5;
      v12 = ((v6 % 360) << 16) ^ 0x80000000;
      v9 = (s32)(((f64)(s32)(((u32)(s64)(v12)) ^ 0x80000000)) / 360.0);
      v10 = set_rgba(mem<u32>((u32)((gc<u8>(0x803B7128))) + 4 * (5 * t->at<s16>(496) + 1)), v8);
      v13 = t->at<s16>(296) ^ 0x80000000;
      disp_sprite3d2( t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 0, v9, mem<u16>((u32)((gc<u8>(0x803B7128))) + 2 * (10 * t->at<s16>(496) + 1)), t->at<u16>(294), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v13)) ^ 0x80000000)) / 100.0f) * (f32)v7), (f32)((f32)((f32)((f64)(s32)(t->at<s16>(298))) / 100.0f) * (f32)v7), v10);
    }
    goto LABEL_11;
  }
  v4 = P(t->at<u32>(196));
  if ( v4 )
    mem<u32>(v4) = 1;
  kill_task(P(t));
LABEL_11:
  return;
}

// 801B5830 eparts091_move__FP7task_st
void eparts091_move(task_st* t) {
    s32 result = 0;
    u32* v3 = nullptr;
    u32 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;

  result = (s32)&g_frameCount;
  if ( g_pauseCount )
    goto LABEL_9;
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803B7128))), t->at<u16>(40)));
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x803B7128))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    goto LABEL_9;
  }
  do_seq2(P(&t->at<u8>(260)));
  if ( !t->at<u16>(266) )
  {
LABEL_9:
    if ( t->at<u8>(24) )
    {
      unit_matrix(P(&t->at<u8>(136)));
      v5 = t->at<s16>(278) ^ 0x80000000;
      trans_matrix( t->at<f32>(44), (f32)(t->at<f32>(48) + (f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000))), t->at<f32>(52), P(&t->at<u8>(136)));
      unit_matrix(P(&t->at<u8>(88)));
      v6 = t->at<s16>(270) ^ 0x80000000;
      scale_matrix( (f32)((f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) / 100.0f), (f32)((f32)((f64)(s32)(t->at<s16>(272))) / 100.0f), (f32)((f32)((f64)(s32)(t->at<s16>(274))) / 100.0f), P(&t->at<u8>(88)));
      mul_matrix(P(&t->at<u8>(136)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
      v4 = set_rgba(mem<u32>((u32)((gc<u8>(0x803B7128))) + 4 * (5 * t->at<s16>(496) + 1)), t->at<u16>(276));
      { disp_mdl2_custom( P(&t->at<u8>(88)), mem<u16>((u32)((gc<u8>(0x803B7128))) + 2 * (10 * t->at<s16>(496) + 1)), 0, v4, 3, 0.0f, 0.0f, 0); return; }
    }
    return;
  }
  v3 = P(t->at<u32>(196));
  if ( v3 )
    mem<u32>(v3) = 1;
  return kill_task(P(t));
}

// 801B5A28 effect030_move__FP7task_st
void effect030_move(task_st* t) {
    alignas(8) u8 frame_[168] = {};  // original stack layout
    f32 (&v17)[3] = *reinterpret_cast<f32 (*)[3]>(frame_ + 8);
    VECTOR3D (&v18)[12] = *reinterpret_cast<VECTOR3D (*)[12]>(frame_ + 20);
    f64& v19 = *reinterpret_cast<f64*>(frame_ + 32);
    s64& v20 = *reinterpret_cast<s64*>(frame_ + 40);
    s64& v21 = *reinterpret_cast<s64*>(frame_ + 48);
    f64& v22 = *reinterpret_cast<f64*>(frame_ + 56);
    s32 result = 0;
    u32* v3 = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    u32 v13 = 0;
    s32 v14 = 0;
    f64 v15 = 0;
    u8* v16 = nullptr;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      if ( g_gameMode == 7 )
      {
        set_seq3(P((gc<u8>(0x803B6EA8))), P(&t->at<u8>(260)));
        unit_matrix(P(&t->at<u8>(88)));
        trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
        t->at<u32>(184) = P(&t->at<u8>(88));
      }
      else
      {
        set_seq3(P((gc<u8>(0x803B6DF8))), P(&t->at<u8>(260)));
        unit_vector3d(P(v18));
        rot_trans_vect(P(v18), P((u8*)v17), P(t->at<u32>(184)));
        t->at<f32>(44) = v17[0];
        t->at<f32>(48) = v17[1];
        t->at<f32>(52) = v17[2];
      }
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        v4 = t->at<s16>(282);
        if ( (u16)v4 )
        {
          if ( v4 == 16 )
          {
            Se_On(0, t->at<s16>(270), 0);
          }
          else
          {
            v11 = t->at<s16>(272);
            v12 = t->at<s16>(274);
            v19 = t->at<s16>(278) ^ 0x80000000;
            v13 = v12 ^ 0x80000000;
            v14 = t->at<s16>(276);
            v22 = v11 ^ 0x80000000;
            v15 = t->at<f32>(56);
            v16 = P(t->at<u32>(184));
            v21 = (u32)(v13);
            v20 = (u32)(v14 ^ 0x80000000);
            make_eparts( result, (f32)((f32)((f64)(s32)(((u32)(s64)(v22)) ^ 0x80000000)) * (f32)v15), (f32)((f32)((f64)(s32)(((u32)(s64)(v21)) ^ 0x80000000)) * (f32)v15), (f32)((f32)((f64)(s32)(((u32)(s64)(v20)) ^ 0x80000000)) * (f32)v15), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v19)) ^ 0x80000000)) / 100.0f) * (f32)v15), P(v16), nullptr, nullptr, P(t));
          }
        }
        else
        {
          v5 = t->at<s16>(272);
          v6 = t->at<s16>(274);
          v22 = t->at<s16>(278) ^ 0x80000000;
          v7 = t->at<s16>(276);
          v19 = v5 ^ 0x80000000;
          v8 = t->at<f32>(56);
          v20 = v6 ^ 0x80000000;
          v9 = t->at<f32>(44);
          v10 = (f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v20)) ^ 0x80000000)), (f32)v8, t->at<f32>(48));
          v21 = (u32)(v7 ^ 0x80000000);
          make_eparts( result, (f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v19)) ^ 0x80000000)), (f32)v8, (f32)v9), v10, (f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v21)) ^ 0x80000000)), (f32)v8, t->at<f32>(52)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v22)) ^ 0x80000000)) / 100.0f) * (f32)v8), nullptr, nullptr, nullptr, P(t));
        }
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

// 801B5CC0 eparts096_move__FP7task_st
void eparts096_move(task_st* t) {
    s32 v1 = 0;
    s32 v2 = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    s32 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    s32 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;

  v1 = t->at<s16>(40);
  v2 = t->at<u32>(12);
  if ( v1 == 648 )
  {
    if ( !t->at<u8>(24) )
    {
      v5 = mem<s16>(v2 + 40);
      if ( v5 == 176 )
      {
        v7 = 1.0f;
        t->at<f32>(60) = 0.3f;
        t->at<f32>(488) = v7;
        t->at<u32>(484) = 17;
        t->at<u32>(480) = 16843263;
        t->at<u32>(476) = 838861055;
        t->at<u32>(472) = 255;
        t->at<u32>(468) = 255;
      }
      else if ( v5 == 31 )
      {
        v6 = 1.0f;
        t->at<f32>(60) = 0.3f;
        t->at<f32>(488) = v6;
        t->at<u32>(484) = 17;
        t->at<u32>(480) = 16843263;
        t->at<u32>(476) = 842150655;
        t->at<u32>(472) = 255;
        t->at<u32>(468) = 255;
      }
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x803B7670)))); return; }
  }
  if ( v1 < 648 )
  {
    if ( v1 == 646 )
    {
      if ( !t->at<u8>(24) )
      {
        v3 = 1.0f;
        t->at<f32>(60) = 0.3f;
        t->at<f32>(488) = v3;
        t->at<u32>(484) = 20;
        t->at<u32>(480) = -15105;
        t->at<u32>(476) = 255;
        t->at<u32>(472) = 255;
        t->at<u32>(468) = 255;
      }
    }
    else
    {
      if ( v1 < 646 )
        return;
      if ( !t->at<u8>(24) )
      {
        v4 = 0.8f;
        t->at<f32>(60) = 0.3f;
        t->at<f32>(488) = v4;
        t->at<u32>(484) = 20;
        t->at<u32>(480) = 255;
        t->at<u32>(476) = 255;
        t->at<u32>(472) = 255;
        t->at<u32>(468) = -1768515841;
      }
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x803B7670)))); return; }
  }
  if ( v1 < 650 )
  {
    if ( !t->at<u8>(24) )
    {
      v8 = mem<s16>(v2 + 40);
      if ( v8 == 176 )
      {
        v10 = 1.0f;
        t->at<f32>(60) = 0.3f;
        t->at<f32>(488) = v10;
        t->at<u32>(484) = 20;
        t->at<u32>(480) = -65281;
        t->at<u32>(476) = -929693441;
        t->at<u32>(472) = 255;
        t->at<u32>(468) = 255;
      }
      else if ( v8 == 31 )
      {
        v9 = 1.0f;
        t->at<f32>(60) = 0.3f;
        t->at<f32>(488) = v9;
        t->at<u32>(484) = 20;
        t->at<u32>(480) = -1;
        t->at<u32>(476) = -40705;
        t->at<u32>(472) = 255;
        t->at<u32>(468) = 255;
      }
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x803B7670)))); return; }
  }
  return;
}

// 801B5F08 effect031_move__FP7task_st
void effect031_move(task_st* t) {
    s32 result = 0;
    s32 v4 = 0;
    u32* v5 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      v4 = t->at<s16>(40);
      if ( v4 == 176 )
      {
        set_seq3(P((gc<u8>(0x803B7370))), P(&t->at<u8>(260)));
      }
      else if ( v4 == 31 )
      {
        set_seq3(P((gc<u8>(0x803B7190))), P(&t->at<u8>(260)));
      }
      v12 = t->at<s16>(278) ^ 0x80000000;
      t->at<f32>(60) = (f32)((f64)(s32)(((u32)(s64)(v12)) ^ 0x80000000)) / 100.0f;
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        v6 = t->at<s16>(40);
        if ( v6 == 176 )
        {
          make_eparts( result, t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), t->at<f32>(56), nullptr, nullptr, nullptr, P(t));
        }
        else if ( v6 == 31 )
        {
          v7 = t->at<s16>(282);
          if ( (u16)v7 )
          {
            v13 = (3276800 * v7) ^ 0x80000000;
            t->at<u16>(242) = P((s32)(((f64)(s32)(((u32)(s64)(v13)) ^ 0x80000000)) / 360.0));
            v14 = (game_rand() % 400 + 400) ^ 0x80000000;
            t->at<f32>(256) = (f64)(s32)(((u32)(s64)(v14)) ^ 0x80000000);
          }
          v8 = get_sin(t->at<u16>(242));
          v9 = (f32)ppc_fmadds(t->at<f32>(256), (f32)v8, t->at<f32>(48));
          v10 = get_cos(t->at<u16>(242));
          make_eparts( t->at<u16>(270), (f32)ppc_fmadds(t->at<f32>(256), (f32)v10, t->at<f32>(44)), v9, t->at<f32>(52), t->at<f32>(56), nullptr, nullptr, nullptr, P(t));
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        goto LABEL_21;
    }
    v5 = P(t->at<u32>(196));
    if ( v5 )
      mem<u32>(v5) = 1;
    kill_task(P(t));
  }
LABEL_21:
  return;
}

// 801B6150 eparts021_move__FP7task_st
void eparts021_move(task_st* t) {
  if ( !t->at<u8>(24) )
    t->at<u16>(42) |= 2u;
  { mdl_type01_move(P(t), P((gc<u8>(0x803B7970)))); return; }
}

// 801B6190 eparts396_move__FP7task_st
void eparts396_move(task_st* t) {
  if ( !t->at<u8>(24) )
    t->at<u16>(42) |= 2u;
  { mdl_type01_move(P(t), P((gc<u8>(0x803B7970)))); return; }
}

// 801B61D0 eparts101_move__FP7task_st
void eparts101_move(task_st* t) {
    alignas(8) u8 frame_[80] = {};  // original stack layout
    f32 (&v15)[4] = *reinterpret_cast<f32 (*)[4]>(frame_ + 8);
    f64& v16 = *reinterpret_cast<f64*>(frame_ + 24);
    f64& v17 = *reinterpret_cast<f64*>(frame_ + 32);
    s64& v18 = *reinterpret_cast<s64*>(frame_ + 40);
    s32 result = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    s32 v6 = 0;
    f64 v7 = 0;
    u32* v8 = nullptr;
    s32 v9 = 0;
    f64 v10 = 0;
    u32 v11 = 0;
    u32 v12 = 0;
    s32 v13 = 0;

  result = (s32)&g_frameCount;
  if ( g_pauseCount )
    goto LABEL_11;
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((gc<u8>(0x803B7970))), t->at<u16>(40)));
      t->at<u16>(244) = P(game_rand() % 360);
      v16 = (game_rand() % 40) ^ 0x80000000;
      v17 = (s32)(f32)(0.8f + (f32)((f32)((f64)(s32)(((u32)(s64)(v16)) ^ 0x80000000)) / 100.0f));
      t->at<u16>(250) = P((u16)(s64)(v17));
      t->at<u16>(242) = P(mem<u16>(t->at<u32>(200)));
      v4 = get_cos(t->at<u16>(242));
      t->at<f32>(228) = (f32)(80.0f * t->at<f32>(56)) * (f32)v4;
      v5 = get_sin(t->at<u16>(242));
      t->at<f32>(236) = (f32)(80.0f * t->at<f32>(56)) * (f32)v5;
      if ( (game_rand() & 1) != 0 )
      {
        v6 = t->at<s16>(250);
        v17 = v6 ^ 0x80000000;
        v16 = (s32)(f32)((f32)((f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000)) * -1.0f);
        t->at<u16>(250) = P((u16)(s64)(v16));
      }
      set_seq2(P(mem<u32>(gc<u8>(0x803B7970) + 1 * (20 * t->at<s16>(496) + 8))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    goto LABEL_11;
  }
  v7 = 0.95f;
  t->at<f32>(44) = t->at<f32>(44) + t->at<f32>(228);
  t->at<f32>(52) = t->at<f32>(52) + t->at<f32>(236);
  t->at<f32>(228) = t->at<f32>(228) * (f32)v7;
  t->at<f32>(236) = t->at<f32>(236) * (f32)v7;
  do_seq2(P(&t->at<u8>(260)));
  if ( !t->at<u16>(266) )
  {
LABEL_11:
    if ( t->at<u8>(24) )
    {
      v9 = t->at<s16>(274);
      v17 = v9 ^ 0x80000000;
      set_vector3d( P((u8*)v15), t->at<f32>(44), (f32)ppc_fnmsubs((f32)(100.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000)) / 100.0f)), t->at<f32>(56), t->at<f32>(48)), t->at<f32>(52));
      rot_trans_vect(P((u8*)v15), P((u8*)v15), P(&t->at<u8>(136)));
      v10 = t->at<f32>(56);
      v11 = set_rgba(P(mem<u32>(gc<u8>(0x803B7970) + 1 * (20 * t->at<s16>(496) + 4))), t->at<u16>(278));
      v12 = t->at<s16>(274) ^ 0x80000000;
      v16 = t->at<s16>(272) ^ 0x80000000;
      v13 = t->at<s16>(496);
      v18 = (u32)(v12);
      disp_sprite3d2( v15[0], v15[1], v15[2], 0, 0, mem<u16>(gc<u8>(0x803B7970) + 1 * (20 * v13 + 2)), t->at<u16>(270), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v16)) ^ 0x80000000)) / 100.0f) * (f32)v10), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v18)) ^ 0x80000000)) / 100.0f) * (f32)v10), v11);
    }
    goto LABEL_13;
  }
  v8 = P(t->at<u32>(196));
  if ( v8 )
    mem<u32>(v8) = 1;
  kill_task(P(t));
LABEL_13:
  return;
}

// 801B6510 effect032_move__FP7task_st
void effect032_move(task_st* t) {
    s32 v1 = 0;
    u8* v5 = nullptr;
    s32 result = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    u32* v9 = nullptr;
    s32 v10 = 0;
    u8* v11 = nullptr;
    s32 v13 = 0;
    f64 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    u32 v18 = 0;
    f64 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;
    s32 v22 = 0;
    f64 v23 = 0;
    s64 v28 = 0;
    s64 v29 = 0;
    s64 v30 = 0;
    f64 v31 = 0;

  v5 = P(&t->at<u8>(332));
  result = (s32)mem<u32>(gc<u8>(0x80273438));
  if ( g_pauseCount )
    goto LABEL_35;
  v7 = t->at<s16>(40);
  switch ( v7 )
  {
    case 32:
      v1 = 0;
      break;
    case 142:
      v1 = 1;
      break;
    case 498:
      v1 = 2;
      break;
  }
  if ( !t->at<u8>(24) )
  {
    set_seq3(P((u8*)mem<u32>(gc<u8>(0x80273434) + 4 * (v1))), P(&t->at<u8>(260)));
    ++t->at<u8>(24);
  }
  v8 = v1;
  while ( !t->at<u16>(266) )
  {
    do_seq3(P(&t->at<u8>(260)));
    if ( t->at<s16>(270) >= 0 )
    {
      if ( t->at<u16>(40) == 142 )
      {
        unit_matrix(P(&t->at<u8>(136)));
        unit_vector3d(P(&t->at<u8>(216)));
        rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(t->at<u32>(184)));
        trans_matrix2(t->at<f32>(216), -10.0f, t->at<f32>(224), P(&t->at<u8>(136)));
        scale_matrix(1.0f, 0.01f, 1.0f, P(&t->at<u8>(136)));
      }
      result = t->at<s16>(270);
      if ( result == 827 )
        goto LABEL_32;
      if ( result < 827 )
      {
        if ( result == 651 || result > 825 )
        {
          v10 = mem<u32>(gc<u8>(0x80273428) + 4 * (v8));
          v11 = P(v5);
          v13 = 0;
          v14 = 100.0f;
          while ( v13 < v10 )
          {
            if ( v13 )
            {
              v28 = v13 ^ 0x80000000;
              v29 = (s32)((f32)(65536.0f * (f32)(22.5f * (f32)((f64)(s32)(((u32)(s64)(v28)) ^ 0x80000000)))) / 360.0);
              mem<u16>(v11) = v29;
            }
            else
            {
              mem<u16>(v11) = 0;
            }
            v15 = t->at<s16>(272);
            v16 = t->at<s16>(274);
            v31 = t->at<s16>(278) ^ 0x80000000;
            v17 = t->at<s16>(276);
            v18 = v16 ^ 0x80000000;
            v19 = t->at<f32>(56);
            v29 = v15 ^ 0x80000000;
            v16 = set_loword(v16, t->at<u16>(270));
            v28 = (u32)(v18);
            v30 = (u32)(v17 ^ 0x80000000);
            make_eparts( v16, (f32)((f32)((f64)(s32)(((u32)(s64)(v29)) ^ 0x80000000)) * (f32)v19), (f32)((f32)((f64)(s32)(((u32)(s64)(v28)) ^ 0x80000000)) * (f32)v19), (f32)((f32)((f64)(s32)(((u32)(s64)(v30)) ^ 0x80000000)) * (f32)v19), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v31)) ^ 0x80000000)) / (f32)v14) * (f32)v19), P(&t->at<u8>(136)), nullptr, P(v11), P(t));
            v11 += 2;
            ++v13;
          }
        }
        goto LABEL_33;
      }
      if ( result == 946 )
      {
LABEL_32:
        v20 = t->at<s16>(272);
        v21 = t->at<s16>(274);
        v28 = t->at<s16>(278) ^ 0x80000000;
        v22 = t->at<s16>(276);
        v31 = v20 ^ 0x80000000;
        v23 = t->at<f32>(56);
        v30 = v21 ^ 0x80000000;
        v29 = (u32)(v22 ^ 0x80000000);
        make_eparts( result, (f32)((f32)((f64)(s32)(((u32)(s64)(v31)) ^ 0x80000000)) * (f32)v23), (f32)((f32)((f64)(s32)(((u32)(s64)(v30)) ^ 0x80000000)) * (f32)v23), (f32)((f32)((f64)(s32)(((u32)(s64)(v29)) ^ 0x80000000)) * (f32)v23), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v28)) ^ 0x80000000)) / 100.0f) * (f32)v23), P(&t->at<u8>(136)), nullptr, nullptr, P(t));
      }
LABEL_33:
      t->at<u16>(270) = -1;
    }
    if ( !t->at<u16>(264) )
      goto LABEL_35;
  }
  v9 = P(t->at<u32>(196));
  if ( v9 )
    mem<u32>(v9) = 1;
  kill_task(P(t));
LABEL_35:
  return;
}

// 801B689C eparts153_move__FP7task_st
void eparts153_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    u32* v4 = nullptr;
    u32 v5 = 0;
    f64 v6 = 0;

  v3 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( g_pauseCount )
    goto LABEL_9;
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803B7BB8))), t->at<u16>(40)));
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x803B7BB8))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    goto LABEL_9;
  }
  do_seq2(P(&t->at<u8>(260)));
  if ( !t->at<u16>(266) )
  {
LABEL_9:
    if ( t->at<u8>(24) )
    {
      unit_matrix(P(&t->at<u8>(88)));
      mul_matrix(P(mem<u32>(v3 + 12)), P((u8*)(mem<u32>(v3 + 48) + 4440)), P(&t->at<u8>(88)));
      rot_trans_vect(P((gc<u8>(0x803B7DA0))), P(&t->at<u8>(216)), P(&t->at<u8>(88)));
      unit_matrix(P(&t->at<u8>(88)));
      v6 = t->at<s16>(272) ^ 0x80000000;
      scale_matrix( (f32)((f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) / 100.0f), (f32)((f32)((f64)(s32)(t->at<s16>(274))) / 100.0f), (f32)((f32)((f64)(s32)(t->at<s16>(276))) / 100.0f), P(&t->at<u8>(88)));
      trans_matrix(t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), P(&t->at<u8>(88)));
      scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
      v5 = set_rgba(mem<u32>((u32)((gc<u8>(0x803B7BB8))) + 4 * (5 * t->at<s16>(496) + 1)), t->at<u16>(278));
      { disp_mdl2_custom( P(&t->at<u8>(88)), mem<u16>((u32)((gc<u8>(0x803B7BB8))) + 2 * (10 * t->at<s16>(496) + 1)), t->at<u16>(270), v5, 3, 0.0f, 0.0f, 0); return; }
    }
    return;
  }
  v4 = P(t->at<u32>(196));
  if ( v4 )
    mem<u32>(v4) = 1;
  return kill_task(P(t));
}

// 801B6AA8 eparts105_move__FP7task_st
void eparts105_move(task_st* t) {
    s32 result = 0;
    u32* v3 = nullptr;
    u32 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( g_pauseCount )
    goto LABEL_9;
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803B7BB8))), t->at<u16>(40)));
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x803B7BB8))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    goto LABEL_9;
  }
  do_seq2(P(&t->at<u8>(260)));
  if ( !t->at<u16>(266) )
  {
LABEL_9:
    if ( t->at<u8>(24) )
    {
      unit_matrix(P(&t->at<u8>(88)));
      v5 = t->at<s16>(272) ^ 0x80000000;
      scale_matrix( (f32)((f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)) / 100.0f), (f32)((f32)((f64)(s32)(t->at<s16>(274))) / 100.0f), (f32)((f32)((f64)(s32)(t->at<s16>(276))) / 100.0f), P(&t->at<u8>(88)));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
      scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
      v4 = set_rgba(mem<u32>((u32)((gc<u8>(0x803B7BB8))) + 4 * (5 * t->at<s16>(496) + 1)), t->at<u16>(278));
      { disp_mdl2_custom( P(&t->at<u8>(88)), mem<u16>((u32)((gc<u8>(0x803B7BB8))) + 2 * (10 * t->at<s16>(496) + 1)), t->at<u16>(270), v4, 3, 0.0f, 0.0f, 0); return; }
    }
    return;
  }
  v3 = P(t->at<u32>(196));
  if ( v3 )
    mem<u32>(v3) = 1;
  return kill_task(P(t));
}

// 801B6C78 eparts104_move__FP7task_st
void eparts104_move(task_st* t) {
    s32 result = 0;
    u32* v3 = nullptr;
    u32 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( g_pauseCount )
    goto LABEL_9;
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803B7BB8))), t->at<u16>(40)));
      set_seq(P((gc<u8>(0x803B7AF8))), P(&t->at<u8>(260)));
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x803B7BB8))) + 4 * (5 * t->at<s16>(496) + 3))), P(&t->at<u8>(284)));
      ++t->at<u8>(24);
    }
    goto LABEL_9;
  }
  do_seq(P(&t->at<u8>(260)));
  do_seq2(P(&t->at<u8>(284)));
  if ( !t->at<u16>(290) )
  {
LABEL_9:
    if ( t->at<u8>(24) )
    {
      unit_matrix(P(&t->at<u8>(88)));
      v5 = t->at<s16>(296) ^ 0x80000000;
      scale_matrix( (f32)((f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)) / 100.0f), (f32)((f32)((f64)(s32)(t->at<s16>(298))) / 100.0f), (f32)((f32)((f64)(s32)(t->at<s16>(300))) / 100.0f), P(&t->at<u8>(88)));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
      scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
      v4 = set_rgba(mem<u32>((u32)((gc<u8>(0x803B7BB8))) + 4 * (5 * t->at<s16>(496) + 1)), t->at<u16>(302));
      { disp_mdl2_custom( P(&t->at<u8>(88)), mem<u16>((u32)((gc<u8>(0x803B7BB8))) + 2 * (10 * t->at<s16>(496) + 1)), t->at<u16>(270), v4, 3, 0.0f, 0.0f, 0); return; }
    }
    return;
  }
  v3 = P(t->at<u32>(196));
  if ( v3 )
    mem<u32>(v3) = 1;
  return kill_task(P(t));
}

// 801B6E60 effect033_move__FP7task_st
void effect033_move(task_st* t) {
    s32 result = 0;
    f32* v3 = nullptr;
    u32* v4 = nullptr;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;

  v3 = P(t->at<u32>(200));
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803B79D8))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( result == 2562 )
        {
          if ( t->at<u16>(282) )
          {
            v5 = -10.0f;
            t->at<f32>(216) = mem<f32>(v3);
            v6 = 0.0f;
            t->at<f32>(220) = mem<f32>(v3 + (1));
            t->at<f32>(224) = mem<f32>(v3 + (2));
            make_hahen( 0, P((gc<u8>(0x803B7D10))), t->at<f32>(216), v5, t->at<f32>(224), v6, 0x968C8CFF, P(t));
          }
          else
          {
            unit_vector3d(P(&t->at<u8>(216)));
            rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(t->at<u32>(184)));
            make_hahen( 0, P((gc<u8>(0x803B7C80))), t->at<f32>(216), -10.0f, t->at<f32>(224), 0.0f, 0x968C8CFF, P(t));
          }
        }
        else if ( result == 34 )
        {
          v7 = t->at<s16>(278) ^ 0x80000000;
          result = make_efc( 34, 0, 0, 0, P((s32)t), mem<f32>(v3), 0.0f, mem<f32>(v3 + (2)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)));
        }
        else if ( t->at<u16>(282) )
        {
          v11 = t->at<s16>(278) ^ 0x80000000;
          v10 = t->at<s16>(274) ^ 0x80000000;
          v9 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( result, (f32)((f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)) * t->at<f32>(56)), (f32)((f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)) * t->at<f32>(56)), (f32)((f32)((f64)(s32)(t->at<s16>(276))) * t->at<f32>(56)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v11)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P(t->at<u32>(200)), P(t));
        }
        else
        {
          unit_vector3d(P(&t->at<u8>(216)));
          rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(t->at<u32>(184)));
          v8 = t->at<s16>(278) ^ 0x80000000;
          make_eparts( t->at<u16>(270), (f32)(t->at<f32>(56) * t->at<f32>(216)), (f32)(t->at<f32>(56) * t->at<f32>(220)), (f32)(t->at<f32>(56) * t->at<f32>(224)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), nullptr, nullptr, nullptr, P(t));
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

// 801B714C eparts110_move__FP7task_st
void eparts110_move(task_st* t) {
    s32 result = 0;
    u32* v3 = nullptr;
    u32 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;

  result = (s32)&g_frameCount;
  if ( g_pauseCount )
    goto LABEL_9;
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(mem<u32>(t->at<u32>(200)));
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x803B7EC0))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    goto LABEL_9;
  }
  do_seq2(P(&t->at<u8>(260)));
  if ( !t->at<u16>(266) )
  {
LABEL_9:
    if ( t->at<u8>(24) )
    {
      unit_matrix(P(&t->at<u8>(88)));
      v5 = t->at<s16>(272) ^ 0x80000000;
      scale_matrix( (f32)((f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)) / 100.0f), (f32)((f32)((f64)(s32)(t->at<s16>(274))) / 100.0f), (f32)((f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)) / 100.0f), P(&t->at<u8>(88)));
      v6 = t->at<s16>(276) ^ 0x80000000;
      trans_matrix( t->at<f32>(44), (f32)(t->at<f32>(48) - (f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000))), t->at<f32>(52), P(&t->at<u8>(88)));
      scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
      v4 = set_rgba(mem<u32>((u32)((gc<u8>(0x803B7EC0))) + 4 * (5 * t->at<s16>(496) + 1)), t->at<u16>(278));
      { disp_mdl2_custom( P(&t->at<u8>(88)), mem<u16>((u32)((gc<u8>(0x803B7EC0))) + 2 * (10 * t->at<s16>(496) + 1)), t->at<u16>(270), v4, 3, 0.0f, 0.0f, 0); return; }
    }
    return;
  }
  v3 = P(t->at<u32>(196));
  if ( v3 )
    mem<u32>(v3) = 1;
  return kill_task(P(t));
}

// 801B7320 effect034_move__FP7task_st
void effect034_move(task_st* t) {
    s32 result = 0;
    u8* v3 = nullptr;
    u32* v4 = nullptr;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;

  v3 = P(&t->at<u8>(24));
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !*v3 )
    {
      set_seq3(P((gc<u8>(0x803B7DB0))), P(v3 + 236));
      ++*v3;
    }
    while ( !at<u16>(v3, 242) )
    {
      do_seq3(P(v3 + 236));
      if ( at<s16>(v3, 246) >= 0 )
      {
        v6 = 100.0f;
        mem<u32>(&v3[4 * at<s16>(v3, 258) + 308]) = at<s16>(v3, 258);
        v9 = at<s16>(v3, 254) ^ 0x80000000;
        v7 = at<s16>(v3, 248) ^ 0x80000000;
        v8 = at<s16>(v3, 250) ^ 0x80000000;
        make_eparts( at<u16>(v3, 246), (f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000)), at<f32>(v3, 32), at<f32>(v3, 20)), (f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)), at<f32>(v3, 32), at<f32>(v3, 24)), (f32)ppc_fmadds((f32)((f64)(s32)(at<s16>(v3, 252))), at<f32>(v3, 32), at<f32>(v3, 28)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)) / (f32)v6) * at<f32>(v3, 32)), nullptr, nullptr, P(&v3[4 * at<s16>(v3, 258) + 308]), P(t));
        at<u16>(v3, 246) = -1;
      }
      if ( !at<u16>(v3, 240) )
        return;
    }
    v4 = P(mem<u32>(reinterpret_cast<u8*>(v3) + 172));
    if ( v4 )
      mem<u32>(v4) = 1;
    return kill_task(P(t));
  }
  return;
}

// 801B74AC eparts114_move__FP7task_st
void eparts114_move(task_st* t) {
    s32 v1 = 0;
    f64 v2 = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;

  v1 = t->at<s16>(40);
  if ( v1 == 942 )
  {
    if ( !t->at<u8>(24) )
    {
      v2 = -50.0f;
      v3 = 0.8f;
      t->at<u16>(42) |= 2u;
      t->at<f32>(164) = v2;
      t->at<f32>(488) = v3;
      t->at<u32>(480) = 255;
      t->at<u32>(476) = 848101375;
      t->at<u32>(472) = 848101375;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { mdl_type04_move(P(t), P((gc<u8>(0x803B8420)))); return; }
  }
  if ( v1 >= 942 )
  {
    if ( v1 == 2011 )
    {
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 0.5f;
        t->at<u32>(480) = 340852735;
        t->at<u32>(476) = 340852735;
        t->at<u32>(472) = 340852735;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 20;
      }
    }
    else
    {
      if ( v1 >= 2011 )
        return;
      if ( v1 < 2009 )
      {
        if ( v1 >= 944 )
          return;
        if ( !t->at<u8>(24) )
        {
          t->at<f32>(488) = 0.8f;
          t->at<u32>(480) = 255;
          t->at<u32>(476) = 255;
          t->at<u32>(472) = -1761632001;
          t->at<u32>(468) = 255;
          t->at<u32>(484) = 20;
        }
        { mdl_type04_move(P(t), P((gc<u8>(0x803B8420)))); return; }
      }
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 0.8f;
        t->at<u32>(480) = -1281;
        t->at<u32>(476) = -1761632001;
        t->at<u32>(472) = -1761632001;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 20;
      }
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x803B8420)))); return; }
  }
  if ( v1 == 667 )
  {
    if ( !t->at<u8>(24) )
    {
      v4 = 0.0f;
      v5 = -40.0f;
      t->at<f32>(488) = 0.0f;
      t->at<f32>(484) = v4;
      t->at<f32>(480) = v5;
      t->at<f32>(476) = v4;
      t->at<f32>(472) = v4;
      t->at<f32>(468) = v4;
      t->at<u32>(80) = 26;
    }
    { mdl_type05_move(P(t), P((gc<u8>(0x803B8420)))); return; }
  }
  if ( v1 >= 667 )
  {
    if ( v1 < 941 )
      return;
    if ( !t->at<u8>(24) )
    {
      v6 = 0.0f;
      v7 = -50.0f;
      t->at<f32>(488) = 0.0f;
      t->at<f32>(484) = v6;
      t->at<f32>(480) = v7;
      t->at<f32>(476) = v6;
      t->at<f32>(472) = v6;
      t->at<f32>(468) = v6;
      t->at<u32>(80) = 26;
    }
    { mdl_type05_move(P(t), P((gc<u8>(0x803B8420)))); return; }
  }
  if ( v1 >= 664 )
    { mdl_type00_move(P(t), P((gc<u8>(0x803B8420)))); return; }
  return;
}

// 801B76E8 eparts113_move__FP7task_st
void eparts113_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    f64 v4 = 0;
    u32* v5 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    u32 v13 = 0;
    s32 v14 = 0;
    u32 v15 = 0;

  v3 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      do_seq2(P(&t->at<u8>(260)));
      if ( t->at<u16>(266) )
        return kill_task(P(t));
      t->at<f32>(64) = t->at<f32>(64) + t->at<f32>(72);
      t->at<f32>(68) = t->at<f32>(68) + t->at<f32>(76);
    }
    else if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((gc<u8>(0x803B8420))), t->at<u16>(40)));
      set_seq2(P(mem<u32>(gc<u8>(0x803B8420) + 1 * (20 * t->at<s16>(496) + 8))), P(&t->at<u8>(260)));
      if ( t->at<u16>(40) == 671 )
      {
        v4 = 0.12f;
        t->at<f32>(72) = 0.0f;
        t->at<f32>(76) = v4;
      }
      ++t->at<u8>(24);
    }
  }
  if ( t->at<u8>(24) )
  {
    unit_matrix(P(&t->at<u8>(88)));
    v5 = P(mem<u32>(v3 + 48));
    v6 = mem<u32>(v5 + (463));
    t->at<u32>(136) = P(mem<u32>(v5 + (462)));
    t->at<u32>(140) = P(v6);
    v7 = mem<u32>(v5 + (465));
    t->at<u32>(144) = P(mem<u32>(v5 + (464)));
    t->at<u32>(148) = P(v7);
    v8 = mem<u32>(v5 + (467));
    t->at<u32>(152) = P(mem<u32>(v5 + (466)));
    t->at<u32>(156) = P(v8);
    v9 = mem<u32>(v5 + (469));
    t->at<u32>(160) = P(mem<u32>(v5 + (468)));
    t->at<u32>(164) = P(v9);
    v10 = mem<u32>(v5 + (471));
    t->at<u32>(168) = P(mem<u32>(v5 + (470)));
    t->at<u32>(172) = P(v10);
    v11 = mem<u32>(v5 + (473));
    t->at<u32>(176) = P(mem<u32>(v5 + (472)));
    t->at<u32>(180) = P(v11);
    mul_matrix(P(mem<u32>(v3 + 12)), P(&t->at<u8>(136)), P(&t->at<u8>(88)));
    if ( t->at<u16>(40) == 663 )
    {
      v12 = 10 * t->at<s16>(496);
      v13 = set_rgba2(P(mem<u32>(gc<u8>(0x803B8420) + 1 * (v12 * 2 + 4))), t->at<u16>(278));
      return disp_mdl2( P(&t->at<u8>(88)), mem<u64>(gc<u8>(0x80376280) + 4 * (6 * mem<s16>(gc<u8>(0x803B8422) + 2 * (10 * t->at<s16>(496))))), v13, 4, mem<s32>(gc<u8>(0x80376280) + 4 * (6 * mem<s16>(gc<u8>(0x803B8422) + 2 * (v12)) + 3)), 0, t->at<f32>(64), t->at<f32>(68), 0);
    }
    else
    {
      v14 = 10 * t->at<s16>(496);
      v15 = set_rgba(P(mem<u32>(gc<u8>(0x803B8420) + 1 * (v14 * 2 + 4))), t->at<u16>(278));
      return disp_mdl2( P(&t->at<u8>(88)), mem<u64>(gc<u8>(0x80376280) + 4 * (6 * mem<s16>(gc<u8>(0x803B8422) + 2 * (10 * t->at<s16>(496))))), v15, 3, mem<s32>(gc<u8>(0x80376280) + 4 * (6 * mem<s16>(gc<u8>(0x803B8422) + 2 * (v14)) + 3)), 0, t->at<f32>(64), t->at<f32>(68), 0);
    }
  }
  return;
}

// 801B7988 effect035_move__FP7task_st
void effect035_move(task_st* t) {
    alignas(8) u8 frame_[80] = {};  // original stack layout
    f32& v15 = *reinterpret_cast<f32*>(frame_ + 8);
    f32& v16 = *reinterpret_cast<f32*>(frame_ + 12);
    f32& v17 = *reinterpret_cast<f32*>(frame_ + 16);
    f32& v18 = *reinterpret_cast<f32*>(frame_ + 20);
    f32& v19 = *reinterpret_cast<f32*>(frame_ + 24);
    f32& v20 = *reinterpret_cast<f32*>(frame_ + 28);
    s64& v21 = *reinterpret_cast<s64*>(frame_ + 32);
    s64& v22 = *reinterpret_cast<s64*>(frame_ + 40);
    s64& v23 = *reinterpret_cast<s64*>(frame_ + 48);
    f64& v24 = *reinterpret_cast<f64*>(frame_ + 56);
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    u32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    f64 v12 = 0;
    u8* v13 = nullptr;
    u8* v14 = nullptr;

  v3 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    v4 = (s8)t->at<u8>(24);
    if ( v4 == 1 )
    {
      if ( t->at<s16>(268) >= 0 )
      {
        unit_matrix(P(&t->at<u8>(88)));
        mul_matrix(P(mem<u32>(v3 + 12)), P((u8*)(mem<u32>(v3 + 48) + 4920)), P(&t->at<u8>(88)));
        rot_trans_vect(P((gc<u8>(0x803B8510))), P((u8*)&v18), P(&t->at<u8>(88)));
        rot_trans_vect(P((gc<u8>(0x803B851C))), P((u8*)&v15), P(&t->at<u8>(88)));
        mem<s16>(gc<u8>(0x803B854C)) = 0;
        mem<s32>(gc<u8>(0x803B8554)) = P(mem<u32>(v3 + 172));
        make_zanzou02(P((u8*)(gc<u8>(0x803B8528))), P(t));
        mem<f32>(gc<u8>(0x803B8530)) = v18;
        mem<f32>(gc<u8>(0x803B8534)) = v19;
        mem<f32>(gc<u8>(0x803B8538)) = v20;
        mem<f32>(gc<u8>(0x803B853C)) = v15;
        mem<f32>(gc<u8>(0x803B8540)) = v16;
        mem<f32>(gc<u8>(0x803B8544)) = v17;
        ++t->at<u8>(24);
      }
    }
    else if ( v4 >= 1 )
    {
      if ( v4 < 3 )
      {
        unit_matrix(P(&t->at<u8>(88)));
        mul_matrix(P(mem<u32>(v3 + 12)), P((u8*)(mem<u32>(v3 + 48) + 4920)), P(&t->at<u8>(88)));
        rot_trans_vect(P((gc<u8>(0x803B8510))), P((u8*)&v18), P(&t->at<u8>(88)));
        rot_trans_vect(P((gc<u8>(0x803B851C))), P((u8*)&v15), P(&t->at<u8>(88)));
        mem<f32>(gc<u8>(0x803B8530)) = v18;
        mem<f32>(gc<u8>(0x803B8534)) = v19;
        mem<f32>(gc<u8>(0x803B8538)) = v20;
        mem<f32>(gc<u8>(0x803B853C)) = v15;
        mem<f32>(gc<u8>(0x803B8540)) = v16;
        mem<f32>(gc<u8>(0x803B8544)) = v17;
        if ( t->at<u16>(268) == 40 )
        {
          mem<s16>(gc<u8>(0x803B854C)) = 1;
          ++t->at<u8>(24);
        }
      }
    }
    else if ( v4 >= 0 )
    {
      if ( (t->at<u16>(42) & 0x40) != 0 )
      {
        set_seq3(P((gc<u8>(0x803B7FD0))), P(&t->at<u8>(260)));
        unit_matrix(P(&t->at<u8>(88)));
        v5 = t->at<s16>(204);
        v21 = (v5 << 16) ^ 0x80000000;
        v22 = (s32)(((f64)(s32)(((u32)(s64)(v21)) ^ 0x80000000)) / 360.0);
        rot_y_matrix(v22, P(&t->at<u8>(88)));
        mul_matrix(P(&t->at<u8>(136)), P(&t->at<u8>(88)), P(&t->at<u8>(136)));
        t->at<u32>(184) = P(&t->at<u8>(136));
        t->at<u8>(24) += 10;
      }
      else
      {
        set_seq3(P((gc<u8>(0x803B7F00))), P(&t->at<u8>(260)));
        ++t->at<u8>(24);
      }
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( t->at<u16>(282) )
        {
          v9 = t->at<s16>(272);
          v10 = t->at<s16>(274);
          v21 = t->at<s16>(278) ^ 0x80000000;
          v11 = t->at<s16>(276);
          v23 = v10 ^ 0x80000000;
          v12 = t->at<f32>(56);
          v13 = P(t->at<u32>(184));
          v24 = v9 ^ 0x80000000;
          v14 = P(t->at<u32>(200));
          v22 = (u32)(v11 ^ 0x80000000);
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v24)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v23)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v22)) ^ 0x80000000)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v21)) ^ 0x80000000)) / 100.0f) * (f32)v12), P(v13), nullptr, P(v14), P(t));
        }
        else
        {
          unit_matrix(P(&t->at<u8>(88)));
          v6 = t->at<s16>(276);
          v7 = t->at<s16>(274) ^ 0x80000000;
          v22 = t->at<s16>(272) ^ 0x80000000;
          v21 = (u32)(v7);
          v23 = (u32)(v6 ^ 0x80000000);
          trans_matrix( (f32)((f64)(s32)(((u32)(s64)(v22)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v21)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v23)) ^ 0x80000000)), P(&t->at<u8>(88)));
          scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
          mul_matrix(P(t->at<u32>(184)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
          unit_vector3d(P((u8*)&v18));
          rot_trans_vect(P((u8*)&v18), P((u8*)&v15), P(&t->at<u8>(88)));
          v8 = t->at<s16>(278);
          v24 = v8 ^ 0x80000000;
          make_eparts( t->at<u16>(270), v15, v16, v17, (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v24)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), nullptr, nullptr, P(t->at<u32>(200)), P(t));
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

// 801B7DBC __sinit_ef035_cpp
s32 _sinit_ef035_cpp() {
    s32 result = 0;
    s32 v1 = 0;

  { u64 id_ = name2id("SSLD_01E"); result = (u32)(id_ >> 32); v1 = (u32)id_; }
  mem<s32>(gc<u8>(0x803B852C)) = P(v1);
  mem<s32>(gc<u8>(0x803B8528)) = P(result);
  return result;
}

// 801B7DF4 eparts124_move__FP7task_st
void eparts124_move(task_st* t) {
    alignas(8) u8 frame_[112] = {};  // original stack layout
    f32& v23 = *reinterpret_cast<f32*>(frame_ + 8);
    f32& v24 = *reinterpret_cast<f32*>(frame_ + 12);
    f32& v25 = *reinterpret_cast<f32*>(frame_ + 16);
    f32& v26 = *reinterpret_cast<f32*>(frame_ + 20);
    f32& v27 = *reinterpret_cast<f32*>(frame_ + 24);
    f32& v28 = *reinterpret_cast<f32*>(frame_ + 28);
    s64& v29 = *reinterpret_cast<s64*>(frame_ + 32);
    f64& v30 = *reinterpret_cast<f64*>(frame_ + 40);
    f64& v31 = *reinterpret_cast<f64*>(frame_ + 48);
    s64& v32 = *reinterpret_cast<s64*>(frame_ + 56);
    s32 result = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    f64 v9 = 0;
    u32 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    u32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    f64 v17 = 0;
    f64 v18 = 0;
    f64 v19 = 0;
    s16 v20 = 0;

  v5 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      do_seq(P(&t->at<u8>(260)));
      result = t->at<u32>(196);
      if ( mem<u32>(result) == 2 )
      {
        kill_task(P(t));
        goto LABEL_15;
      }
    }
    else if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803B86D8))), t->at<u16>(40)));
      set_seq(P(mem<u32>((u32)((gc<u8>(0x803B86D8))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
      v29 = (s32)t->at<f32>(44);
      t->at<u32>(332) = P(v29);
      ++t->at<u8>(24);
    }
  }
  if ( t->at<u8>(24) )
  {
    v6 = mem<s16>((u32)((gc<u8>(0x803B86EC))) + 2 * (3 * t->at<u32>(332)));
    unit_matrix(P(&t->at<u8>(88)));
    mul_matrix( P(mem<u32>(v5 + 12)), P((u8*)(mem<u32>(v5 + 48) + 48 * mem<s16>(gc<u8>(0x803B8784) + 2 * (v6)) + 3864)), P(&t->at<u8>(88)));
    rot_trans_vect(P((gc<u8>(0x803B870C) + 1 * (12 * v6))), P((u8*)&v26), P(&t->at<u8>(88)));
    v7 = mem<s16>((u32)((gc<u8>(0x803B86EC))) + 2 * (3 * t->at<u32>(332) + 1));
    if ( v7 == 10 )
    {
      v23 = v26;
      v24 = v27;
      v25 = v28;
    }
    else
    {
      unit_matrix(P(&t->at<u8>(88)));
      mul_matrix( P(mem<u32>(v5 + 12)), P((u8*)(mem<u32>(v5 + 48) + 48 * mem<s16>(gc<u8>(0x803B8784) + 2 * (v7)) + 3864)), P(&t->at<u8>(88)));
      rot_trans_vect(P((gc<u8>(0x803B870C) + 1 * (12 * v7))), P((u8*)&v23), P(&t->at<u8>(88)));
    }
    v9 = 100.0f;
    v10 = mem<s16>(gc<u8>(0x803B86F0) + 2 * (3 * t->at<u32>(332))) ^ 0x80000000;
    v29 = (u32)(v10);
    t->at<f32>(216) = (f32)(v26 + v23) * (f32)((f32)((f64)(s32)(((u32)(s64)(v29)) ^ 0x80000000)) / 100.0f);
    v30 = mem<s16>(gc<u8>(0x803B86F0) + 2 * (3 * t->at<u32>(332))) ^ 0x80000000;
    t->at<f32>(220) = (f32)(v27 + v24) * (f32)((f32)((f64)(s32)(((u32)(s64)(v30)) ^ 0x80000000)) / (f32)v9);
    v31 = mem<s16>(gc<u8>(0x803B86F0) + 2 * (3 * t->at<u32>(332))) ^ 0x80000000;
    t->at<f32>(224) = (f32)(v28 + v25) * (f32)((f32)((f64)(s32)(((u32)(s64)(v31)) ^ 0x80000000)) / (f32)v9);
    v11 = t->at<f32>(56);
    if ( t->at<u32>(332) )
      v12 = t->at<f32>(56);
    else
      v12 = (f32)(1.3f * t->at<f32>(56));
    v13 = set_rgba(mem<u32>((u32)((gc<u8>(0x803B86D8))) + 4 * (5 * t->at<s16>(496) + 1)), t->at<u16>(278));
    v14 = t->at<s16>(272);
    v15 = t->at<s16>(274);
    v31 = t->at<s16>(276) ^ 0x80000000;
    v16 = t->at<s16>(496);
    v29 = v14 ^ 0x80000000;
    v17 = t->at<f32>(216);
    v32 = (u32)(v15 ^ 0x80000000);
    v18 = t->at<f32>(220);
    v19 = t->at<f32>(224);
    v16 = set_loword(v16, mem<u16>((gc<u8>(0x803B86D8)) + 2 * (10 * v16 + 1)));
    v20 = t->at<u16>(270);
    v30 = (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v31)) ^ 0x80000000)) / 10.0f)) / 360.0);
    disp_sprite3d2( v17, v18, v19, 0, (s16)(u16)(s64)(v30), v16, v20, (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v29)) ^ 0x80000000)) / 100.0f) * (f32)v11), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v32)) ^ 0x80000000)) / 100.0f) * (f32)v12), v13);
  }
LABEL_15:
  return;
}

// 801B81A8 effect036_move__FP7task_st
void effect036_move(task_st* t) {
    alignas(8) u8 frame_[168] = {};  // original stack layout
    f32 (&v6)[3] = *reinterpret_cast<f32 (*)[3]>(frame_ + 8);
    VECTOR3D (&v7)[12] = *reinterpret_cast<VECTOR3D (*)[12]>(frame_ + 20);
    f64& v8 = *reinterpret_cast<f64*>(frame_ + 32);
    s64& v9 = *reinterpret_cast<s64*>(frame_ + 40);
    s64& v10 = *reinterpret_cast<s64*>(frame_ + 48);
    f64& v11 = *reinterpret_cast<f64*>(frame_ + 56);
    s32 result = 0;
    s32 v3 = 0;
    u32 v4 = 0;
    s32 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803B8558))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( result < 2574 )
        {
          if ( t->at<u16>(282) )
          {
            v10 = t->at<s16>(278) ^ 0x80000000;
            v11 = t->at<s16>(280) ^ 0x80000000;
            make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v11)) ^ 0x80000000)), 0.0f, 0.0f, (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
          }
          else
          {
            unit_matrix(P(&t->at<u8>(88)));
            v3 = t->at<s16>(276);
            v4 = t->at<s16>(274) ^ 0x80000000;
            v8 = t->at<s16>(272) ^ 0x80000000;
            v9 = (u32)(v4);
            v10 = (u32)(v3 ^ 0x80000000);
            trans_matrix( (f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)), P(&t->at<u8>(88)));
            scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
            mul_matrix(P(t->at<u32>(184)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
            unit_vector3d(P(v7));
            rot_trans_vect(P(v7), P((u8*)v6), P(&t->at<u8>(88)));
            v5 = t->at<s16>(278);
            v11 = v5 ^ 0x80000000;
            make_eparts( t->at<u16>(270), v6[0], v6[1], v6[2], (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v11)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), nullptr, P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
          }
        }
        else
        {
          unit_matrix(P(&t->at<u8>(88)));
          result = make_particle( t->at<u16>(270), t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 1.0f, P(&t->at<u8>(88)), nullptr, nullptr, P(t));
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

// 801B83F0 effect037_move__FP7task_st
void effect037_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;

  v3 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803B8798))), P(&t->at<u8>(216)));
      t->at<u32>(264) = P(mem<u32>(v3 + 164));
      t->at<u32>(268) = P(mem<u32>(v3 + 164) + 44);
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(222) )
    {
      do_seq3(P(&t->at<u8>(216)));
      if ( t->at<s16>(226) >= 0 )
        t->at<u16>(226) = -1;
      if ( !t->at<u16>(220) )
        return;
    }
    return kill_task(P(t));
  }
  return;
}

// 801B84B8 mdl_type039_move__FP7task_stP9ESET_WORK
s32 mdl_type039_move(task_st* t, u8* a2) {
    s32 result = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    u32* v7 = nullptr;
    s32 v8 = 0;
    s32 v9 = 0;
    u32 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;

  result = (s32)&g_frameCount;
  if ( g_pauseCount )
  {
LABEL_23:
    if ( t->at<u8>(24) )
    {
      unit_matrix(P(&t->at<u8>(88)));
      v11 = t->at<s16>(272) ^ 0x80000000;
      scale_matrix( (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v11)) ^ 0x80000000)) * t->at<f32>(60)) / 100.0f), (f32)((f32)((f32)((f64)(s32)(t->at<s16>(274))) * t->at<f32>(60)) / 100.0f), (f32)((f32)((f32)((f64)(s32)(t->at<s16>(276))) * t->at<f32>(60)) / 100.0f), P(&t->at<u8>(88)));
      v8 = t->at<u32>(332);
      if ( v8 == 1 || v8 == 5 )
      {
        v13 = t->at<s16>(296) ^ 0x80000000;
        rot_x_matrix( (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v13)) ^ 0x80000000)) / 10.0f)) / 360.0), P(&t->at<u8>(88)));
        v12 = t->at<s16>(298) ^ 0x80000000;
        rot_y_matrix( (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v12)) ^ 0x80000000)) / 10.0f)) / 360.0), P(&t->at<u8>(88)));
        v14 = t->at<s16>(300) ^ 0x80000000;
        rot_z_matrix( (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v14)) ^ 0x80000000)) / 10.0f)) / 360.0), P(&t->at<u8>(88)));
      }
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
      scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
      v9 = t->at<s16>(40);
      if ( v9 >= 967 && v9 <= 978 )
        mul_matrix(P(t->at<u32>(184)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
      v10 = set_rgba(mem<u32>(&a2[20 * t->at<s16>(496) + 4]), t->at<u16>(278));
      return disp_mdl2_custom( P(&t->at<u8>(88)), mem<u16>(&a2[20 * t->at<s16>(496) + 2]), t->at<u16>(318), v10, 3, t->at<f32>(64), t->at<f32>(68), 0);
    }
    return result;
  }
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P(a2), t->at<u16>(40)));
      set_seq2(P(mem<u32>(&a2[20 * t->at<s16>(496) + 8])), P(&t->at<u8>(260)));
      v5 = t->at<u32>(332);
      if ( v5 == 1 || v5 == 5 )
        set_seq2(P(mem<u32>(&a2[20 * t->at<s16>(496) + 12])), P(&t->at<u8>(284)));
      if ( t->at<u32>(332) == 5 )
        set_seq(P(mem<u32>(&a2[20 * t->at<s16>(496) + 16])), P(&t->at<u8>(308)));
      ++t->at<u8>(24);
    }
    goto LABEL_23;
  }
  do_seq2(P(&t->at<u8>(260)));
  v6 = t->at<u32>(332);
  if ( v6 == 1 || v6 == 5 )
    do_seq2(P(&t->at<u8>(284)));
  if ( t->at<u32>(332) == 5 )
    do_seq(P(&t->at<u8>(308)));
  if ( !t->at<u16>(266) )
  {
    if ( t->at<u32>(332) == 5 && t->at<u16>(278) != 100 )
    {
      t->at<f32>(44) = t->at<f32>(44) + t->at<f32>(488);
      t->at<f32>(48) = t->at<f32>(48) + t->at<f32>(484);
      t->at<f32>(52) = t->at<f32>(52) + t->at<f32>(480);
      t->at<f32>(488) = t->at<f32>(488) + t->at<f32>(476);
      t->at<f32>(484) = t->at<f32>(484) + t->at<f32>(472);
      t->at<f32>(480) = t->at<f32>(480) + t->at<f32>(468);
    }
    t->at<f32>(64) = t->at<f32>(64) + t->at<f32>(72);
    t->at<f32>(68) = t->at<f32>(68) + t->at<f32>(76);
    goto LABEL_23;
  }
  v7 = P(t->at<u32>(196));
  if ( v7 )
    mem<u32>(v7) = 0;
  { kill_task(P(t)); return 0; }
}

// 801B88BC eparts430_move__FP7task_st
void eparts430_move(task_st* t) {
    s32 result = 0;
    u8* v11 = nullptr;
    f64 v12 = 0;
    f64 v13 = 0;
    u8* v14 = nullptr;
    s32 v15 = 0;
    u32* v16 = nullptr;
    f64 v18 = 0;
    u8* v19 = nullptr;
    f64 v20 = 0;
    f64 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    f64 v24 = 0;
    f64 v25 = 0;
    f64 v26 = 0;
    f64 v27 = 0;
    f64 v28 = 0;
    f64 v29 = 0;
    u32 v30 = 0;
    f64 v39 = 0;
    s32 v40 = 0;
    f64 v41 = 0;
    f64 v42 = 0;

  v11 = P(&t->at<u8>(24));
  result = (s32)&g_frameCount;
  if ( g_pauseCount )
  {
LABEL_18:
    if ( *v11 )
    {
      v18 = 360.0;
      v19 = P(v11);
      v20 = 300.0f;
      v21 = 100.0f;
      v22 = 0;
      v23 = 0;
      do
      {
        v39 = v23 ^ 0x80000000;
        v40 = (s32)(((f64)(s32)(((u32)(s64)(v39)) ^ 0x80000000)) / v18);
        v24 = get_cos(v40);
        v25 = (f32)ppc_fmadds((f32)((f32)((f32)v20 + at<f32>(v11, 204)) * at<f32>(v11, 32)), (f32)v24, at<f32>(v11, 20));
        v26 = get_sin(v40);
        v41 = at<s16>(v11, 248) ^ 0x80000000;
        v27 = (f32)ppc_fmadds((f32)((f32)((f32)v20 + at<f32>(v11, 204)) * at<f32>(v11, 32)), (f32)v26, at<f32>(v11, 28));
        v28 = (f32)ppc_fmadds(at<f32>(v11, 208), at<f32>(v11, 32), at<f32>(v11, 24));
        v29 = (f32)(at<f32>(v11, 212) * (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v41)) ^ 0x80000000)) / (f32)v21) * at<f32>(v11, 32)));
        v30 = set_rgba(mem<u32>((u32)((gc<u8>(0x803B94E8))) + 4 * (5 * at<s16>(v11, 472) + 1)), at<u16>(v11, 252));
        v42 = (at<u32>(v19, 308) << 16) ^ 0x80000000;
        disp_sprite3d2( v25, v28, v27, 0, (s32)(((f64)(s32)(((u32)(s64)(v42)) ^ 0x80000000)) / v18), mem<u16>((u32)((gc<u8>(0x803B94E8))) + 2 * (10 * at<s16>(v11, 472) + 1)), at<u16>(v11, 246), v29, v29, v30);
        ++v22;
        v23 += 3932160;
        v19 += 4;
      }
      while ( v22 < 6 );
    }
    goto LABEL_21;
  }
  if ( *v11 != 1 )
  {
    if ( !*v11 )
    {
      at<u16>(v11, 472) = P(get_set_no(P((u8*)(gc<u8>(0x803B94E8))), at<u16>(v11, 16)));
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x803B94E8))) + 4 * (5 * at<s16>(v11, 472) + 2))), P(v11 + 236));
      v12 = 0.0f;
      v13 = 1.0f;
      at<f32>(v11, 204) = 0.0f;
      v14 = P(v11);
      v15 = 0;
      at<f32>(v11, 208) = v12;
      at<u32>(v11, 8) = 0;
      at<f32>(v11, 212) = v13;
      do
      {
        ++v15;
        at<u32>(v14, 308) = P(game_rand() % 360);
        v14 += 4;
      }
      while ( v15 < 6 );
      result = *v11;
      *v11 = result + 1;
    }
    goto LABEL_18;
  }
  do_seq2(P(v11 + 236));
  if ( !at<u16>(v11, 242) )
  {
    if ( at<s32>(v11, 8) >= 8 )
      at<f32>(v11, 204) = at<f32>(v11, 204) + 10.0f;
    else
      at<f32>(v11, 204) = at<f32>(v11, 204) + 6.0f;
    if ( at<s32>(v11, 8) >= 8 )
      at<f32>(v11, 208) = at<f32>(v11, 208) - 10.0f;
    else
      at<f32>(v11, 208) = at<f32>(v11, 208) - 6.0f;
    result = at<u32>(v11, 8);
    at<u32>(v11, 8) = P(result + 1);
    goto LABEL_18;
  }
  v16 = P(mem<u32>(reinterpret_cast<u8*>(v11) + 172));
  if ( v16 )
    mem<u32>(v16) = 1;
  kill_task(P(t));
LABEL_21:
  return;
}

// 801B8C3C eparts429_move__FP7task_st
void eparts429_move(task_st* t) {
    s32 result = 0;
    u8* v11 = nullptr;
    f32* v12 = nullptr;
    f64 v13 = 0;
    f64 v14 = 0;
    u8* v15 = nullptr;
    s32 v16 = 0;
    u32* v17 = nullptr;
    f64 v19 = 0;
    u8* v20 = nullptr;
    f64 v21 = 0;
    f64 v22 = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    f64 v25 = 0;
    f64 v26 = 0;
    f64 v27 = 0;
    f64 v28 = 0;
    f64 v29 = 0;
    f64 v30 = 0;
    u32 v31 = 0;
    f64 v40 = 0;
    s32 v41 = 0;
    f64 v42 = 0;
    f64 v43 = 0;

  v11 = P(&t->at<u8>(24));
  v12 = P(t->at<u32>(200));
  result = (s32)&g_frameCount;
  if ( g_pauseCount )
  {
LABEL_18:
    if ( *v11 )
    {
      v19 = 360.0;
      v20 = P(v11);
      v21 = 300.0f;
      v22 = 100.0f;
      v23 = 0;
      v24 = 0;
      do
      {
        v40 = v24 ^ 0x80000000;
        v41 = (s32)(((f64)(s32)(((u32)(s64)(v40)) ^ 0x80000000)) / v19);
        v25 = get_cos(v41);
        v26 = (f32)ppc_fmadds((f32)((f32)((f32)v21 + at<f32>(v11, 204)) * at<f32>(v11, 32)), (f32)v25, mem<f32>(v12));
        v27 = get_sin(v41);
        v42 = at<s16>(v11, 248) ^ 0x80000000;
        v28 = (f32)ppc_fmadds((f32)((f32)((f32)v21 + at<f32>(v11, 204)) * at<f32>(v11, 32)), (f32)v27, mem<f32>(v12 + (2)));
        v29 = (f32)ppc_fmadds(at<f32>(v11, 208), at<f32>(v11, 32), mem<f32>(v12 + (1)));
        v30 = (f32)(at<f32>(v11, 212) * (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v42)) ^ 0x80000000)) / (f32)v22) * at<f32>(v11, 32)));
        v31 = set_rgba(mem<u32>((u32)((gc<u8>(0x803B94E8))) + 4 * (5 * at<s16>(v11, 472) + 1)), at<u16>(v11, 252));
        v43 = (at<u32>(v20, 308) << 16) ^ 0x80000000;
        disp_sprite3d2( v26, v29, v28, 0, (s32)(((f64)(s32)(((u32)(s64)(v43)) ^ 0x80000000)) / v19), mem<u16>((u32)((gc<u8>(0x803B94E8))) + 2 * (10 * at<s16>(v11, 472) + 1)), at<u16>(v11, 246), v30, v30, v31);
        ++v23;
        v24 += 3932160;
        v20 += 4;
      }
      while ( v23 < 6 );
    }
    goto LABEL_21;
  }
  if ( *v11 != 1 )
  {
    if ( !*v11 )
    {
      at<u16>(v11, 472) = P(get_set_no(P((u8*)(gc<u8>(0x803B94E8))), at<u16>(v11, 16)));
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x803B94E8))) + 4 * (5 * at<s16>(v11, 472) + 2))), P(v11 + 236));
      v13 = 0.0f;
      v14 = 1.0f;
      at<f32>(v11, 204) = 0.0f;
      v15 = P(v11);
      v16 = 0;
      at<f32>(v11, 208) = v13;
      at<u32>(v11, 8) = 0;
      at<f32>(v11, 212) = v14;
      do
      {
        ++v16;
        at<u32>(v15, 308) = P(game_rand() % 360);
        v15 += 4;
      }
      while ( v16 < 6 );
      result = *v11;
      *v11 = result + 1;
    }
    goto LABEL_18;
  }
  do_seq2(P(v11 + 236));
  if ( !at<u16>(v11, 242) )
  {
    if ( at<s32>(v11, 8) >= 8 )
      at<f32>(v11, 204) = at<f32>(v11, 204) + 10.0f;
    else
      at<f32>(v11, 204) = at<f32>(v11, 204) + 6.0f;
    if ( at<s32>(v11, 8) >= 8 )
      at<f32>(v11, 208) = at<f32>(v11, 208) - 10.0f;
    else
      at<f32>(v11, 208) = at<f32>(v11, 208) - 6.0f;
    result = at<u32>(v11, 8);
    at<u32>(v11, 8) = P(result + 1);
    goto LABEL_18;
  }
  v17 = P(mem<u32>(reinterpret_cast<u8*>(v11) + 172));
  if ( v17 )
    mem<u32>(v17) = 1;
  kill_task(P(t));
LABEL_21:
  return;
}

// 801B8FC0 eparts403_move__FP7task_st
void eparts403_move(task_st* t) {
    s32 v1 = 0;
    f32* v2 = nullptr;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;

  v1 = t->at<s16>(40);
  v2 = P(t->at<u32>(200));
  if ( v1 >= 953 && v1 <= 966 || v1 == 979 )
  {
    v3 = 0.0f;
    t->at<f32>(44) = mem<f32>(v2);
    t->at<f32>(48) = v3;
    t->at<f32>(52) = mem<f32>(v2 + (2));
  }
  switch ( t->at<u16>(40) )
  {
    case 0x3B9:
    case 0x3BD:
    case 0x3C5:
    case 0x3C6:
    case 0x3C7:
    case 0x3C8:
    case 0x3C9:
    case 0x3CA:
    case 0x3CB:
      t->at<u32>(332) = 0;
      break;
    case 0x3BA:
      t->at<f32>(68) = 0.01f;
      t->at<u32>(332) = 0;
      break;
    case 0x3BB:
      t->at<f32>(68) = 0.02f;
      t->at<u32>(332) = 0;
      break;
    case 0x3BC:
    case 0x3BE:
    case 0x3BF:
    case 0x3C0:
    case 0x3C1:
    case 0x3CC:
    case 0x3CD:
    case 0x3CE:
    case 0x3CF:
      t->at<u32>(332) = 1;
      break;
    case 0x3C2:
    case 0x3C3:
    case 0x3C4:
      if ( !t->at<u8>(24) )
      {
        v4 = 0.0f;
        v5 = -40.0f;
        t->at<f32>(488) = 0.0f;
        v6 = 1.0f;
        t->at<f32>(484) = v5;
        t->at<f32>(480) = v4;
        t->at<f32>(476) = v4;
        t->at<f32>(472) = v6;
        t->at<f32>(468) = v4;
      }
      t->at<u32>(332) = 5;
      break;
    case 0x3D0:
    case 0x3D1:
    case 0x3D2:
      if ( !t->at<u8>(24) )
      {
        v7 = 0.0f;
        v8 = -5.0f;
        t->at<f32>(488) = 0.0f;
        v9 = 1.0f;
        t->at<f32>(484) = v8;
        t->at<f32>(480) = v7;
        t->at<f32>(476) = v7;
        t->at<f32>(472) = v9;
        t->at<f32>(468) = v7;
      }
      t->at<u32>(332) = 5;
      break;
    default:
      { mdl_type039_move(P(t), P((gc<u8>(0x803B94E8)))); return; }
  }
  { mdl_type039_move(P(t), P((gc<u8>(0x803B94E8)))); return; }
}

// 801B90FC effect039_move__FP7task_st
void effect039_move(task_st* t) {
    alignas(8) u8 frame_[64] = {};  // original stack layout
    f32 (&v20)[4] = *reinterpret_cast<f32 (*)[4]>(frame_ + 8);
    f64& v21 = *reinterpret_cast<f64*>(frame_ + 24);
    s64& v22 = *reinterpret_cast<s64*>(frame_ + 32);
    s64& v23 = *reinterpret_cast<s64*>(frame_ + 40);
    f64& v24 = *reinterpret_cast<f64*>(frame_ + 48);
    s32 result = 0;
    u32* v3 = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    u32* v10 = nullptr;
    s32 v11 = 0;
    s32 v12 = 0;
    u32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    f64 v18 = 0;
    u8* v19 = nullptr;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803B87C8))), P(&t->at<u8>(260)));
      v3 = P(t->at<u32>(184));
      v4 = mem<u32>(v3 + (1));
      t->at<u32>(136) = P(mem<u32>(v3));
      t->at<u32>(140) = P(v4);
      v5 = mem<u32>(v3 + (3));
      t->at<u32>(144) = P(mem<u32>(v3 + (2)));
      t->at<u32>(148) = P(v5);
      v6 = mem<u32>(v3 + (5));
      t->at<u32>(152) = P(mem<u32>(v3 + (4)));
      t->at<u32>(156) = P(v6);
      v7 = mem<u32>(v3 + (7));
      t->at<u32>(160) = P(mem<u32>(v3 + (6)));
      t->at<u32>(164) = P(v7);
      v8 = mem<u32>(v3 + (9));
      t->at<u32>(168) = P(mem<u32>(v3 + (8)));
      t->at<u32>(172) = P(v8);
      v9 = mem<u32>(v3 + (11));
      t->at<u32>(176) = P(mem<u32>(v3 + (10)));
      t->at<u32>(180) = P(v9);
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        v11 = t->at<s16>(282);
        if ( v11 == 32 )
        {
          result = b_set_camera_vibration(result, t->at<u16>(272), t->at<u16>(274));
        }
        else if ( (u16)v11 )
        {
          v15 = t->at<s16>(272);
          v16 = t->at<s16>(274);
          v21 = t->at<s16>(278) ^ 0x80000000;
          v17 = t->at<s16>(276);
          v24 = v15 ^ 0x80000000;
          v18 = t->at<f32>(56);
          v19 = P(t->at<u32>(200));
          v23 = v16 ^ 0x80000000;
          v22 = (u32)(v17 ^ 0x80000000);
          make_eparts( result, (f32)((f32)((f64)(s32)(((u32)(s64)(v24)) ^ 0x80000000)) * (f32)v18), (f32)((f32)((f64)(s32)(((u32)(s64)(v23)) ^ 0x80000000)) * (f32)v18), (f32)((f32)((f64)(s32)(((u32)(s64)(v22)) ^ 0x80000000)) * (f32)v18), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v21)) ^ 0x80000000)) / 100.0f) * (f32)v18), P(&t->at<u8>(136)), nullptr, P(v19), P(t));
        }
        else
        {
          unit_matrix(P(&t->at<u8>(88)));
          v12 = t->at<s16>(276);
          v13 = t->at<s16>(274) ^ 0x80000000;
          v21 = t->at<s16>(272) ^ 0x80000000;
          v22 = (u32)(v13);
          v23 = (u32)(v12 ^ 0x80000000);
          trans_matrix( (f32)((f64)(s32)(((u32)(s64)(v21)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v22)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v23)) ^ 0x80000000)), P(&t->at<u8>(88)));
          scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
          mul_matrix(P(&t->at<u8>(136)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
          unit_vector3d(P((u8*)v20));
          rot_trans_vect(P((u8*)v20), P((u8*)v20), P(&t->at<u8>(88)));
          v14 = t->at<s16>(278);
          v24 = v14 ^ 0x80000000;
          make_eparts( t->at<u16>(270), v20[0], v20[1], v20[2], (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v24)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), nullptr, nullptr, P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    v10 = P(t->at<u32>(196));
    if ( v10 )
      mem<u32>(v10) = 1;
    return kill_task(P(t));
  }
  return;
}

// 801B93CC eparts528_move__FP7task_st
void eparts528_move(task_st* t) {
    f32* v2 = nullptr;
    s32 v3 = 0;
    f64 v4 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = P(mem<u32>(a1 + 200));
  if ( v2 )
  {
    unit_matrix(P(a1 + 136));
    if ( mem<f32>(v2) > (f64)0.0f )
      rot_y_matrix(0x8000, P(&t->at<u8>(136)));
    trans_matrix(mem<f32>(v2), 0.0f, mem<f32>(v2 + (2)), P(&t->at<u8>(136)));
    t->at<u32>(184) = P(&t->at<u8>(136));
  }
  v3 = t->at<s16>(40);
  if ( v3 == 1078 )
  {
    if ( !t->at<u8>(24) )
    {
      v4 = 0.12f;
      t->at<f32>(72) = 0.0f;
      t->at<f32>(76) = v4;
    }
    { mdl_type01_move(P(t), P((gc<u8>(0x803BA480)))); return; }
  }
  if ( v3 == 682 )
    { mdl_type01_move(P(t), P((gc<u8>(0x803BA480)))); return; }
  return;
}

// 801B94A8 eparts125_move__FP7task_st
void eparts125_move(task_st* t) {
    s32 v1 = 0;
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

  v1 = t->at<s16>(40);
  if ( v1 == 1079 )
  {
    if ( !t->at<u8>(24) )
    {
      v2 = 0.05f;
      t->at<f32>(72) = 0.0f;
      t->at<f32>(76) = v2;
    }
    { mdl_type00_move(P(t), P((gc<u8>(0x803BA480)))); return; }
  }
  if ( v1 >= 1079 )
  {
    if ( v1 == 1084 )
    {
      if ( !t->at<u8>(24) )
      {
        v9 = 0.0f;
        t->at<f32>(72) = 0.01f;
        v10 = -5.0f;
        t->at<f32>(76) = v9;
        t->at<f32>(488) = v9;
        t->at<f32>(484) = v10;
        t->at<f32>(480) = v9;
        t->at<f32>(476) = v9;
        t->at<f32>(472) = v9;
        t->at<f32>(468) = v9;
      }
      { mdl_type05_move(P(t), P((gc<u8>(0x803BA480)))); return; }
    }
    if ( v1 >= 1084 )
    {
      if ( v1 < 1086 )
      {
        if ( !t->at<u8>(24) )
        {
          v11 = 0.0f;
          t->at<f32>(72) = 0.01f;
          v12 = -6.0f;
          t->at<f32>(76) = v11;
          t->at<f32>(488) = v11;
          t->at<f32>(484) = v12;
          t->at<f32>(480) = v11;
          t->at<f32>(476) = v11;
          t->at<f32>(472) = v11;
          t->at<f32>(468) = v11;
        }
        { mdl_type05_move(P(t), P((gc<u8>(0x803BA480)))); return; }
      }
      return;
    }
    if ( v1 >= 1083 )
    {
      if ( !t->at<u8>(24) )
      {
        v7 = 0.0f;
        t->at<f32>(72) = 0.01f;
        v8 = -4.0f;
        t->at<f32>(76) = v7;
        t->at<f32>(488) = v7;
        t->at<f32>(484) = v8;
        t->at<f32>(480) = v7;
        t->at<f32>(476) = v7;
        t->at<f32>(472) = v7;
        t->at<f32>(468) = v7;
      }
      { mdl_type05_move(P(t), P((gc<u8>(0x803BA480)))); return; }
    }
    if ( v1 < 1081 && !t->at<u8>(24) )
    {
      v3 = 0.04f;
      t->at<f32>(72) = 0.0f;
      t->at<f32>(76) = v3;
    }
    { mdl_type00_move(P(t), P((gc<u8>(0x803BA480)))); return; }
  }
  if ( v1 == 678 )
    { mdl_type00_move(P(t), P((gc<u8>(0x803BA480)))); return; }
  if ( v1 < 678 )
  {
    if ( v1 != 675 )
    {
      if ( v1 < 675 )
        return;
      { mdl_type01_move(P(t), P((gc<u8>(0x803BA480)))); return; }
    }
    { mdl_type00_move(P(t), P((gc<u8>(0x803BA480)))); return; }
  }
  if ( v1 == 681 )
    { mdl_type01_move(P(t), P((gc<u8>(0x803BA480)))); return; }
  if ( v1 < 681 )
  {
    if ( !t->at<u8>(24) )
    {
      v4 = 0.0f;
      v5 = -50.0f;
      t->at<f32>(488) = 0.0f;
      v6 = 1.0f;
      t->at<f32>(484) = v4;
      t->at<f32>(480) = v5;
      t->at<f32>(476) = v4;
      t->at<f32>(472) = v4;
      t->at<f32>(468) = v6;
    }
    { mdl_type05_move(P(t), P((gc<u8>(0x803BA480)))); return; }
  }
  return;
}

// 801B96B8 effect040_move__FP7task_st
void effect040_move(task_st* t) {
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
      set_seq3(P((gc<u8>(0x803B9780))), P(&t->at<u8>(260)));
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

// 801B980C eparts548_move__FP7task_st
void eparts548_move(task_st* t) {
  { mdl_type00_move(P(t), P((gc<u8>(0x803BA760)))); return; }
}

// 801B9834 effect041_move__FP7task_st
void effect041_move(task_st* t) {
    alignas(8) u8 frame_[168] = {};  // original stack layout
    f32 (&v12)[3] = *reinterpret_cast<f32 (*)[3]>(frame_ + 8);
    VECTOR3D (&v13)[12] = *reinterpret_cast<VECTOR3D (*)[12]>(frame_ + 20);
    f64& v14 = *reinterpret_cast<f64*>(frame_ + 32);
    s64& v15 = *reinterpret_cast<s64*>(frame_ + 40);
    s64& v16 = *reinterpret_cast<s64*>(frame_ + 48);
    f64& v17 = *reinterpret_cast<f64*>(frame_ + 56);
    s32 result = 0;
    s32 v3 = 0;
    u32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    f64 v9 = 0;
    u8* v10 = nullptr;
    u8* v11 = nullptr;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803BA5C0))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( t->at<u16>(282) )
        {
          v6 = t->at<s16>(272);
          v7 = t->at<s16>(274);
          v14 = t->at<s16>(278) ^ 0x80000000;
          v8 = t->at<s16>(276);
          v16 = v7 ^ 0x80000000;
          v9 = t->at<f32>(56);
          v10 = P(t->at<u32>(184));
          v17 = v6 ^ 0x80000000;
          v11 = P(t->at<u32>(200));
          v15 = (u32)(v8 ^ 0x80000000);
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v16)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v15)) ^ 0x80000000)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v14)) ^ 0x80000000)) / 100.0f) * (f32)v9), P(v10), nullptr, P(v11), P(t));
        }
        else
        {
          unit_matrix(P(&t->at<u8>(88)));
          v3 = t->at<s16>(276);
          v4 = t->at<s16>(274) ^ 0x80000000;
          v14 = t->at<s16>(272) ^ 0x80000000;
          v15 = (u32)(v4);
          v16 = (u32)(v3 ^ 0x80000000);
          trans_matrix( (f32)((f64)(s32)(((u32)(s64)(v14)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v15)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v16)) ^ 0x80000000)), P(&t->at<u8>(88)));
          scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
          mul_matrix(P(t->at<u32>(184)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
          unit_vector3d(P(v13));
          rot_trans_vect(P(v13), P((u8*)v12), P(&t->at<u8>(88)));
          v5 = t->at<s16>(278);
          v17 = v5 ^ 0x80000000;
          make_eparts( t->at<u16>(270), v12[0], v12[1], v12[2], (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), nullptr, nullptr, P(t->at<u32>(200)), P(t));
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

// 801B9A68 eparts295_move__FP7task_st
void eparts295_move(task_st* t) {
    u8* v2 = nullptr;
    char* v3 = nullptr;
    s32 result = 0;
    f64 v5 = 0;
    f64 v6 = 0;

  v2 = P(&t->at<u8>(332));
  t->at<u16>(206) = P(check_flag(1943) != 1);
  t->at<u16>(496) = P(get_set_no( P((u8*)(gc<u8>(0x803BAC00)) + 100 * t->at<s16>(206)), t->at<u16>(40)));
  v3 = P((char*)(gc<u8>(0x803BAC00)) + 100 * t->at<s16>(206) + 20 * t->at<s16>(496));
  mem<u16>(v2) = mem<u16>(v3);
  at<u16>(v2, 2) = P(mem<u16>(reinterpret_cast<u8*>(v3) + 2));
  at<u32>(v2, 4) = P(mem<u32>(reinterpret_cast<u8*>(v3) + 4));
  at<u32>(v2, 8) = P(mem<u32>(reinterpret_cast<u8*>(v3) + 8));
  at<u32>(v2, 12) = P(mem<u32>(reinterpret_cast<u8*>(v3) + 12));
  at<u32>(v2, 16) = P(mem<u32>(reinterpret_cast<u8*>(v3) + 16));
  at<u32>(v2, 4) = P(set_rgba( mem<u32>((u32)((gc<u8>(0x803BAC00))) + 4 * (25 * t->at<s16>(206) + 5 * t->at<s16>(496) + 1)), P(t->at<u32>(32))));
  if ( g_plBlend > 100 )
    at<u16>(v2, 2) += 6;
  result = get_set_no(P(v2), t->at<u16>(40));
  t->at<u16>(496) = P(result);
  if ( t->at<u16>(40) == 845 )
  {
    if ( !t->at<u8>(24) )
    {
      v5 = 0.0f;
      v6 = 20.0f;
      t->at<f32>(488) = 0.0f;
      t->at<f32>(484) = v5;
      t->at<f32>(480) = v6;
      t->at<f32>(476) = v5;
      t->at<f32>(472) = v5;
      t->at<f32>(468) = v5;
    }
    { mdl_type05_move(P(t), P(v2)); return; }
  }
  return;
}

// 801B9BD4 eparts291_move__FP7task_st
void eparts291_move(task_st* t) {
    u8* v2 = nullptr;
    char* v3 = nullptr;
    s32 result = 0;
    s32 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;

  v2 = P(&t->at<u8>(332));
  t->at<u16>(206) = P(check_flag(1943) != 1);
  t->at<u16>(496) = P(get_set_no( P((u8*)(gc<u8>(0x803BAC00)) + 100 * t->at<s16>(206)), t->at<u16>(40)));
  v3 = P((char*)(gc<u8>(0x803BAC00)) + 100 * t->at<s16>(206) + 20 * t->at<s16>(496));
  mem<u16>(v2) = mem<u16>(v3);
  at<u16>(v2, 2) = P(mem<u16>(reinterpret_cast<u8*>(v3) + 2));
  at<u32>(v2, 4) = P(mem<u32>(reinterpret_cast<u8*>(v3) + 4));
  at<u32>(v2, 8) = P(mem<u32>(reinterpret_cast<u8*>(v3) + 8));
  at<u32>(v2, 12) = P(mem<u32>(reinterpret_cast<u8*>(v3) + 12));
  at<u32>(v2, 16) = P(mem<u32>(reinterpret_cast<u8*>(v3) + 16));
  at<u32>(v2, 4) = P(set_rgba( mem<u32>((u32)((gc<u8>(0x803BAC00))) + 4 * (25 * t->at<s16>(206) + 5 * t->at<s16>(496) + 1)), P(t->at<u32>(32))));
  if ( g_plBlend > 100 )
    at<u16>(v2, 2) += 6;
  result = get_set_no(P(v2), t->at<u16>(40));
  t->at<u16>(496) = P(result);
  if ( !t->at<u8>(24) )
  {
    result = check_flag(1943);
    if ( result == 1 )
      t->at<f32>(60) = 1.5f;
    else
      t->at<f32>(60) = 1.0f;
  }
  v5 = t->at<s16>(40);
  if ( v5 == 843 )
  {
    if ( !t->at<u8>(24) )
    {
      v8 = 0.0f;
      t->at<f32>(488) = 0.0f;
      t->at<f32>(484) = v8;
      if ( check_flag(1943) == 1 )
        t->at<f32>(480) = 55.0f;
      else
        t->at<f32>(480) = 40.0f;
      v9 = 0.0f;
      t->at<f32>(476) = 0.0f;
      t->at<f32>(472) = v9;
      t->at<f32>(468) = v9;
    }
    { mdl_type05_move(P(t), P(v2)); return; }
  }
  if ( v5 >= 843 )
  {
    if ( v5 >= 845 )
      return;
    if ( !t->at<u8>(24) )
    {
      if ( !check_flag(1943) )
        return kill_task(P(t));
      v10 = 0.0f;
      v11 = 110.0f;
      t->at<f32>(488) = 0.0f;
      t->at<f32>(484) = v10;
      t->at<f32>(480) = v11;
      t->at<f32>(476) = v10;
      t->at<f32>(472) = v10;
      t->at<f32>(468) = v10;
    }
    { mdl_type05_move(P(t), P(v2)); return; }
  }
  if ( v5 == 841 )
    { mdl_type00_move(P(t), P(v2)); return; }
  if ( v5 >= 841 )
  {
    if ( !t->at<u8>(24) )
    {
      v6 = 0.0f;
      v7 = 20.0f;
      t->at<f32>(488) = 0.0f;
      t->at<f32>(484) = v6;
      t->at<f32>(480) = v7;
      t->at<f32>(476) = v6;
      t->at<f32>(472) = v6;
      t->at<f32>(468) = v6;
    }
    { mdl_type05_move(P(t), P(v2)); return; }
  }
  return;
}

// 801B9E50 effect042_move__FP7task_st
void effect042_move(task_st* t) {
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
      v3 = t->at<s16>(40);
      if ( v3 == 42 )
      {
        set_seq3(P((gc<u8>(0x803BA7B0))), P(&t->at<u8>(260)));
      }
      else if ( v3 == 10 )
      {
        set_seq3(P((gc<u8>(0x803BA860))), P(&t->at<u8>(260)));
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

// 801B9FB8 eparts302_move__FP7task_st
void eparts302_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    f64 v4 = 0;
    u32 v5 = 0;

  if ( !mem<u32>(t->at<u32>(196)) )
    return kill_task(P(t));
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    v3 = (s8)t->at<u8>(24);
    if ( v3 == 1 )
    {
      v4 = 0.5f;
      t->at<f32>(44) = t->at<f32>(44) + 0.02f;
      if ( t->at<f32>(44) >= v4 )
      {
        t->at<f32>(44) = 0.0f;
        t->at<u32>(32) = 180;
        ++t->at<u8>(24);
      }
    }
    else if ( v3 >= 1 )
    {
      if ( v3 < 3 )
      {
        result = t->at<u32>(32);
        t->at<u32>(32) = P(result - 1);
        if ( !result )
          t->at<u8>(24) = 1;
      }
    }
    else if ( v3 >= 0 )
    {
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803BAF98))), t->at<u16>(40)));
      t->at<f32>(44) = 0.0f;
      ++t->at<u8>(24);
    }
  }
  if ( t->at<u8>(24) == 1 )
  {
    v5 = set_rgba(mem<u32>((u32)((gc<u8>(0x803BAF98))) + 4 * (5 * t->at<s16>(496) + 1)), 0);
    return disp_mdl2( P(t->at<u32>(184)), mem<u64>(gc<u8>(0x80376280) + 4 * (6 * mem<s16>((u32)((gc<u8>(0x803BAF98))) + 2 * (10 * t->at<s16>(496) + 1)))), v5, 4, 20, 0, 0.0f, t->at<f32>(44), 0);
  }
  return;
}

// 801BA148 eparts299_move__FP7task_st
void eparts299_move(task_st* t) {
    s32 v1 = 0;

  if ( !mem<u32>(t->at<u32>(196)) )
    return kill_task(P(t));
  v1 = t->at<s16>(40);
  if ( v1 == 851 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 1.0f;
      t->at<u32>(484) = 20;
      t->at<u32>(480) = -1;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = 255;
    }
    if ( !g_pauseCount && t->at<u16>(268) == 360 )
      t->at<u8>(24) = 0;
    { sp3d_type01_move(P(t), P((gc<u8>(0x803BAF98)))); return; }
  }
  else if ( v1 >= 851 )
  {
    if ( v1 == 909 )
    {
      t->at<u16>(212) = P(t->at<u32>(200));
      if ( t->at<u16>(212) == 4 )
        t->at<u16>(212) = 3;
      { disp_mdl2_custom( P(&t->at<u8>(136)), 194, 0, 0xFFFFFFFF, 3, 0.0f, 0.0f, t->at<u16>(212)); return; }
    }
  }
  else
  {
    if ( v1 == 849 )
    {
      t->at<u16>(212) = P(t->at<u32>(200));
      if ( t->at<u16>(212) == 4 )
        t->at<u16>(212) = 3;
    }
    else if ( v1 < 849 )
    {
      return;
    }
    if ( !g_pauseCount && t->at<u16>(268) == 360 )
      t->at<u8>(24) = 0;
    { mdl_type01_move(P(t), P((gc<u8>(0x803BAF98)))); return; }
  }
  return;
}

// 801BA2B4 effect043_move__FP7task_st
void effect043_move(task_st* t) {
    s8 v2 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  if ( !g_pauseCount )
  {
    v2 = mem<u8>(a1 + 24);
    if ( v2 == 1 )
    {
      a1 = P(mem<u32>(a1 + 196));
      if ( !mem<u32>(a1) )
        t->at<u8>(24) = P(v2 + 1);
    }
    else if ( v2 >= 1 )
    {
      if ( v2 < 3 )
        return kill_task(P(a1));
    }
    else if ( v2 >= 0 )
    {
      set_seq3(P((gc<u8>(0x803BACC8))), P(a1 + 260));
      ++t->at<u8>(24);
    }
    do
    {
      if ( t->at<u16>(266) )
        break;
      do_seq3(P(&t->at<u8>(260)));
      a1 = P((u32)t->at<s16>(270));
      if ( (s16)a1 >= 0 )
      {
        if ( t->at<u16>(282) )
        {
          unit_matrix(P(&t->at<u8>(88)));
          trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
          v6 = t->at<s16>(278) ^ 0x80000000;
          make_eparts( t->at<u16>(270), 0.0f, 0.0f, 0.0f, (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(88)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
        }
        else
        {
          v5 = t->at<s16>(278) ^ 0x80000000;
          v4 = t->at<s16>(274) ^ 0x80000000;
          make_eparts( (s16)a1, t->at<f32>(44), (f32)(t->at<f32>(48) + (f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000))), t->at<f32>(52), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), nullptr, P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(270) = -1;
      }
    }
    while ( t->at<u16>(264) );
  }
  return;
}

// 801BA480 eparts306_move__FP7task_st
void eparts306_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    u32 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;

  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) != 1 )
    {
      if ( !t->at<u8>(24) )
      {
        t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803BB228))), t->at<u16>(40)));
        set_seq2(P(mem<u32>((u32)((gc<u8>(0x803BB228))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
        set_seq2(P(mem<u32>((u32)((gc<u8>(0x803BB228))) + 4 * (5 * t->at<s16>(496) + 3))), P(&t->at<u8>(284)));
        set_seq(P(mem<u32>((u32)((gc<u8>(0x803BB228))) + 4 * (5 * t->at<s16>(496) + 4))), P(&t->at<u8>(308)));
        ++t->at<u8>(24);
      }
      goto LABEL_15;
    }
    do_seq2(P(&t->at<u8>(260)));
    do_seq2(P(&t->at<u8>(284)));
    do_seq(P(&t->at<u8>(308)));
    if ( t->at<u16>(266) && !t->at<u8>(28) )
    {
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x803BB228))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x803BB228))) + 4 * (5 * t->at<s16>(496) + 3))), P(&t->at<u8>(284)));
    }
    if ( !(rol32((t->at<s16>(268) << 27) - ((u32)t->at<s16>(268) >> 31), 5) + ((u32)t->at<s16>(268) >> 31)) && t->at<u8>(28) == 1 )
    {
      return kill_task(P(t));
    }
    v3 = mem<u32>(t->at<u32>(196));
    if ( v3 == 2 )
    {
      t->at<u8>(28) = 1;
    }
    else if ( v3 == 3 && !t->at<u8>(28) )
    {
      return kill_task(P(t));
    }
  }
LABEL_15:
  result = t->at<u32>(196);
  if ( mem<u32>(result) )
  {
    unit_matrix(P(&t->at<u8>(88)));
    v5 = t->at<s16>(272) ^ 0x80000000;
    scale_matrix( (f32)((f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)) / 100.0f), (f32)((f32)((f64)(s32)(t->at<s16>(274))) / 100.0f), (f32)((f32)((f64)(s32)(t->at<s16>(276))) / 100.0f), P(&t->at<u8>(88)));
    v6 = t->at<s16>(296) ^ 0x80000000;
    rot_x_matrix( (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) / 10.0f)) / 360.0), P(&t->at<u8>(88)));
    v7 = t->at<s16>(298) ^ 0x80000000;
    rot_y_matrix( (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000)) / 10.0f)) / 360.0), P(&t->at<u8>(88)));
    v8 = t->at<s16>(300) ^ 0x80000000;
    rot_z_matrix( (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)) / 10.0f)) / 360.0), P(&t->at<u8>(88)));
    scale_matrix(t->at<f32>(60), t->at<f32>(60), t->at<f32>(60), P(&t->at<u8>(88)));
    trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
    v4 = set_rgba(mem<u32>((u32)((gc<u8>(0x803BB228))) + 4 * (5 * t->at<s16>(496) + 1)), t->at<u16>(278));
    { disp_mdl2_custom2( P(&t->at<u8>(88)), mem<u16>((u32)((gc<u8>(0x803BB228))) + 2 * (10 * t->at<s16>(496) + 1)), t->at<u16>(318), v4, 3, 0.0f, 0.0f, 0); return; }
  }
  return;
}

// 801BA824 eparts304_move__FP7task_st
void eparts304_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    u32 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;

  if ( g_pauseCount )
  {
LABEL_18:
    result = t->at<u32>(196);
    if ( mem<u32>(result) )
    {
      unit_matrix(P(&t->at<u8>(88)));
      v5 = t->at<s16>(272) ^ 0x80000000;
      scale_matrix( (f32)((f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)) / 100.0f), (f32)((f32)((f64)(s32)(t->at<s16>(274))) / 100.0f), (f32)((f32)((f64)(s32)(t->at<s16>(276))) / 100.0f), P(&t->at<u8>(88)));
      v6 = t->at<s16>(296) ^ 0x80000000;
      rot_x_matrix( (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) / 10.0f)) / 360.0), P(&t->at<u8>(88)));
      v7 = t->at<s16>(298) ^ 0x80000000;
      rot_y_matrix( (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000)) / 10.0f)) / 360.0), P(&t->at<u8>(88)));
      v8 = t->at<s16>(300) ^ 0x80000000;
      rot_z_matrix( (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)) / 10.0f)) / 360.0), P(&t->at<u8>(88)));
      scale_matrix(t->at<f32>(60), t->at<f32>(60), t->at<f32>(60), P(&t->at<u8>(88)));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
      v4 = set_rgba(mem<u32>((u32)((gc<u8>(0x803BB228))) + 4 * (5 * t->at<s16>(496) + 1)), t->at<u16>(278));
      { disp_mdl2_custom2( P(&t->at<u8>(88)), mem<u16>((u32)((gc<u8>(0x803BB228))) + 2 * (10 * t->at<s16>(496) + 1)), 0, v4, 3, 0.0f, 0.0f, 0); return; }
    }
    return;
  }
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803BB228))), t->at<u16>(40)));
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x803BB228))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x803BB228))) + 4 * (5 * t->at<s16>(496) + 3))), P(&t->at<u8>(284)));
      t->at<u8>(28) = 0;
      ++t->at<u8>(24);
    }
    goto LABEL_18;
  }
  do_seq2(P(&t->at<u8>(260)));
  do_seq2(P(&t->at<u8>(284)));
  if ( t->at<u16>(266) && !t->at<u8>(28) )
  {
    set_seq2(P(mem<u32>((u32)((gc<u8>(0x803BB228))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
    set_seq2(P(mem<u32>((u32)((gc<u8>(0x803BB228))) + 4 * (5 * t->at<s16>(496) + 3))), P(&t->at<u8>(284)));
  }
  if ( rol32((t->at<s16>(268) << 27) - ((u32)t->at<s16>(268) >> 31), 5) + ((u32)t->at<s16>(268) >> 31) || t->at<u8>(28) != 1 )
  {
    v3 = mem<u32>(t->at<u32>(196));
    if ( v3 == 2 )
    {
      t->at<u8>(28) = 1;
    }
    else if ( v3 == 3 && !t->at<u8>(28) )
    {
      return kill_task(P(t));
    }
    goto LABEL_18;
  }
  if ( t->at<u16>(40) == 854 )
    make_efc( 45, 0, P(t->at<u32>(196)), P(t->at<u32>(200)), P(t->at<u32>(12)), t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), t->at<f32>(56));
  t->at<u8>(28) = 0;
  return kill_task(P(t));
}

// 801BABE4 effect044_move__FP7task_st
void effect044_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803BAFE8))), P(&t->at<u8>(260)));
      t->at<f32>(60) = 0.8f;
      t->at<u32>(32) = 0;
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        v3 = t->at<s16>(278) ^ 0x80000000;
        make_eparts( result, t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v3)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), nullptr, P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    return kill_task(P(t));
  }
  return;
}

// 801BACFC eparts307_move__FP7task_st
void eparts307_move(task_st* t) {
    s32 v1 = 0;

  v1 = t->at<s16>(40);
  if ( v1 == 860 )
    goto LABEL_9;
  if ( v1 < 860 )
  {
    if ( v1 != 857 )
    {
      if ( v1 >= 857 )
      {
        t->at<u16>(42) |= 1u;
        { mdl_type01_move(P(t), P((gc<u8>(0x803BB4B8)))); return; }
      }
      return;
    }
LABEL_9:
    t->at<u16>(42) |= 1u;
    { mdl_type02_move(P(t), P((gc<u8>(0x803BB4B8)))); return; }
  }
  if ( v1 < 862 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 1.0f;
      t->at<u32>(484) = 20;
      t->at<u32>(480) = -16776961;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = 255;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x803BB4B8)))); return; }
  }
  return;
}

// 801BADC0 effect045_move__FP7task_st
void effect045_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803BB268))), P(&t->at<u8>(260)));
      t->at<f32>(60) = 0.7f;
      ++t->at<u8>(24);
    }
    while ( 1 )
    {
      do_seq3(P(&t->at<u8>(260)));
      if ( t->at<u16>(266) )
        break;
      if ( t->at<u16>(268) == 12 )
        mem<u32>(t->at<u32>(196)) = 0;
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        v3 = t->at<s16>(278) ^ 0x80000000;
        make_eparts( result, t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v3)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), nullptr, nullptr, P(t->at<u32>(200)), P(t));
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    mem<u32>(t->at<u32>(196)) = 0;
    return kill_task(P(t));
  }
  return;
}

// 801BAEF4 eparts332_move__FP7task_st
void eparts332_move(task_st* t) {
    s32 v3 = 0;
    f64 v4 = 0;
    s32 v5 = 0;
    f64 v6 = 0;
    s32 v8 = 0;
    f64 v9 = 0;
    u32 v10 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;

  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      do_seq2(P(&t->at<u8>(260)));
      if ( t->at<u16>(266) )
      {
        kill_task(P(t));
        goto LABEL_9;
      }
    }
    else if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803BB910))), t->at<u16>(40)));
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x803BB910))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
      v3 = game_rand();
      v4 = get_cos((s32)(((f64)(s32)(((v3 % 360) << 16))) / 360.0));
      t->at<f32>(44) = ppc_fmadds((f32)(500.0f * t->at<f32>(56)), (f32)v4, t->at<f32>(44));
      v5 = game_rand();
      v6 = get_sin((s32)(((f64)(s32)(((v5 % 360) << 16))) / 360.0));
      t->at<f32>(52) = ppc_fmadds((f32)(500.0f * t->at<f32>(56)), (f32)v6, t->at<f32>(52));
      t->at<u16>(242) = P((s16)game_rand() % 360);
      ++t->at<u8>(24);
    }
  }
  t->at<f32>(48) = ppc_fnmsubs(20.0f, t->at<f32>(56), t->at<f32>(48));
  ++t->at<u16>(242);
  unit_vector3d(P(&t->at<u8>(228)));
  rot_trans_vect(P(&t->at<u8>(228)), P(&t->at<u8>(228)), P(t->at<u32>(184)));
  if ( t->at<u8>(24) )
  {
    v8 = t->at<s16>(278);
    v14 = v8 ^ 0x80000000;
    v9 = (f32)(t->at<f32>(56) * (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v14)) ^ 0x80000000)) * t->at<f32>(60)) / 100.0f));
    v10 = set_rgba(mem<u32>((u32)((gc<u8>(0x803BB910))) + 4 * (5 * t->at<s16>(496) + 1)), v8);
    v13 = t->at<s16>(276) ^ 0x80000000;
    v12 = (t->at<s16>(242) << 16) ^ 0x80000000;
    disp_sprite3d2( (f32)(t->at<f32>(44) + t->at<f32>(228)), (f32)(t->at<f32>(48) + t->at<f32>(232)), (f32)(t->at<f32>(52) + t->at<f32>(236)), 0, (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v13)) ^ 0x80000000)) / 10.0f)) / 360.0) + (s32)(((f64)(s32)(((u32)(s64)(v12)) ^ 0x80000000)) / 360.0), mem<u16>((u32)((gc<u8>(0x803BB910))) + 2 * (10 * t->at<s16>(496) + 1)), t->at<u16>(270), v9, v9, v10);
  }
LABEL_9:
  return;
}

// 801BB244 eparts320_move__FP7task_st
void eparts320_move(task_st* t) {
    s32 v1 = 0;
    s32 v2 = 0;
    f64 v3 = 0;

  if ( !t->at<u8>(24) )
  {
    v1 = t->at<s16>(40);
    if ( v1 < 1285 && v1 >= 1283 )
      t->at<u16>(42) |= 1u;
  }
  v2 = t->at<s16>(40);
  if ( v2 == 1282 )
    { mdl_type00_move(P(t), P((gc<u8>(0x803BB910)))); return; }
  if ( v2 >= 1282 )
  {
    if ( v2 < 1285 )
    {
      if ( !t->at<u8>(24) )
      {
        v3 = 0.0f;
        t->at<f32>(488) = 0.0f;
        t->at<f32>(484) = v3;
        t->at<f32>(480) = v3;
        t->at<f32>(476) = v3;
        t->at<f32>(472) = v3;
        t->at<f32>(468) = v3;
      }
      { sp3d_type03_move(P(t), P((gc<u8>(0x803BB910)))); return; }
    }
  }
  else if ( v2 == 870 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 0.8f;
      t->at<u32>(480) = -1;
      t->at<u32>(476) = 0xFFFF;
      t->at<u32>(472) = 0xFFFF;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { mdl_type04_move(P(t), P((gc<u8>(0x803BB910)))); return; }
  }
  else if ( v2 >= 870 && v2 < 874 )
  {
    { mdl_type00_move(P(t), P((gc<u8>(0x803BB910)))); return; }
  }
  return;
}

// 801BB354 effect047_move__FP7task_st
void effect047_move(task_st* t) {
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
      set_seq3(P((gc<u8>(0x803BB520))), P(&t->at<u8>(260)));
      if ( (t->at<u16>(42) & 0x40) == 0 && v3 )
        t->at<f32>(56) = t->at<f32>(56) * mem<f32>(gc<u8>(0x8037C4D4) + 4 * (7 * (s16)get_efc_setpos_no(mem<u16>(v3 + 184)) + 6));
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

// 801BB4E0 eparts324_move__FP7task_st
void eparts324_move(task_st* t) {
    s32 v1 = 0;
    s32 v2 = 0;
    f64 v3 = 0;

  if ( !t->at<u8>(24) )
  {
    t->at<f32>(60) = 1.2f;
    v1 = t->at<s16>(40);
    if ( v1 < 1288 && v1 >= 1286 )
      t->at<u16>(42) |= 1u;
  }
  v2 = t->at<s16>(40);
  if ( v2 >= 882 )
  {
    if ( v2 == 1285 )
      { mdl_type00_move(P(t), P((gc<u8>(0x803BBFD0)))); return; }
    if ( v2 >= 1285 && v2 < 1288 )
    {
      if ( !t->at<u8>(24) )
      {
        v3 = 0.0f;
        t->at<f32>(488) = 0.0f;
        t->at<f32>(484) = v3;
        t->at<f32>(480) = v3;
        t->at<f32>(476) = v3;
        t->at<f32>(472) = v3;
        t->at<f32>(468) = v3;
      }
      { sp3d_type03_move(P(t), P((gc<u8>(0x803BBFD0)))); return; }
    }
  }
  else if ( v2 == 874 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 0.8f;
      t->at<u32>(480) = -1;
      t->at<u32>(476) = 0xFFFF;
      t->at<u32>(472) = 0xFFFF;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { mdl_type04_move(P(t), P((gc<u8>(0x803BBFD0)))); return; }
  }
  else if ( v2 >= 874 )
  {
    if ( v2 < 879 )
      { mdl_type01_move(P(t), P((gc<u8>(0x803BBFD0)))); return; }
    { mdl_type00_move(P(t), P((gc<u8>(0x803BBFD0)))); return; }
  }
  return;
}

// 801BB610 effect048_move__FP7task_st
void effect048_move(task_st* t) {
    s32 result = 0;
    s32 v5 = 0;
    s32 v7 = 0;
    f64 v8 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;

  v5 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803BB9B0))), P(&t->at<u8>(260)));
      if ( (t->at<u16>(42) & 0x40) == 0 && v5 )
        t->at<f32>(56) = t->at<f32>(56) * mem<f32>(gc<u8>(0x8037C4D4) + 4 * (7 * (s16)get_efc_setpos_no(mem<u16>(v5 + 184)) + 6));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( result == 882 )
        {
          v7 = 0;
          v8 = 100.0f;
          do
          {
            v14 = t->at<s16>(278) ^ 0x80000000;
            v11 = t->at<s16>(272) ^ 0x80000000;
            make_eparts( t->at<u16>(270), (f32)((f64)(s32)(((u32)(s64)(v11)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(274))), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v14)) ^ 0x80000000)) / (f32)v8) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P(t->at<u32>(200)), P(t));
            ++v7;
          }
          while ( v7 < 5 );
        }
        else if ( !t->at<u16>(282) )
        {
          v12 = t->at<s16>(278) ^ 0x80000000;
          v13 = t->at<s16>(274) ^ 0x80000000;
          v15 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v15)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v13)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v12)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        goto LABEL_18;
    }
    kill_task(P(t));
  }
LABEL_18:
  return;
}

// 801BB870 eparts394_move__FP7task_st
void eparts394_move(task_st* t) {
    s32 v1 = 0;
    u32* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;

  if ( !t->at<u8>(24) )
  {
    v2 = P(t->at<u32>(196));
    if ( v2 )
      t->at<u32>(332) = P(mem<u32>(v2));
    else
      t->at<u32>(332) = 0;
  }
  v3 = t->at<u32>(332);
  if ( v3 == 2 )
  {
    v1 = -1808495617;
  }
  else if ( v3 >= 2 )
  {
    if ( v3 == 4 )
      v1 = -85589761;
  }
  else if ( v3 )
  {
    if ( v3 >= 0 )
      v1 = 778579199;
  }
  else
  {
    v1 = 676053247;
  }
  v4 = t->at<s16>(40);
  if ( v4 == 945 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 1.0f;
      t->at<u32>(484) = 20;
      t->at<u32>(480) = P(v1);
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = 255;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x803BC220)))); return; }
  }
  if ( v4 == 944 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 0.7f;
      t->at<u32>(484) = 20;
      t->at<u32>(480) = 255;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = P(v1);
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x803BC220)))); return; }
  }
  return;
}

// 801BB9A8 eparts357_move__FP7task_st
void eparts357_move(task_st* t) {
    s32 v1 = 0;
    u32 v2 = 0;
    u32 v3 = 0;
    u32* v5 = nullptr;
    f64 v7 = 0;
    u32 v8 = 0;
    f64 v9 = 0;
    u32* v10 = nullptr;
    s32 v12 = 0;
    s32 v13 = 0;
    u32 v14 = 0;
    s32 v15 = 0;
    u32 v16 = 0;
    s32 v17 = 0;
    u32 v18 = 0;
    s32 v19 = 0;
    u32 v20 = 0;
    s32 v21 = 0;
    u32 v22 = 0;
    f64 v24 = 0;
    f64 v25 = 0;
    f64 v26 = 0;
    f64 v27 = 0;
    f64 v28 = 0;
    f64 v29 = 0;
    f64 v30 = 0;
    f64 v31 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  if ( !g_pauseCount )
  {
    if ( mem<u8>(a1 + 24) == 1 )
    {
      do_seq2(P(a1 + 260));
      if ( t->at<u16>(266) )
        return kill_task(P(t));
      t->at<f32>(44) = t->at<f32>(44) + t->at<f32>(228);
      t->at<f32>(48) = t->at<f32>(48) + t->at<f32>(232);
      t->at<f32>(52) = t->at<f32>(52) + t->at<f32>(236);
      t->at<u16>(240) += t->at<u16>(246);
      t->at<u16>(244) += t->at<u16>(250);
      a1 = P(t->at<u32>(36));
      t->at<u32>(36) = P(a1 - 1);
      if ( (s32)(a1 - 1) >= 0 )
      {
        a1 = P((u32)(t->at<u32>(336) ^ 0x80000000));
        t->at<f32>(228) = t->at<f32>(228) - (f32)((f64)(s32)(((u32)a1) ^ 0x80000000));
        v31 = t->at<u32>(340) ^ 0x80000000;
        t->at<f32>(232) = t->at<f32>(232) - (f32)((f64)(s32)(((u32)(s64)(v31)) ^ 0x80000000));
        v30 = t->at<u32>(344) ^ 0x80000000;
        t->at<f32>(236) = t->at<f32>(236) - (f32)((f64)(s32)(((u32)(s64)(v30)) ^ 0x80000000));
      }
    }
    else if ( !mem<u8>(a1 + 24) )
    {
      mem<u16>(a1 + 496) = P(get_set_no(P((gc<u8>(0x803BC220))), mem<u16>(a1 + 40)));
      set_seq2(P(mem<u32>(gc<u8>(0x803BC220) + 1 * (20 * t->at<s16>(496) + 8))), P(&t->at<u8>(260)));
      v5 = P(t->at<u32>(200));
      v24 = rnd(70) ^ 0x80000000;
      t->at<f32>(228) = t->at<f32>(56) * (f32)((f64)(s32)(((u32)(s64)(v24)) ^ 0x80000000));
      v25 = rnd(70) ^ 0x80000000;
      t->at<f32>(232) = t->at<f32>(56) * (f32)((f64)(s32)(((u32)(s64)(v25)) ^ 0x80000000));
      v26 = rnd(70) ^ 0x80000000;
      v7 = 360.0;
      t->at<f32>(236) = t->at<f32>(56) * (f32)((f64)(s32)(((u32)(s64)(v26)) ^ 0x80000000));
      v27 = (2359296 * mem<u32>(v5)) ^ 0x80000000;
      { const u32 mw_ = static_cast<u32>(P((u16)(s32)(((f64)(s32)(((u32)(s64)(v27)) ^ 0x80000000)) / v7))); t->at<u16>(240) = static_cast<u16>(mw_ >> 16); t->at<u16>(242) = static_cast<u16>(mw_ >> 0); }
      t->at<u16>(244) = 0x4000;
      v28 = ((game_rand() % 7 + 6) << 16) ^ 0x80000000;
      t->at<u16>(246) = P((s32)(((f64)(s32)(((u32)(s64)(v28)) ^ 0x80000000)) / 360.0));
      t->at<u16>(250) = P((s32)(((f64)(s32)((rnd(2) << 16))) / 360.0));
      v29 = (game_rand() % 100 + 50) ^ 0x80000000;
      t->at<f32>(56) = t->at<f32>(56) * (f32)((f32)((f64)(s32)(((u32)(s64)(v29)) ^ 0x80000000)) / 100.0f);
      v8 = game_rand();
      v9 = 15.0f;
      t->at<u32>(332) = P(rol32((v8 << 30) - (v8 >> 31), 2) + (v8 >> 31));
      t->at<u32>(336) = P((s32)(f32)(t->at<f32>(228) / (f32)v9));
      t->at<u32>(340) = P((s32)(f32)(t->at<f32>(232) / (f32)v9));
      t->at<u32>(344) = P((s32)(f32)(t->at<f32>(236) / (f32)v9));
      v10 = P(t->at<u32>(196));
      if ( v10 )
        t->at<u32>(348) = P(mem<u32>(v10));
      else
        t->at<u32>(348) = 0;
      t->at<u32>(36) = 14;
      ++t->at<u8>(24);
    }
  }
  if ( t->at<u8>(24) )
  {
    v12 = t->at<u32>(332);
    if ( v12 == 2 )
    {
      { u64 id_ = name2id("S_CRST07"); v17 = (u32)(id_ >> 32); v18 = (u32)id_; }
      v2 = v18;
      v1 = v17;
    }
    else if ( v12 >= 2 )
    {
      if ( v12 < 4 )
      {
        { u64 id_ = name2id("S_CRST08"); v19 = (u32)(id_ >> 32); v20 = (u32)id_; }
        v2 = v20;
        v1 = v19;
      }
    }
    else if ( v12 )
    {
      if ( v12 >= 0 )
      {
        { u64 id_ = name2id("S_CRST06"); v15 = (u32)(id_ >> 32); v16 = (u32)id_; }
        v2 = v16;
        v1 = v15;
      }
    }
    else
    {
      { u64 id_ = name2id("S_CRST05"); v13 = (u32)(id_ >> 32); v14 = (u32)id_; }
      v2 = v14;
      v1 = v13;
    }
    v21 = t->at<u32>(348);
    if ( v21 == 2 )
    {
      v3 = -1808495617;
    }
    else if ( v21 >= 2 )
    {
      if ( v21 == 4 )
        v3 = -85589761;
    }
    else if ( v21 )
    {
      if ( v21 >= 0 )
        v3 = 778579199;
    }
    else
    {
      v3 = 676053247;
    }
    unit_matrix(P(&t->at<u8>(88)));
    rot_x_matrix(t->at<u16>(244), P(&t->at<u8>(88)));
    rot_y_matrix(t->at<u16>(240), P(&t->at<u8>(88)));
    rot_z_matrix(t->at<u16>(242), P(&t->at<u8>(88)));
    scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
    trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
    v22 = set_rgba(v3, t->at<u16>(272));
    return disp_mdl2(P(&t->at<u8>(88)), ((u64)(v1) << 32 | (u32)(v2)), v22, 3, 20, 0, 0.0f, 0.0f, 0);
  }
  return;
}

// 801BBF18 effect049_move__FP7task_st
void effect049_move(task_st* t) {
    s32 result = 0;
    u8* v3 = nullptr;
    s32 v4 = 0;
    u8* v5 = nullptr;
    s32 i = 0;
    s32 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;

  v3 = P(&t->at<u8>(24));
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !*v3 )
    {
      set_seq3(P((gc<u8>(0x803BC0B0))), P(v3 + 236));
      ++*v3;
    }
    while ( !at<u16>(v3, 242) )
    {
      do_seq3(P(v3 + 236));
      result = at<s16>(v3, 246);
      if ( (result & 0x8000u) == 0 )
      {
        if ( result < 2574 )
        {
          v4 = 1;
          if ( result == 907 )
            v4 = 10;
          v5 = P(v3);
          for ( i = 0; i < v4; ++i )
          {
            at<u32>(v5, 308) = P(i);
            at<u32>(v3, 176) = P(v5 + 308);
            v7 = at<s16>(v3, 246);
            if ( v7 == 907 )
            {
              unit_matrix(P(v3 + 112));
              v11 = at<s16>(v3, 254) ^ 0x80000000;
              v8 = at<s16>(v3, 248) ^ 0x80000000;
              v9 = at<s16>(v3, 250) ^ 0x80000000;
              make_eparts( at<u16>(v3, 246), (f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)), at<f32>(v3, 32), at<f32>(v3, 20)), (f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)), at<f32>(v3, 32), at<f32>(v3, 24)), (f32)ppc_fmadds((f32)((f64)(s32)(at<s16>(v3, 252))), at<f32>(v3, 32), at<f32>(v3, 28)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v11)) ^ 0x80000000)) / 100.0f) * at<f32>(v3, 32)), P(v3 + 112), P(mem<u32>(reinterpret_cast<u8*>(v3) + 172)), P(mem<u32>(reinterpret_cast<u8*>(v3) + 176)), P(t));
            }
            else
            {
              v10 = at<s16>(v3, 250) ^ 0x80000000;
              make_eparts( v7, (f32)ppc_fmadds((f32)((f64)(s32)(at<s16>(v3, 248))), at<f32>(v3, 32), at<f32>(v3, 20)), (f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)), at<f32>(v3, 32), at<f32>(v3, 24)), (f32)ppc_fmadds((f32)((f64)(s32)(at<s16>(v3, 252))), at<f32>(v3, 32), at<f32>(v3, 28)), (f32)((f32)((f32)((f64)(s32)(at<s16>(v3, 254))) / 100.0f) * at<f32>(v3, 32)), nullptr, P(mem<u32>(reinterpret_cast<u8*>(v3) + 172)), P(mem<u32>(reinterpret_cast<u8*>(v3) + 176)), P(t));
            }
            v5 += 4;
          }
        }
        else
        {
          unit_matrix(P(v3 + 64));
          result = make_particle( at<u16>(v3, 246), at<f32>(v3, 20), at<f32>(v3, 24), at<f32>(v3, 28), 1.0f, P(v3 + 64), P(mem<u32>(reinterpret_cast<u8*>(v3) + 172)), nullptr, P(t));
        }
        at<u16>(v3, 246) = -1;
      }
      if ( !at<u16>(v3, 240) )
        return;
    }
    return kill_task(P(t));
  }
  return;
}

// 801BC19C eparts388_move__FP7task_st
void eparts388_move(task_st* t) {
    s32 v2 = 0;
    s32 result = 0;
    u32 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;

  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      do_seq2(P(&t->at<u8>(260)));
      do_seq2(P(&t->at<u8>(284)));
      if ( t->at<u16>(266) )
      {
        set_seq2(P(mem<u32>((u32)((gc<u8>(0x803BC460))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
        set_seq2(P(mem<u32>((u32)((gc<u8>(0x803BC460))) + 4 * (5 * t->at<s16>(496) + 3))), P(&t->at<u8>(284)));
      }
      v2 = mem<u32>(t->at<u32>(196));
      if ( v2 == 2 || v2 == 3 )
        return kill_task(P(t));
    }
    else if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803BC460))), t->at<u16>(40)));
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x803BC460))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x803BC460))) + 4 * (5 * t->at<s16>(496) + 3))), P(&t->at<u8>(284)));
      t->at<u32>(32) = 0;
      ++t->at<u8>(24);
    }
  }
  result = t->at<u32>(32);
  t->at<u32>(32) = P(result + 1);
  if ( result >= 2 )
  {
    result = t->at<u32>(196);
    if ( mem<u32>(result) )
    {
      unit_matrix(P(&t->at<u8>(88)));
      v5 = t->at<s16>(272) ^ 0x80000000;
      scale_matrix( (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)) * t->at<f32>(60)) / 100.0f), (f32)((f32)((f32)((f64)(s32)(t->at<s16>(274))) * t->at<f32>(60)) / 100.0f), (f32)((f32)((f32)((f64)(s32)(t->at<s16>(276))) * t->at<f32>(60)) / 100.0f), P(&t->at<u8>(88)));
      v6 = t->at<s16>(296) ^ 0x80000000;
      rot_x_matrix( (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) / 10.0f)) / 360.0), P(&t->at<u8>(88)));
      v7 = t->at<s16>(298) ^ 0x80000000;
      rot_y_matrix( (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000)) / 10.0f)) / 360.0), P(&t->at<u8>(88)));
      v8 = t->at<s16>(300) ^ 0x80000000;
      rot_z_matrix( (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)) / 10.0f)) / 360.0), P(&t->at<u8>(88)));
      scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
      v4 = set_rgba(mem<u32>((u32)((gc<u8>(0x803BC460))) + 4 * (5 * t->at<s16>(496) + 1)), t->at<u16>(278));
      { disp_mdl2_custom( P(&t->at<u8>(88)), mem<u16>((u32)((gc<u8>(0x803BC460))) + 2 * (10 * t->at<s16>(496) + 1)), 0, v4, 3, 0.0f, t->at<f32>(64), (s32)t->at<f32>(68)); return; }
    }
  }
  return;
}

// 801BC4F8 effect050_move__FP7task_st
void effect050_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      unit_matrix(P(&t->at<u8>(88)));
    }
    else if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803BC260))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        v3 = t->at<s16>(278) ^ 0x80000000;
        make_eparts( result, t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v3)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(88)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    return kill_task(P(t));
  }
  return;
}

// 801BC60C eparts397_move__FP7task_st
void eparts397_move(task_st* t) {
    alignas(8) u8 frame_[288] = {};  // original stack layout
    u32 (&v49)[15] = *reinterpret_cast<u32 (*)[15]>(frame_ + 8);
    f32& v50 = *reinterpret_cast<f32*>(frame_ + 68);
    f32& v51 = *reinterpret_cast<f32*>(frame_ + 72);
    f32& v52 = *reinterpret_cast<f32*>(frame_ + 76);
    f32& v53 = *reinterpret_cast<f32*>(frame_ + 80);
    f32& v54 = *reinterpret_cast<f32*>(frame_ + 84);
    f32& v55 = *reinterpret_cast<f32*>(frame_ + 88);
    f32& v56 = *reinterpret_cast<f32*>(frame_ + 92);
    f32& v57 = *reinterpret_cast<f32*>(frame_ + 96);
    f32& v58 = *reinterpret_cast<f32*>(frame_ + 100);
    f32& v59 = *reinterpret_cast<f32*>(frame_ + 104);
    f32& v60 = *reinterpret_cast<f32*>(frame_ + 108);
    f32& v61 = *reinterpret_cast<f32*>(frame_ + 112);
    f32& v62 = *reinterpret_cast<f32*>(frame_ + 116);
    f32& v63 = *reinterpret_cast<f32*>(frame_ + 120);
    f32& v64 = *reinterpret_cast<f32*>(frame_ + 124);
    f64& v65 = *reinterpret_cast<f64*>(frame_ + 128);
    f64& v66 = *reinterpret_cast<f64*>(frame_ + 136);
    f64& v67 = *reinterpret_cast<f64*>(frame_ + 144);
    s32& v68 = *reinterpret_cast<s32*>(frame_ + 152);
    s32& v69 = *reinterpret_cast<s32*>(frame_ + 156);
    s32& v70 = *reinterpret_cast<s32*>(frame_ + 160);
    s32& v71 = *reinterpret_cast<s32*>(frame_ + 164);
    s32& v72 = *reinterpret_cast<s32*>(frame_ + 168);
    s32& v73 = *reinterpret_cast<s32*>(frame_ + 172);
    s32& v74 = *reinterpret_cast<s32*>(frame_ + 176);
    u8* v3 = nullptr;
    s8 v4 = 0;
    s32 v5 = 0;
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
    f64 v20 = 0;
    f64 v21 = 0;
    s32 v22 = 0;
    f32* v23 = nullptr;
    f32* v24 = nullptr;
    f32* v25 = nullptr;
    f64 v27 = 0;
    s32 v28 = 0;
    f64 v29 = 0;
    s32 v30 = 0;
    f64 v31 = 0;
    f64 v32 = 0;
    f64 v33 = 0;
    f64 v34 = 0;
    f64 v35 = 0;
    f64 v36 = 0;
    s32 v37 = 0;
    f64 v38 = 0;
    f64 v39 = 0;
    s32 result = 0;
    f64 v41 = 0;
    u8* v42 = nullptr;
    f64 v43 = 0;
    f32* v44 = nullptr;
    s32 i = 0;
    u32 v46 = 0;

  v3 = P(&t->at<u8>(24));
  v74 = mem<s32>(gc<u8>(0x802734E8));
  v49[5] = mem<s32>(gc<u8>(0x802734E0));
  v68 = mem<s32>(gc<u8>(0x802734EC));
  v49[7] = mem<s32>(gc<u8>(0x802734E8));
  v69 = mem<s32>(gc<u8>(0x802734F0));
  v49[8] = mem<s32>(gc<u8>(0x802734EC));
  v70 = mem<s32>(gc<u8>(0x802734F4));
  v49[9] = mem<s32>(gc<u8>(0x802734F0));
  v71 = mem<s32>(gc<u8>(0x802734F8));
  v49[10] = mem<s32>(gc<u8>(0x802734F4));
  v72 = mem<s32>(gc<u8>(0x802734FC));
  v4 = t->at<u8>(24);
  v49[11] = mem<s32>(gc<u8>(0x802734F8));
  v49[12] = mem<s32>(gc<u8>(0x802734FC));
  v5 = t->at<u32>(12);
  v73 = mem<s32>(gc<u8>(0x80273500));
  v50 = mem<f32>(gc<u8>(0x80273490));
  v51 = mem<f32>(gc<u8>(0x80273494));
  v52 = mem<f32>(gc<u8>(0x80273498));
  v53 = mem<f32>(gc<u8>(0x8027349C));
  v54 = mem<f32>(gc<u8>(0x802734A0));
  v55 = mem<f32>(gc<u8>(0x802734A4));
  v56 = mem<f32>(gc<u8>(0x802734A8));
  v57 = mem<f32>(gc<u8>(0x802734AC));
  v58 = mem<f32>(gc<u8>(0x802734B0));
  v59 = mem<f32>(gc<u8>(0x802734B4));
  v60 = mem<f32>(gc<u8>(0x802734B8));
  v61 = mem<f32>(gc<u8>(0x802734BC));
  v62 = mem<f32>(gc<u8>(0x802734C0));
  v63 = mem<f32>(gc<u8>(0x802734C4));
  v64 = mem<f32>(gc<u8>(0x802734C8));
  v49[0] = mem<s32>(gc<u8>(0x802734CC));
  v49[1] = mem<s32>(gc<u8>(0x802734D0));
  v49[2] = mem<s32>(gc<u8>(0x802734D4));
  v49[3] = mem<s32>(gc<u8>(0x802734D8));
  v49[4] = mem<s32>(gc<u8>(0x802734DC));
  v49[6] = mem<s32>(gc<u8>(0x802734E4));
  v49[13] = mem<s32>(gc<u8>(0x80273500));
  v49[14] = mem<s32>(gc<u8>(0x80273504));
  if ( v4 == 2 )
  {
    v22 = t->at<s16>(26);
    if ( v22 >= 15 )
      *v3 = v4 + 1;
    else
      at<u16>(v3, 2) = P(v22 + 1);
    v23 = P((f32*)v3);
    v24 = P(&v50);
    v25 = P((f32*)v49);
    v27 = 15.0f;
    v28 = 5;
    do
    {
      v29 = mem<f32>(v24);
      v30 = at<s16>(v3, 2);
      v31 = (f32)(mem<f32>(v25) - mem<f32>(v24));
      v32 = mem<f32>(v24 + (1));
      v65 = v30 ^ 0x80000000;
      v33 = (f32)((f32)v31 / (f32)v27);
      v34 = mem<f32>(v24 + (2));
      v24 += 3;
      v35 = mem<f32>(v25 + (2));
      v36 = (f32)(mem<f32>(v25 + (1)) - (f32)v32);
      v25 += 3;
      mem<f32>(v23 + (10)) = ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v65)) ^ 0x80000000)), (f32)v33, (f32)v29);
      v66 = at<s16>(v3, 2) ^ 0x80000000;
      mem<f32>(v23 + (11)) = ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v66)) ^ 0x80000000)), (f32)((f32)v36 / (f32)v27), (f32)v32);
      v67 = at<s16>(v3, 2) ^ 0x80000000;
      mem<f32>(v23 + (12)) = ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v67)) ^ 0x80000000)), (f32)((f32)((f32)v35 - (f32)v34) / (f32)v27), (f32)v34);
      v23 += 3;
      --v28;
    }
    while ( v28 );
    goto LABEL_24;
  }
  if ( v4 < 2 )
  {
    if ( v4 )
    {
      if ( v4 < 0 )
        goto LABEL_24;
    }
    else
    {
      v6 = 1.0f;
      v7 = 0.0f;
      t->at<f32>(44) = 1.0f;
      t->at<f32>(48) = v6;
      t->at<f32>(364) = v7;
      t->at<u16>(26) = 0;
      t->at<f32>(32) = mem<f32>(v5 + 44);
      t->at<f32>(36) = mem<f32>(v5 + 48);
      t->at<f32>(40) = mem<f32>(v5 + 52);
      t->at<u32>(60) = P(mem<u32>(v5 + 196));
      ++*v3;
    }
    if ( mem<u32>(t->at<u32>(60)) == 1 )
    {
      t->at<u16>(26) = 0;
      ++*v3;
    }
    v8 = v51;
    t->at<f32>(64) = v50;
    v9 = v52;
    t->at<f32>(68) = v8;
    v10 = v53;
    t->at<f32>(72) = v9;
    v11 = v54;
    t->at<f32>(76) = v10;
    v12 = v55;
    t->at<f32>(80) = v11;
    v13 = v56;
    t->at<f32>(84) = v12;
    v14 = v57;
    t->at<f32>(88) = v13;
    v15 = v58;
    t->at<f32>(92) = v14;
    v16 = v59;
    t->at<f32>(96) = v15;
    v17 = v60;
    t->at<f32>(100) = v16;
    v18 = v61;
    t->at<f32>(104) = v17;
    v19 = v62;
    t->at<f32>(108) = v18;
    v20 = v63;
    t->at<f32>(112) = v19;
    v21 = v64;
    t->at<f32>(116) = v20;
    t->at<f32>(120) = v21;
    goto LABEL_24;
  }
  if ( v4 == 4 )
  {
    v39 = 100.0f;
    t->at<f32>(364) = t->at<f32>(364) + 3.0f;
    if ( t->at<f32>(364) >= v39 )
    {
      kill_task(P(t));
      goto LABEL_26;
    }
  }
  else if ( v4 < 4 )
  {
    v37 = t->at<s16>(26);
    if ( v37 >= 30 )
    {
      v38 = 9.0f;
      *v3 = v4 + 1;
      at<f32>(v3, 340) = v38;
    }
    else
    {
      at<u16>(v3, 2) = P(v37 + 1);
    }
  }
LABEL_24:
  v41 = 1.0f;
  v42 = P(v3);
  v43 = 100.0f;
  v44 = P((f32*)v3);
  for ( i = 0; i < 5; ++i )
  {
    at<f32>(v3, 28) = v41;
    at<f32>(v3, 32) = v41;
    unit_matrix(P(v42 + 100));
    scale_matrix( (f32)((f32)((f32)v43 * at<f32>(v3, 24)) / (f32)v43), (f32)((f32)((f32)v43 * at<f32>(v3, 24)) / (f32)v43), (f32)((f32)((f32)v43 * at<f32>(v3, 24)) / (f32)v43), P(v42 + 100));
    trans_matrix( (f32)(mem<f32>(v44 + (10)) + at<f32>(v3, 8)), (f32)(mem<f32>(v44 + (11)) + at<f32>(v3, 12)), (f32)(mem<f32>(v44 + (12)) + at<f32>(v3, 16)), P(v42 + 100));
    scale_matrix(at<f32>(v3, 20), at<f32>(v3, 20), at<f32>(v3, 20), P(v42 + 100));
    v67 = (s32)at<f32>(v3, 340);
    v46 = set_rgba(0xFFFF00FF, (s16)(u16)(s64)(v67));
    result = disp_mdl2_custom( P(v42 + 100), i + 199, 0, v46, 3, at<f32>(v3, 28), at<f32>(v3, 32), 0);
    v44 += 3;
    v42 += 48;
  }
LABEL_26:
  return;
}

// 801BCABC effect051_move__FP7task_st
void effect051_move(task_st* t) {
    alignas(8) u8 frame_[168] = {};  // original stack layout
    f32 (&v20)[3] = *reinterpret_cast<f32 (*)[3]>(frame_ + 8);
    VECTOR3D (&v21)[12] = *reinterpret_cast<VECTOR3D (*)[12]>(frame_ + 20);
    f64& v22 = *reinterpret_cast<f64*>(frame_ + 32);
    s64& v23 = *reinterpret_cast<s64*>(frame_ + 40);
    s64& v24 = *reinterpret_cast<s64*>(frame_ + 48);
    s64& v25 = *reinterpret_cast<s64*>(frame_ + 56);
    s32 result = 0;
    f64 v3 = 0;
    s32 v4 = 0;
    u32 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    u8* v11 = nullptr;
    u32 v12 = 0;
    s32 v13 = 0;
    u32 v14 = 0;
    s32 v15 = 0;
    f64 v16 = 0;
    f64 v17 = 0;
    f64 v18 = 0;
    f64 v19 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803BC4A0))), P(&t->at<u8>(260)));
      v3 = 1.0f;
      ++t->at<u8>(24);
      t->at<f32>(56) = v3;
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( t->at<u16>(282) )
        {
          v10 = t->at<s16>(272);
          v11 = P(t->at<u32>(184));
          v22 = t->at<s16>(278) ^ 0x80000000;
          v12 = v10 ^ 0x80000000;
          v13 = t->at<s16>(274);
          v14 = v13 ^ 0x80000000;
          v15 = t->at<s16>(276);
          v24 = (u32)(v14);
          v16 = t->at<f32>(56);
          v25 = (u32)(v12);
          v17 = t->at<f32>(48);
          v18 = t->at<f32>(52);
          v19 = (f32)ppc_fmadds(t->at<f32>(44), (f32)v16, (f32)((f64)(s32)(((u32)(s64)(v25)) ^ 0x80000000)));
          v23 = (u32)(v15 ^ 0x80000000);
          make_eparts( result, v19, (f32)ppc_fmadds((f32)v17, (f32)v16, (f32)((f64)(s32)(((u32)(s64)(v24)) ^ 0x80000000))), (f32)ppc_fmadds((f32)v18, (f32)v16, (f32)((f64)(s32)(((u32)(s64)(v23)) ^ 0x80000000))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v22)) ^ 0x80000000)) / 100.0f) * (f32)v16), P(v11), P(t->at<u32>(196)), P(v11), P(t));
        }
        else
        {
          unit_matrix(P(&t->at<u8>(88)));
          v4 = t->at<s16>(276);
          v5 = t->at<s16>(274) ^ 0x80000000;
          v22 = t->at<s16>(272) ^ 0x80000000;
          v6 = t->at<f32>(44);
          v23 = (u32)(v5);
          v7 = t->at<f32>(52);
          v8 = (f32)((f32)((f64)(s32)(((u32)(s64)(v23)) ^ 0x80000000)) + t->at<f32>(48));
          v24 = (u32)(v4 ^ 0x80000000);
          trans_matrix( (f32)((f32)((f64)(s32)(((u32)(s64)(v22)) ^ 0x80000000)) + (f32)v6), v8, (f32)((f32)((f64)(s32)(((u32)(s64)(v24)) ^ 0x80000000)) + (f32)v7), P(&t->at<u8>(88)));
          scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
          unit_vector3d(P(v21));
          rot_trans_vect(P(v21), P((u8*)v20), P(&t->at<u8>(88)));
          v9 = t->at<s16>(278);
          v25 = v9 ^ 0x80000000;
          make_eparts( t->at<u16>(270), v20[0], v20[1], v20[2], (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v25)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), nullptr, P(t->at<u32>(196)), nullptr, P(t));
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

// 801BCD18 eparts379_move__FP7task_st
void eparts379_move(task_st* t) {
    u32* v4 = nullptr;
    f64 v5 = 0;
    f64 v6 = 0;
    u32 v7 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  if ( g_pauseCount )
    goto LABEL_9;
  if ( mem<u8>(a1 + 24) != 1 )
  {
    if ( !mem<u8>(a1 + 24) )
    {
      mem<u16>(a1 + 496) = P(get_set_no(P((u8*)(gc<u8>(0x803BCB30))), mem<u16>(a1 + 40)));
      set_seq(P(mem<u32>((u32)((gc<u8>(0x803BCB30))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
      unit_vector3d(P(&t->at<u8>(216)));
      rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(&t->at<u8>(136)));
      t->at<u32>(332) = -1;
      t->at<f32>(44) = t->at<f32>(44) + t->at<f32>(216);
      t->at<f32>(48) = t->at<f32>(48) + t->at<f32>(220);
      t->at<f32>(52) = t->at<f32>(52) + t->at<f32>(224);
      ++t->at<u8>(24);
    }
    goto LABEL_9;
  }
  do_seq(P(a1 + 260));
  if ( !t->at<u16>(266) )
  {
LABEL_9:
    if ( t->at<u8>(24) )
    {
      v5 = t->at<f32>(60);
      v6 = t->at<f32>(56);
      v7 = set_rgba(P(t->at<u32>(332)), t->at<u16>(278));
      v11 = t->at<s16>(276) ^ 0x80000000;
      v12 = t->at<s16>(272) ^ 0x80000000;
      disp_sprite3d2( (f32)(t->at<f32>(44) * (f32)v6), (f32)(t->at<f32>(48) * (f32)v6), (f32)(t->at<f32>(52) * (f32)v6), (s32)(f32)(-1000.0f * (f32)v6), (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v11)) ^ 0x80000000)) / 10.0f)) / 360.0), mem<u16>((u32)((gc<u8>(0x803BCB30))) + 2 * (10 * t->at<s16>(496) + 1)), t->at<u16>(270), (f32)((f32)v6 * (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v12)) ^ 0x80000000)) * (f32)v5) / 100.0f)), (f32)((f32)v6 * (f32)((f32)((f32)((f64)(s32)(t->at<s16>(274))) * (f32)v5) / 100.0f)), v7);
    }
    goto LABEL_11;
  }
  v4 = P(t->at<u32>(196));
  if ( v4 )
    mem<u32>(v4) = 0;
  kill_task(P(t));
LABEL_11:
  return;
}

// 801BCF58 eparts371_move__FP7task_st
void eparts371_move(task_st* t) {
    s32 v1 = 0;
    f64 v2 = 0;
    f64 v3 = 0;

  v1 = t->at<s16>(40);
  if ( v1 == 923 )
    goto LABEL_14;
  if ( v1 < 923 )
  {
    if ( v1 < 921 )
      return;
    { mdl_type01_move(P(t), P((gc<u8>(0x803BCB30)))); return; }
  }
  if ( v1 == 928 )
  {
LABEL_14:
    if ( !t->at<u8>(24) )
    {
      v2 = 0.0f;
      v3 = -0.05f;
      t->at<f32>(488) = 0.0f;
      t->at<f32>(484) = v2;
      t->at<f32>(480) = v2;
      t->at<f32>(476) = v2;
      t->at<f32>(472) = v3;
      t->at<f32>(468) = v2;
    }
    { mdl_type05_move(P(t), P((gc<u8>(0x803BCB30)))); return; }
  }
  else if ( v1 < 928 )
  {
    { mdl_type01_move(P(t), P((gc<u8>(0x803BCB30)))); return; }
  }
  return;
}

// 801BCFE4 effect052_move__FP7task_st
void effect052_move(task_st* t) {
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
      set_seq3(P((gc<u8>(0x803BC4E0))), P(&t->at<u8>(260)));
      unit_matrix(P(&t->at<u8>(88)));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
      if ( (t->at<u16>(42) & 0x40) == 0 && v3 )
        t->at<f32>(56) = t->at<f32>(56) * mem<f32>(gc<u8>(0x8037C4D4) + 4 * (7 * (s16)get_efc_setpos_no(mem<u16>(v3 + 184)) + 6));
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
          v4 = t->at<s16>(272) ^ 0x80000000;
          v5 = t->at<s16>(274) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(88)), nullptr, P(t->at<u32>(200)), P(t));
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

// 801BD18C eparts370_move__FP7task_st
void eparts370_move(task_st* t) {
    alignas(8) u8 frame_[200] = {};  // original stack layout
    VECTOR3D (&v12)[16] = *reinterpret_cast<VECTOR3D (*)[16]>(frame_ + 8);
    f64& v13 = *reinterpret_cast<f64*>(frame_ + 24);
    s64& v14 = *reinterpret_cast<s64*>(frame_ + 32);
    s64& v15 = *reinterpret_cast<s64*>(frame_ + 40);
    f64& v16 = *reinterpret_cast<f64*>(frame_ + 48);
    s32& v18 = *reinterpret_cast<s32*>(frame_ + 60);
    s32 v2 = 0;
    f64 v3 = 0;
    u32* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    u32 v7 = 0;
    f64 v8 = 0;
    s32 v9 = 0;
    u32 v10 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  if ( g_pauseCount )
  {
LABEL_15:
    if ( t->at<u8>(24) )
    {
      set_vector3d(P(v12), t->at<f32>(44), t->at<f32>(48), t->at<f32>(52));
      rot_trans_vect(P(v12), P(&t->at<u8>(216)), P(t->at<u32>(184)));
      unit_matrix(P(&t->at<u8>(88)));
      v6 = t->at<s16>(276);
      v7 = t->at<s16>(274) ^ 0x80000000;
      v13 = t->at<s16>(272) ^ 0x80000000;
      v8 = t->at<f32>(60);
      v14 = (u32)(v7);
      v15 = (u32)(v6 ^ 0x80000000);
      scale_matrix( (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v13)) ^ 0x80000000)) * (f32)v8) / 100.0f), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v14)) ^ 0x80000000)) * (f32)v8) / 100.0f), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v15)) ^ 0x80000000)) * (f32)v8) / 100.0f), P(&t->at<u8>(88)));
      trans_matrix(t->at<f32>(228), 0.0f, 0.0f, P(&t->at<u8>(88)));
      v9 = t->at<s16>(242);
      v16 = (v9 << 16) ^ 0x80000000;
      v18 = (s32)(((f64)(s32)(((u32)(s64)(v16)) ^ 0x80000000)) / 360.0);
      rot_y_matrix(v18, P(&t->at<u8>(88)));
      scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
      trans_matrix(t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), P(&t->at<u8>(88)));
      v10 = set_rgba(mem<u32>((u32)((gc<u8>(0x803BD428))) + 4 * (5 * t->at<s16>(496) + 1)), t->at<u16>(278));
      { disp_mdl2_custom2( P(&t->at<u8>(88)), mem<u16>((u32)((gc<u8>(0x803BD428))) + 2 * (10 * t->at<s16>(496) + 1)), 0, v10, 3, 0.0f, 0.0f, 0); return; }
    }
    return;
  }
  if ( mem<u8>(a1 + 24) != 1 )
  {
    if ( !mem<u8>(a1 + 24) )
    {
      v2 = mem<u32>(a1 + 12);
      mem<u16>(a1 + 496) = P(get_set_no(P((u8*)(gc<u8>(0x803BD428))), mem<u16>(a1 + 40)));
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x803BD428))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
      unit_vector3d(P(&t->at<u8>(216)));
      rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(&t->at<u8>(136)));
      if ( t->at<u16>(40) == 920 )
        t->at<f32>(48) = ppc_fnmsubs(2500.0f, t->at<f32>(56), t->at<f32>(48));
      v3 = 500.0f;
      t->at<u16>(242) = P(mem<u16>(v2 + 248));
      t->at<f32>(228) = v3;
      ++t->at<u8>(24);
    }
    goto LABEL_15;
  }
  do_seq2(P(a1 + 260));
  if ( !t->at<u16>(266) )
  {
    v5 = t->at<s16>(40);
    if ( v5 == 920 )
    {
      t->at<f32>(48) = ppc_fmadds(93.0f, t->at<f32>(56), t->at<f32>(48));
    }
    else if ( v5 == 1011 )
    {
      t->at<f32>(48) = ppc_fnmsubs(93.0f, t->at<f32>(56), t->at<f32>(48));
    }
    goto LABEL_15;
  }
  v4 = P(t->at<u32>(196));
  if ( v4 )
    mem<u32>(v4) = 0;
  return kill_task(P(t));
}

// 801BD46C eparts361_move__FP7task_st
void eparts361_move(task_st* t) {
  { mdl_type01_move(P(t), P((gc<u8>(0x803BD428)))); return; }
}

// 801BD494 eparts360_move__FP7task_st
void eparts360_move(task_st* t) {
    s32 result = 0;
    f32* v3 = nullptr;
    u32* v4 = nullptr;
    u32 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;

  v3 = P(&t->at<u8>(332));
  result = (s32)&g_frameCount;
  if ( g_pauseCount )
  {
LABEL_10:
    if ( t->at<u8>(24) )
    {
      if ( (t->at<u16>(42) & 1) == 0 )
      {
        unit_matrix(P(&t->at<u8>(88)));
        v6 = t->at<s16>(272) ^ 0x80000000;
        scale_matrix( (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) * t->at<f32>(60)) / 100.0f), (f32)((f32)((f32)((f64)(s32)(t->at<s16>(274))) * t->at<f32>(60)) / 100.0f), (f32)((f32)((f32)((f64)(s32)(t->at<s16>(276))) * t->at<f32>(60)) / 100.0f), P(&t->at<u8>(88)));
        v7 = t->at<s16>(296) ^ 0x80000000;
        rot_x_matrix( (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000)) / 10.0f)) / 360.0), P(&t->at<u8>(88)));
        v8 = t->at<s16>(298) ^ 0x80000000;
        rot_y_matrix( (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)) / 10.0f)) / 360.0), P(&t->at<u8>(88)));
        v9 = t->at<s16>(300) ^ 0x80000000;
        rot_z_matrix( (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)) / 10.0f)) / 360.0), P(&t->at<u8>(88)));
        trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
        scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
        mul_matrix(P(t->at<u32>(184)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
        v5 = set_rgba(P(mem<u32>(gc<u8>(0x803BD428) + 1 * (20 * t->at<s16>(496) + 4))), t->at<u16>(278));
        { disp_mdl2_custom( P(&t->at<u8>(88)), mem<u16>(gc<u8>(0x803BD428) + 1 * (20 * t->at<s16>(496) + 2)), 0, v5, 3, 0.0f, mem<f32>(v3), 0); return; }
      }
    }
    return;
  }
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((gc<u8>(0x803BD428))), t->at<u16>(40)));
      set_seq2(P(mem<u32>(gc<u8>(0x803BD428) + 1 * (20 * t->at<s16>(496) + 8))), P(&t->at<u8>(260)));
      set_seq2(P(mem<u32>(gc<u8>(0x803BD428) + 1 * (20 * t->at<s16>(496) + 12))), P(&t->at<u8>(284)));
      mem<f32>(v3) = 0.0f;
      ++t->at<u8>(24);
    }
    goto LABEL_10;
  }
  do_seq2(P(&t->at<u8>(260)));
  do_seq2(P(&t->at<u8>(284)));
  if ( !t->at<u16>(266) )
  {
    mem<f32>(v3) = mem<f32>(v3) - 0.035f;
    goto LABEL_10;
  }
  v4 = P(t->at<u32>(196));
  if ( v4 )
    mem<u32>(v4) = 0;
  return kill_task(P(t));
}

// 801BD7C0 effect053_move__FP7task_st
void effect053_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s16 v7 = 0;
    f64 v9 = 0;
    u32* v10 = nullptr;
    f64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    f64 v16 = 0;
    f64 v17 = 0;

  v3 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      v4 = t->at<s16>(40);
      if ( v4 == 53 )
      {
        set_seq3(P((gc<u8>(0x803BCBE8))), P(&t->at<u8>(260)));
      }
      else if ( v4 == 526 )
      {
        set_seq3(P((gc<u8>(0x803BCCC8))), P(&t->at<u8>(260)));
      }
      if ( (t->at<u16>(42) & 0x40) == 0 && v3 )
        t->at<f32>(56) = t->at<f32>(56) * mem<f32>(gc<u8>(0x8037C4D4) + 4 * (7 * (s16)get_efc_setpos_no(mem<u16>(v3 + 184)) + 6));
      unit_matrix(P(&t->at<u8>(88)));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
      t->at<u32>(32) = 0;
      t->at<u32>(36) = 0;
      t->at<u16>(248) = P((s16)game_rand() % 90);
      ++t->at<u8>(24);
    }
    ++t->at<u32>(36);
    v5 = t->at<u32>(32);
    t->at<u32>(32) = P(v5 + 1);
    if ( v5 > 1 )
    {
      v6 = t->at<u32>(36);
      if ( v6 > 30 && v6 < 75 )
      {
        t->at<u32>(32) = 0;
        v7 = game_rand();
        v9 = 100.0f;
        t->at<u16>(248) += v7 % 15 + 100;
        v16 = t->at<s16>(278) ^ 0x80000000;
        v11 = t->at<s16>(272) ^ 0x80000000;
        v14 = t->at<s16>(276) ^ 0x80000000;
        v13 = t->at<s16>(274) ^ 0x80000000;
        make_eparts( 920, (f32)((f64)(s32)(((u32)(s64)(v11)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v13)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v14)) ^ 0x80000000)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v16)) ^ 0x80000000)) / (f32)v9) * t->at<f32>(56)), P(&t->at<u8>(88)), nullptr, nullptr, P(t));
      }
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        v12 = t->at<s16>(278) ^ 0x80000000;
        v17 = t->at<s16>(272) ^ 0x80000000;
        v15 = t->at<s16>(274) ^ 0x80000000;
        make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v15)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v12)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(88)), nullptr, nullptr, P(t));
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    v10 = P(t->at<u32>(196));
    if ( v10 )
      mem<u32>(v10) = 1;
    return kill_task(P(t));
  }
  return;
}

// 801BDAD4 eparts312_move__FP7task_st
void eparts312_move(task_st* t) {
    s32 v1 = 0;
    f64 v2 = 0;

  t->at<u16>(42) |= 1u;
  v1 = t->at<s16>(40);
  if ( v1 >= 870 )
  {
    if ( v1 == 884 )
    {
      if ( !t->at<u8>(24) )
      {
        v2 = 1.0f;
        t->at<f32>(60) = 1.0f;
        t->at<f32>(488) = v2;
        t->at<u32>(484) = 20;
        t->at<u32>(480) = -1;
        t->at<u32>(476) = 255;
        t->at<u32>(472) = 255;
        t->at<u32>(468) = 255;
      }
      { sp3d_type01_move(P(t), P((gc<u8>(0x803BED08)))); return; }
    }
    if ( v1 != 883 )
      return;
LABEL_8:
    t->at<f32>(60) = 1.0f;
    { mdl_type03_move(P(t), P((gc<u8>(0x803BED08)))); return; }
  }
  if ( v1 == 862 )
    goto LABEL_8;
  if ( v1 >= 862 )
  {
    if ( v1 < 868 )
      { mdl_type01_move(P(t), P((gc<u8>(0x803BED08)))); return; }
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 1.0f;
      t->at<u32>(484) = 20;
      t->at<u32>(480) = -1;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = 255;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x803BED08)))); return; }
  }
  return;
}

// 801BDBE8 eparts198_move__FP7task_st
void eparts198_move(task_st* t) {
    s32 result = 0;
    u32* v3 = nullptr;
    u32 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( g_pauseCount )
    goto LABEL_9;
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((gc<u8>(0x803BED08))), t->at<u16>(40)));
      set_seq2(P(mem<u32>(gc<u8>(0x803BED08) + 1 * (20 * t->at<s16>(496) + 8))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    goto LABEL_9;
  }
  do_seq2(P(&t->at<u8>(260)));
  if ( !t->at<u16>(266) )
  {
LABEL_9:
    if ( t->at<u8>(24) )
    {
      unit_matrix(P(&t->at<u8>(88)));
      v5 = t->at<s16>(272) ^ 0x80000000;
      scale_matrix( (f32)((f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)) / 100.0f), (f32)((f32)((f64)(s32)(t->at<s16>(274))) / 100.0f), (f32)((f32)((f64)(s32)(t->at<s16>(276))) / 100.0f), P(&t->at<u8>(88)));
      rot_x_matrix(-16384, P(&t->at<u8>(88)));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
      scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
      mul_matrix(P(&t->at<u8>(136)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
      v4 = set_rgba(P(mem<u32>(gc<u8>(0x803BED08) + 1 * (20 * t->at<s16>(496) + 4))), t->at<u16>(278));
      { disp_mdl2_custom( P(&t->at<u8>(88)), mem<u16>(gc<u8>(0x803BED08) + 1 * (20 * t->at<s16>(496) + 2)), 0, v4, 3, 0.0f, 0.0f, 0); return; }
    }
    return;
  }
  v3 = P(t->at<u32>(196));
  if ( v3 )
    mem<u32>(v3) = 1;
  return kill_task(P(t));
}

// 801BDDD4 eparts197_move__FP7task_st
void eparts197_move(task_st* t) {
    s32 result = 0;
    s32 v4 = 0;
    f64 v5 = 0;
    u32* v6 = nullptr;
    u32* v7 = nullptr;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    f64 v14 = 0;
    u32 v15 = 0;
    f64 v17 = 0;
    f64 v18 = 0;
    f64 v19 = 0;

  v4 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( g_pauseCount )
    goto LABEL_9;
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((gc<u8>(0x803BED08))), t->at<u16>(40)));
      set_seq(P(mem<u32>(gc<u8>(0x803BED08) + 1 * (20 * t->at<s16>(496) + 8))), P(&t->at<u8>(260)));
      v5 = 5.0f;
      t->at<f32>(52) = 0.0f;
      t->at<f32>(56) = t->at<f32>(56) * (f32)v5;
      t->at<u16>(248) = P(rnd(5));
      t->at<u16>(246) = P(rnd(5));
      ++t->at<u8>(24);
    }
    goto LABEL_9;
  }
  do_seq(P(&t->at<u8>(260)));
  t->at<f32>(52) = t->at<f32>(52) + 80.0f;
  if ( !t->at<u16>(266) )
  {
LABEL_9:
    if ( t->at<u8>(24) )
    {
      unit_matrix(P(&t->at<u8>(88)));
      mul_matrix(P(mem<u32>(v4 + 12)), P((u8*)(mem<u32>(v4 + 48) + 4008)), P(&t->at<u8>(88)));
      rot_trans_vect(P((gc<u8>(0x803BEF74))), P(&t->at<u8>(216)), P(&t->at<u8>(88)));
      v7 = P(mem<u32>(v4 + 12));
      v8 = mem<u32>(v7 + (1));
      t->at<u32>(88) = P(mem<u32>(v7));
      t->at<u32>(92) = P(v8);
      v9 = mem<u32>(v7 + (3));
      t->at<u32>(96) = P(mem<u32>(v7 + (2)));
      t->at<u32>(100) = P(v9);
      v10 = mem<u32>(v7 + (5));
      t->at<u32>(104) = P(mem<u32>(v7 + (4)));
      t->at<u32>(108) = P(v10);
      v11 = mem<u32>(v7 + (7));
      t->at<u32>(112) = P(mem<u32>(v7 + (6)));
      t->at<u32>(116) = P(v11);
      v12 = mem<u32>(v7 + (9));
      t->at<u32>(120) = P(mem<u32>(v7 + (8)));
      t->at<u32>(124) = P(v12);
      v13 = mem<u32>(v7 + (11));
      t->at<u32>(128) = P(mem<u32>(v7 + (10)));
      t->at<u32>(132) = P(v13);
      trans_matrix2(t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), P(&t->at<u8>(88)));
      unit_matrix(P(&t->at<u8>(136)));
      trans_matrix(0.0f, 0.0f, (f32)(100.0f + t->at<f32>(52)), P(&t->at<u8>(136)));
      v17 = ((t->at<s16>(248) - 30) << 16) ^ 0x80000000;
      rot_x_matrix((s32)(((f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000)) / 360.0), P(&t->at<u8>(136)));
      mul_matrix(P(&t->at<u8>(88)), P(&t->at<u8>(136)), P(&t->at<u8>(136)));
      set_vector3d(P(&t->at<u8>(216)), 0.0f, 0.0f, 0.0f);
      rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(&t->at<u8>(136)));
      v14 = t->at<f32>(56);
      v15 = set_rgba(P(mem<u32>(gc<u8>(0x803BED08) + 1 * (20 * t->at<s16>(496) + 4))), t->at<u16>(278));
      v18 = t->at<s16>(276) ^ 0x80000000;
      v19 = t->at<s16>(272) ^ 0x80000000;
      disp_sprite3d2( t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), 0, (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v18)) ^ 0x80000000)) / 10.0f)) / 360.0), mem<u16>(gc<u8>(0x803BED08) + 1 * (20 * t->at<s16>(496) + 2)), t->at<u16>(270), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v19)) ^ 0x80000000)) / 100.0f) * (f32)v14), (f32)((f32)((f32)((f64)(s32)(t->at<s16>(274))) / 100.0f) * (f32)v14), v15);
    }
    goto LABEL_11;
  }
  v6 = P(t->at<u32>(196));
  if ( v6 )
    mem<u32>(v6) = 1;
  kill_task(P(t));
LABEL_11:
  return;
}

// 801BE134 eparts196_move__FP7task_st
void eparts196_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    u32* v4 = nullptr;
    u32 v5 = 0;
    f64 v6 = 0;

  v3 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( g_pauseCount )
    goto LABEL_9;
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((gc<u8>(0x803BED08))), t->at<u16>(40)));
      set_seq2(P(mem<u32>(gc<u8>(0x803BED08) + 1 * (20 * t->at<s16>(496) + 8))), P(&t->at<u8>(260)));
      t->at<f32>(52) = 0.0f;
      ++t->at<u8>(24);
    }
    goto LABEL_9;
  }
  do_seq2(P(&t->at<u8>(260)));
  t->at<f32>(52) = t->at<f32>(52) + 100.0f;
  if ( !t->at<u16>(266) )
  {
LABEL_9:
    if ( t->at<u8>(24) )
    {
      unit_matrix(P(&t->at<u8>(88)));
      mul_matrix(P(mem<u32>(v3 + 12)), P((u8*)(mem<u32>(v3 + 48) + 4008)), P(&t->at<u8>(88)));
      rot_trans_vect(P((gc<u8>(0x803BEF74))), P(&t->at<u8>(216)), P(&t->at<u8>(88)));
      unit_matrix(P(&t->at<u8>(88)));
      v6 = t->at<s16>(272) ^ 0x80000000;
      scale_matrix( (f32)((f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) / 100.0f), (f32)((f32)((f64)(s32)(t->at<s16>(274))) / 100.0f), (f32)((f32)((f64)(s32)(t->at<s16>(276))) / 100.0f), P(&t->at<u8>(88)));
      rot_x_matrix(-5461, P(&t->at<u8>(88)));
      unit_matrix(P(&t->at<u8>(136)));
      trans_matrix(0.0f, 0.0f, (f32)(100.0f + t->at<f32>(52)), P(&t->at<u8>(136)));
      mul_matrix(P(&t->at<u8>(88)), P(&t->at<u8>(136)), P(&t->at<u8>(136)));
      mul_matrix(P(mem<u32>(v3 + 16)), P(&t->at<u8>(136)), P(&t->at<u8>(136)));
      v5 = set_rgba(P(mem<u32>(gc<u8>(0x803BED08) + 1 * (20 * t->at<s16>(496) + 4))), t->at<u16>(278));
      { disp_mdl2_custom( P(&t->at<u8>(136)), mem<u16>(gc<u8>(0x803BED08) + 1 * (20 * t->at<s16>(496) + 2)), 0, v5, 3, 0.0f, 0.0f, 0); return; }
    }
    return;
  }
  v4 = P(t->at<u32>(196));
  if ( v4 )
    mem<u32>(v4) = 1;
  return kill_task(P(t));
}

// 801BE380 eparts156_move__FP7task_st
void eparts156_move(task_st* t) {
    alignas(8) u8 frame_[80] = {};  // original stack layout
    f32& v19 = *reinterpret_cast<f32*>(frame_ + 8);
    f32& v20 = *reinterpret_cast<f32*>(frame_ + 12);
    f32& v21 = *reinterpret_cast<f32*>(frame_ + 16);
    f32& v22 = *reinterpret_cast<f32*>(frame_ + 20);
    f32& v23 = *reinterpret_cast<f32*>(frame_ + 24);
    f32& v24 = *reinterpret_cast<f32*>(frame_ + 28);
    u8* v3 = nullptr;
    s32 v4 = 0;
    f64 v5 = 0;
    s32 v6 = 0;
    f64 v7 = 0;
    u8* v8 = nullptr;
    s32 i = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    u32* v13 = nullptr;
    f64 v14 = 0;
    f32* v15 = nullptr;
    s32 v16 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v3 = P(a1 + 24);
  v4 = mem<u32>(a1 + 200);
  if ( mem<u8>(a1 + 24) == 1 )
  {
    v12 = mem<u32>(a1 + 32);
    at<u32>(v3, 8) = P(v12 - 1);
    if ( v12 == 1 )
    {
      at<u16>(v3, 228) = 1;
      at<u16>(v3, 276) = 1;
      at<u16>(v3, 324) = 1;
      at<u16>(v3, 372) = 1;
      v13 = P(mem<u32>(reinterpret_cast<u8*>(v3) + 172));
      if ( v13 )
        mem<u32>(v13) = 0;
      kill_task(P(t));
    }
    else
    {
      v14 = 0.0f;
      v15 = P((f32*)v3);
      v16 = 0;
      do
      {
        unit_matrix(P(v3 + 64));
        if ( v14 == at<f32>(v3, 20) )
          mul_matrix(P(mem<u32>(v4 + 12)), P((u8*)(mem<u32>(v4 + 48) + 4392)), P(v3 + 64));
        else
          mul_matrix(P(mem<u32>(v4 + 12)), P((u8*)(mem<u32>(v4 + 48) + 4680)), P(v3 + 64));
        rot_trans_vect( P((gc<u8>(0x803BEF80) + 1 * (24 * v16 + 24 * at<u32>(v3, 12)))), P((u8*)&v22), P(v3 + 64));
        rot_trans_vect( P((gc<u8>(0x803BEF80) + 1 * (24 * v16++ + 12 + 24 * at<u32>(v3, 12)))), P((u8*)&v19), P(v3 + 64));
        mem<f32>(v15 + (50)) = v22;
        mem<f32>(v15 + (51)) = v23;
        mem<f32>(v15 + (52)) = v24;
        mem<f32>(v15 + (53)) = v19;
        mem<f32>(v15 + (54)) = v20;
        mem<f32>(v15 + (55)) = v21;
        v15 += 12;
      }
      while ( v16 < 4 );
    }
  }
  else if ( !mem<u8>(a1 + 24) )
  {
    v5 = 0.0f;
    mem<u32>(a1 + 32) = 10;
    if ( v5 == mem<f32>(a1 + 44) )
    {
      v6 = 0;
      mem<u32>(a1 + 36) = 0;
    }
    else
    {
      v6 = 3200;
      mem<u32>(a1 + 36) = 4;
    }
    v7 = 0.0f;
    v8 = P(a1 + 24);
    for ( i = 0; i < 4; ++i )
    {
      unit_matrix(P(v3 + 64));
      if ( v7 == at<f32>(v3, 20) )
        mul_matrix(P(mem<u32>(v4 + 12)), P((u8*)(mem<u32>(v4 + 48) + 4392)), P(v3 + 64));
      else
        mul_matrix(P(mem<u32>(v4 + 12)), P((u8*)(mem<u32>(v4 + 48) + 4680)), P(v3 + 64));
      at<u16>(v8, 228) = 0;
      at<u32>(v8, 224) = -1;
      { u64 id_ = name2id("WJSA_03E"); v10 = (u32)(id_ >> 32); v11 = (u32)id_; }
      at<u32>(v8, 196) = P(v11);
      at<u32>(v8, 192) = P(v10);
      at<u16>(v8, 230) = 5;
      at<u16>(v8, 232) = 0;
      at<u32>(v8, 236) = P(mem<u32>(v4 + 164) + v6);
      rot_trans_vect( P((gc<u8>(0x803BEF80) + 1 * (24 * i + 24 * at<u32>(v3, 12)))), P((u8*)&v22), P(v3 + 64));
      rot_trans_vect( P((gc<u8>(0x803BEF80) + 1 * (24 * i + 12 + 24 * at<u32>(v3, 12)))), P((u8*)&v19), P(v3 + 64));
      at<f32>(v8, 200) = v22;
      at<f32>(v8, 204) = v23;
      at<f32>(v8, 208) = v24;
      at<f32>(v8, 212) = v19;
      at<f32>(v8, 216) = v20;
      at<f32>(v8, 220) = v21;
      v6 += sub_80169EA4((s32)(v8 + 192), (s32)t);
      v8 += 48;
    }
    a1 = P((u32)*v3);
    *v3 = (u8)a1 + 1;
  }
  return;
}

// 801BE65C eparts151_move__FP7task_st
void eparts151_move(task_st* t) {
  { mdl_type00_move(P(t), P((gc<u8>(0x803BED08)))); return; }
}

// 801BE684 eparts149_move__FP7task_st
void eparts149_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    u32* v4 = nullptr;
    u32 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;

  v3 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( g_pauseCount )
  {
LABEL_15:
    if ( t->at<u8>(24) )
    {
      unit_matrix(P(&t->at<u8>(88)));
      v6 = t->at<s16>(272) ^ 0x80000000;
      scale_matrix( (f32)((f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) / 100.0f), (f32)((f32)((f64)(s32)(t->at<s16>(274))) / 100.0f), (f32)((f32)((f64)(s32)(t->at<s16>(276))) / 100.0f), P(&t->at<u8>(88)));
      scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
      v7 = t->at<s16>(300) ^ 0x80000000;
      rot_z_matrix( (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000)) / 10.0f)) / 360.0), P(&t->at<u8>(88)));
      rot_x_matrix(-5461, P(&t->at<u8>(88)));
      mul_matrix(P(mem<u32>(v3 + 16)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
      v5 = set_rgba(P(mem<u32>(gc<u8>(0x803BED08) + 1 * (20 * t->at<s16>(496) + 4))), t->at<u16>(278));
      { disp_mdl2_custom( P(&t->at<u8>(88)), mem<u16>(gc<u8>(0x803BED08) + 1 * (20 * t->at<s16>(496) + 2)), 0, v5, 3, 0.0f, 0.0f, 0); return; }
    }
    return;
  }
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((gc<u8>(0x803BED08))), t->at<u16>(40)));
      set_seq2(P(mem<u32>(gc<u8>(0x803BED08) + 1 * (20 * t->at<s16>(496) + 8))), P(&t->at<u8>(260)));
      set_seq2(P(mem<u32>(gc<u8>(0x803BED08) + 1 * (20 * t->at<s16>(496) + 12))), P(&t->at<u8>(284)));
      t->at<u32>(32) = 97;
      ++t->at<u8>(24);
    }
    goto LABEL_15;
  }
  do_seq2(P(&t->at<u8>(260)));
  do_seq2(P(&t->at<u8>(284)));
  if ( t->at<u16>(266) )
    set_seq2(P(mem<u32>(gc<u8>(0x803BED08) + 1 * (20 * t->at<s16>(496) + 16))), P(&t->at<u8>(260)));
  if ( t->at<u16>(290) )
    set_seq2(P(mem<u32>(gc<u8>(0x803BED08) + 1 * (20 * t->at<s16>(496) + 12))), P(&t->at<u8>(284)));
  if ( t->at<u32>(32) == 34 )
    t->at<f32>(56) = t->at<f32>(56) * 0.5f;
  result = t->at<u32>(32);
  t->at<u32>(32) = P(result - 1);
  if ( result )
    goto LABEL_15;
  v4 = P(t->at<u32>(196));
  if ( v4 )
    mem<u32>(v4) = 1;
  return kill_task(P(t));
}

// 801BE960 eparts147_move__FP7task_st
void eparts147_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    u32* v4 = nullptr;
    u32 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;

  v3 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( g_pauseCount )
  {
LABEL_15:
    if ( t->at<u8>(24) )
    {
      unit_matrix(P(&t->at<u8>(88)));
      v6 = t->at<s16>(272) ^ 0x80000000;
      scale_matrix( (f32)((f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) / 100.0f), (f32)((f32)((f64)(s32)(t->at<s16>(274))) / 100.0f), (f32)((f32)((f64)(s32)(t->at<s16>(276))) / 100.0f), P(&t->at<u8>(88)));
      v7 = t->at<s16>(296) ^ 0x80000000;
      rot_x_matrix( (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000)) / 10.0f)) / 360.0), P(&t->at<u8>(88)));
      v8 = t->at<s16>(298) ^ 0x80000000;
      rot_y_matrix( (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)) / 10.0f)) / 360.0), P(&t->at<u8>(88)));
      v9 = t->at<s16>(300) ^ 0x80000000;
      rot_z_matrix( (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)) / 10.0f)) / 360.0), P(&t->at<u8>(88)));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
      scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
      unit_matrix(P(&t->at<u8>(136)));
      mul_matrix(P(t->at<u32>(184)), P(&t->at<u8>(136)), P(&t->at<u8>(136)));
      mul_matrix(P(&t->at<u8>(136)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
      v5 = set_rgba(P(mem<u32>(gc<u8>(0x803BED08) + 1 * (20 * t->at<s16>(496) + 4))), t->at<u16>(278));
      { disp_mdl2_custom( P(&t->at<u8>(88)), mem<u16>(gc<u8>(0x803BED08) + 1 * (20 * t->at<s16>(496) + 2)), t->at<u16>(318), v5, 3, 0.0f, 0.0f, 0); return; }
    }
    return;
  }
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((gc<u8>(0x803BED08))), t->at<u16>(40)));
      set_seq2(P(mem<u32>(gc<u8>(0x803BED08) + 1 * (20 * t->at<s16>(496) + 8))), P(&t->at<u8>(260)));
      set_seq2(P(mem<u32>(gc<u8>(0x803BED08) + 1 * (20 * t->at<s16>(496) + 12))), P(&t->at<u8>(284)));
      set_seq(P(mem<u32>(gc<u8>(0x803BED08) + 1 * (20 * t->at<s16>(496) + 16))), P(&t->at<u8>(308)));
      t->at<u32>(32) = 25;
      unit_vector3d(P(&t->at<u8>(216)));
      rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(mem<u32>(v3 + 12)));
      ++t->at<u8>(24);
    }
    goto LABEL_15;
  }
  do_seq2(P(&t->at<u8>(260)));
  do_seq2(P(&t->at<u8>(284)));
  do_seq(P(&t->at<u8>(308)));
  if ( t->at<u16>(266) )
    set_seq2(P(mem<u32>(gc<u8>(0x803BED08) + 1 * (20 * t->at<s16>(496) + 8))), P(&t->at<u8>(260)));
  if ( t->at<u16>(290) )
    set_seq2(P(mem<u32>(gc<u8>(0x803BED08) + 1 * (20 * t->at<s16>(496) + 12))), P(&t->at<u8>(284)));
  if ( t->at<u16>(314) )
    set_seq(P(mem<u32>(gc<u8>(0x803BED08) + 1 * (20 * t->at<s16>(496) + 16))), P(&t->at<u8>(308)));
  result = t->at<u32>(32);
  t->at<u32>(32) = P(result - 1);
  if ( result )
    goto LABEL_15;
  v4 = P(t->at<u32>(196));
  if ( v4 )
    mem<u32>(v4) = 0;
  return kill_task(P(t));
}

// 801BED44 eparts144_move__FP7task_st
void eparts144_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    u32* v4 = nullptr;
    u32 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;

  v3 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( g_pauseCount )
  {
LABEL_13:
    if ( t->at<u8>(24) )
    {
      unit_matrix(P(&t->at<u8>(88)));
      v6 = t->at<s16>(272) ^ 0x80000000;
      scale_matrix( (f32)((f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) / 100.0f), (f32)((f32)((f64)(s32)(t->at<s16>(274))) / 100.0f), (f32)((f32)((f64)(s32)(t->at<s16>(276))) / 100.0f), P(&t->at<u8>(88)));
      v7 = t->at<s16>(296) ^ 0x80000000;
      rot_x_matrix( (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000)) / 10.0f)) / 360.0), P(&t->at<u8>(88)));
      v8 = t->at<s16>(298) ^ 0x80000000;
      rot_y_matrix( (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)) / 10.0f)) / 360.0), P(&t->at<u8>(88)));
      v9 = t->at<s16>(300) ^ 0x80000000;
      rot_z_matrix( (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)) / 10.0f)) / 360.0), P(&t->at<u8>(88)));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
      scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
      unit_matrix(P(&t->at<u8>(136)));
      mul_matrix(P(t->at<u32>(184)), P(&t->at<u8>(136)), P(&t->at<u8>(136)));
      mul_matrix(P(&t->at<u8>(136)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
      v5 = set_rgba(P(mem<u32>(gc<u8>(0x803BED08) + 1 * (20 * t->at<s16>(496) + 4))), t->at<u16>(278));
      { disp_mdl2_custom( P(&t->at<u8>(88)), mem<u16>(gc<u8>(0x803BED08) + 1 * (20 * t->at<s16>(496) + 2)), 0, v5, 3, 0.0f, 0.0f, 0); return; }
    }
    return;
  }
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((gc<u8>(0x803BED08))), t->at<u16>(40)));
      set_seq2(P(mem<u32>(gc<u8>(0x803BED08) + 1 * (20 * t->at<s16>(496) + 8))), P(&t->at<u8>(260)));
      set_seq2(P(mem<u32>(gc<u8>(0x803BED08) + 1 * (20 * t->at<s16>(496) + 12))), P(&t->at<u8>(284)));
      t->at<u32>(32) = 25;
      unit_vector3d(P(&t->at<u8>(216)));
      rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(mem<u32>(v3 + 12)));
      ++t->at<u8>(24);
    }
    goto LABEL_13;
  }
  do_seq2(P(&t->at<u8>(260)));
  do_seq2(P(&t->at<u8>(284)));
  result = t->at<u32>(32);
  t->at<u32>(32) = P(result - 1);
  if ( result )
  {
    if ( t->at<u16>(266) )
      set_seq2(P(mem<u32>(gc<u8>(0x803BED08) + 1 * (20 * t->at<s16>(496) + 8))), P(&t->at<u8>(260)));
    if ( t->at<u16>(290) )
      set_seq2(P(mem<u32>(gc<u8>(0x803BED08) + 1 * (20 * t->at<s16>(496) + 12))), P(&t->at<u8>(284)));
    goto LABEL_13;
  }
  v4 = P(t->at<u32>(196));
  if ( v4 )
    mem<u32>(v4) = 0;
  return kill_task(P(t));
}

// 801BF0D4 eparts050_move__FP7task_st
void eparts050_move(task_st* t) {
    s32 v1 = 0;
    f64 v2 = 0;
    f64 v3 = 0;

  t->at<u16>(42) |= 1u;
  v1 = t->at<s16>(40);
  if ( v1 < 885 )
  {
    if ( v1 != 602 )
    {
      if ( v1 < 602 && v1 >= 600 )
      {
        t->at<f32>(60) = 1.0f;
        { mdl_type03_move(P(t), P((gc<u8>(0x803BED08)))); return; }
      }
      return;
    }
    if ( !t->at<u8>(24) )
    {
      v2 = 1.0f;
      t->at<f32>(60) = 1.0f;
      t->at<f32>(488) = v2;
      t->at<u32>(484) = 20;
      t->at<u32>(480) = -1;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = 255;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x803BED08)))); return; }
  }
  if ( v1 == 887 )
  {
    if ( !t->at<u8>(24) )
    {
      v3 = 1.0f;
      t->at<f32>(60) = 0.6f;
      t->at<f32>(488) = v3;
      t->at<u32>(484) = 20;
      t->at<u32>(480) = -1;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = 255;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x803BED08)))); return; }
  }
  if ( v1 < 887 )
  {
    t->at<f32>(60) = 0.6f;
    { mdl_type03_move(P(t), P((gc<u8>(0x803BED08)))); return; }
  }
  return;
}

// 801BF1F0 effect054_move__FP7task_st
void effect054_move(task_st* t) {
    alignas(8) u8 frame_[168] = {};  // original stack layout
    f32 (&v23)[3] = *reinterpret_cast<f32 (*)[3]>(frame_ + 8);
    VECTOR3D (&v24)[12] = *reinterpret_cast<VECTOR3D (*)[12]>(frame_ + 20);
    f64& v25 = *reinterpret_cast<f64*>(frame_ + 32);
    s64& v26 = *reinterpret_cast<s64*>(frame_ + 40);
    s64& v27 = *reinterpret_cast<s64*>(frame_ + 48);
    f64& v28 = *reinterpret_cast<f64*>(frame_ + 56);
    s32 result = 0;
    f32* v3 = nullptr;
    s32 v4 = 0;
    u32* v5 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;
    u32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    f64 v13 = 0;
    u8* v14 = nullptr;
    u8* v15 = nullptr;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    f64 v19 = 0;
    u8* v20 = nullptr;
    s32 v21 = 0;
    s32 v22 = 0;

  v3 = P(t->at<u32>(200));
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      v4 = t->at<s16>(40);
      if ( v4 == 54 )
      {
        set_seq3(P((gc<u8>(0x803BD518))), P(&t->at<u8>(260)));
      }
      else if ( v4 == 46 )
      {
        set_seq3(P((gc<u8>(0x803BD808))), P(&t->at<u8>(260)));
      }
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        v6 = t->at<s16>(282);
        if ( (u16)v6 )
        {
          switch ( v6 )
          {
            case 1:
              v10 = t->at<s16>(272);
              v11 = t->at<s16>(274);
              v25 = t->at<s16>(278) ^ 0x80000000;
              v12 = t->at<s16>(276);
              v27 = v11 ^ 0x80000000;
              v13 = t->at<f32>(56);
              v14 = P(t->at<u32>(184));
              v28 = v10 ^ 0x80000000;
              v15 = P(t->at<u32>(200));
              v26 = (u32)(v12 ^ 0x80000000);
              make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v28)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v27)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v26)) ^ 0x80000000)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v25)) ^ 0x80000000)) / 100.0f) * (f32)v13), P(v14), nullptr, P(v15), P(t));
              break;
            case 2:
              v16 = t->at<s16>(272);
              v17 = t->at<s16>(274);
              v25 = t->at<s16>(278) ^ 0x80000000;
              v18 = t->at<s16>(276);
              v28 = v16 ^ 0x80000000;
              v19 = t->at<f32>(56);
              v20 = P(t->at<u32>(200));
              v27 = v17 ^ 0x80000000;
              v26 = (u32)(v18 ^ 0x80000000);
              make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v28)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v27)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v26)) ^ 0x80000000)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v25)) ^ 0x80000000)) / 100.0f) * (f32)v19), P(&t->at<u8>(136)), nullptr, P(v20), P(t));
              break;
            case 3:
              unit_matrix(P(&t->at<u8>(88)));
              trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
              v28 = t->at<s16>(278) ^ 0x80000000;
              make_eparts( t->at<u16>(270), 0.0f, 0.0f, 0.0f, (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v28)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(88)), nullptr, P(t->at<u32>(200)), P(t));
              break;
            case 4:
              v21 = t->at<s16>(278);
              v28 = v21 ^ 0x80000000;
              make_eparts( result, t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v28)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), nullptr, nullptr, P(t->at<u32>(200)), P(t));
              break;
            case 5:
              v22 = t->at<s16>(278);
              v28 = v22 ^ 0x80000000;
              result = make_efc( result, 0, 0, P(t->at<u32>(200)), P((s32)t), mem<f32>(v3), mem<f32>(v3 + (1)), mem<f32>(v3 + (2)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v28)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)));
              break;
          }
        }
        else
        {
          unit_matrix(P(&t->at<u8>(88)));
          v7 = t->at<s16>(276);
          v8 = t->at<s16>(274) ^ 0x80000000;
          v25 = t->at<s16>(272) ^ 0x80000000;
          v26 = (u32)(v8);
          v27 = (u32)(v7 ^ 0x80000000);
          trans_matrix( (f32)((f64)(s32)(((u32)(s64)(v25)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v26)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v27)) ^ 0x80000000)), P(&t->at<u8>(88)));
          scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
          mul_matrix(P(t->at<u32>(184)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
          unit_vector3d(P(v24));
          rot_trans_vect(P(v24), P((u8*)v23), P(&t->at<u8>(88)));
          v9 = t->at<s16>(278);
          v28 = v9 ^ 0x80000000;
          make_eparts( t->at<u16>(270), v23[0], v23[1], v23[2], (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v28)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), nullptr, nullptr, P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    v5 = P(t->at<u32>(196));
    if ( v5 )
      mem<u32>(v5) = 1;
    return kill_task(P(t));
  }
  return;
}

// 801BF640 eparts303_move__FP7task_st
void eparts303_move(task_st* t) {
  if ( !t->at<u8>(24) )
  {
    t->at<f32>(488) = 1.0f;
    t->at<u32>(484) = 20;
    t->at<u32>(480) = 1684340735;
    t->at<u32>(476) = 255;
    t->at<u32>(472) = 255;
    t->at<u32>(468) = 255;
  }
  { mdl_type04_move(P(t), P((gc<u8>(0x803BF350)))); return; }
}

// 801BF6A0 eparts143_move__FP7task_st
void eparts143_move(task_st* t) {
    alignas(8) u8 frame_[64] = {};  // original stack layout
    f32 (&v11)[3] = *reinterpret_cast<f32 (*)[3]>(frame_ + 8);
    u32 (&v12)[3] = *reinterpret_cast<u32 (*)[3]>(frame_ + 20);
    f64& v13 = *reinterpret_cast<f64*>(frame_ + 32);
    s32 result = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    u32* v6 = nullptr;
    s32 v7 = 0;
    f64 v8 = 0;
    u32 v9 = 0;

  result = mem<s32>(gc<u8>(0x8027351C));
  v12[0] = mem<s32>(gc<u8>(0x80273518));
  v12[1] = mem<s32>(gc<u8>(0x8027351C));
  v12[2] = mem<s32>(gc<u8>(0x80273520));
  if ( g_pauseCount )
    goto LABEL_9;
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      rot_trans_vect(P((u8*)v12), P((u8*)v11), P(t->at<u32>(184)));
      v4 = 0.0f;
      t->at<f32>(44) = v11[0];
      v5 = 50.0f;
      t->at<f32>(48) = v4;
      t->at<f32>(52) = v11[2] - (f32)v5;
      t->at<u16>(496) = P(get_set_no(P((gc<u8>(0x803BF350))), t->at<u16>(40)));
      set_seq2(P(mem<u32>(gc<u8>(0x803BF350) + 1 * (20 * t->at<s16>(496) + 8))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    goto LABEL_9;
  }
  do_seq2(P(&t->at<u8>(260)));
  if ( !t->at<u16>(266) )
  {
LABEL_9:
    if ( t->at<u8>(24) )
    {
      v7 = 20 * t->at<s16>(496);
      v13 = t->at<s16>(272) ^ 0x80000000;
      v8 = (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v13)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56));
      v9 = set_rgba(P(mem<u32>(gc<u8>(0x803BF350) + 1 * (v7 + 4))), t->at<u16>(274));
      disp_sprite3d2( t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 0, 0, mem<u16>(gc<u8>(0x803BF350) + 1 * (20 * t->at<s16>(496) + 2)), t->at<u16>(270), v8, v8, v9);
    }
    goto LABEL_11;
  }
  v6 = P(t->at<u32>(196));
  if ( v6 )
    mem<u32>(v6) = 1;
  kill_task(P(t));
LABEL_11:
  return;
}

// 801BF86C eparts139_move__FP7task_st
void eparts139_move(task_st* t) {
    s32 v2 = 0;
    u32* v3 = nullptr;
    s32 v5 = 0;
    f64 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    u32 v12 = 0;
    f64 v13 = 0;

  v2 = t->at<u32>(200);
  if ( g_pauseCount )
    goto LABEL_12;
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((gc<u8>(0x803BF350))), t->at<u16>(40)));
      set_seq2(P(mem<u32>(gc<u8>(0x803BF350) + 1 * (20 * t->at<s16>(496) + 8))), P(&t->at<u8>(260)));
      set_seq(P(mem<u32>(gc<u8>(0x803BF350) + 1 * (20 * t->at<s16>(496) + 12))), P(&t->at<u8>(284)));
      if ( t->at<u16>(40) == 715 && v2 )
        make_eparts( 853, 0.0f, 0.0f, 0.0f, t->at<f32>(56), P(&t->at<u8>(136)), nullptr, P(t->at<u32>(200)), P(t));
      ++t->at<u8>(24);
    }
    goto LABEL_12;
  }
  do_seq2(P(&t->at<u8>(260)));
  do_seq(P(&t->at<u8>(284)));
  if ( !t->at<u16>(266) )
  {
LABEL_12:
    if ( t->at<u16>(40) == 715 && v2 )
    {
      unit_matrix(P(&t->at<u8>(88)));
      mul_matrix(P(mem<u32>(v2 + 12)), P((u8*)(mem<u32>(v2 + 48) + 4392)), P(&t->at<u8>(88)));
      rot_trans_vect(P((gc<u8>(0x803BF418))), P(&t->at<u8>(216)), P(&t->at<u8>(88)));
      unit_matrix(P(&t->at<u8>(88)));
      rot_y_matrix(-16384, P(&t->at<u8>(88)));
      scale_matrix(1.8000001f, 1.8000001f, 1.8000001f, P(&t->at<u8>(88)));
      trans_matrix(t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), P(&t->at<u8>(88)));
      v5 = t->at<u32>(92);
      v6 = -10.0f;
      t->at<u32>(136) = P(t->at<u32>(88));
      t->at<u32>(140) = P(v5);
      v7 = t->at<u32>(100);
      t->at<u32>(144) = P(t->at<u32>(96));
      t->at<u32>(148) = P(v7);
      v8 = t->at<u32>(108);
      t->at<u32>(152) = P(t->at<u32>(104));
      t->at<u32>(156) = P(v8);
      v9 = t->at<u32>(116);
      t->at<u32>(160) = P(t->at<u32>(112));
      t->at<u32>(164) = P(v9);
      v10 = t->at<u32>(124);
      t->at<u32>(168) = P(t->at<u32>(120));
      t->at<u32>(172) = P(v10);
      v11 = t->at<u32>(132);
      t->at<u32>(176) = P(t->at<u32>(128));
      t->at<u32>(180) = P(v11);
      t->at<f32>(164) = v6;
    }
    else
    {
      unit_matrix(P(&t->at<u8>(88)));
      v13 = t->at<s16>(272) ^ 0x80000000;
      scale_matrix( (f32)((f32)(t->at<f32>(56) * (f32)((f64)(s32)(((u32)(s64)(v13)) ^ 0x80000000))) / 100.0f), (f32)((f32)(t->at<f32>(56) * (f32)((f64)(s32)(t->at<s16>(274)))) / 100.0f), (f32)((f32)(t->at<f32>(56) * (f32)((f64)(s32)(t->at<s16>(276)))) / 100.0f), P(&t->at<u8>(88)));
      mul_matrix(P(t->at<u32>(184)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
    }
    v12 = set_rgba(P(mem<u32>(gc<u8>(0x803BF350) + 1 * (20 * t->at<s16>(496) + 4))), t->at<u16>(278));
    { disp_mdl2_custom( P(&t->at<u8>(88)), mem<u16>(gc<u8>(0x803BF350) + 1 * (20 * t->at<s16>(496) + 2)), t->at<u16>(294), v12, 3, 0.0f, 0.0f, 0); return; }
  }
  v3 = P(t->at<u32>(196));
  if ( v3 )
    mem<u32>(v3) = 1;
  return kill_task(P(t));
}

// 801BFB84 effect055_move__FP7task_st
void effect055_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    u32* v7 = nullptr;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;

  v3 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      v4 = t->at<s16>(268);
      if ( (s16)v4 > 0 && v4 < 107 && (mem<s32>(gc<u8>(0x804A2060) + 4 * (0)) & 1) != 0 )
      {
        v5 = t->at<u32>(32);
        t->at<u32>(32) = P(v5 - 1);
        if ( !v5 )
        {
          game_rand();
          t->at<u32>(32) = 2;
          unit_matrix(P(&t->at<u8>(88)));
          mul_matrix(P(mem<u32>(v3 + 12)), P((u8*)(mem<u32>(v3 + 48) + 4440)), P(&t->at<u8>(88)));
          v6 = game_rand();
          rot_trans_vect(P((gc<u8>(0x803BF3A0) + 1 * (12 * (v6 % 10)))), P(&t->at<u8>(216)), P(&t->at<u8>(88)));
          make_eparts( 564, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), 0.75f, nullptr, nullptr, nullptr, P(t));
          make_eparts( 565, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), 0.75f, nullptr, nullptr, nullptr, P(t));
        }
      }
    }
    else if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803BF040))), P(&t->at<u8>(260)));
      t->at<u32>(32) = P(game_rand() % 10 + 10);
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( result == 693 )
        {
          v12 = t->at<s16>(278) ^ 0x80000000;
          v10 = t->at<s16>(274) ^ 0x80000000;
          v8 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( 693, (f32)(t->at<f32>(44) + (f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000))), (f32)(t->at<f32>(48) + (f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000))), (f32)(t->at<f32>(52) + (f32)((f64)(s32)(t->at<s16>(276)))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v12)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P(t->at<u32>(200)), P(t));
        }
        else
        {
          v9 = t->at<s16>(278) ^ 0x80000000;
          v11 = t->at<s16>(274) ^ 0x80000000;
          v13 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( result, (f32)(t->at<f32>(44) + (f32)((f64)(s32)(((u32)(s64)(v13)) ^ 0x80000000))), (f32)(t->at<f32>(48) + (f32)((f64)(s32)(((u32)(s64)(v11)) ^ 0x80000000))), (f32)(t->at<f32>(52) + (f32)((f64)(s32)(t->at<s16>(276)))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    v7 = P(t->at<u32>(196));
    if ( v7 )
      mem<u32>(v7) = 1;
    return kill_task(P(t));
  }
  return;
}

// 801BFECC eparts154_move__FP7task_st
void eparts154_move(task_st* t) {
    f64 v1 = 0;
    s32 v2 = 0;
    f64 v3 = 0;

  v1 = 1.2f;
  t->at<f32>(60) = 1.2f;
  v2 = t->at<s16>(40);
  if ( v2 == 773 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(60) = v1;
      t->at<u16>(42) |= 1u;
    }
    { mdl_type02_move(P(t), P((gc<u8>(0x803BFC08)))); return; }
  }
  if ( v2 < 773 )
  {
    if ( v2 >= 706 || v2 < 704 )
      return;
    { mdl_type02_move(P(t), P((gc<u8>(0x803BFC08)))); return; }
  }
  if ( v2 == 775 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(60) = v1;
      t->at<f32>(488) = 0.7f;
      t->at<u32>(480) = 255;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = -84227841;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x803BFC08)))); return; }
  }
  else if ( v2 < 775 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(60) = v1;
      v3 = 0.0f;
      t->at<f32>(488) = 0.0f;
      t->at<f32>(484) = v3;
      t->at<f32>(480) = v3;
      t->at<f32>(476) = v3;
      t->at<f32>(472) = v3;
      t->at<f32>(468) = v3;
    }
    { sp3d_type03_move(P(t), P((gc<u8>(0x803BFC08)))); return; }
  }
  return;
}

// 801BFFE4 eparts142_move__FP7task_st
void eparts142_move(task_st* t) {
    alignas(8) u8 frame_[224] = {};  // original stack layout
    f32 (&v35)[3] = *reinterpret_cast<f32 (*)[3]>(frame_ + 8);
    f32 (&v36)[3] = *reinterpret_cast<f32 (*)[3]>(frame_ + 20);
    f32& v37 = *reinterpret_cast<f32*>(frame_ + 32);
    f32& v38 = *reinterpret_cast<f32*>(frame_ + 36);
    f32& v39 = *reinterpret_cast<f32*>(frame_ + 40);
    f32 (&v40)[3] = *reinterpret_cast<f32 (*)[3]>(frame_ + 44);
    f32 (&v41)[4] = *reinterpret_cast<f32 (*)[4]>(frame_ + 56);
    f64& v42 = *reinterpret_cast<f64*>(frame_ + 72);
    s64& v43 = *reinterpret_cast<s64*>(frame_ + 80);
    s64& v44 = *reinterpret_cast<s64*>(frame_ + 88);
    f64& v45 = *reinterpret_cast<f64*>(frame_ + 96);
    s32& v47 = *reinterpret_cast<s32*>(frame_ + 108);
    s32 v7 = 0;
    s32 result = 0;
    s32 v9 = 0;
    f64 v10 = 0;
    u32* v11 = nullptr;
    f64 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    f64 v16 = 0;
    f64 v17 = 0;
    f64 v18 = 0;
    f64 v19 = 0;
    f64 v20 = 0;
    s32 v21 = 0;
    u32 v22 = 0;
    s32 v23 = 0;
    u32 v24 = 0;
    u32 v25 = 0;
    u32 v26 = 0;
    u32 v27 = 0;
    u32 v28 = 0;
    s32 v29 = 0;

  v7 = t->at<u32>(12);
  result = (s32)(gc<u8>(0x803C0000));
  v9 = mem<u32>(v7 + 200);
  if ( g_pauseCount )
    goto LABEL_14;
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((gc<u8>(0x803BFC08))), t->at<u16>(40)));
      set_seq2(P(mem<u32>(gc<u8>(0x803BFC08) + 1 * (20 * t->at<s16>(496) + 8))), P(&t->at<u8>(260)));
      set_seq2(P(mem<u32>(gc<u8>(0x803BFC08) + 1 * (20 * t->at<s16>(496) + 12))), P(&t->at<u8>(284)));
      v10 = 0.0f;
      ++t->at<u8>(24);
      t->at<f32>(228) = v10;
      t->at<u32>(36) = P(game_rand() % 10);
      t->at<u32>(332) = P(mem<u32>(t->at<u32>(200)));
      if ( t->at<u32>(332) )
      {
        mem<s16>(gc<u8>(0x803BFBFC)) = 0;
        mem<s32>(gc<u8>(0x803BFC04)) = P(mem<u32>(v9 + 164) + mem<u32>(v7 + 336));
        result = sub_80169EA4((s32)(gc<u8>(0x803BFBD8)), (s32)t);
      }
      else
      {
        mem<s16>(gc<u8>(0x803BFBCC)) = 0;
        mem<s32>(gc<u8>(0x803BFBD4)) = P(mem<u32>(v9 + 164));
        result = sub_80169EA4((s32)(gc<u8>(0x803BFBA8)), (s32)t);
        mem<u32>(v7 + 336) = P(result);
      }
    }
    goto LABEL_14;
  }
  do_seq2(P(&t->at<u8>(260)));
  do_seq2(P(&t->at<u8>(284)));
  if ( !t->at<u16>(266) )
  {
LABEL_14:
    if ( t->at<u8>(24) )
    {
      t->at<f32>(228) = t->at<f32>(228) + 0.058823529411764705;
      v12 = 0.0f;
      v13 = 0.0f;
      v14 = -20000.0f;
      if ( t->at<u32>(332) )
      {
        v15 = -3000.0f;
        v16 = 1000.0f;
        set_vector3d( P((u8*)v41), 2000.0f, (f32)(2000.0f + t->at<f32>(48)), -4000.0f);
      }
      else
      {
        v15 = 3000.0f;
        v16 = -1000.0f;
        set_vector3d( P((u8*)v41), 2000.0f, (f32)(2000.0f + t->at<f32>(48)), 4000.0f);
      }
      set_vector3d(P((u8*)v40), t->at<f32>(44), t->at<f32>(48), t->at<f32>(52));
      v17 = (f32)ppc_fmadds(-2.0f, (f32)(t->at<f32>(228) * (f32)(t->at<f32>(228) * t->at<f32>(228))), (f32)(3.0f * (f32)(t->at<f32>(228) * t->at<f32>(228))));
      v18 = (f32)(t->at<f32>(228) - (f32)ppc_fmsubs(2.0f, (f32)(t->at<f32>(228) * t->at<f32>(228)), (f32)(t->at<f32>(228) * (f32)(t->at<f32>(228) * t->at<f32>(228)))));
      v19 = (f32)(1.0f + (f32)ppc_fmsubs(2.0f, (f32)(t->at<f32>(228) * (f32)(t->at<f32>(228) * t->at<f32>(228))), (f32)(3.0f * (f32)(t->at<f32>(228) * t->at<f32>(228)))));
      v20 = (f32)((f32)(t->at<f32>(228) * (f32)(t->at<f32>(228) * t->at<f32>(228))) - (f32)(t->at<f32>(228) * t->at<f32>(228)));
      t->at<f32>(216) = v41[0] * (f32)(1.0f + (f32)ppc_fmsubs(2.0f, (f32)(t->at<f32>(228) * (f32)(t->at<f32>(228) * t->at<f32>(228))), (f32)(3.0f * (f32)(t->at<f32>(228) * t->at<f32>(228)))));
      t->at<f32>(216) = ppc_fmadds(v40[0], (f32)v17, t->at<f32>(216));
      t->at<f32>(216) = ppc_fmadds((f32)v14, (f32)v18, t->at<f32>(216));
      t->at<f32>(216) = ppc_fmadds((f32)v12, (f32)v20, t->at<f32>(216));
      t->at<f32>(220) = v41[1] * (f32)v19;
      t->at<f32>(220) = ppc_fmadds(v40[1], (f32)v17, t->at<f32>(220));
      t->at<f32>(220) = ppc_fmadds((f32)v12, (f32)v18, t->at<f32>(220));
      t->at<f32>(220) = ppc_fmadds((f32)v13, (f32)v20, t->at<f32>(220));
      t->at<f32>(224) = v41[2] * (f32)v19;
      t->at<f32>(224) = ppc_fmadds(v40[2], (f32)v17, t->at<f32>(224));
      t->at<f32>(224) = ppc_fmadds((f32)v15, (f32)v18, t->at<f32>(224));
      t->at<f32>(224) = ppc_fmadds((f32)v16, (f32)v20, t->at<f32>(224));
      unit_matrix(P(&t->at<u8>(136)));
      v21 = t->at<s16>(276);
      v22 = t->at<s16>(274) ^ 0x80000000;
      v42 = t->at<s16>(272) ^ 0x80000000;
      v43 = (u32)(v22);
      v44 = (u32)(v21 ^ 0x80000000);
      scale_matrix( (f32)((f32)((f64)(s32)(((u32)(s64)(v42)) ^ 0x80000000)) / 100.0f), (f32)((f32)((f64)(s32)(((u32)(s64)(v43)) ^ 0x80000000)) / 100.0f), (f32)((f32)((f64)(s32)(((u32)(s64)(v44)) ^ 0x80000000)) / 100.0f), P(&t->at<u8>(136)));
      v23 = t->at<s16>(298);
      v45 = (v23 << 16) ^ 0x80000000;
      v47 = (s32)(((f64)(s32)(((u32)(s64)(v45)) ^ 0x80000000)) / 360.0);
      rot_y_matrix(v47, P(&t->at<u8>(136)));
      trans_matrix(t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), P(&t->at<u8>(136)));
      scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
      v37 = mem<f32>(gc<u8>(0x80273540));
      v38 = mem<f32>(gc<u8>(0x80273544));
      v39 = mem<f32>(gc<u8>(0x80273548));
      rot_trans_vect(P((u8*)&v37), P((u8*)&v37), P(&t->at<u8>(136)));
      if ( t->at<u32>(332) )
      {
        mem<f32>(gc<u8>(0x803BFBE0)) = v37;
        mem<f32>(gc<u8>(0x803BFBE4)) = v38;
        mem<f32>(gc<u8>(0x803BFBE8)) = 500.0f + v39;
        mem<f32>(gc<u8>(0x803BFBEC)) = v37;
        mem<f32>(gc<u8>(0x803BFBF0)) = v38;
        mem<f32>(gc<u8>(0x803BFBF4)) = v39 - 500.0f;
      }
      else
      {
        mem<f32>(gc<u8>(0x803BFBB0)) = v37;
        mem<f32>(gc<u8>(0x803BFBB4)) = v38;
        mem<f32>(gc<u8>(0x803BFBB8)) = 500.0f + v39;
        mem<f32>(gc<u8>(0x803BFBBC)) = v37;
        mem<f32>(gc<u8>(0x803BFBC0)) = v38;
        mem<f32>(gc<u8>(0x803BFBC4)) = v39 - 500.0f;
      }
      v24 = set_rgba(P(mem<u32>(gc<u8>(0x803BFC08) + 1 * (20 * t->at<s16>(496) + 4))), t->at<u16>(278));
      disp_mdl2_custom( P(&t->at<u8>(136)), mem<u16>(gc<u8>(0x803BFC08) + 1 * (20 * t->at<s16>(496) + 2)), 0, v24, 3, 0.0f, 0.0f, 0);
      unit_vector3d(P((u8*)v36));
      rot_trans_vect(P((u8*)v36), P((u8*)v36), P(&t->at<u8>(136)));
      unit_matrix(P(&t->at<u8>(88)));
      rot_x_matrix(0x4000, P(&t->at<u8>(88)));
      trans_matrix(v36[0], -10.0f, v36[2], P(&t->at<u8>(88)));
      v25 = set_rgba(0xFFu, 0);
      v26 = set_rgba(0xFFu, 0);
      v27 = set_rgba(0xFFu, 0);
      v28 = set_rgba(0x6464C8FFu, 0);
      disp_free_circle(P(&t->at<u8>(88)), 1.0f, v28, v27, v26, v25, 20);
      result = t->at<u32>(36);
      t->at<u32>(36) = P(result - 1);
      if ( !result )
      {
        game_rand();
        t->at<u32>(36) = 2;
        unit_vector3d(P((u8*)v35));
        v29 = game_rand();
        rot_trans_vect(P((gc<u8>(0x803BFCA8) + 1 * (12 * (v29 % 10)))), P((u8*)v35), P(&t->at<u8>(136)));
        make_eparts( 564, v35[0], v35[1], v35[2], 0.75f, nullptr, nullptr, nullptr, P(t));
      }
    }
    goto LABEL_23;
  }
  if ( t->at<u32>(332) )
    mem<s16>(gc<u8>(0x803BFBFC)) = 1;
  else
    mem<s16>(gc<u8>(0x803BFBCC)) = 1;
  v11 = P(t->at<u32>(196));
  if ( v11 )
    mem<u32>(v11) = 0;
  kill_task(P(t));
LABEL_23:
  return;
}

// 801C066C eparts141_move__FP7task_st
void eparts141_move(task_st* t) {
    alignas(8) u8 frame_[224] = {};  // original stack layout
    f32 (&v32)[3] = *reinterpret_cast<f32 (*)[3]>(frame_ + 8);
    f32 (&v33)[3] = *reinterpret_cast<f32 (*)[3]>(frame_ + 20);
    f32& v34 = *reinterpret_cast<f32*>(frame_ + 32);
    f32& v35 = *reinterpret_cast<f32*>(frame_ + 36);
    f32& v36 = *reinterpret_cast<f32*>(frame_ + 40);
    f32& v37 = *reinterpret_cast<f32*>(frame_ + 44);
    f32& v38 = *reinterpret_cast<f32*>(frame_ + 48);
    f32& v39 = *reinterpret_cast<f32*>(frame_ + 52);
    f32 (&v40)[3] = *reinterpret_cast<f32 (*)[3]>(frame_ + 56);
    f32 (&v41)[3] = *reinterpret_cast<f32 (*)[3]>(frame_ + 68);
    f64& v42 = *reinterpret_cast<f64*>(frame_ + 80);
    s64& v43 = *reinterpret_cast<s64*>(frame_ + 88);
    s64& v44 = *reinterpret_cast<s64*>(frame_ + 96);
    f64& v45 = *reinterpret_cast<f64*>(frame_ + 104);
    s32& v47 = *reinterpret_cast<s32*>(frame_ + 116);
    s32 v7 = 0;
    s32 v8 = 0;
    s8 v9 = 0;
    f64 v10 = 0;
    s32 result = 0;
    f64 v12 = 0;
    u32* v13 = nullptr;
    s32 v14 = 0;
    f64 v15 = 0;
    f64 v16 = 0;
    f64 v17 = 0;
    s32 v18 = 0;
    u32 v19 = 0;
    s32 v20 = 0;
    u32 v21 = 0;
    u32 v22 = 0;
    u32 v23 = 0;
    u32 v24 = 0;
    u32 v25 = 0;
    s32 v26 = 0;
    f32 FP27 = 0;
    f32 FP28 = 0;
    f32 FP29 = 0;
    f32 FP30 = 0;
    f32 FP31 = 0;

  v7 = t->at<u32>(12);
  v8 = mem<u32>(v7 + 200);
  if ( t->at<u32>(344) == 2 )
  {
    if ( t->at<u32>(332) )
    {
      mem<s16>(gc<u8>(0x803BFBFC)) = 0;
      mem<s32>(gc<u8>(0x803BFC04)) = P(mem<u32>(v8 + 164) + mem<u32>(v7 + 336));
      sub_80169EA4((s32)(gc<u8>(0x803BFBD8)), (s32)t);
    }
    else
    {
      mem<s16>(gc<u8>(0x803BFBCC)) = 0;
      mem<s32>(gc<u8>(0x803BFBD4)) = P(mem<u32>(v8 + 164));
      mem<u32>(v7 + 336) = P(sub_80169EA4((s32)(gc<u8>(0x803BFBA8)), (s32)t));
    }
  }
  if ( g_pauseCount )
    goto LABEL_19;
  v9 = t->at<u8>(24);
  if ( v9 == 1 )
  {
    if ( t->at<s32>(344) >= 11 )
    {
      v12 = 0.0f;
      t->at<u8>(24) = P(v9 + 1);
      t->at<f32>(228) = v12;
      t->at<u32>(344) = 0;
      set_vector3d(P((u8*)&v37), v12, v12, v12);
      set_vector3d(P(&t->at<u8>(216)), 0.0f, 0.0f, 0.0f);
      rot_trans_vect(P((u8*)&v37), P(&t->at<u8>(216)), P(&t->at<u8>(136)));
    }
  }
  else
  {
    if ( v9 < 1 )
    {
      if ( v9 >= 0 )
      {
        t->at<u16>(496) = P(get_set_no(P((gc<u8>(0x803BFC08))), t->at<u16>(40)));
        set_seq2(P(mem<u32>(gc<u8>(0x803BFC08) + 1 * (20 * t->at<s16>(496) + 8))), P(&t->at<u8>(260)));
        set_seq2(P(mem<u32>(gc<u8>(0x803BFC08) + 1 * (20 * t->at<s16>(496) + 12))), P(&t->at<u8>(284)));
        v10 = 0.0f;
        ++t->at<u8>(24);
        t->at<f32>(228) = v10;
        t->at<u32>(332) = P(mem<u32>(t->at<u32>(200)));
        t->at<u32>(344) = 0;
        result = game_rand() % 10 + 10;
        t->at<u32>(36) = P(result);
        mem<s16>(gc<u8>(0x803BFBCC)) = 1;
        goto LABEL_33;
      }
      goto LABEL_19;
    }
    if ( v9 >= 3 )
    {
LABEL_19:
      v14 = (s8)t->at<u8>(24);
      if ( v14 == 1 )
      {
        v15 = 0.09090909090909091;
        FP31 = 0.0f;
        ++t->at<u32>(344);
        t->at<f32>(228) = t->at<f32>(228) + v15;
        FP30 = FP31;
        FP27 = FP31;
        if ( t->at<u32>(332) )
        {
          FP29 = -3000.0f;
          FP28 = -2000.0f;
          set_vector3d( P((u8*)v41), (f32)(mem<f32>(v8) - 2000.0f), (f32)(mem<f32>(v8 + 4) - 200.0f), (f32)(mem<f32>(v8 + 8) - 1500.0f));
        }
        else
        {
          FP29 = 3000.0f;
          FP28 = -2000.0f;
          set_vector3d( P((u8*)v41), (f32)(mem<f32>(v8) - 2000.0f), (f32)(mem<f32>(v8 + 4) - 200.0f), (f32)(1500.0f + mem<f32>(v8 + 8)));
        }
        set_vector3d(P((u8*)v40), mem<f32>(v8), mem<f32>(v8 + 4), mem<f32>(v8 + 8));
      }
      else if ( v14 == 2 )
      {
        FP31 = 0.0f;
        t->at<f32>(228) = t->at<f32>(228) + 0.020833333333333332;
        if ( t->at<u32>(332) )
        {
          FP30 = 1000.0f;
          FP29 = -2000.0f;
          FP27 = 1000.0f;
          FP28 = -1000.0f;
          set_vector3d(P((u8*)v41), mem<f32>(v8), mem<f32>(v8 + 4), mem<f32>(v8 + 8));
          set_vector3d( P((u8*)v40), (f32)(mem<f32>(v8) - 3000.0f), (f32)(200.0f + mem<f32>(v8 + 4)), (f32)(mem<f32>(v8 + 8) - 2000.0f));
        }
        else
        {
          FP28 = -1000.0f;
          FP30 = 1000.0f;
          FP27 = -1000.0f;
          FP29 = 2000.0f;
          set_vector3d(P((u8*)v41), mem<f32>(v8), mem<f32>(v8 + 4), mem<f32>(v8 + 8));
          set_vector3d( P((u8*)v40), (f32)(mem<f32>(v8) - 3000.0f), (f32)(200.0f + mem<f32>(v8 + 4)), (f32)(2000.0f + mem<f32>(v8 + 8)));
        }
      }
      v16 = (f32)ppc_fmadds((f32)FP31, (f32)((f32)(t->at<f32>(228) * (f32)(t->at<f32>(228) * t->at<f32>(228))) - (f32)(t->at<f32>(228) * t->at<f32>(228))), (f32)ppc_fmadds((f32)FP31, (f32)(t->at<f32>(228) - (f32)ppc_fmsubs(2.0f, (f32)(t->at<f32>(228) * t->at<f32>(228)), (f32)(t->at<f32>(228) * (f32)(t->at<f32>(228) * t->at<f32>(228))))), (f32)ppc_fmadds(v40[1], (f32)ppc_fmadds(-2.0f, (f32)(t->at<f32>(228) * (f32)(t->at<f32>(228) * t->at<f32>(228))), (f32)(3.0f * (f32)(t->at<f32>(228) * t->at<f32>(228)))), (f32)(v41[1] * (f32)(1.0f + (f32)ppc_fmsubs(2.0f, (f32)(t->at<f32>(228) * (f32)(t->at<f32>(228) * t->at<f32>(228))), (f32)(3.0f * (f32)(t->at<f32>(228) * t->at<f32>(228)))))))));
      v17 = (f32)ppc_fmadds((f32)FP27, (f32)((f32)(t->at<f32>(228) * (f32)(t->at<f32>(228) * t->at<f32>(228))) - (f32)(t->at<f32>(228) * t->at<f32>(228))), (f32)ppc_fmadds((f32)FP29, (f32)(t->at<f32>(228) - (f32)ppc_fmsubs(2.0f, (f32)(t->at<f32>(228) * t->at<f32>(228)), (f32)(t->at<f32>(228) * (f32)(t->at<f32>(228) * t->at<f32>(228))))), (f32)ppc_fmadds(v40[2], (f32)ppc_fmadds(-2.0f, (f32)(t->at<f32>(228) * (f32)(t->at<f32>(228) * t->at<f32>(228))), (f32)(3.0f * (f32)(t->at<f32>(228) * t->at<f32>(228)))), (f32)(v41[2] * (f32)(1.0f + (f32)ppc_fmsubs(2.0f, (f32)(t->at<f32>(228) * (f32)(t->at<f32>(228) * t->at<f32>(228))), (f32)(3.0f * (f32)(t->at<f32>(228) * t->at<f32>(228)))))))));
      v37 = ppc_fmadds((f32)FP28, (f32)((f32)(t->at<f32>(228) * (f32)(t->at<f32>(228) * t->at<f32>(228))) - (f32)(t->at<f32>(228) * t->at<f32>(228))), (f32)ppc_fmadds((f32)FP30, (f32)(t->at<f32>(228) - (f32)ppc_fmsubs(2.0f, (f32)(t->at<f32>(228) * t->at<f32>(228)), (f32)(t->at<f32>(228) * (f32)(t->at<f32>(228) * t->at<f32>(228))))), (f32)ppc_fmadds(v40[0], (f32)ppc_fmadds(-2.0f, (f32)(t->at<f32>(228) * (f32)(t->at<f32>(228) * t->at<f32>(228))), (f32)(3.0f * (f32)(t->at<f32>(228) * t->at<f32>(228)))), (f32)(v41[0] * (f32)(1.0f + (f32)ppc_fmsubs(2.0f, (f32)(t->at<f32>(228) * (f32)(t->at<f32>(228) * t->at<f32>(228))), (f32)(3.0f * (f32)(t->at<f32>(228) * t->at<f32>(228)))))))));
      v38 = v16;
      v39 = v17;
      unit_matrix(P(&t->at<u8>(136)));
      v18 = t->at<s16>(276);
      v19 = t->at<s16>(274) ^ 0x80000000;
      v42 = t->at<s16>(272) ^ 0x80000000;
      v43 = (u32)(v19);
      v44 = (u32)(v18 ^ 0x80000000);
      scale_matrix( (f32)((f32)((f64)(s32)(((u32)(s64)(v42)) ^ 0x80000000)) / 100.0f), (f32)((f32)((f64)(s32)(((u32)(s64)(v43)) ^ 0x80000000)) / 100.0f), (f32)((f32)((f64)(s32)(((u32)(s64)(v44)) ^ 0x80000000)) / 100.0f), P(&t->at<u8>(136)));
      v20 = t->at<s16>(298);
      v45 = (v20 << 16) ^ 0x80000000;
      v47 = (s32)(((f64)(s32)(((u32)(s64)(v45)) ^ 0x80000000)) / 360.0);
      rot_y_matrix(v47, P(&t->at<u8>(136)));
      trans_matrix(v37, v38, v39, P(&t->at<u8>(136)));
      v34 = mem<f32>(gc<u8>(0x80273534));
      v35 = mem<f32>(gc<u8>(0x80273538));
      v36 = mem<f32>(gc<u8>(0x8027353C));
      rot_trans_vect(P((u8*)&v34), P((u8*)&v34), P(&t->at<u8>(136)));
      if ( t->at<u32>(332) )
      {
        mem<f32>(gc<u8>(0x803BFBE0)) = v34;
        mem<f32>(gc<u8>(0x803BFBE4)) = v35;
        mem<f32>(gc<u8>(0x803BFBE8)) = 500.0f + v36;
        mem<f32>(gc<u8>(0x803BFBEC)) = v34;
        mem<f32>(gc<u8>(0x803BFBF0)) = v35;
        mem<f32>(gc<u8>(0x803BFBF4)) = v36 - 500.0f;
      }
      else
      {
        mem<f32>(gc<u8>(0x803BFBB0)) = v34;
        mem<f32>(gc<u8>(0x803BFBB4)) = v35;
        mem<f32>(gc<u8>(0x803BFBB8)) = 500.0f + v36;
        mem<f32>(gc<u8>(0x803BFBBC)) = v34;
        mem<f32>(gc<u8>(0x803BFBC0)) = v35;
        mem<f32>(gc<u8>(0x803BFBC4)) = v36 - 500.0f;
      }
      v21 = set_rgba(P(mem<u32>(gc<u8>(0x803BFC08) + 1 * (20 * t->at<s16>(496) + 4))), t->at<u16>(278));
      disp_mdl2_custom( P(&t->at<u8>(136)), mem<u16>(gc<u8>(0x803BFC08) + 1 * (20 * t->at<s16>(496) + 2)), 0, v21, 3, 0.0f, 0.0f, 0);
      unit_vector3d(P((u8*)v33));
      rot_trans_vect(P((u8*)v33), P((u8*)v33), P(&t->at<u8>(136)));
      unit_matrix(P(&t->at<u8>(88)));
      rot_x_matrix(0x4000, P(&t->at<u8>(88)));
      trans_matrix(v33[0], -10.0f, v33[2], P(&t->at<u8>(88)));
      v22 = set_rgba(0xFFu, 0);
      v23 = set_rgba(0xFFu, 0);
      v24 = set_rgba(0xFFu, 0);
      v25 = set_rgba(0x6464C8FFu, 0);
      disp_free_circle(P(&t->at<u8>(88)), 1.0f, v25, v24, v23, v22, 20);
      result = t->at<u32>(36);
      t->at<u32>(36) = P(result - 1);
      if ( !result )
      {
        game_rand();
        t->at<u32>(36) = 2;
        unit_vector3d(P((u8*)v32));
        v26 = game_rand();
        rot_trans_vect(P((gc<u8>(0x803BFCA8) + 1 * (12 * (v26 % 10)))), P((u8*)v32), P(&t->at<u8>(136)));
        make_eparts( 564, v32[0], v32[1], v32[2], 0.75f, nullptr, nullptr, nullptr, P(t));
      }
      goto LABEL_33;
    }
  }
  do_seq2(P(&t->at<u8>(260)));
  do_seq2(P(&t->at<u8>(284)));
  if ( !t->at<u16>(266) )
    goto LABEL_19;
  v13 = P(t->at<u32>(196));
  if ( v13 )
    mem<u32>(v13) = 0;
  kill_task(P(t));
LABEL_33:
  return;
}

// 801C0E24 eparts140_move__FP7task_st
void eparts140_move(task_st* t) {
    alignas(8) u8 frame_[144] = {};  // original stack layout
    f32 (&v19)[3] = *reinterpret_cast<f32 (*)[3]>(frame_ + 8);
    f32 (&v20)[3] = *reinterpret_cast<f32 (*)[3]>(frame_ + 20);
    f32& v21 = *reinterpret_cast<f32*>(frame_ + 32);
    f32& v22 = *reinterpret_cast<f32*>(frame_ + 36);
    f32& v23 = *reinterpret_cast<f32*>(frame_ + 40);
    f32 (&v24)[3] = *reinterpret_cast<f32 (*)[3]>(frame_ + 44);
    f32 (&v25)[4] = *reinterpret_cast<f32 (*)[4]>(frame_ + 56);
    f64& v26 = *reinterpret_cast<f64*>(frame_ + 72);
    s64& v27 = *reinterpret_cast<s64*>(frame_ + 80);
    s64& v28 = *reinterpret_cast<s64*>(frame_ + 88);
    f64& v29 = *reinterpret_cast<f64*>(frame_ + 96);
    s32& v31 = *reinterpret_cast<s32*>(frame_ + 108);
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    f64 v6 = 0;
    u32* v7 = nullptr;
    u32* v8 = nullptr;
    f64 v9 = 0;
    s32 v10 = 0;
    u32 v11 = 0;
    s32 v12 = 0;
    u32 v13 = 0;
    u32 v14 = 0;
    u32 v15 = 0;
    u32 v16 = 0;
    u32 v17 = 0;
    s32 v18 = 0;

  v3 = t->at<u32>(12);
  result = (s32)(gc<u8>(0x803C0000));
  v4 = mem<u32>(v3 + 200);
  if ( !g_pauseCount )
  {
    v5 = (s8)t->at<u8>(24);
    if ( v5 == 1 )
    {
      do_seq2(P(&t->at<u8>(260)));
      do_seq2(P(&t->at<u8>(284)));
      if ( t->at<u16>(266) )
      {
        v7 = P(t->at<u32>(196));
        if ( v7 )
          mem<u32>(v7) = 0;
        return kill_task(P(t));
      }
      result = t->at<u32>(32);
      t->at<u32>(32) = P(result + 1);
    }
    else
    {
      if ( v5 < 1 )
      {
        if ( v5 >= 0 )
        {
          t->at<u16>(496) = P(get_set_no(P((gc<u8>(0x803BFC08))), t->at<u16>(40)));
          set_seq2(P(mem<u32>(gc<u8>(0x803BFC08) + 1 * (20 * t->at<s16>(496) + 8))), P(&t->at<u8>(260)));
          set_seq2(P(mem<u32>(gc<u8>(0x803BFC08) + 1 * (20 * t->at<s16>(496) + 12))), P(&t->at<u8>(284)));
          v6 = 0.0f;
          ++t->at<u8>(24);
          t->at<f32>(228) = v6;
          t->at<u32>(332) = P(mem<u32>(t->at<u32>(200)));
          t->at<f32>(216) = t->at<f32>(44);
          t->at<f32>(220) = t->at<f32>(48);
          t->at<f32>(224) = t->at<f32>(52);
          t->at<u32>(32) = 0;
          t->at<u32>(36) = P(game_rand() % 10 + 10);
          if ( t->at<u32>(332) )
          {
            mem<s16>(gc<u8>(0x803BFBFC)) = 0;
            mem<s32>(gc<u8>(0x803BFC04)) = P(mem<u32>(v4 + 164) + mem<u32>(v3 + 336));
            result = sub_80169EA4((s32)(gc<u8>(0x803BFBD8)), (s32)t);
          }
          else
          {
            mem<s16>(gc<u8>(0x803BFBCC)) = 0;
            mem<s32>(gc<u8>(0x803BFBD4)) = P(mem<u32>(v4 + 164));
            result = sub_80169EA4((s32)(gc<u8>(0x803BFBA8)), (s32)t);
            mem<u32>(v3 + 336) = P(result);
          }
        }
        goto LABEL_20;
      }
      if ( v5 < 3 )
      {
        do_seq2(P(&t->at<u8>(260)));
        do_seq2(P(&t->at<u8>(284)));
        if ( t->at<u16>(266) )
        {
          v8 = P(t->at<u32>(196));
          if ( v8 )
            mem<u32>(v8) = 0;
          return kill_task(P(t));
        }
      }
    }
  }
LABEL_20:
  if ( (s8)t->at<u8>(24) > 0 )
  {
    t->at<f32>(228) = t->at<f32>(228) + 0.03333333333333333;
    if ( t->at<u32>(332) )
      set_vector3d(P((u8*)v24), 0.0f, -300.0f, 100.0f);
    else
      set_vector3d(P((u8*)v24), 0.0f, -200.0f, -150.0f);
    set_vector3d(P((u8*)v25), t->at<f32>(44), t->at<f32>(48), t->at<f32>(52));
    v9 = 30.0f;
    t->at<f32>(216) = t->at<f32>(216) + (f32)((f32)(v24[0] - v25[0]) / 30.0f);
    t->at<f32>(220) = t->at<f32>(220) + (f32)((f32)(v24[1] - v25[1]) / (f32)v9);
    t->at<f32>(224) = t->at<f32>(224) + (f32)((f32)(v24[2] - v25[2]) / (f32)v9);
    unit_matrix(P(&t->at<u8>(136)));
    v10 = t->at<s16>(276);
    v11 = t->at<s16>(274) ^ 0x80000000;
    v26 = t->at<s16>(272) ^ 0x80000000;
    v27 = (u32)(v11);
    v28 = (u32)(v10 ^ 0x80000000);
    scale_matrix( (f32)((f32)((f64)(s32)(((u32)(s64)(v26)) ^ 0x80000000)) / 100.0f), (f32)((f32)((f64)(s32)(((u32)(s64)(v27)) ^ 0x80000000)) / 100.0f), (f32)((f32)((f64)(s32)(((u32)(s64)(v28)) ^ 0x80000000)) / 100.0f), P(&t->at<u8>(136)));
    v12 = t->at<s16>(298);
    v29 = (v12 << 16) ^ 0x80000000;
    v31 = (s32)(((f64)(s32)(((u32)(s64)(v29)) ^ 0x80000000)) / 360.0);
    rot_y_matrix(v31, P(&t->at<u8>(136)));
    trans_matrix(t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), P(&t->at<u8>(136)));
    v21 = mem<f32>(gc<u8>(0x80273528));
    v22 = mem<f32>(gc<u8>(0x8027352C));
    v23 = mem<f32>(gc<u8>(0x80273530));
    rot_trans_vect(P((u8*)&v21), P((u8*)&v21), P(&t->at<u8>(136)));
    if ( t->at<u32>(332) )
    {
      mem<f32>(gc<u8>(0x803BFBE0)) = v21;
      mem<f32>(gc<u8>(0x803BFBE4)) = v22;
      mem<f32>(gc<u8>(0x803BFBE8)) = 500.0f + v23;
      mem<f32>(gc<u8>(0x803BFBEC)) = v21;
      mem<f32>(gc<u8>(0x803BFBF0)) = v22;
      mem<f32>(gc<u8>(0x803BFBF4)) = v23 - 500.0f;
    }
    else
    {
      mem<f32>(gc<u8>(0x803BFBB0)) = v21;
      mem<f32>(gc<u8>(0x803BFBB4)) = v22;
      mem<f32>(gc<u8>(0x803BFBB8)) = 500.0f + v23;
      mem<f32>(gc<u8>(0x803BFBBC)) = v21;
      mem<f32>(gc<u8>(0x803BFBC0)) = v22;
      mem<f32>(gc<u8>(0x803BFBC4)) = v23 - 500.0f;
    }
    v13 = set_rgba(P(mem<u32>(gc<u8>(0x803BFC08) + 1 * (20 * t->at<s16>(496) + 4))), t->at<u16>(278));
    disp_mdl2_custom( P(&t->at<u8>(136)), mem<u16>(gc<u8>(0x803BFC08) + 1 * (20 * t->at<s16>(496) + 2)), 0, v13, 3, 0.0f, 0.0f, 0);
    unit_vector3d(P((u8*)v20));
    rot_trans_vect(P((u8*)v20), P((u8*)v20), P(&t->at<u8>(136)));
    unit_matrix(P(&t->at<u8>(88)));
    rot_x_matrix(0x4000, P(&t->at<u8>(88)));
    trans_matrix(v20[0], -10.0f, v20[2], P(&t->at<u8>(88)));
    v14 = set_rgba(0xFFu, 0);
    v15 = set_rgba(0xFFu, 0);
    v16 = set_rgba(0xFFu, 0);
    v17 = set_rgba(0x6464C8FFu, 0);
    disp_free_circle(P(&t->at<u8>(88)), 1.0f, v17, v16, v15, v14, 20);
    result = t->at<u32>(36);
    t->at<u32>(36) = P(result - 1);
    if ( !result )
    {
      game_rand();
      t->at<u32>(36) = 2;
      unit_vector3d(P((u8*)v19));
      v18 = game_rand();
      rot_trans_vect(P((gc<u8>(0x803BFCA8) + 1 * (12 * (v18 % 10)))), P((u8*)v19), P(&t->at<u8>(136)));
      return make_eparts( 564, v19[0], v19[1], v19[2], 0.75f, nullptr, nullptr, nullptr, P(t));
    }
  }
  return;
}

// 801C13DC effect056_move__FP7task_st
void effect056_move(task_st* t) {
    alignas(8) u8 frame_[168] = {};  // original stack layout
    f32& v24 = *reinterpret_cast<f32*>(frame_ + 8);
    f32& v25 = *reinterpret_cast<f32*>(frame_ + 12);
    f32& v26 = *reinterpret_cast<f32*>(frame_ + 16);
    VECTOR3D (&v27)[12] = *reinterpret_cast<VECTOR3D (*)[12]>(frame_ + 20);
    f64& v28 = *reinterpret_cast<f64*>(frame_ + 32);
    s64& v29 = *reinterpret_cast<s64*>(frame_ + 40);
    s64& v30 = *reinterpret_cast<s64*>(frame_ + 48);
    f64& v31 = *reinterpret_cast<f64*>(frame_ + 56);
    s32 result = 0;
    u8* v3 = nullptr;
    f64 v4 = 0;
    u32* v5 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    u32 v11 = 0;
    s32 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    s32 v15 = 0;
    u32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    u32 v20 = 0;
    s32 v21 = 0;
    f64 v22 = 0;
    u8* v23 = nullptr;

  v3 = P(&t->at<u8>(24));
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !*v3 )
    {
      set_seq3(P((gc<u8>(0x803BF428))), P(v3 + 236));
      unit_vector3d(P(v27));
      rot_trans_vect(P(v27), P((u8*)&v24), P(mem<u32>(reinterpret_cast<u8*>(v3) + 160)));
      v4 = 1.0f;
      at<f32>(v3, 20) = v24;
      at<f32>(v3, 24) = v25;
      at<f32>(v3, 28) = v26;
      ++*v3;
      at<u32>(v3, 312) = 0;
      at<u32>(v3, 308) = 0;
      at<f32>(v3, 32) = v4;
      at<u32>(v3, 328) = 6;
    }
    while ( !at<u16>(v3, 242) )
    {
      do_seq3(P(v3 + 236));
      result = at<s16>(v3, 246);
      if ( (result & 0x8000u) == 0 )
      {
        if ( result < 690 || result > 692 )
        {
          if ( at<u16>(v3, 258) )
          {
            v18 = at<s16>(v3, 248);
            v19 = at<s16>(v3, 250);
            v28 = at<s16>(v3, 254) ^ 0x80000000;
            v20 = v19 ^ 0x80000000;
            v21 = at<s16>(v3, 252);
            v31 = v18 ^ 0x80000000;
            v22 = at<f32>(v3, 32);
            v23 = P(mem<u32>(reinterpret_cast<u8*>(v3) + 160));
            v30 = (u32)(v20);
            v29 = (u32)(v21 ^ 0x80000000);
            make_eparts( result, (f32)((f32)((f64)(s32)(((u32)(s64)(v31)) ^ 0x80000000)) * (f32)v22), (f32)((f32)((f64)(s32)(((u32)(s64)(v30)) ^ 0x80000000)) * (f32)v22), (f32)((f32)((f64)(s32)(((u32)(s64)(v29)) ^ 0x80000000)) * (f32)v22), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v28)) ^ 0x80000000)) / 100.0f) * (f32)v22), P(v23), nullptr, nullptr, P(t));
          }
          else
          {
            unit_matrix(P(v3 + 64));
            v15 = at<s16>(v3, 252);
            v16 = at<s16>(v3, 250) ^ 0x80000000;
            v31 = at<s16>(v3, 248) ^ 0x80000000;
            v30 = (u32)(v16);
            v29 = (u32)(v15 ^ 0x80000000);
            trans_matrix( (f32)((f64)(s32)(((u32)(s64)(v31)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v30)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v29)) ^ 0x80000000)), P(v3 + 64));
            scale_matrix(at<f32>(v3, 32), at<f32>(v3, 32), at<f32>(v3, 32), P(v3 + 64));
            mul_matrix(P(mem<u32>(reinterpret_cast<u8*>(v3) + 160)), P(v3 + 64), P(v3 + 64));
            unit_vector3d(P(v27));
            rot_trans_vect(P(v27), P((u8*)&v24), P(v3 + 64));
            v17 = at<s16>(v3, 254);
            v28 = v17 ^ 0x80000000;
            make_eparts( at<u16>(v3, 246), v24, v25, v26, (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v28)) ^ 0x80000000)) / 100.0f) * at<f32>(v3, 32)), nullptr, nullptr, nullptr, P(t));
          }
        }
        else
        {
          v6 = at<s16>(v3, 256);
          v7 = 4 * at<u32>(v3, 328);
          mem<u32>(&v3[v7 + 308]) = v6;
          v9 = at<s16>(v3, 248);
          v10 = at<s16>(v3, 250);
          v31 = at<s16>(v3, 254) ^ 0x80000000;
          v11 = at<s16>(v3, 252) ^ 0x80000000;
          v12 = at<u32>(v3, 328);
          v28 = v9 ^ 0x80000000;
          v13 = at<f32>(v3, 32);
          v29 = v10 ^ 0x80000000;
          v14 = at<f32>(v3, 20);
          v30 = (u32)(v11);
          make_eparts( at<u16>(v3, 246), (f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v28)) ^ 0x80000000)), (f32)v13, (f32)v14), (f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v29)) ^ 0x80000000)), (f32)v13, at<f32>(v3, 24)), (f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v30)) ^ 0x80000000)), (f32)v13, at<f32>(v3, 28)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v31)) ^ 0x80000000)) / 100.0f) * (f32)v13), nullptr, nullptr, P(&v3[4 * v12 + 308]), P(t));
          result = at<u32>(v3, 328);
          at<u32>(v3, 328) = P(result + 1);
        }
        at<u16>(v3, 246) = -1;
      }
      if ( !at<u16>(v3, 240) )
        return;
    }
    v5 = P(mem<u32>(reinterpret_cast<u8*>(v3) + 172));
    if ( v5 )
      mem<u32>(v5) = 1;
    return kill_task(P(t));
  }
  return;
}

// 801C1770 __sinit_ef056_cpp
s32 _sinit_ef056_cpp() {
    s32 v0 = 0;
    s32 v1 = 0;
    s32 result = 0;
    s32 v3 = 0;

  { u64 id_ = name2id("WJNA_02E"); v0 = (u32)(id_ >> 32); v1 = (u32)id_; }
  mem<s32>(gc<u8>(0x803BFBAC)) = P(v1);
  mem<s32>(gc<u8>(0x803BFBA8)) = P(v0);
  { u64 id_ = name2id("WJNA_02E"); result = (u32)(id_ >> 32); v3 = (u32)id_; }
  mem<s32>(gc<u8>(0x803BFBDC)) = P(v3);
  mem<s32>(gc<u8>(0x803BFBD8)) = P(result);
  return result;
}

// 801C17C8 eparts157_move__FP7task_st
void eparts157_move(task_st* t) {
  { mdl_type00_move(P(t), P((gc<u8>(0x803BFEF0)))); return; }
}

// 801C17F0 effect057_move__FP7task_st
void effect057_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803BFD20))), P(&t->at<u8>(260)));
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

// 801C1930 eparts1537_move__FP7task_st
void eparts1537_move(task_st* t) {
    u32 a1 = reinterpret_cast<u32>(t);
  switch ( mem<u16>(a1 + 40) )
  {
    case 0x827:
    case 0x828:
    case 0x82B:
    case 0x82C:
    case 0x82F:
    case 0x830:
    case 0x833:
    case 0x834:
      { mdl_type01_move(P(a1), P((gc<u8>(0x803C0AD8)))); return; }
    case 0x829:
    case 0x82D:
    case 0x831:
    case 0x835:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 0.8f;
        mem<u32>(a1 + 480) = 255;
        mem<u32>(a1 + 476) = -91473921;
        mem<u32>(a1 + 472) = -91473921;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      { mdl_type04_move(P(a1), P((gc<u8>(0x803C0AD8)))); return; }
    case 0x82A:
    case 0x82E:
    case 0x832:
    case 0x836:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 0.8f;
        mem<u32>(a1 + 480) = 255;
        mem<u32>(a1 + 476) = 255;
        mem<u32>(a1 + 472) = -91473921;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      { mdl_type04_move(P(a1), P((gc<u8>(0x803C0AD8)))); return; }
    case 0x837:
    case 0x83A:
    case 0x83D:
    case 0x840:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 0.8f;
        mem<u32>(a1 + 480) = -1281;
        mem<u32>(a1 + 476) = -10197761;
        mem<u32>(a1 + 472) = -10197761;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      goto LABEL_17;
    case 0x838:
    case 0x83B:
    case 0x83E:
    case 0x841:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 0.8f;
        mem<u32>(a1 + 480) = -1281;
        mem<u32>(a1 + 476) = -1761632001;
        mem<u32>(a1 + 472) = -1761632001;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 22;
      }
      goto LABEL_17;
    case 0x839:
    case 0x83C:
    case 0x83F:
    case 0x842:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 0.5f;
        mem<u32>(a1 + 480) = 255;
        mem<u32>(a1 + 476) = -1778319361;
        mem<u32>(a1 + 472) = -1778319361;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
LABEL_17:
      a1 = P((u32)sp3d_type01_move(P(a1), P((gc<u8>(0x803C0AD8)))));
      break;
    default:
      return;
  }
  return;
}

// 801C1AF0 effect058_move__FP7task_st
void effect058_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803BFF68))), P(&t->at<u8>(260)));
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

// 801C1C30 eparts166_move__FP7task_st
void eparts166_move(task_st* t) {
    s32 v1 = 0;

  t->at<u16>(42) |= 1u;
  v1 = t->at<s16>(40);
  if ( v1 >= 725 )
  {
    if ( v1 == 1304 )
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
    }
    else
    {
      if ( v1 < 1304 )
      {
        if ( v1 < 1301 )
          return;
        { mdl_type01_move(P(t), P((gc<u8>(0x803C13C8)))); return; }
      }
      if ( v1 >= 1306 )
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
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x803C13C8)))); return; }
  }
  if ( v1 == 721 )
    { mdl_type01_move(P(t), P((gc<u8>(0x803C13C8)))); return; }
  if ( v1 >= 721 )
  {
    if ( v1 < 723 && !t->at<u8>(24) )
      t->at<f32>(76) = 0.05f;
    { mdl_type01_move(P(t), P((gc<u8>(0x803C13C8)))); return; }
  }
  if ( v1 == 716 )
    { mdl_type01_move(P(t), P((gc<u8>(0x803C13C8)))); return; }
  if ( v1 >= 716 )
    { mdl_type00_move(P(t), P((gc<u8>(0x803C13C8)))); return; }
  return;
}

// 801C1D7C effect059_move__FP7task_st
void effect059_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803C0D78))), P(&t->at<u8>(260)));
      if ( (t->at<u16>(42) & 0x40) == 0 )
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

// 801C1EE4 eparts175_move__FP7task_st
void eparts175_move(task_st* t) {
    s32 v1 = 0;

  t->at<u16>(42) |= 1u;
  v1 = t->at<s16>(40);
  if ( v1 == 730 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 0.8f;
      t->at<u32>(480) = 255;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = -6933761;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x803C1790)))); return; }
  }
  if ( v1 >= 730 )
  {
    if ( v1 != 798 )
      return;
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 0.9f;
      t->at<u32>(480) = 2017263615;
      t->at<u32>(476) = 2017263615;
      t->at<u32>(472) = 2017263615;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x803C1790)))); return; }
  }
  if ( v1 == 725 )
    { mdl_type00_move(P(t), P((gc<u8>(0x803C1790)))); return; }
  if ( v1 >= 725 )
  {
    if ( v1 < 728 )
      { mdl_type01_move(P(t), P((gc<u8>(0x803C1790)))); return; }
    { mdl_type00_move(P(t), P((gc<u8>(0x803C1790)))); return; }
  }
  return;
}

// 801C1FEC effect060_move__FP7task_st
void effect060_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803C14E0))), P(&t->at<u8>(260)));
      unit_matrix(P(&t->at<u8>(136)));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(136)));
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

// 801C2148 eparts181_move__FP7task_st
void eparts181_move(task_st* t) {
  { mdl_type01_move(P(t), P((gc<u8>(0x803C1BA0)))); return; }
}

// 801C2170 effect061_move__FP7task_st
void effect061_move(task_st* t) {
    alignas(8) u8 frame_[168] = {};  // original stack layout
    f32 (&v12)[3] = *reinterpret_cast<f32 (*)[3]>(frame_ + 8);
    VECTOR3D (&v13)[12] = *reinterpret_cast<VECTOR3D (*)[12]>(frame_ + 20);
    f64& v14 = *reinterpret_cast<f64*>(frame_ + 32);
    s64& v15 = *reinterpret_cast<s64*>(frame_ + 40);
    s64& v16 = *reinterpret_cast<s64*>(frame_ + 48);
    f64& v17 = *reinterpret_cast<f64*>(frame_ + 56);
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    u32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    f64 v10 = 0;
    u8* v11 = nullptr;

  v3 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803C1820))), P(&t->at<u8>(260)));
      if ( (t->at<u16>(42) & 0x40) == 0 && v3 )
        t->at<f32>(56) = t->at<f32>(56) * mem<f32>(gc<u8>(0x8037C4D4) + 4 * (7 * (s16)get_efc_setpos_no(mem<u16>(v3 + 184)) + 6));
      unit_matrix(P(&t->at<u8>(136)));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(136)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( t->at<u16>(282) )
        {
          v7 = t->at<s16>(272);
          v8 = t->at<s16>(274);
          v14 = t->at<s16>(278) ^ 0x80000000;
          v9 = t->at<s16>(276);
          v17 = v7 ^ 0x80000000;
          v10 = t->at<f32>(56);
          v11 = P(t->at<u32>(200));
          v16 = v8 ^ 0x80000000;
          v15 = (u32)(v9 ^ 0x80000000);
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v16)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v15)) ^ 0x80000000)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v14)) ^ 0x80000000)) / 100.0f) * (f32)v10), P(&t->at<u8>(136)), nullptr, P(v11), P(t));
        }
        else
        {
          unit_matrix(P(&t->at<u8>(88)));
          v4 = t->at<s16>(276);
          v5 = t->at<s16>(274) ^ 0x80000000;
          v14 = t->at<s16>(272) ^ 0x80000000;
          v15 = (u32)(v5);
          v16 = (u32)(v4 ^ 0x80000000);
          trans_matrix( (f32)((f64)(s32)(((u32)(s64)(v14)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v15)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v16)) ^ 0x80000000)), P(&t->at<u8>(88)));
          scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
          mul_matrix(P(&t->at<u8>(136)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
          unit_vector3d(P(v13));
          rot_trans_vect(P(v13), P((u8*)v12), P(&t->at<u8>(88)));
          v6 = t->at<s16>(278);
          v17 = v6 ^ 0x80000000;
          make_eparts( t->at<u16>(270), v12[0], v12[1], v12[2], (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), nullptr, nullptr, P(t->at<u32>(200)), P(t));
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

// 801C240C eparts187_move__FP7task_st
void eparts187_move(task_st* t) {
  { mdl_type01_move(P(t), P((gc<u8>(0x803C1E78)))); return; }
}

// 801C2434 effect062_move__FP7task_st
void effect062_move(task_st* t) {
    alignas(8) u8 frame_[168] = {};  // original stack layout
    f32 (&v13)[3] = *reinterpret_cast<f32 (*)[3]>(frame_ + 8);
    VECTOR3D (&v14)[12] = *reinterpret_cast<VECTOR3D (*)[12]>(frame_ + 20);
    f64& v15 = *reinterpret_cast<f64*>(frame_ + 32);
    s64& v16 = *reinterpret_cast<s64*>(frame_ + 40);
    s64& v17 = *reinterpret_cast<s64*>(frame_ + 48);
    f64& v18 = *reinterpret_cast<f64*>(frame_ + 56);
    s32 result = 0;
    s32 v3 = 0;
    u32* v4 = nullptr;
    s32 v5 = 0;
    u32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    f64 v11 = 0;
    u8* v12 = nullptr;

  v3 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803C1C18))), P(&t->at<u8>(260)));
      if ( (t->at<u16>(42) & 0x40) == 0 && v3 )
        t->at<f32>(56) = t->at<f32>(56) * mem<f32>(gc<u8>(0x8037C4D4) + 4 * (7 * (s16)get_efc_setpos_no(mem<u16>(v3 + 184)) + 6));
      unit_matrix(P(&t->at<u8>(136)));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(136)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( t->at<u16>(282) )
        {
          v8 = t->at<s16>(272);
          v9 = t->at<s16>(274);
          v15 = t->at<s16>(278) ^ 0x80000000;
          v10 = t->at<s16>(276);
          v18 = v8 ^ 0x80000000;
          v11 = t->at<f32>(56);
          v12 = P(t->at<u32>(200));
          v17 = v9 ^ 0x80000000;
          v16 = (u32)(v10 ^ 0x80000000);
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v18)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v16)) ^ 0x80000000)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v15)) ^ 0x80000000)) / 100.0f) * (f32)v11), P(&t->at<u8>(136)), nullptr, P(v12), P(t));
        }
        else
        {
          unit_matrix(P(&t->at<u8>(88)));
          v5 = t->at<s16>(276);
          v6 = t->at<s16>(274) ^ 0x80000000;
          v15 = t->at<s16>(272) ^ 0x80000000;
          v16 = (u32)(v6);
          v17 = (u32)(v5 ^ 0x80000000);
          trans_matrix( (f32)((f64)(s32)(((u32)(s64)(v15)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v16)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000)), P(&t->at<u8>(88)));
          scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
          mul_matrix(P(&t->at<u8>(136)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
          unit_vector3d(P(v14));
          rot_trans_vect(P(v14), P((u8*)v13), P(&t->at<u8>(88)));
          v7 = t->at<s16>(278);
          v18 = v7 ^ 0x80000000;
          make_eparts( t->at<u16>(270), v13[0], v13[1], v13[2], (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v18)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), nullptr, nullptr, P(t->at<u32>(200)), P(t));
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

// 801C26E4 eparts200_move__FP7task_st
void eparts200_move(task_st* t) {
    f64 v1 = 0;
    s32 v2 = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;

  if ( !t->at<u8>(25) )
  {
    v1 = 1.1f;
    t->at<u16>(206) = P(t->at<u32>(200));
    t->at<f32>(60) = v1;
    t->at<u16>(42) |= 2u;
    ++t->at<u8>(25);
  }
  v2 = t->at<s16>(40);
  if ( v2 == 755 )
  {
    if ( !t->at<u8>(24) )
    {
      v7 = 0.0f;
      v8 = -60.0f;
      t->at<f32>(488) = 0.0f;
      t->at<f32>(484) = v7;
      t->at<f32>(480) = v8;
      t->at<f32>(476) = v7;
      t->at<f32>(472) = v7;
      t->at<f32>(468) = v7;
      t->at<u32>(80) = 1;
    }
    { mdl_type05_move(P(t), P((gc<u8>(0x803C25B8)))); return; }
  }
  if ( v2 < 755 )
  {
    if ( v2 == 752 )
    {
      if ( !t->at<u8>(24) )
      {
        v3 = 0.0f;
        v4 = -5.0f;
        t->at<f32>(488) = 0.0f;
        t->at<f32>(484) = v3;
        t->at<f32>(480) = v4;
        t->at<f32>(476) = v3;
        t->at<f32>(472) = v3;
        t->at<f32>(468) = v3;
        t->at<u32>(80) = 1;
      }
    }
    else
    {
      if ( v2 < 752 )
      {
        if ( v2 < 750 )
          return;
        { mdl_type00_move(P(t), P((gc<u8>(0x803C25B8)))); return; }
      }
      if ( v2 < 754 )
        { mdl_type00_move(P(t), P((gc<u8>(0x803C25B8)))); return; }
      if ( !t->at<u8>(24) )
      {
        v5 = 0.0f;
        v6 = -30.0f;
        t->at<f32>(488) = 0.0f;
        t->at<f32>(484) = v5;
        t->at<f32>(480) = v6;
        t->at<f32>(476) = v5;
        t->at<f32>(472) = v5;
        t->at<f32>(468) = v5;
        t->at<u32>(80) = 1;
      }
    }
    { mdl_type05_move(P(t), P((gc<u8>(0x803C25B8)))); return; }
  }
  if ( v2 == 1317 )
  {
    if ( !t->at<u8>(24) )
    {
      v9 = 0.0f;
      t->at<f32>(488) = 0.0f;
      t->at<f32>(484) = v9;
      t->at<f32>(480) = v9;
      t->at<f32>(476) = v9;
      t->at<f32>(472) = v9;
      t->at<f32>(468) = v9;
    }
    { sp3d_type03_move(P(t), P((gc<u8>(0x803C25B8)))); return; }
  }
  else if ( v2 == 1316 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 1.0f;
      t->at<u32>(480) = P(mem<s32>(gc<u8>(0x803C2658) + 4 * (t->at<s16>(206))));
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { mdl_type04_move(P(t), P((gc<u8>(0x803C25B8)))); return; }
  }
  return;
}

// 801C28E4 effect064_move__FP7task_st
void effect064_move(task_st* t) {
    alignas(8) u8 frame_[200] = {};  // original stack layout
    VECTOR3D (&v18)[16] = *reinterpret_cast<VECTOR3D (*)[16]>(frame_ + 8);
    f64& v19 = *reinterpret_cast<f64*>(frame_ + 24);
    f64& v20 = *reinterpret_cast<f64*>(frame_ + 32);
    s64& v21 = *reinterpret_cast<s64*>(frame_ + 40);
    f64& v22 = *reinterpret_cast<f64*>(frame_ + 48);
    s32 result = 0;
    s32 v3 = 0;
    s8 v4 = 0;
    s32 v5 = 0;
    u64 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    u64 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    f64 v15 = 0;
    u8* v16 = nullptr;
    u8* v17 = nullptr;

  v3 = t->at<u32>(200);
  result = (s32)(gc<u8>(0x803C0000));
  if ( !g_pauseCount )
  {
    v4 = t->at<u8>(24);
    if ( v4 == 10 )
    {
      if ( (mem<s32>(gc<u8>(0x804A2064) + 4 * (0)) & 1) != 0 )
      {
        v11 = t->at<u32>(32);
        t->at<u32>(32) = P(v11 - 1);
        if ( !v11 )
        {
          game_rand();
          t->at<u32>(32) = 2;
          unit_matrix(P(&t->at<u8>(88)));
          mul_matrix(P(mem<u32>(v3 + 12)), P((u8*)(mem<u32>(v3 + 48) + 5304)), P(&t->at<u8>(88)));
          rot_trans_vect(P((gc<u8>(0x803C2678))), P(&t->at<u8>(216)), P(&t->at<u8>(88)));
          make_eparts( 564, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), 0.75f, nullptr, nullptr, nullptr, P(t));
          make_eparts( 565, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), 0.75f, nullptr, nullptr, nullptr, P(t));
        }
      }
    }
    else if ( v4 < 10 && !v4 )
    {
      t->at<u8>(24) = 1;
      if ( (t->at<u16>(42) & 0x40) == 0 )
      {
        v10 = t->at<s16>(40);
        if ( v10 == 489 )
        {
          set_seq3(P((gc<u8>(0x803C20D8))), P(&t->at<u8>(260)));
          t->at<u16>(496) = 1;
          goto LABEL_27;
        }
        if ( v10 >= 489 )
        {
          if ( v10 < 491 )
          {
            set_seq3(P((gc<u8>(0x803C2188))), P(&t->at<u8>(260)));
            t->at<u16>(496) = 1;
            t->at<u32>(32) = 1;
            t->at<u8>(24) = 10;
            goto LABEL_27;
          }
        }
        else
        {
          if ( v10 == 487 )
          {
            set_seq3(P((gc<u8>(0x803C1EC8))), P(&t->at<u8>(260)));
            t->at<u16>(496) = 1;
            goto LABEL_27;
          }
          if ( v10 >= 487 )
          {
            set_seq3(P((gc<u8>(0x803C2028))), P(&t->at<u8>(260)));
            t->at<u16>(496) = 1;
            goto LABEL_27;
          }
        }
        set_seq3(P((gc<u8>(0x803C1EC8))), P(&t->at<u8>(260)));
        t->at<u16>(496) = P(mem<u16>(v3 + 186));
        goto LABEL_27;
      }
      t->at<u16>(496) = 1;
      v5 = t->at<s16>(40);
      if ( v5 == 445 )
      {
        v6 = name2id("d00_2");
        get_demo_chr(v6, P(&t->at<u8>(136)), P(&t->at<u8>(492)), P(&t->at<u8>(196)));
        set_seq3(P((gc<u8>(0x803C1F78))), P(&t->at<u8>(260)));
        unit_matrix(P(&t->at<u8>(88)));
        v7 = t->at<s16>(206);
        v19 = (v7 << 16) ^ 0x80000000;
        v20 = (s32)(((f64)(s32)(((u32)(s64)(v19)) ^ 0x80000000)) / 360.0);
        rot_x_matrix((s16)(u16)(s64)(v20), P(&t->at<u8>(88)));
        mul_matrix(P(&t->at<u8>(136)), P(&t->at<u8>(88)), P(&t->at<u8>(136)));
        trans_matrix2(-952.0f, -462.0f, -236.0f, P(&t->at<u8>(136)));
      }
      else if ( v5 == 447 )
      {
        set_seq3(P((gc<u8>(0x803C1F78))), P(&t->at<u8>(260)));
        unit_matrix(P(&t->at<u8>(88)));
        v8 = t->at<s16>(204);
        v20 = (v8 << 16) ^ 0x80000000;
        v19 = (s32)(((f64)(s32)(((u32)(s64)(v20)) ^ 0x80000000)) / 360.0);
        rot_y_matrix((s16)(u16)(s64)(v19), P(&t->at<u8>(88)));
        mul_matrix(P(&t->at<u8>(136)), P(&t->at<u8>(88)), P(&t->at<u8>(136)));
        if ( g_gameMode2 == 82 )
        {
          unit_vector3d(P(v18));
          rot_trans_vect(P(v18), P(v18), P(&t->at<u8>(136)));
          Se_On(0, 17, 0);
        }
      }
      else
      {
        v9 = name2id("d00_2");
        get_demo_chr(v9, P(&t->at<u8>(136)), P(&t->at<u8>(492)), P(&t->at<u8>(196)));
        set_seq3(P((gc<u8>(0x803C1EC8))), P(&t->at<u8>(260)));
      }
      t->at<u32>(184) = P(&t->at<u8>(136));
    }
LABEL_27:
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( !t->at<u16>(282) )
        {
          v12 = t->at<s16>(272);
          v13 = t->at<s16>(274);
          v22 = t->at<s16>(278) ^ 0x80000000;
          v14 = t->at<s16>(276);
          v19 = v13 ^ 0x80000000;
          v15 = t->at<f32>(56);
          v16 = P(t->at<u32>(184));
          v20 = v12 ^ 0x80000000;
          v17 = P((void *)t->at<s16>(496));
          v21 = (u32)(v14 ^ 0x80000000);
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v20)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v19)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v21)) ^ 0x80000000)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v22)) ^ 0x80000000)) / 100.0f) * (f32)v15), P(v16), nullptr, P(v17), P(t));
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

// 801C2D24 eparts284_move__FP7task_st
void eparts284_move(task_st* t) {
  if ( !t->at<u8>(24) )
  {
    t->at<f32>(488) = 1.0f;
    t->at<u32>(484) = 20;
    t->at<u32>(480) = -1768528641;
    t->at<u32>(476) = 255;
    t->at<u32>(472) = 255;
    t->at<u32>(468) = 255;
  }
  { mdl_type04_move(P(t), P((gc<u8>(0x803C2D68)))); return; }
}

// 801C31E4 eparts281_move__FP7task_st
void eparts281_move(task_st* t) {
    s32 result = 0;
    s32 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    u32* v7 = nullptr;
    f64 v9 = 0;
    f64 v10 = 0;
    u32 v11 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    f64 v16 = 0;
    f64 v17 = 0;

  result = (s32)&g_frameCount;
  if ( g_pauseCount )
    goto LABEL_17;
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((gc<u8>(0x803C2D68))), t->at<u16>(40)));
      t->at<u16>(244) = P(game_rand() % 360);
      v4 = game_rand();
      v5 = 25.0f;
      v6 = -25.0f;
      v13 = (v4 % 40) ^ 0x80000000;
      t->at<u16>(250) = P((s32)(f32)(0.8f + (f32)((f32)((f64)(s32)(((u32)(s64)(v13)) ^ 0x80000000)) / 100.0f)));
      t->at<f32>(228) = v5;
      t->at<f32>(232) = v6;
      if ( (game_rand() & 1) != 0 )
      {
        v14 = t->at<s16>(250) ^ 0x80000000;
        t->at<u16>(250) = P((s32)(f32)((f32)((f64)(s32)(((u32)(s64)(v14)) ^ 0x80000000)) * -1.0f));
      }
      set_seq2(P(mem<u32>(gc<u8>(0x803C2D68) + 1 * (20 * t->at<s16>(496) + 8))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
      unit_matrix(P(&t->at<u8>(88)));
      unit_vector3d(P(&t->at<u8>(216)));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
      mul_matrix(P(&t->at<u8>(136)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
      rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(&t->at<u8>(88)));
    }
    goto LABEL_17;
  }
  t->at<f32>(228) = t->at<f32>(228) <= (f64)0.0f ? 0.0f : t->at<f32>(228) - 1.0f;
  t->at<f32>(232) = t->at<f32>(232) >= (f64)0.0f ? 0.0f : t->at<f32>(232) + 0.5f;
  do_seq2(P(&t->at<u8>(260)));
  if ( !t->at<u16>(266) )
  {
LABEL_17:
    if ( t->at<u8>(24) )
    {
      v9 = 100.0f;
      t->at<f32>(216) = t->at<f32>(216) + t->at<f32>(228);
      t->at<f32>(220) = t->at<f32>(220) + t->at<f32>(232);
      v15 = t->at<s16>(272) ^ 0x80000000;
      v10 = (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v15)) ^ 0x80000000)) / (f32)v9) * t->at<f32>(56));
      v11 = set_rgba(P(mem<u32>(gc<u8>(0x803C2D68) + 1 * (20 * t->at<s16>(496) + 4))), t->at<u16>(276));
      v17 = t->at<s16>(274) ^ 0x80000000;
      v16 = t->at<s16>(244) ^ 0x80000000;
      disp_sprite3d2( t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), 0, (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(t->at<s16>(250))) * (f32)((f32)((f64)(s32)(((u32)(s64)(v16)) ^ 0x80000000)) + (f32)((f32)((f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000)) / 10.0f)))) / 360.0), mem<u16>(gc<u8>(0x803C2D68) + 1 * (20 * t->at<s16>(496) + 2)), t->at<u16>(270), v10, v10, v11);
    }
    goto LABEL_19;
  }
  v7 = P(t->at<u32>(196));
  if ( v7 )
    mem<u32>(v7) = 1;
  kill_task(P(t));
LABEL_19:
  return;
}

// 801C3568 eparts280_move__FP7task_st
void eparts280_move(task_st* t) {
  if ( !t->at<u8>(24) )
  {
    t->at<f32>(488) = 1.0f;
    t->at<u32>(484) = 20;
    t->at<u32>(480) = -1;
    t->at<u32>(476) = 255;
    t->at<u32>(472) = 255;
    t->at<u32>(468) = 255;
  }
  { sp3d_type01_move(P(t), P((gc<u8>(0x803C2D68)))); return; }
}

// 801C35C4 eparts209_move__FP7task_st
void eparts209_move(task_st* t) {
    u32* v2 = nullptr;
    u32 v3 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  if ( g_pauseCount )
    goto LABEL_9;
  if ( mem<u8>(a1 + 24) != 1 )
  {
    if ( !mem<u8>(a1 + 24) )
    {
      mem<u16>(a1 + 496) = P(get_set_no(P((gc<u8>(0x803C2D68))), mem<u16>(a1 + 40)));
      set_seq2(P(mem<u32>(gc<u8>(0x803C2D68) + 1 * (20 * t->at<s16>(496) + 8))), P(&t->at<u8>(260)));
      set_seq2(P(mem<u32>(gc<u8>(0x803C2D68) + 1 * (20 * t->at<s16>(496) + 12))), P(&t->at<u8>(284)));
      ++t->at<u8>(24);
    }
    goto LABEL_9;
  }
  do_seq2(P(a1 + 260));
  do_seq2(P(&t->at<u8>(284)));
  if ( !t->at<u16>(266) )
  {
LABEL_9:
    if ( t->at<u8>(24) )
    {
      unit_matrix(P(&t->at<u8>(88)));
      v5 = t->at<s16>(272) ^ 0x80000000;
      scale_matrix( (f32)((f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)) / 100.0f), (f32)((f32)((f64)(s32)(t->at<s16>(274))) / 100.0f), (f32)((f32)((f64)(s32)(t->at<s16>(276))) / 100.0f), P(&t->at<u8>(88)));
      v6 = t->at<s16>(296) ^ 0x80000000;
      rot_x_matrix( (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) / 10.0f)) / 360.0), P(&t->at<u8>(88)));
      v7 = t->at<s16>(298) ^ 0x80000000;
      rot_y_matrix( (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000)) / 10.0f)) / 360.0), P(&t->at<u8>(88)));
      v8 = t->at<s16>(300) ^ 0x80000000;
      rot_z_matrix( (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)) / 10.0f)) / 360.0), P(&t->at<u8>(88)));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
      scale_matrix( (f32)(2.0f * t->at<f32>(56)), (f32)(2.0f * t->at<f32>(56)), (f32)(2.0f * t->at<f32>(56)), P(&t->at<u8>(88)));
      mul_matrix(P(&t->at<u8>(136)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
      v3 = set_rgba(P(mem<u32>(gc<u8>(0x803C2D68) + 1 * (20 * t->at<s16>(496) + 4))), t->at<u16>(278));
      { disp_mdl2_custom( P(&t->at<u8>(88)), mem<u16>(gc<u8>(0x803C2D68) + 1 * (20 * t->at<s16>(496) + 2)), 0, v3, 3, 0.0f, 0.0f, 0); return; }
    }
    return;
  }
  v2 = P(t->at<u32>(196));
  if ( v2 )
    mem<u32>(v2) = 0;
  return kill_task(P(t));
}

// 801C38A4 eparts207_move__FP7task_st
void eparts207_move(task_st* t) {
    u32* v2 = nullptr;
    u32 v3 = 0;
    f64 v5 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  if ( g_pauseCount )
    goto LABEL_9;
  if ( mem<u8>(a1 + 24) != 1 )
  {
    if ( !mem<u8>(a1 + 24) )
    {
      mem<u16>(a1 + 496) = P(get_set_no(P((gc<u8>(0x803C2D68))), mem<u16>(a1 + 40)));
      set_seq2(P(mem<u32>(gc<u8>(0x803C2D68) + 1 * (20 * t->at<s16>(496) + 8))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    goto LABEL_9;
  }
  do_seq2(P(a1 + 260));
  if ( !t->at<u16>(266) )
  {
LABEL_9:
    if ( t->at<u8>(24) )
    {
      unit_matrix(P(&t->at<u8>(88)));
      v5 = t->at<s16>(272) ^ 0x80000000;
      scale_matrix( (f32)((f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)) / 100.0f), (f32)((f32)((f64)(s32)(t->at<s16>(274))) / 100.0f), (f32)((f32)((f64)(s32)(t->at<s16>(276))) / 100.0f), P(&t->at<u8>(88)));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
      scale_matrix( (f32)(2.0f * t->at<f32>(56)), (f32)(2.0f * t->at<f32>(56)), (f32)(2.0f * t->at<f32>(56)), P(&t->at<u8>(88)));
      mul_matrix(P(&t->at<u8>(136)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
      v3 = set_rgba(P(mem<u32>(gc<u8>(0x803C2D68) + 1 * (20 * t->at<s16>(496) + 4))), t->at<u16>(278));
      { disp_mdl2_custom( P(&t->at<u8>(88)), mem<u16>(gc<u8>(0x803C2D68) + 1 * (20 * t->at<s16>(496) + 2)), 0, v3, 3, 0.0f, 0.0f, 0); return; }
    }
    return;
  }
  v2 = P(t->at<u32>(196));
  if ( v2 )
    mem<u32>(v2) = 0;
  return kill_task(P(t));
}

// 801C3A80 effect065_move__FP7task_st
void effect065_move(task_st* t) {
    s32 result = 0;
    u32* v3 = nullptr;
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

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      if ( t->at<u16>(40) == 65 )
        set_seq3(P((gc<u8>(0x803C2688))), P(&t->at<u8>(260)));
      else
        set_seq3(P((gc<u8>(0x803C2888))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( result == 832 )
        {
          set_vector3d(P(&t->at<u8>(216)), 0.0f, 0.0f, 0.0f);
          rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(t->at<u32>(184)));
          v10 = t->at<s16>(278) ^ 0x80000000;
          v4 = t->at<s16>(272) ^ 0x80000000;
          v8 = t->at<s16>(274) ^ 0x80000000;
          make_eparts( t->at<u16>(270), (f32)(t->at<f32>(216) + (f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)), t->at<f32>(56), t->at<f32>(44))), (f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)), t->at<f32>(56), t->at<f32>(48)), (f32)(t->at<f32>(224) + (f32)ppc_fmadds((f32)((f64)(s32)(t->at<s16>(276))), t->at<f32>(56), t->at<f32>(52))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P(t->at<u32>(200)), P(t));
        }
        else if ( result == 834 )
        {
          v5 = t->at<s16>(278) ^ 0x80000000;
          v9 = t->at<s16>(274) ^ 0x80000000;
          v11 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( 834, (f32)((f32)((f64)(s32)(((u32)(s64)(v11)) ^ 0x80000000)) * t->at<f32>(56)), (f32)((f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)) * t->at<f32>(56)), (f32)((f32)((f64)(s32)(t->at<s16>(276))) * t->at<f32>(56)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P(t->at<u32>(200)), P(t));
        }
        else if ( t->at<u16>(282) )
        {
          unit_matrix(P(&t->at<u8>(88)));
          if ( t->at<u16>(40) == 65 )
            rot_x_matrix(-8089, P(&t->at<u8>(88)));
          v13 = t->at<s16>(272) ^ 0x80000000;
          trans_matrix( (f32)((f64)(s32)(((u32)(s64)(v13)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(274))), (f32)((f64)(s32)(t->at<s16>(276))), P(&t->at<u8>(88)));
          mul_matrix(P(&t->at<u8>(136)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
          v7 = t->at<s16>(278) ^ 0x80000000;
          make_eparts( t->at<u16>(270), 0.0f, 0.0f, 0.0f, (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(88)), nullptr, P(t->at<u32>(200)), P(t));
        }
        else
        {
          unit_matrix(P(&t->at<u8>(88)));
          if ( t->at<u16>(40) == 65 )
            rot_x_matrix(-8089, P(&t->at<u8>(88)));
          v12 = t->at<s16>(272) ^ 0x80000000;
          trans_matrix( (f32)((f64)(s32)(((u32)(s64)(v12)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(274))), (f32)((f64)(s32)(t->at<s16>(276))), P(&t->at<u8>(88)));
          scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
          mul_matrix(P(&t->at<u8>(136)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
          unit_vector3d(P(&t->at<u8>(216)));
          rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(&t->at<u8>(88)));
          v6 = t->at<s16>(278) ^ 0x80000000;
          make_eparts( t->at<u16>(270), t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), nullptr, nullptr, P(t->at<u32>(200)), P(t));
        }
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

// 801C3EDC eparts212_move__FP7task_st
void eparts212_move(task_st* t) {
    s32 v1 = 0;

  v1 = t->at<s16>(40);
  if ( v1 >= 766 )
  {
    if ( v1 < 770 )
      { mdl_type02_move(P(t), P((gc<u8>(0x803C35A0)))); return; }
  }
  else if ( v1 >= 764 )
  {
    { mdl_type03_move(P(t), P((gc<u8>(0x803C35A0)))); return; }
  }
  else if ( v1 >= 762 )
  {
    { mdl_type01_move(P(t), P((gc<u8>(0x803C35A0)))); return; }
  }
  return;
}

// 801C3F50 effect066_move__FP7task_st
void effect066_move(task_st* t) {
    s32 result = 0;
    u32* v3 = nullptr;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803C2E20))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( t->at<u16>(282) )
        {
          v5 = t->at<s16>(278) ^ 0x80000000;
          v6 = t->at<s16>(274) ^ 0x80000000;
          v8 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P(t->at<u32>(200)), P(t));
        }
        else
        {
          unit_matrix(P(&t->at<u8>(88)));
          v4 = t->at<s16>(272) ^ 0x80000000;
          trans_matrix( (f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(274))), (f32)((f64)(s32)(t->at<s16>(276))), P(&t->at<u8>(88)));
          scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
          mul_matrix(P(t->at<u32>(184)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
          unit_vector3d(P(&t->at<u8>(216)));
          rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(&t->at<u8>(88)));
          v7 = t->at<s16>(278) ^ 0x80000000;
          make_eparts( t->at<u16>(270), t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), nullptr, nullptr, P(t->at<u32>(200)), P(t));
        }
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

// 801C4198 eparts220_move__FP7task_st
void eparts220_move(task_st* t) {
    u32* v1 = nullptr;
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;

  if ( ++t->at<u8>(25) == 60 )
  {
    v1 = P(t->at<u32>(184));
    v2 = mem<u32>(v1 + (1));
    t->at<u32>(136) = P(mem<u32>(v1));
    t->at<u32>(140) = P(v2);
    v3 = mem<u32>(v1 + (3));
    t->at<u32>(144) = P(mem<u32>(v1 + (2)));
    t->at<u32>(148) = P(v3);
    v4 = mem<u32>(v1 + (5));
    t->at<u32>(152) = P(mem<u32>(v1 + (4)));
    t->at<u32>(156) = P(v4);
    v5 = mem<u32>(v1 + (7));
    t->at<u32>(160) = P(mem<u32>(v1 + (6)));
    t->at<u32>(164) = P(v5);
    v6 = mem<u32>(v1 + (9));
    t->at<u32>(168) = P(mem<u32>(v1 + (8)));
    t->at<u32>(172) = P(v6);
    v7 = mem<u32>(v1 + (11));
    t->at<u32>(176) = P(mem<u32>(v1 + (10)));
    t->at<u32>(180) = P(v7);
    t->at<u16>(42) |= 2u;
  }
  v8 = t->at<s16>(40);
  if ( v8 == 1112 )
    { mdl_type00_move(P(t), P((gc<u8>(0x803C3BF0)))); return; }
  if ( v8 >= 1112 )
  {
    if ( v8 != 1727 )
    {
      if ( v8 >= 1727 )
      {
        if ( v8 >= 1729 )
          return;
        if ( !t->at<u8>(24) )
        {
          t->at<f32>(488) = 1.0f;
          t->at<u32>(480) = 0xFFFFFF;
          t->at<u32>(476) = 255;
          t->at<u32>(472) = 255;
          t->at<u32>(468) = 255;
          t->at<u32>(484) = 20;
        }
        { sp3d_type01_move(P(t), P((gc<u8>(0x803C3BF0)))); return; }
      }
      if ( v8 >= 1726 )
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
        { sp3d_type01_move(P(t), P((gc<u8>(0x803C3BF0)))); return; }
      }
      if ( v8 >= 1114 )
        return;
    }
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 1.0f;
      t->at<u32>(480) = -1;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x803C3BF0)))); return; }
  }
  if ( v8 < 1106 )
  {
    if ( v8 != 772 )
    {
      if ( v8 < 772 && v8 >= 770 )
      {
        if ( !t->at<u8>(24) )
        {
          v9 = 0.0f;
          v10 = -10.0f;
          t->at<f32>(488) = 0.0f;
          v11 = -20.0f;
          t->at<f32>(484) = v9;
          t->at<f32>(480) = v10;
          t->at<f32>(476) = v9;
          t->at<f32>(472) = v9;
          t->at<f32>(468) = v11;
          t->at<u32>(80) = 75;
        }
        { mdl_type05_move(P(t), P((gc<u8>(0x803C3BF0)))); return; }
      }
      return;
    }
    { mdl_type00_move(P(t), P((gc<u8>(0x803C3BF0)))); return; }
  }
  if ( v8 < 1111 )
  {
    if ( v8 >= 1109 && !t->at<u8>(24) )
      t->at<u16>(42) |= 1u;
    { mdl_type00_move(P(t), P((gc<u8>(0x803C3BF0)))); return; }
  }
  if ( !t->at<u8>(24) )
    t->at<u16>(42) |= 1u;
  { mdl_type01_move(P(t), P((gc<u8>(0x803C3BF0)))); return; }
}

// 801C4424 effect067_move__FP7task_st
void effect067_move(task_st* t) {
    s32 result = 0;
    f32* v3 = nullptr;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;

  v3 = P(t->at<u32>(200));
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803C3640))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( result == 2562 )
        {
          if ( t->at<u16>(282) )
          {
            v5 = -10.0f;
            t->at<f32>(216) = mem<f32>(v3);
            v6 = 0.0f;
            t->at<f32>(220) = mem<f32>(v3 + (1));
            t->at<f32>(224) = mem<f32>(v3 + (2));
            make_hahen( 0, P((gc<u8>(0x803C3D98))), t->at<f32>(216), v5, t->at<f32>(224), v6, 0x968C8CFF, P(t));
          }
          else
          {
            v7 = t->at<s16>(272) ^ 0x80000000;
            t->at<f32>(216) = (f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000);
            v8 = t->at<s16>(274) ^ 0x80000000;
            t->at<f32>(220) = (f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000);
            v10 = t->at<s16>(276) ^ 0x80000000;
            t->at<f32>(224) = (f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000);
            rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(t->at<u32>(184)));
            make_hahen( 0, P((gc<u8>(0x803C3D08))), t->at<f32>(216), -10.0f, t->at<f32>(224), 0.0f, 0x968C8CFF, P(t));
          }
        }
        else
        {
          v12 = t->at<s16>(278) ^ 0x80000000;
          v9 = t->at<s16>(274) ^ 0x80000000;
          v11 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v11)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v12)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P(t->at<u32>(200)), P(t));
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

// 801C4660 eparts235_move__FP7task_st
void eparts235_move(task_st* t) {
    s32 result = 0;
    s32 v4 = 0;
    u32 v5 = 0;
    s32 v6 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    u32 v13 = 0;
    f64 v14 = 0;
    f64 v16 = 0;
    f64 v17 = 0;
    f64 v18 = 0;
    s32 v19 = 0;
    u32* v20 = nullptr;
    f64 v21 = 0;
    u32 v22 = 0;
    f64 v24 = 0;
    f64 v25 = 0;
    f64 v26 = 0;
    f64 v27 = 0;
    f64 v28 = 0;
    f64 v29 = 0;
    f64 v30 = 0;
    f64 v31 = 0;

  result = (s32)&g_frameCount;
  if ( g_pauseCount )
  {
LABEL_17:
    if ( (s8)t->at<u8>(24) >= 2 )
    {
      v21 = t->at<f32>(56);
      v22 = set_rgba(mem<u32>((u32)((gc<u8>(0x803C4308))) + 4 * (5 * t->at<s16>(496) + 1)), t->at<u16>(278));
      v31 = t->at<s16>(276) ^ 0x80000000;
      v28 = t->at<s16>(272) ^ 0x80000000;
      disp_sprite3d2( t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 0, (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v31)) ^ 0x80000000)) / 10.0f)) / 360.0), mem<u16>((u32)((gc<u8>(0x803C4308))) + 2 * (10 * t->at<s16>(496) + 1)), t->at<u16>(270), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v28)) ^ 0x80000000)) / 100.0f) * (f32)v21), (f32)((f32)((f32)((f64)(s32)(t->at<s16>(274))) / 100.0f) * (f32)v21), v22);
    }
    goto LABEL_19;
  }
  v4 = (s8)t->at<u8>(24);
  if ( v4 == 1 )
  {
    result = t->at<u32>(32);
    t->at<u32>(32) = P(result - 1);
    if ( !result )
    {
      v13 = game_rand();
      t->at<u32>(32) = P(rol32((v13 << 28) - (v13 >> 31), 4) + (v13 >> 31) + 20);
      ++t->at<u8>(24);
    }
    goto LABEL_17;
  }
  if ( v4 < 1 )
  {
    if ( v4 >= 0 )
    {
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803C4308))), t->at<u16>(40)));
      v5 = game_rand();
      t->at<u16>(270) = P(rol32((v5 << 28) - (v5 >> 31), 4) + (v5 >> 31));
      t->at<u16>(276) = P(game_rand() % 3600);
      t->at<u16>(272) = P(rnd(10) + 100);
      t->at<u16>(274) = P(t->at<u16>(272));
      t->at<u16>(278) = 0;
      t->at<u16>(244) = P(mem<u32>(t->at<u32>(200)));
      t->at<u16>(244) += rnd(10);
      v24 = (game_rand() % 100 + 300) ^ 0x80000000;
      t->at<f32>(256) = (f64)(s32)(((u32)(s64)(v24)) ^ 0x80000000);
      v6 = game_rand();
      v8 = 360.0;
      v25 = (v6 % 100) ^ 0x80000000;
      t->at<f32>(252) = 10.0f + (f32)((f32)((f64)(s32)(((u32)(s64)(v25)) ^ 0x80000000)) / 10.0f);
      v26 = (t->at<s16>(244) << 16) ^ 0x80000000;
      v9 = get_cos((s32)(((f64)(s32)(((u32)(s64)(v26)) ^ 0x80000000)) / v8));
      v11 = 360.0;
      t->at<f32>(44) = ppc_fmadds(t->at<f32>(256), (f32)v9, t->at<f32>(44));
      v29 = (t->at<s16>(244) << 16) ^ 0x80000000;
      v12 = get_sin((s32)(((f64)(s32)(((u32)(s64)(v29)) ^ 0x80000000)) / v11));
      t->at<f32>(48) = ppc_fmadds(t->at<f32>(256), (f32)v12, t->at<f32>(48));
      t->at<u32>(32) = P(game_rand() % 12 + 30);
      ++t->at<u8>(24);
    }
    goto LABEL_17;
  }
  if ( v4 >= 3 )
    goto LABEL_17;
  v30 = (t->at<s16>(244) << 16) ^ 0x80000000;
  v14 = get_cos((s32)(((f64)(s32)(((u32)(s64)(v30)) ^ 0x80000000)) / 360.0));
  v16 = 360.0;
  t->at<f32>(228) = t->at<f32>(252) * (f32)v14;
  v27 = (t->at<s16>(244) << 16) ^ 0x80000000;
  v17 = get_sin((s32)(((f64)(s32)(((u32)(s64)(v27)) ^ 0x80000000)) / v16));
  v18 = 0.5f;
  t->at<f32>(232) = t->at<f32>(252) * (f32)v17;
  t->at<f32>(252) = t->at<f32>(252) + (f32)v18;
  t->at<f32>(44) = t->at<f32>(44) + t->at<f32>(228);
  t->at<f32>(48) = t->at<f32>(48) + t->at<f32>(232);
  v19 = t->at<u32>(32);
  if ( v19 <= 10 )
    t->at<u16>(278) = P(10 * (10 - v19));
  result = t->at<u32>(32);
  t->at<u32>(32) = P(result - 1);
  if ( result )
    goto LABEL_17;
  v20 = P(t->at<u32>(196));
  if ( v20 )
    mem<u32>(v20) = 1;
  kill_task(P(t));
LABEL_19:
  return;
}

// 801C4B18 eparts226_move__FP7task_st
void eparts226_move(task_st* t) {
    s32 v1 = 0;

  t->at<u16>(42) |= 1u;
  v1 = t->at<s16>(40);
  if ( v1 >= 782 )
  {
    if ( v1 == 784 )
    {
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 1.0f;
        t->at<u32>(484) = 20;
        t->at<u32>(480) = -1;
        t->at<u32>(476) = 255;
        t->at<u32>(472) = 255;
        t->at<u32>(468) = 255;
      }
      { sp3d_type01_move(P(t), P((gc<u8>(0x803C4308)))); return; }
    }
    else if ( v1 < 784 )
    {
      { mdl_type03_move(P(t), P((gc<u8>(0x803C4308)))); return; }
    }
  }
  else if ( v1 >= 779 )
  {
    { mdl_type00_move(P(t), P((gc<u8>(0x803C4308)))); return; }
  }
  else if ( v1 >= 776 )
  {
    { mdl_type01_move(P(t), P((gc<u8>(0x803C4308)))); return; }
  }
  return;
}

// 801C4BE0 effect068_move__FP7task_st
void effect068_move(task_st* t) {
    s32 result = 0;
    u8* v6 = nullptr;
    u32* v7 = nullptr;
    f64 v8 = 0;
    u8* v9 = nullptr;
    s32 v11 = 0;
    f64 v12 = 0;
    s32 v13 = 0;
    f64 v17 = 0;
    f64 v18 = 0;
    f64 v19 = 0;
    f64 v20 = 0;
    f64 v21 = 0;

  v6 = P(&t->at<u8>(24));
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !*v6 )
    {
      set_seq3(P((gc<u8>(0x803C3E28))), P(v6 + 236));
      unit_matrix(P(v6 + 112));
      trans_matrix(at<f32>(v6, 20), at<f32>(v6, 24), at<f32>(v6, 28), P(v6 + 112));
      ++*v6;
    }
    while ( !at<u16>(v6, 242) )
    {
      do_seq3(P(v6 + 236));
      result = at<s16>(v6, 246);
      if ( (result & 0x8000u) == 0 )
      {
        if ( result == 785 )
        {
          v8 = 1200.0f;
          v9 = P(v6);
          v11 = 0;
          v12 = 100.0f;
          v13 = 0;
          do
          {
            at<u32>(v9, 308) = P(v13);
            make_eparts( at<u16>(v6, 246), at<f32>(v6, 20), (f32)(at<f32>(v6, 24) - (f32)v8), at<f32>(v6, 28), (f32)((f32)((f32)((f64)(s32)(at<s16>(v6, 254))) / (f32)v12) * at<f32>(v6, 32)), nullptr, nullptr, P(v9 + 308), P(t));
            ++v11;
            v9 += 4;
            v13 += 30;
          }
          while ( v11 < 12 );
        }
        else if ( at<u16>(v6, 258) )
        {
          v18 = at<s16>(v6, 254) ^ 0x80000000;
          v21 = at<s16>(v6, 248) ^ 0x80000000;
          v19 = at<s16>(v6, 250) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v21)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v19)) ^ 0x80000000)), (f32)((f64)(s32)(at<s16>(v6, 252))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v18)) ^ 0x80000000)) / 100.0f) * at<f32>(v6, 32)), P(v6 + 112), nullptr, P(mem<u32>(reinterpret_cast<u8*>(v6) + 176)), P(t));
        }
        else
        {
          unit_matrix(P(v6 + 64));
          v17 = at<s16>(v6, 248) ^ 0x80000000;
          trans_matrix( (f32)((f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000)), (f32)((f64)(s32)(at<s16>(v6, 250))), (f32)((f64)(s32)(at<s16>(v6, 252))), P(v6 + 64));
          scale_matrix(at<f32>(v6, 32), at<f32>(v6, 32), at<f32>(v6, 32), P(v6 + 64));
          mul_matrix(P(v6 + 112), P(v6 + 64), P(v6 + 64));
          unit_vector3d(P(v6 + 192));
          rot_trans_vect(P(v6 + 192), P(v6 + 192), P(v6 + 64));
          v20 = at<s16>(v6, 254) ^ 0x80000000;
          make_eparts( at<u16>(v6, 246), at<f32>(v6, 192), at<f32>(v6, 196), at<f32>(v6, 200), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v20)) ^ 0x80000000)) / 100.0f) * at<f32>(v6, 32)), nullptr, nullptr, P(mem<u32>(reinterpret_cast<u8*>(v6) + 176)), P(t));
        }
        at<u16>(v6, 246) = -1;
      }
      if ( !at<u16>(v6, 240) )
        goto LABEL_18;
    }
    v7 = P(mem<u32>(reinterpret_cast<u8*>(v6) + 172));
    if ( v7 )
      mem<u32>(v7) = 1;
    kill_task(P(t));
  }
LABEL_18:
  return;
}

// 801C4F04 zan_move00__FP7task_st_0
void zan_move00_ef070(task_st* t) {
  mul_matrix( P(mem<u32>(t->at<u32>(200) + 12)), P((u8*)(mem<u32>(t->at<u32>(200) + 48) + 48 * mem<s16>(gc<u8>(0x803C43D0) + 2 * (20 * t->at<s16>(264) + 7)) + 792)), P(&t->at<u8>(88)));
  rot_trans_vect( P((u8*)(gc<u8>(0x803C43D0) + 2 * (20 * t->at<s16>(264) + 8))), P(&t->at<u8>(224)), P(&t->at<u8>(88)));
  return rot_trans_vect( P((u8*)(gc<u8>(0x803C43D0) + 2 * (20 * t->at<s16>(264) + 14))), P(&t->at<u8>(236)), P(&t->at<u8>(88)));
}

// 801C4FAC effect070_move__FP7task_st
void effect070_move(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s16 v6 = 0;
  v2 = t->at<u32>(200);
  if ( !g_pauseCount )
  {
    v3 = (s8)t->at<u8>(24);
    if ( v3 == 10 )
      return kill_task(P(t));
    if ( v3 < 10 && !t->at<u8>(24) )
    {
      t->at<u16>(264) = P(get_set_no2(P((gc<u8>(0x803C43D0))), 0x28u, mem<u16>(v2 + 186)));
      if ( t->at<s16>(264) == -1 )
        return kill_task(P(t));
      t->at<u16>(204) = P(mem<u32>(t->at<u32>(196)));
      { u64 id_ = name2id(P(mem<u32>(gc<u8>(0x803C43D0) + 2 * (20 * t->at<s16>(264) + 2)))); v4 = (u32)(id_ >> 32); v5 = (u32)id_; }
      t->at<u32>(220) = P(v5);
      t->at<u32>(216) = P(v4);
      t->at<u32>(248) = P(mem<u32>(gc<u8>(0x803C43D0) + 2 * (20 * t->at<s16>(264) + 4)));
      t->at<u16>(254) = P(mem<s16>(gc<u8>(0x803C43D0) + 2 * (20 * t->at<s16>(264) + 6)));
      t->at<u16>(256) = 0;
      t->at<u16>(252) = 0;
      t->at<u32>(260) = P(mem<u32>(v2 + 172));
      make_zanzou02(P(&t->at<u8>(216)), P(t));
      ++t->at<u8>(24);
    }
    v6 = t->at<u16>(204);
    t->at<u16>(204) = P(v6 - 1);
    if ( !v6 )
    {
      t->at<u16>(252) = 1;
      t->at<u8>(24) = 10;
    }
    { call_fn<s32>(mem<u32>(gc<u8>(0x805AB968) + 4 * (mem<s16>(gc<u8>(0x803C43D0) + 2 * (20 * t->at<s16>(264) + 1)))), t); return; }
  }
  return;
}

// 801C5130 eparts251_move__FP7task_st
void eparts251_move(task_st* t) {
    u8* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = P(a1 + 332);
  if ( !mem<u8>(a1 + 24) )
  {
    mem<u16>(a1 + 206) = P(mem<u32>(a1 + 196));
    mem<u32>(a1 + 196) = 0;
    mem<u16>(a1 + 496) = P(get_set_no(P((gc<u8>(0x803C49D0))), mem<u16>(a1 + 40)));
    a1 = P((gc<u8>(0x803C49D0) + 1 * (20 * t->at<s16>(496))));
    mem<u16>(v2) = mem<u16>(a1);
    at<u16>(v2, 2) = P(mem<u16>(a1 + 2));
    at<u32>(v2, 4) = P(mem<u32>(a1 + 4));
    at<u32>(v2, 8) = P(mem<u32>(a1 + 8));
    at<u32>(v2, 12) = P(mem<u32>(a1 + 12));
    at<u32>(v2, 16) = P(mem<u32>(a1 + 16));
    v3 = t->at<s16>(40);
    if ( v3 == 804 )
    {
      t->at<f32>(48) = -10.0f;
      a1 = P((u32)(gc<u8>(0x803C4A48) + 4 * (12 * t->at<s16>(206))));
      at<u32>(v2, 4) = P(mem<u32>(a1 + 16));
    }
    else if ( v3 >= 804 )
    {
      if ( v3 == 1401 )
      {
        a1 = P((u32)(gc<u8>(0x803C4A48) + 4 * (12 * t->at<s16>(206))));
        at<u32>(v2, 4) = P(mem<u32>(a1 + 24));
      }
      else if ( v3 == 836 )
      {
        a1 = P((u32)(gc<u8>(0x803C4A48) + 4 * (12 * t->at<s16>(206))));
        at<u32>(v2, 4) = P(mem<u32>(a1 + 20));
      }
    }
    else if ( v3 == 802 )
    {
      a1 = P((u32)(gc<u8>(0x803C4A48) + 4 * (12 * t->at<s16>(206))));
      at<u32>(v2, 4) = P(mem<u32>(a1 + 8));
    }
    else if ( v3 >= 802 )
    {
      a1 = P((u32)(gc<u8>(0x803C4A48) + 4 * (12 * t->at<s16>(206))));
      at<u32>(v2, 4) = P(mem<u32>(a1 + 12));
    }
    else if ( v3 >= 801 )
    {
      a1 = P((u32)(gc<u8>(0x803C4A48) + 4 * (12 * t->at<s16>(206))));
      at<u32>(v2, 4) = P(mem<u32>(a1 + 4));
    }
  }
  v4 = t->at<s16>(40);
  if ( v4 == 836 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 1.0f;
      t->at<u32>(480) = P(mem<s32>(gc<u8>(0x803C4A48) + 4 * (12 * t->at<s16>(206) + 5)));
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P(v2)); return; }
  }
  if ( v4 >= 836 )
  {
    if ( v4 != 1401 )
      return;
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 1.0f;
      t->at<u32>(480) = P(mem<s32>(gc<u8>(0x803C4A48) + 4 * (12 * t->at<s16>(206) + 6)));
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P(v2)); return; }
  }
  if ( v4 == 803 )
    { mdl_type02_move(P(t), P(v2)); return; }
  if ( v4 >= 803 )
  {
    if ( v4 < 805 )
    {
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 1.0f;
        t->at<u32>(480) = P(mem<s32>(gc<u8>(0x803C4A48) + 4 * (12 * t->at<s16>(206) + 4)));
        t->at<u32>(476) = 255;
        t->at<u32>(472) = 255;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 20;
      }
      { mdl_type04_move(P(t), P(v2)); return; }
    }
  }
  else if ( v4 >= 801 )
  {
    { mdl_type01_move(P(t), P(v2)); return; }
  }
  return;
}

// 801C5440 effect071_move__FP7task_st
void effect071_move(task_st* t) {
    s32 result = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s16* v10 = nullptr;
    f64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    s16* v14 = nullptr;
    s16* v16 = nullptr;
    f64 v17 = 0;
    s32 i = 0;
    f64 v24 = 0;
    f64 v25 = 0;
    f64 v26 = 0;
    f64 v27 = 0;

  v8 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) )
      goto LABEL_16;
    v9 = t->at<s16>(40);
    switch ( v9 )
    {
      case 71:
        set_seq3(P((gc<u8>(0x803C45C0))), P(&t->at<u8>(260)));
        break;
      case 76:
        set_seq3(P((gc<u8>(0x803C4600))), P(&t->at<u8>(260)));
        break;
      case 528:
        set_seq3(P((gc<u8>(0x803C4650))), P(&t->at<u8>(260)));
        break;
      case 529:
        set_seq3(P((gc<u8>(0x803C4690))), P(&t->at<u8>(260)));
        break;
      case 530:
        set_seq3(P((gc<u8>(0x803C4740))), P(&t->at<u8>(260)));
        break;
    }
    t->at<u16>(206) = P(get_set_no2(P((gc<u8>(0x803C4A48))), 0x30u, mem<u16>(v8 + 186)));
    if ( t->at<s16>(206) != -1 )
    {
      ++t->at<u8>(24);
LABEL_16:
      while ( !t->at<u16>(266) )
      {
        do_seq3(P(&t->at<u8>(260)));
        result = t->at<s16>(270);
        if ( (result & 0x8000u) == 0 )
        {
          if ( result == 801 )
          {
            if ( t->at<u16>(40) == 71 )
            {
              v10 = P((s16*)(gc<u8>(0x803C4A48) + 4 * (12 * t->at<s16>(206))));
              v24 = mem<s16>(v10 + (20)) ^ 0x80000000;
              v11 = (f32)((f64)(s32)(((u32)(s64)(v24)) ^ 0x80000000));
              v12 = (f32)((f64)(s32)(mem<s16>(v10 + (21))));
              v13 = (f32)((f64)(s32)(mem<s16>(v10 + (22))));
            }
            else
            {
              v14 = P((s16*)(gc<u8>(0x803C4A48) + 4 * (12 * t->at<s16>(206))) + 3 * t->at<s16>(282));
              v25 = mem<s16>(v14 + (14)) ^ 0x80000000;
              v11 = (f32)((f64)(s32)(((u32)(s64)(v25)) ^ 0x80000000));
              v12 = (f32)((f64)(s32)(mem<s16>(v14 + (15))));
              v13 = (f32)((f64)(s32)(mem<s16>(v14 + (16))));
            }
            v16 = P((s16*)(gc<u8>(0x803C4560)));
            v17 = 100.0f;
            for ( i = 0; i < 5; ++i )
            {
              v27 = mem<s16>(v16 + (5)) ^ 0x80000000;
              v26 = mem<s16>(v16 + (2)) ^ 0x80000000;
              make_eparts( mem<s16>(v16 + (1)), (f32)((f32)v11 + (f32)((f64)(s32)(((u32)(s64)(v26)) ^ 0x80000000))), (f32)((f32)v12 + (f32)((f64)(s32)(mem<s16>(v16 + (3))))), (f32)((f32)v13 + (f32)((f64)(s32)(mem<s16>(v16 + (4))))), (f32)(t->at<f32>(56) * (f32)((f32)((f64)(s32)(((u32)(s64)(v27)) ^ 0x80000000)) / (f32)v17)), P(t->at<u32>(184)), P((s32*)t->at<s16>(206)), P(t->at<u32>(200)), P(t));
              v16 += 8;
            }
          }
          t->at<u16>(270) = -1;
        }
        if ( !t->at<u16>(264) )
          goto LABEL_26;
      }
    }
    kill_task(P(t));
  }
LABEL_26:
  return;
}

// 801C5770 eparts250_move__FP7task_st
void eparts250_move(task_st* t) {
  { mdl_type03_move(P(t), P((gc<u8>(0x803C4CB8)))); return; }
}

// 801C5798 effect072_move__FP7task_st
void effect072_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803C4B98))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      if ( t->at<s16>(270) >= 0 )
      {
        if ( !t->at<u16>(282) )
        {
          unit_matrix(P(&t->at<u8>(88)));
          rot_x_matrix(24940, P(&t->at<u8>(88)));
          rot_y_matrix(-15109, P(&t->at<u8>(88)));
          mul_matrix(P(t->at<u32>(184)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
          v4 = t->at<s16>(278) ^ 0x80000000;
          v3 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( t->at<u16>(270), (f32)((f64)(s32)(((u32)(s64)(v3)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(274))), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(88)), nullptr, P(t->at<u32>(200)), P(t));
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

// 801C590C eparts255_move__FP7task_st
void eparts255_move(task_st* t) {
    s32 v1 = 0;

  t->at<f32>(60) = 3.0f;
  t->at<u16>(42) |= 1u;
  v1 = t->at<s16>(40);
  if ( v1 == 810 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 1.0f;
      t->at<u32>(484) = 20;
      t->at<u32>(480) = -1;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = 255;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x803C5130)))); return; }
  }
  else
  {
    if ( v1 < 810 )
    {
      if ( v1 < 805 )
        return;
      { mdl_type01_move(P(t), P((gc<u8>(0x803C5130)))); return; }
    }
    if ( v1 < 830 && v1 >= 828 )
      { mdl_type01_move(P(t), P((gc<u8>(0x803C5130)))); return; }
  }
  return;
}

// 801C59BC effect073_move__FP7task_st
void effect073_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;

  result = (s32)(gc<u8>(0x803C4CD0));
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      v3 = t->at<s16>(40);
      if ( v3 == 73 )
      {
        set_seq3(P((gc<u8>(0x803C4CD0))), P(&t->at<u8>(260)));
      }
      else if ( v3 == 79 )
      {
        set_seq3(P((gc<u8>(0x803C4D50))), P(&t->at<u8>(260)));
      }
      else
      {
        set_seq3(P((gc<u8>(0x803C4DD0))), P(&t->at<u8>(260)));
      }
      if ( (t->at<u16>(42) & 0x40) == 0 )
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
        v6 = t->at<s16>(278) ^ 0x80000000;
        v4 = t->at<s16>(272) ^ 0x80000000;
        v5 = t->at<s16>(274) ^ 0x80000000;
        make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(136)), nullptr, P(t->at<u32>(200)), P(t));
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    return kill_task(P(t));
  }
  return;
}

// 801C5B50 eparts268_move__FP7task_st
void eparts268_move(task_st* t) {
    s32 result = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    u32* v9 = nullptr;
    f64 v10 = 0;
    u32 v11 = 0;
    s32 v12 = 0;
    f64 v13 = 0;
    u32 v14 = 0;
    f64 v15 = 0;
    u32 v16 = 0;
    f64 v17 = 0;
    u32 v18 = 0;
    f64 v20 = 0;
    f64 v21 = 0;
    s64 v22 = 0;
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
    s64 v36 = 0;
    f64 v37 = 0;
    f64 v38 = 0;
    f64 v39 = 0;
    f64 v40 = 0;
    f64 v41 = 0;
    f64 v42 = 0;
    f64 v43 = 0;
    s64 v44 = 0;
    f64 v45 = 0;
    f64 v46 = 0;
    f64 v47 = 0;
    f64 v48 = 0;
    f64 v49 = 0;
    f64 v50 = 0;

  result = (s32)&g_frameCount;
  if ( g_pauseCount )
    goto LABEL_9;
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803C58A0))), t->at<u16>(40)));
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x803C58A0))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
      v4 = t->at<f32>(44);
      t->at<f32>(216) = t->at<f32>(44);
      t->at<f32>(228) = v4;
      t->at<u32>(344) = P((s32)v4);
      v5 = t->at<f32>(48);
      t->at<f32>(220) = t->at<f32>(48);
      t->at<f32>(232) = v5;
      t->at<u32>(348) = P((s32)v5);
      v6 = t->at<f32>(52);
      t->at<f32>(224) = t->at<f32>(52);
      t->at<f32>(236) = v6;
      t->at<u32>(352) = P((s32)v6);
      t->at<f32>(44) = ppc_fmadds(t->at<f32>(56), (f32)((f64)(s32)(rnd(1500))), t->at<f32>(44));
      t->at<f32>(48) = ppc_fnmsubs(t->at<f32>(56), (f32)((f64)(s32)((game_rand() % 700 + 300))), t->at<f32>(48));
      v20 = rnd(1000) ^ 0x80000000;
      t->at<f32>(52) = ppc_fmadds(t->at<f32>(56), (f32)((f64)(s32)(((u32)(s64)(v20)) ^ 0x80000000)), t->at<f32>(52));
      v22 = (u32)(rnd(1500) ^ 0x80000000);
      v24 = t->at<s16>(248) ^ 0x80000000;
      t->at<u16>(248) = P((s32)(f32)ppc_fmadds(t->at<f32>(56), (f32)((f64)(s32)(((u32)(s64)(v22)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v24)) ^ 0x80000000))));
      v7 = game_rand();
      v27 = t->at<s16>(246) ^ 0x80000000;
      v26 = (v7 % 700 + 300) ^ 0x80000000;
      t->at<u16>(246) = P((s32)(f32)ppc_fnmsubs(t->at<f32>(56), (f32)((f64)(s32)(((u32)(s64)(v26)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v27)) ^ 0x80000000))));
      v29 = rnd(1000) ^ 0x80000000;
      v30 = t->at<s16>(250) ^ 0x80000000;
      t->at<u16>(250) = P((s32)(f32)ppc_fmadds(t->at<f32>(56), (f32)((f64)(s32)(((u32)(s64)(v29)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v30)) ^ 0x80000000))));
      t->at<f32>(216) = ppc_fmadds(t->at<f32>(56), (f32)((f64)(s32)(rnd(1500))), t->at<f32>(216));
      t->at<f32>(220) = ppc_fnmsubs(t->at<f32>(56), (f32)((f64)(s32)((game_rand() % 700 + 300))), t->at<f32>(220));
      v35 = rnd(1000) ^ 0x80000000;
      t->at<f32>(224) = ppc_fmadds(t->at<f32>(56), (f32)((f64)(s32)(((u32)(s64)(v35)) ^ 0x80000000)), t->at<f32>(224));
      v36 = (u32)(rnd(1500) ^ 0x80000000);
      v38 = t->at<u32>(344) ^ 0x80000000;
      t->at<u32>(344) = P((s32)(f32)ppc_fmadds(t->at<f32>(56), (f32)((f64)(s32)(((u32)(s64)(v36)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v38)) ^ 0x80000000))));
      v8 = game_rand();
      v43 = t->at<u32>(348) ^ 0x80000000;
      v41 = (v8 % 700 + 300) ^ 0x80000000;
      t->at<u32>(348) = P((s32)(f32)ppc_fnmsubs(t->at<f32>(56), (f32)((f64)(s32)(((u32)(s64)(v41)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v43)) ^ 0x80000000))));
      v44 = (u32)(rnd(1000) ^ 0x80000000);
      v46 = t->at<u32>(352) ^ 0x80000000;
      t->at<u32>(352) = P((s32)(f32)ppc_fmadds(t->at<f32>(56), (f32)((f64)(s32)(((u32)(s64)(v44)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v46)) ^ 0x80000000))));
      t->at<f32>(228) = t->at<f32>(228) + (f32)((f64)(s32)(((game_rand() % 400 + 100) / 100)));
      t->at<f32>(232) = t->at<f32>(232) - (f32)((f64)(s32)(((game_rand() % 400 + 100) / 100)));
      v49 = ((game_rand() % 400 + 100) / 100) ^ 0x80000000;
      t->at<f32>(236) = t->at<f32>(236) + (f32)((f64)(s32)(((u32)(s64)(v49)) ^ 0x80000000));
      ++t->at<u8>(24);
    }
    goto LABEL_9;
  }
  do_seq2(P(&t->at<u8>(260)));
  if ( !t->at<u16>(266) )
  {
LABEL_9:
    if ( t->at<u8>(24) )
    {
      v50 = t->at<s16>(272) ^ 0x80000000;
      v10 = (f32)(t->at<f32>(56) * (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v50)) ^ 0x80000000)) / 100.0f) * t->at<f32>(228)));
      v11 = set_rgba(mem<s32>(gc<u8>(0x803C58A4) + 4 * (5 * t->at<s16>(496))), t->at<u16>(276));
      v47 = t->at<s16>(274) ^ 0x80000000;
      v48 = t->at<s16>(244) ^ 0x80000000;
      disp_sprite3d2( t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 0, (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(t->at<s16>(250))) * (f32)((f32)((f64)(s32)(((u32)(s64)(v48)) ^ 0x80000000)) + (f32)((f32)((f64)(s32)(((u32)(s64)(v47)) ^ 0x80000000)) / 10.0f)))) / 360.0), mem<u16>((u32)((gc<u8>(0x803C58A2))) + 2 * (10 * t->at<s16>(496))), t->at<u16>(270), v10, v10, v11);
      v45 = t->at<s16>(272) ^ 0x80000000;
      v12 = t->at<s16>(250);
      v13 = (f32)(t->at<f32>(56) * (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v45)) ^ 0x80000000)) / 100.0f) * t->at<f32>(232)));
      v14 = set_rgba(mem<s32>(gc<u8>(0x803C58A4) + 4 * (5 * t->at<s16>(496))), t->at<u16>(276));
      v37 = t->at<s16>(274) ^ 0x80000000;
      v39 = t->at<s16>(244) ^ 0x80000000;
      v40 = v12 ^ 0x80000000;
      v42 = v12 ^ 0x80000000;
      disp_sprite3d2( (f32)((f64)(s32)(t->at<s16>(248))), (f32)((f64)(s32)(t->at<s16>(246))), (f32)((f64)(s32)(((u32)(s64)(v42)) ^ 0x80000000)), 0, (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v40)) ^ 0x80000000)) * (f32)((f32)((f64)(s32)(((u32)(s64)(v39)) ^ 0x80000000)) + (f32)((f32)((f64)(s32)(((u32)(s64)(v37)) ^ 0x80000000)) / 10.0f)))) / 360.0), mem<u16>((u32)((gc<u8>(0x803C58A2))) + 2 * (10 * t->at<s16>(496))), t->at<u16>(270), v13, v13, v14);
      v34 = t->at<s16>(272) ^ 0x80000000;
      v15 = (f32)(t->at<f32>(56) * (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v34)) ^ 0x80000000)) / 100.0f) * t->at<f32>(236)));
      v16 = set_rgba(mem<s32>(gc<u8>(0x803C58A4) + 4 * (5 * t->at<s16>(496))), t->at<u16>(276));
      v31 = t->at<s16>(274) ^ 0x80000000;
      v33 = t->at<s16>(250) ^ 0x80000000;
      v32 = t->at<s16>(244) ^ 0x80000000;
      disp_sprite3d2( t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), 0, (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v33)) ^ 0x80000000)) * (f32)((f32)((f64)(s32)(((u32)(s64)(v32)) ^ 0x80000000)) + (f32)((f32)((f64)(s32)(((u32)(s64)(v31)) ^ 0x80000000)) / 10.0f)))) / 360.0), mem<u16>((u32)((gc<u8>(0x803C58A2))) + 2 * (10 * t->at<s16>(496))), t->at<u16>(270), v15, v15, v16);
      v28 = t->at<s16>(272) ^ 0x80000000;
      v17 = (f32)(t->at<f32>(56) * (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v28)) ^ 0x80000000)) / 100.0f) * t->at<f32>(228)));
      v18 = set_rgba(mem<s32>(gc<u8>(0x803C58A4) + 4 * (5 * t->at<s16>(496))), t->at<u16>(276));
      v21 = t->at<s16>(274) ^ 0x80000000;
      v23 = t->at<s16>(244) ^ 0x80000000;
      v25 = t->at<s16>(250) ^ 0x80000000;
      disp_sprite3d2( (f32)((f64)(s32)(t->at<u32>(344))), (f32)((f64)(s32)(t->at<u32>(348))), (f32)((f64)(s32)(t->at<u32>(352))), 0, (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v25)) ^ 0x80000000)) * (f32)((f32)((f64)(s32)(((u32)(s64)(v23)) ^ 0x80000000)) + (f32)((f32)((f64)(s32)(((u32)(s64)(v21)) ^ 0x80000000)) / 10.0f)))) / 360.0), mem<u16>((u32)((gc<u8>(0x803C58A2))) + 2 * (10 * t->at<s16>(496))), t->at<u16>(270), v17, v17, v18);
    }
    goto LABEL_11;
  }
  v9 = P(t->at<u32>(196));
  if ( v9 )
    mem<u32>(v9) = 1;
  kill_task(P(t));
LABEL_11:
  return;
}

// 801C65E4 eparts267_move__FP7task_st
void eparts267_move(task_st* t) {
    alignas(8) u8 frame_[2312] = {};  // original stack layout
    MATRIX (&v53)[48] = *reinterpret_cast<MATRIX (*)[48]>(frame_ + 8);
    f64& v54 = *reinterpret_cast<f64*>(frame_ + 56);
    s64& v55 = *reinterpret_cast<s64*>(frame_ + 64);
    f64& v56 = *reinterpret_cast<f64*>(frame_ + 72);
    s32& v58 = *reinterpret_cast<s32*>(frame_ + 84);
    s32 result = 0;
    u8* v9 = nullptr;
    f64 v10 = 0;
    f64 v11 = 0;
    u8* v12 = nullptr;
    s32 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    f64 v16 = 0;
    f64 v18 = 0;
    u32* v19 = nullptr;
    u8* v20 = nullptr;
    f64 v21 = 0;
    s32 v22 = 0;
    f64 v23 = 0;
    f64 v24 = 0;
    f64 v26 = 0;
    f64 v28 = 0;
    f32* v29 = nullptr;
    f64 v30 = 0;
    f64 v31 = 0;
    s32 v32 = 0;
    f64 v33 = 0;
    s32 v34 = 0;
    f64 v35 = 0;
    f64 v36 = 0;
    u32 v37 = 0;
    s32 v38 = 0;
    s32 v39 = 0;
    s16 v40 = 0;
    f64 v41 = 0;
    f64 v42 = 0;
    f64 v43 = 0;
    s16 v44 = 0;
    f64 v45 = 0;
    f64 v46 = 0;

  v9 = P(&t->at<u8>(24));
  result = (s32)&g_frameCount;
  if ( g_pauseCount )
  {
LABEL_19:
    if ( *v9 )
    {
      v28 = 100.0f;
      v29 = P((f32*)v9);
      v30 = 65536.0f;
      v31 = 10.0f;
      v32 = 0;
      v33 = 360.0;
      do
      {
        v34 = 20 * at<s16>(v9, 264);
        v35 = at<f32>(v9, 32);
        v55 = (u32)((u32)at<s16>(v9, 284)) ^ 0x80000000u;
        v36 = (f32)(at<f32>(v9, 360) * (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v55)) ^ 0x80000000)) / (f32)v28) * (f32)v35));
        v37 = set_rgba(P(mem<u32>((char*)(gc<u8>(0x803C58A0)) + v34 + 4)), at<u16>(v9, 288));
        v38 = at<s16>(v9, 270);
        v39 = at<s16>(v9, 264);
        v56 = at<s16>(v9, 286) ^ 0x80000000;
        v39 = set_loword(v39, mem<u16>((gc<u8>(0x803C58A0)) + 2 * (10 * v39 + 1)));
        v40 = (s8)v9[3];
        v54 = v38 ^ 0x80000000;
        v41 = at<f32>(v9, 356);
        v42 = (f32)(mem<f32>(v29 + (48)) + at<f32>(v9, 20));
        v43 = (f32)(mem<f32>(v29 + (49)) + at<f32>(v9, 24));
        v44 = at<u16>(v9, 282);
        v46 = (f32)((f32)v30 * (f32)((f32)v41 * (f32)((f32)((f64)(s32)(((u32)(s64)(v54)) ^ 0x80000000)) + (f32)((f32)((f64)(s32)(((u32)(s64)(v56)) ^ 0x80000000)) / (f32)v31))));
        v45 = (f32)(mem<f32>(v29 + (50)) + at<f32>(v9, 28));
        v58 = (s32)(v46 / v33);
        disp_sprite3d2(v42, v43, v45, 0, v58, v40 + v39, v44, v36, v36, v37);
        ++v32;
        v29 += 3;
      }
      while ( v32 < 6 );
    }
    goto LABEL_22;
  }
  if ( *v9 != 1 )
  {
    if ( !*v9 )
    {
      at<u16>(v9, 264) = P(get_set_no(P((u8*)(gc<u8>(0x803C58A0))), at<u16>(v9, 16)));
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x803C58A0))) + 4 * (5 * at<s16>(v9, 264) + 2))), P(v9 + 272));
      v10 = 0.0f;
      v11 = 1.5f;
      v12 = P(v9);
      at<f32>(v9, 344) = 0.0f;
      v13 = 0;
      v14 = 500.0f;
      at<f32>(v9, 348) = v10;
      v15 = 65536.0f;
      at<u32>(v9, 8) = 0;
      v16 = 60.0f;
      v9[3] = 0;
      v18 = 360.0;
      v9[3] += mem<u8>(t->at<u32>(12) + 27);
      at<f32>(v9, 360) = v11;
      do
      {
        unit_matrix(P(v53));
        unit_matrix(P(v9 + 64));
        scale_matrix(at<f32>(v9, 32), at<f32>(v9, 32), at<f32>(v9, 32), P(v9 + 64));
        trans_matrix((f32)((f32)v14 + at<f32>(v9, 344)), at<f32>(v9, 348), 0.0f, P(v53));
        v54 = v13 ^ 0x80000000;
        v55 = (s32)((f32)((f32)v15 * (f32)((f32)v16 * (f32)((f64)(s32)(((u32)(s64)(v54)) ^ 0x80000000)))) / v18);
        rot_y_matrix(v55, P(v53));
        mul_matrix(P(v9 + 112), P(v53), P(v9 + 64));
        unit_vector3d(P(v12 + 192));
        rot_trans_vect(P(v12 + 192), P(v12 + 192), P(v9 + 64));
        ++v13;
        v12 += 12;
      }
      while ( v13 < 6 );
      result = *v9;
      *v9 = result + 1;
    }
    goto LABEL_19;
  }
  do_seq2(P(v9 + 272));
  if ( !at<u16>(v9, 278) )
  {
    if ( at<s32>(v9, 8) >= 8 )
      at<f32>(v9, 344) = ppc_fmadds(5.0f, at<f32>(v9, 32), at<f32>(v9, 344));
    else
      at<f32>(v9, 344) = ppc_fmadds(3.0f, at<f32>(v9, 32), at<f32>(v9, 344));
    if ( at<s32>(v9, 8) >= 8 )
      at<f32>(v9, 348) = ppc_fnmsubs(5.0f, at<f32>(v9, 32), at<f32>(v9, 348));
    else
      at<f32>(v9, 348) = ppc_fnmsubs(3.0f, at<f32>(v9, 32), at<f32>(v9, 348));
    v20 = P(v9);
    v21 = 500.0f;
    v22 = 0;
    v23 = 65536.0f;
    ++at<u32>(v9, 8);
    v24 = 60.0f;
    v26 = 360.0;
    do
    {
      unit_matrix(P(v53));
      unit_matrix(P(v9 + 64));
      scale_matrix(at<f32>(v9, 32), at<f32>(v9, 32), at<f32>(v9, 32), P(v9 + 64));
      trans_matrix((f32)((f32)v21 + at<f32>(v9, 344)), at<f32>(v9, 348), 0.0f, P(v53));
      v55 = v22 ^ 0x80000000;
      v54 = (s32)((f32)((f32)v23 * (f32)((f32)v24 * (f32)((f64)(s32)(((u32)(s64)(v55)) ^ 0x80000000)))) / v26);
      rot_y_matrix((s16)(u16)(s64)(v54), P(v53));
      mul_matrix(P(v9 + 112), P(v53), P(v9 + 64));
      unit_vector3d(P(v20 + 192));
      rot_trans_vect(P(v20 + 192), P(v20 + 192), P(v9 + 64));
      ++v22;
      v20 += 12;
    }
    while ( v22 < 6 );
    goto LABEL_19;
  }
  v19 = P(mem<u32>(reinterpret_cast<u8*>(v9) + 172));
  if ( v19 )
    mem<u32>(v19) = 1;
  kill_task(P(t));
LABEL_22:
  return;
}

// 801C6A94 eparts266_move__FP7task_st
void eparts266_move(task_st* t) {
    s32 result = 0;
    s32 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    u32 v8 = 0;
    u32 v9 = 0;
    u32 v10 = 0;
    u32* v11 = nullptr;
    u32* v12 = nullptr;
    s32 v13 = 0;
    f64 v14 = 0;
    s32 v15 = 0;
    u32 v16 = 0;
    f64 v17 = 0;
    s32 v18 = 0;
    u32 v19 = 0;
    f64 v20 = 0;
    u32 v21 = 0;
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

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    v4 = (s8)t->at<u8>(24);
    if ( v4 == 2 )
    {
      do_seq(P(&t->at<u8>(260)));
      if ( t->at<u16>(266) )
      {
        v11 = P(t->at<u32>(196));
        if ( v11 )
          mem<u32>(v11) = 1;
        goto LABEL_26;
      }
    }
    else
    {
      if ( v4 < 2 )
      {
        if ( t->at<u8>(24) )
        {
          if ( v4 >= 0 )
          {
            t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803C58A0))), t->at<u16>(40)));
            set_seq(P(mem<u32>((u32)((gc<u8>(0x803C58A0))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
            v5 = t->at<f32>(44);
            t->at<f32>(216) = t->at<f32>(44);
            t->at<f32>(228) = v5;
            v6 = t->at<f32>(48);
            t->at<f32>(220) = t->at<f32>(48);
            t->at<f32>(232) = v6;
            v7 = t->at<f32>(52);
            t->at<f32>(224) = t->at<f32>(52);
            t->at<f32>(236) = v7;
            t->at<f32>(44) = ppc_fmadds(t->at<f32>(56), (f32)((f64)(s32)(rnd(1000))), t->at<f32>(44));
            t->at<f32>(48) = ppc_fnmsubs(t->at<f32>(56), (f32)((f64)(s32)((game_rand() % 1000 + 500))), t->at<f32>(48));
            v26 = rnd(100) ^ 0x80000000;
            t->at<f32>(52) = ppc_fmadds(t->at<f32>(56), (f32)((f64)(s32)(((u32)(s64)(v26)) ^ 0x80000000)), t->at<f32>(52));
            t->at<f32>(228) = ppc_fmadds(t->at<f32>(56), (f32)((f64)(s32)(rnd(1000))), t->at<f32>(228));
            t->at<f32>(232) = ppc_fnmsubs(t->at<f32>(56), (f32)((f64)(s32)((game_rand() % 1000 + 500))), t->at<f32>(232));
            t->at<f32>(236) = ppc_fmadds(t->at<f32>(56), (f32)((f64)(s32)(rnd(100))), t->at<f32>(236));
            t->at<u16>(242) = P(game_rand() % 360);
            t->at<u16>(244) = P(game_rand() % 360);
            t->at<u16>(240) = P(game_rand() % 360);
            t->at<u32>(332) = P(game_rand() % 10 <= 4);
            t->at<u32>(336) = P(game_rand() % 10 <= 4);
            t->at<u32>(340) = P(game_rand() % 10 <= 4);
            v8 = game_rand();
            t->at<u32>(344) = P(rol32((v8 << 29) - (v8 >> 31), 3) + (v8 >> 31) + 5);
            v9 = game_rand();
            t->at<u32>(348) = P(rol32((v9 << 29) - (v9 >> 31), 3) + (v9 >> 31) + 5);
            v10 = game_rand();
            t->at<u32>(352) = P(rol32((v10 << 29) - (v10 >> 31), 3) + (v10 >> 31) + 5);
            ++t->at<u8>(24);
          }
        }
        else
        {
          result = t->at<u32>(200);
          v23 = mem<u32>(result) ^ 0x80000000;
          if ( 0.0f == (f32)((f64)(s32)(((u32)(s64)(v23)) ^ 0x80000000)) )
            t->at<u8>(24) = 1;
          else
            t->at<u8>(24) = 3;
        }
        goto LABEL_31;
      }
      if ( v4 != 4 )
      {
        if ( v4 < 4 )
        {
          t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803C58A0))), t->at<u16>(40)));
          set_seq(P(mem<u32>((u32)((gc<u8>(0x803C58A0))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
          ++t->at<u8>(24);
        }
        goto LABEL_31;
      }
      do_seq(P(&t->at<u8>(260)));
      if ( t->at<u16>(266) )
      {
        v12 = P(t->at<u32>(196));
        if ( v12 )
          mem<u32>(v12) = 1;
LABEL_26:
        kill_task(P(t));
        goto LABEL_35;
      }
    }
  }
LABEL_31:
  v13 = (s8)t->at<u8>(24);
  if ( v13 == 2 )
  {
    v14 = t->at<f32>(56);
    v15 = t->at<u32>(344);
    v16 = set_rgba(mem<s32>(gc<u8>(0x803C58A4) + 4 * (5 * t->at<s16>(496))), t->at<u16>(278));
    v29 = (t->at<s16>(242) << 16) ^ 0x80000000;
    v27 = t->at<s16>(272) ^ 0x80000000;
    v24 = t->at<s16>(274) ^ 0x80000000;
    v28 = v15 ^ 0x80000000;
    v25 = v15 ^ 0x80000000;
    disp_sprite3d2( t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 0, (s32)(((f64)(s32)(((u32)(s64)(v29)) ^ 0x80000000)) / 360.0), P(t->at<u32>(332) + mem<u16>((u32)((gc<u8>(0x803C58A2))) + 2 * (10 * t->at<s16>(496)))), t->at<u16>(270), (f32)((f32)((f64)(s32)(((u32)(s64)(v28)) ^ 0x80000000)) * (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v27)) ^ 0x80000000)) / 100.0f) * (f32)v14)), (f32)((f32)((f64)(s32)(((u32)(s64)(v25)) ^ 0x80000000)) * (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v24)) ^ 0x80000000)) / 100.0f) * (f32)v14)), v16);
    v17 = t->at<f32>(56);
    v18 = t->at<u32>(348);
    v19 = set_rgba(mem<s32>(gc<u8>(0x803C58A4) + 4 * (5 * t->at<s16>(496))), t->at<u16>(278));
    v30 = (t->at<s16>(244) << 16) ^ 0x80000000;
    v32 = t->at<s16>(272) ^ 0x80000000;
    v34 = t->at<s16>(274) ^ 0x80000000;
    v31 = v18 ^ 0x80000000;
    v33 = v18 ^ 0x80000000;
    disp_sprite3d2( t->at<f32>(228), t->at<f32>(232), t->at<f32>(236), 0, (s32)(((f64)(s32)(((u32)(s64)(v30)) ^ 0x80000000)) / 360.0), P(t->at<u32>(336) + mem<u16>((u32)((gc<u8>(0x803C58A2))) + 2 * (10 * t->at<s16>(496)))), t->at<u16>(270), (f32)((f32)((f64)(s32)(((u32)(s64)(v31)) ^ 0x80000000)) * (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v32)) ^ 0x80000000)) / 100.0f) * (f32)v17)), (f32)((f32)((f64)(s32)(((u32)(s64)(v33)) ^ 0x80000000)) * (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v34)) ^ 0x80000000)) / 100.0f) * (f32)v17)), v19);
  }
  else if ( v13 == 4 )
  {
    v20 = t->at<f32>(56);
    v21 = set_rgba(mem<u32>((u32)((gc<u8>(0x803C58A0))) + 4 * (5 * t->at<s16>(496) + 1)), t->at<u16>(278));
    v35 = (t->at<s16>(242) << 16) ^ 0x80000000;
    disp_sprite3d2( t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 0, (s32)(((f64)(s32)(((u32)(s64)(v35)) ^ 0x80000000)) / 360.0), mem<u16>((u32)((gc<u8>(0x803C58A0))) + 2 * (10 * t->at<s16>(496) + 1)), t->at<u16>(270), (f32)(10.0f * (f32)((f32)((f32)((f64)(s32)(t->at<s16>(272))) / 100.0f) * (f32)v20)), (f32)(10.0f * (f32)((f32)((f32)((f64)(s32)(t->at<s16>(274))) / 100.0f) * (f32)v20)), v21);
  }
LABEL_35:
  return;
}

// 801C72A8 eparts261_move__FP7task_st
void eparts261_move(task_st* t) {
    s32 v1 = 0;
    f64 v2 = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;

  v1 = t->at<s16>(40);
  if ( v1 == 814 )
  {
    if ( !t->at<u8>(24) )
    {
      v5 = 0.0f;
      v6 = -2.0f;
      t->at<f32>(488) = 0.0f;
      v7 = -1.0f;
      t->at<f32>(484) = v6;
      t->at<f32>(480) = v5;
      t->at<f32>(476) = v5;
      t->at<f32>(472) = v7;
      t->at<f32>(468) = v5;
    }
    { mdl_type05_move(P(t), P((gc<u8>(0x803C58A0)))); return; }
  }
  if ( v1 < 814 )
  {
    if ( v1 < 813 )
    {
      if ( v1 < 811 )
        return;
      { mdl_type00_move(P(t), P((gc<u8>(0x803C58A0)))); return; }
    }
    if ( !t->at<u8>(24) )
    {
      v2 = 0.0f;
      v3 = -15.0f;
      t->at<f32>(488) = 0.0f;
      v4 = -2.0f;
      t->at<f32>(484) = v2;
      t->at<f32>(480) = v3;
      t->at<f32>(476) = v2;
      t->at<f32>(472) = v4;
      t->at<f32>(468) = v2;
    }
    { mdl_type05_move(P(t), P((gc<u8>(0x803C58A0)))); return; }
  }
  if ( v1 < 816 )
    { mdl_type00_move(P(t), P((gc<u8>(0x803C58A0)))); return; }
  return;
}

// 801C737C effect074_move__FP7task_st
void effect074_move(task_st* t) {
    s32 result = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    u32* v6 = nullptr;
    s32 v7 = 0;
    s32 v8 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    f64 v16 = 0;
    f64 v17 = 0;
    f64 v18 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      if ( g_gameMode != 4 )
      {
        v4 = -10.0f;
        t->at<u32>(184) = P(&t->at<u8>(136));
        t->at<f32>(164) = v4;
      }
      set_seq3(P((gc<u8>(0x803C51D0))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
      t->at<u8>(27) = 0;
    }
    v5 = 3.0f;
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      t->at<f32>(56) = v5;
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( result < 811 || result > 815 )
        {
          if ( result == 816 || result == 818 )
          {
            t->at<u32>(332) = 0;
            unit_matrix(P(&t->at<u8>(88)));
            v13 = t->at<s16>(272) ^ 0x80000000;
            trans_matrix( (f32)((f64)(s32)(((u32)(s64)(v13)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(274))), (f32)((f64)(s32)(t->at<s16>(276))), P(&t->at<u8>(88)));
            scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
            mul_matrix(P(t->at<u32>(184)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
            unit_vector3d(P(&t->at<u8>(216)));
            rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(&t->at<u8>(88)));
            v15 = t->at<s16>(278) ^ 0x80000000;
            make_eparts( t->at<u16>(270), t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v15)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), nullptr, nullptr, P(&t->at<u8>(332)), P(t));
          }
          else if ( result == 817 )
          {
            v16 = (t->at<s16>(272) + t->at<s16>(248)) ^ 0x80000000;
            make_eparts( 817, (f32)(t->at<f32>(56) * (f32)((f64)(s32)(((u32)(s64)(v16)) ^ 0x80000000))), (f32)(t->at<f32>(56) * (f32)((f64)(s32)((t->at<s16>(274) + t->at<s16>(246))))), (f32)(t->at<f32>(56) * (f32)((f64)(s32)((t->at<s16>(276) + t->at<s16>(250))))), (f32)((f32)(t->at<f32>(228) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(136)), nullptr, P(t->at<u32>(200)), P(t));
          }
          else if ( t->at<u16>(282) )
          {
            v12 = t->at<s16>(278) ^ 0x80000000;
            v18 = t->at<s16>(272) ^ 0x80000000;
            v14 = t->at<s16>(274) ^ 0x80000000;
            make_eparts( result, (f32)((f32)((f64)(s32)(((u32)(s64)(v18)) ^ 0x80000000)) * t->at<f32>(56)), (f32)((f32)((f64)(s32)(((u32)(s64)(v14)) ^ 0x80000000)) * t->at<f32>(56)), (f32)((f32)((f64)(s32)(t->at<s16>(276))) * t->at<f32>(56)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v12)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(136)), nullptr, P(&t->at<u8>(384)), P(t));
          }
          else
          {
            unit_matrix(P(&t->at<u8>(88)));
            v17 = t->at<s16>(272) ^ 0x80000000;
            trans_matrix( (f32)((f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(274))), (f32)((f64)(s32)(t->at<s16>(276))), P(&t->at<u8>(88)));
            scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
            mul_matrix(P(t->at<u32>(184)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
            unit_vector3d(P(&t->at<u8>(216)));
            rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(&t->at<u8>(88)));
            v11 = t->at<s16>(278) ^ 0x80000000;
            make_eparts( t->at<u16>(270), t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v11)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), nullptr, nullptr, P(t->at<u32>(200)), P(t));
          }
        }
        else
        {
          if ( result == 811 )
          {
            t->at<u16>(248) = P(rnd(700));
            v7 = t->at<s16>(248);
            if ( v7 < 0 )
              t->at<u16>(248) = P(v7 - 500);
            else
              t->at<u16>(248) = P(v7 + 500);
            t->at<u16>(246) = 0;
            t->at<u16>(250) = P(rnd(500));
            v8 = t->at<s16>(250);
            if ( v8 < 0 )
              t->at<u16>(250) = P(v8 - 200);
            else
              t->at<u16>(250) = P(v8 + 200);
            t->at<f32>(228) = 100.0f;
          }
          v10 = (t->at<s16>(272) + t->at<s16>(248)) ^ 0x80000000;
          make_eparts( t->at<u16>(270), (f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)), (f32)((f64)(s32)((t->at<s16>(274) + t->at<s16>(246)))), (f32)((f64)(s32)((t->at<s16>(276) + t->at<s16>(250)))), (f32)((f32)(t->at<f32>(228) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(136)), nullptr, P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        goto LABEL_33;
    }
    v6 = P(t->at<u32>(196));
    if ( v6 )
      mem<u32>(v6) = 1;
    kill_task(P(t));
  }
LABEL_33:
  return;
}

// 801C78D8 eparts269_move__FP7task_st
void eparts269_move(task_st* t) {
    u32 v3 = 0;
    s32 v4 = 0;
    f64 v5 = 0;
    u32 v6 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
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
        goto LABEL_13;
      }
      if ( mem<s32>(a1 + 32) <= 35 )
      {
        a1 = P((u32)mem<s16>(a1 + 242));
        t->at<u16>(242) = P((u16)a1 + 3);
        if ( t->at<s16>(242) >= 100 )
          t->at<u16>(242) = 100;
      }
      t->at<f32>(52) = t->at<f32>(52) + t->at<f32>(220);
      t->at<f32>(56) = t->at<f32>(56) + t->at<f32>(224);
    }
    else if ( !mem<u8>(a1 + 24) )
    {
      mem<u16>(a1 + 216) = P(get_set_no(P((u8*)(gc<u8>(0x803C5940))), mem<u16>(a1 + 40)));
      t->at<u16>(240) = P(game_rand() % 360);
      t->at<u32>(32) = P(game_rand() % 45 + 30);
      v9 = (game_rand() % 100 + 100) ^ 0x80000000;
      t->at<f32>(52) = (f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000);
      v10 = (game_rand() % 10 + 23) ^ 0x80000000;
      t->at<f32>(220) = (f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000);
      t->at<f32>(56) = 2.0f + (f32)((f64)(s32)((game_rand() % 50 / 100)));
      v3 = (s32)((u64)(1759218605LL * (game_rand() % 500)) >> 32) >> 12;
      v11 = (v3 + (v3 >> 31)) ^ 0x80000000;
      t->at<f32>(224) = 0.11f + (f32)((f64)(s32)(((u32)(s64)(v11)) ^ 0x80000000));
      t->at<u16>(242) = 0;
      ++t->at<u8>(24);
    }
  }
  if ( t->at<u8>(24) )
  {
    unit_vector3d(P(&t->at<u8>(228)));
    set_vector3d(P(&t->at<u8>(228)), 0.0f, 0.0f, t->at<f32>(52));
    rot_trans_vect(P(&t->at<u8>(228)), P(&t->at<u8>(228)), P(&t->at<u8>(136)));
    v5 = t->at<f32>(56);
    v6 = set_rgba(mem<u32>((u32)((gc<u8>(0x803C5940))) + 4 * (5 * t->at<s16>(216) + 1)), t->at<u16>(242));
    v12 = (t->at<s16>(240) << 16) ^ 0x80000000;
    disp_sprite3d2( t->at<f32>(228), t->at<f32>(232), t->at<f32>(236), 0, (s32)(((f64)(s32)(((u32)(s64)(v12)) ^ 0x80000000)) / 360.0), mem<u16>((u32)((gc<u8>(0x803C5940))) + 2 * (10 * t->at<s16>(216) + 1)), 0, v5, v5, v6);
  }
LABEL_13:
  return;
}

// 801C7C54 effect075_move__FP7task_st
void effect075_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      result = t->at<u32>(32);
      t->at<u32>(32) = P(result - 1);
      if ( !result )
      {
        t->at<u32>(332) += game_rand() % 30 + 30;
        t->at<s32>(332) %= 180;
        { const u32 mw_ = static_cast<u32>(P((u16)(t->at<u16>(248) + static_cast<u16>(t->at<u32>(332))))); t->at<u16>(240) = static_cast<u16>(mw_ >> 16); t->at<u16>(242) = static_cast<u16>(mw_ >> 0); }
        unit_matrix(P(&t->at<u8>(88)));
        v3 = (t->at<s16>(242) << 16) ^ 0x80000000;
        rot_y_matrix((s32)(((f64)(s32)(((u32)(s64)(v3)) ^ 0x80000000)) / 360.0), P(&t->at<u8>(88)));
        v4 = (t->at<s16>(240) << 16) ^ 0x80000000;
        rot_x_matrix((s32)(((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)) / 360.0), P(&t->at<u8>(88)));
        trans_matrix2(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
        make_eparts( 819, 0.0f, 0.0f, 0.0f, 1.0f, P(&t->at<u8>(88)), nullptr, nullptr, P(t));
        t->at<u32>(32) = 14;
      }
    }
    else if ( !t->at<u8>(24) )
    {
      t->at<u16>(248) = P(mem<u16>(t->at<u32>(200)));
      t->at<u32>(32) = 5;
      t->at<u16>(242) = 0;
      t->at<u16>(240) = 0;
      t->at<u32>(332) = 0;
      ++t->at<u8>(24);
    }
  }
  return;
}

// 801C7E40 effect077_move__FP7task_st
void effect077_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;

  if ( !t->at<u8>(24) )
  {
    init_lens_flare(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52));
    ++t->at<u8>(24);
  }
  fog_disable();
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    v3 = t->at<s16>(204);
    result = v3 - 1;
    t->at<u16>(204) = P(v3 - 1);
    if ( !(u16)v3 )
      return kill_task(P(t));
  }
  return;
}

// 801C7EC8 eparts270_move__FP7task_st
void eparts270_move(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    f64 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  if ( !mem<u8>(a1 + 25) )
  {
    mem<u16>(a1 + 206) = P(mem<u32>(a1 + 200));
    v2 = mem<s16>(a1 + 206);
    if ( v2 == 1 )
    {
      mem<u16>(a1 + 42) |= 0x80u;
    }
    else if ( v2 >= 1 )
    {
      if ( v2 < 3 )
        mem<u32>(a1 + 192) = P(set_efc_loop(119, 0x80000000));
    }
    else if ( v2 >= 0 )
    {
      mem<u16>(a1 + 42) |= 0x80u;
      mem<u32>(a1 + 192) = P(set_efc_loop(119, 0x80000000));
    }
    t->at<u16>(42) |= 2u;
    ++t->at<u8>(25);
  }
  if ( t->at<u16>(206) == 2 )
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
  if ( v4 == 823 )
  {
    if ( !t->at<u8>(24) )
      t->at<f32>(72) = 0.01f;
    { mdl_type00_move(P(t), P((gc<u8>(0x803C5B28)))); return; }
  }
  if ( v4 < 823 )
  {
    if ( v4 == 821 )
    {
      if ( !t->at<u8>(24) )
      {
        v6 = t->at<s16>(206);
        if ( (u16)v6 && v6 != 2 )
          t->at<f32>(76) = 0.03f;
        else
          t->at<f32>(76) = -0.03f;
      }
    }
    else if ( v4 >= 821 )
    {
      if ( !t->at<u8>(24) )
      {
        v7 = t->at<s16>(206);
        if ( (u16)v7 && v7 != 2 )
          t->at<f32>(76) = 0.05f;
        else
          t->at<f32>(76) = -0.05f;
      }
    }
    else
    {
      if ( v4 < 820 )
        return;
      if ( !t->at<u8>(24) )
      {
        v5 = 0.005f;
        t->at<f32>(72) = 0.05f;
        t->at<f32>(76) = v5;
      }
    }
    { mdl_type00_move(P(t), P((gc<u8>(0x803C5B28)))); return; }
  }
  if ( v4 == 825 )
  {
    if ( !t->at<u8>(24) )
      t->at<f32>(72) = 0.005f;
    { mdl_type00_move(P(t), P((gc<u8>(0x803C5B28)))); return; }
  }
  if ( v4 < 825 )
  {
    if ( !t->at<u8>(24) )
      t->at<f32>(72) = -0.01f;
    { mdl_type00_move(P(t), P((gc<u8>(0x803C5B28)))); return; }
  }
  return;
}

// 801C8144 effect514_move__FP7task_st
void effect514_move(task_st* t) {
    u8* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    u32* v5 = nullptr;
    u32 task__FPFP7task_st_vP7task_stUl = 0;
    s32 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = P(a1 + 24);
  v3 = (s8)mem<u8>(a1 + 24);
  if ( v3 == 1 )
  {
    v16 = mem<s16>(a1 + 204);
    a1 = P((u32)(v16 - 1));
    at<u16>(v2, 180) = P(v16 - 1);
    if ( !(u16)v16 )
    {
      at<u32>(v2, 164) = 2;
      *v2 = 10;
      return;
    }
  }
  else if ( v3 >= 1 )
  {
    if ( v3 == 10 )
      return kill_task(P(a1));
  }
  else if ( v3 >= 0 )
  {
    if ( get_efc_num(mem<u16>(a1 + 40)) <= 1 )
    {
      v4 = 0;
      at<u32>(v2, 164) = 1;
      do
      {
        if ( get_task_count() > 20 )
        {
          v5 = P((gc<u8>(0x8037DE28) + 4 * ((s16)(v4 + 820) - 550)));
          if ( mem<u32>(v5) )
          {
            task__FPFP7task_st_vP7task_stUl = P((u8*)make_task(nullptr, P(t), 0x2421FF9Cu));
            if ( task__FPFP7task_st_vP7task_stUl )
            {
              mem<u32>(task__FPFP7task_st_vP7task_stUl) = mem<u32>(v5);
              v7 = P(task__FPFP7task_st_vP7task_stUl + 24);
              init_efc_work(P((u8*)(task__FPFP7task_st_vP7task_stUl + 24)));
              v8 = 0.0f;
              mem<u16>(v7 + 16) = P(v4 + 820);
              v9 = 1.0f;
              mem<f32>(v7 + 20) = v8;
              mem<f32>(v7 + 24) = v8;
              mem<f32>(v7 + 28) = v8;
              mem<f32>(v7 + 32) = v9;
              mem<u32>(v7 + 160) = P(v2 + 112);
              mem<u32>(v7 + 172) = P(v2 + 164);
              mem<u32>(v7 + 176) = 2;
              if ( (u32)v2 != (u32)-112 )
              {
                v10 = at<u32>(v2, 116);
                mem<u32>(v7 + 112) = P(at<u32>(v2, 112));
                mem<u32>(v7 + 116) = P(v10);
                v11 = at<u32>(v2, 124);
                mem<u32>(v7 + 120) = P(at<u32>(v2, 120));
                mem<u32>(v7 + 124) = P(v11);
                v12 = at<u32>(v2, 132);
                mem<u32>(v7 + 128) = P(at<u32>(v2, 128));
                mem<u32>(v7 + 132) = P(v12);
                v13 = at<u32>(v2, 140);
                mem<u32>(v7 + 136) = P(at<u32>(v2, 136));
                mem<u32>(v7 + 140) = P(v13);
                v14 = at<u32>(v2, 148);
                mem<u32>(v7 + 144) = P(at<u32>(v2, 144));
                mem<u32>(v7 + 148) = P(v14);
                v15 = at<u32>(v2, 156);
                mem<u32>(v7 + 152) = P(at<u32>(v2, 152));
                mem<u32>(v7 + 156) = P(v15);
              }
            }
          }
        }
        ++v4;
      }
      while ( v4 < 6 );
      if ( at<u16>(v2, 180) )
        at<u16>(v2, 180) *= 30;
      else
        at<u16>(v2, 180) = 30;
      a1 = P((u32)*v2);
      *v2 = (u8)a1 + 1;
    }
    else
    {
      return kill_task(P(t));
    }
  }
  return;
}

// 801C8348 effect078_move__FP7task_st
void effect078_move(task_st* t) {
    u8* v2 = nullptr;
    u32* v3 = nullptr;
    u32* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 i = 0;
    u32* v13 = nullptr;
    u32 task__FPFP7task_st_vP7task_stUl = 0;
    s32 v15 = 0;
    f64 v16 = 0;
    f64 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    s32 j = 0;
    u32* v25 = nullptr;
    u32 v26 = 0;
    s32 v27 = 0;
    f64 v28 = 0;
    f64 v29 = 0;
    s32 v30 = 0;
    s32 v31 = 0;
    s32 v32 = 0;
    s32 v33 = 0;
    s32 v34 = 0;
    s32 v35 = 0;
    s32 v36 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = P(a1 + 24);
  v3 = P(mem<u32>(a1 + 200));
  if ( !g_pauseCount )
  {
    switch ( *v2 )
    {
      case 0u:
        v4 = P(mem<u32>(a1 + 184));
        v5 = 3;
        v6 = mem<u32>(v4 + (1));
        mem<u32>(a1 + 136) = P(mem<u32>(v4));
        mem<u32>(a1 + 140) = P(v6);
        v7 = mem<u32>(v4 + (3));
        mem<u32>(a1 + 144) = P(mem<u32>(v4 + (2)));
        mem<u32>(a1 + 148) = P(v7);
        v8 = mem<u32>(v4 + (5));
        mem<u32>(a1 + 152) = P(mem<u32>(v4 + (4)));
        mem<u32>(a1 + 156) = P(v8);
        v9 = mem<u32>(v4 + (7));
        mem<u32>(a1 + 160) = P(mem<u32>(v4 + (6)));
        mem<u32>(a1 + 164) = P(v9);
        v10 = mem<u32>(v4 + (9));
        mem<u32>(a1 + 168) = P(mem<u32>(v4 + (8)));
        mem<u32>(a1 + 172) = P(v10);
        v11 = mem<u32>(v4 + (11));
        mem<u32>(a1 + 176) = P(mem<u32>(v4 + (10)));
        mem<u32>(a1 + 180) = P(v11);
        if ( mem<u16>(a1 + 40) == 78 )
          v5 = 6;
        if ( mem<u32>(v3) == 3 )
        {
          for ( i = 0; i < v5; ++i )
          {
            if ( get_task_count() > 20 )
            {
              v13 = P((gc<u8>(0x8037DE28) + 4 * ((s16)(i + 820) - 550)));
              if ( mem<u32>(v13) )
              {
                task__FPFP7task_st_vP7task_stUl = P((u8*)make_task(nullptr, P(t), 0x2421FF9Cu));
                if ( task__FPFP7task_st_vP7task_stUl )
                {
                  mem<u32>(task__FPFP7task_st_vP7task_stUl) = mem<u32>(v13);
                  v15 = P(task__FPFP7task_st_vP7task_stUl + 24);
                  init_efc_work(P((u8*)(task__FPFP7task_st_vP7task_stUl + 24)));
                  v16 = 0.0f;
                  mem<u16>(v15 + 16) = P(i + 820);
                  v17 = 1.0f;
                  mem<f32>(v15 + 20) = v16;
                  mem<f32>(v15 + 24) = v16;
                  mem<f32>(v15 + 28) = v16;
                  mem<f32>(v15 + 32) = v17;
                  mem<u32>(v15 + 160) = P(v2 + 112);
                  mem<u32>(v15 + 172) = 0;
                  mem<u32>(v15 + 176) = 1;
                  if ( (u32)v2 != (u32)-112 )
                  {
                    v18 = at<u32>(v2, 116);
                    mem<u32>(v15 + 112) = P(at<u32>(v2, 112));
                    mem<u32>(v15 + 116) = P(v18);
                    v19 = at<u32>(v2, 124);
                    mem<u32>(v15 + 120) = P(at<u32>(v2, 120));
                    mem<u32>(v15 + 124) = P(v19);
                    v20 = at<u32>(v2, 132);
                    mem<u32>(v15 + 128) = P(at<u32>(v2, 128));
                    mem<u32>(v15 + 132) = P(v20);
                    v21 = at<u32>(v2, 140);
                    mem<u32>(v15 + 136) = P(at<u32>(v2, 136));
                    mem<u32>(v15 + 140) = P(v21);
                    v22 = at<u32>(v2, 148);
                    mem<u32>(v15 + 144) = P(at<u32>(v2, 144));
                    mem<u32>(v15 + 148) = P(v22);
                    v23 = at<u32>(v2, 156);
                    mem<u32>(v15 + 152) = P(at<u32>(v2, 152));
                    mem<u32>(v15 + 156) = P(v23);
                  }
                }
              }
            }
          }
          at<u32>(v2, 12) = 30;
          *v2 = 10;
          a1 = P((u32)30);
        }
        else
        {
          for ( j = 0; j < v5; ++j )
          {
            if ( get_task_count() > 20 )
            {
              v25 = P((gc<u8>(0x8037DE28) + 4 * ((s16)(j + 820) - 550)));
              if ( mem<u32>(v25) )
              {
                v26 = P((u8*)make_task(nullptr, P(t), 0x2421FF9Cu));
                if ( v26 )
                {
                  mem<u32>(v26) = mem<u32>(v25);
                  v27 = P(v26 + 24);
                  init_efc_work(P((u8*)(v26 + 24)));
                  v28 = 0.0f;
                  mem<u16>(v27 + 16) = P(j + 820);
                  v29 = 1.0f;
                  mem<f32>(v27 + 20) = v28;
                  mem<f32>(v27 + 24) = v28;
                  mem<f32>(v27 + 28) = v28;
                  mem<f32>(v27 + 32) = v29;
                  mem<u32>(v27 + 160) = P(v2 + 112);
                  mem<u32>(v27 + 172) = 0;
                  mem<u32>(v27 + 176) = 0;
                  if ( (u32)v2 != (u32)-112 )
                  {
                    v30 = at<u32>(v2, 116);
                    mem<u32>(v27 + 112) = P(at<u32>(v2, 112));
                    mem<u32>(v27 + 116) = P(v30);
                    v31 = at<u32>(v2, 124);
                    mem<u32>(v27 + 120) = P(at<u32>(v2, 120));
                    mem<u32>(v27 + 124) = P(v31);
                    v32 = at<u32>(v2, 132);
                    mem<u32>(v27 + 128) = P(at<u32>(v2, 128));
                    mem<u32>(v27 + 132) = P(v32);
                    v33 = at<u32>(v2, 140);
                    mem<u32>(v27 + 136) = P(at<u32>(v2, 136));
                    mem<u32>(v27 + 140) = P(v33);
                    v34 = at<u32>(v2, 148);
                    mem<u32>(v27 + 144) = P(at<u32>(v2, 144));
                    mem<u32>(v27 + 148) = P(v34);
                    v35 = at<u32>(v2, 156);
                    mem<u32>(v27 + 152) = P(at<u32>(v2, 152));
                    mem<u32>(v27 + 156) = P(v35);
                  }
                }
              }
            }
          }
          a1 = P((u32)*v2);
          *v2 = (u8)a1 + 1;
        }
        break;
      case 1u:
        if ( mem<u32>(v3) == 1 )
          ++*v2;
        break;
      case 2u:
        if ( mem<u32>(v3) == 2 )
        {
          mem<u32>(a1 + 32) = 0;
          mem<u32>(a1 + 36) = 30;
          a1 = P((u32)*v2);
          *v2 = (u8)a1 + 1;
        }
        break;
      case 0xAu:
        a1 = P(mem<u32>(a1 + 36));
        at<u32>(v2, 12) = P(a1 - 1);
        if ( !a1 )
        {
          at<u32>(v2, 12) = 40;
          a1 = P((u32)*v2);
          *v2 = (u8)a1 + 1;
        }
        break;
      case 0xBu:
        a1 = P(mem<u32>(a1 + 36));
        at<u32>(v2, 12) = P(a1 - 1);
        if ( !a1 )
        {
          at<u32>(v2, 12) = 150;
          a1 = P((u32)*v2);
          *v2 = (u8)a1 + 1;
        }
        break;
      case 0xCu:
        v36 = mem<u32>(a1 + 36);
        mem<u32>(a1 + 36) = P(v36 - 1);
        if ( !v36 )
          kill_task(P(a1));
        break;
      default:
        return;
    }
  }
  return;
}

// 801C873C eparts449_move__FP7task_st
void eparts449_move(task_st* t) {
    alignas(8) u8 frame_[200] = {};  // original stack layout
    VECTOR3D (&v12)[16] = *reinterpret_cast<VECTOR3D (*)[16]>(frame_ + 8);
    f64& v13 = *reinterpret_cast<f64*>(frame_ + 24);
    s64& v14 = *reinterpret_cast<s64*>(frame_ + 32);
    s64& v15 = *reinterpret_cast<s64*>(frame_ + 40);
    f64& v16 = *reinterpret_cast<f64*>(frame_ + 48);
    s32& v18 = *reinterpret_cast<s32*>(frame_ + 60);
    f64& v19 = *reinterpret_cast<f64*>(frame_ + 64);
    s32& v21 = *reinterpret_cast<s32*>(frame_ + 76);
    f64& v22 = *reinterpret_cast<f64*>(frame_ + 80);
    s32& v24 = *reinterpret_cast<s32*>(frame_ + 92);
    s32 result = 0;
    f32* v3 = nullptr;
    u32* v4 = nullptr;
    s32 v5 = 0;
    u32 v6 = 0;
    f64 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    u32 v11 = 0;

  v3 = P(t->at<u32>(200));
  result = (s32)&g_frameCount;
  if ( g_pauseCount )
    goto LABEL_12;
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803C73A8))), t->at<u16>(40)));
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x803C73A8))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x803C73A8))) + 4 * (5 * t->at<s16>(496) + 3))), P(&t->at<u8>(284)));
      if ( v3 )
      {
        unit_matrix(P(&t->at<u8>(136)));
        t->at<u32>(184) = P(&t->at<u8>(136));
        t->at<f32>(44) = mem<f32>(v3);
        t->at<f32>(48) = mem<f32>(v3 + (1));
        t->at<f32>(52) = mem<f32>(v3 + (2));
      }
      ++t->at<u8>(24);
    }
    goto LABEL_12;
  }
  do_seq2(P(&t->at<u8>(260)));
  do_seq2(P(&t->at<u8>(284)));
  if ( !t->at<u16>(266) )
  {
    t->at<f32>(64) = t->at<f32>(64) + t->at<f32>(72);
    t->at<f32>(68) = t->at<f32>(68) + t->at<f32>(76);
LABEL_12:
    if ( t->at<u8>(24) )
    {
      set_vector3d(P(v12), t->at<f32>(44), t->at<f32>(48), t->at<f32>(52));
      rot_trans_vect(P(v12), P(&t->at<u8>(216)), P(t->at<u32>(184)));
      unit_matrix(P(&t->at<u8>(88)));
      v5 = t->at<s16>(276);
      v6 = t->at<s16>(274) ^ 0x80000000;
      v13 = t->at<s16>(272) ^ 0x80000000;
      v7 = t->at<f32>(60);
      v14 = (u32)(v6);
      v15 = (u32)(v5 ^ 0x80000000);
      scale_matrix( (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v13)) ^ 0x80000000)) * (f32)v7) / 100.0f), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v14)) ^ 0x80000000)) * (f32)v7) / 100.0f), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v15)) ^ 0x80000000)) * (f32)v7) / 100.0f), P(&t->at<u8>(88)));
      v8 = t->at<s16>(296);
      v16 = v8 ^ 0x80000000;
      v18 = (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v16)) ^ 0x80000000)) / 10.0f)) / 360.0);
      rot_x_matrix(v18, P(&t->at<u8>(88)));
      v9 = t->at<s16>(298);
      v19 = v9 ^ 0x80000000;
      v21 = (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v19)) ^ 0x80000000)) / 10.0f)) / 360.0);
      rot_y_matrix(v21, P(&t->at<u8>(88)));
      v10 = t->at<s16>(300);
      v22 = v10 ^ 0x80000000;
      v24 = (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v22)) ^ 0x80000000)) / 10.0f)) / 360.0);
      rot_z_matrix(v24, P(&t->at<u8>(88)));
      scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
      trans_matrix(t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), P(&t->at<u8>(88)));
      trans_matrix( (f32)(-1000.0f * mem<f32>(&G<s32>(0x804A40A8))), (f32)(-1000.0f * mem<f32>(&G<s32>(0x804A40B8))), (f32)(-1000.0f * mem<f32>(&G<s32>(0x804A40C8))), P(&t->at<u8>(88)));
      v11 = set_rgba(mem<u32>((u32)((gc<u8>(0x803C73A8))) + 4 * (5 * t->at<s16>(496) + 1)), t->at<u16>(278));
      { disp_mdl2_custom2( P(&t->at<u8>(88)), mem<u16>((u32)((gc<u8>(0x803C73A8))) + 2 * (10 * t->at<s16>(496) + 1)), 0, v11, 3, t->at<f32>(64), t->at<f32>(68), 0); return; }
    }
    return;
  }
  v4 = P(t->at<u32>(196));
  if ( v4 )
    mem<u32>(v4) = 0;
  return kill_task(P(t));
}

// 801C8AD4 eparts445_move__FP7task_st
void eparts445_move(task_st* t) {
    s32 result = 0;
    f32* v3 = nullptr;
    s32 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    u32* v10 = nullptr;
    u32 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;

  v3 = P(t->at<u32>(200));
  result = (s32)&g_frameCount;
  if ( g_pauseCount )
    goto LABEL_15;
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803C73A8))), t->at<u16>(40)));
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x803C73A8))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x803C73A8))) + 4 * (5 * t->at<s16>(496) + 3))), P(&t->at<u8>(284)));
      ++t->at<u8>(24);
      v4 = t->at<s16>(40);
      if ( v4 == 997 )
      {
        v5 = 0.1f;
        t->at<f32>(72) = 0.0f;
        t->at<f32>(76) = v5;
      }
      else if ( v4 == 998 )
      {
        v6 = 0.05f;
        t->at<f32>(72) = 0.0f;
        t->at<f32>(76) = v6;
      }
      if ( v3 )
      {
        v7 = 0.0f;
        t->at<f32>(228) = 200.0f;
        v8 = 9.0f;
        t->at<f32>(232) = v7;
        v9 = -1000.0f;
        t->at<f32>(236) = v7;
        t->at<f32>(44) = ppc_fnmsubs((f32)v8, t->at<f32>(228), mem<f32>(v3));
        t->at<f32>(48) = v9;
        t->at<f32>(52) = mem<f32>(v3 + (2));
      }
    }
    goto LABEL_15;
  }
  do_seq2(P(&t->at<u8>(260)));
  do_seq2(P(&t->at<u8>(284)));
  if ( !t->at<u16>(266) )
  {
    t->at<f32>(64) = t->at<f32>(64) + t->at<f32>(72);
    t->at<f32>(68) = t->at<f32>(68) + t->at<f32>(76);
    t->at<f32>(44) = t->at<f32>(44) + t->at<f32>(228);
    t->at<f32>(48) = t->at<f32>(48) + t->at<f32>(232);
    t->at<f32>(52) = t->at<f32>(52) + t->at<f32>(236);
LABEL_15:
    if ( t->at<u8>(24) )
    {
      unit_matrix(P(&t->at<u8>(88)));
      v12 = t->at<s16>(272) ^ 0x80000000;
      scale_matrix( (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v12)) ^ 0x80000000)) * t->at<f32>(60)) / 100.0f), (f32)((f32)((f32)((f64)(s32)(t->at<s16>(274))) * t->at<f32>(60)) / 100.0f), (f32)((f32)((f32)((f64)(s32)(t->at<s16>(276))) * t->at<f32>(60)) / 100.0f), P(&t->at<u8>(88)));
      v13 = t->at<s16>(296) ^ 0x80000000;
      rot_x_matrix( (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v13)) ^ 0x80000000)) / 10.0f)) / 360.0), P(&t->at<u8>(88)));
      v14 = t->at<s16>(298) ^ 0x80000000;
      rot_y_matrix( (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v14)) ^ 0x80000000)) / 10.0f)) / 360.0), P(&t->at<u8>(88)));
      v15 = t->at<s16>(300) ^ 0x80000000;
      rot_z_matrix( (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v15)) ^ 0x80000000)) / 10.0f)) / 360.0), P(&t->at<u8>(88)));
      rot_y_matrix(-16384, P(&t->at<u8>(88)));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
      scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
      v11 = set_rgba(mem<u32>((u32)((gc<u8>(0x803C73A8))) + 4 * (5 * t->at<s16>(496) + 1)), t->at<u16>(278));
      { disp_mdl2_custom( P(&t->at<u8>(88)), mem<u16>((u32)((gc<u8>(0x803C73A8))) + 2 * (10 * t->at<s16>(496) + 1)), 0, v11, 3, t->at<f32>(64), t->at<f32>(68), 0); return; }
    }
    return;
  }
  v10 = P(t->at<u32>(196));
  if ( v10 )
    mem<u32>(v10) = 0;
  return kill_task(P(t));
}

// 801C8EA0 eparts431_move__FP7task_st
void eparts431_move(task_st* t) {
    alignas(8) u8 frame_[272] = {};  // original stack layout
    f64& v28 = *reinterpret_cast<f64*>(frame_ + 168);
    f64& v29 = *reinterpret_cast<f64*>(frame_ + 176);
    f64& v30 = *reinterpret_cast<f64*>(frame_ + 184);
    f64& v31 = *reinterpret_cast<f64*>(frame_ + 192);
    f64& v32 = *reinterpret_cast<f64*>(frame_ + 200);
    f64& v33 = *reinterpret_cast<f64*>(frame_ + 208);
    f64& v34 = *reinterpret_cast<f64*>(frame_ + 216);
    f64& v35 = *reinterpret_cast<f64*>(frame_ + 224);
    f64& v36 = *reinterpret_cast<f64*>(frame_ + 232);
    f64& v37 = *reinterpret_cast<f64*>(frame_ + 240);
    f64& v38 = *reinterpret_cast<f64*>(frame_ + 248);
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v18 = 0;
    f64 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;
    s32 v22 = 0;
    f64 v23 = 0;
    f64 v24 = 0;
    f64 v25 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = mem<u32>(a1 + 200);
  if ( !mem<u8>(a1 + 24) )
  {
    v3 = mem<s16>(a1 + 40);
    if ( v3 >= 999 )
    {
      if ( v3 < 1007 && v2 )
      {
        unit_matrix(P(a1 + 136));
        t->at<u32>(184) = P(&t->at<u8>(136));
        t->at<f32>(44) = t->at<f32>(44) + mem<f32>(v2);
        t->at<f32>(48) = t->at<f32>(48) + mem<f32>(v2 + 4);
        t->at<f32>(52) = t->at<f32>(52) + mem<f32>(v2 + 8);
      }
    }
    else if ( v3 < 995 && v3 >= 981 && v2 )
    {
      v4 = mem<u32>(v2 + 12);
      v5 = mem<u32>(v4 + 4);
      t->at<u32>(136) = P(mem<u32>(v4));
      t->at<u32>(140) = P(v5);
      v6 = mem<u32>(v4 + 12);
      t->at<u32>(144) = P(mem<u32>(v4 + 8));
      t->at<u32>(148) = P(v6);
      v7 = mem<u32>(v4 + 20);
      t->at<u32>(152) = P(mem<u32>(v4 + 16));
      t->at<u32>(156) = P(v7);
      v8 = mem<u32>(v4 + 28);
      t->at<u32>(160) = P(mem<u32>(v4 + 24));
      t->at<u32>(164) = P(v8);
      v9 = mem<u32>(v4 + 36);
      t->at<u32>(168) = P(mem<u32>(v4 + 32));
      t->at<u32>(172) = P(v9);
      a1 = P(mem<u32>(v4 + 44));
      t->at<u32>(176) = P(mem<u32>(v4 + 40));
      t->at<u32>(180) = P(a1);
      t->at<u32>(184) = P(&t->at<u8>(136));
    }
  }
  v10 = t->at<s16>(40);
  if ( v10 >= 995 )
  {
    if ( v10 == 1006 )
    {
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 1.0f;
        t->at<u32>(484) = 20;
        t->at<u32>(480) = -1;
        t->at<u32>(476) = 255;
        t->at<u32>(472) = 255;
        t->at<u32>(468) = 255;
      }
      { sp3d_type01_move(P(t), P((gc<u8>(0x803C73A8)))); return; }
    }
    else if ( v10 < 1006 && v10 >= 999 )
    {
      t->at<u16>(42) |= 1u;
      { mdl_type01_move(P(t), P((gc<u8>(0x803C73A8)))); return; }
    }
  }
  else if ( v10 >= 985 )
  {
    if ( v10 >= 988 )
    {
      if ( !t->at<u8>(24) )
      {
        v18 = t->at<s16>(40);
        v19 = 100.0f;
        v20 = mem<s16>(gc<u8>(0x80273604) + 1 * (22 * v18 - 21732));
        v28 = v20 ^ 0x80000000;
        t->at<f32>(488) = (f64)(s32)(((u32)(s64)(v28)) ^ 0x80000000);
        v21 = t->at<s16>(40);
        v29 = mem<s16>(gc<u8>(0x80273604) + 1 * (22 * v21 - 21730)) ^ 0x80000000;
        t->at<f32>(484) = (f64)(s32)(((u32)(s64)(v29)) ^ 0x80000000);
        v30 = mem<s16>(gc<u8>(0x80273604) + 1 * (22 * t->at<s16>(40) - 21728)) ^ 0x80000000;
        t->at<f32>(480) = (f64)(s32)(((u32)(s64)(v30)) ^ 0x80000000);
        v31 = mem<s16>(gc<u8>(0x80273604) + 1 * (22 * t->at<s16>(40) - 21726)) ^ 0x80000000;
        t->at<f32>(476) = (f64)(s32)(((u32)(s64)(v31)) ^ 0x80000000);
        v32 = mem<s16>(gc<u8>(0x80273604) + 1 * (22 * t->at<s16>(40) - 21724)) ^ 0x80000000;
        t->at<f32>(472) = (f64)(s32)(((u32)(s64)(v32)) ^ 0x80000000);
        v33 = mem<s16>(gc<u8>(0x80273604) + 1 * (22 * t->at<s16>(40) - 21722)) ^ 0x80000000;
        t->at<f32>(468) = (f64)(s32)(((u32)(s64)(v33)) ^ 0x80000000);
        v34 = mem<s16>(gc<u8>(0x80273604) + 1 * (22 * t->at<s16>(40) - 21720)) ^ 0x80000000;
        t->at<f32>(72) = (f32)((f64)(s32)(((u32)(s64)(v34)) ^ 0x80000000)) / (f32)v19;
        v35 = mem<s16>(gc<u8>(0x80273604) + 1 * (22 * t->at<s16>(40) - 21718)) ^ 0x80000000;
        t->at<f32>(76) = (f32)((f64)(s32)(((u32)(s64)(v35)) ^ 0x80000000)) / (f32)v19;
        v22 = t->at<s16>(40);
        v23 = t->at<f32>(44);
        v36 = mem<s16>(gc<u8>(0x80273604) + 1 * (22 * v22 - 21716)) ^ 0x80000000;
        t->at<f32>(44) = (f32)v23 + (f32)((f64)(s32)(((u32)(s64)(v36)) ^ 0x80000000));
        v24 = t->at<f32>(48);
        v37 = mem<s16>(gc<u8>(0x80273604) + 1 * (22 * t->at<s16>(40) - 21714)) ^ 0x80000000;
        t->at<f32>(48) = (f32)v24 + (f32)((f64)(s32)(((u32)(s64)(v37)) ^ 0x80000000));
        v25 = t->at<f32>(52);
        v38 = mem<s16>(gc<u8>(0x80273604) + 1 * (22 * t->at<s16>(40) - 21712)) ^ 0x80000000;
        t->at<f32>(52) = (f32)v25 + (f32)((f64)(s32)(((u32)(s64)(v38)) ^ 0x80000000));
      }
      { mdl_type05_move(P(t), P((gc<u8>(0x803C73A8)))); return; }
    }
    else
    {
      { mdl_type01_move(P(t), P((gc<u8>(0x803C73A8)))); return; }
    }
  }
  else if ( v10 >= 981 )
  {
    { mdl_type03_move(P(t), P((gc<u8>(0x803C73A8)))); return; }
  }
  return;
}

// 801C9300 effect083_move__FP7task_st
void effect083_move(task_st* t) {
    alignas(8) u8 frame_[160] = {};  // original stack layout
    f32& v14 = *reinterpret_cast<f32*>(frame_ + 8);
    f32& v15 = *reinterpret_cast<f32*>(frame_ + 12);
    f32& v16 = *reinterpret_cast<f32*>(frame_ + 16);
    f32& v17 = *reinterpret_cast<f32*>(frame_ + 20);
    f32& v18 = *reinterpret_cast<f32*>(frame_ + 24);
    f32& v19 = *reinterpret_cast<f32*>(frame_ + 28);
    s32& v20 = *reinterpret_cast<s32*>(frame_ + 32);
    s32& v21 = *reinterpret_cast<s32*>(frame_ + 36);
    s32& v22 = *reinterpret_cast<s32*>(frame_ + 40);
    f32& v23 = *reinterpret_cast<f32*>(frame_ + 44);
    f32& v24 = *reinterpret_cast<f32*>(frame_ + 48);
    f32& v25 = *reinterpret_cast<f32*>(frame_ + 52);
    s32& v26 = *reinterpret_cast<s32*>(frame_ + 56);
    s32& v27 = *reinterpret_cast<s32*>(frame_ + 60);
    s32& v28 = *reinterpret_cast<s32*>(frame_ + 64);
    f32& v29 = *reinterpret_cast<f32*>(frame_ + 68);
    f32& v30 = *reinterpret_cast<f32*>(frame_ + 72);
    f32& v31 = *reinterpret_cast<f32*>(frame_ + 76);
    f32 (&v32)[4] = *reinterpret_cast<f32 (*)[4]>(frame_ + 80);
    s64& v33 = *reinterpret_cast<s64*>(frame_ + 96);
    s64& v34 = *reinterpret_cast<s64*>(frame_ + 104);
    s64& v35 = *reinterpret_cast<s64*>(frame_ + 112);
    f64& v36 = *reinterpret_cast<f64*>(frame_ + 120);
    s32 result = 0;
    u32* v3 = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    u32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    u32 v10 = 0;
    s32 v11 = 0;
    f64 v12 = 0;
    u8* v13 = nullptr;

  v3 = P(t->at<u32>(200));
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      if ( v3 )
      {
        v4 = t->at<s16>(268);
        if ( v4 >= 132 )
        {
          v33 = (v4 - 132) ^ 0x80000000;
          v29 = mem<f32>(gc<u8>(0x802735D8));
          v30 = mem<f32>(gc<u8>(0x802735DC));
          v31 = mem<f32>(gc<u8>(0x802735E0));
          v26 = mem<s32>(gc<u8>(0x802735E4));
          v27 = mem<s32>(gc<u8>(0x802735E8));
          v28 = mem<s32>(gc<u8>(0x802735EC));
          v23 = mem<f32>(gc<u8>(0x802735F0));
          v24 = mem<f32>(gc<u8>(0x802735F4));
          v25 = mem<f32>(gc<u8>(0x802735F8));
          v20 = mem<s32>(gc<u8>(0x802735FC));
          v21 = mem<s32>(gc<u8>(0x80273600));
          v22 = mem<s32>(gc<u8>(0x80273604));
          v14 = ppc_fmadds((f32)((f32)((f64)(s32)(((u32)(s64)(v33)) ^ 0x80000000)) / 48.0f), (f32)(mem<f32>(gc<u8>(0x802735E4)) - v29), v29);
          v15 = ppc_fmadds((f32)((f32)((f64)(s32)(((u32)(s64)(v33)) ^ 0x80000000)) / 48.0f), (f32)(mem<f32>(gc<u8>(0x802735E8)) - v30), v30);
          v16 = ppc_fmadds((f32)((f32)((f64)(s32)(((u32)(s64)(v33)) ^ 0x80000000)) / 48.0f), (f32)(mem<f32>(gc<u8>(0x802735EC)) - v31), v31);
          v17 = ppc_fmadds((f32)((f32)((f64)(s32)(((u32)(s64)(v33)) ^ 0x80000000)) / 48.0f), (f32)(mem<f32>(gc<u8>(0x802735FC)) - v23), v23);
          v18 = ppc_fmadds((f32)((f32)((f64)(s32)(((u32)(s64)(v33)) ^ 0x80000000)) / 48.0f), (f32)(mem<f32>(gc<u8>(0x80273600)) - v24), v24);
          v19 = ppc_fmadds((f32)((f32)((f64)(s32)(((u32)(s64)(v33)) ^ 0x80000000)) / 48.0f), (f32)(mem<f32>(gc<u8>(0x80273604)) - v25), v25);
          rot_trans_vect(P((u8*)&v14), P((u8*)&v14), P(mem<u32>(v3 + (3))));
          unit_matrix(P(&t->at<u8>(88)));
          trans_matrix(v14, v15, v16, P(&t->at<u8>(88)));
          rot_trans_vect(P((u8*)&v17), P((u8*)&v17), P(mem<u32>(v3 + (3))));
          unit_matrix(P(&t->at<u8>(136)));
          trans_matrix(v17, v18, v19, P(&t->at<u8>(136)));
        }
      }
    }
    else if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803C5BD8))), P(&t->at<u8>(260)));
      t->at<u32>(32) = 0;
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( result == 32 )
        {
          v5 = t->at<s16>(282);
          if ( (u16)v5 )
          {
            if ( v5 == 1 )
            {
              v35 = t->at<s16>(278) ^ 0x80000000;
              result = make_efc( 32, P((s32)(&t->at<u8>(88))), 0, 0, P((s32)t), 0.0f, 0.0f, 0.0f, (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v35)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)));
            }
            else if ( v5 == 2 )
            {
              v35 = t->at<s16>(278) ^ 0x80000000;
              result = make_efc( 32, P((s32)(&t->at<u8>(136))), 0, 0, P((s32)t), 0.0f, 0.0f, 0.0f, (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v35)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)));
            }
          }
          else
          {
            if ( v3 )
            {
              v6 = t->at<s16>(276);
              v7 = t->at<s16>(274) ^ 0x80000000;
              v33 = t->at<s16>(272) ^ 0x80000000;
              v34 = (u32)(v7);
              v35 = (u32)(v6 ^ 0x80000000);
              set_vector3d( P((u8*)v32), (f32)((f64)(s32)(((u32)(s64)(v33)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v34)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v35)) ^ 0x80000000)));
              rot_trans_vect(P((u8*)v32), P((u8*)v32), P(mem<u32>(v3 + (3))));
              unit_matrix(P(&t->at<u8>(88)));
              trans_matrix(v32[0], v32[1], v32[2], P(&t->at<u8>(88)));
            }
            v35 = t->at<s16>(278) ^ 0x80000000;
            result = make_efc( t->at<s16>(270), P((s32)(&t->at<u8>(88))), 0, 0, P((s32)t), 0.0f, 0.0f, 0.0f, (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v35)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)));
          }
        }
        else
        {
          v8 = t->at<s16>(272);
          v9 = t->at<s16>(274);
          v36 = t->at<s16>(278) ^ 0x80000000;
          v10 = v9 ^ 0x80000000;
          v11 = t->at<s16>(276);
          v35 = v8 ^ 0x80000000;
          v12 = t->at<f32>(56);
          v13 = P(t->at<u32>(184));
          v34 = (u32)(v10);
          v33 = (u32)(v11 ^ 0x80000000);
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v35)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v34)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v33)) ^ 0x80000000)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v36)) ^ 0x80000000)) / 100.0f) * (f32)v12), P(v13), nullptr, P(v3), P(t));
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

// 801C9778 eparts457_move__FP7task_st
void eparts457_move(task_st* t) {
    s32 v1 = 0;

  v1 = t->at<s16>(40);
  if ( v1 == 1008 )
  {
    t->at<f32>(76) = 0.04f;
    { mdl_type01_move(P(t), P((gc<u8>(0x803C77E0)))); return; }
  }
  else if ( v1 >= 1008 )
  {
    if ( v1 < 1011 )
      { mdl_type01_move(P(t), P((gc<u8>(0x803C77E0)))); return; }
  }
  else if ( v1 >= 1007 )
  {
    t->at<f32>(76) = 0.05f;
    { mdl_type01_move(P(t), P((gc<u8>(0x803C77E0)))); return; }
  }
  return;
}

// 801C97F8 effect084_move__FP7task_st
void effect084_move(task_st* t) {
    alignas(8) u8 frame_[168] = {};  // original stack layout
    f32 (&v32)[3] = *reinterpret_cast<f32 (*)[3]>(frame_ + 8);
    VECTOR3D (&v33)[12] = *reinterpret_cast<VECTOR3D (*)[12]>(frame_ + 20);
    f64& v34 = *reinterpret_cast<f64*>(frame_ + 32);
    s64& v35 = *reinterpret_cast<s64*>(frame_ + 40);
    s64& v36 = *reinterpret_cast<s64*>(frame_ + 48);
    f64& v37 = *reinterpret_cast<f64*>(frame_ + 56);
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s16 v12 = 0;
    s16 v13 = 0;
    f64 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    u32 v18 = 0;
    f64 v19 = 0;
    u32* v20 = nullptr;
    s32 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    u32 v24 = 0;
    s32 v25 = 0;
    s32 v26 = 0;
    s16 v27 = 0;
    s32 v28 = 0;
    s32 v29 = 0;
    f64 v30 = 0;
    u8* v31 = nullptr;

  v3 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      ++t->at<u32>(36);
      v10 = t->at<u32>(32);
      t->at<u32>(32) = P(v10 + 1);
      if ( v10 > 1 )
      {
        v11 = t->at<u32>(36);
        if ( v11 > 30 && v11 < 75 )
        {
          t->at<u32>(32) = 0;
          v12 = game_rand();
          v13 = t->at<u16>(248);
          v15 = 100.0f;
          t->at<u16>(248) = P(v12 % 15 + v13 + 100);
          v16 = t->at<s16>(272);
          v17 = t->at<s16>(274);
          v37 = t->at<s16>(278) ^ 0x80000000;
          v18 = t->at<s16>(276) ^ 0x80000000;
          v34 = v16 ^ 0x80000000;
          v19 = t->at<f32>(56);
          v36 = v18;
          v35 = v17 ^ 0x80000000;
          make_eparts( 1011, (f32)((f64)(s32)(((u32)(s64)(v34)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v35)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v36)) ^ 0x80000000)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v37)) ^ 0x80000000)) / (f32)v15) * (f32)v19), P(&t->at<u8>(88)), nullptr, nullptr, P(t));
        }
      }
    }
    else if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803C75B0))), P(&t->at<u8>(260)));
      if ( (t->at<u16>(42) & 0x40) != 0 )
      {
        v4 = t->at<u32>(140);
        t->at<u32>(88) = P(t->at<u32>(136));
        t->at<u32>(92) = P(v4);
        v5 = t->at<u32>(148);
        t->at<u32>(96) = P(t->at<u32>(144));
        t->at<u32>(100) = P(v5);
        v6 = t->at<u32>(156);
        t->at<u32>(104) = P(t->at<u32>(152));
        t->at<u32>(108) = P(v6);
        v7 = t->at<u32>(164);
        t->at<u32>(112) = P(t->at<u32>(160));
        t->at<u32>(116) = P(v7);
        v8 = t->at<u32>(172);
        t->at<u32>(120) = P(t->at<u32>(168));
        t->at<u32>(124) = P(v8);
        v9 = t->at<u32>(180);
        t->at<u32>(128) = P(t->at<u32>(176));
        t->at<u32>(132) = P(v9);
      }
      else
      {
        if ( v3 )
          t->at<f32>(56) = t->at<f32>(56) * mem<f32>(gc<u8>(0x8037C4D4) + 4 * (7 * (s16)get_efc_setpos_no(mem<u16>(v3 + 184)) + 6));
        unit_matrix(P(&t->at<u8>(88)));
        trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
      }
      t->at<u32>(36) = 0;
      t->at<u16>(248) = P((s16)game_rand() % 90);
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      v21 = t->at<s16>(270);
      if ( (v21 & 0x8000u) == 0 )
      {
        v22 = t->at<s16>(282);
        if ( (u16)v22 )
        {
          if ( v22 == 16 )
          {
            Se_On(0, v21, 0);
          }
          else
          {
            v26 = t->at<s16>(272);
            v27 = t->at<u16>(270);
            v28 = t->at<s16>(274);
            v34 = t->at<s16>(278) ^ 0x80000000;
            v29 = t->at<s16>(276);
            v37 = v26 ^ 0x80000000;
            v30 = t->at<f32>(56);
            v31 = P(t->at<u32>(200));
            v36 = v28 ^ 0x80000000;
            v35 = (u32)(v29 ^ 0x80000000);
            make_eparts( v27, (f32)((f64)(s32)(((u32)(s64)(v37)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v36)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v35)) ^ 0x80000000)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v34)) ^ 0x80000000)) / 100.0f) * (f32)v30), P(&t->at<u8>(88)), nullptr, P(v31), P(t));
          }
        }
        else
        {
          unit_matrix(P(&t->at<u8>(88)));
          v23 = t->at<s16>(276);
          v24 = t->at<s16>(274) ^ 0x80000000;
          v37 = t->at<s16>(272) ^ 0x80000000;
          v36 = (u32)(v24);
          v35 = (u32)(v23 ^ 0x80000000);
          trans_matrix( (f32)((f64)(s32)(((u32)(s64)(v37)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v36)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v35)) ^ 0x80000000)), P(&t->at<u8>(88)));
          scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
          mul_matrix(P(&t->at<u8>(88)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
          unit_vector3d(P(v33));
          rot_trans_vect(P(v33), P((u8*)v32), P(&t->at<u8>(88)));
          v25 = t->at<s16>(278);
          v34 = v25 ^ 0x80000000;
          make_eparts( t->at<u16>(270), v32[0], v32[1], v32[2], (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v34)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), nullptr, nullptr, P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    v20 = P(t->at<u32>(196));
    if ( v20 )
      mem<u32>(v20) = 1;
    return kill_task(P(t));
  }
  return;
}

// 801C9C74 effect085_move__FP7task_st
void effect085_move(task_st* t) {
    alignas(8) u8 frame_[2720] = {};  // original stack layout
    f32 (&v17)[3] = *reinterpret_cast<f32 (*)[3]>(frame_ + 8);
    f32 (&v18)[3] = *reinterpret_cast<f32 (*)[3]>(frame_ + 20);
    MATRIX (&v19)[56] = *reinterpret_cast<MATRIX (*)[56]>(frame_ + 32);
    s32 result = 0;
    s32 v6 = 0;
    f32* v7 = nullptr;
    f32* v8 = nullptr;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    u32* v13 = nullptr;

  v6 = t->at<u32>(200);
  v7 = P(&t->at<u8>(332));
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) != 1 )
    {
      if ( t->at<u8>(24) )
        goto LABEL_6;
      set_seq3(P((gc<u8>(0x803C7830))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
      v8 = P(mem<u32>(v6 + 12));
      v9 = (f32)(mem<f32>(v6 + 4) - mem<f32>(v8 + (7)));
      v10 = (f32)(mem<f32>(v6) - mem<f32>(v8 + (3)));
      v11 = (f32)(mem<f32>(v6 + 8) - mem<f32>(v8 + (11)));
      v12 = get_sqrt((f32)ppc_fmadds((f32)v11, (f32)v11, (f32)ppc_fmadds((f32)v10, (f32)v10, (f32)((f32)v9 * (f32)v9))));
      t->at<f32>(228) = (f32)v10 / (f32)v12;
      t->at<f32>(232) = (f32)v9 / (f32)v12;
      t->at<f32>(236) = (f32)v11 / (f32)v12;
    }
    mul_matrix(P(mem<u32>(v6 + 12)), P((u8*)(mem<u32>(v6 + 48) + 4728)), P(v19));
    rot_trans_vect(P((gc<u8>(0x803C7880))), P((u8*)v18), P(v19));
    mem<f32>(v7) = v18[0];
    mem<f32>(v7 + (1)) = v18[1];
    mem<f32>(v7 + (2)) = v18[2];
    mul_matrix(P(mem<u32>(v6 + 12)), P((u8*)(mem<u32>(v6 + 48) + 4776)), P(v19));
    rot_trans_vect(P((gc<u8>(0x803C788C))), P((u8*)v17), P(v19));
    mem<f32>(v7 + (3)) = v17[0];
    mem<f32>(v7 + (4)) = v17[1];
    mem<f32>(v7 + (5)) = v17[2];
LABEL_6:
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( result == 85 )
        {
          if ( t->at<u16>(282) )
          {
            mem<s32>(gc<u8>(0x803C7938)) = P(mem<u32>(v6 + 164) + t->at<u32>(356));
            mem<s32>(gc<u8>(0x803C791C)) = P((s32)(v7 + 3));
            mem<s32>(gc<u8>(0x803C7920)) = P((s32)(v7 + 4));
            mem<s32>(gc<u8>(0x803C7924)) = P((s32)(v7 + 5));
            mem<f32>(gc<u8>(0x803C7928)) = ppc_fmadds(10000.0f, t->at<f32>(228), mem<f32>(v6));
            mem<f32>(gc<u8>(0x803C792C)) = mem<f32>(v6 + 4);
            mem<f32>(gc<u8>(0x803C7930)) = ppc_fmadds(10000.0f, t->at<f32>(236), mem<f32>(v6 + 8));
            result = make_laser(85, P((u8*)(gc<u8>(0x803C791C))), P(t));
          }
          else
          {
            mem<s32>(gc<u8>(0x803C7918)) = P(mem<u32>(v6 + 164));
            mem<s32>(gc<u8>(0x803C78FC)) = P((s32)v7);
            mem<s32>(gc<u8>(0x803C7900)) = P((s32)(v7 + 1));
            mem<s32>(gc<u8>(0x803C7904)) = P((s32)(v7 + 2));
            mem<f32>(gc<u8>(0x803C7908)) = ppc_fmadds(10000.0f, t->at<f32>(228), mem<f32>(v6));
            mem<f32>(gc<u8>(0x803C790C)) = mem<f32>(v6 + 4);
            mem<f32>(gc<u8>(0x803C7910)) = ppc_fmadds(10000.0f, t->at<f32>(236), mem<f32>(v6 + 8));
            result = make_laser(85, P((u8*)(gc<u8>(0x803C78FC))), P(t));
            t->at<u32>(356) = P(result);
          }
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        goto LABEL_17;
    }
    v13 = P(t->at<u32>(196));
    if ( v13 )
      mem<u32>(v13) = 1;
    kill_task(P(t));
  }
LABEL_17:
  return;
}

// 801C9F28 eparts463_move__FP7task_st
void eparts463_move(task_st* t) {
  { mdl_type01_move(P(t), P((gc<u8>(0x803C7DE0)))); return; }
}

// 801C9F50 effect086_move__FP7task_st
void effect086_move(task_st* t) {
    alignas(8) u8 frame_[168] = {};  // original stack layout
    f32 (&v19)[3] = *reinterpret_cast<f32 (*)[3]>(frame_ + 8);
    VECTOR3D (&v20)[12] = *reinterpret_cast<VECTOR3D (*)[12]>(frame_ + 20);
    f64& v21 = *reinterpret_cast<f64*>(frame_ + 32);
    s64& v22 = *reinterpret_cast<s64*>(frame_ + 40);
    s64& v23 = *reinterpret_cast<s64*>(frame_ + 48);
    f64& v24 = *reinterpret_cast<f64*>(frame_ + 56);
    s32 result = 0;
    f32* v3 = nullptr;
    u32* v4 = nullptr;
    s32 v5 = 0;
    u32 v6 = 0;
    s32 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    u32 v14 = 0;
    s32 v15 = 0;
    f64 v16 = 0;
    f64 v17 = 0;
    f64 v18 = 0;

  v3 = P(t->at<u32>(200));
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803C7940))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      if ( t->at<s16>(270) >= 0 )
      {
        if ( t->at<u16>(282) )
        {
          unit_vector3d(P(&t->at<u8>(216)));
          rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(t->at<u32>(184)));
          t->at<f32>(216) = t->at<f32>(216) - mem<f32>(v3);
          t->at<f32>(224) = t->at<f32>(224) - mem<f32>(v3 + (2));
          v8 = get_sqrt((f32)((f32)(t->at<f32>(216) * t->at<f32>(216)) + (f32)(t->at<f32>(224) * t->at<f32>(224))));
          t->at<f32>(256) = v8;
          v9 = (f32)(t->at<f32>(256) / 6000.0f);
          v11 = 100.0f;
          t->at<f32>(256) = 1.2f * (f32)v9;
          v12 = t->at<s16>(276);
          v13 = t->at<s16>(272);
          v21 = t->at<s16>(278) ^ 0x80000000;
          v14 = v12 ^ 0x80000000;
          v15 = t->at<s16>(274);
          v22 = v14;
          v16 = t->at<f32>(256);
          v24 = v13 ^ 0x80000000;
          v17 = (f32)((f32)((f64)(s32)(((u32)(s64)(v21)) ^ 0x80000000)) / (f32)v11);
          v18 = t->at<f32>(56);
          v23 = v15 ^ 0x80000000;
          make_eparts( t->at<u16>(270), (f32)((f64)(s32)(((u32)(s64)(v24)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v23)) ^ 0x80000000)), (f32)((f32)((f64)(s32)(((u32)(s64)(v22)) ^ 0x80000000)) * (f32)v16), (f32)((f32)v17 * (f32)v18), P(t->at<u32>(184)), nullptr, P(t->at<u32>(200)), P(t));
        }
        else
        {
          unit_matrix(P(&t->at<u8>(88)));
          v5 = t->at<s16>(276);
          v6 = t->at<s16>(274) ^ 0x80000000;
          v21 = t->at<s16>(272) ^ 0x80000000;
          v22 = (u32)(v6);
          v23 = (u32)(v5 ^ 0x80000000);
          trans_matrix( (f32)((f64)(s32)(((u32)(s64)(v21)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v22)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v23)) ^ 0x80000000)), P(&t->at<u8>(88)));
          scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
          mul_matrix(P(t->at<u32>(184)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
          unit_vector3d(P(v20));
          rot_trans_vect(P(v20), P((u8*)v19), P(&t->at<u8>(88)));
          v7 = t->at<s16>(278);
          v24 = v7 ^ 0x80000000;
          make_eparts( t->at<u16>(270), v19[0], v19[1], v19[2], (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v24)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), nullptr, nullptr, P(t->at<u32>(200)), P(t));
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

// 801CA21C eparts481_move__FP7task_st
void eparts481_move(task_st* t) {
    s32 v1 = 0;
    f64 v2 = 0;
    f64 v3 = 0;

  v1 = t->at<s16>(40);
  if ( v1 < 1040 )
  {
    if ( v1 >= 1036 )
      { mdl_type01_move(P(t), P((gc<u8>(0x803C8528)))); return; }
    if ( v1 < 1031 )
      return;
    { mdl_type00_move(P(t), P((gc<u8>(0x803C8528)))); return; }
  }
  if ( v1 == 1043 )
    { mdl_type00_move(P(t), P((gc<u8>(0x803C8528)))); return; }
  if ( v1 < 1043 )
  {
    if ( !t->at<u8>(24) )
    {
      v2 = 0.0f;
      v3 = -5.0f;
      t->at<f32>(488) = 0.0f;
      t->at<f32>(484) = v3;
      t->at<f32>(480) = v2;
      t->at<u32>(80) = 30;
    }
    { mdl_type05_move(P(t), P((gc<u8>(0x803C8528)))); return; }
  }
  return;
}

// 801CA2BC effect087_move__FP7task_st
void effect087_move(task_st* t) {
    s32 result = 0;
    u32* v3 = nullptr;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;

  v3 = P(t->at<u32>(200));
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803C7E98))), P(&t->at<u8>(260)));
      t->at<f32>(60) = 1.2f;
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      if ( t->at<s16>(270) >= 0 )
      {
        unit_matrix(P(&t->at<u8>(88)));
        if ( v3 )
          mul_matrix(P(mem<u32>(v3 + (3))), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
        v6 = t->at<s16>(278) ^ 0x80000000;
        v4 = t->at<s16>(272) ^ 0x80000000;
        v5 = t->at<s16>(274) ^ 0x80000000;
        make_eparts( t->at<u16>(270), (f32)(t->at<f32>(44) + (f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000))), (f32)(t->at<f32>(48) + (f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000))), (f32)(t->at<f32>(52) + (f32)((f64)(s32)(t->at<s16>(276)))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(88)), nullptr, P(v3), P(t));
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    mem<u32>(t->at<u32>(196)) = 0;
    return kill_task(P(t));
  }
  return;
}

// 801CA45C eparts510_move__FP7task_st
void eparts510_move(task_st* t) {
    s32 v1 = 0;

  v1 = t->at<s16>(40);
  if ( v1 < 1069 )
  {
    if ( v1 >= 1067 )
      { mdl_type00_move(P(t), P((gc<u8>(0x803C92F0)))); return; }
    if ( v1 < 1060 )
      return;
    { mdl_type01_move(P(t), P((gc<u8>(0x803C92F0)))); return; }
  }
  if ( v1 < 1072 )
    { mdl_type01_move(P(t), P((gc<u8>(0x803C92F0)))); return; }
  return;
}

// 801CA4BC eparts480_move__FP7task_st
void eparts480_move(task_st* t) {
    f64 v2 = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    s32 v6 = 0;
    u32 v8 = 0;

  if ( t->at<u8>(25) == 1 )
  {
    v6 = t->at<u32>(32) + 1;
    t->at<u32>(32) = P(v6);
    if ( v6 >= 31 )
      return kill_task(P(t));
    t->at<f32>(220) = t->at<f32>(220) + t->at<f32>(232);
  }
  else if ( !t->at<u8>(25) )
  {
    t->at<u16>(496) = P(get_set_no(P((gc<u8>(0x803C92F0))), t->at<u16>(40)));
    v2 = 0.0f;
    v3 = 3500.0f;
    t->at<f32>(52) = 0.0f;
    v4 = -7000.0f;
    t->at<f32>(48) = v2;
    v5 = 290.0f;
    t->at<f32>(44) = v2;
    t->at<f32>(216) = v3;
    t->at<f32>(220) = v4;
    t->at<f32>(224) = v2;
    t->at<f32>(232) = v5;
    t->at<u32>(32) = 0;
    if ( mem<u32>(t->at<u32>(196)) )
      t->at<f32>(216) = t->at<f32>(216) * -1.0f;
    ++t->at<u8>(25);
  }
  unit_matrix(P(&t->at<u8>(136)));
  if ( mem<u32>(t->at<u32>(196)) )
    rot_y_matrix(0x4000, P(&t->at<u8>(136)));
  else
    rot_y_matrix(-16384, P(&t->at<u8>(136)));
  trans_matrix(t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), P(&t->at<u8>(136)));
  v8 = set_rgba(P(mem<u32>(gc<u8>(0x803C92F0) + 1 * (20 * t->at<s16>(496) + 4))), 0);
  { disp_mdl2_custom( P(&t->at<u8>(136)), mem<u16>(gc<u8>(0x803C92F0) + 1 * (20 * t->at<s16>(496) + 2)), 0, v8, 3, 0.0f, 0.0f, 0); return; }
}

// 801CA648 eparts477_move__FP7task_st
void eparts477_move(task_st* t) {
    u8* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    u8* v12 = nullptr;
    f64 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    f64 v17 = 0;

  v2 = P(&t->at<u8>(332));
  v3 = (s8)t->at<u8>(25);
  if ( v3 == 1 )
  {
    v14 = t->at<u32>(32) + 1;
    t->at<u32>(32) = P(v14);
    if ( v14 >= 21 )
    {
      t->at<u32>(32) = 0;
      ++t->at<u8>(25);
      if ( t->at<u16>(40) == 1027 )
        t->at<u16>(334) = 307;
    }
  }
  else if ( v3 >= 1 )
  {
    if ( v3 < 3 )
    {
      if ( t->at<s32>(32) >= 80 )
      {
        t->at<u16>(496) = P(get_set_no(P((gc<u8>(0x803C92F0))), t->at<u16>(40)));
        v17 = (t->at<u32>(32) - 80) ^ 0x80000000;
        t->at<u16>(210) = P((s32)(f32)((f32)(100.0f * (f32)((f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000))) / 80.0f));
        t->at<u16>(496) = P(get_set_no(P(v2), t->at<u16>(40)));
      }
      t->at<f32>(220) = t->at<f32>(220) + 5.0f;
      v15 = t->at<u32>(32) + 1;
      t->at<u32>(32) = P(v15);
      if ( v15 >= 160 )
        return kill_task(P(t));
    }
  }
  else if ( v3 >= 0 )
  {
    v4 = t->at<s16>(40);
    if ( v4 == 1028 )
    {
      v6 = -0.025f;
      t->at<f32>(72) = 0.0f;
      t->at<f32>(76) = v6;
    }
    else if ( v4 >= 1028 )
    {
      if ( v4 < 1030 )
      {
        v7 = -0.02f;
        t->at<f32>(72) = 0.01f;
        t->at<f32>(76) = v7;
      }
    }
    else if ( v4 >= 1027 )
    {
      v5 = -0.05f;
      t->at<f32>(72) = -0.005f;
      t->at<f32>(76) = v5;
    }
    t->at<u32>(192) = P(set_efc_loop(0, 0x80000000));
    t->at<u16>(496) = P(get_set_no(P((gc<u8>(0x803C92F0))), t->at<u16>(40)));
    v8 = 0.0f;
    v9 = 3000.0f;
    v10 = -200.0f;
    v11 = -9000.0f;
    v12 = P((gc<u8>(0x803C92F0) + 1 * (20 * t->at<s16>(496))));
    mem<u16>(v2) = mem<u16>(v12);
    at<u16>(v2, 2) = P(at<u16>(v12, 2));
    at<u32>(v2, 4) = P(at<u32>(v12, 4));
    at<u32>(v2, 8) = P(at<u32>(v12, 8));
    at<u32>(v2, 12) = P(at<u32>(v12, 12));
    at<u32>(v2, 16) = P(at<u32>(v12, 16));
    t->at<u32>(184) = P(&t->at<u8>(136));
    t->at<f32>(52) = v8;
    t->at<f32>(48) = v8;
    t->at<f32>(44) = v8;
    t->at<f32>(216) = v9;
    t->at<f32>(220) = v10;
    t->at<f32>(224) = v11;
    t->at<u32>(32) = 0;
    if ( mem<u32>(t->at<u32>(196)) )
    {
      v13 = -1.0f;
      t->at<f32>(216) = t->at<f32>(216) * -1.0f;
      t->at<f32>(224) = t->at<f32>(224) * (f32)v13;
    }
    ++t->at<u8>(25);
  }
  unit_matrix(P(&t->at<u8>(136)));
  if ( mem<u32>(t->at<u32>(196)) )
    rot_y_matrix(0x8000, P(&t->at<u8>(136)));
  else
    rot_y_matrix(0, P(&t->at<u8>(136)));
  trans_matrix(t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), P(&t->at<u8>(136)));
  { mdl_type01_move(P(t), P(v2)); return; }
}

// 801CA920 eparts475_move__FP7task_st
void eparts475_move(task_st* t) {
    u8* v2 = nullptr;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    u8* v7 = nullptr;
    f64 v8 = 0;
    s32 v9 = 0;

  v2 = P(&t->at<u8>(332));
  if ( t->at<u8>(25) == 1 )
  {
    v9 = t->at<u32>(32) + 1;
    t->at<u32>(32) = P(v9);
    if ( v9 >= 91 )
      return kill_task(P(t));
    t->at<f32>(216) = t->at<f32>(216) + t->at<f32>(228);
  }
  else if ( !t->at<u8>(25) )
  {
    v3 = 0.0f;
    t->at<u32>(184) = P(&t->at<u8>(136));
    v4 = -7500.0f;
    t->at<f32>(52) = v3;
    v5 = 800.0f;
    t->at<f32>(48) = v3;
    v6 = 115.0f;
    t->at<f32>(44) = v3;
    t->at<f32>(216) = v4;
    t->at<f32>(220) = v5;
    t->at<f32>(224) = v3;
    t->at<f32>(228) = v6;
    t->at<u32>(192) = P(set_efc_loop(0, 0x80000000));
    t->at<u16>(496) = P(get_set_no(P((gc<u8>(0x803C92F0))), t->at<u16>(40)));
    v7 = P((gc<u8>(0x803C92F0) + 1 * (20 * t->at<s16>(496))));
    mem<u16>(v2) = mem<u16>(v7);
    at<u16>(v2, 2) = P(at<u16>(v7, 2));
    at<u32>(v2, 4) = P(at<u32>(v7, 4));
    at<u32>(v2, 8) = P(at<u32>(v7, 8));
    at<u32>(v2, 12) = P(at<u32>(v7, 12));
    at<u32>(v2, 16) = P(at<u32>(v7, 16));
    t->at<u32>(32) = 0;
    if ( mem<u32>(t->at<u32>(196)) )
    {
      v8 = -1.0f;
      t->at<f32>(216) = t->at<f32>(216) * -1.0f;
      t->at<f32>(228) = t->at<f32>(228) * (f32)v8;
    }
    ++t->at<u8>(25);
  }
  unit_matrix(P(&t->at<u8>(136)));
  if ( mem<u32>(t->at<u32>(196)) )
    rot_y_matrix(0x4000, P(&t->at<u8>(136)));
  else
    rot_y_matrix(-16384, P(&t->at<u8>(136)));
  trans_matrix(t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), P(&t->at<u8>(136)));
  { mdl_type03_move(P(t), P(v2)); return; }
}

// 801CAAD4 eparts472_move__FP7task_st
void eparts472_move(task_st* t) {
    u8* v2 = nullptr;
    s32 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    u8* v8 = nullptr;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    s32 v12 = 0;
    f64 v14 = 0;
    s32 v15 = 0;

  v2 = P(&t->at<u8>(332));
  if ( t->at<u8>(25) == 1 )
  {
    v12 = t->at<u32>(32) + 1;
    t->at<u32>(32) = P(v12);
    if ( v12 >= 91 )
      return kill_task(P(t));
    v14 = 1000.0f;
    t->at<f32>(216) = t->at<f32>(216) + t->at<f32>(228);
    t->at<f32>(220) = t->at<f32>(220) + t->at<f32>(232);
    if ( t->at<f32>(220) <= v14 )
      t->at<f32>(220) = v14;
  }
  else if ( !t->at<u8>(25) )
  {
    v3 = t->at<s16>(40);
    if ( v3 == 1023 )
    {
      t->at<f32>(76) = 0.02f;
    }
    else if ( v3 == 1022 )
    {
      t->at<f32>(76) = 0.04f;
    }
    t->at<u32>(192) = P(set_efc_loop(0, 0x80000000));
    t->at<u16>(496) = P(get_set_no(P((gc<u8>(0x803C92F0))), t->at<u16>(40)));
    v4 = 0.0f;
    v5 = -7500.0f;
    v6 = 7000.0f;
    v7 = 115.0f;
    v8 = P((gc<u8>(0x803C92F0) + 1 * (20 * t->at<s16>(496))));
    v9 = -65.0f;
    v10 = 1.4;
    mem<u16>(v2) = mem<u16>(v8);
    at<u16>(v2, 2) = P(at<u16>(v8, 2));
    at<u32>(v2, 4) = P(at<u32>(v8, 4));
    at<u32>(v2, 8) = P(at<u32>(v8, 8));
    at<u32>(v2, 12) = P(at<u32>(v8, 12));
    at<u32>(v2, 16) = P(at<u32>(v8, 16));
    t->at<u32>(184) = P(&t->at<u8>(136));
    t->at<f32>(52) = v4;
    t->at<f32>(48) = v4;
    t->at<f32>(44) = v4;
    t->at<f32>(216) = v5;
    t->at<f32>(220) = v6;
    t->at<f32>(224) = v4;
    t->at<f32>(228) = v7;
    t->at<f32>(232) = v9;
    t->at<f32>(232) = t->at<f32>(232) * v10;
    t->at<u32>(32) = 0;
    if ( mem<u32>(t->at<u32>(196)) )
    {
      v11 = -1.0f;
      t->at<f32>(216) = t->at<f32>(216) * -1.0f;
      t->at<f32>(228) = t->at<f32>(228) * (f32)v11;
    }
    ++t->at<u8>(25);
  }
  unit_matrix(P(&t->at<u8>(136)));
  if ( mem<u32>(t->at<u32>(196)) )
    rot_y_matrix(0x4000, P(&t->at<u8>(136)));
  else
    rot_y_matrix(-16384, P(&t->at<u8>(136)));
  trans_matrix(t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), P(&t->at<u8>(136)));
  v15 = t->at<s16>(40);
  if ( v15 == 1024 )
    { mdl_type03_move(P(t), P(v2)); return; }
  if ( v15 < 1024 && v15 >= 1022 )
    { mdl_type01_move(P(t), P(v2)); return; }
  return;
}

// 801CAD28 effect088_move__FP7task_st
void effect088_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803C8630))), P(&t->at<u8>(260)));
      t->at<u32>(188) = P(t->at<s16>(40) != 88);
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        v3 = t->at<s16>(282);
        switch ( v3 )
        {
          case 32:
            result = b_set_camera_vibration(result, t->at<u16>(272), t->at<u16>(274));
            break;
          case 1:
            v6 = t->at<s16>(278) ^ 0x80000000;
            v5 = t->at<s16>(274) ^ 0x80000000;
            v4 = t->at<s16>(272) ^ 0x80000000;
            make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), P(&t->at<u8>(188)), P(t->at<u32>(200)), P(t));
            break;
          case 2:
            v7 = t->at<s16>(278) ^ 0x80000000;
            make_eparts( result, 0.0f, 0.0f, 0.0f, (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), nullptr, P(&t->at<u8>(188)), nullptr, P(t));
            break;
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

// 801CAEFC eparts494_move__FP7task_st
void eparts494_move(task_st* t) {
    s32 v1 = 0;
    u32* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;

  v1 = t->at<s16>(40);
  if ( v1 == 1059 )
    { mdl_type01_move(P(t), P((gc<u8>(0x803C9BC8)))); return; }
  if ( v1 >= 1059 )
  {
    if ( v1 >= 1102 )
    {
      if ( v1 < 1106 )
        { mdl_type01_move(P(t), P((gc<u8>(0x803C9BC8)))); return; }
    }
    else if ( v1 < 1090 && v1 >= 1088 )
    {
LABEL_14:
      if ( !t->at<u8>(24) )
      {
        v2 = P(t->at<u32>(184));
        v3 = mem<u32>(v2 + (1));
        t->at<u32>(136) = P(mem<u32>(v2));
        t->at<u32>(140) = P(v3);
        v4 = mem<u32>(v2 + (3));
        t->at<u32>(144) = P(mem<u32>(v2 + (2)));
        t->at<u32>(148) = P(v4);
        v5 = mem<u32>(v2 + (5));
        t->at<u32>(152) = P(mem<u32>(v2 + (4)));
        t->at<u32>(156) = P(v5);
        v6 = mem<u32>(v2 + (7));
        t->at<u32>(160) = P(mem<u32>(v2 + (6)));
        t->at<u32>(164) = P(v6);
        v7 = mem<u32>(v2 + (9));
        t->at<u32>(168) = P(mem<u32>(v2 + (8)));
        t->at<u32>(172) = P(v7);
        v8 = mem<u32>(v2 + (11));
        t->at<u32>(176) = P(mem<u32>(v2 + (10)));
        t->at<u32>(180) = P(v8);
        t->at<u32>(184) = P(&t->at<u8>(136));
      }
      { mdl_type01_move(P(t), P((gc<u8>(0x803C9BC8)))); return; }
    }
  }
  else
  {
    if ( v1 < 1047 )
    {
      if ( v1 < 1044 )
        return;
      goto LABEL_14;
    }
    if ( v1 < 1050 )
      { mdl_type01_move(P(t), P((gc<u8>(0x803C9BC8)))); return; }
  }
  return;
}

// 801CB000 effect089_move__FP7task_st
void effect089_move(task_st* t) {
    s32 result = 0;
    u32* v3 = nullptr;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;

  v3 = P(t->at<u32>(200));
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803C9498))), P(&t->at<u8>(260)));
      unit_matrix(P(&t->at<u8>(88)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      if ( t->at<s16>(270) >= 0 )
      {
        if ( v3 )
          t->at<u32>(184) = P(mem<u32>(v3 + (3)));
        else
          t->at<u32>(184) = P(&t->at<u8>(88));
        v6 = t->at<s16>(278) ^ 0x80000000;
        v4 = t->at<s16>(272) ^ 0x80000000;
        v5 = t->at<s16>(274) ^ 0x80000000;
        make_eparts( t->at<u16>(270), (f32)(t->at<f32>(44) + (f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000))), (f32)(t->at<f32>(48) + (f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000))), (f32)(t->at<f32>(52) + (f32)((f64)(s32)(t->at<s16>(276)))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P(v3), P(t));
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    mem<u32>(t->at<u32>(196)) = 0;
    return kill_task(P(t));
  }
  return;
}

// 801CB19C effect090_move__FP7task_st
void effect090_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    u32* v4 = nullptr;
    s32 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;

  v3 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803C9CD0))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      v5 = t->at<s16>(270);
      if ( (v5 & 0x8000u) == 0 )
      {
        if ( t->at<u16>(282) == 16 )
        {
          Se_On(0, v5, 0);
        }
        else if ( v5 == 597 )
        {
          v6 = -270.0f;
          t->at<f32>(216) = 0.0f;
          v7 = -350.0f;
          t->at<f32>(220) = v6;
          t->at<f32>(224) = v7;
          mul_matrix(P(mem<u32>(v3 + 12)), P((u8*)(mem<u32>(v3 + 48) + 3864)), P(&t->at<u8>(88)));
          rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(&t->at<u8>(88)));
          v8 = t->at<s16>(278) ^ 0x80000000;
          make_eparts( 579, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P(t->at<u32>(200)), P(t));
          v9 = t->at<s16>(278) ^ 0x80000000;
          make_eparts( 580, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), nullptr, nullptr, nullptr, P(t));
          v10 = t->at<s16>(278) ^ 0x80000000;
          make_eparts( 597, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, nullptr, P(t));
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

// 801CB3C0 effect091_move__FP7task_st
void effect091_move(task_st* t) {
    s32 result = 0;
    u32* v3 = nullptr;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803C9D70))), P(&t->at<u8>(260)));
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
          t->at<f32>(216) = mem<f32>(gc<u8>(0x803C9E50) + 4 * (3 * t->at<s16>(282) - 6));
          t->at<f32>(220) = mem<f32>(gc<u8>(0x803C9E50) + 4 * (3 * t->at<s16>(282) - 5));
          t->at<f32>(224) = mem<f32>(gc<u8>(0x803C9E50) + 4 * (3 * t->at<s16>(282) - 4));
          rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(t->at<u32>(184)));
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
    v3 = P(t->at<u32>(196));
    if ( v3 )
      mem<u32>(v3) = 1;
    return kill_task(P(t));
  }
  return;
}

// 801CB5D4 effect092_move__FP7task_st
void effect092_move(task_st* t) {
    s32 result = 0;
    u32* v3 = nullptr;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803C9E68))), P(&t->at<u8>(260)));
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
          t->at<f32>(216) = mem<f32>(gc<u8>(0x803C9F58) + 4 * (3 * t->at<s16>(282) - 6));
          t->at<f32>(220) = mem<f32>(gc<u8>(0x803C9F58) + 4 * (3 * t->at<s16>(282) - 5));
          t->at<f32>(224) = mem<f32>(gc<u8>(0x803C9F58) + 4 * (3 * t->at<s16>(282) - 4));
          rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(t->at<u32>(184)));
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
    v3 = P(t->at<u32>(196));
    if ( v3 )
      mem<u32>(v3) = 1;
    return kill_task(P(t));
  }
  return;
}

// 801CB7E8 effect093_move__FP7task_st
void effect093_move(task_st* t) {
    s32 result = 0;
    u32* v3 = nullptr;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803C9F80))), P(&t->at<u8>(260)));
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
          t->at<f32>(216) = mem<f32>(gc<u8>(0x803CA000) + 4 * (3 * t->at<s16>(282) - 6));
          t->at<f32>(220) = mem<f32>(gc<u8>(0x803CA000) + 4 * (3 * t->at<s16>(282) - 5));
          t->at<f32>(224) = mem<f32>(gc<u8>(0x803CA000) + 4 * (3 * t->at<s16>(282) - 4));
          rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(t->at<u32>(184)));
          v4 = t->at<s16>(278) ^ 0x80000000;
          make_eparts( 579, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), nullptr, nullptr, P(t->at<u32>(200)), P(t));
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
    v3 = P(t->at<u32>(196));
    if ( v3 )
      mem<u32>(v3) = 1;
    return kill_task(P(t));
  }
  return;
}

// 801CB9FC effect094_move__FP7task_st
void effect094_move(task_st* t) {
    s32 result = 0;
    u32* v3 = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803CA010))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      v4 = t->at<s16>(270);
      if ( (v4 & 0x8000u) == 0 )
      {
        v5 = t->at<s16>(282);
        if ( v5 == 16 )
        {
          Se_On(0, v4, 0);
        }
        else if ( v4 == 597 )
        {
          t->at<f32>(216) = mem<f32>(gc<u8>(0x803CA0C0) + 4 * (3 * v5 - 6));
          t->at<f32>(220) = mem<f32>(gc<u8>(0x803CA0C0) + 4 * (3 * t->at<s16>(282) - 5));
          t->at<f32>(224) = mem<f32>(gc<u8>(0x803CA0C0) + 4 * (3 * t->at<s16>(282) - 4));
          rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(t->at<u32>(184)));
          v6 = t->at<s16>(278) ^ 0x80000000;
          make_eparts( 579, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P(t->at<u32>(200)), P(t));
          v7 = t->at<s16>(278) ^ 0x80000000;
          make_eparts( 580, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), nullptr, nullptr, nullptr, P(t));
          v8 = t->at<s16>(278) ^ 0x80000000;
          make_eparts( 597, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), P((s32*)t->at<s16>(272)), P((void *)t->at<s16>(274)), P(t));
        }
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

// 801CBC28 eparts522_move__FP7task_st
void eparts522_move(task_st* t) {
    s32 v1 = 0;

  v1 = t->at<s16>(40);
  if ( v1 == 1978 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 0.8f;
      t->at<u32>(480) = 255;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = -6931201;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { mdl_type04_move(P(t), P((gc<u8>(0x803CA4E0)))); return; }
  }
  if ( v1 >= 1978 )
  {
    if ( v1 == 1981 )
    {
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 0.5f;
        t->at<u32>(480) = 340852735;
        t->at<u32>(476) = 340852735;
        t->at<u32>(472) = 340852735;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 20;
      }
    }
    else
    {
      if ( v1 >= 1981 )
        return;
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 0.8f;
        t->at<u32>(480) = -1281;
        t->at<u32>(476) = -7586561;
        t->at<u32>(472) = -7586561;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 20;
      }
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x803CA4E0)))); return; }
  }
  if ( v1 >= 1078 )
  {
    if ( v1 < 1977 )
      return;
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 0.8f;
      t->at<u32>(480) = 255;
      t->at<u32>(476) = -6270721;
      t->at<u32>(472) = -6270721;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { mdl_type04_move(P(t), P((gc<u8>(0x803CA4E0)))); return; }
  }
  if ( v1 >= 1072 )
    { mdl_type00_move(P(t), P((gc<u8>(0x803CA4E0)))); return; }
  return;
}

// 801CBDB4 effect095_move__FP7task_st
void effect095_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803CA0D0))), P(&t->at<u8>(260)));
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

// 801CBEF4 eparts536_move__FP7task_st
void eparts536_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;

  if ( !t->at<u8>(25) )
  {
    t->at<u32>(192) = P(set_efc_loop(0, 0x80000000));
    t->at<u32>(332) = P(t->at<u32>(196));
    t->at<u32>(196) = 0;
    ++t->at<u8>(25);
  }
  result = t->at<u32>(332);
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
  if ( v4 < 1088 && v4 >= 1086 )
    { mdl_type00_move(P(t), P((gc<u8>(0x803CA780)))); return; }
  return;
}

// 801CBFB8 effect096_move__FP7task_st
void effect096_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803CA5C0))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( t->at<u16>(282) == 1 )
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

// 801CC0F8 eparts618_move__FP7task_st
void eparts618_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;

  if ( !t->at<u8>(25) )
  {
    t->at<u32>(192) = P(set_efc_loop(0, 0x80000000));
    t->at<u32>(332) = P(t->at<u32>(196));
    t->at<u32>(196) = 0;
    ++t->at<u8>(25);
  }
  result = t->at<u32>(332);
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
  if ( v4 < 1170 && v4 >= 1168 )
    { mdl_type00_move(P(t), P((gc<u8>(0x803CA968)))); return; }
  return;
}

// 801CC1BC effect097_move__FP7task_st
void effect097_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803CA7A8))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( t->at<u16>(282) == 1 )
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

// 801CC2FC eparts620_move__FP7task_st
void eparts620_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;

  if ( !t->at<u8>(25) )
  {
    t->at<u32>(192) = P(set_efc_loop(0, 0x80000000));
    t->at<u32>(332) = P(t->at<u32>(196));
    t->at<u32>(196) = 0;
    ++t->at<u8>(25);
  }
  result = t->at<u32>(332);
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
  if ( v4 < 1172 && v4 >= 1170 )
    { mdl_type00_move(P(t), P((gc<u8>(0x803CAB50)))); return; }
  return;
}

// 801CC3C0 effect098_move__FP7task_st
void effect098_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803CA990))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( t->at<u16>(282) == 1 )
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

// 801CC500 eparts540_move__FP7task_st
void eparts540_move(task_st* t) {
    s32 v1 = 0;

  v1 = t->at<s16>(40);
  if ( v1 == 2023 )
    goto LABEL_20;
  if ( v1 >= 2023 )
  {
    if ( v1 != 2027 )
    {
      if ( v1 >= 2027 )
      {
        if ( v1 != 2030 )
        {
          if ( v1 >= 2030 )
            return;
          goto LABEL_23;
        }
      }
      else if ( v1 < 2026 )
      {
LABEL_23:
        if ( !t->at<u8>(24) )
        {
          t->at<f32>(488) = 0.8f;
          t->at<u32>(480) = -1281;
          t->at<u32>(476) = -7586561;
          t->at<u32>(472) = -7586561;
          t->at<u32>(468) = 255;
          t->at<u32>(484) = 20;
        }
        { sp3d_type01_move(P(t), P((gc<u8>(0x803CB048)))); return; }
      }
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 0.5f;
        t->at<u32>(480) = 340852735;
        t->at<u32>(476) = 340852735;
        t->at<u32>(472) = 340852735;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 20;
      }
      { sp3d_type01_move(P(t), P((gc<u8>(0x803CB048)))); return; }
    }
LABEL_20:
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 0.8f;
      t->at<u32>(480) = 255;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = -6931201;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x803CB048)))); return; }
  }
  if ( v1 == 1845 )
    { mdl_type01_move(P(t), P((gc<u8>(0x803CB048)))); return; }
  if ( v1 < 1845 )
  {
    if ( v1 != 1090 )
      return;
    { mdl_type01_move(P(t), P((gc<u8>(0x803CB048)))); return; }
  }
  if ( v1 >= 2021 )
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
    { mdl_type04_move(P(t), P((gc<u8>(0x803CB048)))); return; }
  }
  return;
}

// 801CC6A8 effect099_move__FP7task_st
void effect099_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803CAB78))), P(&t->at<u8>(260)));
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
