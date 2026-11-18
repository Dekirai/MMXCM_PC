// part20.o, part21.o, part22.o, part23.o, part24.o, part25.o, part26.o, part27.o, part28.o: draft translation, see work/tools/dec2cpp.py.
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

// 8016D8D8 init_200__FP13PARTICLE_WORKP7part_sti
f32 init_200(u8* a1, u8* a2, s32 a3) {
    s32 v5 = 0;
    s32 v6 = 0;
    f64 v7 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    s32 v12 = 0;
    f64 v13 = 0;
    s32 v14 = 0;
    f64 v16 = 0;
    f64 v17 = 0;
    f64 v18 = 0;
    f64 v19 = 0;
    f64 v20 = 0;
    f64 v22 = 0;
    f64 v23 = 0;
    f64 v24 = 0;
    f64 v25 = 0;
    f64 v26 = 0;
    f64 v27 = 0;

  at<u16>(a2, 50) = P(mem<u32>(mem<u32>(a1 + 92)));
  if ( at<u16>(a2, 50) )
  {
    if ( a3 > 30 )
    {
      if ( a3 > 70 )
      {
        if ( a3 > 120 )
        {
          if ( a3 > 180 )
            at<u16>(a2, 48) = P(a3 - 130);
          else
            at<u16>(a2, 48) = P((a3 - 120) / 3 + 30);
        }
        else
        {
          at<u16>(a2, 48) = P((a3 - 70) / 5 + 20);
        }
      }
      else
      {
        at<u16>(a2, 48) = P((a3 - 30) / 4 + 10);
      }
    }
    else
    {
      at<u16>(a2, 48) = P(a3 / 3);
    }
  }
  else if ( a3 > 50 )
  {
    if ( a3 > 110 )
    {
      if ( a3 > 160 )
        at<u16>(a2, 48) = P((a3 - 160) / 4 + 80);
      else
        at<u16>(a2, 48) = P((a3 - 110) / 5 + 70);
    }
    else
    {
      at<u16>(a2, 48) = P((a3 - 50) / 3 + 50);
    }
  }
  else
  {
    at<u16>(a2, 48) = P(a3);
  }
  unit_vector3d(P(a2));
  rot_trans_vect(P(a2), P(a2), P(a1 + 32));
  G<s16>(0x805ABE30) += game_rand() % 20 + 16;
  v5 = game_rand();
  v22 = (G<s16>(0x805ABE30) << 16) ^ 0x80000000;
  v6 = (s16)(v5 % 400 + 100);
  v7 = get_cos((s32)(((f64)(s32)(((u32)(s64)(v22)) ^ 0x80000000)) / 360.0));
  v23 = v6 ^ 0x80000000;
  v9 = 360.0;
  mem<f32>(a2) = ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v23)) ^ 0x80000000)), (f32)v7, mem<f32>(a2));
  v24 = (G<s16>(0x805ABE30) << 16) ^ 0x80000000;
  v10 = get_sin((s32)(((f64)(s32)(((u32)(s64)(v24)) ^ 0x80000000)) / v9));
  v25 = v6 ^ 0x80000000;
  v11 = 0.0f;
  at<f32>(a2, 8) = ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v25)) ^ 0x80000000)), (f32)v10, at<f32>(a2, 8));
  at<f32>(a2, 12) = v11;
  v12 = game_rand();
  v13 = 0.0f;
  v26 = -(v12 % 90 + 100) ^ 0x80000000;
  at<f32>(a2, 16) = (f64)(s32)(((u32)(s64)(v26)) ^ 0x80000000);
  at<f32>(a2, 20) = v13;
  v14 = game_rand();
  v16 = 100.0f;
  v17 = at<f32>(a1, 24);
  v18 = 0.5f;
  at<f32>(a2, 52) = at<f32>(a2, 4);
  v27 = (v14 % 50) ^ 0x80000000;
  v19 = (f32)((f32)v17 * (f32)((f32)v18 + (f32)((f32)((f64)(s32)(((u32)(s64)(v27)) ^ 0x80000000)) / (f32)v16)));
  if ( at<u16>(a2, 50) )
  {
    v20 = -1.0f;
    at<f32>(a2, 4) = at<f32>(a2, 4) - 2900.0f;
    v18 = at<f32>(a2, 16);
    at<f32>(a2, 16) = at<f32>(a2, 16) * (f32)v20;
  }
  else
  {
    at<f32>(a2, 4) = at<f32>(a2, 4) - (f32)v16;
  }
  at<u16>(a2, 44) = P((s32)v19);
  return (f32)v18;
}

