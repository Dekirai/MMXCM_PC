// btl_seq.o: draft translation, see work/tools/dec2cpp.py.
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

// 80120500 b_seq_idol__FP8SEQ_CTRLii
s32 b_seq_idol(u8* a1, s32 a2, s32 a3) {
    s32 v4 = 0;
    s32 v5 = 0;
    bool v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    f64 v14 = 0;
    s32 result = 0;

  if ( a3 >= 0 )
  {
    v4 = at<s16>(a1, 36);
    if ( (u16)v4 )
    {
      v6 = at<u32>(a1, 92) != at<s16>(a1, 40);
      v5 = G<s32>(0x805ABDF8) + 43896 * a3;
      if ( v6 )
      {
        if ( v4 == 1 )
        {
          mem<f32>(v5 + 72) = mem<f32>(v5 + 72) + at<f32>(a1, 56);
          mem<f32>(v5 + 80) = mem<f32>(v5 + 80) + at<f32>(a1, 64);
        }
        else if ( v4 == 2 )
        {
          v7 = 1000.0f;
          v8 = 60.0f;
          mem<f32>(v5 + 72) = mem<f32>(v5 + 72) + (f32)((f32)(1000.0f * at<f32>(a1, 56)) / 60.0f);
          mem<f32>(v5 + 80) = mem<f32>(v5 + 80) + (f32)((f32)((f32)v7 * at<f32>(a1, 64)) / (f32)v8);
          at<f32>(a1, 56) = at<f32>(a1, 56) + (f32)(at<f32>(a1, 68) / (f32)v8);
          at<f32>(a1, 64) = at<f32>(a1, 64) + (f32)(at<f32>(a1, 76) / (f32)v8);
        }
        else
        {
          v9 = 1000.0f;
          v10 = 60.0f;
          v11 = 0.0f;
          mem<f32>(v5 + 72) = mem<f32>(v5 + 72) + (f32)((f32)(1000.0f * at<f32>(a1, 56)) / 60.0f);
          mem<f32>(v5 + 80) = mem<f32>(v5 + 80) + (f32)((f32)((f32)v9 * at<f32>(a1, 64)) / (f32)v10);
          at<f32>(a1, 56) = at<f32>(a1, 56) - (f32)(at<f32>(a1, 68) / (f32)v10);
          at<f32>(a1, 64) = at<f32>(a1, 64) - (f32)(at<f32>(a1, 76) / (f32)v10);
          if ( at<f32>(a1, 56) < v11 )
            at<f32>(a1, 56) = v11;
          if ( at<f32>(a1, 64) < (f64)0.0f )
            at<f32>(a1, 64) = 0.0f;
        }
      }
      else
      {
        mem<f32>(v5 + 72) = at<f32>(a1, 44);
        mem<f32>(v5 + 80) = at<f32>(a1, 52);
        at<u16>(a1, 36) = 0;
      }
    }
    v12 = at<s16>(a1, 38);
    if ( (u16)v12 )
    {
      v13 = G<s32>(0x805ABDF8) + 43896 * a3;
      if ( at<u32>(a1, 92) == at<s16>(a1, 42) )
      {
        mem<f32>(v13 + 76) = at<f32>(a1, 48);
        at<u16>(a1, 38) = 0;
      }
      else if ( v12 == 1 )
      {
        mem<f32>(v13 + 76) = mem<f32>(v13 + 76) + at<f32>(a1, 60);
      }
      else
      {
        v14 = 60.0f;
        mem<f32>(v13 + 76) = mem<f32>(v13 + 76) + (f32)((f32)(1000.0f * at<f32>(a1, 60)) / 60.0f);
        at<f32>(a1, 60) = at<f32>(a1, 60) + (f32)(at<f32>(a1, 72) / (f32)v14);
      }
    }
  }
  if ( at<u16>(a1, 80) )
  {
    if ( at<u32>(a1, 92) == at<s16>(a1, 86) )
    {
      mem<u16>(G<s32>(0x805ABDF8) + 43896 * a3 + 150) = P(at<u16>(a1, 82));
      at<u16>(a1, 80) = 0;
    }
    else
    {
      mem<u16>(G<s32>(0x805ABDF8) + 43896 * a3 + 150) += at<u16>(a1, 88);
    }
  }
  if ( at<u16>(a1, 4) )
    b_action_idol_camera( P(a1), P((u8*)(G<s32>(0x805ABDF8) + 43896 * a3)), P((u8*)(G<s32>(0x805ABDF8) + 43896 * a2)), a3);
  result = at<s16>(a1, 96);
  if ( (u16)result && at<u32>(a1, 92) == result )
  {
    b_camera_reset();
    at<u16>(a1, 96) = 0;
    if ( (mem<u16>(G<s32>(0x805ABDF8)) & 1) != 0 )
      mem<u16>(G<s32>(0x805ABDF8) + 4) = 1;
    if ( (mem<u16>(G<s32>(0x805ABDF8) + 43896) & 1) != 0 )
      mem<u16>(G<s32>(0x805ABDF8) + 43900) = 1;
    result = mem<u16>(G<s32>(0x805ABDF8) + 87792) & 1;
    if ( result )
      mem<u16>(G<s32>(0x805ABDF8) + 87796) = 1;
  }
  return result;
}

// 80120848 b_action_idol_camera__FP8SEQ_CTRLP11BTL_FIGHTERP11BTL_FIGHTERi
s32 b_action_idol_camera(u8* a1, u8* a2, u8* a3, s32 a4) {
    alignas(8) u8 frame_[192] = {};  // original stack layout
    f32 (&v23)[3] = *reinterpret_cast<f32 (*)[3]>(frame_ + 8);
    s16& v24 = *reinterpret_cast<s16*>(frame_ + 20);
    s16& v25 = *reinterpret_cast<s16*>(frame_ + 22);
    s16& v26 = *reinterpret_cast<s16*>(frame_ + 24);
    char& v27 = *reinterpret_cast<char*>(frame_ + 26);
    f32 (&v28)[3] = *reinterpret_cast<f32 (*)[3]>(frame_ + 28);
    s16& v29 = *reinterpret_cast<s16*>(frame_ + 40);
    s16& v30 = *reinterpret_cast<s16*>(frame_ + 42);
    s16& v31 = *reinterpret_cast<s16*>(frame_ + 44);
    f32& v32 = *reinterpret_cast<f32*>(frame_ + 48);
    f32& v33 = *reinterpret_cast<f32*>(frame_ + 52);
    f32& v34 = *reinterpret_cast<f32*>(frame_ + 56);
    s16& v35 = *reinterpret_cast<s16*>(frame_ + 60);
    s16& v36 = *reinterpret_cast<s16*>(frame_ + 62);
    s16& v37 = *reinterpret_cast<s16*>(frame_ + 64);
    char& v38 = *reinterpret_cast<char*>(frame_ + 66);
    f64& v39 = *reinterpret_cast<f64*>(frame_ + 72);
    f64& v40 = *reinterpret_cast<f64*>(frame_ + 80);
    f64& v41 = *reinterpret_cast<f64*>(frame_ + 88);
    f64& v42 = *reinterpret_cast<f64*>(frame_ + 96);
    s32& v44 = *reinterpret_cast<s32*>(frame_ + 108);
    f64& v45 = *reinterpret_cast<f64*>(frame_ + 112);
    f64& v46 = *reinterpret_cast<f64*>(frame_ + 120);
    s32& v48 = *reinterpret_cast<s32*>(frame_ + 132);
    f64& v49 = *reinterpret_cast<f64*>(frame_ + 136);
    f64& v50 = *reinterpret_cast<f64*>(frame_ + 144);
    s32& v52 = *reinterpret_cast<s32*>(frame_ + 156);
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 result = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    f64 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;

  v6 = G<s32>(0x805ABDF8) + 43896 * a4;
  if ( a4 >= 0 )
  {
    if ( a4 >= 3 )
    {
      v7 = mem<u32>(v6 + 144);
      v8 = a4;
    }
    else
    {
      v8 = mem<u32>(v6 + 144);
      v7 = a4;
    }
  }
  else
  {
    v7 = 0;
    v8 = 0;
  }
  result = at<s16>(a1, 4);
  if ( result == 1 || result == 2 )
  {
    if ( at<u16>(a1, 6) )
    {
      v10 = (f32)(at<f32>(a2, 72) + at<f32>(a2, 84));
      v11 = (f32)(at<f32>(a2, 76) + at<f32>(a2, 88));
      v12 = (f32)(at<f32>(a2, 80) + at<f32>(a2, 92));
    }
    else
    {
      v10 = (f32)(at<f32>(a3, 72) + at<f32>(a3, 84));
      v11 = (f32)(at<f32>(a3, 76) + at<f32>(a3, 88));
      v12 = (f32)(at<f32>(a3, 80) + at<f32>(a3, 92));
    }
    v13 = (f32)((f32)v10 - at<f32>(a1, 16));
    v14 = (f32)((f32)v11 - at<f32>(a1, 20));
    v15 = (f32)((f32)v12 - at<f32>(a1, 24));
    if ( result == 1 )
    {
      at<u16>(a1, 30) = P(get_atan2(v13, v15));
    }
    else
    {
      v16 = get_sqrt((f32)ppc_fmadds((f32)v13, (f32)v13, (f32)((f32)v15 * (f32)v15)));
      at<u16>(a1, 28) = P(get_atan2(-v14, v16));
    }
    result = b_set_camera2(P(a1 + 16));
  }
  else if ( result == 4 )
  {
    v17 = at<s16>(a1, 12);
    if ( (v17 & 0x8000u) == 0 )
      b_set_camera3(v17, 1, v8, v7);
    else
      b_set_camera4(-v17, 1, v8, v7);
    b_get_camera(P((u8*)&v32));
    v18 = at<s16>(a1, 14);
    if ( (v18 & 0x8000u) == 0 )
      b_set_camera3(v18, 1, v8, v7);
    else
      b_set_camera4(-v18, 1, v8, v7);
    b_get_camera(P((u8*)v28));
    v19 = at<s16>(a1, 8);
    v20 = at<u32>(a1, 92) - v19;
    v21 = at<s16>(a1, 10) - v19;
    v39 = v20 ^ 0x80000000;
    v40 = v21 ^ 0x80000000;
    v41 = (v29 - v35) ^ 0x80000000;
    v42 = v35 ^ 0x80000000;
    v45 = (v30 - v36) ^ 0x80000000;
    v46 = v36 ^ 0x80000000;
    v44 = (s32)(f32)ppc_fmadds((f32)((f32)((f64)(s32)(((u32)(s64)(v39)) ^ 0x80000000)) / (f32)((f64)(s32)(((u32)(s64)(v40)) ^ 0x80000000))), (f32)((f64)(s32)(((u32)(s64)(v41)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v42)) ^ 0x80000000)));
    v49 = (v31 - v37) ^ 0x80000000;
    v50 = v37 ^ 0x80000000;
    v48 = (s32)(f32)ppc_fmadds((f32)((f32)((f64)(s32)(((u32)(s64)(v39)) ^ 0x80000000)) / (f32)((f64)(s32)(((u32)(s64)(v40)) ^ 0x80000000))), (f32)((f64)(s32)(((u32)(s64)(v45)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v46)) ^ 0x80000000)));
    v23[0] = ppc_fmadds((f32)((f32)((f64)(s32)(((u32)(s64)(v39)) ^ 0x80000000)) / (f32)((f64)(s32)(((u32)(s64)(v40)) ^ 0x80000000))), (f32)(v28[0] - v32), v32);
    v23[1] = ppc_fmadds((f32)((f32)((f64)(s32)(((u32)(s64)(v39)) ^ 0x80000000)) / (f32)((f64)(s32)(((u32)(s64)(v40)) ^ 0x80000000))), (f32)(v28[1] - v33), v33);
    v23[2] = ppc_fmadds((f32)((f32)((f64)(s32)(((u32)(s64)(v39)) ^ 0x80000000)) / (f32)((f64)(s32)(((u32)(s64)(v40)) ^ 0x80000000))), (f32)(v28[2] - v34), v34);
    v24 = v44;
    v52 = (s32)(f32)ppc_fmadds((f32)((f32)((f64)(s32)(((u32)(s64)(v39)) ^ 0x80000000)) / (f32)((f64)(s32)(((u32)(s64)(v40)) ^ 0x80000000))), (f32)((f64)(s32)(((u32)(s64)(v49)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v50)) ^ 0x80000000)));
    v25 = v48;
    v26 = v52;
    v27 = v38;
    b_set_camera2(P((u8*)v23));
    result = at<u32>(a1, 92);
    if ( result == at<s16>(a1, 10) )
      at<u16>(a1, 4) = 0;
  }
  return result;
}

