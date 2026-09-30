// part10.o, part11.o, part12.o, part13.o, part14.o, part15.o, part16.o, part17.o, part18.o, part19.o: draft translation, see work/tools/dec2cpp.py.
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

// 8016B874 init_100__FP13PARTICLE_WORKP7part_sti
s32 init_100(u8* a1, u8* a2, s32 a3) {
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;

  v3 = 12 * a3;
  v4 = mem<u32>(a1 + 92);
  mem<f32>(a2) = mem<f32>(v4 + v3);
  v5 = v4 + v3;
  mem<f32>(a2 + 4) = mem<f32>(v5 + 4);
  mem<f32>(a2 + 8) = mem<f32>(v5 + 8);
  mem<u16>(a2 + 44) = P((u32)(s32)mem<f32>(a1 + 24) >> 16);
  return (s32)a1;
}

// 8016B8B8 move_110__FP13PARTICLE_WORKP7part_st
s32 move_110(u8* a1, u8* a2) {
    u8* v2 = nullptr;
    s32 v4 = 0;
    u32 v5 = 0;
    u32 v6 = 0;
    s32 result = 0;

  v2 = P(a2);
  v4 = mem<s16>(a2 + 48);
  if ( v4 >= 30 )
  {
    if ( v4 > 30 )
    {
      v6 = (s32)((u64)(229064922500LL * (30 - (60 - v4))) >> 32) >> 4;
      a2 = P(set_loword(P(a2), v6 + (v6 >> 31)));
    }
  }
  else
  {
    v5 = (s32)((u64)(229064922500LL * (30 - v4)) >> 32) >> 4;
    a2 = P(set_loword(P(a2), v5 + (v5 >> 31)));
  }
  at<u32>(v2, 36) = P(set_rgba(P(mem<u32>(a1 + 96)), (s16)a2));
  result = at<s16>(v2, 48);
  at<u16>(v2, 48) = P(result + 1);
  if ( at<s16>(v2, 48) >= 60 )
    at<u16>(v2, 48) = 0;
  if ( mem<u32>(a1 + 88) )
  {
    at<u16>(v2, 46) = 0;
    result = mem<u32>(a1 + 88);
    if ( mem<u32>(result) == 1 )
      at<u16>(v2, 30) = 1;
  }
  return result;
}

// 8016B9AC init_110__FP13PARTICLE_WORKP7part_sti
s32 init_110(u8* a1, u8* a2, s32 a3) {
    f64 v3 = 0;
    s32 result = 0;

  v3 = 0.0f;
  result = (s32)mem<f32>(a1 + 24);
  mem<u16>(a2 + 44) = P(hiword(result));
  mem<f32>(a2) = v3;
  mem<f32>(a2 + 4) = v3;
  mem<f32>(a2 + 8) = v3;
  mem<u16>(a2 + 48) = 0;
  return result;
}

