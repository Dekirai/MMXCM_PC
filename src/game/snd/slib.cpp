// slib.a: draft translation, see work/tools/dec2cpp.py.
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

// 802338D4 GetSdtInfo
s32 GetSdtInfo(u8* result, s32 a2, u32* a3, s32* a4) {
    alignas(8) u8 frame_[64] = {};  // original stack layout
    s16& v22 = *reinterpret_cast<s16*>(frame_ + 8);
    s16& v23 = *reinterpret_cast<s16*>(frame_ + 10);
    s16& v24 = *reinterpret_cast<s16*>(frame_ + 12);
    char& v25 = *reinterpret_cast<char*>(frame_ + 14);
    char& v26 = *reinterpret_cast<char*>(frame_ + 15);
    char& v27 = *reinterpret_cast<char*>(frame_ + 16);
    u8& v28 = *reinterpret_cast<u8*>(frame_ + 17);
    u8& v29 = *reinterpret_cast<u8*>(frame_ + 18);
    char& v30 = *reinterpret_cast<char*>(frame_ + 20);
    u8& v31 = *reinterpret_cast<u8*>(frame_ + 21);
    u8& v32 = *reinterpret_cast<u8*>(frame_ + 22);
    u8* v4 = nullptr;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    u8* i = nullptr;
    s32 v16 = 0;
    s32 j = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;

  v4 = P(result);
  if ( result )
  {
    v8 = 0;
    v9 = 0;
    v10 = 0;
    while ( v8 < a2 )
    {
      for ( i = &v4[v10]; ; i += 16 )
      {
        gc_memset(P((s32)&v22), 0, 18);
        if ( *i != 2 )
        {
          if ( *i >= 2u )
          {
            if ( *i < 4u )
            {
              v22 = (i[3] << 8) | i[2];
              v23 = (i[5] << 8) | i[4];
            }
          }
          else if ( *i )
          {
            v23 = set_hibyte(P(v23), i[1]);
            v11 = i[2];
            v26 = v11 & 0x7F;
            v22 |= (v11 >> 7) & 1;
            v12 = i[3];
            v25 = v12 & 0x1F;
            v22 |= (v12 >> 5) & 4 | (v12 >> 3) & 8 | v12 & 0x20;
            v13 = i[4];
            v27 = v13 & 0x7F;
            v22 |= (v13 >> 6) & 2;
            v28 = i[5];
            v29 = i[6];
            v14 = i[7];
            v30 = v14 & 0x3F;
            v22 |= (v14 >> 3) & 0x10;
            v24 = (i[9] << 8) | i[8];
            v31 = i[10];
            v32 = i[11];
          }
        }
        if ( (v22 & 4) == 0 )
          break;
        ++v9;
        v10 += 16;
      }
      ++v9;
      v10 += 16;
      ++v8;
    }
    v16 = 0;
    for ( j = 1; ; ++j )
    {
      gc_memset(P((s32)&v22), 0, 18);
      result = P(&v4[16 * v9 + 16 * v16]);
      if ( *result != 2 )
      {
        if ( *result >= 2u )
        {
          if ( *result < 4u )
          {
            v22 = (result[3] << 8) | result[2];
            v23 = (result[5] << 8) | result[4];
          }
        }
        else if ( *result )
        {
          v23 = set_hibyte(P(v23), result[1]);
          v18 = result[2];
          v26 = v18 & 0x7F;
          v22 |= (v18 >> 7) & 1;
          v19 = result[3];
          v25 = v19 & 0x1F;
          v22 |= (v19 >> 5) & 4 | (v19 >> 3) & 8 | v19 & 0x20;
          v20 = result[4];
          v27 = v20 & 0x7F;
          v22 |= (v20 >> 6) & 2;
          v28 = result[5];
          v29 = result[6];
          v21 = result[7];
          v30 = v21 & 0x3F;
          v22 |= (v21 >> 3) & 0x10;
          v24 = (result[9] << 8) | result[8];
          v31 = result[10];
          v32 = result[11];
        }
      }
      if ( (v22 & 4) == 0 )
        break;
      ++v16;
    }
    mem<u32>(a3) = P(v9);
    mem<s32>(a4) = P(j);
  }
  else
  {
    mem<u32>(a3) = -1;
    mem<s32>(a4) = -1;
  }
  return P(result);
}

// 80233F28 TransrateSEPackToSEREQ
s32 TransrateSEPackToSEREQ(u8* a1, s32 a2) {
    s32 result = 0;

  result = gc_memset(P(a2), 0, 18);
  if ( *a1 != 2 )
  {
    if ( *a1 >= 2u )
    {
      if ( *a1 < 4u )
      {
        mem<u16>(a2) = (a1[3] << 8) | a1[2];
        result = a1[5];
        mem<u16>(a2 + 2) = P(((u16)result << 8) | a1[4]);
      }
    }
    else if ( *a1 )
    {
      mem<u8>(a2 + 2) = P(a1[1]);
      mem<u16>(a2) |= ((s32)a1[2] >> 7) & 1;
      mem<u8>(a2 + 7) = P(a1[2] & 0x7F);
      mem<u16>(a2) |= ((s32)a1[3] >> 5) & 4;
      mem<u16>(a2) |= ((s32)a1[3] >> 3) & 8;
      mem<u16>(a2) |= a1[3] & 0x20;
      mem<u8>(a2 + 6) = P(a1[3] & 0x1F);
      mem<u16>(a2) |= ((s32)a1[4] >> 6) & 2;
      mem<u8>(a2 + 8) = P(a1[4] & 0x7F);
      mem<u8>(a2 + 9) = P(a1[5]);
      mem<u8>(a2 + 10) = P(a1[6]);
      mem<u8>(a2 + 12) = P(a1[7] & 0x3F);
      mem<u16>(a2) |= ((s32)a1[7] >> 3) & 0x10;
      result = a1[9];
      mem<u16>(a2 + 4) = P(((u16)result << 8) | a1[8]);
      mem<u8>(a2 + 13) = P(a1[10]);
      mem<u8>(a2 + 14) = P(a1[11]);
    }
  }
  return result;
}