// 80120BAC sub_80120BAC
s32 sub_80120BAC(s32 a1, s32 a2) {
  Stream_Stop_Mono(mem<s16>(a2 + 4));
  return a2;
}

// 80120BE0 sub_80120BE0
s32 sub_80120BE0(s32 a1, s32 a2) {
    s32 v2 = 0;

  if ( mem<u16>(a2 + 4) == 1 )
    v2 = mem<u32>(G<s32>(0x805ABDF8) + 1921536) | mem<s16>(a2 + 6);
  else
    v2 = mem<u32>(G<s32>(0x805ABDF8) + 1921536) & ~mem<s16>(a2 + 6);
  mem<u32>(G<s32>(0x805ABDF8) + 1921536) = P(v2);
  return a2;
}

// 80120C28 sub_80120C28
s16* sub_80120C28(s32 a1, s16* a2, s32 a3, s32 a4) {
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;

  if ( (u32)a4 < 8 )
  {
    v5 = 0;
    v6 = G<s32>(0x805ABDF8);
    v7 = mem<u32>(G<s32>(0x805ABDF8) + 614720);
    v8 = v7;
    if ( v7 > 0 )
    {
      do
      {
        if ( mem<s16>(a2 + (2)) == mem<s16>(G<s32>(0x805ABDF8) + 43896 * mem<u32>(v6 + 614724) + 2) )
          break;
        v6 += 4;
        ++v5;
        --v8;
      }
      while ( v8 );
    }
    if ( v5 != v7 )
    {
      v9 = mem<s16>(a2 + (4));
      if ( (v9 & 0x8000u) == 0 )
      {
        v10 = G<s32>(0x805ABDF8) + 43896 * a4;
        if ( a4 >= 3 )
        {
          v12 = mem<u32>(v10 + 144);
          v11 = a4;
        }
        else
        {
          v11 = mem<u32>(v10 + 144);
          v12 = a4;
        }
        v13 = mem<s16>(a2 + (3));
        if ( (v13 & 0x8000u) == 0 )
          b_set_camera3(v13, v9, v11, v12);
        else
          b_set_camera4(-v13, v9, v11, v12);
      }
      else
      {
        b_camera_reset();
      }
    }
  }
  return a2;
}

// 80120D38 sub_80120D38
s32 sub_80120D38(s32 a1, s32 a2, s32 a3, u32 a4) {
  if ( a4 < 8 )
    mem<u16>(G<s32>(0x805ABDF8) + 0x10000 + 43896 * a4 - 22734) = P(mem<u16>(a2 + 4));
  return a2;
}

// 80120D70 sub_80120D70
s32 sub_80120D70(s32 a1, s32 a2, s32 a3, u32 a4) {
  if ( a4 < 8 )
    mem<u16>(G<s32>(0x805ABDF8) + 43896 * mem<u32>(G<s32>(0x805ABDF8) + 43896 * a4 + 144) + 4) = P(mem<u16>(a2 + 4));
  return a2;
}

// 80120DB0 act_fade_out2__FP8SEQ_CTRLP11BTL_SEQ_TBLP7task_sti
s32 act_fade_out2(u8* a1, u8* a2, task_st* t, s32 a4) {
  set_fade_out2();
  return (s32)a2;
}

// 80120DE0 act_fade_in2__FP8SEQ_CTRLP11BTL_SEQ_TBLP7task_sti
s32 act_fade_in2(u8* a1, u8* a2, task_st* t, s32 a4) {
  set_fade_in2();
  return (s32)a2;
}

// 80120E10 act_cmp_effect_type2__FP8SEQ_CTRLP11BTL_SEQ_TBLP7task_sti
s32 act_cmp_effect_type2(u8* a1, u8* a2, task_st* t, s32 a4) {
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;

  v5 = G<s32>(0x805ABDF8) + 43896 * a4;
  if ( (u32)a4 <= 6 )
  {
    v6 = at<s16>(a2, 4);
    v7 = mem<s16>(v5 + 8);
    if ( v6 >= 0 )
      v8 = v7 == v6;
    else
      v8 = v7 != -v6;
    if ( v8 )
      make_efc( at<s16>(a2, 6), P(v5 + 156), 0, P(v5 + 42600), P(t), mem<f32>(v5 + 72), mem<f32>(v5 + 76), mem<f32>(v5 + 80), 1.0f);
  }
  return (s32)a2;
}

// 80120EC8 act_cmp_effect__FP8SEQ_CTRLP11BTL_SEQ_TBLP7task_sti
s32 act_cmp_effect(u8* a1, u8* a2, task_st* t, s32 a4) {
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    f64 v9 = 0;

  v5 = G<s32>(0x805ABDF8) + 43896 * a4;
  if ( (u32)a4 <= 6 )
  {
    v6 = at<s16>(a2, 4);
    v7 = mem<s16>(v5 + 8);
    if ( v6 >= 0 )
      v8 = v7 == v6;
    else
      v8 = v7 != -v6;
    if ( v8 )
    {
      v9 = 0.0f;
      mem<u32>(v5 + 42596) = P(at<s16>(a2, 8));
      make_efc(at<s16>(a2, 6), P(v5 + 156), P(v5 + 42596), P(v5 + 42600), P(t), v9, v9, v9, 1.0f);
    }
  }
  return (s32)a2;
}

// 80120F8C act_vibrn__FP8SEQ_CTRLP11BTL_SEQ_TBLP7task_sti
s32 act_vibrn(u8* a1, u8* a2, task_st* t, s32 a4) {
  vibration_entry(at<s16>(a2, 4));
  return (s32)a2;
}

// 80120FC0 act_cmp_stream__FP8SEQ_CTRLP11BTL_SEQ_TBLP7task_sti
s32 act_cmp_stream(u8* a1, u8* a2, task_st* t, s32 a4) {
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;

  if ( (u32)a4 <= 6 )
  {
    v5 = at<s16>(a2, 4);
    v6 = mem<s16>(G<s32>(0x805ABDF8) + 43896 * a4 + 8);
    if ( v5 >= 0 )
      v7 = v6 == v5;
    else
      v7 = v6 != -v5;
    if ( v7 )
      b_stream_start(at<s16>(a2, 6));
  }
  return (s32)a2;
}

// 80121054 sub_80121054
s16* sub_80121054(s32 a1, s16* a2, s32 a3, u32 a4) {
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;

  if ( a4 <= 6 )
  {
    v5 = mem<s16>(a2 + (2));
    v6 = mem<s16>(G<s32>(0x805ABDF8) + 43896 * a4 + 8);
    if ( v5 >= 0 )
      v7 = v6 == v5;
    else
      v7 = v6 != -v5;
    if ( v7 )
    {
      v8 = game_rand();
      Se_On(mem<s16>(a2 + (3)), (s16)(mem<s16>(a2 + (4)) + v8 % mem<s16>(a2 + (5))), 0);
    }
  }
  return a2;
}

// 8012110C sub_8012110C
s32 sub_8012110C(s32 a1, s32 a2, s32 a3, u32 a4) {
  if ( a4 <= 2 )
    mem<u16>(G<s32>(0x805ABDF8) + 43896 * a4 + 14) = P(mem<u16>(a2 + 4));
  return a2;
}

// 80121140 sub_80121140
u16* sub_80121140(s32 a1, u16* a2, s32 a3, u32 a4) {
    u8* v4 = nullptr;

  if ( a4 < 8 )
  {
    v4 = P((u8*)(G<s32>(0x805ABDF8) + 43896 * a4));
    v4[48] = mem<u16>(a2 + (2));
    v4[49] = mem<u16>(a2 + (3));
    v4[50] = mem<u16>(a2 + (4));
    v4[51] = mem<u16>(a2 + (5));
  }
  return a2;
}

