// effectcore.o: draft translation, see work/tools/dec2cpp.py.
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

// 80175DD8 sp3d_type04_move__FP7task_stP9ESET_WORK
s32 sp3d_type04_move(task_st* t, u8* a2) {
    alignas(8) u8 frame_[80] = {};  // original stack layout
    f32& v47 = *reinterpret_cast<f32*>(frame_ + 8);
    f32& v48 = *reinterpret_cast<f32*>(frame_ + 12);
    f32& v49 = *reinterpret_cast<f32*>(frame_ + 16);
    f64& v50 = *reinterpret_cast<f64*>(frame_ + 24);
    s64& v51 = *reinterpret_cast<s64*>(frame_ + 32);
    s32& v53 = *reinterpret_cast<s32*>(frame_ + 44);
    u8* v2 = nullptr;
    s32 result = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s16 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s16 v16 = 0;
    u32 v17 = 0;
    u32* v18 = nullptr;
    s16 v19 = 0;
    s32 v20 = 0;
    s16 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    u32 v24 = 0;
    u32 v25 = 0;
    u32 v26 = 0;
    u32 v27 = 0;
    s16 v28 = 0;
    u32 v29 = 0;
    s32 v30 = 0;
    s32 v31 = 0;
    u32 v32 = 0;
    u32 v33 = 0;
    u32 v34 = 0;
    s32 v35 = 0;
    s32 v36 = 0;
    u32 v37 = 0;
    s16 v38 = 0;
    s32 v39 = 0;
    u32 v40 = 0;
    s32 v41 = 0;
    u8* v42 = nullptr;
    u32 v43 = 0;
    f64 v44 = 0;
    f64 v45 = 0;
    s32 v46 = 0;

  v2 = P(a2);
  result = (s32)&g_frameCount;
  if ( g_pauseCount && (t->at<u16>(42) & 0x80) == 0 )
  {
LABEL_41:
    if ( t->at<u8>(24) )
    {
      if ( t->at<u32>(484) == 18 )
      {
        v19 = t->at<u16>(274);
        v20 = (s32)((u64)(1374389535LL * (u8)t->at<u32>(480) * (s16)(100 - v19)) >> 32) >> 5;
        v19 = set_lobyte(v19, 100 - v19);
        v21 = t->at<u16>(210);
        v22 = (s32)((u64)(1374389535LL * (u8)(v20 + (v20 < 0)) * (s16)(100 - v21)) >> 32) >> 5;
        v23 = (s16)(100 - v21);
        v24 = (u8)(v22 + (v22 < 0)) | (u16)((u8)byte2(t->at<u32>(480)) << 8) | t->at<u32>(480) & 0xFFFF0000;
        v25 = (u8)((s32)((u8)((s32)((u8)(t->at<u32>(476)) * (v19)) / 100) * (v23)) / 100) | t->at<u32>(476) & 0xFFFFFF00;
        v26 = (u8)((u8)((s32)((u8)(t->at<u32>(472)) * (v19)) / 100) * v23 / 100) | (u16)((u8)byte2(t->at<u32>(472)) << 8) | t->at<u32>(472) & 0xFFFF0000;
        v27 = (u8)((u8)((s32)((u8)(t->at<u32>(468)) * (v19)) / 100) * v23 / 100) | (u16)((u8)byte2(t->at<u32>(468)) << 8) | t->at<u32>(468) & 0xFFFF0000;
      }
      else
      {
        v28 = t->at<u16>(274);
        v29 = t->at<u32>(480);
        v30 = (s16)(100 - v28);
        v32 = (u8)((s32)((u8)(v29) * ((100 - v28))) / 100) | (u16)((u8)((s32)((u8)(byte2(v29)) * ((100 - v28))) / 100) << 8) | ((u8)(((s32)((u64)(1374389535LL * (s32)(hibyte(v29) * v30)) >> 32) >> 5) + ((s32)((u64)(1374389535LL * (s32)(hibyte(v29) * v30)) >> 32) >> 5 < 0)) << 24) | ((byte1(v29) * v30 / 100) << 16) & 0xFF0000;
        v31 = v30;
        v33 = t->at<u32>(472);
        v35 = (u8)((s32)((u8)(t->at<u32>(476)) * (v31)) / 100) | (u16)((u8)((s32)((u8)(byte2(t->at<u32>(476))) * (v31)) / 100) << 8) | ((u8)((s32)((u8)(hibyte(t->at<u32>(476))) * (v31)) / 100) << 24) | ((u8)((s32)((u8)(hiword(t->at<u32>(476))) * (v31)) / 100) << 16) & 0xFF0000;
        v34 = t->at<u32>(468);
        v36 = (u64)(1374389535LL * byte2(v33) * v30) >> 32;
        v37 = (u8)((s32)((u8)(v33) * (v31)) / 100) | (u16)((u8)((v36 >> 5) + (v36 >> 5 < 0)) << 8) | (((s32)(hibyte(v33) * v31) / 100) << 24) | ((byte1(v33) * v31 / 100) << 16) & 0xFF0000;
        v38 = t->at<u16>(210);
        v39 = (s16)(100 - v38);
        v40 = (u8)((s32)((u8)(v34) * (v31)) / 100) | (u16)((u8)((s32)((u8)(byte2(v34)) * (v31)) / 100) << 8) | ((u8)(((s32)((u64)(1374389535LL * (s32)(hibyte(v34) * v31)) >> 32) >> 5) + ((s32)((u64)(1374389535LL * (s32)(hibyte(v34) * v31)) >> 32) >> 5 < 0)) << 24) | ((u8)(((s32)((u64)(1374389535LL * byte1(v34) * v31) >> 32) >> 5) + ((s32)((u64)(1374389535LL * byte1(v34) * v31) >> 32) >> 5 < 0)) << 16) & 0xFF0000;
        v41 = v39;
        v24 = (u8)((s32)((u8)(v32) * (v39)) / 100) | ((byte2(v32) * v39 / 100) << 8) & 0xFF00 | ((u8)(((s32)((u64)(1374389535LL * (s32)(hibyte(v32) * v39)) >> 32) >> 5) + ((s32)((u64)(1374389535LL * (s32)(hibyte(v32) * v39)) >> 32) >> 5 < 0)) << 24) | ((byte1(v32) * v39 / 100) << 16) & 0xFF0000;
        v25 = (u8)(((s32)((u64)(1374389535LL * (u8)v35 * v41) >> 32) >> 5) + ((s32)((u64)(1374389535LL * (u8)v35 * v41) >> 32) >> 5 < 0)) | ((byte2(v35) * v41 / 100) << 8) & 0xFF00 | ((u8)((s32)((u8)(hibyte(v35)) * ((100 - v38))) / 100) << 24) | ((byte1(v35) * v41 / 100) << 16) & 0xFF0000;
        v26 = (u8)((u8)v37 * v41 / 100) | (u16)((u8)(((s32)((u64)(1374389535LL * byte2(v37) * v41) >> 32) >> 5) + ((s32)((u64)(1374389535LL * byte2(v37) * v41) >> 32) >> 5 < 0)) << 8) | (((s32)(hibyte(v37) * v41) / 100) << 24) | ((byte1(v37) * v41 / 100) << 16) & 0xFF0000;
        v27 = (u8)((s32)((u8)(v40) * (v41)) / 100) | (u16)((u8)(((s32)((u64)(1374389535LL * byte2(v40) * v41) >> 32) >> 5) + ((s32)((u64)(1374389535LL * byte2(v40) * v41) >> 32) >> 5 < 0)) << 8) | (((s32)(hibyte(v40) * v41) / 100) << 24) | ((byte1(v40) * v41 / 100) << 16) & 0xFF0000;
      }
      if ( (t->at<u16>(42) & 2) != 0 )
        v42 = P(&t->at<u8>(136));
      else
        v42 = P(t->at<u32>(184));
      unit_matrix(P(&t->at<u8>(88)));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
      scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
      mul_matrix(P(v42), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
      v47 = 0.0f;
      v48 = 0.0f;
      v49 = 0.0f;
      rot_trans_vect(P((u8*)&v47), P((u8*)&v47), P(&t->at<u8>(88)));
      v43 = t->at<s16>(214) ^ 0x80000000;
      v50 = t->at<s16>(272) ^ 0x80000000;
      v44 = (f32)(t->at<f32>(56) * (f32)((f32)((f64)(s32)(((u32)(s64)(v50)) ^ 0x80000000)) * t->at<f32>(60)));
      v51 = (u32)(v43);
      v45 = t->at<f32>(488);
      v46 = t->at<u32>(484);
      v53 = (s32)(f32)((f32)((f64)(s32)(((u32)(s64)(v51)) ^ 0x80000000)) * (f32)((f32)v44 / 200.0f));
      { disp_sprite3d3( v47, v48, v49, v53, (f32)((f32)v44 / 200.0f), v45, v24, v25, v26, v27, v46); return 0; }
    }
    return result;
  }
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      v5 = t->at<s16>(40);
      v6 = 0;
      v7 = 32;
      do
      {
        if ( mem<s16>(a2) == v5 )
        {
          v8 = v6;
          goto LABEL_24;
        }
        v9 = v6 + 1;
        if ( at<s16>(a2, 20) == v5 )
        {
          v8 = v9;
          goto LABEL_24;
        }
        v10 = v9 + 1;
        if ( at<s16>(a2, 40) == v5 )
        {
          v8 = v10;
          goto LABEL_24;
        }
        v11 = v10 + 1;
        if ( at<s16>(a2, 60) == v5 )
        {
          v8 = v11;
          goto LABEL_24;
        }
        v12 = v11 + 1;
        if ( at<s16>(a2, 80) == v5 )
        {
          v8 = v12;
          goto LABEL_24;
        }
        v13 = v12 + 1;
        if ( at<s16>(a2, 100) == v5 )
        {
          v8 = v13;
          goto LABEL_24;
        }
        v14 = v13 + 1;
        if ( at<s16>(a2, 120) == v5 )
        {
          v8 = v14;
          goto LABEL_24;
        }
        v15 = v14 + 1;
        if ( at<s16>(a2, 140) == v5 )
        {
          v8 = v15;
          goto LABEL_24;
        }
        v6 = v15 + 1;
        a2 += 160;
        --v7;
      }
      while ( v7 );
      v8 = -1;
LABEL_24:
      t->at<u16>(496) = P(v8);
      if ( (t->at<u16>(42) & 4) == 0 )
        set_seq2(P(mem<u32>(&v2[20 * t->at<s16>(496) + 8])), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    goto LABEL_41;
  }
  if ( (t->at<u16>(42) & 4) == 0 )
    do_seq2(P(&t->at<u8>(260)));
  if ( !t->at<u16>(266) || (v16 = t->at<u16>(42), (v16 & 4) != 0) )
  {
LABEL_37:
    result = t->at<u32>(80);
    if ( result )
    {
      t->at<u32>(80) = P(result - 1);
    }
    else if ( t->at<u16>(278) != 100 )
    {
      t->at<f32>(44) = t->at<f32>(44) + t->at<f32>(464);
      t->at<f32>(48) = t->at<f32>(48) + t->at<f32>(460);
      t->at<f32>(52) = t->at<f32>(52) + t->at<f32>(456);
      t->at<f32>(464) = t->at<f32>(464) + t->at<f32>(452);
      t->at<f32>(460) = t->at<f32>(460) + t->at<f32>(448);
      t->at<f32>(456) = t->at<f32>(456) + t->at<f32>(444);
    }
    goto LABEL_41;
  }
  v17 = t->at<u32>(192);
  if ( v17 >> 31 == 1 )
  {
    t->at<u16>(268) = P(v17 - 1);
    t->at<u16>(266) = 0;
    do_seq2(P(&t->at<u8>(260)));
    goto LABEL_37;
  }
  v18 = P(t->at<u32>(196));
  if ( v18 && (v16 & 0x20) != 0 )
    mem<u32>(v18) = 0;
  { kill_task(P(t)); return 0; }
}

// 80176738 sp3d_type03_move__FP7task_stP9ESET_WORK
s32 sp3d_type03_move(task_st* t, u8* a2) {
    alignas(8) u8 frame_[80] = {};  // original stack layout
    f32& v32 = *reinterpret_cast<f32*>(frame_ + 8);
    f32& v33 = *reinterpret_cast<f32*>(frame_ + 12);
    f32& v34 = *reinterpret_cast<f32*>(frame_ + 16);
    f64& v35 = *reinterpret_cast<f64*>(frame_ + 24);
    s32& v37 = *reinterpret_cast<s32*>(frame_ + 36);
    f64& v38 = *reinterpret_cast<f64*>(frame_ + 40);
    s64& v39 = *reinterpret_cast<s64*>(frame_ + 48);
    u8* v2 = nullptr;
    s32 result = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s16 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s16 v16 = 0;
    u32 v17 = 0;
    u32* v18 = nullptr;
    u8* v19 = nullptr;
    u32 v20 = 0;
    s32 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    u8* v25 = nullptr;
    s32 v26 = 0;
    s32 v27 = 0;
    s32 v28 = 0;
    f64 v29 = 0;
    f64 v30 = 0;
    s16 v31 = 0;

  v2 = P(a2);
  result = (s32)&g_frameCount;
  if ( g_pauseCount && (t->at<u16>(42) & 0x80) == 0 )
  {
LABEL_49:
    if ( t->at<u8>(24) )
    {
      v19 = P(&v2[20 * t->at<s16>(496)]);
      if ( mem<s32>(gc<u8>(0x802A9458) + 4 * (10 * at<s16>(v19, 2) + 7)) == 18 )
      {
        v20 = (u8)((u8)((s32)((u8)(at<u32>(v19, 4)) * ((100 - static_cast<u8>(t->at<u16>(278))))) / 100) * (s16)(100 - t->at<u16>(210)) / 100) | at<u32>(v19, 4) & 0xFFFFFF00;
      }
      else
      {
        v21 = at<u32>(v19, 4);
        v22 = (s16)(100 - t->at<u16>(278));
        v23 = (u8)((s32)((u8)(v21) * (v22)) / 100) | (u16)((u8)(((s32)((u64)(1374389535LL * byte2(v21) * v22) >> 32) >> 5) + ((s32)((u64)(1374389535LL * byte2(v21) * v22) >> 32) >> 5 < 0)) << 8) | ((u8)((s32)((u8)(hibyte(v21)) * ((100 - static_cast<u8>(t->at<u16>(278))))) / 100) << 24) | ((byte1(v21) * v22 / 100) << 16) & 0xFF0000;
        v24 = (s16)(100 - t->at<u16>(210));
        v20 = (u8)((s32)((u8)(v23) * (v24)) / 100) | (u16)((u8)(((s32)((u64)(1374389535LL * byte2(v23) * v24) >> 32) >> 5) + ((s32)((u64)(1374389535LL * byte2(v23) * v24) >> 32) >> 5 < 0)) << 8) | ((u8)((s32)((u8)(hibyte(v23)) * ((100 - static_cast<u8>(t->at<u16>(210))))) / 100) << 24) | ((byte1(v23) * v24 / 100) << 16) & 0xFF0000;
      }
      if ( (t->at<u16>(42) & 2) != 0 )
        v25 = P(&t->at<u8>(136));
      else
        v25 = P(t->at<u32>(184));
      unit_matrix(P(&t->at<u8>(88)));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
      scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
      mul_matrix(P(v25), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
      v32 = 0.0f;
      v33 = 0.0f;
      v34 = 0.0f;
      rot_trans_vect(P((u8*)&v32), P((u8*)&v32), P(&t->at<u8>(88)));
      v26 = t->at<s16>(272);
      v27 = t->at<s16>(274);
      v35 = t->at<s16>(300) ^ 0x80000000;
      v28 = t->at<s16>(496);
      v38 = v26 ^ 0x80000000;
      v29 = t->at<f32>(60);
      v39 = (u32)(v27 ^ 0x80000000);
      v30 = t->at<f32>(56);
      v28 = set_loword(v28, mem<u16>(&v2[20 * v28 + 2]));
      v31 = t->at<u16>(318);
      v37 = (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v35)) ^ 0x80000000)) / 10.0f)) / 360.0);
      { disp_sprite3d2( v32, v33, v34, 0, v37, v28, v31, (f32)((f32)v30 * (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v38)) ^ 0x80000000)) * (f32)v29) / 100.0f)), (f32)((f32)v30 * (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v39)) ^ 0x80000000)) * (f32)v29) / 100.0f)), v20); return 0; }
    }
    return result;
  }
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      v5 = t->at<s16>(40);
      v6 = 0;
      v7 = 32;
      do
      {
        if ( mem<s16>(a2) == v5 )
        {
          v8 = v6;
          goto LABEL_24;
        }
        v9 = v6 + 1;
        if ( at<s16>(a2, 20) == v5 )
        {
          v8 = v9;
          goto LABEL_24;
        }
        v10 = v9 + 1;
        if ( at<s16>(a2, 40) == v5 )
        {
          v8 = v10;
          goto LABEL_24;
        }
        v11 = v10 + 1;
        if ( at<s16>(a2, 60) == v5 )
        {
          v8 = v11;
          goto LABEL_24;
        }
        v12 = v11 + 1;
        if ( at<s16>(a2, 80) == v5 )
        {
          v8 = v12;
          goto LABEL_24;
        }
        v13 = v12 + 1;
        if ( at<s16>(a2, 100) == v5 )
        {
          v8 = v13;
          goto LABEL_24;
        }
        v14 = v13 + 1;
        if ( at<s16>(a2, 120) == v5 )
        {
          v8 = v14;
          goto LABEL_24;
        }
        v15 = v14 + 1;
        if ( at<s16>(a2, 140) == v5 )
        {
          v8 = v15;
          goto LABEL_24;
        }
        v6 = v15 + 1;
        a2 += 160;
        --v7;
      }
      while ( v7 );
      v8 = -1;
LABEL_24:
      t->at<u16>(496) = P(v8);
      if ( (t->at<u16>(42) & 4) == 0 )
        set_seq2(P(mem<u32>(&v2[20 * t->at<s16>(496) + 8])), P(&t->at<u8>(260)));
      if ( (t->at<u16>(42) & 8) == 0 )
        set_seq2(P(mem<u32>(&v2[20 * t->at<s16>(496) + 12])), P(&t->at<u8>(284)));
      if ( (t->at<u16>(42) & 0x10) == 0 )
        set_seq(P(mem<u32>(&v2[20 * t->at<s16>(496) + 16])), P(&t->at<u8>(308)));
      ++t->at<u8>(24);
    }
    goto LABEL_49;
  }
  if ( (t->at<u16>(42) & 4) == 0 )
    do_seq2(P(&t->at<u8>(260)));
  if ( (t->at<u16>(42) & 8) == 0 )
    do_seq2(P(&t->at<u8>(284)));
  if ( (t->at<u16>(42) & 0x10) == 0 )
    do_seq(P(&t->at<u8>(308)));
  if ( !t->at<u16>(266) || (v16 = t->at<u16>(42), (v16 & 4) != 0) )
  {
LABEL_45:
    result = t->at<u32>(80);
    if ( result )
    {
      t->at<u32>(80) = P(result - 1);
    }
    else if ( t->at<u16>(278) != 100 )
    {
      t->at<f32>(44) = t->at<f32>(44) + t->at<f32>(488);
      t->at<f32>(48) = t->at<f32>(48) + t->at<f32>(484);
      t->at<f32>(52) = t->at<f32>(52) + t->at<f32>(480);
      t->at<f32>(488) = t->at<f32>(488) + t->at<f32>(476);
      t->at<f32>(484) = t->at<f32>(484) + t->at<f32>(472);
      t->at<f32>(480) = t->at<f32>(480) + t->at<f32>(468);
    }
    goto LABEL_49;
  }
  v17 = t->at<u32>(192);
  if ( v17 >> 31 == 1 )
  {
    t->at<u16>(268) = P(v17 - 1);
    t->at<u16>(266) = 0;
    do_seq2(P(&t->at<u8>(260)));
    { const u32 mw_ = static_cast<u32>(P((u16)(t->at<u32>(192) - 1))); t->at<u16>(290) = static_cast<u16>(mw_ >> 16); t->at<u16>(292) = static_cast<u16>(mw_ >> 0); }
    do_seq2(P(&t->at<u8>(284)));
    goto LABEL_45;
  }
  v18 = P(t->at<u32>(196));
  if ( v18 && (v16 & 0x20) != 0 )
    mem<u32>(v18) = 0;
  { kill_task(P(t)); return 0; }
}

