// btl_camera.o: draft translation, see work/tools/dec2cpp.py.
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

// 800F6810 b_set_camera_vibration__Fsss
s32 b_set_camera_vibration(s16 a1, s16 a2, s16 a3) {
    s32 result = 0;

  G<s16>(0x805ABDEE) = a1;
  if ( !a2 )
    a2 = 1;
  G<s16>(0x805ABDF0) = a2;
  if ( !a3 )
    a3 = 1;
  G<s16>(0x805ABDF2) = a3;
  result = set_loword(result, a1);
  return result;
}

// 800F6838 battle_eye__FP7task_st
void battle_eye(task_st* t) {
    u8* v1 = nullptr;
    s32 v2 = 0;
    s16 v3 = 0;
    s32 v4 = 0;
    s16 v5 = 0;
    f64 v6 = 0;
    char* str__FPce = nullptr;
    char* v8 = nullptr;
    f64 v10 = 0;

  v1 = P(&t->at<u8>(24));
  if ( (g_pad[1].trig & 0x1000) != 0 && (g_pad[1].held & 0x100) == 0 )
    G<u8>(0x805ABDEC) = G<u8>(0x805ABDEC) == 0;
  if ( G<u8>(0x805ABDEC) )
  {
    free_camera(P(&t->at<u8>(24)));
    at<f32>(v1, 24) = mem<f32>(gc<u8>(0x805AB8A0));
    at<f32>(v1, 28) = mem<f32>(gc<u8>(0x805AB8A4));
    at<f32>(v1, 32) = mem<f32>(gc<u8>(0x805AB8A8));
    at<u16>(v1, 16) = P(mem<s16>(gc<u8>(0x805AB8AC)));
    at<u16>(v1, 18) = P(mem<s16>(gc<u8>(0x805AB8AE)));
    at<u32>(v1, 20) = P(mem<s32>(gc<u8>(0x805AB8B0)));
  }
  else
  {
    t->at<f32>(48) = t->at<f32>(112);
    t->at<f32>(52) = t->at<f32>(116);
    t->at<f32>(56) = t->at<f32>(120);
    t->at<u16>(40) = P(t->at<u16>(108));
    t->at<u16>(42) = P(t->at<u16>(110));
    t->at<u32>(44) = P(t->at<s16>(124));
  }
  if ( G<s16>(0x805ABDEE) )
  {
    if ( G<s16>(0x805ABDF0) )
    {
      v2 = game_rand() % G<s16>(0x805ABDF0);
      if ( (game_rand() & 1) != 0 )
        v3 = at<u16>(v1, 16) - v2;
      else
        v3 = at<u16>(v1, 16) + v2;
      at<u16>(v1, 16) = P(v3);
    }
    if ( G<s16>(0x805ABDF2) )
    {
      v4 = game_rand() % G<s16>(0x805ABDF2);
      if ( (game_rand() & 1) != 0 )
        v5 = at<u16>(v1, 18) - v4;
      else
        v5 = at<u16>(v1, 18) + v4;
      at<u16>(v1, 18) = P(v5);
    }
    --G<s16>(0x805ABDEE);
  }
  unit_matrix(P(v1 + 36));
  rot_x_matrix(at<u16>(v1, 16), P(v1 + 36));
  rot_y_matrix(at<u16>(v1, 18), P(v1 + 36));
  trans_matrix(at<f32>(v1, 24), at<f32>(v1, 28), at<f32>(v1, 32), P(v1 + 36));
  v10 = ((at<u32>(v1, 20) / 2) << 16) ^ 0x80000000;
  v6 = get_tan((s32)(((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)) / 360.0));
  set_camera(P(v1 + 36), (f32)(448.0f / (f32)(2.0f * (f32)v6)));
  if ( (g_pad[1].trig & 0x800) != 0 )
  {
    mem<f32>(gc<u8>(0x805AB8A0)) = at<f32>(v1, 24);
    mem<f32>(gc<u8>(0x805AB8A4)) = at<f32>(v1, 28);
    mem<f32>(gc<u8>(0x805AB8A8)) = at<f32>(v1, 32);
    mem<s16>(gc<u8>(0x805AB8AC)) = P(at<u16>(v1, 16));
    mem<s16>(gc<u8>(0x805AB8AE)) = P(at<u16>(v1, 18));
    mem<s32>(gc<u8>(0x805AB8B0)) = P(at<u32>(v1, 20));
  }
  if ( G<u8>(0x805ABDEC) )
    print_dfont(32, 268, "FREE CAMERA MODE", 0xFFFFFFFF, 17, 0);
  else
    print_dfont(32, 268, "FIX  CAMERA MODE", 0xFFFFFFFF, 17, 0);
  str__FPce = P((char*)make_str( "%7d %7d %7d", (s32)at<f32>(v1, 24), (s32)at<f32>(v1, 28), (s32)at<f32>(v1, 32)));
  print_dfont(32, 284, P(str__FPce), 0xFFFFFFFF, 17, 0);
  v8 = P((char*)make_str("%7d %7d %7d", at<s16>(v1, 16), at<s16>(v1, 18), at<u32>(v1, 20)));
  return print_dfont(32, 300, P(v8), 0xFFFFFFFF, 17, 0);
}