// 8012118C sub_8012118C
s32 sub_8012118C(s32 a1, s32 a2, s32 a3, u32 a4) {
  if ( a4 < 8 )
  {
    if ( mem<u16>(a2 + 4) == 1 )
      mem<u16>(G<s32>(0x805ABDF8) + 43896 * a4 + 46) = 0;
    else
      mem<u16>(G<s32>(0x805ABDF8) + 43896 * a4 + 46) = 255;
    mem<u16>(G<s32>(0x805ABDF8) + 43896 * a4 + 44) = P(mem<u16>(a2 + 4));
  }
  return a2;
}

// 80121208 sub_80121208
u16* sub_80121208(s32 a1, u16* a2, s32 a3, s32 a4) {
    s16 v4 = 0;
    s16 v6 = 0;
    s32 v7 = 0;

  v4 = a4;
  if ( a4 < 3 )
  {
    v6 = 0;
    v7 = G<s32>(0x805ABDF8) + 43896 * a4;
    if ( (mem<u16>(a2 + (2)) & 1) != 0 )
    {
      b_make_arc_tbl(0, mem<u16>(G<s32>(0x805ABDF8) + 614664) + 2 * a4, P(mem<u32>(gc<u8>(0x8033553C) + 4 * ((s16)mem<u16>(a2 + (3))))));
      v6 = 1;
    }
    if ( (mem<u16>(a2 + (2)) & 2) != 0 )
      b_make_arc_tbl( v6++, mem<u16>(G<s32>(0x805ABDF8) + 614664) + 2 * v4 + 1, P(mem<u32>(gc<u8>(0x803355B4) + 4 * (mem<u32>((u32)((gc<u8>(0x80345508))) + 4 * (11 * mem<u32>(v7 + 508) + 1))))));
    if ( (mem<u16>(a2 + (2)) & 4) != 0 )
      b_make_arc_tbl(v6++, mem<u16>(G<s32>(0x805ABDF8) + 614664) + 2 * v4 + 1, P(mem<u32>(gc<u8>(0x803355B4) + 4 * ((s16)mem<u16>(a2 + (4))))));
    b_make_arc_tbl(v6, 99, nullptr);
    load_arc(0);
  }
  return a2;
}

// 8012136C sub_8012136C
s32 sub_8012136C(s32 a1, s32 a2, s32 a3, s32 a4) {
    s32 v4 = 0;

  if ( a4 >= 0 )
  {
    v4 = 43896 * a4;
    mem<u16>(G<s32>(0x805ABDF8) + v4 + 6) = P(mem<u16>(a2 + 4));
    mem<u16>(G<s32>(0x805ABDF8) + v4 + 8) = P(mem<u16>(a2 + 6));
  }
  return a2;
}

// 801213A8 sub_801213A8
s32 sub_801213A8(u32* a1, s32 a2) {
  if ( mem<u32>(G<s32>(0x805ABDF8) + 614568) == mem<s16>(a2 + 4) )
    return a2;
  mem<u32>(a1) -= 16;
  --mem<u32>(a1 + (23));
  return 0;
}

// 801213E8 sub_801213E8
s32 sub_801213E8(s32 a1, s32 a2) {
  mem<u32>(G<s32>(0x805ABDF8) + 1921536) = 0;
  return a2;
}

// 80121400 sub_80121400
s32 sub_80121400(s32 a1, s32 a2, s32 a3, s32 a4) {
    s32 v4 = 0;
    s16 v5 = 0;

  v4 = G<s32>(0x805ABDF8) + 43896 * a4;
  if ( a4 >= 0 )
  {
    if ( mem<u16>(a2 + 4) == 1 )
      v5 = mem<u16>(v4 + 238) | mem<u16>(a2 + 6);
    else
      v5 = mem<u16>(v4 + 238) & ~mem<u16>(a2 + 6);
    mem<u16>(v4 + 238) = P(v5);
  }
  return a2;
}

// 80121454 sub_80121454
s32 sub_80121454(s32 a1, s32 a2, s32 a3, s32 a4) {
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;

  v4 = G<s32>(0x805ABDF8) + 43896 * a4;
  if ( a4 >= 0 )
  {
    if ( a4 >= 3 )
    {
      v5 = v4 + 0x10000;
      v6 = mem<u32>(v4 + 42796) & ~mem<u32>(a3 + 164);
    }
    else
    {
      v5 = v4 + 0x10000;
      v6 = mem<u32>(v4 + 42796) & ~mem<u32>(a3 + 148);
    }
    mem<u32>(v5 - 22740) = P(v6);
  }
  return a2;
}

// 801214AC act_camera_lock__FP8SEQ_CTRLP11BTL_SEQ_TBLP7task_sti
s32 act_camera_lock(u8* a1, u8* a2, task_st* t, s32 a4) {
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;

  v6 = G<s32>(0x805ABDF8) + 43896 * a4;
  if ( a4 >= 0 )
  {
    if ( a4 >= 3 )
    {
      v7 = mem<u32>(v6 + 144);
      v8 = a4;
    }
    else
    {
      v8 = mem<u32>(v6 + 144);
      v7 = a4;
    }
  }
  else
  {
    v7 = 0;
    v8 = 0;
  }
  if ( at<u16>(a2, 10) == 4 )
  {
    at<u16>(a1, 4) = 4;
    v10 = at<s16>(a2, 4);
    if ( (v10 & 0x8000u) == 0 )
      b_set_camera3(v10, 1, v8, v7);
    else
      b_set_camera4(-v10, 1, v8, v7);
    at<u16>(a1, 12) = P(at<u16>(a2, 4));
    at<u16>(a1, 14) = P(at<u16>(a2, 6));
    at<u16>(a1, 8) = P(at<u32>(a1, 92));
    at<u16>(a1, 10) = P(static_cast<u16>(at<u32>(a1, 92)) + at<u16>(a2, 8));
  }
  else
  {
    v9 = at<s16>(a2, 4);
    if ( (v9 & 0x8000u) == 0 )
      b_set_camera3(v9, at<s16>(a2, 6), v8, v7);
    else
      b_set_camera4(-v9, at<s16>(a2, 6), v8, v7);
    b_get_camera(P(a1 + 16));
    at<u16>(a1, 6) = P(at<u16>(a2, 8));
    at<u16>(a1, 4) = P(at<u16>(a2, 10));
  }
  return (s32)a2;
}

// 801215D4 sub_801215D4
s16* sub_801215D4(s32 a1, s16* a2, s32 a3, s32 a4) {
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;

  if ( a4 == -3 )
  {
    v5 = 0;
    v6 = 0;
    while ( v5 < mem<s16>(G<s32>(0x805ABDF8) + 615000) )
    {
      v7 = G<s32>(0x805ABDF8) + 43896 * mem<s16>(G<s32>(0x805ABDF8) + v6 + 615002);
      mem<u32>(v7 + 32) = P(b_get_color( P(mem<u32>(v7 + 32)), mem<s16>(a2 + (5)) | (mem<s16>(a2 + (4)) << 8) | (mem<s16>(a2 + (2)) << 24) | (mem<s16>(a2 + (3)) << 16)));
      v6 += 2;
      ++v5;
    }
  }
  return a2;
}

// 80121680 sub_80121680
s32 sub_80121680(s32 a1, s32 a2, s32 a3, s32 a4) {
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;

  if ( a4 == -3 )
  {
    v4 = 0;
    v5 = 0;
    while ( v4 < mem<s16>(G<s32>(0x805ABDF8) + 615000) )
    {
      ++v4;
      v6 = mem<s16>(G<s32>(0x805ABDF8) + v5 + 615002);
      v5 += 2;
      mem<u32>(G<s32>(0x805ABDF8) + 43896 * v6 + 24) = 2;
    }
  }
  return a2;
}

// 801216DC sub_801216DC
s16* sub_801216DC(s32 a1, s16* a2, s32 a3, s32 a4) {
    s32 v4 = 0;
    s32 v5 = 0;
    f32* v6 = nullptr;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    f32* v13 = nullptr;
    f64 v15 = 0;
    f64 v16 = 0;
    f64 v17 = 0;

  v4 = G<s32>(0x805ABDF8) + 43896 * a4;
  if ( a4 >= 0 )
  {
    v5 = mem<s16>(a2 + (2));
    if ( v5 == 4 )
    {
      v13 = P((f32*)(G<s32>(0x805ABDF8) + 43896 * mem<u32>(v4 + 144) + 72));
      v11 = (f32)(mem<f32>(v13 + (1)) + 0.0f);
      v16 = mem<s16>(a2 + (4)) ^ 0x80000000;
      v10 = (f32)(mem<f32>(v13) + (f32)((f64)(s32)(mem<s16>(a2 + (3)))));
      v12 = (f32)(mem<f32>(v13 + (2)) + (f32)((f64)(s32)(((u32)(s64)(v16)) ^ 0x80000000)));
      goto LABEL_17;
    }
    if ( v5 == 3 )
    {
      v7 = mem<f32>(v4 + 60);
      v8 = mem<f32>(v4 + 64);
      v9 = mem<f32>(v4 + 68);
    }
    else
    {
      if ( v5 >= 3 )
        goto LABEL_14;
      if ( v5 == 1 )
      {
        v7 = mem<f32>(v4 + 72);
        v8 = mem<f32>(v4 + 76);
        v9 = mem<f32>(v4 + 80);
      }
      else if ( v5 >= 1 )
      {
        v9 = 0.0f;
        v8 = 0.0f;
        v7 = 0.0f;
      }
      else
      {
        if ( v5 < 0 )
        {
LABEL_14:
          v7 = mem<f32>(v4 + 132);
          v8 = mem<f32>(v4 + 136);
          v9 = mem<f32>(v4 + 140);
          goto LABEL_15;
        }
        v6 = P((f32*)(G<s32>(0x805ABDF8) + 43896 * mem<u32>(v4 + 144) + 72));
        v7 = mem<f32>(v6);
        v8 = mem<f32>(v6 + (1));
        v9 = mem<f32>(v6 + (2));
      }
    }
LABEL_15:
    v15 = mem<s16>(a2 + (4)) ^ 0x80000000;
    v10 = (f32)((f32)v7 + (f32)((f64)(s32)(mem<s16>(a2 + (3)))));
    v17 = mem<s16>(a2 + (5)) ^ 0x80000000;
    v11 = (f32)((f32)v8 + (f32)((f64)(s32)(((u32)(s64)(v15)) ^ 0x80000000)));
    v12 = (f32)((f32)v9 + (f32)((f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000)));
LABEL_17:
    mem<f32>(v4 + 72) = v10;
    mem<f32>(v4 + 76) = v11;
    mem<f32>(v4 + 80) = v12;
  }
  return a2;
}

