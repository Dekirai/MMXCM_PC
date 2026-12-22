// ef100.o, ef102.o, ef103.o, ef104.o, ef105.o, ef106.o, ef107.o, ef108.o, ef109.o, ef112.o, ef114.o, ef115.o, ef116.o, ef117.o, ef118.o, ef119.o, ef120.o, ef121.o, ef122.o, ef123.o, ef124.o, ef125.o, ef126.o, ef127.o, ef128.o, ef134.o, ef135.o, ef136.o, ef137.o, ef138.o, ef139.o, ef141.o, ef143.o, ef144.o, ef145.o, ef147.o, ef148.o, ef149.o, ef150.o, ef151.o, ef152.o, ef153.o, ef165.o, ef167.o, ef169.o, ef170.o, ef171.o, ef172.o, ef173.o, ef177.o, ef179.o, ef180.o, ef181.o, ef182.o, ef183.o, ef184.o, ef185.o, ef187.o, ef188.o, ef191.o, ef192.o, ef193.o, ef194.o, ef195.o, ef196.o, ef197.o, ef198.o, ef199.o: draft translation, see work/tools/dec2cpp.py.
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

// 8014A88C eparts502_move__FP7task_st
void eparts502_move(task_st* t) {
    s32 result = 0;
    u32* v8 = nullptr;
    f64 v10 = 0;
    f64 v11 = 0;
    f32* v12 = nullptr;
    f64 v13 = 0;
    s32 v14 = 0;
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
    u64 v26 = 0;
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

  result = (s32)&g_frameCount;
  if ( g_pauseCount )
    goto LABEL_9;
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803573D0))), t->at<u16>(40)));
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x803573D0))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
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
      v10 = 360.0;
      v11 = 0.0f;
      v12 = P((f32*)&G<u8>(0x80563A28));
      v13 = 0.81f;
      v14 = 0;
      v15 = 1.0f;
      v16 = 0;
      do
      {
        v32 = v16 ^ 0x80000000;
        v17 = (s32)(((f64)(s32)(((u32)(s64)(v32)) ^ 0x80000000)) / v10);
        v18 = get_sin(v17);
        v33 = (t->at<s16>(272) / 2) ^ 0x80000000;
        mem<f32>(v12) = -(f32)((f32)((f64)(s32)(((u32)(s64)(v33)) ^ 0x80000000)) * (f32)v18);
        v19 = get_cos(v17);
        v34 = (t->at<s16>(272) / 2) ^ 0x80000000;
        mem<f32>(v12 + (1)) = -(f32)((f32)((f64)(s32)(((u32)(s64)(v34)) ^ 0x80000000)) * (f32)v19);
        mem<f32>(v12 + (2)) = v11;
        v20 = get_sin(v17);
        v35 = (t->at<s16>(272) / 2) ^ 0x80000000;
        mem<f32>(v12 + (6)) = (f32)((f64)(s32)(((u32)(s64)(v35)) ^ 0x80000000)) * (f32)v20;
        v21 = get_cos(v17);
        v36 = (t->at<s16>(272) / 2) ^ 0x80000000;
        mem<f32>(v12 + (7)) = (f32)((f64)(s32)(((u32)(s64)(v36)) ^ 0x80000000)) * (f32)v21;
        mem<f32>(v12 + (8)) = v11;
        v22 = get_sin(v17);
        v37 = (t->at<s16>(272) / 2) ^ 0x80000000;
        mem<f32>(v12 + (12)) = -(f32)((f32)((f64)(s32)(((u32)(s64)(v37)) ^ 0x80000000)) * (f32)v22);
        v23 = get_cos(v17);
        v38 = (t->at<s16>(272) / 2) ^ 0x80000000;
        mem<f32>(v12 + (13)) = -(f32)((f32)((f64)(s32)(((u32)(s64)(v38)) ^ 0x80000000)) * (f32)v23);
        v39 = t->at<s16>(274) ^ 0x80000000;
        mem<f32>(v12 + (14)) = (f64)(s32)(((u32)(s64)(v39)) ^ 0x80000000);
        v24 = get_sin(v17);
        v40 = (t->at<s16>(272) / 2) ^ 0x80000000;
        mem<f32>(v12 + (18)) = (f32)((f64)(s32)(((u32)(s64)(v40)) ^ 0x80000000)) * (f32)v24;
        v25 = get_cos(v17);
        v41 = (t->at<s16>(272) / 2) ^ 0x80000000;
        mem<f32>(v12 + (19)) = (f32)((f64)(s32)(((u32)(s64)(v41)) ^ 0x80000000)) * (f32)v25;
        v42 = t->at<s16>(274) ^ 0x80000000;
        mem<f32>(v12 + (20)) = (f64)(s32)(((u32)(s64)(v42)) ^ 0x80000000);
        mem<f32>(v12 + (4)) = v13;
        mem<f32>(v12 + (5)) = v15;
        mem<f32>(v12 + (10)) = v13;
        mem<f32>(v12 + (11)) = v11;
        mem<f32>(v12 + (16)) = v15;
        mem<f32>(v12 + (17)) = v15;
        mem<f32>(v12 + (22)) = v15;
        mem<f32>(v12 + (23)) = v11;
        mem<u32>(reinterpret_cast<u8*>(v12) + 12) = P(set_rgba(0xFFFFFFFF, t->at<u16>(276)));
        result = set_rgba(0xFFFFFFFF, t->at<u16>(276));
        mem<u32>(reinterpret_cast<u8*>(v12) + 36) = P(result);
        ++v14;
        v16 += 5898240;
        mem<f32>(v12 + (15)) = 0.0;
        mem<f32>(v12 + (21)) = 0.0;
        v12 += 24;
      }
      while ( v14 < 2 );
      if ( t->at<u8>(24) )
      {
        v26 = name2id("RXHT_01E");
        disp_free_poly(P(&G<u8>(0x80563A28)), 2, P(&t->at<u8>(136)), v26, 3, 7, 20);
      }
    }
    goto LABEL_14;
  }
  v8 = P(t->at<u32>(196));
  if ( v8 )
    mem<u32>(v8) = 1;
  kill_task(P(t));
LABEL_14:
  return;
}

// 8014ACA0 eparts501_move__FP7task_st
void eparts501_move(task_st* t) {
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
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803573D0))), t->at<u16>(40)));
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x803573D0))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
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
      v8 = t->at<s16>(272) ^ 0x80000000;
      v5 = (f32)((f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)) / 100.0f);
      v6 = set_rgba(mem<u32>((u32)((gc<u8>(0x803573D0))) + 4 * (5 * t->at<s16>(496) + 1)), t->at<u16>(274));
      disp_sprite3d2( t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 0, 0, mem<u16>((u32)((gc<u8>(0x803573D0))) + 2 * (10 * t->at<s16>(496) + 1)), t->at<u16>(270), v5, v5, v6);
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

// 8014AE18 eparts500_move__FP7task_st
void eparts500_move(task_st* t) {
    alignas(8) u8 frame_[320] = {};  // original stack layout
    u8 (&v61)[96] = *reinterpret_cast<u8 (*)[96]>(frame_ + 16);
    f64& v62 = *reinterpret_cast<f64*>(frame_ + 112);
    f64& v63 = *reinterpret_cast<f64*>(frame_ + 120);
    f64& v64 = *reinterpret_cast<f64*>(frame_ + 128);
    f64& v65 = *reinterpret_cast<f64*>(frame_ + 136);
    s64& v66 = *reinterpret_cast<s64*>(frame_ + 144);
    f64& v67 = *reinterpret_cast<f64*>(frame_ + 152);
    f64& v68 = *reinterpret_cast<f64*>(frame_ + 160);
    f64& v69 = *reinterpret_cast<f64*>(frame_ + 168);
    f64& v70 = *reinterpret_cast<f64*>(frame_ + 176);
    f64& v71 = *reinterpret_cast<f64*>(frame_ + 184);
    f64& v72 = *reinterpret_cast<f64*>(frame_ + 192);
    f64& v73 = *reinterpret_cast<f64*>(frame_ + 200);
    u32* v7 = nullptr;
    s32 result = 0;
    f64 v9 = 0;
    f32* v10 = nullptr;
    f64 v11 = 0;
    f64 v13 = 0;
    s32 v14 = 0;
    s16 v15 = 0;
    f64 v16 = 0;
    f64 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    f64 v20 = 0;
    f64 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    f64 v25 = 0;
    f32* v26 = nullptr;
    f64 v27 = 0;
    f32* v28 = nullptr;
    f64 v29 = 0;
    f64 v30 = 0;
    s32 v31 = 0;
    s16 v32 = 0;
    f64 v33 = 0;
    s32 v34 = 0;
    f64 v35 = 0;
    s32 v36 = 0;
    f64 v37 = 0;
    s32 v38 = 0;
    f64 v39 = 0;
    s32 v40 = 0;
    f64 v41 = 0;
    s32 v42 = 0;
    f64 v43 = 0;
    f64 v44 = 0;
    s32 v45 = 0;
    f64 v46 = 0;
    f64 v47 = 0;
    f64 v48 = 0;
    s32 v49 = 0;
    f64 v50 = 0;
    f64 v51 = 0;
    s32 v52 = 0;
    f64 v53 = 0;
    f64 v54 = 0;
    u64 v55 = 0;

  if ( g_pauseCount )
  {
LABEL_11:
    result = t->at<u32>(32);
    t->at<u32>(32) = P(result + 1);
    if ( result > 3 )
    {
      v25 = 360.0;
      v26 = P((f32*)&G<u8>(0x80563728));
      v27 = 0.81f;
      v28 = P((f32*)v61);
      v29 = 1.0f;
      v30 = 0.0f;
      v31 = 0;
      do
      {
        v66 = (u32)(((game_rand() % 360) << 16) ^ 0x80000000);
        v65 = (s32)(((f64)(s32)(((u32)(s64)(v66)) ^ 0x80000000)) / v25);
        v32 = (u16)(s64)(v65);
        v33 = get_sin((s16)(u16)(s64)(v65));
        v34 = t->at<s16>(272);
        v64 = (v34 / 2) ^ 0x80000000;
        mem<f32>(v26) = -(f32)((f32)((f64)(s32)(((u32)(s64)(v64)) ^ 0x80000000)) * (f32)v33);
        v35 = get_cos(v32);
        v36 = t->at<s16>(272);
        v63 = (v36 / 2) ^ 0x80000000;
        mem<f32>(v26 + (1)) = -(f32)((f32)((f64)(s32)(((u32)(s64)(v63)) ^ 0x80000000)) * (f32)v35);
        v62 = t->at<s16>(280) ^ 0x80000000;
        mem<f32>(v26 + (2)) = (f64)(s32)(((u32)(s64)(v62)) ^ 0x80000000);
        v37 = get_sin(v32);
        v38 = t->at<s16>(272);
        v67 = (v38 / 2) ^ 0x80000000;
        mem<f32>(v26 + (6)) = (f32)((f64)(s32)(((u32)(s64)(v67)) ^ 0x80000000)) * (f32)v37;
        v39 = get_cos(v32);
        v40 = t->at<s16>(272);
        v68 = (v40 / 2) ^ 0x80000000;
        mem<f32>(v26 + (7)) = (f32)((f64)(s32)(((u32)(s64)(v68)) ^ 0x80000000)) * (f32)v39;
        v69 = t->at<s16>(272) ^ 0x80000000;
        mem<f32>(v26 + (8)) = (f64)(s32)(((u32)(s64)(v69)) ^ 0x80000000);
        v41 = get_sin(v32);
        v42 = t->at<s16>(272);
        v43 = mem<f32>(v28);
        v70 = (v42 / 2) ^ 0x80000000;
        mem<f32>(v26 + (12)) = ppc_fnmsubs((f32)((f64)(s32)(((u32)(s64)(v70)) ^ 0x80000000)), (f32)v41, (f32)v43);
        v44 = get_cos(v32);
        v45 = t->at<s16>(272);
        v46 = mem<f32>(v28 + (1));
        v47 = mem<f32>(v28 + (2));
        v71 = (v45 / 2) ^ 0x80000000;
        mem<f32>(v26 + (13)) = ppc_fnmsubs((f32)((f64)(s32)(((u32)(s64)(v71)) ^ 0x80000000)), (f32)v44, (f32)v46);
        mem<f32>(v26 + (14)) = v47;
        v48 = get_sin(v32);
        v49 = t->at<s16>(272);
        v50 = mem<f32>(v28);
        v72 = (v49 / 2) ^ 0x80000000;
        mem<f32>(v26 + (18)) = ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v72)) ^ 0x80000000)), (f32)v48, (f32)v50);
        v51 = get_cos(v32);
        v52 = t->at<s16>(272);
        v53 = mem<f32>(v28 + (1));
        v54 = mem<f32>(v28 + (2));
        v73 = (v52 / 2) ^ 0x80000000;
        mem<f32>(v26 + (19)) = ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v73)) ^ 0x80000000)), (f32)v51, (f32)v53);
        mem<f32>(v26 + (20)) = v54;
        mem<f32>(v26 + (4)) = v27;
        mem<f32>(v26 + (5)) = v29;
        mem<f32>(v26 + (10)) = v27;
        mem<f32>(v26 + (11)) = v30;
        mem<f32>(v26 + (16)) = v29;
        mem<f32>(v26 + (17)) = v29;
        mem<f32>(v26 + (22)) = v29;
        mem<f32>(v26 + (23)) = v30;
        mem<u32>(reinterpret_cast<u8*>(v26) + 12) = P(set_rgba(0xFFFFFFFF, 0));
        mem<u32>(reinterpret_cast<u8*>(v26) + 36) = P(set_rgba(0xFFFFFFFF, 0));
        ++v31;
        v28 += 3;
        mem<f32>(v26 + (15)) = 0.0;
        mem<f32>(v26 + (21)) = 0.0;
        v26 += 24;
      }
      while ( v31 < 8 );
      v55 = name2id("RXHT_01E");
      disp_free_poly(P(&G<u8>(0x80563728)), 8, P(&t->at<u8>(136)), v55, 3, 7, 20);
    }
    goto LABEL_15;
  }
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x803573D0))), t->at<u16>(40)));
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x803573D0))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    goto LABEL_11;
  }
  do_seq2(P(&t->at<u8>(260)));
  if ( !t->at<u16>(266) )
  {
    v9 = 65536.0f;
    v10 = P((f32*)v61);
    v11 = 45.0f;
    v13 = 360.0;
    v14 = 0;
    do
    {
      v62 = v14 ^ 0x80000000;
      v63 = (s32)((f32)((f32)v9 * (f32)((f32)v11 * (f32)((f64)(s32)(((u32)(s64)(v62)) ^ 0x80000000)))) / v13);
      v15 = (u16)(s64)(v63);
      v16 = get_sin((s16)(u16)(s64)(v63));
      v17 = v16;
      v18 = game_rand();
      v19 = t->at<s16>(278);
      v64 = (v19 + v18 % 150 - 75) ^ 0x80000000;
      mem<f32>(v10) = (f32)((f64)(s32)(((u32)(s64)(v64)) ^ 0x80000000)) * (f32)v17;
      v20 = get_cos(v15);
      v21 = v20;
      v22 = game_rand();
      v23 = t->at<s16>(278);
      v65 = (v23 + v22 % 150 - 75) ^ 0x80000000;
      mem<f32>(v10 + (1)) = (f32)((f64)(s32)(((u32)(s64)(v65)) ^ 0x80000000)) * (f32)v21;
      ++v14;
      v66 = (u32)((t->at<s16>(276) - game_rand() % 200) ^ 0x80000000);
      mem<f32>(v10 + (2)) = (f64)(s32)(((u32)(s64)(v66)) ^ 0x80000000);
      v10 += 3;
    }
    while ( v14 < 8 );
    goto LABEL_11;
  }
  v7 = P(t->at<u32>(196));
  if ( v7 )
    mem<u32>(v7) = 1;
  kill_task(P(t));
LABEL_15:
  return;
}

// 8014B3A8 effect100_move__FP7task_st
void effect100_move(task_st* t) {
    s32 result = 0;
    u32* v3 = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    u32* v10 = nullptr;
    f64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    f64 v16 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803571F0))), P(&t->at<u8>(260)));
      v3 = P(t->at<u32>(184));
      v4 = mem<u32>(v3 + (1));
      t->at<u32>(88) = P(mem<u32>(v3));
      t->at<u32>(92) = P(v4);
      v5 = mem<u32>(v3 + (3));
      t->at<u32>(96) = P(mem<u32>(v3 + (2)));
      t->at<u32>(100) = P(v5);
      v6 = mem<u32>(v3 + (5));
      t->at<u32>(104) = P(mem<u32>(v3 + (4)));
      t->at<u32>(108) = P(v6);
      v7 = mem<u32>(v3 + (7));
      t->at<u32>(112) = P(mem<u32>(v3 + (6)));
      t->at<u32>(116) = P(v7);
      v8 = mem<u32>(v3 + (9));
      t->at<u32>(120) = P(mem<u32>(v3 + (8)));
      t->at<u32>(124) = P(v8);
      v9 = mem<u32>(v3 + (11));
      t->at<u32>(128) = P(mem<u32>(v3 + (10)));
      t->at<u32>(132) = P(v9);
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
          v12 = t->at<s16>(278) ^ 0x80000000;
          v16 = t->at<s16>(272) ^ 0x80000000;
          v14 = t->at<s16>(274) ^ 0x80000000;
          make_eparts( result, (f32)((f32)((f64)(s32)(((u32)(s64)(v16)) ^ 0x80000000)) * t->at<f32>(56)), (f32)((f32)((f64)(s32)(((u32)(s64)(v14)) ^ 0x80000000)) * t->at<f32>(56)), (f32)((f32)((f64)(s32)(t->at<s16>(276))) * t->at<f32>(56)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v12)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(88)), nullptr, nullptr, P(t));
        }
        else
        {
          v15 = t->at<s16>(278) ^ 0x80000000;
          v11 = t->at<s16>(272) ^ 0x80000000;
          v13 = t->at<s16>(274) ^ 0x80000000;
          make_eparts( result, (f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v11)) ^ 0x80000000)), t->at<f32>(56), t->at<f32>(44)), (f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v13)) ^ 0x80000000)), t->at<f32>(56), t->at<f32>(48)), (f32)ppc_fmadds((f32)((f64)(s32)(t->at<s16>(276))), t->at<f32>(56), t->at<f32>(52)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v15)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), nullptr, nullptr, nullptr, P(t));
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

// 8014B614 nullsub_4
void nullsub_4() {
  ;
}

// 8014B618 eparts541_move__FP7task_st
void eparts541_move(task_st* t) {
    s32 v1 = 0;
    f64 v2 = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  v1 = t->at<s16>(40);
  if ( v1 == 1097 )
    goto LABEL_19;
  if ( v1 < 1097 )
  {
    if ( v1 == 1093 )
      goto LABEL_25;
    if ( v1 < 1093 )
    {
      if ( v1 != 1091 )
      {
        if ( v1 < 1091 )
          return;
        goto LABEL_28;
      }
LABEL_25:
      if ( !t->at<u8>(24) )
      {
        v2 = 0.0f;
        v3 = -20.0f;
        t->at<f32>(488) = 0.0f;
        t->at<f32>(484) = v2;
        t->at<f32>(480) = v3;
        t->at<f32>(476) = v2;
        t->at<f32>(472) = v2;
        t->at<f32>(468) = v2;
        t->at<u32>(80) = 22;
      }
      { mdl_type05_move(P(t), P((gc<u8>(0x803579F0)))); return; }
    }
    if ( v1 != 1095 )
    {
      if ( v1 < 1095 )
      {
LABEL_28:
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
          t->at<u32>(80) = 22;
        }
        { mdl_type05_move(P(t), P((gc<u8>(0x803579F0)))); return; }
      }
      goto LABEL_22;
    }
LABEL_19:
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 0.8f;
      t->at<u32>(480) = 255;
      t->at<u32>(476) = -6270721;
      t->at<u32>(472) = -6270721;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { mdl_type04_move(P(t), P((gc<u8>(0x803579F0)))); return; }
  }
  if ( v1 == 1992 )
    goto LABEL_40;
  if ( v1 < 1992 )
  {
    if ( v1 == 1989 )
    {
LABEL_22:
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 0.8f;
        t->at<u32>(480) = 255;
        t->at<u32>(476) = 255;
        t->at<u32>(472) = -6931201;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 20;
      }
      { mdl_type04_move(P(t), P((gc<u8>(0x803579F0)))); return; }
    }
    if ( v1 < 1989 )
      return;
    goto LABEL_31;
  }
  if ( v1 == 1995 )
  {
LABEL_40:
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 0.5f;
      t->at<u32>(480) = 340852735;
      t->at<u32>(476) = 340852735;
      t->at<u32>(472) = 340852735;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x803579F0)))); return; }
  }
  if ( v1 < 1995 )
  {
LABEL_31:
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 0.8f;
      t->at<u32>(480) = -1281;
      t->at<u32>(476) = -7586561;
      t->at<u32>(472) = -7586561;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x803579F0)))); return; }
  }
  return;
}

// 8014B844 effect102_move__FP7task_st
void effect102_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x80357420))), P(&t->at<u8>(260)));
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

// 8014B984 effect103_move__FP7task_st
void effect103_move(task_st* t) {
    alignas(8) u8 frame_[48] = {};  // original stack layout
    u32 (&v5)[7] = *reinterpret_cast<u32 (*)[7]>(frame_ + 8);
    s32 v2 = 0;
    s32 result = 0;
    u32* v4 = nullptr;

  v2 = t->at<u32>(200);
  result = mem<s32>(gc<u8>(0x80270034));
  v5[0] = mem<s32>(gc<u8>(0x80270030));
  v5[1] = mem<s32>(gc<u8>(0x80270034));
  v5[2] = mem<s32>(gc<u8>(0x80270038));
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) != 1 )
    {
      if ( t->at<u8>(24) )
        goto LABEL_6;
      set_seq3(P((gc<u8>(0x80357B08))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    unit_matrix(P(&t->at<u8>(88)));
    mul_matrix(P(mem<u32>(v2 + 12)), P((u8*)(mem<u32>(v2 + 48) + 4680)), P(&t->at<u8>(88)));
    rot_trans_vect(P((u8*)v5), P(&t->at<u8>(216)), P(&t->at<u8>(88)));
    t->at<f32>(216) = t->at<f32>(216) + 200.0f;
LABEL_6:
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( result == 103 )
        {
          mem<s32>(gc<u8>(0x80357BA4)) = P(mem<u32>(v2 + 164));
          mem<s32>(gc<u8>(0x80357B88)) = P((s32)(&t->at<u8>(216)));
          mem<s32>(gc<u8>(0x80357B8C)) = P((s32)(&t->at<u8>(220)));
          mem<s32>(gc<u8>(0x80357B90)) = P((s32)(&t->at<u8>(224)));
          mem<f32>(gc<u8>(0x80357B94)) = 5000.0f + t->at<f32>(216);
          mem<f32>(gc<u8>(0x80357B98)) = t->at<f32>(220);
          mem<f32>(gc<u8>(0x80357B9C)) = t->at<f32>(224);
          result = make_laser(103, P((u8*)(gc<u8>(0x80357B88))), P(t));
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

// 8014BB20 effect104_move__FP7task_st
void effect104_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    u32* v4 = nullptr;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;

  v3 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x80357BA8))), P(&t->at<u8>(260)));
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
          v5 = -440.0f;
          t->at<f32>(216) = 0.0f;
          v6 = 450.0f;
          t->at<f32>(220) = v5;
          t->at<f32>(224) = v6;
          mul_matrix(P(mem<u32>(v3 + 12)), P((u8*)(mem<u32>(v3 + 48) + 4536)), P(&t->at<u8>(88)));
          rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(&t->at<u8>(88)));
          v7 = t->at<s16>(278) ^ 0x80000000;
          make_eparts( 579, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P(t->at<u32>(200)), P(t));
          v8 = t->at<s16>(278) ^ 0x80000000;
          make_eparts( 580, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), nullptr, nullptr, nullptr, P(t));
          v9 = t->at<s16>(278) ^ 0x80000000;
          make_eparts( 597, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, nullptr, P(t));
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

// 8014BD28 eparts564_move__FP7task_st
void eparts564_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;

  if ( !t->at<u8>(25) )
  {
    if ( t->at<u16>(40) == 1115 )
      t->at<f32>(76) = 0.04f;
    if ( mem<u32>(t->at<u32>(196)) == 3 )
    {
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x80357D98))), t->at<u16>(40)));
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x80357D98))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
      set_frame_seq2(P(&t->at<u8>(260)), 0);
    }
    else
    {
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x80357D98))), t->at<u16>(40)));
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x80357D98))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
      set_frame_seq2(P(&t->at<u8>(260)), 10);
    }
    ++t->at<u8>(24);
    t->at<u32>(192) = P(set_efc_loop(10, 0x80000000));
    ++t->at<u8>(25);
  }
  result = t->at<u32>(196);
  v3 = mem<u32>(result);
  if ( mem<u32>(result) == 2 )
    return kill_task(P(t));
  if ( mem<s32>(result) >= 2 )
  {
    if ( v3 < 4 )
      result = set_frame_seq2(P(&t->at<u8>(260)), 0);
  }
  else if ( !v3 )
  {
    return;
  }
  v4 = t->at<s16>(40);
  if ( v4 < 1117 && v4 >= 1114 )
    { mdl_type00_move(P(t), P((u8*)(gc<u8>(0x80357D98)))); return; }
  return;
}

// 8014BEAC effect105_move__FP7task_st
void effect105_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x80357C78))), P(&t->at<u8>(260)));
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

// 8014BFEC effect106_move__FP7task_st
void effect106_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32* v5 = nullptr;
    s32 v6 = 0;
    s32 i = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    f64 v13 = 0;

  v3 = t->at<u32>(200);
  result = (s32)(gc<u8>(0x80357DD8));
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      v10 = t->at<u32>(32);
      t->at<u32>(32) = P(v10 - 1);
      if ( !v10 )
      {
        G<s16>(0x80563B0C) = 1;
        G<s16>(0x80563B3C) = 1;
      }
    }
    else if ( !t->at<u8>(24) )
    {
      v4 = t->at<s16>(40);
      if ( v4 == 110 )
      {
        set_seq3(P((gc<u8>(0x80357E08))), P(&t->at<u8>(260)));
        t->at<u32>(32) = 37;
      }
      else if ( v4 >= 110 )
      {
        if ( v4 < 112 )
        {
          set_seq3(P((gc<u8>(0x80357E48))), P(&t->at<u8>(260)));
          t->at<u32>(32) = 53;
        }
      }
      else if ( v4 == 106 )
      {
        set_seq3(P((gc<u8>(0x80357DD8))), P(&t->at<u8>(260)));
        t->at<u32>(32) = 126;
      }
      v5 = P((s32*)&G<u8>(0x80563AE8));
      v6 = 0;
      for ( i = 0; i < 2; ++i )
      {
        mem<s32>(v5 + (11)) = P(mem<u32>(v3 + 172) + v6);
        { u64 id_ = name2id("SFSW_02E"); v8 = (u32)(id_ >> 32); v9 = (u32)id_; }
        mem<s32>(v5 + (1)) = P(v9);
        mem<s32>(v5) = P(v8);
        mem<s32>(v5 + (8)) = -1;
        mem<u16>(reinterpret_cast<u8*>(v5) + 36) = 0;
        mem<u16>(reinterpret_cast<u8*>(v5) + 38) = 16;
        mem<u16>(reinterpret_cast<u8*>(v5) + 40) = 0;
        v6 += make_zanzou02(P((u8*)v5), P(t));
        v5 += 12;
      }
      ++t->at<u8>(24);
    }
    do
    {
      if ( t->at<u16>(266) )
        return kill_task(P(t));
      do_seq3(P(&t->at<u8>(260)));
      v11 = t->at<s16>(270);
      if ( (v11 & 0x8000u) == 0 )
      {
        v12 = t->at<s16>(282);
        if ( (u16)v12 )
        {
          if ( v12 == 1 )
            make_efc(v11, 0, 0, 0, P(t), mem<f32>(v3), mem<f32>(v3 + 4), mem<f32>(v3 + 8), 1.0f);
        }
        else
        {
          v13 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( v11, (f32)((f64)(s32)(((u32)(s64)(v13)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(274))), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(t->at<s16>(278))) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(270) = -1;
      }
    }
    while ( t->at<u16>(264) );
    G<f32>(0x80563AFC) = mem<f32>(v3 + 116);
    G<f32>(0x80563B00) = mem<f32>(v3 + 120);
    G<f32>(0x80563B04) = mem<f32>(v3 + 124);
    G<f32>(0x80563AF0) = mem<f32>(v3 + 128);
    G<f32>(0x80563AF4) = mem<f32>(v3 + 132);
    G<f32>(0x80563AF8) = mem<f32>(v3 + 136);
    G<f32>(0x80563B2C) = mem<f32>(v3 + 140);
    G<f32>(0x80563B30) = mem<f32>(v3 + 144);
    G<f32>(0x80563B34) = mem<f32>(v3 + 148);
    G<f32>(0x80563B20) = mem<f32>(v3 + 152);
    G<f32>(0x80563B24) = mem<f32>(v3 + 156);
    G<f32>(0x80563B28) = mem<f32>(v3 + 160);
    return;
  }
  return;
}

// 8014C2D8 eparts568_move__FP7task_st
void eparts568_move(task_st* t) {
    alignas(8) u8 frame_[128] = {};  // original stack layout
    u32 (&v24)[3] = *reinterpret_cast<u32 (*)[3]>(frame_ + 8);
    f32& v25 = *reinterpret_cast<f32*>(frame_ + 20);
    f32& v26 = *reinterpret_cast<f32*>(frame_ + 24);
    f32& v27 = *reinterpret_cast<f32*>(frame_ + 28);
    f64& v28 = *reinterpret_cast<f64*>(frame_ + 32);
    s64& v29 = *reinterpret_cast<s64*>(frame_ + 40);
    s64& v30 = *reinterpret_cast<s64*>(frame_ + 48);
    f64& v31 = *reinterpret_cast<f64*>(frame_ + 56);
    s32& v33 = *reinterpret_cast<s32*>(frame_ + 68);
    f64& v34 = *reinterpret_cast<f64*>(frame_ + 72);
    s32& v36 = *reinterpret_cast<s32*>(frame_ + 84);
    f64& v37 = *reinterpret_cast<f64*>(frame_ + 88);
    s32& v39 = *reinterpret_cast<s32*>(frame_ + 100);
    u8* v2 = nullptr;
    s32 v3 = 0;
    s32 result = 0;
    u32 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    u8* v16 = nullptr;
    s32 v17 = 0;
    u32 v18 = 0;
    f64 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;
    s32 v22 = 0;
    u32 v23 = 0;

  v2 = P(&t->at<u8>(24));
  v3 = t->at<u32>(200);
  result = mem<s32>(gc<u8>(0x80270054));
  v24[0] = mem<s32>(gc<u8>(0x80270050));
  v24[1] = mem<s32>(gc<u8>(0x80270054));
  v24[2] = mem<s32>(gc<u8>(0x80270058));
  if ( g_pauseCount )
    goto LABEL_38;
  if ( *v2 != 1 )
  {
    if ( *v2 )
      goto LABEL_38;
    at<u16>(v2, 472) = P(get_set_no(P((u8*)(gc<u8>(0x80357F68))), at<u16>(v2, 16)));
    set_seq2(P(mem<u32>((u32)((gc<u8>(0x80357F68))) + 4 * (5 * at<s16>(v2, 472) + 2))), P(v2 + 236));
    set_seq2(P(mem<u32>((u32)((gc<u8>(0x80357F68))) + 4 * (5 * at<s16>(v2, 472) + 3))), P(v2 + 260));
    switch ( mem<u32>(mem<u32>(reinterpret_cast<u8*>(v2) + 172)) )
    {
      case 0:
        at<u32>(v2, 308) = P(game_rand() % 10);
        break;
      case 1:
        at<u32>(v2, 308) = 4;
        break;
      case 2:
        at<u32>(v2, 308) = 6;
        break;
      case 3:
        v5 = game_rand();
        at<u32>(v2, 308) = P((v5 & 1 ^ (v5 >> 31)) - (v5 >> 31) + 8);
        break;
      case 4:
        at<u32>(v2, 308) = 1;
        break;
      case 5:
        at<u32>(v2, 308) = 7;
        break;
      case 6:
        at<u32>(v2, 308) = 0;
        break;
      default:
        break;
    }
    at<u32>(v2, 56) = 50;
    ++*v2;
  }
  do_seq2(P(v2 + 236));
  do_seq2(P(v2 + 260));
  if ( at<u16>(v2, 242) )
    return kill_task(P(t));
  result = at<u32>(v2, 56);
  if ( result <= 0 )
  {
    if ( result )
    {
      if ( at<u16>(v2, 254) != 100 )
      {
        at<f32>(v2, 20) = at<f32>(v2, 20) + at<f32>(v2, 464);
        at<f32>(v2, 24) = at<f32>(v2, 24) + at<f32>(v2, 460);
        at<f32>(v2, 28) = at<f32>(v2, 28) + at<f32>(v2, 456);
        at<f32>(v2, 464) = at<f32>(v2, 464) + at<f32>(v2, 452);
        at<f32>(v2, 460) = at<f32>(v2, 460) + at<f32>(v2, 448);
        at<f32>(v2, 456) = at<f32>(v2, 456) + at<f32>(v2, 444);
      }
    }
    else
    {
      result = at<u32>(v2, 172);
      if ( mem<u32>(result) == 1 )
      {
        v6 = 54.0f;
        v7 = 0.0f;
        v8 = 1.0f;
        at<f32>(v2, 464) = (f32)(2000.0f - at<f32>(v2, 192)) / 54.0f;
        at<f32>(v2, 460) = v7;
        at<f32>(v2, 456) = (f32)-at<f32>(v2, 200) / (f32)v6;
        at<f32>(v2, 452) = v7;
        at<f32>(v2, 448) = v8;
        at<f32>(v2, 444) = v7;
      }
      else
      {
        v9 = 54.0f;
        v10 = 20.0f;
        v11 = 0.0f;
        v12 = 0.6f;
        at<f32>(v2, 464) = (f32)(mem<f32>(v3) - at<f32>(v2, 192)) / 54.0f;
        at<f32>(v2, 460) = (f32)((f32)(mem<f32>(v3 + 4) - at<f32>(v2, 196)) / (f32)v9) - (f32)v10;
        at<f32>(v2, 456) = (f32)(mem<f32>(v3 + 8) - at<f32>(v2, 200)) / (f32)v9;
        at<f32>(v2, 452) = v11;
        at<f32>(v2, 448) = v12;
        at<f32>(v2, 444) = v11;
      }
      at<u32>(v2, 56) = -1;
    }
  }
  else
  {
    at<u32>(v2, 56) = P(result - 1);
  }
  v13 = at<s16>(v2, 244);
  if ( v13 == 50 )
  {
    set_vector3d(P(v2 + 20), at<f32>(v2, 192), at<f32>(v2, 196), at<f32>(v2, 200));
    unit_matrix(P(v2 + 112));
  }
  else if ( v13 == 104 )
  {
    v14 = at<u32>(v2, 308);
    if ( v14 == 3 || v14 == 4 || v14 == 6 || v14 == 8 || v14 == 9 )
    {
      v15 = 0;
      v16 = P(v2);
      do
      {
        at<u32>(v16, 312) = P(v15);
        make_eparts( 907, at<f32>(v2, 20), at<f32>(v2, 24), at<f32>(v2, 28), 0.6f, P(v2 + 112), nullptr, P(v16 + 308), P(t));
        ++v15;
        v16 += 4;
      }
      while ( v15 < 30 );
    }
  }
  else if ( v13 < 50 )
  {
    mul_matrix(P(mem<u32>(v3 + 12)), P((u8*)(mem<u32>(v3 + 48) + 4344)), P(v2 + 64));
    rot_trans_vect(P((u8*)v24), P((u8*)&v25), P(v2 + 64));
    unit_matrix(P(v2 + 112));
    trans_matrix(v25, v26, v27, P(v2 + 112));
    result = set_vector3d(P(v2 + 192), v25, v26, v27);
  }
  else
  {
    unit_matrix(P(v2 + 112));
  }
LABEL_38:
  if ( *v2 )
  {
    unit_matrix(P(v2 + 64));
    v17 = at<s16>(v2, 252);
    v18 = at<s16>(v2, 250) ^ 0x80000000;
    v28 = at<s16>(v2, 248) ^ 0x80000000;
    v19 = at<f32>(v2, 36);
    v29 = (u32)(v18);
    v30 = (u32)(v17 ^ 0x80000000);
    scale_matrix( (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v28)) ^ 0x80000000)) * (f32)v19) / 100.0f), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v29)) ^ 0x80000000)) * (f32)v19) / 100.0f), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v30)) ^ 0x80000000)) * (f32)v19) / 100.0f), P(v2 + 64));
    v20 = at<s16>(v2, 272);
    v31 = v20 ^ 0x80000000;
    v33 = (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v31)) ^ 0x80000000)) / 10.0f)) / 360.0);
    rot_x_matrix(v33, P(v2 + 64));
    v21 = at<s16>(v2, 274);
    v34 = v21 ^ 0x80000000;
    v36 = (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v34)) ^ 0x80000000)) / 10.0f)) / 360.0);
    rot_y_matrix(v36, P(v2 + 64));
    v22 = at<s16>(v2, 276);
    v37 = v22 ^ 0x80000000;
    v39 = (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v37)) ^ 0x80000000)) / 10.0f)) / 360.0);
    rot_z_matrix(v39, P(v2 + 64));
    trans_matrix(at<f32>(v2, 20), at<f32>(v2, 24), at<f32>(v2, 28), P(v2 + 64));
    mul_matrix(P(v2 + 112), P(v2 + 64), P(v2 + 64));
    v23 = set_rgba2(mem<u32>((u32)((gc<u8>(0x80357F68))) + 4 * (5 * at<s16>(v2, 472) + 1)), at<u16>(v2, 254));
    { disp_mdl2_custom( P(v2 + 64), static_cast<u16>(at<u32>(v2, 308)) + mem<u16>((u32)((gc<u8>(0x80357F68))) + 2 * (10 * at<s16>(v2, 472) + 1)), 0, v23, 3, at<f32>(v2, 40), at<f32>(v2, 44), 0); return; }
  }
  return;
}