// 800F6B84 free_camera__FP15BATTLE_EYE_WORK
s32 free_camera(u8* a1) {
    alignas(8) u8 frame_[2552] = {};  // original stack layout
    f32 (&v2)[2] = *reinterpret_cast<f32 (*)[2]>(frame_ + 8);
    f32& v3 = *reinterpret_cast<f32*>(frame_ + 16);
    f32 (&v4)[2] = *reinterpret_cast<f32 (*)[2]>(frame_ + 20);
    f32& v5 = *reinterpret_cast<f32*>(frame_ + 28);
    u32 (&v6)[3] = *reinterpret_cast<u32 (*)[3]>(frame_ + 32);
    u32 (&v7)[3] = *reinterpret_cast<u32 (*)[3]>(frame_ + 44);
    MATRIX (&v8)[52] = *reinterpret_cast<MATRIX (*)[52]>(frame_ + 56);
    s32 result = 0;

  v7[0] = mem<s32>(gc<u8>(0x8026DA90));
  v7[1] = mem<s32>(gc<u8>(0x8026DA94));
  v7[2] = mem<s32>(gc<u8>(0x8026DA98));
  v6[0] = mem<s32>(gc<u8>(0x8026DA9C));
  v6[1] = mem<s32>(gc<u8>(0x8026DAA0));
  v6[2] = mem<s32>(gc<u8>(0x8026DAA4));
  if ( g_pad[1].cstickLevel )
  {
    if ( g_pad[1].cstickAngle < -8192 || g_pad[1].cstickAngle > 0x2000 )
    {
      if ( g_pad[1].cstickAngle <= -24576 || g_pad[1].cstickAngle >= 24576 )
      {
        mem<s16>(gc<u8>(0x805AB8AC)) += 182;
        if ( mem<s16>(gc<u8>(0x805AB8AC)) > 0x2000 )
          mem<s16>(gc<u8>(0x805AB8AC)) = 0x2000;
      }
    }
    else
    {
      mem<s16>(gc<u8>(0x805AB8AC)) -= 182;
      if ( mem<s16>(gc<u8>(0x805AB8AC)) < -16384 )
        mem<s16>(gc<u8>(0x805AB8AC)) = -16384;
    }
    if ( g_pad[1].cstickAngle >= 0x2000 && g_pad[1].cstickAngle <= 24576 )
      mem<s16>(gc<u8>(0x805AB8AE)) -= 182;
    if ( g_pad[1].cstickAngle <= -8192 && g_pad[1].cstickAngle >= -24576 )
      mem<s16>(gc<u8>(0x805AB8AE)) += 182;
  }
  unit_matrix(P(v8));
  rot_x_matrix(mem<s16>(gc<u8>(0x805AB8AC)), P(v8));
  rot_y_matrix(mem<s16>(gc<u8>(0x805AB8AE)), P(v8));
  if ( (g_pad[1].held & 0x40) != 0 )
    mem<f32>(gc<u8>(0x805AB8A4)) = mem<f32>(gc<u8>(0x805AB8A4)) + 30.0f;
  if ( (g_pad[1].held & 0x20) != 0 )
    mem<f32>(gc<u8>(0x805AB8A4)) = mem<f32>(gc<u8>(0x805AB8A4)) - 30.0f;
  rot_trans_vect(P((u8*)v6), P((u8*)v2), P(v8));
  rot_trans_vect(P((u8*)v7), P((u8*)v4), P(v8));
  result = (u16)g_pad[1].held;
  if ( (g_pad[1].held & 0x100) != 0 )
  {
    if ( (g_pad[1].held & 8) != 0 )
    {
      result = mem<s32>(gc<u8>(0x805AB8B0))++;
    }
    else if ( (g_pad[1].held & 4) != 0 )
    {
      result = mem<s32>(gc<u8>(0x805AB8B0))--;
    }
    if ( mem<s32>(gc<u8>(0x805AB8B0)) < 15 )
      mem<s32>(gc<u8>(0x805AB8B0)) = 15;
    if ( mem<s32>(gc<u8>(0x805AB8B0)) > 170 )
      mem<s32>(gc<u8>(0x805AB8B0)) = 170;
  }
  else
  {
    if ( (g_pad[1].held & 1) != 0 )
    {
      mem<f32>(gc<u8>(0x805AB8A0)) = mem<f32>(gc<u8>(0x805AB8A0)) - v2[0];
      mem<f32>(gc<u8>(0x805AB8A8)) = mem<f32>(gc<u8>(0x805AB8A8)) - v3;
    }
    else if ( (g_pad[1].held & 2) != 0 )
    {
      mem<f32>(gc<u8>(0x805AB8A0)) = mem<f32>(gc<u8>(0x805AB8A0)) + v2[0];
      mem<f32>(gc<u8>(0x805AB8A8)) = mem<f32>(gc<u8>(0x805AB8A8)) + v3;
    }
    if ( (g_pad[1].held & 8) != 0 )
    {
      mem<f32>(gc<u8>(0x805AB8A0)) = mem<f32>(gc<u8>(0x805AB8A0)) + v4[0];
      mem<f32>(gc<u8>(0x805AB8A8)) = mem<f32>(gc<u8>(0x805AB8A8)) + v5;
    }
    else if ( (g_pad[1].held & 4) != 0 )
    {
      mem<f32>(gc<u8>(0x805AB8A0)) = mem<f32>(gc<u8>(0x805AB8A0)) - v4[0];
      mem<f32>(gc<u8>(0x805AB8A8)) = mem<f32>(gc<u8>(0x805AB8A8)) - v5;
    }
  }
  return result;
}

