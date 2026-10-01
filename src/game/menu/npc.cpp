// npc.o: draft translation, see work/tools/dec2cpp.py.
#include "game/menu/menu.h"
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

// 800568DC disp_turuhasi__FP9NPC0_WORK
s32 disp_turuhasi(u8* a1) {
    alignas(8) u8 frame_[48] = {};  // original stack layout
    f32 (&v34)[5] = *reinterpret_cast<f32 (*)[5]>(frame_ + 8);
    u64 v2 = 0;
    u64 v3 = 0;
    u64 v4 = 0;
    u64 v6 = 0;
    u64 v7 = 0;
    u64 v8 = 0;
    u64 v9 = 0;
    u64 v10 = 0;
    u64 v11 = 0;
    u64 v12 = 0;
    u64 v14 = 0;
    u64 v15 = 0;
    u64 v16 = 0;
    u64 v17 = 0;
    u64 v18 = 0;
    u64 v19 = 0;
    u64 v21 = 0;
    u64 v22 = 0;
    u64 v23 = 0;
    u64 v24 = 0;
    u64 v25 = 0;
    s32 v26 = 0;
    u32 v27 = 0;
    u32 v28 = 0;
    u64 v29 = 0;
    u64 v30 = 0;
    u64 v31 = 0;
    u64 v32 = 0;

  v34[0] = at<f32>(a1, 44);
  v34[1] = at<f32>(a1, 48);
  v34[2] = at<f32>(a1, 52);
  v2 = name2id("f96t");
  v3 = v2;
  v4 = name2id("f92");
  v6 = name2id(P(mem<u32>(a1 + 28)));
  if ( v6 == v4 )
  {
    if ( check_flag(981) )
    {
      if ( at<u16>(a1, 126) != 3 )
      {
        Se_On(0, 104, 0);
        at<u16>(a1, 126) = 3;
      }
      v7 = name2id("f92t");
      v3 = v7;
    }
    else if ( check_flag(982) )
    {
      v8 = name2id("f94t");
      v3 = v8;
    }
    else if ( check_flag(983) )
    {
      v9 = name2id("f95t");
      v3 = v9;
    }
    else if ( check_flag(984) )
    {
      v10 = name2id("f93t");
      v3 = v10;
    }
    disp_eob( P(a1 + 72), P((u8*)(at<u32>(a1, 24) + 3864)), v3, at<u32>(a1, 120), 17, 13);
    if ( !*a1 && at<u16>(a1, 126) == 3 )
    {
      v11 = set_hidword(v11, P(at<u32>(a1, 24)));
      if ( mem<u16>((u32)((u64)(v11) >> 32) + 12) == 37 )
        Se_On(0, 510, P(v34));
    }
    return (u32)((u64)(v11) >> 32);
  }
  v12 = name2id("f93");
  v14 = name2id(P(mem<u32>(a1 + 28)));
  if ( v14 == v12 )
  {
    if ( check_flag(986) )
    {
      if ( at<u16>(a1, 126) != 3 )
      {
        Se_On(0, 104, 0);
        at<u16>(a1, 126) = 3;
      }
      v15 = name2id("f93t");
      v3 = v15;
    }
    else if ( check_flag(988) )
    {
      v16 = name2id("f94t");
      v3 = v16;
    }
    else if ( check_flag(989) )
    {
      v17 = name2id("f95t");
      v3 = v17;
    }
    else if ( check_flag(987) )
    {
      v18 = name2id("f92t");
      v3 = v18;
    }
    disp_eob( P(a1 + 72), P((u8*)(at<u32>(a1, 24) + 3864)), v3, at<u32>(a1, 120), 17, 13);
    if ( !*a1 && at<u16>(a1, 126) == 3 )
    {
      v11 = set_hidword(v11, P(at<u32>(a1, 24)));
      if ( mem<u16>((u32)((u64)(v11) >> 32) + 12) == 37 )
        Se_On(0, 511, P(v34));
    }
    return (u32)((u64)(v11) >> 32);
  }
  v19 = name2id("f94");
  v21 = name2id(P(mem<u32>(a1 + 28)));
  if ( v21 == v19 )
  {
    if ( check_flag(991) )
    {
      if ( at<u16>(a1, 126) != 3 )
      {
        Se_On(0, 104, 0);
        at<u16>(a1, 126) = 3;
      }
      v22 = name2id("f94t");
      v3 = v22;
    }
    else if ( check_flag(992) )
    {
      v23 = name2id("f92t");
      v3 = v23;
    }
    else if ( check_flag(993) )
    {
      v24 = name2id("f95t");
      v3 = v24;
    }
    else if ( check_flag(994) )
    {
      v25 = name2id("f93t");
      v3 = v25;
    }
    disp_eob( P(a1 + 72), P((u8*)(at<u32>(a1, 24) + 3864)), v3, at<u32>(a1, 120), 17, 13);
    if ( !*a1 && at<u16>(a1, 126) == 3 )
    {
      v11 = set_hidword(v11, P(at<u32>(a1, 24)));
      if ( mem<u16>((u32)((u64)(v11) >> 32) + 12) == 37 )
LABEL_60:
        Se_On(0, 512, P(v34));
    }
  }
  else
  {
    { u64 id_ = name2id("f95"); v26 = (u32)(id_ >> 32); v27 = (u32)id_; }
    v28 = v27;
    v11 = name2id(P(mem<u32>(a1 + 28)));
    if ( v11 == ((u64)(v26) << 32 | (u32)(v28)) )
    {
      if ( check_flag(996) )
      {
        if ( at<u16>(a1, 126) != 3 )
        {
          Se_On(0, 104, 0);
          at<u16>(a1, 126) = 3;
        }
        v29 = name2id("f95t");
        v3 = v29;
      }
      else if ( check_flag(998) )
      {
        v30 = name2id("f94t");
        v3 = v30;
      }
      else if ( check_flag(997) )
      {
        v31 = name2id("f92t");
        v3 = v31;
      }
      else if ( check_flag(999) )
      {
        v32 = name2id("f93t");
        v3 = v32;
      }
      disp_eob( P(a1 + 72), P((u8*)(at<u32>(a1, 24) + 3864)), v3, at<u32>(a1, 120), 17, 13);
      if ( !*a1 && at<u16>(a1, 126) == 3 )
      {
        v11 = set_hidword(v11, P(at<u32>(a1, 24)));
        if ( mem<u16>((u32)((u64)(v11) >> 32) + 12) == 37 )
          goto LABEL_60;
      }
    }
  }
  return (u32)((u64)(v11) >> 32);
}