// 8014C8FC effect107_move__FP7task_st
void effect107_move(task_st* t) {
    s32 result = 0;
    u8* v3 = nullptr;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;

  v3 = P(t->at<u32>(200));
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x80357E98))), P(&t->at<u8>(260)));
      unit_matrix(P(&t->at<u8>(88)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        v6 = t->at<s16>(278) ^ 0x80000000;
        v5 = t->at<s16>(274) ^ 0x80000000;
        v4 = t->at<s16>(272) ^ 0x80000000;
        make_eparts( result, (f32)(t->at<f32>(44) + (f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000))), (f32)(t->at<f32>(48) + (f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000))), (f32)(t->at<f32>(52) + (f32)((f64)(s32)(t->at<s16>(276)))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), P(t->at<u32>(196)), P(v3), P(t));
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    return kill_task(P(t));
  }
  return;
}

// 8014CA6C eparts585_move__FP7task_st
void eparts585_move(task_st* t) {
    f32* v2 = nullptr;
    s32 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;

  v2 = P(t->at<u32>(200));
  unit_matrix(P(&t->at<u8>(136)));
  t->at<u32>(184) = P(&t->at<u8>(136));
  v4 = t->at<s16>(40);
  if ( v4 == 1139 )
  {
    if ( !t->at<u8>(24) )
    {
      if ( v2 )
      {
        v6 = -1000.0f;
        t->at<f32>(44) = ppc_fmadds(-1000.0f, mem<f32>(&G<s32>(0x804A40A8)), mem<f32>(v2));
        t->at<f32>(48) = ppc_fmadds((f32)v6, mem<f32>(&G<s32>(0x804A40B8)), mem<f32>(v2 + (1)));
        t->at<f32>(52) = ppc_fmadds((f32)v6, mem<f32>(&G<s32>(0x804A40C8)), mem<f32>(v2 + (2)));
      }
      t->at<f32>(488) = 1.0f;
      t->at<u32>(484) = 20;
      t->at<u32>(480) = -1;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = 255;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x803588F8)))); return; }
  }
  else if ( v4 < 1139 )
  {
    if ( v4 == 1135 )
    {
      if ( !t->at<u8>(24) )
      {
        if ( v2 )
        {
          v5 = -1000.0f;
          t->at<f32>(44) = ppc_fmadds(-1000.0f, mem<f32>(&G<s32>(0x804A40A8)), mem<f32>(v2));
          t->at<f32>(48) = ppc_fmadds((f32)v5, mem<f32>(&G<s32>(0x804A40B8)), mem<f32>(v2 + (1)));
          t->at<f32>(52) = ppc_fmadds((f32)v5, mem<f32>(&G<s32>(0x804A40C8)), mem<f32>(v2 + (2)));
        }
        t->at<u16>(42) |= 1u;
      }
      { mdl_type01_move(P(t), P((gc<u8>(0x803588F8)))); return; }
    }
    else if ( v4 >= 1135 )
    {
      if ( !t->at<u8>(24) )
      {
        if ( v2 )
        {
          v7 = -1000.0f;
          t->at<f32>(44) = ppc_fmadds(-1000.0f, mem<f32>(&G<s32>(0x804A40A8)), mem<f32>(v2));
          t->at<f32>(48) = ppc_fmadds((f32)v7, mem<f32>(&G<s32>(0x804A40B8)), mem<f32>(v2 + (1)));
          t->at<f32>(52) = ppc_fmadds((f32)v7, mem<f32>(&G<s32>(0x804A40C8)), mem<f32>(v2 + (2)));
        }
        t->at<u16>(42) |= 1u;
      }
      { mdl_type00_move(P(t), P((gc<u8>(0x803588F8)))); return; }
    }
  }
  return;
}

// 8014CC38 eparts581_move__FP7task_st
void eparts581_move(task_st* t) {
    alignas(8) u8 frame_[192] = {};  // original stack layout
    s32& v20 = *reinterpret_cast<s32*>(frame_ + 8);
    u16& v21 = *reinterpret_cast<u16*>(frame_ + 12);
    f32& v22 = *reinterpret_cast<f32*>(frame_ + 16);
    f32& v23 = *reinterpret_cast<f32*>(frame_ + 20);
    f32& v24 = *reinterpret_cast<f32*>(frame_ + 24);
    f32& v25 = *reinterpret_cast<f32*>(frame_ + 28);
    f32& v26 = *reinterpret_cast<f32*>(frame_ + 32);
    s32& v27 = *reinterpret_cast<s32*>(frame_ + 36);
    f32& v28 = *reinterpret_cast<f32*>(frame_ + 40);
    f32& v29 = *reinterpret_cast<f32*>(frame_ + 44);
    s32& v30 = *reinterpret_cast<s32*>(frame_ + 48);
    f32& v31 = *reinterpret_cast<f32*>(frame_ + 52);
    f32& v32 = *reinterpret_cast<f32*>(frame_ + 56);
    f32& v33 = *reinterpret_cast<f32*>(frame_ + 60);
    f32& v34 = *reinterpret_cast<f32*>(frame_ + 64);
    f32& v35 = *reinterpret_cast<f32*>(frame_ + 68);
    s32& v36 = *reinterpret_cast<s32*>(frame_ + 72);
    f32& v37 = *reinterpret_cast<f32*>(frame_ + 76);
    f32& v38 = *reinterpret_cast<f32*>(frame_ + 80);
    s32& v39 = *reinterpret_cast<s32*>(frame_ + 84);
    f64& v40 = *reinterpret_cast<f64*>(frame_ + 88);
    s64& v41 = *reinterpret_cast<s64*>(frame_ + 96);
    s64& v42 = *reinterpret_cast<s64*>(frame_ + 104);
    f64& v43 = *reinterpret_cast<f64*>(frame_ + 112);
    s32& v45 = *reinterpret_cast<s32*>(frame_ + 124);
    f64& v46 = *reinterpret_cast<f64*>(frame_ + 128);
    s32& v48 = *reinterpret_cast<s32*>(frame_ + 140);
    f64& v49 = *reinterpret_cast<f64*>(frame_ + 144);
    s32& v51 = *reinterpret_cast<s32*>(frame_ + 156);
    s64& v52 = *reinterpret_cast<s64*>(frame_ + 160);
    s32& v54 = *reinterpret_cast<s32*>(frame_ + 172);
    f32* v2 = nullptr;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    s32 v7 = 0;
    s32 result = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    u32* v11 = nullptr;
    u32* v12 = nullptr;
    s32 v13 = 0;
    u32 v14 = 0;
    f64 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    u32 v19 = 0;

  v2 = P(t->at<u32>(200));
  v31 = mem<f32>(gc<u8>(0x80270060));
  v32 = mem<f32>(gc<u8>(0x80270064));
  v33 = mem<f32>(gc<u8>(0x80270068));
  v36 = mem<s32>(gc<u8>(0x80270074));
  v38 = mem<f32>(gc<u8>(0x8027007C));
  v39 = mem<s32>(gc<u8>(0x80270080));
  v3 = get_cos(2730);
  v34 = 200.0f * (f32)v3;
  v4 = get_sin(2730);
  v35 = 200.0f * (f32)v4;
  v5 = get_cos(2730);
  v37 = 200.0f * (f32)v5;
  v6 = get_sin(2730);
  v7 = (s8)t->at<u8>(24);
  result = mem<s16>(gc<u8>(0x805B3BA4) + 2 * (0));
  v38 = 200.0f * (f32)v6;
  v27 = mem<s32>(gc<u8>(0x80270098));
  v30 = mem<s32>(gc<u8>(0x802700A4));
  v22 = 9.0f * v31;
  v23 = 9.0f * v32;
  v24 = 9.0f * v33;
  v25 = 10.0f * v34;
  v26 = 8.0f * v35;
  v28 = v25;
  v29 = v26;
  v20 = mem<s32>(gc<u8>(0x805B3BA0));
  v21 = mem<s16>(gc<u8>(0x805B3BA4) + 2 * (0));
  if ( (s8)v7 == 1 )
  {
    do_seq2(P(&t->at<u8>(260)));
    do_seq2(P(&t->at<u8>(284)));
    if ( t->at<u16>(266) )
    {
      v11 = P(t->at<u32>(196));
      if ( v11 )
        mem<u32>(v11) = 0;
    }
    else
    {
      t->at<f32>(64) = t->at<f32>(64) + t->at<f32>(72);
      t->at<f32>(68) = t->at<f32>(68) + t->at<f32>(76);
      t->at<f32>(44) = t->at<f32>(44) + t->at<f32>(228);
      t->at<f32>(48) = t->at<f32>(48) + t->at<f32>(232);
      t->at<f32>(52) = t->at<f32>(52) + t->at<f32>(236);
      result = t->at<s16>(268);
      if ( result < 16 )
      {
        if ( result >= 8 )
          t->at<u16>(278) = P(100 * (result - 8) / 8);
        goto LABEL_20;
      }
      v12 = P(t->at<u32>(196));
      if ( v12 )
        mem<u32>(v12) = 0;
    }
    return kill_task(P(t));
  }
  if ( (s8)v7 < 1 && v7 >= 0 )
  {
    t->at<u16>(496) = P(get_set_no(P((gc<u8>(0x803588F8))), t->at<u16>(40)));
    set_seq2(P(mem<u32>(gc<u8>(0x803588F8) + 1 * (20 * t->at<s16>(496) + 8))), P(&t->at<u8>(260)));
    set_seq2(P(mem<u32>(gc<u8>(0x803588F8) + 1 * (20 * t->at<s16>(496) + 12))), P(&t->at<u8>(284)));
    if ( t->at<u16>(40) == 1131 )
    {
      v9 = 0.3f;
      t->at<f32>(72) = 0.0f;
      t->at<f32>(76) = v9;
    }
    t->at<u32>(332) = P(mem<u32>(t->at<u32>(196)));
    if ( v2 )
    {
      t->at<f32>(228) = *(&v31 + 3 * t->at<u32>(332));
      t->at<f32>(232) = *(&v32 + 3 * t->at<u32>(332));
      t->at<f32>(236) = *(&v33 + 3 * t->at<u32>(332));
      t->at<f32>(44) = mem<f32>(v2) - *(&v22 + 3 * t->at<u32>(332));
      t->at<f32>(48) = mem<f32>(v2 + (1)) - *(&v23 + 3 * t->at<u32>(332));
      t->at<f32>(52) = mem<f32>(v2 + (2)) - *(&v24 + 3 * t->at<u32>(332));
    }
    else
    {
      v10 = 3000.0f;
      t->at<f32>(228) = *(&v31 + 3 * t->at<u32>(332));
      t->at<f32>(232) = *(&v32 + 3 * t->at<u32>(332));
      t->at<f32>(236) = *(&v33 + 3 * t->at<u32>(332));
      t->at<f32>(44) = (f32)v10 - *(&v22 + 3 * t->at<u32>(332));
      t->at<f32>(48) = -*(&v23 + 3 * t->at<u32>(332));
      t->at<f32>(52) = -*(&v24 + 3 * t->at<u32>(332));
    }
    unit_matrix(P(&t->at<u8>(136)));
    t->at<u32>(184) = P(&t->at<u8>(136));
    ++t->at<u8>(24);
  }
LABEL_20:
  if ( t->at<u8>(24) )
  {
    unit_matrix(P(&t->at<u8>(88)));
    v13 = t->at<s16>(276);
    v14 = t->at<s16>(274) ^ 0x80000000;
    v40 = t->at<s16>(272) ^ 0x80000000;
    v15 = t->at<f32>(60);
    v41 = (u32)(v14);
    v42 = (u32)(v13 ^ 0x80000000);
    scale_matrix( (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v40)) ^ 0x80000000)) * (f32)v15) / 100.0f), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v41)) ^ 0x80000000)) * (f32)v15) / 100.0f), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v42)) ^ 0x80000000)) * (f32)v15) / 100.0f), P(&t->at<u8>(88)));
    v16 = t->at<s16>(296);
    v43 = v16 ^ 0x80000000;
    v45 = (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v43)) ^ 0x80000000)) / 10.0f)) / 360.0);
    rot_x_matrix(v45, P(&t->at<u8>(88)));
    v17 = t->at<s16>(298);
    v46 = v17 ^ 0x80000000;
    v48 = (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v46)) ^ 0x80000000)) / 10.0f)) / 360.0);
    rot_y_matrix(v48, P(&t->at<u8>(88)));
    v18 = t->at<s16>(300);
    v49 = v18 ^ 0x80000000;
    v51 = (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v49)) ^ 0x80000000)) / 10.0f)) / 360.0);
    rot_z_matrix(v51, P(&t->at<u8>(88)));
    rot_y_matrix(-16384, P(&t->at<u8>(88)));
    v52 = (u32)((mem<s16>((u32)((gc<u8>(0x805B3BA0))) + 2 * (t->at<u32>(332))) << 16) ^ 0x80000000);
    v54 = (s32)(((f64)(s32)(((u32)(s64)(v52)) ^ 0x80000000)) / 360.0);
    rot_z_matrix(v54, P(&t->at<u8>(88)));
    trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
    scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
    v19 = set_rgba(P(mem<u32>(gc<u8>(0x803588F8) + 1 * (20 * t->at<s16>(496) + 4))), t->at<u16>(278));
    { disp_mdl2_custom( P(&t->at<u8>(88)), mem<u16>(gc<u8>(0x803588F8) + 1 * (20 * t->at<s16>(496) + 2)), 0, v19, 3, t->at<f32>(64), t->at<f32>(68), 0); return; }
  }
  return;
}

// 8014D2C0 eparts569_move__FP7task_st
void eparts569_move(task_st* t) {
    s32 v1 = 0;
    f64 v2 = 0;
    f64 v3 = 0;
    f64 v4 = 0;

  v1 = t->at<s16>(40);
  if ( v1 == 1126 )
    { mdl_type00_move(P(t), P((gc<u8>(0x803588F8)))); return; }
  if ( v1 >= 1126 )
  {
    if ( v1 != 1130 )
    {
      if ( v1 >= 1130 )
        return;
      goto LABEL_13;
    }
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 1.0f;
      t->at<u32>(484) = 20;
      t->at<u32>(480) = -1;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = 255;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x803588F8)))); return; }
  }
  else
  {
    if ( v1 == 1119 )
      { mdl_type01_move(P(t), P((gc<u8>(0x803588F8)))); return; }
    if ( v1 >= 1119 )
    {
      if ( v1 < 1125 )
        { mdl_type00_move(P(t), P((gc<u8>(0x803588F8)))); return; }
      v2 = 0.3f;
      t->at<f32>(72) = 0.0f;
      t->at<f32>(76) = v2;
LABEL_13:
      if ( !t->at<u8>(24) )
      {
        v3 = 0.0f;
        v4 = -10.0f;
        t->at<f32>(488) = 0.0f;
        t->at<f32>(484) = v3;
        t->at<f32>(480) = v4;
        t->at<f32>(476) = v3;
        t->at<f32>(472) = v3;
        t->at<f32>(468) = v4;
      }
      { mdl_type05_move(P(t), P((gc<u8>(0x803588F8)))); return; }
    }
  }
  return;
}

// 8014D3C0 effect108_move__FP7task_st
void effect108_move(task_st* t) {
    s32 result = 0;
    u8* v3 = nullptr;
    s32 v4 = 0;
    u32* v5 = nullptr;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;

  v3 = P(&t->at<u8>(24));
  v4 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !*v3 )
    {
      set_seq3(P((gc<u8>(0x80357F98))), P(v3 + 236));
      ++*v3;
    }
    while ( !at<u16>(v3, 242) )
    {
      do_seq3(P(v3 + 236));
      if ( at<s16>(v3, 246) >= 0 )
      {
        v7 = 100.0f;
        mem<u32>(&v3[4 * at<s16>(v3, 258) + 308]) = at<s16>(v3, 258);
        v9 = at<s16>(v3, 254) ^ 0x80000000;
        v8 = at<s16>(v3, 250) ^ 0x80000000;
        make_eparts( at<u16>(v3, 246), (f32)((f32)((f64)(s32)(at<s16>(v3, 248))) * at<f32>(v3, 32)), (f32)((f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)) * at<f32>(v3, 32)), (f32)((f32)((f64)(s32)(at<s16>(v3, 252))) * at<f32>(v3, 32)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)) / (f32)v7) * at<f32>(v3, 32)), P(mem<u32>(v4 + 12)), P((s32*)&v3[4 * at<s16>(v3, 258) + 308]), P(mem<u32>(reinterpret_cast<u8*>(v3) + 176)), P(t));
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

// 8014D54C eparts606_move__FP7task_st
void eparts606_move(task_st* t) {
    f64 v1 = 0;
    s32 v2 = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;

  if ( !t->at<u8>(24) )
  {
    v1 = -10.0f;
    t->at<f32>(44) = t->at<f32>(44) + 3000.0f;
    t->at<f32>(48) = t->at<f32>(48) + (f32)v1;
  }
  v2 = t->at<s16>(40);
  if ( v2 == 1161 )
  {
    if ( !t->at<u8>(24) )
    {
      v5 = 0.0f;
      v6 = -135.0f;
      t->at<f32>(488) = 0.0f;
      t->at<f32>(484) = v6;
      t->at<f32>(480) = v5;
      t->at<f32>(476) = v5;
      t->at<f32>(472) = v5;
      t->at<f32>(468) = v5;
    }
    { mdl_type05_move(P(t), P((gc<u8>(0x80359A70)))); return; }
  }
  if ( v2 < 1161 )
  {
    if ( v2 == 1159 )
      { mdl_type01_move(P(t), P((gc<u8>(0x80359A70)))); return; }
    if ( v2 < 1159 )
    {
      if ( v2 < 1156 )
        return;
      { mdl_type00_move(P(t), P((gc<u8>(0x80359A70)))); return; }
    }
    if ( !t->at<u8>(24) )
    {
      v3 = 0.0f;
      v4 = -200.0f;
      t->at<f32>(488) = 0.0f;
      t->at<f32>(484) = v4;
      t->at<f32>(480) = v3;
      t->at<f32>(476) = v3;
      t->at<f32>(472) = v3;
      t->at<f32>(468) = v3;
    }
    { mdl_type05_move(P(t), P((gc<u8>(0x80359A70)))); return; }
  }
  if ( v2 < 1168 )
  {
    if ( v2 >= 1163 )
      { mdl_type00_move(P(t), P((gc<u8>(0x80359A70)))); return; }
    if ( !t->at<u8>(24) )
    {
      v7 = 0.0f;
      v8 = -70.0f;
      t->at<f32>(488) = 0.0f;
      t->at<f32>(484) = v8;
      t->at<f32>(480) = v7;
      t->at<f32>(476) = v7;
      t->at<f32>(472) = v7;
      t->at<f32>(468) = v7;
    }
    { mdl_type05_move(P(t), P((gc<u8>(0x80359A70)))); return; }
  }
  return;
}

// 8014D6A0 eparts590_move__FP7task_st
void eparts590_move(task_st* t) {
    f64 v1 = 0;
    f64 v2 = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    u32 a1 = reinterpret_cast<u32>(t);

  switch ( mem<u16>(a1 + 40) )
  {
    case 0x474:
      a1 = P((u32)mdl_type01_move(P(a1), P((gc<u8>(0x80359A70)))));
      break;
    case 0x475:
    case 0x476:
    case 0x477:
    case 0x478:
    case 0x479:
    case 0x47B:
      a1 = P((u32)mdl_type00_move(P(a1), P((gc<u8>(0x80359A70)))));
      break;
    case 0x47A:
    case 0x482:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 80) = 8;
        v1 = 0.0f;
        mem<u32>(a1 + 84) = 28;
        v2 = 0.3f;
        mem<f32>(a1 + 72) = v1;
        mem<f32>(a1 + 76) = v2;
      }
      goto LABEL_6;
    case 0x47C:
    case 0x47D:
    case 0x47E:
    case 0x47F:
    case 0x480:
    case 0x481:
LABEL_6:
      if ( !mem<u8>(a1 + 24) )
      {
        v3 = 0.0f;
        v4 = -10.0f;
        mem<f32>(a1 + 488) = 0.0f;
        mem<f32>(a1 + 484) = v3;
        mem<f32>(a1 + 480) = v4;
        mem<f32>(a1 + 476) = v3;
        mem<f32>(a1 + 472) = v3;
        mem<f32>(a1 + 468) = v4;
      }
      a1 = P((u32)mdl_type05_move(P(a1), P((gc<u8>(0x80359A70)))));
      break;
    case 0x483:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 1.0f;
        mem<u32>(a1 + 484) = 20;
        mem<u32>(a1 + 480) = -1;
        mem<u32>(a1 + 476) = 255;
        mem<u32>(a1 + 472) = 255;
        mem<u32>(a1 + 468) = 255;
      }
      a1 = P((u32)sp3d_type01_move(P(a1), P((gc<u8>(0x80359A70)))));
      break;
    default:
      return;
  }
  return;
}

// 8014D7AC effect109_move__FP7task_st
void effect109_move(task_st* t) {
    s32 result = 0;
    u8* v5 = nullptr;
    s32 v6 = 0;
    u32* v7 = nullptr;
    s32 v8 = 0;
    s32 v10 = 0;
    f64 v11 = 0;
    f64 v16 = 0;
    f64 v17 = 0;
    f64 v18 = 0;
    f64 v19 = 0;
    f64 v20 = 0;
    f64 v21 = 0;
    f64 v22 = 0;

  v5 = P(&t->at<u8>(24));
  v6 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !*v5 )
    {
      set_seq3(P((gc<u8>(0x80358AA0))), P(v5 + 236));
      at<f32>(v5, 36) = 1.0f;
      if ( v6 )
        at<u32>(v5, 160) = P(mem<u32>(v6 + 12));
      ++*v5;
    }
    while ( !at<u16>(v5, 242) )
    {
      do_seq3(P(v5 + 236));
      result = at<s16>(v5, 246);
      if ( (result & 0x8000u) == 0 )
      {
        v8 = at<s16>(v5, 258);
        if ( v8 == 32 )
        {
          result = b_set_camera_vibration(result, at<u16>(v5, 248), at<u16>(v5, 250));
        }
        else if ( result == 1156 )
        {
          v10 = 0;
          v11 = 100.0f;
          do
          {
            v21 = at<s16>(v5, 254) ^ 0x80000000;
            v16 = at<s16>(v5, 248) ^ 0x80000000;
            make_eparts( at<u16>(v5, 246) + v10++, (f32)((f32)((f64)(s32)(((u32)(s64)(v16)) ^ 0x80000000)) * at<f32>(v5, 32)), (f32)((f32)((f64)(s32)(at<s16>(v5, 250))) * at<f32>(v5, 32)), (f32)((f32)((f64)(s32)(at<s16>(v5, 252))) * at<f32>(v5, 32)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v21)) ^ 0x80000000)) / (f32)v11) * at<f32>(v5, 32)), nullptr, nullptr, nullptr, P(t));
          }
          while ( v10 < 12 );
        }
        else if ( (u16)(result - 1131) <= 2u || result == 1134 )
        {
          mem<u32>(&v5[4 * v8 + 308]) = v8;
          v17 = at<s16>(v5, 254) ^ 0x80000000;
          v19 = at<s16>(v5, 250) ^ 0x80000000;
          make_eparts( at<u16>(v5, 246), (f32)((f32)((f64)(s32)(at<s16>(v5, 248))) * at<f32>(v5, 32)), (f32)((f32)((f64)(s32)(((u32)(s64)(v19)) ^ 0x80000000)) * at<f32>(v5, 32)), (f32)((f32)((f64)(s32)(at<s16>(v5, 252))) * at<f32>(v5, 32)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000)) / 100.0f) * at<f32>(v5, 32)), P(mem<u32>(reinterpret_cast<u8*>(v5) + 160)), P((s32*)&v5[4 * at<s16>(v5, 258) + 308]), nullptr, P(t));
        }
        else if ( result == 839 )
        {
          v22 = at<s16>(v5, 248) ^ 0x80000000;
          make_eparts( 839, (f32)((f64)(s32)(((u32)(s64)(v22)) ^ 0x80000000)), 0.0f, 0.0f, 0.0f, nullptr, nullptr, nullptr, P(t));
        }
        else
        {
          mem<u32>(&v5[4 * v8 + 308]) = v8;
          v18 = at<s16>(v5, 254) ^ 0x80000000;
          v20 = at<s16>(v5, 250) ^ 0x80000000;
          make_eparts( at<u16>(v5, 246), (f32)((f32)((f64)(s32)(at<s16>(v5, 248))) * at<f32>(v5, 32)), (f32)((f32)((f64)(s32)(((u32)(s64)(v20)) ^ 0x80000000)) * at<f32>(v5, 32)), (f32)((f32)((f64)(s32)(at<s16>(v5, 252))) * at<f32>(v5, 32)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v18)) ^ 0x80000000)) / 100.0f) * at<f32>(v5, 32)), P(mem<u32>(reinterpret_cast<u8*>(v5) + 160)), P((s32*)&v5[4 * at<s16>(v5, 258) + 308]), P(mem<u32>(reinterpret_cast<u8*>(v5) + 176)), P(t));
        }
        at<u16>(v5, 246) = -1;
      }
      if ( !at<u16>(v5, 240) )
        goto LABEL_25;
    }
    v7 = P(mem<u32>(reinterpret_cast<u8*>(v5) + 172));
    if ( v7 )
      mem<u32>(v7) = 1;
    kill_task(P(t));
  }
LABEL_25:
  return;
}

// 8014DB6C effect112_move__FP7task_st
void effect112_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s16 v8 = 0;
    f64 v9 = 0;

  v3 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      v7 = t->at<u32>(32);
      t->at<u32>(32) = P(v7 - 1);
      if ( !v7 )
        G<s16>(0x80563B6C) = 1;
    }
    else if ( !t->at<u8>(24) )
    {
      v4 = t->at<s16>(40);
      if ( v4 == 113 )
      {
        set_seq3(P((gc<u8>(0x80359D10))), P(&t->at<u8>(260)));
        t->at<u32>(32) = 264;
      }
      else if ( v4 == 112 )
      {
        set_seq3(P((gc<u8>(0x80359CE0))), P(&t->at<u8>(260)));
        t->at<u32>(32) = 292;
      }
      G<s32>(0x80563B74) = P(mem<u32>(v3 + 172));
      { u64 id_ = name2id("TEKI_01E"); v5 = (u32)(id_ >> 32); v6 = (u32)id_; }
      G<s32>(0x80563B4C) = P(v6);
      G<s32>(0x80563B48) = P(v5);
      G<s32>(0x80563B68) = -1;
      G<s16>(0x80563B6C) = 0;
      G<s16>(0x80563B6E) = 16;
      G<s16>(0x80563B70) = 0;
      make_zanzou02(P((u8*)&G<s32>(0x80563B48)), P(t));
      ++t->at<u8>(24);
    }
    do
    {
      if ( t->at<u16>(266) )
        return kill_task(P(t));
      do_seq3(P(&t->at<u8>(260)));
      v8 = t->at<u16>(270);
      if ( v8 >= 0 )
      {
        if ( t->at<u16>(282) == 1 )
        {
          v9 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( v8, (f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(274))), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(t->at<s16>(278))) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(270) = -1;
      }
    }
    while ( t->at<u16>(264) );
    G<f32>(0x80563B5C) = mem<f32>(v3 + 116);
    G<f32>(0x80563B60) = mem<f32>(v3 + 120);
    G<f32>(0x80563B64) = mem<f32>(v3 + 124);
    G<f32>(0x80563B50) = mem<f32>(v3 + 128);
    G<f32>(0x80563B54) = mem<f32>(v3 + 132);
    G<f32>(0x80563B58) = mem<f32>(v3 + 136);
    return;
  }
  return;
}

// 8014DDBC eparts623_move__FP7task_st
void eparts623_move(task_st* t) {
    s32 v1 = 0;

  v1 = t->at<s16>(40);
  if ( v1 == 1173 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 0.4f;
      t->at<u32>(484) = 20;
      t->at<u32>(480) = 255;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = -1;
    }
    { mdl_type04_move(P(t), P((gc<u8>(0x80359EB0)))); return; }
  }
  else if ( v1 == 1172 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 1.0f;
      t->at<u32>(484) = 20;
      t->at<u32>(480) = -2139074305;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = 255;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x80359EB0)))); return; }
  }
  return;
}

// 8014DE7C effect114_move__FP7task_st
void effect114_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;

  v3 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x80359D40))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
      t->at<u32>(32) = 0;
      unit_matrix(P(&t->at<u8>(88)));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
      t->at<u32>(332) = 0;
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        switch ( result )
        {
          case 2569:
            mem<f32>(gc<u8>(0x80359EDC)) = t->at<f32>(44);
            mem<f32>(gc<u8>(0x80359EE0)) = t->at<f32>(48);
            mem<f32>(gc<u8>(0x80359EE4)) = t->at<f32>(52);
            mem<s32>(gc<u8>(0x80359EF0)) = P(mem<u32>(v3 + 164) + t->at<u32>(332));
            result = make_ray02(P((gc<u8>(0x80359ED8))), P(t));
            t->at<u32>(332) += result;
            break;
          case 2570:
            mem<f32>(gc<u8>(0x80359F28)) = t->at<f32>(44);
            mem<f32>(gc<u8>(0x80359F2C)) = t->at<f32>(48);
            mem<f32>(gc<u8>(0x80359F30)) = t->at<f32>(52);
            mem<s32>(gc<u8>(0x80359F3C)) = P(mem<u32>(v3 + 164) + t->at<u32>(332));
            result = make_ray02(P((gc<u8>(0x80359F24))), P(t));
            t->at<u32>(332) += result;
            break;
          case 638:
            v10 = t->at<s16>(278) ^ 0x80000000;
            v7 = t->at<s16>(274) ^ 0x80000000;
            v4 = t->at<s16>(272) ^ 0x80000000;
            make_eparts( 638, (f32)(t->at<f32>(44) + (f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000))), (f32)(t->at<f32>(48) + (f32)((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000))), (f32)(t->at<f32>(52) + (f32)((f64)(s32)(t->at<s16>(276)))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), nullptr, nullptr, P(t->at<u32>(200)), P(t));
            break;
          case 1173:
          case 1172:
            v5 = t->at<s16>(278) ^ 0x80000000;
            v11 = t->at<s16>(272) ^ 0x80000000;
            v8 = t->at<s16>(274) ^ 0x80000000;
            make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v11)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(88)), nullptr, P(t->at<u32>(200)), P(t));
            break;
          default:
            if ( !t->at<u16>(282) )
            {
              v6 = t->at<s16>(278) ^ 0x80000000;
              v9 = t->at<s16>(274) ^ 0x80000000;
              v12 = t->at<s16>(272) ^ 0x80000000;
              make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v12)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P(t->at<u32>(200)), P(t));
            }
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

// 8014E1E0 eparts624_move__FP7task_st
void eparts624_move(task_st* t) {
    f64 v2 = 0;
    s32 v3 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  if ( !mem<u8>(a1 + 24) )
  {
    unit_matrix(P(a1 + 136));
    trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(136)));
    v2 = 0.0f;
    t->at<f32>(52) = 0.0f;
    t->at<f32>(48) = v2;
    t->at<f32>(44) = v2;
    t->at<u32>(184) = P(&t->at<u8>(136));
  }
  v3 = t->at<s16>(40);
  if ( v3 < 1176 && v3 >= 1174 )
  {
    if ( v3 == 1175 )
      t->at<f32>(76) = 0.05f;
    t->at<u32>(192) = P(set_efc_loop(0, 0x80000000));
    { mdl_type00_move(P(t), P((gc<u8>(0x8035A0B0)))); return; }
  }
  return;
}

// 8014E290 effect115_move__FP7task_st
void effect115_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x80359F70))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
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
    return kill_task(P(t));
  }
  return;
}

// 8014E388 eparts842_move__FP7task_st
void eparts842_move(task_st* t) {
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
  if ( v4 == 1394 )
    { mdl_type00_move(P(t), P((gc<u8>(0x8035A5C8)))); return; }
  if ( v4 < 1394 )
  {
    if ( v4 != 1392 )
    {
      if ( v4 < 1392 )
        return;
      if ( !t->at<u8>(24) )
        t->at<f32>(76) = -0.06f;
    }
    { mdl_type00_move(P(t), P((gc<u8>(0x8035A5C8)))); return; }
  }
  if ( v4 == 1396 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 1.0f;
      t->at<u32>(480) = 9895935;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
  }
  else
  {
    if ( v4 >= 1396 )
      return;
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
  { sp3d_type01_move(P(t), P((gc<u8>(0x8035A5C8)))); return; }
}

// 8014E520 effect116_move__FP7task_st
void effect116_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x8035A0D8))), P(&t->at<u8>(260)));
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

// 8014E660 effect117_move__FP7task_st
void effect117_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s16 v7 = 0;
    f64 v8 = 0;

  v3 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      v6 = t->at<u32>(32);
      t->at<u32>(32) = P(v6 - 1);
      if ( !v6 )
        G<s16>(0x80563BCC) = 1;
    }
    else if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x8035A630))), P(&t->at<u8>(260)));
      t->at<u32>(32) = 132;
      G<s32>(0x80563BD4) = P(mem<u32>(v3 + 172));
      { u64 id_ = name2id("TEPG_01E"); v4 = (u32)(id_ >> 32); v5 = (u32)id_; }
      G<s32>(0x80563BAC) = P(v5);
      G<s32>(0x80563BA8) = P(v4);
      G<s32>(0x80563BC8) = -1;
      G<s16>(0x80563BCC) = 0;
      G<s16>(0x80563BCE) = 16;
      G<s16>(0x80563BD0) = 0;
      make_zanzou02(P((u8*)&G<s32>(0x80563BA8)), P(t));
      ++t->at<u8>(24);
    }
    do
    {
      if ( t->at<u16>(266) )
        return kill_task(P(t));
      do_seq3(P(&t->at<u8>(260)));
      v7 = t->at<u16>(270);
      if ( v7 >= 0 )
      {
        if ( t->at<u16>(282) == 1 )
        {
          v8 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( v7, (f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(274))), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(t->at<s16>(278))) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(270) = -1;
      }
    }
    while ( t->at<u16>(264) );
    G<f32>(0x80563BBC) = mem<f32>(v3 + 116);
    G<f32>(0x80563BC0) = mem<f32>(v3 + 120);
    G<f32>(0x80563BC4) = mem<f32>(v3 + 124);
    G<f32>(0x80563BB0) = mem<f32>(v3 + 128);
    G<f32>(0x80563BB4) = mem<f32>(v3 + 132);
    G<f32>(0x80563BB8) = mem<f32>(v3 + 136);
    return;
  }
  return;
}

// 8014E878 effect118_move__FP7task_st
void effect118_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s16 v7 = 0;
    f64 v8 = 0;

  v3 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      v6 = t->at<u32>(32);
      t->at<u32>(32) = P(v6 - 1);
      if ( !v6 )
        G<s16>(0x80563BFC) = 1;
    }
    else if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x8035A660))), P(&t->at<u8>(260)));
      t->at<u32>(32) = 142;
      G<s32>(0x80563C04) = P(mem<u32>(v3 + 172));
      { u64 id_ = name2id("TEFE_01E"); v4 = (u32)(id_ >> 32); v5 = (u32)id_; }
      G<s32>(0x80563BDC) = P(v5);
      G<s32>(0x80563BD8) = P(v4);
      G<s32>(0x80563BF8) = -1;
      G<s16>(0x80563BFC) = 0;
      G<s16>(0x80563BFE) = 16;
      G<s16>(0x80563C00) = 0;
      make_zanzou02(P((u8*)&G<s32>(0x80563BD8)), P(t));
      ++t->at<u8>(24);
    }
    do
    {
      if ( t->at<u16>(266) )
        return kill_task(P(t));
      do_seq3(P(&t->at<u8>(260)));
      v7 = t->at<u16>(270);
      if ( v7 >= 0 )
      {
        if ( t->at<u16>(282) == 1 )
        {
          v8 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( v7, (f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(274))), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(t->at<s16>(278))) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(270) = -1;
      }
    }
    while ( t->at<u16>(264) );
    G<f32>(0x80563BEC) = mem<f32>(v3 + 116);
    G<f32>(0x80563BF0) = mem<f32>(v3 + 120);
    G<f32>(0x80563BF4) = mem<f32>(v3 + 124);
    G<f32>(0x80563BE0) = mem<f32>(v3 + 128);
    G<f32>(0x80563BE4) = mem<f32>(v3 + 132);
    G<f32>(0x80563BE8) = mem<f32>(v3 + 136);
    return;
  }
  return;
}

// 8014EA90 eparts632_move__FP7task_st
void eparts632_move(task_st* t) {
    s32 v1 = 0;
    f64 v2 = 0;
    f64 v3 = 0;

  v1 = t->at<s16>(40);
  if ( v1 == 1192 )
  {
    if ( !t->at<u8>(24) )
    {
      v2 = 1.0f;
      t->at<u16>(42) |= 1u;
      t->at<f32>(488) = v2;
      t->at<u32>(480) = -10223361;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x8035B2E0)))); return; }
  }
  if ( v1 >= 1192 )
  {
    if ( v1 >= 1194 )
      return;
    if ( !t->at<u8>(24) )
    {
      v3 = 1.0f;
      t->at<u16>(42) |= 1u;
      t->at<f32>(488) = v3;
      t->at<u32>(480) = -1;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x8035B2E0)))); return; }
  }
  if ( v1 >= 1182 )
    { mdl_type03_move(P(t), P((gc<u8>(0x8035B2E0)))); return; }
  return;
}