// 800F6E20 make_battle_eye__FP7task_st
void make_battle_eye(task_st* t) {
    s32 v1 = 0;
    f64 v2 = 0;
    f64 v4 = 0;

  v1 = b_make_task(battle_eye, P(t), 0x24270000u) + 24;
  G<s32>(0x805ABDE8) = P(v1);
  b_set_camera3(14, 5, 0, 0);
  mem<f32>(v1 + 24) = mem<f32>(G<s32>(0x805ABDE8) + 88);
  mem<f32>(v1 + 28) = mem<f32>(G<s32>(0x805ABDE8) + 92);
  mem<f32>(v1 + 32) = mem<f32>(G<s32>(0x805ABDE8) + 96);
  mem<u16>(v1 + 16) = P(mem<u16>(G<s32>(0x805ABDE8) + 84));
  mem<u16>(v1 + 18) = P(mem<u16>(G<s32>(0x805ABDE8) + 86));
  mem<u32>(v1 + 20) = P(mem<s16>(G<s32>(0x805ABDE8) + 100));
  unit_matrix(P((u8*)(v1 + 36)));
  rot_x_matrix(mem<u16>(v1 + 16), P((u8*)(v1 + 36)));
  rot_y_matrix(mem<u16>(v1 + 18), P((u8*)(v1 + 36)));
  trans_matrix(mem<f32>(v1 + 24), mem<f32>(v1 + 28), mem<f32>(v1 + 32), P((u8*)(v1 + 36)));
  v4 = ((mem<u32>(v1 + 20) / 2) << 16) ^ 0x80000000;
  v2 = get_tan((s32)(((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)) / 360.0));
  set_camera(P((u8*)(v1 + 36)), (f32)(448.0f / (f32)(2.0f * (f32)v2)));
  G<u8>(0x805ABDEC) = 0;
  mem<u8>(v1) = 0;
  G<s16>(0x805ABDEE) = 0;
  G<s16>(0x805ABDF0) = 0;
  G<s16>(0x805ABDF2) = 0;
  return;
}