// 80056E0C npc_face__FP7task_st
void npc_face(task_st* t) {
    s32 v2 = 0;
    char v3 = 0;
    char v4 = 0;
    char v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    u32* v8 = nullptr;
    u32 v9 = 0;
    u32 v10 = 0;
    u32* v11 = nullptr;
    u32 i = 0;
    u64 v13 = 0;
    u64 v14 = 0;
    u8* v15 = nullptr;
    f64 v16 = 0;
    f32* v17 = nullptr;
    f64 v18 = 0;
    u32 v19 = 0;
    u64 v20 = 0;
    f64 v21 = 0;
    f64 v22 = 0;
    s32 v23 = 0;
    u32* v24 = nullptr;
    u64 v26 = 0;
    s32 v27 = 0;
    u64 v28 = 0;
    f64 v29 = 0;
    u32 v30 = 0;
    s32 v31 = 0;
    u64 v32 = 0;
    f64 v33 = 0;
    u64 v34 = 0;
    f64 v35 = 0;
    u64 v36 = 0;
    u64 v37 = 0;
    s32 v38 = 0;
    u32 v39 = 0;
    u32 v40 = 0;
    s32 v41 = 0;
    u64 v42 = 0;
    s32 v43 = 0;
    u32 v44 = 0;
    u64 v45 = 0;
    s32 v46 = 0;
    u32 v47 = 0;
    u64 v48 = 0;
    s32 v49 = 0;
    u32 v50 = 0;
    s32 v51 = 0;
    u32 v52 = 0;
    s32 v53 = 0;
    u32 v54 = 0;
    u64 v55 = 0;
    s32 v56 = 0;
    u32 v57 = 0;
    s32 v58 = 0;
    u32 v59 = 0;
    s32 v60 = 0;
    u64 v61 = 0;
    char* str__FPce = nullptr;
    f64 v63 = 0;

  v2 = (s8)t->at<u8>(24);
  if ( v2 < 2 )
  {
    v3 = mem<u8>(t->at<u32>(312));
    if ( v3 )
    {
      v4 = v3;
      if ( v3 == -1 )
      {
        if ( v2 == 1 )
        {
          t->at<u32>(32) = 128;
          ++t->at<u8>(24);
        }
      }
      else
      {
        v5 = v3 & 0xF;
        if ( (v4 & 0xF) != 0 )
        {
          { u64 id_ = name2id(P((char*)mem<u32>(gc<u8>(0x802C3D50) + 4 * (7 * v5)))); v6 = (u32)(id_ >> 32); v7 = (u32)id_; }
          t->at<u32>(324) = P(v7);
          t->at<u32>(320) = P(v6);
          if ( (mem<u8>(t->at<u32>(312)) & 0xF) == 1 )
          {
            t->at<u32>(300) = P(g_plChr);
            t->at<u32>(336) = P(mem<u8>(t->at<u32>(312)) >> 7);
          }
          else
          {
            if ( static_cast<u16>(t->at<u32>(336) >> 16) == 1 )
            {
              v8 = P(t->at<u32>(300));
              mem<u32>(v8 + (1)) = 0;
              mem<u32>(v8) = 0;
            }
            v9 = t->at<u32>(320);
            v10 = t->at<u32>(324);
            v11 = P((char **)(gc<u8>(0x802C3D50)));
            for ( i = 0; i < 0x55; ++i )
            {
              if ( mem<u32>(v11 + (1)) )
              {
                v13 = name2id(P(mem<u32>(v11)));
                if ( v13 == ((u64)(v9) << 32 | (u32)(v10)) )
                {
                  v14 = name2id(P((char*)mem<u32>(gc<u8>(0x802C3D50) + 4 * (7 * i + 1))));
                  v15 = P((u8*)alloc_chr_info(v14));
                  goto LABEL_17;
                }
              }
              v11 += 7;
            }
            v15 = P((u8*)alloc_chr_info(((u64)(v9) << 32 | (u32)(v10))));
LABEL_17:
            t->at<u32>(300) = P(v15);
            mem<u16>(t->at<u32>(300) + 8) = P((mem<u8>(t->at<u32>(312)) >> 4) & 7);
            mem<u16>(t->at<u32>(300) + 12) = 0;
            mem<u16>(t->at<u32>(300) + 14) = 1;
            set_chr_anim(P(t->at<u32>(300)));
            t->at<u32>(336) = static_cast<u32>((t->at<u32>(336) & ~(0xFFFFu << 0)) | ((static_cast<u32>(static_cast<u16>(P(mem<u8>(t->at<u32>(312)) >> 7))) & 0xFFFFu) << 0));
            t->at<u32>(336) = static_cast<u32>((t->at<u32>(336) & ~(0xFFFFu << 16)) | ((static_cast<u32>(static_cast<u16>(1)) & 0xFFFFu) << 16));
          }
          v16 = 1400.0f;
          t->at<f32>(44) = -300.0f;
          v17 = P((f32*)(gc<u8>(0x802C3D50)));
          v18 = 1000.0f;
          v19 = 0;
          t->at<f32>(48) = v16;
          t->at<f32>(52) = v18;
          t->at<u16>(56) = -5461;
          do
          {
            v20 = name2id(P(mem<u32>(v17)));
            if ( mem<u64>(&t->at<u8>(320)) == v20 )
            {
              v21 = 65536.0f;
              t->at<f32>(48) = mem<f32>(v17 + (3));
              v22 = 360.0;
              t->at<f32>(52) = mem<f32>(v17 + (4));
              t->at<f32>(44) = mem<f32>(v17 + (5));
              t->at<u16>(56) = P((s32)((f32)((f32)v21 * mem<f32>(v17 + (6))) / v22));
            }
            ++v19;
            v17 += 7;
          }
          while ( v19 < 0x55 );
          mem<u8>(t->at<u32>(312)) = 0;
        }
        else
        {
          t->at<u32>(336) = static_cast<u32>((t->at<u32>(336) & ~(0xFFFFu << 0)) | ((static_cast<u32>(static_cast<u16>(P(v4 < 0))) & 0xFFFFu) << 0));
        }
      }
    }
  }
  g_dispMode = 0;
  if ( static_cast<u16>(t->at<u32>(336) >> 16) == 1 && !g_pauseCount )
    do_chr_anim(P(t->at<u32>(300)));
  v23 = (s8)t->at<u8>(24);
  if ( v23 == 2 )
  {
    t->at<u32>(32) -= 16;
    if ( t->at<s32>(32) <= 0 )
    {
      t->at<u32>(32) = 0;
      ++t->at<u8>(24);
    }
LABEL_40:
    unit_matrix(P(&t->at<u8>(252)));
    set_win_camera(P(&t->at<u8>(252)), 511.0f);
    v26 = name2id("fe2");
    if ( mem<u64>(&t->at<u8>(320)) != v26 && static_cast<u16>(t->at<u32>(336) >> 0) == 1 )
    {
      if ( !G<u8>(0x805ABD24) )
      {
        G<u8>(0x805ABD24) = 1;
        G<f32>(0x805ABD20) = 0.0f;
      }
      if ( !G<u8>(0x805ABD2C) )
      {
        G<u8>(0x805ABD2C) = 1;
        G<f32>(0x805ABD28) = 0.0f;
      }
      G<f32>(0x8052EF98) = 0.0f;
      G<f32>(0x8052EF9C) = 0.0f;
      G<f32>(0x8052EFA0) = 0.0f;
      v27 = 144 * t->at<u32>(32);
      G<f32>(0x8052EFA8) = 0.0f;
      G<f32>(0x8052EFAC) = G<f32>(0x805ABD20);
      G<f32>(0x8052EFB0) = 4000.0f;
      G<f32>(0x8052EFB4) = 0.0f;
      G<f32>(0x8052EFB8) = 0.0f;
      G<f32>(0x8052EFC0) = 1.0f;
      G<f32>(0x8052EFC4) = G<f32>(0x805ABD20);
      G<s32>(0x8052EFEC) = P((v27 / 255) | 0xFFFFFF00);
      G<s32>(0x8052EFD4) = P((v27 / 255) | 0xFFFFFF00);
      G<s32>(0x8052EFBC) = P((v27 / 255) | 0xFFFFFF00);
      G<s32>(0x8052EFA4) = P((v27 / 255) | 0xFFFFFF00);
      G<f32>(0x8052EFC8) = 0.0f;
      G<f32>(0x8052EFCC) = 4000.0f;
      G<f32>(0x8052EFD0) = 0.0f;
      G<f32>(0x8052EFD8) = 0.0f;
      G<f32>(0x8052EFDC) = 1.0f + G<f32>(0x805ABD20);
      G<f32>(0x8052EFE0) = 4000.0f;
      G<f32>(0x8052EFE4) = 4000.0f;
      G<f32>(0x8052EFE8) = 0.0f;
      G<f32>(0x8052EFF0) = 1.0f;
      G<f32>(0x8052EFF4) = 1.0f + G<f32>(0x805ABD20);
      unit_matrix(P(&t->at<u8>(156)));
      trans_matrix(-2500.0f, -2000.0f, 4000.0f, P(&t->at<u8>(156)));
      v28 = name2id("gnoise");
      disp_free_poly(P((u8*)&G<f32>(0x8052EF98)), 1, P(&t->at<u8>(156)), v28, 3, 8, -18);
      v29 = (f32)(G<f32>(0x805ABD20) + 0.005f);
      G<f32>(0x805ABD20) = G<f32>(0x805ABD20) + 0.005f;
      if ( v29 > 1.0f )
        G<f32>(0x805ABD20) = 0.0f;
      G<f32>(0x8052EFF8) = 0.0f;
      G<f32>(0x8052EFFC) = 0.0f;
      G<f32>(0x8052F000) = 0.0f;
      v30 = rand();
      v31 = t->at<u32>(32) * (20 * (rol32((v30 << 30) - (v30 >> 31), 2) + (v30 >> 31)) + 64);
      G<f32>(0x8052F008) = 0.0f;
      G<f32>(0x8052F00C) = G<f32>(0x805ABD28);
      G<f32>(0x8052F010) = 4000.0f;
      G<f32>(0x8052F014) = 0.0f;
      G<f32>(0x8052F018) = 0.0f;
      G<f32>(0x8052F020) = 1.0f;
      G<f32>(0x8052F024) = G<f32>(0x805ABD28);
      G<f32>(0x8052F028) = 0.0f;
      G<s32>(0x8052F04C) = P((v31 / 255) | 0xFFFFFF00);
      G<s32>(0x8052F034) = P((v31 / 255) | 0xFFFFFF00);
      G<s32>(0x8052F01C) = P((v31 / 255) | 0xFFFFFF00);
      G<s32>(0x8052F004) = P((v31 / 255) | 0xFFFFFF00);
      G<f32>(0x8052F02C) = 4000.0f;
      G<f32>(0x8052F030) = 0.0f;
      G<f32>(0x8052F038) = 0.0f;
      G<f32>(0x8052F03C) = 1.0f + G<f32>(0x805ABD28);
      G<f32>(0x8052F040) = 4000.0f;
      G<f32>(0x8052F044) = 4000.0f;
      G<f32>(0x8052F048) = 0.0f;
      G<f32>(0x8052F050) = 1.0f;
      G<f32>(0x8052F054) = 1.0f + G<f32>(0x805ABD28);
      unit_matrix(P(&t->at<u8>(204)));
      trans_matrix(-2500.0f, -2000.0f, 4000.0f, P(&t->at<u8>(204)));
      v32 = name2id("gnoise2");
      disp_free_poly(P((u8*)&G<f32>(0x8052EFF8)), 1, P(&t->at<u8>(204)), v32, 3, 8, -18);
      v33 = (f32)(G<f32>(0x805ABD28) + 0.3f);
      G<f32>(0x805ABD28) = G<f32>(0x805ABD28) + 0.3f;
      if ( v33 >= 2.0f )
        G<f32>(0x805ABD28) = 0.0f;
    }
    unit_matrix(P(&t->at<u8>(60)));
    rot_y_matrix(t->at<u16>(56), P(&t->at<u8>(60)));
    trans_matrix(t->at<f32>(44), t->at<f32>(48), t->at<f32>(52), P(&t->at<u8>(60)));
    disp_selecteob( P(&t->at<u8>(60)), P((u8*)(t->at<u32>(300) + 792)), P((u8*)(t->at<u32>(300) + 3864)), mem<u64>(&t->at<u8>(320)), P(t->at<u32>(32) | 0xFFFFFF00), -19, 13);
    if ( t->at<u8>(25) )
    {
      if ( static_cast<u16>(t->at<u32>(336) >> 0) == 1 )
        t->at<u32>(340) = 17;
    }
    else
    {
      v34 = name2id("fe2");
      if ( mem<u64>(&t->at<u8>(320)) == v34 )
      {
        v35 = 0.0f;
        t->at<u32>(340) = 16;
        make_efc(210, P(&t->at<u8>(60)), P(&t->at<u8>(340)), P(t->at<u32>(300)), 0, v35, v35, v35, 1.0f);
        ++t->at<u8>(25);
      }
      else
      {
        v36 = name2id("f28");
        if ( mem<u64>(&t->at<u8>(320)) == v36 )
        {
          t->at<u32>(340) = 16;
          G<s32>(0x8052EF0C) = P(t->at<u32>(300));
          v37 = name2id("B_RFGD01");
          G<s32>(0x8052EF10) = P(alloc_chr_info(v37));
          mem<u16>(G<s32>(0x8052EF0C) + 8) = 0;
          mem<u16>(G<s32>(0x8052EF0C) + 12) = 0;
          mem<u16>(G<s32>(0x8052EF0C) + 14) = 1;
          set_chr_anim(P((u8*)G<s32>(0x8052EF0C)));
          mem<u16>(G<s32>(0x8052EF10) + 8) = 0;
          mem<u16>(G<s32>(0x8052EF10) + 12) = 0;
          mem<u16>(G<s32>(0x8052EF10) + 14) = 1;
          set_chr_anim(P((u8*)G<s32>(0x8052EF10)));
          make_efc( 247, P(&t->at<u8>(60)), P(&t->at<u8>(340)), P(&G<u8>(0x8052EEDC)), P(t), 0.0f, 0.0f, 0.0f, 1.0f);
          ++t->at<u8>(25);
        }
      }
    }
    if ( g_stage != 6 )
      goto LABEL_92;
    { u64 id_ = name2id("f96t"); v38 = (u32)(id_ >> 32); v39 = (u32)id_; }
    v40 = v39;
    v41 = v38;
    v42 = name2id("f92");
    if ( mem<u64>(&t->at<u8>(320)) == v42 )
    {
      if ( !check_flag(981) )
      {
        if ( !check_flag(982) )
        {
          if ( !check_flag(983) )
          {
            if ( check_flag(984) )
            {
LABEL_63:
              { u64 id_ = name2id("f93t"); v43 = (u32)(id_ >> 32); v44 = (u32)id_; }
              v40 = v44;
              v41 = v43;
            }
LABEL_91:
            disp_eob( P(&t->at<u8>(60)), P((u8*)(t->at<u32>(300) + 3864)), ((u64)(v41) << 32 | (u32)(v40)), P(t->at<u32>(32) | 0xFFFFFF00), -19, 13);
            goto LABEL_92;
          }
LABEL_78:
          { u64 id_ = name2id("f95t"); v51 = (u32)(id_ >> 32); v52 = (u32)id_; }
          v40 = v52;
          v41 = v51;
          goto LABEL_91;
        }
        goto LABEL_86;
      }
    }
    else
    {
      v45 = name2id("f93");
      if ( mem<u64>(&t->at<u8>(320)) == v45 )
      {
        if ( check_flag(986) )
          goto LABEL_63;
        if ( !check_flag(988) )
        {
          if ( !check_flag(989) )
          {
            if ( check_flag(987) )
            {
              { u64 id_ = name2id("f92t"); v46 = (u32)(id_ >> 32); v47 = (u32)id_; }
              v40 = v47;
              v41 = v46;
            }
            goto LABEL_91;
          }
          goto LABEL_78;
        }
        goto LABEL_86;
      }
      v48 = name2id("f94");
      if ( mem<u64>(&t->at<u8>(320)) == v48 )
      {
        if ( check_flag(991) )
          goto LABEL_86;
        if ( !check_flag(992) )
        {
          if ( !check_flag(993) )
          {
            if ( check_flag(994) )
            {
              { u64 id_ = name2id("f93t"); v53 = (u32)(id_ >> 32); v54 = (u32)id_; }
              v40 = v54;
              v41 = v53;
            }
            goto LABEL_91;
          }
          goto LABEL_78;
        }
      }
      else
      {
        v55 = name2id("f95");
        if ( mem<u64>(&t->at<u8>(320)) != v55 )
        {
LABEL_92:
          disp_panel(0, 0, 640, 448, 0x8000u, -2, 12);
          G<f32>(0x8052F058) = -2000.0f;
          G<f32>(0x8052F05C) = -2000.0f;
          G<f32>(0x8052F0A8) = 0.0f;
          G<f32>(0x8052F090) = 0.0f;
          G<f32>(0x8052F078) = 0.0f;
          G<f32>(0x8052F060) = 0.0f;
          v60 = t->at<u32>(32);
          G<f32>(0x8052F068) = 0.0f;
          G<f32>(0x8052F06C) = 0.0f;
          G<s32>(0x8052F0AC) = P(v60 / 2);
          G<s32>(0x8052F094) = P(v60 / 2);
          G<s32>(0x8052F07C) = P(v60 / 2);
          G<s32>(0x8052F064) = P(v60 / 2);
          G<f32>(0x8052F070) = 2000.0f;
          G<f32>(0x8052F074) = -2000.0f;
          G<f32>(0x8052F080) = 40.0f;
          G<f32>(0x8052F084) = 0.0f;
          G<f32>(0x8052F088) = -2000.0f;
          G<f32>(0x8052F08C) = 2000.0f;
          G<f32>(0x8052F098) = 0.0f;
          G<f32>(0x8052F09C) = 40.0f;
          G<f32>(0x8052F0A0) = 2000.0f;
          G<f32>(0x8052F0A4) = 2000.0f;
          G<f32>(0x8052F0B0) = 40.0f;
          G<f32>(0x8052F0B4) = 40.0f;
          unit_matrix(P(&t->at<u8>(108)));
          trans_matrix(0.0f, 0.0f, 2000.0f, P(&t->at<u8>(108)));
          v61 = name2id("white");
          disp_free_poly(P((u8*)&G<f32>(0x8052F058)), 1, P(&t->at<u8>(108)), v61, 3, 6, -18);
          if ( (g_pad[1].held & 0x40) != 0 )
          {
            t->at<f32>(52) = t->at<f32>(52) - 10.0f;
          }
          else if ( (g_pad[1].held & 0x20) != 0 )
          {
            t->at<f32>(52) = t->at<f32>(52) + 10.0f;
          }
          if ( (g_pad[1].held & 8) != 0 )
          {
            t->at<f32>(48) = t->at<f32>(48) - 10.0f;
          }
          else if ( (g_pad[1].held & 4) != 0 )
          {
            t->at<f32>(48) = t->at<f32>(48) + 10.0f;
          }
          if ( (g_pad[1].held & 1) != 0 )
          {
            t->at<f32>(44) = t->at<f32>(44) - 10.0f;
          }
          else if ( (g_pad[1].held & 2) != 0 )
          {
            t->at<f32>(44) = t->at<f32>(44) + 10.0f;
          }
          if ( g_pad[1].cstickLevel )
          {
            if ( g_pad[1].cstickAngle < -8192 || g_pad[1].cstickAngle > 0x2000 )
            {
              if ( g_pad[1].cstickAngle <= -24576 || g_pad[1].cstickAngle >= 24576 )
                t->at<u16>(56) += 182;
            }
            else
            {
              t->at<u16>(56) -= 182;
            }
            if ( g_pad[1].cstickAngle >= 0x2000 && g_pad[1].cstickAngle <= 24576 )
              t->at<u16>(56) -= 182;
            if ( g_pad[1].cstickAngle <= -8192 && g_pad[1].cstickAngle >= -24576 )
              t->at<u16>(56) += 182;
          }
          v63 = t->at<s16>(56) ^ 0x80000000;
          str__FPce = P((char*)make_str( "X = %03d Y = %03d Z = %03d H = %03d S%d ", (s32)t->at<f32>(44)));
          return print_dfont(16, 192, P(str__FPce), 0xFFFFFFFF, 17, 0);
        }
        if ( check_flag(996) )
          goto LABEL_78;
        if ( check_flag(998) )
        {
LABEL_86:
          { u64 id_ = name2id("f94t"); v56 = (u32)(id_ >> 32); v57 = (u32)id_; }
          v40 = v57;
          v41 = v56;
          goto LABEL_91;
        }
        if ( !check_flag(997) )
        {
          if ( check_flag(999) )
          {
            { u64 id_ = name2id("f93t"); v58 = (u32)(id_ >> 32); v59 = (u32)id_; }
            v40 = v59;
            v41 = v58;
          }
          goto LABEL_91;
        }
      }
    }
    { u64 id_ = name2id("f92t"); v49 = (u32)(id_ >> 32); v50 = (u32)id_; }
    v40 = v50;
    v41 = v49;
    goto LABEL_91;
  }
  if ( v23 < 2 )
  {
    if ( !t->at<u8>(24) )
    {
      t->at<u32>(32) += 31;
      if ( t->at<s32>(32) > 255 )
      {
        t->at<u32>(32) = 255;
        ++t->at<u8>(24);
      }
    }
    goto LABEL_40;
  }
  if ( v23 >= 4 )
    goto LABEL_40;
  if ( static_cast<u16>(t->at<u32>(336) >> 16) == 1 )
  {
    v24 = P(t->at<u32>(300));
    mem<u32>(v24 + (1)) = 0;
    mem<u32>(v24) = 0;
  }
  return kill_task(P(t));
}