// 802340AC ClearSlotStatus
s32 ClearSlotStatus(s32 result) {
  mem<u16>(result) = -1;
  mem<u32>(result + 4) = -1;
  mem<u32>(result + 8) = 0;
  mem<u16>(result + 16) = 1;
  mem<u8>(result + 18) = 0;
  mem<u8>(result + 19) = 0;
  mem<u8>(result + 20) = 0;
  mem<u8>(result + 21) = 0;
  mem<u8>(result + 22) = 0;
  mem<u8>(result + 23) = 0;
  mem<u16>(result + 24) = 0;
  mem<u8>(result + 26) = 0;
  mem<u16>(result + 28) = 0;
  mem<u8>(result + 30) = 127;
  mem<u8>(result + 31) = 64;
  mem<u8>(result + 32) = 64;
  return result;
}

// 80234110 Sound_OutputMode
s32 Sound_OutputMode(s16 a1) {
  G<s32>(0x805A2B9C) = P(a1);
  return P(CpCall_SndDriver(3473408, (s32)&G<s32>(0x805A2B94)));
}

// 80234144 Serch_PushARAM
s32 Serch_PushARAM() {
  return (u8)G<u8>(0x805A2568);
}

// 80234154 Stream_Span_Check_Stereo
s32 Stream_Span_Check_Stereo() {
  G<s32>(0x805A2BA0) = 0;
  G<s32>(0x805A2BA4) = 0;
  G<s32>(0x805A2BA8) = 0;
  G<s32>(0x805A2BAC) = 0;
  G<s32>(0x805A2BB0) = 0;
  G<s32>(0x805A2BB4) = 0;
  G<s32>(0x805A2BB8) = 0;
  G<s32>(0x805A2B9C) = 2;
  return (u8)*CpCall_SndDriver(3997696, (s32)&G<s32>(0x805A2B94));
}

// 802341B4 Stream_Pan_Check_Stereo
s32 Stream_Pan_Check_Stereo() {
  G<s32>(0x805A2BA0) = 0;
  G<s32>(0x805A2BA4) = 0;
  G<s32>(0x805A2BA8) = 0;
  G<s32>(0x805A2BAC) = 0;
  G<s32>(0x805A2BB0) = 0;
  G<s32>(0x805A2BB4) = 0;
  G<s32>(0x805A2BB8) = 0;
  G<s32>(0x805A2B9C) = 2;
  return byte2(*CpCall_SndDriver(3997696, (s32)&G<s32>(0x805A2B94)));
}

// 80234218 Stream_Vol_Check_Stereo
s32 Stream_Vol_Check_Stereo() {
  G<s32>(0x805A2BA0) = 0;
  G<s32>(0x805A2BA4) = 0;
  G<s32>(0x805A2BA8) = 0;
  G<s32>(0x805A2BAC) = 0;
  G<s32>(0x805A2BB0) = 0;
  G<s32>(0x805A2BB4) = 0;
  G<s32>(0x805A2BB8) = 0;
  G<s32>(0x805A2B9C) = 2;
  return (s16)hiword(*CpCall_SndDriver(3997696, (s32)&G<s32>(0x805A2B94)));
}

// 8023427C Stream_Vol_Check
s32 Stream_Vol_Check(s16 a1) {
  G<s32>(0x805A2BA0) = 0;
  G<s32>(0x805A2BA4) = 0;
  G<s32>(0x805A2BA8) = 0;
  G<s32>(0x805A2BAC) = 0;
  G<s32>(0x805A2BB0) = 0;
  G<s32>(0x805A2BB4) = 0;
  G<s32>(0x805A2BB8) = 0;
  G<s32>(0x805A2B9C) = P(a1);
  return (s16)hiword(*CpCall_SndDriver(3997696, (s32)&G<s32>(0x805A2B94)));
}

// 802342E0 Stream_Vol_Mono
s32 Stream_Vol_Mono(s32* result) {
  G<s32>(0x805A2B9C) = 0;
  G<s32>(0x805A2BA0) = 0;
  G<s32>(0x805A2BA4) = 0;
  G<s32>(0x805A2BA8) = 0;
  G<s32>(0x805A2BAC) = 0;
  G<s32>(0x805A2BB0) = 0;
  G<s32>(0x805A2BB4) = 0;
  G<s32>(0x805A2BB8) = 0;
  if ( G<s16>(0x805AC4F8) < 0 )
  {
    if ( G<s16>(0x805AC4F6) >= 0 )
    {
      G<s32>(0x805A2B9C) = 1;
      G<s32>(0x805A2BA0) = P(((s16)result << 8) | 0xFF00FF);
      return P(CpCall_SndDriver(2686976, (s32)&G<s32>(0x805A2B94)));
    }
  }
  else
  {
    G<s32>(0x805A2B9C) = 0;
    G<s32>(0x805A2BA0) = P(((s16)result << 8) | 0xFF00FF);
    return P(CpCall_SndDriver(2686976, (s32)&G<s32>(0x805A2B94)));
  }
  return P(result);
}

// 80234388 Stream_Vol_Stereo
s32 Stream_Vol_Stereo(s32* result) {
  if ( G<s16>(0x805AC4FA) >= 0 )
  {
    G<s32>(0x805A2BA4) = 0;
    G<s32>(0x805A2BA8) = 0;
    G<s32>(0x805A2BAC) = 0;
    G<s32>(0x805A2BB0) = 0;
    G<s32>(0x805A2BB4) = 0;
    G<s32>(0x805A2BB8) = 0;
    G<s32>(0x805A2B9C) = 2;
    G<s32>(0x805A2BA0) = P(((s16)result << 8) | 0xFF00FF);
    return P(CpCall_SndDriver(2686976, (s32)&G<s32>(0x805A2B94)));
  }
  return P(result);
}