// 8016DC9C move_210__FP13PARTICLE_WORKP7part_st
s32 move_210(u8* a1, u8* a2) {
    f64 v2 = 0;
    f64 v3 = 0;

  v2 = 2.0;
  v3 = 0.05f;
  ++at<u16>(a2, 48);
  mem<f32>(a2) = mem<f32>(a2) + at<f32>(a2, 12);
  at<f32>(a2, 4) = at<f32>(a2, 4) - at<f32>(a2, 16);
  at<f32>(a2, 8) = at<f32>(a2, 8) + at<f32>(a2, 20);
  at<f32>(a2, 16) = at<f32>(a2, 16) - (v2 + at<f32>(a2, 56));
  at<f32>(a2, 56) = at<f32>(a2, 56) + (f32)v3;
  if ( at<s16>(a2, 48) > 40 )
  {
    at<u16>(a2, 44) -= 3;
    if ( at<s16>(a2, 44) < 5 )
      at<u16>(a2, 30) = 1;
  }
  if ( at<s16>(a2, 48) <= 30 )
  {
    at<u32>(a2, 36) = P(at<u32>(a1, 96));
  }
  else
  {
    at<u32>(a2, 36) = P(set_rgba(at<u32>(a1, 96), at<u16>(a2, 50)));
    a1 = P((u8*)at<s16>(a2, 50));
    at<u16>(a2, 50) = P((u16)a1 + 2);
    if ( at<s16>(a2, 50) >= 100 || at<s16>(a2, 44) < 5 )
      at<u16>(a2, 30) = 1;
  }
  return (s32)a1;
}

// 8016DDAC init_210__FP13PARTICLE_WORKP7part_sti
f32 init_210(u8* a1, u8* a2, s32 a3) {
    alignas(8) u8 frame_[2312] = {};  // original stack layout
    MATRIX (&v16)[48] = *reinterpret_cast<MATRIX (*)[48]>(frame_ + 8);
    f64& v17 = *reinterpret_cast<f64*>(frame_ + 56);
    f64& v18 = *reinterpret_cast<f64*>(frame_ + 64);
    s32& v20 = *reinterpret_cast<s32*>(frame_ + 76);
    s64& v21 = *reinterpret_cast<s64*>(frame_ + 80);
    f64& v22 = *reinterpret_cast<f64*>(frame_ + 88);
    f64& v23 = *reinterpret_cast<f64*>(frame_ + 96);
    s32& v25 = *reinterpret_cast<s32*>(frame_ + 108);
    f64& v26 = *reinterpret_cast<f64*>(frame_ + 112);
    f64 v6 = 0;
    f64 v8 = 0;
    s32 v9 = 0;
    f64 v10 = 0;
    s32 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;

  at<u16>(a2, 48) = 0;
  v6 = 1.25f;
  at<u16>(a2, 50) = 0;
  v8 = 0.1f;
  at<f32>(a2, 52) = v6;
  at<f32>(a2, 56) = v8;
  game_rand();
  unit_matrix(P(v16));
  unit_vector3d(P(a2));
  v17 = rnd(200) ^ 0x80000000;
  trans_matrix( (f32)(200.0f + (f32)((f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000))), 0.0f, 0.0f, P(v16));
  v9 = rnd(10);
  a3 *= 10;
  v18 = ((a3 + v9) << 16) ^ 0x80000000;
  v20 = (s32)(((f64)(s32)(((u32)(s64)(v18)) ^ 0x80000000)) / 360.0);
  rot_y_matrix(v20, P(v16));
  rot_trans_vect(P(a2), P(a2), P(v16));
  unit_matrix(P(v16));
  unit_vector3d(P(a2 + 12));
  v21 = (u32)((game_rand() % 500) ^ 0x80000000);
  v10 = (f32)(1000.0f + (f32)((f64)(s32)(((u32)(s64)(v21)) ^ 0x80000000)));
  v22 = rnd(200) ^ 0x80000000;
  trans_matrix((f32)(600.0f + (f32)((f64)(s32)(((u32)(s64)(v22)) ^ 0x80000000))), v10, 0.0f, P(v16));
  v11 = rnd(10);
  v23 = ((a3 + v11) << 16) ^ 0x80000000;
  v25 = (s32)(((f64)(s32)(((u32)(s64)(v23)) ^ 0x80000000)) / 360.0);
  rot_y_matrix(v25, P(v16));
  rot_trans_vect(P(a2 + 12), P(a2 + 12), P(v16));
  v12 = 10.0f;
  at<f32>(a2, 12) = (f32)(at<f32>(a2, 12) - mem<f32>(a2)) / 10.0f;
  at<f32>(a2, 16) = (f32)(at<f32>(a2, 16) - at<f32>(a2, 4)) / (f32)v12;
  v13 = at<f32>(a2, 20);
  at<f32>(a2, 20) = (f32)(at<f32>(a2, 20) - at<f32>(a2, 8)) / (f32)v12;
  v26 = (s32)at<f32>(a1, 24);
  at<u16>(a2, 44) = P((u16)(s64)(v26));
  return (f32)v13;
}

// 8016E004 move_220__FP13PARTICLE_WORKP7part_st
s32 move_220(u8* a1, u8* a2) {
    s32 result = 0;

  mem<f32>(a2) = mem<f32>(a2) + at<f32>(a2, 12);
  at<f32>(a2, 4) = at<f32>(a2, 4) + at<f32>(a2, 16);
  at<f32>(a2, 8) = at<f32>(a2, 8) + at<f32>(a2, 20);
  if ( at<u16>(a2, 50) )
  {
    if ( at<f32>(a2, 4) < (f64)-5000.0f )
      ++at<u16>(a2, 48);
  }
  else
  {
    at<u16>(a2, 48) -= 10;
    if ( at<s16>(a2, 48) <= 0 )
      { at<u16>(a2, 48) = 0; at<u16>(a2, 50) = 1; }
  }
  if ( at<f32>(a2, 4) < (f64)-10000.0f || at<s16>(a2, 48) >= 100 )
    at<u16>(a2, 30) = 1;
  result = set_rgba(at<u32>(a1, 96), at<u16>(a2, 48));
  at<u32>(a2, 36) = P(result);
  return result;
}