// 80176D8C sp3d_type01_move__FP7task_stP9ESET_WORK
s32 sp3d_type01_move(task_st* t, u8* a2) {
    alignas(8) u8 frame_[80] = {};  // original stack layout
    f32& v47 = *reinterpret_cast<f32*>(frame_ + 8);
    f32& v48 = *reinterpret_cast<f32*>(frame_ + 12);
    f32& v49 = *reinterpret_cast<f32*>(frame_ + 16);
    f64& v50 = *reinterpret_cast<f64*>(frame_ + 24);
    s64& v51 = *reinterpret_cast<s64*>(frame_ + 32);
    s32& v53 = *reinterpret_cast<s32*>(frame_ + 44);
    u8* v2 = nullptr;
    s32 result = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s16 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s16 v16 = 0;
    u32 v17 = 0;
    u32* v18 = nullptr;
    s16 v19 = 0;
    s32 v20 = 0;
    s16 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    u32 v24 = 0;
    u32 v25 = 0;
    u32 v26 = 0;
    u32 v27 = 0;
    s16 v28 = 0;
    u32 v29 = 0;
    s32 v30 = 0;
    s32 v31 = 0;
    u32 v32 = 0;
    u32 v33 = 0;
    u32 v34 = 0;
    s32 v35 = 0;
    s32 v36 = 0;
    u32 v37 = 0;
    s16 v38 = 0;
    s32 v39 = 0;
    u32 v40 = 0;
    s32 v41 = 0;
    u8* v42 = nullptr;
    u32 v43 = 0;
    f64 v44 = 0;
    f64 v45 = 0;
    s32 v46 = 0;

  v2 = P(a2);
  result = (s32)&g_frameCount;
  if ( g_pauseCount && (t->at<u16>(42) & 0x80) == 0 )
    goto LABEL_37;
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      v5 = t->at<s16>(40);
      v6 = 0;
      v7 = 32;
      do
      {
        if ( mem<s16>(a2) == v5 )
        {
          v8 = v6;
          goto LABEL_24;
        }
        v9 = v6 + 1;
        if ( at<s16>(a2, 20) == v5 )
        {
          v8 = v9;
          goto LABEL_24;
        }
        v10 = v9 + 1;
        if ( at<s16>(a2, 40) == v5 )
        {
          v8 = v10;
          goto LABEL_24;
        }
        v11 = v10 + 1;
        if ( at<s16>(a2, 60) == v5 )
        {
          v8 = v11;
          goto LABEL_24;
        }
        v12 = v11 + 1;
        if ( at<s16>(a2, 80) == v5 )
        {
          v8 = v12;
          goto LABEL_24;
        }
        v13 = v12 + 1;
        if ( at<s16>(a2, 100) == v5 )
        {
          v8 = v13;
          goto LABEL_24;
        }
        v14 = v13 + 1;
        if ( at<s16>(a2, 120) == v5 )
        {
          v8 = v14;
          goto LABEL_24;
        }
        v15 = v14 + 1;
        if ( at<s16>(a2, 140) == v5 )
        {
          v8 = v15;
          goto LABEL_24;
        }
        v6 = v15 + 1;
        a2 += 160;
        --v7;
      }
      while ( v7 );
      v8 = -1;
LABEL_24:
      t->at<u16>(496) = P(v8);
      if ( (t->at<u16>(42) & 4) == 0 )
        set_seq2(P(mem<u32>(&v2[20 * t->at<s16>(496) + 8])), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    goto LABEL_37;
  }
  if ( (t->at<u16>(42) & 4) == 0 )
    do_seq2(P(&t->at<u8>(260)));
  if ( !t->at<u16>(266) || (v16 = t->at<u16>(42), (v16 & 4) != 0) )
  {
LABEL_37:
    if ( t->at<u8>(24) )
    {
      if ( t->at<u32>(484) == 18 )
      {
        v19 = t->at<u16>(274);
        v20 = (s32)((u64)(1374389535LL * (u8)t->at<u32>(480) * (s16)(100 - v19)) >> 32) >> 5;
        v19 = set_lobyte(v19, 100 - v19);
        v21 = t->at<u16>(210);
        v22 = (s32)((u64)(1374389535LL * (u8)(v20 + (v20 < 0)) * (s16)(100 - v21)) >> 32) >> 5;
        v23 = (s16)(100 - v21);
        v24 = (u8)(v22 + (v22 < 0)) | (u16)((u8)byte2(t->at<u32>(480)) << 8) | t->at<u32>(480) & 0xFFFF0000;
        v25 = (u8)((s32)((u8)((s32)((u8)(t->at<u32>(476)) * (v19)) / 100) * (v23)) / 100) | t->at<u32>(476) & 0xFFFFFF00;
        v26 = (u8)((u8)((s32)((u8)(t->at<u32>(472)) * (v19)) / 100) * v23 / 100) | (u16)((u8)byte2(t->at<u32>(472)) << 8) | t->at<u32>(472) & 0xFFFF0000;
        v27 = (u8)((u8)((s32)((u8)(t->at<u32>(468)) * (v19)) / 100) * v23 / 100) | (u16)((u8)byte2(t->at<u32>(468)) << 8) | t->at<u32>(468) & 0xFFFF0000;
      }
      else
      {
        v28 = t->at<u16>(274);
        v29 = t->at<u32>(480);
        v30 = (s16)(100 - v28);
        v32 = (u8)((s32)((u8)(v29) * ((100 - v28))) / 100) | (u16)((u8)((s32)((u8)(byte2(v29)) * ((100 - v28))) / 100) << 8) | ((u8)(((s32)((u64)(1374389535LL * (s32)(hibyte(v29) * v30)) >> 32) >> 5) + ((s32)((u64)(1374389535LL * (s32)(hibyte(v29) * v30)) >> 32) >> 5 < 0)) << 24) | ((byte1(v29) * v30 / 100) << 16) & 0xFF0000;
        v31 = v30;
        v33 = t->at<u32>(472);
        v35 = (u8)((s32)((u8)(t->at<u32>(476)) * (v31)) / 100) | (u16)((u8)((s32)((u8)(byte2(t->at<u32>(476))) * (v31)) / 100) << 8) | ((u8)((s32)((u8)(hibyte(t->at<u32>(476))) * (v31)) / 100) << 24) | ((u8)((s32)((u8)(hiword(t->at<u32>(476))) * (v31)) / 100) << 16) & 0xFF0000;
        v34 = t->at<u32>(468);
        v36 = (u64)(1374389535LL * byte2(v33) * v30) >> 32;
        v37 = (u8)((s32)((u8)(v33) * (v31)) / 100) | (u16)((u8)((v36 >> 5) + (v36 >> 5 < 0)) << 8) | (((s32)(hibyte(v33) * v31) / 100) << 24) | ((byte1(v33) * v31 / 100) << 16) & 0xFF0000;
        v38 = t->at<u16>(210);
        v39 = (s16)(100 - v38);
        v40 = (u8)((s32)((u8)(v34) * (v31)) / 100) | (u16)((u8)((s32)((u8)(byte2(v34)) * (v31)) / 100) << 8) | ((u8)(((s32)((u64)(1374389535LL * (s32)(hibyte(v34) * v31)) >> 32) >> 5) + ((s32)((u64)(1374389535LL * (s32)(hibyte(v34) * v31)) >> 32) >> 5 < 0)) << 24) | ((u8)(((s32)((u64)(1374389535LL * byte1(v34) * v31) >> 32) >> 5) + ((s32)((u64)(1374389535LL * byte1(v34) * v31) >> 32) >> 5 < 0)) << 16) & 0xFF0000;
        v41 = v39;
        v24 = (u8)((s32)((u8)(v32) * (v39)) / 100) | ((byte2(v32) * v39 / 100) << 8) & 0xFF00 | ((u8)(((s32)((u64)(1374389535LL * (s32)(hibyte(v32) * v39)) >> 32) >> 5) + ((s32)((u64)(1374389535LL * (s32)(hibyte(v32) * v39)) >> 32) >> 5 < 0)) << 24) | ((byte1(v32) * v39 / 100) << 16) & 0xFF0000;
        v25 = (u8)(((s32)((u64)(1374389535LL * (u8)v35 * v41) >> 32) >> 5) + ((s32)((u64)(1374389535LL * (u8)v35 * v41) >> 32) >> 5 < 0)) | ((byte2(v35) * v41 / 100) << 8) & 0xFF00 | ((u8)((s32)((u8)(hibyte(v35)) * ((100 - v38))) / 100) << 24) | ((byte1(v35) * v41 / 100) << 16) & 0xFF0000;
        v26 = (u8)((u8)v37 * v41 / 100) | (u16)((u8)(((s32)((u64)(1374389535LL * byte2(v37) * v41) >> 32) >> 5) + ((s32)((u64)(1374389535LL * byte2(v37) * v41) >> 32) >> 5 < 0)) << 8) | (((s32)(hibyte(v37) * v41) / 100) << 24) | ((byte1(v37) * v41 / 100) << 16) & 0xFF0000;
        v27 = (u8)((s32)((u8)(v40) * (v41)) / 100) | (u16)((u8)(((s32)((u64)(1374389535LL * byte2(v40) * v41) >> 32) >> 5) + ((s32)((u64)(1374389535LL * byte2(v40) * v41) >> 32) >> 5 < 0)) << 8) | (((s32)(hibyte(v40) * v41) / 100) << 24) | ((byte1(v40) * v41 / 100) << 16) & 0xFF0000;
      }
      if ( (t->at<u16>(42) & 2) != 0 )
        v42 = P(&t->at<u8>(136));
      else
        v42 = P(t->at<u32>(184));
      unit_matrix(P(&t->at<u8>(88)));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
      scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
      mul_matrix(P(v42), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
      v47 = 0.0f;
      v48 = 0.0f;
      v49 = 0.0f;
      rot_trans_vect(P((u8*)&v47), P((u8*)&v47), P(&t->at<u8>(88)));
      v43 = t->at<s16>(214) ^ 0x80000000;
      v50 = t->at<s16>(272) ^ 0x80000000;
      v44 = (f32)(t->at<f32>(56) * (f32)((f32)((f64)(s32)(((u32)(s64)(v50)) ^ 0x80000000)) * t->at<f32>(60)));
      v51 = (u32)(v43);
      v45 = t->at<f32>(488);
      v46 = t->at<u32>(484);
      v53 = (s32)(f32)((f32)((f64)(s32)(((u32)(s64)(v51)) ^ 0x80000000)) * (f32)((f32)v44 / 200.0f));
      { disp_sprite3d3( v47, v48, v49, v53, (f32)((f32)v44 / 200.0f), v45, v24, v25, v26, v27, v46); return 0; }
    }
    return result;
  }
  v17 = t->at<u32>(192);
  if ( v17 >> 31 == 1 )
  {
    t->at<u16>(268) = P(v17 - 1);
    t->at<u16>(266) = 0;
    do_seq2(P(&t->at<u8>(260)));
    goto LABEL_37;
  }
  v18 = P(t->at<u32>(196));
  if ( v18 && (v16 & 0x20) != 0 )
    mem<u32>(v18) = 0;
  { kill_task(P(t)); return 0; }
}

// 80177668 sp3d_type00_move__FP7task_stP9ESET_WORK
s32 sp3d_type00_move(task_st* t, u8* a2) {
    alignas(8) u8 frame_[80] = {};  // original stack layout
    f32& v32 = *reinterpret_cast<f32*>(frame_ + 8);
    f32& v33 = *reinterpret_cast<f32*>(frame_ + 12);
    f32& v34 = *reinterpret_cast<f32*>(frame_ + 16);
    f64& v35 = *reinterpret_cast<f64*>(frame_ + 24);
    s32& v37 = *reinterpret_cast<s32*>(frame_ + 36);
    f64& v38 = *reinterpret_cast<f64*>(frame_ + 40);
    s64& v39 = *reinterpret_cast<s64*>(frame_ + 48);
    u8* v2 = nullptr;
    s32 result = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s16 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s16 v16 = 0;
    u32 v17 = 0;
    u32* v18 = nullptr;
    u8* v19 = nullptr;
    u32 v20 = 0;
    s32 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    u8* v25 = nullptr;
    s32 v26 = 0;
    s32 v27 = 0;
    s32 v28 = 0;
    f64 v29 = 0;
    f64 v30 = 0;
    s16 v31 = 0;

  v2 = P(a2);
  result = (s32)&g_frameCount;
  if ( g_pauseCount && (t->at<u16>(42) & 0x80) == 0 )
    goto LABEL_37;
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      v5 = t->at<s16>(40);
      v6 = 0;
      v7 = 32;
      do
      {
        if ( mem<s16>(a2) == v5 )
        {
          v8 = v6;
          goto LABEL_24;
        }
        v9 = v6 + 1;
        if ( at<s16>(a2, 20) == v5 )
        {
          v8 = v9;
          goto LABEL_24;
        }
        v10 = v9 + 1;
        if ( at<s16>(a2, 40) == v5 )
        {
          v8 = v10;
          goto LABEL_24;
        }
        v11 = v10 + 1;
        if ( at<s16>(a2, 60) == v5 )
        {
          v8 = v11;
          goto LABEL_24;
        }
        v12 = v11 + 1;
        if ( at<s16>(a2, 80) == v5 )
        {
          v8 = v12;
          goto LABEL_24;
        }
        v13 = v12 + 1;
        if ( at<s16>(a2, 100) == v5 )
        {
          v8 = v13;
          goto LABEL_24;
        }
        v14 = v13 + 1;
        if ( at<s16>(a2, 120) == v5 )
        {
          v8 = v14;
          goto LABEL_24;
        }
        v15 = v14 + 1;
        if ( at<s16>(a2, 140) == v5 )
        {
          v8 = v15;
          goto LABEL_24;
        }
        v6 = v15 + 1;
        a2 += 160;
        --v7;
      }
      while ( v7 );
      v8 = -1;
LABEL_24:
      t->at<u16>(496) = P(v8);
      if ( (t->at<u16>(42) & 4) == 0 )
        set_seq(P(mem<u32>(&v2[20 * t->at<s16>(496) + 8])), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    goto LABEL_37;
  }
  if ( (t->at<u16>(42) & 4) == 0 )
    do_seq(P(&t->at<u8>(260)));
  if ( !t->at<u16>(266) || (v16 = t->at<u16>(42), (v16 & 4) != 0) )
  {
LABEL_37:
    if ( t->at<u8>(24) )
    {
      v19 = P(&v2[20 * t->at<s16>(496)]);
      if ( mem<s32>(gc<u8>(0x802A9458) + 4 * (10 * at<s16>(v19, 2) + 7)) == 18 )
      {
        v20 = (u8)((u8)((s32)((u8)(at<u32>(v19, 4)) * ((100 - static_cast<u8>(t->at<u16>(278))))) / 100) * (s16)(100 - t->at<u16>(210)) / 100) | at<u32>(v19, 4) & 0xFFFFFF00;
      }
      else
      {
        v21 = at<u32>(v19, 4);
        v22 = (s16)(100 - t->at<u16>(278));
        v23 = (u8)((s32)((u8)(v21) * (v22)) / 100) | (u16)((u8)(((s32)((u64)(1374389535LL * byte2(v21) * v22) >> 32) >> 5) + ((s32)((u64)(1374389535LL * byte2(v21) * v22) >> 32) >> 5 < 0)) << 8) | ((u8)((s32)((u8)(hibyte(v21)) * ((100 - static_cast<u8>(t->at<u16>(278))))) / 100) << 24) | ((byte1(v21) * v22 / 100) << 16) & 0xFF0000;
        v24 = (s16)(100 - t->at<u16>(210));
        v20 = (u8)((s32)((u8)(v23) * (v24)) / 100) | (u16)((u8)(((s32)((u64)(1374389535LL * byte2(v23) * v24) >> 32) >> 5) + ((s32)((u64)(1374389535LL * byte2(v23) * v24) >> 32) >> 5 < 0)) << 8) | ((u8)((s32)((u8)(hibyte(v23)) * ((100 - static_cast<u8>(t->at<u16>(210))))) / 100) << 24) | ((byte1(v23) * v24 / 100) << 16) & 0xFF0000;
      }
      if ( (t->at<u16>(42) & 2) != 0 )
        v25 = P(&t->at<u8>(136));
      else
        v25 = P(t->at<u32>(184));
      unit_matrix(P(&t->at<u8>(88)));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
      scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
      mul_matrix(P(v25), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
      v32 = 0.0f;
      v33 = 0.0f;
      v34 = 0.0f;
      rot_trans_vect(P((u8*)&v32), P((u8*)&v32), P(&t->at<u8>(88)));
      v26 = t->at<s16>(272);
      v27 = t->at<s16>(274);
      v35 = t->at<s16>(276) ^ 0x80000000;
      v28 = t->at<s16>(496);
      v38 = v26 ^ 0x80000000;
      v29 = t->at<f32>(60);
      v39 = (u32)(v27 ^ 0x80000000);
      v30 = t->at<f32>(56);
      v28 = set_loword(v28, mem<u16>(&v2[20 * v28 + 2]));
      v31 = t->at<u16>(270);
      v37 = (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v35)) ^ 0x80000000)) / 10.0f)) / 360.0);
      { disp_sprite3d2( v32, v33, v34, 0, v37, v28, v31, (f32)((f32)v30 * (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v38)) ^ 0x80000000)) * (f32)v29) / 100.0f)), (f32)((f32)v30 * (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v39)) ^ 0x80000000)) * (f32)v29) / 100.0f)), v20); return 0; }
    }
    return result;
  }
  v17 = t->at<u32>(192);
  if ( v17 >> 31 == 1 )
  {
    t->at<u16>(268) = P(v17 - 1);
    t->at<u16>(266) = 0;
    do_seq2(P(&t->at<u8>(260)));
    goto LABEL_37;
  }
  v18 = P(t->at<u32>(196));
  if ( v18 && (v16 & 0x20) != 0 )
    mem<u32>(v18) = 0;
  { kill_task(P(t)); return 0; }
}