// 80234400 Stream_Vol_All
s32 Stream_Vol_All(s16 a1) {
    f64 v2 = 0;

  v2 = a1 ^ 0x80000000;
  G<s32>(0x805A2B9C) = 2;
  G<s32>(0x805A2BA0) = P(((s16)(s32)(f32)(0.8f * (f32)((f64)(s32)(a1))) << 8) | 0xFF00FF);
  return P(CpCall_SndDriver(2686976, (s32)&G<s32>(0x805A2B94)));
}

// 8023447C Stream_Check
s32 Stream_Check(s16 a1) {
  G<s32>(0x805A2BA0) = 0;
  G<s32>(0x805A2BA4) = 0;
  G<s32>(0x805A2BA8) = 0;
  G<s32>(0x805A2BAC) = 0;
  G<s32>(0x805A2BB0) = 0;
  G<s32>(0x805A2BB4) = 0;
  G<s32>(0x805A2BB8) = 0;
  G<s32>(0x805A2B9C) = P(a1);
  return *CpCall_SndDriver(3735552, (s32)&G<s32>(0x805A2B94));
}

// 802344D8 Stream_Stop_All
s32* Stream_Stop_All() {
  G<s32>(0x805AC4EC) = 0;
  if ( (&g_frameCount)[0] )
  {
    G<s32>(0x805A2BA0) = 0;
    G<s32>(0x805A2BA4) = 0;
    G<s32>(0x805A2BA8) = 0;
    G<s32>(0x805A2BAC) = 0;
    G<s32>(0x805A2BB0) = 0;
    G<s32>(0x805A2BB4) = 0;
    G<s32>(0x805A2BB8) = 0;
    G<s32>(0x805A2B9C) = 0;
    CpCall_SndDriver(2621440, (s32)&G<s32>(0x805A2B94));
    while ( 1 )
    {
      G<s32>(0x805A2BA0) = 0;
      G<s32>(0x805A2BA4) = 0;
      G<s32>(0x805A2BA8) = 0;
      G<s32>(0x805A2BAC) = 0;
      G<s32>(0x805A2BB0) = 0;
      G<s32>(0x805A2BB4) = 0;
      G<s32>(0x805A2BB8) = 0;
      G<s32>(0x805A2B9C) = 0;
      if ( !*CpCall_SndDriver(3735552, (s32)&G<s32>(0x805A2B94)) )
        break;
      VIWaitForRetrace();
      VIWaitForRetrace();
    }
    G<s16>(0x805AC4F8) = -1;
  }
  G<s32>(0x805AC4EC) = 0;
  if ( (&g_frameCount)[0] )
  {
    G<s32>(0x805A2BA0) = 0;
    G<s32>(0x805A2BA4) = 0;
    G<s32>(0x805A2BA8) = 0;
    G<s32>(0x805A2BAC) = 0;
    G<s32>(0x805A2BB0) = 0;
    G<s32>(0x805A2BB4) = 0;
    G<s32>(0x805A2BB8) = 0;
    G<s32>(0x805A2B9C) = 1;
    CpCall_SndDriver(2621440, (s32)&G<s32>(0x805A2B94));
    while ( 1 )
    {
      G<s32>(0x805A2BA0) = 0;
      G<s32>(0x805A2BA4) = 0;
      G<s32>(0x805A2BA8) = 0;
      G<s32>(0x805A2BAC) = 0;
      G<s32>(0x805A2BB0) = 0;
      G<s32>(0x805A2BB4) = 0;
      G<s32>(0x805A2BB8) = 0;
      G<s32>(0x805A2B9C) = 1;
      if ( !*CpCall_SndDriver(3735552, (s32)&G<s32>(0x805A2B94)) )
        break;
      VIWaitForRetrace();
      VIWaitForRetrace();
    }
    G<s16>(0x805AC4F6) = -1;
    G<s32>(0x805AC4EC) = P((&g_frameCount)[0]);
  }
  G<s32>(0x805A2BA0) = 0;
  G<s32>(0x805A2BA4) = 0;
  G<s32>(0x805A2BA8) = 0;
  G<s32>(0x805A2BAC) = 0;
  G<s32>(0x805A2BB0) = 0;
  G<s32>(0x805A2BB4) = 0;
  G<s32>(0x805A2BB8) = 0;
  G<s32>(0x805A2B9C) = 2;
  CpCall_SndDriver(2621440, (s32)&G<s32>(0x805A2B94));
  while ( 1 )
  {
    G<s32>(0x805A2BA0) = 0;
    G<s32>(0x805A2BA4) = 0;
    G<s32>(0x805A2BA8) = 0;
    G<s32>(0x805A2BAC) = 0;
    G<s32>(0x805A2BB0) = 0;
    G<s32>(0x805A2BB4) = 0;
    G<s32>(0x805A2BB8) = 0;
    G<s32>(0x805A2B9C) = 2;
    if ( !*CpCall_SndDriver(3735552, (s32)&G<s32>(0x805A2B94)) )
      break;
    VIWaitForRetrace();
    VIWaitForRetrace();
    VIWaitForRetrace();
  }
  G<s16>(0x805AC4FA) = -1;
  G<s16>(0x805AC4F0) = 0;
  CpCall_SndDriver(3932160, 0);
  return CpCall_SndDriver(3932160, 0);
}