// 80121920 sub_80121920
s32 sub_80121920(s32 a1, s32 a2, s32 a3, u32 a4) {
  if ( a4 < 8 )
    mem<u32>(G<s32>(0x805ABDF8) + 43896 * a4 + 52) = P(mem<s16>(a2 + 4));
  return a2;
}

// 80121954 sub_80121954
s32 sub_80121954(s32 a1, s32 a2, s32 a3, u32 a4) {
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;

  if ( a4 < 8 )
  {
    v4 = 0;
    v5 = G<s32>(0x805ABDF8);
    v6 = mem<u32>(G<s32>(0x805ABDF8) + 614720);
    v7 = v6;
    if ( v6 > 0 )
    {
      do
      {
        if ( mem<s16>(a2 + 4) == mem<s16>(G<s32>(0x805ABDF8) + 43896 * mem<u32>(v5 + 614724) + 2) )
          break;
        v5 += 4;
        ++v4;
        --v7;
      }
      while ( v7 );
    }
    if ( v4 != v6 )
      mem<u16>(G<s32>(0x805ABDF8) + 43896 * a4 + 4) = P(mem<u16>(a2 + 6));
  }
  return a2;
}

// 801219E0 sub_801219E0
s32 sub_801219E0(s32 a1, s32 a2, s32 a3, u32 a4) {
  if ( a4 < 8 )
    mem<u16>(G<s32>(0x805ABDF8) + 43896 * a4 + 4) = P(mem<u16>(a2 + 4));
  return a2;
}

// 80121A14 act_dir_move__FP8SEQ_CTRLP11BTL_SEQ_TBLP7task_sti
s32 act_dir_move(u8* a1, u8* a2, task_st* t, s32 a4) {
    s32 v4 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    f32* v9 = nullptr;
    s16 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    f32* v13 = nullptr;

  v4 = 43896 * a4;
  v7 = G<s32>(0x805ABDF8) + 43896 * a4;
  if ( a4 < 0 )
  {
    at<u16>(a1, 80) = 0;
  }
  else
  {
    at<u16>(a1, 80) = 1;
    v8 = at<s16>(a2, 4);
    v9 = P((f32*)(G<s32>(0x805ABDF8) + v4));
    v10 = mem<u16>(G<s32>(0x805ABDF8) + v4 + 150);
    if ( v8 == 1 )
    {
      v13 = P((f32*)(G<s32>(0x805ABDF8) + 43896 * mem<u32>(v7 + 144) + 72));
      v11 = mem<f32>(v13);
      v12 = mem<f32>(v13 + (2));
    }
    else if ( at<u16>(a2, 4) )
    {
      v11 = mem<f32>(v9 + (15));
      v12 = mem<f32>(v9 + (17));
    }
    else
    {
      v11 = mem<f32>(v9 + (33));
      v12 = mem<f32>(v9 + (35));
    }
    if ( v8 > 2 )
    {
      if ( a4 >= 3 )
        at<u16>(a1, 82) = 0x4000;
      else
        at<u16>(a1, 82) = -16384;
    }
    else
    {
      at<u16>(a1, 82) = P(get_atan2( (f32)((f32)v11 - mem<f32>(G<s32>(0x805ABDF8) + v4 + 72)), (f32)((f32)v12 - mem<f32>(G<s32>(0x805ABDF8) + v4 + 80))));
    }
    at<u16>(a1, 82) += at<u16>(a2, 8);
    at<u16>(a1, 84) = P(at<u32>(a1, 92));
    at<u16>(a1, 86) = P(static_cast<u16>(at<u32>(a1, 92)) + at<u16>(a2, 6) - 1);
    at<u16>(a1, 88) = P((s16)(at<u16>(a1, 82) - v10) / at<s16>(a2, 6));
  }
  return (s32)a2;
}

// 80121BBC act_move_y__FP8SEQ_CTRLP11BTL_SEQ_TBLP7task_sti
s32 act_move_y(u8* a1, u8* a2, task_st* t, s32 a4) {
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    f64 v16 = 0;
    f64 v18 = 0;
    f64 v19 = 0;
    f64 v21 = 0;
    f64 v22 = 0;
    f64 v23 = 0;
    f64 v24 = 0;
    f64 v25 = 0;

  v4 = G<s32>(0x805ABDF8);
  v5 = 43896 * a4;
  at<u16>(a1, 38) = P(at<u16>(a2, 4));
  v6 = v4 + 43896 * a4;
  if ( at<u16>(a2, 4) != 2 )
  {
    v14 = at<s16>(a2, 6);
    v15 = mem<u32>(v6 + 144);
    if ( v14 == 3 )
    {
      v16 = mem<f32>(G<s32>(0x805ABDF8) + v5 + 64);
    }
    else if ( v14 >= 3 )
    {
      if ( v14 > 4 )
      {
LABEL_15:
        v16 = mem<f32>(G<s32>(0x805ABDF8) + v5 + 136);
        goto LABEL_16;
      }
      v16 = mem<f32>(G<s32>(0x805ABDF8) + 43896 * v15 + 76);
    }
    else if ( v14 == 1 )
    {
      v16 = mem<f32>(G<s32>(0x805ABDF8) + v5 + 76);
    }
    else if ( v14 >= 1 )
    {
      v16 = 0.0f;
    }
    else
    {
      if ( v14 < 0 )
        goto LABEL_15;
      v16 = mem<f32>(G<s32>(0x805ABDF8) + 43896 * v15 + 76);
    }
LABEL_16:
    v25 = at<s16>(a2, 10) ^ 0x80000000;
    v18 = mem<f32>(G<s32>(0x805ABDF8) + v5 + 76);
    v19 = (f32)((f32)v16 + (f32)((f64)(s32)(((u32)(s64)(v25)) ^ 0x80000000)));
    at<u16>(a1, 42) = P(at<u32>(a1, 92) + at<u16>(a2, 14) - 1);
    at<f32>(a1, 48) = v19;
    v23 = at<s16>(a2, 14) ^ 0x80000000;
    at<f32>(a1, 60) = (f32)((f32)v19 - (f32)v18) / (f32)((f64)(s32)(((u32)(s64)(v23)) ^ 0x80000000));
    return (s32)a2;
  }
  v7 = at<s16>(a2, 10);
  v22 = v7 ^ 0x80000000;
  at<u16>(a1, 42) = P(at<u32>(a1, 92) + v7 - 1);
  v9 = 0.5f;
  v10 = 1000.0f;
  v21 = at<s16>(a2, 8) ^ 0x80000000;
  v11 = 60.0f;
  v12 = 2.0f;
  at<f32>(a1, 48) = (f64)(s32)(((u32)(s64)(v21)) ^ 0x80000000);
  v24 = at<s16>(a2, 6) ^ 0x80000000;
  v13 = (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v22)) ^ 0x80000000)) * (f32)v9) / (f32)v11);
  at<f32>(a1, 72) = (f32)((f32)v12 * (f32)((f32)((f64)(s32)(((u32)(s64)(v24)) ^ 0x80000000)) / (f32)v10)) / (f32)((f32)v13 * (f32)v13);
  at<f32>(a1, 60) = -(f32)((f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v22)) ^ 0x80000000)) * (f32)v9) * at<f32>(a1, 72)) / (f32)v11);
  return (s32)a2;
}