// 8016E0E4 init_220__FP13PARTICLE_WORKP7part_sti
s32 init_220(u8* a1, u8* a2, s32 a3) {
    s32 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    s32 v11 = 0;
    f64 v14 = 0;
    s32 v15 = 0;
    f64 v16 = 0;
    f64 v17 = 0;
    f64 v18 = 0;
    f64 v19 = 0;
  v14 = ((game_rand() % 360) << 16) ^ 0x80000000;
  v6 = (s16)rnd(mem<s16>(mem<u32>(a1 + 92)));
  v15 = (s32)(((f64)(s32)(((u32)(s64)(v14)) ^ 0x80000000)) / 360.0);
  v7 = get_cos(v15);
  v16 = v6 ^ 0x80000000;
  v8 = 0.0f;
  mem<f32>(a2) = (f32)((f64)(s32)(((u32)(s64)(v16)) ^ 0x80000000)) * (f32)v7;
  at<f32>(a2, 4) = v8;
  v9 = get_sin(v15);
  v17 = v6 ^ 0x80000000;
  at<f32>(a2, 8) = (f32)((f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000)) * (f32)v9;
  v18 = rnd(10) ^ 0x80000000;
  v10 = (f32)((f64)(s32)(((u32)(s64)(v18)) ^ 0x80000000));
  v19 = rnd(10) ^ 0x80000000;
  set_vector3d(P(a2 + 12), (f32)((f64)(s32)(((u32)(s64)(v19)) ^ 0x80000000)), -30.0f, v10);
  rot_trans_vect(P(a2), P(a2), P(a1 + 32));
  if ( at<f32>(a1, 16) > (f64)0.0f )
  {
    v11 = game_rand();
    at<f32>(a2, 4) = at<f32>(a2, 4) + (f32)((f64)(s32)((6000 * (v11 / 6000) - v11)));
  }
  at<u16>(a2, 44) = P((u32)(s32)at<f32>(a1, 24) >> 16);
  at<u16>(a2, 48) = 100;
  at<u16>(a2, 50) = 0;
  return 100;
}

// 8016E2F0 move_230__FP13PARTICLE_WORKP7part_st
s32 move_230(u8* a1, u8* a2) {
    f64 v2 = 0;

  v2 = 1.1f;
  ++at<u16>(a2, 48);
  mem<f32>(a2) = ppc_fmadds(at<f32>(a2, 12), at<f32>(a2, 56), mem<f32>(a2));
  at<f32>(a2, 8) = ppc_fmadds(at<f32>(a2, 20), at<f32>(a2, 56), at<f32>(a2, 8));
  at<f32>(a2, 4) = ppc_fmadds(at<f32>(a2, 16), at<f32>(a2, 56), at<f32>(a2, 4));
  if ( at<f32>(a2, 56) <= v2 )
    at<f32>(a2, 56) = 1.0f;
  else
    at<f32>(a2, 56) = at<f32>(a2, 56) / 1.15f;
  if ( at<s16>(a2, 48) > 20 )
  {
    at<u16>(a2, 44) -= 3;
    if ( at<s16>(a2, 44) < 5 )
      at<u16>(a2, 30) = 1;
  }
  if ( at<s16>(a2, 48) <= 20 )
  {
    at<u32>(a2, 36) = P(at<u32>(a1, 96));
  }
  else
  {
    at<u32>(a2, 36) = P(set_rgba(at<u32>(a1, 96), at<u16>(a2, 50)));
    a1 = P((u8*)at<s16>(a2, 50));
    at<u16>(a2, 50) = P((u16)a1 + 6);
    if ( at<s16>(a2, 50) >= 100 || at<s16>(a2, 44) < 5 )
      at<u16>(a2, 30) = 1;
  }
  return (s32)a1;
}