// 80057C60 make_npc_face__FsUxPcUlP7task_st
s32 make_npc_face(s16 a1, u64 a2, const char* a3, u32 a4, task_st* t) {
    s32 v7 = 0;
    s32 v8 = 0;
    u8* task__FPFP7task_st_vP7task_stUl = nullptr;
    u64 v11 = 0;
    u64 v12 = 0;
    u32 v13 = 0;
    u32* v14 = nullptr;
    u64 v15 = 0;
    u64 v16 = 0;
    u8* v17 = nullptr;
    s32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    f64 v21 = 0;
    f32* v22 = nullptr;
    f64 v23 = 0;
    u32 v24 = 0;
    s32 v25 = 0;
    u64 v26 = 0;
    f64 v27 = 0;
    f64 v28 = 0;
    u64 v29 = 0;
    s32 v31 = 0;
    s32 v32 = 0;
    u32 v33 = 0;
    u32 v34 = 0;

  v7 = (u32)((u64)(a2) >> 32);
  v8 = a2;
  task__FPFP7task_st_vP7task_stUl = P((u8*)make_task(npc_face, P(t), 0x242A0000u));
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 40) = P(a1);
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 312) = P(a3);
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 324) = P(v8);
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 320) = P(v7);
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 338) = 0;
  v11 = name2id("p00");
  v12 = mem<u64>(task__FPFP7task_st_vP7task_stUl + 320);
  if ( v12 == v11 )
  {
    mem<u32>(task__FPFP7task_st_vP7task_stUl + 300) = P(g_plChr);
    mem<u16>(task__FPFP7task_st_vP7task_stUl + 336) = 0;
  }
  else
  {
    v13 = 0;
    if ( v12 )
    {
      v14 = P((char **)(gc<u8>(0x802C3D50)));
      do
      {
        if ( mem<u32>(v14 + (1)) )
        {
          v15 = name2id(P(mem<u32>(v14)));
          if ( v12 == v15 )
          {
            v16 = name2id(P((char*)mem<u32>(gc<u8>(0x802C3D50) + 4 * (7 * v13 + 1))));
            v17 = P((u8*)alloc_chr_info(v16));
            goto LABEL_10;
          }
        }
        ++v13;
        v14 += 7;
      }
      while ( v13 < 0x55 );
      v17 = P((u8*)alloc_chr_info(v12));
LABEL_10:
      mem<u32>(task__FPFP7task_st_vP7task_stUl + 300) = P(v17);
      mem<u16>(mem<u32>(task__FPFP7task_st_vP7task_stUl + 300) + 8) = P((mem<u8>(mem<u32>(task__FPFP7task_st_vP7task_stUl + 312)) >> 4) & 7);
      mem<u16>(mem<u32>(task__FPFP7task_st_vP7task_stUl + 300) + 12) = 0;
      mem<u16>(mem<u32>(task__FPFP7task_st_vP7task_stUl + 300) + 14) = 1;
      set_chr_anim(P(mem<u32>(task__FPFP7task_st_vP7task_stUl + 300)));
      mem<u16>(task__FPFP7task_st_vP7task_stUl + 338) = P(mem<u8>(mem<u32>(task__FPFP7task_st_vP7task_stUl + 312)) >> 7);
      mem<u8>(mem<u32>(task__FPFP7task_st_vP7task_stUl + 312)) = 0;
      mem<u16>(task__FPFP7task_st_vP7task_stUl + 336) = 1;
    }
    else
    {
      v18 = t->at<u32>(48);
      mem<u32>(task__FPFP7task_st_vP7task_stUl + 300) = P(v18);
      mem<u32>(task__FPFP7task_st_vP7task_stUl + 304) = P(v18);
      { u64 id_ = name2id(P(t->at<u32>(52))); v19 = (u32)(id_ >> 32); v20 = (u32)id_; }
      mem<u32>(task__FPFP7task_st_vP7task_stUl + 324) = P(v20);
      mem<u32>(task__FPFP7task_st_vP7task_stUl + 320) = P(v19);
      mem<u32>(task__FPFP7task_st_vP7task_stUl + 332) = P(v20);
      mem<u32>(task__FPFP7task_st_vP7task_stUl + 328) = P(v19);
      mem<u16>(task__FPFP7task_st_vP7task_stUl + 336) = 2;
    }
  }
  v21 = 1400.0f;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 44) = -300.0f;
  v22 = P((f32*)(gc<u8>(0x802C3D50)));
  v23 = 1000.0f;
  v24 = 0;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 48) = v21;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 52) = v23;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 56) = -5461;
  do
  {
    v26 = name2id(P(mem<u32>(v22)));
    if ( v26 == mem<u64>(task__FPFP7task_st_vP7task_stUl + 320) )
    {
      v27 = 65536.0f;
      mem<f32>(task__FPFP7task_st_vP7task_stUl + 48) = mem<f32>(v22 + (3));
      v28 = 360.0;
      mem<f32>(task__FPFP7task_st_vP7task_stUl + 52) = mem<f32>(v22 + (4));
      mem<f32>(task__FPFP7task_st_vP7task_stUl + 44) = mem<f32>(v22 + (5));
      mem<u16>(task__FPFP7task_st_vP7task_stUl + 56) = P((s32)((f32)((f32)v27 * mem<f32>(v22 + (6))) / v28));
      if ( mem<u32>(reinterpret_cast<u8*>(v22) + 4) )
      {
        v29 = name2id("bn00");
        v26 = name2id(P(mem<u32>(reinterpret_cast<u8*>(v22) + 4)));
        if ( v26 == v29 )
        {
          v31 = t->at<s16>(150);
          if ( v31 == 5 )
          {
            mem<f32>(task__FPFP7task_st_vP7task_stUl + 48) = 1160.0f;
          }
          else if ( v31 == 8 )
          {
            mem<f32>(task__FPFP7task_st_vP7task_stUl + 48) = 680.0f;
          }
        }
        else
        {
          { u64 id_ = name2id("bn01"); v32 = (u32)(id_ >> 32); v33 = (u32)id_; }
          v34 = v33;
          v26 = name2id(P(mem<u32>(reinterpret_cast<u8*>(v22) + 4)));
          if ( v26 == ((u64)(v32) << 32 | (u32)(v34)) && t->at<u16>(150) == 8 )
            mem<f32>(task__FPFP7task_st_vP7task_stUl + 48) = 1040.0f;
        }
      }
    }
    ++v24;
    v22 += 7;
  }
  while ( v24 < 0x55 );
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 32) = 0;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 24) = 0;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 25) = 0;
  return (u32)((u64)(v26) >> 32);
}

