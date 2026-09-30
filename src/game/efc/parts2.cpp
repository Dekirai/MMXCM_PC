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

  mem<u16>(a2 + 50) = P(mem<u32>(mem<u32>(a1 + 92)));
  if ( mem<u16>(a2 + 50) )
  {
    if ( a3 > 30 )
    {
      if ( a3 > 70 )
      {
        if ( a3 > 120 )
        {
          if ( a3 > 180 )
            mem<u16>(a2 + 48) = P(a3 - 130);
          else
            mem<u16>(a2 + 48) = P((a3 - 120) / 3 + 30);
        }
        else
        {
          mem<u16>(a2 + 48) = P((a3 - 70) / 5 + 20);
        }
      }
      else
      {
        mem<u16>(a2 + 48) = P((a3 - 30) / 4 + 10);
      }
    }
    else
    {
      mem<u16>(a2 + 48) = P(a3 / 3);
    }
  }
  else if ( a3 > 50 )
  {
    if ( a3 > 110 )
    {
      if ( a3 > 160 )
        mem<u16>(a2 + 48) = P((a3 - 160) / 4 + 80);
      else
        mem<u16>(a2 + 48) = P((a3 - 110) / 5 + 70);
    }
    else
    {
      mem<u16>(a2 + 48) = P((a3 - 50) / 3 + 50);
    }
  }
  else
  {
    mem<u16>(a2 + 48) = P(a3);
  }
  unit_vector3d(P(a2));
  rot_trans_vect(P(a2), P(a2), P(a1 + 32));
  G<s16>(0x805ABE30) += rand() % 20 + 16;
  v5 = rand();
  v22 = (G<s16>(0x805ABE30) << 16) ^ 0x80000000;
  v6 = (s16)(v5 % 400 + 100);
  v7 = get_cos((s32)(((f64)(s32)((G<s16>(0x805ABE30) << 16))) / 360.0));
  v23 = v6 ^ 0x80000000;
  v9 = 360.0;
  mem<f32>(a2) = (f32)((f32)((f64)(s32)(v6)) * (f32)v7) + mem<f32>(a2);
  v24 = (G<s16>(0x805ABE30) << 16) ^ 0x80000000;
  v10 = get_sin((s32)(((f64)(s32)((G<s16>(0x805ABE30) << 16))) / v9));
  v25 = v6 ^ 0x80000000;
  v11 = 0.0f;
  mem<f32>(a2 + 8) = (f32)((f32)((f64)(s32)(v6)) * (f32)v10) + mem<f32>(a2 + 8);
  mem<f32>(a2 + 12) = v11;
  v12 = rand();
  v13 = 0.0f;
  v26 = -(v12 % 90 + 100) ^ 0x80000000;
  mem<f32>(a2 + 16) = (f64)(s32)(-(v12 % 90 + 100));
  mem<f32>(a2 + 20) = v13;
  v14 = rand();
  v16 = 100.0f;
  v17 = mem<f32>(a1 + 24);
  v18 = 0.5f;
  mem<f32>(a2 + 52) = mem<f32>(a2 + 4);
  v27 = (v14 % 50) ^ 0x80000000;
  v19 = (f32)((f32)v17 * (f32)((f32)v18 + (f32)((f32)((f64)(s32)((v14 % 50))) / (f32)v16)));
  if ( mem<u16>(a2 + 50) )
  {
    v20 = -1.0f;
    mem<f32>(a2 + 4) = mem<f32>(a2 + 4) - 2900.0f;
    v18 = mem<f32>(a2 + 16);
    mem<f32>(a2 + 16) = mem<f32>(a2 + 16) * (f32)v20;
  }
  else
  {
    mem<f32>(a2 + 4) = mem<f32>(a2 + 4) - (f32)v16;
  }
  mem<u16>(a2 + 44) = P((s32)v19);
  return reinterpret_cast<f32*>(&v18)[1];
}