// 80234744 Stream_Stop_Mono
s32 Stream_Stop_Mono(s32 a1) {
    s16 v1 = 0;
    s32 v2 = 0;

  v1 = a1;
  v2 = a1 & ~(~(((s16)a1 - 2) | (2 - (s16)a1)) >> 31);
  if ( G<s32>(0x805AC4EC) == (&g_frameCount)[0] && (s16)a1 != 2 )
    return 1;
  G<s32>(0x805A2BA0) = 0;
  G<s32>(0x805A2BA4) = 0;
  G<s32>(0x805A2BA8) = 0;
  G<s32>(0x805A2BAC) = 0;
  G<s32>(0x805A2BB0) = 0;
  G<s32>(0x805A2BB4) = 0;
  G<s32>(0x805A2BB8) = 0;
  G<s32>(0x805A2B9C) = P((s16)v2);
  CpCall_SndDriver(2621440, (s32)&G<s32>(0x805A2B94));
  while ( 1 )
  {
    G<s32>(0x805A2BA0) = 0;
    G<s32>(0x805A2BA4) = 0;
    G<s32>(0x805A2BA8) = 0;
    G<s32>(0x805A2BAC) = 0;
    G<s32>(0x805A2BB0) = 0;
    G<s32>(0x805A2BB4) = 0;
    G<s32>(0x805A2BB8) = 0;
    G<s32>(0x805A2B9C) = P((s16)v2);
    if ( !*CpCall_SndDriver(3735552, (s32)&G<s32>(0x805A2B94)) )
      break;
    VIWaitForRetrace();
    VIWaitForRetrace();
  }
  if ( (u16)v2 )
    G<s16>(0x805AC4F6) = -1;
  else
    G<s16>(0x805AC4F8) = -1;
  if ( v1 != 2 )
    G<s32>(0x805AC4EC) = P((&g_frameCount)[0]);
  return 0;
}

// 8023487C Stream_FadeOut_Stereo
s32 Stream_FadeOut_Stereo(s32 a1) {
    s32* result = nullptr;

  G<s32>(0x805A2BA0) = 0;
  G<s32>(0x805A2BA4) = 0;
  G<s32>(0x805A2BA8) = 0;
  G<s32>(0x805A2BAC) = 0;
  G<s32>(0x805A2BB0) = 0;
  G<s32>(0x805A2BB4) = 0;
  G<s32>(0x805A2BB8) = 0;
  G<s32>(0x805A2B9C) = 2;
  result = P(CpCall_SndDriver(3735552, (s32)&G<s32>(0x805A2B94)));
  if ( mem<s32>(result) )
  {
    G<s32>(0x805A2BA8) = 0;
    G<s32>(0x805A2BAC) = 0;
    G<s32>(0x805A2BB0) = 0;
    G<s32>(0x805A2BB4) = 0;
    G<s32>(0x805A2BB8) = 0;
    G<s32>(0x805A2B9C) = 2;
    G<s32>(0x805A2BA0) = 2;
    G<s32>(0x805A2BA4) = P(a1);
    return P(CpCall_SndDriver(3080192, (s32)&G<s32>(0x805A2B94)));
  }
  return P(result);
}

// 8023493C Stream_Stop_Stereo
s32 Stream_Stop_Stereo() {
  G<s32>(0x805A2BA0) = 0;
  G<s32>(0x805A2BA4) = 0;
  G<s32>(0x805A2BA8) = 0;
  G<s32>(0x805A2BAC) = 0;
  G<s32>(0x805A2BB0) = 0;
  G<s32>(0x805A2BB4) = 0;
  G<s32>(0x805A2BB8) = 0;
  G<s32>(0x805A2B9C) = 2;
  CpCall_SndDriver(2621440, (s32)&G<s32>(0x805A2B94));
  while ( 1 )
  {
    G<s32>(0x805A2BA0) = 0;
    G<s32>(0x805A2BA4) = 0;
    G<s32>(0x805A2BA8) = 0;
    G<s32>(0x805A2BAC) = 0;
    G<s32>(0x805A2BB0) = 0;
    G<s32>(0x805A2BB4) = 0;
    G<s32>(0x805A2BB8) = 0;
    G<s32>(0x805A2B9C) = 2;
    if ( !*CpCall_SndDriver(3735552, (s32)&G<s32>(0x805A2B94)) )
      break;
    VIWaitForRetrace();
    VIWaitForRetrace();
    VIWaitForRetrace();
  }
  G<s16>(0x805AC4FA) = -1;
  G<s16>(0x805AC4F0) = 0;
  return -1;
}

// 80234A24 Stream_Start_Stereo
s32* Stream_Start_Stereo() {
  G<s32>(0x805A2BAC) = 0;
  G<s32>(0x805A2BB0) = 0;
  G<s32>(0x805A2BB4) = 0;
  G<s32>(0x805A2BB8) = 0;
  G<s32>(0x805A2B9C) = 2;
  G<s32>(0x805A2BA0) = 4214848;
  G<s32>(0x805A2BA4) = 0;
  G<s32>(0x805A2BA8) = 0;
  return CpCall_SndDriver(2555904, (s32)&G<s32>(0x805A2B94));
}

// 80234A90 Set_Stream_Status
s16 Set_Stream_Status(s16 result) {
  if ( result >= 0 )
  {
    if ( result )
    {
      if ( result == 1 )
      {
        G<s16>(0x805AC4F6) = -1;
      }
      else if ( result == 2 )
      {
        G<s16>(0x805AC4FA) = -1;
      }
    }
    else
    {
      G<s16>(0x805AC4F8) = -1;
    }
  }
  else
  {
    G<s16>(0x805AC4F8) = -1;
    G<s16>(0x805AC4F6) = -1;
    G<s16>(0x805AC4FA) = -1;
  }
  return result;
}

// 80234AEC Check_Stream_Status
s32 Check_Stream_Status(s16 a1) {
    s32 result = 0;
    bool v2 = 0;

  if ( !a1 )
    return G<s16>(0x805AC4F8);
  v2 = a1 == 1;
  result = G<s16>(0x805AC4FA);
  if ( v2 )
    return G<s16>(0x805AC4F6);
  return result;
}