// 8014EB84 effect119_move__FP7task_st
void effect119_move(task_st* t) {
    alignas(8) u8 frame_[304] = {};  // original stack layout
    f32 (&v69)[3] = *reinterpret_cast<f32 (*)[3]>(frame_ + 8);
    f32& v70 = *reinterpret_cast<f32*>(frame_ + 20);
    f32& v71 = *reinterpret_cast<f32*>(frame_ + 24);
    f32& v72 = *reinterpret_cast<f32*>(frame_ + 28);
    f32 (&v73)[3] = *reinterpret_cast<f32 (*)[3]>(frame_ + 32);
    f32& v74 = *reinterpret_cast<f32*>(frame_ + 44);
    f32& v75 = *reinterpret_cast<f32*>(frame_ + 48);
    f32& v76 = *reinterpret_cast<f32*>(frame_ + 52);
    char& v77 = *reinterpret_cast<char*>(frame_ + 56);
    s64& v78 = *reinterpret_cast<s64*>(frame_ + 152);
    s64& v79 = *reinterpret_cast<s64*>(frame_ + 160);
    f64& v80 = *reinterpret_cast<f64*>(frame_ + 168);
    f64& v81 = *reinterpret_cast<f64*>(frame_ + 176);
    f32* v6 = nullptr;
    s32* v7 = nullptr;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    f32* v12 = nullptr;
    f64 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    f64 v16 = 0;
    s32* v17 = nullptr;
    s32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    s32 zanzou02__FP13ZANZOU00_INFOP7task_st = 0;
    u8* v22 = nullptr;
    u8* v23 = nullptr;
    s32 i = 0;
    s32 v25 = 0;
    f64 v26 = 0;
    s32 v27 = 0;
    s32 v28 = 0;
    s32 v29 = 0;
    s32 v30 = 0;
    f64 v31 = 0;
    s32 v32 = 0;
    s32 v33 = 0;
    f64 v34 = 0;
    s32 v35 = 0;
    s32 v36 = 0;
    f64 v37 = 0;
    f64 v38 = 0;
    f64 v39 = 0;
    s32 v40 = 0;
    s32 v41 = 0;
    u32 v42 = 0;
    s32 v43 = 0;
    s32 v44 = 0;
    s32 v45 = 0;
    s32 v46 = 0;
    f64 v47 = 0;
    u8* v48 = nullptr;
    u8* v49 = nullptr;
    f32* v51 = nullptr;
    f32* v52 = nullptr;
    f64 v53 = 0;
    s32 v54 = 0;
    s32 v55 = 0;
    f64 v56 = 0;
    f64 v57 = 0;
    s32 v58 = 0;
    f64 v59 = 0;
    f64 v60 = 0;
    s32 v61 = 0;
    f64 v62 = 0;
    f64 v63 = 0;

  v6 = P(&v76);
  v7 = P((s32*)(gc<u8>(0x802700D1) + (3)));
  v8 = t->at<u32>(200);
  v9 = 12;
  do
  {
    v10 = mem<s32>(v7 + (1));
    v7 += 2;
    v11 = mem<s32>(v7);
    mem<u32>(reinterpret_cast<u8*>(v6) + 4) = P(v10);
    v6 += 2;
    mem<u32>(v6) = v11;
    --v9;
  }
  while ( v9 );
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) != 1 )
    {
      if ( t->at<u8>(24) )
        goto LABEL_13;
      set_seq3(P((gc<u8>(0x8035A690))), P(&t->at<u8>(260)));
      v12 = P(mem<u32>(v8 + 12));
      v13 = (f32)(mem<f32>(v8 + 4) - mem<f32>(v12 + (7)));
      v14 = (f32)(mem<f32>(v8) - mem<f32>(v12 + (3)));
      v15 = (f32)(mem<f32>(v8 + 8) - mem<f32>(v12 + (11)));
      v16 = get_sqrt((f32)ppc_fmadds((f32)v15, (f32)v15, (f32)ppc_fmadds((f32)v14, (f32)v14, (f32)((f32)v13 * (f32)v13))));
      v17 = P((s32*)&G<u8>(0x80563D68));
      v18 = 0;
      t->at<f32>(228) = (f32)v14 / (f32)v16;
      t->at<f32>(232) = (f32)v13 / (f32)v16;
      t->at<f32>(236) = (f32)v15 / (f32)v16;
      t->at<u32>(332) = 0;
      t->at<u32>(336) = 0;
      t->at<u32>(32) = 194;
      do
      {
        mem<s32>(v17 + (11)) = P(mem<u32>(v8 + 172) + t->at<u32>(336));
        { u64 id_ = name2id("SFSW_02E"); v19 = (u32)(id_ >> 32); v20 = (u32)id_; }
        mem<s32>(v17 + (1)) = P(v20);
        mem<s32>(v17) = P(v19);
        mem<s32>(v17 + (8)) = -1;
        mem<u16>(reinterpret_cast<u8*>(v17) + 36) = 0;
        mem<u16>(reinterpret_cast<u8*>(v17) + 38) = 16;
        mem<u16>(reinterpret_cast<u8*>(v17) + 40) = 0;
        zanzou02__FP13ZANZOU00_INFOP7task_st = make_zanzou02(P((u8*)v17), P(t));
        ++v18;
        v17 += 12;
        t->at<u32>(336) += zanzou02__FP13ZANZOU00_INFOP7task_st;
      }
      while ( v18 < 2 );
      ++t->at<u8>(24);
    }
    v22 = P((u8*)&G<u8>(0x80563DC8));
    v23 = P((u8*)&v77);
    for ( i = 0; i < 8; ++i )
    {
      rot_trans_vect(P(v23), P(v22), P(mem<u32>(v8 + 12)));
      v23 += 12;
      v22 += 12;
    }
    v25 = t->at<u32>(32);
    t->at<u32>(32) = P(v25 - 1);
    if ( !v25 )
    {
      G<s16>(0x80563D8C) = 1;
      G<s16>(0x80563DBC) = 1;
    }
    do
    {
LABEL_13:
      if ( t->at<u16>(266) )
      {
        OSReport("LSR_BUF %d\n", P(t->at<u32>(332)));
        kill_task(P(t));
        goto LABEL_35;
      }
      do_seq3(P(&t->at<u8>(260)));
      if ( t->at<s16>(270) >= 0 )
      {
        set_vector3d(P((u8*)v69), 10000.0f, G<f32>(0x80563DCC), -6000.0f);
        set_vector3d(P((u8*)&v70), 12000.0f, G<f32>(0x80563DCC), 0.0f);
        set_vector3d(P((u8*)v73), 10000.0f, G<f32>(0x80563DCC), 6000.0f);
        v27 = t->at<s16>(270);
        switch ( v27 )
        {
          case 589:
            G<s32>(0x80563C84) = P(mem<u32>(v8 + 164) + t->at<u32>(332));
            G<s32>(0x80563C68) = P((s32)&G<u8>(0x80563DC8));
            G<s32>(0x80563C6C) = P((s32)&G<f32>(0x80563DCC));
            G<s32>(0x80563C70) = P((s32)&G<u8>(0x80563DD0));
            G<f32>(0x80563C74) = v70;
            G<f32>(0x80563C78) = v71;
            G<f32>(0x80563C7C) = v72;
            G<s32>(0x80563C80) = P((s32)(gc<u8>(0x8035B3D0)));
            t->at<u32>(332) += make_laser(589, P((u8*)&G<s32>(0x80563C68)), P(t));
            break;
          case 119:
            game_rand();
            v28 = t->at<s16>(282);
            if ( (u16)v28 )
            {
              if ( v28 == 1 )
              {
                G<s32>(0x80563C44) = P(mem<u32>(v8 + 164) + t->at<u32>(332));
                G<s32>(0x80563C28) = P((s32)&G<u8>(0x80563DC8));
                G<s32>(0x80563C2C) = P((s32)&G<f32>(0x80563DCC));
                G<s32>(0x80563C30) = P((s32)&G<u8>(0x80563DD0));
                G<f32>(0x80563C34) = v70;
                G<f32>(0x80563C38) = v71;
                G<f32>(0x80563C3C) = v72;
                G<s32>(0x80563C40) = P((s32)(gc<u8>(0x8035B3D0)));
                t->at<u32>(332) += make_laser(119, P((u8*)&G<s32>(0x80563C28)), P(t));
              }
              else
              {
                G<s32>(0x80563C64) = P(mem<u32>(v8 + 164) + t->at<u32>(332));
                G<s32>(0x80563C48) = P((s32)&G<u8>(0x80563DC8));
                G<s32>(0x80563C4C) = P((s32)&G<f32>(0x80563DCC));
                G<s32>(0x80563C50) = P((s32)&G<u8>(0x80563DD0));
                G<f32>(0x80563C54) = v73[0];
                G<f32>(0x80563C58) = v73[1];
                G<f32>(0x80563C5C) = v73[2];
                G<s32>(0x80563C60) = P((s32)(gc<u8>(0x8035B3D0)));
                t->at<u32>(332) += make_laser(119, P((u8*)&G<s32>(0x80563C48)), P(t));
              }
            }
            else
            {
              G<s32>(0x80563C24) = P(mem<u32>(v8 + 164) + t->at<u32>(332));
              G<s32>(0x80563C08) = P((s32)&G<u8>(0x80563DC8));
              G<s32>(0x80563C0C) = P((s32)&G<f32>(0x80563DCC));
              G<s32>(0x80563C10) = P((s32)&G<u8>(0x80563DD0));
              G<f32>(0x80563C14) = v69[0];
              G<f32>(0x80563C18) = v69[1];
              G<f32>(0x80563C1C) = v69[2];
              G<s32>(0x80563C20) = P((s32)(gc<u8>(0x8035B3D0)));
              t->at<u32>(332) += make_laser(119, P((u8*)&G<s32>(0x80563C08)), P(t));
            }
            break;
          case 1117:
            v29 = rnd(500);
            v30 = t->at<s16>(282);
            v78 = v29 ^ 0x80000000;
            v31 = (f32)(mem<f32>((u32)(&G<u8>(0x80563DC8)) + 4 * (3 * v30 + 5)) + (f32)((f64)(s32)(((u32)(s64)(v78)) ^ 0x80000000)));
            v32 = rnd(500);
            v33 = t->at<s16>(282);
            v79 = v32 ^ 0x80000000;
            v34 = (f32)((f32)(mem<f32>((u32)(&G<u8>(0x80563DC8)) + 4 * (3 * v33 + 4)) - 500.0f) + (f32)((f64)(s32)(((u32)(s64)(v79)) ^ 0x80000000)));
            v35 = rnd(500);
            v36 = t->at<s16>(282);
            v80 = v35 ^ 0x80000000;
            set_vector3d( P((u8*)&v74), (f32)((f32)(mem<f32>((u32)(&G<u8>(0x80563DC8)) + 4 * (3 * v36 + 3)) - 2000.0f) + (f32)((f64)(s32)(((u32)(s64)(v80)) ^ 0x80000000))), v34, v31);
            v37 = v74;
            v38 = v75;
            mem<u32>((u32)(&G<u8>(0x80563C88)) + 4 * (8 * t->at<s16>(282) + 7)) = mem<u32>(v8 + 164) + t->at<u32>(332);
            v39 = v76;
            mem<u32>((u32)(&G<u8>(0x80563C88)) + 4 * (8 * t->at<s16>(282))) = (char*)&G<u8>(0x80563DC8) + 12 * t->at<s16>(282) + 12;
            mem<u32>((u32)(&G<u8>(0x80563C88)) + 4 * (8 * t->at<s16>(282) + 1)) = (char*)&G<u8>(0x80563DC8) + 12 * t->at<s16>(282) + 16;
            mem<u32>((u32)(&G<u8>(0x80563C88)) + 4 * (8 * t->at<s16>(282) + 2)) = (char*)&G<u8>(0x80563DC8) + 12 * t->at<s16>(282) + 20;
            mem<f32>((u32)(&G<u8>(0x80563C88)) + 4 * (8 * t->at<s16>(282) + 3)) = v37;
            mem<f32>((u32)(&G<u8>(0x80563C88)) + 4 * (8 * t->at<s16>(282) + 4)) = v38;
            mem<f32>((u32)(&G<u8>(0x80563C88)) + 4 * (8 * t->at<s16>(282) + 5)) = v39;
            mem<u32>((u32)(&G<u8>(0x80563C88)) + 4 * (8 * t->at<s16>(282) + 6)) = (gc<u8>(0x8035B410));
            t->at<u32>(332) += make_laser( 1117, P((u8*)&G<u8>(0x80563C88) + 32 * t->at<s16>(282)), P(t));
            break;
          default:
            v40 = t->at<s16>(282);
            if ( (u16)v40 )
            {
              if ( v40 == 16 )
              {
                v81 = t->at<s16>(272) ^ 0x80000000;
                make_eparts( v27, (f32)((f64)(s32)(((u32)(s64)(v81)) ^ 0x80000000)), 0.0f, 0.0f, 0.0f, nullptr, nullptr, nullptr, P(t));
              }
              else
              {
                v44 = t->at<s16>(272);
                v45 = t->at<s16>(274);
                v78 = t->at<s16>(278) ^ 0x80000000;
                v46 = t->at<s16>(276);
                v80 = v45 ^ 0x80000000;
                v47 = t->at<f32>(56);
                v81 = v44 ^ 0x80000000;
                v48 = P(t->at<u32>(184));
                v49 = P(t->at<u32>(200));
                v79 = (u32)(v46 ^ 0x80000000);
                make_eparts( v27, (f32)((f32)((f64)(s32)(((u32)(s64)(v81)) ^ 0x80000000)) * (f32)v47), (f32)((f32)((f64)(s32)(((u32)(s64)(v80)) ^ 0x80000000)) * (f32)v47), (f32)((f32)((f64)(s32)(((u32)(s64)(v79)) ^ 0x80000000)) * (f32)v47), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v78)) ^ 0x80000000)) / 100.0f) * (f32)v47), P(v48), nullptr, P(v49), P(t));
              }
            }
            else
            {
              unit_matrix(P(&t->at<u8>(88)));
              v41 = t->at<s16>(276);
              v42 = t->at<s16>(274) ^ 0x80000000;
              v80 = t->at<s16>(272) ^ 0x80000000;
              v79 = (u32)(v42);
              v78 = (u32)(v41 ^ 0x80000000);
              trans_matrix( (f32)((f64)(s32)(((u32)(s64)(v80)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v79)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v78)) ^ 0x80000000)), P(&t->at<u8>(88)));
              scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
              mul_matrix(P(t->at<u32>(184)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
              unit_vector3d(P(&t->at<u8>(216)));
              rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(&t->at<u8>(88)));
              v43 = t->at<s16>(278);
              v81 = v43 ^ 0x80000000;
              make_eparts( t->at<u16>(270), t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v81)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), nullptr, nullptr, P(t->at<u32>(200)), P(t));
            }
            break;
        }
        t->at<u16>(270) = -1;
      }
    }
    while ( t->at<u16>(264) );
    v51 = P((f32*)&G<u8>(0x80563DC8));
    G<f32>(0x80563D7C) = mem<f32>(v8 + 116);
    v52 = P((f32*)&G<u8>(0x80563C88));
    v53 = 2000.0f;
    v54 = 0;
    G<f32>(0x80563D80) = mem<f32>(v8 + 120);
    G<f32>(0x80563D84) = mem<f32>(v8 + 124);
    G<f32>(0x80563D70) = mem<f32>(v8 + 128);
    G<f32>(0x80563D74) = mem<f32>(v8 + 132);
    G<f32>(0x80563D78) = mem<f32>(v8 + 136);
    G<f32>(0x80563DAC) = mem<f32>(v8 + 140);
    G<f32>(0x80563DB0) = mem<f32>(v8 + 144);
    G<f32>(0x80563DB4) = mem<f32>(v8 + 148);
    G<f32>(0x80563DA0) = mem<f32>(v8 + 152);
    G<f32>(0x80563DA4) = mem<f32>(v8 + 156);
    G<f32>(0x80563DA8) = mem<f32>(v8 + 160);
    do
    {
      v55 = rnd(500);
      v56 = mem<f32>(v51 + (5));
      v81 = v55 ^ 0x80000000;
      v57 = (f32)((f32)v56 + (f32)((f64)(s32)(((u32)(s64)(v81)) ^ 0x80000000)));
      v58 = rnd(500);
      v59 = mem<f32>(v51 + (4));
      v80 = v58 ^ 0x80000000;
      v60 = (f32)((f32)v59 + (f32)((f64)(s32)(((u32)(s64)(v80)) ^ 0x80000000)));
      v61 = rnd(500);
      v62 = (f32)(mem<f32>(v51 + (3)) - (f32)v53);
      v79 = v61 ^ 0x80000000;
      set_vector3d( P((u8*)&v74), (f32)((f32)v62 + (f32)((f64)(s32)(((u32)(s64)(v79)) ^ 0x80000000))), v60, v57);
      ++v54;
      v26 = v75;
      mem<f32>(v52 + (3)) = v74;
      v51 += 3;
      v63 = v76;
      mem<f32>(v52 + (4)) = v26;
      mem<f32>(v52 + (5)) = v63;
      v52 += 8;
    }
    while ( v54 < 7 );
  }
LABEL_35:
  return;
}

// 8014F4D8 effect120_move__FP7task_st
void effect120_move(task_st* t) {
    alignas(8) u8 frame_[80] = {};  // original stack layout
    f32& v19 = *reinterpret_cast<f32*>(frame_ + 8);
    f32& v20 = *reinterpret_cast<f32*>(frame_ + 12);
    f32& v21 = *reinterpret_cast<f32*>(frame_ + 16);
    u32 (&v22)[3] = *reinterpret_cast<u32 (*)[3]>(frame_ + 20);
    u32 (&v23)[7] = *reinterpret_cast<u32 (*)[7]>(frame_ + 32);
    s32 v2 = 0;
    s32 result = 0;
    u32* v4 = nullptr;
    f64 v5 = 0;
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

  v2 = t->at<u32>(200);
  result = mem<s32>(gc<u8>(0x80270160));
  v22[0] = mem<s32>(gc<u8>(0x80270150));
  v22[1] = mem<s32>(gc<u8>(0x80270154));
  v22[2] = mem<s32>(gc<u8>(0x80270158));
  v23[0] = mem<s32>(gc<u8>(0x8027015C));
  v23[1] = mem<s32>(gc<u8>(0x80270160));
  v23[2] = mem<s32>(gc<u8>(0x80270164));
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x8035B440))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( result == 120 )
        {
          if ( t->at<u16>(282) )
          {
            rot_trans_vect(P((u8*)v23), P(&t->at<u8>(216)), P(mem<u32>(v2 + 12)));
            v12 = 400.0f;
            t->at<f32>(216) = t->at<f32>(216) - 100.0f;
            G<s32>(0x80563E64) = P(mem<u32>(v2 + 164) + t->at<u32>(332));
            G<s32>(0x80563E48) = P((s32)(&t->at<u8>(216)));
            G<s32>(0x80563E4C) = P((s32)(&t->at<u8>(220)));
            G<s32>(0x80563E50) = P((s32)(&t->at<u8>(224)));
            v13 = mem<f32>(v2);
            v19 = mem<f32>(v2) - t->at<f32>(216);
            v14 = mem<f32>(v2 + 4);
            v20 = mem<f32>(v2 + 4) - t->at<f32>(220);
            v15 = (f32)((f32)v14 + v20);
            v16 = mem<f32>(v2 + 8);
            v17 = t->at<f32>(224);
            v18 = (f32)(mem<f32>(v2 + 8) - (f32)v12);
            G<f32>(0x80563E54) = (f32)v13 + v19;
            G<f32>(0x80563E58) = v15;
            G<s32>(0x80563E60) = P((s32)(gc<u8>(0x8035B490)));
            v21 = (f32)v18 - (f32)v17;
            G<f32>(0x80563E5C) = (f32)v16 + v21;
            result = make_laser(120, P((u8*)&G<s32>(0x80563E48)), P(t));
          }
          else
          {
            rot_trans_vect(P((u8*)v22), P((u8*)&v19), P(mem<u32>(v2 + 12)));
            v5 = 400.0f;
            t->at<f32>(44) = v19 - 100.0f;
            t->at<f32>(48) = v20;
            t->at<f32>(52) = v21;
            G<s32>(0x80563E44) = P(mem<u32>(v2 + 164));
            G<s32>(0x80563E28) = P((s32)(&t->at<u8>(44)));
            G<s32>(0x80563E2C) = P((s32)(&t->at<u8>(48)));
            G<s32>(0x80563E30) = P((s32)(&t->at<u8>(52)));
            v6 = mem<f32>(v2);
            v19 = mem<f32>(v2) - t->at<f32>(44);
            v7 = mem<f32>(v2 + 4);
            v20 = mem<f32>(v2 + 4) - t->at<f32>(48);
            v8 = (f32)((f32)v7 + v20);
            v9 = mem<f32>(v2 + 8);
            v10 = t->at<f32>(52);
            v11 = (f32)((f32)v5 + mem<f32>(v2 + 8));
            G<f32>(0x80563E34) = (f32)v6 + v19;
            G<f32>(0x80563E38) = v8;
            G<s32>(0x80563E40) = P((s32)(gc<u8>(0x8035B490)));
            v21 = (f32)v11 - (f32)v10;
            G<f32>(0x80563E3C) = (f32)v9 + v21;
            result = make_laser(120, P((u8*)&G<s32>(0x80563E28)), P(t));
            t->at<u32>(332) = P(result);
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

// 8014F780 eparts626_move__FP7task_st
void eparts626_move(task_st* t) {
    u8* v2 = nullptr;
    u8* v3 = nullptr;
    s32 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = P(a1 + 332);
  if ( !mem<u8>(a1 + 24) )
  {
    mem<u16>(a1 + 496) = P(get_set_no(P((gc<u8>(0x8035B870))), mem<u16>(a1 + 40)));
    a1 = P((u32)(gc<u8>(0x8037C4C0)));
    v3 = P((gc<u8>(0x8035B870) + 1 * (20 * t->at<s16>(496))));
    mem<u16>(v2) = mem<u16>(v3);
    at<u16>(v2, 2) = P(at<u16>(v3, 2));
    at<u32>(v2, 4) = P(at<u32>(v3, 4));
    at<u32>(v2, 8) = P(at<u32>(v3, 8));
    at<u32>(v2, 12) = P(at<u32>(v3, 12));
    at<u32>(v2, 16) = P(at<u32>(v3, 16));
    at<u32>(v2, 4) = P(mem<s32>(gc<u8>(0x8037C4C0) + 4 * ((&G<u8>(0x804A29B8))[0])));
    if ( t->at<u16>(40) == 1176 )
      at<u32>(v2, 4) = -1;
  }
  v4 = t->at<s16>(40);
  if ( v4 == 1180 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 0.0f;
      v5 = get_sin(1820);
      v6 = -v5;
      v7 = 1.0f;
      v8 = 0.0f;
      t->at<f32>(484) = v6;
      t->at<f32>(480) = v7;
      t->at<f32>(476) = v8;
      v9 = get_sin(1820);
      v10 = 20.0f;
      t->at<f32>(472) = -(f32)(20.0f * (f32)v9);
      t->at<f32>(468) = v10;
      t->at<u32>(80) = 8;
    }
    { mdl_type05_move(P(t), P(v2)); return; }
  }
  else if ( v4 >= 1180 )
  {
    if ( v4 < 1182 )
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
      { sp3d_type01_move(P(t), P(v2)); return; }
    }
  }
  else
  {
    if ( v4 == 1177 )
    {
      if ( !t->at<u8>(24) )
        t->at<f32>(76) = 0.1f;
    }
    else if ( v4 < 1176 )
    {
      return;
    }
    { mdl_type01_move(P(t), P(v2)); return; }
  }
  return;
}

// 8014F964 effect121_move__FP7task_st
void effect121_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x8035B4D0))), P(&t->at<u8>(260)));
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

// 8014FAA4 eparts644_move__FP7task_st
void eparts644_move(task_st* t) {
    s32 v1 = 0;
    s32 v2 = 0;
    f64 v3 = 0;

  if ( !t->at<u8>(24) )
  {
    t->at<f32>(60) = 0.6f;
    v1 = t->at<s16>(40);
    if ( v1 == 1196 )
    {
      t->at<f32>(72) = -0.01f;
    }
    else if ( v1 >= 1196 )
    {
      if ( v1 <= 1197 )
        t->at<f32>(72) = 0.03f;
    }
    else if ( v1 == 1194 )
    {
      t->at<f32>(72) = 0.02f;
    }
    else if ( v1 >= 1194 )
    {
      t->at<f32>(72) = 0.02f;
    }
  }
  v2 = t->at<s16>(40);
  if ( v2 >= 1280 )
  {
    if ( v2 < 1282 )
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
      { sp3d_type03_move(P(t), P((gc<u8>(0x8035BC38)))); return; }
    }
  }
  else if ( v2 < 1199 && v2 >= 1194 )
  {
    { mdl_type00_move(P(t), P((gc<u8>(0x8035BC38)))); return; }
  }
  return;
}

// 8014FBA0 effect122_move__FP7task_st
void effect122_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x8035B8E8))), P(&t->at<u8>(260)));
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

// 8014FCE0 eparts685_move__FP7task_st
void eparts685_move(task_st* t) {
    s32 v2 = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    s32 v9 = 0;
    f64 v10 = 0;
    f64 v12 = 0;
  t->at<u16>(42) |= 2u;
  v2 = t->at<s16>(40);
  if ( v2 == 1236 )
  {
    if ( !t->at<u8>(24) )
    {
      v6 = 5.0f;
      v7 = 0.0f;
      t->at<f32>(60) = 5.0f;
      v8 = 30.0f;
      t->at<f32>(488) = v7;
      t->at<f32>(484) = v7;
      t->at<f32>(480) = v8;
      t->at<f32>(476) = v7;
      t->at<f32>(472) = v7;
      t->at<f32>(468) = v6;
    }
    { sp3d_type03_move(P(t), P((gc<u8>(0x8035C4E8)))); return; }
  }
  else if ( v2 >= 1236 )
  {
    if ( v2 < 1238 )
    {
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(60) = 2.5f;
        t->at<u32>(80) = 35;
        v12 = rnd(500) ^ 0x80000000;
        t->at<f32>(488) = (f32)((f64)(s32)(((u32)(s64)(v12)) ^ 0x80000000)) / 100.0f;
        v9 = rnd(500);
        v10 = 0.0f;
        t->at<f32>(484) = (f32)((f64)(s32)(v9)) / 100.0f;
        t->at<f32>(480) = v10;
        t->at<f32>(476) = v10;
        t->at<f32>(472) = v10;
        t->at<f32>(468) = v10;
      }
      { sp3d_type03_move(P(t), P((gc<u8>(0x8035C4E8)))); return; }
    }
  }
  else if ( v2 >= 1235 )
  {
    if ( !t->at<u8>(24) )
    {
      v3 = 0.0f;
      v4 = 15.0f;
      t->at<f32>(488) = 0.0f;
      v5 = 5.0f;
      t->at<f32>(484) = v3;
      t->at<f32>(480) = v4;
      t->at<f32>(476) = v3;
      t->at<f32>(472) = v3;
      t->at<f32>(468) = v5;
    }
    { mdl_type05_move(P(t), P((gc<u8>(0x8035C4E8)))); return; }
  }
  return;
}

// 8014FE68 eparts649_move__FP7task_st
void eparts649_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;

  result = set_efc_loop(24, 0x80000000);
  t->at<u32>(192) = P(result);
  if ( t->at<u8>(25) == 1 )
  {
    result = t->at<u32>(32);
    t->at<u32>(32) = P(result - 1);
    if ( !result )
      return kill_task(P(t));
  }
  else if ( !t->at<u8>(25) )
  {
    t->at<u32>(32) = 133;
    ++t->at<u8>(25);
  }
  v3 = t->at<s16>(40);
  if ( v3 == 1202 )
  {
    if ( !t->at<u8>(24) )
      t->at<f32>(76) = 0.05f;
    { mdl_type01_move(P(t), P((gc<u8>(0x8035C4E8)))); return; }
  }
  if ( v3 < 1202 )
  {
    if ( v3 >= 1201 )
    {
      if ( !t->at<u8>(24) )
        t->at<f32>(76) = 0.1f;
    }
    else if ( v3 < 1199 )
    {
      return;
    }
    { mdl_type01_move(P(t), P((gc<u8>(0x8035C4E8)))); return; }
  }
  if ( v3 < 1204 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 1.0f;
      t->at<u32>(480) = -10223361;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x8035C4E8)))); return; }
  }
  return;
}

// 8014FFD4 effect123_move__FP7task_st
void effect123_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    u32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    f64 v13 = 0;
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

  v3 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    v4 = -3570.0f;
    t->at<f32>(216) = 0.0f;
    v5 = 1740.0f;
    t->at<f32>(220) = v4;
    t->at<f32>(224) = v5;
    mul_matrix(P(mem<u32>(v3 + 12)), P((u8*)(mem<u32>(v3 + 48) + 5448)), P(&t->at<u8>(136)));
    rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(&t->at<u8>(136)));
    unit_matrix(P(&t->at<u8>(136)));
    rot_x_matrix(-1747, P(&t->at<u8>(136)));
    mul_matrix(P((u8*)(mem<u32>(v3 + 48) + 5448)), P(&t->at<u8>(136)), P(&t->at<u8>(136)));
    mul_matrix(P(mem<u32>(v3 + 12)), P(&t->at<u8>(136)), P(&t->at<u8>(136)));
    trans_matrix2(t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), P(&t->at<u8>(136)));
    v6 = (s8)t->at<u8>(24);
    if ( v6 == 2 )
    {
      v7 = t->at<u32>(32);
      t->at<u32>(32) = P(v7 - 1);
      if ( !v7 )
      {
        make_eparts( 1235, 0.0f, 0.0f, 0.0f, 1.0f, P(&t->at<u8>(136)), nullptr, nullptr, P(t));
        t->at<u32>(32) = 10;
      }
      v8 = t->at<u32>(36);
      t->at<u32>(36) = P(v8 - 1);
      if ( !v8 )
      {
        make_eparts( 1236, 0.0f, 0.0f, 0.0f, 1.0f, P(&t->at<u8>(136)), nullptr, nullptr, P(t));
        v9 = game_rand();
        t->at<u32>(36) = P(rol32((v9 << 30) - (v9 >> 31), 2) + (v9 >> 31) + 3);
      }
      if ( t->at<u16>(268) == 127 )
        ++t->at<u8>(24);
    }
    else if ( v6 >= 2 )
    {
      if ( v6 == 4 )
      {
        v10 = t->at<u32>(32);
        t->at<u32>(32) = P(v10 - 1);
        if ( !v10 )
        {
          make_eparts( 1237, 0.0f, 0.0f, 0.0f, 1.0f, P(&t->at<u8>(136)), nullptr, nullptr, P(t));
          make_eparts( 1237, 0.0f, 0.0f, 0.0f, 1.0f, P(&t->at<u8>(136)), nullptr, nullptr, P(t));
          t->at<u32>(32) = 1;
        }
        if ( t->at<u16>(268) == 269 )
          ++t->at<u8>(24);
      }
      else if ( v6 < 4 && t->at<u16>(268) == 144 )
      {
        t->at<u32>(32) = 0;
        ++t->at<u8>(24);
      }
    }
    else if ( t->at<u8>(24) )
    {
      if ( v6 >= 0 && t->at<u16>(268) == 99 )
      {
        t->at<u32>(32) = 0;
        t->at<u32>(36) = 0;
        ++t->at<u8>(24);
      }
    }
    else
    {
      set_seq3(P((gc<u8>(0x8035BCC8))), P(&t->at<u8>(260)));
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
        else if ( result == 125 )
        {
          v13 = t->at<s16>(278) ^ 0x80000000;
          result = make_efc( 125, 0, 0, 0, P(t), mem<f32>(v3), 0.0f, mem<f32>(v3 + 8), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v13)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)));
        }
        else if ( result == 32 )
        {
          v14 = t->at<s16>(272) ^ 0x80000000;
          t->at<f32>(216) = (f64)(s32)(((u32)(s64)(v14)) ^ 0x80000000);
          v17 = t->at<s16>(274) ^ 0x80000000;
          t->at<f32>(220) = (f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000);
          v18 = t->at<s16>(276) ^ 0x80000000;
          t->at<f32>(224) = (f64)(s32)(((u32)(s64)(v18)) ^ 0x80000000);
          rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(t->at<u32>(184)));
          unit_matrix(P(&t->at<u8>(88)));
          trans_matrix2(t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), P(&t->at<u8>(88)));
          v21 = t->at<s16>(278) ^ 0x80000000;
          result = make_efc( t->at<s16>(270), P(&t->at<u8>(88)), 0, 0, P(t), 0.0f, 0.0f, 0.0f, (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v21)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)));
        }
        else if ( (u16)v11 )
        {
          if ( v11 == 1 )
          {
            v16 = t->at<s16>(278) ^ 0x80000000;
            v23 = t->at<s16>(272) ^ 0x80000000;
            v20 = t->at<s16>(274) ^ 0x80000000;
            make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v23)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v20)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v16)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(136)), nullptr, P(t->at<u32>(200)), P(t));
          }
        }
        else
        {
          v15 = t->at<s16>(278) ^ 0x80000000;
          v19 = t->at<s16>(274) ^ 0x80000000;
          v22 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v22)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v19)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v15)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P(t->at<u32>(200)), P(t));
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

// 80150550 effect124_move__FP7task_st
void effect124_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    u32* v4 = nullptr;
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
      set_seq3(P((gc<u8>(0x8035C588))), P(&t->at<u8>(260)));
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
          v6 = t->at<s16>(272) ^ 0x80000000;
          t->at<f32>(216) = (f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000);
          v7 = t->at<s16>(274) ^ 0x80000000;
          t->at<f32>(220) = (f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000);
          v8 = t->at<s16>(276) ^ 0x80000000;
          t->at<f32>(224) = (f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000);
          rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(mem<u32>(v3 + 12)));
          v9 = t->at<s16>(278) ^ 0x80000000;
          make_eparts( 579, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P(t->at<u32>(200)), P(t));
          v10 = t->at<s16>(278) ^ 0x80000000;
          make_eparts( 580, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), nullptr, nullptr, nullptr, P(t));
          v11 = t->at<s16>(278) ^ 0x80000000;
          make_eparts( 597, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v11)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, nullptr, P(t));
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

// 80150788 eparts654_move__FP7task_st
void eparts654_move(task_st* t) {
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
    f64 v13 = 0;
    f64 v14 = 0;

  if ( !t->at<u8>(24) )
  {
    t->at<f32>(60) = 0.6f;
    t->at<u16>(42) |= 2u;
  }
  v1 = t->at<s16>(40);
  if ( v1 == 1210 )
  {
    if ( !t->at<u8>(24) )
    {
      v6 = 0.0f;
      v7 = -120.0f;
      t->at<f32>(488) = 0.0f;
      v8 = 3.0f;
      t->at<f32>(484) = v7;
      t->at<f32>(480) = v6;
      t->at<f32>(476) = v6;
      t->at<f32>(472) = v8;
      t->at<f32>(468) = v6;
    }
    { sp3d_type03_move(P(t), P((gc<u8>(0x8035D6C8)))); return; }
  }
  if ( v1 >= 1210 )
  {
    if ( v1 == 1249 )
    {
      if ( !t->at<u8>(24) )
      {
        v12 = 0.0f;
        v13 = -100.0f;
        t->at<f32>(488) = 0.0f;
        v14 = 2.0f;
        t->at<f32>(484) = v13;
        t->at<f32>(480) = v12;
        t->at<f32>(476) = v12;
        t->at<f32>(472) = v14;
        t->at<f32>(468) = v12;
      }
      { sp3d_type03_move(P(t), P((gc<u8>(0x8035D6C8)))); return; }
    }
    if ( v1 >= 1249 )
    {
      if ( v1 >= 1251 )
        return;
    }
    else if ( v1 != 1212 )
    {
      if ( v1 >= 1212 )
        return;
      if ( !t->at<u8>(24) )
      {
        v9 = 0.0f;
        v10 = -100.0f;
        t->at<f32>(488) = 0.0f;
        v11 = 2.5f;
        t->at<f32>(484) = v10;
        t->at<f32>(480) = v9;
        t->at<f32>(476) = v9;
        t->at<f32>(472) = v11;
        t->at<f32>(468) = v9;
      }
      { sp3d_type03_move(P(t), P((gc<u8>(0x8035D6C8)))); return; }
    }
LABEL_25:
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
    { sp3d_type03_move(P(t), P((gc<u8>(0x8035D6C8)))); return; }
  }
  if ( v1 == 1205 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 0.9f;
      t->at<u32>(480) = 255;
      t->at<u32>(476) = -589497601;
      t->at<u32>(472) = -589497601;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { mdl_type04_move(P(t), P((gc<u8>(0x8035D6C8)))); return; }
  }
  if ( v1 < 1205 )
  {
    if ( v1 < 1204 )
      return;
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 0.7f;
      t->at<u32>(480) = -997121;
      t->at<u32>(476) = -6278401;
      t->at<u32>(472) = -6278401;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { mdl_type04_move(P(t), P((gc<u8>(0x8035D6C8)))); return; }
  }
  if ( v1 == 1208 )
    goto LABEL_25;
  if ( v1 >= 1208 )
  {
    if ( !t->at<u8>(24) )
    {
      v3 = 0.0f;
      v4 = -50.0f;
      t->at<f32>(488) = 0.0f;
      v5 = 1.0f;
      t->at<f32>(484) = v4;
      t->at<f32>(480) = v3;
      t->at<f32>(476) = v3;
      t->at<f32>(472) = v5;
      t->at<f32>(468) = v3;
    }
    { sp3d_type03_move(P(t), P((gc<u8>(0x8035D6C8)))); return; }
  }
  { mdl_type03_move(P(t), P((gc<u8>(0x8035D6C8)))); return; }
}

// 80150A00 effect125_move__FP7task_st
void effect125_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x8035C6E8))), P(&t->at<u8>(260)));
      unit_matrix(P(&t->at<u8>(88)));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( result == 2597 )
      {
        result = make_particle( 2597, t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 1.0f, P(&t->at<u8>(88)), nullptr, nullptr, P(t));
        t->at<u16>(270) = -1;
      }
      else if ( (result & 0x8000u) == 0 )
      {
        if ( !t->at<u16>(282) )
        {
          v5 = t->at<s16>(278) ^ 0x80000000;
          v3 = t->at<s16>(272) ^ 0x80000000;
          v4 = t->at<s16>(274) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v3)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(88)), nullptr, P(t->at<u32>(200)), P(t));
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

// 80150B98 eparts676_move__FP7task_st
void eparts676_move(task_st* t) {
    s32 v1 = 0;

  v1 = t->at<s16>(40);
  if ( v1 < 1235 && v1 >= 1226 )
    { mdl_type01_move(P(t), P((gc<u8>(0x8035DC58)))); return; }
  return;
}

