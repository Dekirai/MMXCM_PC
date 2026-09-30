// part00.o, part01.o, part02.o, part03.o, part04.o, part05.o, part06.o, part08.o, part09.o: draft translation, see work/tools/dec2cpp.py.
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

// 8016A02C init_000__FP13PARTICLE_WORKP7part_sti
s32 init_000(u8* a1, u8* a2, s32 a3) {
    alignas(8) u8 frame_[2520] = {};  // original stack layout
    f32 (&v8)[3] = *reinterpret_cast<f32 (*)[3]>(frame_ + 8);
    MATRIX (&v9)[52] = *reinterpret_cast<MATRIX (*)[52]>(frame_ + 20);
    s64& v10 = *reinterpret_cast<s64*>(frame_ + 72);
    s32& v12 = *reinterpret_cast<s32*>(frame_ + 84);
    f64& v13 = *reinterpret_cast<f64*>(frame_ + 88);
    f64 v5 = 0;
    f64 v6 = 0;
    s32 result = 0;

  v8[0] = 0.0f;
  v5 = get_tan(0x2000);
  v6 = 0.0f;
  v8[2] = 20.0f;
  v8[1] = 20.0f * (f32)v5;
  mem<f32>(a2) = 0.0f;
  mem<f32>(a2 + 4) = v6;
  mem<f32>(a2 + 8) = v6;
  unit_matrix(P(v9));
  v10 = ((rand() % 360) << 16) ^ 0x80000000 | 0x4330000000000000LL;
  v12 = (s32)(((f64)(s32)(((rand() % 360) << 16))) / 360.0);
  rot_z_matrix(v12, P(v9));
  rot_y_matrix(0x8000, P(v9));
  mul_matrix(P(a1 + 32), P(v9), P(v9));
  rot_vect(P((u8*)v8), P(a2 + 12), P(v9));
  v13 = (s32)mem<f32>(a1 + 24);
  mem<u16>(a2 + 44) = P(loword(v13));
  return result;
}

// 8016A140 sub_8016A140
s32 sub_8016A140(s32 result, s32 a2) {
    f64 v2 = 0;

  v2 = 0.98f;
  mem<f32>(a2) = mem<f32>(a2) + mem<f32>(a2 + 12);
  mem<f32>(a2 + 4) = mem<f32>(a2 + 4) - mem<f32>(a2 + 16);
  mem<f32>(a2 + 8) = mem<f32>(a2 + 8) + mem<f32>(a2 + 20);
  mem<f32>(a2 + 16) = mem<f32>(a2 + 16) - (f32)v2;
  mem<u32>(a2 + 36) = P(mem<u32>(result + 96));
  return result;
}

// 8016A18C init_010__FP13PARTICLE_WORKP7part_sti
s32 init_010(u8* a1, u8* a2, s32 a3) {
    alignas(8) u8 frame_[2520] = {};  // original stack layout
    f32 (&v7)[3] = *reinterpret_cast<f32 (*)[3]>(frame_ + 8);
    MATRIX (&v8)[52] = *reinterpret_cast<MATRIX (*)[52]>(frame_ + 20);
    f64& v9 = *reinterpret_cast<f64*>(frame_ + 72);
    f64& v10 = *reinterpret_cast<f64*>(frame_ + 80);
    f64 v3 = 0;
    s32 result = 0;

  v3 = 0.0f;
  v9 = (400 * a3 - 1000) ^ 0x80000000;
  v7[0] = 0.0f;
  v7[1] = 20.0f;
  v7[2] = 0.0f;
  mem<f32>(a2) = (f64)(s32)((400 * a3 - 1000));
  mem<f32>(a2 + 4) = v3;
  mem<f32>(a2 + 8) = v3;
  unit_matrix(P(v8));
  mul_matrix(P(a1 + 32), P(v8), P(v8));
  rot_vect(P((u8*)v7), P(a2 + 12), P(v8));
  v10 = (s32)mem<f32>(a1 + 24);
  mem<u16>(a2 + 44) = P(loword(v10));
  return result;
}