// 8016E408 init_230__FP13PARTICLE_WORKP7part_sti
s32 init_230(u8* a1, u8* a2, s32 a3) {
    alignas(8) u8 frame_[200] = {};  // original stack layout
    VECTOR3D (&v12)[16] = *reinterpret_cast<VECTOR3D (*)[16]>(frame_ + 8);
    f64& v13 = *reinterpret_cast<f64*>(frame_ + 24);
    f64& v14 = *reinterpret_cast<f64*>(frame_ + 32);
    f64& v15 = *reinterpret_cast<f64*>(frame_ + 40);
    f64& v16 = *reinterpret_cast<f64*>(frame_ + 48);
    f64 v6 = 0;
    s32 v7 = 0;
    f64 v8 = 0;
    s32 result = 0;
    f64 v10 = 0;

  v6 = mem<f32>(mem<u32>(a1 + 92));
  at<u16>(a2, 48) = 0;
  at<u16>(a2, 50) = 0;
  v7 = game_rand();
  v8 = 120.0f;
  at<u16>(a2, 54) = P(v7 % 360);
  at<f32>(a2, 56) = v8;
  v13 = rnd(100) ^ 0x80000000;
  at<f32>(a2, 12) = 1.2 * (f32)((f32)((f64)(s32)(((u32)(s64)(v13)) ^ 0x80000000)) / 100.0f);
  v14 = rnd(100) ^ 0x80000000;
  at<f32>(a2, 16) = 1.2 * (f32)((f32)((f64)(s32)(((u32)(s64)(v14)) ^ 0x80000000)) / 100.0f);
  v15 = rnd(100) ^ 0x80000000;
  at<f32>(a2, 20) = 1.2 * (f32)((f32)((f64)(s32)(((u32)(s64)(v15)) ^ 0x80000000)) / 100.0f);
  unit_vector3d(P(v12));
  rot_trans_vect(P(v12), P(v12), P(mem<u32>(a1 + 80)));
  v10 = 0.0f;
  mem<f32>(a2) = 0.0f;
  at<f32>(a2, 4) = v6;
  at<f32>(a2, 8) = v10;
  v16 = (s32)at<f32>(a1, 24);
  at<u16>(a2, 44) = P((u16)(s64)(v16));
  return result;
}

// 8016E584 move_240__FP13PARTICLE_WORKP7part_st
f32 move_240(u8* a1, u8* a2) {
    alignas(8) u8 frame_[2312] = {};  // original stack layout
    MATRIX (&v16)[48] = *reinterpret_cast<MATRIX (*)[48]>(frame_ + 8);
    f64& v17 = *reinterpret_cast<f64*>(frame_ + 56);
    s32& v19 = *reinterpret_cast<s32*>(frame_ + 68);
    f64& v20 = *reinterpret_cast<f64*>(frame_ + 72);
    s32& v22 = *reinterpret_cast<s32*>(frame_ + 84);
    f64& v23 = *reinterpret_cast<f64*>(frame_ + 88);
    s16 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    f64 v7 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    s32 v11 = 0;
    f64 v12 = 0;
    s32 v13 = 0;
    f64 v14 = 0;

  v4 = at<u16>(a2, 54);
  at<u16>(a2, 54) = P(v4 + 1);
  if ( v4 <= 0 )
  {
    unit_matrix(P(v16));
    rot_z_matrix(at<u16>(a2, 48), P(v16));
    mul_matrix(P(a1 + 32), P(v16), P(v16));
    rot_vect(P(a2 + 12), P(a2), P(v16));
    v13 = at<s16>(a2, 50);
    v14 = at<f32>(a1, 24);
    v23 = v13 ^ 0x80000000;
    v12 = 0.0f;
    v22 = (s32)(v14 - 255.0 - ((f64)(s32)(((u32)(s64)(v23)) ^ 0x80000000)));
    at<u16>(a2, 44) = P(v22);
  }
  else
  {
    v5 = at<s16>(a2, 52);
    v17 = v5 ^ 0x80000000;
    at<f32>(a2, 12) = at<f32>(a2, 12) - (f32)((f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000));
    unit_matrix(P(v16));
    rot_z_matrix(at<u16>(a2, 48), P(v16));
    mul_matrix(P(a1 + 32), P(v16), P(v16));
    rot_vect(P(a2 + 12), P(a2), P(v16));
    if ( at<f32>(a2, 12) < (f64)0.0f )
      at<u16>(a2, 30) = 1;
    v6 = at<s16>(a2, 50);
    v7 = at<f32>(a1, 24);
    v17 = v6 ^ 0x80000000;
    v9 = 2.8;
    v10 = 0.0f;
    v19 = (s32)(v7 - 255.0 - ((f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000)));
    at<u16>(a2, 44) = P(v19);
    v20 = at<s16>(a2, 50) ^ 0x80000000;
    v22 = (s32)((f64)(s32)(((u32)(s64)(v20)) ^ 0x80000000) + v9);
    at<u16>(a2, 50) = P(v22);
    v11 = at<s16>(a2, 56);
    v12 = at<f32>(a2, 12);
    v23 = (v11 / 2) ^ 0x80000000;
    if ( v12 < v10 )
      v12 = (f32)((f32)v12 * -1.0f);
    if ( v12 < (f32)((f64)(s32)(((u32)(s64)(v23)) ^ 0x80000000)) && (u16)v11 )
    {
      at<s16>(a2, 52) /= 3;
      at<u16>(a2, 56) = 0;
    }
  }
  at<u32>(a2, 36) = P(at<u32>(a1, 96));
  return (f32)v12;
}