// 80057F5C npc0_motion_ctrl__FP9NPC0_WORK
s32 npc0_motion_ctrl(u8* a1) {
    s32 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    s16 v5 = 0;
    s16 v6 = 0;
    f64 v7 = 0;
    s16 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;

  v2 = at<s16>(a1, 168);
  result = at<u32>(a1, 24);
  v4 = result + 24;
  if ( v2 >= 0 )
  {
    if ( at<f32>(a1, 172) >= (f64)3000.0f )
      v5 = 0;
    else
      v5 = get_atan2((f32)(g_plX - at<f32>(a1, 44)), (f32)(g_plZ - at<f32>(a1, 52))) - at<u16>(a1, 68);
    v6 = v5;
    if ( *a1 == 4 )
    {
      v7 = 10.0f;
      v6 = 0;
    }
    else
    {
      v7 = 2.5f;
    }
    if ( v6 > 0x4000 || v6 < -16384 )
      v6 = 0;
    v8 = at<u16>(a1, 166);
    if ( (s16)(v6 - v8) <= 0 )
    {
      if ( (s16)(v6 - v8) < 0 )
      {
        at<u16>(a1, 166) = P(v8 - (s32)((f32)(65536.0f * (f32)v7) / 360.0));
        if ( (s16)(v6 - at<u16>(a1, 166)) > 0 )
          at<u16>(a1, 166) = P(v6);
      }
    }
    else
    {
      at<u16>(a1, 166) = P(v8 + (s32)((f32)(65536.0f * (f32)v7) / 360.0));
      if ( (s16)(v6 - at<u16>(a1, 166)) < 0 )
        at<u16>(a1, 166) = P(v6);
    }
    if ( at<s16>(a1, 166) < -8192 )
      at<u16>(a1, 166) = -8192;
    if ( at<s16>(a1, 166) > 0x2000 )
      at<u16>(a1, 166) = 0x2000;
    if ( g_pad[1].cstickLevel )
    {
      if ( g_pad[1].cstickAngle >= -8192 && g_pad[1].cstickAngle <= 0x2000 )
      {
        v9 = at<s16>(a1, 164);
        if ( v9 > -5461 )
          at<u16>(a1, 164) = P(v9 - 182);
      }
      if ( g_pad[1].cstickAngle <= -24576 || g_pad[1].cstickAngle >= 24576 )
      {
        v10 = at<s16>(a1, 164);
        if ( v10 < 5461 )
          at<u16>(a1, 164) = P(v10 + 182);
      }
      if ( g_pad[1].cstickAngle >= 0x2000 && g_pad[1].cstickAngle <= 24576 )
      {
        v11 = at<s16>(a1, 166);
        if ( v11 > -5461 )
          at<u16>(a1, 166) = P(v11 - 182);
      }
      if ( g_pad[1].cstickAngle <= -8192 && g_pad[1].cstickAngle >= -24576 )
      {
        v12 = at<s16>(a1, 166);
        if ( v12 < 5461 )
          at<u16>(a1, 166) = P(v12 + 182);
      }
    }
    mem<u16>(v4 + 12 * at<s16>(a1, 168)) = P(at<u16>(a1, 164));
    mem<u16>(v4 + 12 * at<s16>(a1, 168) + 2) = P(at<u16>(a1, 166));
    { set_bone(P(mem<u32>(a1 + 24))); return 0; }
  }
  return result;
}