// 80177BA4 mdl_type05_move__FP7task_stP9ESET_WORK
s32 mdl_type05_move(task_st* t, u8* a2) {
    s32 result = 0;
    u8* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s16 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s16 v16 = 0;
    u32 v17 = 0;
    u32* v18 = nullptr;
    s32 v19 = 0;
    s16 v20 = 0;
    s16 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    u32 v24 = 0;
    u32 v25 = 0;
    s32 v26 = 0;
    s32 v27 = 0;
    s32 v28 = 0;
    s32 v29 = 0;
    u8* v30 = nullptr;
    s32 v31 = 0;
    s16 v32 = 0;
    s32* v33 = nullptr;
    u16* v34 = nullptr;
    u16* v35 = nullptr;
    f64 v36 = 0;
    f64 v37 = 0;
    s32 v38 = 0;
    s32 v39 = 0;
    f64 v40 = 0;
    f64 v41 = 0;
    f64 v42 = 0;
    f64 v43 = 0;
    f64 v44 = 0;
    f64 v45 = 0;
    f64 v46 = 0;
    f64 v47 = 0;
    f64 v48 = 0;

  result = (s32)&g_frameCount;
  v4 = P(a2);
  if ( g_pauseCount && (t->at<u16>(42) & 0x80) == 0 )
  {
LABEL_52:
    if ( t->at<u8>(24) )
    {
      v20 = 0;
      v21 = t->at<u16>(318);
      v22 = 20 * t->at<s16>(496);
      if ( (v21 & 0xFF00) != 0 )
        v20 = hibyte(v21);
      if ( mem<s32>(gc<u8>(0x80376280) + 4 * (6 * mem<s16>(&v4[v22 + 2]) + 3 + 6 * v20)) == 18 )
      {
        v23 = mem<u32>(&v4[v22 + 4]);
        v24 = (u8)((s32)((u8)(v23) * ((100 - static_cast<u8>(t->at<u16>(278))))) / 100) | v23 & 0xFFFFFF00;
        v25 = (u8)((u8)((s32)((u8)(v23) * ((100 - static_cast<u8>(t->at<u16>(278))))) / 100) * (s16)(100 - t->at<u16>(210)) / 100) | v24 & 0xFF00 | v24 & 0xFF000000 | v23 & 0xFF0000;
      }
      else
      {
        v26 = mem<u32>(&v4[v22 + 4]);
        v27 = (s16)(100 - t->at<u16>(278));
        v28 = (u8)((s32)((u8)(v26) * ((100 - static_cast<u8>(t->at<u16>(278))))) / 100) | (u16)((u8)(((s32)((u64)(1374389535LL * byte2(v26) * v27) >> 32) >> 5) + ((s32)((u64)(1374389535LL * byte2(v26) * v27) >> 32) >> 5 < 0)) << 8) | ((u8)((s32)((u8)(hibyte(v26)) * ((100 - static_cast<u8>(t->at<u16>(278))))) / 100) << 24) | ((byte1(v26) * v27 / 100) << 16) & 0xFF0000;
        v29 = (s16)(100 - t->at<u16>(210));
        v25 = (u8)((s32)((u8)(v28) * (v29)) / 100) | (u16)((u8)(((s32)((u64)(1374389535LL * byte2(v28) * v29) >> 32) >> 5) + ((s32)((u64)(1374389535LL * byte2(v28) * v29) >> 32) >> 5 < 0)) << 8) | ((u8)((s32)((u8)(hibyte(v28)) * ((100 - static_cast<u8>(t->at<u16>(210))))) / 100) << 24) | ((byte1(v28) * v29 / 100) << 16) & 0xFF0000;
      }
      if ( (t->at<u16>(42) & 2) != 0 )
        v30 = P(&t->at<u8>(136));
      else
        v30 = P(t->at<u32>(184));
      unit_matrix(P(&t->at<u8>(88)));
      v42 = t->at<s16>(272) ^ 0x80000000;
      scale_matrix( (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v42)) ^ 0x80000000)) * t->at<f32>(60)) / 100.0f), (f32)((f32)((f32)((f64)(s32)(t->at<s16>(274))) * t->at<f32>(60)) / 100.0f), (f32)((f32)((f32)((f64)(s32)(t->at<s16>(276))) * t->at<f32>(60)) / 100.0f), P(&t->at<u8>(88)));
      v43 = t->at<s16>(296) ^ 0x80000000;
      rot_x_matrix( (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v43)) ^ 0x80000000)) / 10.0f)) / 360.0), P(&t->at<u8>(88)));
      v44 = t->at<s16>(298) ^ 0x80000000;
      rot_y_matrix( (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v44)) ^ 0x80000000)) / 10.0f)) / 360.0), P(&t->at<u8>(88)));
      v46 = t->at<s16>(300) ^ 0x80000000;
      rot_z_matrix( (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v46)) ^ 0x80000000)) / 10.0f)) / 360.0), P(&t->at<u8>(88)));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
      scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
      mul_matrix(P(v30), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
      v31 = t->at<s16>(318);
      result = (s32)&v4[20 * t->at<s16>(496)];
      if ( v31 != -1 )
      {
        v32 = 0;
        if ( (v31 & 0xFF00) != 0 )
        {
          v32 = byte2(v31);
          v31 = set_loword(v31, (u8)t->at<u16>(318));
        }
        v33 = P((gc<u8>(0x80376280) + 4 * (6 * mem<s16>(result + 2) + 6 * v32)));
        v34 = P((u16*)mem<s32>(v33 + (4)));
        if ( v34 )
        {
          v35 = P((v34 + (2 * (s16)v31)));
          v36 = (f32)((f32)((f64)(u32)(mem<u16>(v35 + (2)))) / (f32)((f64)(u32)(mem<u16>(v34))));
          v37 = (f32)((f32)((f64)(u32)(mem<u16>(v35 + (3)))) / (f32)((f64)(u32)(mem<u16>(v34 + (1)))));
        }
        else
        {
          v38 = mem<s16>(reinterpret_cast<u8*>(v33) + 8);
          v48 = v38 ^ 0x80000000;
          v47 = ((s16)v31 % v38) ^ 0x80000000;
          v45 = ((s16)v31 / v38) ^ 0x80000000;
          v36 = (f32)((f32)(1.0f / (f32)((f64)(s32)(((u32)(s64)(v48)) ^ 0x80000000))) * (f32)((f64)(s32)(((u32)(s64)(v47)) ^ 0x80000000)));
          v37 = (f32)((f32)(1.0f / (f32)((f64)(s32)(mem<s16>(reinterpret_cast<u8*>(v33) + 10)))) * (f32)((f64)(s32)(((u32)(s64)(v45)) ^ 0x80000000)));
        }
        v39 = mem<s32>(v33 + (3));
        v40 = (f32)((f32)v36 + t->at<f32>(64));
        v41 = (f32)((f32)v37 + t->at<f32>(68));
        if ( v39 < 0 )
        {
          if ( v39 == -120 )
          {
            v39 = -20;
          }
          else if ( g_dispMode < 2 )
          {
            v39 = -v39;
          }
        }
        { disp_mdl2(P(&t->at<u8>(88)), mem<u64>(v33), v25, 3, v39, 0, v40, v41, t->at<u16>(212)); return 0; }
      }
    }
    return result;
  }
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      v5 = t->at<s16>(40);
      v6 = 0;
      v7 = 32;
      do
      {
        if ( mem<s16>(a2) == v5 )
        {
          v8 = v6;
          goto LABEL_24;
        }
        v9 = v6 + 1;
        if ( at<s16>(a2, 20) == v5 )
        {
          v8 = v9;
          goto LABEL_24;
        }
        v10 = v9 + 1;
        if ( at<s16>(a2, 40) == v5 )
        {
          v8 = v10;
          goto LABEL_24;
        }
        v11 = v10 + 1;
        if ( at<s16>(a2, 60) == v5 )
        {
          v8 = v11;
          goto LABEL_24;
        }
        v12 = v11 + 1;
        if ( at<s16>(a2, 80) == v5 )
        {
          v8 = v12;
          goto LABEL_24;
        }
        v13 = v12 + 1;
        if ( at<s16>(a2, 100) == v5 )
        {
          v8 = v13;
          goto LABEL_24;
        }
        v14 = v13 + 1;
        if ( at<s16>(a2, 120) == v5 )
        {
          v8 = v14;
          goto LABEL_24;
        }
        v15 = v14 + 1;
        if ( at<s16>(a2, 140) == v5 )
        {
          v8 = v15;
          goto LABEL_24;
        }
        v6 = v15 + 1;
        a2 += 160;
        --v7;
      }
      while ( v7 );
      v8 = -1;
LABEL_24:
      t->at<u16>(496) = P(v8);
      if ( (t->at<u16>(42) & 4) == 0 )
        set_seq2(P(mem<u32>(&v4[20 * t->at<s16>(496) + 8])), P(&t->at<u8>(260)));
      if ( (t->at<u16>(42) & 8) == 0 )
        set_seq2(P(mem<u32>(&v4[20 * t->at<s16>(496) + 12])), P(&t->at<u8>(284)));
      if ( (t->at<u16>(42) & 0x10) == 0 )
        set_seq(P(mem<u32>(&v4[20 * t->at<s16>(496) + 16])), P(&t->at<u8>(308)));
      ++t->at<u8>(24);
    }
    goto LABEL_52;
  }
  if ( (t->at<u16>(42) & 4) == 0 )
    do_seq2(P(&t->at<u8>(260)));
  if ( (t->at<u16>(42) & 8) == 0 )
    do_seq2(P(&t->at<u8>(284)));
  if ( (t->at<u16>(42) & 0x10) == 0 )
    do_seq(P(&t->at<u8>(308)));
  if ( !t->at<u16>(266) || (v16 = t->at<u16>(42), (v16 & 4) != 0) )
  {
LABEL_45:
    v19 = t->at<u32>(80);
    if ( v19 )
    {
      t->at<u32>(80) = P(v19 - 1);
    }
    else if ( t->at<u16>(278) != 100 )
    {
      t->at<f32>(44) = t->at<f32>(44) + t->at<f32>(488);
      t->at<f32>(48) = t->at<f32>(48) + t->at<f32>(484);
      t->at<f32>(52) = t->at<f32>(52) + t->at<f32>(480);
      t->at<f32>(488) = t->at<f32>(488) + t->at<f32>(476);
      t->at<f32>(484) = t->at<f32>(484) + t->at<f32>(472);
      t->at<f32>(480) = t->at<f32>(480) + t->at<f32>(468);
    }
    result = t->at<u32>(84);
    if ( result )
    {
      t->at<u32>(84) = P(result - 1);
    }
    else
    {
      t->at<f32>(64) = t->at<f32>(64) + t->at<f32>(72);
      t->at<f32>(68) = t->at<f32>(68) + t->at<f32>(76);
    }
    goto LABEL_52;
  }
  v17 = t->at<u32>(192);
  if ( v17 >> 31 == 1 )
  {
    t->at<u16>(268) = P(v17 - 1);
    t->at<u16>(266) = 0;
    do_seq2(P(&t->at<u8>(260)));
    { const u32 mw_ = static_cast<u32>(P((u16)(t->at<u32>(192) - 1))); t->at<u16>(290) = static_cast<u16>(mw_ >> 16); t->at<u16>(292) = static_cast<u16>(mw_ >> 0); }
    do_seq2(P(&t->at<u8>(284)));
    goto LABEL_45;
  }
  v18 = P(t->at<u32>(196));
  if ( v18 && (v16 & 0x20) != 0 )
    mem<u32>(v18) = 0;
  { kill_task(P(t)); return 0; }
}

// 80178484 mdl_type04_move__FP7task_stP9ESET_WORK
s32 mdl_type04_move(task_st* t, u8* a2) {
    u8* v2 = nullptr;
    s32 result = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s16 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s16 v16 = 0;
    u32 v17 = 0;
    u32* v18 = nullptr;
    s16 v19 = 0;
    s32 v20 = 0;
    s16 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    u32 v24 = 0;
    u32 v25 = 0;
    u32 v26 = 0;
    u32 v27 = 0;
    s16 v28 = 0;
    u32 v29 = 0;
    s32 v30 = 0;
    s32 v31 = 0;
    u32 v32 = 0;
    u32 v33 = 0;
    u32 v34 = 0;
    s32 v35 = 0;
    s32 v36 = 0;
    u32 v37 = 0;
    s16 v38 = 0;
    s32 v39 = 0;
    u32 v40 = 0;
    s32 v41 = 0;
    u8* v42 = nullptr;
    f64 v43 = 0;
    f64 v44 = 0;
    f64 v45 = 0;

  v2 = P(a2);
  result = (s32)&g_frameCount;
  if ( g_pauseCount && (t->at<u16>(42) & 0x80) == 0 )
    goto LABEL_37;
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      v5 = t->at<s16>(40);
      v6 = 0;
      v7 = 32;
      do
      {
        if ( mem<s16>(a2) == v5 )
        {
          v8 = v6;
          goto LABEL_24;
        }
        v9 = v6 + 1;
        if ( at<s16>(a2, 20) == v5 )
        {
          v8 = v9;
          goto LABEL_24;
        }
        v10 = v9 + 1;
        if ( at<s16>(a2, 40) == v5 )
        {
          v8 = v10;
          goto LABEL_24;
        }
        v11 = v10 + 1;
        if ( at<s16>(a2, 60) == v5 )
        {
          v8 = v11;
          goto LABEL_24;
        }
        v12 = v11 + 1;
        if ( at<s16>(a2, 80) == v5 )
        {
          v8 = v12;
          goto LABEL_24;
        }
        v13 = v12 + 1;
        if ( at<s16>(a2, 100) == v5 )
        {
          v8 = v13;
          goto LABEL_24;
        }
        v14 = v13 + 1;
        if ( at<s16>(a2, 120) == v5 )
        {
          v8 = v14;
          goto LABEL_24;
        }
        v15 = v14 + 1;
        if ( at<s16>(a2, 140) == v5 )
        {
          v8 = v15;
          goto LABEL_24;
        }
        v6 = v15 + 1;
        a2 += 160;
        --v7;
      }
      while ( v7 );
      v8 = -1;
LABEL_24:
      t->at<u16>(496) = P(v8);
      if ( (t->at<u16>(42) & 4) == 0 )
        set_seq2(P(mem<u32>(&v2[20 * t->at<s16>(496) + 8])), P(&t->at<u8>(260)));
      t->at<f32>(60) = 0.5f * t->at<f32>(60);
      ++t->at<u8>(24);
    }
    goto LABEL_37;
  }
  if ( (t->at<u16>(42) & 4) == 0 )
    do_seq2(P(&t->at<u8>(260)));
  if ( !t->at<u16>(266) || (v16 = t->at<u16>(42), (v16 & 4) != 0) )
  {
LABEL_37:
    if ( t->at<u8>(24) )
    {
      if ( t->at<u32>(484) == 18 )
      {
        v19 = t->at<u16>(274);
        v20 = (s32)((u64)(1374389535LL * (u8)t->at<u32>(480) * (s16)(100 - v19)) >> 32) >> 5;
        v19 = set_lobyte(v19, 100 - v19);
        v21 = t->at<u16>(210);
        v22 = (s32)((u64)(1374389535LL * (u8)(v20 + (v20 < 0)) * (s16)(100 - v21)) >> 32) >> 5;
        v23 = (s16)(100 - v21);
        v24 = (u8)(v22 + (v22 < 0)) | (u16)((u8)byte2(t->at<u32>(480)) << 8) | t->at<u32>(480) & 0xFFFF0000;
        v25 = (u8)((s32)((u8)((s32)((u8)(t->at<u32>(476)) * (v19)) / 100) * (v23)) / 100) | t->at<u32>(476) & 0xFFFFFF00;
        v26 = (u8)((u8)((s32)((u8)(t->at<u32>(472)) * (v19)) / 100) * v23 / 100) | (u16)((u8)byte2(t->at<u32>(472)) << 8) | t->at<u32>(472) & 0xFFFF0000;
        v27 = (u8)((u8)((s32)((u8)(t->at<u32>(468)) * (v19)) / 100) * v23 / 100) | (u16)((u8)byte2(t->at<u32>(468)) << 8) | t->at<u32>(468) & 0xFFFF0000;
      }
      else
      {
        v28 = t->at<u16>(274);
        v29 = t->at<u32>(480);
        v30 = (s16)(100 - v28);
        v32 = (u8)((s32)((u8)(v29) * ((100 - v28))) / 100) | (u16)((u8)((s32)((u8)(byte2(v29)) * ((100 - v28))) / 100) << 8) | ((u8)(((s32)((u64)(1374389535LL * (s32)(hibyte(v29) * v30)) >> 32) >> 5) + ((s32)((u64)(1374389535LL * (s32)(hibyte(v29) * v30)) >> 32) >> 5 < 0)) << 24) | ((byte1(v29) * v30 / 100) << 16) & 0xFF0000;
        v31 = v30;
        v33 = t->at<u32>(472);
        v35 = (u8)((s32)((u8)(t->at<u32>(476)) * (v31)) / 100) | (u16)((u8)((s32)((u8)(byte2(t->at<u32>(476))) * (v31)) / 100) << 8) | ((u8)((s32)((u8)(hibyte(t->at<u32>(476))) * (v31)) / 100) << 24) | ((u8)((s32)((u8)(hiword(t->at<u32>(476))) * (v31)) / 100) << 16) & 0xFF0000;
        v34 = t->at<u32>(468);
        v36 = (u64)(1374389535LL * byte2(v33) * v30) >> 32;
        v37 = (u8)((s32)((u8)(v33) * (v31)) / 100) | (u16)((u8)((v36 >> 5) + (v36 >> 5 < 0)) << 8) | (((s32)(hibyte(v33) * v31) / 100) << 24) | ((byte1(v33) * v31 / 100) << 16) & 0xFF0000;
        v38 = t->at<u16>(210);
        v39 = (s16)(100 - v38);
        v40 = (u8)((s32)((u8)(v34) * (v31)) / 100) | (u16)((u8)((s32)((u8)(byte2(v34)) * (v31)) / 100) << 8) | ((u8)(((s32)((u64)(1374389535LL * (s32)(hibyte(v34) * v31)) >> 32) >> 5) + ((s32)((u64)(1374389535LL * (s32)(hibyte(v34) * v31)) >> 32) >> 5 < 0)) << 24) | ((u8)(((s32)((u64)(1374389535LL * byte1(v34) * v31) >> 32) >> 5) + ((s32)((u64)(1374389535LL * byte1(v34) * v31) >> 32) >> 5 < 0)) << 16) & 0xFF0000;
        v41 = v39;
        v24 = (u8)((s32)((u8)(v32) * (v39)) / 100) | ((byte2(v32) * v39 / 100) << 8) & 0xFF00 | ((u8)(((s32)((u64)(1374389535LL * (s32)(hibyte(v32) * v39)) >> 32) >> 5) + ((s32)((u64)(1374389535LL * (s32)(hibyte(v32) * v39)) >> 32) >> 5 < 0)) << 24) | ((byte1(v32) * v39 / 100) << 16) & 0xFF0000;
        v25 = (u8)(((s32)((u64)(1374389535LL * (u8)v35 * v41) >> 32) >> 5) + ((s32)((u64)(1374389535LL * (u8)v35 * v41) >> 32) >> 5 < 0)) | ((byte2(v35) * v41 / 100) << 8) & 0xFF00 | ((u8)((s32)((u8)(hibyte(v35)) * ((100 - v38))) / 100) << 24) | ((byte1(v35) * v41 / 100) << 16) & 0xFF0000;
        v26 = (u8)((u8)v37 * v41 / 100) | (u16)((u8)(((s32)((u64)(1374389535LL * byte2(v37) * v41) >> 32) >> 5) + ((s32)((u64)(1374389535LL * byte2(v37) * v41) >> 32) >> 5 < 0)) << 8) | (((s32)(hibyte(v37) * v41) / 100) << 24) | ((byte1(v37) * v41 / 100) << 16) & 0xFF0000;
        v27 = (u8)((s32)((u8)(v40) * (v41)) / 100) | (u16)((u8)(((s32)((u64)(1374389535LL * byte2(v40) * v41) >> 32) >> 5) + ((s32)((u64)(1374389535LL * byte2(v40) * v41) >> 32) >> 5 < 0)) << 8) | (((s32)(hibyte(v40) * v41) / 100) << 24) | ((byte1(v40) * v41 / 100) << 16) & 0xFF0000;
      }
      if ( (t->at<u16>(42) & 2) != 0 )
        v42 = P(&t->at<u8>(136));
      else
        v42 = P(t->at<u32>(184));
      unit_matrix(P(&t->at<u8>(88)));
      v43 = t->at<s16>(276) ^ 0x80000000;
      rot_x_matrix( (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v43)) ^ 0x80000000)) / 10.0f)) / 360.0), P(&t->at<u8>(88)));
      v44 = t->at<s16>(278) ^ 0x80000000;
      rot_y_matrix( (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v44)) ^ 0x80000000)) / 10.0f)) / 360.0), P(&t->at<u8>(88)));
      v45 = t->at<s16>(272) ^ 0x80000000;
      scale_matrix( (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v45)) ^ 0x80000000)) * t->at<f32>(60)) / 100.0f), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v45)) ^ 0x80000000)) * t->at<f32>(60)) / 100.0f), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v45)) ^ 0x80000000)) * t->at<f32>(60)) / 100.0f), P(&t->at<u8>(88)));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
      scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
      mul_matrix(P(v42), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
      { disp_free_circle( P(&t->at<u8>(88)), t->at<f32>(488), v24, v25, v26, v27, P(t->at<u32>(484))); return 0; }
    }
    return result;
  }
  v17 = t->at<u32>(192);
  if ( v17 >> 31 == 1 )
  {
    t->at<u16>(268) = P(v17 - 1);
    t->at<u16>(266) = 0;
    do_seq2(P(&t->at<u8>(260)));
    goto LABEL_37;
  }
  v18 = P(t->at<u32>(196));
  if ( v18 && (v16 & 0x20) != 0 )
    mem<u32>(v18) = 0;
  { kill_task(P(t)); return 0; }
}