// 8016B9E4 move_120__FP13PARTICLE_WORKP7part_st
f32 move_120(u8* a1, u8* a2) {
    alignas(8) u8 frame_[2312] = {};  // original stack layout
    MATRIX (&v21)[48] = *reinterpret_cast<MATRIX (*)[48]>(frame_ + 8);
    f64& v22 = *reinterpret_cast<f64*>(frame_ + 56);
    s32& v24 = *reinterpret_cast<s32*>(frame_ + 68);
    f64& v25 = *reinterpret_cast<f64*>(frame_ + 72);
    s32& v27 = *reinterpret_cast<s32*>(frame_ + 84);
    f64& v28 = *reinterpret_cast<f64*>(frame_ + 88);
    s16 v4 = 0;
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
    s32 v18 = 0;
    f64 v19 = 0;

  v4 = mem<u16>(a2 + 54);
  mem<u16>(a2 + 54) = P(v4 + 1);
  if ( v4 <= 0 )
  {
    unit_matrix(P(v21));
    rot_y_matrix(mem<u16>(a2 + 48), P(v21));
    mul_matrix(P(a1 + 32), P(v21), P(v21));
    rot_vect(P(a2 + 12), P(a2), P(v21));
    v18 = mem<s16>(a2 + 50);
    v19 = mem<f32>(a1 + 24);
    v28 = v18 ^ 0x80000000;
    v12 = 0.0f;
    v27 = (s32)(v19 - 255.0 - ((f64)(s32)(v18)));
    mem<u16>(a2 + 44) = P(v27);
    mem<u32>(a2 + 36) = P(mem<u32>(a1 + 96));
  }
  else
  {
    v5 = mem<s16>(a2 + 52);
    v22 = v5 ^ 0x80000000;
    mem<f32>(a2 + 12) = mem<f32>(a2 + 12) - (f32)((f64)(s32)(v5));
    unit_matrix(P(v21));
    rot_y_matrix(mem<u16>(a2 + 48), P(v21));
    mul_matrix(P(a1 + 32), P(v21), P(v21));
    rot_vect(P(a2 + 12), P(a2), P(v21));
    if ( mem<f32>(a2 + 12) < (f64)0.0f )
      mem<u16>(a2 + 30) = 1;
    v6 = mem<s16>(a2 + 50);
    v7 = mem<f32>(a1 + 24);
    v22 = v6 ^ 0x80000000;
    v9 = 2.8;
    v10 = 0.0f;
    v24 = (s32)(v7 - 255.0 - ((f64)(s32)(v6)));
    mem<u16>(a2 + 44) = P(v24);
    v25 = mem<s16>(a2 + 50) ^ 0x80000000;
    v27 = (s32)((f64)(s32)(mem<s16>(a2 + 50)) + v9);
    mem<u16>(a2 + 50) = P(v27);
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
    v14 = mem<u16>(a2 + 54);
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

// 8016BC78 init_120__FP13PARTICLE_WORKP7part_sti
f32 init_120(u8* a1, u8* a2, s32 a3) {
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

// 8016BDC0 move_130__FP13PARTICLE_WORKP7part_st
s32 move_130(u8* a1, u8* a2) {
    f64 v2 = 0;
    s32 v4 = 0;
    s32 result = 0;

  v2 = 255.0;
  mem<f32>(a2 + 8) = mem<f32>(a2 + 8) + 5.0f;
  mem<f32>(a2) = mem<f32>(a2) + mem<f32>(a2 + 12);
  mem<f32>(a2 + 4) = mem<f32>(a2 + 4) - mem<f32>(a2 + 16);
  mem<u16>(a2 + 44) = P((s32)(v2 - mem<f32>(a2 + 8)));
  if ( mem<s16>(a2 + 46) >= mem<s16>(a1 + 4) / 2 )
  {
    mem<f32>(a2 + 12) = mem<f32>(a2 + 12) - mem<f32>(a2 + 48);
    mem<f32>(a2 + 16) = mem<f32>(a2 + 16) - mem<f32>(a2 + 52);
  }
  v4 = mem<s16>(a2 + 46);
  if ( v4 < 20 )
  {
    mem<u32>(a2 + 36) = 2093416447;
    return 2093416448;
  }
  else
  {
    result = set_rgba(P(mem<u32>(a1 + 96)), 10 * (v4 - 20));
    mem<u32>(a2 + 36) = P(result);
  }
  return result;
}

// 8016BEA4 init_130__FP13PARTICLE_WORKP7part_sti
f32 init_130(u8* a1, u8* a2, s32 a3) {
    alignas(8) u8 frame_[2312] = {};  // original stack layout
    MATRIX (&v11)[48] = *reinterpret_cast<MATRIX (*)[48]>(frame_ + 8);
    s32& v13 = *reinterpret_cast<s32*>(frame_ + 60);
    s64& v14 = *reinterpret_cast<s64*>(frame_ + 64);
    s64& v15 = *reinterpret_cast<s64*>(frame_ + 72);
    s32& v17 = *reinterpret_cast<s32*>(frame_ + 84);
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;

  if ( mem<u16>(a1) == 4 )
  {
    mem<f32>(a2 + 12) = 0.0f;
    v5 = get_tan(0x2000);
    mem<f32>(a2 + 16) = 45.0f * (f32)v5;
  }
  else
  {
    mem<f32>(a2 + 12) = 0.0f;
    v6 = get_tan(0x2000);
    mem<f32>(a2 + 16) = 10.0f * (f32)v6;
  }
  v13 = (s32)mem<f32>(a2 + 16);
  v14 = (v13 - rand() % v13) ^ 0x80000000 | 0x4330000000000000LL;
  mem<f32>(a2 + 16) = (f64)(s32)((v13 - rand() % v13));
  unit_matrix(P(v11));
  v15 = ((rand() % 360) << 16) ^ 0x80000000 | 0x4330000000000000LL;
  v17 = (s32)(((f64)(s32)(((rand() % 360) << 16))) / 360.0);
  rot_z_matrix(v17, P(v11));
  rot_y_matrix(0x8000, P(v11));
  mul_matrix(P(a1 + 32), P(v11), P(v11));
  rot_vect(P(a2 + 12), P(a2 + 12), P(v11));
  if ( mem<u16>(a1) == 4 )
  {
    v7 = 15.0f;
    mem<f32>(a2 + 48) = mem<f32>(a2 + 12) / 15.0f;
    mem<f32>(a2 + 52) = mem<f32>(a2 + 16) / (f32)v7;
  }
  else
  {
    v8 = 0.0f;
    mem<f32>(a2 + 48) = 0.0f;
    mem<f32>(a2 + 52) = v8;
    mem<f32>(a2 + 56) = v8;
  }
  v9 = 0.0f;
  mem<f32>(a2) = 0.0f;
  mem<f32>(a2 + 4) = v9;
  mem<f32>(a2 + 8) = v9;
  v17 = (s32)mem<f32>(a1 + 24);
  mem<u16>(a2 + 44) = P(v17);
  return reinterpret_cast<f32*>(&v7)[1];
}

// 8016C068 move_140__FP13PARTICLE_WORKP7part_st
s32 move_140(u8* a1, u8* a2) {
    alignas(8) u8 frame_[128] = {};  // original stack layout
    f32 (&v16)[4] = *reinterpret_cast<f32 (*)[4]>(frame_ + 8);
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
    f32* v13 = nullptr;
    s32 v14 = 0;

  v17 = (mem<s16>(a2 + 54) * mem<s16>(a2 + 54) + mem<s16>(a2 + 56) * mem<s16>(a2 + 56) + mem<s16>(a2 + 58) * mem<s16>(a2 + 58)) ^ 0x80000000 | 0x4330000000000000LL;
  v4 = get_sqrt((f32)((f64)(s32)((mem<s16>(a2 + 54) * mem<s16>(a2 + 54) + mem<s16>(a2 + 56) * mem<s16>(a2 + 56) + mem<s16>(a2 + 58) * mem<s16>(a2 + 58)))));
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
    v16[0] = (f64)(s32)(mem<s16>(a2 + 54));
    v11 = mem<f32>(a2 + 16);
    v24 = mem<s16>(a2 + 56) ^ 0x80000000;
    v26 = (s32)(f32)((f32)((f64)(s32)(mem<s16>(a2 + 56))) + (f32)v11);
    mem<u16>(a2 + 56) = P(v26);
    v27 = mem<s16>(a2 + 56) ^ 0x80000000;
    v16[1] = (f64)(s32)(mem<s16>(a2 + 56));
    v12 = mem<f32>(a2 + 20);
    v28 = mem<s16>(a2 + 58) ^ 0x80000000;
    v30 = (s32)(f32)((f32)((f64)(s32)(mem<s16>(a2 + 58))) + (f32)v12);
    mem<u16>(a2 + 58) = P(v30);
    v31 = mem<s16>(a2 + 58) ^ 0x80000000;
    v16[2] = (f64)(s32)(mem<s16>(a2 + 58));
    rot_trans_vect(P((u8*)v16), P(a2), P(mem<u32>(a1 + 80)));
  }
  v13 = P(mem<u32>(a1 + 92));
  if ( v13 )
  {
    v31 = (s32)mem<f32>(v13);
    v14 = ((s32)mem<f32>(v13));
  }
  else
  {
    v14 = 4;
  }
  mem<u32>(a2 + 36) = P(mem<s32>(gc<u8>(0x8037C460) + 4 * (v14)));
  return (s32)(gc<u8>(0x8037C460));
}

// 8016C2C4 init_140__FP13PARTICLE_WORKP7part_sti
s32 init_140(u8* a1, u8* a2, s32 a3) {
    alignas(8) u8 frame_[2312] = {};  // original stack layout
    MATRIX (&v12)[48] = *reinterpret_cast<MATRIX (*)[48]>(frame_ + 8);
    f64& v13 = *reinterpret_cast<f64*>(frame_ + 56);
    s64& v14 = *reinterpret_cast<s64*>(frame_ + 64);
    s32& v16 = *reinterpret_cast<s32*>(frame_ + 76);
    s64& v17 = *reinterpret_cast<s64*>(frame_ + 80);
    s32& v19 = *reinterpret_cast<s32*>(frame_ + 92);
    s32& v21 = *reinterpret_cast<s32*>(frame_ + 100);
    s32& v23 = *reinterpret_cast<s32*>(frame_ + 108);
    s32& v25 = *reinterpret_cast<s32*>(frame_ + 116);
    s32& v27 = *reinterpret_cast<s32*>(frame_ + 124);
    f64 v3 = 0;
    s16 v4 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    s32 result = 0;

  v3 = 0.0f;
  v4 = a3;
  v7 = mem<u32>(a1 + 92);
  mem<f32>(a2) = 0.0f;
  mem<f32>(a2 + 4) = v3;
  v8 = rand();
  v9 = (f32)(mem<f32>(v7 + 4) / 100.0f);
  v13 = (v8 % 1500) ^ 0x80000000;
  mem<f32>(a2 + 8) = -(f32)((f32)v9 * (f32)((f64)(s32)((v8 % 1500))));
  unit_matrix(P(v12));
  v14 = ((rand() % 60 + 180) << 16) ^ 0x80000000 | 0x4330000000000000LL;
  v16 = (s32)(((f64)(s32)(((rand() % 60 + 180) << 16))) / 360.0);
  rot_y_matrix(v16, P(v12));
  v17 = ((rand() % 360) << 16) ^ 0x80000000 | 0x4330000000000000LL;
  v19 = (s32)(((f64)(s32)(((rand() % 360) << 16))) / 360.0);
  rot_z_matrix(v19, P(v12));
  rot_trans_vect(P(a2), P(a2), P(v12));
  v10 = 0.0f;
  v21 = (s32)mem<f32>(a2);
  mem<u16>(a2 + 54) = P(v21);
  v23 = (s32)mem<f32>(a2 + 4);
  mem<u16>(a2 + 56) = P(v23);
  v25 = (s32)mem<f32>(a2 + 8);
  mem<u16>(a2 + 58) = P(v25);
  mem<f32>(a2 + 12) = v10;
  mem<f32>(a2 + 16) = v10;
  mem<f32>(a2 + 20) = v10;
  v27 = (s32)mem<f32>(a1 + 24);
  mem<u16>(a2 + 44) = P(v27);
  mem<u16>(a2 + 48) = P((s16)rand() % 10);
  result = mem<s16>(a2 + 48) + 1;
  mem<u16>(a2 + 48) = P(result);
  mem<u16>(a2 + 50) = 10;
  mem<u16>(a2 + 52) = P(v4);
  return result;
}

// 8016C4F8 move_150__FP13PARTICLE_WORKP7part_st
s32 move_150(u8* a1, u8* a2) {
    alignas(8) u8 frame_[2312] = {};  // original stack layout
    MATRIX (&v22)[48] = *reinterpret_cast<MATRIX (*)[48]>(frame_ + 8);
    s64& v23 = *reinterpret_cast<s64*>(frame_ + 56);
    s32& v25 = *reinterpret_cast<s32*>(frame_ + 68);
    f64& v26 = *reinterpret_cast<f64*>(frame_ + 72);
    f64& v27 = *reinterpret_cast<f64*>(frame_ + 80);
    s32& v29 = *reinterpret_cast<s32*>(frame_ + 92);
    f64& v30 = *reinterpret_cast<f64*>(frame_ + 96);
    s32& v32 = *reinterpret_cast<s32*>(frame_ + 108);
    s16 v5 = 0;
    u32 v6 = 0;
    s16 v7 = 0;
    s16 v8 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    s32 v12 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    s32 v16 = 0;
    f64 v17 = 0;
    f32* v18 = nullptr;
    s32 v19 = 0;
    s32 v20 = 0;
    s32 result = 0;
  v5 = mem<u16>(a2 + 48);
  v6 = mem<s16>(a2 + 56) ^ 0x80000000;
  --v5;
  v23 = v6 | 0x4330000000000000LL;
  mem<u16>(a2 + 48) = P(v5);
  if ( v5 > 0 )
  {
    mem<u16>(a2 + 44) = 0;
  }
  else
  {
    if ( (f32)((f64)(s32)((v6) ^ 0x80000000)) < (f64)800.0f )
    {
      v23 = (s32)(f32)((f32)((f32)(800.0f - (f32)((f64)(s32)((v6) ^ 0x80000000))) / 800.0f) * mem<f32>(a1 + 24));
      mem<u16>(a2 + 44) = P(v23);
    }
    else if ( mem<s16>(a2 + 58) <= 0 )
    {
      mem<f32>(a2 + 12) = 0.0f;
      mem<u16>(a2 + 52) = 100;
    }
    else
    {
      mem<u16>(a2 + 44) = 0;
    }
    v7 = mem<u16>(a2 + 52);
    v8 = mem<u16>(a2 + 54);
    mem<u16>(a2 + 52) = P(v7 + v8);
    v10 = 360.0;
    mem<f32>(a2 + 12) = mem<f32>(a2 + 12) - mem<f32>(a2 + 16);
    v23 = (mem<s16>(a2 + 50) << 16) ^ 0x80000000;
    v25 = (s32)(((f64)(s32)((mem<s16>(a2 + 50) << 16))) / v10);
    v11 = get_cos(v25);
    v12 = mem<s16>(a2 + 52);
    v26 = v12 ^ 0x80000000;
    v14 = 360.0;
    mem<f32>(a2) = (f32)((f64)(s32)(v12)) * (f32)v11;
    mem<f32>(a2 + 4) = mem<f32>(a2 + 12);
    v27 = (mem<s16>(a2 + 50) << 16) ^ 0x80000000;
    v29 = (s32)(((f64)(s32)((mem<s16>(a2 + 50) << 16))) / v14);
    v15 = get_sin(v29);
    v16 = mem<s16>(a2 + 52);
    v30 = v16 ^ 0x80000000;
    mem<f32>(a2 + 8) = (f32)((f64)(s32)(v16)) * (f32)v15;
    v17 = get_sqrt((f32)((f32)(mem<f32>(a2 + 8) * mem<f32>(a2 + 8)) + (f32)((f32)(mem<f32>(a2) * mem<f32>(a2)) + (f32)(mem<f32>(a2 + 4) * mem<f32>(a2 + 4)))));
    v32 = (s32)v17;
    mem<u16>(a2 + 56) = P((s32)v17);
    unit_matrix(P(v22));
    rot_x_matrix(49152, P(v22));
    rot_vect(P(a2), P(a2), P(v22));
    rot_trans_vect(P(a2), P(a2), P(mem<u32>(a1 + 80)));
  }
  v18 = P(mem<u32>(a1 + 92));
  if ( v18 )
  {
    v32 = (s32)mem<f32>(v18);
    v19 = v32;
  }
  else
  {
    v19 = 4;
  }
  mem<u32>(a2 + 36) = P(mem<s32>(gc<u8>(0x8037C460) + 4 * (v19)));
  if ( !mem<u32>(mem<u32>(a1 + 88)) && !mem<u16>(a2 + 58) )
    mem<u16>(a2 + 58) = 1;
  v20 = mem<s16>(a2 + 58);
  if ( v20 > 0 )
    mem<u16>(a2 + 58) = P(v20 + 1);
  result = mem<u32>(a1 + 120);
  if ( mem<s16>(a2 + 58) < 60 )
    mem<u16>(result + 46) = 0;
  else
    mem<u16>(result + 46) = P(mem<u16>(a1 + 4));
  return result;
}

// 8016C7B4 init_150__FP13PARTICLE_WORKP7part_sti
f32 init_150(u8* a1, u8* a2, s32 a3) {
    s16 v6 = 0;
    f64 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    u32 v10 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    f64 v15 = 0;
    f64 v16 = 0;
    f64 v17 = 0;
    f64 v18 = 0;
    f64 v21 = 0;
    f64 v22 = 0;
    f64 v23 = 0;
    f64 v24 = 0;
    f64 v25 = 0;
    f64 v26 = 0;

  v6 = a3;
  v7 = (f32)(mem<f32>(mem<u32>(a1 + 92) + 4) / 100.0f);
  v8 = rand();
  v9 = (s32)(f32)(100.0f * (f32)v7);
  mem<u16>(a2 + 48) = P(v8 % 60);
  mem<u16>(a2 + 50) = P(12 * v6);
  mem<u16>(a2 + 52) = P(v9);
  v21 = (rnd(2) + 3) ^ 0x80000000;
  mem<u16>(a2 + 54) = P((s32)(f32)((f32)v7 * (f32)((f64)(s32)((rnd(2) + 3)))));
  mem<u16>(a2 + 56) = P(rnd(10));
  v10 = rand();
  v22 = (rol32((v10 << 27) - (v10 >> 31), 5) + (v10 >> 31)) ^ 0x80000000;
  v12 = 360.0;
  mem<f32>(a2 + 16) = (f32)v7 * (f32)((f64)(s32)((rol32((v10 << 27) - (v10 >> 31), 5) + (v10 >> 31))));
  mem<u16>(a2 + 58) = 0;
  v23 = (mem<s16>(a2 + 50) << 16) ^ 0x80000000;
  v13 = get_cos((s32)(((f64)(s32)((mem<s16>(a2 + 50) << 16))) / v12));
  v24 = mem<s16>(a2 + 52) ^ 0x80000000;
  v15 = 360.0;
  mem<f32>(a2) = (f32)((f64)(s32)(mem<s16>(a2 + 52))) * (f32)v13;
  v25 = (mem<s16>(a2 + 50) << 16) ^ 0x80000000;
  v16 = get_sin((s32)(((f64)(s32)((mem<s16>(a2 + 50) << 16))) / v15));
  v26 = mem<s16>(a2 + 52) ^ 0x80000000;
  v17 = 0.0f;
  v18 = (f32)((f32)((f64)(s32)(mem<s16>(a2 + 52))) * (f32)v16);
  mem<f32>(a2 + 8) = v18;
  mem<f32>(a2 + 4) = v17;
  mem<f32>(a2 + 12) = v17;
  mem<u16>(a2 + 44) = P((u32)(s32)mem<f32>(a1 + 24) >> 16);
  return reinterpret_cast<f32*>(&v18)[1];
}

// 8016C9C4 move_160__FP13PARTICLE_WORKP7part_st
s32 move_160(u8* a1, u8* a2) {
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
    mem<u16>(a2 + 44) -= 5;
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
    mem<u32>(a2 + 36) = P(set_rgba( (u8)mem<u32>(a1 + 96) | mem<u32>(a1 + 96) & 0xFF00 | (mem<s16>(a2 + 56) << 24) | mem<u32>(a1 + 96) & 0xFF0000, mem<u16>(a2 + 50)));
    a1 = P((u8*)mem<s16>(a2 + 50));
    mem<u16>(a2 + 50) = P((u16)a1 + 2);
    if ( mem<s16>(a2 + 50) >= 100 || mem<s16>(a2 + 44) < 5 )
      mem<u16>(a2 + 30) = 1;
  }
  return (s32)a1;
}

// 8016CB90 init_160__FP13PARTICLE_WORKP7part_sti
s32 init_160(u8* a1, u8* a2, s32 a3) {
    alignas(8) u8 frame_[2312] = {};  // original stack layout
    MATRIX (&v13)[48] = *reinterpret_cast<MATRIX (*)[48]>(frame_ + 8);
    s64& v14 = *reinterpret_cast<s64*>(frame_ + 56);
    s64& v15 = *reinterpret_cast<s64*>(frame_ + 64);
    s32& v17 = *reinterpret_cast<s32*>(frame_ + 76);
    s64& v18 = *reinterpret_cast<s64*>(frame_ + 80);
    s64& v19 = *reinterpret_cast<s64*>(frame_ + 88);
    s32& v21 = *reinterpret_cast<s32*>(frame_ + 100);
    f64& v22 = *reinterpret_cast<f64*>(frame_ + 104);
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    s32 result = 0;
    f64 v11 = 0;

  mem<u16>(a2 + 48) = 0;
  v6 = 1.25f;
  mem<u16>(a2 + 50) = 0;
  mem<f32>(a2 + 52) = v6;
  mem<u16>(a2 + 56) = P(rnd(50) + 200);
  v7 = 0.0f;
  mem<u16>(a2 + 58) = 0;
  mem<f32>(a2 + 12) = v7;
  v14 = (rand() % 10) ^ 0x80000000 | 0x4330000000000000LL;
  v8 = (f32)((f64)(s32)((rand() % 10)));
  v9 = get_tan(5461);
  mem<f32>(a2 + 16) = (f32)(15.0f * (f32)v9) + (f32)v8;
  v15 = (rand() % 20) ^ 0x80000000 | 0x4330000000000000LL;
  mem<f32>(a2 + 20) = (f64)(s32)((rand() % 20));
  v17 = (s32)mem<f32>(a2 + 16);
  v18 = (v17 - rand() % v17) ^ 0x80000000 | 0x4330000000000000LL;
  mem<f32>(a2 + 16) = (f64)(s32)((v17 - rand() % v17));
  unit_matrix(P(v13));
  v19 = ((rand() % 360) << 16) ^ 0x80000000 | 0x4330000000000000LL;
  v21 = (s32)(((f64)(s32)(((rand() % 360) << 16))) / 360.0);
  rot_z_matrix(v21, P(v13));
  mul_matrix(P(a1 + 32), P(v13), P(v13));
  rot_vect(P(a2 + 12), P(a2 + 12), P(v13));
  v11 = 0.0f;
  mem<f32>(a2) = 0.0f;
  mem<f32>(a2 + 4) = v11;
  mem<f32>(a2 + 8) = v11;
  v22 = (s32)mem<f32>(a1 + 24);
  mem<u16>(a2 + 44) = P(loword(v22));
  return result;
}

// 8016CD9C move_170__FP13PARTICLE_WORKP7part_st
f32 move_170(u8* a1, u8* a2) {
    u8* v3 = nullptr;
    f64 v4 = 0;
    s32* v5 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    f64 v9 = 0;
    s64 v11 = 0;
    f64 v12 = 0;

  v3 = P(a1);
  if ( mem<s16>(a2 + 46) <= 5 )
  {
    v4 = 0.7;
    mem<f32>(a2) = -(0.7 * mem<f32>(a2 + 12) - mem<f32>(a2));
    mem<f32>(a2 + 4) = v4 * mem<f32>(a2 + 16) + mem<f32>(a2 + 4);
    mem<f32>(a2 + 8) = -(v4 * mem<f32>(a2 + 20) - mem<f32>(a2 + 8));
  }
  mem<f32>(a2) = mem<f32>(a2) + mem<f32>(a2 + 12);
  mem<f32>(a2 + 4) = mem<f32>(a2 + 4) - mem<f32>(a2 + 16);
  mem<f32>(a2 + 8) = mem<f32>(a2 + 8) + mem<f32>(a2 + 20);
  if ( mem<s16>(a2 + 46) >= mem<s16>(a1 + 4) / 2 )
  {
    mem<f32>(a2 + 12) = mem<f32>(a2 + 12) - mem<f32>(a2 + 48);
    mem<f32>(a2 + 16) = mem<f32>(a2 + 16) - mem<f32>(a2 + 52);
    mem<f32>(a2 + 20) = mem<f32>(a2 + 20) - mem<f32>(a2 + 56);
  }
  v5 = P(mem<u32>(a1 + 88));
  v6 = mem<s32>(v5);
  if ( mem<s32>(v5) == 2 )
  {
    a1 = P((u8*)-1808495617);
  }
  else if ( mem<s32>(v5) >= 2 )
  {
    if ( v6 == 4 )
      a1 = P((u8*)-85589761);
  }
  else if ( v6 )
  {
    if ( v6 >= 0 )
      a1 = P((u8*)778579199);
  }
  else
  {
    a1 = P((u8*)676053247);
  }
  v7 = mem<s16>(a2 + 46);
  if ( v7 < 20 )
    mem<u32>(a2 + 36) = P(a1);
  else
    mem<u32>(a2 + 36) = P(set_rgba((u32)a1, 5 * (v7 - 20)));
  v8 = at<s16>(v3, 4);
  v12 = v8 ^ 0x80000000;
  v11 = (v8 - mem<s16>(a2 + 46)) ^ 0x80000000 | 0x4330000000000000LL;
  v9 = (f32)((f64)(s32)((v8 - mem<s16>(a2 + 46))));
  mem<u16>(a2 + 44) = P((s32)(f32)((f32)(3.0f * (f32)(42.5f * (f32)((f32)((f64)(s32)((v8 - mem<s16>(a2 + 46)))) / (f32)((f64)(s32)(v8))))) + 42.5f));
  return reinterpret_cast<f32*>(&v9)[1];
}

// 8016CF7C init_170__FP13PARTICLE_WORKP7part_sti
f32 init_170(u8* a1, u8* a2, s32 a3) {
    s32 v5 = 0;
    f64 v6 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    f64 v16 = 0;
    f64 v17 = 0;

  if ( mem<u16>(a1) == 15 )
  {
    v11 = rnd(40) ^ 0x80000000;
    mem<f32>(a2 + 12) = (f64)(s32)(rnd(40));
    v13 = rnd(40) ^ 0x80000000;
    mem<f32>(a2 + 16) = (f64)(s32)(rnd(40));
    v5 = rnd(40);
  }
  else
  {
    v16 = rnd(25) ^ 0x80000000;
    mem<f32>(a2 + 12) = (f64)(s32)(rnd(25));
    v14 = rnd(25) ^ 0x80000000;
    mem<f32>(a2 + 16) = (f64)(s32)(rnd(25));
    v5 = rnd(25);
  }
  v6 = 0.0f;
  mem<f32>(a2 + 20) = (f64)(s32)(v5);
  if ( mem<u16>(a1) == 15 )
  {
    v17 = (mem<s16>(a1 + 4) / 2) ^ 0x80000000;
    mem<f32>(a2 + 48) = mem<f32>(a2 + 12) / (f32)((f64)(s32)((mem<s16>(a1 + 4) / 2)));
    v15 = (mem<s16>(a1 + 4) / 2) ^ 0x80000000;
    mem<f32>(a2 + 52) = mem<f32>(a2 + 16) / (f32)((f64)(s32)((mem<s16>(a1 + 4) / 2)));
    v6 = mem<f32>(a2 + 20);
    v12 = (mem<s16>(a1 + 4) / 2) ^ 0x80000000;
    mem<f32>(a2 + 56) = mem<f32>(a2 + 20) / (f32)((f64)(s32)((mem<s16>(a1 + 4) / 2)));
  }
  else
  {
    v8 = 0.0f;
    mem<f32>(a2 + 48) = 0.0f;
    mem<f32>(a2 + 52) = v8;
    mem<f32>(a2 + 56) = v8;
  }
  v9 = 0.0f;
  mem<f32>(a2) = 0.0f;
  mem<f32>(a2 + 4) = v9;
  mem<f32>(a2 + 8) = v9;
  mem<u16>(a2 + 44) = P((u32)(s32)mem<f32>(a1 + 24) >> 16);
  return reinterpret_cast<f32*>(&v6)[1];
}

// 8016D18C move_180__FP13PARTICLE_WORKP7part_st
s32 move_180(u8* a1, u8* a2) {
    s32 result = 0;
    s32 v3 = 0;
    f64 v4 = 0;
    s64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;

  v4 = mem<s16>(a2 + 46) ^ 0x80000000;
  v5 = mem<s16>(a1 + 4) ^ 0x80000000 | 0x4330000000000000LL;
  v7 = mem<s16>(a2 + 48) ^ 0x80000000;
  v8 = mem<s16>(a2 + 50) ^ 0x80000000;
  v6 = mem<s16>(a2 + 52) ^ 0x80000000;
  mem<u32>(a2 + 36) = P(((s16)(s32)(f32)((f32)((f64)(s32)(mem<s16>(a2 + 52))) * (f32)(1.0f - (f32)((f32)((f64)(s32)(mem<s16>(a2 + 46))) / (f32)((f64)(s32)(mem<s16>(a1 + 4)))))) << 8) | ((s32)(f32)((f32)((f64)(s32)(mem<s16>(a2 + 48))) * (f32)(1.0f - (f32)((f32)((f64)(s32)(mem<s16>(a2 + 46))) / (f32)((f64)(s32)(mem<s16>(a1 + 4)))))) << 24) | ((s32)(f32)((f32)((f64)(s32)(mem<s16>(a2 + 50))) * (f32)(1.0f - (f32)((f32)((f64)(s32)(mem<s16>(a2 + 46))) / (f32)((f64)(s32)(mem<s16>(a1 + 4)))))) << 16) | 0x40);
  result = mem<s16>(a2 + 54);
  mem<u16>(a2 + 54) = P(result + mem<u16>(a2 + 56));
  v3 = mem<s16>(a2 + 54);
  if ( v3 < 255 )
  {
    if ( (s16)v3 <= 0 )
    {
      result = -mem<s16>(a2 + 56);
      mem<u32>(a2 + 54) = P((u16)result);
    }
  }
  else
  {
    result = -mem<s16>(a2 + 56);
    mem<u16>(a2 + 56) = P(result);
    mem<u16>(a2 + 54) = 255;
  }
  mem<u16>(a2 + 44) = P(mem<u16>(a2 + 54));
  return result;
}

// 8016D2CC init_180__FP13PARTICLE_WORKP7part_sti
s32 init_180(u8* a1, u8* a2, s32 a3) {
    u32 v5 = 0;
    s32 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    s32 result = 0;
    f64 v11 = 0;
    f64 v12 = 0;

  v5 = rand();
  mem<u16>(a2 + 48) = P(rol32((v5 << 25) - (v5 >> 31), 7) + (v5 >> 31) + 127);
  mem<u16>(a2 + 50) = P(rand() % 50 + 50);
  mem<u16>(a2 + 52) = 0;
  mem<u16>(a2 + 54) = P(rand() % 255);
  v6 = rand();
  v7 = 0.0f;
  v8 = 0.0f;
  v9 = 0.0f;
  mem<u16>(a2 + 56) = P(v6 % 15);
  set_vector3d(P(a2), v7, v8, v9);
  rot_trans_vect(P(a2), P(a2), P(mem<u32>(a1 + 80)));
  v11 = rnd(30) ^ 0x80000000;
  mem<f32>(a2) = mem<f32>(a2) + (f32)((f64)(s32)(rnd(30)));
  v12 = rnd(10) ^ 0x80000000;
  mem<f32>(a2 + 4) = mem<f32>(a2 + 4) + (f32)((f64)(s32)(rnd(10)));
  mem<f32>(a2 + 8) = mem<f32>(a2 + 8) + (f32)((f64)(s32)(rnd(30)));
  mem<u16>(a2 + 44) = P((u32)(s32)mem<f32>(a1 + 24) >> 16);
  result = rand();
  if ( (result & 1 ^ ((u32)result >> 31)) == (u32)result >> 31 )
    mem<u32>(a1 + 28) = 18;
  else
    mem<u32>(a1 + 28) = 20;
  return result;
}

// 8016D4A0 move_190__FP13PARTICLE_WORKP7part_st
s32 move_190(u8* a1, u8* a2) {
    u32 v3 = 0;
    s32 result = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    s32 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
  v9 = mem<s16>(a2 + 46) ^ 0x80000000;
  v3 = mem<s16>(a1 + 4) ^ 0x80000000;
  result = mem<s16>(a2 + 58) - 1;
  v5 = 1.0f;
  v6 = (f32)((f64)(s32)(mem<s16>(a2 + 46)));
  mem<u16>(a2 + 58) = P(result);
  if ( (result & 0x8000u) != 0 )
  {
    mem<f32>(a2) = mem<f32>(a2) + mem<f32>(a2 + 12);
    mem<f32>(a2 + 4) = mem<f32>(a2 + 4) + mem<f32>(a2 + 16);
    mem<f32>(a2 + 8) = mem<f32>(a2 + 8) + mem<f32>(a2 + 20);
    v11 = mem<s16>(a2 + 48) ^ 0x80000000;
    v12 = mem<s16>(a2 + 50) ^ 0x80000000;
    v10 = mem<s16>(a2 + 52) ^ 0x80000000;
    v7 = (f32)((f32)v5 - (f32)((f32)v6 / (f32)((f64)(s32)((v3) ^ 0x80000000))));
    mem<u32>(a2 + 36) = P(((s16)(s32)(f32)((f32)((f64)(s32)(mem<s16>(a2 + 52))) * (f32)v7) << 8) | ((s32)(f32)((f32)((f64)(s32)(mem<s16>(a2 + 48))) * (f32)v7) << 24) | ((s32)(f32)((f32)((f64)(s32)(mem<s16>(a2 + 50))) * (f32)v7) << 16) | 0xFF);
    result = mem<s16>(a2 + 54);
    mem<u16>(a2 + 54) = P(result + mem<u16>(a2 + 56));
    v8 = mem<s16>(a2 + 54);
    if ( v8 < 255 )
    {
      if ( (s16)v8 <= 0 )
      {
        result = -mem<s16>(a2 + 56);
        mem<u32>(a2 + 54) = P((u16)result);
      }
    }
    else
    {
      result = -mem<s16>(a2 + 56);
      mem<u16>(a2 + 56) = P(result);
      mem<u16>(a2 + 54) = 255;
    }
    mem<u16>(a2 + 44) = P(mem<u16>(a2 + 54));
  }
  return result;
}

// 8016D624 init_190__FP13PARTICLE_WORKP7part_sti
s32 init_190(u8* a1, u8* a2, s32 a3) {
    s32 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    s32 result = 0;
    f64 v16 = 0;
    s32 v17 = 0;
    f64 v18 = 0;
    f64 v19 = 0;

  v16 = ((rand() % 360) << 16) ^ 0x80000000;
  v6 = rand() % 200;
  v17 = (s32)(((f64)(s32)(((rand() % 360) << 16))) / 360.0);
  v7 = get_cos(v17);
  v18 = v6 ^ 0x80000000;
  v8 = 0.0f;
  mem<f32>(a2) = (f32)((f64)(s32)(v6)) * (f32)v7;
  mem<f32>(a2 + 4) = v8;
  v9 = get_sin(v17);
  v19 = v6 ^ 0x80000000;
  v10 = -15.0f;
  v11 = (f32)((f32)((f64)(s32)(v6)) * (f32)v9);
  v12 = 0.0f;
  v13 = 0.0f;
  mem<f32>(a2 + 8) = v11;
  set_vector3d(P(a2 + 12), v12, v10, v13);
  rot_trans_vect(P(a2), P(a2), P(a1 + 32));
  mem<u16>(a2 + 44) = P((u32)(s32)mem<f32>(a1 + 24) >> 16);
  mem<u16>(a2 + 48) = 255;
  mem<u16>(a2 + 50) = 255;
  mem<u16>(a2 + 52) = 0;
  mem<u16>(a2 + 54) = P(rand() % 255);
  mem<u16>(a2 + 56) = P(rand() % 5 + 5);
  result = rand();
  mem<u16>(a2 + 58) = P((s16)result % 120);
  return result;
}

// 8016D82C sub_8016D82C
s32 sub_8016D82C(s32 result, s32 a2) {
  if ( mem<u16>(a2 + 48) )
  {
    --mem<u16>(a2 + 48);
  }
  else
  {
    mem<f32>(a2) = mem<f32>(a2) + mem<f32>(a2 + 12);
    mem<f32>(a2 + 4) = mem<f32>(a2 + 4) + mem<f32>(a2 + 16);
    mem<f32>(a2 + 8) = mem<f32>(a2 + 8) + mem<f32>(a2 + 20);
    if ( mem<u16>(a2 + 50) )
    {
      if ( mem<f32>(a2 + 4) >= (f64)(f32)(mem<f32>(a2 + 52) - 100.0f) )
        mem<u16>(a2 + 30) = 1;
    }
    else if ( mem<f32>(a2 + 4) <= (f64)(f32)(mem<f32>(a2 + 52) - 3200.0f) )
    {
      mem<u16>(a2 + 30) = 1;
    }
    mem<u32>(a2 + 36) = P(mem<u32>(result + 96));
  }
  return result;
}