// 800F6F68 b_set_camera2__FP8B_CAMERA
s32 b_set_camera2(u8* a1) {
    s32 result = 0;

  b_battle_req();
  mem<f32>(G<s32>(0x805ABDE8) + 88) = mem<f32>(a1);
  mem<f32>(G<s32>(0x805ABDE8) + 92) = at<f32>(a1, 4);
  mem<f32>(G<s32>(0x805ABDE8) + 96) = at<f32>(a1, 8);
  mem<u16>(G<s32>(0x805ABDE8) + 84) = P(at<u16>(a1, 12));
  mem<u16>(G<s32>(0x805ABDE8) + 86) = P(at<u16>(a1, 14));
  mem<u16>(G<s32>(0x805ABDE8) + 100) = P(at<u16>(a1, 16));
  mem<u8>(G<s32>(0x805ABDE8) + 102) = P(a1[18]);
  result = G<s32>(0x805ABDE8);
  mem<u8>(G<s32>(0x805ABDE8) + 103) = P(a1[19]);
  return result;
}

// 800F6FF4 b_get_camera__FP8B_CAMERA
s32 b_get_camera(u8* a1) {
  mem<f32>(a1) = mem<f32>(G<s32>(0x805ABDE8) + 88);
  at<f32>(a1, 4) = mem<f32>(G<s32>(0x805ABDE8) + 92);
  at<f32>(a1, 8) = mem<f32>(G<s32>(0x805ABDE8) + 96);
  at<u16>(a1, 12) = P(mem<u16>(G<s32>(0x805ABDE8) + 84));
  at<u16>(a1, 14) = P(mem<u16>(G<s32>(0x805ABDE8) + 86));
  at<u16>(a1, 16) = P(mem<u16>(G<s32>(0x805ABDE8) + 100));
  a1[18] = mem<u8>(G<s32>(0x805ABDE8) + 102);
  a1[19] = mem<u8>(G<s32>(0x805ABDE8) + 103);
  return (s32)a1;
}