// 8016E7A4 init_240__FP13PARTICLE_WORKP7part_sti
f32 init_240(u8* a1, u8* a2, s32 a3) {
    s32 v4 = 0;
    f64 v5 = 0;
    s32 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v10 = 0;
    f64 v11 = 0;

  v4 = game_rand();
  v5 = 0.0f;
  v10 = (v4 % 1000 + 1000) ^ 0x80000000;
  at<f32>(a2, 12) = (f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000);
  at<f32>(a2, 16) = v5;
  at<f32>(a2, 20) = v5;
  v6 = game_rand();
  v7 = 1500.0f;
  v11 = ((v6 % 360) << 16) ^ 0x80000000;
  at<u16>(a2, 48) = P((s32)(((f64)(s32)(((u32)(s64)(v11)) ^ 0x80000000)) / 360.0));
  at<u16>(a2, 50) = 0;
  v8 = at<f32>(a2, 12);
  if ( v8 <= v7 )
  {
    if ( v8 <= 1000.0f )
    {
      if ( v8 > 500.0f )
        at<u16>(a2, 52) = 50;
    }
    else
    {
      at<u16>(a2, 52) = 60;
    }
  }
  else
  {
    at<u16>(a2, 52) = 90;
  }
  at<u16>(a2, 54) = 0;
  at<u16>(a2, 56) = P((u32)(s32)at<f32>(a2, 12) >> 16);
  return (f32)v8;
}

// 8016E8EC move_250__FP13PARTICLE_WORKP7part_st
s32 move_250(u8* a1, u8* a2) {
    s32 result = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;

  result = at<s16>(a2, 52) - 1;
  at<u16>(a2, 52) = P(result);
  if ( (s16)result <= 0 )
  {
    result = at<s16>(a2, 52);
    if ( (u16)result )
    {
      if ( result < -5 )
      {
        v7 = 0.16333334f;
        at<u32>(a2, 36) = -1;
        mem<f32>(a2) = mem<f32>(a2) + at<f32>(a2, 12);
        at<f32>(a2, 4) = at<f32>(a2, 4) + at<f32>(a2, 16);
        at<f32>(a2, 8) = at<f32>(a2, 8) + at<f32>(a2, 20);
        at<f32>(a2, 16) = at<f32>(a2, 16) + (f32)v7;
        at<u16>(a2, 48) += at<u16>(a2, 50);
        if ( at<s16>(a2, 48) >= game_rand() % 100 + 100 )
          at<u16>(a2, 48) = 0;
        at<u16>(a2, 44) = P(at<u16>(a2, 48));
        result = (game_rand() % 100 + 100) / 2;
        if ( at<s16>(a2, 48) <= result )
          at<u16>(a2, 44) = 0;
      }
    }
    else
    {
      set_vector3d(P(a2 + 12), 0.0f, 0.0f, 0.0f);
      at<u16>(a2, 44) = P((u32)(s32)at<f32>(a1, 24) >> 16);
      at<u16>(a2, 48) = P(game_rand() % 100 + 100);
      result = game_rand() % 5;
      at<u16>(a2, 50) = P(result + 5);
    }
  }
  else
  {
    v5 = 0.16333334f;
    at<u32>(a2, 36) = -1;
    mem<f32>(a2) = mem<f32>(a2) + at<f32>(a2, 12);
    at<f32>(a2, 4) = at<f32>(a2, 4) + at<f32>(a2, 16);
    at<f32>(a2, 8) = at<f32>(a2, 8) + at<f32>(a2, 20);
    at<f32>(a2, 16) = at<f32>(a2, 16) + (f32)v5;
    if ( at<s16>(a2, 46) >= 20 )
    {
      v6 = 0.98f;
      at<f32>(a2, 12) = at<f32>(a2, 12) * 0.98f;
      at<f32>(a2, 16) = at<f32>(a2, 16) * (f32)v6;
      at<f32>(a2, 20) = at<f32>(a2, 20) * (f32)v6;
    }
    if ( at<s16>(a2, 46) >= 20 )
    {
      result = at<s16>(a2, 50);
      at<u16>(a2, 48) -= result;
    }
    at<u16>(a2, 44) = P(at<u16>(a2, 48));
  }
  return result;
}

// 8016EB54 init_250__FP13PARTICLE_WORKP7part_sti
s32 init_250(u8* a1, u8* a2, s32 a3) {
    s16 v5 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 result = 0;
    f64 v13 = 0;

  v5 = game_rand();
  v7 = 10.0f;
  v8 = 0.0f;
  at<u16>(a2, 48) = P(v5 % 70 + 70);
  v13 = at<s16>(a2, 48) ^ 0x80000000;
  at<u16>(a2, 50) = P((s32)(f32)((f32)((f64)(s32)(((u32)(s64)(v13)) ^ 0x80000000)) / (f32)v7));
  at<u16>(a2, 52) = 30;
  mem<f32>(a2) = v8;
  at<f32>(a2, 4) = v8;
  at<f32>(a2, 8) = v8;
  rot_trans_vect(P(a2), P(a2), P(mem<u32>(a1 + 80)));
  v9 = game_rand();
  set_vector3d( P(a2 + 12), (f32)((f64)(s32)((v9 % 80 + 10))), 0.0f, 0.0f);
  unit_matrix(P(a1 + 32));
  v10 = game_rand();
  rot_y_matrix( (s32)(((f64)(s32)(((v10 % 60) << 16))) / 360.0), P(a1 + 32));
  v11 = game_rand();
  rot_x_matrix( (s32)(((f64)(s32)(((v11 % 360) << 16))) / 360.0), P(a1 + 32));
  rot_z_matrix(-5461, P(a1 + 32));
  rot_trans_vect(P(a2 + 12), P(a2 + 12), P(a1 + 32));
  rot_vect(P(a2 + 12), P(a2 + 12), P(mem<u32>(a1 + 80)));
  at<u16>(a2, 44) = P(at<u16>(a2, 48));
  return result;
}