// 800581B8 npc0__FP7task_st
void npc0(task_st* t) {
    u8* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    s16 atan2__Fff = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s16 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    f32* v16 = nullptr;
    f64 v17 = 0;
    f64 v18 = 0;
    s32 v19 = 0;
    f64 v20 = 0;
    f64 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    f64 v24 = 0;
    f64 v25 = 0;
    s32 v26 = 0;
    s32 v27 = 0;
    s32 v28 = 0;
    s32 v29 = 0;
    s32 v30 = 0;
    s16 v31 = 0;
    s16 v32 = 0;
    s16 v33 = 0;
    s16 v34 = 0;
    s16 v35 = 0;
    s16 v36 = 0;
    s32 v37 = 0;
    s32 v38 = 0;
    s32 v39 = 0;
    s32 v40 = 0;
    s32 v41 = 0;
    u32 v42 = 0;
    u32 v43 = 0;
    u64 v44 = 0;
    s16 v45 = 0;
    s32 v46 = 0;
    u32 v47 = 0;
    s16 v48 = 0;
    s32 v49 = 0;
    u32 v50 = 0;
    u32 v51 = 0;
    u64 v52 = 0;
    s32 v53 = 0;
    s32 v54 = 0;
    s16 v55 = 0;
    s16 v56 = 0;
    s16 v57 = 0;
    f64 v58 = 0;
    u32 v59 = 0;
    s32 v60 = 0;
    s32 v61 = 0;
    s16 v62 = 0;
    u64 v63 = 0;
    f64 v64 = 0;
    f64 v65 = 0;
    s32 v66 = 0;
    s32 v67 = 0;
    u32 v68 = 0;
    u32 v69 = 0;
    u64 v70 = 0;
    s32 v71 = 0;
    u32 v72 = 0;
    u32 v73 = 0;
    u64 v74 = 0;
    s32 v75 = 0;
    u32 v76 = 0;
    u32 v77 = 0;
    u64 v78 = 0;
    s32 v79 = 0;
    u32 v80 = 0;
    u32 v81 = 0;
    u64 v82 = 0;
    s32 v83 = 0;
    u32 v84 = 0;
    u32 v85 = 0;
    u64 v86 = 0;
    s32 v87 = 0;
    u32 v88 = 0;
    u32 v89 = 0;
    u64 v90 = 0;
    s32 v91 = 0;
    u32 v92 = 0;
    u32 v93 = 0;
    u64 v94 = 0;
    s32 v95 = 0;
    u64 v96 = 0;
    s32 v97 = 0;
    u32 v98 = 0;
    u32 v99 = 0;
    u64 v100 = 0;
    f64 v102 = 0;
    f64 v103 = 0;
    f64 v104 = 0;
    f64 v105 = 0;

  v2 = P(&t->at<u8>(24));
  if ( !g_pauseCount )
  {
    do_chr_anim(P(t->at<u32>(48)));
    v3 = at<u32>(v2, 16);
    if ( v3 != 6 && v3 != 7 && v3 != 8 )
      npc0_motion_ctrl(P(v2));
    if ( at<u32>(v2, 156) == 1 && (s8)*v2 < 3 )
      *v2 = 3;
    if ( check_flag(at<u16>(v2, 162)) && at<u32>(v2, 16) == 7 && (s8)*v2 < 10 )
    {
      make_efc(30, 0, 0, 0, 0, at<f32>(v2, 44), at<f32>(v2, 48), at<f32>(v2, 52), 1.0f);
      remove_clg_circle(P(v2 + 136));
      *v2 = 10;
    }
    if ( check_flag(at<u16>(v2, 162)) )
    {
      v4 = at<u32>(v2, 16);
      if ( v4 == 1 )
      {
        atan2__Fff = get_atan2( (f32)(g_plX - at<f32>(v2, 44)), (f32)(g_plZ - at<f32>(v2, 52)));
        v6 = atan2__Fff - at<s16>(v2, 68);
        if ( at<s16>(v2, 68) - atan2__Fff >= 0 )
          v6 = at<s16>(v2, 68) - atan2__Fff;
        if ( v6 <= 1456 )
        {
          v9 = at<u32>(v2, 24);
          v10 = at<s16>(v2, 126);
          if ( mem<s16>(v9 + 8) != v10 )
          {
            mem<u16>(v9 + 8) = P(v10);
            mem<u16>(at<u32>(v2, 24) + 12) = -20;
            mem<u16>(at<u32>(v2, 24) + 14) = 1;
            set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v2) + 24)));
          }
        }
        else
        {
          v7 = at<u32>(v2, 24);
          if ( mem<u16>(v7 + 8) != 1 )
          {
            mem<u16>(v7 + 8) = 1;
            mem<u16>(at<u32>(v2, 24) + 12) = -10;
            mem<u16>(at<u32>(v2, 24) + 14) = 1;
            set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v2) + 24)));
          }
          v8 = at<u16>(v2, 68);
          if ( (s16)(atan2__Fff - v8) <= 0 )
          {
            if ( (s16)(atan2__Fff - v8) < 0 )
            {
              at<u16>(v2, 68) = P(v8 - 1820);
              if ( (s16)(atan2__Fff - at<u16>(v2, 68)) > 0 )
                at<u16>(v2, 68) = P(atan2__Fff);
            }
          }
          else
          {
            at<u16>(v2, 68) = P(v8 + 1820);
            if ( (s16)(atan2__Fff - at<u16>(v2, 68)) < 0 )
              at<u16>(v2, 68) = P(atan2__Fff);
          }
        }
      }
      else if ( v4 == 3 && (s8)*v2 < 3 )
      {
        *v2 = 3;
      }
    }
    switch ( *v2 )
    {
      case 0u:
        if ( at<s16>(v2, 36) > 1 )
        {
          v11 = at<u32>(v2, 32);
          if ( at<u32>(v2, 8) == mem<s16>(v11 + 12 * at<s16>(v2, 38) + 8) )
          {
            at<u16>(v2, 70) = P(get_atan2( (f32)(mem<f32>(v11 + 12 * at<s16>(v2, 40)) - at<f32>(v2, 44)), (f32)(mem<f32>(v11 + 12 * at<s16>(v2, 40) + 4) - at<f32>(v2, 52))));
            v12 = get_sin(at<u16>(v2, 70));
            at<f32>(v2, 60) = at<f32>(v2, 128) * (f32)v12;
            v13 = get_cos(at<u16>(v2, 70));
            at<f32>(v2, 64) = at<f32>(v2, 128) * (f32)v13;
            v14 = at<u32>(v2, 24);
            v15 = at<s16>(v2, 126);
            if ( mem<s16>(v14 + 8) != v15 )
            {
              mem<u16>(v14 + 8) = P(v15);
              mem<u16>(at<u32>(v2, 24) + 12) = -10;
              mem<u16>(at<u32>(v2, 24) + 14) = 1;
              set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v2) + 24)));
            }
            ++*v2;
          }
        }
        break;
      case 1u:
        v16 = P((f32*)(at<u32>(v2, 32) + 12 * at<s16>(v2, 40)));
        v17 = mem<f32>(v16);
        v18 = mem<f32>(v16 + (1));
        if ( at<f32>(v2, 172) < (f64)2000.0f )
          at<u32>(v2, 12) = 120;
        v19 = at<u32>(v2, 12);
        if ( v19 )
        {
          at<u32>(v2, 12) = P(v19 - 1);
          v30 = at<u32>(v2, 24);
          if ( mem<u16>(v30 + 8) )
          {
            mem<u16>(v30 + 8) = 0;
            mem<u16>(at<u32>(v2, 24) + 12) = -10;
            mem<u16>(at<u32>(v2, 24) + 14) = 1;
            set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v2) + 24)));
          }
        }
        else
        {
          v20 = at<f32>(v2, 60);
          v21 = 0.0f;
          if ( v20 <= 0.0f )
          {
            if ( v20 < 0.0f )
            {
              v23 = (s32)(f32)(at<f32>(v2, 44) + at<f32>(v2, 60));
              at<f32>(v2, 44) = at<f32>(v2, 44) + at<f32>(v2, 60);
              if ( v23 <= (s32)v17 )
              {
                at<f32>(v2, 44) = v17;
                at<f32>(v2, 60) = v21;
              }
            }
          }
          else
          {
            v22 = (s32)(f32)(at<f32>(v2, 44) + at<f32>(v2, 60));
            at<f32>(v2, 44) = at<f32>(v2, 44) + at<f32>(v2, 60);
            if ( v22 >= (s32)v17 )
            {
              at<f32>(v2, 44) = v17;
              at<f32>(v2, 60) = v21;
            }
          }
          v24 = at<f32>(v2, 64);
          v25 = 0.0f;
          if ( v24 <= 0.0f )
          {
            if ( v24 < 0.0f )
            {
              v27 = (s32)(f32)(at<f32>(v2, 52) + at<f32>(v2, 64));
              at<f32>(v2, 52) = at<f32>(v2, 52) + at<f32>(v2, 64);
              if ( v27 <= (s32)v18 )
              {
                at<f32>(v2, 52) = v18;
                at<f32>(v2, 64) = v25;
              }
            }
          }
          else
          {
            v26 = (s32)(f32)(at<f32>(v2, 52) + at<f32>(v2, 64));
            at<f32>(v2, 52) = at<f32>(v2, 52) + at<f32>(v2, 64);
            if ( v26 >= (s32)v18 )
            {
              at<f32>(v2, 52) = v18;
              at<f32>(v2, 64) = v25;
            }
          }
          v28 = at<u32>(v2, 24);
          v29 = at<s16>(v2, 126);
          if ( mem<s16>(v28 + 8) != v29 )
          {
            mem<u16>(v28 + 8) = P(v29);
            mem<u16>(at<u32>(v2, 24) + 12) = -10;
            mem<u16>(at<u32>(v2, 24) + 14) = 1;
            set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v2) + 24)));
          }
        }
        v31 = at<u16>(v2, 70);
        v32 = at<u16>(v2, 68);
        if ( (s16)(v31 - v32) <= 0 )
        {
          if ( (s16)(v31 - v32) < 0 )
          {
            at<u16>(v2, 68) = P(v32 - 910);
            if ( (s16)(v31 - at<u16>(v2, 68)) > 0 )
              at<u16>(v2, 68) = P(v31);
          }
        }
        else
        {
          at<u16>(v2, 68) = P(v32 + 910);
          if ( (s16)(v31 - at<u16>(v2, 68)) < 0 )
            at<u16>(v2, 68) = P(v31);
        }
        if ( 0.0f == at<f32>(v2, 60) && 0.0f == at<f32>(v2, 64) )
        {
          at<u16>(v2, 38) = P(at<u16>(v2, 40));
          v33 = at<u16>(v2, 40) + 1;
          at<u16>(v2, 40) = P(v33);
          if ( v33 == at<s16>(v2, 36) )
            at<u16>(v2, 40) = 0;
          if ( mem<u16>(at<u32>(v2, 32) + 12 * at<s16>(v2, 38) + 8) )
          {
            mem<u16>(at<u32>(v2, 24) + 8) = 1;
            mem<u16>(at<u32>(v2, 24) + 12) = -10;
            mem<u16>(at<u32>(v2, 24) + 14) = 1;
            set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v2) + 24)));
            ++*v2;
          }
          else
          {
            at<u32>(v2, 8) = -1;
            *v2 = 0;
          }
        }
        break;
      case 2u:
        v34 = at<u16>(v2, 68);
        v35 = mem<u16>(at<u32>(v2, 32) + 12 * at<s16>(v2, 38) + 10);
        if ( (s16)(v35 - v34) <= 0 )
        {
          if ( (s16)(v35 - v34) >= 0 )
          {
            mem<u16>(at<u32>(v2, 24) + 8) = 0;
            mem<u16>(at<u32>(v2, 24) + 12) = -10;
            mem<u16>(at<u32>(v2, 24) + 14) = 1;
            set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v2) + 24)));
            at<u32>(v2, 8) = -1;
            *v2 = 0;
          }
          else
          {
            at<u16>(v2, 68) = P(v34 - 910);
            if ( (s16)(v35 - at<u16>(v2, 68)) > 0 )
              at<u16>(v2, 68) = P(v35);
          }
        }
        else
        {
          at<u16>(v2, 68) = P(v34 + 910);
          if ( (s16)(v35 - at<u16>(v2, 68)) < 0 )
            at<u16>(v2, 68) = P(v35);
        }
        break;
      case 3u:
        if ( ++G<s16>(0x804A2C7C) == 100 )
          check_target_data(18);
        v36 = get_atan2((f32)(at<f32>(v2, 44) - g_plX), (f32)(at<f32>(v2, 52) - g_plZ));
        v37 = v36 - g_plYaw;
        if ( g_plYaw - v36 >= 0 )
          v37 = g_plYaw - v36;
        if ( v37 <= 1456 )
        {
          g_plMode = 2;
        }
        else
        {
          g_plTargetYaw = v36;
          g_plMode = 5;
          g_plStep = 0;
        }
        v38 = at<u32>(v2, 16);
        if ( v38 == 2 || (u32)(v38 - 6) <= 1 || v38 == 8 )
        {
          if ( v38 == 8 )
          {
            mem<u16>(at<u32>(v2, 24) + 8) = 2;
            mem<u16>(at<u32>(v2, 24) + 12) = -2;
            mem<u16>(at<u32>(v2, 24) + 14) = 1;
            set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v2) + 24)));
          }
          *v2 = 5;
        }
        else
        {
          v39 = at<s16>(v2, 68) - (s16)get_atan2( (f32)(g_plX - at<f32>(v2, 44)), (f32)(g_plZ - at<f32>(v2, 52)));
          v40 = -v39;
          if ( v39 >= 0 )
            v40 = v39;
          if ( v40 > 1456 )
          {
            { u64 id_ = name2id("f2f"); v41 = (u32)(id_ >> 32); v42 = (u32)id_; }
            v43 = v42;
            v44 = name2id(P(mem<u32>(reinterpret_cast<u8*>(v2) + 28)));
            if ( v44 != ((u64)(v41) << 32 | (u32)(v43)) )
            {
              mem<u16>(at<u32>(v2, 24) + 8) = 1;
              mem<u16>(at<u32>(v2, 24) + 12) = -10;
              mem<u16>(at<u32>(v2, 24) + 14) = 1;
              set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v2) + 24)));
            }
          }
          ++*v2;
        }
        break;
      case 4u:
        v45 = get_atan2((f32)(g_plX - at<f32>(v2, 44)), (f32)(g_plZ - at<f32>(v2, 52)));
        v46 = at<s16>(v2, 68);
        v47 = v45 - v46;
        if ( v46 - v45 >= 0 )
          v47 = v46 - v45;
        v48 = (v45 - v46) & ((v47 >> 31) - (v47 > 0x5B0));
        if ( v48 <= 0 )
        {
          if ( v48 >= 0 )
          {
            if ( g_plMode == 2 )
            {
              { u64 id_ = name2id("f2f"); v49 = (u32)(id_ >> 32); v50 = (u32)id_; }
              v51 = v50;
              v52 = name2id(P(mem<u32>(reinterpret_cast<u8*>(v2) + 28)));
              if ( v52 != ((u64)(v49) << 32 | (u32)(v51)) )
              {
                mem<u16>(at<u32>(v2, 24) + 8) = 2;
                mem<u16>(at<u32>(v2, 24) + 12) = -16;
                mem<u16>(at<u32>(v2, 24) + 14) = 1;
                set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v2) + 24)));
              }
              at<u16>(v2, 176) = 10;
              ++*v2;
            }
          }
          else
          {
            at<u16>(v2, 68) -= 910;
            if ( (s16)(v45 - at<u16>(v2, 68)) > 0 )
              at<u16>(v2, 68) = P(v45);
          }
        }
        else
        {
          at<u16>(v2, 68) += 910;
          if ( (s16)(v45 - at<u16>(v2, 68)) < 0 )
            at<u16>(v2, 68) = P(v45);
        }
        break;
      case 5u:
        if ( at<u16>(v2, 176) )
        {
          --at<u16>(v2, 176);
        }
        else
        {
          t->child_done = 0;
          make_script(at<u16>(v2, 160), P(t));
          if ( at<u32>(v2, 16) == 7 )
            *v2 = 7;
          else
            ++*v2;
        }
        break;
      case 6u:
        v2[124] = 0;
        make_npc_face(0, 0, P((char*)v2 + 124), P(t->at<u32>(20) + 1), P(t));
        ++*v2;
        break;
      case 7u:
        v53 = t->child_done;
        if ( v53 == 10 )
        {
          v2[124] = -1;
        }
        else if ( v53 )
        {
          v2[124] = -1;
          at<u16>(v2, 176) = 6;
          ++*v2;
        }
        break;
      case 8u:
        if ( at<u16>(v2, 176) )
        {
          --at<u16>(v2, 176);
        }
        else
        {
          at<u32>(v2, 156) = 0;
          g_plMode = 0;
          g_plStep = 0;
          if ( at<s16>(v2, 36) <= 1 )
          {
            at<u32>(v2, 8) = -1;
            v54 = at<u32>(v2, 16);
            if ( v54 != 2 && v54 != 6 && v54 != 7 && v54 != 8 )
            {
              mem<u16>(at<u32>(v2, 24) + 8) = 1;
              mem<u16>(at<u32>(v2, 24) + 12) = -10;
              mem<u16>(at<u32>(v2, 24) + 14) = 1;
              set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v2) + 24)));
            }
            ++*v2;
          }
          else
          {
            at<u32>(v2, 8) = P(mem<s16>(at<u32>(v2, 32) + 12 * at<s16>(v2, 38) + 8) - 1);
            *v2 = 0;
          }
        }
        break;
      case 9u:
        v55 = at<u16>(v2, 68);
        v56 = mem<u16>(at<u32>(v2, 32) + 12 * at<s16>(v2, 38) + 10);
        if ( (s16)(v56 - v55) <= 0 )
        {
          if ( (s16)(v56 - v55) >= 0 )
          {
            mem<u16>(at<u32>(v2, 24) + 8) = P(at<u16>(v2, 126));
            mem<u16>(at<u32>(v2, 24) + 12) = -20;
            mem<u16>(at<u32>(v2, 24) + 14) = 1;
            set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v2) + 24)));
            *v2 = 0;
          }
          else
          {
            at<u16>(v2, 68) = P(v55 - 910);
            if ( (s16)(v56 - at<u16>(v2, 68)) > 0 )
              at<u16>(v2, 68) = P(v56);
          }
        }
        else
        {
          at<u16>(v2, 68) = P(v55 + 910);
          if ( (s16)(v56 - at<u16>(v2, 68)) < 0 )
            at<u16>(v2, 68) = P(v56);
        }
        break;
      case 0xAu:
        at<u16>(v2, 178) = 19;
        at<u32>(v2, 120) = P(at<s16>(v2, 180) | at<u32>(v2, 120) & 0xFFFFFF00);
        v57 = at<u16>(v2, 180) - 16;
        at<u16>(v2, 180) = P(v57);
        if ( v57 < 0 )
        {
          at<u16>(v2, 180) = 0;
          kill_task(P(t));
        }
        break;
      default:
        break;
    }
    v58 = 0.0f;
    ++at<u32>(v2, 8);
    if ( at<f32>(v2, 128) > v58 )
    {
      clg_floor_check( at<f32>(v2, 44), at<f32>(v2, 52), P((f32*)v2 + 12), nullptr, P((u32*)v2 + 30));
      v59 = at<u32>(v2, 120);
      v102 = hibyte(v59);
      v103 = (s16)(s32)(f32)(5.0f * (f32)((f64)(u32)(hibyte(v59)))) ^ 0x80000000;
      v104 = (s16)(s32)(f32)(5.0f * (f32)((f64)(u32)(byte1(v59)))) ^ 0x80000000;
      v105 = (s16)(s32)(f32)(5.0f * (f32)((f64)(u32)(byte2(v59)))) ^ 0x80000000;
      v60 = (s16)(s32)(f32)((f32)((f64)(s32)((s16)(s32)(f32)(5.0f * (f32)((f32)v102 - (f32)4503599627370496.0)))) + 1275.0f) / 10;
      v61 = (s16)(s32)(f32)((f32)((f64)(s32)((s16)(s32)(f32)(5.0f * (f32)((f32)(f64)(u32)(byte1(v59)))))) + 1275.0f) / 10;
      v62 = (s16)(s32)(f32)((f32)((f64)(s32)((s16)(s32)(f32)(5.0f * (f32)((f32)(f64)(u32)(byte2(v59)))))) + 1275.0f) / 10;
      if ( v60 > 255 )
        v60 = 255;
      if ( v61 > 255 )
        v61 = 255;
      if ( (s16)(s32)(f32)((f32)((f64)(s32)((s16)(s32)(f32)(5.0f * (f32)((f32)(f64)(u32)(byte2(v59)))))) + 1275.0f) / 10 > 255 )
        v62 = 255;
      if ( (v60 & 0x8000u) != 0 )
        v60 = 0;
      if ( (v61 & 0x8000u) != 0 )
        v61 = 0;
      if ( v62 < 0 )
        v62 = 0;
      at<u32>(v2, 120) = P((v62 << 8) | (v60 << 24) | (v61 << 16) | 0xFF);
    }
    at<f32>(v2, 56) = at<f32>(v2, 48) - 1000.0f;
    at<u32>(v2, 140) = 0;
    at<f32>(v2, 144) = at<f32>(v2, 44);
    at<f32>(v2, 148) = at<f32>(v2, 52);
    if ( at<s16>(v2, 160) >= 0 && (s8)*v2 < 3 )
      entry_lockon(nullptr, P((f32*)v2 + 11), P((f32*)v2 + 14), P((f32*)v2 + 13), P((s32*)v2 + 39));
  }
  if ( at<s32>(v2, 20) < 0 )
    goto LABEL_166;
  v64 = get_sqrt((f32)((f32)((f32)(g_plX - at<f32>(v2, 44)) * (f32)(g_plX - at<f32>(v2, 44))) + (f32)((f32)(g_plZ - at<f32>(v2, 52)) * (f32)(g_plZ - at<f32>(v2, 52)))));
  at<f32>(v2, 172) = v64;
  if ( at<f32>(v2, 172) <= (f64)30000.0f )
  {
    v63 = set_hidword(v63, P(&g_plMode));
    v65 = (f32)(g_plY - at<f32>(v2, 48));
    if ( v65 < 0.0f )
      v65 = -v65;
    if ( v65 <= 15000.0f )
    {
      v63 = set_lodword(v63, P(at<u32>(v2, 20)));
      v63 = set_hidword(v63, P(g_frameCount));
      if ( g_sclCur == (u32)v63 || g_sclNext == (u32)v63 )
      {
        if ( g_stage != 2 || g_area != 4 && (u32)(g_area - 5) > 2 && g_area != 8 || (v63 = set_hidword(v63, P(get_atan2( (f32)(g_eyeX - at<f32>(v2, 44)), (f32)(g_eyeZ - at<f32>(v2, 52))))), v66 = (s16)((u16)((u64)(v63) >> 32) - g_eyeYaw), v66 < -8192) || v66 > 0x2000 )
        {
LABEL_166:
          unit_matrix(P(v2 + 72));
          if ( at<u32>(v2, 16) == 7 )
          {
            { u64 id_ = name2id("fe36"); v67 = (u32)(id_ >> 32); v68 = (u32)id_; }
            v69 = v68;
            v70 = name2id(P(mem<u32>(reinterpret_cast<u8*>(v2) + 28)));
            if ( v70 == ((u64)(v67) << 32 | (u32)(v69)) )
            {
LABEL_177:
              scale_matrix(0.8f, 0.8f, 0.8f, P(v2 + 72));
              goto LABEL_178;
            }
            { u64 id_ = name2id("fe10"); v71 = (u32)(id_ >> 32); v72 = (u32)id_; }
            v73 = v72;
            v74 = name2id(P(mem<u32>(reinterpret_cast<u8*>(v2) + 28)));
            if ( v74 != ((u64)(v71) << 32 | (u32)(v73)) )
            {
              { u64 id_ = name2id("fe6e"); v75 = (u32)(id_ >> 32); v76 = (u32)id_; }
              v77 = v76;
              v78 = name2id(P(mem<u32>(reinterpret_cast<u8*>(v2) + 28)));
              if ( v78 != ((u64)(v75) << 32 | (u32)(v77)) )
              {
                { u64 id_ = name2id("fe77"); v79 = (u32)(id_ >> 32); v80 = (u32)id_; }
                v81 = v80;
                v82 = name2id(P(mem<u32>(reinterpret_cast<u8*>(v2) + 28)));
                if ( v82 != ((u64)(v79) << 32 | (u32)(v81)) )
                {
                  { u64 id_ = name2id("fe09"); v83 = (u32)(id_ >> 32); v84 = (u32)id_; }
                  v85 = v84;
                  v86 = name2id(P(mem<u32>(reinterpret_cast<u8*>(v2) + 28)));
                  if ( v86 != ((u64)(v83) << 32 | (u32)(v85)) )
                  {
                    { u64 id_ = name2id("fe05"); v87 = (u32)(id_ >> 32); v88 = (u32)id_; }
                    v89 = v88;
                    v90 = name2id(P(mem<u32>(reinterpret_cast<u8*>(v2) + 28)));
                    if ( v90 != ((u64)(v87) << 32 | (u32)(v89)) )
                    {
                      { u64 id_ = name2id("fe39"); v91 = (u32)(id_ >> 32); v92 = (u32)id_; }
                      v93 = v92;
                      v94 = name2id(P(mem<u32>(reinterpret_cast<u8*>(v2) + 28)));
                      if ( v94 != ((u64)(v91) << 32 | (u32)(v93)) )
                        goto LABEL_178;
                    }
                  }
                }
              }
              goto LABEL_177;
            }
            scale_matrix(0.65f, 0.65f, 0.65f, P(v2 + 72));
          }
LABEL_178:
          rot_y_matrix(at<u16>(v2, 68) + 0x8000, P(v2 + 72));
          trans_matrix( at<f32>(v2, 44), (f32)(at<f32>(v2, 48) - 8.0f), at<f32>(v2, 52), P(v2 + 72));
          v95 = at<u32>(v2, 24);
          v96 = name2id(P(mem<u32>(reinterpret_cast<u8*>(v2) + 28)));
          disp_selecteob( P(v2 + 72), P((u8*)(v95 + 792)), P((u8*)(v95 + 3864)), v96, at<u32>(v2, 120), at<s16>(v2, 178), 13);
          if ( at<u32>(v2, 16) == 5 )
            disp_turuhasi(P(v2));
          { u64 id_ = name2id("f28"); v97 = (u32)(id_ >> 32); v98 = (u32)id_; }
          v99 = v98;
          v63 = name2id(P(mem<u32>(reinterpret_cast<u8*>(v2) + 28)));
          if ( v63 == ((u64)(v97) << 32 | (u32)(v99)) && !v2[1] )
          {
            at<u32>(v2, 184) = 1;
            G<s32>(0x8052EE50) = P(at<u32>(v2, 24));
            v100 = name2id("B_RFGD01");
            G<s32>(0x8052EE54) = P(alloc_chr_info(v100));
            mem<u16>(G<s32>(0x8052EE50) + 8) = 0;
            mem<u16>(G<s32>(0x8052EE50) + 12) = 0;
            mem<u16>(G<s32>(0x8052EE50) + 14) = 1;
            set_chr_anim(P((u8*)G<s32>(0x8052EE50)));
            mem<u16>(G<s32>(0x8052EE54) + 8) = 0;
            mem<u16>(G<s32>(0x8052EE54) + 12) = 0;
            mem<u16>(G<s32>(0x8052EE54) + 14) = 1;
            set_chr_anim(P((u8*)G<s32>(0x8052EE54)));
            make_efc( 247, P(v2 + 72), P(v2 + 184), P(&G<u8>(0x8052EE20)), P(t), 0.0f, 0.0f, 0.0f, 1.0f);
            v63 = set_hidword(v63, P(v2[1]));
            v2[1] = (u8)((u64)(v63) >> 32) + 1;
          }
        }
      }
    }
  }
  { (u32)((u64)(v63) >> 32); return; }
}