// 800F7058 b_set_camera3__Fiiii
s32 b_set_camera3(s32 a1, s32 a2, s32 a3, s32 a4) {
    alignas(8) u8 frame_[3096] = {};  // original stack layout
    f32 (&v55)[2] = *reinterpret_cast<f32 (*)[2]>(frame_ + 8);
    f32& v56 = *reinterpret_cast<f32*>(frame_ + 16);
    MATRIX (&v57)[64] = *reinterpret_cast<MATRIX (*)[64]>(frame_ + 20);
    s32 v13 = 0;
    f32* v14 = nullptr;
    s32 result = 0;
    char v16 = 0;
    f64 v17 = 0;
    f64 v18 = 0;
    s16 v19 = 0;
    s16 v20 = 0;
    s16 v21 = 0;
    char v22 = 0;
    f64 v23 = 0;
    s32 v24 = 0;
    f32* v25 = nullptr;
    f64 v26 = 0;
    f64 v27 = 0;
    f64 v28 = 0;
    f64 v29 = 0;
    s32 v30 = 0;
    f32* v31 = nullptr;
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
    s16 v45 = 0;
    f64 v46 = 0;
    f64 v47 = 0;

  v13 = a1 + game_rand() % a2;
  b_battle_req();
  v14 = P((f32*)((char*)(gc<u8>(0x8031B4F0)) + 20 * v13));
  mem<f32>(G<s32>(0x805ABDE8) + 88) = mem<f32>(v14);
  mem<f32>(G<s32>(0x805ABDE8) + 92) = mem<f32>(v14 + (1));
  mem<f32>(G<s32>(0x805ABDE8) + 96) = mem<f32>(v14 + (2));
  mem<u16>(G<s32>(0x805ABDE8) + 84) = P(mem<u16>(reinterpret_cast<u8*>(v14) + 12));
  mem<u16>(G<s32>(0x805ABDE8) + 86) = P(mem<u16>(reinterpret_cast<u8*>(v14) + 14));
  mem<u16>(G<s32>(0x805ABDE8) + 100) = P(mem<u16>(reinterpret_cast<u8*>(v14) + 16));
  mem<u8>(G<s32>(0x805ABDE8) + 102) = P(mem<u8>(reinterpret_cast<u8*>(v14) + 18));
  mem<u8>(G<s32>(0x805ABDE8) + 103) = P(mem<u8>(reinterpret_cast<u8*>(v14) + 19));
  result = G<s32>(0x805ABDE8);
  v16 = mem<u8>(G<s32>(0x805ABDE8) + 102);
  v17 = mem<f32>(G<s32>(0x805ABDE8) + 92);
  v18 = mem<f32>(G<s32>(0x805ABDE8) + 96);
  v19 = mem<u16>(G<s32>(0x805ABDE8) + 84);
  v20 = mem<u16>(G<s32>(0x805ABDE8) + 86);
  v21 = mem<u16>(G<s32>(0x805ABDE8) + 100);
  v22 = mem<u8>(G<s32>(0x805ABDE8) + 103);
  if ( v16 != -1 )
  {
    switch ( v16 )
    {
      case 1:
        v23 = (f32)(mem<f32>(G<s32>(0x805ABDE8) + 88) - 3000.0f);
        if ( v22 )
        {
          v24 = G<s32>(0x805ABDF8) + 43896 * a4;
          v23 = (f32)((f32)(mem<f32>(G<s32>(0x805ABDE8) + 88) - 3000.0f) * mem<f32>(v24 + 228));
          v17 = (f32)(mem<f32>(G<s32>(0x805ABDE8) + 92) * mem<f32>(v24 + 228));
          v18 = (f32)(mem<f32>(G<s32>(0x805ABDE8) + 96) * mem<f32>(v24 + 228));
        }
        v25 = P((f32*)(G<s32>(0x805ABDF8) + 43896 * a4));
        v26 = (f32)((f32)v23 + mem<f32>(v25 + (18)));
        v27 = (f32)((f32)v17 + mem<f32>(v25 + (19)));
        v28 = (f32)((f32)v18 + mem<f32>(v25 + (20)));
        b_battle_req();
        mem<f32>(G<s32>(0x805ABDE8) + 88) = v26;
        mem<f32>(G<s32>(0x805ABDE8) + 92) = v27;
        mem<f32>(G<s32>(0x805ABDE8) + 96) = v28;
        mem<u16>(G<s32>(0x805ABDE8) + 84) = P(v19);
        mem<u16>(G<s32>(0x805ABDE8) + 86) = P(v20);
        mem<u16>(G<s32>(0x805ABDE8) + 100) = P(v21);
        mem<u8>(G<s32>(0x805ABDE8) + 102) = P(v16);
        result = G<s32>(0x805ABDE8);
        mem<u8>(G<s32>(0x805ABDE8) + 103) = P(v22);
        break;
      case 2:
        v29 = (f32)(mem<f32>(G<s32>(0x805ABDE8) + 88) + 3000.0f);
        if ( v22 )
        {
          v30 = G<s32>(0x805ABDF8) + 43896 * a3;
          v29 = (f32)((f32)(mem<f32>(G<s32>(0x805ABDE8) + 88) + 3000.0f) * mem<f32>(v30 + 228));
          v17 = (f32)(mem<f32>(G<s32>(0x805ABDE8) + 92) * mem<f32>(v30 + 228));
          v18 = (f32)(mem<f32>(G<s32>(0x805ABDE8) + 96) * mem<f32>(v30 + 228));
        }
        v31 = P((f32*)(G<s32>(0x805ABDF8) + 43896 * a3));
        v32 = (f32)((f32)v29 + mem<f32>(v31 + (18)));
        v33 = (f32)((f32)v17 + mem<f32>(v31 + (19)));
        v34 = (f32)((f32)v18 + mem<f32>(v31 + (20)));
        b_battle_req();
        mem<f32>(G<s32>(0x805ABDE8) + 88) = v32;
        mem<f32>(G<s32>(0x805ABDE8) + 92) = v33;
        mem<f32>(G<s32>(0x805ABDE8) + 96) = v34;
        mem<u16>(G<s32>(0x805ABDE8) + 84) = P(v19);
        mem<u16>(G<s32>(0x805ABDE8) + 86) = P(v20);
        mem<u16>(G<s32>(0x805ABDE8) + 100) = P(v21);
        mem<u8>(G<s32>(0x805ABDE8) + 102) = P(v16);
        result = G<s32>(0x805ABDE8);
        mem<u8>(G<s32>(0x805ABDE8) + 103) = P(v22);
        break;
      case 0:
        v35 = (f32)(mem<f32>(G<s32>(0x805ABDE8) + 88) - 3000.0f);
        v36 = mem<f32>(G<s32>(0x805ABDF8) + 72 + 43896 * a4);
        v37 = mem<f32>(G<s32>(0x805ABDF8) + 80 + 43896 * a4);
        v38 = (f32)(mem<f32>(G<s32>(0x805ABDF8) + 72 + 43896 * a3) - mem<f32>(G<s32>(0x805ABDF8) + 72 + 43896 * a4));
        v39 = (f32)(mem<f32>(G<s32>(0x805ABDF8) + 80 + 43896 * a3) - mem<f32>(G<s32>(0x805ABDF8) + 80 + 43896 * a4));
        v40 = get_sqrt((f32)((f32)((f32)v38 * (f32)v38) + (f32)((f32)v39 * (f32)v39)));
        v41 = (f32)((f32)v40 / 6000.0f);
        v43 = (f32)((f32)v35 * (f32)((f32)v40 / 6000.0f));
        v42 = v38;
        v44 = (f32)((f32)v18 * (f32)v41);
        v45 = get_atan2(v42, v39) + 0x4000;
        v55[0] = v43;
        v55[1] = 0.0f;
        v56 = v44;
        unit_matrix(P(v57));
        rot_y_matrix(v45, P(v57));
        rot_trans_vect(P((u8*)v55), P((u8*)v55), P(v57));
        v46 = (f32)(v55[0] + (f32)v36);
        v47 = (f32)(v56 + (f32)v37);
        b_battle_req();
        mem<f32>(G<s32>(0x805ABDE8) + 88) = v46;
        mem<f32>(G<s32>(0x805ABDE8) + 92) = v17;
        mem<f32>(G<s32>(0x805ABDE8) + 96) = v47;
        mem<u16>(G<s32>(0x805ABDE8) + 84) = P(v19);
        mem<u16>(G<s32>(0x805ABDE8) + 86) = P(v20 + v45);
        mem<u16>(G<s32>(0x805ABDE8) + 100) = P(v21);
        mem<u8>(G<s32>(0x805ABDE8) + 102) = 0;
        result = G<s32>(0x805ABDE8);
        mem<u8>(G<s32>(0x805ABDE8) + 103) = P(v22);
        break;
    }
  }
  return result;
}