// 80150BD8 effect126_move__FP7task_st
void effect126_move(task_st* t) {
    s32 result = 0;
    f32* v3 = nullptr;
    f64 v4 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;

  v3 = P(t->at<u32>(200));
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x8035D7A8))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      if ( t->at<s16>(270) >= 0 )
      {
        if ( !t->at<u16>(282) )
        {
          unit_vector3d(P(&t->at<u8>(216)));
          rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(t->at<u32>(184)));
          t->at<f32>(216) = t->at<f32>(216) - mem<f32>(v3);
          t->at<f32>(224) = t->at<f32>(224) - mem<f32>(v3 + (2));
          v4 = get_sqrt((f32)((f32)(t->at<f32>(216) * t->at<f32>(216)) + (f32)(t->at<f32>(224) * t->at<f32>(224))));
          t->at<f32>(256) = v4;
          v6 = 100.0f;
          t->at<f32>(256) = 1.2f * (f32)(t->at<f32>(256) / 6000.0f);
          v10 = t->at<s16>(278) ^ 0x80000000;
          v9 = t->at<s16>(276) ^ 0x80000000;
          v7 = t->at<s16>(272) ^ 0x80000000;
          v8 = t->at<s16>(274) ^ 0x80000000;
          make_eparts( t->at<u16>(270), (f32)((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)), (f32)((f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)) * t->at<f32>(256)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)) / (f32)v6) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P(t->at<u32>(200)), P(t));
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

// 80150D9C eparts672_move__FP7task_st
void eparts672_move(task_st* t) {
    f32* v1 = nullptr;
    s32 v2 = 0;

  v1 = P(t->at<u32>(200));
  if ( !t->at<u8>(24) )
  {
    t->at<f32>(44) = mem<f32>(v1);
    t->at<f32>(48) = mem<f32>(v1 + (1));
    t->at<f32>(52) = mem<f32>(v1 + (2));
    t->at<u16>(42) |= 1u;
  }
  v2 = t->at<s16>(40);
  if ( v2 == 1225 )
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
    { sp3d_type01_move(P(t), P((gc<u8>(0x8035E3A0)))); return; }
  }
  else if ( v2 < 1225 && v2 >= 1222 )
  {
    { mdl_type00_move(P(t), P((gc<u8>(0x8035E3A0)))); return; }
  }
  return;
}

// 80150E58 eparts670_move__FP7task_st
void eparts670_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    f64 v4 = 0;
    u32* v5 = nullptr;
    u32 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;

  v3 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( g_pauseCount )
    goto LABEL_10;
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((gc<u8>(0x8035E3A0))), t->at<u16>(40)));
      set_seq2(P(mem<u32>(gc<u8>(0x8035E3A0) + 1 * (20 * t->at<s16>(496) + 8))), P(&t->at<u8>(260)));
      set_seq2(P(mem<u32>(gc<u8>(0x8035E3A0) + 1 * (20 * t->at<s16>(496) + 12))), P(&t->at<u8>(284)));
      rot_trans_vect(P(&t->at<u8>(44)), P(&t->at<u8>(44)), P(mem<u32>(v3 + 12)));
      v4 = 30.0f;
      t->at<f32>(228) = (f32)(mem<f32>(v3) - t->at<f32>(44)) / 30.0f;
      t->at<f32>(232) = (f32)(mem<f32>(v3 + 4) - t->at<f32>(48)) / (f32)v4;
      t->at<f32>(236) = (f32)(mem<f32>(v3 + 8) - t->at<f32>(52)) / (f32)v4;
      ++t->at<u8>(24);
    }
    goto LABEL_10;
  }
  do_seq2(P(&t->at<u8>(260)));
  do_seq2(P(&t->at<u8>(284)));
  if ( !t->at<u16>(266) )
  {
    t->at<f32>(44) = t->at<f32>(44) + t->at<f32>(228);
    t->at<f32>(48) = t->at<f32>(48) + t->at<f32>(232);
    t->at<f32>(52) = t->at<f32>(52) + t->at<f32>(236);
LABEL_10:
    if ( t->at<u8>(24) )
    {
      unit_matrix(P(&t->at<u8>(88)));
      v7 = t->at<s16>(272) ^ 0x80000000;
      scale_matrix( (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000)) * t->at<f32>(60)) / 100.0f), (f32)((f32)((f32)((f64)(s32)(t->at<s16>(274))) * t->at<f32>(60)) / 100.0f), (f32)((f32)((f32)((f64)(s32)(t->at<s16>(276))) * t->at<f32>(60)) / 100.0f), P(&t->at<u8>(88)));
      v8 = t->at<s16>(296) ^ 0x80000000;
      rot_x_matrix( (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)) / 10.0f)) / 360.0), P(&t->at<u8>(88)));
      v9 = t->at<s16>(298) ^ 0x80000000;
      rot_y_matrix( (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)) / 10.0f)) / 360.0), P(&t->at<u8>(88)));
      v10 = t->at<s16>(300) ^ 0x80000000;
      rot_z_matrix( (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)) / 10.0f)) / 360.0), P(&t->at<u8>(88)));
      rot_y_matrix(-16384, P(&t->at<u8>(88)));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
      scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
      mul_matrix(P(t->at<u32>(184)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
      v6 = set_rgba(P(mem<u32>(gc<u8>(0x8035E3A0) + 1 * (20 * t->at<s16>(496) + 4))), t->at<u16>(278));
      { disp_mdl2_custom( P(&t->at<u8>(88)), mem<u16>(gc<u8>(0x8035E3A0) + 1 * (20 * t->at<s16>(496) + 2)), 0, v6, 3, t->at<f32>(64), t->at<f32>(68), 0); return; }
    }
    return;
  }
  v5 = P(t->at<u32>(196));
  if ( v5 )
    mem<u32>(v5) = 0;
  return kill_task(P(t));
}

// 801511EC eparts663_move__FP7task_st
void eparts663_move(task_st* t) {
    s32 v1 = 0;
    f64 v2 = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;

  if ( !t->at<u8>(24) )
    t->at<u32>(184) = P(mem<u32>(t->at<u32>(200) + 12));
  v1 = t->at<s16>(40);
  if ( v1 == 1216 )
  {
    if ( !t->at<u8>(24) )
    {
      v2 = 0.0f;
      v3 = -1.0f;
      t->at<f32>(488) = 0.0f;
      v4 = -0.5f;
      t->at<f32>(484) = v2;
      t->at<f32>(480) = v3;
      t->at<f32>(476) = v2;
      t->at<f32>(472) = v2;
      t->at<f32>(468) = v4;
      t->at<u32>(80) = 24;
    }
    { mdl_type05_move(P(t), P((gc<u8>(0x8035E3A0)))); return; }
  }
  if ( v1 >= 1216 )
  {
    if ( v1 == 1219 )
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
      { sp3d_type01_move(P(t), P((gc<u8>(0x8035E3A0)))); return; }
    }
    if ( v1 >= 1219 )
      return;
    if ( !t->at<u8>(24) )
    {
      v5 = 0.0f;
      v6 = -1.0f;
      t->at<f32>(488) = 0.0f;
      v7 = -8.0f;
      t->at<f32>(484) = v5;
      t->at<f32>(480) = v6;
      t->at<f32>(476) = v5;
      t->at<f32>(472) = v5;
      t->at<f32>(468) = v7;
      t->at<u32>(80) = 24;
    }
    { mdl_type05_move(P(t), P((gc<u8>(0x8035E3A0)))); return; }
  }
  if ( v1 == 1213 )
  {
    if ( !t->at<u8>(24) )
      t->at<f32>(76) = 0.1f;
  }
  else if ( v1 < 1213 )
  {
    return;
  }
  { mdl_type00_move(P(t), P((gc<u8>(0x8035E3A0)))); return; }
}

// 80151358 effect127_move__FP7task_st
void effect127_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x8035DD10))), P(&t->at<u8>(260)));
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
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v3)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), nullptr, nullptr, P(t->at<u32>(200)), P(t));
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

// 80151498 effect128_move__FP7task_st
void effect128_move(task_st* t) {
    alignas(8) u8 frame_[144] = {};  // original stack layout
    u32 (&v16)[9] = *reinterpret_cast<u32 (*)[9]>(frame_ + 28);
    u32 (&v17)[7] = *reinterpret_cast<u32 (*)[7]>(frame_ + 64);
    s32 v2 = 0;
    s32* v3 = nullptr;
    s32 v4 = 0;
    s32 result = 0;
    s32 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;

  v2 = mem<s32>(gc<u8>(0x80270168));
  v3 = P(&(&G<s32>(0x80563E68))[8 * t->at<s16>(40) - 1024]);
  v4 = t->at<u32>(200);
  result = mem<s32>(gc<u8>(0x802701B0));
  v16[0] = mem<s32>(gc<u8>(0x8027017C));
  v16[1] = mem<s32>(gc<u8>(0x80270180));
  v16[2] = mem<s32>(gc<u8>(0x80270184));
  v16[3] = mem<s32>(gc<u8>(0x80270188));
  v16[4] = mem<s32>(gc<u8>(0x8027018C));
  v16[5] = mem<s32>(gc<u8>(0x80270190));
  v16[6] = mem<s32>(gc<u8>(0x80270194));
  v16[7] = mem<s32>(gc<u8>(0x80270198));
  v16[8] = mem<s32>(gc<u8>(0x8027019C));
  v17[0] = mem<s32>(gc<u8>(0x802701A0));
  v17[1] = mem<s32>(gc<u8>(0x802701A4));
  v17[2] = mem<s32>(gc<u8>(0x802701A8));
  v17[3] = mem<s32>(gc<u8>(0x802701AC));
  v17[4] = mem<s32>(gc<u8>(0x802701B0));
  v17[5] = mem<s32>(gc<u8>(0x802701B4));
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      v6 = (s8)t->at<u8>(28);
      if ( v6 == 4 )
      {
        mul_matrix( P(mem<u32>(v4 + 12)), P((u8*)(mem<u32>(v4 + 48) + 48 * mem<s32>(gc<u8>(0x80270174)) + 3864)), P(&t->at<u8>(88)));
        rot_trans_vect(P((u8*)v17), P(&t->at<u8>(44)), P(&t->at<u8>(88)));
        mul_matrix( P(mem<u32>(v4 + 12)), P((u8*)(mem<u32>(v4 + 48) + 48 * v2 + 3864)), P(&t->at<u8>(88)));
        rot_trans_vect(P((u8*)v16), P(&t->at<u8>(216)), P(&t->at<u8>(88)));
        v7 = mem<f32>(v4);
        G<f32>(0x80563E74) = mem<f32>(v4);
        v8 = mem<f32>(v4 + 4);
        G<f32>(0x80563E78) = mem<f32>(v4 + 4);
        v9 = mem<f32>(v4 + 8);
        G<f32>(0x80563E7C) = mem<f32>(v4 + 8);
        G<f32>(0x80563E94) = v7;
        G<f32>(0x80563E98) = v8;
        G<f32>(0x80563E9C) = v9;
      }
      else
      {
        mul_matrix( P(mem<u32>(v4 + 12)), P((u8*)(mem<u32>(v4 + 48) + 48 * mem<u32>(gc<u8>(0x80270168) + 4 * (v6)) + 3864)), P(&t->at<u8>(88)));
        rot_trans_vect(P((u8*)&v16[3 * (s8)t->at<u8>(28)]), P(&t->at<u8>(44)), P(&t->at<u8>(88)));
        t->at<f32>(216) = mem<f32>(v4 + 12 * (s8)t->at<u8>(28) + 116) - t->at<f32>(44);
        t->at<f32>(220) = mem<f32>(v4 + 12 * (s8)t->at<u8>(28) + 120) - t->at<f32>(48);
        t->at<f32>(224) = mem<f32>(v4 + 12 * (s8)t->at<u8>(28) + 124) - t->at<f32>(52);
        mem<f32>(reinterpret_cast<u8*>(v3) + 12) = mem<f32>(v4 + 12 * (s8)t->at<u8>(28) + 116) + t->at<f32>(216);
        mem<f32>(reinterpret_cast<u8*>(v3) + 16) = mem<f32>(v4 + 12 * (s8)t->at<u8>(28) + 120) + t->at<f32>(220);
        mem<f32>(reinterpret_cast<u8*>(v3) + 20) = mem<f32>(v4 + 12 * (s8)t->at<u8>(28) + 124) + t->at<f32>(224);
      }
    }
    else if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x8035E4A8))), P(&t->at<u8>(260)));
      t->at<u8>(28) = P(mem<u32>(t->at<u32>(196)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      if ( t->at<s16>(270) >= 0 )
      {
        v10 = (s8)t->at<u8>(28);
        if ( v10 == 4 )
        {
          v11 = 39552 * t->at<s16>(282);
          v12 = mem<u32>(v4 + 164);
          G<s32>(0x80563E6C) = P((s32)(&t->at<u8>(48)));
          G<s32>(0x80563E84) = P(v12 + v11);
          (&G<s32>(0x80563E68))[0] = P((s32)(&t->at<u8>(44)));
          G<s32>(0x80563E70) = P((s32)(&t->at<u8>(52)));
          G<s32>(0x80563E80) = P((s32)(gc<u8>(0x8035E4F8)));
          make_laser(t->at<u16>(40), P((u8*)&G<s32>(0x80563E68)), P(t));
          v13 = 39552 * t->at<s16>(282);
          v14 = mem<u32>(v4 + 164);
          G<s32>(0x80563E88) = P((s32)(&t->at<u8>(216)));
          G<s32>(0x80563E8C) = P((s32)(&t->at<u8>(220)));
          G<s32>(0x80563EA4) = P(v13 + 0x10000 + v14 + 13568);
          G<s32>(0x80563E90) = P((s32)(&t->at<u8>(224)));
          G<s32>(0x80563EA0) = P((s32)(gc<u8>(0x8035E4F8)));
          result = make_laser(t->at<u16>(40), P((u8*)&G<s32>(0x80563E88)), P(t));
        }
        else
        {
          mem<s32>(v3 + (7)) = P(79104 * v10 + 39552 * t->at<s16>(282) + mem<u32>(v4 + 164));
          mem<s32>(v3) = P((s32)(&t->at<u8>(44)));
          mem<s32>(v3 + (1)) = P((s32)(&t->at<u8>(48)));
          mem<s32>(v3 + (2)) = P((s32)(&t->at<u8>(52)));
          mem<s32>(v3 + (6)) = P((s32)(gc<u8>(0x8035E4F8)));
          result = make_laser(t->at<u16>(40), P((u8*)v3), P(t));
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

// 801518F4 eparts701_move__FP7task_st
void eparts701_move(task_st* t) {
    s32 v1 = 0;
    f64 v2 = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  v1 = t->at<s16>(40);
  if ( v1 == 1254 )
  {
    if ( !t->at<u8>(24) )
    {
      v4 = 0.0f;
      v5 = -15.0f;
      t->at<f32>(488) = 0.0f;
      t->at<f32>(484) = v5;
      t->at<f32>(480) = v4;
      t->at<f32>(476) = v4;
      t->at<f32>(472) = v4;
      t->at<f32>(468) = v4;
      t->at<u32>(80) = 20;
    }
    { mdl_type05_move(P(t), P((gc<u8>(0x8035E8D8)))); return; }
  }
  if ( v1 < 1254 )
  {
    if ( v1 < 1253 )
    {
      if ( v1 >= 1251 )
        { mdl_type01_move(P(t), P((gc<u8>(0x8035E8D8)))); return; }
      return;
    }
    goto LABEL_13;
  }
  if ( v1 != 1256 )
  {
    if ( v1 >= 1256 )
      return;
LABEL_13:
    if ( !t->at<u8>(24) )
    {
      v2 = 0.0f;
      v3 = -12.0f;
      t->at<f32>(488) = 0.0f;
      t->at<f32>(484) = v3;
      t->at<f32>(480) = v2;
      t->at<f32>(476) = v2;
      t->at<f32>(472) = v2;
      t->at<f32>(468) = v2;
    }
    { mdl_type05_move(P(t), P((gc<u8>(0x8035E8D8)))); return; }
  }
  if ( !t->at<u8>(24) )
  {
    t->at<f32>(488) = 0.8f;
    t->at<u32>(480) = -16711681;
    t->at<u32>(476) = -16776961;
    t->at<u32>(472) = -16776961;
    t->at<u32>(468) = 255;
    t->at<u32>(484) = 20;
  }
  { mdl_type04_move(P(t), P((gc<u8>(0x8035E8D8)))); return; }
}

// 80151A20 effect134_move__FP7task_st
void effect134_move(task_st* t) {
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
      set_seq3(P((gc<u8>(0x8035E528))), P(&t->at<u8>(260)));
      if ( (t->at<u16>(42) & 0x40) == 0 )
      {
        unit_vector3d(P(&t->at<u8>(216)));
        rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(&t->at<u8>(136)));
        unit_matrix(P(&t->at<u8>(88)));
        trans_matrix(t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), P(&t->at<u8>(88)));
        if ( v3 )
          t->at<f32>(56) = t->at<f32>(56) * mem<f32>(gc<u8>(0x8037C4D4) + 4 * (7 * (s16)get_efc_setpos_no(mem<u16>(v3 + 184)) + 6));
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

// 80151BE0 eparts707_move__FP7task_st
void eparts707_move(task_st* t) {
    s32 v1 = 0;

  v1 = t->at<s16>(40);
  if ( v1 < 1259 && v1 >= 1257 )
    { mdl_type00_move(P(t), P((gc<u8>(0x8035EA20)))); return; }
  return;
}

// 80151C20 effect135_move__FP7task_st
void effect135_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;

  v3 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x8035E950))), P(&t->at<u8>(260)));
      if ( (t->at<u16>(42) & 0x40) == 0 && v3 )
      {
        t->at<u16>(496) = P(get_efc_setpos_no(mem<u16>(v3 + 184)));
        v5 = 100.0f;
        v6 = shiword(mem<f32>(gc<u8>(0x8037C4D4) + 4 * (7 * t->at<s16>(496) + 4))) ^ 0x80000000;
        t->at<f32>(216) = (f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000);
        v8 = (s16)loword(mem<f32>(gc<u8>(0x8037C4D4) + 4 * (7 * t->at<s16>(496) + 4))) ^ 0x80000000;
        t->at<f32>(220) = (f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000);
        v9 = shiword(mem<f32>(gc<u8>(0x8037C4D4) + 4 * (7 * t->at<s16>(496) + 5))) ^ 0x80000000;
        t->at<f32>(224) = (f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000);
        v11 = (s16)loword(mem<f32>(gc<u8>(0x8037C4D4) + 4 * (7 * t->at<s16>(496) + 5))) ^ 0x80000000;
        t->at<f32>(56) = (f32)((f64)(s32)(((u32)(s64)(v11)) ^ 0x80000000)) / (f32)v5;
      }
      unit_matrix(P(&t->at<u8>(88)));
      trans_matrix(t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), P(&t->at<u8>(88)));
      mul_matrix(P(&t->at<u8>(136)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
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
          v7 = t->at<s16>(278) ^ 0x80000000;
          v12 = t->at<s16>(272) ^ 0x80000000;
          v10 = t->at<s16>(274) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v12)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(88)), nullptr, P(t->at<u32>(200)), P(t));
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

// 80151E70 nullsub_5
void nullsub_5() {
  ;
}

// 80151E74 eparts709_move__FP7task_st
void eparts709_move(task_st* t) {
    f64 v1 = 0;
    f64 v2 = 0;
    u32 a1 = reinterpret_cast<u32>(t);

  switch ( mem<u16>(a1 + 40) )
  {
    case 0x4EB:
    case 0x4EC:
    case 0x4ED:
      mem<u16>(a1 + 42) |= 1u;
      goto LABEL_3;
    case 0x4EE:
      mem<u16>(a1 + 42) |= 1u;
      goto LABEL_14;
    case 0x4EF:
LABEL_3:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 60) = 1.5f;
      goto LABEL_11;
    case 0x4F0:
    case 0x4F1:
    case 0x4F2:
    case 0x4F3:
    case 0x4F4:
    case 0x4F5:
      if ( !mem<u8>(a1 + 24) )
      {
        v2 = 0.0f;
        mem<f32>(a1 + 60) = 1.5f;
        mem<f32>(a1 + 488) = v2;
        mem<f32>(a1 + 484) = v2;
        mem<f32>(a1 + 480) = v2;
        mem<f32>(a1 + 476) = v2;
        mem<f32>(a1 + 472) = v2;
        mem<f32>(a1 + 468) = v2;
      }
      { sp3d_type03_move(P(a1), P((gc<u8>(0x8035F888)))); return; }
    case 0x4F6:
LABEL_14:
      if ( !mem<u8>(a1 + 24) )
      {
        v1 = 1.0f;
        mem<f32>(a1 + 60) = 1.5f;
        mem<f32>(a1 + 488) = v1;
        mem<u32>(a1 + 480) = -1;
        mem<u32>(a1 + 476) = 255;
        mem<u32>(a1 + 472) = 255;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      goto LABEL_16;
    case 0x4F7:
    case 0x4F8:
    case 0x4F9:
      { mdl_type01_move(P(a1), P((gc<u8>(0x8035F888)))); return; }
    case 0x4FA:
    case 0x4FB:
      goto LABEL_11;
    case 0x4FC:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = 0.05f;
      goto LABEL_11;
    case 0x4FD:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = 0.02f;
LABEL_11:
      a1 = P((u32)mdl_type00_move(P(a1), P((gc<u8>(0x8035F888)))));
      break;
    case 0x4FE:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 1.0f;
        mem<u32>(a1 + 480) = -1;
        mem<u32>(a1 + 476) = 255;
        mem<u32>(a1 + 472) = 255;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
LABEL_16:
      a1 = P((u32)sp3d_type01_move(P(a1), P((gc<u8>(0x8035F888)))));
      break;
    default:
      return;
  }
  return;
}

// 80152028 effect136_move__FP7task_st
void effect136_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x8035EA48))), P(&t->at<u8>(260)));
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

// 80152168 eparts757_move__FP7task_st
void eparts757_move(task_st* t) {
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
  if ( v4 == 1309 )
    { mdl_type02_move(P(t), P((gc<u8>(0x8035FCE8)))); return; }
  if ( v4 < 1309 && v4 >= 1307 )
    { mdl_type00_move(P(t), P((gc<u8>(0x8035FCE8)))); return; }
  return;
}

// 80152244 effect137_move__FP7task_st
void effect137_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x8035FA68))), P(&t->at<u8>(260)));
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

// 80152384 eparts765_move__FP7task_st
void eparts765_move(task_st* t) {
    f32* v2 = nullptr;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    s32 v7 = 0;
    f64 v9 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = P(mem<u32>(a1 + 200));
  if ( !g_pauseCount )
  {
    if ( mem<u8>(a1 + 24) == 1 )
    {
      v7 = mem<u32>(a1 + 32);
      mem<u32>(a1 + 32) = P(v7 - 1);
      if ( !v7 )
        return kill_task(P(a1));
      mem<f32>(a1 + 52) = mem<f32>(a1 + 52) + mem<f32>(a1 + 392);
      mem<f32>(a1 + 392) = mem<f32>(a1 + 392) + mem<f32>(a1 + 388);
    }
    else if ( !mem<u8>(a1 + 24) )
    {
      mem<u16>(a1 + 206) = P((s32)mem<f32>(a1 + 44));
      mem<f32>(a1 + 44) = mem<f32>(v2);
      mem<f32>(a1 + 48) = mem<f32>(v2 + (1));
      mem<f32>(a1 + 52) = mem<f32>(v2 + (2));
      v3 = 10000.0f;
      if ( mem<u16>(a1 + 206) )
      {
        mem<u16>(a1 + 242) = 90;
        v4 = -1.0f;
        v5 = -20.0f;
        v6 = (f32)(mem<f32>(a1 + 52) + (f32)v3);
      }
      else
      {
        mem<u16>(a1 + 242) = -90;
        v4 = 1.0f;
        v5 = 20.0f;
        v6 = (f32)(mem<f32>(a1 + 52) - (f32)v3);
      }
      mem<f32>(a1 + 52) = v6;
      mem<f32>(a1 + 392) = v4;
      mem<f32>(a1 + 388) = v5;
      mem<u32>(a1 + 32) = 80;
      a1 = P((u32)mem<u8>(a1 + 24));
      t->at<u8>(24) = P((u8)a1 + 1);
    }
  }
  if ( t->at<u8>(24) )
  {
    unit_matrix(P(&t->at<u8>(88)));
    v9 = (t->at<s16>(242) << 16) ^ 0x80000000;
    rot_y_matrix((s32)(((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)) / 360.0), P(&t->at<u8>(88)));
    trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
    { disp_mdl2_custom(P(&t->at<u8>(88)), 460, 0, 0xFFFFFFFF, 3, 0.0f, 0.0f, 0); return; }
  }
  return;
}

// 80152550 eparts740_move__FP7task_st
void eparts740_move(task_st* t) {
    f64 v1 = 0;
    f64 v2 = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    u32 a1 = reinterpret_cast<u32>(t);

  switch ( mem<u16>(a1 + 40) )
  {
    case 0x50A:
      { mdl_type01_move(P(a1), P((gc<u8>(0x80360258)))); return; }
    case 0x50B:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = 0.08f;
      { mdl_type01_move(P(a1), P((gc<u8>(0x80360258)))); return; }
    case 0x50C:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = 0.07f;
      { mdl_type01_move(P(a1), P((gc<u8>(0x80360258)))); return; }
    case 0x50D:
    case 0x50E:
    case 0x50F:
    case 0x510:
      { mdl_type00_move(P(a1), P((gc<u8>(0x80360258)))); return; }
    case 0x511:
      if ( !mem<u8>(a1 + 24) )
      {
        v1 = 0.0f;
        mem<f32>(a1 + 488) = 1.0f;
        v2 = 20.0f;
        mem<f32>(a1 + 484) = v1;
        mem<f32>(a1 + 480) = v1;
        mem<f32>(a1 + 476) = v2;
        mem<f32>(a1 + 472) = v1;
        mem<f32>(a1 + 468) = v1;
        mem<u32>(a1 + 80) = 90;
      }
      { mdl_type05_move(P(a1), P((gc<u8>(0x80360258)))); return; }
    case 0x512:
      if ( !mem<u8>(a1 + 24) )
      {
        v3 = 0.0f;
        mem<f32>(a1 + 488) = 1.0f;
        v4 = -20.0f;
        mem<f32>(a1 + 484) = v3;
        mem<f32>(a1 + 480) = v3;
        mem<f32>(a1 + 476) = v4;
        mem<f32>(a1 + 472) = v3;
        mem<f32>(a1 + 468) = v3;
        mem<u32>(a1 + 80) = 90;
      }
      { mdl_type05_move(P(a1), P((gc<u8>(0x80360258)))); return; }
    case 0x513:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 1.0f;
        mem<u32>(a1 + 480) = -1;
        mem<u32>(a1 + 476) = 255;
        mem<u32>(a1 + 472) = 255;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      goto LABEL_20;
    case 0x514:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 1.0f;
        mem<u32>(a1 + 480) = -6946561;
        mem<u32>(a1 + 476) = 255;
        mem<u32>(a1 + 472) = 255;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
LABEL_20:
      a1 = P((u32)sp3d_type01_move(P(a1), P((gc<u8>(0x80360258)))));
      break;
    default:
      return;
  }
  return;
}

// 80152714 effect138_move__FP7task_st
void effect138_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x8035FD28))), P(&t->at<u8>(260)));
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

// 80152854 eparts738_move__FP7task_st
void eparts738_move(task_st* t) {
    alignas(8) u8 frame_[64] = {};  // original stack layout
    f32 (&v12)[4] = *reinterpret_cast<f32 (*)[4]>(frame_ + 8);
    f64& v13 = *reinterpret_cast<f64*>(frame_ + 24);
    f64& v14 = *reinterpret_cast<f64*>(frame_ + 32);
    f64& v15 = *reinterpret_cast<f64*>(frame_ + 40);
    f64& v16 = *reinterpret_cast<f64*>(frame_ + 48);
    s32 v2 = 0;
    s16 efc_setpos_no__Fs = 0;
    s16 v4 = 0;
    s16 v5 = 0;
    s16 v6 = 0;
    s32 result = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;

  v2 = t->at<u32>(200);
  if ( !t->at<u8>(24) )
  {
    if ( t->at<u16>(40) != 908 )
      t->at<u32>(192) = P(set_efc_loop(0, 0x80000000));
    t->at<f32>(60) = 0.7f;
    t->at<u16>(42) |= 1u;
    t->at<u16>(42) |= 2u;
    t->at<u16>(42) |= 0x10u;
    efc_setpos_no__Fs = get_efc_setpos_no(mem<u16>(v2 + 184));
    v13 = shiword(mem<f32>(gc<u8>(0x8037C4D4) + 4 * (7 * efc_setpos_no__Fs + 2))) ^ 0x80000000;
    t->at<f32>(216) = (f64)(s32)(((u32)(s64)(v13)) ^ 0x80000000);
    v4 = get_efc_setpos_no(mem<u16>(v2 + 184));
    v14 = (s16)loword(mem<f32>(gc<u8>(0x8037C4D4) + 4 * (7 * v4 + 2))) ^ 0x80000000;
    t->at<f32>(220) = (f64)(s32)(((u32)(s64)(v14)) ^ 0x80000000);
    v5 = get_efc_setpos_no(mem<u16>(v2 + 184));
    v15 = shiword(mem<f32>(gc<u8>(0x8037C4D4) + 4 * (7 * v5 + 3))) ^ 0x80000000;
    t->at<f32>(224) = (f64)(s32)(((u32)(s64)(v15)) ^ 0x80000000);
    v6 = get_efc_setpos_no(mem<u16>(v2 + 184));
    v16 = (s16)loword(mem<f32>(gc<u8>(0x8037C4D4) + 4 * (7 * v6 + 3))) ^ 0x80000000;
    t->at<f32>(256) = (f64)(s32)(((u32)(s64)(v16)) ^ 0x80000000);
  }
  result = t->at<u32>(196);
  v8 = mem<u32>(result);
  if ( mem<u32>(result) != 1 )
  {
    if ( mem<s32>(result) >= 1 )
    {
      if ( v8 < 3 )
        return kill_task(P(t));
    }
    else if ( v8 >= 0 )
    {
      return;
    }
  }
  v9 = t->at<s16>(40);
  if ( v9 == 1288 )
  {
    t->at<u16>(242) = P(3 * mem<s32>(gc<u8>(0x804A2064) + 4 * (0)) % 0x168u);
  }
  else if ( v9 >= 1288 )
  {
    if ( v9 < 1290 )
    {
      t->at<u16>(242) = P(3 * mem<s32>(gc<u8>(0x804A2064) + 4 * (0)) % 0x168u);
      t->at<u16>(242) = P((s16)(t->at<u16>(242) + 180) % 360);
    }
  }
  else if ( v9 == 908 )
  {
    t->at<u16>(242) = 0;
    t->at<u16>(212) = P(g_language);
  }
  t->at<u16>(318) = P(mem<s32>(gc<u8>(0x804A2064) + 4 * (0)) % 0x3Cu >= 0x1E);
  rot_trans_vect(P(&t->at<u8>(216)), P((u8*)v12), P(t->at<u32>(184)));
  unit_matrix(P(&t->at<u8>(136)));
  trans_matrix(0.0f, 0.0f, -t->at<f32>(256), P(&t->at<u8>(136)));
  v10 = t->at<s16>(242);
  v16 = (v10 << 16) ^ 0x80000000;
  v15 = (s32)(((f64)(s32)(((u32)(s64)(v16)) ^ 0x80000000)) / 360.0);
  rot_y_matrix((s16)(u16)(s64)(v15), P(&t->at<u8>(136)));
  trans_matrix(v12[0], v12[1], v12[2], P(&t->at<u8>(136)));
  v11 = t->at<s16>(40);
  if ( v11 >= 1288 )
  {
    if ( v11 >= 1290 )
      return;
    { mdl_type03_move(P(t), P((gc<u8>(0x80360540)))); return; }
  }
  if ( v11 == 908 )
    { mdl_type03_move(P(t), P((gc<u8>(0x80360540)))); return; }
  return;
}

// 80152BF4 effect139_move__FP7task_st
void effect139_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    f64 v4 = 0;

  result = (s32)(gc<u8>(0x80360360));
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      v3 = t->at<s16>(40);
      switch ( v3 )
      {
        case 139:
          set_seq3(P((gc<u8>(0x80360360))), P(&t->at<u8>(260)));
          break;
        case 140:
          set_seq3(P((gc<u8>(0x803603A0))), P(&t->at<u8>(260)));
          break;
        case 513:
          set_seq3(P((gc<u8>(0x803603E0))), P(&t->at<u8>(260)));
          break;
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
          v4 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(274))), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(t->at<s16>(278))) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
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

// 80152D74 eparts756_move__FP7task_st
void eparts756_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;

  if ( !t->at<u8>(25) )
  {
    t->at<u32>(192) = P(set_efc_loop(0, 0x80000000));
    ++t->at<u8>(25);
  }
  result = t->at<u32>(196);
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
  if ( t->at<u16>(40) == 1306 )
    { mdl_type00_move(P(t), P((gc<u8>(0x803605B0)))); return; }
  return;
}

// 80152E20 effect141_move__FP7task_st
void effect141_move(task_st* t) {
    alignas(8) u8 frame_[48] = {};  // original stack layout
    f32 (&v6)[7] = *reinterpret_cast<f32 (*)[7]>(frame_ + 8);
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = mem<u32>(a1 + 200);
  if ( !g_pauseCount )
  {
    v3 = (s8)mem<u8>(a1 + 24);
    if ( v3 == 10 )
    {
      return kill_task(P(a1));
    }
    else
    {
      if ( v3 < 10 && !mem<u8>(a1 + 24) )
      {
        v4 = mem<s16>(a1 + 40);
        if ( v4 == 404 )
        {
          mem<u16>(a1 + 206) = 1;
        }
        else if ( v4 == 141 )
        {
          mem<u16>(a1 + 206) = 0;
        }
        make_eparts( 1306, 0.0f, 0.0f, 0.0f, 1.0f, P(a1 + 228), P(mem<u32>(a1 + 196)), P(mem<u32>(a1 + 200)), P(a1));
        ++t->at<u8>(24);
      }
      t->at<u32>(216) = P(mem<s16>(gc<u8>(0x803605C4) + 2 * (10 * t->at<s16>(206))));
      t->at<u32>(220) = P(mem<s16>(gc<u8>(0x803605C4) + 2 * (10 * t->at<s16>(206) + 1)));
      t->at<u32>(224) = P(mem<s16>(gc<u8>(0x803605C4) + 2 * (10 * t->at<s16>(206) + 2)));
      mul_matrix( P(t->at<u32>(184)), P((u8*)(mem<u32>(v2 + 48) + 48 * t->at<u32>(216) + 792)), P(&t->at<u8>(136)));
      mul_matrix( P(&t->at<u8>(136)), P((u8*)(mem<u32>(v2 + 4 * t->at<u32>(220) + 52) + 48 * t->at<u32>(224) + 792)), P(&t->at<u8>(228)));
      mul_matrix( P(t->at<u32>(184)), P((u8*)(mem<u32>(v2 + 48) + 48 * t->at<u32>(216) + 3864)), P(&t->at<u8>(88)));
      rot_trans_vect( P((u8*)(gc<u8>(0x803605C4) + 2 * (10 * t->at<s16>(206) + 4))), P((u8*)v6), P(&t->at<u8>(88)));
      trans_matrix2(v6[0], v6[1], v6[2], P(&t->at<u8>(228)));
      a1 = P(t->at<u32>(196));
      if ( mem<u32>(a1) == 2 )
        t->at<u8>(24) = 10;
    }
  }
  return;
}

// 80152FF8 eparts841_move__FP7task_st
void eparts841_move(task_st* t) {
  t->at<u16>(42) |= 2u;
  if ( t->at<u16>(40) == 1391 )
    { mdl_type00_move(P(t), P((gc<u8>(0x80360670)))); return; }
  return;
}

// 8015303C effect143_move__FP7task_st
void effect143_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s16 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;

  v3 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      v6 = t->at<u32>(32);
      t->at<u32>(32) = P(v6 - 1);
      if ( !v6 )
        G<s16>(0x80563F0C) = 1;
    }
    else if ( !t->at<u8>(24) )
    {
      if ( t->at<u16>(40) == 143 )
      {
        set_seq3(P((gc<u8>(0x803605F0))), P(&t->at<u8>(260)));
        t->at<u32>(32) = 151;
      }
      G<s32>(0x80563F14) = P(mem<u32>(v3 + 172));
      { u64 id_ = name2id("kage_02E"); v4 = (u32)(id_ >> 32); v5 = (u32)id_; }
      G<s32>(0x80563EEC) = P(v5);
      G<s32>(0x80563EE8) = P(v4);
      G<s32>(0x80563F08) = -1;
      G<s16>(0x80563F0C) = 0;
      G<s16>(0x80563F0E) = 16;
      G<s16>(0x80563F10) = 0;
      make_zanzou02(P((u8*)&G<s32>(0x80563EE8)), P(t));
      ++t->at<u8>(24);
    }
    do
    {
      if ( t->at<u16>(266) )
        return kill_task(P(t));
      do_seq3(P(&t->at<u8>(260)));
      v7 = t->at<u16>(270);
      if ( v7 >= 0 )
      {
        if ( !t->at<u16>(282) )
        {
          v10 = t->at<s16>(278) ^ 0x80000000;
          v9 = t->at<s16>(274) ^ 0x80000000;
          v8 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( v7, (f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(270) = -1;
      }
    }
    while ( t->at<u16>(264) );
    G<f32>(0x80563EFC) = mem<f32>(v3 + 116);
    G<f32>(0x80563F00) = mem<f32>(v3 + 120);
    G<f32>(0x80563F04) = mem<f32>(v3 + 124);
    G<f32>(0x80563EF0) = mem<f32>(v3 + 128);
    G<f32>(0x80563EF4) = mem<f32>(v3 + 132);
    G<f32>(0x80563EF8) = mem<f32>(v3 + 136);
    return;
  }
  return;
}

// 80153264 eparts761_move__FP7task_st
void eparts761_move(task_st* t) {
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
  if ( v4 < 1313 && v4 >= 1311 )
    { mdl_type00_move(P(t), P((gc<u8>(0x80360848)))); return; }
  return;
}

// 80153328 effect144_move__FP7task_st
void effect144_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x80360688))), P(&t->at<u8>(260)));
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