// 80178DC0 mdl_type03_move__FP7task_stP9ESET_WORK
s32 mdl_type03_move(task_st* t, u8* a2) {
    alignas(8) u8 frame_[128] = {};  // original stack layout
    f32& v63 = *reinterpret_cast<f32*>(frame_ + 16);
    f32& v64 = *reinterpret_cast<f32*>(frame_ + 20);
    f32& v65 = *reinterpret_cast<f32*>(frame_ + 24);
    f64& v66 = *reinterpret_cast<f64*>(frame_ + 32);
    s64& v67 = *reinterpret_cast<s64*>(frame_ + 40);
    s64& v68 = *reinterpret_cast<s64*>(frame_ + 48);
    f64& v69 = *reinterpret_cast<f64*>(frame_ + 56);
    s32& v71 = *reinterpret_cast<s32*>(frame_ + 68);
    s64& v72 = *reinterpret_cast<s64*>(frame_ + 72);
    s64& v73 = *reinterpret_cast<s64*>(frame_ + 80);
    s64& v74 = *reinterpret_cast<s64*>(frame_ + 88);
    s64& v75 = *reinterpret_cast<s64*>(frame_ + 96);
    s32 result = 0;
    u8* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s16 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s16 v16 = 0;
    u32 v17 = 0;
    u32* v18 = nullptr;
    s16 v19 = 0;
    s16 v20 = 0;
    s32 v21 = 0;
    s32 v22 = 0;
    u32 v23 = 0;
    u32 v24 = 0;
    s32 v25 = 0;
    s32 v26 = 0;
    s32 v27 = 0;
    s32 v28 = 0;
    s16 v29 = 0;
    u8* v30 = nullptr;
    s32 v31 = 0;
    u32 v32 = 0;
    f64 v33 = 0;
    s32 v34 = 0;
    s32 v35 = 0;
    s32 v36 = 0;
    s32 v37 = 0;
    s16 a9 = 0;
    f64 v39 = 0;
    f64 v40 = 0;
    s16 v41 = 0;
    s32* v42 = nullptr;
    u16* v43 = nullptr;
    u16* v44 = nullptr;
    u32 v45 = 0;
    u32 v46 = 0;
    u32 v47 = 0;
    f64 v48 = 0;
    f64 v49 = 0;
    s32 v50 = 0;
    u32 v51 = 0;
    s32 v52 = 0;
    f64 v53 = 0;
    f64 v54 = 0;
    f64 v55 = 0;
    f64 v56 = 0;
    s32 v57 = 0;
    u32 v58 = 0;
    f64 v59 = 0;
    s32 v60 = 0;
    s32 v61 = 0;
    s32 v62 = 0;

  result = (s32)&g_frameCount;
  v4 = P(a2);
  if ( g_pauseCount && (t->at<u16>(42) & 0x80) == 0 )
  {
LABEL_48:
    if ( t->at<u8>(24) )
    {
      v19 = 0;
      v20 = t->at<u16>(318);
      v21 = 20 * t->at<s16>(496);
      if ( (v20 & 0xFF00) != 0 )
        v19 = hibyte(v20);
      if ( mem<s32>(gc<u8>(0x80376280) + 4 * (6 * mem<s16>(&v4[v21 + 2]) + 3 + 6 * v19)) == 18 )
      {
        v22 = mem<u32>(&v4[v21 + 4]);
        v23 = (u8)((s32)((u8)(v22) * ((100 - static_cast<u8>(t->at<u16>(278))))) / 100) | v22 & 0xFFFFFF00;
        v24 = (u8)((u8)((s32)((u8)(v22) * ((100 - static_cast<u8>(t->at<u16>(278))))) / 100) * (s16)(100 - t->at<u16>(210)) / 100) | v23 & 0xFF00 | v23 & 0xFF000000 | v22 & 0xFF0000;
      }
      else
      {
        v25 = mem<u32>(&v4[v21 + 4]);
        v26 = (s16)(100 - t->at<u16>(278));
        v27 = (u8)((s32)((u8)(v25) * ((100 - static_cast<u8>(t->at<u16>(278))))) / 100) | (u16)((u8)(((s32)((u64)(1374389535LL * byte2(v25) * v26) >> 32) >> 5) + ((s32)((u64)(1374389535LL * byte2(v25) * v26) >> 32) >> 5 < 0)) << 8) | ((u8)((s32)((u8)(hibyte(v25)) * ((100 - static_cast<u8>(t->at<u16>(278))))) / 100) << 24) | ((byte1(v25) * v26 / 100) << 16) & 0xFF0000;
        v28 = (s16)(100 - t->at<u16>(210));
        v24 = (u8)((s32)((u8)(v27) * (v28)) / 100) | (u16)((u8)(((s32)((u64)(1374389535LL * byte2(v27) * v28) >> 32) >> 5) + ((s32)((u64)(1374389535LL * byte2(v27) * v28) >> 32) >> 5 < 0)) << 8) | ((u8)((s32)((u8)(hibyte(v27)) * ((100 - static_cast<u8>(t->at<u16>(210))))) / 100) << 24) | ((byte1(v27) * v28 / 100) << 16) & 0xFF0000;
      }
      v29 = t->at<u16>(42);
      if ( (v29 & 2) != 0 )
        v30 = P(&t->at<u8>(136));
      else
        v30 = P(t->at<u32>(184));
      if ( (v29 & 1) != 0 )
      {
        v55 = t->at<f32>(52);
        v56 = t->at<f32>(48);
        v63 = t->at<f32>(44);
        v64 = v56;
        v65 = v55;
        unit_matrix(P(&t->at<u8>(88)));
        scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
        mul_matrix(P(v30), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
        rot_trans_vect(P((u8*)&v63), P((u8*)&v63), P(&t->at<u8>(88)));
        unit_matrix(P(&t->at<u8>(88)));
        v57 = t->at<s16>(276);
        v58 = t->at<s16>(274) ^ 0x80000000;
        v75 = t->at<s16>(272) ^ 0x80000000;
        v59 = t->at<f32>(60);
        v74 = (u32)(v58);
        v73 = (u32)(v57 ^ 0x80000000);
        scale_matrix( (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v75)) ^ 0x80000000)) * (f32)v59) / 100.0f), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v74)) ^ 0x80000000)) * (f32)v59) / 100.0f), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v73)) ^ 0x80000000)) * (f32)v59) / 100.0f), P(&t->at<u8>(88)));
        v60 = t->at<s16>(296);
        v72 = v60 ^ 0x80000000;
        v71 = (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v72)) ^ 0x80000000)) / 10.0f)) / 360.0);
        rot_x_matrix(v71, P(&t->at<u8>(88)));
        v61 = t->at<s16>(298);
        v69 = v61 ^ 0x80000000;
        v68 = (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v69)) ^ 0x80000000)) / 10.0f)) / 360.0);
        rot_y_matrix(v68, P(&t->at<u8>(88)));
        v62 = t->at<s16>(300);
        v67 = v62 ^ 0x80000000;
        v66 = (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v67)) ^ 0x80000000)) / 10.0f)) / 360.0);
        rot_z_matrix((s16)(u16)(s64)(v66), P(&t->at<u8>(88)));
        scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
        trans_matrix(v63, v64, v65, P(&t->at<u8>(88)));
        return disp_mdl2_custom2( P(&t->at<u8>(88)), mem<u16>(&v4[20 * t->at<s16>(496) + 2]), t->at<u16>(318), v24, 3, t->at<f32>(64), t->at<f32>(68), t->at<u16>(212));
      }
      else
      {
        unit_matrix(P(&t->at<u8>(88)));
        v31 = t->at<s16>(276);
        v32 = t->at<s16>(274) ^ 0x80000000;
        v66 = t->at<s16>(272) ^ 0x80000000;
        v33 = t->at<f32>(60);
        v67 = (u32)(v32);
        v68 = (u32)(v31 ^ 0x80000000);
        scale_matrix( (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v66)) ^ 0x80000000)) * (f32)v33) / 100.0f), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v67)) ^ 0x80000000)) * (f32)v33) / 100.0f), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v68)) ^ 0x80000000)) * (f32)v33) / 100.0f), P(&t->at<u8>(88)));
        v34 = t->at<s16>(296);
        v69 = v34 ^ 0x80000000;
        v71 = (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v69)) ^ 0x80000000)) / 10.0f)) / 360.0);
        rot_x_matrix(v71, P(&t->at<u8>(88)));
        v35 = t->at<s16>(298);
        v72 = v35 ^ 0x80000000;
        v73 = (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v72)) ^ 0x80000000)) / 10.0f)) / 360.0);
        rot_y_matrix(v73, P(&t->at<u8>(88)));
        v36 = t->at<s16>(300);
        v74 = v36 ^ 0x80000000;
        v75 = (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v74)) ^ 0x80000000)) / 10.0f)) / 360.0);
        rot_z_matrix(v75, P(&t->at<u8>(88)));
        trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
        scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
        mul_matrix(P(v30), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
        v37 = t->at<s16>(318);
        a9 = t->at<u16>(212);
        v39 = t->at<f32>(68);
        v40 = t->at<f32>(64);
        result = (s32)&v4[20 * t->at<s16>(496)];
        if ( v37 != -1 )
        {
          v41 = 0;
          if ( (v37 & 0xFF00) != 0 )
          {
            v41 = byte2(v37);
            v37 = set_loword(v37, (u8)t->at<u16>(318));
          }
          v42 = P((gc<u8>(0x80376280) + 4 * (6 * mem<s16>(result + 2) + 6 * v41)));
          v43 = P((u16*)mem<s32>(v42 + (4)));
          if ( v43 )
          {
            v44 = P((v43 + (2 * (s16)v37)));
            v45 = mem<u16>(v43 + (1));
            v46 = mem<u16>(v44 + (2));
            v47 = mem<u16>(v44 + (3));
            v74 = (u32)(mem<u16>(v43));
            v75 = (u32)(v46);
            v73 = (u32)(v47);
            v48 = (f32)((f32)((f64)(u32)((u32)(s64)(v75))) / (f32)((f64)(u32)((u32)(s64)(v74))));
            v72 = (u32)(v45);
            v49 = (f32)((f32)((f64)(u32)((u32)(s64)(v73))) / (f32)((f64)(u32)((u32)(s64)(v72))));
          }
          else
          {
            v50 = mem<s16>(reinterpret_cast<u8*>(v42) + 8);
            v51 = mem<s16>(reinterpret_cast<u8*>(v42) + 10) ^ 0x80000000;
            v75 = v50 ^ 0x80000000;
            v73 = (u32)(v51);
            v74 = ((s16)v37 % v50) ^ 0x80000000;
            v72 = ((s16)v37 / v50) ^ 0x80000000;
            v48 = (f32)((f32)(1.0f / (f32)((f64)(s32)(((u32)(s64)(v75)) ^ 0x80000000))) * (f32)((f64)(s32)(((u32)(s64)(v74)) ^ 0x80000000)));
            v49 = (f32)((f32)(1.0f / (f32)((f64)(s32)(((u32)(s64)(v73)) ^ 0x80000000))) * (f32)((f64)(s32)(((u32)(s64)(v72)) ^ 0x80000000)));
          }
          v52 = mem<s32>(v42 + (3));
          v53 = (f32)((f32)v48 + (f32)v40);
          v54 = (f32)((f32)v49 + (f32)v39);
          if ( v52 < 0 )
          {
            if ( v52 == -120 )
            {
              v52 = -20;
            }
            else if ( g_dispMode < 2 )
            {
              v52 = -v52;
            }
          }
          { disp_mdl2(P(&t->at<u8>(88)), mem<u64>(v42), v24, 3, v52, 0, v53, v54, a9); return 0; }
        }
      }
    }
    return result;
  }
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      v5 = t->at<s16>(40);
      v6 = 0;
      v7 = 32;
      do
      {
        if ( mem<s16>(a2) == v5 )
        {
          v8 = v6;
          goto LABEL_24;
        }
        v9 = v6 + 1;
        if ( at<s16>(a2, 20) == v5 )
        {
          v8 = v9;
          goto LABEL_24;
        }
        v10 = v9 + 1;
        if ( at<s16>(a2, 40) == v5 )
        {
          v8 = v10;
          goto LABEL_24;
        }
        v11 = v10 + 1;
        if ( at<s16>(a2, 60) == v5 )
        {
          v8 = v11;
          goto LABEL_24;
        }
        v12 = v11 + 1;
        if ( at<s16>(a2, 80) == v5 )
        {
          v8 = v12;
          goto LABEL_24;
        }
        v13 = v12 + 1;
        if ( at<s16>(a2, 100) == v5 )
        {
          v8 = v13;
          goto LABEL_24;
        }
        v14 = v13 + 1;
        if ( at<s16>(a2, 120) == v5 )
        {
          v8 = v14;
          goto LABEL_24;
        }
        v15 = v14 + 1;
        if ( at<s16>(a2, 140) == v5 )
        {
          v8 = v15;
          goto LABEL_24;
        }
        v6 = v15 + 1;
        a2 += 160;
        --v7;
      }
      while ( v7 );
      v8 = -1;
LABEL_24:
      t->at<u16>(496) = P(v8);
      if ( (t->at<u16>(42) & 4) == 0 )
        set_seq2(P(mem<u32>(&v4[20 * t->at<s16>(496) + 8])), P(&t->at<u8>(260)));
      if ( (t->at<u16>(42) & 8) == 0 )
        set_seq2(P(mem<u32>(&v4[20 * t->at<s16>(496) + 12])), P(&t->at<u8>(284)));
      if ( (t->at<u16>(42) & 0x10) == 0 )
        set_seq(P(mem<u32>(&v4[20 * t->at<s16>(496) + 16])), P(&t->at<u8>(308)));
      ++t->at<u8>(24);
    }
    goto LABEL_48;
  }
  if ( (t->at<u16>(42) & 4) == 0 )
    do_seq2(P(&t->at<u8>(260)));
  if ( (t->at<u16>(42) & 8) == 0 )
    do_seq2(P(&t->at<u8>(284)));
  if ( (t->at<u16>(42) & 0x10) == 0 )
    do_seq(P(&t->at<u8>(308)));
  if ( !t->at<u16>(266) || (v16 = t->at<u16>(42), (v16 & 4) != 0) )
  {
LABEL_45:
    result = t->at<u32>(84);
    if ( result )
    {
      t->at<u32>(84) = P(result - 1);
    }
    else
    {
      t->at<f32>(64) = t->at<f32>(64) + t->at<f32>(72);
      t->at<f32>(68) = t->at<f32>(68) + t->at<f32>(76);
    }
    goto LABEL_48;
  }
  v17 = t->at<u32>(192);
  if ( v17 >> 31 == 1 )
  {
    t->at<u16>(268) = P(v17 - 1);
    t->at<u16>(266) = 0;
    do_seq2(P(&t->at<u8>(260)));
    { const u32 mw_ = static_cast<u32>(P((u16)(t->at<u32>(192) - 1))); t->at<u16>(290) = static_cast<u16>(mw_ >> 16); t->at<u16>(292) = static_cast<u16>(mw_ >> 0); }
    do_seq2(P(&t->at<u8>(284)));
    goto LABEL_45;
  }
  v18 = P(t->at<u32>(196));
  if ( v18 && (v16 & 0x20) != 0 )
    mem<u32>(v18) = 0;
  { kill_task(P(t)); return 0; }
}

// 80179838 mdl_type02_move__FP7task_stP9ESET_WORK
s32 mdl_type02_move(task_st* t, u8* a2) {
    alignas(8) u8 frame_[80] = {};  // original stack layout
    f32& v51 = *reinterpret_cast<f32*>(frame_ + 16);
    f32& v52 = *reinterpret_cast<f32*>(frame_ + 20);
    f32& v53 = *reinterpret_cast<f32*>(frame_ + 24);
    s64& v54 = *reinterpret_cast<s64*>(frame_ + 32);
    s64& v55 = *reinterpret_cast<s64*>(frame_ + 40);
    s64& v56 = *reinterpret_cast<s64*>(frame_ + 48);
    s64& v57 = *reinterpret_cast<s64*>(frame_ + 56);
    u8* v2 = nullptr;
    s32 result = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s16 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s16 v16 = 0;
    u32 v17 = 0;
    u32* v18 = nullptr;
    s16 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;
    s32 v22 = 0;
    u32 v23 = 0;
    u8* v24 = nullptr;
    s32 v25 = 0;
    u32 v26 = 0;
    f64 v27 = 0;
    s32 v28 = 0;
    s16 a9 = 0;
    f64 v30 = 0;
    f64 v31 = 0;
    s16 v32 = 0;
    s32* v33 = nullptr;
    u16* v34 = nullptr;
    u16* v35 = nullptr;
    u32 v36 = 0;
    u32 v37 = 0;
    u32 v38 = 0;
    f64 v39 = 0;
    f64 v40 = 0;
    s32 v41 = 0;
    u32 v42 = 0;
    s32 v43 = 0;
    f64 v44 = 0;
    f64 v45 = 0;
    f64 v46 = 0;
    f64 v47 = 0;
    s32 v48 = 0;
    u32 v49 = 0;
    f64 v50 = 0;

  v2 = P(a2);
  result = (s32)&g_frameCount;
  if ( g_pauseCount && (t->at<u16>(42) & 0x80) == 0 )
  {
LABEL_44:
    if ( t->at<u8>(24) )
    {
      v19 = t->at<u16>(42);
      v20 = mem<u32>(&v2[20 * t->at<s16>(496) + 4]);
      v21 = (s16)(100 - t->at<u16>(278));
      v22 = (u8)((s32)((u8)(v20) * ((100 - static_cast<u8>(t->at<u16>(278))))) / 100) | (u16)((u8)(((s32)((u64)(1374389535LL * byte2(v20) * v21) >> 32) >> 5) + ((s32)((u64)(1374389535LL * byte2(v20) * v21) >> 32) >> 5 < 0)) << 8) | ((u8)((s32)((u8)(hibyte(v20)) * ((100 - static_cast<u8>(t->at<u16>(278))))) / 100) << 24) | ((byte1(v20) * v21 / 100) << 16) & 0xFF0000;
      v23 = (u8)((s32)((u8)(v22) * ((100 - static_cast<u8>(t->at<u16>(210))))) / 100) | (u16)((u8)(((s32)((u64)(1374389535LL * byte2(v22) * (s16)(100 - t->at<u16>(210))) >> 32) >> 5) + ((s32)((u64)(1374389535LL * byte2(v22) * (s16)(100 - t->at<u16>(210))) >> 32) >> 5 < 0)) << 8) | ((u8)((s32)((u8)(hibyte(v22)) * ((100 - static_cast<u8>(t->at<u16>(210))))) / 100) << 24) | ((byte1(v22) * (s16)(100 - t->at<u16>(210)) / 100) << 16) & 0xFF0000;
      if ( (v19 & 2) != 0 )
        v24 = P(&t->at<u8>(136));
      else
        v24 = P(t->at<u32>(184));
      if ( (v19 & 1) != 0 )
      {
        v46 = t->at<f32>(52);
        v47 = t->at<f32>(48);
        v51 = t->at<f32>(44);
        v52 = v47;
        v53 = v46;
        unit_matrix(P(&t->at<u8>(88)));
        scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
        mul_matrix(P(v24), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
        rot_trans_vect(P((u8*)&v51), P((u8*)&v51), P(&t->at<u8>(88)));
        unit_matrix(P(&t->at<u8>(88)));
        v48 = t->at<s16>(276);
        v49 = t->at<s16>(274) ^ 0x80000000;
        v57 = t->at<s16>(272) ^ 0x80000000;
        v50 = t->at<f32>(60);
        v56 = (u32)(v49);
        v55 = (u32)(v48 ^ 0x80000000);
        scale_matrix( (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v57)) ^ 0x80000000)) * (f32)v50) / 100.0f), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v56)) ^ 0x80000000)) * (f32)v50) / 100.0f), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v55)) ^ 0x80000000)) * (f32)v50) / 100.0f), P(&t->at<u8>(88)));
        scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
        trans_matrix(v51, v52, v53, P(&t->at<u8>(88)));
        return disp_mdl2_custom2( P(&t->at<u8>(88)), mem<u16>(&v2[20 * t->at<s16>(496) + 2]), t->at<u16>(294), v23, 3, t->at<f32>(64), t->at<f32>(68), t->at<u16>(212));
      }
      else
      {
        unit_matrix(P(&t->at<u8>(88)));
        v25 = t->at<s16>(276);
        v26 = t->at<s16>(274) ^ 0x80000000;
        v54 = t->at<s16>(272) ^ 0x80000000;
        v27 = t->at<f32>(60);
        v55 = (u32)(v26);
        v56 = (u32)(v25 ^ 0x80000000);
        scale_matrix( (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v54)) ^ 0x80000000)) * (f32)v27) / 100.0f), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v55)) ^ 0x80000000)) * (f32)v27) / 100.0f), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v56)) ^ 0x80000000)) * (f32)v27) / 100.0f), P(&t->at<u8>(88)));
        trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
        scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
        mul_matrix(P(v24), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
        v28 = t->at<s16>(294);
        a9 = t->at<u16>(212);
        v30 = t->at<f32>(68);
        v31 = t->at<f32>(64);
        result = (s32)&v2[20 * t->at<s16>(496)];
        if ( v28 != -1 )
        {
          v32 = 0;
          if ( (v28 & 0xFF00) != 0 )
          {
            v32 = byte2(v28);
            v28 = set_loword(v28, (u8)t->at<u16>(294));
          }
          v33 = P((gc<u8>(0x80376280) + 4 * (6 * mem<s16>(result + 2) + 6 * v32)));
          v34 = P((u16*)mem<s32>(v33 + (4)));
          if ( v34 )
          {
            v35 = P((v34 + (2 * (s16)v28)));
            v36 = mem<u16>(v34 + (1));
            v37 = mem<u16>(v35 + (2));
            v38 = mem<u16>(v35 + (3));
            v55 = (u32)(mem<u16>(v34));
            v56 = (u32)(v37);
            v54 = (u32)(v38);
            v39 = (f32)((f32)((f64)(u32)((u32)(s64)(v56))) / (f32)((f64)(u32)((u32)(s64)(v55))));
            v57 = (u32)(v36);
            v40 = (f32)((f32)((f64)(u32)((u32)(s64)(v54))) / (f32)((f64)(u32)((u32)(s64)(v57))));
          }
          else
          {
            v41 = mem<s16>(reinterpret_cast<u8*>(v33) + 8);
            v42 = mem<s16>(reinterpret_cast<u8*>(v33) + 10) ^ 0x80000000;
            v57 = v41 ^ 0x80000000;
            v55 = (u32)(v42);
            v56 = ((s16)v28 % v41) ^ 0x80000000;
            v54 = ((s16)v28 / v41) ^ 0x80000000;
            v39 = (f32)((f32)(1.0f / (f32)((f64)(s32)(((u32)(s64)(v57)) ^ 0x80000000))) * (f32)((f64)(s32)(((u32)(s64)(v56)) ^ 0x80000000)));
            v40 = (f32)((f32)(1.0f / (f32)((f64)(s32)(((u32)(s64)(v55)) ^ 0x80000000))) * (f32)((f64)(s32)(((u32)(s64)(v54)) ^ 0x80000000)));
          }
          v43 = mem<s32>(v33 + (3));
          v44 = (f32)((f32)v39 + (f32)v31);
          v45 = (f32)((f32)v40 + (f32)v30);
          if ( v43 < 0 )
          {
            if ( v43 == -120 )
            {
              v43 = -20;
            }
            else if ( g_dispMode < 2 )
            {
              v43 = -v43;
            }
          }
          { disp_mdl2(P(&t->at<u8>(88)), mem<u64>(v33), v23, 3, v43, 0, v44, v45, a9); return 0; }
        }
      }
    }
    return result;
  }
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      v5 = t->at<s16>(40);
      v6 = 0;
      v7 = 32;
      do
      {
        if ( mem<s16>(a2) == v5 )
        {
          v8 = v6;
          goto LABEL_24;
        }
        v9 = v6 + 1;
        if ( at<s16>(a2, 20) == v5 )
        {
          v8 = v9;
          goto LABEL_24;
        }
        v10 = v9 + 1;
        if ( at<s16>(a2, 40) == v5 )
        {
          v8 = v10;
          goto LABEL_24;
        }
        v11 = v10 + 1;
        if ( at<s16>(a2, 60) == v5 )
        {
          v8 = v11;
          goto LABEL_24;
        }
        v12 = v11 + 1;
        if ( at<s16>(a2, 80) == v5 )
        {
          v8 = v12;
          goto LABEL_24;
        }
        v13 = v12 + 1;
        if ( at<s16>(a2, 100) == v5 )
        {
          v8 = v13;
          goto LABEL_24;
        }
        v14 = v13 + 1;
        if ( at<s16>(a2, 120) == v5 )
        {
          v8 = v14;
          goto LABEL_24;
        }
        v15 = v14 + 1;
        if ( at<s16>(a2, 140) == v5 )
        {
          v8 = v15;
          goto LABEL_24;
        }
        v6 = v15 + 1;
        a2 += 160;
        --v7;
      }
      while ( v7 );
      v8 = -1;