// 8016A240 move_020__FP13PARTICLE_WORKP7part_st
s32 move_020(u8* a1, u8* a2) {
    s32 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  ++mem<u16>(a2 + 48);
  mem<f32>(a2) = mem<f32>(a2) + mem<f32>(a2 + 12);
  mem<f32>(a2 + 4) = mem<f32>(a2 + 4) - mem<f32>(a2 + 16);
  mem<f32>(a2 + 8) = mem<f32>(a2 + 8) + mem<f32>(a2 + 20);
  v3 = mem<s16>(a2 + 48);
  if ( v3 >= 10 )
  {
    if ( v3 < 15 )
    {
      v5 = 0.05;
      mem<f32>(a2 + 12) = mem<f32>(a2 + 12) * mem<f32>(a2 + 52);
      mem<f32>(a2 + 16) = mem<f32>(a2 + 16) * mem<f32>(a2 + 52);
      mem<f32>(a2 + 20) = mem<f32>(a2 + 20) * mem<f32>(a2 + 52);
      mem<f32>(a2 + 52) = mem<f32>(a2 + 52) + v5;
    }
  }
  else
  {
    v4 = 0.05;
    mem<f32>(a2 + 12) = mem<f32>(a2 + 12) * mem<f32>(a2 + 52);
    mem<f32>(a2 + 16) = mem<f32>(a2 + 16) * mem<f32>(a2 + 52);
    mem<f32>(a2 + 20) = mem<f32>(a2 + 20) * mem<f32>(a2 + 52);
    mem<f32>(a2 + 52) = mem<f32>(a2 + 52) - v4;
  }
  mem<f32>(a2 + 16) = mem<f32>(a2 + 16) - 0.5;
  if ( mem<s16>(a2 + 48) > 8 )
  {
    mem<u16>(a2 + 44) -= 3;
    if ( mem<s16>(a2 + 44) < 5 )
      mem<u16>(a2 + 30) = 1;
  }
  if ( (s16)--mem<u16>(a2 + 52) < 0 )
    mem<u16>(a2 + 52) = 1;
  if ( mem<s16>(a2 + 48) <= 3 )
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

// 8016A3F8 init_020__FP13PARTICLE_WORKP7part_sti
f32 init_020(u8* a1, u8* a2, s32 a3) {
    alignas(8) u8 frame_[2312] = {};  // original stack layout
    MATRIX (&v15)[48] = *reinterpret_cast<MATRIX (*)[48]>(frame_ + 8);
    s64& v16 = *reinterpret_cast<s64*>(frame_ + 56);
    s64& v17 = *reinterpret_cast<s64*>(frame_ + 64);
    s32& v19 = *reinterpret_cast<s32*>(frame_ + 76);
    s64& v20 = *reinterpret_cast<s64*>(frame_ + 80);
    s64& v21 = *reinterpret_cast<s64*>(frame_ + 88);
    s32& v23 = *reinterpret_cast<s32*>(frame_ + 100);
    f64 v5 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;

  mem<u16>(a2 + 48) = 0;
  v5 = 1.25f;
  mem<u16>(a2 + 50) = 0;
  v8 = 0.0f;
  mem<f32>(a2 + 52) = v5;
  mem<u16>(a2 + 56) = 100;
  mem<u16>(a2 + 58) = 0;
  mem<f32>(a2 + 12) = v8;
  v16 = (rand() % 10 + 15) ^ 0x80000000 | 0x4330000000000000LL;
  v9 = (f32)((f64)(s32)((rand() % 10 + 15)));
  v10 = get_tan(5461);
  mem<f32>(a2 + 16) = (f32)(15.0f * (f32)v10) + (f32)v9;
  v17 = (rand() % 10) ^ 0x80000000 | 0x4330000000000000LL;
  mem<f32>(a2 + 20) = 20.0f + (f32)((f64)(s32)((rand() % 10)));
  v19 = (s32)mem<f32>(a2 + 16);
  v20 = (v19 - rand() % v19) ^ 0x80000000 | 0x4330000000000000LL;
  mem<f32>(a2 + 16) = (f64)(s32)((v19 - rand() % v19));
  unit_matrix(P(v15));
  v21 = ((rand() % 360) << 16) ^ 0x80000000 | 0x4330000000000000LL;
  v23 = (s32)(((f64)(s32)(((rand() % 360) << 16))) / 360.0);
  rot_z_matrix(v23, P(v15));
  mul_matrix(P(a1 + 32), P(v15), P(v15));
  rot_vect(P(a2 + 12), P(a2 + 12), P(v15));
  v12 = 0.0f;
  mem<f32>(a2) = 0.0f;
  mem<f32>(a2 + 4) = v12;
  mem<f32>(a2 + 8) = v12;
  if ( a3 > 5 )
  {
    v11 = -1.0f;
    mem<f32>(a2 + 12) = mem<f32>(a2 + 12) * -1.3;
    mem<f32>(a2 + 16) = mem<f32>(a2 + 16) * (f32)v11;
    mem<f32>(a2 + 20) = mem<f32>(a2 + 20) * (f32)v11;
  }
  v23 = (s32)mem<f32>(a1 + 24);
  mem<u16>(a2 + 44) = P(v23);
  return reinterpret_cast<f32*>(&v11)[1];
}

// 8016A648 move_030__FP13PARTICLE_WORKP7part_st
f32 move_030(u8* a1, u8* a2) {
    alignas(8) u8 frame_[2312] = {};  // original stack layout
    MATRIX (&v22)[48] = *reinterpret_cast<MATRIX (*)[48]>(frame_ + 8);
    f64& v23 = *reinterpret_cast<f64*>(frame_ + 56);
    s32& v25 = *reinterpret_cast<s32*>(frame_ + 68);
    f64& v26 = *reinterpret_cast<f64*>(frame_ + 72);
    f64& v27 = *reinterpret_cast<f64*>(frame_ + 80);
    s64& v28 = *reinterpret_cast<s64*>(frame_ + 88);
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    f64 v7 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    s32 v11 = 0;
    f64 v12 = 0;
    u32 v13 = 0;
    s16 v14 = 0;
    s32 v15 = 0;
    s16 v16 = 0;
    s32 v17 = 0;
    f64 v18 = 0;
    s32 v19 = 0;
    f64 v20 = 0;

  v4 = mem<s16>(a2 + 54);
  mem<u16>(a2 + 54) = P(v4 + 1);
  if ( v4 <= 50 )
  {
    v18 = mem<f32>(a2 + 12);
    v28 = (mem<s16>(a2 + 54) / 5) ^ 0x80000000 | 0x4330000000000000LL;
    mem<f32>(a2 + 12) = (f32)v18 - (f32)((f64)(s32)((mem<s16>(a2 + 54) / 5)));
    unit_matrix(P(v22));
    rot_y_matrix(mem<u16>(a2 + 48), P(v22));
    mul_matrix(P(a1 + 32), P(v22), P(v22));
    rot_vect(P(a2 + 12), P(a2), P(v22));
    v19 = mem<s16>(a2 + 50);
    v20 = mem<f32>(a1 + 24);
    v27 = v19 ^ 0x80000000;
    v12 = 0.0f;
    v26 = (s32)(v20 - 255.0 - ((f64)(s32)(v19)));
    mem<u16>(a2 + 44) = P(loword(v26));
    mem<u32>(a2 + 36) = P(mem<u32>(a1 + 96));
  }
  else
  {
    v5 = mem<s16>(a2 + 52);
    v23 = v5 ^ 0x80000000;
    mem<f32>(a2 + 12) = mem<f32>(a2 + 12) - (f32)((f64)(s32)(v5));
    unit_matrix(P(v22));
    rot_y_matrix(mem<u16>(a2 + 48), P(v22));
    mul_matrix(P(a1 + 32), P(v22), P(v22));
    rot_vect(P(a2 + 12), P(a2), P(v22));
    if ( mem<f32>(a2 + 12) < (f64)0.0f )
      mem<u16>(a2 + 30) = 1;
    v6 = mem<s16>(a2 + 50);
    v7 = mem<f32>(a1 + 24);
    v23 = v6 ^ 0x80000000;
    v9 = 2.8;
    v10 = 0.0f;
    v25 = (s32)(v7 - 255.0 - ((f64)(s32)(v6)));
    mem<u16>(a2 + 44) = P(v25);
    v26 = mem<s16>(a2 + 50) ^ 0x80000000;
    v27 = (s32)((f64)(s32)(mem<s16>(a2 + 50)) + v9);
    mem<u16>(a2 + 50) = P(loword(v27));
    v11 = mem<s16>(a2 + 56);
    v12 = mem<f32>(a2 + 12);
    v28 = (v11 / 2) ^ 0x80000000;
    if ( v12 < v10 )
      v12 = (f32)((f32)v12 * -1.0f);
    if ( v12 < (f32)((f64)(s32)((v11 / 2))) && (u16)v11 )
    {
      mem<s16>(a2 + 52) /= 3;
      mem<u16>(a2 + 56) = 0;
    }
    v13 = mem<u32>(a1 + 96);
    v14 = mem<u16>(a2 + 54) - 50;
    v15 = (s16)(hibyte(v13) - 8 * v14);
    v16 = byte1(v13) - 3 * v14;
    v17 = (s16)(byte2(v13) + 5 * v14);
    if ( v15 < 0 )
      v15 = 0;
    if ( v16 < 0 )
      v16 = 0;
    mem<u32>(a2 + 36) = P((u8)mem<u32>(a1 + 96) | (v17 << 8) | (v15 << 24) | (v16 << 16));
  }
  return reinterpret_cast<f32*>(&v12)[1];
}

// 8016A924 sub_8016A924
s32 sub_8016A924(s32 a1, s32 a2) {
    s32 v3 = 0;
    f64 v4 = 0;
    s32 v5 = 0;
    f64 v6 = 0;
    s32 result = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;

  v3 = rand();
  v4 = 0.0f;
  v9 = (v3 % 1000 + 1000) ^ 0x80000000;
  mem<f32>(a2 + 12) = (f64)(s32)((v3 % 1000 + 1000));
  mem<f32>(a2 + 16) = v4;
  mem<f32>(a2 + 20) = v4;
  v5 = rand();
  v6 = 1500.0f;
  v10 = ((v5 % 360) << 16) ^ 0x80000000;
  result = (s32)(((f64)(s32)(((v5 % 360) << 16))) / 360.0);
  mem<u16>(a2 + 48) = P(result);
  mem<u16>(a2 + 50) = 0;
  v8 = mem<f32>(a2 + 12);
  if ( v8 <= v6 )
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
  return result;
}

// 8016AA6C sub_8016AA6C
s32 sub_8016AA6C(s32 a1, s32 a2) {
    f64 v2 = 0;
    u32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 result = 0;

  v2 = 1.96f;
  mem<f32>(a2) = mem<f32>(a2) + mem<f32>(a2 + 12);
  mem<f32>(a2 + 4) = mem<f32>(a2 + 4) - mem<f32>(a2 + 16);
  mem<f32>(a2 + 8) = mem<f32>(a2 + 8) + mem<f32>(a2 + 20);
  mem<f32>(a2 + 16) = mem<f32>(a2 + 16) - (f32)v2;
  v3 = mem<u32>(a1 + 96);
  v4 = mem<s16>(a1 + 4);
  v5 = v4 - mem<s16>(a2 + 46);
  result = (s16)(byte2(v3) / mem<s16>(a1 + 4) * v5) << 8;
  mem<u32>(a2 + 36) = P((u8)v3 | result | (((s32)hibyte(v3) / v4 * v5) << 24) | ((byte1(v3) / v4 * v5) << 16));
  return result;
}

// 8016AB04 init_040__FP13PARTICLE_WORKP7part_sti
s32 init_040(u8* a1, u8* a2, s32 a3) {
    u8* v5 = nullptr;
    s32 v7 = 0;
    f64 v8 = 0;
    s32 v9 = 0;
    s32 result = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;

  v5 = P(a1 + 32);
  v12 = (5 * (rand() % 6) + 10) ^ 0x80000000;
  mem<f32>(a2 + 12) = (f64)(s32)((5 * (rand() % 6) + 10));
  v7 = rand();
  v14 = (2359296 * a3) ^ 0x80000000;
  v8 = 0.0f;
  v13 = (5 * (v7 % 6) + 10) ^ 0x80000000;
  v9 = (s32)(((f64)(s32)((2359296 * a3))) / 360.0);
  mem<f32>(a2 + 16) = (f64)(s32)((5 * (v7 % 6) + 10));
  mem<f32>(a2 + 20) = v8;
  rot_y_matrix(v9, P(v5));
  rot_vect(P(a2 + 12), P(a2 + 12), P(v5));
  v11 = 0.0f;
  mem<f32>(a2) = 0.0f;
  mem<f32>(a2 + 4) = v11;
  mem<f32>(a2 + 8) = v11;
  mem<u16>(a2 + 44) = P((u32)(s32)mem<f32>(a1 + 24) >> 16);
  return result;
}

// 8016AC54 sub_8016AC54
s32 sub_8016AC54(s32 result, s32 a2) {
    f64 v2 = 0;

  v2 = 0.98f;
  mem<f32>(a2) = mem<f32>(a2) + mem<f32>(a2 + 12);
  mem<f32>(a2 + 4) = mem<f32>(a2 + 4) - mem<f32>(a2 + 16);
  mem<f32>(a2 + 8) = mem<f32>(a2 + 8) + mem<f32>(a2 + 20);
  mem<f32>(a2 + 16) = mem<f32>(a2 + 16) - (f32)v2;
  mem<u32>(a2 + 36) = P(mem<u32>(result + 96));
  return result;
}

// 8016ACA0 init_050__FP13PARTICLE_WORKP7part_sti
s32 init_050(u8* a1, u8* a2, s32 a3) {
    alignas(8) u8 frame_[2312] = {};  // original stack layout
    MATRIX (&v11)[48] = *reinterpret_cast<MATRIX (*)[48]>(frame_ + 8);
    s64& v12 = *reinterpret_cast<s64*>(frame_ + 56);
    s64& v13 = *reinterpret_cast<s64*>(frame_ + 64);
    s32& v15 = *reinterpret_cast<s32*>(frame_ + 76);
    s64& v16 = *reinterpret_cast<s64*>(frame_ + 80);
    s64& v17 = *reinterpret_cast<s64*>(frame_ + 88);
    s32& v19 = *reinterpret_cast<s32*>(frame_ + 100);
    f64& v20 = *reinterpret_cast<f64*>(frame_ + 104);
    f64 v6 = 0;
    f64 v7 = 0;
    s32 result = 0;
    f64 v9 = 0;

  mem<f32>(a2 + 12) = 0.0f;
  v12 = (rand() % 10) ^ 0x80000000 | 0x4330000000000000LL;
  v6 = (f32)((f64)(s32)((rand() % 10)));
  v7 = get_tan(5461);
  mem<f32>(a2 + 16) = (f32)(15.0f * (f32)v7) + (f32)v6;
  v13 = (rand() % 10) ^ 0x80000000 | 0x4330000000000000LL;
  mem<f32>(a2 + 20) = 20.0f + (f32)((f64)(s32)((rand() % 10)));
  v15 = (s32)mem<f32>(a2 + 16);
  v16 = (v15 - rand() % v15) ^ 0x80000000 | 0x4330000000000000LL;
  mem<f32>(a2 + 16) = (f64)(s32)((v15 - rand() % v15));
  unit_matrix(P(v11));
  v17 = ((rand() % 360) << 16) ^ 0x80000000 | 0x4330000000000000LL;
  v19 = (s32)(((f64)(s32)(((rand() % 360) << 16))) / 360.0);
  rot_z_matrix(v19, P(v11));
  mul_matrix(P(a1 + 32), P(v11), P(v11));
  rot_vect(P(a2 + 12), P(a2 + 12), P(v11));
  v9 = 0.0f;
  mem<f32>(a2) = 0.0f;
  mem<f32>(a2 + 4) = v9;
  mem<f32>(a2 + 8) = v9;
  v20 = (s32)mem<f32>(a1 + 24);
  mem<u16>(a2 + 44) = P(loword(v20));
  return result;
}

// 8016AE88 move_060__FP13PARTICLE_WORKP7part_st
s32 move_060(u8* a1, u8* a2) {
    s32 v3 = 0;

  mem<f32>(a2) = mem<f32>(a2) + mem<f32>(a2 + 12);
  mem<f32>(a2 + 4) = mem<f32>(a2 + 4) - mem<f32>(a2 + 16);
  mem<f32>(a2 + 8) = mem<f32>(a2 + 8) + mem<f32>(a2 + 20);
  if ( mem<s16>(a2 + 46) >= mem<s16>(a1 + 4) / 2 )
  {
    mem<f32>(a2 + 12) = mem<f32>(a2 + 12) - mem<f32>(a2 + 48);
    mem<f32>(a2 + 16) = mem<f32>(a2 + 16) - mem<f32>(a2 + 52);
    mem<f32>(a2 + 20) = mem<f32>(a2 + 20) - mem<f32>(a2 + 56);
  }
  v3 = mem<s16>(a2 + 46);
  if ( v3 < 20 )
  {
    mem<u32>(a2 + 36) = P(mem<u32>(a1 + 96));
  }
  else
  {
    a1 = P((u8*)set_rgba(P(mem<u32>(a1 + 96)), 10 * (v3 - 20)));
    mem<u32>(a2 + 36) = P(a1);
  }
  return (s32)a1;
}

// 8016AF5C init_060__FP13PARTICLE_WORKP7part_sti
f32 init_060(u8* a1, u8* a2, s32 a3) {
    alignas(8) u8 frame_[2312] = {};  // original stack layout
    MATRIX (&v12)[48] = *reinterpret_cast<MATRIX (*)[48]>(frame_ + 8);
    s32& v14 = *reinterpret_cast<s32*>(frame_ + 60);
    s64& v15 = *reinterpret_cast<s64*>(frame_ + 64);
    s64& v16 = *reinterpret_cast<s64*>(frame_ + 72);
    s32& v18 = *reinterpret_cast<s32*>(frame_ + 84);
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;

  if ( mem<u16>(a1) == 4 )
  {
    mem<f32>(a2 + 12) = 0.0f;
    v5 = get_tan(0x2000);
    v6 = 45.0f;
    mem<f32>(a2 + 16) = 45.0f * (f32)v5;
  }
  else
  {
    mem<f32>(a2 + 12) = 0.0f;
    v7 = get_tan(0x2000);
    v6 = 10.0f;
    mem<f32>(a2 + 16) = 10.0f * (f32)v7;
  }
  mem<f32>(a2 + 20) = v6;
  v14 = (s32)mem<f32>(a2 + 16);
  v15 = (v14 - rand() % v14) ^ 0x80000000 | 0x4330000000000000LL;
  mem<f32>(a2 + 16) = (f64)(s32)((v14 - rand() % v14));
  unit_matrix(P(v12));
  v16 = ((rand() % 360) << 16) ^ 0x80000000 | 0x4330000000000000LL;
  v18 = (s32)(((f64)(s32)(((rand() % 360) << 16))) / 360.0);
  rot_z_matrix(v18, P(v12));
  rot_y_matrix(0x8000, P(v12));
  mul_matrix(P(a1 + 32), P(v12), P(v12));
  rot_vect(P(a2 + 12), P(a2 + 12), P(v12));
  if ( mem<u16>(a1) == 4 )
  {
    v8 = 15.0f;
    mem<f32>(a2 + 48) = mem<f32>(a2 + 12) / 15.0f;
    mem<f32>(a2 + 52) = mem<f32>(a2 + 16) / (f32)v8;
    mem<f32>(a2 + 56) = mem<f32>(a2 + 20) / (f32)v8;
  }
  else
  {
    v9 = 0.0f;
    mem<f32>(a2 + 48) = 0.0f;
    mem<f32>(a2 + 52) = v9;
    mem<f32>(a2 + 56) = v9;
  }
  v10 = 0.0f;
  mem<f32>(a2) = 0.0f;
  mem<f32>(a2 + 4) = v10;
  mem<f32>(a2 + 8) = v10;
  v18 = (s32)mem<f32>(a1 + 24);
  mem<u16>(a2 + 44) = P(v18);
  return reinterpret_cast<f32*>(&v8)[1];
}

// 8016B134 sub_8016B134
s32 sub_8016B134(s32 a1, s32 a2) {
    alignas(8) u8 frame_[584] = {};  // original stack layout
    MATRIX (&v8)[12] = *reinterpret_cast<MATRIX (*)[12]>(frame_ + 8);
    f32& v9 = *reinterpret_cast<f32*>(frame_ + 20);
    f32& v10 = *reinterpret_cast<f32*>(frame_ + 36);
    f32& v11 = *reinterpret_cast<f32*>(frame_ + 52);
    s32& v13 = *reinterpret_cast<s32*>(frame_ + 60);
    s32& v15 = *reinterpret_cast<s32*>(frame_ + 68);
    f64 v2 = 0;
    s32 result = 0;
    f64 v6 = 0;
    f64 v7 = 0;

  v2 = 30.0f;
  mem<f32>(a2 + 48) = mem<f32>(a2 + 48) + 364.0f;
  mem<f32>(a2 + 12) = mem<f32>(a2 + 12) - (f32)v2;
  unit_matrix(P(v8));
  trans_matrix(mem<f32>(a2 + 12), mem<f32>(a2 + 16), mem<f32>(a2 + 20), P(v8));
  v13 = (s32)mem<f32>(a2 + 48);
  rot_y_matrix(v13, P(v8));
  mul_matrix(P((u8*)(a1 + 32)), P(v8), P(v8));
  v6 = 255.0;
  mem<f32>(a2) = v9;
  v7 = 2.0f;
  mem<f32>(a2 + 4) = v10;
  mem<f32>(a2 + 8) = v11;
  mem<u32>(a2 + 36) = P(mem<u32>(a1 + 96));
  v15 = (s32)(mem<f32>(a1 + 24) - v6 - mem<f32>(a2 + 52));
  mem<u16>(a2 + 44) = P(v15);
  mem<f32>(a2 + 52) = mem<f32>(a2 + 52) + (f32)v7;
  return result;
}

// 8016B220 sub_8016B220
s32 sub_8016B220(s32 a1, f32* a2, s32 a3) {
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
  mem<f32>(a2 + (3)) = 1000.0f;
  v5 = 0.0f;
  v7 = (2359296 * a3) ^ 0x80000000;
  v6 = 360.0;
  mem<f32>(a2 + (4)) = 0.0f;
  mem<f32>(a2 + (5)) = v5;
  v8 = (s16)(s32)(((f64)(s32)((2359296 * a3))) / v6) ^ 0x80000000;
  mem<f32>(a2 + (12)) = (f64)(s32)((s16)(s32)((v7 - v4) / v6));
  mem<f32>(a2 + (13)) = v5;
  return 2359296 * a3;
}

// 8016B298 move_080__FP13PARTICLE_WORKP7part_st
s32 move_080(u8* a1, u8* a2) {
    alignas(8) u8 frame_[2312] = {};  // original stack layout
    MATRIX (&v10)[48] = *reinterpret_cast<MATRIX (*)[48]>(frame_ + 8);
    s64& v11 = *reinterpret_cast<s64*>(frame_ + 56);
    f64& v12 = *reinterpret_cast<f64*>(frame_ + 64);
    s32& v14 = *reinterpret_cast<s32*>(frame_ + 76);
    f64& v15 = *reinterpret_cast<f64*>(frame_ + 80);
    f64& v16 = *reinterpret_cast<f64*>(frame_ + 88);
    s32& v18 = *reinterpret_cast<s32*>(frame_ + 100);
    s64& v19 = *reinterpret_cast<s64*>(frame_ + 104);
    f64& v20 = *reinterpret_cast<f64*>(frame_ + 112);
    s32& v22 = *reinterpret_cast<s32*>(frame_ + 124);
    f64 v4 = 0;
    f64 v5 = 0;
    s32 result = 0;
    u32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;

  if ( mem<f32>(a2 + 12) <= (f64)500.0f )
    mem<f32>(a2 + 52) = mem<f32>(a2 + 52) + 0.5;
  if ( mem<f32>(a2 + 52) <= (f64)6.0f )
    mem<f32>(a2 + 52) = 6.0f;
  v4 = 0.0f;
  mem<f32>(a2 + 12) = mem<f32>(a2 + 12) - mem<f32>(a2 + 52);
  if ( mem<f32>(a2 + 12) < v4 )
    mem<u16>(a2 + 30) = 1;
  v5 = 0.0f;
  mem<f32>(a2) = mem<f32>(a2 + 12);
  mem<f32>(a2 + 4) = v5;
  mem<f32>(a2 + 8) = v5;
  unit_matrix(P(v10));
  rot_z_matrix(mem<u16>(a2 + 48), P(v10));
  rot_y_matrix(mem<u16>(a2 + 56), P(v10));
  rot_vect(P(a2), P(a2), P(v10));
  result = mem<s16>(a2 + 50) + 1;
  mem<u16>(a2 + 50) = P(result);
  if ( (s16)result > 20 )
  {
    v9 = mem<u32>(a1 + 96);
  }
  else
  {
    v7 = mem<u32>(a1 + 96);
    v15 = hibyte(v7);
    v8 = mem<s16>(a2 + 50);
    v19 = byte1(v7) | 0x4330000000000000LL;
    v11 = byte2(v7) | 0x4330000000000000LL;
    v16 = v8 ^ 0x80000000;
    v20 = v8 ^ 0x80000000;
    v12 = v8 ^ 0x80000000;
    v18 = (s32)(f32)((f32)((f32)((f64)(u32)(hibyte(v7))) / 20.0f) * (f32)((f64)(s32)(v8)));
    v22 = (s32)(f32)((f32)((f32)((f64)(u32)(byte1(v7))) / 20.0f) * (f32)((f64)(s32)(v8)));
    result = v18 << 24;
    v14 = (s32)(f32)((f32)((f32)((f64)(u32)(byte2(v7))) / 20.0f) * (f32)((f64)(s32)(v8)));
    v9 = (u8)v7 | ((s16)v14 << 8) | (v18 << 24) | (v22 << 16);
  }
  mem<u32>(a2 + 36) = P(v9);
  return result;
}

// 8016B480 init_080__FP13PARTICLE_WORKP7part_sti
f32 init_080(u8* a1, u8* a2, s32 a3) {
    s32 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
  v11 = ((rand() % 360) << 16) ^ 0x80000000;
  mem<u16>(a2 + 48) = P((s32)(((f64)(s32)(((rand() % 360) << 16))) / 360.0));
  mem<u16>(a2 + 50) = 0;
  v5 = rand();
  v6 = 30.0f;
  v7 = 10.0f;
  v8 = 1000.0f;
  v12 = ((v5 % 360) << 16) ^ 0x80000000;
  mem<u16>(a2 + 56) = P((s32)(((f64)(s32)(((v5 % 360) << 16))) / 360.0));
  mem<f32>(a2 + 52) = v6;
  v9 = mem<f32>(a2 + 52);
  mem<f32>(a2 + 12) = (f32)((f32)v7 * mem<f32>(a2 + 52)) + (f32)v8;
  mem<u16>(a2 + 44) = P((u32)(s32)mem<f32>(a1 + 24) >> 16);
  return reinterpret_cast<f32*>(&v9)[1];
}

// 8016B5AC move_090__FP13PARTICLE_WORKP7part_st
s32 move_090(u8* a1, u8* a2) {
    alignas(8) u8 frame_[2312] = {};  // original stack layout
    MATRIX (&v8)[48] = *reinterpret_cast<MATRIX (*)[48]>(frame_ + 8);
    s64& v9 = *reinterpret_cast<s64*>(frame_ + 56);
    f64& v10 = *reinterpret_cast<f64*>(frame_ + 64);
    s32& v12 = *reinterpret_cast<s32*>(frame_ + 76);
    f64 v5 = 0;
    f64 v6 = 0;
    s32 result = 0;

  if ( (s16)--mem<u16>(a2 + 50) < 0 )
  {
    v9 = mem<s16>(a2 + 54) ^ 0x80000000 | 0x4330000000000000LL;
    v5 = 360.0;
    v6 = (f32)(mem<f32>(a2 + 16) - (f32)((f64)(s32)(mem<s16>(a2 + 54))));
    mem<f32>(a2 + 16) = v6;
    v10 = (mem<s16>(a2 + 50) << 17) ^ 0x80000000;
    v12 = (s32)(((f64)(s32)((mem<s16>(a2 + 50) << 17))) / v5);
    mem<u16>(a2 + 48) = P(v12);
    unit_matrix(P(v8));
    rot_y_matrix(mem<u16>(a2 + 48), P(v8));
    rot_vect(P(a2 + 12), P(a2), P(v8));
  }
  if ( mem<f32>(a2 + 4) < (f64)-2800.0f )
    mem<u16>(a2 + 30) = 1;
  result = mem<u32>(a1 + 88);
  if ( mem<u32>(result) == 1 )
  {
    mem<u32>(a2 + 36) = P(mem<u32>(a1 + 96));
  }
  else
  {
    mem<u16>(a2 + 56) += 10;
    result = set_rgba(P(mem<u32>(a1 + 96)), mem<u16>(a2 + 56));
    mem<u32>(a2 + 36) = P(result);
    if ( mem<s16>(a2 + 56) >= 100 )
      mem<u16>(a2 + 30) = 1;
  }
  return result;
}

// 8016B6E0 init_090__FP13PARTICLE_WORKP7part_sti
s32 init_090(u8* a1, u8* a2, s32 a3) {
    alignas(8) u8 frame_[2312] = {};  // original stack layout
    MATRIX (&v12)[48] = *reinterpret_cast<MATRIX (*)[48]>(frame_ + 8);
    f64& v13 = *reinterpret_cast<f64*>(frame_ + 56);
    f64& v14 = *reinterpret_cast<f64*>(frame_ + 64);
    s16 v5 = 0;
    u32 v6 = 0;
    s32 v7 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    s32 result = 0;

  v5 = a3;
  v13 = ((rand() % 360) << 16) ^ 0x80000000;
  v14 = (s32)(((f64)(s32)(((rand() % 360) << 16))) / 360.0);
  mem<u16>(a2 + 48) = P(loword(v14));
  mem<u16>(a2 + 50) = P(4 * v5);
  v6 = rand();
  if ( (v6 & 1 ^ (v6 >> 31)) == v6 >> 31 )
    mem<u16>(a2 + 52) = 1;
  else
    mem<u16>(a2 + 52) = -1;
  v7 = rand();
  v9 = 0.0f;
  v10 = 1000000.0f;
  mem<u16>(a2 + 54) = P(v7 % 30 + 10);
  mem<u16>(a2 + 56) = 0;
  v14 = (1000 * mem<s16>(a2 + 52)) ^ 0x80000000;
  mem<f32>(a2 + 12) = (f64)(s32)((1000 * mem<s16>(a2 + 52)));
  mem<f32>(a2 + 16) = v9;
  mem<f32>(a2 + 20) = v9;
  mem<f32>(a2 + 8) = v10;
  mem<f32>(a2 + 4) = v10;
  mem<f32>(a2) = v10;
  unit_matrix(P(v12));
  rot_y_matrix(mem<u16>(a2 + 48), P(v12));
  rot_vect(P(a2 + 12), P(a2 + 12), P(v12));
  v13 = (s32)mem<f32>(a1 + 24);
  mem<u16>(a2 + 44) = P(loword(v13));
  return result;
}

// 8016B868 sub_8016B868
s32 sub_8016B868(s32 result, s32 a2) {
  mem<u32>(a2 + 36) = P(mem<u32>(result + 96));
  return result;
}