// 80234B14 Stream_Load_Start_Stereo
s32 Stream_Load_Start_Stereo(s16 a1) {
    s32 v2 = 0;
    s32* result = nullptr;
    f64 v4 = 0;

  G<s32>(0x805A2BA0) = 0;
  G<s32>(0x805A2BA4) = 0;
  G<s32>(0x805A2BA8) = 0;
  G<s32>(0x805A2BAC) = 0;
  G<s32>(0x805A2BB0) = 0;
  G<s32>(0x805A2BB4) = 0;
  G<s32>(0x805A2BB8) = 0;
  G<s32>(0x805A2B9C) = 2;
  if ( g_gameMode == 4 )
  {
    v4 = g_bgmVolume ^ 0x80000000;
    v2 = ((s16)(s32)(f32)(0.75f * (f32)((f64)(s32)(g_bgmVolume))) << 8) | (mem<s8>((gc<u8>(0x803D48F0)) + 1 * (32 * a1 + 5)) << 16) | mem<s8>((gc<u8>(0x803D48F0)) + 1 * (32 * a1 + 4));
  }
  else
  {
    v2 = mem<s8>((gc<u8>(0x803D48F0)) + 1 * (32 * a1 + 4)) | (mem<s8>((gc<u8>(0x803D48F0)) + 1 * (32 * a1 + 5)) << 16) | ((s16)(s32)(f32)((f32)((f64)(s32)(g_bgmVolume)) * (f32)((f32)((f64)(s32)(mem<s16>((gc<u8>(0x803D48F0)) + 2 * (16 * a1 + 1)))) / 100.0f)) << 8);
  }
  G<s32>(0x805A2BA0) = P(v2);
  G<s32>(0x805A2BA4) = 0;
  G<s32>(0x805A2BA8) = 0;
  result = P(CpCall_SndDriver(2555904, (s32)&G<s32>(0x805A2B94)));
  G<s16>(0x805AC4FA) = a1;
  G<s16>(0x805AC4F4) = a1;
  G<s16>(0x805AC4F0) = 0;
  return P(result);
}

// 80234CB8 Stream_Start_Task_Mono
s32 Stream_Start_Task_Mono(s16 a1, s16 a2) {
    s32 v2 = 0;

  G<s32>(0x805A2BA4) = 0;
  G<s32>(0x805A2B9C) = 0;
  v2 = mem<s8>((gc<u8>(0x803D48F0)) + 1 * (32 * a1 + 4)) | (mem<s8>((gc<u8>(0x803D48F0)) + 1 * (32 * a1 + 5)) << 16) | (mem<s16>((gc<u8>(0x803D48F0)) + 2 * (16 * a1 + 1)) << 8);
  G<s32>(0x805A2BAC) = 0;
  G<s32>(0x805A2BB0) = 0;
  G<s32>(0x805A2BB4) = 0;
  G<s32>(0x805A2BB8) = 0;
  G<s32>(0x805A2B9C) = P(a2);
  G<s32>(0x805A2BA0) = P(v2);
  G<s32>(0x805A2BA4) = 0;
  G<s32>(0x805A2BA8) = 0;
  return P(CpCall_SndDriver(2555904, (s32)&G<s32>(0x805A2B94)));
}

// 80234D58 Stream_Load_Task_Wait
bool Stream_Load_Task_Wait(s16 a1) {
  G<s32>(0x805A2BA0) = 0;
  G<s32>(0x805A2BA4) = 0;
  G<s32>(0x805A2BA8) = 0;
  G<s32>(0x805A2BAC) = 0;
  G<s32>(0x805A2BB0) = 0;
  G<s32>(0x805A2BB4) = 0;
  G<s32>(0x805A2BB8) = 0;
  G<s32>(0x805A2B9C) = P(a1);
  return *CpCall_SndDriver(3866624, (s32)&G<s32>(0x805A2B94)) == 0;
}

// 80234DC0 Stream_Load_Task_Stereo
s32 Stream_Load_Task_Stereo(s16 a1) {
    char* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;

  if ( G<s16>(0x805AC4FA) == a1 )
    return -1;
  if ( G<s16>(0x805AC4FA) == -1 )
  {
    if ( G<s16>(0x805AC4F0) )
    {
      return -1;
    }
    else if ( G<s32>(0x805AC4EC) == (&g_frameCount)[0] )
    {
      return -2;
    }
    else
    {
      v2 = P((char*)(gc<u8>(0x803D48F0)) + 32 * a1);
      G<s32>(0x805A2B9C) = 0;
      v3 = mem<u32>(reinterpret_cast<u8*>(v2) + 8);
      G<s32>(0x805A2BA0) = 0;
      v4 = mem<u32>(reinterpret_cast<u8*>(v2) + 12);
      G<s16>(0x805AC4F0) = 1;
      G<s32>(0x805A2BAC) = 0;
      G<s32>(0x805A2BB0) = 0;
      G<s32>(0x805A2BB4) = 0;
      G<s32>(0x805A2BB8) = 0;
      G<s32>(0x805A2B9C) = 2;
      G<s32>(0x805A2BA0) = P(v3);
      G<s32>(0x805A2BA4) = P(v4);
      G<s32>(0x805A2BA8) = 1;
      CpCall_SndDriver(2424832, (s32)&G<s32>(0x805A2B94));
      G<s32>(0x805AC4EC) = P((&g_frameCount)[0]);
      return 0;
    }
  }
  else
  {
    G<s32>(0x805A2BA0) = 0;
    G<s32>(0x805A2BA4) = 0;
    G<s32>(0x805A2BA8) = 0;
    G<s32>(0x805A2BAC) = 0;
    G<s32>(0x805A2BB0) = 0;
    G<s32>(0x805A2BB4) = 0;
    G<s32>(0x805A2BB8) = 0;
    G<s32>(0x805A2B9C) = 2;
    CpCall_SndDriver(2621440, (s32)&G<s32>(0x805A2B94));
    while ( 1 )
    {
      G<s32>(0x805A2BA0) = 0;
      G<s32>(0x805A2BA4) = 0;
      G<s32>(0x805A2BA8) = 0;
      G<s32>(0x805A2BAC) = 0;
      G<s32>(0x805A2BB0) = 0;
      G<s32>(0x805A2BB4) = 0;
      G<s32>(0x805A2BB8) = 0;
      G<s32>(0x805A2B9C) = 2;
      if ( !*CpCall_SndDriver(3735552, (s32)&G<s32>(0x805A2B94)) )
        break;
      VIWaitForRetrace();
      VIWaitForRetrace();
      VIWaitForRetrace();
    }
    G<s16>(0x805AC4FA) = -1;
    G<s16>(0x805AC4F0) = 0;
    return -2;
  }
}