// 8016DC9C move_210__FP13PARTICLE_WORKP7part_st
s32 move_210(u8* a1, u8* a2) {
    f64 v2 = 0;
    f64 v3 = 0;

  v2 = 2.0;
  v3 = 0.05f;
  ++mem<u16>(a2 + 48);
  mem<f32>(a2) = mem<f32>(a2) + mem<f32>(a2 + 12);
  mem<f32>(a2 + 4) = mem<f32>(a2 + 4) - mem<f32>(a2 + 16);
  mem<f32>(a2 + 8) = mem<f32>(a2 + 8) + mem<f32>(a2 + 20);
  mem<f32>(a2 + 16) = mem<f32>(a2 + 16) - (v2 + mem<f32>(a2 + 56));
  mem<f32>(a2 + 56) = mem<f32>(a2 + 56) + (f32)v3;
  if ( mem<s16>(a2 + 48) > 40 )
  {
    mem<u16>(a2 + 44) -= 3;
    if ( mem<s16>(a2 + 44) < 5 )
      mem<u16>(a2 + 30) = 1;
  }
  if ( mem<s16>(a2 + 48) <= 30 )
  {
    mem<u32>(a2 + 36) = P(mem<u32>(a1 + 96));
  }
  else
  {
    mem<u32>(a2 + 36) = P(set_rgba(P(mem<u32>(a1 + 96)), mem<u16>(a2 + 50)));
    a1 = P((u8*)mem<s16>(a2 + 50));
    mem<u16>(a2 + 50) = P((u16)a1 + 2);
    if ( mem<s16>(a2 + 50) >= 100 || mem<s16>(a2 + 44) < 5 )
      mem<u16>(a2 + 30) = 1;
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

  mem<u16>(a2 + 48) = 0;
  v6 = 1.25f;
  mem<u16>(a2 + 50) = 0;
  v8 = 0.1f;
  mem<f32>(a2 + 52) = v6;
  mem<f32>(a2 + 56) = v8;
  rand();
  unit_matrix(P(v16));
  unit_vector3d(P(a2));
  v17 = rnd(200) ^ 0x80000000;
  trans_matrix( (f32)(200.0f + (f32)((f64)(s32)(rnd(200)))), 0.0f, 0.0f, P(v16));
  v9 = rnd(10);
  a3 *= 10;
  v18 = ((a3 + v9) << 16) ^ 0x80000000;
  v20 = (s32)(((f64)(s32)(((a3 + v9) << 16))) / 360.0);
  rot_y_matrix(v20, P(v16));
  rot_trans_vect(P(a2), P(a2), P(v16));
  unit_matrix(P(v16));
  unit_vector3d(P(a2 + 12));
  v21 = (rand() % 500) ^ 0x80000000 | 0x4330000000000000LL;
  v10 = (f32)(1000.0f + (f32)((f64)(s32)((rand() % 500))));
  v22 = rnd(200) ^ 0x80000000;
  trans_matrix((f32)(600.0f + (f32)((f64)(s32)(rnd(200)))), v10, 0.0f, P(v16));
  v11 = rnd(10);
  v23 = ((a3 + v11) << 16) ^ 0x80000000;
  v25 = (s32)(((f64)(s32)(((a3 + v11) << 16))) / 360.0);
  rot_y_matrix(v25, P(v16));
  rot_trans_vect(P(a2 + 12), P(a2 + 12), P(v16));
  v12 = 10.0f;
  mem<f32>(a2 + 12) = (f32)(mem<f32>(a2 + 12) - mem<f32>(a2)) / 10.0f;
  mem<f32>(a2 + 16) = (f32)(mem<f32>(a2 + 16) - mem<f32>(a2 + 4)) / (f32)v12;
  v13 = mem<f32>(a2 + 20);
  mem<f32>(a2 + 20) = (f32)(mem<f32>(a2 + 20) - mem<f32>(a2 + 8)) / (f32)v12;
  v26 = (s32)mem<f32>(a1 + 24);
  mem<u16>(a2 + 44) = P(loword(v26));
  return reinterpret_cast<f32*>(&v13)[1];
}

// 8016E004 move_220__FP13PARTICLE_WORKP7part_st
s32 move_220(u8* a1, u8* a2) {
    s32 result = 0;

  mem<f32>(a2) = mem<f32>(a2) + mem<f32>(a2 + 12);
  mem<f32>(a2 + 4) = mem<f32>(a2 + 4) + mem<f32>(a2 + 16);
  mem<f32>(a2 + 8) = mem<f32>(a2 + 8) + mem<f32>(a2 + 20);
  if ( mem<u16>(a2 + 50) )
  {
    if ( mem<f32>(a2 + 4) < (f64)-5000.0f )
      ++mem<u16>(a2 + 48);
  }
  else
  {
    mem<u16>(a2 + 48) -= 10;
    if ( mem<s16>(a2 + 48) <= 0 )
      mem<u32>(a2 + 48) = 1;
  }
  if ( mem<f32>(a2 + 4) < (f64)-10000.0f || mem<s16>(a2 + 48) >= 100 )
    mem<u16>(a2 + 30) = 1;
  result = set_rgba(P(mem<u32>(a1 + 96)), mem<u16>(a2 + 48));
  mem<u32>(a2 + 36) = P(result);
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
  v14 = ((rand() % 360) << 16) ^ 0x80000000;
  v6 = (s16)rnd(mem<s16>(mem<u32>(a1 + 92)));
  v15 = (s32)(((f64)(s32)(((rand() % 360) << 16))) / 360.0);
  v7 = get_cos(v15);
  v16 = v6 ^ 0x80000000;
  v8 = 0.0f;
  mem<f32>(a2) = (f32)((f64)(s32)(v6)) * (f32)v7;
  mem<f32>(a2 + 4) = v8;
  v9 = get_sin(v15);
  v17 = v6 ^ 0x80000000;
  mem<f32>(a2 + 8) = (f32)((f64)(s32)(v6)) * (f32)v9;
  v18 = rnd(10) ^ 0x80000000;
  v10 = (f32)((f64)(s32)(rnd(10)));
  v19 = rnd(10) ^ 0x80000000;
  set_vector3d(P(a2 + 12), (f32)((f64)(s32)(rnd(10))), -30.0f, v10);
  rot_trans_vect(P(a2), P(a2), P(a1 + 32));
  if ( mem<f32>(a1 + 16) > (f64)0.0f )
  {
    v11 = rand();
    mem<f32>(a2 + 4) = mem<f32>(a2 + 4) + (f32)((f64)(s32)((6000 * (v11 / 6000) - v11)));
  }
  mem<u16>(a2 + 44) = P((u32)(s32)mem<f32>(a1 + 24) >> 16);
  mem<u16>(a2 + 48) = 100;
  mem<u16>(a2 + 50) = 0;
  return 100;
}

// 8016E2F0 move_230__FP13PARTICLE_WORKP7part_st
s32 move_230(u8* a1, u8* a2) {
    f64 v2 = 0;

  v2 = 1.1f;
  ++mem<u16>(a2 + 48);
  mem<f32>(a2) = (f32)(mem<f32>(a2 + 12) * mem<f32>(a2 + 56)) + mem<f32>(a2);
  mem<f32>(a2 + 8) = (f32)(mem<f32>(a2 + 20) * mem<f32>(a2 + 56)) + mem<f32>(a2 + 8);
  mem<f32>(a2 + 4) = (f32)(mem<f32>(a2 + 16) * mem<f32>(a2 + 56)) + mem<f32>(a2 + 4);
  if ( mem<f32>(a2 + 56) <= v2 )
    mem<f32>(a2 + 56) = 1.0f;
  else
    mem<f32>(a2 + 56) = mem<f32>(a2 + 56) / 1.15f;
  if ( mem<s16>(a2 + 48) > 20 )
  {
    mem<u16>(a2 + 44) -= 3;
    if ( mem<s16>(a2 + 44) < 5 )
      mem<u16>(a2 + 30) = 1;
  }
  if ( mem<s16>(a2 + 48) <= 20 )
  {
    mem<u32>(a2 + 36) = P(mem<u32>(a1 + 96));
  }
  else
  {
    mem<u32>(a2 + 36) = P(set_rgba(P(mem<u32>(a1 + 96)), mem<u16>(a2 + 50)));
    a1 = P((u8*)mem<s16>(a2 + 50));
    mem<u16>(a2 + 50) = P((u16)a1 + 6);
    if ( mem<s16>(a2 + 50) >= 100 || mem<s16>(a2 + 44) < 5 )
      mem<u16>(a2 + 30) = 1;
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
  mem<u16>(a2 + 48) = 0;
  mem<u16>(a2 + 50) = 0;
  v7 = rand();
  v8 = 120.0f;
  mem<u16>(a2 + 54) = P(v7 % 360);
  mem<f32>(a2 + 56) = v8;
  v13 = rnd(100) ^ 0x80000000;
  mem<f32>(a2 + 12) = 1.2 * (f32)((f32)((f64)(s32)(rnd(100))) / 100.0f);
  v14 = rnd(100) ^ 0x80000000;
  mem<f32>(a2 + 16) = 1.2 * (f32)((f32)((f64)(s32)(rnd(100))) / 100.0f);
  v15 = rnd(100) ^ 0x80000000;
  mem<f32>(a2 + 20) = 1.2 * (f32)((f32)((f64)(s32)(rnd(100))) / 100.0f);
  unit_vector3d(P(v12));
  rot_trans_vect(P(v12), P(v12), P(mem<u32>(a1 + 80)));
  v10 = 0.0f;
  mem<f32>(a2) = 0.0f;
  mem<f32>(a2 + 4) = v6;
  mem<f32>(a2 + 8) = v10;
  v16 = (s32)mem<f32>(a1 + 24);
  mem<u16>(a2 + 44) = P(loword(v16));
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

  v4 = mem<u16>(a2 + 54);
  mem<u16>(a2 + 54) = P(v4 + 1);
  if ( v4 <= 0 )
  {
    unit_matrix(P(v16));
    rot_z_matrix(mem<u16>(a2 + 48), P(v16));
    mul_matrix(P(a1 + 32), P(v16), P(v16));
    rot_vect(P(a2 + 12), P(a2), P(v16));
    v13 = mem<s16>(a2 + 50);
    v14 = mem<f32>(a1 + 24);
    v23 = v13 ^ 0x80000000;
    v12 = 0.0f;
    v22 = (s32)(v14 - 255.0 - ((f64)(s32)(v13)));
    mem<u16>(a2 + 44) = P(v22);
  }
  else
  {
    v5 = mem<s16>(a2 + 52);
    v17 = v5 ^ 0x80000000;
    mem<f32>(a2 + 12) = mem<f32>(a2 + 12) - (f32)((f64)(s32)(v5));
    unit_matrix(P(v16));
    rot_z_matrix(mem<u16>(a2 + 48), P(v16));
    mul_matrix(P(a1 + 32), P(v16), P(v16));
    rot_vect(P(a2 + 12), P(a2), P(v16));
    if ( mem<f32>(a2 + 12) < (f64)0.0f )
      mem<u16>(a2 + 30) = 1;
    v6 = mem<s16>(a2 + 50);
    v7 = mem<f32>(a1 + 24);
    v17 = v6 ^ 0x80000000;
    v9 = 2.8;
    v10 = 0.0f;
    v19 = (s32)(v7 - 255.0 - ((f64)(s32)(v6)));
    mem<u16>(a2 + 44) = P(v19);
    v20 = mem<s16>(a2 + 50) ^ 0x80000000;
    v22 = (s32)((f64)(s32)(mem<s16>(a2 + 50)) + v9);
    mem<u16>(a2 + 50) = P(v22);
    v11 = mem<s16>(a2 + 56);
    v12 = mem<f32>(a2 + 12);
    v23 = (v11 / 2) ^ 0x80000000;
    if ( v12 < v10 )
      v12 = (f32)((f32)v12 * -1.0f);
    if ( v12 < (f32)((f64)(s32)((v11 / 2))) && (u16)v11 )
    {
      mem<s16>(a2 + 52) /= 3;
      mem<u16>(a2 + 56) = 0;
    }
  }
  mem<u32>(a2 + 36) = P(mem<u32>(a1 + 96));
  return reinterpret_cast<f32*>(&v12)[1];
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

  v4 = rand();
  v5 = 0.0f;
  v10 = (v4 % 1000 + 1000) ^ 0x80000000;
  mem<f32>(a2 + 12) = (f64)(s32)((v4 % 1000 + 1000));
  mem<f32>(a2 + 16) = v5;
  mem<f32>(a2 + 20) = v5;
  v6 = rand();
  v7 = 1500.0f;
  v11 = ((v6 % 360) << 16) ^ 0x80000000;
  mem<u16>(a2 + 48) = P((s32)(((f64)(s32)(((v6 % 360) << 16))) / 360.0));
  mem<u16>(a2 + 50) = 0;
  v8 = mem<f32>(a2 + 12);
  if ( v8 <= v7 )
  {
    if ( v8 <= 1000.0f )
    {
      if ( v8 > 500.0f )
        mem<u16>(a2 + 52) = 50;
    }
    else
    {
      mem<u16>(a2 + 52) = 60;
    }
  }
  else
  {
    mem<u16>(a2 + 52) = 90;
  }
  mem<u16>(a2 + 54) = 0;
  mem<u16>(a2 + 56) = P((u32)(s32)mem<f32>(a2 + 12) >> 16);
  return reinterpret_cast<f32*>(&v8)[1];
}

// 8016E8EC move_250__FP13PARTICLE_WORKP7part_st
s32 move_250(u8* a1, u8* a2) {
    s32 result = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;

  result = mem<s16>(a2 + 52) - 1;
  mem<u16>(a2 + 52) = P(result);
  if ( (s16)result <= 0 )
  {
    result = mem<s16>(a2 + 52);
    if ( (u16)result )
    {
      if ( result < -5 )
      {
        v7 = 0.16333334f;
        mem<u32>(a2 + 36) = -1;
        mem<f32>(a2) = mem<f32>(a2) + mem<f32>(a2 + 12);
        mem<f32>(a2 + 4) = mem<f32>(a2 + 4) + mem<f32>(a2 + 16);
        mem<f32>(a2 + 8) = mem<f32>(a2 + 8) + mem<f32>(a2 + 20);
        mem<f32>(a2 + 16) = mem<f32>(a2 + 16) + (f32)v7;
        mem<u16>(a2 + 48) += mem<u16>(a2 + 50);
        if ( mem<s16>(a2 + 48) >= rand() % 100 + 100 )
          mem<u16>(a2 + 48) = 0;
        mem<u16>(a2 + 44) = P(mem<u16>(a2 + 48));
        result = (rand() % 100 + 100) / 2;
        if ( mem<s16>(a2 + 48) <= result )
          mem<u16>(a2 + 44) = 0;
      }
    }
    else
    {
      set_vector3d(P(a2 + 12), 0.0f, 0.0f, 0.0f);
      mem<u16>(a2 + 44) = P((u32)(s32)mem<f32>(a1 + 24) >> 16);
      mem<u16>(a2 + 48) = P(rand() % 100 + 100);
      result = rand() % 5;
      mem<u16>(a2 + 50) = P(result + 5);
    }
  }
  else
  {
    v5 = 0.16333334f;
    mem<u32>(a2 + 36) = -1;
    mem<f32>(a2) = mem<f32>(a2) + mem<f32>(a2 + 12);
    mem<f32>(a2 + 4) = mem<f32>(a2 + 4) + mem<f32>(a2 + 16);
    mem<f32>(a2 + 8) = mem<f32>(a2 + 8) + mem<f32>(a2 + 20);
    mem<f32>(a2 + 16) = mem<f32>(a2 + 16) + (f32)v5;
    if ( mem<s16>(a2 + 46) >= 20 )
    {
      v6 = 0.98f;
      mem<f32>(a2 + 12) = mem<f32>(a2 + 12) * 0.98f;
      mem<f32>(a2 + 16) = mem<f32>(a2 + 16) * (f32)v6;
      mem<f32>(a2 + 20) = mem<f32>(a2 + 20) * (f32)v6;
    }
    if ( mem<s16>(a2 + 46) >= 20 )
    {
      result = mem<s16>(a2 + 50);
      mem<u16>(a2 + 48) -= result;
    }
    mem<u16>(a2 + 44) = P(mem<u16>(a2 + 48));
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

  v5 = rand();
  v7 = 10.0f;
  v8 = 0.0f;
  mem<u16>(a2 + 48) = P(v5 % 70 + 70);
  v13 = mem<s16>(a2 + 48) ^ 0x80000000;
  mem<u16>(a2 + 50) = P((s32)(f32)((f32)((f64)(s32)(mem<s16>(a2 + 48))) / (f32)v7));
  mem<u16>(a2 + 52) = 30;
  mem<f32>(a2) = v8;
  mem<f32>(a2 + 4) = v8;
  mem<f32>(a2 + 8) = v8;
  rot_trans_vect(P(a2), P(a2), P(mem<u32>(a1 + 80)));
  v9 = rand();
  set_vector3d( P(a2 + 12), (f32)((f64)(s32)((v9 % 80 + 10))), 0.0f, 0.0f);
  unit_matrix(P(a1 + 32));
  v10 = rand();
  rot_y_matrix( (s32)(((f64)(s32)(((v10 % 60) << 16))) / 360.0), P(a1 + 32));
  v11 = rand();
  rot_x_matrix( (s32)(((f64)(s32)(((v11 % 360) << 16))) / 360.0), P(a1 + 32));
  rot_z_matrix(-5461, P(a1 + 32));
  rot_trans_vect(P(a2 + 12), P(a2 + 12), P(a1 + 32));
  rot_vect(P(a2 + 12), P(a2 + 12), P(mem<u32>(a1 + 80)));
  mem<u16>(a2 + 44) = P(mem<u16>(a2 + 48));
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

  result = mem<s16>(a2 + 52) - 1;
  mem<u16>(a2 + 52) = P(result);
  if ( (result & 0x8000u) != 0 )
  {
    v5 = 0.16333334f;
    mem<u16>(a2 + 52) = 0;
    mem<f32>(a2 + 4) = mem<f32>(a2 + 4) + mem<f32>(a2 + 16);
    mem<f32>(a2 + 16) = mem<f32>(a2 + 16) + (f32)v5;
    mem<u16>(a2 + 48) += mem<u16>(a2 + 50);
    if ( mem<s16>(a2 + 48) >= rand() % 200 + 200 )
      mem<u16>(a2 + 48) = 0;
    mem<u16>(a2 + 44) = P(mem<u16>(a2 + 48));
    if ( mem<s16>(a2 + 48) <= (rand() % 200 + 200) / 2 )
      mem<u16>(a2 + 44) = 0;
    v6 = mem<f32>(a2 + 4);
    if ( v6 <= 14250.0 )
    {
      if ( v6 <= 12500.0 )
      {
        if ( v6 <= 10000.0 )
          v7 = set_loword(P(v7), 0);
        else
          v7 = (s32)((v6 - 10000.0) * 0.5);
      }
      else
      {
        v7 = set_loword(P(v7), (s32)((v6 - 12500.0) * 0.5 + 50.0));
      }
    }
    else
    {
      v7 = set_loword(P(v7), 100);
    }
    v8 = P(mem<u32>(a1 + 92));
    if ( v8 )
      v9 = mem<s32>(v8);
    else
      v9 = 4;
    result = set_rgba(mem<s32>(gc<u8>(0x8037C430) + 4 * (v9)), v7);
    mem<u32>(a2 + 36) = P(result);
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

  v5 = (s32)(((f64)(s32)(((rand() % 360) << 16))) / 360.0);
  mem<u16>(a2 + 48) = P(rand() % 200 + 200);
  mem<u16>(a2 + 50) = P(rand() % 5 + 5);
  mem<u16>(a2 + 52) = P(rand() % 60);
  v6 = get_cos(v5);
  v7 = v6;
  v8 = rand();
  v9 = 0.0f;
  mem<f32>(a2) = (f32)((f64)(s32)((v8 % 360))) * (f32)v7;
  mem<f32>(a2 + 4) = v9;
  v10 = get_sin(v5);
  v11 = v10;
  v12 = rand();
  v13 = 0.0f;
  v17 = (v12 % 360) ^ 0x80000000;
  v14 = (f32)((f32)((f64)(s32)((v12 % 360))) * (f32)v11);
  mem<f32>(a2 + 8) = (f32)((f64)(s32)((v12 % 360))) * (f32)v11;
  mem<f32>(a2 + 12) = v13;
  mem<f32>(a2 + 16) = v13;
  mem<f32>(a2 + 20) = v13;
  mem<u16>(a2 + 44) = P(mem<u16>(a2 + 48));
  return reinterpret_cast<f32*>(&v14)[1];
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

  v17 = (mem<s16>(a2 + 54) * mem<s16>(a2 + 54) + mem<s16>(a2 + 56) * mem<s16>(a2 + 56) + mem<s16>(a2 + 58) * mem<s16>(a2 + 58)) ^ 0x80000000 | 0x4330000000000000LL;
  v4 = get_sqrt((f32)((f64)(s32)((mem<s16>(a2 + 54) * mem<s16>(a2 + 54) + mem<s16>(a2 + 56) * mem<s16>(a2 + 56) + mem<s16>(a2 + 58) * mem<s16>(a2 + 58)))));
  v14 = mem<f32>(gc<u8>(0x80270298));
  v15 = mem<f32>(gc<u8>(0x8027029C));
  v16 = mem<f32>(gc<u8>(0x802702A0));
  v5 = mem<u16>(a2 + 48) - 1;
  mem<u16>(a2 + 48) = P(v5);
  if ( v5 > 0 )
  {
    mem<u16>(a2 + 44) = 0;
  }
  else
  {
    if ( v4 > 50.0f )
      mem<u16>(a2 + 44) = 127;
    else
      mem<u16>(a2 + 44) = 0;
    v6 = mem<s16>(a2 + 54);
    v8 = 0.1f;
    v17 = -v6 ^ 0x80000000;
    mem<f32>(a2 + 12) = 0.1f * (f32)((f64)(s32)(-v6));
    v9 = mem<s16>(a2 + 56);
    v18 = -v9 ^ 0x80000000;
    mem<f32>(a2 + 16) = (f32)v8 * (f32)((f64)(s32)(-v9));
    v19 = -mem<s16>(a2 + 58) ^ 0x80000000;
    mem<f32>(a2 + 20) = (f32)v8 * (f32)((f64)(s32)(-mem<s16>(a2 + 58)));
    v10 = mem<f32>(a2 + 12);
    v20 = mem<s16>(a2 + 54) ^ 0x80000000;
    v22 = (s32)(f32)((f32)((f64)(s32)(mem<s16>(a2 + 54))) + (f32)v10);
    mem<u16>(a2 + 54) = P(v22);
    v23 = mem<s16>(a2 + 54) ^ 0x80000000;
    v14 = (f64)(s32)(mem<s16>(a2 + 54));
    v11 = mem<f32>(a2 + 16);
    v24 = mem<s16>(a2 + 56) ^ 0x80000000;
    v26 = (s32)(f32)((f32)((f64)(s32)(mem<s16>(a2 + 56))) + (f32)v11);
    mem<u16>(a2 + 56) = P(v26);
    v27 = mem<s16>(a2 + 56) ^ 0x80000000;
    v15 = (f64)(s32)(mem<s16>(a2 + 56));
    v12 = mem<f32>(a2 + 20);
    v28 = mem<s16>(a2 + 58) ^ 0x80000000;
    v30 = (s32)(f32)((f32)((f64)(s32)(mem<s16>(a2 + 58))) + (f32)v12);
    mem<u16>(a2 + 58) = P(v30);
    v31 = mem<s16>(a2 + 58) ^ 0x80000000;
    v16 = (f64)(s32)(mem<s16>(a2 + 58));
    rot_trans_vect(P((u8*)&v14), P(a2), P(mem<u32>(a1 + 80)));
  }
  mem<u32>(a2 + 36) = 855585535;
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
  mem<f32>(a2 + 4) = v3;
  v10 = (rand() % 1500) ^ 0x80000000 | 0x4330000000000000LL;
  mem<f32>(a2 + 8) = (f64)(s32)((rand() % 1500));
  unit_matrix(P(v9));
  v11 = ((rand() % 60 + 180) << 16) ^ 0x80000000 | 0x4330000000000000LL;
  v13 = (s32)(((f64)(s32)(((rand() % 60 + 180) << 16))) / 360.0);
  rot_y_matrix(v13, P(v9));
  v14 = ((rand() % 360) << 16) ^ 0x80000000 | 0x4330000000000000LL;
  v16 = (s32)(((f64)(s32)(((rand() % 360) << 16))) / 360.0);
  rot_z_matrix(v16, P(v9));
  rot_trans_vect(P(a2), P(a2), P(v9));
  v7 = 0.0f;
  v18 = (s32)mem<f32>(a2);
  mem<u16>(a2 + 54) = P(v18);
  v20 = (s32)mem<f32>(a2 + 4);
  mem<u16>(a2 + 56) = P(v20);
  v22 = (s32)mem<f32>(a2 + 8);
  mem<u16>(a2 + 58) = P(v22);
  mem<f32>(a2 + 12) = v7;
  mem<f32>(a2 + 16) = v7;
  mem<f32>(a2 + 20) = v7;
  v24 = (s32)mem<f32>(a1 + 24);
  mem<u16>(a2 + 44) = P(v24);
  mem<u16>(a2 + 48) = P(v4);
  result = mem<s16>(a2 + 48);
  mem<u16>(a2 + 48) = P(result + 1);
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
  v5 = mem<u16>(a2 + 48) - 1;
  v6 = mem<s16>(a2 + 56) ^ 0x80000000 | 0x4330000000000000LL;
  mem<u16>(a2 + 48) = P(v5);
  v7 = (f32)((f64)(s32)(mem<s16>(a2 + 56)));
  if ( v5 > 0 )
  {
    mem<u16>(a2 + 44) = 0;
  }
  else
  {
    if ( v7 < 500.0f )
      mem<u16>(a2 + 44) = 127;
    else
      mem<u16>(a2 + 44) = 0;
    mem<u16>(a2 + 52) += mem<u16>(a2 + 54);
    v9 = 360.0;
    v17 = mem<s16>(a2 + 52) ^ 0x80000000;
    mem<u16>(a2 + 52) = P((s32)(f32)((f32)((f64)(s32)(mem<s16>(a2 + 52))) * 0.95f));
    mem<f32>(a2 + 12) = mem<f32>(a2 + 12) - mem<f32>(a2 + 16);
    v18 = (mem<s16>(a2 + 50) << 16) ^ 0x80000000;
    v10 = get_cos((s32)(((f64)(s32)((mem<s16>(a2 + 50) << 16))) / v9));
    v19 = mem<s16>(a2 + 52) ^ 0x80000000;
    v12 = 360.0;
    mem<f32>(a2) = (f32)((f64)(s32)(mem<s16>(a2 + 52))) * (f32)v10;
    v20 = (mem<s16>(a2 + 50) << 16) ^ 0x80000000;
    v13 = get_sin((s32)(((f64)(s32)((mem<s16>(a2 + 50) << 16))) / v12));
    v21 = mem<s16>(a2 + 52) ^ 0x80000000;
    v14 = 200.0f;
    mem<f32>(a2 + 4) = (f32)((f64)(s32)(mem<s16>(a2 + 52))) * (f32)v13;
    mem<f32>(a2 + 8) = (f32)v14 + mem<f32>(a2 + 12);
    v15 = get_sqrt((f32)((f32)(mem<f32>(a2 + 8) * mem<f32>(a2 + 8)) + (f32)((f32)(mem<f32>(a2) * mem<f32>(a2)) + (f32)(mem<f32>(a2 + 4) * mem<f32>(a2 + 4)))));
    mem<u16>(a2 + 56) = P((s32)(f32)((f32)v15 - 200.0f));
    rot_trans_vect(P(a2), P(a2), P(mem<u32>(a1 + 80)));
  }
  mem<u32>(a2 + 36) = 855585535;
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

  mem<u16>(a2 + 48) = P(a3 + 1);
  mem<u16>(a2 + 50) = P(12 * a3);
  mem<u16>(a2 + 52) = 50;
  mem<u16>(a2 + 54) = P(rnd(96));
  v4 = rand();
  v6 = 360.0;
  v15 = -(rol32((v4 << 27) - (v4 >> 31), 5) + (v4 >> 31) + 32) ^ 0x80000000;
  mem<f32>(a2 + 16) = (f64)(s32)(-(rol32((v4 << 27) - (v4 >> 31), 5) + (v4 >> 31) + 32));
  mem<u16>(a2 + 58) = 0;
  v16 = (mem<s16>(a2 + 50) << 16) ^ 0x80000000;
  v7 = get_cos((s32)(((f64)(s32)((mem<s16>(a2 + 50) << 16))) / v6));
  v17 = mem<s16>(a2 + 52) ^ 0x80000000;
  v9 = 360.0;
  mem<f32>(a2) = (f32)((f64)(s32)(mem<s16>(a2 + 52))) * (f32)v7;
  v18 = (mem<s16>(a2 + 50) << 16) ^ 0x80000000;
  v10 = get_sin((s32)(((f64)(s32)((mem<s16>(a2 + 50) << 16))) / v9));
  v11 = 200.0f;
  v12 = 0.0f;
  v13 = (f32)((f32)((f64)(s32)(mem<s16>(a2 + 52))) * (f32)v10);
  mem<f32>(a2 + 4) = v13;
  mem<f32>(a2 + 8) = v11;
  mem<f32>(a2 + 12) = v12;
  mem<u16>(a2 + 44) = 127;
  return reinterpret_cast<f32*>(&v13)[1];
}
