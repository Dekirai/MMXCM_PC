// musyx.a: draft translation, see work/tools/dec2cpp.py.
#include "game/snd/snd.h"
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

// 802083B0 seqGetPrivateId
s32 seqGetPrivateId(s32 a1) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 i = 0;

  v2 = mem<s32>(gc<u8>(0x805AC2A4));
  v3 = a1 & 0x7FFFFFFF;
  while ( v2 )
  {
    if ( mem<u32>(v2 + 12) == v3 )
      return a1 & 0x80000000 | mem<u8>(v2 + 9);
    v2 = mem<u32>(v2);
  }
  for ( i = mem<s32>(gc<u8>(0x805AC2A0)); i; i = mem<u32>(i) )
  {
    if ( mem<u32>(i + 12) == v3 )
      return a1 & 0x80000000 | mem<u8>(i + 9);
  }
  return -1;
}

// 80208418 seqStartPlay
s32 seqStartPlay(s32 a1, s32 a2, u8* a3, u32* a4, s32 a5, char a6, s16 a7) {
    s32 v7 = 0;
    s32 result = 0;
    s32 v12 = 0;
    bool v13 = 0;
    s32 v14 = 0;
    u8 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 i = 0;
    s32 v20 = 0;
    s32 v21 = 0;
    u8 j = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    s32 k = 0;
    s32 v26 = 0;
    s32 v27 = 0;
    s32 v28 = 0;
    u8* v29 = nullptr;
    u8* v30 = nullptr;
    s32 v31 = 0;
    s32 v32 = 0;
    s32 m = 0;
    s32 v34 = 0;
    u32 v35 = 0;
    s32 v36 = 0;
    s32 v37 = 0;
    s32 v38 = 0;
    s32 v39 = 0;
    char* v40 = nullptr;
    u32* v41 = nullptr;
    u32* v42 = nullptr;
    u32* v43 = nullptr;
    s32 v44 = 0;
    char* v45 = nullptr;
    u8* v46 = nullptr;
    s32 v47 = 0;
    char* v48 = nullptr;
    u8* v49 = nullptr;
    s32 v50 = 0;
    char* v51 = nullptr;
    u8* v52 = nullptr;
    s32 v53 = 0;
    char* v54 = nullptr;
    s32 v55 = 0;
    s32 n = 0;
    s32 ii = 0;
    s32 v58 = 0;
    s32 v59 = 0;
    s32 v60 = 0;
    s32 v61 = 0;
    u16* v62 = nullptr;
    s32 v63 = 0;
    s32 v64 = 0;
    s32 v65 = 0;
    u32* v66 = nullptr;
    u32* jj = nullptr;
  v7 = mem<s32>(gc<u8>(0x805AC29C));
  if ( mem<s32>(gc<u8>(0x805AC29C)) )
  {
    v12 = mem<u32>(mem<s32>(gc<u8>(0x805AC29C)));
    mem<s32>(gc<u8>(0x805AC29C)) = P(mem<u32>(mem<s32>(gc<u8>(0x805AC29C))));
    if ( mem<s32>(gc<u8>(0x805AC29C)) )
      mem<u32>(v12 + 4) = 0;
    v13 = mem<s32>(gc<u8>(0x805AC2A4)) == 0;
    mem<u32>(v7) = mem<s32>(gc<u8>(0x805AC2A4));
    if ( !v13 )
      mem<u32>(mem<s32>(gc<u8>(0x805AC2A4)) + 4) = P(v7);
    mem<u32>(v7 + 4) = 0;
    mem<s32>(gc<u8>(0x805AC2A4)) = P(v7);
    mem<u8>(v7 + 8) = 1;
    mem<u32>(v7 + 5412) = 0;
    mem<u32>(v7 + 5468) = 0;
    mem<u32>(v7 + 5524) = 0;
    mem<u32>(v7 + 5580) = 0;
    mem<u32>(v7 + 5636) = 0;
    mem<u32>(v7 + 5692) = 0;
    mem<u32>(v7 + 5748) = 0;
    mem<u32>(v7 + 5804) = 0;
    mem<u32>(v7 + 5860) = 0;
    mem<u32>(v7 + 5916) = 0;
    mem<u32>(v7 + 5972) = 0;
    mem<u32>(v7 + 6028) = 0;
    mem<u32>(v7 + 6084) = 0;
    mem<u32>(v7 + 6140) = 0;
    mem<u32>(v7 + 6196) = 0;
    mem<u32>(v7 + 6252) = 0;
    v14 = mem<u8>(v7 + 9);
    v15 = 0;
    mem<u8>(v7 + 3840) = 0;
    mem<u32>(v7 + 16) = P(a1);
    mem<u32>(v7 + 148) = P(a2);
    mem<u32>(v7 + 280) = P(a4);
    mem<u16>(v7 + 10) = P(a7);
    v16 = mem<u32>(v7 + 16);
    while ( v15 < 0x80u )
    {
      mem<u8>(v7 + v15 + 20) = -1;
      mem<u8>(v7 + (u8)(v15 + 1) + 20) = -1;
      mem<u8>(v7 + (u8)(v15 + 2) + 20) = -1;
      mem<u8>(v7 + (u8)(v15 + 3) + 20) = -1;
      mem<u8>(v7 + (u8)(v15 + 4) + 20) = -1;
      mem<u8>(v7 + (u8)(v15 + 5) + 20) = -1;
      v17 = (u8)(v15 + 6) + 20;
      v18 = (u8)(v15 + 7);
      v15 += 8;
      mem<u8>(v7 + v17) = -1;
      mem<u8>(v7 + v18 + 20) = -1;
    }
    for ( i = 0; ; ++i )
    {
      v20 = mem<u8>(v16 + 4);
      if ( v20 == 255 )
        break;
      v16 += 6;
      mem<u8>(v7 + v20 + 20) = P(i);
    }
    v21 = mem<u32>(v7 + 148);
    for ( j = 0; j < 0x80u; j += 8 )
    {
      mem<u8>(v7 + j + 152) = -1;
      mem<u8>(v7 + (u8)(j + 1) + 152) = -1;
      mem<u8>(v7 + (u8)(j + 2) + 152) = -1;
      mem<u8>(v7 + (u8)(j + 3) + 152) = -1;
      mem<u8>(v7 + (u8)(j + 4) + 152) = -1;
      mem<u8>(v7 + (u8)(j + 5) + 152) = -1;
      v23 = (u8)(j + 6) + 152;
      v24 = (u8)(j + 7);
      mem<u8>(v7 + v23) = -1;
      mem<u8>(v7 + v24 + 152) = -1;
    }
    for ( k = 0; ; ++k )
    {
      v26 = mem<u8>(v21 + 4);
      if ( v26 == 255 )
        break;
      v21 += 6;
      mem<u8>(v7 + v26 + 152) = P(k);
    }
    v27 = 0;
    mem<u8>(v7 + 3792) = P(v14 + 23);
    v28 = 4;
    do
    {
      v29 = P((u8*)(v7 + v27 + 804));
      *v29 = mem<u8>(v7 + 3792);
      v29[1] = mem<u8>(v7 + 3792);
      v29[2] = mem<u8>(v7 + 3792);
      v29[3] = mem<u8>(v7 + 3792);
      v29[4] = mem<u8>(v7 + 3792);
      v29[5] = mem<u8>(v7 + 3792);
      v29[6] = mem<u8>(v7 + 3792);
      v29[7] = mem<u8>(v7 + 3792);
      v30 = P((u8*)(v7 + v27 + 812));
      v27 += 16;
      *v30 = mem<u8>(v7 + 3792);
      v30[1] = mem<u8>(v7 + 3792);
      v30[2] = mem<u8>(v7 + 3792);
      v30[3] = mem<u8>(v7 + 3792);
      v30[4] = mem<u8>(v7 + 3792);
      v30[5] = mem<u8>(v7 + 3792);
      v30[6] = mem<u8>(v7 + 3792);
      v30[7] = mem<u8>(v7 + 3792);
      --v28;
    }
    while ( v28 );
    mem<u8>(v7 + 3841) = P(a6);
    if ( a5 )
    {
      if ( (mem<u32>(a5) & 1) != 0 )
      {
        mem<u32>(v7 + 284) = P(mem<u32>(a5 + 4));
        mem<u32>(v7 + 288) = P(mem<u32>(a5 + 8));
      }
      else
      {
        mem<u32>(v7 + 284) = -1;
        mem<u32>(v7 + 288) = -1;
      }
      if ( (mem<u32>(a5) & 2) != 0 )
      {
        mem<u16>(v7 + 5434) = P(mem<u16>(a5 + 12));
        mem<u16>(v7 + 5490) = P(mem<u16>(a5 + 12));
        mem<u16>(v7 + 5546) = P(mem<u16>(a5 + 12));
        mem<u16>(v7 + 5602) = P(mem<u16>(a5 + 12));
        mem<u16>(v7 + 5658) = P(mem<u16>(a5 + 12));
        mem<u16>(v7 + 5714) = P(mem<u16>(a5 + 12));
        mem<u16>(v7 + 5770) = P(mem<u16>(a5 + 12));
        mem<u16>(v7 + 5826) = P(mem<u16>(a5 + 12));
        mem<u16>(v7 + 5882) = P(mem<u16>(a5 + 12));
        mem<u16>(v7 + 5938) = P(mem<u16>(a5 + 12));
        mem<u16>(v7 + 5994) = P(mem<u16>(a5 + 12));
        mem<u16>(v7 + 6050) = P(mem<u16>(a5 + 12));
        mem<u16>(v7 + 6106) = P(mem<u16>(a5 + 12));
        mem<u16>(v7 + 6162) = P(mem<u16>(a5 + 12));
        mem<u16>(v7 + 6218) = P(mem<u16>(a5 + 12));
        mem<u16>(v7 + 6274) = P(mem<u16>(a5 + 12));
      }
      else
      {
        mem<u16>(v7 + 5434) = 256;
        mem<u16>(v7 + 5490) = 256;
        mem<u16>(v7 + 5546) = 256;
        mem<u16>(v7 + 5602) = 256;
        mem<u16>(v7 + 5658) = 256;
        mem<u16>(v7 + 5714) = 256;
        mem<u16>(v7 + 5770) = 256;
        mem<u16>(v7 + 5826) = 256;
        mem<u16>(v7 + 5882) = 256;
        mem<u16>(v7 + 5938) = 256;
        mem<u16>(v7 + 5994) = 256;
        mem<u16>(v7 + 6050) = 256;
        mem<u16>(v7 + 6106) = 256;
        mem<u16>(v7 + 6162) = 256;
        mem<u16>(v7 + 6218) = 256;
        mem<u16>(v7 + 6274) = 256;
      }
      if ( (mem<u32>(a5) & 8) != 0 )
      {
        v31 = 0;
        v32 = 0;
        while ( v31 < mem<u8>(a5 + 18) )
        {
          mem<u8>(v7 + mem<u8>(mem<u32>(a5 + 20) + v32) + 804) = P(mem<u8>(mem<u32>(a5 + 20) + v32 + 1));
          synthSetMusicVolumeType(P((f32*)mem<u8>(mem<u32>(a5 + 20) + v32 + 1)), 0);
          v32 += 2;
          ++v31;
        }
      }
      if ( (mem<u32>(a5) & 4) != 0 )
      {
        synthVolume(mem<u8>(a5 + 16), mem<u16>(a5 + 14), mem<u8>(v7 + 3792), 0, -1);
        for ( m = 0; m < mem<u8>(a5 + 24); ++m )
          synthVolume(mem<u8>(a5 + 16), mem<u16>(a5 + 14), mem<u8>(mem<u32>(a5 + 28) + m), 0, -1);
      }
    }
    else
    {
      mem<u32>(v7 + 284) = -1;
      mem<u32>(v7 + 288) = -1;
      mem<u16>(v7 + 5434) = 256;
      mem<u16>(v7 + 5490) = 256;
      mem<u16>(v7 + 5546) = 256;
      mem<u16>(v7 + 5602) = 256;
      mem<u16>(v7 + 5658) = 256;
      mem<u16>(v7 + 5714) = 256;
      mem<u16>(v7 + 5770) = 256;
      mem<u16>(v7 + 5826) = 256;
      mem<u16>(v7 + 5882) = 256;
      mem<u16>(v7 + 5938) = 256;
      mem<u16>(v7 + 5994) = 256;
      mem<u16>(v7 + 6050) = 256;
      mem<u16>(v7 + 6106) = 256;
      mem<u16>(v7 + 6162) = 256;
      mem<u16>(v7 + 6218) = 256;
      mem<u16>(v7 + 6274) = 256;
      synthVolume(0x7Fu, 0, mem<u8>(v7 + 3792), 0, -1);
    }
    if ( (s32)mem<u32>(a4 + (4)) >= 0 )
      mem<u32>(v7 + 5380) = 0;
    else
      mem<u32>(v7 + 5380) = P((char*)a4 + mem<u32>(a4 + (21)));
    v34 = mem<u32>(a4 + (4));
    v35 = v34 & 0xFFFFFFF;
    if ( (v34 & 0x40000000) == 0 )
      v35 = v34 << 10;
    v36 = 0;
    v37 = v7;
    do
    {
      mem<u32>(v37 + 5392) = P(v35);
      synthSetBpm(v35 >> 10, v14, (u8)v36);
      v38 = mem<u32>(a4 + (3));
      if ( v38 )
      {
        mem<u32>(v37 + 5384) = P((char*)a4 + v38);
        mem<u32>(v37 + 5388) = P(mem<u32>(v37 + 5384));
      }
      else
      {
        mem<u32>(v37 + 5384) = 0;
      }
      mem<u8>(v37 + 5438) = 0;
      ++v36;
      mem<u16>(v37 + 5436) = 0;
      v37 += 56;
    }
    while ( v36 < 16 );
    v39 = 0;
    v40 = P(P(gc<u8>(0x805883FC)));
    v41 = P((u32*)((char*)a4 + mem<u32>(a4)));
    v42 = P((u32*)v7);
    v43 = P((u32*)v7);
    v44 = 16;
    do
    {
      *v40 = 127;
      mem<u32>(v42 + (219)) = 0;
      if ( mem<u32>(v41) )
      {
        v45 = P((char*)a4 + mem<u32>(v41));
        mem<u32>(v43 + (73)) = P(v45);
        mem<u32>(v43 + (74)) = P(v45);
      }
      else
      {
        mem<u32>(v43 + (73)) = 0;
        mem<u32>(v43 + (74)) = 0;
      }
      v46 = P(v40 + 1);
      *v46 = 127;
      mem<u32>(v42 + (230)) = 0;
      v47 = mem<u32>(v41 + (1));
      if ( v47 )
      {
        v48 = P((char*)a4 + v47);
        mem<u32>(v43 + (75)) = P(v48);
        mem<u32>(v43 + (76)) = P(v48);
      }
      else
      {
        mem<u32>(v43 + (75)) = 0;
        mem<u32>(v43 + (76)) = 0;
      }
      v49 = P(v46 + 1);
      *v49 = 127;
      mem<u32>(v42 + (241)) = 0;
      v50 = mem<u32>(v41 + (2));
      if ( v50 )
      {
        v51 = P((char*)a4 + v50);
        mem<u32>(v43 + (77)) = P(v51);
        mem<u32>(v43 + (78)) = P(v51);
      }
      else
      {
        mem<u32>(v43 + (77)) = 0;
        mem<u32>(v43 + (78)) = 0;
      }
      v52 = P(v49 + 1);
      *v52 = 127;
      mem<u32>(v42 + (252)) = 0;
      v53 = mem<u32>(v41 + (3));
      if ( v53 )
      {
        v54 = P((char*)a4 + v53);
        mem<u32>(v43 + (79)) = P(v54);
        mem<u32>(v43 + (80)) = P(v54);
      }
      else
      {
        mem<u32>(v43 + (79)) = 0;
        mem<u32>(v43 + (80)) = 0;
      }
      v40 = P(v52 + 1);
      v42 += 44;
      v41 += 4;
      v43 += 8;
      v39 += 3;
      --v44;
    }
    while ( v44 );
    v55 = 0;
    mem<u32>(v7 + 3684) = 0;
    mem<u32>(v7 + 3688) = 0;
    mem<u32>(v7 + 3692) = 0;
    do
      inpResetMidiCtrl((u8)v55++, v14, 1);
    while ( v55 < 16 );
    mem<u16>(v7 + 3696) = -1;
    mem<u16>(v7 + 3702) = -1;
    mem<u16>(v7 + 3708) = -1;
    mem<u16>(v7 + 3714) = -1;
    mem<u16>(v7 + 3720) = -1;
    mem<u16>(v7 + 3726) = -1;
    mem<u16>(v7 + 3732) = -1;
    mem<u16>(v7 + 3738) = -1;
    mem<u16>(v7 + 3744) = -1;
    mem<u16>(v7 + 3750) = -1;
    mem<u16>(v7 + 3756) = -1;
    mem<u16>(v7 + 3762) = -1;
    mem<u16>(v7 + 3768) = -1;
    mem<u16>(v7 + 3774) = -1;
    mem<u16>(v7 + 3780) = -1;
    mem<u16>(v7 + 3786) = -1;
    for ( n = 0; n < 16; ++n )
      inpResetChannelDefaults(n, v14);
    if ( a3 )
    {
      for ( ii = 0; ii < 16; ++ii )
      {
        v58 = a3[4];
        mem<u16>((char*)(gc<u8>(0x805878A8) + 2 * (16 * mem<s32>(gc<u8>(0x805AC290)))) + ((2 * ii) & 0x1FE)) = -1;
        if ( (u8)ii == 9 )
        {
          v61 = mem<u8>(v7 + v58 + 152);
          if ( v61 != 255 )
          {
            mem<u16>(v7 + 3750) = P(mem<u16>(mem<u32>(v7 + 148) + 6 * v61));
            mem<u8>(v7 + 3752) = P(mem<u8>(mem<u32>(v7 + 148) + 6 * v61 + 2));
            mem<u8>(v7 + 3753) = P(mem<u8>(mem<u32>(v7 + 148) + 6 * v61 + 3));
            mem<u8>(v7 + 3754) = P(v61);
          }
        }
        else
        {
          v59 = mem<u8>(v7 + v58 + 20);
          if ( v59 != 255 )
          {
            v60 = v7 + 6 * (u8)ii;
            mem<u16>(v60 + 3696) = P(mem<u16>(mem<u32>(v7 + 16) + 6 * v59));
            mem<u8>(v60 + 3698) = P(mem<u8>(mem<u32>(v7 + 16) + 6 * v59 + 2));
            mem<u8>(v60 + 3699) = P(mem<u8>(mem<u32>(v7 + 16) + 6 * v59 + 3));
            mem<u8>(v60 + 3700) = P(v59);
          }
        }
        inpSetMidiCtrl(7, ii, v14, a3[5]);
        inpSetMidiCtrl(10, ii, v14, a3[6]);
        inpSetMidiCtrl(91, ii, v14, a3[7]);
        inpSetMidiCtrl(93, ii, v14, a3[8]);
        a3 += 5;
      }
    }
    v62 = P(P(gc<u8>(0x805878A8) + 2 * (16 * v14)));
    mem<u16>(v62) = -1;
    mem<u16>(v62 + (1)) = -1;
    mem<u16>(v62 + (2)) = -1;
    mem<u16>(v62 + (3)) = -1;
    mem<u16>(v62 + (4)) = -1;
    mem<u16>(v62 + (5)) = -1;
    mem<u16>(v62 + (6)) = -1;
    mem<u16>(v62 + (7)) = -1;
    mem<u16>(v62 + (8)) = -1;
    mem<u16>(v62 + (9)) = -1;
    mem<u16>(v62 + (10)) = -1;
    mem<u16>(v62 + (11)) = -1;
    mem<u16>(v62 + (12)) = -1;
    mem<u16>(v62 + (13)) = -1;
    mem<u16>(v62 + (14)) = -1;
    mem<u16>(v62 + (15)) = -1;
    v63 = v7;
    v64 = 2;
    do
    {
      mem<u32>(v63 + 5420) = 0;
      mem<u32>(v63 + 5416) = 0;
      mem<u32>(v63 + 5428) = 0;
      mem<u32>(v63 + 5424) = 0;
      mem<u8>(v63 + 5432) = 0;
      mem<u32>(v63 + 5476) = 0;
      mem<u32>(v63 + 5472) = 0;
      mem<u32>(v63 + 5484) = 0;
      mem<u32>(v63 + 5480) = 0;
      mem<u8>(v63 + 5488) = 0;
      mem<u32>(v63 + 5532) = 0;
      mem<u32>(v63 + 5528) = 0;
      mem<u32>(v63 + 5540) = 0;
      mem<u32>(v63 + 5536) = 0;
      mem<u8>(v63 + 5544) = 0;
      mem<u32>(v63 + 5588) = 0;
      mem<u32>(v63 + 5584) = 0;
      mem<u32>(v63 + 5596) = 0;
      mem<u32>(v63 + 5592) = 0;
      mem<u8>(v63 + 5600) = 0;
      mem<u32>(v63 + 5644) = 0;
      mem<u32>(v63 + 5640) = 0;
      mem<u32>(v63 + 5652) = 0;
      mem<u32>(v63 + 5648) = 0;
      mem<u8>(v63 + 5656) = 0;
      mem<u32>(v63 + 5700) = 0;
      mem<u32>(v63 + 5696) = 0;
      mem<u32>(v63 + 5708) = 0;
      mem<u32>(v63 + 5704) = 0;
      mem<u8>(v63 + 5712) = 0;
      mem<u32>(v63 + 5756) = 0;
      mem<u32>(v63 + 5752) = 0;
      mem<u32>(v63 + 5764) = 0;
      mem<u32>(v63 + 5760) = 0;
      mem<u8>(v63 + 5768) = 0;
      mem<u32>(v63 + 5812) = 0;
      mem<u32>(v63 + 5808) = 0;
      mem<u32>(v63 + 5820) = 0;
      mem<u32>(v63 + 5816) = 0;
      mem<u8>(v63 + 5824) = 0;
      v63 += 448;
      --v64;
    }
    while ( v64 );
    mem<u8>(v7 + 3842) = 0;
    if ( a5 && (mem<u32>(a5) & 0x10) != 0 )
      StartPause(v7);
    v65 = mem<s32>(gc<u8>(0x805AC298));
    mem<s32>(gc<u8>(0x805AC298)) = P(v7);
    InitTrackEvents();
    mem<s32>(gc<u8>(0x805AC298)) = P(v65);
    do
    {
      result = mem<s32>(gc<u8>(0x805AC288));
      v66 = P((u32*)mem<s32>(gc<u8>(0x805AC2A4)));
      mem<s32>(gc<u8>(0x805AC288)) = P((mem<s32>(gc<u8>(0x805AC288)) + 1) & 0x7FFFFFFF);
      while ( v66 )
      {
        if ( mem<u32>(v66 + (3)) == result )
        {
          result = -1;
          break;
        }
        v66 = P((u32*)mem<u32>(v66));
      }
      for ( jj = (u32*)mem<s32>(gc<u8>(0x805AC2A0)); jj; jj = (u32*)mem<u32>(jj) )
      {
        if ( mem<u32>(jj + (3)) == result )
        {
          result = -1;
          break;
        }
      }
    }
    while ( result == -1 );
    mem<s32>(gc<u8>(0x8057B468) + 4 * (1570 * v14 + 3)) = P(result);
  }
  else
  {
    result = -1;
  }
  return result;
}

// 80208EE4 StartPause
s32 StartPause(s32 a1) {
    u32* v1 = nullptr;
    bool v2 = 0;

  v1 = P(mem<u32>(a1 + 4));
  if ( v1 )
    mem<u32>(v1) = P(mem<u32>(a1));
  else
    mem<s32>(gc<u8>(0x805AC2A4)) = P(mem<u32>(a1));
  if ( mem<u32>(a1) )
    mem<u32>(mem<u32>(a1) + 4) = P(mem<u32>(a1 + 4));
  v2 = mem<s32>(gc<u8>(0x805AC2A0)) == 0;
  mem<u32>(a1) = mem<s32>(gc<u8>(0x805AC2A0));
  if ( !v2 )
    mem<u32>(mem<s32>(gc<u8>(0x805AC2A0)) + 4) = P(a1);
  mem<u32>(a1 + 4) = 0;
  mem<s32>(gc<u8>(0x805AC2A0)) = P(a1);
  mem<u8>(a1 + 8) = 2;
  return a1;
}

// 80208F48 seqPause
s32 seqPause(s32 a1) {
    s32 v1 = 0;
    s32 i = 0;
    s32 v3 = 0;
    s32 j = 0;
    s32 v5 = 0;
    u32* v6 = nullptr;
    u32* v7 = nullptr;
    bool v8 = 0;
    u32 v9 = 0;
    u32* v10 = nullptr;
    u32* k = nullptr;
    u32* m = nullptr;
    u32* v13 = nullptr;
    u32* v14 = nullptr;
    u32* v15 = nullptr;

  v1 = a1 & 0x7FFFFFFF;
  for ( i = mem<s32>(gc<u8>(0x805AC2A4)); i; i = mem<u32>(i) )
  {
    if ( mem<u32>(i + 12) == v1 )
    {
      v3 = a1 & 0x80000000 | mem<u8>(i + 9);
      goto LABEL_12;
    }
  }
  for ( j = mem<s32>(gc<u8>(0x805AC2A0)); j; j = mem<u32>(j) )
  {
    if ( mem<u32>(j + 12) == v1 )
    {
      v3 = a1 & 0x80000000 | mem<u8>(j + 9);
      goto LABEL_12;
    }
  }
  v3 = -1;
LABEL_12:
  if ( v3 != -1 )
  {
    if ( v3 < 0 )
    {
      a1 = (s32)(gc<u8>(0x8057B468) + 4 * (1570 * (v3 & 0x7FFFFFFF)));
      if ( mem<u8>(a1 + 8) )
        mem<u8>(a1 + 3834) |= 8u;
    }
    else
    {
      v5 = 1570 * v3;
      a1 = (s32)(gc<u8>(0x80580000));
      v6 = P(P(gc<u8>(0x8057B468) + 4 * (v5)));
      if ( hibyte(mem<s32>(gc<u8>(0x8057B468) + 4 * (v5 + 2))) == 1 )
      {
        v7 = P((u32*)mem<u32>(v6 + (1)));
        if ( v7 )
          mem<u32>(v7) = P(mem<u32>(v6));
        else
          mem<s32>(gc<u8>(0x805AC2A4)) = P(mem<u32>(v6));
        if ( mem<u32>(v6) )
          mem<u32>(mem<u32>(v6) + 4) = P(mem<u32>(v6 + (1)));
        a1 = mem<s32>(gc<u8>(0x805AC2A0));
        v8 = mem<s32>(gc<u8>(0x805AC2A0)) == 0;
        mem<u32>(v6) = P(mem<s32>(gc<u8>(0x805AC2A0)));
        if ( !v8 )
          mem<u32>(a1 + 4) = P(v6);
        v9 = 0;
        mem<u32>(v6 + (1)) = 0;
        v10 = P(P(gc<u8>(0x8057B468) + 4 * (v5)));
        mem<s32>(gc<u8>(0x805AC2A0)) = P((s32)(gc<u8>(0x8057B468) + 4 * (v5)));
        mem<u8>(reinterpret_cast<u8*>(v6) + 8) = 2;
        do
        {
          for ( k = (u32*)mem<u32>(v10 + (921)); k; k = (u32*)mem<u32>(k) )
            a1 = voiceKillSound(P(mem<u32>(k + (2))));
          ++v9;
          ++v10;
        }
        while ( v9 < 2 );
        for ( m = (u32*)mem<u32>(v6 + (923)); m; m = (u32*)mem<u32>(m) )
          a1 = voiceKillSound(P(mem<u32>(m + (2))));
        v13 = P((u32*)mem<u32>(v6 + (921)));
        if ( v13 )
        {
          while ( mem<u32>(v13) )
            v13 = P((u32*)mem<u32>(v13));
          if ( mem<s32>(gc<u8>(0x805AC294)) )
          {
            mem<u32>(v13) = P(mem<s32>(gc<u8>(0x805AC294)));
            a1 = mem<s32>(gc<u8>(0x805AC294));
            mem<u32>(mem<s32>(gc<u8>(0x805AC294)) + 4) = P(v13);
          }
          mem<s32>(gc<u8>(0x805AC294)) = P(mem<u32>(v6 + (921)));
          mem<u32>(v6 + (921)) = 0;
        }
        v14 = P((u32*)mem<u32>(v6 + (922)));
        if ( v14 )
        {
          while ( mem<u32>(v14) )
            v14 = P((u32*)mem<u32>(v14));
          if ( mem<s32>(gc<u8>(0x805AC294)) )
          {
            mem<u32>(v14) = P(mem<s32>(gc<u8>(0x805AC294)));
            a1 = mem<s32>(gc<u8>(0x805AC294));
            mem<u32>(mem<s32>(gc<u8>(0x805AC294)) + 4) = P(v14);
          }
          mem<s32>(gc<u8>(0x805AC294)) = P(mem<u32>(v6 + (922)));
          mem<u32>(v6 + (922)) = 0;
        }
        v15 = P((u32*)mem<u32>(v6 + (923)));
        if ( v15 )
        {
          while ( mem<u32>(v15) )
            v15 = P((u32*)mem<u32>(v15));
          if ( mem<s32>(gc<u8>(0x805AC294)) )
          {
            mem<u32>(v15) = P(mem<s32>(gc<u8>(0x805AC294)));
            mem<u32>(mem<s32>(gc<u8>(0x805AC294)) + 4) = P(v15);
          }
          a1 = mem<u32>(v6 + (923));
          mem<s32>(gc<u8>(0x805AC294)) = P(a1);
          mem<u32>(v6 + (923)) = 0;
        }
      }
    }
  }
  return a1;
}

// 802091C4 seqStop
s32 seqStop(s32 a1) {
    s32 v1 = 0;
    s32 v2 = 0;
    s32 v3 = 0;
    s32 i = 0;
    s32 v5 = 0;
    u32* v6 = nullptr;
    u32* v7 = nullptr;
    u32 v8 = 0;
    u32* v9 = nullptr;
    u32* j = nullptr;
    u32* k = nullptr;
    u32* v12 = nullptr;
    u32* v13 = nullptr;
    u32* v14 = nullptr;
    u32* v15 = nullptr;
    u32* v16 = nullptr;
    s32 v17 = 0;
  v1 = mem<s32>(gc<u8>(0x805AC2A4));
  v2 = a1 & 0x7FFFFFFF;
  while ( v1 )
  {
    if ( mem<u32>(v1 + 12) == v2 )
    {
      v3 = a1 & 0x80000000 | mem<u8>(v1 + 9);
      goto LABEL_12;
    }
    v1 = mem<u32>(v1);
  }
  for ( i = mem<s32>(gc<u8>(0x805AC2A0)); i; i = mem<u32>(i) )
  {
    if ( mem<u32>(i + 12) == v2 )
    {
      v3 = a1 & 0x80000000 | mem<u8>(i + 9);
      goto LABEL_12;
    }
  }
  v3 = -1;
LABEL_12:
  if ( v3 != -1 )
  {
    if ( v3 < 0 )
    {
      a1 = (s32)(gc<u8>(0x8057B468) + 4 * (1570 * (v3 & 0x7FFFFFFF)));
      if ( mem<u8>(a1 + 8) )
        mem<u32>(a1 + 3836) = 0;
    }
    else
    {
      v5 = 1570 * v3;
      v6 = P(P(gc<u8>(0x8057B468) + 4 * (1570 * v3)));
      if ( mem<u8>(reinterpret_cast<u8*>(v6) + 8) == 2 )
      {
        v16 = P((u32*)mem<u32>(v6 + (1)));
        if ( v16 )
          mem<u32>(v16) = P(mem<u32>(v6));
        else
          mem<s32>(gc<u8>(0x805AC2A0)) = P(mem<u32>(v6));
      }
      else if ( mem<u8>(reinterpret_cast<u8*>(v6) + 8) < 2u && mem<u8>(reinterpret_cast<u8*>(v6) + 8) )
      {
        v7 = P((u32*)mem<u32>(v6 + (1)));
        if ( v7 )
          mem<u32>(v7) = P(mem<u32>(v6));
        else
          mem<s32>(gc<u8>(0x805AC2A4)) = P(mem<u32>(v6));
        v8 = 0;
        v9 = P(P(gc<u8>(0x8057B468) + 4 * (1570 * v3)));
        do
        {
          for ( j = (u32*)mem<u32>(v9 + (921)); j; j = (u32*)mem<u32>(j) )
            voiceKillSound(P(mem<u32>(j + (2))));
          ++v8;
          ++v9;
        }
        while ( v8 < 2 );
        v12 = P(P(gc<u8>(0x8057B468) + 4 * (v5 + 923)));
        for ( k = (u32*)mem<u32>(v12); k; k = (u32*)mem<u32>(k) )
          voiceKillSound(P(mem<u32>(k + (2))));
        v13 = P((u32*)mem<u32>(v6 + (921)));
        if ( v13 )
        {
          while ( mem<u32>(v13) )
            v13 = P((u32*)mem<u32>(v13));
          if ( mem<s32>(gc<u8>(0x805AC294)) )
          {
            mem<u32>(v13) = P(mem<s32>(gc<u8>(0x805AC294)));
            mem<u32>(mem<s32>(gc<u8>(0x805AC294)) + 4) = P(v13);
          }
          mem<s32>(gc<u8>(0x805AC294)) = P(mem<u32>(v6 + (921)));
          mem<u32>(v6 + (921)) = 0;
        }
        v14 = P((u32*)mem<u32>(v6 + (922)));
        if ( v14 )
        {
          while ( mem<u32>(v14) )
            v14 = P((u32*)mem<u32>(v14));
          if ( mem<s32>(gc<u8>(0x805AC294)) )
          {
            mem<u32>(v14) = P(mem<s32>(gc<u8>(0x805AC294)));
            mem<u32>(mem<s32>(gc<u8>(0x805AC294)) + 4) = P(v14);
          }
          mem<s32>(gc<u8>(0x805AC294)) = P(mem<u32>(v6 + (922)));
          mem<u32>(v6 + (922)) = 0;
        }
        v15 = P((u32*)mem<u32>(v12));
        if ( mem<u32>(v12) )
        {
          while ( mem<u32>(v15) )
            v15 = P((u32*)mem<u32>(v15));
          if ( mem<s32>(gc<u8>(0x805AC294)) )
          {
            mem<u32>(v15) = P(mem<s32>(gc<u8>(0x805AC294)));
            mem<u32>(mem<s32>(gc<u8>(0x805AC294)) + 4) = P(v15);
          }
          mem<s32>(gc<u8>(0x805AC294)) = P(mem<u32>(v12));
          mem<u32>(v12) = 0;
        }
      }
      if ( mem<u32>(v6) )
        mem<u32>(mem<u32>(v6) + 4) = P(mem<u32>(v6 + (1)));
      v17 = mem<s32>(gc<u8>(0x805AC29C));
      mem<u8>(reinterpret_cast<u8*>(v6) + 8) = 0;
      if ( v17 )
        mem<u32>(v17 + 4) = P(v6);
      a1 = mem<s32>(gc<u8>(0x805AC29C));
      mem<u32>(v6) = P(mem<s32>(gc<u8>(0x805AC29C)));
      mem<u32>(v6 + (1)) = 0;
      mem<s32>(gc<u8>(0x805AC29C)) = P((s32)v6);
    }
  }
  return a1;
}

// 80209474 seqKillAllInstances
s32 seqKillAllInstances() {
    u32* i = nullptr;
    s32 result = 0;
    u32* j = nullptr;

  for ( i = (u32*)mem<s32>(gc<u8>(0x805AC2A4)); i; i = (u32*)mem<u32>(i) )
    result = seqStop(P(mem<u32>(i + (3))));
  for ( j = (u32*)mem<s32>(gc<u8>(0x805AC2A0)); j; j = (u32*)mem<u32>(j) )
    result = seqStop(P(mem<u32>(j + (3))));
  return result;
}

// 802094D0 seqKillInstancesByGroupID
s32 seqKillInstancesByGroupID(s32 a1) {
    s32 v1 = 0;
    u16 v2 = 0;
    s32 i = 0;
    s32 j = 0;

  v1 = (u16)a1;
  v2 = a1;
  for ( i = mem<s32>(gc<u8>(0x805AC2A4)); i; i = mem<u32>(i) )
  {
    if ( mem<u16>(i + 10) == v1 )
      a1 = seqStop(P(mem<u32>(i + 12)));
  }
  for ( j = mem<s32>(gc<u8>(0x805AC2A0)); j; j = mem<u32>(j) )
  {
    if ( mem<u16>(j + 10) == v2 )
      a1 = seqStop(P(mem<u32>(j + 12)));
  }
  return a1;
}

// 80209560 seqSpeed
u32* seqSpeed(s32 a1, s16 a2) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 i = 0;
    u32* result = nullptr;

  v2 = mem<s32>(gc<u8>(0x805AC2A4));
  v3 = a1 & 0x7FFFFFFF;
  while ( v2 )
  {
    if ( mem<u32>(v2 + 12) == v3 )
    {
      v4 = a1 & 0x80000000 | mem<u8>(v2 + 9);
      goto LABEL_12;
    }
    v2 = mem<u32>(v2);
  }
  for ( i = mem<s32>(gc<u8>(0x805AC2A0)); i; i = mem<u32>(i) )
  {
    if ( mem<u32>(i + 12) == v3 )
    {
      v4 = a1 & 0x80000000 | mem<u8>(i + 9);
      goto LABEL_12;
    }
  }
  v4 = -1;
LABEL_12:
  if ( v4 < 0 )
  {
    result = P(P(gc<u8>(0x8057B468) + 4 * (1570 * (v4 & 0x7FFFFFFF))));
    mem<u8>(reinterpret_cast<u8*>(result) + 3834) |= 0x20u;
    mem<u16>(reinterpret_cast<u8*>(result) + 3832) = P(a2);
  }
  else
  {
    result = P(P(gc<u8>(0x8057B468) + 4 * (1570 * v4)));
    mem<u16>(reinterpret_cast<u8*>(result) + 5434) = P(a2);
    mem<u16>(reinterpret_cast<u8*>(result) + 5490) = P(a2);
    mem<u16>(reinterpret_cast<u8*>(result) + 5546) = P(a2);
    mem<u16>(reinterpret_cast<u8*>(result) + 5602) = P(a2);
    mem<u16>(reinterpret_cast<u8*>(result) + 5658) = P(a2);
    mem<u16>(reinterpret_cast<u8*>(result) + 5714) = P(a2);
    mem<u16>(reinterpret_cast<u8*>(result) + 5770) = P(a2);
    mem<u16>(reinterpret_cast<u8*>(result) + 5826) = P(a2);
    mem<u16>(reinterpret_cast<u8*>(result) + 5882) = P(a2);
    mem<u16>(reinterpret_cast<u8*>(result) + 5938) = P(a2);
    mem<u16>(reinterpret_cast<u8*>(result) + 5994) = P(a2);
    mem<u16>(reinterpret_cast<u8*>(result) + 6050) = P(a2);
    mem<u16>(reinterpret_cast<u8*>(result) + 6106) = P(a2);
    mem<u16>(reinterpret_cast<u8*>(result) + 6162) = P(a2);
    mem<u16>(reinterpret_cast<u8*>(result) + 6218) = P(a2);
    mem<u16>(reinterpret_cast<u8*>(result) + 6274) = P(a2);
  }
  return result;
}

// 80209644 seqContinue
u32* seqContinue(s32 a1) {
    s32 v1 = 0;
    s32 v2 = 0;
    s32 v3 = 0;
    s32 i = 0;
    u32* result = nullptr;
    u32* v6 = nullptr;
    u32* v7 = nullptr;
    s32 v8 = 0;
    bool v9 = 0;

  v1 = mem<s32>(gc<u8>(0x805AC2A4));
  v2 = a1 & 0x7FFFFFFF;
  while ( v1 )
  {
    if ( mem<u32>(v1 + 12) == v2 )
    {
      v3 = a1 & 0x80000000 | mem<u8>(v1 + 9);
      goto LABEL_12;
    }
    v1 = mem<u32>(v1);
  }
  for ( i = mem<s32>(gc<u8>(0x805AC2A0)); i; i = mem<u32>(i) )
  {
    if ( mem<u32>(i + 12) == v2 )
    {
      v3 = a1 & 0x80000000 | mem<u8>(i + 9);
      goto LABEL_12;
    }
  }
  v3 = -1;
LABEL_12:
  if ( v3 < 0 )
  {
    result = P(P(gc<u8>(0x8057B468) + 4 * (1570 * (v3 & 0x7FFFFFFF))));
    mem<u8>(reinterpret_cast<u8*>(result) + 3834) &= ~8u;
  }
  else
  {
    result = P(P(gc<u8>(0x80580000)));
    v6 = P(P(gc<u8>(0x8057B468) + 4 * (1570 * v3)));
    if ( mem<u8>(reinterpret_cast<u8*>(v6) + 8) == 2 )
    {
      v7 = P((u32*)mem<u32>(v6 + (1)));
      if ( v7 )
        mem<u32>(v7) = P(mem<u32>(v6));
      else
        mem<s32>(gc<u8>(0x805AC2A0)) = P(mem<u32>(v6));
      if ( mem<u32>(v6) )
        mem<u32>(mem<u32>(v6) + 4) = P(mem<u32>(v6 + (1)));
      v8 = mem<s32>(gc<u8>(0x805AC2A4));
      v9 = mem<s32>(gc<u8>(0x805AC2A4)) == 0;
      mem<u32>(v6) = P(mem<s32>(gc<u8>(0x805AC2A4)));
      if ( !v9 )
        mem<u32>(v8 + 4) = P(v6);
      mem<u32>(v6 + (1)) = 0;
      mem<s32>(gc<u8>(0x805AC2A4)) = P((s32)v6);
      mem<u8>(reinterpret_cast<u8*>(v6) + 8) = 1;
      return nullptr;
    }
  }
  return result;
}

// 8020974C seqMute
u32 seqMute(u32 a1, s32 a2, s32 a3) {
    s32 v3 = 0;
    u32 v4 = 0;
    s32 v5 = 0;
    s32 i = 0;

  v3 = mem<s32>(gc<u8>(0x805AC2A4));
  v4 = a1 & 0x7FFFFFFF;
  while ( v3 )
  {
    if ( mem<u32>(v3 + 12) == v4 )
    {
      v5 = a1 & 0x80000000 | mem<u8>(v3 + 9);
      goto LABEL_12;
    }
    v3 = mem<u32>(v3);
  }
  for ( i = mem<s32>(gc<u8>(0x805AC2A0)); i; i = mem<u32>(i) )
  {
    if ( mem<u32>(i + 12) == v4 )
    {
      v5 = a1 & 0x80000000 | mem<u8>(i + 9);
      goto LABEL_12;
    }
  }
  v5 = -1;
LABEL_12:
  if ( v5 != -1 )
  {
    if ( v5 < 0 )
    {
      a1 = (u32)(gc<u8>(0x8057B468) + 4 * (1570 * (v5 & 0x7FFFFFFF)));
      mem<u8>(a1 + 3834) |= 0x10u;
      mem<u32>(a1 + 3824) = P(a2);
      mem<u32>(a1 + 3828) = P(a3);
    }
    else
    {
      a1 = (u32)(gc<u8>(0x8057B468) + 4 * (1570 * v5));
      mem<u32>(a1 + 284) = P(a2);
      mem<u32>(a1 + 288) = P(a3);
    }
  }
  return a1;
}

// 80209808 seqVolume
s32 seqVolume(s32 a1, s32 a2, s32 a3, char a4) {
    s32 v4 = 0;
    u8 v5 = 0;
    u16 v6 = 0;
    s32 v7 = 0;
    s32 result = 0;
    s32 i = 0;
    s32 v10 = 0;
    u32 v11 = 0;
    u32* v12 = nullptr;
    u8* v13 = nullptr;
    s32 v14 = 0;
  v4 = mem<s32>(gc<u8>(0x805AC2A4));
  v5 = a1;
  v6 = a2;
  v7 = a3 & 0x7FFFFFFF;
  while ( v4 )
  {
    if ( mem<u32>(v4 + 12) == v7 )
    {
      result = a3 & 0x80000000 | mem<u8>(v4 + 9);
      goto LABEL_12;
    }
    v4 = mem<u32>(v4);
  }
  for ( i = mem<s32>(gc<u8>(0x805AC2A0)); i; i = mem<u32>(i) )
  {
    if ( mem<u32>(i + 12) == v7 )
    {
      result = a3 & 0x80000000 | mem<u8>(i + 9);
      goto LABEL_12;
    }
  }
  result = -1;
LABEL_12:
  if ( result != -1 )
  {
    if ( result < 0 )
    {
      if ( (a4 & 0xF) == 2 )
      {
        result = (signed int)(gc<u8>(0x8057B468) + 4 * (1570 * (result & 0x7FFFFFFF)));
        mem<u8>(result + 3834) |= 8u;
        mem<u8>(result + 3820) = P(v5);
      }
      else if ( (a4 & 0xFu) >= 2 )
      {
        if ( (a4 & 0xFu) < 4 )
        {
          result = (signed int)(gc<u8>(0x8057B468) + 4 * (1570 * (result & 0x7FFFFFFF)));
          mem<u8>(result + 3834) |= 0x80u;
          mem<u8>(result + 3820) = P(v5);
        }
      }
      else
      {
        result = (signed int)(gc<u8>(0x8057B468) + 4 * (1570 * (result & 0x7FFFFFFF)));
        if ( (a4 & 0xF) != 0 )
          mem<u32>(result + 3836) = 0;
        else
          mem<u8>(result + 3820) = P(v5);
      }
    }
    else
    {
      v10 = 1570 * result;
      synthVolume(v5, v6, hibyte(mem<s32>(gc<u8>(0x8057B468) + 4 * (1570 * result + 948))), a4, a3);
      result = (signed int)(gc<u8>(0x80580000));
      v11 = 0;
      v12 = P(P(gc<u8>(0x8057B468) + 4 * (v10)));
      v13 = P((u8*)(gc<u8>(0x8057B468) + 4 * (v10 + 948)));
      do
      {
        v14 = mem<u8>(reinterpret_cast<u8*>(v12) + 804);
        if ( v14 != *v13 )
          result = (signed int)synthVolume(v5, v6, v14, 0, -1);
        ++v11;
        v12 = P((u32*)((char*)v12 + 1));
      }
      while ( v11 < 0x40 );
    }
  }
  return result;
}

// 802099D4 seqCrossFade
s32 seqCrossFade(s32* a1, s32* a2, char a3) {
    BeFrame frame_(80);  // original stack layout
    auto v84 = frame_.array<u32>(8);
    auto v85 = frame_.ref<s16>(20);
    auto v86 = frame_.ref<s16>(22);
    auto v87 = frame_.ref<char>(24);
    auto v88 = frame_.ref<char>(32);
    s32 v4 = 0;
    s32 v5 = 0;
    s32 i = 0;
    s32 v9 = 0;
    u32 v10 = 0;
    s32 j = 0;
    s32 v12 = 0;
    u32* v13 = nullptr;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 result = 0;
    s16 v18 = 0;
    u16 v19 = 0;
    s32 v20 = 0;
    s32 k = 0;
    s32 v22 = 0;
    u32 v23 = 0;
    u32* v24 = nullptr;
    u8* v25 = nullptr;
    s32 v26 = 0;
    u32* v27 = nullptr;
    s32 v28 = 0;
    s32 m = 0;
    s32 v30 = 0;
    u32 v31 = 0;
    u32* v32 = nullptr;
    u8* v33 = nullptr;
    s32 v34 = 0;
    u32* v35 = nullptr;
    s32 v36 = 0;
    s32 n = 0;
    s32 v38 = 0;
    u32 v39 = 0;
    u32* v40 = nullptr;
    u8* v41 = nullptr;
    s32 v42 = 0;
    char v43 = 0;
    s32 v44 = 0;
    s32 v45 = 0;
    s32 ii = 0;
    u32 v47 = 0;
    s32 jj = 0;
    s32 v49 = 0;
    s32 v50 = 0;
    s32 kk = 0;
    u32* v52 = nullptr;
    u32* v53 = nullptr;
    s32 v54 = 0;
    bool v55 = 0;
    s32 v56 = 0;
    u16 v57 = 0;
    u8 v58 = 0;
    s32 v59 = 0;
    s32 mm = 0;
    s32 nn = 0;
    s32 v62 = 0;
    u32 v63 = 0;
    u32* v64 = nullptr;
    u8* v65 = nullptr;
    s32 v66 = 0;
    s32 v67 = 0;
    s32 v68 = 0;
    s32 v69 = 0;
    s32 i1 = 0;
    s32 v71 = 0;
    s32 i2 = 0;
    s32 v73 = 0;
    s16 v74 = 0;
    s32 v75 = 0;
    s32 v76 = 0;
    s32 v77 = 0;
    s32 i3 = 0;
    s32 v79 = 0;
    s32 v80 = 0;
    s32 v81 = 0;
    s32 i4 = 0;
    u32* v83 = nullptr;
  v4 = mem<s32>(gc<u8>(0x805AC2A4));
  v5 = mem<s32>(a1);
  v9 = mem<s32>(a1) & 0x7FFFFFFF;
  for ( i = mem<s32>(gc<u8>(0x805AC2A4)); i; i = mem<u32>(i) )
  {
    if ( mem<u32>(i + 12) == v9 )
    {
      v10 = v5 & 0x80000000 | mem<u8>(i + 9);
      goto LABEL_12;
    }
  }
  for ( j = mem<s32>(gc<u8>(0x805AC2A0)); j; j = mem<u32>(j) )
  {
    if ( mem<u32>(j + 12) == v9 )
    {
      v10 = v5 & 0x80000000 | mem<u8>(j + 9);
      goto LABEL_12;
    }
  }
  v10 = -1;
LABEL_12:
  if ( (mem<u8>(reinterpret_cast<u8*>(a1) + 38) & 4) != 0 )
  {
    v13 = P(P(gc<u8>(0x8057B468) + 4 * (1570 * v10)));
    v12 = mem<s32>(a1 + (1));
    mem<u32>(v13 + (949)) = P(mem<s32>(a1));
    mem<u32>(v13 + (950)) = P(v12);
    v14 = mem<s32>(a1 + (3));
    mem<u32>(v13 + (951)) = P(mem<s32>(a1 + (2)));
    mem<u32>(v13 + (952)) = P(v14);
    v15 = mem<s32>(a1 + (5));
    mem<u32>(v13 + (953)) = P(mem<s32>(a1 + (4)));
    mem<u32>(v13 + (954)) = P(v15);
    v16 = mem<s32>(a1 + (7));
    mem<u32>(v13 + (955)) = P(mem<s32>(a1 + (6)));
    mem<u32>(v13 + (956)) = P(v16);
    result = mem<s32>(a1 + (9));
    mem<u32>(v13 + (957)) = P(mem<s32>(a1 + (8)));
    mem<u32>(v13 + (958)) = P(result);
    mem<u8>(reinterpret_cast<u8*>(v13) + 3840) = 1;
    mem<u32>(v13 + (959)) = P(a2);
    mem<u8>(reinterpret_cast<u8*>(v13) + 3834) &= ~4u;
    mem<s32>(a2) = P(mem<s32>(a1) | 0x80000000);
  }
  else
  {
    if ( a3 )
    {
      v18 = 5;
      if ( mem<u16>(reinterpret_cast<u8*>(a1) + 4) >= 5u )
        v18 = mem<u16>(reinterpret_cast<u8*>(a1) + 4);
      v19 = v18;
      if ( (mem<u8>(reinterpret_cast<u8*>(a1) + 38) & 1) != 0 )
      {
        v20 = v5 & 0x7FFFFFFF;
        while ( v4 )
        {
          if ( mem<u32>(v4 + 12) == v20 )
          {
            result = v5 & 0x80000000 | mem<u8>(v4 + 9);
            goto LABEL_29;
          }
          v4 = mem<u32>(v4);
        }
        for ( k = mem<s32>(gc<u8>(0x805AC2A0)); k; k = mem<u32>(k) )
        {
          if ( mem<u32>(k + 12) == v20 )
          {
            result = v5 & 0x80000000 | mem<u8>(k + 9);
            goto LABEL_29;
          }
        }
        result = -1;
LABEL_29:
        if ( result != -1 )
        {
          if ( result < 0 )
          {
            v27 = P(P(gc<u8>(0x8057B468) + 4 * (1570 * (result & 0x7FFFFFFF))));
            result = mem<u8>(reinterpret_cast<u8*>(v27) + 3834) | 8;
            mem<u8>(reinterpret_cast<u8*>(v27) + 3834) = P(result);
            mem<u8>(reinterpret_cast<u8*>(v27) + 3820) = 0;
          }
          else
          {
            v22 = 1570 * result;
            synthVolume(0, v19, hibyte(mem<s32>(gc<u8>(0x8057B468) + 4 * (1570 * result + 948))), 2, v5);
            result = (s32)(gc<u8>(0x80580000));
            v23 = 0;
            v24 = P(P(gc<u8>(0x8057B468) + 4 * (v22)));
            v25 = P((u8*)(gc<u8>(0x8057B468) + 4 * (v22 + 948)));
            do
            {
              v26 = mem<u8>(reinterpret_cast<u8*>(v24) + 804);
              if ( v26 != *v25 )
                result = (s32)synthVolume(0, v19, v26, 0, -1);
              ++v23;
              v24 = P((u32*)((char*)v24 + 1));
            }
            while ( v23 < 0x40 );
          }
        }
      }
      else if ( (mem<u8>(reinterpret_cast<u8*>(a1) + 38) & 0x40) != 0 )
      {
        v28 = v5 & 0x7FFFFFFF;
        while ( v4 )
        {
          if ( mem<u32>(v4 + 12) == v28 )
          {
            result = v5 & 0x80000000 | mem<u8>(v4 + 9);
            goto LABEL_49;
          }
          v4 = mem<u32>(v4);
        }
        for ( m = mem<s32>(gc<u8>(0x805AC2A0)); m; m = mem<u32>(m) )
        {
          if ( mem<u32>(m + 12) == v28 )
          {
            result = v5 & 0x80000000 | mem<u8>(m + 9);
            goto LABEL_49;
          }
        }
        result = -1;
LABEL_49:
        if ( result != -1 )
        {
          if ( result < 0 )
          {
            v35 = P(P(gc<u8>(0x8057B468) + 4 * (1570 * (result & 0x7FFFFFFF))));
            result = mem<u8>(reinterpret_cast<u8*>(v35) + 3834) | 0x80;
            mem<u8>(reinterpret_cast<u8*>(v35) + 3834) = P(result);
            mem<u8>(reinterpret_cast<u8*>(v35) + 3820) = 0;
          }
          else
          {
            v30 = 1570 * result;
            synthVolume(0, v19, hibyte(mem<s32>(gc<u8>(0x8057B468) + 4 * (1570 * result + 948))), 3, v5);
            result = (s32)(gc<u8>(0x80580000));
            v31 = 0;
            v32 = P(P(gc<u8>(0x8057B468) + 4 * (v30)));
            v33 = P((u8*)(v32 + 948));
            do
            {
              v34 = mem<u8>(reinterpret_cast<u8*>(v32) + 804);
              if ( v34 != *v33 )
                result = (s32)synthVolume(0, v19, v34, 0, -1);
              ++v31;
              v32 = P((u32*)((char*)v32 + 1));
            }
            while ( v31 < 0x40 );
          }
        }
      }
      else
      {
        v36 = v5 & 0x7FFFFFFF;
        while ( v4 )
        {
          if ( mem<u32>(v4 + 12) == v36 )
          {
            result = v5 & 0x80000000 | mem<u8>(v4 + 9);
            goto LABEL_68;
          }
          v4 = mem<u32>(v4);
        }
        for ( n = mem<s32>(gc<u8>(0x805AC2A0)); n; n = mem<u32>(n) )
        {
          if ( mem<u32>(n + 12) == v36 )
          {
            result = v5 & 0x80000000 | mem<u8>(n + 9);
            goto LABEL_68;
          }
        }
        result = -1;
LABEL_68:
        if ( result != -1 )
        {
          if ( result < 0 )
          {
            result = (s32)(gc<u8>(0x8057B468) + 4 * (1570 * (result & 0x7FFFFFFF)));
            mem<u32>(result + 3836) = 0;
          }
          else
          {
            v38 = 1570 * result;
            synthVolume(0, v19, hibyte(mem<s32>(gc<u8>(0x8057B468) + 4 * (1570 * result + 948))), 1, v5);
            result = (s32)(gc<u8>(0x80580000));
            v39 = 0;
            v40 = P(P(gc<u8>(0x8057B468) + 4 * (v38)));
            v41 = P((u8*)(v40 + 948));
            do
            {
              v42 = mem<u8>(reinterpret_cast<u8*>(v40) + 804);
              if ( v42 != *v41 )
                result = (s32)synthVolume(0, v19, v42, 0, -1);
              ++v39;
              v40 = P((u32*)((char*)v40 + 1));
            }
            while ( v39 < 0x40 );
          }
        }
      }
    }
    else if ( (mem<u8>(reinterpret_cast<u8*>(a1) + 38) & 1) != 0 )
    {
      result = sndSeqVolume(0, mem<u16>(reinterpret_cast<u8*>(a1) + 4), v5, 2);
    }
    else if ( (mem<u8>(reinterpret_cast<u8*>(a1) + 38) & 0x40) != 0 )
    {
      result = sndSeqVolume(0, mem<u16>(reinterpret_cast<u8*>(a1) + 4), v5, 3);
    }
    else
    {
      result = sndSeqVolume(0, mem<u16>(reinterpret_cast<u8*>(a1) + 4), v5, 1);
    }
    if ( a2 )
    {
      v43 = mem<u8>(reinterpret_cast<u8*>(a1) + 38);
      if ( (v43 & 2) != 0 )
      {
        result = mem<s32>(a1 + (2));
        v44 = mem<s32>(gc<u8>(0x805AC2A4));
        v45 = result & 0x7FFFFFFF;
        for ( ii = mem<s32>(gc<u8>(0x805AC2A4)); ii; ii = mem<u32>(ii) )
        {
          if ( mem<u32>(ii + 12) == v45 )
          {
            v47 = result & 0x80000000 | mem<u8>(ii + 9);
            goto LABEL_94;
          }
        }
        for ( jj = mem<s32>(gc<u8>(0x805AC2A0)); jj; jj = mem<u32>(jj) )
        {
          if ( mem<u32>(jj + 12) == v45 )
          {
            v47 = result & 0x80000000 | mem<u8>(jj + 9);
            goto LABEL_94;
          }
        }
        v47 = -1;
LABEL_94:
        if ( v47 == -1 )
        {
          mem<s32>(a2) = -1;
        }
        else
        {
          if ( a3 )
          {
            v49 = result & 0x7FFFFFFF;
            while ( v44 )
            {
              if ( mem<u32>(v44 + 12) == v49 )
              {
                v50 = result & 0x80000000 | mem<u8>(v44 + 9);
                goto LABEL_107;
              }
              v44 = mem<u32>(v44);
            }
            for ( kk = mem<s32>(gc<u8>(0x805AC2A0)); kk; kk = mem<u32>(kk) )
            {
              if ( mem<u32>(kk + 12) == v49 )
              {
                v50 = result & 0x80000000 | mem<u8>(kk + 9);
                goto LABEL_107;
              }
            }
            v50 = -1;
LABEL_107:
            if ( v50 < 0 )
            {
              mem<s32>(gc<u8>(0x8057B468) + 4 * (1570 * (v50 & 0x7FFFFFFF) + 958)) = P(set_byte2(P(mem<s32>(gc<u8>(0x8057B468) + 4 * (1570 * (v50 & 0x7FFFFFFF) + 958))), byte2(P(mem<s32>(gc<u8>(0x8057B468) + 4 * (1570 * (v50 & 0x7FFFFFFF) + 958)))) & (~8u)));
            }
            else
            {
              v52 = P(P(gc<u8>(0x8057B468) + 4 * (1570 * v50)));
              if ( mem<u8>(reinterpret_cast<u8*>(v52) + 8) == 2 )
              {
                v53 = P((u32*)mem<u32>(v52 + (1)));
                if ( v53 )
                  mem<u32>(v53) = P(mem<u32>(v52));
                else
                  mem<s32>(gc<u8>(0x805AC2A0)) = P(mem<u32>(v52));
                if ( mem<u32>(v52) )
                  mem<u32>(mem<u32>(v52) + 4) = P(mem<u32>(v52 + (1)));
                v54 = mem<s32>(gc<u8>(0x805AC2A4));
                v55 = mem<s32>(gc<u8>(0x805AC2A4)) == 0;
                mem<u32>(v52) = P(mem<s32>(gc<u8>(0x805AC2A4)));
                if ( !v55 )
                  mem<u32>(v54 + 4) = P(v52);
                mem<u32>(v52 + (1)) = 0;
                mem<s32>(gc<u8>(0x805AC2A4)) = P((s32)v52);
                mem<u8>(reinterpret_cast<u8*>(v52) + 8) = 1;
              }
            }
            v56 = mem<s32>(a1 + (2));
            v57 = mem<u16>(reinterpret_cast<u8*>(a1) + 12);
            v58 = mem<u8>(reinterpret_cast<u8*>(a1) + 24);
            v59 = v56 & 0x7FFFFFFF;
            for ( mm = mem<s32>(gc<u8>(0x805AC2A4)); mm; mm = mem<u32>(mm) )
            {
              if ( mem<u32>(mm + 12) == v59 )
              {
                result = v56 & 0x80000000 | mem<u8>(mm + 9);
                goto LABEL_129;
              }
            }
            for ( nn = mem<s32>(gc<u8>(0x805AC2A0)); nn; nn = mem<u32>(nn) )
            {
              if ( mem<u32>(nn + 12) == v59 )
              {
                result = v56 & 0x80000000 | mem<u8>(nn + 9);
                goto LABEL_129;
              }
            }
            result = -1;
LABEL_129:
            if ( result != -1 )
            {
              if ( result < 0 )
              {
                result = (s32)(gc<u8>(0x8057B468) + 4 * (1570 * (result & 0x7FFFFFFF)));
                mem<u8>(result + 3820) = P(v58);
              }
              else
              {
                v62 = 1570 * result;
                synthVolume( mem<u8>(reinterpret_cast<u8*>(a1) + 24), mem<u16>(reinterpret_cast<u8*>(a1) + 12), hibyte(mem<s32>(gc<u8>(0x8057B468) + 4 * (1570 * result + 948))), 0, v56);
                result = (s32)(gc<u8>(0x80580000));
                v63 = 0;
                v64 = P(P(gc<u8>(0x8057B468) + 4 * (v62)));
                v65 = P((u8*)(v64 + 948));
                do
                {
                  v66 = mem<u8>(reinterpret_cast<u8*>(v64) + 804);
                  if ( v66 != *v65 )
                    result = (s32)synthVolume(v58, v57, v66, 0, -1);
                  ++v63;
                  v64 = P((u32*)((char*)v64 + 1));
                }
                while ( v63 < 0x40 );
              }
            }
            if ( (mem<u8>(reinterpret_cast<u8*>(a1) + 38) & 0x10) != 0 )
            {
              result = mem<s32>(a1 + (2));
              v67 = mem<s32>(a1 + (8));
              v68 = mem<s32>(a1 + (7));
              v69 = result & 0x7FFFFFFF;
              for ( i1 = mem<s32>(gc<u8>(0x805AC2A4)); i1; i1 = mem<u32>(i1) )
              {
                if ( mem<u32>(i1 + 12) == v69 )
                {
                  v71 = result & 0x80000000 | mem<u8>(i1 + 9);
                  goto LABEL_149;
                }
              }
              for ( i2 = mem<s32>(gc<u8>(0x805AC2A0)); i2; i2 = mem<u32>(i2) )
              {
                if ( mem<u32>(i2 + 12) == v69 )
                {
                  v71 = result & 0x80000000 | mem<u8>(i2 + 9);
                  goto LABEL_149;
                }
              }
              v71 = -1;
LABEL_149:
              if ( v71 != -1 )
              {
                if ( v71 < 0 )
                {
                  result = (s32)(gc<u8>(0x8057B468) + 4 * (1570 * (v71 & 0x7FFFFFFF)));
                  mem<u8>(result + 3834) |= 0x10u;
                  mem<u32>(result + 3824) = P(v68);
                  mem<u32>(result + 3828) = P(v67);
                }
                else
                {
                  result = (s32)(gc<u8>(0x8057B468) + 4 * (1570 * v71));
                  mem<u32>(result + 284) = P(v68);
                  mem<u32>(result + 288) = P(v67);
                }
              }
            }
            if ( (mem<u8>(reinterpret_cast<u8*>(a1) + 38) & 0x20) != 0 )
            {
              v73 = mem<s32>(a1 + (2));
              v74 = mem<u16>(reinterpret_cast<u8*>(a1) + 36);
              v75 = mem<s32>(gc<u8>(0x805AC2A4));
              v76 = v73 & 0x7FFFFFFF;
              while ( v75 )
              {
                if ( mem<u32>(v75 + 12) == v76 )
                {
                  v77 = v73 & 0x80000000 | mem<u8>(v75 + 9);
                  goto LABEL_165;
                }
                v75 = mem<u32>(v75);
              }
              for ( i3 = mem<s32>(gc<u8>(0x805AC2A0)); i3; i3 = mem<u32>(i3) )
              {
                if ( mem<u32>(i3 + 12) == v76 )
                {
                  v77 = v73 & 0x80000000 | mem<u8>(i3 + 9);
                  goto LABEL_165;
                }
              }
              v77 = -1;
LABEL_165:
              if ( v77 < 0 )
              {
                result = (s32)(gc<u8>(0x8057B468) + 4 * (1570 * (v77 & 0x7FFFFFFF)));
                mem<u8>(result + 3834) |= 0x20u;
                mem<u16>(result + 3832) = P(v74);
              }
              else
              {
                result = (s32)(gc<u8>(0x8057B468) + 4 * (1570 * v77));
                mem<u16>(result + 5434) = P(v74);
                mem<u16>(result + 5490) = P(v74);
                mem<u16>(result + 5546) = P(v74);
                mem<u16>(result + 5602) = P(v74);
                mem<u16>(result + 5658) = P(v74);
                mem<u16>(result + 5714) = P(v74);
                mem<u16>(result + 5770) = P(v74);
                mem<u16>(result + 5826) = P(v74);
                mem<u16>(result + 5882) = P(v74);
                mem<u16>(result + 5938) = P(v74);
                mem<u16>(result + 5994) = P(v74);
                mem<u16>(result + 6050) = P(v74);
                mem<u16>(result + 6106) = P(v74);
                mem<u16>(result + 6162) = P(v74);
                mem<u16>(result + 6218) = P(v74);
                mem<u16>(result + 6274) = P(v74);
              }
            }
          }
          else
          {
            sndSeqContinue(result);
            result = sndSeqVolume(mem<u8>(reinterpret_cast<u8*>(a1) + 24), mem<u16>(reinterpret_cast<u8*>(a1) + 12), mem<s32>(a1 + (2)), 0);
            if ( (mem<u8>(reinterpret_cast<u8*>(a1) + 38) & 0x10) != 0 )
              result = sndSeqMute(mem<s32>(a1 + (2)), mem<s32>(a1 + (7)), mem<s32>(a1 + (8)));
            if ( (mem<u8>(reinterpret_cast<u8*>(a1) + 38) & 0x20) != 0 )
              result = sndSeqSpeed(mem<s32>(a1 + (2)), mem<u16>(reinterpret_cast<u8*>(a1) + 36));
          }
          mem<s32>(a2) = P(mem<s32>(a1 + (2)));
        }
      }
      else
      {
        v84[0] = 4;
        if ( (v43 & 8) != 0 )
          v84[0] = 20;
        if ( (mem<u8>(reinterpret_cast<u8*>(a1) + 38) & 0x20) != 0 )
        {
          v84[0] |= 2u;
          v85 = mem<u16>(reinterpret_cast<u8*>(a1) + 36);
        }
        if ( (mem<u8>(reinterpret_cast<u8*>(a1) + 38) & 0x10) != 0 )
        {
          v84[0] |= 1u;
          v84[1] = mem<s32>(a1 + (7));
          v84[2] = mem<s32>(a1 + (8));
        }
        v86 = mem<u16>(reinterpret_cast<u8*>(a1) + 12);
        v87 = mem<u8>(reinterpret_cast<u8*>(a1) + 24);
        v88 = 0;
        if ( a3 )
        {
          result = seqPlaySong( mem<u16>(reinterpret_cast<u8*>(a1) + 20), mem<u16>(reinterpret_cast<u8*>(a1) + 22), P((u32*)mem<s32>(a1 + (4))), (s32)v84, 1, mem<u8>(reinterpret_cast<u8*>(a1) + 25));
          mem<s32>(a2) = P(result);
          if ( result != -1 && (mem<u8>(reinterpret_cast<u8*>(a1) + 38) & 0x80) != 0 )
          {
            result = mem<s32>(a2);
            v79 = mem<s32>(gc<u8>(0x805AC2A4));
            v80 = mem<s32>(a2) & 0x7FFFFFFF;
            while ( v79 )
            {
              if ( mem<u32>(v79 + 12) == v80 )
              {
                v81 = result & 0x80000000 | mem<u8>(v79 + 9);
                goto LABEL_194;
              }
              v79 = mem<u32>(v79);
            }
            for ( i4 = mem<s32>(gc<u8>(0x805AC2A0)); i4; i4 = mem<u32>(i4) )
            {
              if ( mem<u32>(i4 + 12) == v80 )
              {
                v81 = result & 0x80000000 | mem<u8>(i4 + 9);
                goto LABEL_194;
              }
            }
            v81 = -1;
LABEL_194:
            if ( v81 != -1 )
            {
              if ( v81 < 0 )
              {
                v83 = P(P(gc<u8>(0x8057B468) + 4 * (1570 * (v81 & 0x7FFFFFFF))));
                result = mem<u8>(reinterpret_cast<u8*>(v83) + 3834) | 0x10;
                mem<u8>(reinterpret_cast<u8*>(v83) + 3834) = P(result);
                mem<u32>(v83 + (956)) = 0;
                mem<u32>(v83 + (957)) = 0;
              }
              else
              {
                result = (s32)(gc<u8>(0x8057B468) + 4 * (1570 * v81));
                mem<u32>(result + 284) = 0;
                mem<u32>(result + 288) = 0;
              }
            }
          }
        }
        else
        {
          result = sndSeqPlayEx( mem<u16>(reinterpret_cast<u8*>(a1) + 20), mem<u16>(reinterpret_cast<u8*>(a1) + 22), P((u32*)mem<s32>(a1 + (4))), (s32)v84, mem<u8>(reinterpret_cast<u8*>(a1) + 25));
          mem<s32>(a2) = P(result);
          if ( result != -1 && (mem<u8>(reinterpret_cast<u8*>(a1) + 38) & 0x80) != 0 )
            result = sndSeqMute(mem<s32>(a2), 0, 0);
        }
      }
    }
  }
  return result;
}

// 8020A52C GenerateNextTrackEvent
s32 GenerateNextTrackEvent(s32 a1) {
    s32 v1 = 0;
    u32* v2 = nullptr;
    u32* v3 = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v7 = 0;
    u32 v8 = 0;
    u32 v9 = 0;
    u16* v10 = nullptr;
    u32 v11 = 0;
    u32 v12 = 0;
    s32 v13 = 0;

  v1 = (u8)a1;
  v2 = P((u32*)(mem<s32>(gc<u8>(0x805AC298)) + ((8 * a1) & 0x7F8) + 292));
  v3 = P((u32*)(mem<s32>(gc<u8>(0x805AC298)) + 44 * (u8)a1 + 868));
  if ( !mem<u32>(v2 + (1)) )
    return 0;
  v4 = mem<s32>(gc<u8>(0x805AC298)) + 24 * (u8)a1 + 3844;
  mem<u8>(v4 + 21) = P(a1);
  mem<u32>(v4 + 16) = P(v3);
  if ( mem<u32>(v3 + (2)) )
  {
    v8 = mem<u32>(v3 + (6));
    v9 = mem<u32>(v3 + (9));
    while ( 1 )
    {
      v10 = P((u16*)mem<u32>(v3 + (2)));
      v11 = mem<u16>(v10) + mem<u32>(v3);
      if ( v11 >= v8 )
        break;
      if ( v11 >= v9 )
        goto LABEL_27;
      if ( mem<u8>(reinterpret_cast<u8*>(v10) + 2) == 255 && mem<u8>(reinterpret_cast<u8*>(v10) + 3) == 255 )
      {
        mem<u32>(v3 + (2)) = 0;
        goto LABEL_3;
      }
      mem<u32>(v4 + 12) = P(v10);
      mem<u32>(v3) = P(v11);
      v12 = mem<u32>(v3 + (2));
      v13 = mem<u8>(v12 + 2);
      if ( (v13 & 0x80) != 0 )
      {
        mem<u32>(v3 + (2)) = P(v12 + 4);
LABEL_24:
        mem<u8>(v4 + 20) = 0;
        mem<u32>(v4 + 8) = P(v11 + mem<u32>(v3 + (1)));
        return v4;
      }
      if ( v13 | mem<u8>(v12 + 3) )
      {
        mem<u32>(v3 + (2)) = P(v12 + 6);
        goto LABEL_24;
      }
      mem<u32>(v3 + (2)) = P(v12 + 4);
    }
    if ( v8 >= v9 )
    {
LABEL_27:
      mem<u32>(v4 + 8) = P(v9 + mem<u32>(v3 + (1)));
      mem<u8>(v4 + 20) = 1;
    }
    else
    {
      mem<u32>(v4 + 8) = P(v8 + mem<u32>(v3 + (1)));
      mem<u8>(v4 + 20) = 2;
    }
    return v4;
  }
  else
  {
LABEL_3:
    v5 = mem<u16>(mem<u32>(v2 + (1)) + 8);
    if ( v5 == 0xFFFF )
    {
      mem<u32>(v2 + (1)) = 0;
      return 0;
    }
    if ( v5 == 65534 )
    {
      v7 = mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 5380);
      if ( v7 )
      {
        if ( mem<u8>(mem<s32>(gc<u8>(0x805AC298)) + 56 * mem<u8>(v7 + v1) + 5438) )
        {
          mem<u32>(v2 + (1)) = 0;
          return 0;
        }
      }
      else if ( mem<u8>(mem<s32>(gc<u8>(0x805AC298)) + 5438) )
      {
        mem<u32>(v2 + (1)) = 0;
        return 0;
      }
      mem<u8>(v4 + 20) = 3;
      mem<u32>(v4 + 8) = P(mem<u32>(mem<u32>(v2 + (1))));
      mem<u32>(v2 + (1)) = P(mem<u32>(v2) + 12 * mem<u16>(mem<u32>(v2 + (1)) + 10));
      return v4;
    }
    else
    {
      mem<u8>(v4 + 20) = 4;
      mem<u32>(v4 + 8) = P(mem<u32>(mem<u32>(v2 + (1))));
      mem<u32>(v4 + 12) = P(mem<u32>(v2 + (1)));
      mem<u32>(v2 + (1)) += 12;
      return v4;
    }
  }
}

// 8020A744 HandleEvent
s32 HandleEvent(s32 a1, u16 a2, u32* a3, s32 a4, u16 a5) {
    u16 v5 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    u8* v9 = nullptr;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    u8* v13 = nullptr;
    s32 v14 = 0;
    s16 v15 = 0;
    u8* v16 = nullptr;
    s16 v17 = 0;
    s16 v18 = 0;
    u8* v19 = nullptr;
    s32 v20 = 0;
    u8* v21 = nullptr;
    s32 v22 = 0;
    s16 v23 = 0;
    u8* v24 = nullptr;
    u8* v25 = nullptr;
    s16 v26 = 0;
    s16 v27 = 0;
    s32 v28 = 0;
    s32 v29 = 0;
    s32 v30 = 0;
    s32 v31 = 0;
    s32 v32 = 0;
    s32 v33 = 0;
    u8* v34 = nullptr;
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
    u32 v46 = 0;
    s32 v47 = 0;
    u32* i = nullptr;
    u32* v49 = nullptr;
    bool v50 = 0;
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
    s32* v62 = nullptr;
    s32* j = nullptr;
    s32 started = 0;
    u32* v65 = nullptr;
    bool v66 = 0;
    s32 v67 = 0;
    u8* v68 = nullptr;
    s32 v69 = 0;
    u8* v70 = nullptr;
    u8* v71 = nullptr;
    s16 v72 = 0;
    s16 v73 = 0;
    s32 v74 = 0;
    u8* v75 = nullptr;
    s32 v76 = 0;
    u8* v77 = nullptr;
    u8* v78 = nullptr;
    s16 v79 = 0;
    s16 v80 = 0;
    s32 result = 0;
  v7 = mem<u8>(a1 + 20);
  if ( v7 == 2 )
  {
    v67 = mem<u32>(a1 + 16);
    mem<u16>(v67 + 20) += mem<u16>(v67 + 22);
    v68 = P(mem<u32>(v67 + 16));
    if ( v68 )
    {
      v69 = *v68;
      if ( v69 != 128 || v68[1] )
      {
        if ( (v69 & 0x80) != 0 )
        {
          a2 = ((u16)v69 << 8) & 0x7F00 | v68[1];
          v71 = P(v68 + 2);
        }
        else
        {
          a2 = *v68;
          v71 = P(v68 + 1);
        }
        v72 = *v71;
        v73 = v71[1];
        if ( (v72 & 0x80) != 0 )
        {
          v70 = P(v71 + 2);
          mem<u16>(v67 + 22) = P((v72 << 8) & 0x7F00 | v73 & 0x80FF | (2 * ((v72 << 8) & 0x7F00 | v73 & 0x80FF)) & 0x8000);
        }
        else
        {
          v70 = P(v71 + 1);
          mem<u16>(v67 + 22) = P((s8)(v72 | (2 * v72) & 0x80));
        }
      }
      else
      {
        v70 = nullptr;
      }
      mem<u32>(v67 + 16) = P(v70);
      if ( v70 )
        mem<u32>(v67 + 24) += a2;
      else
        mem<u32>(v67 + 24) = 0x7FFFFFFF;
    }
    else
    {
      mem<u32>(v67 + 24) = 0x7FFFFFFF;
    }
    inpSetMidiCtrl14(128, mem<u8>(v67 + 40), mem<s32>(gc<u8>(0x805AC290)), mem<u16>(v67 + 20));
    goto LABEL_134;
  }
  if ( v7 < 2 )
  {
    if ( v7 )
    {
      v74 = mem<u32>(a1 + 16);
      mem<u16>(v74 + 32) += mem<u16>(v74 + 34);
      v75 = P(mem<u32>(v74 + 28));
      if ( v75 )
      {
        v76 = *v75;
        if ( v76 != 128 || v75[1] )
        {
          if ( (v76 & 0x80) != 0 )
          {
            a2 = ((u16)v76 << 8) & 0x7F00 | v75[1];
            v78 = P(v75 + 2);
          }
          else
          {
            a2 = *v75;
            v78 = P(v75 + 1);
          }
          v79 = *v78;
          v80 = v78[1];
          if ( (v79 & 0x80) != 0 )
          {
            v77 = P(v78 + 2);
            mem<u16>(v74 + 34) = P((v79 << 8) & 0x7F00 | v80 & 0x80FF | (2 * ((v79 << 8) & 0x7F00 | v80 & 0x80FF)) & 0x8000);
          }
          else
          {
            v77 = P(v78 + 1);
            mem<u16>(v74 + 34) = P((s8)(v79 | (2 * v79) & 0x80));
          }
        }
        else
        {
          v77 = nullptr;
        }
        mem<u32>(v74 + 28) = P(v77);
        if ( v77 )
          mem<u32>(v74 + 36) += a2;
        else
          mem<u32>(v74 + 36) = 0x7FFFFFFF;
      }
      else
      {
        mem<u32>(v74 + 36) = 0x7FFFFFFF;
      }
      inpSetMidiCtrl14(1, mem<u8>(v74 + 40), mem<s32>(gc<u8>(0x805AC290)), mem<u16>(v74 + 32));
    }
    else
    {
      v36 = mem<u32>(a1 + 12);
      v37 = mem<u32>(a1 + 16);
      v38 = mem<u8>(v36 + 2);
      v39 = mem<u8>(v36 + 3);
      v40 = mem<u8>(v37 + 40);
      if ( (v38 & 0x80) != 0 )
      {
        if ( v39 == 1 )
        {
          inpSetMidiCtrl(130, mem<u8>(v37 + 40), mem<s32>(gc<u8>(0x805AC290)), v38 & 0x7F);
        }
        else if ( mem<u8>(v36 + 3) )
        {
          if ( (v39 & 0x80) == 0x80 )
          {
            switch ( v39 & 0x7F )
            {
              case 'h':
                if ( mem<u8>(mem<s32>(gc<u8>(0x805AC298)) + 3840) )
                {
                  seqCrossFade(P((s32*)(mem<s32>(gc<u8>(0x805AC298)) + 3796)), P(mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 3836)), 1);
                  mem<u8>(mem<s32>(gc<u8>(0x805AC298)) + 3840) = 0;
                }
                break;
              case 'i':
                mem<u16>((char*)(gc<u8>(0x805878A8) + 2 * (16 * mem<s32>(gc<u8>(0x805AC290)))) + ((2 * v40) & 0x1FE)) = P(v38 & 0x7F);
                break;
              case 'j':
                mem<u16>((char*)(gc<u8>(0x805878A8) + 2 * (16 * mem<s32>(gc<u8>(0x805AC290)))) + ((2 * v40) & 0x1FE)) = P((v38 & 0x7F) + 128);
                break;
              case 'y':
                inpResetMidiCtrl(mem<u8>(v37 + 40), (u8)mem<s32>(gc<u8>(0x805AC290)), 0);
                break;
              case '{':
                v46 = 0;
                v47 = 0;
                do
                {
                  for ( i = mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + v47 + 3684); i; i = v49 )
                  {
                    v49 = P((u32*)mem<u32>(i));
                    synthSendKeyOff(P(mem<u32>(i + (2))));
                    v50 = mem<u32>(i) == 0;
                    mem<u32>(v47 + mem<s32>(gc<u8>(0x805AC298)) + 3684) = P(mem<u32>(i));
                    if ( !v50 )
                      mem<u32>(mem<u32>(v47 + mem<s32>(gc<u8>(0x805AC298)) + 3684) + 4) = 0;
                    v51 = mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 3692);
                    mem<u32>(i) = P(v51);
                    if ( v51 )
                      mem<u32>(mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 3692) + 4) = P(i);
                    mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 3692) = P(i);
                  }
                  ++v46;
                  v47 += 4;
                }
                while ( v46 < 2 );
                break;
              default:
                inpSetMidiCtrl(v39 & 0x7F, mem<u8>(v37 + 40), mem<s32>(gc<u8>(0x805AC290)), v38 & 0x7F);
                break;
            }
          }
        }
        else
        {
          v41 = mem<s32>(gc<u8>(0x805AC298));
          mem<u16>((char*)(gc<u8>(0x805878A8) + 2 * (16 * mem<s32>(gc<u8>(0x805AC290)))) + ((2 * v40) & 0x1FE)) = -1;
          v42 = v38 & 0x7F;
          if ( v40 == 9 )
          {
            v45 = mem<u8>(v41 + v42 + 152);
            if ( v45 != 255 )
            {
              mem<u16>(v41 + 3750) = P(mem<u16>(mem<u32>(v41 + 148) + 6 * v45));
              mem<u8>(v41 + 3752) = P(mem<u8>(mem<u32>(v41 + 148) + 6 * v45 + 2));
              mem<u8>(v41 + 3753) = P(mem<u8>(mem<u32>(v41 + 148) + 6 * v45 + 3));
              mem<u8>(v41 + 3754) = P(v45);
            }
          }
          else
          {
            v43 = mem<u8>(v41 + v42 + 20);
            if ( v43 != 255 )
            {
              v44 = v41 + 6 * v40;
              mem<u16>(v44 + 3696) = P(mem<u16>(mem<u32>(v41 + 16) + 6 * v43));
              mem<u8>(v44 + 3698) = P(mem<u8>(mem<u32>(v41 + 16) + 6 * v43 + 2));
              mem<u8>(v44 + 3699) = P(mem<u8>(mem<u32>(v41 + 16) + 6 * v43 + 3));
              mem<u8>(v44 + 3700) = P(v43);
            }
          }
        }
      }
      else if ( (mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + ((mem<u8>(a1 + 21) >> 3) & 0x1C) + 284) & (1 << (mem<u8>(a1 + 21) & 0x1F))) != 0 )
      {
        v53 = mem<u16>(mem<s32>(gc<u8>(0x805AC298)) + 6 * v40 + 3696);
        if ( v53 != 0xFFFF )
        {
          v54 = mem<u32>(v37 + 12);
          v55 = v38 + mem<s8>(v54 + 10);
          if ( v55 <= 127 )
            v56 = v55 & ~(v55 >> 31);
          else
            v56 = set_lobyte(P(v56), 127);
          v57 = v39 + mem<s8>(v54 + 11);
          if ( v57 <= 127 )
            v58 = v57 & ~(v57 >> 31);
          else
            v58 = set_lobyte(P(v58), 127);
          v59 = mem<s32>(gc<u8>(0x805AC294));
          v60 = mem<u32>(a1 + 8) + mem<u16>(v36 + 4);
          if ( mem<s32>(gc<u8>(0x805AC294)) )
          {
            v61 = mem<u32>(mem<s32>(gc<u8>(0x805AC294)));
            mem<s32>(gc<u8>(0x805AC294)) = P(mem<u32>(mem<s32>(gc<u8>(0x805AC294))));
            if ( mem<s32>(gc<u8>(0x805AC294)) )
              mem<u32>(v61 + 4) = 0;
            mem<u32>(v59 + 12) = P(v60);
            v62 = nullptr;
            mem<u8>(v59 + 16) = P(a2);
            mem<u8>(v59 + 17) = P(mem<u8>(mem<s32>(gc<u8>(0x805AC298)) + 56 * (u8)a2 + 5432));
            for ( j = mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 4 * mem<u8>(v59 + 17) + 3684); ; j = (s32*)mem<s32>(j) )
            {
              if ( !j )
              {
                mem<u32>(v59 + 4) = P(v62);
                if ( v62 )
                  mem<s32>(v62) = P(v59);
                else
                  mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 4 * mem<u8>(v59 + 17) + 3684) = P(v59);
                mem<u32>(v59) = 0;
                goto LABEL_94;
              }
              if ( mem<s32>(j + (3)) > mem<u32>(v59 + 12) )
                break;
              v62 = P(j);
            }
            mem<u32>(v59) = j;
            mem<u32>(v59 + 4) = P(v62);
            if ( v62 )
              mem<s32>(v62) = P(v59);
            else
              mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 4 * mem<u8>(v59 + 17) + 3684) = P(v59);
            mem<s32>(j + (1)) = P(v59);
          }
LABEL_94:
          if ( v59 )
          {
            v52 = 6 * v40;
            started = synthStartSound( v53, mem<u8>(mem<s32>(gc<u8>(0x805AC298)) + v52 + 3698), mem<u8>(mem<s32>(gc<u8>(0x805AC298)) + v52 + 3699), (_cntlzw(9 - v40) << 19) & 0xFF000000 | (mem<u8>(mem<s32>(gc<u8>(0x805AC298)) + v52 + 3700) << 16) & 0xFF0000 | mem<u16>(mem<s32>(gc<u8>(0x805AC298)) + 10), (u8)v56, (u8)v58, 64, v40, (u8)mem<s32>(gc<u8>(0x805AC290)), a2, 0, mem<u8>(a1 + 21), mem<u8>(mem<s32>(gc<u8>(0x805AC298)) + mem<u8>(a1 + 21) + 804), (-(u8)mem<u8>(gc<u8>(0x805AC28C)) | (u8)mem<u8>(gc<u8>(0x805AC28C))) >> 31, mem<u8>(mem<s32>(gc<u8>(0x805AC298)) + 3841));
            mem<u32>(v59 + 8) = P(started);
            if ( started == -1 )
            {
              if ( mem<u32>(v59) )
                mem<u32>(mem<u32>(v59) + 4) = P(mem<u32>(v59 + 4));
              v65 = P(mem<u32>(v59 + 4));
              if ( v65 )
                mem<u32>(v65) = P(mem<u32>(v59));
              else
                mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 4 * mem<u8>(v59 + 17) + 3684) = P(mem<u32>(v59));
              v66 = mem<s32>(gc<u8>(0x805AC294)) == 0;
              mem<u32>(v59) = mem<s32>(gc<u8>(0x805AC294));
              if ( !v66 )
                mem<u32>(mem<s32>(gc<u8>(0x805AC294)) + 4) = P(v59);
              mem<u32>(v59 + 4) = 0;
              mem<s32>(gc<u8>(0x805AC294)) = P(v59);
            }
          }
        }
      }
    }
    goto LABEL_134;
  }
  if ( v7 == 4 )
  {
    v8 = mem<u32>(a1 + 12);
    v9 = nullptr;
    v10 = mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 280) + mem<u32>(mem<u32>(mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 280) + 4) + mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 280) + 4 * mem<u16>(v8 + 8));
    v11 = mem<s32>(gc<u8>(0x805AC298)) + 44 * mem<u8>(a1 + 21) + 868;
    mem<u32>(v11 + 8) = P(v10 + 12);
    mem<u32>(v11) = 0;
    mem<u32>(v11 + 4) = P(mem<u32>(v8));
    mem<u32>(v11 + 12) = P(v8);
    v12 = mem<u32>(v10 + 4);
    if ( v12 )
    {
      v13 = P((u8*)(v12 + mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 280)));
      v14 = *v13;
      v15 = v13[1];
      if ( v14 != 128 || v13[1] )
      {
        if ( (v14 & 0x80) != 0 )
        {
          v16 = P(v13 + 2);
          a5 = ((u16)v14 << 8) & 0x7F00 | v15 & 0x80FF;
        }
        else
        {
          a5 = *v13;
          v16 = P(v13 + 1);
        }
        v17 = *v16;
        if ( (v17 & 0x80) != 0 )
        {
          v18 = (v17 << 8) & 0x7F00 | v16[1];
          v19 = P(v16 + 2);
          mem<u16>(v11 + 22) = P(v18 | (2 * v18) & 0x8000);
        }
        else
        {
          v19 = P(v16 + 1);
          mem<u16>(v11 + 22) = P((s8)(v17 | (2 * v17) & 0x80));
        }
        v9 = P(v19);
      }
      mem<u32>(v11 + 16) = P(v9);
      if ( v9 )
        mem<u32>(v11 + 24) = P(a5);
      else
        mem<u32>(v11 + 24) = 0x7FFFFFFF;
    }
    else
    {
      mem<u32>(v11 + 24) = 0x7FFFFFFF;
    }
    mem<u16>(v11 + 20) = 0x2000;
    v20 = mem<u32>(v10 + 8);
    if ( v20 )
    {
      v21 = P((u8*)(v20 + mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 280)));
      v22 = *v21;
      v23 = v21[1];
      if ( v22 != 128 || v21[1] )
      {
        if ( (v22 & 0x80) != 0 )
        {
          v25 = P(v21 + 2);
          v5 = ((u16)v22 << 8) & 0x7F00 | v23 & 0x80FF;
        }
        else
        {
          v5 = *v21;
          v25 = P(v21 + 1);
        }
        v26 = *v25;
        if ( (v26 & 0x80) != 0 )
        {
          v27 = (v26 << 8) & 0x7F00 | v25[1];
          v24 = P(v25 + 2);
          mem<u16>(v11 + 34) = P(v27 | (2 * v27) & 0x8000);
        }
        else
        {
          v24 = P(v25 + 1);
          mem<u16>(v11 + 34) = P((s8)(v26 | (2 * v26) & 0x80));
        }
      }
      else
      {
        v24 = nullptr;
      }
      mem<u32>(v11 + 28) = P(v24);
      if ( v24 )
        mem<u32>(v11 + 36) = P(v5);
      else
        mem<u32>(v11 + 36) = 0x7FFFFFFF;
    }
    else
    {
      mem<u32>(v11 + 36) = 0x7FFFFFFF;
    }
    mem<u16>(v11 + 32) = 0;
    mem<u8>(v11 + 40) = P(mem<u8>(mem<u32>(mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 280) + 8) + mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 280) + mem<u8>(a1 + 21)));
    v28 = mem<u8>(v8 + 4);
    if ( v28 != 255 )
    {
      v29 = mem<u8>(v11 + 40);
      mem<u16>((char*)(gc<u8>(0x805878A8) + 2 * (16 * mem<s32>(gc<u8>(0x805AC290)))) + ((2 * v29) & 0x1FE)) = -1;
      v30 = mem<s32>(gc<u8>(0x805AC298));
      if ( v29 == 9 )
      {
        v33 = mem<u8>(mem<s32>(gc<u8>(0x805AC298)) + v28 + 152);
        if ( v33 != 255 )
        {
          v34 = P((u8*)(mem<s32>(gc<u8>(0x805AC298)) + 54));
          mem<u16>(mem<s32>(gc<u8>(0x805AC298)) + 3750) = P(mem<u16>(mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 148) + 6 * v33));
          v34[3698] = mem<u8>(mem<u32>(v30 + 148) + 6 * v33 + 2);
          v34[3699] = mem<u8>(mem<u32>(v30 + 148) + 6 * v33 + 3);
          v34[3700] = v33;
        }
      }
      else
      {
        v31 = mem<u8>(mem<s32>(gc<u8>(0x805AC298)) + v28 + 20);
        if ( v31 != 255 )
        {
          v32 = mem<s32>(gc<u8>(0x805AC298)) + 6 * v29;
          mem<u16>(v32 + 3696) = P(mem<u16>(mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 16) + 6 * v31));
          mem<u8>(v32 + 3698) = P(mem<u8>(mem<u32>(v30 + 16) + 6 * v31 + 2));
          mem<u8>(v32 + 3699) = P(mem<u8>(mem<u32>(v30 + 16) + 6 * v31 + 3));
          mem<u8>(v32 + 3700) = P(v31);
        }
      }
    }
    v35 = mem<u8>(v8 + 5);
    if ( v35 != 255 )
      inpSetMidiCtrl(7, mem<u8>(v11 + 40), mem<s32>(gc<u8>(0x805AC290)), v35);
    goto LABEL_134;
  }
  if ( v7 >= 4 )
  {
LABEL_134:
    result = GenerateNextTrackEvent(mem<u8>(a1 + 21));
    goto LABEL_135;
  }
  result = 0;
  mem<u32>(a3) |= 1u;
LABEL_135:
  return result;
}

// 8020B204 InitTrackEvents
u32* InitTrackEvents() {
    u32 k = 0;
    u32* result = nullptr;
    s32 v2 = 0;
    u32* v3 = nullptr;
    u32* m = nullptr;
    u32 i = 0;
    u32* v6 = nullptr;
    s32 v7 = 0;
    u32* j = nullptr;

  if ( mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 5380) )
  {
    for ( i = 0; i < 0x40; ++i )
    {
      result = P((u32*)GenerateNextTrackEvent((u8)i));
      if ( result )
      {
        v6 = nullptr;
        v7 = mem<s32>(gc<u8>(0x805AC298)) + 56 * mem<u8>(mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 5380) + i) + 5384;
        for ( j = mem<u32>(v7 + 28); ; j = (u32*)mem<u32>(j) )
        {
          if ( !j )
          {
            mem<u32>(result + (1)) = P(v6);
            if ( v6 )
              mem<u32>(v6) = P(result);
            else
              mem<u32>(v7 + 28) = P(result);
            mem<u32>(result) = 0;
            goto LABEL_32;
          }
          if ( mem<u32>(j + (2)) > mem<u32>(result + (2)) )
            break;
          v6 = P(j);
        }
        mem<u32>(result) = P(j);
        mem<u32>(result + (1)) = P(v6);
        if ( v6 )
          mem<u32>(v6) = P(result);
        else
          mem<u32>(v7 + 28) = P(result);
        mem<u32>(j + (1)) = P(result);
      }
LABEL_32:
      ;
    }
  }
  else
  {
    for ( k = 0; k < 0x40; ++k )
    {
      result = P((u32*)GenerateNextTrackEvent((u8)k));
      if ( result )
      {
        v2 = mem<s32>(gc<u8>(0x805AC298));
        v3 = nullptr;
        for ( m = mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 5412); ; m = (u32*)mem<u32>(m) )
        {
          if ( !m )
          {
            mem<u32>(result + (1)) = P(v3);
            if ( v3 )
              mem<u32>(v3) = P(result);
            else
              mem<u32>(v2 + 5412) = P(result);
            mem<u32>(result) = 0;
            goto LABEL_16;
          }
          if ( mem<u32>(m + (2)) > mem<u32>(result + (2)) )
            break;
          v3 = P(m);
        }
        mem<u32>(result) = P(m);
        mem<u32>(result + (1)) = P(v3);
        if ( v3 )
          mem<u32>(v3) = P(result);
        else
          mem<u32>(v2 + 5412) = P(result);
        mem<u32>(m + (1)) = P(result);
      }
LABEL_16:
      ;
    }
  }
  return result;
}

// 8020B378 HandleTrackEvents
s32 HandleTrackEvents(s32 a1, u32 a2, s32 a3, u32* a4, u32* a5) {
    BeFrame frame_(96);  // original stack layout
    auto v34 = frame_.ref<s32>(8);
    auto v35 = frame_.ref<f64>(16);
    auto v36 = frame_.ref<s64>(24);
    auto v37 = frame_.ref<s64>(32);
    auto v38 = frame_.array<s32>(40);
    s32 v7 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    bool v11 = 0;
    s32 result = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    u32 v15 = 0;
    u32* v16 = nullptr;
    s32 v17 = 0;
    u32 v18 = 0;
    f64 v19 = 0;
    f64 v20 = 0;
    f64 v21 = 0;
    s32 v22 = 0;
    u32 j = 0;
    u32* v24 = nullptr;
    s32 v25 = 0;
    u32 i = 0;
    u32* NextTrackEvent = nullptr;
    u32* v28 = nullptr;
    u32* v29 = nullptr;
    u32* v30 = nullptr;
    u32* v31 = nullptr;
    u32 v32 = 0;
  v7 = 56 * (u8)a1;
  v34 = 0;
  v9 = (4 * a1) & 0x3FC;
  v10 = mem<s32>(gc<u8>(0x805AC298)) + v7 + 5384;
LABEL_65:
  while ( 1 )
  {
    v31 = P(mem<u32>(v10 + 28));
    v32 = v31 ? mem<u32>(v31 + (2)) : 0;
    if ( v32 > mem<u32>(v10 + 8 * mem<u8>(v10 + 48) + 36) )
      break;
    if ( v31 )
    {
      v11 = mem<u32>(v31) == 0;
      mem<u32>(v10 + 28) = P(mem<u32>(v31));
      if ( !v11 )
        mem<u32>(mem<u32>(v10 + 28) + 4) = 0;
    }
    if ( v31 )
    {
      v29 = P((u32*)HandleEvent((s32)v31, a1, P((frame_ + 8)), (s32)a4, (u16)a5));
      if ( v29 )
      {
        a4 = P(mem<u32>(v10 + 28));
        v30 = nullptr;
        while ( 1 )
        {
          if ( !a4 )
          {
            mem<u32>(v29 + (1)) = P(v30);
            if ( v30 )
              mem<u32>(v30) = P(v29);
            else
              mem<u32>(v10 + 28) = P(v29);
            mem<u32>(v29) = 0;
            goto LABEL_65;
          }
          if ( mem<u32>(a4 + (2)) > mem<u32>(v29 + (2)) )
            break;
          v30 = P(a4);
          a4 = P((u32*)mem<u32>(a4));
        }
        mem<u32>(v29) = P(a4);
        mem<u32>(v29 + (1)) = P(v30);
        if ( v30 )
          mem<u32>(v30) = P(v29);
        else
          mem<u32>(v10 + 28) = P(v29);
        mem<u32>(a4 + (1)) = P(v29);
      }
    }
    else
    {
      if ( !v34 )
      {
        result = 0;
        goto LABEL_70;
      }
      v34 = 0;
      mem<u8>(v10 + 48) ^= 1u;
      mem<u32>(v10 + 8 * mem<u8>(v10 + 48) + 36) = P(mem<u32>(v9 + mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 280) + 20));
      mem<u32>(v10 + ((8 * mem<u8>(v10 + 48)) & 0x7F8) + 32) = P(mem<u32>(v10 + 8 * (mem<u8>(v10 + 48) ^ 1) + 32));
      v13 = mem<u32>(v7 + mem<s32>(gc<u8>(0x805AC298)) + 5384);
      if ( v13 )
      {
        mem<u32>(v7 + mem<s32>(gc<u8>(0x805AC298)) + 5388) = P(v13);
        v14 = mem<s32>(gc<u8>(0x805AC298)) + v7 + 5384;
        if ( mem<u32>(v14) )
        {
          while ( 1 )
          {
            v16 = P(mem<u32>(v14 + 4));
            if ( mem<u32>(v16) == -1 || mem<u32>(v16) > mem<u32>(v14 + 8 * mem<u8>(v14 + 48) + 36) )
              break;
            if ( (mem<u32>(mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 280) + 16) & 0x40000000) != 0 )
            {
              v15 = mem<u32>(v16 + (1));
              mem<u32>(v14 + 8) = P(v15);
              synthSetBpm(v15 >> 10, (u8)mem<s32>(gc<u8>(0x805AC290)), a1);
            }
            else
            {
              synthSetBpm(P(mem<u32>(v16 + (1))), (u8)mem<s32>(gc<u8>(0x805AC290)), a1);
              mem<u32>(v14 + 8) = P(mem<u32>(mem<u32>(v14 + 4) + 4) << 10);
            }
            mem<u32>(v14 + 4) += 8;
          }
        }
        v17 = mem<s32>(gc<u8>(0x805AC298)) + v7 + 5384;
        v18 = mem<u16>(v17 + 50);
        v35 = mem<u32>(v17 + 8);
        v36 = a2 | 0x4330000000000000LL;
        v37 = v18 | 0x4330000000000000LL;
        v19 = (f32)((f32)(2.4414062e-08f * (f32)((f32)((f64)(u32)(mem<u32>(v17 + 8))) * (f32)((f64)(u32)(a2)))) * (f32)(0.00390625f * (f32)((f64)(u32)(v18))));
        v20 = fmod( (f32)(65536.0f * (f32)((f32)(2.4414062e-08f * (f32)((f32)((f64)(u32)(mem<u32>(v17 + 8))) * (f32)((f64)(u32)(a2)))) * (f32)(0.00390625f * (f32)((f64)(u32)(v18))))), 65536.0);
        mem<u32>(v17 + 8 * mem<u8>(v17 + 48) + 12) = P((u32)((f32)v20));
        v21 = floor(v19);
        v22 = 8 * mem<u8>(v17 + 48) + 16;
        v38[1] = (s32)(f32)v21;
        mem<u32>(v17 + v22) = P(v38[1]);
      }
      ++mem<u16>(v10 + 52);
      if ( mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 5380) )
      {
        for ( i = 0; i < 0x40; ++i )
        {
          if ( (u8)a1 == mem<u8>(mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 5380) + i) )
          {
            NextTrackEvent = P((u32*)GenerateNextTrackEvent((u8)i));
            if ( NextTrackEvent )
            {
              v28 = nullptr;
              a5 = P((u32*)(mem<s32>(gc<u8>(0x805AC298)) + v7 + 5384));
              for ( a4 = (u32*)mem<u32>(a5 + (7)); ; a4 = (u32*)mem<u32>(a4) )
              {
                if ( !a4 )
                {
                  mem<u32>(NextTrackEvent + (1)) = P(v28);
                  if ( v28 )
                    mem<u32>(v28) = P(NextTrackEvent);
                  else
                    mem<u32>(a5 + (7)) = P(NextTrackEvent);
                  mem<u32>(NextTrackEvent) = 0;
                  goto LABEL_50;
                }
                if ( mem<u32>(a4 + (2)) > mem<u32>(NextTrackEvent + (2)) )
                  break;
                v28 = P(a4);
              }
              mem<u32>(NextTrackEvent) = P(a4);
              mem<u32>(NextTrackEvent + (1)) = P(v28);
              if ( v28 )
                mem<u32>(v28) = P(NextTrackEvent);
              else
                mem<u32>(a5 + (7)) = P(NextTrackEvent);
              mem<u32>(a4 + (1)) = P(NextTrackEvent);
            }
          }
LABEL_50:
          ;
        }
      }
      else
      {
        for ( j = 0; j < 0x40; ++j )
        {
          v24 = P((u32*)GenerateNextTrackEvent((u8)j));
          if ( v24 )
          {
            v25 = mem<s32>(gc<u8>(0x805AC298));
            a4 = nullptr;
            for ( a5 = mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 5412); ; a5 = (u32*)mem<u32>(a5) )
            {
              if ( !a5 )
              {
                mem<u32>(v24 + (1)) = P(a4);
                if ( a4 )
                  mem<u32>(a4) = P(v24);
                else
                  mem<u32>(v25 + 5412) = P(v24);
                mem<u32>(v24) = 0;
                goto LABEL_33;
              }
              if ( mem<u32>(a5 + (2)) > mem<u32>(v24 + (2)) )
                break;
              a4 = P(a5);
            }
            mem<u32>(v24) = P(a5);
            mem<u32>(v24 + (1)) = P(a4);
            if ( a4 )
              mem<u32>(a4) = P(v24);
            else
              mem<u32>(v25 + 5412) = P(v24);
            mem<u32>(a5 + (1)) = P(v24);
          }
LABEL_33:
          ;
        }
      }
    }
  }
  result = 1;
LABEL_70:
  return result;
}

// 8020B814 seqHandle
void seqHandle(u32 deltaTime) {
    f64 v6 = 0;
    s32 i = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    u32 v10 = 0;
    u32* v11 = nullptr;
    s32 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    s32 v15 = 0;
    u32* v16 = nullptr;
    u32* v17 = nullptr;
    u32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;
    s32 m = 0;
    bool v23 = 0;
    s32 v24 = 0;
    s32 v25 = 0;
    s32 v26 = 0;
    u32* n = nullptr;
    s32 v28 = 0;
    u32* v29 = nullptr;
    u32* v30 = nullptr;
    bool v31 = 0;
    u32 v32 = 0;
    u32 v33 = 0;
    f64 v34 = 0;
    u32 v36 = 0;
    f64 v37 = 0;
    s32 v38 = 0;
    f64 v39 = 0;
    s32 v40 = 0;
    u32 v41 = 0;
    u32* v42 = nullptr;
    s32 v43 = 0;
    f64 v44 = 0;
    s32 v45 = 0;
    u32* v46 = nullptr;
    u32* v47 = nullptr;
    s32 v48 = 0;
    u32 v49 = 0;
    s32 v50 = 0;
    s32 v51 = 0;
    s32 j = 0;
    bool v53 = 0;
    s32 v54 = 0;
    s32 v55 = 0;
    u32* k = nullptr;
    s32 v57 = 0;
    u32* v58 = nullptr;
    u32* v59 = nullptr;
    bool v60 = 0;
    s32 v61 = 0;
    s32 v62 = 0;
    u32 v63 = 0;
    u32 v64 = 0;
    s32 v65 = 0;
    u32 v66 = 0;
    u32 v67 = 0;
    u32 ii = 0;
    s32* v69 = nullptr;
    u32* v70 = nullptr;
    u32* v71 = nullptr;
    u32* v72 = nullptr;
    bool v73 = 0;
    f64 v79 = 0;
    s64 v80 = 0;
    s64 v81 = 0;
    s64 v82 = 0;
    f64 v83 = 0;
  v6 = deltaTime;
  if ( deltaTime )
  {
    for ( i = mem<s32>(gc<u8>(0x805AC2A4)); i; i = v8 )
    {
      v8 = mem<u32>(i);
      mem<s32>(gc<u8>(0x805AC298)) = P(i);
      mem<s32>(gc<u8>(0x805AC290)) = P(mem<u8>(i + 9));
      mem<u8>(gc<u8>(0x805AC28C)) = P(synthIsFadeOutActive(mem<u8>(i + 3792)));
      if ( mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 5380) )
      {
        v34 = 2.4414062e-08f;
        v19 = 0;
        v36 = 0;
        v37 = 0.00390625f;
        v38 = 0;
        v39 = 65536.0f;
        do
        {
          v40 = mem<s32>(gc<u8>(0x805AC298)) + 56 * (u8)v36 + 5384;
          if ( mem<u32>(v40) )
          {
            while ( 1 )
            {
              v42 = P(mem<u32>(v40 + 4));
              if ( mem<u32>(v42) == -1 || mem<u32>(v42) > mem<u32>(v40 + 8 * mem<u8>(v40 + 48) + 36) )
                break;
              if ( (mem<u32>(mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 280) + 16) & 0x40000000) != 0 )
              {
                v41 = mem<u32>(v42 + (1));
                mem<u32>(v40 + 8) = P(v41);
                synthSetBpm(v41 >> 10, (u8)mem<s32>(gc<u8>(0x805AC290)), (u8)v36);
              }
              else
              {
                synthSetBpm(P(mem<u32>(v42 + (1))), (u8)mem<s32>(gc<u8>(0x805AC290)), (u8)v36);
                mem<u32>(v40 + 8) = P(mem<u32>(mem<u32>(v40 + 4) + 4) << 10);
              }
              mem<u32>(v40 + 4) += 8;
            }
          }
          v43 = mem<s32>(gc<u8>(0x805AC298)) + v38 + 5384;
          v83 = mem<u32>(v43 + 8);
          v81 = mem<u16>(v43 + 50) | 0x4330000000000000LL;
          v44 = fmod( (f32)((f32)v39 * (f32)((f32)((f32)v34 * (f32)((f32)((f64)(u32)(mem<u32>(v43 + 8))) * (f32)((f64)(u32)(deltaTime)))) * (f32)((f32)v37 * (f32)((f64)(u32)(mem<u16>(v43 + 50)))))), 65536.0);
          mem<u32>(v43 + 8 * mem<u8>(v43 + 48) + 12) = P((u32)((f32)v44));
          v45 = (s32)(f32)floor((f32)((f32)((f32)v34 * (f32)((f32)((f64)(u32)(mem<u32>(v43 + 8))) * (f32)((f64)(u32)(deltaTime)))) * (f32)((f32)v37 * (f32)((f64)(u32)(mem<u16>(v43 + 50))))));
          mem<u32>(v43 + 8 * mem<u8>(v43 + 48) + 16) = P(v45);
          v48 = HandleTrackEvents((u8)v36++, (deltaTime), v45, P(v47), P(v46));
          v19 |= v48;
          v38 += 56;
        }
        while ( v36 < 0x10 );
        v49 = 0;
        v50 = 0;
        v51 = 0;
        do
        {
          for ( j = mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + v50 + 3684); j; j = mem<u32>(v50 + mem<s32>(gc<u8>(0x805AC298)) + 3684) )
          {
            if ( mem<u32>(j + 12) > mem<u32>(v51 + mem<s32>(gc<u8>(0x805AC298)) + 56 * mem<u8>(j + 16) + 5420) )
              break;
            synthSendKeyOff(P(mem<u32>(j + 8)));
            v53 = mem<u32>(j) == 0;
            mem<u32>(v50 + mem<s32>(gc<u8>(0x805AC298)) + 3684) = P(mem<u32>(j));
            if ( !v53 )
              mem<u32>(mem<u32>(v50 + mem<s32>(gc<u8>(0x805AC298)) + 3684) + 4) = 0;
            v54 = mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 3692);
            mem<u32>(j) = v54;
            if ( v54 )
              mem<u32>(mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 3692) + 4) = P(j);
            mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 3692) = P(j);
          }
          ++v49;
          v51 += 8;
          v50 += 4;
        }
        while ( v49 < 2 );
        v55 = 0;
        if ( mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 3684) || mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 3688) )
          v55 = 1;
        v26 = v55;
        if ( !mem<u8>(mem<s32>(gc<u8>(0x805AC298)) + 3842) )
        {
          for ( k = mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 3692); k; k = v58 )
          {
            v57 = mem<u32>(k + (2));
            v58 = P((u32*)mem<u32>(k));
            if ( v57 != -1 && sndFXCheck(v57) == -1 )
            {
              if ( mem<u32>(k) )
                mem<u32>(mem<u32>(k) + 4) = P(mem<u32>(k + (1)));
              v59 = P((u32*)mem<u32>(k + (1)));
              if ( v59 )
                mem<u32>(v59) = P(mem<u32>(k));
              else
                mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 3692) = P(mem<u32>(k));
              v60 = mem<s32>(gc<u8>(0x805AC294)) == 0;
              mem<u32>(k) = P(mem<s32>(gc<u8>(0x805AC294)));
              if ( !v60 )
                mem<u32>(mem<s32>(gc<u8>(0x805AC294)) + 4) = P(k);
              mem<u32>(k + (1)) = 0;
              mem<s32>(gc<u8>(0x805AC294)) = P((s32)k);
            }
          }
        }
        v61 = 0;
        mem<u8>(mem<s32>(gc<u8>(0x805AC298)) + 3842) = P(mem<u8>(mem<s32>(gc<u8>(0x805AC298)) + 3842) + 1 - 5 * (((s32)((u64)(1717986919LL * (mem<u8>(mem<s32>(gc<u8>(0x805AC298)) + 3842) + 1)) >> 32) >> 1) + ((s32)((u64)(1717986919LL * (mem<u8>(mem<s32>(gc<u8>(0x805AC298)) + 3842) + 1)) >> 32) >> 1 < 0)));
        v62 = 8;
        do
        {
          v63 = mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + v61 + 5416) + mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + v61 + 5396);
          mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + v61 + 5416) = P((u16)(mem<u16>(mem<s32>(gc<u8>(0x805AC298)) + v61 + 5416) + mem<u16>(mem<s32>(gc<u8>(0x805AC298)) + v61 + 5396)));
          mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + v61 + 5420) += hiword(v63) + mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + v61 + 5400);
          v64 = mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + v61 + 5424) + mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + v61 + 5404);
          mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + v61 + 5424) = P((u16)(mem<u16>(mem<s32>(gc<u8>(0x805AC298)) + v61 + 5424) + mem<u16>(mem<s32>(gc<u8>(0x805AC298)) + v61 + 5404)));
          mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + v61 + 5428) += hiword(v64) + mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + v61 + 5408);
          v65 = v61 + 56;
          v66 = mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + v65 + 5416) + mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + v65 + 5396);
          mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + v65 + 5416) = P((u16)(mem<u16>(mem<s32>(gc<u8>(0x805AC298)) + v65 + 5416) + mem<u16>(mem<s32>(gc<u8>(0x805AC298)) + v65 + 5396)));
          mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + v65 + 5420) += hiword(v66) + mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + v65 + 5400);
          v67 = mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + v65 + 5424) + mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + v65 + 5404);
          mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + v65 + 5424) = P((u16)(mem<u16>(mem<s32>(gc<u8>(0x805AC298)) + v65 + 5424) + mem<u16>(mem<s32>(gc<u8>(0x805AC298)) + v65 + 5404)));
          mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + v65 + 5428) += hiword(v67) + mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + v65 + 5408);
          v61 = v65 + 56;
          --v62;
        }
        while ( v62 );
      }
      else
      {
        v9 = mem<s32>(gc<u8>(0x805AC298)) + 5384;
        if ( mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 5384) )
        {
          while ( 1 )
          {
            v11 = P(mem<u32>(v9 + 4));
            if ( mem<u32>(v11) == -1 || mem<u32>(v11) > mem<u32>(v9 + 8 * mem<u8>(v9 + 48) + 36) )
              break;
            if ( (mem<u32>(mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 280) + 16) & 0x40000000) != 0 )
            {
              v10 = mem<u32>(v11 + (1));
              mem<u32>(v9 + 8) = P(v10);
              synthSetBpm(v10 >> 10, (u8)mem<s32>(gc<u8>(0x805AC290)), 0);
            }
            else
            {
              synthSetBpm(P(mem<u32>(v11 + (1))), (u8)mem<s32>(gc<u8>(0x805AC290)), 0);
              mem<u32>(v9 + 8) = P(mem<u32>(mem<u32>(v9 + 4) + 4) << 10);
            }
            mem<u32>(v9 + 4) += 8;
          }
        }
        v12 = mem<s32>(gc<u8>(0x805AC298)) + 5384;
        v79 = mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 5392);
        v80 = (deltaTime) | 0x4330000000000000LL;
        v82 = mem<u16>(mem<s32>(gc<u8>(0x805AC298)) + 5434) | 0x4330000000000000LL;
        v13 = (f32)((f32)(2.4414062e-08f * (f32)((f32)((f64)(u32)(mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 5392))) * (f32)((f64)(u32)((deltaTime))))) * (f32)(0.00390625f * (f32)((f64)(u32)(mem<u16>(mem<s32>(gc<u8>(0x805AC298)) + 5434)))));
        v14 = fmod( (f32)(65536.0f * (f32)((f32)(2.4414062e-08f * (f32)((f32)((f64)(u32)(mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 5392))) * (f32)((f64)(u32)((deltaTime))))) * (f32)(0.00390625f * (f32)((f64)(u32)(mem<u16>(mem<s32>(gc<u8>(0x805AC298)) + 5434)))))), 65536.0);
        mem<u32>(v12 + 8 * mem<u8>(v12 + 48) + 12) = P((u32)((f32)v14));
        v15 = (s32)(f32)floor(v13);
        mem<u32>(v12 + 8 * mem<u8>(v12 + 48) + 16) = P(v15);
        v18 = 0;
        v19 = HandleTrackEvents(0, (deltaTime), v15, P(v17), P(v16));
        v20 = 0;
        v21 = 0;
        do
        {
          for ( m = mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + v20 + 3684); m; m = mem<u32>(v20 + mem<s32>(gc<u8>(0x805AC298)) + 3684) )
          {
            if ( mem<u32>(m + 12) > mem<u32>(v21 + mem<s32>(gc<u8>(0x805AC298)) + 56 * mem<u8>(m + 16) + 5420) )
              break;
            synthSendKeyOff(P(mem<u32>(m + 8)));
            v23 = mem<u32>(m) == 0;
            mem<u32>(v20 + mem<s32>(gc<u8>(0x805AC298)) + 3684) = P(mem<u32>(m));
            if ( !v23 )
              mem<u32>(mem<u32>(v20 + mem<s32>(gc<u8>(0x805AC298)) + 3684) + 4) = 0;
            v24 = mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 3692);
            mem<u32>(m) = v24;
            if ( v24 )
              mem<u32>(mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 3692) + 4) = P(m);
            mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 3692) = P(m);
          }
          ++v18;
          v21 += 8;
          v20 += 4;
        }
        while ( v18 < 2 );
        v25 = 0;
        if ( mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 3684) || mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 3688) )
          v25 = 1;
        v26 = v25;
        if ( !mem<u8>(mem<s32>(gc<u8>(0x805AC298)) + 3842) )
        {
          for ( n = mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 3692); n; n = v29 )
          {
            v28 = mem<u32>(n + (2));
            v29 = P((u32*)mem<u32>(n));
            if ( v28 != -1 && sndFXCheck(v28) == -1 )
            {
              if ( mem<u32>(n) )
                mem<u32>(mem<u32>(n) + 4) = P(mem<u32>(n + (1)));
              v30 = P((u32*)mem<u32>(n + (1)));
              if ( v30 )
                mem<u32>(v30) = P(mem<u32>(n));
              else
                mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 3692) = P(mem<u32>(n));
              v31 = mem<s32>(gc<u8>(0x805AC294)) == 0;
              mem<u32>(n) = P(mem<s32>(gc<u8>(0x805AC294)));
              if ( !v31 )
                mem<u32>(mem<s32>(gc<u8>(0x805AC294)) + 4) = P(n);
              mem<u32>(n + (1)) = 0;
              mem<s32>(gc<u8>(0x805AC294)) = P((s32)n);
            }
          }
        }
        mem<u8>(mem<s32>(gc<u8>(0x805AC298)) + 3842) = P(mem<u8>(mem<s32>(gc<u8>(0x805AC298)) + 3842) + 1 - 5 * (((s32)((u64)(1717986919LL * (mem<u8>(mem<s32>(gc<u8>(0x805AC298)) + 3842) + 1)) >> 32) >> 1) + ((s32)((u64)(1717986919LL * (mem<u8>(mem<s32>(gc<u8>(0x805AC298)) + 3842) + 1)) >> 32) >> 1 < 0)));
        v32 = mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 5416) + mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 5396);
        mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 5416) = P((u16)(mem<u16>(mem<s32>(gc<u8>(0x805AC298)) + 5416) + mem<u16>(mem<s32>(gc<u8>(0x805AC298)) + 5396)));
        mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 5420) += hiword(v32) + mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 5400);
        v33 = mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 5424) + mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 5404);
        mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 5424) = P((u16)(mem<u16>(mem<s32>(gc<u8>(0x805AC298)) + 5424) + mem<u16>(mem<s32>(gc<u8>(0x805AC298)) + 5404)));
        mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 5428) += hiword(v33) + mem<u32>(mem<s32>(gc<u8>(0x805AC298)) + 5408);
      }
      if ( !v19 && !v26 )
      {
        for ( ii = 0; ii < 0x10; ++ii )
          inpSetMidiCtrl14(64, ii, mem<s32>(gc<u8>(0x805AC290)), 0);
        v69 = P(mem<u32>(i + 4));
        if ( v69 )
          mem<s32>(v69) = P(v8);
        else
          mem<s32>(gc<u8>(0x805AC2A4)) = P(v8);
        if ( v8 )
          mem<u32>(v8 + 4) = P(mem<u32>(i + 4));
        v70 = P(mem<u32>(i + 3684));
        if ( v70 )
        {
          while ( mem<u32>(v70) )
            v70 = P((u32*)mem<u32>(v70));
          if ( mem<s32>(gc<u8>(0x805AC294)) )
          {
            mem<u32>(v70) = P(mem<s32>(gc<u8>(0x805AC294)));
            mem<u32>(mem<s32>(gc<u8>(0x805AC294)) + 4) = P(v70);
          }
          mem<s32>(gc<u8>(0x805AC294)) = P(mem<u32>(i + 3684));
          mem<u32>(i + 3684) = 0;
        }
        v71 = P(mem<u32>(i + 3688));
        if ( v71 )
        {
          while ( mem<u32>(v71) )
            v71 = P((u32*)mem<u32>(v71));
          if ( mem<s32>(gc<u8>(0x805AC294)) )
          {
            mem<u32>(v71) = P(mem<s32>(gc<u8>(0x805AC294)));
            mem<u32>(mem<s32>(gc<u8>(0x805AC294)) + 4) = P(v71);
          }
          mem<s32>(gc<u8>(0x805AC294)) = P(mem<u32>(i + 3688));
          mem<u32>(i + 3688) = 0;
        }
        v72 = P(mem<u32>(i + 3692));
        if ( v72 )
        {
          while ( mem<u32>(v72) )
            v72 = P((u32*)mem<u32>(v72));
          if ( mem<s32>(gc<u8>(0x805AC294)) )
          {
            mem<u32>(v72) = P(mem<s32>(gc<u8>(0x805AC294)));
            mem<u32>(mem<s32>(gc<u8>(0x805AC294)) + 4) = P(v72);
          }
          mem<s32>(gc<u8>(0x805AC294)) = P(mem<u32>(i + 3692));
          mem<u32>(i + 3692) = 0;
        }
        mem<u8>(i + 8) = 0;
        mem<u32>(i + 4) = 0;
        v73 = mem<s32>(gc<u8>(0x805AC29C)) == 0;
        mem<u32>(i) = mem<s32>(gc<u8>(0x805AC29C));
        if ( !v73 )
          mem<u32>(mem<s32>(gc<u8>(0x805AC29C)) + 4) = P(i);
        mem<s32>(gc<u8>(0x805AC29C)) = P(i);
      }
    }
  }

}

// 8020C230 seqInit
s64 seqInit() {
    u32* v0 = nullptr;
    u16* v1 = nullptr;
    s32 v2 = 0;
    s32 v3 = 0;
    u32* v4 = nullptr;
    u32* v5 = nullptr;
    s64 result = 0;
    s32 v7 = 0;
    u32* v8 = nullptr;
    u32* v9 = nullptr;
    bool v10 = 0;
    u32* v11 = nullptr;
    u32* v12 = nullptr;
    u32* v13 = nullptr;
    u32* v14 = nullptr;
    u32* v15 = nullptr;
    u32* v16 = nullptr;
    u32* v17 = nullptr;
    u32* v18 = nullptr;
    u32* v19 = nullptr;
    u32* v20 = nullptr;
    u32* v21 = nullptr;
    u32* v22 = nullptr;

  v0 = P(P(gc<u8>(0x8057B468)));
  v1 = P(P(gc<u8>(0x805878A8)));
  mem<s32>(gc<u8>(0x805AC2A4)) = 0;
  v2 = 0;
  mem<s32>(gc<u8>(0x805AC2A0)) = 0;
  v3 = 8;
  do
  {
    if ( v2 )
    {
      mem<u32>(v0 - (1570)) = P(v0);
      mem<u32>(v0 + (1)) = P(P(gc<u8>(0x8057B468) + 4 * (1570 * v2 - 1570)));
    }
    else
    {
      mem<s32>(gc<u8>(0x805AC29C)) = P((s32)v0);
      mem<u32>(v0 + (1)) = 0;
    }
    mem<u16>(v1) = -1;
    v4 = nullptr;
    mem<u16>(v1 + (1)) = -1;
    mem<u16>(v1 + (2)) = -1;
    mem<u16>(v1 + (3)) = -1;
    mem<u16>(v1 + (4)) = -1;
    mem<u16>(v1 + (5)) = -1;
    mem<u16>(v1 + (6)) = -1;
    mem<u16>(v1 + (7)) = -1;
    mem<u16>(v1 + (8)) = -1;
    mem<u16>(v1 + (9)) = -1;
    mem<u16>(v1 + (10)) = -1;
    mem<u16>(v1 + (11)) = -1;
    mem<u16>(v1 + (12)) = -1;
    mem<u16>(v1 + (13)) = -1;
    mem<u8>(reinterpret_cast<u8*>(v0) + 9) = P(v2++);
    mem<u16>(v1 + (14)) = -1;
    mem<u8>(reinterpret_cast<u8*>(v0) + 8) = 0;
    v0 += 1570;
    mem<u16>(v1 + (15)) = -1;
    v1 += 16;
    --v3;
  }
  while ( v3 );
  v5 = P(P(gc<u8>(0x8057A068)));
  result = set_hidword(result, P(P(gc<u8>(0x8057B468) + 4 * (1570 * v2))));
  result = set_lodword(result, P(0));
  mem<u32>((u32)((u64)(result) >> 32) - 6280) = 0;
  mem<s32>(gc<u8>(0x805AC294)) = P((s32)(gc<u8>(0x8057A068)));
  v7 = 32;
  do
  {
    mem<u32>(v5 + (1)) = P(v4);
    if ( v4 )
      mem<u32>(v4) = P(v5);
    v8 = P(v5);
    mem<u32>(v5 + (6)) = P(v5);
    v10 = v5 == nullptr;
    v9 = P(v5 + 5);
    if ( !v10 )
      mem<u32>(v8) = P(v9);
    v11 = P(v9);
    mem<u32>(v9 + (6)) = P(v9);
    v10 = v9 == nullptr;
    v12 = P(v9 + 5);
    if ( !v10 )
      mem<u32>(v11) = P(v12);
    v13 = P(v12);
    mem<u32>(v12 + (6)) = P(v12);
    v10 = v12 == nullptr;
    v14 = P(v12 + 5);
    if ( !v10 )
      mem<u32>(v13) = P(v14);
    v15 = P(v14);
    mem<u32>(v14 + (6)) = P(v14);
    v10 = v14 == nullptr;
    v16 = P(v14 + 5);
    if ( !v10 )
      mem<u32>(v15) = P(v16);
    v17 = P(v16);
    mem<u32>(v16 + (6)) = P(v16);
    v10 = v16 == nullptr;
    v18 = P(v16 + 5);
    if ( !v10 )
      mem<u32>(v17) = P(v18);
    v19 = P(v18);
    mem<u32>(v18 + (6)) = P(v18);
    v10 = v18 == nullptr;
    v20 = P(v18 + 5);
    if ( !v10 )
      mem<u32>(v19) = P(v20);
    v21 = P(v20);
    mem<u32>(v20 + (6)) = P(v20);
    v10 = v20 == nullptr;
    v22 = P(v20 + 5);
    if ( !v10 )
      mem<u32>(v21) = P(v22);
    v4 = P(v22);
    v5 = P(v22 + 5);
    result = set_lodword(result, P(result + 7));
    --v7;
  }
  while ( v7 );
  mem<u32>(v4) = 0;
  mem<s32>(gc<u8>(0x805AC288)) = 0;
  return result;
}

// 8020C3D8 synthSetBpm
char* synthSetBpm(s32 a1, s32 a2, s32 a3) {
    u32 v3 = 0;
    char* result = nullptr;

  if ( (u8)a2 == 255 )
    a2 = 8;
  v3 = 12288 * a1;
  result = P((char*)(gc<u8>(0x805879A8)) + ((a2 << 6) & 0x3FC0));
  mem<u32>(&result[(4 * a3) & 0x3FC]) = v3 / 0xF0;
  return result;
}

// 8020C41C synthGetTicksPerSecond
s32 synthGetTicksPerSecond(s32 a1) {
    s32 v1 = 0;

  v1 = 8;
  if ( mem<u8>(a1 + 290) != 255 )
    v1 = mem<u8>(a1 + 290);
  return mem<s32>(gc<u8>(0x805879A8) + 4 * (16 * v1 + mem<u8>(a1 + 291)));
}

// 8020C450 synthInitPortamento
s32 synthInitPortamento(s32 a1) {
    s64 v1 = 0;
    s64 v2 = 0;

  v1 = set_hidword(v1, P(mem<u32>(a1 + 280)));
  v2 = v1 & 0x2000000000000LL;
  if ( (v1 & 0x2000000000000LL) == 0 )
  {
    if ( mem<u8>(a1 + 307) == 1 )
    {
      v2 = set_hidword(v2, P(mem<u32>(a1 + 280) & 0x1000));
      if ( v2 )
        mem<u32>(a1 + 320) = P(mem<u32>(a1 + 312));
      else
        mem<u32>(a1 + 320) = 0;
    }
    else
    {
      mem<u32>(a1 + 320) = P(mem<u32>(a1 + 312));
    }
    mem<u32>(a1 + 316) = P(mem<u8>(a1 + 306) << 16);
  }
  return a1;
}

// 8020C4C8 do_voice_portamento
s32 do_voice_portamento(u8 a1, u8 a2, u8 a3, s32 a4, s32* a5) {
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v8 = 0;
    s16 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    u32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 result = 0;
    s32 New = 0;
  v8 = mem<s32>(gc<u8>(0x805AC2D8));
  v13 = a1;
  v14 = 0;
  v15 = -1;
  v16 = 0;
  v17 = 0;
  while ( v16 < (u8)mem<u8>(gc<u8>(0x80587DF8)) )
  {
    if ( !mem<u8>(v8 + 284) && mem<u32>(v8 + 244) != -1 && mem<u8>(v8 + 289) == a2 && mem<u8>(v8 + 290) == a3 )
    {
      v18 = mem<u32>(v8 + 280);
      if ( (v18 & 2) != 0 )
        v14 = 1;
      if ( (v18 & 0x10) != 0 && mem<u32>(v8 + 280) & 8 ^ 8 | mem<u32>(v8 + 276) & 0x100 && hwIsActive(v16) )
      {
        if ( v15 == -1 && (mem<u32>(v8 + 280) & 0x20002) == 0x20002 )
        {
          result = -1;
          mem<s32>(a5) = 1;
          goto LABEL_23;
        }
        v6 = v8;
        mem<u32>(v8 + 316) = P((mem<u16>(v8 + 302) << 16) + (mem<s8>(v8 + 304) << 16) / 100);
        mem<u8>(v8 + 306) = P(mem<u16>(v8 + 302));
        mem<u16>(v8 + 302) = P(v13 + (u8)mem<u16>(v8 + 302) - mem<u8>(v8 + 305));
        mem<u8>(v8 + 305) = P(a1);
        mem<u8>(v8 + 304) = 0;
        mem<u32>(v8 + 320) = 0;
        mem<u32>(v8 + 280) |= 0x20000u;
        vidRemoveVoiceReferences(P((u32*)(mem<s32>(gc<u8>(0x805AC2D8)) + v17)));
        if ( v15 == -1 )
        {
          mem<u32>(v8 + 236) = -1;
          mem<u32>(v8 + 240) = -1;
          New = vidMakeNew(P((u32*)(mem<s32>(gc<u8>(0x805AC2D8)) + v17)), a4);
          v5 = mem<u32>(v8 + 244);
          v15 = New;
        }
        else
        {
          mem<u32>(mem<s32>(gc<u8>(0x805AC2D8)) + 1112 * (u8)v5 + 236) = P(mem<u32>(v8 + 244));
          mem<u32>(v8 + 240) = P(v5);
          v5 = mem<u32>(v8 + 244);
          vidMakeNew(P((u32*)(mem<s32>(gc<u8>(0x805AC2D8)) + v17)), 0);
        }
      }
    }
    v17 += 1112;
    ++v16;
    v8 += 1112;
  }
  if ( v15 == -1 )
  {
    mem<s32>(a5) = P(v14);
  }
  else
  {
    voiceSetLastStarted(P((u8*)v6));
    inpSetMidiLastNote(mem<u8>(v6 + 289), mem<u8>(v6 + 290), mem<u16>(v6 + 302));
    mem<s32>(a5) = 0;
  }
  result = v15;
LABEL_23:
  return result;
}

// 8020C768 StartLayer
s32 StartLayer(s32 a1, s16 a2, s32 a3, s32 a4, char a5, u8 a6, u8 a7, s32 a8, s32 a9, s32 a10, s32 a11, s32 a12, s32 a13, s32 a14, s32 a15, s32 a16) {
    BeFrame frame_(128);  // original stack layout
    auto v43 = frame_.ref<s16>(42);
    auto v44 = frame_.ref<s32>(44);
    auto v45 = frame_.ref<s32>(48);
    auto v46 = frame_.ref<s32>(52);
    s32 started = 0;
    s32 i = 0;
    s32 Root = 0;
    u16* Macro = nullptr;
    u32 v26 = 0;
    char v27 = 0;
    s32 v28 = 0;
    s32 v29 = 0;
    s32 v30 = 0;
    s32 v31 = 0;
    s32 v32 = 0;
    s32 v33 = 0;
    char v34 = 0;
    s16 v35 = 0;
    s32 v36 = 0;
    s32 v37 = 0;
    u32 v38 = 0;
    s32 v39 = 0;
    s32 v40 = 0;
  Root = -1;
  Macro = P((u16*)dataGetMacro(a1, P((frame_ + 42))));
  if ( Macro )
  {
    v26 = a5 & 0x7F;
    v46 = a7;
    v27 = a5 & 0x80;
    v45 = a6;
    while ( v43 )
    {
      v28 = mem<u16>(Macro);
      if ( v28 != 0xFFFF && mem<u8>(reinterpret_cast<u8*>(Macro) + 2) <= v26 && mem<u8>(reinterpret_cast<u8*>(Macro) + 3) >= v26 )
      {
        v29 = v26 + mem<s8>(reinterpret_cast<u8*>(Macro) + 4);
        if ( v29 <= 127 )
          v30 = v29 & ~(v29 >> 31);
        else
          v30 = set_lobyte(P(v30), 127);
        if ( (v28 & 0xC000) == 0 )
        {
          if ( (u16)inpGetMidiCtrl(0x41u, a8, a9) <= 0x1F80u )
          {
            started = -1;
            v31 = 1;
          }
          else
          {
            started = do_voice_portamento(v30 & 0x7F, a8, a9, 0, P((frame_ + 44)));
            v31 = v44 == 0;
          }
          if ( !v31 )
            goto LABEL_43;
          if ( started != -1 )
            goto LABEL_34;
        }
        v32 = mem<u8>(reinterpret_cast<u8*>(Macro) + 8);
        if ( (v32 & 0x80) != 0 )
        {
          v34 = 0x80;
        }
        else
        {
          v33 = v32 - 64 + v46;
          if ( v33 >= 0 )
          {
            v34 = 127;
            if ( v33 <= 127 )
              v34 = v33;
          }
          else
          {
            v34 = 0;
          }
        }
        v35 = a2 + mem<u16>(Macro + (3));
        v36 = (u8)((s8)(v45 * mem<u8>(reinterpret_cast<u8*>(Macro) + 5)) / 127);
        if ( v35 <= 255 )
          v37 = v35 & ~(v35 >> 31);
        else
          v37 = set_loword(P(v37), 255);
        v38 = mem<u16>(Macro);
        a2 = v37;
        if ( (v38 & 0xC000) == 0x4000 )
        {
          started = StartKeymap( v38, v37, a3, a4, (u8)(v30 | v27), v36, v34, a8, (u8)a9, (u8)a10, (u16)a11, (u16)a12, 0, (u8)a14, (u8)a15, a16);
        }
        else if ( (v38 & 0xC000) >= 0x4000 )
        {
          if ( (v38 & 0xC000) == 0x8000 )
            started = StartLayer( v38, v37, a3, a4, v30 | v27, v36, v34, a8, (u8)a9, (u8)a10, (u16)a11, (u16)a12, 0, (u8)a14, (u8)a15, a16);
        }
        else if ( (v38 & 0xC000) == 0 )
        {
          started = macStart( v38, (u8)v37, a3, a4, (u8)(v30 | v27), v36, v34, a8, (u8)a9, (u8)a10, (u16)a11, (u16)a12, 0, (u8)a14, (u8)a15, a16);
        }
        if ( started != -1 )
        {
LABEL_34:
          if ( Root == -1 )
          {
            if ( a13 )
              Root = vidMakeRoot(mem<s32>(gc<u8>(0x805AC2D8)) + 1112 * (u8)started);
            else
              Root = started;
          }
          else
          {
            mem<u32>(mem<s32>(gc<u8>(0x805AC2D8)) + 1112 * (u8)i + 236) = P(started);
            mem<u32>(mem<s32>(gc<u8>(0x805AC2D8)) + 1112 * (u8)started + 240) = P(i);
          }
          for ( i = started; ; i = mem<u32>(mem<s32>(gc<u8>(0x805AC2D8)) + v39 + 236) )
          {
            v39 = 1112 * (u8)i;
            v40 = mem<s32>(gc<u8>(0x805AC2D8)) + v39;
            if ( mem<u32>(mem<s32>(gc<u8>(0x805AC2D8)) + v39 + 236) == -1 )
              break;
            mem<u8>(v40 + 284) = 1;
          }
          mem<u8>(v40 + 284) = 1;
        }
      }
LABEL_43:
      Macro += 6;
      --v43;
    }
  }
  return Root;
}

// 8020CB28 StartKeymap
s32 StartKeymap(s32 a1, s16 a2, s32 a3, s32 a4, s32 a5, s32 a6, u8 a7, s32 a8, s32 a9, s32 a10, s32 a11, s32 a12, s32 a13, s32 a14, s32 a15, s32 a16) {
    BeFrame frame_(128);  // original stack layout
    auto v37 = frame_.array<s32>(40);
    char v20 = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    char v25 = 0;
    u16* v26 = nullptr;
    s32 v27 = 0;
    s32 v28 = 0;
    char v29 = 0;
    s32 v30 = 0;
    s32 v31 = 0;
    s16 v32 = 0;
    s32 v33 = 0;
    u8 v34 = 0;
    s32 result = 0;
    s32 v36 = 0;
  v20 = a6;
  v23 = sub_80215CA0(a1);
  if ( !v23 || (v24 = (8 * a5) & 0x3F8, v25 = a5, v26 = (u16*)(v23 + v24), v27 = mem<u16>(v23 + v24), v27 == 0xFFFF) || (v27 & 0xC000) == 0x4000 )
  {
    result = -1;
  }
  else
  {
    if ( (mem<u8>(reinterpret_cast<u8*>(v26) + 3) & 0x80) != 0 )
    {
      v29 = 0x80;
    }
    else
    {
      v28 = mem<u8>(v23 + ((8 * a5) & 0x7F8) + 3) - 64 + a7;
      if ( v28 >= 0 )
      {
        if ( v28 <= 127 )
          v29 = v28;
        else
          v29 = 127;
      }
      else
      {
        v29 = 0;
      }
    }
    v30 = (a5 & 0x7F) + mem<s8>(v23 + v24 + 2);
    if ( v30 <= 127 )
      v31 = v30 & ~(v30 >> 31);
    else
      v31 = set_lobyte(P(v31), 127);
    v32 = a2 + mem<u16>(v23 + v24 + 4);
    if ( v32 <= 255 )
      v33 = v32 & ~(v32 >> 31);
    else
      v33 = set_loword(P(v33), 255);
    v34 = v33;
    if ( (v27 & 0xC000) != 0 )
    {
      result = StartLayer( v27, v33, a3, a4, v31 | v25 & 0x80, v20, v29, a8, (u8)a9, (u8)a10, (u16)a11, (u16)a12, (u8)a13, (u8)a14, (u8)a15, a16);
    }
    else
    {
      if ( (u16)inpGetMidiCtrl(0x41u, a8, a9) <= 0x1F80u )
      {
        result = -1;
        v36 = 1;
      }
      else
      {
        result = do_voice_portamento(v31 & 0x7F, a8, a9, a13, P(v37));
        v36 = v37[0] == 0;
      }
      if ( v36 )
      {
        if ( result == -1 )
          result = macStart( mem<u16>(v26), v34, a3, a4, (u8)(v31 | v25 & 0x80), v20, v29, a8, (u8)a9, (u8)a10, (u16)a11, (u16)a12, (u8)a13, (u8)a14, (u8)a15, a16);
      }
      else
      {
        result = -1;
      }
    }
  }
  return result;
}

// 8020CD84 synthStartSound
s32 synthStartSound(s32 a1, char a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8, s32 a9, s32 a10, s32 a11, s32 a12, s32 a13, s32 a14, s32 a15) {
    BeFrame frame_(168);  // original stack layout
    auto v46 = frame_.ref<s32>(40);
    auto v47 = frame_.array<s32>(44);
    auto a16 = frame_.ref<s32>(164);
    char v19 = 0;
    u8 v20 = 0;
    s32 v22 = 0;
    s32 result = 0;
    s32 v24 = 0;
    s32 v25 = 0;
    s32 v26 = 0;
    char v27 = 0;
    u16* v28 = nullptr;
    s32 v29 = 0;
    s32 v30 = 0;
    char v31 = 0;
    s32 v32 = 0;
    s32 v33 = 0;
    s16 v34 = 0;
    s32 v35 = 0;
    u8 v36 = 0;
    s32 v37 = 0;
    s32 v38 = 0;
    u32 started = 0;
    s32 i = 0;
    s32 v41 = 0;
    u32 v42 = 0;
    s32 v43 = 0;
    s32 j = 0;
    s32 v45 = 0;
  v19 = a6;
  v20 = a7;
  v22 = (u8)(a2 + a14);
  if ( (a1 & 0xC000) == 0x4000 )
  {
    v25 = sub_80215CA0(a1);
    if ( !v25 || (v26 = (8 * a5) & 0x3F8, v27 = a5, v28 = (u16*)(v25 + v26), v29 = mem<u16>(v25 + v26), v29 == 0xFFFF) || (v29 & 0xC000) == 0x4000 )
    {
      started = -1;
    }
    else
    {
      if ( (mem<u8>(reinterpret_cast<u8*>(v28) + 3) & 0x80) != 0 )
      {
        v31 = 0x80;
      }
      else
      {
        v30 = mem<u8>(v25 + ((8 * a5) & 0x7F8) + 3) - 64 + v20;
        if ( v30 >= 0 )
        {
          if ( v30 <= 127 )
            v31 = v30;
          else
            v31 = 127;
        }
        else
        {
          v31 = 0;
        }
      }
      v32 = (a5 & 0x7F) + mem<s8>(v25 + v26 + 2);
      if ( v32 <= 127 )
        v33 = v32 & ~(v32 >> 31);
      else
        v33 = set_lobyte(P(v33), 127);
      v34 = v22 + mem<u16>(v25 + v26 + 4);
      if ( v34 <= 255 )
        v35 = v34 & ~(v34 >> 31);
      else
        v35 = set_loword(P(v35), 255);
      v36 = v35;
      if ( (v29 & 0xC000) != 0 )
      {
        started = StartLayer( v29, v35, a3, a4, v33 | v27 & 0x80, v19, v31, a8, (u8)a9, (u8)a10, (u16)a11, (u16)a12, 1, (u8)a13, (u8)a15, a16);
      }
      else
      {
        if ( (u16)inpGetMidiCtrl(0x41u, a8, a9) <= 0x1F80u )
        {
          v37 = -1;
          v38 = 1;
        }
        else
        {
          v37 = do_voice_portamento(v33 & 0x7F, a8, a9, 1, P((frame_ + 40)));
          v38 = v46 == 0;
        }
        if ( v38 )
        {
          if ( v37 == -1 )
            started = macStart( mem<u16>(v28), v36, a3, a4, (u8)(v33 | v27 & 0x80), v19, v31, a8, (u8)a9, (u8)a10, (u16)a11, (u16)a12, 1, (u8)a13, (u8)a15, a16);
          else
            started = v37;
        }
        else
        {
          started = -1;
        }
      }
    }
    if ( started != -1 )
    {
      for ( i = vidGetInternalId(started); i != -1; i = mem<u32>(mem<s32>(gc<u8>(0x805AC2D8)) + v41 + 236) )
      {
        v41 = 1112 * (u8)i;
        mem<u8>(mem<s32>(gc<u8>(0x805AC2D8)) + v41 + 284) = 0;
      }
    }
    result = started;
  }
  else if ( (a1 & 0xC000u) >= 0x4000 )
  {
    if ( (a1 & 0xC000) != 0x8000 )
      goto LABEL_51;
    v42 = StartLayer( a1, v22, a3, a4, a5, a6, a7, a8, (u8)a9, (u8)a10, (u16)a11, (u16)a12, 1, (u8)a13, (u8)a15, a16);
    v43 = v42;
    if ( v42 != -1 )
    {
      for ( j = vidGetInternalId(v42); j != -1; j = mem<u32>(mem<s32>(gc<u8>(0x805AC2D8)) + v45 + 236) )
      {
        v45 = 1112 * (u8)j;
        mem<u8>(mem<s32>(gc<u8>(0x805AC2D8)) + v45 + 284) = 0;
      }
    }
    result = v43;
  }
  else
  {
    if ( (a1 & 0xC000) != 0 )
    {
LABEL_51:
      result = -1;
      goto LABEL_52;
    }
    if ( (u16)inpGetMidiCtrl(0x41u, a8, a9) <= 0x1F80u )
    {
      result = -1;
      v24 = 1;
    }
    else
    {
      result = do_voice_portamento(a5 & 0x7F, a8, a9, 1, P(v47));
      v24 = v47[0] == 0;
    }
    if ( v24 )
    {
      if ( result == -1 )
        result = macStart( a1, v22, a3, a4, a5, v19, v20, a8, (u8)a9, (u8)a10, (u16)a11, (u16)a12, 1, (u8)a13, (u8)a15, a16);
    }
    else
    {
      result = -1;
    }
  }
LABEL_52:
  return result;
}

// 8020D1E4 LowPrecisionHandler
s32 LowPrecisionHandler(s32 a1) {
    BeFrame frame_(48);  // original stack layout
    auto v38 = frame_.ref<s16>(8);
    auto v39 = frame_.array<u16>(10);
    s32 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    u32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    u32* v10 = nullptr;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    u32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    u16 Modulation = 0;
    s32 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    u16 MidiCtrl = 0;
    s32 v26 = 0;
    s64 v27 = 0;
    s64 v28 = 0;
    u32 v29 = 0;
    u32 v30 = 0;
    u32 v31 = 0;
    s32 Pitch = 0;
    s32 v33 = 0;
    u32 v34 = 0;
    s32 v35 = 0;
    s32 v36 = 0;
    s32 v37 = 0;
  v2 = mem<s32>(gc<u8>(0x805AC2D8)) + 1112 * a1;
  result = hwIsActive(a1);
  if ( !result && !mem<u32>(v2 + 52) )
    goto LABEL_78;
  v4 = v2;
  v5 = 0;
  v6 = mem<u64>(gc<u8>(0x805AC2E8)) - mem<u32>(v2 + 40);
  mem<u64>(v2 + 36) = mem<u64>(gc<u8>(0x805AC2E8));
  do
  {
    if ( mem<u32>(v4 + 452) )
    {
      mem<u32>(v4 + 448) += v6;
      mem<u16>(v4 + 456) = P(sndSin( (u32)(16 * (mem<u32>(v4 + 448) % mem<u32>(v4 + 452))) / (mem<u32>(v4 + 452) >> 8)));
      v7 = mem<s16>(v4 + 456);
      if ( v7 != mem<s16>(v4 + 458) )
      {
        mem<u16>(v4 + 458) = P(v7);
        if ( mem<u8>(v2 + v5 + 472) )
        {
          mem<u8>(v2 + v5 + 472) = 0;
          mem<u32>(v2 + 544) |= 0x7FFFu;
        }
      }
    }
    ++v5;
    v4 += 12;
  }
  while ( v5 < 2 );
  if ( (mem<u32>(v2 + 280) & 0x2000) != 0 )
  {
    mem<u32>(v2 + 332) += v6;
    mem<u32>(v2 + 336) = P((s16)sndSin( (u32)(16 * (mem<u32>(v2 + 332) % mem<u32>(v2 + 328))) / (mem<u32>(v2 + 328) >> 8)));
  }
  if ( mem<u8>(v2 + 444) | mem<u8>(v2 + 445) )
  {
    v8 = (16 * v6) & 0xFFFFFF0;
    v9 = v6 & 0xFFFFFFF;
    if ( mem<u8>(v2 + 444) )
    {
      mem<u32>(v2 + 436) -= v8;
      if ( mem<s32>(v2 + 436) > 0 )
      {
        mem<u32>(v2 + 420) += (mem<s32>(v2 + 428) >> 12) * v9;
      }
      else
      {
        mem<u32>(v2 + 436) = P(mem<u8>(v2 + 444) << 16);
        mem<u32>(v2 + 420) = 0;
      }
    }
    if ( mem<u8>(v2 + 445) )
    {
      mem<u32>(v2 + 440) -= v8;
      if ( mem<s32>(v2 + 440) > 0 )
      {
        mem<u32>(v2 + 424) += (mem<s32>(v2 + 432) >> 12) * v9;
      }
      else
      {
        mem<u32>(v2 + 440) = P(mem<u8>(v2 + 445) << 16);
        mem<u32>(v2 + 424) = 0;
      }
    }
  }
  v10 = P((u32*)v2);
  v11 = 2;
  do
  {
    if ( mem<u32>(v10 + (93)) != mem<u32>(v10 + (97)) )
    {
      mem<u32>(v10 + (99)) -= v6;
      v12 = mem<u32>(v10 + (99));
      if ( v12 > 0 )
      {
        mem<u32>(v10 + (93)) = P(mem<u32>(v10 + (97)) - ((u32)v12 >> 8) * mem<u32>(v10 + (95)));
        v13 = mem<u32>(v10 + (93));
        if ( v13 >= 0 )
        {
          v14 = 8323072;
          if ( (u32)v13 <= 0x7F0000 )
            v14 = mem<u32>(v10 + (93));
        }
        else
        {
          v14 = 0;
        }
        mem<u32>(v10 + (93)) = P(v14);
      }
      else
      {
        mem<u32>(v10 + (93)) = P(mem<u32>(v10 + (97)));
        mem<u32>(v10 + (99)) = 0;
      }
      mem<u32>(v2 + 276) |= 0x2000u;
    }
    ++v10;
    --v11;
  }
  while ( v11 );
  if ( (mem<u32>(v2 + 276) & 0x200) != 0 && adsrHandleLowPrecision(v2 + 488, P(v39), P((frame_ + 8))) )
  {
    v15 = mem<u32>(v2 + 276);
    mem<u32>(v2 + 280) = P(mem<u32>(v2 + 280));
    mem<u32>(v2 + 276) = P(v15 & 0xFFFFFDFF);
  }
  v16 = (mem<u16>(v2 + 302) << 16) + (mem<s8>(v2 + 304) << 16) / 100;
  if ( (mem<u32>(v2 + 280) & 0x10030) == 0 )
  {
    v17 = mem<u16>(v2 + 476);
LABEL_38:
    if ( v17 != 0x2000 )
    {
      v18 = v17 - 0x2000;
      if ( v18 >= 0 )
        v19 = 8 * mem<u8>(v2 + 475) * v18;
      else
        v19 = 8 * mem<u8>(v2 + 474) * v18;
      v16 += v19;
    }
    goto LABEL_43;
  }
  if ( mem<u8>(v2 + 289) != 255 )
  {
    v17 = set_loword(P(v17), inpGetPitchBend(v2));
    mem<u16>(v2 + 476) = P(v17);
    v17 = (u16)v17;
    goto LABEL_38;
  }
LABEL_43:
  if ( (mem<u32>(v2 + 280) & 0x2000) != 0 )
  {
    Modulation = inpGetModulation(v2);
    v21 = mem<s16>(v2 + 340);
    v22 = (mem<u8>(v2 + 324) << 8) + (mem<u8>(v2 + 325) << 8) / 100;
    if ( (u16)v21 )
      v22 += (v21 * ((s32)Modulation >> 7)) >> 7;
    if ( (mem<u32>(v2 + 280) & 0x4000) != 0 )
      v23 = (mem<u32>(v2 + 336) * ((s32)Modulation >> 7)) >> 7;
    else
      v23 = mem<u32>(v2 + 336);
    v16 += (v22 * v23) >> 4;
  }
  v24 = mem<u8>(v2 + 289);
  if ( v24 != 255 )
  {
    MidiCtrl = inpGetMidiCtrl(0x41u, v24, mem<u8>(v2 + 290));
    if ( MidiCtrl != mem<u16>(v2 + 308) || (mem<u32>(v2 + 280) & 0x21000) == 0x20000 )
    {
      if ( MidiCtrl > 0x1F80u )
      {
        v27 = set_hidword(v27, P(mem<u32>(v2 + 280)));
        v28 = v27 & 0x40000000000LL;
        if ( (v27 & 0x40000000000LL) == 0 )
        {
          v28 = set_hidword(v28, P((u32)((u64)(v27) >> 32) & 0x20000));
          if ( !v28 )
          {
            if ( mem<u8>(v2 + 307) == 1 )
            {
              v28 = set_hidword(v28, P(mem<u32>(v2 + 280) & 0x1000));
              if ( v28 )
                mem<u32>(v2 + 320) = P(mem<u32>(v2 + 312));
              else
                mem<u32>(v2 + 320) = 0;
            }
            else
            {
              mem<u32>(v2 + 320) = P(mem<u32>(v2 + 312));
            }
            mem<u32>(v2 + 316) = P(mem<u8>(v2 + 306) << 16);
          }
        }
        mem<u32>(v2 + 280) |= 0x400u;
      }
      else
      {
        v26 = mem<u32>(v2 + 276);
        mem<u32>(v2 + 280) &= ~0x400u;
        mem<u32>(v2 + 276) = P(v26);
      }
      mem<u32>(v2 + 280) |= 0x1000u;
      mem<u16>(v2 + 308) = P(MidiCtrl);
    }
  }
  v29 = v16;
  if ( (mem<u32>(v2 + 280) & 0x400) != 0 )
  {
    v30 = mem<u32>(v2 + 312) - mem<u32>(v2 + 320);
    if ( v30 >> 8 )
    {
      v31 = mem<u32>(v2 + 316);
      mem<u32>(v2 + 316) = P(v31 + v6 * ((s32)(v16 - v31) >> 8) / (s32)(v30 >> 8));
      if ( (v31 >= v16 || mem<u32>(v2 + 316) >= v16) && (v31 <= v16 || mem<u32>(v2 + 316) <= v16) )
      {
        mem<u32>(v2 + 320) = P(mem<u32>(v2 + 312));
      }
      else
      {
        v29 = mem<u32>(v2 + 316);
        mem<u32>(v2 + 320) += v6;
      }
    }
  }
  if ( (mem<u32>(v2 + 276) & 0x200) != 0 )
    v29 += (mem<s16>(v2 + 528) * (mem<s32>(v2 + 496) >> 16)) >> 7;
  Pitch = sndGetPitch(byte1(v29), P(mem<u32>(v2 + 292)));
  v33 = Pitch << 16;
  if ( (u16)v29 )
    v33 += (u16)v29 * ((u16)sndPitchUpOne(Pitch) - (u16)Pitch);
  v34 = mem<u32>(v2 + 420) + mem<u32>(v2 + 424) + v33;
  v35 = (u16)((u32)(hiword(v34) * (u16)inpGetDoppler(v2)) >> 13);
  mem<u16>(v2 + 530) = P(v35);
  hwSetPitch(a1, v35);
  result = (s32)synthAddJob(P((char*)v2), 0, 0xF00u, v37, v36);
LABEL_78:
  if ( mem<u8>(v2 + 168) )
  {
    result = 0;
    mem<u8>(v2 + 168) = 0;
    mem<u32>(v2 + 544) = 0x7FFF;
  }
  return result;
}

// 8020D928 ZeroOffsetHandler
s32 ZeroOffsetHandler(s32 a1) {
    BeFrame frame_(160);  // original stack layout
    auto v51 = frame_.ref<s16>(8);
    auto v52 = frame_.array<s16>(10);
    auto v53 = frame_.ref<s64>(16);
    auto v54 = frame_.ref<s64>(24);
    auto v55 = frame_.ref<s64>(32);
    auto v56 = frame_.ref<s64>(40);
    auto v57 = frame_.ref<s64>(48);
    auto v58 = frame_.ref<s64>(56);
    auto v59 = frame_.ref<s64>(64);
    auto v60 = frame_.ref<s64>(72);
    s32 v6 = 0;
    s32 result = 0;
    u32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    u32 v16 = 0;
    f64 v17 = 0;
    f64 v18 = 0;
    f64 v19 = 0;
    u16 Modulation = 0;
    s16 Tremolo = 0;
    u32 v22 = 0;
    s32 v23 = 0;
    f64 v24 = 0;
    f64 v25 = 0;
    f64 v26 = 0;
    f64 v27 = 0;
    f64 v28 = 0;
    s32 v29 = 0;
    s32 v30 = 0;
    s32 v31 = 0;
    u32 v32 = 0;
    s32 v33 = 0;
    f64 v34 = 0;
    f64 v35 = 0;
    f64 v36 = 0;
    f64 v37 = 0;
    f64 v38 = 0;
    f64 v39 = 0;
    s32 v40 = 0;
    s32 v41 = 0;
    s32 v42 = 0;
    bool v43 = 0;
    u8 TimeOffset = 0;
    s32 v45 = 0;
    s32 v46 = 0;

  v6 = mem<s32>(gc<u8>(0x805AC2D8)) + 1112 * a1;
  result = hwIsActive(a1);
  if ( result || mem<u32>(v6 + 52) )
  {
    v8 = mem<u64>(gc<u8>(0x805AC2E8)) - mem<u32>(v6 + 48);
    mem<u64>(v6 + 44) = mem<u64>(gc<u8>(0x805AC2E8));
    if ( (mem<u32>(v6 + 280) & 0x8000) != 0 )
    {
      mem<u32>(v6 + 416) += mem<u32>(v6 + 408) * (v8 >> 8);
      if ( mem<s32>(v6 + 408) >= 0 )
      {
        v11 = mem<u32>(v6 + 412);
        if ( v11 <= mem<u32>(v6 + 416) )
        {
          mem<u32>(v6 + 416) = P(v11);
          v12 = mem<u32>(v6 + 276);
          mem<u32>(v6 + 280) &= ~0x8000u;
          mem<u32>(v6 + 276) = P(v12);
        }
      }
      else
      {
        v9 = mem<u32>(v6 + 412);
        if ( v9 >= mem<u32>(v6 + 416) )
        {
          mem<u32>(v6 + 416) = P(v9);
          v10 = mem<u32>(v6 + 276);
          mem<u32>(v6 + 280) &= ~0x8000u;
          mem<u32>(v6 + 276) = P(v10);
        }
      }
      v13 = 1;
      mem<u32>(v6 + 344) = P(mem<u32>(v6 + 416));
    }
    else
    {
      v13 = (mem<u32>(v6 + 276) & 0x1000) != 0;
    }
    v14 = mem<u32>(v6 + 276);
    mem<u32>(v6 + 280) = P(mem<u32>(v6 + 280));
    mem<u32>(v6 + 276) = P(v14 & 0xFFFFEFFF);
    v15 = mem<u8>(v6 + 288);
    v16 = 12 * (((-mem<u8>(v6 + 285) | (u32)mem<u8>(v6 + 285)) >> 31) + 21);
    v17 = (f32)((f32)(mem<f32>(gc<u8>(0x80587DFC) + 4 * (12 * mem<u8>(v6 + 286) + 5)) * mem<f32>(gc<u8>(0x80587DFC) + 4 * (12 * mem<u8>(v6 + 286)))) * mem<f32>(gc<u8>(0x80587DFC) + 4 * (v16)));
    if ( v15 == 255 )
    {
      v18 = (f32)((f32)(mem<f32>(gc<u8>(0x80587DFC) + 4 * (12 * mem<u8>(v6 + 286) + 5)) * mem<f32>(gc<u8>(0x80587DFC) + 4 * (12 * mem<u8>(v6 + 286)))) * mem<f32>(gc<u8>(0x80587DFC) + 4 * (v16)));
    }
    else
    {
      v53 = (u8)mem<u8>(gc<u8>(0x805883FC) + 1 * (v15));
      v18 = (f32)(0.007874016f * (f32)((f32)v17 * (f32)((f64)(u32)((u8)mem<u8>(gc<u8>(0x805883FC) + 1 * (v15))))));
    }
    if ( v18 != mem<f32>(v6 + 352) )
    {
      mem<f32>(v6 + 352) = v18;
      v13 = 1;
    }
    v53 = mem<u32>(v6 + 344);
    v19 = (f32)(1.2014794e-07f * (f32)((f64)(u32)(mem<u32>(v6 + 344))));
    if ( mem<u16>(v6 + 368) | mem<u16>(v6 + 370) )
    {
      Modulation = inpGetModulation(v6);
      Tremolo = inpGetTremolo(v6);
      v22 = mem<u16>(v6 + 368);
      v23 = mem<u16>(v6 + 370);
      v55 = Modulation | 0x4330000000000000LL;
      v56 = (4096 - v23) ^ 0x80000000 | 0x4330000000000000LL;
      v54 = v22 | 0x4330000000000000LL;
      v53 = (0x2000 - ((0x2000 - (Tremolo - 0x2000)) >> 1)) ^ 0x80000000;
      v24 = mem<f32>(v6 + 364);
      v25 = (f32)(0.00012207031f * (f32)((f64)(s32)((0x2000 - ((0x2000 - (Tremolo - 0x2000)) >> 1)))));
      v26 = (f32)(0.00024414062f * (f32)((f32)((f64)(u32)(v22)) * (f32)(1.0f - (f32)(1.490207e-08f * (f32)((f32)((f64)(u32)(Modulation)) * (f32)((f64)(s32)((4096 - v23))))))));
      if ( v24 >= v26 )
      {
        if ( v24 > v26 )
        {
          v28 = (f32)(mem<f32>(v6 + 364) - 0.2f);
          mem<f32>(v6 + 364) = mem<f32>(v6 + 364) - 0.2f;
          if ( v28 < v26 )
            mem<f32>(v6 + 364) = v26;
        }
      }
      else
      {
        v27 = (f32)(mem<f32>(v6 + 364) + 0.2f);
        mem<f32>(v6 + 364) = mem<f32>(v6 + 364) + 0.2f;
        if ( v27 > v26 )
          mem<f32>(v6 + 364) = v26;
      }
      v13 = 1;
      v19 = (f32)((f32)v19 * (f32)(1.0f - (f32)((f32)v25 * (f32)(1.0f - mem<f32>(v6 + 364)))));
    }
    if ( (mem<s32>(gc<u8>(0x805AC2D4)) & 1) != 0 )
    {
      mem<u32>(v6 + 356) = 0x400000;
      mem<u32>(v6 + 360) = 0;
      v33 = mem<u32>(v6 + 276);
      mem<u32>(v6 + 280) = P(mem<u32>(v6 + 280));
      mem<u32>(v6 + 276) = P(v33 & 0xFFFFDFFF);
      v13 |= (v33 & 0x2000) != 0;
    }
    else if ( (mem<u32>(v6 + 276) & 0x2000) != 0 || (mem<u32>(v6 + 544) & 6) != 0 )
    {
      v29 = mem<u32>(v6 + 276);
      mem<u32>(v6 + 280) = P(mem<u32>(v6 + 280));
      mem<u32>(v6 + 276) = P(v29 & 0xFFFFDFFF);
      v30 = mem<u32>(v6 + 372) + (((u16)inpGetPanning(v6) - 0x2000) << 9);
      if ( v30 >= 0 )
      {
        v31 = 8323072;
        if ( v30 <= 8323072 )
          v31 = v30;
      }
      else
      {
        v31 = 0;
      }
      mem<u32>(v6 + 356) = P(v31);
      if ( (mem<s32>(gc<u8>(0x805AC2D4)) & 2) != 0 )
      {
        v32 = mem<u32>(v6 + 376) + ((inpGetSurPanning(v6) << 9) & 0x1FFFE00);
        mem<u32>(v6 + 360) = P(v32);
        if ( v32 > 0x7F0000 )
          mem<u32>(v6 + 360) = 8323072;
      }
      else
      {
        mem<u32>(v6 + 360) = 0;
      }
      v13 = 1;
    }
    else if ( (mem<s32>(gc<u8>(0x805AC2D4)) & 2) == 0 )
    {
      mem<u32>(v6 + 360) = 0;
    }
    if ( v13 || (mem<u32>(v6 + 544) & 0xF01) != 0 )
    {
      v56 = (u16)inpGetVolume(v6) | 0x4330000000000000LL;
      v34 = (f32)(6.103888e-05f * (f32)((f32)((f32)v19 * (f32)v18) * (f32)((f64)(u32)((u16)inpGetVolume(v6)))));
      v55 = (u16)inpGetReverb(v6) | 0x4330000000000000LL;
      v54 = mem<u8>(v6 + 404) | 0x4330000000000000LL;
      v35 = (f32)(0.007874016f * (f32)((f32)((f64)(u32)(mem<u8>(v6 + 404))) * (f32)(6.103888e-05f * (f32)((f32)v34 * (f32)((f64)(u32)((u16)inpGetReverb(v6)))))));
      v53 = (u16)inpGetPreAuxA(v6) | 0x4330000000000000LL;
      v57 = mem<u8>(v6 + 405) | 0x4330000000000000LL;
      v36 = (f32)((f32)(0.007874016f * (f32)((f64)(u32)(mem<u8>(v6 + 405)))) + (f32)((f32)(6.103888e-05f * (f32)((f32)v19 * (f32)((f64)(u32)((u16)inpGetPreAuxA(v6))))) + (f32)v35));
      v58 = (u16)inpGetPostAuxB(v6) | 0x4330000000000000LL;
      v37 = (f32)(6.103888e-05f * (f32)((f32)v34 * (f32)((f64)(u32)((u16)inpGetPostAuxB(v6)))));
      v59 = (u16)inpGetPreAuxB(v6) | 0x4330000000000000LL;
      v38 = 6.103888e-05f;
      v60 = (s32)(f32)(32767.0f * (f32)v34);
      v39 = (f32)((f32)v19 * (f32)((f64)(u32)((u16)inpGetPreAuxB(v6))));
      mem<u16>(v6 + 1108) = P(v60);
      hwSetVolume( a1, mem<u8>(v6 + 406), P(mem<u32>(v6 + 356)), P(mem<u32>(v6 + 360)), v34, v36, (f32)((f32)((f32)v38 * (f32)v39) + (f32)v37));
    }
    if ( (mem<u32>(v6 + 544) & 0x6000) != 0 )
    {
      if ( (u16)inpGetFilterSwitch(v6) <= 0x1FFFu )
      {
        hwSetFilter(a1, 0, 0, 0);
      }
      else
      {
        v60 = (u16)inpGetFilterParameter(v6) | 0x4330000000000000LL;
        v40 = mem<u32>(v6 + 480);
        v59 = mem<u32>(v6 + 484) - v40;
        v41 = (u32)((f32)((f32)(1.0f - (f32)(6.103888e-05f * (f32)((f64)(u32)((u16)inpGetFilterParameter(v6))))) * (f32)((f64)(u32)(mem<u32>(v6 + 484) - v40))));
        hwLowPassFrqToCoef(v40 + v41, P(v52), P((frame_ + 8)));
        hwSetFilter(a1, 1, v52[0], v51);
      }
    }
    v42 = mem<u32>(v6 + 272);
    if ( v42 )
    {
      v43 = (s32)(v42 - mem<u16>(v6 + 270) * v8) < 0;
      mem<u32>(v6 + 272) = P(v42 - mem<u16>(v6 + 270) * v8);
      if ( v43 )
        mem<u32>(v6 + 272) = 0;
      hwSetPriority(a1, (mem<u8>(v6 + 268) << 24) | (mem<u32>(v6 + 272) >> 15) & 0xFFFFFF);
    }
    TimeOffset = hwGetTimeOffset();
    result = (s32)synthAddJob(P((char*)v6), 1, (5 - TimeOffset) << 8, v46, v45);
  }
  if ( mem<u8>(v6 + 168) )
  {
    result = 0;
    mem<u8>(v6 + 168) = 0;
    mem<u32>(v6 + 544) = 0x7FFF;
  }
  return result;
}

// 8020E0D8 synthAddJob
char* synthAddJob(char* a1, s32 a2, u32 a3, s32 a4, s32 a5) {
    s32 v5 = 0;
    s32 v6 = 0;
    u32* v7 = nullptr;
    s32 v8 = 0;
    bool v9 = 0;

  v5 = (byte2(a3) + mem<u8>(gc<u8>(0x805AC2A9))) & 0x1F;
  if ( a2 == 1 )
  {
    a2 = (s32)(a1 + 12);
    v8 = (u8)a1[21];
    if ( v8 != 255 )
    {
      if ( v8 == v5 )
        return a1;
      if ( mem<u32>(a2) )
        mem<u32>(mem<u32>(a1 + 12) + 4) = P(mem<u32>(a1 + 16));
      a1 = P(mem<u32>(a1 + 16));
      if ( a1 )
      {
        mem<u32>(a1) = mem<u32>(a2);
      }
      else
      {
        a1 = P((char*)(gc<u8>(0x8058843C) + 4 * (3 * mem<u8>(a2 + 9))));
        mem<u32>(a1 + 8) = P(mem<u32>(a2));
      }
    }
    a5 = (s32)(gc<u8>(0x8058843C) + 4 * (3 * v5 + 2));
  }
  else if ( a2 >= 1 )
  {
    if ( a2 < 3 )
    {
      a2 = (s32)(a1 + 24);
      if ( (u8)a1[33] != 255 )
        return a1;
      a5 = (s32)(gc<u8>(0x8058843C) + 4 * (3 * v5 + 1));
    }
  }
  else if ( a2 >= 0 )
  {
    v6 = (u8)a1[9];
    a2 = (s32)a1;
    if ( v6 != 255 )
    {
      if ( v6 == v5 )
        return a1;
      if ( mem<u32>(a1) )
        mem<u32>(mem<u32>(a1) + 4) = P(mem<u32>(a1 + 4));
      v7 = P(mem<u32>(a1 + 4));
      if ( v7 )
      {
        mem<u32>(v7) = P(mem<u32>(a1));
      }
      else
      {
        mem<s32>(gc<u8>(0x8058843C) + 4 * (3 * (u8)a1[9])) = P(mem<u32>(a1));
        a1 = P((char*)(gc<u8>(0x8058843C)));
      }
    }
    a5 = (s32)(gc<u8>(0x8058843C) + 4 * (3 * v5));
  }
  mem<u8>(a2 + 9) = P(v5);
  v9 = mem<u32>(a5) == 0;
  mem<u32>(a2) = mem<u32>(a5);
  if ( !v9 )
  {
    a1 = P(mem<u32>(a5));
    mem<u32>(mem<u32>(a5) + 4) = P(a2);
  }
  mem<u32>(a2 + 4) = 0;
  mem<u32>(a5) = a2;
  return a1;
}

// 8020E228 synthStartSynthJobHandling
char* synthStartSynthJobHandling(s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;

  v6 = hidword(mem<u64>(gc<u8>(0x805AC2E8)));
  mem<u32>(a1 + 40) = P(mem<u64>(gc<u8>(0x805AC2E8)));
  mem<u32>(a1 + 36) = P(v6);
  v7 = hidword(mem<u64>(gc<u8>(0x805AC2E8)));
  v8 = mem<u64>(gc<u8>(0x805AC2E8));
  mem<u32>(a1 + 48) = P(mem<u64>(gc<u8>(0x805AC2E8)));
  mem<u32>(a1 + 44) = P(v7);
  synthAddJob(P((char*)a1), 0, 0, v8, a5);
  return synthAddJob(P((char*)a1), 1, 0, v10, v9);
}

// 8020E28C synthForceLowPrecisionUpdate
char* synthForceLowPrecisionUpdate(const char* a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    s32 v6 = 0;
    s32 v7 = 0;

  synthAddJob(P(a1), 0, 0, a4, a5);
  return synthAddJob(P(a1), 1, 0, v7, v6);
}

// 8020E2D0 synthKeyStateUpdate
s32 synthKeyStateUpdate(s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) {
  return P(synthAddJob(P((char*)a1), 2, 0, a4, a5));
}

// 8020E2F8 synthHandle
u32 synthHandle(u32 a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    BeFrame frame_(80);  // original stack layout
    auto v50 = frame_.array<u8>(8);
    auto v51 = frame_.array<u8>(20);
    u32 v5 = 0;
    u32* v6 = nullptr;
    s32* i = nullptr;
    s32* v8 = nullptr;
    s32 v9 = 0;
    s32* j = nullptr;
    s32* v11 = nullptr;
    s32 v12 = 0;
    s32 v13 = 0;
    u16 Pedal = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;
    s32* k = nullptr;
    s32* v23 = nullptr;
    s32 v24 = 0;
    char v25 = 0;
    f32* v26 = nullptr;
    u32 v27 = 0;
    s32 v28 = 0;
    f64 v29 = 0;
    f64 v30 = 0;
    s32 v31 = 0;
    f64 v32 = 0;
    f64 v33 = 0;
    s32* v34 = nullptr;
    s32* v35 = nullptr;
    s32* v36 = nullptr;
    s32* v37 = nullptr;
    u32 v38 = 0;
    char* v39 = nullptr;
    char* v40 = nullptr;
    char* v41 = nullptr;
    char* v42 = nullptr;
    u32 v43 = 0;
    u16* v44 = nullptr;
    s16 AuxA = 0;
    u32 v46 = 0;
    u16* v47 = nullptr;
    s16 AuxB = 0;
    s64 v49 = 0;
  v5 = a1;
  if ( mem<s32>(gc<u8>(0x80587BEC)) )
  {
    macHandle(a1, (s32)(gc<u8>(0x80587BE8)), a3, a4, a5);
    v6 = P((int **)(gc<u8>(0x8058843C) + 4 * (3 * (u8)mem<u8>(gc<u8>(0x805AC2A9)))));
    for ( i = mem<u32>(v6); i; i = v8 )
    {
      v8 = P((s32*)mem<s32>(i));
      mem<u8>(reinterpret_cast<u8*>(i) + 9) = -1;
      v9 = mem<u8>(reinterpret_cast<u8*>(i) + 8);
      if ( !mem<u8>(mem<s32>(gc<u8>(0x805AC2D8)) + 1112 * v9 + 284) )
        LowPrecisionHandler(v9);
    }
    mem<u32>(v6) = nullptr;
    for ( j = mem<u32>(v6 + (1)); j; j = v11 )
    {
      v11 = P((s32*)mem<s32>(j));
      mem<u8>(reinterpret_cast<u8*>(j) + 9) = -1;
      v12 = mem<u8>(reinterpret_cast<u8*>(j) + 8);
      if ( !mem<u8>(mem<s32>(gc<u8>(0x805AC2D8)) + 1112 * v12 + 284) )
      {
        v13 = mem<s32>(gc<u8>(0x805AC2D8)) + 1112 * v12;
        if ( hwIsActive(mem<u8>(reinterpret_cast<u8*>(j) + 8)) || mem<u32>(v13 + 52) )
        {
          Pedal = inpGetPedal(v13);
          macSetPedalState(v13, (8064 - (u32)Pedal) >> 31, v17, v16, v15);
          v18 = mem<u32>(v13 + 276);
          v19 = mem<u32>(v13 + 280);
          if ( (v19 & 0x20) != 0 )
          {
            mem<u32>(v13 + 280) = P(v19 & 0xFFFFFFDF);
            mem<u32>(v13 + 276) = P(v18);
            mem<u32>(v13 + 280) |= 0x10u;
            hwStart(v12, mem<u8>(v13 + 287));
          }
          v20 = mem<u32>(v13 + 276);
          if ( !((u64)(mem<u32>(v13 + 280) & 0x90 ^ 0x90u) << 32 | (u32)(v20 & 0x100)) )
          {
            mem<u32>(v13 + 280) &= 0xFFFFFF6F;
            mem<u32>(v13 + 276) = P(v20);
            hwKeyOff(v12);
            if ( (mem<u32>(v13 + 276) & 0x200) != 0 )
            {
              if ( adsrRelease(P((u8*)(v13 + 488))) )
              {
                v21 = mem<u32>(v13 + 276);
                mem<u32>(v13 + 280) = P(mem<u32>(v13 + 280));
                mem<u32>(v13 + 276) = P(v21 & 0xFFFFFDFF);
              }
            }
          }
        }
        if ( mem<u8>(v13 + 168) )
        {
          mem<u8>(v13 + 168) = 0;
          mem<u32>(v13 + 544) = 0x7FFF;
        }
      }
    }
    mem<u32>(v6 + (1)) = nullptr;
    for ( k = mem<u32>(v6 + (2)); k; k = v23 )
    {
      v23 = P((s32*)mem<s32>(k));
      mem<u8>(reinterpret_cast<u8*>(k) + 9) = -1;
      v24 = mem<u8>(reinterpret_cast<u8*>(k) + 8);
      if ( !mem<u8>(mem<s32>(gc<u8>(0x805AC2D8)) + 1112 * v24 + 284) )
        ZeroOffsetHandler(v24);
    }
    v25 = mem<u8>(gc<u8>(0x805AC2A9));
    mem<u32>(v6 + (2)) = nullptr;
    mem<u8>(gc<u8>(0x805AC2A9)) = P((v25 + 1) & 0x1F);
    if ( !(u8)hwGetTimeOffset() )
    {
      if ( mem<u64>(gc<u8>(0x805AC2CC)) )
      {
        v26 = P(P(gc<u8>(0x80587DFC)));
        v27 = 0;
        v28 = 1;
        do
        {
          if ( ((u32)mem<u64>(gc<u8>(0x805AC2CC)) & v28) != 0 )
          {
            v29 = 0.0f;
            mem<f32>(v26) = mem<f32>(v26 + (1)) - (f32)(mem<f32>(v26 + (3)) * (f32)(mem<f32>(v26 + (1)) - mem<f32>(v26 + (2))));
            v30 = (f32)(mem<f32>(v26 + (3)) - mem<f32>(v26 + (4)));
            mem<f32>(v26 + (3)) = mem<f32>(v26 + (3)) - mem<f32>(v26 + (4));
            if ( v30 <= v29 )
            {
              mem<f32>(v26) = mem<f32>(v26 + (1));
              if ( mem<u8>(reinterpret_cast<u8*>(v26) + 44) == 2 )
              {
                seqPause(P(mem<u32>(reinterpret_cast<u8*>(v26) + 40)));
              }
              else if ( mem<u8>(reinterpret_cast<u8*>(v26) + 44) >= 2u )
              {
                if ( mem<u8>(reinterpret_cast<u8*>(v26) + 44) < 4u )
                  seqMute(P(mem<u32>(reinterpret_cast<u8*>(v26) + 40)), 0, 0);
              }
              else if ( mem<u8>(reinterpret_cast<u8*>(v26) + 44) )
              {
                seqStop(P(mem<u32>(reinterpret_cast<u8*>(v26) + 40)));
              }
              mem<u64>(gc<u8>(0x805AC2CC)) = set_lodword(mem<u64>(gc<u8>(0x805AC2CC)), mem<u64>(gc<u8>(0x805AC2CC)) & ~v28);
              if ( !mem<u64>(gc<u8>(0x805AC2CC)) )
                break;
            }
          }
          v31 = hidword(mem<u64>(gc<u8>(0x805AC2CC)));
          if ( (hidword(mem<u64>(gc<u8>(0x805AC2CC))) & v28) != 0 )
          {
            v32 = 0.0f;
            mem<f32>(v26 + (5)) = mem<f32>(v26 + (6)) - (f32)(mem<f32>(v26 + (8)) * (f32)(mem<f32>(v26 + (6)) - mem<f32>(v26 + (7))));
            v33 = (f32)(mem<f32>(v26 + (8)) - mem<f32>(v26 + (9)));
            mem<f32>(v26 + (8)) = mem<f32>(v26 + (8)) - mem<f32>(v26 + (9));
            if ( v33 <= v32 )
            {
              mem<f32>(v26 + (5)) = mem<f32>(v26 + (6));
              mem<u64>(gc<u8>(0x805AC2CC)) = set_hidword(mem<u64>(gc<u8>(0x805AC2CC)), v31 & ~v28);
              if ( !((u64)(v31 & (u32)~v28) << 32 | (u32)(mem<u64>(gc<u8>(0x805AC2CC)))) )
                break;
            }
          }
          ++v27;
          v28 *= 2;
          v26 += 12;
        }
        while ( v27 < 0x20 );
      }
      v34 = P(P(gc<u8>(0x805885BC)));
      v35 = P(P(gc<u8>(0x805885DC)));
      v36 = P(P(gc<u8>(0x805885FC)));
      v37 = P(P(gc<u8>(0x8058861C)));
      v38 = 0;
      v39 = P(P(gc<u8>(0x805AC2C4)));
      v40 = P(P(gc<u8>(0x805AC2BC)));
      v41 = P(P(gc<u8>(0x805AC2B4)));
      v42 = P(P(gc<u8>(0x805AC2AC)));
      do
      {
        if ( (u8)*v39 != 255 )
        {
          v43 = 0;
          v44 = P(v51);
          do
          {
            AuxA = inpGetAuxA(v38, (u8)v43++, (u8)*v39, (u8)*v40);
            mem<u16>(v44++) = P(AuxA);
          }
          while ( v43 < 4 );
          call_fn<void>(mem<s32>(v35), 1, v51, mem<s32>(v34));
        }
        if ( (u8)*v41 != 255 )
        {
          v46 = 0;
          v47 = P(v50);
          do
          {
            AuxB = inpGetAuxB(v38, (u8)v46++, (u8)*v41, (u8)*v42);
            mem<u16>(v47++) = P(AuxB);
          }
          while ( v46 < 4 );
          call_fn<void>(mem<s32>(v37), 1, v50, mem<s32>(v36));
        }
        ++v38;
        ++v40;
        ++v34;
        ++v35;
        ++v41;
        ++v42;
        ++v36;
        ++v37;
        ++v39;
      }
      while ( v38 < 8 );
    }
    hwFrameDone();
    v49 = mem<u64>(gc<u8>(0x805AC2E8)) + v5;
    a1 = v49;
    mem<u64>(gc<u8>(0x805AC2E8)) = v49;
  }
  return a1;
}

// 8020E808 synthFXStart
s32 synthFXStart(u16 a1, u8 a2, s32 a3, s32 a4, u8 a5, s32 a6) {
    s32 a15 = 0;
    s32 started = 0;
    s32 FX = 0;
  a15 = a5;
  started = -1;
  FX = dataGetFX(a1);
  if ( FX )
  {
    if ( a2 == 255 )
      a2 = mem<u8>(FX + 8);
    if ( (u8)a3 == 255 )
      a3 = mem<u8>(FX + 6);
    if ( (u8)a4 == 255 )
      a4 = mem<u8>(FX + 7);
    started = synthStartSound( mem<u16>(FX + 2), mem<u8>(FX + 5), mem<u8>(FX + 4), a1 | 0x80000000, a2 | 0x80, a3, a4, 255, 255, 0, 0, 255, mem<u8>(FX + 9), 0, a15);
  }
  return started;
}

// 8020E8EC synthCheckFXRealloc
bool synthCheckFXRealloc(u16 a1) {
    BeFrame frame_(32);  // original stack layout
    auto v5 = frame_.array<u32>(8);
    s32 FX = 0;
    u32 v4 = 0;

  FX = dataGetFX(a1);
  if ( !FX )
    return 0;
  v4 = a1 | 0x80000000;
  return voiceAllocatePeek(mem<u8>(FX + 5), mem<u8>(FX + 4), v4, 1, P(v5)) && v5[0] == v4;
}

// 8020E968 synthFXSetCtrl
s32 synthFXSetCtrl(s32 a1, s32 a2, s32 a3) {
    s32 v5 = 0;
    s32 i = 0;
    s32 v7 = 0;
    s32 v8 = 0;

  v5 = 0;
  for ( i = vidGetInternalId(a1); i != -1; i = mem<u32>(mem<s32>(gc<u8>(0x805AC2D8)) + v7 + 236) )
  {
    v7 = 1112 * (u8)i;
    v8 = mem<s32>(gc<u8>(0x805AC2D8)) + v7;
    if ( i != mem<u32>(mem<s32>(gc<u8>(0x805AC2D8)) + v7 + 244) )
      return v5;
    if ( (mem<u32>(v8 + 280) & 2) != 0 )
      inpSetMidiCtrl(a2, i, mem<u8>(v8 + 535), a3);
    else
      inpSetMidiCtrl(a2, i, mem<u8>(v8 + 290), a3);
    v5 = 1;
  }
  return v5;
}

// 8020EA4C synthFXSetCtrl14
s32 synthFXSetCtrl14(s32 a1, s32 a2, s32 a3) {
    s32 v5 = 0;
    s32 i = 0;
    s32 v7 = 0;
    s32 v8 = 0;

  v5 = 0;
  for ( i = vidGetInternalId(a1); i != -1; i = mem<u32>(mem<s32>(gc<u8>(0x805AC2D8)) + v7 + 236) )
  {
    v7 = 1112 * (u8)i;
    v8 = mem<s32>(gc<u8>(0x805AC2D8)) + v7;
    if ( i != mem<u32>(mem<s32>(gc<u8>(0x805AC2D8)) + v7 + 244) )
      return v5;
    if ( (mem<u32>(v8 + 280) & 2) != 0 )
      inpSetMidiCtrl14(a2, i, mem<u8>(v8 + 535), a3);
    else
      inpSetMidiCtrl14(a2, i, mem<u8>(v8 + 290), a3);
    v5 = 1;
  }
  return v5;
}

// 8020EB30 synthFXCloneMidiSetup
s32 synthFXCloneMidiSetup(s32 a1, s32 a2) {
  inpFXCopyCtrl(7u, a1, a2);
  inpFXCopyCtrl(0xAu, a1, a2);
  inpFXCopyCtrl(0x5Bu, a1, a2);
  inpFXCopyCtrl(0x80u, a1, a2);
  return P(inpFXCopyCtrl(0x84u, a1, a2));
}

// 8020EBB4 synthSendKeyOff
s32 synthSendKeyOff(s32 a1) {
    s32 v1 = 0;
    s32 i = 0;
    s32 v3 = 0;

  v1 = 0;
  if ( mem<u8>(gc<u8>(0x805AC2A8)) )
  {
    for ( i = vidGetInternalId(a1); i != -1; i = mem<u32>(mem<s32>(gc<u8>(0x805AC2D8)) + v3 + 236) )
    {
      v3 = 1112 * (u8)i;
      if ( i == mem<u32>(mem<s32>(gc<u8>(0x805AC2D8)) + v3 + 244) )
      {
        macSetExternalKeyoff(mem<s32>(gc<u8>(0x805AC2D8)) + v3);
        v1 = 1;
      }
    }
  }
  return v1;
}

// 8020EC3C synthVolume
f32* synthVolume(u8 a1, u16 a2, u8 a3, char a4, s32 a5) {
    BeFrame frame_(80);  // original stack layout
    auto v59 = frame_.ref<u32>(8);
    auto v60 = frame_.ref<s64>(16);
    auto v61 = frame_.ref<s64>(24);
    f32* result = nullptr;
    f32* v11 = nullptr;
    u32 v12 = 0;
    f64 v13 = 0;
    u32 v14 = 0;
    f64 v15 = 0;
    f64 v17 = 0;
    f64 v18 = 0;
    f64 v19 = 0;
    u32 v20 = 0;
    f32* v21 = nullptr;
    u32 v22 = 0;
    f64 v23 = 0;
    s32 v24 = 0;
    u32 v25 = 0;
    f64 v26 = 0;
    f64 v28 = 0;
    f64 v29 = 0;
    f64 v30 = 0;
    u32 v31 = 0;
    u8 v32 = 0;
    f32* v33 = nullptr;
    s32 v34 = 0;
    u32 v35 = 0;
    f64 v36 = 0;
    u32 v37 = 0;
    f64 v38 = 0;
    f64 v40 = 0;
    f64 v41 = 0;
    f64 v42 = 0;
    u32 v43 = 0;
    s32 v44 = 0;
    u32 v45 = 0;
    bool v46 = 0;
    f32* v47 = nullptr;
    u32* v48 = nullptr;
    f32* v49 = nullptr;
    f32* v50 = nullptr;
    f64 v51 = 0;
    f64 v53 = 0;
    f64 v54 = 0;
    f64 v55 = 0;
    f64 v56 = 0;
    u32 v57 = 0;
  v59 = a2;
  if ( a2 )
    sndConvertMs(P((frame_ + 8)));
  if ( a3 == 253 )
  {
    v32 = 0;
    goto LABEL_48;
  }
  if ( a3 >= 0xFDu )
  {
    if ( a3 == 255 )
    {
      v60 = a1;
      result = P(P(gc<u8>(0x80587DFC)));
      v11 = P(P(gc<u8>(0x80587DFC)));
      v12 = 0;
      v13 = (f32)(0.007874016f * (f32)((f64)(u32)(a1)));
      do
      {
        if ( !mem<u8>(reinterpret_cast<u8*>(v11) + 45) || mem<u8>(reinterpret_cast<u8*>(v11) + 45) == 1 )
        {
          v14 = v59;
          mem<u8>(reinterpret_cast<u8*>(v11) + 44) = P(a4);
          mem<f32>(v11 + (10)) = NAN;
          if ( v14 )
          {
            v15 = mem<f32>(v11);
            v60 = v14 | 0x4330000000000000LL;
            v17 = 1280.0f;
            mem<f32>(v11 + (2)) = v15;
            v18 = (f32)((f64)(u32)(v14));
            v19 = 1.0f;
            mem<f32>(v11 + (1)) = v13;
            mem<f32>(v11 + (3)) = v19;
            mem<f32>(v11 + (4)) = (f32)v17 / (f32)v18;
          }
          else
          {
            mem<f32>(v11 + (1)) = v13;
            mem<f32>(v11) = v13;
            v20 = mem<u32>(reinterpret_cast<u8*>(v11) + 40);
            if ( v20 != -1 )
            {
              if ( mem<u8>(reinterpret_cast<u8*>(v11) + 44) == 2 )
              {
                seqPause(v20);
              }
              else if ( mem<u8>(reinterpret_cast<u8*>(v11) + 44) >= 2u )
              {
                if ( mem<u8>(reinterpret_cast<u8*>(v11) + 44) < 4u )
                  seqMute(v20, 0, 0);
              }
              else if ( mem<u8>(reinterpret_cast<u8*>(v11) + 44) )
              {
                seqStop(v20);
              }
            }
          }
          result = P((f32*)mem<u64>(gc<u8>(0x805AC2CC)));
          mem<u64>(gc<u8>(0x805AC2CC)) = set_lodword(mem<u64>(gc<u8>(0x805AC2CC)), mem<u64>(gc<u8>(0x805AC2CC)) | (1 << v12));
        }
        ++v12;
        v11 += 12;
      }
      while ( v12 < 0x20 );
      goto LABEL_76;
    }
    v32 = 1;
LABEL_48:
    v60 = a1;
    result = P((f32*)(gc<u8>(0x80580000)));
    v33 = P(P(gc<u8>(0x80587DFC)));
    v34 = v32;
    v35 = 0;
    v36 = (f32)(0.007874016f * (f32)((f64)(u32)(a1)));
    do
    {
      if ( mem<u8>(reinterpret_cast<u8*>(v33) + 45) == v34 )
      {
        v37 = v59;
        mem<u8>(reinterpret_cast<u8*>(v33) + 44) = P(a4);
        mem<f32>(v33 + (10)) = NAN;
        if ( v37 )
        {
          v38 = mem<f32>(v33);
          v60 = v37 | 0x4330000000000000LL;
          v40 = 1280.0f;
          mem<f32>(v33 + (2)) = v38;
          v41 = (f32)((f64)(u32)(v37));
          v42 = 1.0f;
          mem<f32>(v33 + (1)) = v36;
          mem<f32>(v33 + (3)) = v42;
          mem<f32>(v33 + (4)) = (f32)v40 / (f32)v41;
        }
        else
        {
          mem<f32>(v33 + (1)) = v36;
          mem<f32>(v33) = v36;
          v43 = mem<u32>(reinterpret_cast<u8*>(v33) + 40);
          if ( v43 != -1 )
          {
            if ( mem<u8>(reinterpret_cast<u8*>(v33) + 44) == 2 )
            {
              seqPause(v43);
            }
            else if ( mem<u8>(reinterpret_cast<u8*>(v33) + 44) >= 2u )
            {
              if ( mem<u8>(reinterpret_cast<u8*>(v33) + 44) < 4u )
                seqMute(v43, 0, 0);
            }
            else if ( mem<u8>(reinterpret_cast<u8*>(v33) + 44) )
            {
              seqStop(v43);
            }
          }
        }
        result = P((f32*)mem<u64>(gc<u8>(0x805AC2CC)));
        mem<u64>(gc<u8>(0x805AC2CC)) = set_lodword(mem<u64>(gc<u8>(0x805AC2CC)), mem<u64>(gc<u8>(0x805AC2CC)) | (1 << v35));
      }
      ++v35;
      v33 += 12;
    }
    while ( v35 < 0x20 );
    goto LABEL_76;
  }
  if ( a3 == 251 )
  {
    v32 = 3;
    goto LABEL_48;
  }
  if ( a3 < 0xFBu )
  {
    if ( a3 < 0xFAu )
    {
      v44 = 12 * a3;
      v45 = v59;
      v46 = v59 == 0;
      v47 = P(P(gc<u8>(0x80587DFC) + 4 * (v44)));
      mem<u8>(reinterpret_cast<u8*>(v47) + 44) = P(a4);
      v48 = P((u32*)(gc<u8>(0x80587DFC) + 4 * (v44 + 10)));
      mem<u32>(reinterpret_cast<u8*>(v47) + 40) = P(a5);
      v49 = P(P(gc<u8>(0x80587DFC) + 4 * (v44 + 11)));
      if ( v46 )
      {
        v61 = a1;
        v56 = (f32)(0.007874016f * (f32)((f64)(u32)(a1)));
        mem<f32>(gc<u8>(0x80587DFC) + 4 * (v44 + 1)) = 0.007874016f * (f32)((f64)(u32)(a1));
        mem<f32>(gc<u8>(0x80587DFC) + 4 * (v44)) = v56;
        v57 = mem<u32>(v48);
        if ( mem<u32>(v48) != -1 )
        {
          if ( mem<u8>(v49) == 2 )
          {
            seqPause(v57);
          }
          else if ( mem<u8>(v49) >= 2u )
          {
            if ( mem<u8>(v49) < 4u )
              seqMute(v57, 0, 0);
          }
          else if ( mem<u8>(v49) )
          {
            seqStop(v57);
          }
        }
      }
      else
      {
        v61 = v45 | 0x4330000000000000LL;
        v50 = P(P(gc<u8>(0x80587DFC) + 4 * (v44)));
        v51 = mem<f32>(gc<u8>(0x80587DFC) + 4 * (v44));
        v60 = a1 | 0x4330000000000000LL;
        v53 = 0.007874016f;
        v54 = (f32)(1280.0f / (f32)((f64)(u32)(v45)));
        v55 = 1.0f;
        mem<f32>(v50 + (2)) = v51;
        mem<f32>(v50 + (1)) = (f32)v53 * (f32)((f64)(u32)(a1));
        mem<f32>(v50 + (3)) = v55;
        mem<f32>(v50 + (4)) = v54;
      }
      result = P((f32*)mem<u64>(gc<u8>(0x805AC2CC)));
      mem<u64>(gc<u8>(0x805AC2CC)) = set_lodword(mem<u64>(gc<u8>(0x805AC2CC)), mem<u64>(gc<u8>(0x805AC2CC)) | (1 << a3));
      goto LABEL_76;
    }
    v32 = 2;
    goto LABEL_48;
  }
  v60 = a1;
  result = P((f32*)(gc<u8>(0x80580000)));
  v21 = P(P(gc<u8>(0x80587DFC)));
  v22 = 0;
  v23 = (f32)(0.007874016f * (f32)((f64)(u32)(a1)));
  do
  {
    v24 = mem<u8>(reinterpret_cast<u8*>(v21) + 45);
    if ( v24 == 2 || v24 == 3 )
    {
      v25 = v59;
      mem<u8>(reinterpret_cast<u8*>(v21) + 44) = P(a4);
      mem<f32>(v21 + (10)) = NAN;
      if ( v25 )
      {
        v26 = mem<f32>(v21);
        v60 = v25 | 0x4330000000000000LL;
        v28 = 1280.0f;
        mem<f32>(v21 + (2)) = v26;
        v29 = (f32)((f64)(u32)(v25));
        v30 = 1.0f;
        mem<f32>(v21 + (1)) = v23;
        mem<f32>(v21 + (3)) = v30;
        mem<f32>(v21 + (4)) = (f32)v28 / (f32)v29;
      }
      else
      {
        mem<f32>(v21 + (1)) = v23;
        mem<f32>(v21) = v23;
        v31 = mem<u32>(reinterpret_cast<u8*>(v21) + 40);
        if ( v31 != -1 )
        {
          if ( mem<u8>(reinterpret_cast<u8*>(v21) + 44) == 2 )
          {
            seqPause(v31);
          }
          else if ( mem<u8>(reinterpret_cast<u8*>(v21) + 44) >= 2u )
          {
            if ( mem<u8>(reinterpret_cast<u8*>(v21) + 44) < 4u )
              seqMute(v31, 0, 0);
          }
          else if ( mem<u8>(reinterpret_cast<u8*>(v21) + 44) )
          {
            seqStop(v31);
          }
        }
      }
      result = P((f32*)mem<u64>(gc<u8>(0x805AC2CC)));
      mem<u64>(gc<u8>(0x805AC2CC)) = set_lodword(mem<u64>(gc<u8>(0x805AC2CC)), mem<u64>(gc<u8>(0x805AC2CC)) | (1 << v22));
    }
    ++v22;
    v21 += 12;
  }
  while ( v22 < 0x20 );
LABEL_76:
  return result;
}

// 8020F16C synthIsFadeOutActive
bool synthIsFadeOutActive(u8 a1) {
    f32* v1 = nullptr;

  v1 = P(P(gc<u8>(0x80587DFC) + 4 * (12 * a1)));
  return mem<u8>(reinterpret_cast<u8*>(v1) + 45) != 4 && ((u32)mem<u64>(gc<u8>(0x805AC2CC)) & (1 << a1)) != 0 && mem<f32>(v1 + (2)) > (f64)mem<f32>(v1 + (1));
}

// 8020F1C0 synthSetMusicVolumeType
f32* synthSetMusicVolumeType(f32* a1, char a2) {
  if ( mem<u8>(gc<u8>(0x805AC2A8)) )
  {
    a1 = P(P(gc<u8>(0x80587DFC) + 4 * (12 * (u8)a1)));
    mem<u8>(reinterpret_cast<u8*>(a1) + 45) = P(a2);
  }
  return a1;
}

// 8020F1E8 synthHWMessageHandler
s32 synthHWMessageHandler(s32 a1, s32 a2) {
    s32 v2 = 0;
    s32 v4 = 0;
    u32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    u32 VirtualSampleID = 0;

  v2 = 0;
  if ( a1 == 2 )
    return vsSampleStartNotify(a2);
  if ( a1 >= 2 )
  {
    if ( a1 < 4 )
    {
      VirtualSampleID = hwGetVirtualSampleID((u8)a2);
      vsSampleEndNotify(VirtualSampleID);
    }
  }
  else if ( a1 )
  {
    if ( a1 >= 0 )
      voiceKill((u8)a2);
  }
  else
  {
    v4 = 1112 * (u8)a2;
    if ( !mem<u8>(mem<s32>(gc<u8>(0x805AC2D8)) + v4 + 284) )
    {
      v5 = hwGetVirtualSampleID((u8)a2);
      vsSampleEndNotify(v5);
      if ( a2 == mem<u32>(mem<s32>(gc<u8>(0x805AC2D8)) + v4 + 244) )
        macSampleEndNotify(mem<s32>(gc<u8>(0x805AC2D8)) + v4, v9, v8, v7, v6);
    }
  }
  return v2;
}

// 8020F2B8 synthInit
s32 synthInit(s32 a1, s32 a2) {
    u32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 i = 0;
    u32* v7 = nullptr;
    f32* v8 = nullptr;
    f64 v9 = 0;
    f64 v10 = 0;
    s32 v11 = 0;
    u8 v12 = 0;
    s32 v13 = 0;
    u32* v14 = nullptr;
    s32 result = 0;
  v3 = 1112 * a2;
  mem<s32>(gc<u8>(0x80587BE8)) = P(a1);
  mem<u64>(gc<u8>(0x805AC2E8)) = 0;
  mem<s32>(gc<u8>(0x80587BA8)) = 6144;
  mem<s32>(gc<u8>(0x805AC2D4)) = 0;
  mem<s32>(gc<u8>(0x805AC2DC)) = 0;
  mem<s32>(gc<u8>(0x805AC2D8)) = P((s32)salMalloc(1112 * a2));
  gc_memset(mem<s32>(gc<u8>(0x805AC2D8)), 0, v3);
  v4 = 0;
  v5 = 0;
  for ( i = a2; i; --i )
  {
    mem<u32>(mem<s32>(gc<u8>(0x805AC2D8)) + v5 + 244) = -1;
    v7 = P((u32*)(mem<s32>(gc<u8>(0x805AC2D8)) + v5 + 276));
    mem<u32>(v7 + (1)) = 0;
    mem<u32>(v7) = 0;
    mem<u32>(mem<s32>(gc<u8>(0x805AC2D8)) + v5 + 272) = 0;
    mem<u8>(mem<s32>(gc<u8>(0x805AC2D8)) + v5 + 268) = 0;
    mem<u8>(mem<s32>(gc<u8>(0x805AC2D8)) + v5 + 289) = -1;
    mem<u32>(mem<s32>(gc<u8>(0x805AC2D8)) + v5 + 344) = 0;
    mem<u8>(mem<s32>(gc<u8>(0x805AC2D8)) + v5 + 406) = 0;
    mem<u8>(mem<s32>(gc<u8>(0x805AC2D8)) + v5 + 404) = 0x80;
    mem<u8>(mem<s32>(gc<u8>(0x805AC2D8)) + v5 + 405) = 0;
    mem<u32>(mem<s32>(gc<u8>(0x805AC2D8)) + v5 + 388) = 0x400000;
    mem<u32>(mem<s32>(gc<u8>(0x805AC2D8)) + v5 + 372) = 0x400000;
    mem<u32>(mem<s32>(gc<u8>(0x805AC2D8)) + v5 + 392) = 0;
    mem<u32>(mem<s32>(gc<u8>(0x805AC2D8)) + v5 + 376) = 0;
    mem<u32>(mem<s32>(gc<u8>(0x805AC2D8)) + v5 + 420) = 0;
    mem<u32>(mem<s32>(gc<u8>(0x805AC2D8)) + v5 + 424) = 0;
    mem<u8>(mem<s32>(gc<u8>(0x805AC2D8)) + v5 + 444) = 0;
    mem<u8>(mem<s32>(gc<u8>(0x805AC2D8)) + v5 + 445) = 0;
    mem<u8>(mem<s32>(gc<u8>(0x805AC2D8)) + v5 + 284) = 0;
    mem<u8>(mem<s32>(gc<u8>(0x805AC2D8)) + v5 + 286) = 23;
    mem<u8>(mem<s32>(gc<u8>(0x805AC2D8)) + v5 + 262) = 0;
    mem<u8>(mem<s32>(gc<u8>(0x805AC2D8)) + v5 + 407) = 1;
    mem<u32>(mem<s32>(gc<u8>(0x805AC2D8)) + v5 + 452) = 0;
    mem<u16>(mem<s32>(gc<u8>(0x805AC2D8)) + v5 + 456) = 0;
    mem<u16>(mem<s32>(gc<u8>(0x805AC2D8)) + v5 + 458) = 0x7FFF;
    mem<u32>(mem<s32>(gc<u8>(0x805AC2D8)) + v5 + 464) = 0;
    mem<u16>(mem<s32>(gc<u8>(0x805AC2D8)) + v5 + 468) = 0;
    mem<u16>(mem<s32>(gc<u8>(0x805AC2D8)) + v5 + 470) = 0x7FFF;
    mem<u32>(mem<s32>(gc<u8>(0x805AC2D8)) + v5 + 320) = 25600;
    mem<u8>(mem<s32>(gc<u8>(0x805AC2D8)) + v5 + 307) = 0;
    mem<u8>(mem<s32>(gc<u8>(0x805AC2D8)) + v5 + 287) = 0;
    mem<u8>(mem<s32>(gc<u8>(0x805AC2D8)) + v5 + 8) = P(v4);
    mem<u8>(mem<s32>(gc<u8>(0x805AC2D8)) + v5 + 9) = -1;
    mem<u8>(mem<s32>(gc<u8>(0x805AC2D8)) + v5 + 20) = P(v4);
    mem<u8>(mem<s32>(gc<u8>(0x805AC2D8)) + v5 + 21) = -1;
    mem<u8>(mem<s32>(gc<u8>(0x805AC2D8)) + v5 + 32) = P(v4++);
    mem<u8>(mem<s32>(gc<u8>(0x805AC2D8)) + v5 + 33) = -1;
    v5 += 1112;
  }
  v8 = P(P(gc<u8>(0x80587DFC)));
  v9 = 0.0f;
  v10 = 1.0f;
  v11 = 2;
  do
  {
    mem<f32>(v8) = v9;
    mem<f32>(v8 + (5)) = v10;
    mem<u8>(reinterpret_cast<u8*>(v8) + 45) = 4;
    mem<f32>(v8 + (12)) = v9;
    mem<f32>(v8 + (17)) = v10;
    mem<u8>(reinterpret_cast<u8*>(v8) + 93) = 4;
    mem<f32>(v8 + (24)) = v9;
    mem<f32>(v8 + (29)) = v10;
    mem<u8>(reinterpret_cast<u8*>(v8) + 141) = 4;
    mem<f32>(v8 + (36)) = v9;
    mem<f32>(v8 + (41)) = v10;
    mem<u8>(reinterpret_cast<u8*>(v8) + 189) = 4;
    mem<f32>(v8 + (48)) = v9;
    mem<f32>(v8 + (53)) = v10;
    mem<u8>(reinterpret_cast<u8*>(v8) + 237) = 4;
    mem<f32>(v8 + (60)) = v9;
    mem<f32>(v8 + (65)) = v10;
    mem<u8>(reinterpret_cast<u8*>(v8) + 285) = 4;
    mem<f32>(v8 + (72)) = v9;
    mem<f32>(v8 + (77)) = v10;
    mem<u8>(reinterpret_cast<u8*>(v8) + 333) = 4;
    mem<f32>(v8 + (84)) = v9;
    mem<f32>(v8 + (89)) = v10;
    mem<u8>(reinterpret_cast<u8*>(v8) + 381) = 4;
    mem<f32>(v8 + (96)) = v9;
    mem<f32>(v8 + (101)) = v10;
    mem<u8>(reinterpret_cast<u8*>(v8) + 429) = 4;
    mem<f32>(v8 + (108)) = v9;
    mem<f32>(v8 + (113)) = v10;
    mem<u8>(reinterpret_cast<u8*>(v8) + 477) = 4;
    mem<f32>(v8 + (120)) = v9;
    mem<f32>(v8 + (125)) = v10;
    mem<u8>(reinterpret_cast<u8*>(v8) + 525) = 4;
    mem<f32>(v8 + (132)) = v9;
    mem<f32>(v8 + (137)) = v10;
    mem<u8>(reinterpret_cast<u8*>(v8) + 573) = 4;
    mem<f32>(v8 + (144)) = v9;
    mem<f32>(v8 + (149)) = v10;
    mem<u8>(reinterpret_cast<u8*>(v8) + 621) = 4;
    mem<f32>(v8 + (156)) = v9;
    mem<f32>(v8 + (161)) = v10;
    mem<u8>(reinterpret_cast<u8*>(v8) + 669) = 4;
    mem<f32>(v8 + (168)) = v9;
    mem<f32>(v8 + (173)) = v10;
    mem<u8>(reinterpret_cast<u8*>(v8) + 717) = 4;
    mem<f32>(v8 + (180)) = v9;
    mem<f32>(v8 + (185)) = v10;
    mem<u8>(reinterpret_cast<u8*>(v8) + 765) = 4;
    v8 += 192;
    --v11;
  }
  while ( v11 );
  mem<u64>(gc<u8>(0x805AC2CC)) = 0;
  mem<u8>(gc<u8>(0x805883F9)) = 1;
  mem<u8>(gc<u8>(0x80588279)) = 0;
  mem<u8>(gc<u8>(0x805882A9)) = 0;
  mem<u8>(gc<u8>(0x805882D9)) = 0;
  mem<u8>(gc<u8>(0x80588309)) = 0;
  mem<u8>(gc<u8>(0x80588339)) = 0;
  mem<u8>(gc<u8>(0x80588369)) = 0;
  mem<u8>(gc<u8>(0x80588399)) = 0;
  mem<u8>(gc<u8>(0x805883C9)) = 0;
  mem<f32>(gc<u8>(0x805881EC)) = 1.0f;
  mem<f32>(gc<u8>(0x8058821C)) = 1.0f;
  inpInit(0);
  mem<s32>(gc<u8>(0x805885DC) + 4 * (0)) = 0;
  mem<u8>(gc<u8>(0x805AC2C4) + 1 * (0)) = -1;
  mem<s32>(gc<u8>(0x8058861C) + 4 * (0)) = 0;
  mem<u8>(gc<u8>(0x805AC2B4) + 1 * (0)) = -1;
  mem<u8>(gc<u8>(0x8058863D)) = 0;
  mem<u8>(gc<u8>(0x8058863C) + 1 * (0)) = 0;
  mem<s32>(gc<u8>(0x805885E0)) = 0;
  mem<u8>(gc<u8>(0x805AC2C5)) = -1;
  mem<s32>(gc<u8>(0x80588620)) = 0;
  mem<u8>(gc<u8>(0x805AC2B5)) = -1;
  mem<u8>(gc<u8>(0x8058863F)) = 0;
  mem<u8>(gc<u8>(0x8058863E)) = 0;
  mem<s32>(gc<u8>(0x805885E4)) = 0;
  mem<u8>(gc<u8>(0x805AC2C6)) = -1;
  mem<s32>(gc<u8>(0x80588624)) = 0;
  mem<u8>(gc<u8>(0x805AC2B6)) = -1;
  mem<u8>(gc<u8>(0x80588641)) = 0;
  mem<u8>(gc<u8>(0x80588640)) = 0;
  mem<s32>(gc<u8>(0x805885E8)) = 0;
  mem<u8>(gc<u8>(0x805AC2C7)) = -1;
  mem<s32>(gc<u8>(0x80588628)) = 0;
  mem<u8>(gc<u8>(0x805AC2B7)) = -1;
  mem<u8>(gc<u8>(0x80588643)) = 0;
  mem<u8>(gc<u8>(0x80588642)) = 0;
  mem<s32>(gc<u8>(0x805885EC)) = 0;
  mem<u8>(gc<u8>(0x805AC2C8)) = -1;
  mem<s32>(gc<u8>(0x8058862C)) = 0;
  mem<u8>(gc<u8>(0x805AC2B8)) = -1;
  mem<u8>(gc<u8>(0x80588645)) = 0;
  mem<u8>(gc<u8>(0x80588644)) = 0;
  mem<s32>(gc<u8>(0x805885F0)) = 0;
  mem<u8>(gc<u8>(0x805AC2C9)) = -1;
  mem<s32>(gc<u8>(0x80588630)) = 0;
  mem<u8>(gc<u8>(0x805AC2B9)) = -1;
  mem<u8>(gc<u8>(0x80588647)) = 0;
  mem<u8>(gc<u8>(0x80588646)) = 0;
  mem<s32>(gc<u8>(0x805885F4)) = 0;
  mem<u8>(gc<u8>(0x805AC2CA)) = -1;
  mem<s32>(gc<u8>(0x80588634)) = 0;
  mem<u8>(gc<u8>(0x805AC2BA)) = -1;
  mem<u8>(gc<u8>(0x80588649)) = 0;
  mem<u8>(gc<u8>(0x80588648)) = 0;
  mem<s32>(gc<u8>(0x805885F8)) = 0;
  mem<u8>(gc<u8>(0x805AC2CB)) = -1;
  mem<s32>(gc<u8>(0x80588638)) = 0;
  mem<u8>(gc<u8>(0x805AC2BB)) = -1;
  mem<u8>(gc<u8>(0x8058864B)) = 0;
  mem<u8>(gc<u8>(0x8058864A)) = 0;
  macInit();
  vidInit();
  synthInitAllocationAids();
  mem<s32>(gc<u8>(0x8058864C)) = 0;
  mem<s32>(gc<u8>(0x80588650)) = 0;
  mem<s32>(gc<u8>(0x80588654)) = 0;
  mem<s32>(gc<u8>(0x80588658)) = 0;
  mem<s32>(gc<u8>(0x8058865C)) = 0;
  mem<s32>(gc<u8>(0x80588660)) = 0;
  mem<s32>(gc<u8>(0x80588664)) = 0;
  mem<s32>(gc<u8>(0x80588668)) = 0;
  mem<s32>(gc<u8>(0x8058866C)) = 0;
  mem<s32>(gc<u8>(0x80588670)) = 0;
  mem<s32>(gc<u8>(0x80588674)) = 0;
  mem<s32>(gc<u8>(0x80588678)) = 0;
  mem<s32>(gc<u8>(0x8058867C)) = 0;
  mem<s32>(gc<u8>(0x80588680)) = 0;
  mem<s32>(gc<u8>(0x80588684)) = 0;
  mem<s32>(gc<u8>(0x80588688)) = 0;
  voiceInitLastStarted();
  v12 = 0;
  while ( v12 < 0x20u )
  {
    v13 = 3 * v12;
    v12 += 8;
    v14 = P(P(gc<u8>(0x8058843C) + 4 * (v13)));
    mem<u32>(v14) = 0;
    mem<u32>(v14 + (1)) = 0;
    mem<u32>(v14 + (2)) = 0;
    mem<u32>(v14 + (3)) = 0;
    mem<u32>(v14 + (4)) = 0;
    mem<u32>(v14 + (5)) = 0;
    mem<u32>(v14 + (6)) = 0;
    mem<u32>(v14 + (7)) = 0;
    mem<u32>(v14 + (8)) = 0;
    mem<u32>(v14 + (9)) = 0;
    mem<u32>(v14 + (10)) = 0;
    mem<u32>(v14 + (11)) = 0;
    mem<u32>(v14 + (12)) = 0;
    mem<u32>(v14 + (13)) = 0;
    mem<u32>(v14 + (14)) = 0;
    mem<u32>(v14 + (15)) = 0;
    mem<u32>(v14 + (16)) = 0;
    mem<u32>(v14 + (17)) = 0;
    mem<u32>(v14 + (18)) = 0;
    mem<u32>(v14 + (19)) = 0;
    mem<u32>(v14 + (20)) = 0;
    mem<u32>(v14 + (21)) = 0;
    mem<u32>(v14 + (22)) = 0;
    mem<u32>(v14 + (23)) = 0;
  }
  mem<u8>(gc<u8>(0x805AC2A9)) = 0;
  result = hwSetMesgCallback(reinterpret_cast<u32>(&synthHWMessageHandler));
  return result;
}

// 8020F82C synthExit
s32 synthExit(s32 a1, s32 a2, s32 a3) {
    s32 result = 0;

  salFree(P((void *)mem<s32>(gc<u8>(0x805AC2D8))));
  return result;
}

// 8020F850 sndSeqGetValid
u32 sndSeqGetValid(s32 a1) {
    s32 PrivateId = 0;

  PrivateId = seqGetPrivateId(a1);
  return ((-1 - PrivateId) | (u32)(PrivateId + 1)) >> 31;
}

// 8020F880 sndSeqPause
s32 sndSeqPause(s32 a1) {
  hwDisableIrq();
  seqPause(a1);
  return hwEnableIrq();
}

// 8020F8B8 sndSeqSpeed
s32 sndSeqSpeed(s32 a1, s16 a2) {
  hwDisableIrq();
  seqSpeed(a1, a2);
  return hwEnableIrq();
}

// 8020F900 sndSeqContinue
s32 sndSeqContinue(s32 a1) {
  hwDisableIrq();
  seqContinue(a1);
  return hwEnableIrq();
}

// 8020F938 sndSeqMute
s32 sndSeqMute(u32 a1, s32 a2, s32 a3) {
  hwDisableIrq();
  seqMute(a1, a2, a3);
  return hwEnableIrq();
}

// 8020F990 sndSeqVolume
s32 sndSeqVolume(s32 a1, s32 a2, s32 a3, char a4) {
  hwDisableIrq();
  seqVolume(a1, a2, a3, a4);
  return hwEnableIrq();
}

// 8020F9F8 sndSeqGetMidiCtrl
s32 sndSeqGetMidiCtrl(s32 a1, s32 a2, s32 a3) {
    s32 v3 = 0;
    u8 v4 = 0;
    u8 v5 = 0;
    s32 PrivateId = 0;

  v3 = 0;
  v4 = a3;
  v5 = a2;
  hwDisableIrq();
  PrivateId = seqGetPrivateId(a1);
  if ( PrivateId != -1 )
    v3 = (u8)((u32)inpGetMidiCtrl(v4, v5, PrivateId) >> 7);
  hwEnableIrq();
  return v3;
}

// 8020FA7C sndSeqGetMidiCtrl14
s32 sndSeqGetMidiCtrl14(s32 a1, s32 a2, s32 a3) {
    s32 MidiCtrl = 0;
    u8 v4 = 0;
    u8 v5 = 0;
    s32 PrivateId = 0;

  MidiCtrl = 0;
  v4 = a3;
  v5 = a2;
  hwDisableIrq();
  PrivateId = seqGetPrivateId(a1);
  if ( PrivateId != -1 )
    MidiCtrl = inpGetMidiCtrl(v4, v5, PrivateId);
  hwEnableIrq();
  return MidiCtrl;
}

// 8020FB00 sndSeqSetMidiCtrl
s32 sndSeqSetMidiCtrl(s32 a1, s32 a2, s32 a3, s32 a4) {
    u8 v5 = 0;
    s32 v8 = 0;
    s32 PrivateId = 0;
  v5 = a2;
  v8 = 0;
  hwDisableIrq();
  PrivateId = seqGetPrivateId(a1);
  if ( PrivateId != -1 )
  {
    inpSetMidiCtrl(a3, v5, PrivateId, a4);
    v8 = 1;
  }
  hwEnableIrq();
  return v8;
}

// 8020FB7C sndSeqSetMidiCtrl14
s32 sndSeqSetMidiCtrl14(s32 a1, s32 a2, s32 a3, s32 a4) {
    u8 v5 = 0;
    s32 v8 = 0;
    s32 PrivateId = 0;
  v5 = a2;
  v8 = 0;
  hwDisableIrq();
  PrivateId = seqGetPrivateId(a1);
  if ( PrivateId != -1 )
  {
    inpSetMidiCtrl14(a3, v5, PrivateId, a4);
    v8 = 1;
  }
  hwEnableIrq();
  return v8;
}

// 8020FBF8 seqGetMIDIPriority
s32 seqGetMIDIPriority(s32 a1, s32 a2) {
  return mem<u16>((char*)(gc<u8>(0x805878A8)) + ((32 * a1) & 0x1FE0) + ((2 * a2) & 0x1FE));
}

// 8020FC14 seqGetInstanceForVoice
s32 seqGetInstanceForVoice(s32 a1) {
    s32 v1 = 0;
    u32* i = nullptr;
    u32* j = nullptr;
    u32* k = nullptr;
    u32* m = nullptr;

  v1 = 8;
  do
  {
    for ( i = (u32*)mem<s32>(gc<u8>(0x805AC2A4)); i; i = (u32*)mem<u32>(i) )
    {
      for ( j = (u32*)mem<u32>(i + (921)); j; j = (u32*)mem<u32>(j) )
      {
        if ( mem<u32>(j + (2)) == a1 )
          return mem<u32>(i + (3));
      }
      for ( k = (u32*)mem<u32>(i + (922)); k; k = (u32*)mem<u32>(k) )
      {
        if ( mem<u32>(k + (2)) == a1 )
          return mem<u32>(i + (3));
      }
      for ( m = (u32*)mem<u32>(i + (923)); m; m = (u32*)mem<u32>(m) )
      {
        if ( mem<u32>(m + (2)) == a1 )
          return mem<u32>(i + (3));
      }
    }
    --v1;
  }
  while ( v1 );
  return -1;
}

// 8020FCB8 sndFXCtrl
s32 sndFXCtrl(s32 a1, s32 a2, s32 a3) {
    s32 v6 = 0;

  hwDisableIrq();
  v6 = synthFXSetCtrl(a1, a2, a3);
  hwEnableIrq();
  return v6;
}

// 8020FD18 sndFXCtrl14
s32 sndFXCtrl14(s32 a1, s32 a2, s32 a3) {
    s32 v6 = 0;

  hwDisableIrq();
  v6 = synthFXSetCtrl14(a1, a2, a3);
  hwEnableIrq();
  return v6;
}

// 8020FD78 sndFXKeyOff
s32 sndFXKeyOff(s32 a1) {
    s32 v2 = 0;

  hwDisableIrq();
  v2 = synthSendKeyOff(a1);
  hwEnableIrq();
  return v2;
}

// 8020FDB8 sndFXStartEx
s32 sndFXStartEx(u16 a1, s32 a2, s32 a3, s32 a4) {
    s32 v8 = 0;

  hwDisableIrq();
  v8 = synthFXStart(a1, 0xFFu, a2, a3, a4, (u8)mem<u8>(gc<u8>(0x8058863C) + 1 * (((2 * a4) & 0x1FE) + 1)));
  hwEnableIrq();
  return v8;
}

// 8020FE40 sndFXStartParaInfo
s32 sndFXStartParaInfo(u16 a1, s32 a2, s32 a3, s32 a4, u8* a5) {
    u16* v7 = nullptr;
    u32 v9 = 0;
    u8 v12 = 0;
    u8 i = 0;
    s32 v14 = 0;
    u16* v15 = nullptr;
    u8 j = 0;
    u32 v17 = 0;
  v9 = *a5;
  v7 = P(mem<u32>(a5 + 4));
  v12 = -1;
  for ( i = 0; i < v9; ++i )
  {
    if ( mem<u16>(v7) == 0x8000 )
    {
      v12 = mem<u8>(reinterpret_cast<u8*>(v7) + 2);
      break;
    }
  }
  hwDisableIrq();
  v14 = synthFXStart(a1, v12, a2, a3, a4, (u8)mem<u8>(gc<u8>(0x8058863C) + 1 * (((2 * a4) & 0x1FE) + 1)));
  if ( v14 != -1 )
  {
    v15 = P(mem<u32>(a5 + 4));
    for ( j = 0; j < (u32)*a5; ++j )
    {
      v17 = mem<u16>(v15);
      if ( (v17 & 0xFF00) == 0 )
      {
        if ( v17 < 0x40 || v17 == 128 || v17 == 132 )
          synthFXSetCtrl14(v14, (u8)mem<u16>(v15), mem<u16>(v15 + (1)));
        else
          synthFXSetCtrl(v14, (u8)mem<u16>(v15), mem<u8>(reinterpret_cast<u8*>(v15) + 2));
      }
      v15 += 2;
    }
  }
  hwEnableIrq();
  return v14;
}

// 8020FF6C sndFXCheck
s32 sndFXCheck(s32 a1) {
  hwDisableIrq();
  if ( vidGetInternalId(a1) == -1 )
    a1 = -1;
  hwEnableIrq();
  return a1;
}

// 8020FFB8 sndSilence
s32 sndSilence() {
  hwDisableIrq();
  seqKillAllInstances();
  s3dKillAllEmitter();
  synthKillAllVoices(0);
  return hwEnableIrq();
}

// 8020FFEC sndIsIdle
bool sndIsIdle() {
    char v0 = 0;
    u32 i = 0;
    char IsActive = 0;

  v0 = 0;
  mem<u8>(gc<u8>(0x805AC2E0)) = 1;
  if ( hwGlobalActivity() )
  {
    v0 = 1;
  }
  else
  {
    for ( i = 0; i < (u8)mem<u8>(gc<u8>(0x80587DF8)); ++i )
    {
      IsActive = hwIsActive(i);
      v0 |= IsActive;
    }
  }
  mem<u8>(gc<u8>(0x805AC2E0)) = 0;
  return v0 == 0;
}

// 80210084 sndVolume
s32 sndVolume(u8 a1, u16 a2, u8 a3) {
  hwDisableIrq();
  synthVolume(a1, a2, a3, 0, -1);
  return hwEnableIrq();
}

// 802100E4 sndMasterVolume
s32 sndMasterVolume(u8 a1, u16 a2, char a3, char a4) {
  hwDisableIrq();
  if ( a3 )
    synthVolume(a1, a2, 0x15u, 0, -1);
  if ( a4 )
    synthVolume(a1, a2, 0x16u, 0, -1);
  return hwEnableIrq();
}

// 80210178 sndOutputMode
s32 sndOutputMode(s32 a1) {
    s32 v1 = 0;
    u32 v2 = 0;
    s32 v3 = 0;
    s32* v4 = nullptr;
    s32 v5 = 0;

  v1 = mem<s32>(gc<u8>(0x805AC2D4));
  if ( a1 == 1 )
  {
    mem<s32>(gc<u8>(0x805AC2D4)) &= 0xFFFFFFFC;
    hwDisableHRTF();
  }
  else if ( a1 >= 1 )
  {
    if ( a1 < 3 )
    {
      mem<s32>(gc<u8>(0x805AC2D4)) = P(mem<s32>(gc<u8>(0x805AC2D4)) & 0xFFFFFFFC | 2);
      hwDisableHRTF();
    }
  }
  else if ( a1 >= 0 )
  {
    mem<s32>(gc<u8>(0x805AC2D4)) = P(mem<s32>(gc<u8>(0x805AC2D4)) & 0xFFFFFFFC | 1);
    hwDisableHRTF();
  }
  if ( v1 != mem<s32>(gc<u8>(0x805AC2D4)) )
  {
    v2 = 0;
    v3 = 0;
    while ( v2 < (u8)mem<u8>(gc<u8>(0x80587DF8)) )
    {
      ++v2;
      v4 = P((s32*)(mem<s32>(gc<u8>(0x805AC2D8)) + v3 + 276));
      v3 += 1112;
      v5 = mem<s32>(v4) | 0x2000;
      mem<s32>(v4 + (1)) = P(mem<s32>(v4 + (1)));
      mem<s32>(v4) = P(v5);
    }
    return streamOutputModeChanged();
  }
  return a1;
}

// 80210264 sndSetAuxProcessingCallbacks
s32 sndSetAuxProcessingCallbacks(s32 a1, s32 a2, s32 a3, u8 a4, s32 a5, s32 a6, s32 a7, u8 a8, s32 a9) {
    char PrivateId = 0;
    s32 v18 = 0;
    char v19 = 0;
    s32 v20 = 0;
    s32 result = 0;
  hwDisableIrq();
  if ( a2 )
  {
    mem<u8>(gc<u8>(0x805AC2C4) + 1 * ((u8)a1)) = P(a4);
    if ( a4 != 255 )
    {
      PrivateId = seqGetPrivateId(a5);
      v18 = (u8)a1;
      mem<u8>(gc<u8>(0x805AC2BC) + 1 * ((u8)a1)) = P(PrivateId);
      mem<s32>(gc<u8>(0x805885DC) + 4 * (v18)) = P(a2);
      mem<s32>(gc<u8>(0x805885BC) + 4 * (v18)) = P(a3);
    }
  }
  else
  {
    mem<s32>((char*)(gc<u8>(0x805885DC)) + ((4 * a1) & 0x3FC)) = 0;
    mem<u8>(gc<u8>(0x805AC2C4) + 1 * ((u8)a1)) = -1;
  }
  if ( a6 )
  {
    mem<u8>(gc<u8>(0x805AC2B4) + 1 * ((u8)a1)) = P(a8);
    if ( a8 != 255 )
    {
      v19 = seqGetPrivateId(a9);
      v20 = (u8)a1;
      mem<u8>(gc<u8>(0x805AC2AC) + 1 * ((u8)a1)) = P(v19);
      mem<s32>(gc<u8>(0x8058861C) + 4 * (v20)) = P(a6);
      mem<s32>(gc<u8>(0x805885FC) + 4 * (v20)) = P(a7);
    }
  }
  else
  {
    mem<s32>((char*)(gc<u8>(0x8058861C)) + ((4 * a1) & 0x3FC)) = 0;
    mem<u8>(gc<u8>(0x805AC2B4) + 1 * ((u8)a1)) = -1;
  }
  hwSetAUXProcessingCallbacks(a1, a2, a3, a6, a7);
  result = hwEnableIrq();
  return result;
}

// 802103BC streamInit
char* streamInit() {
    s32 v0 = 0;
    s32 v1 = 0;
    u8* v2 = nullptr;
    u32 v3 = 0;
    char* v4 = nullptr;
    s32 v5 = 0;

  v0 = 0;
  mem<u8>(gc<u8>(0x805AC2FD)) = 0;
  mem<u8>(gc<u8>(0x805AC2FC)) = 3;
  if ( mem<u8>(gc<u8>(0x80587DF8)) )
  {
    v1 = (u8)mem<u8>(gc<u8>(0x80587DF8)) - 8;
    if ( (u8)mem<u8>(gc<u8>(0x80587DF8)) > 8u )
    {
      v2 = P(P(gc<u8>(0x80588F90)));
      v3 = (u32)(v1 + 7) >> 3;
      if ( v1 > 0 )
      {
        do
        {
          v2[12] = 0;
          v0 += 8;
          v2[116] = 0;
          v2[220] = 0;
          v2[324] = 0;
          v2[428] = 0;
          v2[532] = 0;
          v2[636] = 0;
          v2[740] = 0;
          v2 += 832;
          --v3;
        }
        while ( v3 );
      }
    }
    v4 = P((char*)(gc<u8>(0x80588F90)) + 104 * v0);
    v5 = (u8)mem<u8>(gc<u8>(0x80587DF8)) - v0;
    if ( v0 < (u8)mem<u8>(gc<u8>(0x80587DF8)) )
    {
      do
      {
        v4[12] = 0;
        v4 += 104;
        --v5;
      }
      while ( v5 );
    }
  }
  mem<s32>(gc<u8>(0x805AC2F0)) = 0;
  mem<u8>(gc<u8>(0x805AC2F4)) = 0;
  mem<s32>(gc<u8>(0x805AC2F8)) = 0;
  return P((gc<u8>(0x805AC2F4)));
}

// 80210484 SetHWMix
s32 SetHWMix(s32 a1) {
  return hwSetVolume( P(mem<u32>(a1 + 76)), 0, mem<u8>(a1 + 90) << 16, mem<u8>(a1 + 91) << 16, (f32)(0.007874016f * (f32)((f64)(u32)(mem<u8>(a1 + 89)))), (f32)(0.007874016f * (f32)((f64)(u32)(mem<u8>(a1 + 92)))), (f32)(0.007874016f * (f32)((f64)(u32)(mem<u8>(a1 + 93)))));
}

// 80210510 streamHandle
u32 streamHandle() {
    BeFrame frame_(112);  // original stack layout
    auto v41 = frame_.array<u32>(8);
    auto v42 = frame_.ref<char>(36);
    auto v43 = frame_.ref<f64>(40);
    auto v44 = frame_.ref<s64>(48);
    auto v46 = frame_.ref<s32>(60);
    auto v47 = frame_.ref<s64>(64);
    auto v48 = frame_.ref<s64>(72);
    auto v49 = frame_.ref<s64>(80);
    u32 result = 0;
    u8* v1 = nullptr;
    u32 i = 0;
    s32 v3 = 0;
    s32 StreamPlayBuffer = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    u8 v8 = 0;
    s32 v9 = 0;
    u32 v10 = 0;
    u32 v11 = 0;
    s32 v12 = 0;
    u32 v13 = 0;
    s32 v14 = 0;
    u32 v15 = 0;
    s32 v16 = 0;
    u32 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    u32 v21 = 0;
    u32 v22 = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    u32 v25 = 0;
    s32 v26 = 0;
    s32 v27 = 0;
    s32 v28 = 0;
    u32 v29 = 0;
    u32 v30 = 0;
    s32 v31 = 0;
    s32 v32 = 0;
    u32 v33 = 0;
    u32 v34 = 0;
    s32 v35 = 0;
    s32 v36 = 0;
    u32 v37 = 0;
    u32 v38 = 0;
    s32 v39 = 0;
    s32 v40 = 0;
  result = (u8)mem<u8>(gc<u8>(0x805AC2FD));
  if ( mem<u8>(gc<u8>(0x805AC2FD)) )
  {
    --mem<u8>(gc<u8>(0x805AC2FD));
  }
  else
  {
    result = (u32)(gc<u8>(0x80580000));
    mem<u8>(gc<u8>(0x805AC2FD)) = P(mem<u8>(gc<u8>(0x805AC2FC)));
    v1 = P((u8*)(gc<u8>(0x80588F90)));
    for ( i = 0; i < (u8)mem<u8>(gc<u8>(0x80587DF8)); ++i )
    {
      if ( v1[12] == 2 )
      {
        result = hwGetPos(at<u32>(v1, 76));
        v14 = v1[13];
        if ( v14 == 1 )
          result = 14 * (result / 0xE);
        v15 = at<u32>(v1, 32);
        if ( v15 != result )
        {
          if ( v15 >= result )
          {
            if ( result )
            {
              if ( v14 == 1 )
              {
                v35 = (((u32)(v15 - ((613566757 * (u64)v15) >> 32)) >> 1) + ((613566757 * (u64)v15) >> 32)) & 0xFFFFFFF8;
                result = call_fn<s32>(mem<u32>(v1 + 4 * (4)), at<u32>(v1, 20) + v35, at<u32>(v1, 24) - v15, at<u32>(v1, 20), result, at<u32>(v1, 80));
                if ( result && v1[12] == 2 )
                {
                  v36 = at<u32>(v1, 32);
                  v37 = at<u32>(v1, 24);
                  v38 = (v36 + result) % v37;
                  if ( (at<u32>(v1, 8) & 0x20000) == 0 )
                  {
                    if ( result <= v37 - v36 )
                    {
                      if ( v38 )
                        result = hwFlushStream( at<u32>(v1, 20), v35, ((((u32)(v38 + 13 - ((613566757 * (u64)(v38 + 13)) >> 32)) >> 1) + ((613566757 * (u64)(v38 + 13)) >> 32)) & 0xFFFFFFF8) - v35, v1[14], 0, 0);
                      else
                        result = hwFlushStream(at<u32>(v1, 20), v35, at<u32>(v1, 28) - v35, v1[14], 0, 0);
                    }
                    else
                    {
                      hwFlushStream(at<u32>(v1, 20), v35, at<u32>(v1, 28) - v35, v1[14], 0, 0);
                      result = hwFlushStream( at<u32>(v1, 20), 0, (((u32)(v38 - ((613566757 * (u64)v38) >> 32)) >> 1) + ((613566757 * (u64)v38) >> 32)) & 0xFFFFFFF8, v1[14], 0, 0);
                    }
                  }
                  at<u32>(v1, 32) = P(v38);
                }
              }
              else if ( !v1[13] )
              {
                result = call_fn<s32>(mem<u32>(v1 + 4 * (4)), at<u32>(v1, 20) + 2 * v15, at<u32>(v1, 24) - v15, at<u32>(v1, 20), result, at<u32>(v1, 80));
                if ( result )
                {
                  if ( v1[12] == 2 )
                  {
                    v32 = at<u32>(v1, 32);
                    v33 = at<u32>(v1, 24);
                    v34 = (v32 + result) % v33;
                    if ( (at<u32>(v1, 8) & 0x20000) == 0 )
                    {
                      if ( result <= v33 - v32 )
                      {
                        if ( v34 )
                          result = hwFlushStream(at<u32>(v1, 20), 2 * v32, 2 * (v34 - v32), v1[14], 0, 0);
                        else
                          result = hwFlushStream( at<u32>(v1, 20), 2 * v32, at<u32>(v1, 28) - 2 * v32, v1[14], 0, 0);
                      }
                      else
                      {
                        hwFlushStream(at<u32>(v1, 20), 2 * v32, at<u32>(v1, 28) - 2 * v32, v1[14], 0, 0);
                        result = hwFlushStream(at<u32>(v1, 20), 0, 2 * v34, v1[14], 0, 0);
                      }
                    }
                    at<u32>(v1, 32) = P(v34);
                  }
                }
              }
            }
            else if ( v14 == 1 )
            {
              v28 = (((u32)(v15 - ((613566757 * (u64)v15) >> 32)) >> 1) + ((613566757 * (u64)v15) >> 32)) & 0xFFFFFFF8;
              result = call_fn<s32>(mem<u32>(v1 + 4 * (4)), at<u32>(v1, 20) + v28, at<u32>(v1, 24) - v15, 0, 0, at<u32>(v1, 80));
              if ( result && v1[12] == 2 )
              {
                v29 = at<u32>(v1, 24);
                v30 = at<u32>(v1, 32) + result;
                result = v30 / v29;
                v31 = v30 % v29;
                if ( (at<u32>(v1, 8) & 0x20000) == 0 )
                {
                  if ( v31 )
                    result = hwFlushStream( at<u32>(v1, 20), v28, ((((u32)(v31 + 13 - ((613566757 * (u64)(u32)(v31 + 13)) >> 32)) >> 1) + ((613566757 * (u64)(u32)(v31 + 13)) >> 32)) & 0xFFFFFFF8) - v28, v1[14], 0, 0);
                  else
                    result = hwFlushStream(at<u32>(v1, 20), v28, at<u32>(v1, 28) - v28, v1[14], 0, 0);
                }
                at<u32>(v1, 32) = P(v31);
              }
            }
            else if ( !v1[13] )
            {
              result = call_fn<s32>(mem<u32>(v1 + 4 * (4)), at<u32>(v1, 20) + 2 * v15, at<u32>(v1, 24) - v15, 0, 0, at<u32>(v1, 80));
              if ( result )
              {
                if ( v1[12] == 2 )
                {
                  v24 = at<u32>(v1, 32);
                  v25 = at<u32>(v1, 24);
                  v26 = v24 + result;
                  result = (v24 + result) / v25;
                  v27 = v26 - result * v25;
                  if ( (at<u32>(v1, 8) & 0x20000) == 0 )
                  {
                    if ( v27 )
                      result = hwFlushStream(at<u32>(v1, 20), 2 * v24, 2 * (v27 - v24), v1[14], 0, 0);
                    else
                      result = hwFlushStream(at<u32>(v1, 20), 2 * v24, at<u32>(v1, 28) - 2 * v24, v1[14], 0, 0);
                  }
                  at<u32>(v1, 32) = P(v27);
                }
              }
            }
          }
          else if ( v14 == 1 )
          {
            v20 = (((u32)(v15 - ((613566757 * (u64)v15) >> 32)) >> 1) + ((613566757 * (u64)v15) >> 32)) & 0xFFFFFFF8;
            result = call_fn<s32>(mem<u32>(v1 + 4 * (4)), at<u32>(v1, 20) + v20, result - v15, 0, 0, at<u32>(v1, 80));
            if ( result && v1[12] == 2 )
            {
              v21 = at<u32>(v1, 24);
              v22 = at<u32>(v1, 32) + result;
              result = v22 / v21;
              v23 = v22 % v21;
              if ( (at<u32>(v1, 8) & 0x20000) == 0 )
              {
                if ( v23 )
                  result = hwFlushStream( at<u32>(v1, 20), v20, ((((u32)(v23 + 13 - ((613566757 * (u64)(u32)(v23 + 13)) >> 32)) >> 1) + ((613566757 * (u64)(u32)(v23 + 13)) >> 32)) & 0xFFFFFFF8) - v20, v1[14], 0, 0);
                else
                  result = hwFlushStream(at<u32>(v1, 20), v20, at<u32>(v1, 28) - v20, v1[14], 0, 0);
              }
              at<u32>(v1, 32) = P(v23);
            }
          }
          else if ( !v1[13] )
          {
            result = call_fn<s32>(mem<u32>(v1 + 4 * (4)), at<u32>(v1, 20) + 2 * v15, result - v15, 0, 0, at<u32>(v1, 80));
            if ( result )
            {
              if ( v1[12] == 2 )
              {
                v16 = at<u32>(v1, 32);
                v17 = at<u32>(v1, 24);
                v18 = v16 + result;
                result = (v16 + result) / v17;
                v19 = v18 - result * v17;
                if ( (at<u32>(v1, 8) & 0x20000) == 0 )
                {
                  if ( v19 )
                    result = hwFlushStream(at<u32>(v1, 20), 2 * v16, 2 * (v19 - v16), v1[14], 0, 0);
                  else
                    result = hwFlushStream(at<u32>(v1, 20), 2 * v16, 2 * (v17 - v16), v1[14], 0, 0);
                }
                at<u32>(v1, 32) = P(v19);
              }
            }
          }
          if ( v1[12] == 2 && (at<u32>(v1, 8) & 0x20000) == 0 && v1[13] == 1 )
          {
            v39 = at<u32>(v1, 76);
            v40 = mem<u32>(at<u32>(v1, 20));
            v1[15] = hibyte(v40);
            result = hwSetStreamLoopPS(v39, shibyte(v40));
          }
        }
      }
      else if ( v1[12] < 2u && v1[12] )
      {
        v3 = v1[14];
        v41[0] = at<u32>(v1, 84);
        StreamPlayBuffer = hwGetStreamPlayBuffer(v3);
        v5 = v1[13];
        v6 = at<u32>(v1, 24);
        v41[1] = StreamPlayBuffer;
        v41[3] = 0;
        v41[4] = v6;
        v41[5] = 0;
        v41[6] = v6;
        if ( v5 == 1 )
        {
          v41[2] = addr(v1 + 36);
          v7 = at<u32>(v1, 76);
          v42 = 4;
          hwSetStreamLoopPS(v7, v1[15]);
          v8 = v1[15];
          v1[38] = v8;
          v1[39] = v8;
        }
        else if ( !v5 )
        {
          v42 = 2;
        }
        hwInitSamplePlayback( at<u32>(v1, 76), 0xFFFF, P(v41), 1, -1, P(mem<u32>(mem<s32>(gc<u8>(0x805AC2D8)) + 1112 * at<u32>(v1, 76) + 244)), 1, 1);
        if ( v1[97] )
          hwSetFilter(at<u32>(v1, 76), 1, at<u16>(v1, 98), at<u16>(v1, 100));
        else
          hwSetFilter(at<u32>(v1, 76), 0, 0, 0);
        v43 = at<u32>(v1, 84);
        v44 = (u32)mem<s32>(gc<u8>(0x80587BE8)) | 0x4330000000000000LL;
        v9 = at<u32>(v1, 76);
        v46 = (s32)(f32)(4096.0f * (f32)((f32)((f64)(u32)(at<u32>(v1, 84))) / (f32)((f64)(u32)((u32)mem<s32>(gc<u8>(0x80587BE8))))));
        hwSetPitch(v9, v46);
        v10 = v1[92];
        v11 = v1[93];
        v47 = v1[89] | 0x4330000000000000LL;
        v12 = v1[90];
        v48 = v10 | 0x4330000000000000LL;
        v13 = v1[91] << 16;
        v49 = v11 | 0x4330000000000000LL;
        hwSetVolume( at<u32>(v1, 76), 0, v12 << 16, v13, (f32)(0.007874016f * (f32)((f64)(u32)(v1[89]))), (f32)(0.007874016f * (f32)((f64)(u32)(v10))), (f32)(0.007874016f * (f32)((f64)(u32)(v11))));
        result = hwStart(at<u32>(v1, 76), v1[96]);
        v1[12] = 2;
        if ( (at<u32>(v1, 8) & 0x20000) == 0 )
          result = hwFlushStream(at<u32>(v1, 20), 0, at<u32>(v1, 28), v1[14], 0, 0);
      }
      v1 += 104;
    }
  }
  return result;
}

// 80210DF4 streamCorrectLoops
void streamCorrectLoops() {
  ;
}

// 80210DF8 streamKill
s32 streamKill(s32 a1) {
    u32* v1 = nullptr;
    s32 v2 = 0;
    s32 v3 = 0;

  v1 = P(P(gc<u8>(0x80588F90)));
  v2 = 64;
  while ( 1 )
  {
    v3 = mem<u8>(reinterpret_cast<u8*>(v1) + 12);
    if ( (v3 == 1 || v3 == 2) && mem<u32>(v1 + (19)) == a1 )
      break;
    v1 += 26;
    if ( !--v2 )
      return a1;
  }
  if ( v3 == 2 )
    voiceUnblock(P(mem<u32>(v1 + (19))));
  mem<u8>(reinterpret_cast<u8*>(v1) + 12) = 3;
  return call_fn<s32>(mem<u32>(v1 + (4)), 0, 0, 0, 0, mem<u32>(v1 + (20)));
}

// 80210E90 GetPrivateIndex
s32 GetPrivateIndex(s32 a1) {
    u8* v1 = nullptr;
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    char* v7 = nullptr;
    s32 v8 = 0;
    s32 v9 = 0;
    char* v10 = nullptr;
    s32 v11 = 0;
    s32 v12 = 0;
    char* v13 = nullptr;
    s32 v14 = 0;
    s32 v15 = 0;
    char* v16 = nullptr;
    s32 v17 = 0;
    s32 v18 = 0;
    char* v19 = nullptr;
    s32 v20 = 0;
    s32 v21 = 0;
    char* v22 = nullptr;
    s32 v23 = 0;
    s32 v24 = 0;
    char* v25 = nullptr;

  v1 = P(P(gc<u8>(0x80588F90)));
  v2 = 0;
  v3 = 8;
  do
  {
    if ( v1[12] && a1 == at<u32>(v1, 4) )
      return v2;
    v5 = (u8)v1[116];
    v6 = v2 + 1;
    v7 = P(v1 + 104);
    if ( v5 && a1 == mem<u32>(reinterpret_cast<u8*>(v7) + 4) )
      return v6;
    v8 = (u8)v7[116];
    v9 = v6 + 1;
    v10 = P(v7 + 104);
    if ( v8 && a1 == mem<u32>(reinterpret_cast<u8*>(v10) + 4) )
      return v9;
    v11 = (u8)v10[116];
    v12 = v9 + 1;
    v13 = P(v10 + 104);
    if ( v11 && a1 == mem<u32>(reinterpret_cast<u8*>(v13) + 4) )
      return v12;
    v14 = (u8)v13[116];
    v15 = v12 + 1;
    v16 = P(v13 + 104);
    if ( v14 && a1 == mem<u32>(reinterpret_cast<u8*>(v16) + 4) )
      return v15;
    v17 = (u8)v16[116];
    v18 = v15 + 1;
    v19 = P(v16 + 104);
    if ( v17 && a1 == mem<u32>(reinterpret_cast<u8*>(v19) + 4) )
      return v18;
    v20 = (u8)v19[116];
    v21 = v18 + 1;
    v22 = P(v19 + 104);
    if ( v20 && a1 == mem<u32>(reinterpret_cast<u8*>(v22) + 4) )
      return v21;
    v23 = (u8)v22[116];
    v24 = v21 + 1;
    v25 = P(v22 + 104);
    if ( v23 && a1 == mem<u32>(reinterpret_cast<u8*>(v25) + 4) )
      return v24;
    v1 = P(v25 + 104);
    v2 = v24 + 1;
    --v3;
  }
  while ( v3 );
  return -1;
}

// 80210FF0 sndStreamARAMUpdate
s32 sndStreamARAMUpdate(s32 a1, u32 a2, s32 a3, u32 a4, s32 a5) {
    u8* v10 = nullptr;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    char* v14 = nullptr;
    s32 v15 = 0;
    char* v16 = nullptr;
    s32 v17 = 0;
    char* v18 = nullptr;
    s32 v19 = 0;
    char* v20 = nullptr;
    s32 v21 = 0;
    char* v22 = nullptr;
    s32 v23 = 0;
    char* v24 = nullptr;
    s32 v25 = 0;
    char* v26 = nullptr;
    s32 v27 = 0;
    s32 v28 = 0;
    s32 v29 = 0;
    s32 v30 = 0;
    s32 v31 = 0;
    s32 v32 = 0;
    s32 v33 = 0;
    s32 PrivateIndex = 0;
    s32 v35 = 0;
    s32 v36 = 0;
    s32 v37 = 0;
    s32 v38 = 0;
    s32 v39 = 0;
    s32 v40 = 0;
    s32 result = 0;
  hwDisableIrq();
  v10 = P(P(gc<u8>(0x80588F90)));
  v11 = 0;
  v12 = 8;
  while ( !v10[12] || a1 != at<u32>(v10, 4) )
  {
    v13 = (u8)v10[116];
    ++v11;
    v14 = P(v10 + 104);
    if ( v13 )
    {
      if ( a1 == mem<u32>(reinterpret_cast<u8*>(v14) + 4) )
        break;
    }
    v15 = (u8)v14[116];
    ++v11;
    v16 = P(v14 + 104);
    if ( v15 )
    {
      if ( a1 == mem<u32>(reinterpret_cast<u8*>(v16) + 4) )
        break;
    }
    v17 = (u8)v16[116];
    ++v11;
    v18 = P(v16 + 104);
    if ( v17 )
    {
      if ( a1 == mem<u32>(reinterpret_cast<u8*>(v18) + 4) )
        break;
    }
    v19 = (u8)v18[116];
    ++v11;
    v20 = P(v18 + 104);
    if ( v19 )
    {
      if ( a1 == mem<u32>(reinterpret_cast<u8*>(v20) + 4) )
        break;
    }
    v21 = (u8)v20[116];
    ++v11;
    v22 = P(v20 + 104);
    if ( v21 )
    {
      if ( a1 == mem<u32>(reinterpret_cast<u8*>(v22) + 4) )
        break;
    }
    v23 = (u8)v22[116];
    ++v11;
    v24 = P(v22 + 104);
    if ( v23 )
    {
      if ( a1 == mem<u32>(reinterpret_cast<u8*>(v24) + 4) )
        break;
    }
    v25 = (u8)v24[116];
    ++v11;
    v26 = P(v24 + 104);
    if ( v25 )
    {
      if ( a1 == mem<u32>(reinterpret_cast<u8*>(v26) + 4) )
        break;
    }
    v10 = P(v26 + 104);
    ++v11;
    if ( !--v12 )
    {
      v11 = -1;
      break;
    }
  }
  if ( v11 != -1 )
  {
    v27 = 0;
    v28 = 0;
    v29 = 104 * v11;
    v30 = 0;
    v32 = (u8)mem<u8>(gc<u8>(0x80588F9D) + 1 * (104 * v11));
    v31 = 0;
    if ( v32 == 1 )
    {
      v28 = (((u32)(a2 - ((613566757 * (u64)a2) >> 32)) >> 1) + ((613566757 * (u64)a2) >> 32)) & 0xFFFFFFF8;
      v31 = (((u32)(a3 + 13 - ((613566757 * (u64)(u32)(a3 + 13)) >> 32)) >> 1) + ((613566757 * (u64)(u32)(a3 + 13)) >> 32)) & 0xFFFFFFF8;
      v27 = (((u32)(a4 - ((613566757 * (u64)a4) >> 32)) >> 1) + ((613566757 * (u64)a4) >> 32)) & 0xFFFFFFF8;
      v30 = (((u32)(a5 + 13 - ((613566757 * (u64)(u32)(a5 + 13)) >> 32)) >> 1) + ((613566757 * (u64)(u32)(a5 + 13)) >> 32)) & 0xFFFFFFF8;
    }
    else if ( !v32 )
    {
      v28 = 2 * a2;
      v31 = 2 * a3;
      v27 = 2 * a4;
      v30 = 2 * a5;
    }
    if ( v31 )
      hwFlushStream( P(mem<u32>((char*)(gc<u8>(0x80588F90)) + v29 + 20)), v28, v31, mem<u8>((gc<u8>(0x80588F90)) + 1 * (v29 + 14)), 0, 0);
    if ( v30 )
      hwFlushStream( P(mem<u32>((char*)(gc<u8>(0x80588F90)) + v29 + 20)), v27, v30, mem<u8>((gc<u8>(0x80588F90)) + 1 * (v29 + 14)), 0, 0);
    if ( mem<u8>(gc<u8>(0x80588F9D) + 1 * (v29)) == 1 )
    {
      mem<u8>((gc<u8>(0x80588F90)) + 1 * (v29 + 15)) = P(hibyte(mem<u32>(mem<u32>((char*)(gc<u8>(0x80588F90)) + v29 + 20))));
      if ( mem<u32>((char*)(gc<u8>(0x80588F90)) + v29 + 76) != -1 )
        hwSetStreamLoopPS(P(mem<u32>((char*)(gc<u8>(0x80588FDC)) + v29)), mem<u8>(gc<u8>(0x80588F9F) + 1 * (v29)));
    }
    v33 = mem<u32>((char*)(gc<u8>(0x80588F90)) + v29);
    if ( v33 != -1 )
    {
      hwDisableIrq();
      PrivateIndex = GetPrivateIndex(v33);
      if ( PrivateIndex != -1 )
      {
        v35 = 104 * PrivateIndex;
        v36 = 0;
        v37 = 0;
        v38 = 0;
        v39 = 0;
        if ( mem<u8>(gc<u8>(0x80588F9D) + 1 * (104 * PrivateIndex)) == 1 )
        {
          v36 = (((u32)(a2 - ((613566757 * (u64)a2) >> 32)) >> 1) + ((613566757 * (u64)a2) >> 32)) & 0xFFFFFFF8;
          v39 = (((u32)(a3 + 13 - ((613566757 * (u64)(u32)(a3 + 13)) >> 32)) >> 1) + ((613566757 * (u64)(u32)(a3 + 13)) >> 32)) & 0xFFFFFFF8;
          v37 = (((u32)(a4 - ((613566757 * (u64)a4) >> 32)) >> 1) + ((613566757 * (u64)a4) >> 32)) & 0xFFFFFFF8;
          v38 = (((u32)(a5 + 13 - ((613566757 * (u64)(u32)(a5 + 13)) >> 32)) >> 1) + ((613566757 * (u64)(u32)(a5 + 13)) >> 32)) & 0xFFFFFFF8;
        }
        else if ( !mem<u8>(gc<u8>(0x80588F9D) + 1 * (104 * PrivateIndex)) )
        {
          v36 = 2 * a2;
          v39 = 2 * a3;
          v37 = 2 * a4;
          v38 = 2 * a5;
        }
        if ( v39 )
          hwFlushStream( P(mem<u32>((char*)(gc<u8>(0x80588F90)) + v35 + 20)), v36, v39, mem<u8>((gc<u8>(0x80588F90)) + 1 * (v35 + 14)), 0, 0);
        if ( v38 )
          hwFlushStream( P(mem<u32>((char*)(gc<u8>(0x80588F90)) + v35 + 20)), v37, v38, mem<u8>((gc<u8>(0x80588F90)) + 1 * (v35 + 14)), 0, 0);
        if ( mem<u8>(gc<u8>(0x80588F9D) + 1 * (v35)) == 1 )
        {
          mem<u8>((gc<u8>(0x80588F90)) + 1 * (v35 + 15)) = P(hibyte(mem<u32>(mem<u32>((char*)(gc<u8>(0x80588F90)) + v35 + 20))));
          if ( mem<u32>((char*)(gc<u8>(0x80588F90)) + v35 + 76) != -1 )
            hwSetStreamLoopPS(P(mem<u32>((char*)(gc<u8>(0x80588FDC)) + v35)), mem<u8>(gc<u8>(0x80588F9F) + 1 * (v35)));
        }
        v40 = mem<u32>((char*)(gc<u8>(0x80588F90)) + v35);
        if ( v40 != -1 )
          sndStreamARAMUpdate(v40, a2, a3, a4, a5);
      }
      hwEnableIrq();
    }
  }
  result = hwEnableIrq();
  return result;
}

// 80211484 CheckOutputMode
u8* CheckOutputMode(u8* a1, u8* a2) {
  if ( (mem<s32>(gc<u8>(0x805AC2D4)) & 1) != 0 )
  {
    *a1 = 64;
    *a2 = 0;
  }
  else if ( (mem<s32>(gc<u8>(0x805AC2D4)) & 2) == 0 )
  {
    *a2 = 0;
  }
  return a1;
}

// 802114B8 SetupVolume
u8* SetupVolume(u8* a1, char a2, char a3, char a4) {
  a1[89] = a2;
  a1[92] = a3;
  a1[93] = a4;
  return a1;
}

// 802114C8 SetupVolumeAndPan
u8* SetupVolumeAndPan(u8* a1, char a2, char a3, char a4, char a5, char a6) {
  a1[89] = a2;
  a1[92] = a5;
  a1[93] = a6;
  a1[94] = a3;
  a1[95] = a4;
  if ( (mem<s32>(gc<u8>(0x805AC2D4)) & 1) != 0 )
  {
    a3 = 64;
    a4 = 0;
  }
  else if ( (mem<s32>(gc<u8>(0x805AC2D4)) & 2) == 0 )
  {
    a4 = 0;
  }
  a1[90] = a3;
  a1[91] = a4;
  return a1;
}

// 8021150C streamOutputModeChanged
s32 streamOutputModeChanged() {
    u8* v0 = nullptr;
    u32 i = 0;
    char v2 = 0;

  hwDisableIrq();
  v0 = P((u8*)(gc<u8>(0x80588F90)));
  for ( i = 0; i < (u8)mem<u8>(gc<u8>(0x80587DF8)); ++i )
  {
    if ( v0[12] )
    {
      v2 = mem<s32>(gc<u8>(0x805AC2D4));
      v0[90] = v0[94];
      v0[91] = v0[95];
      if ( (v2 & 1) != 0 )
      {
        v0[90] = 64;
        v0[91] = 0;
      }
      else if ( (v2 & 2) == 0 )
      {
        v0[91] = 0;
      }
      if ( v0[12] != 3 )
        hwSetVolume( at<u32>(v0, 76), 0, v0[90] << 16, v0[91] << 16, (f32)(0.007874016f * (f32)((f64)(u32)(v0[89]))), (f32)(0.007874016f * (f32)((f64)(u32)(v0[92]))), (f32)(0.007874016f * (f32)((f64)(u32)(v0[93]))));
    }
    v0 += 104;
  }
  return hwEnableIrq();
}

// 8021163C sndStreamAllocEx
s32 sndStreamAllocEx(char a1, s32 a2, s32 a3, s32 a4, char a5, char a6, char a7, char a8, s32 a9, s32 a10, s32 a11, s32 a12, s32 a13, s32 a14) {
    s32 v22 = 0;
    u8* v23 = nullptr;
    s32 v24 = 0;
    s32 v25 = 0;
    char* v26 = nullptr;
    s32 v27 = 0;
    char* v28 = nullptr;
    s32 v29 = 0;
    char* v30 = nullptr;
    s32 v31 = 0;
    char* v32 = nullptr;
    s32 v33 = 0;
    char* v34 = nullptr;
    s32 v35 = 0;
    char* v36 = nullptr;
    s32 v37 = 0;
    char* v38 = nullptr;
    s32 v39 = 0;
    s32 v40 = 0;
    u8* v42 = nullptr;
    s32 v43 = 0;
    s32 v44 = 0;
    s32 v45 = 0;
    char* v46 = nullptr;
    s32 v47 = 0;
    char* v48 = nullptr;
    s32 v49 = 0;
    char* v50 = nullptr;
    s32 v51 = 0;
    char* v52 = nullptr;
    s32 v53 = 0;
    char* v54 = nullptr;
    s32 v55 = 0;
    char* v56 = nullptr;
    s32 v57 = 0;
    char* v58 = nullptr;
    s32 v59 = 0;
    char* v60 = nullptr;
    u32 v61 = 0;
    char* v62 = nullptr;
    char v63 = 0;
    char v64 = 0;
    char* v65 = nullptr;
    char v66 = 0;
    char v67 = 0;
    char* v68 = nullptr;
    bool v69 = 0;
    char* v70 = nullptr;
    u8 inited = 0;
  hwDisableIrq();
  v22 = 0;
  v23 = P(P(gc<u8>(0x80588F90)));
  v24 = 8;
  do
  {
    if ( !v23[12] )
      break;
    v25 = (u8)v23[116];
    ++v22;
    v26 = P(v23 + 104);
    if ( !v25 )
      break;
    v27 = (u8)v26[116];
    ++v22;
    v28 = P(v26 + 104);
    if ( !v27 )
      break;
    v29 = (u8)v28[116];
    ++v22;
    v30 = P(v28 + 104);
    if ( !v29 )
      break;
    v31 = (u8)v30[116];
    ++v22;
    v32 = P(v30 + 104);
    if ( !v31 )
      break;
    v33 = (u8)v32[116];
    ++v22;
    v34 = P(v32 + 104);
    if ( !v33 )
      break;
    v35 = (u8)v34[116];
    ++v22;
    v36 = P(v34 + 104);
    if ( !v35 )
      break;
    v37 = (u8)v36[116];
    ++v22;
    v38 = P(v36 + 104);
    if ( !v37 )
      break;
    v23 = P(v38 + 104);
    ++v22;
    --v24;
  }
  while ( v24 );
  if ( v22 == 64 )
  {
    v40 = -1;
  }
  else
  {
    v39 = mem<s32>(gc<u8>(0x805AC2F0));
    do
    {
      v40 = v39;
      if ( v39++ == -1 )
        v40 = v39++;
      v42 = P(P(gc<u8>(0x80588F90)));
      v43 = 0;
      v44 = 8;
      do
      {
        if ( v42[12] && v40 == at<u32>(v42, 4) )
          break;
        v45 = (u8)v42[116];
        ++v43;
        v46 = P(v42 + 104);
        if ( v45 )
        {
          if ( v40 == mem<u32>(reinterpret_cast<u8*>(v46) + 4) )
            break;
        }
        v47 = (u8)v46[116];
        ++v43;
        v48 = P(v46 + 104);
        if ( v47 )
        {
          if ( v40 == mem<u32>(reinterpret_cast<u8*>(v48) + 4) )
            break;
        }
        v49 = (u8)v48[116];
        ++v43;
        v50 = P(v48 + 104);
        if ( v49 )
        {
          if ( v40 == mem<u32>(reinterpret_cast<u8*>(v50) + 4) )
            break;
        }
        v51 = (u8)v50[116];
        ++v43;
        v52 = P(v50 + 104);
        if ( v51 )
        {
          if ( v40 == mem<u32>(reinterpret_cast<u8*>(v52) + 4) )
            break;
        }
        v53 = (u8)v52[116];
        ++v43;
        v54 = P(v52 + 104);
        if ( v53 )
        {
          if ( v40 == mem<u32>(reinterpret_cast<u8*>(v54) + 4) )
            break;
        }
        v55 = (u8)v54[116];
        ++v43;
        v56 = P(v54 + 104);
        if ( v55 )
        {
          if ( v40 == mem<u32>(reinterpret_cast<u8*>(v56) + 4) )
            break;
        }
        v57 = (u8)v56[116];
        ++v43;
        v58 = P(v56 + 104);
        if ( v57 )
        {
          if ( v40 == mem<u32>(reinterpret_cast<u8*>(v58) + 4) )
            break;
        }
        v42 = P(v58 + 104);
        ++v43;
        --v44;
      }
      while ( v44 );
    }
    while ( v43 != 64 );
    v59 = 104 * v22;
    mem<s32>(gc<u8>(0x805AC2F0)) = P(v39);
    v60 = P((char*)(gc<u8>(0x80588F90)) + 104 * v22);
    mem<u32>(reinterpret_cast<u8*>(v60) + 4) = P(v40);
    mem<u32>(reinterpret_cast<u8*>(v60) + 8) = P(a11);
    v61 = sndStreamAllocLength(a3, a11);
    v62 = P((char*)(gc<u8>(0x80588F90)) + v59);
    mem<u32>(reinterpret_cast<u8*>(v62) + 20) = P(a2);
    mem<u32>(reinterpret_cast<u8*>(v62) + 24) = P(a3);
    mem<u32>(reinterpret_cast<u8*>(v62) + 28) = P(v61);
    mem<u32>(reinterpret_cast<u8*>(v62) + 16) = P(a12);
    mem<u32>(reinterpret_cast<u8*>(v62) + 76) = -1;
    if ( (a11 & 1) != 0 )
    {
      if ( a14 )
      {
        mem<u16>(reinterpret_cast<u8*>(v62) + 44) = P(mem<u16>(a14));
        mem<u16>(reinterpret_cast<u8*>(v62) + 46) = P(mem<u16>(a14 + 2));
        mem<u16>(reinterpret_cast<u8*>(v62) + 48) = P(mem<u16>(a14 + 4));
        mem<u16>(reinterpret_cast<u8*>(v62) + 50) = P(mem<u16>(a14 + 6));
        mem<u16>(reinterpret_cast<u8*>(v62) + 52) = P(mem<u16>(a14 + 8));
        mem<u16>(reinterpret_cast<u8*>(v62) + 54) = P(mem<u16>(a14 + 10));
        mem<u16>(reinterpret_cast<u8*>(v62) + 56) = P(mem<u16>(a14 + 12));
        mem<u16>(reinterpret_cast<u8*>(v62) + 58) = P(mem<u16>(a14 + 14));
        mem<u16>(reinterpret_cast<u8*>(v62) + 60) = P(mem<u16>(a14 + 16));
        mem<u16>(reinterpret_cast<u8*>(v62) + 62) = P(mem<u16>(a14 + 18));
        mem<u16>(reinterpret_cast<u8*>(v62) + 64) = P(mem<u16>(a14 + 20));
        mem<u16>(reinterpret_cast<u8*>(v62) + 66) = P(mem<u16>(a14 + 22));
        mem<u16>(reinterpret_cast<u8*>(v62) + 68) = P(mem<u16>(a14 + 24));
        mem<u16>(reinterpret_cast<u8*>(v62) + 70) = P(mem<u16>(a14 + 26));
        mem<u16>(reinterpret_cast<u8*>(v62) + 72) = P(mem<u16>(a14 + 28));
        mem<u16>(reinterpret_cast<u8*>(v62) + 74) = P(mem<u16>(a14 + 30));
        mem<u16>(reinterpret_cast<u8*>(v62) + 36) = 8;
      }
      mem<u8>((gc<u8>(0x80588F90)) + 1 * (v59 + 13)) = 1;
    }
    else
    {
      v62[13] = 0;
    }
    v63 = mem<s32>(gc<u8>(0x805AC2D4));
    v64 = a7;
    v65 = P((char*)(gc<u8>(0x80588F90)) + v59);
    v66 = a6;
    mem<u32>(reinterpret_cast<u8*>(v65) + 84) = P(a4);
    v65[96] = a10;
    v65[88] = a1;
    v65[89] = a5;
    v65[92] = a8;
    v65[93] = a9;
    v65[94] = a6;
    v65[95] = a7;
    if ( (v63 & 1) != 0 )
    {
      v66 = 64;
      v64 = 0;
    }
    else if ( (v63 & 2) == 0 )
    {
      v64 = 0;
    }
    v67 = mem<u8>(gc<u8>(0x805AC2F4));
    v68 = P((char*)(gc<u8>(0x80588F90)) + v59);
    v69 = mem<u8>(gc<u8>(0x805AC2F4)) == 0;
    v68[90] = v66;
    v68[91] = v64;
    v68[97] = v67;
    if ( v69 )
    {
      mem<u16>(reinterpret_cast<u8*>(v68) + 100) = 0;
      mem<u16>(reinterpret_cast<u8*>(v68) + 98) = 0;
    }
    else
    {
      hwLowPassFrqToCoef(mem<s32>(gc<u8>(0x805AC2F8)), P((char*)(gc<u8>(0x80588FF2)) + v59), P((char*)(gc<u8>(0x80588FF4)) + v59));
    }
    v70 = P((char*)(gc<u8>(0x80588F90)) + v59);
    mem<u32>(reinterpret_cast<u8*>(v70) + 80) = P(a13);
    mem<u32>(v70) = -1;
    v70[12] = 3;
    inited = hwInitStream(v61);
    mem<u8>((gc<u8>(0x80588F90)) + 1 * (v59 + 14)) = P(inited);
    if ( inited == 255 )
    {
      v40 = -1;
    }
    else if ( (a11 & 0x10000) == 0 && !sndStreamActivate(v40) )
    {
      v40 = -1;
    }
    if ( v40 == -1 )
      mem<u8>(gc<u8>(0x80588F9C) + 1 * (v59)) = 0;
  }
  hwEnableIrq();
  return v40;
}

// 80211ADC sndStreamAllocLength
u32 sndStreamAllocLength(s32 a1, char a2) {
    s32 v2 = 0;

  if ( (a2 & 1) != 0 )
    v2 = ((((u32)(a1 + 13 - ((613566757 * (u64)(u32)(a1 + 13)) >> 32)) >> 1) + ((613566757 * (u64)(u32)(a1 + 13)) >> 32)) & 0xFFFFFFF8) + 31;
  else
    v2 = 2 * a1 + 31;
  return v2 & 0xFFFFFFE0;
}

// 80211B20 sndStreamADPCMParameter
s32 sndStreamADPCMParameter(s32 a1, u16* a2) {
    u8* v4 = nullptr;
    s32 v5 = 0;
    u8* v6 = nullptr;
    s32 v7 = 0;
    s32 v8 = 0;
    char* v9 = nullptr;
    s32 v10 = 0;
    char* v11 = nullptr;
    s32 v12 = 0;
    char* v13 = nullptr;
    s32 v14 = 0;
    char* v15 = nullptr;
    s32 v16 = 0;
    char* v17 = nullptr;
    s32 v18 = 0;
    char* v19 = nullptr;
    s32 v20 = 0;
    char* v21 = nullptr;
    s32 v22 = 0;
    u16* v23 = nullptr;
    u16* v24 = nullptr;
    s32 v25 = 0;
    u8* v26 = nullptr;
    s32 v27 = 0;
    s32 v28 = 0;
    s32 v29 = 0;
    char* v30 = nullptr;
    s32 v31 = 0;
    char* v32 = nullptr;
    s32 v33 = 0;
    char* v34 = nullptr;
    s32 v35 = 0;
    char* v36 = nullptr;
    s32 v37 = 0;
    char* v38 = nullptr;
    s32 v39 = 0;
    char* v40 = nullptr;
    s32 v41 = 0;
    char* v42 = nullptr;
    u16* v43 = nullptr;
    u16* v44 = nullptr;
    s32 v45 = 0;
    s32 v46 = 0;
    s32 v47 = 0;
    s32 v48 = 0;
    char* v49 = nullptr;
    s32 v50 = 0;
    char* v51 = nullptr;
    s32 v52 = 0;
    char* v53 = nullptr;
    s32 v54 = 0;
    char* v55 = nullptr;
    s32 v56 = 0;
    char* v57 = nullptr;
    s32 v58 = 0;
    char* v59 = nullptr;
    s32 v60 = 0;
    char* v61 = nullptr;
    u16* v62 = nullptr;
    u16* v63 = nullptr;
    s32 v64 = 0;
    s32 PrivateIndex = 0;
    u16* v66 = nullptr;
    u16* v67 = nullptr;
    s32 v68 = 0;
    s32 result = 0;
  hwDisableIrq();
  v4 = P(P(gc<u8>(0x80588F90)));
  v5 = 0;
  v6 = P(P(gc<u8>(0x80588F90)));
  v7 = 8;
  while ( !v6[12] || a1 != at<u32>(v6, 4) )
  {
    v8 = (u8)v6[116];
    ++v5;
    v9 = P(v6 + 104);
    if ( v8 )
    {
      if ( a1 == mem<u32>(reinterpret_cast<u8*>(v9) + 4) )
        break;
    }
    v10 = (u8)v9[116];
    ++v5;
    v11 = P(v9 + 104);
    if ( v10 )
    {
      if ( a1 == mem<u32>(reinterpret_cast<u8*>(v11) + 4) )
        break;
    }
    v12 = (u8)v11[116];
    ++v5;
    v13 = P(v11 + 104);
    if ( v12 )
    {
      if ( a1 == mem<u32>(reinterpret_cast<u8*>(v13) + 4) )
        break;
    }
    v14 = (u8)v13[116];
    ++v5;
    v15 = P(v13 + 104);
    if ( v14 )
    {
      if ( a1 == mem<u32>(reinterpret_cast<u8*>(v15) + 4) )
        break;
    }
    v16 = (u8)v15[116];
    ++v5;
    v17 = P(v15 + 104);
    if ( v16 )
    {
      if ( a1 == mem<u32>(reinterpret_cast<u8*>(v17) + 4) )
        break;
    }
    v18 = (u8)v17[116];
    ++v5;
    v19 = P(v17 + 104);
    if ( v18 )
    {
      if ( a1 == mem<u32>(reinterpret_cast<u8*>(v19) + 4) )
        break;
    }
    v20 = (u8)v19[116];
    ++v5;
    v21 = P(v19 + 104);
    if ( v20 )
    {
      if ( a1 == mem<u32>(reinterpret_cast<u8*>(v21) + 4) )
        break;
    }
    v6 = P(v21 + 104);
    ++v5;
    if ( !--v7 )
    {
      v5 = -1;
      break;
    }
  }
  if ( v5 != -1 )
  {
    v22 = 104 * v5;
    v23 = P((u16*)((char*)(gc<u8>(0x80588FBC)) + v22));
    mem<u16>(v23) = P(mem<u16>(a2));
    v24 = P((u16*)((char*)(gc<u8>(0x80588FBE)) + v22));
    mem<u16>(v24) = P(mem<u16>(a2 + (1)));
    mem<u16>(v23 + (2)) = P(mem<u16>(a2 + (2)));
    mem<u16>(v24 + (2)) = P(mem<u16>(a2 + (3)));
    mem<u16>(v23 + (4)) = P(mem<u16>(a2 + (4)));
    mem<u16>(v24 + (4)) = P(mem<u16>(a2 + (5)));
    mem<u16>(v23 + (6)) = P(mem<u16>(a2 + (6)));
    mem<u16>(v24 + (6)) = P(mem<u16>(a2 + (7)));
    mem<u16>(v23 + (8)) = P(mem<u16>(a2 + (8)));
    mem<u16>(v24 + (8)) = P(mem<u16>(a2 + (9)));
    mem<u16>(v23 + (10)) = P(mem<u16>(a2 + (10)));
    mem<u16>(v24 + (10)) = P(mem<u16>(a2 + (11)));
    mem<u16>(v23 + (12)) = P(mem<u16>(a2 + (12)));
    mem<u16>(v24 + (12)) = P(mem<u16>(a2 + (13)));
    mem<u16>(v23 + (14)) = P(mem<u16>(a2 + (14)));
    mem<u16>(v24 + (14)) = P(mem<u16>(a2 + (15)));
    mem<u16>((char*)(gc<u8>(0x80588FB4)) + v22) = 8;
    v25 = mem<u32>((char*)(gc<u8>(0x80588F90)) + v22);
    if ( v25 != -1 )
    {
      hwDisableIrq();
      v26 = P(P(gc<u8>(0x80588F90)));
      v27 = 0;
      v28 = 8;
      while ( !v26[12] || v25 != at<u32>(v26, 4) )
      {
        v29 = (u8)v26[116];
        ++v27;
        v30 = P(v26 + 104);
        if ( v29 )
        {
          if ( v25 == mem<u32>(reinterpret_cast<u8*>(v30) + 4) )
            break;
        }
        v31 = (u8)v30[116];
        ++v27;
        v32 = P(v30 + 104);
        if ( v31 )
        {
          if ( v25 == mem<u32>(reinterpret_cast<u8*>(v32) + 4) )
            break;
        }
        v33 = (u8)v32[116];
        ++v27;
        v34 = P(v32 + 104);
        if ( v33 )
        {
          if ( v25 == mem<u32>(reinterpret_cast<u8*>(v34) + 4) )
            break;
        }
        v35 = (u8)v34[116];
        ++v27;
        v36 = P(v34 + 104);
        if ( v35 )
        {
          if ( v25 == mem<u32>(reinterpret_cast<u8*>(v36) + 4) )
            break;
        }
        v37 = (u8)v36[116];
        ++v27;
        v38 = P(v36 + 104);
        if ( v37 )
        {
          if ( v25 == mem<u32>(reinterpret_cast<u8*>(v38) + 4) )
            break;
        }
        v39 = (u8)v38[116];
        ++v27;
        v40 = P(v38 + 104);
        if ( v39 )
        {
          if ( v25 == mem<u32>(reinterpret_cast<u8*>(v40) + 4) )
            break;
        }
        v41 = (u8)v40[116];
        ++v27;
        v42 = P(v40 + 104);
        if ( v41 )
        {
          if ( v25 == mem<u32>(reinterpret_cast<u8*>(v42) + 4) )
            break;
        }
        v26 = P(v42 + 104);
        ++v27;
        if ( !--v28 )
        {
          v27 = -1;
          break;
        }
      }
      if ( v27 != -1 )
      {
        v43 = P((u16*)((char*)(gc<u8>(0x80588FBC)) + 104 * v27));
        mem<u16>(v43) = P(mem<u16>(a2));
        v44 = P((u16*)((char*)(gc<u8>(0x80588FBE)) + 104 * v27));
        mem<u16>(v44) = P(mem<u16>(a2 + (1)));
        mem<u16>(v43 + (2)) = P(mem<u16>(a2 + (2)));
        mem<u16>(v44 + (2)) = P(mem<u16>(a2 + (3)));
        mem<u16>(v43 + (4)) = P(mem<u16>(a2 + (4)));
        mem<u16>(v44 + (4)) = P(mem<u16>(a2 + (5)));
        mem<u16>(v43 + (6)) = P(mem<u16>(a2 + (6)));
        mem<u16>(v44 + (6)) = P(mem<u16>(a2 + (7)));
        mem<u16>(v43 + (8)) = P(mem<u16>(a2 + (8)));
        mem<u16>(v44 + (8)) = P(mem<u16>(a2 + (9)));
        mem<u16>(v43 + (10)) = P(mem<u16>(a2 + (10)));
        mem<u16>(v44 + (10)) = P(mem<u16>(a2 + (11)));
        mem<u16>(v43 + (12)) = P(mem<u16>(a2 + (12)));
        mem<u16>(v44 + (12)) = P(mem<u16>(a2 + (13)));
        mem<u16>(v43 + (14)) = P(mem<u16>(a2 + (14)));
        mem<u16>(v44 + (14)) = P(mem<u16>(a2 + (15)));
        mem<u16>((gc<u8>(0x80588FB4)) + 2 * (52 * v27)) = 8;
        v45 = mem<u32>((gc<u8>(0x80588F90)) + 4 * (26 * v27));
        if ( v45 != -1 )
        {
          hwDisableIrq();
          v46 = 0;
          v47 = 8;
          while ( !v4[12] || v45 != at<u32>(v4, 4) )
          {
            v48 = (u8)v4[116];
            ++v46;
            v49 = P(v4 + 104);
            if ( v48 )
            {
              if ( v45 == mem<u32>(reinterpret_cast<u8*>(v49) + 4) )
                break;
            }
            v50 = (u8)v49[116];
            ++v46;
            v51 = P(v49 + 104);
            if ( v50 )
            {
              if ( v45 == mem<u32>(reinterpret_cast<u8*>(v51) + 4) )
                break;
            }
            v52 = (u8)v51[116];
            ++v46;
            v53 = P(v51 + 104);
            if ( v52 )
            {
              if ( v45 == mem<u32>(reinterpret_cast<u8*>(v53) + 4) )
                break;
            }
            v54 = (u8)v53[116];
            ++v46;
            v55 = P(v53 + 104);
            if ( v54 )
            {
              if ( v45 == mem<u32>(reinterpret_cast<u8*>(v55) + 4) )
                break;
            }
            v56 = (u8)v55[116];
            ++v46;
            v57 = P(v55 + 104);
            if ( v56 )
            {
              if ( v45 == mem<u32>(reinterpret_cast<u8*>(v57) + 4) )
                break;
            }
            v58 = (u8)v57[116];
            ++v46;
            v59 = P(v57 + 104);
            if ( v58 )
            {
              if ( v45 == mem<u32>(reinterpret_cast<u8*>(v59) + 4) )
                break;
            }
            v60 = (u8)v59[116];
            ++v46;
            v61 = P(v59 + 104);
            if ( v60 )
            {
              if ( v45 == mem<u32>(reinterpret_cast<u8*>(v61) + 4) )
                break;
            }
            v4 = P(v61 + 104);
            ++v46;
            if ( !--v47 )
            {
              v46 = -1;
              break;
            }
          }
          if ( v46 != -1 )
          {
            v62 = P((u16*)((char*)(gc<u8>(0x80588FBC)) + 104 * v46));
            mem<u16>(v62) = P(mem<u16>(a2));
            v63 = P((u16*)((char*)(gc<u8>(0x80588FBE)) + 104 * v46));
            mem<u16>(v63) = P(mem<u16>(a2 + (1)));
            mem<u16>(v62 + (2)) = P(mem<u16>(a2 + (2)));
            mem<u16>(v63 + (2)) = P(mem<u16>(a2 + (3)));
            mem<u16>(v62 + (4)) = P(mem<u16>(a2 + (4)));
            mem<u16>(v63 + (4)) = P(mem<u16>(a2 + (5)));
            mem<u16>(v62 + (6)) = P(mem<u16>(a2 + (6)));
            mem<u16>(v63 + (6)) = P(mem<u16>(a2 + (7)));
            mem<u16>(v62 + (8)) = P(mem<u16>(a2 + (8)));
            mem<u16>(v63 + (8)) = P(mem<u16>(a2 + (9)));
            mem<u16>(v62 + (10)) = P(mem<u16>(a2 + (10)));
            mem<u16>(v63 + (10)) = P(mem<u16>(a2 + (11)));
            mem<u16>(v62 + (12)) = P(mem<u16>(a2 + (12)));
            mem<u16>(v63 + (12)) = P(mem<u16>(a2 + (13)));
            mem<u16>(v62 + (14)) = P(mem<u16>(a2 + (14)));
            mem<u16>(v63 + (14)) = P(mem<u16>(a2 + (15)));
            mem<u16>((gc<u8>(0x80588FB4)) + 2 * (52 * v46)) = 8;
            v64 = mem<u32>((gc<u8>(0x80588F90)) + 4 * (26 * v46));
            if ( v64 != -1 )
            {
              hwDisableIrq();
              PrivateIndex = GetPrivateIndex(v64);
              if ( PrivateIndex != -1 )
              {
                v66 = P((u16*)((char*)(gc<u8>(0x80588FBC)) + 104 * PrivateIndex));
                mem<u16>(v66) = P(mem<u16>(a2));
                v67 = P((u16*)((char*)(gc<u8>(0x80588FBE)) + 104 * PrivateIndex));
                mem<u16>(v67) = P(mem<u16>(a2 + (1)));
                mem<u16>(v66 + (2)) = P(mem<u16>(a2 + (2)));
                mem<u16>(v67 + (2)) = P(mem<u16>(a2 + (3)));
                mem<u16>(v66 + (4)) = P(mem<u16>(a2 + (4)));
                mem<u16>(v67 + (4)) = P(mem<u16>(a2 + (5)));
                mem<u16>(v66 + (6)) = P(mem<u16>(a2 + (6)));
                mem<u16>(v67 + (6)) = P(mem<u16>(a2 + (7)));
                mem<u16>(v66 + (8)) = P(mem<u16>(a2 + (8)));
                mem<u16>(v67 + (8)) = P(mem<u16>(a2 + (9)));
                mem<u16>(v66 + (10)) = P(mem<u16>(a2 + (10)));
                mem<u16>(v67 + (10)) = P(mem<u16>(a2 + (11)));
                mem<u16>(v66 + (12)) = P(mem<u16>(a2 + (12)));
                mem<u16>(v67 + (12)) = P(mem<u16>(a2 + (13)));
                mem<u16>(v66 + (14)) = P(mem<u16>(a2 + (14)));
                mem<u16>(v67 + (14)) = P(mem<u16>(a2 + (15)));
                mem<u16>((gc<u8>(0x80588FB4)) + 2 * (52 * PrivateIndex)) = 8;
                v68 = mem<u32>((gc<u8>(0x80588F90)) + 4 * (26 * PrivateIndex));
                if ( v68 != -1 )
                  sndStreamADPCMParameter(v68, P(a2));
              }
              hwEnableIrq();
            }
          }
          hwEnableIrq();
        }
      }
      hwEnableIrq();
    }
  }
  result = hwEnableIrq();
  return result;
}

// 8021221C sndStreamMixParameterEx
s32 sndStreamMixParameterEx(s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6) {
    BeFrame frame_(80);  // original stack layout
    auto v71 = frame_.ref<char>(8);
    auto v72 = frame_.array<u8>(9);
    auto v73 = frame_.ref<s64>(16);
    auto v74 = frame_.ref<s64>(24);
    auto v75 = frame_.ref<s64>(32);
    u8* v12 = nullptr;
    s32 v13 = 0;
    u8* v14 = nullptr;
    s32 v15 = 0;
    s32 v16 = 0;
    char* v17 = nullptr;
    s32 v18 = 0;
    char* v19 = nullptr;
    s32 v20 = 0;
    char* v21 = nullptr;
    s32 v22 = 0;
    char* v23 = nullptr;
    s32 v24 = 0;
    char* v25 = nullptr;
    s32 v26 = 0;
    char* v27 = nullptr;
    s32 v28 = 0;
    char* v29 = nullptr;
    s32 v30 = 0;
    char v31 = 0;
    char v32 = 0;
    char* v33 = nullptr;
    char v34 = 0;
    u8* v35 = nullptr;
    u8* v36 = nullptr;
    char* v37 = nullptr;
    u32 v38 = 0;
    u32 v39 = 0;
    s32 v40 = 0;
    u32 v41 = 0;
    s32 v42 = 0;
    s32 v43 = 0;
    s32 v44 = 0;
    s32 v45 = 0;
    char* v46 = nullptr;
    s32 v47 = 0;
    char* v48 = nullptr;
    s32 v49 = 0;
    char* v50 = nullptr;
    s32 v51 = 0;
    char* v52 = nullptr;
    s32 v53 = 0;
    char* v54 = nullptr;
    s32 v55 = 0;
    char* v56 = nullptr;
    s32 v57 = 0;
    char* v58 = nullptr;
    s32 v59 = 0;
    char* v60 = nullptr;
    char v61 = 0;
    u32 v62 = 0;
    u32 v63 = 0;
    s32 v64 = 0;
    u32 v65 = 0;
    s32 v66 = 0;
    s32 PrivateIndex = 0;
    s32 v68 = 0;
    u32 v69 = 0;
    s32 result = 0;
  hwDisableIrq();
  v12 = P(P(gc<u8>(0x80588F90)));
  v13 = 0;
  v14 = P(P(gc<u8>(0x80588F90)));
  v15 = 8;
  while ( !v14[12] || a1 != at<u32>(v14, 4) )
  {
    v16 = (u8)v14[116];
    ++v13;
    v17 = P(v14 + 104);
    if ( v16 )
    {
      if ( a1 == mem<u32>(reinterpret_cast<u8*>(v17) + 4) )
        break;
    }
    v18 = (u8)v17[116];
    ++v13;
    v19 = P(v17 + 104);
    if ( v18 )
    {
      if ( a1 == mem<u32>(reinterpret_cast<u8*>(v19) + 4) )
        break;
    }
    v20 = (u8)v19[116];
    ++v13;
    v21 = P(v19 + 104);
    if ( v20 )
    {
      if ( a1 == mem<u32>(reinterpret_cast<u8*>(v21) + 4) )
        break;
    }
    v22 = (u8)v21[116];
    ++v13;
    v23 = P(v21 + 104);
    if ( v22 )
    {
      if ( a1 == mem<u32>(reinterpret_cast<u8*>(v23) + 4) )
        break;
    }
    v24 = (u8)v23[116];
    ++v13;
    v25 = P(v23 + 104);
    if ( v24 )
    {
      if ( a1 == mem<u32>(reinterpret_cast<u8*>(v25) + 4) )
        break;
    }
    v26 = (u8)v25[116];
    ++v13;
    v27 = P(v25 + 104);
    if ( v26 )
    {
      if ( a1 == mem<u32>(reinterpret_cast<u8*>(v27) + 4) )
        break;
    }
    v28 = (u8)v27[116];
    ++v13;
    v29 = P(v27 + 104);
    if ( v28 )
    {
      if ( a1 == mem<u32>(reinterpret_cast<u8*>(v29) + 4) )
        break;
    }
    v14 = P(v29 + 104);
    ++v13;
    if ( !--v15 )
    {
      v13 = -1;
      break;
    }
  }
  if ( v13 != -1 )
  {
    v30 = 104 * v13;
    v31 = mem<s32>(gc<u8>(0x805AC2D4));
    v32 = a4;
    v33 = P((char*)(gc<u8>(0x80588F90)) + 104 * v13);
    v33[89] = a2;
    v33[92] = a5;
    v34 = a3;
    v35 = P(P(gc<u8>(0x80588FEA) + 1 * (104 * v13 + 3)));
    v33[93] = a6;
    v33[94] = a3;
    v33[95] = a4;
    v36 = P((u8*)(gc<u8>(0x80588FE9)) + 104 * v13);
    if ( (v31 & 1) != 0 )
    {
      v34 = 64;
      v32 = 0;
    }
    else if ( (v31 & 2) == 0 )
    {
      v32 = 0;
    }
    v37 = P((char*)(gc<u8>(0x80588F90)) + v30);
    v37[90] = v34;
    v37[91] = v32;
    if ( mem<u8>(gc<u8>(0x80588F9C) + 1 * (104 * v13)) == 2 )
    {
      v38 = mem<u8>(gc<u8>(0x80588FEA) + 1 * (104 * v13 + 2));
      v39 = *v35;
      v73 = *v36 | 0x4330000000000000LL;
      v40 = mem<u8>(gc<u8>(0x80588FEA) + 1 * (v30));
      v74 = v38 | 0x4330000000000000LL;
      v41 = mem<u8>(gc<u8>(0x80588FEA) + 1 * (v30 + 1)) << 16;
      v75 = v39 | 0x4330000000000000LL;
      hwSetVolume( P(mem<u32>((char*)(gc<u8>(0x80588F90)) + v30 + 76)), 0, v40 << 16, v41, (f32)(0.007874016f * (f32)((f64)(u32)(*v36))), (f32)(0.007874016f * (f32)((f64)(u32)(v38))), (f32)(0.007874016f * (f32)((f64)(u32)(v39))));
    }
    v42 = mem<u32>((char*)(gc<u8>(0x80588F90)) + v30);
    if ( v42 != -1 )
    {
      hwDisableIrq();
      v43 = 0;
      v44 = 8;
      while ( !v12[12] || v42 != at<u32>(v12, 4) )
      {
        v45 = (u8)v12[116];
        ++v43;
        v46 = P(v12 + 104);
        if ( v45 )
        {
          if ( v42 == mem<u32>(reinterpret_cast<u8*>(v46) + 4) )
            break;
        }
        v47 = (u8)v46[116];
        ++v43;
        v48 = P(v46 + 104);
        if ( v47 )
        {
          if ( v42 == mem<u32>(reinterpret_cast<u8*>(v48) + 4) )
            break;
        }
        v49 = (u8)v48[116];
        ++v43;
        v50 = P(v48 + 104);
        if ( v49 )
        {
          if ( v42 == mem<u32>(reinterpret_cast<u8*>(v50) + 4) )
            break;
        }
        v51 = (u8)v50[116];
        ++v43;
        v52 = P(v50 + 104);
        if ( v51 )
        {
          if ( v42 == mem<u32>(reinterpret_cast<u8*>(v52) + 4) )
            break;
        }
        v53 = (u8)v52[116];
        ++v43;
        v54 = P(v52 + 104);
        if ( v53 )
        {
          if ( v42 == mem<u32>(reinterpret_cast<u8*>(v54) + 4) )
            break;
        }
        v55 = (u8)v54[116];
        ++v43;
        v56 = P(v54 + 104);
        if ( v55 )
        {
          if ( v42 == mem<u32>(reinterpret_cast<u8*>(v56) + 4) )
            break;
        }
        v57 = (u8)v56[116];
        ++v43;
        v58 = P(v56 + 104);
        if ( v57 )
        {
          if ( v42 == mem<u32>(reinterpret_cast<u8*>(v58) + 4) )
            break;
        }
        v12 = P(v58 + 104);
        ++v43;
        if ( !--v44 )
        {
          v43 = -1;
          break;
        }
      }
      if ( v43 != -1 )
      {
        v59 = 104 * v43;
        v71 = a4;
        v60 = P((char*)(gc<u8>(0x80588F90)) + 104 * v43);
        v72[0] = a3;
        SetupVolume(P(v60), a2, a5, a6);
        v60[94] = a3;
        v60[95] = a4;
        CheckOutputMode(P(v72), P((frame_ + 8)));
        v61 = v71;
        v60[90] = v72[0];
        v60[91] = v61;
        if ( mem<u8>(gc<u8>(0x80588F9C) + 1 * (v59)) == 2 )
        {
          v62 = (u8)v60[92];
          v63 = (u8)v60[93];
          v75 = (u8)v60[89] | 0x4330000000000000LL;
          v64 = (u8)v60[90];
          v74 = v62 | 0x4330000000000000LL;
          v65 = (u8)v60[91] << 16;
          v73 = v63 | 0x4330000000000000LL;
          hwSetVolume( P(mem<u32>(reinterpret_cast<u8*>(v60) + 76)), 0, v64 << 16, v65, (f32)(0.007874016f * (f32)((f64)(u32)((u8)v60[89]))), (f32)(0.007874016f * (f32)((f64)(u32)(v62))), (f32)(0.007874016f * (f32)((f64)(u32)(v63))));
        }
        v66 = mem<u32>(v60);
        if ( v66 != -1 )
        {
          hwDisableIrq();
          PrivateIndex = GetPrivateIndex(v66);
          if ( PrivateIndex != -1 )
          {
            v68 = 104 * PrivateIndex;
            v69 = P((char*)(gc<u8>(0x80588F90)) + 104 * PrivateIndex);
            SetupVolumeAndPan(P(v69), a2, a3, a4, a5, a6);
            if ( mem<u8>(gc<u8>(0x80588F9C) + 1 * (v68)) == 2 )
              SetHWMix((s32)v69);
            if ( mem<u32>(v69) != -1 )
              sndStreamMixParameterEx(mem<u32>(v69), a2, a3, a4, a5, a6);
          }
          hwEnableIrq();
        }
      }
      hwEnableIrq();
    }
  }
  result = hwEnableIrq();
  return result;
}

// 80212784 sndStreamFrq
s32 sndStreamFrq(s32 a1, s32 a2) {
    u8* v4 = nullptr;
    s32 v5 = 0;
    u8* v6 = nullptr;
    s32 v7 = 0;
    s32 v8 = 0;
    char* v9 = nullptr;
    s32 v10 = 0;
    char* v11 = nullptr;
    s32 v12 = 0;
    char* v13 = nullptr;
    s32 v14 = 0;
    char* v15 = nullptr;
    s32 v16 = 0;
    char* v17 = nullptr;
    s32 v18 = 0;
    char* v19 = nullptr;
    s32 v20 = 0;
    char* v21 = nullptr;
    s32 v22 = 0;
    s32 v23 = 0;
    u8* v24 = nullptr;
    s32 v25 = 0;
    s32 v26 = 0;
    s32 v27 = 0;
    char* v28 = nullptr;
    s32 v29 = 0;
    char* v30 = nullptr;
    s32 v31 = 0;
    char* v32 = nullptr;
    s32 v33 = 0;
    char* v34 = nullptr;
    s32 v35 = 0;
    char* v36 = nullptr;
    s32 v37 = 0;
    char* v38 = nullptr;
    s32 v39 = 0;
    char* v40 = nullptr;
    s32 v41 = 0;
    s32 v42 = 0;
    s32 v43 = 0;
    s32 v44 = 0;
    s32 v45 = 0;
    char* v46 = nullptr;
    s32 v47 = 0;
    char* v48 = nullptr;
    s32 v49 = 0;
    char* v50 = nullptr;
    s32 v51 = 0;
    char* v52 = nullptr;
    s32 v53 = 0;
    char* v54 = nullptr;
    s32 v55 = 0;
    char* v56 = nullptr;
    s32 v57 = 0;
    char* v58 = nullptr;
    s32 v59 = 0;
    s32 v60 = 0;
    s32 PrivateIndex = 0;
    s32 v62 = 0;
    s32 v63 = 0;
    s32 result = 0;
  hwDisableIrq();
  v4 = P(P(gc<u8>(0x80588F90)));
  v5 = 0;
  v6 = P(P(gc<u8>(0x80588F90)));
  v7 = 8;
  while ( !v6[12] || a1 != at<u32>(v6, 4) )
  {
    v8 = (u8)v6[116];
    ++v5;
    v9 = P(v6 + 104);
    if ( v8 )
    {
      if ( a1 == mem<u32>(reinterpret_cast<u8*>(v9) + 4) )
        break;
    }
    v10 = (u8)v9[116];
    ++v5;
    v11 = P(v9 + 104);
    if ( v10 )
    {
      if ( a1 == mem<u32>(reinterpret_cast<u8*>(v11) + 4) )
        break;
    }
    v12 = (u8)v11[116];
    ++v5;
    v13 = P(v11 + 104);
    if ( v12 )
    {
      if ( a1 == mem<u32>(reinterpret_cast<u8*>(v13) + 4) )
        break;
    }
    v14 = (u8)v13[116];
    ++v5;
    v15 = P(v13 + 104);
    if ( v14 )
    {
      if ( a1 == mem<u32>(reinterpret_cast<u8*>(v15) + 4) )
        break;
    }
    v16 = (u8)v15[116];
    ++v5;
    v17 = P(v15 + 104);
    if ( v16 )
    {
      if ( a1 == mem<u32>(reinterpret_cast<u8*>(v17) + 4) )
        break;
    }
    v18 = (u8)v17[116];
    ++v5;
    v19 = P(v17 + 104);
    if ( v18 )
    {
      if ( a1 == mem<u32>(reinterpret_cast<u8*>(v19) + 4) )
        break;
    }
    v20 = (u8)v19[116];
    ++v5;
    v21 = P(v19 + 104);
    if ( v20 )
    {
      if ( a1 == mem<u32>(reinterpret_cast<u8*>(v21) + 4) )
        break;
    }
    v6 = P(v21 + 104);
    ++v5;
    if ( !--v7 )
    {
      v5 = -1;
      break;
    }
  }
  if ( v5 != -1 )
  {
    v22 = 104 * v5;
    mem<u32>((gc<u8>(0x80588FE4)) + 4 * (26 * v5)) = P(a2);
    if ( mem<u8>(gc<u8>(0x80588F9C) + 1 * (104 * v5)) == 2 )
      hwSetPitch( P(mem<u32>((char*)(gc<u8>(0x80588F90)) + v22 + 76)), (s32)(f32)((f32)(4096.0f * (f32)((f64)(u32)((u32)a2))) / (f32)((f64)(u32)((u32)mem<s32>(gc<u8>(0x80587BE8))))));
    v23 = mem<u32>((char*)(gc<u8>(0x80588F90)) + v22);
    if ( v23 != -1 )
    {
      hwDisableIrq();
      v24 = P(P(gc<u8>(0x80588F90)));
      v25 = 0;
      v26 = 8;
      while ( !v24[12] || v23 != at<u32>(v24, 4) )
      {
        v27 = (u8)v24[116];
        ++v25;
        v28 = P(v24 + 104);
        if ( v27 )
        {
          if ( v23 == mem<u32>(reinterpret_cast<u8*>(v28) + 4) )
            break;
        }
        v29 = (u8)v28[116];
        ++v25;
        v30 = P(v28 + 104);
        if ( v29 )
        {
          if ( v23 == mem<u32>(reinterpret_cast<u8*>(v30) + 4) )
            break;
        }
        v31 = (u8)v30[116];
        ++v25;
        v32 = P(v30 + 104);
        if ( v31 )
        {
          if ( v23 == mem<u32>(reinterpret_cast<u8*>(v32) + 4) )
            break;
        }
        v33 = (u8)v32[116];
        ++v25;
        v34 = P(v32 + 104);
        if ( v33 )
        {
          if ( v23 == mem<u32>(reinterpret_cast<u8*>(v34) + 4) )
            break;
        }
        v35 = (u8)v34[116];
        ++v25;
        v36 = P(v34 + 104);
        if ( v35 )
        {
          if ( v23 == mem<u32>(reinterpret_cast<u8*>(v36) + 4) )
            break;
        }
        v37 = (u8)v36[116];
        ++v25;
        v38 = P(v36 + 104);
        if ( v37 )
        {
          if ( v23 == mem<u32>(reinterpret_cast<u8*>(v38) + 4) )
            break;
        }
        v39 = (u8)v38[116];
        ++v25;
        v40 = P(v38 + 104);
        if ( v39 )
        {
          if ( v23 == mem<u32>(reinterpret_cast<u8*>(v40) + 4) )
            break;
        }
        v24 = P(v40 + 104);
        ++v25;
        if ( !--v26 )
        {
          v25 = -1;
          break;
        }
      }
      if ( v25 != -1 )
      {
        v41 = 104 * v25;
        mem<u32>((gc<u8>(0x80588FE4)) + 4 * (26 * v25)) = P(a2);
        if ( mem<u8>(gc<u8>(0x80588F9C) + 1 * (104 * v25)) == 2 )
          hwSetPitch( P(mem<u32>((char*)(gc<u8>(0x80588F90)) + v41 + 76)), (s32)(f32)((f32)(4096.0f * (f32)((f64)(u32)((u32)a2))) / (f32)((f64)(u32)((u32)mem<s32>(gc<u8>(0x80587BE8))))));
        v42 = mem<u32>((char*)(gc<u8>(0x80588F90)) + v41);
        if ( v42 != -1 )
        {
          hwDisableIrq();
          v43 = 0;
          v44 = 8;
          while ( !v4[12] || v42 != at<u32>(v4, 4) )
          {
            v45 = (u8)v4[116];
            ++v43;
            v46 = P(v4 + 104);
            if ( v45 )
            {
              if ( v42 == mem<u32>(reinterpret_cast<u8*>(v46) + 4) )
                break;
            }
            v47 = (u8)v46[116];
            ++v43;
            v48 = P(v46 + 104);
            if ( v47 )
            {
              if ( v42 == mem<u32>(reinterpret_cast<u8*>(v48) + 4) )
                break;
            }
            v49 = (u8)v48[116];
            ++v43;
            v50 = P(v48 + 104);
            if ( v49 )
            {
              if ( v42 == mem<u32>(reinterpret_cast<u8*>(v50) + 4) )
                break;
            }
            v51 = (u8)v50[116];
            ++v43;
            v52 = P(v50 + 104);
            if ( v51 )
            {
              if ( v42 == mem<u32>(reinterpret_cast<u8*>(v52) + 4) )
                break;
            }
            v53 = (u8)v52[116];
            ++v43;
            v54 = P(v52 + 104);
            if ( v53 )
            {
              if ( v42 == mem<u32>(reinterpret_cast<u8*>(v54) + 4) )
                break;
            }
            v55 = (u8)v54[116];
            ++v43;
            v56 = P(v54 + 104);
            if ( v55 )
            {
              if ( v42 == mem<u32>(reinterpret_cast<u8*>(v56) + 4) )
                break;
            }
            v57 = (u8)v56[116];
            ++v43;
            v58 = P(v56 + 104);
            if ( v57 )
            {
              if ( v42 == mem<u32>(reinterpret_cast<u8*>(v58) + 4) )
                break;
            }
            v4 = P(v58 + 104);
            ++v43;
            if ( !--v44 )
            {
              v43 = -1;
              break;
            }
          }
          if ( v43 != -1 )
          {
            v59 = 104 * v43;
            mem<u32>((gc<u8>(0x80588FE4)) + 4 * (26 * v43)) = P(a2);
            if ( mem<u8>(gc<u8>(0x80588F9C) + 1 * (104 * v43)) == 2 )
              hwSetPitch( P(mem<u32>((char*)(gc<u8>(0x80588F90)) + v59 + 76)), (s32)(f32)((f32)(4096.0f * (f32)((f64)(u32)((u32)a2))) / (f32)((f64)(u32)((u32)mem<s32>(gc<u8>(0x80587BE8))))));
            v60 = mem<u32>((char*)(gc<u8>(0x80588F90)) + v59);
            if ( v60 != -1 )
            {
              hwDisableIrq();
              PrivateIndex = GetPrivateIndex(v60);
              if ( PrivateIndex != -1 )
              {
                v62 = 104 * PrivateIndex;
                mem<u32>((gc<u8>(0x80588FE4)) + 4 * (26 * PrivateIndex)) = P(a2);
                if ( mem<u8>(gc<u8>(0x80588F9C) + 1 * (104 * PrivateIndex)) == 2 )
                  hwSetPitch( P(mem<u32>((char*)(gc<u8>(0x80588F90)) + v62 + 76)), (s32)(f32)((f32)(4096.0f * (f32)((f64)(u32)((u32)a2))) / (f32)((f64)(u32)((u32)mem<s32>(gc<u8>(0x80587BE8))))));
                v63 = mem<u32>((char*)(gc<u8>(0x80588F90)) + v62);
                if ( v63 != -1 )
                  sndStreamFrq(v63, a2);
              }
              hwEnableIrq();
            }
          }
          hwEnableIrq();
        }
      }
      hwEnableIrq();
    }
  }
  result = hwEnableIrq();
  return result;
}

// 80212DEC sndStreamFree
s32 sndStreamFree(s32 a1) {
    u8* v2 = nullptr;
    s32 v3 = 0;
    u8* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    char* v7 = nullptr;
    s32 v8 = 0;
    char* v9 = nullptr;
    s32 v10 = 0;
    char* v11 = nullptr;
    s32 v12 = 0;
    char* v13 = nullptr;
    s32 v14 = 0;
    char* v15 = nullptr;
    s32 v16 = 0;
    char* v17 = nullptr;
    s32 v18 = 0;
    char* v19 = nullptr;
    s32 v20 = 0;
    s32 v21 = 0;
    u8* v22 = nullptr;
    s32 v23 = 0;
    s32 v24 = 0;
    s32 v25 = 0;
    char* v26 = nullptr;
    s32 v27 = 0;
    char* v28 = nullptr;
    s32 v29 = 0;
    char* v30 = nullptr;
    s32 v31 = 0;
    char* v32 = nullptr;
    s32 v33 = 0;
    char* v34 = nullptr;
    s32 v35 = 0;
    char* v36 = nullptr;
    s32 v37 = 0;
    char* v38 = nullptr;
    s32 v39 = 0;
    s32 v40 = 0;
    u8* v41 = nullptr;
    s32 v42 = 0;
    s32 v43 = 0;
    s32 v44 = 0;
    char* v45 = nullptr;
    s32 v46 = 0;
    char* v47 = nullptr;
    s32 v48 = 0;
    char* v49 = nullptr;
    s32 v50 = 0;
    char* v51 = nullptr;
    s32 v52 = 0;
    char* v53 = nullptr;
    s32 v54 = 0;
    char* v55 = nullptr;
    s32 v56 = 0;
    char* v57 = nullptr;
    s32 v58 = 0;
    s32 v59 = 0;
    s32 v60 = 0;
    s32 v61 = 0;
    s32 v62 = 0;
    char* v63 = nullptr;
    s32 v64 = 0;
    char* v65 = nullptr;
    s32 v66 = 0;
    char* v67 = nullptr;
    s32 v68 = 0;
    char* v69 = nullptr;
    s32 v70 = 0;
    char* v71 = nullptr;
    s32 v72 = 0;
    char* v73 = nullptr;
    s32 v74 = 0;
    char* v75 = nullptr;
    s32 v76 = 0;
    s32 v77 = 0;
    s32 PrivateIndex = 0;
    s32 v79 = 0;
    s32 result = 0;
  hwDisableIrq();
  v2 = P(P(gc<u8>(0x80588F90)));
  v3 = 0;
  v4 = P(P(gc<u8>(0x80588F90)));
  v5 = 8;
  while ( !v4[12] || a1 != at<u32>(v4, 4) )
  {
    v6 = (u8)v4[116];
    ++v3;
    v7 = P(v4 + 104);
    if ( v6 )
    {
      if ( a1 == mem<u32>(reinterpret_cast<u8*>(v7) + 4) )
        break;
    }
    v8 = (u8)v7[116];
    ++v3;
    v9 = P(v7 + 104);
    if ( v8 )
    {
      if ( a1 == mem<u32>(reinterpret_cast<u8*>(v9) + 4) )
        break;
    }
    v10 = (u8)v9[116];
    ++v3;
    v11 = P(v9 + 104);
    if ( v10 )
    {
      if ( a1 == mem<u32>(reinterpret_cast<u8*>(v11) + 4) )
        break;
    }
    v12 = (u8)v11[116];
    ++v3;
    v13 = P(v11 + 104);
    if ( v12 )
    {
      if ( a1 == mem<u32>(reinterpret_cast<u8*>(v13) + 4) )
        break;
    }
    v14 = (u8)v13[116];
    ++v3;
    v15 = P(v13 + 104);
    if ( v14 )
    {
      if ( a1 == mem<u32>(reinterpret_cast<u8*>(v15) + 4) )
        break;
    }
    v16 = (u8)v15[116];
    ++v3;
    v17 = P(v15 + 104);
    if ( v16 )
    {
      if ( a1 == mem<u32>(reinterpret_cast<u8*>(v17) + 4) )
        break;
    }
    v18 = (u8)v17[116];
    ++v3;
    v19 = P(v17 + 104);
    if ( v18 )
    {
      if ( a1 == mem<u32>(reinterpret_cast<u8*>(v19) + 4) )
        break;
    }
    v4 = P(v19 + 104);
    ++v3;
    if ( !--v5 )
    {
      v3 = -1;
      break;
    }
  }
  if ( v3 != -1 )
  {
    sndStreamDeactivate(a1);
    v20 = 104 * v3;
    hwExitStream((u8)mem<u8>(gc<u8>(0x80588F9E) + 1 * (104 * v3)));
    v21 = mem<u32>((gc<u8>(0x80588F90)) + 4 * (26 * v3));
    if ( v21 != -1 )
    {
      hwDisableIrq();
      v22 = P(P(gc<u8>(0x80588F90)));
      v23 = 0;
      v24 = 8;
      while ( !v22[12] || v21 != at<u32>(v22, 4) )
      {
        v25 = (u8)v22[116];
        ++v23;
        v26 = P(v22 + 104);
        if ( v25 )
        {
          if ( v21 == mem<u32>(reinterpret_cast<u8*>(v26) + 4) )
            break;
        }
        v27 = (u8)v26[116];
        ++v23;
        v28 = P(v26 + 104);
        if ( v27 )
        {
          if ( v21 == mem<u32>(reinterpret_cast<u8*>(v28) + 4) )
            break;
        }
        v29 = (u8)v28[116];
        ++v23;
        v30 = P(v28 + 104);
        if ( v29 )
        {
          if ( v21 == mem<u32>(reinterpret_cast<u8*>(v30) + 4) )
            break;
        }
        v31 = (u8)v30[116];
        ++v23;
        v32 = P(v30 + 104);
        if ( v31 )
        {
          if ( v21 == mem<u32>(reinterpret_cast<u8*>(v32) + 4) )
            break;
        }
        v33 = (u8)v32[116];
        ++v23;
        v34 = P(v32 + 104);
        if ( v33 )
        {
          if ( v21 == mem<u32>(reinterpret_cast<u8*>(v34) + 4) )
            break;
        }
        v35 = (u8)v34[116];
        ++v23;
        v36 = P(v34 + 104);
        if ( v35 )
        {
          if ( v21 == mem<u32>(reinterpret_cast<u8*>(v36) + 4) )
            break;
        }
        v37 = (u8)v36[116];
        ++v23;
        v38 = P(v36 + 104);
        if ( v37 )
        {
          if ( v21 == mem<u32>(reinterpret_cast<u8*>(v38) + 4) )
            break;
        }
        v22 = P(v38 + 104);
        ++v23;
        if ( !--v24 )
        {
          v23 = -1;
          break;
        }
      }
      if ( v23 != -1 )
      {
        sndStreamDeactivate(v21);
        v39 = 104 * v23;
        hwExitStream((u8)mem<u8>(gc<u8>(0x80588F9E) + 1 * (104 * v23)));
        v40 = mem<u32>((gc<u8>(0x80588F90)) + 4 * (26 * v23));
        if ( v40 != -1 )
        {
          hwDisableIrq();
          v41 = P(P(gc<u8>(0x80588F90)));
          v42 = 0;
          v43 = 8;
          while ( !v41[12] || v40 != at<u32>(v41, 4) )
          {
            v44 = (u8)v41[116];
            ++v42;
            v45 = P(v41 + 104);
            if ( v44 )
            {
              if ( v40 == mem<u32>(reinterpret_cast<u8*>(v45) + 4) )
                break;
            }
            v46 = (u8)v45[116];
            ++v42;
            v47 = P(v45 + 104);
            if ( v46 )
            {
              if ( v40 == mem<u32>(reinterpret_cast<u8*>(v47) + 4) )
                break;
            }
            v48 = (u8)v47[116];
            ++v42;
            v49 = P(v47 + 104);
            if ( v48 )
            {
              if ( v40 == mem<u32>(reinterpret_cast<u8*>(v49) + 4) )
                break;
            }
            v50 = (u8)v49[116];
            ++v42;
            v51 = P(v49 + 104);
            if ( v50 )
            {
              if ( v40 == mem<u32>(reinterpret_cast<u8*>(v51) + 4) )
                break;
            }
            v52 = (u8)v51[116];
            ++v42;
            v53 = P(v51 + 104);
            if ( v52 )
            {
              if ( v40 == mem<u32>(reinterpret_cast<u8*>(v53) + 4) )
                break;
            }
            v54 = (u8)v53[116];
            ++v42;
            v55 = P(v53 + 104);
            if ( v54 )
            {
              if ( v40 == mem<u32>(reinterpret_cast<u8*>(v55) + 4) )
                break;
            }
            v56 = (u8)v55[116];
            ++v42;
            v57 = P(v55 + 104);
            if ( v56 )
            {
              if ( v40 == mem<u32>(reinterpret_cast<u8*>(v57) + 4) )
                break;
            }
            v41 = P(v57 + 104);
            ++v42;
            if ( !--v43 )
            {
              v42 = -1;
              break;
            }
          }
          if ( v42 != -1 )
          {
            sndStreamDeactivate(v40);
            v58 = 104 * v42;
            hwExitStream((u8)mem<u8>(gc<u8>(0x80588F9E) + 1 * (v58)));
            v59 = mem<u32>((char*)(gc<u8>(0x80588F90)) + v58);
            if ( v59 != -1 )
            {
              hwDisableIrq();
              v60 = 0;
              v61 = 8;
              while ( !v2[12] || v59 != at<u32>(v2, 4) )
              {
                v62 = (u8)v2[116];
                ++v60;
                v63 = P(v2 + 104);
                if ( v62 )
                {
                  if ( v59 == mem<u32>(reinterpret_cast<u8*>(v63) + 4) )
                    break;
                }
                v64 = (u8)v63[116];
                ++v60;
                v65 = P(v63 + 104);
                if ( v64 )
                {
                  if ( v59 == mem<u32>(reinterpret_cast<u8*>(v65) + 4) )
                    break;
                }
                v66 = (u8)v65[116];
                ++v60;
                v67 = P(v65 + 104);
                if ( v66 )
                {
                  if ( v59 == mem<u32>(reinterpret_cast<u8*>(v67) + 4) )
                    break;
                }
                v68 = (u8)v67[116];
                ++v60;
                v69 = P(v67 + 104);
                if ( v68 )
                {
                  if ( v59 == mem<u32>(reinterpret_cast<u8*>(v69) + 4) )
                    break;
                }
                v70 = (u8)v69[116];
                ++v60;
                v71 = P(v69 + 104);
                if ( v70 )
                {
                  if ( v59 == mem<u32>(reinterpret_cast<u8*>(v71) + 4) )
                    break;
                }
                v72 = (u8)v71[116];
                ++v60;
                v73 = P(v71 + 104);
                if ( v72 )
                {
                  if ( v59 == mem<u32>(reinterpret_cast<u8*>(v73) + 4) )
                    break;
                }
                v74 = (u8)v73[116];
                ++v60;
                v75 = P(v73 + 104);
                if ( v74 )
                {
                  if ( v59 == mem<u32>(reinterpret_cast<u8*>(v75) + 4) )
                    break;
                }
                v2 = P(v75 + 104);
                ++v60;
                if ( !--v61 )
                {
                  v60 = -1;
                  break;
                }
              }
              if ( v60 != -1 )
              {
                sndStreamDeactivate(v59);
                v76 = 104 * v60;
                hwExitStream((u8)mem<u8>(gc<u8>(0x80588F9E) + 1 * (104 * v60)));
                v77 = mem<u32>((gc<u8>(0x80588F90)) + 4 * (26 * v60));
                if ( v77 != -1 )
                {
                  hwDisableIrq();
                  PrivateIndex = GetPrivateIndex(v77);
                  if ( PrivateIndex != -1 )
                  {
                    sndStreamDeactivate(v77);
                    hwExitStream((u8)mem<u8>(gc<u8>(0x80588F9E) + 1 * (104 * PrivateIndex)));
                    v79 = mem<u32>((gc<u8>(0x80588F90)) + 4 * (26 * PrivateIndex));
                    if ( v79 != -1 )
                      sndStreamFree(v79);
                    mem<u8>((gc<u8>(0x80588F90)) + 1 * (104 * PrivateIndex + 12)) = 0;
                  }
                  hwEnableIrq();
                }
                mem<u8>((gc<u8>(0x80588F90)) + 1 * (v76 + 12)) = 0;
              }
              hwEnableIrq();
            }
            mem<u8>((gc<u8>(0x80588F90)) + 1 * (v58 + 12)) = 0;
          }
          hwEnableIrq();
        }
        mem<u8>((gc<u8>(0x80588F90)) + 1 * (v39 + 12)) = 0;
      }
      hwEnableIrq();
    }
    mem<u8>((gc<u8>(0x80588F90)) + 1 * (v20 + 12)) = 0;
  }
  result = hwEnableIrq();
  return result;
}

// 802134C0 sndStreamActivate
s32 sndStreamActivate(s32 a1) {
    s32 v2 = 0;
    u8* v3 = nullptr;
    s32 v4 = 0;
    u8* v5 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;
    char* v8 = nullptr;
    s32 v9 = 0;
    char* v10 = nullptr;
    s32 v11 = 0;
    char* v12 = nullptr;
    s32 v13 = 0;
    char* v14 = nullptr;
    s32 v15 = 0;
    char* v16 = nullptr;
    s32 v17 = 0;
    char* v18 = nullptr;
    s32 v19 = 0;
    char* v20 = nullptr;
    s32 v21 = 0;
    s32 v22 = 0;
    s32 v24 = 0;
    s32 v25 = 0;
    u8* v26 = nullptr;
    s32 v27 = 0;
    s32 v28 = 0;
    s32 v29 = 0;
    char* v30 = nullptr;
    s32 v31 = 0;
    char* v32 = nullptr;
    s32 v33 = 0;
    char* v34 = nullptr;
    s32 v35 = 0;
    char* v36 = nullptr;
    s32 v37 = 0;
    char* v38 = nullptr;
    s32 v39 = 0;
    char* v40 = nullptr;
    s32 v41 = 0;
    char* v42 = nullptr;
    s32 v43 = 0;
    s32 v44 = 0;
    s32 v45 = 0;
    s32 v46 = 0;
    s32 v47 = 0;
    s32 v48 = 0;
    char* v49 = nullptr;
    s32 v50 = 0;
    char* v51 = nullptr;
    s32 v52 = 0;
    char* v53 = nullptr;
    s32 v54 = 0;
    char* v55 = nullptr;
    s32 v56 = 0;
    char* v57 = nullptr;
    s32 v58 = 0;
    char* v59 = nullptr;
    s32 v60 = 0;
    char* v61 = nullptr;
    s32 v62 = 0;
    s32 v63 = 0;
    s32 v64 = 0;
    s32 PrivateIndex = 0;
    s32 v66 = 0;
    s32 v67 = 0;
    s32 v68 = 0;

  v2 = 0;
  hwDisableIrq();
  v3 = P(P(gc<u8>(0x80588F90)));
  v4 = 0;
  v5 = P(P(gc<u8>(0x80588F90)));
  v6 = 8;
  while ( !v5[12] || a1 != at<u32>(v5, 4) )
  {
    v7 = (u8)v5[116];
    ++v4;
    v8 = P(v5 + 104);
    if ( v7 )
    {
      if ( a1 == mem<u32>(reinterpret_cast<u8*>(v8) + 4) )
        break;
    }
    v9 = (u8)v8[116];
    ++v4;
    v10 = P(v8 + 104);
    if ( v9 )
    {
      if ( a1 == mem<u32>(reinterpret_cast<u8*>(v10) + 4) )
        break;
    }
    v11 = (u8)v10[116];
    ++v4;
    v12 = P(v10 + 104);
    if ( v11 )
    {
      if ( a1 == mem<u32>(reinterpret_cast<u8*>(v12) + 4) )
        break;
    }
    v13 = (u8)v12[116];
    ++v4;
    v14 = P(v12 + 104);
    if ( v13 )
    {
      if ( a1 == mem<u32>(reinterpret_cast<u8*>(v14) + 4) )
        break;
    }
    v15 = (u8)v14[116];
    ++v4;
    v16 = P(v14 + 104);
    if ( v15 )
    {
      if ( a1 == mem<u32>(reinterpret_cast<u8*>(v16) + 4) )
        break;
    }
    v17 = (u8)v16[116];
    ++v4;
    v18 = P(v16 + 104);
    if ( v17 )
    {
      if ( a1 == mem<u32>(reinterpret_cast<u8*>(v18) + 4) )
        break;
    }
    v19 = (u8)v18[116];
    ++v4;
    v20 = P(v18 + 104);
    if ( v19 )
    {
      if ( a1 == mem<u32>(reinterpret_cast<u8*>(v20) + 4) )
        break;
    }
    v5 = P(v20 + 104);
    ++v4;
    if ( !--v6 )
    {
      v4 = -1;
      break;
    }
  }
  if ( v4 == -1 )
    goto LABEL_91;
  v21 = 104 * v4;
  if ( mem<u8>(gc<u8>(0x80588F9C) + 1 * (104 * v4)) == 3 )
  {
    v22 = voiceBlock(mem<u8>((gc<u8>(0x80588F90)) + 1 * (v21 + 88)));
    mem<u32>((char*)(gc<u8>(0x80588F90)) + v21 + 76) = P(v22);
    if ( v22 == -1 )
    {
      hwEnableIrq();
      return 0;
    }
    mem<u32>((char*)(gc<u8>(0x80588F90)) + v21 + 32) = 0;
    mem<u8>(gc<u8>(0x80588F9C) + 1 * (v21)) = 1;
  }
  v24 = mem<u32>((char*)(gc<u8>(0x80588F90)) + v21);
  if ( v24 == -1 )
  {
    v2 = 1;
    goto LABEL_91;
  }
  v25 = 0;
  hwDisableIrq();
  v26 = P(P(gc<u8>(0x80588F90)));
  v27 = 0;
  v28 = 8;
  while ( !v26[12] || v24 != at<u32>(v26, 4) )
  {
    v29 = (u8)v26[116];
    ++v27;
    v30 = P(v26 + 104);
    if ( v29 )
    {
      if ( v24 == mem<u32>(reinterpret_cast<u8*>(v30) + 4) )
        break;
    }
    v31 = (u8)v30[116];
    ++v27;
    v32 = P(v30 + 104);
    if ( v31 )
    {
      if ( v24 == mem<u32>(reinterpret_cast<u8*>(v32) + 4) )
        break;
    }
    v33 = (u8)v32[116];
    ++v27;
    v34 = P(v32 + 104);
    if ( v33 )
    {
      if ( v24 == mem<u32>(reinterpret_cast<u8*>(v34) + 4) )
        break;
    }
    v35 = (u8)v34[116];
    ++v27;
    v36 = P(v34 + 104);
    if ( v35 )
    {
      if ( v24 == mem<u32>(reinterpret_cast<u8*>(v36) + 4) )
        break;
    }
    v37 = (u8)v36[116];
    ++v27;
    v38 = P(v36 + 104);
    if ( v37 )
    {
      if ( v24 == mem<u32>(reinterpret_cast<u8*>(v38) + 4) )
        break;
    }
    v39 = (u8)v38[116];
    ++v27;
    v40 = P(v38 + 104);
    if ( v39 )
    {
      if ( v24 == mem<u32>(reinterpret_cast<u8*>(v40) + 4) )
        break;
    }
    v41 = (u8)v40[116];
    ++v27;
    v42 = P(v40 + 104);
    if ( v41 )
    {
      if ( v24 == mem<u32>(reinterpret_cast<u8*>(v42) + 4) )
        break;
    }
    v26 = P(v42 + 104);
    ++v27;
    if ( !--v28 )
    {
      v27 = -1;
      break;
    }
  }
  if ( v27 == -1 )
    goto LABEL_88;
  v43 = 104 * v27;
  if ( mem<u8>(gc<u8>(0x80588F9C) + 1 * (104 * v27)) != 3 )
  {
LABEL_50:
    v45 = mem<u32>((char*)(gc<u8>(0x80588F90)) + v43);
    if ( v45 == -1 )
    {
      v25 = 1;
      goto LABEL_88;
    }
    v25 = 0;
    hwDisableIrq();
    v46 = 0;
    v47 = 8;
    while ( !v3[12] || v45 != at<u32>(v3, 4) )
    {
      v48 = (u8)v3[116];
      ++v46;
      v49 = P(v3 + 104);
      if ( v48 )
      {
        if ( v45 == mem<u32>(reinterpret_cast<u8*>(v49) + 4) )
          break;
      }
      v50 = (u8)v49[116];
      ++v46;
      v51 = P(v49 + 104);
      if ( v50 )
      {
        if ( v45 == mem<u32>(reinterpret_cast<u8*>(v51) + 4) )
          break;
      }
      v52 = (u8)v51[116];
      ++v46;
      v53 = P(v51 + 104);
      if ( v52 )
      {
        if ( v45 == mem<u32>(reinterpret_cast<u8*>(v53) + 4) )
          break;
      }
      v54 = (u8)v53[116];
      ++v46;
      v55 = P(v53 + 104);
      if ( v54 )
      {
        if ( v45 == mem<u32>(reinterpret_cast<u8*>(v55) + 4) )
          break;
      }
      v56 = (u8)v55[116];
      ++v46;
      v57 = P(v55 + 104);
      if ( v56 )
      {
        if ( v45 == mem<u32>(reinterpret_cast<u8*>(v57) + 4) )
          break;
      }
      v58 = (u8)v57[116];
      ++v46;
      v59 = P(v57 + 104);
      if ( v58 )
      {
        if ( v45 == mem<u32>(reinterpret_cast<u8*>(v59) + 4) )
          break;
      }
      v60 = (u8)v59[116];
      ++v46;
      v61 = P(v59 + 104);
      if ( v60 )
      {
        if ( v45 == mem<u32>(reinterpret_cast<u8*>(v61) + 4) )
          break;
      }
      v3 = P(v61 + 104);
      ++v46;
      if ( !--v47 )
      {
        v46 = -1;
        break;
      }
    }
    if ( v46 == -1 )
      goto LABEL_86;
    v62 = 104 * v46;
    if ( mem<u8>(gc<u8>(0x80588F9C) + 1 * (104 * v46)) == 3 )
    {
      v63 = voiceBlock(mem<u8>((gc<u8>(0x80588F90)) + 1 * (v62 + 88)));
      mem<u32>((char*)(gc<u8>(0x80588F90)) + v62 + 76) = P(v63);
      if ( v63 == -1 )
      {
        hwEnableIrq();
        v25 = 0;
LABEL_88:
        hwEnableIrq();
        goto LABEL_89;
      }
      mem<u32>((char*)(gc<u8>(0x80588F90)) + v62 + 32) = 0;
      mem<u8>(gc<u8>(0x80588F9C) + 1 * (v62)) = 1;
    }
    v64 = mem<u32>((char*)(gc<u8>(0x80588F90)) + v62);
    if ( v64 == -1 )
    {
      v25 = 1;
      goto LABEL_86;
    }
    v25 = 0;
    hwDisableIrq();
    PrivateIndex = GetPrivateIndex(v64);
    if ( PrivateIndex != -1 )
    {
      v66 = 104 * PrivateIndex;
      if ( mem<u8>(gc<u8>(0x80588F9C) + 1 * (104 * PrivateIndex)) == 3 )
      {
        v67 = voiceBlock(mem<u8>((gc<u8>(0x80588F90)) + 1 * (v66 + 88)));
        mem<u32>((char*)(gc<u8>(0x80588F90)) + v66 + 76) = P(v67);
        if ( v67 == -1 )
        {
          hwEnableIrq();
          v25 = 0;
LABEL_86:
          hwEnableIrq();
          goto LABEL_88;
        }
        mem<u32>((char*)(gc<u8>(0x80588F90)) + v66 + 32) = 0;
        mem<u8>(gc<u8>(0x80588F9C) + 1 * (v66)) = 1;
      }
      v68 = mem<u32>((char*)(gc<u8>(0x80588F90)) + v66);
      if ( v68 == -1 )
        v25 = 1;
      else
        v25 = sndStreamActivate(v68);
    }
    hwEnableIrq();
    goto LABEL_86;
  }
  v44 = voiceBlock(mem<u8>((gc<u8>(0x80588F90)) + 1 * (v43 + 88)));
  mem<u32>((char*)(gc<u8>(0x80588F90)) + v43 + 76) = P(v44);
  if ( v44 != -1 )
  {
    mem<u32>((char*)(gc<u8>(0x80588F90)) + v43 + 32) = 0;
    mem<u8>(gc<u8>(0x80588F9C) + 1 * (v43)) = 1;
    goto LABEL_50;
  }
  hwEnableIrq();
  v25 = 0;
LABEL_89:
  v2 = v25;
LABEL_91:
  hwEnableIrq();
  return v2;
}

// 80213B18 sndStreamDeactivate
s32 sndStreamDeactivate(s32 a1) {
    u8* v2 = nullptr;
    s32 v3 = 0;
    u8* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    char* v7 = nullptr;
    s32 v8 = 0;
    char* v9 = nullptr;
    s32 v10 = 0;
    char* v11 = nullptr;
    s32 v12 = 0;
    char* v13 = nullptr;
    s32 v14 = 0;
    char* v15 = nullptr;
    s32 v16 = 0;
    char* v17 = nullptr;
    s32 v18 = 0;
    char* v19 = nullptr;
    s32 v20 = 0;
    s32 v21 = 0;
    s32 v22 = 0;
    u8* v23 = nullptr;
    s32 v24 = 0;
    s32 v25 = 0;
    s32 v26 = 0;
    char* v27 = nullptr;
    s32 v28 = 0;
    char* v29 = nullptr;
    s32 v30 = 0;
    char* v31 = nullptr;
    s32 v32 = 0;
    char* v33 = nullptr;
    s32 v34 = 0;
    char* v35 = nullptr;
    s32 v36 = 0;
    char* v37 = nullptr;
    s32 v38 = 0;
    char* v39 = nullptr;
    s32 v40 = 0;
    s32 v41 = 0;
    s32 v42 = 0;
    u8* v43 = nullptr;
    s32 v44 = 0;
    s32 v45 = 0;
    s32 v46 = 0;
    char* v47 = nullptr;
    s32 v48 = 0;
    char* v49 = nullptr;
    s32 v50 = 0;
    char* v51 = nullptr;
    s32 v52 = 0;
    char* v53 = nullptr;
    s32 v54 = 0;
    char* v55 = nullptr;
    s32 v56 = 0;
    char* v57 = nullptr;
    s32 v58 = 0;
    char* v59 = nullptr;
    s32 v60 = 0;
    s32 v61 = 0;
    s32 v62 = 0;
    s32 v63 = 0;
    s32 v64 = 0;
    s32 v65 = 0;
    char* v66 = nullptr;
    s32 v67 = 0;
    char* v68 = nullptr;
    s32 v69 = 0;
    char* v70 = nullptr;
    s32 v71 = 0;
    char* v72 = nullptr;
    s32 v73 = 0;
    char* v74 = nullptr;
    s32 v75 = 0;
    char* v76 = nullptr;
    s32 v77 = 0;
    char* v78 = nullptr;
    s32 v79 = 0;
    s32 v80 = 0;
    s32 v81 = 0;
    s32 PrivateIndex = 0;
    s32 v83 = 0;
    s32 v84 = 0;
    s32 v85 = 0;

  hwDisableIrq();
  v2 = P(P(gc<u8>(0x80588F90)));
  v3 = 0;
  v4 = P(P(gc<u8>(0x80588F90)));
  v5 = 8;
  while ( !v4[12] || a1 != at<u32>(v4, 4) )
  {
    v6 = (u8)v4[116];
    ++v3;
    v7 = P(v4 + 104);
    if ( v6 )
    {
      if ( a1 == mem<u32>(reinterpret_cast<u8*>(v7) + 4) )
        break;
    }
    v8 = (u8)v7[116];
    ++v3;
    v9 = P(v7 + 104);
    if ( v8 )
    {
      if ( a1 == mem<u32>(reinterpret_cast<u8*>(v9) + 4) )
        break;
    }
    v10 = (u8)v9[116];
    ++v3;
    v11 = P(v9 + 104);
    if ( v10 )
    {
      if ( a1 == mem<u32>(reinterpret_cast<u8*>(v11) + 4) )
        break;
    }
    v12 = (u8)v11[116];
    ++v3;
    v13 = P(v11 + 104);
    if ( v12 )
    {
      if ( a1 == mem<u32>(reinterpret_cast<u8*>(v13) + 4) )
        break;
    }
    v14 = (u8)v13[116];
    ++v3;
    v15 = P(v13 + 104);
    if ( v14 )
    {
      if ( a1 == mem<u32>(reinterpret_cast<u8*>(v15) + 4) )
        break;
    }
    v16 = (u8)v15[116];
    ++v3;
    v17 = P(v15 + 104);
    if ( v16 )
    {
      if ( a1 == mem<u32>(reinterpret_cast<u8*>(v17) + 4) )
        break;
    }
    v18 = (u8)v17[116];
    ++v3;
    v19 = P(v17 + 104);
    if ( v18 )
    {
      if ( a1 == mem<u32>(reinterpret_cast<u8*>(v19) + 4) )
        break;
    }
    v4 = P(v19 + 104);
    ++v3;
    if ( !--v5 )
    {
      v3 = -1;
      break;
    }
  }
  if ( v3 != -1 )
  {
    v20 = 104 * v3;
    v21 = (u8)mem<u8>(gc<u8>(0x80588F9C) + 1 * (104 * v3));
    if ( v21 == 1 || v21 == 2 )
    {
      voiceUnblock(P(mem<u32>((char*)(gc<u8>(0x80588F90)) + v20 + 76)));
      mem<u8>(gc<u8>(0x80588F9C) + 1 * (v20)) = 3;
    }
    v22 = mem<u32>((char*)(gc<u8>(0x80588F90)) + v20);
    if ( v22 != -1 )
    {
      hwDisableIrq();
      v23 = P(P(gc<u8>(0x80588F90)));
      v24 = 0;
      v25 = 8;
      while ( !v23[12] || v22 != at<u32>(v23, 4) )
      {
        v26 = (u8)v23[116];
        ++v24;
        v27 = P(v23 + 104);
        if ( v26 )
        {
          if ( v22 == mem<u32>(reinterpret_cast<u8*>(v27) + 4) )
            break;
        }
        v28 = (u8)v27[116];
        ++v24;
        v29 = P(v27 + 104);
        if ( v28 )
        {
          if ( v22 == mem<u32>(reinterpret_cast<u8*>(v29) + 4) )
            break;
        }
        v30 = (u8)v29[116];
        ++v24;
        v31 = P(v29 + 104);
        if ( v30 )
        {
          if ( v22 == mem<u32>(reinterpret_cast<u8*>(v31) + 4) )
            break;
        }
        v32 = (u8)v31[116];
        ++v24;
        v33 = P(v31 + 104);
        if ( v32 )
        {
          if ( v22 == mem<u32>(reinterpret_cast<u8*>(v33) + 4) )
            break;
        }
        v34 = (u8)v33[116];
        ++v24;
        v35 = P(v33 + 104);
        if ( v34 )
        {
          if ( v22 == mem<u32>(reinterpret_cast<u8*>(v35) + 4) )
            break;
        }
        v36 = (u8)v35[116];
        ++v24;
        v37 = P(v35 + 104);
        if ( v36 )
        {
          if ( v22 == mem<u32>(reinterpret_cast<u8*>(v37) + 4) )
            break;
        }
        v38 = (u8)v37[116];
        ++v24;
        v39 = P(v37 + 104);
        if ( v38 )
        {
          if ( v22 == mem<u32>(reinterpret_cast<u8*>(v39) + 4) )
            break;
        }
        v23 = P(v39 + 104);
        ++v24;
        if ( !--v25 )
        {
          v24 = -1;
          break;
        }
      }
      if ( v24 != -1 )
      {
        v40 = 104 * v24;
        v41 = (u8)mem<u8>(gc<u8>(0x80588F9C) + 1 * (104 * v24));
        if ( v41 == 1 || v41 == 2 )
        {
          voiceUnblock(P(mem<u32>((char*)(gc<u8>(0x80588F90)) + v40 + 76)));
          mem<u8>(gc<u8>(0x80588F9C) + 1 * (v40)) = 3;
        }
        v42 = mem<u32>((char*)(gc<u8>(0x80588F90)) + v40);
        if ( v42 != -1 )
        {
          hwDisableIrq();
          v43 = P(P(gc<u8>(0x80588F90)));
          v44 = 0;
          v45 = 8;
          while ( !v43[12] || v42 != at<u32>(v43, 4) )
          {
            v46 = (u8)v43[116];
            ++v44;
            v47 = P(v43 + 104);
            if ( v46 )
            {
              if ( v42 == mem<u32>(reinterpret_cast<u8*>(v47) + 4) )
                break;
            }
            v48 = (u8)v47[116];
            ++v44;
            v49 = P(v47 + 104);
            if ( v48 )
            {
              if ( v42 == mem<u32>(reinterpret_cast<u8*>(v49) + 4) )
                break;
            }
            v50 = (u8)v49[116];
            ++v44;
            v51 = P(v49 + 104);
            if ( v50 )
            {
              if ( v42 == mem<u32>(reinterpret_cast<u8*>(v51) + 4) )
                break;
            }
            v52 = (u8)v51[116];
            ++v44;
            v53 = P(v51 + 104);
            if ( v52 )
            {
              if ( v42 == mem<u32>(reinterpret_cast<u8*>(v53) + 4) )
                break;
            }
            v54 = (u8)v53[116];
            ++v44;
            v55 = P(v53 + 104);
            if ( v54 )
            {
              if ( v42 == mem<u32>(reinterpret_cast<u8*>(v55) + 4) )
                break;
            }
            v56 = (u8)v55[116];
            ++v44;
            v57 = P(v55 + 104);
            if ( v56 )
            {
              if ( v42 == mem<u32>(reinterpret_cast<u8*>(v57) + 4) )
                break;
            }
            v58 = (u8)v57[116];
            ++v44;
            v59 = P(v57 + 104);
            if ( v58 )
            {
              if ( v42 == mem<u32>(reinterpret_cast<u8*>(v59) + 4) )
                break;
            }
            v43 = P(v59 + 104);
            ++v44;
            if ( !--v45 )
            {
              v44 = -1;
              break;
            }
          }
          if ( v44 != -1 )
          {
            v60 = 104 * v44;
            v61 = (u8)mem<u8>(gc<u8>(0x80588F9C) + 1 * (104 * v44));
            if ( v61 == 1 || v61 == 2 )
            {
              voiceUnblock(P(mem<u32>((char*)(gc<u8>(0x80588F90)) + v60 + 76)));
              mem<u8>(gc<u8>(0x80588F9C) + 1 * (v60)) = 3;
            }
            v62 = mem<u32>((char*)(gc<u8>(0x80588F90)) + v60);
            if ( v62 != -1 )
            {
              hwDisableIrq();
              v63 = 0;
              v64 = 8;
              while ( !v2[12] || v62 != at<u32>(v2, 4) )
              {
                v65 = (u8)v2[116];
                ++v63;
                v66 = P(v2 + 104);
                if ( v65 )
                {
                  if ( v62 == mem<u32>(reinterpret_cast<u8*>(v66) + 4) )
                    break;
                }
                v67 = (u8)v66[116];
                ++v63;
                v68 = P(v66 + 104);
                if ( v67 )
                {
                  if ( v62 == mem<u32>(reinterpret_cast<u8*>(v68) + 4) )
                    break;
                }
                v69 = (u8)v68[116];
                ++v63;
                v70 = P(v68 + 104);
                if ( v69 )
                {
                  if ( v62 == mem<u32>(reinterpret_cast<u8*>(v70) + 4) )
                    break;
                }
                v71 = (u8)v70[116];
                ++v63;
                v72 = P(v70 + 104);
                if ( v71 )
                {
                  if ( v62 == mem<u32>(reinterpret_cast<u8*>(v72) + 4) )
                    break;
                }
                v73 = (u8)v72[116];
                ++v63;
                v74 = P(v72 + 104);
                if ( v73 )
                {
                  if ( v62 == mem<u32>(reinterpret_cast<u8*>(v74) + 4) )
                    break;
                }
                v75 = (u8)v74[116];
                ++v63;
                v76 = P(v74 + 104);
                if ( v75 )
                {
                  if ( v62 == mem<u32>(reinterpret_cast<u8*>(v76) + 4) )
                    break;
                }
                v77 = (u8)v76[116];
                ++v63;
                v78 = P(v76 + 104);
                if ( v77 )
                {
                  if ( v62 == mem<u32>(reinterpret_cast<u8*>(v78) + 4) )
                    break;
                }
                v2 = P(v78 + 104);
                ++v63;
                if ( !--v64 )
                {
                  v63 = -1;
                  break;
                }
              }
              if ( v63 != -1 )
              {
                v79 = 104 * v63;
                v80 = (u8)mem<u8>(gc<u8>(0x80588F9C) + 1 * (104 * v63));
                if ( v80 == 1 || v80 == 2 )
                {
                  voiceUnblock(P(mem<u32>((char*)(gc<u8>(0x80588F90)) + v79 + 76)));
                  mem<u8>(gc<u8>(0x80588F9C) + 1 * (v79)) = 3;
                }
                v81 = mem<u32>((char*)(gc<u8>(0x80588F90)) + v79);
                if ( v81 != -1 )
                {
                  hwDisableIrq();
                  PrivateIndex = GetPrivateIndex(v81);
                  if ( PrivateIndex != -1 )
                  {
                    v83 = 104 * PrivateIndex;
                    v84 = (u8)mem<u8>(gc<u8>(0x80588F9C) + 1 * (104 * PrivateIndex));
                    if ( v84 == 1 || v84 == 2 )
                    {
                      voiceUnblock(P(mem<u32>((char*)(gc<u8>(0x80588F90)) + v83 + 76)));
                      mem<u8>(gc<u8>(0x80588F9C) + 1 * (v83)) = 3;
                    }
                    v85 = mem<u32>((char*)(gc<u8>(0x80588F90)) + v83);
                    if ( v85 != -1 )
                      sndStreamDeactivate(v85);
                  }
                  hwEnableIrq();
                }
              }
              hwEnableIrq();
            }
          }
          hwEnableIrq();
        }
      }
      hwEnableIrq();
    }
  }
  return hwEnableIrq();
}

// 8021422C dataInsertKeymap
s32 dataInsertKeymap(u16 a1, s32 a2) {
    char* v4 = nullptr;
    s32 i = 0;
    char* v6 = nullptr;
    u32* v7 = nullptr;
    u32 v8 = 0;
    u32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    u32 v18 = 0;
    s32 v19 = 0;
    char* v21 = nullptr;

  hwDisableIrq();
  v4 = P((char*)(gc<u8>(0x8058A990)));
  for ( i = 0; i < (u16)mem<s16>(gc<u8>(0x805AC33E)) && mem<u16>(reinterpret_cast<u8*>(v4) + 4) < (u32)a1; ++i )
    v4 += 8;
  if ( i < (u16)mem<s16>(gc<u8>(0x805AC33E)) )
  {
    v6 = P((char*)(gc<u8>(0x8058A990)) + 8 * i);
    if ( a1 == mem<u16>(reinterpret_cast<u8*>(v6) + 4) )
    {
      ++mem<u16>(reinterpret_cast<u8*>(v6) + 6);
      hwEnableIrq();
      return 0;
    }
    if ( (u16)mem<s16>(gc<u8>(0x805AC33E)) < 0x100u )
    {
      v7 = P((u32*)((char*)(gc<u8>(0x8058A990)) + 8 * (u16)mem<s16>(gc<u8>(0x805AC33E)) - 8));
      v8 = (u16)mem<s16>(gc<u8>(0x805AC33E)) - i;
      if ( (u16)mem<s16>(gc<u8>(0x805AC33E)) - 1 >= i )
      {
        v9 = v8 >> 3;
        if ( !(v8 >> 3) )
          goto LABEL_12;
        do
        {
          v10 = mem<u32>(v7 + (1));
          mem<u32>(v7 + (2)) = P(mem<u32>(v7));
          mem<u32>(v7 + (3)) = P(v10);
          v11 = mem<u32>(v7 - (1));
          mem<u32>(v7) = P(mem<u32>(v7 - (2)));
          mem<u32>(v7 + (1)) = P(v11);
          v12 = mem<u32>(v7 - (3));
          mem<u32>(v7 - (2)) = P(mem<u32>(v7 - (4)));
          mem<u32>(v7 - (1)) = P(v12);
          v13 = mem<u32>(v7 - (5));
          mem<u32>(v7 - (4)) = P(mem<u32>(v7 - (6)));
          mem<u32>(v7 - (3)) = P(v13);
          v14 = mem<u32>(v7 - (7));
          mem<u32>(v7 - (6)) = P(mem<u32>(v7 - (8)));
          mem<u32>(v7 - (5)) = P(v14);
          v15 = mem<u32>(v7 - (9));
          mem<u32>(v7 - (8)) = P(mem<u32>(v7 - (10)));
          mem<u32>(v7 - (7)) = P(v15);
          v16 = mem<u32>(v7 - (11));
          mem<u32>(v7 - (10)) = P(mem<u32>(v7 - (12)));
          mem<u32>(v7 - (9)) = P(v16);
          v17 = mem<u32>(v7 - (13));
          mem<u32>(v7 - (12)) = P(mem<u32>(v7 - (14)));
          mem<u32>(v7 - (11)) = P(v17);
          v7 -= 16;
          --v9;
        }
        while ( v9 );
        v8 &= 7u;
        if ( v8 )
        {
LABEL_12:
          v18 = v8;
          do
          {
            v19 = mem<u32>(v7 + (1));
            mem<u32>(v7 + (2)) = P(mem<u32>(v7));
            mem<u32>(v7 + (3)) = P(v19);
            v7 -= 2;
            --v18;
          }
          while ( v18 );
        }
      }
      ++mem<s16>(gc<u8>(0x805AC33E));
      goto LABEL_20;
    }
LABEL_15:
    hwEnableIrq();
    return 0;
  }
  if ( (u16)mem<s16>(gc<u8>(0x805AC33E)) >= 0x100u )
    goto LABEL_15;
  ++mem<s16>(gc<u8>(0x805AC33E));
LABEL_20:
  v21 = P((char*)(gc<u8>(0x8058A990)) + 8 * i);
  mem<u16>(reinterpret_cast<u8*>(v21) + 4) = P(a1);
  mem<u32>(v21) = a2;
  mem<u16>(reinterpret_cast<u8*>(v21) + 6) = 1;
  hwEnableIrq();
  return 1;
}

// 8021441C dataRemoveKeymap
s32 dataRemoveKeymap(u16 a1) {
    s32 v2 = 0;
    char* v3 = nullptr;
    s32 i = 0;
    char* v5 = nullptr;
    bool v6 = 0;
    u32 v7 = 0;
    u32* v8 = nullptr;
    u32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    u32 v18 = 0;
    s32 v19 = 0;

  hwDisableIrq();
  v2 = (u16)mem<s16>(gc<u8>(0x805AC33E));
  v3 = P((char*)(gc<u8>(0x8058A990)));
  for ( i = 0; i < (u16)mem<s16>(gc<u8>(0x805AC33E)) && a1 != mem<u16>(reinterpret_cast<u8*>(v3) + 4); ++i )
    v3 += 8;
  if ( i == (u16)mem<s16>(gc<u8>(0x805AC33E)) || (v5 = (char*)(gc<u8>(0x8058A990)) + 8 * i, v6 = (u16)(mem<u16>(reinterpret_cast<u8*>(v5) + 6) - 1) == 0, --mem<u16>(reinterpret_cast<u8*>(v5) + 6), !v6) )
  {
    hwEnableIrq();
    return 0;
  }
  else
  {
    v7 = v2 - (i + 1);
    v8 = P((u32*)((char*)(gc<u8>(0x8058A990)) + 8 * i + 8));
    if ( i + 1 < v2 )
    {
      v9 = v7 >> 3;
      if ( !(v7 >> 3) )
        goto LABEL_11;
      do
      {
        v10 = mem<u32>(v8 + (1));
        mem<u32>(v8 - (2)) = P(mem<u32>(v8));
        mem<u32>(v8 - (1)) = P(v10);
        v11 = mem<u32>(v8 + (3));
        mem<u32>(v8) = P(mem<u32>(v8 + (2)));
        mem<u32>(v8 + (1)) = P(v11);
        v12 = mem<u32>(v8 + (5));
        mem<u32>(v8 + (2)) = P(mem<u32>(v8 + (4)));
        mem<u32>(v8 + (3)) = P(v12);
        v13 = mem<u32>(v8 + (7));
        mem<u32>(v8 + (4)) = P(mem<u32>(v8 + (6)));
        mem<u32>(v8 + (5)) = P(v13);
        v14 = mem<u32>(v8 + (9));
        mem<u32>(v8 + (6)) = P(mem<u32>(v8 + (8)));
        mem<u32>(v8 + (7)) = P(v14);
        v15 = mem<u32>(v8 + (11));
        mem<u32>(v8 + (8)) = P(mem<u32>(v8 + (10)));
        mem<u32>(v8 + (9)) = P(v15);
        v16 = mem<u32>(v8 + (13));
        mem<u32>(v8 + (10)) = P(mem<u32>(v8 + (12)));
        mem<u32>(v8 + (11)) = P(v16);
        v17 = mem<u32>(v8 + (15));
        mem<u32>(v8 + (12)) = P(mem<u32>(v8 + (14)));
        mem<u32>(v8 + (13)) = P(v17);
        v8 += 16;
        --v9;
      }
      while ( v9 );
      v7 &= 7u;
      if ( v7 )
      {
LABEL_11:
        v18 = v7;
        do
        {
          v19 = mem<u32>(v8 + (1));
          mem<u32>(v8 - (2)) = P(mem<u32>(v8));
          mem<u32>(v8 - (1)) = P(v19);
          v8 += 2;
          --v18;
        }
        while ( v18 );
      }
    }
    --mem<s16>(gc<u8>(0x805AC33E));
    hwEnableIrq();
    return 1;
  }
}

// 80214598 dataInsertLayer
s32 dataInsertLayer(u16 a1, s32 a2, s16 a3) {
    char* v6 = nullptr;
    s32 i = 0;
    char* v8 = nullptr;
    u32* v9 = nullptr;
    u32 v10 = 0;
    u32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    u32 v20 = 0;
    s32 v21 = 0;
    char* v23 = nullptr;

  hwDisableIrq();
  v6 = P((char*)(gc<u8>(0x8058B190)));
  for ( i = 0; i < (u16)mem<s16>(gc<u8>(0x805AC33C)) && mem<u16>(reinterpret_cast<u8*>(v6) + 4) < (u32)a1; ++i )
    v6 += 12;
  if ( i < (u16)mem<s16>(gc<u8>(0x805AC33C)) )
  {
    v8 = P((char*)(gc<u8>(0x8058B190)) + 12 * i);
    if ( a1 == mem<u16>(reinterpret_cast<u8*>(v8) + 4) )
    {
      ++mem<u16>(reinterpret_cast<u8*>(v8) + 8);
      hwEnableIrq();
      return 0;
    }
    if ( (u16)mem<s16>(gc<u8>(0x805AC33C)) < 0x100u )
    {
      v9 = P((u32*)((char*)(gc<u8>(0x8058B190)) + 12 * (u16)mem<s16>(gc<u8>(0x805AC33C)) - 12));
      v10 = (u16)mem<s16>(gc<u8>(0x805AC33C)) - i;
      if ( (u16)mem<s16>(gc<u8>(0x805AC33C)) - 1 >= i )
      {
        v11 = v10 >> 3;
        if ( !(v10 >> 3) )
          goto LABEL_12;
        do
        {
          v12 = mem<u32>(v9 + (1));
          mem<u32>(v9 + (3)) = P(mem<u32>(v9));
          mem<u32>(v9 + (4)) = P(v12);
          mem<u32>(v9 + (5)) = P(mem<u32>(v9 + (2)));
          v13 = mem<u32>(v9 - (2));
          mem<u32>(v9) = P(mem<u32>(v9 - (3)));
          mem<u32>(v9 + (1)) = P(v13);
          mem<u32>(v9 + (2)) = P(mem<u32>(v9 - (1)));
          v14 = mem<u32>(v9 - (5));
          mem<u32>(v9 - (3)) = P(mem<u32>(v9 - (6)));
          mem<u32>(v9 - (2)) = P(v14);
          mem<u32>(v9 - (1)) = P(mem<u32>(v9 - (4)));
          v15 = mem<u32>(v9 - (8));
          mem<u32>(v9 - (6)) = P(mem<u32>(v9 - (9)));
          mem<u32>(v9 - (5)) = P(v15);
          mem<u32>(v9 - (4)) = P(mem<u32>(v9 - (7)));
          v16 = mem<u32>(v9 - (11));
          mem<u32>(v9 - (9)) = P(mem<u32>(v9 - (12)));
          mem<u32>(v9 - (8)) = P(v16);
          mem<u32>(v9 - (7)) = P(mem<u32>(v9 - (10)));
          v17 = mem<u32>(v9 - (14));
          mem<u32>(v9 - (12)) = P(mem<u32>(v9 - (15)));
          mem<u32>(v9 - (11)) = P(v17);
          mem<u32>(v9 - (10)) = P(mem<u32>(v9 - (13)));
          v18 = mem<u32>(v9 - (17));
          mem<u32>(v9 - (15)) = P(mem<u32>(v9 - (18)));
          mem<u32>(v9 - (14)) = P(v18);
          mem<u32>(v9 - (13)) = P(mem<u32>(v9 - (16)));
          v19 = mem<u32>(v9 - (20));
          mem<u32>(v9 - (18)) = P(mem<u32>(v9 - (21)));
          mem<u32>(v9 - (17)) = P(v19);
          mem<u32>(v9 - (16)) = P(mem<u32>(v9 - (19)));
          v9 -= 24;
          --v11;
        }
        while ( v11 );
        v10 &= 7u;
        if ( v10 )
        {
LABEL_12:
          v20 = v10;
          do
          {
            v21 = mem<u32>(v9 + (1));
            mem<u32>(v9 + (3)) = P(mem<u32>(v9));
            mem<u32>(v9 + (4)) = P(v21);
            mem<u32>(v9 + (5)) = P(mem<u32>(v9 + (2)));
            v9 -= 3;
            --v20;
          }
          while ( v20 );
        }
      }
      ++mem<s16>(gc<u8>(0x805AC33C));
      goto LABEL_20;
    }
LABEL_15:
    hwEnableIrq();
    return 0;
  }
  if ( (u16)mem<s16>(gc<u8>(0x805AC33C)) >= 0x100u )
    goto LABEL_15;
  ++mem<s16>(gc<u8>(0x805AC33C));
LABEL_20:
  v23 = P((char*)(gc<u8>(0x8058B190)) + 12 * i);
  mem<u16>(reinterpret_cast<u8*>(v23) + 4) = P(a1);
  mem<u32>(v23) = a2;
  mem<u16>(reinterpret_cast<u8*>(v23) + 6) = P(a3);
  mem<u16>(reinterpret_cast<u8*>(v23) + 8) = 1;
  hwEnableIrq();
  return 1;
}

// 802147E0 dataRemoveLayer
s32 dataRemoveLayer(u16 a1) {
    s32 v2 = 0;
    char* v3 = nullptr;
    s32 i = 0;
    char* v5 = nullptr;
    bool v6 = 0;
    u32 v7 = 0;
    u32* v8 = nullptr;
    u32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    u32 v18 = 0;
    s32 v19 = 0;

  hwDisableIrq();
  v2 = (u16)mem<s16>(gc<u8>(0x805AC33C));
  v3 = P((char*)(gc<u8>(0x8058B190)));
  for ( i = 0; i < (u16)mem<s16>(gc<u8>(0x805AC33C)) && a1 != mem<u16>(reinterpret_cast<u8*>(v3) + 4); ++i )
    v3 += 12;
  if ( i == (u16)mem<s16>(gc<u8>(0x805AC33C)) || (v5 = (char*)(gc<u8>(0x8058B190)) + 12 * i, v6 = (u16)(mem<u16>(reinterpret_cast<u8*>(v5) + 8) - 1) == 0, --mem<u16>(reinterpret_cast<u8*>(v5) + 8), !v6) )
  {
    hwEnableIrq();
    return 0;
  }
  else
  {
    v7 = v2 - (i + 1);
    v8 = P((u32*)((char*)(gc<u8>(0x8058B190)) + 12 * i + 12));
    if ( i + 1 < v2 )
    {
      v9 = v7 >> 3;
      if ( !(v7 >> 3) )
        goto LABEL_11;
      do
      {
        v10 = mem<u32>(v8 + (1));
        mem<u32>(v8 - (3)) = P(mem<u32>(v8));
        mem<u32>(v8 - (2)) = P(v10);
        mem<u32>(v8 - (1)) = P(mem<u32>(v8 + (2)));
        v11 = mem<u32>(v8 + (4));
        mem<u32>(v8) = P(mem<u32>(v8 + (3)));
        mem<u32>(v8 + (1)) = P(v11);
        mem<u32>(v8 + (2)) = P(mem<u32>(v8 + (5)));
        v12 = mem<u32>(v8 + (7));
        mem<u32>(v8 + (3)) = P(mem<u32>(v8 + (6)));
        mem<u32>(v8 + (4)) = P(v12);
        mem<u32>(v8 + (5)) = P(mem<u32>(v8 + (8)));
        v13 = mem<u32>(v8 + (10));
        mem<u32>(v8 + (6)) = P(mem<u32>(v8 + (9)));
        mem<u32>(v8 + (7)) = P(v13);
        mem<u32>(v8 + (8)) = P(mem<u32>(v8 + (11)));
        v14 = mem<u32>(v8 + (13));
        mem<u32>(v8 + (9)) = P(mem<u32>(v8 + (12)));
        mem<u32>(v8 + (10)) = P(v14);
        mem<u32>(v8 + (11)) = P(mem<u32>(v8 + (14)));
        v15 = mem<u32>(v8 + (16));
        mem<u32>(v8 + (12)) = P(mem<u32>(v8 + (15)));
        mem<u32>(v8 + (13)) = P(v15);
        mem<u32>(v8 + (14)) = P(mem<u32>(v8 + (17)));
        v16 = mem<u32>(v8 + (19));
        mem<u32>(v8 + (15)) = P(mem<u32>(v8 + (18)));
        mem<u32>(v8 + (16)) = P(v16);
        mem<u32>(v8 + (17)) = P(mem<u32>(v8 + (20)));
        v17 = mem<u32>(v8 + (22));
        mem<u32>(v8 + (18)) = P(mem<u32>(v8 + (21)));
        mem<u32>(v8 + (19)) = P(v17);
        mem<u32>(v8 + (20)) = P(mem<u32>(v8 + (23)));
        v8 += 24;
        --v9;
      }
      while ( v9 );
      v7 &= 7u;
      if ( v7 )
      {
LABEL_11:
        v18 = v7;
        do
        {
          v19 = mem<u32>(v8 + (1));
          mem<u32>(v8 - (3)) = P(mem<u32>(v8));
          mem<u32>(v8 - (2)) = P(v19);
          mem<u32>(v8 - (1)) = P(mem<u32>(v8 + (2)));
          v8 += 3;
          --v18;
        }
        while ( v18 );
      }
    }
    --mem<s16>(gc<u8>(0x805AC33C));
    hwEnableIrq();
    return 1;
  }
}

// 802149A4 dataInsertCurve
s32 dataInsertCurve(u16 a1, s32 a2) {
    u16* v4 = nullptr;
    s32 i = 0;
    s32 v6 = 0;
    u16* v7 = nullptr;
    u32 v8 = 0;
    u32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    u32 v18 = 0;
    s32 v19 = 0;
    u16* v21 = nullptr;

  hwDisableIrq();
  v4 = P(P(gc<u8>(0x8058BD90)));
  for ( i = 0; i < (u16)mem<s16>(gc<u8>(0x805AC340)) && mem<u16>(v4 + (2)) < (u32)a1; ++i )
    v4 += 4;
  if ( i < (u16)mem<s16>(gc<u8>(0x805AC340)) )
  {
    v6 = 4 * i;
    if ( a1 == mem<s16>(gc<u8>(0x8058BD90) + 2 * (4 * i + 2)) )
    {
      hwEnableIrq();
      ++mem<s16>(gc<u8>(0x8058BD90) + 2 * (v6 + 3));
      return 0;
    }
    if ( (u16)mem<s16>(gc<u8>(0x805AC340)) < 0x800u )
    {
      v7 = P(P(gc<u8>(0x8058BD90) + 2 * (4 * (u16)mem<s16>(gc<u8>(0x805AC340)) - 4)));
      v8 = (u16)mem<s16>(gc<u8>(0x805AC340)) - i;
      if ( (u16)mem<s16>(gc<u8>(0x805AC340)) - 1 >= i )
      {
        v9 = v8 >> 3;
        if ( !(v8 >> 3) )
          goto LABEL_12;
        do
        {
          v10 = mem<u32>(reinterpret_cast<u8*>(v7) + 4);
          mem<u32>(reinterpret_cast<u8*>(v7) + 8) = P(mem<u32>(v7));
          mem<u32>(reinterpret_cast<u8*>(v7) + 12) = P(v10);
          v11 = mem<u32>((u32)(v7) - 4 * (1));
          mem<u32>(v7) = mem<u32>((u32)(v7) - 4 * (2));
          mem<u32>(reinterpret_cast<u8*>(v7) + 4) = P(v11);
          v12 = mem<u32>((u32)(v7) - 4 * (3));
          mem<u32>((u32)(v7) - 4 * (2)) = mem<u32>((u32)(v7) - 4 * (4));
          mem<u32>((u32)(v7) - 4 * (1)) = v12;
          v13 = mem<u32>((u32)(v7) - 4 * (5));
          mem<u32>((u32)(v7) - 4 * (4)) = mem<u32>((u32)(v7) - 4 * (6));
          mem<u32>((u32)(v7) - 4 * (3)) = v13;
          v14 = mem<u32>((u32)(v7) - 4 * (7));
          mem<u32>((u32)(v7) - 4 * (6)) = mem<u32>((u32)(v7) - 4 * (8));
          mem<u32>((u32)(v7) - 4 * (5)) = v14;
          v15 = mem<u32>((u32)(v7) - 4 * (9));
          mem<u32>((u32)(v7) - 4 * (8)) = mem<u32>((u32)(v7) - 4 * (10));
          mem<u32>((u32)(v7) - 4 * (7)) = v15;
          v16 = mem<u32>((u32)(v7) - 4 * (11));
          mem<u32>((u32)(v7) - 4 * (10)) = mem<u32>((u32)(v7) - 4 * (12));
          mem<u32>((u32)(v7) - 4 * (9)) = v16;
          v17 = mem<u32>((u32)(v7) - 4 * (13));
          mem<u32>((u32)(v7) - 4 * (12)) = mem<u32>((u32)(v7) - 4 * (14));
          mem<u32>((u32)(v7) - 4 * (11)) = v17;
          v7 -= 32;
          --v9;
        }
        while ( v9 );
        v8 &= 7u;
        if ( v8 )
        {
LABEL_12:
          v18 = v8;
          do
          {
            v19 = mem<u32>(reinterpret_cast<u8*>(v7) + 4);
            mem<u32>(reinterpret_cast<u8*>(v7) + 8) = P(mem<u32>(v7));
            mem<u32>(reinterpret_cast<u8*>(v7) + 12) = P(v19);
            v7 -= 4;
            --v18;
          }
          while ( v18 );
        }
      }
      ++mem<s16>(gc<u8>(0x805AC340));
      goto LABEL_20;
    }
LABEL_15:
    hwEnableIrq();
    return 0;
  }
  if ( (u16)mem<s16>(gc<u8>(0x805AC340)) >= 0x800u )
    goto LABEL_15;
  ++mem<s16>(gc<u8>(0x805AC340));
LABEL_20:
  v21 = P(P(gc<u8>(0x8058BD90) + 2 * (4 * i)));
  mem<u16>(v21 + (2)) = P(a1);
  mem<u32>(v21) = a2;
  mem<u16>(v21 + (3)) = 1;
  hwEnableIrq();
  return 1;
}

// 80214BA8 dataRemoveCurve
s32 dataRemoveCurve(u16 a1) {
    s32 v2 = 0;
    u16* v3 = nullptr;
    s32 i = 0;
    u16* v5 = nullptr;
    bool v6 = 0;
    u32 v7 = 0;
    u16* v8 = nullptr;
    u32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    u32 v18 = 0;
    s32 v19 = 0;

  hwDisableIrq();
  v2 = (u16)mem<s16>(gc<u8>(0x805AC340));
  v3 = P(P(gc<u8>(0x8058BD90)));
  for ( i = 0; i < (u16)mem<s16>(gc<u8>(0x805AC340)) && a1 != mem<u16>(v3 + (2)); ++i )
    v3 += 4;
  if ( i == (u16)mem<s16>(gc<u8>(0x805AC340)) || (v5 = P(gc<u8>(0x8058BD90) + 2 * (4 * i)), v6 = (u16)(mem<u16>(v5 + (3)) - 1) == 0, --mem<u16>(v5 + (3)), !v6) )
  {
    hwEnableIrq();
    return 0;
  }
  else
  {
    v7 = v2 - (i + 1);
    v8 = P(P(gc<u8>(0x8058BD90) + 2 * (4 * i + 4)));
    if ( i + 1 < v2 )
    {
      v9 = v7 >> 3;
      if ( !(v7 >> 3) )
        goto LABEL_11;
      do
      {
        v10 = mem<u32>(reinterpret_cast<u8*>(v8) + 4);
        mem<u32>((u32)(v8) - 4 * (2)) = mem<u32>(v8);
        mem<u32>((u32)(v8) - 4 * (1)) = v10;
        v11 = mem<u32>(reinterpret_cast<u8*>(v8) + 12);
        mem<u32>(v8) = mem<u32>(reinterpret_cast<u8*>(v8) + 8);
        mem<u32>(reinterpret_cast<u8*>(v8) + 4) = P(v11);
        v12 = mem<u32>(reinterpret_cast<u8*>(v8) + 20);
        mem<u32>(reinterpret_cast<u8*>(v8) + 8) = P(mem<u32>(reinterpret_cast<u8*>(v8) + 16));
        mem<u32>(reinterpret_cast<u8*>(v8) + 12) = P(v12);
        v13 = mem<u32>(reinterpret_cast<u8*>(v8) + 28);
        mem<u32>(reinterpret_cast<u8*>(v8) + 16) = P(mem<u32>(reinterpret_cast<u8*>(v8) + 24));
        mem<u32>(reinterpret_cast<u8*>(v8) + 20) = P(v13);
        v14 = mem<u32>(reinterpret_cast<u8*>(v8) + 36);
        mem<u32>(reinterpret_cast<u8*>(v8) + 24) = P(mem<u32>(reinterpret_cast<u8*>(v8) + 32));
        mem<u32>(reinterpret_cast<u8*>(v8) + 28) = P(v14);
        v15 = mem<u32>(reinterpret_cast<u8*>(v8) + 44);
        mem<u32>(reinterpret_cast<u8*>(v8) + 32) = P(mem<u32>(reinterpret_cast<u8*>(v8) + 40));
        mem<u32>(reinterpret_cast<u8*>(v8) + 36) = P(v15);
        v16 = mem<u32>(reinterpret_cast<u8*>(v8) + 52);
        mem<u32>(reinterpret_cast<u8*>(v8) + 40) = P(mem<u32>(reinterpret_cast<u8*>(v8) + 48));
        mem<u32>(reinterpret_cast<u8*>(v8) + 44) = P(v16);
        v17 = mem<u32>(reinterpret_cast<u8*>(v8) + 60);
        mem<u32>(reinterpret_cast<u8*>(v8) + 48) = P(mem<u32>(reinterpret_cast<u8*>(v8) + 56));
        mem<u32>(reinterpret_cast<u8*>(v8) + 52) = P(v17);
        v8 += 32;
        --v9;
      }
      while ( v9 );
      v7 &= 7u;
      if ( v7 )
      {
LABEL_11:
        v18 = v7;
        do
        {
          v19 = mem<u32>(reinterpret_cast<u8*>(v8) + 4);
          mem<u32>((u32)(v8) - 4 * (2)) = mem<u32>(v8);
          mem<u32>((u32)(v8) - 4 * (1)) = v19;
          v8 += 4;
          --v18;
        }
        while ( v18 );
      }
    }
    --mem<s16>(gc<u8>(0x805AC340));
    hwEnableIrq();
    return 1;
  }
}

// 80214D24 dataInsertSDir
s32 dataInsertSDir(s32 a1, s32 a2) {
    u32* v2 = nullptr;
    s32 i = 0;
    u16* v6 = nullptr;
    u16 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    u16* v10 = nullptr;
    s32 v11 = 0;
    s32 v12 = 0;
    u32* v13 = nullptr;

  v2 = P(P(gc<u8>(0x8058FD90)));
  for ( i = 0; i < (u16)mem<s16>(gc<u8>(0x805AC348)) && mem<u32>(v2) != a1; ++i )
    v2 += 3;
  mem<s32>(gc<u8>(0x805AC344)) = P(a1);
  if ( i != (u16)mem<s16>(gc<u8>(0x805AC348)) )
    return 1;
  if ( (u16)mem<s16>(gc<u8>(0x805AC348)) >= 0x80u )
    return 0;
  hwDisableIrq();
  v6 = P((u16*)a1);
  v7 = 0;
  while ( mem<u16>(v6) != 0xFFFF )
  {
    ++v7;
    v6 += 16;
  }
  v8 = 0;
  if ( v7 )
  {
    if ( v7 > 8u )
    {
      while ( (u16)v8 < (u32)(u16)(v7 - 8) )
      {
        v9 = (32 * v8) & 0x1FFFE0;
        v8 += 8;
        v10 = P((u16*)(a1 + v9 + 2));
        mem<u16>(v10) = 0;
        mem<u16>(v10 + (16)) = 0;
        mem<u16>(v10 + (32)) = 0;
        mem<u16>(v10 + (48)) = 0;
        mem<u16>(v10 + (64)) = 0;
        mem<u16>(v10 + (80)) = 0;
        mem<u16>(v10 + (96)) = 0;
        mem<u16>(v10 + (112)) = 0;
      }
    }
    while ( (u16)v8 < (u32)v7 )
    {
      v11 = (32 * v8++) & 0x1FFFE0;
      mem<u16>(a1 + v11 + 2) = 0;
    }
  }
  v12 = 3 * (u16)mem<s16>(gc<u8>(0x805AC348))++;
  mem<s32>(gc<u8>(0x8058FD90) + 4 * (v12)) = P(a1);
  v13 = P(P(gc<u8>(0x8058FD90) + 4 * (v12)));
  mem<u16>(reinterpret_cast<u8*>(v13) + 8) = P(v7);
  mem<u32>(v13 + (1)) = P(a2);
  hwEnableIrq();
  return 1;
}

// 80214E8C dataRemoveSDir
s32 dataRemoveSDir(u16* a1) {
    u32* v1 = nullptr;
    s32 i = 0;
    u16* j = nullptr;
    s32 v5 = 0;
    u32* v6 = nullptr;
    u32 v7 = 0;
    u32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    u32 v17 = 0;
    s32 v18 = 0;

  v1 = P((unsigned __int16 **)(gc<u8>(0x8058FD90)));
  for ( i = 0; i < (u16)mem<s16>(gc<u8>(0x805AC348)) && mem<u32>(v1) != a1; ++i )
    v1 += 3;
  if ( i == (u16)mem<s16>(gc<u8>(0x805AC348)) )
    return 0;
  hwDisableIrq();
  for ( j = a1; ; j += 16 )
  {
    v5 = mem<u16>(j);
    if ( v5 == 0xFFFF || mem<u16>(j + (1)) )
      break;
  }
  if ( v5 != 0xFFFF )
  {
    hwEnableIrq();
    return 0;
  }
  v6 = P(P(gc<u8>(0x8058FD90) + 4 * (3 * i + 3)));
  v7 = (u16)mem<s16>(gc<u8>(0x805AC348)) - (i + 1);
  if ( i + 1 < (u16)mem<s16>(gc<u8>(0x805AC348)) )
  {
    v8 = v7 >> 3;
    if ( !(v7 >> 3) )
      goto LABEL_15;
    do
    {
      v9 = mem<u32>(v6 + (1));
      mem<u32>(v6 - (3)) = P(mem<u32>(v6));
      mem<u32>(v6 - (2)) = P(v9);
      mem<u32>(v6 - (1)) = P(mem<u32>(v6 + (2)));
      v10 = mem<u32>(v6 + (4));
      mem<u32>(v6) = P(mem<u32>(v6 + (3)));
      mem<u32>(v6 + (1)) = P(v10);
      mem<u32>(v6 + (2)) = P(mem<u32>(v6 + (5)));
      v11 = mem<u32>(v6 + (7));
      mem<u32>(v6 + (3)) = P(mem<u32>(v6 + (6)));
      mem<u32>(v6 + (4)) = P(v11);
      mem<u32>(v6 + (5)) = P(mem<u32>(v6 + (8)));
      v12 = mem<u32>(v6 + (10));
      mem<u32>(v6 + (6)) = P(mem<u32>(v6 + (9)));
      mem<u32>(v6 + (7)) = P(v12);
      mem<u32>(v6 + (8)) = P(mem<u32>(v6 + (11)));
      v13 = mem<u32>(v6 + (13));
      mem<u32>(v6 + (9)) = P(mem<u32>(v6 + (12)));
      mem<u32>(v6 + (10)) = P(v13);
      mem<u32>(v6 + (11)) = P(mem<u32>(v6 + (14)));
      v14 = mem<u32>(v6 + (16));
      mem<u32>(v6 + (12)) = P(mem<u32>(v6 + (15)));
      mem<u32>(v6 + (13)) = P(v14);
      mem<u32>(v6 + (14)) = P(mem<u32>(v6 + (17)));
      v15 = mem<u32>(v6 + (19));
      mem<u32>(v6 + (15)) = P(mem<u32>(v6 + (18)));
      mem<u32>(v6 + (16)) = P(v15);
      mem<u32>(v6 + (17)) = P(mem<u32>(v6 + (20)));
      v16 = mem<u32>(v6 + (22));
      mem<u32>(v6 + (18)) = P(mem<u32>(v6 + (21)));
      mem<u32>(v6 + (19)) = P(v16);
      mem<u32>(v6 + (20)) = P(mem<u32>(v6 + (23)));
      v6 += 24;
      --v8;
    }
    while ( v8 );
    v7 &= 7u;
    if ( v7 )
    {
LABEL_15:
      v17 = v7;
      do
      {
        v18 = mem<u32>(v6 + (1));
        mem<u32>(v6 - (3)) = P(mem<u32>(v6));
        mem<u32>(v6 - (2)) = P(v18);
        mem<u32>(v6 - (1)) = P(mem<u32>(v6 + (2)));
        v6 += 3;
        --v17;
      }
      while ( v17 );
    }
  }
  --mem<s16>(gc<u8>(0x805AC348));
  hwEnableIrq();
  return 1;
}

// 80215068 dataAddSampleReference
s32 dataAddSampleReference(u16 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, u32* a7) {
    BeFrame frame_(32);  // original stack layout
    auto v14 = frame_.ref<u32>(8);
    u32* v7 = nullptr;
    s32 v8 = 0;
    u16* v9 = nullptr;
    s32 v10 = 0;
    u16* i = nullptr;
    s32 v13 = 0;

  v7 = P((unsigned __int16 **)(gc<u8>(0x8058FD90)));
  v8 = a1;
  v9 = nullptr;
  v10 = (u16)mem<s16>(gc<u8>(0x805AC348));
  if ( mem<s16>(gc<u8>(0x805AC348)) )
  {
    do
    {
      for ( i = mem<u32>(v7); ; i += 16 )
      {
        v13 = mem<u16>(i);
        if ( v13 == 0xFFFF )
          break;
        if ( v13 == v8 )
        {
          if ( mem<u16>(i + (1)) )
          {
            ++mem<u16>(i + (1));
            return 1;
          }
          if ( (u16*)mem<s32>(gc<u8>(0x805AC344)) == mem<u32>(v7) )
          {
            v9 = P(i);
            a7 = P(v7);
          }
          break;
        }
      }
      v7 += 3;
      --v10;
    }
    while ( v10 );
  }
  mem<u32>(reinterpret_cast<u8*>(v9) + 8) = P((char*)mem<u32>(a7 + (1)) + mem<u32>(reinterpret_cast<u8*>(v9) + 4));
  v14 = P(v9 + 6);
  hwSaveSample((s32)(frame_ + 8), P((s32*)v9 + 2), a2);
  mem<u16>(v9 + (1)) = 1;
  return 1;
}

// 80215140 dataRemoveSampleReference
s32 dataRemoveSampleReference(u16 a1, s32 a2) {
    u32* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    u16* i = nullptr;
    s32 v7 = 0;

  v2 = P((unsigned __int16 **)(gc<u8>(0x8058FD90)));
  v3 = a1;
  v4 = (u16)mem<s16>(gc<u8>(0x805AC348));
  if ( mem<s16>(gc<u8>(0x805AC348)) )
  {
    while ( 2 )
    {
      for ( i = mem<u32>(v2); ; i += 16 )
      {
        v7 = mem<u16>(i);
        if ( v7 == 0xFFFF )
          break;
        if ( v7 == v3 && mem<u16>(i + (1)) )
        {
          if ( !--mem<u16>(i + (1)) )
            hwRemoveSample((s32)(i + 6), P(mem<u32>(reinterpret_cast<u8*>(i) + 8)), a2);
          return 1;
        }
      }
      v2 += 3;
      if ( --v4 )
        continue;
      break;
    }
  }
  return 0;
}

// 802151DC dataInsertFX
s32 dataInsertFX(u16 a1, u8* a2, u16 a3) {
    u16* v3 = nullptr;
    s32 i = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    u16* v10 = nullptr;
    s32 v11 = 0;
    s32 v12 = 0;

  v3 = P(P(gc<u8>(0x80590390)));
  for ( i = 0; i < (u16)mem<s16>(gc<u8>(0x805AC338)) && a1 != mem<u16>(v3); ++i )
    v3 += 6;
  if ( i != (u16)mem<s16>(gc<u8>(0x805AC338)) )
  {
    ++mem<s16>(gc<u8>(0x80590390) + 2 * (6 * i + 2));
    return 0;
  }
  if ( (u16)mem<s16>(gc<u8>(0x805AC338)) >= 0x80u )
    return 0;
  hwDisableIrq();
  v8 = a3;
  v9 = 6 * (u16)mem<s16>(gc<u8>(0x805AC338));
  mem<s16>(gc<u8>(0x80590390) + 2 * (v9)) = P(a1);
  v10 = P(P(gc<u8>(0x80590390) + 2 * (v9)));
  mem<u16>(v10 + (1)) = P(a3);
  mem<u32>(reinterpret_cast<u8*>(v10) + 8) = P(a2);
  mem<u16>(v10 + (2)) = 1;
  if ( a3 )
  {
    v11 = a3 >> 3;
    if ( !v11 )
      goto LABEL_11;
    do
    {
      a2[9] = 31;
      a2[19] = 31;
      a2[29] = 31;
      a2[39] = 31;
      a2[49] = 31;
      a2[59] = 31;
      a2[69] = 31;
      a2[79] = 31;
      a2 += 80;
      --v11;
    }
    while ( v11 );
    v8 = a3 & 7;
    if ( (a3 & 7) != 0 )
    {
LABEL_11:
      v12 = v8;
      do
      {
        a2[9] = 31;
        a2 += 10;
        --v12;
      }
      while ( v12 );
    }
  }
  ++mem<s16>(gc<u8>(0x805AC338));
  hwEnableIrq();
  return 1;
}

// 8021531C dataRemoveFX
s32 dataRemoveFX(s16 a1) {
    u16* v1 = nullptr;
    s32 i = 0;
    u16* v3 = nullptr;
    u32* v4 = nullptr;
    u32 v5 = 0;
    u32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    u32 v15 = 0;
    s32 v16 = 0;

  v1 = P(P(gc<u8>(0x80590390)));
  for ( i = 0; i < (u16)mem<s16>(gc<u8>(0x805AC338)) && a1 != mem<u16>(v1); ++i )
    v1 += 6;
  if ( i == (u16)mem<s16>(gc<u8>(0x805AC338)) )
    return 0;
  v3 = P(P(gc<u8>(0x80590390) + 2 * (6 * i)));
  if ( !--mem<u16>(v3 + (2)) )
  {
    hwDisableIrq();
    v4 = P(P(gc<u8>(0x80590390) + 2 * (6 * i + 6)));
    v5 = (u16)mem<s16>(gc<u8>(0x805AC338)) - (i + 1);
    if ( i + 1 < (u16)mem<s16>(gc<u8>(0x805AC338)) )
    {
      v6 = v5 >> 3;
      if ( !(v5 >> 3) )
        goto LABEL_11;
      do
      {
        v7 = mem<u32>(v4 + (1));
        mem<u32>(v4 - (3)) = P(mem<u32>(v4));
        mem<u32>(v4 - (2)) = P(v7);
        mem<u32>(v4 - (1)) = P(mem<u32>(v4 + (2)));
        v8 = mem<u32>(v4 + (4));
        mem<u32>(v4) = P(mem<u32>(v4 + (3)));
        mem<u32>(v4 + (1)) = P(v8);
        mem<u32>(v4 + (2)) = P(mem<u32>(v4 + (5)));
        v9 = mem<u32>(v4 + (7));
        mem<u32>(v4 + (3)) = P(mem<u32>(v4 + (6)));
        mem<u32>(v4 + (4)) = P(v9);
        mem<u32>(v4 + (5)) = P(mem<u32>(v4 + (8)));
        v10 = mem<u32>(v4 + (10));
        mem<u32>(v4 + (6)) = P(mem<u32>(v4 + (9)));
        mem<u32>(v4 + (7)) = P(v10);
        mem<u32>(v4 + (8)) = P(mem<u32>(v4 + (11)));
        v11 = mem<u32>(v4 + (13));
        mem<u32>(v4 + (9)) = P(mem<u32>(v4 + (12)));
        mem<u32>(v4 + (10)) = P(v11);
        mem<u32>(v4 + (11)) = P(mem<u32>(v4 + (14)));
        v12 = mem<u32>(v4 + (16));
        mem<u32>(v4 + (12)) = P(mem<u32>(v4 + (15)));
        mem<u32>(v4 + (13)) = P(v12);
        mem<u32>(v4 + (14)) = P(mem<u32>(v4 + (17)));
        v13 = mem<u32>(v4 + (19));
        mem<u32>(v4 + (15)) = P(mem<u32>(v4 + (18)));
        mem<u32>(v4 + (16)) = P(v13);
        mem<u32>(v4 + (17)) = P(mem<u32>(v4 + (20)));
        v14 = mem<u32>(v4 + (22));
        mem<u32>(v4 + (18)) = P(mem<u32>(v4 + (21)));
        mem<u32>(v4 + (19)) = P(v14);
        mem<u32>(v4 + (20)) = P(mem<u32>(v4 + (23)));
        v4 += 24;
        --v6;
      }
      while ( v6 );
      v5 &= 7u;
      if ( v5 )
      {
LABEL_11:
        v15 = v5;
        do
        {
          v16 = mem<u32>(v4 + (1));
          mem<u32>(v4 - (3)) = P(mem<u32>(v4));
          mem<u32>(v4 - (2)) = P(v16);
          mem<u32>(v4 - (1)) = P(mem<u32>(v4 + (2)));
          v4 += 3;
          --v15;
        }
        while ( v15 );
      }
    }
    --mem<s16>(gc<u8>(0x805AC338));
    hwEnableIrq();
  }
  return 1;
}

// 802154E8 dataInsertMacro
s32 dataInsertMacro(u32 a1, s32 a2) {
    u32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 i = 0;
    u16* v10 = nullptr;
    u16* v12 = nullptr;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    char* v17 = nullptr;
    s32 v18 = 0;
    char* v19 = nullptr;
    s32 v20 = 0;
    char* v21 = nullptr;
    s32 v22 = 0;
    char* v23 = nullptr;
    s32 v24 = 0;
    char* v25 = nullptr;
    s32 v26 = 0;
    char* v27 = nullptr;
    s32 v28 = 0;
    char* v29 = nullptr;
    s32 v30 = 0;
    u16* v31 = nullptr;
    u32 v32 = 0;
    bool v33 = 0;
    u32 v34 = 0;
    s32 v35 = 0;
    s32 v36 = 0;
    s32 v37 = 0;
    s32 v38 = 0;
    s32 v39 = 0;
    s32 v40 = 0;
    s32 v41 = 0;
    s32 v42 = 0;
    u32 v43 = 0;
    s32 v44 = 0;
    s16 v45 = 0;
    u16* v46 = nullptr;
    s16 v47 = 0;

  hwDisableIrq();
  v4 = (a1 >> 4) & 0xFFC;
  v5 = mem<u16>((char*)(gc<u8>(0x80590990)) + v4);
  if ( mem<u16>((char*)(gc<u8>(0x80590990)) + v4) )
  {
    v7 = mem<u16>((char*)(gc<u8>(0x80590990)) + v4 + 2);
    for ( i = 0; i < v5 && mem<s16>(gc<u8>(0x80591190) + 2 * (4 * v7 + 2 + 4 * i)) < (u32)(u16)a1; ++i )
      ;
    if ( i >= v5 )
    {
      v8 = v7 + i;
    }
    else
    {
      v8 = v7 + i;
      v10 = P(P(gc<u8>(0x80591190) + 2 * (4 * v7 + 4 * i)));
      if ( (u16)a1 == mem<u16>(v10 + (2)) )
      {
        ++mem<u16>(v10 + (3));
        hwEnableIrq();
        return 0;
      }
    }
  }
  else
  {
    v6 = (u16)mem<s16>(gc<u8>(0x805AC33A));
    mem<u16>((char*)(gc<u8>(0x80590990)) + v4 + 2) = P(mem<s16>(gc<u8>(0x805AC33A)));
    v7 = v6;
    v8 = v6;
  }
  v12 = P(P(gc<u8>(0x80590990)));
  v13 = 0;
  v14 = 64;
  do
  {
    v15 = (u16)mem<u16>(v12 + (1));
    if ( v15 > v7 )
      mem<u16>(v12 + (1)) = P(v15 + 1);
    v16 = (u16)mem<u16>(v12 + (3));
    v17 = P((char*)(v12 + 2));
    if ( v16 > v7 )
      mem<u16>(reinterpret_cast<u8*>(v17) + 2) = P(v16 + 1);
    v18 = mem<u16>(reinterpret_cast<u8*>(v17) + 6);
    v19 = P(v17 + 4);
    if ( v18 > v7 )
      mem<u16>(reinterpret_cast<u8*>(v19) + 2) = P(v18 + 1);
    v20 = mem<u16>(reinterpret_cast<u8*>(v19) + 6);
    v21 = P(v19 + 4);
    if ( v20 > v7 )
      mem<u16>(reinterpret_cast<u8*>(v21) + 2) = P(v20 + 1);
    v22 = mem<u16>(reinterpret_cast<u8*>(v21) + 6);
    v23 = P(v21 + 4);
    if ( v22 > v7 )
      mem<u16>(reinterpret_cast<u8*>(v23) + 2) = P(v22 + 1);
    v24 = mem<u16>(reinterpret_cast<u8*>(v23) + 6);
    v25 = P(v23 + 4);
    if ( v24 > v7 )
      mem<u16>(reinterpret_cast<u8*>(v25) + 2) = P(v24 + 1);
    v26 = mem<u16>(reinterpret_cast<u8*>(v25) + 6);
    v27 = P(v25 + 4);
    if ( v26 > v7 )
      mem<u16>(reinterpret_cast<u8*>(v27) + 2) = P(v26 + 1);
    v28 = mem<u16>(reinterpret_cast<u8*>(v27) + 6);
    v29 = P(v27 + 4);
    if ( v28 > v7 )
      mem<u16>(reinterpret_cast<u8*>(v29) + 2) = P(v28 + 1);
    v12 = P(v29 + 4);
    v13 += 7;
    --v14;
  }
  while ( v14 );
  v30 = (u16)mem<s16>(gc<u8>(0x805AC33A)) - 1;
  v31 = P(P(gc<u8>(0x80591190) + 2 * (4 * v30)));
  v33 = v30 < v8;
  v32 = (u16)mem<s16>(gc<u8>(0x805AC33A)) - v8;
  if ( !v33 )
  {
    v34 = v32 >> 3;
    if ( !(v32 >> 3) )
      goto LABEL_33;
    do
    {
      v35 = mem<u32>(reinterpret_cast<u8*>(v31) + 4);
      mem<u32>(reinterpret_cast<u8*>(v31) + 8) = P(mem<u32>(v31));
      mem<u32>(reinterpret_cast<u8*>(v31) + 12) = P(v35);
      v36 = mem<u32>((u32)(v31) - 4 * (1));
      mem<u32>(v31) = mem<u32>((u32)(v31) - 4 * (2));
      mem<u32>(reinterpret_cast<u8*>(v31) + 4) = P(v36);
      v37 = mem<u32>((u32)(v31) - 4 * (3));
      mem<u32>((u32)(v31) - 4 * (2)) = mem<u32>((u32)(v31) - 4 * (4));
      mem<u32>((u32)(v31) - 4 * (1)) = v37;
      v38 = mem<u32>((u32)(v31) - 4 * (5));
      mem<u32>((u32)(v31) - 4 * (4)) = mem<u32>((u32)(v31) - 4 * (6));
      mem<u32>((u32)(v31) - 4 * (3)) = v38;
      v39 = mem<u32>((u32)(v31) - 4 * (7));
      mem<u32>((u32)(v31) - 4 * (6)) = mem<u32>((u32)(v31) - 4 * (8));
      mem<u32>((u32)(v31) - 4 * (5)) = v39;
      v40 = mem<u32>((u32)(v31) - 4 * (9));
      mem<u32>((u32)(v31) - 4 * (8)) = mem<u32>((u32)(v31) - 4 * (10));
      mem<u32>((u32)(v31) - 4 * (7)) = v40;
      v41 = mem<u32>((u32)(v31) - 4 * (11));
      mem<u32>((u32)(v31) - 4 * (10)) = mem<u32>((u32)(v31) - 4 * (12));
      mem<u32>((u32)(v31) - 4 * (9)) = v41;
      v42 = mem<u32>((u32)(v31) - 4 * (13));
      mem<u32>((u32)(v31) - 4 * (12)) = mem<u32>((u32)(v31) - 4 * (14));
      mem<u32>((u32)(v31) - 4 * (11)) = v42;
      v31 -= 32;
      --v34;
    }
    while ( v34 );
    v32 &= 7u;
    if ( v32 )
    {
LABEL_33:
      v43 = v32;
      do
      {
        v44 = mem<u32>(reinterpret_cast<u8*>(v31) + 4);
        mem<u32>(reinterpret_cast<u8*>(v31) + 8) = P(mem<u32>(v31));
        mem<u32>(reinterpret_cast<u8*>(v31) + 12) = P(v44);
        v31 -= 4;
        --v43;
      }
      while ( v43 );
    }
  }
  v45 = mem<u16>((char*)(gc<u8>(0x80590990)) + v4);
  v46 = P(P(gc<u8>(0x80591190) + 2 * (4 * v8)));
  v47 = mem<s16>(gc<u8>(0x805AC33A));
  mem<u16>(v46 + (2)) = P(a1);
  mem<u32>(v46) = a2;
  mem<u16>(v46 + (3)) = 1;
  mem<u16>((char*)(gc<u8>(0x80590990)) + v4) = P(v45 + 1);
  mem<s16>(gc<u8>(0x805AC33A)) = P(v47 + 1);
  hwEnableIrq();
  return 1;
}

// 802157D4 dataRemoveMacro
s32 dataRemoveMacro(u32 a1) {
    u32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 i = 0;
    s32 v6 = 0;
    u16* v7 = nullptr;
    u32 v9 = 0;
    u16* v10 = nullptr;
    u32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    u32 v20 = 0;
    s32 v21 = 0;
    u16* v22 = nullptr;
    s32 v23 = 0;
    s32 v24 = 0;
    s32 v25 = 0;
    s32 v26 = 0;
    char* v27 = nullptr;
    s32 v28 = 0;
    char* v29 = nullptr;
    s32 v30 = 0;
    char* v31 = nullptr;
    s32 v32 = 0;
    char* v33 = nullptr;
    s32 v34 = 0;
    char* v35 = nullptr;
    s32 v36 = 0;
    char* v37 = nullptr;
    s32 v38 = 0;
    char* v39 = nullptr;
    s16 v40 = 0;

  hwDisableIrq();
  v2 = (a1 >> 4) & 0xFFC;
  v3 = mem<u16>((char*)(gc<u8>(0x80590990)) + v2);
  if ( mem<u16>((char*)(gc<u8>(0x80590990)) + v2) )
  {
    v4 = mem<u16>((char*)(gc<u8>(0x80590990)) + v2 + 2);
    for ( i = 0; i < v3 && (u16)a1 != mem<s16>(gc<u8>(0x80591190) + 2 * (4 * v4 + 2 + 4 * i)); ++i )
      ;
    if ( i < v3 )
    {
      v6 = v4 + i;
      v7 = P(P(gc<u8>(0x80591190) + 2 * (4 * v6)));
      if ( --mem<u16>(v7 + (3)) == 0 )
      {
        v9 = (u16)mem<s16>(gc<u8>(0x805AC33A)) - (v6 + 1);
        v10 = P(P(gc<u8>(0x80591190) + 2 * (4 * v6 + 4)));
        if ( v6 + 1 < (u16)mem<s16>(gc<u8>(0x805AC33A)) )
        {
          v11 = v9 >> 3;
          if ( !(v9 >> 3) )
            goto LABEL_12;
          do
          {
            v12 = mem<u32>(reinterpret_cast<u8*>(v10) + 4);
            mem<u32>((u32)(v10) - 4 * (2)) = mem<u32>(v10);
            mem<u32>((u32)(v10) - 4 * (1)) = v12;
            v13 = mem<u32>(reinterpret_cast<u8*>(v10) + 12);
            mem<u32>(v10) = mem<u32>(reinterpret_cast<u8*>(v10) + 8);
            mem<u32>(reinterpret_cast<u8*>(v10) + 4) = P(v13);
            v14 = mem<u32>(reinterpret_cast<u8*>(v10) + 20);
            mem<u32>(reinterpret_cast<u8*>(v10) + 8) = P(mem<u32>(reinterpret_cast<u8*>(v10) + 16));
            mem<u32>(reinterpret_cast<u8*>(v10) + 12) = P(v14);
            v15 = mem<u32>(reinterpret_cast<u8*>(v10) + 28);
            mem<u32>(reinterpret_cast<u8*>(v10) + 16) = P(mem<u32>(reinterpret_cast<u8*>(v10) + 24));
            mem<u32>(reinterpret_cast<u8*>(v10) + 20) = P(v15);
            v16 = mem<u32>(reinterpret_cast<u8*>(v10) + 36);
            mem<u32>(reinterpret_cast<u8*>(v10) + 24) = P(mem<u32>(reinterpret_cast<u8*>(v10) + 32));
            mem<u32>(reinterpret_cast<u8*>(v10) + 28) = P(v16);
            v17 = mem<u32>(reinterpret_cast<u8*>(v10) + 44);
            mem<u32>(reinterpret_cast<u8*>(v10) + 32) = P(mem<u32>(reinterpret_cast<u8*>(v10) + 40));
            mem<u32>(reinterpret_cast<u8*>(v10) + 36) = P(v17);
            v18 = mem<u32>(reinterpret_cast<u8*>(v10) + 52);
            mem<u32>(reinterpret_cast<u8*>(v10) + 40) = P(mem<u32>(reinterpret_cast<u8*>(v10) + 48));
            mem<u32>(reinterpret_cast<u8*>(v10) + 44) = P(v18);
            v19 = mem<u32>(reinterpret_cast<u8*>(v10) + 60);
            mem<u32>(reinterpret_cast<u8*>(v10) + 48) = P(mem<u32>(reinterpret_cast<u8*>(v10) + 56));
            mem<u32>(reinterpret_cast<u8*>(v10) + 52) = P(v19);
            v10 += 32;
            --v11;
          }
          while ( v11 );
          v9 &= 7u;
          if ( v9 )
          {
LABEL_12:
            v20 = v9;
            do
            {
              v21 = mem<u32>(reinterpret_cast<u8*>(v10) + 4);
              mem<u32>((u32)(v10) - 4 * (2)) = mem<u32>(v10);
              mem<u32>((u32)(v10) - 4 * (1)) = v21;
              v10 += 4;
              --v20;
            }
            while ( v20 );
          }
        }
        v22 = P(P(gc<u8>(0x80590990)));
        v23 = 0;
        v24 = 64;
        do
        {
          v25 = (u16)mem<u16>(v22 + (1));
          if ( v25 > v4 )
            mem<u16>(v22 + (1)) = P(v25 - 1);
          v26 = (u16)mem<u16>(v22 + (3));
          v27 = P((char*)(v22 + 2));
          if ( v26 > v4 )
            mem<u16>(reinterpret_cast<u8*>(v27) + 2) = P(v26 - 1);
          v28 = mem<u16>(reinterpret_cast<u8*>(v27) + 6);
          v29 = P(v27 + 4);
          if ( v28 > v4 )
            mem<u16>(reinterpret_cast<u8*>(v29) + 2) = P(v28 - 1);
          v30 = mem<u16>(reinterpret_cast<u8*>(v29) + 6);
          v31 = P(v29 + 4);
          if ( v30 > v4 )
            mem<u16>(reinterpret_cast<u8*>(v31) + 2) = P(v30 - 1);
          v32 = mem<u16>(reinterpret_cast<u8*>(v31) + 6);
          v33 = P(v31 + 4);
          if ( v32 > v4 )
            mem<u16>(reinterpret_cast<u8*>(v33) + 2) = P(v32 - 1);
          v34 = mem<u16>(reinterpret_cast<u8*>(v33) + 6);
          v35 = P(v33 + 4);
          if ( v34 > v4 )
            mem<u16>(reinterpret_cast<u8*>(v35) + 2) = P(v34 - 1);
          v36 = mem<u16>(reinterpret_cast<u8*>(v35) + 6);
          v37 = P(v35 + 4);
          if ( v36 > v4 )
            mem<u16>(reinterpret_cast<u8*>(v37) + 2) = P(v36 - 1);
          v38 = mem<u16>(reinterpret_cast<u8*>(v37) + 6);
          v39 = P(v37 + 4);
          if ( v38 > v4 )
            mem<u16>(reinterpret_cast<u8*>(v39) + 2) = P(v38 - 1);
          v22 = P(v39 + 4);
          v23 += 7;
          --v24;
        }
        while ( v24 );
        v40 = mem<s16>(gc<u8>(0x805AC33A)) - 1;
        --mem<u16>((char*)(gc<u8>(0x80590990)) + v2);
        mem<s16>(gc<u8>(0x805AC33A)) = P(v40);
      }
    }
  }
  hwEnableIrq();
  return 0;
}

// 80215A58 sub_80215A58
s32 sub_80215A58(s32 a1, s32 a2) {
  return mem<u16>(a1 + 4) - mem<u16>(a2 + 4);
}

// 80215A68 sub_80215A68
s32 sub_80215A68(u32 a1) {
    u32 v1 = 0;
    s32 v2 = 0;
    s32 v3 = 0;
    s32* v4 = nullptr;

  v1 = (a1 >> 4) & 0xFFC;
  v2 = mem<u16>((char*)(gc<u8>(0x80590990)) + v1);
  mem<s32>(gc<u8>(0x805AC330)) = P((u16)a1 >> 6);
  if ( v2 && (v3 = mem<u16>((char*)(gc<u8>(0x80590990)) + v1 + 2), mem<s32>(gc<u8>(0x805AC334)) = v3, mem<s16>(gc<u8>(0x805AC32C)) = a1, v4 = (s32*)sndBSearch(P(gc<u8>(0x805AC328)), P(gc<u8>(0x80591190) + 2 * (4 * v3)), v2, 8, 0x80215A58u), (mem<s32>(gc<u8>(0x805AC324)) = (s32)v4) != 0) )
  {
    return mem<s32>(v4);
  }
  else
  {
    return 0;
  }
}

// 80215AF4 sub_80215AF4
s32 sub_80215AF4(u16* a1, u16* a2) {
  return mem<u16>(a1) - mem<u16>(a2);
}

// 80215B04 sub_80215B04
s32 sub_80215B04(s16 a1, s32 a2) {
    u32* v3 = nullptr;
    s32 i = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 result = 0;
  mem<s16>(gc<u8>(0x80595190)) = P(a1);
  v3 = P(P(gc<u8>(0x8058FD90)));
  for ( i = 0; ; ++i )
  {
    if ( i >= (u16)mem<s16>(gc<u8>(0x805AC348)) )
    {
      result = -1;
      goto LABEL_11;
    }
    v5 = sndBSearch(P(gc<u8>(0x80595190)), P(mem<u32>(v3)), mem<u16>(reinterpret_cast<u8*>(v3) + 8), 32, 0x80215AF4u);
    mem<s32>(gc<u8>(0x805AC320)) = P(v5);
    if ( v5 )
    {
      if ( mem<u16>(v5 + 2) )
        break;
    }
    v3 += 3;
  }
  mem<s32>(gc<u8>(0x805AC31C)) = P(v5 + 12);
  mem<u32>(a2) = mem<u32>(v5 + 12);
  mem<u32>(a2 + 4) = P(mem<u32>(mem<s32>(gc<u8>(0x805AC320)) + 8));
  mem<u32>(a2 + 12) = 0;
  mem<u32>(a2 + 20) = P(mem<u32>(mem<s32>(gc<u8>(0x805AC31C)) + 8));
  mem<u32>(a2 + 16) = P(mem<u32>(mem<s32>(gc<u8>(0x805AC31C)) + 4) & 0xFFFFFF);
  mem<u32>(a2 + 24) = P(mem<u32>(mem<s32>(gc<u8>(0x805AC31C)) + 12));
  mem<u8>(a2 + 28) = P(hibyte(mem<u32>(mem<s32>(gc<u8>(0x805AC31C)) + 4)));
  v6 = mem<u32>(mem<s32>(gc<u8>(0x805AC320)) + 28);
  if ( v6 )
    mem<u32>(a2 + 8) = P(v6 + mem<s32>(gc<u8>(0x8058FD90) + 4 * (3 * i)));
  else
    mem<u32>(a2 + 8) = 0;
  result = 0;
LABEL_11:
  return result;
}

// 80215C34 sub_80215C34
s32 sub_80215C34(s32 a1, s32 a2) {
  return mem<u16>(a1 + 4) - mem<u16>(a2 + 4);
}

// 80215C44 sub_80215C44
s32 sub_80215C44(s16 a1) {
    s32* v1 = nullptr;

  mem<s16>(gc<u8>(0x805AC318)) = P(a1);
  v1 = P((s32*)sndBSearch(P(gc<u8>(0x805AC314)), mem<s16>(gc<u8>(0x8058BD90)), (u16)mem<s16>(gc<u8>(0x805AC340)), 8, 0x80215C34u));
  mem<s32>(gc<u8>(0x805AC310)) = P((s32)v1);
  if ( v1 )
    return mem<s32>(v1);
  else
    return 0;
}

// 80215CA0 sub_80215CA0
s32 sub_80215CA0(s16 a1) {
    s32* v1 = nullptr;

  mem<s16>(gc<u8>(0x805AC30C)) = P(a1);
  v1 = P((s32*)sndBSearch(P(gc<u8>(0x805AC308)), P(gc<u8>(0x8058A990)), (u16)mem<s16>(gc<u8>(0x805AC33E)), 8, 0x80215C34u));
  mem<s32>(gc<u8>(0x805AC304)) = P((s32)v1);
  if ( v1 )
    return mem<s32>(v1);
  else
    return 0;
}

// 80215CFC sub_80215CFC
s32 sub_80215CFC(s32 a1, s32 a2) {
  return mem<u16>(a1 + 4) - mem<u16>(a2 + 4);
}

// 80215D0C dataGetMacro
s32 dataGetMacro(s16 a1, u16* a2) {
    s32 v3 = 0;

  mem<s16>(gc<u8>(0x805951B4)) = P(a1);
  v3 = sndBSearch(P(gc<u8>(0x805951B0)), P(gc<u8>(0x8058B190)), (u16)mem<s16>(gc<u8>(0x805AC33C)), 12, 0x80215CFCu);
  mem<s32>(gc<u8>(0x805AC300)) = P(v3);
  if ( !v3 )
    return 0;
  mem<u16>(a2) = P(mem<u16>(v3 + 6));
  return mem<u32>(mem<s32>(gc<u8>(0x805AC300)));
}

// 80215D88 sub_80215D88
s32 sub_80215D88(u16* a1, u16* a2) {
  return mem<u16>(a1) - mem<u16>(a2);
}

// 80215D98 dataGetFX
s32 dataGetFX(s16 a1) {
    u16* v1 = nullptr;
    s32 v2 = 0;
    s32 result = 0;

  v1 = P(P(gc<u8>(0x80590390)));
  v2 = 0;
  mem<s16>(gc<u8>(0x805951BC)) = P(a1);
  while ( v2 < (u16)mem<s16>(gc<u8>(0x805AC338)) )
  {
    result = sndBSearch(P(gc<u8>(0x805951BC)), P(mem<u32>(reinterpret_cast<u8*>(v1) + 8)), (u16)mem<u16>(v1 + (1)), 10, 0x80215D88u);
    if ( result )
      return result;
    v1 += 6;
    ++v2;
  }
  return 0;
}

// 80215E34 dataInit
s32 dataInit(s32 a1, s32 a2) {
    u16* v2 = nullptr;
    s32 v3 = 0;

  mem<s16>(gc<u8>(0x805AC348)) = 0;
  mem<s16>(gc<u8>(0x805AC340)) = 0;
  mem<s16>(gc<u8>(0x805AC33E)) = 0;
  mem<s16>(gc<u8>(0x805AC33C)) = 0;
  mem<s16>(gc<u8>(0x805AC338)) = 0;
  mem<s16>(gc<u8>(0x805AC33A)) = 0;
  v2 = P(P(gc<u8>(0x80590990)));
  v3 = 32;
  do
  {
    mem<u16>(v2) = 0;
    mem<u16>(v2 + (1)) = 0;
    mem<u16>(v2 + (2)) = 0;
    mem<u16>(v2 + (3)) = 0;
    mem<u16>(v2 + (4)) = 0;
    mem<u16>(v2 + (5)) = 0;
    mem<u16>(v2 + (6)) = 0;
    mem<u16>(v2 + (7)) = 0;
    mem<u16>(v2 + (8)) = 0;
    mem<u16>(v2 + (9)) = 0;
    mem<u16>(v2 + (10)) = 0;
    mem<u16>(v2 + (11)) = 0;
    mem<u16>(v2 + (12)) = 0;
    mem<u16>(v2 + (13)) = 0;
    mem<u16>(v2 + (14)) = 0;
    mem<u16>(v2 + (15)) = 0;
    mem<u16>(v2 + (16)) = 0;
    mem<u16>(v2 + (17)) = 0;
    mem<u16>(v2 + (18)) = 0;
    mem<u16>(v2 + (19)) = 0;
    mem<u16>(v2 + (20)) = 0;
    mem<u16>(v2 + (21)) = 0;
    mem<u16>(v2 + (22)) = 0;
    mem<u16>(v2 + (23)) = 0;
    mem<u16>(v2 + (24)) = 0;
    mem<u16>(v2 + (25)) = 0;
    mem<u16>(v2 + (26)) = 0;
    mem<u16>(v2 + (27)) = 0;
    mem<u16>(v2 + (28)) = 0;
    mem<u16>(v2 + (29)) = 0;
    mem<u16>(v2 + (30)) = 0;
    mem<u16>(v2 + (31)) = 0;
    v2 += 32;
    --v3;
  }
  while ( v3 );
  return hwInitSampleMem(a1, a2);
}

// 80215F18 dataExit
s32 dataExit() {
  return hwExitSampleMem();
}

// 80215F38 mcmdWait
s32 mcmdWait(u32* a1, u32* a2) {
    BeFrame frame_(32);  // original stack layout
    auto v16 = frame_.array<u32>(8);
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s64 v10 = 0;
    bool v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    bool v14 = 0;
    u64 v15 = 0;

  v16[0] = hiword(mem<u32>(a2 + (1)));
  if ( !v16[0] )
    return 0;
  if ( ((mem<u32>(a2) >> 8) & 1) != 0 )
  {
    v4 = mem<u32>(a1 + (69));
    v5 = mem<u32>(a1 + (70));
    if ( (v5 & 8) != 0 )
    {
      if ( (v4 & 0x100) == 0 )
        return 0;
      mem<u32>(a1 + (70)) = P(v5);
      mem<u32>(a1 + (69)) = P(v4 | 0x400);
    }
    mem<u32>(a1 + (70)) |= 4u;
  }
  else
  {
    v7 = mem<u32>(a1 + (69));
    mem<u32>(a1 + (70)) &= ~4u;
    mem<u32>(a1 + (69)) = P(v7);
  }
  if ( (mem<u32>(a2) & 0x1000000) != 0 )
  {
    if ( (mem<u32>(a1 + (70)) & 0x20) == 0 && !hwIsActive((u8)mem<u32>(a1 + (61))) )
      return 0;
    mem<u32>(a1 + (70)) |= 0x40000u;
  }
  else
  {
    v8 = mem<u32>(a1 + (69));
    mem<u32>(a1 + (70)) &= ~0x40000u;
    mem<u32>(a1 + (69)) = P(v8);
  }
  if ( (mem<u32>(a2) & 0x10000) != 0 )
    v16[0] = (u16)sndRand() % v16[0];
  if ( v16[0] == 0xFFFF )
  {
    mem<u32>(a1 + (39)) = -1;
    mem<u32>(a1 + (38)) = -1;
  }
  else
  {
    v9 = (mem<u32>(a2 + (1)) >> 8) & 1;
    if ( v9 )
      sndConvertMs(P(v16));
    else
      sndConvertTicks(P(v16), (s32)a1);
    if ( v9 )
    {
      if ( (mem<u32>(a2 + (1)) & 1) != 0 )
      {
        v10 = mem<u64>(reinterpret_cast<u8*>(a1) + 144);
        v11 = __CFADD__((u32)v10, v16[0]);
        mem<u32>(a1 + (39)) = P(v10 + v16[0]);
      }
      else
      {
        v10 = mem<u64>(gc<u8>(0x805AC358));
        v11 = __CFADD__((u32)mem<u64>(gc<u8>(0x805AC358)), v16[0]);
        mem<u32>(a1 + (39)) = P(mem<u64>(gc<u8>(0x805AC358)) + v16[0]);
      }
      mem<u32>(a1 + (38)) = P((u32)((u64)(v10) >> 32) + v11);
    }
    else if ( (mem<u32>(a2 + (1)) & 1) != 0 )
    {
      mem<u32>(a1 + (39)) = P(v16[0]);
      mem<u32>(a1 + (38)) = 0;
    }
    else
    {
      v12 = mem<u32>(a1 + (41));
      v13 = mem<u32>(a1 + (40));
      v14 = __CFADD__(v12, v16[0]);
      mem<u32>(a1 + (39)) = P(v12 + v16[0]);
      mem<u32>(a1 + (38)) = P(v13 + v14);
    }
    v15 = mem<u64>(reinterpret_cast<u8*>(a1) + 152);
    if ( mem<u64>(gc<u8>(0x805AC358)) >= v15 )
    {
      mem<u64>(reinterpret_cast<u8*>(a1) + 160) = v15;
      mem<u32>(a1 + (39)) = 0;
      mem<u32>(a1 + (38)) = 0;
    }
  }
  if ( !mem<u64>(reinterpret_cast<u8*>(a1) + 152) )
    return 0;
  if ( mem<u64>(reinterpret_cast<u8*>(a1) + 152) != -1 )
    TimeQueueAdd((s32)a1);
  macMakeInactive((s32)a1, 1);
  return 1;
}

// 80216228 mcmdGosub
s32 mcmdGosub(s32 a1, u32* a2) {
    s32 v4 = 0;
    u32 v5 = 0;
    s32 v6 = 0;

  v4 = sub_80215A68(hiword(mem<u32>(a2)));
  if ( v4 )
  {
    mem<u8>(a1 + 141) = P((mem<u8>(a1 + 141) + 1) & 3);
    mem<u32>(a1 + 8 * mem<u8>(a1 + 141) + 108) = P(mem<u32>(a1 + 52));
    mem<u32>(a1 + 8 * mem<u8>(a1 + 141) + 112) = P(mem<u32>(a1 + 56));
    v5 = (u8)++mem<u8>(a1 + 140);
    if ( v5 > 4 )
      mem<u8>(a1 + 140) = 4;
    mem<u32>(a1 + 52) = P(v4);
    v6 = v4 + ((8 * mem<u32>(a2 + (1))) & 0x7FFF8);
    mem<u32>(a1 + 56) = P(v6);
    return 0;
  }
  else
  {
    vidRemoveVoiceReferences(P((u32*)a1));
    voiceFree(a1);
    return 1;
  }
}

// 802162F8 mcmdLoop
s32 mcmdLoop(s32 a1, u32* a2) {
    s32 v4 = 0;
    s32 result = 0;
    bool v6 = 0;

  if ( mem<u16>(a1 + 170) )
  {
    if ( mem<u16>(a1 + 170) != 0xFFFF )
    {
LABEL_8:
      result = mem<u16>(a1 + 170) - 1;
      v6 = (u16)(mem<u16>(a1 + 170) - 1) == 0;
      mem<u16>(a1 + 170) = P(result);
      if ( v6 )
        return result;
    }
  }
  else
  {
    if ( (mem<u32>(a2) & 0x10000) != 0 )
      mem<u16>(a1 + 170) = P((s32)(u16)sndRand() % shiword(P(mem<u32>(a2 + (1)))));
    else
      mem<u16>(a1 + 170) = P(hiword(mem<u32>(a2 + (1))));
    v4 = mem<u16>(a1 + 170);
    if ( v4 != 0xFFFF )
    {
      mem<u16>(a1 + 170) = P(v4 + 1);
      goto LABEL_8;
    }
  }
  if ( ((mem<u32>(a2) >> 8) & 1) == 0 || (result = mem<u32>(a1 + 280) & 8 ^ 8, result | mem<u32>(a1 + 276) & 0x100) )
  {
    if ( (mem<u32>(a2) & 0x1000000) == 0 || (mem<u32>(a1 + 280) & 0x20) != 0 || (result = hwIsActive((u8)mem<u32>(a1 + 244))) != 0 )
    {
      result = mem<u32>(a1 + 52);
      mem<u32>(a1 + 56) = P(result + ((8 * mem<u32>(a2 + (1))) & 0x7FFF8));
    }
    else
    {
      mem<u16>(a1 + 170) = 0;
    }
  }
  else
  {
    mem<u16>(a1 + 170) = 0;
  }
  return result;
}

// 8021644C mcmdPlayMacro
s32 mcmdPlayMacro(s32 a1, u32* a2) {
    s32 v3 = 0;
    u8 v4 = 0;
    s32 result = 0;
    s32 v6 = 0;
    s32 v7 = 0;

  v3 = mem<u8>(a1 + 305);
  if ( v3 + (s8)byte2(mem<u32>(a2)) >= 0 )
  {
    v4 = 127;
    if ( v3 + (s8)byte2(mem<u32>(a2)) <= 127 )
      v4 = v3 + byte2(mem<u32>(a2));
  }
  else
  {
    v4 = 0;
  }
  if ( mem<u8>(a1 + 285) )
    v4 |= 0x80u;
  mem<u8>(a1 + 284) = 1;
  result = macStart( hiword(mem<u32>(a2)), (u8)byte1(mem<u32>(a2 + (1))), hibyte(mem<u32>(a2 + (1))), P(mem<u32>(a1 + 256)), v4, byte1(mem<u32>(a1 + 344)), byte1(mem<u32>(a1 + 372)), mem<u8>(a1 + 289), mem<u8>(a1 + 290), mem<u8>(a1 + 291), (u16)mem<u32>(a2 + (1)), mem<u8>(a1 + 288), 0, mem<u8>(a1 + 286), mem<u8>(a1 + 287), mem<u8>(a1 + 407) == 0);
  mem<u8>(a1 + 284) = 0;
  if ( result == -1 )
  {
    mem<u32>(a1 + 264) = -1;
  }
  else
  {
    v6 = 1112 * (u8)result;
    mem<u32>(a1 + 264) = P(mem<u32>(mem<u32>(mem<s32>(gc<u8>(0x805AC2D8)) + v6 + 248) + 8));
    mem<u32>(mem<s32>(gc<u8>(0x805AC2D8)) + v6 + 240) = P(mem<u32>(a1 + 244));
    v7 = mem<u32>(a1 + 236);
    if ( v7 != -1 )
    {
      mem<u32>(mem<s32>(gc<u8>(0x805AC2D8)) + v6 + 236) = P(v7);
      mem<u32>(mem<s32>(gc<u8>(0x805AC2D8)) + 1112 * (u8)mem<u32>(a1 + 236) + 240) = P(result);
    }
    mem<u32>(a1 + 236) = P(result);
    if ( mem<u8>(a1 + 285) )
      return synthFXCloneMidiSetup(mem<s32>(gc<u8>(0x805AC2D8)) + v6, a1);
  }
  return result;
}

// 802165D8 mcmdAddKey
s32 mcmdAddKey(s32 a1, u32* a2) {
    s16 v4 = 0;
    u32 v5 = 0;
    s16 v6 = 0;

  if ( hibyte(mem<u32>(a2)) )
    v4 = mem<u8>(a1 + 305);
  else
    v4 = mem<u16>(a1 + 302);
  mem<u16>(a1 + 302) = P(v4 + (s8)byte2(mem<u32>(a2)));
  v5 = mem<u16>(a1 + 302);
  if ( (v5 & 0x8000u) == 0 )
  {
    v6 = 127;
    if ( v5 <= 0x7F )
      v6 = mem<u16>(a1 + 302);
  }
  else
  {
    v6 = 0;
  }
  mem<u16>(a1 + 302) = P(v6);
  mem<u8>(a1 + 304) = P(byte1(mem<u32>(a2)));
  if ( voiceIsLastStarted(a1) )
    inpSetMidiLastNote(mem<u8>(a1 + 289), mem<u8>(a1 + 290), mem<u16>(a1 + 302));
  mem<u32>(a2) = 4;
  return mcmdWait(P((u32*)a1), P(a2));
}

// 802166B0 mcmdStartSample
s32 mcmdStartSample(s32 a1, u32* a2) {
    s16 v4 = 0;
    s32 result = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;

  v4 = mem<u32>(a2) >> 8;
  result = sub_80215B04(v4, (s32)(gc<u8>(0x805951C8)));
  if ( !result )
  {
    if ( hibyte(mem<u32>(a2)) == 1 )
    {
      mem<s32>(gc<u8>(0x805951D4)) = P(mem<u32>(a2 + (1)) * (u32)(u8)(127 - hiword(mem<u32>(a1 + 344))) / 0x7F);
    }
    else if ( hibyte(mem<u32>(a2)) )
    {
      if ( hibyte(mem<u32>(a2)) >= 3u )
        mem<s32>(gc<u8>(0x805951D4)) = 0;
      else
        mem<s32>(gc<u8>(0x805951D4)) = P(mem<u32>(a2 + (1)) * (u32)(u8)byte1(mem<u32>(a1 + 344)) / 0x7F);
    }
    else
    {
      mem<s32>(gc<u8>(0x805951D4)) = P(mem<u32>(a2 + (1)));
    }
    if ( mem<s32>(gc<u8>(0x805951D4)) >= (u32)mem<s32>(gc<u8>(0x805951D8)) )
      mem<s32>(gc<u8>(0x805951D4)) = P(mem<s32>(gc<u8>(0x805951D8)) - 1);
    hwInitSamplePlayback( (u8)mem<u32>(a1 + 244), v4, P(P(gc<u8>(0x805951C8))), (mem<u32>(a1 + 280) & 0x100) == 0, (mem<u8>(a1 + 268) << 24) | (mem<u32>(a1 + 272) >> 15) & 0xFFFFFF, P(mem<u32>(a1 + 244)), (mem<u32>(a1 + 276) & 0x800) == 0, mem<u8>(a1 + 407));
    mem<u32>(a1 + 292) = P(mem<s32>(gc<u8>(0x805951C8) + 4 * (0)));
    mem<u16>(a1 + 300) = P(v4);
    if ( mem<u32>(a1 + 296) != -1 )
      DoSetPitch(a1);
    mem<u32>(a1 + 280) |= 0x20u;
    return synthKeyStateUpdate(a1, v9, v8, v7, v6);
  }
  return result;
}

// 802168B0 mcmdVibrato
s32 mcmdVibrato(s32 a1, u32* a2) {
    BeFrame frame_(32);  // original stack layout
    auto v8 = frame_.array<u32>(8);
    s32 v4 = 0;
    char v5 = 0;
    s32 result = 0;
    s32 v7 = 0;

  if ( (mem<u32>(a2) & 0x3000000) != 0 )
  {
    mem<u32>(a1 + 280) |= 0x4000u;
  }
  else
  {
    v4 = mem<u32>(a1 + 276);
    mem<u32>(a1 + 280) &= ~0x4000u;
    mem<u32>(a1 + 276) = P(v4);
  }
  v8[0] = hiword(mem<u32>(a2 + (1)));
  if ( ((mem<u32>(a2 + (1)) >> 8) & 1) != 0 )
    sndConvertMs(P(v8));
  else
    sndConvertTicks(P(v8), a1);
  if ( v8[0] )
  {
    mem<u32>(a1 + 280) |= 0x2000u;
    mem<u32>(a1 + 328) = P(v8[0]);
    v5 = byte2(mem<u32>(a2));
    result = (s8)byte1(mem<u32>(a2));
    if ( v5 >= 0 )
    {
      mem<u8>(a1 + 325) = P(result);
      mem<u32>(a1 + 332) = 0;
      mem<u8>(a1 + 324) = P(v5);
    }
    else
    {
      mem<u8>(a1 + 325) = P(-(s8)result);
      mem<u8>(a1 + 324) = P(-v5);
      mem<u32>(a1 + 332) = P(mem<u32>(a1 + 328) >> 1);
    }
  }
  else
  {
    v7 = mem<u32>(a1 + 276);
    mem<u32>(a1 + 280) &= ~0x2000u;
    mem<u32>(a1 + 276) = P(v7);
    return -1;
  }
  return result;
}

// 80216A2C DoSetPitch
s32 DoSetPitch(s32 a1) {
    s32 v1 = 0;
    u32 v2 = 0;
    u32 v3 = 0;
    s16 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    u32 v7 = 0;
    u16* j = nullptr;
    u32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    u32 v13 = 0;
    u16* i = nullptr;
    s32 v15 = 0;

  v1 = mem<u32>(a1 + 296);
  v2 = mem<u32>(a1 + 292);
  if ( (v2 & 0xFFFFFF) == (v1 & 0xFFFFFF) )
  {
    mem<u16>(a1 + 302) = P(hibyte(v2));
    mem<u8>(a1 + 304) = 0;
  }
  else if ( (v2 & 0xFFFFFF) >= (v1 & 0xFFFFFFu) )
  {
    v9 = (v2 << 12) / (v1 & 0xFFFFFFu);
    v10 = 0;
    v11 = 11;
    do
    {
      if ( v9 >> 12 < 1 << (v10 + 1) )
        break;
      ++v10;
      --v11;
    }
    while ( v11 );
    v12 = 11;
    v13 = v9 / (1 << v10);
    for ( i = (u16*)(gc<u8>(0x803CEC6E)); v13 <= mem<u16>(i); --i )
      --v12;
    v15 = v12 + 12 * v10;
    if ( v15 <= (s32)hibyte(v2) )
    {
      mem<u16>(a1 + 302) = P(hibyte(v2) - v15);
      mem<u8>(a1 + 304) = P(100 * ((u16)mem<s16>(gc<u8>(0x803CEC58) + 2 * (v12)) - v13) / ((u16)mem<s16>(gc<u8>(0x803CEC58) + 2 * (v12 + 1)) - (u32)(u16)mem<s16>(gc<u8>(0x803CEC58) + 2 * (v12))));
    }
    else
    {
      mem<u8>(a1 + 304) = 0;
      mem<u16>(a1 + 302) = 0;
    }
  }
  else
  {
    v3 = (v1 << 12) / (v2 & 0xFFFFFF);
    v4 = 0;
    v5 = 11;
    do
    {
      if ( v3 >> 12 < 1 << (v4 + 1) )
        break;
      ++v4;
      --v5;
    }
    while ( v5 );
    v6 = 11;
    v7 = v3 / (1 << v4);
    for ( j = (u16*)(gc<u8>(0x803CEC6E)); v7 <= mem<u16>(j); --j )
      --v6;
    mem<u16>(a1 + 302) = P(hibyte(v2) + 12 * v4 + v6);
    mem<u8>(a1 + 304) = P(100 * (v7 - (u16)mem<s16>(gc<u8>(0x803CEC58) + 2 * (v6))) / ((u16)mem<s16>(gc<u8>(0x803CEC58) + 2 * (v6 + 1)) - (u32)(u16)mem<s16>(gc<u8>(0x803CEC58) + 2 * (v6))));
  }
  return a1;
}

// 80216BCC mcmdSetADSR
u8* mcmdSetADSR(s32 a1, u32* a2) {
    BeFrame frame_(80);  // original stack layout
    auto v12 = frame_.ref<s32>(8);
    auto v13 = frame_.ref<s32>(12);
    auto v14 = frame_.ref<s16>(16);
    auto v15 = frame_.ref<s16>(18);
    auto v17 = frame_.ref<s32>(36);
    auto v18 = frame_.ref<f64>(40);
    auto v19 = frame_.ref<f64>(48);
    auto v20 = frame_.ref<s64>(56);
    u8* result = nullptr;
    s32 v5 = 0;
    f64 v6 = 0;
    s32 v7 = 0;
    u16 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;

  result = P((u8*)sub_80215C44(P(mem<u32>(a2) >> 8)));
  if ( result )
  {
    if ( hibyte(mem<u32>(a2)) )
    {
      v5 = (result[3] << 24) | (result[2] << 16) & 0xFF0000 | (u16)(result[1] << 8) | *result;
      v6 = (f32)(4096.0f * mem<f32>(gc<u8>(0x803CFA24) + 4 * ((s32)(u16)((at<u16>(result, 8) << 8) | (u8)hibyte(at<u16>(result, 8))) >> 5)));
      v12 = v5;
      v7 = result[6];
      v8 = (result[5] << 8) | result[4];
      v9 = result[7];
      v17 = (s32)v6;
      v13 = (v9 << 24) | (v7 << 16) & 0xFF0000 | v8;
      v14 = (s32)v6;
      v15 = (at<u16>(result, 10) << 8) | (u8)hibyte(at<u16>(result, 10));
      v10 = (result[15] << 24) | (result[14] << 16) & 0xFF0000 | (u16)(result[13] << 8) | result[12];
      v11 = (result[19] << 24) | (result[18] << 16) & 0xFF0000 | (u16)(result[17] << 8) | result[16];
      if ( v10 != 0x80000000 )
      {
        v18 = mem<u32>(a1 + 348);
        v19 = v10 ^ 0x80000000;
        v20 = (s32)(f32)((f32)(1.1920929e-07f * (f32)((f64)(u32)(mem<u32>(a1 + 348)))) * (f32)((f64)(s32)(v10)));
        v12 = v5 + v20;
      }
      if ( v11 != 0x80000000 )
      {
        v20 = mem<u8>(a1 + 305) | 0x4330000000000000LL;
        v19 = v11 ^ 0x80000000;
        v18 = (s32)(f32)((f32)(0.0078125f * (f32)((f64)(u32)(mem<u8>(a1 + 305)))) * (f32)((f64)(s32)(v11)));
        v13 += ((s32)(f32)((f32)(0.0078125f * (f32)((f64)(u32)(mem<u8>(a1 + 305)))) * (f32)((f64)(s32)(v11))));
      }
      result = P((u8*)hwSetADSR((u8)mem<u32>(a1 + 244), P((u16*)(frame_ + 8)), 1u));
    }
    else
    {
      v12 = set_hiword(P(v12), (mem<u16>(result) << 8) | (u8)hibyte(mem<u16>(result)));
      v12 = set_loword(P(v12), (at<u16>(result, 2) << 8) | (u8)hibyte(at<u16>(result, 2)));
      v13 = set_hiword(P(v13), (at<u16>(result, 4) << 8) | (u8)hibyte(at<u16>(result, 4)));
      v13 = set_loword(P(v13), (at<u16>(result, 6) << 8) | (u8)hibyte(at<u16>(result, 6)));
      result = P((u8*)hwSetADSR((u8)mem<u32>(a1 + 244), P((u16*)(frame_ + 8)), 0));
    }
    mem<u32>(a1 + 280) |= 0x100u;
  }
  return result;
}

// 80216E24 mcmdSetADSRFromCtrl
s32 mcmdSetADSRFromCtrl(s32 a1, u32* a2) {
    BeFrame frame_(64);  // original stack layout
    auto v10 = frame_.array<u32>(8);
    auto v11 = frame_.ref<s16>(16);
    auto v12 = frame_.ref<s16>(18);
    auto v13 = frame_.ref<u32>(20);
    auto v14 = frame_.ref<u32>(24);
    f64 v5 = 0;
    u32 MidiCtrl = 0;
    s32 v7 = 0;
    s32 result = 0;

  v5 = mem<f32>((char*)(gc<u8>(0x803CFA24)) + (((u32)inpGetMidiCtrl(hibyte(mem<u32>(a2)), mem<u8>(a1 + 289), mem<u8>(a1 + 290)) >> 5) & 0x7FC));
  v10[0] = mem<u32>((char*)(gc<u8>(0x803CEC74)) + (((u32)inpGetMidiCtrl(byte2(mem<u32>(a2)), mem<u8>(a1 + 289), mem<u8>(a1 + 290)) >> 5) & 0x7FC));
  v10[1] = mem<u32>((char*)(gc<u8>(0x803CEC74)) + (((u32)inpGetMidiCtrl(byte1(mem<u32>(a2)), mem<u8>(a1 + 289), mem<u8>(a1 + 290)) >> 5) & 0x7FC));
  v11 = 193 - (u8)mem<u8>(gc<u8>(0x803CF624) + 1 * ((u32)((f32)(1023.0f * (f32)v5))));
  MidiCtrl = inpGetMidiCtrl(P(mem<u32>(a2 + (1))), mem<u8>(a1 + 289), mem<u8>(a1 + 290));
  v13 = 0x80000000;
  v7 = mem<u32>((char*)(gc<u8>(0x803CEC74)) + ((MidiCtrl >> 5) & 0x7FC));
  v14 = 0x80000000;
  v12 = v7;
  result = hwSetADSR((u8)mem<u32>(a1 + 244), P((u16*)v10), 2u);
  mem<u32>(a1 + 280) |= 0x100u;
  return result;
}

// 80216F50 mcmdSetPitchADSR
u8* mcmdSetPitchADSR(s32 a1, u32* a2) {
    u8* result = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    u16 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    u32 v14 = 0;
    f64 v15 = 0;
    f64 v16 = 0;
    f64 v17 = 0;
  result = P((u8*)sub_80215C44(P(mem<u32>(a2) >> 8)));
  if ( result )
  {
    mem<u16>(a1 + 528) = P((s8)mem<u32>(a2 + (1)) << 8);
    v5 = mem<s16>(a1 + 528);
    if ( v5 < 0 )
      v6 = v5 - ((s8)byte2(mem<u32>(a2 + (1))) << 8) / 100;
    else
      v6 = v5 + ((s8)byte2(mem<u32>(a2 + (1))) << 8) / 100;
    mem<u16>(a1 + 528) = P(v6);
    v7 = (result[15] << 24) | (result[14] << 16) & 0xFF0000 | (u16)(result[13] << 8) | result[12];
    v8 = (result[3] << 24) | (result[2] << 16) & 0xFF0000 | (u16)(result[1] << 8) | *result;
    v9 = (at<u16>(result, 8) << 8) | (u8)hibyte(at<u16>(result, 8));
    v10 = (result[7] << 24) | (result[6] << 16) & 0xFF0000 | (u16)(result[5] << 8) | result[4];
    v11 = (u16)((at<u16>(result, 10) << 8) | (u8)hibyte(at<u16>(result, 10)));
    v12 = (result[19] << 24) | (result[18] << 16) & 0xFF0000 | (u16)(result[17] << 8) | result[16];
    if ( v7 != 0x80000000 )
    {
      v15 = mem<u32>(a1 + 348);
      v16 = v7 ^ 0x80000000;
      v8 += (s32)(f32)((f32)(1.1920929e-07f * (f32)((f64)(u32)(mem<u32>(a1 + 348)))) * (f32)((f64)(s32)(v7)));
    }
    if ( v12 != 0x80000000 )
    {
      v17 = v12 ^ 0x80000000;
      v10 += (s32)(f32)((f32)(0.0078125f * (f32)((f64)(u32)(mem<u8>(a1 + 305)))) * (f32)((f64)(s32)(v12)));
    }
    mem<u8>(a1 + 488) = 1;
    mem<u8>(a1 + 526) = 0;
    mem<u32>(a1 + 508) = P(adsrConvertTimeCents(v8));
    v13 = adsrConvertTimeCents(v10);
    v14 = v9 >> 2;
    mem<u32>(a1 + 512) = P(v13);
    if ( v14 > 0x3FF )
      v14 = 1023;
    mem<u16>(a1 + 516) = P(193 - (u8)mem<u8>(gc<u8>(0x803CF624) + 1 * (v14)));
    mem<u32>(a1 + 520) = P(v11);
    result = P((u8*)adsrSetup(a1 + 488));
    mem<u32>(a1 + 276) |= 0x200u;
  }
  return result;
}

// 802171CC mcmdSetPanning
s32 mcmdSetPanning(u32* a1, u32* a2) {
    u32* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 result = 0;

  v4 = P(a1 + 99);
  v5 = hiword(mem<u32>(a2));
  mem<u32>(v4) = P(v5);
  sndConvertMs(P(v4));
  v6 = mem<u32>(a2 + (1));
  mem<u32>(a1 + (93)) = P((mem<u32>(a2) << 8) & 0xFF0000);
  result = (s8)v6 << 16;
  mem<u32>(a1 + (97)) = P(mem<u32>(a1 + (93)) + result);
  if ( mem<u32>(a1 + (99)) )
    mem<u32>(a1 + (95)) = P(result / v5);
  else
    mem<u32>(a1 + (95)) = P(result);
  mem<u32>(a1 + (69)) |= 0x2000u;
  return result;
}

// 80217268 mcmdSetSurroundPanning
s32 mcmdSetSurroundPanning(u32* a1, u32* a2) {
    u32* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 result = 0;

  v4 = P(a1 + 100);
  v5 = hiword(mem<u32>(a2));
  mem<u32>(v4) = P(v5);
  sndConvertMs(P(v4));
  v6 = mem<u32>(a2 + (1));
  mem<u32>(a1 + (94)) = P((mem<u32>(a2) << 8) & 0xFF0000);
  result = (s8)v6 << 16;
  mem<u32>(a1 + (98)) = P(mem<u32>(a1 + (94)) + result);
  if ( mem<u32>(a1 + (100)) )
    mem<u32>(a1 + (96)) = P(result / v5);
  else
    mem<u32>(a1 + (96)) = P(result);
  mem<u32>(a1 + (69)) |= 0x2000u;
  return result;
}

// 80217304 mcmdScaleVolume
s32 mcmdScaleVolume(u32* a1, u32* a2) {
    s32 v3 = 0;
    u32 v4 = 0;
    u32 v5 = 0;
    s32 result = 0;
    u32 v7 = 0;
    s32 v8 = 0;

  v3 = (u8)byte2(mem<u32>(a2));
  if ( byte2(mem<u32>(a2 + (1))) )
    v4 = mem<u32>(a1 + (87)) * v3;
  else
    v4 = mem<u32>(a1 + (86)) * v3;
  mem<u32>(a1 + (86)) = P(v4 / 0x7F);
  mem<u32>(a1 + (86)) += mem<u32>(a2) & 0xFF0000;
  if ( mem<u32>(a1 + (86)) > 0x7F0000u )
    mem<u32>(a1 + (86)) = 8323072;
  v5 = mem<u32>(a1 + (86));
  result = (u16)(((u16)mem<u32>(a2 + (1)) << 8) | (u8)hibyte(mem<u32>(a2)));
  if ( result != 0xFFFF )
  {
    result = sub_80215C44(result);
    if ( result )
    {
      v7 = hiword(v5);
      if ( hiword(v5) >= 0x7Fu )
      {
        v5 = mem<u8>(result + v7) << 16;
      }
      else
      {
        v8 = mem<u8>(result + v7);
        result = (u16)v5 * (mem<u8>(result + v7 + 1) - v8);
        v5 = result + ((v8 << 16) & 0xFF0000);
      }
    }
  }
  mem<u32>(a1 + (86)) = P(v5);
  mem<u32>(a1 + (69)) |= 0x1000u;
  return result;
}

// 80217438 mcmdEnvelope
s32 mcmdEnvelope(u32* a1, u32* a2) {
    BeFrame frame_(48);  // original stack layout
    auto v11 = frame_.array<u32>(8);
    s32 v3 = 0;
    s32 v5 = 0;
    u32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    u32 v9 = 0;
  v3 = mem<u32>(a1 + (86));
  v11[0] = hiword(mem<u32>(a2 + (1)));
  if ( ((mem<u32>(a2 + (1)) >> 8) & 1) != 0 )
    sndConvertMs(P(v11));
  else
    sndConvertTicks(P(v11), (s32)a1);
  v5 = sndConvert2Ms(v11[0]);
  if ( !v5 )
    v5 = 1;
  v6 = ((mem<u32>(a1 + (86)) * (u32)(u8)byte2(mem<u32>(a2))) >> 7) + (mem<u32>(a2) & 0xFF0000);
  if ( v6 > 0x7F0000 )
    v6 = 8323072;
  v7 = (u16)(((u16)mem<u32>(a2 + (1)) << 8) | (u8)hibyte(mem<u32>(a2)));
  if ( v7 != 0xFFFF )
  {
    v8 = sub_80215C44(v7);
    if ( v8 )
    {
      v9 = hiword(v6);
      if ( hiword(v6) >= 0x7Fu )
        v6 = mem<u8>(v8 + v9) << 16;
      else
        v6 = (u16)v6 * (mem<u8>(v8 + v9 + 1) - mem<u8>(v8 + v9)) + ((mem<u8>(v8 + v9) << 16) & 0xFF0000);
    }
  }
  mem<u32>(a1 + (103)) = P(v6);
  mem<u32>(a1 + (104)) = P(v3);
  mem<u32>(a1 + (102)) = P((s32)(v6 - v3) / v5);
  mem<u32>(a1 + (86)) = P(v3);
  mem<u32>(a1 + (70)) |= 0x8000u;
  return 0x10000;
}

// 80217568 mcmdFadeIn
s32 mcmdFadeIn(u32* a1, u32* a2) {
    BeFrame frame_(32);  // original stack layout
    auto v10 = frame_.array<u32>(8);
    s32 v4 = 0;
    u32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    u32 v8 = 0;

  v10[0] = hiword(mem<u32>(a2 + (1)));
  if ( ((mem<u32>(a2 + (1)) >> 8) & 1) != 0 )
    sndConvertMs(P(v10));
  else
    sndConvertTicks(P(v10), (s32)a1);
  v4 = sndConvert2Ms(v10[0]);
  if ( !v4 )
    v4 = 1;
  v5 = ((mem<u32>(a1 + (86)) * (u32)(u8)byte2(mem<u32>(a2))) >> 7) + (mem<u32>(a2) & 0xFF0000);
  if ( v5 > 0x7F0000 )
    v5 = 8323072;
  v6 = (u16)(((u16)mem<u32>(a2 + (1)) << 8) | (u8)hibyte(mem<u32>(a2)));
  if ( v6 != 0xFFFF )
  {
    v7 = sub_80215C44(v6);
    if ( v7 )
    {
      v8 = hiword(v5);
      if ( hiword(v5) >= 0x7Fu )
        v5 = mem<u8>(v7 + v8) << 16;
      else
        v5 = (u16)v5 * (mem<u8>(v7 + v8 + 1) - mem<u8>(v7 + v8)) + ((mem<u8>(v7 + v8) << 16) & 0xFF0000);
    }
  }
  mem<u32>(a1 + (103)) = P(v5);
  mem<u32>(a1 + (104)) = 0;
  mem<u32>(a1 + (102)) = P((s32)v5 / v4);
  mem<u32>(a1 + (86)) = 0;
  mem<u32>(a1 + (70)) |= 0x8000u;
  return 0x10000;
}

// 802176A4 mcmdRandomKey
s32 mcmdRandomKey(s32 a1, s32* a2) {
    s32 v2 = 0;
    u32 v5 = 0;
    u32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    char v10 = 0;
    char v11 = 0;
    s32 v12 = 0;
    s32 result = 0;
  v2 = mem<s32>(a2 + (1));
  if ( byte2(v2) )
  {
    v7 = mem<u16>(a1 + 302);
    v8 = v7 - (u8)byte2(mem<s32>(a2));
    v9 = v7 + hibyte(mem<s32>(a2));
    if ( v8 >= 0 )
    {
      v10 = 127;
      if ( v8 <= 127 )
        v10 = v8;
    }
    else
    {
      v10 = 0;
    }
    v5 = set_lobyte(P(v5), v10);
    if ( v9 >= 0 )
    {
      v11 = 127;
      if ( v9 <= 127 )
        v11 = v9;
    }
    else
    {
      v11 = 0;
    }
    v6 = set_lobyte(P(v6), v11);
  }
  else
  {
    v5 = (u8)byte2(mem<s32>(a2));
    v6 = hibyte(mem<s32>(a2));
    if ( v5 > v6 )
    {
      v6 = set_lobyte(P(v6), byte2(mem<s32>(a2)));
      v5 = hibyte(mem<s32>(a2));
    }
  }
  if ( (u8)v2 )
    v12 = (u8)((u16)sndRand() % 201 - 100);
  else
    v12 = (u8)byte1(mem<s32>(a2));
  mem<s32>(a2) = P((v12 << 16) & 0xFF0000 | 0x19 | (((u8)v5 + (u16)sndRand() % ((u8)v6 - (u8)v5 + 1)) << 8));
  mem<s32>(a2 + (1)) = 0;
  mem<u16>(a1 + 302) = P(((u32)mem<s32>(a2) >> 8) & 0x7F);
  mem<u8>(a1 + 304) = P(byte1(mem<s32>(a2)));
  if ( voiceIsLastStarted(a1) )
    inpSetMidiLastNote(mem<u8>(a1 + 289), mem<u8>(a1 + 290), mem<u16>(a1 + 302));
  mem<s32>(a2) = 4;
  result = mcmdWait(P((u32*)a1), P(a2));
  return result;
}

// 80217840 mcmdVolumeSelect
s32 mcmdVolumeSelect(u32* a1, u32* a2) {
    char v2 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    u32 v8 = 0;
    s32 result = 0;

  v2 = 0;
  v4 = mem<u32>(a1 + (69));
  v5 = mem<u32>(a1 + (70));
  if ( (v5 & 0x80000) != 0 )
  {
    v2 = mem<u32>(a2 + (1));
  }
  else
  {
    mem<u32>(a1 + (70)) = P(v5 | 0x80000);
    mem<u32>(a1 + (69)) = P(v4);
  }
  v6 = (s32)(mem<u32>(a2) & 0xFFFF0000) / 100;
  if ( v6 >= 0 )
    v7 = v6 + ((s8)byte1(mem<u32>(a2 + (1))) << 8) / 100;
  else
    v7 = v6 - ((s8)byte1(mem<u32>(a2 + (1))) << 8) / 100;
  v8 = (u8)byte2(mem<u32>(a2 + (1)));
  result = inpAddCtrl((s32)(a1 + 137), byte2(mem<u32>(a2)), v7, v2, (-v8 | v8) >> 31);
  mem<u32>(a1 + (136)) |= 1u;
  return result;
}

// 80217944 mcmdPanningSelect
s32 mcmdPanningSelect(u32* a1, u32* a2) {
    char v2 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    u32 v8 = 0;
    s32 result = 0;

  v2 = 0;
  v4 = mem<u32>(a1 + (69));
  v5 = mem<u32>(a1 + (70));
  if ( (v5 & 0x100000) != 0 )
  {
    v2 = mem<u32>(a2 + (1));
  }
  else
  {
    mem<u32>(a1 + (70)) = P(v5 | 0x100000);
    mem<u32>(a1 + (69)) = P(v4);
  }
  v6 = (s32)(mem<u32>(a2) & 0xFFFF0000) / 100;
  if ( v6 >= 0 )
    v7 = v6 + ((s8)byte1(mem<u32>(a2 + (1))) << 8) / 100;
  else
    v7 = v6 - ((s8)byte1(mem<u32>(a2 + (1))) << 8) / 100;
  v8 = (u8)byte2(mem<u32>(a2 + (1)));
  result = inpAddCtrl((s32)(a1 + 146), byte2(mem<u32>(a2)), v7, v2, (-v8 | v8) >> 31);
  mem<u32>(a1 + (136)) |= 2u;
  return result;
}

// 80217A48 mcmdPitchWheelSelect
s32 mcmdPitchWheelSelect(u32* a1, u32* a2) {
    char v2 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    u32 v8 = 0;
    s32 result = 0;

  v2 = 0;
  v4 = mem<u32>(a1 + (69));
  v5 = mem<u32>(a1 + (70));
  if ( (v5 & 0x200000) != 0 )
  {
    v2 = mem<u32>(a2 + (1));
  }
  else
  {
    mem<u32>(a1 + (70)) = P(v5 | 0x200000);
    mem<u32>(a1 + (69)) = P(v4);
  }
  v6 = (s32)(mem<u32>(a2) & 0xFFFF0000) / 100;
  if ( v6 >= 0 )
    v7 = v6 + ((s8)byte1(mem<u32>(a2 + (1))) << 8) / 100;
  else
    v7 = v6 - ((s8)byte1(mem<u32>(a2 + (1))) << 8) / 100;
  v8 = (u8)byte2(mem<u32>(a2 + (1)));
  result = inpAddCtrl((s32)(a1 + 164), byte2(mem<u32>(a2)), v7, v2, (-v8 | v8) >> 31);
  mem<u32>(a1 + (136)) |= 8u;
  return result;
}

// 80217B4C mcmdModWheelSelect
s32 mcmdModWheelSelect(u32* a1, u32* a2) {
    char v2 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    u32 v8 = 0;
    s32 result = 0;

  v2 = 0;
  v4 = mem<u32>(a1 + (69));
  v5 = mem<u32>(a1 + (70));
  if ( (v5 & 0x400000) != 0 )
  {
    v2 = mem<u32>(a2 + (1));
  }
  else
  {
    mem<u32>(a1 + (70)) = P(v5 | 0x400000);
    mem<u32>(a1 + (69)) = P(v4);
  }
  v6 = (s32)(mem<u32>(a2) & 0xFFFF0000) / 100;
  if ( v6 >= 0 )
    v7 = v6 + ((s8)byte1(mem<u32>(a2 + (1))) << 8) / 100;
  else
    v7 = v6 - ((s8)byte1(mem<u32>(a2 + (1))) << 8) / 100;
  v8 = (u8)byte2(mem<u32>(a2 + (1)));
  result = inpAddCtrl((s32)(a1 + 182), byte2(mem<u32>(a2)), v7, v2, (-v8 | v8) >> 31);
  mem<u32>(a1 + (136)) |= 0x20u;
  return result;
}

// 80217C50 mcmdPedalSelect
s32 mcmdPedalSelect(u32* a1, u32* a2) {
    char v2 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    u32 v8 = 0;
    s32 result = 0;

  v2 = 0;
  v4 = mem<u32>(a1 + (69));
  v5 = mem<u32>(a1 + (70));
  if ( (v5 & 0x2000000) != 0 )
  {
    v2 = mem<u32>(a2 + (1));
  }
  else
  {
    mem<u32>(a1 + (70)) = P(v5 | 0x2000000);
    mem<u32>(a1 + (69)) = P(v4);
  }
  v6 = (s32)(mem<u32>(a2) & 0xFFFF0000) / 100;
  if ( v6 >= 0 )
    v7 = v6 + ((s8)byte1(mem<u32>(a2 + (1))) << 8) / 100;
  else
    v7 = v6 - ((s8)byte1(mem<u32>(a2 + (1))) << 8) / 100;
  v8 = (u8)byte2(mem<u32>(a2 + (1)));
  result = inpAddCtrl((s32)(a1 + 191), byte2(mem<u32>(a2)), v7, v2, (-v8 | v8) >> 31);
  mem<u32>(a1 + (136)) |= 0x40u;
  return result;
}

// 80217D54 mcmdPortamentoSelect
s32 mcmdPortamentoSelect(u32* a1, u32* a2) {
    char v2 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    u32 v8 = 0;
    s32 result = 0;

  v2 = 0;
  v4 = mem<u32>(a1 + (69));
  v5 = mem<u32>(a1 + (70));
  if ( (v5 & 0x1000000) != 0 )
  {
    v2 = mem<u32>(a2 + (1));
  }
  else
  {
    mem<u32>(a1 + (70)) = P(v5 | 0x1000000);
    mem<u32>(a1 + (69)) = P(v4);
  }
  v6 = (s32)(mem<u32>(a2) & 0xFFFF0000) / 100;
  if ( v6 >= 0 )
    v7 = v6 + ((s8)byte1(mem<u32>(a2 + (1))) << 8) / 100;
  else
    v7 = v6 - ((s8)byte1(mem<u32>(a2 + (1))) << 8) / 100;
  v8 = (u8)byte2(mem<u32>(a2 + (1)));
  result = inpAddCtrl((s32)(a1 + 200), byte2(mem<u32>(a2)), v7, v2, (-v8 | v8) >> 31);
  mem<u32>(a1 + (136)) |= 0x80u;
  return result;
}

// 80217E58 mcmdReverbSelect
s32 mcmdReverbSelect(u32* a1, u32* a2) {
    char v2 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    u32 v8 = 0;
    s32 result = 0;

  v2 = 0;
  v4 = mem<u32>(a1 + (69));
  v5 = mem<u32>(a1 + (70));
  if ( (v5 & 0x800000) != 0 )
  {
    v2 = mem<u32>(a2 + (1));
  }
  else
  {
    mem<u32>(a1 + (70)) = P(v5 | 0x800000);
    mem<u32>(a1 + (69)) = P(v4);
  }
  v6 = (s32)(mem<u32>(a2) & 0xFFFF0000) / 100;
  if ( v6 >= 0 )
    v7 = v6 + ((s8)byte1(mem<u32>(a2 + (1))) << 8) / 100;
  else
    v7 = v6 - ((s8)byte1(mem<u32>(a2 + (1))) << 8) / 100;
  v8 = (u8)byte2(mem<u32>(a2 + (1)));
  result = inpAddCtrl((s32)(a1 + 218), byte2(mem<u32>(a2)), v7, v2, (-v8 | v8) >> 31);
  mem<u32>(a1 + (136)) |= 0x200u;
  return result;
}

// 80217F5C mcmdPreAuxASelect
s32 mcmdPreAuxASelect(u32* a1, u32* a2) {
    char v2 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    u32 v8 = 0;
    s32 result = 0;

  v2 = 0;
  v4 = mem<u32>(a1 + (69));
  v5 = mem<u32>(a1 + (70));
  if ( (v5 & 0x20000000) != 0 )
  {
    v2 = mem<u32>(a2 + (1));
  }
  else
  {
    mem<u32>(a1 + (70)) = P(v5 | 0x20000000);
    mem<u32>(a1 + (69)) = P(v4);
  }
  v6 = (s32)(mem<u32>(a2) & 0xFFFF0000) / 100;
  if ( v6 >= 0 )
    v7 = v6 + ((s8)byte1(mem<u32>(a2 + (1))) << 8) / 100;
  else
    v7 = v6 - ((s8)byte1(mem<u32>(a2 + (1))) << 8) / 100;
  v8 = (u8)byte2(mem<u32>(a2 + (1)));
  result = inpAddCtrl((s32)(a1 + 209), byte2(mem<u32>(a2)), v7, v2, (-v8 | v8) >> 31);
  mem<u32>(a1 + (136)) |= 0x100u;
  return result;
}

// 80218060 mcmdPreAuxBSelect
s32 mcmdPreAuxBSelect(u32* a1, u32* a2) {
    char v2 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    u32 v8 = 0;
    s32 result = 0;

  v2 = 0;
  v4 = mem<u32>(a1 + (69));
  v5 = mem<u32>(a1 + (70));
  if ( (v5 & 0x40000000) != 0 )
  {
    v2 = mem<u32>(a2 + (1));
  }
  else
  {
    mem<u32>(a1 + (70)) = P(v5 | 0x40000000);
    mem<u32>(a1 + (69)) = P(v4);
  }
  v6 = (s32)(mem<u32>(a2) & 0xFFFF0000) / 100;
  if ( v6 >= 0 )
    v7 = v6 + ((s8)byte1(mem<u32>(a2 + (1))) << 8) / 100;
  else
    v7 = v6 - ((s8)byte1(mem<u32>(a2 + (1))) << 8) / 100;
  v8 = (u8)byte2(mem<u32>(a2 + (1)));
  result = inpAddCtrl((s32)(a1 + 227), byte2(mem<u32>(a2)), v7, v2, (-v8 | v8) >> 31);
  mem<u32>(a1 + (136)) |= 0x400u;
  return result;
}

// 80218164 mcmdPostAuxBSelect
s32 mcmdPostAuxBSelect(u32* a1, u32* a2) {
    char v2 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    u32 v8 = 0;
    s32 result = 0;

  v2 = 0;
  v4 = mem<u32>(a1 + (69));
  v5 = mem<u32>(a1 + (70));
  if ( v5 < 0 )
  {
    v2 = mem<u32>(a2 + (1));
  }
  else
  {
    mem<u32>(a1 + (70)) = P(v5 | 0x80000000);
    mem<u32>(a1 + (69)) = P(v4);
  }
  v6 = (s32)(mem<u32>(a2) & 0xFFFF0000) / 100;
  if ( v6 >= 0 )
    v7 = v6 + ((s8)byte1(mem<u32>(a2 + (1))) << 8) / 100;
  else
    v7 = v6 - ((s8)byte1(mem<u32>(a2 + (1))) << 8) / 100;
  v8 = (u8)byte2(mem<u32>(a2 + (1)));
  result = inpAddCtrl((s32)(a1 + 236), byte2(mem<u32>(a2)), v7, v2, (-v8 | v8) >> 31);
  mem<u32>(a1 + (136)) |= 0x800u;
  return result;
}

// 80218268 mcmdSurroundPanningSelect
s32 mcmdSurroundPanningSelect(u32* a1, u32* a2) {
    char v2 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    u32 v8 = 0;
    s32 result = 0;

  v2 = 0;
  v4 = mem<u32>(a1 + (69));
  v5 = mem<u32>(a1 + (70));
  if ( (v5 & 0x4000000) != 0 )
  {
    v2 = mem<u32>(a2 + (1));
  }
  else
  {
    mem<u32>(a1 + (70)) = P(v5 | 0x4000000);
    mem<u32>(a1 + (69)) = P(v4);
  }
  v6 = (s32)(mem<u32>(a2) & 0xFFFF0000) / 100;
  if ( v6 >= 0 )
    v7 = v6 + ((s8)byte1(mem<u32>(a2 + (1))) << 8) / 100;
  else
    v7 = v6 - ((s8)byte1(mem<u32>(a2 + (1))) << 8) / 100;
  v8 = (u8)byte2(mem<u32>(a2 + (1)));
  result = inpAddCtrl((s32)(a1 + 155), byte2(mem<u32>(a2)), v7, v2, (-v8 | v8) >> 31);
  mem<u32>(a1 + (136)) |= 4u;
  return result;
}

// 8021836C mcmdDopplerSelect
s32 mcmdDopplerSelect(u32* a1, u32* a2) {
    char v2 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    u32 v8 = 0;
    s32 result = 0;

  v2 = 0;
  v4 = mem<u32>(a1 + (69));
  v5 = mem<u32>(a1 + (70));
  if ( (v5 & 0x8000000) != 0 )
  {
    v2 = mem<u32>(a2 + (1));
  }
  else
  {
    mem<u32>(a1 + (70)) = P(v5 | 0x8000000);
    mem<u32>(a1 + (69)) = P(v4);
  }
  v6 = (s32)(mem<u32>(a2) & 0xFFFF0000) / 100;
  if ( v6 >= 0 )
    v7 = v6 + ((s8)byte1(mem<u32>(a2 + (1))) << 8) / 100;
  else
    v7 = v6 - ((s8)byte1(mem<u32>(a2 + (1))) << 8) / 100;
  v8 = (u8)byte2(mem<u32>(a2 + (1)));
  result = inpAddCtrl((s32)(a1 + 173), byte2(mem<u32>(a2)), v7, v2, (-v8 | v8) >> 31);
  mem<u32>(a1 + (136)) |= 0x10u;
  return result;
}

// 80218470 mcmdTremoloSelect
s32 mcmdTremoloSelect(u32* a1, u32* a2) {
    char v2 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    u32 v8 = 0;
    s32 result = 0;

  v2 = 0;
  v4 = mem<u32>(a1 + (69));
  v5 = mem<u32>(a1 + (70));
  if ( (v5 & 0x10000000) != 0 )
  {
    v2 = mem<u32>(a2 + (1));
  }
  else
  {
    mem<u32>(a1 + (70)) = P(v5 | 0x10000000);
    mem<u32>(a1 + (69)) = P(v4);
  }
  v6 = (s32)(mem<u32>(a2) & 0xFFFF0000) / 100;
  if ( v6 >= 0 )
    v7 = v6 + ((s8)byte1(mem<u32>(a2 + (1))) << 8) / 100;
  else
    v7 = v6 - ((s8)byte1(mem<u32>(a2 + (1))) << 8) / 100;
  v8 = (u8)byte2(mem<u32>(a2 + (1)));
  result = inpAddCtrl((s32)(a1 + 245), byte2(mem<u32>(a2)), v7, v2, (-v8 | v8) >> 31);
  mem<u32>(a1 + (136)) |= 0x1000u;
  return result;
}

// 80218574 mcmdFilterSwitchSelect
s32 mcmdFilterSwitchSelect(u32* a1, u32* a2) {
    char v2 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    u32 v8 = 0;
    s32 result = 0;

  v2 = 0;
  v4 = mem<u32>(a1 + (70));
  v5 = mem<u32>(a1 + (69));
  if ( (v4 & 0x40) != 0 )
  {
    v2 = mem<u32>(a2 + (1));
  }
  else
  {
    mem<u32>(a1 + (70)) = P(v4 | 0x40);
    mem<u32>(a1 + (69)) = P(v5);
  }
  v6 = (s32)(mem<u32>(a2) & 0xFFFF0000) / 100;
  if ( v6 >= 0 )
    v7 = v6 + ((s8)byte1(mem<u32>(a2 + (1))) << 8) / 100;
  else
    v7 = v6 - ((s8)byte1(mem<u32>(a2 + (1))) << 8) / 100;
  v8 = (u8)byte2(mem<u32>(a2 + (1)));
  result = inpAddCtrl((s32)(a1 + 254), byte2(mem<u32>(a2)), v7, v2, (-v8 | v8) >> 31);
  mem<u32>(a1 + (136)) |= 0x2000u;
  return result;
}

// 80218678 mcmdFilterParameterSelect
s32 mcmdFilterParameterSelect(u32* a1, u32* a2) {
    char v2 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    u32 v8 = 0;
    s32 result = 0;

  v2 = 0;
  v4 = mem<u32>(a1 + (70));
  v5 = mem<u32>(a1 + (69));
  if ( (v4 & 0x800) != 0 )
  {
    v2 = mem<u32>(a2 + (1));
  }
  else
  {
    mem<u32>(a1 + (70)) = P(v4 | 0x800);
    mem<u32>(a1 + (69)) = P(v5);
  }
  v6 = (s32)(mem<u32>(a2) & 0xFFFF0000) / 100;
  if ( v6 >= 0 )
    v7 = v6 + ((s8)byte1(mem<u32>(a2 + (1))) << 8) / 100;
  else
    v7 = v6 - ((s8)byte1(mem<u32>(a2 + (1))) << 8) / 100;
  v8 = (u8)byte2(mem<u32>(a2 + (1)));
  result = inpAddCtrl((s32)(a1 + 263), byte2(mem<u32>(a2)), v7, v2, (-v8 | v8) >> 31);
  mem<u32>(a1 + (136)) |= 0x4000u;
  return result;
}

// 8021877C mcmdAuxAFXSelect
s32 mcmdAuxAFXSelect(s32 a1, u32* a2) {
    u32 v3 = 0;
    s32 v4 = 0;
    s32* v5 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    char v9 = 0;
    s32 v10 = 0;
    u16* v11 = nullptr;
    s32 v12 = 0;
    s32 v13 = 0;
    u32 v14 = 0;
    s32 result = 0;

  v3 = mem<u32>(a2 + (1));
  v4 = mem<u32>(a1 + 276);
  v5 = P((s32*)((char*)(gc<u8>(0x803CEE78)) + ((v3 >> 21) & 0x7F8)));
  v6 = mem<s32>(v5);
  v7 = mem<s32>(v5 + (1));
  v8 = mem<u32>(a1 + 280);
  v9 = 0;
  v10 = mem<u32>((char*)(gc<u8>(0x803CEE98)) + ((v3 >> 22) & 0x3FC));
  v11 = P(P(gc<u8>(0x80588B0C) + 2 * (72 * mem<u8>(a1 + 287) + 18 * hibyte(v3))));
  if ( v8 & v7 | v4 & v6 )
  {
    v9 = mem<u32>(a2 + (1));
  }
  else
  {
    mem<u32>(a1 + 280) = P(v8 | v7);
    mem<u32>(a1 + 276) = P(v4 | v6);
  }
  v12 = (s32)(mem<u32>(a2) & 0xFFFF0000) / 100;
  if ( v12 >= 0 )
    v13 = v12 + ((s8)byte1(mem<u32>(a2 + (1))) << 8) / 100;
  else
    v13 = v12 - ((s8)byte1(mem<u32>(a2 + (1))) << 8) / 100;
  v14 = (u8)byte2(mem<u32>(a2 + (1)));
  result = inpAddCtrl((s32)v11, byte2(mem<u32>(a2)), v13, v9, (-v14 | v14) >> 31);
  if ( v10 < 0 )
    return inpSetGlobalMIDIDirtyFlag(mem<u8>(a1 + 289), mem<u8>(a1 + 290), v10);
  mem<u32>(a1 + 544) |= v10;
  return result;
}

// 802188F8 mcmdAuxBFXSelect
s32 mcmdAuxBFXSelect(s32 a1, u32* a2) {
    u32 v3 = 0;
    s32 v4 = 0;
    s32* v5 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    char v9 = 0;
    s32 v10 = 0;
    u16* v11 = nullptr;
    s32 v12 = 0;
    s32 v13 = 0;
    u32 v14 = 0;
    s32 result = 0;

  v3 = mem<u32>(a2 + (1));
  v4 = mem<u32>(a1 + 276);
  v5 = P((s32*)((char*)(gc<u8>(0x803CEEA8)) + ((v3 >> 21) & 0x7F8)));
  v6 = mem<s32>(v5);
  v7 = mem<s32>(v5 + (1));
  v8 = mem<u32>(a1 + 280);
  v9 = 0;
  v10 = mem<u32>((char*)(gc<u8>(0x803CEEC8)) + ((v3 >> 22) & 0x3FC));
  v11 = P(P(gc<u8>(0x8058868C) + 2 * (72 * mem<u8>(a1 + 287) + 18 * hibyte(v3))));
  if ( v8 & v7 | v4 & v6 )
  {
    v9 = mem<u32>(a2 + (1));
  }
  else
  {
    mem<u32>(a1 + 280) = P(v8 | v7);
    mem<u32>(a1 + 276) = P(v4 | v6);
  }
  v12 = (s32)(mem<u32>(a2) & 0xFFFF0000) / 100;
  if ( v12 >= 0 )
    v13 = v12 + ((s8)byte1(mem<u32>(a2 + (1))) << 8) / 100;
  else
    v13 = v12 - ((s8)byte1(mem<u32>(a2 + (1))) << 8) / 100;
  v14 = (u8)byte2(mem<u32>(a2 + (1)));
  result = inpAddCtrl((s32)v11, byte2(mem<u32>(a2)), v13, v9, (-v14 | v14) >> 31);
  if ( v10 < 0 )
    return inpSetGlobalMIDIDirtyFlag(mem<u8>(a1 + 289), mem<u8>(a1 + 290), v10);
  mem<u32>(a1 + 544) |= v10;
  return result;
}

// 80218A74 mcmdPortamento
s32 mcmdPortamento(s32 a1, u32* a2) {
    BeFrame frame_(32);  // original stack layout
    auto v9 = frame_.array<u32>(8);
    s32 result = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;

  mem<u8>(a1 + 307) = P(byte1(mem<u32>(a2)));
  v9[0] = hiword(mem<u32>(a2 + (1)));
  if ( ((mem<u32>(a2 + (1)) >> 8) & 1) != 0 )
    result = (s32)sndConvertMs(P(v9));
  else
    result = sndConvertTicks(P(v9), a1);
  mem<u32>(a1 + 312) = P(v9[0]);
  if ( (u8)byte2(mem<u32>(a2)) == 1 )
  {
    v7 = mem<u8>(a1 + 289);
    if ( v7 != 255 )
      inpSetMidiCtrl(65, v7, mem<u8>(a1 + 290), 127);
LABEL_13:
    result = mem<u32>(a1 + 280) & 0x400;
    if ( !result )
      result = synthInitPortamento(a1);
    mem<u32>(a1 + 280) |= 0x400u;
    return result;
  }
  if ( byte2(mem<u32>(a2)) )
  {
    if ( byte2(mem<u32>(a2)) >= 3u )
      return result;
    v8 = mem<u8>(a1 + 289);
    if ( v8 == 255 )
      return result;
    result = inpGetMidiCtrl(0x41u, v8, mem<u8>(a1 + 290));
    if ( (u16)result <= 0x1F80u )
      return result;
    goto LABEL_13;
  }
  v5 = mem<u8>(a1 + 289);
  if ( v5 != 255 )
    inpSetMidiCtrl(65, v5, mem<u8>(a1 + 290), 0);
  v6 = mem<u32>(a1 + 276);
  mem<u32>(a1 + 280) &= ~0x400u;
  mem<u32>(a1 + 276) = P(v6);
  return -1;
}

// 80218BD8 varGet
s32 varGet(s32 a1, s32 a2, char a3) {
    s32 v3 = 0;
    u32 v4 = 0;

  if ( a2 )
  {
    v3 = set_loword(P(v3), inpGetExCtrl(a1, a3));
  }
  else
  {
    v4 = a3 & 0x1F;
    if ( v4 >= 0x10 )
      return (s16)mem<s32>((char*)(gc<u8>(0x8058864C)) + ((4 * v4) & 0x3FC) - 64);
    else
      return (s16)mem<u32>(a1 + ((4 * v4) & 0x3FC) + 172);
  }
  return (s16)v3;
}

// 80218C40 mcmdVarCalculation
char* mcmdVarCalculation(s32 a1, u32* a2, u8 a3) {
    s32 v3 = 0;
    u8 v7 = 0;
    bool v8 = 0;
    s32 v9 = 0;
    u32 v10 = 0;
    s32 v11 = 0;
    s16 v12 = 0;
    u8 v13 = 0;
    s32 v14 = 0;
    u32 v15 = 0;
    u8 v16 = 0;
    s16 v17 = 0;
    char* result = nullptr;
    u32 v19 = 0;
    s16 v20 = 0;
    s32 v21 = 0;
    s16 v22 = 0;
  v8 = hibyte(mem<u32>(a2)) == 0;
  v7 = mem<u32>(a2 + (1));
  if ( v8 )
  {
    v10 = v7 & 0x1F;
    if ( v10 >= 0x10 )
      v9 = mem<s32>((char*)(gc<u8>(0x8058864C)) + ((4 * v10) & 0x3FC) - 64);
    else
      v9 = mem<u32>(a1 + ((4 * v10) & 0x3FC) + 172);
  }
  else
  {
    v9 = set_loword(P(v9), inpGetExCtrl(a1, v7));
  }
  v11 = (s16)v9;
  if ( a3 == 4 )
  {
    v12 = mem<u32>(a2 + (1)) >> 8;
  }
  else
  {
    v13 = byte1(mem<u32>(a2 + (1)));
    if ( byte2(mem<u32>(a2 + (1))) )
    {
      v14 = set_loword(P(v14), inpGetExCtrl(a1, v13));
    }
    else
    {
      v15 = v13 & 0x1F;
      if ( v15 >= 0x10 )
        v14 = mem<s32>((char*)(gc<u8>(0x8058864C)) + ((4 * v15) & 0x3FC) - 64);
      else
        v14 = mem<u32>(a1 + ((4 * v15) & 0x3FC) + 172);
    }
    v12 = v14;
  }
  if ( a3 == 2 )
  {
    v3 = v11 * v12;
  }
  else
  {
    if ( a3 < 2u )
    {
      if ( a3 )
      {
        v3 = v11 - v12;
        goto LABEL_26;
      }
      goto LABEL_21;
    }
    if ( a3 == 4 )
    {
LABEL_21:
      v3 = v11 + v12;
      goto LABEL_26;
    }
    if ( a3 < 4u )
    {
      if ( v12 )
        v3 = v11 / v12;
      else
        v3 = 0;
    }
  }
LABEL_26:
  v16 = byte1(mem<u32>(a2));
  if ( byte2(mem<u32>(a2)) )
  {
    if ( v3 >= -32768 )
    {
      v17 = 0x7FFF;
      if ( v3 <= 0x7FFF )
        v17 = v3;
    }
    else
    {
      v17 = 0x8000;
    }
    result = P((char*)inpSetExCtrl(a1, v16, v17));
  }
  else
  {
    v19 = v16 & 0x1F;
    if ( v19 >= 0x10 )
    {
      if ( v3 >= -32768 )
      {
        v22 = 0x7FFF;
        if ( v3 <= 0x7FFF )
          v22 = v3;
      }
      else
      {
        v22 = 0x8000;
      }
      result = P((char*)(gc<u8>(0x8058864C)) + ((4 * v19) & 0x3FC));
      mem<u32>((u32)(result) - 4 * (16)) = v22;
    }
    else
    {
      if ( v3 >= -32768 )
      {
        v20 = 0x7FFF;
        if ( v3 <= 0x7FFF )
          v20 = v3;
      }
      else
      {
        v20 = 0x8000;
      }
      v21 = (4 * v19) & 0x3FC;
      mem<u32>(a1 + v21 + 172) = P(v20);
      result = P((char*)(a1 + v21));
    }
  }
  return result;
}

// 80218E60 mcmdIfVarCompare
s32 mcmdIfVarCompare(s32 a1, s32* a2, char a3) {
    u32 v3 = 0;
    s32 v5 = 0;
    s32 v8 = 0;
    u32 v9 = 0;
    s32 result = 0;
    u32 v11 = 0;
    u32 v12 = 0;
    u32 v13 = 0;
  v5 = mem<s32>(a2);
  if ( byte2(v5) )
  {
    v8 = (u16)inpGetExCtrl(a1, byte1(v5));
  }
  else
  {
    v9 = byte1(v5) & 0x1F;
    if ( v9 >= 0x10 )
      v8 = mem<s32>((char*)(gc<u8>(0x8058864C)) + ((4 * v9) & 0x3FC) - 64);
    else
      v8 = mem<u32>(a1 + ((4 * v9) & 0x3FC) + 172);
  }
  if ( hibyte(mem<s32>(a2)) )
  {
    result = inpGetExCtrl(a1, mem<s32>(a2 + (1)));
    v11 = (u16)result;
  }
  else
  {
    v12 = mem<s32>(a2 + (1)) & 0x1F;
    if ( v12 >= 0x10 )
    {
      result = (s32)(gc<u8>(0x8058864C)) + ((4 * v12) & 0x3FC);
      v11 = mem<u32>(result - 64);
    }
    else
    {
      result = a1 + ((4 * v12) & 0x3FC);
      v11 = mem<u32>(result + 172);
    }
  }
  if ( a3 == 1 )
  {
    result = (s32)(v11 ^ v8) >> 1;
    v3 = (result - ((v11 ^ v8) & v11)) >> 31;
  }
  else if ( !a3 )
  {
    v3 = set_lobyte(P(v3), v11 == v8);
  }
  v13 = mem<s32>(a2 + (1));
  if ( byte2(v13) )
    v3 = set_lobyte(P(v3), (u8)v3 == 0);
  if ( (u8)v3 )
  {
    result = mem<u32>(a1 + 52);
    mem<u32>(a1 + 56) = P(result + ((v13 >> 13) & 0x7FFF8));
  }
  return result;
}

// 80218FAC mcmdSendMessage
s32 mcmdSendMessage(s32 a1, u32* a2) {
    u32 v2 = 0;
    u32 v3 = 0;
    s32 v4 = 0;
    u32 v5 = 0;
    u32 v6 = 0;
    u8 i = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 InternalId = 0;
    s32 v13 = 0;
    u32 v14 = 0;
    s32 v15 = 0;
    u32 v16 = 0;
    u32 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    u32 v21 = 0;
    s32 v22 = 0;

  v2 = mem<u32>(a2 + (1));
  v3 = (v2 >> 8) & 0x1F;
  if ( v3 >= 0x10 )
    v4 = mem<s32>((char*)(gc<u8>(0x8058864C)) + ((4 * v3) & 0x3FC) - 64);
  else
    v4 = mem<u32>(a1 + ((4 * v3) & 0x3FC) + 172);
  v5 = mem<u32>(a2);
  if ( byte2(v5) )
  {
    v16 = v2 & 0x1F;
    if ( v16 >= 0x10 )
      v17 = mem<s32>((char*)(gc<u8>(0x8058864C)) + ((4 * v16) & 0x3FC) - 64);
    else
      v17 = mem<u32>(a1 + ((4 * v16) & 0x3FC) + 172);
    a1 = vidGetInternalId(v17);
    if ( a1 != -1 )
    {
      a1 = mem<s32>(gc<u8>(0x805AC2D8)) + 1112 * (u8)a1;
      v21 = mem<u8>(a1 + 1088);
      if ( v21 < 4 )
      {
        mem<u8>(a1 + 1088) = P(v21 + 1);
        mem<u32>(a1 + 4 * mem<u8>(a1 + 1090) + 1092) = P(v4);
        mem<u8>(a1 + 1090) = P((mem<u8>(a1 + 1090) + 1) & 3);
        if ( mem<u8>(a1 + 104) )
        {
          if ( mem<u32>(a1 + 88) )
          {
            mem<u32>(a1 + 56) = P(mem<u32>(a1 + 100));
            v22 = mem<u32>(a1 + 88);
            mem<u32>(a1 + 52) = P(v22);
            mem<u32>(a1 + 88) = 0;
            return macMakeActive(a1, v22, v20, v19, v18);
          }
        }
      }
    }
  }
  else
  {
    v6 = hiword(v5);
    if ( hiword(v5) == 0xFFFF )
    {
      if ( mem<s32>(gc<u8>(0x805AC2DC)) )
        return call_fn<s32>(mem<u32>(gc<u8>(0x805AC2DC)), mem<u32>(mem<u32>(a1 + 248) + 8), v4);
    }
    else
    {
      for ( i = 0; ; ++i )
      {
        a1 = i;
        if ( i >= (u32)(u8)mem<u8>(gc<u8>(0x80587DF8)) )
          break;
        v8 = mem<s32>(gc<u8>(0x805AC2D8)) + 1112 * i;
        if ( mem<u32>(v8 + 52) )
        {
          if ( v6 == mem<u16>(v8 + 260) )
          {
            InternalId = vidGetInternalId(P(mem<u32>(mem<u32>(v8 + 248) + 8)));
            if ( InternalId != -1 )
            {
              v13 = mem<s32>(gc<u8>(0x805AC2D8)) + 1112 * (u8)InternalId;
              v14 = mem<u8>(v13 + 1088);
              if ( v14 < 4 )
              {
                mem<u8>(v13 + 1088) = P(v14 + 1);
                mem<u32>(v13 + 4 * mem<u8>(v13 + 1090) + 1092) = P(v4);
                mem<u8>(v13 + 1090) = P((mem<u8>(v13 + 1090) + 1) & 3);
                if ( mem<u8>(v13 + 104) )
                {
                  if ( mem<u32>(v13 + 88) )
                  {
                    mem<u32>(v13 + 56) = P(mem<u32>(v13 + 100));
                    v15 = mem<u32>(v13 + 88);
                    mem<u32>(v13 + 52) = P(v15);
                    mem<u32>(v13 + 88) = 0;
                    macMakeActive(v13, v15, v11, v10, v9);
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  return a1;
}

// 802191F0 mcmdGetVID
char* mcmdGetVID(s32 a1, u32* a2) {
    u32 v2 = 0;
    u32 v3 = 0;
    s32 v4 = 0;
    char* result = nullptr;
    u32 v6 = 0;
    s32 v7 = 0;

  v2 = mem<u32>(a2);
  if ( byte1(v2) )
  {
    v6 = (v2 >> 8) & 0x1F;
    v7 = mem<u32>(a1 + 264);
    if ( v6 >= 0x10 )
    {
      result = P((char*)(gc<u8>(0x8058864C)) + ((4 * v6) & 0x3FC));
      mem<u32>((u32)(result) - 4 * (16)) = v7;
    }
    else
    {
      result = P((char*)(a1 + ((4 * v6) & 0x3FC)));
      mem<u32>(reinterpret_cast<u8*>(result) + 172) = P(v7);
    }
  }
  else
  {
    v3 = (v2 >> 8) & 0x1F;
    v4 = mem<u32>(mem<u32>(a1 + 248) + 8);
    if ( v3 >= 0x10 )
    {
      result = P((char*)(gc<u8>(0x8058864C)) + ((4 * v3) & 0x3FC));
      mem<u32>((u32)(result) - 4 * (16)) = v4;
    }
    else
    {
      result = P((char*)(a1 + ((4 * v3) & 0x3FC)));
      mem<u32>(reinterpret_cast<u8*>(result) + 172) = P(v4);
    }
  }
  return result;
}

// 80219270 mcmdSetKeyGroup
s32 mcmdSetKeyGroup(s32 a1, u32* a2) {
    s32 v2 = 0;
    s32 result = 0;
    s32 v5 = 0;
    u32 v6 = 0;
    u32 i = 0;
  v2 = 0;
  mem<u8>(a1 + 262) = 0;
  result = (u8)byte1(mem<u32>(a2));
  v5 = (u8)byte2(mem<u32>(a2));
  v6 = (-result | (u32)result) >> 31;
  if ( byte2(mem<u32>(a2)) )
  {
    result = (s32)(gc<u8>(0x80580000));
    for ( i = 0; i < (u8)mem<u8>(gc<u8>(0x80587DF8)); ++i )
    {
      result = mem<s32>(gc<u8>(0x805AC2D8)) + v2;
      if ( mem<u32>(mem<s32>(gc<u8>(0x805AC2D8)) + v2 + 52) && (mem<u32>(result + 280) & 2) == 0 && v5 == mem<u8>(result + 262) )
      {
        if ( v6 )
          result = voiceKill(i);
        else
          result = macSetExternalKeyoff(result);
      }
      v2 += 1112;
    }
    mem<u8>(a1 + 262) = P(v5);
  }
  return result;
}

// 8021934C macHandleActive
s32 macHandleActive(s32 a1) {
    BeFrame frame_(48);  // original stack layout
    auto v49 = frame_.ref<u32>(8);
    auto v50 = frame_.array<u32>(12);
    s64 v1 = 0;
    s32 v2 = 0;
    s32 v3 = 0;
    s64 v5 = 0;
    s32 v6 = 0;
    u8 MidiLastNote = 0;
    s32 v8 = 0;
    char* ChannelDefaults = nullptr;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 result = 0;
    s32* v17 = nullptr;
    s32 v18 = 0;
    u8 v19 = 0;
    s32 v20 = 0;
    u32 v21 = 0;
    s32 v22 = 0;
    u32 v23 = 0;
    s32 v24 = 0;
    u32 v25 = 0;
    u32 v26 = 0;
    s16 v27 = 0;
    s32 v28 = 0;
    s32 v29 = 0;
    s32 v30 = 0;
    s32 v31 = 0;
    u32 v32 = 0;
    s32 v33 = 0;
    s32 v34 = 0;
    f64 v35 = 0;
    bool v36 = 0;
    s32 v37 = 0;
    s32 v38 = 0;
    s32 v39 = 0;
    u32 v40 = 0;
    s32 v41 = 0;
    s16 v42 = 0;
    s32 v43 = 0;
    u8 v44 = 0;
    s32 v45 = 0;
    u32 v46 = 0;
    s32 v47 = 0;
    u32 v48 = 0;
  v1 = set_hidword(v1, P(mem<u32>(a1 + 280)));
  v2 = mem<u32>(a1 + 276);
  v3 = 0;
  v5 = v1 & 0x300000000LL;
  if ( (v1 & 0x300000000LL) != 0 )
  {
    v5 = set_hidword(v5, P((u8)((u64)(v1) >> 32) & 1));
    if ( v5 )
    {
      mem<u32>(a1 + 280) = P((u32)((u64)(v1) >> 32) & 0xFFFFFFFE);
      mem<u32>(a1 + 276) = P(v2);
      hwBreak((u8)mem<u32>(a1 + 244));
    }
    v6 = mem<u8>(a1 + 533) << 16;
    mem<u32>(a1 + 388) = P(v6);
    mem<u32>(a1 + 372) = P(v6);
    mem<u32>(a1 + 392) = 0;
    mem<u32>(a1 + 376) = 0;
    mem<u32>(a1 + 344) = P(mem<u8>(a1 + 532) << 16);
    mem<u8>(a1 + 406) = 0;
    mem<u32>(a1 + 348) = P(mem<u32>(a1 + 344));
    mem<u8>(a1 + 289) = P(mem<u8>(a1 + 534));
    mem<u8>(a1 + 290) = P(mem<u8>(a1 + 535));
    mem<u8>(a1 + 291) = P(mem<u8>(a1 + 536));
    mem<u8>(a1 + 288) = P(mem<u8>(a1 + 537));
    mem<u8>(a1 + 407) = P(mem<u8>(a1 + 540));
    mem<u8>(a1 + 262) = 0;
    mem<u16>(a1 + 340) = 0;
    mem<u16>(a1 + 368) = 0;
    inpInit(a1);
    MidiLastNote = inpGetMidiLastNote(mem<u8>(a1 + 289), mem<u8>(a1 + 290));
    if ( MidiLastNote == 255 )
      mem<u8>(a1 + 306) = P(mem<u8>(a1 + 305));
    else
      mem<u8>(a1 + 306) = P(MidiLastNote);
    inpSetMidiLastNote(mem<u8>(a1 + 289), mem<u8>(a1 + 290), mem<u8>(a1 + 305));
    voiceSetLastStarted(P((u8*)a1));
    mem<u8>(a1 + 286) = P(mem<u8>(a1 + 538));
    mem<u8>(a1 + 287) = P(mem<u8>(a1 + 539));
    mem<u32>(a1 + 320) = 0;
    mem<u32>(a1 + 312) = 25600;
    mem<u8>(a1 + 307) = 0;
    v8 = mem<u8>(a1 + 289);
    if ( v8 == 255 )
      mem<u16>(a1 + 308) = 0;
    else
      mem<u16>(a1 + 308) = P(inpGetMidiCtrl(0x41u, v8, mem<u8>(a1 + 290)));
    ChannelDefaults = P(inpGetChannelDefaults(mem<u8>(a1 + 289), mem<u8>(a1 + 290)));
    mem<u8>(a1 + 474) = P(*ChannelDefaults);
    mem<u8>(a1 + 475) = P(*ChannelDefaults);
    mem<u32>(a1 + 480) = P(mem<u32>(ChannelDefaults + 1));
    mem<u32>(a1 + 484) = P(mem<u32>(ChannelDefaults + 5));
    mem<u8>(a1 + 404) = 0x80;
    mem<u8>(a1 + 405) = 0;
    mem<u16>(a1 + 170) = 0;
    mem<u8>(a1 + 444) = 0;
    mem<u8>(a1 + 445) = 0;
    mem<u32>(a1 + 420) = 0;
    mem<u32>(a1 + 424) = 0;
    mem<u32>(a1 + 452) = 0;
    mem<u32>(a1 + 456) = 0x7FFF;
    mem<u32>(a1 + 464) = 0;
    mem<u32>(a1 + 468) = 0x7FFF;
    mem<u32>(a1 + 80) = 0;
    mem<u32>(a1 + 84) = 0;
    mem<u32>(a1 + 88) = 0;
    mem<u8>(a1 + 104) = 0;
    mem<u32>(a1 + 292) = -1;
    mem<u32>(a1 + 296) = -1;
    mem<u16>(a1 + 300) = -1;
    mem<u16>(a1 + 476) = 0x2000;
    mem<u16>(a1 + 1108) = 0;
    mem<u32>(a1 + 280) &= 8u;
    mem<u32>(a1 + 276) = 0;
    mem<u32>(a1 + 276) |= 0x3000u;
    gc_memset(a1 + 172, 0, 0x40u);
    v10 = hidword(mem<u64>(gc<u8>(0x805AC358)));
    mem<u32>(a1 + 164) = P(mem<u64>(gc<u8>(0x805AC358)));
    mem<u32>(a1 + 160) = P(v10);
    v11 = hidword(mem<u64>(gc<u8>(0x805AC358)));
    v12 = mem<u64>(gc<u8>(0x805AC358));
    mem<u32>(a1 + 148) = P(mem<u64>(gc<u8>(0x805AC358)));
    mem<u32>(a1 + 144) = P(v11);
    synthStartSynthJobHandling(a1, v12, v15, v14, v13);
  }
  mem<u8>(gc<u8>(0x805AC368)) = 0;
  do
  {
    result = (u8)mem<u8>(gc<u8>(0x805AC368))++ + 1;
    if ( (u8)mem<u8>(gc<u8>(0x805AC368)) > 0x20u )
      break;
    v17 = P(mem<u32>(a1 + 56));
    v18 = 0;
    mem<s32>(gc<u8>(0x805AC350)) = P(mem<s32>(v17));
    result = mem<s32>(v17 + (1));
    mem<s32>(gc<u8>(0x805AC354)) = P(result);
    mem<u32>(a1 + 56) = P(v17 + 2);
    v19 = byte2(mem<s32>(gc<u8>(0x805AC350)));
    switch ( mem<s32>(gc<u8>(0x805AC350)) & 0x7F )
    {
      case 0:
      case 1:
        vidRemoveVoiceReferences(P((u32*)a1));
        result = voiceFree(a1);
        v18 = 1;
        continue;
      case 2:
        result = mem<u16>(a1 + 302);
        if ( result >= byte2(mem<s32>(gc<u8>(0x805AC350))) )
        {
          result = sub_80215A68(hiword(mem<s32>(gc<u8>(0x805AC350))));
          if ( result )
          {
            mem<u32>(a1 + 52) = P(result);
            mem<u32>(a1 + 56) = P(result + ((8 * mem<s32>(gc<u8>(0x805AC354))) & 0x7FFF8));
          }
        }
        continue;
      case 3:
        result = (u8)byte1(mem<u32>(a1 + 344));
        if ( result >= (u32)byte2(mem<s32>(gc<u8>(0x805AC350))) )
        {
          result = sub_80215A68(hiword(mem<s32>(gc<u8>(0x805AC350))));
          if ( result )
          {
            mem<u32>(a1 + 52) = P(result);
            mem<u32>(a1 + 56) = P(result + ((8 * mem<s32>(gc<u8>(0x805AC354))) & 0x7FFF8));
          }
        }
        continue;
      case 4:
        result = mcmdWait(P((u32*)a1), P(P(gc<u8>(0x805AC350))));
        v18 = result;
        continue;
      case 5:
        result = mcmdLoop(a1, P(P(gc<u8>(0x805AC350))));
        continue;
      case 6:
        result = sub_80215A68(hiword(mem<s32>(gc<u8>(0x805AC350))));
        if ( result )
        {
          mem<u32>(a1 + 52) = P(result);
          v20 = 0;
          mem<u32>(a1 + 56) = P(result + ((8 * mem<s32>(gc<u8>(0x805AC354))) & 0x7FFF8));
        }
        else
        {
          vidRemoveVoiceReferences(P((u32*)a1));
          result = voiceFree(a1);
          v20 = 1;
        }
        v18 = v20;
        continue;
      case 7:
        mem<s32>(gc<u8>(0x805AC354)) = P(set_byte2(P(mem<s32>(gc<u8>(0x805AC354))), 1));
        result = mcmdWait(P((u32*)a1), P(P(gc<u8>(0x805AC350))));
        v18 = result;
        continue;
      case 8:
        result = mcmdPlayMacro(a1, P(P(gc<u8>(0x805AC350))));
        continue;
      case 9:
        v21 = 0;
        result = mem<u8>(a1 + 305) + byte2(mem<s32>(gc<u8>(0x805AC350)));
        v22 = 0;
        v23 = (result << 8) | mem<s32>(gc<u8>(0x805AC350)) & 0xFFFF0000;
        while ( v21 < (u8)mem<u8>(gc<u8>(0x80587DF8)) )
        {
          result = mem<s32>(gc<u8>(0x805AC2D8));
          v24 = v23 | v21;
          if ( mem<u32>(mem<s32>(gc<u8>(0x805AC2D8)) + v22 + 244) == (v23 | v21) && v24 != -1 )
          {
            result = mem<s32>(gc<u8>(0x805AC2D8)) + 1112 * (u8)(v23 | v21);
            if ( v24 == mem<u32>(result + 244) )
              result = macSetExternalKeyoff(result);
          }
          v22 += 1112;
          ++v21;
        }
        continue;
      case 0xA:
        if ( mem<u8>(a1 + 289) != 255 )
        {
          result = (u8)((u32)inpGetModulation(a1) >> 7);
          if ( result >= (u32)byte2(mem<s32>(gc<u8>(0x805AC350))) )
          {
            result = sub_80215A68(hiword(mem<s32>(gc<u8>(0x805AC350))));
            if ( result )
            {
              mem<u32>(a1 + 52) = P(result);
              mem<u32>(a1 + 56) = P(result + ((8 * mem<s32>(gc<u8>(0x805AC354))) & 0x7FFF8));
            }
          }
        }
        continue;
      case 0xB:
        v3 = byte1(mem<s32>(gc<u8>(0x805AC350)));
        result = ((((mem<u16>(a1 + 302) - byte1(mem<s32>(gc<u8>(0x805AC350)))) << 16) * sbyte2(mem<s32>(gc<u8>(0x805AC350)))) >> 7) + (((u32)mem<s32>(gc<u8>(0x805AC350)) >> 8) & 0xFF0000);
        if ( result >= 0 )
        {
          v25 = 8323072;
          if ( result <= 8323072 )
            v25 = ((((mem<u16>(a1 + 302) - byte1(mem<s32>(gc<u8>(0x805AC350)))) << 16) * sbyte2(mem<s32>(gc<u8>(0x805AC350)))) >> 7) + (((u32)mem<s32>(gc<u8>(0x805AC350)) >> 8) & 0xFF0000);
        }
        else
        {
          v25 = 0;
        }
        mem<u32>(a1 + 388) = P(v25);
        mem<u32>(a1 + 372) = P(v25);
        continue;
      case 0xC:
        result = (s32)mcmdSetADSR(a1, P(P(gc<u8>(0x805AC350))));
        continue;
      case 0xD:
        result = mcmdScaleVolume(P((u32*)a1), P(P(gc<u8>(0x805AC350))));
        continue;
      case 0xE:
        result = mcmdSetPanning(P((u32*)a1), P(P(gc<u8>(0x805AC350))));
        continue;
      case 0xF:
        result = mcmdEnvelope(P((u32*)a1), P(P(gc<u8>(0x805AC350))));
        continue;
      case 0x10:
        result = mcmdStartSample(a1, P(P(gc<u8>(0x805AC350))));
        continue;
      case 0x11:
        result = hwBreak((u8)mem<u32>(a1 + 244));
        continue;
      case 0x12:
        mem<u32>(a1 + 280) |= 0x80u;
        result = synthKeyStateUpdate(a1, (s32)v17, v3, v2, shidword(v1));
        continue;
      case 0x13:
        result = (u8)sndRand();
        if ( result >= (u32)byte2(mem<s32>(gc<u8>(0x805AC350))) )
        {
          result = sub_80215A68(hiword(mem<s32>(gc<u8>(0x805AC350))));
          if ( result )
          {
            mem<u32>(a1 + 52) = P(result);
            mem<u32>(a1 + 56) = P(result + ((8 * mem<s32>(gc<u8>(0x805AC354))) & 0x7FFF8));
          }
        }
        continue;
      case 0x14:
        result = mcmdFadeIn(P((u32*)a1), P(P(gc<u8>(0x805AC350))));
        continue;
      case 0x15:
        result = mcmdSetSurroundPanning(P((u32*)a1), P(P(gc<u8>(0x805AC350))));
        continue;
      case 0x16:
        result = mcmdSetADSRFromCtrl(a1, P(P(gc<u8>(0x805AC350))));
        continue;
      case 0x17:
        result = mcmdRandomKey(a1, P(P(gc<u8>(0x805AC350))));
        continue;
      case 0x18:
        result = mcmdAddKey(a1, P(P(gc<u8>(0x805AC350))));
        v18 = result;
        continue;
      case 0x19:
        mem<u16>(a1 + 302) = P(((u32)mem<s32>(gc<u8>(0x805AC350)) >> 8) & 0x7F);
        mem<u8>(a1 + 304) = P(byte1(mem<s32>(gc<u8>(0x805AC350))));
        if ( voiceIsLastStarted(a1) )
          inpSetMidiLastNote(mem<u8>(a1 + 289), mem<u8>(a1 + 290), mem<u16>(a1 + 302));
        goto LABEL_63;
      case 0x1A:
        mem<u16>(a1 + 302) = P(mem<u8>(a1 + 306) + sbyte2(mem<s32>(gc<u8>(0x805AC350))));
        v26 = mem<u16>(a1 + 302);
        if ( (v26 & 0x8000u) == 0 )
        {
          v27 = 127;
          if ( v26 <= 0x7F )
            v27 = mem<u16>(a1 + 302);
        }
        else
        {
          v27 = 0;
        }
        mem<u16>(a1 + 302) = P(v27);
        mem<u8>(a1 + 304) = P(byte1(mem<s32>(gc<u8>(0x805AC350))));
        v28 = mem<u8>(a1 + 289);
        if ( v28 != 255 )
          inpSetMidiLastNote(v28, mem<u8>(a1 + 290), mem<u16>(a1 + 302));
LABEL_63:
        mem<s32>(gc<u8>(0x805AC350)) = 4;
        result = mcmdWait(P((u32*)a1), P(P(gc<u8>(0x805AC350))));
        v18 = result;
        continue;
      case 0x1B:
        result = mcmdPortamento(a1, P(P(gc<u8>(0x805AC350))));
        continue;
      case 0x1C:
        result = mcmdVibrato(a1, P(P(gc<u8>(0x805AC350))));
        continue;
      case 0x1D:
        mem<u32>(a1 + 420) = 0;
        mem<u8>(a1 + 444) = P(byte2(mem<s32>(gc<u8>(0x805AC350))));
        mem<u32>(a1 + 436) = P(mem<u8>(a1 + 444) << 16);
        if ( mem<s32>(gc<u8>(0x805AC350)) < 0 )
          v29 = -hwFrq2Pitch(-shiword(mem<s32>(gc<u8>(0x805AC350))));
        else
          v29 = hwFrq2Pitch(shiword(mem<s32>(gc<u8>(0x805AC350))));
        mem<u32>(a1 + 428) = P(v29 << 16);
        mem<s32>(gc<u8>(0x805AC350)) = 0;
        result = mcmdWait(P((u32*)a1), P(P(gc<u8>(0x805AC350))));
        v18 = result;
        continue;
      case 0x1E:
        mem<u32>(a1 + 424) = 0;
        mem<u8>(a1 + 445) = P(byte2(mem<s32>(gc<u8>(0x805AC350))));
        mem<u32>(a1 + 440) = P(mem<u8>(a1 + 445) << 16);
        if ( mem<s32>(gc<u8>(0x805AC350)) < 0 )
          v30 = -hwFrq2Pitch(-shiword(mem<s32>(gc<u8>(0x805AC350))));
        else
          v30 = hwFrq2Pitch(shiword(mem<s32>(gc<u8>(0x805AC350))));
        mem<u32>(a1 + 432) = P(v30 << 16);
        mem<s32>(gc<u8>(0x805AC350)) = 0;
        result = mcmdWait(P((u32*)a1), P(P(gc<u8>(0x805AC350))));
        v18 = result;
        continue;
      case 0x1F:
        mem<u32>(a1 + 296) = P((u32)mem<s32>(gc<u8>(0x805AC350)) >> 8);
        mem<u32>(a1 + 296) |= (u8)mem<s32>(gc<u8>(0x805AC354));
        result = mem<u32>(a1 + 292);
        if ( result != -1 )
          result = DoSetPitch(a1);
        continue;
      case 0x20:
        result = (s32)mcmdSetPitchADSR(a1, P(P(gc<u8>(0x805AC350))));
        continue;
      case 0x21:
        v31 = (u16)((u32)mem<s32>(gc<u8>(0x805AC350)) >> 8);
        if ( hibyte(mem<s32>(gc<u8>(0x805AC350))) )
          v32 = (u32)((mem<u32>(a1 + 348) >> 5) * v31) >> 7;
        else
          v32 = (u32)((mem<u32>(a1 + 344) >> 5) * v31) >> 7;
        mem<u32>(a1 + 344) = P(v32);
        result = mem<u32>(a1 + 344);
        if ( (u32)result > 0x7F0000 )
          mem<u32>(a1 + 344) = 8323072;
        mem<u32>(a1 + 276) |= 0x1000u;
        continue;
      case 0x22:
        mem<u16>(a1 + 340) = P(sbyte2(mem<s32>(gc<u8>(0x805AC350))) << 8);
        v33 = mem<s16>(a1 + 340);
        result = (u32)((u64)(1374389535LL * (sbyte1(mem<s32>(gc<u8>(0x805AC350))) << 8)) >> 32) >> 31;
        if ( v33 < 0 )
          v34 = v33 - (sbyte1(mem<s32>(gc<u8>(0x805AC350))) << 8) / 100;
        else
          v34 = v33 + (sbyte1(mem<s32>(gc<u8>(0x805AC350))) << 8) / 100;
        mem<u16>(a1 + 340) = P(v34);
        continue;
      case 0x23:
        v35 = 1.0f;
        mem<u16>(a1 + 368) = P((u32)mem<s32>(gc<u8>(0x805AC350)) >> 8);
        mem<u16>(a1 + 370) = P(mem<s32>(gc<u8>(0x805AC354)));
        mem<f32>(a1 + 364) = v35;
        continue;
      case 0x24:
        if ( mem<u8>(a1 + 140) )
        {
          mem<u32>(a1 + 52) = P(mem<u32>(a1 + 8 * mem<u8>(a1 + 141) + 108));
          mem<u32>(a1 + 56) = P(mem<u32>(a1 + 8 * mem<u8>(a1 + 141) + 112));
          mem<u8>(a1 + 141) = P((mem<u8>(a1 + 141) - 1) & 3);
          result = mem<u8>(a1 + 140);
          mem<u8>(a1 + 140) = P(result - 1);
        }
        continue;
      case 0x25:
        result = mcmdGosub(a1, P(P(gc<u8>(0x805AC350))));
        v18 = result;
        continue;
      case 0x28:
        result = sub_80215A68(hiword(mem<s32>(gc<u8>(0x805AC350))));
        if ( result )
        {
          v3 = byte2(mem<s32>(gc<u8>(0x805AC350)));
          v36 = byte2(mem<s32>(gc<u8>(0x805AC350))) == 0;
          v2 = a1 + (((u32)mem<s32>(gc<u8>(0x805AC350)) >> 6) & 0x3FC);
          mem<u32>(v2 + 80) = P(result);
          result += (8 * mem<s32>(gc<u8>(0x805AC354))) & 0x7FFF8;
          mem<u32>(v2 + 92) = P(result);
          mem<u8>(a1 + 104) = 1;
          if ( v36 )
          {
            v37 = mem<u32>(a1 + 276);
            v2 = 256;
            v3 = mem<u32>(a1 + 280);
            v1 = set_hidword(v1, P(8));
            result = v3 & 8 ^ 8;
            if ( !(result | v37 & 0x100 ^ 0x100) )
            {
              mem<u32>(a1 + 280) = P(v3);
              mem<u32>(a1 + 276) = P(v37 | 0x400);
            }
          }
        }
        continue;
      case 0x29:
        result = ((u32)mem<s32>(gc<u8>(0x805AC350)) >> 6) & 0x3FC;
        v38 = 0;
        mem<u32>(a1 + result + 80) = 0;
        break;
      case 0x2A:
        result = mcmdSendMessage(a1, P((u32*)(gc<u8>(0x805AC350))));
        continue;
      case 0x2B:
        v3 = 0;
        if ( mem<u8>(a1 + 1088) )
        {
          v39 = mem<u8>(a1 + 1089);
          v3 = mem<u32>(a1 + ((4 * v39) & 0x3FC) + 1092);
          mem<u8>(a1 + 1089) = P((v39 + 1) & 3);
          --mem<u8>(a1 + 1088);
        }
        v40 = ((u32)mem<s32>(gc<u8>(0x805AC350)) >> 8) & 0x1F;
        if ( v40 >= 0x10 )
        {
          result = (s32)(gc<u8>(0x8058864C)) + ((4 * v40) & 0x3FC);
          mem<u32>(result - 64) = P(v3);
        }
        else
        {
          result = (4 * v40) & 0x3FC;
          mem<u32>(a1 + result + 172) = P(v3);
        }
        continue;
      case 0x2C:
        result = (s32)mcmdGetVID(a1, P((u32*)(gc<u8>(0x805AC350))));
        continue;
      case 0x30:
        v41 = (mem<u32>(a1 + 272) >> 15) + shiword(mem<s32>(gc<u8>(0x805AC350)));
        if ( v41 >= 0 )
        {
          if ( v41 <= 0xFFFF )
            mem<u32>(a1 + 272) = P(v41 << 15);
          else
            mem<u32>(a1 + 272) = 2147450880;
        }
        else
        {
          mem<u32>(a1 + 272) = 0;
        }
        result = hwSetPriority( (u8)mem<u32>(a1 + 244), (mem<u8>(a1 + 268) << 24) | (mem<u32>(a1 + 272) >> 15) & 0xFFFFFF);
        continue;
      case 0x31:
        mem<u32>(a1 + 272) = P(((u32)mem<s32>(gc<u8>(0x805AC350)) >> 1) & 0x7FFF8000);
        result = hwSetPriority( (u8)mem<u32>(a1 + 244), (mem<u8>(a1 + 268) << 24) | (mem<u32>(a1 + 272) >> 15) & 0xFFFFFF);
        continue;
      case 0x32:
        result = (s32)(gc<u8>(0x8058864C));
        mem<s32>((char*)(gc<u8>(0x8058864C)) + (((u32)mem<s32>(gc<u8>(0x805AC350)) >> 6) & 0x3FC)) = P(byte1(mem<s32>(gc<u8>(0x805AC350))));
        continue;
      case 0x33:
        mem<u16>(a1 + 474) = P(mem<u16>((char*)(gc<u8>(0x805AC350)) + 1));
        continue;
      case 0x34:
        mem<u8>(a1 + 404) = P(byte2(mem<s32>(gc<u8>(0x805AC350))));
        mem<u8>(a1 + 405) = P(byte1(mem<s32>(gc<u8>(0x805AC350))));
        continue;
      case 0x35:
        mem<u32>(a1 + 280) |= 0x10000u;
        continue;
      case 0x36:
        result = voiceSetPriority(a1, byte2(mem<s32>(gc<u8>(0x805AC350))), v3, v2, shidword(v1), v1);
        continue;
      case 0x37:
        v42 = mem<u8>(a1 + 268) + hiword(mem<s32>(gc<u8>(0x805AC350)));
        v43 = v42;
        if ( v42 >= 0 )
        {
          v44 = -1;
          if ( v43 <= 255 )
            v44 = v43;
        }
        else
        {
          v44 = 0;
        }
        result = voiceSetPriority(a1, v44, v3, v2, shidword(v1), v1);
        continue;
      case 0x38:
        result = mem<s32>(gc<u8>(0x805AC354));
        if ( mem<s32>(gc<u8>(0x805AC354)) )
          mem<u16>(a1 + 270) = P((mem<u32>(a1 + 272) >> 8) / (u32)mem<s32>(gc<u8>(0x805AC354)));
        else
          mem<u16>(a1 + 270) = 0;
        continue;
      case 0x39:
        v45 = 1966080000;
        v46 = hiword(mem<s32>(gc<u8>(0x805AC350))) + (((u16)mem<s32>(gc<u8>(0x805AC354)) * (u8)byte1(mem<u32>(a1 + 344))) >> 7);
        if ( v46 <= 0xEA60 )
          v45 = v46 << 15;
        mem<u32>(a1 + 272) = P(v45);
        result = hwSetPriority( (u8)mem<u32>(a1 + 244), (mem<u8>(a1 + 268) << 24) | (mem<u32>(a1 + 272) >> 15) & 0xFFFFFF);
        continue;
      case 0x40:
        result = mcmdVolumeSelect(P((u32*)a1), P(P(gc<u8>(0x805AC350))));
        continue;
      case 0x41:
        result = mcmdPanningSelect(P((u32*)a1), P(P(gc<u8>(0x805AC350))));
        continue;
      case 0x42:
        result = mcmdPitchWheelSelect(P((u32*)a1), P(P(gc<u8>(0x805AC350))));
        continue;
      case 0x43:
        result = mcmdModWheelSelect(P((u32*)a1), P(P(gc<u8>(0x805AC350))));
        continue;
      case 0x44:
        result = mcmdPedalSelect(P((u32*)a1), P(P(gc<u8>(0x805AC350))));
        continue;
      case 0x45:
        result = mcmdPortamentoSelect(P((u32*)a1), P(P(gc<u8>(0x805AC350))));
        continue;
      case 0x46:
        result = mcmdReverbSelect(P((u32*)a1), P(P(gc<u8>(0x805AC350))));
        continue;
      case 0x47:
        result = mcmdSurroundPanningSelect(P((u32*)a1), P(P(gc<u8>(0x805AC350))));
        continue;
      case 0x48:
        result = mcmdDopplerSelect(P((u32*)a1), P(P(gc<u8>(0x805AC350))));
        continue;
      case 0x49:
        result = mcmdTremoloSelect(P((u32*)a1), P(P(gc<u8>(0x805AC350))));
        continue;
      case 0x4A:
        result = mcmdPreAuxASelect(P((u32*)a1), P(P(gc<u8>(0x805AC350))));
        continue;
      case 0x4B:
        result = mcmdPreAuxBSelect(P((u32*)a1), P(P(gc<u8>(0x805AC350))));
        continue;
      case 0x4C:
        result = mcmdPostAuxBSelect(P((u32*)a1), P(P(gc<u8>(0x805AC350))));
        continue;
      case 0x4D:
        result = mcmdAuxAFXSelect(a1, P(P(gc<u8>(0x805AC350))));
        continue;
      case 0x4E:
        result = mcmdAuxBFXSelect(a1, P(P(gc<u8>(0x805AC350))));
        continue;
      case 0x50:
        v49 = hiword(mem<s32>(gc<u8>(0x805AC350)));
        result = (s32)sndConvertMs(P((frame_ + 8)));
        v47 = a1 + 12 * v19;
        if ( mem<u32>(v47 + 452) )
        {
          v50[0] = (u16)mem<s32>(gc<u8>(0x805AC354));
          result = (s32)sndConvertMs(P(v50));
          mem<u32>(v47 + 448) = P(v50[0]);
        }
        mem<u32>(v47 + 452) = P(v49);
        continue;
      case 0x58:
        result = byte2(mem<s32>(gc<u8>(0x805AC350)));
        mem<u8>(a1 + 406) = P((-byte2(mem<s32>(gc<u8>(0x805AC350))) | byte2(mem<s32>(gc<u8>(0x805AC350)))) < 0);
        mem<u8>(a1 + 407) = P(byte1(mem<s32>(gc<u8>(0x805AC350))) == 0);
        continue;
      case 0x59:
        result = mcmdSetKeyGroup(a1, P(P(gc<u8>(0x805AC350))));
        continue;
      case 0x5A:
        hwSetSRCType((u8)mem<u32>(a1 + 244), byte2(mem<s32>(gc<u8>(0x805AC350))));
        result = hwSetPolyPhaseFilter((u8)mem<u32>(a1 + 244), byte1(mem<s32>(gc<u8>(0x805AC350))));
        mem<u32>(a1 + 276) |= 0x800u;
        continue;
      case 0x5E:
        result = mcmdFilterSwitchSelect(P((u32*)a1), P(P(gc<u8>(0x805AC350))));
        continue;
      case 0x5F:
        result = mcmdFilterParameterSelect(P((u32*)a1), P(P(gc<u8>(0x805AC350))));
        continue;
      case 0x60:
        result = (s32)mcmdVarCalculation(a1, P(P(gc<u8>(0x805AC350))), 0);
        continue;
      case 0x61:
        result = (s32)mcmdVarCalculation(a1, P(P(gc<u8>(0x805AC350))), 1u);
        continue;
      case 0x62:
        result = (s32)mcmdVarCalculation(a1, P(P(gc<u8>(0x805AC350))), 2u);
        continue;
      case 0x63:
        result = (s32)mcmdVarCalculation(a1, P(P(gc<u8>(0x805AC350))), 3u);
        continue;
      case 0x64:
        result = (s32)mcmdVarCalculation(a1, P(P(gc<u8>(0x805AC350))), 4u);
        continue;
      case 0x65:
        v3 = (s16)mem<s32>(gc<u8>(0x805AC354));
        if ( byte2(mem<s32>(gc<u8>(0x805AC350))) )
        {
          result = inpSetExCtrl(a1, byte1(mem<s32>(gc<u8>(0x805AC350))), mem<s32>(gc<u8>(0x805AC354)));
        }
        else
        {
          v48 = byte1(mem<s32>(gc<u8>(0x805AC350))) & 0x1F;
          if ( v48 >= 0x10 )
          {
            result = (s32)(gc<u8>(0x8058864C)) + ((4 * v48) & 0x3FC);
            mem<u32>(result - 64) = P((s16)mem<s32>(gc<u8>(0x805AC354)));
          }
          else
          {
            result = (4 * v48) & 0x3FC;
            mem<u32>(a1 + result + 172) = P((s16)mem<s32>(gc<u8>(0x805AC354)));
          }
        }
        continue;
      case 0x70:
        result = mcmdIfVarCompare(a1, P(P(gc<u8>(0x805AC350))), 0);
        continue;
      case 0x71:
        result = mcmdIfVarCompare(a1, P(P(gc<u8>(0x805AC350))), 1);
        continue;
      default:
        continue;
    }
    while ( (u8)v38 < 3u )
    {
      result = (4 * v38) & 0x3FC;
      if ( mem<u32>(a1 + result + 80) )
        goto LABEL_172;
      ++v38;
    }
    mem<u8>(a1 + 104) = 0;
LABEL_172:
    ;
  }
  while ( !v18 );
  return result;
}

// 8021A2E0 macHandle
s64 macHandle(s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    u32* i = nullptr;
    u32* v7 = nullptr;
    u32 v8 = 0;
    u32 v9 = 0;
    s32 j = 0;
    s32 v11 = 0;
    u32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s64 v18 = 0;
    s64 result = 0;
  for ( i = (u32*)mem<s32>(gc<u8>(0x805AC360)); i; i = v7 )
  {
    v8 = mem<u32>(i + (39));
    v9 = mem<u32>(i + (38));
    if ( mem<u64>(gc<u8>(0x805AC358)) < ((u64)(v9) << 32 | (u32)(v8)) )
      break;
    v7 = P((u32*)mem<u32>(i + (17)));
    macMakeActive((s32)i, a2, a3, a4, a5);
    mem<u32>(i + (41)) = P(v8);
    mem<u32>(i + (40)) = P(v9);
  }
  for ( j = mem<s32>(gc<u8>(0x805AC364)); j; j = v11 )
  {
    v11 = mem<u32>(j + 60);
    if ( mem<u8>(j + 104) )
      v12 = ((u32)-mem<u32>(j + 84) | mem<u32>(j + 84)) >> 31;
    else
      v12 = 0;
    if ( v12 && (mem<u32>(j + 280) & 0x20) == 0 && !hwIsActive((u8)mem<u32>(j + 244)) && mem<u8>(j + 104) && mem<u32>(j + 84) )
    {
      mem<u32>(j + 56) = P(mem<u32>(j + 96));
      v16 = mem<u32>(j + 84);
      mem<u32>(j + 52) = P(v16);
      mem<u32>(j + 84) = 0;
      macMakeActive(j, v16, v15, v14, v13);
    }
    macHandleActive(j);
  }
  v18 = mem<u64>(gc<u8>(0x805AC358)) + (u32)a1;
  result = set_hidword(result, P(v18));
  mem<u64>(gc<u8>(0x805AC358)) = v18;
  result = set_lodword(result, P(a2));
  return result;
}

// 8021A434 macSampleEndNotify
s32 macSampleEndNotify(s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;

  v5 = a1;
  if ( mem<u32>(a1 + 76) == 1 )
  {
    if ( mem<u8>(a1 + 104) && mem<u32>(a1 + 84) )
    {
      mem<u32>(a1 + 56) = P(mem<u32>(a1 + 96));
      v6 = mem<u32>(a1 + 84);
      mem<u32>(a1 + 52) = P(v6);
      mem<u32>(a1 + 84) = 0;
      a1 = macMakeActive(a1, v6, a3, a4, a5);
      v7 = 1;
    }
    else
    {
      v7 = 0;
    }
    if ( !v7 )
    {
      v8 = mem<u32>(v5 + 280);
      a1 = v8 & 0x40000;
      if ( (v8 & 0x40000) != 0 )
        return macMakeActive(v5, 0, v8, a4, a5);
    }
  }
  return a1;
}

// 8021A4E0 macSetExternalKeyoff
s32 macSetExternalKeyoff(s32 a1) {
    s32 v1 = 0;
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;

  v1 = a1;
  mem<u32>(a1 + 280) |= 8u;
  if ( mem<u32>(a1 + 52) )
  {
    v2 = mem<u32>(a1 + 276);
    v3 = mem<u32>(a1 + 280);
    if ( (v2 & 0x100) != 0 )
    {
      mem<u32>(a1 + 280) = P(v3);
      mem<u32>(a1 + 276) = P(v2 | 0x400);
    }
    else
    {
      if ( mem<u8>(a1 + 104) && mem<u32>(a1 + 80) )
      {
        mem<u32>(a1 + 56) = P(mem<u32>(a1 + 92));
        mem<u32>(a1 + 52) = P(mem<u32>(a1 + 80));
        mem<u32>(a1 + 80) = 0;
        a1 = macMakeActive(a1, 0, 0, v2, v3);
        v4 = 1;
      }
      else
      {
        v4 = 0;
      }
      if ( !v4 )
      {
        v5 = mem<u32>(v1 + 280);
        a1 = v5 & 4;
        if ( (v5 & 4) != 0 )
          return macMakeActive(v1, 0, v5, v2, v3);
      }
    }
  }
  return a1;
}

// 8021A5D0 macSetPedalState
s32 macSetPedalState(s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;

  v5 = a1;
  if ( a2 )
  {
    mem<u32>(a1 + 276) |= 0x100u;
  }
  else
  {
    if ( mem<u32>(a1 + 52) )
    {
      v6 = mem<u32>(a1 + 280);
      if ( (mem<u32>(a1 + 276) & 0x400) != 0 )
      {
        if ( mem<u8>(a1 + 104) && mem<u32>(a1 + 80) )
        {
          mem<u32>(a1 + 56) = P(mem<u32>(a1 + 92));
          mem<u32>(a1 + 52) = P(mem<u32>(a1 + 80));
          mem<u32>(a1 + 80) = 0;
          macMakeActive(a1, 0, 0, v6, a5);
          v7 = 1;
        }
        else
        {
          v7 = 0;
        }
        if ( !v7 )
        {
          v8 = mem<u32>(v5 + 280);
          if ( (v8 & 4) != 0 )
            macMakeActive(v5, 0, v8, v6, a5);
        }
      }
    }
    v9 = mem<u32>(v5 + 276);
    mem<u32>(v5 + 280) = P(mem<u32>(v5 + 280));
    mem<u32>(v5 + 276) = P(v9 & 0xFFFFFAFF);
    return -1281;
  }
  return a1;
}

// 8021A6D8 TimeQueueAdd
s32 TimeQueueAdd(s32 a1) {
    s32 v1 = 0;
    s32 v2 = 0;
    s32 v3 = 0;

  v1 = mem<s32>(gc<u8>(0x805AC360));
  v2 = 0;
  while ( v1 && mem<u64>(v1 + 152) < mem<u64>(a1 + 152) )
  {
    v2 = v1;
    v1 = mem<u32>(v1 + 68);
  }
  if ( v1 )
  {
    mem<u32>(a1 + 68) = P(v1);
    v3 = mem<u32>(v1 + 72);
    mem<u32>(a1 + 72) = P(v3);
    if ( v3 )
      mem<u32>(mem<u32>(v1 + 72) + 68) = P(a1);
    else
      mem<s32>(gc<u8>(0x805AC360)) = P(a1);
    mem<u32>(v1 + 72) = P(a1);
  }
  else if ( v2 )
  {
    mem<u32>(v2 + 68) = P(a1);
    mem<u32>(a1 + 72) = P(v2);
    mem<u32>(a1 + 68) = 0;
  }
  else
  {
    mem<s32>(gc<u8>(0x805AC360)) = P(a1);
    mem<u32>(a1 + 68) = 0;
    mem<u32>(a1 + 72) = 0;
  }
  return a1;
}

// 8021A77C macMakeActive
s32 macMakeActive(s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    s32 v5 = 0;
    s64 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    bool v11 = 0;

  v5 = a1;
  if ( mem<u32>(a1 + 76) )
  {
    v6 = mem<u64>(a1 + 152);
    a1 = mem<u32>(a1 + 156);
    if ( mem<u64>(v5 + 152) )
    {
      if ( v6 != -1 )
      {
        v7 = mem<u32>(v5 + 72);
        if ( v7 )
          mem<u32>(v7 + 68) = P(mem<u32>(v5 + 68));
        else
          mem<s32>(gc<u8>(0x805AC360)) = P(mem<u32>(v5 + 68));
        v8 = mem<u32>(v5 + 68);
        if ( v8 )
          mem<u32>(v8 + 72) = P(mem<u32>(v5 + 72));
      }
      synthForceLowPrecisionUpdate(P((char*)v5), shidword(v6), v6, a4, a5);
      mem<u32>(v5 + 156) = 0;
      a1 = -1;
      mem<u32>(v5 + 152) = 0;
      v9 = hidword(mem<u64>(gc<u8>(0x805AC358)));
      mem<u32>(v5 + 164) = P(mem<u64>(gc<u8>(0x805AC358)));
      mem<u32>(v5 + 160) = P(v9);
      v10 = mem<u32>(v5 + 276);
      mem<u32>(v5 + 280) &= 0xFFFBFFFB;
      mem<u32>(v5 + 276) = P(v10);
    }
    v11 = mem<s32>(gc<u8>(0x805AC364)) == 0;
    mem<u32>(v5 + 60) = P(mem<s32>(gc<u8>(0x805AC364)));
    if ( !v11 )
    {
      a1 = mem<s32>(gc<u8>(0x805AC364));
      mem<u32>(mem<s32>(gc<u8>(0x805AC364)) + 64) = P(v5);
    }
    mem<u32>(v5 + 64) = 0;
    mem<s32>(gc<u8>(0x805AC364)) = P(v5);
    mem<u32>(v5 + 76) = 0;
  }
  return a1;
}

// 8021A884 macMakeInactive
s32 macMakeInactive(s32 a1, s32 a2) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;

  v2 = mem<u32>(a1 + 76);
  if ( v2 != a2 )
  {
    if ( !v2 )
    {
      v3 = mem<u32>(a1 + 64);
      if ( v3 )
        mem<u32>(v3 + 60) = P(mem<u32>(a1 + 60));
      else
        mem<s32>(gc<u8>(0x805AC364)) = P(mem<u32>(a1 + 60));
      v4 = mem<u32>(a1 + 60);
      if ( v4 )
        mem<u32>(v4 + 64) = P(mem<u32>(a1 + 64));
    }
    if ( a2 == 2 && mem<u64>(a1 + 152) )
    {
      if ( mem<u64>(a1 + 152) != -1 )
      {
        v5 = mem<u32>(a1 + 72);
        if ( v5 )
          mem<u32>(v5 + 68) = P(mem<u32>(a1 + 68));
        else
          mem<s32>(gc<u8>(0x805AC360)) = P(mem<u32>(a1 + 68));
        v6 = mem<u32>(a1 + 68);
        if ( v6 )
          mem<u32>(v6 + 72) = P(mem<u32>(a1 + 72));
      }
      mem<u32>(a1 + 156) = 0;
      mem<u32>(a1 + 152) = 0;
      v7 = hidword(mem<u64>(gc<u8>(0x805AC358)));
      mem<u32>(a1 + 164) = P(mem<u64>(gc<u8>(0x805AC358)));
      mem<u32>(a1 + 160) = P(v7);
      v8 = mem<u32>(a1 + 276);
      mem<u32>(a1 + 280) &= 0xFFFBFFFB;
      mem<u32>(a1 + 276) = P(v8);
    }
    mem<u32>(a1 + 76) = P(a2);
  }
  return a1;
}

// 8021A980 macStart
s32 macStart(u32 a1, s32 a2, s32 a3, s32 a4, s16 a5, char a6, char a7, s32 a8, s32 a9, s32 a10, s32 a11, s32 a12, s32 a13, s32 a14, s32 a15, s32 a16) {
    u8 v17 = 0;
    u8 v18 = 0;
    s32 v24 = 0;
    u16 MIDIPriority = 0;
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
    u32 v36 = 0;
    s32 New = 0;
    s32 v38 = 0;
    s32 v39 = 0;
    s64 v40 = 0;
    s32 v41 = 0;
    s32 v42 = 0;
    s32 v43 = 0;
    s32 v44 = 0;
    bool v45 = 0;
    s32 result = 0;
  v17 = a2;
  v18 = a3;
  v24 = sub_80215A68(a1);
  if ( !v24 )
    goto LABEL_44;
  if ( (a5 & 0x80) == 0 )
  {
    MIDIPriority = seqGetMIDIPriority((u8)a9, a8);
    if ( MIDIPriority != 0xFFFF )
      v17 = MIDIPriority;
  }
  v26 = voiceAllocate(v17, v18, a4, (-(a5 & 0x80) | a5 & 0x80) < 0);
  v27 = v26;
  if ( v26 == -1 )
    goto LABEL_44;
  v28 = mem<s32>(gc<u8>(0x805AC2D8)) + 1112 * v26;
  vidRemoveVoiceReferences(P((u32*)v28));
  v29 = mem<u32>(v28 + 76);
  if ( v29 != 2 )
  {
    if ( !v29 )
    {
      v30 = mem<u32>(v28 + 64);
      if ( v30 )
        mem<u32>(v30 + 60) = P(mem<u32>(v28 + 60));
      else
        mem<s32>(gc<u8>(0x805AC364)) = P(mem<u32>(v28 + 60));
      v31 = mem<u32>(v28 + 60);
      if ( v31 )
        mem<u32>(v31 + 64) = P(mem<u32>(v28 + 64));
    }
    if ( mem<u64>(v28 + 152) )
    {
      if ( mem<u64>(v28 + 152) != -1 )
      {
        v32 = mem<u32>(v28 + 72);
        if ( v32 )
          mem<u32>(v32 + 68) = P(mem<u32>(v28 + 68));
        else
          mem<s32>(gc<u8>(0x805AC360)) = P(mem<u32>(v28 + 68));
        v33 = mem<u32>(v28 + 68);
        if ( v33 )
          mem<u32>(v33 + 72) = P(mem<u32>(v28 + 72));
      }
      mem<u32>(v28 + 156) = 0;
      mem<u32>(v28 + 152) = 0;
      v34 = hidword(mem<u64>(gc<u8>(0x805AC358)));
      mem<u32>(v28 + 164) = P(mem<u64>(gc<u8>(0x805AC358)));
      mem<u32>(v28 + 160) = P(v34);
      v35 = mem<u32>(v28 + 276);
      mem<u32>(v28 + 280) &= 0xFFFBFFFB;
      mem<u32>(v28 + 276) = P(v35);
    }
    mem<u32>(v28 + 76) = 2;
  }
  mem<u32>(v28 + 280) = P(mem<u32>(v28 + 280) & 0x10 | 2);
  mem<u32>(v28 + 276) = 0;
  if ( hwIsActive(v27) )
    mem<u32>(v28 + 280) |= 1u;
  mem<u32>(v28 + 156) = 0;
  mem<u32>(v28 + 152) = 0;
  if ( (a5 & 0x80) != 0 )
  {
    a5 &= 0x7Fu;
    mem<u8>(v28 + 285) = 1;
    inpResetMidiCtrl((u8)v27, 255, 1);
    inpResetChannelDefaults(v27, 0xFFu);
    mem<u8>(v28 + 534) = P(v27);
    mem<u8>(v28 + 535) = -1;
    mem<u8>(v28 + 536) = 0;
  }
  else
  {
    mem<u8>(v28 + 285) = 0;
    mem<u8>(v28 + 534) = P(a8);
    mem<u8>(v28 + 535) = P(a9);
    mem<u8>(v28 + 536) = P(a10);
  }
  mem<u16>(v28 + 260) = P(a1);
  mem<u32>(v28 + 256) = P(a4);
  mem<u32>(v28 + 272) = 1966080000;
  mem<u16>(v28 + 270) = 1024;
  v36 = v27 | (a1 << 16) | (u16)(a5 << 8);
  mem<u32>(v28 + 52) = P(v24);
  mem<u32>(v28 + 56) = P(v24 + ((8 * (u16)a11) & 0x7FFF8));
  mem<u8>(v28 + 305) = P(a5);
  mem<u16>(v28 + 302) = P((u8)a5);
  mem<u8>(v28 + 304) = 0;
  mem<u8>(v28 + 532) = P(a6);
  mem<u8>(v28 + 533) = P(a7);
  mem<u8>(v28 + 537) = P(a12);
  mem<u8>(v28 + 140) = 0;
  mem<u8>(v28 + 141) = 0;
  mem<u32>(v28 + 236) = -1;
  mem<u32>(v28 + 240) = -1;
  mem<u32>(v28 + 264) = -1;
  mem<u8>(v28 + 538) = P(a14);
  mem<u8>(v28 + 539) = P(a15);
  mem<u8>(v28 + 540) = P(a16 == 0);
  mem<u8>(v28 + 1090) = 0;
  mem<u8>(v28 + 1089) = 0;
  mem<u8>(v28 + 1088) = 0;
  mem<u32>(v28 + 244) = P(v36);
  voiceSetPriority(v28, v17, v36, a16 == 0, -1, 0);
  New = vidMakeNew(P((u32*)v28), (u8)a13);
  if ( New == -1 )
  {
    if ( hwIsActive(v27) )
      hwBreak(v27);
    voiceFree(v28);
LABEL_44:
    result = -1;
    goto LABEL_45;
  }
  if ( mem<u32>(v28 + 76) )
  {
    v40 = mem<u64>(v28 + 152);
    if ( v40 )
    {
      if ( v40 != -1 )
      {
        v41 = mem<u32>(v28 + 72);
        if ( v41 )
          mem<u32>(v41 + 68) = P(mem<u32>(v28 + 68));
        else
          mem<s32>(gc<u8>(0x805AC360)) = P(mem<u32>(v28 + 68));
        v42 = mem<u32>(v28 + 68);
        if ( v42 )
          mem<u32>(v42 + 72) = P(mem<u32>(v28 + 72));
      }
      synthForceLowPrecisionUpdate(P((char*)v28), shidword(v40), v40, v39, v38);
      mem<u32>(v28 + 156) = 0;
      mem<u32>(v28 + 152) = 0;
      v43 = hidword(mem<u64>(gc<u8>(0x805AC358)));
      mem<u32>(v28 + 164) = P(mem<u64>(gc<u8>(0x805AC358)));
      mem<u32>(v28 + 160) = P(v43);
      v44 = mem<u32>(v28 + 276);
      mem<u32>(v28 + 280) &= 0xFFFBFFFB;
      mem<u32>(v28 + 276) = P(v44);
    }
    v45 = mem<s32>(gc<u8>(0x805AC364)) == 0;
    mem<u32>(v28 + 60) = P(mem<s32>(gc<u8>(0x805AC364)));
    if ( !v45 )
      mem<u32>(mem<s32>(gc<u8>(0x805AC364)) + 64) = P(v28);
    mem<u32>(v28 + 64) = 0;
    mem<s32>(gc<u8>(0x805AC364)) = P(v28);
    mem<u32>(v28 + 76) = 0;
  }
  result = New;
LABEL_45:
  return result;
}

// 8021ADB8 macInit
u8* macInit() {
    u8* result = nullptr;
    s32 v1 = 0;
    u32 v2 = 0;

  result = P(P(gc<u8>(0x80580000)));
  mem<s32>(gc<u8>(0x805AC364)) = 0;
  v1 = 0;
  v2 = 0;
  mem<s32>(gc<u8>(0x805AC360)) = 0;
  mem<u64>(gc<u8>(0x805AC358)) = 0;
  while ( v2 < (u8)mem<u8>(gc<u8>(0x80587DF8)) )
  {
    mem<u32>(mem<s32>(gc<u8>(0x805AC2D8)) + v1 + 52) = 0;
    ++v2;
    mem<u32>(mem<s32>(gc<u8>(0x805AC2D8)) + v1 + 76) = 2;
    result = P((void *)mem<s32>(gc<u8>(0x805AC2D8)));
    mem<u16>(mem<s32>(gc<u8>(0x805AC2D8)) + v1 + 170) = 0;
    v1 += 1112;
  }
  return result;
}

// 8021AE20 vidInit
u32* vidInit() {
    u32* result = nullptr;
    u32* v1 = nullptr;
    s32 v2 = 0;
    s32 v3 = 0;
    u32* v4 = nullptr;
    u32* v5 = nullptr;
    bool v6 = 0;
    u32* v7 = nullptr;
    u32* v8 = nullptr;
    u32* v9 = nullptr;
    u32* v10 = nullptr;
    u32* v11 = nullptr;
    u32* v12 = nullptr;
    u32* v13 = nullptr;
    u32* v14 = nullptr;
    u32* v15 = nullptr;
    u32* v16 = nullptr;
    u32* v17 = nullptr;
    u32* v18 = nullptr;

  result = P(P(gc<u8>(0x805951E8)));
  mem<s32>(gc<u8>(0x805AC378)) = 0;
  v1 = nullptr;
  v2 = 0;
  mem<s32>(gc<u8>(0x805AC374)) = 0;
  mem<s32>(gc<u8>(0x805AC370)) = P((s32)(gc<u8>(0x805951E8)));
  v3 = 16;
  do
  {
    mem<u32>(result + (1)) = P(v1);
    if ( v1 )
      mem<u32>(v1) = P(result);
    v4 = P(result);
    mem<u32>(result + (5)) = P(result);
    v6 = result == nullptr;
    v5 = P(result + 4);
    if ( !v6 )
      mem<u32>(v4) = P(v5);
    v7 = P(v5);
    mem<u32>(v5 + (5)) = P(v5);
    v6 = v5 == nullptr;
    v8 = P(v5 + 4);
    if ( !v6 )
      mem<u32>(v7) = P(v8);
    v9 = P(v8);
    mem<u32>(v8 + (5)) = P(v8);
    v6 = v8 == nullptr;
    v10 = P(v8 + 4);
    if ( !v6 )
      mem<u32>(v9) = P(v10);
    v11 = P(v10);
    mem<u32>(v10 + (5)) = P(v10);
    v6 = v10 == nullptr;
    v12 = P(v10 + 4);
    if ( !v6 )
      mem<u32>(v11) = P(v12);
    v13 = P(v12);
    mem<u32>(v12 + (5)) = P(v12);
    v6 = v12 == nullptr;
    v14 = P(v12 + 4);
    if ( !v6 )
      mem<u32>(v13) = P(v14);
    v15 = P(v14);
    mem<u32>(v14 + (5)) = P(v14);
    v6 = v14 == nullptr;
    v16 = P(v14 + 4);
    if ( !v6 )
      mem<u32>(v15) = P(v16);
    v17 = P(v16);
    mem<u32>(v16 + (5)) = P(v16);
    v6 = v16 == nullptr;
    v18 = P(v16 + 4);
    if ( !v6 )
      mem<u32>(v17) = P(v18);
    v1 = P(v18);
    result = P(v18 + 4);
    v2 += 7;
    --v3;
  }
  while ( v3 );
  mem<u32>(v1) = 0;
  return result;
}

// 8021AF00 vidRemoveVoiceReferences
u32* vidRemoveVoiceReferences(u32* a1) {
    u32* v1 = nullptr;
    u32* v2 = nullptr;
    u32* v3 = nullptr;
    u32* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    u32* v7 = nullptr;
    u32* v8 = nullptr;
    u32* v9 = nullptr;
    u32* v10 = nullptr;
    u32* v11 = nullptr;
    u32* v12 = nullptr;
    u32* v13 = nullptr;
    u32* v14 = nullptr;
    u32* v15 = nullptr;
    u32* v16 = nullptr;

  v1 = P(a1);
  if ( mem<u32>(a1 + (61)) != -1 )
  {
    voiceResetLastStarted(P((u8*)a1));
    if ( mem<u32>(v1 + (60)) == -1 )
    {
      v5 = mem<u32>(v1 + (59));
      if ( v5 == -1 )
      {
        v9 = P((u32*)mem<u32>(v1 + (62)));
        if ( v9 == (u32*)mem<u32>(v1 + (63)) )
        {
          v15 = P((u32*)mem<u32>(v9 + (1)));
          if ( v15 )
            mem<u32>(v15) = P(mem<u32>(v9));
          else
            mem<s32>(gc<u8>(0x805AC374)) = P(mem<u32>(v9));
          v16 = P((u32*)mem<u32>(v1 + (62)));
          if ( mem<u32>(v16) )
            mem<u32>(mem<u32>(v16) + 4) = P(mem<u32>(v16 + (1)));
          mem<u32>(mem<u32>(v1 + (62))) = mem<s32>(gc<u8>(0x805AC370));
          if ( mem<s32>(gc<u8>(0x805AC370)) )
            mem<u32>(mem<s32>(gc<u8>(0x805AC370)) + 4) = P(mem<u32>(v1 + (62)));
          a1 = P((u32*)mem<u32>(v1 + (62)));
          mem<u32>(a1 + (1)) = 0;
          mem<s32>(gc<u8>(0x805AC370)) = P(mem<u32>(v1 + (62)));
          mem<u32>(v1 + (62)) = 0;
          mem<u32>(v1 + (63)) = 0;
        }
        else
        {
          v10 = P((u32*)mem<u32>(v9 + (1)));
          if ( v10 )
            mem<u32>(v10) = P(mem<u32>(v9));
          else
            mem<s32>(gc<u8>(0x805AC374)) = P(mem<u32>(v9));
          v11 = P((u32*)mem<u32>(v1 + (62)));
          if ( mem<u32>(v11) )
            mem<u32>(mem<u32>(v11) + 4) = P(mem<u32>(v11 + (1)));
          mem<u32>(mem<u32>(v1 + (62))) = mem<s32>(gc<u8>(0x805AC370));
          if ( mem<s32>(gc<u8>(0x805AC370)) )
            mem<u32>(mem<s32>(gc<u8>(0x805AC370)) + 4) = P(mem<u32>(v1 + (62)));
          mem<u32>(mem<u32>(v1 + (62)) + 4) = 0;
          mem<s32>(gc<u8>(0x805AC370)) = P(mem<u32>(v1 + (62)));
          mem<u32>(v1 + (62)) = 0;
          v12 = P((u32*)mem<u32>(v1 + (63)));
          v13 = P((u32*)mem<u32>(v12 + (1)));
          if ( v13 )
            mem<u32>(v13) = P(mem<u32>(v12));
          else
            mem<s32>(gc<u8>(0x805AC374)) = P(mem<u32>(v12));
          v14 = P((u32*)mem<u32>(v1 + (63)));
          if ( mem<u32>(v14) )
            mem<u32>(mem<u32>(v14) + 4) = P(mem<u32>(v14 + (1)));
          mem<u32>(mem<u32>(v1 + (63))) = mem<s32>(gc<u8>(0x805AC370));
          if ( mem<s32>(gc<u8>(0x805AC370)) )
            mem<u32>(mem<s32>(gc<u8>(0x805AC370)) + 4) = P(mem<u32>(v1 + (63)));
          a1 = P((u32*)mem<u32>(v1 + (63)));
          mem<u32>(a1 + (1)) = 0;
          mem<s32>(gc<u8>(0x805AC370)) = P(mem<u32>(v1 + (63)));
          mem<u32>(v1 + (63)) = 0;
        }
      }
      else
      {
        mem<u32>(mem<u32>(v1 + (62)) + 12) = P(v5);
        v6 = mem<u32>(v1 + (63));
        if ( mem<u32>(v1 + (62)) != v6 )
          mem<u32>(v6 + 12) = P(mem<u32>(v1 + (59)));
        mem<u32>(mem<s32>(gc<u8>(0x805AC2D8)) + 1112 * (u8)mem<u32>(v1 + (59)) + 240) = -1;
        mem<u32>(mem<s32>(gc<u8>(0x805AC2D8)) + 1112 * (u8)mem<u32>(v1 + (59)) + 252) = P(mem<u32>(v1 + (63)));
        a1 = P((u32*)mem<u32>(v1 + (62)));
        if ( a1 != (u32*)mem<u32>(v1 + (63)) )
        {
          v7 = P((u32*)mem<u32>(a1 + (1)));
          if ( v7 )
            mem<u32>(v7) = P(mem<u32>(a1));
          else
            mem<s32>(gc<u8>(0x805AC374)) = P(mem<u32>(a1));
          v8 = P((u32*)mem<u32>(v1 + (62)));
          if ( mem<u32>(v8) )
            mem<u32>(mem<u32>(v8) + 4) = P(mem<u32>(v8 + (1)));
          mem<u32>(mem<u32>(v1 + (62))) = mem<s32>(gc<u8>(0x805AC370));
          if ( mem<s32>(gc<u8>(0x805AC370)) )
            mem<u32>(mem<s32>(gc<u8>(0x805AC370)) + 4) = P(mem<u32>(v1 + (62)));
          a1 = P((u32*)mem<u32>(v1 + (62)));
          mem<u32>(a1 + (1)) = 0;
          mem<s32>(gc<u8>(0x805AC370)) = P(mem<u32>(v1 + (62)));
          mem<u32>(v1 + (62)) = 0;
        }
        mem<u32>(v1 + (62)) = 0;
        mem<u32>(v1 + (63)) = 0;
      }
    }
    else
    {
      mem<u32>(mem<s32>(gc<u8>(0x805AC2D8)) + 1112 * (u8)mem<u32>(v1 + (60)) + 236) = P(mem<u32>(v1 + (59)));
      if ( mem<u32>(v1 + (59)) != -1 )
        mem<u32>(mem<s32>(gc<u8>(0x805AC2D8)) + 1112 * (u8)mem<u32>(v1 + (59)) + 240) = P(mem<u32>(v1 + (60)));
      v2 = P((u32*)mem<u32>(v1 + (62)));
      v3 = P((u32*)mem<u32>(v2 + (1)));
      if ( v3 )
        mem<u32>(v3) = P(mem<u32>(v2));
      else
        mem<s32>(gc<u8>(0x805AC374)) = P(mem<u32>(v2));
      v4 = P((u32*)mem<u32>(v1 + (62)));
      if ( mem<u32>(v4) )
        mem<u32>(mem<u32>(v4) + 4) = P(mem<u32>(v4 + (1)));
      mem<u32>(mem<u32>(v1 + (62))) = mem<s32>(gc<u8>(0x805AC370));
      if ( mem<s32>(gc<u8>(0x805AC370)) )
        mem<u32>(mem<s32>(gc<u8>(0x805AC370)) + 4) = P(mem<u32>(v1 + (62)));
      a1 = P((u32*)mem<u32>(v1 + (62)));
      mem<u32>(a1 + (1)) = 0;
      mem<s32>(gc<u8>(0x805AC370)) = P(mem<u32>(v1 + (62)));
      mem<u32>(v1 + (62)) = 0;
    }
  }
  return a1;
}

// 8021B268 vidMakeRoot
s32 vidMakeRoot(s32 a1) {
  mem<u32>(a1 + 252) = P(mem<u32>(a1 + 248));
  return mem<u32>(mem<u32>(a1 + 248) + 8);
}

// 8021B27C vidMakeNew
s32 vidMakeNew(u32* a1, s32 a2) {
    s32 v2 = 0;
    u32 v3 = 0;
    bool v4 = 0;
    u32 v5 = 0;
    u32* v6 = nullptr;
    u32* v7 = nullptr;
    u32 v8 = 0;
    s32 v9 = 0;
    u32 v10 = 0;
    u32* v11 = nullptr;
    s32 v13 = 0;
    u32* v14 = nullptr;

  v2 = mem<s32>(gc<u8>(0x805AC378));
  do
  {
    v3 = v2;
    v4 = v2++ == -1;
  }
  while ( v4 );
  mem<s32>(gc<u8>(0x805AC378)) = P(v2);
  v5 = v3;
LABEL_4:
  v6 = P((u32*)mem<s32>(gc<u8>(0x805AC374)));
  v7 = nullptr;
  while ( v6 )
  {
    v8 = mem<u32>(v6 + (2));
    if ( v8 > v5 )
      break;
    if ( v8 == v5 )
    {
      v9 = mem<s32>(gc<u8>(0x805AC378));
      do
      {
        v10 = v9;
        v4 = v9++ == -1;
      }
      while ( v4 );
      mem<s32>(gc<u8>(0x805AC378)) = P(v9);
      v5 = v10;
      if ( v10 < mem<u32>(v6 + (2)) )
        goto LABEL_4;
    }
    v7 = P(v6);
    v6 = P((u32*)mem<u32>(v6));
  }
  v11 = P((u32*)mem<s32>(gc<u8>(0x805AC370)));
  if ( !mem<s32>(gc<u8>(0x805AC370)) )
    return -1;
  v13 = mem<u32>(mem<s32>(gc<u8>(0x805AC370)));
  mem<s32>(gc<u8>(0x805AC370)) = P(v13);
  if ( v13 )
    mem<u32>(v13 + 4) = 0;
  if ( v7 )
    mem<u32>(v7) = P(v11);
  else
    mem<s32>(gc<u8>(0x805AC374)) = P((s32)v11);
  mem<u32>(v11 + (1)) = P(v7);
  mem<u32>(v11) = P(v6);
  if ( v6 )
    mem<u32>(v6 + (1)) = P(v11);
  mem<u32>(v11 + (2)) = P(v5);
  mem<u32>(v11 + (3)) = P(mem<u32>(a1 + (61)));
  if ( a2 )
    v14 = P(v11);
  else
    v14 = nullptr;
  mem<u32>(a1 + (63)) = P(v14);
  mem<u32>(a1 + (62)) = P(v11);
  if ( a2 )
    return v5;
  else
    return mem<u32>(a1 + (61));
}

// 8021B390 vidGetInternalId
s32 vidGetInternalId(u32 a1) {
    u32* i = nullptr;
    u32 v2 = 0;

  if ( a1 == -1 )
    return -1;
  for ( i = (u32*)mem<s32>(gc<u8>(0x805AC374)); i; i = (u32*)mem<u32>(i) )
  {
    v2 = mem<u32>(i + (2));
    if ( v2 == a1 )
      goto LABEL_8;
    if ( v2 > a1 )
      break;
  }
  i = nullptr;
LABEL_8:
  if ( !i )
    return -1;
  else
    return mem<u32>(i + (3));
}

// 8021B3E0 vidGetPublicId
s32 vidGetPublicId(s32 a1) {
    u32* i = nullptr;
    s32 j = 0;

  for ( i = (u32*)mem<s32>(gc<u8>(0x805AC374)); i; i = (u32*)mem<u32>(i) )
  {
    for ( j = mem<u32>(i + (3)); j != -1; j = mem<u32>(mem<s32>(gc<u8>(0x805AC2D8)) + 1112 * (u8)j + 236) )
    {
      if ( j == a1 )
        return mem<u32>(i + (2));
    }
  }
  return -1;
}

// 8021B434 voiceSetPriority
s32 voiceSetPriority(s32 a1, u8 a2, s32 a3, s32 a4, s32 a5, s32 a6) {
    s32 v6 = 0;
    char v7 = 0;
    char* v8 = nullptr;
    s32 v9 = 0;
    char* v10 = nullptr;
    s32 v11 = 0;
    s32 v12 = 0;
    s16* v13 = nullptr;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 i = 0;
    s32 v19 = 0;
    s32 v20 = 0;

  v6 = (4 * mem<u32>(a1 + 244)) & 0x3FC;
  v7 = mem<u32>(a1 + 244);
  v8 = P(P(gc<u8>(0x805959E8) + 1 * (v6)));
  if ( mem<u16>(gc<u8>(0x805959E8) + 1 * (v6 + 2)) == 1 )
  {
    v9 = mem<u8>(a1 + 268);
    if ( v9 == a2 )
      return a1;
    v10 = P(P(gc<u8>(0x805959E8) + 1 * (v6)));
    if ( mem<u16>(gc<u8>(0x805959E8) + 1 * (v6 + 2)) == 1 )
    {
      v11 = (u8)*v10;
      if ( v11 == 255 )
        mem<u8>(gc<u8>(0x80595AE8) + 1 * (v9)) = P(v10[1]);
      else
        mem<u8>(gc<u8>(0x805959E8) + 1 * (((4 * v11) & 0x3FC) + 1)) = P(v10[1]);
      v12 = (u8)v10[1];
      if ( v12 == 255 )
      {
        if ( (u8)*v10 == 255 )
        {
          v13 = P((s16*)((char*)(gc<u8>(0x80595BE8)) + 4 * mem<u8>(a1 + 268)));
          v14 = (u16)mem<s16>(v13 + (1));
          if ( v14 == 0xFFFF )
            mem<s16>(gc<u8>(0x805AC37C)) = P(mem<s16>(v13));
          else
            mem<u16>((char*)(gc<u8>(0x80595BE8)) + ((4 * v14) & 0x3FFFC)) = P(mem<s16>(v13));
          v15 = (u16)mem<s16>(v13);
          if ( v15 != 0xFFFF )
            mem<u16>((char*)(gc<u8>(0x80595BE8)) + ((4 * v15) & 0x3FFFC) + 2) = P(mem<s16>(v13 + (1)));
        }
      }
      else
      {
        mem<u8>(gc<u8>(0x805959E8) + 1 * ((4 * v12) & 0x3FC)) = P(*v10);
      }
      mem<u16>(reinterpret_cast<u8*>(v10) + 2) = 0;
    }
  }
  mem<u16>(reinterpret_cast<u8*>(v8) + 2) = 1;
  v16 = (u8)mem<u8>(gc<u8>(0x80595AE8) + 1 * (a2));
  *v8 = -1;
  v8[1] = v16;
  if ( v16 == 255 )
  {
    v17 = (u16)mem<s16>(gc<u8>(0x805AC37C));
    if ( (u16)mem<s16>(gc<u8>(0x805AC37C)) == 0xFFFF )
    {
      mem<s16>(gc<u8>(0x805AC37C)) = P(a2);
      mem<u16>((gc<u8>(0x80595BE8)) + 2 * (2 * a2)) = -1;
      mem<u16>((gc<u8>(0x80595BE8)) + 2 * (2 * a2 + 1)) = -1;
    }
    else if ( a2 < (s32)(u16)mem<s16>(gc<u8>(0x805AC37C)) )
    {
      v20 = 4 * a2;
      mem<u16>((char*)(gc<u8>(0x80595BE8)) + v20) = P(mem<s16>(gc<u8>(0x805AC37C)));
      mem<u16>((char*)(gc<u8>(0x80595BEA)) + v20) = -1;
      mem<u16>((char*)(gc<u8>(0x80595BEA)) + ((4 * v17) & 0x3FFFC)) = P(a2);
      mem<s16>(gc<u8>(0x805AC37C)) = P(a2);
    }
    else
    {
      for ( i = (u16)mem<s16>(gc<u8>(0x805AC37C)); (u16)i != 0xFFFF && (u16)i <= (s32)a2; i = mem<u16>((char*)(gc<u8>(0x80595BE8)) + ((4 * i) & 0x3FFFC)) )
      {
        a6 = i;
      }
      mem<u16>((char*)(gc<u8>(0x80595BE8)) + ((4 * a6) & 0x3FFFC)) = P(a2);
      v19 = 4 * a2;
      mem<u16>((char*)(gc<u8>(0x80595BEA)) + v19) = P(a6);
      mem<u16>((char*)(gc<u8>(0x80595BE8)) + v19) = P(i);
      if ( (u16)i != 0xFFFF )
        mem<u16>((char*)(gc<u8>(0x80595BEA)) + ((4 * i) & 0x3FFFC)) = P(a2);
    }
  }
  else
  {
    mem<u8>(gc<u8>(0x805959E8) + 1 * (4 * v16)) = P(v7);
  }
  mem<u8>(gc<u8>(0x80595AE8) + 1 * (a2)) = P(v7);
  mem<u8>(a1 + 268) = P(a2);
  return hwSetPriority((u8)mem<u32>(a1 + 244), (a2 << 24) | (mem<u32>(a1 + 272) >> 15) & 0xFFFFFF);
}

// 8021B680 voiceAllocateFind
s32 voiceAllocateFind(u8 a1, u8 a2, s32 a3, char a4) {
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    u16 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 j = 0;
    s32 v11 = 0;
    s32 result = 0;
    s32 k = 0;
    u16 v14 = 0;
    s32 v15 = 0;
    s32 i = 0;
    s32 v17 = 0;
  if ( mem<u8>(gc<u8>(0x805AC2E0)) )
    goto LABEL_65;
  if ( a4 )
  {
    v4 = 0;
    if ( (u8)mem<u8>(gc<u8>(0x805AC37F)) >= (u32)(u8)mem<u8>(gc<u8>(0x80587DFA)) )
      v4 = (u8)mem<u8>(gc<u8>(0x80587DF8)) > (u32)(u8)mem<u8>(gc<u8>(0x80587DFA));
    v5 = v4;
    if ( (u8)mem<u8>(gc<u8>(0x80587DFA)) > (u32)a2 )
      goto LABEL_10;
LABEL_40:
    if ( (u8)mem<u8>(gc<u8>(0x805AC381)) != 255 && !v5 )
    {
      result = (u8)mem<u8>(gc<u8>(0x805AC381));
      goto LABEL_66;
    }
    v14 = mem<s16>(gc<u8>(0x805AC37C));
    if ( a1 < (s32)(u16)mem<s16>(gc<u8>(0x805AC37C)) )
    {
      result = -1;
      goto LABEL_66;
    }
    v15 = -1;
    while ( v14 != 0xFFFF && a1 >= (s32)v14 && v15 == -1 )
    {
      for ( i = (u8)mem<u8>(gc<u8>(0x80595AE8) + 1 * (v14)); i != 255; i = (u8)mem<u8>(gc<u8>(0x805959E8) + 1 * (4 * i + 1)) )
      {
        v17 = mem<s32>(gc<u8>(0x805AC2D8)) + 1112 * i;
        if ( !mem<u8>(v17 + 284) && (!v5 || a4 == mem<u8>(v17 + 285)) && (mem<u32>(v17 + 280) & 2) == 0 )
        {
          if ( v15 == -1 )
          {
            v15 = i;
          }
          else if ( mem<u32>(mem<s32>(gc<u8>(0x805AC2D8)) + 1112 * v15 + 272) > mem<u32>(v17 + 272) )
          {
            v15 = i;
          }
        }
      }
      v14 = mem<u16>((gc<u8>(0x80595BE8)) + 2 * (2 * v14));
    }
    if ( v15 == -1 )
    {
      result = -1;
      goto LABEL_66;
    }
    if ( mem<u8>(mem<s32>(gc<u8>(0x805AC2D8)) + 1112 * v15 + 268) <= (u32)a1 )
    {
      result = v15;
      goto LABEL_66;
    }
LABEL_65:
    result = -1;
    goto LABEL_66;
  }
  v6 = 0;
  if ( (u8)mem<u8>(gc<u8>(0x805AC37E)) >= (u32)(u8)mem<u8>(gc<u8>(0x80587DF9)) )
    v6 = (u8)mem<u8>(gc<u8>(0x80587DF8)) > (u32)(u8)mem<u8>(gc<u8>(0x80587DF9));
  v5 = v6;
  if ( (u8)mem<u8>(gc<u8>(0x80587DF9)) <= (u32)a2 )
    goto LABEL_40;
LABEL_10:
  v7 = mem<s16>(gc<u8>(0x805AC37C));
  v8 = 0;
  v9 = -1;
  while ( v7 != 0xFFFF && a1 >= (s32)v7 && v9 == -1 )
  {
    for ( j = (u8)mem<u8>(gc<u8>(0x80595AE8) + 1 * (v7)); j != 255; j = (u8)mem<u8>(gc<u8>(0x805959E8) + 1 * (4 * j + 1)) )
    {
      v11 = mem<s32>(gc<u8>(0x805AC2D8)) + 1112 * j;
      if ( a3 == mem<u32>(v11 + 256) )
      {
        ++v8;
        if ( !mem<u8>(v11 + 284) && (!v5 || a4 == mem<u8>(v11 + 285)) && (mem<u32>(v11 + 280) & 2) == 0 )
        {
          if ( v9 == -1 )
          {
            v9 = j;
          }
          else if ( mem<u32>(v11 + 272) < mem<u32>(mem<s32>(gc<u8>(0x805AC2D8)) + 1112 * v9 + 272) )
          {
            v9 = j;
          }
        }
      }
    }
    v7 = mem<u16>((gc<u8>(0x80595BE8)) + 2 * (2 * v7));
  }
  if ( v8 < a2 )
  {
    while ( v7 != 0xFFFF && v8 < a2 )
    {
      for ( k = (u8)mem<u8>(gc<u8>(0x80595AE8) + 1 * (v7)); k != 255; k = (u8)mem<u8>(gc<u8>(0x805959E8) + 1 * (4 * k + 1)) )
      {
        if ( a3 == mem<u32>(mem<s32>(gc<u8>(0x805AC2D8)) + 1112 * k + 256) )
          ++v8;
      }
      v7 = mem<u16>((gc<u8>(0x80595BE8)) + 2 * (2 * v7));
    }
    if ( v8 >= a2 )
    {
      result = v9;
      goto LABEL_66;
    }
    goto LABEL_40;
  }
  result = v9;
LABEL_66:
  return result;
}

// 8021BA08 voiceAllocate
s32 voiceAllocate(u8 a1, u8 a2, s32 a3, char a4) {
    s32 result = 0;
    char* v6 = nullptr;
    s32 v7 = 0;
    s32 v8 = 0;

  result = voiceAllocateFind(a1, a2, a3, a4);
  if ( result != -1 )
  {
    v6 = P(P(gc<u8>(0x80595FE8) + 1 * (4 * result)));
    if ( mem<u16>(reinterpret_cast<u8*>(v6) + 2) == 1 )
    {
      v7 = (u8)*v6;
      if ( v7 == 255 )
        mem<u8>(gc<u8>(0x805AC381)) = P(v6[1]);
      else
        mem<u8>(gc<u8>(0x80595FE8) + 1 * (4 * v7 + 1)) = P(v6[1]);
      v8 = (u8)v6[1];
      if ( v8 != 255 )
        mem<u8>(gc<u8>(0x80595FE8) + 1 * (4 * v8)) = P(*v6);
      if ( result == (u8)mem<u8>(gc<u8>(0x805AC380)) )
        mem<u8>(gc<u8>(0x805AC380)) = P(*v6);
      mem<u16>(reinterpret_cast<u8*>(v6) + 2) = 0;
    }
    else if ( mem<u8>(mem<s32>(gc<u8>(0x805AC2D8)) + 1112 * result + 285) )
    {
      --mem<u8>(gc<u8>(0x805AC37F));
    }
    else
    {
      --mem<u8>(gc<u8>(0x805AC37E));
    }
    if ( a4 )
      ++mem<u8>(gc<u8>(0x805AC37F));
    else
      ++mem<u8>(gc<u8>(0x805AC37E));
  }
  return result;
}

// 8021BB18 voiceAllocatePeek
s32 voiceAllocatePeek(u8 a1, u8 a2, s32 a3, char a4, u32* a5) {
    s32 v6 = 0;
    s32 v8 = 0;

  v6 = voiceAllocateFind(a1, a2, a3, a4);
  if ( v6 == -1 )
    return 0;
  if ( mem<u16>(gc<u8>(0x80595FE8) + 1 * (4 * v6 + 2)) == 1 )
    return 0;
  v8 = mem<s32>(gc<u8>(0x805AC2D8)) + 1112 * v6;
  mem<u32>(a5) = P(mem<u32>(v8 + 256));
  return 1;
}

// 8021BB90 voiceFree
s32 voiceFree(s32 a1) {
    char* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    s16* v5 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 result = 0;
    char* v9 = nullptr;
    s32 v10 = 0;
    s32 v11 = 0;

  macMakeInactive(a1, 2);
  v2 = P(P(gc<u8>(0x805959E8) + 1 * ((4 * mem<u32>(a1 + 244)) & 0x3FC)));
  if ( mem<u16>(reinterpret_cast<u8*>(v2) + 2) == 1 )
  {
    v3 = (u8)*v2;
    if ( v3 == 255 )
      mem<u8>(gc<u8>(0x80595AE8) + 1 * (mem<u8>(a1 + 268))) = P(v2[1]);
    else
      mem<u8>(gc<u8>(0x805959E8) + 1 * (((4 * v3) & 0x3FC) + 1)) = P(v2[1]);
    v4 = (u8)v2[1];
    if ( v4 == 255 )
    {
      if ( (u8)*v2 == 255 )
      {
        v5 = P((s16*)((char*)(gc<u8>(0x80595BE8)) + 4 * mem<u8>(a1 + 268)));
        v6 = (u16)mem<s16>(v5 + (1));
        if ( v6 == 0xFFFF )
          mem<s16>(gc<u8>(0x805AC37C)) = P(mem<s16>(v5));
        else
          mem<u16>((char*)(gc<u8>(0x80595BE8)) + ((4 * v6) & 0x3FFFC)) = P(mem<s16>(v5));
        v7 = (u16)mem<s16>(v5);
        if ( v7 != 0xFFFF )
          mem<u16>((char*)(gc<u8>(0x80595BE8)) + ((4 * v7) & 0x3FFFC) + 2) = P(mem<s16>(v5 + (1)));
      }
    }
    else
    {
      mem<u8>(gc<u8>(0x805959E8) + 1 * ((4 * v4) & 0x3FC)) = P(*v2);
    }
    mem<u16>(reinterpret_cast<u8*>(v2) + 2) = 0;
  }
  mem<u32>(a1 + 52) = 0;
  mem<u8>(a1 + 268) = 0;
  result = mem<u32>(a1 + 244);
  v9 = P(P(gc<u8>(0x80595FE8) + 1 * ((4 * result) & 0x3FC)));
  if ( !mem<u16>(reinterpret_cast<u8*>(v9) + 2) )
  {
    v10 = (u8)mem<u8>(gc<u8>(0x805AC381));
    mem<u16>(reinterpret_cast<u8*>(v9) + 2) = 1;
    if ( v10 == 255 )
    {
      mem<u8>(gc<u8>(0x805AC381)) = P(result);
      v9[1] = -1;
      *v9 = -1;
    }
    else
    {
      v11 = (u8)mem<u8>(gc<u8>(0x805AC380));
      v9[1] = -1;
      *v9 = v11;
      mem<u8>(gc<u8>(0x80595FE8) + 1 * (4 * v11 + 1)) = P(result);
    }
    mem<u8>(gc<u8>(0x805AC380)) = P(result);
    if ( mem<u8>(a1 + 285) )
      result = (u8)mem<u8>(gc<u8>(0x805AC37F))--;
    else
      result = (u8)mem<u8>(gc<u8>(0x805AC37E))--;
  }
  mem<u32>(a1 + 244) = -1;
  return result;
}

// 8021BD54 synthInitAllocationAids
s32 synthInitAllocationAids() {
    u32 v0 = 0;
    char* v1 = nullptr;
    u32 v2 = 0;
    char* v3 = nullptr;
    u32 v4 = 0;
    u32 v5 = 0;
    u32 v6 = 0;
    char* v7 = nullptr;
    u32 v8 = 0;
    char* v9 = nullptr;
    u32 v10 = 0;
    char* v11 = nullptr;
    s32 v12 = 0;

  v0 = 0;
  if ( mem<u8>(gc<u8>(0x80587DF8)) )
  {
    if ( (u8)mem<u8>(gc<u8>(0x80587DF8)) > 8u )
    {
      v1 = P(P(gc<u8>(0x80595FE8)));
      v2 = ((u32)(u8)mem<u8>(gc<u8>(0x80587DF8)) - 8 + 7) >> 3;
      if ( mem<u8>(gc<u8>(0x80587DF8)) != 8 )
      {
        do
        {
          *v1 = v0 - 1;
          v1[1] = v0 + 1;
          mem<u16>(reinterpret_cast<u8*>(v1) + 2) = 1;
          v1[4] = v0;
          v1[5] = v0 + 2;
          mem<u16>(reinterpret_cast<u8*>(v1) + 6) = 1;
          v1[8] = v0 + 1;
          v1[9] = v0 + 3;
          mem<u16>(reinterpret_cast<u8*>(v1) + 10) = 1;
          v1[12] = v0 + 2;
          v1[13] = v0 + 4;
          mem<u16>(reinterpret_cast<u8*>(v1) + 14) = 1;
          v1[16] = v0 + 3;
          v1[17] = v0 + 5;
          mem<u16>(reinterpret_cast<u8*>(v1) + 18) = 1;
          v1[20] = v0 + 4;
          v1[21] = v0 + 6;
          mem<u16>(reinterpret_cast<u8*>(v1) + 22) = 1;
          v1[24] = v0 + 5;
          v1[25] = v0 + 7;
          mem<u16>(reinterpret_cast<u8*>(v1) + 26) = 1;
          v1[28] = v0 + 6;
          v0 += 8;
          v1[29] = v0;
          mem<u16>(reinterpret_cast<u8*>(v1) + 30) = 1;
          v1 += 32;
          --v2;
        }
        while ( v2 );
      }
    }
    v3 = P(P(gc<u8>(0x80595FE8) + 1 * (4 * v0)));
    v4 = (u8)mem<u8>(gc<u8>(0x80587DF8)) - v0;
    if ( v0 < (u8)mem<u8>(gc<u8>(0x80587DF8)) )
    {
      do
      {
        *v3 = v0++ - 1;
        v3[1] = v0;
        mem<u16>(reinterpret_cast<u8*>(v3) + 2) = 1;
        v3 += 4;
        --v4;
      }
      while ( v4 );
    }
  }
  v5 = (u8)mem<u8>(gc<u8>(0x80587DF8));
  mem<u8>(gc<u8>(0x80595FE8) + 1 * (0)) = -1;
  mem<u8>(gc<u8>(0x805AC381)) = 0;
  v6 = 0;
  mem<u8>(gc<u8>(0x80595FE8) + 1 * (4 * (u8)mem<u8>(gc<u8>(0x80587DF8)) - 3)) = -1;
  mem<u8>(gc<u8>(0x805AC380)) = P(v5 - 1);
  if ( v5 )
  {
    if ( v5 > 8 )
    {
      v7 = P(P(gc<u8>(0x805959E8)));
      v8 = (v5 - 8 + 7) >> 3;
      do
      {
        mem<u16>(reinterpret_cast<u8*>(v7) + 2) = 0;
        v6 += 8;
        mem<u16>(reinterpret_cast<u8*>(v7) + 6) = 0;
        mem<u16>(reinterpret_cast<u8*>(v7) + 10) = 0;
        mem<u16>(reinterpret_cast<u8*>(v7) + 14) = 0;
        mem<u16>(reinterpret_cast<u8*>(v7) + 18) = 0;
        mem<u16>(reinterpret_cast<u8*>(v7) + 22) = 0;
        mem<u16>(reinterpret_cast<u8*>(v7) + 26) = 0;
        mem<u16>(reinterpret_cast<u8*>(v7) + 30) = 0;
        v7 += 32;
        --v8;
      }
      while ( v8 );
    }
    v9 = P(P(gc<u8>(0x805959E8) + 1 * (4 * v6)));
    v10 = (u8)mem<u8>(gc<u8>(0x80587DF8)) - v6;
    if ( v6 < (u8)mem<u8>(gc<u8>(0x80587DF8)) )
    {
      do
      {
        mem<u16>(reinterpret_cast<u8*>(v9) + 2) = 0;
        v9 += 4;
        --v10;
      }
      while ( v10 );
    }
  }
  v11 = P(P(gc<u8>(0x80595AE8)));
  v12 = 8;
  do
  {
    *v11 = -1;
    v11[1] = -1;
    v11[2] = -1;
    v11[3] = -1;
    v11[4] = -1;
    v11[5] = -1;
    v11[6] = -1;
    v11[7] = -1;
    v11[8] = -1;
    v11[9] = -1;
    v11[10] = -1;
    v11[11] = -1;
    v11[12] = -1;
    v11[13] = -1;
    v11[14] = -1;
    v11[15] = -1;
    v11[16] = -1;
    v11[17] = -1;
    v11[18] = -1;
    v11[19] = -1;
    v11[20] = -1;
    v11[21] = -1;
    v11[22] = -1;
    v11[23] = -1;
    v11[24] = -1;
    v11[25] = -1;
    v11[26] = -1;
    v11[27] = -1;
    v11[28] = -1;
    v11[29] = -1;
    v11[30] = -1;
    v11[31] = -1;
    v11 += 32;
    --v12;
  }
  while ( v12 );
  mem<u8>(gc<u8>(0x805AC37F)) = 0;
  mem<s16>(gc<u8>(0x805AC37C)) = -1;
  mem<u8>(gc<u8>(0x805AC37E)) = 0;
  return 0xFFFF;
}

// 8021BFF4 voiceBlock
s32 voiceBlock(u8 a1) {
    s32 v2 = 0;
    char* v3 = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;

  v2 = voiceAllocateFind(a1, 0xFFu, 0xFFFF, 1);
  if ( v2 != -1 )
  {
    v3 = P(P(gc<u8>(0x80595FE8) + 1 * (4 * v2)));
    if ( mem<u16>(reinterpret_cast<u8*>(v3) + 2) == 1 )
    {
      v4 = (u8)*v3;
      if ( v4 == 255 )
        mem<u8>(gc<u8>(0x805AC381)) = P(v3[1]);
      else
        mem<u8>(gc<u8>(0x80595FE8) + 1 * (4 * v4 + 1)) = P(v3[1]);
      v5 = (u8)v3[1];
      if ( v5 != 255 )
        mem<u8>(gc<u8>(0x80595FE8) + 1 * (4 * v5)) = P(*v3);
      if ( v2 == (u8)mem<u8>(gc<u8>(0x805AC380)) )
        mem<u8>(gc<u8>(0x805AC380)) = P(*v3);
      mem<u16>(reinterpret_cast<u8*>(v3) + 2) = 0;
    }
    else if ( mem<u8>(mem<s32>(gc<u8>(0x805AC2D8)) + 1112 * v2 + 285) )
    {
      --mem<u8>(gc<u8>(0x805AC37F));
    }
    else
    {
      --mem<u8>(gc<u8>(0x805AC37E));
    }
    ++mem<u8>(gc<u8>(0x805AC37F));
  }
  if ( v2 != -1 )
  {
    v6 = 1112 * v2;
    mem<u8>(mem<s32>(gc<u8>(0x805AC2D8)) + 1112 * v2 + 284) = 1;
    mem<u8>(mem<s32>(gc<u8>(0x805AC2D8)) + 1112 * v2 + 285) = 1;
    mem<u32>(mem<s32>(gc<u8>(0x805AC2D8)) + 1112 * v2 + 256) = -1;
    vidRemoveVoiceReferences(P((u32*)(mem<s32>(gc<u8>(0x805AC2D8)) + 1112 * v2)));
    mem<u32>(mem<s32>(gc<u8>(0x805AC2D8)) + 1112 * v2 + 244) = P(v2 | 0xFFFFFF00);
    if ( hwIsActive(v2) )
      hwBreak(v2);
    macMakeInactive(mem<s32>(gc<u8>(0x805AC2D8)) + v6, 2);
    mem<u32>(mem<s32>(gc<u8>(0x805AC2D8)) + v6 + 52) = 0;
    voiceSetPriority(mem<s32>(gc<u8>(0x805AC2D8)) + v6, a1, 0, v9, v8, v7);
  }
  return v2;
}

// 8021C1B8 voiceUnblock
s32 voiceUnblock(s32 a1) {
    s32 v1 = 0;
    s32 v2 = 0;
    s32 v3 = 0;
    char* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    s16* v7 = nullptr;
    s32 v8 = 0;
    s32 v9 = 0;
    char v10 = 0;
    char* v11 = nullptr;
    s32 v12 = 0;
    s32 v13 = 0;

  v1 = a1;
  if ( a1 != -1 )
  {
    if ( hwIsActive(a1) )
      hwBreak(v1);
    v2 = 1112 * v1;
    mem<u32>(mem<s32>(gc<u8>(0x805AC2D8)) + 1112 * v1 + 244) = P(v1);
    v3 = mem<s32>(gc<u8>(0x805AC2D8)) + 1112 * v1;
    macMakeInactive(v3, 2);
    v4 = P(P(gc<u8>(0x805959E8) + 1 * ((4 * mem<u32>(v3 + 244)) & 0x3FC)));
    if ( mem<u16>(reinterpret_cast<u8*>(v4) + 2) == 1 )
    {
      v5 = (u8)*v4;
      if ( v5 == 255 )
        mem<u8>(gc<u8>(0x80595AE8) + 1 * (mem<u8>(v3 + 268))) = P(v4[1]);
      else
        mem<u8>(gc<u8>(0x805959E8) + 1 * (((4 * v5) & 0x3FC) + 1)) = P(v4[1]);
      v6 = (u8)v4[1];
      if ( v6 == 255 )
      {
        if ( (u8)*v4 == 255 )
        {
          v7 = P((s16*)((char*)(gc<u8>(0x80595BE8)) + 4 * mem<u8>(v3 + 268)));
          v8 = (u16)mem<s16>(v7 + (1));
          if ( v8 == 0xFFFF )
            mem<s16>(gc<u8>(0x805AC37C)) = P(mem<s16>(v7));
          else
            mem<u16>((char*)(gc<u8>(0x80595BE8)) + ((4 * v8) & 0x3FFFC)) = P(mem<s16>(v7));
          v9 = (u16)mem<s16>(v7);
          if ( v9 != 0xFFFF )
            mem<u16>((char*)(gc<u8>(0x80595BE8)) + ((4 * v9) & 0x3FFFC) + 2) = P(mem<s16>(v7 + (1)));
        }
      }
      else
      {
        mem<u8>(gc<u8>(0x805959E8) + 1 * ((4 * v6) & 0x3FC)) = P(*v4);
      }
      mem<u16>(reinterpret_cast<u8*>(v4) + 2) = 0;
    }
    mem<u32>(v3 + 52) = 0;
    mem<u8>(v3 + 268) = 0;
    v10 = mem<u32>(v3 + 244);
    v11 = P(P(gc<u8>(0x80595FE8) + 1 * ((4 * mem<u32>(v3 + 244)) & 0x3FC)));
    if ( !mem<u16>(reinterpret_cast<u8*>(v11) + 2) )
    {
      v12 = (u8)mem<u8>(gc<u8>(0x805AC381));
      mem<u16>(reinterpret_cast<u8*>(v11) + 2) = 1;
      if ( v12 == 255 )
      {
        mem<u8>(gc<u8>(0x805AC381)) = P(v10);
        v11[1] = -1;
        *v11 = -1;
      }
      else
      {
        v13 = (u8)mem<u8>(gc<u8>(0x805AC380));
        v11[1] = -1;
        *v11 = v13;
        mem<u8>(gc<u8>(0x80595FE8) + 1 * (4 * v13 + 1)) = P(v10);
      }
      mem<u8>(gc<u8>(0x805AC380)) = P(v10);
      if ( mem<u8>(v3 + 285) )
        --mem<u8>(gc<u8>(0x805AC37F));
      else
        --mem<u8>(gc<u8>(0x805AC37E));
    }
    mem<u32>(v3 + 244) = -1;
    a1 = mem<s32>(gc<u8>(0x805AC2D8)) + v2;
    mem<u8>(mem<s32>(gc<u8>(0x805AC2D8)) + v2 + 284) = 0;
  }
  return a1;
}

// 8021C3D0 voiceKill
s32 voiceKill(s32 a1) {
    s32 v2 = 0;
    s32 v3 = 0;
    char* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    s16* v7 = nullptr;
    s32 v8 = 0;
    s32 v9 = 0;
    char v10 = 0;
    char* v11 = nullptr;
    s32 v12 = 0;
    s32 v13 = 0;

  v2 = mem<s32>(gc<u8>(0x805AC2D8)) + 1112 * a1;
  if ( mem<u32>(v2 + 52) )
  {
    vidRemoveVoiceReferences(P((u32*)v2));
    v3 = mem<u32>(v2 + 276);
    mem<u32>(v2 + 280) &= 0xFFFFFFFC;
    mem<u32>(v2 + 276) = P(v3);
    mem<u32>(v2 + 272) = 0;
    macMakeInactive(v2, 2);
    v4 = P(P(gc<u8>(0x805959E8) + 1 * ((4 * mem<u32>(v2 + 244)) & 0x3FC)));
    if ( mem<u16>(reinterpret_cast<u8*>(v4) + 2) == 1 )
    {
      v5 = (u8)*v4;
      if ( v5 == 255 )
        mem<u8>(gc<u8>(0x80595AE8) + 1 * (mem<u8>(v2 + 268))) = P(v4[1]);
      else
        mem<u8>(gc<u8>(0x805959E8) + 1 * (((4 * v5) & 0x3FC) + 1)) = P(v4[1]);
      v6 = (u8)v4[1];
      if ( v6 == 255 )
      {
        if ( (u8)*v4 == 255 )
        {
          v7 = P((s16*)((char*)(gc<u8>(0x80595BE8)) + 4 * mem<u8>(v2 + 268)));
          v8 = (u16)mem<s16>(v7 + (1));
          if ( v8 == 0xFFFF )
            mem<s16>(gc<u8>(0x805AC37C)) = P(mem<s16>(v7));
          else
            mem<u16>((char*)(gc<u8>(0x80595BE8)) + ((4 * v8) & 0x3FFFC)) = P(mem<s16>(v7));
          v9 = (u16)mem<s16>(v7);
          if ( v9 != 0xFFFF )
            mem<u16>((char*)(gc<u8>(0x80595BE8)) + ((4 * v9) & 0x3FFFC) + 2) = P(mem<s16>(v7 + (1)));
        }
      }
      else
      {
        mem<u8>(gc<u8>(0x805959E8) + 1 * ((4 * v6) & 0x3FC)) = P(*v4);
      }
      mem<u16>(reinterpret_cast<u8*>(v4) + 2) = 0;
    }
    mem<u32>(v2 + 52) = 0;
    mem<u8>(v2 + 268) = 0;
    v10 = mem<u32>(v2 + 244);
    v11 = P(P(gc<u8>(0x80595FE8) + 1 * ((4 * mem<u32>(v2 + 244)) & 0x3FC)));
    if ( !mem<u16>(reinterpret_cast<u8*>(v11) + 2) )
    {
      v12 = (u8)mem<u8>(gc<u8>(0x805AC381));
      mem<u16>(reinterpret_cast<u8*>(v11) + 2) = 1;
      if ( v12 == 255 )
      {
        mem<u8>(gc<u8>(0x805AC381)) = P(v10);
        v11[1] = -1;
        *v11 = -1;
      }
      else
      {
        v13 = (u8)mem<u8>(gc<u8>(0x805AC380));
        v11[1] = -1;
        *v11 = v13;
        mem<u8>(gc<u8>(0x80595FE8) + 1 * (4 * v13 + 1)) = P(v10);
      }
      mem<u8>(gc<u8>(0x805AC380)) = P(v10);
      if ( mem<u8>(v2 + 285) )
        --mem<u8>(gc<u8>(0x805AC37F));
      else
        --mem<u8>(gc<u8>(0x805AC37E));
    }
    mem<u32>(v2 + 244) = -1;
  }
  if ( mem<u8>(v2 + 284) )
    streamKill(a1);
  return hwBreak(a1);
}

// 8021C604 voiceKillSound
s32 voiceKillSound(u32 a1) {
    s32 v1 = 0;
    u32* i = nullptr;
    u32 v3 = 0;
    s32 v4 = 0;
    s32 j = 0;
    s32 v6 = 0;
    s32 v7 = 0;

  v1 = -1;
  if ( mem<u8>(gc<u8>(0x805AC2A8)) )
  {
    if ( a1 == -1 )
      goto LABEL_11;
    for ( i = (u32*)mem<s32>(gc<u8>(0x805AC374)); i; i = (u32*)mem<u32>(i) )
    {
      v3 = mem<u32>(i + (2));
      if ( v3 == a1 )
        goto LABEL_9;
      if ( v3 > a1 )
        break;
    }
    i = nullptr;
LABEL_9:
    if ( !i )
LABEL_11:
      v4 = -1;
    else
      v4 = mem<u32>(i + (3));
    for ( j = v4; j != -1; j = v7 )
    {
      v6 = mem<s32>(gc<u8>(0x805AC2D8)) + 1112 * (u8)j;
      v7 = mem<u32>(v6 + 236);
      if ( j == mem<u32>(v6 + 244) )
      {
        voiceKill((u8)j);
        v1 = 0;
      }
    }
  }
  return v1;
}

// 8021C6C8 synthKillAllVoices
s32 synthKillAllVoices(s32 a1) {
    s32 v1 = 0;
    s32 v2 = 0;
    u32 i = 0;

  v1 = (u8)a1;
  v2 = 0;
  for ( i = 0; i < (u8)mem<u8>(gc<u8>(0x80587DF8)); ++i )
  {
    a1 = mem<s32>(gc<u8>(0x805AC2D8)) + v2;
    if ( !mem<u32>(mem<s32>(gc<u8>(0x805AC2D8)) + v2 + 52) || !v1 || !mem<u8>(a1 + 285) )
      a1 = voiceKill(i);
    v2 += 1112;
  }
  return a1;
}

// 8021C770 synthKillVoicesByMacroReferences
s32 synthKillVoicesByMacroReferences(u16* a1) {
    u32 v2 = 0;
    s32 v3 = 0;
    u16 i = 0;
    u32 v5 = 0;
    s32 v6 = 0;
    u32 v7 = 0;
    s32 v8 = 0;
    s32 result = 0;
  v2 = 0;
  v3 = 0;
  while ( v2 < (u8)mem<u8>(gc<u8>(0x80587DF8)) )
  {
    if ( !mem<u32>(mem<s32>(gc<u8>(0x805AC2D8)) + v3 + 52) && !mem<u8>(mem<s32>(gc<u8>(0x805AC2D8)) + v3 + 284) )
      voiceKill(v2);
    v3 += 1112;
    ++v2;
  }
  while ( 1 )
  {
    result = mem<u16>(a1);
    if ( result == 0xFFFF )
      break;
    if ( (result & 0x8000) != 0 )
    {
      for ( i = result & 0x3FFF; i <= (u32)mem<u16>(a1 + (1)); ++i )
      {
        v5 = 0;
        v6 = 0;
        while ( v5 < (u8)mem<u8>(gc<u8>(0x80587DF8)) )
        {
          if ( mem<u32>(mem<s32>(gc<u8>(0x805AC2D8)) + v6 + 52) && i == mem<u16>(mem<s32>(gc<u8>(0x805AC2D8)) + v6 + 260) )
            voiceKill(v5);
          v6 += 1112;
          ++v5;
        }
      }
      a1 += 2;
    }
    else
    {
      v7 = 0;
      v8 = 0;
      while ( v7 < (u8)mem<u8>(gc<u8>(0x80587DF8)) )
      {
        if ( mem<u32>(mem<s32>(gc<u8>(0x805AC2D8)) + v8 + 52) && mem<u16>(a1) == mem<u16>(mem<s32>(gc<u8>(0x805AC2D8)) + v8 + 260) )
          voiceKill(v7);
        v8 += 1112;
        ++v7;
      }
      ++a1;
    }
  }
  return result;
}

// 8021C8CC synthKillVoicesBySampleReferences
s32 synthKillVoicesBySampleReferences(u16* a1) {
    u32 v2 = 0;
    s32 v3 = 0;
    u16 i = 0;
    u32 v5 = 0;
    s32 v6 = 0;
    u32 v7 = 0;
    s32 v8 = 0;
    s32 result = 0;
  v2 = 0;
  v3 = 0;
  while ( v2 < (u8)mem<u8>(gc<u8>(0x80587DF8)) )
  {
    if ( !mem<u32>(mem<s32>(gc<u8>(0x805AC2D8)) + v3 + 52) && !mem<u8>(mem<s32>(gc<u8>(0x805AC2D8)) + v3 + 284) )
      voiceKill(v2);
    v3 += 1112;
    ++v2;
  }
  while ( 1 )
  {
    result = mem<u16>(a1);
    if ( result == 0xFFFF )
      break;
    if ( (result & 0x8000) != 0 )
    {
      for ( i = result & 0x3FFF; i <= (u32)mem<u16>(a1 + (1)); ++i )
      {
        v5 = 0;
        v6 = 0;
        while ( v5 < (u8)mem<u8>(gc<u8>(0x80587DF8)) )
        {
          if ( mem<u32>(mem<s32>(gc<u8>(0x805AC2D8)) + v6 + 52) && i == mem<u16>(mem<s32>(gc<u8>(0x805AC2D8)) + v6 + 300) )
            voiceKill(v5);
          v6 += 1112;
          ++v5;
        }
      }
      a1 += 2;
    }
    else
    {
      v7 = 0;
      v8 = 0;
      while ( v7 < (u8)mem<u8>(gc<u8>(0x80587DF8)) )
      {
        if ( mem<u32>(mem<s32>(gc<u8>(0x805AC2D8)) + v8 + 52) && mem<u16>(a1) == mem<u16>(mem<s32>(gc<u8>(0x805AC2D8)) + v8 + 300) )
          voiceKill(v7);
        v8 += 1112;
        ++v7;
      }
      ++a1;
    }
  }
  return result;
}

// 8021CA28 voiceIsLastStarted
s32 voiceIsLastStarted(s32 a1) {
    s32 v1 = 0;
    s32 v2 = 0;
    s32 v3 = 0;

  if ( mem<u32>(a1 + 244) != -1 )
  {
    v1 = mem<u8>(a1 + 289);
    if ( v1 != 255 )
    {
      v2 = mem<u8>(a1 + 290);
      v3 = (u8)mem<u32>(a1 + 244);
      if ( v2 == 255 )
      {
        if ( (u8)mem<u8>(gc<u8>(0x805960E8) + 1 * (v3)) == v3 )
          return 1;
      }
      else if ( v3 == mem<u8>(gc<u8>(0x80596128) + 1 * (((16 * v2) & 0xFF0) + v1)) )
      {
        return 1;
      }
    }
  }
  return 0;
}

// 8021CA9C voiceSetLastStarted
u8* voiceSetLastStarted(u8* a1) {
    s32 v1 = 0;
    s32 v2 = 0;
    s32 v3 = 0;

  v1 = at<u32>(a1, 244);
  if ( v1 != -1 )
  {
    v2 = a1[289];
    if ( v2 != 255 )
    {
      v3 = a1[290];
      if ( v3 == 255 )
      {
        mem<u8>(gc<u8>(0x805960E8) + 1 * ((u8)at<u32>(a1, 244))) = P(at<u32>(a1, 244));
        return (u8*)(gc<u8>(0x805960E8));
      }
      else
      {
        a1 = P(P(gc<u8>(0x80596128) + 1 * ((16 * v3) & 0xFF0)));
        a1[v2] = v1;
      }
    }
  }
  return a1;
}

// 8021CAF0 voiceResetLastStarted
u8* voiceResetLastStarted(u8* a1) {
    s32 v1 = 0;
    s32 v2 = 0;
    s32 v3 = 0;

  if ( at<u32>(a1, 244) != -1 )
  {
    v1 = a1[289];
    if ( v1 != 255 )
    {
      v2 = a1[290];
      v3 = (u8)at<u32>(a1, 244);
      if ( v2 == 255 )
      {
        a1 = P((u8*)(gc<u8>(0x805960E8)));
        if ( (u8)mem<u8>(gc<u8>(0x805960E8) + 1 * (v3)) == v3 )
          mem<u8>(gc<u8>(0x805960E8) + 1 * (v3)) = -1;
      }
      else
      {
        a1 = P(P(gc<u8>(0x80596128) + 1 * ((16 * v2) & 0xFF0)));
        if ( v3 == a1[v1] )
          a1[v1] = -1;
      }
    }
  }
  return a1;
}

// 8021CB64 voiceInitLastStarted
char* voiceInitLastStarted() {
    u8* v0 = nullptr;
    s32 v1 = 0;
    s32 v2 = 0;
    u8* v3 = nullptr;
    char* result = nullptr;
    s32 v5 = 0;

  v0 = P(P(gc<u8>(0x80596128)));
  v1 = 0;
  v2 = 4;
  do
  {
    *v0 = -1;
    v0[1] = -1;
    v0[2] = -1;
    v0[3] = -1;
    v0[4] = -1;
    v0[5] = -1;
    v0[6] = -1;
    v0[7] = -1;
    v0[8] = -1;
    v0[9] = -1;
    v0[10] = -1;
    v0[11] = -1;
    v0[12] = -1;
    v0[13] = -1;
    v0[14] = -1;
    v0[15] = -1;
    v3 = P(v0 + 16);
    *v3 = -1;
    ++v1;
    v3[1] = -1;
    v3[2] = -1;
    v3[3] = -1;
    v3[4] = -1;
    v3[5] = -1;
    v3[6] = -1;
    v3[7] = -1;
    v3[8] = -1;
    v3[9] = -1;
    v3[10] = -1;
    v3[11] = -1;
    v3[12] = -1;
    v3[13] = -1;
    v3[14] = -1;
    v3[15] = -1;
    v0 = P(v3 + 16);
    --v2;
  }
  while ( v2 );
  result = P(P(gc<u8>(0x805960E8)));
  v5 = 2;
  do
  {
    *result = -1;
    result[1] = -1;
    result[2] = -1;
    result[3] = -1;
    result[4] = -1;
    result[5] = -1;
    result[6] = -1;
    result[7] = -1;
    result[8] = -1;
    result[9] = -1;
    result[10] = -1;
    result[11] = -1;
    result[12] = -1;
    result[13] = -1;
    result[14] = -1;
    result[15] = -1;
    result[16] = -1;
    result[17] = -1;
    result[18] = -1;
    result[19] = -1;
    result[20] = -1;
    result[21] = -1;
    result[22] = -1;
    result[23] = -1;
    result[24] = -1;
    result[25] = -1;
    result[26] = -1;
    result[27] = -1;
    result[28] = -1;
    result[29] = -1;
    result[30] = -1;
    result[31] = -1;
    result += 32;
    --v5;
  }
  while ( v5 );
  return result;
}

// 8021CCA8 sndPitchUpOne
s32 sndPitchUpOne(u16 a1) {
  return (s32)(f32)(1.0594631f * (f32)((f64)(u32)(a1)));
}

// 8021CCE4 sndGetPitch
s32 sndGetPitch(u8 a1, u32 a2) {
    u32 v2 = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v6 = 0;
    f64 v7 = 0;

  if ( a2 == -1 )
    a2 = 1073763874;
  v2 = hibyte(a2);
  if ( a1 == hibyte(a2) )
  {
    v7 = a2 & 0xFFFFFF;
    v4 = (f32)((f64)(u32)(a2 & 0xFFFFFF));
  }
  else
  {
    v6 = a2 & 0xFFFFFF;
    if ( v2 >= a1 )
      v3 = mem<f32>(gc<u8>(0x803CF2A0) + 4 * (v2 - a1));
    else
      v3 = mem<f32>(gc<u8>(0x803CF0A0) + 4 * (a1 - v2));
    v4 = (f32)((f32)((f64)(u32)(a2 & 0xFFFFFF)) * (f32)v3);
  }
  return (u32)((f32)((f32)(4096.0f * (f32)v4) / (f32)((f64)(u32)((u32)mem<s32>(gc<u8>(0x80587BE8))))));
}

// 8021CDC8 adsrConvertTimeCents
s32 adsrConvertTimeCents(s32 a1) {
    f64 v1 = 0;

  v1 = pow( 2.0, (f32)(1.2715658e-08f * (f32)((f64)(s32)(a1))));
  return (u32)((f32)(1000.0f * (f32)v1));
}

// 8021CE20 salChangeADSRState
s32 salChangeADSRState(s32 a1) {
    s32 v1 = 0;
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    u32 v7 = 0;
    s32 v8 = 0;

  v1 = 0;
  if ( mem<u8>(a1) == 1 )
  {
    v5 = mem<u8>(a1 + 1);
    if ( v5 != 2 )
    {
      if ( mem<u8>(a1 + 1) >= 2u )
      {
        if ( v5 != 4 )
          return v1;
        goto LABEL_31;
      }
      if ( !mem<u8>(a1 + 1) )
      {
        v6 = mem<u32>(a1 + 20);
        mem<u32>(a1 + 4) = P(v6);
        if ( v6 )
        {
          mem<u8>(a1 + 1) = 1;
          if ( mem<u8>(a1 + 38) )
          {
            mem<u32>(a1 + 12) = 0;
            mem<u32>(a1 + 8) = 0;
            v7 = 0xC10000u / mem<u32>(a1 + 4);
          }
          else
          {
            mem<u32>(a1 + 8) = 0;
            v7 = 0x7FFF0000u / mem<u32>(a1 + 4);
          }
          mem<u32>(a1 + 16) = P(v7);
          return v1;
        }
      }
      mem<u32>(a1 + 4) = P((mem<u32>(a1 + 24) * (((193 - (u32)mem<u16>(a1 + 28)) << 16) / 0xC1)) >> 16);
      if ( mem<u32>(a1 + 4) )
      {
        mem<u8>(a1 + 1) = 2;
        mem<u32>(a1 + 8) = 2147418112;
        mem<u32>(a1 + 12) = 12648448;
        mem<u32>(a1 + 16) = P(-(s32)(((193 - (u32)mem<u16>(a1 + 28)) << 16) / mem<u32>(a1 + 4)));
        return v1;
      }
    }
    if ( mem<u16>(a1 + 28) )
    {
      mem<u8>(a1 + 1) = 3;
      mem<u32>(a1 + 12) = P(mem<u16>(a1 + 28) << 16);
      v8 = 193 - ((mem<u32>(a1 + 12) + 0x8000) >> 16);
      mem<u32>(a1 + 8) = P((u16)mem<s16>(gc<u8>(0x803CF4A0) + 2 * (v8 & ~(v8 >> 31))) << 16);
      mem<u32>(a1 + 16) = 0;
      return v1;
    }
LABEL_31:
    v1 = 1;
    mem<u32>(a1 + 8) = 0;
    return v1;
  }
  if ( !mem<u8>(a1) )
  {
    v2 = mem<u8>(a1 + 1);
    if ( v2 != 2 )
    {
      if ( mem<u8>(a1 + 1) >= 2u )
      {
        if ( v2 != 4 )
          return v1;
        goto LABEL_15;
      }
      if ( !mem<u8>(a1 + 1) )
      {
        v3 = mem<u32>(a1 + 20);
        mem<u32>(a1 + 4) = P(v3);
        if ( v3 )
        {
          mem<u8>(a1 + 1) = 1;
          mem<u32>(a1 + 8) = 0;
          mem<u32>(a1 + 16) = P(0x7FFF0000u / mem<u32>(a1 + 20));
          return v1;
        }
      }
      v4 = mem<u32>(a1 + 24);
      mem<u32>(a1 + 4) = P(v4);
      if ( v4 )
      {
        mem<u8>(a1 + 1) = 2;
        mem<u32>(a1 + 8) = 2147418112;
        mem<u32>(a1 + 16) = P(-(s32)((2147418112 - (mem<u16>(a1 + 28) << 16)) / mem<u32>(a1 + 24)));
        return v1;
      }
    }
    if ( mem<u16>(a1 + 28) )
    {
      mem<u8>(a1 + 1) = 3;
      mem<u32>(a1 + 8) = P(mem<u16>(a1 + 28) << 16);
      mem<u32>(a1 + 16) = 0;
      return v1;
    }
LABEL_15:
    v1 = 1;
    mem<u32>(a1 + 8) = 0;
  }
  return v1;
}

// 8021D08C adsrSetup
s32 adsrSetup(s32 a1) {
  mem<u8>(a1 + 1) = 0;
  return salChangeADSRState(a1);
}

// 8021D0B4 adsrStartRelease
s32 adsrStartRelease(s32 a1, u32 a2) {
    u32 v4 = 0;

  if ( mem<u8>(a1) == 1 )
  {
    if ( !mem<u8>(a1 + 38) && mem<u8>(a1 + 1) == 1 )
      mem<u32>(a1 + 12) = P((193 - (u8)mem<u8>(gc<u8>(0x803CF624) + 1 * (mem<s32>(a1 + 8) >> 21))) << 16);
    mem<u32>(a1 + 4) = P((u32)(u32)((f32)((f32)(0.0003238342f * (f32)((f64)(s32)(mem<u32>(a1 + 12)))) * (f32)((f64)(u32)(a2)))) >> 12);
    mem<u8>(a1 + 1) = 4;
    v4 = mem<u32>(a1 + 4);
    if ( !v4 )
    {
      mem<u32>(a1 + 4) = 1;
      mem<u32>(a1 + 8) = 0;
      mem<u32>(a1 + 12) = 0;
      mem<u32>(a1 + 16) = 0;
      return 1;
    }
    mem<u32>(a1 + 16) = P(-(s32)(mem<u32>(a1 + 12) / v4));
  }
  else if ( !mem<u8>(a1) )
  {
    mem<u8>(a1 + 1) = 4;
    mem<u32>(a1 + 4) = P(a2);
    if ( !a2 )
    {
      mem<u32>(a1 + 4) = 1;
      mem<u32>(a1 + 16) = 0;
      return 1;
    }
    mem<u32>(a1 + 16) = P(-(s32)(mem<u32>(a1 + 8) / a2));
  }
  return 0;
}

// 8021D204 adsrRelease
s32 adsrRelease(u8* a1) {
    u32 v2 = 0;
    u32 v4 = 0;

  if ( *a1 >= 2u )
    return 0;
  v2 = at<u32>(a1, 32);
  if ( *a1 == 1 )
  {
    if ( !a1[38] && a1[1] == 1 )
      at<u32>(a1, 12) = P((193 - (u8)mem<u8>(gc<u8>(0x803CF624) + 1 * (at<s32>(a1, 8) >> 21))) << 16);
    at<u32>(a1, 4) = P((u32)(u32)((f32)((f32)(0.0003238342f * (f32)((f64)(s32)(at<u32>(a1, 12)))) * (f32)((f64)(u32)(v2)))) >> 12);
    a1[1] = 4;
    v4 = at<u32>(a1, 4);
    if ( !v4 )
    {
      at<u32>(a1, 4) = 1;
      at<u32>(a1, 8) = 0;
      at<u32>(a1, 12) = 0;
      at<u32>(a1, 16) = 0;
      return 1;
    }
    at<u32>(a1, 16) = P(-(s32)(at<u32>(a1, 12) / v4));
  }
  else if ( !*a1 )
  {
    a1[1] = 4;
    at<u32>(a1, 4) = P(v2);
    if ( !v2 )
    {
      at<u32>(a1, 4) = 1;
      at<u32>(a1, 16) = 0;
      return 1;
    }
    at<u32>(a1, 16) = P(-(s32)(at<u32>(a1, 8) / v2));
  }
  return 0;
}

// 8021D36C adsrHandle
s32 adsrHandle(s32 a1, u16* a2, u16* a3) {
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

  v3 = 0;
  if ( mem<u8>(a1) == 1 )
  {
    v8 = mem<u8>(a1 + 1);
    if ( v8 == 3 )
    {
      mem<u16>(a2) = P(hiword(mem<u32>(a1 + 8)));
      mem<u16>(a3) = 0;
      return v3;
    }
    v9 = mem<u32>(a1 + 8);
    if ( mem<u8>(a1 + 38) || v8 != 1 )
    {
      mem<u32>(a1 + 12) += mem<u32>(a1 + 16);
      v10 = 193 - ((mem<u32>(a1 + 12) + 0x8000) >> 16);
      mem<u32>(a1 + 8) = P((u16)mem<s16>(gc<u8>(0x803CF4A0) + 2 * (v10 & ~(v10 >> 31))) << 16);
    }
    else
    {
      mem<u32>(a1 + 8) = P(v9 + mem<u32>(a1 + 16));
    }
    mem<u16>(a2) = P(hiword(v9));
    if ( mem<u32>(a1 + 8) - v9 < 0 )
      v11 = -((v9 - mem<u32>(a1 + 8)) >> 21);
    else
      v11 = (mem<u32>(a1 + 8) - v9) >> 21;
    mem<u16>(a3) = P(v11);
    v12 = mem<u32>(a1 + 4) - 1;
    mem<u32>(a1 + 4) = P(v12);
    if ( !v12 )
      return salChangeADSRState(a1);
  }
  else if ( !mem<u8>(a1) )
  {
    if ( mem<u8>(a1 + 1) == 3 )
    {
      mem<u16>(a2) = P(hiword(mem<u32>(a1 + 8)));
      mem<u16>(a3) = 0;
      return v3;
    }
    v4 = mem<u32>(a1 + 8);
    mem<u32>(a1 + 8) = P(v4 + mem<u32>(a1 + 16));
    mem<u16>(a2) = P(hiword(v4));
    v5 = mem<u32>(a1 + 16);
    v6 = v5 < 0 ? -(-v5 >> 21) : v5 >> 21;
    mem<u16>(a3) = P(v6);
    v7 = mem<u32>(a1 + 4) - 1;
    mem<u32>(a1 + 4) = P(v7);
    if ( !v7 )
      return salChangeADSRState(a1);
  }
  return v3;
}

// 8021D504 adsrHandleLowPrecision
s32 adsrHandleLowPrecision(s32 a1, u16* a2, u16* a3) {
    u8 i = 0;

  for ( i = 0; i < 0xFu; ++i )
  {
    if ( adsrHandle(a1, P(a2), P(a3)) )
      return 1;
  }
  return 0;
}

// 8021D588 vsInit
char* vsInit() {
    char* v0 = nullptr;
    s32 v1 = 0;

  v0 = P(P(gc<u8>(0x805961A8)));
  mem<u8>(gc<u8>(0x805961A8) + 1 * (0)) = 0;
  v1 = 2;
  do
  {
    v0[2824] = -1;
    v0[2825] = -1;
    v0[2826] = -1;
    v0[2827] = -1;
    v0[2828] = -1;
    v0[2829] = -1;
    v0[2830] = -1;
    v0[2831] = -1;
    v0[2832] = -1;
    v0[2833] = -1;
    v0[2834] = -1;
    v0[2835] = -1;
    v0[2836] = -1;
    v0[2837] = -1;
    v0[2838] = -1;
    v0[2839] = -1;
    v0[2840] = -1;
    v0[2841] = -1;
    v0[2842] = -1;
    v0[2843] = -1;
    v0[2844] = -1;
    v0[2845] = -1;
    v0[2846] = -1;
    v0[2847] = -1;
    v0[2848] = -1;
    v0[2849] = -1;
    v0[2850] = -1;
    v0[2851] = -1;
    v0[2852] = -1;
    v0[2853] = -1;
    v0[2854] = -1;
    v0[2855] = -1;
    v0 += 32;
    --v1;
  }
  while ( v1 );
  mem<s16>(gc<u8>(0x80596CF0)) = 0;
  mem<s32>(gc<u8>(0x80596CF4)) = 0;
  return P(gc<u8>(0x805961A8));
}

// 8021D644 vsSampleStartNotify
u32 vsSampleStartNotify(s32 a1) {
    s32 v2 = 0;
    u8 v3 = 0;
    s32 v4 = 0;
    u8* v5 = nullptr;
    u8* v6 = nullptr;
    u8 i = 0;
    s32 v8 = 0;
    char* v9 = nullptr;
    s32 StreamBufferAddress = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    u8 v13 = 0;
    char* v14 = nullptr;
    s32 PublicId = 0;
    char SampleType = 0;
    char* v17 = nullptr;
    u32 result = 0;
  v2 = (u8)a1;
  v3 = 0;
  v4 = (u8)a1;
  while ( v3 < (u32)(u8)mem<u8>(gc<u8>(0x805961A8) + 1 * (0)) )
  {
    v5 = P((char*)(gc<u8>(0x805961B0)) + 44 * v3);
    if ( *v5 )
    {
      v6 = P(P(gc<u8>(0x805961B3) + 1 * (44 * v3)));
      if ( *v6 == v2 )
      {
        *v5 = 0;
        mem<u8>(gc<u8>(0x805961A8) + 1 * (*v6 + 2824)) = -1;
      }
    }
    ++v3;
  }
  for ( i = 0; i < (u32)(u8)mem<u8>(gc<u8>(0x805961A8) + 1 * (0)); ++i )
  {
    v8 = 44 * i;
    if ( !mem<u8>(gc<u8>(0x805961A8) + 1 * (v8 + 8)) )
    {
      v9 = P(P(gc<u8>(0x805961A8) + 1 * (v8)));
      v9[8] = 1;
      mem<u32>(reinterpret_cast<u8*>(v9) + 12) = 0;
      goto LABEL_13;
    }
  }
  i = -1;
LABEL_13:
  mem<u8>(gc<u8>(0x80596CB0) + 1 * ((u8)v4)) = P(i);
  if ( i == 255 )
  {
    hwSetVirtualSampleLoopBuffer((u8)v4, 0, 0);
    goto LABEL_29;
  }
  StreamBufferAddress = aramGetStreamBufferAddress((u8)mem<u8>(gc<u8>(0x80596CB0) + 1 * ((u8)v4)), nullptr);
  hwSetVirtualSampleLoopBuffer((u8)v4, StreamBufferAddress, mem<s32>(gc<u8>(0x805961AC)));
  v11 = 44 * i;
  mem<u16>(gc<u8>(0x805961A8) + 1 * (v11 + 24)) = P(hwGetSampleID((u8)v4));
  do
  {
    v12 = (u16)mem<s16>(gc<u8>(0x80596CF0));
    v13 = 0;
    ++mem<s16>(gc<u8>(0x80596CF0));
    while ( v13 < (u32)(u8)mem<u8>(gc<u8>(0x805961A8) + 1 * (0)) )
    {
      v14 = P(P(gc<u8>(0x805961A8) + 1 * (44 * v13)));
      if ( v14[8] )
      {
        if ( mem<u16>(reinterpret_cast<u8*>(v14) + 26) == v12 )
          break;
      }
      ++v13;
    }
  }
  while ( v13 != (u8)mem<u8>(gc<u8>(0x805961A8) + 1 * (0)) );
  mem<u16>(gc<u8>(0x805961B3) + 1 * (v11 + 15)) = P(v12);
  PublicId = vidGetPublicId(a1);
  mem<u32>(gc<u8>(0x805961B3) + 1 * (v11 + 17)) = P(PublicId);
  if ( PublicId == -1 )
    mem<u32>(gc<u8>(0x805961A8) + 1 * (v11 + 32)) = -1;
  else
    mem<u32>(gc<u8>(0x805961A8) + 1 * (v11 + 32)) = P(seqGetInstanceForVoice(P(mem<u32>(gc<u8>(0x805961B3) + 1 * (v11 + 17)))));
  mem<u32>(gc<u8>(0x805961A8) + 1 * (v11 + 36)) = P(hwGetSampleExtraData((u8)v4));
  SampleType = hwGetSampleType((u8)v4);
  v17 = P(P(gc<u8>(0x805961A8) + 1 * (v11)));
  v17[10] = SampleType;
  v17[11] = v4;
  if ( !mem<s32>(gc<u8>(0x80596CF4)) || call_fn<s32>(mem<u32>(gc<u8>(0x80596CF4)), 0, P(gc<u8>(0x805961B3) + 1 * (v11 + 13))) )
  {
    hwSetVirtualSampleLoopBuffer((u8)v4, 0, 0);
    mem<u8>(gc<u8>(0x805961A8) + 1 * (v11 + 8)) = 0;
    mem<u8>(gc<u8>(0x80596CB0) + 1 * (mem<u8>(gc<u8>(0x805961B3) + 1 * (v11)))) = -1;
LABEL_29:
    result = -1;
    goto LABEL_30;
  }
  result = (mem<u16>(gc<u8>(0x805961B3) + 1 * (v11 + 15)) << 8) & 0xFFFF00 | v4 & 0xFF0000FF;
LABEL_30:
  return result;
}

// 8021D910 vsSampleEndNotify
u32 vsSampleEndNotify(u32 a1) {
    s32 v1 = 0;
    s32 v2 = 0;
    s32 v3 = 0;
    char* v4 = nullptr;

  if ( a1 != -1 )
  {
    v1 = (u8)mem<u8>(gc<u8>(0x80596CB0) + 1 * ((u8)a1));
    if ( v1 != 255 )
    {
      v2 = 44 * v1;
      v4 = P(P(gc<u8>(0x805961A8) + 1 * (44 * v1)));
      v3 = (u16)(a1 >> 8);
      a1 = mem<u16>(reinterpret_cast<u8*>(v4) + 26);
      if ( a1 == v3 )
      {
        if ( mem<s32>(gc<u8>(0x80596CF4)) )
          call_fn<s32>(mem<u32>(gc<u8>(0x80596CF4)), 2, v4 + 24);
        mem<u8>(gc<u8>(0x805961A8) + 1 * (v2 + 8)) = 0;
        mem<u8>(gc<u8>(0x80596CB0) + 1 * ((u8)mem<u8>(gc<u8>(0x805961A8) + 1 * (v2 + 11)))) = -1;
        return 255;
      }
    }
  }
  return a1;
}

// 8021D9B8 vsUpdateBuffer
u32 vsUpdateBuffer(u32 a1, u32 a2) {
    u32 v2 = 0;
    u32 v3 = 0;

  v2 = a1;
  v3 = mem<u32>(a1 + 4);
  if ( v3 != a2 )
  {
    if ( v3 >= a2 )
    {
      if ( a2 )
      {
        if ( mem<u8>(a1 + 2) == 6 )
        {
          mem<u32>(a1 + 28) = P(2 * v3);
          mem<u32>(a1 + 32) = P(mem<s32>(gc<u8>(0x805961AC)) - mem<u32>(a1 + 4));
          mem<u32>(a1 + 36) = 0;
          mem<u32>(a1 + 40) = P(a2);
          a1 = call_fn<s32>(mem<u32>(gc<u8>(0x80596CF4)), 1, a1 + 16);
          if ( a1 )
          {
            a1 += mem<u32>(v2 + 4);
            mem<u32>(v2 + 4) = P(a1 % mem<s32>(gc<u8>(0x805961AC)));
          }
        }
        else if ( mem<u8>(a1 + 2) == 5 )
        {
          mem<u32>(a1 + 28) = P((((u32)(v3 - ((613566757 * (u64)v3) >> 32)) >> 1) + ((613566757 * (u64)v3) >> 32)) & 0xFFFFFFF8);
          mem<u32>(a1 + 32) = P(mem<s32>(gc<u8>(0x805961AC)) - mem<u32>(a1 + 4));
          mem<u32>(a1 + 36) = 0;
          mem<u32>(a1 + 40) = P(a2);
          a1 = call_fn<s32>(mem<u32>(gc<u8>(0x80596CF4)), 1, a1 + 16);
          if ( a1 )
          {
            a1 += mem<u32>(v2 + 4);
            mem<u32>(v2 + 4) = P(a1 % mem<s32>(gc<u8>(0x805961AC)));
          }
        }
      }
      else if ( mem<u8>(a1 + 2) == 6 )
      {
        mem<u32>(a1 + 28) = P(2 * v3);
        mem<u32>(a1 + 32) = P(mem<s32>(gc<u8>(0x805961AC)) - mem<u32>(a1 + 4));
        mem<u32>(a1 + 36) = 0;
        mem<u32>(a1 + 40) = 0;
        a1 = call_fn<s32>(mem<u32>(gc<u8>(0x80596CF4)), 1, a1 + 16);
        if ( a1 )
        {
          a1 += mem<u32>(v2 + 4);
          mem<u32>(v2 + 4) = P(a1 % mem<s32>(gc<u8>(0x805961AC)));
        }
      }
      else if ( mem<u8>(a1 + 2) == 5 )
      {
        mem<u32>(a1 + 28) = P((((u32)(v3 - ((613566757 * (u64)v3) >> 32)) >> 1) + ((613566757 * (u64)v3) >> 32)) & 0xFFFFFFF8);
        mem<u32>(a1 + 32) = P(mem<s32>(gc<u8>(0x805961AC)) - mem<u32>(a1 + 4));
        mem<u32>(a1 + 36) = 0;
        mem<u32>(a1 + 40) = 0;
        a1 = call_fn<s32>(mem<u32>(gc<u8>(0x80596CF4)), 1, a1 + 16);
        if ( a1 )
        {
          a1 += mem<u32>(v2 + 4);
          mem<u32>(v2 + 4) = P(a1 % mem<s32>(gc<u8>(0x805961AC)));
        }
      }
    }
    else if ( mem<u8>(a1 + 2) == 6 )
    {
      mem<u32>(a1 + 28) = P(2 * v3);
      mem<u32>(a1 + 32) = P(a2 - mem<u32>(a1 + 4));
      mem<u32>(a1 + 36) = 0;
      mem<u32>(a1 + 40) = 0;
      a1 = call_fn<s32>(mem<u32>(gc<u8>(0x80596CF4)), 1, a1 + 16);
      if ( a1 )
      {
        a1 += mem<u32>(v2 + 4);
        mem<u32>(v2 + 4) = P(a1 % mem<s32>(gc<u8>(0x805961AC)));
      }
    }
    else if ( mem<u8>(a1 + 2) == 5 )
    {
      mem<u32>(a1 + 28) = P((((u32)(v3 - ((613566757 * (u64)v3) >> 32)) >> 1) + ((613566757 * (u64)v3) >> 32)) & 0xFFFFFFF8);
      mem<u32>(a1 + 32) = P(a2 - mem<u32>(a1 + 4));
      mem<u32>(a1 + 36) = 0;
      mem<u32>(a1 + 40) = 0;
      a1 = call_fn<s32>(mem<u32>(gc<u8>(0x80596CF4)), 1, a1 + 16);
      if ( a1 )
      {
        a1 += mem<u32>(v2 + 4);
        mem<u32>(v2 + 4) = P(a1 % mem<s32>(gc<u8>(0x805961AC)));
      }
    }
  }
  return a1;
}

// 8021DD10 vsSampleUpdates
s32 vsSampleUpdates() {
    s32 result = 0;
    u32 v1 = 0;
    char* v2 = nullptr;
    u8* v3 = nullptr;
    u32 v4 = 0;
    u32 v5 = 0;
    u32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
  result = (s32)(gc<u8>(0x80590000));
  if ( mem<s32>(gc<u8>(0x80596CF4)) )
  {
    v1 = 0;
    v2 = P(P(gc<u8>(0x805961A8)));
    do
    {
      if ( (u8)v2[2824] != 255 )
      {
        result = hwGetVirtualSampleState(v1);
        if ( result )
        {
          v3 = P((u8*)(gc<u8>(0x805961B0)) + 44 * (u8)v2[2824]);
          result = hwGetPos(v1);
          v4 = result;
          if ( v3[2] == 5 )
          {
            result = (613566757 * (u64)(u32)result) >> 32;
            v5 = 14 * (v4 / 0xE);
          }
          else
          {
            v5 = result;
          }
          if ( *v3 == 1 )
          {
            result = vsUpdateBuffer((u32)v3, v5);
          }
          else if ( *v3 && *v3 < 4u )
          {
            if ( ((at<u16>(v3, 18) << 8) & 0xFFFF00 | v3[3]) == hwGetVirtualSampleID(v3[3]) )
            {
              vsUpdateBuffer((u32)v3, v5);
              v6 = at<u32>(v3, 12);
              if ( v4 < v6 )
                v7 = at<u32>(v3, 8) - (mem<s32>(gc<u8>(0x805961AC)) - (v6 - v4));
              else
                v7 = at<u32>(v3, 8) - (v4 - v6);
              at<u32>(v3, 8) = P(v7);
              at<u32>(v3, 12) = P(v4);
              result = v3[3];
              if ( (160 * mem<u16>(mem<s32>(gc<u8>(0x805AC2D8)) + 1112 * result + 530) + 4095) / 4096 > at<u32>(v3, 8) )
              {
                if ( !hwVoiceInStartup(result) )
                {
                  if ( *v3 == 2 )
                  {
                    hwBreak(v3[3]);
                    macSampleEndNotify(mem<s32>(gc<u8>(0x805AC2D8)) + 1112 * v3[3], v11, v10, v9, v8);
                  }
                  else
                  {
                    voiceKill(v3[3]);
                  }
                }
                *v3 = 0;
                result = (s32)(gc<u8>(0x805961A8) + 1 * (v3[3]));
                mem<u8>(result + 2824) = -1;
              }
            }
            else
            {
              *v3 = 0;
              result = (s32)(gc<u8>(0x805961A8) + 1 * (v3[3]));
              mem<u8>(result + 2824) = -1;
            }
          }
        }
      }
      ++v1;
      ++v2;
    }
    while ( v1 < 0x40 );
  }
  return result;
}

// 8021DF20 dataInitStack
s32 dataInitStack(s32 a1, s32 a2) {
  mem<s32>(gc<u8>(0x80596CFC)) = -2;
  mem<s16>(gc<u8>(0x80596D00)) = 0;
  mem<s32>(gc<u8>(0x80597304)) = P(a1);
  mem<s32>(gc<u8>(0x8059730C)) = P(a1);
  mem<s32>(gc<u8>(0x80597308)) = P(a1 + a2);
  mem<s32>(gc<u8>(0x80596CF8)) = 0;
  mem<s32>(gc<u8>(0x805AC390)) = P((s32)(gc<u8>(0x80596CF8)));
  mem<s32>(gc<u8>(0x805AC388)) = 0;
  mem<s32>(gc<u8>(0x805AC38C)) = P((s32)(gc<u8>(0x80596CF8)));
  return a1;
}

// 8021DF60 dataARAMDefaultGetInfo
s32* dataARAMDefaultGetInfo() {
  return P((gc<u8>(0x80597304)));
}

// 8021DF70 InsertData
s32 InsertData(s32 a1, u32* a2, u8 a3, s32 a4, s32 a5, s32 a6, u32* a7) {
    char* m = nullptr;
    char* i = nullptr;
    char* k = nullptr;
    char* j = nullptr;

  if ( a3 == 2 )
  {
    if ( a4 )
    {
      return dataRemoveKeymap(a1 | 0x4000);
    }
    else
    {
      if ( a2 )
      {
        for ( i = (char*)a2 + mem<u32>(a2 + (2)); mem<u32>(i) != -1; i += mem<u32>(i) )
        {
          if ( mem<u16>(reinterpret_cast<u8*>(i) + 4) == ((u16)a1 | 0x4000) )
            goto LABEL_28;
        }
        i = nullptr;
      }
      else
      {
        i = nullptr;
      }
LABEL_28:
      if ( i )
        return dataInsertKeymap(a1 | 0x4000, (s32)(i + 8));
      else
        return dataInsertKeymap(a1 | 0x4000, 0);
    }
  }
  else if ( a3 >= 2u )
  {
    if ( a3 == 4 )
    {
      if ( a4 )
      {
        return dataRemoveCurve(a1);
      }
      else
      {
        if ( a2 )
        {
          for ( j = (char*)a2 + mem<u32>(a2 + (1)); mem<u32>(j) != -1; j += mem<u32>(j) )
          {
            if ( mem<u16>(reinterpret_cast<u8*>(j) + 4) == (u16)a1 )
              goto LABEL_52;
          }
          j = nullptr;
        }
        else
        {
          j = nullptr;
        }
LABEL_52:
        if ( j )
          return dataInsertCurve(a1, (s32)(j + 8));
        else
          return dataInsertCurve(a1, 0);
      }
    }
    else if ( a3 < 4u )
    {
      if ( a4 )
      {
        return dataRemoveLayer(a1 | 0x8000);
      }
      else
      {
        if ( a2 )
        {
          for ( k = (char*)a2 + mem<u32>(a2 + (3)); mem<u32>(k) != -1; k += mem<u32>(k) )
          {
            if ( mem<u16>(reinterpret_cast<u8*>(k) + 4) == ((u16)a1 | 0x8000) )
              goto LABEL_40;
          }
          k = nullptr;
        }
        else
        {
          k = nullptr;
        }
LABEL_40:
        if ( k )
          return dataInsertLayer(a1 | 0x8000, (s32)(k + 12), P(mem<u32>(reinterpret_cast<u8*>(k) + 8)));
        else
          return dataInsertLayer(a1 | 0x8000, 0, 0);
      }
    }
  }
  else if ( a3 )
  {
    if ( a4 )
      return dataRemoveSampleReference(a1, mem<s32>(gc<u8>(0x805AC38C)) + 1548);
    else
      return dataAddSampleReference(a1, mem<s32>(gc<u8>(0x805AC38C)) + 1548, a3, 0, a5, a6, P(a7));
  }
  else if ( a4 )
  {
    return dataRemoveMacro((u16)a1);
  }
  else
  {
    if ( a2 )
    {
      for ( m = (char*)a2 + mem<u32>(a2); mem<u32>(m) != -1; m += mem<u32>(m) )
      {
        if ( mem<u16>(reinterpret_cast<u8*>(m) + 4) == (u16)a1 )
          goto LABEL_16;
      }
      m = nullptr;
    }
    else
    {
      m = nullptr;
    }
LABEL_16:
    if ( m )
      return dataInsertMacro((u16)a1, (s32)(m + 8));
    else
      return dataInsertMacro((u16)a1, 0);
  }
  return a1;
}

// 8021E1FC sndSetSampleDataUploadCallback
s32 sndSetSampleDataUploadCallback(s32 a1, s32 a2) {
  return hwSetSaveSampleCallback(a1, a2);
}

// 8021E21C sndPushGroup
s32 sndPushGroup(s32 a1, u16 a2, s32 a3, u32* a4, u32* a5) {
    s32 v9 = 0;
    s32 i = 0;
    u16* v11 = nullptr;
    s32 v12 = 0;
    u32* v13 = nullptr;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 j = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    u16* v19 = nullptr;
    s32 k = 0;
    s32 v21 = 0;
    s32 v22 = 0;
    u16* v23 = nullptr;
    s32 m = 0;
    s32 v25 = 0;
    s32 v26 = 0;
    u16* v27 = nullptr;
    s32 n = 0;
    s32 v29 = 0;
    s32 v30 = 0;
    u16* v31 = nullptr;
    s32 ii = 0;
    s32 v33 = 0;
    s32 v34 = 0;
    s32 result = 0;
  if ( mem<u8>(gc<u8>(0x805AC2A8)) )
  {
    v9 = mem<s16>(mem<s32>(gc<u8>(0x805AC38C)) + 8);
    if ( v9 < 128 )
    {
      for ( i = a1; mem<u32>(i) != -1; i = a1 + mem<u32>(i) )
      {
        if ( mem<u16>(i + 4) == a2 )
        {
          mem<u32>(mem<s32>(gc<u8>(0x805AC38C)) + 12 * v9 + 12) = P(i);
          mem<u32>(mem<s32>(gc<u8>(0x805AC38C)) + 12 * mem<s16>(mem<s32>(gc<u8>(0x805AC38C)) + 8) + 20) = P(a1);
          mem<u32>(mem<s32>(gc<u8>(0x805AC38C)) + 12 * mem<s16>(mem<s32>(gc<u8>(0x805AC38C)) + 8) + 16) = P(a4);
          v11 = P((u16*)(a1 + mem<u32>(i + 12)));
          hwTransAddr();
          if ( dataInsertSDir((s32)a4, v12) )
          {
            while ( 1 )
            {
              v18 = mem<u16>(v11);
              if ( v18 == 0xFFFF )
                break;
              if ( (v18 & 0x8000) != 0 )
              {
                for ( j = v18 & 0x3FFF; (u16)j <= (u32)mem<u16>(v11 + (1)); ++j )
                  InsertData(j, P(a4), 1u, 0, v15, v14, P(v13));
                v11 += 2;
              }
              else
              {
                v17 = mem<u16>(v11++);
                InsertData(v17, P(a4), 1u, 0, v15, v14, P(v13));
              }
            }
          }
          v19 = P((u16*)(a1 + mem<u32>(i + 8)));
          while ( 1 )
          {
            v22 = mem<u16>(v19);
            if ( v22 == 0xFFFF )
              break;
            if ( (v22 & 0x8000) != 0 )
            {
              for ( k = v22 & 0x3FFF; (u16)k <= (u32)mem<u16>(v19 + (1)); ++k )
                InsertData(k, P(a5), 0, 0, v15, v14, P(v13));
              v19 += 2;
            }
            else
            {
              v21 = mem<u16>(v19++);
              InsertData(v21, P(a5), 0, 0, v15, v14, P(v13));
            }
          }
          v23 = P((u16*)(a1 + mem<u32>(i + 16)));
          while ( 1 )
          {
            v26 = mem<u16>(v23);
            if ( v26 == 0xFFFF )
              break;
            if ( (v26 & 0x8000) != 0 )
            {
              for ( m = v26 & 0x3FFF; (u16)m <= (u32)mem<u16>(v23 + (1)); ++m )
                InsertData(m, P(a5), 4u, 0, v15, v14, P(v13));
              v23 += 2;
            }
            else
            {
              v25 = mem<u16>(v23++);
              InsertData(v25, P(a5), 4u, 0, v15, v14, P(v13));
            }
          }
          v27 = P((u16*)(a1 + mem<u32>(i + 20)));
          while ( 1 )
          {
            v30 = mem<u16>(v27);
            if ( v30 == 0xFFFF )
              break;
            if ( (v30 & 0x8000) != 0 )
            {
              for ( n = v30 & 0x3FFF; (u16)n <= (u32)mem<u16>(v27 + (1)); ++n )
                InsertData(n, P(a5), 2u, 0, v15, v14, P(v13));
              v27 += 2;
            }
            else
            {
              v29 = mem<u16>(v27++);
              InsertData(v29, P(a5), 2u, 0, v15, v14, P(v13));
            }
          }
          v31 = P((u16*)(a1 + mem<u32>(i + 24)));
          while ( 1 )
          {
            v34 = mem<u16>(v31);
            if ( v34 == 0xFFFF )
              break;
            if ( (v34 & 0x8000) != 0 )
            {
              for ( ii = v34 & 0x3FFF; (u16)ii <= (u32)mem<u16>(v31 + (1)); ++ii )
                InsertData(ii, P(a5), 3u, 0, v15, v14, P(v13));
              v31 += 2;
            }
            else
            {
              v33 = mem<u16>(v31++);
              InsertData(v33, P(a5), 3u, 0, v15, v14, P(v13));
            }
          }
          if ( mem<u16>(i + 6) == 1 )
            dataInsertFX(a2, P((u8*)(a1 + mem<u32>(i + 28) + 4)), mem<u16>(a1 + mem<u32>(i + 28)));
          hwSyncSampleMem();
          result = 1;
          ++mem<u16>(mem<s32>(gc<u8>(0x805AC38C)) + 8);
          goto LABEL_52;
        }
      }
    }
  }
  result = 0;
LABEL_52:
  return result;
}

// 8021E568 sndPopGroup
s32 sndPopGroup() {
    s32 v0 = 0;
    s16 v1 = 0;
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    u16* v6 = nullptr;
    u32* v7 = nullptr;
    s32 v8 = 0;
    s32 v9 = 0;
    u16* v10 = nullptr;
    u16* i = nullptr;
    u16* v12 = nullptr;
    u16 j = 0;
    u32* v14 = nullptr;
    s32 v15 = 0;
    s32 v16 = 0;
    u16* v17 = nullptr;
    s32 k = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    u16* v21 = nullptr;
    s32 m = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    u16* v25 = nullptr;
    s32 n = 0;
    s32 v27 = 0;
    s32 v28 = 0;
    u16* v29 = nullptr;
    s32 ii = 0;
    s32 v31 = 0;
    s32 v32 = 0;
  v0 = mem<s32>(gc<u8>(0x805AC38C));
  v1 = mem<u16>(mem<s32>(gc<u8>(0x805AC38C)) + 8) - 1;
  mem<u16>(mem<s32>(gc<u8>(0x805AC38C)) + 8) = P(v1);
  v2 = 12 * v1;
  v3 = 12 * mem<s16>(v0 + 8);
  v4 = mem<u32>(v0 + v2 + 12);
  v5 = mem<u32>(v0 + v3 + 20);
  v6 = P(mem<u32>(v0 + v3 + 16));
  hwDisableIrq();
  if ( mem<u16>(v4 + 6) == 1 )
    s3dKillEmitterByFXID(v5 + mem<u32>(v4 + 28) + 4, mem<u16>(v5 + mem<u32>(v4 + 28)));
  else
    seqKillInstancesByGroupID(mem<u16>(v4 + 4));
  synthKillVoicesByMacroReferences(P((u16*)(v5 + mem<u32>(v4 + 8))));
  synthKillVoicesBySampleReferences(P((u16*)(v5 + mem<u32>(v4 + 12))));
  hwEnableIrq();
  v10 = P((u16*)(v5 + mem<u32>(v4 + 12)));
  if ( mem<u16>(v10) != 0xFFFF )
  {
    for ( i = (u16*)(v5 + mem<u32>(v4 + 12)); mem<u16>(i) != 0xFFFF; ++i )
      ;
    v12 = P(i - 1);
    while ( v12 >= v10 )
    {
      if ( v12 == v10 || (mem<u16>(v12 - (1)) & 0x8000) == 0 )
      {
        InsertData(mem<u16>(v12--), nullptr, 1u, 1, v9, v8, P(v7));
      }
      else
      {
        for ( j = mem<u16>(v12); (s16)j >= (mem<u16>(v12 - (1)) & 0x3FFF); --j )
          InsertData(j, nullptr, 1u, 1, v9, v8, P(v7));
        v12 -= 2;
      }
    }
  }
  dataRemoveSDir(P(v6));
  v17 = P((u16*)(v5 + mem<u32>(v4 + 8)));
  while ( 1 )
  {
    v20 = mem<u16>(v17);
    if ( v20 == 0xFFFF )
      break;
    if ( (v20 & 0x8000) != 0 )
    {
      for ( k = v20 & 0x3FFF; (u16)k <= (u32)mem<u16>(v17 + (1)); ++k )
        InsertData(k, nullptr, 0, 1, v16, v15, P(v14));
      v17 += 2;
    }
    else
    {
      v19 = mem<u16>(v17++);
      InsertData(v19, nullptr, 0, 1, v16, v15, P(v14));
    }
  }
  v21 = P((u16*)(v5 + mem<u32>(v4 + 16)));
  while ( 1 )
  {
    v24 = mem<u16>(v21);
    if ( v24 == 0xFFFF )
      break;
    if ( (v24 & 0x8000) != 0 )
    {
      for ( m = v24 & 0x3FFF; (u16)m <= (u32)mem<u16>(v21 + (1)); ++m )
        InsertData(m, nullptr, 4u, 1, v16, v15, P(v14));
      v21 += 2;
    }
    else
    {
      v23 = mem<u16>(v21++);
      InsertData(v23, nullptr, 4u, 1, v16, v15, P(v14));
    }
  }
  v25 = P((u16*)(v5 + mem<u32>(v4 + 20)));
  while ( 1 )
  {
    v28 = mem<u16>(v25);
    if ( v28 == 0xFFFF )
      break;
    if ( (v28 & 0x8000) != 0 )
    {
      for ( n = v28 & 0x3FFF; (u16)n <= (u32)mem<u16>(v25 + (1)); ++n )
        InsertData(n, nullptr, 2u, 1, v16, v15, P(v14));
      v25 += 2;
    }
    else
    {
      v27 = mem<u16>(v25++);
      InsertData(v27, nullptr, 2u, 1, v16, v15, P(v14));
    }
  }
  v29 = P((u16*)(v5 + mem<u32>(v4 + 24)));
  while ( 1 )
  {
    v32 = mem<u16>(v29);
    if ( v32 == 0xFFFF )
      break;
    if ( (v32 & 0x8000) != 0 )
    {
      for ( ii = v32 & 0x3FFF; (u16)ii <= (u32)mem<u16>(v29 + (1)); ++ii )
        InsertData(ii, nullptr, 3u, 1, v16, v15, P(v14));
      v29 += 2;
    }
    else
    {
      v31 = mem<u16>(v29++);
      InsertData(v31, nullptr, 3u, 1, v16, v15, P(v14));
    }
  }
  if ( mem<u16>(v4 + 6) == 1 )
    dataRemoveFX(mem<u16>(v4 + 4));
  return 1;
}

// 8021E8B8 seqPlaySong
s32 seqPlaySong(u16 a1, u16 a2, u32* a3, s32 a4, char a5, char a6) {
    s32 i = 0;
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
    u8* j = nullptr;
    s32 started = 0;
    s32 result = 0;
    s32 v25 = 0;
  for ( i = mem<s32>(gc<u8>(0x805AC390)); ; i = mem<u32>(i) )
  {
    if ( !i )
    {
      result = -1;
      goto LABEL_19;
    }
    v11 = i;
    v12 = 0;
    v13 = mem<s16>(i + 8);
    if ( v13 > 0 )
      break;
LABEL_16:
    ;
  }
  while ( mem<u16>(mem<u32>(v11 + 12) + 4) != a1 )
  {
    v11 += 12;
    ++v12;
    if ( !--v13 )
      goto LABEL_16;
  }
  v14 = i + 12 * v12;
  v15 = mem<u32>(v14 + 12);
  if ( mem<u16>(v15 + 6) )
  {
    result = -1;
  }
  else
  {
    v16 = mem<u32>(v14 + 20);
    v17 = a2;
    v18 = mem<u32>(v15 + 28);
    v19 = mem<u32>(v15 + 32);
    v20 = v16 + v18;
    v21 = v16 + v19;
    for ( j = (u8*)(v16 + mem<u32>(v15 + 36)); ; j += 84 )
    {
      v25 = mem<u16>(j);
      if ( v25 == 0xFFFF )
      {
        result = -1;
        goto LABEL_19;
      }
      if ( v25 == v17 )
        break;
    }
    if ( a5 )
    {
      started = seqStartPlay(v16 + v18, v16 + v19, P(j), P(a3), a4, a6, a1);
    }
    else
    {
      hwDisableIrq();
      started = seqStartPlay(v20, v21, P(j), P(a3), a4, a6, a1);
      hwEnableIrq();
    }
    result = started;
  }
LABEL_19:
  return result;
}

// 8021EA0C sndSeqPlayEx
s32 sndSeqPlayEx(u16 a1, u16 a2, u32* a3, s32 a4, char a5) {
    s32 i = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    u8* j = nullptr;
    s32 started = 0;
    s32 v20 = 0;
  for ( i = mem<s32>(gc<u8>(0x805AC390)); ; i = mem<u32>(i) )
  {
    if ( !i )
    {
      started = -1;
      goto LABEL_16;
    }
    v10 = i;
    v11 = 0;
    v12 = mem<s16>(i + 8);
    if ( v12 > 0 )
      break;
LABEL_13:
    ;
  }
  while ( mem<u16>(mem<u32>(v10 + 12) + 4) != a1 )
  {
    v10 += 12;
    ++v11;
    if ( !--v12 )
      goto LABEL_13;
  }
  v13 = i + 12 * v11;
  v14 = mem<u32>(v13 + 12);
  if ( mem<u16>(v14 + 6) )
  {
    started = -1;
  }
  else
  {
    v15 = mem<u32>(v13 + 20);
    v16 = v15 + mem<u32>(v14 + 28);
    v17 = v15 + mem<u32>(v14 + 32);
    for ( j = (u8*)(v15 + mem<u32>(v14 + 36)); ; j += 84 )
    {
      v20 = mem<u16>(j);
      if ( v20 == 0xFFFF )
        break;
      if ( v20 == a2 )
      {
        hwDisableIrq();
        started = seqStartPlay(v16, v17, P(j), P(a3), a4, a5, a1);
        hwEnableIrq();
        goto LABEL_16;
      }
    }
    started = -1;
  }
LABEL_16:
  return started;
}

// 8021EB30 salInitDspCtrl
s32 salInitDspCtrl(char a1, char a2, u32 a3) {
    u32 v4 = 0;
    u32 v5 = 0;
    s32 v6 = 0;
    u32 v7 = 0;
    s32 v8 = 0;
    u32 v9 = 0;
    char* v10 = nullptr;
    u8* v11 = nullptr;
    u8* v13 = nullptr;

  mem<u8>(gc<u8>(0x805AC402)) = P(a1);
  mem<u8>(gc<u8>(0x805AC401)) = P(a2);
  mem<s32>(gc<u8>(0x805AC398)) = P(aramGetZeroBuffer());
  mem<s32>(gc<u8>(0x805AC3B8)) = P((s32)salMallocPhysical(0x800u));
  if ( !mem<s32>(gc<u8>(0x805AC3B8)) )
    return 0;
  v4 = P(salMallocPhysical(0x280u));
  mem<s32>(gc<u8>(0x805AC3C8)) = P((s32)v4);
  if ( !v4 )
    return 0;
  gc_memset((s32)v4, 0, 0x280u);
  DCFlushRange(P((void *)mem<s32>(gc<u8>(0x805AC3C8))), 0x280u);
  mem<s32>(gc<u8>(0x805AC3D0)) = P((s32)salMalloc(248 * (u8)mem<u8>(gc<u8>(0x805AC402))));
  if ( !mem<s32>(gc<u8>(0x805AC3D0)) )
    return 0;
  v5 = P(salMallocPhysical((u8)mem<u8>(gc<u8>(0x805AC402)) << 6));
  mem<s32>(gc<u8>(0x805AC3CC)) = P((s32)v5);
  if ( !v5 )
    return 0;
  DCInvalidateRange(P(v5), (u8)mem<u8>(gc<u8>(0x805AC402)) << 6);
  v6 = mem<s32>(gc<u8>(0x805AC3CC));
  v7 = 0;
  v8 = 0;
  while ( v7 < (u8)mem<u8>(gc<u8>(0x805AC402)) )
  {
    mem<u8>(mem<s32>(gc<u8>(0x805AC3D0)) + v8 + 240) = 0;
    mem<u8>(mem<s32>(gc<u8>(0x805AC3D0)) + v8 + 241) = 0;
    mem<u8>(mem<s32>(gc<u8>(0x805AC3D0)) + v8 + 242) = 0;
    mem<u8>(mem<s32>(gc<u8>(0x805AC3D0)) + v8 + 232) = -1;
    mem<u8>(mem<s32>(gc<u8>(0x805AC3D0)) + v8 + 233) = -1;
    mem<u8>(mem<s32>(gc<u8>(0x805AC3D0)) + v8 + 234) = -1;
    mem<u8>(mem<s32>(gc<u8>(0x805AC3D0)) + v8 + 235) = -1;
    mem<u32>(mem<s32>(gc<u8>(0x805AC3D0)) + v8) = P(salMallocPhysical(0xC4u));
    gc_memset(P(mem<u32>(mem<s32>(gc<u8>(0x805AC3D0)) + v8)), 0, 0xC4u);
    mem<u32>(mem<s32>(gc<u8>(0x805AC3D0)) + v8 + 4) = P(salMallocPhysical(0x80u));
    mem<u32>(mem<u32>(mem<s32>(gc<u8>(0x805AC3D0)) + v8) + 4) = P(mem<u32>(mem<s32>(gc<u8>(0x805AC3D0)) + v8));
    mem<u32>(mem<u32>(mem<s32>(gc<u8>(0x805AC3D0)) + v8) + 78) = P(mem<u32>(mem<s32>(gc<u8>(0x805AC3D0)) + v8 + 4));
    mem<u32>(mem<u32>(mem<s32>(gc<u8>(0x805AC3D0)) + v8) + 56) = P(v6);
    mem<u32>(mem<s32>(gc<u8>(0x805AC3D0)) + v8 + 8) = P(v6);
    v6 += 64;
    mem<u32>(mem<s32>(gc<u8>(0x805AC3D0)) + v8 + 236) = -1;
    DCStoreRangeNoSync(P(mem<u32>(mem<s32>(gc<u8>(0x805AC3D0)) + v8)), 196);
    mem<u32>(mem<s32>(gc<u8>(0x805AC3D0)) + v8 + 36) = 0;
    ++v7;
    mem<u32>(mem<s32>(gc<u8>(0x805AC3D0)) + v8 + 40) = 0;
    mem<u32>(mem<s32>(gc<u8>(0x805AC3D0)) + v8 + 44) = 0;
    mem<u32>(mem<s32>(gc<u8>(0x805AC3D0)) + v8 + 48) = 0;
    mem<u32>(mem<s32>(gc<u8>(0x805AC3D0)) + v8 + 52) = 0;
    v8 += 248;
  }
  v9 = 0;
  v10 = P((char*)(gc<u8>(0x80597310)));
  while ( v9 < (u8)mem<u8>(gc<u8>(0x805AC401)) )
  {
    v10[80] = 0;
    v11 = P(salMallocPhysical(0x36u));
    mem<u32>(v10) = v11;
    if ( !v11 )
      return 0;
    v13 = P(salMallocPhysical(0x3C00u));
    mem<u32>(reinterpret_cast<u8*>(v10) + 40) = P(v13);
    if ( !v13 )
      return 0;
    gc_memset(P(mem<u32>(reinterpret_cast<u8*>(v10) + 40)), 0, 0x3C00u);
    DCFlushRangeNoSync(P(mem<u32>(reinterpret_cast<u8*>(v10) + 40)), 15360);
    mem<u32>(reinterpret_cast<u8*>(v10) + 44) = P(mem<u32>(reinterpret_cast<u8*>(v10) + 40) + 1920);
    mem<u32>(reinterpret_cast<u8*>(v10) + 48) = P(mem<u32>(reinterpret_cast<u8*>(v10) + 44) + 1920);
    mem<u32>(reinterpret_cast<u8*>(v10) + 52) = P(mem<u32>(reinterpret_cast<u8*>(v10) + 48) + 1920);
    mem<u32>(reinterpret_cast<u8*>(v10) + 56) = P(mem<u32>(reinterpret_cast<u8*>(v10) + 52) + 1920);
    mem<u32>(reinterpret_cast<u8*>(v10) + 60) = P(mem<u32>(reinterpret_cast<u8*>(v10) + 56) + 1920);
    mem<u32>(reinterpret_cast<u8*>(v10) + 64) = P(mem<u32>(reinterpret_cast<u8*>(v10) + 60) + 1920);
    mem<u32>(reinterpret_cast<u8*>(v10) + 68) = P(mem<u32>(reinterpret_cast<u8*>(v10) + 64) + 1920);
    gc_memset(mem<u32>(v10), 0, 0x36u);
    mem<u32>(reinterpret_cast<u8*>(v10) + 12) = 0;
    mem<u32>(reinterpret_cast<u8*>(v10) + 8) = 0;
    mem<u32>(reinterpret_cast<u8*>(v10) + 4) = 0;
    mem<u32>(reinterpret_cast<u8*>(v10) + 24) = 0;
    mem<u32>(reinterpret_cast<u8*>(v10) + 20) = 0;
    mem<u32>(reinterpret_cast<u8*>(v10) + 16) = 0;
    mem<u32>(reinterpret_cast<u8*>(v10) + 36) = 0;
    mem<u32>(reinterpret_cast<u8*>(v10) + 32) = 0;
    mem<u32>(reinterpret_cast<u8*>(v10) + 28) = 0;
    DCFlushRangeNoSync(P(mem<u32>(v10)), 54);
    v10 += 188;
    ++v9;
  }
  salActivateStudio(0, 1, (-a3 | a3) >> 31);
  mem<s32>(gc<u8>(0x805AC3C4)) = P((s32)salMallocPhysical(0x100u));
  if ( !mem<s32>(gc<u8>(0x805AC3C4)) )
    return 0;
  salInitHRTFBuffer();
  return 1;
}

// 8021EEE4 salInitHRTFBuffer
s32 salInitHRTFBuffer() {
  gc_memset(mem<s32>(gc<u8>(0x805AC3C4)), 0, 0x100u);
  { DCFlushRangeNoSync(P(mem<s32>(gc<u8>(0x805AC3C4))), 256); return 0; }
}

// 8021EF1C salExitDspCtrl
s32 salExitDspCtrl(s32 a1, s32 a2, s32 a3) {
    u8 i = 0;
    s32 v4 = 0;
    u8 j = 0;
    u32* v6 = nullptr;

  salFree(P((void *)mem<s32>(gc<u8>(0x805AC3C4))));
  for ( i = 0; i < (u32)(u8)mem<u8>(gc<u8>(0x805AC402)); ++i )
  {
    v4 = 248 * i;
    salFree(P(mem<u32>(mem<s32>(gc<u8>(0x805AC3D0)) + v4)));
    salFree(P(mem<u32>(mem<s32>(gc<u8>(0x805AC3D0)) + v4 + 4)));
  }
  for ( j = 0; j < (u32)(u8)mem<u8>(gc<u8>(0x805AC401)); ++j )
  {
    v6 = P((void **)((char*)(gc<u8>(0x80597310)) + 188 * j));
    salFree(P(mem<u32>(v6)));
    salFree(P(mem<u32>(v6 + (10))));
  }
  salFree(P((void *)mem<s32>(gc<u8>(0x805AC3CC))));
  salFree(P((void *)mem<s32>(gc<u8>(0x805AC3D0))));
  salFree(P((void *)mem<s32>(gc<u8>(0x805AC3C8))));
  salFree(P((void *)mem<s32>(gc<u8>(0x805AC3B8))));
  return 1;
}

// 8021EFFC salActivateStudio
char* salActivateStudio(u8 a1, char a2, s32 a3) {
    s32 v3 = 0;
    u32* v6 = nullptr;
    char* result = nullptr;

  v3 = 188 * a1;
  gc_memset(P(mem<u32>((char*)(gc<u8>(0x80597338)) + v3)), 0, 0x3C00u);
  DCFlushRangeNoSync(P(mem<u32>((char*)(gc<u8>(0x80597338)) + v3)), 15360);
  gc_memset(P(mem<u32>((char*)(gc<u8>(0x80597310)) + v3)), 0, 0x36u);
  v6 = P((u32*)((char*)(gc<u8>(0x80597310)) + v3));
  mem<u32>(v6 + (3)) = 0;
  mem<u32>(v6 + (2)) = 0;
  mem<u32>(v6 + (1)) = 0;
  mem<u32>(v6 + (6)) = 0;
  mem<u32>(v6 + (5)) = 0;
  mem<u32>(v6 + (4)) = 0;
  mem<u32>(v6 + (9)) = 0;
  mem<u32>(v6 + (8)) = 0;
  mem<u32>(v6 + (7)) = 0;
  DCFlushRangeNoSync(P(mem<u32>((char*)(gc<u8>(0x80597310)) + v3)), 54);
  gc_memset(P(mem<u32>((char*)(gc<u8>(0x80597340)) + v3)), 0, 0x780u);
  DCFlushRangeNoSync(P(mem<u32>((char*)(gc<u8>(0x80597340)) + v3)), 1920);
  gc_memset(P(mem<u32>((char*)(gc<u8>(0x8059734C)) + v3)), 0, 0x780u);
  DCFlushRangeNoSync(P(mem<u32>((char*)(gc<u8>(0x8059734C)) + v3)), 1920);
  result = P((char*)(gc<u8>(0x80597310)) + v3);
  mem<u32>(reinterpret_cast<u8*>(result) + 72) = 0;
  mem<u32>(reinterpret_cast<u8*>(result) + 76) = 0;
  result[80] = 1;
  result[81] = a2;
  result[82] = 0;
  mem<u32>(reinterpret_cast<u8*>(result) + 84) = P(a3);
  mem<u32>(reinterpret_cast<u8*>(result) + 176) = 0;
  mem<u32>(reinterpret_cast<u8*>(result) + 172) = 0;
  return result;
}

// 8021F14C salCheckVolErrorAndResetDelta
s32 salCheckVolErrorAndResetDelta(u16* a1, u16* a2, u16* a3, u16 a4, s32 a5, s16 a6) {
    s32 v6 = 0;
    s16 v7 = 0;
    s32 v8 = 0;
    s32 v10 = 0;

  v6 = (u16)mem<u16>(a3);
  if ( a4 == v6 )
  {
LABEL_15:
    mem<u16>(a2) = 0;
    return 0;
  }
  v7 = a4 - v6;
  if ( (s16)(a4 - v6) >= 32 && v7 < 160 )
  {
    v8 = v7 >> 5;
    if ( v8 < 5 )
      mem<u16>(a5 + 2 * v8) |= a6;
    mem<u16>(a2) = 1;
    mem<u16>(a3) += 32 * v8;
    return 1;
  }
  if ( v7 > -32 || v7 <= -160 )
  {
    if ( !a4 && v7 > -32 )
    {
      mem<u16>(a3) = 0;
      mem<u16>(a1) = 0;
    }
    goto LABEL_15;
  }
  v10 = -v7 >> 5;
  if ( (s16)v10 < 5 )
    mem<u16>(a5 + 2 * (s16)v10) |= a6;
  mem<u16>(a2) = -1;
  mem<u16>(a3) -= 32 * v10;
  return 1;
}

// 8021F240 sal_setup_dspvol
s32 sal_setup_dspvol(u16* a1, u16* a2, s16 a3) {
    u32 v3 = 0;
    s32 result = 0;

  v3 = (s32)((u64)(1717986919LL * (a3 - (s16)mem<u16>(a2))) >> 32) >> 6;
  mem<u16>(a1) = P(v3 + (v3 >> 31));
  v3 = set_loword(P(v3), mem<u16>(a1));
  result = mem<u16>(a2);
  mem<u16>(a2) = P(result + 160 * v3);
  return result;
}

// 8021F288 sal_update_hostplayinfo
u32* sal_update_hostplayinfo(u32* a1) {
    u32 v1 = 0;
    u32 v2 = 0;

  if ( !mem<u32>(a1 + (35)) )
  {
    if ( mem<u16>(mem<u32>(a1) + 8) == 2 )
      v1 = 0x200000;
    else
      v1 = 32 * mem<u32>(a1 + (57));
    v2 = mem<u32>(a1 + (56));
    mem<u32>(a1 + (56)) = P(v2 + (v1 << 16));
    if ( v2 <= mem<u32>(a1 + (56)) )
      mem<u32>(a1 + (55)) += hiword(v1);
    else
      mem<u32>(a1 + (55)) += hiword(v1) + 1;
  }
  return a1;
}

// 8021F2FC DoDepopFade
s32 DoDepopFade(s32* a1, s16* a2, s32* a3) {
    s32 v3 = 0;
    s16 v4 = 0;
    u32 v5 = 0;
    s16 v6 = 0;
    u32 v7 = 0;
    s32 result = 0;

  v3 = mem<s32>(a3);
  if ( mem<s32>(a3) > -160 )
  {
    if ( v3 < 160 )
    {
      mem<s16>(a2) = 0;
    }
    else
    {
      if ( v3 < 3200 )
      {
        v7 = (s32)((u64)(1717986919LL * -v3) >> 32) >> 6;
        v6 = v7 + (v7 >> 31);
      }
      else
      {
        v6 = -20;
      }
      mem<s16>(a2) = P(v6);
    }
  }
  else
  {
    if ( v3 > -3200 )
    {
      v5 = (s32)((u64)(1717986919LL * -v3) >> 32) >> 6;
      v4 = v5 + (v5 >> 31);
    }
    else
    {
      v4 = 20;
    }
    mem<s16>(a2) = P(v4);
  }
  mem<s32>(a1) = P(mem<s32>(a3));
  result = mem<s32>(a3);
  mem<s32>(a3) += 160 * mem<s16>(a2);
  return result;
}

// 8021F3A8 HandleDepopVoice
u32* HandleDepopVoice(u32* a1, u8* a2) {
    u16* v2 = nullptr;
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
    s16 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;

  a2[241] = 0;
  mem<u16>(mem<u32>(a2) + 14) = 0;
  v2 = P(mem<u32>(a2));
  if ( (mem<u16>(v2 + (6)) & 1) != 0 )
  {
    v3 = 0x7FFFFF;
    mem<u32>(a1 + (1)) += (s16)mem<u16>(v2 + (41));
    v4 = mem<u32>(a1 + (1));
    if ( v4 <= 0x7FFFFF )
    {
      v3 = -8388607;
      if ( v4 >= -8388607 )
        v3 = mem<u32>(a1 + (1));
    }
    mem<u32>(a1 + (1)) = P(v3);
  }
  if ( (mem<u16>(v2 + (6)) & 2) != 0 )
  {
    v5 = 0x7FFFFF;
    mem<u32>(a1 + (2)) += (s16)mem<u16>(v2 + (44));
    v6 = mem<u32>(a1 + (2));
    if ( v6 <= 0x7FFFFF )
    {
      v5 = -8388607;
      if ( v6 >= -8388607 )
        v5 = mem<u32>(a1 + (2));
    }
    mem<u32>(a1 + (2)) = P(v5);
  }
  if ( (mem<u16>(v2 + (6)) & 4) != 0 )
  {
    v7 = 0x7FFFFF;
    mem<u32>(a1 + (3)) += (s16)mem<u16>(v2 + (47));
    v8 = mem<u32>(a1 + (3));
    if ( v8 <= 0x7FFFFF )
    {
      v7 = -8388607;
      if ( v8 >= -8388607 )
        v7 = mem<u32>(a1 + (3));
    }
    mem<u32>(a1 + (3)) = P(v7);
  }
  if ( (mem<u16>(v2 + (6)) & 0x10) != 0 )
  {
    v9 = 0x7FFFFF;
    mem<u32>(a1 + (4)) += (s16)mem<u16>(v2 + (42));
    v10 = mem<u32>(a1 + (4));
    if ( v10 <= 0x7FFFFF )
    {
      v9 = -8388607;
      if ( v10 >= -8388607 )
        v9 = mem<u32>(a1 + (4));
    }
    mem<u32>(a1 + (4)) = P(v9);
  }
  if ( (mem<u16>(v2 + (6)) & 0x20) != 0 )
  {
    v11 = 0x7FFFFF;
    mem<u32>(a1 + (5)) += (s16)mem<u16>(v2 + (45));
    v12 = mem<u32>(a1 + (5));
    if ( v12 <= 0x7FFFFF )
    {
      v11 = -8388607;
      if ( v12 >= -8388607 )
        v11 = mem<u32>(a1 + (5));
    }
    mem<u32>(a1 + (5)) = P(v11);
  }
  if ( (mem<u16>(v2 + (6)) & 0x80) != 0 )
  {
    v13 = 0x7FFFFF;
    mem<u32>(a1 + (6)) += (s16)mem<u16>(v2 + (48));
    v14 = mem<u32>(a1 + (6));
    if ( v14 <= 0x7FFFFF )
    {
      v13 = -8388607;
      if ( v14 >= -8388607 )
        v13 = mem<u32>(a1 + (6));
    }
    mem<u32>(a1 + (6)) = P(v13);
  }
  if ( (mem<u16>(v2 + (6)) & 0x200) != 0 )
  {
    v15 = 0x7FFFFF;
    mem<u32>(a1 + (7)) += (s16)mem<u16>(v2 + (43));
    v16 = mem<u32>(a1 + (7));
    if ( v16 <= 0x7FFFFF )
    {
      v15 = -8388607;
      if ( v16 >= -8388607 )
        v15 = mem<u32>(a1 + (7));
    }
    mem<u32>(a1 + (7)) = P(v15);
  }
  if ( (mem<u16>(v2 + (6)) & 0x400) != 0 )
  {
    v17 = 0x7FFFFF;
    mem<u32>(a1 + (8)) += (s16)mem<u16>(v2 + (46));
    v18 = mem<u32>(a1 + (8));
    if ( v18 <= 0x7FFFFF )
    {
      v17 = -8388607;
      if ( v18 >= -8388607 )
        v17 = mem<u32>(a1 + (8));
    }
    mem<u32>(a1 + (8)) = P(v17);
  }
  if ( (mem<u16>(v2 + (6)) & 0x1000) != 0 )
  {
    v19 = mem<u16>(v2 + (49));
    v20 = 0x7FFFFF;
    mem<u32>(a1 + (9)) += v19;
    v21 = mem<u32>(a1 + (9));
    if ( v21 <= 0x7FFFFF )
    {
      v20 = -8388607;
      if ( v21 >= -8388607 )
        v20 = mem<u32>(a1 + (9));
    }
    mem<u32>(a1 + (9)) = P(v20);
  }
  return a1;
}

// 8021F6B4 SortVoices
s32 SortVoices(s32 a1, s32 a2, s32 a3) {
    s32 v4 = 0;
    s32* v5 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32* v9 = nullptr;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32* v15 = nullptr;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    u32* v19 = nullptr;
    s32 v20 = 0;
    s32 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    s32 v25 = 0;
    s32 v26 = 0;
    s32 v27 = 0;
    s32 v28 = 0;
    u32* v29 = nullptr;
    s32 v30 = 0;
    s32 v31 = 0;
    s32 v32 = 0;
  v4 = a1;
  if ( a2 < a3 )
  {
    v5 = P((s32*)(a1 + 4 * a2));
    v6 = 4 * ((a2 + a3) / 2);
    v7 = mem<s32>(v5);
    v8 = a2;
    v9 = P(v5);
    v10 = a1 + 4 * (a2 + 1);
    mem<s32>(v5) = P(mem<u32>(a1 + v6));
    mem<u32>(a1 + v6) = P(v7);
    v11 = a3 - a2;
    if ( a2 + 1 <= a3 )
    {
      do
      {
        if ( mem<u32>(mem<u32>(v10) + 28) < mem<u32>(mem<s32>(v5) + 28) )
        {
          v12 = mem<s32>(v9 + (1));
          ++v8;
          mem<s32>(++v9) = P(mem<u32>(v10));
          mem<u32>(v10) = v12;
        }
        v10 += 4;
        --v11;
      }
      while ( v11 );
    }
    v13 = 4 * v8;
    v14 = v8 - 1;
    v15 = P((s32*)(a1 + 4 * v8));
    a1 = mem<s32>(v5);
    mem<s32>(v5) = P(mem<s32>(v15));
    mem<s32>(v15) = P(a1);
    if ( a2 < v8 - 1 )
    {
      v16 = mem<s32>(v5);
      v17 = 4 * ((v8 + a2 - 1) / 2);
      v18 = a2;
      v19 = P((u32*)(v4 + 4 * a2));
      v20 = v4 + 4 * (a2 + 1);
      mem<s32>(v5) = P(mem<u32>(v4 + v17));
      mem<u32>(v4 + v17) = P(v16);
      v21 = v14 - a2;
      if ( a2 + 1 <= v14 )
      {
        do
        {
          if ( mem<u32>(mem<u32>(v20) + 28) < mem<u32>(mem<s32>(v5) + 28) )
          {
            v22 = mem<u32>(v19 + (1));
            ++v18;
            mem<u32>(++v19) = P(mem<u32>(v20));
            mem<u32>(v20) = v22;
          }
          v20 += 4;
          --v21;
        }
        while ( v21 );
      }
      v23 = mem<s32>(v5);
      mem<s32>(v5) = P(mem<u32>(v4 + 4 * v18));
      mem<u32>(v4 + 4 * v18) = P(v23);
      SortVoices(v4, a2, v18 - 1);
      a1 = SortVoices(v4, v18 + 1, v8 - 1);
    }
    v24 = v8 + 1;
    if ( v8 + 1 < a3 )
    {
      v25 = v4 + v13;
      v26 = mem<u32>(v4 + v13 + 4);
      v27 = 4 * ((v8 + a3 + 1) / 2);
      v28 = v4 + 4 * (v8 + 2);
      mem<u32>(v4 + v13 + 4) = P(mem<u32>(v4 + v27));
      v29 = P((u32*)(v4 + 4 * v24));
      mem<u32>(v4 + v27) = P(v26);
      v30 = a3 + 1 - (v8 + 2);
      if ( v8 + 2 <= a3 )
      {
        do
        {
          if ( mem<u32>(mem<u32>(v28) + 28) < mem<u32>(mem<s32>(v15 + (1)) + 28) )
          {
            v31 = mem<u32>(v29 + (1));
            ++v24;
            mem<u32>(++v29) = P(mem<u32>(v28));
            mem<u32>(v28) = v31;
          }
          v28 += 4;
          --v30;
        }
        while ( v30 );
      }
      v32 = mem<u32>(v25 + 4);
      mem<u32>(v25 + 4) = P(mem<u32>(v4 + 4 * v24));
      mem<u32>(v4 + 4 * v24) = P(v32);
      SortVoices(v4, v8 + 1, v24 - 1);
      a1 = SortVoices(v4, v24 + 1, a3);
    }
  }
  return a1;
}

// 8021F90C salBuildCommandList
s32 salBuildCommandList(s32 a1, u32 a2) {
    BeFrame frame_(128);  // original stack layout
    auto v121 = frame_.ref<s16>(12);
    auto v122 = frame_.ref<s16>(14);
    auto v123 = frame_.array<u16>(16);
    auto v124 = frame_.ref<s32>(28);
    auto v125 = frame_.ref<s32>(32);
    auto i = frame_.ref<u8>(36);
    auto v127 = frame_.ref<u32>(40);
    u32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    u32 v5 = 0;
    u32 v6 = 0;
    char* v7 = nullptr;
    s32 j = 0;
    s32 v9 = 0;
    s32 k = 0;
    u16* v11 = nullptr;
    s32 v12 = 0;
    u32 v13 = 0;
    s16 v14 = 0;
    char* v15 = nullptr;
    u32 v16 = 0;
    s16 v17 = 0;
    s16 v18 = 0;
    s32 v19 = 0;
    u32* v20 = nullptr;
    u16* v21 = nullptr;
    s32 v22 = 0;
    s32 v23 = 0;
    char* v24 = nullptr;
    s32 v25 = 0;
    s32 v26 = 0;
    s32 v27 = 0;
    s32 v28 = 0;
    s32 v29 = 0;
    s32 v30 = 0;
    s32 v31 = 0;
    s32 v32 = 0;
    u32 v33 = 0;
    s32 v34 = 0;
    s32 v35 = 0;
    s32 v36 = 0;
    s32 v37 = 0;
    s32 v38 = 0;
    u32 v39 = 0;
    u32 v40 = 0;
    s32 v41 = 0;
    u32 v42 = 0;
    s32 v43 = 0;
    s32 v44 = 0;
    s32 v45 = 0;
    s32 v46 = 0;
    s32 v47 = 0;
    s32 v48 = 0;
    s16 v49 = 0;
    s16 v50 = 0;
    s16 v51 = 0;
    s16 v52 = 0;
    s16 v53 = 0;
    s16 v54 = 0;
    s16 v55 = 0;
    s16 v56 = 0;
    s16 v57 = 0;
    s32 v58 = 0;
    s32 v59 = 0;
    u32 v60 = 0;
    u32 v61 = 0;
    s32 v62 = 0;
    s16 v63 = 0;
    s16 v64 = 0;
    s32 v65 = 0;
    s16 v66 = 0;
    s16 v67 = 0;
    s16 v68 = 0;
    s16 v69 = 0;
    s16 v70 = 0;
    s32 v71 = 0;
    s16 v72 = 0;
    s16 v73 = 0;
    s16 v74 = 0;
    s16 v75 = 0;
    s32 v76 = 0;
    s16 v77 = 0;
    s16 v78 = 0;
    s32 v79 = 0;
    s32 v80 = 0;
    s32 v81 = 0;
    s32 v82 = 0;
    s16 v83 = 0;
    s32 v84 = 0;
    u16* v85 = nullptr;
    s32 m = 0;
    s32 v87 = 0;
    s32 n = 0;
    s32 v89 = 0;
    s32 v90 = 0;
    s32 v91 = 0;
    s32 v92 = 0;
    s32 v93 = 0;
    s32 v94 = 0;
    char* v95 = nullptr;
    u8* v96 = nullptr;
    u8 ii = 0;
    char* v98 = nullptr;
    s32 jj = 0;
    s32 v100 = 0;
    s16 v101 = 0;
    s16 v102 = 0;
    u16* v103 = nullptr;
    s32 v104 = 0;
    s16 v105 = 0;
    s16 v106 = 0;
    s16 v107 = 0;
    s16 v108 = 0;
    s32 v109 = 0;
    s32* v110 = nullptr;
    s16* v111 = nullptr;
    s16 v112 = 0;
    u8 v113 = 0;
    char* v114 = nullptr;
    s16 v115 = 0;
    s16 v116 = 0;
    s16 v117 = 0;
    u16* v118 = nullptr;
    s32 result = 0;
  mem<s32>(gc<u8>(0x805AC39C)) = 0;
  mem<s32>(gc<u8>(0x805AC3B0)) = P(mem<s32>(gc<u8>(0x805AC3B8)));
  mem<s32>(gc<u8>(0x805AC3A8)) = P(mem<s32>(gc<u8>(0x805AC3B8)));
  mem<s32>(gc<u8>(0x805AC3AC)) = P(mem<s32>(gc<u8>(0x805AC3B8)) + 384);
  if ( a2 >= 0xC8 )
    v6 = (a2 - 200) * (OS_BUS_CLOCK / 0x190u / 0x1388) + 10430;
  else
    v6 = 10430;
  if ( mem<s32>(gc<u8>(0x805AC3C0)) )
    v6 += 45000;
  if ( mem<s32>(gc<u8>(0x805AC3BC)) )
    v6 += 3000;
  v123[0] = 0;
  v127 = P((char*)(gc<u8>(0x80597310)));
  for ( i = 0; i < (u32)(u8)mem<u8>(gc<u8>(0x805AC401)); ++i )
  {
    v7 = P((reinterpret_cast<char*>(static_cast<std::uintptr_t>((u32)(v127))) + (188 * i)));
    if ( v7[80] != 1 )
      continue;
    for ( j = mem<u32>(reinterpret_cast<u8*>(v7) + 72); j; j = v9 )
    {
      v9 = mem<u32>(j + 12);
      if ( mem<u8>(j + 241) || (mem<u32>(j + 36) & 0x20) != 0 )
      {
        HandleDepopVoice(P(v7), P((u8*)j));
        if ( mem<u32>(j + 236) != -1 )
          salSynthSendMessage(j, 3);
        if ( mem<u8>(j + 240) != 1 || mem<u8>(j + 242) )
        {
          salDeactivateVoice(j);
          mem<u8>(j + 242) = 0;
        }
      }
    }
    for ( k = mem<u32>(reinterpret_cast<u8*>(v7) + 76); k; k = mem<u32>(k + 20) )
      HandleDepopVoice(P(v7), P((u8*)k));
    v11 = P((u16*)mem<s32>(gc<u8>(0x805AC3B0)));
    v12 = mem<s32>(gc<u8>(0x805AC3AC));
    v13 = mem<s32>(gc<u8>(0x805AC3B0)) + 6;
    mem<u32>(reinterpret_cast<u8*>(v7) + 76) = 0;
    if ( v13 > v12 - 8 )
    {
      mem<u16>(v11) = 13;
      mem<u32>(mem<s32>(gc<u8>(0x805AC3B0)) + 2) = P(mem<s32>(gc<u8>(0x805AC3AC)));
      v14 = (hiword(mem<s32>(gc<u8>(0x805AC3B0))) + 8 - hiword(mem<s32>(gc<u8>(0x805AC3A8))) + 3) & 0xFFFC;
      if ( mem<s32>(gc<u8>(0x805AC39C)) )
      {
        mem<u16>(mem<s32>(gc<u8>(0x805AC39C)) + 6) = P(v14);
        DCStoreRangeNoSync(P(mem<s32>(gc<u8>(0x805AC3A0))), (u16)mem<s16>(gc<u8>(0x805AC3A4)));
      }
      else
      {
        mem<s16>(gc<u8>(0x805AC3B4)) = P((hiword(mem<s32>(gc<u8>(0x805AC3B0))) + 8 - hiword(mem<s32>(gc<u8>(0x805AC3A8))) + 3) & 0xFFFC);
      }
      mem<s32>(gc<u8>(0x805AC39C)) = P(mem<s32>(gc<u8>(0x805AC3B0)));
      mem<s16>(gc<u8>(0x805AC3A4)) = P(v14);
      mem<s32>(gc<u8>(0x805AC3A0)) = P(mem<s32>(gc<u8>(0x805AC3A8)));
      mem<s32>(gc<u8>(0x805AC3B0)) = P(mem<s32>(gc<u8>(0x805AC3AC)));
      mem<s32>(gc<u8>(0x805AC3A8)) = P(mem<s32>(gc<u8>(0x805AC3AC)));
      mem<s32>(gc<u8>(0x805AC3AC)) += 384;
    }
    v15 = P(v7);
    mem<u16>(mem<s32>(gc<u8>(0x805AC3B0))) = 0;
    v16 = 0;
    v6 += 11362;
    mem<u32>(mem<s32>(gc<u8>(0x805AC3B0)) + 2) = P(mem<u32>(v7));
    mem<s32>(gc<u8>(0x805AC3B0)) += 6;
    while ( v16 < (u8)v7[82] )
    {
      if ( mem<s32>(gc<u8>(0x805AC3B0)) + 12 > (u32)(mem<s32>(gc<u8>(0x805AC3AC)) - 8) )
      {
        mem<u16>(mem<s32>(gc<u8>(0x805AC3B0))) = 13;
        mem<u32>(mem<s32>(gc<u8>(0x805AC3B0)) + 2) = P(mem<s32>(gc<u8>(0x805AC3AC)));
        v17 = (hiword(mem<s32>(gc<u8>(0x805AC3B0))) + 8 - hiword(mem<s32>(gc<u8>(0x805AC3A8))) + 3) & 0xFFFC;
        if ( mem<s32>(gc<u8>(0x805AC39C)) )
        {
          mem<u16>(mem<s32>(gc<u8>(0x805AC39C)) + 6) = P(v17);
          DCStoreRangeNoSync(P(mem<s32>(gc<u8>(0x805AC3A0))), (u16)mem<s16>(gc<u8>(0x805AC3A4)));
        }
        else
        {
          mem<s16>(gc<u8>(0x805AC3B4)) = P((hiword(mem<s32>(gc<u8>(0x805AC3B0))) + 8 - hiword(mem<s32>(gc<u8>(0x805AC3A8))) + 3) & 0xFFFC);
        }
        mem<s32>(gc<u8>(0x805AC39C)) = P(mem<s32>(gc<u8>(0x805AC3B0)));
        mem<s16>(gc<u8>(0x805AC3A4)) = P(v17);
        mem<s32>(gc<u8>(0x805AC3A0)) = P(mem<s32>(gc<u8>(0x805AC3A8)));
        mem<s32>(gc<u8>(0x805AC3B0)) = P(mem<s32>(gc<u8>(0x805AC3AC)));
        mem<s32>(gc<u8>(0x805AC3A8)) = P(mem<s32>(gc<u8>(0x805AC3AC)));
        mem<s32>(gc<u8>(0x805AC3AC)) += 384;
      }
      v6 += 10573;
      ++v16;
      mem<u16>(mem<s32>(gc<u8>(0x805AC3B0))) = 1;
      mem<u32>(mem<s32>(gc<u8>(0x805AC3B0)) + 2) = P(mem<u32>((u32)(P(gc<u8>(0x80597310))) + 4 * (47 * (u8)v15[88] + ((u8)mem<u8>(gc<u8>(0x805AC404)) ^ 1) + 10)));
      mem<u16>(mem<s32>(gc<u8>(0x805AC3B0)) + 6) = P(mem<u16>(reinterpret_cast<u8*>(v15) + 90));
      mem<u16>(mem<s32>(gc<u8>(0x805AC3B0)) + 8) = P(mem<u16>(reinterpret_cast<u8*>(v15) + 92));
      v18 = mem<u16>(reinterpret_cast<u8*>(v15) + 94);
      v15 += 12;
      mem<u16>(mem<s32>(gc<u8>(0x805AC3B0)) + 10) = P(v18);
      mem<s32>(gc<u8>(0x805AC3B0)) += 12;
    }
    v19 = mem<u32>(reinterpret_cast<u8*>(v7) + 72);
    v20 = P(P(gc<u8>(0x805978F0)));
    v21 = nullptr;
    v22 = 0;
    while ( v19 )
    {
      mem<u32>(v20++) = P(v19);
      ++v22;
      v19 = mem<u32>(v19 + 12);
    }
    SortVoices((s32)(gc<u8>(0x805978F0)), 0, v22 - 1);
    v23 = v22;
    v24 = P((char*)(gc<u8>(0x805978F0)) + 4 * v22);
    v124 = 0;
    while ( v23 > 0 )
    {
      v25 = mem<u32>((u32)(v24) - 4 * (1));
      v26 = mem<u8>(v25 + 240);
      if ( !mem<u8>(v25 + 240) )
        goto LABEL_291;
      v27 = mem<u32>(v25);
      v123[1] = 0;
      v123[2] = 0;
      v123[3] = 0;
      v123[4] = 0;
      if ( v26 == 1 )
      {
        mem<u32>(v25 + 236) = -1;
        mem<u16>(mem<u32>(v25) + 102) = 0x8000;
        if ( adsrSetup(v25 + 164) )
          goto LABEL_124;
        mem<u32>(v25 + 236) = -1;
        if ( mem<u8>(v25 + 144) < 7u && mem<u8>(v25 + 144) >= 5u )
        {
          mem<u32>(v25 + 152) = 0;
          mem<u32>(v25 + 236) = P(salSynthSendMessage(v25, 2));
          if ( !mem<u32>(v25 + 152) )
          {
            salSynthSendMessage(v25, 1);
            salDeactivateVoice(v25);
            goto LABEL_291;
          }
        }
        mem<u16>(v27 + 170) = 0;
        mem<u16>(v27 + 172) = 0;
        mem<u16>(v27 + 174) = 0;
        mem<u16>(v27 + 176) = 0;
        mem<u16>(v27 + 178) = 0;
        if ( mem<s32>(v25 + 244) >= 0 )
        {
          mem<u16>(v27 + 54) = 0;
        }
        else
        {
          gc_memset(P(mem<u32>(v25 + 8)), 0, 0x40u);
          DCFlushRange(P(mem<u32>(v25 + 8)), 0x40u);
          mem<u16>(v27 + 64) = P(mem<u16>(v25 + 208));
          mem<u16>(v27 + 60) = P(mem<u16>(v25 + 208));
          mem<u16>(v27 + 66) = P(mem<u16>(v25 + 210));
          mem<u16>(v27 + 62) = P(mem<u16>(v25 + 210));
          mem<u16>(v27 + 54) = 1;
        }
        v28 = mem<u8>(v25 + 144);
        if ( v28 == 3 )
        {
          mem<u16>(v27 + 112) = 25;
          mem<u16>(v27 + 158) = 256;
          mem<u16>(v27 + 126) = 0;
          mem<u16>(v27 + 128) = 0;
          mem<u16>(v27 + 130) = 0;
          mem<u16>(v27 + 132) = 0;
          mem<u16>(v27 + 134) = 0;
          mem<u16>(v27 + 136) = 0;
          mem<u16>(v27 + 138) = 0;
          mem<u16>(v27 + 140) = 0;
          mem<u16>(v27 + 142) = 0;
          mem<u16>(v27 + 144) = 0;
          mem<u16>(v27 + 146) = 0;
          mem<u16>(v27 + 148) = 0;
          mem<u16>(v27 + 150) = 0;
          mem<u16>(v27 + 152) = 0;
          mem<u16>(v27 + 154) = 0;
          mem<u16>(v27 + 156) = 0;
          v36 = mem<u32>(v25 + 128);
          v4 = mem<u32>(v25 + 120);
          mem<u32>(v25 + 220) = P(v36);
          v3 = v36 + v4;
          mem<u32>(v25 + 224) = 0;
          goto LABEL_66;
        }
        if ( mem<u8>(v25 + 144) >= 3u )
        {
          if ( v28 == 6 )
            goto LABEL_64;
          if ( mem<u8>(v25 + 144) < 6u )
            goto LABEL_58;
        }
        else
        {
          if ( v28 == 1 )
          {
            mem<u16>(v27 + 112) = 0;
            mem<u16>(v27 + 158) = 0;
            v32 = mem<u32>(v25 + 124);
            v33 = (mem<u32>(v25 + 128) + 13) / 0xEu;
            v34 = v32 + 6 * v33;
            mem<u16>(v27 + 164) = P(mem<u16>(v34 + 40));
            mem<u16>(v27 + 162) = P(mem<u16>(v34 + 42));
            mem<u16>(v27 + 160) = P(mem<u8>(v34 + 44));
            mem<u16>(v27 + 184) = P(mem<u16>(v32 + 4));
            mem<u16>(v27 + 182) = P(mem<u16>(v32 + 6));
            mem<u16>(v27 + 180) = P(mem<u8>(v32 + 3));
            mem<u16>(v27 + 126) = P(mem<u16>(v32 + 8));
            mem<u16>(v27 + 128) = P(mem<u16>(v32 + 10));
            mem<u16>(v27 + 130) = P(mem<u16>(v32 + 12));
            mem<u16>(v27 + 132) = P(mem<u16>(v32 + 14));
            mem<u16>(v27 + 134) = P(mem<u16>(v32 + 16));
            mem<u16>(v27 + 136) = P(mem<u16>(v32 + 18));
            mem<u16>(v27 + 138) = P(mem<u16>(v32 + 20));
            mem<u16>(v27 + 140) = P(mem<u16>(v32 + 22));
            mem<u16>(v27 + 142) = P(mem<u16>(v32 + 24));
            mem<u16>(v27 + 144) = P(mem<u16>(v32 + 26));
            mem<u16>(v27 + 146) = P(mem<u16>(v32 + 28));
            mem<u16>(v27 + 148) = P(mem<u16>(v32 + 30));
            mem<u16>(v27 + 150) = P(mem<u16>(v32 + 32));
            mem<u16>(v27 + 152) = P(mem<u16>(v32 + 34));
            mem<u16>(v27 + 154) = P(mem<u16>(v32 + 36));
            mem<u16>(v27 + 156) = P(mem<u16>(v32 + 38));
            v35 = mem<u32>(v25 + 120);
            mem<u32>(v25 + 220) = P(14 * v33);
            v4 = 2 * v35;
            v3 = 2 * v35 + 16 * v33 + 2;
            mem<u32>(v25 + 224) = 0;
            goto LABEL_66;
          }
          if ( !mem<u8>(v25 + 144) )
          {
LABEL_58:
            mem<u16>(v27 + 112) = 0;
            mem<u16>(v27 + 158) = 0;
            v29 = mem<u32>(v25 + 124);
            mem<u16>(v27 + 164) = 0;
            mem<u16>(v27 + 162) = 0;
            mem<u16>(v27 + 160) = P(mem<u8>(v29 + 2));
            mem<u16>(v27 + 126) = P(mem<u16>(v29 + 8));
            mem<u16>(v27 + 128) = P(mem<u16>(v29 + 10));
            mem<u16>(v27 + 130) = P(mem<u16>(v29 + 12));
            mem<u16>(v27 + 132) = P(mem<u16>(v29 + 14));
            mem<u16>(v27 + 134) = P(mem<u16>(v29 + 16));
            mem<u16>(v27 + 136) = P(mem<u16>(v29 + 18));
            mem<u16>(v27 + 138) = P(mem<u16>(v29 + 20));
            mem<u16>(v27 + 140) = P(mem<u16>(v29 + 22));
            mem<u16>(v27 + 142) = P(mem<u16>(v29 + 24));
            mem<u16>(v27 + 144) = P(mem<u16>(v29 + 26));
            mem<u16>(v27 + 146) = P(mem<u16>(v29 + 28));
            mem<u16>(v27 + 148) = P(mem<u16>(v29 + 30));
            mem<u16>(v27 + 150) = P(mem<u16>(v29 + 32));
            mem<u16>(v27 + 152) = P(mem<u16>(v29 + 34));
            mem<u16>(v27 + 154) = P(mem<u16>(v29 + 36));
            mem<u16>(v27 + 156) = P(mem<u16>(v29 + 38));
            v30 = mem<u32>(v25 + 120);
            mem<u32>(v25 + 224) = 0;
            v4 = 2 * v30;
            v3 = 2 * v30 + 2;
            mem<u32>(v25 + 220) = 0;
            v31 = mem<u8>(v25 + 144);
            if ( v31 == 4 || v31 == 5 )
            {
              mem<u16>(v27 + 16) = 1;
            }
            else
            {
              mem<u16>(v27 + 184) = P(mem<u16>(v29 + 4));
              mem<u16>(v27 + 182) = P(mem<u16>(v29 + 6));
              mem<u16>(v27 + 180) = P(mem<u8>(v29 + 3));
              mem<u16>(v27 + 16) = 0;
            }
            goto LABEL_66;
          }
LABEL_64:
          mem<u16>(v27 + 112) = 10;
          mem<u16>(v27 + 158) = 2048;
          mem<u16>(v27 + 126) = 0;
          mem<u16>(v27 + 128) = 0;
          mem<u16>(v27 + 130) = 0;
          mem<u16>(v27 + 132) = 0;
          mem<u16>(v27 + 134) = 0;
          mem<u16>(v27 + 136) = 0;
          mem<u16>(v27 + 138) = 0;
          mem<u16>(v27 + 140) = 0;
          mem<u16>(v27 + 142) = 0;
          mem<u16>(v27 + 144) = 0;
          mem<u16>(v27 + 146) = 0;
          mem<u16>(v27 + 148) = 0;
          mem<u16>(v27 + 150) = 0;
          mem<u16>(v27 + 152) = 0;
          mem<u16>(v27 + 154) = 0;
          mem<u16>(v27 + 156) = 0;
          v37 = mem<u32>(v25 + 128);
          v4 = mem<u32>(v25 + 120) >> 1;
          mem<u32>(v25 + 220) = P(v37);
          v3 = v37 + v4;
          mem<u32>(v25 + 224) = 0;
          if ( mem<u8>(v25 + 144) == 6 )
            mem<u16>(v27 + 16) = 1;
        }
LABEL_66:
        mem<u32>(v27 + 122) = P(v3);
        mem<u32>(v25 + 32) = P(v3);
        if ( mem<u32>(v25 + 140) )
        {
          mem<u16>(v27 + 110) = 1;
          v38 = mem<u8>(v25 + 144);
          if ( v38 == 4 )
            goto LABEL_74;
          if ( mem<u8>(v25 + 144) >= 4u )
          {
            if ( v38 != 6 )
            {
              if ( mem<u8>(v25 + 144) < 6u )
              {
                v41 = mem<u32>(v25 + 148);
                v42 = mem<u32>(v25 + 136) + mem<u32>(v25 + 140) - 1;
                mem<u8>(v25 + 156) = 0;
                v43 = 2 * v41 + 2;
                v44 = v42 + v4 + 16 * (v42 / 0xE) + 2 - 14 * (v42 / 0xE);
                goto LABEL_77;
              }
              goto LABEL_76;
            }
            v45 = mem<u32>(v25 + 136);
            v46 = mem<u32>(v25 + 140) + v4;
            v43 = mem<u32>(v25 + 148) >> 1;
            mem<u8>(v25 + 156) = 0;
            v44 = v45 + v46 - 1;
          }
          else
          {
            if ( mem<u8>(v25 + 144) < 2u )
            {
LABEL_74:
              v39 = mem<u32>(v25 + 136);
              v40 = v39 + mem<u32>(v25 + 140) - 1;
              v43 = v4 + ((2 * (((u32)(v39 - ((613566757 * (u64)v39) >> 32)) >> 1) + ((613566757 * (u64)v39) >> 32))) & 0xFFFFFFF0) + 2 + v39 % 0xE;
              v44 = v40 + v4 + ((2 * (((u32)(v40 - ((613566757 * (u64)v40) >> 32)) >> 1) + ((613566757 * (u64)v40) >> 32))) & 0xFFFFFFF0) + 2 - 14 * (v40 / 0xE);
              goto LABEL_77;
            }
LABEL_76:
            v43 = v4 + mem<u32>(v25 + 136);
            v44 = mem<u32>(v25 + 140) + v43 - 1;
          }
LABEL_77:
          mem<u32>(v27 + 114) = P(v43);
          mem<u32>(v27 + 118) = P(v44);
          mem<u16>(v27 + 194) = 0;
LABEL_88:
          mem<u16>(v27 + 8) = P(mem<u16>(v25 + 204));
          mem<u16>(v27 + 10) = P(mem<u16>(v25 + 206));
          mem<u16>(v27 + 186) = P((-mem<u8>(v25 + 212) | (u32)mem<u8>(v25 + 212)) >> 31);
          if ( mem<u8>(v25 + 212) )
          {
            mem<u16>(v27 + 190) = P(mem<u16>(v25 + 214));
            mem<u16>(v27 + 192) = P(mem<u16>(v25 + 216));
            mem<u16>(v27 + 188) = 0;
          }
          v48 = mem<u8>(v25 + 218);
          mem<u16>(v27 + 14) = P(v48 == 0);
          v49 = mem<u16>(v25 + 76);
          mem<u16>(v25 + 94) = P(v49);
          mem<u16>(v27 + 18) = P(v49);
          v50 = mem<u16>(v25 + 78);
          mem<u16>(v25 + 96) = P(v50);
          mem<u16>(v27 + 22) = P(v50);
          v51 = mem<u16>(v25 + 80);
          mem<u16>(v25 + 98) = P(v51);
          mem<u16>(v27 + 46) = P(v51);
          v52 = mem<u16>(v25 + 82);
          mem<u16>(v25 + 100) = P(v52);
          mem<u16>(v27 + 26) = P(v52);
          v53 = mem<u16>(v25 + 84);
          mem<u16>(v25 + 102) = P(v53);
          mem<u16>(v27 + 30) = P(v53);
          v54 = mem<u16>(v25 + 86);
          mem<u16>(v25 + 104) = P(v54);
          mem<u16>(v27 + 50) = P(v54);
          mem<u16>(v27 + 12) = 0;
          if ( mem<u16>(v27 + 18) | mem<u16>(v27 + 22) )
            mem<u16>(v27 + 12) |= 3u;
          if ( mem<u16>(v27 + 26) | mem<u16>(v27 + 30) )
            mem<u16>(v27 + 12) |= 0x30u;
          if ( mem<u16>(v27 + 50) )
            mem<u16>(v27 + 12) |= 0x80u;
          v55 = mem<u16>(v25 + 88);
          mem<u16>(v25 + 106) = P(v55);
          mem<u16>(v27 + 34) = P(v55);
          v56 = mem<u16>(v25 + 90);
          mem<u16>(v25 + 108) = P(v56);
          mem<u16>(v27 + 38) = P(v56);
          v57 = mem<u16>(v25 + 92);
          mem<u16>(v25 + 110) = P(v57);
          mem<u16>(v27 + 42) = P(v57);
          mem<u16>(v27 + 20) = 0;
          mem<u16>(v27 + 24) = 0;
          mem<u16>(v27 + 48) = 0;
          mem<u16>(v27 + 28) = 0;
          mem<u16>(v27 + 32) = 0;
          mem<u16>(v27 + 52) = 0;
          mem<u16>(v27 + 36) = 0;
          mem<u16>(v27 + 40) = 0;
          mem<u16>(v27 + 44) = 0;
          if ( mem<u32>(reinterpret_cast<u8*>(v7) + 84) )
          {
            mem<u16>(v27 + 12) |= 0x4000u;
            if ( mem<u16>(v27 + 34) | mem<u16>(v27 + 38) )
              mem<u16>(v27 + 12) |= 0x600u;
            if ( mem<u16>(v27 + 50) )
              mem<u16>(v27 + 12) |= 0x80u;
          }
          else
          {
            if ( mem<u16>(v27 + 34) | mem<u16>(v27 + 38) )
              mem<u16>(v27 + 12) |= 0x600u;
            if ( mem<u16>(v27 + 46) )
              mem<u16>(v27 + 12) |= 4u;
            if ( mem<u16>(v27 + 50) )
              mem<u16>(v27 + 12) |= 0x80u;
            if ( mem<u16>(v27 + 42) )
              mem<u16>(v27 + 12) |= 0x1000u;
          }
          v125 = 1;
          mem<u8>(v25 + 240) = 2;
          goto LABEL_228;
        }
        mem<u16>(v27 + 110) = 0;
        v47 = mem<u8>(v25 + 144);
        if ( v47 == 3 )
        {
          v5 = mem<s32>(gc<u8>(0x805AC398));
          v2 = v4 + mem<u32>(v25 + 132) - 1;
          goto LABEL_87;
        }
        if ( mem<u8>(v25 + 144) >= 3u )
        {
          if ( v47 != 6 )
          {
            if ( mem<u8>(v25 + 144) < 6u )
              goto LABEL_84;
LABEL_87:
            mem<u32>(v27 + 114) = P(v5);
            mem<u32>(v27 + 118) = P(v2);
            goto LABEL_88;
          }
        }
        else if ( mem<u8>(v25 + 144) < 2u )
        {
LABEL_84:
          v5 = 2 * mem<s32>(gc<u8>(0x805AC398)) + 2;
          v2 = v4 + 16 * ((mem<u32>(v25 + 132) - 1) / 0xEu) + 2 + (mem<u32>(v25 + 132) - 1) % 0xEu;
          goto LABEL_87;
        }
        v2 = v4 + mem<u32>(v25 + 132) - 1;
        v5 = (u32)mem<s32>(gc<u8>(0x805AC398)) >> 1;
        goto LABEL_87;
      }
      v58 = mem<u8>(v25 + 144);
      if ( v58 == 4 || v58 == 5 )
      {
        mem<u16>(v27 + 180) = P(mem<u8>(v25 + 160));
        if ( mem<u8>(v25 + 144) == 5 && !mem<u8>(v25 + 156) && mem<u16>(v27 + 194) )
        {
          v59 = mem<u32>(v25 + 148);
          v60 = mem<u32>(v25 + 152) - 1;
          mem<u32>(v25 + 120) = P(v59);
          v2 = 2 * v59 + 16 * (v60 / 0xE) + 2 + v60 % 0xE;
          mem<u32>(v27 + 118) = P(v2);
          mem<u8>(v25 + 156) = 1;
        }
      }
      else if ( v58 == 6 && !mem<u8>(v25 + 156) && mem<u16>(v27 + 194) )
      {
        v61 = mem<u32>(v25 + 148);
        v62 = mem<u32>(v25 + 152) + (v61 >> 1);
        mem<u32>(v25 + 120) = P(v61);
        v2 = v62 - 1;
        mem<u32>(v27 + 118) = P(v2);
        mem<u8>(v25 + 156) = 1;
      }
      if ( !mem<u32>(v25 + 140) && mem<u32>(v25 + 220) >= mem<u32>(v25 + 132) || (mem<u32>(v25 + 36) & 0x10) != 0 && adsrSetup(v25 + 164) )
      {
LABEL_124:
        salSynthSendMessage(v25, 0);
        salDeactivateVoice(v25);
        goto LABEL_291;
      }
      if ( (mem<u32>(v25 + 36) & 1) != 0 )
      {
        sal_setup_dspvol(P((u16*)(v27 + 20)), P((u16*)(v25 + 94)), mem<u16>(v25 + 76));
        sal_setup_dspvol(P((u16*)(v27 + 24)), P((u16*)(v25 + 96)), mem<u16>(v25 + 78));
        sal_setup_dspvol(P((u16*)(v27 + 48)), P((u16*)(v25 + 98)), mem<u16>(v25 + 80));
        if ( mem<u16>(v27 + 20) | mem<u16>(v27 + 24) )
        {
          mem<u16>(v27 + 12) |= 0xBu;
        }
        else
        {
          if ( mem<u16>(v27 + 18) | mem<u16>(v27 + 22) )
            v63 = mem<u16>(v27 + 12) | 3;
          else
            v63 = mem<u16>(v27 + 12) & 0xFFFC;
          mem<u16>(v27 + 12) = P(v63);
        }
        if ( mem<u32>(reinterpret_cast<u8*>(v7) + 84) )
        {
          mem<u16>(v27 + 12) &= ~4u;
        }
        else if ( mem<u16>(v27 + 48) )
        {
          mem<u16>(v27 + 12) |= 0xCu;
        }
        else
        {
          if ( mem<u16>(v27 + 46) )
            v64 = mem<u16>(v27 + 12) | 4;
          else
            v64 = mem<u16>(v27 + 12) & 0xFFFB;
          mem<u16>(v27 + 12) = P(v64);
        }
      }
      else
      {
        if ( (mem<u16>(v27 + 12) & 3) != 0 )
        {
          v65 = salCheckVolErrorAndResetDelta( P((u16*)(v27 + 18)), P((u16*)(v27 + 20)), P((u16*)(v25 + 94)), mem<u16>(v25 + 76), (s32)v123, 1);
          if ( v65 | salCheckVolErrorAndResetDelta( P((u16*)(v27 + 22)), P((u16*)(v27 + 24)), P((u16*)(v25 + 96)), mem<u16>(v25 + 78), (s32)v123, 2) | mem<u16>(v27 + 18) | mem<u16>(v27 + 22) )
          {
            v66 = mem<u16>(v27 + 12) | 8;
          }
          else
          {
            v66 = mem<u16>(v27 + 12) & 0xFFFC;
          }
          mem<u16>(v27 + 12) = P(v66);
        }
        else
        {
          mem<u16>(v27 + 20) = 0;
          mem<u16>(v27 + 24) = 0;
        }
        v67 = mem<u16>(v27 + 12);
        if ( (v67 & 4) != 0 )
        {
          if ( mem<u32>(reinterpret_cast<u8*>(v7) + 84) )
          {
            mem<u16>(v27 + 12) = P(v67 & 0xFFFB);
          }
          else
          {
            if ( mem<u16>(v27 + 46) | salCheckVolErrorAndResetDelta( P((u16*)(v27 + 46)), P((u16*)(v27 + 48)), P((u16*)(v25 + 98)), mem<u16>(v25 + 80), (s32)v123, 4) )
            {
              v68 = mem<u16>(v27 + 12) | 8;
            }
            else
            {
              v68 = mem<u16>(v27 + 12) & 0xFFFB;
            }
            mem<u16>(v27 + 12) = P(v68);
          }
        }
        else
        {
          mem<u16>(v27 + 48) = 0;
        }
      }
      if ( (mem<u32>(v25 + 36) & 2) != 0 )
      {
        sal_setup_dspvol(P((u16*)(v27 + 28)), P((u16*)(v25 + 100)), mem<u16>(v25 + 82));
        sal_setup_dspvol(P((u16*)(v27 + 32)), P((u16*)(v25 + 102)), mem<u16>(v25 + 84));
        sal_setup_dspvol(P((u16*)(v27 + 52)), P((u16*)(v25 + 104)), mem<u16>(v25 + 86));
        if ( mem<u16>(v27 + 28) | mem<u16>(v27 + 32) )
        {
          mem<u16>(v27 + 12) |= 0x70u;
        }
        else
        {
          if ( mem<u16>(v27 + 26) | mem<u16>(v27 + 30) )
            v69 = mem<u16>(v27 + 12) | 0x30;
          else
            v69 = mem<u16>(v27 + 12) & 0xFFCF;
          mem<u16>(v27 + 12) = P(v69);
        }
        if ( mem<u16>(v27 + 52) )
        {
          mem<u16>(v27 + 12) |= 0x180u;
        }
        else
        {
          if ( mem<u16>(v27 + 50) )
            v70 = mem<u16>(v27 + 12) | 0x80;
          else
            v70 = mem<u16>(v27 + 12) & 0xFF7F;
          mem<u16>(v27 + 12) = P(v70);
        }
      }
      else
      {
        if ( (mem<u16>(v27 + 12) & 0x30) != 0 )
        {
          v71 = salCheckVolErrorAndResetDelta( P((u16*)(v27 + 26)), P((u16*)(v27 + 28)), P((u16*)(v25 + 100)), mem<u16>(v25 + 82), (s32)v123, 8);
          if ( v71 | salCheckVolErrorAndResetDelta( P((u16*)(v27 + 30)), P((u16*)(v27 + 32)), P((u16*)(v25 + 102)), mem<u16>(v25 + 84), (s32)v123, 16) | mem<u16>(v27 + 26) | mem<u16>(v27 + 30) )
          {
            v72 = mem<u16>(v27 + 12) | 0x40;
          }
          else
          {
            v72 = mem<u16>(v27 + 12) & 0xFFCF;
          }
          mem<u16>(v27 + 12) = P(v72);
        }
        else
        {
          mem<u16>(v27 + 28) = 0;
          mem<u16>(v27 + 32) = 0;
        }
        if ( (mem<u16>(v27 + 12) & 0x80) != 0 )
        {
          if ( mem<u16>(v27 + 50) | salCheckVolErrorAndResetDelta( P((u16*)(v27 + 50)), P((u16*)(v27 + 52)), P((u16*)(v25 + 104)), mem<u16>(v25 + 86), (s32)v123, 32) )
          {
            v73 = mem<u16>(v27 + 12) | 0x100;
          }
          else
          {
            v73 = mem<u16>(v27 + 12) & 0xFF7F;
          }
          mem<u16>(v27 + 12) = P(v73);
        }
        else
        {
          mem<u16>(v27 + 52) = 0;
        }
      }
      if ( (mem<u32>(v25 + 36) & 4) != 0 )
      {
        if ( mem<u32>(reinterpret_cast<u8*>(v7) + 84) )
        {
          sal_setup_dspvol(P((u16*)(v27 + 36)), P((u16*)(v25 + 106)), mem<u16>(v25 + 88));
          sal_setup_dspvol(P((u16*)(v27 + 40)), P((u16*)(v25 + 108)), mem<u16>(v25 + 90));
          if ( mem<u16>(v27 + 36) | mem<u16>(v27 + 40) )
          {
            mem<u16>(v27 + 12) |= 0x4E00u;
          }
          else if ( mem<u16>(v27 + 52) | mem<u16>(v27 + 50) | mem<u16>(v27 + 34) | mem<u16>(v27 + 38) )
          {
            mem<u16>(v27 + 12) |= 0x4600u;
          }
          else
          {
            mem<u16>(v27 + 12) &= 0xB9FFu;
          }
        }
        else
        {
          sal_setup_dspvol(P((u16*)(v27 + 36)), P((u16*)(v25 + 106)), mem<u16>(v25 + 88));
          sal_setup_dspvol(P((u16*)(v27 + 40)), P((u16*)(v25 + 108)), mem<u16>(v25 + 90));
          sal_setup_dspvol(P((u16*)(v27 + 44)), P((u16*)(v25 + 110)), mem<u16>(v25 + 92));
          if ( mem<u16>(v27 + 36) | mem<u16>(v27 + 40) )
          {
            mem<u16>(v27 + 12) |= 0xE00u;
          }
          else
          {
            if ( mem<u16>(v27 + 34) | mem<u16>(v27 + 38) )
              v74 = mem<u16>(v27 + 12) | 0x600;
            else
              v74 = mem<u16>(v27 + 12) & 0xF9FF;
            mem<u16>(v27 + 12) = P(v74);
          }
          if ( mem<u16>(v27 + 44) )
          {
            mem<u16>(v27 + 12) |= 0x3000u;
          }
          else
          {
            if ( mem<u16>(v27 + 42) )
              v75 = mem<u16>(v27 + 12) | 0x1000;
            else
              v75 = mem<u16>(v27 + 12) & 0xEFFF;
            mem<u16>(v27 + 12) = P(v75);
          }
        }
      }
      else if ( mem<u32>(reinterpret_cast<u8*>(v7) + 84) )
      {
        if ( (mem<u16>(v27 + 12) & 0x4600) != 0 )
        {
          v79 = salCheckVolErrorAndResetDelta( P((u16*)(v27 + 34)), P((u16*)(v27 + 36)), P((u16*)(v25 + 106)), mem<u16>(v25 + 88), (s32)v123, 64);
          if ( v79 | salCheckVolErrorAndResetDelta( P((u16*)(v27 + 38)), P((u16*)(v27 + 40)), P((u16*)(v25 + 108)), mem<u16>(v25 + 90), (s32)v123, 128) | mem<u16>(v27 + 34) | mem<u16>(v27 + 38) )
          {
            mem<u16>(v27 + 12) |= 0x800u;
          }
          else
          {
            mem<u16>(v27 + 12) &= 0xB9FFu;
          }
        }
        else
        {
          mem<u16>(v27 + 36) = 0;
          mem<u16>(v27 + 40) = 0;
          mem<u16>(v27 + 12) |= 0x4600u;
        }
      }
      else
      {
        if ( (mem<u16>(v27 + 12) & 0x600) != 0 )
        {
          v76 = salCheckVolErrorAndResetDelta( P((u16*)(v27 + 34)), P((u16*)(v27 + 36)), P((u16*)(v25 + 106)), mem<u16>(v25 + 88), (s32)v123, 64);
          if ( v76 | salCheckVolErrorAndResetDelta( P((u16*)(v27 + 38)), P((u16*)(v27 + 40)), P((u16*)(v25 + 108)), mem<u16>(v25 + 90), (s32)v123, 128) | mem<u16>(v27 + 34) | mem<u16>(v27 + 38) )
          {
            v77 = mem<u16>(v27 + 12) | 0x800;
          }
          else
          {
            v77 = mem<u16>(v27 + 12) & 0xF9FF;
          }
          mem<u16>(v27 + 12) = P(v77);
        }
        else
        {
          mem<u16>(v27 + 36) = 0;
          mem<u16>(v27 + 40) = 0;
        }
        if ( (mem<u16>(v27 + 12) & 0x1000) != 0 )
        {
          if ( mem<u16>(v27 + 42) | salCheckVolErrorAndResetDelta( P((u16*)(v27 + 42)), P((u16*)(v27 + 44)), P((u16*)(v25 + 110)), mem<u16>(v25 + 92), (s32)v123, 256) )
          {
            v78 = mem<u16>(v27 + 12) | 0x2000;
          }
          else
          {
            v78 = mem<u16>(v27 + 12) & 0xEFFF;
          }
          mem<u16>(v27 + 12) = P(v78);
        }
        else
        {
          mem<u16>(v27 + 44) = 0;
        }
      }
      if ( (mem<u32>(v25 + 36) & 0x200) != 0 )
      {
        mem<u16>(v27 + 64) = P(mem<u16>(v25 + 208));
        mem<u16>(v27 + 66) = P(mem<u16>(v25 + 210));
      }
      if ( (mem<u32>(v25 + 36) & 0x100) != 0 )
        mem<u16>(v27 + 8) = P(mem<u16>(v25 + 204));
      if ( (mem<u32>(v25 + 36) & 0x80) != 0 )
        mem<u16>(v27 + 10) = P(mem<u16>(v25 + 206));
      if ( (mem<u32>(v25 + 36) & 0x400) != 0 )
      {
        mem<u16>(v27 + 186) = P((-mem<u8>(v25 + 212) | (u32)mem<u8>(v25 + 212)) >> 31);
        mem<u16>(v27 + 188) = 0;
      }
      if ( (mem<u32>(v25 + 36) & 0x800) != 0 && mem<u8>(v25 + 212) )
      {
        mem<u16>(v27 + 190) = P(mem<u16>(v25 + 214));
        mem<u16>(v27 + 192) = P(mem<u16>(v25 + 216));
      }
      v48 = 0;
      v80 = (mem<u16>(v27 + 122) << 16) | mem<u16>(v27 + 124);
      v125 = 0;
      mem<u32>(v25 + 32) = P(v80);
LABEL_228:
      v81 = v25 + ((4 * v48) & 0x3FC);
      if ( (mem<u32>(v81 + 36) & 0x40) != 0 )
        adsrRelease(P((u8*)(v25 + 164)));
      if ( (mem<u32>(v81 + 36) & 8) != 0 )
      {
        mem<u32>(v27 + 166) = P(mem<u32>(v81 + 56));
        mem<u32>(v25 + 228) = P(mem<u32>(v81 + 56));
      }
      v82 = adsrHandle(v25 + 164, P((u16*)(v27 + 100)), P((u16*)(v27 + 102)));
      v83 = mem<u16>(v27 + 102);
      v84 = v82;
      mem<u16>(v27 + 68) = 0;
      mem<u16>(v27 + 70) = 0;
      mem<u16>(v27 + 72) = 0;
      mem<u16>(v27 + 74) = 0;
      mem<u16>(v27 + 76) = 0;
      v85 = P(mem<u32>(v25 + 4));
      if ( (u8)v48 )
      {
        mem<u16>(v85) = 7;
        mem<u16>(v85 + (1)) = 1;
        v85 += 2;
        ++mem<u16>(v27 + 2 * (u8)v48 + 68);
      }
      sal_update_hostplayinfo(P((u32*)v25));
      for ( m = (u8)(v48 + 1); (u8)m < 5u; ++m )
      {
        if ( v84 )
        {
          mem<u16>(v85) = 7;
          mem<u16>(v85 + (1)) = 0;
          v85 += 2;
          ++mem<u16>(v27 + ((2 * m) & 0x1FE) + 68);
          salSynthSendMessage(v25, 0);
          salDeactivateVoice(v25);
          break;
        }
        v87 = (2 * m) & 0x1FE;
        if ( mem<u16>((char*)v123 + v87) )
        {
          for ( n = 0; (u8)n < 9u; ++n )
          {
            if ( ((1 << n) & mem<u16>((char*)v123 + v87)) != 0 )
            {
              mem<u16>(v85) = P(mem<s16>((char*)(gc<u8>(0x80274538)) + ((2 * n) & 0x1FE)));
              mem<u16>(v85 + (1)) = 0;
              v85 += 2;
              ++mem<u16>(v27 + v87 + 68);
            }
          }
        }
        v89 = v25 + 4 * (u8)m;
        v90 = mem<u32>(v89 + 36);
        if ( (v90 & 0x20) != 0 )
        {
          adsrStartRelease(v25 + 164, 0xAu);
          mem<u8>(v25 + 241) = 1;
        }
        else if ( !mem<u8>(v25 + 241) )
        {
          if ( (v90 & 0x40) != 0 )
            adsrRelease(P((u8*)(v25 + 164)));
          if ( (mem<u32>(v89 + 36) & 8) != 0 )
          {
            mem<u16>(v85) = 83;
            mem<u16>(v85 + (1)) = P(hiword(mem<u32>(v89 + 56)));
            mem<u16>(v85 + (2)) = 84;
            mem<u16>(v85 + (3)) = P(mem<u32>(v89 + 56));
            v85 += 4;
            mem<u16>(v27 + v87 + 68) += 2;
            mem<u32>(v25 + 228) = P(mem<u32>(v89 + 56));
          }
        }
        v91 = mem<u32>(v25 + 180);
        v84 = adsrHandle(v25 + 164, P((frame_ + 14)), P((frame_ + 12)));
        if ( v83 == v121 )
        {
          if ( v91 )
          {
            mem<u16>(v85) = 50;
            mem<u16>(v85 + (1)) = P(v122);
            v85 += 2;
            ++mem<u16>(v27 + v87 + 68);
          }
        }
        else
        {
          mem<u16>(v85) = 50;
          mem<u16>(v85 + (1)) = P(v122);
          mem<u16>(v85 + (2)) = 51;
          mem<u16>(v85 + (3)) = P(v121);
          v85 += 4;
          mem<u16>(v27 + v87 + 68) += 2;
          v83 = v121;
        }
        sal_update_hostplayinfo(P((u32*)v25));
      }
      if ( v84 )
      {
        salSynthSendMessage(v25, 0);
        salDeactivateVoice(v25);
      }
      DCStoreRangeNoSync(P(mem<u32>(v25 + 4)), (s32)v85 - mem<u32>(v25 + 4));
      v92 = v6 + 1278 + mem<u16>((char*)(gc<u8>(0x80274518)) + ((2 * mem<u16>(v27 + 12)) & 0x1E)) + mem<u16>((char*)(gc<u8>(0x80274518)) + ((mem<u16>(v27 + 12) >> 3) & 0x3E)) + mem<u16>((char*)(gc<u8>(0x80274518)) + (hibyte(mem<u16>(v27 + 12)) & 0x3E));
      if ( mem<u16>(v27 + 186) == 1 )
        v92 += 553;
      if ( mem<u16>(v27 + 166) >= 2u )
        v93 = v92 + mem<s16>(gc<u8>(0x803D1680) + 2 * (mem<u16>(v27 + 8) + 6));
      else
        v93 = v92 + mem<s16>(gc<u8>(0x803D1680) + 2 * (3 * mem<u16>(v27 + 166) + mem<u16>(v27 + 8)));
      v6 = v93 + 4 * mem<u16>(v27 + 68) + 4 * mem<u16>(v27 + 70) + 4 * mem<u16>(v27 + 72) + 4 * mem<u16>(v27 + 74) + 4 * mem<u16>(v27 + 76);
      if ( v6 > OS_BUS_CLOCK / 0x190u )
      {
        if ( !v125 && !v84 )
          HandleDepopVoice(P(v7), P((u8*)v25));
        salDeactivateVoice(v25);
        salSynthSendMessage(v25, 1);
        v94 = v23 - 1;
        v95 = P((char*)(gc<u8>(0x805978F0)) + 4 * v94);
        while ( v94 > 0 )
        {
          v96 = P(mem<u32>((u32)(v95) - 4 * (1)));
          if ( v96[240] == 2 )
            HandleDepopVoice(P(v7), P(v96));
          salDeactivateVoice(mem<u32>((u32)(v95) - 4 * (1)));
          salSynthSendMessage(mem<u32>((u32)(v95) - 4 * (1)), 1);
          v95 -= 4;
          --v94;
        }
        for ( ii = i + 1; ii < (u32)(u8)mem<u8>(gc<u8>(0x805AC401)); ++ii )
        {
          v98 = P((char*)(gc<u8>(0x80597310)) + 188 * ii);
          if ( v98[80] == 1 )
          {
            for ( jj = mem<u32>(reinterpret_cast<u8*>(v98) + 72); jj; jj = v100 )
            {
              v100 = mem<u32>(jj + 12);
              if ( mem<u8>(jj + 240) == 2 )
                HandleDepopVoice(P((u32*)(gc<u8>(0x80597310)) + 47 * ii), P((u8*)jj));
              salDeactivateVoice(jj);
              salSynthSendMessage(jj, 1);
            }
          }
        }
        break;
      }
      if ( v21 )
      {
        mem<u16>(v21) = P(hiword(v27));
        v124 = 1;
        mem<u16>(v21 + (1)) = P(v27);
        DCFlushRangeNoSync(P((s32)v21), 196);
      }
      else
      {
        if ( mem<s32>(gc<u8>(0x805AC3B0)) + 6 > (u32)(mem<s32>(gc<u8>(0x805AC3AC)) - 8) )
        {
          mem<u16>(mem<s32>(gc<u8>(0x805AC3B0))) = 13;
          mem<u32>(mem<s32>(gc<u8>(0x805AC3B0)) + 2) = P(mem<s32>(gc<u8>(0x805AC3AC)));
          v101 = (hiword(mem<s32>(gc<u8>(0x805AC3B0))) + 8 - hiword(mem<s32>(gc<u8>(0x805AC3A8))) + 3) & 0xFFFC;
          if ( mem<s32>(gc<u8>(0x805AC39C)) )
          {
            mem<u16>(mem<s32>(gc<u8>(0x805AC39C)) + 6) = P(v101);
            DCStoreRangeNoSync(P(mem<s32>(gc<u8>(0x805AC3A0))), (u16)mem<s16>(gc<u8>(0x805AC3A4)));
          }
          else
          {
            mem<s16>(gc<u8>(0x805AC3B4)) = P((hiword(mem<s32>(gc<u8>(0x805AC3B0))) + 8 - hiword(mem<s32>(gc<u8>(0x805AC3A8))) + 3) & 0xFFFC);
          }
          mem<s32>(gc<u8>(0x805AC39C)) = P(mem<s32>(gc<u8>(0x805AC3B0)));
          mem<s16>(gc<u8>(0x805AC3A4)) = P(v101);
          mem<s32>(gc<u8>(0x805AC3A0)) = P(mem<s32>(gc<u8>(0x805AC3A8)));
          mem<s32>(gc<u8>(0x805AC3B0)) = P(mem<s32>(gc<u8>(0x805AC3AC)));
          mem<s32>(gc<u8>(0x805AC3A8)) = P(mem<s32>(gc<u8>(0x805AC3AC)));
          mem<s32>(gc<u8>(0x805AC3AC)) += 384;
        }
        mem<u16>(mem<s32>(gc<u8>(0x805AC3B0))) = 2;
        v124 = 1;
        mem<u32>(mem<s32>(gc<u8>(0x805AC3B0)) + 2) = P(v27);
        mem<s32>(gc<u8>(0x805AC3B0)) += 6;
      }
      v21 = P((u16*)v27);
LABEL_291:
      v24 -= 4;
      --v23;
    }
    if ( v124 )
    {
      if ( mem<s32>(gc<u8>(0x805AC3B0)) + 2 > (u32)(mem<s32>(gc<u8>(0x805AC3AC)) - 8) )
      {
        mem<u16>(mem<s32>(gc<u8>(0x805AC3B0))) = 13;
        mem<u32>(mem<s32>(gc<u8>(0x805AC3B0)) + 2) = P(mem<s32>(gc<u8>(0x805AC3AC)));
        v102 = (hiword(mem<s32>(gc<u8>(0x805AC3B0))) + 8 - hiword(mem<s32>(gc<u8>(0x805AC3A8))) + 3) & 0xFFFC;
        if ( mem<s32>(gc<u8>(0x805AC39C)) )
        {
          mem<u16>(mem<s32>(gc<u8>(0x805AC39C)) + 6) = P(v102);
          DCStoreRangeNoSync(P(mem<s32>(gc<u8>(0x805AC3A0))), (u16)mem<s16>(gc<u8>(0x805AC3A4)));
        }
        else
        {
          mem<s16>(gc<u8>(0x805AC3B4)) = P((hiword(mem<s32>(gc<u8>(0x805AC3B0))) + 8 - hiword(mem<s32>(gc<u8>(0x805AC3A8))) + 3) & 0xFFFC);
        }
        mem<s32>(gc<u8>(0x805AC39C)) = P(mem<s32>(gc<u8>(0x805AC3B0)));
        mem<s16>(gc<u8>(0x805AC3A4)) = P(v102);
        mem<s32>(gc<u8>(0x805AC3A0)) = P(mem<s32>(gc<u8>(0x805AC3A8)));
        mem<s32>(gc<u8>(0x805AC3B0)) = P(mem<s32>(gc<u8>(0x805AC3AC)));
        mem<s32>(gc<u8>(0x805AC3A8)) = P(mem<s32>(gc<u8>(0x805AC3AC)));
        mem<s32>(gc<u8>(0x805AC3AC)) += 384;
      }
      v103 = P((u16*)mem<s32>(gc<u8>(0x805AC3B0)));
      mem<s32>(gc<u8>(0x805AC3B0)) += 2;
      mem<u16>(v103) = 3;
    }
    if ( v21 )
    {
      mem<u16>(v21) = 0;
      mem<u16>(v21 + (1)) = 0;
      DCFlushRangeNoSync(P((s32)v21), 196);
    }
    v104 = (u8)(((u8)mem<u8>(gc<u8>(0x805AC403)) + 1) % 3);
    if ( mem<u32>(reinterpret_cast<u8*>(v7) + 172) )
    {
      if ( mem<s32>(gc<u8>(0x805AC3B0)) + 10 > (u32)(mem<s32>(gc<u8>(0x805AC3AC)) - 8) )
      {
        mem<u16>(mem<s32>(gc<u8>(0x805AC3B0))) = 13;
        mem<u32>(mem<s32>(gc<u8>(0x805AC3B0)) + 2) = P(mem<s32>(gc<u8>(0x805AC3AC)));
        v105 = (hiword(mem<s32>(gc<u8>(0x805AC3B0))) + 8 - hiword(mem<s32>(gc<u8>(0x805AC3A8))) + 3) & 0xFFFC;
        if ( mem<s32>(gc<u8>(0x805AC39C)) )
        {
          mem<u16>(mem<s32>(gc<u8>(0x805AC39C)) + 6) = P(v105);
          DCStoreRangeNoSync(P(mem<s32>(gc<u8>(0x805AC3A0))), (u16)mem<s16>(gc<u8>(0x805AC3A4)));
        }
        else
        {
          mem<s16>(gc<u8>(0x805AC3B4)) = P((hiword(mem<s32>(gc<u8>(0x805AC3B0))) + 8 - hiword(mem<s32>(gc<u8>(0x805AC3A8))) + 3) & 0xFFFC);
        }
        mem<s32>(gc<u8>(0x805AC39C)) = P(mem<s32>(gc<u8>(0x805AC3B0)));
        mem<s16>(gc<u8>(0x805AC3A4)) = P(v105);
        mem<s32>(gc<u8>(0x805AC3A0)) = P(mem<s32>(gc<u8>(0x805AC3A8)));
        mem<s32>(gc<u8>(0x805AC3B0)) = P(mem<s32>(gc<u8>(0x805AC3AC)));
        mem<s32>(gc<u8>(0x805AC3A8)) = P(mem<s32>(gc<u8>(0x805AC3AC)));
        mem<s32>(gc<u8>(0x805AC3AC)) += 384;
      }
      mem<u16>(mem<s32>(gc<u8>(0x805AC3B0))) = 4;
      mem<u32>(mem<s32>(gc<u8>(0x805AC3B0)) + 2) = P(mem<u32>(&v7[4 * (u8)mem<u8>(gc<u8>(0x805AC403)) + 48]));
      mem<u32>(mem<s32>(gc<u8>(0x805AC3B0)) + 6) = P(mem<u32>(&v7[((4 * v104) & 0x3FC) + 48]));
      mem<s32>(gc<u8>(0x805AC3B0)) += 10;
    }
    if ( mem<u32>(reinterpret_cast<u8*>(v7) + 84) )
    {
      if ( mem<s32>(gc<u8>(0x805AC3B0)) + 10 > (u32)(mem<s32>(gc<u8>(0x805AC3AC)) - 8) )
      {
        mem<u16>(mem<s32>(gc<u8>(0x805AC3B0))) = 13;
        mem<u32>(mem<s32>(gc<u8>(0x805AC3B0)) + 2) = P(mem<s32>(gc<u8>(0x805AC3AC)));
        v107 = (hiword(mem<s32>(gc<u8>(0x805AC3B0))) + 8 - hiword(mem<s32>(gc<u8>(0x805AC3A8))) + 3) & 0xFFFC;
        if ( mem<s32>(gc<u8>(0x805AC39C)) )
        {
          mem<u16>(mem<s32>(gc<u8>(0x805AC39C)) + 6) = P(v107);
          DCStoreRangeNoSync(P(mem<s32>(gc<u8>(0x805AC3A0))), (u16)mem<s16>(gc<u8>(0x805AC3A4)));
        }
        else
        {
          mem<s16>(gc<u8>(0x805AC3B4)) = P((hiword(mem<s32>(gc<u8>(0x805AC3B0))) + 8 - hiword(mem<s32>(gc<u8>(0x805AC3A8))) + 3) & 0xFFFC);
        }
        mem<s32>(gc<u8>(0x805AC39C)) = P(mem<s32>(gc<u8>(0x805AC3B0)));
        mem<s16>(gc<u8>(0x805AC3A4)) = P(v107);
        mem<s32>(gc<u8>(0x805AC3A0)) = P(mem<s32>(gc<u8>(0x805AC3A8)));
        mem<s32>(gc<u8>(0x805AC3B0)) = P(mem<s32>(gc<u8>(0x805AC3AC)));
        mem<s32>(gc<u8>(0x805AC3A8)) = P(mem<s32>(gc<u8>(0x805AC3AC)));
        mem<s32>(gc<u8>(0x805AC3AC)) += 384;
      }
      mem<u16>(mem<s32>(gc<u8>(0x805AC3B0))) = 16;
      mem<u32>(mem<s32>(gc<u8>(0x805AC3B0)) + 2) = P(mem<u32>(&v7[4 * (u8)mem<u8>(gc<u8>(0x805AC404)) + 60]));
      mem<u32>(mem<s32>(gc<u8>(0x805AC3B0)) + 6) = P(mem<u32>(&v7[4 * ((u8)mem<u8>(gc<u8>(0x805AC404)) ^ 1) + 60]));
      mem<s32>(gc<u8>(0x805AC3B0)) += 10;
    }
    else if ( mem<u32>(reinterpret_cast<u8*>(v7) + 176) )
    {
      if ( mem<s32>(gc<u8>(0x805AC3B0)) + 10 > (u32)(mem<s32>(gc<u8>(0x805AC3AC)) - 8) )
      {
        mem<u16>(mem<s32>(gc<u8>(0x805AC3B0))) = 13;
        mem<u32>(mem<s32>(gc<u8>(0x805AC3B0)) + 2) = P(mem<s32>(gc<u8>(0x805AC3AC)));
        v106 = (hiword(mem<s32>(gc<u8>(0x805AC3B0))) + 8 - hiword(mem<s32>(gc<u8>(0x805AC3A8))) + 3) & 0xFFFC;
        if ( mem<s32>(gc<u8>(0x805AC39C)) )
        {
          mem<u16>(mem<s32>(gc<u8>(0x805AC39C)) + 6) = P(v106);
          DCStoreRangeNoSync(P(mem<s32>(gc<u8>(0x805AC3A0))), (u16)mem<s16>(gc<u8>(0x805AC3A4)));
        }
        else
        {
          mem<s16>(gc<u8>(0x805AC3B4)) = P((hiword(mem<s32>(gc<u8>(0x805AC3B0))) + 8 - hiword(mem<s32>(gc<u8>(0x805AC3A8))) + 3) & 0xFFFC);
        }
        mem<s32>(gc<u8>(0x805AC39C)) = P(mem<s32>(gc<u8>(0x805AC3B0)));
        mem<s16>(gc<u8>(0x805AC3A4)) = P(v106);
        mem<s32>(gc<u8>(0x805AC3A0)) = P(mem<s32>(gc<u8>(0x805AC3A8)));
        mem<s32>(gc<u8>(0x805AC3B0)) = P(mem<s32>(gc<u8>(0x805AC3AC)));
        mem<s32>(gc<u8>(0x805AC3A8)) = P(mem<s32>(gc<u8>(0x805AC3AC)));
        mem<s32>(gc<u8>(0x805AC3AC)) += 384;
      }
      mem<u16>(mem<s32>(gc<u8>(0x805AC3B0))) = 5;
      mem<u32>(mem<s32>(gc<u8>(0x805AC3B0)) + 2) = P(mem<u32>(&v7[4 * (u8)mem<u8>(gc<u8>(0x805AC403)) + 60]));
      mem<u32>(mem<s32>(gc<u8>(0x805AC3B0)) + 6) = P(mem<u32>(&v7[((4 * v104) & 0x3FC) + 60]));
      mem<s32>(gc<u8>(0x805AC3B0)) += 10;
    }
    if ( mem<s32>(gc<u8>(0x805AC3B0)) + 6 > (u32)(mem<s32>(gc<u8>(0x805AC3AC)) - 8) )
    {
      mem<u16>(mem<s32>(gc<u8>(0x805AC3B0))) = 13;
      mem<u32>(mem<s32>(gc<u8>(0x805AC3B0)) + 2) = P(mem<s32>(gc<u8>(0x805AC3AC)));
      v108 = (hiword(mem<s32>(gc<u8>(0x805AC3B0))) + 8 - hiword(mem<s32>(gc<u8>(0x805AC3A8))) + 3) & 0xFFFC;
      if ( mem<s32>(gc<u8>(0x805AC39C)) )
      {
        mem<u16>(mem<s32>(gc<u8>(0x805AC39C)) + 6) = P(v108);
        DCStoreRangeNoSync(P(mem<s32>(gc<u8>(0x805AC3A0))), (u16)mem<s16>(gc<u8>(0x805AC3A4)));
      }
      else
      {
        mem<s16>(gc<u8>(0x805AC3B4)) = P((hiword(mem<s32>(gc<u8>(0x805AC3B0))) + 8 - hiword(mem<s32>(gc<u8>(0x805AC3A8))) + 3) & 0xFFFC);
      }
      mem<s32>(gc<u8>(0x805AC39C)) = P(mem<s32>(gc<u8>(0x805AC3B0)));
      mem<s16>(gc<u8>(0x805AC3A4)) = P(v108);
      mem<s32>(gc<u8>(0x805AC3A0)) = P(mem<s32>(gc<u8>(0x805AC3A8)));
      mem<s32>(gc<u8>(0x805AC3B0)) = P(mem<s32>(gc<u8>(0x805AC3AC)));
      mem<s32>(gc<u8>(0x805AC3A8)) = P(mem<s32>(gc<u8>(0x805AC3AC)));
      mem<s32>(gc<u8>(0x805AC3AC)) += 384;
    }
    mem<u16>(mem<s32>(gc<u8>(0x805AC3B0))) = 6;
    mem<u32>(mem<s32>(gc<u8>(0x805AC3B0)) + 2) = P(mem<u32>(&v7[4 * (u8)mem<u8>(gc<u8>(0x805AC404)) + 40]));
    v109 = mem<u32>(v7);
    v110 = P(mem<u32>(v7));
    v111 = P((s16*)(mem<u32>(v7) + 4));
    mem<s32>(gc<u8>(0x805AC3B0)) += 6;
    DoDepopFade(P(v110), P(v111), P((s32*)v7 + 1));
    DoDepopFade(P((s32*)(v109 + 6)), P((s16*)(v109 + 10)), P((s32*)v7 + 2));
    DoDepopFade(P((s32*)(v109 + 12)), P((s16*)(v109 + 16)), P((s32*)v7 + 3));
    DoDepopFade(P((s32*)(v109 + 18)), P((s16*)(v109 + 22)), P((s32*)v7 + 4));
    DoDepopFade(P((s32*)(v109 + 24)), P((s16*)(v109 + 28)), P((s32*)v7 + 5));
    DoDepopFade(P((s32*)(v109 + 30)), P((s16*)(v109 + 34)), P((s32*)v7 + 6));
    DoDepopFade(P((s32*)(v109 + 36)), P((s16*)(v109 + 40)), P((s32*)v7 + 7));
    DoDepopFade(P((s32*)(v109 + 42)), P((s16*)(v109 + 46)), P((s32*)v7 + 8));
    DoDepopFade(P((s32*)(v109 + 48)), P((s16*)(v109 + 52)), P((s32*)v7 + 9));
    DCFlushRangeNoSync(P(v109), 54);
  }
  if ( mem<s32>(gc<u8>(0x805AC3B0)) + 6 > (u32)(mem<s32>(gc<u8>(0x805AC3AC)) - 8) )
  {
    mem<u16>(mem<s32>(gc<u8>(0x805AC3B0))) = 13;
    mem<u32>(mem<s32>(gc<u8>(0x805AC3B0)) + 2) = P(mem<s32>(gc<u8>(0x805AC3AC)));
    v112 = (hiword(mem<s32>(gc<u8>(0x805AC3B0))) + 8 - hiword(mem<s32>(gc<u8>(0x805AC3A8))) + 3) & 0xFFFC;
    if ( mem<s32>(gc<u8>(0x805AC39C)) )
    {
      mem<u16>(mem<s32>(gc<u8>(0x805AC39C)) + 6) = P(v112);
      DCStoreRangeNoSync(P(mem<s32>(gc<u8>(0x805AC3A0))), (u16)mem<s16>(gc<u8>(0x805AC3A4)));
    }
    else
    {
      mem<s16>(gc<u8>(0x805AC3B4)) = P((hiword(mem<s32>(gc<u8>(0x805AC3B0))) + 8 - hiword(mem<s32>(gc<u8>(0x805AC3A8))) + 3) & 0xFFFC);
    }
    mem<s32>(gc<u8>(0x805AC39C)) = P(mem<s32>(gc<u8>(0x805AC3B0)));
    mem<s16>(gc<u8>(0x805AC3A4)) = P(v112);
    mem<s32>(gc<u8>(0x805AC3A0)) = P(mem<s32>(gc<u8>(0x805AC3A8)));
    mem<s32>(gc<u8>(0x805AC3B0)) = P(mem<s32>(gc<u8>(0x805AC3AC)));
    mem<s32>(gc<u8>(0x805AC3A8)) = P(mem<s32>(gc<u8>(0x805AC3AC)));
    mem<s32>(gc<u8>(0x805AC3AC)) += 384;
  }
  v113 = 0;
  mem<u16>(mem<s32>(gc<u8>(0x805AC3B0))) = 17;
  mem<u32>(mem<s32>(gc<u8>(0x805AC3B0)) + 2) = P(mem<s32>(gc<u8>(0x805AC3C8)));
  mem<s32>(gc<u8>(0x805AC3B0)) += 6;
  while ( v113 < (u32)(u8)mem<u8>(gc<u8>(0x805AC401)) )
  {
    v114 = P((char*)(gc<u8>(0x80597310)) + 188 * v113);
    if ( v114[80] == 1 && v114[81] )
    {
      if ( mem<s32>(gc<u8>(0x805AC3B0)) + 6 > (u32)(mem<s32>(gc<u8>(0x805AC3AC)) - 8) )
      {
        mem<u16>(mem<s32>(gc<u8>(0x805AC3B0))) = 13;
        mem<u32>(mem<s32>(gc<u8>(0x805AC3B0)) + 2) = P(mem<s32>(gc<u8>(0x805AC3AC)));
        v115 = (hiword(mem<s32>(gc<u8>(0x805AC3B0))) + 8 - hiword(mem<s32>(gc<u8>(0x805AC3A8))) + 3) & 0xFFFC;
        if ( mem<s32>(gc<u8>(0x805AC39C)) )
        {
          mem<u16>(mem<s32>(gc<u8>(0x805AC39C)) + 6) = P(v115);
          DCStoreRangeNoSync(P(mem<s32>(gc<u8>(0x805AC3A0))), (u16)mem<s16>(gc<u8>(0x805AC3A4)));
        }
        else
        {
          mem<s16>(gc<u8>(0x805AC3B4)) = P((hiword(mem<s32>(gc<u8>(0x805AC3B0))) + 8 - hiword(mem<s32>(gc<u8>(0x805AC3A8))) + 3) & 0xFFFC);
        }
        mem<s32>(gc<u8>(0x805AC39C)) = P(mem<s32>(gc<u8>(0x805AC3B0)));
        mem<s16>(gc<u8>(0x805AC3A4)) = P(v115);
        mem<s32>(gc<u8>(0x805AC3A0)) = P(mem<s32>(gc<u8>(0x805AC3A8)));
        mem<s32>(gc<u8>(0x805AC3B0)) = P(mem<s32>(gc<u8>(0x805AC3AC)));
        mem<s32>(gc<u8>(0x805AC3A8)) = P(mem<s32>(gc<u8>(0x805AC3AC)));
        mem<s32>(gc<u8>(0x805AC3AC)) += 384;
      }
      mem<u16>(mem<s32>(gc<u8>(0x805AC3B0))) = 9;
      mem<u32>(mem<s32>(gc<u8>(0x805AC3B0)) + 2) = P(mem<u32>(&v114[4 * (u8)mem<u8>(gc<u8>(0x805AC404)) + 40]));
      mem<s32>(gc<u8>(0x805AC3B0)) += 6;
    }
    ++v113;
  }
  if ( mem<s32>(gc<u8>(0x805AC3BC)) )
  {
    if ( mem<s32>(gc<u8>(0x805AC3B0)) + 10 > (u32)(mem<s32>(gc<u8>(0x805AC3AC)) - 8) )
    {
      mem<u16>(mem<s32>(gc<u8>(0x805AC3B0))) = 13;
      mem<u32>(mem<s32>(gc<u8>(0x805AC3B0)) + 2) = P(mem<s32>(gc<u8>(0x805AC3AC)));
      v116 = (hiword(mem<s32>(gc<u8>(0x805AC3B0))) + 8 - hiword(mem<s32>(gc<u8>(0x805AC3A8))) + 3) & 0xFFFC;
      if ( mem<s32>(gc<u8>(0x805AC39C)) )
      {
        mem<u16>(mem<s32>(gc<u8>(0x805AC39C)) + 6) = P(v116);
        DCStoreRangeNoSync(P(mem<s32>(gc<u8>(0x805AC3A0))), (u16)mem<s16>(gc<u8>(0x805AC3A4)));
      }
      else
      {
        mem<s16>(gc<u8>(0x805AC3B4)) = P((hiword(mem<s32>(gc<u8>(0x805AC3B0))) + 8 - hiword(mem<s32>(gc<u8>(0x805AC3A8))) + 3) & 0xFFFC);
      }
      mem<s32>(gc<u8>(0x805AC39C)) = P(mem<s32>(gc<u8>(0x805AC3B0)));
      mem<s16>(gc<u8>(0x805AC3A4)) = P(v116);
      mem<s32>(gc<u8>(0x805AC3A0)) = P(mem<s32>(gc<u8>(0x805AC3A8)));
      mem<s32>(gc<u8>(0x805AC3B0)) = P(mem<s32>(gc<u8>(0x805AC3AC)));
      mem<s32>(gc<u8>(0x805AC3A8)) = P(mem<s32>(gc<u8>(0x805AC3AC)));
      mem<s32>(gc<u8>(0x805AC3AC)) += 384;
    }
    mem<u16>(mem<s32>(gc<u8>(0x805AC3B0))) = 18;
    mem<u16>(mem<s32>(gc<u8>(0x805AC3B0)) + 2) = 0x8000;
    mem<u16>(mem<s32>(gc<u8>(0x805AC3B0)) + 4) = 10;
    mem<u32>(mem<s32>(gc<u8>(0x805AC3B0)) + 6) = P(P(gc<u8>(0x803CFC40)));
    mem<s32>(gc<u8>(0x805AC3B0)) += 10;
  }
  if ( mem<s32>(gc<u8>(0x805AC3B0)) + 10 > (u32)(mem<s32>(gc<u8>(0x805AC3AC)) - 8) )
  {
    mem<u16>(mem<s32>(gc<u8>(0x805AC3B0))) = 13;
    mem<u32>(mem<s32>(gc<u8>(0x805AC3B0)) + 2) = P(mem<s32>(gc<u8>(0x805AC3AC)));
    v117 = (hiword(mem<s32>(gc<u8>(0x805AC3B0))) + 8 - hiword(mem<s32>(gc<u8>(0x805AC3A8))) + 3) & 0xFFFC;
    if ( mem<s32>(gc<u8>(0x805AC39C)) )
    {
      mem<u16>(mem<s32>(gc<u8>(0x805AC39C)) + 6) = P(v117);
      DCStoreRangeNoSync(P(mem<s32>(gc<u8>(0x805AC3A0))), (u16)mem<s16>(gc<u8>(0x805AC3A4)));
    }
    else
    {
      mem<s16>(gc<u8>(0x805AC3B4)) = P((hiword(mem<s32>(gc<u8>(0x805AC3B0))) + 8 - hiword(mem<s32>(gc<u8>(0x805AC3A8))) + 3) & 0xFFFC);
    }
    mem<s32>(gc<u8>(0x805AC39C)) = P(mem<s32>(gc<u8>(0x805AC3B0)));
    mem<s16>(gc<u8>(0x805AC3A4)) = P(v117);
    mem<s32>(gc<u8>(0x805AC3A0)) = P(mem<s32>(gc<u8>(0x805AC3A8)));
    mem<s32>(gc<u8>(0x805AC3B0)) = P(mem<s32>(gc<u8>(0x805AC3AC)));
    mem<s32>(gc<u8>(0x805AC3A8)) = P(mem<s32>(gc<u8>(0x805AC3AC)));
    mem<s32>(gc<u8>(0x805AC3AC)) += 384;
  }
  mem<u16>(mem<s32>(gc<u8>(0x805AC3B0))) = 14;
  mem<u32>(mem<s32>(gc<u8>(0x805AC3B0)) + 2) = P(mem<s32>(gc<u8>(0x805AC3C8)));
  mem<u32>(mem<s32>(gc<u8>(0x805AC3B0)) + 6) = P(a1);
  v118 = P((u16*)(mem<s32>(gc<u8>(0x805AC3B0)) + 10));
  mem<s32>(gc<u8>(0x805AC3B0)) += 12;
  mem<u16>(v118) = 15;
  if ( mem<s32>(gc<u8>(0x805AC39C)) )
  {
    mem<u16>(mem<s32>(gc<u8>(0x805AC39C)) + 6) = P((mem<s32>(gc<u8>(0x805AC3B0)) - mem<s32>(gc<u8>(0x805AC3A8)) + 3) & 0xFFFC);
    DCStoreRangeNoSync(P(mem<s32>(gc<u8>(0x805AC3A0))), (u16)mem<s16>(gc<u8>(0x805AC3A4)));
  }
  else
  {
    mem<s16>(gc<u8>(0x805AC3B4)) = P((mem<s32>(gc<u8>(0x805AC3B0)) - mem<s32>(gc<u8>(0x805AC3A8)) + 3) & 0xFFFC);
  }
  DCStoreRangeNoSync(P(mem<s32>(gc<u8>(0x805AC3A8))), mem<s32>(gc<u8>(0x805AC3B0)) - mem<s32>(gc<u8>(0x805AC3A8)));
  return result;
}

// 80221F04 salSynthSendMessage
s32 salSynthSendMessage(s32 a1, s32 a2) {
  if ( mem<s32>(gc<u8>(0x805AC3D4)) )
    return call_fn<s32>(mem<u32>(gc<u8>(0x805AC3D4)), a2, mem<u32>(a1 + 24));
  else
    return 0;
}

// 80221F48 salActivateVoice
s32 salActivateVoice(s32 a1, u8 a2) {
    s32 v4 = 0;

  if ( mem<u8>(a1 + 240) )
  {
    salDeactivateVoice(a1);
    mem<u32>(a1 + 36) |= 0x20u;
  }
  mem<u8>(a1 + 241) = 0;
  v4 = mem<s32>(gc<u8>(0x80597358) + 4 * (47 * a2));
  mem<u32>(a1 + 12) = P(v4);
  if ( v4 )
    mem<u32>(mem<u32>(a1 + 12) + 16) = P(a1);
  mem<u32>(a1 + 16) = 0;
  mem<s32>(gc<u8>(0x80597358) + 4 * (47 * a2)) = P(a1);
  mem<u8>(a1 + 242) = 0;
  mem<u8>(a1 + 240) = 1;
  mem<u8>(a1 + 243) = P(a2);
  return 0;
}

// 80221FE8 salDeactivateVoice
s32 salDeactivateVoice(s32 a1) {
    s32 v1 = 0;
    s32 v2 = 0;

  if ( mem<u8>(a1 + 240) )
  {
    v1 = mem<u32>(a1 + 16);
    if ( v1 )
      mem<u32>(v1 + 12) = P(mem<u32>(a1 + 12));
    else
      mem<u32>((u32)(P(gc<u8>(0x80597310))) + 4 * (47 * mem<u8>(a1 + 243) + 18)) = mem<u32>(a1 + 12);
    v2 = mem<u32>(a1 + 12);
    if ( v2 )
      mem<u32>(v2 + 16) = P(mem<u32>(a1 + 16));
    mem<u8>(a1 + 240) = 0;
  }
  return a1;
}

// 80222048 salHandleAuxProcessing
s32 salHandleAuxProcessing() {
    BeFrame frame_(48);  // original stack layout
    auto v9 = frame_.ref<s32>(8);
    auto v10 = frame_.ref<s32>(12);
    auto v11 = frame_.ref<s32>(16);
    u8 v0 = 0;
    u32* i = nullptr;
    u32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    u32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 result = 0;

  v0 = 0;
  for ( i = P(P(gc<u8>(0x80597310))); ; i += 47 )
  {
    result = v0;
    if ( v0 >= (u32)(u8)mem<u8>(gc<u8>(0x805AC401)) )
      break;
    if ( mem<u8>(reinterpret_cast<u8*>(i) + 80) == 1 )
    {
      v2 = mem<u32>(i + (43));
      if ( v2 )
      {
        v3 = mem<u32>(i + (45));
        v4 = mem<u32>(i + (((u8)mem<u8>(gc<u8>(0x805AC403)) + 2) % 3 + 12));
        v9 = v4;
        v10 = v4 + 640;
        v11 = v4 + 1280;
        call_fn<void>(v2, 0, P((frame_ + 8)), v3);
        DCFlushRangeNoSync(P(v4), 1920);
      }
      if ( !mem<u32>(i + (21)) )
      {
        v5 = mem<u32>(i + (44));
        if ( v5 )
        {
          v6 = mem<u32>(i + (46));
          v7 = mem<u32>(i + (((u8)mem<u8>(gc<u8>(0x805AC403)) + 2) % 3 + 15));
          v9 = v7;
          v10 = v7 + 640;
          v11 = v7 + 1280;
          call_fn<void>(v5, 0, P((frame_ + 8)), v6);
          DCFlushRangeNoSync(P(v7), 1920);
        }
      }
    }
    ++v0;
  }
  return result;
}

// 802221A0 salCalcVolume
f32* salCalcVolume(char a1, f32* a2, u32 a3, u32 a4, s32 a5, s32 a6, f64 a7, f64 a8, f64 a9) {
    s32 v9 = 0;
    s32 v10 = 0;
    f32* v23 = nullptr;
    f64 v30 = 0;
    f64 v31 = 0;
    f64 v32 = 0;
    f64 v33 = 0;
    s32 v34 = 0;
    f64 v35 = 0;
    s32 v36 = 0;
    f64 v37 = 0;
    f64 v38 = 0;
    f64 v39 = 0;
    s32 v40 = 0;
    f64 v41 = 0;
    s32 v42 = 0;
    f64 v43 = 0;
    s32 v44 = 0;
    s32 v45 = 0;
    f32* v46 = nullptr;
    f64 v47 = 0;
    s32 v48 = 0;
    f64 v49 = 0;
    f64 v50 = 0;
    s32 v51 = 0;
    s32 v52 = 0;
    f64 v53 = 0;
    f64 v54 = 0;
    f64 v55 = 0;
    f64 v56 = 0;
    f64 v57 = 0;
    s32 v58 = 0;
    f32* v59 = nullptr;
    f64 v60 = 0;
    f64 v61 = 0;
    f64 v62 = 0;
    f64 v63 = 0;
    s32 v64 = 0;
    f32* result = nullptr;
    f64 v66 = 0;
    f64 v67 = 0;
    f64 v68 = 0;
    s32 v69 = 0;
    f32* v70 = nullptr;
    s32 v71 = 0;
    s32 v72 = 0;
    f64 v73 = 0;
    f64 v74 = 0;
    f64 v75 = 0;
    s32 v76 = 0;
    f64 v77 = 0;
    f64 v78 = 0;
    f64 v79 = 0;
    f64 v80 = 0;
    f64 v81 = 0;
    f64 v82 = 0;
    s32 v83 = 0;
    f64 v84 = 0;
    f64 v85 = 0;
    f64 v86 = 0;
    f64 v87 = 0;
    f64 v100 = 0;
    s64 v101 = 0;
    f64 v102 = 0;
    s64 v103 = 0;
    s64 v104 = 0;
    s64 v105 = 0;
    s64 v106 = 0;
    f32 FP25 = 0;
    f32 FP26 = 0;
  v23 = P(P(gc<u8>(0x803CFA24)));
  if ( !a1 )
    v23 = P((f32*)(gc<u8>(0x803D1698)));
  if ( a3 == 0x800000 )
  {
    a3 = 0;
    a4 = 8323072;
  }
  v100 = a3 > 0x10000 ? a3 - 0x10000 : 0;
  v102 = a4 > 0x10000 ? a4 - 0x10000 : 0;
  v30 = (f32)(2.4220301e-07f * (f32)((f64)(u32)(a3 > 0x10000 ? a3 - 0x10000 : 0)));
  v31 = (f32)(2.4220301e-07f * (f32)((f64)(u32)(a4 > 0x10000 ? a4 - 0x10000 : 0)));
  if ( a6 )
  {
    FP26 = (f32)fmod( (f32)(2.4220301e-07f * (f32)((f64)(u32)(a3 > 0x10000 ? a3 - 0x10000 : 0))), 1.0);
    v9 = (u32)(v30);
    v32 = (f32)(2.0f - (f32)v30);
    FP25 = (f32)fmod(v32, 1.0);
    v10 = (u32)(v32);
  }
  if ( a5 )
    v30 = (f32)(1.0f + (f32)(0.76604f * (f32)((f32)v30 - 1.0f)));
  v33 = (f32)fmod(v30, 1.0);
  v34 = (u32)(v30);
  v35 = (f32)fmod(v31, 1.0);
  v36 = (u32)(v31);
  v37 = (f32)(2.0f - (f32)v30);
  v38 = (f32)(2.0f - (f32)v31);
  v39 = (f32)fmod(v37, 1.0);
  v40 = (u32)(v37);
  v41 = (f32)fmod(v38, 1.0);
  v42 = (u32)(v38);
  v43 = (f32)(127.0f * (f32)a7);
  v44 = (u32)(v43);
  if ( a6 )
  {
    v106 = (u32)v44 | 0x4330000000000000LL;
    v69 = v36;
    v70 = P((v23 + (v44)));
    v71 = v42;
    v72 = v34;
    v73 = (f32)(1.0f - (f32)v35);
    v74 = (f32)(1.0f - (f32)v41);
    v75 = (f32)(1.0f - (f32)v33);
    v76 = v40;
    v77 = (f32)((f32)((f32)((f32)(1.0f - (f32)((f32)v43 - (f32)((f64)(u32)((u32)v44)))) * mem<f32>(v70)) + (f32)((f32)((f32)v43 - (f32)((f64)(u32)((u32)v44))) * mem<f32>(v70 + (1)))) * (f32)((f32)((f32)(1.0f - (f32)v35) * mem<f32>(gc<u8>(0x803D189C) + 4 * (v69))) + (f32)((f32)v35 * mem<f32>(gc<u8>(0x803D18A0) + 4 * (v69)))));
    v78 = (f32)((f32)((f32)((f32)(1.0f - (f32)((f32)v43 - (f32)((f64)(u32)((u32)v44)))) * mem<f32>(v70)) + (f32)((f32)((f32)v43 - (f32)((f64)(u32)((u32)v44))) * mem<f32>(v70 + (1)))) * (f32)((f32)((f32)(1.0f - (f32)v41) * mem<f32>(gc<u8>(0x803D189C) + 4 * (v71))) + (f32)((f32)v41 * mem<f32>(gc<u8>(0x803D18A0) + 4 * (v71)))));
    v79 = (f32)(1.0f - (f32)v39);
    v80 = (f32)(127.0f * (f32)a8);
    v81 = (f32)(1.0f - (f32)FP26);
    v82 = (f32)(1.0f - (f32)FP25);
    mem<f32>(a2 + (1)) = (f32)v78 * (f32)((f32)((f32)(1.0f - (f32)v33) * mem<f32>(gc<u8>(0x803D189C) + 4 * (v72))) + (f32)((f32)v33 * mem<f32>(gc<u8>(0x803D18A0) + 4 * (v72))));
    mem<f32>(a2) = (f32)v78 * (f32)((f32)((f32)v79 * mem<f32>(gc<u8>(0x803D189C) + 4 * (v76))) + (f32)((f32)v39 * mem<f32>(gc<u8>(0x803D18A0) + 4 * (v76))));
    mem<f32>(a2 + (7)) = (f32)v77 * (f32)((f32)((f32)v81 * mem<f32>(gc<u8>(0x803D18AC) + 4 * (v9))) + (f32)((f32)FP26 * mem<f32>(gc<u8>(0x803D18A0) + 4 * (v9))));
    mem<f32>(a2 + (6)) = (f32)v77 * (f32)((f32)((f32)v82 * mem<f32>(gc<u8>(0x803D18AC) + 4 * (v10))) + (f32)((f32)FP25 * mem<f32>(gc<u8>(0x803D18A0) + 4 * (v10))));
    v83 = (u32)(v80);
    v104 = (u32)v83 | 0x4330000000000000LL;
    v84 = mem<f32>(v23 + (v83));
    result = P((v23 + (v83)));
    v85 = 0.0f;
    v86 = (f32)((f32)((f32)(1.0f - (f32)((f32)v80 - (f32)((f64)(u32)((u32)v83)))) * (f32)v84) + (f32)((f32)((f32)v80 - (f32)((f64)(u32)((u32)v83))) * mem<f32>(result + (1))));
    mem<f32>(a2 + (5)) = 0.7079f * (f32)((f32)((f32)((f32)(1.0f - (f32)((f32)v80 - (f32)((f64)(u32)((u32)v83)))) * (f32)v84) + (f32)((f32)((f32)v80 - (f32)((f64)(u32)((u32)v83))) * mem<f32>(result + (1)))) * (f32)((f32)((f32)v73 * mem<f32>(gc<u8>(0x803D189C) + 4 * (v69))) + (f32)((f32)v35 * mem<f32>(gc<u8>(0x803D18A0) + 4 * (v69)))));
    v87 = (f32)((f32)v86 * (f32)((f32)((f32)v74 * mem<f32>(gc<u8>(0x803D189C) + 4 * (v71))) + (f32)((f32)v41 * mem<f32>(gc<u8>(0x803D18A0) + 4 * (v71)))));
    mem<f32>(a2 + (4)) = (f32)v87 * (f32)((f32)((f32)v75 * mem<f32>(gc<u8>(0x803D189C) + 4 * (v72))) + (f32)((f32)v33 * mem<f32>(gc<u8>(0x803D18A0) + 4 * (v72))));
    mem<f32>(a2 + (3)) = (f32)v87 * (f32)((f32)((f32)v79 * mem<f32>(gc<u8>(0x803D189C) + 4 * (v76))) + (f32)((f32)v39 * mem<f32>(gc<u8>(0x803D18A0) + 4 * (v76))));
    mem<f32>(a2 + (2)) = v85;
    mem<f32>(a2 + (8)) = v85;
  }
  else
  {
    v103 = (u32)v44 | 0x4330000000000000LL;
    v45 = v36;
    v47 = (f32)(1.0f - (f32)v35);
    v48 = v42;
    v49 = mem<f32>(v23 + (v44));
    v46 = P((v23 + (v44)));
    v50 = (f32)(127.0f * (f32)a8);
    v51 = v34;
    v52 = v40;
    v54 = (f32)(1.0f - (f32)v33);
    v55 = (f32)((f32)((f32)(1.0f - (f32)((f32)v43 - (f32)((f64)(u32)((u32)v44)))) * (f32)v49) + (f32)((f32)((f32)v43 - (f32)((f64)(u32)((u32)v44))) * mem<f32>(v46 + (1))));
    v56 = (f32)(1.0f - (f32)v39);
    v53 = (f32)(1.0f - (f32)v41);
    mem<f32>(a2 + (2)) = 0.7079f * (f32)((f32)((f32)((f32)(1.0f - (f32)((f32)v43 - (f32)((f64)(u32)((u32)v44)))) * (f32)v49) + (f32)((f32)((f32)v43 - (f32)((f64)(u32)((u32)v44))) * mem<f32>(v46 + (1)))) * (f32)((f32)((f32)(1.0f - (f32)v35) * mem<f32>(gc<u8>(0x803D189C) + 4 * (v45))) + (f32)((f32)v35 * mem<f32>(gc<u8>(0x803D18A0) + 4 * (v45)))));
    v57 = (f32)((f32)v55 * (f32)((f32)((f32)v53 * mem<f32>(gc<u8>(0x803D189C) + 4 * (v48))) + (f32)((f32)v41 * mem<f32>(gc<u8>(0x803D18A0) + 4 * (v48)))));
    mem<f32>(a2 + (1)) = (f32)v57 * (f32)((f32)((f32)v54 * mem<f32>(gc<u8>(0x803D189C) + 4 * (v51))) + (f32)((f32)v33 * mem<f32>(gc<u8>(0x803D18A0) + 4 * (v51))));
    mem<f32>(a2) = (f32)v57 * (f32)((f32)((f32)v56 * mem<f32>(gc<u8>(0x803D189C) + 4 * (v52))) + (f32)((f32)v39 * mem<f32>(gc<u8>(0x803D18A0) + 4 * (v52))));
    v58 = (u32)(v50);
    v101 = (u32)v58 | 0x4330000000000000LL;
    v60 = (f32)(127.0f * (f32)a9);
    v61 = mem<f32>(v23 + (v58));
    v59 = P((v23 + (v58)));
    v62 = (f32)((f32)((f32)(1.0f - (f32)((f32)v50 - (f32)((f64)(u32)((u32)v58)))) * (f32)v61) + (f32)((f32)((f32)v50 - (f32)((f64)(u32)((u32)v58))) * mem<f32>(v59 + (1))));
    mem<f32>(a2 + (5)) = 0.7079f * (f32)((f32)((f32)((f32)(1.0f - (f32)((f32)v50 - (f32)((f64)(u32)((u32)v58)))) * (f32)v61) + (f32)((f32)((f32)v50 - (f32)((f64)(u32)((u32)v58))) * mem<f32>(v59 + (1)))) * (f32)((f32)((f32)v47 * mem<f32>(gc<u8>(0x803D189C) + 4 * (v45))) + (f32)((f32)v35 * mem<f32>(gc<u8>(0x803D18A0) + 4 * (v45)))));
    v63 = (f32)((f32)v62 * (f32)((f32)((f32)v53 * mem<f32>(gc<u8>(0x803D189C) + 4 * (v48))) + (f32)((f32)v41 * mem<f32>(gc<u8>(0x803D18A0) + 4 * (v48)))));
    mem<f32>(a2 + (4)) = (f32)v63 * (f32)((f32)((f32)v54 * mem<f32>(gc<u8>(0x803D189C) + 4 * (v51))) + (f32)((f32)v33 * mem<f32>(gc<u8>(0x803D18A0) + 4 * (v51))));
    mem<f32>(a2 + (3)) = (f32)v63 * (f32)((f32)((f32)v56 * mem<f32>(gc<u8>(0x803D189C) + 4 * (v52))) + (f32)((f32)v39 * mem<f32>(gc<u8>(0x803D18A0) + 4 * (v52))));
    v64 = (u32)(v60);
    v105 = (u32)v64 | 0x4330000000000000LL;
    v66 = mem<f32>(v23 + (v64));
    result = P((v23 + (v64)));
    v67 = (f32)((f32)((f32)(1.0f - (f32)((f32)v60 - (f32)((f64)(u32)((u32)v64)))) * (f32)v66) + (f32)((f32)((f32)v60 - (f32)((f64)(u32)((u32)v64))) * mem<f32>(result + (1))));
    mem<f32>(a2 + (8)) = 0.7079f * (f32)((f32)((f32)((f32)(1.0f - (f32)((f32)v60 - (f32)((f64)(u32)((u32)v64)))) * (f32)v66) + (f32)((f32)((f32)v60 - (f32)((f64)(u32)((u32)v64))) * mem<f32>(result + (1)))) * (f32)((f32)((f32)v47 * mem<f32>(gc<u8>(0x803D189C) + 4 * (v45))) + (f32)((f32)v35 * mem<f32>(gc<u8>(0x803D18A0) + 4 * (v45)))));
    v68 = (f32)((f32)v67 * (f32)((f32)((f32)v53 * mem<f32>(gc<u8>(0x803D189C) + 4 * (v48))) + (f32)((f32)v41 * mem<f32>(gc<u8>(0x803D18A0) + 4 * (v48)))));
    mem<f32>(a2 + (7)) = (f32)v68 * (f32)((f32)((f32)v54 * mem<f32>(gc<u8>(0x803D189C) + 4 * (v51))) + (f32)((f32)v33 * mem<f32>(gc<u8>(0x803D18A0) + 4 * (v51))));
    mem<f32>(a2 + (6)) = (f32)v68 * (f32)((f32)((f32)v56 * mem<f32>(gc<u8>(0x803D189C) + 4 * (v52))) + (f32)((f32)v39 * mem<f32>(gc<u8>(0x803D18A0) + 4 * (v52))));
  }
  return result;
}

// 80222890 CalcEmitter
s32 CalcEmitter(s32 a1, f32* a2, f32* a3, f32* a4, f32* a5, f32* a6, f32* a7) {
    BeFrame frame_(240);  // original stack layout
    auto v72 = frame_.ref<f32>(8);
    auto v73 = frame_.ref<f32>(12);
    auto v74 = frame_.ref<f32>(16);
    auto v75 = frame_.ref<f32>(20);
    auto v76 = frame_.ref<f32>(24);
    auto v77 = frame_.ref<f32>(28);
    auto v78 = frame_.ref<f32>(32);
    auto v79 = frame_.ref<f32>(36);
    auto v80 = frame_.ref<f64>(40);
    auto v81 = frame_.ref<f64>(48);
    auto v82 = frame_.ref<f64>(56);
    f64 v15 = 0;
    f64 v17 = 0;
    f64 v19 = 0;
    f64 v20 = 0;
    f64 v22 = 0;
    f64 v23 = 0;
    f64 v24 = 0;
    s32 v25 = 0;
    u32 v30 = 0;
    f64 v31 = 0;
    f64 v32 = 0;
    f64 v33 = 0;
    f64 v34 = 0;
    f64 v35 = 0;
    f64 v36 = 0;
    f64 v37 = 0;
    f64 v38 = 0;
    f64 v39 = 0;
    s32 v40 = 0;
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
    f64 v61 = 0;
    s32 result = 0;
    f64 v63 = 0;
  v15 = 0.0f;
  v17 = 1.0f;
  mem<f32>(a2) = 0.0f;
  v19 = v15;
  v20 = v17;
  mem<f32>(a3) = v17;
  v22 = v17;
  v23 = v15;
  v24 = v15;
  v25 = mem<s32>(gc<u8>(0x805AC3E8));
  v30 = 0;
  while ( v25 )
  {
    v31 = (f32)(mem<f32>(a1 + 16) - (f32)(mem<f32>(v25 + 12) + (f32)(mem<f32>(v25 + 40) * mem<f32>(v25 + 24))));
    v32 = (f32)(mem<f32>(a1 + 20) - (f32)(mem<f32>(v25 + 16) + (f32)(mem<f32>(v25 + 44) * mem<f32>(v25 + 24))));
    v33 = (f32)(mem<f32>(a1 + 24) - (f32)(mem<f32>(v25 + 20) + (f32)(mem<f32>(v25 + 48) * mem<f32>(v25 + 24))));
    v34 = (f32)((f32)((f32)v33 * (f32)v33) + (f32)((f32)((f32)v31 * (f32)v31) + (f32)((f32)v32 * (f32)v32)));
    if ( v34 > v15 )
    {
      v35 = __frsqrte(v34);
      v36 = 0.5 * v35 * (3.0 - v34 * (v35 * v35));
      v37 = 0.5 * v36 * (3.0 - v34 * (v36 * v36));
      v74 = v34 * (0.5 * v37 * (3.0 - v34 * (v37 * v37)));
      v34 = v74;
    }
    if ( mem<f32>(a1 + 40) >= v34 )
    {
      v38 = (f32)((f32)v34 / mem<f32>(a1 + 40));
      if ( mem<f32>(a1 + 52) < (f64)0.0f )
        v39 = (f32)(mem<f32>(v25 + 136) * (f32)(mem<f32>(a1 + 48) + (f32)((f32)(mem<f32>(a1 + 44) - mem<f32>(a1 + 48)) * (f32)(1.0f - (f32)((f32)((f32)(1.0f + mem<f32>(a1 + 52)) * (f32)v38) - (f32)(mem<f32>(a1 + 52) * (f32)(1.0f - (f32)((f32)(1.0f - (f32)v38) * (f32)(1.0f - (f32)v38)))))))));
      else
        v39 = (f32)(mem<f32>(v25 + 136) * (f32)(mem<f32>(a1 + 48) + (f32)((f32)(mem<f32>(a1 + 44) - mem<f32>(a1 + 48)) * (f32)(1.0f - (f32)((f32)((f32)(1.0f - mem<f32>(a1 + 52)) * (f32)v38) + (f32)((f32)v38 * (f32)(mem<f32>(a1 + 52) * (f32)v38)))))));
      if ( (mem<u32>(a1 + 12) & 0x180) != 0 && mem<s32>(gc<u8>(0x805AC3D8)) )
      {
        call_fn<s32>(mem<u32>(gc<u8>(0x805AC3D8)), a1, v25 + 12, v25 + 40, v25 + 64, a1 + 16, a1 + 28, (frame_ + 20), (frame_ + 24));
        v39 = (f32)((f32)v39 * (f32)(1.0f - v75));
      }
      else
      {
        v76 = 0.0f;
      }
      if ( mem<u8>(gc<u8>(0x805AC3DF)) )
      {
        mem<f32>(a2) = mem<f32>(a2) + (f32)v39;
      }
      else if ( mem<f32>(a2) < v39 )
      {
        mem<f32>(a2) = v39;
      }
      v40 = mem<u32>(a1 + 12);
      if ( (v40 & 0x80000) == 0 )
      {
        if ( (v40 & 8) != 0 || (mem<u32>(v25 + 8) & 1) != 0 )
        {
          v41 = (f32)(mem<f32>(v25 + 28) - mem<f32>(a1 + 28));
          v42 = (f32)(mem<f32>(v25 + 32) - mem<f32>(a1 + 32));
          v43 = (f32)(mem<f32>(v25 + 36) - mem<f32>(a1 + 36));
          v44 = (f32)((f32)((f32)v43 * (f32)v43) + (f32)((f32)((f32)v41 * (f32)v41) + (f32)((f32)v42 * (f32)v42)));
          if ( v44 > 0.0f )
          {
            v45 = __frsqrte(v44);
            v46 = 0.5 * v45 * (3.0 - v44 * (v45 * v45));
            v47 = 0.5 * v46 * (3.0 - v44 * (v46 * v46));
            v73 = v44 * (0.5 * v47 * (3.0 - v44 * (v47 * v47)));
            v44 = v73;
          }
          if ( v44 > 0.0f )
          {
            v48 = (f32)((f32)(mem<f32>(a1 + 16) + (f32)(mem<f32>(a1 + 28) * 0.016666668f)) - (f32)(mem<f32>(v25 + 12) + (f32)(mem<f32>(v25 + 28) * 0.016666668f)));
            v49 = (f32)((f32)(mem<f32>(a1 + 20) + (f32)(mem<f32>(a1 + 32) * 0.016666668f)) - (f32)(mem<f32>(v25 + 16) + (f32)(mem<f32>(v25 + 32) * 0.016666668f)));
            v50 = (f32)((f32)(mem<f32>(a1 + 24) + (f32)(mem<f32>(a1 + 36) * 0.016666668f)) - (f32)(mem<f32>(v25 + 20) + (f32)(mem<f32>(v25 + 36) * 0.016666668f)));
            v51 = (f32)((f32)((f32)v50 * (f32)v50) + (f32)((f32)((f32)v48 * (f32)v48) + (f32)((f32)v49 * (f32)v49)));
            if ( v51 > 0.0f )
            {
              v52 = __frsqrte(v51);
              v53 = 0.5 * v52 * (3.0 - v51 * (v52 * v52));
              v54 = 0.5 * v53 * (3.0 - v51 * (v53 * v53));
              v72 = v51 * (0.5 * v54 * (3.0 - v51 * (v54 * v54)));
              v51 = v72;
            }
            if ( v51 >= v34 )
            {
              mem<f32>(a3) = mem<f32>(v25 + 132) / (f32)(mem<f32>(v25 + 132) + (f32)v44);
            }
            else
            {
              v55 = (f32)(mem<f32>(v25 + 132) - (f32)v44);
              if ( v55 < 1e-05f )
                mem<f32>(a3) = 100000.0f * mem<f32>(v25 + 132);
              else
                mem<f32>(a3) = mem<f32>(v25 + 132) / (f32)v55;
            }
          }
        }
        if ( 0.0f == v34 )
        {
          mem<f32>(a7) = 0.0f;
        }
        else
        {
          salApplyMatrix(P((f32*)(v25 + 76)), P((f32*)(a1 + 16)), P((frame_ + 28)));
          v56 = v79;
          if ( v79 > (f64)0.0f )
          {
            if ( mem<f32>(v25 + 128) <= v56 )
              v58 = -1.0f;
            else
              v58 = (f32)((f32)-v56 / mem<f32>(v25 + 128));
            v19 = (f32)((f32)v19 + (f32)v58);
          }
          else
          {
            if ( -mem<f32>(v25 + 124) >= v56 )
              v57 = 1.0f;
            else
              v57 = (f32)((f32)-v56 / mem<f32>(v25 + 124));
            v19 = (f32)((f32)v19 + (f32)v57);
          }
          v59 = 0.0f;
          if ( 0.0f != v77 || v59 != v78 || v59 != v56 )
            salNormalizeVector(P((frame_ + 28)));
          v24 = (f32)((f32)v24 + v77);
          v23 = (f32)((f32)v23 - v78);
          if ( (mem<u32>(a1 + 12) & 0x80) != 0 && v20 > 0.0f )
            v20 = 0.0f;
          if ( v22 > v76 )
            v22 = v76;
        }
      }
    }
    v25 = mem<u32>(v25);
    ++v30;
  }
  if ( v30 )
  {
    *(u64*)(frame_ + 40) = v30 | 0x4330000000000000LL;
    v81 = v80;
    v82 = v80;
    v61 = (f32)((f64)(u32)(v30));
    mem<f32>(a4) = (f32)v24 / (f32)((f64)(u32)(v30));
    mem<f32>(a5) = (f32)v23 / (f32)v61;
    mem<f32>(a6) = (f32)v19 / (f32)((f64)(u32)(v30));
  }
  result = mem<u32>(a1 + 12);
  if ( (result & 0x80) != 0 )
  {
    if ( (result & 0x100) != 0 )
    {
      if ( v20 >= v22 )
        v63 = v20;
      else
        v63 = v22;
      mem<f32>(a7) = v63;
    }
    else
    {
      mem<f32>(a7) = v20;
    }
  }
  else if ( (result & 0x100) != 0 )
  {
    mem<f32>(a7) = v22;
  }
  else
  {
    mem<f32>(a7) = 0.0f;
  }
  return result;
}

// 80222F0C s3dKillAllEmitter
s32 s3dKillAllEmitter() {
    s32 result = 0;
    u32* i = nullptr;
    u32* v2 = nullptr;
    u32* v3 = nullptr;
    s32 v4 = 0;

  for ( i = (u32*)mem<s32>(gc<u8>(0x805AC3EC)); i; i = v2 )
  {
    v2 = P((u32*)mem<u32>(i));
    if ( mem<u8>(gc<u8>(0x805AC2A8)) )
    {
      hwDisableIrq();
      if ( (mem<u32>(i + (3)) & 0x10000) != 0 )
      {
        if ( mem<u32>(i) )
          mem<u32>(mem<u32>(i) + 4) = P(mem<u32>(i + (1)));
        v3 = P((u32*)mem<u32>(i + (1)));
        if ( v3 )
          mem<u32>(v3) = P(mem<u32>(i));
        else
          mem<s32>(gc<u8>(0x805AC3EC)) = P(mem<u32>(i));
        mem<u32>(i + (3)) = P((u16)mem<u32>(i + (3)));
        v4 = mem<u32>(i + (14));
        if ( v4 != -1 )
          synthSendKeyOff(v4);
      }
      result = hwEnableIrq();
    }
  }
  return result;
}

// 80222FC4 s3dKillEmitterByFXID
s32 s3dKillEmitterByFXID(s32 a1, s32 a2) {
    s32 v3 = 0;
    s32 i = 0;
    u16* v5 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;
    u32* v8 = nullptr;
    s32 v9 = 0;

  v3 = a1;
  for ( i = mem<s32>(gc<u8>(0x805AC3EC)); i; i = v6 )
  {
    v5 = P((u16*)v3);
    v6 = mem<u32>(i);
    v7 = a2;
    if ( a2 )
    {
      while ( 1 )
      {
        a1 = mem<u16>(i + 64);
        if ( a1 == mem<u16>(v5) )
          break;
        v5 += 5;
        if ( !--v7 )
          goto LABEL_15;
      }
      if ( mem<u8>(gc<u8>(0x805AC2A8)) )
      {
        hwDisableIrq();
        if ( (mem<u32>(i + 12) & 0x10000) != 0 )
        {
          if ( mem<u32>(i) )
            mem<u32>(mem<u32>(i) + 4) = P(mem<u32>(i + 4));
          v8 = P(mem<u32>(i + 4));
          if ( v8 )
            mem<u32>(v8) = P(mem<u32>(i));
          else
            mem<s32>(gc<u8>(0x805AC3EC)) = P(mem<u32>(i));
          mem<u32>(i + 12) = P((u16)mem<u32>(i + 12));
          v9 = mem<u32>(i + 56);
          if ( v9 != -1 )
            synthSendKeyOff(v9);
        }
        a1 = hwEnableIrq();
      }
    }
LABEL_15:
    ;
  }
  return a1;
}

// 802230C0 AddStartingEmitter
s32 AddStartingEmitter(s32 a1, f64 a2, f64 a3, f64 a4, f64 a5, f64 a6, f64 a7) {
    u32* v7 = nullptr;
    s32 v8 = 0;
    s32 v9 = 0;
    char v11 = 0;
    char* v12 = nullptr;
    f32* v13 = nullptr;
    u32* v14 = nullptr;
    u32* v15 = nullptr;
    s32 v16 = 0;
    char* v17 = nullptr;
    char v18 = 0;

  v7 = P(P(gc<u8>(0x805979F0)));
  v8 = 0;
  v9 = (u8)mem<u8>(gc<u8>(0x805AC3DE));
  if ( mem<u8>(gc<u8>(0x805AC3DE)) )
  {
    do
    {
      if ( mem<u32>(a1 + 60) == mem<u32>(v7) )
        break;
      v7 += 4;
      ++v8;
      --v9;
    }
    while ( v9 );
  }
  if ( v8 == (u8)mem<u8>(gc<u8>(0x805AC3DE)) )
  {
    if ( mem<u8>(gc<u8>(0x805AC3DE)) == 64 )
      return 0;
    v11 = mem<u8>(gc<u8>(0x805AC3DE));
    v12 = P((char*)(gc<u8>(0x805979F0)) + 16 * v8);
    mem<u32>(reinterpret_cast<u8*>(v12) + 4) = 0;
    mem<u32>(reinterpret_cast<u8*>(v12) + 8) = 0;
    mem<u16>(reinterpret_cast<u8*>(v12) + 12) = 0;
    mem<u32>(v12) = mem<u32>(a1 + 60);
    mem<u8>(gc<u8>(0x805AC3DE)) = P(v11 + 1);
  }
  if ( mem<u8>(gc<u8>(0x805AC3DD)) == 64 )
    return 0;
  v13 = P((f32*)mem<s32>(gc<u8>(0x805979F4) + 4 * (4 * v8)));
  if ( v13 )
  {
    while ( mem<u32>(v13) && mem<f32>(v13 + (1)) >= a2 )
      v13 = P(mem<u32>(v13));
    v14 = P((u32*)((char*)(gc<u8>(0x805983F0)) + ((32 * (u8)mem<u8>(gc<u8>(0x805AC3DD))) & 0x1FE0)));
    mem<u32>(v14) = P(mem<u32>(v13));
    mem<u32>(v13) = v14;
  }
  else
  {
    v15 = P((u32*)((char*)(gc<u8>(0x805983F0)) + ((32 * (u8)mem<u8>(gc<u8>(0x805AC3DD))) & 0x1FE0)));
    mem<u32>(v15) = 0;
    mem<s32>(gc<u8>(0x805979F4) + 4 * (4 * v8)) = P(v15);
  }
  v16 = (32 * (u8)mem<u8>(gc<u8>(0x805AC3DD))) & 0x1FE0;
  v17 = P((char*)(gc<u8>(0x805983F0)) + 32 * (u8)mem<u8>(gc<u8>(0x805AC3DD)));
  v18 = mem<u8>(gc<u8>(0x805AC3DD)) + 1;
  mem<u32>(reinterpret_cast<u8*>(v17) + 28) = P(a1);
  mem<f32>(reinterpret_cast<u8*>(v17) + 20) = a6;
  mem<f32>(reinterpret_cast<u8*>(v17) + 24) = a7;
  mem<f32>(reinterpret_cast<u8*>(v17) + 8) = a3;
  mem<f32>(reinterpret_cast<u8*>(v17) + 12) = a4;
  mem<f32>(reinterpret_cast<u8*>(v17) + 16) = a5;
  mem<u8>(gc<u8>(0x805AC3DD)) = P(v18);
  mem<f32>((char*)(gc<u8>(0x805983F0)) + v16 + 4) = a2;
  return 1;
}

// 80223214 StartContinousEmitters
s32 StartContinousEmitters() {
    s32 result = 0;
    s32 v5 = 0;
    s32* i = nullptr;
    s32 v7 = 0;
    s32* v8 = nullptr;
    u16* v9 = nullptr;
    f64 v10 = 0;
    s32 v11 = 0;
    u32 v12 = 0;
    s32 v13 = 0;
    u8* v14 = nullptr;
    u8 v15 = 0;
    u16* v16 = nullptr;
    u8 v17 = 0;
    u32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    f64 v21 = 0;
    f64 v22 = 0;
    f64 v23 = 0;
    f64 v24 = 0;
    f64 v25 = 0;
    s32 v26 = 0;
    s32 v27 = 0;
    s32 v28 = 0;
    s32 v29 = 0;
    s32 v30 = 0;
    f64 v31 = 0;
    s32 v32 = 0;
    f64 v33 = 0;
    s32 v34 = 0;
    s32 v35 = 0;
    u16* v36 = nullptr;
    u8 j = 0;
    u32 v38 = 0;
    s32 v39 = 0;
    char* v40 = nullptr;
    f32* v41 = nullptr;
    u32* v42 = nullptr;
    u16* v43 = nullptr;
    f64 v44 = 0;
    s32 v45 = 0;
    u32 v46 = 0;
    s32 v47 = 0;
    u8* v48 = nullptr;
    u8 v49 = 0;
    u16* v50 = nullptr;
    u8 v51 = 0;
    u32 v52 = 0;
    s32 v53 = 0;
    s32 v54 = 0;
    f64 v55 = 0;
    f64 v56 = 0;
    f64 v57 = 0;
    f64 v58 = 0;
    f64 v59 = 0;
    s32 v60 = 0;
    s32 v61 = 0;
    s32 v62 = 0;
    s32 v63 = 0;
    s32 v64 = 0;
    f64 v65 = 0;
    s32 v66 = 0;
    f64 v67 = 0;
    s32 v68 = 0;
    u16* v69 = nullptr;
    u8 k = 0;
    u32 v71 = 0;
    f32* m = nullptr;
    char v73 = 0;
    char* v74 = nullptr;
    f64 v75 = 0;
    s32 v76 = 0;
  if ( mem<u8>(gc<u8>(0x805AC3DF)) )
  {
    result = (s32)(gc<u8>(0x80590000));
    v5 = 0;
    for ( i = (s32*)(gc<u8>(0x805979F0)); ; i += 4 )
    {
      if ( v5 >= (u8)mem<u8>(gc<u8>(0x805AC3DE)) )
        goto LABEL_130;
      v7 = mem<s32>(i + (1));
      v8 = P(i + 2);
      v9 = P(i + 3);
      while ( v7 )
      {
        if ( mem<s32>(v8) )
        {
          if ( !mem<u8>(gc<u8>(0x805AC3E0)) || mem<s32>(i) >= 0 || (result = mem<u32>(mem<s32>(i + (1)) + 28), (u16)mem<u16>(v9) >= (s32)mem<u8>(result + 67)) )
          {
            v10 = (f32)(mem<f32>(v7 + 4) - mem<f32>(mem<s32>(v8) + 4));
            if ( v10 <= 0.08f )
              goto LABEL_60;
            if ( v10 > 0.15f )
            {
              mem<u16>(mem<u32>(v7 + 28) + 68) = 0;
            }
            else
            {
              v11 = mem<u32>(v7 + 28);
              result = mem<u16>(v11 + 68) + 1;
              v12 = (u16)(mem<u16>(v11 + 68) + 1);
              mem<u16>(v11 + 68) = P(result);
              if ( v12 < 0x14 )
                goto LABEL_60;
            }
          }
        }
        v13 = mem<u32>(v7 + 28);
        v14 = P(mem<u32>(v13 + 8));
        if ( v14 )
        {
          v16 = P(mem<u32>(reinterpret_cast<u8*>(v14) + 4));
          v17 = 0;
          v18 = *v14;
          while ( v17 < v18 )
          {
            if ( mem<u16>(v16) == 0x8000 )
            {
              v15 = mem<u8>(reinterpret_cast<u8*>(v16) + 2);
              goto LABEL_21;
            }
            v16 += 2;
            ++v17;
          }
          v15 = -1;
        }
        else
        {
          v15 = -1;
        }
LABEL_21:
        v19 = synthFXStart(mem<u16>(v13 + 64), v15, 127, 64, mem<u8>(v13 + 66), (mem<u32>(v13 + 12) >> 4) & 1);
        mem<u32>(v13 + 56) = P(v19);
        if ( v19 == -1 )
        {
          result = mem<u32>(v13 + 12);
          if ( (result & 2) == 0 )
          {
            mem<u32>(v13 + 12) = P(result | 0x40000);
            mem<u32>(v13 + 12) &= ~0x20000u;
          }
        }
        else
        {
          v20 = mem<u32>(v13 + 12);
          if ( (v20 & 0x20) != 0 )
          {
            mem<f32>(v13 + 72) = 1.0f;
          }
          else
          {
            v21 = 0.0f;
            mem<u32>(v13 + 12) = P(v20 | 0x100000);
            mem<f32>(v13 + 72) = v21;
          }
          v22 = mem<f32>(v7 + 24);
          v23 = mem<f32>(v7 + 20);
          v24 = mem<f32>(v7 + 16);
          v25 = mem<f32>(v7 + 8);
          v26 = mem<u32>(v13 + 56);
          if ( (mem<u32>(v13 + 12) & 0x100000) != 0 )
          {
            v27 = 127;
            if ( (u8)(s32)(f32)(127.0f * (f32)(mem<f32>(v13 + 72) * mem<f32>(v7 + 4))) <= 0x7Fu )
              v27 = (s32)(f32)(127.0f * (f32)(mem<f32>(v13 + 72) * mem<f32>(v7 + 4)));
            synthFXSetCtrl(P(mem<u32>(v13 + 56)), 7, v27);
          }
          else
          {
            v28 = 127;
            if ( (u8)(s32)(f32)(127.0f * mem<f32>(v7 + 4)) <= 0x7Fu )
              v28 = (s32)(f32)(127.0f * mem<f32>(v7 + 4));
            synthFXSetCtrl(v26, 7, v28);
          }
          v29 = 127;
          if ( (u8)(s32)(f32)(64.0f * (f32)(1.0f + (f32)v25)) <= 0x7Fu )
            v29 = (s32)(f32)(64.0f * (f32)(1.0f + (f32)v25));
          synthFXSetCtrl(v26, 10, v29);
          v30 = 127;
          if ( (u8)(s32)(f32)(64.0f * (f32)(1.0f - (f32)v24)) <= 0x7Fu )
            v30 = (s32)(f32)(64.0f * (f32)(1.0f - (f32)v24));
          synthFXSetCtrl(v26, 131, v30);
          v31 = (f32)(8192.0f * (f32)v23);
          if ( v31 <= 16383.0f )
            v32 = (s32)v31;
          else
            v32 = 0x3FFF;
          synthFXSetCtrl14(v26, 132, v32);
          if ( (mem<u32>(v13 + 12) & 0x180) != 0 )
          {
            if ( 0.0f == v22 )
            {
              synthFXSetCtrl(v26, 79, 0);
            }
            else
            {
              v33 = (f32)(16383.0f * (f32)v22);
              if ( v33 <= 16383.0f )
                v34 = (s32)v33;
              else
                v34 = 0x3FFF;
              synthFXSetCtrl14(v26, 31, v34);
              synthFXSetCtrl(v26, 79, 127);
            }
          }
          v35 = mem<u32>(v13 + 8);
          if ( v35 )
          {
            v36 = P(mem<u32>(v35 + 4));
            for ( j = 0; j < (u32)mem<u8>(mem<u32>(v13 + 8)); ++j )
            {
              v38 = mem<u16>(v36);
              if ( (v38 & 0xFF00) == 0 )
              {
                if ( v38 < 0x40 || v38 == 128 || v38 == 132 )
                  synthFXSetCtrl14(v26, (u8)mem<u16>(v36), mem<u16>(v36 + (1)));
                else
                  synthFXSetCtrl(v26, (u8)mem<u16>(v36), mem<u8>(reinterpret_cast<u8*>(v36) + 2));
              }
              v36 += 2;
            }
          }
          mem<u32>(v13 + 12) &= ~0x20000u;
          ++mem<u16>(v9);
          result = mem<s32>(v8);
          if ( mem<s32>(v8) )
            mem<s32>(v8) = P(mem<u32>(result));
        }
LABEL_60:
        v7 = mem<u32>(v7);
      }
      ++v5;
    }
  }
  result = (s32)(gc<u8>(0x80590000));
  v39 = 0;
  v40 = P((char*)(gc<u8>(0x805979F0)));
LABEL_129:
  if ( v39 < (u8)mem<u8>(gc<u8>(0x805AC3DE)) )
  {
    v41 = P(mem<u32>(reinterpret_cast<u8*>(v40) + 4));
    v42 = P((float **)(v40 + 8));
    v43 = P(v40 + 12);
    while ( 1 )
    {
      if ( !v41 )
      {
        v40 += 16;
        ++v39;
        goto LABEL_129;
      }
      if ( mem<u32>(v42) && (!mem<u8>(gc<u8>(0x805AC3E0)) || synthCheckFXRealloc(mem<u16>(mem<u32>(mem<u32>(reinterpret_cast<u8*>(v40) + 4) + 28) + 64))) )
      {
        result = (s32)mem<u32>(v42);
        v44 = (f32)(mem<f32>(v41 + (1)) - mem<f32>(mem<u32>(v42) + 4 * (1)));
        if ( v44 <= 0.08f )
          goto LABEL_126;
        if ( v44 > 0.15f )
        {
          mem<u16>(mem<u32>(reinterpret_cast<u8*>(v41) + 28) + 68) = 0;
        }
        else
        {
          v45 = mem<u32>(reinterpret_cast<u8*>(v41) + 28);
          result = mem<u16>(v45 + 68) + 1;
          v46 = (u16)(mem<u16>(v45 + 68) + 1);
          mem<u16>(v45 + 68) = P(result);
          if ( v46 < 0x14 )
            goto LABEL_126;
        }
        voiceKillSound(P(mem<u32>(mem<u32>(mem<u32>(v42) + 4 * (2)) + 56)));
        mem<u32>(v42) = P(mem<u32>(mem<u32>(v42)));
        --mem<u16>(v43);
      }
      v47 = mem<u32>(reinterpret_cast<u8*>(v41) + 28);
      v48 = P(mem<u32>(v47 + 8));
      if ( v48 )
      {
        v50 = P(mem<u32>(reinterpret_cast<u8*>(v48) + 4));
        v51 = 0;
        v52 = *v48;
        while ( v51 < v52 )
        {
          if ( mem<u16>(v50) == 0x8000 )
          {
            v49 = mem<u8>(reinterpret_cast<u8*>(v50) + 2);
            goto LABEL_84;
          }
          v50 += 2;
          ++v51;
        }
        v49 = -1;
      }
      else
      {
        v49 = -1;
      }
LABEL_84:
      v53 = synthFXStart(mem<u16>(v47 + 64), v49, 127, 64, mem<u8>(v47 + 66), (mem<u32>(v47 + 12) >> 4) & 1);
      mem<u32>(v47 + 56) = P(v53);
      if ( v53 == -1 )
      {
        result = mem<u32>(v47 + 12);
        if ( (result & 2) == 0 )
        {
          mem<u32>(v47 + 12) = P(result | 0x40000);
          mem<u32>(v47 + 12) &= ~0x20000u;
        }
      }
      else
      {
        v54 = mem<u32>(v47 + 12);
        if ( (v54 & 0x20) != 0 )
        {
          mem<f32>(v47 + 72) = 1.0f;
        }
        else
        {
          v55 = 0.0f;
          mem<u32>(v47 + 12) = P(v54 | 0x100000);
          mem<f32>(v47 + 72) = v55;
        }
        v56 = mem<f32>(v41 + (6));
        v57 = mem<f32>(v41 + (5));
        v58 = mem<f32>(v41 + (4));
        v59 = mem<f32>(v41 + (2));
        v60 = mem<u32>(v47 + 56);
        if ( (mem<u32>(v47 + 12) & 0x100000) != 0 )
        {
          v61 = 127;
          if ( (u8)(s32)(f32)(127.0f * (f32)(mem<f32>(v47 + 72) * mem<f32>(v41 + (1)))) <= 0x7Fu )
            v61 = (s32)(f32)(127.0f * (f32)(mem<f32>(v47 + 72) * mem<f32>(v41 + (1))));
          synthFXSetCtrl(P(mem<u32>(v47 + 56)), 7, v61);
        }
        else
        {
          v62 = 127;
          if ( (u8)(s32)(f32)(127.0f * mem<f32>(v41 + (1))) <= 0x7Fu )
            v62 = (s32)(f32)(127.0f * mem<f32>(v41 + (1)));
          synthFXSetCtrl(v60, 7, v62);
        }
        v63 = 127;
        if ( (u8)(s32)(f32)(64.0f * (f32)(1.0f + (f32)v59)) <= 0x7Fu )
          v63 = (s32)(f32)(64.0f * (f32)(1.0f + (f32)v59));
        synthFXSetCtrl(v60, 10, v63);
        v64 = 127;
        if ( (u8)(s32)(f32)(64.0f * (f32)(1.0f - (f32)v58)) <= 0x7Fu )
          v64 = (s32)(f32)(64.0f * (f32)(1.0f - (f32)v58));
        synthFXSetCtrl(v60, 131, v64);
        v65 = (f32)(8192.0f * (f32)v57);
        if ( v65 <= 16383.0f )
          v66 = (s32)v65;
        else
          v66 = 0x3FFF;
        synthFXSetCtrl14(v60, 132, v66);
        if ( (mem<u32>(v47 + 12) & 0x180) != 0 )
        {
          if ( 0.0f == v56 )
          {
            synthFXSetCtrl(v60, 79, 0);
          }
          else
          {
            v67 = (f32)(16383.0f * (f32)v56);
            if ( v67 <= 16383.0f )
              v68 = (s32)v67;
            else
              v68 = 0x3FFF;
            synthFXSetCtrl14(v60, 31, v68);
            synthFXSetCtrl(v60, 79, 127);
          }
        }
        result = mem<u32>(v47 + 8);
        if ( result )
        {
          v69 = P(mem<u32>(result + 4));
          for ( k = 0; ; ++k )
          {
            result = mem<u32>(v47 + 8);
            if ( k >= (u32)mem<u8>(result) )
              break;
            v71 = mem<u16>(v69);
            if ( (v71 & 0xFF00) == 0 )
            {
              if ( v71 < 0x40 || v71 == 128 || v71 == 132 )
                synthFXSetCtrl14(v60, (u8)mem<u16>(v69), mem<u16>(v69 + (1)));
              else
                synthFXSetCtrl(v60, (u8)mem<u16>(v69), mem<u8>(reinterpret_cast<u8*>(v69) + 2));
            }
            v69 += 2;
          }
        }
        mem<u32>(v47 + 12) &= ~0x20000u;
        for ( m = mem<u32>(v42); m; m = mem<u32>(m) )
        {
          if ( mem<f32>(m + (1)) >= (f64)mem<f32>(v41 + (1)) )
          {
            v73 = mem<u8>(gc<u8>(0x805AC3DC)) + 1;
            v74 = P((char*)(gc<u8>(0x80597DF0)) + 12 * (u8)mem<u8>(gc<u8>(0x805AC3DC)));
            mem<u32>(reinterpret_cast<u8*>(v74) + 8) = P(v47);
            v75 = mem<f32>(v41 + (1));
            mem<u32>(v42) = P((f32*)v74);
            v76 = (u16)mem<u16>(v43);
            mem<f32>(reinterpret_cast<u8*>(v74) + 4) = v75;
            result = v76 + 1;
            mem<u32>(v74) = m;
            mem<u16>(v43) = P(result);
            mem<u8>(gc<u8>(0x805AC3DC)) = P(v73);
            break;
          }
        }
      }
LABEL_126:
      v41 = P(mem<u32>(v41));
    }
  }
LABEL_130:
  return result;
}

// 80223B08 s3dHandle
s32 s3dHandle() {
    BeFrame frame_(160);  // original stack layout
    auto v59 = frame_.ref<f32>(8);
    auto v60 = frame_.ref<f32>(12);
    auto v61 = frame_.ref<f32>(16);
    auto v62 = frame_.ref<f32>(20);
    auto v63 = frame_.ref<f32>(24);
    auto v64 = frame_.ref<f32>(28);
    auto v66 = frame_.ref<s32>(36);
    auto v68 = frame_.ref<s32>(44);
    auto v70 = frame_.ref<s32>(52);
    auto v72 = frame_.ref<s32>(60);
    auto v73 = frame_.array<s32>(64);
    s32 result = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    u32* v9 = nullptr;
    s32 v10 = 0;
    u32 v11 = 0;
    f64 v12 = 0;
    u32* v13 = nullptr;
    u8* v14 = nullptr;
    u8 v15 = 0;
    u16* v16 = nullptr;
    s32 v17 = 0;
    u32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;
    s32 v22 = 0;
    u32* v23 = nullptr;
    f64 v24 = 0;
    s32 v25 = 0;
    s32 v26 = 0;
    char v27 = 0;
    char* v28 = nullptr;
    u32* v29 = nullptr;
    char* v30 = nullptr;
    u32* v31 = nullptr;
    s32* i = nullptr;
    s32 v33 = 0;
    char* v34 = nullptr;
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
    f64 v46 = 0;
    s32 v47 = 0;
    f64 v48 = 0;
    s32 v49 = 0;
    s32 v50 = 0;
    u16* v51 = nullptr;
    u8 j = 0;
    u32 v53 = 0;
    f64 v54 = 0;
  result = (u8)mem<u8>(gc<u8>(0x805AC3F0));
  if ( !mem<u8>(gc<u8>(0x805AC3F0)) )
  {
    mem<u8>(gc<u8>(0x805AC3F0)) = 3;
    v5 = mem<s32>(gc<u8>(0x805AC3EC));
    mem<u8>(gc<u8>(0x805AC3DE)) = 0;
    mem<u8>(gc<u8>(0x805AC3DD)) = 0;
    mem<u8>(gc<u8>(0x805AC3DC)) = 0;
    while ( 1 )
    {
      if ( !v5 )
      {
        result = StartContinousEmitters();
        goto LABEL_105;
      }
      v6 = mem<u32>(v5 + 12);
      v7 = mem<u32>(v5);
      v8 = mem<u32>(v5);
      if ( (v6 & 0x40000) != 0 )
      {
        if ( v7 )
          mem<u32>(v7 + 4) = P(mem<u32>(v5 + 4));
        v9 = P(mem<u32>(v5 + 4));
        if ( v9 )
          mem<u32>(v9) = P(mem<u32>(v5));
        else
          mem<s32>(gc<u8>(0x805AC3EC)) = P(mem<u32>(v5));
        mem<u32>(v5 + 12) = P((u16)mem<u32>(v5 + 12));
        v10 = mem<u32>(v5 + 56);
        if ( v10 != -1 )
          goto LABEL_11;
      }
      else
      {
        if ( (v6 & 0x20001) != 0 )
          CalcEmitter(v5, P((frame_ + 28)), P((frame_ + 12)), P((frame_ + 24)), P((frame_ + 20)), P((frame_ + 16)), P((frame_ + 8)));
        v11 = mem<u32>(v5 + 12);
        if ( (v11 & 0x80000) != 0 )
        {
          if ( 0.0f != v64 )
          {
            mem<u32>(v5 + 12) = P(v11 & 0xFFF7FFFF);
            mem<u32>(v5 + 12) |= 0x20000u;
          }
        }
        else
        {
          if ( (v11 & 0x20000) == 0 )
          {
            v21 = sndFXCheck(P(mem<u32>(v5 + 56)));
            mem<u32>(v5 + 56) = P(v21);
            if ( v21 == -1 )
            {
              v22 = mem<u32>(v5 + 12);
              if ( (v22 & 2) != 0 )
                mem<u32>(v5 + 12) = P(v22 | 0x20000);
              else
                mem<u32>(v5 + 12) = P(v22 | 0x40000);
            }
            goto LABEL_46;
          }
          v12 = v64;
          if ( 0.0f == v64 && (v11 & 4) != 0 )
          {
            mem<u32>(v5 + 12) = P(v11 | 0x80000);
            mem<u32>(v5 + 12) &= ~0x20000u;
LABEL_46:
            if ( mem<u32>(v5 + 56) != -1 )
            {
              if ( (mem<u32>(v5 + 12) & 1) != 0 )
              {
                v23 = P(P(gc<u8>(0x805979F0)));
                v24 = v64;
                v25 = 0;
                v26 = (u8)mem<u8>(gc<u8>(0x805AC3DE));
                if ( mem<u8>(gc<u8>(0x805AC3DE)) )
                {
                  do
                  {
                    if ( mem<u32>(v5 + 60) == mem<u32>(v23) )
                      break;
                    v23 += 4;
                    ++v25;
                    --v26;
                  }
                  while ( v26 );
                }
                if ( v25 == (u8)mem<u8>(gc<u8>(0x805AC3DE)) )
                {
                  v27 = mem<u8>(gc<u8>(0x805AC3DE)) + 1;
                  v28 = P((char*)(gc<u8>(0x805979F0)) + 16 * v25);
                  mem<u32>(reinterpret_cast<u8*>(v28) + 4) = 0;
                  mem<u32>(reinterpret_cast<u8*>(v28) + 8) = 0;
                  mem<u16>(reinterpret_cast<u8*>(v28) + 12) = 0;
                  mem<u32>(v28) = mem<u32>(v5 + 60);
                  mem<u8>(gc<u8>(0x805AC3DE)) = P(v27);
                }
                v29 = nullptr;
                v30 = P((char*)(gc<u8>(0x805979F0)) + 16 * v25);
                v31 = P(P(gc<u8>(0x805979F4) + 4 * (4 * v25 + 1)));
                ++mem<u16>(reinterpret_cast<u8*>(v30) + 12);
                for ( i = mem<u32>(reinterpret_cast<u8*>(v30) + 8); i && mem<f32>(reinterpret_cast<u8*>(i) + 4) <= v24; i = (s32*)mem<s32>(i) )
                  v29 = P(i);
                if ( v29 )
                  mem<u32>(v29) = P((char*)(gc<u8>(0x80597DF0)) + 12 * (u8)mem<u8>(gc<u8>(0x805AC3DC)));
                else
                  mem<u32>(v31) = P((char*)(gc<u8>(0x80597DF0)) + 12 * (u8)mem<u8>(gc<u8>(0x805AC3DC)));
                v33 = 12 * (u8)mem<u8>(gc<u8>(0x805AC3DC))++;
                v34 = P((char*)(gc<u8>(0x80597DF0)) + v33);
                mem<u32>(v34) = i;
                mem<u32>(reinterpret_cast<u8*>(v34) + 8) = P(v5);
                mem<f32>(reinterpret_cast<u8*>(v34) + 4) = v24;
              }
              if ( 0.0f == v64 && (mem<u32>(v5 + 12) & 4) != 0 )
              {
                synthSendKeyOff(P(mem<u32>(v5 + 56)));
                mem<u32>(v5 + 56) = -1;
                v35 = mem<u32>(v5 + 12);
                if ( (v35 & 2) != 0 )
                  mem<u32>(v5 + 12) = P(v35 | 0x80000);
                else
                  mem<u32>(v5 + 12) = P(v35 | 0x40000);
              }
              else
              {
                v36 = v59;
                v37 = v60;
                v38 = v61;
                v39 = v63;
                v40 = mem<u32>(v5 + 56);
                if ( (mem<u32>(v5 + 12) & 0x100000) != 0 )
                {
                  v41 = mem<u32>(v5 + 56);
                  v42 = 127;
                  v66 = (s32)(f32)(127.0f * (f32)(mem<f32>(v5 + 72) * v64));
                  if ( (u8)v66 <= 0x7Fu )
                    v42 = v66;
                  synthFXSetCtrl(v41, 7, v42);
                }
                else
                {
                  v43 = 127;
                  v66 = (s32)(f32)(127.0f * v64);
                  if ( (u8)v66 <= 0x7Fu )
                  {
                    v68 = (s32)(f32)(127.0f * v64);
                    v43 = v68;
                  }
                  synthFXSetCtrl(v40, 7, v43);
                }
                v44 = 127;
                v68 = (s32)(f32)(64.0f * (f32)(1.0f + (f32)v39));
                if ( (u8)v68 <= 0x7Fu )
                {
                  v66 = (s32)(f32)(64.0f * (f32)(1.0f + (f32)v39));
                  v44 = v66;
                }
                synthFXSetCtrl(v40, 10, v44);
                v45 = 127;
                v70 = (s32)(f32)(64.0f * (f32)(1.0f - (f32)v38));
                if ( (u8)v70 <= 0x7Fu )
                {
                  v72 = (s32)(f32)(64.0f * (f32)(1.0f - (f32)v38));
                  v45 = v72;
                }
                synthFXSetCtrl(v40, 131, v45);
                v46 = (f32)(8192.0f * (f32)v37);
                if ( v46 <= 16383.0f )
                {
                  v73[1] = (s32)v46;
                  v47 = (s32)v46;
                }
                else
                {
                  v47 = 0x3FFF;
                }
                synthFXSetCtrl14(v40, 132, v47);
                if ( (mem<u32>(v5 + 12) & 0x180) != 0 )
                {
                  if ( 0.0f == v36 )
                  {
                    synthFXSetCtrl(v40, 79, 0);
                  }
                  else
                  {
                    v48 = (f32)(16383.0f * (f32)v36);
                    if ( v48 <= 16383.0f )
                    {
                      v73[1] = (s32)v48;
                      v49 = (s32)v48;
                    }
                    else
                    {
                      v49 = 0x3FFF;
                    }
                    synthFXSetCtrl14(v40, 31, v49);
                    synthFXSetCtrl(v40, 79, 127);
                  }
                }
                v50 = mem<u32>(v5 + 8);
                if ( v50 )
                {
                  v51 = P(mem<u32>(v50 + 4));
                  for ( j = 0; j < (u32)mem<u8>(mem<u32>(v5 + 8)); ++j )
                  {
                    v53 = mem<u16>(v51);
                    if ( (v53 & 0xFF00) == 0 )
                    {
                      if ( v53 < 0x40 || v53 == 128 || v53 == 132 )
                        synthFXSetCtrl14(v40, (u8)mem<u16>(v51), mem<u16>(v51 + (1)));
                      else
                        synthFXSetCtrl(v40, (u8)mem<u16>(v51), mem<u8>(reinterpret_cast<u8*>(v51) + 2));
                    }
                    v51 += 2;
                  }
                }
              }
            }
            if ( (mem<u32>(v5 + 12) & 0x100000) != 0 )
            {
              v54 = 1.0f;
              mem<f32>(v5 + 72) = mem<f32>(v5 + 72) + 0.3f;
              if ( mem<f32>(v5 + 72) >= v54 )
                mem<u32>(v5 + 12) &= ~0x100000u;
            }
            goto LABEL_102;
          }
          if ( 0.0f != v12 || (v11 & 0x40) == 0 )
          {
            if ( (v11 & 1) != 0 )
            {
              if ( AddStartingEmitter(v5, v12, v63, v62, v61, v60, v59) )
                goto LABEL_102;
            }
            else
            {
              v14 = P(mem<u32>(v5 + 8));
              if ( v14 )
              {
                v16 = P(mem<u32>(reinterpret_cast<u8*>(v14) + 4));
                v17 = 0;
                v18 = *v14;
                while ( (u8)v17 < v18 )
                {
                  if ( mem<u16>(v16) == 0x8000 )
                  {
                    v15 = mem<u8>(reinterpret_cast<u8*>(v16) + 2);
                    goto LABEL_39;
                  }
                  v16 += 2;
                  ++v17;
                }
                v15 = -1;
              }
              else
              {
                v15 = -1;
              }
LABEL_39:
              v19 = synthFXStart(mem<u16>(v5 + 64), v15, 127, 64, mem<u8>(v5 + 66), (v11 >> 4) & 1);
              mem<u32>(v5 + 56) = P(v19);
              if ( v19 == -1 )
              {
                v20 = mem<u32>(v5 + 12);
                if ( (v20 & 2) != 0 )
                  goto LABEL_102;
                mem<u32>(v5 + 12) = P(v20 | 0x40000);
                mem<u32>(v5 + 12) &= ~0x20000u;
              }
            }
            goto LABEL_46;
          }
          if ( mem<u32>(v5) )
            mem<u32>(mem<u32>(v5) + 4) = P(mem<u32>(v5 + 4));
          v13 = P(mem<u32>(v5 + 4));
          if ( v13 )
            mem<u32>(v13) = P(mem<u32>(v5));
          else
            mem<s32>(gc<u8>(0x805AC3EC)) = P(mem<u32>(v5));
          mem<u32>(v5 + 12) = P((u16)mem<u32>(v5 + 12));
          v10 = mem<u32>(v5 + 56);
          if ( v10 != -1 )
LABEL_11:
            synthSendKeyOff(v10);
        }
      }
LABEL_102:
      v5 = v8;
    }
  }
  --mem<u8>(gc<u8>(0x805AC3F0));
LABEL_105:
  return result;
}

// 80224230 s3dInit
s32 s3dInit(char a1) {
  mem<s32>(gc<u8>(0x805AC3EC)) = 0;
  mem<s32>(gc<u8>(0x805AC3E8)) = 0;
  mem<s32>(gc<u8>(0x805AC3E4)) = 0;
  mem<u8>(gc<u8>(0x805AC3E2)) = 1;
  mem<u8>(gc<u8>(0x805AC3E1)) = 3;
  mem<u8>(gc<u8>(0x805AC3F0)) = 0;
  mem<u8>(gc<u8>(0x805AC3E0)) = P((a1 & 2) != 0);
  mem<u8>(gc<u8>(0x805AC3DF)) = P((a1 & 4) != 0);
  return 3;
}

// 80224268 s3dExit
void s3dExit() {
  ;
}

// 8022426C sndInit
s32 sndInit(u8 a1, char a2, char a3, u8 a4, char a5, s32 a6) {
    BeFrame frame_(32);  // original stack layout
    auto v13 = frame_.ref<s32>(8);
    s32 result = 0;
    s32 FirstUserAddress = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 UserBytes = 0;

  mem<u8>(gc<u8>(0x805AC2A8)) = 0;
  if ( a1 > 0x40u )
    mem<u8>(gc<u8>(0x80587DF8)) = 64;
  else
    mem<u8>(gc<u8>(0x80587DF8)) = P(a1);
  if ( a4 > 8u )
    mem<u8>(gc<u8>(0x80587DFB)) = 8;
  else
    mem<u8>(gc<u8>(0x80587DFB)) = P(a4);
  v13 = 32000;
  mem<u8>(gc<u8>(0x80587DF9)) = P(a2);
  mem<u8>(gc<u8>(0x80587DFA)) = P(a3);
  result = hwInit((s32)(frame_ + 8), mem<u8>(gc<u8>(0x80587DF8)), mem<u8>(gc<u8>(0x80587DFB)), a5);
  if ( !result )
  {
    FirstUserAddress = aramGetFirstUserAddress();
    v10 = (u8)mem<u8>(gc<u8>(0x80587DF8));
    v11 = FirstUserAddress;
    UserBytes = aramGetUserBytes(a6);
    dataInitStack(v11, UserBytes);
    dataInit(0, a6);
    seqInit();
    mem<u8>(gc<u8>(0x805AC2E0)) = 0;
    synthInit(32000, v10);
    streamInit();
    vsInit();
    s3dInit(a5);
    mem<u8>(gc<u8>(0x805AC2A8)) = 1;
    return 0;
  }
  return result;
}

// 802243A4 sndQuit
s32 sndQuit() {
    s32 v0 = 0;
    s32 v1 = 0;
    s32 v2 = 0;
    s32 result = 0;

  hwExit();
  dataExit();
  s3dExit();
  result = synthExit(v2, v1, v0);
  mem<u8>(gc<u8>(0x805AC2A8)) = 0;
  return result;
}

// 802243D8 salApplyMatrix
f32* salApplyMatrix(f32* a1, f32* a2, f32* a3) {
  mem<f32>(a3) = mem<f32>(a1 + (9)) + (f32)((f32)(mem<f32>(a1 + (2)) * mem<f32>(a2 + (2))) + (f32)((f32)(mem<f32>(a1) * mem<f32>(a2)) + (f32)(mem<f32>(a1 + (1)) * mem<f32>(a2 + (1)))));
  mem<f32>(a3 + (1)) = mem<f32>(a1 + (10)) + (f32)((f32)(mem<f32>(a1 + (5)) * mem<f32>(a2 + (2))) + (f32)((f32)(mem<f32>(a1 + (3)) * mem<f32>(a2)) + (f32)(mem<f32>(a1 + (4)) * mem<f32>(a2 + (1)))));
  mem<f32>(a3 + (2)) = mem<f32>(a1 + (11)) + (f32)((f32)(mem<f32>(a1 + (8)) * mem<f32>(a2 + (2))) + (f32)((f32)(mem<f32>(a1 + (6)) * mem<f32>(a2)) + (f32)(mem<f32>(a1 + (7)) * mem<f32>(a2 + (1)))));
  return a1;
}

// 80224484 salNormalizeVector
f32* salNormalizeVector(f32* a1) {
    f64 v1 = 0;
    f64 v2 = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f32 v5 = 0;

  v1 = (f32)((f32)(mem<f32>(a1 + (2)) * mem<f32>(a1 + (2))) + (f32)((f32)(mem<f32>(a1) * mem<f32>(a1)) + (f32)(mem<f32>(a1 + (1)) * mem<f32>(a1 + (1)))));
  if ( v1 > 0.0f )
  {
    v2 = __frsqrte(v1);
    v3 = 0.5 * v2 * (3.0 - v1 * (v2 * v2));
    v4 = 0.5 * v3 * (3.0 - v1 * (v3 * v3));
    v5 = v1 * (0.5 * v4 * (3.0 - v1 * (v4 * v4)));
    v1 = v5;
  }
  mem<f32>(a1) = mem<f32>(a1) / (f32)v1;
  mem<f32>(a1 + (1)) = mem<f32>(a1 + (1)) / (f32)v1;
  mem<f32>(a1 + (2)) = mem<f32>(a1 + (2)) / (f32)v1;
  return a1;
}

// 80224538 inpSetGlobalMIDIDirtyFlag
s32 inpSetGlobalMIDIDirtyFlag(s32 a1, s32 a2, s32 a3) {
    s32 result = 0;

  result = (4 * a1) & 0x3FC;
  mem<u32>((char*)(gc<u8>(0x80598BF0)) + ((a2 << 6) & 0x3FC0) + result) |= a3;
  return result;
}

// 8022455C inpSetRPNHi
s32 inpSetRPNHi(s32 a1, u8 a2, s32 a3) {
    s32 v3 = 0;
    s32 v4 = 0;
    char v5 = 0;
    char v6 = 0;
    s32 v7 = 0;
    u32 v8 = 0;
    s32 v9 = 0;
    u32 v10 = 0;
    s32 v11 = 0;
    u8* v12 = nullptr;
    s32 v13 = 0;
    s32 v14 = 0;
    u32 v15 = 0;
    s32 v16 = 0;
    u8* v17 = nullptr;
    s32 v18 = 0;
    s32 v19 = 0;

  v3 = (u8)a1;
  v4 = 2144 * (u8)a1;
  if ( (u16)(((u8)mem<u8>(gc<u8>(0x80598DF0) + 1 * (134 * a2 + 101 + v4)) << 8) | (u8)mem<u8>(gc<u8>(0x80598DF0) + 1 * (134 * a2 + 100 + v4))) == 0x7F7D )
  {
    v10 = 0;
    v11 = 0;
    v12 = P(P(gc<u8>(0x8059D0F0) + 1 * (144 * (u8)a1 + 9 * a2)));
    v13 = (a3 << 9) & 0x1FE00 | at<u32>(v12, 1) & 0x1FF;
    at<u32>(v12, 1) = P(v13);
    while ( 1 )
    {
      a1 = (u8)mem<u8>(gc<u8>(0x80587DF8));
      if ( v10 >= (u8)mem<u8>(gc<u8>(0x80587DF8)) )
        break;
      v14 = mem<s32>(gc<u8>(0x805AC2D8)) + v11;
      if ( v3 == mem<u8>(mem<s32>(gc<u8>(0x805AC2D8)) + v11 + 290) && a2 == mem<u8>(v14 + 289) )
        mem<u32>(v14 + 480) = P(v13);
      v11 += 1112;
      ++v10;
    }
  }
  else if ( (u16)(((u8)mem<u8>(gc<u8>(0x80598DF0) + 1 * (134 * a2 + 101 + v4)) << 8) | (u8)mem<u8>(gc<u8>(0x80598DF0) + 1 * (134 * a2 + 100 + v4))) >= 0x7F7Du )
  {
    if ( (u16)(((u8)mem<u8>(gc<u8>(0x80598DF0) + 1 * (134 * a2 + 101 + v4)) << 8) | (u8)mem<u8>(gc<u8>(0x80598DF0) + 1 * (134 * a2 + 100 + v4))) < 0x7F7Fu )
    {
      v15 = 0;
      v16 = 0;
      v17 = P(P(gc<u8>(0x8059D0F0) + 1 * (144 * (u8)a1 + 9 * a2)));
      v18 = (a3 << 9) & 0x1FE00 | at<u32>(v17, 5) & 0x1FF;
      at<u32>(v17, 5) = P(v18);
      while ( 1 )
      {
        a1 = (u8)mem<u8>(gc<u8>(0x80587DF8));
        if ( v15 >= (u8)mem<u8>(gc<u8>(0x80587DF8)) )
          break;
        v19 = mem<s32>(gc<u8>(0x805AC2D8)) + v16;
        if ( v3 == mem<u8>(mem<s32>(gc<u8>(0x805AC2D8)) + v16 + 290) && a2 == mem<u8>(v19 + 289) )
          mem<u32>(v19 + 484) = P(v18);
        v16 += 1112;
        ++v15;
      }
    }
  }
  else if ( !((u16)((u8)mem<u8>(gc<u8>(0x80598DF0) + 1 * (134 * a2 + 101 + v4)) << 8) | (u8)mem<u8>(gc<u8>(0x80598DF0) + 1 * (134 * a2 + 100 + v4))) )
  {
    v5 = 24;
    if ( (u8)a3 <= 0x18u )
      v5 = a3;
    v6 = v5;
    mem<u8>(gc<u8>(0x8059D0F0) + 1 * (144 * (u8)a1 + 9 * a2)) = P(v5);
    v7 = (u8)a1;
    v8 = 0;
    v9 = 0;
    while ( v8 < (u8)mem<u8>(gc<u8>(0x80587DF8)) )
    {
      a1 = mem<s32>(gc<u8>(0x805AC2D8)) + v9;
      if ( v7 == mem<u8>(mem<s32>(gc<u8>(0x805AC2D8)) + v9 + 290) && a2 == mem<u8>(a1 + 289) )
      {
        mem<u8>(a1 + 475) = P(v6);
        a1 = mem<s32>(gc<u8>(0x805AC2D8));
        mem<u8>(mem<s32>(gc<u8>(0x805AC2D8)) + v9 + 474) = P(v6);
      }
      v9 += 1112;
      ++v8;
    }
  }
  return a1;
}

// 8022473C inpSetRPNDec
s32 inpSetRPNDec(s32 a1, u8 a2) {
    char* v2 = nullptr;
    u8* v3 = nullptr;
    char v4 = 0;
    s32 v5 = 0;
    u32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    u32 v9 = 0;
    s32 v10 = 0;
    u32* v11 = nullptr;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    u32 v15 = 0;
    s32 v16 = 0;
    u32* v17 = nullptr;
    s32 v18 = 0;
    s32 v19 = 0;

  v2 = P(P(gc<u8>(0x80598DF0) + 1 * (2144 * (u8)a1 + 134 * a2)));
  if ( (u16)(((u8)v2[101] << 8) | (u8)v2[100]) == 0x7F7D )
  {
    v8 = 144 * (u8)a1;
    if ( mem<u32>(gc<u8>(0x8059D0F0) + 1 * (9 * a2 + 1 + v8)) )
      --mem<u32>(gc<u8>(0x8059D0F0) + 1 * (9 * a2 + 1 + v8));
    v9 = 0;
    v10 = 0;
    v11 = P(P(gc<u8>(0x8059D0F0) + 1 * (9 * a2 + 1 + v8)));
    v12 = (u8)a1;
    a1 = a2;
    while ( v9 < (u8)mem<u8>(gc<u8>(0x80587DF8)) )
    {
      v13 = mem<s32>(gc<u8>(0x805AC2D8)) + v10;
      if ( v12 == mem<u8>(mem<s32>(gc<u8>(0x805AC2D8)) + v10 + 290) && a1 == mem<u8>(v13 + 289) )
        mem<u32>(v13 + 480) = P(mem<u32>(v11));
      v10 += 1112;
      ++v9;
    }
  }
  else if ( (u16)(((u8)v2[101] << 8) | (u8)v2[100]) >= 0x7F7Du )
  {
    if ( (u16)(((u8)v2[101] << 8) | (u8)v2[100]) < 0x7F7Fu )
    {
      v14 = 144 * (u8)a1;
      if ( mem<u32>(gc<u8>(0x8059D0F0) + 1 * (9 * a2 + 5 + v14)) )
        --mem<u32>(gc<u8>(0x8059D0F0) + 1 * (9 * a2 + 5 + v14));
      v15 = 0;
      v16 = 0;
      v17 = P(P(gc<u8>(0x8059D0F0) + 1 * (9 * a2 + 5 + v14)));
      v18 = (u8)a1;
      a1 = a2;
      while ( v15 < (u8)mem<u8>(gc<u8>(0x80587DF8)) )
      {
        v19 = mem<s32>(gc<u8>(0x805AC2D8)) + v16;
        if ( v18 == mem<u8>(mem<s32>(gc<u8>(0x805AC2D8)) + v16 + 290) && a1 == mem<u8>(v19 + 289) )
          mem<u32>(v19 + 484) = P(mem<u32>(v17));
        v16 += 1112;
        ++v15;
      }
    }
  }
  else if ( !((u16)((u8)v2[101] << 8) | (u8)v2[100]) )
  {
    v3 = P(P(gc<u8>(0x8059D0F0) + 1 * (144 * (u8)a1)));
    v4 = v3[9 * a2];
    if ( v4 )
      --v4;
    v3[9 * a2] = v4;
    v5 = (u8)a1;
    v6 = 0;
    v7 = 0;
    while ( v6 < (u8)mem<u8>(gc<u8>(0x80587DF8)) )
    {
      a1 = mem<s32>(gc<u8>(0x805AC2D8)) + v7;
      if ( v5 == mem<u8>(mem<s32>(gc<u8>(0x805AC2D8)) + v7 + 290) && a2 == mem<u8>(a1 + 289) )
      {
        mem<u8>(a1 + 475) = P(v4);
        a1 = mem<s32>(gc<u8>(0x805AC2D8));
        mem<u8>(mem<s32>(gc<u8>(0x805AC2D8)) + v7 + 474) = P(v4);
      }
      v7 += 1112;
      ++v6;
    }
  }
  return a1;
}

// 80224960 inpSetRPNInc
s32 inpSetRPNInc(s32 a1, u8 a2) {
    char* v2 = nullptr;
    u8* v3 = nullptr;
    u32 v4 = 0;
    s32 v5 = 0;
    u32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    u32 v9 = 0;
    s32 v10 = 0;
    u32* v11 = nullptr;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    u32 v15 = 0;
    s32 v16 = 0;
    u32* v17 = nullptr;
    s32 v18 = 0;
    s32 v19 = 0;

  v2 = P(P(gc<u8>(0x80598DF0) + 1 * (2144 * (u8)a1 + 134 * a2)));
  if ( (u16)(((u8)v2[101] << 8) | (u8)v2[100]) == 0x7F7D )
  {
    v8 = 144 * (u8)a1;
    if ( mem<u32>(gc<u8>(0x8059D0F0) + 1 * (9 * a2 + 1 + v8)) != 0x3FFF )
      ++mem<u32>(gc<u8>(0x8059D0F0) + 1 * (9 * a2 + 1 + v8));
    v9 = 0;
    v10 = 0;
    v11 = P(P(gc<u8>(0x8059D0F0) + 1 * (9 * a2 + 1 + v8)));
    v12 = (u8)a1;
    a1 = a2;
    while ( v9 < (u8)mem<u8>(gc<u8>(0x80587DF8)) )
    {
      v13 = mem<s32>(gc<u8>(0x805AC2D8)) + v10;
      if ( v12 == mem<u8>(mem<s32>(gc<u8>(0x805AC2D8)) + v10 + 290) && a1 == mem<u8>(v13 + 289) )
        mem<u32>(v13 + 480) = P(mem<u32>(v11));
      v10 += 1112;
      ++v9;
    }
  }
  else if ( (u16)(((u8)v2[101] << 8) | (u8)v2[100]) >= 0x7F7Du )
  {
    if ( (u16)(((u8)v2[101] << 8) | (u8)v2[100]) < 0x7F7Fu )
    {
      v14 = 144 * (u8)a1;
      if ( mem<u32>(gc<u8>(0x8059D0F0) + 1 * (9 * a2 + 5 + v14)) != 0x3FFF )
        ++mem<u32>(gc<u8>(0x8059D0F0) + 1 * (9 * a2 + 5 + v14));
      v15 = 0;
      v16 = 0;
      v17 = P(P(gc<u8>(0x8059D0F0) + 1 * (9 * a2 + 5 + v14)));
      v18 = (u8)a1;
      a1 = a2;
      while ( v15 < (u8)mem<u8>(gc<u8>(0x80587DF8)) )
      {
        v19 = mem<s32>(gc<u8>(0x805AC2D8)) + v16;
        if ( v18 == mem<u8>(mem<s32>(gc<u8>(0x805AC2D8)) + v16 + 290) && a1 == mem<u8>(v19 + 289) )
          mem<u32>(v19 + 484) = P(mem<u32>(v17));
        v16 += 1112;
        ++v15;
      }
    }
  }
  else if ( !((u16)((u8)v2[101] << 8) | (u8)v2[100]) )
  {
    v3 = P(P(gc<u8>(0x8059D0F0) + 1 * (144 * (u8)a1)));
    v4 = (u8)v3[9 * a2];
    if ( v4 < 0x18 )
      v4 = set_lobyte(P(v4), v4 + 1);
    v3[9 * a2] = v4;
    v5 = (u8)a1;
    v6 = 0;
    v7 = 0;
    while ( v6 < (u8)mem<u8>(gc<u8>(0x80587DF8)) )
    {
      a1 = mem<s32>(gc<u8>(0x805AC2D8)) + v7;
      if ( v5 == mem<u8>(mem<s32>(gc<u8>(0x805AC2D8)) + v7 + 290) && a2 == mem<u8>(a1 + 289) )
      {
        mem<u8>(a1 + 475) = P(v4);
        a1 = mem<s32>(gc<u8>(0x805AC2D8));
        mem<u8>(mem<s32>(gc<u8>(0x805AC2D8)) + v7 + 474) = P(v4);
      }
      v7 += 1112;
      ++v6;
    }
  }
  return a1;
}

// 80224B84 inpSetMidiCtrl
s32 inpSetMidiCtrl(s32 a1, u8 a2, u8 a3, s32 a4) {
    s32 v5 = 0;
    u8 v6 = 0;
    char v8 = 0;
    s32 v9 = 0;
    u32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    u32 v13 = 0;
    s32 v14 = 0;
    u8* v15 = nullptr;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    u32 v19 = 0;
    s32 v20 = 0;
    u8* v21 = nullptr;
    s32 v22 = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    s32 v25 = 0;
    bool v26 = 0;
    s32 v27 = 0;
    char* v28 = nullptr;
    u32 v29 = 0;
    s32 v30 = 0;
    s32 v31 = 0;
    u32 v32 = 0;
    s32 v33 = 0;
    s32 v34 = 0;
    u32 v35 = 0;
    char* v36 = nullptr;
    s32 v37 = 0;
    s32 v38 = 0;
    s32 v39 = 0;
    u32 v40 = 0;
    char* v41 = nullptr;
    s32 v42 = 0;
    s32 v43 = 0;
    s32 v44 = 0;
    s32 v45 = 0;
    s32 v46 = 0;
    bool v47 = 0;
    u32 v48 = 0;
    s32 v49 = 0;
  v5 = a2;
  v6 = a1;
  v8 = a4;
  if ( a2 == 255 )
    goto LABEL_72;
  v9 = a3;
  if ( a3 != 255 )
  {
    if ( (u8)a1 == 38 )
    {
      v11 = (u16)(((u8)mem<u8>(gc<u8>(0x80598DF0) + 1 * (2144 * a3 + 101 + 134 * a2)) << 8) | (u8)mem<u8>(gc<u8>(0x80598DF0) + 1 * (2144 * a3 + 100 + 134 * a2)));
      if ( v11 == 32638 )
      {
        v18 = (4 * a4) & 0x3FC;
        v19 = 0;
        v20 = 0;
        v21 = P(P(gc<u8>(0x8059D0F0) + 1 * (144 * a3 + 9 * a2)));
        v22 = v18 | at<u32>(v21, 5) & 0xFE00;
        at<u32>(v21, 5) = P(v22);
        while ( v19 < (u8)mem<u8>(gc<u8>(0x80587DF8)) )
        {
          v23 = mem<s32>(gc<u8>(0x805AC2D8)) + v20;
          if ( v9 == mem<u8>(mem<s32>(gc<u8>(0x805AC2D8)) + v20 + 290) && a2 == mem<u8>(v23 + 289) )
            mem<u32>(v23 + 484) = P(v22);
          v20 += 1112;
          ++v19;
        }
      }
      else if ( v11 == 32637 )
      {
        v12 = (4 * a4) & 0x3FC;
        v13 = 0;
        v14 = 0;
        v15 = P(P(gc<u8>(0x8059D0F0) + 1 * (144 * a3 + 9 * a2)));
        v16 = v12 | at<u32>(v15, 1) & 0xFE00;
        at<u32>(v15, 1) = P(v16);
        while ( v13 < (u8)mem<u8>(gc<u8>(0x80587DF8)) )
        {
          v17 = mem<s32>(gc<u8>(0x805AC2D8)) + v14;
          if ( v9 == mem<u8>(mem<s32>(gc<u8>(0x805AC2D8)) + v14 + 290) && a2 == mem<u8>(v17 + 289) )
            mem<u32>(v17 + 480) = P(v16);
          v14 += 1112;
          ++v13;
        }
      }
      v10 = 1;
      goto LABEL_30;
    }
    if ( (u8)a1 >= 0x26u )
    {
      if ( (u8)a1 == 97 )
      {
        inpSetRPNInc(a3, a2);
        v10 = 1;
        goto LABEL_30;
      }
      if ( (u8)a1 == 96 )
      {
        inpSetRPNDec(a3, a2);
        v10 = 1;
        goto LABEL_30;
      }
    }
    else if ( (u8)a1 == 6 )
    {
      inpSetRPNHi(a3, a2, a4);
      v10 = 1;
      goto LABEL_30;
    }
    v24 = (u8)mem<u8>(gc<u8>(0x80598DF0) + 1 * (2144 * a3 + 134 * a2 + (u8)a1));
    v10 = ((v24 - (a4 & 0x7F)) | ((a4 & 0x7Fu) - v24)) >> 31;
LABEL_30:
    v25 = 2144 * a3;
    v26 = v10 == 0;
    v27 = v8 & 0x7F;
    v28 = P(P(gc<u8>(0x80598DF0)));
    a1 = v25 + 134 * a2;
    mem<u8>(gc<u8>(0x80598DF0) + 1 * (a1 + v6)) = P(v8 & 0x7F);
    if ( !v26 )
    {
      v29 = 0;
      v30 = 0;
      while ( v29 < (u8)mem<u8>(gc<u8>(0x80587DF8)) )
      {
        v31 = mem<s32>(gc<u8>(0x805AC2D8)) + v30;
        if ( a3 == mem<u8>(mem<s32>(gc<u8>(0x805AC2D8)) + v30 + 290) && a2 == mem<u8>(v31 + 289) )
        {
          mem<u32>(v31 + 544) = 0x7FFF;
          synthKeyStateUpdate(mem<s32>(gc<u8>(0x805AC2D8)) + v30, (s32)v28, v25, v27, v5);
        }
        v30 += 1112;
        ++v29;
      }
      a1 = (s32)(gc<u8>(0x80598BF0));
      mem<s32>(gc<u8>(0x80598BF0) + 4 * (16 * a3 + a2)) = 255;
    }
    goto LABEL_72;
  }
  if ( (u8)a1 == 38 )
  {
    v33 = (u16)((mem<u8>(0x8061E590 + 134 * a2 + 101) << 8) | mem<u8>(0x8061E590 + 134 * a2 + 100));
    if ( v33 == 32638 )
    {
      v39 = (4 * a4) & 0x3FC;
      v40 = 0;
      a4 = 0;
      v41 = P((char*)(gc<u8>(0x805A6060)) + 9 * a2);
      v42 = v39 | mem<u32>(v41 + 5) & 0xFE00;
      mem<u32>(v41 + 5) = P(v42);
      while ( v40 < (u8)mem<u8>(gc<u8>(0x80587DF8)) )
      {
        v43 = mem<s32>(gc<u8>(0x805AC2D8)) + a4;
        if ( mem<u8>(mem<s32>(gc<u8>(0x805AC2D8)) + a4 + 290) == 255 && a2 == mem<u8>(v43 + 289) )
          mem<u32>(v43 + 484) = P(v42);
        a4 += 1112;
        ++v40;
      }
    }
    else if ( v33 == 32637 )
    {
      v34 = (4 * a4) & 0x3FC;
      v35 = 0;
      a4 = 0;
      v36 = P((char*)(gc<u8>(0x805A6060)) + 9 * a2);
      v37 = v34 | mem<u32>(v36 + 1) & 0xFE00;
      mem<u32>(v36 + 1) = P(v37);
      while ( v35 < (u8)mem<u8>(gc<u8>(0x80587DF8)) )
      {
        v38 = mem<s32>(gc<u8>(0x805AC2D8)) + a4;
        if ( mem<u8>(mem<s32>(gc<u8>(0x805AC2D8)) + a4 + 290) == 255 && a2 == mem<u8>(v38 + 289) )
          mem<u32>(v38 + 480) = P(v37);
        a4 += 1112;
        ++v35;
      }
    }
    v32 = 1;
    goto LABEL_65;
  }
  if ( (u8)a1 >= 0x26u )
  {
    if ( (u8)a1 == 97 )
    {
      inpSetRPNInc(a3, a2);
      v32 = 1;
      goto LABEL_65;
    }
    if ( (u8)a1 == 96 )
    {
      inpSetRPNDec(a3, a2);
      v32 = 1;
      goto LABEL_65;
    }
  }
  else if ( (u8)a1 == 6 )
  {
    inpSetRPNHi(a3, a2, a4);
    v32 = 1;
    goto LABEL_65;
  }
  v44 = (u8)mem<u8>(gc<u8>(0x8059D570) + 1 * (134 * a2 + (u8)a1));
  v32 = ((v44 - (a4 & 0x7F)) | ((a4 & 0x7Fu) - v44)) >> 31;
LABEL_65:
  v45 = 134 * a2;
  v46 = v8 & 0x7F;
  mem<u8>(gc<u8>(0x8059D570) + 1 * (v45 + v6)) = P(v8 & 0x7F);
  v47 = v32 == 0;
  a1 = (s32)mem<u8>(gc<u8>(0x8059D570));
  if ( !v47 )
  {
    v48 = 0;
    a1 = (s32)(gc<u8>(0x80580000));
    v49 = 0;
    while ( v48 < (u8)mem<u8>(gc<u8>(0x80587DF8)) )
    {
      a1 = mem<s32>(gc<u8>(0x805AC2D8)) + v49;
      if ( a3 == mem<u8>(mem<s32>(gc<u8>(0x805AC2D8)) + v49 + 290) && a2 == mem<u8>(a1 + 289) )
      {
        mem<u32>(a1 + 544) = 0x7FFF;
        a1 = synthKeyStateUpdate(mem<s32>(gc<u8>(0x805AC2D8)) + v49, v45, v46, a4, v5);
      }
      v49 += 1112;
      ++v48;
    }
  }
LABEL_72:
  return a1;
}

// 802250A0 inpSetMidiCtrl14
s32 inpSetMidiCtrl14(s32 a1, u8 a2, u8 a3, u32 a4) {
    char v6 = 0;
    char v7 = 0;
    char v8 = 0;
    char v9 = 0;

  if ( a2 != 255 )
  {
    if ( (u8)a1 >= 0x40u )
    {
      if ( (u8)a1 == 128 || (u8)a1 == 129 || (u8)a1 == 132 || (u8)a1 == 133 )
      {
        v8 = a1 & 0xFE;
        v9 = a4;
        inpSetMidiCtrl(a1 & 0xFE, a2, a3, (u8)(a4 >> 7));
        return inpSetMidiCtrl(v8 + 1, a2, a3, v9 & 0x7F);
      }
      else
      {
        return inpSetMidiCtrl((u8)a1, a2, a3, (u8)(a4 >> 7));
      }
    }
    else
    {
      v6 = a1 & 0x1F;
      v7 = a4;
      inpSetMidiCtrl(a1 & 0x1F, a2, a3, (u8)(a4 >> 7));
      return inpSetMidiCtrl(v6 + 32, a2, a3, v7 & 0x7F);
    }
  }
  return a1;
}

// 802251C4 inpResetMidiCtrl
s32 inpResetMidiCtrl(s32 a1, s32 a2, s32 a3) {
    u8* v3 = nullptr;
    u8 v5 = 0;
    char* v6 = nullptr;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;

  v3 = P((u8*)(gc<u8>(0x802745D8)));
  v5 = a1;
  if ( a3 )
    v3 = P((u8*)(gc<u8>(0x80274550)));
  if ( (u8)a2 == 255 )
    v6 = P(P(gc<u8>(0x8059D570) + 1 * (134 * (u8)a1)));
  else
    v6 = P(P(gc<u8>(0x80598DF0) + 1 * (2144 * (u8)a2 + 134 * (u8)a1)));
  if ( a3 )
  {
    gc_memmove((u32)v6, (u32)v3, 134);
  }
  else
  {
    v7 = 0;
    v8 = 67;
    do
    {
      v9 = *v3;
      if ( v9 != 255 )
        *v6 = v9;
      v10 = v3[1];
      if ( v10 != 255 )
        v6[1] = v10;
      ++v7;
      v6 += 2;
      v3 += 2;
      --v8;
    }
    while ( v8 );
  }
  return P(inpSetMidiLastNote(v5, a2, 255));
}

// 802252B4 inpGetMidiCtrl
s32 inpGetMidiCtrl(u8 a1, u8 a2, u8 a3) {
    char* v3 = nullptr;
    char* v5 = nullptr;
    char* v6 = nullptr;
    char* v7 = nullptr;
    char* v8 = nullptr;

  if ( a2 == 255 )
    return 0;
  if ( a3 == 255 )
  {
    if ( a1 >= 0x40u )
    {
      if ( a1 >= 0x46u )
      {
        if ( a1 < 0x60u || a1 >= 0x66u )
        {
          if ( a1 == 128 || a1 == 129 )
          {
            v7 = P(P(gc<u8>(0x8059D570) + 1 * (134 * a2 + (a1 & 0xFE))));
            return ((u8)*v7 << 7) | (u16)(u8)v7[1];
          }
          else if ( a1 == 132 || a1 == 133 )
          {
            v8 = P(P(gc<u8>(0x8059D570) + 1 * (134 * a2 + (a1 & 0xFE))));
            return ((u8)*v8 << 7) | (u16)(u8)v8[1];
          }
          else
          {
            return (u8)mem<u8>(gc<u8>(0x8059D570) + 1 * (134 * a2 + a1)) << 7;
          }
        }
        else
        {
          return 0;
        }
      }
      else
      {
        return ~(((u8)mem<u8>(gc<u8>(0x8059D570) + 1 * (134 * a2 + a1)) >= 0x40u) - 1) & 0x3FFF;
      }
    }
    else
    {
      return ((u8)mem<u8>(gc<u8>(0x8059D570) + 1 * (134 * a2 + (a1 & 0x1F))) << 7) | (u16)(u8)mem<u8>(gc<u8>(0x8059D570) + 1 * (134 * a2 + 32 + (a1 & 0x1F)));
    }
  }
  else if ( a1 >= 0x40u )
  {
    if ( a1 >= 0x46u )
    {
      if ( a1 < 0x60u || a1 >= 0x66u )
      {
        if ( a1 == 128 || a1 == 129 )
        {
          v5 = P(P(gc<u8>(0x80598DF0) + 1 * (2144 * a3 + 134 * a2 + (a1 & 0xFE))));
          return ((u8)*v5 << 7) | (u16)(u8)v5[1];
        }
        else if ( a1 == 132 || a1 == 133 )
        {
          v6 = P(P(gc<u8>(0x80598DF0) + 1 * (2144 * a3 + 134 * a2 + (a1 & 0xFE))));
          return ((u8)*v6 << 7) | (u16)(u8)v6[1];
        }
        else
        {
          return (u8)mem<u8>(gc<u8>(0x80598DF0) + 1 * (2144 * a3 + 134 * a2 + a1)) << 7;
        }
      }
      else
      {
        return 0;
      }
    }
    else
    {
      return ~(((u8)mem<u8>(gc<u8>(0x80598DF0) + 1 * (2144 * a3 + 134 * a2 + a1)) >= 0x40u) - 1) & 0x3FFF;
    }
  }
  else
  {
    v3 = P(P(gc<u8>(0x80598DF0) + 1 * (2144 * a3 + 134 * a2 + (a1 & 0x1F))));
    return ((u8)*v3 << 7) | (u16)(u8)v3[32];
  }
}

// 80225578 inpGetChannelDefaults
char* inpGetChannelDefaults(u8 a1, u8 a2) {
  if ( a2 == 255 )
    return (char*)(gc<u8>(0x8059F6F0)) + 9 * a1;
  else
    return P((gc<u8>(0x8059D0F0) + 1 * (144 * a2 + 9 * a1)));
}

// 802255BC inpResetChannelDefaults
char* inpResetChannelDefaults(u8 a1, u8 a2) {
    char* result = nullptr;

  if ( a2 == 255 )
    result = P((char*)(gc<u8>(0x8059F6F0)) + 9 * a1);
  else
    result = P(P(gc<u8>(0x8059D0F0) + 1 * (144 * a2 + 9 * a1)));
  *result = 2;
  mem<u32>(result + 1) = P(mem<s32>(gc<u8>(0x805AC3FC)));
  mem<u32>(result + 5) = P(mem<s32>(gc<u8>(0x805AC3F8)));
  return result;
}

// 80225618 inpAddCtrl
s32 inpAddCtrl(s32 a1, char a2, s32 a3, char a4, s32 a5) {
    char v5 = 0;
    s32 v6 = 0;
    u32 v9 = 0;
    s32 v10 = 0;
  v5 = a4;
  v6 = a1;
  if ( !a4 )
    mem<u8>(a1 + 34) = 0;
  v9 = mem<u8>(a1 + 34);
  if ( v9 < 4 )
  {
    mem<u8>(a1 + 34) = P(v9 + 1);
    if ( !a5 )
      a2 = inpTranslateExCtrl(a2);
    if ( a5 )
      v5 |= 0x10u;
    v10 = (8 * v9) & 0x7F8;
    mem<u8>(v6 + v10) = P(a2);
    a1 = v6 + v10;
    mem<u8>(a1 + 1) = P(v5);
    mem<u32>(a1 + 4) = P(a3);
  }
  return a1;
}

// 802256B0 inpFXCopyCtrl
char* inpFXCopyCtrl(u8 a1, s32 a2, s32 a3) {
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    char* result = nullptr;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;

  v3 = a1;
  v4 = (u8)mem<u32>(a2 + 244);
  v5 = (u8)mem<u32>(a3 + 244);
  if ( a1 >= 0x40u )
  {
    if ( a1 == 128 || a1 == 129 )
    {
      v10 = a1 & 0xFE;
      v11 = 134 * v4;
      mem<u8>(gc<u8>(0x8059D570) + 1 * (v11 + v10)) = P(mem<u8>(gc<u8>(0x8059D570) + 1 * (134 * v5 + v10)));
      result = P((char*)(u8)mem<u8>(gc<u8>(0x8059D571) + 1 * (134 * v5 + v10)));
      mem<u8>(gc<u8>(0x8059D571) + 1 * (v11 + v10)) = P((s8)result);
    }
    else if ( a1 == 132 || a1 == 133 )
    {
      v12 = a1 & 0xFE;
      v13 = 134 * v4;
      mem<u8>(gc<u8>(0x8059D570) + 1 * (v13 + v12)) = P(mem<u8>(gc<u8>(0x8059D570) + 1 * (134 * v5 + v12)));
      result = P((char*)(u8)mem<u8>(gc<u8>(0x8059D571) + 1 * (134 * v5 + v12)));
      mem<u8>(gc<u8>(0x8059D571) + 1 * (v13 + v12)) = P((s8)result);
    }
    else
    {
      result = P(P(gc<u8>(0x8059D570) + 1 * (134 * v4)));
      result[v3] = mem<u8>(gc<u8>(0x8059D570) + 1 * (134 * v5 + v3));
    }
  }
  else
  {
    v6 = 134 * v5;
    v7 = 134 * v4;
    mem<u8>(gc<u8>(0x8059D570) + 1 * (v7 + (a1 & 0x1F))) = P(mem<u8>(gc<u8>(0x8059D570) + 1 * (134 * v5 + (a1 & 0x1F))));
    v8 = v7 + (a1 & 0x1F);
    result = P((char*)(u8)mem<u8>(gc<u8>(0x8059D590) + 1 * (v6 + (a1 & 0x1F))));
    mem<u8>(gc<u8>(0x8059D590) + 1 * (v8)) = P((s8)result);
  }
  return result;
}

// 802257C4 inpSetMidiLastNote
char* inpSetMidiLastNote(u8 a1, s32 a2, char a3) {
    s32 v3 = 0;

  if ( (u8)a2 == 255 )
  {
    mem<u8>(gc<u8>(0x8059F9B0) + 1 * (a1)) = P(a3);
    return P((gc<u8>(0x8059F9B0)));
  }
  else
  {
    v3 = (16 * a2) & 0xFF0;
    mem<u8>(gc<u8>(0x8059F930) + 1 * (v3 + a1)) = P(a3);
    return P((gc<u8>(0x8059F930) + 1 * (v3)));
  }
}

// 80225800 inpGetMidiLastNote
s32 inpGetMidiLastNote(u8 a1, s32 a2) {
  if ( (u8)a2 == 255 )
    return (u8)mem<u8>(gc<u8>(0x8059F9B0) + 1 * (a1));
  else
    return (u8)mem<u8>(gc<u8>(0x8059F930) + 1 * (((16 * a2) & 0xFF0) + a1));
}

// 8022583C _GetInputValue
s32 GetInputValue(s32 a1, const char* a2, s32 a3, s32 a4) {
    s32 v4 = 0;
    u8 v7 = 0;
    u8 v8 = 0;
    char* v9 = nullptr;
    s32 v10 = 0;
    u32 i = 0;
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
    s32 MidiCtrl = 0;
    s32 v27 = 0;
    s32 v28 = 0;
    s32 v29 = 0;
    u32 v30 = 0;
    s32 v31 = 0;
    s32 v32 = 0;
    s32 v33 = 0;
    u32 v34 = 0;
    s32 v35 = 0;
    s32 v36 = 0;
    s32 v37 = 0;
  v7 = a3;
  v8 = a4;
  v9 = P(a2);
  v10 = 0;
  for ( i = 0; i < (u8)a2[34]; ++i )
  {
    if ( (v9[1] & 0x10) != 0 )
    {
      if ( a1 )
        v12 = (s16)varGet(a1, 0, *v9);
      else
        v12 = 0;
      v13 = v12;
LABEL_18:
      v16 = (v13 * (mem<s32>(reinterpret_cast<u8*>(v9) + 4) >> 1)) >> 15;
      if ( v16 >= -8192 )
      {
        v17 = 0x1FFF;
        if ( v16 <= 0x1FFF )
          v17 = v16;
      }
      else
      {
        v17 = -8192;
      }
      if ( (v9[1] & 0xF) == 2 )
      {
        if ( v4 )
        {
          v21 = ((v10 - 0x2000) * v17) >> 13;
        }
        else
        {
          v4 = 1;
          v21 = (u32)(v17 * v10) >> 13;
        }
        if ( v21 >= -8192 )
        {
          v22 = 0x1FFF;
          if ( v21 <= 0x1FFF )
            v22 = v21;
        }
        else
        {
          v22 = -8192;
        }
        v10 = v22 + 0x2000;
      }
      else if ( (v9[1] & 0xFu) >= 2 )
      {
        if ( (v9[1] & 0xFu) < 4 )
        {
          if ( v4 )
          {
            v23 = v10 - 0x2000 - v17;
            if ( v23 >= -8192 )
            {
              v24 = 0x1FFF;
              if ( v23 <= 0x1FFF )
                v24 = v23;
            }
            else
            {
              v24 = -8192;
            }
            v10 = v24 + 0x2000;
          }
          else
          {
            v25 = v10 - v17;
            if ( v25 <= 0x3FFF )
              v10 = v25 & ~(v25 >> 31);
            else
              v10 = 0x3FFF;
          }
        }
      }
      else if ( (v9[1] & 0xF) != 0 )
      {
        if ( v4 )
        {
          v18 = v10 + v17 - 0x2000;
          if ( v18 >= -8192 )
          {
            v19 = 0x1FFF;
            if ( v18 <= 0x1FFF )
              v19 = v18;
          }
          else
          {
            v19 = -8192;
          }
          v10 = v19 + 0x2000;
        }
        else
        {
          v20 = v10 + v17;
          if ( v20 <= 0x3FFF )
            v10 = v20 & ~(v20 >> 31);
          else
            v10 = 0x3FFF;
        }
      }
      else
      {
        v10 = v17 + 0x2000;
        v4 = 1;
      }
      goto LABEL_108;
    }
    v14 = (u8)*v9;
    if ( v14 == 128 || v14 == 1 || v14 == 10 || (u8)(v14 + 96) <= 1u || v14 == 131 )
    {
      if ( (u8)*v9 >= 0xA2u || (u8)*v9 < 0xA0u )
      {
        v13 = (u16)inpGetMidiCtrl(v14, v7, v8) - 0x2000;
      }
      else if ( a1 )
      {
        v15 = mem<s16>(a1 + 12 * v14 - 1464);
        mem<u8>(a1 + v14 + 312) = 1;
        v13 = 2 * v15;
      }
      else
      {
        v13 = 0;
      }
      goto LABEL_18;
    }
    if ( v14 == 163 )
    {
      if ( a1 )
        MidiCtrl = mem<u32>(a1 + 348) >> 9;
      else
        MidiCtrl = 0;
      goto LABEL_73;
    }
    if ( (u8)*v9 >= 0xA3u )
    {
      if ( (u8)*v9 < 0xA5u )
      {
        if ( a1 )
        {
          MidiCtrl = ((u64)(mem<u64>(gc<u8>(0x805AC2E8)) - mem<u64>(a1 + 144)) >> 32 << 24) | ((u32)(mem<u64>(gc<u8>(0x805AC2E8)) - mem<u32>(a1 + 148)) >> 8) & 0xFFFFFF;
          if ( MidiCtrl > 0x3FFF )
            MidiCtrl = 0x3FFF;
          mem<u8>(a1 + 168) = 1;
        }
        else
        {
          MidiCtrl = 0;
        }
        goto LABEL_73;
      }
    }
    else if ( (u8)*v9 >= 0xA2u )
    {
      if ( a1 )
        MidiCtrl = mem<u8>(a1 + 305) << 7;
      else
        MidiCtrl = 0;
      goto LABEL_73;
    }
    MidiCtrl = (u16)inpGetMidiCtrl(v14, v7, v8);
LABEL_73:
    v27 = (MidiCtrl * (mem<s32>(reinterpret_cast<u8*>(v9) + 4) >> 1)) >> 15;
    if ( v27 > 0x3FFF )
      v27 = 0x3FFF;
    if ( (v9[1] & 0xF) == 2 )
    {
      if ( v4 )
      {
        v32 = (v27 * (v10 - 0x2000)) >> 14;
        if ( v32 >= -8192 )
        {
          v33 = 0x1FFF;
          if ( v32 <= 0x1FFF )
            v33 = v32;
        }
        else
        {
          v33 = -8192;
        }
        v10 = v33 + 0x2000;
      }
      else
      {
        v34 = (u32)(v10 * v27) >> 14;
        v10 = 0x3FFF;
        if ( v34 <= 0x3FFF )
          v10 = v34;
      }
    }
    else if ( (v9[1] & 0xFu) >= 2 )
    {
      if ( (v9[1] & 0xFu) < 4 )
      {
        if ( v4 )
        {
          v35 = v10 - 0x2000 - v27;
          if ( v35 >= -8192 )
          {
            v36 = 0x1FFF;
            if ( v35 <= 0x1FFF )
              v36 = v35;
          }
          else
          {
            v36 = -8192;
          }
          v10 = v36 + 0x2000;
        }
        else
        {
          v37 = v10 - v27;
          if ( v37 <= 0x3FFF )
            v10 = v37 & ~(v37 >> 31);
          else
            v10 = 0x3FFF;
        }
      }
    }
    else if ( (v9[1] & 0xF) != 0 )
    {
      if ( v4 )
      {
        v28 = v10 + v27 - 0x2000;
        if ( v28 >= -8192 )
        {
          v29 = 0x1FFF;
          if ( v28 <= 0x1FFF )
            v29 = v28;
        }
        else
        {
          v29 = -8192;
        }
        v10 = v29 + 0x2000;
      }
      else
      {
        v30 = v10 + v27;
        v31 = 0x3FFF;
        if ( v30 <= 0x3FFF )
          v31 = v30;
        v10 = v31;
      }
    }
    else
    {
      v10 = v27;
      v4 = 0;
    }
LABEL_108:
    v9 += 8;
  }
  mem<u16>(a2 + 32) = P(v10);
  return (u16)v10;
}

// 80225CDC inpGetVolume
s32 inpGetVolume(s32 a1) {
    s32 v1 = 0;

  v1 = mem<u32>(a1 + 544);
  if ( (v1 & 1) == 0 )
    return mem<u16>(a1 + 580);
  mem<u32>(a1 + 544) = P(v1 & 0xFFFFFFFE);
  return GetInputValue(a1, P((char*)(a1 + 548)), mem<u8>(a1 + 289), mem<u8>(a1 + 290));
}

// 80225D24 inpGetPanning
s32 inpGetPanning(s32 a1) {
    s32 v1 = 0;

  v1 = mem<u32>(a1 + 544);
  if ( (v1 & 2) == 0 )
    return mem<u16>(a1 + 616);
  mem<u32>(a1 + 544) = P(v1 & 0xFFFFFFFD);
  return GetInputValue(a1, P((char*)(a1 + 584)), mem<u8>(a1 + 289), mem<u8>(a1 + 290));
}

// 80225D6C inpGetSurPanning
s32 inpGetSurPanning(s32 a1) {
    s32 v1 = 0;

  v1 = mem<u32>(a1 + 544);
  if ( (v1 & 4) == 0 )
    return mem<u16>(a1 + 652);
  mem<u32>(a1 + 544) = P(v1 & 0xFFFFFFFB);
  return GetInputValue(a1, P((char*)(a1 + 620)), mem<u8>(a1 + 289), mem<u8>(a1 + 290));
}

// 80225DB4 inpGetPitchBend
s32 inpGetPitchBend(s32 a1) {
    s32 v1 = 0;

  v1 = mem<u32>(a1 + 544);
  if ( (v1 & 8) == 0 )
    return mem<u16>(a1 + 688);
  mem<u32>(a1 + 544) = P(v1 & 0xFFFFFFF7);
  return GetInputValue(a1, P((char*)(a1 + 656)), mem<u8>(a1 + 289), mem<u8>(a1 + 290));
}

// 80225DFC inpGetDoppler
s32 inpGetDoppler(s32 a1) {
    s32 v1 = 0;

  v1 = mem<u32>(a1 + 544);
  if ( (v1 & 0x10) == 0 )
    return mem<u16>(a1 + 724);
  mem<u32>(a1 + 544) = P(v1 & 0xFFFFFFEF);
  return GetInputValue(a1, P((char*)(a1 + 692)), mem<u8>(a1 + 289), mem<u8>(a1 + 290));
}

// 80225E44 inpGetModulation
s32 inpGetModulation(s32 a1) {
    s32 v1 = 0;

  v1 = mem<u32>(a1 + 544);
  if ( (v1 & 0x20) == 0 )
    return mem<u16>(a1 + 760);
  mem<u32>(a1 + 544) = P(v1 & 0xFFFFFFDF);
  return GetInputValue(a1, P((char*)(a1 + 728)), mem<u8>(a1 + 289), mem<u8>(a1 + 290));
}

// 80225E8C inpGetPedal
s32 inpGetPedal(s32 a1) {
    s32 v1 = 0;

  v1 = mem<u32>(a1 + 544);
  if ( (v1 & 0x40) == 0 )
    return mem<u16>(a1 + 796);
  mem<u32>(a1 + 544) = P(v1 & 0xFFFFFFBF);
  return GetInputValue(a1, P((char*)(a1 + 764)), mem<u8>(a1 + 289), mem<u8>(a1 + 290));
}

// 80225ED4 inpGetPreAuxA
s32 inpGetPreAuxA(s32 a1) {
    s32 v1 = 0;

  v1 = mem<u32>(a1 + 544);
  if ( (v1 & 0x100) == 0 )
    return mem<u16>(a1 + 868);
  mem<u32>(a1 + 544) = P(v1 & 0xFFFFFEFF);
  return GetInputValue(a1, P((char*)(a1 + 836)), mem<u8>(a1 + 289), mem<u8>(a1 + 290));
}

// 80225F1C inpGetReverb
s32 inpGetReverb(s32 a1) {
    s32 v1 = 0;

  v1 = mem<u32>(a1 + 544);
  if ( (v1 & 0x200) == 0 )
    return mem<u16>(a1 + 904);
  mem<u32>(a1 + 544) = P(v1 & 0xFFFFFDFF);
  return GetInputValue(a1, P((char*)(a1 + 872)), mem<u8>(a1 + 289), mem<u8>(a1 + 290));
}

// 80225F64 inpGetPreAuxB
s32 inpGetPreAuxB(s32 a1) {
    s32 v1 = 0;

  v1 = mem<u32>(a1 + 544);
  if ( (v1 & 0x400) == 0 )
    return mem<u16>(a1 + 940);
  mem<u32>(a1 + 544) = P(v1 & 0xFFFFFBFF);
  return GetInputValue(a1, P((char*)(a1 + 908)), mem<u8>(a1 + 289), mem<u8>(a1 + 290));
}

// 80225FAC inpGetPostAuxB
s32 inpGetPostAuxB(s32 a1) {
    s32 v1 = 0;

  v1 = mem<u32>(a1 + 544);
  if ( (v1 & 0x800) == 0 )
    return mem<u16>(a1 + 976);
  mem<u32>(a1 + 544) = P(v1 & 0xFFFFF7FF);
  return GetInputValue(a1, P((char*)(a1 + 944)), mem<u8>(a1 + 289), mem<u8>(a1 + 290));
}

// 80225FF4 inpGetTremolo
s32 inpGetTremolo(s32 a1) {
    s32 v1 = 0;

  v1 = mem<u32>(a1 + 544);
  if ( (v1 & 0x1000) == 0 )
    return mem<u16>(a1 + 1012);
  mem<u32>(a1 + 544) = P(v1 & 0xFFFFEFFF);
  return GetInputValue(a1, P((char*)(a1 + 980)), mem<u8>(a1 + 289), mem<u8>(a1 + 290));
}

// 8022603C inpGetFilterSwitch
s32 inpGetFilterSwitch(s32 a1) {
    s32 v1 = 0;

  v1 = mem<u32>(a1 + 544);
  if ( (v1 & 0x2000) == 0 )
    return mem<u16>(a1 + 1048);
  mem<u32>(a1 + 544) = P(v1 & 0xFFFFDFFF);
  return GetInputValue(a1, P((char*)(a1 + 1016)), mem<u8>(a1 + 289), mem<u8>(a1 + 290));
}

// 80226084 inpGetFilterParameter
s32 inpGetFilterParameter(s32 a1) {
    s32 v1 = 0;

  v1 = mem<u32>(a1 + 544);
  if ( (v1 & 0x4000) == 0 )
    return mem<u16>(a1 + 1084);
  mem<u32>(a1 + 544) = P(v1 & 0xFFFFBFFF);
  return GetInputValue(a1, P((char*)(a1 + 1052)), mem<u8>(a1 + 289), mem<u8>(a1 + 290));
}

// 802260CC inpGetAuxA
s32 inpGetAuxA(u8 a1, s32 a2, s32 a3, s32 a4) {
    char* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;

  v4 = P((char*)(gc<u8>(0x80598BF0)) + ((a4 << 6) & 0x3FC0));
  v5 = (4 * a3) & 0x3FC;
  v6 = mem<s32>((char*)(gc<u8>(0x803D18C0)) + ((4 * a2) & 0x3FC));
  v7 = mem<u32>(&v4[v5]);
  if ( (-(v6 & v7) | v6 & v7) >= 0 )
    return mem<s16>(gc<u8>(0x80588B0C) + 2 * (72 * a1 + 16 + 18 * (u8)a2));
  mem<u32>(&v4[v5]) = v7 & ~v6;
  return GetInputValue(0, P((char*)(gc<u8>(0x80588B0C) + 2 * (72 * a1 + 18 * (u8)a2))), a3, a4);
}

// 80226180 inpGetAuxB
s32 inpGetAuxB(u8 a1, s32 a2, s32 a3, s32 a4) {
    char* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;

  v4 = P((char*)(gc<u8>(0x80598BF0)) + ((a4 << 6) & 0x3FC0));
  v5 = (4 * a3) & 0x3FC;
  v6 = mem<s32>((char*)(gc<u8>(0x803D18D0)) + ((4 * a2) & 0x3FC));
  v7 = mem<u32>(&v4[v5]);
  if ( (-(v6 & v7) | v6 & v7) >= 0 )
    return mem<s16>(gc<u8>(0x8058868C) + 2 * (72 * a1 + 16 + 18 * (u8)a2));
  mem<u32>(&v4[v5]) = v7 & ~v6;
  return GetInputValue(0, P((char*)(gc<u8>(0x8058868C) + 2 * (72 * a1 + 18 * (u8)a2))), a3, a4);
}

// 80226234 inpInit
s32 inpInit(s32 a1) {
    u16* v1 = nullptr;
    u16* v2 = nullptr;
    s32 v3 = 0;
    u32* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    u32* v7 = nullptr;
  if ( a1 )
  {
    mem<u8>(a1 + 548) = 7;
    mem<u8>(a1 + 549) = 0;
    mem<u32>(a1 + 552) = 0x10000;
    mem<u8>(a1 + 556) = 11;
    mem<u8>(a1 + 557) = 2;
    mem<u32>(a1 + 560) = 0x10000;
    mem<u8>(a1 + 582) = 2;
    mem<u8>(a1 + 584) = 10;
    mem<u8>(a1 + 585) = 0;
    mem<u32>(a1 + 588) = 0x10000;
    mem<u8>(a1 + 618) = 1;
    mem<u8>(a1 + 620) = -125;
    mem<u8>(a1 + 621) = 0;
    mem<u32>(a1 + 624) = 0x10000;
    mem<u8>(a1 + 654) = 1;
    mem<u8>(a1 + 656) = 0x80;
    mem<u8>(a1 + 657) = 0;
    mem<u32>(a1 + 660) = 0x10000;
    mem<u8>(a1 + 690) = 1;
    mem<u8>(a1 + 728) = 1;
    mem<u8>(a1 + 729) = 0;
    mem<u32>(a1 + 732) = 0x10000;
    mem<u8>(a1 + 762) = 1;
    mem<u8>(a1 + 764) = 64;
    mem<u8>(a1 + 765) = 0;
    mem<u32>(a1 + 768) = 0x10000;
    mem<u8>(a1 + 798) = 1;
    mem<u8>(a1 + 800) = 65;
    mem<u8>(a1 + 801) = 0;
    mem<u32>(a1 + 804) = 0x10000;
    mem<u8>(a1 + 834) = 1;
    mem<u8>(a1 + 870) = 0;
    mem<u8>(a1 + 872) = 91;
    mem<u8>(a1 + 873) = 0;
    mem<u32>(a1 + 876) = 0x10000;
    mem<u8>(a1 + 906) = 1;
    mem<u8>(a1 + 942) = 0;
    mem<u8>(a1 + 944) = 93;
    mem<u8>(a1 + 945) = 0;
    mem<u32>(a1 + 948) = 0x10000;
    mem<u8>(a1 + 978) = 1;
    mem<u8>(a1 + 692) = -124;
    mem<u8>(a1 + 693) = 0;
    mem<u32>(a1 + 696) = 0x10000;
    mem<u8>(a1 + 726) = 1;
    mem<u8>(a1 + 1014) = 0;
    mem<u8>(a1 + 1016) = 79;
    mem<u8>(a1 + 1017) = 0;
    mem<u32>(a1 + 1020) = 0x10000;
    mem<u8>(a1 + 1050) = 1;
    mem<u8>(a1 + 1052) = 31;
    mem<u8>(a1 + 1053) = 0;
    mem<u32>(a1 + 1056) = 0x10000;
    mem<u8>(a1 + 1086) = 1;
    mem<u32>(a1 + 544) = 0x7FFF;
    mem<u8>(a1 + 472) = 0;
    mem<u8>(a1 + 473) = 0;
    mem<u8>(a1 + 168) = 0;
  }
  else
  {
    v1 = P(P(gc<u8>(0x8058868C)));
    v2 = P(P(gc<u8>(0x80588B0C)));
    v3 = 2;
    do
    {
      mem<u8>(reinterpret_cast<u8*>(v2) + 34) = 0;
      mem<u8>(reinterpret_cast<u8*>(v1) + 34) = 0;
      mem<u8>(reinterpret_cast<u8*>(v2) + 70) = 0;
      mem<u8>(reinterpret_cast<u8*>(v1) + 70) = 0;
      mem<u8>(reinterpret_cast<u8*>(v2) + 106) = 0;
      mem<u8>(reinterpret_cast<u8*>(v1) + 106) = 0;
      mem<u8>(reinterpret_cast<u8*>(v2) + 142) = 0;
      mem<u8>(reinterpret_cast<u8*>(v1) + 142) = 0;
      mem<u8>(reinterpret_cast<u8*>(v2) + 178) = 0;
      mem<u8>(reinterpret_cast<u8*>(v1) + 178) = 0;
      mem<u8>(reinterpret_cast<u8*>(v2) + 214) = 0;
      mem<u8>(reinterpret_cast<u8*>(v1) + 214) = 0;
      mem<u8>(reinterpret_cast<u8*>(v2) + 250) = 0;
      mem<u8>(reinterpret_cast<u8*>(v1) + 250) = 0;
      mem<u8>(reinterpret_cast<u8*>(v2) + 286) = 0;
      mem<u8>(reinterpret_cast<u8*>(v1) + 286) = 0;
      mem<u8>(reinterpret_cast<u8*>(v2) + 322) = 0;
      mem<u8>(reinterpret_cast<u8*>(v1) + 322) = 0;
      mem<u8>(reinterpret_cast<u8*>(v2) + 358) = 0;
      mem<u8>(reinterpret_cast<u8*>(v1) + 358) = 0;
      mem<u8>(reinterpret_cast<u8*>(v2) + 394) = 0;
      mem<u8>(reinterpret_cast<u8*>(v1) + 394) = 0;
      mem<u8>(reinterpret_cast<u8*>(v2) + 430) = 0;
      mem<u8>(reinterpret_cast<u8*>(v1) + 430) = 0;
      mem<u8>(reinterpret_cast<u8*>(v2) + 466) = 0;
      mem<u8>(reinterpret_cast<u8*>(v1) + 466) = 0;
      mem<u8>(reinterpret_cast<u8*>(v2) + 502) = 0;
      mem<u8>(reinterpret_cast<u8*>(v1) + 502) = 0;
      mem<u8>(reinterpret_cast<u8*>(v2) + 538) = 0;
      mem<u8>(reinterpret_cast<u8*>(v1) + 538) = 0;
      mem<u8>(reinterpret_cast<u8*>(v2) + 574) = 0;
      v2 += 288;
      mem<u8>(reinterpret_cast<u8*>(v1) + 574) = 0;
      v1 += 288;
      --v3;
    }
    while ( v3 );
    v4 = P(P(gc<u8>(0x80598BF0)));
    v5 = 0;
    v6 = 4;
    do
    {
      mem<u32>(v4) = 255;
      mem<u32>(v4 + (1)) = 255;
      mem<u32>(v4 + (2)) = 255;
      mem<u32>(v4 + (3)) = 255;
      mem<u32>(v4 + (4)) = 255;
      mem<u32>(v4 + (5)) = 255;
      mem<u32>(v4 + (6)) = 255;
      mem<u32>(v4 + (7)) = 255;
      mem<u32>(v4 + (8)) = 255;
      mem<u32>(v4 + (9)) = 255;
      mem<u32>(v4 + (10)) = 255;
      mem<u32>(v4 + (11)) = 255;
      mem<u32>(v4 + (12)) = 255;
      mem<u32>(v4 + (13)) = 255;
      mem<u32>(v4 + (14)) = 255;
      mem<u32>(v4 + (15)) = 255;
      v7 = P(v4 + 16);
      mem<u32>(v7) = 255;
      ++v5;
      mem<u32>(v7 + (1)) = 255;
      mem<u32>(v7 + (2)) = 255;
      mem<u32>(v7 + (3)) = 255;
      mem<u32>(v7 + (4)) = 255;
      mem<u32>(v7 + (5)) = 255;
      mem<u32>(v7 + (6)) = 255;
      mem<u32>(v7 + (7)) = 255;
      mem<u32>(v7 + (8)) = 255;
      mem<u32>(v7 + (9)) = 255;
      mem<u32>(v7 + (10)) = 255;
      mem<u32>(v7 + (11)) = 255;
      mem<u32>(v7 + (12)) = 255;
      mem<u32>(v7 + (13)) = 255;
      mem<u32>(v7 + (14)) = 255;
      mem<u32>(v7 + (15)) = 255;
      v4 = P(v7 + 16);
      --v6;
    }
    while ( v6 );
  }
  mem<s32>(gc<u8>(0x805AC3FC)) = 80;
  mem<s32>(gc<u8>(0x805AC3F8)) = 16000;
  return 80;
}

// 802264F8 inpTranslateExCtrl
s32 inpTranslateExCtrl(char a1) {
    s32 result = 0;

  switch ( a1 )
  {
    case -128:
      result = 128;
      break;
    case -127:
      result = 130;
      break;
    case -126:
      result = 160;
      break;
    case -125:
      result = 161;
      break;
    case -124:
      result = 131;
      break;
    case -123:
      result = 132;
      break;
    case -122:
      result = 162;
      break;
    case -121:
      result = 163;
      break;
    case -120:
      result = 164;
      break;
  }
  return result;
}

// 80226568 inpGetExCtrl
s32 inpGetExCtrl(s32 a1, u8 a2) {
    u8 v2 = 0;
    s32 v4 = 0;

  v2 = a2;
  switch ( a2 )
  {
    case 0x80u:
      v2 = 0x80;
      break;
    case 0x81u:
      v2 = -126;
      break;
    case 0x82u:
      v2 = -96;
      break;
    case 0x83u:
      v2 = -95;
      break;
    case 0x84u:
      v2 = -125;
      break;
    case 0x85u:
      v2 = -124;
      break;
    case 0x86u:
      v2 = -94;
      break;
    case 0x87u:
      v2 = -93;
      break;
    case 0x88u:
      v2 = -92;
      break;
    default:
      break;
  }
  if ( v2 == 161 )
    return (u16)(2 * mem<u16>(a1 + 468) + 0x2000);
  if ( v2 == 160 )
    return (u16)(2 * mem<u16>(a1 + 456) + 0x2000);
  v4 = mem<u8>(a1 + 289);
  if ( v4 == 255 )
    return 0;
  else
    return (u16)inpGetMidiCtrl(a2, v4, mem<u8>(a1 + 290));
}

// 80226664 inpSetExCtrl
s32 inpSetExCtrl(s32 a1, u8 a2, s16 a3) {
    s16 v3 = 0;
    bool v5 = 0;
    u8 v6 = 0;
    s32 v7 = 0;
    u8 v8 = 0;
    char v9 = 0;
    char v10 = 0;
    char v11 = 0;
    char v12 = 0;

  if ( a3 >= 0 )
  {
    v5 = a3 > 0x3FFF;
    v3 = 0x3FFF;
    if ( !v5 )
      v3 = a3;
  }
  else
  {
    v3 = 0;
  }
  v6 = a2;
  switch ( a2 )
  {
    case 0x80u:
      v6 = 0x80;
      break;
    case 0x81u:
      v6 = -126;
      break;
    case 0x82u:
      v6 = -96;
      break;
    case 0x83u:
      v6 = -95;
      break;
    case 0x84u:
      v6 = -125;
      break;
    case 0x85u:
      v6 = -124;
      break;
    case 0x86u:
      v6 = -94;
      break;
    case 0x87u:
      v6 = -93;
      break;
    case 0x88u:
      v6 = -92;
      break;
    default:
      break;
  }
  if ( v6 >= 0xA2u || v6 < 0xA0u )
  {
    v7 = mem<u8>(a1 + 289);
    if ( v7 != 255 )
    {
      v8 = mem<u8>(a1 + 290);
      if ( a2 >= 0x40u )
      {
        if ( a2 == 128 || a2 == 129 || a2 == 132 || a2 == 133 )
        {
          v11 = a2 & 0xFE;
          v12 = v3;
          inpSetMidiCtrl(a2 & 0xFE, mem<u8>(a1 + 289), v8, (u8)((u32)v3 >> 7));
          return inpSetMidiCtrl(v11 + 1, v7, v8, v12 & 0x7F);
        }
        else
        {
          return inpSetMidiCtrl(a2, v7, v8, (u8)((u32)v3 >> 7));
        }
      }
      else
      {
        v9 = a2 & 0x1F;
        v10 = v3;
        inpSetMidiCtrl(a2 & 0x1F, mem<u8>(a1 + 289), v8, (u8)((u32)v3 >> 7));
        return inpSetMidiCtrl(v9 + 32, v7, v8, v10 & 0x7F);
      }
    }
  }
  return a1;
}

// 80226848 sndRand
s32 sndRand() {
    s32 result = 0;

  result = (u16)((u32)(-1472914077 * mem<s32>(gc<u8>(0x805ABB00))) >> 6);
  mem<s32>(gc<u8>(0x805ABB00)) *= -1472914077;
  return result;
}

// 80226864 sndSin
s32 sndSin(s16 a1) {
    u32 v1 = 0;

  v1 = a1 & 0xFFF;
  if ( v1 < 0x400 )
    return mem<s16>((char*)(gc<u8>(0x803D1950)) + ((2 * v1) & 0x1FFFE));
  if ( v1 < 0x800 )
    return mem<s16>(gc<u8>(0x803D1950) + 2 * (1023 - (a1 & 0x3FF)));
  if ( v1 >= 0xC00 )
    return (s16)-mem<s16>(gc<u8>(0x803D1950) + 2 * (1023 - (a1 & 0x3FF)));
  else
    return (s16)-mem<s16>((char*)(gc<u8>(0x803D1950)) + ((2 * v1) & 0x7FE));
}

// 802268F0 sndBSearch
s32 sndBSearch(s32 a1, s32 a2, s32 a3, s32 a4, u32 a5) {
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 result = 0;
  if ( a3 )
  {
    v9 = 1;
    v10 = a3;
    while ( 1 )
    {
      v11 = (v9 + v10) >> 1;
      v12 = call_fn<s32>(a5, a1, a2 + a4 * (v11 - 1));
      if ( !v12 )
        break;
      if ( v12 >= 0 )
        v9 = v11 + 1;
      else
        v10 = v11 - 1;
      if ( v9 > v10 )
        goto LABEL_9;
    }
    result = a2 + a4 * (v11 - 1);
  }
  else
  {
LABEL_9:
    result = 0;
  }
  return result;
}

// 80226994 sndSqrt
f64 sndSqrt(f64 a1) {
    f64 v1 = 0;
    f64 v2 = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  v1 = mem<f32>(gc<u8>(0x80274660));
  v2 = mem<f32>(gc<u8>(0x80274664));
  v3 = __frsqrte(a1);
  if ( a1 != mem<f32>(gc<u8>(0x80274668)) )
  {
    v4 = v3 * v2 * -(a1 * (v3 * v3) - v1);
    v5 = v4 * v2 * -(a1 * (v4 * v4) - v1);
    return a1 * (v5 * v2 * -(a1 * (v5 * v5) - v1));
  }
  return a1;
}

// 80226ABC sndConvertMs
u32* sndConvertMs(u32* a1) {
  mem<u32>(a1) <<= 8;
  return a1;
}

// 80226ACC sndConvertTicks
u32 sndConvertTicks(u32* a1, s32 a2) {
    u32 result = 0;

  result = synthGetTicksPerSecond(a2);
  mem<u32>(a1) = P((1000 * ((mem<u32>(a1) << 16) / result)) >> 5);
  return result;
}

// 80226B14 sndConvert2Ms
u32 sndConvert2Ms(u32 a1) {
  return a1 >> 8;
}

// 80226B1C snd_handle_irq
void snd_handle_irq() {
    s32 Dest = 0;
    u8 v1 = 0;
    s32 v2 = 0;
    u8 i = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;

  if ( mem<u8>(gc<u8>(0x805AC2A8)) )
  {
    streamCorrectLoops();
    hwIRQEnterCritical();
    Dest = salAiGetDest();
    salCtrlDsp(Dest);
    hwIRQLeaveCritical();
    hwIRQEnterCritical();
    salHandleAuxProcessing();
    hwIRQLeaveCritical();
    hwIRQEnterCritical();
    v1 = 0;
    mem<u8>(gc<u8>(0x805AC404)) ^= 1u;
    mem<u8>(gc<u8>(0x805AC403)) = P(((u8)mem<u8>(gc<u8>(0x805AC403)) + 1) % 3);
    while ( v1 < (u32)(u8)mem<u8>(gc<u8>(0x805AC402)) )
    {
      v2 = 248 * v1++;
      mem<u32>(mem<s32>(gc<u8>(0x805AC3D0)) + v2 + 36) = 0;
      mem<u32>(mem<s32>(gc<u8>(0x805AC3D0)) + v2 + 40) = 0;
      mem<u32>(mem<s32>(gc<u8>(0x805AC3D0)) + v2 + 44) = 0;
      mem<u32>(mem<s32>(gc<u8>(0x805AC3D0)) + v2 + 48) = 0;
      mem<u32>(mem<s32>(gc<u8>(0x805AC3D0)) + v2 + 52) = 0;
    }
    hwIRQLeaveCritical();
    for ( i = 0; i < 5u; ++i )
    {
      hwIRQEnterCritical();
      hwSetTimeOffset(i);
      seqHandle(0x100u);
      synthHandle(0x100u, v7, v6, v5, v4);
      hwIRQLeaveCritical();
    }
    hwIRQEnterCritical();
    hwSetTimeOffset(0);
    s3dHandle();
    hwIRQLeaveCritical();
    hwIRQEnterCritical();
    streamHandle();
    hwIRQLeaveCritical();
    hwIRQEnterCritical();
    vsSampleUpdates();
    hwIRQLeaveCritical();
  }
}

// 80226C70 hwInit
s32 hwInit(s32 a1, char a2, char a3, s32 a4) {
  hwInitIrq();
  mem<u8>(gc<u8>(0x805AC404)) = 0;
  mem<u8>(gc<u8>(0x805AC403)) = 0;
  mem<s32>(gc<u8>(0x805AC3D4)) = 0;
  if ( !salInitAi(reinterpret_cast<u32>(&snd_handle_irq), a4, P(a1)) || !salInitDspCtrl(a2, a3, a4 & 1) )
    return -1;
  if ( (a4 & 8) != 0 )
    hwEnableCompressor();
  if ( !salInitDsp() )
    return -1;
  hwEnableIrq();
  salStartAi();
  return 0;
}

// 80226D34 hwExit
s32 hwExit() {
    s32 v0 = 0;
    s32 v1 = 0;
    s32 v2 = 0;
    s32 result = 0;

  hwDisableIrq();
  v0 = salExitDsp();
  salExitDspCtrl(v0, v2, v1);
  salExitAi();
  hwEnableIrq();
  hwExitIrq();
  return result;
}

// 80226D68 hwSetTimeOffset
char hwSetTimeOffset(char a1) {
  mem<u8>(gc<u8>(0x805AC400)) = P(a1);
  return a1;
}

// 80226D70 hwGetTimeOffset
s32 hwGetTimeOffset() {
  return (u8)mem<u8>(gc<u8>(0x805AC400));
}

// 80226D78 hwIsActive
u32 hwIsActive(s32 a1) {
    u32 v1 = 0;

  v1 = mem<u8>(mem<s32>(gc<u8>(0x805AC3D0)) + 248 * a1 + 240);
  return (-v1 | v1) >> 31;
}

// 80226D98 hwGlobalActivity
s32 hwGlobalActivity() {
  return 0;
}

// 80226DA0 hwSetMesgCallback
u32 hwSetMesgCallback(u32 result) {
  mem<s32>(gc<u8>(0x805AC3D4)) = P(result);
  return result;
}

// 80226DA8 hwSetPriority
s32 hwSetPriority(s32 a1, s32 a2) {
    s32 result = 0;

  result = mem<s32>(gc<u8>(0x805AC3D0)) + 248 * a1;
  mem<u32>(result + 28) = P(a2);
  return result;
}

// 80226DBC hwInitSamplePlayback
s32 hwInitSamplePlayback(s32 a1, s16 a2, u32* a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8) {
    s32 v8 = 0;
    char v9 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    u32* v17 = nullptr;
    s32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;

  v8 = 0;
  v9 = a8;
  v11 = 248 * a1;
  v12 = 0;
  while ( (u8)v8 <= (u32)(u8)mem<u8>(gc<u8>(0x805AC400)) )
  {
    v13 = (4 * v8++) & 0x3FC;
    v14 = mem<s32>(gc<u8>(0x805AC3D0)) + v13 + 36;
    v15 = mem<u32>(v11 + v14) & 0x20;
    mem<u32>(v11 + v14) = 0;
    v12 |= v15;
  }
  mem<u32>(mem<s32>(gc<u8>(0x805AC3D0)) + v11 + 36) = P(v12);
  mem<u32>(mem<s32>(gc<u8>(0x805AC3D0)) + v11 + 28) = P(a5);
  mem<u32>(mem<s32>(gc<u8>(0x805AC3D0)) + v11 + 24) = P(a6);
  mem<u32>(mem<s32>(gc<u8>(0x805AC3D0)) + v11 + 244) = 0;
  mem<u16>(mem<s32>(gc<u8>(0x805AC3D0)) + v11 + 112) = P(a2);
  v16 = mem<u32>(a3 + (1));
  v17 = P((u32*)(mem<s32>(gc<u8>(0x805AC3D0)) + v11));
  mem<u32>(v17 + (29)) = P(mem<u32>(a3));
  mem<u32>(v17 + (30)) = P(v16);
  v18 = mem<u32>(a3 + (3));
  mem<u32>(v17 + (31)) = P(mem<u32>(a3 + (2)));
  mem<u32>(v17 + (32)) = P(v18);
  v19 = mem<u32>(a3 + (5));
  mem<u32>(v17 + (33)) = P(mem<u32>(a3 + (4)));
  mem<u32>(v17 + (34)) = P(v19);
  v20 = mem<u32>(a3 + (7));
  mem<u32>(v17 + (35)) = P(mem<u32>(a3 + (6)));
  mem<u32>(v17 + (36)) = P(v20);
  if ( a4 )
  {
    mem<u8>(mem<s32>(gc<u8>(0x805AC3D0)) + v11 + 164) = 0;
    mem<u32>(mem<s32>(gc<u8>(0x805AC3D0)) + v11 + 184) = 0;
    mem<u32>(mem<s32>(gc<u8>(0x805AC3D0)) + v11 + 188) = 0;
    mem<u16>(mem<s32>(gc<u8>(0x805AC3D0)) + v11 + 192) = 0x7FFF;
    mem<u32>(mem<s32>(gc<u8>(0x805AC3D0)) + v11 + 196) = 0;
  }
  mem<u8>(mem<s32>(gc<u8>(0x805AC3D0)) + v11 + 232) = -1;
  mem<u8>(mem<s32>(gc<u8>(0x805AC3D0)) + v11 + 233) = -1;
  mem<u8>(mem<s32>(gc<u8>(0x805AC3D0)) + v11 + 234) = -1;
  mem<u8>(mem<s32>(gc<u8>(0x805AC3D0)) + v11 + 235) = -1;
  if ( a7 )
  {
    hwSetSRCType(a1, 0);
    hwSetPolyPhaseFilter(a1, 1);
  }
  return hwSetITDMode(a1, v9);
}

// 80226F70 hwBreak
s32 hwBreak(s32 a1) {
    s32 v1 = 0;
    s32 v2 = 0;
    s32 result = 0;

  v1 = 248 * a1;
  v2 = mem<s32>(gc<u8>(0x805AC3D0)) + 248 * a1;
  if ( mem<u8>(v2 + 240) == 1 && !mem<u8>(gc<u8>(0x805AC400)) )
    mem<u8>(v2 + 242) = 1;
  result = mem<s32>(gc<u8>(0x805AC3D0)) + v1 + 4 * (u8)mem<u8>(gc<u8>(0x805AC400));
  mem<u32>(result + 36) |= 0x20u;
  return result;
}

// 80226FC0 hwSetADSR
s32 hwSetADSR(s32 a1, u16* a2, u8 a3) {
    s32 v5 = 0;
    u32 v6 = 0;
    s32 v7 = 0;
    u32 v8 = 0;
    s32 result = 0;

  if ( a3 )
  {
    if ( a3 < 3u )
    {
      v7 = 248 * a1;
      mem<u8>(mem<s32>(gc<u8>(0x805AC3D0)) + 248 * a1 + 164) = 1;
      mem<u8>(mem<s32>(gc<u8>(0x805AC3D0)) + 248 * a1 + 202) = 0;
      if ( a3 == 1 )
      {
        mem<u32>(mem<s32>(gc<u8>(0x805AC3D0)) + v7 + 184) = P((u16)adsrConvertTimeCents(mem<u32>(a2)));
        mem<u32>(mem<s32>(gc<u8>(0x805AC3D0)) + v7 + 188) = P((u16)adsrConvertTimeCents(P(mem<u32>(reinterpret_cast<u8*>(a2) + 4))));
        v8 = (s32)mem<u16>(a2 + (4)) >> 2;
        if ( v8 > 0x3FF )
          v8 = 1023;
        mem<u16>(mem<s32>(gc<u8>(0x805AC3D0)) + v7 + 192) = P(193 - (u8)mem<u8>(gc<u8>(0x803CF624) + 1 * (v8)));
      }
      else
      {
        mem<u32>(mem<s32>(gc<u8>(0x805AC3D0)) + v7 + 184) = P((u16)mem<u32>(a2));
        mem<u32>(mem<s32>(gc<u8>(0x805AC3D0)) + v7 + 188) = P((u16)mem<u32>(reinterpret_cast<u8*>(a2) + 4));
        mem<u16>(mem<s32>(gc<u8>(0x805AC3D0)) + v7 + 192) = P(mem<u16>(a2 + (4)));
      }
      mem<u32>(mem<s32>(gc<u8>(0x805AC3D0)) + v7 + 196) = P(mem<u16>(a2 + (5)));
    }
  }
  else
  {
    v5 = 248 * a1;
    mem<u8>(mem<s32>(gc<u8>(0x805AC3D0)) + 248 * a1 + 164) = 0;
    mem<u32>(mem<s32>(gc<u8>(0x805AC3D0)) + 248 * a1 + 184) = P(mem<u16>(a2));
    mem<u32>(mem<s32>(gc<u8>(0x805AC3D0)) + 248 * a1 + 188) = P(mem<u16>(a2 + (1)));
    v6 = 8 * mem<u16>(a2 + (2));
    if ( v6 > 0x7FFF )
      v6 = set_loword(P(v6), 0x7FFF);
    mem<u16>(mem<s32>(gc<u8>(0x805AC3D0)) + v5 + 192) = P(v6);
    mem<u32>(mem<s32>(gc<u8>(0x805AC3D0)) + v5 + 196) = P(mem<u16>(a2 + (3)));
  }
  result = mem<s32>(gc<u8>(0x805AC3D0)) + 248 * a1;
  mem<u32>(result + 36) |= 0x10u;
  return result;
}

// 8022716C hwSetVirtualSampleLoopBuffer
s32 hwSetVirtualSampleLoopBuffer(s32 a1, s32 a2, s32 a3) {
    s32 result = 0;

  mem<u32>(mem<s32>(gc<u8>(0x805AC3D0)) + 248 * a1 + 148) = P(a2);
  result = mem<s32>(gc<u8>(0x805AC3D0)) + 248 * a1;
  mem<u32>(result + 152) = P(a3);
  return result;
}

// 8022718C hwGetVirtualSampleState
s32 hwGetVirtualSampleState(s32 a1) {
  return mem<u8>(mem<s32>(gc<u8>(0x805AC3D0)) + 248 * a1 + 156);
}

// 802271A0 hwGetSampleType
s32 hwGetSampleType(s32 a1) {
  return mem<u8>(mem<s32>(gc<u8>(0x805AC3D0)) + 248 * a1 + 144);
}

// 802271B4 hwGetSampleID
s32 hwGetSampleID(s32 a1) {
  return mem<u16>(mem<s32>(gc<u8>(0x805AC3D0)) + 248 * a1 + 112);
}

// 802271C8 hwGetSampleExtraData
s32 hwGetSampleExtraData(s32 a1) {
  return mem<u32>(mem<s32>(gc<u8>(0x805AC3D0)) + 248 * a1 + 124);
}

// 802271DC hwSetStreamLoopPS
s32 hwSetStreamLoopPS(s32 a1, char a2) {
    s32 result = 0;

  result = mem<s32>(gc<u8>(0x805AC3D0)) + 248 * a1;
  mem<u8>(result + 160) = P(a2);
  return result;
}

// 802271F0 hwStart
s32 hwStart(s32 a1, u8 a2) {
  mem<u8>(mem<s32>(gc<u8>(0x805AC3D0)) + 248 * a1 + 218) = P(mem<u8>(gc<u8>(0x805AC400)));
  return salActivateVoice(mem<s32>(gc<u8>(0x805AC3D0)) + 248 * a1, a2);
}

// 8022722C hwKeyOff
s32 hwKeyOff(s32 a1) {
    s32 result = 0;

  result = mem<s32>(gc<u8>(0x805AC3D0)) + 248 * a1 + 4 * (u8)mem<u8>(gc<u8>(0x805AC400));
  mem<u32>(result + 36) |= 0x40u;
  return result;
}

// 80227254 hwSetPitch
s32 hwSetPitch(s32 a1, s32 a2) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 result = 0;

  v2 = mem<s32>(gc<u8>(0x805AC3D0)) + 248 * a1;
  if ( (u16)a2 >= 0x4000u )
    a2 = 0x3FFF;
  v3 = mem<u8>(v2 + 232);
  if ( v3 == 255 || (result = mem<u32>(v2 + ((4 * v3) & 0x3FC) + 56), result != ((16 * a2) & 0xFFFF0)) )
  {
    mem<u32>(v2 + 4 * (u8)mem<u8>(gc<u8>(0x805AC400)) + 56) = P((16 * a2) & 0xFFFF0);
    result = v2 + 4 * (u8)mem<u8>(gc<u8>(0x805AC400));
    mem<u32>(result + 36) |= 8u;
    mem<u8>(v2 + 232) = P(mem<u8>(gc<u8>(0x805AC400)));
  }
  return result;
}

// 802272CC hwSetSRCType
s32 hwSetSRCType(s32 a1, s32 a2) {
    s32 result = 0;

  result = mem<s32>(gc<u8>(0x805AC3D0)) + 248 * a1;
  mem<u16>(result + 204) = P(mem<s16>((char*)(gc<u8>(0x805ABB08)) + ((2 * a2) & 0x1FE)));
  mem<u32>(result + 36) |= 0x100u;
  return result;
}

// 802272F8 hwSetPolyPhaseFilter
s32 hwSetPolyPhaseFilter(s32 a1, s32 a2) {
    s32 result = 0;

  result = mem<s32>(gc<u8>(0x805AC3D0)) + 248 * a1;
  mem<u16>(result + 206) = P(mem<s16>((char*)(gc<u8>(0x805ABB10)) + ((2 * a2) & 0x1FE)));
  mem<u32>(result + 36) |= 0x80u;
  return result;
}

// 80227324 hwLowPassFrqToCoef
s32 hwLowPassFrqToCoef(u32 a1, u16* a2, u16* a3) {
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    s32 v10 = 0;
    s32 result = 0;

  v6 = sndCos((f32)((f32)(6.2831855f * (f32)((f64)(u32)(a1))) / 32000.0f));
  v7 = (f32)(2.0f - (f32)v6);
  if ( v7 <= 1.0f )
    v8 = -1.0f;
  else
    v8 = (f32)((f32)sndSqrt((f32)((f32)((f32)(2.0f - (f32)v6) * (f32)(2.0f - (f32)v6)) - 1.0f)) - (f32)v7);
  v9 = 1.0f;
  if ( v8 <= 1.0f )
  {
    v9 = -1.0f;
    if ( v8 >= -1.0f )
      v9 = v8;
  }
  v10 = (s32)(f32)(32768.0f * (f32)-v9);
  result = (s32)(f32)(32768.0f * (f32)(1.0f + (f32)v9));
  mem<u16>(a2) = P(result);
  mem<u16>(a3) = P(v10);
  return result;
}

// 8022741C hwSetFilter
s32 hwSetFilter(s32 a1, char a2, s16 a3, s16 a4) {
    s32 result = 0;
    s32 v5 = 0;

  result = mem<s32>(gc<u8>(0x805AC3D0)) + 248 * a1;
  if ( mem<u8>(result + 212) )
  {
    if ( a2 == 1 )
    {
      mem<u16>(result + 214) = P(a3);
      mem<u16>(result + 216) = P(a4);
      v5 = mem<u32>(result + 36) | 0x800;
    }
    else
    {
      mem<u8>(result + 212) = 0;
      v5 = mem<u32>(result + 36) | 0x400;
    }
    mem<u32>(result + 36) = P(v5);
  }
  else if ( a2 == 1 )
  {
    mem<u8>(result + 212) = 1;
    mem<u16>(result + 214) = P(a3);
    mem<u16>(result + 216) = P(a4);
    mem<u32>(result + 36) |= 0xC00u;
  }
  return result;
}

// 8022749C hwSetITDMode
s32 hwSetITDMode(s32 a1, char a2) {
    s32 result = 0;

  if ( a2 )
  {
    result = mem<s32>(gc<u8>(0x805AC3D0)) + 248 * a1;
    mem<u32>(result + 244) &= ~0x80000000;
  }
  else
  {
    mem<u32>(mem<s32>(gc<u8>(0x805AC3D0)) + 248 * a1 + 244) |= 0x80000000;
    mem<u16>(mem<s32>(gc<u8>(0x805AC3D0)) + 248 * a1 + 208) = 16;
    result = mem<s32>(gc<u8>(0x805AC3D0)) + 248 * a1;
    mem<u16>(result + 210) = 16;
  }
  return result;
}

// 802274F8 hwSetVolume
s32 hwSetVolume(s32 a1, char a2, u32 a3, u32 a4, f64 a5, f64 a6, f64 a7) {
    BeFrame frame_(80);  // original stack layout
    auto v19 = frame_.array<f32>(8);
    auto v21 = frame_.ref<s32>(52);
    auto v23 = frame_.ref<s32>(60);
    auto v25 = frame_.ref<s32>(68);
    s32 v8 = 0;
    s32 v9 = 0;
    s16 v10 = 0;
    s16 v11 = 0;
    s32 v12 = 0;
    s16 v13 = 0;
    s16 v14 = 0;
    s32 v15 = 0;
    s16 v16 = 0;
    s16 v17 = 0;
    s32 result = 0;

  v8 = mem<s32>(gc<u8>(0x805AC3D0)) + 248 * a1;
  if ( a5 >= 1.0f )
    a5 = 1.0f;
  if ( a6 >= 1.0f )
    a6 = 1.0f;
  if ( a7 >= 1.0f )
    a7 = 1.0f;
  salCalcVolume( a2, P(v19), a3, a4, P(mem<u32>(v8 + 244) >> 31), mem<u32>((u32)(P(gc<u8>(0x80597310))) + 4 * (47 * mem<u8>(v8 + 243) + 21)) == 1, a5, a6, a7);
  v9 = mem<u8>(v8 + 233);
  v21 = (s32)(f32)(32767.0f * v19[0]);
  v23 = (s32)(f32)(32767.0f * v19[1]);
  v25 = (s32)(f32)(32767.0f * v19[2]);
  v10 = v23;
  v11 = v25;
  if ( v9 == 255 || ((u64)(mem<u16>(v8 + 76)) << 32 | (u32)(mem<u16>(v8 + 78))) != ((u64)((u16)v21) << 32 | (u32)((u16)v23)) || mem<u16>(v8 + 80) != (u16)v25 )
  {
    mem<u16>(v8 + 76) = P(v21);
    mem<u16>(v8 + 78) = P(v10);
    mem<u16>(v8 + 80) = P(v11);
    mem<u32>(v8 + 36) |= 1u;
    mem<u8>(v8 + 233) = 0;
  }
  v12 = mem<u8>(v8 + 234);
  v25 = (s32)(f32)(32767.0f * v19[3]);
  v23 = (s32)(f32)(32767.0f * v19[4]);
  v21 = (s32)(f32)(32767.0f * v19[5]);
  v13 = v23;
  v14 = v21;
  if ( v12 == 255 || ((u64)(mem<u16>(v8 + 82)) << 32 | (u32)(mem<u16>(v8 + 84))) != ((u64)((u16)v25) << 32 | (u32)((u16)v23)) || mem<u16>(v8 + 86) != (u16)v21 )
  {
    mem<u16>(v8 + 82) = P(v25);
    mem<u16>(v8 + 84) = P(v13);
    mem<u16>(v8 + 86) = P(v14);
    mem<u32>(v8 + 36) |= 2u;
    mem<u8>(v8 + 234) = 0;
  }
  v15 = mem<u8>(v8 + 235);
  v25 = (s32)(f32)(32767.0f * v19[6]);
  v23 = (s32)(f32)(32767.0f * v19[7]);
  v21 = (s32)(f32)(32767.0f * v19[8]);
  v16 = v23;
  v17 = v21;
  if ( v15 == 255 || ((u64)(mem<u16>(v8 + 88)) << 32 | (u32)(mem<u16>(v8 + 90))) != ((u64)((u16)v25) << 32 | (u32)((u16)v23)) || (result = mem<u16>(v8 + 92), result != (u16)v21) )
  {
    mem<u16>(v8 + 88) = P(v25);
    mem<u16>(v8 + 90) = P(v16);
    mem<u16>(v8 + 92) = P(v17);
    result = mem<u32>(v8 + 36) | 4;
    mem<u32>(v8 + 36) = P(result);
    mem<u8>(v8 + 235) = 0;
  }
  if ( mem<s32>(v8 + 244) < 0 )
  {
    result = mem<u16>((char*)(gc<u8>(0x80274690)) + ((a3 >> 15) & 0x1FE));
    mem<u16>(v8 + 208) = P(result);
    mem<u16>(v8 + 210) = P(32 - result);
    mem<u32>(v8 + 36) |= 0x200u;
  }
  return result;
}

// 802277B8 hwSetAUXProcessingCallbacks
u32* hwSetAUXProcessingCallbacks(u8 a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    u32* result = nullptr;

  result = P((u32*)((char*)(gc<u8>(0x80597310)) + 188 * a1));
  mem<u32>(result + (43)) = P(a2);
  mem<u32>(result + (45)) = P(a3);
  mem<u32>(result + (44)) = P(a4);
  mem<u32>(result + (46)) = P(a5);
  return result;
}

// 802277E0 hwGetPos
s32 hwGetPos(s32 a1) {
    s32 v1 = 0;
    s32 v2 = 0;
    s32 v3 = 0;

  v1 = 248 * a1;
  v2 = mem<s32>(gc<u8>(0x805AC3D0)) + 248 * a1;
  if ( mem<u8>(v2 + 240) != 2 )
    return 0;
  v3 = mem<u8>(v2 + 144);
  if ( v3 == 3 )
    return mem<u32>(v2 + 32) - mem<u32>(v2 + 120);
  if ( mem<u8>(v2 + 144) >= 3u )
  {
    if ( v3 != 6 )
    {
      if ( mem<u8>(v2 + 144) >= 6u )
        return a1;
      goto LABEL_9;
    }
    return mem<u32>(mem<s32>(gc<u8>(0x805AC3D0)) + v1 + 32) - (mem<u32>(mem<s32>(gc<u8>(0x805AC3D0)) + v1 + 120) >> 1);
  }
  if ( mem<u8>(v2 + 144) >= 2u )
    return mem<u32>(mem<s32>(gc<u8>(0x805AC3D0)) + v1 + 32) - (mem<u32>(mem<s32>(gc<u8>(0x805AC3D0)) + v1 + 120) >> 1);
LABEL_9:
  a1 = 14 * ((u32)(mem<u32>(mem<s32>(gc<u8>(0x805AC3D0)) + v1 + 32) - 2 * mem<u32>(mem<s32>(gc<u8>(0x805AC3D0)) + v1 + 120)) >> 4);
  if ( (mem<u32>(mem<s32>(gc<u8>(0x805AC3D0)) + v1 + 32) & 0xFu) >= 2 )
    return (mem<u32>(mem<s32>(gc<u8>(0x805AC3D0)) + v1 + 32) & 0xF) + a1 - 2;
  return a1;
}

// 8022788C hwFlushStream
s32 hwFlushStream(s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6) {
    BeFrame frame_(48);  // original stack layout
    auto v17 = frame_.array<u32>(8);
    u32 v11 = 0;
    s32 StreamBufferAddress = 0;
    s32 v13 = 0;
    u32 v14 = 0;
    u32 v15 = 0;
    s32 result = 0;
  v11 = a2 & 0xFFFFFFE0;
  StreamBufferAddress = aramGetStreamBufferAddress(a4, P(v17));
  v13 = a3 + (a2 & 0x1F) + 31;
  v14 = P((void *)(a1 + (a2 & 0xFFFFFFE0)));
  v15 = v13 & 0xFFFFFFE0;
  DCStoreRange(P(v14), v13 & 0xFFFFFFE0);
  result = aramUploadData((s32)v14, StreamBufferAddress + v11, v15, 1u, a5, a6);
  return result;
}

// 8022791C hwInitStream
s32 hwInitStream(s32 a1) {
  return aramAllocateStreamBuffer(a1);
}

// 8022793C hwExitStream
s32 hwExitStream(s32 a1) {
  return aramFreeStreamBuffer(a1);
}

// 8022795C hwGetStreamPlayBuffer
s32 hwGetStreamPlayBuffer(s32 a1) {
  return aramGetStreamBufferAddress(a1, nullptr);
}

// 80227980 hwTransAddr
void hwTransAddr() {
  ;
}

// 80227984 hwFrq2Pitch
s32 hwFrq2Pitch(u32 a1) {
  return (u32)((f32)((f32)(4096.0f * (f32)((f64)(u32)(a1))) / (f32)((f64)(u32)((u32)mem<s32>(gc<u8>(0x80587BE8))))));
}

// 802279E0 hwInitSampleMem
s32 hwInitSampleMem(s32 a1, s32 a2) {
  return aramInit(a2);
}

// 80227A04 hwExitSampleMem
s32 hwExitSampleMem() {
    s32 result = 0;

  aramExit();
  return result;
}

// 80227A24 hwSaveSample
s32 hwSaveSample(s32 a1, s32* a2, s32 a3) {
    u32 v4 = 0;
    s32 v5 = 0;
    s32 result = 0;

  v4 = mem<u32>(mem<u32>(a1) + 4);
  v5 = v4 & 0xFFFFFF;
  if ( hibyte(v4) != 3 )
  {
    if ( hibyte(v4) < 3u )
    {
      if ( hibyte(v4) < 2u )
        goto LABEL_7;
LABEL_8:
      v5 *= 2;
      goto LABEL_9;
    }
    if ( hibyte(v4) == 6 )
      goto LABEL_8;
    if ( hibyte(v4) < 6u )
LABEL_7:
      v5 = (((u32)(v5 + 13 - ((613566757 * (u64)(u32)(v5 + 13)) >> 32)) >> 1) + ((613566757 * (u64)(u32)(v5 + 13)) >> 32)) & 0xFFFFFFF8;
  }
LABEL_9:
  result = aramStoreData(P((char*)mem<s32>(a2)), v5, P((u32*)a3));
  mem<s32>(a2) = P(result);
  return result;
}

// 80227ABC hwSetSaveSampleCallback
s32 hwSetSaveSampleCallback(s32 a1, s32 a2) {
  return aramSetUploadCallback(a1, a2);
}

// 80227ADC hwRemoveSample
s32 hwRemoveSample(s32 a1, s32 a2, s32 a3) {
    u32 v3 = 0;
    s32 v4 = 0;

  v3 = mem<u32>(a1 + 4);
  v4 = v3 & 0xFFFFFF;
  if ( hibyte(v3) != 3 )
  {
    if ( hibyte(v3) < 3u )
    {
      if ( hibyte(v3) < 2u )
        goto LABEL_7;
LABEL_8:
      v4 *= 2;
      return aramRemoveData(a2, v4, a3);
    }
    if ( hibyte(v3) == 6 )
      goto LABEL_8;
    if ( hibyte(v3) < 6u )
LABEL_7:
      v4 = (((u32)(v4 + 13 - ((613566757 * (u64)(u32)(v4 + 13)) >> 32)) >> 1) + ((613566757 * (u64)(u32)(v4 + 13)) >> 32)) & 0xFFFFFFF8;
  }
  return aramRemoveData(a2, v4, a3);
}

// 80227B64 hwSyncSampleMem
s32 hwSyncSampleMem() {
  return P(aramSyncTransferQueue());
}

// 80227B84 hwFrameDone
void hwFrameDone() {
  ;
}

// 80227B88 sndSetHooks
s32* sndSetHooks(s32* a1) {
  mem<s32>(gc<u8>(0x8059F9F0)) = P(mem<s32>(a1));
  mem<s32>(gc<u8>(0x8059F9F4)) = P(mem<s32>(gc<u8>(0x8059F9F0)));
  mem<s32>(gc<u8>(0x8059F9F8)) = P(mem<s32>(a1 + (1)));
  return a1;
}

// 80227BA4 hwDisableHRTF
void hwDisableHRTF() {
  mem<s32>(gc<u8>(0x805AC3C0)) = 0;
}

// 80227BB0 hwEnableCompressor
void hwEnableCompressor() {
  mem<s32>(gc<u8>(0x805AC3BC)) = 1;
}

// 80227BBC hwGetVirtualSampleID
s32 hwGetVirtualSampleID(s32 a1) {
    s32 v1 = 0;

  v1 = mem<s32>(gc<u8>(0x805AC3D0)) + 248 * a1;
  if ( mem<u8>(v1 + 240) )
    return mem<u32>(v1 + 236);
  else
    return -1;
}

// 80227BE4 hwVoiceInStartup
bool hwVoiceInStartup(s32 a1) {
  return mem<u8>(mem<s32>(gc<u8>(0x805AC3D0)) + 248 * a1 + 240) == 1;
}

// 80227C04 aramQueueCallback
s32 aramQueueCallback(s32 a1, s32 a2, s32 a3) {
    u8* v4 = nullptr;
    u32 v5 = 0;
    u8* v6 = nullptr;
    u32 v7 = 0;
    s32 result = 0;

  v4 = P(P(gc<u8>(0x8059FA00)));
  if ( mem<u32>(a1 + 12) == 1 )
    v4 = P(P(gc<u8>(0x8059FC84)));
  v5 = 0;
  v6 = P(v4);
  do
  {
    if ( (u8*)a1 == v6 )
    {
      v7 = mem<u32>(v6 + 4 * 8);
      if ( v7 )
        call_fn<void>(v7, at<u32>(v6, 36), a2, a3);
    }
    ++v5;
    v6 += 40;
  }
  while ( v5 < 0x10 );
  result = (u8)v4[641];
  v4[641] = result - 1;
  return result;
}

// 80227CA4 aramUploadData
s32 aramUploadData(s32 a1, s32 a2, s32 a3, u32 a4, s32 a5, s32 a6) {
    u32* v12 = nullptr;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 result = 0;
  if ( a4 )
    v12 = P(P(gc<u8>(0x8059FC84)));
  else
    v12 = P(P(gc<u8>(0x8059FA00)));
  while ( 1 )
  {
    v13 = OSDisableInterrupts();
    v14 = v13;
    if ( mem<u8>(reinterpret_cast<u8*>(v12) + 641) < 0x10u )
      break;
    OSRestoreInterrupts(v13);
  }
  mem<u32>(v12 + (10 * mem<u8>(reinterpret_cast<u8*>(v12) + 640) + 1)) = 42;
  mem<u32>(v12 + (10 * mem<u8>(reinterpret_cast<u8*>(v12) + 640) + 2)) = 0;
  mem<u32>(v12 + (10 * mem<u8>(reinterpret_cast<u8*>(v12) + 640) + 3)) = P((-a4 | a4) >> 31);
  mem<u32>(v12 + (10 * mem<u8>(reinterpret_cast<u8*>(v12) + 640) + 4)) = P(a1);
  mem<u32>(v12 + (10 * mem<u8>(reinterpret_cast<u8*>(v12) + 640) + 5)) = P(a2);
  mem<u32>(v12 + (10 * mem<u8>(reinterpret_cast<u8*>(v12) + 640) + 6)) = P(a3);
  mem<u32>(v12 + (10 * mem<u8>(reinterpret_cast<u8*>(v12) + 640) + 7)) = P(reinterpret_cast<u32>(&aramQueueCallback));
  mem<u32>(v12 + (10 * mem<u8>(reinterpret_cast<u8*>(v12) + 640) + 8)) = P(a5);
  mem<u32>(v12 + (10 * mem<u8>(reinterpret_cast<u8*>(v12) + 640) + 9)) = P(a6);
  ARQPostRequest( P((v12 + (10 * mem<u8>(reinterpret_cast<u8*>(v12) + 640)))), P(mem<u32>(v12 + (10 * mem<u8>(reinterpret_cast<u8*>(v12) + 640) + 1))), P(mem<u32>(v12 + (10 * mem<u8>(reinterpret_cast<u8*>(v12) + 640) + 2))), P(mem<u32>(v12 + (10 * mem<u8>(reinterpret_cast<u8*>(v12) + 640) + 3))), P(mem<u32>(v12 + (10 * mem<u8>(reinterpret_cast<u8*>(v12) + 640) + 4))), P(mem<u32>(v12 + (10 * mem<u8>(reinterpret_cast<u8*>(v12) + 640) + 5))), P(mem<u32>(v12 + (10 * mem<u8>(reinterpret_cast<u8*>(v12) + 640) + 6))), P((void *)mem<u32>(v12 + (10 * mem<u8>(reinterpret_cast<u8*>(v12) + 640) + 7))));
  ++mem<u8>(reinterpret_cast<u8*>(v12) + 641);
  mem<u8>(reinterpret_cast<u8*>(v12) + 640) = P(rol32( ((mem<u8>(reinterpret_cast<u8*>(v12) + 640) + 1) << 28) - (((u32)mem<u8>(reinterpret_cast<u8*>(v12) + 640) + 1) >> 31), 4) + (mem<u8>(reinterpret_cast<u8*>(v12) + 640) + 1 < 0));
  result = OSRestoreInterrupts(v14);
  return result;
}

// 80227E80 aramSyncTransferQueue
u8* aramSyncTransferQueue() {
    u8* result = nullptr;

  result = P(P(gc<u8>(0x8059FA00)));
  while ( mem<u8>(gc<u8>(0x8059FC81)) )
    ;
  return result;
}

// 80227E98 aramInit
s32 aramInit(s32 a1) {
    s32 v2 = 0;
    u16* v3 = nullptr;
    u16* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 result = 0;
  v2 = ARGetBaseAddress();
  v3 = P(salMallocPhysical(0x500u));
  v4 = P(v3);
  v5 = 16;
  do
  {
    mem<u16>(v4) = 0;
    mem<u16>(v4 + (1)) = 0;
    mem<u16>(v4 + (2)) = 0;
    mem<u16>(v4 + (3)) = 0;
    mem<u16>(v4 + (4)) = 0;
    mem<u16>(v4 + (5)) = 0;
    mem<u16>(v4 + (6)) = 0;
    mem<u16>(v4 + (7)) = 0;
    mem<u16>(v4 + (8)) = 0;
    mem<u16>(v4 + (9)) = 0;
    mem<u16>(v4 + (10)) = 0;
    mem<u16>(v4 + (11)) = 0;
    mem<u16>(v4 + (12)) = 0;
    mem<u16>(v4 + (13)) = 0;
    mem<u16>(v4 + (14)) = 0;
    mem<u16>(v4 + (15)) = 0;
    mem<u16>(v4 + (16)) = 0;
    mem<u16>(v4 + (17)) = 0;
    mem<u16>(v4 + (18)) = 0;
    mem<u16>(v4 + (19)) = 0;
    mem<u16>(v4 + (20)) = 0;
    mem<u16>(v4 + (21)) = 0;
    mem<u16>(v4 + (22)) = 0;
    mem<u16>(v4 + (23)) = 0;
    mem<u16>(v4 + (24)) = 0;
    mem<u16>(v4 + (25)) = 0;
    mem<u16>(v4 + (26)) = 0;
    mem<u16>(v4 + (27)) = 0;
    mem<u16>(v4 + (28)) = 0;
    mem<u16>(v4 + (29)) = 0;
    mem<u16>(v4 + (30)) = 0;
    mem<u16>(v4 + (31)) = 0;
    mem<u16>(v4 + (32)) = 0;
    mem<u16>(v4 + (33)) = 0;
    mem<u16>(v4 + (34)) = 0;
    mem<u16>(v4 + (35)) = 0;
    mem<u16>(v4 + (36)) = 0;
    mem<u16>(v4 + (37)) = 0;
    mem<u16>(v4 + (38)) = 0;
    mem<u16>(v4 + (39)) = 0;
    v4 += 40;
    --v5;
  }
  while ( v5 );
  DCFlushRange(P(v3), 0x500u);
  mem<u8>(gc<u8>(0x8059FC81)) = 0;
  mem<u8>(gc<u8>(0x8059FC80)) = 0;
  mem<u8>(gc<u8>(0x8059FF05)) = 0;
  mem<u8>(gc<u8>(0x8059FF04)) = 0;
  while ( 1 )
  {
    v6 = OSDisableInterrupts();
    v7 = v6;
    if ( (u8)mem<u8>(gc<u8>(0x8059FC81)) < 0x10u )
      break;
    OSRestoreInterrupts(v6);
  }
  mem<u32>((u32)(P(gc<u8>(0x8059FA00))) + 4 * (10 * (u8)mem<u8>(gc<u8>(0x8059FC80)) + 1)) = 42;
  mem<u32>((u32)(P(gc<u8>(0x8059FA00))) + 4 * (10 * (u8)mem<u8>(gc<u8>(0x8059FC80)) + 2)) = 0;
  mem<u32>((u32)(P(gc<u8>(0x8059FA00))) + 4 * (10 * (u8)mem<u8>(gc<u8>(0x8059FC80)) + 3)) = 0;
  mem<u32>((u32)(P(gc<u8>(0x8059FA00))) + 4 * (10 * (u8)mem<u8>(gc<u8>(0x8059FC80)) + 4)) = v3;
  mem<u32>((u32)(P(gc<u8>(0x8059FA00))) + 4 * (10 * (u8)mem<u8>(gc<u8>(0x8059FC80)) + 5)) = v2;
  mem<u32>((u32)(P(gc<u8>(0x8059FA00))) + 4 * (10 * (u8)mem<u8>(gc<u8>(0x8059FC80)) + 6)) = 1280;
  mem<u32>((u32)(P(gc<u8>(0x8059FA00))) + 4 * (10 * (u8)mem<u8>(gc<u8>(0x8059FC80)) + 7)) = reinterpret_cast<u32>(&aramQueueCallback);
  mem<u32>((u32)(P(gc<u8>(0x8059FA00))) + 4 * (10 * (u8)mem<u8>(gc<u8>(0x8059FC80)) + 8)) = 0;
  mem<u32>((u32)(P(gc<u8>(0x8059FA00))) + 4 * (10 * (u8)mem<u8>(gc<u8>(0x8059FC80)) + 9)) = 0;
  ARQPostRequest( P((char*)(gc<u8>(0x8059FA00)) + 40 * (u8)mem<u8>(gc<u8>(0x8059FC80))), mem<u32>((u32)(P(gc<u8>(0x8059FA00))) + 4 * (10 * (u8)mem<u8>(gc<u8>(0x8059FC80)) + 1)), mem<u32>((u32)(P(gc<u8>(0x8059FA00))) + 4 * (10 * (u8)mem<u8>(gc<u8>(0x8059FC80)) + 2)), mem<u32>((u32)(P(gc<u8>(0x8059FA00))) + 4 * (10 * (u8)mem<u8>(gc<u8>(0x8059FC80)) + 3)), mem<u32>((u32)(P(gc<u8>(0x8059FA00))) + 4 * (10 * (u8)mem<u8>(gc<u8>(0x8059FC80)) + 4)), mem<u32>((u32)(P(gc<u8>(0x8059FA00))) + 4 * (10 * (u8)mem<u8>(gc<u8>(0x8059FC80)) + 5)), mem<u32>((u32)(P(gc<u8>(0x8059FA00))) + 4 * (10 * (u8)mem<u8>(gc<u8>(0x8059FC80)) + 6)), P(mem<u32>((u32)(P(gc<u8>(0x8059FA00))) + 4 * (10 * (u8)mem<u8>(gc<u8>(0x8059FC80)) + 7))));
  ++mem<u8>(gc<u8>(0x8059FC81));
  mem<u8>(gc<u8>(0x8059FC80)) = P(rol32( (((u8)mem<u8>(gc<u8>(0x8059FC80)) + 1) << 28) - (((u32)(u8)mem<u8>(gc<u8>(0x8059FC80)) + 1) >> 31), 4) + ((u8)mem<u8>(gc<u8>(0x8059FC80)) + 1 < 0));
  OSRestoreInterrupts(v7);
  while ( mem<u8>(gc<u8>(0x8059FC81)) )
    ;
  salFree(P(v3));
  mem<s32>(gc<u8>(0x805AC420)) = P(v2 + a1);
  if ( v2 + a1 > (u32)ARGetSize() )
    mem<s32>(gc<u8>(0x805AC420)) = P(ARGetSize());
  mem<s32>(gc<u8>(0x805AC418)) = 0;
  result = (s32)InitStreamBuffers();
  return result;
}

// 8022817C aramExit
void aramExit() {
  ;
}

// 80228180 aramGetZeroBuffer
s32 aramGetZeroBuffer() {
  return ARGetBaseAddress();
}

// 802281A0 aramGetFirstUserAddress
s32 aramGetFirstUserAddress() {
  return ARGetBaseAddress() + 1280;
}

// 802281C4 aramGetUserBytes
s32 aramGetUserBytes(s32 a1) {
  return a1 - 1280;
}

// 802281CC aramSetUploadCallback
u32 aramSetUploadCallback(u32 a1, s32 a2) {
    u32 v2 = 0;
    u32 v3 = 0;
    u32 v4 = 0;

  v2 = a1;
  if ( a1 )
  {
    v3 = (a2 + 31) & 0xFFFFFFE0;
    a1 = ARQGetChunkSize();
    v4 = v3;
    if ( v3 < a1 )
      v4 = a1;
    mem<s32>(gc<u8>(0x805AC414)) = P(v4);
  }
  mem<s32>(gc<u8>(0x805AC418)) = P(v2);
  return a1;
}

// 80228224 aramStoreData
s32 aramStoreData(char* a1, s32 a2, u32* a3) {
    u32 v5 = 0;
    s32 result = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    u32 v11 = 0;
    u8* v12 = nullptr;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
  v5 = (a2 + 31) & 0xFFFFFFE0;
  if ( mem<u32>(a3) == ARGetBaseAddress() + 1280 )
  {
    if ( mem<u32>(a3 + (2)) + v5 > mem<s32>(gc<u8>(0x805AC41C)) )
    {
      result = 0;
      goto LABEL_21;
    }
  }
  else if ( mem<u32>(a3 + (2)) + v5 > mem<u32>(a3 + (1)) )
  {
    result = 0;
    goto LABEL_21;
  }
  v7 = mem<u32>(a3 + (2));
  if ( mem<s32>(gc<u8>(0x805AC418)) )
  {
    while ( v5 )
    {
      while ( mem<u8>(gc<u8>(0x8059FC81)) )
        ;
      v11 = v5;
      if ( v5 >= mem<s32>(gc<u8>(0x805AC414)) )
        v11 = mem<s32>(gc<u8>(0x805AC414));
      v12 = P((void *)call_fn<s32>(mem<u32>(gc<u8>(0x805AC418)), a1, v11));
      DCFlushRange(P(v12), v11);
      v13 = mem<u32>(a3 + (2));
      while ( 1 )
      {
        v14 = OSDisableInterrupts();
        v15 = v14;
        if ( (u8)mem<u8>(gc<u8>(0x8059FC81)) < 0x10u )
          break;
        OSRestoreInterrupts(v14);
      }
      mem<u32>((u32)(P(gc<u8>(0x8059FA00))) + 4 * (10 * (u8)mem<u8>(gc<u8>(0x8059FC80)) + 1)) = 42;
      mem<u32>((u32)(P(gc<u8>(0x8059FA00))) + 4 * (10 * (u8)mem<u8>(gc<u8>(0x8059FC80)) + 2)) = 0;
      mem<u32>((u32)(P(gc<u8>(0x8059FA00))) + 4 * (10 * (u8)mem<u8>(gc<u8>(0x8059FC80)) + 3)) = 0;
      mem<u32>((u32)(P(gc<u8>(0x8059FA00))) + 4 * (10 * (u8)mem<u8>(gc<u8>(0x8059FC80)) + 4)) = v12;
      mem<u32>((u32)(P(gc<u8>(0x8059FA00))) + 4 * (10 * (u8)mem<u8>(gc<u8>(0x8059FC80)) + 5)) = v13;
      mem<u32>((u32)(P(gc<u8>(0x8059FA00))) + 4 * (10 * (u8)mem<u8>(gc<u8>(0x8059FC80)) + 6)) = v11;
      mem<u32>((u32)(P(gc<u8>(0x8059FA00))) + 4 * (10 * (u8)mem<u8>(gc<u8>(0x8059FC80)) + 7)) = reinterpret_cast<u32>(&aramQueueCallback);
      mem<u32>((u32)(P(gc<u8>(0x8059FA00))) + 4 * (10 * (u8)mem<u8>(gc<u8>(0x8059FC80)) + 8)) = 0;
      mem<u32>((u32)(P(gc<u8>(0x8059FA00))) + 4 * (10 * (u8)mem<u8>(gc<u8>(0x8059FC80)) + 9)) = 0;
      ARQPostRequest( P((char*)(gc<u8>(0x8059FA00)) + 40 * (u8)mem<u8>(gc<u8>(0x8059FC80))), mem<u32>((u32)(P(gc<u8>(0x8059FA00))) + 4 * (10 * (u8)mem<u8>(gc<u8>(0x8059FC80)) + 1)), mem<u32>((u32)(P(gc<u8>(0x8059FA00))) + 4 * (10 * (u8)mem<u8>(gc<u8>(0x8059FC80)) + 2)), mem<u32>((u32)(P(gc<u8>(0x8059FA00))) + 4 * (10 * (u8)mem<u8>(gc<u8>(0x8059FC80)) + 3)), mem<u32>((u32)(P(gc<u8>(0x8059FA00))) + 4 * (10 * (u8)mem<u8>(gc<u8>(0x8059FC80)) + 4)), mem<u32>((u32)(P(gc<u8>(0x8059FA00))) + 4 * (10 * (u8)mem<u8>(gc<u8>(0x8059FC80)) + 5)), mem<u32>((u32)(P(gc<u8>(0x8059FA00))) + 4 * (10 * (u8)mem<u8>(gc<u8>(0x8059FC80)) + 6)), P(mem<u32>((u32)(P(gc<u8>(0x8059FA00))) + 4 * (10 * (u8)mem<u8>(gc<u8>(0x8059FC80)) + 7))));
      ++mem<u8>(gc<u8>(0x8059FC81));
      mem<u8>(gc<u8>(0x8059FC80)) = P(rol32( (((u8)mem<u8>(gc<u8>(0x8059FC80)) + 1) << 28) - (((u32)(u8)mem<u8>(gc<u8>(0x8059FC80)) + 1) >> 31), 4) + ((u8)mem<u8>(gc<u8>(0x8059FC80)) + 1 < 0));
      OSRestoreInterrupts(v15);
      v5 -= v11;
      a1 += v11;
      mem<u32>(a3 + (2)) += v11;
    }
    result = v7;
  }
  else
  {
    DCFlushRange(P(a1), v5);
    v8 = mem<u32>(a3 + (2));
    while ( 1 )
    {
      v9 = OSDisableInterrupts();
      v10 = v9;
      if ( (u8)mem<u8>(gc<u8>(0x8059FC81)) < 0x10u )
        break;
      OSRestoreInterrupts(v9);
    }
    mem<u32>((u32)(P(gc<u8>(0x8059FA00))) + 4 * (10 * (u8)mem<u8>(gc<u8>(0x8059FC80)) + 1)) = 42;
    mem<u32>((u32)(P(gc<u8>(0x8059FA00))) + 4 * (10 * (u8)mem<u8>(gc<u8>(0x8059FC80)) + 2)) = 0;
    mem<u32>((u32)(P(gc<u8>(0x8059FA00))) + 4 * (10 * (u8)mem<u8>(gc<u8>(0x8059FC80)) + 3)) = 0;
    mem<u32>((u32)(P(gc<u8>(0x8059FA00))) + 4 * (10 * (u8)mem<u8>(gc<u8>(0x8059FC80)) + 4)) = a1;
    mem<u32>((u32)(P(gc<u8>(0x8059FA00))) + 4 * (10 * (u8)mem<u8>(gc<u8>(0x8059FC80)) + 5)) = v8;
    mem<u32>((u32)(P(gc<u8>(0x8059FA00))) + 4 * (10 * (u8)mem<u8>(gc<u8>(0x8059FC80)) + 6)) = v5;
    mem<u32>((u32)(P(gc<u8>(0x8059FA00))) + 4 * (10 * (u8)mem<u8>(gc<u8>(0x8059FC80)) + 7)) = reinterpret_cast<u32>(&aramQueueCallback);
    mem<u32>((u32)(P(gc<u8>(0x8059FA00))) + 4 * (10 * (u8)mem<u8>(gc<u8>(0x8059FC80)) + 8)) = 0;
    mem<u32>((u32)(P(gc<u8>(0x8059FA00))) + 4 * (10 * (u8)mem<u8>(gc<u8>(0x8059FC80)) + 9)) = 0;
    ARQPostRequest( P((char*)(gc<u8>(0x8059FA00)) + 40 * (u8)mem<u8>(gc<u8>(0x8059FC80))), mem<u32>((u32)(P(gc<u8>(0x8059FA00))) + 4 * (10 * (u8)mem<u8>(gc<u8>(0x8059FC80)) + 1)), mem<u32>((u32)(P(gc<u8>(0x8059FA00))) + 4 * (10 * (u8)mem<u8>(gc<u8>(0x8059FC80)) + 2)), mem<u32>((u32)(P(gc<u8>(0x8059FA00))) + 4 * (10 * (u8)mem<u8>(gc<u8>(0x8059FC80)) + 3)), mem<u32>((u32)(P(gc<u8>(0x8059FA00))) + 4 * (10 * (u8)mem<u8>(gc<u8>(0x8059FC80)) + 4)), mem<u32>((u32)(P(gc<u8>(0x8059FA00))) + 4 * (10 * (u8)mem<u8>(gc<u8>(0x8059FC80)) + 5)), mem<u32>((u32)(P(gc<u8>(0x8059FA00))) + 4 * (10 * (u8)mem<u8>(gc<u8>(0x8059FC80)) + 6)), P(mem<u32>((u32)(P(gc<u8>(0x8059FA00))) + 4 * (10 * (u8)mem<u8>(gc<u8>(0x8059FC80)) + 7))));
    ++mem<u8>(gc<u8>(0x8059FC81));
    mem<u8>(gc<u8>(0x8059FC80)) = P(rol32( (((u8)mem<u8>(gc<u8>(0x8059FC80)) + 1) << 28) - (((u32)(u8)mem<u8>(gc<u8>(0x8059FC80)) + 1) >> 31), 4) + ((u8)mem<u8>(gc<u8>(0x8059FC80)) + 1 < 0));
    OSRestoreInterrupts(v10);
    result = v7;
    mem<u32>(a3 + (2)) += v5;
  }
LABEL_21:
  return result;
}

// 80228648 aramRemoveData
u32 aramRemoveData(s32 a1, s32 a2, s32 a3) {
    u32 result = 0;

  result = (a2 + 31) & 0xFFFFFFE0;
  mem<u32>(a3 + 8) -= result;
  return result;
}

// 80228660 InitStreamBuffers
char* InitStreamBuffers() {
    u32* v0 = nullptr;
    u32 v1 = 0;
    s32 v2 = 0;
    char* v3 = nullptr;
    u32 v4 = 0;
    s32 v5 = 0;
    char* result = nullptr;

  mem<s32>(gc<u8>(0x805AC410)) = 0;
  v0 = P(P(gc<u8>(0x8059FF18)));
  v1 = 1;
  mem<s32>(gc<u8>(0x805AC40C)) = 0;
  mem<s32>(gc<u8>(0x805AC408)) = P((s32)(gc<u8>(0x8059FF08)));
  v2 = 7;
  do
  {
    mem<u32>(v0 - (4)) = P(v0);
    mem<u32>(v0) = P(v0 + 4);
    mem<u32>(v0 + (4)) = P(v0 + 8);
    v1 += 8;
    mem<u32>(v0 + (8)) = P(v0 + 12);
    mem<u32>(v0 + (12)) = P(v0 + 16);
    mem<u32>(v0 + (16)) = P(v0 + 20);
    mem<u32>(v0 + (20)) = P(v0 + 24);
    mem<u32>(v0 + (24)) = P(v0 + 28);
    v0 += 32;
    --v2;
  }
  while ( v2 );
  v3 = P((char*)(gc<u8>(0x8059FF08)) + 16 * v1);
  v4 = 64 - v1;
  if ( v1 < 0x40 )
  {
    do
    {
      mem<u32>((u32)(v3) - 4 * (4)) = v3;
      v3 += 16;
      ++v1;
      --v4;
    }
    while ( v4 );
  }
  v5 = mem<s32>(gc<u8>(0x805AC420));
  result = P((char*)(gc<u8>(0x8059FF08)) + 16 * v1);
  mem<u32>((u32)(result) - 4 * (4)) = 0;
  mem<s32>(gc<u8>(0x805AC41C)) = P(v5);
  return result;
}

// 80228724 aramAllocateStreamBuffer
s32 aramAllocateStreamBuffer(s32 a1) {
    char* v1 = nullptr;
    u32 v2 = 0;
    char* v3 = nullptr;
    u32 v4 = 0;
    char* i = nullptr;
    u32 v6 = 0;

  v1 = nullptr;
  v2 = -1;
  v3 = nullptr;
  v4 = (a1 + 31) & 0xFFFFFFE0;
  for ( i = (char*)mem<s32>(gc<u8>(0x805AC40C)); i; i = mem<u32>(i) )
  {
    v6 = mem<u32>(reinterpret_cast<u8*>(i) + 12);
    if ( v6 == v4 )
    {
      v3 = P(i);
      break;
    }
    if ( v6 > v4 && v2 > v6 )
    {
      v3 = P(i);
      v2 = mem<u32>(reinterpret_cast<u8*>(i) + 12);
    }
    v1 = P(i);
  }
  if ( v3 )
  {
    if ( v1 )
      mem<u32>(v1) = mem<u32>(v3);
    else
      mem<s32>(gc<u8>(0x805AC40C)) = P(mem<u32>(v3));
    mem<u32>(reinterpret_cast<u8*>(v3) + 8) = P(v4);
    mem<u32>(v3) = mem<s32>(gc<u8>(0x805AC410));
    mem<s32>(gc<u8>(0x805AC410)) = P((s32)v3);
  }
  else if ( mem<s32>(gc<u8>(0x805AC408)) && mem<s32>(gc<u8>(0x805AC41C)) - v4 >= dataARAMDefaultGetInfo()[2] )
  {
    v3 = P((char*)mem<s32>(gc<u8>(0x805AC408)));
    mem<s32>(gc<u8>(0x805AC408)) = P(mem<u32>(mem<s32>(gc<u8>(0x805AC408))));
    mem<u32>(reinterpret_cast<u8*>(v3) + 12) = P(v4);
    mem<u32>(reinterpret_cast<u8*>(v3) + 8) = P(v4);
    mem<s32>(gc<u8>(0x805AC41C)) -= v4;
    mem<u32>(reinterpret_cast<u8*>(v3) + 4) = P(mem<s32>(gc<u8>(0x805AC41C)));
    mem<u32>(v3) = mem<s32>(gc<u8>(0x805AC410));
    mem<s32>(gc<u8>(0x805AC410)) = P((s32)v3);
  }
  if ( v3 )
    return (u8)((v3 - (char*)(gc<u8>(0x8059FF08))) / 16);
  else
    return 255;
}

// 8022885C aramGetStreamBufferAddress
s32 aramGetStreamBufferAddress(s32 a1, u32* a2) {
  if ( a2 )
    mem<u32>(a2) = P(mem<u32>((char*)(gc<u8>(0x8059FF08)) + ((16 * a1) & 0xFF0) + 8));
  return mem<u32>((char*)(gc<u8>(0x8059FF08)) + ((16 * a1) & 0xFF0) + 4);
}

// 80228894 aramFreeStreamBuffer
s32 aramFreeStreamBuffer(s32 a1) {
    u32* v1 = nullptr;
    u32* v2 = nullptr;
    u32* v3 = nullptr;
    s32 result = 0;
    u32 v5 = 0;
    u32* v6 = nullptr;
    s32* i = nullptr;
    s32 v8 = 0;

  v1 = P((u32*)mem<s32>(gc<u8>(0x805AC410)));
  v2 = nullptr;
  v3 = P((u32*)((char*)(gc<u8>(0x8059FF08)) + ((16 * a1) & 0xFF0)));
  while ( v1 )
  {
    if ( v1 == v3 )
    {
      if ( v2 )
        mem<u32>(v2) = P(mem<u32>(v3));
      else
        mem<s32>(gc<u8>(0x805AC410)) = P(mem<u32>(v3));
      break;
    }
    v2 = P(v1);
    v1 = P((u32*)mem<u32>(v1));
  }
  result = mem<u32>(v3 + (1));
  if ( result == mem<s32>(gc<u8>(0x805AC41C)) )
  {
    v5 = -1;
    v6 = P((u32*)mem<s32>(gc<u8>(0x805AC410)));
    mem<u32>(v3) = P(mem<s32>(gc<u8>(0x805AC408)));
    mem<s32>(gc<u8>(0x805AC408)) = P((s32)v3);
    while ( v6 )
    {
      if ( mem<u32>(v6 + (1)) <= v5 )
        v5 = mem<u32>(v6 + (1));
      v6 = P((u32*)mem<u32>(v6));
    }
    for ( i = (s32*)mem<s32>(gc<u8>(0x805AC40C)); i; i = (s32*)v8 )
    {
      v8 = mem<s32>(i);
      if ( mem<s32>(i + (1)) < v5 )
      {
        mem<s32>(gc<u8>(0x805AC40C)) = P(mem<s32>(i));
        mem<s32>(i) = P(mem<s32>(gc<u8>(0x805AC408)));
        mem<s32>(gc<u8>(0x805AC408)) = P((s32)i);
      }
    }
    result = mem<s32>(gc<u8>(0x805AC420));
    if ( v5 != -1 )
      result = v5;
    mem<s32>(gc<u8>(0x805AC41C)) = P(result);
  }
  else
  {
    mem<u32>(v3) = P(mem<s32>(gc<u8>(0x805AC40C)));
    mem<s32>(gc<u8>(0x805AC40C)) = P((s32)v3);
  }
  return result;
}

// 80228DFC hwInitIrq
s32 hwInitIrq() {
    s32 result = 0;

  result = OSDisableInterrupts();
  mem<s32>(gc<u8>(0x805AC428)) = P(result);
  mem<s16>(gc<u8>(0x805AC42C)) = 1;
  return result;
}

// 80228E28 hwExitIrq
void hwExitIrq() {
  ;
}

// 80228E2C hwEnableIrq
s32 hwEnableIrq() {
    s32 result = 0;

  result = (u16)mem<s16>(gc<u8>(0x805AC42C)) - 1;
  if ( --mem<s16>(gc<u8>(0x805AC42C)) == 0 )
    return OSRestoreInterrupts(mem<s32>(gc<u8>(0x805AC428)));
  return result;
}

// 80228E64 hwDisableIrq
s32 hwDisableIrq() {
    s32 result = 0;

  result = (u16)mem<s16>(gc<u8>(0x805AC42C)) + 1;
  if ( mem<s16>(gc<u8>(0x805AC42C))++ == 0 )
  {
    result = OSDisableInterrupts();
    mem<s32>(gc<u8>(0x805AC428)) = P(result);
  }
  return result;
}

// 80228E9C hwIRQEnterCritical
s32 hwIRQEnterCritical() {
  return OSDisableInterrupts();
}

// 80228EBC hwIRQLeaveCritical
s32 hwIRQLeaveCritical() {
  return OSEnableInterrupts();
}

// 80228EDC salMalloc
u8* salMalloc(u32 size) {
  return P(call_fn<s32>(mem<u32>(gc<u8>(0x8059F9F0)), size));
}

// 80228F08 salMallocPhysical
u8* salMallocPhysical(u32 size) {
  return P(call_fn<s32>(mem<u32>(gc<u8>(0x8059F9F4)), size));
}

// 80228F38 salFree
void salFree(u8* ptr) {
  call_fn<s32>(mem<u32>(gc<u8>(0x8059F9F8)), ptr);
}

// 80228F68 sndAuxCallbackReverbSTD
s32 sndAuxCallbackReverbSTD(s32 a1, u32* a2, s32 a3) {
  if ( !(u8)a1 && !mem<u8>(a3 + 316) )
    return P(ReverbSTDCallback(P((s32*)mem<u32>(a2)), P(mem<u32>(a2 + (1))), P(mem<u32>(a2 + (2))), a3));
  return a1;
}

// 80228FC4 sndAuxCallbackPrepareReverbSTD
s32 sndAuxCallbackPrepareReverbSTD(s32 a1) {
  mem<u8>(a1 + 316) = 0;
  return ReverbSTDCreate( a1, mem<f32>(a1 + 320), mem<f32>(a1 + 328), mem<f32>(a1 + 324), mem<f32>(a1 + 332), mem<f32>(a1 + 336));
}

// 80229000 ReverbSTDCreate
s32 ReverbSTDCreate(s32 a1, f64 a2, f64 a3, f64 a4, f64 a5, f64 a6) {
    f64 v14 = 0;
    f64 v20 = 0;
    s32 result = 0;
    f64 v22 = 0;
    f64 v23 = 0;
    s32 i = 0;
    s32 v26 = 0;
    s32 j = 0;
    s32 v28 = 0;
    s32 v29 = 0;
    s32 v30 = 0;
    s32 v31 = 0;
    s32 k = 0;
    u32* v33 = nullptr;
    s32 v34 = 0;
    s32 v35 = 0;
    s32 v36 = 0;
    f64 v37 = 0;
    bool v38 = 0;
    s32 v39 = 0;
    s32 v40 = 0;
  v14 = 0.0f;
  if ( a2 >= 0.0f && (v20 = 1.0f, a2 <= 1.0f) && a3 >= 0.01f && a3 <= 10.0f && a4 >= v14 && a4 <= v20 && a5 >= v14 && a5 <= v20 && a6 >= v14 && a6 <= 0.1f )
  {
    gc_memset(a1, 0, 0x13Cu);
    v22 = 0.0f;
    v23 = (f32)(32000.0f * (f32)a3);
    for ( i = 0; (u8)i < 3u; ++i )
    {
      v26 = (2 * i) & 0x1FE;
      for ( j = 0; (u8)j < 2u; ++j )
      {
        v28 = (4 * j) & 0x3FC;
        v29 = (u8)j + v26;
        v30 = mem<s32>((char*)(gc<u8>(0x803D4020)) + v28) + 2;
        v31 = a1 + 20 * v29;
        mem<u32>(v31 + 128) = P(4 * v30);
        mem<u32>(v31 + 132) = P(salMalloc(4 * v30));
        gc_memset(P(mem<u32>(v31 + 132)), 0, 4 * v30);
        mem<f32>(v31 + 136) = v22;
        for ( mem<u32>(v31 + 124) = mem<u32>(v31 + 120) - 4 * (v30 >> 1); mem<s32>(v31 + 124) < 0; mem<u32>(v31 + 124) += mem<u32>(v31 + 128) )
        {
          ;
        }
        mem<u32>(v31 + 120) = 0;
        mem<u32>(v31 + 124) = 0;
        for ( mem<u32>(v31 + 124) = mem<u32>(v31 + 120) - 4 * mem<s32>((char*)(gc<u8>(0x803D4020)) + v28); mem<s32>(v31 + 124) < 0; mem<u32>(v31 + 124) += mem<u32>(v31 + 128) )
        {
          ;
        }
        mem<f32>(a1 + 4 * v29 + 244) = pow( 10.0, (f32)((f32)((f64)(s32)((-3 * mem<s32>((char*)(gc<u8>(0x803D4020)) + v28)))) / (f32)v23));
      }
      for ( k = 0; (u8)k < 2u; ++k )
      {
        v33 = P((u32*)((char*)(gc<u8>(0x803D4028)) + ((4 * k) & 0x3FC)));
        v34 = mem<u32>(v33) + 2;
        v35 = a1 + 20 * ((u8)k + v26);
        mem<u32>(v35 + 8) = P(4 * v34);
        mem<u32>(v35 + 12) = P(salMalloc(4 * v34));
        gc_memset(P(mem<u32>(v35 + 12)), 0, 4 * v34);
        mem<f32>(v35 + 16) = v22;
        for ( mem<u32>(v35 + 4) = mem<u32>(v35) - 4 * (v34 >> 1); mem<s32>(v35 + 4) < 0; mem<u32>(v35 + 4) += mem<u32>(v35 + 8) )
        {
          ;
        }
        mem<u32>(v35) = 0;
        mem<u32>(v35 + 4) = 0;
        for ( mem<u32>(v35 + 4) = mem<u32>(v35) - 4 * mem<u32>(v33); mem<s32>(v35 + 4) < 0; mem<u32>(v35 + 4) += mem<u32>(v35 + 8) )
        {
          ;
        }
      }
      v36 = (4 * i) & 0x3FC;
      mem<f32>(a1 + v36 + 268) = v22;
    }
    mem<f32>(a1 + 240) = a2;
    v37 = 0.05f;
    mem<f32>(a1 + 280) = a4;
    mem<f32>(a1 + 284) = a5;
    if ( mem<f32>(a1 + 284) < v37 )
      mem<f32>(a1 + 284) = v37;
    v38 = 0.0f == a6;
    mem<f32>(a1 + 284) = 1.0f - (f32)(0.05f + (f32)(0.8f * mem<f32>(a1 + 284)));
    if ( v38 )
    {
      mem<u32>(a1 + 288) = 0;
      mem<u32>(a1 + 304) = 0;
      mem<u32>(a1 + 292) = 0;
      mem<u32>(a1 + 308) = 0;
      mem<u32>(a1 + 296) = 0;
      mem<u32>(a1 + 312) = 0;
      mem<u32>(a1 + 300) = 0;
    }
    else
    {
      v39 = 0;
      mem<u32>(a1 + 288) = P((s32)(f32)(32000.0f * (f32)a6));
      while ( (u8)v39 < 3u )
      {
        v40 = a1 + ((4 * v39) & 0x3FC);
        mem<u32>(v40 + 292) = P(salMalloc(4 * mem<u32>(a1 + 288)));
        gc_memset(P(mem<u32>(v40 + 292)), 0, 4 * mem<u32>(a1 + 288));
        ++v39;
        mem<u32>(v40 + 304) = P(mem<u32>(v40 + 292));
      }
    }
    result = 1;
  }
  else
  {
    result = 0;
  }
  return result;
}

// 80229428 HandleReverb
s32* HandleReverb(s32* a1, s32 a2) {
    f64 v2 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    s32 v12 = 0;
    f64 v13 = 0;
    f32* v14 = nullptr;
    f32* v15 = nullptr;
    s32 v16 = 0;
    f32* v17 = nullptr;
    s32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    f64 v24 = 0;
    f64 v25 = 0;
    s32 v26 = 0;
    s32 v27 = 0;
    s32 v28 = 0;
    s32 v29 = 0;
    s32 v30 = 0;
    s32 v31 = 0;
    s32 v32 = 0;
    s32 v33 = 0;
    f64 v34 = 0;
    f64 v35 = 0;
    s32 v36 = 0;
    s32 v37 = 0;
    s32 v38 = 0;
    s32 v39 = 0;
    f64 v40 = 0;
    s32 v41 = 0;
    f64 v42 = 0;
    s32 v43 = 0;
    f64 v44 = 0;
    u32 v45 = 0;
    f64 v46 = 0;
    f64 v47 = 0;
    s32 v48 = 0;
    f64 v49 = 0;
    s32 v50 = 0;
    s32 v51 = 0;
    f64 v52 = 0;
    s32 v53 = 0;
    s32 v54 = 0;
    f64 v55 = 0;
    f64 v56 = 0;
    f64 v57 = 0;
    s32 v58 = 0;
    f64 v59 = 0;
    s32 v60 = 0;
    f64 v61 = 0;
    s32 v62 = 0;
    f64 v63 = 0;
    f64 v64 = 0;
    s32 v65 = 0;
    s32 v66 = 0;
    s32 v67 = 0;
    s32 v68 = 0;
    s32 v69 = 0;
    f64 v70 = 0;

  v2 = 0.3f;
  v4 = mem<f32>(a2 + 240);
  v5 = mem<f32>(a2 + 284);
  v6 = (f32)(mem<f32>(a2 + 280) * 0.6f);
  v7 = (f32)(0.6f - (f32)(mem<f32>(a2 + 280) * 0.6f));
  v8 = 0;
  do
  {
    v9 = 8 * v8 + a2;
    v10 = mem<f32>(v9 + 244);
    v11 = mem<f32>(v9 + 248);
    v12 = 4 * v8 + a2;
    v13 = mem<f32>(v12 + 268);
    v14 = P(mem<u32>(v12 + 292));
    v15 = P(mem<u32>(v12 + 304));
    v16 = mem<u32>(a2 + 288);
    v17 = P((v14 + (v16 - 1)));
    v18 = a2 + 120 + 40 * v8;
    v19 = a2 + 40 * v8;
    v20 = mem<u32>(v18);
    v21 = mem<u32>(v18 + 4);
    v22 = mem<u32>(v18 + 20);
    v23 = mem<u32>(v18 + 24);
    v24 = mem<f32>(v18 + 16);
    v25 = mem<f32>(v18 + 36);
    v26 = mem<u32>(v18 + 8);
    v27 = mem<u32>(v18 + 28);
    v28 = mem<u32>(v18 + 12);
    v29 = mem<u32>(v18 + 32);
    v30 = mem<u32>(v19);
    v31 = mem<u32>(v19 + 4);
    v32 = mem<u32>(v19 + 20);
    v33 = mem<u32>(v19 + 24);
    v34 = mem<f32>(v19 + 16);
    v35 = mem<f32>(v19 + 36);
    v36 = mem<u32>(v19 + 8);
    v37 = mem<u32>(v19 + 28);
    v38 = mem<u32>(v19 + 12);
    v39 = mem<u32>(v19 + 32);
    v70 = mem<s32>(a1) ^ 0x80000000;
    v40 = (f32)((f64)(s32)(mem<s32>(a1)));
    v41 = 159;
    do
    {
      v42 = v40;
      if ( v16 )
      {
        v42 = mem<f32>(v15++);
        mem<f32>(v15 - (1)) = v40;
        if ( v15 == v17 )
          v15 = P(v14);
      }
      v43 = mem<s32>(++a1);
      mem<f32>(v28 + v20) = (f32)((f32)v10 * (f32)v24) + (f32)v42;
      v20 += 4;
      mem<f32>(v29 + v22) = (f32)((f32)v11 * (f32)v25) + (f32)v42;
      v25 = mem<f32>(v29 + v23);
      v22 += 4;
      v24 = mem<f32>(v28 + v21);
      v44 = (f32)(mem<f32>(v28 + v21) + mem<f32>(v29 + v23));
      v21 += 4;
      v23 += 4;
      if ( v20 == v26 )
        v20 = 0;
      v45 = v43 ^ 0x80000000;
      if ( v21 == v26 )
        v21 = 0;
      v70 = v45;
      if ( v22 == v27 )
        v22 = 0;
      mem<f32>(v38 + v30) = (f32)((f32)v4 * (f32)v34) + (f32)v44;
      v46 = (f32)-(f32)((f32)((f32)v4 * (f32)((f32)((f32)v4 * (f32)v34) + (f32)v44)) - (f32)v34);
      v30 += 4;
      if ( v23 == v27 )
        v23 = 0;
      v34 = mem<f32>(v38 + v31);
      v31 += 4;
      if ( v30 == v36 )
        v30 = 0;
      if ( v31 == v36 )
        v31 = 0;
      v13 = (f32)((f32)((f32)v5 * (f32)v13) + (f32)((f32)v46 * (f32)v2));
      mem<f32>(v39 + v32) = (f32)((f32)v4 * (f32)v35) + (f32)v13;
      v47 = (f32)-(f32)((f32)((f32)v4 * (f32)((f32)((f32)v4 * (f32)v35) + (f32)v13)) - (f32)v35);
      v35 = mem<f32>(v39 + v33);
      v32 += 4;
      v33 += 4;
      v48 = (s32)(f32)((f32)((f32)v6 * (f32)v47) + (f32)((f32)v7 * (f32)v40));
      if ( v32 == v37 )
        v32 = 0;
      if ( v33 == v37 )
        v33 = 0;
      v40 = (f32)((f64)(s32)((v45) ^ 0x80000000));
      mem<s32>(a1 - (1)) = P(v48);
      --v41;
    }
    while ( v41 );
    v49 = (f32)((f64)(s32)((v45) ^ 0x80000000));
    if ( v16 )
    {
      v49 = mem<f32>(v15++);
      mem<f32>(v15 - (1)) = (f64)(s32)((v45) ^ 0x80000000);
      if ( v15 == v17 )
        v15 = P(v14);
    }
    mem<f32>(v28 + v20) = (f32)((f32)v10 * (f32)v24) + (f32)v49;
    v50 = v20 + 4;
    mem<f32>(v29 + v22) = (f32)((f32)v11 * (f32)v25) + (f32)v49;
    v52 = mem<f32>(v29 + v23);
    v53 = v22 + 4;
    v55 = mem<f32>(v28 + v21);
    v56 = (f32)(mem<f32>(v28 + v21) + mem<f32>(v29 + v23));
    v51 = v21 + 4;
    v54 = v23 + 4;
    if ( v50 == v26 )
      v50 = 0;
    if ( v51 == v26 )
      v51 = 0;
    if ( v53 == v27 )
      v53 = 0;
    mem<f32>(v38 + v30) = (f32)((f32)v4 * (f32)v34) + (f32)v56;
    v57 = (f32)-(f32)((f32)((f32)v4 * (f32)((f32)((f32)v4 * (f32)v34) + (f32)v56)) - (f32)v34);
    v58 = v30 + 4;
    if ( v54 == v27 )
      v54 = 0;
    v59 = mem<f32>(v38 + v31);
    v60 = v31 + 4;
    if ( v58 == v36 )
      v58 = 0;
    if ( v60 == v36 )
      v60 = 0;
    v61 = (f32)((f32)((f32)v5 * (f32)v13) + (f32)((f32)v57 * (f32)v2));
    v62 = a2 + 120 + 40 * v8;
    mem<f32>(v39 + v32) = (f32)((f32)v4 * (f32)v35) + (f32)v61;
    v63 = (f32)-(f32)((f32)((f32)v4 * (f32)((f32)((f32)v4 * (f32)v35) + (f32)v61)) - (f32)v35);
    v64 = mem<f32>(v39 + v33);
    v65 = v32 + 4;
    v66 = v33 + 4;
    v67 = (s32)(f32)((f32)((f32)v6 * (f32)v63) + (f32)((f32)v7 * (f32)((f64)(s32)((v45) ^ 0x80000000))));
    if ( v65 == v37 )
      v65 = 0;
    if ( v66 == v37 )
      v66 = 0;
    v68 = a2 + 40 * v8;
    mem<s32>(a1) = P(v67);
    mem<u32>(v62) = v50;
    mem<u32>(v62 + 4) = P(v51);
    mem<u32>(v62 + 20) = P(v53);
    mem<u32>(v62 + 24) = P(v54);
    ++a1;
    mem<f32>(v62 + 16) = v55;
    mem<f32>(v62 + 36) = v52;
    v69 = 4 * v8++ + a2;
    mem<u32>(v68) = v58;
    mem<u32>(v68 + 4) = P(v60);
    mem<u32>(v68 + 20) = P(v65);
    mem<u32>(v68 + 24) = P(v66);
    mem<f32>(v68 + 16) = v59;
    mem<f32>(v68 + 36) = v64;
    mem<f32>(v69 + 268) = v61;
    mem<u32>(v69 + 304) = P(v15);
  }
  while ( v8 != 3 );
  return a1;
}

// 802297DC ReverbSTDCallback
s32* ReverbSTDCallback(s32* a1, s32 a2, s32 a3, s32 a4) {
  return HandleReverb(P(a1), a4);
}

// 80229800 sndAuxCallbackReverbHI
s32 sndAuxCallbackReverbHI(s32 a1, u32* a2, s32 a3) {
  if ( !(u8)a1 && !mem<u8>(a3 + 452) )
    return P(ReverbHICallback(P((s32*)mem<u32>(a2)), P((s32*)mem<u32>(a2 + (1))), P((s32*)mem<u32>(a2 + (2))), a3));
  return a1;
}

// 8022985C sndAuxCallbackPrepareReverbHI
s32 sndAuxCallbackPrepareReverbHI(s32 a1) {
  mem<u8>(a1 + 452) = 0;
  return ReverbHICreate( a1, mem<f32>(a1 + 456), mem<f32>(a1 + 464), mem<f32>(a1 + 460), mem<f32>(a1 + 468), mem<f32>(a1 + 472), mem<f32>(a1 + 476));
}

// 8022989C ReverbHICreate
s32 ReverbHICreate(s32 a1, f64 a2, f64 a3, f64 a4, f64 a5, f64 a6, f64 a7) {
    f64 v16 = 0;
    f64 v23 = 0;
    s32 result = 0;
    f64 v25 = 0;
    f64 v26 = 0;
    s32 i = 0;
    s32 v29 = 0;
    s32 v30 = 0;
    s32 v31 = 0;
    s32 v32 = 0;
    s32 v33 = 0;
    s32 v34 = 0;
    s32 j = 0;
    u32* v36 = nullptr;
    s32 v37 = 0;
    s32 v38 = 0;
    u32* v39 = nullptr;
    s32 v40 = 0;
    s32 v41 = 0;
    s32 v42 = 0;
    f64 v43 = 0;
    bool v44 = 0;
    s32 v45 = 0;
    s32 v46 = 0;
  v16 = 0.0f;
  if ( a2 >= 0.0f && (v23 = 1.0f, a2 <= 1.0f) && a3 >= 0.01f && a3 <= 10.0f && a4 >= v16 && a4 <= v23 && a7 >= v16 && a7 <= v23 && a5 >= v16 && a5 <= v23 && a6 >= v16 && a6 <= 0.1f )
  {
    gc_memset(a1, 0, 0x1C4u);
    v25 = 0.0f;
    v26 = (f32)(32000.0f * (f32)a3);
    for ( i = 0; (u8)i < 3u; ++i )
    {
      v29 = 0;
      v30 = 3 * (u8)i;
      while ( (u8)v29 < 3u )
      {
        v31 = (4 * v29) & 0x3FC;
        v32 = (u8)v29 + v30;
        v33 = mem<s32>((char*)(gc<u8>(0x803D4030)) + v31) + 2;
        v34 = a1 + 20 * v32;
        mem<u32>(v34 + 188) = P(4 * v33);
        mem<u32>(v34 + 192) = P(salMalloc(4 * v33));
        gc_memset(P(mem<u32>(v34 + 192)), 0, 4 * v33);
        mem<f32>(v34 + 196) = v25;
        for ( mem<u32>(v34 + 184) = mem<u32>(v34 + 180) - 4 * (v33 >> 1); mem<s32>(v34 + 184) < 0; mem<u32>(v34 + 184) += mem<u32>(v34 + 188) )
        {
          ;
        }
        mem<u32>(v34 + 180) = 0;
        mem<u32>(v34 + 184) = 0;
        for ( mem<u32>(v34 + 184) = mem<u32>(v34 + 180) - 4 * mem<s32>((char*)(gc<u8>(0x803D4030)) + v31); mem<s32>(v34 + 184) < 0; mem<u32>(v34 + 184) += mem<u32>(v34 + 188) )
        {
          ;
        }
        ++v29;
        mem<f32>(a1 + 4 * v32 + 364) = pow( 10.0, (f32)((f32)((f64)(s32)((-3 * mem<s32>((char*)(gc<u8>(0x803D4030)) + v31)))) / (f32)v26));
      }
      for ( j = 0; (u8)j < 2u; ++j )
      {
        v36 = P((u32*)((char*)(gc<u8>(0x803D403C)) + ((4 * j) & 0x3FC)));
        v37 = mem<u32>(v36) + 2;
        v38 = a1 + 20 * ((u8)j + v30);
        mem<u32>(v38 + 8) = P(4 * v37);
        mem<u32>(v38 + 12) = P(salMalloc(4 * v37));
        gc_memset(P(mem<u32>(v38 + 12)), 0, 4 * v37);
        mem<f32>(v38 + 16) = v25;
        for ( mem<u32>(v38 + 4) = mem<u32>(v38) - 4 * (v37 >> 1); mem<s32>(v38 + 4) < 0; mem<u32>(v38 + 4) += mem<u32>(v38 + 8) )
        {
          ;
        }
        mem<u32>(v38) = 0;
        mem<u32>(v38 + 4) = 0;
        for ( mem<u32>(v38 + 4) = mem<u32>(v38) - 4 * mem<u32>(v36); mem<s32>(v38 + 4) < 0; mem<u32>(v38 + 4) += mem<u32>(v38 + 8) )
        {
          ;
        }
      }
      v39 = P((u32*)((char*)(gc<u8>(0x803D4044)) + 4 * (u8)i));
      v40 = mem<u32>(v39) + 2;
      v41 = a1 + 60 * (u8)i;
      mem<u32>(v41 + 48) = P(4 * v40);
      mem<u32>(v41 + 52) = P(salMalloc(4 * v40));
      gc_memset(P(mem<u32>(v41 + 52)), 0, 4 * v40);
      mem<f32>(v41 + 56) = v25;
      for ( mem<u32>(v41 + 44) = mem<u32>(v41 + 40) - 4 * (v40 >> 1); mem<s32>(v41 + 44) < 0; mem<u32>(v41 + 44) += mem<u32>(v41 + 48) )
      {
        ;
      }
      mem<u32>(v41 + 40) = 0;
      mem<u32>(v41 + 44) = 0;
      for ( mem<u32>(v41 + 44) = mem<u32>(v41 + 40) - 4 * mem<u32>(v39); mem<s32>(v41 + 44) < 0; mem<u32>(v41 + 44) += mem<u32>(v41 + 48) )
      {
        ;
      }
      v42 = (4 * i) & 0x3FC;
      mem<f32>(a1 + v42 + 400) = v25;
    }
    mem<f32>(a1 + 360) = a2;
    v43 = 0.05f;
    mem<f32>(a1 + 412) = a4;
    mem<f32>(a1 + 424) = a7;
    mem<f32>(a1 + 416) = a5;
    if ( mem<f32>(a1 + 416) < v43 )
      mem<f32>(a1 + 416) = v43;
    v44 = 0.0f == a6;
    mem<f32>(a1 + 416) = 1.0f - (f32)(0.05f + (f32)(0.8f * mem<f32>(a1 + 416)));
    if ( v44 )
    {
      mem<u32>(a1 + 420) = 0;
      mem<u32>(a1 + 440) = 0;
      mem<u32>(a1 + 428) = 0;
      mem<u32>(a1 + 444) = 0;
      mem<u32>(a1 + 432) = 0;
      mem<u32>(a1 + 448) = 0;
      mem<u32>(a1 + 436) = 0;
    }
    else
    {
      v45 = 0;
      mem<u32>(a1 + 420) = P((s32)(f32)(32000.0f * (f32)a6));
      while ( (u8)v45 < 3u )
      {
        v46 = a1 + ((4 * v45) & 0x3FC);
        mem<u32>(v46 + 428) = P(salMalloc(4 * mem<u32>(a1 + 420)));
        gc_memset(P(mem<u32>(v46 + 428)), 0, 4 * mem<u32>(a1 + 420));
        ++v45;
        mem<u32>(v46 + 440) = P(mem<u32>(v46 + 428));
      }
    }
    result = 1;
  }
  else
  {
    result = 0;
  }
  return result;
}

// 80229F2C HandleReverb_0
s32* HandleReverb_0(s32* a1, s32 a2, s32 a3) {
    f64 v3 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    f32* v11 = nullptr;
    f64 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    bool v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    s32 v25 = 0;
    f64 v26 = 0;
    f64 v27 = 0;
    f64 v28 = 0;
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
    f64 v41 = 0;
    f64 v42 = 0;
    f64 v43 = 0;
    s32 v44 = 0;
    s32 v45 = 0;
    f64 v46 = 0;
    s32 v47 = 0;
    f64 v48 = 0;
    s32 v49 = 0;
    s32 v50 = 0;
    s32 v51 = 0;
    f64 v52 = 0;
    f64 v53 = 0;
    s32 v54 = 0;
    u32 v55 = 0;
    f64 v56 = 0;
    s32 v57 = 0;
    f64 v58 = 0;
    f64 v59 = 0;
    s32 v60 = 0;
    f64 v61 = 0;
    s32 v62 = 0;
    s32 v63 = 0;
    f64 v64 = 0;
    s32 v65 = 0;
    s32 v66 = 0;
    s32 v67 = 0;
    s32 v68 = 0;
    f64 v69 = 0;
    s32 v70 = 0;
    s32 v71 = 0;
    f64 v72 = 0;
    f64 v73 = 0;
    s32 v74 = 0;
    f64 v75 = 0;
    s32 v76 = 0;
    f64 v77 = 0;
    s32 v78 = 0;
    f64 v79 = 0;
    s32 v80 = 0;
    f64 v81 = 0;
    s32 v82 = 0;
    s32 v83 = 0;
    f64 v84 = 0;
    s32 v85 = 0;
    f64 v86 = 0;
    s32 v87 = 0;
    f64 v88 = 0;
    s32 v89 = 0;
    f64 v90 = 0;
    f64 v91 = 0;
    s32 v92 = 0;
    f64 v93 = 0;
    s32 v94 = 0;
    s32 v95 = 0;
    s32 v96 = 0;
    s32 v97 = 0;
    f64 v100 = 0;

  v3 = 0.3f;
  v5 = mem<f32>(a2 + 360);
  v6 = mem<f32>(a2 + 416);
  v7 = (f32)(mem<f32>(a2 + 412) * 0.6f);
  v8 = (f32)(0.6f - (f32)(mem<f32>(a2 + 412) * 0.6f));
  v9 = a2 + 180 + 60 * a3;
  v10 = a2 + 60 * a3;
  v11 = P((f32*)(12 * a3 + a2));
  v12 = mem<f32>(v11 + (91));
  v13 = mem<f32>(v11 + (92));
  v14 = mem<f32>(v11 + (93));
  v15 = mem<f32>(4 * a3 + a2 + 400);
  v16 = mem<u32>(a2 + 420);
  v17 = 4 * (v16 - 1);
  v18 = 4 * a3 + a2;
  v19 = v16 == 0;
  v20 = mem<u32>(v9);
  v21 = mem<u32>(v9 + 4);
  v22 = mem<u32>(v9 + 20);
  v23 = mem<u32>(v9 + 24);
  v24 = mem<u32>(v9 + 40);
  v25 = mem<u32>(v9 + 44);
  v26 = mem<f32>(v9 + 16);
  v27 = mem<f32>(v9 + 36);
  v28 = mem<f32>(v9 + 56);
  v29 = mem<u32>(v9 + 8);
  v30 = mem<u32>(v9 + 28);
  v31 = mem<u32>(v9 + 48);
  v32 = mem<u32>(v9 + 12);
  v33 = mem<u32>(v9 + 32);
  v34 = mem<u32>(v9 + 52);
  v35 = mem<u32>(v10);
  v36 = mem<u32>(v10 + 4);
  v37 = mem<u32>(v10 + 20);
  v38 = mem<u32>(v10 + 24);
  v39 = mem<u32>(v10 + 40);
  v40 = mem<u32>(v10 + 44);
  v41 = mem<f32>(v10 + 16);
  v42 = mem<f32>(v10 + 36);
  v43 = mem<f32>(v10 + 56);
  v44 = mem<u32>(v10 + 8);
  v45 = mem<u32>(v10 + 28);
  v100 = mem<s32>(a1) ^ 0x80000000;
  v46 = (f32)((f64)(s32)(mem<s32>(a1)));
  v47 = 159;
  do
  {
    v48 = v46;
    if ( !v19 )
    {
      v49 = mem<u32>(v18 + 428);
      v50 = mem<u32>(v18 + 440) + 4;
      v48 = mem<f32>(mem<u32>(v18 + 440));
      mem<f32>(v50 - 4) = v46;
      if ( v50 == v17 + v49 )
        v50 = v49;
      mem<u32>(v49 + 440) = P(v50);
    }
    v51 = mem<s32>(++a1);
    mem<f32>(v32 + v20) = (f32)((f32)v12 * (f32)v26) + (f32)v48;
    v20 += 4;
    mem<f32>(v33 + v22) = (f32)((f32)v13 * (f32)v27) + (f32)v48;
    v27 = mem<f32>(v33 + v23);
    v22 += 4;
    v26 = mem<f32>(v32 + v21);
    v52 = (f32)(mem<f32>(v32 + v21) + mem<f32>(v33 + v23));
    v21 += 4;
    v23 += 4;
    if ( v20 == v29 )
      v20 = 0;
    if ( v21 == v29 )
      v21 = 0;
    mem<f32>(v34 + v24) = (f32)((f32)v14 * (f32)v28) + (f32)v48;
    v24 += 4;
    if ( v22 == v30 )
      v22 = 0;
    v28 = mem<f32>(v34 + v25);
    v25 += 4;
    if ( v23 == v30 )
      v23 = 0;
    v53 = (f32)((f32)v52 + (f32)v28);
    v54 = mem<u32>(v10 + 12);
    if ( v24 == v31 )
      v24 = 0;
    if ( v25 == v31 )
      v25 = 0;
    v55 = v51 ^ 0x80000000;
    mem<f32>(v54 + v35) = (f32)((f32)v5 * (f32)v41) + (f32)v53;
    v56 = (f32)-(f32)((f32)((f32)v5 * (f32)((f32)((f32)v5 * (f32)v41) + (f32)v53)) - (f32)v41);
    v35 += 4;
    v41 = mem<f32>(v54 + v36);
    v36 += 4;
    v57 = mem<u32>(v10 + 32);
    if ( v35 == v44 )
      v35 = 0;
    v100 = v55;
    mem<f32>(v57 + v37) = (f32)((f32)v5 * (f32)v42) + (f32)v56;
    v58 = (f32)-(f32)((f32)((f32)v5 * (f32)((f32)((f32)v5 * (f32)v42) + (f32)v56)) - (f32)v42);
    v37 += 4;
    if ( v36 == v44 )
      v36 = 0;
    v42 = mem<f32>(v57 + v38);
    v38 += 4;
    v59 = (f32)((f32)((f32)v6 * (f32)v15) + (f32)((f32)v58 * (f32)v3));
    if ( v37 == v45 )
      v37 = 0;
    v60 = mem<u32>(v10 + 52);
    v15 = v59;
    if ( v38 == v45 )
      v38 = 0;
    mem<f32>(v60 + v39) = (f32)((f32)v5 * (f32)v43) + (f32)v59;
    v61 = (f32)-(f32)((f32)((f32)v5 * (f32)((f32)((f32)v5 * (f32)v43) + (f32)v59)) - (f32)v43);
    v62 = mem<u32>(v10 + 48);
    v43 = mem<f32>(v60 + v40);
    v39 += 4;
    v40 += 4;
    v63 = (s32)(f32)((f32)((f32)v7 * (f32)v61) + (f32)((f32)v8 * (f32)v46));
    if ( v39 == v62 )
      v39 = 0;
    if ( v40 == v62 )
      v40 = 0;
    v46 = (f32)((f64)(s32)((v55) ^ 0x80000000));
    mem<s32>(a1 - (1)) = P(v63);
    --v47;
  }
  while ( v47 );
  v64 = (f32)((f64)(s32)((v55) ^ 0x80000000));
  if ( !v19 )
  {
    v65 = mem<u32>(v18 + 428);
    v66 = mem<u32>(v18 + 440) + 4;
    v64 = mem<f32>(mem<u32>(v18 + 440));
    mem<f32>(v66 - 4) = (f64)(s32)((v55) ^ 0x80000000);
    if ( v66 == v17 + v65 )
      v66 = v65;
    mem<u32>(v65 + 440) = P(v66);
  }
  mem<f32>(v32 + v20) = (f32)((f32)v12 * (f32)v26) + (f32)v64;
  v67 = v20 + 4;
  mem<f32>(v33 + v22) = (f32)((f32)v13 * (f32)v27) + (f32)v64;
  v69 = mem<f32>(v33 + v23);
  v70 = v22 + 4;
  v72 = mem<f32>(v32 + v21);
  v73 = (f32)(mem<f32>(v32 + v21) + mem<f32>(v33 + v23));
  v68 = v21 + 4;
  v71 = v23 + 4;
  if ( v67 == v29 )
    v67 = 0;
  if ( v68 == v29 )
    v68 = 0;
  mem<f32>(v34 + v24) = (f32)((f32)v14 * (f32)v28) + (f32)v64;
  v74 = v24 + 4;
  if ( v70 == v30 )
    v70 = 0;
  v75 = mem<f32>(v34 + v25);
  v76 = v25 + 4;
  if ( v71 == v30 )
    v71 = 0;
  v77 = (f32)((f32)v73 + (f32)v75);
  v78 = mem<u32>(v10 + 12);
  if ( v74 == v31 )
    v74 = 0;
  if ( v76 == v31 )
    v76 = 0;
  mem<f32>(v78 + v35) = (f32)((f32)v5 * (f32)v41) + (f32)v77;
  v79 = (f32)-(f32)((f32)((f32)v5 * (f32)((f32)((f32)v5 * (f32)v41) + (f32)v77)) - (f32)v41);
  v80 = v35 + 4;
  v81 = mem<f32>(v78 + v36);
  v82 = v36 + 4;
  v83 = mem<u32>(v10 + 32);
  if ( v80 == v44 )
    v80 = 0;
  mem<f32>(v83 + v37) = (f32)((f32)v5 * (f32)v42) + (f32)v79;
  v84 = (f32)-(f32)((f32)((f32)v5 * (f32)((f32)((f32)v5 * (f32)v42) + (f32)v79)) - (f32)v42);
  v85 = v37 + 4;
  if ( v82 == v44 )
    v82 = 0;
  v86 = mem<f32>(v83 + v38);
  v87 = v38 + 4;
  v88 = (f32)((f32)((f32)v6 * (f32)v15) + (f32)((f32)v84 * (f32)v3));
  if ( v85 == v45 )
    v85 = 0;
  v89 = mem<u32>(v10 + 52);
  v90 = v88;
  if ( v87 == v45 )
    v87 = 0;
  mem<f32>(v89 + v39) = (f32)((f32)v5 * (f32)v43) + (f32)v88;
  v91 = (f32)-(f32)((f32)((f32)v5 * (f32)((f32)((f32)v5 * (f32)v43) + (f32)v88)) - (f32)v43);
  v92 = mem<u32>(v10 + 48);
  v93 = mem<f32>(v89 + v40);
  v94 = v39 + 4;
  v95 = v40 + 4;
  v96 = (s32)(f32)((f32)((f32)v7 * (f32)v91) + (f32)((f32)v8 * (f32)((f64)(s32)((v55) ^ 0x80000000))));
  if ( v94 == v92 )
    v94 = 0;
  if ( v95 == v92 )
    v95 = 0;
  mem<s32>(a1) = P(v96);
  v97 = a2 + 180 + 60 * a3;
  mem<u32>(v97) = v67;
  mem<u32>(v97 + 4) = P(v68);
  mem<u32>(v97 + 20) = P(v70);
  mem<u32>(v97 + 24) = P(v71);
  mem<u32>(v97 + 40) = P(v74);
  mem<u32>(v97 + 44) = P(v76);
  mem<f32>(v97 + 16) = v72;
  mem<f32>(v97 + 36) = v69;
  mem<f32>(v97 + 56) = v75;
  mem<u32>(v10) = v80;
  mem<u32>(v10 + 4) = P(v82);
  mem<u32>(v10 + 20) = P(v85);
  mem<u32>(v10 + 24) = P(v87);
  mem<u32>(v10 + 40) = P(v94);
  mem<u32>(v10 + 44) = P(v95);
  mem<f32>(v10 + 16) = v81;
  mem<f32>(v10 + 36) = v86;
  mem<f32>(v10 + 56) = v93;
  mem<f32>(4 * a3 + a2 + 400) = v90;
  return a1;
}

// 8022A438 ReverbHICallback
s32* ReverbHICallback(s32* a1, s32* a2, s32* a3, s32 a4) {
    s32* v4 = nullptr;
    u8 i = 0;
  v4 = P(a1);
  for ( i = 0; i < 3u; ++i )
  {
    if ( i == 1 )
    {
      a1 = P(HandleReverb_0(P(a2), a4, 1));
    }
    else if ( i )
    {
      if ( i < 3u )
        a1 = P(HandleReverb_0(P(a3), a4, 2));
    }
    else
    {
      if ( 0.0f != mem<f32>(a4 + 424) )
        DoCrossTalk( P(v4), P(a2), (f32)(0.5f * mem<f32>(a4 + 424)), (f32)(1.0f - (f32)(0.5f * mem<f32>(a4 + 424))));
      a1 = P(HandleReverb_0(P(v4), a4, 0));
    }
  }
  return a1;
}

// 8022A518 sndAuxCallbackDelay
u32 sndAuxCallbackDelay(u32 a1, u32* a2, u32* a3) {
    s32* v3 = nullptr;
    s32* v4 = nullptr;
    s32* v5 = nullptr;
    s32* v6 = nullptr;
    s32* v7 = nullptr;
    s32* v8 = nullptr;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;

  if ( !(u8)a1 )
  {
    v3 = P((s32*)(mem<u32>(a3 + (12)) + 640 * mem<u32>(a3 + (3))));
    v4 = P(mem<u32>(a2));
    v5 = P(mem<u32>(a2 + (1)));
    v6 = P((s32*)(mem<u32>(a3 + (13)) + 640 * mem<u32>(a3 + (4))));
    v7 = P(mem<u32>(a2 + (2)));
    v8 = P((s32*)(mem<u32>(a3 + (14)) + 640 * mem<u32>(a3 + (5))));
    v9 = 160;
    do
    {
      v10 = mem<s32>(v3);
      v11 = mem<s32>(v6);
      v12 = mem<s32>(v8);
      mem<s32>(v3) = P(mem<s32>(v4) + ((mem<s32>(v3) * mem<u32>(a3 + (6))) >> 7));
      ++v3;
      mem<s32>(v6++) = P(mem<s32>(v5) + ((v11 * mem<u32>(a3 + (7))) >> 7));
      mem<s32>(v8++) = P(mem<s32>(v7) + ((v12 * mem<u32>(a3 + (8))) >> 7));
      mem<s32>(v4++) = P((v10 * mem<u32>(a3 + (9))) >> 7);
      mem<s32>(v5++) = P((v11 * mem<u32>(a3 + (10))) >> 7);
      mem<s32>(v7++) = P((v12 * mem<u32>(a3 + (11))) >> 7);
      --v9;
    }
    while ( v9 );
    mem<u32>(a3 + (3)) = P((u32)(mem<u32>(a3 + (3)) + 1) % mem<u32>(a3));
    mem<u32>(a3 + (4)) = P((u32)(mem<u32>(a3 + (4)) + 1) % mem<u32>(a3 + (1)));
    a1 = mem<u32>(a3 + (2));
    mem<u32>(a3 + (5)) = P((mem<u32>(a3 + (5)) + 1) % a1);
  }
  return a1;
}

// 8022A680 sndAuxCallbackUpdateSettingsDelay
s32 sndAuxCallbackUpdateSettingsDelay(u32* a1, s32 a2, s32 a3) {
    u32 v4 = 0;
    u32* v5 = nullptr;
    u32* v6 = nullptr;
    u32* v7 = nullptr;
    u32 i = 0;
    u32 j = 0;

  sndAuxCallbackShutdownDelay((s32)a1, a2, a3);
  mem<u32>(a1) = P((32 * (mem<u32>(a1 + (15)) - 5) + 159) / 0xA0);
  mem<u32>(a1 + (3)) = 0;
  mem<u32>(a1 + (6)) = P((mem<u32>(a1 + (18)) << 7) / 0x64);
  mem<u32>(a1 + (9)) = P((mem<u32>(a1 + (21)) << 7) / 0x64);
  mem<u32>(a1 + (1)) = P((32 * (mem<u32>(a1 + (16)) - 5) + 159) / 0xA0);
  mem<u32>(a1 + (4)) = 0;
  mem<u32>(a1 + (7)) = P((mem<u32>(a1 + (19)) << 7) / 0x64);
  mem<u32>(a1 + (10)) = P((mem<u32>(a1 + (22)) << 7) / 0x64);
  mem<u32>(a1 + (2)) = P((32 * (mem<u32>(a1 + (17)) - 5) + 159) / 0xA0);
  mem<u32>(a1 + (5)) = 0;
  mem<u32>(a1 + (8)) = P((mem<u32>(a1 + (20)) << 7) / 0x64);
  mem<u32>(a1 + (11)) = P((mem<u32>(a1 + (23)) << 7) / 0x64);
  mem<u32>(a1 + (12)) = P((u32)salMalloc(640 * mem<u32>(a1)));
  mem<u32>(a1 + (13)) = P((u32)salMalloc(640 * mem<u32>(a1 + (1))));
  mem<u32>(a1 + (14)) = P((u32)salMalloc(640 * mem<u32>(a1 + (2))));
  v4 = 0;
  v5 = P((u32*)mem<u32>(a1 + (12)));
  v6 = P((u32*)mem<u32>(a1 + (13)));
  v7 = P((u32*)mem<u32>(a1 + (14)));
  while ( v4 < 160 * mem<u32>(a1) )
  {
    mem<u32>(v5++) = 0;
    ++v4;
  }
  for ( i = 0; i < 160 * mem<u32>(a1 + (1)); ++i )
    mem<u32>(v6++) = 0;
  for ( j = 0; j < 160 * mem<u32>(a1 + (2)); ++j )
    mem<u32>(v7++) = 0;
  return 1;
}

// 8022A850 sndAuxCallbackPrepareDelay
s32 sndAuxCallbackPrepareDelay(u32* a1, s32 a2, s32 a3) {
  mem<u32>(a1 + (12)) = 0;
  return sndAuxCallbackUpdateSettingsDelay(P(a1), a2, a3);
}

// 8022A878 sndAuxCallbackShutdownDelay
s32 sndAuxCallbackShutdownDelay(s32 a1, s32 a2, s32 a3) {
    u8* v4 = nullptr;

  v4 = P(mem<u32>(a1 + 48));
  if ( v4 )
  {
    salFree(P(v4));
    salFree(P(mem<u32>(a1 + 52)));
    salFree(P(mem<u32>(a1 + 56)));
  }
  return 1;
}

// 8022A8C4 do_src1
s32* do_src1(s32* a1) {
    s32 v1 = 0;
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    u32* v8 = nullptr;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    s32 v14 = 0;
    f32* v15 = nullptr;
    bool v16 = 0;
    f64 v17 = 0;
    f64 v18 = 0;
    f64 v19 = 0;
    u32* v20 = nullptr;
    f64 v21 = 0;

  v1 = mem<s32>(a1 + (3));
  v2 = mem<s32>(a1 + (4));
  v3 = mem<s32>(a1 + (5));
  v4 = mem<s32>(a1 + (7));
  v5 = mem<s32>(a1 + (8));
  v6 = mem<s32>(a1 + (1));
  v7 = mem<s32>(a1);
  v8 = P((u32*)mem<s32>(a1 + (2)));
  v21 = mem<u32>(v8) ^ 0x80000000;
  v10 = (f32)((f64)(s32)(mem<u32>(v8)));
  v11 = (f32)((f64)(s32)(mem<u32>(v8 + (1))));
  v12 = (f32)((f64)(s32)(mem<u32>(v8 + (2))));
  v13 = (f32)((f64)(s32)(mem<u32>(v6 + 4 * v2)));
  v14 = 160;
  while ( 1 )
  {
    while ( 1 )
    {
      v15 = P((f32*)((char*)gc<u8>(0x803D4050) + (rol32(v1, 7) & 0x7F0)));
      v16 = __CFADD__(v1, v3);
      v1 += v3;
      if ( v16 )
        break;
      v7 += 4;
      mem<u32>(v7 - 4) = P((s32)(f32)((f32)((f32)v13 * mem<f32>(v15 + (3))) + (f32)((f32)((f32)v12 * mem<f32>(v15 + (2))) + (f32)((f32)((f32)v11 * mem<f32>(v15 + (1))) + (f32)((f32)v10 * mem<f32>(v15))))));
      if ( !--v14 )
        goto LABEL_10;
    }
    ++v2;
    v17 = (f32)((f32)((f32)v11 * mem<f32>(v15 + (1))) + (f32)((f32)v10 * mem<f32>(v15)));
    v10 = v11;
    v11 = v12;
    v18 = (f32)((f32)((f32)v12 * mem<f32>(v15 + (2))) + (f32)v17);
    v7 += 4;
    v12 = v13;
    if ( v2 == v4 )
      v2 = v5;
    v19 = (f32)((f32)((f32)v13 * mem<f32>(v15 + (3))) + (f32)v18);
    if ( !--v14 )
      break;
    v21 = mem<u32>(4 * v2 + v6) ^ 0x80000000;
    mem<u32>(v7 - 4) = P((s32)v19);
    v13 = (f32)((f64)(s32)(mem<u32>(4 * v2 + v6)));
  }
  mem<u32>(v7 - 4) = P((s32)v19);
LABEL_10:
  v20 = P((u32*)mem<s32>(a1 + (2)));
  mem<u32>(v20) = P((s32)v10);
  mem<u32>(v20 + (1)) = P((s32)v11);
  mem<u32>(v20 + (2)) = P((s32)v12);
  mem<s32>(a1 + (3)) = P(v1);
  mem<s32>(a1 + (4)) = P(v2);
  return a1;
}

// 8022AA5C do_src2
s32* do_src2(s32* a1) {
    s32 v1 = 0;
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    u32* v8 = nullptr;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    s32 v14 = 0;
    f32* v15 = nullptr;
    bool v16 = 0;
    f64 v17 = 0;
    f64 v18 = 0;
    f64 v19 = 0;
    s32 v20 = 0;
    f64 v21 = 0;
    u32* v22 = nullptr;
    f64 v23 = 0;

  v1 = mem<s32>(a1 + (3));
  v2 = mem<s32>(a1 + (4));
  v3 = mem<s32>(a1 + (5));
  v4 = mem<s32>(a1 + (7));
  v5 = mem<s32>(a1 + (8));
  v6 = mem<s32>(a1 + (1));
  v7 = mem<s32>(a1);
  v8 = P((u32*)mem<s32>(a1 + (2)));
  v23 = mem<u32>(v8) ^ 0x80000000;
  v10 = (f32)((f64)(s32)(mem<u32>(v8)));
  v11 = (f32)((f64)(s32)(mem<u32>(v8 + (1))));
  v12 = (f32)((f64)(s32)(mem<u32>(v8 + (2))));
  v13 = (f32)((f64)(s32)(mem<u32>(v6 + 4 * v2)));
  v14 = 160;
  while ( 1 )
  {
    while ( 1 )
    {
      v15 = P((f32*)((char*)gc<u8>(0x803D4050) + (rol32(v1, 7) & 0x7F0)));
      ++v2;
      v16 = __CFADD__(v1, v3);
      v1 += v3;
      if ( v16 )
        break;
      v17 = (f32)((f32)((f32)v11 * mem<f32>(v15 + (1))) + (f32)((f32)v10 * mem<f32>(v15)));
      v10 = v11;
      v11 = v12;
      v18 = (f32)((f32)((f32)v12 * mem<f32>(v15 + (2))) + (f32)v17);
      v7 += 4;
      v12 = v13;
      if ( v2 == v4 )
        v2 = v5;
      v19 = (f32)((f32)((f32)v13 * mem<f32>(v15 + (3))) + (f32)v18);
      if ( !--v14 )
        goto LABEL_13;
      v23 = mem<u32>(4 * v2 + v6) ^ 0x80000000;
      mem<u32>(v7 - 4) = P((s32)v19);
      v13 = (f32)((f64)(s32)(mem<u32>(4 * v2 + v6)));
    }
    if ( v2 == v4 )
      v2 = v5;
    v20 = mem<u32>(4 * v2++ + v6);
    v21 = (f32)((f32)((f32)v12 * mem<f32>(v15 + (2))) + (f32)((f32)((f32)v11 * mem<f32>(v15 + (1))) + (f32)((f32)v10 * mem<f32>(v15))));
    v23 = v20 ^ 0x80000000;
    v10 = v12;
    v11 = v13;
    v7 += 4;
    v12 = (f32)((f64)(s32)(v20));
    if ( v2 == v4 )
      v2 = v5;
    v19 = (f32)((f32)((f32)v13 * mem<f32>(v15 + (3))) + (f32)v21);
    if ( !--v14 )
      break;
    v23 = mem<u32>(4 * v2 + v6) ^ 0x80000000;
    mem<u32>(v7 - 4) = P((s32)v19);
    v13 = (f32)((f64)(s32)(mem<u32>(4 * v2 + v6)));
  }
LABEL_13:
  mem<u32>(v7 - 4) = P((s32)v19);
  v22 = P((u32*)mem<s32>(a1 + (2)));
  mem<u32>(v22) = P((s32)v10);
  mem<u32>(v22 + (1)) = P((s32)v11);
  mem<u32>(v22 + (2)) = P((s32)v12);
  mem<s32>(a1 + (3)) = P(v1);
  mem<s32>(a1 + (4)) = P(v2);
  return a1;
}

// 8022AC48 sndAuxCallbackChorus
s32 sndAuxCallbackChorus(s32 a1, s32 a2, s32 a3) {
    s32 v5 = 0;
    u32* v6 = nullptr;
    u32* v7 = nullptr;
    u32* v8 = nullptr;
    s32 v9 = 0;
    char v10 = 0;
    u32* v11 = nullptr;
    u32* v12 = nullptr;
    u32* v13 = nullptr;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 i = 0;
    s32 v20 = 0;

  if ( !(u8)a1 )
  {
    v5 = mem<u8>(a3 + 36) + 1;
    v6 = P(mem<u32>(a2));
    v7 = P(mem<u32>(a2 + 4));
    v8 = P(mem<u32>(a2 + 8));
    v10 = v5 % 3;
    v9 = a3 + ((4 * (v5 % 3)) & 0x3FC);
    v11 = P(mem<u32>(v9));
    v12 = P(mem<u32>(v9 + 12));
    v13 = P(mem<u32>(v9 + 24));
    v14 = 20;
    do
    {
      mem<u32>(v11) = P(mem<u32>(v6));
      mem<u32>(v12) = P(mem<u32>(v7));
      mem<u32>(v13) = P(mem<u32>(v8));
      mem<u32>(v11 + (1)) = P(mem<u32>(v6 + (1)));
      mem<u32>(v12 + (1)) = P(mem<u32>(v7 + (1)));
      mem<u32>(v13 + (1)) = P(mem<u32>(v8 + (1)));
      mem<u32>(v11 + (2)) = P(mem<u32>(v6 + (2)));
      mem<u32>(v12 + (2)) = P(mem<u32>(v7 + (2)));
      mem<u32>(v13 + (2)) = P(mem<u32>(v8 + (2)));
      mem<u32>(v11 + (3)) = P(mem<u32>(v6 + (3)));
      mem<u32>(v12 + (3)) = P(mem<u32>(v7 + (3)));
      mem<u32>(v13 + (3)) = P(mem<u32>(v8 + (3)));
      mem<u32>(v11 + (4)) = P(mem<u32>(v6 + (4)));
      mem<u32>(v12 + (4)) = P(mem<u32>(v7 + (4)));
      mem<u32>(v13 + (4)) = P(mem<u32>(v8 + (4)));
      mem<u32>(v11 + (5)) = P(mem<u32>(v6 + (5)));
      mem<u32>(v12 + (5)) = P(mem<u32>(v7 + (5)));
      mem<u32>(v13 + (5)) = P(mem<u32>(v8 + (5)));
      mem<u32>(v11 + (6)) = P(mem<u32>(v6 + (6)));
      mem<u32>(v12 + (6)) = P(mem<u32>(v7 + (6)));
      mem<u32>(v13 + (6)) = P(mem<u32>(v8 + (6)));
      v15 = mem<u32>(v6 + (7));
      v6 += 8;
      mem<u32>(v11 + (7)) = P(v15);
      v11 += 8;
      v16 = mem<u32>(v7 + (7));
      v7 += 8;
      mem<u32>(v12 + (7)) = P(v16);
      v12 += 8;
      v17 = mem<u32>(v8 + (7));
      v8 += 8;
      mem<u32>(v13 + (7)) = P(v17);
      v13 += 8;
      --v14;
    }
    while ( v14 );
    mem<u32>(a3 + 132) = P((mem<s32>(a3 + 96) >> 16) + 1);
    mem<u32>(a3 + 128) = P(mem<u32>(a3 + 96) << 16);
    v18 = mem<u32>(a3 + 100);
    mem<u32>(a3 + 100) = P(v18 - 1);
    if ( v18 == 1 )
    {
      mem<u32>(a3 + 100) = P(mem<u32>(a3 + 104));
      mem<u32>(a3 + 96) = P(-mem<u32>(a3 + 96));
    }
    for ( i = 0; (u32)i < 3; ++i )
    {
      mem<u32>(a3 + 124) = P(mem<u32>(a3 + 92));
      mem<u32>(a3 + 120) = P(mem<u32>(a3 + 88));
      if ( i == 1 )
      {
        mem<u32>(a3 + 112) = P(mem<u32>(a3 + 12));
        mem<u32>(a3 + 108) = P(mem<u32>(a2 + 4));
        mem<u32>(a3 + 116) = P(a3 + 56);
      }
      else if ( i >= 1 )
      {
        mem<u32>(a3 + 112) = P(mem<u32>(a3 + 24));
        mem<u32>(a3 + 108) = P(mem<u32>(a2 + 8));
        mem<u32>(a3 + 116) = P(a3 + 72);
      }
      else
      {
        mem<u32>(a3 + 112) = P(mem<u32>(a3));
        mem<u32>(a3 + 108) = P(mem<u32>(a2));
        mem<u32>(a3 + 116) = P(a3 + 40);
      }
      v20 = mem<u32>(a3 + 132);
      if ( v20 == 1 )
      {
        do_src2(P((s32*)(a3 + 108)));
      }
      else if ( !v20 )
      {
        do_src1(P((s32*)(a3 + 108)));
      }
    }
    mem<u32>(a3 + 92) = P(mem<u32>(a3 + 124) % 0x1E0u);
    mem<u32>(a3 + 88) = P(mem<u32>(a3 + 120));
    mem<u8>(a3 + 36) = P(v10);
    return -2004287488;
  }
  return a1;
}

// 8022AF04 sndAuxCallbackPrepareChorus
s32 sndAuxCallbackPrepareChorus(s32 a1, s32 a2, s32 a3) {
    u32* v4 = nullptr;
    u32* v5 = nullptr;
    u32* v6 = nullptr;
    s32 v7 = 0;

  mem<u32>(a1) = salMalloc(0x1680u);
  if ( !mem<u32>(a1) )
    return 0;
  mem<u32>(a1 + 12) = P(mem<u32>(a1) + 1920);
  mem<u32>(a1 + 24) = P(mem<u32>(a1 + 12) + 1920);
  mem<u32>(a1 + 4) = P(mem<u32>(a1) + 640);
  mem<u32>(a1 + 16) = P(mem<u32>(a1 + 12) + 640);
  mem<u32>(a1 + 28) = P(mem<u32>(a1 + 24) + 640);
  mem<u32>(a1 + 8) = P(mem<u32>(a1) + 1280);
  mem<u32>(a1 + 20) = P(mem<u32>(a1 + 12) + 1280);
  mem<u32>(a1 + 32) = P(mem<u32>(a1 + 24) + 1280);
  v4 = P(mem<u32>(a1));
  v5 = P(mem<u32>(a1 + 12));
  v6 = P(mem<u32>(a1 + 24));
  v7 = 40;
  do
  {
    mem<u32>(v4) = 0;
    mem<u32>(v5) = 0;
    mem<u32>(v6) = 0;
    mem<u32>(v4 + (1)) = 0;
    mem<u32>(v5 + (1)) = 0;
    mem<u32>(v6 + (1)) = 0;
    mem<u32>(v4 + (2)) = 0;
    mem<u32>(v5 + (2)) = 0;
    mem<u32>(v6 + (2)) = 0;
    mem<u32>(v4 + (3)) = 0;
    mem<u32>(v5 + (3)) = 0;
    mem<u32>(v6 + (3)) = 0;
    mem<u32>(v4 + (4)) = 0;
    mem<u32>(v5 + (4)) = 0;
    mem<u32>(v6 + (4)) = 0;
    mem<u32>(v4 + (5)) = 0;
    mem<u32>(v5 + (5)) = 0;
    mem<u32>(v6 + (5)) = 0;
    mem<u32>(v4 + (6)) = 0;
    mem<u32>(v5 + (6)) = 0;
    mem<u32>(v6 + (6)) = 0;
    mem<u32>(v4 + (7)) = 0;
    v4 += 8;
    mem<u32>(v5 + (7)) = 0;
    v5 += 8;
    mem<u32>(v6 + (7)) = 0;
    v6 += 8;
    --v7;
  }
  while ( v7 );
  mem<u8>(a1 + 36) = 1;
  mem<u32>(a1 + 52) = 0;
  mem<u32>(a1 + 48) = 0;
  mem<u32>(a1 + 44) = 0;
  mem<u32>(a1 + 40) = 0;
  mem<u32>(a1 + 68) = 0;
  mem<u32>(a1 + 64) = 0;
  mem<u32>(a1 + 60) = 0;
  mem<u32>(a1 + 56) = 0;
  mem<u32>(a1 + 84) = 0;
  mem<u32>(a1 + 80) = 0;
  mem<u32>(a1 + 76) = 0;
  mem<u32>(a1 + 72) = 0;
  mem<u32>(a1 + 136) = 480;
  mem<u32>(a1 + 140) = 0;
  mem<u32>(a1 + 92) = P(320 - 32 * (mem<u32>(a1 + 144) - 5));
  mem<u32>(a1 + 88) = 0;
  mem<u32>(a1 + 92) = P((mem<u32>(a1 + 92) + 160 * ((u32)mem<u8>(a1 + 36) - 1)) % 0x1E0);
  mem<u32>(a1 + 104) = P((mem<u32>(a1 + 152) / 5u + 1) & 0xFFFFFFFE);
  mem<u32>(a1 + 100) = P(mem<u32>(a1 + 104) >> 1);
  mem<u32>(a1 + 96) = P((mem<u32>(a1 + 148) << 16) / (u32)(5 * mem<u32>(a1 + 104)));
  return 1;
}