// 80059454 make_npc0__FP9NPC0_INFOP7task_st
s32 make_npc0(u8* a1, task_st* t) {
    s32 v4 = 0;
    s32 result = 0;
    u8* task__FPFP7task_st_vP7task_stUl = nullptr;
    s16 v7 = 0;
    u32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s16 v14 = 0;
    s16 v15 = 0;
    f64 v16 = 0;
    s32 v17 = 0;
    u32 v18 = 0;
    u32 v19 = 0;
    u64 v20 = 0;
    s32 v21 = 0;
    u32 v22 = 0;
    u32 v23 = 0;
    u64 v24 = 0;
    s32 v25 = 0;
    u32 v26 = 0;
    u32 v27 = 0;
    u64 v28 = 0;
    s32 v29 = 0;
    u32 v30 = 0;
    u32 v31 = 0;
    u64 v32 = 0;
    s32 v33 = 0;
    u32 v34 = 0;
    u32 v35 = 0;
    u32* v36 = nullptr;
    u32 v37 = 0;
    s32 v38 = 0;
    u32* v39 = nullptr;
    u64 v40 = 0;
    u64 v41 = 0;
    u8* v42 = nullptr;
    s16 v43 = 0;
    u32 v44 = 0;
    s32 v45 = 0;
    u32 v46 = 0;
    u32 v47 = 0;
    u64 v48 = 0;
    s32 v49 = 0;
    f64 v50 = 0;
    f64 v51 = 0;
    f64 v52 = 0;
    f64 v53 = 0;

  v4 = at<s16>(a1, 26);
  if ( v4 == -1 || (result = check_flag(v4)) == 0 )
  {
    task__FPFP7task_st_vP7task_stUl = P((u8*)make_task(npc0, P(t), 0x24270000u));
    mem<u32>(task__FPFP7task_st_vP7task_stUl + 44) = P(at<s16>(a1, 2));
    mem<u32>(task__FPFP7task_st_vP7task_stUl + 40) = P(mem<s16>(a1));
    mem<u32>(task__FPFP7task_st_vP7task_stUl + 56) = P(at<u32>(a1, 4));
    mem<u16>(task__FPFP7task_st_vP7task_stUl + 60) = P(at<u16>(a1, 8));
    mem<u16>(task__FPFP7task_st_vP7task_stUl + 64) = 0;
    mem<u16>(task__FPFP7task_st_vP7task_stUl + 62) = 0;
    v7 = mem<u16>(task__FPFP7task_st_vP7task_stUl + 64) + 1;
    mem<u16>(task__FPFP7task_st_vP7task_stUl + 64) = P(v7);
    if ( v7 == mem<s16>(task__FPFP7task_st_vP7task_stUl + 60) )
      mem<u16>(task__FPFP7task_st_vP7task_stUl + 64) = 0;
    mem<f32>(task__FPFP7task_st_vP7task_stUl + 68) = mem<f32>(mem<u32>(task__FPFP7task_st_vP7task_stUl + 56) + 12 * mem<s16>(task__FPFP7task_st_vP7task_stUl + 62));
    mem<f32>(task__FPFP7task_st_vP7task_stUl + 76) = mem<f32>(mem<u32>(task__FPFP7task_st_vP7task_stUl + 56) + 12 * mem<s16>(task__FPFP7task_st_vP7task_stUl + 62) + 4);
    if ( !clg_floor_check( mem<f32>(task__FPFP7task_st_vP7task_stUl + 68), mem<f32>(task__FPFP7task_st_vP7task_stUl + 76), P((f32*)(task__FPFP7task_st_vP7task_stUl + 72)), nullptr, P((u32*)(task__FPFP7task_st_vP7task_stUl + 144))) && !clg_floor_check( (f32)(mem<f32>(task__FPFP7task_st_vP7task_stUl + 68) - 1000.0f), mem<f32>(task__FPFP7task_st_vP7task_stUl + 76), P((f32*)(task__FPFP7task_st_vP7task_stUl + 72)), nullptr, P((u32*)(task__FPFP7task_st_vP7task_stUl + 144))) && !clg_floor_check( (f32)(1000.0f + mem<f32>(task__FPFP7task_st_vP7task_stUl + 68)), mem<f32>(task__FPFP7task_st_vP7task_stUl + 76), P((f32*)(task__FPFP7task_st_vP7task_stUl + 72)), nullptr, P((u32*)(task__FPFP7task_st_vP7task_stUl + 144))) && !clg_floor_check( mem<f32>(task__FPFP7task_st_vP7task_stUl + 68), (f32)(mem<f32>(task__FPFP7task_st_vP7task_stUl + 76) - 1000.0f), P((f32*)(task__FPFP7task_st_vP7task_stUl + 72)), nullptr, P((u32*)(task__FPFP7task_st_vP7task_stUl + 144))) && !clg_floor_check( mem<f32>(task__FPFP7task_st_vP7task_stUl + 68), (f32)(1000.0f + mem<f32>(task__FPFP7task_st_vP7task_stUl + 76)), P((f32*)(task__FPFP7task_st_vP7task_stUl + 72)), nullptr, P((u32*)(task__FPFP7task_st_vP7task_stUl + 144))) )
    {
      mem<f32>(task__FPFP7task_st_vP7task_stUl + 72) = -50.0f;
      mem<u32>(task__FPFP7task_st_vP7task_stUl + 144) = -1061109505;
    }
    v8 = mem<u32>(task__FPFP7task_st_vP7task_stUl + 144);
    if ( mem<u32>(task__FPFP7task_st_vP7task_stUl + 40) == 7 )
    {
      v9 = set_loword(v9, 10 * hibyte(v8));
      v10 = set_loword(v10, 10 * byte1(v8));
      v11 = set_loword(v11, 10 * byte2(v8));
    }
    else
    {
      v50 = hibyte(v8);
      v51 = (s16)(s32)(f32)(5.0f * (f32)((f64)(u32)(hibyte(v8)))) ^ 0x80000000;
      v52 = (s16)(s32)(f32)(5.0f * (f32)((f64)(u32)(byte1(v8)))) ^ 0x80000000;
      v53 = (s16)(s32)(f32)(5.0f * (f32)((f64)(u32)(byte2(v8)))) ^ 0x80000000;
      v9 = (s32)(f32)((f32)((f64)(s32)((s16)(s32)(f32)(5.0f * (f32)((f32)v50 - (f32)4503599627370496.0)))) + 1275.0f);
      v10 = (s32)(f32)((f32)((f64)(s32)((s16)(s32)(f32)(5.0f * (f32)((f32)(f64)(u32)(byte1(v8)))))) + 1275.0f);
      v11 = (s32)(f32)((f32)((f64)(s32)((s16)(s32)(f32)(5.0f * (f32)((f32)(f64)(u32)(byte2(v8)))))) + 1275.0f);
    }
    v12 = (s16)v9 / 10;
    v13 = (s16)v10 / 10;
    v14 = (s16)v11 / 10;
    v15 = (s16)v11 / 10;
    if ( v12 > 255 )
      v12 = set_loword(v12, 255);
    if ( v13 > 255 )
      v13 = 255;
    if ( v14 > 255 )
      v15 = 255;
    if ( (v12 & 0x8000u) != 0 )
      v12 = set_loword(v12, 0);
    if ( (v13 & 0x8000u) != 0 )
      v13 = 0;
    if ( v15 < 0 )
      v15 = 0;
    mem<u16>(task__FPFP7task_st_vP7task_stUl + 202) = 17;
    mem<u16>(task__FPFP7task_st_vP7task_stUl + 204) = 255;
    v16 = 1000.0f;
    mem<u32>(task__FPFP7task_st_vP7task_stUl + 144) = P((v15 << 8) | ((s16)v12 << 24) | (v13 << 16) | 0xFF);
    mem<f32>(task__FPFP7task_st_vP7task_stUl + 80) = mem<f32>(task__FPFP7task_st_vP7task_stUl + 72) - (f32)v16;
    mem<u16>(task__FPFP7task_st_vP7task_stUl + 92) = P(mem<u16>(mem<u32>(task__FPFP7task_st_vP7task_stUl + 56) + 12 * mem<s16>(task__FPFP7task_st_vP7task_stUl + 62) + 10));
    mem<u16>(task__FPFP7task_st_vP7task_stUl + 150) = P(at<u16>(a1, 10));
    if ( mem<u32>(task__FPFP7task_st_vP7task_stUl + 40) == 5 )
    {
      { u64 id_ = name2id("f92"); v17 = (u32)(id_ >> 32); v18 = (u32)id_; }
      v19 = v18;
      v20 = name2id(P(mem<u32>(a1 + 20)));
      if ( v20 == ((u64)(v17) << 32 | (u32)(v19)) )
      {
        if ( check_flag(981) && mem<u16>(task__FPFP7task_st_vP7task_stUl + 150) != 3 )
          mem<u16>(task__FPFP7task_st_vP7task_stUl + 150) = 3;
      }
      else
      {
        { u64 id_ = name2id("f93"); v21 = (u32)(id_ >> 32); v22 = (u32)id_; }
        v23 = v22;
        v24 = name2id(P(mem<u32>(a1 + 20)));
        if ( v24 == ((u64)(v21) << 32 | (u32)(v23)) )
        {
          if ( check_flag(986) && mem<u16>(task__FPFP7task_st_vP7task_stUl + 150) != 3 )
            mem<u16>(task__FPFP7task_st_vP7task_stUl + 150) = 3;
        }
        else
        {
          { u64 id_ = name2id("f94"); v25 = (u32)(id_ >> 32); v26 = (u32)id_; }
          v27 = v26;
          v28 = name2id(P(mem<u32>(a1 + 20)));
          if ( v28 == ((u64)(v25) << 32 | (u32)(v27)) )
          {
            if ( check_flag(991) && mem<u16>(task__FPFP7task_st_vP7task_stUl + 150) != 3 )
              mem<u16>(task__FPFP7task_st_vP7task_stUl + 150) = 3;
          }
          else
          {
            { u64 id_ = name2id("f95"); v29 = (u32)(id_ >> 32); v30 = (u32)id_; }
            v31 = v30;
            v32 = name2id(P(mem<u32>(a1 + 20)));
            if ( v32 == ((u64)(v29) << 32 | (u32)(v31)) && check_flag(996) && mem<u16>(task__FPFP7task_st_vP7task_stUl + 150) != 3 )
            {
              mem<u16>(task__FPFP7task_st_vP7task_stUl + 150) = 3;
            }
          }
        }
      }
    }
    mem<f32>(task__FPFP7task_st_vP7task_stUl + 152) = at<f32>(a1, 12);
    mem<f32>(task__FPFP7task_st_vP7task_stUl + 156) = at<f32>(a1, 16);
    mem<u32>(task__FPFP7task_st_vP7task_stUl + 52) = P(at<u32>(a1, 20));
    { u64 id_ = name2id(P(mem<u32>(task__FPFP7task_st_vP7task_stUl + 52))); v33 = (u32)(id_ >> 32); v34 = (u32)id_; }
    v35 = v34;
    v36 = P((gc<u8>(0x802C3D50)));
    v37 = 0;
    v38 = v33;
    v39 = P((char **)(gc<u8>(0x802C3D50)));
    do
    {
      if ( mem<u32>(v39 + (1)) )
      {
        v40 = name2id(P(mem<u32>(v39)));
        if ( v40 == ((u64)(v38) << 32 | (u32)(v35)) )
        {
          v41 = name2id(P((char*)mem<u32>(gc<u8>(0x802C3D50) + 4 * (7 * v37 + 1))));
          v42 = P((u8*)alloc_chr_info(v41));
          goto LABEL_49;
        }
      }
      ++v37;
      v39 += 7;
    }
    while ( v37 < 0x55 );
    v42 = P((u8*)alloc_chr_info(((u64)(v38) << 32 | (u32)(v35))));
LABEL_49:
    mem<u32>(task__FPFP7task_st_vP7task_stUl + 48) = P(v42);
    mem<u16>(mem<u32>(task__FPFP7task_st_vP7task_stUl + 48) + 8) = P(mem<u16>(task__FPFP7task_st_vP7task_stUl + 150));
    mem<u16>(mem<u32>(task__FPFP7task_st_vP7task_stUl + 48) + 12) = 0;
    mem<u16>(mem<u32>(task__FPFP7task_st_vP7task_stUl + 48) + 14) = 1;
    set_chr_anim(P(mem<u32>(task__FPFP7task_st_vP7task_stUl + 48)));
    mem<u16>(task__FPFP7task_st_vP7task_stUl + 184) = P(at<u16>(a1, 24));
    mem<u16>(task__FPFP7task_st_vP7task_stUl + 186) = P(at<u16>(a1, 26));
    v43 = mem<u16>(task__FPFP7task_st_vP7task_stUl + 62) + 1;
    mem<u16>(task__FPFP7task_st_vP7task_stUl + 62) = P(v43);
    if ( v43 == mem<s16>(task__FPFP7task_st_vP7task_stUl + 60) )
      mem<u16>(task__FPFP7task_st_vP7task_stUl + 62) = 0;
    mem<u32>(task__FPFP7task_st_vP7task_stUl + 160) = 0;
    mem<u32>(task__FPFP7task_st_vP7task_stUl + 164) = 0;
    mem<f32>(task__FPFP7task_st_vP7task_stUl + 168) = mem<f32>(task__FPFP7task_st_vP7task_stUl + 68);
    mem<f32>(task__FPFP7task_st_vP7task_stUl + 172) = mem<f32>(task__FPFP7task_st_vP7task_stUl + 76);
    mem<f32>(task__FPFP7task_st_vP7task_stUl + 176) = mem<f32>(task__FPFP7task_st_vP7task_stUl + 156);
    entry_clg_circle(P((u8*)(task__FPFP7task_st_vP7task_stUl + 160)));
    v44 = 0;
    mem<u16>(task__FPFP7task_st_vP7task_stUl + 192) = -1;
    do
    {
      { u64 id_ = name2id(P(mem<u32>(task__FPFP7task_st_vP7task_stUl + 52))); v45 = (u32)(id_ >> 32); v46 = (u32)id_; }
      v47 = v46;
      v48 = name2id(P((char*)mem<u32>(v36)));
      if ( v48 == ((u64)(v45) << 32 | (u32)(v47)) )
        mem<u16>(task__FPFP7task_st_vP7task_stUl + 192) = P(mem<u16>(reinterpret_cast<u8*>(v36) + 8));
      ++v44;
      v36 += 7;
    }
    while ( v44 < 0x55 );
    v49 = mem<s16>(task__FPFP7task_st_vP7task_stUl + 192);
    result = mem<u32>(task__FPFP7task_st_vP7task_stUl + 48) + 24;
    if ( (v49 & 0x8000u) == 0 )
    {
      mem<u16>(task__FPFP7task_st_vP7task_stUl + 188) = P(mem<u16>(result + 12 * v49));
      result += 12 * mem<s16>(task__FPFP7task_st_vP7task_stUl + 192);
      mem<u16>(task__FPFP7task_st_vP7task_stUl + 190) = P(mem<u16>(result + 2));
    }
    mem<u32>(task__FPFP7task_st_vP7task_stUl + 180) = 0;
    mem<u32>(task__FPFP7task_st_vP7task_stUl + 32) = 0;
    mem<u32>(task__FPFP7task_st_vP7task_stUl + 36) = 0;
    mem<u16>(task__FPFP7task_st_vP7task_stUl + 200) = 0;
    mem<u8>(task__FPFP7task_st_vP7task_stUl + 24) = 0;
    mem<u8>(task__FPFP7task_st_vP7task_stUl + 25) = 0;
  }
  return result;
}