// 8016ED70 move_260__FP13PARTICLE_WORKP7part_st
s32 move_260(u8* a1, u8* a2) {
    s32 result = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    s32 v7 = 0;
    s32* v8 = nullptr;
    s32 v9 = 0;

  result = at<s16>(a2, 52) - 1;
  at<u16>(a2, 52) = P(result);
  if ( (result & 0x8000u) != 0 )
  {
    v5 = 0.16333334f;
    at<u16>(a2, 52) = 0;
    at<f32>(a2, 4) = at<f32>(a2, 4) + at<f32>(a2, 16);
    at<f32>(a2, 16) = at<f32>(a2, 16) + (f32)v5;
    at<u16>(a2, 48) += at<u16>(a2, 50);
    if ( at<s16>(a2, 48) >= game_rand() % 200 + 200 )
      at<u16>(a2, 48) = 0;
    at<u16>(a2, 44) = P(at<u16>(a2, 48));
    if ( at<s16>(a2, 48) <= (game_rand() % 200 + 200) / 2 )
      at<u16>(a2, 44) = 0;
    v6 = at<f32>(a2, 4);
    if ( v6 <= 14250.0 )
    {
      if ( v6 <= 12500.0 )
      {
        if ( v6 <= 10000.0 )
          v7 = set_loword(v7, 0);
        else
          v7 = (s32)((v6 - 10000.0) * 0.5);
      }
      else
      {
        v7 = set_loword(v7, (s32)ppc_fmadd((v6 - 12500.0), 0.5, 50.0));
      }
    }
    else
    {
      v7 = set_loword(v7, 100);
    }
    v8 = P(mem<u32>(a1 + 92));
    if ( v8 )
      v9 = mem<s32>(v8);
    else
      v9 = 4;
    result = set_rgba(mem<s32>(gc<u8>(0x8037C430) + 4 * (v9)), v7);
    at<u32>(a2, 36) = P(result);
  }
  return result;
}

// 8016EF1C init_260__FP13PARTICLE_WORKP7part_sti
f32 init_260(u8* a1, u8* a2, s32 a3) {
    s32 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    s32 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    s32 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    f64 v17 = 0;

  v5 = (s32)(((f64)(s32)(((game_rand() % 360) << 16))) / 360.0);
  at<u16>(a2, 48) = P(game_rand() % 200 + 200);
  at<u16>(a2, 50) = P(game_rand() % 5 + 5);
  at<u16>(a2, 52) = P(game_rand() % 60);
  v6 = get_cos(v5);
  v7 = v6;
  v8 = game_rand();
  v9 = 0.0f;
  mem<f32>(a2) = (f32)((f64)(s32)((v8 % 360))) * (f32)v7;
  at<f32>(a2, 4) = v9;
  v10 = get_sin(v5);
  v11 = v10;
  v12 = game_rand();
  v13 = 0.0f;
  v17 = (v12 % 360) ^ 0x80000000;
  v14 = (f32)((f32)((f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000)) * (f32)v11);
  at<f32>(a2, 8) = (f32)((f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000)) * (f32)v11;
  at<f32>(a2, 12) = v13;
  at<f32>(a2, 16) = v13;
  at<f32>(a2, 20) = v13;
  at<u16>(a2, 44) = P(at<u16>(a2, 48));
  return (f32)v14;
}