// 80153468 effect145_move__FP7task_st
void effect145_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s16 v8 = 0;
    f64 v9 = 0;

  v3 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      v7 = t->at<u32>(32);
      t->at<u32>(32) = P(v7 - 1);
      if ( !v7 )
        G<s16>(0x80563F3C) = 1;
    }
    else if ( !t->at<u8>(24) )
    {
      v4 = t->at<s16>(40);
      if ( v4 == 146 )
      {
        set_seq3(P((gc<u8>(0x803608A0))), P(&t->at<u8>(260)));
        t->at<u32>(32) = 291;
      }
      else if ( v4 == 145 )
      {
        set_seq3(P((gc<u8>(0x80360870))), P(&t->at<u8>(260)));
        t->at<u32>(32) = 261;
      }
      G<s32>(0x80563F44) = P(mem<u32>(v3 + 172));
      { u64 id_ = name2id("TEIP_01E"); v5 = (u32)(id_ >> 32); v6 = (u32)id_; }
      G<s32>(0x80563F1C) = P(v6);
      G<s32>(0x80563F18) = P(v5);
      G<s32>(0x80563F38) = -1;
      G<s16>(0x80563F3C) = 0;
      G<s16>(0x80563F3E) = 16;
      G<s16>(0x80563F40) = 0;
      make_zanzou02(P((u8*)&G<s32>(0x80563F18)), P(t));
      ++t->at<u8>(24);
    }
    do
    {
      if ( t->at<u16>(266) )
        return kill_task(P(t));
      do_seq3(P(&t->at<u8>(260)));
      v8 = t->at<u16>(270);
      if ( v8 >= 0 )
      {
        if ( t->at<u16>(282) == 1 )
        {
          v9 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( v8, (f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(274))), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(t->at<s16>(278))) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(270) = -1;
      }
    }
    while ( t->at<u16>(264) );
    G<f32>(0x80563F2C) = mem<f32>(v3 + 116);
    G<f32>(0x80563F30) = mem<f32>(v3 + 120);
    G<f32>(0x80563F34) = mem<f32>(v3 + 124);
    G<f32>(0x80563F20) = mem<f32>(v3 + 128);
    G<f32>(0x80563F24) = mem<f32>(v3 + 132);
    G<f32>(0x80563F28) = mem<f32>(v3 + 136);
    return;
  }
  return;
}

// 801536B8 eparts763_move__FP7task_st
void eparts763_move(task_st* t) {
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
  if ( v4 < 1315 && v4 >= 1313 )
    { mdl_type00_move(P(t), P((gc<u8>(0x80360A90)))); return; }
  return;
}

// 8015377C effect147_move__FP7task_st
void effect147_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x803608D0))), P(&t->at<u8>(260)));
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

// 801538BC effect148_move__FP7task_st
void effect148_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s16 v7 = 0;
    f64 v8 = 0;

  v3 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      v6 = t->at<u32>(32);
      t->at<u32>(32) = P(v6 - 1);
      if ( !v6 )
        G<s16>(0x80563F6C) = 1;
    }
    else if ( !t->at<u8>(24) )
    {
      if ( t->at<u16>(40) == 148 )
      {
        set_seq3(P((gc<u8>(0x80360AB8))), P(&t->at<u8>(260)));
        t->at<u32>(32) = 104;
      }
      G<s32>(0x80563F74) = P(mem<u32>(v3 + 172));
      { u64 id_ = name2id("kage_02E"); v4 = (u32)(id_ >> 32); v5 = (u32)id_; }
      G<s32>(0x80563F4C) = P(v5);
      G<s32>(0x80563F48) = P(v4);
      G<s32>(0x80563F68) = -1;
      G<s16>(0x80563F6C) = 0;
      G<s16>(0x80563F6E) = 16;
      G<s16>(0x80563F70) = 0;
      make_zanzou02(P((u8*)&G<s32>(0x80563F48)), P(t));
      ++t->at<u8>(24);
    }
    do
    {
      if ( t->at<u16>(266) )
        return kill_task(P(t));
      do_seq3(P(&t->at<u8>(260)));
      v7 = t->at<u16>(270);
      if ( v7 >= 0 )
      {
        if ( t->at<u16>(282) == 1 )
        {
          v8 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( v7, (f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(274))), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(t->at<s16>(278))) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(270) = -1;
      }
    }
    while ( t->at<u16>(264) );
    G<f32>(0x80563F5C) = mem<f32>(v3 + 116);
    G<f32>(0x80563F60) = mem<f32>(v3 + 120);
    G<f32>(0x80563F64) = mem<f32>(v3 + 124);
    G<f32>(0x80563F50) = mem<f32>(v3 + 128);
    G<f32>(0x80563F54) = mem<f32>(v3 + 132);
    G<f32>(0x80563F58) = mem<f32>(v3 + 136);
    return;
  }
  return;
}

// 80153AE4 eparts768_move__FP7task_st
void eparts768_move(task_st* t) {
    f64 v1 = 0;
    f64 v2 = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    u32 a1 = reinterpret_cast<u32>(t);

  switch ( mem<u16>(a1 + 40) )
  {
    case 0x526:
    case 0x52B:
    case 0x52D:
      { mdl_type00_move(P(a1), P((gc<u8>(0x803615A8)))); return; }
    case 0x527:
    case 0x528:
    case 0x529:
    case 0x52A:
    case 0x52E:
    case 0x52F:
    case 0x530:
      { mdl_type01_move(P(a1), P((gc<u8>(0x803615A8)))); return; }
    case 0x52C:
      if ( !mem<u8>(a1 + 24) )
      {
        v1 = 0.0f;
        v2 = 1.0f;
        mem<f32>(a1 + 488) = 0.0f;
        v3 = -6.0f;
        mem<f32>(a1 + 484) = v1;
        mem<f32>(a1 + 480) = v2;
        mem<f32>(a1 + 476) = v1;
        mem<f32>(a1 + 472) = v1;
        mem<f32>(a1 + 468) = v3;
        mem<u32>(a1 + 80) = 33;
      }
      { mdl_type05_move(P(a1), P((gc<u8>(0x803615A8)))); return; }
    case 0x531:
    case 0x532:
      { mdl_type03_move(P(a1), P((gc<u8>(0x803615A8)))); return; }
    case 0x533:
      if ( !mem<u8>(a1 + 24) )
      {
        v4 = 0.0f;
        v5 = 1.0f;
        mem<f32>(a1 + 488) = 0.0f;
        v6 = -5.0f;
        mem<f32>(a1 + 484) = v4;
        mem<f32>(a1 + 480) = v5;
        mem<f32>(a1 + 476) = v4;
        mem<f32>(a1 + 472) = v4;
        mem<f32>(a1 + 468) = v6;
        mem<u32>(a1 + 80) = 35;
      }
      { mdl_type05_move(P(a1), P((gc<u8>(0x803615A8)))); return; }
    case 0x534:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 1.0f;
        mem<u32>(a1 + 480) = -1;
        mem<u32>(a1 + 476) = 255;
        mem<u32>(a1 + 472) = 255;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      goto LABEL_16;
    case 0x535:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 1.0f;
        mem<u32>(a1 + 480) = -6946561;
        mem<u32>(a1 + 476) = 255;
        mem<u32>(a1 + 472) = 255;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
LABEL_16:
      a1 = P((u32)sp3d_type01_move(P(a1), P((gc<u8>(0x803615A8)))));
      break;
    default:
      return;
  }
  return;
}

// 80153C70 effect149_move__FP7task_st
void effect149_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      if ( (t->at<u16>(42) & 0x40) != 0 )
      {
        set_seq3(P((gc<u8>(0x80360C18))), P(&t->at<u8>(260)));
        unit_matrix(P(&t->at<u8>(88)));
        v3 = (t->at<s16>(204) << 16) ^ 0x80000000;
        rot_y_matrix((s32)(((f64)(s32)(((u32)(s64)(v3)) ^ 0x80000000)) / 360.0), P(&t->at<u8>(88)));
        mul_matrix(P(&t->at<u8>(136)), P(&t->at<u8>(88)), P(&t->at<u8>(136)));
      }
      else
      {
        set_seq3(P((gc<u8>(0x80360AE8))), P(&t->at<u8>(260)));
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
          v4 = t->at<s16>(274) ^ 0x80000000;
          v5 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P(t->at<u32>(200)), P(t));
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

// 80153E28 effect150_move__FP7task_st
void effect150_move(task_st* t) {
    s32 result = 0;
    s32 v4 = 0;
    f64 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    f64 v9 = 0;
    s32 v10 = 0;
    u32 v11 = 0;
    u32 v12 = 0;
    u8* v13 = nullptr;
    s32 v14 = 0;
    f64 v15 = 0;
    f64 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    u32 v19 = 0;
    u8* v20 = nullptr;
    s32 v21 = 0;
    u32 v22 = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    s32 v25 = 0;
    s32 v26 = 0;
    f64 v27 = 0;
    s64 v30 = 0;
    s64 v31 = 0;
    s64 v32 = 0;
    f64 v33 = 0;

  result = mem<s32>(gc<u8>(0x802701EC));
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x80361728))), P(&t->at<u8>(260)));
      unit_vector3d(P(&t->at<u8>(216)));
      rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(&t->at<u8>(136)));
      t->at<f32>(44) = t->at<f32>(216);
      t->at<f32>(48) = t->at<f32>(220);
      t->at<f32>(52) = t->at<f32>(224);
      if ( g_gameMode2 == 82 && mem<s16>(G<s32>(0x805ABCE4)) >= 4800 )
      {
        v4 = 2 * (G<s32>(0x805ABE18) % 6);
        ++G<s32>(0x805ABE18);
        Se_On(0, mem<s16>((char*)gc<u8>(0x802701E8) + v4), 0);
      }
      ++t->at<u8>(24);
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
            t->at<u32>(332) = 1;
            v14 = t->at<s16>(278);
            v32 = v14 ^ 0x80000000;
            make_eparts( t->at<u16>(270), t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v32)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), nullptr, nullptr, P(&t->at<u8>(332)), P(t));
          }
          else if ( result == 817 )
          {
            v15 = t->at<f32>(56);
            v16 = (f32)((f32)(t->at<f32>(228) / 100.0f) * t->at<f32>(56));
            v17 = t->at<s16>(276);
            v18 = t->at<s16>(250);
            v19 = (t->at<s16>(274) + t->at<s16>(246)) ^ 0x80000000;
            v32 = (t->at<s16>(272) + t->at<s16>(248)) ^ 0x80000000;
            v31 = (u32)(v19);
            v20 = P(t->at<u32>(200));
            v30 = (u32)((v17 + v18) ^ 0x80000000);
            make_eparts( 817, (f32)((f32)v15 * (f32)((f64)(s32)(((u32)(s64)(v32)) ^ 0x80000000))), (f32)((f32)v15 * (f32)((f64)(s32)(((u32)(s64)(v31)) ^ 0x80000000))), (f32)((f32)v15 * (f32)((f64)(s32)(((u32)(s64)(v30)) ^ 0x80000000))), v16, P(&t->at<u8>(136)), nullptr, P(v20), P(t));
          }
          else if ( t->at<u16>(282) )
          {
            v24 = t->at<s16>(272);
            v25 = t->at<s16>(274);
            v30 = t->at<s16>(278) ^ 0x80000000;
            v26 = t->at<s16>(276);
            v33 = v24 ^ 0x80000000;
            v27 = t->at<f32>(56);
            v32 = v25 ^ 0x80000000;
            v31 = (u32)(v26 ^ 0x80000000);
            make_eparts( result, (f32)((f32)((f64)(s32)(((u32)(s64)(v33)) ^ 0x80000000)) * (f32)v27), (f32)((f32)((f64)(s32)(((u32)(s64)(v32)) ^ 0x80000000)) * (f32)v27), (f32)((f32)((f64)(s32)(((u32)(s64)(v31)) ^ 0x80000000)) * (f32)v27), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v30)) ^ 0x80000000)) / 100.0f) * (f32)v27), P(&t->at<u8>(136)), nullptr, P(&t->at<u8>(384)), P(t));
          }
          else
          {
            unit_matrix(P(&t->at<u8>(88)));
            v21 = t->at<s16>(276);
            v22 = t->at<s16>(274) ^ 0x80000000;
            v32 = t->at<s16>(272) ^ 0x80000000;
            v31 = (u32)(v22);
            v30 = (u32)(v21 ^ 0x80000000);
            trans_matrix( (f32)((f64)(s32)(((u32)(s64)(v32)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v31)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v30)) ^ 0x80000000)), P(&t->at<u8>(88)));
            scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
            mul_matrix(P(t->at<u32>(184)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
            unit_vector3d(P(&t->at<u8>(216)));
            rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(&t->at<u8>(88)));
            v23 = t->at<s16>(278);
            v33 = v23 ^ 0x80000000;
            make_eparts( t->at<u16>(270), t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v33)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), nullptr, nullptr, P(t->at<u32>(200)), P(t));
          }
        }
        else
        {
          if ( result == 811 )
          {
            t->at<u16>(248) = P(rnd(700));
            v6 = t->at<s16>(248);
            if ( v6 < 0 )
              t->at<u16>(248) = P(v6 - 500);
            else
              t->at<u16>(248) = P(v6 + 500);
            t->at<u16>(246) = 0;
            t->at<u16>(250) = P(rnd(500));
            v7 = t->at<s16>(250);
            if ( v7 < 0 )
              t->at<u16>(250) = P(v7 - 200);
            else
              t->at<u16>(250) = P(v7 + 200);
            t->at<f32>(228) = 100.0f;
          }
          v8 = t->at<s16>(276);
          v9 = (f32)((f32)(t->at<f32>(228) / 100.0f) * t->at<f32>(56));
          v10 = t->at<s16>(250);
          v11 = (t->at<s16>(274) + t->at<s16>(246)) ^ 0x80000000;
          v30 = (t->at<s16>(272) + t->at<s16>(248)) ^ 0x80000000;
          v12 = (v8 + v10) ^ 0x80000000;
          v31 = (u32)(v11);
          v8 = set_loword(v8, t->at<u16>(270));
          v13 = P(t->at<u32>(200));
          v32 = (u32)(v12);
          make_eparts( v8, (f32)((f64)(s32)(((u32)(s64)(v30)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v31)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v32)) ^ 0x80000000)), v9, P(&t->at<u8>(136)), nullptr, P(v13), P(t));
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        goto LABEL_32;
    }
    kill_task(P(t));
  }
LABEL_32:
  return;
}

// 80154360 effect151_move__FP7task_st
void effect151_move(task_st* t) {
    alignas(8) u8 frame_[200] = {};  // original stack layout
    VECTOR3D (&v15)[16] = *reinterpret_cast<VECTOR3D (*)[16]>(frame_ + 8);
    f64& v16 = *reinterpret_cast<f64*>(frame_ + 24);
    s32& v18 = *reinterpret_cast<s32*>(frame_ + 36);
    f64& v19 = *reinterpret_cast<f64*>(frame_ + 40);
    s32& v21 = *reinterpret_cast<s32*>(frame_ + 52);
    f64& v22 = *reinterpret_cast<f64*>(frame_ + 56);
    s64& v23 = *reinterpret_cast<s64*>(frame_ + 64);
    s32 result = 0;
    u8* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    s32 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;

  v4 = P(&t->at<u8>(24));
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !*v4 )
    {
      set_seq3(P((gc<u8>(0x80361748))), P(v4 + 236));
      at<f32>(v4, 32) = 1.0f;
      at<u16>(v4, 220) = P(game_rand() % 360);
      at<u16>(v4, 218) = P(game_rand() % 360);
      unit_vector3d(P(v4 + 192));
      rot_trans_vect(P(v4 + 192), P(v4 + 192), P(v4 + 112));
      at<f32>(v4, 20) = at<f32>(v4, 192);
      at<f32>(v4, 24) = at<f32>(v4, 196);
      at<f32>(v4, 28) = at<f32>(v4, 200);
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
          make_hahen( 0, P((gc<u8>(0x80361798))), at<f32>(v4, 20), at<f32>(v4, 24), at<f32>(v4, 28), 0.0f, 0xFFFFFFFF, P(t));
        }
        else
        {
          unit_matrix(P(v4 + 112));
          v5 = at<s16>(v4, 218);
          v16 = (v5 << 16) ^ 0x80000000;
          v18 = (s32)(((f64)(s32)(((u32)(s64)(v16)) ^ 0x80000000)) / 360.0);
          rot_y_matrix(v18, P(v4 + 112));
          v6 = at<s16>(v4, 220);
          v19 = (v6 << 16) ^ 0x80000000;
          v21 = (s32)(((f64)(s32)(((u32)(s64)(v19)) ^ 0x80000000)) / 360.0);
          rot_z_matrix(v21, P(v4 + 112));
          at<u16>(v4, 218) += rnd(15) + 60;
          at<u16>(v4, 220) += rnd(30) + 120;
          v7 = game_rand();
          v8 = at<f32>(v4, 32);
          v22 = (v7 % 150 + 300) ^ 0x80000000;
          v9 = (f32)((f32)v8 * (f32)((f64)(s32)(((u32)(s64)(v22)) ^ 0x80000000)));
          v10 = game_rand();
          v11 = at<f32>(v4, 32);
          v23 = (u32)((v10 % 150 + 300) ^ 0x80000000);
          set_vector3d( P(v15), v9, 0.0f, (f32)((f32)v11 * (f32)((f64)(s32)(((u32)(s64)(v23)) ^ 0x80000000))));
          rot_trans_vect(P(v15), P(v4 + 192), P(v4 + 112));
          v12 = 1.6f;
          v13 = 3.0f;
          mem<u32>(&v4[4 * at<s16>(v4, 248) + 308]) = at<s16>(v4, 248);
          result = make_efc( at<s16>(v4, 246), 0, 0, P(&v4[4 * at<s16>(v4, 248) + 308]), P(t), (f32)(at<f32>(v4, 20) + at<f32>(v4, 192)), (f32)(at<f32>(v4, 24) + at<f32>(v4, 196)), (f32)(at<f32>(v4, 28) + at<f32>(v4, 200)), (f32)((f32)v13 * (f32)((f32)v12 * at<f32>(v4, 32))));
        }
        at<u16>(v4, 246) = -1;
      }
      if ( !at<u16>(v4, 240) )
        goto LABEL_12;
    }
    kill_task(P(t));
  }
LABEL_12:
  return;
}

// 801546C4 eparts356_move__FP7task_st
void eparts356_move(task_st* t) {
    s32 v2 = 0;
    bool v3 = 0;
    s32 v4 = 0;
    u32 v5 = 0;
    s32* v6 = nullptr;
    u32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    u32 a9 = 0;
    u32 v11 = 0;
    u32 v12 = 0;
    u32 v13 = 0;
    s32 v14 = 0;
    u32 v15 = 0;
    f64 v17 = 0;
    f64 v18 = 0;
    f64 v19 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  if ( !g_pauseCount )
  {
    if ( mem<u8>(a1 + 24) == 1 )
    {
      v2 = mem<u32>(a1 + 32);
      v3 = (v2 & 1) == 0;
      a1 = P((u32)(v2 + 1));
      t->at<u32>(32) = P(a1);
      if ( !v3 )
        do_seq2(P(&t->at<u8>(220)));
      if ( t->at<u16>(226) )
        return kill_task(P(t));
    }
    else if ( !mem<u8>(a1 + 24) )
    {
      mem<u16>(a1 + 216) = P(get_set_no(P((gc<u8>(0x80366CCC))), mem<u16>(a1 + 40)));
      t->at<u16>(206) = P(t->at<u32>(196));
      if ( g_language )
      {
        if ( g_language == 2 )
        {
          switch ( t->at<u16>(206) )
          {
            case 0xA:
              set_seq2(P((gc<u8>(0x8036325C))), P(&t->at<u8>(220)));
              t->at<u16>(340) = 32;
              break;
            case 0xB:
              set_seq2(P((gc<u8>(0x803634FC))), P(&t->at<u8>(220)));
              t->at<u16>(340) = 34;
              break;
            case 0xC:
              set_seq2(P((gc<u8>(0x8036379C))), P(&t->at<u8>(220)));
              t->at<u16>(340) = 36;
              break;
            case 0xD:
              set_seq2(P((gc<u8>(0x80363A3C))), P(&t->at<u8>(220)));
              t->at<u16>(340) = 38;
              break;
            case 0xE:
              set_seq2(P((gc<u8>(0x80363CDC))), P(&t->at<u8>(220)));
              t->at<u16>(340) = 54;
              break;
            case 0xF:
              set_seq2(P((gc<u8>(0x80363F7C))), P(&t->at<u8>(220)));
              t->at<u16>(340) = 38;
              break;
            case 0x10:
              set_seq2(P((gc<u8>(0x8036421C))), P(&t->at<u8>(220)));
              t->at<u16>(340) = 42;
              break;
            case 0x11:
              set_seq2(P((gc<u8>(0x803644BC))), P(&t->at<u8>(220)));
              t->at<u16>(340) = 56;
              break;
            case 0x12:
              set_seq2(P((gc<u8>(0x8036457C))), P(&t->at<u8>(220)));
              break;
            case 0x13:
              set_seq2(P((gc<u8>(0x8036475C))), P(&t->at<u8>(220)));
              break;
            default:
              break;
          }
        }
        else if ( g_language == 1 )
        {
          switch ( t->at<u16>(206) )
          {
            case 0x14:
              set_seq2(P((gc<u8>(0x8036493C))), P(&t->at<u8>(220)));
              t->at<u16>(340) = 34;
              break;
            case 0x15:
              set_seq2(P((gc<u8>(0x80364BDC))), P(&t->at<u8>(220)));
              t->at<u16>(340) = 44;
              break;
            case 0x16:
              set_seq2(P((gc<u8>(0x80364E7C))), P(&t->at<u8>(220)));
              t->at<u16>(340) = 46;
              break;
            case 0x17:
              set_seq2(P((gc<u8>(0x8036511C))), P(&t->at<u8>(220)));
              t->at<u16>(340) = 36;
              break;
            case 0x18:
              set_seq2(P((gc<u8>(0x803653BC))), P(&t->at<u8>(220)));
              t->at<u16>(340) = 48;
              break;
            case 0x19:
              set_seq2(P((gc<u8>(0x8036565C))), P(&t->at<u8>(220)));
              t->at<u16>(340) = 40;
              break;
            case 0x1A:
              set_seq2(P((gc<u8>(0x803658FC))), P(&t->at<u8>(220)));
              t->at<u16>(340) = 50;
              break;
            case 0x1B:
              set_seq2(P((gc<u8>(0x80365B9C))), P(&t->at<u8>(220)));
              t->at<u16>(340) = 50;
              break;
            case 0x1C:
              set_seq2(P((gc<u8>(0x80365E3C))), P(&t->at<u8>(220)));
              t->at<u16>(340) = 52;
              break;
            case 0x1D:
              set_seq2(P((gc<u8>(0x803660DC))), P(&t->at<u8>(220)));
              t->at<u16>(340) = 46;
              break;
            case 0x1E:
              set_seq2(P((gc<u8>(0x8036637C))), P(&t->at<u8>(220)));
              t->at<u16>(340) = 38;
              break;
            case 0x1F:
              set_seq2(P((gc<u8>(0x8036661C))), P(&t->at<u8>(220)));
              t->at<u16>(340) = 48;
              break;
            case 0x20:
              set_seq2(P((gc<u8>(0x803668BC))), P(&t->at<u8>(220)));
              t->at<u16>(340) = 56;
              break;
            case 0x21:
              set_seq2(P((gc<u8>(0x8036690C))), P(&t->at<u8>(220)));
              break;
            case 0x22:
              set_seq2(P((gc<u8>(0x80366AEC))), P(&t->at<u8>(220)));
              break;
            default:
              break;
          }
        }
      }
      else
      {
        switch ( t->at<u16>(206) )
        {
          case 0:
            set_seq2(P((gc<u8>(0x80361B7C))), P(&t->at<u8>(220)));
            t->at<u16>(340) = 20;
            break;
          case 1:
            set_seq2(P((gc<u8>(0x80361E1C))), P(&t->at<u8>(220)));
            t->at<u16>(340) = 22;
            break;
          case 2:
            set_seq2(P((gc<u8>(0x803620BC))), P(&t->at<u8>(220)));
            t->at<u16>(340) = 24;
            break;
          case 3:
            set_seq2(P((gc<u8>(0x8036235C))), P(&t->at<u8>(220)));
            t->at<u16>(340) = 26;
            break;
          case 4:
            set_seq2(P((gc<u8>(0x803625FC))), P(&t->at<u8>(220)));
            t->at<u16>(340) = 28;
            break;
          case 5:
            set_seq2(P((gc<u8>(0x8036289C))), P(&t->at<u8>(220)));
            t->at<u16>(340) = 26;
            break;
          case 6:
            set_seq2(P((gc<u8>(0x80362B3C))), P(&t->at<u8>(220)));
            t->at<u16>(340) = 30;
            break;
          case 7:
            set_seq2(P((gc<u8>(0x80362DDC))), P(&t->at<u8>(220)));
            t->at<u16>(340) = 56;
            break;
          case 8:
            set_seq2(P((gc<u8>(0x80362E9C))), P(&t->at<u8>(220)));
            break;
          case 9:
            set_seq2(P((gc<u8>(0x8036307C))), P(&t->at<u8>(220)));
            break;
          default:
            break;
        }
      }
      t->at<u32>(32) = 0;
      ++t->at<u8>(24);
    }
  }
  if ( t->at<u8>(24) )
  {
    v4 = t->at<s16>(206);
    if ( v4 == 17 )
      goto LABEL_66;
    if ( v4 < 17 )
    {
      if ( v4 != 7 )
      {
        if ( v4 < 7 )
        {
          if ( v4 < 0 )
            return;
          goto LABEL_65;
        }
        if ( v4 < 10 )
        {
LABEL_67:
          v14 = 18 - (t->at<u16>(240) == 0);
          v15 = set_rgba2(mem<s32>(gc<u8>(0x803618B8) + 4 * (t->at<s16>(230))), t->at<u16>(240));
          return disp_panel( t->at<u16>(232), t->at<u16>(234), t->at<u16>(236), t->at<u16>(238), v15, v14, 3);
        }
LABEL_65:
        v17 = t->at<s16>(236) ^ 0x80000000;
        v5 = t->at<s16>(240);
        v19 = t->at<s16>(238) ^ 0x80000000;
        v6 = P((gc<u8>(0x8037BBD0) + 4 * (8 * t->at<s16>(340))));
        v7 = (-v5 | v5) >> 31;
        v18 = mem<s16>(reinterpret_cast<u8*>(v6) + 10) ^ 0x80000000;
        v8 = (s32)(f32)((f32)((f64)(s32)(mem<s16>(reinterpret_cast<u8*>(v6) + 8))) * (f32)((f32)((f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000)) / 100.0f));
        v9 = (s32)(f32)((f32)((f64)(s32)(((u32)(s64)(v18)) ^ 0x80000000)) * (f32)((f32)((f64)(s32)(((u32)(s64)(v19)) ^ 0x80000000)) / 100.0f));
        a9 = set_rgba2(mem<s32>(gc<u8>(0x803618B8) + 4 * (t->at<s16>(230))), v5);
        { disp_sprite_custom2( P(&t->at<u8>(244)), t->at<u16>(232), t->at<u16>(234), v8, v9, 0, t->at<u16>(340) + v7, 0, a9, 3); return; }
      }
LABEL_66:
      v11 = t->at<s16>(238);
      v12 = (-v11 | v11) >> 31;
      v13 = set_rgba2(mem<s32>(gc<u8>(0x803618B8) + 4 * (t->at<s16>(230))), v11);
      { disp_sprite_custom2( P(&t->at<u8>(244)), 0, 0, 640, 448, 0, t->at<u16>(340) + v12, 0, v13, 3); return; }
    }
    if ( v4 == 32 )
      goto LABEL_66;
    if ( v4 < 32 )
    {
      if ( v4 < 20 )
        goto LABEL_67;
      goto LABEL_65;
    }
    if ( v4 < 35 )
      goto LABEL_67;
  }
  return;
}

// 80154D64 effect152_move__FP7task_st
void effect152_move(task_st* t) {
    u32* v2 = nullptr;
    s32* v3 = nullptr;
    u32 a1 = reinterpret_cast<u32>(t);
  if ( !g_pauseCount )
  {
    if ( !mem<u8>(a1 + 24) )
    {
      if ( g_language )
      {
        if ( g_language == 2 )
        {
          set_seq3(P((gc<u8>(0x803619AC))), P(a1 + 260));
        }
        else if ( g_language == 1 )
        {
          set_seq3(P((gc<u8>(0x80361A6C))), P(a1 + 260));
        }
      }
      else
      {
        set_seq3(P((gc<u8>(0x803618EC))), P(a1 + 260));
      }
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      v3 = P((s32*)t->at<s16>(270));
      if ( (s16)v3 >= 0 )
      {
        make_eparts( 906, 0.0f, 0.0f, 0.0f, 1.0f, nullptr, P(v3), nullptr, P(t));
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        return;
    }
    v2 = P(t->at<u32>(196));
    if ( v2 )
      mem<u32>(v2) = 0;
    return kill_task(P(t));
  }
  return;
}

// 80154E94 effect495_move__FP7task_st
void effect495_move(task_st* t) {
    s32 result = 0;
    u8* v3 = nullptr;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    u8* v7 = nullptr;
    u8* v8 = nullptr;
    s32 i = 0;

  v3 = P(&t->at<u8>(24));
  result = (s32)&g_frameCount;
  if ( g_dispMode != 3 && g_pauseCount != 3 )
  {
    if ( !g_pauseCount )
    {
      result = *v3;
      if ( !*v3 )
      {
        v4 = 0.0f;
        *v3 = result + 1;
        at<f32>(v3, 192) = v4;
        at<f32>(v3, 200) = v4;
        at<f32>(v3, 196) = v4;
        at<f32>(v3, 204) = v4;
        if ( (at<u16>(v3, 18) & 0x40) != 0 && get_efc_num(at<u16>(v3, 16)) > 1 )
          return kill_task(P(t));
        at<u32>(v3, 224) = P(set_rgba(0xBE965AFF, 70));
        v5 = 0.0f;
        at<f32>(v3, 208) = 0.04f;
        at<f32>(v3, 216) = v5;
        result = set_rgba2(0xBE965AFF, 60);
        at<u32>(v3, 228) = P(result);
        v6 = 0.0f;
        at<f32>(v3, 212) = 0.02f;
        at<f32>(v3, 220) = v6;
      }
      at<f32>(v3, 192) = at<f32>(v3, 192) + at<f32>(v3, 208);
      at<f32>(v3, 200) = at<f32>(v3, 200) + at<f32>(v3, 216);
      at<f32>(v3, 196) = at<f32>(v3, 196) + at<f32>(v3, 212);
      at<f32>(v3, 204) = at<f32>(v3, 204) + at<f32>(v3, 220);
    }
    if ( *v3 )
    {
      v7 = P(v3);
      v8 = P(v3);
      for ( i = 0; i < 2; ++i )
      {
        if ( (at<u16>(v3, 18) & 0x40) != 0 )
          result = disp_sprite_custom4( P(v8 + 232), 0, 34, 640, 372, 0, i + 64, 0, at<u32>(v7, 224), at<f32>(v7, 192), at<f32>(v7, 200), 6);
        else
          result = disp_sprite_custom4( P(v8 + 232), 0, 0, 640, 448, 0, i + 64, 0, at<u32>(v7, 224), at<f32>(v7, 192), at<f32>(v7, 200), 6);
        v8 += 96;
        v7 += 4;
      }
    }
  }
  return;
}

// 801550E4 effect168_move__FP7task_st
void effect168_move(task_st* t) {
    s32 result = 0;
    s16 v3 = 0;
    u32 a9 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x80366D70))), t->at<u16>(40)));
      t->at<u32>(32) = 0;
      t->at<u32>(36) = P(game_rand() % 60 + 30);
      t->at<u32>(332) = 0;
      ++t->at<u8>(24);
    }
    v3 = t->at<u16>(204);
    t->at<u16>(204) = P(v3 - 1);
    if ( !v3 )
      return kill_task(P(t));
    ++t->at<u32>(32);
    result = t->at<u32>(36);
    if ( result <= 0 )
    {
      if ( result < 0 )
      {
        t->at<u32>(36) = P(result + 1);
        if ( result == -1 )
        {
          result = game_rand() % 60 + 30;
          t->at<u32>(36) = P(result);
          t->at<u32>(332) = 0;
        }
      }
    }
    else
    {
      t->at<u32>(36) = P(result - 1);
      if ( result == 1 )
      {
        result = -(game_rand() % 20 + 10);
        t->at<u32>(36) = P(result);
        t->at<u32>(332) = 3;
      }
    }
  }
  if ( t->at<u8>(24) )
  {
    a9 = set_rgba(mem<u32>((u32)((gc<u8>(0x80366D70))) + 4 * (5 * t->at<s16>(496) + 1)), 0);
    { disp_sprite_custom2( P(&t->at<u8>(396)), 0, 34, 640, 372, 0, P(t->at<u32>(32) % 3 + mem<u16>((u32)((gc<u8>(0x80366D70))) + 2 * (10 * t->at<s16>(496) + 1)) + static_cast<u16>(t->at<u32>(332))), 0, a9, 6); return; }
  }
  return;
}

// 80155300 effect163_move__FP7task_st
void effect163_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    u32 v4 = 0;
    u32 v5 = 0;
    u32 a9 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      if ( t->at<s16>(206) > 7 )
        t->at<u16>(206) = 7;
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x80366D70))), t->at<u16>(40)));
      ++t->at<u8>(24);
    }
    if ( t->at<u8>(24) )
    {
      v3 = t->at<s16>(204);
      result = v3 - 1;
      t->at<u16>(204) = P(v3 - 1);
      if ( !(u16)v3 )
        return kill_task(P(t));
    }
  }
  if ( t->at<u8>(24) )
  {
    v7 = (rnd(8) - 8) ^ 0x80000000;
    t->at<f32>(44) = (f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000);
    t->at<f32>(48) = (f64)(s32)((rnd(8) + 26));
    v4 = game_rand();
    v8 = (rol32((v4 << 28) - (v4 >> 31), 4) + (v4 >> 31) + 656) ^ 0x80000000;
    t->at<f32>(228) = (f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000);
    v5 = game_rand();
    v9 = (rol32((v5 << 28) - (v5 >> 31), 4) + (v5 >> 31) + 388) ^ 0x80000000;
    t->at<f32>(232) = (f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000);
    a9 = set_rgba(mem<s32>(gc<u8>(0x8037C430) + 4 * (t->at<s16>(206))), 0);
    { disp_sprite_custom2( P(&t->at<u8>(396)), (s32)t->at<f32>(44), (s32)t->at<f32>(48), (s32)t->at<f32>(228), (s32)t->at<f32>(232), 0, mem<u16>((u32)((gc<u8>(0x80366D70))) + 2 * (10 * t->at<s16>(496) + 1)), 0, a9, 6); return; }
  }
  return;
}

// 80155518 effect153_move__FP7task_st
void effect153_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    u32 v4 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x80366D70))), t->at<u16>(40)));
      ++t->at<u8>(24);
    }
    v3 = t->at<s16>(204);
    result = v3 - 1;
    t->at<u16>(204) = P(v3 - 1);
    if ( !(u16)v3 )
      return kill_task(P(t));
  }
  if ( t->at<u8>(24) )
  {
    unit_vector3d(P(&t->at<u8>(216)));
    rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(&t->at<u8>(136)));
    v4 = set_rgba(mem<s32>(gc<u8>(0x8037C430) + 4 * (t->at<s16>(206))), 0);
    { disp_sprite_custom( P(&t->at<u8>(396)), t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), 0, mem<u16>((u32)((gc<u8>(0x80366D70))) + 2 * (10 * t->at<s16>(496) + 1)), 0, v4); return; }
  }
  return;
}

// 8015561C effect165_move__FP7task_st
void effect165_move(task_st* t) {
    s16 v2 = 0;
    s32 v3 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  if ( !g_pauseCount )
  {
    if ( mem<u8>(a1 + 24) )
    {
      v2 = mem<u16>(a1 + 204);
      mem<u16>(a1 + 204) = P(v2 - 1);
      if ( !v2 )
        return kill_task(P(a1));
    }
    if ( !mem<u8>(a1 + 24) )
    {
      mem<u16>(a1 + 216) = P(get_set_no(P((u8*)(gc<u8>(0x80366E78))), mem<u16>(a1 + 40)));
      ++t->at<u8>(24);
    }
  }
  if ( t->at<u8>(24) )
  {
    unit_matrix(P(&t->at<u8>(88)));
    v3 = t->at<s16>(40);
    if ( v3 == 165 )
    {
      trans_matrix(0.0f, 0.0f, 0.0f, P(&t->at<u8>(88)));
    }
    else if ( v3 == 166 )
    {
      trans_matrix(0.0f, 0.0f, 9250.0f, P(&t->at<u8>(88)));
    }
    return disp_mdl_gyogan( P(&t->at<u8>(88)), mem<u64>(gc<u8>(0x80376280) + 4 * (6 * mem<s16>((u32)((gc<u8>(0x80366E78))) + 2 * (10 * t->at<s16>(216) + 1)))));
  }
  return;
}