LABEL_24:
      t->at<u16>(496) = P(v8);
      if ( (t->at<u16>(42) & 4) == 0 )
        set_seq2(P(mem<u32>(&v2[20 * t->at<s16>(496) + 8])), P(&t->at<u8>(260)));
      if ( (t->at<u16>(42) & 8) == 0 )
        set_seq(P(mem<u32>(&v2[20 * t->at<s16>(496) + 12])), P(&t->at<u8>(284)));
      ++t->at<u8>(24);
    }
    goto LABEL_44;
  }
  if ( (t->at<u16>(42) & 4) == 0 )
    do_seq2(P(&t->at<u8>(260)));
  if ( (t->at<u16>(42) & 8) == 0 )
    do_seq(P(&t->at<u8>(284)));
  if ( !t->at<u16>(266) || (v16 = t->at<u16>(42), (v16 & 4) != 0) )
  {
LABEL_41:
    result = t->at<u32>(84);
    if ( result )
    {
      t->at<u32>(84) = P(result - 1);
    }
    else
    {
      t->at<f32>(64) = t->at<f32>(64) + t->at<f32>(72);
      t->at<f32>(68) = t->at<f32>(68) + t->at<f32>(76);
    }
    goto LABEL_44;
  }
  v17 = t->at<u32>(192);
  if ( v17 >> 31 == 1 )
  {
    t->at<u16>(268) = P(v17 - 1);
    t->at<u16>(266) = 0;
    do_seq2(P(&t->at<u8>(260)));
    goto LABEL_41;
  }
  v18 = P(t->at<u32>(196));
  if ( v18 && (v16 & 0x20) != 0 )
    mem<u32>(v18) = 0;
  { kill_task(P(t)); return 0; }
}

// 80179FC4 mdl_type01_move__FP7task_stP9ESET_WORK
s32 mdl_type01_move(task_st* t, u8* a2) {
    alignas(8) u8 frame_[128] = {};  // original stack layout
    f32& v57 = *reinterpret_cast<f32*>(frame_ + 16);
    f32& v58 = *reinterpret_cast<f32*>(frame_ + 20);
    f32& v59 = *reinterpret_cast<f32*>(frame_ + 24);
    f64& v60 = *reinterpret_cast<f64*>(frame_ + 32);
    s64& v61 = *reinterpret_cast<s64*>(frame_ + 40);
    s64& v62 = *reinterpret_cast<s64*>(frame_ + 48);
    f64& v63 = *reinterpret_cast<f64*>(frame_ + 56);
    s32& v65 = *reinterpret_cast<s32*>(frame_ + 68);
    s64& v66 = *reinterpret_cast<s64*>(frame_ + 72);
    s64& v67 = *reinterpret_cast<s64*>(frame_ + 80);
    s64& v68 = *reinterpret_cast<s64*>(frame_ + 88);
    s64& v69 = *reinterpret_cast<s64*>(frame_ + 96);
    s32 result = 0;
    u8* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s16 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s16 v16 = 0;
    u32 v17 = 0;
    u32* v18 = nullptr;
    u8* v19 = nullptr;
    u32 v20 = 0;
    s32 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    s16 v25 = 0;
    u8* v26 = nullptr;
    s32 v27 = 0;
    u32 v28 = 0;
    f64 v29 = 0;
    s32 v30 = 0;
    s32 v31 = 0;
    s32 v32 = 0;
    s16 a9 = 0;
    f64 v34 = 0;
    f64 v35 = 0;
    s32* v36 = nullptr;
    u16* v37 = nullptr;
    u32 v38 = 0;
    u32 v39 = 0;
    u32 v40 = 0;
    u32 v41 = 0;
    f64 v42 = 0;
    f64 v43 = 0;
    s32 v44 = 0;
    u32 v45 = 0;
    s32 v46 = 0;
    f64 v47 = 0;
    f64 v48 = 0;
    f64 v49 = 0;
    f64 v50 = 0;
    s32 v51 = 0;
    u32 v52 = 0;
    f64 v53 = 0;
    s32 v54 = 0;
    s32 v55 = 0;
    s32 v56 = 0;

  result = (s32)&g_frameCount;
  v4 = P(a2);
  if ( g_pauseCount && (t->at<u16>(42) & 0x80) == 0 )
  {
LABEL_44:
    if ( t->at<u8>(24) )
    {
      v19 = P(&v4[20 * t->at<s16>(496)]);
      if ( mem<s32>(gc<u8>(0x80376280) + 4 * (6 * at<s16>(v19, 2) + 3)) == 18 )
      {
        v20 = (u8)((u8)((s32)((u8)(at<u32>(v19, 4)) * ((100 - static_cast<u8>(t->at<u16>(278))))) / 100) * (s16)(100 - t->at<u16>(210)) / 100) | at<u32>(v19, 4) & 0xFFFFFF00;
      }
      else
      {
        v21 = at<u32>(v19, 4);
        v22 = (s16)(100 - t->at<u16>(278));
        v23 = (u8)((s32)((u8)(v21) * (v22)) / 100) | (u16)((u8)(((s32)((u64)(1374389535LL * byte2(v21) * v22) >> 32) >> 5) + ((s32)((u64)(1374389535LL * byte2(v21) * v22) >> 32) >> 5 < 0)) << 8) | ((u8)((s32)((u8)(hibyte(v21)) * ((100 - static_cast<u8>(t->at<u16>(278))))) / 100) << 24) | ((byte1(v21) * v22 / 100) << 16) & 0xFF0000;
        v24 = (s16)(100 - t->at<u16>(210));
        v20 = (u8)((s32)((u8)(v23) * (v24)) / 100) | (u16)((u8)(((s32)((u64)(1374389535LL * byte2(v23) * v24) >> 32) >> 5) + ((s32)((u64)(1374389535LL * byte2(v23) * v24) >> 32) >> 5 < 0)) << 8) | ((u8)((s32)((u8)(hibyte(v23)) * ((100 - static_cast<u8>(t->at<u16>(210))))) / 100) << 24) | ((byte1(v23) * v24 / 100) << 16) & 0xFF0000;
      }
      v25 = t->at<u16>(42);
      if ( (v25 & 2) != 0 )
        v26 = P(&t->at<u8>(136));
      else
        v26 = P(t->at<u32>(184));
      if ( (v25 & 1) != 0 )
      {
        v49 = t->at<f32>(52);
        v50 = t->at<f32>(48);
        v57 = t->at<f32>(44);
        v58 = v50;
        v59 = v49;
        unit_matrix(P(&t->at<u8>(88)));
        scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
        mul_matrix(P(v26), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
        rot_trans_vect(P((u8*)&v57), P((u8*)&v57), P(&t->at<u8>(88)));
        unit_matrix(P(&t->at<u8>(88)));
        v51 = t->at<s16>(276);
        v52 = t->at<s16>(274) ^ 0x80000000;
        v69 = t->at<s16>(272) ^ 0x80000000;
        v53 = t->at<f32>(60);
        v68 = (u32)(v52);
        v67 = (u32)(v51 ^ 0x80000000);
        scale_matrix( (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v69)) ^ 0x80000000)) * (f32)v53) / 100.0f), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v68)) ^ 0x80000000)) * (f32)v53) / 100.0f), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v67)) ^ 0x80000000)) * (f32)v53) / 100.0f), P(&t->at<u8>(88)));
        v54 = t->at<s16>(296);
        v66 = v54 ^ 0x80000000;
        v65 = (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v66)) ^ 0x80000000)) / 10.0f)) / 360.0);
        rot_x_matrix(v65, P(&t->at<u8>(88)));
        v55 = t->at<s16>(298);
        v63 = v55 ^ 0x80000000;
        v62 = (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v63)) ^ 0x80000000)) / 10.0f)) / 360.0);
        rot_y_matrix(v62, P(&t->at<u8>(88)));
        v56 = t->at<s16>(300);
        v61 = v56 ^ 0x80000000;
        v60 = (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v61)) ^ 0x80000000)) / 10.0f)) / 360.0);
        rot_z_matrix((s16)(u16)(s64)(v60), P(&t->at<u8>(88)));
        scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
        trans_matrix(v57, v58, v59, P(&t->at<u8>(88)));
        return disp_mdl2_custom2( P(&t->at<u8>(88)), mem<u16>(&v4[20 * t->at<s16>(496) + 2]), 0, v20, 3, t->at<f32>(64), t->at<f32>(68), t->at<u16>(212));
      }
      else
      {
        unit_matrix(P(&t->at<u8>(88)));
        v27 = t->at<s16>(276);
        v28 = t->at<s16>(274) ^ 0x80000000;
        v60 = t->at<s16>(272) ^ 0x80000000;
        v29 = t->at<f32>(60);
        v61 = (u32)(v28);
        v62 = (u32)(v27 ^ 0x80000000);
        scale_matrix( (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v60)) ^ 0x80000000)) * (f32)v29) / 100.0f), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v61)) ^ 0x80000000)) * (f32)v29) / 100.0f), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v62)) ^ 0x80000000)) * (f32)v29) / 100.0f), P(&t->at<u8>(88)));
        v30 = t->at<s16>(296);
        v63 = v30 ^ 0x80000000;
        v65 = (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v63)) ^ 0x80000000)) / 10.0f)) / 360.0);
        rot_x_matrix(v65, P(&t->at<u8>(88)));
        v31 = t->at<s16>(298);
        v66 = v31 ^ 0x80000000;
        v67 = (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v66)) ^ 0x80000000)) / 10.0f)) / 360.0);
        rot_y_matrix(v67, P(&t->at<u8>(88)));
        v32 = t->at<s16>(300);
        v68 = v32 ^ 0x80000000;
        v69 = (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v68)) ^ 0x80000000)) / 10.0f)) / 360.0);
        rot_z_matrix(v69, P(&t->at<u8>(88)));
        trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
        scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
        mul_matrix(P(v26), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
        a9 = t->at<u16>(212);
        v34 = t->at<f32>(68);
        v35 = t->at<f32>(64);
        v36 = P((gc<u8>(0x80376280) + 4 * (6 * mem<s16>(&v4[20 * t->at<s16>(496) + 2]))));
        v37 = P((u16*)mem<s32>(v36 + (4)));
        if ( v37 )
        {
          v38 = mem<u16>(v37 + (2));
          v39 = mem<u16>(v37);
          v40 = mem<u16>(v37 + (3));
          v41 = mem<u16>(v37 + (1));
          v69 = (u32)(v38);
          v68 = (u32)(v39);
          v67 = (u32)(v40);
          v42 = (f32)((f32)((f64)(u32)((u32)(s64)(v69))) / (f32)((f64)(u32)((u32)(s64)(v68))));
          v66 = (u32)(v41);
          v43 = (f32)((f32)((f64)(u32)((u32)(s64)(v67))) / (f32)((f64)(u32)((u32)(s64)(v66))));
        }
        else
        {
          v44 = mem<s16>(reinterpret_cast<u8*>(v36) + 8);
          v45 = mem<s16>(reinterpret_cast<u8*>(v36) + 10) ^ 0x80000000;
          v69 = v44 ^ 0x80000000;
          v67 = (u32)(v45);
          v68 = -(0 / v44 * v44) ^ 0x80000000;
          v66 = (0 / v44) ^ 0x80000000;
          v42 = (f32)((f32)(1.0f / (f32)((f64)(s32)(((u32)(s64)(v69)) ^ 0x80000000))) * (f32)((f64)(s32)(((u32)(s64)(v68)) ^ 0x80000000)));
          v43 = (f32)((f32)(1.0f / (f32)((f64)(s32)(((u32)(s64)(v67)) ^ 0x80000000))) * (f32)((f64)(s32)(((u32)(s64)(v66)) ^ 0x80000000)));
        }
        v46 = mem<s32>(v36 + (3));
        v47 = (f32)((f32)v42 + (f32)v35);
        v48 = (f32)((f32)v43 + (f32)v34);
        if ( v46 < 0 )
        {
          if ( v46 == -120 )
          {
            v46 = -20;
          }
          else if ( g_dispMode < 2 )
          {
            v46 = -v46;
          }
        }
        { disp_mdl2(P(&t->at<u8>(88)), mem<u64>(v36), v20, 3, v46, 0, v47, v48, a9); return 0; }
      }
    }
    return result;
  }
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      v5 = t->at<s16>(40);
      v6 = 0;
      v7 = 32;
      do
      {
        if ( mem<s16>(a2) == v5 )
        {
          v8 = v6;
          goto LABEL_24;
        }
        v9 = v6 + 1;
        if ( at<s16>(a2, 20) == v5 )
        {
          v8 = v9;
          goto LABEL_24;
        }
        v10 = v9 + 1;
        if ( at<s16>(a2, 40) == v5 )
        {
          v8 = v10;
          goto LABEL_24;
        }
        v11 = v10 + 1;
        if ( at<s16>(a2, 60) == v5 )
        {
          v8 = v11;
          goto LABEL_24;
        }
        v12 = v11 + 1;
        if ( at<s16>(a2, 80) == v5 )
        {
          v8 = v12;
          goto LABEL_24;
        }
        v13 = v12 + 1;
        if ( at<s16>(a2, 100) == v5 )
        {
          v8 = v13;
          goto LABEL_24;
        }
        v14 = v13 + 1;
        if ( at<s16>(a2, 120) == v5 )
        {
          v8 = v14;
          goto LABEL_24;
        }
        v15 = v14 + 1;
        if ( at<s16>(a2, 140) == v5 )
        {
          v8 = v15;
          goto LABEL_24;
        }
        v6 = v15 + 1;
        a2 += 160;
        --v7;
      }
      while ( v7 );
      v8 = -1;
LABEL_24:
      t->at<u16>(496) = P(v8);
      if ( (t->at<u16>(42) & 4) == 0 )
        set_seq2(P(mem<u32>(&v4[20 * t->at<s16>(496) + 8])), P(&t->at<u8>(260)));
      if ( (t->at<u16>(42) & 8) == 0 )
        set_seq2(P(mem<u32>(&v4[20 * t->at<s16>(496) + 12])), P(&t->at<u8>(284)));
      ++t->at<u8>(24);
    }
    goto LABEL_44;
  }
  if ( (t->at<u16>(42) & 4) == 0 )
    do_seq2(P(&t->at<u8>(260)));
  if ( (t->at<u16>(42) & 8) == 0 )
    do_seq2(P(&t->at<u8>(284)));
  if ( !t->at<u16>(266) || (v16 = t->at<u16>(42), (v16 & 4) != 0) )
  {
LABEL_41:
    result = t->at<u32>(84);
    if ( result )
    {
      t->at<u32>(84) = P(result - 1);
    }
    else
    {
      t->at<f32>(64) = t->at<f32>(64) + t->at<f32>(72);
      t->at<f32>(68) = t->at<f32>(68) + t->at<f32>(76);
    }
    goto LABEL_44;
  }
  v17 = t->at<u32>(192);
  if ( v17 >> 31 == 1 )
  {
    t->at<u16>(268) = P(v17 - 1);
    t->at<u16>(266) = 0;
    do_seq2(P(&t->at<u8>(260)));
    { const u32 mw_ = static_cast<u32>(P((u16)(t->at<u32>(192) - 1))); t->at<u16>(290) = static_cast<u16>(mw_ >> 16); t->at<u16>(292) = static_cast<u16>(mw_ >> 0); }
    do_seq2(P(&t->at<u8>(284)));
    goto LABEL_41;
  }
  v18 = P(t->at<u32>(196));
  if ( v18 && (v16 & 0x20) != 0 )
    mem<u32>(v18) = 0;
  { kill_task(P(t)); return 0; }
}