// 80234F78 Stream_Load_Task_Mono
s32 Stream_Load_Task_Mono(s16 a1) {
    s32 v2 = 0;
    s32 v3 = 0;

  if ( G<s32>(0x805AC4EC) == (&g_frameCount)[0] && g_gameMode != 4 )
    return -1;
  if ( G<s16>(0x805AC4F8) == -1 )
  {
    G<s16>(0x805AC4F8) = a1;
    v2 = 0;
  }
  else
  {
    if ( G<s16>(0x805AC4F6) != -1 )
      return -1;
    G<s16>(0x805AC4F6) = a1;
    v2 = 1;
  }
  G<s32>(0x805A2B9C) = 0;
  v3 = mem<s32>(gc<u8>(0x803D48F0) + 4 * (8 * a1 + 2));
  G<s32>(0x805A2BA4) = 0;
  G<s32>(0x805A2BAC) = 0;
  G<s32>(0x805A2BB0) = 0;
  G<s32>(0x805A2BB4) = 0;
  G<s32>(0x805A2BB8) = 0;
  G<s32>(0x805A2B9C) = P((s16)v2);
  G<s32>(0x805A2BA0) = P(v3);
  G<s32>(0x805A2BA8) = 1;
  CpCall_SndDriver(2424832, (s32)&G<s32>(0x805A2B94));
  G<s32>(0x805AC4EC) = P((&g_frameCount)[0]);
  return v2;
}

// 8023506C Se_Master_Vol
s32 Se_Master_Vol(s16 a1) {
  G<s32>(0x805A2BA4) = 0;
  G<s32>(0x805A2BA8) = 0;
  G<s32>(0x805A2BAC) = 0;
  G<s32>(0x805A2BB0) = 0;
  G<s32>(0x805A2BB4) = 0;
  G<s32>(0x805A2BB8) = 0;
  G<s32>(0x805A2B9C) = P(a1);
  G<s32>(0x805A2BA0) = 4;
  return P(CpCall_SndDriver(3276800, (s32)&G<s32>(0x805A2B94)));
}

// 802350CC Se_Pop
s32 Se_Pop() {
  CpCall_SndDriver(589824, 0);
  return (u8)G<u8>(0x805A2568);
}

// 80235100 set_samp
s32 set_samp(s32 a1, s32 a2, u8* a3) {
  G<s32>(0x805A2B9C) = 0;
  G<s32>(0x805A2BA0) = 0;
  G<s32>(0x805A2BA4) = 0;
  G<s32>(0x805A2BA8) = 0;
  G<s32>(0x805A2BAC) = 0;
  G<s32>(0x805A2BB0) = 0;
  G<s32>(0x805A2BB4) = 0;
  G<s32>(0x805A2BB8) = 0;
  strcpy(P(&G<u8>(0x805A2BD4)), P(a3));
  G<s32>(0x805A2C5C) = P(a1);
  G<s32>(0x805A2C74) = P(a2);
  G<s32>(0x805A2C64) = 0;
  G<s32>(0x805A2C7C) = 0;
  G<s16>(0x805A2C90) = mem<u16>(G<s32>(0x805A2C58) + 4);
  CpCall_SndDriver((u8)G<u8>(0x805A2568) | 0x60000, (s32)&G<u8>(0x805A2BD4));
  G<s32>(0x805A2B94) = P((u8)G<u8>(0x805A2568));
  G<s32>(0x805A2B9C) = 0x4000;
  return P(CpCall_SndDriver(0x80000, (s32)&G<s32>(0x805A2B94)));
}

// 802351D8 set_sdt
s32 set_sdt(s32 result, s32 a2) {
  G<s32>(0x805A2C68) = P(result);
  G<s32>(0x805A2C80) = P(a2);
  return result;
}

// 802351EC set_sdir
s32 set_sdir(s32 result, s32 a2) {
  G<s32>(0x805A2C60) = P(result);
  G<s32>(0x805A2C78) = P(a2);
  return result;
}

// 80235200 set_proj
s32 set_proj(s32 result, s32 a2) {
  G<s32>(0x805A2C58) = P(result);
  G<s32>(0x805A2C70) = P(a2);
  return result;
}

// 80235214 set_pool
s32 set_pool(s32 result, s32 a2) {
  G<s32>(0x805A2C54) = P(result);
  G<s32>(0x805A2C6C) = P(a2);
  return result;
}

// 80235228 Se_Off_Grp
s32 Se_Off_Grp(s16 a1) {
  G<s32>(0x805A2B9C) = 0;
  G<s32>(0x805A2BA0) = 0;
  G<s32>(0x805A2BA4) = 0;
  G<s32>(0x805A2BA8) = 0;
  G<s32>(0x805A2BAC) = 0;
  G<s32>(0x805A2BB0) = 0;
  G<s32>(0x805A2BB4) = 0;
  G<s32>(0x805A2BB8) = 0;
  if ( a1 )
  {
    if ( a1 == 1 )
    {
      G<s32>(0x805A2B9C) = 16711680;
    }
    else if ( a1 == 2 )
    {
      G<s32>(0x805A2B9C) = -16777216;
    }
    else
    {
      G<s32>(0x805A2B9C) = -1;
    }
  }
  else
  {
    G<s32>(0x805A2B9C) = 0xFFFF;
  }
  return P(CpCall_SndDriver(3801088, (s32)&G<s32>(0x805A2B94)));
}

// 802352CC Se_Off
s32 Se_Off(s16 a1, s16 a2) {
  G<s32>(0x805A2BA0) = 0;
  G<s32>(0x805A2BA4) = 0;
  G<s32>(0x805A2BA8) = 0;
  G<s32>(0x805A2BAC) = 0;
  G<s32>(0x805A2BB0) = 0;
  G<s32>(0x805A2BB4) = 0;
  G<s32>(0x805A2BB8) = 0;
  G<s32>(0x805A2B94) = P(a1);
  G<s32>(0x805A2B9C) = P(a2);
  return P(CpCall_SndDriver(2818048, (s32)&G<s32>(0x805A2B94)));
}