// 8015573C eparts462_move__FP7task_st
void eparts462_move(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    s32 v8 = 0;
    u32 a9 = 0;
    f64 v11 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = mem<u32>(a1 + 200);
  if ( !g_pauseCount )
  {
    if ( mem<u8>(a1 + 24) != 1 )
    {
      if ( !mem<u8>(a1 + 24) )
      {
        mem<u16>(a1 + 496) = P(get_set_no(P((u8*)(gc<u8>(0x80366EA0))), mem<u16>(a1 + 40)));
        t->at<u16>(206) = P(mem<u16>(v2));
        t->at<u32>(332) = P(mem<u32>(v2 + 4));
        v3 = t->at<s16>(206);
        if ( v3 == 2 )
        {
          v6 = 0.0f;
          t->at<f32>(228) = -30.0f;
          t->at<f32>(232) = v6;
          t->at<u16>(244) = 0;
        }
        else if ( v3 >= 2 )
        {
          if ( v3 < 4 )
          {
            v7 = 0.0f;
            t->at<f32>(228) = 30.0f;
            t->at<f32>(232) = v7;
            t->at<u16>(244) = 180;
          }
        }
        else if ( t->at<u16>(206) )
        {
          if ( v3 >= 0 )
          {
            v5 = 30.0f;
            t->at<f32>(228) = 0.0f;
            t->at<f32>(232) = v5;
            t->at<u16>(244) = 270;
          }
        }
        else
        {
          v4 = -30.0f;
          t->at<f32>(228) = 0.0f;
          t->at<f32>(232) = v4;
          t->at<u16>(244) = 90;
        }
        ++t->at<u8>(24);
      }
      goto LABEL_30;
    }
    v8 = mem<s16>(a1 + 206);
    if ( v8 == 2 )
    {
      if ( mem<f32>(a1 + 44) >= (f64)-128.0f )
        goto LABEL_30;
    }
    else
    {
      if ( v8 >= 2 )
      {
        if ( v8 < 4 && mem<f32>(a1 + 44) > (f64)767.0f )
          return kill_task(P(a1));
        goto LABEL_30;
      }
      if ( mem<u16>(a1 + 206) )
      {
        if ( v8 >= 0 && mem<f32>(a1 + 48) > (f64)533.0f )
          return kill_task(P(a1));
LABEL_30:
        t->at<f32>(44) = t->at<f32>(44) + t->at<f32>(228);
        t->at<f32>(48) = t->at<f32>(48) + t->at<f32>(232);
        goto LABEL_31;
      }
      if ( mem<f32>(a1 + 48) >= (f64)-128.0f )
        goto LABEL_30;
    }
    return kill_task(P(a1));
  }
LABEL_31:
  if ( t->at<u8>(24) )
  {
    a9 = set_rgba(P(t->at<u32>(332)), 0);
    v11 = (t->at<s16>(244) << 16) ^ 0x80000000;
    { disp_sprite_custom2( P(&t->at<u8>(396)), (s32)(f32)(t->at<f32>(44) - 64.0f), (s32)(f32)(t->at<f32>(48) - 16.0f), 128, 32, (s32)(((f64)(s32)(((u32)(s64)(v11)) ^ 0x80000000)) / 360.0), mem<u16>((u32)((gc<u8>(0x80366EA0))) + 2 * (10 * t->at<s16>(496) + 1)), 0, a9, 6); return; }
  }
  return;
}

// 801559D4 effect167_move__FP7task_st
void effect167_move(task_st* t) {
    u8* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    u32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    f64 v8 = 0;
    s32 v9 = 0;
    f64 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = P(a1 + 332);
  if ( !g_pauseCount )
  {
    v3 = (s8)mem<u8>(a1 + 24);
    if ( v3 == 1 )
    {
      v4 = mem<u32>(a1 + 32);
      t->at<u32>(32) = P(v4 - 1);
      if ( !v4 )
      {
        v5 = game_rand();
        t->at<u32>(32) = P((v5 & 1 ^ (v5 >> 31)) - (v5 >> 31) + 2);
        v6 = t->at<s16>(206);
        if ( v6 == 2 )
        {
          t->at<f32>(44) = 767.0f;
          v14 = (game_rand() % 372 + 34) ^ 0x80000000;
          t->at<f32>(48) = (f64)(s32)(((u32)(s64)(v14)) ^ 0x80000000);
        }
        else if ( v6 >= 2 )
        {
          if ( v6 < 4 )
          {
            t->at<f32>(44) = -128.0f;
            v15 = (game_rand() % 372 + 34) ^ 0x80000000;
            t->at<f32>(48) = (f64)(s32)(((u32)(s64)(v15)) ^ 0x80000000);
          }
        }
        else if ( t->at<u16>(206) )
        {
          if ( v6 >= 0 )
          {
            v9 = game_rand();
            v10 = -128.0f;
            t->at<f32>(44) = (f64)(s32)((v9 % 640));
            t->at<f32>(48) = v10;
          }
        }
        else
        {
          v7 = game_rand();
          v8 = 533.0f;
          t->at<f32>(44) = (f64)(s32)((v7 % 640));
          t->at<f32>(48) = v8;
        }
        make_eparts( 1012, t->at<f32>(44), t->at<f32>(48), 0.0f, 0.0f, nullptr, nullptr, P(&t->at<u8>(332)), P(t));
      }
    }
    else if ( v3 >= 1 )
    {
      if ( v3 == 10 )
      {
        v11 = mem<u32>(a1 + 36);
        mem<u32>(a1 + 36) = P(v11 - 1);
        if ( !v11 )
          return kill_task(P(a1));
      }
    }
    else if ( v3 >= 0 )
    {
      mem<u16>(a1 + 496) = P(get_set_no(P((u8*)(gc<u8>(0x80366EA0))), mem<u16>(a1 + 40)));
      mem<u16>(v2) = t->at<u16>(206);
      at<u32>(v2, 4) = P(mem<u32>((u32)((gc<u8>(0x80366EA0))) + 4 * (5 * t->at<s16>(496) + 1)));
      t->at<u32>(32) = P(game_rand() % 10 + 5);
      ++t->at<u8>(24);
    }
    v12 = t->at<s16>(204);
    a1 = P((u32)(v12 - 1));
    t->at<u16>(204) = P(v12 - 1);
    if ( !(u16)v12 )
    {
      t->at<u8>(24) = 10;
      t->at<u32>(36) = 5;
      return;
    }
  }
  return;
}

// 80155CC8 eparts688_move__FP7task_st
void eparts688_move(task_st* t) {
    s32 result = 0;

  if ( !t->at<u8>(24) )
  {
    t->at<u16>(42) |= 2u;
    t->at<u32>(192) = P(set_efc_loop(0, 0x80000000));
  }
  result = t->at<s16>(40);
  switch ( t->at<u16>(40) )
  {
    case 0x4D6:
    case 0x4D7:
    case 0x4D8:
    case 0x4DB:
    case 0x4DC:
      { mdl_type03_move(P(t), P((gc<u8>(0x80367D18)))); return; }
    case 0x4D9:
      if ( !t->at<u8>(24) )
        t->at<f32>(76) = -0.007f;
      goto LABEL_12;
    case 0x4DA:
      if ( !t->at<u8>(24) )
        t->at<f32>(76) = -0.004f;
      goto LABEL_12;
    case 0x4DD:
    case 0x4DF:
    case 0x4E0:
      goto LABEL_12;
    case 0x4DE:
      if ( !t->at<u8>(24) )
        t->at<f32>(76) = -0.005f;
LABEL_12:
      result = mdl_type01_move(P(t), P((gc<u8>(0x80367D18))));
      break;
    default:
      return;
  }
  return;
}

// 80155DDC effect169_move__FP7task_st
void effect169_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      if ( get_efc_num(t->at<u16>(40)) > 1 )
        return kill_task(P(t));
      set_seq3(P((gc<u8>(0x80366EC8))), P(&t->at<u8>(260)));
      unit_matrix(P(&t->at<u8>(88)));
      v3 = (t->at<s16>(206) << 16) ^ 0x80000000;
      rot_y_matrix((s32)(((f64)(s32)(((u32)(s64)(v3)) ^ 0x80000000)) / 360.0), P(&t->at<u8>(88)));
      mul_matrix(P(&t->at<u8>(136)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
      ++t->at<u8>(24);
    }
    do
    {
      if ( t->at<u16>(266) )
        break;
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( !t->at<u16>(282) )
        {
          v6 = t->at<s16>(278) ^ 0x80000000;
          v5 = t->at<s16>(272) ^ 0x80000000;
          v4 = t->at<s16>(274) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(88)), nullptr, P(&t->at<u8>(204)), P(t));
        }
        t->at<u16>(270) = -1;
      }
    }
    while ( t->at<u16>(264) );
  }
  return;
}

// 80155F84 eparts839_move__FP7task_st
void eparts839_move(task_st* t) {
    f64 v1 = 0;

  if ( t->at<u16>(40) == 1389 )
  {
    if ( !t->at<u8>(24) )
    {
      v1 = 0.0f;
      t->at<f32>(60) = 2.5f;
      t->at<u32>(80) = 0;
      t->at<f32>(488) = v1;
      t->at<f32>(484) = v1;
      t->at<f32>(480) = v1;
      t->at<f32>(476) = v1;
      t->at<f32>(472) = v1;
      t->at<f32>(468) = v1;
    }
    { sp3d_type03_move(P(t), P((gc<u8>(0x8036A470)))); return; }
  }
  return;
}

// 80155FF4 eparts831_move__FP7task_st
void eparts831_move(task_st* t) {
    s32 v1 = 0;
    s32 v2 = 0;

  if ( !t->at<u8>(24) )
  {
    t->at<u16>(42) |= 2u;
    v1 = t->at<s16>(40);
    if ( v1 < 1385 )
    {
      if ( v1 == 1382 || v1 <= 1380 )
        goto LABEL_9;
LABEL_8:
      t->at<u16>(42) |= 1u;
      goto LABEL_9;
    }
    if ( v1 < 1389 && v1 >= 1387 )
      goto LABEL_8;
  }
LABEL_9:
  v2 = t->at<s16>(40);
  if ( v2 == 1387 )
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
    { sp3d_type01_move(P(t), P((gc<u8>(0x8036A470)))); return; }
  }
  if ( v2 >= 1387 )
  {
    if ( v2 >= 1389 )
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
    { sp3d_type01_move(P(t), P((gc<u8>(0x8036A470)))); return; }
  }
  if ( v2 == 1382 )
    { mdl_type01_move(P(t), P((gc<u8>(0x8036A470)))); return; }
  if ( v2 >= 1382 )
    { mdl_type03_move(P(t), P((gc<u8>(0x8036A470)))); return; }
  if ( v2 >= 1381 )
    { mdl_type00_move(P(t), P((gc<u8>(0x8036A470)))); return; }
  return;
}

// 80156158 eparts818_move__FP7task_st
void eparts818_move(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 result = 0;
    s32 v6 = 0;

  v2 = t->at<u32>(200);
  if ( !t->at<u8>(24) )
  {
    t->at<u16>(42) |= 2u;
    v3 = t->at<s16>(40);
    if ( v3 < 1378 && v3 >= 1374 )
      t->at<u16>(42) |= 1u;
  }
  v4 = t->at<s16>(40);
  if ( v4 == 1375 )
    goto LABEL_20;
  if ( v4 < 1375 )
  {
    if ( v4 < 1368 )
    {
      if ( v4 != 952 )
        goto LABEL_28;
      goto LABEL_21;
    }
    if ( v4 < 1374 )
    {
      if ( v4 < 1371 )
      {
LABEL_21:
        mdl_type03_move(P(t), P((gc<u8>(0x8036A470))));
        goto LABEL_28;
      }
      goto LABEL_20;
    }
    goto LABEL_19;
  }
  if ( v4 == 1379 )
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
    goto LABEL_27;
  }
  if ( v4 < 1379 )
  {
    if ( v4 != 1377 )
    {
LABEL_19:
      mdl_type00_move(P(t), P((gc<u8>(0x8036A470))));
      goto LABEL_28;
    }
LABEL_20:
    mdl_type01_move(P(t), P((gc<u8>(0x8036A470))));
    goto LABEL_28;
  }
  if ( v4 < 1381 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 1.0f;
      t->at<u32>(480) = -6882561;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
LABEL_27:
    sp3d_type01_move(P(t), P((gc<u8>(0x8036A470))));
  }
LABEL_28:
  result = (s32)&g_frameCount;
  if ( !g_pauseCount && t->at<u16>(40) == 1368 && t->at<u16>(280) == 1 )
  {
    v6 = ++t->at<u32>(32);
    result = (u64)(1431655766LL * v6) >> 32;
    if ( !(v6 % 3) )
    {
      mem<f32>(gc<u8>(0x8036A810)) = t->at<f32>(44);
      mem<f32>(gc<u8>(0x8036A814)) = t->at<f32>(48);
      mem<f32>(gc<u8>(0x8036A818)) = t->at<f32>(52);
      mem<s32>(gc<u8>(0x8036A844)) = P(mem<u32>(v2 + 168));
      mem<s32>(gc<u8>(0x8036A81C)) = 1500;
      mem<s32>(gc<u8>(0x8036A820)) = 300;
      mem<f32>(gc<u8>(0x8036A830)) = 3.9f;
      { make_lightning00(P((gc<u8>(0x8036A808))), P(t)); return; }
    }
  }
  return;
}

// 80156394 eparts809_move__FP7task_st
void eparts809_move(task_st* t) {
    f64 v2 = 0;
    f64 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  if ( !g_pauseCount )
  {
    if ( mem<u8>(a1 + 25) == 1 )
    {
      v4 = mem<u32>(a1 + 32);
      mem<u32>(a1 + 32) = P(v4 - 1);
      if ( !v4 )
        return kill_task(P(a1));
      mem<f32>(a1 + 216) = mem<f32>(a1 + 216) + 200.0f;
    }
    else if ( !mem<u8>(a1 + 25) )
    {
      mem<u16>(a1 + 42) |= 2u;
      mem<u32>(a1 + 192) = P(set_efc_loop(0, 0x80000000));
      v2 = 5000.0f;
      t->at<u32>(32) = 25;
      v3 = 0.0f;
      t->at<f32>(216) = t->at<f32>(44) - (f32)v2;
      t->at<f32>(220) = t->at<f32>(48);
      t->at<f32>(224) = t->at<f32>(52);
      ++t->at<u8>(25);
      t->at<f32>(52) = v3;
      t->at<f32>(48) = v3;
      t->at<f32>(44) = v3;
    }
    trans_matrix2(t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), P(&t->at<u8>(136)));
  }
  v5 = t->at<s16>(40);
  if ( v5 == 1365 )
  {
    if ( !t->at<u8>(24) )
      t->at<f32>(76) = 0.1f;
    goto LABEL_26;
  }
  if ( v5 < 1365 )
  {
    if ( v5 < 1364 )
    {
      if ( v5 < 1359 )
        goto LABEL_27;
      goto LABEL_26;
    }
    goto LABEL_18;
  }
  if ( v5 == 1367 )
  {
    if ( !t->at<u8>(24) )
      t->at<f32>(76) = 0.07f;
    goto LABEL_26;
  }
  if ( v5 < 1367 )
  {
LABEL_18:
    if ( !t->at<u8>(24) )
      t->at<f32>(76) = 0.05f;
LABEL_26:
    a1 = P((u32)mdl_type03_move(P(t), P((gc<u8>(0x8036A470)))));
  }
LABEL_27:
  if ( !g_pauseCount && t->at<u16>(40) == 1365 )
  {
    v6 = t->at<u32>(32);
    a1 = P((u32)((u64)(1431655766LL * v6) >> 32));
    if ( !(v6 % 3) )
    {
      unit_vector3d(P(&t->at<u8>(216)));
      rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(&t->at<u8>(136)));
      return make_eparts( 1389, t->at<f32>(216), (f32)(t->at<f32>(220) - 100.0f), t->at<f32>(224), 0.6f, nullptr, nullptr, nullptr, P(t));
    }
  }
  return;
}

// 801565DC eparts795_move__FP7task_st
void eparts795_move(task_st* t) {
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
    f64 v13 = 0;
    s32 result = 0;
    s32 v15 = 0;

  switch ( t->at<u16>(40) )
  {
    case 0x541:
    case 0x542:
    case 0x543:
      mdl_type00_move(P(t), P((gc<u8>(0x8036A470))));
      break;
    case 0x544:
    case 0x545:
    case 0x546:
    case 0x547:
    case 0x548:
      if ( !t->at<u8>(24) )
      {
        v2 = 0.0f;
        v3 = 1.0f;
        t->at<f32>(488) = 0.0f;
        v4 = -10.0f;
        t->at<f32>(484) = v2;
        t->at<f32>(480) = v3;
        t->at<f32>(476) = v2;
        t->at<f32>(472) = v2;
        t->at<f32>(468) = v4;
        t->at<u32>(80) = 8;
      }
      goto LABEL_14;
    case 0x549:
    case 0x54B:
      if ( !t->at<u8>(24) )
      {
        v5 = 0.0f;
        t->at<f32>(76) = 0.05f;
        v6 = 1.0f;
        t->at<f32>(488) = v5;
        v7 = -10.0f;
        t->at<f32>(484) = v5;
        t->at<f32>(480) = v6;
        t->at<f32>(476) = v5;
        t->at<f32>(472) = v5;
        t->at<f32>(468) = v7;
        t->at<u32>(80) = 8;
      }
      goto LABEL_14;
    case 0x54A:
      if ( !t->at<u8>(24) )
      {
        v8 = 0.0f;
        t->at<f32>(76) = 0.1f;
        v9 = 1.0f;
        t->at<f32>(488) = v8;
        v10 = -10.0f;
        t->at<f32>(484) = v8;
        t->at<f32>(480) = v9;
        t->at<f32>(476) = v8;
        t->at<f32>(472) = v8;
        t->at<f32>(468) = v10;
        t->at<u32>(80) = 8;
      }
      goto LABEL_14;
    case 0x54C:
      if ( !t->at<u8>(24) )
      {
        v11 = 0.0f;
        t->at<f32>(76) = 0.07f;
        v12 = 1.0f;
        t->at<f32>(488) = v11;
        v13 = -10.0f;
        t->at<f32>(484) = v11;
        t->at<f32>(480) = v12;
        t->at<f32>(476) = v11;
        t->at<f32>(472) = v11;
        t->at<f32>(468) = v13;
        t->at<u32>(80) = 8;
      }
LABEL_14:
      mdl_type05_move(P(t), P((gc<u8>(0x8036A470))));
      break;
    case 0x54D:
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 1.0f;
        t->at<u32>(480) = -1;
        t->at<u32>(476) = 255;
        t->at<u32>(472) = 255;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 20;
      }
      goto LABEL_20;
    case 0x54E:
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 1.0f;
        t->at<u32>(480) = -1778319361;
        t->at<u32>(476) = 255;
        t->at<u32>(472) = 255;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 20;
      }
LABEL_20:
      sp3d_type01_move(P(t), P((gc<u8>(0x8036A470))));
      break;
    default:
      break;
  }
  result = (s32)&g_frameCount;
  if ( !g_pauseCount && t->at<u16>(40) == 1354 )
  {
    v15 = ++t->at<u32>(32);
    result = (u64)(1431655766LL * v15) >> 32;
    if ( !(v15 % 3) )
    {
      unit_vector3d(P(&t->at<u8>(216)));
      rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(&t->at<u8>(88)));
      return make_eparts( 1389, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), 1.0f, nullptr, nullptr, nullptr, P(t));
    }
  }
  return;
}

// 801568A8 effect170_move__FP7task_st
void effect170_move(task_st* t) {
    s32 result = 0;
    s32 v8 = 0;
    s16 v9 = 0;
    s32 v10 = 0;
    s32 v12 = 0;
    f64 v13 = 0;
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
    f32 FP29 = 0;
    f32 FP30 = 0;
    f32 FP31 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) )
      goto LABEL_10;
    v8 = t->at<s16>(40);
    if ( v8 == 170 )
    {
      set_seq3(P((gc<u8>(0x80367E20))), P(&t->at<u8>(260)));
LABEL_9:
      ++t->at<u8>(24);
      while ( 1 )
      {
LABEL_10:
        if ( t->at<u16>(266) )
          goto LABEL_7;
        do_seq3(P(&t->at<u8>(260)));
        result = t->at<s16>(270);
        if ( (result & 0x8000u) == 0 )
          break;
LABEL_42:
        if ( !t->at<u16>(264) )
          goto LABEL_43;
      }
      v9 = t->at<u16>(282);
      v10 = v9 & 0xF;
      if ( (v9 & 0xF) != 0 )
      {
        if ( v10 != 1 )
        {
          switch ( v10 )
          {
            case 2:
              FP31 = 3000.0f;
              FP30 = -1000.0f;
              FP29 = 0.0f;
              if ( (v9 & 0xF0) == 0x10 )
                FP30 = -100.0f;
              break;
            case 3:
              v12 = 0;
              v13 = 100.0f;
              do
              {
                if ( v12 == 1 )
                {
                  v26 = t->at<s16>(272) ^ 0x80000000;
                  FP31 = (f32)(3000.0f + (f32)((f64)(s32)(((u32)(s64)(v26)) ^ 0x80000000)));
                  FP30 = (f32)((f32)((f64)(s32)(t->at<s16>(274))) - 1000.0f);
                  FP29 = (f32)((f64)(s32)(t->at<s16>(276)));
                }
                else if ( v12 >= 1 )
                {
                  v27 = t->at<s16>(272) ^ 0x80000000;
                  FP31 = (f32)(2000.0f + (f32)((f64)(s32)(((u32)(s64)(v27)) ^ 0x80000000)));
                  FP30 = (f32)((f32)((f64)(s32)(t->at<s16>(274))) - 1000.0f);
                  FP29 = (f32)((f32)((f64)(s32)(t->at<s16>(276))) - 3000.0f);
                }
                else if ( v12 >= 0 )
                {
                  v25 = t->at<s16>(272) ^ 0x80000000;
                  FP31 = (f32)(2000.0f + (f32)((f64)(s32)(((u32)(s64)(v25)) ^ 0x80000000)));
                  FP30 = (f32)((f32)((f64)(s32)(t->at<s16>(274))) - 1000.0f);
                  FP29 = (f32)(3000.0f + (f32)((f64)(s32)(t->at<s16>(276))));
                }
                if ( (t->at<u16>(282) & 0xF0) == 0x10 )
                  FP30 = -100.0f;
                make_eparts( t->at<u16>(270), FP31, FP30, FP29, (f32)((f32)((f32)((f64)(s32)(t->at<s16>(278))) / (f32)v13) * t->at<f32>(56)), nullptr, nullptr, P(t->at<u32>(200)), P(t));
                ++v12;
              }
              while ( v12 < 3 );
              goto LABEL_41;
            case 4:
              FP31 = 3000.0f;
              FP30 = -1000.0f;
              FP29 = 0.0f;
              if ( (v9 & 0xF0) == 0x10 )
                FP30 = -100.0f;
              break;
            case 5:
              FP31 = 3000.0f;
              FP30 = -1000.0f;
              FP29 = 0.0f;
              if ( (v9 & 0xF0) == 0x10 )
                FP30 = -100.0f;
              break;
            default:
              goto LABEL_41;
          }
          v28 = t->at<s16>(278) ^ 0x80000000;
          make_eparts( result, 3000.0f, FP30, 0.0f, (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v28)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), nullptr, nullptr, P(t->at<u32>(200)), P(t));
          goto LABEL_41;
        }
        v20 = t->at<s16>(278) ^ 0x80000000;
        v22 = t->at<s16>(274) ^ 0x80000000;
        v24 = t->at<s16>(272) ^ 0x80000000;
        FP30 = (f32)((f64)(s32)(((u32)(s64)(v22)) ^ 0x80000000));
        FP31 = (f32)(3000.0f + (f32)((f64)(s32)(((u32)(s64)(v24)) ^ 0x80000000)));
        FP29 = (f32)((f64)(s32)(t->at<s16>(276)));
        make_eparts( result, FP31, FP30, FP29, (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v20)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(136)), nullptr, P(t->at<u32>(200)), P(t));
      }
      else
      {
        v23 = t->at<s16>(278) ^ 0x80000000;
        v21 = t->at<s16>(274) ^ 0x80000000;
        v19 = t->at<s16>(272) ^ 0x80000000;
        make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v19)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v21)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v23)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P(t->at<u32>(200)), P(t));
      }
LABEL_41:
      t->at<u16>(270) = -1;
      goto LABEL_42;
    }
    if ( v8 != 500 )
      goto LABEL_9;
    if ( get_efc_num(500) <= 1 )
    {
      set_seq3(P((gc<u8>(0x80368120))), P(&t->at<u8>(260)));
      goto LABEL_9;
    }
LABEL_7:
    kill_task(P(t));
  }
LABEL_43:
  return;
}

// 80156E7C eparts784_move__FP7task_st
void eparts784_move(task_st* t) {
    s32* v1 = nullptr;
    s32 v2 = 0;
    f64 v3 = 0;
    u32 a1 = reinterpret_cast<u32>(t);

  v1 = P(mem<u32>(a1 + 196));
  if ( v1 )
  {
    v2 = mem<s32>(v1);
    if ( mem<s32>(v1) == 1 )
    {
      v3 = 1.0f;
      mem<u16>(a1 + 210) = 0;
      mem<f32>(a1 + 56) = v3;
    }
    else if ( mem<s32>(v1) >= 1 )
    {
      if ( v2 < 4 )
      {
        mem<u16>(a1 + 210) += 5;
        if ( mem<s16>(a1 + 210) > 100 )
          return kill_task(P(a1));
      }
    }
    else if ( v2 >= 0 )
    {
      return;
    }
    if ( mem<s16>(a1 + 268) > 120 )
      mem<u16>(a1 + 268) = 120;
    if ( mem<s16>(a1 + 292) > 120 )
      mem<u16>(a1 + 292) = 120;
  }
  switch ( mem<u16>(a1 + 40) )
  {
    case 0x536:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = 0.05f;
      { mdl_type00_move(P(a1), P((gc<u8>(0x8036AE60)))); return; }
    case 0x537:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = 0.05f;
      { mdl_type01_move(P(a1), P((gc<u8>(0x8036AE60)))); return; }
    case 0x538:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = 0.04f;
      { mdl_type01_move(P(a1), P((gc<u8>(0x8036AE60)))); return; }
    case 0x539:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = 0.03f;
      { mdl_type00_move(P(a1), P((gc<u8>(0x8036AE60)))); return; }
    case 0x53A:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = 0.025f;
      { mdl_type01_move(P(a1), P((gc<u8>(0x8036AE60)))); return; }
    case 0x53B:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = 0.015f;
      { mdl_type01_move(P(a1), P((gc<u8>(0x8036AE60)))); return; }
    case 0x53C:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = 0.02f;
      { mdl_type00_move(P(a1), P((gc<u8>(0x8036AE60)))); return; }
    case 0x53D:
    case 0x53E:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = 0.035f;
      { mdl_type01_move(P(a1), P((gc<u8>(0x8036AE60)))); return; }
    case 0x53F:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 1.0f;
        mem<u32>(a1 + 480) = -1;
        mem<u32>(a1 + 476) = 255;
        mem<u32>(a1 + 472) = 255;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      goto LABEL_45;
    case 0x540:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 1.0f;
        mem<u32>(a1 + 480) = -6946561;
        mem<u32>(a1 + 476) = 255;
        mem<u32>(a1 + 472) = 255;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
LABEL_45:
      a1 = P((u32)sp3d_type01_move(P(a1), P((gc<u8>(0x8036AE60)))));
      break;
    default:
      return;
  }
  return;
}

// 801570FC effect171_move__FP7task_st
void effect171_move(task_st* t) {
    s32 result = 0;
    f64 v3 = 0;
    f64 v4 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      if ( (t->at<u16>(42) & 0x40) != 0 )
      {
        set_seq3(P((gc<u8>(0x8036A960))), P(&t->at<u8>(260)));
        unit_matrix(P(&t->at<u8>(88)));
        v3 = (t->at<s16>(204) << 16) ^ 0x80000000;
        rot_y_matrix((s32)(((f64)(s32)(((u32)(s64)(v3)) ^ 0x80000000)) / 360.0), P(&t->at<u8>(88)));
        mul_matrix(P(&t->at<u8>(136)), P(&t->at<u8>(88)), P(&t->at<u8>(136)));
        t->at<u32>(196) = 0;
        t->at<u8>(24) += 10;
      }
      else
      {
        set_seq3(P((gc<u8>(0x8036A880))), P(&t->at<u8>(260)));
        ++t->at<u8>(24);
      }
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( !t->at<u16>(282) )
        {
          v4 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(274))), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(t->at<s16>(278))) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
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

// 801572C8 eparts1072_move__FP7task_st
void eparts1072_move(task_st* t) {
    alignas(8) u8 frame_[64] = {};  // original stack layout
    f32& v21 = *reinterpret_cast<f32*>(frame_ + 8);
    f32& v22 = *reinterpret_cast<f32*>(frame_ + 12);
    f32& v23 = *reinterpret_cast<f32*>(frame_ + 16);
    f64& v24 = *reinterpret_cast<f64*>(frame_ + 24);
    s32& v26 = *reinterpret_cast<s32*>(frame_ + 36);
    f64& v27 = *reinterpret_cast<f64*>(frame_ + 40);
    f64& v28 = *reinterpret_cast<f64*>(frame_ + 48);
    u8* v2 = nullptr;
    u8* v3 = nullptr;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    s32 v12 = 0;
    f64 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v17 = 0;
    f64 v18 = 0;
    f64 v19 = 0;

  v2 = P(&t->at<u8>(332));
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(25) == 1 )
    {
      t->at<f32>(216) = t->at<f32>(216) + t->at<f32>(488);
      t->at<f32>(488) = t->at<f32>(488) + t->at<f32>(476);
      unit_matrix(P(&t->at<u8>(136)));
      v14 = t->at<s16>(244);
      v24 = (v14 << 16) ^ 0x80000000;
      v26 = (s32)(((f64)(s32)(((u32)(s64)(v24)) ^ 0x80000000)) / 360.0);
      rot_z_matrix(v26, P(&t->at<u8>(136)));
      v15 = t->at<s16>(240);
      v27 = (v15 << 16) ^ 0x80000000;
      v28 = (s32)(((f64)(s32)(((u32)(s64)(v27)) ^ 0x80000000)) / 360.0);
      rot_y_matrix((s16)(u16)(s64)(v28), P(&t->at<u8>(136)));
      rot_trans_vect(P(&t->at<u8>(216)), P((u8*)&v21), P(&t->at<u8>(136)));
      if ( (t->at<u16>(206) & 0xF0) == 0 )
      {
        v17 = t->at<u32>(32) + 5;
        v18 = 360.0;
        t->at<u32>(32) = P(v17 % 360);
        v28 = (t->at<u32>(32) << 16) ^ 0x80000000;
        v27 = (s32)(((f64)(s32)(((u32)(s64)(v28)) ^ 0x80000000)) / v18);
        v19 = get_sin((s16)(u16)(s64)(v27));
        v22 = ppc_fmadds(300.0f, (f32)v19, v22);
      }
      t->at<f32>(44) = t->at<f32>(228) + v21;
      t->at<f32>(48) = t->at<f32>(232) + v22;
      t->at<f32>(52) = t->at<f32>(236) + v23;
    }
    else if ( !t->at<u8>(25) )
    {
      t->at<u16>(206) = P(t->at<u32>(196));
      t->at<u32>(196) = 0;
      t->at<u16>(496) = P(get_set_no(P((gc<u8>(0x8036B678))), t->at<u16>(40)));
      v3 = P((gc<u8>(0x8036B678) + 1 * (20 * t->at<s16>(496))));
      mem<u16>(v2) = mem<u16>(v3);
      at<u16>(v2, 2) = P(at<u16>(v3, 2));
      at<u32>(v2, 4) = P(at<u32>(v3, 4));
      at<u32>(v2, 8) = P(at<u32>(v3, 8));
      at<u32>(v2, 12) = P(at<u32>(v3, 12));
      at<u32>(v2, 16) = P(at<u32>(v3, 16));
      t->at<u16>(42) |= 8u;
      set_seq2(P(mem<u32>(reinterpret_cast<u8*>(v2) + 12)), P(&t->at<u8>(284)));
      t->at<u16>(42) |= 0x10u;
      set_seq(P(mem<u32>(reinterpret_cast<u8*>(v2) + 16)), P(&t->at<u8>(308)));
      t->at<u16>(318) = P(game_rand() % 5);
      if ( (game_rand() & 1) != 0 )
        at<u32>(v2, 4) = -1761607681;
      else
        at<u32>(v2, 4) = -10158081;
      t->at<u16>(300) = P(game_rand() % 600);
      if ( (game_rand() & 1) != 0 )
        t->at<u16>(300) = P(-t->at<u16>(300));
      t->at<f32>(228) = t->at<f32>(44);
      t->at<f32>(232) = t->at<f32>(48);
      t->at<f32>(236) = t->at<f32>(52);
      unit_vector3d(P(&t->at<u8>(216)));
      if ( (t->at<u16>(206) & 0xF0) != 0 )
      {
        v8 = frnd(8.0f, 1000);
        v9 = (f32)(4.0f + (f32)v8);
        v10 = 0.5f;
        t->at<f32>(488) = v9;
        v11 = frnd(v10, 1000);
        t->at<f32>(476) = 0.4f + (f32)v11;
        v12 = game_rand();
        t->at<u16>(244) = P(90 * (v12 / 90) - v12);
        t->at<u16>(240) = P(game_rand() % 20 + 5);
      }
      else
      {
        v4 = frnd(1.0f, 1000);
        v5 = (f32)(8.0f + (f32)v4);
        v6 = 0.1f;
        t->at<f32>(488) = v5;
        v7 = frnd(v6, 1000);
        t->at<f32>(476) = 0.2f + (f32)v7;
        t->at<u32>(32) = P(game_rand() % 360);
        t->at<u16>(244) = P(rnd(10) - 35);
        t->at<u16>(240) = P(game_rand() % 40 + 5);
      }
      if ( (t->at<u16>(206) & 0xF) == 1 )
      {
        v13 = -1.0f;
        t->at<f32>(488) = t->at<f32>(488) * -1.0f;
        t->at<f32>(476) = t->at<f32>(476) * (f32)v13;
        t->at<u16>(244) = P(-t->at<u16>(244));
        t->at<u16>(240) = P(-t->at<u16>(240));
      }
      ++t->at<u8>(25);
    }
  }
  t->at<u32>(80) = 100;
  { sp3d_type03_move(P(t), P(v2)); return; }
}

// 80157784 eparts852_move__FP7task_st
void eparts852_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    f64 v4 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    u64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;

  v3 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      v11 = ((4 * t->at<u32>(32) % 360) << 16) ^ 0x80000000;
      v4 = get_sin((s32)(((f64)(s32)(((u32)(s64)(v11)) ^ 0x80000000)) / 360.0));
      v6 = 360.0;
      t->at<u8>(221) = P((s32)(f32)(10.0f * (f32)v4));
      v12 = ((4 * t->at<u32>(32) % 360) << 16) ^ 0x80000000;
      v7 = get_cos((s32)(((f64)(s32)(((u32)(s64)(v12)) ^ 0x80000000)) / v6));
      t->at<u8>(222) = P((s32)(f32)(10.0f * (f32)v7));
      t->at<u16>(232) = P(4 * static_cast<u16>(t->at<u32>(32)));
      do_chr_anim(P(t->at<u32>(216)));
      result = t->at<u32>(32);
      t->at<u32>(32) = P(result - 1);
      if ( !result )
        return kill_task(P(t));
    }
    else if ( !t->at<u8>(24) )
    {
      t->at<u32>(216) = P(mem<u32>(v3 + 192));
      t->at<u8>(220) = 1;
      t->at<u8>(221) = 16;
      t->at<u8>(222) = 16;
      t->at<u8>(223) = -1;
      t->at<u16>(232) = 128;
      t->at<u32>(32) = 60;
      ++t->at<u8>(24);
    }
  }
  if ( t->at<u8>(24) )
  {
    v8 = t->at<s16>(232);
    v9 = -v8;
    if ( (v8 & 0x8000u) == 0 )
      v9 = set_loword(v9, t->at<u16>(232));
    v10 = name2id("C_ONSA03");
    return disp_eob_extra( P(&t->at<u8>(136)), P((u8*)(t->at<u32>(216) + 3864)), v10, v9 | 0xFFFFFF00, 18, 12, P(&t->at<u8>(220)));
  }
  return;
}

// 801579B4 eparts840_move__FP7task_st
void eparts840_move(task_st* t) {
    u8* v2 = nullptr;
    s32 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 result = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    u64 v17 = 0;
    f64 v18 = 0;
    f64 v19 = 0;

  v2 = P(&t->at<u8>(24));
  if ( !g_pauseCount )
  {
    v3 = (s8)*v2;
    if ( v3 == 1 )
    {
      v7 = 360.0;
      t->at<f32>(52) = t->at<f32>(52) + t->at<f32>(224);
      t->at<f32>(224) = t->at<f32>(224) + t->at<f32>(228);
      v18 = ((4 * t->at<u32>(32) % 360) << 16) ^ 0x80000000;
      v8 = get_sin((s32)(((f64)(s32)(((u32)(s64)(v18)) ^ 0x80000000)) / v7));
      v10 = 360.0;
      v2[197] = (s32)(f32)(10.0f * (f32)v8);
      v19 = ((4 * at<u32>(v2, 8) % 360) << 16) ^ 0x80000000;
      v11 = get_cos((s32)(((f64)(s32)(((u32)(s64)(v19)) ^ 0x80000000)) / v10));
      v2[198] = (s32)(f32)(10.0f * (f32)v11);
      do_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v2) + 192)));
      v12 = at<u32>(v2, 8);
      at<u32>(v2, 8) = P(v12 - 1);
      if ( v12 )
      {
        if ( !(at<u32>(v2, 8) % 6) )
          make_eparts( 1402, 0.0f, 0.0f, 0.0f, 1.0f, P(v2 + 64), nullptr, P(v2), P(t));
      }
      else
      {
        at<u32>(v2, 8) = 60;
        ++*v2;
      }
    }
    else if ( v3 >= 1 )
    {
      if ( v3 < 3 )
      {
        v13 = t->at<u32>(32);
        t->at<u32>(32) = P(v13 - 1);
        if ( !v13 )
          return kill_task(P(t));
      }
    }
    else if ( v3 >= 0 )
    {
      t->at<u32>(216) = P(t->at<u32>(196));
      v4 = -20.0f;
      t->at<u8>(220) = 1;
      v5 = -1.0f;
      t->at<u8>(221) = 13;
      t->at<u8>(222) = 13;
      t->at<u8>(223) = -1;
      t->at<u16>(232) = 120;
      t->at<u32>(32) = 180;
      t->at<f32>(224) = v4;
      t->at<f32>(228) = v5;
      ++*v2;
    }
  }
  result = *v2;
  if ( (u8)result && (s8)result != 2 )
  {
    unit_matrix(P(v2 + 64));
    rot_y_matrix(0, P(v2 + 64));
    trans_matrix(at<f32>(v2, 20), at<f32>(v2, 24), at<f32>(v2, 28), P(v2 + 64));
    mul_matrix(P(v2 + 112), P(v2 + 64), P(v2 + 64));
    v15 = at<s16>(v2, 208);
    v16 = -v15;
    if ( (v15 & 0x8000u) == 0 )
      v16 = set_loword(v16, at<u16>(v2, 208));
    v17 = name2id("C_ONSA03");
    return disp_eob_extra( P(v2 + 64), P((u8*)(at<u32>(v2, 192) + 3864)), v17, v16 | 0xFFFFFF00, 18, 12, P(v2 + 196));
  }
  return;
}