// 80121DA0 act_move_xz__FP8SEQ_CTRLP11BTL_SEQ_TBLP7task_sti
s32 act_move_xz(u8* a1, u8* a2, task_st* t, s32 a4) {
    alignas(8) u8 frame_[80] = {};  // original stack layout
    Vec& v44 = *reinterpret_cast<Vec*>(frame_ + 8);
    Vec& v45 = *reinterpret_cast<Vec*>(frame_ + 20);
    s64& v46 = *reinterpret_cast<s64*>(frame_ + 32);
    s64& v47 = *reinterpret_cast<s64*>(frame_ + 40);
    s32 v6 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    f32* v12 = nullptr;
    f64 v13 = 0;
    f64 v14 = 0;
    f32* v15 = nullptr;
    f32* v16 = nullptr;
    f32* v17 = nullptr;
    f64 v18 = 0;
    f64 v19 = 0;
    s32 v20 = 0;
    f32* v21 = nullptr;
    f64 v22 = 0;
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
    f64 v33 = 0;
    f64 v34 = 0;
    f64 v35 = 0;
    f64 v36 = 0;
    f64 v37 = 0;
    f64 v38 = 0;
    f64 v39 = 0;
    f64 v40 = 0;
    f64 v41 = 0;

  v6 = G<s32>(0x805ABDF8);
  at<u16>(a1, 36) = P(at<u16>(a2, 4));
  v8 = 43896 * a4;
  v9 = at<s16>(a2, 6);
  v10 = v6 + 43896 * a4;
  if ( v9 != 4 )
  {
    v11 = at<s16>(a2, 12);
    if ( v9 == 3 )
    {
      v16 = P((f32*)(G<s32>(0x805ABDF8) + v8 + 60));
      v13 = mem<f32>(v16);
      v14 = mem<f32>(v16 + (2));
    }
    else
    {
      if ( v9 >= 3 )
        goto LABEL_13;
      if ( v9 == 1 )
      {
        v15 = P((f32*)(G<s32>(0x805ABDF8) + v8 + 72));
        v13 = mem<f32>(v15);
        v14 = mem<f32>(v15 + (2));
      }
      else if ( v9 >= 1 )
      {
        v14 = 0.0f;
        v13 = 0.0f;
      }
      else
      {
        if ( v9 < 0 )
        {
LABEL_13:
          v17 = P((f32*)(G<s32>(0x805ABDF8) + v8 + 132));
          v13 = mem<f32>(v17);
          v14 = mem<f32>(v17 + (2));
          goto LABEL_14;
        }
        v12 = P((f32*)(G<s32>(0x805ABDF8) + 43896 * mem<u32>(v10 + 144) + 72));
        v13 = mem<f32>(v12);
        v14 = mem<f32>(v12 + (2));
      }
    }
LABEL_14:
    v46 = (u32)(at<s16>(a2, 8) ^ 0x80000000);
    v47 = v11 ^ 0x80000000;
    v18 = (f32)((f32)v13 + (f32)((f64)(s32)(((u32)(s64)(v46)) ^ 0x80000000)));
    v19 = (f32)((f32)v14 + (f32)((f64)(s32)(((u32)(s64)(v47)) ^ 0x80000000)));
    goto LABEL_16;
  }
  v20 = at<s16>(a2, 10);
  v21 = P((f32*)(G<s32>(0x805ABDF8) + 43896 * mem<u32>(v10 + 144) + 72));
  v22 = mem<f32>(v21);
  v23 = mem<f32>(v21 + (2));
  v47 = (u32)(at<s16>(a2, 8) ^ 0x80000000);
  v46 = v20 ^ 0x80000000;
  v18 = (f32)((f32)v22 + (f32)((f64)(s32)(((u32)(s64)(v47)) ^ 0x80000000)));
  v19 = (f32)((f32)v23 + (f32)((f64)(s32)(((u32)(s64)(v46)) ^ 0x80000000)));
LABEL_16:
  at<f32>(a1, 44) = v18;
  at<f32>(a1, 52) = v19;
  v24 = mem<f32>(G<s32>(0x805ABDF8) + v8 + 72);
  v25 = mem<f32>(G<s32>(0x805ABDF8) + v8 + 80);
  at<u16>(a1, 40) = P(at<u32>(a1, 92) + at<u16>(a2, 14) - 1);
  v26 = at<s16>(a2, 4);
  v27 = at<s16>(a2, 14);
  if ( v26 == 2 )
  {
    v34 = (f32)(at<f32>(a1, 44) - (f32)v24);
    v47 = v27 ^ 0x80000000;
    v35 = 2.0f;
    v45.x = (f32)v34 / 1000.0f;
    v37 = (f32)((f32)((f64)(s32)(((u32)(s64)(v47)) ^ 0x80000000)) / 60.0f);
    v38 = (f32)((f32)v37 * (f32)v37);
    v36 = 0.0f;
    v45.z = (f32)(at<f32>(a1, 52) - (f32)v25) / 1000.0f;
    at<f32>(a1, 68) = (f32)(2.0f * v45.x) / (f32)v38;
    at<f32>(a1, 76) = (f32)((f32)v35 * v45.z) / (f32)v38;
    at<f32>(a1, 56) = v36;
    at<f32>(a1, 64) = v36;
  }
  else if ( v26 == 1 )
  {
    if ( at<u16>(a2, 6) == 4 )
      v27 = at<s16>(a2, 12);
    v28 = (f32)(at<f32>(a1, 44) - (f32)v24);
    v45.x = at<f32>(a1, 44) - (f32)v24;
    v45.y = 0.0f;
    v29 = (f32)(at<f32>(a1, 52) - (f32)v25);
    v45.z = at<f32>(a1, 52) - (f32)v25;
    v30 = get_sqrt((f32)((f32)((f32)v28 * (f32)v28) + (f32)((f32)v29 * (f32)v29)));
    v47 = v27 ^ 0x80000000;
    v31 = (f32)((f32)v30 / (f32)((f64)(s32)(((u32)(s64)(v47)) ^ 0x80000000)));
    PSVECNormalize(P(&v45), P(&v44));
    PSVECScale(P(&v44), P(&v44), v31);
    at<f32>(a1, 56) = v44.x;
    at<f32>(a1, 64) = v44.z;
    if ( at<u16>(a2, 6) == 4 )
    {
      v47 = (u32)((at<s16>(a2, 14) - at<s16>(a2, 12)) ^ 0x80000000);
      v32 = at<f32>(a1, 44);
      v46 = v47;
      v33 = (f32)((f64)(s32)(((u32)(s64)(v47)) ^ 0x80000000));
      at<f32>(a1, 44) = ppc_fmadds(v44.x, (f32)((f64)(s32)(((u32)(s64)(v47)) ^ 0x80000000)), (f32)v32);
      at<f32>(a1, 52) = ppc_fmadds(v44.z, (f32)v33, at<f32>(a1, 52));
    }
  }
  else
  {
    v39 = (f32)(at<f32>(a1, 44) - (f32)v24);
    v47 = v27 ^ 0x80000000;
    v40 = 2.0f;
    v45.x = (f32)v39 / 1000.0f;
    v41 = (f32)((f32)((f64)(s32)(((u32)(s64)(v47)) ^ 0x80000000)) / 60.0f);
    v45.z = (f32)(at<f32>(a1, 52) - (f32)v25) / 1000.0f;
    at<f32>(a1, 68) = (f32)(2.0f * v45.x) / (f32)((f32)v41 * (f32)v41);
    at<f32>(a1, 76) = (f32)((f32)v40 * v45.z) / (f32)((f32)v41 * (f32)v41);
    at<f32>(a1, 56) = at<f32>(a1, 68) * (f32)v41;
    at<f32>(a1, 64) = at<f32>(a1, 76) * (f32)v41;
  }
  return (s32)a2;
}

// 80122260 act_xorder_appear__FP8SEQ_CTRLP11BTL_SEQ_TBLP7task_sti
s32 act_xorder_appear(u8* a1, u8* a2, task_st* t, s32 a4) {
    alignas(8) u8 frame_[168] = {};  // original stack layout
    s32 (&v32)[4] = *reinterpret_cast<s32 (*)[4]>(frame_ + 8);
    s32 (&v33)[4] = *reinterpret_cast<s32 (*)[4]>(frame_ + 24);
    s32 (&v34)[32] = *reinterpret_cast<s32 (*)[32]>(frame_ + 40);
    s32& v35 = *reinterpret_cast<s32*>(frame_ + 72);
    s32 v5 = 0;
    s32* v6 = nullptr;
    s32* v7 = nullptr;
    s32* v8 = nullptr;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32* v12 = nullptr;
    s32 i = 0;
    s32 v14 = 0;
    s32 j = 0;
    s32* v16 = nullptr;
    s32* v17 = nullptr;
    s32* v18 = nullptr;
    s32 v19 = 0;
    s32 v20 = 0;
    s32 k = 0;
    s32 m = 0;
    s32 v23 = 0;
    s32* v24 = nullptr;
    s32 v25 = 0;
    s32* v26 = nullptr;
    s32 v27 = 0;
    s32* v28 = nullptr;
    s32 v29 = 0;
    s32 n = 0;

  v5 = mem<u32>(G<s32>(0x805ABDF8) + 614692);
  if ( v5 == 1 )
  {
    v6 = P(v32);
    v7 = P(v33);
    v8 = P(v32);
    v9 = 0;
    v10 = 0;
    v11 = 0;
    do
    {
      if ( b_life_check(v10) )
      {
        mem<s32>(v8++) = P(v10);
        ++v9;
        mem<s32>(v7++) = P(7 - mem<s16>(G<s32>(0x805ABDF8) + v11 + 2));
      }
      ++v10;
      v11 += 43896;
    }
    while ( v10 < 3 );
    btl_sort(P(v33), P(v32), v9);
    v12 = P(v32);
    for ( i = 0; i < v9; ++i )
    {
      b_get_status(P(v34), mem<s16>(G<s32>(0x805ABDF8) + 43896 * mem<s32>(v12) + 2));
      v14 = mem<s32>(v12++);
      v33[v14] = v35;
    }
    btl_sort(P(v33), P(v32), v9);
    for ( j = 0; j < v9; ++j )
    {
      mem<u32>(G<s32>(0x805ABDF8) + 43896 * mem<s32>(v6) + 280) = P(j + 3);
      b_speed_set(20, P((u8*)(G<s32>(0x805ABDF8) + 43896 * mem<s32>(v6++))));
    }
  }
  else if ( v5 == 2 )
  {
    v16 = P(v32);
    v17 = P(v32);
    v18 = P(v33);
    v19 = 131688;
    v20 = 0;
    for ( k = 3; k < 7; ++k )
    {
      if ( b_life_check(k) )
      {
        mem<s32>(v17++) = P(k);
        ++v20;
        mem<s32>(v18++) = P(mem<u32>(G<s32>(0x805ABDF8) + v19 + 368));
      }
      v19 += 43896;
    }
    btl_sort(P(v33), P(v32), v20);
    for ( m = 0; m < v20; ++m )
    {
      mem<u32>(G<s32>(0x805ABDF8) + 43896 * mem<s32>(v16) + 280) = P(m + 3);
      b_speed_set(20, P((u8*)(G<s32>(0x805ABDF8) + 43896 * mem<s32>(v16++))));
    }
  }
  if ( mem<u16>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 46) != 100 )
  {
    v23 = 0;
    v24 = P(v32);
    v25 = 0;
    v26 = P(v33);
    v27 = 0;
    v28 = P(v32);
    do
    {
      if ( b_life_check(v25) && pl_fm_equip_check(mem<s16>(G<s32>(0x805ABDF8) + v27 + 2), 89) )
      {
        b_get_status(P(v34), mem<s16>(G<s32>(0x805ABDF8) + v27 + 2));
        v29 = v35;
        ++v23;
        mem<s32>(v28++) = P(v25);
        mem<s32>(v26++) = P(v29);
      }
      ++v25;
      v27 += 43896;
    }
    while ( v25 < 3 );
    btl_sort(P(v33), P(v32), v23);
    for ( n = 0; n < v23; ++n )
    {
      mem<u32>(G<s32>(0x805ABDF8) + 43896 * mem<s32>(v24) + 280) = P(n);
      b_speed_set(20, P((u8*)(G<s32>(0x805ABDF8) + 43896 * mem<s32>(v24++))));
    }
  }
  mem<u32>(G<s32>(0x805ABDF8) + 614876) = 20;
  make_speed_reel(P(mem<u32>(G<s32>(0x805ABDF8) + 614876)));
  b_set_def_speed_reel();
  b_xorder_init();
  mem<u32>(G<s32>(0x805ABDF8) + 1921536) |= 1u;
  mem<u32>(G<s32>(0x805ABDF8) + 614600) |= 4u;
  mem<u32>(G<s32>(0x805ABDF8) + 614624) = 1;
  mem<u32>(G<s32>(0x805ABDF8) + 1921556) = 2;
  mem<u32>(G<s32>(0x805ABDF8) + 1921544) = -1;
  return (s32)a2;
}