// 8017A9A4 mdl_type00_move__FP7task_stP9ESET_WORK
s32 mdl_type00_move(task_st* t, u8* a2) {
    alignas(8) u8 frame_[80] = {};  // original stack layout
    f32& v51 = *reinterpret_cast<f32*>(frame_ + 16);
    f32& v52 = *reinterpret_cast<f32*>(frame_ + 20);
    f32& v53 = *reinterpret_cast<f32*>(frame_ + 24);
    s64& v54 = *reinterpret_cast<s64*>(frame_ + 32);
    s64& v55 = *reinterpret_cast<s64*>(frame_ + 40);
    s64& v56 = *reinterpret_cast<s64*>(frame_ + 48);
    s64& v57 = *reinterpret_cast<s64*>(frame_ + 56);
    u8* v2 = nullptr;
    s32 result = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s16 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s16 v16 = 0;
    u32 v17 = 0;
    u32* v18 = nullptr;
    u8* v19 = nullptr;
    u32 v20 = 0;
    s32 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    s16 v25 = 0;
    u8* v26 = nullptr;
    s32 v27 = 0;
    u32 v28 = 0;
    f64 v29 = 0;
    s16 a9 = 0;
    f64 v31 = 0;
    f64 v32 = 0;
    s32* v33 = nullptr;
    u16* v34 = nullptr;
    u32 v35 = 0;
    u32 v36 = 0;
    u32 v37 = 0;
    u32 v38 = 0;
    f64 v39 = 0;
    f64 v40 = 0;
    s32 v41 = 0;
    u32 v42 = 0;
    s32 v43 = 0;
    f64 v44 = 0;
    f64 v45 = 0;
    f64 v46 = 0;
    f64 v47 = 0;
    s32 v48 = 0;
    u32 v49 = 0;
    f64 v50 = 0;

  v2 = P(a2);
  result = (s32)&g_frameCount;
  if ( g_pauseCount && (t->at<u16>(42) & 0x80) == 0 )
  {
LABEL_40:
    if ( t->at<u8>(24) )
    {
      v19 = P(&v2[20 * t->at<s16>(496)]);
      if ( mem<s32>(gc<u8>(0x80376280) + 4 * (6 * at<s16>(v19, 2) + 3)) == 18 )
      {
        v20 = (u8)((u8)((s32)((u8)(at<u32>(v19, 4)) * ((100 - static_cast<u8>(t->at<u16>(278))))) / 100) * (s16)(100 - t->at<u16>(210)) / 100) | at<u32>(v19, 4) & 0xFFFFFF00;
      }
      else
      {
        v21 = at<u32>(v19, 4);
        v22 = (s16)(100 - t->at<u16>(278));
        v23 = (u8)((s32)((u8)(v21) * (v22)) / 100) | (u16)((u8)(((s32)((u64)(1374389535LL * byte2(v21) * v22) >> 32) >> 5) + ((s32)((u64)(1374389535LL * byte2(v21) * v22) >> 32) >> 5 < 0)) << 8) | ((u8)((s32)((u8)(hibyte(v21)) * ((100 - static_cast<u8>(t->at<u16>(278))))) / 100) << 24) | ((byte1(v21) * v22 / 100) << 16) & 0xFF0000;
        v24 = (s16)(100 - t->at<u16>(210));
        v20 = (u8)((s32)((u8)(v23) * (v24)) / 100) | (u16)((u8)(((s32)((u64)(1374389535LL * byte2(v23) * v24) >> 32) >> 5) + ((s32)((u64)(1374389535LL * byte2(v23) * v24) >> 32) >> 5 < 0)) << 8) | ((u8)((s32)((u8)(hibyte(v23)) * ((100 - static_cast<u8>(t->at<u16>(210))))) / 100) << 24) | ((byte1(v23) * v24 / 100) << 16) & 0xFF0000;
      }
      v25 = t->at<u16>(42);
      if ( (v25 & 2) != 0 )
        v26 = P(&t->at<u8>(136));
      else
        v26 = P(t->at<u32>(184));
      if ( (v25 & 1) != 0 )
      {
        v46 = t->at<f32>(52);
        v47 = t->at<f32>(48);
        v51 = t->at<f32>(44);
        v52 = v47;
        v53 = v46;
        unit_matrix(P(&t->at<u8>(88)));
        scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
        mul_matrix(P(v26), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
        rot_trans_vect(P((u8*)&v51), P((u8*)&v51), P(&t->at<u8>(88)));
        unit_matrix(P(&t->at<u8>(88)));
        v48 = t->at<s16>(276);
        v49 = t->at<s16>(274) ^ 0x80000000;
        v57 = t->at<s16>(272) ^ 0x80000000;
        v50 = t->at<f32>(60);
        v56 = (u32)(v49);
        v55 = (u32)(v48 ^ 0x80000000);
        scale_matrix( (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v57)) ^ 0x80000000)) * (f32)v50) / 100.0f), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v56)) ^ 0x80000000)) * (f32)v50) / 100.0f), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v55)) ^ 0x80000000)) * (f32)v50) / 100.0f), P(&t->at<u8>(88)));
        scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
        trans_matrix(v51, v52, v53, P(&t->at<u8>(88)));
        return disp_mdl2_custom2( P(&t->at<u8>(88)), mem<u16>(&v2[20 * t->at<s16>(496) + 2]), 0, v20, 3, t->at<f32>(64), t->at<f32>(68), t->at<u16>(212));
      }
      else
      {
        unit_matrix(P(&t->at<u8>(88)));
        v27 = t->at<s16>(276);
        v28 = t->at<s16>(274) ^ 0x80000000;
        v54 = t->at<s16>(272) ^ 0x80000000;
        v29 = t->at<f32>(60);
        v55 = (u32)(v28);
        v56 = (u32)(v27 ^ 0x80000000);
        scale_matrix( (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v54)) ^ 0x80000000)) * (f32)v29) / 100.0f), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v55)) ^ 0x80000000)) * (f32)v29) / 100.0f), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v56)) ^ 0x80000000)) * (f32)v29) / 100.0f), P(&t->at<u8>(88)));
        trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
        scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
        mul_matrix(P(v26), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
        a9 = t->at<u16>(212);
        v31 = t->at<f32>(68);
        v32 = t->at<f32>(64);
        v33 = P((gc<u8>(0x80376280) + 4 * (6 * mem<s16>(&v2[20 * t->at<s16>(496) + 2]))));
        v34 = P((u16*)mem<s32>(v33 + (4)));
        if ( v34 )
        {
          v35 = mem<u16>(v34 + (2));
          v36 = mem<u16>(v34);
          v37 = mem<u16>(v34 + (3));
          v38 = mem<u16>(v34 + (1));
          v56 = (u32)(v35);
          v55 = (u32)(v36);
          v54 = (u32)(v37);
          v39 = (f32)((f32)((f64)(u32)((u32)(s64)(v56))) / (f32)((f64)(u32)((u32)(s64)(v55))));
          v57 = (u32)(v38);
          v40 = (f32)((f32)((f64)(u32)((u32)(s64)(v54))) / (f32)((f64)(u32)((u32)(s64)(v57))));
        }
        else
        {
          v41 = mem<s16>(reinterpret_cast<u8*>(v33) + 8);
          v42 = mem<s16>(reinterpret_cast<u8*>(v33) + 10) ^ 0x80000000;
          v57 = v41 ^ 0x80000000;
          v55 = (u32)(v42);
          v56 = -(0 / v41 * v41) ^ 0x80000000;
          v54 = (0 / v41) ^ 0x80000000;
          v39 = (f32)((f32)(1.0f / (f32)((f64)(s32)(((u32)(s64)(v57)) ^ 0x80000000))) * (f32)((f64)(s32)(((u32)(s64)(v56)) ^ 0x80000000)));
          v40 = (f32)((f32)(1.0f / (f32)((f64)(s32)(((u32)(s64)(v55)) ^ 0x80000000))) * (f32)((f64)(s32)(((u32)(s64)(v54)) ^ 0x80000000)));
        }
        v43 = mem<s32>(v33 + (3));
        v44 = (f32)((f32)v39 + (f32)v32);
        v45 = (f32)((f32)v40 + (f32)v31);
        if ( v43 < 0 )
        {
          if ( v43 == -120 )
          {
            v43 = -20;
          }
          else if ( g_dispMode < 2 )
          {
            v43 = -v43;
          }
        }
        { disp_mdl2(P(&t->at<u8>(88)), mem<u64>(v33), v20, 3, v43, 0, v44, v45, a9); return 0; }
      }
    }
    return result;
  }
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      v5 = t->at<s16>(40);
      v6 = 0;
      v7 = 32;
      do
      {
        if ( mem<s16>(a2) == v5 )
        {
          v8 = v6;
          goto LABEL_24;
        }
        v9 = v6 + 1;
        if ( at<s16>(a2, 20) == v5 )
        {
          v8 = v9;
          goto LABEL_24;
        }
        v10 = v9 + 1;
        if ( at<s16>(a2, 40) == v5 )
        {
          v8 = v10;
          goto LABEL_24;
        }
        v11 = v10 + 1;
        if ( at<s16>(a2, 60) == v5 )
        {
          v8 = v11;
          goto LABEL_24;
        }
        v12 = v11 + 1;
        if ( at<s16>(a2, 80) == v5 )
        {
          v8 = v12;
          goto LABEL_24;
        }
        v13 = v12 + 1;
        if ( at<s16>(a2, 100) == v5 )
        {
          v8 = v13;
          goto LABEL_24;
        }
        v14 = v13 + 1;
        if ( at<s16>(a2, 120) == v5 )
        {
          v8 = v14;
          goto LABEL_24;
        }
        v15 = v14 + 1;
        if ( at<s16>(a2, 140) == v5 )
        {
          v8 = v15;
          goto LABEL_24;
        }
        v6 = v15 + 1;
        a2 += 160;
        --v7;
      }
      while ( v7 );
      v8 = -1;
LABEL_24:
      t->at<u16>(496) = P(v8);
      if ( (t->at<u16>(42) & 4) == 0 )
        set_seq2(P(mem<u32>(&v2[20 * t->at<s16>(496) + 8])), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    goto LABEL_40;
  }
  if ( (t->at<u16>(42) & 4) == 0 )
    do_seq2(P(&t->at<u8>(260)));
  if ( !t->at<u16>(266) || (v16 = t->at<u16>(42), (v16 & 4) != 0) )
  {
LABEL_37:
    result = t->at<u32>(84);
    if ( result )
    {
      t->at<u32>(84) = P(result - 1);
    }
    else
    {
      t->at<f32>(64) = t->at<f32>(64) + t->at<f32>(72);
      t->at<f32>(68) = t->at<f32>(68) + t->at<f32>(76);
    }
    goto LABEL_40;
  }
  v17 = t->at<u32>(192);
  if ( v17 >> 31 == 1 )
  {
    t->at<u16>(268) = P(v17 - 1);
    t->at<u16>(266) = 0;
    do_seq2(P(&t->at<u8>(260)));
    goto LABEL_37;
  }
  v18 = P(t->at<u32>(196));
  if ( v18 && (v16 & 0x20) != 0 )
    mem<u32>(v18) = 0;
  { kill_task(P(t)); return 0; }
}

// 8017B160 get_efc_num__Fs
s32 get_efc_num(s16 a1) {
    s32 v1 = 0;
    s32 v2 = 0;
    s32 result = 0;
    u32 v4 = 0;

  v1 = a1;
  v2 = G<s32>(0x80481680);
  result = 0;
  while ( 1 )
  {
    v4 = mem<u32>(v2 + 20);
    if ( v4 > 0x2429FFFF )
      break;
    if ( v4 >= 0x24290000 && mem<s16>(v2 + 40) == v1 )
      ++result;
    v2 = mem<u32>(v2 + 8);
  }
  return result;
}

// 8017B1B0 get_efc_setpos_no__Fs
s32 get_efc_setpos_no(s16 a1) {
    s32 result = 0;

  result = set_loword(result, a1);
  return result;
}

// 8017B1B4 set_frame_seq2__FP8SEQ_INFOs
s32 set_frame_seq2(u8* a1, s16 a2) {
    s32 result = 0;

  at<u16>(a1, 8) = P(a2 - 1);
  at<u16>(a1, 6) = 0;
  do_seq2(P(a1));
  return result;
}

// 8017B1E4 set_efc_loop__FsUl
s32 set_efc_loop(s16 a1, u32 a2) {
  return a1 | a2;
}

// 8017B1F0 set_vector3d__FP8VECTOR3Dfff
s32 set_vector3d(u8* a1, f64 a2, f64 a3, f64 a4) {
  mem<f32>(a1) = a2;
  at<f32>(a1, 4) = a3;
  at<f32>(a1, 8) = a4;
  return (s32)a1;
}

// 8017B200 unit_vector3d__FP8VECTOR3D
s32 unit_vector3d(u8* a1) {
    f64 v1 = 0;

  v1 = 0.0f;
  mem<f32>(a1) = 0.0f;
  at<f32>(a1, 4) = v1;
  at<f32>(a1, 8) = v1;
  return (s32)a1;
}

// 8017B214 frnd2__Ffi
f32 frnd2(f64 a1, s32 a2) {
    s32 v2 = 0;
    f64 v3 = 0;
    f64 v5 = 0;
    f64 v6 = 0;

  v2 = (s32)(f32)((f32)a1 * (f32)((f64)(s32)(a2)));
  v6 = a2 ^ 0x80000000;
  v5 = (v2 - game_rand() % (2 * v2)) ^ 0x80000000;
  v3 = (f32)((f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)) / (f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)));
  return (f32)v3;
}

// 8017B2BC frnd__Ffi
f32 frnd(f64 a1, s32 a2) {
    f64 v3 = 0;
    s32 v4 = 0;
    f64 v5 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;

  v3 = a1;
  if ( a1 <= 0.0f )
  {
    if ( a1 < 0.0f )
    {
      v13 = a2 ^ 0x80000000;
      v4 = abs32((s32)(f32)((f32)a1 * (f32)((f64)(s32)(((u32)(s64)(v13)) ^ 0x80000000))));
      v9 = a2 ^ 0x80000000;
      v10 = (game_rand() % v4) ^ 0x80000000;
      v3 = (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)) / (f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000))) * -1.0f);
    }
  }
  else
  {
    v8 = a2 ^ 0x80000000;
    v12 = a2 ^ 0x80000000;
    v11 = (game_rand() % (s32)(f32)((f32)a1 * (f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)))) ^ 0x80000000;
    v3 = (f32)((f32)((f64)(s32)(((u32)(s64)(v11)) ^ 0x80000000)) / (f32)((f64)(s32)(((u32)(s64)(v12)) ^ 0x80000000)));
  }
  v5 = v3;
  return (f32)v5;
}

// 8017B50C disp_sprite_custom4__FP11POLY_DIRECTsssssssUlffs
s32 disp_sprite_custom4(u8* a1, s16 a2, s16 a3, s16 a4, s16 a5, s16 a6, s16 a7, s16 a8, u32 a9, f64 a10, f64 a11, s16 a12) {
    s32* v29 = nullptr;
    s32 v30 = 0;
    s32 v33 = 0;
    f64 v34 = 0;
    f64 v35 = 0;
    f64 v36 = 0;
    f64 v37 = 0;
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
    s32 result = 0;
    f64 v90 = 0;
    s64 v91 = 0;
    f64 v92 = 0;
    f64 v93 = 0;
    f64 v94 = 0;
    f64 v95 = 0;
    f64 v96 = 0;

  v29 = P((gc<u8>(0x8037BBD0) + 4 * (8 * a7)));
  v30 = mem<s32>(v29 + (7));
  if ( v30 )
  {
    v33 = 8 * a8;
    v34 = (f32)((f32)((f64)(u32)(mem<u16>(v30 + v33))) / (f32)((f64)(s32)(mem<s16>(reinterpret_cast<u8*>(v29) + 8))));
    v35 = (f32)((f32)((f64)(u32)(mem<u16>(v30 + v33 + 2))) / (f32)((f64)(s32)(mem<s16>(reinterpret_cast<u8*>(v29) + 10))));
    v36 = (f32)((f32)((f64)(s32)(mem<s16>(v30 + v33 + 4))) / (f32)((f64)(s32)(mem<s16>(reinterpret_cast<u8*>(v29) + 8))));
    v37 = (f32)((f32)((f64)(s32)(mem<s16>(v30 + v33 + 6))) / (f32)((f64)(s32)(mem<s16>(reinterpret_cast<u8*>(v29) + 10))));
  }
  else
  {
    v38 = mem<s16>(reinterpret_cast<u8*>(v29) + 12);
    v94 = v38 ^ 0x80000000;
    v91 = (u32)(mem<s16>(reinterpret_cast<u8*>(v29) + 14) ^ 0x80000000);
    v36 = (f32)(1.0f / (f32)((f64)(s32)(((u32)(s64)(v94)) ^ 0x80000000)));
    v37 = (f32)(1.0f / (f32)((f64)(s32)(((u32)(s64)(v91)) ^ 0x80000000)));
    v34 = (f32)((f32)(1.0f / (f32)((f64)(s32)(((u32)(s64)(v94)) ^ 0x80000000))) * (f32)((f64)(s32)((a8 % v38))));
    v35 = (f32)((f32)(1.0f / (f32)((f64)(s32)(((u32)(s64)(v91)) ^ 0x80000000))) * (f32)((f64)(s32)((a8 / v38))));
  }
  v39 = (f32)(v34 + 0.002);
  v40 = (f32)(v35 + 0.002);
  v41 = (f32)(v36 - 0.004);
  v42 = (f32)(v37 - 0.004);
  if ( a4 < 0 || a5 < 0 )
  {
    v96 = ((s16)-a4 / 2) ^ 0x80000000;
    v93 = ((s16)-a5 / 2) ^ 0x80000000;
    v43 = (f32)((f64)(s32)(((u32)(s64)(v96)) ^ 0x80000000));
    v44 = (f32)((f64)(s32)(((u32)(s64)(v93)) ^ 0x80000000));
    v45 = (f32)((f64)(s32)(a2));
    v46 = (f32)((f64)(s32)(a3));
  }
  else
  {
    v95 = (a4 / 2) ^ 0x80000000;
    v92 = (a5 / 2) ^ 0x80000000;
    v43 = (f32)((f64)(s32)(((u32)(s64)(v95)) ^ 0x80000000));
    v44 = (f32)((f64)(s32)(((u32)(s64)(v92)) ^ 0x80000000));
    v90 = a3 ^ 0x80000000;
    v45 = (f32)((f32)((f64)(s32)(a2)) + (f32)((f64)(s32)(((u32)(s64)(v95)) ^ 0x80000000)));
    v46 = (f32)((f32)((f64)(s32)(((u32)(s64)(v90)) ^ 0x80000000)) + (f32)((f64)(s32)(((u32)(s64)(v92)) ^ 0x80000000)));
  }
  v47 = 0.0f;
  at<f32>(a1, 80) = 0.0f;
  at<f32>(a1, 56) = v47;
  at<f32>(a1, 32) = v47;
  at<f32>(a1, 8) = v47;
  at<u32>(a1, 84) = P(a9);
  at<u32>(a1, 60) = P(a9);
  at<u32>(a1, 36) = P(a9);
  at<u32>(a1, 12) = P(a9);
  if ( a6 )
  {
    v48 = get_cos(a6);
    v49 = (f32)ppc_fmadds((f32)-v43, (f32)v48, (f32)v45);
    v50 = get_sin(a6);
    mem<f32>(a1) = ppc_fnmsubs((f32)-v44, (f32)v50, (f32)v49);
    v51 = get_sin(a6);
    v52 = (f32)ppc_fmadds((f32)-v43, (f32)v51, (f32)v46);
    v53 = get_cos(a6);
    v54 = (f32)((f32)v39 + (f32)a10);
    at<f32>(a1, 4) = ppc_fmadds((f32)-v44, (f32)v53, (f32)v52);
    at<f32>(a1, 16) = (f32)v39 + (f32)a10;
    at<f32>(a1, 20) = (f32)v40 + (f32)a11;
    v55 = get_cos(a6);
    v56 = (f32)ppc_fmadds((f32)v43, (f32)v55, (f32)v45);
    v57 = get_sin(a6);
    at<f32>(a1, 24) = ppc_fnmsubs((f32)-v44, (f32)v57, (f32)v56);
    v58 = get_sin(a6);
    v59 = (f32)ppc_fmadds((f32)v43, (f32)v58, (f32)v46);
    v60 = get_cos(a6);
    v61 = (f32)((f32)a10 + (f32)((f32)v39 + (f32)v41));
    at<f32>(a1, 28) = ppc_fmadds((f32)-v44, (f32)v60, (f32)v59);
    at<f32>(a1, 40) = (f32)a10 + (f32)((f32)v39 + (f32)v41);
    at<f32>(a1, 44) = (f32)v40 + (f32)a11;
    v62 = get_cos(a6);
    v63 = (f32)ppc_fmadds((f32)-v43, (f32)v62, (f32)v45);
    v64 = get_sin(a6);
    at<f32>(a1, 48) = ppc_fnmsubs((f32)v44, (f32)v64, (f32)v63);
    v65 = get_sin(a6);
    v66 = (f32)ppc_fmadds((f32)-v43, (f32)v65, (f32)v46);
    v67 = get_cos(a6);
    at<f32>(a1, 52) = ppc_fmadds((f32)v44, (f32)v67, (f32)v66);
    at<f32>(a1, 64) = v54;
    at<f32>(a1, 68) = (f32)a11 + (f32)((f32)v40 + (f32)v42);
    v68 = get_cos(a6);
    v69 = (f32)ppc_fmadds((f32)v43, (f32)v68, (f32)v45);
    v70 = get_sin(a6);
    at<f32>(a1, 72) = ppc_fnmsubs((f32)v44, (f32)v70, (f32)v69);
    v71 = get_sin(a6);
    v72 = (f32)ppc_fmadds((f32)v43, (f32)v71, (f32)v46);
    v73 = get_cos(a6);
    at<f32>(a1, 76) = ppc_fmadds((f32)v44, (f32)v73, (f32)v72);
    at<f32>(a1, 88) = v61;
  }
  else
  {
    mem<f32>(a1) = (f32)v45 - (f32)v43;
    at<f32>(a1, 4) = (f32)v46 - (f32)v44;
    at<f32>(a1, 16) = (f32)v39 + (f32)a10;
    at<f32>(a1, 20) = (f32)v40 + (f32)a11;
    at<f32>(a1, 24) = (f32)v45 + (f32)v43;
    at<f32>(a1, 28) = (f32)v46 - (f32)v44;
    at<f32>(a1, 40) = (f32)a10 + (f32)((f32)v39 + (f32)v41);
    at<f32>(a1, 44) = (f32)v40 + (f32)a11;
    at<f32>(a1, 48) = (f32)v45 - (f32)v43;
    at<f32>(a1, 52) = (f32)v46 + (f32)v44;
    at<f32>(a1, 64) = (f32)v39 + (f32)a10;
    at<f32>(a1, 68) = (f32)a11 + (f32)((f32)v40 + (f32)v42);
    at<f32>(a1, 72) = (f32)v45 + (f32)v43;
    at<f32>(a1, 76) = (f32)v46 + (f32)v44;
    at<f32>(a1, 88) = (f32)a10 + (f32)((f32)v39 + (f32)v41);
  }
  at<f32>(a1, 92) = (f32)a11 + (f32)((f32)v40 + (f32)v42);
  disp_free_sprite(P(a1), 1, mem<u64>(v29), mem<s32>(v29 + (6)), a12);
  return result;
}