// 8016F10C move_270__FP13PARTICLE_WORKP7part_st
s32 move_270(u8* a1, u8* a2) {
    alignas(8) u8 frame_[128] = {};  // original stack layout
    f32& v14 = *reinterpret_cast<f32*>(frame_ + 8);
    f32& v15 = *reinterpret_cast<f32*>(frame_ + 12);
    f32& v16 = *reinterpret_cast<f32*>(frame_ + 16);
    s64& v17 = *reinterpret_cast<s64*>(frame_ + 24);
    f64& v18 = *reinterpret_cast<f64*>(frame_ + 32);
    f64& v19 = *reinterpret_cast<f64*>(frame_ + 40);
    f64& v20 = *reinterpret_cast<f64*>(frame_ + 48);
    s32& v22 = *reinterpret_cast<s32*>(frame_ + 60);
    f64& v23 = *reinterpret_cast<f64*>(frame_ + 64);
    f64& v24 = *reinterpret_cast<f64*>(frame_ + 72);
    s32& v26 = *reinterpret_cast<s32*>(frame_ + 84);
    f64& v27 = *reinterpret_cast<f64*>(frame_ + 88);
    f64& v28 = *reinterpret_cast<f64*>(frame_ + 96);
    s32& v30 = *reinterpret_cast<s32*>(frame_ + 108);
    f64& v31 = *reinterpret_cast<f64*>(frame_ + 112);
    f64 v4 = 0;
    s16 v5 = 0;
    s32 v6 = 0;
    f64 v8 = 0;
    s32 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;

  v17 = (u32)((at<s16>(a2, 54) * at<s16>(a2, 54) + at<s16>(a2, 56) * at<s16>(a2, 56) + at<s16>(a2, 58) * at<s16>(a2, 58)) ^ 0x80000000);
  v4 = get_sqrt((f32)((f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000)));
  v14 = mem<f32>(gc<u8>(0x80270298));
  v15 = mem<f32>(gc<u8>(0x8027029C));
  v16 = mem<f32>(gc<u8>(0x802702A0));
  v5 = at<u16>(a2, 48) - 1;
  at<u16>(a2, 48) = P(v5);
  if ( v5 > 0 )
  {
    at<u16>(a2, 44) = 0;
  }
  else
  {
    if ( v4 > 50.0f )
      at<u16>(a2, 44) = 127;
    else
      at<u16>(a2, 44) = 0;
    v6 = at<s16>(a2, 54);
    v8 = 0.1f;
    v17 = -v6 ^ 0x80000000;
    at<f32>(a2, 12) = 0.1f * (f32)((f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000));
    v9 = at<s16>(a2, 56);
    v18 = -v9 ^ 0x80000000;
    at<f32>(a2, 16) = (f32)v8 * (f32)((f64)(s32)(((u32)(s64)(v18)) ^ 0x80000000));
    v19 = -at<s16>(a2, 58) ^ 0x80000000;
    at<f32>(a2, 20) = (f32)v8 * (f32)((f64)(s32)(((u32)(s64)(v19)) ^ 0x80000000));
    v10 = at<f32>(a2, 12);
    v20 = at<s16>(a2, 54) ^ 0x80000000;
    v22 = (s32)(f32)((f32)((f64)(s32)(((u32)(s64)(v20)) ^ 0x80000000)) + (f32)v10);
    at<u16>(a2, 54) = P(v22);
    v23 = at<s16>(a2, 54) ^ 0x80000000;
    v14 = (f64)(s32)(((u32)(s64)(v23)) ^ 0x80000000);
    v11 = at<f32>(a2, 16);
    v24 = at<s16>(a2, 56) ^ 0x80000000;
    v26 = (s32)(f32)((f32)((f64)(s32)(((u32)(s64)(v24)) ^ 0x80000000)) + (f32)v11);
    at<u16>(a2, 56) = P(v26);
    v27 = at<s16>(a2, 56) ^ 0x80000000;
    v15 = (f64)(s32)(((u32)(s64)(v27)) ^ 0x80000000);
    v12 = at<f32>(a2, 20);
    v28 = at<s16>(a2, 58) ^ 0x80000000;
    v30 = (s32)(f32)((f32)((f64)(s32)(((u32)(s64)(v28)) ^ 0x80000000)) + (f32)v12);
    at<u16>(a2, 58) = P(v30);
    v31 = at<s16>(a2, 58) ^ 0x80000000;
    v16 = (f64)(s32)(((u32)(s64)(v31)) ^ 0x80000000);
    rot_trans_vect(P((u8*)&v14), P(a2), P(mem<u32>(a1 + 80)));
  }
  at<u32>(a2, 36) = 855585535;
  return 855572480;
}

// 8016F35C init_270__FP13PARTICLE_WORKP7part_sti
s32 init_270(u8* a1, u8* a2, s32 a3) {
    alignas(8) u8 frame_[2312] = {};  // original stack layout
    MATRIX (&v9)[48] = *reinterpret_cast<MATRIX (*)[48]>(frame_ + 8);
    s64& v10 = *reinterpret_cast<s64*>(frame_ + 56);
    s64& v11 = *reinterpret_cast<s64*>(frame_ + 64);
    s32& v13 = *reinterpret_cast<s32*>(frame_ + 76);
    s64& v14 = *reinterpret_cast<s64*>(frame_ + 80);
    s32& v16 = *reinterpret_cast<s32*>(frame_ + 92);
    s32& v18 = *reinterpret_cast<s32*>(frame_ + 100);
    s32& v20 = *reinterpret_cast<s32*>(frame_ + 108);
    s32& v22 = *reinterpret_cast<s32*>(frame_ + 116);
    s32& v24 = *reinterpret_cast<s32*>(frame_ + 124);
    f64 v3 = 0;
    s16 v4 = 0;
    f64 v7 = 0;
    s32 result = 0;

  v3 = 0.0f;
  v4 = a3;
  mem<f32>(a2) = 0.0f;
  at<f32>(a2, 4) = v3;
  v10 = (u32)((game_rand() % 1500) ^ 0x80000000);
  at<f32>(a2, 8) = (f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000);
  unit_matrix(P(v9));
  v11 = (u32)(((game_rand() % 60 + 180) << 16) ^ 0x80000000);
  v13 = (s32)(((f64)(s32)(((u32)(s64)(v11)) ^ 0x80000000)) / 360.0);
  rot_y_matrix(v13, P(v9));
  v14 = (u32)(((game_rand() % 360) << 16) ^ 0x80000000);
  v16 = (s32)(((f64)(s32)(((u32)(s64)(v14)) ^ 0x80000000)) / 360.0);
  rot_z_matrix(v16, P(v9));
  rot_trans_vect(P(a2), P(a2), P(v9));
  v7 = 0.0f;
  v18 = (s32)mem<f32>(a2);
  at<u16>(a2, 54) = P(v18);
  v20 = (s32)at<f32>(a2, 4);
  at<u16>(a2, 56) = P(v20);
  v22 = (s32)at<f32>(a2, 8);
  at<u16>(a2, 58) = P(v22);
  at<f32>(a2, 12) = v7;
  at<f32>(a2, 16) = v7;
  at<f32>(a2, 20) = v7;
  v24 = (s32)at<f32>(a1, 24);
  at<u16>(a2, 44) = P(v24);
  at<u16>(a2, 48) = P(v4);
  result = at<s16>(a2, 48);
  at<u16>(a2, 48) = P(result + 1);
  return result;
}

