// efc_beam.o, efc_circle.o, efc_flash.o, efc_hahen.o, efc_laser00.o, efc_lens_flare.o, efc_lightning.o, efc_muffler.o, efc_ray.o, efc_swep.o, efc_zanzou.o, efc_romdata.o: draft translation, see work/tools/dec2cpp.py.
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

// 8015CFBC beam00__FP7task_st
void beam00(task_st* t) {
    s16* v2 = nullptr;
    s32 i = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 result = 0;

  v2 = P(t->at<u32>(40));
  if ( !g_pauseCount )
  {
    for ( i = 0; i < mem<s16>(v2); ++i )
      call_fn<void>(mem<u32>(gc<u8>(0x803725E8) + 4 * (mem<s16>(v2 + (26)))), t, i);
    set_beam_pos(P(t));
  }
  beam00_disp(P(t));
  v4 = 0;
  v5 = mem<s16>(v2);
  if ( v5 <= 0 )
    return kill_task(P(t));
  while ( 1 )
  {
    result = t->at<u32>(36);
    if ( mem<s16>(result + v4) != -1 )
      break;
    v4 += 416;
    if ( !--v5 )
      return kill_task(P(t));
  }
  return;
}

// 8015D094 beam00_disp__FP7task_st
void beam00_disp(task_st* t) {
    alignas(8) u8 frame_[376] = {};  // original stack layout
    f32& v23 = *reinterpret_cast<f32*>(frame_ + 16);
    f32& v24 = *reinterpret_cast<f32*>(frame_ + 20);
    f32& v25 = *reinterpret_cast<f32*>(frame_ + 24);
    f32& v26 = *reinterpret_cast<f32*>(frame_ + 28);
    f32& v27 = *reinterpret_cast<f32*>(frame_ + 32);
    f32& v28 = *reinterpret_cast<f32*>(frame_ + 36);
    VECTOR3D (&v29)[28] = *reinterpret_cast<VECTOR3D (*)[28]>(frame_ + 40);
    s32 v1 = 0;
    s32 v3 = 0;
    s16* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    f32* v9 = nullptr;
    f32* v10 = nullptr;
    f64 v11 = 0;
    f64 v12 = 0;
    s32 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    f64 v16 = 0;
    f64 v17 = 0;
    u8* v18 = nullptr;
    s32 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;
    u32 a1 = reinterpret_cast<u32>(t);

  v1 = 0;
  v3 = 0;
  v4 = P(mem<u32>(a1 + 40));
  v5 = mem<s16>(v4);
  if ( v5 > 0 )
  {
    do
    {
      a1 = P(t->at<u32>(36));
      if ( mem<u16>((a1 + (v1 + 2))) )
        ++v3;
      v1 += 416;
      --v5;
    }
    while ( v5 );
  }
  if ( v3 )
  {
    v6 = 0;
    v7 = t->at<u32>(32);
    v8 = 0;
    while ( v6 < mem<s16>(v4) )
    {
      v9 = P((f32*)(t->at<u32>(36) + v8));
      if ( mem<u16>(reinterpret_cast<u8*>(v9) + 2) )
      {
        unit_matrix(P(&t->at<u8>(44)));
        rot_z_matrix(mem<u16>(reinterpret_cast<u8*>(v9) + 4) + 0x2000, P(&t->at<u8>(44)));
        rot_y_matrix(mem<u16>(reinterpret_cast<u8*>(v9) + 6), P(&t->at<u8>(44)));
        set_vector3d(P(v29), mem<f32>(reinterpret_cast<u8*>(v4) + 44), 0.0f, 0.0f);
        rot_trans_vect(P(v29), P((u8*)&v26), P(&t->at<u8>(44)));
        unit_matrix(P(&t->at<u8>(44)));
        rot_z_matrix(mem<u16>(reinterpret_cast<u8*>(v9) + 4) - 0x2000, P(&t->at<u8>(44)));
        rot_y_matrix(mem<u16>(reinterpret_cast<u8*>(v9) + 6), P(&t->at<u8>(44)));
        set_vector3d(P(v29), mem<f32>(reinterpret_cast<u8*>(v4) + 44), 0.0f, 0.0f);
        rot_trans_vect(P(v29), P((u8*)&v23), P(&t->at<u8>(44)));
        v10 = P(v9);
        v11 = 0.0f;
        v12 = 1.0f;
        v13 = 19;
        do
        {
          v14 = mem<f32>(v10 + (10));
          mem<f32>(v7) = ppc_fnmsubs(v26, mem<f32>(v10 + (10)), mem<f32>(v10 + (11)));
          mem<f32>(v7 + 4) = ppc_fnmsubs(v27, (f32)v14, mem<f32>(v10 + (12)));
          mem<f32>(v7 + 8) = ppc_fnmsubs(v28, (f32)v14, mem<f32>(v10 + (13)));
          mem<f32>(v7 + 24) = ppc_fmadds(v26, (f32)v14, mem<f32>(v10 + (11)));
          mem<f32>(v7 + 28) = ppc_fmadds(v27, (f32)v14, mem<f32>(v10 + (12)));
          mem<f32>(v7 + 32) = ppc_fmadds(v28, (f32)v14, mem<f32>(v10 + (13)));
          v15 = mem<f32>(v10 + (5));
          mem<f32>(v7 + 48) = ppc_fnmsubs(v26, mem<f32>(v10 + (5)), mem<f32>(v10 + (6)));
          mem<f32>(v7 + 52) = ppc_fnmsubs(v27, (f32)v15, mem<f32>(v10 + (7)));
          mem<f32>(v7 + 56) = ppc_fnmsubs(v28, (f32)v15, mem<f32>(v10 + (8)));
          mem<f32>(v7 + 72) = ppc_fmadds(v26, (f32)v15, mem<f32>(v10 + (6)));
          mem<f32>(v7 + 76) = ppc_fmadds(v27, (f32)v15, mem<f32>(v10 + (7)));
          mem<f32>(v7 + 80) = ppc_fmadds(v28, (f32)v15, mem<f32>(v10 + (8)));
          mem<f32>(v7 + 16) = v11;
          mem<f32>(v7 + 20) = v12;
          mem<f32>(v7 + 40) = v11;
          mem<f32>(v7 + 44) = v11;
          mem<f32>(v7 + 64) = v12;
          mem<f32>(v7 + 68) = v12;
          mem<f32>(v7 + 88) = v12;
          mem<f32>(v7 + 92) = v11;
          mem<u32>(v7 + 12) = P(mem<u32>(reinterpret_cast<u8*>(v4) + 64));
          mem<u32>(v7 + 36) = P(mem<u32>(reinterpret_cast<u8*>(v4) + 64));
          mem<u32>(v7 + 60) = P(mem<u32>(reinterpret_cast<u8*>(v4) + 64));
          mem<u32>(v7 + 84) = P(mem<u32>(reinterpret_cast<u8*>(v4) + 64));
          v16 = mem<f32>(v10 + (10));
          mem<f32>(v7 + 96) = ppc_fnmsubs(v23, mem<f32>(v10 + (10)), mem<f32>(v10 + (11)));
          mem<f32>(v7 + 100) = ppc_fnmsubs(v24, (f32)v16, mem<f32>(v10 + (12)));
          mem<f32>(v7 + 104) = ppc_fnmsubs(v25, (f32)v16, mem<f32>(v10 + (13)));
          mem<f32>(v7 + 120) = ppc_fmadds(v23, (f32)v16, mem<f32>(v10 + (11)));
          mem<f32>(v7 + 124) = ppc_fmadds(v24, (f32)v16, mem<f32>(v10 + (12)));
          mem<f32>(v7 + 128) = ppc_fmadds(v25, (f32)v16, mem<f32>(v10 + (13)));
          v17 = mem<f32>(v10 + (5));
          mem<f32>(v7 + 144) = ppc_fnmsubs(v23, mem<f32>(v10 + (5)), mem<f32>(v10 + (6)));
          mem<f32>(v7 + 148) = ppc_fnmsubs(v24, (f32)v17, mem<f32>(v10 + (7)));
          mem<f32>(v7 + 152) = ppc_fnmsubs(v25, (f32)v17, mem<f32>(v10 + (8)));
          mem<f32>(v7 + 168) = ppc_fmadds(v23, (f32)v17, mem<f32>(v10 + (6)));
          mem<f32>(v7 + 172) = ppc_fmadds(v24, (f32)v17, mem<f32>(v10 + (7)));
          mem<f32>(v7 + 176) = ppc_fmadds(v25, (f32)v17, mem<f32>(v10 + (8)));
          v10 += 5;
          mem<f32>(v7 + 112) = v11;
          mem<f32>(v7 + 116) = v12;
          mem<f32>(v7 + 136) = v11;
          mem<f32>(v7 + 140) = v11;
          mem<f32>(v7 + 160) = v12;
          mem<f32>(v7 + 164) = v12;
          mem<f32>(v7 + 184) = v12;
          mem<f32>(v7 + 188) = v11;
          mem<u32>(v7 + 108) = P(mem<u32>(reinterpret_cast<u8*>(v4) + 64));
          mem<u32>(v7 + 132) = P(mem<u32>(reinterpret_cast<u8*>(v4) + 64));
          mem<u32>(v7 + 156) = P(mem<u32>(reinterpret_cast<u8*>(v4) + 64));
          mem<u32>(v7 + 180) = P(mem<u32>(reinterpret_cast<u8*>(v4) + 64));
          v7 += 192;
          --v13;
        }
        while ( v13 );
      }
      v8 += 416;
      ++v6;
    }
    v18 = P(t->at<u32>(32));
    unit_matrix(P(&t->at<u8>(44)));
    disp_free_poly(P(v18), 38 * v3, P(&t->at<u8>(44)), mem<u64>(reinterpret_cast<u8*>(v4) + 56), 3, 7, 20);
    v19 = 0;
    v20 = 0;
    while ( v19 < mem<s16>(v4) )
    {
      v21 = t->at<u32>(36) + v20;
      if ( mem<u16>(v21 + 2) == 1 )
        disp_sprite3d2( mem<f32>(v21 + 24), mem<f32>(v21 + 28), mem<f32>(v21 + 32), 0, 0, mem<s16>(v4 + (27)), 1, 0.2f, 0.2f, P(mem<u32>(reinterpret_cast<u8*>(v4) + 64)));
      v20 += 416;
      ++v19;
    }
  }
  return;
}

// 8015D498 set_beam_pos__FP7task_st
void set_beam_pos(task_st* t) {
    alignas(8) u8 frame_[304] = {};  // original stack layout
    f32& v66 = *reinterpret_cast<f32*>(frame_ + 8);
    f32& v67 = *reinterpret_cast<f32*>(frame_ + 12);
    f32& v68 = *reinterpret_cast<f32*>(frame_ + 16);
    VECTOR3D (&v69)[20] = *reinterpret_cast<VECTOR3D (*)[20]>(frame_ + 20);
    f32* v16 = nullptr;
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
    s32 result = 0;
    s16 v31 = 0;
    s32 v32 = 0;
    s32 v33 = 0;
    u16* v34 = nullptr;
    f64 v35 = 0;
    f64 v36 = 0;
    f64 v37 = 0;
    f64 v38 = 0;
    f64 v39 = 0;
    f64 v40 = 0;
    f64 v41 = 0;
    f64 v42 = 0;
    s32 v43 = 0;
    f64 v44 = 0;
    f64 v45 = 0;
    f64 v46 = 0;
    f64 v47 = 0;
    f64 v48 = 0;
    f64 v49 = 0;
    f64 v50 = 0;

  v16 = P(t->at<u32>(40));
  v18 = mem<f32>(v16 + (1));
  v19 = mem<f32>(v16 + (4));
  v20 = mem<f32>(v16 + (2));
  v21 = mem<f32>(v16 + (5));
  v22 = mem<f32>(v16 + (3));
  v23 = (f32)ppc_fmadds(mem<f32>(v16 + (7)), (f32)(mem<f32>(v16 + (4)) - mem<f32>(v16 + (1))), mem<f32>(v16 + (1)));
  v24 = mem<f32>(v16 + (6));
  v25 = (f32)ppc_fmadds(mem<f32>(v16 + (8)), (f32)(mem<f32>(v16 + (4)) - mem<f32>(v16 + (1))), mem<f32>(v16 + (1)));
  v26 = (f32)ppc_fmadds(mem<f32>(v16 + (7)), (f32)(mem<f32>(v16 + (5)) - mem<f32>(v16 + (2))), mem<f32>(v16 + (2)));
  v27 = (f32)ppc_fmadds(mem<f32>(v16 + (8)), (f32)(mem<f32>(v16 + (5)) - mem<f32>(v16 + (2))), mem<f32>(v16 + (2)));
  v28 = (f32)ppc_fmadds(mem<f32>(v16 + (7)), (f32)(mem<f32>(v16 + (6)) - mem<f32>(v16 + (3))), mem<f32>(v16 + (3)));
  v29 = (f32)ppc_fmadds(mem<f32>(v16 + (8)), (f32)(mem<f32>(v16 + (6)) - mem<f32>(v16 + (3))), mem<f32>(v16 + (3)));
  result = get_atan2((f32)(mem<f32>(v16 + (4)) - mem<f32>(v16 + (1))), (f32)(mem<f32>(v16 + (6)) - mem<f32>(v16 + (3))));
  v31 = result;
  v32 = 0;
  v33 = 0;
  while ( v32 < mem<s16>(v16) )
  {
    v34 = P((u16*)(t->at<u32>(36) + v33));
    if ( mem<u16>(v34 + (1)) )
    {
      mem<u16>(v34 + (3)) = P(v31);
      unit_matrix(P(&t->at<u8>(44)));
      rot_z_matrix(mem<u16>(v34 + (2)), P(&t->at<u8>(44)));
      rot_y_matrix(mem<u16>(v34 + (3)), P(&t->at<u8>(44)));
      set_vector3d(P(v69), mem<f32>(v16 + (9)), 0.0f, 0.0f);
      rot_trans_vect(P(v69), P((u8*)&v66), P(&t->at<u8>(44)));
      v35 = (f32)((f32)v23 + v66);
      v36 = (f32)((f32)v26 + v67);
      v37 = (f32)((f32)v28 + v68);
      set_vector3d(P(v69), mem<f32>(v16 + (10)), 0.0f, 0.0f);
      rot_trans_vect(P(v69), P((u8*)&v66), P(&t->at<u8>(44)));
      result = (s32)v34;
      v38 = (f32)((f32)v25 + v66);
      v39 = (f32)((f32)v27 + v67);
      v40 = 1.0f;
      v41 = (f32)((f32)v29 + v68);
      v42 = 3.0f;
      v43 = 10;
      do
      {
        v44 = (f32)((f32)v40 - mem<f32>(result + 16));
        v45 = (f32)ppc_fmadds((f32)v21, (f32)(mem<f32>(result + 16) * (f32)(mem<f32>(result + 16) * mem<f32>(result + 16))), (f32)ppc_fmadds((f32)v39, (f32)((f32)((f32)v40 - mem<f32>(result + 16)) * (f32)((f32)((f32)v42 * mem<f32>(result + 16)) * mem<f32>(result + 16))), (f32)ppc_fmadds((f32)v36, (f32)((f32)((f32)v40 - mem<f32>(result + 16)) * (f32)((f32)((f32)v42 * mem<f32>(result + 16)) * (f32)((f32)v40 - mem<f32>(result + 16)))), (f32)((f32)v20 * (f32)((f32)v44 * (f32)((f32)v44 * (f32)v44))))));
        v46 = (f32)ppc_fmadds((f32)v24, (f32)(mem<f32>(result + 16) * (f32)(mem<f32>(result + 16) * mem<f32>(result + 16))), (f32)ppc_fmadds((f32)v41, (f32)((f32)((f32)v40 - mem<f32>(result + 16)) * (f32)((f32)((f32)v42 * mem<f32>(result + 16)) * mem<f32>(result + 16))), (f32)ppc_fmadds((f32)v37, (f32)((f32)((f32)v40 - mem<f32>(result + 16)) * (f32)((f32)((f32)v42 * mem<f32>(result + 16)) * (f32)((f32)v40 - mem<f32>(result + 16)))), (f32)((f32)v22 * (f32)((f32)v44 * (f32)((f32)v44 * (f32)v44))))));
        mem<f32>(result + 24) = ppc_fmadds((f32)v19, (f32)(mem<f32>(result + 16) * (f32)(mem<f32>(result + 16) * mem<f32>(result + 16))), (f32)ppc_fmadds((f32)v38, (f32)((f32)((f32)v40 - mem<f32>(result + 16)) * (f32)((f32)((f32)v42 * mem<f32>(result + 16)) * mem<f32>(result + 16))), (f32)ppc_fmadds((f32)v35, (f32)((f32)((f32)v40 - mem<f32>(result + 16)) * (f32)((f32)((f32)v42 * mem<f32>(result + 16)) * (f32)((f32)v40 - mem<f32>(result + 16)))), (f32)((f32)v18 * (f32)((f32)v44 * (f32)((f32)v44 * (f32)v44))))));
        mem<f32>(result + 28) = v45;
        mem<f32>(result + 32) = v46;
        v47 = (f32)((f32)v40 - mem<f32>(result + 36));
        v48 = (f32)(mem<f32>(result + 36) * (f32)(mem<f32>(result + 36) * mem<f32>(result + 36)));
        v49 = (f32)ppc_fmadds((f32)v41, (f32)((f32)((f32)v40 - mem<f32>(result + 36)) * (f32)((f32)((f32)v42 * mem<f32>(result + 36)) * mem<f32>(result + 36))), (f32)ppc_fmadds((f32)v37, (f32)((f32)((f32)v40 - mem<f32>(result + 36)) * (f32)((f32)((f32)v42 * mem<f32>(result + 36)) * (f32)((f32)v40 - mem<f32>(result + 36)))), (f32)((f32)v22 * (f32)((f32)v47 * (f32)((f32)v47 * (f32)v47)))));
        v50 = (f32)ppc_fmadds((f32)v21, (f32)(mem<f32>(result + 36) * (f32)(mem<f32>(result + 36) * mem<f32>(result + 36))), (f32)ppc_fmadds((f32)v39, (f32)((f32)((f32)v40 - mem<f32>(result + 36)) * (f32)((f32)((f32)v42 * mem<f32>(result + 36)) * mem<f32>(result + 36))), (f32)ppc_fmadds((f32)v36, (f32)((f32)((f32)v40 - mem<f32>(result + 36)) * (f32)((f32)((f32)v42 * mem<f32>(result + 36)) * (f32)((f32)v40 - mem<f32>(result + 36)))), (f32)((f32)v20 * (f32)((f32)v47 * (f32)((f32)v47 * (f32)v47))))));
        mem<f32>(result + 44) = ppc_fmadds((f32)v19, (f32)(mem<f32>(result + 36) * (f32)(mem<f32>(result + 36) * mem<f32>(result + 36))), (f32)ppc_fmadds((f32)v38, (f32)((f32)((f32)v40 - mem<f32>(result + 36)) * (f32)((f32)((f32)v42 * mem<f32>(result + 36)) * mem<f32>(result + 36))), (f32)ppc_fmadds((f32)v35, (f32)((f32)((f32)v40 - mem<f32>(result + 36)) * (f32)((f32)((f32)v42 * mem<f32>(result + 36)) * (f32)((f32)v40 - mem<f32>(result + 36)))), (f32)((f32)v18 * (f32)((f32)v47 * (f32)((f32)v47 * (f32)v47))))));
        mem<f32>(result + 48) = v50;
        mem<f32>(result + 52) = ppc_fmadds((f32)v24, (f32)v48, (f32)v49);
        result += 40;
        --v43;
      }
      while ( v43 );
    }
    v33 += 416;
    ++v32;
  }
  return;
}

// 8015D7BC beam00_move03__FP7task_sti
s32 beam00_move03(task_st* t, s32 a2) {
    f32* v4 = nullptr;
    s32 result = 0;
    f32* v6 = nullptr;
    f64 v7 = 0;
    s32 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    bool v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    f32* v14 = nullptr;
    f64 v16 = 0;
    f64 v17 = 0;
    f64 v18 = 0;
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
    f32* v29 = nullptr;
    f64 v31 = 0;
    f64 v32 = 0;
    f64 v33 = 0;
    s32 v34 = 0;
    s32 v35 = 0;
    f64 v36 = 0;
    f64 v37 = 0;
    f64 v38 = 0;
    f64 v39 = 0;
    f64 v40 = 0;
    f64 v41 = 0;
    f64 v42 = 0;
    f64 v43 = 0;
    f32* v44 = nullptr;
    f64 v46 = 0;
    f64 v47 = 0;
    f64 v48 = 0;
    s32 v49 = 0;
    s32 v50 = 0;
    f64 v51 = 0;
    f64 v52 = 0;
    f64 v53 = 0;
    f64 v54 = 0;
    f64 v55 = 0;
    f64 v56 = 0;
    u32 v57 = 0;
    f64 v58 = 0;
    f32* v59 = nullptr;
    f64 v61 = 0;
    f64 v62 = 0;
    f64 v63 = 0;
    s32 v64 = 0;
    s32 v65 = 0;
    f64 v66 = 0;
    f64 v67 = 0;
    f64 v68 = 0;
    f64 v69 = 0;
    f64 v70 = 0;
    f64 v71 = 0;
    f64 v72 = 0;
    f64 v73 = 0;
    f32* v74 = nullptr;
    f64 v76 = 0;
    f64 v77 = 0;
    f64 v78 = 0;
    s32 v79 = 0;
    s32 v80 = 0;
    f64 v81 = 0;
    f64 v82 = 0;
    f64 v83 = 0;
    f64 v84 = 0;
    f64 v85 = 0;
    f64 v87 = 0;
    f64 v88 = 0;
    f64 v89 = 0;
    f64 v90 = 0;
    f64 v91 = 0;
    f64 v92 = 0;
    f64 v93 = 0;
    f64 v94 = 0;
    f64 v95 = 0;
    f64 v96 = 0;
    f64 v97 = 0;
    f64 v98 = 0;
    f64 v99 = 0;
    f64 v100 = 0;
    f64 v101 = 0;
    f64 v102 = 0;
    f64 v103 = 0;
    f64 v104 = 0;
    f64 v105 = 0;
    f64 v106 = 0;
    f64 v107 = 0;
    f64 v108 = 0;
    f64 v109 = 0;
    f64 v110 = 0;
    f64 v111 = 0;
    f64 v112 = 0;
    f64 v113 = 0;
    f64 v114 = 0;
    f64 v115 = 0;
    f32 FP31 = 0;

  v4 = P(t->at<u32>(40));
  result = t->at<u32>(36);
  v6 = P((f32*)(result + 416 * a2));
  if ( 0.0f == mem<f32>(v4 + (9)) )
    v7 = 25.0f;
  else
    v7 = 45.0f;
  v8 = mem<s16>(v6);
  if ( v8 == 2 )
  {
    v26 = 0.3f;
    mem<f32>(v6 + (2)) = mem<f32>(v6 + (2)) + (f32)(1.0f / (f32)v7);
    if ( mem<f32>(v6 + (2)) >= v26 )
      ++mem<u16>(v6);
    v27 = mem<f32>(v4 + (12));
    v28 = mem<f32>(v6 + (2));
    if ( v28 <= v27 )
      v27 = mem<f32>(v6 + (2));
    v29 = P((f32*)(result + 416 * a2));
    v31 = (f32)((f32)v27 / 19.0f);
    v32 = 1.0f;
    v33 = 0.05f;
    v34 = 0;
    v35 = 4;
    do
    {
      v106 = v34 ^ 0x80000000;
      result = (v34 + 3) ^ 0x80000000;
      v101 = (v34 + 1) ^ 0x80000000;
      v36 = (f32)((f32)v33 * (f32)((f64)(s32)(((u32)(s64)(v106)) ^ 0x80000000)));
      v96 = (v34 + 2) ^ 0x80000000;
      v37 = (f32)((f32)v33 * (f32)((f64)(s32)(((u32)(s64)(v101)) ^ 0x80000000)));
      v111 = v34 ^ 0x80000000;
      mem<f32>(v29 + (4)) = ppc_fnmsubs((f32)v31, (f32)((f64)(s32)(((u32)(s64)(v111)) ^ 0x80000000)), (f32)v28);
      mem<f32>(v29 + (5)) = (f32)v32 - (f32)((f32)v36 * (f32)((f32)v36 * (f32)v36));
      v39 = (f32)((f32)v33 * (f32)((f64)(s32)(((u32)result) ^ 0x80000000)));
      mem<f32>(v29 + (9)) = ppc_fnmsubs((f32)v31, (f32)((f64)(s32)(((u32)(s64)(v101)) ^ 0x80000000)), (f32)v28);
      v89 = (v34 + 4) ^ 0x80000000;
      mem<f32>(v29 + (10)) = (f32)v32 - (f32)((f32)v37 * (f32)((f32)v37 * (f32)v37));
      v38 = (f32)((f32)v33 * (f32)((f64)(s32)(((u32)(s64)(v96)) ^ 0x80000000)));
      mem<f32>(v29 + (14)) = ppc_fnmsubs((f32)v31, (f32)((f64)(s32)(((u32)(s64)(v96)) ^ 0x80000000)), (f32)v28);
      v40 = (f32)((f32)v33 * (f32)((f64)(s32)(((u32)(s64)(v89)) ^ 0x80000000)));
      v34 += 5;
      mem<f32>(v29 + (15)) = (f32)v32 - (f32)((f32)v38 * (f32)((f32)v38 * (f32)v38));
      mem<f32>(v29 + (19)) = ppc_fnmsubs((f32)v31, (f32)((f64)(s32)(((u32)result) ^ 0x80000000)), (f32)v28);
      mem<f32>(v29 + (20)) = (f32)v32 - (f32)((f32)v39 * (f32)((f32)v39 * (f32)v39));
      mem<f32>(v29 + (24)) = ppc_fnmsubs((f32)v31, (f32)((f64)(s32)(((u32)(s64)(v89)) ^ 0x80000000)), (f32)v28);
      v29 += 25;
      mem<f32>(v29) = (f32)v32 - (f32)((f32)v40 * (f32)((f32)v40 * (f32)v40));
      --v35;
    }
    while ( v35 );
  }
  else if ( v8 >= 2 )
  {
    if ( v8 == 4 )
    {
      v71 = 1.0f;
      v72 = 0.0f;
      mem<f32>(v6 + (2)) = mem<f32>(v6 + (2)) - (f32)(1.0f / (f32)v7);
      v73 = mem<f32>(v6 + (2));
      if ( v73 > v72 )
      {
        if ( v71 <= v73 )
          v73 = v71;
        v74 = P((f32*)(result + 416 * a2));
        v76 = (f32)((f32)v73 / 19.0f);
        v77 = 1.0f;
        v78 = 0.05f;
        v79 = 0;
        v80 = 4;
        do
        {
          v109 = v79 ^ 0x80000000;
          result = (v79 + 3) ^ 0x80000000;
          v104 = (v79 + 1) ^ 0x80000000;
          v81 = (f32)((f32)v78 * (f32)((f64)(s32)(((u32)(s64)(v109)) ^ 0x80000000)));
          v99 = (v79 + 2) ^ 0x80000000;
          v82 = (f32)((f32)v78 * (f32)((f64)(s32)(((u32)(s64)(v104)) ^ 0x80000000)));
          v115 = v79 ^ 0x80000000;
          mem<f32>(v74 + (4)) = ppc_fnmsubs((f32)v76, (f32)((f64)(s32)(((u32)(s64)(v115)) ^ 0x80000000)), (f32)v77);
          mem<f32>(v74 + (5)) = (f32)v77 - (f32)((f32)v81 * (f32)((f32)v81 * (f32)v81));
          v84 = (f32)((f32)v78 * (f32)((f64)(s32)(((u32)result) ^ 0x80000000)));
          mem<f32>(v74 + (9)) = ppc_fnmsubs((f32)v76, (f32)((f64)(s32)(((u32)(s64)(v104)) ^ 0x80000000)), (f32)v77);
          v92 = (v79 + 4) ^ 0x80000000;
          mem<f32>(v74 + (10)) = (f32)v77 - (f32)((f32)v82 * (f32)((f32)v82 * (f32)v82));
          v83 = (f32)((f32)v78 * (f32)((f64)(s32)(((u32)(s64)(v99)) ^ 0x80000000)));
          mem<f32>(v74 + (14)) = ppc_fnmsubs((f32)v76, (f32)((f64)(s32)(((u32)(s64)(v99)) ^ 0x80000000)), (f32)v77);
          v85 = (f32)((f32)v78 * (f32)((f64)(s32)(((u32)(s64)(v92)) ^ 0x80000000)));
          v79 += 5;
          mem<f32>(v74 + (15)) = (f32)v77 - (f32)((f32)v83 * (f32)((f32)v83 * (f32)v83));
          mem<f32>(v74 + (19)) = ppc_fnmsubs((f32)v76, (f32)((f64)(s32)(((u32)result) ^ 0x80000000)), (f32)v77);
          mem<f32>(v74 + (20)) = (f32)v77 - (f32)((f32)v84 * (f32)((f32)v84 * (f32)v84));
          mem<f32>(v74 + (24)) = ppc_fnmsubs((f32)v76, (f32)((f64)(s32)(((u32)(s64)(v92)) ^ 0x80000000)), (f32)v77);
          v74 += 25;
          mem<f32>(v74) = (f32)v77 - (f32)((f32)v85 * (f32)((f32)v85 * (f32)v85));
          --v80;
        }
        while ( v80 );
      }
      else
      {
        result = 0;
        mem<u16>(reinterpret_cast<u8*>(v6) + 2) = 0;
        mem<u16>(v6) = -1;
      }
    }
    else if ( v8 < 4 )
    {
      v41 = 1.0f;
      mem<f32>(v6 + (2)) = mem<f32>(v6 + (2)) + (f32)(1.0f / (f32)v7);
      v42 = mem<f32>(v6 + (2));
      if ( v42 < v41 )
      {
        v58 = mem<f32>(v4 + (12));
        if ( v42 <= v58 )
          v58 = mem<f32>(v6 + (2));
        v59 = P((f32*)(result + 416 * a2));
        v61 = (f32)((f32)v58 / 19.0f);
        v62 = 1.0f;
        v63 = 0.05f;
        v64 = 0;
        v65 = 4;
        do
        {
          v108 = v64 ^ 0x80000000;
          result = (v64 + 3) ^ 0x80000000;
          v103 = (v64 + 1) ^ 0x80000000;
          v66 = (f32)((f32)v63 * (f32)((f64)(s32)(((u32)(s64)(v108)) ^ 0x80000000)));
          v98 = (v64 + 2) ^ 0x80000000;
          v67 = (f32)((f32)v63 * (f32)((f64)(s32)(((u32)(s64)(v103)) ^ 0x80000000)));
          v114 = v64 ^ 0x80000000;
          mem<f32>(v59 + (4)) = ppc_fnmsubs((f32)v61, (f32)((f64)(s32)(((u32)(s64)(v114)) ^ 0x80000000)), (f32)v42);
          mem<f32>(v59 + (5)) = (f32)v62 - (f32)((f32)v66 * (f32)((f32)v66 * (f32)v66));
          v69 = (f32)((f32)v63 * (f32)((f64)(s32)(((u32)result) ^ 0x80000000)));
          mem<f32>(v59 + (9)) = ppc_fnmsubs((f32)v61, (f32)((f64)(s32)(((u32)(s64)(v103)) ^ 0x80000000)), (f32)v42);
          v91 = (v64 + 4) ^ 0x80000000;
          mem<f32>(v59 + (10)) = (f32)v62 - (f32)((f32)v67 * (f32)((f32)v67 * (f32)v67));
          v68 = (f32)((f32)v63 * (f32)((f64)(s32)(((u32)(s64)(v98)) ^ 0x80000000)));
          mem<f32>(v59 + (14)) = ppc_fnmsubs((f32)v61, (f32)((f64)(s32)(((u32)(s64)(v98)) ^ 0x80000000)), (f32)v42);
          v70 = (f32)((f32)v63 * (f32)((f64)(s32)(((u32)(s64)(v91)) ^ 0x80000000)));
          v64 += 5;
          mem<f32>(v59 + (15)) = (f32)v62 - (f32)((f32)v68 * (f32)((f32)v68 * (f32)v68));
          mem<f32>(v59 + (19)) = ppc_fnmsubs((f32)v61, (f32)((f64)(s32)(((u32)result) ^ 0x80000000)), (f32)v42);
          mem<f32>(v59 + (20)) = (f32)v62 - (f32)((f32)v69 * (f32)((f32)v69 * (f32)v69));
          mem<f32>(v59 + (24)) = ppc_fnmsubs((f32)v61, (f32)((f64)(s32)(((u32)(s64)(v91)) ^ 0x80000000)), (f32)v42);
          v59 += 25;
          mem<f32>(v59) = (f32)v62 - (f32)((f32)v70 * (f32)((f32)v70 * (f32)v70));
          --v65;
        }
        while ( v65 );
      }
      else
      {
        mem<u16>(reinterpret_cast<u8*>(v6) + 2) = 2;
        mem<f32>(v6 + (2)) = mem<f32>(v4 + (12)) - (f32)(mem<f32>(v6 + (2)) - (f32)v41);
        v43 = mem<f32>(v6 + (2));
        if ( v41 <= v43 )
          v43 = v41;
        v44 = P((f32*)(result + 416 * a2));
        v46 = (f32)((f32)v43 / 19.0f);
        v47 = 1.0f;
        v48 = 0.05f;
        v49 = 0;
        v50 = 4;
        do
        {
          v107 = v49 ^ 0x80000000;
          v102 = (v49 + 1) ^ 0x80000000;
          v51 = (f32)((f32)v48 * (f32)((f64)(s32)(((u32)(s64)(v107)) ^ 0x80000000)));
          v97 = (v49 + 2) ^ 0x80000000;
          v52 = (f32)((f32)v48 * (f32)((f64)(s32)(((u32)(s64)(v102)) ^ 0x80000000)));
          v112 = v49 ^ 0x80000000;
          v94 = (v49 + 3) ^ 0x80000000;
          mem<f32>(v44 + (4)) = ppc_fnmsubs((f32)v46, (f32)((f64)(s32)(((u32)(s64)(v112)) ^ 0x80000000)), (f32)v47);
          mem<f32>(v44 + (5)) = (f32)v47 - (f32)((f32)v51 * (f32)((f32)v51 * (f32)v51));
          v54 = (f32)((f32)v48 * (f32)((f64)(s32)(((u32)(s64)(v94)) ^ 0x80000000)));
          mem<f32>(v44 + (9)) = ppc_fnmsubs((f32)v46, (f32)((f64)(s32)(((u32)(s64)(v102)) ^ 0x80000000)), (f32)v47);
          v90 = (v49 + 4) ^ 0x80000000;
          mem<f32>(v44 + (10)) = (f32)v47 - (f32)((f32)v52 * (f32)((f32)v52 * (f32)v52));
          v53 = (f32)((f32)v48 * (f32)((f64)(s32)(((u32)(s64)(v97)) ^ 0x80000000)));
          mem<f32>(v44 + (14)) = ppc_fnmsubs((f32)v46, (f32)((f64)(s32)(((u32)(s64)(v97)) ^ 0x80000000)), (f32)v47);
          v55 = (f32)((f32)v48 * (f32)((f64)(s32)(((u32)(s64)(v90)) ^ 0x80000000)));
          v49 += 5;
          mem<f32>(v44 + (15)) = (f32)v47 - (f32)((f32)v53 * (f32)((f32)v53 * (f32)v53));
          mem<f32>(v44 + (19)) = ppc_fnmsubs((f32)v46, (f32)((f64)(s32)(((u32)(s64)(v94)) ^ 0x80000000)), (f32)v47);
          mem<f32>(v44 + (20)) = (f32)v47 - (f32)((f32)v54 * (f32)((f32)v54 * (f32)v54));
          mem<f32>(v44 + (24)) = ppc_fnmsubs((f32)v46, (f32)((f64)(s32)(((u32)(s64)(v90)) ^ 0x80000000)), (f32)v47);
          v44 += 25;
          mem<f32>(v44) = (f32)v47 - (f32)((f32)v55 * (f32)((f32)v55 * (f32)v55));
          --v50;
        }
        while ( v50 );
        v56 = mem<f32>(v4 + (11));
        if ( v56 > 150.0f )
        {
          if ( v56 > 300.0f )
          {
            if ( v56 <= 400.0f )
              FP31 = 2.0f;
          }
          else
          {
            FP31 = 1.5f;
          }
        }
        else
        {
          FP31 = 1.0f;
        }
        v57 = game_rand();
        if ( (v57 & 1 ^ (v57 >> 31)) != v57 >> 31 )
        {
          v113 = (game_rand() % 500) ^ 0x80000000;
          make_eparts( 1848, (f32)(mem<f32>(v4 + (4)) / (f32)FP31), (f32)((f32)(mem<f32>(v4 + (5)) / (f32)FP31) + (f32)((f64)(s32)(((u32)(s64)(v113)) ^ 0x80000000))), (f32)(mem<f32>(v4 + (6)) / (f32)FP31), FP31, nullptr, nullptr, nullptr, P(t));
        }
        result = mem<s16>(v6);
        mem<u16>(v6) = result + 1;
      }
    }
  }
  else if ( mem<u16>(v6) )
  {
    if ( v8 >= 0 )
    {
      v9 = 1.0f;
      v10 = 0.0f;
      v11 = 0.0f == mem<f32>(v6 + (2));
      mem<f32>(v6 + (2)) = mem<f32>(v6 + (2)) - 1.0f;
      if ( v11 )
      {
        mem<u16>(reinterpret_cast<u8*>(v6) + 2) = 1;
        mem<f32>(v6 + (2)) = v10;
        mem<f32>(v6 + (2)) = mem<f32>(v6 + (2)) + (f32)((f32)v9 / (f32)v7);
        v12 = mem<f32>(v4 + (12));
        v13 = mem<f32>(v6 + (2));
        if ( v13 <= v12 )
          v12 = mem<f32>(v6 + (2));
        v14 = P((f32*)(result + 416 * a2));
        v16 = (f32)((f32)v12 / 19.0f);
        v17 = 1.0f;
        v18 = 0.05f;
        v19 = 0;
        v20 = 4;
        do
        {
          v93 = v19 ^ 0x80000000;
          v95 = (v19 + 1) ^ 0x80000000;
          v21 = (f32)((f32)v18 * (f32)((f64)(s32)(((u32)(s64)(v93)) ^ 0x80000000)));
          v100 = (v19 + 2) ^ 0x80000000;
          v22 = (f32)((f32)v18 * (f32)((f64)(s32)(((u32)(s64)(v95)) ^ 0x80000000)));
          v88 = v19 ^ 0x80000000;
          v105 = (v19 + 3) ^ 0x80000000;
          mem<f32>(v14 + (4)) = ppc_fnmsubs((f32)v16, (f32)((f64)(s32)(((u32)(s64)(v88)) ^ 0x80000000)), (f32)v13);
          mem<f32>(v14 + (5)) = (f32)v17 - (f32)((f32)v21 * (f32)((f32)v21 * (f32)v21));
          v24 = (f32)((f32)v18 * (f32)((f64)(s32)(((u32)(s64)(v105)) ^ 0x80000000)));
          mem<f32>(v14 + (9)) = ppc_fnmsubs((f32)v16, (f32)((f64)(s32)(((u32)(s64)(v95)) ^ 0x80000000)), (f32)v13);
          v110 = (v19 + 4) ^ 0x80000000;
          mem<f32>(v14 + (10)) = (f32)v17 - (f32)((f32)v22 * (f32)((f32)v22 * (f32)v22));
          v23 = (f32)((f32)v18 * (f32)((f64)(s32)(((u32)(s64)(v100)) ^ 0x80000000)));
          mem<f32>(v14 + (14)) = ppc_fnmsubs((f32)v16, (f32)((f64)(s32)(((u32)(s64)(v100)) ^ 0x80000000)), (f32)v13);
          v25 = (f32)((f32)v18 * (f32)((f64)(s32)(((u32)(s64)(v110)) ^ 0x80000000)));
          v19 += 5;
          mem<f32>(v14 + (15)) = (f32)v17 - (f32)((f32)v23 * (f32)((f32)v23 * (f32)v23));
          mem<f32>(v14 + (19)) = ppc_fnmsubs((f32)v16, (f32)((f64)(s32)(((u32)(s64)(v105)) ^ 0x80000000)), (f32)v13);
          mem<f32>(v14 + (20)) = (f32)v17 - (f32)((f32)v24 * (f32)((f32)v24 * (f32)v24));
          mem<f32>(v14 + (24)) = ppc_fnmsubs((f32)v16, (f32)((f64)(s32)(((u32)(s64)(v110)) ^ 0x80000000)), (f32)v13);
          v14 += 25;
          mem<f32>(v14) = (f32)v17 - (f32)((f32)v25 * (f32)((f32)v25 * (f32)v25));
          --v20;
        }
        while ( v20 );
        result = mem<s16>(v6);
        mem<u16>(v6) = result + 1;
      }
    }
  }
  else
  {
    v87 = (game_rand() % 30) ^ 0x80000000;
    mem<f32>(v6 + (2)) = (f64)(s32)(((u32)(s64)(v87)) ^ 0x80000000);
    result = mem<s16>(v6);
    mem<u16>(v6) = result + 1;
  }
  return result;
}

// 8015E288 beam00_move02__FP7task_sti
s32 beam00_move02(task_st* t, s32 a2) {
    s32 v2 = 0;
    f32* v3 = nullptr;
    s32 v4 = 0;
    f64 v5 = 0;
    bool v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f32* v10 = nullptr;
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
    f64 v22 = 0;
    f64 v23 = 0;
    f64 v24 = 0;
    f32* v25 = nullptr;
    f64 v27 = 0;
    f64 v28 = 0;
    f64 v29 = 0;
    s32 v30 = 0;
    s32 v31 = 0;
    f64 v32 = 0;
    f64 v33 = 0;
    f64 v34 = 0;
    f64 v35 = 0;
    f64 v36 = 0;
    f64 v37 = 0;
    f64 v38 = 0;
    f64 v39 = 0;
    f32* v40 = nullptr;
    f64 v42 = 0;
    f64 v43 = 0;
    f64 v44 = 0;
    s32 v45 = 0;
    s32 v46 = 0;
    f64 v47 = 0;
    f64 v48 = 0;
    f64 v49 = 0;
    f64 v50 = 0;
    f64 v51 = 0;
    f64 v52 = 0;
    f32* v53 = nullptr;
    f64 v55 = 0;
    f64 v56 = 0;
    f64 v57 = 0;
    s32 v58 = 0;
    s32 v59 = 0;
    f64 v60 = 0;
    f64 v61 = 0;
    f64 v62 = 0;
    f64 v63 = 0;
    f64 v64 = 0;
    f64 v65 = 0;
    f64 v66 = 0;
    f32* v67 = nullptr;
    f64 v69 = 0;
    f64 v70 = 0;
    f64 v71 = 0;
    s32 v72 = 0;
    s32 v73 = 0;
    f64 v74 = 0;
    f64 v75 = 0;
    f64 v76 = 0;
    f64 v77 = 0;
    f64 v78 = 0;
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
    f64 v96 = 0;
    f64 v97 = 0;
    f64 v98 = 0;
    f64 v99 = 0;
    f64 v100 = 0;
    f64 v101 = 0;
    f64 v102 = 0;
    f64 v103 = 0;
    f64 v104 = 0;
    f64 v105 = 0;
    f64 v106 = 0;
    f64 v107 = 0;
    u32 a1 = reinterpret_cast<u32>(t);

  v2 = mem<u32>(a1 + 40);
  v3 = P((f32*)(mem<u32>(a1 + 36) + 416 * a2));
  v4 = mem<s16>(v3);
  if ( v4 == 2 )
  {
    v22 = 0.3f;
    mem<f32>(v3 + (2)) = mem<f32>(v3 + (2)) + 0.025f;
    if ( mem<f32>(v3 + (2)) >= v22 )
      ++mem<u16>(v3);
    v23 = mem<f32>(v2 + 48);
    v24 = mem<f32>(v3 + (2));
    if ( v24 <= v23 )
      v23 = mem<f32>(v3 + (2));
    v25 = P(v3);
    v27 = (f32)((f32)v23 / 19.0f);
    v28 = 1.0f;
    v29 = 0.05f;
    v30 = 0;
    v31 = 4;
    do
    {
      v99 = v30 ^ 0x80000000;
      a1 = P((u32)((v30 + 3) ^ 0x80000000));
      v94 = (v30 + 1) ^ 0x80000000;
      v32 = (f32)((f32)v29 * (f32)((f64)(s32)(((u32)(s64)(v99)) ^ 0x80000000)));
      v89 = (v30 + 2) ^ 0x80000000;
      v33 = (f32)((f32)v29 * (f32)((f64)(s32)(((u32)(s64)(v94)) ^ 0x80000000)));
      v104 = v30 ^ 0x80000000;
      mem<f32>(v25 + (4)) = ppc_fnmsubs((f32)v27, (f32)((f64)(s32)(((u32)(s64)(v104)) ^ 0x80000000)), (f32)v24);
      mem<f32>(v25 + (5)) = (f32)v28 - (f32)((f32)v32 * (f32)((f32)v32 * (f32)v32));
      v35 = (f32)((f32)v29 * (f32)((f64)(s32)(((u32)a1) ^ 0x80000000)));
      mem<f32>(v25 + (9)) = ppc_fnmsubs((f32)v27, (f32)((f64)(s32)(((u32)(s64)(v94)) ^ 0x80000000)), (f32)v24);
      v82 = (v30 + 4) ^ 0x80000000;
      mem<f32>(v25 + (10)) = (f32)v28 - (f32)((f32)v33 * (f32)((f32)v33 * (f32)v33));
      v34 = (f32)((f32)v29 * (f32)((f64)(s32)(((u32)(s64)(v89)) ^ 0x80000000)));
      mem<f32>(v25 + (14)) = ppc_fnmsubs((f32)v27, (f32)((f64)(s32)(((u32)(s64)(v89)) ^ 0x80000000)), (f32)v24);
      v36 = (f32)((f32)v29 * (f32)((f64)(s32)(((u32)(s64)(v82)) ^ 0x80000000)));
      v30 += 5;
      mem<f32>(v25 + (15)) = (f32)v28 - (f32)((f32)v34 * (f32)((f32)v34 * (f32)v34));
      mem<f32>(v25 + (19)) = ppc_fnmsubs((f32)v27, (f32)((f64)(s32)(((u32)a1) ^ 0x80000000)), (f32)v24);
      mem<f32>(v25 + (20)) = (f32)v28 - (f32)((f32)v35 * (f32)((f32)v35 * (f32)v35));
      mem<f32>(v25 + (24)) = ppc_fnmsubs((f32)v27, (f32)((f64)(s32)(((u32)(s64)(v82)) ^ 0x80000000)), (f32)v24);
      v25 += 25;
      mem<f32>(v25) = (f32)v28 - (f32)((f32)v36 * (f32)((f32)v36 * (f32)v36));
      --v31;
    }
    while ( v31 );
  }
  else if ( v4 >= 2 )
  {
    if ( v4 == 4 )
    {
      v65 = 0.0f;
      mem<f32>(v3 + (2)) = mem<f32>(v3 + (2)) - 0.025f;
      v66 = mem<f32>(v3 + (2));
      if ( v66 > v65 )
      {
        if ( 1.0f <= v66 )
          v66 = 1.0f;
        v67 = P(v3);
        v69 = (f32)((f32)v66 / 19.0f);
        v70 = 1.0f;
        v71 = 0.05f;
        v72 = 0;
        v73 = 4;
        do
        {
          v102 = v72 ^ 0x80000000;
          a1 = P((u32)((v72 + 3) ^ 0x80000000));
          v97 = (v72 + 1) ^ 0x80000000;
          v74 = (f32)((f32)v71 * (f32)((f64)(s32)(((u32)(s64)(v102)) ^ 0x80000000)));
          v92 = (v72 + 2) ^ 0x80000000;
          v75 = (f32)((f32)v71 * (f32)((f64)(s32)(((u32)(s64)(v97)) ^ 0x80000000)));
          v107 = v72 ^ 0x80000000;
          mem<f32>(v67 + (4)) = ppc_fnmsubs((f32)v69, (f32)((f64)(s32)(((u32)(s64)(v107)) ^ 0x80000000)), (f32)v70);
          mem<f32>(v67 + (5)) = (f32)v70 - (f32)((f32)v74 * (f32)((f32)v74 * (f32)v74));
          v77 = (f32)((f32)v71 * (f32)((f64)(s32)(((u32)a1) ^ 0x80000000)));
          mem<f32>(v67 + (9)) = ppc_fnmsubs((f32)v69, (f32)((f64)(s32)(((u32)(s64)(v97)) ^ 0x80000000)), (f32)v70);
          v85 = (v72 + 4) ^ 0x80000000;
          mem<f32>(v67 + (10)) = (f32)v70 - (f32)((f32)v75 * (f32)((f32)v75 * (f32)v75));
          v76 = (f32)((f32)v71 * (f32)((f64)(s32)(((u32)(s64)(v92)) ^ 0x80000000)));
          mem<f32>(v67 + (14)) = ppc_fnmsubs((f32)v69, (f32)((f64)(s32)(((u32)(s64)(v92)) ^ 0x80000000)), (f32)v70);
          v78 = (f32)((f32)v71 * (f32)((f64)(s32)(((u32)(s64)(v85)) ^ 0x80000000)));
          v72 += 5;
          mem<f32>(v67 + (15)) = (f32)v70 - (f32)((f32)v76 * (f32)((f32)v76 * (f32)v76));
          mem<f32>(v67 + (19)) = ppc_fnmsubs((f32)v69, (f32)((f64)(s32)(((u32)a1) ^ 0x80000000)), (f32)v70);
          mem<f32>(v67 + (20)) = (f32)v70 - (f32)((f32)v77 * (f32)((f32)v77 * (f32)v77));
          mem<f32>(v67 + (24)) = ppc_fnmsubs((f32)v69, (f32)((f64)(s32)(((u32)(s64)(v85)) ^ 0x80000000)), (f32)v70);
          v67 += 25;
          mem<f32>(v67) = (f32)v70 - (f32)((f32)v78 * (f32)((f32)v78 * (f32)v78));
          --v73;
        }
        while ( v73 );
      }
      else
      {
        mem<u16>(reinterpret_cast<u8*>(v3) + 2) = 0;
        mem<u16>(v3) = -1;
        return 0;
      }
    }
    else if ( v4 < 4 )
    {
      v37 = 1.0f;
      mem<f32>(v3 + (2)) = mem<f32>(v3 + (2)) + 0.025f;
      v38 = mem<f32>(v3 + (2));
      if ( v38 < v37 )
      {
        v52 = mem<f32>(v2 + 48);
        if ( v38 <= v52 )
          v52 = mem<f32>(v3 + (2));
        v53 = P(v3);
        v55 = (f32)((f32)v52 / 19.0f);
        v56 = 1.0f;
        v57 = 0.05f;
        v58 = 0;
        v59 = 4;
        do
        {
          v101 = v58 ^ 0x80000000;
          a1 = P((u32)((v58 + 3) ^ 0x80000000));
          v96 = (v58 + 1) ^ 0x80000000;
          v60 = (f32)((f32)v57 * (f32)((f64)(s32)(((u32)(s64)(v101)) ^ 0x80000000)));
          v91 = (v58 + 2) ^ 0x80000000;
          v61 = (f32)((f32)v57 * (f32)((f64)(s32)(((u32)(s64)(v96)) ^ 0x80000000)));
          v106 = v58 ^ 0x80000000;
          mem<f32>(v53 + (4)) = ppc_fnmsubs((f32)v55, (f32)((f64)(s32)(((u32)(s64)(v106)) ^ 0x80000000)), (f32)v38);
          mem<f32>(v53 + (5)) = (f32)v56 - (f32)((f32)v60 * (f32)((f32)v60 * (f32)v60));
          v63 = (f32)((f32)v57 * (f32)((f64)(s32)(((u32)a1) ^ 0x80000000)));
          mem<f32>(v53 + (9)) = ppc_fnmsubs((f32)v55, (f32)((f64)(s32)(((u32)(s64)(v96)) ^ 0x80000000)), (f32)v38);
          v84 = (v58 + 4) ^ 0x80000000;
          mem<f32>(v53 + (10)) = (f32)v56 - (f32)((f32)v61 * (f32)((f32)v61 * (f32)v61));
          v62 = (f32)((f32)v57 * (f32)((f64)(s32)(((u32)(s64)(v91)) ^ 0x80000000)));
          mem<f32>(v53 + (14)) = ppc_fnmsubs((f32)v55, (f32)((f64)(s32)(((u32)(s64)(v91)) ^ 0x80000000)), (f32)v38);
          v64 = (f32)((f32)v57 * (f32)((f64)(s32)(((u32)(s64)(v84)) ^ 0x80000000)));
          v58 += 5;
          mem<f32>(v53 + (15)) = (f32)v56 - (f32)((f32)v62 * (f32)((f32)v62 * (f32)v62));
          mem<f32>(v53 + (19)) = ppc_fnmsubs((f32)v55, (f32)((f64)(s32)(((u32)a1) ^ 0x80000000)), (f32)v38);
          mem<f32>(v53 + (20)) = (f32)v56 - (f32)((f32)v63 * (f32)((f32)v63 * (f32)v63));
          mem<f32>(v53 + (24)) = ppc_fnmsubs((f32)v55, (f32)((f64)(s32)(((u32)(s64)(v84)) ^ 0x80000000)), (f32)v38);
          v53 += 25;
          mem<f32>(v53) = (f32)v56 - (f32)((f32)v64 * (f32)((f32)v64 * (f32)v64));
          --v59;
        }
        while ( v59 );
      }
      else
      {
        mem<u16>(reinterpret_cast<u8*>(v3) + 2) = 2;
        mem<f32>(v3 + (2)) = mem<f32>(v2 + 48) - (f32)(mem<f32>(v3 + (2)) - (f32)v37);
        v39 = mem<f32>(v3 + (2));
        if ( v37 <= v39 )
          v39 = v37;
        v40 = P(v3);
        v42 = (f32)((f32)v39 / 19.0f);
        v43 = 1.0f;
        v44 = 0.05f;
        v45 = 0;
        v46 = 4;
        do
        {
          v100 = v45 ^ 0x80000000;
          v95 = (v45 + 1) ^ 0x80000000;
          v47 = (f32)((f32)v44 * (f32)((f64)(s32)(((u32)(s64)(v100)) ^ 0x80000000)));
          v90 = (v45 + 2) ^ 0x80000000;
          v48 = (f32)((f32)v44 * (f32)((f64)(s32)(((u32)(s64)(v95)) ^ 0x80000000)));
          v105 = v45 ^ 0x80000000;
          v87 = (v45 + 3) ^ 0x80000000;
          mem<f32>(v40 + (4)) = ppc_fnmsubs((f32)v42, (f32)((f64)(s32)(((u32)(s64)(v105)) ^ 0x80000000)), (f32)v43);
          mem<f32>(v40 + (5)) = (f32)v43 - (f32)((f32)v47 * (f32)((f32)v47 * (f32)v47));
          v50 = (f32)((f32)v44 * (f32)((f64)(s32)(((u32)(s64)(v87)) ^ 0x80000000)));
          mem<f32>(v40 + (9)) = ppc_fnmsubs((f32)v42, (f32)((f64)(s32)(((u32)(s64)(v95)) ^ 0x80000000)), (f32)v43);
          v83 = (v45 + 4) ^ 0x80000000;
          mem<f32>(v40 + (10)) = (f32)v43 - (f32)((f32)v48 * (f32)((f32)v48 * (f32)v48));
          v49 = (f32)((f32)v44 * (f32)((f64)(s32)(((u32)(s64)(v90)) ^ 0x80000000)));
          mem<f32>(v40 + (14)) = ppc_fnmsubs((f32)v42, (f32)((f64)(s32)(((u32)(s64)(v90)) ^ 0x80000000)), (f32)v43);
          v51 = (f32)((f32)v44 * (f32)((f64)(s32)(((u32)(s64)(v83)) ^ 0x80000000)));
          v45 += 5;
          mem<f32>(v40 + (15)) = (f32)v43 - (f32)((f32)v49 * (f32)((f32)v49 * (f32)v49));
          mem<f32>(v40 + (19)) = ppc_fnmsubs((f32)v42, (f32)((f64)(s32)(((u32)(s64)(v87)) ^ 0x80000000)), (f32)v43);
          mem<f32>(v40 + (20)) = (f32)v43 - (f32)((f32)v50 * (f32)((f32)v50 * (f32)v50));
          mem<f32>(v40 + (24)) = ppc_fnmsubs((f32)v42, (f32)((f64)(s32)(((u32)(s64)(v83)) ^ 0x80000000)), (f32)v43);
          v40 += 25;
          mem<f32>(v40) = (f32)v43 - (f32)((f32)v51 * (f32)((f32)v51 * (f32)v51));
          --v46;
        }
        while ( v46 );
        a1 = P((u32)mem<s16>(v3));
        mem<u16>(v3) = (u16)a1 + 1;
      }
    }
  }
  else if ( mem<u16>(v3) )
  {
    if ( v4 >= 0 )
    {
      v5 = 0.0f;
      v6 = 0.0f == mem<f32>(v3 + (2));
      mem<f32>(v3 + (2)) = mem<f32>(v3 + (2)) - 1.0f;
      if ( v6 )
      {
        v7 = 0.025f;
        mem<u16>(reinterpret_cast<u8*>(v3) + 2) = 1;
        mem<f32>(v3 + (2)) = v5;
        mem<f32>(v3 + (2)) = mem<f32>(v3 + (2)) + (f32)v7;
        v8 = mem<f32>(v2 + 48);
        v9 = mem<f32>(v3 + (2));
        if ( v9 <= v8 )
          v8 = mem<f32>(v3 + (2));
        v10 = P(v3);
        v12 = (f32)((f32)v8 / 19.0f);
        v13 = 1.0f;
        v14 = 0.05f;
        v15 = 0;
        v16 = 4;
        do
        {
          v86 = v15 ^ 0x80000000;
          v88 = (v15 + 1) ^ 0x80000000;
          v17 = (f32)((f32)v14 * (f32)((f64)(s32)(((u32)(s64)(v86)) ^ 0x80000000)));
          v93 = (v15 + 2) ^ 0x80000000;
          v18 = (f32)((f32)v14 * (f32)((f64)(s32)(((u32)(s64)(v88)) ^ 0x80000000)));
          v81 = v15 ^ 0x80000000;
          v98 = (v15 + 3) ^ 0x80000000;
          mem<f32>(v10 + (4)) = ppc_fnmsubs((f32)v12, (f32)((f64)(s32)(((u32)(s64)(v81)) ^ 0x80000000)), (f32)v9);
          mem<f32>(v10 + (5)) = (f32)v13 - (f32)((f32)v17 * (f32)((f32)v17 * (f32)v17));
          v20 = (f32)((f32)v14 * (f32)((f64)(s32)(((u32)(s64)(v98)) ^ 0x80000000)));
          mem<f32>(v10 + (9)) = ppc_fnmsubs((f32)v12, (f32)((f64)(s32)(((u32)(s64)(v88)) ^ 0x80000000)), (f32)v9);
          v103 = (v15 + 4) ^ 0x80000000;
          mem<f32>(v10 + (10)) = (f32)v13 - (f32)((f32)v18 * (f32)((f32)v18 * (f32)v18));
          v19 = (f32)((f32)v14 * (f32)((f64)(s32)(((u32)(s64)(v93)) ^ 0x80000000)));
          mem<f32>(v10 + (14)) = ppc_fnmsubs((f32)v12, (f32)((f64)(s32)(((u32)(s64)(v93)) ^ 0x80000000)), (f32)v9);
          v21 = (f32)((f32)v14 * (f32)((f64)(s32)(((u32)(s64)(v103)) ^ 0x80000000)));
          v15 += 5;
          mem<f32>(v10 + (15)) = (f32)v13 - (f32)((f32)v19 * (f32)((f32)v19 * (f32)v19));
          mem<f32>(v10 + (19)) = ppc_fnmsubs((f32)v12, (f32)((f64)(s32)(((u32)(s64)(v98)) ^ 0x80000000)), (f32)v9);
          mem<f32>(v10 + (20)) = (f32)v13 - (f32)((f32)v20 * (f32)((f32)v20 * (f32)v20));
          mem<f32>(v10 + (24)) = ppc_fnmsubs((f32)v12, (f32)((f64)(s32)(((u32)(s64)(v103)) ^ 0x80000000)), (f32)v9);
          v10 += 25;
          mem<f32>(v10) = (f32)v13 - (f32)((f32)v21 * (f32)((f32)v21 * (f32)v21));
          --v16;
        }
        while ( v16 );
        a1 = P((u32)mem<s16>(v3));
        mem<u16>(v3) = (u16)a1 + 1;
      }
    }
  }
  else
  {
    v80 = (game_rand() % 15) ^ 0x80000000;
    mem<f32>(v3 + (2)) = (f64)(s32)(((u32)(s64)(v80)) ^ 0x80000000);
    a1 = P((u32)mem<s16>(v3));
    mem<u16>(v3) = (u16)a1 + 1;
  }
  return (s32)a1;
}

// 8015EC38 beam00_move01__FP7task_sti
s32 beam00_move01(task_st* t, s32 a2) {
    s32 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f32* v9 = nullptr;
    f64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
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
    f32* v24 = nullptr;
    f64 v26 = 0;
    f64 v27 = 0;
    f64 v28 = 0;
    s32 v29 = 0;
    s32 v30 = 0;
    f64 v31 = 0;
    f64 v32 = 0;
    f64 v33 = 0;
    f64 v34 = 0;
    f64 v35 = 0;
    f64 v36 = 0;
    f64 v37 = 0;
    f64 v38 = 0;
    f32* v39 = nullptr;
    f64 v41 = 0;
    f64 v42 = 0;
    f64 v43 = 0;
    s32 v44 = 0;
    s32 v45 = 0;
    f64 v46 = 0;
    f64 v47 = 0;
    f64 v48 = 0;
    f64 v49 = 0;
    f64 v50 = 0;
    f64 v51 = 0;
    f32* v52 = nullptr;
    f64 v54 = 0;
    f64 v55 = 0;
    f64 v56 = 0;
    s32 v57 = 0;
    s32 v58 = 0;
    f64 v59 = 0;
    f64 v60 = 0;
    f64 v61 = 0;
    f64 v62 = 0;
    f64 v63 = 0;
    f64 v64 = 0;
    f64 v65 = 0;
    f32* v66 = nullptr;
    f64 v68 = 0;
    f64 v69 = 0;
    f64 v70 = 0;
    s32 v71 = 0;
    s32 v72 = 0;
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
    f64 v96 = 0;
    f64 v97 = 0;
    f64 v98 = 0;
    f64 v99 = 0;
    f64 v100 = 0;
    f64 v101 = 0;
    f64 v102 = 0;
    f64 v103 = 0;
    f64 v104 = 0;

  v2 = t->at<u32>(40);
  result = t->at<u32>(36) + 416 * a2;
  v4 = mem<s16>(result);
  if ( v4 == 2 )
  {
    v36 = 1.0f;
    mem<f32>(result + 8) = mem<f32>(result + 8) + 0.05f;
    v37 = mem<f32>(result + 8);
    if ( v37 < v36 )
    {
      v51 = mem<f32>(v2 + 48);
      if ( v37 <= v51 )
        v51 = mem<f32>(result + 8);
      v52 = P((f32*)result);
      v54 = (f32)((f32)v51 / 19.0f);
      v55 = 1.0f;
      v56 = 0.05f;
      v57 = 0;
      v58 = 4;
      do
      {
        v98 = v57 ^ 0x80000000;
        result = (v57 + 3) ^ 0x80000000;
        v93 = (v57 + 1) ^ 0x80000000;
        v59 = (f32)((f32)v56 * (f32)((f64)(s32)(((u32)(s64)(v98)) ^ 0x80000000)));
        v88 = (v57 + 2) ^ 0x80000000;
        v60 = (f32)((f32)v56 * (f32)((f64)(s32)(((u32)(s64)(v93)) ^ 0x80000000)));
        v103 = v57 ^ 0x80000000;
        mem<f32>(v52 + (4)) = ppc_fnmsubs((f32)v54, (f32)((f64)(s32)(((u32)(s64)(v103)) ^ 0x80000000)), (f32)v37);
        mem<f32>(v52 + (5)) = (f32)v55 - (f32)((f32)v59 * (f32)((f32)v59 * (f32)v59));
        v62 = (f32)((f32)v56 * (f32)((f64)(s32)(((u32)result) ^ 0x80000000)));
        mem<f32>(v52 + (9)) = ppc_fnmsubs((f32)v54, (f32)((f64)(s32)(((u32)(s64)(v93)) ^ 0x80000000)), (f32)v37);
        v81 = (v57 + 4) ^ 0x80000000;
        mem<f32>(v52 + (10)) = (f32)v55 - (f32)((f32)v60 * (f32)((f32)v60 * (f32)v60));
        v61 = (f32)((f32)v56 * (f32)((f64)(s32)(((u32)(s64)(v88)) ^ 0x80000000)));
        mem<f32>(v52 + (14)) = ppc_fnmsubs((f32)v54, (f32)((f64)(s32)(((u32)(s64)(v88)) ^ 0x80000000)), (f32)v37);
        v63 = (f32)((f32)v56 * (f32)((f64)(s32)(((u32)(s64)(v81)) ^ 0x80000000)));
        v57 += 5;
        mem<f32>(v52 + (15)) = (f32)v55 - (f32)((f32)v61 * (f32)((f32)v61 * (f32)v61));
        mem<f32>(v52 + (19)) = ppc_fnmsubs((f32)v54, (f32)((f64)(s32)(((u32)result) ^ 0x80000000)), (f32)v37);
        mem<f32>(v52 + (20)) = (f32)v55 - (f32)((f32)v62 * (f32)((f32)v62 * (f32)v62));
        mem<f32>(v52 + (24)) = ppc_fnmsubs((f32)v54, (f32)((f64)(s32)(((u32)(s64)(v81)) ^ 0x80000000)), (f32)v37);
        v52 += 25;
        mem<f32>(v52) = (f32)v55 - (f32)((f32)v63 * (f32)((f32)v63 * (f32)v63));
        --v58;
      }
      while ( v58 );
    }
    else
    {
      mem<u16>(result + 2) = 2;
      mem<f32>(result + 8) = mem<f32>(v2 + 48) - (f32)(mem<f32>(result + 8) - (f32)v36);
      v38 = mem<f32>(result + 8);
      if ( v36 <= v38 )
        v38 = v36;
      v39 = P((f32*)result);
      v41 = (f32)((f32)v38 / 19.0f);
      v42 = 1.0f;
      v43 = 0.05f;
      v44 = 0;
      v45 = 4;
      do
      {
        v97 = v44 ^ 0x80000000;
        v92 = (v44 + 1) ^ 0x80000000;
        v46 = (f32)((f32)v43 * (f32)((f64)(s32)(((u32)(s64)(v97)) ^ 0x80000000)));
        v87 = (v44 + 2) ^ 0x80000000;
        v47 = (f32)((f32)v43 * (f32)((f64)(s32)(((u32)(s64)(v92)) ^ 0x80000000)));
        v102 = v44 ^ 0x80000000;
        v84 = (v44 + 3) ^ 0x80000000;
        mem<f32>(v39 + (4)) = ppc_fnmsubs((f32)v41, (f32)((f64)(s32)(((u32)(s64)(v102)) ^ 0x80000000)), (f32)v42);
        mem<f32>(v39 + (5)) = (f32)v42 - (f32)((f32)v46 * (f32)((f32)v46 * (f32)v46));
        v49 = (f32)((f32)v43 * (f32)((f64)(s32)(((u32)(s64)(v84)) ^ 0x80000000)));
        mem<f32>(v39 + (9)) = ppc_fnmsubs((f32)v41, (f32)((f64)(s32)(((u32)(s64)(v92)) ^ 0x80000000)), (f32)v42);
        v80 = (v44 + 4) ^ 0x80000000;
        mem<f32>(v39 + (10)) = (f32)v42 - (f32)((f32)v47 * (f32)((f32)v47 * (f32)v47));
        v48 = (f32)((f32)v43 * (f32)((f64)(s32)(((u32)(s64)(v87)) ^ 0x80000000)));
        mem<f32>(v39 + (14)) = ppc_fnmsubs((f32)v41, (f32)((f64)(s32)(((u32)(s64)(v87)) ^ 0x80000000)), (f32)v42);
        v50 = (f32)((f32)v43 * (f32)((f64)(s32)(((u32)(s64)(v80)) ^ 0x80000000)));
        v44 += 5;
        mem<f32>(v39 + (15)) = (f32)v42 - (f32)((f32)v48 * (f32)((f32)v48 * (f32)v48));
        mem<f32>(v39 + (19)) = ppc_fnmsubs((f32)v41, (f32)((f64)(s32)(((u32)(s64)(v84)) ^ 0x80000000)), (f32)v42);
        mem<f32>(v39 + (20)) = (f32)v42 - (f32)((f32)v49 * (f32)((f32)v49 * (f32)v49));
        mem<f32>(v39 + (24)) = ppc_fnmsubs((f32)v41, (f32)((f64)(s32)(((u32)(s64)(v80)) ^ 0x80000000)), (f32)v42);
        v39 += 25;
        mem<f32>(v39) = (f32)v42 - (f32)((f32)v50 * (f32)((f32)v50 * (f32)v50));
        --v45;
      }
      while ( v45 );
      ++mem<u16>(result);
    }
  }
  else if ( v4 >= 2 )
  {
    if ( v4 < 4 )
    {
      v64 = 0.0f;
      mem<f32>(result + 8) = mem<f32>(result + 8) - 0.05f;
      v65 = mem<f32>(result + 8);
      if ( v65 > v64 )
      {
        if ( 1.0f <= v65 )
          v65 = 1.0f;
        v66 = P((f32*)result);
        v68 = (f32)((f32)v65 / 19.0f);
        v69 = 1.0f;
        v70 = 0.05f;
        v71 = 0;
        v72 = 4;
        do
        {
          v99 = v71 ^ 0x80000000;
          result = (v71 + 3) ^ 0x80000000;
          v94 = (v71 + 1) ^ 0x80000000;
          v73 = (f32)((f32)v70 * (f32)((f64)(s32)(((u32)(s64)(v99)) ^ 0x80000000)));
          v89 = (v71 + 2) ^ 0x80000000;
          v74 = (f32)((f32)v70 * (f32)((f64)(s32)(((u32)(s64)(v94)) ^ 0x80000000)));
          v104 = v71 ^ 0x80000000;
          mem<f32>(v66 + (4)) = ppc_fnmsubs((f32)v68, (f32)((f64)(s32)(((u32)(s64)(v104)) ^ 0x80000000)), (f32)v69);
          mem<f32>(v66 + (5)) = (f32)v69 - (f32)((f32)v73 * (f32)((f32)v73 * (f32)v73));
          v76 = (f32)((f32)v70 * (f32)((f64)(s32)(((u32)result) ^ 0x80000000)));
          mem<f32>(v66 + (9)) = ppc_fnmsubs((f32)v68, (f32)((f64)(s32)(((u32)(s64)(v94)) ^ 0x80000000)), (f32)v69);
          v82 = (v71 + 4) ^ 0x80000000;
          mem<f32>(v66 + (10)) = (f32)v69 - (f32)((f32)v74 * (f32)((f32)v74 * (f32)v74));
          v75 = (f32)((f32)v70 * (f32)((f64)(s32)(((u32)(s64)(v89)) ^ 0x80000000)));
          mem<f32>(v66 + (14)) = ppc_fnmsubs((f32)v68, (f32)((f64)(s32)(((u32)(s64)(v89)) ^ 0x80000000)), (f32)v69);
          v77 = (f32)((f32)v70 * (f32)((f64)(s32)(((u32)(s64)(v82)) ^ 0x80000000)));
          v71 += 5;
          mem<f32>(v66 + (15)) = (f32)v69 - (f32)((f32)v75 * (f32)((f32)v75 * (f32)v75));
          mem<f32>(v66 + (19)) = ppc_fnmsubs((f32)v68, (f32)((f64)(s32)(((u32)result) ^ 0x80000000)), (f32)v69);
          mem<f32>(v66 + (20)) = (f32)v69 - (f32)((f32)v76 * (f32)((f32)v76 * (f32)v76));
          mem<f32>(v66 + (24)) = ppc_fnmsubs((f32)v68, (f32)((f64)(s32)(((u32)(s64)(v82)) ^ 0x80000000)), (f32)v69);
          v66 += 25;
          mem<f32>(v66) = (f32)v69 - (f32)((f32)v77 * (f32)((f32)v77 * (f32)v77));
          --v72;
        }
        while ( v72 );
      }
      else
      {
        mem<u16>(result + 2) = 0;
        mem<u16>(result) = -1;
      }
    }
  }
  else if ( mem<u16>(result) )
  {
    if ( v4 >= 0 )
    {
      v21 = 0.3f;
      mem<f32>(result + 8) = mem<f32>(result + 8) + 0.05f;
      if ( mem<f32>(result + 8) >= v21 )
        ++mem<u16>(result);
      v22 = mem<f32>(v2 + 48);
      v23 = mem<f32>(result + 8);
      if ( v23 <= v22 )
        v22 = mem<f32>(result + 8);
      v24 = P((f32*)result);
      v26 = (f32)((f32)v22 / 19.0f);
      v27 = 1.0f;
      v28 = 0.05f;
      v29 = 0;
      v30 = 4;
      do
      {
        v96 = v29 ^ 0x80000000;
        result = (v29 + 3) ^ 0x80000000;
        v91 = (v29 + 1) ^ 0x80000000;
        v31 = (f32)((f32)v28 * (f32)((f64)(s32)(((u32)(s64)(v96)) ^ 0x80000000)));
        v86 = (v29 + 2) ^ 0x80000000;
        v32 = (f32)((f32)v28 * (f32)((f64)(s32)(((u32)(s64)(v91)) ^ 0x80000000)));
        v101 = v29 ^ 0x80000000;
        mem<f32>(v24 + (4)) = ppc_fnmsubs((f32)v26, (f32)((f64)(s32)(((u32)(s64)(v101)) ^ 0x80000000)), (f32)v23);
        mem<f32>(v24 + (5)) = (f32)v27 - (f32)((f32)v31 * (f32)((f32)v31 * (f32)v31));
        v34 = (f32)((f32)v28 * (f32)((f64)(s32)(((u32)result) ^ 0x80000000)));
        mem<f32>(v24 + (9)) = ppc_fnmsubs((f32)v26, (f32)((f64)(s32)(((u32)(s64)(v91)) ^ 0x80000000)), (f32)v23);
        v79 = (v29 + 4) ^ 0x80000000;
        mem<f32>(v24 + (10)) = (f32)v27 - (f32)((f32)v32 * (f32)((f32)v32 * (f32)v32));
        v33 = (f32)((f32)v28 * (f32)((f64)(s32)(((u32)(s64)(v86)) ^ 0x80000000)));
        mem<f32>(v24 + (14)) = ppc_fnmsubs((f32)v26, (f32)((f64)(s32)(((u32)(s64)(v86)) ^ 0x80000000)), (f32)v23);
        v35 = (f32)((f32)v28 * (f32)((f64)(s32)(((u32)(s64)(v79)) ^ 0x80000000)));
        v29 += 5;
        mem<f32>(v24 + (15)) = (f32)v27 - (f32)((f32)v33 * (f32)((f32)v33 * (f32)v33));
        mem<f32>(v24 + (19)) = ppc_fnmsubs((f32)v26, (f32)((f64)(s32)(((u32)result) ^ 0x80000000)), (f32)v23);
        mem<f32>(v24 + (20)) = (f32)v27 - (f32)((f32)v34 * (f32)((f32)v34 * (f32)v34));
        mem<f32>(v24 + (24)) = ppc_fnmsubs((f32)v26, (f32)((f64)(s32)(((u32)(s64)(v79)) ^ 0x80000000)), (f32)v23);
        v24 += 25;
        mem<f32>(v24) = (f32)v27 - (f32)((f32)v35 * (f32)((f32)v35 * (f32)v35));
        --v30;
      }
      while ( v30 );
    }
  }
  else
  {
    v5 = 0.0f;
    mem<u16>(result + 2) = 1;
    v6 = 0.05f;
    mem<f32>(result + 8) = v5;
    mem<f32>(result + 8) = mem<f32>(result + 8) + (f32)v6;
    v7 = mem<f32>(v2 + 48);
    v8 = mem<f32>(result + 8);
    if ( v8 <= v7 )
      v7 = mem<f32>(result + 8);
    v9 = P((f32*)result);
    v11 = (f32)((f32)v7 / 19.0f);
    v12 = 1.0f;
    v13 = 0.05f;
    v14 = 0;
    v15 = 4;
    do
    {
      v83 = v14 ^ 0x80000000;
      v85 = (v14 + 1) ^ 0x80000000;
      v16 = (f32)((f32)v13 * (f32)((f64)(s32)(((u32)(s64)(v83)) ^ 0x80000000)));
      v90 = (v14 + 2) ^ 0x80000000;
      v17 = (f32)((f32)v13 * (f32)((f64)(s32)(((u32)(s64)(v85)) ^ 0x80000000)));
      v78 = v14 ^ 0x80000000;
      v95 = (v14 + 3) ^ 0x80000000;
      mem<f32>(v9 + (4)) = ppc_fnmsubs((f32)v11, (f32)((f64)(s32)(((u32)(s64)(v78)) ^ 0x80000000)), (f32)v8);
      mem<f32>(v9 + (5)) = (f32)v12 - (f32)((f32)v16 * (f32)((f32)v16 * (f32)v16));
      v19 = (f32)((f32)v13 * (f32)((f64)(s32)(((u32)(s64)(v95)) ^ 0x80000000)));
      mem<f32>(v9 + (9)) = ppc_fnmsubs((f32)v11, (f32)((f64)(s32)(((u32)(s64)(v85)) ^ 0x80000000)), (f32)v8);
      v100 = (v14 + 4) ^ 0x80000000;
      mem<f32>(v9 + (10)) = (f32)v12 - (f32)((f32)v17 * (f32)((f32)v17 * (f32)v17));
      v18 = (f32)((f32)v13 * (f32)((f64)(s32)(((u32)(s64)(v90)) ^ 0x80000000)));
      mem<f32>(v9 + (14)) = ppc_fnmsubs((f32)v11, (f32)((f64)(s32)(((u32)(s64)(v90)) ^ 0x80000000)), (f32)v8);
      v20 = (f32)((f32)v13 * (f32)((f64)(s32)(((u32)(s64)(v100)) ^ 0x80000000)));
      v14 += 5;
      mem<f32>(v9 + (15)) = (f32)v12 - (f32)((f32)v18 * (f32)((f32)v18 * (f32)v18));
      mem<f32>(v9 + (19)) = ppc_fnmsubs((f32)v11, (f32)((f64)(s32)(((u32)(s64)(v95)) ^ 0x80000000)), (f32)v8);
      mem<f32>(v9 + (20)) = (f32)v12 - (f32)((f32)v19 * (f32)((f32)v19 * (f32)v19));
      mem<f32>(v9 + (24)) = ppc_fnmsubs((f32)v11, (f32)((f64)(s32)(((u32)(s64)(v100)) ^ 0x80000000)), (f32)v8);
      v9 += 25;
      mem<f32>(v9) = (f32)v12 - (f32)((f32)v20 * (f32)((f32)v20 * (f32)v20));
      --v15;
    }
    while ( v15 );
    ++mem<u16>(result);
  }
  return result;
}

// 8015F55C beam00_move00__FP7task_sti
s32 beam00_move00(task_st* t, s32 a2) {
    s32 v2 = 0;
    f32* v3 = nullptr;
    s32 v4 = 0;
    f64 v5 = 0;
    s32 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f32* v11 = nullptr;
    f64 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    f64 v18 = 0;
    f64 v19 = 0;
    f64 v20 = 0;
    f64 v21 = 0;
    f64 v22 = 0;
    f64 v23 = 0;
    f64 v24 = 0;
    f64 v25 = 0;
    f32* v26 = nullptr;
    f64 v28 = 0;
    f64 v29 = 0;
    f64 v30 = 0;
    s32 v31 = 0;
    s32 v32 = 0;
    f64 v33 = 0;
    f64 v34 = 0;
    f64 v35 = 0;
    f64 v36 = 0;
    f64 v37 = 0;
    f64 v38 = 0;
    f64 v39 = 0;
    f64 v40 = 0;
    f32* v41 = nullptr;
    f64 v43 = 0;
    f64 v44 = 0;
    f64 v45 = 0;
    s32 v46 = 0;
    s32 v47 = 0;
    f64 v48 = 0;
    f64 v49 = 0;
    f64 v50 = 0;
    f64 v51 = 0;
    f64 v52 = 0;
    f64 v53 = 0;
    f32* v54 = nullptr;
    f64 v56 = 0;
    f64 v57 = 0;
    f64 v58 = 0;
    s32 v59 = 0;
    s32 v60 = 0;
    f64 v61 = 0;
    f64 v62 = 0;
    f64 v63 = 0;
    f64 v64 = 0;
    f64 v65 = 0;
    f64 v66 = 0;
    f64 v67 = 0;
    f32* v68 = nullptr;
    f64 v70 = 0;
    f64 v71 = 0;
    f64 v72 = 0;
    s32 v73 = 0;
    s32 v74 = 0;
    f64 v75 = 0;
    f64 v76 = 0;
    f64 v77 = 0;
    f64 v78 = 0;
    f64 v79 = 0;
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
    f64 v96 = 0;
    f64 v97 = 0;
    f64 v98 = 0;
    f64 v99 = 0;
    f64 v100 = 0;
    f64 v101 = 0;
    f64 v102 = 0;
    f64 v103 = 0;
    f64 v104 = 0;
    f64 v105 = 0;
    f64 v106 = 0;
    f64 v107 = 0;
    u32 a1 = reinterpret_cast<u32>(t);

  v2 = mem<u32>(a1 + 40);
  v3 = P((f32*)(mem<u32>(a1 + 36) + 416 * a2));
  v4 = mem<s16>(v3);
  if ( v4 == 2 )
  {
    v38 = 1.0f;
    mem<f32>(v3 + (2)) = mem<f32>(v3 + (2)) + 0.025925925f;
    v39 = mem<f32>(v3 + (2));
    if ( v39 < v38 )
    {
      v53 = mem<f32>(v2 + 48);
      if ( v39 <= v53 )
        v53 = mem<f32>(v3 + (2));
      v54 = P(v3);
      v56 = (f32)((f32)v53 / 19.0f);
      v57 = 1.0f;
      v58 = 0.05f;
      v59 = 0;
      v60 = 4;
      do
      {
        v101 = v59 ^ 0x80000000;
        a1 = P((u32)((v59 + 3) ^ 0x80000000));
        v96 = (v59 + 1) ^ 0x80000000;
        v61 = (f32)((f32)v58 * (f32)((f64)(s32)(((u32)(s64)(v101)) ^ 0x80000000)));
        v91 = (v59 + 2) ^ 0x80000000;
        v62 = (f32)((f32)v58 * (f32)((f64)(s32)(((u32)(s64)(v96)) ^ 0x80000000)));
        v106 = v59 ^ 0x80000000;
        mem<f32>(v54 + (4)) = ppc_fnmsubs((f32)v56, (f32)((f64)(s32)(((u32)(s64)(v106)) ^ 0x80000000)), (f32)v39);
        mem<f32>(v54 + (5)) = (f32)v57 - (f32)((f32)v61 * (f32)((f32)v61 * (f32)v61));
        v64 = (f32)((f32)v58 * (f32)((f64)(s32)(((u32)a1) ^ 0x80000000)));
        mem<f32>(v54 + (9)) = ppc_fnmsubs((f32)v56, (f32)((f64)(s32)(((u32)(s64)(v96)) ^ 0x80000000)), (f32)v39);
        v84 = (v59 + 4) ^ 0x80000000;
        mem<f32>(v54 + (10)) = (f32)v57 - (f32)((f32)v62 * (f32)((f32)v62 * (f32)v62));
        v63 = (f32)((f32)v58 * (f32)((f64)(s32)(((u32)(s64)(v91)) ^ 0x80000000)));
        mem<f32>(v54 + (14)) = ppc_fnmsubs((f32)v56, (f32)((f64)(s32)(((u32)(s64)(v91)) ^ 0x80000000)), (f32)v39);
        v65 = (f32)((f32)v58 * (f32)((f64)(s32)(((u32)(s64)(v84)) ^ 0x80000000)));
        v59 += 5;
        mem<f32>(v54 + (15)) = (f32)v57 - (f32)((f32)v63 * (f32)((f32)v63 * (f32)v63));
        mem<f32>(v54 + (19)) = ppc_fnmsubs((f32)v56, (f32)((f64)(s32)(((u32)a1) ^ 0x80000000)), (f32)v39);
        mem<f32>(v54 + (20)) = (f32)v57 - (f32)((f32)v64 * (f32)((f32)v64 * (f32)v64));
        mem<f32>(v54 + (24)) = ppc_fnmsubs((f32)v56, (f32)((f64)(s32)(((u32)(s64)(v84)) ^ 0x80000000)), (f32)v39);
        v54 += 25;
        mem<f32>(v54) = (f32)v57 - (f32)((f32)v65 * (f32)((f32)v65 * (f32)v65));
        --v60;
      }
      while ( v60 );
    }
    else
    {
      mem<u16>(reinterpret_cast<u8*>(v3) + 2) = 2;
      mem<f32>(v3 + (2)) = mem<f32>(v2 + 48) - (f32)(mem<f32>(v3 + (2)) - (f32)v38);
      v40 = mem<f32>(v3 + (2));
      if ( v38 <= v40 )
        v40 = v38;
      v41 = P(v3);
      v43 = (f32)((f32)v40 / 19.0f);
      v44 = 1.0f;
      v45 = 0.05f;
      v46 = 0;
      v47 = 4;
      do
      {
        v100 = v46 ^ 0x80000000;
        v95 = (v46 + 1) ^ 0x80000000;
        v48 = (f32)((f32)v45 * (f32)((f64)(s32)(((u32)(s64)(v100)) ^ 0x80000000)));
        v90 = (v46 + 2) ^ 0x80000000;
        v49 = (f32)((f32)v45 * (f32)((f64)(s32)(((u32)(s64)(v95)) ^ 0x80000000)));
        v105 = v46 ^ 0x80000000;
        v87 = (v46 + 3) ^ 0x80000000;
        mem<f32>(v41 + (4)) = ppc_fnmsubs((f32)v43, (f32)((f64)(s32)(((u32)(s64)(v105)) ^ 0x80000000)), (f32)v44);
        mem<f32>(v41 + (5)) = (f32)v44 - (f32)((f32)v48 * (f32)((f32)v48 * (f32)v48));
        v51 = (f32)((f32)v45 * (f32)((f64)(s32)(((u32)(s64)(v87)) ^ 0x80000000)));
        mem<f32>(v41 + (9)) = ppc_fnmsubs((f32)v43, (f32)((f64)(s32)(((u32)(s64)(v95)) ^ 0x80000000)), (f32)v44);
        v83 = (v46 + 4) ^ 0x80000000;
        mem<f32>(v41 + (10)) = (f32)v44 - (f32)((f32)v49 * (f32)((f32)v49 * (f32)v49));
        v50 = (f32)((f32)v45 * (f32)((f64)(s32)(((u32)(s64)(v90)) ^ 0x80000000)));
        mem<f32>(v41 + (14)) = ppc_fnmsubs((f32)v43, (f32)((f64)(s32)(((u32)(s64)(v90)) ^ 0x80000000)), (f32)v44);
        v52 = (f32)((f32)v45 * (f32)((f64)(s32)(((u32)(s64)(v83)) ^ 0x80000000)));
        v46 += 5;
        mem<f32>(v41 + (15)) = (f32)v44 - (f32)((f32)v50 * (f32)((f32)v50 * (f32)v50));
        mem<f32>(v41 + (19)) = ppc_fnmsubs((f32)v43, (f32)((f64)(s32)(((u32)(s64)(v87)) ^ 0x80000000)), (f32)v44);
        mem<f32>(v41 + (20)) = (f32)v44 - (f32)((f32)v51 * (f32)((f32)v51 * (f32)v51));
        mem<f32>(v41 + (24)) = ppc_fnmsubs((f32)v43, (f32)((f64)(s32)(((u32)(s64)(v83)) ^ 0x80000000)), (f32)v44);
        v41 += 25;
        mem<f32>(v41) = (f32)v44 - (f32)((f32)v52 * (f32)((f32)v52 * (f32)v52));
        --v47;
      }
      while ( v47 );
      a1 = P((u32)mem<s16>(v3));
      mem<u16>(v3) = (u16)a1 + 1;
    }
  }
  else if ( v4 >= 2 )
  {
    if ( v4 < 4 )
    {
      v66 = 0.0f;
      mem<f32>(v3 + (2)) = mem<f32>(v3 + (2)) - 0.035f;
      v67 = mem<f32>(v3 + (2));
      if ( v67 > v66 )
      {
        if ( 1.0f <= v67 )
          v67 = 1.0f;
        v68 = P(v3);
        v70 = (f32)((f32)v67 / 19.0f);
        v71 = 1.0f;
        v72 = 0.05f;
        v73 = 0;
        v74 = 4;
        do
        {
          v102 = v73 ^ 0x80000000;
          a1 = P((u32)((v73 + 3) ^ 0x80000000));
          v97 = (v73 + 1) ^ 0x80000000;
          v75 = (f32)((f32)v72 * (f32)((f64)(s32)(((u32)(s64)(v102)) ^ 0x80000000)));
          v92 = (v73 + 2) ^ 0x80000000;
          v76 = (f32)((f32)v72 * (f32)((f64)(s32)(((u32)(s64)(v97)) ^ 0x80000000)));
          v107 = v73 ^ 0x80000000;
          mem<f32>(v68 + (4)) = ppc_fnmsubs((f32)v70, (f32)((f64)(s32)(((u32)(s64)(v107)) ^ 0x80000000)), (f32)v71);
          mem<f32>(v68 + (5)) = (f32)v71 - (f32)((f32)v75 * (f32)((f32)v75 * (f32)v75));
          v78 = (f32)((f32)v72 * (f32)((f64)(s32)(((u32)a1) ^ 0x80000000)));
          mem<f32>(v68 + (9)) = ppc_fnmsubs((f32)v70, (f32)((f64)(s32)(((u32)(s64)(v97)) ^ 0x80000000)), (f32)v71);
          v85 = (v73 + 4) ^ 0x80000000;
          mem<f32>(v68 + (10)) = (f32)v71 - (f32)((f32)v76 * (f32)((f32)v76 * (f32)v76));
          v77 = (f32)((f32)v72 * (f32)((f64)(s32)(((u32)(s64)(v92)) ^ 0x80000000)));
          mem<f32>(v68 + (14)) = ppc_fnmsubs((f32)v70, (f32)((f64)(s32)(((u32)(s64)(v92)) ^ 0x80000000)), (f32)v71);
          v79 = (f32)((f32)v72 * (f32)((f64)(s32)(((u32)(s64)(v85)) ^ 0x80000000)));
          v73 += 5;
          mem<f32>(v68 + (15)) = (f32)v71 - (f32)((f32)v77 * (f32)((f32)v77 * (f32)v77));
          mem<f32>(v68 + (19)) = ppc_fnmsubs((f32)v70, (f32)((f64)(s32)(((u32)a1) ^ 0x80000000)), (f32)v71);
          mem<f32>(v68 + (20)) = (f32)v71 - (f32)((f32)v78 * (f32)((f32)v78 * (f32)v78));
          mem<f32>(v68 + (24)) = ppc_fnmsubs((f32)v70, (f32)((f64)(s32)(((u32)(s64)(v85)) ^ 0x80000000)), (f32)v71);
          v68 += 25;
          mem<f32>(v68) = (f32)v71 - (f32)((f32)v79 * (f32)((f32)v79 * (f32)v79));
          --v74;
        }
        while ( v74 );
      }
      else
      {
        mem<u16>(reinterpret_cast<u8*>(v3) + 2) = 0;
        mem<u16>(v3) = -1;
        return 0;
      }
    }
  }
  else if ( mem<u16>(v3) )
  {
    if ( v4 >= 0 )
    {
      v23 = 0.3f;
      mem<f32>(v3 + (2)) = mem<f32>(v3 + (2)) + (f32)(0.3f / (f32)(25.0f + mem<f32>(v3 + (3))));
      if ( mem<f32>(v3 + (2)) >= v23 )
        ++mem<u16>(v3);
      v24 = mem<f32>(v2 + 48);
      v25 = mem<f32>(v3 + (2));
      if ( v25 <= v24 )
        v24 = mem<f32>(v3 + (2));
      v26 = P(v3);
      v28 = (f32)((f32)v24 / 19.0f);
      v29 = 1.0f;
      v30 = 0.05f;
      v31 = 0;
      v32 = 4;
      do
      {
        v99 = v31 ^ 0x80000000;
        a1 = P((u32)((v31 + 3) ^ 0x80000000));
        v94 = (v31 + 1) ^ 0x80000000;
        v33 = (f32)((f32)v30 * (f32)((f64)(s32)(((u32)(s64)(v99)) ^ 0x80000000)));
        v89 = (v31 + 2) ^ 0x80000000;
        v34 = (f32)((f32)v30 * (f32)((f64)(s32)(((u32)(s64)(v94)) ^ 0x80000000)));
        v104 = v31 ^ 0x80000000;
        mem<f32>(v26 + (4)) = ppc_fnmsubs((f32)v28, (f32)((f64)(s32)(((u32)(s64)(v104)) ^ 0x80000000)), (f32)v25);
        mem<f32>(v26 + (5)) = (f32)v29 - (f32)((f32)v33 * (f32)((f32)v33 * (f32)v33));
        v36 = (f32)((f32)v30 * (f32)((f64)(s32)(((u32)a1) ^ 0x80000000)));
        mem<f32>(v26 + (9)) = ppc_fnmsubs((f32)v28, (f32)((f64)(s32)(((u32)(s64)(v94)) ^ 0x80000000)), (f32)v25);
        v82 = (v31 + 4) ^ 0x80000000;
        mem<f32>(v26 + (10)) = (f32)v29 - (f32)((f32)v34 * (f32)((f32)v34 * (f32)v34));
        v35 = (f32)((f32)v30 * (f32)((f64)(s32)(((u32)(s64)(v89)) ^ 0x80000000)));
        mem<f32>(v26 + (14)) = ppc_fnmsubs((f32)v28, (f32)((f64)(s32)(((u32)(s64)(v89)) ^ 0x80000000)), (f32)v25);
        v37 = (f32)((f32)v30 * (f32)((f64)(s32)(((u32)(s64)(v82)) ^ 0x80000000)));
        v31 += 5;
        mem<f32>(v26 + (15)) = (f32)v29 - (f32)((f32)v35 * (f32)((f32)v35 * (f32)v35));
        mem<f32>(v26 + (19)) = ppc_fnmsubs((f32)v28, (f32)((f64)(s32)(((u32)a1) ^ 0x80000000)), (f32)v25);
        mem<f32>(v26 + (20)) = (f32)v29 - (f32)((f32)v36 * (f32)((f32)v36 * (f32)v36));
        mem<f32>(v26 + (24)) = ppc_fnmsubs((f32)v28, (f32)((f64)(s32)(((u32)(s64)(v82)) ^ 0x80000000)), (f32)v25);
        v26 += 25;
        mem<f32>(v26) = (f32)v29 - (f32)((f32)v37 * (f32)((f32)v37 * (f32)v37));
        --v32;
      }
      while ( v32 );
    }
  }
  else
  {
    v5 = 0.0f;
    mem<u16>(reinterpret_cast<u8*>(v3) + 2) = 1;
    mem<f32>(v3 + (2)) = v5;
    v6 = game_rand();
    v7 = 25.0f;
    v8 = 0.3f;
    mem<f32>(v3 + (3)) = (f64)(s32)((v6 % 30));
    mem<f32>(v3 + (2)) = mem<f32>(v3 + (2)) + (f32)((f32)v8 / (f32)((f32)v7 + mem<f32>(v3 + (3))));
    v9 = mem<f32>(v2 + 48);
    v10 = mem<f32>(v3 + (2));
    if ( v10 <= v9 )
      v9 = mem<f32>(v3 + (2));
    v11 = P(v3);
    v13 = (f32)((f32)v9 / 19.0f);
    v14 = 1.0f;
    v15 = 0.05f;
    v16 = 0;
    v17 = 4;
    do
    {
      v86 = v16 ^ 0x80000000;
      v88 = (v16 + 1) ^ 0x80000000;
      v18 = (f32)((f32)v15 * (f32)((f64)(s32)(((u32)(s64)(v86)) ^ 0x80000000)));
      v93 = (v16 + 2) ^ 0x80000000;
      v19 = (f32)((f32)v15 * (f32)((f64)(s32)(((u32)(s64)(v88)) ^ 0x80000000)));
      v81 = v16 ^ 0x80000000;
      v98 = (v16 + 3) ^ 0x80000000;
      mem<f32>(v11 + (4)) = ppc_fnmsubs((f32)v13, (f32)((f64)(s32)(((u32)(s64)(v81)) ^ 0x80000000)), (f32)v10);
      mem<f32>(v11 + (5)) = (f32)v14 - (f32)((f32)v18 * (f32)((f32)v18 * (f32)v18));
      v21 = (f32)((f32)v15 * (f32)((f64)(s32)(((u32)(s64)(v98)) ^ 0x80000000)));
      mem<f32>(v11 + (9)) = ppc_fnmsubs((f32)v13, (f32)((f64)(s32)(((u32)(s64)(v88)) ^ 0x80000000)), (f32)v10);
      v103 = (v16 + 4) ^ 0x80000000;
      mem<f32>(v11 + (10)) = (f32)v14 - (f32)((f32)v19 * (f32)((f32)v19 * (f32)v19));
      v20 = (f32)((f32)v15 * (f32)((f64)(s32)(((u32)(s64)(v93)) ^ 0x80000000)));
      mem<f32>(v11 + (14)) = ppc_fnmsubs((f32)v13, (f32)((f64)(s32)(((u32)(s64)(v93)) ^ 0x80000000)), (f32)v10);
      v22 = (f32)((f32)v15 * (f32)((f64)(s32)(((u32)(s64)(v103)) ^ 0x80000000)));
      v16 += 5;
      mem<f32>(v11 + (15)) = (f32)v14 - (f32)((f32)v20 * (f32)((f32)v20 * (f32)v20));
      mem<f32>(v11 + (19)) = ppc_fnmsubs((f32)v13, (f32)((f64)(s32)(((u32)(s64)(v98)) ^ 0x80000000)), (f32)v10);
      mem<f32>(v11 + (20)) = (f32)v14 - (f32)((f32)v21 * (f32)((f32)v21 * (f32)v21));
      mem<f32>(v11 + (24)) = ppc_fnmsubs((f32)v13, (f32)((f64)(s32)(((u32)(s64)(v103)) ^ 0x80000000)), (f32)v10);
      v11 += 25;
      mem<f32>(v11) = (f32)v14 - (f32)((f32)v22 * (f32)((f32)v22 * (f32)v22));
      --v17;
    }
    while ( v17 );
    a1 = P((u32)mem<s16>(v3));
    mem<u16>(v3) = (u16)a1 + 1;
  }
  return (s32)a1;
}

// 8015FF04 make_beam00__FP11BEAM00_INFOP7task_st
s32 make_beam00(u8* a1, task_st* t) {
    u32* task__FPFP7task_st_vP7task_stUl = nullptr;
    s32 v4 = 0;
    s32 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s16* v14 = nullptr;
    s32 v15 = 0;
    f64 v17 = 0;

  task__FPFP7task_st_vP7task_stUl = P((u32*)make_task( beam00, P(t), 0x24290001u));
  mem<u32>(task__FPFP7task_st_vP7task_stUl + (10)) = P(a1);
  v4 = 0;
  v6 = 0;
  v7 = 360.0;
  mem<u32>(task__FPFP7task_st_vP7task_stUl + (8)) = P(at<u32>(a1, 68));
  v8 = 0.0f;
  v9 = 3840 * mem<s16>(mem<u32>(task__FPFP7task_st_vP7task_stUl + (10)));
  mem<u32>(task__FPFP7task_st_vP7task_stUl + (9)) = P(at<u32>(a1, 68) + v9);
  v10 = v9 + 416 * mem<s16>(mem<u32>(task__FPFP7task_st_vP7task_stUl + (10)));
  while ( 1 )
  {
    v14 = P((s16*)mem<u32>(task__FPFP7task_st_vP7task_stUl + (10)));
    v15 = mem<s16>(v14);
    if ( v4 >= v15 )
      break;
    v11 = mem<s16>(v14 + (1));
    v12 = mem<u32>(task__FPFP7task_st_vP7task_stUl + (9)) + v6;
    mem<u16>(v12) = 0;
    v6 += 416;
    v13 = v11 + 360 / v15 * v4++;
    v17 = (v13 << 16) ^ 0x80000000;
    mem<u16>(v12 + 4) = P((s32)(((f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000)) / v7));
    mem<u16>(v12 + 6) = 0;
    mem<u16>(v12 + 2) = 0;
    mem<f32>(v12 + 8) = v8;
  }
  mem<u32>(task__FPFP7task_st_vP7task_stUl + (6)) = 0;
  return v10;
}

// 80160014 efc_circle09_move__FP7task_st
void efc_circle09_move(task_st* t) {
  if ( !t->at<u8>(24) && t->at<u16>(40) == 756 )
  {
    t->at<f32>(488) = 1.0f;
    t->at<u32>(484) = 20;
    t->at<u32>(480) = -1600101121;
    t->at<u32>(476) = 0;
    t->at<u32>(472) = 0;
    t->at<u32>(468) = 0;
  }
  { sp3d_type01_move(P(t), P((gc<u8>(0x80373008)))); return; }
}

// 80160080 efc_circle07_move__FP7task_st
void efc_circle07_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    u32 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;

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
      t->at<u16>(496) = P(get_set_no(P((gc<u8>(0x80373008))), t->at<u16>(40)));
      set_seq2(P(mem<u32>(gc<u8>(0x80373008) + 1 * (20 * t->at<s16>(496) + 8))), P(&t->at<u8>(260)));
      unit_matrix(P(&t->at<u8>(136)));
      v3 = -50.0f;
      t->at<f32>(148) = t->at<f32>(44);
      t->at<f32>(164) = v3;
      t->at<f32>(180) = t->at<f32>(52);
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
    mul_matrix(P(&t->at<u8>(136)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
    v4 = set_rgba(P(mem<u32>(gc<u8>(0x80373008) + 1 * (20 * t->at<s16>(496) + 4))), t->at<u16>(274));
    return disp_free_circle(P(&t->at<u8>(88)), 1.0f, v4, 0xFFu, 0, 0, 20);
  }
  return;
}

// 80160290 efc_circle06_move__FP7task_st
void efc_circle06_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    u32 v4 = 0;
    u32 v5 = 0;
    u32 v6 = 0;
    u32 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;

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
      t->at<u16>(496) = P(get_set_no(P((gc<u8>(0x80373008))), t->at<u16>(40)));
      set_seq2(P(mem<u32>(gc<u8>(0x80373008) + 1 * (20 * t->at<s16>(496) + 8))), P(&t->at<u8>(260)));
      unit_matrix(P(&t->at<u8>(136)));
      v3 = -50.0f;
      t->at<f32>(148) = mem<f32>(t->at<u32>(184) + 12);
      t->at<f32>(164) = v3;
      t->at<f32>(180) = mem<f32>(t->at<u32>(184) + 44);
      ++t->at<u8>(24);
    }
  }
  if ( t->at<u8>(24) )
  {
    unit_matrix(P(&t->at<u8>(88)));
    v8 = (t->at<s16>(276) << 16) ^ 0x80000000;
    rot_x_matrix((s32)(((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)) / 360.0), P(&t->at<u8>(88)));
    v9 = (t->at<s16>(278) << 16) ^ 0x80000000;
    rot_y_matrix((s32)(((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)) / 360.0), P(&t->at<u8>(88)));
    v10 = t->at<s16>(272) ^ 0x80000000;
    scale_matrix( (f32)((f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)) / 100.0f), (f32)((f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)) / 100.0f), (f32)((f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)) / 100.0f), P(&t->at<u8>(88)));
    trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
    scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
    mul_matrix(P(&t->at<u8>(136)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
    if ( t->at<u16>(270) == 1 )
    {
      v6 = set_rgba(0xFFu, t->at<u16>(274));
      v7 = set_rgba(0xE6DC78FF, t->at<u16>(274));
      return disp_free_circle(P(&t->at<u8>(88)), 1.0f, v7, v6, 0, 0, 20);
    }
    else if ( !t->at<u16>(270) )
    {
      v4 = set_rgba(0xD3C8AAFF, t->at<u16>(274));
      v5 = set_rgba(0x101010FFu, t->at<u16>(274));
      return disp_free_circle(P(&t->at<u8>(88)), 0.8f, 0xFFu, 0xFFu, v5, v4, 20);
    }
  }
  return;
}

// 80160528 efc_circle05_move__FP7task_st
void efc_circle05_move(task_st* t) {
    s32 result = 0;
    u32 v3 = 0;
    u32 v4 = 0;
    u32 v5 = 0;
    u32 v6 = 0;
    u32 v7 = 0;
    u32 v8 = 0;
    u32 v9 = 0;
    u32 v10 = 0;
    u32 v11 = 0;
    u32 v12 = 0;
    u32 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    f64 v16 = 0;
    f64 v17 = 0;
    f64 v18 = 0;
    f64 v19 = 0;
    f64 v20 = 0;
    f64 v21 = 0;
    f64 v22 = 0;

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
      t->at<u16>(496) = P(get_set_no(P((gc<u8>(0x80373008))), t->at<u16>(40)));
      set_seq2(P(mem<u32>(gc<u8>(0x80373008) + 1 * (20 * t->at<s16>(496) + 8))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
  }
  if ( t->at<u8>(24) )
  {
    switch ( t->at<u16>(270) )
    {
      case 0:
        v3 = set_rgba(0xFFu, t->at<u16>(274));
        v4 = set_rgba(0xFFFF80FF, t->at<u16>(274));
        v14 = t->at<s16>(272) ^ 0x80000000;
        disp_sprite3d3( t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 0, (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v14)) ^ 0x80000000)) * t->at<f32>(56)) / 200.0f), 1.0f, v4, v3, 0, 0, 20);
        break;
      case 1:
        v5 = set_rgba(0x939393FF, t->at<u16>(274));
        v6 = set_rgba(0xFFu, t->at<u16>(274));
        v15 = t->at<s16>(272) ^ 0x80000000;
        disp_sprite3d3( t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 0, (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v15)) ^ 0x80000000)) * t->at<f32>(56)) / 200.0f), 0.8f, 0, 0, v6, v5, 20);
        break;
      case 7:
        v7 = set_rgba(0x9696FFFF, t->at<u16>(274));
        v16 = t->at<s16>(272) ^ 0x80000000;
        disp_sprite3d3( t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 0, (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v16)) ^ 0x80000000)) * t->at<f32>(56)) / 200.0f), 0.8f, v7, 0xAu, 0xAu, 0, 20);
        break;
      case 8:
        v8 = set_rgba(0x9696FFFF, t->at<u16>(274));
        v17 = t->at<s16>(272) ^ 0x80000000;
        disp_sprite3d3( t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 0, (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000)) * t->at<f32>(56)) / 200.0f), 1.0f, v8, 0, 0, 0, 20);
        break;
      case 9:
        v9 = set_rgba(0x9696FFFF, t->at<u16>(274));
        v18 = t->at<s16>(272) ^ 0x80000000;
        disp_sprite3d3( t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 0, (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v18)) ^ 0x80000000)) * t->at<f32>(56)) / 200.0f), 0.4f, 0xFFu, 0xFFu, 0, v9, 20);
        break;
      case 0xA:
        v10 = set_rgba(0x969696C8, t->at<u16>(274));
        v19 = t->at<s16>(272) ^ 0x80000000;
        disp_sprite3d3( t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), -2000, (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v19)) ^ 0x80000000)) * t->at<f32>(56)) / 200.0f), 0.7f, 0xFFu, 0xFFu, 0, v10, 20);
        break;
      case 0xB:
        v11 = set_rgba(0xFFFF80FF, t->at<u16>(274));
        v20 = t->at<s16>(272) ^ 0x80000000;
        disp_sprite3d3( t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), -2000, (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v20)) ^ 0x80000000)) * t->at<f32>(56)) / 200.0f), 1.0f, v11, 0, 0, 0, 20);
        break;
      case 0xC:
        v12 = set_rgba(0xFFFFu, t->at<u16>(274));
        v21 = t->at<s16>(272) ^ 0x80000000;
        disp_sprite3d3( t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 0, (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v21)) ^ 0x80000000)) * t->at<f32>(56)) / 200.0f), 1.0f, v12, 0, 0, 0, 20);
        break;
      case 0xD:
        v13 = set_rgba(0xFFFFFFFF, t->at<u16>(274));
        v22 = t->at<s16>(272) ^ 0x80000000;
        disp_sprite3d3( t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 0, (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v22)) ^ 0x80000000)) * t->at<f32>(56)) / 200.0f), 1.0f, v13, 0, 0, 0, 20);
        break;
      default:
        return;
    }
  }
  return;
}

// 80160A20 efc_circle04_move__FP7task_st
void efc_circle04_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    u32 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;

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
      t->at<u16>(496) = P(get_set_no(P((gc<u8>(0x80373008))), t->at<u16>(40)));
      set_seq2(P(mem<u32>(gc<u8>(0x80373008) + 1 * (20 * t->at<s16>(496) + 8))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
  }
  if ( t->at<u8>(24) )
  {
    v3 = t->at<s16>(274);
    v4 = mem<u32>(gc<u8>(0x80373008) + 1 * (20 * t->at<s16>(496) + 4));
    v9 = ((100 - v3) * byte1(v4)) ^ 0x80000000;
    v8 = ((100 - v3) * hibyte(v4)) ^ 0x80000000;
    v5 = t->at<s16>(272) ^ 0x80000000;
    v7 = ((100 - v3) * byte2(v4)) ^ 0x80000000;
    v6 = ((100 - v3) * (u8)v4) ^ 0x80000000;
    return disp_sprite3d3( t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 0, (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)) * t->at<f32>(56)) / 100.0f), 1.0f, (u8)(s32)(f32)((f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) / 100.0f) | ((s32)(f32)((f32)((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000)) / 100.0f) << 8) & 0xFF00 | ((s32)(f32)((f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)) / 100.0f) << 24) | ((s32)(f32)((f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)) / 100.0f) << 16) & 0xFF0000, 0xFFu, 0, 0, 20);
  }
  return;
}

// 80160C24 efc_circle03_move__FP7task_st
void efc_circle03_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    u32* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    u32 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    f64 v16 = 0;
    f64 v17 = 0;
    f64 v18 = 0;
    f64 v19 = 0;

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
      t->at<u16>(496) = P(get_set_no(P((gc<u8>(0x80373008))), t->at<u16>(40)));
      set_seq2(P(mem<u32>(gc<u8>(0x80373008) + 1 * (20 * t->at<s16>(496) + 8))), P(&t->at<u8>(260)));
      unit_matrix(P(&t->at<u8>(136)));
      if ( t->at<u16>(40) == 622 )
      {
        v4 = P(t->at<u32>(184));
        v5 = mem<u32>(v4 + (1));
        t->at<u32>(136) = P(mem<u32>(v4));
        t->at<u32>(140) = P(v5);
        v6 = mem<u32>(v4 + (3));
        t->at<u32>(144) = P(mem<u32>(v4 + (2)));
        t->at<u32>(148) = P(v6);
        v7 = mem<u32>(v4 + (5));
        t->at<u32>(152) = P(mem<u32>(v4 + (4)));
        t->at<u32>(156) = P(v7);
        v8 = mem<u32>(v4 + (7));
        t->at<u32>(160) = P(mem<u32>(v4 + (6)));
        t->at<u32>(164) = P(v8);
        v9 = mem<u32>(v4 + (9));
        t->at<u32>(168) = P(mem<u32>(v4 + (8)));
        t->at<u32>(172) = P(v9);
        v10 = mem<u32>(v4 + (11));
        t->at<u32>(176) = P(mem<u32>(v4 + (10)));
        t->at<u32>(180) = P(v10);
      }
      else
      {
        v3 = -10.0f;
        t->at<f32>(148) = mem<f32>(t->at<u32>(184) + 12);
        t->at<f32>(164) = v3;
        t->at<f32>(180) = mem<f32>(t->at<u32>(184) + 44);
      }
      ++t->at<u8>(24);
    }
  }
  if ( t->at<u8>(24) )
  {
    unit_matrix(P(&t->at<u8>(88)));
    v13 = (t->at<s16>(276) << 16) ^ 0x80000000;
    rot_x_matrix((s32)(((f64)(s32)(((u32)(s64)(v13)) ^ 0x80000000)) / 360.0), P(&t->at<u8>(88)));
    v14 = (t->at<s16>(278) << 16) ^ 0x80000000;
    rot_y_matrix((s32)(((f64)(s32)(((u32)(s64)(v14)) ^ 0x80000000)) / 360.0), P(&t->at<u8>(88)));
    v15 = t->at<s16>(272) ^ 0x80000000;
    scale_matrix( (f32)((f32)((f64)(s32)(((u32)(s64)(v15)) ^ 0x80000000)) / 100.0f), (f32)((f32)((f64)(s32)(((u32)(s64)(v15)) ^ 0x80000000)) / 100.0f), (f32)((f32)((f64)(s32)(((u32)(s64)(v15)) ^ 0x80000000)) / 100.0f), P(&t->at<u8>(88)));
    trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
    scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
    mul_matrix(P(&t->at<u8>(136)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
    v11 = t->at<s16>(274);
    v12 = mem<u32>(gc<u8>(0x80373008) + 1 * (20 * t->at<s16>(496) + 4));
    v19 = ((100 - v11) * byte1(v12)) ^ 0x80000000;
    v18 = ((100 - v11) * hibyte(v12)) ^ 0x80000000;
    v17 = ((100 - v11) * byte2(v12)) ^ 0x80000000;
    v16 = ((100 - v11) * (u8)v12) ^ 0x80000000;
    return disp_free_circle( P(&t->at<u8>(88)), 1.0f, (u8)(s32)(f32)((f32)((f64)(s32)(((u32)(s64)(v16)) ^ 0x80000000)) / 100.0f) | ((s32)(f32)((f32)((f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000)) / 100.0f) << 8) & 0xFF00 | ((s32)(f32)((f32)((f64)(s32)(((u32)(s64)(v18)) ^ 0x80000000)) / 100.0f) << 24) | ((s32)(f32)((f32)((f64)(s32)(((u32)(s64)(v19)) ^ 0x80000000)) / 100.0f) << 16) & 0xFF0000, 0xFFu, 0, 0, 20);
  }
  return;
}

// 80160F8C efc_circle01_move__FP7task_st
void efc_circle01_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    u32 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;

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
      t->at<u16>(496) = P(get_set_no(P((gc<u8>(0x80373008))), t->at<u16>(40)));
      set_seq2(P(mem<u32>(gc<u8>(0x80373008) + 1 * (20 * t->at<s16>(496) + 8))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
  }
  if ( t->at<u8>(24) )
  {
    if ( t->at<u16>(270) == 3 )
    {
      v3 = t->at<s16>(274);
      v4 = mem<u32>(gc<u8>(0x80373008) + 1 * (20 * t->at<s16>(496) + 4));
      v9 = ((100 - v3) * byte1(v4)) ^ 0x80000000;
      v8 = ((100 - v3) * hibyte(v4)) ^ 0x80000000;
      v5 = t->at<s16>(272) ^ 0x80000000;
      v7 = ((100 - v3) * byte2(v4)) ^ 0x80000000;
      v6 = ((100 - v3) * (u8)v4) ^ 0x80000000;
      return disp_sprite3d3( t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), -1000, (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)) * t->at<f32>(56)) / 100.0f), 1.0f, (u8)(s32)(f32)((f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) / 100.0f) | ((s32)(f32)((f32)((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000)) / 100.0f) << 8) & 0xFF00 | ((s32)(f32)((f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)) / 100.0f) << 24) | ((s32)(f32)((f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)) / 100.0f) << 16) & 0xFF0000, 0xFFu, 0, 0, 20);
    }
  }
  return;
}

// 801611A0 efc_circle00_move__FP7task_st
void efc_circle00_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    u32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      do_seq(P(&t->at<u8>(260)));
      if ( t->at<u16>(266) )
        return kill_task(P(t));
    }
    else if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((gc<u8>(0x80373008))), t->at<u16>(40)));
      set_seq(P(mem<u32>(gc<u8>(0x80373008) + 1 * (20 * t->at<s16>(496) + 8))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
  }
  if ( t->at<u8>(24) )
  {
    v3 = t->at<s16>(274);
    if ( v3 == 6 )
    {
      v7 = t->at<s16>(272);
      v10 = (16 * (100 - v7)) ^ 0x80000000;
      v13 = ((100 - v7) << 6) ^ 0x80000000;
      v14 = t->at<s16>(270) ^ 0x80000000;
      v8 = (s32)(f32)((f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)) / 100.0f);
      return disp_sprite3d3( t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 0, (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v14)) ^ 0x80000000)) * t->at<f32>(56)) / 200.0f), 1.0f, 0xFFu, ((s32)(f32)((f32)((f64)(s32)(((u32)(s64)(v13)) ^ 0x80000000)) / 100.0f) << 8) & 0xFF00 | (v8 << 24) | (v8 << 16) & 0xFF0000 | 0xFF, 0, 0, 20);
    }
    else if ( v3 < 6 && !t->at<u16>(274) )
    {
      v4 = t->at<s16>(272);
      v9 = (255 * (100 - v4)) ^ 0x80000000;
      v12 = (16 * (100 - v4)) ^ 0x80000000;
      v11 = t->at<s16>(270) ^ 0x80000000;
      v5 = (s32)(f32)((f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)) / 100.0f);
      v6 = (v5 << 8) & 0xFF00 | (v5 << 24) | (v5 << 16) & 0xFF0000 | 0xFF;
      return disp_sprite3d3( t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 0, (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v11)) ^ 0x80000000)) * t->at<f32>(56)) / 200.0f), 0.8f, v6, v6, ((s32)(f32)((f32)((f64)(s32)(((u32)(s64)(v12)) ^ 0x80000000)) / 100.0f) << 8) & 0xFF00 | (v5 << 24) | (v5 << 16) & 0xFF0000 | 0xFF, 0xFFu, 20);
    }
  }
  return;
}

// 8016141C eparts073_move__FP7task_st
void eparts073_move(task_st* t) {
    s32 result = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      do_seq(P(&t->at<u8>(260)));
      if ( t->at<u16>(266) )
        return kill_task(P(t));
    }
    else if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803732A8))), t->at<u16>(40)));
      set_seq(P(mem<u32>((u32)((gc<u8>(0x803732A8))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
  }
  if ( t->at<u8>(24) )
    return disp_panel( 0, 0, 640, 448, t->at<s16>(276) | (t->at<s16>(274) << 8) | (t->at<s16>(270) << 24) | (t->at<s16>(272) << 16), 18, 1);
  return;
}

// 8016152C hahen00__FP7task_st
void hahen00(task_st* t) {
    alignas(8) u8 frame_[2528] = {};  // original stack layout
    f32& v23 = *reinterpret_cast<f32*>(frame_ + 16);
    f32& v24 = *reinterpret_cast<f32*>(frame_ + 20);
    f32& v25 = *reinterpret_cast<f32*>(frame_ + 24);
    MATRIX (&v26)[52] = *reinterpret_cast<MATRIX (*)[52]>(frame_ + 28);
    f64& v27 = *reinterpret_cast<f64*>(frame_ + 80);
    f64& v28 = *reinterpret_cast<f64*>(frame_ + 88);
    f64& v29 = *reinterpret_cast<f64*>(frame_ + 96);
    s32& v31 = *reinterpret_cast<s32*>(frame_ + 108);
    f64& v32 = *reinterpret_cast<f64*>(frame_ + 112);
    s32 v2 = 0;
    u32 v3 = 0;
    u8* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    f64 v8 = 0;
    s32 v9 = 0;
    f64 v10 = 0;
    s16 v11 = 0;
    s16 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    u64 v18 = 0;
    u64 v19 = 0;
    s32 v20 = 0;
    s32 result = 0;
    s32 v22 = 0;

  v2 = 0;
  v3 = P(&t->at<u8>(24));
  v4 = P(&t->at<u8>(24));
  v5 = t->at<u32>(56);
  while ( 1 )
  {
    v20 = at<u32>(v3, 16);
    if ( v2 >= v20 )
      break;
    if ( !g_pauseCount )
    {
      v6 = at<s16>(v4, 62);
      if ( v6 == 1 )
      {
        v23 = 0.0f;
        v24 = at<f32>(v4, 48);
        v25 = mem<f32>(v5 + 28 * at<s16>(v4, 52) + 24);
        unit_matrix(P(v26));
        v9 = at<s16>(v4, 66);
        v28 = (v9 << 16) ^ 0x80000000;
        v27 = (s32)(((f64)(s32)(((u32)(s64)(v28)) ^ 0x80000000)) / 360.0);
        rot_y_matrix((s16)(u16)(s64)(v27), P(v26));
        rot_vect(P((u8*)&v23), P((u8*)&v23), P(v26));
        at<f32>(v4, 36) = at<f32>(v4, 36) + v23;
        at<f32>(v4, 40) = at<f32>(v4, 40) + at<f32>(v4, 48);
        at<f32>(v4, 44) = at<f32>(v4, 44) + v25;
        at<u16>(v4, 56) += at<u16>(v4, 60);
        at<u16>(v4, 54) += at<u16>(v4, 58);
        if ( at<f32>(v3, 24) > (f64)at<f32>(v4, 40) )
        {
          v11 = at<u16>(v4, 64) - 12;
          at<u16>(v4, 64) = P(v11);
          if ( v11 <= 0 )
          {
            at<u16>(v4, 64) = 0;
            at<u16>(v4, 62) = -1;
          }
        }
        else
        {
          at<f32>(v4, 40) = at<f32>(v3, 24);
          v10 = 0.5f;
          at<f32>(v4, 48) = at<f32>(v4, 48) * -1.0f;
          at<f32>(v4, 48) = at<f32>(v4, 48) * (f32)v10;
          ++at<u16>(v4, 62);
        }
        at<f32>(v4, 48) = at<f32>(v4, 48) + mem<f32>(v5 + 28 * at<s16>(v4, 52) + 28);
      }
      else if ( v6 >= 1 )
      {
        if ( v6 < 3 )
        {
          v12 = at<u16>(v4, 64) - 12;
          at<u16>(v4, 64) = P(v12);
          if ( v12 <= 0 )
          {
            at<u16>(v4, 64) = 0;
            at<u16>(v4, 62) = -1;
          }
        }
      }
      else if ( v6 >= 0 )
      {
        v23 = 0.0f;
        v24 = at<f32>(v4, 48);
        v25 = mem<f32>(v5 + 28 * at<s16>(v4, 52) + 24);
        unit_matrix(P(v26));
        v7 = at<s16>(v4, 66);
        v27 = (v7 << 16) ^ 0x80000000;
        v28 = (s32)(((f64)(s32)(((u32)(s64)(v27)) ^ 0x80000000)) / 360.0);
        rot_y_matrix((s16)(u16)(s64)(v28), P(v26));
        rot_vect(P((u8*)&v23), P((u8*)&v23), P(v26));
        at<f32>(v4, 36) = at<f32>(v4, 36) + v23;
        at<f32>(v4, 40) = at<f32>(v4, 40) + at<f32>(v4, 48);
        at<f32>(v4, 44) = at<f32>(v4, 44) + v25;
        at<u16>(v4, 56) += at<u16>(v4, 60);
        at<u16>(v4, 54) += at<u16>(v4, 58);
        if ( at<f32>(v3, 24) <= (f64)at<f32>(v4, 40) )
        {
          at<f32>(v4, 40) = at<f32>(v3, 24);
          v8 = 0.5f;
          at<f32>(v4, 48) = at<f32>(v4, 48) * -1.0f;
          at<f32>(v4, 48) = at<f32>(v4, 48) * (f32)v8;
          ++at<u16>(v4, 62);
        }
        at<f32>(v4, 48) = at<f32>(v4, 48) + mem<f32>(v5 + 28 * at<s16>(v4, 52) + 28);
      }
    }
    if ( at<s16>(v4, 62) != -1 )
    {
      unit_matrix(P(v4 + 68));
      v13 = at<s16>(v4, 54);
      v28 = (v13 << 16) ^ 0x80000000;
      v27 = (s32)(((f64)(s32)(((u32)(s64)(v28)) ^ 0x80000000)) / 360.0);
      rot_x_matrix((s16)(u16)(s64)(v27), P(v4 + 68));
      v14 = at<s16>(v4, 56);
      v29 = (v14 << 16) ^ 0x80000000;
      v31 = (s32)(((f64)(s32)(((u32)(s64)(v29)) ^ 0x80000000)) / 360.0);
      rot_y_matrix(v31, P(v4 + 68));
      v15 = at<s16>(v4, 52);
      v32 = mem<s16>(v5 + 28 * v15 + 16) ^ 0x80000000;
      scale_matrix( (f32)((f32)((f64)(s32)(((u32)(s64)(v32)) ^ 0x80000000)) / 100.0f), (f32)((f32)((f64)(s32)(((u32)(s64)(v32)) ^ 0x80000000)) / 100.0f), (f32)((f32)((f64)(s32)(((u32)(s64)(v32)) ^ 0x80000000)) / 100.0f), P(v4 + 68));
      trans_matrix(at<f32>(v4, 36), at<f32>(v4, 40), at<f32>(v4, 44), P(v4 + 68));
      v16 = v5 + 28 * at<s16>(v4, 52);
      v17 = mem<s16>(v16 + 8);
      if ( (u16)v17 )
      {
        if ( v17 == 1 )
        {
          v19 = name2id(P(mem<u32>(v16 + 4)));
          disp_mdl2( P(v4 + 68), v19, at<s16>(v4, 64) | at<u32>(v3, 28) & 0xFFFFFF00, 4, 18, 0, 0.0f, 0.0f, 0);
        }
      }
      else
      {
        v18 = name2id(P(mem<u32>(v16 + 4)));
        disp_obj( P(v4 + 68), v18, at<s16>(v4, 64) | (u16)((u8)byte2(at<u32>(v3, 28)) << 8) | at<u32>(v3, 28) & 0xFFFF0000, 18, 12);
      }
    }
    v4 += 80;
    ++v2;
  }
  result = (s32)v3;
  v22 = at<u32>(v3, 16);
  if ( v20 <= 0 )
    return kill_task(P(t));
  while ( mem<s16>(result + 62) == -1 )
  {
    result += 80;
    if ( !--v22 )
      return kill_task(P(t));
  }
  return;
}

// 80161A28 make_hahen__FiP10HAHEN_INFOffffUlP7task_st
f32 make_hahen(s32 a1, u8* a2, f64 a3, f64 a4, f64 a5, f64 a6, u32 a7, task_st* t) {
    s32 v8 = 0;
    f64 v14 = 0;
    s32 i = 0;
    u8* task__FPFP7task_st_vP7task_stUl = nullptr;
    s32 v25 = 0;
    u8* v26 = nullptr;
    f64 v33 = 0;
    f64 v34 = 0;
    f64 v35 = 0;
    f64 v36 = 0;
    f64 v37 = 0;
    f64 v38 = 0;

  v14 = a3;
  for ( i = 0; i < (s32)(mem<u32>(a2)); ++i )
  {
    if ( i == 5 * (i / 5) )
    {
      task__FPFP7task_st_vP7task_stUl = P((u8*)make_task( hahen00, P(t), 0x24290001u));
      v8 = P(task__FPFP7task_st_vP7task_stUl + 24);
      if ( mem<u32>(a2) - i < 5 )
        mem<u32>(task__FPFP7task_st_vP7task_stUl + 40) = P(mem<u32>(a2) % 5);
      else
        mem<u32>(task__FPFP7task_st_vP7task_stUl + 40) = 5;
      mem<u32>(task__FPFP7task_st_vP7task_stUl + 56) = P(a2);
      mem<u32>(task__FPFP7task_st_vP7task_stUl + 52) = P(a7);
      mem<f32>(task__FPFP7task_st_vP7task_stUl + 48) = a6;
      mem<u32>(task__FPFP7task_st_vP7task_stUl + 44) = P(a1);
    }
    v25 = v8 + 80 * (i % 5);
    mem<u16>(v25 + 62) = 0;
    mem<u16>(v25 + 64) = 255;
    v26 = P(&a2[28 * (s16)i]);
    v33 = at<s16>(v26, 10) ^ 0x80000000;
    mem<f32>(v25 + 36) = (f32)v14 + (f32)((f64)(s32)(((u32)(s64)(v33)) ^ 0x80000000));
    v34 = at<s16>(v26, 12) ^ 0x80000000;
    mem<f32>(v25 + 40) = (f32)a4 + (f32)((f64)(s32)(((u32)(s64)(v34)) ^ 0x80000000));
    v35 = at<s16>(v26, 14) ^ 0x80000000;
    mem<f32>(v25 + 44) = (f32)a5 + (f32)((f64)(s32)(((u32)(s64)(v35)) ^ 0x80000000));
    mem<f32>(v25 + 48) = at<f32>(v26, 20);
    mem<u16>(v25 + 66) = P(at<u16>(v26, 18) + rnd(10));
    mem<u16>(v25 + 52) = P(i);
    mem<u16>(v25 + 56) = 0;
    mem<u16>(v25 + 54) = 0;
    if ( mem<u32>(v8 + 20) == 1 )
    {
      v36 = rnd(20) ^ 0x80000000;
      a3 = (f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v36)) ^ 0x80000000)) / 100.0f));
      { const u32 mw_ = static_cast<u32>(P((u16)(s32)(a3 / 360.0))); mem<u16>(v25 + 58) = static_cast<u16>(mw_ >> 16); mem<u16>(v25 + 60) = static_cast<u16>(mw_ >> 0); }
    }
    else
    {
      if ( (game_rand() & 1) != 0 )
      {
        v37 = rnd(10) ^ 0x80000000;
        mem<u16>(v25 + 60) = P((s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v37)) ^ 0x80000000)) / 100.0f)) / 360.0));
        a3 = (f32)(65536.0f * (f32)((f32)((f64)(s32)(rnd(5))) / 100.0f));
      }
      else
      {
        v38 = rnd(5) ^ 0x80000000;
        mem<u16>(v25 + 60) = P((s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v38)) ^ 0x80000000)) / 100.0f)) / 360.0));
        a3 = (f32)(65536.0f * (f32)((f32)((f64)(s32)(rnd(10))) / 100.0f));
      }
      mem<u16>(v25 + 58) = P((s32)(a3 / 360.0));
    }
  }
  return reinterpret_cast<f32*>(&a3)[1];
}

// 80161DC4 make_lparts__FsP11LPARTS_INFOP7task_st
s32 make_lparts(s16 a1_in, u8* a2, task_st* t) {
    s32 a1 = a1_in;  // the register is reused as a word
    u8* task__FPFP7task_st_vP7task_stUl = nullptr;
    s32 v5 = 0;
    f64 v6 = 0;
    u32 v7 = 0;
    s32 result = 0;

  if ( a1 == 2558 )
  {
    mem<u32>(&a1) = make_task(lparts002, P(t), 0x24290000u);
    if ( at<u16>(a2, 16) )
    {
      mem<u32>(a1 + 128) = P(at<u32>(a2, 24));
      mem<u32>(a1 + 132) = P(at<u32>(a2, 24) - (9600 * at<s16>(a2, 16) + 1632));
      mem<u32>(a1 + 136) = P(at<u32>(a2, 24) - (9600 * at<s16>(a2, 16) + 816));
    }
    else
    {
      mem<u32>(a1 + 132) = P(at<u32>(a2, 24));
      mem<u32>(a1 + 136) = P(at<u32>(a2, 24) + 816);
      mem<u32>(a1 + 128) = P(at<u32>(a2, 24) + 1632);
    }
    mem<u16>(a1 + 30) = P(((u32)(s32)(f32)(mem<f32>(mem<u32>(a2 + 8)) / 200.0f) >> 16) + 1);
    if ( mem<s16>(a1 + 30) > 50 )
      mem<u16>(a1 + 30) = 50;
    mem<u16>(a1 + 140) = P(mem<u16>(a2));
    mem<u32>(a1 + 144) = P(at<u32>(a2, 4));
    mem<u32>(a1 + 148) = P(at<u32>(a2, 8));
    mem<u16>(a1 + 152) = P(at<u16>(a2, 12));
    mem<u16>(a1 + 154) = P(at<u16>(a2, 14));
    mem<u16>(a1 + 156) = P(at<u16>(a2, 16));
    mem<u16>(a1 + 158) = P(at<u16>(a2, 18));
    mem<u32>(a1 + 160) = P(at<u32>(a2, 20));
    mem<u32>(a1 + 164) = P(at<u32>(a2, 24));
    mem<u32>(a1 + 168) = P(at<u32>(a2, 28));
    mem<u16>(a1 + 24) = 0;
    mem<u16>(a1 + 26) = P((at<u16>(a2, 16) & 1 ^ ((u32)at<s16>(a2, 16) >> 31)) - ((u32)at<s16>(a2, 16) >> 31));
    mem<u16>(a1 + 28) = 0;
  }
  else if ( a1 >= 2558 )
  {
    if ( a1 < 2560 )
    {
      mem<u32>(&a1) = make_task(lparts003, P(t), 0x24290000u);
      mem<u16>(a1 + 112) = P(mem<u16>(a2));
      mem<u32>(a1 + 116) = P(at<u32>(a2, 4));
      mem<u32>(a1 + 120) = P(at<u32>(a2, 8));
      mem<u16>(a1 + 124) = P(at<u16>(a2, 12));
      mem<u16>(a1 + 126) = P(at<u16>(a2, 14));
      mem<u16>(a1 + 128) = P(at<u16>(a2, 16));
      mem<u16>(a1 + 130) = P(at<u16>(a2, 18));
      mem<u32>(a1 + 132) = P(at<u32>(a2, 20));
      mem<u32>(a1 + 136) = P(at<u32>(a2, 24));
      mem<u32>(a1 + 140) = P(at<u32>(a2, 28));
      mem<u32>(a1 + 104) = P(at<u32>(a2, 24));
      mem<u16>(a1 + 24) = 0;
    }
  }
  else if ( a1 == 2556 )
  {
    mem<u32>(&a1) = make_task(lparts000, P(t), 0x24290000u);
    mem<u16>(a1 + 108) = P(mem<u16>(a2));
    mem<u32>(a1 + 112) = P(at<u32>(a2, 4));
    mem<u32>(a1 + 116) = P(at<u32>(a2, 8));
    mem<u16>(a1 + 120) = P(at<u16>(a2, 12));
    mem<u16>(a1 + 122) = P(at<u16>(a2, 14));
    mem<u16>(a1 + 124) = P(at<u16>(a2, 16));
    mem<u16>(a1 + 126) = P(at<u16>(a2, 18));
    mem<u32>(a1 + 128) = P(at<u32>(a2, 20));
    mem<u32>(a1 + 132) = P(at<u32>(a2, 24));
    mem<u32>(a1 + 136) = P(at<u32>(a2, 28));
    mem<u32>(a1 + 104) = P(at<u32>(a2, 24));
    mem<u16>(a1 + 24) = 0;
    mem<u16>(a1 + 26) = 0;
  }
  else if ( a1 >= 2556 )
  {
    task__FPFP7task_st_vP7task_stUl = P((u8*)make_task( lparts001, P(t), 0x24290000u));
    v5 = P(task__FPFP7task_st_vP7task_stUl);
    if ( at<u16>(a2, 16) )
    {
      mem<u32>(task__FPFP7task_st_vP7task_stUl + 84) = P(at<u32>(a2, 24));
      mem<u32>(task__FPFP7task_st_vP7task_stUl + 88) = P(at<u32>(a2, 24) - (19200 * at<s16>(a2, 16) + 3232));
      mem<u32>(task__FPFP7task_st_vP7task_stUl + 92) = P(at<u32>(a2, 24) - (19200 * at<s16>(a2, 16) + 1616));
    }
    else
    {
      mem<u32>(task__FPFP7task_st_vP7task_stUl + 88) = P(at<u32>(a2, 24));
      mem<u32>(task__FPFP7task_st_vP7task_stUl + 92) = P(at<u32>(a2, 24) + 1616);
      mem<u32>(task__FPFP7task_st_vP7task_stUl + 84) = P(at<u32>(a2, 24) + 3232);
    }
    v6 = 600.0f;
    mem<u16>(task__FPFP7task_st_vP7task_stUl + 32) = P((s32)(f32)(1.0f + (f32)(mem<f32>(mem<u32>(a2 + 8)) / 200.0f)));
    mem<u16>(task__FPFP7task_st_vP7task_stUl + 34) = P((s32)(f32)(mem<f32>(mem<u32>(a2 + 8)) / (f32)v6));
    if ( mem<s16>(task__FPFP7task_st_vP7task_stUl + 32) > 100 )
    {
      mem<u16>(task__FPFP7task_st_vP7task_stUl + 32) = 100;
      mem<u16>(task__FPFP7task_st_vP7task_stUl + 34) = P(mem<s16>(task__FPFP7task_st_vP7task_stUl + 32) / 3);
    }
    mem<u16>(task__FPFP7task_st_vP7task_stUl + 96) = P(mem<u16>(a2));
    mem<u32>(task__FPFP7task_st_vP7task_stUl + 100) = P(at<u32>(a2, 4));
    mem<u32>(task__FPFP7task_st_vP7task_stUl + 104) = P(at<u32>(a2, 8));
    mem<u16>(task__FPFP7task_st_vP7task_stUl + 108) = P(at<u16>(a2, 12));
    mem<u16>(task__FPFP7task_st_vP7task_stUl + 110) = P(at<u16>(a2, 14));
    mem<u16>(task__FPFP7task_st_vP7task_stUl + 112) = P(at<u16>(a2, 16));
    mem<u16>(task__FPFP7task_st_vP7task_stUl + 114) = P(at<u16>(a2, 18));
    mem<u32>(task__FPFP7task_st_vP7task_stUl + 116) = P(at<u32>(a2, 20));
    mem<u32>(task__FPFP7task_st_vP7task_stUl + 120) = P(at<u32>(a2, 24));
    mem<u32>(task__FPFP7task_st_vP7task_stUl + 124) = P(at<u32>(a2, 28));
    mem<u16>(task__FPFP7task_st_vP7task_stUl + 24) = 0;
    v7 = game_rand();
    mem<u32>(&a1) = (v7 & 1 ^ (v7 >> 31)) - (v7 >> 31);
    mem<u16>(v5 + 26) = P(a1);
    mem<u16>(v5 + 28) = 0;
  }
  result = set_loword(result, a1);
  return result;
}

// 801621B0 eparts508_move__FP7task_st
void eparts508_move(task_st* t) {
    alignas(8) u8 frame_[32] = {};  // original stack layout
    f32& v5 = *reinterpret_cast<f32*>(frame_ + 8);
    f32& v6 = *reinterpret_cast<f32*>(frame_ + 12);
    f32& v7 = *reinterpret_cast<f32*>(frame_ + 16);
    s32 v2 = 0;
    s8 v3 = 0;
    s32 result = 0;

  if ( !mem<u32>(t->at<u32>(12) + 16) )
    t->at<u8>(24) = 10;
  if ( !g_pauseCount )
  {
    v2 = (s8)t->at<u8>(24);
    if ( v2 == 1 )
    {
      set_vector3d(P((u8*)&v5), 0.0f, 0.0f, 0.0f);
      rot_trans_vect(P((u8*)&v5), P((u8*)&v5), P(t->at<u32>(184)));
      t->at<f32>(216) = t->at<f32>(44);
      t->at<f32>(220) = t->at<f32>(48);
      t->at<f32>(224) = t->at<f32>(52);
      t->at<u32>(228) = 128;
      t->at<f32>(232) = v5;
      t->at<f32>(236) = v6;
      t->at<f32>(240) = v7;
      t->at<u32>(244) = 128;
    }
    else if ( v2 >= 1 )
    {
      if ( v2 == 10 )
      {
        v3 = t->at<u8>(28);
        t->at<u8>(28) = P(v3 + 1);
        if ( v3 >= 60 )
          return kill_task(P(t));
      }
    }
    else if ( v2 >= 0 )
    {
      unit_matrix(P(&t->at<u8>(88)));
      set_vector3d(P((u8*)&v5), 0.0f, 0.0f, 0.0f);
      rot_trans_vect(P((u8*)&v5), P((u8*)&v5), P(t->at<u32>(184)));
      t->at<f32>(44) = v5;
      t->at<f32>(48) = v6;
      t->at<f32>(52) = v7;
      t->at<u8>(28) = 0;
      ++t->at<u8>(24);
    }
  }
  result = t->at<u8>(25) + 1;
  t->at<u8>(25) = P(result);
  if ( (s8)result > 1 )
    return disp_free_polyline(P(&t->at<u8>(216)), 1, P(&t->at<u8>(88)), 2, 7, 17);
  return;
}

// 80162348 eparts505_move__FP7task_st
void eparts505_move(task_st* t) {
    alignas(8) u8 frame_[192] = {};  // original stack layout
    f32 (&v35)[4] = *reinterpret_cast<f32 (*)[4]>(frame_ + 8);
    s64& v36 = *reinterpret_cast<s64*>(frame_ + 24);
    s64& v37 = *reinterpret_cast<s64*>(frame_ + 32);
    s32& v39 = *reinterpret_cast<s32*>(frame_ + 44);
    f64& v40 = *reinterpret_cast<f64*>(frame_ + 48);
    f64& v41 = *reinterpret_cast<f64*>(frame_ + 56);
    f64& v42 = *reinterpret_cast<f64*>(frame_ + 64);
    f64 v8 = 0;
    s32 v9 = 0;
    u32* v10 = nullptr;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 result = 0;
    u32 v14 = 0;
    f32* v15 = nullptr;
    f64 v16 = 0;
    f64 v18 = 0;
    f64 v19 = 0;
    s32 v20 = 0;
    f64 v21 = 0;
    s32 v22 = 0;
    f64 v23 = 0;
    s32 v24 = 0;
    f64 v25 = 0;
    f64 v26 = 0;
    f64 v27 = 0;
    s16 v28 = 0;

  v36 = (u32)(t->at<s16>(272) ^ 0x80000000);
  v8 = (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v36)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56));
  if ( !g_pauseCount )
  {
    v9 = (s8)t->at<u8>(24);
    if ( v9 == 2 )
    {
      set_seq2(P((gc<u8>(0x803747A0))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
      goto LABEL_17;
    }
    if ( v9 < 2 )
    {
      if ( t->at<u8>(24) )
      {
        if ( v9 < 0 )
          goto LABEL_17;
      }
      else
      {
        v10 = P(t->at<u32>(200));
        t->at<u32>(332) = P(mem<u32>(v10));
        t->at<u32>(336) = P(mem<u32>(v10 + (1)));
        t->at<u32>(200) = P(mem<u32>(v10 + (2)));
        set_seq2(P((gc<u8>(0x80374760))), P(&t->at<u8>(260)));
        ++t->at<u8>(24);
      }
      v11 = rnd(10);
      v12 = t->at<s16>(266);
      v36 = (u32)((t->at<s16>(272) + v11) ^ 0x80000000);
      v8 = (f32)(t->at<f32>(56) * (f32)((f32)((f64)(s32)(((u32)(s64)(v36)) ^ 0x80000000)) / 100.0f));
      if ( !v12 )
        do_seq2(P(&t->at<u8>(260)));
      if ( !mem<u32>(t->at<u32>(12) + 16) )
        ++t->at<u8>(24);
      goto LABEL_17;
    }
    if ( v9 < 4 )
    {
      do_seq2(P(&t->at<u8>(260)));
      if ( t->at<u16>(266) )
      {
        kill_task(P(t));
        goto LABEL_20;
      }
    }
  }
LABEL_17:
  result = set_rgba(mem<s32>(gc<u8>(0x8037C460) + 4 * (t->at<u32>(332))), t->at<u16>(274));
  v14 = result;
  if ( t->at<u8>(24) )
  {
    v15 = P(t->at<u32>(200));
    v16 = 0.0f;
    t->at<f32>(216) = mem<f32>(v15);
    t->at<f32>(220) = mem<f32>(v15 + (1));
    t->at<f32>(224) = mem<f32>(v15 + (2));
    set_vector3d(P((u8*)v35), v16, v16, v16);
    rot_trans_vect(P((u8*)v35), P((u8*)v35), P(t->at<u32>(184)));
    v18 = 100.0f;
    v19 = 360.0;
    v20 = 0;
    v21 = 40.0f;
    v22 = 0;
    do
    {
      v36 = (100 - v22) ^ 0x80000000;
      v23 = (f32)((f32)((f32)v8 * (f32)((f64)(s32)(((u32)(s64)(v36)) ^ 0x80000000))) / (f32)v18);
      v24 = game_rand();
      v40 = v20 ^ 0x80000000;
      v25 = t->at<f32>(216);
      v26 = t->at<f32>(220);
      v27 = t->at<f32>(224);
      v28 = t->at<u32>(336);
      v41 = v20 ^ 0x80000000;
      v37 = (u32)(((v24 % 360) << 16) ^ 0x80000000);
      v42 = v20 ^ 0x80000000;
      v39 = (s32)(((f64)(s32)(((u32)(s64)(v37)) ^ 0x80000000)) / v19);
      disp_sprite3d2( (f32)ppc_fmadds((f32)v8, (f32)((f32)v21 * (f32)((f32)v25 * (f32)((f64)(s32)(((u32)(s64)(v40)) ^ 0x80000000)))), v35[0]), (f32)ppc_fmadds((f32)v8, (f32)((f32)v21 * (f32)((f32)v26 * (f32)((f64)(s32)(((u32)(s64)(v41)) ^ 0x80000000)))), v35[1]), (f32)ppc_fmadds((f32)v8, (f32)((f32)v21 * (f32)((f32)v27 * (f32)((f64)(s32)(((u32)(s64)(v42)) ^ 0x80000000)))), v35[2]), 0, v39, 6, v28, v23, v23, v14);
      ++v20;
      v22 += 20;
    }
    while ( v20 < 3 );
  }
LABEL_20:
  return;
}

// 801626C4 eparts503_move__FP7task_st
void eparts503_move(task_st* t) {
    s32 v2 = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    s32 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
  v2 = t->at<s16>(40);
  if ( v2 == 1056 )
  {
    if ( !t->at<u8>(24) )
    {
      v6 = 0.7f;
      t->at<u32>(332) = P((s32)mem<f32>(t->at<u32>(200)));
      t->at<f32>(60) = t->at<f32>(56);
      t->at<f32>(488) = v6;
      t->at<u32>(484) = 20;
      t->at<u32>(480) = 255;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = P(mem<s32>(gc<u8>(0x8037C460) + 4 * (t->at<u32>(332))));
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x803748E0)))); return; }
  }
  if ( v2 < 1056 )
  {
    if ( v2 != 1053 )
      return;
    if ( !t->at<u8>(24) )
    {
      t->at<u32>(192) = P(set_efc_loop(0, 0x80000000));
      v3 = 100.0f;
      v4 = 1.0f;
      t->at<u32>(332) = P((s32)mem<f32>(t->at<u32>(200)));
      t->at<u32>(336) = P((s32)(f32)((f32)v3 * t->at<f32>(56)));
      t->at<f32>(56) = v4;
      t->at<f32>(488) = v4;
      t->at<u32>(484) = 20;
      t->at<u32>(480) = P(mem<s32>(gc<u8>(0x8037C460) + 4 * (t->at<u32>(332))));
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = 255;
    }
    if ( t->at<u16>(270) )
    {
      v5 = game_rand();
      v9 = t->at<u32>(336) ^ 0x80000000;
      v10 = (v5 % 50) ^ 0x80000000;
      t->at<f32>(60) = (f32)((f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)) / 100.0f) * (f32)(0.5f + (f32)((f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)) / 100.0f));
    }
    else
    {
      v11 = t->at<u32>(336) ^ 0x80000000;
      t->at<f32>(60) = (f32)((f64)(s32)(((u32)(s64)(v11)) ^ 0x80000000)) / 100.0f;
    }
    if ( !mem<u32>(t->at<u32>(12) + 16) )
      return kill_task(P(t));
    { sp3d_type01_move(P(t), P((gc<u8>(0x803748E0)))); return; }
  }
  if ( v2 < 1058 )
  {
    if ( !t->at<u8>(24) )
    {
      v7 = 0.8f;
      t->at<u32>(332) = P((s32)mem<f32>(t->at<u32>(200)));
      t->at<f32>(60) = t->at<f32>(56);
      t->at<f32>(488) = v7;
      t->at<u32>(484) = 20;
      t->at<u32>(480) = 255;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = P(mem<s32>(gc<u8>(0x8037C460) + 4 * (t->at<u32>(332))));
    }
    { mdl_type04_move(P(t), P((gc<u8>(0x803748E0)))); return; }
  }
  return;
}

// 8016296C exec_lparts003__FP7task_st
void exec_lparts003(task_st* t) {
    s32 v18 = 0;
    s32 v19 = 0;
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
    s32 v34 = 0;
    f64 v35 = 0;
    f64 v36 = 0;
    f64 v37 = 0;
    s32 v38 = 0;
    f64 v39 = 0;
    s32 result = 0;
    f64 v56 = 0;
    f64 v57 = 0;
    f64 v58 = 0;
    f64 v59 = 0;
    f64 v60 = 0;
  v56 = t->at<s16>(130) ^ 0x80000000;
  v18 = 0;
  v19 = t->at<u32>(104);
  v20 = 65536.0f;
  v21 = 30.0f;
  v22 = 360.0;
  v23 = (f32)((f32)((f64)(s32)(((u32)(s64)(v56)) ^ 0x80000000)) / 100.0f);
  v24 = 0.0f;
  v25 = 0.5f;
  v26 = 0.575f;
  v27 = 0.375f;
  v28 = 0.25f;
  do
  {
    v57 = v18 ^ 0x80000000;
    v29 = get_sin((s32)((f32)((f32)v20 * (f32)((f32)v21 * (f32)((f64)(s32)(((u32)(s64)(v57)) ^ 0x80000000)))) / v22));
    v30 = (f32)((f32)v23 * (f32)((f32)((f64)(s32)((t->at<s16>(98) - game_rand() % 50))) * (f32)v29));
    v31 = get_cos((s32)((f32)((f32)v20 * (f32)((f32)v21 * (f32)((f64)(s32)(((u32)(s64)(v57)) ^ 0x80000000)))) / v22));
    v32 = (f32)((f32)v23 * (f32)((f32)((f64)(s32)((t->at<s16>(98) - game_rand() % 50))) * (f32)v31));
    v33 = (f32)((f32)v23 * (f32)((f64)(s32)((t->at<s16>(96) - game_rand() % 50))));
    v34 = (s32)(((f64)(s32)(((game_rand() % 360) << 16))) / v22);
    v35 = get_sin((s16)((u32)(v34) >> 16));
    v58 = (t->at<s16>(92) / 2) ^ 0x80000000;
    v36 = (f32)((f32)v23 * (f32)((f32)((f64)(s32)(((u32)(s64)(v58)) ^ 0x80000000)) * (f32)v35));
    v37 = get_cos(v34);
    v38 = t->at<s16>(112);
    v59 = (t->at<s16>(92) / 2) ^ 0x80000000;
    v39 = (f32)((f32)v23 * (f32)((f32)((f64)(s32)(((u32)(s64)(v59)) ^ 0x80000000)) * (f32)v37));
    if ( v38 == 2553 )
    {
      v33 = (f32)((f64)(s32)(rnd(45)));
    }
    else if ( v38 == 2552 )
    {
      v60 = -(game_rand() % 100 + 100) ^ 0x80000000;
      v33 = (f32)((f64)(s32)(((u32)(s64)(v60)) ^ 0x80000000));
    }
    mem<f32>(v19) = -v36;
    mem<f32>(v19 + 48) = (f32)-v36 + (f32)v30;
    mem<f32>(v19 + 4) = -v39;
    mem<f32>(v19 + 52) = (f32)-v39 + (f32)v32;
    mem<f32>(v19 + 8) = v24;
    mem<f32>(v19 + 56) = (f32)v24 + (f32)v33;
    mem<f32>(v19 + 16) = v25;
    mem<f32>(v19 + 64) = v26;
    mem<f32>(v19 + 20) = v27;
    mem<f32>(v19 + 68) = v27;
    mem<f32>(v19 + 24) = v36;
    mem<f32>(v19 + 72) = (f32)v36 + (f32)v30;
    mem<f32>(v19 + 28) = v39;
    mem<f32>(v19 + 76) = (f32)v39 + (f32)v32;
    mem<f32>(v19 + 32) = v24;
    mem<f32>(v19 + 80) = (f32)v24 + (f32)v33;
    mem<f32>(v19 + 40) = v25;
    mem<f32>(v19 + 88) = v26;
    mem<f32>(v19 + 44) = v28;
    mem<f32>(v19 + 92) = v28;
    mem<u32>(v19 + 12) = P(set_rgba(mem<s32>(gc<u8>(0x8037C460) + 4 * (t->at<u32>(132))), t->at<u16>(94)));
    ++v18;
    result = mem<u32>(v19 + 12);
    mem<u32>(v19 + 36) = P(result);
    mem<u32>(v19 + 60) = 0;
    mem<u32>(v19 + 84) = 0;
    v19 += 96;
  }
  while ( v18 < 12 );
  return;
}

// 80162DD0 lparts003__FP7task_st
void lparts003(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    u32* i = nullptr;
    u32* v5 = nullptr;
    s32 v6 = 0;
    s32 result = 0;
    u64 v8 = 0;

  v2 = 0;
  if ( g_pauseCount )
    goto LABEL_28;
  exec_lparts003(P(t));
  v3 = t->at<s16>(24);
  if ( v3 == 2 )
  {
    set_seq2(P((gc<u8>(0x80374730))), P(&t->at<u8>(80)));
    ++t->at<u16>(24);
    goto LABEL_28;
  }
  if ( v3 < 2 )
  {
    if ( t->at<u16>(24) )
    {
      if ( v3 < 0 )
        goto LABEL_28;
    }
    else
    {
      set_seq2(P((gc<u8>(0x803746F0))), P(&t->at<u8>(80)));
      for ( i = P((gc<u8>(0x80374BB0))); t->at<s16>(112) != mem<u32>(i); i += 4 )
        ++v2;
      if ( mem<s32>(gc<u8>(0x80374BB0) + 4 * (4 * v2 + 3)) )
        make_eparts( 1058, 0.0f, 0.0f, 0.0f, 1.0f, P(t->at<u32>(116)), nullptr, nullptr, P(t->at<u32>(12)));
      ++t->at<u16>(24);
    }
    if ( !t->at<u16>(86) )
      do_seq2(P(&t->at<u8>(80)));
    if ( !mem<u32>(t->at<u32>(12) + 16) )
      ++t->at<u16>(24);
    v5 = P((gc<u8>(0x80374BB0)));
    v6 = 0;
    while ( t->at<s16>(112) != mem<u32>(v5) )
    {
      v5 += 4;
      ++v6;
    }
    if ( mem<s32>(gc<u8>(0x80374BB0) + 4 * (4 * v6 + 3)) && !(game_rand() % 3) )
      make_particle( 2591, 0.0f, 0.0f, 0.0f, 1.0f, P(t->at<u32>(116)), nullptr, nullptr, P(t));
    goto LABEL_28;
  }
  if ( v3 < 4 )
  {
    do_seq2(P(&t->at<u8>(80)));
    if ( t->at<u16>(86) )
      return kill_task(P(t));
  }
LABEL_28:
  result = t->at<s16>(26);
  t->at<u16>(26) = P(result + 1);
  if ( result > 1 )
  {
    v8 = name2id("PTCL_00E");
    return disp_free_poly( P(t->at<u32>(104)), 12, P(t->at<u32>(116)), v8, 3, 7, 20);
  }
  return;
}

// 80163010 exec_lparts002__FP7task_st
void exec_lparts002(task_st* t) {
    s32 v8 = 0;
    f64 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    f32* v12 = nullptr;
    f64 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    s16 v16 = 0;
    f64 v18 = 0;
    f64 v19 = 0;
    f64 v21 = 0;
    f64 v22 = 0;
    s32 v23 = 0;
    s32 v25 = 0;
    f64 v26 = 0;
    s32 v27 = 0;
    s32 v28 = 0;
    f64 v29 = 0;
    f64 v30 = 0;
    f64 v31 = 0;
    s32 v32 = 0;
    u32 v33 = 0;
    f32* v34 = nullptr;
    bool v35 = 0;
    u32 v36 = 0;
    u32 v37 = 0;
    s32 v38 = 0;
    f32* v39 = nullptr;
    s32 v40 = 0;
    s32 v42 = 0;
    f64 v43 = 0;
    f32* v44 = nullptr;
    s32 v45 = 0;
    f64 v46 = 0;
    f64 v47 = 0;
    s16 v48 = 0;
    s32 v49 = 0;
    f32* v50 = nullptr;
    f64 v51 = 0;
    s32 v52 = 0;
    f64 v53 = 0;
    f64 v54 = 0;
    f64 v55 = 0;
    s32 v56 = 0;
    f64 v57 = 0;
    s32 v58 = 0;
    s32 result = 0;
    s32 v60 = 0;
    s32 v61 = 0;
    f64 v67 = 0;
    f64 v68 = 0;
    f64 v69 = 0;
    f64 v70 = 0;
    f64 v71 = 0;
    f64 v72 = 0;
    s32 v73 = 0;
    f64 v74 = 0;

  v70 = t->at<s16>(158) ^ 0x80000000;
  v8 = t->at<u32>(12);
  v10 = t->at<u32>(128);
  v9 = (f32)((f32)((f64)(s32)(((u32)(s64)(v70)) ^ 0x80000000)) / 100.0f);
  v11 = t->at<u32>(132);
  v12 = P(t->at<u32>(136));
  v13 = (f32)((f64)(s32)(t->at<s16>(154)));
  v67 = t->at<s16>(152) ^ 0x80000000;
  t->at<u16>(30) = P((s32)(f32)(mem<f32>(t->at<u32>(148)) / 200.0f) + 1);
  v14 = (f32)((f32)v13 * (f32)v9);
  v15 = (f32)((f64)(s32)(((u32)(s64)(v67)) ^ 0x80000000));
  if ( t->at<s16>(30) > 50 )
    t->at<u16>(30) = 50;
  if ( t->at<u16>(156) )
  {
    v42 = v11 + 16;
    v43 = 360.0;
    v44 = P(v12 + 4);
    v45 = 1;
    while ( v45 < t->at<s16>(30) )
    {
      v73 = (s32)(((f64)(s32)(((100 * t->at<s16>(156) + 2 * mem<s16>(v42 + 14)) << 16))) / v43);
      v46 = get_sin(v73);
      mem<f32>(v44) = ppc_fmadds((f32)v15, (f32)v46, mem<f32>(v42));
      v47 = get_cos(v73);
      ++v45;
      mem<f32>(v44 + (1)) = ppc_fmadds((f32)v15, (f32)v47, mem<f32>(v42 + 4));
      v42 += 16;
      v44 += 4;
    }
  }
  else
  {
    v16 = game_rand();
    v18 = 360.0;
    mem<u16>(v11 + 14) += v16 % 21 + 10;
    v72 = (mem<s16>(v11 + 14) << 16) ^ 0x80000000;
    v19 = get_sin((s32)(((f64)(s32)(((u32)(s64)(v72)) ^ 0x80000000)) / v18));
    mem<f32>(v11) = (f32)v15 * (f32)v19;
    v69 = (mem<s16>(v11 + 14) << 16) ^ 0x80000000;
    v21 = get_cos((s32)(((f64)(s32)(((u32)(s64)(v69)) ^ 0x80000000)) / 360.0));
    v22 = 0.0f;
    v23 = v11 + 16;
    mem<f32>(v11 + 4) = (f32)v15 * (f32)v21;
    v25 = 1;
    v26 = 360.0;
    v27 = 10;
    mem<f32>(v11 + 8) = v22;
    v28 = 200;
    while ( 1 )
    {
      v32 = t->at<s16>(30);
      v33 = v32 + 1;
      if ( v25 >= v32 + 1 )
        break;
      v29 = (f32)((f64)(s32)((t->at<s16>(152) + v27)));
      mem<u16>(v23 + 14) = P(mem<u16>(v23 - 2) + (s16)game_rand() % 21 + 10);
      v71 = (mem<s16>(v23 + 14) << 16) ^ 0x80000000;
      v30 = get_sin((s32)(((f64)(s32)(((u32)(s64)(v71)) ^ 0x80000000)) / v26));
      mem<f32>(v23) = (f32)v29 * (f32)v30;
      v68 = (mem<s16>(v23 + 14) << 16) ^ 0x80000000;
      v31 = get_cos((s32)(((f64)(s32)(((u32)(s64)(v68)) ^ 0x80000000)) / v26));
      v74 = v28 ^ 0x80000000;
      v27 += 10;
      v28 += 200;
      ++v25;
      mem<f32>(v23 + 4) = (f32)v29 * (f32)v31;
      mem<f32>(v23 + 8) = (f64)(s32)(((u32)(s64)(v74)) ^ 0x80000000);
      v23 += 16;
    }
    v35 = v32 < 0;
    v34 = P((f32*)(v11 + 16 * v32));
    if ( !v35 )
    {
      v36 = v33 >> 2;
      if ( !(v33 >> 2) )
        goto LABEL_11;
      do
      {
        mem<f32>(v34) = mem<f32>(v34) - mem<f32>(v11);
        mem<f32>(v34 + (1)) = mem<f32>(v34 + (1)) - mem<f32>(v11 + 4);
        mem<f32>(v34 - (4)) = mem<f32>(v34 - (4)) - mem<f32>(v11);
        mem<f32>(v34 - (3)) = mem<f32>(v34 - (3)) - mem<f32>(v11 + 4);
        mem<f32>(v34 - (8)) = mem<f32>(v34 - (8)) - mem<f32>(v11);
        mem<f32>(v34 - (7)) = mem<f32>(v34 - (7)) - mem<f32>(v11 + 4);
        mem<f32>(v34 - (12)) = mem<f32>(v34 - (12)) - mem<f32>(v11);
        mem<f32>(v34 - (11)) = mem<f32>(v34 - (11)) - mem<f32>(v11 + 4);
        v34 -= 16;
        --v36;
      }
      while ( v36 );
      v33 &= 3u;
      if ( v33 )
      {
LABEL_11:
        v37 = v33;
        do
        {
          mem<f32>(v34) = mem<f32>(v34) - mem<f32>(v11);
          mem<f32>(v34 + (1)) = mem<f32>(v34 + (1)) - mem<f32>(v11 + 4);
          v34 -= 4;
          --v37;
        }
        while ( v37 );
      }
    }
    v38 = v11;
    v39 = P(v12);
    v40 = 0;
    while ( v40 < t->at<s16>(30) + 1 )
    {
      ++v40;
      mem<u16>(reinterpret_cast<u8*>(v39) + 14) = P(mem<u16>(v38 + 14));
      mem<f32>(v39) = mem<f32>(v38);
      mem<f32>(v39 + (1)) = mem<f32>(v38 + 4);
      mem<f32>(v39 + (2)) = mem<f32>(v38 + 8);
      v38 += 16;
      v39 += 4;
    }
    if ( !t->at<u16>(156) )
    {
      unit_matrix(P((u8*)(v8 + 160)));
      trans_matrix( mem<f32>(v11 + 16 * t->at<s16>(30)), mem<f32>(v11 + 16 * t->at<s16>(30) + 4), mem<f32>(v11 + 16 * t->at<s16>(30) + 8), P((u8*)(v8 + 160)));
      mul_matrix(P(t->at<u32>(144)), P((u8*)(v8 + 160)), P((u8*)(v8 + 160)));
    }
  }
  v48 = t->at<u16>(26) + 1;
  t->at<u16>(26) = P(v48);
  if ( (v48 & 1 ^ ((u32)v48 >> 31)) == (u32)v48 >> 31 )
    v49 = set_rgba(mem<s32>(gc<u8>(0x8037C460) + 4 * (t->at<u32>(160))), 50);
  else
    v49 = set_rgba(mem<s32>(gc<u8>(0x8037C460) + 4 * (t->at<u32>(160))), 0);
  v50 = P(v12);
  v51 = 0.55f;
  v52 = v10;
  v53 = 0.5 * v14;
  v54 = 0.575f;
  v55 = 0.375f;
  v56 = 0;
  v57 = 0.25f;
  while ( 1 )
  {
    v58 = t->at<s16>(30);
    if ( v56 >= v58 )
      break;
    if ( v56 >= t->at<s16>(28) )
      v49 = 0;
    ++v56;
    mem<f32>(v52) = v53 + mem<f32>(v50);
    mem<f32>(v52 + 48) = v53 + mem<f32>(v50 + (4));
    mem<f32>(v52 + 4) = mem<f32>(v50 + (1));
    mem<f32>(v52 + 52) = mem<f32>(v50 + (5));
    mem<f32>(v52 + 8) = mem<f32>(v50 + (2));
    mem<f32>(v52 + 56) = mem<f32>(v50 + (6));
    mem<f32>(v52 + 16) = v51;
    mem<f32>(v52 + 64) = v54;
    mem<f32>(v52 + 20) = v55;
    mem<f32>(v52 + 68) = v55;
    mem<u32>(v52 + 12) = P(v49);
    mem<u32>(v52 + 60) = P(mem<u32>(v52 + 12));
    mem<f32>(v52 + 24) = mem<f32>(v50) - v53;
    mem<f32>(v52 + 72) = mem<f32>(v50 + (4)) - v53;
    mem<f32>(v52 + 28) = mem<f32>(v50 + (1));
    mem<f32>(v52 + 76) = mem<f32>(v50 + (5));
    mem<f32>(v52 + 32) = mem<f32>(v50 + (2));
    mem<f32>(v52 + 80) = mem<f32>(v50 + (6));
    v50 += 4;
    mem<f32>(v52 + 40) = v51;
    mem<f32>(v52 + 88) = v54;
    mem<f32>(v52 + 44) = v57;
    mem<f32>(v52 + 92) = v57;
    mem<u32>(v52 + 36) = P(mem<u32>(v52 + 12));
    mem<u32>(v52 + 84) = P(mem<u32>(v52 + 12));
    v52 += 96;
  }
  for ( result = v10 + 96 * v58; ; result += 96 )
  {
    v61 = t->at<s16>(30);
    if ( v58 >= 2 * v61 )
      break;
    v60 = v10 + 96 * (v58 - v61);
    mem<f32>(result) = mem<f32>(v60);
    mem<f32>(result + 4) = mem<f32>(v60 + 4);
    mem<f32>(result + 8) = mem<f32>(v60 + 8);
    mem<u32>(result + 12) = P(mem<u32>(v60 + 12));
    mem<f32>(result + 16) = mem<f32>(v60 + 16);
    mem<f32>(result + 20) = mem<f32>(v60 + 20);
    mem<f32>(result + 24) = mem<f32>(v60 + 24);
    mem<f32>(result + 28) = mem<f32>(v60 + 28);
    mem<f32>(result + 32) = mem<f32>(v60 + 32);
    mem<u32>(result + 36) = P(mem<u32>(v60 + 36));
    mem<f32>(result + 40) = mem<f32>(v60 + 40);
    mem<f32>(result + 44) = mem<f32>(v60 + 44);
    mem<f32>(result + 48) = mem<f32>(v60 + 48);
    mem<f32>(result + 52) = mem<f32>(v60 + 52);
    mem<f32>(result + 56) = mem<f32>(v60 + 56);
    mem<u32>(result + 60) = P(mem<u32>(v60 + 60));
    mem<f32>(result + 64) = mem<f32>(v60 + 64);
    mem<f32>(result + 68) = mem<f32>(v60 + 68);
    mem<f32>(result + 72) = mem<f32>(v60 + 72);
    mem<f32>(result + 76) = mem<f32>(v60 + 76);
    mem<f32>(result + 80) = mem<f32>(v60 + 80);
    mem<u32>(result + 84) = P(mem<u32>(v60 + 84));
    mem<f32>(result + 88) = mem<f32>(v60 + 88);
    mem<f32>(result + 92) = mem<f32>(v60 + 92);
    mem<f32>(result) = mem<f32>(v12 + (4 * (v58 - t->at<s16>(30))));
    mem<f32>(result + 4) = v53 + mem<f32>(v12 + (4 * (v58 - t->at<s16>(30)) + 1));
    mem<f32>(result + 24) = mem<f32>(v12 + (4 * (v58 - t->at<s16>(30))));
    mem<f32>(result + 28) = mem<f32>(v12 + (4 * (v58 - t->at<s16>(30)) + 1)) - v53;
    mem<f32>(result + 48) = mem<f32>(v12 + (4 * (v58 - t->at<s16>(30)) + 4));
    mem<f32>(result + 52) = v53 + mem<f32>(v12 + (4 * (v58 - t->at<s16>(30)) + 5));
    mem<f32>(result + 72) = mem<f32>(v12 + (4 * (v58 - t->at<s16>(30)) + 4));
    mem<f32>(result + 76) = mem<f32>(v12 + (4 * (v58 - t->at<s16>(30)) + 5)) - v53;
    ++v58;
  }
  return;
}

// 80163854 lparts002__FP7task_st
void lparts002(task_st* t) {
    u32* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    u32* v5 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    u32* i = nullptr;
    s32 v10 = 0;
    s32 v11 = 0;
    u64 v12 = 0;
    f64 v14 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = P(mem<u32>(a1 + 128));
  if ( !g_pauseCount )
  {
    exec_lparts002(P(a1));
    v3 = t->at<s16>(24);
    if ( v3 == 2 )
    {
      a1 = P(t->at<u32>(12));
      if ( !mem<u32>(a1 + 16) )
      {
        t->at<u16>(24) = 3;
        t->at<u16>(28) = P(t->at<u16>(30));
      }
      goto LABEL_21;
    }
    if ( v3 < 2 )
    {
      if ( t->at<u16>(24) )
      {
        if ( v3 < 0 )
          goto LABEL_21;
      }
      else
      {
        t->at<u16>(24) = 1;
      }
      t->at<u16>(28) += 5;
      a1 = P((u32)t->at<s16>(28));
      if ( (s32)a1 >= t->at<s16>(30) )
      {
        a1 = P((u32)t->at<s16>(24));
        t->at<u16>(24) = P((u16)a1 + 1);
      }
      goto LABEL_21;
    }
    if ( v3 < 4 )
    {
      v4 = t->at<s16>(30);
      v14 = v4 ^ 0x80000000;
      v5 = P(v2);
      v6 = 0;
      v7 = (s32)(f32)((f32)(100.0f * (f32)((f64)(s32)((v4 - t->at<s16>(28))))) / (f32)((f64)(s32)(((u32)(s64)(v14)) ^ 0x80000000)));
      while ( 1 )
      {
        v8 = t->at<s16>(30);
        if ( v6 >= v8 )
          break;
        mem<u32>(v5 + (3)) = P(set_rgba(mem<s32>(gc<u8>(0x8037C460) + 4 * (t->at<u32>(160))), v7));
        ++v6;
        mem<u32>(v5 + (9)) = P(mem<u32>(v5 + (3)));
        mem<u32>(v5 + (15)) = P(mem<u32>(v5 + (3)));
        mem<u32>(v5 + (21)) = P(mem<u32>(v5 + (3)));
        v5 += 24;
      }
      for ( i = (v2 + (24 * v8)); ; i += 24 )
      {
        v11 = t->at<s16>(30);
        if ( v8 >= 2 * v11 )
          break;
        v10 = 24 * (v8 - v11);
        ++v8;
        mem<u32>(i + (3)) = P(mem<u32>(v2 + (v10 + 3)));
        mem<u32>(i + (9)) = P(mem<u32>(i + (3)));
        mem<u32>(i + (15)) = P(mem<u32>(i + (3)));
        mem<u32>(i + (21)) = P(mem<u32>(i + (3)));
      }
      a1 = P((u32)(t->at<s16>(28) - 1));
      t->at<u16>(28) = P((u16)a1);
      if ( (s16)a1 < 0 )
        return kill_task(P(t));
    }
  }
LABEL_21:
  if ( t->at<s16>(24) > 0 )
  {
    v12 = name2id("PTCL_00E");
    return disp_free_poly( P(t->at<u32>(128)), 2 * t->at<u16>(30), P(t->at<u32>(144)), v12, 3, 7, 20);
  }
  return;
}

// 80163A80 exec_lparts001__FP7task_st
void exec_lparts001(task_st* t) {
    f32* v5 = nullptr;
    f32* v6 = nullptr;
    f32* v7 = nullptr;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    s32 i = 0;
    f32* v15 = nullptr;
    s32 v16 = 0;
    s32 v17 = 0;
    f64 v18 = 0;
    s32 v19 = 0;
    f32* v20 = nullptr;
    s32 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    s32 v25 = 0;
    s32 v26 = 0;
    f32* v27 = nullptr;
    f32* v28 = nullptr;
    f64 v30 = 0;
    s32 v31 = 0;
    f64 v32 = 0;
    s32 v33 = 0;
    f64 v34 = 0;
    f32* v35 = nullptr;
    f32* v36 = nullptr;
    s32 v37 = 0;
    f32* v39 = nullptr;
    f32* v40 = nullptr;
    s32 v41 = 0;
    s16 v42 = 0;
    s32 v43 = 0;
    s16 v44 = 0;
    f32* v45 = nullptr;
    f64 v46 = 0;
    f32* v47 = nullptr;
    f64 v48 = 0;
    f64 v49 = 0;
    f64 v50 = 0;
    s32 v51 = 0;
    f64 v52 = 0;
    f64 v53 = 0;
    f64 v54 = 0;
    s32 v55 = 0;
    f32* j = nullptr;
    f32* v57 = nullptr;
    s32 v58 = 0;
    s32 result = 0;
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

  v5 = P(t->at<u32>(84));
  v6 = P(t->at<u32>(88));
  v7 = P(t->at<u32>(92));
  v64 = t->at<s16>(110) ^ 0x80000000;
  v9 = (f32)((f64)(s32)(t->at<s16>(114)));
  v10 = 100.0f;
  t->at<u16>(32) = P((s32)(f32)(mem<f32>(t->at<u32>(104)) / 200.0f) + 1);
  v11 = (f32)((f32)v9 / (f32)v10);
  v12 = (f32)((f32)((f64)(s32)(((u32)(s64)(v64)) ^ 0x80000000)) * (f32)((f32)v9 / (f32)v10));
  t->at<u16>(34) = P((s32)(f32)(mem<f32>(t->at<u32>(104)) / 600.0f));
  if ( t->at<s16>(32) > 100 )
  {
    t->at<u16>(32) = 100;
    t->at<u16>(34) = P(t->at<s16>(32) / 3);
  }
  if ( t->at<u16>(112) )
  {
    v39 = P(v6 + 4);
    v40 = P(v7 + 4);
    v41 = 1;
    while ( v41 < t->at<s16>(32) )
    {
      v72 = rnd((s32)(f32)((f32)((f64)(s32)(t->at<s16>(108))) * (f32)v11)) ^ 0x80000000;
      mem<f32>(v40) = mem<f32>(v39) + (f32)((f64)(s32)(((u32)(s64)(v72)) ^ 0x80000000));
      v70 = t->at<s16>(108) ^ 0x80000000;
      v68 = rnd((s32)(f32)((f32)((f64)(s32)(((u32)(s64)(v70)) ^ 0x80000000)) * (f32)v11)) ^ 0x80000000;
      ++v41;
      mem<f32>(v40 + (1)) = mem<f32>(v39 + (1)) + (f32)((f64)(s32)(((u32)(s64)(v68)) ^ 0x80000000));
      v39 += 4;
      v40 += 4;
    }
  }
  else
  {
    for ( i = 0; i < t->at<s16>(34); ++i )
    {
      v65 = rnd((s32)(f32)((f32)((f64)(s32)(t->at<s16>(108))) * (f32)v11)) ^ 0x80000000;
      v15 = P((v6 + (12 * i + 12)));
      mem<f32>(v15) = (f64)(s32)(((u32)(s64)(v65)) ^ 0x80000000);
      v63 = t->at<s16>(108) ^ 0x80000000;
      v16 = rnd((s32)(f32)((f32)((f64)(s32)(((u32)(s64)(v63)) ^ 0x80000000)) * (f32)v11));
      v17 = 600 * (i + 1);
      mem<f32>(v15 + (1)) = (f64)(s32)(v16);
      mem<f32>(v15 + (2)) = (f64)(s32)(v17);
    }
    v18 = 0.0f;
    v19 = 0;
    v20 = P(v6);
    mem<f32>(v6) = 0.0f;
    v21 = 0;
    mem<f32>(v6 + (1)) = v18;
    mem<f32>(v6 + (2)) = v18;
    mem<f32>(v6 + (4 * t->at<s16>(32))) = v18;
    mem<f32>(v6 + (4 * t->at<s16>(32) + 1)) = v18;
    mem<f32>(v6 + (4 * t->at<s16>(32) + 2)) = mem<f32>(t->at<u32>(104));
    while ( 1 )
    {
      v33 = t->at<s16>(32);
      if ( v19 >= v33 + 1 )
        break;
      v22 = v19 % 3;
      v23 = 3 * (v19 / 3);
      v24 = v23 + 3;
      v25 = v23;
      if ( v23 + 3 > v33 )
        v24 = t->at<s16>(32);
      if ( v23 < 0 )
        v25 = 0;
      if ( v22 )
      {
        v71 = t->at<s16>(108) ^ 0x80000000;
        v26 = rnd((s32)(f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v71)) ^ 0x80000000)) * (f32)v11) / 5.0f));
        v27 = P((v6 + (4 * v25)));
        v28 = P((v6 + (4 * v24)));
        v67 = v22 ^ 0x80000000;
        v30 = 5.0f;
        v69 = v26 ^ 0x80000000;
        mem<f32>(v20) = (f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v67)) ^ 0x80000000)), (f32)((f32)(mem<f32>(v28) - mem<f32>(v27)) / 3.0f), mem<f32>(v27)) + (f32)((f64)(s32)(((u32)(s64)(v69)) ^ 0x80000000));
        v66 = t->at<s16>(108) ^ 0x80000000;
        v31 = rnd((s32)(f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v66)) ^ 0x80000000)) * (f32)v11) / (f32)v30));
        v73 = v22 ^ 0x80000000;
        v74 = v21 ^ 0x80000000;
        v32 = (f32)((f64)(s32)(((u32)(s64)(v74)) ^ 0x80000000));
        mem<f32>(v20 + (1)) = (f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v73)) ^ 0x80000000)), (f32)((f32)(mem<f32>(v28 + (1)) - mem<f32>(v27 + (1))) / 3.0f), mem<f32>(v27 + (1))) + (f32)((f64)(s32)(v31));
        mem<f32>(v20 + (2)) = v32;
      }
      v20 += 4;
      v21 += 200;
      ++v19;
    }
    v34 = 0.0f;
    v35 = P(v6);
    v36 = P(v7);
    v37 = 0;
    mem<f32>(v6) = 0.0f;
    mem<f32>(v6 + (1)) = v34;
    mem<f32>(v6 + (2)) = v34;
    mem<f32>(v6 + (4 * t->at<s16>(32))) = v34;
    mem<f32>(v6 + (4 * t->at<s16>(32) + 1)) = v34;
    mem<f32>(v6 + (4 * t->at<s16>(32) + 2)) = mem<f32>(t->at<u32>(104));
    while ( v37 < t->at<s16>(32) + 1 )
    {
      ++v37;
      mem<f32>(v36) = mem<f32>(v35);
      mem<f32>(v36 + (1)) = mem<f32>(v35 + (1));
      mem<f32>(v36 + (2)) = mem<f32>(v35 + (2));
      v35 += 4;
      v36 += 4;
    }
  }
  if ( t->at<u16>(26) )
  {
    v42 = t->at<u16>(30) - 1;
    t->at<u16>(30) = P(v42);
    if ( v42 < 0 )
    {
      t->at<u16>(30) = P(game_rand() % 3 + 2);
      t->at<u16>(26) = 0;
    }
    v43 = set_rgba(mem<s32>(gc<u8>(0x8037C460) + 4 * (t->at<u32>(116))), 0);
  }
  else
  {
    v44 = t->at<u16>(30) - 1;
    t->at<u16>(30) = P(v44);
    if ( v44 < 0 )
    {
      t->at<u16>(30) = P(game_rand() % 3 + 2);
      t->at<u16>(26) = 1;
    }
    v43 = set_rgba(mem<s32>(gc<u8>(0x8037C460) + 4 * (t->at<u32>(116))), 90);
  }
  v45 = P(v7);
  v46 = 0.55f;
  v47 = P(v5);
  v48 = 0.5 * v12;
  v49 = 0.575f;
  v50 = 0.375f;
  v51 = 0;
  v52 = 0.25f;
  while ( v51 < t->at<s16>(32) )
  {
    ++v51;
    mem<f32>(v47) = v48 + mem<f32>(v45);
    mem<f32>(v47 + (12)) = v48 + mem<f32>(v45 + (4));
    mem<f32>(v47 + (1)) = mem<f32>(v45 + (1));
    mem<f32>(v47 + (13)) = mem<f32>(v45 + (5));
    mem<f32>(v47 + (2)) = mem<f32>(v45 + (2));
    mem<f32>(v47 + (14)) = mem<f32>(v45 + (6));
    mem<f32>(v47 + (4)) = v46;
    mem<f32>(v47 + (16)) = v49;
    mem<f32>(v47 + (5)) = v50;
    mem<f32>(v47 + (17)) = v50;
    mem<u32>(reinterpret_cast<u8*>(v47) + 12) = P(v43);
    mem<u32>(reinterpret_cast<u8*>(v47) + 60) = P(v43);
    mem<f32>(v47 + (6)) = mem<f32>(v45) - v48;
    mem<f32>(v47 + (18)) = mem<f32>(v45 + (4)) - v48;
    mem<f32>(v47 + (7)) = mem<f32>(v45 + (1));
    mem<f32>(v47 + (19)) = mem<f32>(v45 + (5));
    mem<f32>(v47 + (8)) = mem<f32>(v45 + (2));
    mem<f32>(v47 + (20)) = mem<f32>(v45 + (6));
    v45 += 4;
    mem<f32>(v47 + (10)) = v46;
    mem<f32>(v47 + (22)) = v49;
    mem<f32>(v47 + (11)) = v52;
    mem<f32>(v47 + (23)) = v52;
    mem<u32>(reinterpret_cast<u8*>(v47) + 36) = P(v43);
    mem<u32>(reinterpret_cast<u8*>(v47) + 84) = P(v43);
    v47 += 24;
  }
  v53 = 0.3 * v12;
  v54 = 0.5f;
  mem<f32>(v5) = mem<f32>(v7) + 0.3 * v12;
  mem<f32>(v5 + (6)) = mem<f32>(v7) - v53;
  mem<f32>(v5 + (4)) = v54;
  mem<f32>(v5 + (10)) = v54;
  v55 = t->at<s16>(32);
  for ( j = (v5 + (24 * v55)); ; j += 24 )
  {
    v58 = t->at<s16>(32);
    if ( v55 >= 2 * v58 )
      break;
    v57 = P((v5 + (24 * (v55 - v58))));
    mem<f32>(j) = mem<f32>(v57);
    mem<f32>(j + (1)) = mem<f32>(v57 + (1));
    mem<f32>(j + (2)) = mem<f32>(v57 + (2));
    mem<f32>(j + (3)) = mem<f32>(v57 + (3));
    mem<f32>(j + (4)) = mem<f32>(v57 + (4));
    mem<f32>(j + (5)) = mem<f32>(v57 + (5));
    mem<f32>(j + (6)) = mem<f32>(v57 + (6));
    mem<f32>(j + (7)) = mem<f32>(v57 + (7));
    mem<f32>(j + (8)) = mem<f32>(v57 + (8));
    mem<f32>(j + (9)) = mem<f32>(v57 + (9));
    mem<f32>(j + (10)) = mem<f32>(v57 + (10));
    mem<f32>(j + (11)) = mem<f32>(v57 + (11));
    mem<f32>(j + (12)) = mem<f32>(v57 + (12));
    mem<f32>(j + (13)) = mem<f32>(v57 + (13));
    mem<f32>(j + (14)) = mem<f32>(v57 + (14));
    mem<f32>(j + (15)) = mem<f32>(v57 + (15));
    mem<f32>(j + (16)) = mem<f32>(v57 + (16));
    mem<f32>(j + (17)) = mem<f32>(v57 + (17));
    mem<f32>(j + (18)) = mem<f32>(v57 + (18));
    mem<f32>(j + (19)) = mem<f32>(v57 + (19));
    mem<f32>(j + (20)) = mem<f32>(v57 + (20));
    mem<f32>(j + (21)) = mem<f32>(v57 + (21));
    mem<f32>(j + (22)) = mem<f32>(v57 + (22));
    mem<f32>(j + (23)) = mem<f32>(v57 + (23));
    mem<f32>(j) = mem<f32>(v7 + (4 * (v55 - t->at<s16>(32))));
    mem<f32>(j + (1)) = v48 + mem<f32>(v7 + (4 * (v55 - t->at<s16>(32)) + 1));
    mem<f32>(j + (6)) = mem<f32>(v7 + (4 * (v55 - t->at<s16>(32))));
    mem<f32>(j + (7)) = mem<f32>(v7 + (4 * (v55 - t->at<s16>(32)) + 1)) - v48;
    mem<f32>(j + (12)) = mem<f32>(v7 + (4 * (v55 - t->at<s16>(32)) + 4));
    mem<f32>(j + (13)) = v48 + mem<f32>(v7 + (4 * (v55 - t->at<s16>(32)) + 5));
    mem<f32>(j + (18)) = mem<f32>(v7 + (4 * (v55 - t->at<s16>(32)) + 4));
    mem<f32>(j + (19)) = mem<f32>(v7 + (4 * (v55 - t->at<s16>(32)) + 5)) - v48;
    ++v55;
  }
  mem<f32>(v5 + (24 * v58 + 1)) = mem<f32>(v7 + (1)) + v53;
  result = (s32)(v5 + (24 * t->at<s16>(32)));
  mem<f32>(result + 28) = mem<f32>(v7 + (1)) - v53;
  return;
}

// 801643B8 lparts001__FP7task_st
void lparts001(task_st* t) {
    u32* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    u32* v6 = nullptr;
    s32 v7 = 0;
    s32 v8 = 0;
    u32* i = nullptr;
    s32 v10 = 0;
    s32 v11 = 0;
    u64 v12 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = P(mem<u32>(a1 + 84));
  if ( !g_pauseCount )
  {
    exec_lparts001(P(a1));
    v3 = t->at<s16>(24);
    if ( v3 == 2 )
    {
      a1 = P(t->at<u32>(12));
      if ( !mem<u32>(a1 + 16) )
      {
        t->at<u16>(24) = 3;
        t->at<u16>(28) = P(t->at<u16>(32));
      }
      goto LABEL_25;
    }
    if ( v3 < 2 )
    {
      if ( t->at<u16>(24) )
      {
        if ( v3 < 0 )
          goto LABEL_25;
      }
      else
      {
        t->at<u16>(24) = 1;
      }
      t->at<u16>(28) += 5;
      a1 = P((u32)t->at<s16>(28));
      if ( (s32)a1 >= t->at<s16>(32) )
      {
        a1 = P((u32)t->at<s16>(24));
        t->at<u16>(24) = P((u16)a1 + 1);
      }
      goto LABEL_25;
    }
    if ( v3 < 4 )
    {
      v4 = t->at<s16>(32);
      v14 = v4 ^ 0x80000000;
      v5 = (s32)(f32)((f32)(100.0f * (f32)((f64)(s32)((v4 - t->at<s16>(28))))) / (f32)((f64)(s32)(((u32)(s64)(v14)) ^ 0x80000000)));
      v15 = (s16)v5 ^ 0x80000000;
      if ( (f32)((f64)(s32)(((u32)(s64)(v15)) ^ 0x80000000)) > (f64)100.0f || (f32)((f64)(s32)((s16)v5)) < (f64)0.0f )
      {
        v5 = set_loword(v5, 100);
      }
      v6 = P(v2);
      v7 = 0;
      while ( 1 )
      {
        v8 = t->at<s16>(32);
        if ( v7 >= v8 )
          break;
        mem<u32>(v6 + (3)) = P(set_rgba(mem<s32>(gc<u8>(0x8037C460) + 4 * (t->at<u32>(116))), v5));
        ++v7;
        mem<u32>(v6 + (9)) = P(mem<u32>(v6 + (3)));
        mem<u32>(v6 + (15)) = P(mem<u32>(v6 + (3)));
        mem<u32>(v6 + (21)) = P(mem<u32>(v6 + (3)));
        v6 += 24;
      }
      for ( i = (v2 + (24 * v8)); ; i += 24 )
      {
        v11 = t->at<s16>(32);
        if ( v8 >= 2 * v11 )
          break;
        v10 = 24 * (v8 - v11);
        ++v8;
        mem<u32>(i + (3)) = P(mem<u32>(v2 + (v10 + 3)));
        mem<u32>(i + (9)) = P(mem<u32>(i + (3)));
        mem<u32>(i + (15)) = P(mem<u32>(i + (3)));
        mem<u32>(i + (21)) = P(mem<u32>(i + (3)));
      }
      a1 = P((u32)(t->at<s16>(28) - 5));
      t->at<u16>(28) = P((u16)a1);
      if ( (s16)a1 < 0 )
        return kill_task(P(t));
    }
  }
LABEL_25:
  if ( t->at<s16>(24) > 0 )
  {
    v12 = name2id("PTCL_00E");
    return disp_free_poly( P(t->at<u32>(84)), 2 * t->at<u16>(32), P(t->at<u32>(100)), v12, 3, 7, 20);
  }
  return;
}

// 80164624 exec_lparts000__FP7task_st
void exec_lparts000(task_st* t) {
    s32 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    s32 result = 0;
    s32 v9 = 0;
    f64 v11 = 0;
    s32 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    s32 v16 = 0;
    f64 v17 = 0;
    f64 v19 = 0;
    f64 v20 = 0;
    f64 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    f64 v24 = 0;
    f64 v26 = 0;
    f64 v27 = 0;
    f64 v28 = 0;
    f64 v29 = 0;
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

  v33 = t->at<s16>(94) ^ 0x80000000;
  v5 = t->at<u32>(104);
  v6 = (f32)(mem<f32>(t->at<u32>(116)) * (f32)((f32)((f64)(s32)(((u32)(s64)(v33)) ^ 0x80000000)) / 100.0f));
  v34 = (t->at<s16>(126) + rnd(20)) ^ 0x80000000;
  v7 = (f32)((f32)((f64)(s32)(t->at<s16>(92))) * (f32)((f32)((f64)(s32)(((u32)(s64)(v34)) ^ 0x80000000)) / 100.0f));
  result = set_rgba(mem<s32>(gc<u8>(0x8037C460) + 4 * (t->at<u32>(128))), t->at<u16>(96));
  v9 = t->at<s16>(94);
  if ( (v9 & 0x8000u) != 0 )
    v6 = (f32)(mem<f32>(t->at<u32>(116)) * (f32)((f32)((f64)(s32)(-v9)) / 100.0f));
  v11 = 0.125f;
  v12 = (s32)(f32)((f32)v6 / 400.0f);
  v39 = v12 ^ 0x80000000;
  t->at<u16>(28) = P(2 * (v12 + 1));
  v13 = (f32)((f32)v11 / (f32)((f64)(s32)(((u32)(s64)(v39)) ^ 0x80000000)));
  if ( t->at<u16>(24) == 1 )
  {
    if ( (t->at<u16>(26) & 1 ^ ((u32)t->at<s16>(26) >> 31)) == (u32)t->at<s16>(26) >> 31 )
      result = set_rgba(mem<s32>(gc<u8>(0x8037C460) + 4 * (t->at<u32>(128))), 0);
    else
      result = set_rgba(mem<s32>(gc<u8>(0x8037C460) + 4 * (t->at<u32>(128))), 70);
  }
  v14 = 0.5f;
  v15 = 0.0f;
  v16 = 0;
  v17 = (f32)(0.5f * (f32)v7);
  v19 = (f32)(0.5f * (f32)-v7);
  v20 = 0.375f;
  v21 = 0.25f;
  v22 = 0;
  v23 = v12;
  if ( v12 > 0 )
  {
    do
    {
      v40 = v22 ^ 0x80000000;
      mem<f32>(v5) = v19;
      mem<f32>(v5 + 48) = v19;
      mem<f32>(v5 + 4) = v15;
      mem<f32>(v5 + 52) = v15;
      v37 = v16 ^ 0x80000000;
      v38 = (400 * (v16 + 1)) ^ 0x80000000;
      v36 = (v16 + 1) ^ 0x80000000;
      mem<f32>(v5 + 8) = (f64)(s32)(((u32)(s64)(v40)) ^ 0x80000000);
      mem<f32>(v5 + 56) = (f64)(s32)(((u32)(s64)(v38)) ^ 0x80000000);
      mem<f32>(v5 + 16) = ppc_fmadds((f32)v13, (f32)((f64)(s32)(((u32)(s64)(v37)) ^ 0x80000000)), (f32)v14);
      v35 = v22 ^ 0x80000000;
      mem<f32>(v5 + 64) = ppc_fmadds((f32)v13, (f32)((f64)(s32)(((u32)(s64)(v36)) ^ 0x80000000)), (f32)v14);
      mem<f32>(v5 + 20) = v20;
      mem<f32>(v5 + 68) = v20;
      mem<u32>(v5 + 12) = P(result);
      mem<u32>(v5 + 60) = P(result);
      mem<f32>(v5 + 24) = v17;
      mem<f32>(v5 + 72) = v17;
      mem<f32>(v5 + 28) = v15;
      mem<f32>(v5 + 76) = v15;
      mem<f32>(v5 + 32) = (f64)(s32)(((u32)(s64)(v35)) ^ 0x80000000);
      v41 = v22 ^ 0x80000000;
      mem<f32>(v5 + 80) = (f64)(s32)(((u32)(s64)(v38)) ^ 0x80000000);
      mem<f32>(v5 + 40) = ppc_fmadds((f32)v13, (f32)((f64)(s32)(((u32)(s64)(v37)) ^ 0x80000000)), (f32)v14);
      mem<f32>(v5 + 88) = ppc_fmadds((f32)v13, (f32)((f64)(s32)(((u32)(s64)(v36)) ^ 0x80000000)), (f32)v14);
      mem<f32>(v5 + 44) = v21;
      mem<f32>(v5 + 92) = v21;
      mem<u32>(v5 + 36) = P(result);
      mem<u32>(v5 + 84) = P(result);
      mem<f32>(v5 + 96) = v15;
      mem<f32>(v5 + 144) = v15;
      mem<f32>(v5 + 100) = v19;
      mem<f32>(v5 + 148) = v19;
      mem<f32>(v5 + 104) = (f64)(s32)(((u32)(s64)(v41)) ^ 0x80000000);
      v42 = v22 ^ 0x80000000;
      v22 += 400;
      mem<f32>(v5 + 152) = (f64)(s32)(((u32)(s64)(v38)) ^ 0x80000000);
      mem<f32>(v5 + 112) = ppc_fmadds((f32)v13, (f32)((f64)(s32)(((u32)(s64)(v37)) ^ 0x80000000)), (f32)v14);
      mem<f32>(v5 + 160) = ppc_fmadds((f32)v13, (f32)((f64)(s32)(((u32)(s64)(v36)) ^ 0x80000000)), (f32)v14);
      mem<f32>(v5 + 116) = v20;
      mem<f32>(v5 + 164) = v20;
      mem<u32>(v5 + 108) = P(result);
      mem<u32>(v5 + 156) = P(result);
      mem<f32>(v5 + 120) = v15;
      mem<f32>(v5 + 168) = v15;
      mem<f32>(v5 + 124) = v17;
      mem<f32>(v5 + 172) = v17;
      ++v16;
      mem<f32>(v5 + 128) = (f64)(s32)(((u32)(s64)(v42)) ^ 0x80000000);
      mem<f32>(v5 + 176) = (f64)(s32)(((u32)(s64)(v38)) ^ 0x80000000);
      mem<f32>(v5 + 136) = ppc_fmadds((f32)v13, (f32)((f64)(s32)(((u32)(s64)(v37)) ^ 0x80000000)), (f32)v14);
      mem<f32>(v5 + 184) = ppc_fmadds((f32)v13, (f32)((f64)(s32)(((u32)(s64)(v36)) ^ 0x80000000)), (f32)v14);
      mem<f32>(v5 + 140) = v21;
      mem<f32>(v5 + 188) = v21;
      mem<u32>(v5 + 132) = P(result);
      mem<u32>(v5 + 180) = P(result);
      v5 += 192;
      --v23;
    }
    while ( v23 );
  }
  mem<f32>(v5) = v19;
  v24 = 0.0f;
  v44 = (400 * v16) ^ 0x80000000;
  v26 = 0.5f;
  mem<f32>(v5 + 48) = v19;
  mem<f32>(v5 + 4) = v24;
  v27 = 0.625f;
  mem<f32>(v5 + 52) = v24;
  v28 = 0.375f;
  mem<f32>(v5 + 8) = (f64)(s32)(((u32)(s64)(v44)) ^ 0x80000000);
  v29 = 0.25f;
  v43 = v16 ^ 0x80000000;
  mem<f32>(v5 + 56) = v6;
  mem<f32>(v5 + 16) = ppc_fmadds((f32)v13, (f32)((f64)(s32)(((u32)(s64)(v43)) ^ 0x80000000)), (f32)v26);
  mem<f32>(v5 + 64) = v27;
  mem<f32>(v5 + 20) = v28;
  mem<f32>(v5 + 68) = v28;
  mem<u32>(v5 + 12) = P(result);
  mem<u32>(v5 + 60) = P(result);
  mem<f32>(v5 + 24) = v17;
  mem<f32>(v5 + 72) = v17;
  mem<f32>(v5 + 28) = v24;
  mem<f32>(v5 + 76) = v24;
  mem<f32>(v5 + 32) = (f64)(s32)(((u32)(s64)(v44)) ^ 0x80000000);
  mem<f32>(v5 + 80) = v6;
  mem<f32>(v5 + 40) = ppc_fmadds((f32)v13, (f32)((f64)(s32)(((u32)(s64)(v43)) ^ 0x80000000)), (f32)v26);
  mem<f32>(v5 + 88) = v27;
  mem<f32>(v5 + 44) = v29;
  mem<f32>(v5 + 92) = v29;
  mem<u32>(v5 + 36) = P(result);
  mem<u32>(v5 + 84) = P(result);
  mem<f32>(v5 + 96) = v24;
  mem<f32>(v5 + 144) = v24;
  mem<f32>(v5 + 100) = v19;
  mem<f32>(v5 + 148) = v19;
  mem<f32>(v5 + 104) = (f64)(s32)(((u32)(s64)(v44)) ^ 0x80000000);
  mem<f32>(v5 + 152) = v6;
  mem<f32>(v5 + 112) = ppc_fmadds((f32)v13, (f32)((f64)(s32)(((u32)(s64)(v43)) ^ 0x80000000)), (f32)v26);
  mem<f32>(v5 + 160) = v27;
  mem<f32>(v5 + 116) = v28;
  mem<f32>(v5 + 164) = v28;
  mem<u32>(v5 + 108) = P(result);
  mem<u32>(v5 + 156) = P(result);
  mem<f32>(v5 + 120) = v24;
  mem<f32>(v5 + 168) = v24;
  mem<f32>(v5 + 124) = v17;
  mem<f32>(v5 + 172) = v17;
  mem<f32>(v5 + 128) = (f64)(s32)(((u32)(s64)(v44)) ^ 0x80000000);
  mem<f32>(v5 + 176) = v6;
  mem<f32>(v5 + 136) = ppc_fmadds((f32)v13, (f32)((f64)(s32)(((u32)(s64)(v43)) ^ 0x80000000)), (f32)v26);
  mem<f32>(v5 + 184) = v27;
  mem<f32>(v5 + 140) = v29;
  mem<f32>(v5 + 188) = v29;
  mem<u32>(v5 + 132) = P(result);
  mem<u32>(v5 + 180) = P(result);
  return;
}

// 80164B18 lparts000__FP7task_st
void lparts000(task_st* t) {
    s16* v2 = nullptr;
    s32 v3 = 0;
    s16 set_no__FP9ESET_WORKs = 0;
    u8* v5 = nullptr;
    u8* v6 = nullptr;
    u64 v7 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = P((s16*)(a1 + 108));
  if ( !g_pauseCount )
  {
    v3 = mem<s16>(a1 + 24);
    if ( v3 == 2 )
    {
      v5 = P(mem<u32>((u32)((gc<u8>(0x80374DE0))) + 4 * (5 * (s16)get_set_no(P((u8*)(gc<u8>(0x80374DE0))), mem<s16>(v2)) + 3)));
      if ( v5 )
      {
        set_seq2(P(v5), P(&t->at<u8>(80)));
        a1 = P((u32)t->at<s16>(24));
        t->at<u16>(24) = P((u16)a1 + 1);
        goto LABEL_19;
      }
      return kill_task(P(t));
    }
    if ( v3 < 2 )
    {
      if ( mem<u16>(a1 + 24) )
      {
        if ( v3 < 0 )
          goto LABEL_19;
      }
      else
      {
        set_no__FP9ESET_WORKs = get_set_no(P((u8*)(gc<u8>(0x80374DE0))), mem<s16>(v2));
        set_seq2(P(mem<u32>((u32)((gc<u8>(0x80374DE0))) + 4 * (5 * set_no__FP9ESET_WORKs + 2))), P(&t->at<u8>(80)));
        ++t->at<u16>(24);
      }
      exec_lparts000(P(t));
      if ( !t->at<u16>(86) )
        do_seq2(P(&t->at<u8>(80)));
      a1 = P(t->at<u32>(12));
      if ( !mem<u32>(a1 + 16) )
      {
        a1 = P((u32)t->at<s16>(24));
        t->at<u16>(24) = P((u16)a1 + 1);
      }
      goto LABEL_19;
    }
    if ( v3 < 4 )
    {
      exec_lparts000(P(a1));
      do_seq2(P(&t->at<u8>(80)));
      if ( t->at<u16>(86) )
        return kill_task(P(t));
    }
  }
LABEL_19:
  if ( t->at<s16>(24) > 0 )
  {
    v6 = P(t->at<u32>(104));
    v7 = name2id("PTCL_00E");
    return disp_free_poly(P(v6), t->at<u16>(28), P(t->at<u32>(112)), v7, 3, 7, 20);
  }
  return;
}

// 80164CC4 laser__FP7task_st
void laser(task_st* t) {
    alignas(8) u8 frame_[112] = {};  // original stack layout
    f32 (&v36)[4] = *reinterpret_cast<f32 (*)[4]>(frame_ + 8);
    s64& v37 = *reinterpret_cast<s64*>(frame_ + 24);
    f64& v38 = *reinterpret_cast<f64*>(frame_ + 32);
    f64& v39 = *reinterpret_cast<f64*>(frame_ + 40);
    u8* v5 = nullptr;
    s32 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    s32 result = 0;
    f64 v17 = 0;
    f64 v19 = 0;
    f64 v20 = 0;
    f64 v21 = 0;
    s32 v22 = 0;
    f64 v23 = 0;
    s32 v25 = 0;
    f64 v26 = 0;
    s16 v27 = 0;
    f64 v29 = 0;
    f64 v30 = 0;
    f64 v31 = 0;
    s16 v32 = 0;

  v5 = P(&t->at<u8>(24));
  v6 = t->at<u32>(256);
  if ( t->at<u16>(28) != 1 )
  {
    if ( t->at<u16>(28) )
      goto LABEL_5;
    t->at<u16>(26) = P(get_set_no(P((u8*)(gc<u8>(0x8037491C))), t->at<u16>(24)));
    set_seq3(P(mem<u32>((u32)((gc<u8>(0x8037491C))) + 4 * (5 * at<s16>(v5, 2) + 2))), P(v5 + 184));
    set_seq2(P(mem<u32>(v6 + 24)), P(v5 + 208));
    at<f32>(v5, 16) = mem<f32>(v6 + 12);
    at<f32>(v5, 20) = mem<f32>(v6 + 16);
    at<f32>(v5, 24) = mem<f32>(v6 + 20);
    ++at<u16>(v5, 4);
  }
  v7 = (f32)(at<f32>(v5, 16) - mem<f32>(mem<u32>(v6)));
  v8 = (f32)(at<f32>(v5, 20) - mem<f32>(mem<u32>(v6 + 4)));
  v9 = (f32)(at<f32>(v5, 24) - mem<f32>(mem<u32>(v6 + 8)));
  v10 = get_sqrt((f32)((f32)((f32)v9 * (f32)v9) + (f32)((f32)((f32)v7 * (f32)v7) + (f32)((f32)v8 * (f32)v8))));
  v11 = 0.5f;
  at<f32>(v5, 12) = v10;
  v36[0] = (f32)v11 * (f32)v7;
  v36[1] = (f32)v11 * (f32)v8;
  v36[2] = (f32)v11 * (f32)((f32)v9 + at<f32>(v5, 12));
  PSMTXRotAxisRad(P(v5 + 40), P(v36), 3.1415927f);
  trans_matrix(mem<f32>(mem<u32>(v6)), mem<f32>(mem<u32>(v6 + 4)), mem<f32>(mem<u32>(v6 + 8)), P(v5 + 40));
  v37 = (u32)(at<s16>(v5, 220) ^ 0x80000000);
  v13 = mem<f32>(v6 + 12);
  at<f32>(v5, 16) = (f32)v13 + (f32)((f64)(s32)(((u32)(s64)(v37)) ^ 0x80000000));
  v14 = mem<f32>(v6 + 16);
  v38 = at<s16>(v5, 222) ^ 0x80000000;
  at<f32>(v5, 20) = (f32)v14 + (f32)((f64)(s32)(((u32)(s64)(v38)) ^ 0x80000000));
  v15 = mem<f32>(v6 + 20);
  v39 = at<s16>(v5, 224) ^ 0x80000000;
  at<f32>(v5, 24) = (f32)v15 + (f32)((f64)(s32)(((u32)(s64)(v39)) ^ 0x80000000));
  at<f32>(v5, 28) = (f32)v7 / at<f32>(v5, 12);
  at<f32>(v5, 32) = (f32)v8 / at<f32>(v5, 12);
  at<f32>(v5, 36) = (f32)v9 / at<f32>(v5, 12);
  unit_matrix(P(v5 + 88));
  trans_matrix(v7, v8, v9, P(v5 + 88));
  mul_matrix(P(v5 + 88), P(v5 + 40), P(v5 + 88));
LABEL_5:
  while ( t->child_done == -1 )
  {
    if ( !at<u16>(v5, 190) )
      do_seq3(P(v5 + 184));
    if ( !at<u16>(v5, 214) )
      do_seq2(P(v5 + 208));
    if ( at<u16>(v5, 214) )
      t->child_done = 0;
    result = at<s16>(v5, 194);
    if ( (result & 0x8000u) == 0 )
    {
      if ( result < 2574 )
      {
        if ( result < 2556 )
        {
          v23 = 0.0f;
          if ( result == 1055 )
          {
            at<u32>(v5, 280) = P(at<s16>(v5, 204));
            v25 = at<s16>(v5, 206);
            v26 = 100.0f;
            at<u32>(v5, 284) = P(v25);
            at<u32>(v5, 288) = P(v5 + 28);
            v27 = at<u16>(v5, 194);
            v39 = at<s16>(v5, 202) ^ 0x80000000;
            make_eparts( v27, v23, v23, v23, (f32)((f32)((f64)(s32)(((u32)(s64)(v39)) ^ 0x80000000)) / (f32)v26), P(v5 + 40), nullptr, P(v5 + 280), P(t));
          }
          else
          {
            v29 = 0.0f;
            v39 = at<s16>(v5, 204) ^ 0x80000000;
            v30 = 0.0f;
            v31 = 100.0f;
            at<f32>(v5, 276) = (f64)(s32)(((u32)(s64)(v39)) ^ 0x80000000);
            v32 = at<u16>(v5, 194);
            v38 = at<s16>(v5, 202) ^ 0x80000000;
            make_eparts( v32, v23, v29, v30, (f32)((f32)((f64)(s32)(((u32)(s64)(v38)) ^ 0x80000000)) / (f32)v31), P(v5 + 40), nullptr, P(v5 + 276), P(t));
          }
        }
        else
        {
          at<u16>(v5, 236) = P(mem<u16>(v5));
          at<u32>(v5, 244) = P(v5 + 12);
          at<u16>(v5, 248) = P(at<u16>(v5, 196));
          at<u16>(v5, 250) = P(at<u16>(v5, 198));
          at<u32>(v5, 240) = P(&v5[48 * at<s16>(v5, 200) + 40]);
          at<u16>(v5, 254) = P(at<u16>(v5, 202));
          at<u32>(v5, 256) = P(at<s16>(v5, 204));
          at<u16>(v5, 252) = P(at<u16>(v5, 206));
          at<u32>(v5, 260) = P(mem<u32>(v6 + 28) + at<u32>(v5, 8));
          at<u32>(v5, 264) = 0;
          make_lparts(at<u16>(v5, 194), P(v5 + 236), P(t));
          result = (s32)(gc<u8>(0x80374DC0)) + 8 * at<s16>(v5, 194);
          if ( at<u16>(v5, 206) )
            v22 = at<u32>(v5, 8) + mem<u32>(result - 20444);
          else
            v22 = at<u32>(v5, 8) + mem<u32>(result - 20448);
          at<u32>(v5, 8) = P(v22);
        }
      }
      else
      {
        v17 = 0.0f;
        v19 = 0.0f;
        v39 = at<s16>(v5, 204) ^ 0x80000000;
        v20 = 0.0f;
        v21 = 1.0f;
        at<f32>(v5, 268) = (f64)(s32)(((u32)(s64)(v39)) ^ 0x80000000);
        v38 = at<s16>(v5, 202) ^ 0x80000000;
        at<f32>(v5, 272) = (f64)(s32)(((u32)(s64)(v38)) ^ 0x80000000);
        result = make_particle( at<u16>(v5, 194), v17, v19, v20, v21, P(v5 + 40), P(&t->at<u8>(16)), P(v5 + 268), P(t));
      }
      at<u16>(v5, 194) = -1;
    }
    if ( !at<u16>(v5, 188) )
      goto LABEL_28;
  }
  do_seq3(P(v5 + 184));
  if ( at<u16>(v5, 190) == 1 )
    kill_task(P(t));
LABEL_28:
  return;
}

// 801651C4 make_laser__FsP10LASER_INFOP7task_st
s32 make_laser(s16 a1, u8* a2, task_st* t) {
    u8* task__FPFP7task_st_vP7task_stUl = nullptr;
    u32* v6 = nullptr;
    s32 v7 = 0;

  task__FPFP7task_st_vP7task_stUl = P((u8*)make_task(laser, P(t), 0x24290001u));
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 16) = -1;
  v6 = P((gc<u8>(0x80374BB0)));
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 24) = P(a1);
  v7 = 0;
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 256) = P(a2);
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 28) = 0;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 30) = 0;
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 32) = 0;
  do
  {
    if ( a1 == mem<u32>(v6) )
      return (mem<s32>(gc<u8>(0x80374BB0) + 4 * (4 * v7 + 1)) + 31) & 0xFFFFFFE0;
    ++v7;
    v6 += 4;
  }
  while ( v7 <= 50 );
  return -1;
}

// 80165284 lens_flare__Fv
s32 lens_flare() {
    alignas(8) u8 frame_[2560] = {};  // original stack layout
    u8 (&v34)[28] = *reinterpret_cast<u8 (*)[28]>(frame_ + 8);
    u8 (&v35)[24] = *reinterpret_cast<u8 (*)[24]>(frame_ + 36);
    MATRIX (&v36)[52] = *reinterpret_cast<MATRIX (*)[52]>(frame_ + 60);
    s32& v38 = *reinterpret_cast<s32*>(frame_ + 116);
    s32& v40 = *reinterpret_cast<s32*>(frame_ + 124);
    s32& v42 = *reinterpret_cast<s32*>(frame_ + 132);
    s32& v44 = *reinterpret_cast<s32*>(frame_ + 140);
    f64& v45 = *reinterpret_cast<f64*>(frame_ + 144);
    f64& v46 = *reinterpret_cast<f64*>(frame_ + 152);
    s32 result = 0;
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
    f32* v14 = nullptr;
    u16* v15 = nullptr;
    f64 v16 = 0;
    f64 v17 = 0;
    f64 v18 = 0;
    f64 v19 = 0;
    s32 v20 = 0;
    f64 v21 = 0;
    f64 v22 = 0;
    f64 v23 = 0;
    f64 v24 = 0;
    s32 v25 = 0;
    f32* v26 = nullptr;
    s16* v27 = nullptr;
    s32 v28 = 0;
    s16 v29 = 0;
    f64 v30 = 0;

  result = (s32)&g_frameCount;
  if ( !g_gameDisp2 )
  {
    if ( !g_pauseCount )
    {
      v4 = G<f32>(0x80564060);
      v5 = G<f32>(0x8056405C);
      v6 = G<f32>(0x80564058);
      set_projection(g_persp);
      GXGetProjectionv(P(v34));
      GXGetViewportv(P(v35));
      unit_matrix(P(v36));
      mul_matrix(P(&G<u8>(0x804A40D0)), P(v36), P(v36));
      GXProject(v6, v5, v4, reinterpret_cast<const float(*)[4]>(v36), reinterpret_cast<const f32*>(v34), reinterpret_cast<const f32*>(v35), reinterpret_cast<f32*>(&G<f32>(0x80564064)), reinterpret_cast<f32*>(&G<f32>(0x80564068)), reinterpret_cast<f32*>(&G<f32>(0x8056406C)));
      set_projection(0.0f);
      v7 = G<f32>(0x80564064);
      G<u8>(0x805640A0) = 0;
      G<u8>(0x805640A1) = 0;
      if ( 1.0f < (f64)G<f32>(0x80564064) && v7 < 638.0f )
      {
        v8 = G<f32>(0x80564068);
        if ( 1.0f < (f64)G<f32>(0x80564068) && v8 < 446.0f )
        {
          G<f32>(0x805ABE2C) = 1.0f;
          v38 = (s32)v7;
          v40 = (s32)v8;
          GXPeekZ((s32)v7, (s32)v8, P(&G<s32>(0x8056409C)));
          if ( (u32)G<s32>(0x8056409C) >= 0xFF0000 )
          {
            G<u8>(0x805640A0) = 1;
            G<u8>(0x805640A1) = 1;
            G<s16>(0x80564098) += 30;
            if ( G<s16>(0x80564098) > 255 )
              G<s16>(0x80564098) = 255;
          }
          else
          {
            G<u8>(0x805640A0) = 0;
            G<u8>(0x805640A1) = 0;
          }
        }
      }
      v9 = (f32)(223.0f - G<f32>(0x80564068));
      if ( v9 < 0.0f )
        v10 = -v9;
      else
        v10 = (f32)(223.0f - G<f32>(0x80564068));
      if ( v9 < 0.0f )
        v9 = -v9;
      v11 = (f32)(319.0f - G<f32>(0x80564064));
      if ( v11 < 0.0f )
        v12 = -v11;
      else
        v12 = (f32)(319.0f - G<f32>(0x80564064));
      if ( v11 < 0.0f )
        v11 = -v11;
      v13 = (f32)ppc_fmadds((f32)v11, (f32)v12, (f32)((f32)v9 * (f32)v10));
      v14 = P((f32*)(gc<u8>(0x80374FD8)));
      v15 = P(&G<u8>(0x80564048));
      v16 = 320.0f;
      G<f32>(0x805ABE20) = v13;
      G<f32>(0x805ABE24) = 151490.0f;
      v18 = 100.0f;
      v19 = 224.0f;
      G<f32>(0x805ABE28) = ppc_fnmsubs(0.4f, (f32)((f32)v13 / 151490.0f), 1.2f);
      v17 = 2.0f;
      v20 = 3;
      do
      {
        v21 = (f32)((f32)v17 * mem<f32>(v14 + (1)));
        v22 = (f32)((f32)v17 * mem<f32>(v14 + (4)));
        v23 = (f32)((f32)v17 * mem<f32>(v14 + (7)));
        v24 = (f32)(G<f32>(0x80564064) + (f32)((f32)((f32)((f32)v16 - G<f32>(0x80564064)) * (f32)((f32)v17 * mem<f32>(v14 + (1)))) / (f32)v18));
        v14 += 9;
        v40 = (s32)v24;
        mem<u16>(v15 + (22)) = P((s32)v24);
        v38 = (s32)(f32)(G<f32>(0x80564068) + (f32)((f32)((f32)((f32)v19 - G<f32>(0x80564068)) * (f32)v21) / (f32)v18));
        mem<u16>(v15 + (31)) = P(v38);
        v42 = (s32)(f32)(G<f32>(0x80564064) + (f32)((f32)((f32)((f32)v16 - G<f32>(0x80564064)) * (f32)v22) / (f32)v18));
        mem<u16>(v15 + (23)) = P(v42);
        v44 = (s32)(f32)(G<f32>(0x80564068) + (f32)((f32)((f32)((f32)v19 - G<f32>(0x80564068)) * (f32)v22) / (f32)v18));
        mem<u16>(v15 + (32)) = P(v44);
        v45 = (s32)(f32)(G<f32>(0x80564064) + (f32)((f32)((f32)((f32)v16 - G<f32>(0x80564064)) * (f32)v23) / (f32)v18));
        mem<u16>(v15 + (24)) = P((u16)(s64)(v45));
        v46 = (s32)(f32)(G<f32>(0x80564068) + (f32)((f32)((f32)((f32)v19 - G<f32>(0x80564068)) * (f32)v23) / (f32)v18));
        mem<u16>(v15 + (33)) = P((u16)(s64)(v46));
        v15 += 3;
        --v20;
      }
      while ( v20 );
      if ( !G<u8>(0x805640A1) )
      {
        G<s16>(0x80564098) -= 13;
        if ( G<s16>(0x80564098) < 0 )
          G<s16>(0x80564098) = 0;
      }
    }
    result = (s32)&G<u8>(0x80560000);
    if ( G<f32>(0x8056406C) < (f64)1.0f )
    {
      if ( G<u8>(0x805640A0) )
      {
        v46 = (s32)(f32)(255.0f * G<f32>(0x805ABE2C));
        draw_sprite_custom( G<f32>(0x80564064), G<f32>(0x80564068), (f32)(mem<f32>(gc<u8>(0x8037504C)) * G<f32>(0x805ABE2C)), mem<s32>(gc<u8>(0x80375044)), (u8)(s64)(v46) | ((u32)(s64)(v46) << 8) & 0xFF00 | ((u32)(s64)(v46) << 24) | ((u32)(s64)(v46) << 16) & 0xFF0000, 20);
      }
      v25 = 0;
      v26 = P((f32*)(gc<u8>(0x80374FD8)));
      v27 = P((s16*)&G<u8>(0x80564048));
      do
      {
        v28 = mem<s16>(v27 + (31));
        v46 = mem<s16>(v27 + (22)) ^ 0x80000000;
        v29 = mem<u32>(v26);
        v45 = v28 ^ 0x80000000;
        if ( v25 )
        {
          v30 = mem<f32>(v26 + (2));
          result = draw_sprite_custom( (f32)((f64)(s32)(((u32)(s64)(v46)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v45)) ^ 0x80000000)), v30, v29, (u8)G<s16>(0x80564098) | (G<s16>(0x80564098) << 8) & 0xFF00 | (G<s16>(0x80564098) << 24) | (G<s16>(0x80564098) << 16) & 0xFF0000, 20);
        }
        else
        {
          result = draw_sprite_custom( (f32)((f64)(s32)(((u32)(s64)(v46)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v45)) ^ 0x80000000)), (f32)(G<f32>(0x805ABE28) * mem<f32>(v26 + (2))), v29, (u8)G<s16>(0x80564098) | (G<s16>(0x80564098) << 8) & 0xFF00 | (G<s16>(0x80564098) << 24) | (G<s16>(0x80564098) << 16) & 0xFF0000, 20);
        }
        ++v25;
        ++v27;
        v26 += 3;
      }
      while ( v25 < 9 );
    }
  }
  return result;
}

// 801657D8 init_lens_flare__Ffff
s32 init_lens_flare(f64 a1, f64 a2, f64 a3) {
  G<f32>(0x80564058) = a1;
  G<f32>(0x8056405C) = a2;
  G<f32>(0x80564060) = a3;
  G<s16>(0x80564098) = 0;
  return (s32)&G<u8>(0x80564048);
}

// 801657F8 draw_sprite_custom__FfffsUli
s32 draw_sprite_custom(f64 a1, f64 a2, f64 a3, s16 a4, u32 a5, s32 a6) {
    alignas(8) u8 frame_[1008] = {};  // original stack layout
    f32& v38 = *reinterpret_cast<f32*>(frame_ + 8);
    f32& v39 = *reinterpret_cast<f32*>(frame_ + 12);
    f32& v40 = *reinterpret_cast<f32*>(frame_ + 16);
    u32& v41 = *reinterpret_cast<u32*>(frame_ + 20);
    f32& v42 = *reinterpret_cast<f32*>(frame_ + 24);
    f32& v43 = *reinterpret_cast<f32*>(frame_ + 28);
    f32& v44 = *reinterpret_cast<f32*>(frame_ + 32);
    f32& v45 = *reinterpret_cast<f32*>(frame_ + 36);
    f32& v46 = *reinterpret_cast<f32*>(frame_ + 40);
    u32& v47 = *reinterpret_cast<u32*>(frame_ + 44);
    f32& v48 = *reinterpret_cast<f32*>(frame_ + 48);
    f32& v49 = *reinterpret_cast<f32*>(frame_ + 52);
    f32& v50 = *reinterpret_cast<f32*>(frame_ + 56);
    f32& v51 = *reinterpret_cast<f32*>(frame_ + 60);
    f32& v52 = *reinterpret_cast<f32*>(frame_ + 64);
    u32& v53 = *reinterpret_cast<u32*>(frame_ + 68);
    f32& v54 = *reinterpret_cast<f32*>(frame_ + 72);
    f32& v55 = *reinterpret_cast<f32*>(frame_ + 76);
    f32& v56 = *reinterpret_cast<f32*>(frame_ + 80);
    f32& v57 = *reinterpret_cast<f32*>(frame_ + 84);
    f32& v58 = *reinterpret_cast<f32*>(frame_ + 88);
    u32& v59 = *reinterpret_cast<u32*>(frame_ + 92);
    f32& v60 = *reinterpret_cast<f32*>(frame_ + 96);
    f32& v61 = *reinterpret_cast<f32*>(frame_ + 100);
    f32& v62 = *reinterpret_cast<f32*>(frame_ + 104);
    f32& v63 = *reinterpret_cast<f32*>(frame_ + 108);
    f32& v64 = *reinterpret_cast<f32*>(frame_ + 112);
    u32& v65 = *reinterpret_cast<u32*>(frame_ + 116);
    f32& v66 = *reinterpret_cast<f32*>(frame_ + 120);
    f32& v67 = *reinterpret_cast<f32*>(frame_ + 124);
    f32& v68 = *reinterpret_cast<f32*>(frame_ + 128);
    f32& v69 = *reinterpret_cast<f32*>(frame_ + 132);
    f32& v70 = *reinterpret_cast<f32*>(frame_ + 136);
    u32& v71 = *reinterpret_cast<u32*>(frame_ + 140);
    f32& v72 = *reinterpret_cast<f32*>(frame_ + 144);
    f32& v73 = *reinterpret_cast<f32*>(frame_ + 148);
    f32& v74 = *reinterpret_cast<f32*>(frame_ + 152);
    f32& v75 = *reinterpret_cast<f32*>(frame_ + 156);
    f32& v76 = *reinterpret_cast<f32*>(frame_ + 160);
    u32& v77 = *reinterpret_cast<u32*>(frame_ + 164);
    f32& v78 = *reinterpret_cast<f32*>(frame_ + 168);
    f32& v79 = *reinterpret_cast<f32*>(frame_ + 172);
    f32& v80 = *reinterpret_cast<f32*>(frame_ + 176);
    f32& v81 = *reinterpret_cast<f32*>(frame_ + 180);
    f32& v82 = *reinterpret_cast<f32*>(frame_ + 184);
    u32& v83 = *reinterpret_cast<u32*>(frame_ + 188);
    f32& v84 = *reinterpret_cast<f32*>(frame_ + 192);
    f32& v85 = *reinterpret_cast<f32*>(frame_ + 196);
    f32& v86 = *reinterpret_cast<f32*>(frame_ + 200);
    f32& v87 = *reinterpret_cast<f32*>(frame_ + 204);
    f32& v88 = *reinterpret_cast<f32*>(frame_ + 208);
    u32& v89 = *reinterpret_cast<u32*>(frame_ + 212);
    f32& v90 = *reinterpret_cast<f32*>(frame_ + 216);
    f32& v91 = *reinterpret_cast<f32*>(frame_ + 220);
    f32& v92 = *reinterpret_cast<f32*>(frame_ + 224);
    f32& v93 = *reinterpret_cast<f32*>(frame_ + 228);
    f32& v94 = *reinterpret_cast<f32*>(frame_ + 232);
    u32& v95 = *reinterpret_cast<u32*>(frame_ + 236);
    f32& v96 = *reinterpret_cast<f32*>(frame_ + 240);
    f32& v97 = *reinterpret_cast<f32*>(frame_ + 244);
    f32& v98 = *reinterpret_cast<f32*>(frame_ + 248);
    f32& v99 = *reinterpret_cast<f32*>(frame_ + 252);
    f32& v100 = *reinterpret_cast<f32*>(frame_ + 256);
    u32& v101 = *reinterpret_cast<u32*>(frame_ + 260);
    f32& v102 = *reinterpret_cast<f32*>(frame_ + 264);
    f32& v103 = *reinterpret_cast<f32*>(frame_ + 268);
    f32& v104 = *reinterpret_cast<f32*>(frame_ + 272);
    f32& v105 = *reinterpret_cast<f32*>(frame_ + 276);
    f32& v106 = *reinterpret_cast<f32*>(frame_ + 280);
    u32& v107 = *reinterpret_cast<u32*>(frame_ + 284);
    f32& v108 = *reinterpret_cast<f32*>(frame_ + 288);
    f32& v109 = *reinterpret_cast<f32*>(frame_ + 292);
    f32& v110 = *reinterpret_cast<f32*>(frame_ + 296);
    f32& v111 = *reinterpret_cast<f32*>(frame_ + 300);
    f32& v112 = *reinterpret_cast<f32*>(frame_ + 304);
    u32& v113 = *reinterpret_cast<u32*>(frame_ + 308);
    f32& v114 = *reinterpret_cast<f32*>(frame_ + 312);
    f32& v115 = *reinterpret_cast<f32*>(frame_ + 316);
    f32& v116 = *reinterpret_cast<f32*>(frame_ + 320);
    f32& v117 = *reinterpret_cast<f32*>(frame_ + 324);
    f32& v118 = *reinterpret_cast<f32*>(frame_ + 328);
    u32& v119 = *reinterpret_cast<u32*>(frame_ + 332);
    f32& v120 = *reinterpret_cast<f32*>(frame_ + 336);
    f32& v121 = *reinterpret_cast<f32*>(frame_ + 340);
    f32& v122 = *reinterpret_cast<f32*>(frame_ + 344);
    f32& v123 = *reinterpret_cast<f32*>(frame_ + 348);
    f32& v124 = *reinterpret_cast<f32*>(frame_ + 352);
    u32& v125 = *reinterpret_cast<u32*>(frame_ + 356);
    f32& v126 = *reinterpret_cast<f32*>(frame_ + 360);
    f32& v127 = *reinterpret_cast<f32*>(frame_ + 364);
    f32& v128 = *reinterpret_cast<f32*>(frame_ + 368);
    f32& v129 = *reinterpret_cast<f32*>(frame_ + 372);
    f32& v130 = *reinterpret_cast<f32*>(frame_ + 376);
    u32& v131 = *reinterpret_cast<u32*>(frame_ + 380);
    f32& v132 = *reinterpret_cast<f32*>(frame_ + 384);
    f32& v133 = *reinterpret_cast<f32*>(frame_ + 388);
    s64& v134 = *reinterpret_cast<s64*>(frame_ + 392);
    f64& v135 = *reinterpret_cast<f64*>(frame_ + 400);
    s64& v136 = *reinterpret_cast<s64*>(frame_ + 408);
    f64& v137 = *reinterpret_cast<f64*>(frame_ + 416);
    f64& v138 = *reinterpret_cast<f64*>(frame_ + 424);
    f64& v139 = *reinterpret_cast<f64*>(frame_ + 432);
    f64& v140 = *reinterpret_cast<f64*>(frame_ + 440);
    f64& v141 = *reinterpret_cast<f64*>(frame_ + 448);
    f64& v142 = *reinterpret_cast<f64*>(frame_ + 456);
    f64& v143 = *reinterpret_cast<f64*>(frame_ + 464);
    s64& v144 = *reinterpret_cast<s64*>(frame_ + 472);
    f64& v145 = *reinterpret_cast<f64*>(frame_ + 480);
    s64& v146 = *reinterpret_cast<s64*>(frame_ + 488);
    f64& v147 = *reinterpret_cast<f64*>(frame_ + 496);
    f64& v148 = *reinterpret_cast<f64*>(frame_ + 504);
    s64& v149 = *reinterpret_cast<s64*>(frame_ + 512);
    s64& v150 = *reinterpret_cast<s64*>(frame_ + 520);
    f64& v151 = *reinterpret_cast<f64*>(frame_ + 528);
    f64& v152 = *reinterpret_cast<f64*>(frame_ + 536);
    f64& v153 = *reinterpret_cast<f64*>(frame_ + 544);
    f64& v154 = *reinterpret_cast<f64*>(frame_ + 552);
    f64& v155 = *reinterpret_cast<f64*>(frame_ + 560);
    f64& v156 = *reinterpret_cast<f64*>(frame_ + 568);
    f64& v157 = *reinterpret_cast<f64*>(frame_ + 576);
    f64& v158 = *reinterpret_cast<f64*>(frame_ + 584);
    f64& v159 = *reinterpret_cast<f64*>(frame_ + 592);
    f64& v160 = *reinterpret_cast<f64*>(frame_ + 600);
    f64& v161 = *reinterpret_cast<f64*>(frame_ + 608);
    f64& v162 = *reinterpret_cast<f64*>(frame_ + 616);
    f64& v163 = *reinterpret_cast<f64*>(frame_ + 624);
    f64& v164 = *reinterpret_cast<f64*>(frame_ + 632);
    f64& v165 = *reinterpret_cast<f64*>(frame_ + 640);
    f64& v166 = *reinterpret_cast<f64*>(frame_ + 648);
    f64& v167 = *reinterpret_cast<f64*>(frame_ + 656);
    f64& v168 = *reinterpret_cast<f64*>(frame_ + 664);
    f64& v169 = *reinterpret_cast<f64*>(frame_ + 672);
    f64& v170 = *reinterpret_cast<f64*>(frame_ + 680);
    f64& v171 = *reinterpret_cast<f64*>(frame_ + 688);
    f64& v172 = *reinterpret_cast<f64*>(frame_ + 696);
    f64& v173 = *reinterpret_cast<f64*>(frame_ + 704);
    f64& v174 = *reinterpret_cast<f64*>(frame_ + 712);
    f64& v175 = *reinterpret_cast<f64*>(frame_ + 720);
    f64& v176 = *reinterpret_cast<f64*>(frame_ + 728);
    f64& v177 = *reinterpret_cast<f64*>(frame_ + 736);
    f64& v178 = *reinterpret_cast<f64*>(frame_ + 744);
    f64& v179 = *reinterpret_cast<f64*>(frame_ + 752);
    f64& v180 = *reinterpret_cast<f64*>(frame_ + 760);
    f64& v181 = *reinterpret_cast<f64*>(frame_ + 768);
    f64& v182 = *reinterpret_cast<f64*>(frame_ + 776);
    f64& v183 = *reinterpret_cast<f64*>(frame_ + 784);
    f64& v184 = *reinterpret_cast<f64*>(frame_ + 792);
    f64& v185 = *reinterpret_cast<f64*>(frame_ + 800);
    f64& v186 = *reinterpret_cast<f64*>(frame_ + 808);
    f64& v187 = *reinterpret_cast<f64*>(frame_ + 816);
    f64& v188 = *reinterpret_cast<f64*>(frame_ + 824);
    f64& v189 = *reinterpret_cast<f64*>(frame_ + 832);
    f64& v190 = *reinterpret_cast<f64*>(frame_ + 840);
    f64& v191 = *reinterpret_cast<f64*>(frame_ + 848);
    f64& v192 = *reinterpret_cast<f64*>(frame_ + 856);
    f64& v193 = *reinterpret_cast<f64*>(frame_ + 864);
    f64& v194 = *reinterpret_cast<f64*>(frame_ + 872);
    f64& v195 = *reinterpret_cast<f64*>(frame_ + 880);
    f64& v196 = *reinterpret_cast<f64*>(frame_ + 888);
    f64& v197 = *reinterpret_cast<f64*>(frame_ + 896);
    f64& v198 = *reinterpret_cast<f64*>(frame_ + 904);
    f64& v199 = *reinterpret_cast<f64*>(frame_ + 912);
    char* v16 = nullptr;
    s32 v17 = 0;
    u32 v18 = 0;
    u32 v19 = 0;
    u32 v20 = 0;
    s32 v21 = 0;
    u32 v22 = 0;
    s32 v23 = 0;
    u32 v24 = 0;
    u64 v25 = 0;
    s32 result = 0;
    s32 v27 = 0;
    u32 v28 = 0;
    u32 v29 = 0;
    u32 v30 = 0;
    s32 v31 = 0;
    s32 v32 = 0;
    u64 v33 = 0;

  set_render_state(2);
  set_render_state(3);
  set_render_state(6);
  set_render_state(10);
  set_render_state(12);
  set_render_state(a6);
  v16 = P((gc<u8>(0x80375050) + (24 * a4)));
  if ( mem<u32>(reinterpret_cast<u8*>(v16) + 20) )
  {
    v27 = mem<s16>(reinterpret_cast<u8*>(v16) + 12);
    v28 = mem<u16>(reinterpret_cast<u8*>(v16) + 8);
    v29 = mem<u16>(reinterpret_cast<u8*>(v16) + 10);
    v30 = (mem<s16>(reinterpret_cast<u8*>(v16) + 16) - 1) ^ 0x80000000;
    v31 = mem<s16>(reinterpret_cast<u8*>(v16) + 18) - 1;
    v149 = (u32)(mem<u16>(reinterpret_cast<u8*>(v16) + 8));
    v148 = (u32)(v30);
    v32 = mem<s16>(reinterpret_cast<u8*>(v16) + 14);
    v147 = (u32)(v29);
    v146 = v31 ^ 0x80000000;
    v145 = (v28 + v27 - 1) ^ 0x80000000;
    mem<f64>(&v144) = v148;
    v143 = v147;
    v142 = v31 ^ 0x80000000;
    v151 = v27 ^ 0x80000000;
    v150 = v32 ^ 0x80000000;
    v40 = 0.0f;
    v41 = a5;
    v42 = (f32)((f64)(u32)((u32)(s64)(v149))) / (f32)((f64)(s32)(((u32)(s64)(v148)) ^ 0x80000000));
    v43 = (f32)((f64)(u32)((u32)(s64)(v147))) / (f32)((f64)(s32)(((u32)(s64)(v146)) ^ 0x80000000));
    v44 = a1;
    v46 = 0.0f;
    v47 = a5;
    v48 = (f32)((f64)(s32)(((u32)(s64)(v145)) ^ 0x80000000)) / (f32)((f64)(s32)(((u32)(s64)(v148)) ^ 0x80000000));
    v49 = (f32)((f64)(u32)((u32)(s64)(v147))) / (f32)((f64)(s32)(((u32)(s64)(v142)) ^ 0x80000000));
    v38 = (f32)a1 - (f32)((f32)((f64)(s32)(((u32)(s64)(v151)) ^ 0x80000000)) * (f32)a3);
    v39 = (f32)a2 - (f32)((f32)((f64)(s32)(((u32)(s64)(v150)) ^ 0x80000000)) * (f32)a3);
    v45 = v39;
    v141 = (u32)(v28);
    v140 = v148;
    v139 = (u32)((v29 + v32 - 1) ^ 0x80000000);
    v138 = (u32)(v31 ^ 0x80000000);
    v137 = (u32)((u32)(s64)(v145));
    mem<f64>(&v136) = v148;
    v135 = (v29 + v32 - 1) ^ 0x80000000;
    mem<f64>(&v134) = v138;
    v152 = v141;
    v153 = v148;
    v50 = v38;
    v51 = a2;
    v52 = 0.0f;
    v53 = a5;
    v54 = (f32)((f64)(u32)((u32)(s64)(v141))) / (f32)((f64)(s32)(((u32)(s64)(v148)) ^ 0x80000000));
    v55 = (f32)((f64)(s32)(((u32)(s64)(v139)) ^ 0x80000000)) / (f32)((f64)(s32)(((u32)(s64)(v138)) ^ 0x80000000));
    v56 = a1;
    v57 = a2;
    v58 = 0.0f;
    v59 = a5;
    v60 = (f32)((f64)(s32)(((u32)(s64)(v137)) ^ 0x80000000)) / (f32)((f64)(s32)(((u32)(s64)(v148)) ^ 0x80000000));
    v61 = (f32)((f64)(s32)(((u32)(s64)(v135)) ^ 0x80000000)) / (f32)((f64)(s32)(((u32)(s64)(v138)) ^ 0x80000000));
    v62 = a1;
    v63 = v39;
    v64 = 0.0f;
    v65 = a5;
    v66 = v54;
    v154 = (u32)((u32)(s64)(v135));
    v155 = v138;
    v156 = v141;
    v157 = v148;
    v158 = v147;
    v159 = v138;
    v160 = v137;
    v161 = v148;
    v162 = v154;
    v163 = v138;
    v67 = (f32)((f64)(s32)(((u32)(s64)(v154)) ^ 0x80000000)) / (f32)((f64)(s32)(((u32)(s64)(v138)) ^ 0x80000000));
    v68 = (f32)a1 + (f32)((f32)((f64)(s32)(((u32)(s64)(v151)) ^ 0x80000000)) * (f32)a3);
    v69 = v39;
    v70 = 0.0f;
    v71 = a5;
    v72 = v54;
    v73 = (f32)((f64)(u32)((u32)(s64)(v147))) / (f32)((f64)(s32)(((u32)(s64)(v138)) ^ 0x80000000));
    v74 = a1;
    v75 = a2;
    v76 = 0.0f;
    v77 = a5;
    v78 = v60;
    v79 = v67;
    v164 = v137;
    v165 = v148;
    v166 = v147;
    v167 = v138;
    v168 = v137;
    v169 = v148;
    v170 = v147;
    v171 = v138;
    v172 = v137;
    v173 = v148;
    v80 = v68;
    v81 = a2;
    v82 = 0.0f;
    v83 = a5;
    v84 = v60;
    v85 = v73;
    v86 = v38;
    v87 = a2;
    v88 = 0.0f;
    v89 = a5;
    v90 = v60;
    v91 = v73;
    v92 = a1;
    v93 = a2;
    v94 = 0.0f;
    v95 = a5;
    v96 = v60;
    v174 = v154;
    v175 = v138;
    v176 = v141;
    v177 = v148;
    v178 = v147;
    v179 = v138;
    v180 = v141;
    v181 = v148;
    v182 = v154;
    v183 = v138;
    v97 = v67;
    v98 = v38;
    v99 = (f32)a2 + (f32)((f32)((f64)(s32)(((u32)(s64)(v150)) ^ 0x80000000)) * (f32)a3);
    v100 = 0.0f;
    v101 = a5;
    v102 = v54;
    v103 = v73;
    v104 = a1;
    v105 = v99;
    v106 = 0.0f;
    v107 = a5;
    v108 = v54;
    v109 = v67;
    v184 = v137;
    v33 = mem<u64>(v16);
    v185 = v148;
    v186 = v139;
    v187 = v138;
    v188 = v141;
    v189 = v148;
    v190 = v139;
    v191 = v138;
    v192 = v137;
    v193 = v148;
    v194 = v147;
    v195 = v138;
    v196 = v141;
    v197 = v148;
    v198 = v147;
    v199 = v138;
    v110 = a1;
    v111 = a2;
    v112 = 0.0f;
    v113 = a5;
    v114 = v60;
    v115 = v55;
    v116 = v68;
    v117 = a2;
    v118 = 0.0f;
    v119 = a5;
    v120 = v54;
    v121 = v55;
    v122 = a1;
    v123 = v99;
    v124 = 0.0f;
    v125 = a5;
    v126 = v60;
    v127 = v73;
    v128 = v68;
    v129 = v99;
    v130 = 0.0f;
    v131 = a5;
    v132 = v54;
    v133 = v73;
    set_current_texture(v33, 0);
    set_texel_offset(0.0f, 0.0f);
    draw_poly(P(&v38), 4, 4);
  }
  else
  {
    v17 = mem<s16>(reinterpret_cast<u8*>(v16) + 12);
    v18 = mem<u16>(reinterpret_cast<u8*>(v16) + 8);
    v19 = mem<u16>(reinterpret_cast<u8*>(v16) + 10);
    v20 = (mem<s16>(reinterpret_cast<u8*>(v16) + 16) - 1) ^ 0x80000000;
    v21 = mem<s16>(reinterpret_cast<u8*>(v16) + 18) - 1;
    v136 = (u32)(mem<u16>(reinterpret_cast<u8*>(v16) + 8));
    v22 = v21 ^ 0x80000000;
    v137 = (u32)(v20);
    v23 = mem<s16>(reinterpret_cast<u8*>(v16) + 14);
    v138 = (u32)(v19);
    v139 = v21 ^ 0x80000000;
    v140 = (v18 + v17 - 1) ^ 0x80000000;
    v141 = v137;
    v142 = v138;
    v143 = v21 ^ 0x80000000;
    v134 = (u32)(v17 ^ 0x80000000);
    v135 = v23 ^ 0x80000000;
    v40 = 0.0f;
    v41 = a5;
    v42 = (f32)((f64)(u32)((u32)(s64)(v136))) / (f32)((f64)(s32)(((u32)(s64)(v137)) ^ 0x80000000));
    v43 = (f32)((f64)(u32)((u32)(s64)(v138))) / (f32)((f64)(s32)(((u32)(s64)(v139)) ^ 0x80000000));
    v46 = 0.0f;
    v47 = a5;
    v48 = (f32)((f64)(s32)(((u32)(s64)(v140)) ^ 0x80000000)) / (f32)((f64)(s32)(((u32)(s64)(v137)) ^ 0x80000000));
    v49 = (f32)((f64)(u32)((u32)(s64)(v138))) / (f32)((f64)(s32)(((u32)(s64)(v143)) ^ 0x80000000));
    v38 = ppc_fnmsubs((f32)((f32)((f64)(s32)(((u32)(s64)(v134)) ^ 0x80000000)) * (f32)a3), 0.5f, (f32)a1);
    v39 = ppc_fnmsubs((f32)((f32)((f64)(s32)(((u32)(s64)(v135)) ^ 0x80000000)) * (f32)a3), 0.5f, (f32)a2);
    v45 = v39;
    v44 = (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v134)) ^ 0x80000000)) * (f32)a3) - (f32)ppc_fmsubs((f32)((f32)((f64)(s32)(((u32)(s64)(v134)) ^ 0x80000000)) * (f32)a3), 0.5f, (f32)a1)) - 1.0f;
    v144 = (u32)(v18);
    v24 = (v19 + v23 - 1) ^ 0x80000000;
    v25 = mem<u64>(v16);
    v145 = v137;
    v146 = (u32)(v24);
    v147 = (u32)(v22);
    v148 = (u32)((u32)(s64)(v140));
    mem<f64>(&v149) = v137;
    v150 = v146;
    v151 = v147;
    v50 = v38;
    v51 = (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v135)) ^ 0x80000000)) * (f32)a3) - (f32)ppc_fmsubs((f32)((f32)((f64)(s32)(((u32)(s64)(v135)) ^ 0x80000000)) * (f32)a3), 0.5f, (f32)a2)) - 1.0f;
    v52 = 0.0f;
    v53 = a5;
    v54 = (f32)((f64)(u32)((u32)(s64)(v144))) / (f32)((f64)(s32)(((u32)(s64)(v137)) ^ 0x80000000));
    v55 = (f32)((f64)(s32)(((u32)(s64)(v146)) ^ 0x80000000)) / (f32)((f64)(s32)(((u32)(s64)(v147)) ^ 0x80000000));
    v56 = v44;
    v57 = v51;
    v58 = 0.0f;
    v59 = a5;
    v60 = (f32)((f64)(s32)(((u32)(s64)(v148)) ^ 0x80000000)) / (f32)((f64)(s32)(((u32)(s64)(v137)) ^ 0x80000000));
    v61 = v55;
    set_current_texture(v25, 0);
    set_texel_offset(0.0f, 0.0f);
    draw_poly(P(&v38), 4, 1);
  }
  return result;
}

// 801661E0 lightning00__FP7task_st
void lightning00(task_st* t) {
    s32* v2 = nullptr;
    s32 v3 = 0;
    s32 result = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    u16* v7 = nullptr;
    s32 v8 = 0;
    s32 v9 = 0;

  v2 = P(t->at<u32>(200));
  if ( !g_pauseCount )
  {
    v3 = t->at<u32>(188);
    t->at<u32>(188) = P(v3 - 1);
    if ( !v3 )
      return kill_task(P(t));
    v5 = 0;
    v6 = 0;
    while ( v5 < mem<s32>(v2) )
    {
      v7 = P((u16*)(t->at<u32>(196) + v6));
      if ( !mem<u16>(v7) )
      {
        if ( game_rand() % 3 )
          mem<u16>(v7 + (1)) = 1;
        else
          mem<u16>(v7 + (1)) = 0;
        ++mem<u16>(v7);
      }
      v6 += 236;
      ++v5;
    }
    set_beam_pos_efc_lightning(P(t));
  }
  lightning00_disp(P(t));
  v8 = 0;
  v9 = mem<s32>(v2);
  if ( mem<s32>(v2) <= 0 )
    return kill_task(P(t));
  while ( 1 )
  {
    result = t->at<u32>(196);
    if ( mem<s16>(result + v8) != -1 )
      break;
    v8 += 236;
    if ( !--v9 )
      return kill_task(P(t));
  }
  return;
}

// 801662FC lightning00_disp__FP7task_st
void lightning00_disp(task_st* t) {
    s32 v2 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    f32* v12 = nullptr;
    u8* v13 = nullptr;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    f64 v17 = 0;
    u32 v18 = 0;
    u32 a1 = reinterpret_cast<u32>(t);

  v2 = mem<u32>(a1 + 200);
  v4 = 0;
  v5 = 0;
  v6 = mem<u32>(v2);
  if ( mem<s32>(v2) > 0 )
  {
    do
    {
      a1 = P(t->at<u32>(196));
      if ( mem<u16>((a1 + (v5 + 2))) )
        ++v4;
      v5 += 236;
      --v6;
    }
    while ( v6 );
  }
  if ( v4 )
  {
    v7 = 0;
    v8 = 0;
    v9 = t->at<u32>(192);
    v10 = v9 + 204800;
    while ( v7 < (s32)(mem<u32>(v2)) )
    {
      if ( mem<u16>(t->at<u32>(196) + v8 + 2) )
      {
        v11 = 0;
        v12 = P((f32*)(t->at<u32>(196) + v8));
        do
        {
          mem<f32>(v9) = mem<f32>(v12 + (15));
          mem<f32>(v9 + 4) = mem<f32>(v12 + (16));
          mem<f32>(v9 + 8) = mem<f32>(v12 + (17));
          mem<f32>(v9 + 16) = mem<f32>(v12 + (10));
          mem<f32>(v9 + 20) = mem<f32>(v12 + (11));
          mem<f32>(v9 + 24) = mem<f32>(v12 + (12));
          mem<u32>(v9 + 12) = P(mem<u32>(v2 + 28));
          mem<u32>(v9 + 28) = P(mem<u32>(v2 + 28));
          mem<f32>(v10) = mem<f32>(v12 + (15));
          mem<f32>(v10 + 4) = mem<f32>(v12 + (16));
          mem<f32>(v10 + 8) = mem<f32>(v12 + (17));
          mem<f32>(v10 + 16) = mem<f32>(v12 + (10));
          mem<f32>(v10 + 20) = mem<f32>(v12 + (11));
          mem<f32>(v10 + 24) = mem<f32>(v12 + (12));
          mem<u32>(v10 + 12) = P(set_rgba(0xFFFFFFFF, 90));
          ++v11;
          mem<u32>(v10 + 28) = P(set_rgba(0xFFFFFFFF, 90));
          v9 += 32;
          v10 += 32;
          v12 += 5;
        }
        while ( v11 < 9 );
      }
      v8 += 236;
      ++v7;
    }
    unit_matrix(P(&t->at<u8>(204)));
    v13 = P(t->at<u32>(192));
    disp_free_polyline(P(v13), 9 * v4, P(&t->at<u8>(204)), 2, 7, 20);
    disp_free_polyline(P(v13 + 204800), 9 * v4, P(&t->at<u8>(204)), 10, 7, 20);
    v14 = 0;
    v15 = 0;
    while ( v14 < (s32)(mem<u32>(v2)) )
    {
      v16 = t->at<u32>(196) + v15;
      if ( mem<u16>(v16 + 2) == 1 )
      {
        v17 = mem<f32>(v2 + 40);
        v18 = game_rand();
        disp_sprite3d2( mem<f32>(v16 + 220), mem<f32>(v16 + 224), mem<f32>(v16 + 228), 2, 0, 6, rol32((v18 << 30) - (v18 >> 31), 2) + (v18 >> 31) + 32, v17, v17, P(mem<u32>(v2 + 32)));
      }
      v15 += 236;
      ++v14;
    }
  }
  return;
}

// 80166538 set_beam_pos__FP7task_st_0
void set_beam_pos_efc_lightning(task_st* t) {
    alignas(8) u8 frame_[368] = {};  // original stack layout
    f32& v68 = *reinterpret_cast<f32*>(frame_ + 8);
    f32& v69 = *reinterpret_cast<f32*>(frame_ + 12);
    f32& v70 = *reinterpret_cast<f32*>(frame_ + 16);
    VECTOR3D (&v71)[12] = *reinterpret_cast<VECTOR3D (*)[12]>(frame_ + 20);
    f64& v72 = *reinterpret_cast<f64*>(frame_ + 32);
    s32 v20 = 0;
    s32 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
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
    s32 v43 = 0;
    s32 v44 = 0;
    f64 v45 = 0;
    f64 v46 = 0;
    f64 v47 = 0;
    f64 v48 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v20 = 0;
  v21 = mem<u32>(a1 + 200);
  v22 = 0;
  while ( v20 < (s32)(mem<u32>(v21)) )
  {
    v23 = t->at<u32>(196) + v22;
    if ( mem<u16>(v23 + 2) )
    {
      v24 = mem<f32>(v23 + 12);
      v25 = mem<f32>(v23 + 24);
      v26 = mem<f32>(v23 + 20);
      v27 = mem<f32>(v23 + 32);
      v28 = (f32)(mem<f32>(v23 + 24) - mem<f32>(v23 + 12));
      v29 = mem<f32>(v23 + 16);
      v30 = (f32)(mem<f32>(v23 + 32) - mem<f32>(v23 + 20));
      v31 = mem<f32>(v23 + 28);
      v32 = mem<f32>(v21 + 44);
      v33 = mem<f32>(v21 + 48);
      mem<u16>(v23 + 6) = P(get_atan2(v28, v30));
      unit_matrix(P(&t->at<u8>(204)));
      rot_z_matrix(mem<u16>(v23 + 4), P(&t->at<u8>(204)));
      rot_y_matrix(mem<u16>(v23 + 6), P(&t->at<u8>(204)));
      set_vector3d(P(v71), mem<f32>(v21 + 52), 0.0f, 0.0f);
      rot_trans_vect(P(v71), P((u8*)&v68), P(&t->at<u8>(204)));
      v34 = (f32)((f32)ppc_fmadds((f32)v32, (f32)v28, (f32)v24) + v68);
      v35 = (f32)((f32)ppc_fmadds((f32)v32, (f32)((f32)v31 - (f32)v29), (f32)v29) + v69);
      v36 = (f32)((f32)ppc_fmadds((f32)v32, (f32)v30, (f32)v26) + v70);
      set_vector3d(P(v71), mem<f32>(v21 + 56), 0.0f, 0.0f);
      rot_trans_vect(P(v71), P((u8*)&v68), P(&t->at<u8>(204)));
      v38 = 1.0f;
      v37 = (f32)((f32)ppc_fmadds((f32)v33, (f32)v28, (f32)v24) + v68);
      v40 = 3.0f;
      v41 = (f32)((f32)ppc_fmadds((f32)v33, (f32)v30, (f32)v26) + v70);
      v39 = (f32)((f32)ppc_fmadds((f32)v33, (f32)((f32)v31 - (f32)v29), (f32)v29) + v69);
      v43 = v23;
      v44 = 0;
      do
      {
        v45 = (f32)((f32)v38 - mem<f32>(v43 + 36));
        v46 = (f32)ppc_fmadds((f32)v25, (f32)(mem<f32>(v43 + 36) * (f32)(mem<f32>(v43 + 36) * mem<f32>(v43 + 36))), (f32)ppc_fmadds((f32)v37, (f32)((f32)((f32)v38 - mem<f32>(v43 + 36)) * (f32)((f32)((f32)v40 * mem<f32>(v43 + 36)) * mem<f32>(v43 + 36))), (f32)ppc_fmadds((f32)v34, (f32)((f32)((f32)v38 - mem<f32>(v43 + 36)) * (f32)((f32)((f32)v40 * mem<f32>(v43 + 36)) * (f32)((f32)v38 - mem<f32>(v43 + 36)))), (f32)((f32)v24 * (f32)((f32)v45 * (f32)((f32)v45 * (f32)v45))))));
        v47 = (f32)ppc_fmadds((f32)v31, (f32)(mem<f32>(v43 + 36) * (f32)(mem<f32>(v43 + 36) * mem<f32>(v43 + 36))), (f32)ppc_fmadds((f32)v39, (f32)((f32)((f32)v38 - mem<f32>(v43 + 36)) * (f32)((f32)((f32)v40 * mem<f32>(v43 + 36)) * mem<f32>(v43 + 36))), (f32)ppc_fmadds((f32)v35, (f32)((f32)((f32)v38 - mem<f32>(v43 + 36)) * (f32)((f32)((f32)v40 * mem<f32>(v43 + 36)) * (f32)((f32)v38 - mem<f32>(v43 + 36)))), (f32)((f32)v29 * (f32)((f32)v45 * (f32)((f32)v45 * (f32)v45))))));
        v48 = (f32)ppc_fmadds((f32)v27, (f32)(mem<f32>(v43 + 36) * (f32)(mem<f32>(v43 + 36) * mem<f32>(v43 + 36))), (f32)ppc_fmadds((f32)v41, (f32)((f32)((f32)v38 - mem<f32>(v43 + 36)) * (f32)((f32)((f32)v40 * mem<f32>(v43 + 36)) * mem<f32>(v43 + 36))), (f32)ppc_fmadds((f32)v36, (f32)((f32)((f32)v38 - mem<f32>(v43 + 36)) * (f32)((f32)((f32)v40 * mem<f32>(v43 + 36)) * (f32)((f32)v38 - mem<f32>(v43 + 36)))), (f32)((f32)v26 * (f32)((f32)v45 * (f32)((f32)v45 * (f32)v45))))));
        unit_matrix(P(&t->at<u8>(204)));
        rot_z_matrix(mem<u16>(v23 + 4) + mem<u16>(v43 + 54), P(&t->at<u8>(204)));
        rot_y_matrix(mem<u16>(v23 + 6), P(&t->at<u8>(204)));
        v72 = mem<s16>(v43 + 52) ^ 0x80000000;
        set_vector3d(P(v71), (f32)((f64)(s32)(((u32)(s64)(v72)) ^ 0x80000000)), 0.0f, 0.0f);
        rot_trans_vect(P(v71), P((u8*)&v68), P(&t->at<u8>(204)));
        ++v44;
        mem<f32>(v43 + 40) = (f32)v46 + v68;
        mem<f32>(v43 + 44) = (f32)v47 + v69;
        mem<f32>(v43 + 48) = (f32)v48 + v70;
        v43 += 20;
      }
      while ( v44 < 10 );
    }
    v22 += 236;
    ++v20;
  }
  return;
}

// 801668B0 make_lightning00__FP16LIGHTNING00_INFOP7task_st
s32 make_lightning00(u8* a1, task_st* t) {
    u32* task__FPFP7task_st_vP7task_stUl = nullptr;
    s32 v9 = 0;
    f64 v10 = 0;
    s32 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    f64 v19 = 0;
    f64 v20 = 0;
    s32 v21 = 0;
    f64 v22 = 0;
    s32 v23 = 0;
    f64 v29 = 0;
    f64 v30 = 0;
    f64 v31 = 0;
    f64 v32 = 0;
    f64 v33 = 0;
    f64 v34 = 0;
    f64 v35 = 0;
    f64 v36 = 0;

  task__FPFP7task_st_vP7task_stUl = P((u32*)make_task( lightning00, P(t), 0x24290001u));
  mem<u32>(task__FPFP7task_st_vP7task_stUl + (50)) = P(a1);
  v9 = 0;
  v10 = 1000.0f;
  v11 = 0;
  v12 = 360.0;
  mem<u32>(task__FPFP7task_st_vP7task_stUl + (48)) = P(at<u32>(a1, 60));
  v13 = 0.0f;
  mem<u32>(task__FPFP7task_st_vP7task_stUl + (49)) = P(at<u32>(a1, 60) + 12800);
  while ( 1 )
  {
    v23 = mem<u32>(task__FPFP7task_st_vP7task_stUl + (50));
    if ( v9 >= (s32)(mem<u32>(v23)) )
      break;
    v14 = mem<u32>(task__FPFP7task_st_vP7task_stUl + (49)) + v11;
    mem<u16>(v14) = 0;
    mem<u16>(v14 + 4) = -16384;
    mem<u16>(v14 + 6) = 0;
    mem<u16>(v14 + 2) = 0;
    v15 = mem<u32>(v23 + 20);
    v16 = game_rand();
    mem<f32>(v14 + 12) = mem<f32>(v23 + 8);
    mem<f32>(v14 + 16) = mem<f32>(v23 + 12);
    mem<f32>(v14 + 20) = mem<f32>(v23 + 16);
    v17 = 360 * (s16)v9;
    v18 = v15 + v16 % v15;
    v29 = ((v17 / mem<u32>(v23)) << 16) ^ 0x80000000;
    v19 = get_sin((s32)(((f64)(s32)(((u32)(s64)(v29)) ^ 0x80000000)) / v12));
    v30 = v18 ^ 0x80000000;
    mem<f32>(v14 + 24) = ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v30)) ^ 0x80000000)), (f32)v19, mem<f32>(v23 + 8));
    mem<f32>(v14 + 28) = v13;
    v31 = ((v17 / mem<u32>(v23)) << 16) ^ 0x80000000;
    v20 = get_cos((s32)(((f64)(s32)(((u32)(s64)(v31)) ^ 0x80000000)) / v12));
    v21 = 0;
    v33 = v18 ^ 0x80000000;
    mem<f32>(v14 + 32) = ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v33)) ^ 0x80000000)), (f32)v20, mem<f32>(v23 + 16));
    do
    {
      v34 = rnd(111) ^ 0x80000000;
      v22 = (f32)((f32)((f64)(s32)(((u32)(s64)(v34)) ^ 0x80000000)) / (f32)v10);
      if ( v21 && v21 != 9 )
      {
        v36 = v21 ^ 0x80000000;
        mem<f32>(v14 + 36) = (f32)((f32)((f64)(s32)(((u32)(s64)(v36)) ^ 0x80000000)) / 9.0f) + (f32)v22;
        v32 = ((game_rand() % 360) << 16) ^ 0x80000000;
        mem<u16>(v14 + 54) = P((s32)(((f64)(s32)(((u32)(s64)(v32)) ^ 0x80000000)) / 360.0));
        mem<u16>(v14 + 52) = P(game_rand() % (mem<u32>(v23 + 24) * v21 / 9));
      }
      else
      {
        v35 = v21 ^ 0x80000000;
        mem<f32>(v14 + 36) = (f32)((f64)(s32)(((u32)(s64)(v35)) ^ 0x80000000)) / 9.0f;
        mem<u16>(v14 + 54) = 0;
        mem<u16>(v14 + 52) = 0;
      }
      ++v21;
      v14 += 20;
    }
    while ( v21 < 10 );
    v11 += 236;
    ++v9;
  }
  mem<u32>(task__FPFP7task_st_vP7task_stUl + (47)) = P(mem<u32>(v23 + 4));
  mem<u32>(task__FPFP7task_st_vP7task_stUl + (6)) = 0;
  return 60000;
}

// 80166BD8 muffler__FP7task_st
void muffler(task_st* t) {
    alignas(8) u8 frame_[2600] = {};  // original stack layout
    f32& v65 = *reinterpret_cast<f32*>(frame_ + 16);
    f32& v66 = *reinterpret_cast<f32*>(frame_ + 20);
    f32& v67 = *reinterpret_cast<f32*>(frame_ + 24);
    f32& v68 = *reinterpret_cast<f32*>(frame_ + 28);
    f32& v69 = *reinterpret_cast<f32*>(frame_ + 32);
    f32& v70 = *reinterpret_cast<f32*>(frame_ + 36);
    f32& v71 = *reinterpret_cast<f32*>(frame_ + 40);
    f32& v72 = *reinterpret_cast<f32*>(frame_ + 44);
    f32& v73 = *reinterpret_cast<f32*>(frame_ + 48);
    MATRIX (&v74)[48] = *reinterpret_cast<MATRIX (*)[48]>(frame_ + 52);
    MATRIX (&v75)[52] = *reinterpret_cast<MATRIX (*)[52]>(frame_ + 100);
    f64& v76 = *reinterpret_cast<f64*>(frame_ + 152);
    f64& v77 = *reinterpret_cast<f64*>(frame_ + 160);
    f64& v78 = *reinterpret_cast<f64*>(frame_ + 168);
    f64& v79 = *reinterpret_cast<f64*>(frame_ + 176);
    u8* v9 = nullptr;
    u8* v10 = nullptr;
    s32 i = 0;
    u8* v12 = nullptr;
    s32 v13 = 0;
    s32 v14 = 0;
    f32* v15 = nullptr;
    f32* v16 = nullptr;
    f64 v17 = 0;
    f64 v18 = 0;
    s32 result = 0;
    f64 v20 = 0;
    u8* v21 = nullptr;
    s32 v22 = 0;
    s32 v23 = 0;
    f32* v24 = nullptr;
    f32* v25 = nullptr;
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
    s32 v38 = 0;
    s32 v39 = 0;
    s32 v40 = 0;
    s32 v41 = 0;
    s32 v42 = 0;
    f64 v44 = 0;
    f64 v45 = 0;
    f32* v46 = nullptr;
    f32* v47 = nullptr;
    f64 v48 = 0;
    s32 v49 = 0;
    f64 v50 = 0;
    f64 v51 = 0;
    f64 v52 = 0;
    char v53 = 0;
    s32 v54 = 0;
    f64 v55 = 0;
    s16 v56 = 0;
    u64 v57 = 0;

  v9 = P(&t->at<u8>(24));
  if ( !g_pauseCount )
  {
    mul_matrix(P(&G<u8>(0x803E75C4)), P((u8*)(((u32)(g_plChr)) + 1560)), P(v75));
    trans_matrix2(0.0f, 0.0f, 0.0f, P(v75));
    mul_matrix(P(&G<u8>(0x803E75C4)), P((u8*)(((u32)(g_plChr)) + 4632)), P(v74));
    v10 = P((u8*)&v68);
    for ( i = 0; i < 2; ++i )
    {
      rot_trans_vect(P((gc<u8>(0x80375290) + 1 * (24 * at<u32>(v9, 16) + 12 * i))), P(v10), P(v74));
      v10 += 12;
    }
    if ( *v9 == 1 )
    {
      if ( (mem<s32>(gc<u8>(0x804A2060) + 4 * (0)) & 1) == 0 )
        ++at<u32>(v9, 24);
      v20 = 120.0f;
      v21 = P(v9);
      at<u32>(v9, 24) = P(rol32((at<u32>(v9, 24) << 28) - (at<u32>(v9, 24) >> 31), 4) + (at<u32>(v9, 24) >> 31));
      v22 = 0;
      at<f32>(v9, 28) = v68;
      at<f32>(v9, 32) = v69;
      at<f32>(v9, 36) = v70;
      at<f32>(v9, 148) = v71;
      at<f32>(v9, 152) = v72;
      at<f32>(v9, 156) = v73;
      do
      {
        v23 = 1;
        v24 = P((f32*)(v21 + 12));
        do
        {
          v25 = P((f32*)((char*)(gc<u8>(0x803752F0)) + 160 * at<u32>(v9, 316) + 160 * v22 + 16 * v23));
          v26 = mem<f32>(v25 + (1));
          v27 = mem<f32>(v25 + (2));
          v65 = mem<f32>(v25);
          v66 = v26;
          v67 = v27;
          rot_trans_vect(P((u8*)&v65), P((u8*)&v65), P(v75));
          v28 = (f32)((f32)(mem<f32>(v24 + (5)) + v66) - mem<f32>(v24 + (8)));
          v29 = (f32)((f32)(mem<f32>(v24 + (4)) + v65) - mem<f32>(v24 + (7)));
          v30 = (f32)((f32)(mem<f32>(v24 + (6)) + v67) - mem<f32>(v24 + (9)));
          v31 = get_sqrt((f32)ppc_fmadds((f32)v30, (f32)v30, (f32)ppc_fmadds((f32)v29, (f32)v29, (f32)((f32)v28 * (f32)v28))));
          if ( g_plMode == 1 )
          {
            if ( v31 < 1200.0f )
              v32 = (f32)(1.0f + (f32)((f32)((f32)v31 - 120.0f) / 400.0f));
            else
              v32 = 1.0f;
            v33 = v30 / 4.5;
            v34 = v28 * 0.5;
            mem<f32>(v24 + (7)) = ppc_fmadd(v29 / 3.5, v32, mem<f32>(v24 + (7)));
            mem<f32>(v24 + (8)) = ppc_fmadd(v34, v32, mem<f32>(v24 + (8)));
            mem<f32>(v24 + (9)) = ppc_fmadd(v33, v32, mem<f32>(v24 + (9)));
          }
          else
          {
            v35 = v28 / 1.5;
            v36 = 1.24;
            v32 = 1.0f;
            v37 = v30 * 0.5;
            mem<f32>(v24 + (7)) = ppc_fmadd(v29, 0.5, mem<f32>(v24 + (7)));
            mem<f32>(v24 + (8)) = mem<f32>(v24 + (8)) + v35;
            mem<f32>(v24 + (9)) = ppc_fmadd(v36, v37, mem<f32>(v24 + (9)));
          }
          if ( v31 > v20 )
          {
            if ( v32 >= 1.6f )
              v32 = 1.6f;
            if ( v31 >= 600.0f )
              v31 = 600.0f;
            mem<f32>(v24 + (8)) = ppc_fnmsubs((f32)((f32)((f32)v31 - 120.0f) / 5.0f), (f32)v32, mem<f32>(v24 + (8)));
          }
          ++v23;
          v24 += 3;
        }
        while ( v23 < 10 );
        ++v22;
        v21 += 120;
      }
      while ( v22 < 2 );
      at<u16>(v9, 334) = 1;
      if ( g_plMode )
      {
        if ( g_plMode == 1 )
        {
          if ( g_plStep )
          {
            if ( mem<u16>(((u32)(g_plChr)) + 8) == 4 && mem<s16>(((u32)(g_plChr)) + 12) < 0 )
              at<u16>(v9, 334) = 0;
          }
          else
          {
            at<u16>(v9, 334) = 0;
          }
        }
        else
        {
          at<u16>(v9, 334) = 0;
        }
      }
      else
      {
        v38 = mem<s16>(((u32)(g_plChr)) + 8);
        if ( !(u16)v38 || v38 == 1 || v38 == 6 || v38 == 7 )
          at<u16>(v9, 334) = 0;
      }
      v39 = (s8)v9[1];
      if ( v39 == 1 )
      {
        at<u16>(v9, 332) += 3;
        if ( at<s16>(v9, 332) >= 100 )
          at<u16>(v9, 332) = 100;
        if ( at<u16>(v9, 334) == 1 )
        {
          v9[1] = 0;
        }
        else
        {
          v40 = at<u32>(v9, 8);
          at<u32>(v9, 8) = P(v40 - 1);
          if ( !v40 )
            ++v9[1];
        }
      }
      else if ( v39 >= 1 )
      {
        if ( v39 < 3 )
        {
          at<u16>(v9, 332) += 3;
          if ( at<s16>(v9, 332) >= 100 )
            at<u16>(v9, 332) = 100;
          if ( at<u16>(v9, 334) == 1 )
            v9[1] = 0;
        }
      }
      else if ( v39 >= 0 )
      {
        at<u16>(v9, 332) -= 4;
        if ( at<s16>(v9, 332) <= 0 )
          at<u16>(v9, 332) = 0;
        if ( !at<u16>(v9, 334) )
        {
          at<u32>(v9, 8) = 20;
          ++v9[1];
        }
      }
      at<f32>(v9, 320) = g_plX;
      at<f32>(v9, 324) = g_plY;
      at<f32>(v9, 328) = g_plZ;
    }
    else if ( !*v9 )
    {
      v12 = P(v9);
      v13 = 0;
      at<u32>(v9, 24) = P(4 * at<u32>(v9, 16));
      at<u32>(v9, 24) = P(rol32((at<u32>(v9, 24) << 28) - (at<u32>(v9, 24) >> 31), 4) + (at<u32>(v9, 24) >> 31));
      at<f32>(v9, 28) = v68;
      at<f32>(v9, 32) = v69;
      at<f32>(v9, 36) = v70;
      at<f32>(v9, 148) = v71;
      at<f32>(v9, 152) = v72;
      at<f32>(v9, 156) = v73;
      do
      {
        v14 = 1;
        v15 = P((f32*)(v12 + 12));
        do
        {
          v16 = P((f32*)((char*)(gc<u8>(0x803752F0)) + 160 * at<u32>(v9, 316) + 160 * v13 + 16 * v14));
          v17 = mem<f32>(v16 + (1));
          v18 = mem<f32>(v16 + (2));
          v65 = mem<f32>(v16);
          v66 = v17;
          v67 = v18;
          rot_trans_vect(P((u8*)&v65), P((u8*)&v65), P(v75));
          ++v14;
          mem<f32>(v15 + (7)) = mem<f32>(v15 + (4)) + v65;
          mem<f32>(v15 + (8)) = mem<f32>(v15 + (5)) + v66;
          mem<f32>(v15 + (9)) = mem<f32>(v15 + (6)) + v67;
          v15 += 3;
        }
        while ( v14 < 10 );
        ++v13;
        v12 += 120;
      }
      while ( v13 < 2 );
      at<u16>(v9, 332) = 100;
      result = *v9 + 1;
      *v9 = result;
      v9[1] = 0;
      goto LABEL_77;
    }
  }
  v41 = at<u32>(v9, 24);
  v42 = at<u32>(v9, 16);
  v77 = mem<s32>(gc<u8>(0x805AB95C)) ^ 0x80000000;
  v44 = 1.0f;
  v76 = mem<s32>(gc<u8>(0x805AB958)) ^ 0x80000000;
  v45 = 9.0f;
  v79 = (v41 / mem<s32>(gc<u8>(0x805AB958))) ^ 0x80000000;
  v46 = P((f32*)(v9 + 12));
  v78 = (v41 % mem<s32>(gc<u8>(0x805AB958))) ^ 0x80000000;
  v47 = P((f32*)&(&G<u8>(0x805640A8))[864 * v42]);
  v48 = (f32)((f32)(1.0f / (f32)((f64)(s32)(((u32)(s64)(v77)) ^ 0x80000000))) * (f32)((f64)(s32)(((u32)(s64)(v79)) ^ 0x80000000)));
  v49 = 1;
  v50 = (f32)((f32)(1.0f / (f32)((f64)(s32)(((u32)(s64)(v77)) ^ 0x80000000))) / 9.0f);
  v51 = (f32)((f32)(1.0f / (f32)((f64)(s32)(((u32)(s64)(v76)) ^ 0x80000000))) * (f32)((f64)(s32)(((u32)(s64)(v78)) ^ 0x80000000)));
  v52 = (f32)((f32)((f32)(1.0f / (f32)((f64)(s32)(((u32)(s64)(v76)) ^ 0x80000000))) * (f32)((f64)(s32)(((u32)(s64)(v78)) ^ 0x80000000))) + (f32)(1.0f / (f32)((f64)(s32)(((u32)(s64)(v76)) ^ 0x80000000))));
  do
  {
    v53 = (&G<u8>(0x804A29B8))[0];
    mem<f32>(v47) = mem<f32>(v46 + (4));
    mem<f32>(v47 + (1)) = mem<f32>(v46 + (5));
    mem<f32>(v47 + (2)) = mem<f32>(v46 + (6));
    mem<f32>(v47 + (6)) = mem<f32>(v46 + (34));
    mem<f32>(v47 + (7)) = mem<f32>(v46 + (35));
    mem<f32>(v47 + (8)) = mem<f32>(v46 + (36));
    mem<f32>(v47 + (12)) = mem<f32>(v46 + (7));
    mem<f32>(v47 + (13)) = mem<f32>(v46 + (8));
    mem<f32>(v47 + (14)) = mem<f32>(v46 + (9));
    mem<f32>(v47 + (18)) = mem<f32>(v46 + (37));
    mem<f32>(v47 + (19)) = mem<f32>(v46 + (38));
    mem<f32>(v47 + (20)) = mem<f32>(v46 + (39));
    mem<f32>(v47 + (4)) = v51;
    mem<f32>(v47 + (5)) = v48;
    mem<f32>(v47 + (10)) = v52;
    mem<f32>(v47 + (11)) = v48;
    mem<f32>(v47 + (16)) = v51;
    mem<f32>(v47 + (17)) = (f32)v48 + (f32)v50;
    mem<f32>(v47 + (22)) = v52;
    mem<f32>(v47 + (23)) = (f32)v48 + (f32)v50;
    at<u32>(v9, 20) = P(v53);
    v54 = set_rgba(mem<s32>(gc<u8>(0x8037C4C0) + 4 * (at<u32>(v9, 20))), at<u16>(v9, 332));
    ++v49;
    v46 += 3;
    v79 = mem<s32>(gc<u8>(0x805AB95C)) ^ 0x80000000;
    v55 = v79;
    mem<u32>(reinterpret_cast<u8*>(v47) + 12) = P(v54);
    mem<f32>(v47 + (9)) = mem<f32>(v47 + (3));
    mem<f32>(v47 + (15)) = mem<f32>(v47 + (3));
    mem<f32>(v47 + (21)) = mem<f32>(v47 + (3));
    v47 += 24;
    v48 = (f32)((f32)v48 + (f32)((f32)((f32)v44 / (f32)((f64)(s32)(((u32)(s64)(v55)) ^ 0x80000000))) / (f32)v45));
  }
  while ( v49 < 10 );
  if ( g_gameMode != 4 )
  {
    if ( g_stage == 3 && g_area == 12 )
      g_plBlend = 117;
    if ( mem<u32>(t->at<u32>(12) + 16) == 1 )
      g_plBlend = 17;
  }
  v56 = 20;
  if ( g_plBlend > 100 )
    v56 = 120;
  unit_matrix(P(v9 + 268));
  if ( at<s16>(v9, 332) >= 50 )
    v57 = name2id("NRMR_02E");
  else
    v57 = name2id("NRMR_00E");
  disp_free_poly( P(&(&G<u8>(0x805640A8))[864 * at<u32>(v9, 16)]), 9, P(v9 + 268), v57, 3, 7, v56);
LABEL_77:
  return;
}

// 80167538 make_muffler__FP7task_st
void make_muffler(task_st* t) {
    u8* task__FPFP7task_st_vP7task_stUl = nullptr;
    u8* v3 = nullptr;
    u8* v4 = nullptr;
    u8* result = nullptr;

  task__FPFP7task_st_vP7task_stUl = P((u8*)make_task(muffler, P(t), 0x24290000u));
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 40) = 0;
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 340) = 0;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 24) = 0;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 25) = 0;
  v3 = P((u8*)make_task(muffler, P(t), 0x24290000u));
  mem<u32>(v3 + 40) = 1;
  mem<u32>(v3 + 340) = 2;
  mem<u8>(v3 + 24) = 0;
  mem<u8>(v3 + 25) = 0;
  v4 = P((u8*)make_task(muffler, P(t), 0x24290000u));
  mem<u32>(v4 + 40) = 2;
  mem<u32>(v4 + 340) = 4;
  mem<u8>(v4 + 24) = 0;
  mem<u8>(v4 + 25) = 0;
  result = P((u8*)make_task(muffler, P(t), 0x24290000u));
  mem<u32>(result + 40) = 3;
  mem<u32>(result + 340) = 6;
  mem<u8>(result + 24) = 0;
  mem<u8>(result + 25) = 0;
  return;
}

// 80167624 ray02__FP7task_st
void ray02(task_st* t) {
    alignas(8) u8 frame_[224] = {};  // original stack layout
    VECTOR3D (&v40)[16] = *reinterpret_cast<VECTOR3D (*)[16]>(frame_ + 16);
    s64& v41 = *reinterpret_cast<s64*>(frame_ + 32);
    s32& v43 = *reinterpret_cast<s32*>(frame_ + 44);
    f64& v44 = *reinterpret_cast<f64*>(frame_ + 48);
    s64& v45 = *reinterpret_cast<s64*>(frame_ + 56);
    f64& v46 = *reinterpret_cast<f64*>(frame_ + 64);
    s64& v47 = *reinterpret_cast<s64*>(frame_ + 72);
    f64& v48 = *reinterpret_cast<f64*>(frame_ + 80);
    s64& v49 = *reinterpret_cast<s64*>(frame_ + 88);
    f64& v50 = *reinterpret_cast<f64*>(frame_ + 96);
    s64& v51 = *reinterpret_cast<s64*>(frame_ + 104);
    f32* v6 = nullptr;
    s16* v7 = nullptr;
    s32 v8 = 0;
    u16* v9 = nullptr;
    f32* v10 = nullptr;
    s32 i = 0;
    s32 j = 0;
    s32 v13 = 0;
    s16 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s16* v18 = nullptr;
    f64 v19 = 0;
    f32* v20 = nullptr;
    f64 v21 = 0;
    f64 v22 = 0;
    s32 k = 0;
    s32 m = 0;
    s32 v25 = 0;
    s32 v26 = 0;
    s32 v27 = 0;
    s32 v28 = 0;
    s32 v29 = 0;
    s32 v30 = 0;
    s32 v31 = 0;
    s32 v32 = 0;
    u8* v33 = nullptr;
    u64 v34 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v6 = P(mem<u32>(a1 + 148));
  v7 = P(mem<u32>(a1 + 144));
  if ( !g_pauseCount )
  {
    v8 = mem<u32>(a1 + 24);
    if ( v8 == 1 )
    {
      if ( mem<u16>(a1 + 158) == 1 )
        mem<u32>(a1 + 24) = 10;
      do_seq2(P(a1 + 152));
    }
    else if ( v8 >= 1 )
    {
      if ( v8 == 10 )
      {
        kill_task(P(a1));
        goto LABEL_40;
      }
    }
    else if ( v8 >= 0 )
    {
      mem<u32>(a1 + 24) = P(v8 + 1);
      mem<u32>(a1 + 132) = P(mem<s16>(reinterpret_cast<u8*>(v6) + 16));
    }
    v9 = P(v7);
    v10 = P(v6);
    for ( i = 0; i < mem<s16>(v6); ++i )
    {
      for ( j = 0; j < mem<s16>(reinterpret_cast<u8*>(v10) + 28); ++j )
      {
        mem<u16>(v9 + (3)) += mem<u16>(v9 + (5));
        a1 = P((u32)(s16)mem<u16>(v9 + (4)));
        if ( (s16)mem<u16>(v9 + (3)) >= (s32)a1 )
          mem<u16>(v9 + (3)) = P((u16)a1);
        v9 += 16;
      }
      v10 += 6;
    }
    v13 = t->at<s16>(162);
    if ( v13 == 2 )
    {
      if ( t->at<s16>(130) >= 0 )
        v15 = set_loword(v15, t->at<u16>(168));
      else
        v15 = -t->at<s16>(168);
      t->at<u16>(130) = P(v15);
    }
    else if ( v13 == 1 )
    {
      a1 = P((u32)t->at<s16>(130));
      if ( (s32)a1 >= 0 )
        v14 = (u16)a1 + t->at<u16>(168);
      else
        v14 = (u16)a1 - t->at<u16>(168);
      t->at<u16>(130) = P(v14);
    }
    else
    {
      t->at<u16>(130) = 0;
    }
  }
  if ( t->at<u32>(24) )
  {
    v16 = t->at<u32>(140);
    v18 = P(v7);
    v19 = 360.0;
    v20 = P(v6);
    v21 = 0.0f;
    v22 = 1.0f;
    for ( k = 0; k < mem<s16>(v6); ++k )
    {
      for ( m = 0; m < mem<s16>(reinterpret_cast<u8*>(v20) + 28); ++m )
      {
        unit_matrix(P(&t->at<u8>(28)));
        rot_x_matrix(mem<s16>(v18 + (6)), P(&t->at<u8>(28)));
        rot_z_matrix(mem<s16>(v18 + (8)), P(&t->at<u8>(28)));
        rot_y_matrix(mem<s16>(v18 + (7)), P(&t->at<u8>(28)));
        v41 = (u32)((t->at<s16>(130) << 16) ^ 0x80000000);
        v43 = (s32)(((f64)(s32)(((u32)(s64)(v41)) ^ 0x80000000)) / v19);
        rot_z_matrix(v43, P(&t->at<u8>(28)));
        trans_matrix(mem<f32>(v6 + (1)), mem<f32>(v6 + (2)), mem<f32>(v6 + (3)), P(&t->at<u8>(28)));
        v25 = -mem<s16>(v18);
        v26 = (u64)(1374389535LL * t->at<s16>(166)) >> 32;
        v44 = (mem<s16>(v18 + (2)) * (t->at<s16>(164) / 100)) ^ 0x80000000;
        v45 = (u32)((v25 * ((v26 >> 5) + ((u32)v26 >> 31))) ^ 0x80000000);
        set_vector3d( P(v40), (f32)((f64)(s32)(((u32)(s64)(v44)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v45)) ^ 0x80000000)), 0.0f);
        rot_trans_vect(P(v40), P(&t->at<u8>(76)), P(&t->at<u8>(28)));
        v27 = mem<s16>(v18);
        v28 = (u64)(1374389535LL * t->at<s16>(166)) >> 32;
        v46 = (mem<s16>(v18 + (2)) * (t->at<s16>(164) / 100)) ^ 0x80000000;
        v47 = (u32)((v27 * ((v28 >> 5) + ((u32)v28 >> 31))) ^ 0x80000000);
        set_vector3d( P(v40), (f32)((f64)(s32)(((u32)(s64)(v46)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v47)) ^ 0x80000000)), 0.0f);
        rot_trans_vect(P(v40), P(&t->at<u8>(88)), P(&t->at<u8>(28)));
        v29 = -mem<s16>(v18 + (1));
        v30 = (u64)(1374389535LL * t->at<s16>(166)) >> 32;
        v48 = (mem<s16>(v18 + (3)) * (t->at<s16>(164) / 100)) ^ 0x80000000;
        v49 = (u32)((v29 * ((v30 >> 5) + ((u32)v30 >> 31))) ^ 0x80000000);
        set_vector3d( P(v40), (f32)((f64)(s32)(((u32)(s64)(v48)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v49)) ^ 0x80000000)), 0.0f);
        rot_trans_vect(P(v40), P(&t->at<u8>(100)), P(&t->at<u8>(28)));
        v31 = mem<s16>(v18 + (1));
        v32 = (u64)(1374389535LL * t->at<s16>(166)) >> 32;
        v50 = (mem<s16>(v18 + (3)) * (t->at<s16>(164) / 100)) ^ 0x80000000;
        v51 = (u32)((v31 * ((v32 >> 5) + ((u32)v32 >> 31))) ^ 0x80000000);
        set_vector3d( P(v40), (f32)((f64)(s32)(((u32)(s64)(v50)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v51)) ^ 0x80000000)), 0.0f);
        rot_trans_vect(P(v40), P(&t->at<u8>(112)), P(&t->at<u8>(28)));
        mem<f32>(v16) = t->at<f32>(76);
        mem<f32>(v16 + 4) = t->at<f32>(80);
        mem<f32>(v16 + 8) = t->at<f32>(84);
        mem<f32>(v16 + 24) = t->at<f32>(88);
        mem<f32>(v16 + 28) = t->at<f32>(92);
        mem<f32>(v16 + 32) = t->at<f32>(96);
        mem<f32>(v16 + 48) = t->at<f32>(100);
        mem<f32>(v16 + 52) = t->at<f32>(104);
        mem<f32>(v16 + 56) = t->at<f32>(108);
        mem<f32>(v16 + 72) = t->at<f32>(112);
        mem<f32>(v16 + 76) = t->at<f32>(116);
        mem<f32>(v16 + 80) = t->at<f32>(120);
        mem<f32>(v16 + 16) = v21;
        mem<f32>(v16 + 20) = v21;
        mem<f32>(v16 + 40) = v22;
        mem<f32>(v16 + 44) = v21;
        mem<f32>(v16 + 64) = v21;
        mem<f32>(v16 + 68) = v22;
        mem<f32>(v16 + 88) = v22;
        mem<f32>(v16 + 92) = v22;
        mem<u32>(v16 + 12) = P(set_rgba(P(mem<u32>(reinterpret_cast<u8*>(v18) + 20)), t->at<u16>(170)));
        mem<u32>(v16 + 36) = P(set_rgba(P(mem<u32>(reinterpret_cast<u8*>(v18) + 20)), t->at<u16>(170)));
        mem<u32>(v16 + 60) = P(set_rgba(P(mem<u32>(reinterpret_cast<u8*>(v18) + 24)), t->at<u16>(170)));
        mem<u32>(v16 + 84) = P(set_rgba(P(mem<u32>(reinterpret_cast<u8*>(v18) + 24)), t->at<u16>(170)));
        v18 += 16;
        v16 += 96;
      }
      v20 += 6;
    }
    v33 = P(t->at<u32>(140));
    unit_matrix(P(&t->at<u8>(28)));
    v34 = name2id("white");
    disp_free_poly( P(v33), P(t->at<u32>(136)), P(&t->at<u8>(28)), v34, 3, 7, mem<s16>(reinterpret_cast<u8*>(v6) + 18));
  }
LABEL_40:
  return;
}

// 80167BC4 make_ray02__FP10RAY02_INFOP7task_st
s32 make_ray02(u8* a1, task_st* t) {
    u8* task__FPFP7task_st_vP7task_stUl = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;
    s16* v6 = nullptr;
    s32 v7 = 0;
    s16* v8 = nullptr;
    u32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s16* v12 = nullptr;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v16 = 0;
    f64 v17 = 0;
    s16* v18 = nullptr;
    s32 v19 = 0;
    s16* v20 = nullptr;
    s32 v21 = 0;
    f64 v23 = 0;
    f64 v24 = 0;
    f64 v25 = 0;

  task__FPFP7task_st_vP7task_stUl = P((u8*)make_task(ray02, P(t), 0x24290001u));
  v4 = 0;
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 148) = P(a1);
  v5 = 0;
  v6 = P(mem<u32>(task__FPFP7task_st_vP7task_stUl + 148));
  v7 = mem<s16>(v6);
  if ( v7 > 0 )
  {
    if ( v7 > 8 )
    {
      v8 = P(mem<u32>(task__FPFP7task_st_vP7task_stUl + 148));
      v9 = (u32)(v7 - 8 + 7) >> 3;
      do
      {
        v5 += 8;
        v10 = mem<s16>(v8 + (98));
        v11 = v4 + mem<s16>(v8 + (14)) + mem<s16>(v8 + (26)) + mem<s16>(v8 + (38)) + mem<s16>(v8 + (50)) + mem<s16>(v8 + (62)) + mem<s16>(v8 + (74)) + mem<s16>(v8 + (86));
        v8 += 96;
        v4 = v11 + v10;
        --v9;
      }
      while ( v9 );
    }
    v12 = P((v6 + (12 * v5)));
    v13 = v7 - v5;
    if ( v5 < v7 )
    {
      do
      {
        v14 = mem<s16>(v12 + (14));
        v12 += 12;
        v4 += v14;
        --v13;
      }
      while ( v13 );
    }
  }
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 136) = P(v4);
  v16 = 0;
  v17 = 360.0;
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 140) = P(at<u32>(a1, 24));
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 144) = P(at<u32>(a1, 24) + 4800);
  v18 = P(mem<u32>(task__FPFP7task_st_vP7task_stUl + 148));
  v19 = mem<u32>(task__FPFP7task_st_vP7task_stUl + 144);
  v20 = P(v18);
  while ( v16 < mem<s16>(v18) )
  {
    v21 = 0;
    while ( v21 < mem<s16>(v20 + (14)) )
    {
      mem<u16>(v19 + 28) = 60;
      mem<u16>(v19) = mem<s16>(v20 + (15));
      mem<u16>(v19 + 2) = P(mem<s16>(v20 + (16)));
      mem<u16>(v19 + 4) = P(mem<s16>(v20 + (17)));
      mem<u16>(v19 + 6) = P(mem<s16>(v20 + (17)));
      mem<u16>(v19 + 8) = P(mem<s16>(v20 + (18)));
      mem<u16>(v19 + 10) = P(mem<s16>(v20 + (19)));
      mem<u16>(v19 + 14) = P(mem<s16>(v20 + (20)));
      mem<u16>(v19 + 16) = P(360 / mem<s16>(v20 + (14)) * v21);
      mem<u16>(v19 + 16) += rnd(5);
      mem<u16>(v19 + 16) += mem<s16>(v20 + (21));
      ++v21;
      mem<u16>(v19 + 12) = P((s16)game_rand() % 45);
      v23 = (mem<s16>(v19 + 14) << 16) ^ 0x80000000;
      mem<u16>(v19 + 14) = P((s32)(((f64)(s32)(((u32)(s64)(v23)) ^ 0x80000000)) / v17));
      v24 = (mem<s16>(v19 + 16) << 16) ^ 0x80000000;
      mem<u16>(v19 + 16) = P((s32)(((f64)(s32)(((u32)(s64)(v24)) ^ 0x80000000)) / v17));
      v25 = (mem<s16>(v19 + 12) << 16) ^ 0x80000000;
      mem<u16>(v19 + 12) = P((s32)(((f64)(s32)(((u32)(s64)(v25)) ^ 0x80000000)) / v17));
      mem<u32>(v19 + 20) = P(mem<u32>(reinterpret_cast<u8*>(v20) + 44));
      mem<u32>(v19 + 24) = P(mem<u32>(reinterpret_cast<u8*>(v20) + 48));
      v19 += 32;
    }
    v20 += 12;
    ++v16;
  }
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 24) = 0;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 130) = P(at<u16>(a1, 20));
  set_seq2( P((u8*)mem<u32>(gc<u8>(0x80375990) + 4 * (mem<s16>(mem<u32>(task__FPFP7task_st_vP7task_stUl + 148) + 22)))), P((u8*)(task__FPFP7task_st_vP7task_stUl + 152)));
  return 6400;
}

// 80167EAC calc_swep_03__FP7task_st
void calc_swep_03(task_st* t) {
    alignas(8) u8 frame_[192] = {};  // original stack layout
    f32 (&v55)[2] = *reinterpret_cast<f32 (*)[2]>(frame_ + 8);
    f32& v56 = *reinterpret_cast<f32*>(frame_ + 16);
    f64& v57 = *reinterpret_cast<f64*>(frame_ + 24);
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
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
    f64 v42 = 0;
    s16 atan2__Fff = 0;
    f64 v44 = 0;
    s32 result = 0;

  v11 = t->at<u32>(12);
  v12 = t->at<u32>(200);
  if ( t->at<u8>(24) != 1 )
  {
    if ( t->at<u8>(24) )
      goto LABEL_5;
    t->at<u32>(32) = 0;
    t->at<f32>(312) = t->at<f32>(44);
    t->at<f32>(316) = t->at<f32>(48);
    t->at<f32>(320) = t->at<f32>(52);
    t->at<u32>(260) = P(mem<u32>(v12 + 176) + mem<u32>(v11 + 332));
    { u64 id_ = name2id("MISA_01E"); v13 = (u32)(id_ >> 32); v14 = (u32)id_; }
    t->at<u32>(220) = P(v14);
    t->at<u32>(216) = P(v13);
    t->at<u32>(248) = -1;
    t->at<u16>(252) = 0;
    t->at<u16>(254) = 16;
    t->at<u16>(256) = 0;
    mem<u32>(v11 + 332) += sub_80169EA4(P(&t->at<u8>(216)), P(t));
    t->at<u32>(308) = P(mem<u32>(v12 + 180) + mem<u32>(v11 + 336));
    { u64 id_ = name2id("MISA_01E"); v15 = (u32)(id_ >> 32); v16 = (u32)id_; }
    t->at<u32>(268) = P(v16);
    t->at<u32>(264) = P(v15);
    t->at<u32>(296) = -1;
    t->at<u16>(300) = 0;
    t->at<u16>(302) = 16;
    t->at<u16>(304) = 0;
    mem<u32>(v11 + 336) += sub_80169EA4(P(&t->at<u8>(264)), P(t));
    ++t->at<u8>(24);
  }
  v17 = t->at<u32>(32);
  v18 = t->at<s16>(206);
  v18 *= 48;
  v57 = v17 ^ 0x80000000;
  v19 = (f32)(t->at<f32>(44) + mem<f32>((char*)(gc<u8>(0x80376120)) + v18));
  v20 = (f32)((f32)((f64)(s32)(((u32)(s64)(v57)) ^ 0x80000000)) / 60.0f);
  v21 = mem<f32>((char*)(gc<u8>(0x80376120)) + v18 + 12);
  v22 = mem<f32>((char*)(gc<u8>(0x80376120)) + v18 + 16);
  v23 = mem<f32>((char*)(gc<u8>(0x80376120)) + v18 + 20);
  v24 = mem<f32>((char*)(gc<u8>(0x80376120)) + v18 + 24);
  v25 = (f32)(t->at<f32>(48) + mem<f32>((char*)(gc<u8>(0x80376120)) + v18 + 4));
  v26 = mem<f32>((char*)(gc<u8>(0x80376120)) + v18 + 28);
  v27 = (f32)(t->at<f32>(52) + mem<f32>((char*)(gc<u8>(0x80376120)) + v18 + 8));
  v28 = mem<f32>((char*)(gc<u8>(0x80376120)) + v18 + 32);
  v29 = mem<f32>((char*)(gc<u8>(0x80376120)) + v18 + 36);
  v30 = (f32)(3.0f * (f32)((f32)v20 * (f32)v20));
  v31 = 2.0f;
  v32 = mem<f32>((char*)(gc<u8>(0x80376120)) + v18 + 40);
  v33 = mem<f32>((char*)(gc<u8>(0x80376120)) + v18 + 44);
  v34 = (f32)ppc_fmsubs(2.0f, (f32)((f32)v20 * (f32)((f32)v20 * (f32)v20)), (f32)(3.0f * (f32)((f32)v20 * (f32)v20)));
  v35 = 1.0f;
  t->at<u32>(32) = P(v17 + 1);
  v36 = (f32)((f32)v35 + (f32)v34);
  v37 = 10000.0f;
  v38 = -2.0f;
  v39 = (f32)(10000.0f * (f32)v24);
  t->at<f32>(324) = t->at<f32>(312);
  v40 = (f32)((f32)v19 * (f32)v36);
  v41 = 1000.0f;
  t->at<f32>(328) = t->at<f32>(316);
  t->at<f32>(332) = t->at<f32>(320);
  t->at<f32>(312) = v40;
  t->at<f32>(312) = ppc_fmadds((f32)v21, (f32)ppc_fmadds((f32)v38, (f32)((f32)v20 * (f32)((f32)v20 * (f32)v20)), (f32)v30), t->at<f32>(312));
  v42 = 0.5f;
  t->at<f32>(312) = ppc_fmadds((f32)v39, (f32)((f32)v20 - (f32)ppc_fmsubs((f32)v31, (f32)((f32)v20 * (f32)v20), (f32)((f32)v20 * (f32)((f32)v20 * (f32)v20)))), t->at<f32>(312));
  t->at<f32>(312) = ppc_fmadds((f32)((f32)v41 * (f32)v29), (f32)((f32)((f32)v20 * (f32)((f32)v20 * (f32)v20)) - (f32)((f32)v20 * (f32)v20)), t->at<f32>(312));
  t->at<f32>(316) = (f32)v25 * (f32)v36;
  t->at<f32>(316) = ppc_fmadds((f32)v22, (f32)ppc_fmadds((f32)v38, (f32)((f32)v20 * (f32)((f32)v20 * (f32)v20)), (f32)v30), t->at<f32>(316));
  t->at<f32>(316) = ppc_fmadds((f32)((f32)v37 * (f32)v26), (f32)((f32)v20 - (f32)ppc_fmsubs((f32)v31, (f32)((f32)v20 * (f32)v20), (f32)((f32)v20 * (f32)((f32)v20 * (f32)v20)))), t->at<f32>(316));
  t->at<f32>(316) = ppc_fmadds((f32)((f32)v41 * (f32)v32), (f32)((f32)((f32)v20 * (f32)((f32)v20 * (f32)v20)) - (f32)((f32)v20 * (f32)v20)), t->at<f32>(316));
  t->at<f32>(320) = (f32)v27 * (f32)v36;
  t->at<f32>(320) = ppc_fmadds((f32)v23, (f32)ppc_fmadds((f32)v38, (f32)((f32)v20 * (f32)((f32)v20 * (f32)v20)), (f32)v30), t->at<f32>(320));
  t->at<f32>(320) = ppc_fmadds((f32)((f32)v37 * (f32)v28), (f32)((f32)v20 - (f32)ppc_fmsubs((f32)v31, (f32)((f32)v20 * (f32)v20), (f32)((f32)v20 * (f32)((f32)v20 * (f32)v20)))), t->at<f32>(320));
  t->at<f32>(320) = ppc_fmadds((f32)((f32)v41 * (f32)v33), (f32)((f32)((f32)v20 * (f32)((f32)v20 * (f32)v20)) - (f32)((f32)v20 * (f32)v20)), t->at<f32>(320));
  v55[0] = (f32)(t->at<f32>(312) - t->at<f32>(324)) * (f32)v42;
  v55[1] = (f32)(t->at<f32>(316) - t->at<f32>(328)) * (f32)v42;
  v56 = t->at<f32>(320) - t->at<f32>(332);
  unit_matrix(P(&t->at<u8>(136)));
  PSMTXRotAxisRad(P(&t->at<u8>(136)), P(v55), 3.1415927f);
LABEL_5:
  unit_matrix(P(&t->at<u8>(88)));
  rot_y_matrix(0x4000, P(&t->at<u8>(88)));
  mul_matrix(P(&t->at<u8>(136)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
  trans_matrix2(t->at<f32>(312), t->at<f32>(316), t->at<f32>(320), P(&t->at<u8>(88)));
  v55[0] = t->at<f32>(312) - t->at<f32>(324);
  v56 = t->at<f32>(320) - t->at<f32>(332);
  unit_matrix(P(&t->at<u8>(88)));
  atan2__Fff = get_atan2(v55[0], v56);
  rot_y_matrix(atan2__Fff + 0x8000, P(&t->at<u8>(88)));
  trans_matrix2(t->at<f32>(312), t->at<f32>(316), t->at<f32>(320), P(&t->at<u8>(88)));
  v44 = 150.0f;
  t->at<f32>(224) = t->at<f32>(312);
  t->at<f32>(228) = t->at<f32>(316);
  t->at<f32>(232) = t->at<f32>(320) - (f32)v44;
  t->at<f32>(236) = t->at<f32>(312);
  t->at<f32>(240) = t->at<f32>(316);
  t->at<f32>(244) = (f32)v44 + t->at<f32>(320);
  t->at<f32>(272) = t->at<f32>(312);
  t->at<f32>(276) = t->at<f32>(316) - (f32)v44;
  t->at<f32>(280) = t->at<f32>(320);
  t->at<f32>(284) = t->at<f32>(312);
  t->at<f32>(288) = (f32)v44 + t->at<f32>(316);
  t->at<f32>(292) = t->at<f32>(320);
  result = t->at<u32>(32);
  t->at<u32>(32) = P(result + 1);
  if ( result + 1 >= 60 )
  {
    t->at<u16>(252) = 1;
    t->at<u16>(300) = 1;
    kill_task(P(t));
  }
  return;
}

// 8016837C calc_swep_02__FP7task_st
void calc_swep_02(task_st* t) {
    alignas(8) u8 frame_[144] = {};  // original stack layout
    f32 (&v52)[2] = *reinterpret_cast<f32 (*)[2]>(frame_ + 8);
    f32& v53 = *reinterpret_cast<f32*>(frame_ + 16);
    f64& v54 = *reinterpret_cast<f64*>(frame_ + 24);
    s32 v8 = 0;
    f32* v9 = nullptr;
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
    s32 v21 = 0;
    s32 v22 = 0;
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
    f64 v42 = 0;
    s16 atan2__Fff = 0;
    f64 v44 = 0;
    s32 result = 0;

  v8 = (s8)t->at<u8>(24);
  v9 = P(t->at<u32>(200));
  v10 = t->at<u32>(12) + 24;
  if ( (s8)v8 == 1 )
    goto LABEL_5;
  if ( (s8)v8 < 1 && v8 >= 0 )
  {
    t->at<u32>(32) = 0;
    t->at<f32>(312) = t->at<f32>(44);
    t->at<f32>(316) = t->at<f32>(48);
    t->at<f32>(320) = t->at<f32>(52);
    t->at<u32>(260) = P(lodword(mem<f32>(v9 + (t->at<s16>(208) + 44))) + mem<u32>(v10 + 4 * t->at<s16>(208) + 308));
    { u64 id_ = name2id("MISA_01E"); v11 = (u32)(id_ >> 32); v12 = (u32)id_; }
    t->at<u32>(220) = P(v12);
    t->at<u32>(216) = P(v11);
    t->at<u32>(248) = -1;
    t->at<u16>(252) = 0;
    t->at<u16>(254) = 16;
    t->at<u16>(256) = 0;
    v13 = sub_80169EA4(P(&t->at<u8>(216)), P(t));
    v14 = v10 + 4 * t->at<s16>(208);
    mem<u32>(v14 + 308) += v13;
    t->at<u32>(308) = P(lodword(mem<f32>(v9 + (t->at<s16>(208) + 44))) + mem<u32>(v10 + 4 * t->at<s16>(208) + 308));
    { u64 id_ = name2id("MISA_01E"); v15 = (u32)(id_ >> 32); v16 = (u32)id_; }
    t->at<u32>(268) = P(v16);
    t->at<u32>(264) = P(v15);
    t->at<u32>(296) = -1;
    t->at<u16>(300) = 0;
    t->at<u16>(302) = 16;
    t->at<u16>(304) = 0;
    v17 = sub_80169EA4(P(&t->at<u8>(264)), P(t));
    v18 = v10 + 4 * t->at<s16>(208);
    mem<u32>(v18 + 308) += v17;
    ++t->at<u8>(24);
LABEL_5:
    v19 = t->at<u32>(32);
    v20 = t->at<s16>(208);
    v54 = v19 ^ 0x80000000;
    v21 = v19 + 1;
    v22 = 48 * (t->at<s16>(206) + 4 * v20);
    v23 = (f32)((f32)((f64)(s32)(((u32)(s64)(v54)) ^ 0x80000000)) / 60.0f);
    v24 = (f32)(t->at<f32>(48) + mem<f32>((char*)(gc<u8>(0x80375FA0)) + v22 + 4));
    v25 = (f32)(3.0f * (f32)((f32)v23 * (f32)v23));
    v26 = 2.0f;
    v27 = (f32)(t->at<f32>(52) + mem<f32>((char*)(gc<u8>(0x80375FA0)) + v22 + 8));
    v28 = (f32)(mem<f32>(v9) + mem<f32>((char*)(gc<u8>(0x80375FA0)) + v22 + 12));
    v29 = (f32)(mem<f32>(v9 + (1)) + mem<f32>((char*)(gc<u8>(0x80375FA0)) + v22 + 16));
    v30 = (f32)(1.0f + (f32)ppc_fmsubs(2.0f, (f32)((f32)v23 * (f32)((f32)v23 * (f32)v23)), (f32)(3.0f * (f32)((f32)v23 * (f32)v23))));
    v31 = (f32)(mem<f32>(v9 + (2)) + mem<f32>((char*)(gc<u8>(0x80375FA0)) + v22 + 20));
    v32 = (f32)((f32)(t->at<f32>(44) + mem<f32>((char*)(gc<u8>(0x80375FA0)) + v22)) * (f32)(1.0f + (f32)ppc_fmsubs(2.0f, (f32)((f32)v23 * (f32)((f32)v23 * (f32)v23)), (f32)(3.0f * (f32)((f32)v23 * (f32)v23)))));
    v33 = (f32)(10000.0f * mem<f32>((char*)(gc<u8>(0x80375FA0)) + v22 + 24));
    v34 = 1000.0f;
    v35 = (f32)(10000.0f * mem<f32>((char*)(gc<u8>(0x80375FA0)) + v22 + 28));
    v36 = mem<f32>((char*)(gc<u8>(0x80375FA0)) + v22 + 40);
    v37 = mem<f32>((char*)(gc<u8>(0x80375FA0)) + v22 + 44);
    v38 = (f32)(10000.0f * mem<f32>((char*)(gc<u8>(0x80375FA0)) + v22 + 32));
    v39 = (f32)(1000.0f * mem<f32>((char*)(gc<u8>(0x80375FA0)) + v22 + 36));
    t->at<u32>(32) = P(v21);
    t->at<f32>(324) = t->at<f32>(312);
    t->at<f32>(328) = t->at<f32>(316);
    t->at<f32>(332) = t->at<f32>(320);
    t->at<f32>(312) = v32;
    v40 = (f32)ppc_fmadds(-2.0f, (f32)((f32)v23 * (f32)((f32)v23 * (f32)v23)), (f32)v25);
    v42 = (f32)ppc_fmadds((f32)v28, (f32)ppc_fmadds(-2.0f, (f32)((f32)v23 * (f32)((f32)v23 * (f32)v23)), (f32)v25), t->at<f32>(312));
    v41 = 0.5f;
    t->at<f32>(312) = v42;
    t->at<f32>(312) = ppc_fmadds((f32)v33, (f32)((f32)v23 - (f32)ppc_fmsubs((f32)v26, (f32)((f32)v23 * (f32)v23), (f32)((f32)v23 * (f32)((f32)v23 * (f32)v23)))), t->at<f32>(312));
    t->at<f32>(312) = ppc_fmadds((f32)v39, (f32)((f32)((f32)v23 * (f32)((f32)v23 * (f32)v23)) - (f32)((f32)v23 * (f32)v23)), t->at<f32>(312));
    t->at<f32>(316) = (f32)v24 * (f32)v30;
    t->at<f32>(316) = ppc_fmadds((f32)v29, (f32)v40, t->at<f32>(316));
    t->at<f32>(316) = ppc_fmadds((f32)v35, (f32)((f32)v23 - (f32)ppc_fmsubs((f32)v26, (f32)((f32)v23 * (f32)v23), (f32)((f32)v23 * (f32)((f32)v23 * (f32)v23)))), t->at<f32>(316));
    t->at<f32>(316) = ppc_fmadds((f32)((f32)v34 * (f32)v36), (f32)((f32)((f32)v23 * (f32)((f32)v23 * (f32)v23)) - (f32)((f32)v23 * (f32)v23)), t->at<f32>(316));
    t->at<f32>(320) = (f32)v27 * (f32)v30;
    t->at<f32>(320) = ppc_fmadds((f32)v31, (f32)v40, t->at<f32>(320));
    t->at<f32>(320) = ppc_fmadds((f32)v38, (f32)((f32)v23 - (f32)ppc_fmsubs((f32)v26, (f32)((f32)v23 * (f32)v23), (f32)((f32)v23 * (f32)((f32)v23 * (f32)v23)))), t->at<f32>(320));
    t->at<f32>(320) = ppc_fmadds((f32)((f32)v34 * (f32)v37), (f32)((f32)((f32)v23 * (f32)((f32)v23 * (f32)v23)) - (f32)((f32)v23 * (f32)v23)), t->at<f32>(320));
    v52[0] = (f32)(t->at<f32>(312) - t->at<f32>(324)) * (f32)v41;
    v52[1] = (f32)(t->at<f32>(316) - t->at<f32>(328)) * (f32)v41;
    v53 = t->at<f32>(320) - t->at<f32>(332);
    unit_matrix(P(&t->at<u8>(136)));
    PSMTXRotAxisRad(P(&t->at<u8>(136)), P(v52), 3.1415927f);
  }
  unit_matrix(P(&t->at<u8>(88)));
  rot_y_matrix(0x4000, P(&t->at<u8>(88)));
  mul_matrix(P(&t->at<u8>(136)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
  trans_matrix2(t->at<f32>(312), t->at<f32>(316), t->at<f32>(320), P(&t->at<u8>(88)));
  v52[0] = t->at<f32>(312) - t->at<f32>(324);
  v53 = t->at<f32>(320) - t->at<f32>(332);
  unit_matrix(P(&t->at<u8>(88)));
  atan2__Fff = get_atan2(v52[0], v53);
  rot_y_matrix(atan2__Fff + 0x8000, P(&t->at<u8>(88)));
  trans_matrix2(t->at<f32>(312), t->at<f32>(316), t->at<f32>(320), P(&t->at<u8>(88)));
  v44 = 150.0f;
  t->at<f32>(224) = t->at<f32>(312);
  t->at<f32>(228) = t->at<f32>(316);
  t->at<f32>(232) = t->at<f32>(320) - (f32)v44;
  t->at<f32>(236) = t->at<f32>(312);
  t->at<f32>(240) = t->at<f32>(316);
  t->at<f32>(244) = (f32)v44 + t->at<f32>(320);
  t->at<f32>(272) = t->at<f32>(312);
  t->at<f32>(276) = t->at<f32>(316) - (f32)v44;
  t->at<f32>(280) = t->at<f32>(320);
  t->at<f32>(284) = t->at<f32>(312);
  t->at<f32>(288) = (f32)v44 + t->at<f32>(316);
  t->at<f32>(292) = t->at<f32>(320);
  result = t->at<u32>(32);
  t->at<u32>(32) = P(result + 1);
  if ( result + 1 >= 60 )
  {
    t->at<u16>(252) = 1;
    t->at<u16>(300) = 1;
    kill_task(P(t));
  }
  return;
}

// 8016887C calc_swep_01__FP7task_st
void calc_swep_01(task_st* t) {
    f32* v2 = nullptr;
    s32 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    s32 v7 = 0;

  v2 = P(t->at<u32>(200));
  v3 = (s8)t->at<u8>(24);
  if ( v3 == 2 )
  {
    v5 = 0.0f;
    v6 = 20.0f;
    t->at<f32>(216) = 0.0f;
    t->at<f32>(220) = (f32)(mem<f32>(v2 + (1)) - t->at<f32>(48)) / (f32)v6;
    t->at<f32>(224) = v5;
    ++t->at<u8>(24);
  }
  else if ( v3 < 2 )
  {
    if ( t->at<u8>(24) )
    {
      if ( v3 >= 0 )
      {
        t->at<f32>(220) = t->at<f32>(220) + -10.0f;
        if ( t->at<s32>(32) >= 40 )
        {
          ++t->at<u8>(24);
          t->at<f32>(44) = mem<f32>(v2);
          t->at<f32>(52) = mem<f32>(v2 + (2));
          t->at<u16>(230) = 0x4000;
        }
      }
    }
    else
    {
      if ( t->at<u16>(208) )
        t->at<f32>(52) = t->at<f32>(52) - 200.0f;
      else
        t->at<f32>(52) = t->at<f32>(52) + 200.0f;
      v4 = 0.0f;
      t->at<f32>(216) = 0.0f;
      t->at<f32>(220) = v4;
      t->at<f32>(224) = v4;
      t->at<u16>(230) = -16384;
      ++t->at<u8>(24);
    }
  }
  t->at<f32>(44) = t->at<f32>(44) + t->at<f32>(216);
  t->at<f32>(48) = t->at<f32>(48) + t->at<f32>(220);
  t->at<f32>(52) = t->at<f32>(52) + t->at<f32>(224);
  v7 = t->at<u32>(32) + 1;
  t->at<u32>(32) = P(v7);
  if ( v7 >= 60 )
    return kill_task(P(t));
  unit_matrix(P(&t->at<u8>(88)));
  rot_x_matrix(t->at<u16>(230), P(&t->at<u8>(88)));
  mul_matrix(P(t->at<u32>(184)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
  return trans_matrix2(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
}

// 80168A24 swep_task__FP7task_st
void swep_task(task_st* t) {
    alignas(8) u8 frame_[3104] = {};  // original stack layout
    f32& v4 = *reinterpret_cast<f32*>(frame_ + 16);
    f32& v5 = *reinterpret_cast<f32*>(frame_ + 20);
    f32& v6 = *reinterpret_cast<f32*>(frame_ + 24);
    MATRIX (&v7)[64] = *reinterpret_cast<MATRIX (*)[64]>(frame_ + 28);
    u64 v2 = 0;
    s32 result = 0;

  if ( (s8)t->at<u8>(24) >= 1 )
  {
    v4 = mem<f32>(gc<u8>(0x80270270));
    v5 = mem<f32>(gc<u8>(0x80270274));
    v6 = mem<f32>(gc<u8>(0x80270278));
    v2 = name2id("C_MISA00");
    disp_mdl2(P(&t->at<u8>(88)), v2, 0xFFFFFFFF, 4, 17, 0, 0.0f, 0.0f, 0);
    unit_matrix(P(v7));
    trans_matrix(0.0f, 0.0f, 50.0f, P(v7));
    mul_matrix(P(&t->at<u8>(88)), P(v7), P(v7));
    rot_trans_vect(P((u8*)&v4), P((u8*)&v4), P(v7));
    disp_sprite3d3( v4, v5, v6, -150, 0.15f, 0.5f, 0xFFF0C8FF, 0xFF8C28FF, 0xFF8C28FF, 0xFFu, 20);
  }
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
    { call_fn<s32>(mem<u32>(gc<u8>(0x80375D7C) + 4 * (2 * t->at<s16>(204) + 1)), t); return; }
  return;
}

// 80168B64 make_swep__FsP7task_st
s32 make_swep(s16 a1, task_st* t) {
    alignas(8) u8 frame_[200] = {};  // original stack layout
    VECTOR3D (&v14)[16] = *reinterpret_cast<VECTOR3D (*)[16]>(frame_ + 8);
    s32& v16 = *reinterpret_cast<s32*>(frame_ + 28);
    u8* task__FPFP7task_st_vP7task_stUl = nullptr;
    s32 v4 = 0;
    f64 v5 = 0;
    s32 v6 = 0;
    u32* v7 = nullptr;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 i = 0;
    u32* v11 = nullptr;
    s32 v13 = 0;

  task__FPFP7task_st_vP7task_stUl = P((u8*)make_task( swep_task, P(t), 0x24290001u));
  v4 = mem<u32>(task__FPFP7task_st_vP7task_stUl + 12);
  v5 = 0.5f;
  v6 = mem<u32>(v4 + 200);
  v7 = P((gc<u8>(0x80375D7C)));
  v8 = 0;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 24) = 0;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 40) = P(mem<u16>(v4 + 40));
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 206) = P(a1);
  v16 = (s32)(f32)((f32)v5 + mem<f32>(v4 + 56));
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 208) = P(v16);
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 184) = P(mem<u32>(v4 + 184));
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 200) = P(mem<u32>(v4 + 200));
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 204) = -1;
  while ( 1 )
  {
    v9 = mem<s16>(v7);
    if ( v9 == -1 || mem<s16>(task__FPFP7task_st_vP7task_stUl + 40) == v9 )
      break;
    v7 += 2;
    ++v8;
  }
  for ( i = 0; ; ++i )
  {
    v11 = P((gc<u8>(0x80375D7C) + 4 * (2 * v8)) + 2 * i);
    if ( mem<s16>(task__FPFP7task_st_vP7task_stUl + 40) != mem<s16>(v11) )
      break;
    if ( mem<s16>(task__FPFP7task_st_vP7task_stUl + 206) == mem<s16>(reinterpret_cast<u8*>(v11) + 2) )
    {
      mem<u16>(task__FPFP7task_st_vP7task_stUl + 204) = P(v8 + i);
      break;
    }
  }
  if ( mem<s16>(task__FPFP7task_st_vP7task_stUl + 204) == -1 )
    { kill_task(P((u32)task__FPFP7task_st_vP7task_stUl)); return 0; }
  v13 = mem<s16>(v6 + 184);
  if ( v13 == 8 )
  {
    set_vector3d(P(v14), 0.0f, -1600.0f, 0.0f);
    rot_trans_vect( P(v14), P((u8*)(task__FPFP7task_st_vP7task_stUl + 44)), P(mem<u32>(task__FPFP7task_st_vP7task_stUl + 184)));
    make_efc( 464, P(mem<u32>(task__FPFP7task_st_vP7task_stUl + 184)), 0, P(mem<u32>(v4 + 200)), P(task__FPFP7task_st_vP7task_stUl), mem<f32>(gc<u8>(0x80375F4C)), mem<f32>(gc<u8>(0x80375F50)), mem<f32>(gc<u8>(0x80375F54)), 1.0f);
    return make_efc( 464, P(mem<u32>(task__FPFP7task_st_vP7task_stUl + 184)), 0, P(mem<u32>(v4 + 200)), P(task__FPFP7task_st_vP7task_stUl), -mem<f32>(gc<u8>(0x80375F4C)), mem<f32>(gc<u8>(0x80375F50)), mem<f32>(gc<u8>(0x80375F54)), 1.0f);
  }
  else
  {
    rot_trans_vect( P((u8*)(gc<u8>(0x80375EEC) + 4 * (3 * v13))), P((u8*)(task__FPFP7task_st_vP7task_stUl + 44)), P(mem<u32>(task__FPFP7task_st_vP7task_stUl + 184)));
    return make_efc( 464, P(mem<u32>(task__FPFP7task_st_vP7task_stUl + 184)), 0, P(mem<u32>(v4 + 200)), P(task__FPFP7task_st_vP7task_stUl), mem<f32>(gc<u8>(0x80375EEC) + 4 * (3 * mem<s16>(v6 + 184))), mem<f32>(gc<u8>(0x80375EEC) + 4 * (3 * mem<s16>(v6 + 184) + 1)), mem<f32>(gc<u8>(0x80375EEC) + 4 * (3 * mem<s16>(v6 + 184) + 2)), 1.0f);
  }
}

// 80168D88 effect284_move__FP7task_st
void effect284_move(task_st* t) {
    s32 result = 0;

  if ( !t->at<u8>(24) )
  {
    t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x80375B10))), t->at<u16>(40)));
    t->at<u32>(332) = 0;
    t->at<u32>(336) = 0;
    set_seq3(P(mem<u32>((u32)((gc<u8>(0x80375B10))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
    ++t->at<u8>(24);
  }
  while ( !t->at<u16>(266) )
  {
    do_seq3(P(&t->at<u8>(260)));
    if ( t->at<s16>(270) >= 0 )
    {
      result = make_swep(t->at<u16>(282), P(t));
      t->at<u16>(270) = -1;
    }
    if ( !t->at<u16>(264) )
      return;
  }
  return kill_task(P(t));
}

// 80168E60 poly_hokan__FP11POLY_DIRECTP4ZPOSP4ZPOSP7task_st
s32 poly_hokan(u8* a1, u8* a2, u8* a3, task_st* t) {
    alignas(8) u8 frame_[528] = {};  // original stack layout
    u8 (&v59)[36] = *reinterpret_cast<u8 (*)[36]>(frame_ + 8);
    f32& v60 = *reinterpret_cast<f32*>(frame_ + 44);
    char& v61 = *reinterpret_cast<char*>(frame_ + 52);
    f64& v62 = *reinterpret_cast<f64*>(frame_ + 408);
    s64& v63 = *reinterpret_cast<s64*>(frame_ + 416);
    f64& v64 = *reinterpret_cast<f64*>(frame_ + 424);
    s32& v66 = *reinterpret_cast<s32*>(frame_ + 436);
    f32* v7 = nullptr;
    f64 v9 = 0;
    f32* v14 = nullptr;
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
    s32 v28 = 0;
    u32 v29 = 0;
    f64 v30 = 0;
    f32* v31 = nullptr;
    s32 v32 = 0;
    f64 v33 = 0;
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
    f64 v44 = 0;
    f64 v45 = 0;
    f64 v46 = 0;
    f64 v47 = 0;
    f64 v48 = 0;
    s32 v49 = 0;
    s32 v50 = 0;
    s32 v51 = 0;
    s32 v52 = 0;
    s32 v53 = 0;
    s32 v54 = 0;
    s32 result = 0;

  v7 = P((f32*)v59);
  v9 = 0.125f;
  v14 = P((f32*)v59);
  v15 = 0;
  do
  {
    v16 = mem<f32>(a2);
    v62 = v15 ^ 0x80000000;
    v17 = at<f32>(a2, 8);
    v18 = (f32)((f32)((f64)(s32)(((u32)(s64)(v62)) ^ 0x80000000)) * (f32)v9);
    v19 = at<f32>(a2, 12);
    v20 = (f32)(at<f32>(a3, 8) - at<f32>(a2, 8));
    v21 = at<f32>(a2, 16);
    v22 = at<f32>(a3, 16);
    v23 = (f32)(at<f32>(a3, 12) - at<f32>(a2, 12));
    v24 = at<f32>(a2, 20);
    v25 = (f32)ppc_fmadds((f32)((f32)((f64)(s32)(((u32)(s64)(v62)) ^ 0x80000000)) * (f32)v9), (f32)(at<f32>(a3, 4) - at<f32>(a2, 4)), at<f32>(a2, 4));
    v26 = at<f32>(a3, 20);
    mem<f32>(v14) = ppc_fmadds((f32)((f32)((f64)(s32)(((u32)(s64)(v62)) ^ 0x80000000)) * (f32)v9), (f32)(mem<f32>(a3) - (f32)v16), (f32)v16);
    mem<f32>(v14 + (1)) = v25;
    mem<f32>(v14 + (2)) = ppc_fmadds((f32)v18, (f32)v20, (f32)v17);
    mem<f32>(v14 + (3)) = ppc_fmadds((f32)v18, (f32)v23, (f32)v19);
    mem<f32>(v14 + (4)) = ppc_fmadds((f32)v18, (f32)((f32)v22 - (f32)v21), (f32)v21);
    mem<f32>(v14 + (5)) = ppc_fmadds((f32)v18, (f32)((f32)v26 - (f32)v24), (f32)v24);
    mem<f32>(v14 + (6)) = mem<f32>(v14) - mem<f32>(v14 + (3));
    mem<f32>(v14 + (7)) = mem<f32>(v14 + (1)) - mem<f32>(v14 + (4));
    mem<f32>(v14 + (8)) = mem<f32>(v14 + (2)) - mem<f32>(v14 + (5));
    v27 = get_sqrt((f32)((f32)(mem<f32>(v14 + (8)) * mem<f32>(v14 + (8))) + (f32)((f32)(mem<f32>(v14 + (6)) * mem<f32>(v14 + (6))) + (f32)(mem<f32>(v14 + (7)) * mem<f32>(v14 + (7))))));
    v28 = at<s16>(a2, 26);
    ++v15;
    v29 = (at<s16>(a3, 26) - v28) ^ 0x80000000;
    v64 = v28 ^ 0x80000000;
    v63 = (u32)(v29);
    v30 = v64;
    mem<f32>(v14 + (9)) = v27;
    v66 = (s32)(f32)ppc_fmadds((f32)v18, (f32)((f64)(s32)((v29) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v30)) ^ 0x80000000)));
    mem<u16>(reinterpret_cast<u8*>(v14) + 40) = P(v66);
    v14 += 11;
  }
  while ( v15 < 9 );
  v31 = P((f32*)&v61);
  v32 = 4;
  do
  {
    v33 = (f32)(v60 / mem<f32>(v31 + (9)));
    mem<f32>(v31 + (6)) = (f32)(v60 / mem<f32>(v31 + (9))) * mem<f32>(v31 + (6));
    mem<f32>(v31 + (7)) = (f32)v33 * mem<f32>(v31 + (7));
    mem<f32>(v31 + (8)) = (f32)v33 * mem<f32>(v31 + (8));
    mem<f32>(v31) = mem<f32>(v31 + (3)) + mem<f32>(v31 + (6));
    mem<f32>(v31 + (1)) = mem<f32>(v31 + (4)) + mem<f32>(v31 + (7));
    mem<f32>(v31 + (2)) = mem<f32>(v31 + (5)) + mem<f32>(v31 + (8));
    v34 = (f32)(v60 / mem<f32>(v31 + (20)));
    mem<f32>(v31 + (17)) = (f32)(v60 / mem<f32>(v31 + (20))) * mem<f32>(v31 + (17));
    mem<f32>(v31 + (18)) = (f32)v34 * mem<f32>(v31 + (18));
    mem<f32>(v31 + (19)) = (f32)v34 * mem<f32>(v31 + (19));
    mem<f32>(v31 + (11)) = mem<f32>(v31 + (14)) + mem<f32>(v31 + (17));
    mem<f32>(v31 + (12)) = mem<f32>(v31 + (15)) + mem<f32>(v31 + (18));
    mem<f32>(v31 + (13)) = mem<f32>(v31 + (16)) + mem<f32>(v31 + (19));
    v31 += 22;
    --v32;
  }
  while ( v32 );
  v35 = 0.0f;
  v36 = 1.0f;
  v37 = 0;
  do
  {
    v38 = mem<s16>(reinterpret_cast<u8*>(v7) + 40);
    mem<f32>(a1) = mem<f32>(v7);
    v39 = mem<f32>(v7 + (2));
    at<f32>(a1, 4) = mem<f32>(v7 + (1));
    v40 = mem<f32>(v7 + (11));
    at<f32>(a1, 8) = v39;
    v41 = mem<f32>(v7 + (12));
    at<f32>(a1, 24) = v40;
    v42 = mem<f32>(v7 + (13));
    at<f32>(a1, 28) = v41;
    v43 = mem<f32>(v7 + (3));
    at<f32>(a1, 32) = v42;
    v44 = mem<f32>(v7 + (4));
    at<f32>(a1, 48) = v43;
    v45 = mem<f32>(v7 + (5));
    at<f32>(a1, 52) = v44;
    v46 = mem<f32>(v7 + (14));
    at<f32>(a1, 56) = v45;
    v47 = mem<f32>(v7 + (15));
    at<f32>(a1, 72) = v46;
    v48 = mem<f32>(v7 + (16));
    at<f32>(a1, 76) = v47;
    at<f32>(a1, 80) = v48;
    v49 = set_rgba(P(mem<u32>(t->at<u32>(88) + 32)), (1000 - v38) / 10);
    v50 = mem<s16>(reinterpret_cast<u8*>(v7) + 84);
    at<u32>(a1, 12) = P(v49);
    v51 = set_rgba(P(mem<u32>(t->at<u32>(88) + 32)), (1000 - v50) / 10);
    v52 = mem<s16>(reinterpret_cast<u8*>(v7) + 40);
    at<u32>(a1, 36) = P(v51);
    v53 = set_rgba(P(mem<u32>(t->at<u32>(88) + 32)), (1000 - v52) / 10);
    v54 = mem<s16>(reinterpret_cast<u8*>(v7) + 84);
    at<u32>(a1, 60) = P(v53);
    result = set_rgba(P(mem<u32>(t->at<u32>(88) + 32)), (1000 - v54) / 10);
    at<u32>(a1, 84) = P(result);
    ++v37;
    v7 += 11;
    at<f32>(a1, 16) = v35;
    at<f32>(a1, 20) = v35;
    at<f32>(a1, 40) = v36;
    at<f32>(a1, 44) = v35;
    at<f32>(a1, 64) = v35;
    at<f32>(a1, 68) = v36;
    at<f32>(a1, 88) = v36;
    at<f32>(a1, 92) = v36;
    a1 += 96;
  }
  while ( v37 < 8 );
  return result;
}

// 80169248 zanzou02__FP7task_st
void zanzou02(task_st* t) {
    s32 result = 0;
    s16* v3 = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s16* v10 = nullptr;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s16* v17 = nullptr;
    s32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;
    s16 v22 = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    s32 v25 = 0;
    s32 v26 = 0;
    u8* v27 = nullptr;
    s32 v28 = 0;
    s16* v29 = nullptr;
    s32 v30 = 0;
    s32 v31 = 0;
    s32 v32 = 0;
    s32 v33 = 0;
    s32 v34 = 0;
    s32 v35 = 0;
    u8* v36 = nullptr;
    f64 v37 = 0;
    f64 v38 = 0;
    f64 v39 = 0;
    f64 v40 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( mem<u16>(t->at<u32>(88) + 36) )
      t->at<u32>(24) = 10;
    result = t->at<u32>(24);
    if ( result == 1 )
    {
      result = t->at<s16>(30) - 1;
      t->at<u16>(30) = P(result);
      if ( !(u16)result )
      {
        t->at<u16>(30) = P(t->at<u16>(28));
        v3 = P(t->at<u32>(84));
        v4 = t->at<u32>(88);
        mem<s16>(v3) = P((mem<s16>(v3) + 1) % mem<s16>(v3 + (1)));
        v5 = mem<s16>(v3);
        if ( v5 >= 0 )
          v6 = v5 % mem<s16>(v3 + (1));
        else
          v6 = mem<s16>(v3 + (1)) + v5 % mem<s16>(v3 + (1));
        v7 = mem<u32>(reinterpret_cast<u8*>(v3) + 4) + 28 * v6;
        mem<f32>(v7) = mem<f32>(v4 + 8);
        mem<f32>(v7 + 4) = mem<f32>(v4 + 12);
        mem<f32>(v7 + 8) = mem<f32>(v4 + 16);
        mem<f32>(v7 + 12) = mem<f32>(v4 + 20);
        mem<f32>(v7 + 16) = mem<f32>(v4 + 24);
        mem<f32>(v7 + 20) = mem<f32>(v4 + 28);
        result = mem<s16>(v4 + 38);
        mem<u16>(v7 + 24) = P(result);
        mem<u16>(v7 + 26) = 0;
      }
      v8 = t->at<u32>(88);
      v9 = 0;
      v10 = P(t->at<u32>(84));
      while ( 1 )
      {
        v14 = mem<s16>(v10 + (1));
        if ( v9 >= v14 )
          break;
        v11 = mem<s16>(v10) - v9;
        v12 = v11 >= 0 ? v11 % v14 : v14 + v11 % v14;
        v13 = mem<u32>(reinterpret_cast<u8*>(v10) + 4) + 28 * v12;
        result = mem<s16>(v13 + 24);
        if ( result == -1 )
          break;
        mem<u16>(v13 + 24) = P(--result);
        if ( (u16)result )
        {
          result = 1127219200;
          v37 = mem<s16>(v13 + 24) ^ 0x80000000;
          v38 = mem<s16>(v8 + 38) ^ 0x80000000;
          mem<u16>(v13 + 26) = P((s32)(f32)(1000.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v37)) ^ 0x80000000)) / (f32)((f64)(s32)(((u32)(s64)(v38)) ^ 0x80000000)))));
        }
        else
        {
          mem<u16>(v13 + 24) = -1;
        }
        ++v9;
      }
    }
    else if ( result >= 1 )
    {
      if ( result == 10 )
      {
        v15 = t->at<u32>(88);
        v16 = 0;
        v17 = P(t->at<u32>(84));
        while ( 1 )
        {
          v23 = mem<s16>(v17 + (1));
          if ( v16 >= v23 )
            break;
          v18 = mem<s16>(v17) - v16;
          v19 = v18 >= 0 ? v18 % v23 : v23 + v18 % v23;
          v20 = mem<u32>(reinterpret_cast<u8*>(v17) + 4) + 28 * v19;
          v21 = mem<s16>(v20 + 24);
          if ( v21 == -1 )
            break;
          v22 = v21 - 1;
          mem<u16>(v20 + 24) = P(v22);
          if ( v22 )
          {
            v40 = mem<s16>(v20 + 24) ^ 0x80000000;
            v39 = mem<s16>(v15 + 38) ^ 0x80000000;
            mem<u16>(v20 + 26) = P((s32)(f32)(1000.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v40)) ^ 0x80000000)) / (f32)((f64)(s32)(((u32)(s64)(v39)) ^ 0x80000000)))));
          }
          else
          {
            mem<u16>(v20 + 24) = -1;
          }
          ++v16;
        }
        v24 = t->at<u32>(84);
        v25 = mem<s16>(v24 + 2);
        v26 = v25;
        result = mem<u32>(v24 + 4);
        if ( v25 <= 0 )
          return kill_task(P(t));
        while ( mem<s16>(result + 24) == -1 )
        {
          result += 28;
          if ( !--v26 )
            return kill_task(P(t));
        }
      }
    }
    else if ( result >= 0 )
    {
      t->at<u32>(24) = P(result + 1);
    }
  }
  if ( t->at<u32>(24) )
  {
    v27 = P(t->at<u32>(80));
    v28 = 0;
    v29 = P(t->at<u32>(84));
    while ( v28 < mem<s16>(v29 + (1)) )
    {
      v30 = t->at<u32>(84);
      v31 = mem<s16>(v29) - v28;
      v32 = v31 >= 0 ? v31 % mem<s16>(v30 + 2) : mem<s16>(v30 + 2) + v31 % mem<s16>(v30 + 2);
      v33 = v31 - 1;
      v34 = v31 - 1 >= 0 ? v33 % mem<s16>(v30 + 2) : mem<s16>(v30 + 2) + v33 % mem<s16>(v30 + 2);
      v35 = mem<u32>(v30 + 4) + 28 * v34;
      if ( mem<s16>(v35 + 24) == -1 )
        break;
      poly_hokan(P(v27), P((u8*)v35), P((u8*)(mem<u32>(v30 + 4) + 28 * v32)), P(t));
      v27 += 768;
      ++v28;
    }
    v36 = P(t->at<u32>(80));
    unit_matrix(P(&t->at<u8>(32)));
    if ( v28 )
      return disp_free_poly( P(v36), 8 * v28, P(&t->at<u8>(32)), mem<u64>(t->at<u32>(88)), 3, 7, 20);
  }
  return;
}

// 801696A0 make_zanzou02__FP13ZANZOU00_INFOP7task_st
s32 make_zanzou02(u8* a1, task_st* t) {
    u8* task__FPFP7task_st_vP7task_stUl = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;

  task__FPFP7task_st_vP7task_stUl = P((u8*)make_task( zanzou02, P(t), P(t->at<u32>(20) + 1)));
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 88) = P(a1);
  v4 = 0;
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 84) = P(at<u32>(a1, 44));
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 80) = P(at<u32>(a1, 44) + 8);
  mem<u16>(mem<u32>(task__FPFP7task_st_vP7task_stUl + 84) + 2) = P(mem<u16>(mem<u32>(task__FPFP7task_st_vP7task_stUl + 88) + 38) + 1);
  v5 = mem<u32>(task__FPFP7task_st_vP7task_stUl + 84);
  v6 = 768 * mem<s16>(v5 + 2) + 8;
  mem<u32>(v5 + 4) = P(at<u32>(a1, 44) + v6);
  v7 = mem<u32>(task__FPFP7task_st_vP7task_stUl + 84);
  v8 = mem<u32>(v7 + 4);
  v9 = 28 * mem<s16>(v7 + 2);
  mem<u16>(v7) = 0;
  v10 = v6 + v9;
  while ( v4 < mem<s16>(v7 + 2) )
  {
    mem<u16>(v8 + 24) = -1;
    ++v4;
    v8 += 28;
  }
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 28) = P(mem<s16>(mem<u32>(task__FPFP7task_st_vP7task_stUl + 88) + 38) / mem<s16>(mem<u32>(task__FPFP7task_st_vP7task_stUl + 84) + 2));
  ++mem<u16>(task__FPFP7task_st_vP7task_stUl + 28);
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 30) = 1;
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 24) = 0;
  return (v10 + 31) & 0xFFFFFFE0;
}

// 801697A0 zanzou01__FP7task_st
void zanzou01(task_st* t) {
    s32 result = 0;
    s16* v8 = nullptr;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s16* v15 = nullptr;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;
    s16* v22 = nullptr;
    s32 v23 = 0;
    s32 v24 = 0;
    s32 v25 = 0;
    s32 v26 = 0;
    s16 v27 = 0;
    s32 v28 = 0;
    s32 v29 = 0;
    s32 v30 = 0;
    s32 v31 = 0;
    s32 v32 = 0;
    s16* v33 = nullptr;
    s32 v35 = 0;
    f64 v36 = 0;
    f64 v37 = 0;
    f64 v38 = 0;
    f64 v39 = 0;
    s32 v40 = 0;
    s32 v41 = 0;
    s32 v42 = 0;
    s32 v43 = 0;
    s32 v44 = 0;
    s32 v45 = 0;
    s32 v46 = 0;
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
    u8* v59 = nullptr;
    f64 v65 = 0;
    f64 v66 = 0;
    f64 v67 = 0;
    f64 v68 = 0;
    f64 v69 = 0;
    s64 v70 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( mem<u16>(t->at<u32>(88) + 36) )
      t->at<u32>(24) = 10;
    result = t->at<u32>(24);
    if ( result == 1 )
    {
      result = t->at<s16>(30) - 1;
      t->at<u16>(30) = P(result);
      if ( !(u16)result )
      {
        t->at<u16>(30) = P(t->at<u16>(28));
        v8 = P(t->at<u32>(84));
        v9 = t->at<u32>(88);
        mem<s16>(v8) = P((mem<s16>(v8) + 1) % mem<s16>(v8 + (1)));
        v10 = mem<s16>(v8);
        if ( v10 >= 0 )
          v11 = v10 % mem<s16>(v8 + (1));
        else
          v11 = mem<s16>(v8 + (1)) + v10 % mem<s16>(v8 + (1));
        v12 = mem<u32>(reinterpret_cast<u8*>(v8) + 4) + 28 * v11;
        mem<f32>(v12) = mem<f32>(v9 + 8);
        mem<f32>(v12 + 4) = mem<f32>(v9 + 12);
        mem<f32>(v12 + 8) = mem<f32>(v9 + 16);
        mem<f32>(v12 + 12) = mem<f32>(v9 + 20);
        mem<f32>(v12 + 16) = mem<f32>(v9 + 24);
        mem<f32>(v12 + 20) = mem<f32>(v9 + 28);
        result = mem<s16>(v9 + 38);
        mem<u16>(v12 + 24) = P(result);
        mem<u16>(v12 + 26) = 0;
      }
      v13 = t->at<u32>(88);
      v14 = 0;
      v15 = P(t->at<u32>(84));
      while ( 1 )
      {
        v19 = mem<s16>(v15 + (1));
        if ( v14 >= v19 )
          break;
        v16 = mem<s16>(v15) - v14;
        v17 = v16 >= 0 ? v16 % v19 : v19 + v16 % v19;
        v18 = mem<u32>(reinterpret_cast<u8*>(v15) + 4) + 28 * v17;
        result = mem<s16>(v18 + 24);
        if ( result == -1 )
          break;
        mem<u16>(v18 + 24) = P(--result);
        if ( (u16)result )
        {
          result = 1127219200;
          v65 = mem<s16>(v18 + 24) ^ 0x80000000;
          v66 = mem<s16>(v13 + 38) ^ 0x80000000;
          mem<u16>(v18 + 26) = P((s32)(f32)(1000.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v65)) ^ 0x80000000)) / (f32)((f64)(s32)(((u32)(s64)(v66)) ^ 0x80000000)))));
        }
        else
        {
          mem<u16>(v18 + 24) = -1;
        }
        ++v14;
      }
    }
    else if ( result >= 1 )
    {
      if ( result == 10 )
      {
        v20 = t->at<u32>(88);
        v21 = 0;
        v22 = P(t->at<u32>(84));
        while ( 1 )
        {
          v28 = mem<s16>(v22 + (1));
          if ( v21 >= v28 )
            break;
          v23 = mem<s16>(v22) - v21;
          v24 = v23 >= 0 ? v23 % v28 : v28 + v23 % v28;
          v25 = mem<u32>(reinterpret_cast<u8*>(v22) + 4) + 28 * v24;
          v26 = mem<s16>(v25 + 24);
          if ( v26 == -1 )
            break;
          v27 = v26 - 1;
          mem<u16>(v25 + 24) = P(v27);
          if ( v27 )
          {
            v69 = mem<s16>(v25 + 24) ^ 0x80000000;
            v67 = mem<s16>(v20 + 38) ^ 0x80000000;
            mem<u16>(v25 + 26) = P((s32)(f32)(1000.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v69)) ^ 0x80000000)) / (f32)((f64)(s32)(((u32)(s64)(v67)) ^ 0x80000000)))));
          }
          else
          {
            mem<u16>(v25 + 24) = -1;
          }
          ++v21;
        }
        v29 = t->at<u32>(84);
        v30 = mem<s16>(v29 + 2);
        v31 = v30;
        result = mem<u32>(v29 + 4);
        if ( v30 <= 0 )
        {
LABEL_40:
          kill_task(P(t));
          goto LABEL_54;
        }
        while ( mem<s16>(result + 24) == -1 )
        {
          result += 28;
          if ( !--v31 )
            goto LABEL_40;
        }
      }
    }
    else if ( result >= 0 )
    {
      t->at<u32>(24) = P(result + 1);
    }
  }
  if ( t->at<u32>(24) )
  {
    v32 = t->at<u32>(80);
    v33 = P(t->at<u32>(84));
    v35 = 0;
    v36 = 1000.0f;
    v37 = 0.5f;
    v38 = 0.0f;
    v39 = 1.0f;
    while ( v35 < mem<s16>(v33 + (1)) )
    {
      v40 = t->at<u32>(84);
      v41 = mem<s16>(v33) - v35;
      v42 = v41 >= 0 ? v41 % mem<s16>(v40 + 2) : mem<s16>(v40 + 2) + v41 % mem<s16>(v40 + 2);
      v44 = mem<u32>(v40 + 4) + 28 * v42;
      v43 = v41 - 1;
      v45 = v43 >= 0 ? v43 % mem<s16>(v40 + 2) : mem<s16>(v40 + 2) + v43 % mem<s16>(v40 + 2);
      v46 = mem<u32>(v40 + 4) + 28 * v45;
      if ( mem<s16>(v46 + 24) == -1 )
        break;
      v70 = (u32)((u32)(1000 - mem<s16>(v44 + 26))) ^ 0x80000000u;
      v68 = (1000 - mem<s16>(v46 + 26)) ^ 0x80000000;
      v47 = mem<f32>(v46 + 12);
      v48 = mem<f32>(v46);
      v49 = mem<f32>(v46 + 16);
      v50 = mem<f32>(v46 + 4);
      v52 = (f32)((f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v70)) ^ 0x80000000)) / (f32)v36) * (f32)(mem<f32>(v44 + 12) - mem<f32>(v44))) * (f32)v37);
      v53 = mem<f32>(v46 + 8);
      v54 = (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v70)) ^ 0x80000000)) / (f32)v36) * (f32)(mem<f32>(v44 + 16) - mem<f32>(v44 + 4)));
      v51 = mem<f32>(v46 + 20);
      v55 = (f32)(mem<f32>(v44 + 20) - mem<f32>(v44 + 8));
      mem<f32>(v32) = mem<f32>(v44) + (f32)((f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v70)) ^ 0x80000000)) / (f32)v36) * (f32)(mem<f32>(v44 + 12) - mem<f32>(v44))) * (f32)v37);
      v56 = (f32)((f32)v47 - (f32)v48);
      mem<f32>(v32 + 4) = mem<f32>(v44 + 4) + (f32)((f32)v54 * (f32)v37);
      v57 = (f32)((f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v68)) ^ 0x80000000)) / (f32)v36) * (f32)((f32)v49 - (f32)v50)) * (f32)v37);
      v58 = (f32)((f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v68)) ^ 0x80000000)) / (f32)v36) * (f32)((f32)v51 - (f32)v53)) * (f32)v37);
      mem<f32>(v32 + 8) = mem<f32>(v44 + 8) + (f32)((f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v70)) ^ 0x80000000)) / (f32)v36) * (f32)v55) * (f32)v37);
      mem<f32>(v32 + 24) = mem<f32>(v46) + (f32)((f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v68)) ^ 0x80000000)) / (f32)v36) * (f32)v56) * (f32)v37);
      mem<f32>(v32 + 28) = mem<f32>(v46 + 4) + (f32)v57;
      mem<f32>(v32 + 32) = mem<f32>(v46 + 8) + (f32)v58;
      mem<f32>(v32 + 48) = mem<f32>(v44 + 12) - (f32)v52;
      mem<f32>(v32 + 52) = mem<f32>(v44 + 16) - (f32)((f32)v54 * (f32)v37);
      mem<f32>(v32 + 56) = mem<f32>(v44 + 20) - (f32)((f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v70)) ^ 0x80000000)) / (f32)v36) * (f32)v55) * (f32)v37);
      mem<f32>(v32 + 72) = mem<f32>(v46 + 12) - (f32)((f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v68)) ^ 0x80000000)) / (f32)v36) * (f32)v56) * (f32)v37);
      mem<f32>(v32 + 76) = mem<f32>(v46 + 16) - (f32)v57;
      mem<f32>(v32 + 80) = mem<f32>(v46 + 20) - (f32)v58;
      mem<u32>(v32 + 12) = P(set_rgba( P(mem<u32>(t->at<u32>(88) + 32)), (1000 - mem<s16>(v44 + 26)) / 10));
      mem<u32>(v32 + 36) = P(set_rgba( P(mem<u32>(t->at<u32>(88) + 32)), (1000 - mem<s16>(v46 + 26)) / 10));
      mem<u32>(v32 + 60) = P(set_rgba( P(mem<u32>(t->at<u32>(88) + 32)), (1000 - mem<s16>(v44 + 26)) / 10));
      mem<u32>(v32 + 84) = P(set_rgba( P(mem<u32>(t->at<u32>(88) + 32)), (1000 - mem<s16>(v46 + 26)) / 10));
      mem<u32>(v32 + 12) = P(set_rgba(P(mem<u32>(v32 + 12)), mem<u16>(t->at<u32>(88) + 40)));
      mem<u32>(v32 + 36) = P(set_rgba(P(mem<u32>(v32 + 36)), mem<u16>(t->at<u32>(88) + 40)));
      mem<u32>(v32 + 60) = P(set_rgba(P(mem<u32>(v32 + 60)), mem<u16>(t->at<u32>(88) + 40)));
      mem<u32>(v32 + 84) = P(set_rgba(P(mem<u32>(v32 + 84)), mem<u16>(t->at<u32>(88) + 40)));
      ++v35;
      mem<f32>(v32 + 16) = v38;
      mem<f32>(v32 + 20) = v38;
      mem<f32>(v32 + 40) = v39;
      mem<f32>(v32 + 44) = v38;
      mem<f32>(v32 + 64) = v38;
      mem<f32>(v32 + 68) = v39;
      mem<f32>(v32 + 88) = v39;
      mem<f32>(v32 + 92) = v39;
      v32 += 96;
    }
    v59 = P(t->at<u32>(80));
    unit_matrix(P(&t->at<u8>(32)));
    if ( v35 )
      disp_free_poly( P(v59), v35, P(&t->at<u8>(32)), mem<u64>(t->at<u32>(88)), 3, 7, 20);
  }
LABEL_54:
  return;
}

// 80169EA4 sub_80169EA4
u32 sub_80169EA4(s32 a1, s32 a2) {
    u8* task__FPFP7task_st_vP7task_stUl = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;

  task__FPFP7task_st_vP7task_stUl = P((u8*)make_task( zanzou01, P((u32)a2), P(mem<u32>(a2 + 20) + 1)));
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 88) = P(a1);
  v4 = 0;
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 84) = P(mem<u32>(a1 + 44));
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 80) = P(mem<u32>(a1 + 44) + 8);
  mem<u16>(mem<u32>(task__FPFP7task_st_vP7task_stUl + 84) + 2) = P(mem<u16>(mem<u32>(task__FPFP7task_st_vP7task_stUl + 88) + 38) + 1);
  v5 = mem<u32>(task__FPFP7task_st_vP7task_stUl + 84);
  v6 = 96 * mem<s16>(v5 + 2) + 8;
  mem<u32>(v5 + 4) = P(mem<u32>(a1 + 44) + v6);
  v7 = mem<u32>(task__FPFP7task_st_vP7task_stUl + 84);
  v8 = mem<u32>(v7 + 4);
  v9 = 28 * mem<s16>(v7 + 2);
  mem<u16>(v7) = 0;
  v10 = v6 + v9;
  while ( v4 < mem<s16>(v7 + 2) )
  {
    mem<u16>(v8 + 24) = -1;
    ++v4;
    v8 += 28;
  }
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 28) = P(mem<s16>(mem<u32>(task__FPFP7task_st_vP7task_stUl + 88) + 38) / mem<s16>(mem<u32>(task__FPFP7task_st_vP7task_stUl + 84) + 2));
  ++mem<u16>(task__FPFP7task_st_vP7task_stUl + 28);
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 30) = 1;
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 24) = 0;
  return (v10 + 31) & 0xFFFFFFE0;
}

// 80169FA4 sub_80169FA4
s32 sub_80169FA4(s32 a1, s32 a2) {
    u32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 result = 0;

  mem<f32>(a2) = mem<f32>(a2) + mem<f32>(a2 + 12);
  mem<f32>(a2 + 4) = mem<f32>(a2 + 4) - mem<f32>(a2 + 16);
  mem<f32>(a2 + 8) = mem<f32>(a2 + 8) + mem<f32>(a2 + 20);
  v2 = mem<u32>(a1 + 96);
  v3 = mem<s16>(a1 + 4);
  v4 = v3 - mem<s16>(a2 + 46);
  result = (s16)(byte2(v2) / mem<s16>(a1 + 4) * v4) << 8;
  mem<u32>(a2 + 36) = P((u8)v2 | result | (((s32)hibyte(v2) / v3 * v4) << 24) | ((byte1(v2) / v3 * v4) << 16));
  return result;
}

// 8016F980 __sinit_efc_romdata_cpp
s32 _sinit_efc_romdata_cpp() {
    s32 v0 = 0;
    s32 v1 = 0;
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
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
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
    s32 v75 = 0;
    s32 v76 = 0;
    s32 v77 = 0;
    s32 v78 = 0;
    s32 v79 = 0;
    s32 v80 = 0;
    s32 v81 = 0;
    s32 v82 = 0;
    s32 v83 = 0;
    s32 v84 = 0;
    s32 v85 = 0;
    s32 v86 = 0;
    s32 v87 = 0;
    s32 v88 = 0;
    s32 v89 = 0;
    s32 v90 = 0;
    s32 v91 = 0;
    s32 v92 = 0;
    s32 v93 = 0;
    s32 v94 = 0;
    s32 v95 = 0;
    s32 v96 = 0;
    s32 v97 = 0;
    s32 v98 = 0;
    s32 v99 = 0;
    s32 v100 = 0;
    s32 v101 = 0;
    s32 v102 = 0;
    s32 v103 = 0;
    s32 v104 = 0;
    s32 v105 = 0;
    s32 v106 = 0;
    s32 v107 = 0;
    s32 v108 = 0;
    s32 v109 = 0;
    s32 v110 = 0;
    s32 v111 = 0;
    s32 v112 = 0;
    s32 v113 = 0;
    s32 v114 = 0;
    s32 v115 = 0;
    s32 v116 = 0;
    s32 v117 = 0;
    s32 v118 = 0;
    s32 v119 = 0;
    s32 v120 = 0;
    s32 v121 = 0;
    s32 v122 = 0;
    s32 v123 = 0;
    s32 v124 = 0;
    s32 v125 = 0;
    s32 v126 = 0;
    s32 v127 = 0;
    s32 v128 = 0;
    s32 v129 = 0;
    s32 v130 = 0;
    s32 v131 = 0;
    s32 v132 = 0;
    s32 v133 = 0;
    s32 v134 = 0;
    s32 v135 = 0;
    s32 v136 = 0;
    s32 v137 = 0;
    s32 v138 = 0;
    s32 v139 = 0;
    s32 v140 = 0;
    s32 v141 = 0;
    s32 v142 = 0;
    s32 v143 = 0;
    s32 v144 = 0;
    s32 v145 = 0;
    s32 v146 = 0;
    s32 v147 = 0;
    s32 v148 = 0;
    s32 v149 = 0;
    s32 v150 = 0;
    s32 v151 = 0;
    s32 v152 = 0;
    s32 v153 = 0;
    s32 v154 = 0;
    s32 v155 = 0;
    s32 v156 = 0;
    s32 v157 = 0;
    s32 v158 = 0;
    s32 v159 = 0;
    s32 v160 = 0;
    s32 v161 = 0;
    s32 v162 = 0;
    s32 v163 = 0;
    s32 v164 = 0;
    s32 v165 = 0;
    s32 v166 = 0;
    s32 v167 = 0;
    s32 v168 = 0;
    s32 v169 = 0;
    s32 v170 = 0;
    s32 v171 = 0;
    s32 v172 = 0;
    s32 v173 = 0;
    s32 v174 = 0;
    s32 v175 = 0;
    s32 v176 = 0;
    s32 v177 = 0;
    s32 v178 = 0;
    s32 v179 = 0;
    s32 v180 = 0;
    s32 v181 = 0;
    s32 v182 = 0;
    s32 v183 = 0;
    s32 v184 = 0;
    s32 v185 = 0;
    s32 v186 = 0;
    s32 v187 = 0;
    s32 v188 = 0;
    s32 v189 = 0;
    s32 v190 = 0;
    s32 v191 = 0;
    s32 v192 = 0;
    s32 v193 = 0;
    s32 v194 = 0;
    s32 v195 = 0;
    s32 v196 = 0;
    s32 v197 = 0;
    s32 v198 = 0;
    s32 v199 = 0;
    s32 v200 = 0;
    s32 v201 = 0;
    s32 v202 = 0;
    s32 v203 = 0;
    s32 v204 = 0;
    s32 v205 = 0;
    s32 v206 = 0;
    s32 v207 = 0;
    s32 v208 = 0;
    s32 v209 = 0;
    s32 v210 = 0;
    s32 v211 = 0;
    s32 v212 = 0;
    s32 v213 = 0;
    s32 v214 = 0;
    s32 v215 = 0;
    s32 v216 = 0;
    s32 v217 = 0;
    s32 v218 = 0;
    s32 v219 = 0;
    s32 v220 = 0;
    s32 v221 = 0;
    s32 v222 = 0;
    s32 v223 = 0;
    s32 v224 = 0;
    s32 v225 = 0;
    s32 v226 = 0;
    s32 v227 = 0;
    s32 v228 = 0;
    s32 v229 = 0;
    s32 v230 = 0;
    s32 v231 = 0;
    s32 v232 = 0;
    s32 v233 = 0;
    s32 v234 = 0;
    s32 v235 = 0;
    s32 v236 = 0;
    s32 v237 = 0;
    s32 v238 = 0;
    s32 v239 = 0;
    s32 v240 = 0;
    s32 v241 = 0;
    s32 v242 = 0;
    s32 v243 = 0;
    s32 v244 = 0;
    s32 v245 = 0;
    s32 v246 = 0;
    s32 v247 = 0;
    s32 v248 = 0;
    s32 v249 = 0;
    s32 v250 = 0;
    s32 v251 = 0;
    s32 v252 = 0;
    s32 v253 = 0;
    s32 v254 = 0;
    s32 v255 = 0;
    s32 v256 = 0;
    s32 v257 = 0;
    s32 v258 = 0;
    s32 v259 = 0;
    s32 v260 = 0;
    s32 v261 = 0;
    s32 v262 = 0;
    s32 v263 = 0;
    s32 v264 = 0;
    s32 v265 = 0;
    s32 v266 = 0;
    s32 v267 = 0;
    s32 v268 = 0;
    s32 v269 = 0;
    s32 v270 = 0;
    s32 v271 = 0;
    s32 v272 = 0;
    s32 v273 = 0;
    s32 v274 = 0;
    s32 v275 = 0;
    s32 v276 = 0;
    s32 v277 = 0;
    s32 v278 = 0;
    s32 v279 = 0;
    s32 v280 = 0;
    s32 v281 = 0;
    s32 v282 = 0;
    s32 v283 = 0;
    s32 v284 = 0;
    s32 v285 = 0;
    s32 v286 = 0;
    s32 v287 = 0;
    s32 v288 = 0;
    s32 v289 = 0;
    s32 v290 = 0;
    s32 v291 = 0;
    s32 v292 = 0;
    s32 v293 = 0;
    s32 v294 = 0;
    s32 v295 = 0;
    s32 v296 = 0;
    s32 v297 = 0;
    s32 v298 = 0;
    s32 v299 = 0;
    s32 v300 = 0;
    s32 v301 = 0;
    s32 v302 = 0;
    s32 v303 = 0;
    s32 v304 = 0;
    s32 v305 = 0;
    s32 v306 = 0;
    s32 v307 = 0;
    s32 v308 = 0;
    s32 v309 = 0;
    s32 v310 = 0;
    s32 v311 = 0;
    s32 v312 = 0;
    s32 v313 = 0;
    s32 v314 = 0;
    s32 v315 = 0;
    s32 v316 = 0;
    s32 v317 = 0;
    s32 v318 = 0;
    s32 v319 = 0;
    s32 v320 = 0;
    s32 v321 = 0;
    s32 v322 = 0;
    s32 v323 = 0;
    s32 v324 = 0;
    s32 v325 = 0;
    s32 v326 = 0;
    s32 v327 = 0;
    s32 v328 = 0;
    s32 v329 = 0;
    s32 v330 = 0;
    s32 v331 = 0;
    s32 v332 = 0;
    s32 v333 = 0;
    s32 v334 = 0;
    s32 v335 = 0;
    s32 v336 = 0;
    s32 v337 = 0;
    s32 v338 = 0;
    s32 v339 = 0;
    s32 v340 = 0;
    s32 v341 = 0;
    s32 v342 = 0;
    s32 v343 = 0;
    s32 v344 = 0;
    s32 v345 = 0;
    s32 v346 = 0;
    s32 v347 = 0;
    s32 v348 = 0;
    s32 v349 = 0;
    s32 v350 = 0;
    s32 v351 = 0;
    s32 v352 = 0;
    s32 v353 = 0;
    s32 v354 = 0;
    s32 v355 = 0;
    s32 v356 = 0;
    s32 v357 = 0;
    s32 v358 = 0;
    s32 v359 = 0;
    s32 v360 = 0;
    s32 v361 = 0;
    s32 v362 = 0;
    s32 v363 = 0;
    s32 v364 = 0;
    s32 v365 = 0;
    s32 v366 = 0;
    s32 v367 = 0;
    s32 v368 = 0;
    s32 v369 = 0;
    s32 v370 = 0;
    s32 v371 = 0;
    s32 v372 = 0;
    s32 v373 = 0;
    s32 v374 = 0;
    s32 v375 = 0;
    s32 v376 = 0;
    s32 v377 = 0;
    s32 v378 = 0;
    s32 v379 = 0;
    s32 v380 = 0;
    s32 v381 = 0;
    s32 v382 = 0;
    s32 v383 = 0;
    s32 v384 = 0;
    s32 v385 = 0;
    s32 v386 = 0;
    s32 v387 = 0;
    s32 v388 = 0;
    s32 v389 = 0;
    s32 v390 = 0;
    s32 v391 = 0;
    s32 v392 = 0;
    s32 v393 = 0;
    s32 v394 = 0;
    s32 v395 = 0;
    s32 v396 = 0;
    s32 v397 = 0;
    s32 v398 = 0;
    s32 v399 = 0;
    s32 v400 = 0;
    s32 v401 = 0;
    s32 v402 = 0;
    s32 v403 = 0;
    s32 v404 = 0;
    s32 v405 = 0;
    s32 v406 = 0;
    s32 v407 = 0;
    s32 v408 = 0;
    s32 v409 = 0;
    s32 v410 = 0;
    s32 v411 = 0;
    s32 v412 = 0;
    s32 v413 = 0;
    s32 v414 = 0;
    s32 v415 = 0;
    s32 v416 = 0;
    s32 v417 = 0;
    s32 v418 = 0;
    s32 v419 = 0;
    s32 v420 = 0;
    s32 v421 = 0;
    s32 v422 = 0;
    s32 v423 = 0;
    s32 v424 = 0;
    s32 v425 = 0;
    s32 v426 = 0;
    s32 v427 = 0;
    s32 v428 = 0;
    s32 v429 = 0;
    s32 v430 = 0;
    s32 v431 = 0;
    s32 v432 = 0;
    s32 v433 = 0;
    s32 v434 = 0;
    s32 v435 = 0;
    s32 v436 = 0;
    s32 v437 = 0;
    s32 v438 = 0;
    s32 v439 = 0;
    s32 v440 = 0;
    s32 v441 = 0;
    s32 v442 = 0;
    s32 v443 = 0;
    s32 v444 = 0;
    s32 v445 = 0;
    s32 v446 = 0;
    s32 v447 = 0;
    s32 v448 = 0;
    s32 v449 = 0;
    s32 v450 = 0;
    s32 v451 = 0;
    s32 v452 = 0;
    s32 v453 = 0;
    s32 v454 = 0;
    s32 v455 = 0;
    s32 v456 = 0;
    s32 v457 = 0;
    s32 v458 = 0;
    s32 v459 = 0;
    s32 v460 = 0;
    s32 v461 = 0;
    s32 v462 = 0;
    s32 v463 = 0;
    s32 v464 = 0;
    s32 v465 = 0;
    s32 v466 = 0;
    s32 v467 = 0;
    s32 v468 = 0;
    s32 v469 = 0;
    s32 v470 = 0;
    s32 v471 = 0;
    s32 v472 = 0;
    s32 v473 = 0;
    s32 v474 = 0;
    s32 v475 = 0;
    s32 v476 = 0;
    s32 v477 = 0;
    s32 v478 = 0;
    s32 v479 = 0;
    s32 v480 = 0;
    s32 v481 = 0;
    s32 v482 = 0;
    s32 v483 = 0;
    s32 v484 = 0;
    s32 v485 = 0;
    s32 v486 = 0;
    s32 v487 = 0;
    s32 v488 = 0;
    s32 v489 = 0;
    s32 v490 = 0;
    s32 v491 = 0;
    s32 v492 = 0;
    s32 v493 = 0;
    s32 v494 = 0;
    s32 v495 = 0;
    s32 v496 = 0;
    s32 v497 = 0;
    s32 v498 = 0;
    s32 v499 = 0;
    s32 v500 = 0;
    s32 v501 = 0;
    s32 v502 = 0;
    s32 v503 = 0;
    s32 v504 = 0;
    s32 v505 = 0;
    s32 v506 = 0;
    s32 v507 = 0;
    s32 v508 = 0;
    s32 v509 = 0;
    s32 v510 = 0;
    s32 v511 = 0;
    s32 v512 = 0;
    s32 v513 = 0;
    s32 v514 = 0;
    s32 v515 = 0;
    s32 v516 = 0;
    s32 v517 = 0;
    s32 v518 = 0;
    s32 v519 = 0;
    s32 v520 = 0;
    s32 v521 = 0;
    s32 v522 = 0;
    s32 v523 = 0;
    s32 v524 = 0;
    s32 v525 = 0;
    s32 v526 = 0;
    s32 v527 = 0;
    s32 v528 = 0;
    s32 v529 = 0;
    s32 v530 = 0;
    s32 v531 = 0;
    s32 v532 = 0;
    s32 v533 = 0;
    s32 v534 = 0;
    s32 v535 = 0;
    s32 v536 = 0;
    s32 v537 = 0;
    s32 v538 = 0;
    s32 v539 = 0;
    s32 v540 = 0;
    s32 v541 = 0;
    s32 v542 = 0;
    s32 v543 = 0;
    s32 v544 = 0;
    s32 v545 = 0;
    s32 v546 = 0;
    s32 v547 = 0;
    s32 v548 = 0;
    s32 v549 = 0;
    s32 v550 = 0;
    s32 v551 = 0;
    s32 v552 = 0;
    s32 v553 = 0;
    s32 v554 = 0;
    s32 v555 = 0;
    s32 v556 = 0;
    s32 v557 = 0;
    s32 v558 = 0;
    s32 v559 = 0;
    s32 v560 = 0;
    s32 v561 = 0;
    s32 v562 = 0;
    s32 v563 = 0;
    s32 v564 = 0;
    s32 v565 = 0;
    s32 v566 = 0;
    s32 v567 = 0;
    s32 v568 = 0;
    s32 v569 = 0;
    s32 v570 = 0;
    s32 v571 = 0;
    s32 v572 = 0;
    s32 v573 = 0;
    s32 v574 = 0;
    s32 v575 = 0;
    s32 v576 = 0;
    s32 v577 = 0;
    s32 v578 = 0;
    s32 v579 = 0;
    s32 v580 = 0;
    s32 v581 = 0;
    s32 v582 = 0;
    s32 v583 = 0;
    s32 v584 = 0;
    s32 v585 = 0;
    s32 v586 = 0;
    s32 v587 = 0;
    s32 v588 = 0;
    s32 v589 = 0;
    s32 v590 = 0;
    s32 v591 = 0;
    s32 v592 = 0;
    s32 v593 = 0;
    s32 v594 = 0;
    s32 v595 = 0;
    s32 v596 = 0;
    s32 v597 = 0;
    s32 v598 = 0;
    s32 v599 = 0;
    s32 v600 = 0;
    s32 v601 = 0;
    s32 v602 = 0;
    s32 v603 = 0;
    s32 v604 = 0;
    s32 v605 = 0;
    s32 v606 = 0;
    s32 v607 = 0;
    s32 v608 = 0;
    s32 v609 = 0;
    s32 v610 = 0;
    s32 v611 = 0;
    s32 v612 = 0;
    s32 v613 = 0;
    s32 v614 = 0;
    s32 v615 = 0;
    s32 v616 = 0;
    s32 v617 = 0;
    s32 v618 = 0;
    s32 v619 = 0;
    s32 v620 = 0;
    s32 v621 = 0;
    s32 v622 = 0;
    s32 v623 = 0;
    s32 v624 = 0;
    s32 v625 = 0;
    s32 v626 = 0;
    s32 v627 = 0;
    s32 v628 = 0;
    s32 v629 = 0;
    s32 v630 = 0;
    s32 v631 = 0;
    s32 v632 = 0;
    s32 v633 = 0;
    s32 v634 = 0;
    s32 v635 = 0;
    s32 v636 = 0;
    s32 v637 = 0;
    s32 v638 = 0;
    s32 v639 = 0;
    s32 v640 = 0;
    s32 v641 = 0;
    s32 v642 = 0;
    s32 v643 = 0;
    s32 v644 = 0;
    s32 v645 = 0;
    s32 v646 = 0;
    s32 v647 = 0;
    s32 v648 = 0;
    s32 v649 = 0;
    s32 v650 = 0;
    s32 v651 = 0;
    s32 v652 = 0;
    s32 v653 = 0;
    s32 v654 = 0;
    s32 v655 = 0;
    s32 v656 = 0;
    s32 v657 = 0;
    s32 v658 = 0;
    s32 v659 = 0;
    s32 v660 = 0;
    s32 v661 = 0;
    s32 v662 = 0;
    s32 v663 = 0;
    s32 v664 = 0;
    s32 v665 = 0;
    s32 v666 = 0;
    s32 v667 = 0;
    s32 v668 = 0;
    s32 v669 = 0;
    s32 v670 = 0;
    s32 v671 = 0;
    s32 v672 = 0;
    s32 v673 = 0;
    s32 v674 = 0;
    s32 v675 = 0;
    s32 v676 = 0;
    s32 v677 = 0;
    s32 v678 = 0;
    s32 v679 = 0;
    s32 v680 = 0;
    s32 v681 = 0;
    s32 v682 = 0;
    s32 v683 = 0;
    s32 v684 = 0;
    s32 v685 = 0;
    s32 v686 = 0;
    s32 v687 = 0;
    s32 v688 = 0;
    s32 v689 = 0;
    s32 v690 = 0;
    s32 v691 = 0;
    s32 v692 = 0;
    s32 v693 = 0;
    s32 v694 = 0;
    s32 v695 = 0;
    s32 v696 = 0;
    s32 v697 = 0;
    s32 v698 = 0;
    s32 v699 = 0;
    s32 v700 = 0;
    s32 v701 = 0;
    s32 v702 = 0;
    s32 v703 = 0;
    s32 v704 = 0;
    s32 v705 = 0;
    s32 v706 = 0;
    s32 v707 = 0;
    s32 v708 = 0;
    s32 v709 = 0;
    s32 v710 = 0;
    s32 v711 = 0;
    s32 v712 = 0;
    s32 v713 = 0;
    s32 v714 = 0;
    s32 v715 = 0;
    s32 v716 = 0;
    s32 v717 = 0;
    s32 v718 = 0;
    s32 v719 = 0;
    s32 v720 = 0;
    s32 v721 = 0;
    s32 v722 = 0;
    s32 v723 = 0;
    s32 v724 = 0;
    s32 v725 = 0;
    s32 v726 = 0;
    s32 v727 = 0;
    s32 v728 = 0;
    s32 v729 = 0;
    s32 v730 = 0;
    s32 v731 = 0;
    s32 v732 = 0;
    s32 v733 = 0;
    s32 v734 = 0;
    s32 v735 = 0;
    s32 v736 = 0;
    s32 v737 = 0;
    s32 v738 = 0;
    s32 v739 = 0;
    s32 v740 = 0;
    s32 v741 = 0;
    s32 v742 = 0;
    s32 v743 = 0;
    s32 v744 = 0;
    s32 v745 = 0;
    s32 v746 = 0;
    s32 v747 = 0;
    s32 v748 = 0;
    s32 v749 = 0;
    s32 v750 = 0;
    s32 v751 = 0;
    s32 v752 = 0;
    s32 v753 = 0;
    s32 v754 = 0;
    s32 v755 = 0;
    s32 v756 = 0;
    s32 v757 = 0;
    s32 v758 = 0;
    s32 v759 = 0;
    s32 v760 = 0;
    s32 v761 = 0;
    s32 v762 = 0;
    s32 v763 = 0;
    s32 v764 = 0;
    s32 v765 = 0;
    s32 v766 = 0;
    s32 v767 = 0;
    s32 v768 = 0;
    s32 v769 = 0;
    s32 v770 = 0;
    s32 v771 = 0;
    s32 v772 = 0;
    s32 v773 = 0;
    s32 v774 = 0;
    s32 v775 = 0;
    s32 v776 = 0;
    s32 v777 = 0;
    s32 v778 = 0;
    s32 v779 = 0;
    s32 v780 = 0;
    s32 v781 = 0;
    s32 v782 = 0;
    s32 v783 = 0;
    s32 v784 = 0;
    s32 v785 = 0;
    s32 v786 = 0;
    s32 v787 = 0;
    s32 v788 = 0;
    s32 v789 = 0;
    s32 v790 = 0;
    s32 v791 = 0;
    s32 v792 = 0;
    s32 v793 = 0;
    s32 v794 = 0;
    s32 v795 = 0;
    s32 v796 = 0;
    s32 v797 = 0;
    s32 v798 = 0;
    s32 v799 = 0;
    s32 v800 = 0;
    s32 v801 = 0;
    s32 v802 = 0;
    s32 v803 = 0;
    s32 v804 = 0;
    s32 v805 = 0;
    s32 v806 = 0;
    s32 v807 = 0;
    s32 v808 = 0;
    s32 v809 = 0;
    s32 v810 = 0;
    s32 v811 = 0;
    s32 v812 = 0;
    s32 v813 = 0;
    s32 v814 = 0;
    s32 v815 = 0;
    s32 v816 = 0;
    s32 v817 = 0;
    s32 v818 = 0;
    s32 v819 = 0;
    s32 v820 = 0;
    s32 v821 = 0;
    s32 v822 = 0;
    s32 v823 = 0;
    s32 v824 = 0;
    s32 v825 = 0;
    s32 v826 = 0;
    s32 v827 = 0;
    s32 v828 = 0;
    s32 v829 = 0;
    s32 v830 = 0;
    s32 v831 = 0;
    s32 v832 = 0;
    s32 v833 = 0;
    s32 v834 = 0;
    s32 v835 = 0;
    s32 v836 = 0;
    s32 v837 = 0;
    s32 v838 = 0;
    s32 v839 = 0;
    s32 v840 = 0;
    s32 v841 = 0;
    s32 v842 = 0;
    s32 v843 = 0;
    s32 v844 = 0;
    s32 v845 = 0;
    s32 v846 = 0;
    s32 v847 = 0;
    s32 v848 = 0;
    s32 v849 = 0;
    s32 v850 = 0;
    s32 v851 = 0;
    s32 v852 = 0;
    s32 v853 = 0;
    s32 v854 = 0;
    s32 v855 = 0;
    s32 v856 = 0;
    s32 v857 = 0;
    s32 v858 = 0;
    s32 v859 = 0;
    s32 v860 = 0;
    s32 v861 = 0;
    s32 v862 = 0;
    s32 v863 = 0;
    s32 v864 = 0;
    s32 v865 = 0;
    s32 v866 = 0;
    s32 v867 = 0;
    s32 v868 = 0;
    s32 v869 = 0;
    s32 v870 = 0;
    s32 v871 = 0;
    s32 v872 = 0;
    s32 v873 = 0;
    s32 v874 = 0;
    s32 v875 = 0;
    s32 v876 = 0;
    s32 v877 = 0;
    s32 v878 = 0;
    s32 v879 = 0;
    s32 v880 = 0;
    s32 v881 = 0;
    s32 v882 = 0;
    s32 v883 = 0;
    s32 v884 = 0;
    s32 v885 = 0;
    s32 v886 = 0;
    s32 v887 = 0;
    s32 v888 = 0;
    s32 v889 = 0;
    s32 v890 = 0;
    s32 v891 = 0;
    s32 v892 = 0;
    s32 v893 = 0;
    s32 v894 = 0;
    s32 v895 = 0;
    s32 v896 = 0;
    s32 v897 = 0;
    s32 v898 = 0;
    s32 v899 = 0;
    s32 v900 = 0;
    s32 v901 = 0;
    s32 v902 = 0;
    s32 v903 = 0;
    s32 v904 = 0;
    s32 v905 = 0;
    s32 v906 = 0;
    s32 v907 = 0;
    s32 v908 = 0;
    s32 v909 = 0;
    s32 v910 = 0;
    s32 v911 = 0;
    s32 v912 = 0;
    s32 v913 = 0;
    s32 v914 = 0;
    s32 v915 = 0;
    s32 v916 = 0;
    s32 v917 = 0;
    s32 v918 = 0;
    s32 v919 = 0;
    s32 v920 = 0;
    s32 v921 = 0;
    s32 v922 = 0;
    s32 v923 = 0;
    s32 v924 = 0;
    s32 v925 = 0;
    s32 v926 = 0;
    s32 v927 = 0;
    s32 v928 = 0;
    s32 v929 = 0;
    s32 v930 = 0;
    s32 v931 = 0;
    s32 v932 = 0;
    s32 v933 = 0;
    s32 v934 = 0;
    s32 v935 = 0;
    s32 v936 = 0;
    s32 v937 = 0;
    s32 v938 = 0;
    s32 v939 = 0;
    s32 v940 = 0;
    s32 v941 = 0;
    s32 v942 = 0;
    s32 v943 = 0;
    s32 v944 = 0;
    s32 v945 = 0;
    s32 v946 = 0;
    s32 v947 = 0;
    s32 v948 = 0;
    s32 v949 = 0;
    s32 v950 = 0;
    s32 v951 = 0;
    s32 v952 = 0;
    s32 v953 = 0;
    s32 v954 = 0;
    s32 v955 = 0;
    s32 v956 = 0;
    s32 v957 = 0;
    s32 v958 = 0;
    s32 v959 = 0;
    s32 v960 = 0;
    s32 v961 = 0;
    s32 v962 = 0;
    s32 v963 = 0;
    s32 v964 = 0;
    s32 v965 = 0;
    s32 v966 = 0;
    s32 v967 = 0;
    s32 v968 = 0;
    s32 v969 = 0;
    s32 v970 = 0;
    s32 v971 = 0;
    s32 v972 = 0;
    s32 v973 = 0;
    s32 v974 = 0;
    s32 v975 = 0;
    s32 v976 = 0;
    s32 v977 = 0;
    s32 v978 = 0;
    s32 v979 = 0;
    s32 v980 = 0;
    s32 v981 = 0;
    s32 v982 = 0;
    s32 v983 = 0;
    s32 v984 = 0;
    s32 v985 = 0;
    s32 v986 = 0;
    s32 v987 = 0;
    s32 v988 = 0;
    s32 v989 = 0;
    s32 v990 = 0;
    s32 v991 = 0;
    s32 v992 = 0;
    s32 v993 = 0;
    s32 result = 0;
    s32 v995 = 0;

  { u64 id_ = name2id("p_rxcb00"); mem<s32>(gc<u8>(0x80376280) + 4 * (0)) = (u32)(id_ >> 32); v0 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376284)) = P(v0);
  { u64 id_ = name2id("p_rxcb01"); mem<s32>(gc<u8>(0x80376298)) = (u32)(id_ >> 32); v1 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037629C)) = P(v1);
  { u64 id_ = name2id("p_rxcb02"); mem<s32>(gc<u8>(0x803762B0)) = (u32)(id_ >> 32); v2 = (u32)id_; }
  mem<s32>(gc<u8>(0x803762B4)) = P(v2);
  { u64 id_ = name2id("p_rxcb03"); mem<s32>(gc<u8>(0x803762C8)) = (u32)(id_ >> 32); v3 = (u32)id_; }
  mem<s32>(gc<u8>(0x803762CC)) = P(v3);
  { u64 id_ = name2id("p_rxcb04"); mem<s32>(gc<u8>(0x803762E0)) = (u32)(id_ >> 32); v4 = (u32)id_; }
  mem<s32>(gc<u8>(0x803762E4)) = P(v4);
  { u64 id_ = name2id("p_rxcb05"); mem<s32>(gc<u8>(0x803762F8)) = (u32)(id_ >> 32); v5 = (u32)id_; }
  mem<s32>(gc<u8>(0x803762FC)) = P(v5);
  { u64 id_ = name2id("p_rxcb06"); mem<s32>(gc<u8>(0x80376310)) = (u32)(id_ >> 32); v6 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376314)) = P(v6);
  { u64 id_ = name2id("p_rxcb07"); mem<s32>(gc<u8>(0x80376328)) = (u32)(id_ >> 32); v7 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037632C)) = P(v7);
  { u64 id_ = name2id("p_rxcb08"); mem<s32>(gc<u8>(0x80376340)) = (u32)(id_ >> 32); v8 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376344)) = P(v8);
  { u64 id_ = name2id("C_GARD00"); mem<s32>(gc<u8>(0x80376358)) = (u32)(id_ >> 32); v9 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037635C)) = P(v9);
  { u64 id_ = name2id("P_RXGT00"); mem<s32>(gc<u8>(0x80376370)) = (u32)(id_ >> 32); v10 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376374)) = P(v10);
  { u64 id_ = name2id("P_RXGT01"); mem<s32>(gc<u8>(0x80376388)) = (u32)(id_ >> 32); v11 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037638C)) = P(v11);
  { u64 id_ = name2id("P_RXGT02"); mem<s32>(gc<u8>(0x803763A0)) = (u32)(id_ >> 32); v12 = (u32)id_; }
  mem<s32>(gc<u8>(0x803763A4)) = P(v12);
  { u64 id_ = name2id("P_RXGT03"); mem<s32>(gc<u8>(0x803763B8)) = (u32)(id_ >> 32); v13 = (u32)id_; }
  mem<s32>(gc<u8>(0x803763BC)) = P(v13);
  { u64 id_ = name2id("P_RXGT04"); mem<s32>(gc<u8>(0x803763D0)) = (u32)(id_ >> 32); v14 = (u32)id_; }
  mem<s32>(gc<u8>(0x803763D4)) = P(v14);
  { u64 id_ = name2id("P_RXHH00"); mem<s32>(gc<u8>(0x803763E8)) = (u32)(id_ >> 32); v15 = (u32)id_; }
  mem<s32>(gc<u8>(0x803763EC)) = P(v15);
  { u64 id_ = name2id("P_RXHH01"); mem<s32>(gc<u8>(0x80376400)) = (u32)(id_ >> 32); v16 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376404)) = P(v16);
  { u64 id_ = name2id("P_RXHH02"); mem<s32>(gc<u8>(0x80376418)) = (u32)(id_ >> 32); v17 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037641C)) = P(v17);
  { u64 id_ = name2id("P_RXHH03"); mem<s32>(gc<u8>(0x80376430)) = (u32)(id_ >> 32); v18 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376434)) = P(v18);
  { u64 id_ = name2id("P_RXHH04"); mem<s32>(gc<u8>(0x80376448)) = (u32)(id_ >> 32); v19 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037644C)) = P(v19);
  { u64 id_ = name2id("P_RXHH05"); mem<s32>(gc<u8>(0x80376460)) = (u32)(id_ >> 32); v20 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376464)) = P(v20);
  { u64 id_ = name2id("P_RXHH06"); mem<s32>(gc<u8>(0x80376478)) = (u32)(id_ >> 32); v21 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037647C)) = P(v21);
  { u64 id_ = name2id("C_STUP00"); mem<s32>(gc<u8>(0x80376490)) = (u32)(id_ >> 32); v22 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376494)) = P(v22);
  { u64 id_ = name2id("C_STUP01"); mem<s32>(gc<u8>(0x803764A8)) = (u32)(id_ >> 32); v23 = (u32)id_; }
  mem<s32>(gc<u8>(0x803764AC)) = P(v23);
  { u64 id_ = name2id("C_STUP02"); mem<s32>(gc<u8>(0x803764C0)) = (u32)(id_ >> 32); v24 = (u32)id_; }
  mem<s32>(gc<u8>(0x803764C4)) = P(v24);
  { u64 id_ = name2id("C_NCET00"); mem<s32>(gc<u8>(0x803764D8)) = (u32)(id_ >> 32); v25 = (u32)id_; }
  mem<s32>(gc<u8>(0x803764DC)) = P(v25);
  { u64 id_ = name2id("E_THTS00"); mem<s32>(gc<u8>(0x803764F0)) = (u32)(id_ >> 32); v26 = (u32)id_; }
  mem<s32>(gc<u8>(0x803764F4)) = P(v26);
  { u64 id_ = name2id("E_THTS00"); mem<s32>(gc<u8>(0x80376508)) = (u32)(id_ >> 32); v27 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037650C)) = P(v27);
  { u64 id_ = name2id("E_THTS01"); mem<s32>(gc<u8>(0x80376520)) = (u32)(id_ >> 32); v28 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376524)) = P(v28);
  { u64 id_ = name2id("E_GRAT00"); mem<s32>(gc<u8>(0x80376538)) = (u32)(id_ >> 32); v29 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037653C)) = P(v29);
  { u64 id_ = name2id("E_GRAT01"); mem<s32>(gc<u8>(0x80376550)) = (u32)(id_ >> 32); v30 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376554)) = P(v30);
  { u64 id_ = name2id("E_JPAT00"); mem<s32>(gc<u8>(0x80376568)) = (u32)(id_ >> 32); v31 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037656C)) = P(v31);
  { u64 id_ = name2id("E_JPAT01"); mem<s32>(gc<u8>(0x80376580)) = (u32)(id_ >> 32); v32 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376584)) = P(v32);
  { u64 id_ = name2id("E_JPAT02"); mem<s32>(gc<u8>(0x80376598)) = (u32)(id_ >> 32); v33 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037659C)) = P(v33);
  { u64 id_ = name2id("E_JPAT03"); mem<s32>(gc<u8>(0x803765B0)) = (u32)(id_ >> 32); v34 = (u32)id_; }
  mem<s32>(gc<u8>(0x803765B4)) = P(v34);
  { u64 id_ = name2id("E_JPAT04"); mem<s32>(gc<u8>(0x803765C8)) = (u32)(id_ >> 32); v35 = (u32)id_; }
  mem<s32>(gc<u8>(0x803765CC)) = P(v35);
  { u64 id_ = name2id("E_JPAT05"); mem<s32>(gc<u8>(0x803765E0)) = (u32)(id_ >> 32); v36 = (u32)id_; }
  mem<s32>(gc<u8>(0x803765E4)) = P(v36);
  { u64 id_ = name2id("E_JPAT06"); mem<s32>(gc<u8>(0x803765F8)) = (u32)(id_ >> 32); v37 = (u32)id_; }
  mem<s32>(gc<u8>(0x803765FC)) = P(v37);
  { u64 id_ = name2id("E_JPAT07"); mem<s32>(gc<u8>(0x80376610)) = (u32)(id_ >> 32); v38 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376614)) = P(v38);
  { u64 id_ = name2id("E_JPAT08"); mem<s32>(gc<u8>(0x80376628)) = (u32)(id_ >> 32); v39 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037662C)) = P(v39);
  { u64 id_ = name2id("E_JPAT09"); mem<s32>(gc<u8>(0x80376640)) = (u32)(id_ >> 32); v40 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376644)) = P(v40);
  { u64 id_ = name2id("E_JPAT10"); mem<s32>(gc<u8>(0x80376658)) = (u32)(id_ >> 32); v41 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037665C)) = P(v41);
  { u64 id_ = name2id("E_JPAT11"); mem<s32>(gc<u8>(0x80376670)) = (u32)(id_ >> 32); v42 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376674)) = P(v42);
  { u64 id_ = name2id("P_SSLD00"); mem<s32>(gc<u8>(0x80376688)) = (u32)(id_ >> 32); v43 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037668C)) = P(v43);
  { u64 id_ = name2id("P_SSLD00"); mem<s32>(gc<u8>(0x803766A0)) = (u32)(id_ >> 32); v44 = (u32)id_; }
  mem<s32>(gc<u8>(0x803766A4)) = P(v44);
  { u64 id_ = name2id("P_SSLD01"); mem<s32>(gc<u8>(0x803766B8)) = (u32)(id_ >> 32); v45 = (u32)id_; }
  mem<s32>(gc<u8>(0x803766BC)) = P(v45);
  { u64 id_ = name2id("P_SSLD02"); mem<s32>(gc<u8>(0x803766D0)) = (u32)(id_ >> 32); v46 = (u32)id_; }
  mem<s32>(gc<u8>(0x803766D4)) = P(v46);
  { u64 id_ = name2id("P_SSLD03"); mem<s32>(gc<u8>(0x803766E8)) = (u32)(id_ >> 32); v47 = (u32)id_; }
  mem<s32>(gc<u8>(0x803766EC)) = P(v47);
  { u64 id_ = name2id("P_SSLD04"); mem<s32>(gc<u8>(0x80376700)) = (u32)(id_ >> 32); v48 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376704)) = P(v48);
  { u64 id_ = name2id("P_SSLD05"); mem<s32>(gc<u8>(0x80376718)) = (u32)(id_ >> 32); v49 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037671C)) = P(v49);
  { u64 id_ = name2id("P_SSLD06"); mem<s32>(gc<u8>(0x80376730)) = (u32)(id_ >> 32); v50 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376734)) = P(v50);
  { u64 id_ = name2id("P_SSLD07"); mem<s32>(gc<u8>(0x80376748)) = (u32)(id_ >> 32); v51 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037674C)) = P(v51);
  { u64 id_ = name2id("P_SSLD08"); mem<s32>(gc<u8>(0x80376760)) = (u32)(id_ >> 32); v52 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376764)) = P(v52);
  { u64 id_ = name2id("P_SSLD06"); mem<s32>(gc<u8>(0x80376778)) = (u32)(id_ >> 32); v53 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037677C)) = P(v53);
  { u64 id_ = name2id("P_SSLD07"); mem<s32>(gc<u8>(0x80376790)) = (u32)(id_ >> 32); v54 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376794)) = P(v54);
  { u64 id_ = name2id("E_CANN00"); mem<s32>(gc<u8>(0x803767A8)) = (u32)(id_ >> 32); v55 = (u32)id_; }
  mem<s32>(gc<u8>(0x803767AC)) = P(v55);
  { u64 id_ = name2id("P_MSCD00"); mem<s32>(gc<u8>(0x803767C0)) = (u32)(id_ >> 32); v56 = (u32)id_; }
  mem<s32>(gc<u8>(0x803767C4)) = P(v56);
  { u64 id_ = name2id("P_MSCD01"); mem<s32>(gc<u8>(0x803767D8)) = (u32)(id_ >> 32); v57 = (u32)id_; }
  mem<s32>(gc<u8>(0x803767DC)) = P(v57);
  { u64 id_ = name2id("P_MSCD02"); mem<s32>(gc<u8>(0x803767F0)) = (u32)(id_ >> 32); v58 = (u32)id_; }
  mem<s32>(gc<u8>(0x803767F4)) = P(v58);
  { u64 id_ = name2id("P_MSCD03"); mem<s32>(gc<u8>(0x80376808)) = (u32)(id_ >> 32); v59 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037680C)) = P(v59);
  { u64 id_ = name2id("B_WJSA00"); mem<s32>(gc<u8>(0x80376820)) = (u32)(id_ >> 32); v60 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376824)) = P(v60);
  { u64 id_ = name2id("B_WJSA01"); mem<s32>(gc<u8>(0x80376838)) = (u32)(id_ >> 32); v61 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037683C)) = P(v61);
  { u64 id_ = name2id("B_WJSA02"); mem<s32>(gc<u8>(0x80376850)) = (u32)(id_ >> 32); v62 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376854)) = P(v62);
  { u64 id_ = name2id("B_WJSA03"); mem<s32>(gc<u8>(0x80376868)) = (u32)(id_ >> 32); v63 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037686C)) = P(v63);
  { u64 id_ = name2id("B_WJSA04"); mem<s32>(gc<u8>(0x80376880)) = (u32)(id_ >> 32); v64 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376884)) = P(v64);
  { u64 id_ = name2id("B_WJSA06"); mem<s32>(gc<u8>(0x80376898)) = (u32)(id_ >> 32); v65 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037689C)) = P(v65);
  { u64 id_ = name2id("B_WJSA07"); mem<s32>(gc<u8>(0x803768B0)) = (u32)(id_ >> 32); v66 = (u32)id_; }
  mem<s32>(gc<u8>(0x803768B4)) = P(v66);
  { u64 id_ = name2id("B_WJSA08"); mem<s32>(gc<u8>(0x803768C8)) = (u32)(id_ >> 32); v67 = (u32)id_; }
  mem<s32>(gc<u8>(0x803768CC)) = P(v67);
  { u64 id_ = name2id("B_WJSA09"); mem<s32>(gc<u8>(0x803768E0)) = (u32)(id_ >> 32); v68 = (u32)id_; }
  mem<s32>(gc<u8>(0x803768E4)) = P(v68);
  { u64 id_ = name2id("B_WJSA10"); mem<s32>(gc<u8>(0x803768F8)) = (u32)(id_ >> 32); v69 = (u32)id_; }
  mem<s32>(gc<u8>(0x803768FC)) = P(v69);
  { u64 id_ = name2id("B_WJSA15"); mem<s32>(gc<u8>(0x80376910)) = (u32)(id_ >> 32); v70 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376914)) = P(v70);
  { u64 id_ = name2id("B_WJSA16"); mem<s32>(gc<u8>(0x80376928)) = (u32)(id_ >> 32); v71 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037692C)) = P(v71);
  { u64 id_ = name2id("B_WJSA17"); mem<s32>(gc<u8>(0x80376940)) = (u32)(id_ >> 32); v72 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376944)) = P(v72);
  { u64 id_ = name2id("B_WJSA18"); mem<s32>(gc<u8>(0x80376958)) = (u32)(id_ >> 32); v73 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037695C)) = P(v73);
  { u64 id_ = name2id("B_WJSA19"); mem<s32>(gc<u8>(0x80376970)) = (u32)(id_ >> 32); v74 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376974)) = P(v74);
  { u64 id_ = name2id("B_WJSA20"); mem<s32>(gc<u8>(0x80376988)) = (u32)(id_ >> 32); v75 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037698C)) = P(v75);
  { u64 id_ = name2id("B_WJSA21"); mem<s32>(gc<u8>(0x803769A0)) = (u32)(id_ >> 32); v76 = (u32)id_; }
  mem<s32>(gc<u8>(0x803769A4)) = P(v76);
  { u64 id_ = name2id("B_WJSA22"); mem<s32>(gc<u8>(0x803769B8)) = (u32)(id_ >> 32); v77 = (u32)id_; }
  mem<s32>(gc<u8>(0x803769BC)) = P(v77);
  { u64 id_ = name2id("B_WJSA23"); mem<s32>(gc<u8>(0x803769D0)) = (u32)(id_ >> 32); v78 = (u32)id_; }
  mem<s32>(gc<u8>(0x803769D4)) = P(v78);
  { u64 id_ = name2id("B_WJDJ02"); mem<s32>(gc<u8>(0x803769E8)) = (u32)(id_ >> 32); v79 = (u32)id_; }
  mem<s32>(gc<u8>(0x803769EC)) = P(v79);
  { u64 id_ = name2id("B_WJDJ03"); mem<s32>(gc<u8>(0x80376A00)) = (u32)(id_ >> 32); v80 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376A04)) = P(v80);
  { u64 id_ = name2id("C_SONC01"); mem<s32>(gc<u8>(0x80376A18)) = (u32)(id_ >> 32); v81 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376A1C)) = P(v81);
  { u64 id_ = name2id("B_WJWA00"); mem<s32>(gc<u8>(0x80376A30)) = (u32)(id_ >> 32); v82 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376A34)) = P(v82);
  { u64 id_ = name2id("B_WJWA01"); mem<s32>(gc<u8>(0x80376A48)) = (u32)(id_ >> 32); v83 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376A4C)) = P(v83);
  { u64 id_ = name2id("B_WJNA00"); mem<s32>(gc<u8>(0x80376A60)) = (u32)(id_ >> 32); v84 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376A64)) = P(v84);
  { u64 id_ = name2id("B_WJNA01"); mem<s32>(gc<u8>(0x80376A78)) = (u32)(id_ >> 32); v85 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376A7C)) = P(v85);
  { u64 id_ = name2id("B_WJNA02"); mem<s32>(gc<u8>(0x80376A90)) = (u32)(id_ >> 32); v86 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376A94)) = P(v86);
  { u64 id_ = name2id("B_WJNA03"); mem<s32>(gc<u8>(0x80376AA8)) = (u32)(id_ >> 32); v87 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376AAC)) = P(v87);
  { u64 id_ = name2id("E_NMAZ00"); mem<s32>(gc<u8>(0x80376AC0)) = (u32)(id_ >> 32); v88 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376AC4)) = P(v88);
  { u64 id_ = name2id("E_NMAZ01"); mem<s32>(gc<u8>(0x80376AD8)) = (u32)(id_ >> 32); v89 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376ADC)) = P(v89);
  { u64 id_ = name2id("E_NMAZ02"); mem<s32>(gc<u8>(0x80376AF0)) = (u32)(id_ >> 32); v90 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376AF4)) = P(v90);
  { u64 id_ = name2id("E_NMAZ03"); mem<s32>(gc<u8>(0x80376B08)) = (u32)(id_ >> 32); v91 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376B0C)) = P(v91);
  { u64 id_ = name2id("E_NMAZ04"); mem<s32>(gc<u8>(0x80376B20)) = (u32)(id_ >> 32); v92 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376B24)) = P(v92);
  { u64 id_ = name2id("E_NMAZ05"); mem<s32>(gc<u8>(0x80376B38)) = (u32)(id_ >> 32); v93 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376B3C)) = P(v93);
  { u64 id_ = name2id("C_CHIT00"); mem<s32>(gc<u8>(0x80376B50)) = (u32)(id_ >> 32); v94 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376B54)) = P(v94);
  { u64 id_ = name2id("C_CHIT01"); mem<s32>(gc<u8>(0x80376B68)) = (u32)(id_ >> 32); v95 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376B6C)) = P(v95);
  { u64 id_ = name2id("C_CHIT02"); mem<s32>(gc<u8>(0x80376B80)) = (u32)(id_ >> 32); v96 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376B84)) = P(v96);
  { u64 id_ = name2id("C_CHIT03"); mem<s32>(gc<u8>(0x80376B98)) = (u32)(id_ >> 32); v97 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376B9C)) = P(v97);
  { u64 id_ = name2id("C_CHIT04"); mem<s32>(gc<u8>(0x80376BB0)) = (u32)(id_ >> 32); v98 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376BB4)) = P(v98);
  { u64 id_ = name2id("C_CHIT05"); mem<s32>(gc<u8>(0x80376BC8)) = (u32)(id_ >> 32); v99 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376BCC)) = P(v99);
  { u64 id_ = name2id("C_CHIT00"); mem<s32>(gc<u8>(0x80376BE0)) = (u32)(id_ >> 32); v100 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376BE4)) = P(v100);
  { u64 id_ = name2id("C_CHIT01"); mem<s32>(gc<u8>(0x80376BF8)) = (u32)(id_ >> 32); v101 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376BFC)) = P(v101);
  { u64 id_ = name2id("C_CHIT05"); mem<s32>(gc<u8>(0x80376C10)) = (u32)(id_ >> 32); v102 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376C14)) = P(v102);
  { u64 id_ = name2id("E_CEXE00"); mem<s32>(gc<u8>(0x80376C28)) = (u32)(id_ >> 32); v103 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376C2C)) = P(v103);
  { u64 id_ = name2id("E_CEXE01"); mem<s32>(gc<u8>(0x80376C40)) = (u32)(id_ >> 32); v104 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376C44)) = P(v104);
  { u64 id_ = name2id("E_CEXE02"); mem<s32>(gc<u8>(0x80376C58)) = (u32)(id_ >> 32); v105 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376C5C)) = P(v105);
  { u64 id_ = name2id("E_CEXE03"); mem<s32>(gc<u8>(0x80376C70)) = (u32)(id_ >> 32); v106 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376C74)) = P(v106);
  { u64 id_ = name2id("E_CEXE04"); mem<s32>(gc<u8>(0x80376C88)) = (u32)(id_ >> 32); v107 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376C8C)) = P(v107);
  { u64 id_ = name2id("E_CEXE05"); mem<s32>(gc<u8>(0x80376CA0)) = (u32)(id_ >> 32); v108 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376CA4)) = P(v108);
  { u64 id_ = name2id("E_HEXE00"); mem<s32>(gc<u8>(0x80376CB8)) = (u32)(id_ >> 32); v109 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376CBC)) = P(v109);
  { u64 id_ = name2id("E_HEXE01"); mem<s32>(gc<u8>(0x80376CD0)) = (u32)(id_ >> 32); v110 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376CD4)) = P(v110);
  { u64 id_ = name2id("E_HEXE02"); mem<s32>(gc<u8>(0x80376CE8)) = (u32)(id_ >> 32); v111 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376CEC)) = P(v111);
  { u64 id_ = name2id("E_HEXE03"); mem<s32>(gc<u8>(0x80376D00)) = (u32)(id_ >> 32); v112 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376D04)) = P(v112);
  { u64 id_ = name2id("F_RXFB00"); mem<s32>(gc<u8>(0x80376D18)) = (u32)(id_ >> 32); v113 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376D1C)) = P(v113);
  { u64 id_ = name2id("F_RXFB01"); mem<s32>(gc<u8>(0x80376D30)) = (u32)(id_ >> 32); v114 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376D34)) = P(v114);
  { u64 id_ = name2id("F_RXFB02"); mem<s32>(gc<u8>(0x80376D48)) = (u32)(id_ >> 32); v115 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376D4C)) = P(v115);
  { u64 id_ = name2id("F_RXFB03"); mem<s32>(gc<u8>(0x80376D60)) = (u32)(id_ >> 32); v116 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376D64)) = P(v116);
  { u64 id_ = name2id("F_RXFB04"); mem<s32>(gc<u8>(0x80376D78)) = (u32)(id_ >> 32); v117 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376D7C)) = P(v117);
  { u64 id_ = name2id("F_RXFB05"); mem<s32>(gc<u8>(0x80376D90)) = (u32)(id_ >> 32); v118 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376D94)) = P(v118);
  { u64 id_ = name2id("C_BYAT00"); mem<s32>(gc<u8>(0x80376DA8)) = (u32)(id_ >> 32); v119 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376DAC)) = P(v119);
  { u64 id_ = name2id("C_BYAT01"); mem<s32>(gc<u8>(0x80376DC0)) = (u32)(id_ >> 32); v120 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376DC4)) = P(v120);
  { u64 id_ = name2id("C_BYAT02"); mem<s32>(gc<u8>(0x80376DD8)) = (u32)(id_ >> 32); v121 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376DDC)) = P(v121);
  { u64 id_ = name2id("C_BYAT03"); mem<s32>(gc<u8>(0x80376DF0)) = (u32)(id_ >> 32); v122 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376DF4)) = P(v122);
  { u64 id_ = name2id("C_BYAT05"); mem<s32>(gc<u8>(0x80376E08)) = (u32)(id_ >> 32); v123 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376E0C)) = P(v123);
  { u64 id_ = name2id("C_BYAT06"); mem<s32>(gc<u8>(0x80376E20)) = (u32)(id_ >> 32); v124 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376E24)) = P(v124);
  { u64 id_ = name2id("C_BYAT07"); mem<s32>(gc<u8>(0x80376E38)) = (u32)(id_ >> 32); v125 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376E3C)) = P(v125);
  { u64 id_ = name2id("C_BYAT08"); mem<s32>(gc<u8>(0x80376E50)) = (u32)(id_ >> 32); v126 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376E54)) = P(v126);
  { u64 id_ = name2id("C_BSMZ00"); mem<s32>(gc<u8>(0x80376E68)) = (u32)(id_ >> 32); v127 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376E6C)) = P(v127);
  { u64 id_ = name2id("C_BSMZ01"); mem<s32>(gc<u8>(0x80376E80)) = (u32)(id_ >> 32); v128 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376E84)) = P(v128);
  { u64 id_ = name2id("C_BSMZ02"); mem<s32>(gc<u8>(0x80376E98)) = (u32)(id_ >> 32); v129 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376E9C)) = P(v129);
  { u64 id_ = name2id("C_BSMZ03"); mem<s32>(gc<u8>(0x80376EB0)) = (u32)(id_ >> 32); v130 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376EB4)) = P(v130);
  { u64 id_ = name2id("C_BSMZ04"); mem<s32>(gc<u8>(0x80376EC8)) = (u32)(id_ >> 32); v131 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376ECC)) = P(v131);
  { u64 id_ = name2id("E_MTAT00"); mem<s32>(gc<u8>(0x80376EE0)) = (u32)(id_ >> 32); v132 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376EE4)) = P(v132);
  { u64 id_ = name2id("E_MTAT01"); mem<s32>(gc<u8>(0x80376EF8)) = (u32)(id_ >> 32); v133 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376EFC)) = P(v133);
  { u64 id_ = name2id("E_MTAT02"); mem<s32>(gc<u8>(0x80376F10)) = (u32)(id_ >> 32); v134 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376F14)) = P(v134);
  { u64 id_ = name2id("E_MTAT03"); mem<s32>(gc<u8>(0x80376F28)) = (u32)(id_ >> 32); v135 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376F2C)) = P(v135);
  { u64 id_ = name2id("E_MTAT04"); mem<s32>(gc<u8>(0x80376F40)) = (u32)(id_ >> 32); v136 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376F44)) = P(v136);
  { u64 id_ = name2id("E_MTAT05"); mem<s32>(gc<u8>(0x80376F58)) = (u32)(id_ >> 32); v137 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376F5C)) = P(v137);
  { u64 id_ = name2id("E_MTAT06"); mem<s32>(gc<u8>(0x80376F70)) = (u32)(id_ >> 32); v138 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376F74)) = P(v138);
  { u64 id_ = name2id("E_MTAT07"); mem<s32>(gc<u8>(0x80376F88)) = (u32)(id_ >> 32); v139 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376F8C)) = P(v139);
  { u64 id_ = name2id("E_MTAT08"); mem<s32>(gc<u8>(0x80376FA0)) = (u32)(id_ >> 32); v140 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376FA4)) = P(v140);
  { u64 id_ = name2id("E_MTAT09"); mem<s32>(gc<u8>(0x80376FB8)) = (u32)(id_ >> 32); v141 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376FBC)) = P(v141);
  { u64 id_ = name2id("E_MTAT10"); mem<s32>(gc<u8>(0x80376FD0)) = (u32)(id_ >> 32); v142 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376FD4)) = P(v142);
  { u64 id_ = name2id("C_PWBK00"); mem<s32>(gc<u8>(0x80376FE8)) = (u32)(id_ >> 32); v143 = (u32)id_; }
  mem<s32>(gc<u8>(0x80376FEC)) = P(v143);
  { u64 id_ = name2id("C_PWBK01"); mem<s32>(gc<u8>(0x80377000)) = (u32)(id_ >> 32); v144 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377004)) = P(v144);
  { u64 id_ = name2id("C_PWBK03"); mem<s32>(gc<u8>(0x80377018)) = (u32)(id_ >> 32); v145 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037701C)) = P(v145);
  { u64 id_ = name2id("C_PWBK04"); mem<s32>(gc<u8>(0x80377030)) = (u32)(id_ >> 32); v146 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377034)) = P(v146);
  { u64 id_ = name2id("C_PWBK05"); mem<s32>(gc<u8>(0x80377048)) = (u32)(id_ >> 32); v147 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037704C)) = P(v147);
  { u64 id_ = name2id("C_PWBK06"); mem<s32>(gc<u8>(0x80377060)) = (u32)(id_ >> 32); v148 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377064)) = P(v148);
  { u64 id_ = name2id("C_PWBK07"); mem<s32>(gc<u8>(0x80377078)) = (u32)(id_ >> 32); v149 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037707C)) = P(v149);
  { u64 id_ = name2id("E_IAPP00"); mem<s32>(gc<u8>(0x80377090)) = (u32)(id_ >> 32); v150 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377094)) = P(v150);
  { u64 id_ = name2id("E_IAPP01"); mem<s32>(gc<u8>(0x803770A8)) = (u32)(id_ >> 32); v151 = (u32)id_; }
  mem<s32>(gc<u8>(0x803770AC)) = P(v151);
  { u64 id_ = name2id("E_IAPP02"); mem<s32>(gc<u8>(0x803770C0)) = (u32)(id_ >> 32); v152 = (u32)id_; }
  mem<s32>(gc<u8>(0x803770C4)) = P(v152);
  { u64 id_ = name2id("E_IAPP03"); mem<s32>(gc<u8>(0x803770D8)) = (u32)(id_ >> 32); v153 = (u32)id_; }
  mem<s32>(gc<u8>(0x803770DC)) = P(v153);
  { u64 id_ = name2id("E_IAPP04"); mem<s32>(gc<u8>(0x803770F0)) = (u32)(id_ >> 32); v154 = (u32)id_; }
  mem<s32>(gc<u8>(0x803770F4)) = P(v154);
  { u64 id_ = name2id("TSAST_00"); mem<s32>(gc<u8>(0x80377108)) = (u32)(id_ >> 32); v155 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037710C)) = P(v155);
  { u64 id_ = name2id("E_ICPP00"); mem<s32>(gc<u8>(0x80377120)) = (u32)(id_ >> 32); v156 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377124)) = P(v156);
  { u64 id_ = name2id("E_ICPP01"); mem<s32>(gc<u8>(0x80377138)) = (u32)(id_ >> 32); v157 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037713C)) = P(v157);
  { u64 id_ = name2id("E_KEHT00"); mem<s32>(gc<u8>(0x80377150)) = (u32)(id_ >> 32); v158 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377154)) = P(v158);
  { u64 id_ = name2id("E_KEHT01"); mem<s32>(gc<u8>(0x80377168)) = (u32)(id_ >> 32); v159 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037716C)) = P(v159);
  { u64 id_ = name2id("E_KEHT02"); mem<s32>(gc<u8>(0x80377180)) = (u32)(id_ >> 32); v160 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377184)) = P(v160);
  { u64 id_ = name2id("E_KEHT03"); mem<s32>(gc<u8>(0x80377198)) = (u32)(id_ >> 32); v161 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037719C)) = P(v161);
  { u64 id_ = name2id("E_KEHT04"); mem<s32>(gc<u8>(0x803771B0)) = (u32)(id_ >> 32); v162 = (u32)id_; }
  mem<s32>(gc<u8>(0x803771B4)) = P(v162);
  { u64 id_ = name2id("E_SWHT01"); mem<s32>(gc<u8>(0x803771C8)) = (u32)(id_ >> 32); v163 = (u32)id_; }
  mem<s32>(gc<u8>(0x803771CC)) = P(v163);
  { u64 id_ = name2id("P_AXST00"); mem<s32>(gc<u8>(0x803771E0)) = (u32)(id_ >> 32); v164 = (u32)id_; }
  mem<s32>(gc<u8>(0x803771E4)) = P(v164);
  { u64 id_ = name2id("P_AXST01"); mem<s32>(gc<u8>(0x803771F8)) = (u32)(id_ >> 32); v165 = (u32)id_; }
  mem<s32>(gc<u8>(0x803771FC)) = P(v165);
  { u64 id_ = name2id("P_AXST02"); mem<s32>(gc<u8>(0x80377210)) = (u32)(id_ >> 32); v166 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377214)) = P(v166);
  { u64 id_ = name2id("C_FSHT00"); mem<s32>(gc<u8>(0x80377228)) = (u32)(id_ >> 32); v167 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037722C)) = P(v167);
  { u64 id_ = name2id("C_FSHT01"); mem<s32>(gc<u8>(0x80377240)) = (u32)(id_ >> 32); v168 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377244)) = P(v168);
  { u64 id_ = name2id("C_FSHT02"); mem<s32>(gc<u8>(0x80377258)) = (u32)(id_ >> 32); v169 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037725C)) = P(v169);
  { u64 id_ = name2id("C_FSHT03"); mem<s32>(gc<u8>(0x80377270)) = (u32)(id_ >> 32); v170 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377274)) = P(v170);
  { u64 id_ = name2id("C_FSHT04"); mem<s32>(gc<u8>(0x80377288)) = (u32)(id_ >> 32); v171 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037728C)) = P(v171);
  { u64 id_ = name2id("S_TENS00"); mem<s32>(gc<u8>(0x803772A0)) = (u32)(id_ >> 32); v172 = (u32)id_; }
  mem<s32>(gc<u8>(0x803772A4)) = P(v172);
  { u64 id_ = name2id("S_TENS01"); mem<s32>(gc<u8>(0x803772B8)) = (u32)(id_ >> 32); v173 = (u32)id_; }
  mem<s32>(gc<u8>(0x803772BC)) = P(v173);
  { u64 id_ = name2id("S_TENS02"); mem<s32>(gc<u8>(0x803772D0)) = (u32)(id_ >> 32); v174 = (u32)id_; }
  mem<s32>(gc<u8>(0x803772D4)) = P(v174);
  { u64 id_ = name2id("S_TENS03"); mem<s32>(gc<u8>(0x803772E8)) = (u32)(id_ >> 32); v175 = (u32)id_; }
  mem<s32>(gc<u8>(0x803772EC)) = P(v175);
  { u64 id_ = name2id("S_TENS05"); mem<s32>(gc<u8>(0x80377300)) = (u32)(id_ >> 32); v176 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377304)) = P(v176);
  { u64 id_ = name2id("S_TENS06"); mem<s32>(gc<u8>(0x80377318)) = (u32)(id_ >> 32); v177 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037731C)) = P(v177);
  { u64 id_ = name2id("C_DASH00"); mem<s32>(gc<u8>(0x80377330)) = (u32)(id_ >> 32); v178 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377334)) = P(v178);
  { u64 id_ = name2id("C_DASH01"); mem<s32>(gc<u8>(0x80377348)) = (u32)(id_ >> 32); v179 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037734C)) = P(v179);
  { u64 id_ = name2id("C_DASH02"); mem<s32>(gc<u8>(0x80377360)) = (u32)(id_ >> 32); v180 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377364)) = P(v180);
  { u64 id_ = name2id("C_DASH03"); mem<s32>(gc<u8>(0x80377378)) = (u32)(id_ >> 32); v181 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037737C)) = P(v181);
  { u64 id_ = name2id("C_DASH04"); mem<s32>(gc<u8>(0x80377390)) = (u32)(id_ >> 32); v182 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377394)) = P(v182);
  { u64 id_ = name2id("C_DASH05"); mem<s32>(gc<u8>(0x803773A8)) = (u32)(id_ >> 32); v183 = (u32)id_; }
  mem<s32>(gc<u8>(0x803773AC)) = P(v183);
  { u64 id_ = name2id("C_DASH00"); mem<s32>(gc<u8>(0x803773C0)) = (u32)(id_ >> 32); v184 = (u32)id_; }
  mem<s32>(gc<u8>(0x803773C4)) = P(v184);
  { u64 id_ = name2id("C_DASH01"); mem<s32>(gc<u8>(0x803773D8)) = (u32)(id_ >> 32); v185 = (u32)id_; }
  mem<s32>(gc<u8>(0x803773DC)) = P(v185);
  { u64 id_ = name2id("C_DASH02"); mem<s32>(gc<u8>(0x803773F0)) = (u32)(id_ >> 32); v186 = (u32)id_; }
  mem<s32>(gc<u8>(0x803773F4)) = P(v186);
  { u64 id_ = name2id("C_DASH03"); mem<s32>(gc<u8>(0x80377408)) = (u32)(id_ >> 32); v187 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037740C)) = P(v187);
  { u64 id_ = name2id("C_DASH04"); mem<s32>(gc<u8>(0x80377420)) = (u32)(id_ >> 32); v188 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377424)) = P(v188);
  { u64 id_ = name2id("C_DASH05"); mem<s32>(gc<u8>(0x80377438)) = (u32)(id_ >> 32); v189 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037743C)) = P(v189);
  { u64 id_ = name2id("S_CRST00"); mem<s32>(gc<u8>(0x80377450)) = (u32)(id_ >> 32); v190 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377454)) = P(v190);
  { u64 id_ = name2id("S_CRST01"); mem<s32>(gc<u8>(0x80377468)) = (u32)(id_ >> 32); v191 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037746C)) = P(v191);
  { u64 id_ = name2id("S_CRST02"); mem<s32>(gc<u8>(0x80377480)) = (u32)(id_ >> 32); v192 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377484)) = P(v192);
  { u64 id_ = name2id("S_CRST03"); mem<s32>(gc<u8>(0x80377498)) = (u32)(id_ >> 32); v193 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037749C)) = P(v193);
  { u64 id_ = name2id("S_CRST04"); mem<s32>(gc<u8>(0x803774B0)) = (u32)(id_ >> 32); v194 = (u32)id_; }
  mem<s32>(gc<u8>(0x803774B4)) = P(v194);
  { u64 id_ = name2id("S_CRST05"); mem<s32>(gc<u8>(0x803774C8)) = (u32)(id_ >> 32); v195 = (u32)id_; }
  mem<s32>(gc<u8>(0x803774CC)) = P(v195);
  { u64 id_ = name2id("S_CRST06"); mem<s32>(gc<u8>(0x803774E0)) = (u32)(id_ >> 32); v196 = (u32)id_; }
  mem<s32>(gc<u8>(0x803774E4)) = P(v196);
  { u64 id_ = name2id("S_CRST07"); mem<s32>(gc<u8>(0x803774F8)) = (u32)(id_ >> 32); v197 = (u32)id_; }
  mem<s32>(gc<u8>(0x803774FC)) = P(v197);
  { u64 id_ = name2id("S_CRST08"); mem<s32>(gc<u8>(0x80377510)) = (u32)(id_ >> 32); v198 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377514)) = P(v198);
  { u64 id_ = name2id("S_CRST09"); mem<s32>(gc<u8>(0x80377528)) = (u32)(id_ >> 32); v199 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037752C)) = P(v199);
  { u64 id_ = name2id("S_CRST10"); mem<s32>(gc<u8>(0x80377540)) = (u32)(id_ >> 32); v200 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377544)) = P(v200);
  { u64 id_ = name2id("S_CRST11"); mem<s32>(gc<u8>(0x80377558)) = (u32)(id_ >> 32); v201 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037755C)) = P(v201);
  { u64 id_ = name2id("S_CRST12"); mem<s32>(gc<u8>(0x80377570)) = (u32)(id_ >> 32); v202 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377574)) = P(v202);
  { u64 id_ = name2id("S_CRST13"); mem<s32>(gc<u8>(0x80377588)) = (u32)(id_ >> 32); v203 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037758C)) = P(v203);
  { u64 id_ = name2id("S_EYTG00"); mem<s32>(gc<u8>(0x803775A0)) = (u32)(id_ >> 32); v204 = (u32)id_; }
  mem<s32>(gc<u8>(0x803775A4)) = P(v204);
  { u64 id_ = name2id("S_EYTG01"); mem<s32>(gc<u8>(0x803775B8)) = (u32)(id_ >> 32); v205 = (u32)id_; }
  mem<s32>(gc<u8>(0x803775BC)) = P(v205);
  { u64 id_ = name2id("S_EYTG02"); mem<s32>(gc<u8>(0x803775D0)) = (u32)(id_ >> 32); v206 = (u32)id_; }
  mem<s32>(gc<u8>(0x803775D4)) = P(v206);
  { u64 id_ = name2id("S_EYTG03"); mem<s32>(gc<u8>(0x803775E8)) = (u32)(id_ >> 32); v207 = (u32)id_; }
  mem<s32>(gc<u8>(0x803775EC)) = P(v207);
  { u64 id_ = name2id("C_STRE00"); mem<s32>(gc<u8>(0x80377600)) = (u32)(id_ >> 32); v208 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377604)) = P(v208);
  { u64 id_ = name2id("C_STRE01"); mem<s32>(gc<u8>(0x80377618)) = (u32)(id_ >> 32); v209 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037761C)) = P(v209);
  { u64 id_ = name2id("C_STRE02"); mem<s32>(gc<u8>(0x80377630)) = (u32)(id_ >> 32); v210 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377634)) = P(v210);
  { u64 id_ = name2id("C_STRE03"); mem<s32>(gc<u8>(0x80377648)) = (u32)(id_ >> 32); v211 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037764C)) = P(v211);
  { u64 id_ = name2id("C_STRE04"); mem<s32>(gc<u8>(0x80377660)) = (u32)(id_ >> 32); v212 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377664)) = P(v212);
  { u64 id_ = name2id("C_STRE05"); mem<s32>(gc<u8>(0x80377678)) = (u32)(id_ >> 32); v213 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037767C)) = P(v213);
  { u64 id_ = name2id("C_STRE06"); mem<s32>(gc<u8>(0x80377690)) = (u32)(id_ >> 32); v214 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377694)) = P(v214);
  { u64 id_ = name2id("C_STRE07"); mem<s32>(gc<u8>(0x803776A8)) = (u32)(id_ >> 32); v215 = (u32)id_; }
  mem<s32>(gc<u8>(0x803776AC)) = P(v215);
  { u64 id_ = name2id("C_RCVR00"); mem<s32>(gc<u8>(0x803776C0)) = (u32)(id_ >> 32); v216 = (u32)id_; }
  mem<s32>(gc<u8>(0x803776C4)) = P(v216);
  { u64 id_ = name2id("C_RCVR01"); mem<s32>(gc<u8>(0x803776D8)) = (u32)(id_ >> 32); v217 = (u32)id_; }
  mem<s32>(gc<u8>(0x803776DC)) = P(v217);
  { u64 id_ = name2id("C_RCVR02"); mem<s32>(gc<u8>(0x803776F0)) = (u32)(id_ >> 32); v218 = (u32)id_; }
  mem<s32>(gc<u8>(0x803776F4)) = P(v218);
  { u64 id_ = name2id("C_RCVR03"); mem<s32>(gc<u8>(0x80377708)) = (u32)(id_ >> 32); v219 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037770C)) = P(v219);
  { u64 id_ = name2id("C_RCVR04"); mem<s32>(gc<u8>(0x80377720)) = (u32)(id_ >> 32); v220 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377724)) = P(v220);
  { u64 id_ = name2id("C_RCVR05"); mem<s32>(gc<u8>(0x80377738)) = (u32)(id_ >> 32); v221 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037773C)) = P(v221);
  { u64 id_ = name2id("C_RCVR06"); mem<s32>(gc<u8>(0x80377750)) = (u32)(id_ >> 32); v222 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377754)) = P(v222);
  { u64 id_ = name2id("C_CBDW00"); mem<s32>(gc<u8>(0x80377768)) = (u32)(id_ >> 32); v223 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037776C)) = P(v223);
  { u64 id_ = name2id("C_CBDW01"); mem<s32>(gc<u8>(0x80377780)) = (u32)(id_ >> 32); v224 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377784)) = P(v224);
  { u64 id_ = name2id("C_CBDW02"); mem<s32>(gc<u8>(0x80377798)) = (u32)(id_ >> 32); v225 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037779C)) = P(v225);
  { u64 id_ = name2id("C_CBDW03"); mem<s32>(gc<u8>(0x803777B0)) = (u32)(id_ >> 32); v226 = (u32)id_; }
  mem<s32>(gc<u8>(0x803777B4)) = P(v226);
  { u64 id_ = name2id("C_CBDW04"); mem<s32>(gc<u8>(0x803777C8)) = (u32)(id_ >> 32); v227 = (u32)id_; }
  mem<s32>(gc<u8>(0x803777CC)) = P(v227);
  { u64 id_ = name2id("C_CBDW05"); mem<s32>(gc<u8>(0x803777E0)) = (u32)(id_ >> 32); v228 = (u32)id_; }
  mem<s32>(gc<u8>(0x803777E4)) = P(v228);
  { u64 id_ = name2id("C_CBDW06"); mem<s32>(gc<u8>(0x803777F8)) = (u32)(id_ >> 32); v229 = (u32)id_; }
  mem<s32>(gc<u8>(0x803777FC)) = P(v229);
  { u64 id_ = name2id("C_CBUP00"); mem<s32>(gc<u8>(0x80377810)) = (u32)(id_ >> 32); v230 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377814)) = P(v230);
  { u64 id_ = name2id("C_CBUP01"); mem<s32>(gc<u8>(0x80377828)) = (u32)(id_ >> 32); v231 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037782C)) = P(v231);
  { u64 id_ = name2id("C_CBUP02"); mem<s32>(gc<u8>(0x80377840)) = (u32)(id_ >> 32); v232 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377844)) = P(v232);
  { u64 id_ = name2id("C_CBUP03"); mem<s32>(gc<u8>(0x80377858)) = (u32)(id_ >> 32); v233 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037785C)) = P(v233);
  { u64 id_ = name2id("C_CBUP04"); mem<s32>(gc<u8>(0x80377870)) = (u32)(id_ >> 32); v234 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377874)) = P(v234);
  { u64 id_ = name2id("C_CBUP05"); mem<s32>(gc<u8>(0x80377888)) = (u32)(id_ >> 32); v235 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037788C)) = P(v235);
  { u64 id_ = name2id("C_CBUP06"); mem<s32>(gc<u8>(0x803778A0)) = (u32)(id_ >> 32); v236 = (u32)id_; }
  mem<s32>(gc<u8>(0x803778A4)) = P(v236);
  { u64 id_ = name2id("C_CBUP07"); mem<s32>(gc<u8>(0x803778B8)) = (u32)(id_ >> 32); v237 = (u32)id_; }
  mem<s32>(gc<u8>(0x803778BC)) = P(v237);
  { u64 id_ = name2id("C_CBUP08"); mem<s32>(gc<u8>(0x803778D0)) = (u32)(id_ >> 32); v238 = (u32)id_; }
  mem<s32>(gc<u8>(0x803778D4)) = P(v238);
  { u64 id_ = name2id("C_STFL00"); mem<s32>(gc<u8>(0x803778E8)) = (u32)(id_ >> 32); v239 = (u32)id_; }
  mem<s32>(gc<u8>(0x803778EC)) = P(v239);
  { u64 id_ = name2id("C_STFL01"); mem<s32>(gc<u8>(0x80377900)) = (u32)(id_ >> 32); v240 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377904)) = P(v240);
  { u64 id_ = name2id("C_STFL02"); mem<s32>(gc<u8>(0x80377918)) = (u32)(id_ >> 32); v241 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037791C)) = P(v241);
  { u64 id_ = name2id("C_STFL03"); mem<s32>(gc<u8>(0x80377930)) = (u32)(id_ >> 32); v242 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377934)) = P(v242);
  { u64 id_ = name2id("C_STFL04"); mem<s32>(gc<u8>(0x80377948)) = (u32)(id_ >> 32); v243 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037794C)) = P(v243);
  { u64 id_ = name2id("C_STFL05"); mem<s32>(gc<u8>(0x80377960)) = (u32)(id_ >> 32); v244 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377964)) = P(v244);
  { u64 id_ = name2id("S_PYTG00"); mem<s32>(gc<u8>(0x80377978)) = (u32)(id_ >> 32); v245 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037797C)) = P(v245);
  { u64 id_ = name2id("S_PYTG01"); mem<s32>(gc<u8>(0x80377990)) = (u32)(id_ >> 32); v246 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377994)) = P(v246);
  { u64 id_ = name2id("S_PYTG02"); mem<s32>(gc<u8>(0x803779A8)) = (u32)(id_ >> 32); v247 = (u32)id_; }
  mem<s32>(gc<u8>(0x803779AC)) = P(v247);
  { u64 id_ = name2id("S_GRSM00"); mem<s32>(gc<u8>(0x803779C0)) = (u32)(id_ >> 32); v248 = (u32)id_; }
  mem<s32>(gc<u8>(0x803779C4)) = P(v248);
  { u64 id_ = name2id("B_SHNA00"); mem<s32>(gc<u8>(0x803779D8)) = (u32)(id_ >> 32); v249 = (u32)id_; }
  mem<s32>(gc<u8>(0x803779DC)) = P(v249);
  { u64 id_ = name2id("B_SHNA01"); mem<s32>(gc<u8>(0x803779F0)) = (u32)(id_ >> 32); v250 = (u32)id_; }
  mem<s32>(gc<u8>(0x803779F4)) = P(v250);
  { u64 id_ = name2id("B_SHNA02"); mem<s32>(gc<u8>(0x80377A08)) = (u32)(id_ >> 32); v251 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377A0C)) = P(v251);
  { u64 id_ = name2id("B_SHNA03"); mem<s32>(gc<u8>(0x80377A20)) = (u32)(id_ >> 32); v252 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377A24)) = P(v252);
  { u64 id_ = name2id("B_SHNA04"); mem<s32>(gc<u8>(0x80377A38)) = (u32)(id_ >> 32); v253 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377A3C)) = P(v253);
  { u64 id_ = name2id("B_SHNA05"); mem<s32>(gc<u8>(0x80377A50)) = (u32)(id_ >> 32); v254 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377A54)) = P(v254);
  { u64 id_ = name2id("B_SHNA06"); mem<s32>(gc<u8>(0x80377A68)) = (u32)(id_ >> 32); v255 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377A6C)) = P(v255);
  { u64 id_ = name2id("B_SHNA07"); mem<s32>(gc<u8>(0x80377A80)) = (u32)(id_ >> 32); v256 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377A84)) = P(v256);
  { u64 id_ = name2id("B_SHNA08"); mem<s32>(gc<u8>(0x80377A98)) = (u32)(id_ >> 32); v257 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377A9C)) = P(v257);
  { u64 id_ = name2id("B_SHNA09"); mem<s32>(gc<u8>(0x80377AB0)) = (u32)(id_ >> 32); v258 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377AB4)) = P(v258);
  { u64 id_ = name2id("B_SHNA10"); mem<s32>(gc<u8>(0x80377AC8)) = (u32)(id_ >> 32); v259 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377ACC)) = P(v259);
  { u64 id_ = name2id("B_SHNA11"); mem<s32>(gc<u8>(0x80377AE0)) = (u32)(id_ >> 32); v260 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377AE4)) = P(v260);
  { u64 id_ = name2id("B_SHNA12"); mem<s32>(gc<u8>(0x80377AF8)) = (u32)(id_ >> 32); v261 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377AFC)) = P(v261);
  { u64 id_ = name2id("B_SHNA13"); mem<s32>(gc<u8>(0x80377B10)) = (u32)(id_ >> 32); v262 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377B14)) = P(v262);
  { u64 id_ = name2id("B_SHNB00"); mem<s32>(gc<u8>(0x80377B28)) = (u32)(id_ >> 32); v263 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377B2C)) = P(v263);
  { u64 id_ = name2id("B_SHNB01"); mem<s32>(gc<u8>(0x80377B40)) = (u32)(id_ >> 32); v264 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377B44)) = P(v264);
  { u64 id_ = name2id("B_SHNB02"); mem<s32>(gc<u8>(0x80377B58)) = (u32)(id_ >> 32); v265 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377B5C)) = P(v265);
  { u64 id_ = name2id("B_SHNB03"); mem<s32>(gc<u8>(0x80377B70)) = (u32)(id_ >> 32); v266 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377B74)) = P(v266);
  { u64 id_ = name2id("B_SHNB04"); mem<s32>(gc<u8>(0x80377B88)) = (u32)(id_ >> 32); v267 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377B8C)) = P(v267);
  { u64 id_ = name2id("B_SHNB05"); mem<s32>(gc<u8>(0x80377BA0)) = (u32)(id_ >> 32); v268 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377BA4)) = P(v268);
  { u64 id_ = name2id("B_SHNB06"); mem<s32>(gc<u8>(0x80377BB8)) = (u32)(id_ >> 32); v269 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377BBC)) = P(v269);
  { u64 id_ = name2id("B_SHNB07"); mem<s32>(gc<u8>(0x80377BD0)) = (u32)(id_ >> 32); v270 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377BD4)) = P(v270);
  { u64 id_ = name2id("B_SHNB08"); mem<s32>(gc<u8>(0x80377BE8)) = (u32)(id_ >> 32); v271 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377BEC)) = P(v271);
  { u64 id_ = name2id("B_SHNB09"); mem<s32>(gc<u8>(0x80377C00)) = (u32)(id_ >> 32); v272 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377C04)) = P(v272);
  { u64 id_ = name2id("B_SHNB10"); mem<s32>(gc<u8>(0x80377C18)) = (u32)(id_ >> 32); v273 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377C1C)) = P(v273);
  { u64 id_ = name2id("B_SHNB11"); mem<s32>(gc<u8>(0x80377C30)) = (u32)(id_ >> 32); v274 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377C34)) = P(v274);
  { u64 id_ = name2id("ou"); mem<s32>(gc<u8>(0x80377C48)) = (u32)(id_ >> 32); v275 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377C4C)) = P(v275);
  { u64 id_ = name2id("totu"); mem<s32>(gc<u8>(0x80377C60)) = (u32)(id_ >> 32); v276 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377C64)) = P(v276);
  { u64 id_ = name2id("B_SHMS00"); mem<s32>(gc<u8>(0x80377C78)) = (u32)(id_ >> 32); v277 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377C7C)) = P(v277);
  { u64 id_ = name2id("B_SHMS02"); mem<s32>(gc<u8>(0x80377C90)) = (u32)(id_ >> 32); v278 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377C94)) = P(v278);
  { u64 id_ = name2id("B_SHMS03"); mem<s32>(gc<u8>(0x80377CA8)) = (u32)(id_ >> 32); v279 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377CAC)) = P(v279);
  { u64 id_ = name2id("B_SHMS04"); mem<s32>(gc<u8>(0x80377CC0)) = (u32)(id_ >> 32); v280 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377CC4)) = P(v280);
  { u64 id_ = name2id("B_SHMS05"); mem<s32>(gc<u8>(0x80377CD8)) = (u32)(id_ >> 32); v281 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377CDC)) = P(v281);
  { u64 id_ = name2id("B_SHMS06"); mem<s32>(gc<u8>(0x80377CF0)) = (u32)(id_ >> 32); v282 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377CF4)) = P(v282);
  { u64 id_ = name2id("B_SHMS07"); mem<s32>(gc<u8>(0x80377D08)) = (u32)(id_ >> 32); v283 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377D0C)) = P(v283);
  { u64 id_ = name2id("B_SHMS08"); mem<s32>(gc<u8>(0x80377D20)) = (u32)(id_ >> 32); v284 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377D24)) = P(v284);
  { u64 id_ = name2id("B_SHMS09"); mem<s32>(gc<u8>(0x80377D38)) = (u32)(id_ >> 32); v285 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377D3C)) = P(v285);
  { u64 id_ = name2id("B_SHMS10"); mem<s32>(gc<u8>(0x80377D50)) = (u32)(id_ >> 32); v286 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377D54)) = P(v286);
  { u64 id_ = name2id("B_SHMS11"); mem<s32>(gc<u8>(0x80377D68)) = (u32)(id_ >> 32); v287 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377D6C)) = P(v287);
  { u64 id_ = name2id("B_SHMS12"); mem<s32>(gc<u8>(0x80377D80)) = (u32)(id_ >> 32); v288 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377D84)) = P(v288);
  { u64 id_ = name2id("B_SHMS13"); mem<s32>(gc<u8>(0x80377D98)) = (u32)(id_ >> 32); v289 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377D9C)) = P(v289);
  { u64 id_ = name2id("B_SHHT00"); mem<s32>(gc<u8>(0x80377DB0)) = (u32)(id_ >> 32); v290 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377DB4)) = P(v290);
  { u64 id_ = name2id("B_SHHT01"); mem<s32>(gc<u8>(0x80377DC8)) = (u32)(id_ >> 32); v291 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377DCC)) = P(v291);
  { u64 id_ = name2id("B_SHHT02"); mem<s32>(gc<u8>(0x80377DE0)) = (u32)(id_ >> 32); v292 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377DE4)) = P(v292);
  { u64 id_ = name2id("B_SHHT03"); mem<s32>(gc<u8>(0x80377DF8)) = (u32)(id_ >> 32); v293 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377DFC)) = P(v293);
  { u64 id_ = name2id("B_SHHT04"); mem<s32>(gc<u8>(0x80377E10)) = (u32)(id_ >> 32); v294 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377E14)) = P(v294);
  { u64 id_ = name2id("B_SHHT05"); mem<s32>(gc<u8>(0x80377E28)) = (u32)(id_ >> 32); v295 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377E2C)) = P(v295);
  { u64 id_ = name2id("B_SHHT06"); mem<s32>(gc<u8>(0x80377E40)) = (u32)(id_ >> 32); v296 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377E44)) = P(v296);
  { u64 id_ = name2id("C_TCST00"); mem<s32>(gc<u8>(0x80377E58)) = (u32)(id_ >> 32); v297 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377E5C)) = P(v297);
  { u64 id_ = name2id("C_TCST01"); mem<s32>(gc<u8>(0x80377E70)) = (u32)(id_ >> 32); v298 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377E74)) = P(v298);
  { u64 id_ = name2id("C_TCST02"); mem<s32>(gc<u8>(0x80377E88)) = (u32)(id_ >> 32); v299 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377E8C)) = P(v299);
  { u64 id_ = name2id("C_TCST03"); mem<s32>(gc<u8>(0x80377EA0)) = (u32)(id_ >> 32); v300 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377EA4)) = P(v300);
  { u64 id_ = name2id("C_TCST04"); mem<s32>(gc<u8>(0x80377EB8)) = (u32)(id_ >> 32); v301 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377EBC)) = P(v301);
  { u64 id_ = name2id("E_PARA00"); mem<s32>(gc<u8>(0x80377ED0)) = (u32)(id_ >> 32); v302 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377ED4)) = P(v302);
  { u64 id_ = name2id("B_TUNA00"); mem<s32>(gc<u8>(0x80377EE8)) = (u32)(id_ >> 32); v303 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377EEC)) = P(v303);
  { u64 id_ = name2id("B_TUNA01"); mem<s32>(gc<u8>(0x80377F00)) = (u32)(id_ >> 32); v304 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377F04)) = P(v304);
  { u64 id_ = name2id("B_TUNA02"); mem<s32>(gc<u8>(0x80377F18)) = (u32)(id_ >> 32); v305 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377F1C)) = P(v305);
  { u64 id_ = name2id("B_TUNA03"); mem<s32>(gc<u8>(0x80377F30)) = (u32)(id_ >> 32); v306 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377F34)) = P(v306);
  { u64 id_ = name2id("B_TUNA03"); mem<s32>(gc<u8>(0x80377F48)) = (u32)(id_ >> 32); v307 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377F4C)) = P(v307);
  { u64 id_ = name2id("B_TUNA04"); mem<s32>(gc<u8>(0x80377F60)) = (u32)(id_ >> 32); v308 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377F64)) = P(v308);
  { u64 id_ = name2id("B_TUNA05"); mem<s32>(gc<u8>(0x80377F78)) = (u32)(id_ >> 32); v309 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377F7C)) = P(v309);
  { u64 id_ = name2id("B_TUNA06"); mem<s32>(gc<u8>(0x80377F90)) = (u32)(id_ >> 32); v310 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377F94)) = P(v310);
  { u64 id_ = name2id("B_TUNA07"); mem<s32>(gc<u8>(0x80377FA8)) = (u32)(id_ >> 32); v311 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377FAC)) = P(v311);
  { u64 id_ = name2id("B_TUNA08"); mem<s32>(gc<u8>(0x80377FC0)) = (u32)(id_ >> 32); v312 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377FC4)) = P(v312);
  { u64 id_ = name2id("E_GORI00"); mem<s32>(gc<u8>(0x80377FD8)) = (u32)(id_ >> 32); v313 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377FDC)) = P(v313);
  { u64 id_ = name2id("E_GORI01"); mem<s32>(gc<u8>(0x80377FF0)) = (u32)(id_ >> 32); v314 = (u32)id_; }
  mem<s32>(gc<u8>(0x80377FF4)) = P(v314);
  { u64 id_ = name2id("E_GORI02"); mem<s32>(gc<u8>(0x80378008)) = (u32)(id_ >> 32); v315 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037800C)) = P(v315);
  { u64 id_ = name2id("E_GORI03"); mem<s32>(gc<u8>(0x80378020)) = (u32)(id_ >> 32); v316 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378024)) = P(v316);
  { u64 id_ = name2id("E_GORI04"); mem<s32>(gc<u8>(0x80378038)) = (u32)(id_ >> 32); v317 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037803C)) = P(v317);
  { u64 id_ = name2id("E_GORI05"); mem<s32>(gc<u8>(0x80378050)) = (u32)(id_ >> 32); v318 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378054)) = P(v318);
  { u64 id_ = name2id("E_GORI06"); mem<s32>(gc<u8>(0x80378068)) = (u32)(id_ >> 32); v319 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037806C)) = P(v319);
  { u64 id_ = name2id("E_GORI07"); mem<s32>(gc<u8>(0x80378080)) = (u32)(id_ >> 32); v320 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378084)) = P(v320);
  { u64 id_ = name2id("E_GORI08"); mem<s32>(gc<u8>(0x80378098)) = (u32)(id_ >> 32); v321 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037809C)) = P(v321);
  { u64 id_ = name2id("E_GORI09"); mem<s32>(gc<u8>(0x803780B0)) = (u32)(id_ >> 32); v322 = (u32)id_; }
  mem<s32>(gc<u8>(0x803780B4)) = P(v322);
  { u64 id_ = name2id("E_GORI10"); mem<s32>(gc<u8>(0x803780C8)) = (u32)(id_ >> 32); v323 = (u32)id_; }
  mem<s32>(gc<u8>(0x803780CC)) = P(v323);
  { u64 id_ = name2id("E_GORI11"); mem<s32>(gc<u8>(0x803780E0)) = (u32)(id_ >> 32); v324 = (u32)id_; }
  mem<s32>(gc<u8>(0x803780E4)) = P(v324);
  { u64 id_ = name2id("E_GORI12"); mem<s32>(gc<u8>(0x803780F8)) = (u32)(id_ >> 32); v325 = (u32)id_; }
  mem<s32>(gc<u8>(0x803780FC)) = P(v325);
  { u64 id_ = name2id("E_MTRA00"); mem<s32>(gc<u8>(0x80378110)) = (u32)(id_ >> 32); v326 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378114)) = P(v326);
  { u64 id_ = name2id("E_MTRA01"); mem<s32>(gc<u8>(0x80378128)) = (u32)(id_ >> 32); v327 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037812C)) = P(v327);
  { u64 id_ = name2id("E_MTRA02"); mem<s32>(gc<u8>(0x80378140)) = (u32)(id_ >> 32); v328 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378144)) = P(v328);
  { u64 id_ = name2id("E_MTRA03"); mem<s32>(gc<u8>(0x80378158)) = (u32)(id_ >> 32); v329 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037815C)) = P(v329);
  { u64 id_ = name2id("E_MTRA04"); mem<s32>(gc<u8>(0x80378170)) = (u32)(id_ >> 32); v330 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378174)) = P(v330);
  { u64 id_ = name2id("B_SHRD00"); mem<s32>(gc<u8>(0x80378188)) = (u32)(id_ >> 32); v331 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037818C)) = P(v331);
  { u64 id_ = name2id("B_SHRD01"); mem<s32>(gc<u8>(0x803781A0)) = (u32)(id_ >> 32); v332 = (u32)id_; }
  mem<s32>(gc<u8>(0x803781A4)) = P(v332);
  { u64 id_ = name2id("B_SHRD02"); mem<s32>(gc<u8>(0x803781B8)) = (u32)(id_ >> 32); v333 = (u32)id_; }
  mem<s32>(gc<u8>(0x803781BC)) = P(v333);
  { u64 id_ = name2id("B_SHRD03"); mem<s32>(gc<u8>(0x803781D0)) = (u32)(id_ >> 32); v334 = (u32)id_; }
  mem<s32>(gc<u8>(0x803781D4)) = P(v334);
  { u64 id_ = name2id("B_SHRD04"); mem<s32>(gc<u8>(0x803781E8)) = (u32)(id_ >> 32); v335 = (u32)id_; }
  mem<s32>(gc<u8>(0x803781EC)) = P(v335);
  { u64 id_ = name2id("B_SHRD05"); mem<s32>(gc<u8>(0x80378200)) = (u32)(id_ >> 32); v336 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378204)) = P(v336);
  { u64 id_ = name2id("B_SHRD06"); mem<s32>(gc<u8>(0x80378218)) = (u32)(id_ >> 32); v337 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037821C)) = P(v337);
  { u64 id_ = name2id("B_SHRD07"); mem<s32>(gc<u8>(0x80378230)) = (u32)(id_ >> 32); v338 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378234)) = P(v338);
  { u64 id_ = name2id("B_SHRD09"); mem<s32>(gc<u8>(0x80378248)) = (u32)(id_ >> 32); v339 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037824C)) = P(v339);
  { u64 id_ = name2id("P_SPCH00"); mem<s32>(gc<u8>(0x80378260)) = (u32)(id_ >> 32); v340 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378264)) = P(v340);
  { u64 id_ = name2id("P_SPCH01"); mem<s32>(gc<u8>(0x80378278)) = (u32)(id_ >> 32); v341 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037827C)) = P(v341);
  { u64 id_ = name2id("P_SPCH02"); mem<s32>(gc<u8>(0x80378290)) = (u32)(id_ >> 32); v342 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378294)) = P(v342);
  { u64 id_ = name2id("P_SPCH03"); mem<s32>(gc<u8>(0x803782A8)) = (u32)(id_ >> 32); v343 = (u32)id_; }
  mem<s32>(gc<u8>(0x803782AC)) = P(v343);
  { u64 id_ = name2id("P_SPCH04"); mem<s32>(gc<u8>(0x803782C0)) = (u32)(id_ >> 32); v344 = (u32)id_; }
  mem<s32>(gc<u8>(0x803782C4)) = P(v344);
  { u64 id_ = name2id("P_SPCH05"); mem<s32>(gc<u8>(0x803782D8)) = (u32)(id_ >> 32); v345 = (u32)id_; }
  mem<s32>(gc<u8>(0x803782DC)) = P(v345);
  { u64 id_ = name2id("P_SPCH06"); mem<s32>(gc<u8>(0x803782F0)) = (u32)(id_ >> 32); v346 = (u32)id_; }
  mem<s32>(gc<u8>(0x803782F4)) = P(v346);
  { u64 id_ = name2id("E_TEKI00"); mem<s32>(gc<u8>(0x80378308)) = (u32)(id_ >> 32); v347 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037830C)) = P(v347);
  { u64 id_ = name2id("E_TEKI01"); mem<s32>(gc<u8>(0x80378320)) = (u32)(id_ >> 32); v348 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378324)) = P(v348);
  { u64 id_ = name2id("E_TEPG00"); mem<s32>(gc<u8>(0x80378338)) = (u32)(id_ >> 32); v349 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037833C)) = P(v349);
  { u64 id_ = name2id("E_TEPG01"); mem<s32>(gc<u8>(0x80378350)) = (u32)(id_ >> 32); v350 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378354)) = P(v350);
  { u64 id_ = name2id("E_TEFE00"); mem<s32>(gc<u8>(0x80378368)) = (u32)(id_ >> 32); v351 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037836C)) = P(v351);
  { u64 id_ = name2id("E_TEFE01"); mem<s32>(gc<u8>(0x80378380)) = (u32)(id_ >> 32); v352 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378384)) = P(v352);
  { u64 id_ = name2id("E_PCBE00"); mem<s32>(gc<u8>(0x80378398)) = (u32)(id_ >> 32); v353 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037839C)) = P(v353);
  { u64 id_ = name2id("E_KMCU00"); mem<s32>(gc<u8>(0x803783B0)) = (u32)(id_ >> 32); v354 = (u32)id_; }
  mem<s32>(gc<u8>(0x803783B4)) = P(v354);
  { u64 id_ = name2id("E_KMCU01"); mem<s32>(gc<u8>(0x803783C8)) = (u32)(id_ >> 32); v355 = (u32)id_; }
  mem<s32>(gc<u8>(0x803783CC)) = P(v355);
  { u64 id_ = name2id("B_SFSW00"); mem<s32>(gc<u8>(0x803783E0)) = (u32)(id_ >> 32); v356 = (u32)id_; }
  mem<s32>(gc<u8>(0x803783E4)) = P(v356);
  { u64 id_ = name2id("B_SFSW01"); mem<s32>(gc<u8>(0x803783F8)) = (u32)(id_ >> 32); v357 = (u32)id_; }
  mem<s32>(gc<u8>(0x803783FC)) = P(v357);
  { u64 id_ = name2id("B_SFSW02"); mem<s32>(gc<u8>(0x80378410)) = (u32)(id_ >> 32); v358 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378414)) = P(v358);
  { u64 id_ = name2id("B_DRSA00"); mem<s32>(gc<u8>(0x80378428)) = (u32)(id_ >> 32); v359 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037842C)) = P(v359);
  { u64 id_ = name2id("B_DRSA01"); mem<s32>(gc<u8>(0x80378440)) = (u32)(id_ >> 32); v360 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378444)) = P(v360);
  { u64 id_ = name2id("B_DRSA02"); mem<s32>(gc<u8>(0x80378458)) = (u32)(id_ >> 32); v361 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037845C)) = P(v361);
  { u64 id_ = name2id("B_DRSA03"); mem<s32>(gc<u8>(0x80378470)) = (u32)(id_ >> 32); v362 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378474)) = P(v362);
  { u64 id_ = name2id("B_DRSA04"); mem<s32>(gc<u8>(0x80378488)) = (u32)(id_ >> 32); v363 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037848C)) = P(v363);
  { u64 id_ = name2id("B_DRSA05"); mem<s32>(gc<u8>(0x803784A0)) = (u32)(id_ >> 32); v364 = (u32)id_; }
  mem<s32>(gc<u8>(0x803784A4)) = P(v364);
  { u64 id_ = name2id("B_DRSA06"); mem<s32>(gc<u8>(0x803784B8)) = (u32)(id_ >> 32); v365 = (u32)id_; }
  mem<s32>(gc<u8>(0x803784BC)) = P(v365);
  { u64 id_ = name2id("B_DRSA07"); mem<s32>(gc<u8>(0x803784D0)) = (u32)(id_ >> 32); v366 = (u32)id_; }
  mem<s32>(gc<u8>(0x803784D4)) = P(v366);
  { u64 id_ = name2id("B_DRSA08"); mem<s32>(gc<u8>(0x803784E8)) = (u32)(id_ >> 32); v367 = (u32)id_; }
  mem<s32>(gc<u8>(0x803784EC)) = P(v367);
  { u64 id_ = name2id("B_DRSA09"); mem<s32>(gc<u8>(0x80378500)) = (u32)(id_ >> 32); v368 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378504)) = P(v368);
  { u64 id_ = name2id("B_SFAK00"); mem<s32>(gc<u8>(0x80378518)) = (u32)(id_ >> 32); v369 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037851C)) = P(v369);
  { u64 id_ = name2id("B_SFAK01"); mem<s32>(gc<u8>(0x80378530)) = (u32)(id_ >> 32); v370 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378534)) = P(v370);
  { u64 id_ = name2id("B_SFAK02"); mem<s32>(gc<u8>(0x80378548)) = (u32)(id_ >> 32); v371 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037854C)) = P(v371);
  { u64 id_ = name2id("B_SFAK03"); mem<s32>(gc<u8>(0x80378560)) = (u32)(id_ >> 32); v372 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378564)) = P(v372);
  { u64 id_ = name2id("B_SFAK04"); mem<s32>(gc<u8>(0x80378578)) = (u32)(id_ >> 32); v373 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037857C)) = P(v373);
  { u64 id_ = name2id("B_SFAK05"); mem<s32>(gc<u8>(0x80378590)) = (u32)(id_ >> 32); v374 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378594)) = P(v374);
  { u64 id_ = name2id("B_SFAK06"); mem<s32>(gc<u8>(0x803785A8)) = (u32)(id_ >> 32); v375 = (u32)id_; }
  mem<s32>(gc<u8>(0x803785AC)) = P(v375);
  { u64 id_ = name2id("B_SFAK07"); mem<s32>(gc<u8>(0x803785C0)) = (u32)(id_ >> 32); v376 = (u32)id_; }
  mem<s32>(gc<u8>(0x803785C4)) = P(v376);
  { u64 id_ = name2id("B_SFAK08"); mem<s32>(gc<u8>(0x803785D8)) = (u32)(id_ >> 32); v377 = (u32)id_; }
  mem<s32>(gc<u8>(0x803785DC)) = P(v377);
  { u64 id_ = name2id("B_SFAK09"); mem<s32>(gc<u8>(0x803785F0)) = (u32)(id_ >> 32); v378 = (u32)id_; }
  mem<s32>(gc<u8>(0x803785F4)) = P(v378);
  { u64 id_ = name2id("B_SFAK10"); mem<s32>(gc<u8>(0x80378608)) = (u32)(id_ >> 32); v379 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037860C)) = P(v379);
  { u64 id_ = name2id("B_SFAK11"); mem<s32>(gc<u8>(0x80378620)) = (u32)(id_ >> 32); v380 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378624)) = P(v380);
  { u64 id_ = name2id("B_SFBB00"); mem<s32>(gc<u8>(0x80378638)) = (u32)(id_ >> 32); v381 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037863C)) = P(v381);
  { u64 id_ = name2id("B_SFBB01"); mem<s32>(gc<u8>(0x80378650)) = (u32)(id_ >> 32); v382 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378654)) = P(v382);
  { u64 id_ = name2id("B_SFBB02"); mem<s32>(gc<u8>(0x80378668)) = (u32)(id_ >> 32); v383 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037866C)) = P(v383);
  { u64 id_ = name2id("B_SFBB03"); mem<s32>(gc<u8>(0x80378680)) = (u32)(id_ >> 32); v384 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378684)) = P(v384);
  { u64 id_ = name2id("B_SFBB04"); mem<s32>(gc<u8>(0x80378698)) = (u32)(id_ >> 32); v385 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037869C)) = P(v385);
  { u64 id_ = name2id("B_SFBB05"); mem<s32>(gc<u8>(0x803786B0)) = (u32)(id_ >> 32); v386 = (u32)id_; }
  mem<s32>(gc<u8>(0x803786B4)) = P(v386);
  { u64 id_ = name2id("B_SFBB06"); mem<s32>(gc<u8>(0x803786C8)) = (u32)(id_ >> 32); v387 = (u32)id_; }
  mem<s32>(gc<u8>(0x803786CC)) = P(v387);
  { u64 id_ = name2id("B_SFBB07"); mem<s32>(gc<u8>(0x803786E0)) = (u32)(id_ >> 32); v388 = (u32)id_; }
  mem<s32>(gc<u8>(0x803786E4)) = P(v388);
  { u64 id_ = name2id("B_SFBB08"); mem<s32>(gc<u8>(0x803786F8)) = (u32)(id_ >> 32); v389 = (u32)id_; }
  mem<s32>(gc<u8>(0x803786FC)) = P(v389);
  { u64 id_ = name2id("B_SFBB09"); mem<s32>(gc<u8>(0x80378710)) = (u32)(id_ >> 32); v390 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378714)) = P(v390);
  { u64 id_ = name2id("B_SFBB10"); mem<s32>(gc<u8>(0x80378728)) = (u32)(id_ >> 32); v391 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037872C)) = P(v391);
  { u64 id_ = name2id("B_SFBB11"); mem<s32>(gc<u8>(0x80378740)) = (u32)(id_ >> 32); v392 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378744)) = P(v392);
  { u64 id_ = name2id("B_SFBB12"); mem<s32>(gc<u8>(0x80378758)) = (u32)(id_ >> 32); v393 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037875C)) = P(v393);
  { u64 id_ = name2id("C_TESO00"); mem<s32>(gc<u8>(0x80378770)) = (u32)(id_ >> 32); v394 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378774)) = P(v394);
  { u64 id_ = name2id("C_TESO01"); mem<s32>(gc<u8>(0x80378788)) = (u32)(id_ >> 32); v395 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037878C)) = P(v395);
  { u64 id_ = name2id("P_NRFS00"); mem<s32>(gc<u8>(0x803787A0)) = (u32)(id_ >> 32); v396 = (u32)id_; }
  mem<s32>(gc<u8>(0x803787A4)) = P(v396);
  { u64 id_ = name2id("P_NRFS01"); mem<s32>(gc<u8>(0x803787B8)) = (u32)(id_ >> 32); v397 = (u32)id_; }
  mem<s32>(gc<u8>(0x803787BC)) = P(v397);
  { u64 id_ = name2id("P_NRFS02"); mem<s32>(gc<u8>(0x803787D0)) = (u32)(id_ >> 32); v398 = (u32)id_; }
  mem<s32>(gc<u8>(0x803787D4)) = P(v398);
  { u64 id_ = name2id("P_NRFS03"); mem<s32>(gc<u8>(0x803787E8)) = (u32)(id_ >> 32); v399 = (u32)id_; }
  mem<s32>(gc<u8>(0x803787EC)) = P(v399);
  { u64 id_ = name2id("P_NRFS04"); mem<s32>(gc<u8>(0x80378800)) = (u32)(id_ >> 32); v400 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378804)) = P(v400);
  { u64 id_ = name2id("B_SFSR00"); mem<s32>(gc<u8>(0x80378818)) = (u32)(id_ >> 32); v401 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037881C)) = P(v401);
  { u64 id_ = name2id("B_SFSR01"); mem<s32>(gc<u8>(0x80378830)) = (u32)(id_ >> 32); v402 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378834)) = P(v402);
  { u64 id_ = name2id("B_SFSR02"); mem<s32>(gc<u8>(0x80378848)) = (u32)(id_ >> 32); v403 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037884C)) = P(v403);
  { u64 id_ = name2id("B_SFSR03"); mem<s32>(gc<u8>(0x80378860)) = (u32)(id_ >> 32); v404 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378864)) = P(v404);
  { u64 id_ = name2id("B_SFSR08"); mem<s32>(gc<u8>(0x80378878)) = (u32)(id_ >> 32); v405 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037887C)) = P(v405);
  { u64 id_ = name2id("B_SFSR09"); mem<s32>(gc<u8>(0x80378890)) = (u32)(id_ >> 32); v406 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378894)) = P(v406);
  { u64 id_ = name2id("E_PASA00"); mem<s32>(gc<u8>(0x803788A8)) = (u32)(id_ >> 32); v407 = (u32)id_; }
  mem<s32>(gc<u8>(0x803788AC)) = P(v407);
  { u64 id_ = name2id("E_PASA01"); mem<s32>(gc<u8>(0x803788C0)) = (u32)(id_ >> 32); v408 = (u32)id_; }
  mem<s32>(gc<u8>(0x803788C4)) = P(v408);
  { u64 id_ = name2id("B_HPPJ00"); mem<s32>(gc<u8>(0x803788D8)) = (u32)(id_ >> 32); v409 = (u32)id_; }
  mem<s32>(gc<u8>(0x803788DC)) = P(v409);
  { u64 id_ = name2id("B_HPPJ01"); mem<s32>(gc<u8>(0x803788F0)) = (u32)(id_ >> 32); v410 = (u32)id_; }
  mem<s32>(gc<u8>(0x803788F4)) = P(v410);
  { u64 id_ = name2id("B_HPPJ02"); mem<s32>(gc<u8>(0x80378908)) = (u32)(id_ >> 32); v411 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037890C)) = P(v411);
  { u64 id_ = name2id("B_HPPJ03"); mem<s32>(gc<u8>(0x80378920)) = (u32)(id_ >> 32); v412 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378924)) = P(v412);
  { u64 id_ = name2id("C_EXPS00"); mem<s32>(gc<u8>(0x80378938)) = (u32)(id_ >> 32); v413 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037893C)) = P(v413);
  { u64 id_ = name2id("C_EXPS01"); mem<s32>(gc<u8>(0x80378950)) = (u32)(id_ >> 32); v414 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378954)) = P(v414);
  { u64 id_ = name2id("C_EXPS02"); mem<s32>(gc<u8>(0x80378968)) = (u32)(id_ >> 32); v415 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037896C)) = P(v415);
  { u64 id_ = name2id("C_EXPS03"); mem<s32>(gc<u8>(0x80378980)) = (u32)(id_ >> 32); v416 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378984)) = P(v416);
  { u64 id_ = name2id("E_PLFS01"); mem<s32>(gc<u8>(0x80378998)) = (u32)(id_ >> 32); v417 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037899C)) = P(v417);
  { u64 id_ = name2id("E_PLFS02"); mem<s32>(gc<u8>(0x803789B0)) = (u32)(id_ >> 32); v418 = (u32)id_; }
  mem<s32>(gc<u8>(0x803789B4)) = P(v418);
  { u64 id_ = name2id("E_PLFS03"); mem<s32>(gc<u8>(0x803789C8)) = (u32)(id_ >> 32); v419 = (u32)id_; }
  mem<s32>(gc<u8>(0x803789CC)) = P(v419);
  { u64 id_ = name2id("E_PLFS04"); mem<s32>(gc<u8>(0x803789E0)) = (u32)(id_ >> 32); v420 = (u32)id_; }
  mem<s32>(gc<u8>(0x803789E4)) = P(v420);
  { u64 id_ = name2id("E_PLFS05"); mem<s32>(gc<u8>(0x803789F8)) = (u32)(id_ >> 32); v421 = (u32)id_; }
  mem<s32>(gc<u8>(0x803789FC)) = P(v421);
  { u64 id_ = name2id("E_PLFS06"); mem<s32>(gc<u8>(0x80378A10)) = (u32)(id_ >> 32); v422 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378A14)) = P(v422);
  { u64 id_ = name2id("E_PLFS07"); mem<s32>(gc<u8>(0x80378A28)) = (u32)(id_ >> 32); v423 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378A2C)) = P(v423);
  { u64 id_ = name2id("E_PLFS08"); mem<s32>(gc<u8>(0x80378A40)) = (u32)(id_ >> 32); v424 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378A44)) = P(v424);
  { u64 id_ = name2id("E_PLFS09"); mem<s32>(gc<u8>(0x80378A58)) = (u32)(id_ >> 32); v425 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378A5C)) = P(v425);
  { u64 id_ = name2id("S_NNCH00"); mem<s32>(gc<u8>(0x80378A70)) = (u32)(id_ >> 32); v426 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378A74)) = P(v426);
  { u64 id_ = name2id("S_NNCH01"); mem<s32>(gc<u8>(0x80378A88)) = (u32)(id_ >> 32); v427 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378A8C)) = P(v427);
  { u64 id_ = name2id("S_NNCH02"); mem<s32>(gc<u8>(0x80378AA0)) = (u32)(id_ >> 32); v428 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378AA4)) = P(v428);
  { u64 id_ = name2id("S_NNCH03"); mem<s32>(gc<u8>(0x80378AB8)) = (u32)(id_ >> 32); v429 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378ABC)) = P(v429);
  { u64 id_ = name2id("S_NNCH04"); mem<s32>(gc<u8>(0x80378AD0)) = (u32)(id_ >> 32); v430 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378AD4)) = P(v430);
  { u64 id_ = name2id("S_NNCH05"); mem<s32>(gc<u8>(0x80378AE8)) = (u32)(id_ >> 32); v431 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378AEC)) = P(v431);
  { u64 id_ = name2id("S_NNCH06"); mem<s32>(gc<u8>(0x80378B00)) = (u32)(id_ >> 32); v432 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378B04)) = P(v432);
  { u64 id_ = name2id("S_NNCH07"); mem<s32>(gc<u8>(0x80378B18)) = (u32)(id_ >> 32); v433 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378B1C)) = P(v433);
  { u64 id_ = name2id("S_NNCH08"); mem<s32>(gc<u8>(0x80378B30)) = (u32)(id_ >> 32); v434 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378B34)) = P(v434);
  { u64 id_ = name2id("S_NNCH09"); mem<s32>(gc<u8>(0x80378B48)) = (u32)(id_ >> 32); v435 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378B4C)) = P(v435);
  { u64 id_ = name2id("S_NNCH10"); mem<s32>(gc<u8>(0x80378B60)) = (u32)(id_ >> 32); v436 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378B64)) = P(v436);
  { u64 id_ = name2id("C_STBA00"); mem<s32>(gc<u8>(0x80378B78)) = (u32)(id_ >> 32); v437 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378B7C)) = P(v437);
  { u64 id_ = name2id("C_STBA01"); mem<s32>(gc<u8>(0x80378B90)) = (u32)(id_ >> 32); v438 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378B94)) = P(v438);
  { u64 id_ = name2id("C_BARI00"); mem<s32>(gc<u8>(0x80378BA8)) = (u32)(id_ >> 32); v439 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378BAC)) = P(v439);
  { u64 id_ = name2id("E_BBEG01"); mem<s32>(gc<u8>(0x80378BC0)) = (u32)(id_ >> 32); v440 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378BC4)) = P(v440);
  { u64 id_ = name2id("E_BBEG02"); mem<s32>(gc<u8>(0x80378BD8)) = (u32)(id_ >> 32); v441 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378BDC)) = P(v441);
  { u64 id_ = name2id("E_BBEG03"); mem<s32>(gc<u8>(0x80378BF0)) = (u32)(id_ >> 32); v442 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378BF4)) = P(v442);
  { u64 id_ = name2id("E_BBEG04"); mem<s32>(gc<u8>(0x80378C08)) = (u32)(id_ >> 32); v443 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378C0C)) = P(v443);
  { u64 id_ = name2id("E_BBEG05"); mem<s32>(gc<u8>(0x80378C20)) = (u32)(id_ >> 32); v444 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378C24)) = P(v444);
  { u64 id_ = name2id("E_BBEG06"); mem<s32>(gc<u8>(0x80378C38)) = (u32)(id_ >> 32); v445 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378C3C)) = P(v445);
  { u64 id_ = name2id("E_BBEG07"); mem<s32>(gc<u8>(0x80378C50)) = (u32)(id_ >> 32); v446 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378C54)) = P(v446);
  { u64 id_ = name2id("E_BBEG08"); mem<s32>(gc<u8>(0x80378C68)) = (u32)(id_ >> 32); v447 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378C6C)) = P(v447);
  { u64 id_ = name2id("E_BBEG09"); mem<s32>(gc<u8>(0x80378C80)) = (u32)(id_ >> 32); v448 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378C84)) = P(v448);
  { u64 id_ = name2id("E_BBEG10"); mem<s32>(gc<u8>(0x80378C98)) = (u32)(id_ >> 32); v449 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378C9C)) = P(v449);
  { u64 id_ = name2id("C_BRIN00"); mem<s32>(gc<u8>(0x80378CB0)) = (u32)(id_ >> 32); v450 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378CB4)) = P(v450);
  { u64 id_ = name2id("C_POSN00"); mem<s32>(gc<u8>(0x80378CC8)) = (u32)(id_ >> 32); v451 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378CCC)) = P(v451);
  { u64 id_ = name2id("C_YESS00"); mem<s32>(gc<u8>(0x80378CE0)) = (u32)(id_ >> 32); v452 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378CE4)) = P(v452);
  { u64 id_ = name2id("E_BRSW00"); mem<s32>(gc<u8>(0x80378CF8)) = (u32)(id_ >> 32); v453 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378CFC)) = P(v453);
  { u64 id_ = name2id("E_BRSW01"); mem<s32>(gc<u8>(0x80378D10)) = (u32)(id_ >> 32); v454 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378D14)) = P(v454);
  { u64 id_ = name2id("E_BRSW02"); mem<s32>(gc<u8>(0x80378D28)) = (u32)(id_ >> 32); v455 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378D2C)) = P(v455);
  { u64 id_ = name2id("E_BRSW03"); mem<s32>(gc<u8>(0x80378D40)) = (u32)(id_ >> 32); v456 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378D44)) = P(v456);
  { u64 id_ = name2id("E_BRSW04"); mem<s32>(gc<u8>(0x80378D58)) = (u32)(id_ >> 32); v457 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378D5C)) = P(v457);
  { u64 id_ = name2id("E_BRSW05"); mem<s32>(gc<u8>(0x80378D70)) = (u32)(id_ >> 32); v458 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378D74)) = P(v458);
  { u64 id_ = name2id("E_BRSW06"); mem<s32>(gc<u8>(0x80378D88)) = (u32)(id_ >> 32); v459 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378D8C)) = P(v459);
  { u64 id_ = name2id("E_BRSW07"); mem<s32>(gc<u8>(0x80378DA0)) = (u32)(id_ >> 32); v460 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378DA4)) = P(v460);
  { u64 id_ = name2id("C_CRHM00"); mem<s32>(gc<u8>(0x80378DB8)) = (u32)(id_ >> 32); v461 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378DBC)) = P(v461);
  { u64 id_ = name2id("C_CRHM01"); mem<s32>(gc<u8>(0x80378DD0)) = (u32)(id_ >> 32); v462 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378DD4)) = P(v462);
  { u64 id_ = name2id("C_CRHM02"); mem<s32>(gc<u8>(0x80378DE8)) = (u32)(id_ >> 32); v463 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378DEC)) = P(v463);
  { u64 id_ = name2id("C_CRHM03"); mem<s32>(gc<u8>(0x80378E00)) = (u32)(id_ >> 32); v464 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378E04)) = P(v464);
  { u64 id_ = name2id("C_CRHM04"); mem<s32>(gc<u8>(0x80378E18)) = (u32)(id_ >> 32); v465 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378E1C)) = P(v465);
  { u64 id_ = name2id("C_CRHM05"); mem<s32>(gc<u8>(0x80378E30)) = (u32)(id_ >> 32); v466 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378E34)) = P(v466);
  { u64 id_ = name2id("C_CRHM07"); mem<s32>(gc<u8>(0x80378E48)) = (u32)(id_ >> 32); v467 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378E4C)) = P(v467);
  { u64 id_ = name2id("C_CRHM08"); mem<s32>(gc<u8>(0x80378E60)) = (u32)(id_ >> 32); v468 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378E64)) = P(v468);
  { u64 id_ = name2id("C_CRHM09"); mem<s32>(gc<u8>(0x80378E78)) = (u32)(id_ >> 32); v469 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378E7C)) = P(v469);
  { u64 id_ = name2id("C_CRHM10"); mem<s32>(gc<u8>(0x80378E90)) = (u32)(id_ >> 32); v470 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378E94)) = P(v470);
  { u64 id_ = name2id("B_IPGS00"); mem<s32>(gc<u8>(0x80378EA8)) = (u32)(id_ >> 32); v471 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378EAC)) = P(v471);
  { u64 id_ = name2id("B_SHSD00"); mem<s32>(gc<u8>(0x80378EC0)) = (u32)(id_ >> 32); v472 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378EC4)) = P(v472);
  { u64 id_ = name2id("B_SHSD01"); mem<s32>(gc<u8>(0x80378ED8)) = (u32)(id_ >> 32); v473 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378EDC)) = P(v473);
  { u64 id_ = name2id("B_SHSD02"); mem<s32>(gc<u8>(0x80378EF0)) = (u32)(id_ >> 32); v474 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378EF4)) = P(v474);
  { u64 id_ = name2id("E_TEIP00"); mem<s32>(gc<u8>(0x80378F08)) = (u32)(id_ >> 32); v475 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378F0C)) = P(v475);
  { u64 id_ = name2id("E_TEIP01"); mem<s32>(gc<u8>(0x80378F20)) = (u32)(id_ >> 32); v476 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378F24)) = P(v476);
  { u64 id_ = name2id("E_TEBK00"); mem<s32>(gc<u8>(0x80378F38)) = (u32)(id_ >> 32); v477 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378F3C)) = P(v477);
  { u64 id_ = name2id("E_TEBK01"); mem<s32>(gc<u8>(0x80378F50)) = (u32)(id_ >> 32); v478 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378F54)) = P(v478);
  { u64 id_ = name2id("B_SWGS00"); mem<s32>(gc<u8>(0x80378F68)) = (u32)(id_ >> 32); v479 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378F6C)) = P(v479);
  { u64 id_ = name2id("B_SWGS01"); mem<s32>(gc<u8>(0x80378F80)) = (u32)(id_ >> 32); v480 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378F84)) = P(v480);
  { u64 id_ = name2id("B_SWGS02"); mem<s32>(gc<u8>(0x80378F98)) = (u32)(id_ >> 32); v481 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378F9C)) = P(v481);
  { u64 id_ = name2id("B_SWGS03"); mem<s32>(gc<u8>(0x80378FB0)) = (u32)(id_ >> 32); v482 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378FB4)) = P(v482);
  { u64 id_ = name2id("B_SWGS03"); mem<s32>(gc<u8>(0x80378FC8)) = (u32)(id_ >> 32); v483 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378FCC)) = P(v483);
  { u64 id_ = name2id("B_SWGS04"); mem<s32>(gc<u8>(0x80378FE0)) = (u32)(id_ >> 32); v484 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378FE4)) = P(v484);
  { u64 id_ = name2id("B_SWGS05"); mem<s32>(gc<u8>(0x80378FF8)) = (u32)(id_ >> 32); v485 = (u32)id_; }
  mem<s32>(gc<u8>(0x80378FFC)) = P(v485);
  { u64 id_ = name2id("B_SWGS06"); mem<s32>(gc<u8>(0x80379010)) = (u32)(id_ >> 32); v486 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379014)) = P(v486);
  { u64 id_ = name2id("B_SWGS07"); mem<s32>(gc<u8>(0x80379028)) = (u32)(id_ >> 32); v487 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037902C)) = P(v487);
  { u64 id_ = name2id("B_SWGS08"); mem<s32>(gc<u8>(0x80379040)) = (u32)(id_ >> 32); v488 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379044)) = P(v488);
  { u64 id_ = name2id("B_SWGS09"); mem<s32>(gc<u8>(0x80379058)) = (u32)(id_ >> 32); v489 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037905C)) = P(v489);
  { u64 id_ = name2id("B_SWGS10"); mem<s32>(gc<u8>(0x80379070)) = (u32)(id_ >> 32); v490 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379074)) = P(v490);
  { u64 id_ = name2id("B_SWSH00"); mem<s32>(gc<u8>(0x80379088)) = (u32)(id_ >> 32); v491 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037908C)) = P(v491);
  { u64 id_ = name2id("B_SWSH01"); mem<s32>(gc<u8>(0x803790A0)) = (u32)(id_ >> 32); v492 = (u32)id_; }
  mem<s32>(gc<u8>(0x803790A4)) = P(v492);
  { u64 id_ = name2id("B_SWSH02"); mem<s32>(gc<u8>(0x803790B8)) = (u32)(id_ >> 32); v493 = (u32)id_; }
  mem<s32>(gc<u8>(0x803790BC)) = P(v493);
  { u64 id_ = name2id("B_SWSH03"); mem<s32>(gc<u8>(0x803790D0)) = (u32)(id_ >> 32); v494 = (u32)id_; }
  mem<s32>(gc<u8>(0x803790D4)) = P(v494);
  { u64 id_ = name2id("B_SWSH04"); mem<s32>(gc<u8>(0x803790E8)) = (u32)(id_ >> 32); v495 = (u32)id_; }
  mem<s32>(gc<u8>(0x803790EC)) = P(v495);
  { u64 id_ = name2id("B_SWSH05"); mem<s32>(gc<u8>(0x80379100)) = (u32)(id_ >> 32); v496 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379104)) = P(v496);
  { u64 id_ = name2id("B_SWSH06"); mem<s32>(gc<u8>(0x80379118)) = (u32)(id_ >> 32); v497 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037911C)) = P(v497);
  { u64 id_ = name2id("B_SWSH07"); mem<s32>(gc<u8>(0x80379130)) = (u32)(id_ >> 32); v498 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379134)) = P(v498);
  { u64 id_ = name2id("B_SWSH08"); mem<s32>(gc<u8>(0x80379148)) = (u32)(id_ >> 32); v499 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037914C)) = P(v499);
  { u64 id_ = name2id("B_SWSH09"); mem<s32>(gc<u8>(0x80379160)) = (u32)(id_ >> 32); v500 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379164)) = P(v500);
  { u64 id_ = name2id("B_SWSH10"); mem<s32>(gc<u8>(0x80379178)) = (u32)(id_ >> 32); v501 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037917C)) = P(v501);
  { u64 id_ = name2id("B_SWSH11"); mem<s32>(gc<u8>(0x80379190)) = (u32)(id_ >> 32); v502 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379194)) = P(v502);
  { u64 id_ = name2id("B_SWSH12"); mem<s32>(gc<u8>(0x803791A8)) = (u32)(id_ >> 32); v503 = (u32)id_; }
  mem<s32>(gc<u8>(0x803791AC)) = P(v503);
  { u64 id_ = name2id("B_SWSH13"); mem<s32>(gc<u8>(0x803791C0)) = (u32)(id_ >> 32); v504 = (u32)id_; }
  mem<s32>(gc<u8>(0x803791C4)) = P(v504);
  { u64 id_ = name2id("B_SHTM00"); mem<s32>(gc<u8>(0x803791D8)) = (u32)(id_ >> 32); v505 = (u32)id_; }
  mem<s32>(gc<u8>(0x803791DC)) = P(v505);
  { u64 id_ = name2id("B_SHTM01"); mem<s32>(gc<u8>(0x803791F0)) = (u32)(id_ >> 32); v506 = (u32)id_; }
  mem<s32>(gc<u8>(0x803791F4)) = P(v506);
  { u64 id_ = name2id("B_SHTM02"); mem<s32>(gc<u8>(0x80379208)) = (u32)(id_ >> 32); v507 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037920C)) = P(v507);
  { u64 id_ = name2id("B_SWZZ00"); mem<s32>(gc<u8>(0x80379220)) = (u32)(id_ >> 32); v508 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379224)) = P(v508);
  { u64 id_ = name2id("E_JETB00"); mem<s32>(gc<u8>(0x80379238)) = (u32)(id_ >> 32); v509 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037923C)) = P(v509);
  { u64 id_ = name2id("E_JETB01"); mem<s32>(gc<u8>(0x80379250)) = (u32)(id_ >> 32); v510 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379254)) = P(v510);
  { u64 id_ = name2id("E_JETB02"); mem<s32>(gc<u8>(0x80379268)) = (u32)(id_ >> 32); v511 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037926C)) = P(v511);
  { u64 id_ = name2id("P_XAJE00"); mem<s32>(gc<u8>(0x80379280)) = (u32)(id_ >> 32); v512 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379284)) = P(v512);
  { u64 id_ = name2id("P_XAJE01"); mem<s32>(gc<u8>(0x80379298)) = (u32)(id_ >> 32); v513 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037929C)) = P(v513);
  { u64 id_ = name2id("B_BOSM00"); mem<s32>(gc<u8>(0x803792B0)) = (u32)(id_ >> 32); v514 = (u32)id_; }
  mem<s32>(gc<u8>(0x803792B4)) = P(v514);
  { u64 id_ = name2id("B_BOSM01"); mem<s32>(gc<u8>(0x803792C8)) = (u32)(id_ >> 32); v515 = (u32)id_; }
  mem<s32>(gc<u8>(0x803792CC)) = P(v515);
  { u64 id_ = name2id("B_BOSM02"); mem<s32>(gc<u8>(0x803792E0)) = (u32)(id_ >> 32); v516 = (u32)id_; }
  mem<s32>(gc<u8>(0x803792E4)) = P(v516);
  { u64 id_ = name2id("B_BOSM03"); mem<s32>(gc<u8>(0x803792F8)) = (u32)(id_ >> 32); v517 = (u32)id_; }
  mem<s32>(gc<u8>(0x803792FC)) = P(v517);
  { u64 id_ = name2id("B_BOSM04"); mem<s32>(gc<u8>(0x80379310)) = (u32)(id_ >> 32); v518 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379314)) = P(v518);
  { u64 id_ = name2id("B_BOSM05"); mem<s32>(gc<u8>(0x80379328)) = (u32)(id_ >> 32); v519 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037932C)) = P(v519);
  { u64 id_ = name2id("C_ANNT00"); mem<s32>(gc<u8>(0x80379340)) = (u32)(id_ >> 32); v520 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379344)) = P(v520);
  { u64 id_ = name2id("C_ANNT01"); mem<s32>(gc<u8>(0x80379358)) = (u32)(id_ >> 32); v521 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037935C)) = P(v521);
  { u64 id_ = name2id("C_TMEF00"); mem<s32>(gc<u8>(0x80379370)) = (u32)(id_ >> 32); v522 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379374)) = P(v522);
  { u64 id_ = name2id("C_TMEF01"); mem<s32>(gc<u8>(0x80379388)) = (u32)(id_ >> 32); v523 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037938C)) = P(v523);
  { u64 id_ = name2id("C_TMEF02"); mem<s32>(gc<u8>(0x803793A0)) = (u32)(id_ >> 32); v524 = (u32)id_; }
  mem<s32>(gc<u8>(0x803793A4)) = P(v524);
  { u64 id_ = name2id("C_TMEF03"); mem<s32>(gc<u8>(0x803793B8)) = (u32)(id_ >> 32); v525 = (u32)id_; }
  mem<s32>(gc<u8>(0x803793BC)) = P(v525);
  { u64 id_ = name2id("C_TMEF04"); mem<s32>(gc<u8>(0x803793D0)) = (u32)(id_ >> 32); v526 = (u32)id_; }
  mem<s32>(gc<u8>(0x803793D4)) = P(v526);
  { u64 id_ = name2id("C_TMEF05"); mem<s32>(gc<u8>(0x803793E8)) = (u32)(id_ >> 32); v527 = (u32)id_; }
  mem<s32>(gc<u8>(0x803793EC)) = P(v527);
  { u64 id_ = name2id("C_TMEF06"); mem<s32>(gc<u8>(0x80379400)) = (u32)(id_ >> 32); v528 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379404)) = P(v528);
  { u64 id_ = name2id("C_TMEF07"); mem<s32>(gc<u8>(0x80379418)) = (u32)(id_ >> 32); v529 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037941C)) = P(v529);
  { u64 id_ = name2id("C_TMEF08"); mem<s32>(gc<u8>(0x80379430)) = (u32)(id_ >> 32); v530 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379434)) = P(v530);
  { u64 id_ = name2id("C_TMEF10"); mem<s32>(gc<u8>(0x80379448)) = (u32)(id_ >> 32); v531 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037944C)) = P(v531);
  { u64 id_ = name2id("C_TMEF11"); mem<s32>(gc<u8>(0x80379460)) = (u32)(id_ >> 32); v532 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379464)) = P(v532);
  { u64 id_ = name2id("C_TMEF12"); mem<s32>(gc<u8>(0x80379478)) = (u32)(id_ >> 32); v533 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037947C)) = P(v533);
  { u64 id_ = name2id("C_TMEF13"); mem<s32>(gc<u8>(0x80379490)) = (u32)(id_ >> 32); v534 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379494)) = P(v534);
  { u64 id_ = name2id("C_TMEF14"); mem<s32>(gc<u8>(0x803794A8)) = (u32)(id_ >> 32); v535 = (u32)id_; }
  mem<s32>(gc<u8>(0x803794AC)) = P(v535);
  { u64 id_ = name2id("P_ZWEP00"); mem<s32>(gc<u8>(0x803794C0)) = (u32)(id_ >> 32); v536 = (u32)id_; }
  mem<s32>(gc<u8>(0x803794C4)) = P(v536);
  { u64 id_ = name2id("P_ZWEP01"); mem<s32>(gc<u8>(0x803794D8)) = (u32)(id_ >> 32); v537 = (u32)id_; }
  mem<s32>(gc<u8>(0x803794DC)) = P(v537);
  { u64 id_ = name2id("P_ZWEP02"); mem<s32>(gc<u8>(0x803794F0)) = (u32)(id_ >> 32); v538 = (u32)id_; }
  mem<s32>(gc<u8>(0x803794F4)) = P(v538);
  { u64 id_ = name2id("P_ZWEP03"); mem<s32>(gc<u8>(0x80379508)) = (u32)(id_ >> 32); v539 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037950C)) = P(v539);
  { u64 id_ = name2id("P_ZWEP04"); mem<s32>(gc<u8>(0x80379520)) = (u32)(id_ >> 32); v540 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379524)) = P(v540);
  { u64 id_ = name2id("P_ZWEP05"); mem<s32>(gc<u8>(0x80379538)) = (u32)(id_ >> 32); v541 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037953C)) = P(v541);
  { u64 id_ = name2id("P_ZWEP06"); mem<s32>(gc<u8>(0x80379550)) = (u32)(id_ >> 32); v542 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379554)) = P(v542);
  { u64 id_ = name2id("P_ZWEP07"); mem<s32>(gc<u8>(0x80379568)) = (u32)(id_ >> 32); v543 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037956C)) = P(v543);
  { u64 id_ = name2id("P_ZWEP08"); mem<s32>(gc<u8>(0x80379580)) = (u32)(id_ >> 32); v544 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379584)) = P(v544);
  { u64 id_ = name2id("C_WATE00"); mem<s32>(gc<u8>(0x80379598)) = (u32)(id_ >> 32); v545 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037959C)) = P(v545);
  { u64 id_ = name2id("C_WATE01"); mem<s32>(gc<u8>(0x803795B0)) = (u32)(id_ >> 32); v546 = (u32)id_; }
  mem<s32>(gc<u8>(0x803795B4)) = P(v546);
  { u64 id_ = name2id("C_WATE02"); mem<s32>(gc<u8>(0x803795C8)) = (u32)(id_ >> 32); v547 = (u32)id_; }
  mem<s32>(gc<u8>(0x803795CC)) = P(v547);
  { u64 id_ = name2id("C_WATE03"); mem<s32>(gc<u8>(0x803795E0)) = (u32)(id_ >> 32); v548 = (u32)id_; }
  mem<s32>(gc<u8>(0x803795E4)) = P(v548);
  { u64 id_ = name2id("C_WATE04"); mem<s32>(gc<u8>(0x803795F8)) = (u32)(id_ >> 32); v549 = (u32)id_; }
  mem<s32>(gc<u8>(0x803795FC)) = P(v549);
  { u64 id_ = name2id("C_WATE05"); mem<s32>(gc<u8>(0x80379610)) = (u32)(id_ >> 32); v550 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379614)) = P(v550);
  { u64 id_ = name2id("C_WATE06"); mem<s32>(gc<u8>(0x80379628)) = (u32)(id_ >> 32); v551 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037962C)) = P(v551);
  { u64 id_ = name2id("C_WATE07"); mem<s32>(gc<u8>(0x80379640)) = (u32)(id_ >> 32); v552 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379644)) = P(v552);
  { u64 id_ = name2id("C_WATE08"); mem<s32>(gc<u8>(0x80379658)) = (u32)(id_ >> 32); v553 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037965C)) = P(v553);
  { u64 id_ = name2id("C_WATE09"); mem<s32>(gc<u8>(0x80379670)) = (u32)(id_ >> 32); v554 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379674)) = P(v554);
  { u64 id_ = name2id("C_WATE10"); mem<s32>(gc<u8>(0x80379688)) = (u32)(id_ >> 32); v555 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037968C)) = P(v555);
  { u64 id_ = name2id("C_WATE11"); mem<s32>(gc<u8>(0x803796A0)) = (u32)(id_ >> 32); v556 = (u32)id_; }
  mem<s32>(gc<u8>(0x803796A4)) = P(v556);
  { u64 id_ = name2id("C_SPRK00"); mem<s32>(gc<u8>(0x803796B8)) = (u32)(id_ >> 32); v557 = (u32)id_; }
  mem<s32>(gc<u8>(0x803796BC)) = P(v557);
  { u64 id_ = name2id("C_SPRK01"); mem<s32>(gc<u8>(0x803796D0)) = (u32)(id_ >> 32); v558 = (u32)id_; }
  mem<s32>(gc<u8>(0x803796D4)) = P(v558);
  { u64 id_ = name2id("C_SPRK02"); mem<s32>(gc<u8>(0x803796E8)) = (u32)(id_ >> 32); v559 = (u32)id_; }
  mem<s32>(gc<u8>(0x803796EC)) = P(v559);
  { u64 id_ = name2id("C_SPRK03"); mem<s32>(gc<u8>(0x80379700)) = (u32)(id_ >> 32); v560 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379704)) = P(v560);
  { u64 id_ = name2id("C_SPRK04"); mem<s32>(gc<u8>(0x80379718)) = (u32)(id_ >> 32); v561 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037971C)) = P(v561);
  { u64 id_ = name2id("C_SPRK05"); mem<s32>(gc<u8>(0x80379730)) = (u32)(id_ >> 32); v562 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379734)) = P(v562);
  { u64 id_ = name2id("C_SPRK06"); mem<s32>(gc<u8>(0x80379748)) = (u32)(id_ >> 32); v563 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037974C)) = P(v563);
  { u64 id_ = name2id("C_SPRK07"); mem<s32>(gc<u8>(0x80379760)) = (u32)(id_ >> 32); v564 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379764)) = P(v564);
  { u64 id_ = name2id("C_SPRK08"); mem<s32>(gc<u8>(0x80379778)) = (u32)(id_ >> 32); v565 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037977C)) = P(v565);
  { u64 id_ = name2id("C_SPRK09"); mem<s32>(gc<u8>(0x80379790)) = (u32)(id_ >> 32); v566 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379794)) = P(v566);
  { u64 id_ = name2id("C_FIRE00"); mem<s32>(gc<u8>(0x803797A8)) = (u32)(id_ >> 32); v567 = (u32)id_; }
  mem<s32>(gc<u8>(0x803797AC)) = P(v567);
  { u64 id_ = name2id("C_FIRE01"); mem<s32>(gc<u8>(0x803797C0)) = (u32)(id_ >> 32); v568 = (u32)id_; }
  mem<s32>(gc<u8>(0x803797C4)) = P(v568);
  { u64 id_ = name2id("C_FIRE02"); mem<s32>(gc<u8>(0x803797D8)) = (u32)(id_ >> 32); v569 = (u32)id_; }
  mem<s32>(gc<u8>(0x803797DC)) = P(v569);
  { u64 id_ = name2id("C_FIRE03"); mem<s32>(gc<u8>(0x803797F0)) = (u32)(id_ >> 32); v570 = (u32)id_; }
  mem<s32>(gc<u8>(0x803797F4)) = P(v570);
  { u64 id_ = name2id("C_FIRE04"); mem<s32>(gc<u8>(0x80379808)) = (u32)(id_ >> 32); v571 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037980C)) = P(v571);
  { u64 id_ = name2id("C_FIRE05"); mem<s32>(gc<u8>(0x80379820)) = (u32)(id_ >> 32); v572 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379824)) = P(v572);
  { u64 id_ = name2id("C_FIRE06"); mem<s32>(gc<u8>(0x80379838)) = (u32)(id_ >> 32); v573 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037983C)) = P(v573);
  { u64 id_ = name2id("C_FIRE07"); mem<s32>(gc<u8>(0x80379850)) = (u32)(id_ >> 32); v574 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379854)) = P(v574);
  { u64 id_ = name2id("C_FIRE08"); mem<s32>(gc<u8>(0x80379868)) = (u32)(id_ >> 32); v575 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037986C)) = P(v575);
  { u64 id_ = name2id("C_FIRE09"); mem<s32>(gc<u8>(0x80379880)) = (u32)(id_ >> 32); v576 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379884)) = P(v576);
  { u64 id_ = name2id("C_FIRE10"); mem<s32>(gc<u8>(0x80379898)) = (u32)(id_ >> 32); v577 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037989C)) = P(v577);
  { u64 id_ = name2id("C_FIRE11"); mem<s32>(gc<u8>(0x803798B0)) = (u32)(id_ >> 32); v578 = (u32)id_; }
  mem<s32>(gc<u8>(0x803798B4)) = P(v578);
  { u64 id_ = name2id("C_FIRE12"); mem<s32>(gc<u8>(0x803798C8)) = (u32)(id_ >> 32); v579 = (u32)id_; }
  mem<s32>(gc<u8>(0x803798CC)) = P(v579);
  { u64 id_ = name2id("C_FIRE13"); mem<s32>(gc<u8>(0x803798E0)) = (u32)(id_ >> 32); v580 = (u32)id_; }
  mem<s32>(gc<u8>(0x803798E4)) = P(v580);
  { u64 id_ = name2id("C_FIRE14"); mem<s32>(gc<u8>(0x803798F8)) = (u32)(id_ >> 32); v581 = (u32)id_; }
  mem<s32>(gc<u8>(0x803798FC)) = P(v581);
  { u64 id_ = name2id("P_ZRSB00"); mem<s32>(gc<u8>(0x80379910)) = (u32)(id_ >> 32); v582 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379914)) = P(v582);
  { u64 id_ = name2id("P_ZRSB01"); mem<s32>(gc<u8>(0x80379928)) = (u32)(id_ >> 32); v583 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037992C)) = P(v583);
  { u64 id_ = name2id("C_ATBM00"); mem<s32>(gc<u8>(0x80379940)) = (u32)(id_ >> 32); v584 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379944)) = P(v584);
  { u64 id_ = name2id("C_ATBM01"); mem<s32>(gc<u8>(0x80379958)) = (u32)(id_ >> 32); v585 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037995C)) = P(v585);
  { u64 id_ = name2id("C_ATBM02"); mem<s32>(gc<u8>(0x80379970)) = (u32)(id_ >> 32); v586 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379974)) = P(v586);
  { u64 id_ = name2id("B_ELFI00"); mem<s32>(gc<u8>(0x80379988)) = (u32)(id_ >> 32); v587 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037998C)) = P(v587);
  { u64 id_ = name2id("B_ELFI00"); mem<s32>(gc<u8>(0x803799A0)) = (u32)(id_ >> 32); v588 = (u32)id_; }
  mem<s32>(gc<u8>(0x803799A4)) = P(v588);
  { u64 id_ = name2id("B_ELWA00"); mem<s32>(gc<u8>(0x803799B8)) = (u32)(id_ >> 32); v589 = (u32)id_; }
  mem<s32>(gc<u8>(0x803799BC)) = P(v589);
  { u64 id_ = name2id("B_ELSP00"); mem<s32>(gc<u8>(0x803799D0)) = (u32)(id_ >> 32); v590 = (u32)id_; }
  mem<s32>(gc<u8>(0x803799D4)) = P(v590);
  { u64 id_ = name2id("P_ZCHB00"); mem<s32>(gc<u8>(0x803799E8)) = (u32)(id_ >> 32); v591 = (u32)id_; }
  mem<s32>(gc<u8>(0x803799EC)) = P(v591);
  { u64 id_ = name2id("P_ZCHB01"); mem<s32>(gc<u8>(0x80379A00)) = (u32)(id_ >> 32); v592 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379A04)) = P(v592);
  { u64 id_ = name2id("P_ZCHB02"); mem<s32>(gc<u8>(0x80379A18)) = (u32)(id_ >> 32); v593 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379A1C)) = P(v593);
  { u64 id_ = name2id("P_ZCHB03"); mem<s32>(gc<u8>(0x80379A30)) = (u32)(id_ >> 32); v594 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379A34)) = P(v594);
  { u64 id_ = name2id("P_ZCHB04"); mem<s32>(gc<u8>(0x80379A48)) = (u32)(id_ >> 32); v595 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379A4C)) = P(v595);
  { u64 id_ = name2id("P_ZCHB04"); mem<s32>(gc<u8>(0x80379A60)) = (u32)(id_ >> 32); v596 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379A64)) = P(v596);
  { u64 id_ = name2id("P_ZCHB04"); mem<s32>(gc<u8>(0x80379A78)) = (u32)(id_ >> 32); v597 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379A7C)) = P(v597);
  { u64 id_ = name2id("P_ZCHB05"); mem<s32>(gc<u8>(0x80379A90)) = (u32)(id_ >> 32); v598 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379A94)) = P(v598);
  { u64 id_ = name2id("P_ZCHB06"); mem<s32>(gc<u8>(0x80379AA8)) = (u32)(id_ >> 32); v599 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379AAC)) = P(v599);
  { u64 id_ = name2id("C_FORT00"); mem<s32>(gc<u8>(0x80379AC0)) = (u32)(id_ >> 32); v600 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379AC4)) = P(v600);
  { u64 id_ = name2id("C_FORT01"); mem<s32>(gc<u8>(0x80379AD8)) = (u32)(id_ >> 32); v601 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379ADC)) = P(v601);
  { u64 id_ = name2id("C_FORT02"); mem<s32>(gc<u8>(0x80379AF0)) = (u32)(id_ >> 32); v602 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379AF4)) = P(v602);
  { u64 id_ = name2id("C_FORT03"); mem<s32>(gc<u8>(0x80379B08)) = (u32)(id_ >> 32); v603 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379B0C)) = P(v603);
  { u64 id_ = name2id("C_FORT04"); mem<s32>(gc<u8>(0x80379B20)) = (u32)(id_ >> 32); v604 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379B24)) = P(v604);
  { u64 id_ = name2id("C_FORT05"); mem<s32>(gc<u8>(0x80379B38)) = (u32)(id_ >> 32); v605 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379B3C)) = P(v605);
  { u64 id_ = name2id("C_FORT06"); mem<s32>(gc<u8>(0x80379B50)) = (u32)(id_ >> 32); v606 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379B54)) = P(v606);
  { u64 id_ = name2id("C_FORT07"); mem<s32>(gc<u8>(0x80379B68)) = (u32)(id_ >> 32); v607 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379B6C)) = P(v607);
  { u64 id_ = name2id("E_CYBP00"); mem<s32>(gc<u8>(0x80379B80)) = (u32)(id_ >> 32); v608 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379B84)) = P(v608);
  { u64 id_ = name2id("E_CYBP01"); mem<s32>(gc<u8>(0x80379B98)) = (u32)(id_ >> 32); v609 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379B9C)) = P(v609);
  { u64 id_ = name2id("E_CYBP02"); mem<s32>(gc<u8>(0x80379BB0)) = (u32)(id_ >> 32); v610 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379BB4)) = P(v610);
  { u64 id_ = name2id("E_CYBP03"); mem<s32>(gc<u8>(0x80379BC8)) = (u32)(id_ >> 32); v611 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379BCC)) = P(v611);
  { u64 id_ = name2id("E_CYBP04"); mem<s32>(gc<u8>(0x80379BE0)) = (u32)(id_ >> 32); v612 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379BE4)) = P(v612);
  { u64 id_ = name2id("E_CYBP05"); mem<s32>(gc<u8>(0x80379BF8)) = (u32)(id_ >> 32); v613 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379BFC)) = P(v613);
  { u64 id_ = name2id("E_CYBP06"); mem<s32>(gc<u8>(0x80379C10)) = (u32)(id_ >> 32); v614 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379C14)) = P(v614);
  { u64 id_ = name2id("E_CYBP07"); mem<s32>(gc<u8>(0x80379C28)) = (u32)(id_ >> 32); v615 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379C2C)) = P(v615);
  { u64 id_ = name2id("E_CYBP08"); mem<s32>(gc<u8>(0x80379C40)) = (u32)(id_ >> 32); v616 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379C44)) = P(v616);
  { u64 id_ = name2id("E_CYBP09"); mem<s32>(gc<u8>(0x80379C58)) = (u32)(id_ >> 32); v617 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379C5C)) = P(v617);
  { u64 id_ = name2id("E_CYBP10"); mem<s32>(gc<u8>(0x80379C70)) = (u32)(id_ >> 32); v618 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379C74)) = P(v618);
  { u64 id_ = name2id("E_CYBP11"); mem<s32>(gc<u8>(0x80379C88)) = (u32)(id_ >> 32); v619 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379C8C)) = P(v619);
  { u64 id_ = name2id("E_CYBP12"); mem<s32>(gc<u8>(0x80379CA0)) = (u32)(id_ >> 32); v620 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379CA4)) = P(v620);
  { u64 id_ = name2id("E_CYBP13"); mem<s32>(gc<u8>(0x80379CB8)) = (u32)(id_ >> 32); v621 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379CBC)) = P(v621);
  { u64 id_ = name2id("E_CYBP14"); mem<s32>(gc<u8>(0x80379CD0)) = (u32)(id_ >> 32); v622 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379CD4)) = P(v622);
  { u64 id_ = name2id("E_CYBP15"); mem<s32>(gc<u8>(0x80379CE8)) = (u32)(id_ >> 32); v623 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379CEC)) = P(v623);
  { u64 id_ = name2id("E_CYBP16"); mem<s32>(gc<u8>(0x80379D00)) = (u32)(id_ >> 32); v624 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379D04)) = P(v624);
  { u64 id_ = name2id("B_IPLT00"); mem<s32>(gc<u8>(0x80379D18)) = (u32)(id_ >> 32); v625 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379D1C)) = P(v625);
  { u64 id_ = name2id("B_IPLT01"); mem<s32>(gc<u8>(0x80379D30)) = (u32)(id_ >> 32); v626 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379D34)) = P(v626);
  { u64 id_ = name2id("B_IPLT02"); mem<s32>(gc<u8>(0x80379D48)) = (u32)(id_ >> 32); v627 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379D4C)) = P(v627);
  { u64 id_ = name2id("B_IPLT03"); mem<s32>(gc<u8>(0x80379D60)) = (u32)(id_ >> 32); v628 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379D64)) = P(v628);
  { u64 id_ = name2id("B_IPLT04"); mem<s32>(gc<u8>(0x80379D78)) = (u32)(id_ >> 32); v629 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379D7C)) = P(v629);
  { u64 id_ = name2id("B_IPLT05"); mem<s32>(gc<u8>(0x80379D90)) = (u32)(id_ >> 32); v630 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379D94)) = P(v630);
  { u64 id_ = name2id("B_ENRO00"); mem<s32>(gc<u8>(0x80379DA8)) = (u32)(id_ >> 32); v631 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379DAC)) = P(v631);
  { u64 id_ = name2id("B_ENRO01"); mem<s32>(gc<u8>(0x80379DC0)) = (u32)(id_ >> 32); v632 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379DC4)) = P(v632);
  { u64 id_ = name2id("B_ENRO02"); mem<s32>(gc<u8>(0x80379DD8)) = (u32)(id_ >> 32); v633 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379DDC)) = P(v633);
  { u64 id_ = name2id("E_BEEA00"); mem<s32>(gc<u8>(0x80379DF0)) = (u32)(id_ >> 32); v634 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379DF4)) = P(v634);
  { u64 id_ = name2id("E_BEEA01"); mem<s32>(gc<u8>(0x80379E08)) = (u32)(id_ >> 32); v635 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379E0C)) = P(v635);
  { u64 id_ = name2id("S_S2CD00"); mem<s32>(gc<u8>(0x80379E20)) = (u32)(id_ >> 32); v636 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379E24)) = P(v636);
  { u64 id_ = name2id("S_S2CD01"); mem<s32>(gc<u8>(0x80379E38)) = (u32)(id_ >> 32); v637 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379E3C)) = P(v637);
  { u64 id_ = name2id("S_S2CD02"); mem<s32>(gc<u8>(0x80379E50)) = (u32)(id_ >> 32); v638 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379E54)) = P(v638);
  { u64 id_ = name2id("S_S2CD03"); mem<s32>(gc<u8>(0x80379E68)) = (u32)(id_ >> 32); v639 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379E6C)) = P(v639);
  { u64 id_ = name2id("S_S2CD05"); mem<s32>(gc<u8>(0x80379E80)) = (u32)(id_ >> 32); v640 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379E84)) = P(v640);
  { u64 id_ = name2id("S_S2CD06"); mem<s32>(gc<u8>(0x80379E98)) = (u32)(id_ >> 32); v641 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379E9C)) = P(v641);
  { u64 id_ = name2id("S_S2CD08"); mem<s32>(gc<u8>(0x80379EB0)) = (u32)(id_ >> 32); v642 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379EB4)) = P(v642);
  { u64 id_ = name2id("S_S2CD11"); mem<s32>(gc<u8>(0x80379EC8)) = (u32)(id_ >> 32); v643 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379ECC)) = P(v643);
  { u64 id_ = name2id("S_S2CD14"); mem<s32>(gc<u8>(0x80379EE0)) = (u32)(id_ >> 32); v644 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379EE4)) = P(v644);
  { u64 id_ = name2id("S_S2CD15"); mem<s32>(gc<u8>(0x80379EF8)) = (u32)(id_ >> 32); v645 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379EFC)) = P(v645);
  { u64 id_ = name2id("S_S2CD16"); mem<s32>(gc<u8>(0x80379F10)) = (u32)(id_ >> 32); v646 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379F14)) = P(v646);
  { u64 id_ = name2id("S_S2CD18"); mem<s32>(gc<u8>(0x80379F28)) = (u32)(id_ >> 32); v647 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379F2C)) = P(v647);
  { u64 id_ = name2id("B_XCUT00"); mem<s32>(gc<u8>(0x80379F40)) = (u32)(id_ >> 32); v648 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379F44)) = P(v648);
  { u64 id_ = name2id("B_XCUT01"); mem<s32>(gc<u8>(0x80379F58)) = (u32)(id_ >> 32); v649 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379F5C)) = P(v649);
  { u64 id_ = name2id("B_XCUT02"); mem<s32>(gc<u8>(0x80379F70)) = (u32)(id_ >> 32); v650 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379F74)) = P(v650);
  { u64 id_ = name2id("B_XCUT03"); mem<s32>(gc<u8>(0x80379F88)) = (u32)(id_ >> 32); v651 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379F8C)) = P(v651);
  { u64 id_ = name2id("B_SPLS00"); mem<s32>(gc<u8>(0x80379FA0)) = (u32)(id_ >> 32); v652 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379FA4)) = P(v652);
  { u64 id_ = name2id("B_SPLS01"); mem<s32>(gc<u8>(0x80379FB8)) = (u32)(id_ >> 32); v653 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379FBC)) = P(v653);
  { u64 id_ = name2id("B_SPLS02"); mem<s32>(gc<u8>(0x80379FD0)) = (u32)(id_ >> 32); v654 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379FD4)) = P(v654);
  { u64 id_ = name2id("B_SPLS03"); mem<s32>(gc<u8>(0x80379FE8)) = (u32)(id_ >> 32); v655 = (u32)id_; }
  mem<s32>(gc<u8>(0x80379FEC)) = P(v655);
  { u64 id_ = name2id("B_SPLS04"); mem<s32>(gc<u8>(0x8037A000)) = (u32)(id_ >> 32); v656 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A004)) = P(v656);
  { u64 id_ = name2id("B_SPLS05"); mem<s32>(gc<u8>(0x8037A018)) = (u32)(id_ >> 32); v657 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A01C)) = P(v657);
  { u64 id_ = name2id("B_9THA00"); mem<s32>(gc<u8>(0x8037A030)) = (u32)(id_ >> 32); v658 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A034)) = P(v658);
  { u64 id_ = name2id("B_9THA01"); mem<s32>(gc<u8>(0x8037A048)) = (u32)(id_ >> 32); v659 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A04C)) = P(v659);
  { u64 id_ = name2id("B_9THA02"); mem<s32>(gc<u8>(0x8037A060)) = (u32)(id_ >> 32); v660 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A064)) = P(v660);
  { u64 id_ = name2id("B_9THA03"); mem<s32>(gc<u8>(0x8037A078)) = (u32)(id_ >> 32); v661 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A07C)) = P(v661);
  { u64 id_ = name2id("B_9THA04"); mem<s32>(gc<u8>(0x8037A090)) = (u32)(id_ >> 32); v662 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A094)) = P(v662);
  { u64 id_ = name2id("B_9THA05"); mem<s32>(gc<u8>(0x8037A0A8)) = (u32)(id_ >> 32); v663 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A0AC)) = P(v663);
  { u64 id_ = name2id("B_9THA06"); mem<s32>(gc<u8>(0x8037A0C0)) = (u32)(id_ >> 32); v664 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A0C4)) = P(v664);
  { u64 id_ = name2id("B_FEMI00"); mem<s32>(gc<u8>(0x8037A0D8)) = (u32)(id_ >> 32); v665 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A0DC)) = P(v665);
  { u64 id_ = name2id("B_FEMI01"); mem<s32>(gc<u8>(0x8037A0F0)) = (u32)(id_ >> 32); v666 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A0F4)) = P(v666);
  { u64 id_ = name2id("P_PYCH00"); mem<s32>(gc<u8>(0x8037A108)) = (u32)(id_ >> 32); v667 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A10C)) = P(v667);
  { u64 id_ = name2id("P_PYCH01"); mem<s32>(gc<u8>(0x8037A120)) = (u32)(id_ >> 32); v668 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A124)) = P(v668);
  { u64 id_ = name2id("P_PYCH03"); mem<s32>(gc<u8>(0x8037A138)) = (u32)(id_ >> 32); v669 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A13C)) = P(v669);
  { u64 id_ = name2id("P_PYCH04"); mem<s32>(gc<u8>(0x8037A150)) = (u32)(id_ >> 32); v670 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A154)) = P(v670);
  { u64 id_ = name2id("P_PYCH05"); mem<s32>(gc<u8>(0x8037A168)) = (u32)(id_ >> 32); v671 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A16C)) = P(v671);
  { u64 id_ = name2id("P_PYCH06"); mem<s32>(gc<u8>(0x8037A180)) = (u32)(id_ >> 32); v672 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A184)) = P(v672);
  { u64 id_ = name2id("P_PYCH07"); mem<s32>(gc<u8>(0x8037A198)) = (u32)(id_ >> 32); v673 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A19C)) = P(v673);
  { u64 id_ = name2id("P_PYCH10"); mem<s32>(gc<u8>(0x8037A1B0)) = (u32)(id_ >> 32); v674 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A1B4)) = P(v674);
  { u64 id_ = name2id("P_PYCH12"); mem<s32>(gc<u8>(0x8037A1C8)) = (u32)(id_ >> 32); v675 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A1CC)) = P(v675);
  { u64 id_ = name2id("P_PYCH13"); mem<s32>(gc<u8>(0x8037A1E0)) = (u32)(id_ >> 32); v676 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A1E4)) = P(v676);
  { u64 id_ = name2id("P_PYCH14"); mem<s32>(gc<u8>(0x8037A1F8)) = (u32)(id_ >> 32); v677 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A1FC)) = P(v677);
  { u64 id_ = name2id("P_PYCH15"); mem<s32>(gc<u8>(0x8037A210)) = (u32)(id_ >> 32); v678 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A214)) = P(v678);
  { u64 id_ = name2id("B_MJET00"); mem<s32>(gc<u8>(0x8037A228)) = (u32)(id_ >> 32); v679 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A22C)) = P(v679);
  { u64 id_ = name2id("B_MJET01"); mem<s32>(gc<u8>(0x8037A240)) = (u32)(id_ >> 32); v680 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A244)) = P(v680);
  { u64 id_ = name2id("B_MJET02"); mem<s32>(gc<u8>(0x8037A258)) = (u32)(id_ >> 32); v681 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A25C)) = P(v681);
  { u64 id_ = name2id("B_MJET00"); mem<s32>(gc<u8>(0x8037A270)) = (u32)(id_ >> 32); v682 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A274)) = P(v682);
  { u64 id_ = name2id("B_MJET01"); mem<s32>(gc<u8>(0x8037A288)) = (u32)(id_ >> 32); v683 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A28C)) = P(v683);
  { u64 id_ = name2id("B_MJET02"); mem<s32>(gc<u8>(0x8037A2A0)) = (u32)(id_ >> 32); v684 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A2A4)) = P(v684);
  { u64 id_ = name2id("B_MJAK00"); mem<s32>(gc<u8>(0x8037A2B8)) = (u32)(id_ >> 32); v685 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A2BC)) = P(v685);
  { u64 id_ = name2id("B_MJAK01"); mem<s32>(gc<u8>(0x8037A2D0)) = (u32)(id_ >> 32); v686 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A2D4)) = P(v686);
  { u64 id_ = name2id("B_MJAK02"); mem<s32>(gc<u8>(0x8037A2E8)) = (u32)(id_ >> 32); v687 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A2EC)) = P(v687);
  { u64 id_ = name2id("C_BLST00"); mem<s32>(gc<u8>(0x8037A300)) = (u32)(id_ >> 32); v688 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A304)) = P(v688);
  { u64 id_ = name2id("C_BLST01"); mem<s32>(gc<u8>(0x8037A318)) = (u32)(id_ >> 32); v689 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A31C)) = P(v689);
  { u64 id_ = name2id("C_BLST02"); mem<s32>(gc<u8>(0x8037A330)) = (u32)(id_ >> 32); v690 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A334)) = P(v690);
  { u64 id_ = name2id("C_BLST03"); mem<s32>(gc<u8>(0x8037A348)) = (u32)(id_ >> 32); v691 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A34C)) = P(v691);
  { u64 id_ = name2id("C_BLST04"); mem<s32>(gc<u8>(0x8037A360)) = (u32)(id_ >> 32); v692 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A364)) = P(v692);
  { u64 id_ = name2id("E_SONA00"); mem<s32>(gc<u8>(0x8037A378)) = (u32)(id_ >> 32); v693 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A37C)) = P(v693);
  { u64 id_ = name2id("B_RPTA00"); mem<s32>(gc<u8>(0x8037A390)) = (u32)(id_ >> 32); v694 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A394)) = P(v694);
  { u64 id_ = name2id("B_RPTA01"); mem<s32>(gc<u8>(0x8037A3A8)) = (u32)(id_ >> 32); v695 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A3AC)) = P(v695);
  { u64 id_ = name2id("B_RPTA02"); mem<s32>(gc<u8>(0x8037A3C0)) = (u32)(id_ >> 32); v696 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A3C4)) = P(v696);
  { u64 id_ = name2id("B_RPTA03"); mem<s32>(gc<u8>(0x8037A3D8)) = (u32)(id_ >> 32); v697 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A3DC)) = P(v697);
  { u64 id_ = name2id("B_FEAT00"); mem<s32>(gc<u8>(0x8037A3F0)) = (u32)(id_ >> 32); v698 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A3F4)) = P(v698);
  { u64 id_ = name2id("B_FEAT01"); mem<s32>(gc<u8>(0x8037A408)) = (u32)(id_ >> 32); v699 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A40C)) = P(v699);
  { u64 id_ = name2id("E_IAHC00"); mem<s32>(gc<u8>(0x8037A420)) = (u32)(id_ >> 32); v700 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A424)) = P(v700);
  { u64 id_ = name2id("B_RARO00"); mem<s32>(gc<u8>(0x8037A438)) = (u32)(id_ >> 32); v701 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A43C)) = P(v701);
  { u64 id_ = name2id("B_RARO01"); mem<s32>(gc<u8>(0x8037A450)) = (u32)(id_ >> 32); v702 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A454)) = P(v702);
  { u64 id_ = name2id("B_RARO02"); mem<s32>(gc<u8>(0x8037A468)) = (u32)(id_ >> 32); v703 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A46C)) = P(v703);
  { u64 id_ = name2id("B_RARO03"); mem<s32>(gc<u8>(0x8037A480)) = (u32)(id_ >> 32); v704 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A484)) = P(v704);
  { u64 id_ = name2id("B_RARO04"); mem<s32>(gc<u8>(0x8037A498)) = (u32)(id_ >> 32); v705 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A49C)) = P(v705);
  { u64 id_ = name2id("B_RARO05"); mem<s32>(gc<u8>(0x8037A4B0)) = (u32)(id_ >> 32); v706 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A4B4)) = P(v706);
  { u64 id_ = name2id("B_RARO06"); mem<s32>(gc<u8>(0x8037A4C8)) = (u32)(id_ >> 32); v707 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A4CC)) = P(v707);
  { u64 id_ = name2id("B_RARO07"); mem<s32>(gc<u8>(0x8037A4E0)) = (u32)(id_ >> 32); v708 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A4E4)) = P(v708);
  { u64 id_ = name2id("B_RARO08"); mem<s32>(gc<u8>(0x8037A4F8)) = (u32)(id_ >> 32); v709 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A4FC)) = P(v709);
  { u64 id_ = name2id("B_MDMS00"); mem<s32>(gc<u8>(0x8037A510)) = (u32)(id_ >> 32); v710 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A514)) = P(v710);
  { u64 id_ = name2id("B_RFGS00"); mem<s32>(gc<u8>(0x8037A528)) = (u32)(id_ >> 32); v711 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A52C)) = P(v711);
  { u64 id_ = name2id("B_RFGS00"); mem<s32>(gc<u8>(0x8037A540)) = (u32)(id_ >> 32); v712 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A544)) = P(v712);
  { u64 id_ = name2id("C_NUDE00"); mem<s32>(gc<u8>(0x8037A558)) = (u32)(id_ >> 32); v713 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A55C)) = P(v713);
  { u64 id_ = name2id("C_NUDE01"); mem<s32>(gc<u8>(0x8037A570)) = (u32)(id_ >> 32); v714 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A574)) = P(v714);
  { u64 id_ = name2id("P_MAZA00"); mem<s32>(gc<u8>(0x8037A588)) = (u32)(id_ >> 32); v715 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A58C)) = P(v715);
  { u64 id_ = name2id("P_MAZA01"); mem<s32>(gc<u8>(0x8037A5A0)) = (u32)(id_ >> 32); v716 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A5A4)) = P(v716);
  { u64 id_ = name2id("B_IPPN00"); mem<s32>(gc<u8>(0x8037A5B8)) = (u32)(id_ >> 32); v717 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A5BC)) = P(v717);
  { u64 id_ = name2id("B_IPPN01"); mem<s32>(gc<u8>(0x8037A5D0)) = (u32)(id_ >> 32); v718 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A5D4)) = P(v718);
  { u64 id_ = name2id("B_IPPN02"); mem<s32>(gc<u8>(0x8037A5E8)) = (u32)(id_ >> 32); v719 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A5EC)) = P(v719);
  { u64 id_ = name2id("B_IPPN03"); mem<s32>(gc<u8>(0x8037A600)) = (u32)(id_ >> 32); v720 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A604)) = P(v720);
  { u64 id_ = name2id("B_IPPN04"); mem<s32>(gc<u8>(0x8037A618)) = (u32)(id_ >> 32); v721 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A61C)) = P(v721);
  { u64 id_ = name2id("B_IPPN05"); mem<s32>(gc<u8>(0x8037A630)) = (u32)(id_ >> 32); v722 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A634)) = P(v722);
  { u64 id_ = name2id("B_IPPN06"); mem<s32>(gc<u8>(0x8037A648)) = (u32)(id_ >> 32); v723 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A64C)) = P(v723);
  { u64 id_ = name2id("B_IPPN07"); mem<s32>(gc<u8>(0x8037A660)) = (u32)(id_ >> 32); v724 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A664)) = P(v724);
  { u64 id_ = name2id("C_BOUT00"); mem<s32>(gc<u8>(0x8037A678)) = (u32)(id_ >> 32); v725 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A67C)) = P(v725);
  { u64 id_ = name2id("C_BOUT01"); mem<s32>(gc<u8>(0x8037A690)) = (u32)(id_ >> 32); v726 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A694)) = P(v726);
  { u64 id_ = name2id("C_BOUT02"); mem<s32>(gc<u8>(0x8037A6A8)) = (u32)(id_ >> 32); v727 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A6AC)) = P(v727);
  { u64 id_ = name2id("C_BOUT03"); mem<s32>(gc<u8>(0x8037A6C0)) = (u32)(id_ >> 32); v728 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A6C4)) = P(v728);
  { u64 id_ = name2id("P_MRSW00"); mem<s32>(gc<u8>(0x8037A6D8)) = (u32)(id_ >> 32); v729 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A6DC)) = P(v729);
  { u64 id_ = name2id("P_MRSW01"); mem<s32>(gc<u8>(0x8037A6F0)) = (u32)(id_ >> 32); v730 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A6F4)) = P(v730);
  { u64 id_ = name2id("P_MWNL00"); mem<s32>(gc<u8>(0x8037A708)) = (u32)(id_ >> 32); v731 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A70C)) = P(v731);
  { u64 id_ = name2id("E_KIMD00"); mem<s32>(gc<u8>(0x8037A720)) = (u32)(id_ >> 32); v732 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A724)) = P(v732);
  { u64 id_ = name2id("E_KLJT00"); mem<s32>(gc<u8>(0x8037A738)) = (u32)(id_ >> 32); v733 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A73C)) = P(v733);
  { u64 id_ = name2id("E_KLJT01"); mem<s32>(gc<u8>(0x8037A750)) = (u32)(id_ >> 32); v734 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A754)) = P(v734);
  { u64 id_ = name2id("SENSOR00"); mem<s32>(gc<u8>(0x8037A768)) = (u32)(id_ >> 32); v735 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A76C)) = P(v735);
  { u64 id_ = name2id("SENSOR01"); mem<s32>(gc<u8>(0x8037A780)) = (u32)(id_ >> 32); v736 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A784)) = P(v736);
  { u64 id_ = name2id("P_MWDH00"); mem<s32>(gc<u8>(0x8037A798)) = (u32)(id_ >> 32); v737 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A79C)) = P(v737);
  { u64 id_ = name2id("P_MWDH01"); mem<s32>(gc<u8>(0x8037A7B0)) = (u32)(id_ >> 32); v738 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A7B4)) = P(v738);
  { u64 id_ = name2id("P_MWDH02"); mem<s32>(gc<u8>(0x8037A7C8)) = (u32)(id_ >> 32); v739 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A7CC)) = P(v739);
  { u64 id_ = name2id("P_MWTT00"); mem<s32>(gc<u8>(0x8037A7E0)) = (u32)(id_ >> 32); v740 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A7E4)) = P(v740);
  { u64 id_ = name2id("C_FSML00"); mem<s32>(gc<u8>(0x8037A7F8)) = (u32)(id_ >> 32); v741 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A7FC)) = P(v741);
  { u64 id_ = name2id("C_FSML01"); mem<s32>(gc<u8>(0x8037A810)) = (u32)(id_ >> 32); v742 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A814)) = P(v742);
  { u64 id_ = name2id("MAGMA_00"); mem<s32>(gc<u8>(0x8037A828)) = (u32)(id_ >> 32); v743 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A82C)) = P(v743);
  { u64 id_ = name2id("MAGMA_00"); mem<s32>(gc<u8>(0x8037A840)) = (u32)(id_ >> 32); v744 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A844)) = P(v744);
  { u64 id_ = name2id("MAGMA_00"); mem<s32>(gc<u8>(0x8037A858)) = (u32)(id_ >> 32); v745 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A85C)) = P(v745);
  { u64 id_ = name2id("B_MDNS00"); mem<s32>(gc<u8>(0x8037A870)) = (u32)(id_ >> 32); v746 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A874)) = P(v746);
  { u64 id_ = name2id("B_MDNS01"); mem<s32>(gc<u8>(0x8037A888)) = (u32)(id_ >> 32); v747 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A88C)) = P(v747);
  { u64 id_ = name2id("B_MDNS02"); mem<s32>(gc<u8>(0x8037A8A0)) = (u32)(id_ >> 32); v748 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A8A4)) = P(v748);
  { u64 id_ = name2id("B_MDNS03"); mem<s32>(gc<u8>(0x8037A8B8)) = (u32)(id_ >> 32); v749 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A8BC)) = P(v749);
  { u64 id_ = name2id("B_MDNS04"); mem<s32>(gc<u8>(0x8037A8D0)) = (u32)(id_ >> 32); v750 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A8D4)) = P(v750);
  { u64 id_ = name2id("B_MDNS05"); mem<s32>(gc<u8>(0x8037A8E8)) = (u32)(id_ >> 32); v751 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A8EC)) = P(v751);
  { u64 id_ = name2id("B_SAHD00"); mem<s32>(gc<u8>(0x8037A900)) = (u32)(id_ >> 32); v752 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A904)) = P(v752);
  { u64 id_ = name2id("B_SAHD01"); mem<s32>(gc<u8>(0x8037A918)) = (u32)(id_ >> 32); v753 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A91C)) = P(v753);
  { u64 id_ = name2id("B_SAHD00"); mem<s32>(gc<u8>(0x8037A930)) = (u32)(id_ >> 32); v754 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A934)) = P(v754);
  { u64 id_ = name2id("B_SAHD01"); mem<s32>(gc<u8>(0x8037A948)) = (u32)(id_ >> 32); v755 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A94C)) = P(v755);
  { u64 id_ = name2id("MAGMA_01"); mem<s32>(gc<u8>(0x8037A960)) = (u32)(id_ >> 32); v756 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A964)) = P(v756);
  { u64 id_ = name2id("MAGMA_02"); mem<s32>(gc<u8>(0x8037A978)) = (u32)(id_ >> 32); v757 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A97C)) = P(v757);
  { u64 id_ = name2id("MAGMA_03"); mem<s32>(gc<u8>(0x8037A990)) = (u32)(id_ >> 32); v758 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A994)) = P(v758);
  { u64 id_ = name2id("MAGMA_04"); mem<s32>(gc<u8>(0x8037A9A8)) = (u32)(id_ >> 32); v759 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A9AC)) = P(v759);
  { u64 id_ = name2id("MAGMA_05"); mem<s32>(gc<u8>(0x8037A9C0)) = (u32)(id_ >> 32); v760 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A9C4)) = P(v760);
  { u64 id_ = name2id("MAGMA_06"); mem<s32>(gc<u8>(0x8037A9D8)) = (u32)(id_ >> 32); v761 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A9DC)) = P(v761);
  { u64 id_ = name2id("MAGMA_07"); mem<s32>(gc<u8>(0x8037A9F0)) = (u32)(id_ >> 32); v762 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037A9F4)) = P(v762);
  { u64 id_ = name2id("MAGMA_08"); mem<s32>(gc<u8>(0x8037AA08)) = (u32)(id_ >> 32); v763 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037AA0C)) = P(v763);
  { u64 id_ = name2id("MAGMA_09"); mem<s32>(gc<u8>(0x8037AA20)) = (u32)(id_ >> 32); v764 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037AA24)) = P(v764);
  { u64 id_ = name2id("MAGMA_10"); mem<s32>(gc<u8>(0x8037AA38)) = (u32)(id_ >> 32); v765 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037AA3C)) = P(v765);
  { u64 id_ = name2id("MAGMA_11"); mem<s32>(gc<u8>(0x8037AA50)) = (u32)(id_ >> 32); v766 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037AA54)) = P(v766);
  { u64 id_ = name2id("MAGMA_12"); mem<s32>(gc<u8>(0x8037AA68)) = (u32)(id_ >> 32); v767 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037AA6C)) = P(v767);
  { u64 id_ = name2id("MAGMA_13"); mem<s32>(gc<u8>(0x8037AA80)) = (u32)(id_ >> 32); v768 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037AA84)) = P(v768);
  { u64 id_ = name2id("MAGMA_14"); mem<s32>(gc<u8>(0x8037AA98)) = (u32)(id_ >> 32); v769 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037AA9C)) = P(v769);
  { u64 id_ = name2id("MAGMA_15"); mem<s32>(gc<u8>(0x8037AAB0)) = (u32)(id_ >> 32); v770 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037AAB4)) = P(v770);
  { u64 id_ = name2id("E_CONT00"); mem<s32>(gc<u8>(0x8037AAC8)) = (u32)(id_ >> 32); v771 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037AACC)) = P(v771);
  { u64 id_ = name2id("E_CONT01"); mem<s32>(gc<u8>(0x8037AAE0)) = (u32)(id_ >> 32); v772 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037AAE4)) = P(v772);
  { u64 id_ = name2id("E_CONT02"); mem<s32>(gc<u8>(0x8037AAF8)) = (u32)(id_ >> 32); v773 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037AAFC)) = P(v773);
  { u64 id_ = name2id("E_CONT03"); mem<s32>(gc<u8>(0x8037AB10)) = (u32)(id_ >> 32); v774 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037AB14)) = P(v774);
  { u64 id_ = name2id("B_IPNA00"); mem<s32>(gc<u8>(0x8037AB28)) = (u32)(id_ >> 32); v775 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037AB2C)) = P(v775);
  { u64 id_ = name2id("B_IPNA04"); mem<s32>(gc<u8>(0x8037AB40)) = (u32)(id_ >> 32); v776 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037AB44)) = P(v776);
  { u64 id_ = name2id("B_IPNA06"); mem<s32>(gc<u8>(0x8037AB58)) = (u32)(id_ >> 32); v777 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037AB5C)) = P(v777);
  { u64 id_ = name2id("B_IPNA07"); mem<s32>(gc<u8>(0x8037AB70)) = (u32)(id_ >> 32); v778 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037AB74)) = P(v778);
  { u64 id_ = name2id("B_IPNA08"); mem<s32>(gc<u8>(0x8037AB88)) = (u32)(id_ >> 32); v779 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037AB8C)) = P(v779);
  { u64 id_ = name2id("E_PSHB00"); mem<s32>(gc<u8>(0x8037ABA0)) = (u32)(id_ >> 32); v780 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037ABA4)) = P(v780);
  { u64 id_ = name2id("E_PSHB01"); mem<s32>(gc<u8>(0x8037ABB8)) = (u32)(id_ >> 32); v781 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037ABBC)) = P(v781);
  { u64 id_ = name2id("P_ZWFR00"); mem<s32>(gc<u8>(0x8037ABD0)) = (u32)(id_ >> 32); v782 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037ABD4)) = P(v782);
  { u64 id_ = name2id("P_ZWFR01"); mem<s32>(gc<u8>(0x8037ABE8)) = (u32)(id_ >> 32); v783 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037ABEC)) = P(v783);
  { u64 id_ = name2id("P_ZWFR02"); mem<s32>(gc<u8>(0x8037AC00)) = (u32)(id_ >> 32); v784 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037AC04)) = P(v784);
  { u64 id_ = name2id("P_ZWFR03"); mem<s32>(gc<u8>(0x8037AC18)) = (u32)(id_ >> 32); v785 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037AC1C)) = P(v785);
  { u64 id_ = name2id("P_ZWFR04"); mem<s32>(gc<u8>(0x8037AC30)) = (u32)(id_ >> 32); v786 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037AC34)) = P(v786);
  { u64 id_ = name2id("P_WING00"); mem<s32>(gc<u8>(0x8037AC48)) = (u32)(id_ >> 32); v787 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037AC4C)) = P(v787);
  { u64 id_ = name2id("P_WING01"); mem<s32>(gc<u8>(0x8037AC60)) = (u32)(id_ >> 32); v788 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037AC64)) = P(v788);
  { u64 id_ = name2id("P_WING02"); mem<s32>(gc<u8>(0x8037AC78)) = (u32)(id_ >> 32); v789 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037AC7C)) = P(v789);
  { u64 id_ = name2id("P_WING03"); mem<s32>(gc<u8>(0x8037AC90)) = (u32)(id_ >> 32); v790 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037AC94)) = P(v790);
  { u64 id_ = name2id("P_WING04"); mem<s32>(gc<u8>(0x8037ACA8)) = (u32)(id_ >> 32); v791 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037ACAC)) = P(v791);
  { u64 id_ = name2id("E_RSRA00"); mem<s32>(gc<u8>(0x8037ACC0)) = (u32)(id_ >> 32); v792 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037ACC4)) = P(v792);
  { u64 id_ = name2id("E_RSSH00"); mem<s32>(gc<u8>(0x8037ACD8)) = (u32)(id_ >> 32); v793 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037ACDC)) = P(v793);
  { u64 id_ = name2id("P_MCHR00"); mem<s32>(gc<u8>(0x8037ACF0)) = (u32)(id_ >> 32); v794 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037ACF4)) = P(v794);
  { u64 id_ = name2id("P_MCHR01"); mem<s32>(gc<u8>(0x8037AD08)) = (u32)(id_ >> 32); v795 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037AD0C)) = P(v795);
  { u64 id_ = name2id("P_MCTR00"); mem<s32>(gc<u8>(0x8037AD20)) = (u32)(id_ >> 32); v796 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037AD24)) = P(v796);
  { u64 id_ = name2id("P_MWKE00"); mem<s32>(gc<u8>(0x8037AD38)) = (u32)(id_ >> 32); v797 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037AD3C)) = P(v797);
  { u64 id_ = name2id("P_MWKE01"); mem<s32>(gc<u8>(0x8037AD50)) = (u32)(id_ >> 32); v798 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037AD54)) = P(v798);
  { u64 id_ = name2id("P_MWKE02"); mem<s32>(gc<u8>(0x8037AD68)) = (u32)(id_ >> 32); v799 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037AD6C)) = P(v799);
  { u64 id_ = name2id("P_MWKT00"); mem<s32>(gc<u8>(0x8037AD80)) = (u32)(id_ >> 32); v800 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037AD84)) = P(v800);
  { u64 id_ = name2id("P_MWJT00"); mem<s32>(gc<u8>(0x8037AD98)) = (u32)(id_ >> 32); v801 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037AD9C)) = P(v801);
  { u64 id_ = name2id("P_MWJT01"); mem<s32>(gc<u8>(0x8037ADB0)) = (u32)(id_ >> 32); v802 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037ADB4)) = P(v802);
  { u64 id_ = name2id("P_MTJT00"); mem<s32>(gc<u8>(0x8037ADC8)) = (u32)(id_ >> 32); v803 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037ADCC)) = P(v803);
  { u64 id_ = name2id("P_MNKA00"); mem<s32>(gc<u8>(0x8037ADE0)) = (u32)(id_ >> 32); v804 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037ADE4)) = P(v804);
  { u64 id_ = name2id("P_MNKA01"); mem<s32>(gc<u8>(0x8037ADF8)) = (u32)(id_ >> 32); v805 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037ADFC)) = P(v805);
  { u64 id_ = name2id("P_MNKA02"); mem<s32>(gc<u8>(0x8037AE10)) = (u32)(id_ >> 32); v806 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037AE14)) = P(v806);
  { u64 id_ = name2id("P_MNKA03"); mem<s32>(gc<u8>(0x8037AE28)) = (u32)(id_ >> 32); v807 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037AE2C)) = P(v807);
  { u64 id_ = name2id("P_MSRN00"); mem<s32>(gc<u8>(0x8037AE40)) = (u32)(id_ >> 32); v808 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037AE44)) = P(v808);
  { u64 id_ = name2id("P_MSRN01"); mem<s32>(gc<u8>(0x8037AE58)) = (u32)(id_ >> 32); v809 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037AE5C)) = P(v809);
  { u64 id_ = name2id("P_MSYH00"); mem<s32>(gc<u8>(0x8037AE70)) = (u32)(id_ >> 32); v810 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037AE74)) = P(v810);
  { u64 id_ = name2id("P_MSYH01"); mem<s32>(gc<u8>(0x8037AE88)) = (u32)(id_ >> 32); v811 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037AE8C)) = P(v811);
  { u64 id_ = name2id("P_MSYH02"); mem<s32>(gc<u8>(0x8037AEA0)) = (u32)(id_ >> 32); v812 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037AEA4)) = P(v812);
  { u64 id_ = name2id("P_MSYH03"); mem<s32>(gc<u8>(0x8037AEB8)) = (u32)(id_ >> 32); v813 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037AEBC)) = P(v813);
  { u64 id_ = name2id("P_MSYH04"); mem<s32>(gc<u8>(0x8037AED0)) = (u32)(id_ >> 32); v814 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037AED4)) = P(v814);
  { u64 id_ = name2id("P_MFIE00"); mem<s32>(gc<u8>(0x8037AEE8)) = (u32)(id_ >> 32); v815 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037AEEC)) = P(v815);
  { u64 id_ = name2id("P_MFIE01"); mem<s32>(gc<u8>(0x8037AF00)) = (u32)(id_ >> 32); v816 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037AF04)) = P(v816);
  { u64 id_ = name2id("E_KNEH00"); mem<s32>(gc<u8>(0x8037AF18)) = (u32)(id_ >> 32); v817 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037AF1C)) = P(v817);
  { u64 id_ = name2id("E_KNEH01"); mem<s32>(gc<u8>(0x8037AF30)) = (u32)(id_ >> 32); v818 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037AF34)) = P(v818);
  { u64 id_ = name2id("P_MRCR00"); mem<s32>(gc<u8>(0x8037AF48)) = (u32)(id_ >> 32); v819 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037AF4C)) = P(v819);
  { u64 id_ = name2id("P_MRCR01"); mem<s32>(gc<u8>(0x8037AF60)) = (u32)(id_ >> 32); v820 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037AF64)) = P(v820);
  { u64 id_ = name2id("P_MRKN00"); mem<s32>(gc<u8>(0x8037AF78)) = (u32)(id_ >> 32); v821 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037AF7C)) = P(v821);
  { u64 id_ = name2id("C_BRER00"); mem<s32>(gc<u8>(0x8037AF90)) = (u32)(id_ >> 32); v822 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037AF94)) = P(v822);
  { u64 id_ = name2id("P_XALZ00"); mem<s32>(gc<u8>(0x8037AFA8)) = (u32)(id_ >> 32); v823 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037AFAC)) = P(v823);
  { u64 id_ = name2id("P_XALZ01"); mem<s32>(gc<u8>(0x8037AFC0)) = (u32)(id_ >> 32); v824 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037AFC4)) = P(v824);
  { u64 id_ = name2id("P_XALZ02"); mem<s32>(gc<u8>(0x8037AFD8)) = (u32)(id_ >> 32); v825 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037AFDC)) = P(v825);
  { u64 id_ = name2id("P_XALZ03"); mem<s32>(gc<u8>(0x8037AFF0)) = (u32)(id_ >> 32); v826 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037AFF4)) = P(v826);
  { u64 id_ = name2id("P_XALZ04"); mem<s32>(gc<u8>(0x8037B008)) = (u32)(id_ >> 32); v827 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B00C)) = P(v827);
  { u64 id_ = name2id("P_XALZ05"); mem<s32>(gc<u8>(0x8037B020)) = (u32)(id_ >> 32); v828 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B024)) = P(v828);
  { u64 id_ = name2id("P_XALZ06"); mem<s32>(gc<u8>(0x8037B038)) = (u32)(id_ >> 32); v829 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B03C)) = P(v829);
  { u64 id_ = name2id("P_XALZ07"); mem<s32>(gc<u8>(0x8037B050)) = (u32)(id_ >> 32); v830 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B054)) = P(v830);
  { u64 id_ = name2id("P_XALZ08"); mem<s32>(gc<u8>(0x8037B068)) = (u32)(id_ >> 32); v831 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B06C)) = P(v831);
  { u64 id_ = name2id("P_XALZ09"); mem<s32>(gc<u8>(0x8037B080)) = (u32)(id_ >> 32); v832 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B084)) = P(v832);
  { u64 id_ = name2id("B_GDRS00"); mem<s32>(gc<u8>(0x8037B098)) = (u32)(id_ >> 32); v833 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B09C)) = P(v833);
  { u64 id_ = name2id("B_GDRS01"); mem<s32>(gc<u8>(0x8037B0B0)) = (u32)(id_ >> 32); v834 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B0B4)) = P(v834);
  { u64 id_ = name2id("B_GDRS02"); mem<s32>(gc<u8>(0x8037B0C8)) = (u32)(id_ >> 32); v835 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B0CC)) = P(v835);
  { u64 id_ = name2id("B_GDRS03"); mem<s32>(gc<u8>(0x8037B0E0)) = (u32)(id_ >> 32); v836 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B0E4)) = P(v836);
  { u64 id_ = name2id("B_GDRS04"); mem<s32>(gc<u8>(0x8037B0F8)) = (u32)(id_ >> 32); v837 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B0FC)) = P(v837);
  { u64 id_ = name2id("B_GDRS05"); mem<s32>(gc<u8>(0x8037B110)) = (u32)(id_ >> 32); v838 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B114)) = P(v838);
  { u64 id_ = name2id("C_TETG00"); mem<s32>(gc<u8>(0x8037B128)) = (u32)(id_ >> 32); v839 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B12C)) = P(v839);
  { u64 id_ = name2id("C_TETG01"); mem<s32>(gc<u8>(0x8037B140)) = (u32)(id_ >> 32); v840 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B144)) = P(v840);
  { u64 id_ = name2id("C_TETG02"); mem<s32>(gc<u8>(0x8037B158)) = (u32)(id_ >> 32); v841 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B15C)) = P(v841);
  { u64 id_ = name2id("C_TETG03"); mem<s32>(gc<u8>(0x8037B170)) = (u32)(id_ >> 32); v842 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B174)) = P(v842);
  { u64 id_ = name2id("C_TETG04"); mem<s32>(gc<u8>(0x8037B188)) = (u32)(id_ >> 32); v843 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B18C)) = P(v843);
  { u64 id_ = name2id("C_TETG05"); mem<s32>(gc<u8>(0x8037B1A0)) = (u32)(id_ >> 32); v844 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B1A4)) = P(v844);
  { u64 id_ = name2id("S_KMJP00"); mem<s32>(gc<u8>(0x8037B1B8)) = (u32)(id_ >> 32); v845 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B1BC)) = P(v845);
  { u64 id_ = name2id("S_KMJP01"); mem<s32>(gc<u8>(0x8037B1D0)) = (u32)(id_ >> 32); v846 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B1D4)) = P(v846);
  { u64 id_ = name2id("S_KMJP02"); mem<s32>(gc<u8>(0x8037B1E8)) = (u32)(id_ >> 32); v847 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B1EC)) = P(v847);
  { u64 id_ = name2id("C_SMOK00"); mem<s32>(gc<u8>(0x8037B200)) = (u32)(id_ >> 32); v848 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B204)) = P(v848);
  { u64 id_ = name2id("C_SMOK01"); mem<s32>(gc<u8>(0x8037B218)) = (u32)(id_ >> 32); v849 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B21C)) = P(v849);
  { u64 id_ = name2id("D_FMMI00"); mem<s32>(gc<u8>(0x8037B230)) = (u32)(id_ >> 32); v850 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B234)) = P(v850);
  { u64 id_ = name2id("D_FMMI01"); mem<s32>(gc<u8>(0x8037B248)) = (u32)(id_ >> 32); v851 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B24C)) = P(v851);
  { u64 id_ = name2id("D_FMMI02"); mem<s32>(gc<u8>(0x8037B260)) = (u32)(id_ >> 32); v852 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B264)) = P(v852);
  { u64 id_ = name2id("D_XMTR00"); mem<s32>(gc<u8>(0x8037B278)) = (u32)(id_ >> 32); v853 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B27C)) = P(v853);
  { u64 id_ = name2id("D_XMTR01"); mem<s32>(gc<u8>(0x8037B290)) = (u32)(id_ >> 32); v854 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B294)) = P(v854);
  { u64 id_ = name2id("D_XMTR02"); mem<s32>(gc<u8>(0x8037B2A8)) = (u32)(id_ >> 32); v855 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B2AC)) = P(v855);
  { u64 id_ = name2id("D_XMTR03"); mem<s32>(gc<u8>(0x8037B2C0)) = (u32)(id_ >> 32); v856 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B2C4)) = P(v856);
  { u64 id_ = name2id("D_XMTR04"); mem<s32>(gc<u8>(0x8037B2D8)) = (u32)(id_ >> 32); v857 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B2DC)) = P(v857);
  { u64 id_ = name2id("D_XMTR05"); mem<s32>(gc<u8>(0x8037B2F0)) = (u32)(id_ >> 32); v858 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B2F4)) = P(v858);
  { u64 id_ = name2id("D_XMTR06"); mem<s32>(gc<u8>(0x8037B308)) = (u32)(id_ >> 32); v859 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B30C)) = P(v859);
  { u64 id_ = name2id("D_XMTR07"); mem<s32>(gc<u8>(0x8037B320)) = (u32)(id_ >> 32); v860 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B324)) = P(v860);
  { u64 id_ = name2id("D_XMTR08"); mem<s32>(gc<u8>(0x8037B338)) = (u32)(id_ >> 32); v861 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B33C)) = P(v861);
  { u64 id_ = name2id("C_LILI00"); mem<s32>(gc<u8>(0x8037B350)) = (u32)(id_ >> 32); v862 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B354)) = P(v862);
  { u64 id_ = name2id("C_LILI01"); mem<s32>(gc<u8>(0x8037B368)) = (u32)(id_ >> 32); v863 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B36C)) = P(v863);
  { u64 id_ = name2id("C_LILI02"); mem<s32>(gc<u8>(0x8037B380)) = (u32)(id_ >> 32); v864 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B384)) = P(v864);
  { u64 id_ = name2id("D_RKBT00"); mem<s32>(gc<u8>(0x8037B398)) = (u32)(id_ >> 32); v865 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B39C)) = P(v865);
  { u64 id_ = name2id("D_RKBT01"); mem<s32>(gc<u8>(0x8037B3B0)) = (u32)(id_ >> 32); v866 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B3B4)) = P(v866);
  { u64 id_ = name2id("D_RKBT02"); mem<s32>(gc<u8>(0x8037B3C8)) = (u32)(id_ >> 32); v867 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B3CC)) = P(v867);
  { u64 id_ = name2id("D_AGRW00"); mem<s32>(gc<u8>(0x8037B3E0)) = (u32)(id_ >> 32); v868 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B3E4)) = P(v868);
  { u64 id_ = name2id("D_AGRW02"); mem<s32>(gc<u8>(0x8037B3F8)) = (u32)(id_ >> 32); v869 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B3FC)) = P(v869);
  { u64 id_ = name2id("D_AGRW03"); mem<s32>(gc<u8>(0x8037B410)) = (u32)(id_ >> 32); v870 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B414)) = P(v870);
  { u64 id_ = name2id("D_AGRW04"); mem<s32>(gc<u8>(0x8037B428)) = (u32)(id_ >> 32); v871 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B42C)) = P(v871);
  { u64 id_ = name2id("D_KMCD00"); mem<s32>(gc<u8>(0x8037B440)) = (u32)(id_ >> 32); v872 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B444)) = P(v872);
  { u64 id_ = name2id("B_BRHL00"); mem<s32>(gc<u8>(0x8037B458)) = (u32)(id_ >> 32); v873 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B45C)) = P(v873);
  { u64 id_ = name2id("B_BRHL01"); mem<s32>(gc<u8>(0x8037B470)) = (u32)(id_ >> 32); v874 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B474)) = P(v874);
  { u64 id_ = name2id("B_BRHL01"); mem<s32>(gc<u8>(0x8037B488)) = (u32)(id_ >> 32); v875 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B48C)) = P(v875);
  { u64 id_ = name2id("B_BRHL02"); mem<s32>(gc<u8>(0x8037B4A0)) = (u32)(id_ >> 32); v876 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B4A4)) = P(v876);
  { u64 id_ = name2id("B_BRHL03"); mem<s32>(gc<u8>(0x8037B4B8)) = (u32)(id_ >> 32); v877 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B4BC)) = P(v877);
  { u64 id_ = name2id("B_BRHL04"); mem<s32>(gc<u8>(0x8037B4D0)) = (u32)(id_ >> 32); v878 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B4D4)) = P(v878);
  { u64 id_ = name2id("S_BLCK00"); mem<s32>(gc<u8>(0x8037B4E8)) = (u32)(id_ >> 32); v879 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B4EC)) = P(v879);
  { u64 id_ = name2id("S_BLCK00"); mem<s32>(gc<u8>(0x8037B500)) = (u32)(id_ >> 32); v880 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B504)) = P(v880);
  { u64 id_ = name2id("D_EMNR00"); mem<s32>(gc<u8>(0x8037B518)) = (u32)(id_ >> 32); v881 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B51C)) = P(v881);
  { u64 id_ = name2id("D_EMNR01"); mem<s32>(gc<u8>(0x8037B530)) = (u32)(id_ >> 32); v882 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B534)) = P(v882);
  { u64 id_ = name2id("D_EMNR02"); mem<s32>(gc<u8>(0x8037B548)) = (u32)(id_ >> 32); v883 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B54C)) = P(v883);
  { u64 id_ = name2id("D_EMNR03"); mem<s32>(gc<u8>(0x8037B560)) = (u32)(id_ >> 32); v884 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B564)) = P(v884);
  { u64 id_ = name2id("D_EMNR04"); mem<s32>(gc<u8>(0x8037B578)) = (u32)(id_ >> 32); v885 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B57C)) = P(v885);
  { u64 id_ = name2id("D_EMNR05"); mem<s32>(gc<u8>(0x8037B590)) = (u32)(id_ >> 32); v886 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B594)) = P(v886);
  { u64 id_ = name2id("D_EMNR06"); mem<s32>(gc<u8>(0x8037B5A8)) = (u32)(id_ >> 32); v887 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B5AC)) = P(v887);
  { u64 id_ = name2id("D_EMNR07"); mem<s32>(gc<u8>(0x8037B5C0)) = (u32)(id_ >> 32); v888 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B5C4)) = P(v888);
  { u64 id_ = name2id("LASER_00"); mem<s32>(gc<u8>(0x8037B5D8)) = (u32)(id_ >> 32); v889 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B5DC)) = P(v889);
  { u64 id_ = name2id("LASER_01"); mem<s32>(gc<u8>(0x8037B5F0)) = (u32)(id_ >> 32); v890 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B5F4)) = P(v890);
  { u64 id_ = name2id("LASER_02"); mem<s32>(gc<u8>(0x8037B608)) = (u32)(id_ >> 32); v891 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B60C)) = P(v891);
  { u64 id_ = name2id("B_SCAD00"); mem<s32>(gc<u8>(0x8037B620)) = (u32)(id_ >> 32); v892 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B624)) = P(v892);
  { u64 id_ = name2id("B_SCAD01"); mem<s32>(gc<u8>(0x8037B638)) = (u32)(id_ >> 32); v893 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B63C)) = P(v893);
  { u64 id_ = name2id("C_MMAZ00"); mem<s32>(gc<u8>(0x8037B650)) = (u32)(id_ >> 32); v894 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B654)) = P(v894);
  { u64 id_ = name2id("C_MMAZ01"); mem<s32>(gc<u8>(0x8037B668)) = (u32)(id_ >> 32); v895 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B66C)) = P(v895);
  { u64 id_ = name2id("C_MMAZ02"); mem<s32>(gc<u8>(0x8037B680)) = (u32)(id_ >> 32); v896 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B684)) = P(v896);
  { u64 id_ = name2id("P_DKIC00"); mem<s32>(gc<u8>(0x8037B698)) = (u32)(id_ >> 32); v897 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B69C)) = P(v897);
  { u64 id_ = name2id("P_DKIC01"); mem<s32>(gc<u8>(0x8037B6B0)) = (u32)(id_ >> 32); v898 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B6B4)) = P(v898);
  { u64 id_ = name2id("S_XRMN00"); mem<s32>(gc<u8>(0x8037B6C8)) = (u32)(id_ >> 32); v899 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B6CC)) = P(v899);
  { u64 id_ = name2id("S_XRMN01"); mem<s32>(gc<u8>(0x8037B6E0)) = (u32)(id_ >> 32); v900 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B6E4)) = P(v900);
  { u64 id_ = name2id("S_XRMN02"); mem<s32>(gc<u8>(0x8037B6F8)) = (u32)(id_ >> 32); v901 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B6FC)) = P(v901);
  { u64 id_ = name2id("S_XRMN03"); mem<s32>(gc<u8>(0x8037B710)) = (u32)(id_ >> 32); v902 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B714)) = P(v902);
  { u64 id_ = name2id("S_XRMN04"); mem<s32>(gc<u8>(0x8037B728)) = (u32)(id_ >> 32); v903 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B72C)) = P(v903);
  { u64 id_ = name2id("S_XRMN05"); mem<s32>(gc<u8>(0x8037B740)) = (u32)(id_ >> 32); v904 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B744)) = P(v904);
  { u64 id_ = name2id("S_XRMN06"); mem<s32>(gc<u8>(0x8037B758)) = (u32)(id_ >> 32); v905 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B75C)) = P(v905);
  { u64 id_ = name2id("S_XRMN07"); mem<s32>(gc<u8>(0x8037B770)) = (u32)(id_ >> 32); v906 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B774)) = P(v906);
  { u64 id_ = name2id("S_SPCB00"); mem<s32>(gc<u8>(0x8037B788)) = (u32)(id_ >> 32); v907 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B78C)) = P(v907);
  { u64 id_ = name2id("S_SPCB01"); mem<s32>(gc<u8>(0x8037B7A0)) = (u32)(id_ >> 32); v908 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B7A4)) = P(v908);
  { u64 id_ = name2id("iwa_0"); mem<s32>(gc<u8>(0x8037B7B8)) = (u32)(id_ >> 32); v909 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B7BC)) = P(v909);
  { u64 id_ = name2id("iwa_1"); mem<s32>(gc<u8>(0x8037B7D0)) = (u32)(id_ >> 32); v910 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B7D4)) = P(v910);
  { u64 id_ = name2id("iwa_2"); mem<s32>(gc<u8>(0x8037B7E8)) = (u32)(id_ >> 32); v911 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B7EC)) = P(v911);
  { u64 id_ = name2id("iwa_3"); mem<s32>(gc<u8>(0x8037B800)) = (u32)(id_ >> 32); v912 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B804)) = P(v912);
  { u64 id_ = name2id("D_MCHN00"); mem<s32>(gc<u8>(0x8037B818)) = (u32)(id_ >> 32); v913 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B81C)) = P(v913);
  { u64 id_ = name2id("D_MCHN01"); mem<s32>(gc<u8>(0x8037B830)) = (u32)(id_ >> 32); v914 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B834)) = P(v914);
  { u64 id_ = name2id("D_MCHN02"); mem<s32>(gc<u8>(0x8037B848)) = (u32)(id_ >> 32); v915 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B84C)) = P(v915);
  { u64 id_ = name2id("D_MCHN03"); mem<s32>(gc<u8>(0x8037B860)) = (u32)(id_ >> 32); v916 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B864)) = P(v916);
  { u64 id_ = name2id("D_MMMR00"); mem<s32>(gc<u8>(0x8037B878)) = (u32)(id_ >> 32); v917 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B87C)) = P(v917);
  { u64 id_ = name2id("B_IPTK00"); mem<s32>(gc<u8>(0x8037B890)) = (u32)(id_ >> 32); v918 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B894)) = P(v918);
  { u64 id_ = name2id("B_IPTK01"); mem<s32>(gc<u8>(0x8037B8A8)) = (u32)(id_ >> 32); v919 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B8AC)) = P(v919);
  { u64 id_ = name2id("D_RTES00"); mem<s32>(gc<u8>(0x8037B8C0)) = (u32)(id_ >> 32); v920 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B8C4)) = P(v920);
  { u64 id_ = name2id("D_RTES01"); mem<s32>(gc<u8>(0x8037B8D8)) = (u32)(id_ >> 32); v921 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B8DC)) = P(v921);
  { u64 id_ = name2id("E_SIGN00"); mem<s32>(gc<u8>(0x8037B8F0)) = (u32)(id_ >> 32); v922 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B8F4)) = P(v922);
  { u64 id_ = name2id("E_SIGN01"); mem<s32>(gc<u8>(0x8037B908)) = (u32)(id_ >> 32); v923 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B90C)) = P(v923);
  { u64 id_ = name2id("S_DBTE00"); mem<s32>(gc<u8>(0x8037B920)) = (u32)(id_ >> 32); v924 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B924)) = P(v924);
  { u64 id_ = name2id("S_DBTE01"); mem<s32>(gc<u8>(0x8037B938)) = (u32)(id_ >> 32); v925 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B93C)) = P(v925);
  { u64 id_ = name2id("S_DBTE03"); mem<s32>(gc<u8>(0x8037B950)) = (u32)(id_ >> 32); v926 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B954)) = P(v926);
  { u64 id_ = name2id("S_DBTE04"); mem<s32>(gc<u8>(0x8037B968)) = (u32)(id_ >> 32); v927 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037B96C)) = P(v927);
  { u64 id_ = name2id("DEMO_00E"); mem<s32>(gc<u8>(0x8037BBD0) + 4 * (0)) = (u32)(id_ >> 32); v928 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037BBD4)) = P(v928);
  { u64 id_ = name2id("DEMO_01E"); mem<s32>(gc<u8>(0x8037BBF0)) = (u32)(id_ >> 32); v929 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037BBF4)) = P(v929);
  { u64 id_ = name2id("DEMO_02E"); mem<s32>(gc<u8>(0x8037BC10)) = (u32)(id_ >> 32); v930 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037BC14)) = P(v930);
  { u64 id_ = name2id("DEMO_03E"); mem<s32>(gc<u8>(0x8037BC30)) = (u32)(id_ >> 32); v931 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037BC34)) = P(v931);
  { u64 id_ = name2id("DEMO_04E"); mem<s32>(gc<u8>(0x8037BC50)) = (u32)(id_ >> 32); v932 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037BC54)) = P(v932);
  { u64 id_ = name2id("DEMO_05E"); mem<s32>(gc<u8>(0x8037BC70)) = (u32)(id_ >> 32); v933 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037BC74)) = P(v933);
  { u64 id_ = name2id("DEMO_06E"); mem<s32>(gc<u8>(0x8037BC90)) = (u32)(id_ >> 32); v934 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037BC94)) = P(v934);
  { u64 id_ = name2id("DEMO_07E"); mem<s32>(gc<u8>(0x8037BCB0)) = (u32)(id_ >> 32); v935 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037BCB4)) = P(v935);
  { u64 id_ = name2id("DEMO_08E"); mem<s32>(gc<u8>(0x8037BCD0)) = (u32)(id_ >> 32); v936 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037BCD4)) = P(v936);
  { u64 id_ = name2id("DEMO_09E"); mem<s32>(gc<u8>(0x8037BCF0)) = (u32)(id_ >> 32); v937 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037BCF4)) = P(v937);
  { u64 id_ = name2id("DEMO_10E"); mem<s32>(gc<u8>(0x8037BD10)) = (u32)(id_ >> 32); v938 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037BD14)) = P(v938);
  { u64 id_ = name2id("DEMO_11E"); mem<s32>(gc<u8>(0x8037BD30)) = (u32)(id_ >> 32); v939 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037BD34)) = P(v939);
  { u64 id_ = name2id("DEMO_12E"); mem<s32>(gc<u8>(0x8037BD50)) = (u32)(id_ >> 32); v940 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037BD54)) = P(v940);
  { u64 id_ = name2id("DEMO_13E"); mem<s32>(gc<u8>(0x8037BD70)) = (u32)(id_ >> 32); v941 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037BD74)) = P(v941);
  { u64 id_ = name2id("DEMO_14E"); mem<s32>(gc<u8>(0x8037BD90)) = (u32)(id_ >> 32); v942 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037BD94)) = P(v942);
  { u64 id_ = name2id("DEMO_15E"); mem<s32>(gc<u8>(0x8037BDB0)) = (u32)(id_ >> 32); v943 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037BDB4)) = P(v943);
  { u64 id_ = name2id("DEMO_16E"); mem<s32>(gc<u8>(0x8037BDD0)) = (u32)(id_ >> 32); v944 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037BDD4)) = P(v944);
  { u64 id_ = name2id("DEMO_17E"); mem<s32>(gc<u8>(0x8037BDF0)) = (u32)(id_ >> 32); v945 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037BDF4)) = P(v945);
  { u64 id_ = name2id("DEMO_18E"); mem<s32>(gc<u8>(0x8037BE10)) = (u32)(id_ >> 32); v946 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037BE14)) = P(v946);
  { u64 id_ = name2id("EXP2_00E"); mem<s32>(gc<u8>(0x8037BE30)) = (u32)(id_ >> 32); v947 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037BE34)) = P(v947);
  { u64 id_ = name2id("warning1"); mem<s32>(gc<u8>(0x8037BE50)) = (u32)(id_ >> 32); v948 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037BE54)) = P(v948);
  { u64 id_ = name2id("warning1"); mem<s32>(gc<u8>(0x8037BE70)) = (u32)(id_ >> 32); v949 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037BE74)) = P(v949);
  { u64 id_ = name2id("warning2"); mem<s32>(gc<u8>(0x8037BE90)) = (u32)(id_ >> 32); v950 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037BE94)) = P(v950);
  { u64 id_ = name2id("warning2"); mem<s32>(gc<u8>(0x8037BEB0)) = (u32)(id_ >> 32); v951 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037BEB4)) = P(v951);
  { u64 id_ = name2id("warning3"); mem<s32>(gc<u8>(0x8037BED0)) = (u32)(id_ >> 32); v952 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037BED4)) = P(v952);
  { u64 id_ = name2id("warning3"); mem<s32>(gc<u8>(0x8037BEF0)) = (u32)(id_ >> 32); v953 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037BEF4)) = P(v953);
  { u64 id_ = name2id("warning4"); mem<s32>(gc<u8>(0x8037BF10)) = (u32)(id_ >> 32); v954 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037BF14)) = P(v954);
  { u64 id_ = name2id("warning4"); mem<s32>(gc<u8>(0x8037BF30)) = (u32)(id_ >> 32); v955 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037BF34)) = P(v955);
  { u64 id_ = name2id("warning5"); mem<s32>(gc<u8>(0x8037BF50)) = (u32)(id_ >> 32); v956 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037BF54)) = P(v956);
  { u64 id_ = name2id("warning5"); mem<s32>(gc<u8>(0x8037BF70)) = (u32)(id_ >> 32); v957 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037BF74)) = P(v957);
  { u64 id_ = name2id("warning6"); mem<s32>(gc<u8>(0x8037BF90)) = (u32)(id_ >> 32); v958 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037BF94)) = P(v958);
  { u64 id_ = name2id("warning6"); mem<s32>(gc<u8>(0x8037BFB0)) = (u32)(id_ >> 32); v959 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037BFB4)) = P(v959);
  { u64 id_ = name2id("war_pal1"); mem<s32>(gc<u8>(0x8037BFD0)) = (u32)(id_ >> 32); v960 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037BFD4)) = P(v960);
  { u64 id_ = name2id("war_pal1"); mem<s32>(gc<u8>(0x8037BFF0)) = (u32)(id_ >> 32); v961 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037BFF4)) = P(v961);
  { u64 id_ = name2id("war_pal2"); mem<s32>(gc<u8>(0x8037C010)) = (u32)(id_ >> 32); v962 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037C014)) = P(v962);
  { u64 id_ = name2id("war_pal2"); mem<s32>(gc<u8>(0x8037C030)) = (u32)(id_ >> 32); v963 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037C034)) = P(v963);
  { u64 id_ = name2id("war_pal3"); mem<s32>(gc<u8>(0x8037C050)) = (u32)(id_ >> 32); v964 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037C054)) = P(v964);
  { u64 id_ = name2id("war_pal3"); mem<s32>(gc<u8>(0x8037C070)) = (u32)(id_ >> 32); v965 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037C074)) = P(v965);
  { u64 id_ = name2id("war_pal4"); mem<s32>(gc<u8>(0x8037C090)) = (u32)(id_ >> 32); v966 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037C094)) = P(v966);
  { u64 id_ = name2id("war_pal4"); mem<s32>(gc<u8>(0x8037C0B0)) = (u32)(id_ >> 32); v967 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037C0B4)) = P(v967);
  { u64 id_ = name2id("war_pal5"); mem<s32>(gc<u8>(0x8037C0D0)) = (u32)(id_ >> 32); v968 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037C0D4)) = P(v968);
  { u64 id_ = name2id("war_pal5"); mem<s32>(gc<u8>(0x8037C0F0)) = (u32)(id_ >> 32); v969 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037C0F4)) = P(v969);
  { u64 id_ = name2id("war_pal6"); mem<s32>(gc<u8>(0x8037C110)) = (u32)(id_ >> 32); v970 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037C114)) = P(v970);
  { u64 id_ = name2id("war_pal6"); mem<s32>(gc<u8>(0x8037C130)) = (u32)(id_ >> 32); v971 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037C134)) = P(v971);
  { u64 id_ = name2id("war_pal7"); mem<s32>(gc<u8>(0x8037C150)) = (u32)(id_ >> 32); v972 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037C154)) = P(v972);
  { u64 id_ = name2id("war_pal7"); mem<s32>(gc<u8>(0x8037C170)) = (u32)(id_ >> 32); v973 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037C174)) = P(v973);
  { u64 id_ = name2id("war_pal8"); mem<s32>(gc<u8>(0x8037C190)) = (u32)(id_ >> 32); v974 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037C194)) = P(v974);
  { u64 id_ = name2id("war_pal8"); mem<s32>(gc<u8>(0x8037C1B0)) = (u32)(id_ >> 32); v975 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037C1B4)) = P(v975);
  { u64 id_ = name2id("war_pal9"); mem<s32>(gc<u8>(0x8037C1D0)) = (u32)(id_ >> 32); v976 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037C1D4)) = P(v976);
  { u64 id_ = name2id("war_pal9"); mem<s32>(gc<u8>(0x8037C1F0)) = (u32)(id_ >> 32); v977 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037C1F4)) = P(v977);
  { u64 id_ = name2id("war_pala"); mem<s32>(gc<u8>(0x8037C210)) = (u32)(id_ >> 32); v978 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037C214)) = P(v978);
  { u64 id_ = name2id("war_pala"); mem<s32>(gc<u8>(0x8037C230)) = (u32)(id_ >> 32); v979 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037C234)) = P(v979);
  { u64 id_ = name2id("war_palb"); mem<s32>(gc<u8>(0x8037C250)) = (u32)(id_ >> 32); v980 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037C254)) = P(v980);
  { u64 id_ = name2id("war_palb"); mem<s32>(gc<u8>(0x8037C270)) = (u32)(id_ >> 32); v981 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037C274)) = P(v981);
  { u64 id_ = name2id("war_palc"); mem<s32>(gc<u8>(0x8037C290)) = (u32)(id_ >> 32); v982 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037C294)) = P(v982);
  { u64 id_ = name2id("war_palc"); mem<s32>(gc<u8>(0x8037C2B0)) = (u32)(id_ >> 32); v983 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037C2B4)) = P(v983);
  { u64 id_ = name2id("white"); mem<s32>(gc<u8>(0x8037C2D0)) = (u32)(id_ >> 32); v984 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037C2D4)) = P(v984);
  { u64 id_ = name2id("white"); mem<s32>(gc<u8>(0x8037C2F0)) = (u32)(id_ >> 32); v985 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037C2F4)) = P(v985);
  { u64 id_ = name2id("f_item"); mem<s32>(gc<u8>(0x8037C310)) = (u32)(id_ >> 32); v986 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037C314)) = P(v986);
  { u64 id_ = name2id("WAKU_00E"); mem<s32>(gc<u8>(0x8037C330)) = (u32)(id_ >> 32); v987 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037C334)) = P(v987);
  { u64 id_ = name2id("WAKU_01E"); mem<s32>(gc<u8>(0x8037C350)) = (u32)(id_ >> 32); v988 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037C354)) = P(v988);
  { u64 id_ = name2id("WAKU_02E"); mem<s32>(gc<u8>(0x8037C370)) = (u32)(id_ >> 32); v989 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037C374)) = P(v989);
  { u64 id_ = name2id("WAKU_03E"); mem<s32>(gc<u8>(0x8037C390)) = (u32)(id_ >> 32); v990 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037C394)) = P(v990);
  { u64 id_ = name2id("NHIT_00E"); mem<s32>(gc<u8>(0x8037C3B0)) = (u32)(id_ >> 32); v991 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037C3B4)) = P(v991);
  { u64 id_ = name2id("D_SNAA00"); mem<s32>(gc<u8>(0x8037C3D0)) = (u32)(id_ >> 32); v992 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037C3D4)) = P(v992);
  { u64 id_ = name2id("D_SNAA00"); mem<s32>(gc<u8>(0x8037C3F0)) = (u32)(id_ >> 32); v993 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037C3F4)) = P(v993);
  { u64 id_ = name2id("YESS_00E"); result = (u32)(id_ >> 32); v995 = (u32)id_; }
  mem<s32>(gc<u8>(0x8037C414)) = P(v995);
  mem<s32>(gc<u8>(0x8037C410)) = P(result);
  return result;
}