// 80122608 act_fin__FP8SEQ_CTRLP11BTL_SEQ_TBLP7task_sti
s32 act_fin(u8* a1, u8* a2, task_st* t, s32 a4) {
    s32 v6 = 0;
    s16 v7 = 0;
    s32 v8 = 0;
    s16 v9 = 0;

  v6 = G<s32>(0x805ABDF8) + 43896 * a4;
  if ( a4 >= 0 )
  {
    if ( a4 >= 3 )
    {
      mem<u32>(v6 + 42796) &= ~t->at<u32>(164);
      if ( at<u16>(a2, 4) )
      {
        v8 = mem<s16>(v6 + 234);
        if ( mem<s16>(v6 + 232) != v8 )
        {
          mem<u16>(v6 + 232) = P(v8);
          B_EM_SET_ANIM( P((u8*)v6), mem<s16>(v6 + 232), -mem<s16>((u32)((gc<u8>(0x8031D2F0))) + 2 * (52 * mem<s16>(v6 + 2) + 29)), 1);
        }
      }
      v9 = at<u16>(a2, 6);
      if ( v9 >= 0 )
        mem<u16>(v6 + 6) = P(v9);
      if ( at<u16>(a2, 8) )
        mem<u32>(t) = reinterpret_cast<u32>(&enemy_main_task);
    }
    else
    {
      mem<u32>(v6 + 42796) &= ~t->at<u32>(148);
      if ( at<u16>(a2, 4) )
      {
        if ( mem<u32>(v6 + 580) )
        {
          mem<u16>(v6 + 232) = 12;
          mem<u16>(mem<u32>(v6 + 252) + 8) = P(mem<u16>(v6 + 232));
          mem<u16>(mem<u32>(v6 + 252) + 12) = -11;
          mem<u16>(mem<u32>(v6 + 252) + 14) = 1;
          set_chr_anim(P(mem<u32>(v6 + 252)));
        }
        else if ( mem<s16>(v6 + 232) != b_get_pl_fwmt(P((u8*)v6)) )
        {
          mem<u16>(v6 + 232) = P(b_get_pl_fwmt(P((u8*)v6)));
          mem<u16>(mem<u32>(v6 + 252) + 8) = P(mem<u16>(v6 + 232));
          mem<u16>(mem<u32>(v6 + 252) + 12) = -11;
          mem<u16>(mem<u32>(v6 + 252) + 14) = 1;
          set_chr_anim(P(mem<u32>(v6 + 252)));
        }
      }
      v7 = at<u16>(a2, 6);
      if ( v7 >= 0 )
        mem<u16>(v6 + 6) = P(v7);
      if ( at<u16>(a2, 8) )
        mem<u32>(t) = reinterpret_cast<u32>(&player_task);
    }
  }
  return (s32)a2;
}

// 801227D0 act_dir_y__FP8SEQ_CTRLP11BTL_SEQ_TBLP7task_sti
s32 act_dir_y(u8* a1, u8* a2, task_st* t, s32 a4) {
    f64 v4 = 0;
    f64 v5 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s16 atan2__Fff = 0;
    f64 v12 = 0;

  v7 = G<s32>(0x805ABDF8) + 43896 * a4;
  v8 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(v7 + 144);
  if ( a4 >= 0 )
  {
    v9 = at<s16>(a2, 4);
    if ( (u16)v9 )
    {
      switch ( v9 )
      {
        case 1:
          v5 = mem<f32>(v8 + 60);
          v4 = mem<f32>(v8 + 68);
          break;
        case 2:
          v5 = mem<f32>(v7 + 60);
          v4 = mem<f32>(v7 + 68);
          break;
        case 3:
          v12 = at<s16>(a2, 8) ^ 0x80000000;
          v5 = (f32)((f64)(s32)(((u32)(s64)(v12)) ^ 0x80000000));
          v4 = (f32)((f64)(s32)(at<s16>(a2, 12)));
          break;
      }
      atan2__Fff = get_atan2((f32)((f32)v5 - mem<f32>(v7 + 72)), (f32)((f32)v4 - mem<f32>(v7 + 80)));
    }
    else if ( a4 >= 3 )
    {
      atan2__Fff = 0x4000;
    }
    else
    {
      atan2__Fff = -16384;
    }
    mem<u16>(v7 + 150) = P(atan2__Fff + at<u16>(a2, 6));
  }
  return (s32)a2;
}

// 801228D8 sub_801228D8
s32 sub_801228D8(s32 a1, s32 a2, s32 a3, s32 a4) {
    s32 v6 = 0;
    f32* v7 = nullptr;
    s32 v8 = 0;
    s16 atan2__Fff = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    f64 v16 = 0;

  v6 = G<s32>(0x805ABDF8) + 43896 * a4;
  v7 = P((f32*)(G<s32>(0x805ABDF8) + 43896 * mem<u32>(v6 + 144)));
  if ( a4 >= 0 )
  {
    v8 = mem<s16>(a2 + 4);
    if ( (u16)v8 )
    {
      if ( v8 == 1 )
      {
        v10 = mem<f32>(v7 + (15));
        v11 = mem<f32>(v7 + (16));
        v12 = mem<f32>(v7 + (17));
      }
      else
      {
        v10 = mem<f32>(v6 + 60);
        v11 = mem<f32>(v6 + 64);
        v12 = mem<f32>(v6 + 68);
      }
      v13 = (f32)((f32)v12 - mem<f32>(v6 + 80));
      v14 = (f32)((f32)v10 - mem<f32>(v6 + 72));
      v15 = (f32)((f32)v11 - mem<f32>(v6 + 76));
      v16 = get_sqrt((f32)ppc_fmadds((f32)v14, (f32)v14, (f32)((f32)v13 * (f32)v13)));
      atan2__Fff = get_atan2(-v15, v16);
    }
    else
    {
      atan2__Fff = 0;
    }
    mem<u16>(v6 + 148) = P(atan2__Fff + mem<u16>(a2 + 6));
  }
  return a2;
}

// 801229CC sub_801229CC
s32 sub_801229CC(u32* a1, s32 a2, s32 a3, s32 a4) {
  if ( a4 < 0 || mem<s16>(mem<u32>(G<s32>(0x805ABDF8) + 43896 * a4 + 252) + 12) == mem<s16>(mem<u32>(G<s32>(0x805ABDF8) + 43896 * a4 + 252) + 16) - 1 )
  {
    return a2;
  }
  mem<u32>(a1) -= 16;
  --mem<u32>(a1 + (23));
  return 0;
}

// 80122A28 sub_80122A28
s32 sub_80122A28(u32* a1, s32 a2, s32 a3, s32 a4) {
  if ( a4 < 0 || mem<s16>(mem<u32>(G<s32>(0x805ABDF8) + 43896 * a4 + 252) + 12) == mem<s16>(a2 + 4) )
    return a2;
  mem<u32>(a1) -= 16;
  --mem<u32>(a1 + (23));
  return 0;
}

// 80122A80 act_motion__FP8SEQ_CTRLP11BTL_SEQ_TBLP7task_sti
s32 act_motion(u8* a1, u8* a2, task_st* t, s32 a4) {
    s32 v5 = 0;
    s16 v6 = 0;
    s16 v7 = 0;

  v5 = G<s32>(0x805ABDF8) + 43896 * a4;
  if ( a4 >= 0 )
  {
    if ( a4 >= 3 )
    {
      v7 = at<u16>(a2, 4);
      if ( v7 )
        mem<u16>(v5 + 232) = P(v7);
      else
        mem<u16>(v5 + 232) = P(mem<u16>(v5 + 234));
      B_EM_SET_ANIM( P((u8*)v5), mem<s16>(v5 + 232), at<s16>(a2, 6), at<s16>(a2, 8));
    }
    else
    {
      v6 = at<u16>(a2, 4);
      if ( v6 )
      {
        mem<u16>(v5 + 232) = P(v6);
        mem<u16>(mem<u32>(v5 + 252) + 8) = P(mem<u16>(v5 + 232));
        mem<u16>(mem<u32>(v5 + 252) + 12) = P(at<u16>(a2, 6));
        mem<u16>(mem<u32>(v5 + 252) + 14) = P(at<u16>(a2, 8));
        set_chr_anim(P(mem<u32>(v5 + 252)));
      }
      else
      {
        if ( mem<u32>(v5 + 580) )
        {
          mem<u16>(v5 + 232) = 12;
          mem<u16>(mem<u32>(v5 + 252) + 8) = P(mem<u16>(v5 + 232));
          mem<u16>(mem<u32>(v5 + 252) + 12) = -11;
          mem<u16>(mem<u32>(v5 + 252) + 14) = 1;
        }
        else
        {
          mem<u16>(v5 + 232) = P(b_get_pl_fwmt(P((u8*)(G<s32>(0x805ABDF8) + 43896 * a4))));
          mem<u16>(mem<u32>(v5 + 252) + 8) = P(mem<u16>(v5 + 232));
          mem<u16>(mem<u32>(v5 + 252) + 12) = P(at<u16>(a2, 6));
          mem<u16>(mem<u32>(v5 + 252) + 14) = P(at<u16>(a2, 8));
        }
        set_chr_anim(P(mem<u32>(v5 + 252)));
      }
    }
  }
  return (s32)a2;
}

// 80122BC8 act_effect_color__FP8SEQ_CTRLP11BTL_SEQ_TBLP7task_sti
s32 act_effect_color(u8* a1, u8* a2, task_st* t, s32 a4) {
    s32 v5 = 0;
    f64 v6 = 0;

  v5 = G<s32>(0x805ABDF8) + 43896 * a4;
  if ( (u32)a4 <= 6 )
  {
    v6 = 0.0f;
    mem<u32>(v5 + 42596) = P(mem<u32>(G<s32>(0x805ABDF8) + 614648));
    make_efc(at<s16>(a2, 4), P(v5 + 156), P(v5 + 42596), P(v5 + 42600), P(t), v6, v6, v6, 1.0f);
  }
  return (s32)a2;
}