// 8016F540 move_280__FP13PARTICLE_WORKP7part_st
s32 move_280(u8* a1, u8* a2) {
    s16 v5 = 0;
    s64 v6 = 0;
    f64 v7 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    f64 v17 = 0;
    f64 v18 = 0;
    f64 v19 = 0;
    f64 v20 = 0;
    f64 v21 = 0;
  v5 = at<u16>(a2, 48) - 1;
  v6 = (u32)(at<s16>(a2, 56) ^ 0x80000000);
  at<u16>(a2, 48) = P(v5);
  v7 = (f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000));
  if ( v5 > 0 )
  {
    at<u16>(a2, 44) = 0;
  }
  else
  {
    if ( v7 < 500.0f )
      at<u16>(a2, 44) = 127;
    else
      at<u16>(a2, 44) = 0;
    at<u16>(a2, 52) += at<u16>(a2, 54);
    v9 = 360.0;
    v17 = at<s16>(a2, 52) ^ 0x80000000;
    at<u16>(a2, 52) = P((s32)(f32)((f32)((f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000)) * 0.95f));
    at<f32>(a2, 12) = at<f32>(a2, 12) - at<f32>(a2, 16);
    v18 = (at<s16>(a2, 50) << 16) ^ 0x80000000;
    v10 = get_cos((s32)(((f64)(s32)(((u32)(s64)(v18)) ^ 0x80000000)) / v9));
    v19 = at<s16>(a2, 52) ^ 0x80000000;
    v12 = 360.0;
    mem<f32>(a2) = (f32)((f64)(s32)(((u32)(s64)(v19)) ^ 0x80000000)) * (f32)v10;
    v20 = (at<s16>(a2, 50) << 16) ^ 0x80000000;
    v13 = get_sin((s32)(((f64)(s32)(((u32)(s64)(v20)) ^ 0x80000000)) / v12));
    v21 = at<s16>(a2, 52) ^ 0x80000000;
    v14 = 200.0f;
    at<f32>(a2, 4) = (f32)((f64)(s32)(((u32)(s64)(v21)) ^ 0x80000000)) * (f32)v13;
    at<f32>(a2, 8) = (f32)v14 + at<f32>(a2, 12);
    v15 = get_sqrt((f32)((f32)(at<f32>(a2, 8) * at<f32>(a2, 8)) + (f32)((f32)(mem<f32>(a2) * mem<f32>(a2)) + (f32)(at<f32>(a2, 4) * at<f32>(a2, 4)))));
    at<u16>(a2, 56) = P((s32)(f32)((f32)v15 - 200.0f));
    rot_trans_vect(P(a2), P(a2), P(mem<u32>(a1 + 80)));
  }
  at<u32>(a2, 36) = 855585535;
  return 855572480;
}

// 8016F750 init_280__FP13PARTICLE_WORKP7part_sti
f32 init_280(u8* a1, u8* a2, s32 a3) {
    u32 v4 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    f64 v15 = 0;
    f64 v16 = 0;
    f64 v17 = 0;
    f64 v18 = 0;

  at<u16>(a2, 48) = P(a3 + 1);
  at<u16>(a2, 50) = P(12 * a3);
  at<u16>(a2, 52) = 50;
  at<u16>(a2, 54) = P(rnd(96));
  v4 = game_rand();
  v6 = 360.0;
  v15 = -(rol32((v4 << 27) - (v4 >> 31), 5) + (v4 >> 31) + 32) ^ 0x80000000;
  at<f32>(a2, 16) = (f64)(s32)(((u32)(s64)(v15)) ^ 0x80000000);
  at<u16>(a2, 58) = 0;
  v16 = (at<s16>(a2, 50) << 16) ^ 0x80000000;
  v7 = get_cos((s32)(((f64)(s32)(((u32)(s64)(v16)) ^ 0x80000000)) / v6));
  v17 = at<s16>(a2, 52) ^ 0x80000000;
  v9 = 360.0;
  mem<f32>(a2) = (f32)((f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000)) * (f32)v7;
  v18 = (at<s16>(a2, 50) << 16) ^ 0x80000000;
  v10 = get_sin((s32)(((f64)(s32)(((u32)(s64)(v18)) ^ 0x80000000)) / v9));
  v11 = 200.0f;
  v12 = 0.0f;
  v13 = (f32)((f32)((f64)(s32)(at<s16>(a2, 52))) * (f32)v10);
  at<f32>(a2, 4) = v13;
  at<f32>(a2, 8) = v11;
  at<f32>(a2, 12) = v12;
  at<u16>(a2, 44) = 127;
  return (f32)v13;
}