// 8017BAD4 disp_sprite_custom3__FP11POLY_DIRECTsssssssUls
s32 disp_sprite_custom3(u8* a1, s16 a2, s16 a3, s16 a4, s16 a5, s16 a6, s16 a7, s16 a8, u32 a9, s16 a10) {
    s32* v19 = nullptr;
    s32 v21 = 0;
    s32 v23 = 0;
    f64 v24 = 0;
    f64 v25 = 0;
    f64 v26 = 0;
    f64 v27 = 0;
    s32 v28 = 0;
    f64 v29 = 0;
    f64 v30 = 0;
    f64 v31 = 0;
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
    s32 result = 0;
    f64 v55 = 0;
    f64 v56 = 0;
    s64 v57 = 0;
    f64 v58 = 0;
    f64 v59 = 0;
    f64 v60 = 0;

  v19 = P((gc<u8>(0x8037BBD0) + 4 * (8 * a7)));
  v21 = mem<s32>(v19 + (7));
  if ( v21 )
  {
    v23 = 8 * a8;
    v24 = (f32)((f32)((f64)(u32)(mem<u16>(v21 + v23))) / (f32)((f64)(s32)(mem<s16>(reinterpret_cast<u8*>(v19) + 8))));
    v25 = (f32)((f32)((f64)(u32)(mem<u16>(v21 + v23 + 2))) / (f32)((f64)(s32)(mem<s16>(reinterpret_cast<u8*>(v19) + 10))));
    v26 = (f32)((f32)((f64)(s32)(mem<s16>(v21 + v23 + 4))) / (f32)((f64)(s32)(mem<s16>(reinterpret_cast<u8*>(v19) + 8))));
    v27 = (f32)((f32)((f64)(s32)(mem<s16>(v21 + v23 + 6))) / (f32)((f64)(s32)(mem<s16>(reinterpret_cast<u8*>(v19) + 10))));
  }
  else
  {
    v28 = mem<s16>(reinterpret_cast<u8*>(v19) + 12);
    v59 = v28 ^ 0x80000000;
    v57 = (u32)(mem<s16>(reinterpret_cast<u8*>(v19) + 14) ^ 0x80000000);
    v26 = (f32)(1.0f / (f32)((f64)(s32)(((u32)(s64)(v59)) ^ 0x80000000)));
    v27 = (f32)(1.0f / (f32)((f64)(s32)(((u32)(s64)(v57)) ^ 0x80000000)));
    v24 = (f32)((f32)(1.0f / (f32)((f64)(s32)(((u32)(s64)(v59)) ^ 0x80000000))) * (f32)((f64)(s32)((a8 % v28))));
    v25 = (f32)((f32)(1.0f / (f32)((f64)(s32)(((u32)(s64)(v57)) ^ 0x80000000))) * (f32)((f64)(s32)((a8 / v28))));
  }
  v29 = 0.0f;
  v30 = 0.002;
  at<f32>(a1, 80) = 0.0f;
  v31 = 0.004;
  at<f32>(a1, 56) = v29;
  at<f32>(a1, 32) = v29;
  at<f32>(a1, 8) = v29;
  at<u32>(a1, 84) = P(a9);
  at<u32>(a1, 60) = P(a9);
  at<u32>(a1, 36) = P(a9);
  v33 = (f32)(v24 + v30);
  v34 = (f32)(v25 + v30);
  v60 = (a4 / 2) ^ 0x80000000;
  v35 = (f32)(v26 - v31);
  v36 = (f32)(v27 - v31);
  v58 = (a5 / 2) ^ 0x80000000;
  v37 = (f32)((f64)(s32)(((u32)(s64)(v60)) ^ 0x80000000));
  v56 = a2 ^ 0x80000000;
  v38 = (f32)((f64)(s32)(((u32)(s64)(v58)) ^ 0x80000000));
  v55 = a3 ^ 0x80000000;
  v39 = (f32)((f32)((f64)(s32)(((u32)(s64)(v56)) ^ 0x80000000)) + (f32)((f64)(s32)(((u32)(s64)(v60)) ^ 0x80000000)));
  at<u32>(a1, 12) = P(a9);
  v40 = (f32)((f32)((f64)(s32)(((u32)(s64)(v55)) ^ 0x80000000)) + (f32)((f64)(s32)(((u32)(s64)(v58)) ^ 0x80000000)));
  if ( a6 )
  {
    v41 = get_cos(a6);
    at<f32>(a1, 4) = ppc_fmadds((f32)-v38, (f32)v41, (f32)v40);
    v42 = get_cos(a6);
    at<f32>(a1, 28) = ppc_fmadds((f32)-v38, (f32)v42, (f32)v40);
    v43 = get_cos(a6);
    at<f32>(a1, 52) = ppc_fmadds((f32)v38, (f32)v43, (f32)v40);
    v44 = get_cos(a6);
    at<f32>(a1, 76) = ppc_fmadds((f32)v38, (f32)v44, (f32)v40);
    mem<f32>(a1) = (f32)v39 - (f32)v37;
    at<f32>(a1, 16) = v33;
    at<f32>(a1, 20) = v34;
    at<f32>(a1, 24) = (f32)v39 + (f32)v37;
    at<f32>(a1, 40) = (f32)v33 + (f32)v35;
    at<f32>(a1, 44) = v34;
    at<f32>(a1, 48) = (f32)v39 - (f32)v37;
    at<f32>(a1, 64) = v33;
    at<f32>(a1, 68) = (f32)v34 + (f32)v36;
    at<f32>(a1, 72) = (f32)v39 + (f32)v37;
  }
  else
  {
    mem<f32>(a1) = (f32)((f32)((f64)(s32)(((u32)(s64)(v56)) ^ 0x80000000)) + (f32)((f64)(s32)(((u32)(s64)(v60)) ^ 0x80000000))) - (f32)((f64)(s32)(((u32)(s64)(v60)) ^ 0x80000000));
    at<f32>(a1, 4) = (f32)((f32)((f64)(s32)(((u32)(s64)(v55)) ^ 0x80000000)) + (f32)((f64)(s32)(((u32)(s64)(v58)) ^ 0x80000000))) - (f32)((f64)(s32)(((u32)(s64)(v58)) ^ 0x80000000));
    at<f32>(a1, 16) = v33;
    at<f32>(a1, 20) = v34;
    at<f32>(a1, 24) = (f32)((f32)((f64)(s32)(((u32)(s64)(v56)) ^ 0x80000000)) + (f32)((f64)(s32)(((u32)(s64)(v60)) ^ 0x80000000))) + (f32)((f64)(s32)(((u32)(s64)(v60)) ^ 0x80000000));
    at<f32>(a1, 28) = (f32)((f32)((f64)(s32)(((u32)(s64)(v55)) ^ 0x80000000)) + (f32)((f64)(s32)(((u32)(s64)(v58)) ^ 0x80000000))) - (f32)((f64)(s32)(((u32)(s64)(v58)) ^ 0x80000000));
    at<f32>(a1, 40) = (f32)v33 + (f32)v35;
    at<f32>(a1, 44) = v34;
    at<f32>(a1, 48) = (f32)((f32)((f64)(s32)(((u32)(s64)(v56)) ^ 0x80000000)) + (f32)((f64)(s32)(((u32)(s64)(v60)) ^ 0x80000000))) - (f32)((f64)(s32)(((u32)(s64)(v60)) ^ 0x80000000));
    at<f32>(a1, 52) = (f32)((f32)((f64)(s32)(((u32)(s64)(v55)) ^ 0x80000000)) + (f32)((f64)(s32)(((u32)(s64)(v58)) ^ 0x80000000))) + (f32)((f64)(s32)(((u32)(s64)(v58)) ^ 0x80000000));
    at<f32>(a1, 64) = v33;
    at<f32>(a1, 68) = (f32)v34 + (f32)v36;
    at<f32>(a1, 72) = (f32)((f32)((f64)(s32)(((u32)(s64)(v56)) ^ 0x80000000)) + (f32)((f64)(s32)(((u32)(s64)(v60)) ^ 0x80000000))) + (f32)((f64)(s32)(((u32)(s64)(v60)) ^ 0x80000000));
    at<f32>(a1, 76) = (f32)((f32)((f64)(s32)(((u32)(s64)(v55)) ^ 0x80000000)) + (f32)((f64)(s32)(((u32)(s64)(v58)) ^ 0x80000000))) + (f32)((f64)(s32)(((u32)(s64)(v58)) ^ 0x80000000));
  }
  at<f32>(a1, 88) = (f32)v33 + (f32)v35;
  at<f32>(a1, 92) = (f32)v34 + (f32)v36;
  disp_free_sprite(P(a1), 1, mem<u64>(v19), mem<s32>(v19 + (6)), a10);
  return result;
}

// 8017BEEC disp_sprite_custom2__FP11POLY_DIRECTsssssssUls
s32 disp_sprite_custom2(u8* a1, s16 a2, s16 a3, s16 a4, s16 a5, s16 a6, s16 a7, s16 a8, u32 a9, s16 a10) {
    s32* v21 = nullptr;
    s32 v23 = 0;
    s32 v25 = 0;
    f64 v26 = 0;
    f64 v27 = 0;
    f64 v28 = 0;
    f64 v29 = 0;
    s32 v30 = 0;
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
    f64 v64 = 0;
    f64 v65 = 0;
    s32 result = 0;
    f64 v78 = 0;
    s64 v79 = 0;
    f64 v80 = 0;
    f64 v81 = 0;
    f64 v82 = 0;
    f64 v83 = 0;
    f64 v84 = 0;

  v21 = P((gc<u8>(0x8037BBD0) + 4 * (8 * a7)));
  v23 = mem<s32>(v21 + (7));
  if ( v23 )
  {
    v25 = 8 * a8;
    v26 = (f32)((f32)((f64)(u32)(mem<u16>(v23 + v25))) / (f32)((f64)(s32)(mem<s16>(reinterpret_cast<u8*>(v21) + 8))));
    v27 = (f32)((f32)((f64)(u32)(mem<u16>(v23 + v25 + 2))) / (f32)((f64)(s32)(mem<s16>(reinterpret_cast<u8*>(v21) + 10))));
    v28 = (f32)((f32)((f64)(s32)(mem<s16>(v23 + v25 + 4))) / (f32)((f64)(s32)(mem<s16>(reinterpret_cast<u8*>(v21) + 8))));
    v29 = (f32)((f32)((f64)(s32)(mem<s16>(v23 + v25 + 6))) / (f32)((f64)(s32)(mem<s16>(reinterpret_cast<u8*>(v21) + 10))));
  }
  else
  {
    v30 = mem<s16>(reinterpret_cast<u8*>(v21) + 12);
    v82 = v30 ^ 0x80000000;
    v79 = (u32)(mem<s16>(reinterpret_cast<u8*>(v21) + 14) ^ 0x80000000);
    v28 = (f32)(1.0f / (f32)((f64)(s32)(((u32)(s64)(v82)) ^ 0x80000000)));
    v29 = (f32)(1.0f / (f32)((f64)(s32)(((u32)(s64)(v79)) ^ 0x80000000)));
    v26 = (f32)((f32)(1.0f / (f32)((f64)(s32)(((u32)(s64)(v82)) ^ 0x80000000))) * (f32)((f64)(s32)((a8 % v30))));
    v27 = (f32)((f32)(1.0f / (f32)((f64)(s32)(((u32)(s64)(v79)) ^ 0x80000000))) * (f32)((f64)(s32)((a8 / v30))));
  }
  v31 = (f32)(v26 + 0.002);
  v32 = (f32)(v27 + 0.002);
  v33 = (f32)(v28 - 0.004);
  v34 = (f32)(v29 - 0.004);
  if ( a4 < 0 || a5 < 0 )
  {
    v84 = ((s16)-a4 / 2) ^ 0x80000000;
    v81 = ((s16)-a5 / 2) ^ 0x80000000;
    v35 = (f32)((f64)(s32)(((u32)(s64)(v84)) ^ 0x80000000));
    v36 = (f32)((f64)(s32)(((u32)(s64)(v81)) ^ 0x80000000));
    v37 = (f32)((f64)(s32)(a2));
    v38 = (f32)((f64)(s32)(a3));
  }
  else
  {
    v83 = (a4 / 2) ^ 0x80000000;
    v80 = (a5 / 2) ^ 0x80000000;
    v35 = (f32)((f64)(s32)(((u32)(s64)(v83)) ^ 0x80000000));
    v36 = (f32)((f64)(s32)(((u32)(s64)(v80)) ^ 0x80000000));
    v78 = a3 ^ 0x80000000;
    v37 = (f32)((f32)((f64)(s32)(a2)) + (f32)((f64)(s32)(((u32)(s64)(v83)) ^ 0x80000000)));
    v38 = (f32)((f32)((f64)(s32)(((u32)(s64)(v78)) ^ 0x80000000)) + (f32)((f64)(s32)(((u32)(s64)(v80)) ^ 0x80000000)));
  }
  v39 = 0.0f;
  at<f32>(a1, 80) = 0.0f;
  at<f32>(a1, 56) = v39;
  at<f32>(a1, 32) = v39;
  at<f32>(a1, 8) = v39;
  at<u32>(a1, 84) = P(a9);
  at<u32>(a1, 60) = P(a9);
  at<u32>(a1, 36) = P(a9);
  at<u32>(a1, 12) = P(a9);
  if ( a6 )
  {
    v40 = get_cos(a6);
    v41 = (f32)ppc_fmadds((f32)-v35, (f32)v40, (f32)v37);
    v42 = get_sin(a6);
    mem<f32>(a1) = ppc_fnmsubs((f32)-v36, (f32)v42, (f32)v41);
    v43 = get_sin(a6);
    v44 = (f32)ppc_fmadds((f32)-v35, (f32)v43, (f32)v38);
    v45 = get_cos(a6);
    at<f32>(a1, 4) = ppc_fmadds((f32)-v36, (f32)v45, (f32)v44);
    at<f32>(a1, 16) = v31;
    at<f32>(a1, 20) = v32;
    v46 = get_cos(a6);
    v47 = (f32)ppc_fmadds((f32)v35, (f32)v46, (f32)v37);
    v48 = get_sin(a6);
    at<f32>(a1, 24) = ppc_fnmsubs((f32)-v36, (f32)v48, (f32)v47);
    v49 = get_sin(a6);
    v50 = (f32)ppc_fmadds((f32)v35, (f32)v49, (f32)v38);
    v51 = get_cos(a6);
    at<f32>(a1, 28) = ppc_fmadds((f32)-v36, (f32)v51, (f32)v50);
    v52 = (f32)((f32)v31 + (f32)v33);
    at<f32>(a1, 40) = (f32)v31 + (f32)v33;
    at<f32>(a1, 44) = v32;
    v53 = get_cos(a6);
    v54 = (f32)ppc_fmadds((f32)-v35, (f32)v53, (f32)v37);
    v55 = get_sin(a6);
    at<f32>(a1, 48) = ppc_fnmsubs((f32)v36, (f32)v55, (f32)v54);
    v56 = get_sin(a6);
    v57 = (f32)ppc_fmadds((f32)-v35, (f32)v56, (f32)v38);
    v58 = get_cos(a6);
    v59 = (f32)((f32)v32 + (f32)v34);
    at<f32>(a1, 52) = ppc_fmadds((f32)v36, (f32)v58, (f32)v57);
    at<f32>(a1, 64) = v31;
    at<f32>(a1, 68) = (f32)v32 + (f32)v34;
    v60 = get_cos(a6);
    v61 = (f32)ppc_fmadds((f32)v35, (f32)v60, (f32)v37);
    v62 = get_sin(a6);
    at<f32>(a1, 72) = ppc_fnmsubs((f32)v36, (f32)v62, (f32)v61);
    v63 = get_sin(a6);
    v64 = (f32)ppc_fmadds((f32)v35, (f32)v63, (f32)v38);
    v65 = get_cos(a6);
    at<f32>(a1, 76) = ppc_fmadds((f32)v36, (f32)v65, (f32)v64);
    at<f32>(a1, 88) = v52;
    at<f32>(a1, 92) = v59;
  }
  else
  {
    mem<f32>(a1) = (f32)v37 - (f32)v35;
    at<f32>(a1, 4) = (f32)v38 - (f32)v36;
    at<f32>(a1, 16) = v31;
    at<f32>(a1, 20) = v32;
    at<f32>(a1, 24) = (f32)v37 + (f32)v35;
    at<f32>(a1, 28) = (f32)v38 - (f32)v36;
    at<f32>(a1, 40) = (f32)v31 + (f32)v33;
    at<f32>(a1, 44) = v32;
    at<f32>(a1, 48) = (f32)v37 - (f32)v35;
    at<f32>(a1, 52) = (f32)v38 + (f32)v36;
    at<f32>(a1, 64) = v31;
    at<f32>(a1, 68) = (f32)v32 + (f32)v34;
    at<f32>(a1, 72) = (f32)v37 + (f32)v35;
    at<f32>(a1, 76) = (f32)v38 + (f32)v36;
    at<f32>(a1, 88) = (f32)v31 + (f32)v33;
    at<f32>(a1, 92) = (f32)v32 + (f32)v34;
  }
  disp_free_sprite(P(a1), 1, mem<u64>(v21), mem<s32>(v21 + (6)), a10);
  return result;
}