// 80157CD0 eparts854_move__FP7task_st
void eparts854_move(task_st* t) {
    f64 v1 = 0;
    f64 v2 = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    u32 a1 = reinterpret_cast<u32>(t);

  switch ( mem<u16>(a1 + 40) )
  {
    case 0x57C:
      if ( mem<u8>(a1 + 24) )
        { mdl_type05_move(P(a1), P((gc<u8>(0x8036B678)))); return; }
      if ( mem<u32>(mem<u32>(a1 + 196)) == 1 )
        return kill_task(P(a1));
      v1 = 0.0f;
      mem<f32>(a1 + 76) = -0.05f;
      v2 = -20.0f;
      mem<f32>(a1 + 488) = v1;
      v3 = -1.0f;
      mem<f32>(a1 + 484) = v1;
      mem<f32>(a1 + 480) = v2;
      mem<f32>(a1 + 476) = v1;
      mem<f32>(a1 + 472) = v1;
      mem<f32>(a1 + 468) = v3;
      { mdl_type05_move(P(a1), P((gc<u8>(0x8036B678)))); return; }
    case 0x57D:
      if ( mem<u8>(a1 + 24) )
        { mdl_type05_move(P(a1), P((gc<u8>(0x8036B678)))); return; }
      if ( mem<u32>(mem<u32>(a1 + 196)) == 1 )
        return kill_task(P(a1));
      v4 = 0.0f;
      mem<f32>(a1 + 76) = 0.07f;
      v5 = -20.0f;
      mem<f32>(a1 + 488) = v4;
      v6 = -1.0f;
      mem<f32>(a1 + 484) = v4;
      mem<f32>(a1 + 480) = v5;
      mem<f32>(a1 + 476) = v4;
      mem<f32>(a1 + 472) = v4;
      mem<f32>(a1 + 468) = v6;
      { mdl_type05_move(P(a1), P((gc<u8>(0x8036B678)))); return; }
    case 0x57E:
      if ( mem<u8>(a1 + 24) )
        { mdl_type05_move(P(a1), P((gc<u8>(0x8036B678)))); return; }
      if ( mem<u32>(mem<u32>(a1 + 196)) == 1 )
        return kill_task(P(a1));
      v7 = 0.0f;
      mem<f32>(a1 + 76) = 0.02f;
      v8 = -20.0f;
      mem<f32>(a1 + 488) = v7;
      v9 = -1.0f;
      mem<f32>(a1 + 484) = v7;
      mem<f32>(a1 + 480) = v8;
      mem<f32>(a1 + 476) = v7;
      mem<f32>(a1 + 472) = v7;
      mem<f32>(a1 + 468) = v9;
      { mdl_type05_move(P(a1), P((gc<u8>(0x8036B678)))); return; }
    case 0x57F:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 72) = -0.006f;
      { mdl_type03_move(P(a1), P((gc<u8>(0x8036B678)))); return; }
    case 0x580:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 72) = 0.007f;
      { mdl_type03_move(P(a1), P((gc<u8>(0x8036B678)))); return; }
    case 0x581:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = 0.015f;
      { mdl_type01_move(P(a1), P((gc<u8>(0x8036B678)))); return; }
    case 0x582:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = 0.005f;
      { mdl_type01_move(P(a1), P((gc<u8>(0x8036B678)))); return; }
    case 0x583:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 1.0f;
        mem<u32>(a1 + 480) = -10158081;
        mem<u32>(a1 + 476) = 255;
        mem<u32>(a1 + 472) = 255;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
      goto LABEL_33;
    case 0x584:
    case 0x585:
      if ( !mem<u8>(a1 + 24) )
      {
        mem<f32>(a1 + 488) = 1.0f;
        mem<u32>(a1 + 480) = 1694498815;
        mem<u32>(a1 + 476) = 255;
        mem<u32>(a1 + 472) = 255;
        mem<u32>(a1 + 468) = 255;
        mem<u32>(a1 + 484) = 20;
      }
LABEL_33:
      a1 = P((u32)sp3d_type01_move(P(a1), P((gc<u8>(0x8036B678)))));
      break;
    default:
      return;
  }
  return;
}

// 80157F50 effect172_move__FP7task_st
void effect172_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    u64 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    u32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    f64 v11 = 0;
    u32* v12 = nullptr;
    s32 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    v3 = (s8)t->at<u8>(24);
    if ( v3 == 1 )
    {
      v5 = t->at<u32>(36);
      t->at<u32>(36) = P(v5 + 1);
      if ( v5 == 280 )
      {
        t->at<u32>(32) = 0;
        t->at<u32>(36) = 0;
        ++t->at<u8>(24);
      }
      else
      {
        v6 = t->at<u32>(32);
        t->at<u32>(32) = P(v6 + 1);
        if ( v6 == 16 )
        {
          v7 = game_rand();
          t->at<u32>(32) = P(rol32((v7 << 29) - (v7 >> 31), 3) + (v7 >> 31));
          v8 = t->at<u32>(36);
          if ( v8 >= 110 && v8 < 200 )
            t->at<u32>(308) = 1;
          v9 = t->at<u32>(36);
          if ( v9 >= 200 && v9 <= 280 )
            t->at<u32>(308) = 0;
          make_eparts( 1622, 0.0f, -2200.0f, -500.0f, t->at<f32>(56), P(t->at<u32>(184)), P((s32*)(t->at<u32>(308) & 1)), P(t->at<u32>(200)), P(t));
          ++t->at<u32>(308);
        }
      }
    }
    else if ( v3 >= 1 )
    {
      if ( v3 < 3 )
      {
        v10 = t->at<u32>(36);
        t->at<u32>(36) = P(v10 + 1);
        if ( v10 == 20 )
        {
          t->at<u32>(32) = 0;
          t->at<u32>(36) = 0;
          ++t->at<u8>(24);
        }
        else
        {
          v11 = 0.0f;
          t->at<u32>(32) = 0;
          make_eparts( 1622, v11, -2200.0f, -500.0f, t->at<f32>(56), P(t->at<u32>(184)), P((s32*)((t->at<u32>(308) & 1) + 16)), P(t->at<u32>(200)), P(t));
          ++t->at<u32>(308);
        }
      }
    }
    else if ( v3 >= 0 )
    {
      set_seq3(P((gc<u8>(0x8036AF68))), P(&t->at<u8>(216)));
      v4 = name2id("C_ONSA03");
      t->at<u32>(304) = P(alloc_chr_info(v4));
      mem<u16>(t->at<u32>(304) + 8) = 0;
      mem<u16>(t->at<u32>(304) + 12) = 0;
      mem<u16>(t->at<u32>(304) + 14) = 0;
      set_chr_anim(P(t->at<u32>(304)));
      t->at<u32>(32) = 0;
      t->at<u32>(36) = 0;
      t->at<u32>(308) = 0;
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(222) )
    {
      do_seq3(P(&t->at<u8>(216)));
      result = t->at<s16>(226);
      if ( (result & 0x8000u) == 0 )
      {
        v13 = t->at<s16>(238);
        if ( (u16)v13 )
        {
          if ( v13 == 1 && mem<u32>(t->at<u32>(196)) != 1 )
          {
            v15 = t->at<s16>(228) ^ 0x80000000;
            make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v15)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(230))), (f32)((f64)(s32)(t->at<s16>(232))), (f32)((f32)((f32)((f64)(s32)(t->at<s16>(234))) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), P(t->at<u32>(304)), P(t->at<u32>(200)), P(t));
          }
        }
        else
        {
          v14 = t->at<s16>(228) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v14)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(230))), (f32)((f64)(s32)(t->at<s16>(232))), (f32)((f32)((f32)((f64)(s32)(t->at<s16>(234))) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(226) = -1;
      }
      if ( !t->at<u16>(220) )
        return;
    }
    v12 = P(t->at<u32>(304));
    mem<u32>(v12 + (1)) = 0;
    mem<u32>(v12) = 0;
    return kill_task(P(t));
  }
  return;
}

// 801582F8 eparts847_move__FP7task_st
void eparts847_move(task_st* t) {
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
  if ( v4 < 1401 && v4 >= 1397 )
    { mdl_type00_move(P(t), P((gc<u8>(0x8036BFE0)))); return; }
  return;
}

// 801583BC effect173_move__FP7task_st
void effect173_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    f64 v4 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      v3 = t->at<s16>(40);
      if ( v3 == 173 )
      {
        set_seq3(P((gc<u8>(0x8036B780))), P(&t->at<u8>(260)));
      }
      else if ( v3 == 174 )
      {
        set_seq3(P((gc<u8>(0x8036B7D0))), P(&t->at<u8>(260)));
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
          v4 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v4)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(274))), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(t->at<s16>(278))) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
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

// 80158524 effect177_move__FP7task_st
void effect177_move(task_st* t) {
    alignas(8) u8 frame_[80] = {};  // original stack layout
    f32 (&v16)[4] = *reinterpret_cast<f32 (*)[4]>(frame_ + 8);
    s64& v17 = *reinterpret_cast<s64*>(frame_ + 24);
    f64& v18 = *reinterpret_cast<f64*>(frame_ + 32);
    s64& v19 = *reinterpret_cast<s64*>(frame_ + 40);
    f64& v20 = *reinterpret_cast<f64*>(frame_ + 48);
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    u32* v9 = nullptr;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;

  v3 = t->at<u32>(200);
  result = (s32)&G<s32>(0x80563F78);
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) != 1 )
    {
      if ( t->at<u8>(24) )
        goto LABEL_15;
      set_seq3(P((gc<u8>(0x8036C030))), P(&t->at<u8>(260)));
      set_seq2(P((gc<u8>(0x8036C100))), P(&t->at<u8>(284)));
      t->at<u32>(332) = 0;
      t->at<u32>(336) = 0;
      ++t->at<u8>(24);
    }
    if ( t->at<u16>(268) == 135 )
    {
      t->at<u32>(32) = 65;
      G<s32>(0x80563FC4) = P(mem<u32>(v3 + 172) + t->at<u32>(336));
      { u64 id_ = name2id("white"); v4 = (u32)(id_ >> 32); v5 = (u32)id_; }
      G<s32>(0x80563F9C) = P(v5);
      G<s32>(0x80563F98) = P(v4);
      G<s32>(0x80563FB8) = 1684340735;
      G<s16>(0x80563FBC) = 0;
      G<s16>(0x80563FBE) = 4;
      G<s16>(0x80563FC0) = 50;
      t->at<u32>(336) += make_zanzou02(P((u8*)&G<s32>(0x80563F98)), P(t));
    }
    v6 = t->at<u32>(32);
    t->at<u32>(32) = P(v6 - 1);
    if ( !v6 )
      G<s16>(0x80563FBC) = 1;
    if ( t->at<s16>(268) > 150 )
    {
      v17 = (u32)(t->at<s16>(296) ^ 0x80000000);
      G<f32>(0x80563FB0) = G<f32>(0x80563F88);
      G<f32>(0x80563FAC) = G<f32>(0x80563F84) + (f32)((f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000));
      v18 = t->at<s16>(300) ^ 0x80000000;
      G<f32>(0x80563FB4) = G<f32>(0x80563F8C) + (f32)((f64)(s32)(((u32)(s64)(v18)) ^ 0x80000000));
    }
    else
    {
      G<f32>(0x80563FAC) = G<f32>(0x80563F84);
      G<f32>(0x80563FB0) = G<f32>(0x80563F88);
      G<f32>(0x80563FB4) = G<f32>(0x80563F8C);
    }
    mul_matrix(P(mem<u32>(v3 + 12)), P((u8*)(mem<u32>(v3 + 48) + 3864)), P(&t->at<u8>(88)));
    rot_trans_vect(P((gc<u8>(0x8036C190))), P(&t->at<u8>(44)), P(&t->at<u8>(88)));
    v7 = t->at<f32>(44);
    G<f32>(0x80563FA0) = t->at<f32>(44);
    G<f32>(0x80563FA4) = t->at<f32>(48);
    v8 = t->at<f32>(52);
    G<f32>(0x80563FA8) = t->at<f32>(52);
    if ( t->at<s16>(268) > 150 )
    {
      G<f32>(0x80563F84) = v7;
      G<f32>(0x80563F88) = 0.0f;
      G<f32>(0x80563F8C) = v8;
    }
    else
    {
      rot_trans_vect(P((gc<u8>(0x8036C19C))), P((u8*)v16), P(&t->at<u8>(88)));
      G<f32>(0x80563F84) = v16[0];
      G<f32>(0x80563F88) = 0.0f;
      G<f32>(0x80563F8C) = v16[2];
    }
LABEL_15:
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      do_seq2(P(&t->at<u8>(284)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( result == 177 )
        {
          G<s32>(0x80563F94) = P(mem<u32>(v3 + 164) + t->at<u32>(332));
          G<s32>(0x80563F78) = P((s32)(&t->at<u8>(44)));
          G<s32>(0x80563F7C) = P((s32)(&t->at<u8>(48)));
          G<s32>(0x80563F80) = P((s32)(&t->at<u8>(52)));
          G<s32>(0x80563F90) = P((s32)(gc<u8>(0x8036C100)));
          result = make_laser(177, P((u8*)&G<s32>(0x80563F78)), P(t));
          t->at<u32>(332) += result;
        }
        else if ( result == 3 )
        {
          v10 = t->at<s16>(272);
          v11 = t->at<s16>(274);
          v20 = t->at<s16>(278) ^ 0x80000000;
          v12 = t->at<s16>(276);
          v18 = v10 ^ 0x80000000;
          v13 = t->at<f32>(44);
          v17 = v11 ^ 0x80000000;
          v14 = mem<f32>(v3 + 4);
          v15 = t->at<f32>(52);
          v19 = (u32)(v12 ^ 0x80000000);
          result = make_efc( 3, 0, 0, 0, P(t), (f32)((f32)v13 + (f32)((f64)(s32)(((u32)(s64)(v18)) ^ 0x80000000))), (f32)((f32)v14 + (f32)((f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000))), (f32)((f32)v15 + (f32)((f64)(s32)(((u32)(s64)(v19)) ^ 0x80000000))), (f32)((f32)((f64)(s32)(((u32)(s64)(v20)) ^ 0x80000000)) / 100.0f));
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

// 80158E04 effect179_move__FP7task_st
void effect179_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    u32* v4 = nullptr;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;

  v3 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) != 1 )
    {
      if ( t->at<u8>(24) )
        goto LABEL_6;
      set_seq3(P((gc<u8>(0x8036C1A8))), P(&t->at<u8>(260)));
      t->at<u32>(332) = 0;
      ++t->at<u8>(24);
    }
    mul_matrix(P(mem<u32>(v3 + 12)), P((u8*)(mem<u32>(v3 + 48) + 4104)), P(&t->at<u8>(88)));
    rot_trans_vect(P((gc<u8>(0x8036C228))), P(&t->at<u8>(44)), P(&t->at<u8>(88)));
    rot_trans_vect(P((gc<u8>(0x8036C234))), P(&t->at<u8>(228)), P(&t->at<u8>(88)));
LABEL_6:
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      if ( t->at<s16>(270) >= 0 )
      {
        v5 = (f32)(mem<f32>(v3) + (f32)(mem<f32>(v3) - t->at<f32>(44)));
        v6 = (f32)(mem<f32>(v3 + 4) + (f32)(mem<f32>(v3 + 4) - t->at<f32>(48)));
        if ( t->at<u16>(282) )
        {
          v8 = (f32)((f32)(mem<f32>(v3 + 8) + (f32)(mem<f32>(v3 + 8) - t->at<f32>(52))) - 100.0f);
          G<s32>(0x80564004) = P(mem<u32>(v3 + 164) + t->at<u32>(332));
          G<s32>(0x80563FE8) = P((s32)(&t->at<u8>(228)));
          G<s32>(0x80563FEC) = P((s32)(&t->at<u8>(232)));
          G<s32>(0x80563FF0) = P((s32)(&t->at<u8>(236)));
          G<f32>(0x80563FF4) = v5;
          G<f32>(0x80563FF8) = v6;
          G<f32>(0x80563FFC) = v8;
          G<s32>(0x80564000) = P((s32)(gc<u8>(0x8036C1F8)));
          result = make_laser(179, P((u8*)&G<s32>(0x80563FE8)), P(t));
        }
        else
        {
          v7 = (f32)(100.0f + (f32)(mem<f32>(v3 + 8) + (f32)(mem<f32>(v3 + 8) - t->at<f32>(52))));
          G<s32>(0x80563FE4) = P(mem<u32>(v3 + 164) + t->at<u32>(332));
          G<s32>(0x80563FC8) = P((s32)(&t->at<u8>(44)));
          G<s32>(0x80563FCC) = P((s32)(&t->at<u8>(48)));
          G<s32>(0x80563FD0) = P((s32)(&t->at<u8>(52)));
          G<f32>(0x80563FD4) = v5;
          G<f32>(0x80563FD8) = v6;
          G<f32>(0x80563FDC) = v7;
          G<s32>(0x80563FE0) = P((s32)(gc<u8>(0x8036C1F8)));
          result = make_laser(179, P((u8*)&G<s32>(0x80563FC8)), P(t));
        }
        t->at<u32>(332) += result;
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

// 80159058 eparts869_move__FP7task_st
void eparts869_move(task_st* t) {
    alignas(8) u8 frame_[80] = {};  // original stack layout
    f32 (&v17)[4] = *reinterpret_cast<f32 (*)[4]>(frame_ + 8);
    f64& v18 = *reinterpret_cast<f64*>(frame_ + 24);
    f64& v19 = *reinterpret_cast<f64*>(frame_ + 32);
    s32& v21 = *reinterpret_cast<s32*>(frame_ + 44);
    f64 v3 = 0;
    f64 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    u32* v7 = nullptr;
    f64 v8 = 0;
    s32 v9 = 0;
    f64 v10 = 0;
    u32 v11 = 0;
    s32 v12 = 0;
    s16 v13 = 0;
    s16 v14 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  if ( g_pauseCount )
  {
LABEL_10:
    if ( t->at<u8>(24) )
    {
      unit_matrix(P(&t->at<u8>(88)));
      trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(88)));
      scale_matrix(t->at<f32>(56), t->at<f32>(56), t->at<f32>(56), P(&t->at<u8>(88)));
      mul_matrix(P(&t->at<u8>(136)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
      unit_vector3d(P((u8*)v17));
      rot_trans_vect(P((u8*)v17), P((u8*)v17), P(&t->at<u8>(88)));
      v9 = 20 * t->at<s16>(496);
      v18 = t->at<s16>(272) ^ 0x80000000;
      v10 = (f32)(t->at<f32>(56) * (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v18)) ^ 0x80000000)) * t->at<f32>(60)) / 100.0f));
      v11 = set_rgba(P(mem<u32>((char*)(gc<u8>(0x8036C4A0)) + v9 + 4)), t->at<u16>(274));
      v12 = 20 * t->at<s16>(496);
      v19 = t->at<s16>(276) ^ 0x80000000;
      v13 = mem<u16>((char*)(gc<u8>(0x8036C4A0)) + v12 + 2);
      v14 = t->at<u16>(270);
      v21 = (s32)((f32)(65536.0f * (f32)((f32)((f64)(s32)(((u32)(s64)(v19)) ^ 0x80000000)) / 10.0f)) / 360.0);
      disp_sprite3d2(v17[0], v17[1], v17[2], 0, v21, v13, v14, v10, v10, v11);
    }
    goto LABEL_12;
  }
  if ( mem<u8>(a1 + 24) != 1 )
  {
    if ( !mem<u8>(a1 + 24) )
    {
      mem<u16>(a1 + 496) = P(get_set_no(P((u8*)(gc<u8>(0x8036C4A0))), mem<u16>(a1 + 40)));
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x8036C4A0))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
      v3 = 0.0f;
      v4 = 0.5f;
      ++t->at<u8>(24);
      t->at<u8>(25) = 0;
      t->at<f32>(228) = v3;
      t->at<f32>(60) = v4;
      game_rand();
      t->at<u32>(32) = 13;
      v5 = (game_rand() % 255) << 16;
      v6 = ((game_rand() % 255) << 24) | v5;
      a1 = P((u32)game_rand());
      t->at<u32>(340) = P((((s32)a1 % 255) << 8) | v6 | 0xFF);
    }
    goto LABEL_10;
  }
  do_seq2(P(a1 + 260));
  if ( !t->at<u16>(266) )
  {
    a1 = P(t->at<u32>(32));
    v8 = 10.0f;
    t->at<u32>(32) = P(a1 + 1);
    t->at<f32>(48) = t->at<f32>(48) - (f32)v8;
    goto LABEL_10;
  }
  v7 = P(t->at<u32>(196));
  if ( v7 )
    mem<u32>(v7) = 0;
  kill_task(P(t));
LABEL_12:
  return;
}

// 80159348 eparts864_move__FP7task_st
void eparts864_move(task_st* t) {
    s32 v1 = 0;

  if ( !t->at<u8>(24) )
    t->at<f32>(60) = 3.0f;
  v1 = t->at<s16>(40);
  if ( v1 == 1416 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 1.0f;
      t->at<u32>(480) = -923077121;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x8036C4A0)))); return; }
  }
  if ( v1 >= 1416 )
  {
    if ( v1 >= 1419 )
      return;
    if ( !t->at<u8>(24) )
    {
      t->at<f32>(488) = 1.0f;
      t->at<u32>(480) = -1;
      t->at<u32>(476) = 255;
      t->at<u32>(472) = 255;
      t->at<u32>(468) = 255;
      t->at<u32>(484) = 20;
    }
    { sp3d_type01_move(P(t), P((gc<u8>(0x8036C4A0)))); return; }
  }
  if ( v1 >= 1414 )
    { mdl_type01_move(P(t), P((gc<u8>(0x8036C4A0)))); return; }
  return;
}

// 80159438 effect180_move__FP7task_st
void effect180_move(task_st* t) {
    s32 result = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    s32 v15 = 0;
    f64 v16 = 0;
    f64 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    f64 v20 = 0;
    f64 v21 = 0;
    f64 v22 = 0;
    f64 v29 = 0;
    f64 v30 = 0;
    f64 v31 = 0;
    f64 v32 = 0;
    f64 v33 = 0;
    f64 v34 = 0;
    f64 v35 = 0;
    f64 v36 = 0;

  v9 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x8036C240))), P(&t->at<u8>(260)));
      if ( (t->at<u16>(42) & 0x40) == 0 && v9 )
        t->at<f32>(56) = t->at<f32>(56) * mem<f32>(gc<u8>(0x8037C4D4) + 4 * (7 * (s16)get_efc_setpos_no(mem<u16>(v9 + 184)) + 6));
      ++t->at<u8>(24);
      t->at<u16>(242) = P((s16)game_rand() % 360);
      t->at<u32>(32) = 0;
      t->at<u32>(36) = 0;
    }
    ++t->at<u32>(36);
    v10 = t->at<u32>(32);
    t->at<u32>(32) = P(v10 + 1);
    if ( v10 > 1 )
    {
      v11 = t->at<u32>(36);
      if ( v11 > 60 && v11 < 90 )
      {
        v13 = 360.0;
        v14 = 400.0f;
        v15 = 0;
        v16 = 200.0f;
        v17 = 100.0f;
        do
        {
          v18 = game_rand();
          v19 = v18 % 400;
          if ( v15 == 1 )
            v19 = 400 * (v18 / 400) - v18;
          t->at<u32>(32) = 0;
          t->at<u16>(248) += game_rand() % 15 + 100;
          t->at<u16>(242) += rnd(10) + 30;
          v29 = (t->at<s16>(242) << 16) ^ 0x80000000;
          v20 = get_sin((s32)(((f64)(s32)(((u32)(s64)(v29)) ^ 0x80000000)) / v13));
          v21 = (f32)((f32)v14 * (f32)v20);
          v22 = get_cos((s32)(((f64)(s32)((t->at<s16>(242) << 16))) / v13));
          v35 = t->at<s16>(278) ^ 0x80000000;
          v31 = t->at<s16>(274) ^ 0x80000000;
          v33 = v19 ^ 0x80000000;
          v30 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( 1419, (f32)((f32)((f64)(s32)(((u32)(s64)(v30)) ^ 0x80000000)) + (f32)v21), (f32)((f32)v16 + (f32)((f32)((f64)(s32)(((u32)(s64)(v31)) ^ 0x80000000)) + (f32)((f64)(s32)(((u32)(s64)(v33)) ^ 0x80000000)))), (f32)((f32)((f64)(s32)(t->at<s16>(276))) + (f32)((f32)v14 * (f32)v22)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v35)) ^ 0x80000000)) / (f32)v17) * t->at<f32>(56)), P(&t->at<u8>(136)), nullptr, nullptr, P(t));
          ++v15;
        }
        while ( v15 < 2 );
      }
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( !t->at<u16>(282) )
        {
          v32 = t->at<s16>(278) ^ 0x80000000;
          v34 = t->at<s16>(274) ^ 0x80000000;
          v36 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v36)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v34)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v32)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), nullptr, P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(270) = -1;
      }
      if ( !t->at<u16>(264) )
        goto LABEL_21;
    }
    kill_task(P(t));
  }
LABEL_21:
  return;
}

// 80159848 effect181_move__FP7task_st
void effect181_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;

  v3 = t->at<u32>(200);
  result = (s32)&G<s32>(0x80564008);
  if ( !g_pauseCount )
  {
    if ( t->at<u8>(24) == 1 )
    {
      mul_matrix(P(mem<u32>(v3 + 12)), P((u8*)(mem<u32>(v3 + 48) + 4296)), P(&t->at<u8>(88)));
      rot_trans_vect(P((gc<u8>(0x8036C628))), P(&t->at<u8>(44)), P(&t->at<u8>(88)));
      mul_matrix(P(mem<u32>(v3 + 12)), P((u8*)(mem<u32>(v3 + 48) + 4632)), P(&t->at<u8>(88)));
      rot_trans_vect(P((gc<u8>(0x8036C634))), P(&t->at<u8>(228)), P(&t->at<u8>(88)));
      mul_matrix(P(mem<u32>(v3 + 12)), P((u8*)(mem<u32>(v3 + 48) + 11280)), P(&t->at<u8>(88)));
      rot_trans_vect(P((gc<u8>(0x8036C628))), P(&G<u8>(0x80564014)), P(&t->at<u8>(88)));
      mul_matrix(P(mem<u32>(v3 + 12)), P((u8*)(mem<u32>(v3 + 48) + 11616)), P(&t->at<u8>(88)));
      rot_trans_vect(P((gc<u8>(0x8036C634))), P(&G<u8>(0x80564034)), P(&t->at<u8>(88)));
    }
    else if ( !t->at<u8>(24) )
    {
      t->at<u32>(332) = 0;
      set_seq3(P((gc<u8>(0x8036C518))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      if ( t->at<s16>(270) >= 0 )
      {
        result = t->at<s16>(282);
        if ( (u16)result )
        {
          if ( result == 1 )
          {
            G<s32>(0x80564044) = P(mem<u32>(v3 + 164) + t->at<u32>(332));
            G<s32>(0x80564028) = P((s32)(&t->at<u8>(228)));
            G<s32>(0x8056402C) = P((s32)(&t->at<u8>(232)));
            G<s32>(0x80564030) = P((s32)(&t->at<u8>(236)));
            G<s32>(0x80564040) = P((s32)(gc<u8>(0x8036C5A8)));
            result = make_laser(181, P((u8*)&G<s32>(0x80564028)), P(t));
            t->at<u32>(332) += result;
          }
          else if ( result == 2 )
          {
            G<s32>(0x80564024) = P(mem<u32>(v3 + 164) + t->at<u32>(332));
            G<s32>(0x80564008) = P((s32)(&t->at<u8>(228)));
            G<s32>(0x8056400C) = P((s32)(&t->at<u8>(232)));
            G<s32>(0x80564010) = P((s32)(&t->at<u8>(236)));
            G<s32>(0x80564020) = P((s32)(gc<u8>(0x8036C5E8)));
            result = make_laser(181, P((u8*)&G<s32>(0x80564008)), P(t));
            t->at<u32>(332) += result;
          }
        }
        else
        {
          G<s32>(0x80564024) = P(mem<u32>(v3 + 164) + t->at<u32>(332));
          G<s32>(0x80564008) = P((s32)(&t->at<u8>(44)));
          G<s32>(0x8056400C) = P((s32)(&t->at<u8>(48)));
          G<s32>(0x80564010) = P((s32)(&t->at<u8>(52)));
          G<s32>(0x80564020) = P((s32)(gc<u8>(0x8036C5A8)));
          result = make_laser(181, P((u8*)&G<s32>(0x80564008)), P(t));
          t->at<u32>(332) += result;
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

// 80159AC0 eparts870_move__FP7task_st
void eparts870_move(task_st* t) {
    f32* v3 = nullptr;
    f64 v6 = 0;
    u32 v7 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;

  v3 = P(t->at<u32>(200));
  if ( g_pauseCount )
    goto LABEL_8;
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      v9 = ((game_rand() % 360) << 16) ^ 0x80000000;
      t->at<u16>(242) = P((s32)(((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)) / 360.0));
      t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x8036C6C0))), t->at<u16>(40)));
      set_seq2(P(mem<u32>((u32)((gc<u8>(0x8036C6C0))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
      set_seq(P(mem<u32>((u32)((gc<u8>(0x8036C6C0))) + 4 * (5 * t->at<s16>(496) + 3))), P(&t->at<u8>(284)));
      ++t->at<u8>(24);
    }
    goto LABEL_8;
  }
  do_seq2(P(&t->at<u8>(260)));
  do_seq(P(&t->at<u8>(284)));
  if ( !t->at<u16>(266) )
  {
    t->at<f32>(44) = ppc_fmadds(mem<f32>(v3), (f32)((f64)(s32)(t->at<s16>(276))), t->at<f32>(44));
    v10 = t->at<s16>(276) ^ 0x80000000;
    t->at<f32>(48) = ppc_fmadds(mem<f32>(v3 + (1)), (f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)), t->at<f32>(48));
    v11 = t->at<s16>(276) ^ 0x80000000;
    t->at<f32>(52) = ppc_fmadds(mem<f32>(v3 + (2)), (f32)((f64)(s32)(((u32)(s64)(v11)) ^ 0x80000000)), t->at<f32>(52));
LABEL_8:
    v6 = t->at<f32>(56);
    v7 = set_rgba(mem<u32>((u32)((gc<u8>(0x8036C6C0))) + 4 * (5 * t->at<s16>(496) + 1)), t->at<u16>(280));
    v12 = t->at<s16>(272) ^ 0x80000000;
    disp_sprite3d2( t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 0, t->at<u16>(242), mem<u16>((u32)((gc<u8>(0x8036C6C0))) + 2 * (10 * t->at<s16>(496) + 1)), t->at<u16>(294), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v12)) ^ 0x80000000)) / 100.0f) * (f32)v6), (f32)((f32)((f32)((f64)(s32)(t->at<s16>(274))) / 100.0f) * (f32)v6), v7);
    goto LABEL_9;
  }
  kill_task(P(t));
LABEL_9:
  return;
}

// 80159D50 effect182_move__FP7task_st
void effect182_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
      t->at<u8>(24) = 1;
    result = (s32)(gc<u8>(0x803E0000));
    v3 = mem<s16>(((u32)(g_plChr)) + 8);
    switch ( v3 )
    {
      case 2:
        v4 = mem<s16>(((u32)(g_plChr)) + 12);
        switch ( v4 )
        {
          case 8:
          case 11:
            rot_trans_vect(P((gc<u8>(0x8036C6D4))), P(&t->at<u8>(44)), P(&G<u8>(0x803E75C4)));
            clg_floor_check(t->at<f32>(44), t->at<f32>(52), P(&t->at<u8>(48)), nullptr, nullptr);
            return make_eparts( 1420, t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 1.0f, nullptr, nullptr, P(t->at<u32>(200)), P(t));
          case 15:
            rot_trans_vect(P((gc<u8>(0x8036C710))), P(&t->at<u8>(44)), P(&G<u8>(0x803E75C4)));
            clg_floor_check(t->at<f32>(44), t->at<f32>(52), P(&t->at<u8>(48)), nullptr, nullptr);
            return make_eparts( 1420, t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 1.0f, nullptr, nullptr, P(t->at<u32>(200)), P(t));
          case 28:
          case 31:
            rot_trans_vect(P((gc<u8>(0x8036C6E0))), P(&t->at<u8>(44)), P(&G<u8>(0x803E75C4)));
            clg_floor_check(t->at<f32>(44), t->at<f32>(52), P(&t->at<u8>(48)), nullptr, nullptr);
            return make_eparts( 1420, t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 1.0f, nullptr, nullptr, P(t->at<u32>(200)), P(t));
          case 35:
            rot_trans_vect(P((gc<u8>(0x8036C71C))), P(&t->at<u8>(44)), P(&G<u8>(0x803E75C4)));
            clg_floor_check(t->at<f32>(44), t->at<f32>(52), P(&t->at<u8>(48)), nullptr, nullptr);
            return make_eparts( 1420, t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 1.0f, nullptr, nullptr, P(t->at<u32>(200)), P(t));
        }
        break;
      case 3:
        v5 = mem<s16>(((u32)(g_plChr)) + 12);
        if ( v5 == 17 || v5 == 19 )
        {
          rot_trans_vect(P((gc<u8>(0x8036C6EC))), P(&t->at<u8>(44)), P(&G<u8>(0x803E75C4)));
          clg_floor_check(t->at<f32>(44), t->at<f32>(52), P(&t->at<u8>(48)), nullptr, nullptr);
          return make_eparts( 1420, t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 1.5f, nullptr, nullptr, P(t->at<u32>(200)), P(t));
        }
        break;
      case 4:
        result = (u32)((u64)(1717986919LL * mem<s16>(((u32)(g_plChr)) + 12)) >> 32) >> 31;
        if ( !(mem<s16>(((u32)(g_plChr)) + 12) % 5) )
        {
          rot_trans_vect(P((gc<u8>(0x8036C6F8))), P(&t->at<u8>(44)), P(&G<u8>(0x803E75C4)));
          clg_floor_check(t->at<f32>(44), t->at<f32>(52), P(&t->at<u8>(48)), nullptr, nullptr);
          return make_eparts( 1420, t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 1.0f, nullptr, nullptr, P(t->at<u32>(200)), P(t));
        }
        break;
      case 5:
        v6 = mem<s16>(((u32)(g_plChr)) + 12);
        if ( v6 == 13 || v6 == 15 )
        {
          rot_trans_vect(P((gc<u8>(0x8036C704))), P(&t->at<u8>(44)), P(&G<u8>(0x803E75C4)));
          clg_floor_check(t->at<f32>(44), t->at<f32>(52), P(&t->at<u8>(48)), nullptr, nullptr);
          return make_eparts( 1420, t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), 1.5f, nullptr, nullptr, P(t->at<u32>(200)), P(t));
        }
        break;
    }
  }
  return;
}