// 80235330 Se_Change
s32 Se_Change(s32 a1, s16 a2, s16 a3, s16 a4, s16 a5) {
  G<s32>(0x805A2B94) = P(a1);
  G<s32>(0x805A2BAC) = 0;
  G<s32>(0x805A2BB0) = 0;
  G<s32>(0x805A2BB4) = 0;
  G<s32>(0x805A2BB8) = 0;
  G<s32>(0x805A2B9C) = P(a2 | 0x200B0000);
  G<s32>(0x805A2BA0) = P(a4 | (a3 << 8));
  G<s32>(0x805A2BA4) = 255;
  G<s32>(0x805A2BA8) = P(a5 << 16);
  return P(CpCall_SndDriver(2752512, (s32)&G<s32>(0x805A2B94)));
}

// 802353BC Se_PanChange
s32 Se_PanChange(s32* result, s16 a2, f32* a3) {
    alignas(8) u8 frame_[128] = {};  // original stack layout
    f32& v14 = *reinterpret_cast<f32*>(frame_ + 8);
    Vec& v15 = *reinterpret_cast<Vec*>(frame_ + 12);
    s32& v16 = *reinterpret_cast<s32*>(frame_ + 24);
    s32& v18 = *reinterpret_cast<s32*>(frame_ + 76);
    s32& v20 = *reinterpret_cast<s32*>(frame_ + 84);
    s16 v4 = 0;
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    s16 v10 = 0;
    s16 v11 = 0;
    s16 v12 = 0;

  G<s32>(0x805A2B9C) = 0;
  v4 = (s16)result;
  G<s32>(0x805A2BA0) = 0;
  G<s32>(0x805A2BA4) = 0;
  G<s32>(0x805A2BA8) = 0;
  G<s32>(0x805A2BAC) = 0;
  G<s32>(0x805A2BB0) = 0;
  G<s32>(0x805A2BB4) = 0;
  G<s32>(0x805A2BB8) = 0;
  if ( a3 )
  {
    v15.x = mem<f32>(a3);
    v15.y = mem<f32>(a3 + (1));
    v6 = (f32)((f32)((f32)(mem<f32>(a3 + (2)) - g_plZ) * (f32)(mem<f32>(a3 + (2)) - g_plZ)) + (f32)((f32)((f32)(v15.x - g_plX) * (f32)(v15.x - g_plX)) + (f32)((f32)(v15.y - g_plY) * (f32)(v15.y - g_plY))));
    v15.z = mem<f32>(a3 + (2));
    if ( v6 > 0.0f )
    {
      v7 = __frsqrte(v6);
      v8 = 0.5 * v7 * -(v6 * (v7 * v7) - 3.0);
      v9 = 0.5 * v8 * -(v6 * (v8 * v8) - 3.0);
      v14 = v6 * (0.5 * v9 * -(v6 * (v9 * v9) - 3.0));
      v6 = v14;
    }
    PSMTXIdentity(P((Mtx *)v16));
    PSMTXInverse(P((Mtx *)&G<s32>(0x804A40A0)), P((Mtx *)v16));
    PSMTXMultVec(P((Mtx *)v16), P(&v15), P(&v15));
    G<s32>(0x805A2B9C) = P(a2 | 0x200B0000);
    v18 = (s32)(f32)(64.0f + (f32)(v15.x / 100.0f));
    v20 = (s32)(f32)(64.0f + (f32)(v15.z / -100.0f));
    v10 = v18;
    v11 = v20;
    if ( v6 < 16129.0f )
    {
      if ( v6 >= 2000.0f )
      {
        v20 = (s32)(f32)(127.0f - (f32)((f32)((f32)v6 - 2000.0f) / 127.0f));
        v12 = v20;
      }
      else
      {
        v12 = 127;
      }
    }
    else
    {
      G<s32>(0x805A2B9C) = P(a2 | 0x20080000);
      v12 = 0;
      v10 = 64;
      v11 = 0;
    }
    if ( v10 < 0 )
      v10 = 0;
    if ( v10 > 126 )
      v10 = 126;
    if ( v11 < 0 )
      v11 = 0;
    if ( v11 > 126 )
      v11 = 126;
    if ( v12 < 0 )
      v12 = 0;
    if ( v12 > 127 )
      v12 = 127;
    G<s32>(0x805A2B94) = P(v4);
    G<s32>(0x805A2BA0) = P(v10 | (v12 << 8));
    G<s32>(0x805A2BA4) = 255;
    G<s32>(0x805A2BA8) = P(v11 << 16);
    result = P(CpCall_SndDriver(2752512, (s32)&G<s32>(0x805A2B94)));
  }
  return P(result);
}