// 80122C50 act_effect_type2__FP8SEQ_CTRLP11BTL_SEQ_TBLP7task_sti
s32 act_effect_type2(u8* a1, u8* a2, task_st* t, s32 a4) {
    f32* v5 = nullptr;

  if ( (u32)a4 <= 6 )
  {
    v5 = P((f32*)(G<s32>(0x805ABDF8) + 43896 * a4));
    make_efc(at<s16>(a2, 4), P(v5 + 39), 0, P(v5 + 10650), P(t), mem<f32>(v5 + (18)), mem<f32>(v5 + (19)), mem<f32>(v5 + (20)), 1.0f);
  }
  return (s32)a2;
}

// 80122CCC sub_80122CCC
s32 sub_80122CCC(s32 a1, s32 a2, s32 a3, u32 a4) {
    s32 v5 = 0;
    f64 v6 = 0;

  v5 = G<s32>(0x805ABDF8) + 43896 * a4;
  if ( a4 <= 6 )
  {
    v6 = 0.0f;
    mem<u32>(v5 + 42596) = P(mem<s16>(a2 + 6));
    make_efc(mem<s16>(a2 + 4), P(v5 + 156), P(v5 + 42596), P(v5 + 42600), P(a3), v6, v6, v6, 1.0f);
  }
  return a2;
}

// 80122D54 sub_80122D54
s32 sub_80122D54(u32* a1, s32 a2) {
    s32 v2 = 0;
    u16* v3 = nullptr;

  v2 = 4;
  v3 = P((u16*)(G<s32>(0x805ABDF8) + 131688));
  do
  {
    if ( (mem<u16>(v3) & 1) != 0 && mem<s16>(a2 + 4) != (s16)mem<u16>(v3 + (3)) )
    {
      mem<u32>(a1) -= 16;
      --mem<u32>(a1 + (23));
      return 0;
    }
    v3 += 21948;
    --v2;
  }
  while ( v2 );
  return a2;
}

// 80122DB8 sub_80122DB8
s32 sub_80122DB8(u32* a1, s32 a2) {
    u16* v2 = nullptr;
    s32 v3 = 0;

  v2 = P((u16*)G<s32>(0x805ABDF8));
  v3 = 3;
  do
  {
    if ( (mem<u16>(v2) & 1) != 0 && mem<s16>(a2 + 4) != (s16)mem<u16>(v2 + (3)) )
    {
      mem<u32>(a1) -= 16;
      --mem<u32>(a1 + (23));
      return 0;
    }
    v2 += 21948;
    --v3;
  }
  while ( v3 );
  return a2;
}

// 80122E14 sub_80122E14
s32 sub_80122E14(s32 a1, s32 a2) {
  if ( (mem<u16>(G<s32>(0x805ABDF8)) & 1) != 0 )
  {
    mem<u16>(G<s32>(0x805ABDF8) + 6) = P(mem<u16>(a2 + 4));
    mem<u16>(G<s32>(0x805ABDF8) + 8) = P(mem<u16>(a2 + 6));
  }
  if ( (mem<u16>(G<s32>(0x805ABDF8) + 43896) & 1) != 0 )
  {
    mem<u16>(G<s32>(0x805ABDF8) + 43902) = P(mem<u16>(a2 + 4));
    mem<u16>(G<s32>(0x805ABDF8) + 43904) = P(mem<u16>(a2 + 6));
  }
  if ( (mem<u16>(G<s32>(0x805ABDF8) + 87792) & 1) != 0 )
  {
    mem<u16>(G<s32>(0x805ABDF8) + 87798) = P(mem<u16>(a2 + 4));
    mem<u16>(G<s32>(0x805ABDF8) + 87800) = P(mem<u16>(a2 + 6));
  }
  return a2;
}

// 80122EAC sub_80122EAC
s32 sub_80122EAC(s32 a1, s32 a2) {
  if ( (mem<u16>(G<s32>(0x805ABDF8) + 131688) & 1) != 0 )
  {
    mem<u16>(G<s32>(0x805ABDF8) + 131694) = P(mem<u16>(a2 + 4));
    mem<u16>(G<s32>(0x805ABDF8) + 131696) = P(mem<u16>(a2 + 6));
  }
  if ( (mem<u16>(G<s32>(0x805ABDF8) + 0x2ADE0) & 1) != 0 )
  {
    mem<u16>(G<s32>(0x805ABDF8) + 0x2ADE0 + 6) = P(mem<u16>(a2 + 4));
    mem<u16>(G<s32>(0x805ABDF8) + 0x2ADE8) = P(mem<u16>(a2 + 6));
  }
  if ( (mem<u16>(G<s32>(0x805ABDF8) + 0x35958) & 1) != 0 )
  {
    mem<u16>(G<s32>(0x805ABDF8) + 0x35958 + 6) = P(mem<u16>(a2 + 4));
    mem<u16>(G<s32>(0x805ABDF8) + 0x35960) = P(mem<u16>(a2 + 6));
  }
  if ( (mem<u16>(G<s32>(0x805ABDF8) + 0x404D0) & 1) != 0 )
  {
    mem<u16>(G<s32>(0x805ABDF8) + 0x404D0 + 6) = P(mem<u16>(a2 + 4));
    mem<u16>(G<s32>(0x805ABDF8) + 0x404D8) = P(mem<u16>(a2 + 6));
  }
  return a2;
}

// 80122F84 sub_80122F84
s32 sub_80122F84(s32 a1, s32 a2, s32 a3, u32 a4) {
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;

  if ( a4 < 8 )
  {
    v4 = 0;
    v5 = G<s32>(0x805ABDF8);
    v6 = mem<u32>(G<s32>(0x805ABDF8) + 614720);
    v7 = v6;
    if ( v6 > 0 )
    {
      do
      {
        if ( mem<s16>(a2 + 4) == mem<s16>(G<s32>(0x805ABDF8) + 43896 * mem<u32>(v5 + 614724) + 2) )
          break;
        v5 += 4;
        ++v4;
        --v7;
      }
      while ( v7 );
    }
    if ( v4 != v6 )
    {
      if ( (mem<u16>(G<s32>(0x805ABDF8) + 131688) & 1) != 0 )
        mem<u16>(G<s32>(0x805ABDF8) + 131692) = P(mem<u16>(a2 + 6));
      if ( (mem<u16>(G<s32>(0x805ABDF8) + 0x2ADE0) & 1) != 0 )
        mem<u16>(G<s32>(0x805ABDF8) + 0x2ADE0 + 4) = P(mem<u16>(a2 + 6));
      if ( (mem<u16>(G<s32>(0x805ABDF8) + 0x35958) & 1) != 0 )
        mem<u16>(G<s32>(0x805ABDF8) + 0x35958 + 4) = P(mem<u16>(a2 + 6));
      if ( (mem<u16>(G<s32>(0x805ABDF8) + 0x404D0) & 1) != 0 )
        mem<u16>(G<s32>(0x805ABDF8) + 0x404D0 + 4) = P(mem<u16>(a2 + 6));
    }
  }
  return a2;
}

// 80123088 sub_80123088
s32 sub_80123088(s32 a1, s32 a2) {
  if ( (mem<u16>(G<s32>(0x805ABDF8) + 131688) & 1) != 0 )
    mem<u16>(G<s32>(0x805ABDF8) + 131692) = P(mem<u16>(a2 + 4));
  if ( (mem<u16>(G<s32>(0x805ABDF8) + 0x2ADE0) & 1) != 0 )
    mem<u16>(G<s32>(0x805ABDF8) + 0x2ADE0 + 4) = P(mem<u16>(a2 + 4));
  if ( (mem<u16>(G<s32>(0x805ABDF8) + 0x35958) & 1) != 0 )
    mem<u16>(G<s32>(0x805ABDF8) + 0x35958 + 4) = P(mem<u16>(a2 + 4));
  if ( (mem<u16>(G<s32>(0x805ABDF8) + 0x404D0) & 1) != 0 )
    mem<u16>(G<s32>(0x805ABDF8) + 0x404D0 + 4) = P(mem<u16>(a2 + 4));
  return a2;
}

// 80123120 act_cmp_enemy_all_disp__FP8SEQ_CTRLP11BTL_SEQ_TBLP7task_sti
s32 act_cmp_enemy_all_disp(u8* a1, u8* a2, task_st* t, s32 a4) {
  b_enemy_entry(P(t));
  return (s32)a2;
}

// 80123154 sub_80123154
s32 sub_80123154(s32 a1, s32 a2) {
    char v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;

  v2 = 0;
  v3 = 0;
  v4 = 7;
  do
  {
    if ( (mem<s16>(a2 + 6) & (1 << v2)) != 0 )
    {
      v5 = G<s32>(0x805ABDF8) + v3;
      if ( (mem<u16>(G<s32>(0x805ABDF8) + v3) & 1) != 0 )
      {
        v6 = mem<s16>(a2 + 4);
        if ( v6 == 1 )
        {
          mem<u16>(v5 + 46) = 0;
        }
        else if ( v6 == 2 )
        {
          mem<u16>(v5 + 46) = 255;
        }
        mem<u16>(G<s32>(0x805ABDF8) + v3 + 44) = P(mem<u16>(a2 + 4));
      }
    }
    ++v2;
    v3 += 43896;
    --v4;
  }
  while ( v4 );
  return a2;
}

// 801231DC sub_801231DC
s32 sub_801231DC(s32 a1, s32 a2) {
  if ( (mem<u16>(G<s32>(0x805ABDF8)) & 1) != 0 )
    mem<u16>(G<s32>(0x805ABDF8) + 4) = P(mem<u16>(a2 + 4));
  if ( (mem<u16>(G<s32>(0x805ABDF8) + 43896) & 1) != 0 )
    mem<u16>(G<s32>(0x805ABDF8) + 43900) = P(mem<u16>(a2 + 4));
  if ( (mem<u16>(G<s32>(0x805ABDF8) + 87792) & 1) != 0 )
    mem<u16>(G<s32>(0x805ABDF8) + 87796) = P(mem<u16>(a2 + 4));
  return a2;
}

// 80123248 act_player_entry__FP8SEQ_CTRLP11BTL_SEQ_TBLP7task_sti
s32 act_player_entry(u8* a1, u8* a2, task_st* t, s32 a4) {
    s32 v6 = 0;
    s32* v7 = nullptr;
    s32 v8 = 0;

  b_player_entry(P(t));
  b_fm_hz_check();
  v6 = mem<u8>(gc<u8>(0x804A3294));
  if ( mem<u8>(gc<u8>(0x804A3294)) > 3 )
    v6 = 3;
  v7 = P(&g_frameCount);
  v8 = 0;
  mem<u32>(G<s32>(0x805ABDF8) + 614704) = P(v6);
  while ( v8 < v6 )
  {
    b_player_to_fighter(v8, mem<s8>(reinterpret_cast<u8*>(v7) + 4661));
    b_make_player_task(v8, mem<s8>(reinterpret_cast<u8*>(v7) + 4661), P(t));
    v7 = P((s32*)((char*)v7 + 1));
    ++v8;
  }
  b_speed_reel_cheange_req();
  return (s32)a2;
}