// 8015A240 effect183_move__FP7task_st
void effect183_move(task_st* t) {
    s32 result = 0;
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

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      if ( t->at<u16>(40) == 183 )
        set_seq3(P((gc<u8>(0x8036C728))), P(&t->at<u8>(260)));
      else
        set_seq3(P((gc<u8>(0x8036C7B8))), P(&t->at<u8>(260)));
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
          switch ( result )
          {
            case 265:
              v15 = t->at<s16>(272) ^ 0x80000000;
              t->at<f32>(216) = (f64)(s32)(((u32)(s64)(v15)) ^ 0x80000000);
              v12 = t->at<s16>(274) ^ 0x80000000;
              t->at<f32>(220) = (f64)(s32)(((u32)(s64)(v12)) ^ 0x80000000);
              v10 = t->at<s16>(276) ^ 0x80000000;
              t->at<f32>(224) = (f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000);
              rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(t->at<u32>(184)));
              unit_matrix(P(&t->at<u8>(88)));
              trans_matrix(t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), P(&t->at<u8>(88)));
              v7 = t->at<s16>(278) ^ 0x80000000;
              result = make_efc( t->at<s16>(270), P(&t->at<u8>(88)), 0, 0, P(t), 0.0f, 0.0f, 0.0f, (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)));
              break;
            case 579:
              t->at<f32>(216) = (f64)(s32)(t->at<s16>(272));
              v13 = t->at<s16>(274) ^ 0x80000000;
              t->at<f32>(220) = (f64)(s32)(((u32)(s64)(v13)) ^ 0x80000000);
              v11 = t->at<s16>(276) ^ 0x80000000;
              t->at<f32>(224) = (f64)(s32)(((u32)(s64)(v11)) ^ 0x80000000);
              unit_matrix(P(&t->at<u8>(88)));
              v8 = t->at<s16>(272) ^ 0x80000000;
              trans_matrix( (f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(274))), (f32)((f64)(s32)(t->at<s16>(276))), P(&t->at<u8>(88)));
              mul_matrix(P(t->at<u32>(184)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
              unit_vector3d(P(&t->at<u8>(216)));
              rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(&t->at<u8>(88)));
              v19 = t->at<s16>(278) ^ 0x80000000;
              make_eparts( 579, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v19)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(88)), nullptr, P(t->at<u32>(200)), P(t));
              break;
            case 1556:
              t->at<f32>(216) = (f64)(s32)(t->at<s16>(272));
              v18 = t->at<s16>(274) ^ 0x80000000;
              t->at<f32>(220) = (f64)(s32)(((u32)(s64)(v18)) ^ 0x80000000);
              v17 = t->at<s16>(276) ^ 0x80000000;
              t->at<f32>(224) = (f64)(s32)(((u32)(s64)(v17)) ^ 0x80000000);
              unit_matrix(P(&t->at<u8>(88)));
              v16 = t->at<s16>(272) ^ 0x80000000;
              trans_matrix( (f32)((f64)(s32)(((u32)(s64)(v16)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(274))), (f32)((f64)(s32)(t->at<s16>(276))), P(&t->at<u8>(88)));
              mul_matrix(P(t->at<u32>(184)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
              unit_vector3d(P(&t->at<u8>(216)));
              rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(&t->at<u8>(88)));
              v9 = t->at<s16>(278) ^ 0x80000000;
              make_eparts( 579, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(88)), nullptr, P(t->at<u32>(200)), P(t));
              v20 = t->at<s16>(278) ^ 0x80000000;
              make_eparts( 580, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v20)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), nullptr, nullptr, nullptr, P(t));
              v21 = t->at<s16>(278) ^ 0x80000000;
              make_eparts( 1556, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v21)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(88)), nullptr, nullptr, P(t));
              break;
          }
        }
        else
        {
          unit_matrix(P(&t->at<u8>(88)));
          v6 = t->at<s16>(272) ^ 0x80000000;
          trans_matrix( (f32)((f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(274))), (f32)((f64)(s32)(t->at<s16>(276))), P(&t->at<u8>(88)));
          mul_matrix(P(t->at<u32>(184)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
          v14 = t->at<s16>(278) ^ 0x80000000;
          make_eparts( t->at<u16>(270), 0.0f, 0.0f, 0.0f, (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v14)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(88)), nullptr, nullptr, P(t));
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

// 8015A7F0 eparts871_move__FP7task_st
void eparts871_move(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 result = 0;
    u8* v5 = nullptr;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;

  if ( !t->at<u8>(24) )
  {
    if ( t->at<u8>(25) != 1 )
      t->at<u8>(25) = 0;
    if ( t->at<u8>(26) != 1 )
      t->at<u8>(26) = 0;
    v2 = t->at<s16>(40);
    if ( v2 == 1421 && !t->at<u8>(25) )
      goto LABEL_15;
    if ( v2 >= 1422 && v2 <= 1424 && !t->at<u8>(25) )
    {
      t->at<u32>(192) = P(set_efc_loop(54, 0x80000000));
      goto LABEL_16;
    }
    if ( (v2 == 1431 || v2 == 1432) && !t->at<u8>(25) )
LABEL_15:
      t->at<u32>(192) = P(set_efc_loop(96, 0x80000000));
  }
LABEL_16:
  v3 = mem<u32>(t->at<u32>(196));
  if ( v3 == 2 )
    return kill_task(P(t));
  if ( v3 )
  {
    t->at<u8>(25) = 1;
    v5 = P((u8*)(gc<u8>(0x8036D05C)));
    if ( !t->at<u8>(26) )
    {
      t->at<u8>(26) = 1;
      t->at<u8>(24) = 0;
      t->at<u16>(268) = 0;
      t->at<u16>(292) = 0;
      t->at<u16>(316) = 0;
    }
    t->at<u32>(192) = P(set_efc_loop(0, 0x7FFFFFFFu));
  }
  else
  {
    v5 = P((u8*)(gc<u8>(0x8036CF58)));
  }
  result = t->at<s16>(40);
  switch ( t->at<u16>(40) )
  {
    case 0x58D:
    case 0x591:
    case 0x592:
    case 0x593:
      t->at<u16>(42) |= 1u;
      { mdl_type00_move(P(t), P(v5)); return; }
    case 0x58E:
      if ( !t->at<u8>(24) )
      {
        v6 = 0.005f;
        t->at<f32>(72) = 0.005f;
        t->at<f32>(76) = v6;
      }
      { mdl_type00_move(P(t), P(v5)); return; }
    case 0x58F:
      if ( !t->at<u8>(24) )
      {
        v7 = 0.02f;
        t->at<f32>(72) = 0.001f;
        t->at<f32>(76) = v7;
      }
      { mdl_type00_move(P(t), P(v5)); return; }
    case 0x590:
      if ( !t->at<u8>(24) )
      {
        v8 = 0.02f;
        t->at<f32>(72) = -0.001f;
        t->at<f32>(76) = v8;
      }
      { mdl_type00_move(P(t), P(v5)); return; }
    case 0x594:
    case 0x595:
      if ( !t->at<u8>(24) )
      {
        v9 = 0.0f;
        v10 = 300.0f;
        t->at<f32>(488) = 0.0f;
        v11 = 1.0f;
        t->at<f32>(484) = v10;
        t->at<f32>(480) = v9;
        t->at<f32>(476) = v9;
        t->at<f32>(472) = v11;
        t->at<f32>(468) = v9;
      }
      { mdl_type05_move(P(t), P(v5)); return; }
    case 0x596:
    case 0x597:
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 1.0f;
        t->at<u32>(480) = -1;
        t->at<u32>(476) = 255;
        t->at<u32>(472) = 255;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 20;
      }
      goto LABEL_43;
    case 0x598:
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 1.0f;
        t->at<u32>(480) = 13172735;
        t->at<u32>(476) = 255;
        t->at<u32>(472) = 255;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 20;
      }
LABEL_43:
      result = sp3d_type01_move(P(t), P(v5));
      break;
    case 0x599:
      result = mdl_type01_move(P(t), P(v5));
      break;
    default:
      return;
  }
  return;
}

// 8015AAF8 effect184_move__FP7task_st
void effect184_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32* v7 = nullptr;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x8036C858))), P(&t->at<u8>(260)));
      t->at<u8>(28) = 0;
      t->at<u32>(36) = 0;
      t->at<u8>(25) = 0;
      ++t->at<u8>(24);
      if ( (t->at<u16>(42) & 0x40) != 0 )
      {
        t->at<u32>(332) = 0;
        t->at<u32>(196) = P(&t->at<u8>(332));
      }
    }
    do
    {
      if ( (t->at<u16>(42) & 0x40) != 0 )
      {
        v3 = t->at<s16>(204);
        if ( !t->at<u16>(204) )
          v3 = 1;
        if ( mem<s32>(t->at<u32>(196)) <= 0 )
        {
          v5 = 96 * v3 + 90;
          v4 = t->at<u32>(36) + 1;
          t->at<u32>(36) = P(v4);
          if ( v4 > v5 )
            mem<u32>(t->at<u32>(196)) = 1;
        }
        else if ( t->at<s32>(36) > 200 )
        {
          return kill_task(P(t));
        }
      }
      else
      {
        v6 = t->at<u32>(36);
        if ( v6 > 200 )
          return kill_task(P(t));
        if ( mem<u32>(t->at<u32>(196)) == 1 )
          t->at<u32>(36) = P(v6 + 1);
      }
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( !t->at<u16>(282) )
        {
          v11 = t->at<s16>(278) ^ 0x80000000;
          v9 = t->at<s16>(274) ^ 0x80000000;
          v8 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( result, (f32)((f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)) + t->at<f32>(44)), (f32)((f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)) + t->at<f32>(48)), (f32)((f32)((f64)(s32)(t->at<s16>(276))) + t->at<f32>(52)), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v11)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(270) = -1;
      }
    }
    while ( t->at<u16>(264) );
    v7 = P(t->at<u32>(196));
    if ( mem<s32>(v7) == 1 )
    {
      if ( !t->at<u8>(25) )
      {
        v10 = t->at<s16>(274) ^ 0x80000000;
        make_eparts( 1433, (f32)((f32)((f64)(s32)(t->at<s16>(272))) + t->at<f32>(44)), (f32)((f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)) + t->at<f32>(48)), (f32)((f32)((f64)(s32)(t->at<s16>(276))) + t->at<f32>(52)), (f32)((f32)((f32)((f64)(s32)(t->at<s16>(278))) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), P(v7), P(t->at<u32>(200)), P(t));
        ++t->at<u8>(25);
      }
    }
    else if ( mem<s32>(v7) == 2 )
    {
      ++t->at<u8>(28);
      if ( (s8)t->at<u8>(28) > 5 )
        return kill_task(P(t));
    }
  }
  return;
}

// 8015ADFC eparts884_move__FP7task_st
void eparts884_move(task_st* t) {
    u8* v2 = nullptr;
    s32 result = 0;

  if ( !t->at<u8>(24) )
  {
    if ( t->at<u8>(25) != 1 )
      t->at<u8>(25) = 0;
    if ( t->at<u8>(26) != 1 )
      t->at<u8>(26) = 0;
    t->at<u32>(192) = P(set_efc_loop(180, 0x80000000));
  }
  if ( mem<u32>(t->at<u32>(196)) == 1 )
  {
    t->at<u8>(25) = 1;
    v2 = P((u8*)(gc<u8>(0x8036D5F0)));
    if ( !t->at<u8>(26) )
    {
      t->at<u8>(26) = 1;
      t->at<u8>(24) = 0;
      t->at<u16>(268) = 0;
      t->at<u16>(292) = 0;
      t->at<u16>(316) = 0;
    }
    t->at<u32>(192) = P(set_efc_loop(0, 0x7FFFFFFFu));
  }
  else
  {
    v2 = P((u8*)(gc<u8>(0x8036D550)));
  }
  result = t->at<s16>(40);
  switch ( t->at<u16>(40) )
  {
    case 0x59A:
      if ( !t->at<u8>(25) )
        t->at<f32>(76) = -0.03f;
      { mdl_type00_move(P(t), P(v2)); return; }
    case 0x59B:
      if ( t->at<u8>(25) || t->at<s16>(268) >= 180 )
        t->at<f32>(76) = 0.01f;
      else
        t->at<f32>(76) = 0.02f;
      { mdl_type00_move(P(t), P(v2)); return; }
    case 0x59C:
      if ( t->at<u8>(25) || t->at<s16>(268) >= 180 )
        t->at<f32>(76) = 0.015f;
      else
        t->at<f32>(76) = 0.03f;
      { mdl_type00_move(P(t), P(v2)); return; }
    case 0x59D:
    case 0x59E:
      if ( !t->at<u8>(25) )
        t->at<f32>(76) = 0.05f;
      { mdl_type00_move(P(t), P(v2)); return; }
    case 0x59F:
      { mdl_type00_move(P(t), P(v2)); return; }
    case 0x5A0:
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 1.0f;
        t->at<u32>(480) = -1;
        t->at<u32>(476) = 255;
        t->at<u32>(472) = 255;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 20;
      }
      goto LABEL_32;
    case 0x5A1:
      if ( !t->at<u8>(24) )
      {
        t->at<f32>(488) = 1.0f;
        t->at<u32>(480) = -6946561;
        t->at<u32>(476) = 255;
        t->at<u32>(472) = 255;
        t->at<u32>(468) = 255;
        t->at<u32>(484) = 20;
      }
LABEL_32:
      result = sp3d_type01_move(P(t), P(v2));
      break;
    default:
      return;
  }
  return;
}

// 8015B05C effect185_move__FP7task_st
void effect185_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    f64 v7 = 0;

  result = (s32)&g_frameCount;
  if ( !g_pauseCount )
  {
    if ( !t->at<u8>(24) )
    {
      set_seq3(P((gc<u8>(0x8036D120))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
      if ( (t->at<u16>(42) & 0x40) != 0 )
      {
        t->at<u32>(332) = 0;
        t->at<u32>(196) = P(&t->at<u8>(332));
      }
    }
    do
    {
      if ( (t->at<u16>(42) & 0x40) != 0 )
      {
        v3 = t->at<s16>(204);
        if ( !t->at<u16>(204) )
          v3 = 1;
        if ( mem<s32>(t->at<u32>(196)) <= 0 )
        {
          v5 = 180 * v3 + 180;
          v4 = t->at<u32>(36) + 1;
          t->at<u32>(36) = P(v4);
          if ( v4 > v5 )
            mem<u32>(t->at<u32>(196)) = 1;
        }
        else if ( t->at<s32>(36) > 190 )
        {
          return kill_task(P(t));
        }
      }
      else
      {
        v6 = t->at<u32>(36);
        if ( v6 > 190 )
          return kill_task(P(t));
        if ( mem<u32>(t->at<u32>(196)) == 1 )
          t->at<u32>(36) = P(v6 + 1);
      }
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( !t->at<u16>(282) )
        {
          v7 = t->at<s16>(272) ^ 0x80000000;
          make_eparts( result, (f32)((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(274))), (f32)((f64)(s32)(t->at<s16>(276))), (f32)((f32)((f32)((f64)(s32)(t->at<s16>(278))) / 100.0f) * t->at<f32>(56)), P(t->at<u32>(184)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
        }
        t->at<u16>(270) = -1;
      }
    }
    while ( t->at<u16>(264) );
  }
  return;
}

// 8015B240 effect187_move__FP7task_st
void effect187_move(task_st* t) {
    s32 result = 0;
    u32* v3 = nullptr;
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
      set_seq3(P((gc<u8>(0x8036D6B0))), P(&t->at<u8>(260)));
      ++t->at<u8>(24);
    }
    while ( !t->at<u16>(266) )
    {
      do_seq3(P(&t->at<u8>(260)));
      result = t->at<s16>(270);
      if ( (result & 0x8000u) == 0 )
      {
        if ( result == 1556 )
        {
          t->at<f32>(216) = (f64)(s32)(t->at<s16>(272));
          v5 = t->at<s16>(274) ^ 0x80000000;
          t->at<f32>(220) = (f64)(s32)(((u32)(s64)(v5)) ^ 0x80000000);
          v6 = t->at<s16>(276) ^ 0x80000000;
          t->at<f32>(224) = (f64)(s32)(((u32)(s64)(v6)) ^ 0x80000000);
          unit_matrix(P(&t->at<u8>(88)));
          if ( t->at<u16>(282) == 1 )
            rot_y_matrix(-3358, P(&t->at<u8>(88)));
          else
            rot_y_matrix(3358, P(&t->at<u8>(88)));
          v7 = t->at<s16>(272) ^ 0x80000000;
          trans_matrix( (f32)((f64)(s32)(((u32)(s64)(v7)) ^ 0x80000000)), (f32)((f64)(s32)(t->at<s16>(274))), (f32)((f64)(s32)(t->at<s16>(276))), P(&t->at<u8>(88)));
          mul_matrix(P(t->at<u32>(184)), P(&t->at<u8>(88)), P(&t->at<u8>(88)));
          unit_vector3d(P(&t->at<u8>(216)));
          rot_trans_vect(P(&t->at<u8>(216)), P(&t->at<u8>(216)), P(&t->at<u8>(88)));
          v8 = t->at<s16>(278) ^ 0x80000000;
          make_eparts( 579, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(88)), nullptr, P(t->at<u32>(200)), P(t));
          v9 = t->at<s16>(278) ^ 0x80000000;
          make_eparts( 580, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), nullptr, nullptr, nullptr, P(t));
          v10 = t->at<s16>(278) ^ 0x80000000;
          make_eparts( 1556, t->at<f32>(216), t->at<f32>(220), t->at<f32>(224), (f32)((f32)((f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)) / 100.0f) * t->at<f32>(56)), P(&t->at<u8>(88)), nullptr, nullptr, P(t));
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

// 8015B50C eparts892_move__FP7task_st
void eparts892_move(task_st* t) {
    u8* v1 = nullptr;
    s32 result = 0;
    s32 v4 = 0;
    s32 v5 = 0;

  if ( !t->at<u8>(25) )
  {
    if ( g_dispMode >= 2 )
      t->at<u16>(42) |= 0x80u;
    t->at<u16>(206) = P(t->at<u32>(200));
    t->at<u32>(192) = P(set_efc_loop(0, 0x80000000));
    ++t->at<u8>(25);
  }
  result = t->at<u32>(196);
  v4 = mem<u32>(result);
  if ( mem<u32>(result) == 2 )
    return kill_task(P(t));
  if ( mem<s32>(result) >= 2 )
  {
    if ( v4 < 4 )
    {
      t->at<u16>(210) += 5;
      if ( t->at<s16>(210) > 100 )
        t->at<u16>(210) = 100;
    }
  }
  else
  {
    if ( !v4 )
      return;
    if ( v4 >= 0 )
      t->at<u16>(210) = 0;
  }
  result = t->at<s16>(206);
  if ( (u16)result )
  {
    if ( result == 1 )
    {
      v1 = P((u8*)(gc<u8>(0x8036DE5C)));
    }
    else if ( result == 2 )
    {
      v1 = P((u8*)(gc<u8>(0x8036DE98)));
    }
  }
  else
  {
    v1 = P((u8*)(gc<u8>(0x8036DE20)));
  }
  v5 = t->at<s16>(40);
  if ( v5 < 1445 && v5 >= 1442 )
    { mdl_type00_move(P(t), P(v1)); return; }
  return;
}

// 8015B65C effect188_move__FP7task_st
void effect188_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 i = 0;

  v3 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount || g_dispMode >= 2 )
  {
    v4 = (s8)t->at<u8>(24);
    if ( v4 == 10 )
    {
      return kill_task(P(t));
    }
    else
    {
      if ( v4 < 10 && !t->at<u8>(24) )
      {
        v5 = t->at<s16>(40);
        switch ( v5 )
        {
          case 188:
            t->at<u16>(206) = 0;
            break;
          case 189:
            t->at<u16>(206) = 1;
            break;
          case 190:
            t->at<u16>(206) = 2;
            break;
        }
        for ( i = 0; i < 3; ++i )
          make_eparts( i + 1442, 0.0f, 0.0f, 0.0f, 1.0f, P(&t->at<u8>(228)), P(t->at<u32>(196)), P((void *)t->at<s16>(206)), P(t));
        ++t->at<u8>(24);
      }
      t->at<u32>(216) = P(mem<s16>(gc<u8>(0x8036DED4)));
      t->at<u32>(220) = P(mem<s16>(gc<u8>(0x8036DED6)));
      t->at<u32>(224) = P(mem<s16>(gc<u8>(0x8036DED8)));
      mul_matrix( P(t->at<u32>(184)), P((u8*)(mem<u32>(v3 + 48) + 48 * t->at<u32>(216) + 792)), P(&t->at<u8>(136)));
      mul_matrix(P(&t->at<u8>(136)), P((u8*)(mem<u32>(v3 + 52) + 792)), P(&t->at<u8>(136)));
      mul_matrix( P(&t->at<u8>(136)), P((u8*)(mem<u32>(v3 + 4 * t->at<u32>(220) + 52) + 48 * t->at<u32>(224) + 792)), P(&t->at<u8>(228)));
      result = t->at<u32>(196);
      if ( mem<u32>(result) == 2 )
        t->at<u8>(24) = 10;
    }
  }
  return;
}

// 8015B804 eparts895_move__FP7task_st
void eparts895_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;

  if ( !t->at<u8>(25) )
  {
    if ( g_dispMode >= 2 )
      t->at<u16>(42) |= 0x80u;
    t->at<u32>(192) = P(set_efc_loop(0, 0x80000000));
    ++t->at<u8>(25);
  }
  result = t->at<u32>(196);
  v3 = mem<u32>(result);
  if ( mem<u32>(result) == 2 )
    return kill_task(P(t));
  if ( mem<s32>(result) >= 2 )
  {
    if ( v3 < 4 )
    {
      result = t->at<s16>(210);
      t->at<u16>(210) = P(result + 5);
      if ( t->at<s16>(210) > 100 )
        t->at<u16>(210) = 100;
    }
  }
  else
  {
    if ( !v3 )
      return;
    if ( v3 >= 0 )
      t->at<u16>(210) = 0;
  }
  v4 = t->at<s16>(40);
  if ( v4 < 1447 && v4 >= 1445 )
    { mdl_type00_move(P(t), P((gc<u8>(0x8036E068)))); return; }
  return;
}

// 8015B908 effect191_move__FP7task_st
void effect191_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 i = 0;

  v3 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount || g_dispMode >= 2 )
  {
    v4 = (s8)t->at<u8>(24);
    if ( v4 == 10 )
    {
      return kill_task(P(t));
    }
    else
    {
      if ( v4 < 10 && !t->at<u8>(24) )
      {
        for ( i = 0; i < 2; ++i )
          make_eparts( i + 1445, 0.0f, 0.0f, 0.0f, 1.0f, P(&t->at<u8>(228)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
        ++t->at<u8>(24);
      }
      t->at<u32>(216) = P(mem<s16>(gc<u8>(0x8036E090)));
      t->at<u32>(220) = P(mem<s16>(gc<u8>(0x8036E092)));
      t->at<u32>(224) = P(mem<s16>(gc<u8>(0x8036E094)));
      mul_matrix( P(t->at<u32>(184)), P((u8*)(mem<u32>(v3 + 48) + 48 * t->at<u32>(216) + 792)), P(&t->at<u8>(136)));
      mul_matrix(P(&t->at<u8>(136)), P((u8*)(mem<u32>(v3 + 52) + 792)), P(&t->at<u8>(136)));
      mul_matrix( P(&t->at<u8>(136)), P((u8*)(mem<u32>(v3 + 4 * t->at<u32>(220) + 52) + 48 * t->at<u32>(224) + 792)), P(&t->at<u8>(228)));
      result = t->at<u32>(196);
      if ( mem<u32>(result) == 2 )
        t->at<u8>(24) = 10;
    }
  }
  return;
}

// 8015BA74 eparts897_move__FP7task_st
void eparts897_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;

  if ( !t->at<u8>(25) )
  {
    if ( g_dispMode >= 2 )
      t->at<u16>(42) |= 0x80u;
    t->at<u32>(192) = P(set_efc_loop(0, 0x80000000));
    ++t->at<u8>(25);
  }
  result = t->at<u32>(196);
  v3 = mem<u32>(result);
  if ( mem<u32>(result) == 2 )
    return kill_task(P(t));
  if ( mem<s32>(result) >= 2 )
  {
    if ( v3 < 4 )
    {
      result = t->at<s16>(210);
      t->at<u16>(210) = P(result + 5);
      if ( t->at<s16>(210) > 100 )
        t->at<u16>(210) = 100;
    }
  }
  else
  {
    if ( !v3 )
      return;
    if ( v3 >= 0 )
      t->at<u16>(210) = 0;
  }
  v4 = t->at<s16>(40);
  if ( v4 == 1448 )
  {
    if ( !t->at<u8>(24) )
    {
      v6 = 0.01f;
      t->at<f32>(72) = 0.006f;
      t->at<f32>(76) = v6;
    }
    { mdl_type00_move(P(t), P((gc<u8>(0x8036E2E8)))); return; }
  }
  if ( v4 >= 1448 )
  {
    if ( v4 >= 1450 )
      return;
    { mdl_type00_move(P(t), P((gc<u8>(0x8036E2E8)))); return; }
  }
  if ( v4 >= 1447 )
  {
    if ( !t->at<u8>(24) )
    {
      v5 = 0.005f;
      t->at<f32>(72) = -0.004f;
      t->at<f32>(76) = v5;
    }
    { mdl_type00_move(P(t), P((gc<u8>(0x8036E2E8)))); return; }
  }
  return;
}

// 8015BBE4 effect192_move__FP7task_st
void effect192_move(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 i = 0;

  v3 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount || g_dispMode >= 2 )
  {
    v4 = (s8)t->at<u8>(24);
    if ( v4 == 10 )
    {
      return kill_task(P(t));
    }
    else
    {
      if ( v4 < 10 && !t->at<u8>(24) )
      {
        for ( i = 0; i < 3; ++i )
          make_eparts( i + 1447, 0.0f, 0.0f, 0.0f, 1.0f, P(&t->at<u8>(228)), P(t->at<u32>(196)), P(t->at<u32>(200)), P(t));
        ++t->at<u8>(24);
      }
      t->at<u32>(216) = P(mem<s16>(gc<u8>(0x8036E324)));
      t->at<u32>(220) = P(mem<s16>(gc<u8>(0x8036E326)));
      t->at<u32>(224) = P(mem<s16>(gc<u8>(0x8036E328)));
      mul_matrix( P(t->at<u32>(184)), P((u8*)(mem<u32>(v3 + 48) + 48 * t->at<u32>(216) + 792)), P(&t->at<u8>(136)));
      mul_matrix(P(&t->at<u8>(136)), P((u8*)(mem<u32>(v3 + 52) + 792)), P(&t->at<u8>(136)));
      mul_matrix( P(&t->at<u8>(136)), P((u8*)(mem<u32>(v3 + 4 * t->at<u32>(220) + 52) + 48 * t->at<u32>(224) + 792)), P(&t->at<u8>(228)));
      result = t->at<u32>(196);
      if ( mem<u32>(result) == 2 )
        t->at<u8>(24) = 10;
    }
  }
  return;
}

// 8015BD50 eparts900_move__FP7task_st
void eparts900_move(task_st* t) {
    f64 v2 = 0;
    s32 i = 0;
    s32 result = 0;
    s32 v5 = 0;

  if ( !t->at<u8>(25) )
  {
    if ( g_dispMode >= 2 )
    {
      v2 = 1.5f;
      t->at<u16>(42) |= 0x80u;
      t->at<f32>(56) = v2;
    }
    t->at<u16>(206) = P(t->at<u32>(200));
    t->at<u32>(192) = P(set_efc_loop(0, 0x80000000));
    t->at<u16>(42) |= 1u;
    t->at<u16>(496) = P(get_set_no(P((u8*)(gc<u8>(0x8036E498))), t->at<u16>(40)));
    set_seq2(P(mem<u32>((u32)((gc<u8>(0x8036E498))) + 4 * (5 * t->at<s16>(496) + 2))), P(&t->at<u8>(260)));
    set_seq2(P(mem<u32>((u32)((gc<u8>(0x8036E498))) + 4 * (5 * t->at<s16>(496) + 3))), P(&t->at<u8>(284)));
    set_seq(P(mem<u32>((u32)((gc<u8>(0x8036E498))) + 4 * (5 * t->at<s16>(496) + 4))), P(&t->at<u8>(308)));
    for ( i = 0; i < 4 * t->at<s16>(206); ++i )
      do_seq(P(&t->at<u8>(308)));
    ++t->at<u8>(24);
    ++t->at<u8>(25);
  }
  result = t->at<u32>(196);
  v5 = mem<u32>(result);
  if ( mem<u32>(result) == 2 )
    return kill_task(P(t));
  if ( mem<s32>(result) >= 2 )
  {
    if ( v5 < 4 )
    {
      result = t->at<s16>(210);
      t->at<u16>(210) = P(result + 5);
      if ( t->at<s16>(210) > 100 )
        t->at<u16>(210) = 100;
    }
  }
  else
  {
    if ( !v5 )
      return;
    if ( v5 >= 0 )
      t->at<u16>(210) = 0;
  }
  if ( t->at<u16>(40) == 1450 )
    { mdl_type03_move(P(t), P((u8*)(gc<u8>(0x8036E498)))); return; }
  return;
}

// 8015BF14 effect193_move__FP7task_st
void effect193_move(task_st* t) {
    alignas(8) u8 frame_[48] = {};  // original stack layout
    f32 (&v11)[5] = *reinterpret_cast<f32 (*)[5]>(frame_ + 8);
    s32 result = 0;
    u8* v3 = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    u8* v7 = nullptr;
    u8* v8 = nullptr;
    u8* v9 = nullptr;
    s32 i = 0;

  v3 = P(&t->at<u8>(24));
  v4 = t->at<u32>(200);
  result = (s32)&g_frameCount;
  if ( !g_pauseCount || g_dispMode >= 2 )
  {
    v5 = (s8)*v3;
    if ( v5 == 10 )
    {
      return kill_task(P(t));
    }
    else
    {
      if ( v5 < 10 && !*v3 )
      {
        v6 = 0;
        v7 = P(v3);
        do
        {
          make_eparts( 1450, 0.0f, 0.0f, 0.0f, 1.0f, P(v7 + 204), P(mem<u32>(reinterpret_cast<u8*>(v3) + 172)), P((void *)v6++), P(t));
          v7 += 48;
        }
        while ( v6 < 4 );
        ++*v3;
      }
      v8 = P(v3);
      v9 = P((u8*)(gc<u8>(0x8036E4AC)));
      for ( i = 0; i < 4; ++i )
      {
        at<u32>(v3, 192) = P(mem<s16>(v9));
        at<u32>(v3, 196) = P(at<s16>(v9, 2));
        at<u32>(v3, 200) = P(at<s16>(v9, 4));
        mul_matrix( P(mem<u32>(reinterpret_cast<u8*>(v3) + 160)), P((u8*)(mem<u32>(v4 + 48) + 48 * at<u32>(v3, 192) + 792)), P(v3 + 112));
        mul_matrix(P(v3 + 112), P((u8*)(mem<u32>(v4 + 52) + 792)), P(v3 + 112));
        mul_matrix( P(v3 + 112), P((u8*)(mem<u32>(v4 + 4 * at<u32>(v3, 196) + 52) + 48 * at<u32>(v3, 200) + 792)), P(v8 + 204));
        mul_matrix( P(mem<u32>(reinterpret_cast<u8*>(v3) + 160)), P((u8*)(mem<u32>(v4 + 48) + 48 * at<u32>(v3, 192) + 3864)), P(v3 + 64));
        rot_trans_vect(P(v9 + 8), P((u8*)v11), P(v3 + 64));
        trans_matrix2(v11[0], v11[1], v11[2], P(v8 + 204));
        v8 += 48;
        v9 += 20;
      }
      result = at<u32>(v3, 172);
      if ( mem<u32>(result) == 2 )
        *v3 = 10;
    }
  }
  return;
}

// 8015C0DC eparts901_move__FP7task_st
void eparts901_move(task_st* t) {
    u32 a1 = reinterpret_cast<u32>(t);
  switch ( mem<u16>(a1 + 40) )
  {
    case 0x5AB:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = 0.05f;
      goto LABEL_16;
    case 0x5AC:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = 0.07f;
      goto LABEL_16;
    case 0x5AD:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = -0.07f;
      goto LABEL_16;
    case 0x5AE:
    case 0x5B1:
    case 0x5B2:
    case 0x5B3:
      { mdl_type02_move(P(a1), P((gc<u8>(0x8036EEB0)))); return; }
    case 0x5AF:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = 0.02f;
      goto LABEL_16;
    case 0x5B0:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = 0.03f;
LABEL_16:
      a1 = P((u32)mdl_type00_move(P(a1), P((gc<u8>(0x8036EEB0)))));
      break;
    default:
      return;
  }
  return;
}

// 8015C1E0 effect194_move__FP7task_st
void effect194_move(task_st* t) {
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
      set_seq3(P((gc<u8>(0x8036E500))), P(&t->at<u8>(260)));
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
        v3 = t->at<s16>(282);
        if ( (u16)v3 )
        {
          if ( v3 == 32 )
            result = b_set_camera_vibration(result, t->at<u16>(272), t->at<u16>(274));
        }
        else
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

// 8015C354 eparts910_move__FP7task_st
void eparts910_move(task_st* t) {
    u32 a1 = reinterpret_cast<u32>(t);
  switch ( mem<u16>(a1 + 40) )
  {
    case 0x5B4:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = 0.05f;
      goto LABEL_16;
    case 0x5B5:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = 0.07f;
      goto LABEL_16;
    case 0x5B6:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = -0.07f;
      goto LABEL_16;
    case 0x5B7:
    case 0x5BB:
    case 0x5BC:
    case 0x5BD:
      { mdl_type02_move(P(a1), P((gc<u8>(0x8036F9C8)))); return; }
    case 0x5B8:
      { mdl_type01_move(P(a1), P((gc<u8>(0x8036F9C8)))); return; }
    case 0x5B9:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = 0.02f;
      goto LABEL_16;
    case 0x5BA:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = 0.03f;
LABEL_16:
      a1 = P((u32)mdl_type00_move(P(a1), P((gc<u8>(0x8036F9C8)))));
      break;
    default:
      return;
  }
  return;
}

// 8015C468 effect195_move__FP7task_st
void effect195_move(task_st* t) {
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
      set_seq3(P((gc<u8>(0x8036EF88))), P(&t->at<u8>(260)));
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
        v3 = t->at<s16>(282);
        if ( (u16)v3 )
        {
          if ( v3 == 32 )
            result = b_set_camera_vibration(result, t->at<u16>(272), t->at<u16>(274));
        }
        else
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

// 8015C5DC eparts920_move__FP7task_st
void eparts920_move(task_st* t) {
    u32 a1 = reinterpret_cast<u32>(t);
  switch ( mem<u16>(a1 + 40) )
  {
    case 0x5BE:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = 0.05f;
      goto LABEL_16;
    case 0x5BF:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = 0.07f;
      goto LABEL_16;
    case 0x5C0:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = -0.07f;
      goto LABEL_16;
    case 0x5C1:
    case 0x5C5:
    case 0x5C6:
      { mdl_type02_move(P(a1), P((gc<u8>(0x80370398)))); return; }
    case 0x5C2:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = 0.02f;
      goto LABEL_16;
    case 0x5C3:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = 0.03f;
LABEL_16:
      a1 = P((u32)mdl_type00_move(P(a1), P((gc<u8>(0x80370398)))));
      break;
    case 0x5C4:
      a1 = P((u32)mdl_type01_move(P(a1), P((gc<u8>(0x80370398)))));
      break;
    default:
      return;
  }
  return;
}

// 8015C6F0 effect196_move__FP7task_st
void effect196_move(task_st* t) {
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
      set_seq3(P((gc<u8>(0x8036FAB8))), P(&t->at<u8>(260)));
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
        v3 = t->at<s16>(282);
        if ( (u16)v3 )
        {
          if ( v3 == 32 )
            result = b_set_camera_vibration(result, t->at<u16>(272), t->at<u16>(274));
        }
        else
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

// 8015C864 eparts929_move__FP7task_st
void eparts929_move(task_st* t) {
    s32 v1 = 0;

  v1 = t->at<s16>(40);
  if ( v1 == 1482 )
    { mdl_type02_move(P(t), P((gc<u8>(0x80370C90)))); return; }
  if ( v1 >= 1482 )
  {
    if ( v1 < 1487 )
    {
      if ( v1 >= 1485 )
        { sp3d_type03_move(P(t), P((gc<u8>(0x80370C90)))); return; }
      else
        { mdl_type03_move(P(t), P((gc<u8>(0x80370C90)))); return; }
    }
  }
  else
  {
    if ( v1 == 1480 )
    {
      if ( !t->at<u8>(24) )
        t->at<f32>(76) = 0.07f;
    }
    else if ( v1 >= 1480 )
    {
      if ( !t->at<u8>(24) )
        t->at<f32>(76) = -0.07f;
    }
    else
    {
      if ( v1 < 1479 )
        return;
      if ( !t->at<u8>(24) )
        t->at<f32>(76) = 0.05f;
    }
    { mdl_type00_move(P(t), P((gc<u8>(0x80370C90)))); return; }
  }
  return;
}

// 8015C954 effect197_move__FP7task_st
void effect197_move(task_st* t) {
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
      set_seq3(P((gc<u8>(0x80370470))), P(&t->at<u8>(260)));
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
        v3 = t->at<s16>(282);
        if ( (u16)v3 )
        {
          if ( v3 == 16 )
          {
            Se_On(0, t->at<s16>(270), 0);
          }
          else if ( v3 == 32 )
          {
            result = b_set_camera_vibration(result, t->at<u16>(272), t->at<u16>(274));
          }
        }
        else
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

// 8015CAE4 eparts937_move__FP7task_st
void eparts937_move(task_st* t) {
    s32 v1 = 0;

  v1 = t->at<s16>(40);
  if ( v1 == 1490 )
    { mdl_type02_move(P(t), P((gc<u8>(0x803716F0)))); return; }
  if ( v1 >= 1490 )
  {
    if ( v1 < 1496 )
    {
      if ( v1 >= 1494 )
        { sp3d_type03_move(P(t), P((gc<u8>(0x803716F0)))); return; }
      else
        { mdl_type03_move(P(t), P((gc<u8>(0x803716F0)))); return; }
    }
  }
  else
  {
    if ( v1 == 1488 )
    {
      if ( !t->at<u8>(24) )
        t->at<f32>(76) = 0.07f;
    }
    else if ( v1 >= 1488 )
    {
      if ( !t->at<u8>(24) )
        t->at<f32>(76) = -0.07f;
    }
    else
    {
      if ( v1 < 1487 )
        return;
      if ( !t->at<u8>(24) )
        t->at<f32>(76) = 0.05f;
    }
    { mdl_type00_move(P(t), P((gc<u8>(0x803716F0)))); return; }
  }
  return;
}

// 8015CBD4 effect198_move__FP7task_st
void effect198_move(task_st* t) {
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
      set_seq3(P((gc<u8>(0x80370D30))), P(&t->at<u8>(260)));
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
        v3 = t->at<s16>(282);
        if ( (u16)v3 )
        {
          if ( v3 == 32 )
            result = b_set_camera_vibration(result, t->at<u16>(272), t->at<u16>(274));
        }
        else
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

// 8015CD48 eparts946_move__FP7task_st
void eparts946_move(task_st* t) {
    u32 a1 = reinterpret_cast<u32>(t);
  switch ( mem<u16>(a1 + 40) )
  {
    case 0x5D8:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = 0.05f;
      goto LABEL_13;
    case 0x5D9:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = 0.07f;
      goto LABEL_13;
    case 0x5DA:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = -0.07f;
      goto LABEL_13;
    case 0x5DB:
      { mdl_type02_move(P(a1), P((gc<u8>(0x803724C8)))); return; }
    case 0x5DC:
    case 0x5DD:
    case 0x5DF:
    case 0x5E0:
    case 0x5E1:
      { mdl_type03_move(P(a1), P((gc<u8>(0x803724C8)))); return; }
    case 0x5DE:
      if ( !mem<u8>(a1 + 24) )
        mem<f32>(a1 + 76) = -0.08f;
LABEL_13:
      a1 = P((u32)mdl_type00_move(P(a1), P((gc<u8>(0x803724C8)))));
      break;
    case 0x5E2:
    case 0x5E3:
      a1 = P((u32)sp3d_type03_move(P(a1), P((gc<u8>(0x803724C8)))));
      break;
    default:
      return;
  }
  return;
}

// 8015CE48 effect199_move__FP7task_st
void effect199_move(task_st* t) {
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
      set_seq3(P((gc<u8>(0x803717A8))), P(&t->at<u8>(260)));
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
        v3 = t->at<s16>(282);
        if ( (u16)v3 )
        {
          if ( v3 == 32 )
            result = b_set_camera_vibration(result, t->at<u16>(272), t->at<u16>(274));
        }
        else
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