// 8017C44C disp_sprite_custom__FP11POLY_DIRECTfffsssUl
s32 disp_sprite_custom(u8* a1, f64 a2, f64 a3, f64 a4, s16 a5, s16 a6, s16 a7, u32 a8) {
    alignas(8) u8 frame_[272] = {};  // original stack layout
    f32& v81 = *reinterpret_cast<f32*>(frame_ + 8);
    f32& v82 = *reinterpret_cast<f32*>(frame_ + 12);
    f32 (&v83)[2] = *reinterpret_cast<f32 (*)[2]>(frame_ + 16);
    f32& v84 = *reinterpret_cast<f32*>(frame_ + 24);
    s64& v85 = *reinterpret_cast<s64*>(frame_ + 32);
    s64& v86 = *reinterpret_cast<s64*>(frame_ + 40);
    s64& v87 = *reinterpret_cast<s64*>(frame_ + 48);
    s64& v88 = *reinterpret_cast<s64*>(frame_ + 56);
    s64& v89 = *reinterpret_cast<s64*>(frame_ + 64);
    s64& v90 = *reinterpret_cast<s64*>(frame_ + 72);
    s64& v91 = *reinterpret_cast<s64*>(frame_ + 80);
    s64& v92 = *reinterpret_cast<s64*>(frame_ + 88);
    s32* v24 = nullptr;
    s32 result = 0;
    f64 v26 = 0;
    s32 v27 = 0;
    f64 v28 = 0;
    f64 v29 = 0;
    s32 v30 = 0;
    u32 v31 = 0;
    s32 v32 = 0;
    u32 v33 = 0;
    u32 v34 = 0;
    u32 v35 = 0;
    f64 v36 = 0;
    f64 v37 = 0;
    f64 v38 = 0;
    f64 v39 = 0;
    s32 v40 = 0;
    u32 v41 = 0;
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
    f64 v64 = 0;
    f64 v65 = 0;
    f64 v66 = 0;
    f64 v67 = 0;
    f64 v68 = 0;
    f64 v69 = 0;
    f64 v70 = 0;
    f64 v71 = 0;

  v83[0] = a2;
  v83[1] = a3;
  v84 = a4;
  v24 = P((gc<u8>(0x8037BBD0) + 4 * (8 * a6)));
  rot_trans_vect(P((u8*)v83), P((u8*)v83), P(&G<u8>(0x804A40D0)));
  v26 = v84;
  if ( v84 <= (f64)0.0f )
  {
    if ( v84 < (f64)0.0f )
      v26 = -v26;
    v27 = mem<s32>(v24 + (7));
    v28 = (f32)(mem<f32>(reinterpret_cast<u8*>(v24) + 16) / (f32)((f32)v26 / g_persp));
    v29 = (f32)(mem<f32>(reinterpret_cast<u8*>(v24) + 20) / (f32)((f32)v26 / g_persp));
    v84 = v26;
    if ( v27 )
    {
      v30 = 8 * a7;
      v31 = mem<s16>(reinterpret_cast<u8*>(v24) + 8) ^ 0x80000000;
      v32 = mem<s16>(v27 + v30 + 6);
      v33 = mem<s16>(reinterpret_cast<u8*>(v24) + 10) ^ 0x80000000;
      v34 = mem<s16>(v27 + v30 + 4) ^ 0x80000000;
      v35 = mem<u16>(v27 + v30 + 2);
      v85 = (u32)(mem<u16>(v27 + v30));
      v86 = (u32)(v31);
      v87 = (u32)(v35);
      v36 = (f32)((f32)((f64)(u32)((u32)(s64)(v85))) / (f32)((f64)(s32)(((u32)(s64)(v86)) ^ 0x80000000)));
      v88 = (u32)(v33);
      v89 = (u32)(v34);
      v90 = v86;
      v37 = (f32)((f32)((f64)(u32)((u32)(s64)(v87))) / (f32)((f64)(s32)(((u32)(s64)(v88)) ^ 0x80000000)));
      v91 = (u32)(v32 ^ 0x80000000);
      v92 = v88;
      v38 = (f32)((f32)((f64)(s32)(((u32)(s64)(v89)) ^ 0x80000000)) / (f32)((f64)(s32)(((u32)(s64)(v86)) ^ 0x80000000)));
      v39 = (f32)((f32)((f64)(s32)(((u32)(s64)(v91)) ^ 0x80000000)) / (f32)((f64)(s32)(((u32)(s64)(v88)) ^ 0x80000000)));
    }
    else
    {
      v40 = mem<s16>(reinterpret_cast<u8*>(v24) + 12);
      v41 = mem<s16>(reinterpret_cast<u8*>(v24) + 14) ^ 0x80000000;
      v92 = v40 ^ 0x80000000;
      v91 = (u32)(v41);
      v38 = (f32)(1.0f / (f32)((f64)(s32)(((u32)(s64)(v92)) ^ 0x80000000)));
      v90 = (a7 % v40) ^ 0x80000000;
      v89 = (a7 / v40) ^ 0x80000000;
      v39 = (f32)(1.0f / (f32)((f64)(s32)(((u32)(s64)(v91)) ^ 0x80000000)));
      v36 = (f32)((f32)(1.0f / (f32)((f64)(s32)(((u32)(s64)(v92)) ^ 0x80000000))) * (f32)((f64)(s32)(((u32)(s64)(v90)) ^ 0x80000000)));
      v37 = (f32)((f32)(1.0f / (f32)((f64)(s32)(((u32)(s64)(v91)) ^ 0x80000000))) * (f32)((f64)(s32)(((u32)(s64)(v89)) ^ 0x80000000)));
    }
    v42 = (f32)(v36 + 0.002);
    v43 = (f32)(v37 + 0.002);
    v44 = (f32)(v38 - 0.004);
    v45 = (f32)(v39 - 0.004);
    get2d_adr((s32)&v82, (s32)&v81, a2, a3, a4);
    v46 = 0.0f;
    at<f32>(a1, 80) = 0.0f;
    at<f32>(a1, 56) = v46;
    at<f32>(a1, 32) = v46;
    at<f32>(a1, 8) = v46;
    at<u32>(a1, 84) = P(a8);
    at<u32>(a1, 60) = P(a8);
    at<u32>(a1, 36) = P(a8);
    at<u32>(a1, 12) = P(a8);
    if ( a5 )
    {
      v47 = get_cos(a5);
      v48 = (f32)ppc_fmadds((f32)-v28, (f32)v47, v82);
      v49 = get_sin(a5);
      mem<f32>(a1) = ppc_fnmsubs((f32)-v29, (f32)v49, (f32)v48);
      v50 = get_sin(a5);
      v51 = (f32)ppc_fmadds((f32)-v28, (f32)v50, v81);
      v52 = get_cos(a5);
      at<f32>(a1, 4) = ppc_fmadds((f32)-v29, (f32)v52, (f32)v51);
      at<f32>(a1, 16) = v42;
      at<f32>(a1, 20) = v43;
      v53 = get_cos(a5);
      v54 = (f32)ppc_fmadds((f32)v28, (f32)v53, v82);
      v55 = get_sin(a5);
      at<f32>(a1, 24) = ppc_fnmsubs((f32)-v29, (f32)v55, (f32)v54);
      v56 = get_sin(a5);
      v57 = (f32)ppc_fmadds((f32)v28, (f32)v56, v81);
      v58 = get_cos(a5);
      v59 = (f32)((f32)v42 + (f32)v44);
      at<f32>(a1, 28) = ppc_fmadds((f32)-v29, (f32)v58, (f32)v57);
      at<f32>(a1, 40) = v59;
      at<f32>(a1, 44) = v43;
      v60 = get_cos(a5);
      v61 = (f32)ppc_fmadds((f32)-v28, (f32)v60, v82);
      v62 = get_sin(a5);
      at<f32>(a1, 48) = ppc_fnmsubs((f32)v29, (f32)v62, (f32)v61);
      v63 = get_sin(a5);
      v64 = (f32)ppc_fmadds((f32)-v28, (f32)v63, v81);
      v65 = get_cos(a5);
      at<f32>(a1, 52) = ppc_fmadds((f32)v29, (f32)v65, (f32)v64);
      at<f32>(a1, 64) = v42;
      at<f32>(a1, 68) = (f32)v43 + (f32)v45;
      v66 = get_cos(a5);
      v67 = (f32)ppc_fmadds((f32)v28, (f32)v66, v82);
      v68 = get_sin(a5);
      at<f32>(a1, 72) = ppc_fnmsubs((f32)v29, (f32)v68, (f32)v67);
      v69 = get_sin(a5);
      v70 = (f32)ppc_fmadds((f32)v28, (f32)v69, v81);
      v71 = get_cos(a5);
      at<f32>(a1, 76) = ppc_fmadds((f32)v29, (f32)v71, (f32)v70);
      at<f32>(a1, 88) = v59;
    }
    else
    {
      mem<f32>(a1) = v82 - (f32)v28;
      at<f32>(a1, 4) = v81 - (f32)v29;
      at<f32>(a1, 16) = v42;
      at<f32>(a1, 20) = v43;
      at<f32>(a1, 24) = v82 + (f32)v28;
      at<f32>(a1, 28) = v81 - (f32)v29;
      at<f32>(a1, 40) = (f32)v42 + (f32)v44;
      at<f32>(a1, 44) = v43;
      at<f32>(a1, 48) = v82 - (f32)v28;
      at<f32>(a1, 52) = v81 + (f32)v29;
      at<f32>(a1, 64) = v42;
      at<f32>(a1, 68) = (f32)v43 + (f32)v45;
      at<f32>(a1, 72) = v82 + (f32)v28;
      at<f32>(a1, 76) = v81 + (f32)v29;
      at<f32>(a1, 88) = (f32)v42 + (f32)v44;
    }
    at<f32>(a1, 92) = (f32)v43 + (f32)v45;
    disp_free_sprite(P(a1), 1, mem<u64>(v24), mem<s32>(v24 + (6)), 12);
  }
  return result;
}

// 8017C948 disp_mdl2_custom2__FP6MATRIXssUliffs
s32 disp_mdl2_custom2(u8* a1, s16 a2, s16 a3, u32 a4, s32 a5, f64 a6, f64 a7, s16 a8) {
    u8 v8 = 0;
    s16 v10 = 0;
    s32* v11 = nullptr;
    u16* v12 = nullptr;
    u16* v13 = nullptr;
    f64 v14 = 0;
    f64 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    f64 v18 = 0;
    f64 v19 = 0;
    f64 v21 = 0;
    f64 v22 = 0;
    f64 v23 = 0;

  v8 = hibyte(a3);
  if ( a3 != -1 )
  {
    v10 = 0;
    if ( (a3 & 0xFF00) != 0 )
    {
      a3 = (u8)a3;
      v10 = v8;
    }
    v11 = P((gc<u8>(0x80376280) + 4 * (6 * a2 + 6 * v10)));
    v12 = P((u16*)mem<s32>(v11 + (4)));
    if ( v12 )
    {
      v13 = P((v12 + (2 * a3)));
      v14 = (f32)((f32)((f64)(u32)(mem<u16>(v13 + (2)))) / (f32)((f64)(u32)(mem<u16>(v12))));
      v15 = (f32)((f32)((f64)(u32)(mem<u16>(v13 + (3)))) / (f32)((f64)(u32)(mem<u16>(v12 + (1)))));
    }
    else
    {
      v16 = mem<s16>(reinterpret_cast<u8*>(v11) + 8);
      v23 = v16 ^ 0x80000000;
      v22 = (a3 % v16) ^ 0x80000000;
      v21 = (a3 / v16) ^ 0x80000000;
      v14 = (f32)((f32)(1.0f / (f32)((f64)(s32)(((u32)(s64)(v23)) ^ 0x80000000))) * (f32)((f64)(s32)(((u32)(s64)(v22)) ^ 0x80000000)));
      v15 = (f32)((f32)(1.0f / (f32)((f64)(s32)(mem<s16>(reinterpret_cast<u8*>(v11) + 10)))) * (f32)((f64)(s32)(((u32)(s64)(v21)) ^ 0x80000000)));
    }
    v17 = mem<s32>(v11 + (3));
    v18 = (f32)((f32)v14 + (f32)a6);
    v19 = (f32)((f32)v15 + (f32)a7);
    if ( v17 < 0 )
    {
      if ( v17 == -120 )
      {
        v17 = -20;
      }
      else if ( g_dispMode < 2 )
      {
        v17 = -v17;
      }
    }
    if ( (u16)(a2 - 204) <= 2u || a2 == 207 )
      { disp_mdl2_billboard(P(a1), mem<u64>(v11), a4, a5, v17, -1, v18, v19, a8); return 0; }
    else
      { disp_mdl2_billboard(P(a1), mem<u64>(v11), a4, a5, v17, 0, v18, v19, a8); return 0; }
  }
  return (s32)a1;
}

// 8017CB54 disp_mdl2_custom__FP6MATRIXssUliffs
s32 disp_mdl2_custom(u8* a1, s16 a2, s16 a3, u32 a4, s32 a5, f64 a6, f64 a7, s16 a8) {
    u8 v8 = 0;
    s16 v10 = 0;
    s32* v11 = nullptr;
    u16* v12 = nullptr;
    u16* v13 = nullptr;
    f64 v14 = 0;
    f64 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    f64 v18 = 0;
    f64 v19 = 0;
    f64 v21 = 0;
    f64 v22 = 0;
    f64 v23 = 0;

  v8 = hibyte(a3);
  if ( a3 != -1 )
  {
    v10 = 0;
    if ( (a3 & 0xFF00) != 0 )
    {
      a3 = (u8)a3;
      v10 = v8;
    }
    v11 = P((gc<u8>(0x80376280) + 4 * (6 * a2 + 6 * v10)));
    v12 = P((u16*)mem<s32>(v11 + (4)));
    if ( v12 )
    {
      v13 = P((v12 + (2 * a3)));
      v14 = (f32)((f32)((f64)(u32)(mem<u16>(v13 + (2)))) / (f32)((f64)(u32)(mem<u16>(v12))));
      v15 = (f32)((f32)((f64)(u32)(mem<u16>(v13 + (3)))) / (f32)((f64)(u32)(mem<u16>(v12 + (1)))));
    }
    else
    {
      v16 = mem<s16>(reinterpret_cast<u8*>(v11) + 8);
      v23 = v16 ^ 0x80000000;
      v22 = (a3 % v16) ^ 0x80000000;
      v21 = (a3 / v16) ^ 0x80000000;
      v14 = (f32)((f32)(1.0f / (f32)((f64)(s32)(((u32)(s64)(v23)) ^ 0x80000000))) * (f32)((f64)(s32)(((u32)(s64)(v22)) ^ 0x80000000)));
      v15 = (f32)((f32)(1.0f / (f32)((f64)(s32)(mem<s16>(reinterpret_cast<u8*>(v11) + 10)))) * (f32)((f64)(s32)(((u32)(s64)(v21)) ^ 0x80000000)));
    }
    v17 = mem<s32>(v11 + (3));
    v18 = (f32)((f32)v14 + (f32)a6);
    v19 = (f32)((f32)v15 + (f32)a7);
    if ( v17 < 0 )
    {
      if ( v17 == -120 )
      {
        v17 = -20;
      }
      else if ( g_dispMode < 2 )
      {
        v17 = -v17;
      }
    }
    { disp_mdl2(P(a1), mem<u64>(v11), a4, a5, v17, 0, v18, v19, a8); return 0; }
  }
  return (s32)a1;
}

// 8017CD14 get_set_no2__FPvUls
s32 get_set_no2(u8* a1, u32 a2, s16 a3) {
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s16* v7 = nullptr;
    s32 v8 = 0;
    s32 v9 = 0;
    s16* v10 = nullptr;
    s32 v11 = 0;
    s32 v12 = 0;
    s16* v13 = nullptr;
    s32 v14 = 0;
    s32 v15 = 0;
    s16* v16 = nullptr;
    s32 v17 = 0;
    s32 v18 = 0;
    s16* v19 = nullptr;
    s32 v20 = 0;
    s32 v21 = 0;
    s16* v22 = nullptr;
    s32 v23 = 0;
    s32 v24 = 0;
    s16* v25 = nullptr;
    s32 v26 = 0;
    s32 v27 = 0;

  v3 = 0;
  v4 = 32;
  do
  {
    v5 = mem<s16>(a1);
    if ( v5 == -1 )
      return -1;
    if ( v5 == a3 )
      return (s16)v3;
    v7 = P((s16*)((char*)a1 + a2));
    v8 = v3 + 1;
    v9 = mem<s16>(v7);
    if ( v9 == -1 )
      return -1;
    if ( v9 == a3 )
      return (s16)v8;
    v10 = P((s16*)((char*)v7 + a2));
    v11 = v8 + 1;
    v12 = mem<s16>(v10);
    if ( v12 == -1 )
      return -1;
    if ( v12 == a3 )
      return (s16)v11;
    v13 = P((s16*)((char*)v10 + a2));
    v14 = v11 + 1;
    v15 = mem<s16>(v13);
    if ( v15 == -1 )
      return -1;
    if ( v15 == a3 )
      return (s16)v14;
    v16 = P((s16*)((char*)v13 + a2));
    v17 = v14 + 1;
    v18 = mem<s16>(v16);
    if ( v18 == -1 )
      return -1;
    if ( v18 == a3 )
      return (s16)v17;
    v19 = P((s16*)((char*)v16 + a2));
    v20 = v17 + 1;
    v21 = mem<s16>(v19);
    if ( v21 == -1 )
      return -1;
    if ( v21 == a3 )
      return (s16)v20;
    v22 = P((s16*)((char*)v19 + a2));
    v23 = v20 + 1;
    v24 = mem<s16>(v22);
    if ( v24 == -1 )
      return -1;
    if ( v24 == a3 )
      return (s16)v23;
    v25 = P((s16*)((char*)v22 + a2));
    v26 = v23 + 1;
    v27 = mem<s16>(v25);
    if ( v27 == -1 )
      return -1;
    if ( v27 == a3 )
      return (s16)v26;
    a1 = P((char*)v25 + a2);
    v3 = v26 + 1;
    --v4;
  }
  while ( v4 );
  return -1;
}

// 8017CE90 get_set_no__FP9ESET_WORKs
s32 get_set_no(u8* a1, s16 a2) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;

  v2 = 0;
  v3 = 32;
  do
  {
    if ( mem<s16>(a1) == a2 )
      return (s16)v2;
    v5 = v2 + 1;
    if ( at<s16>(a1, 20) == a2 )
      return (s16)v5;
    v6 = v5 + 1;
    if ( at<s16>(a1, 40) == a2 )
      return (s16)v6;
    v7 = v6 + 1;
    if ( at<s16>(a1, 60) == a2 )
      return (s16)v7;
    v8 = v7 + 1;
    if ( at<s16>(a1, 80) == a2 )
      return (s16)v8;
    v9 = v8 + 1;
    if ( at<s16>(a1, 100) == a2 )
      return (s16)v9;
    v10 = v9 + 1;
    if ( at<s16>(a1, 120) == a2 )
      return (s16)v10;
    v11 = v10 + 1;
    if ( at<s16>(a1, 140) == a2 )
      return (s16)v11;
    v2 = v11 + 1;
    a1 += 160;
    --v3;
  }
  while ( v3 );
  return -1;
}

// 8017CF70 init_efc_work__FP8EFC_WORK
s32 init_efc_work(u8* a1) {
    s32 result = 0;

  result = gc_memset(P((s32)a1), 0, 476);
  at<f32>(a1, 36) = 1.0f;
  at<u16>(a1, 190) = -1000;
  return result;
}