// 801232F4 sub_801232F4
s32 sub_801232F4(s32 a1, s32 a2) {
  mem<u16>(a1 + 4) = 0;
  return a2;
}

// 80123304 act_camera_reset__FP8SEQ_CTRLP11BTL_SEQ_TBLP7task_sti
s32 act_camera_reset(u8* a1, u8* a2, task_st* t, s32 a4) {
  b_camera_reset();
  return (s32)a2;
}

// 80123334 act_camera_vib__FP8SEQ_CTRLP11BTL_SEQ_TBLP7task_sti
s32 act_camera_vib(u8* a1, u8* a2, task_st* t, s32 a4) {
  b_set_camera_vibration(at<u16>(a2, 4), at<u16>(a2, 6), at<u16>(a2, 8));
  return (s32)a2;
}

// 80123370 act_camera1__FP8SEQ_CTRLP11BTL_SEQ_TBLP7task_sti
s32 act_camera1(u8* a1, u8* a2, task_st* t, s32 a4) {
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;

  v5 = G<s32>(0x805ABDF8) + 43896 * a4;
  if ( a4 >= 0 )
  {
    if ( a4 >= 3 )
    {
      v6 = mem<u32>(v5 + 144);
      v7 = a4;
    }
    else
    {
      v7 = mem<u32>(v5 + 144);
      v6 = a4;
    }
  }
  else
  {
    v6 = 0;
    v7 = 0;
  }
  v8 = at<s16>(a2, 4);
  if ( (v8 & 0x8000u) == 0 )
    b_set_camera3(v8, at<s16>(a2, 6), v7, v6);
  else
    b_set_camera4(-v8, at<s16>(a2, 6), v7, v6);
  return (s32)a2;
}

// 8012340C act_stream__FP8SEQ_CTRLP11BTL_SEQ_TBLP7task_sti
s32 act_stream(u8* a1, u8* a2, task_st* t, s32 a4) {
  b_stream_start(at<s16>(a2, 4));
  return (s32)a2;
}

// 80123440 act_bgm__FP8SEQ_CTRLP11BTL_SEQ_TBLP7task_sti
s32 act_bgm(u8* a1, u8* a2, task_st* t, s32 a4) {
    s16* v5 = nullptr;

  if ( at<u16>(a2, 4) )
  {
    v5 = P(mem<u32>(G<s32>(0x805ABDF8) + 614548));
    if ( !mem<s16>(v5 + (2)) )
      b_stream_start(mem<s16>(v5));
  }
  else
  {
    Stream_Stop_All();
  }
  return (s32)a2;
}

// 801234A0 act_fade_wait__FP8SEQ_CTRLP11BTL_SEQ_TBLP7task_sti
s32 act_fade_wait(u8* a1, u8* a2, task_st* t, s32 a4) {
  if ( !check_fade() )
    return (s32)a2;
  mem<u32>(a1) -= 16;
  --at<u32>(a1, 92);
  return 0;
}

// 80123504 act_set_fade_color__FP8SEQ_CTRLP11BTL_SEQ_TBLP7task_sti
s32 act_set_fade_color(u8* a1, u8* a2, task_st* t, s32 a4) {
  set_fade_color(at<u16>(a2, 4), at<u16>(a2, 6), at<u16>(a2, 8));
  return (s32)a2;
}

// 8012354C act_fade_out__FP8SEQ_CTRLP11BTL_SEQ_TBLP7task_sti
s32 act_fade_out(u8* a1, u8* a2, task_st* t, s32 a4) {
  set_fade_out();
  return (s32)a2;
}

// 8012357C sub_8012357C
s32 sub_8012357C(s32 a1, s32 a2) {
  set_fade_in();
  return a2;
}

// 801235AC sub_801235AC
s32 sub_801235AC(u32* a1, s32 a2) {
  if ( mem<u32>(G<s32>(0x805ABDF8) + 1921704) )
    return a2;
  if ( g_word2090 == 2 )
  {
    g_word2090 = 0;
    return a2;
  }
  else
  {
    mem<u32>(a1) -= 16;
    --mem<u32>(a1 + (23));
    return 0;
  }
}

// 8012360C sub_8012360C
s32 sub_8012360C(s32 a1, s32 a2) {
  if ( !mem<u32>(G<s32>(0x805ABDF8) + 1921704) )
    g_word2090 = 1;
  return a2;
}

// 80123638 act_load_wait__FP8SEQ_CTRLP11BTL_SEQ_TBLP7task_sti
s32 act_load_wait(u8* a1, u8* a2, task_st* t, s32 a4) {
  if ( !arc_sync(0) )
    return (s32)a2;
  mem<u32>(a1) -= 16;
  --at<u32>(a1, 92);
  return 0;
}

// 801236A0 sub_801236A0
s32 sub_801236A0(s32 a1, s32 a2) {
  b_set_arc_tbl(mem<s16>(a2 + 4));
  load_arc(0);
  return a2;
}

// 801236DC sub_801236DC
s16* sub_801236DC(s32 a1, s16* a2) {
  mem<u32>(G<s32>(0x805ABDF8) + 614608) = P(mem<s16>(a2 + (2)));
  mem<u32>(G<s32>(0x805ABDF8) + 614612) = P(mem<s16>(a2 + (6)) | (mem<s16>(a2 + (5)) << 8) | (mem<s16>(a2 + (3)) << 24) | (mem<s16>(a2 + (4)) << 16));
  return a2;
}

// 80123728 sub_80123728
s16* sub_80123728(s32 a1, s16* a2) {
  mem<u32>(G<s32>(0x805ABDF8) + 614616) = P(mem<s16>(a2 + (2)));
  mem<u32>(G<s32>(0x805ABDF8) + 614620) = P(mem<s16>(a2 + (6)) | (mem<s16>(a2 + (5)) << 8) | (mem<s16>(a2 + (3)) << 24) | (mem<s16>(a2 + (4)) << 16));
  return a2;
}

// 80123774 sub_80123774
s32 sub_80123774(s32 a1, s32 a2) {
  mem<u32>(G<s32>(0x805ABDF8) + 614604) = 1;
  return a2;
}

// 8012378C sub_8012378C
s32 sub_8012378C(s32 a1, s32 a2) {
    u32 v2 = 0;

  if ( mem<u16>(a2 + 4) == 1 )
    v2 = mem<u32>(G<s32>(0x805ABDF8) + 614600) | 1;
  else
    v2 = mem<u32>(G<s32>(0x805ABDF8) + 614600) & 0xFFFFFFFE;
  mem<u32>(G<s32>(0x805ABDF8) + 614600) = P(v2);
  return a2;
}

// 801237CC act_se_off__FP8SEQ_CTRLP11BTL_SEQ_TBLP7task_sti
s32 act_se_off(u8* a1, u8* a2, task_st* t, s32 a4) {
  Se_Off(at<s16>(a2, 4), at<s16>(a2, 6));
  return (s32)a2;
}

// 80123804 act_se_on__FP8SEQ_CTRLP11BTL_SEQ_TBLP7task_sti
s32 act_se_on(u8* a1, u8* a2, task_st* t, s32 a4) {
    s32 v5 = 0;

  v5 = game_rand();
  Se_On(at<s16>(a2, 4), (s16)(at<u16>(a2, 6) + v5 % at<s16>(a2, 8)), 0);
  return (s32)a2;
}

// 8012385C b_seq__FP8SEQ_CTRLP7task_sti
s32 b_seq(u8* a1, task_st* t, s32 a3) {
    s32 v6 = 0;
    char* v7 = nullptr;
    char* str__FPce = nullptr;
    s32 v9 = 0;
    u32* v10 = nullptr;
    s32 i = 0;
    u32 v13 = 0;

  v6 = G<s32>(0x805ABDF8) + 43896 * a3;
  if ( at<s16>(a1, 98) < 256 )
  {
    str__FPce = P((char*)make_str("FREME %4d", at<u32>(a1, 92) - 2));
    print_dfont(32, 236, P(str__FPce), 0xFFFFFFFF, 17, 0);
  }
  else
  {
    v7 = P((char*)make_str("FREME %4d", at<u32>(a1, 92) - 2));
    print_dfont(32, 220, P(v7), 0xFFFFFFFF, 17, 0);
  }
  v9 = mem<u32>(a1);
  if ( mem<s16>(mem<u32>(a1)) == at<u32>(a1, 92) )
  {
    mem<u32>(a1) = v9 + 16;
    v10 = P((gc<u8>(0x803356D0)));
    for ( i = 0; ; ++i )
    {
      if ( mem<u32>(v10) == -1 )
        return v9;
      if ( mem<s16>(v9 + 2) == mem<u32>(v10) )
        break;
      v10 += 2;
    }
    v13 = mem<s32>(gc<u8>(0x803356D0) + 4 * (2 * i + 1));
    if ( v13 )
      return call_fn<s32>(v13, a1, v9, P(t), a3);
    else
      return v9;
  }
  else
  {
    if ( a3 < 0 )
      b_seq_idol(P(a1), P(mem<u32>(G<s32>(0x805ABDF8) + 614716)), a3);
    else
      b_seq_idol(P(a1), P(mem<u32>(v6 + 144)), a3);
    return 0;
  }
}

// 801239F8 b_seq_init__FP8SEQ_CTRLP11BTL_SEQ_TBLi
s32 b_seq_init(u8* a1, u8* a2, s32 a3) {
    s16 v3 = 0;
    s32 result = 0;

  v3 = a3;
  result = gc_memset(P((s32)a1), 0, 100);
  mem<u32>(a1) = a2;
  at<u16>(a1, 4) = 0;
  at<u16>(a1, 36) = 0;
  at<u16>(a1, 38) = 0;
  at<u16>(a1, 80) = 0;
  at<u16>(a1, 98) = P(v3);
  return result;
}