// 800F7418 b_set_camera4__Fiiii
s32 b_set_camera4(s32 a1, s32 a2, s32 a3, s32 a4) {
    alignas(8) u8 frame_[3096] = {};  // original stack layout
    f32 (&v56)[2] = *reinterpret_cast<f32 (*)[2]>(frame_ + 8);
    f32& v57 = *reinterpret_cast<f32*>(frame_ + 16);
    MATRIX (&v58)[64] = *reinterpret_cast<MATRIX (*)[64]>(frame_ + 20);
    s32 v13 = 0;
    f32* v14 = nullptr;
    char v15 = 0;
    f64 v16 = 0;
    f64 v17 = 0;
    f64 v18 = 0;
    s32 result = 0;
    s16 v20 = 0;
    s16 v21 = 0;
    s16 v22 = 0;
    char v23 = 0;
    f64 v24 = 0;
    s32 v25 = 0;
    f32* v26 = nullptr;
    f64 v27 = 0;
    f64 v28 = 0;
    f64 v29 = 0;
    f64 v30 = 0;
    s32 v31 = 0;
    f32* v32 = nullptr;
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
    s16 v46 = 0;
    f64 v47 = 0;
    f64 v48 = 0;

  v13 = a1 + game_rand() % a2;
  b_battle_req();
  v14 = P((f32*)((char*)(gc<u8>(0x8031B4F0)) + 20 * v13));
  mem<f32>(G<s32>(0x805ABDE8) + 88) = mem<f32>(v14);
  mem<f32>(G<s32>(0x805ABDE8) + 92) = mem<f32>(v14 + (1));
  mem<f32>(G<s32>(0x805ABDE8) + 96) = mem<f32>(v14 + (2));
  mem<u16>(G<s32>(0x805ABDE8) + 84) = P(mem<u16>(reinterpret_cast<u8*>(v14) + 12));
  mem<u16>(G<s32>(0x805ABDE8) + 86) = P(mem<u16>(reinterpret_cast<u8*>(v14) + 14));
  mem<u16>(G<s32>(0x805ABDE8) + 100) = P(mem<u16>(reinterpret_cast<u8*>(v14) + 16));
  mem<u8>(G<s32>(0x805ABDE8) + 102) = P(mem<u8>(reinterpret_cast<u8*>(v14) + 18));
  mem<u8>(G<s32>(0x805ABDE8) + 103) = P(mem<u8>(reinterpret_cast<u8*>(v14) + 19));
  v15 = mem<u8>(G<s32>(0x805ABDE8) + 102);
  v16 = -mem<f32>(G<s32>(0x805ABDE8) + 88);
  v17 = mem<f32>(G<s32>(0x805ABDE8) + 92);
  v18 = -mem<f32>(G<s32>(0x805ABDE8) + 96);
  result = mem<s16>(G<s32>(0x805ABDE8) + 86) + 0x8000;
  v20 = mem<u16>(G<s32>(0x805ABDE8) + 84);
  v21 = mem<u16>(G<s32>(0x805ABDE8) + 100);
  v22 = mem<u16>(G<s32>(0x805ABDE8) + 86) + 0x8000;
  v23 = mem<u8>(G<s32>(0x805ABDE8) + 103);
  switch ( v15 )
  {
    case -1:
      b_battle_req();
      mem<f32>(G<s32>(0x805ABDE8) + 88) = v16;
      mem<f32>(G<s32>(0x805ABDE8) + 92) = v17;
      mem<f32>(G<s32>(0x805ABDE8) + 96) = v18;
      mem<u16>(G<s32>(0x805ABDE8) + 84) = P(v20);
      mem<u16>(G<s32>(0x805ABDE8) + 86) = P(v22);
      mem<u16>(G<s32>(0x805ABDE8) + 100) = P(v21);
      mem<u8>(G<s32>(0x805ABDE8) + 102) = P(v15);
      result = G<s32>(0x805ABDE8);
      mem<u8>(G<s32>(0x805ABDE8) + 103) = P(v23);
      break;
    case 1:
      v24 = (f32)((f32)v16 + 3000.0f);
      if ( v23 )
      {
        v25 = G<s32>(0x805ABDF8) + 43896 * a3;
        v24 = (f32)((f32)v24 * mem<f32>(v25 + 228));
        v17 = (f32)(mem<f32>(G<s32>(0x805ABDE8) + 92) * mem<f32>(v25 + 228));
        v18 = (f32)((f32)v18 * mem<f32>(v25 + 228));
      }
      v26 = P((f32*)(G<s32>(0x805ABDF8) + 43896 * a3));
      v27 = (f32)((f32)v24 + mem<f32>(v26 + (18)));
      v28 = (f32)((f32)v17 + mem<f32>(v26 + (19)));
      v29 = (f32)((f32)v18 + mem<f32>(v26 + (20)));
      b_battle_req();
      mem<f32>(G<s32>(0x805ABDE8) + 88) = v27;
      mem<f32>(G<s32>(0x805ABDE8) + 92) = v28;
      mem<f32>(G<s32>(0x805ABDE8) + 96) = v29;
      mem<u16>(G<s32>(0x805ABDE8) + 84) = P(v20);
      mem<u16>(G<s32>(0x805ABDE8) + 86) = P(v22);
      mem<u16>(G<s32>(0x805ABDE8) + 100) = P(v21);
      mem<u8>(G<s32>(0x805ABDE8) + 102) = P(v15);
      result = G<s32>(0x805ABDE8);
      mem<u8>(G<s32>(0x805ABDE8) + 103) = P(v23);
      break;
    case 2:
      v30 = (f32)((f32)v16 - 3000.0f);
      if ( v23 )
      {
        v31 = G<s32>(0x805ABDF8) + 43896 * a4;
        v30 = (f32)((f32)v30 * mem<f32>(v31 + 228));
        v17 = (f32)(mem<f32>(G<s32>(0x805ABDE8) + 92) * mem<f32>(v31 + 228));
        v18 = (f32)((f32)v18 * mem<f32>(v31 + 228));
      }
      v32 = P((f32*)(G<s32>(0x805ABDF8) + 43896 * a4));
      v33 = (f32)((f32)v30 + mem<f32>(v32 + (18)));
      v34 = (f32)((f32)v17 + mem<f32>(v32 + (19)));
      v35 = (f32)((f32)v18 + mem<f32>(v32 + (20)));
      b_battle_req();
      mem<f32>(G<s32>(0x805ABDE8) + 88) = v33;
      mem<f32>(G<s32>(0x805ABDE8) + 92) = v34;
      mem<f32>(G<s32>(0x805ABDE8) + 96) = v35;
      mem<u16>(G<s32>(0x805ABDE8) + 84) = P(v20);
      mem<u16>(G<s32>(0x805ABDE8) + 86) = P(v22);
      mem<u16>(G<s32>(0x805ABDE8) + 100) = P(v21);
      mem<u8>(G<s32>(0x805ABDE8) + 102) = P(v15);
      result = G<s32>(0x805ABDE8);
      mem<u8>(G<s32>(0x805ABDE8) + 103) = P(v23);
      break;
    case 0:
      v36 = (f32)((f32)v16 - 3000.0f);
      v37 = mem<f32>(G<s32>(0x805ABDF8) + 72 + 43896 * a4);
      v38 = mem<f32>(G<s32>(0x805ABDF8) + 80 + 43896 * a4);
      v39 = (f32)(mem<f32>(G<s32>(0x805ABDF8) + 72 + 43896 * a3) - mem<f32>(G<s32>(0x805ABDF8) + 72 + 43896 * a4));
      v40 = (f32)(mem<f32>(G<s32>(0x805ABDF8) + 80 + 43896 * a3) - mem<f32>(G<s32>(0x805ABDF8) + 80 + 43896 * a4));
      v41 = get_sqrt((f32)((f32)((f32)v39 * (f32)v39) + (f32)((f32)v40 * (f32)v40)));
      v42 = (f32)((f32)v41 / 6000.0f);
      v44 = (f32)((f32)v36 * (f32)((f32)v41 / 6000.0f));
      v43 = v39;
      v45 = (f32)((f32)v18 * (f32)v42);
      v46 = get_atan2(v43, v40) + 0x4000;
      v56[0] = v44;
      v56[1] = 0.0f;
      v57 = v45;
      unit_matrix(P(v58));
      rot_y_matrix(v46, P(v58));
      rot_trans_vect(P((u8*)v56), P((u8*)v56), P(v58));
      v47 = (f32)(v56[0] + (f32)v37);
      v48 = (f32)(v57 + (f32)v38);
      b_battle_req();
      mem<f32>(G<s32>(0x805ABDE8) + 88) = v47;
      mem<f32>(G<s32>(0x805ABDE8) + 92) = v17;
      mem<f32>(G<s32>(0x805ABDE8) + 96) = v48;
      mem<u16>(G<s32>(0x805ABDE8) + 84) = P(v20);
      mem<u16>(G<s32>(0x805ABDE8) + 86) = P(v22 + v46);
      mem<u16>(G<s32>(0x805ABDE8) + 100) = P(v21);
      mem<u8>(G<s32>(0x805ABDE8) + 102) = 0;
      result = G<s32>(0x805ABDE8);
      mem<u8>(G<s32>(0x805ABDE8) + 103) = P(v23);
      break;
  }
  return result;
}