// 80235630 Se_On
void Se_On(s16 a1, s16 a2, f32* a3) {
    alignas(8) u8 frame_[128] = {};  // original stack layout
    f32& v14 = *reinterpret_cast<f32*>(frame_ + 8);
    s32& v15 = *reinterpret_cast<s32*>(frame_ + 12);
    Vec& v16 = *reinterpret_cast<Vec*>(frame_ + 16);
    s32& v17 = *reinterpret_cast<s32*>(frame_ + 28);
    s32& v19 = *reinterpret_cast<s32*>(frame_ + 84);
    s32& v21 = *reinterpret_cast<s32*>(frame_ + 92);
    f64 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    s16 v10 = 0;
    s16 v11 = 0;
    s16 v12 = 0;

  if ( !G<s32>(0x805AC4E8) )
    goto LABEL_28;
  G<s32>(0x805A2B9C) = 0;
  G<s32>(0x805A2BA0) = 0;
  G<s32>(0x805A2BA4) = 0;
  G<s32>(0x805A2BA8) = 0;
  G<s32>(0x805A2BAC) = 0;
  G<s32>(0x805A2BB0) = 0;
  G<s32>(0x805A2BB4) = 0;
  G<s32>(0x805A2BB8) = 0;
  if ( !a3 )
  {
    G<s32>(0x805A2B94) = P(a1);
    G<s32>(0x805A2B9C) = P(a2 | 0x80000000);
    G<s32>(0x805A2BA4) = 255;
    G<s32>(0x805A2BAC) = 0;
    CpCall_SndDriver(2752512, (s32)&G<s32>(0x805A2B94));
LABEL_23:
    if ( g_gameMode == 4 && ((u16)(a2 - 37) <= 1u || a2 == 71 || a2 == 72) )
    {
      G<s32>(0x805A2BAC) = 0;
      G<s32>(0x805A2BB0) = 0;
      G<s32>(0x805A2BB4) = 0;
      G<s32>(0x805A2BB8) = 0;
      G<s32>(0x805A2B94) = P(a1);
      G<s32>(0x805A2B9C) = P(a2 | 0x200B0000);
      G<s32>(0x805A2BA0) = 30784;
      G<s32>(0x805A2BA4) = 255;
      G<s32>(0x805A2BA8) = 0x400000;
      CpCall_SndDriver(2752512, (s32)&G<s32>(0x805A2B94));
    }
    goto LABEL_28;
  }
  v16.x = mem<f32>(a3);
  v16.y = mem<f32>(a3 + (1));
  v6 = (f32)((f32)((f32)(mem<f32>(a3 + (2)) - g_plZ) * (f32)(mem<f32>(a3 + (2)) - g_plZ)) + (f32)((f32)((f32)(v16.x - g_plX) * (f32)(v16.x - g_plX)) + (f32)((f32)(v16.y - g_plY) * (f32)(v16.y - g_plY))));
  v16.z = mem<f32>(a3 + (2));
  if ( v6 > 0.0f )
  {
    v7 = __frsqrte(v6);
    v8 = 0.5 * v7 * -(v6 * (v7 * v7) - 3.0);
    v9 = 0.5 * v8 * -(v6 * (v8 * v8) - 3.0);
    v14 = v6 * (0.5 * v9 * -(v6 * (v9 * v9) - 3.0));
    v6 = v14;
  }
  PSMTXIdentity(P((Mtx *)v17));
  PSMTXInverse(P((Mtx *)&G<s32>(0x804A40A0)), P((Mtx *)v17));
  PSMTXMultVec(P((Mtx *)v17), P(&v16), P(&v16));
  v19 = (s32)(f32)(64.0f + (f32)(v16.x / 100.0f));
  v21 = (s32)(f32)(64.0f + (f32)(v16.z / -100.0f));
  v10 = v19;
  v11 = v21;
  if ( v6 < 16129.0f )
  {
    if ( v6 >= 2000.0f )
    {
      v21 = (s32)(f32)(127.0f - (f32)((f32)((f32)v6 - 2000.0f) / 127.0f));
      v12 = v21;
    }
    else
    {
      v12 = 127;
    }
    if ( (v19 & 0x8000u) != 0 )
      v10 = 0;
    if ( v10 > 126 )
      v10 = 126;
    if ( v11 < 0 )
      v11 = 0;
    if ( v11 > 126 )
      v11 = 126;
    if ( v12 < 0 )
      v12 = 0;
    if ( v12 > 127 )
      v12 = 127;
    G<s32>(0x805A2B94) = P(a1);
    G<s32>(0x805A2B9C) = P(a2 | 0xA00B0000);
    G<s32>(0x805A2BA0) = P(v10 | (v12 << 8));
    G<s32>(0x805A2BA4) = 255;
    G<s32>(0x805A2BA8) = P(v11 << 16);
    G<s32>(0x805A2BAC) = P((s32)&v15);
    CpCall_SndDriver(2752512, (s32)&G<s32>(0x805A2B94));
    goto LABEL_23;
  }
LABEL_28:;
}

// 8023596C SoundInit
s32 SoundInit() {
    alignas(8) u8 frame_[32] = {};  // original stack layout
    char& v1 = *reinterpret_cast<char*>(frame_ + 8);

  OSInitAlarm();
  G<s32>(0x805A2B9C) = 10;
  G<s32>(0x805A2BA0) = 0x800000;
  G<s32>(0x805A2BA4) = P((s32)&v1);
  G<s32>(0x805A2BA8) = 3153952;
  G<s32>(0x805A2BAC) = 1;
  G<s32>(0x805A2BB0) = 0;
  G<s32>(0x805A2BB4) = 0;
  G<s32>(0x805A2BB8) = 1;
  CpCall_SndDriver(0x20000, (s32)&G<s32>(0x805A2B94));
  G<u8>(0x805A4788) = 0;
  G<f32>(0x805A4794) = 5.0f;
  G<f32>(0x805A479C) = 0.1f;
  G<f32>(0x805A4798) = 0.6f;
  G<f32>(0x805A478C) = 0.9f;
  G<f32>(0x805A47A0) = 0.0f;
  G<f32>(0x805A4790) = 0.5f;
  G<s32>(0x805A45B8) = 15;
  G<s32>(0x805A45BC) = 0;
  G<s32>(0x805A45C0) = 500;
  G<s32>(0x805A2B9C) = P((s32)sndAuxCallbackReverbHI);
  G<s32>(0x805A2BA0) = P((s32)sndAuxCallbackChorus);
  G<s32>(0x805A2BA4) = P((s32)&G<u8>(0x805A45C4));
  G<s32>(0x805A2BA8) = P((s32)&G<u8>(0x805A4528));
  G<s32>(0x805A2BAC) = 100;
  CpCall_SndDriver(2949120, (s32)&G<s32>(0x805A2B94));
  CpCall_SndDriver(2359296, 0);
  G<s32>(0x805A2B9C) = 127;
  G<s32>(0x805A2BA0) = 4;
  CpCall_SndDriver(3276800, (s32)&G<s32>(0x805A2B94));
  G<s16>(0x805AC4FA) = -1;
  G<s16>(0x805AC4F4) = -1;
  G<s16>(0x805AC4F8) = -1;
  G<s16>(0x805AC4F6) = -1;
  G<s16>(0x805AC4F0) = 0;
  return -1;
}
