// demoview.o: draft translation, see work/tools/dec2cpp.py.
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

// 800B6468 dv_get_item_data_on__FiP12ITEMGET_INFOi
s32 dv_get_item_data_on(s32 a1, u8* a2, s32 a3) {
    s32* v7 = nullptr;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 i = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 j = 0;
    s32 v14 = 0;
    s32 k = 0;
    s32 v16 = 0;
    f64 v17 = 0;
    s32 v18 = 0;
    f64 v19 = 0;
    s32 v20 = 0;
    f64 v21 = 0;
    s32 result = 0;

  v7 = P((gc<u8>(0x802BDD08) + 4 * (32 * a1)));
  v8 = 0;
  v9 = 0;
  for ( i = 0; i < 32; ++i )
  {
    v11 = mem<s32>(v7);
    if ( mem<s32>(v7) )
    {
      v12 = mem<u32>(v11 + 40);
      for ( j = 0; j < mem<s16>(v11 + 44); ++j )
      {
        if ( mem<u32>(v12) == 2 )
        {
          v14 = mem<u32>(v12 + 4);
          for ( k = 0; k < mem<s16>(v12 + 8); ++k )
          {
            if ( mem<u32>(v14) != -1 )
            {
              flag_on(mem<u16>(v14 + 16));
              if ( mem<u32>(v14 + 12) == 262158 )
              {
                at<f32>(a2, 4) = at<f32>(a2, 4) + 1.0f;
                if ( check_flag(mem<u16>(v14 + 16)) == 1 )
                {
                  at<f32>(a2, 12) = at<f32>(a2, 12) + 1.0f;
                }
                else if ( a3 == 1 && mem<u32>(v14 + 12) == 262158 )
                {
                  ++v8;
                }
              }
              else
              {
                mem<f32>(a2) = mem<f32>(a2) + 1.0f;
                if ( check_flag(mem<u16>(v14 + 16)) == 1 )
                {
                  at<f32>(a2, 8) = at<f32>(a2, 8) + 1.0f;
                  if ( a3 == 2 )
                    ++v8;
                  ++v9;
                }
              }
            }
            v14 += 20;
          }
        }
        v12 += 12;
      }
    }
    ++v7;
  }
  switch ( a1 )
  {
    case 2:
      v16 = 0;
      v17 = 1.0f;
      do
      {
        flag_on(v16 + 1468);
        if ( check_flag(v16 + 1468) )
          at<f32>(a2, 8) = at<f32>(a2, 8) + (f32)v17;
        ++v16;
        ++v9;
        ++v8;
        mem<f32>(a2) = mem<f32>(a2) + (f32)v17;
      }
      while ( v16 < 35 );
      flag_on(1531);
      if ( check_flag(1531) )
        at<f32>(a2, 12) = at<f32>(a2, 12) + 1.0f;
      at<f32>(a2, 4) = at<f32>(a2, 4) + 1.0f;
      flag_on(1532);
      if ( check_flag(1532) )
        at<f32>(a2, 8) = at<f32>(a2, 8) + 1.0f;
      mem<f32>(a2) = mem<f32>(a2) + 1.0f;
      flag_on(1533);
      if ( check_flag(1533) )
        at<f32>(a2, 8) = at<f32>(a2, 8) + 1.0f;
      mem<f32>(a2) = mem<f32>(a2) + 1.0f;
      flag_on(1534);
      if ( check_flag(1534) )
        at<f32>(a2, 8) = at<f32>(a2, 8) + 1.0f;
      v9 += 3;
      v8 += 4;
      mem<f32>(a2) = mem<f32>(a2) + 1.0f;
      break;
    case 4:
      v18 = 1383;
      v19 = 1.0f;
      do
      {
        flag_on(v18);
        mem<f32>(a2) = mem<f32>(a2) + (f32)v19;
        if ( check_flag(v18) )
          at<f32>(a2, 8) = at<f32>(a2, 8) + (f32)v19;
        ++v18;
        ++v8;
        ++v9;
      }
      while ( v18 < 1415 );
      break;
    case 7:
      v20 = 1461;
      v21 = 1.0f;
      do
      {
        flag_on(v20);
        mem<f32>(a2) = mem<f32>(a2) + (f32)v21;
        if ( check_flag(v20) )
          at<f32>(a2, 8) = at<f32>(a2, 8) + (f32)v21;
        ++v20;
        ++v8;
        ++v9;
      }
      while ( v20 < 1467 );
      break;
  }
  result = v8;
  if ( a3 == 3 )
    result = v9;
  return result;
}

// 800B67E8 one_check_help_flag__Fs
s32 one_check_help_flag(s16 a1) {
    u32 v3[9] = {};

  v3[0] = mem<s32>(gc<u8>(0x8026B4F8));
  v3[1] = mem<s32>(gc<u8>(0x8026B4FC));
  v3[2] = mem<s32>(gc<u8>(0x8026B500));
  v3[3] = mem<s32>(gc<u8>(0x8026B504));
  v3[4] = mem<s32>(gc<u8>(0x8026B508));
  v3[5] = mem<s32>(gc<u8>(0x8026B50C));
  v3[6] = mem<s32>(gc<u8>(0x8026B510));
  return check_flag(mem<u16>((u32)(v3) + 2 * (a1)))
      && (*((char*)&(&g_frameCount)[774] + (a1 >> 3) + (a1 < 0 && (a1 & 7) != 0)) & (1 << (rol32((a1 << 29) - ((u32)a1 >> 31), 3) + (a1 < 0)))) == 0;
}

// 800B68C8 see_check_help_flag__Fv
s32 see_check_help_flag() {
    s32 i = 0;
    u32 v3[11] = {};

  for ( i = 0; i < 14; ++i )
  {
    v3[0] = mem<s32>(gc<u8>(0x8026B4F8));
    v3[1] = mem<s32>(gc<u8>(0x8026B4FC));
    v3[2] = mem<s32>(gc<u8>(0x8026B500));
    v3[3] = mem<s32>(gc<u8>(0x8026B504));
    v3[4] = mem<s32>(gc<u8>(0x8026B508));
    v3[5] = mem<s32>(gc<u8>(0x8026B50C));
    v3[6] = mem<s32>(gc<u8>(0x8026B510));
    if ( check_flag(mem<u16>((u32)(v3) + 2 * ((s16)i))) && (*((char*)&(&g_frameCount)[774] + ((s16)i >> 3) + ((i & 0x8000u) != 0 && (i & 7) != 0)) & (1 << (rol32(((s16)i << 29) - ((u32)(s16)i >> 31), 3) + ((i & 0x8000u) != 0)))) == 0 )
    {
      return 1;
    }
  }
  return 0;
}

// 800B69DC help_flag_on__Fs
s32 help_flag_on(s16 a1) {
    s64 v1 = 0;
    char v2 = 0;
    char* v3 = nullptr;
    s32 result = 0;

  v1 = (s64)a1 << 29;
  v2 = rol32(v1 - ((u32)a1 >> 31), 3) + (a1 < 0);
  v3 = P((char*)&g_frameCount + (u32)((u64)(v1) >> 32) + (a1 < 0 && (a1 & 7) != 0));
  result = (u8)v3[3096];
  v3[3096] = result | (1 << v2);
  return result;
}

// 800B6A20 dv_check_flag__FPUlss
s32 dv_check_flag(u32* a1, s16 a2, s16 a3) {
  return (mem<u32>(a1 + ((s16)(a2 + a3) / 32)) & (1 << (rol32(((s16)(a2 + a3) << 27) - ((u32)(s16)(a2 + a3) >> 31), 5) + ((s16)(a2 + a3) < 0)))) != 0;
}

// 800B6A6C dv_flag_on__FPUlss
s32 dv_flag_on(u32* a1, s16 a2, s16 a3) {
    s32 v3 = 0;

  v3 = (s16)(a2 + a3);
  mem<u32>(a1 + (v3 / 32)) |= 1 << (rol32((v3 << 27) - ((u32)v3 >> 31), 5) + (v3 < 0));
  return (s32)a1;
}

// 800B6AAC open_target_data__Fi
s32 open_target_data(s32 a1) {
  if ( mem<s32>(gc<u8>(0x804A2060) + 4 * (a1 + 610)) )
  {
    switch ( a1 )
    {
      case 0:
        a1 = item_add(524303);
        break;
      case 1:
        a1 = item_add(524579);
        break;
      case 2:
        a1 = item_add(524578);
        break;
      case 3:
        a1 = item_add(524586);
        break;
      case 4:
        a1 = item_add(524505);
        break;
      case 5:
        a1 = item_add(524555);
        break;
      case 6:
        a1 = item_add(524583);
        break;
      case 7:
        a1 = item_add(524509);
        break;
      case 8:
        a1 = item_add(524290);
        break;
      case 9:
        G<s16>(0x804A2B3C) = 1;
        G<s16>(0x804A2B3E) = 1;
        G<s16>(0x804A2B40) = 1;
        G<s16>(0x804A2B42) = 1;
        G<s16>(0x804A2B44) = 1;
        G<s16>(0x804A2B46) = 1;
        break;
      case 10:
        G<s16>(0x804A2B48) = 1;
        G<s16>(0x804A2B4A) = 1;
        G<s16>(0x804A2B4C) = 1;
        G<s16>(0x804A2B4E) = 1;
        G<s16>(0x804A2B50) = 1;
        G<s16>(0x804A2B52) = 1;
        break;
      case 11:
        G<s16>(0x804A2B54) = 1;
        G<s16>(0x804A2B56) = 1;
        G<s16>(0x804A2B58) = 1;
        G<s16>(0x804A2B5A) = 1;
        G<s16>(0x804A2B5C) = 1;
        G<s16>(0x804A2B5E) = 1;
        break;
      case 12:
        a1 = item_add(524490);
        break;
      case 13:
        G<s16>(0x804A2B6C) = 1;
        G<s16>(0x804A2B6E) = 1;
        G<s16>(0x804A2B70) = 1;
        G<s16>(0x804A2B72) = 1;
        G<s16>(0x804A2B74) = 1;
        G<s16>(0x804A2B76) = 1;
        break;
      case 14:
        a1 = item_add(524491);
        break;
      case 15:
        a1 = item_add(524550);
        break;
      case 16:
        G<s16>(0x804A2B60) = 1;
        G<s16>(0x804A2B62) = 1;
        G<s16>(0x804A2B64) = 1;
        G<s16>(0x804A2B66) = 1;
        G<s16>(0x804A2B68) = 1;
        G<s16>(0x804A2B6A) = 1;
        break;
      case 17:
        a1 = item_add(524387);
        break;
      case 18:
        a1 = item_add(524302);
        break;
      case 19:
        a1 = item_add(524480);
        break;
      case 20:
        a1 = item_add(524576);
        break;
      case 21:
        a1 = item_add(524502);
        break;
      case 22:
        a1 = item_add(524543);
        break;
      case 23:
        a1 = item_add(524508);
        break;
      case 24:
        a1 = item_add(524301);
        break;
      case 25:
        a1 = item_add(524307);
        break;
      case 26:
        a1 = item_add(524542);
        break;
      case 27:
        a1 = item_add(524556);
        break;
      case 28:
        a1 = item_add(524292);
        break;
      case 29:
        a1 = item_add(524511);
        break;
      case 30:
        a1 = item_add(524510);
        break;
      case 31:
        a1 = item_add(524492);
        break;
      case 32:
        a1 = item_add(524493);
        break;
      case 33:
        a1 = item_add(524526);
        break;
      case 34:
        G<s16>(0x804A2B30) = 1;
        G<s16>(0x804A2B32) = 1;
        G<s16>(0x804A2B34) = 1;
        G<s16>(0x804A2B36) = 1;
        G<s16>(0x804A2B38) = 1;
        G<s16>(0x804A2B3A) = 1;
        break;
      case 35:
        a1 = item_add(524306);
        break;
      default:
        return a1;
    }
  }
  return a1;
}

// 800B6D9C check_target_data__Fi
s32 check_target_data(s32 a1) {
    alignas(8) u8 frame_[80] = {};  // original stack layout
    f32 (&v39)[2] = *reinterpret_cast<f32 (*)[2]>(frame_ + 8);
    f32& v40 = *reinterpret_cast<f32*>(frame_ + 16);
    u32 (&v41)[8] = *reinterpret_cast<u32 (*)[8]>(frame_ + 24);
    s16& v42 = *reinterpret_cast<s16*>(frame_ + 56);
    s32 v1 = 0;
    s32* v3 = nullptr;
    s32 v4 = 0;
    s32 result = 0;
    s32 i = 0;
    s32 v7 = 0;
    s16* v8 = nullptr;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s16* v13 = nullptr;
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
    u16* v24 = nullptr;
    s32 v25 = 0;
    s16* v26 = nullptr;
    s32 v27 = 0;
    s32 j = 0;
    s32 v29 = 0;
    s32 k = 0;
    s32 v31 = 0;
    s32 v32 = 0;
    s32 v33 = 0;
    s32 v34 = 0;
    s32 v35 = 0;
    s32 v36 = 0;
    s32 v37 = 0;
    s32 v38 = 0;

  v1 = 0;
  v3 = P((s32*)((char*)&G<u8>(0x804A29E8) + 4 * a1));
  v4 = mem<s32>(v3);
  v41[0] = mem<s32>(gc<u8>(0x8026B4C0));
  v41[1] = mem<s32>(gc<u8>(0x8026B4C4));
  v41[2] = mem<s32>(gc<u8>(0x8026B4C8));
  v41[3] = mem<s32>(gc<u8>(0x8026B4CC));
  v41[4] = mem<s32>(gc<u8>(0x8026B4D0));
  v41[5] = mem<s32>(gc<u8>(0x8026B4D4));
  v41[6] = mem<s32>(gc<u8>(0x8026B4D8));
  v41[7] = mem<s32>(gc<u8>(0x8026B4DC));
  v42 = mem<s16>(gc<u8>(0x8026B4E0));
  if ( v4 )
    return 2;
  gc_memset(P((s32)v39), 0, 16);
  switch ( a1 )
  {
    case 0:
      if ( (u32)&g_skipFrames < 0x20F580 )
        goto LABEL_109;
      mem<s32>(v3) = 2160000;
      result = 1;
      break;
    case 1:
      if ( (u32)&g_skipFrames < 0x5265C0 )
        goto LABEL_109;
      mem<s32>(v3) = 5400000;
      result = 1;
      break;
    case 2:
      if ( (u32)g_word21B8 < 0x32 )
        goto LABEL_109;
      mem<s32>(v3) = P(g_skipFrames);
      result = 1;
      break;
    case 3:
      if ( G<s32>(0x804A2A8C) + G<s32>(0x804A2A94) + G<s32>(0x804A2A9C) + G<s32>(0x804A2AA4) <= 100000 )
        goto LABEL_109;
      mem<s32>(v3) = P(g_skipFrames);
      result = 1;
      break;
    case 4:
      if ( G<s32>(0x804A2A90) < 40 )
        goto LABEL_109;
      mem<s32>(v3) = P(g_skipFrames);
      result = 1;
      break;
    case 5:
      if ( G<s32>(0x804A2A88) < 100 )
        goto LABEL_109;
      mem<s32>(v3) = P(g_skipFrames);
      result = 1;
      break;
    case 6:
      for ( i = 0; i < 93; ++i )
      {
        v7 = check_flag(i + 1250);
        v1 += v7;
      }
      if ( v1 < 50 )
        goto LABEL_109;
      mem<s32>(v3) = P(g_skipFrames);
      result = 1;
      break;
    case 7:
      if ( mem<s32>(gc<u8>(0x804A3760)) < 100 )
        goto LABEL_109;
      mem<s32>(v3) = P(g_skipFrames);
      result = 1;
      break;
    case 8:
      if ( mem<s32>(gc<u8>(0x804A3760)) < 500 )
        goto LABEL_109;
      mem<s32>(v3) = P(g_skipFrames);
      result = 1;
      break;
    case 9:
      if ( mem<s32>(gc<u8>(0x804A37B8)) + mem<s32>(gc<u8>(0x804A37BC)) + mem<s32>(gc<u8>(0x804A37C0)) + mem<s32>(gc<u8>(0x804A37C4)) + mem<s32>(gc<u8>(0x804A37C8)) + mem<s32>(gc<u8>(0x804A37CC)) + mem<s32>(gc<u8>(0x804A37D0)) < 100 )
        goto LABEL_109;
      mem<s32>(v3) = P(g_skipFrames);
      result = 1;
      break;
    case 10:
      if ( mem<s32>(gc<u8>(0x804A37B8)) + mem<s32>(gc<u8>(0x804A37BC)) + mem<s32>(gc<u8>(0x804A37C0)) + mem<s32>(gc<u8>(0x804A37C4)) + mem<s32>(gc<u8>(0x804A37C8)) + mem<s32>(gc<u8>(0x804A37CC)) + mem<s32>(gc<u8>(0x804A37D0)) < 500 )
        goto LABEL_109;
      mem<s32>(v3) = P(g_skipFrames);
      result = 1;
      break;
    case 11:
      if ( mem<s32>(gc<u8>(0x804A37B8)) + mem<s32>(gc<u8>(0x804A37BC)) + mem<s32>(gc<u8>(0x804A37C0)) + mem<s32>(gc<u8>(0x804A37C4)) + mem<s32>(gc<u8>(0x804A37C8)) + mem<s32>(gc<u8>(0x804A37CC)) + mem<s32>(gc<u8>(0x804A37D0)) < 1000 )
        goto LABEL_109;
      mem<s32>(v3) = P(g_skipFrames);
      result = 1;
      break;
    case 12:
      if ( mem<s32>(gc<u8>(0x804A37F0)) + mem<s32>(gc<u8>(0x804A37F4)) + mem<s32>(gc<u8>(0x804A37F8)) + mem<s32>(gc<u8>(0x804A37FC)) + mem<s32>(gc<u8>(0x804A3800)) + mem<s32>(gc<u8>(0x804A3804)) + mem<s32>(gc<u8>(0x804A3808)) < 100 )
        goto LABEL_109;
      mem<s32>(v3) = P(g_skipFrames);
      result = 1;
      break;
    case 13:
      if ( mem<s32>(gc<u8>(0x804A3820)) < 100 )
        goto LABEL_109;
      mem<s32>(v3) = P(g_skipFrames);
      result = 1;
      break;
    case 14:
      if ( mem<s32>(gc<u8>(0x804A3810)) < 100 )
        goto LABEL_109;
      mem<s32>(v3) = P(g_skipFrames);
      result = 1;
      break;
    case 15:
      if ( mem<s32>(gc<u8>(0x804A380C)) < 10000 )
        goto LABEL_109;
      mem<s32>(v3) = P(g_skipFrames);
      result = 1;
      break;
    case 16:
      if ( mem<s32>(gc<u8>(0x804A380C)) < 100000 )
        goto LABEL_109;
      mem<s32>(v3) = P(g_skipFrames);
      result = 1;
      break;
    case 17:
      mem<s32>(v3) = P(g_skipFrames);
      result = 1;
      break;
    case 18:
      mem<s32>(v3) = P(g_skipFrames);
      result = 1;
      break;
    case 19:
      if ( !g_word21BC )
        goto LABEL_109;
      mem<s32>(v3) = P(g_skipFrames);
      result = 1;
      break;
    case 20:
      mem<s32>(v3) = P(g_skipFrames);
      result = 1;
      break;
    case 21:
      v8 = P((s16*)(gc<u8>(0x80316C84)));
      v9 = 0;
      v10 = 19;
      do
      {
        v11 = mem<s16>(v8);
        v12 = (mem<s32>(gc<u8>(0x804A2060) + 4 * ((u32)((u64)mem<s16>(v8) >> 5) + 739 + (v11 < 0 && (v11 & 0x1F) != 0))) & (1 << (rol32((v11 << 27) - ((u32)v11 >> 31), 5) + (v11 < 0)))) != 0;
        v13 = P(v8 + 1);
        v14 = mem<s16>(v13);
        v15 = v1 + v12;
        v16 = (mem<s32>(gc<u8>(0x804A2060) + 4 * ((u32)((u64)mem<s16>(v13++) >> 5) + 739 + (v14 < 0 && (v14 & 0x1F) != 0))) & (1 << (rol32((v14 << 27) - ((u32)v14 >> 31), 5) + (v14 < 0)))) != 0;
        v17 = mem<s16>(v13);
        v1 = v15 + v16 + ((mem<s32>(gc<u8>(0x804A2060) + 4 * ((u32)((u64)mem<s16>(v13) >> 5) + 739 + (v17 < 0 && (v17 & 0x1F) != 0))) & (1 << (rol32((v17 << 27) - ((u32)v17 >> 31), 5) + (v17 < 0)))) != 0);
        v8 = P(v13 + 1);
        v9 += 2;
        --v10;
      }
      while ( v10 );
      if ( v1 != 57 )
        goto LABEL_109;
      mem<s32>(v3) = P(g_skipFrames);
      result = 1;
      break;
    case 22:
      v18 = 0;
      v19 = 17;
      do
      {
        v20 = (mem<s32>(gc<u8>(0x804A2060) + 4 * ((s16)(v18 + 50) / 32 + 739)) & (1 << (rol32(((s16)(v18 + 50) << 27) - ((u32)(s16)(v18 + 50) >> 31), 5) + ((s16)(v18 + 50) < 0)))) != 0;
        v21 = v18 + 1;
        v22 = v1 + v20;
        v23 = (mem<s32>(gc<u8>(0x804A2060) + 4 * ((s16)(v21 + 50) / 32 + 739)) & (1 << (rol32(((s16)(v21 + 50) << 27) - ((u32)(s16)(v21 + 50) >> 31), 5) + ((s16)(v21 + 50) < 0)))) != 0;
        ++v21;
        v1 = v22 + v23 + ((mem<s32>(gc<u8>(0x804A2060) + 4 * ((s16)(v21 + 50) / 32 + 739)) & (1 << (rol32(((s16)(v21 + 50) << 27) - ((u32)(s16)(v21 + 50) >> 31), 5) + ((s16)(v21 + 50) < 0)))) != 0);
        v18 = v21 + 1;
        --v19;
      }
      while ( v19 );
      if ( v1 != 51 )
        goto LABEL_109;
      mem<s32>(v3) = P(g_skipFrames);
      result = 1;
      break;
    case 23:
      v24 = P(v41);
      v25 = 17;
      do
      {
        v1 += (mem<s32>(gc<u8>(0x804A2060) + 4 * ((s16)(mem<u16>(v24) + 20) / 32 + 739)) & (1 << (rol32(((s16)(mem<u16>(v24) + 20) << 27) - ((u32)(s16)(mem<u16>(v24) + 20) >> 31), 5) + ((s16)(mem<u16>(v24) + 20) < 0)))) != 0;
        ++v24;
        --v25;
      }
      while ( v25 );
      if ( v1 != 17 )
        goto LABEL_109;
      mem<s32>(v3) = P(g_skipFrames);
      result = 1;
      break;
    case 24:
      v26 = P((s16*)&g_frameCount);
      v27 = 10;
      do
      {
        if ( mem<s16>(v26 + (1318)) > 0 )
          ++v1;
        if ( mem<s16>(v26 + (1319)) > 0 )
          ++v1;
        if ( mem<s16>(v26 + (1320)) > 0 )
          ++v1;
        if ( mem<s16>(v26 + (1321)) > 0 )
          ++v1;
        if ( mem<s16>(v26 + (1322)) > 0 )
          ++v1;
        if ( mem<s16>(v26 + (1323)) > 0 )
          ++v1;
        v26 += 6;
        --v27;
      }
      while ( v27 );
      if ( v1 != 60 )
        goto LABEL_109;
      mem<s32>(v3) = P(g_skipFrames);
      result = 1;
      break;
    case 25:
      mem<s32>(v3) = P(g_skipFrames);
      result = 1;
      break;
    case 26:
      gc_memset(P((s32)v39), 0, 16);
      for ( j = 0; j < 10; ++j )
        dv_get_item_data(j + 1, P((u8*)v39), 3);
      if ( v40 == v39[0] )
      {
        mem<s32>(v3) = P(g_skipFrames);
        result = 1;
      }
      else
      {
        v29 = 0;
        for ( k = 0; k < 10; ++k )
        {
          gc_memset(P((s32)v39), 0, 16);
          dv_get_item_data(k + 1, P((u8*)v39), 3);
          if ( v40 == v39[0] )
            ++v29;
        }
        if ( v29 != 10 )
          goto LABEL_109;
        mem<s32>(v3) = P(g_skipFrames);
        result = 1;
      }
      break;
    case 27:
      if ( G<s16>(0x804A2A86) != 120 )
        goto LABEL_109;
      mem<s32>(v3) = P(g_skipFrames);
      result = 1;
      break;
    case 28:
      v31 = 0;
      v32 = 50;
      do
      {
        v33 = (mem<s32>(gc<u8>(0x804A2060) + 4 * ((s16)(v31 + 200) / 32 + 739)) & (1 << (rol32(((s16)(v31 + 200) << 27) - ((u32)(s16)(v31 + 200) >> 31), 5) + ((s16)(v31 + 200) < 0)))) != 0;
        v34 = v31 + 1;
        v1 += v33 + ((mem<s32>(gc<u8>(0x804A2060) + 4 * ((s16)(v34 + 200) / 32 + 739)) & (1 << (rol32(((s16)(v34 + 200) << 27) - ((u32)(s16)(v34 + 200) >> 31), 5) + ((s16)(v34 + 200) < 0)))) != 0);
        v31 = v34 + 1;
        --v32;
      }
      while ( v32 );
      if ( v1 != 100 )
        goto LABEL_109;
      mem<s32>(v3) = P(g_skipFrames);
      result = 1;
      break;
    case 29:
      v35 = 0;
      v36 = 5;
      do
      {
        v37 = (mem<s32>(gc<u8>(0x804A2060) + 4 * ((s16)(v35 + 10) / 32 + 739)) & (1 << (rol32(((s16)(v35 + 10) << 27) - ((u32)(s16)(v35 + 10) >> 31), 5) + ((s16)(v35 + 10) < 0)))) != 0;
        v38 = v35 + 1;
        v1 += v37 + ((mem<s32>(gc<u8>(0x804A2060) + 4 * ((s16)(v38 + 10) / 32 + 739)) & (1 << (rol32(((s16)(v38 + 10) << 27) - ((u32)(s16)(v38 + 10) >> 31), 5) + ((s16)(v38 + 10) < 0)))) != 0);
        v35 = v38 + 1;
        --v36;
      }
      while ( v36 );
      if ( v1 != 10 )
        goto LABEL_109;
      mem<s32>(v3) = P(g_skipFrames);
      result = 1;
      break;
    case 30:
      mem<s32>(v3) = P(g_skipFrames);
      result = 1;
      break;
    case 31:
      if ( mem<s32>(v3) )
      {
        result = 2;
      }
      else
      {
        mem<s32>(v3) = P(g_skipFrames);
        result = 1;
      }
      break;
    case 32:
      if ( mem<s32>(v3) )
      {
        result = 2;
      }
      else
      {
        mem<s32>(v3) = P(g_skipFrames);
        result = 1;
      }
      break;
    case 33:
      if ( mem<s32>(v3) )
      {
        result = 2;
      }
      else
      {
        mem<s32>(v3) = P(g_skipFrames);
        result = 1;
      }
      break;
    case 34:
      if ( mem<s32>(v3) )
      {
        result = 2;
      }
      else
      {
        mem<s32>(v3) = P(g_skipFrames);
        result = 1;
      }
      break;
    case 35:
      if ( G<s32>(0x804A2AA8) < 100000 )
        goto LABEL_109;
      mem<s32>(v3) = P(g_skipFrames);
      result = 1;
      break;
    default:
LABEL_109:
      result = 0;
      break;
  }
  return result;
}

// 800B79B4 vender_flag_check__FPUlii
s32 vender_flag_check(u32* a1, s32 a2, s32 a3) {
    u32 v3 = 0;

  v3 = mem<u32>(a1 + ((a3 + 6 * a2) / 32)) & (1 << (rol32(((a3 + 6 * a2) << 27) - ((u32)(a3 + 6 * a2) >> 31), 5) + (a3 + 6 * a2 < 0)));
  return (-v3 | v3) >> 31;
}

// 800B79FC dv_get_item_data__FiP12ITEMGET_INFOi
s32 dv_get_item_data(s32 a1, u8* a2, s32 a3) {
    s32* v7 = nullptr;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 i = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 j = 0;
    s32 v14 = 0;
    s32 k = 0;
    s32 v16 = 0;
    f64 v17 = 0;
    s32 v18 = 0;
    f64 v19 = 0;
    s32 v20 = 0;
    f64 v21 = 0;
    s32 result = 0;

  v7 = P((gc<u8>(0x802BDD08) + 4 * (32 * a1)));
  v8 = 0;
  v9 = 0;
  for ( i = 0; i < 32; ++i )
  {
    v11 = mem<s32>(v7);
    if ( mem<s32>(v7) )
    {
      v12 = mem<u32>(v11 + 40);
      for ( j = 0; j < mem<s16>(v11 + 44); ++j )
      {
        if ( mem<u32>(v12) == 2 )
        {
          v14 = mem<u32>(v12 + 4);
          for ( k = 0; k < mem<s16>(v12 + 8); ++k )
          {
            if ( mem<u32>(v14) != -1 )
            {
              if ( mem<u32>(v14 + 12) == 262158 )
              {
                at<f32>(a2, 4) = at<f32>(a2, 4) + 1.0f;
                if ( check_flag(mem<u16>(v14 + 16)) == 1 )
                {
                  at<f32>(a2, 12) = at<f32>(a2, 12) + 1.0f;
                }
                else if ( a3 == 1 && mem<u32>(v14 + 12) == 262158 )
                {
                  ++v8;
                }
              }
              else
              {
                mem<f32>(a2) = mem<f32>(a2) + 1.0f;
                if ( check_flag(mem<u16>(v14 + 16)) == 1 )
                {
                  at<f32>(a2, 8) = at<f32>(a2, 8) + 1.0f;
                  if ( a3 == 2 )
                    ++v8;
                  ++v9;
                }
              }
            }
            v14 += 20;
          }
        }
        v12 += 12;
      }
    }
    ++v7;
  }
  switch ( a1 )
  {
    case 2:
      v16 = 0;
      v17 = 1.0f;
      do
      {
        if ( check_flag(v16 + 1468) )
          at<f32>(a2, 8) = at<f32>(a2, 8) + (f32)v17;
        ++v16;
        ++v9;
        ++v8;
        mem<f32>(a2) = mem<f32>(a2) + (f32)v17;
      }
      while ( v16 < 35 );
      if ( check_flag(1531) )
        at<f32>(a2, 12) = at<f32>(a2, 12) + 1.0f;
      at<f32>(a2, 4) = at<f32>(a2, 4) + 1.0f;
      if ( check_flag(1532) )
        at<f32>(a2, 8) = at<f32>(a2, 8) + 1.0f;
      mem<f32>(a2) = mem<f32>(a2) + 1.0f;
      if ( check_flag(1533) )
        at<f32>(a2, 8) = at<f32>(a2, 8) + 1.0f;
      mem<f32>(a2) = mem<f32>(a2) + 1.0f;
      if ( check_flag(1534) )
        at<f32>(a2, 8) = at<f32>(a2, 8) + 1.0f;
      v9 += 3;
      v8 += 4;
      mem<f32>(a2) = mem<f32>(a2) + 1.0f;
      break;
    case 4:
      v18 = 1383;
      v19 = 1.0f;
      do
      {
        mem<f32>(a2) = mem<f32>(a2) + (f32)v19;
        if ( check_flag(v18) )
          at<f32>(a2, 8) = at<f32>(a2, 8) + (f32)v19;
        ++v18;
        ++v8;
        ++v9;
      }
      while ( v18 < 1415 );
      break;
    case 7:
      v20 = 1461;
      v21 = 1.0f;
      do
      {
        mem<f32>(a2) = mem<f32>(a2) + (f32)v21;
        if ( check_flag(v20) )
          at<f32>(a2, 8) = at<f32>(a2, 8) + (f32)v21;
        ++v20;
        ++v8;
        ++v9;
      }
      while ( v20 < 1467 );
      break;
  }
  result = v8;
  if ( a3 == 3 )
    result = v9;
  return result;
}

// 800B7D38 one_figure__FP7task_st
void one_figure(task_st* t) {
    s32 result = 0;
    char* str__FPce = nullptr;
    char* v5 = nullptr;
    char* v6 = nullptr;
    s32 v7 = 0;
    s32 v8 = 0;
    char* v9 = nullptr;
    f64 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    u64 v14 = 0;
    u64 v15 = 0;
    f64 v17 = 0;
    f64 v18 = 0;
    f64 v19 = 0;
    f64 v20 = 0;
    f64 v21 = 0;
    f64 v22 = 0;

  if ( !G<u8>(0x805ABDBC) )
  {
    G<s32>(0x805ABDB8) = 0;
    G<u8>(0x805ABDBC) = 1;
  }
  if ( !G<u8>(0x805ABDC4) )
  {
    G<s32>(0x805ABDC0) = 0;
    G<u8>(0x805ABDC4) = 1;
  }
  if ( !G<u8>(0x805ABDCC) )
  {
    G<s32>(0x805ABDC8) = 0;
    G<u8>(0x805ABDCC) = 1;
  }
  if ( (g_pad[1].held & 8) != 0 )
  {
    G<s32>(0x805ABDC0) -= 10;
  }
  else if ( (g_pad[1].held & 4) != 0 )
  {
    G<s32>(0x805ABDC0) += 10;
  }
  else if ( (g_pad[1].held & 1) != 0 )
  {
    G<s32>(0x805ABDB8) -= 10;
  }
  else if ( (g_pad[1].held & 2) != 0 )
  {
    G<s32>(0x805ABDB8) += 10;
  }
  else if ( (g_pad[1].held & 0x40) != 0 )
  {
    --G<s32>(0x805ABDC8);
  }
  else if ( (g_pad[1].held & 0x20) != 0 )
  {
    ++G<s32>(0x805ABDC8);
  }
  if ( !G<u8>(0x805ABDD4) )
  {
    G<s32>(0x805ABDD0) = 0;
    G<u8>(0x805ABDD4) = 1;
  }
  result = (s32)g_pad[0].held;
  if ( (g_pad[1].trig & 0x100) != 0 )
    G<s32>(0x805ABDD0) = P(G<s32>(0x805ABDD0) == 0);
  if ( G<s32>(0x805ABDD0) == 1 )
  {
    str__FPce = P((char*)make_str("  x   = %d", G<s32>(0x805ABDB8)));
    print_dfont(24, 24, P(str__FPce), 0xFFFFFFFF, 17, 4);
    v5 = P((char*)make_str("  y   = %d", G<s32>(0x805ABDC0)));
    print_dfont(24, 48, P(v5), 0xFFFFFFFF, 17, 4);
    v6 = P((char*)make_str("scale = %d", G<s32>(0x805ABDC8)));
    print_dfont(24, 72, P(v6), 0xFFFFFFFF, 17, 4);
  }
  v7 = (s8)t->at<u8>(24);
  if ( v7 == 2 )
  {
    t->at<u32>(32) += 25;
    if ( t->at<s32>(32) > 255 )
      t->at<u32>(32) = 255;
    v8 = t->at<u32>(32);
    t->at<u32>(284) = P(v8);
    t->at<u32>(260) = P(v8);
    ++t->at<u16>(46);
    unit_matrix(P(&t->at<u8>(104)));
    set_win_camera(P(&t->at<u8>(104)), 511.0f);
    v9 = P((char*)(gc<u8>(0x80315650)) + 32 * t->at<s16>(52));
    v17 = (mem<s16>(reinterpret_cast<u8*>(v9) + 18) + mem<s16>(reinterpret_cast<u8*>(v9) + 20)) ^ 0x80000000;
    v10 = (f32)(0.5f * (f32)((f32)((f32)((f64)(s32)((mem<s16>(reinterpret_cast<u8*>(v9) + 18) + mem<s16>(reinterpret_cast<u8*>(v9) + 20)))) * 0.5f) / 100.0f));
    unit_matrix(P(&t->at<u8>(56)));
    v11 = 32 * t->at<s16>(52);
    trans_matrix( (f32)((f64)(s32)(mem<s16>((char*)(gc<u8>(0x8031565C)) + v11))), (f32)((f64)(s32)(mem<s16>((char*)(gc<u8>(0x8031565E)) + v11))), (f32)((f64)(s32)(mem<s16>((char*)(gc<u8>(0x80315660)) + v11))), P(&t->at<u8>(56)));
    v18 = G<s32>(0x805ABDC8) ^ 0x80000000;
    scale_matrix( (f32)((f32)v10 + (f32)((f32)((f64)(s32)(G<s32>(0x805ABDC8))) / 100.0f)), (f32)((f32)v10 + (f32)((f32)((f64)(s32)(G<s32>(0x805ABDC8))) / 100.0f)), (f32)((f32)v10 + (f32)((f32)((f64)(s32)(G<s32>(0x805ABDC8))) / 100.0f)), P(&t->at<u8>(56)));
    v19 = (t->at<s16>(46) << 16) ^ 0x80000000;
    rot_y_matrix((s32)(((f64)(s32)((t->at<s16>(46) << 16))) / 360.0), P(&t->at<u8>(56)));
    v12 = 32 * t->at<s16>(52);
    trans_matrix( (f32)((f64)(s32)(-mem<s16>((char*)(gc<u8>(0x8031565C)) + v12))), (f32)((f64)(s32)(-mem<s16>((char*)(gc<u8>(0x8031565E)) + v12))), (f32)((f64)(s32)(-mem<s16>((char*)(gc<u8>(0x80315660)) + v12))), P(&t->at<u8>(56)));
    v13 = 32 * t->at<s16>(52);
    v22 = mem<s16>((char*)(gc<u8>(0x8031565E)) + v13) ^ 0x80000000;
    v21 = G<s32>(0x805ABDC0) ^ 0x80000000;
    v20 = (G<s32>(0x805ABDB8) + mem<s16>((char*)(gc<u8>(0x8031565C)) + v13)) ^ 0x80000000;
    trans_matrix( (f32)((f64)(s32)((G<s32>(0x805ABDB8) + mem<s16>((char*)(gc<u8>(0x8031565C)) + v13)))), (f32)((f32)((f64)(s32)(G<s32>(0x805ABDC0))) + (f32)((f32)((f64)(s32)(mem<s16>((char*)(gc<u8>(0x8031565E)) + v13))) - 50.0f)), (f32)((f64)(s32)((mem<s16>((char*)(gc<u8>(0x80315660)) + v13) + G<s32>(0x805ABDC8) + 1000))), P(&t->at<u8>(56)));
    v14 = name2id(P(mem<u32>((u32)((gc<u8>(0x80315650))) + 4 * (8 * t->at<s16>(52) + 7))));
    disp_obj(P(&t->at<u8>(56)), v14, 0xFFFFFFFF, -17, 13);
    unit_matrix(P(&t->at<u8>(152)));
    trans_matrix(0.0f, 0.0f, 500.0f, P(&t->at<u8>(152)));
    v15 = name2id("white");
    disp_free_poly(P(&t->at<u8>(200)), 1, P(&t->at<u8>(152)), v15, 3, 6, -19);
    result = t->at<u32>(40);
    if ( mem<u8>(result) == 1 )
    {
      ++t->at<u8>(24);
    }
  }
  else if ( v7 >= 2 )
  {
    if ( v7 < 4 )
    {
      mem<u8>(t->at<u32>(40)) = 2;
      kill_task(P(t));
    }
  }
  else if ( t->at<u8>(24) )
  {
    if ( v7 >= 0 )
    {
      t->at<u32>(32) += 25;
      if ( t->at<s32>(32) > 255 )
        t->at<u32>(32) = 255;
      result = arc_sync(0);
      if ( !result )
      {
        unit_matrix(P(&t->at<u8>(104)));
        set_win_camera(P(&t->at<u8>(104)), 511.0f);
        ++t->at<u8>(24);
      }
    }
  }
  else
  {
    make_arc_tbl(0, g_word21CE, P(mem<u32>((u32)((gc<u8>(0x80315650))) + 4 * (8 * t->at<s16>(52) + 6))));
    make_arc_tbl(1, 99, nullptr);
    load_arc(0);
    t->at<u32>(32) = 0;
    ++t->at<u8>(24);
    G<s32>(0x805ABDC8) = 0;
    G<s32>(0x805ABDC0) = 0;
    G<s32>(0x805ABDB8) = 0;
  }
  return;
}

// 800B8398 make_one_figure__FP7task_stiiPc
s32 make_one_figure(task_st* t, s32 a2, s32 a3, const char* a4) {
    u8* task__FPFP7task_st_vP7task_stUl = nullptr;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;

  task__FPFP7task_st_vP7task_stUl = P((u8*)make_task( one_figure, P(t), 0x242A0000u));
  unit_matrix(P((u8*)(task__FPFP7task_st_vP7task_stUl + 56)));
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 40) = P(a4);
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 44) = 0;
  v8 = -2000.0f;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 46) = 0;
  v9 = 0.0f;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 48) = P(a2);
  v10 = 2000.0f;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 50) = P(a3);
  v11 = 40.0f;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 52) = P(mem<s16>(gc<u8>(0x80316910) + 2 * (6 * a2 + a3)));
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 24) = 0;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 25) = 0;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 200) = v8;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 204) = v8;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 280) = v9;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 256) = v9;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 232) = v9;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 208) = v9;
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 284) = 0;
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 260) = 0;
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 236) = 0;
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 212) = 0;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 216) = v9;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 220) = v9;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 224) = v10;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 228) = v8;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 240) = v11;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 244) = v9;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 248) = v8;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 252) = v10;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 264) = v9;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 268) = v11;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 272) = v10;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 276) = v10;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 288) = v11;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 292) = v11;
  unit_matrix(P((u8*)(task__FPFP7task_st_vP7task_stUl + 152)));
  { trans_matrix( 0.0f, 0.0f, 2000.0f, P((u8*)(task__FPFP7task_st_vP7task_stUl + 152))); return 0; }
}

// 800B84CC sw_disp_spkazu__Fiiiii
s32 sw_disp_spkazu_demoview(s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    alignas(8) u8 frame_[136] = {};  // original stack layout
    char (&v12)[32] = *reinterpret_cast<char (*)[32]>(frame_ + 8);
    s16 v5 = 0;
    s16 v6 = 0;
    u32 v8 = 0;
    s16 v9 = 0;
    char* v10 = nullptr;
    s32 i = 0;

  v5 = a2;
  v6 = a3;
  v8 = -1;
  switch ( a5 )
  {
    case -4:
      v8 = 16578815;
      break;
    case -3:
      v8 = -16743681;
      break;
    case -7:
      v8 = 2021161215;
      break;
  }
  switch ( a4 )
  {
    case 1:
      a1 = sprintf(P(v12), "%d", a1);
      break;
    case 2:
      a1 = sprintf(P(v12), "%2d", a1);
      break;
    case 3:
      a1 = sprintf(P(v12), "%3d", a1);
      break;
    case 4:
      a1 = sprintf(P(v12), "%4d", a1);
      break;
    case 5:
      a1 = sprintf(P(v12), "%5d", a1);
      break;
    case 6:
      a1 = sprintf(P(v12), "%6d", a1);
      break;
    case 7:
      a1 = sprintf(P(v12), "%7d", a1);
      break;
    case 8:
      a1 = sprintf(P(v12), "%8d", a1);
      break;
    case 9:
      a1 = sprintf(P(v12), "%9d", a1);
      break;
    default:
      break;
  }
  v9 = v5;
  v10 = P(v12);
  for ( i = 0; i < a4; ++i )
  {
    a1 = *v10;
    if ( a1 >= 48 && *v10 <= 57 )
      disp_sprite(v9, v6, a1 + 47, v8, 18, 4, nullptr);
    ++v10;
    v9 += 13;
  }
  return a1;
}

// 800B868C vender_sys_pass__FP7task_st
void vender_sys_pass(task_st* t) {
    s32 v1 = 0;
    s32 v3 = 0;
    s16* v4 = nullptr;
    s32 v5 = 0;
    u64 v6 = 0;
    u64 v7 = 0;
    s32 v8 = 0;
    s16 v9 = 0;
    u64 v10 = 0;
    u32 a1 = reinterpret_cast<u32>(t);

  v1 = 0;
  v3 = (s8)mem<u8>(a1 + 24);
  if ( v3 == 1 )
  {
    v8 = mem<u32>(a1 + 16);
    if ( v8 == 1 )
    {
      g_plMode = 2;
      g_plStep = 0;
      make_pwvender(P(a1));
      mem<u32>(t->at<u32>(12) + 16) = 1;
      return kill_task(P(t));
    }
    if ( v8 < 100 )
      return;
    goto LABEL_31;
  }
  if ( v3 >= 1 )
  {
    if ( v3 >= 3 )
      return;
    v8 = mem<u32>(a1 + 16);
    if ( v8 == 1 )
    {
      g_plMode = 0;
      g_plStep = 0;
      mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
      return kill_task(P(a1));
    }
    if ( v8 < 100 )
      return;
LABEL_31:
    v9 = v8 - 100;
    mem<u32>(a1 + 16) = 0;
    v10 = name2id("kaiwa02");
    return make_kaiwawin(v10, v9, P(t));
  }
  if ( v3 >= 0 )
  {
    mem<u32>(a1 + 16) = 0;
    v4 = P((s16*)&g_frameCount);
    v5 = 2;
    do
    {
      if ( mem<s16>(v4 + (1420)) > 0 )
        ++v1;
      if ( mem<s16>(v4 + (1421)) > 0 )
        ++v1;
      if ( mem<s16>(v4 + (1422)) > 0 )
        ++v1;
      if ( mem<s16>(v4 + (1423)) > 0 )
        ++v1;
      if ( mem<s16>(v4 + (1424)) > 0 )
        ++v1;
      if ( mem<s16>(v4 + (1425)) > 0 )
        ++v1;
      v4 += 6;
      --v5;
    }
    while ( v5 );
    if ( v1 == 12 )
    {
      v6 = name2id("kaiwa02");
      make_kaiwawin(v6, 265, P(t));
      t->at<u8>(24) = 2;
    }
    else
    {
      v7 = name2id("kaiwa02");
      make_kaiwawin(v7, 253, P(t));
      ++t->at<u8>(24);
    }
  }
  return;
}

// 800B8888 vender_sys_02__FiP7task_st
s32 vender_sys_02(s32 a1, task_st* t) {
    alignas(8) u8 frame_[672] = {};  // original stack layout
    s16& v68 = *reinterpret_cast<s16*>(frame_ + 8);
    u32 (&v69)[5] = *reinterpret_cast<u32 (*)[5]>(frame_ + 12);
    u32 (&v70)[155] = *reinterpret_cast<u32 (*)[155]>(frame_ + 32);
    u8* v3 = nullptr;
    s32 result = 0;
    s16 v5 = 0;
    s16* v6 = nullptr;
    s16* v7 = nullptr;
    s16 v8 = 0;
    u64 v9 = 0;
    s16 v10 = 0;
    s16 i = 0;
    u64 v12 = 0;
    s16 v13 = 0;
    s16 v14 = 0;
    u8* v15 = nullptr;
    u64 v16 = 0;
    s32* v17 = nullptr;
    s32 v18 = 0;
    s16 v19 = 0;
    u8* v20 = nullptr;
    s32 v21 = 0;
    u64 v22 = 0;
    u64 v23 = 0;
    u64 v24 = 0;
    s32 v25 = 0;
    s32* v26 = nullptr;
    s32 v27 = 0;
    s32 v28 = 0;
    s16 v29 = 0;
    u64 v30 = 0;
    s32 v31 = 0;
    u64 v32 = 0;
    s32 v33 = 0;
    s32 v34 = 0;
    s32 v35 = 0;
    s32 v36 = 0;
    u32* v37 = nullptr;
    s32 v38 = 0;
    s32 v39 = 0;
    s32 v40 = 0;
    s32 v41 = 0;
    s32 v42 = 0;
    char v43 = 0;
    s32 v44 = 0;
    s32 v45 = 0;
    u64 v46 = 0;
    char* v47 = nullptr;
    s32* v48 = nullptr;
    s32* v49 = nullptr;
    s32 v50 = 0;
    s32 v51 = 0;
    s32 v52 = 0;
    s32 v53 = 0;
    s32 v54 = 0;
    s32 v55 = 0;
    u64 v56 = 0;
    s32 v57 = 0;
    s32* v58 = nullptr;
    s16 v59 = 0;
    s16 v60 = 0;
    u64 v61 = 0;
    s16 v62 = 0;
    s16 v63 = 0;
    s32 v64 = 0;
    s32 v65 = 0;
    s32 v66 = 0;
    u64 v67 = 0;

  v3 = P(&t->at<u8>(24));
  result = t->at<u8>(24);
  if ( (s8)result == 7 )
  {
    if ( t->at<u8>(30) == 2 )
    {
      g_plMode = 0;
      g_plStep = 0;
      mem<u32>(t->at<u32>(12) + 16) = 1;
      { kill_task(P(t)); return 0; }
    }
    return result;
  }
  if ( (s8)result >= 7 )
  {
    if ( (s8)result == 100 )
    {
      *v3 = ++result;
      t->child_done = 0;
      return result;
    }
    if ( (s8)result >= 100 )
    {
      if ( (s8)result != 102 )
      {
        if ( (s8)result < 102 && t->child_done == 1 )
        {
          t->at<u8>(30) = 1;
          result = *v3;
          *v3 = result + 1;
        }
        return result;
      }
    }
    else if ( (s8)result != 91 )
    {
      if ( (s8)result == 90 && t->child_done == 1 )
      {
        t->at<u8>(30) = 1;
        result = *v3;
        *v3 = result + 1;
      }
      return result;
    }
LABEL_186:
    mem<u32>(t->at<u32>(12) + 16) = 1;
    { kill_task(P(t)); return 0; }
  }
  if ( (s8)result == 3 )
  {
    v31 = 0;
    t->child_done = 0;
    if ( mem<s32>(gc<u8>(0x804A2C9C)) >= 2 )
    {
      v33 = 6 * (s8)t->at<u8>(28);
      v34 = 0;
      v35 = 0;
      v36 = 6 * (s8)v3[4];
      v69[0] = mem<s32>(gc<u8>(0x8026B4A8));
      v37 = P(v69);
      v69[1] = mem<s32>(gc<u8>(0x8026B4AC));
      v69[2] = mem<s32>(gc<u8>(0x8026B4B0));
      v69[3] = mem<s32>(gc<u8>(0x8026B4B4));
      v69[4] = mem<s32>(gc<u8>(0x8026B4B8));
      v70[0] = mem<s32>(gc<u8>(0x8026B4BC));
      v38 = 2;
      do
      {
        if ( (mem<s32>(gc<u8>(0x804A2060) + 4 * ((u32)((u64)v36 >> 5) + 734 + (v36 < 0 && (v36 & 0x1F) != 0))) & (1 << (rol32((v36 << 27) - ((u32)v36 >> 31), 5) + (v36 < 0)))) != 0 )
        {
          ++v31;
        }
        else
        {
          mem<u32>(v37++) = P(v35);
          ++v34;
        }
        v39 = v36 + 1;
        v40 = v35 + 1;
        if ( (mem<s32>(gc<u8>(0x804A2060) + 4 * (v39 / 32 + 734)) & (1 << (rol32((v39 << 27) - ((u32)v39 >> 31), 5) + (v39 < 0)))) != 0 )
        {
          ++v31;
        }
        else
        {
          mem<u32>(v37++) = P(v40);
          ++v34;
        }
        v41 = v39 + 1;
        v42 = v40 + 1;
        if ( (mem<s32>(gc<u8>(0x804A2060) + 4 * (v41 / 32 + 734)) & (1 << (rol32((v41 << 27) - ((u32)v41 >> 31), 5) + (v41 < 0)))) != 0 )
        {
          ++v31;
        }
        else
        {
          mem<u32>(v37++) = P(v42);
          ++v34;
        }
        v36 = v41 + 1;
        v35 = v42 + 1;
        --v38;
      }
      while ( v38 );
      if ( v31 != 6 && v34 )
      {
        if ( v34 == 1 )
          v44 = 0;
        else
          v44 = rand() % (v34 - 1);
        v45 = v69[v44];
        v43 = mem<u8>(gc<u8>(0x80316A3C) + 1 * (v33 + v45));
        mem<s32>(gc<u8>(0x804A2060) + 4 * ((v45 + v33) / 32 + 734)) |= 1 << (rol32( ((v45 + v33) << 27) - ((u32)(v45 + v33) >> 31), 5) + (v45 + v33 < 0));
      }
      else
      {
        v43 = -1;
      }
      v3[2] = v43;
      if ( (s8)v3[2] == -1 )
      {
        set_string_dic(0, 12, (s8)v3[4] + 60);
        v46 = name2id("kaiwa02");
        make_kaiwawin(v46, 266, P(t));
        *v3 = 101;
      }
      else
      {
        ++*v3;
        v47 = P((char*)&(&g_frameCount)[3 * (s8)v3[4]] + 2 * (s8)v3[2]);
        ++mem<u16>(reinterpret_cast<u8*>(v47) + 2636);
        mem<s32>(gc<u8>(0x804A2C9C)) -= 2;
        make_one_figure(P(t), (s8)v3[4], (s8)v3[2], P((char*)v3 + 6));
        v48 = P(v70);
        v49 = P((gc<u8>(0x8026A854)));
        v50 = (s16)mem<s16>(gc<u8>(0x80316910) + 2 * (6 * (s8)v3[4] + (s8)v3[2]));
        v51 = 75;
        do
        {
          v52 = mem<s32>(v49 + (1));
          v49 += 2;
          v53 = mem<s32>(v49);
          mem<s32>(v48 + (1)) = P(v52);
          v48 += 2;
          mem<s32>(v48) = P(v53);
          --v51;
        }
        while ( v51 );
        v68 = 0;
        if ( v50 >= 83 )
        {
          v55 = v70[v50 + 1] - 44;
          set_string_dic(0, 12, v55);
          get_dic(12, v55, P(&v68));
        }
        else
        {
          v54 = v70[v50 + 1];
          set_string_dic(0, 1, v54);
          get_dic(1, v54, P(&v68));
        }
        v56 = name2id("kaiwa02");
        make_kaiwawin(v56, 256, P(t));
        if ( v3[3] == 6 )
          *v3 = 6;
      }
    }
    else
    {
      v32 = name2id("kaiwa02");
      make_kaiwawin(v32, 267, P(t));
      *v3 = 101;
    }
    return result;
  }
  if ( (s8)result >= 3 )
  {
    if ( (s8)result == 5 )
    {
      *v3 = ++result;
      t->child_done = 0;
    }
    else if ( (s8)result >= 5 )
    {
      if ( t->child_done == 1 )
      {
        v62 = 0;
        t->at<u8>(30) = 1;
        result = (s32)&G<u8>(0x804A0000);
        v63 = 0;
        ++*v3;
        while ( v63 < 6 )
        {
          v64 = v63 + 6 * (s8)v3[4];
          v65 = v64 << 27;
          v66 = v64 / 32;
          result = (u32)v64 >> 31;
          if ( (mem<s32>(gc<u8>(0x804A2060) + 4 * (v66 + 734)) & (1 << (rol32(v65 - result, 5) + result))) != 0 )
            ++v62;
          ++v63;
        }
        if ( v62 == 6 )
        {
          *v3 = 90;
          t->child_done = 0;
          set_string_dic(0, 12, (s8)v3[4] + 60);
          v67 = name2id("kaiwa02");
          { make_kaiwawin(v67, 264, P(t)); return 0; }
        }
      }
    }
    else if ( t->child_done == 1 )
    {
      *v3 = result + 1;
      v57 = (s8)t->at<u8>(28);
      v58 = P(&(&g_frameCount)[3 * v57]);
      v59 = mem<s16>(reinterpret_cast<u8*>(v58) + 2636) > 0;
      if ( mem<s16>(reinterpret_cast<u8*>(v58) + 2638) > 0 )
        ++v59;
      if ( shiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (3 * v57 + 660))) > 0 )
        ++v59;
      if ( (s16)(mem<s32>(gc<u8>(0x804A2064) + 4 * (3 * v57 + 659))) > 0 )
        ++v59;
      result = (s32)&(&g_skipFrames)[3 * v57];
      if ( shiword(mem<s32>(gc<u8>(0x804A2064) + 4 * (3 * v57 + 660))) > 0 )
        ++v59;
      if ( mem<s16>(result + 2638) > 0 )
        ++v59;
      switch ( v59 )
      {
        case 1:
          v60 = 258;
          break;
        case 2:
          v60 = 259;
          break;
        case 3:
          v60 = 260;
          break;
        case 4:
          v60 = 261;
          break;
        case 5:
          v60 = 262;
          break;
        default:
          v60 = 263;
          set_string_dic(0, 12, v57 + 60);
          break;
      }
      if ( v3[3] == 6 )
      {
        *v3 = 6;
      }
      else
      {
        v61 = name2id("kaiwa02");
        { make_kaiwawin(v61, v60, P(t)); return 0; }
      }
    }
    return result;
  }
  if ( (s8)result == 1 )
  {
    result = t->child_done;
    if ( result > 0 )
    {
      v19 = 0;
      v20 = P(&t->at<u8>(24));
      t->child_done = 0;
      while ( v19 < 3 )
      {
        set_string_dic(v19, 12, at<s16>(v20, 20) + 60);
        v20 += 2;
        ++v19;
      }
      v21 = at<s16>(v3, 18);
      if ( v21 == 2 )
      {
        v23 = name2id("kaiwa02");
        make_kaiwawin(v23, 244, P(t));
      }
      else if ( v21 == 1 )
      {
        v22 = name2id("kaiwa02");
        make_kaiwawin(v22, 242, P(t));
      }
      else
      {
        v24 = name2id("kaiwa02");
        make_kaiwawin(v24, 246, P(t));
      }
      result = *v3;
      *v3 = result + 1;
    }
    return result;
  }
  if ( (s8)result >= 1 )
  {
    v25 = t->child_done;
    if ( v25 < 2 || v25 >= 5 )
    {
      if ( v25 != 5 )
      {
        if ( v25 >= 100 )
        {
          v28 = t->child_done - 100;
          t->child_done = 0;
          v29 = v28;
          v30 = name2id("kaiwa02");
          { make_kaiwawin(v30, v29, P(t)); return 0; }
        }
        return result;
      }
    }
    else
    {
      t->at<u8>(28) = P(mem<u16>(&t[2 * v25 + 40]));
      v26 = P(&(&g_frameCount)[3 * (s8)t->at<u8>(28)]);
      v27 = mem<s16>(reinterpret_cast<u8*>(v26) + 2636) > 0;
      if ( mem<s16>(reinterpret_cast<u8*>(v26) + 2638) > 0 )
        ++v27;
      if ( shiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (3 * (s8)t->at<u8>(28) + 660))) > 0 )
        ++v27;
      if ( (s16)(mem<s32>(gc<u8>(0x804A2064) + 4 * (3 * (s8)t->at<u8>(28) + 659))) > 0 )
        ++v27;
      if ( shiword(mem<s32>(gc<u8>(0x804A2064) + 4 * (3 * (s8)t->at<u8>(28) + 660))) > 0 )
        ++v27;
      if ( (s16)(mem<s32>(gc<u8>(0x804A2068) + 4 * (3 * (s8)t->at<u8>(28) + 659))) > 0 )
        ++v27;
      t->at<u8>(27) = P(v27);
      ++*v3;
      result = t->at<s16>(42);
      if ( (result != 2 || t->child_done != 4) && (result != 1 || t->child_done != 3) )
        return result;
    }
    goto LABEL_186;
  }
  if ( (result & 0x80u) == 0 )
  {
    g_plMode = 2;
    v5 = 0;
    g_plStep = 0;
    v6 = P((s16*)&g_frameCount);
    v7 = P((s16*)&g_frameCount);
    v8 = 0;
    t->child_done = 0;
    while ( v8 < 6 )
    {
      if ( mem<s16>(v7 + (1432)) > 0 )
        ++v5;
      if ( mem<s16>(v7 + (1433)) > 0 )
        ++v5;
      if ( mem<s16>(v7 + (1434)) > 0 )
        ++v5;
      if ( mem<s16>(v7 + (1435)) > 0 )
        ++v5;
      if ( mem<s16>(v7 + (1436)) > 0 )
        ++v5;
      if ( mem<s16>(v7 + (1437)) > 0 )
        ++v5;
      v7 += 6;
      ++v8;
    }
    if ( v5 == 36 )
      goto LABEL_36;
    v10 = 0;
    if ( at<u16>(v3, 32) == 1 )
    {
      for ( i = 0; i < 4; ++i )
      {
        if ( mem<s16>(v6 + (1432)) > 0 )
          ++v10;
        if ( mem<s16>(v6 + (1433)) > 0 )
          ++v10;
        if ( mem<s16>(v6 + (1434)) > 0 )
          ++v10;
        if ( mem<s16>(v6 + (1435)) > 0 )
          ++v10;
        if ( mem<s16>(v6 + (1436)) > 0 )
          ++v10;
        if ( mem<s16>(v6 + (1437)) > 0 )
          ++v10;
        v6 += 6;
      }
      if ( v10 == 24 )
      {
        v12 = name2id("kaiwa02");
        make_kaiwawin(v12, 268, P(t));
        *v3 = 101;
        return result;
      }
    }
    if ( !at<u16>(v3, 18) )
    {
LABEL_36:
      v9 = name2id("kaiwa02");
      make_kaiwawin(v9, 265, P(t));
      *v3 = 101;
      return result;
    }
    v13 = 0;
    v14 = 0;
    v15 = P(v3);
    while ( v14 < 3 )
    {
      if ( shiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (3 * at<s16>(v15, 20) + 659))) > 0 )
        ++v13;
      if ( (s16)(mem<s32>(gc<u8>(0x804A2060) + 4 * (3 * at<s16>(v15, 20) + 659))) > 0 )
        ++v13;
      if ( shiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (3 * at<s16>(v15, 20) + 660))) > 0 )
        ++v13;
      if ( (s16)(mem<s32>(gc<u8>(0x804A2060) + 4 * (3 * at<s16>(v15, 20) + 660))) > 0 )
        ++v13;
      if ( shiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (3 * at<s16>(v15, 20) + 661))) > 0 )
        ++v13;
      if ( (s16)(mem<s32>(gc<u8>(0x804A2060) + 4 * (3 * at<s16>(v15, 20) + 661))) > 0 )
        ++v13;
      v15 += 2;
      ++v14;
    }
    if ( v13 == 18 )
    {
      t->child_done = 0;
      v16 = name2id("kaiwa02");
      make_kaiwawin(v16, 268, P(t));
      *v3 = 101;
    }
    else
    {
      t->child_done = 1;
      v3[6] = 0;
      v3[1] = 0;
      v3[2] = 0;
      v17 = P(&(&g_frameCount)[3 * (s8)v3[4]]);
      v18 = mem<s16>(reinterpret_cast<u8*>(v17) + 2636) > 0;
      if ( mem<s16>(reinterpret_cast<u8*>(v17) + 2638) > 0 )
        ++v18;
      if ( shiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (3 * (s8)v3[4] + 660))) > 0 )
        ++v18;
      if ( (s16)(mem<s32>(gc<u8>(0x804A2064) + 4 * (3 * (s8)v3[4] + 659))) > 0 )
        ++v18;
      if ( shiword(mem<s32>(gc<u8>(0x804A2064) + 4 * (3 * (s8)v3[4] + 660))) > 0 )
        ++v18;
      if ( (s16)(mem<s32>(gc<u8>(0x804A2068) + 4 * (3 * (s8)v3[4] + 659))) > 0 )
        ++v18;
      v3[3] = v18;
      result = *v3;
      *v3 = result + 1;
    }
  }
  return result;
}

// 800B9634 vender_sys_01__FiP7task_st
s32 vender_sys_01(s32 a1, task_st* t) {
    alignas(8) u8 frame_[688] = {};  // original stack layout
    s16& v62 = *reinterpret_cast<s16*>(frame_ + 8);
    s32& v63 = *reinterpret_cast<s32*>(frame_ + 12);
    s32& v64 = *reinterpret_cast<s32*>(frame_ + 16);
    u32 (&v65)[5] = *reinterpret_cast<u32 (*)[5]>(frame_ + 20);
    s32& v66 = *reinterpret_cast<s32*>(frame_ + 40);
    u32 (&v67)[4] = *reinterpret_cast<u32 (*)[4]>(frame_ + 44);
    u32 (&v68)[152] = *reinterpret_cast<u32 (*)[152]>(frame_ + 60);
    s16 v2 = 0;
    s32 result = 0;
    s16 v5 = 0;
    s32 v6 = 0;
    s16 v7 = 0;
    s16* v8 = nullptr;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    u64 v15 = 0;
    s32* v16 = nullptr;
    s32 v17 = 0;
    u64 v18 = 0;
    s32 v19 = 0;
    s32* v20 = nullptr;
    s32 v21 = 0;
    s32 v22 = 0;
    s16 v23 = 0;
    u64 v24 = 0;
    s32 v25 = 0;
    u64 v26 = 0;
    s32 v27 = 0;
    s32 v28 = 0;
    s32 v29 = 0;
    s32 v30 = 0;
    u32* v31 = nullptr;
    s32 v32 = 0;
    s32 v33 = 0;
    s32 v34 = 0;
    s32 v35 = 0;
    s32 v36 = 0;
    s32 v37 = 0;
    s32 v38 = 0;
    s32 v39 = 0;
    u64 v40 = 0;
    char* v41 = nullptr;
    s32* v42 = nullptr;
    s32* v43 = nullptr;
    s32 v44 = 0;
    s32 v45 = 0;
    s32 v46 = 0;
    s32 v47 = 0;
    s32 v48 = 0;
    s32 v49 = 0;
    u64 v50 = 0;
    s32 v51 = 0;
    s32* v52 = nullptr;
    s16 v53 = 0;
    s16 v54 = 0;
    u64 v55 = 0;
    s16 v56 = 0;
    s16 v57 = 0;
    s32 v58 = 0;
    s32 v59 = 0;
    s32 v60 = 0;
    u64 v61 = 0;

  v64 = mem<u8>(gc<u8>(0x805B11B8));
  v63 = mem<u8>(gc<u8>(0x805B11BC));
  v67[0] = mem<s32>(gc<u8>(0x8026B494));
  v67[1] = mem<s32>(gc<u8>(0x8026B498));
  v67[2] = mem<s32>(gc<u8>(0x8026B49C));
  v67[3] = mem<s32>(gc<u8>(0x8026B4A0));
  v68[0] = mem<s32>(gc<u8>(0x8026B4A4));
  if ( a1 == 3 )
  {
    v2 = 1;
  }
  else if ( !a1 )
  {
    v2 = 0;
  }
  result = t->at<u8>(24);
  if ( (s8)result == 7 )
  {
    if ( t->at<u8>(30) == 2 )
    {
      g_plMode = 0;
      g_plStep = 0;
      mem<u32>(t->at<u32>(12) + 16) = 1;
      { kill_task(P(t)); return 0; }
    }
  }
  else if ( (s8)result >= 7 )
  {
    if ( (s8)result == 100 )
    {
      t->at<u8>(24) = P(++result);
      t->child_done = 0;
      return result;
    }
    if ( (s8)result >= 100 )
    {
      if ( (s8)result == 102 )
        goto LABEL_142;
      if ( (s8)result < 102 && t->child_done == 1 )
      {
        t->at<u8>(30) = 1;
        ++t->at<u8>(24);
      }
    }
    else
    {
      if ( (s8)result == 91 )
        goto LABEL_142;
      if ( (s8)result == 90 && t->child_done == 1 )
      {
        t->at<u8>(30) = 1;
        ++t->at<u8>(24);
      }
    }
  }
  else if ( (s8)result == 3 )
  {
    v25 = 0;
    t->child_done = 0;
    if ( mem<s32>(gc<u8>(0x804A2CA0)) >= 2 )
    {
      v27 = 0;
      v28 = 6 * (s8)t->at<u8>(28);
      v29 = 0;
      v30 = 6 * (s8)t->at<u8>(28);
      v65[0] = mem<s32>(gc<u8>(0x8026B4A8));
      v31 = P(v65);
      v65[1] = mem<s32>(gc<u8>(0x8026B4AC));
      v65[2] = mem<s32>(gc<u8>(0x8026B4B0));
      v65[3] = mem<s32>(gc<u8>(0x8026B4B4));
      v65[4] = mem<s32>(gc<u8>(0x8026B4B8));
      v66 = mem<s32>(gc<u8>(0x8026B4BC));
      v32 = 2;
      do
      {
        if ( (mem<s32>(gc<u8>(0x804A2060) + 4 * ((u32)((u64)v30 >> 5) + 734 + (v30 < 0 && (v30 & 0x1F) != 0))) & (1 << (rol32((v30 << 27) - ((u32)v30 >> 31), 5) + (v30 < 0)))) != 0 )
        {
          ++v25;
        }
        else
        {
          mem<u32>(v31++) = P(v29);
          ++v27;
        }
        v33 = v30 + 1;
        v34 = v29 + 1;
        if ( (mem<s32>(gc<u8>(0x804A2060) + 4 * (v33 / 32 + 734)) & (1 << (rol32((v33 << 27) - ((u32)v33 >> 31), 5) + (v33 < 0)))) != 0 )
        {
          ++v25;
        }
        else
        {
          mem<u32>(v31++) = P(v34);
          ++v27;
        }
        v35 = v33 + 1;
        v36 = v34 + 1;
        if ( (mem<s32>(gc<u8>(0x804A2060) + 4 * (v35 / 32 + 734)) & (1 << (rol32((v35 << 27) - ((u32)v35 >> 31), 5) + (v35 < 0)))) != 0 )
        {
          ++v25;
        }
        else
        {
          mem<u32>(v31++) = P(v36);
          ++v27;
        }
        v30 = v35 + 1;
        v29 = v36 + 1;
        --v32;
      }
      while ( v32 );
      if ( v25 != 6 && v27 )
      {
        if ( v27 == 1 )
          v38 = 0;
        else
          v38 = rand() % (v27 - 1);
        v39 = v65[v38];
        v37 = mem<u8>(gc<u8>(0x80316A3C) + 1 * (v28 + v39));
        mem<s32>(gc<u8>(0x804A2060) + 4 * ((v39 + v28) / 32 + 734)) |= 1 << (rol32( ((v39 + v28) << 27) - ((u32)(v39 + v28) >> 31), 5) + (v39 + v28 < 0));
      }
      else
      {
        v37 = -1;
      }
      t->at<u8>(26) = P(v37);
      if ( (s8)t->at<u8>(26) == -1 )
      {
        set_string_dic(0, 12, (s8)t->at<u8>(28) + 60);
        v40 = name2id("kaiwa02");
        make_kaiwawin(v40, 266, P(t));
        t->at<u8>(24) = 101;
      }
      else
      {
        ++t->at<u8>(24);
        v41 = P((char*)&(&g_frameCount)[3 * (s8)t->at<u8>(28)] + 2 * (s8)t->at<u8>(26));
        ++mem<u16>(reinterpret_cast<u8*>(v41) + 2636);
        mem<s32>(gc<u8>(0x804A2CA0)) -= 2;
        make_one_figure(P(t), (s8)t->at<u8>(28), (s8)t->at<u8>(26), P(&t->at<u8>(30)));
        v42 = P(v68);
        v43 = P((gc<u8>(0x8026A854)));
        v44 = (s16)mem<s16>(gc<u8>(0x80316910) + 2 * (6 * (s8)t->at<u8>(28) + (s8)t->at<u8>(26)));
        v45 = 75;
        do
        {
          v46 = mem<s32>(v43 + (1));
          v43 += 2;
          v47 = mem<s32>(v43);
          mem<s32>(v42 + (1)) = P(v46);
          v42 += 2;
          mem<s32>(v42) = P(v47);
          --v45;
        }
        while ( v45 );
        v62 = 0;
        if ( v44 >= 83 )
        {
          v49 = v68[v44 + 1] - 44;
          set_string_dic(0, 12, v49);
          get_dic(12, v49, P(&v62));
        }
        else
        {
          v48 = v68[v44 + 1];
          set_string_dic(0, 1, v48);
          get_dic(1, v48, P(&v62));
        }
        v50 = name2id("kaiwa02");
        make_kaiwawin(v50, 256, P(t));
        if ( t->at<u8>(27) == 6 )
          t->at<u8>(24) = 6;
      }
    }
    else
    {
      v26 = name2id("kaiwa02");
      make_kaiwawin(v26, 267, P(t));
      t->at<u8>(24) = 101;
    }
  }
  else if ( (s8)result >= 3 )
  {
    if ( (s8)result == 5 )
    {
      t->at<u8>(24) = P(++result);
      t->child_done = 0;
    }
    else if ( (s8)result >= 5 )
    {
      if ( t->child_done == 1 )
      {
        v56 = 0;
        t->at<u8>(30) = 1;
        result = (s32)&G<u8>(0x804A0000);
        v57 = 0;
        ++t->at<u8>(24);
        while ( v57 < 6 )
        {
          v58 = v57 + 6 * (s8)t->at<u8>(28);
          v59 = v58 << 27;
          v60 = v58 / 32;
          result = (u32)v58 >> 31;
          if ( (mem<s32>(gc<u8>(0x804A2060) + 4 * (v60 + 734)) & (1 << (rol32(v59 - result, 5) + result))) != 0 )
            ++v56;
          ++v57;
        }
        if ( v56 == 6 )
        {
          t->at<u8>(24) = 90;
          t->child_done = 0;
          set_string_dic(0, 12, (s8)t->at<u8>(28) + 60);
          v61 = name2id("kaiwa02");
          { make_kaiwawin(v61, 264, P(t)); return 0; }
        }
      }
    }
    else if ( t->child_done == 1 )
    {
      t->at<u8>(24) = P(result + 1);
      v51 = (s8)t->at<u8>(28);
      v52 = P(&(&g_frameCount)[3 * v51]);
      v53 = mem<s16>(reinterpret_cast<u8*>(v52) + 2636) > 0;
      if ( mem<s16>(reinterpret_cast<u8*>(v52) + 2638) > 0 )
        ++v53;
      if ( shiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (3 * v51 + 660))) > 0 )
        ++v53;
      if ( (s16)(mem<s32>(gc<u8>(0x804A2064) + 4 * (3 * v51 + 659))) > 0 )
        ++v53;
      result = (s32)&(&g_skipFrames)[3 * v51];
      if ( shiword(mem<s32>(gc<u8>(0x804A2064) + 4 * (3 * v51 + 660))) > 0 )
        ++v53;
      if ( mem<s16>(result + 2638) > 0 )
        ++v53;
      switch ( v53 )
      {
        case 1:
          v54 = 258;
          break;
        case 2:
          v54 = 259;
          break;
        case 3:
          v54 = 260;
          break;
        case 4:
          v54 = 261;
          break;
        case 5:
          v54 = 262;
          break;
        default:
          v54 = 263;
          set_string_dic(0, 12, v51 + 60);
          break;
      }
      if ( t->at<u8>(27) == 6 )
      {
        t->at<u8>(24) = 6;
      }
      else
      {
        v55 = name2id("kaiwa02");
        { make_kaiwawin(v55, v54, P(t)); return 0; }
      }
    }
  }
  else
  {
    if ( (s8)result != 1 )
    {
      if ( (s8)result < 1 )
      {
        if ( (result & 0x80u) == 0 )
        {
          g_plMode = 2;
          v5 = 0;
          g_plStep = 0;
          t->child_done = 0;
          v6 = mem<s16>((u32)(&v65[-1]) + 2 * (v2));
          v7 = 0;
          v8 = P((s16*)v67 + 5 * v2);
          while ( v7 < v6 )
          {
            v9 = mem<s16>(v8);
            v10 = 0;
            v11 = 6 * (v9 - 1);
            v12 = 2;
            do
            {
              if ( (mem<s32>(gc<u8>(0x804A2060) + 4 * ((u32)((u64)v11 >> 5) + 734 + (v11 < 0 && (v11 & 0x1F) != 0))) & (1 << (rol32((v11 << 27) - ((u32)v11 >> 31), 5) + (v11 < 0)))) != 0 )
                ++v5;
              v13 = v11 + 1;
              if ( (mem<s32>(gc<u8>(0x804A2060) + 4 * (v13 / 32 + 734)) & (1 << (rol32((v13 << 27) - ((u32)v13 >> 31), 5) + (v13 < 0)))) != 0 )
                ++v5;
              v14 = v13 + 1;
              if ( (mem<s32>(gc<u8>(0x804A2060) + 4 * (v14 / 32 + 734)) & (1 << (rol32((v14 << 27) - ((u32)v14 >> 31), 5) + (v14 < 0)))) != 0 )
                ++v5;
              v11 = v14 + 1;
              v10 += 2;
              --v12;
            }
            while ( v12 );
            mem<s16>(v8++) = P(v9);
            ++v7;
          }
          if ( v5 == 6 * v6 )
          {
            v15 = name2id("kaiwa02");
            make_kaiwawin(v15, 265, P(t));
            t->at<u8>(24) = 101;
          }
          else
          {
            t->child_done = 1;
            t->at<u8>(30) = 0;
            t->at<u8>(25) = 0;
            t->at<u8>(26) = 0;
            v16 = P(&(&g_frameCount)[3 * (s8)t->at<u8>(28)]);
            v17 = mem<s16>(reinterpret_cast<u8*>(v16) + 2636) > 0;
            if ( mem<s16>(reinterpret_cast<u8*>(v16) + 2638) > 0 )
              ++v17;
            if ( shiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (3 * (s8)t->at<u8>(28) + 660))) > 0 )
              ++v17;
            if ( (s16)(mem<s32>(gc<u8>(0x804A2064) + 4 * (3 * (s8)t->at<u8>(28) + 659))) > 0 )
              ++v17;
            if ( shiword(mem<s32>(gc<u8>(0x804A2064) + 4 * (3 * (s8)t->at<u8>(28) + 660))) > 0 )
              ++v17;
            if ( (s16)(mem<s32>(gc<u8>(0x804A2068) + 4 * (3 * (s8)t->at<u8>(28) + 659))) > 0 )
              ++v17;
            t->at<u8>(27) = P(v17);
            ++t->at<u8>(24);
          }
        }
        return result;
      }
      v19 = t->child_done;
      if ( v19 >= 2 && v19 < 7 )
      {
        t->at<u8>(28) = P(mem<u16>((u32)(&v67[-1]) + 2 * (5 * v2 + v19)) - 1);
        v20 = P(&(&g_frameCount)[3 * (s8)t->at<u8>(28)]);
        v21 = mem<s16>(reinterpret_cast<u8*>(v20) + 2636) > 0;
        if ( mem<s16>(reinterpret_cast<u8*>(v20) + 2638) > 0 )
          ++v21;
        if ( shiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (3 * (s8)t->at<u8>(28) + 660))) > 0 )
          ++v21;
        if ( (s16)(mem<s32>(gc<u8>(0x804A2064) + 4 * (3 * (s8)t->at<u8>(28) + 659))) > 0 )
          ++v21;
        if ( shiword(mem<s32>(gc<u8>(0x804A2064) + 4 * (3 * (s8)t->at<u8>(28) + 660))) > 0 )
          ++v21;
        if ( (s16)(mem<s32>(gc<u8>(0x804A2068) + 4 * (3 * (s8)t->at<u8>(28) + 659))) > 0 )
          ++v21;
        t->at<u8>(27) = P(v21);
        ++t->at<u8>(24);
        if ( !v2 && t->at<s32>(16) >= 4 || t->child_done == 6 )
        {
          mem<u32>(t->at<u32>(12) + 16) = 1;
          { kill_task(P(t)); return 0; }
        }
        return result;
      }
      if ( v19 != 7 )
      {
        if ( v19 >= 100 )
        {
          v22 = t->child_done - 100;
          t->child_done = 0;
          v23 = v22;
          v24 = name2id("kaiwa02");
          { make_kaiwawin(v24, v23, P(t)); return 0; }
        }
        return result;
      }
LABEL_142:
      mem<u32>(t->at<u32>(12) + 16) = 1;
      { kill_task(P(t)); return 0; }
    }
    result = t->child_done;
    if ( result > 0 )
    {
      t->child_done = 0;
      v18 = name2id("kaiwa02");
      make_kaiwawin(v18, mem<u16>((u32)(&v63) + 2 * (v2)), P(t));
      ++t->at<u8>(24);
    }
  }
  return result;
}

// 800BA1FC vender_sys_00__FP7task_st
void vender_sys_00(task_st* t) {
    alignas(8) u8 frame_[656] = {};  // original stack layout
    s16& v137 = *reinterpret_cast<s16*>(frame_ + 8);
    u32 (&v138)[5] = *reinterpret_cast<u32 (*)[5]>(frame_ + 12);
    u32 (&v139)[152] = *reinterpret_cast<u32 (*)[152]>(frame_ + 32);
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s16 v5 = 0;
    s32 v6 = 0;
    s16 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    u64 v13 = 0;
    u64 v14 = 0;
    s32* v15 = nullptr;
    s32 v16 = 0;
    u64 v17 = 0;
    u64 v18 = 0;
    u64 v19 = 0;
    u64 v20 = 0;
    u64 v21 = 0;
    u64 v22 = 0;
    u64 v23 = 0;
    s32 v24 = 0;
    s32* v25 = nullptr;
    s32 v26 = 0;
    s32 v27 = 0;
    char* v28 = nullptr;
    s32 v29 = 0;
    char* v30 = nullptr;
    s32 v31 = 0;
    char* v32 = nullptr;
    s32 v33 = 0;
    char* v34 = nullptr;
    s32* v35 = nullptr;
    s32 v36 = 0;
    s32 v37 = 0;
    char* v38 = nullptr;
    s32 v39 = 0;
    char* v40 = nullptr;
    s32 v41 = 0;
    char* v42 = nullptr;
    s32 v43 = 0;
    char* v44 = nullptr;
    s32* v45 = nullptr;
    s32 v46 = 0;
    s32 v47 = 0;
    char* v48 = nullptr;
    s32 v49 = 0;
    char* v50 = nullptr;
    s32 v51 = 0;
    char* v52 = nullptr;
    s32 v53 = 0;
    char* v54 = nullptr;
    s32* v55 = nullptr;
    s32 v56 = 0;
    s32 v57 = 0;
    char* v58 = nullptr;
    s32 v59 = 0;
    char* v60 = nullptr;
    s32 v61 = 0;
    char* v62 = nullptr;
    s32 v63 = 0;
    char* v64 = nullptr;
    s16 v65 = 0;
    u64 v66 = 0;
    s32* v67 = nullptr;
    s32 v68 = 0;
    s32 v69 = 0;
    char* v70 = nullptr;
    s32 v71 = 0;
    char* v72 = nullptr;
    s32 v73 = 0;
    char* v74 = nullptr;
    s32 v75 = 0;
    char* v76 = nullptr;
    s32* v77 = nullptr;
    s32 v78 = 0;
    s32* v79 = nullptr;
    s32 v80 = 0;
    s32 v81 = 0;
    char* v82 = nullptr;
    s32 v83 = 0;
    char* v84 = nullptr;
    s32 v85 = 0;
    char* v86 = nullptr;
    s32 v87 = 0;
    char* v88 = nullptr;
    s32* v89 = nullptr;
    s32 v90 = 0;
    s32 v91 = 0;
    char* v92 = nullptr;
    s32 v93 = 0;
    char* v94 = nullptr;
    s32 v95 = 0;
    char* v96 = nullptr;
    s32 v97 = 0;
    char* v98 = nullptr;
    s32 v99 = 0;
    u64 v100 = 0;
    s32 v101 = 0;
    s32 v102 = 0;
    s32 v103 = 0;
    u32* v104 = nullptr;
    s32 v105 = 0;
    s32 v106 = 0;
    s32 v107 = 0;
    s32 v108 = 0;
    s32 v109 = 0;
    s32 v110 = 0;
    char v111 = 0;
    s32 v112 = 0;
    s32 v113 = 0;
    u64 v114 = 0;
    s32 v115 = 0;
    s32* v116 = nullptr;
    s32* v117 = nullptr;
    s32 v118 = 0;
    s32 v119 = 0;
    s32 v120 = 0;
    s32 v121 = 0;
    s32 v122 = 0;
    s32 v123 = 0;
    u64 v124 = 0;
    s32 v125 = 0;
    s32* v126 = nullptr;
    s16 v127 = 0;
    s16 v128 = 0;
    u64 v129 = 0;
    s16 v130 = 0;
    s16 v131 = 0;
    s32 v132 = 0;
    s32 v133 = 0;
    s32 v134 = 0;
    u64 v135 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = mem<u8>(a1 + 24);
  if ( (s8)v2 == 7 )
  {
    if ( mem<u8>(a1 + 30) == 2 )
    {
      g_plMode = 0;
      g_plStep = 0;
      mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
      return kill_task(P(a1));
    }
    return;
  }
  if ( (s8)v2 < 7 )
  {
    if ( (s8)v2 == 3 )
    {
      v99 = 0;
      t->child_done = 0;
      if ( mem<s32>(gc<u8>(0x804A2CA0)) >= 2 )
      {
        v101 = 0;
        v102 = 6 * (s8)t->at<u8>(28);
        v103 = 0;
        v104 = P(v138);
        v105 = v102;
        v138[0] = mem<s32>(gc<u8>(0x8026B4A8));
        v138[1] = mem<s32>(gc<u8>(0x8026B4AC));
        v138[2] = mem<s32>(gc<u8>(0x8026B4B0));
        v138[3] = mem<s32>(gc<u8>(0x8026B4B4));
        v138[4] = mem<s32>(gc<u8>(0x8026B4B8));
        v139[0] = mem<s32>(gc<u8>(0x8026B4BC));
        v106 = 2;
        do
        {
          if ( (mem<s32>(gc<u8>(0x804A2060) + 4 * ((u32)((u64)v105 >> 5) + 734 + (v105 < 0 && (v105 & 0x1F) != 0))) & (1 << (rol32((v105 << 27) - ((u32)v105 >> 31), 5) + (v105 < 0)))) != 0 )
          {
            ++v99;
          }
          else
          {
            mem<u32>(v104++) = P(v103);
            ++v101;
          }
          v107 = v105 + 1;
          v108 = v103 + 1;
          if ( (mem<s32>(gc<u8>(0x804A2060) + 4 * (v107 / 32 + 734)) & (1 << (rol32((v107 << 27) - ((u32)v107 >> 31), 5) + (v107 < 0)))) != 0 )
          {
            ++v99;
          }
          else
          {
            mem<u32>(v104++) = P(v108);
            ++v101;
          }
          v109 = v107 + 1;
          v110 = v108 + 1;
          if ( (mem<s32>(gc<u8>(0x804A2060) + 4 * (v109 / 32 + 734)) & (1 << (rol32((v109 << 27) - ((u32)v109 >> 31), 5) + (v109 < 0)))) != 0 )
          {
            ++v99;
          }
          else
          {
            mem<u32>(v104++) = P(v110);
            ++v101;
          }
          v105 = v109 + 1;
          v103 = v110 + 1;
          --v106;
        }
        while ( v106 );
        if ( v99 != 6 && v101 )
        {
          if ( v101 == 1 )
            v112 = 0;
          else
            v112 = rand() % (v101 - 1);
          v113 = v138[v112];
          v111 = mem<u8>(gc<u8>(0x80316A3C) + 1 * (v102 + v113));
          mem<s32>(gc<u8>(0x804A2060) + 4 * ((v113 + v102) / 32 + 734)) |= 1 << (rol32( ((v113 + v102) << 27) - ((u32)(v113 + v102) >> 31), 5) + (v113 + v102 < 0));
        }
        else
        {
          v111 = -1;
        }
        t->at<u8>(26) = P(v111);
        if ( (s8)t->at<u8>(26) == -1 )
        {
          set_string_dic(0, 12, (s8)t->at<u8>(28) + 60);
          v114 = name2id("kaiwa02");
          make_kaiwawin(v114, 266, P(t));
          t->at<u8>(24) = 101;
        }
        else
        {
          ++t->at<u8>(24);
          v115 = 12 * (s8)t->at<u8>(28) + 2 * (s8)t->at<u8>(26);
          ++mem<u16>((char*)&G<u8>(0x804A2AAC) + v115);
          mem<s32>(gc<u8>(0x804A2CA0)) -= 2;
          make_one_figure(P(t), (s8)t->at<u8>(28), (s8)t->at<u8>(26), P(&t->at<u8>(30)));
          v116 = P(v139);
          v117 = P((gc<u8>(0x8026A854)));
          v118 = (s16)mem<s16>(gc<u8>(0x80316910) + 2 * (6 * (s8)t->at<u8>(28) + (s8)t->at<u8>(26)));
          v119 = 75;
          do
          {
            v120 = mem<s32>(v117 + (1));
            v117 += 2;
            v121 = mem<s32>(v117);
            mem<s32>(v116 + (1)) = P(v120);
            v116 += 2;
            mem<s32>(v116) = P(v121);
            --v119;
          }
          while ( v119 );
          v137 = 0;
          if ( v118 >= 83 )
          {
            v123 = v139[v118 + 1] - 44;
            set_string_dic(0, 12, v123);
            get_dic(12, v123, P(&v137));
          }
          else
          {
            v122 = v139[v118 + 1];
            set_string_dic(0, 1, v122);
            get_dic(1, v122, P(&v137));
          }
          a1 = P((u32)(12 * (s8)t->at<u8>(28)));
          if ( mem<u16>((char*)&G<u8>(0x804A2AAC) + (u32)(a1 + (2 * (s8)t->at<u8>(26)))) == 1 )
          {
            v124 = name2id("kaiwa02");
            return make_kaiwawin(v124, 256, P(t));
          }
        }
      }
      else
      {
        v100 = name2id("kaiwa02");
        make_kaiwawin(v100, 267, P(t));
        t->at<u8>(24) = 101;
      }
      return;
    }
    if ( (s8)v2 >= 3 )
    {
      if ( (s8)v2 == 5 )
      {
        mem<u8>(a1 + 24) = P(v2 + 1);
        mem<u32>(a1 + 16) = 0;
        return;
      }
      else if ( (s8)v2 >= 5 )
      {
        if ( mem<u32>(a1 + 16) == 1 )
        {
          v130 = 0;
          mem<u8>(a1 + 30) = 1;
          a1 = P((u32)&G<u8>(0x804A0000));
          v131 = 0;
          ++t->at<u8>(24);
          while ( v131 < 6 )
          {
            v132 = v131 + 6 * (s8)t->at<u8>(28);
            v133 = v132 << 27;
            v134 = v132 / 32;
            a1 = P((u32)((u32)v132 >> 31));
            if ( (mem<s32>(gc<u8>(0x804A2060) + 4 * (v134 + 734)) & (1 << (rol32(v133 - (u32)a1, 5) + (u8)a1))) != 0 )
              ++v130;
            ++v131;
          }
          if ( v130 == 6 )
          {
            t->at<u8>(24) = 90;
            t->child_done = 0;
            set_string_dic(0, 12, (s8)t->at<u8>(28) + 60);
            v135 = name2id("kaiwa02");
            return make_kaiwawin(v135, 264, P(t));
          }
        }
      }
      else if ( mem<u32>(a1 + 16) == 1 )
      {
        mem<u8>(a1 + 24) = P(v2 + 1);
        v125 = (s8)mem<u8>(a1 + 28);
        v126 = P(&(&g_frameCount)[3 * v125]);
        v127 = mem<s16>(reinterpret_cast<u8*>(v126) + 2636) > 0;
        if ( mem<s16>(reinterpret_cast<u8*>(v126) + 2638) > 0 )
          ++v127;
        if ( shiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (3 * v125 + 660))) > 0 )
          ++v127;
        if ( (s16)(mem<s32>(gc<u8>(0x804A2064) + 4 * (3 * v125 + 659))) > 0 )
          ++v127;
        a1 = P((u32)&(&g_skipFrames)[3 * v125]);
        if ( shiword(mem<s32>(gc<u8>(0x804A2064) + 4 * (3 * v125 + 660))) > 0 )
          ++v127;
        if ( mem<s16>(a1 + 2638) > 0 )
          ++v127;
        switch ( v127 )
        {
          case 1:
            v128 = 258;
            break;
          case 2:
            v128 = 259;
            break;
          case 3:
            v128 = 260;
            break;
          case 4:
            v128 = 261;
            break;
          case 5:
            v128 = 262;
            break;
          default:
            v128 = 263;
            set_string_dic(0, 12, v125 + 60);
            break;
        }
        if ( t->at<u8>(27) == 6 )
        {
          t->at<u8>(24) = 6;
        }
        else
        {
          v129 = name2id("kaiwa02");
          return make_kaiwawin(v129, v128, P(t));
        }
      }
      return;
    }
    if ( (s8)v2 == 1 )
    {
      a1 = P(mem<u32>(a1 + 16));
      if ( (s32)a1 > 0 )
      {
        t->child_done = 0;
        if ( g_scenario <= 8 )
        {
          if ( g_scenario <= 7 )
          {
            if ( g_scenario <= 6 )
            {
              if ( g_scenario <= 5 )
              {
                if ( g_scenario <= 4 )
                {
                  if ( g_scenario <= 3 )
                  {
                    if ( g_scenario > 2 )
                    {
                      v23 = name2id("kaiwa02");
                      make_kaiwawin(v23, 212, P(t));
                    }
                  }
                  else
                  {
                    v22 = name2id("kaiwa02");
                    make_kaiwawin(v22, 214, P(t));
                  }
                }
                else
                {
                  v21 = name2id("kaiwa02");
                  make_kaiwawin(v21, 216, P(t));
                }
              }
              else
              {
                v20 = name2id("kaiwa02");
                make_kaiwawin(v20, 218, P(t));
              }
            }
            else
            {
              v19 = name2id("kaiwa02");
              make_kaiwawin(v19, 220, P(t));
            }
          }
          else
          {
            v18 = name2id("kaiwa02");
            make_kaiwawin(v18, 222, P(t));
          }
        }
        else
        {
          v17 = name2id("kaiwa02");
          make_kaiwawin(v17, 224, P(t));
        }
        ++t->at<u8>(24);
      }
      return;
    }
    if ( (s8)v2 < 1 )
    {
      if ( (v2 & 0x80u) != 0 )
        return;
      g_plMode = 2;
      g_plStep = 0;
      mem<u32>(a1 + 16) = 0;
      if ( g_scenario > 8 )
      {
        v3 = 4;
        v4 = 8;
        goto LABEL_35;
      }
      if ( g_scenario > 7 )
      {
        v3 = 4;
        v4 = 7;
        goto LABEL_35;
      }
      if ( g_scenario > 6 )
      {
        v3 = 4;
        v4 = 6;
        goto LABEL_35;
      }
      if ( g_scenario > 5 )
      {
        v3 = 4;
        v4 = 5;
        goto LABEL_35;
      }
      if ( g_scenario > 4 )
      {
        v3 = 0;
        v4 = 4;
        goto LABEL_35;
      }
      if ( g_scenario > 3 )
      {
        v3 = 0;
        v4 = 3;
        goto LABEL_35;
      }
      if ( g_scenario > 2 )
      {
        v3 = 0;
        v4 = 2;
LABEL_35:
        v5 = v3;
        v6 = 6 * (s16)v3;
        v7 = 0;
        while ( v5 < v4 )
        {
          v8 = v6;
          v9 = 0;
          v10 = 2;
          do
          {
            if ( (mem<s32>(gc<u8>(0x804A2060) + 4 * ((u32)((u64)v8 >> 5) + 734 + (v8 < 0 && (v8 & 0x1F) != 0))) & (1 << (rol32((v8 << 27) - ((u32)v8 >> 31), 5) + (v8 < 0)))) != 0 )
              ++v7;
            v11 = v8 + 1;
            if ( (mem<s32>(gc<u8>(0x804A2060) + 4 * (v11 / 32 + 734)) & (1 << (rol32((v11 << 27) - ((u32)v11 >> 31), 5) + (v11 < 0)))) != 0 )
              ++v7;
            v12 = v11 + 1;
            if ( (mem<s32>(gc<u8>(0x804A2060) + 4 * (v12 / 32 + 734)) & (1 << (rol32((v12 << 27) - ((u32)v12 >> 31), 5) + (v12 < 0)))) != 0 )
              ++v7;
            v8 = v12 + 1;
            v9 += 2;
            --v10;
          }
          while ( v10 );
          v6 += 6;
          ++v5;
        }
        if ( v7 == 6 * (v4 - v3) )
        {
          if ( g_scenario <= 8 )
          {
            v14 = name2id("kaiwa02");
            make_kaiwawin(v14, 268, P(t));
          }
          else
          {
            v13 = name2id("kaiwa02");
            make_kaiwawin(v13, 265, P(t));
          }
          t->at<u8>(24) = 101;
        }
        else
        {
          mem<u32>(a1 + 16) = 1;
          mem<u8>(a1 + 30) = 0;
          mem<u8>(a1 + 25) = 0;
          mem<u8>(a1 + 26) = 0;
          v15 = P(&(&g_frameCount)[3 * (s8)mem<u8>(a1 + 28)]);
          v16 = mem<s16>(reinterpret_cast<u8*>(v15) + 2636) > 0;
          if ( mem<s16>(reinterpret_cast<u8*>(v15) + 2638) > 0 )
            ++v16;
          if ( shiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (3 * (s8)t->at<u8>(28) + 660))) > 0 )
            ++v16;
          if ( (s16)(mem<s32>(gc<u8>(0x804A2064) + 4 * (3 * (s8)t->at<u8>(28) + 659))) > 0 )
            ++v16;
          if ( shiword(mem<s32>(gc<u8>(0x804A2064) + 4 * (3 * (s8)t->at<u8>(28) + 660))) > 0 )
            ++v16;
          if ( (s16)(mem<s32>(gc<u8>(0x804A2068) + 4 * (3 * (s8)t->at<u8>(28) + 659))) > 0 )
            ++v16;
          t->at<u8>(27) = P(v16);
          ++t->at<u8>(24);
        }
        return;
      }
LABEL_268:
      mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
      return kill_task(P(a1));
    }
    if ( g_scenario <= 5 )
    {
      v24 = mem<u32>(a1 + 16);
      switch ( v24 )
      {
        case 2:
          if ( g_scenario <= 2 )
            goto LABEL_268;
          mem<u8>(a1 + 28) = 0;
          v67 = P(&(&g_frameCount)[3 * (s8)mem<u8>(a1 + 28)]);
          v68 = mem<s16>(reinterpret_cast<u8*>(v67) + 2636) > 0;
          v69 = mem<s16>(reinterpret_cast<u8*>(v67) + 2638);
          v70 = P((char*)v67 + 2);
          if ( v69 > 0 )
            ++v68;
          v71 = mem<s16>(reinterpret_cast<u8*>(v70) + 2638);
          v72 = P(v70 + 2);
          if ( v71 > 0 )
            ++v68;
          v73 = mem<s16>(reinterpret_cast<u8*>(v72) + 2638);
          v74 = P(v72 + 2);
          if ( v73 > 0 )
            ++v68;
          v75 = mem<s16>(reinterpret_cast<u8*>(v74) + 2638);
          v76 = P(v74 + 2);
          if ( v75 > 0 )
            ++v68;
          if ( mem<s16>(reinterpret_cast<u8*>(v76) + 2638) > 0 )
            ++v68;
          t->at<u8>(27) = P(v68);
          ++t->at<u8>(24);
          return;
        case 3:
          if ( g_scenario <= 2 )
            goto LABEL_268;
          mem<u8>(a1 + 28) = 1;
          v77 = P(&(&g_frameCount)[3 * (s8)mem<u8>(a1 + 28)]);
          v78 = mem<s16>(reinterpret_cast<u8*>(v77) + 2636) > 0;
          if ( mem<s16>(reinterpret_cast<u8*>(v77) + 2638) > 0 )
            ++v78;
          if ( shiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (3 * (s8)mem<u8>(a1 + 28) + 660))) > 0 )
            ++v78;
          if ( (s16)(mem<s32>(gc<u8>(0x804A2064) + 4 * (3 * (s8)mem<u8>(a1 + 28) + 659))) > 0 )
            ++v78;
          if ( shiword(mem<s32>(gc<u8>(0x804A2064) + 4 * (3 * (s8)mem<u8>(a1 + 28) + 660))) > 0 )
            ++v78;
          if ( (s16)(mem<s32>(gc<u8>(0x804A2068) + 4 * (3 * (s8)mem<u8>(a1 + 28) + 659))) > 0 )
            ++v78;
          mem<u8>(a1 + 27) = P(v78);
          a1 = P((u32)mem<u8>(a1 + 24));
          t->at<u8>(24) = P((u8)a1 + 1);
          return;
        case 4:
          if ( g_scenario <= 3 )
            goto LABEL_268;
          mem<u8>(a1 + 28) = 2;
          v79 = P(&(&g_frameCount)[3 * (s8)mem<u8>(a1 + 28)]);
          v80 = mem<s16>(reinterpret_cast<u8*>(v79) + 2636) > 0;
          v81 = mem<s16>(reinterpret_cast<u8*>(v79) + 2638);
          v82 = P((char*)v79 + 2);
          if ( v81 > 0 )
            ++v80;
          v83 = mem<s16>(reinterpret_cast<u8*>(v82) + 2638);
          v84 = P(v82 + 2);
          if ( v83 > 0 )
            ++v80;
          v85 = mem<s16>(reinterpret_cast<u8*>(v84) + 2638);
          v86 = P(v84 + 2);
          if ( v85 > 0 )
            ++v80;
          v87 = mem<s16>(reinterpret_cast<u8*>(v86) + 2638);
          v88 = P(v86 + 2);
          if ( v87 > 0 )
            ++v80;
          if ( mem<s16>(reinterpret_cast<u8*>(v88) + 2638) > 0 )
            ++v80;
          t->at<u8>(27) = P(v80);
          ++t->at<u8>(24);
          return;
        case 5:
          if ( g_scenario <= 4 )
            goto LABEL_268;
          mem<u8>(a1 + 28) = 3;
          v89 = P(&(&g_frameCount)[3 * (s8)mem<u8>(a1 + 28)]);
          v90 = mem<s16>(reinterpret_cast<u8*>(v89) + 2636) > 0;
          v91 = mem<s16>(reinterpret_cast<u8*>(v89) + 2638);
          v92 = P((char*)v89 + 2);
          if ( v91 > 0 )
            ++v90;
          v93 = mem<s16>(reinterpret_cast<u8*>(v92) + 2638);
          v94 = P(v92 + 2);
          if ( v93 > 0 )
            ++v90;
          v95 = mem<s16>(reinterpret_cast<u8*>(v94) + 2638);
          v96 = P(v94 + 2);
          if ( v95 > 0 )
            ++v90;
          v97 = mem<s16>(reinterpret_cast<u8*>(v96) + 2638);
          v98 = P(v96 + 2);
          if ( v97 > 0 )
            ++v90;
          if ( mem<s16>(reinterpret_cast<u8*>(v98) + 2638) > 0 )
            ++v90;
          t->at<u8>(27) = P(v90);
          ++t->at<u8>(24);
          return;
        case 6:
          goto LABEL_268;
      }
      if ( v24 < 100 )
        return;
    }
    else
    {
      v24 = mem<u32>(a1 + 16);
      switch ( v24 )
      {
        case 2:
          mem<u8>(a1 + 28) = 4;
          v25 = P(&(&g_frameCount)[3 * (s8)mem<u8>(a1 + 28)]);
          v26 = mem<s16>(reinterpret_cast<u8*>(v25) + 2636) > 0;
          v27 = mem<s16>(reinterpret_cast<u8*>(v25) + 2638);
          v28 = P((char*)v25 + 2);
          if ( v27 > 0 )
            ++v26;
          v29 = mem<s16>(reinterpret_cast<u8*>(v28) + 2638);
          v30 = P(v28 + 2);
          if ( v29 > 0 )
            ++v26;
          v31 = mem<s16>(reinterpret_cast<u8*>(v30) + 2638);
          v32 = P(v30 + 2);
          if ( v31 > 0 )
            ++v26;
          v33 = mem<s16>(reinterpret_cast<u8*>(v32) + 2638);
          v34 = P(v32 + 2);
          if ( v33 > 0 )
            ++v26;
          if ( mem<s16>(reinterpret_cast<u8*>(v34) + 2638) > 0 )
            ++v26;
          t->at<u8>(27) = P(v26);
          ++t->at<u8>(24);
          return;
        case 3:
          if ( g_scenario <= 6 )
            goto LABEL_268;
          mem<u8>(a1 + 28) = 5;
          v35 = P(&(&g_frameCount)[3 * (s8)mem<u8>(a1 + 28)]);
          v36 = mem<s16>(reinterpret_cast<u8*>(v35) + 2636) > 0;
          v37 = mem<s16>(reinterpret_cast<u8*>(v35) + 2638);
          v38 = P((char*)v35 + 2);
          if ( v37 > 0 )
            ++v36;
          v39 = mem<s16>(reinterpret_cast<u8*>(v38) + 2638);
          v40 = P(v38 + 2);
          if ( v39 > 0 )
            ++v36;
          v41 = mem<s16>(reinterpret_cast<u8*>(v40) + 2638);
          v42 = P(v40 + 2);
          if ( v41 > 0 )
            ++v36;
          v43 = mem<s16>(reinterpret_cast<u8*>(v42) + 2638);
          v44 = P(v42 + 2);
          if ( v43 > 0 )
            ++v36;
          if ( mem<s16>(reinterpret_cast<u8*>(v44) + 2638) > 0 )
            ++v36;
          t->at<u8>(27) = P(v36);
          ++t->at<u8>(24);
          return;
        case 4:
          if ( g_scenario <= 7 )
            goto LABEL_268;
          mem<u8>(a1 + 28) = 6;
          v45 = P(&(&g_frameCount)[3 * (s8)mem<u8>(a1 + 28)]);
          v46 = mem<s16>(reinterpret_cast<u8*>(v45) + 2636) > 0;
          v47 = mem<s16>(reinterpret_cast<u8*>(v45) + 2638);
          v48 = P((char*)v45 + 2);
          if ( v47 > 0 )
            ++v46;
          v49 = mem<s16>(reinterpret_cast<u8*>(v48) + 2638);
          v50 = P(v48 + 2);
          if ( v49 > 0 )
            ++v46;
          v51 = mem<s16>(reinterpret_cast<u8*>(v50) + 2638);
          v52 = P(v50 + 2);
          if ( v51 > 0 )
            ++v46;
          v53 = mem<s16>(reinterpret_cast<u8*>(v52) + 2638);
          v54 = P(v52 + 2);
          if ( v53 > 0 )
            ++v46;
          if ( mem<s16>(reinterpret_cast<u8*>(v54) + 2638) > 0 )
            ++v46;
          t->at<u8>(27) = P(v46);
          ++t->at<u8>(24);
          return;
        case 5:
          if ( g_scenario <= 8 )
            goto LABEL_268;
          mem<u8>(a1 + 28) = 7;
          v55 = P(&(&g_frameCount)[3 * (s8)mem<u8>(a1 + 28)]);
          v56 = mem<s16>(reinterpret_cast<u8*>(v55) + 2636) > 0;
          v57 = mem<s16>(reinterpret_cast<u8*>(v55) + 2638);
          v58 = P((char*)v55 + 2);
          if ( v57 > 0 )
            ++v56;
          v59 = mem<s16>(reinterpret_cast<u8*>(v58) + 2638);
          v60 = P(v58 + 2);
          if ( v59 > 0 )
            ++v56;
          v61 = mem<s16>(reinterpret_cast<u8*>(v60) + 2638);
          v62 = P(v60 + 2);
          if ( v61 > 0 )
            ++v56;
          v63 = mem<s16>(reinterpret_cast<u8*>(v62) + 2638);
          v64 = P(v62 + 2);
          if ( v63 > 0 )
            ++v56;
          if ( mem<s16>(reinterpret_cast<u8*>(v64) + 2638) > 0 )
            ++v56;
          t->at<u8>(27) = P(v56);
          ++t->at<u8>(24);
          return;
        case 6:
          goto LABEL_268;
      }
      if ( v24 < 100 )
        return;
    }
    mem<u32>(a1 + 16) = 0;
    v65 = v24 - 100;
    v66 = name2id("kaiwa02");
    return make_kaiwawin(v66, v65, P(t));
  }
  if ( (s8)v2 == 100 )
  {
    mem<u8>(a1 + 24) = P(v2 + 1);
    mem<u32>(a1 + 16) = 0;
    return;
  }
  if ( (s8)v2 >= 100 )
  {
    if ( (s8)v2 == 102 )
      goto LABEL_268;
    if ( (s8)v2 < 102 && mem<u32>(a1 + 16) == 1 )
    {
      mem<u8>(a1 + 30) = 1;
      a1 = P((u32)mem<u8>(a1 + 24));
      t->at<u8>(24) = P((u8)a1 + 1);
    }
  }
  else
  {
    if ( (s8)v2 == 91 )
      goto LABEL_268;
    if ( (s8)v2 == 90 && mem<u32>(a1 + 16) == 1 )
    {
      mem<u8>(a1 + 30) = 1;
      a1 = P((u32)mem<u8>(a1 + 24));
      t->at<u8>(24) = P((u8)a1 + 1);
    }
  }
  return;
}

// 800BB43C vender_sys__FP7task_st
void vender_sys(task_st* t) {
    s32 v2 = 0;

  v2 = t->at<s16>(40);
  if ( v2 == 1 )
  {
    vender_sys_00(P(t));
  }
  else if ( v2 == 4 )
  {
    vender_sys_pass(P(t));
  }
  else if ( (u16)v2 && v2 != 3 )
  {
    vender_sys_02(t->at<s16>(40), P(t));
  }
  else
  {
    vender_sys_01(t->at<s16>(40), P(t));
  }
  if ( t->at<u16>(40) != 4 )
  {
    disp_sprite2(32, 24, P((gc<u8>(0x803151FC))), 0xFFFFFFFF, 18, 5);
    sw_disp_spkazu_demoview(P(mem<s32>(gc<u8>(0x804A2C9C))), 75, 29, 3, -100);
    sw_disp_spkazu_demoview(P(mem<s32>(gc<u8>(0x804A2CA0))), 159, 29, 3, -100);
  }
  { check_target_data(24); return; }
}

// 800BB528 make_vender_sys__FiP7task_st13VENDER_REMAIN
s32 make_vender_sys(s32 a1, task_st* t, s32 a3) {
    s16* v3 = nullptr;
    s16 v4 = 0;
    u8* result = nullptr;
    s16 v6 = 0;
    s16 v7 = 0;
    s16 v8 = 0;
    s16 v9 = 0;
    s16 v10 = 0;
    s16 v11 = 0;
    s16 v12 = 0;

  v3 = P((s16*)a3);
  v4 = a1;
  result = P((u8*)make_task(vender_sys, P(t), P(t->at<u32>(20) + 1)));
  mem<u16>(result + 40) = P(v4);
  v6 = mem<s16>(v3 + (2));
  mem<u16>(result + 44) = P(mem<s16>(v3 + (1)));
  v7 = mem<s16>(v3 + (3));
  mem<u16>(result + 46) = P(v6);
  v8 = mem<s16>(v3 + (4));
  mem<u16>(result + 48) = P(v7);
  v9 = mem<s16>(v3 + (5));
  mem<u16>(result + 50) = P(v8);
  v10 = mem<s16>(v3 + (6));
  mem<u16>(result + 52) = P(v9);
  v11 = mem<s16>(v3);
  mem<u16>(result + 54) = P(v10);
  v12 = mem<s16>(v3 + (7));
  mem<u16>(result + 42) = P(v11);
  mem<u16>(result + 56) = P(v12);
  mem<u8>(result + 24) = 0;
  mem<u8>(result + 25) = 0;
  mem<u8>(result + 26) = 0;
  mem<u8>(result + 27) = 0;
  return P(result);
}

// 800BB5CC rackfile_sys__FP7task_st
void rackfile_sys(task_st* t) {
    alignas(8) u8 frame_[256] = {};  // original stack layout
    u32 (&v54)[2] = *reinterpret_cast<u32 (*)[2]>(frame_ + 16);
    u32 (&v55)[8] = *reinterpret_cast<u32 (*)[8]>(frame_ + 24);
    s16& v56 = *reinterpret_cast<s16*>(frame_ + 56);
    u32 (&v57)[8] = *reinterpret_cast<u32 (*)[8]>(frame_ + 60);
    u32 (&v58)[23] = *reinterpret_cast<u32 (*)[23]>(frame_ + 92);
    s64& v59 = *reinterpret_cast<s64*>(frame_ + 184);
    f64& v60 = *reinterpret_cast<f64*>(frame_ + 192);
    s64& v61 = *reinterpret_cast<s64*>(frame_ + 200);
    f64& v62 = *reinterpret_cast<f64*>(frame_ + 208);
    s32* v1 = nullptr;
    s32* v3 = nullptr;
    s16 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s16 v8 = 0;
    s16 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s16 v14 = 0;
    s32 v15 = 0;
    u64 v16 = 0;
    u64 v17 = 0;
    u64 v18 = 0;
    u64 v19 = 0;
    f64 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    u64 v24 = 0;
    s32 v25 = 0;
    s16 v26 = 0;
    s16 v27 = 0;
    s32 v28 = 0;
    u16* v29 = nullptr;
    s16 v30 = 0;
    s16 v31 = 0;
    s32 v32 = 0;
    u64 v33 = 0;
    s32 v34 = 0;
    f64 v35 = 0;
    s32 v36 = 0;
    s32 v37 = 0;
    s32 result = 0;
    s16 v39 = 0;
    s32 v40 = 0;
    s32 v41 = 0;
    s32 v42 = 0;
    s16 v43 = 0;
    s16 v44 = 0;
    s32 v45 = 0;
    s32 v46 = 0;
    s32 v47 = 0;
    s16 v48 = 0;
    s16 v49 = 0;
    s16 v50 = 0;
    s32 v51 = 0;
    s32 v52 = 0;
    s32 v53 = 0;

  v1 = P(v58);
  v3 = P((gc<u8>(0x8026B418)));
  v4 = 0;
  v54[0] = mem<u8>(gc<u8>(0x805B11B0));
  v54[1] = mem<u8>(gc<u8>(0x805B11B4));
  v57[0] = mem<s32>(gc<u8>(0x8026B3F8));
  v57[1] = mem<s32>(gc<u8>(0x8026B3FC));
  v57[2] = mem<s32>(gc<u8>(0x8026B400));
  v57[3] = mem<s32>(gc<u8>(0x8026B404));
  v57[4] = mem<s32>(gc<u8>(0x8026B408));
  v57[5] = mem<s32>(gc<u8>(0x8026B40C));
  v57[6] = mem<s32>(gc<u8>(0x8026B410));
  v57[7] = mem<s32>(gc<u8>(0x8026B414));
  v58[0] = mem<s32>(gc<u8>(0x8026B418));
  v5 = 10;
  do
  {
    v6 = mem<s32>(v3 + (1));
    v3 += 2;
    v7 = mem<s32>(v3);
    mem<s32>(v1 + (1)) = P(v6);
    v1 += 2;
    mem<s32>(v1) = P(v7);
    --v5;
  }
  while ( v5 );
  mem<u16>(reinterpret_cast<u8*>(v1) + 4) = P(mem<u16>(reinterpret_cast<u8*>(v3) + 4));
  v8 = t->at<u16>(42);
  v55[0] = mem<s32>(gc<u8>(0x8026B470));
  v55[1] = mem<s32>(gc<u8>(0x8026B474));
  v55[2] = mem<s32>(gc<u8>(0x8026B478));
  v55[3] = mem<s32>(gc<u8>(0x8026B47C));
  v55[4] = mem<s32>(gc<u8>(0x8026B480));
  v55[5] = mem<s32>(gc<u8>(0x8026B484));
  v55[6] = mem<s32>(gc<u8>(0x8026B488));
  v55[7] = mem<s32>(gc<u8>(0x8026B48C));
  v56 = mem<s16>(gc<u8>(0x8026B490));
  if ( v8 )
  {
    v9 = 600;
    v14 = 300;
    v15 = 2 * (t->at<s16>(40) + t->at<s16>(44));
    v12 = mem<s16>((char*)&v58[1] + v15);
    v13 = mem<s16>((char*)&v58[1] + v15 + 2) - v12 - 1;
  }
  else
  {
    v9 = 500;
    v10 = 2 * (t->at<s16>(40) + t->at<s16>(44));
    v11 = mem<s16>((char*)v57 + v10);
    v12 = set_loword(v12, mem<u16>((char*)v57 + v10));
    v13 = mem<s16>((char*)v57 + v10 + 2) - v11 - 1;
    if ( v11 == 557 )
      v13 = mem<s16>((char*)v57 + v10 + 2) - v11 - 2;
    v14 = 20;
  }
  if ( v8 )
  {
    disp_sprite(8, 65, 781, 0xFFFFFFFF, 18, 6, nullptr);
    disp_sprite(130, 59, 780, 0xFFFFFFFF, 18, 6, nullptr);
    v18 = name2id("heya");
    disp_mes2(48, 69, v18, 92, 7, 255, 4, 24, 24);
    if ( g_language == 1 )
      v4 = -12;
    v19 = name2id("heya");
    disp_mes2(v4 + 162, 67, v19, 93, 0, 255, 4, 24, 24);
  }
  else
  {
    disp_sprite(8, 59, 780, 0xFFFFFFFF, 18, 6, nullptr);
    disp_sprite(130, 65, 781, 0xFFFFFFFF, 18, 6, nullptr);
    v16 = name2id("heya");
    disp_mes2(48, 66, v16, 92, 0, 255, 4, 24, 24);
    if ( g_language == 1 )
      v4 = -12;
    v17 = name2id("heya");
    disp_mes2(v4 + 162, 69, v17, 93, 7, 255, 4, 24, 24);
  }
  v59 = t->at<s16>(52) ^ 0x80000000 | 0x4330000000000000LL;
  v21 = 155.0f;
  v60 = (s32)(f32)((f32)((f64)(s32)(t->at<s16>(52))) + 5.1666665f);
  t->at<u16>(52) = P(loword(v60));
  v61 = t->at<s16>(52) ^ 0x80000000;
  if ( (f32)((f64)(s32)(t->at<s16>(52))) > v21 )
    t->at<u16>(52) = -155;
  v22 = t->at<s16>(52);
  if ( (v22 & 0x8000u) != 0 )
    v22 = -v22;
  if ( t->at<u8>(25) )
    disp_sprite2(13, 29 * t->at<u16>(40) + 96, P((gc<u8>(0x803150E8))), 0xFFFFu, 18, 4);
  else
    disp_sprite2( 13, 29 * t->at<u16>(40) + 96, P((gc<u8>(0x803150E8))), (v22 + 100) | 0xFF000000, 18, 4);
  if ( t->at<u16>(42) )
    v23 = (s16)(t->at<u16>(44) + t->at<u16>(40) + v14);
  else
    v23 = (s16)(mem<u16>((u32)(v55) + 2 * (t->at<s16>(44) + t->at<s16>(40))) + v14);
  if ( (mem<s32>(gc<u8>(0x804A2060) + 4 * (v23 / 32 + 739)) & (1 << (rol32((v23 << 27) - ((u32)v23 >> 31), 5) + (v23 < 0)))) != 0 )
  {
    if ( t->at<u8>(25) == 1 )
    {
      v24 = name2id("heya");
      disp_mes(328, 76, v24, v12 + static_cast<u16>(t->at<u32>(46) >> 16), 0, 255, 4);
    }
    else
    {
      t->at<u8>(25) = 0;
    }
  }
  v25 = t->at<s16>(44);
  v26 = v14;
  v27 = 0;
  v28 = 0;
  v29 = P((u16*)v55 + v25);
  v30 = 98;
  do
  {
    v31 = t->at<u16>(42);
    if ( v31 )
      v32 = (mem<s32>(gc<u8>(0x804A2060) + 4 * ((s16)(v25 + v26) / 32 + 739)) & (1 << (rol32(((s16)(v25 + v26) << 27) - ((u32)(s16)(v25 + v26) >> 31), 5) + ((s16)(v25 + v26) < 0)))) != 0;
    else
      v32 = (mem<s32>(gc<u8>(0x804A2060) + 4 * ((s16)(mem<u16>(v29) + v26) / 32 + 739)) & (1 << (rol32(((s16)(mem<u16>(v29) + v26) << 27) - ((u32)(s16)(mem<u16>(v29) + v26) >> 31), 5) + ((s16)(mem<u16>(v29) + v26) < 0)))) != 0;
    if ( v32 )
    {
      if ( !v31 && v25 > 6 )
        v27 = 3;
      v33 = name2id("heya");
      disp_mes(18, v30, v33, v9 + v25 + v27, 0, 255, 4);
      v34 = t->at<u8>(25);
      v61 = (v13 + 1) ^ 0x80000000;
      v35 = (f32)(300.0f / (f32)((f64)(s32)((v13 + 1))));
      if ( v34 == 1 )
      {
        v61 = static_cast<s16>(t->at<u32>(46) >> 16) ^ 0x80000000 | 0x4330000000000000LL;
        v60 = (s32)(f32)((f32)((f32)((f64)(s32)(static_cast<s16>(t->at<u32>(46) >> 16))) * (f32)v35) + 77.0f);
        v59 = (s32)(f32)((f32)v35 + (f32)((f32)((f32)((f64)(s32)(static_cast<s16>(t->at<u32>(46) >> 16))) * (f32)v35) + 77.0f));
        disp_panel(621, (s16)(v60), 627, v59, 0xB6C5BAFF, 18, 5);
      }
    }
    ++v28;
    ++v25;
    v30 += 29;
    ++v29;
  }
  while ( v28 < 10 );
  disp_sprite(8, 64, 822, 0xFFFFFFFF, 18, 6, nullptr);
  v36 = t->at<s16>(42);
  v37 = t->at<s16>(44);
  if ( (u16)v36 )
  {
    v60 = t->at<s16>(50) ^ 0x80000000;
    v62 = v37 ^ 0x80000000;
    v61 = (s32)(f32)((f32)(6.75f * (f32)((f64)(s32)(v37))) + 105.0f);
    v59 = (s32)(f32)((f32)((f32)(6.75f * (f32)((f64)(s32)(v37))) + 105.0f) + (f32)(6.75f - (f32)((f32)(6.75f * (f32)((f32)((f64)(s32)(t->at<s16>(50))) - 9.0f)) - 270.0f)));
    disp_panel(309, v61, 315, v59, 0xC1C1C1FF, 18, 4);
  }
  else
  {
    v59 = v54[v36] ^ 0x80000000 | 0x4330000000000000LL;
    v61 = v37 ^ 0x80000000;
    v60 = (s32)(f32)((f32)(15.88f * (f32)((f64)(s32)(v37))) + 105.0f);
    v62 = (s32)(f32)((f32)((f32)(15.88f * (f32)((f64)(s32)(v37))) + 105.0f) + (f32)(15.88f - (f32)((f32)(15.88f * (f32)((f32)((f64)(s32)(v54[v36])) - 9.0f)) - 270.0f)));
    disp_panel(309, (s16)(v60), 315, (s16)(v62), 0xC1C1C1FF, 18, 4);
  }
  if ( t->at<u8>(24) != 3 )
  {
    if ( (g_pad[0].repeat & 8) != 0 )
    {
      if ( t->at<u8>(25) )
      {
        v43 = static_cast<u16>(t->at<u32>(46) >> 16) - 1;
        t->at<u32>(46) = static_cast<u32>((t->at<u32>(46) & ~(0xFFFFu << 16)) | ((static_cast<u32>(static_cast<u16>(P(v43))) & 0xFFFFu) << 16));
        if ( v43 >= 0 )
          t->at<u32>(46) = static_cast<u32>((t->at<u32>(46) & ~(0xFFFFu << 0)) | ((static_cast<u32>(static_cast<u16>(0)) & 0xFFFFu) << 0));
        else
          t->at<u32>(46) = static_cast<u32>((t->at<u32>(46) & ~(0xFFFFu << 16)) | ((static_cast<u32>(static_cast<u16>(0)) & 0xFFFFu) << 16));
      }
      else
      {
        v39 = t->at<u16>(40) - 1;
        t->at<u16>(40) = P(v39);
        if ( v39 < 0 )
        {
          t->at<u16>(40) = 0;
          v40 = t->at<s16>(42);
          if ( v40 == 1 )
          {
            v41 = t->at<s16>(44);
            if ( v41 <= 0 )
            {
              t->at<u16>(44) = P(t->at<u16>(50) - 10);
              t->at<u16>(40) = 9;
            }
            else
            {
              t->at<u16>(44) = P(v41 - 1);
            }
          }
          else
          {
            v42 = t->at<s16>(44);
            if ( v42 <= 0 )
            {
              t->at<u16>(44) = P(v54[v40] - 10);
              t->at<u16>(40) = 9;
            }
            else
            {
              t->at<u16>(44) = P(v42 - 1);
            }
          }
        }
        t->at<u32>(46) = static_cast<u32>((t->at<u32>(46) & ~(0xFFFFu << 0)) | ((static_cast<u32>(static_cast<u16>(0)) & 0xFFFFu) << 0));
      }
    }
    else if ( (g_pad[0].repeat & 4) != 0 )
    {
      if ( t->at<u8>(25) )
      {
        v48 = static_cast<u16>(t->at<u32>(46) >> 16) + 1;
        t->at<u32>(46) = static_cast<u32>((t->at<u32>(46) & ~(0xFFFFu << 16)) | ((static_cast<u32>(static_cast<u16>(P(v48))) & 0xFFFFu) << 16));
        if ( v48 <= v13 )
          t->at<u32>(46) = static_cast<u32>((t->at<u32>(46) & ~(0xFFFFu << 0)) | ((static_cast<u32>(static_cast<u16>(0)) & 0xFFFFu) << 0));
        else
          t->at<u32>(46) = static_cast<u32>((t->at<u32>(46) & ~(0xFFFFu << 16)) | ((static_cast<u32>(static_cast<u16>(P(v13))) & 0xFFFFu) << 16));
      }
      else
      {
        v44 = t->at<u16>(40) + 1;
        t->at<u16>(40) = P(v44);
        if ( v44 > 9 )
        {
          t->at<u16>(40) = 9;
          v45 = t->at<s16>(42);
          if ( v45 == 1 )
          {
            v46 = t->at<s16>(44);
            if ( v46 >= t->at<s16>(50) - 10 )
            {
              t->at<u16>(44) = 0;
              t->at<u16>(40) = 0;
            }
            else
            {
              t->at<u16>(44) = P(v46 + 1);
            }
          }
          else
          {
            v47 = t->at<s16>(44);
            if ( v47 >= v54[v45] - 10 )
            {
              t->at<u16>(44) = 0;
              t->at<u16>(40) = 0;
            }
            else
            {
              t->at<u16>(44) = P(v47 + 1);
            }
          }
        }
        t->at<u32>(46) = static_cast<u32>((t->at<u32>(46) & ~(0xFFFFu << 0)) | ((static_cast<u32>(static_cast<u16>(0)) & 0xFFFFu) << 0));
      }
    }
    else if ( (g_pad[0].repeat & 1) != 0 || (g_pad[0].repeat & 0x40) != 0 )
    {
      if ( !t->at<u8>(25) )
      {
        v49 = t->at<u16>(42) - 1;
        t->at<u16>(42) = P(v49);
        if ( v49 >= 0 )
        {
          t->at<u16>(40) = 0;
          t->at<u16>(44) = 0;
          t->at<u32>(46) = static_cast<u32>((t->at<u32>(46) & ~(0xFFFFu << 0)) | ((static_cast<u32>(static_cast<u16>(0)) & 0xFFFFu) << 0));
        }
        else
        {
          t->at<u16>(42) = 0;
        }
      }
    }
    else if ( (g_pad[0].repeat & 2) != 0 || (g_pad[0].repeat & 0x20) != 0 )
    {
      if ( !t->at<u8>(25) )
      {
        v50 = t->at<u16>(42) + 1;
        t->at<u16>(42) = P(v50);
        if ( v50 <= 1 )
        {
          t->at<u16>(40) = 0;
          t->at<u16>(44) = 0;
          t->at<u32>(46) = static_cast<u32>((t->at<u32>(46) & ~(0xFFFFu << 0)) | ((static_cast<u32>(static_cast<u16>(0)) & 0xFFFFu) << 0));
        }
        else
        {
          t->at<u16>(42) = 1;
        }
      }
    }
    else if ( (g_pad[0].trig & 0x100) != 0 )
    {
      t->at<u32>(46) = static_cast<u32>((t->at<u32>(46) & ~(0xFFFFu << 0)) | ((static_cast<u32>(static_cast<u16>(3)) & 0xFFFFu) << 0));
      if ( t->at<u16>(42) )
        v51 = (s16)(t->at<u16>(44) + t->at<u16>(40) + v26);
      else
        v51 = (s16)(mem<u16>((u32)(v55) + 2 * (t->at<s16>(44) + t->at<s16>(40))) + v26);
      if ( (mem<s32>(gc<u8>(0x804A2060) + 4 * (v51 / 32 + 739)) & (1 << (rol32((v51 << 27) - ((u32)v51 >> 31), 5) + (v51 < 0)))) != 0 )
      {
        if ( t->at<u8>(25) )
          t->at<u8>(25) = 0;
        else
          t->at<u8>(25) = 1;
        t->at<u32>(46) = 1;
      }
    }
    else if ( (g_pad[0].trig & 0x200) != 0 && t->at<u8>(25) == 1 )
    {
      t->at<u8>(25) = 0;
      t->at<u32>(46) = 2;
    }
    if ( (&G<s16>(0x8047858C))[0] && !t->at<u8>(25) && !t->at<u32>(32) )
    {
      v52 = t->at<s16>(42);
      if ( v52 == 1 )
        v53 = t->at<s16>(50) - 10;
      else
        v53 = v54[v52] - 10;
      if ( (u16)(g_pad[0].cstickAngle + 0x2000) >> 14 == 2 )
      {
        t->at<u16>(44) += 10;
        if ( t->at<s16>(44) > v53 )
        {
          t->at<u16>(44) = P(v53);
          t->at<u16>(40) = 9;
        }
        t->at<u32>(32) = 10;
      }
      else if ( !((u16)(g_pad[0].cstickAngle + 0x2000) >> 14) )
      {
        t->at<u16>(44) -= 10;
        if ( t->at<s16>(44) < 0 )
        {
          t->at<u16>(44) = 0;
          t->at<u16>(40) = 0;
        }
        t->at<u32>(32) = 10;
      }
    }
    result = t->at<u32>(32);
    if ( result > 0 )
      t->at<u32>(32) = P(result - 1);
  }
  return;
}

// 800BC2D8 terminal_field_sys__FP7task_st
void terminal_field_sys(task_st* t) {
    alignas(8) u8 frame_[128] = {};  // original stack layout
    f32& v14 = *reinterpret_cast<f32*>(frame_ + 16);
    f32& v15 = *reinterpret_cast<f32*>(frame_ + 20);
    f32& v16 = *reinterpret_cast<f32*>(frame_ + 24);
    f32& v17 = *reinterpret_cast<f32*>(frame_ + 28);
    u32 (&v18)[10] = *reinterpret_cast<u32 (*)[10]>(frame_ + 32);
    s32& v20 = *reinterpret_cast<s32*>(frame_ + 76);
    s32& v22 = *reinterpret_cast<s32*>(frame_ + 84);
    s32 v1 = 0;
    s16 v2 = 0;
    u64 v3 = 0;
    u64 v4 = 0;
    u32* v5 = nullptr;
    s32 v6 = 0;
    s16 v7 = 0;
    s16 v8 = 0;
    s32 v9 = 0;
    s16 v10 = 0;
    s16 v11 = 0;
    s32 result = 0;
    u64 v13 = 0;

  v1 = 85;
  v2 = 0;
  v18[0] = mem<s32>(gc<u8>(0x8026B3D0));
  v18[1] = mem<s32>(gc<u8>(0x8026B3D4));
  v18[2] = mem<s32>(gc<u8>(0x8026B3D8));
  v18[3] = mem<s32>(gc<u8>(0x8026B3DC));
  v18[4] = mem<s32>(gc<u8>(0x8026B3E0));
  v18[5] = mem<s32>(gc<u8>(0x8026B3E4));
  v18[6] = mem<s32>(gc<u8>(0x8026B3E8));
  v18[7] = mem<s32>(gc<u8>(0x8026B3EC));
  v18[8] = mem<s32>(gc<u8>(0x8026B3F0));
  v18[9] = mem<s32>(gc<u8>(0x8026B3F4));
  if ( (g_pad[1].held & 8) != 0 )
  {
    G<s16>(0x804A2A84) = 1;
    mem<s32>(gc<u8>(0x804A2C9C)) = 1;
    flag_on(1505);
  }
  else if ( (g_pad[1].held & 4) != 0 )
  {
    G<s16>(0x804A2A84) = 0;
    mem<s32>(gc<u8>(0x804A2C9C)) = 0;
    flag_off(1505);
  }
  if ( G<s16>(0x804A2A84) > 0 )
  {
    if ( g_language )
    {
      if ( g_language == 1 )
      {
        v2 = 10;
      }
      else if ( g_language == 2 )
      {
        v2 = 10;
      }
    }
    else
    {
      v2 = 0;
    }
    v3 = name2id("heya");
    print_mes2(v2 + 494, 51, 24, -1, -1, v3, 45, 4);
    disp_sprite(453, 50, 808, 0xFFFFFFFF, 18, 6, nullptr);
    v1 = 0;
  }
  if ( g_language )
  {
    if ( g_language == 1 )
    {
      v2 = -8;
    }
    else if ( g_language == 2 )
    {
      v2 = -10;
    }
  }
  else
  {
    v2 = 0;
  }
  v4 = name2id("heya");
  print_mes2(v1 + v2 + 336, 51, 24, -1, -1, v4, 44, 4);
  disp_sprite(v1 + 280, 50, 808, 0xFFFFFFFF, 18, 6, nullptr);
  v5 = P(v18);
  v6 = 0;
  v7 = 76;
  v8 = 80;
  v9 = 84;
  v10 = 85;
  v11 = 89;
  do
  {
    result = check_flag(P(mem<u32>(v5)));
    if ( result )
    {
      disp_sprite(v1 + 31, v7, 806, 0xFFFFFFFF, 18, 6, nullptr);
      disp_sprite(v1 + 280, v7, 807, 0xFFFFFFFF, 18, 6, nullptr);
      v13 = name2id("heya");
      print_mes2(v1 + 45, v8, 24, -1, -1, v13, v6 + 200, 4);
      gc_memset(P((s32)&v14), 0, 16);
      dv_get_item_data(v6 + 1, P((u8*)&v14), 3);
      v20 = (s32)v16;
      sw_disp_spkazu_demoview(P(v20), v1 + 286, v9, 3, -1);
      v22 = (s32)v14;
      sw_disp_spkazu_demoview(P(v22), v1 + 337, v9, 3, -1);
      disp_sprite(v1 + 325, v10, 110, 0xFFFFFFFF, 18, 4, nullptr);
      if ( 0.0f == v14 )
      {
        sw_disp_spkazu_demoview(P(100), v1 + 385, v9, 3, -1);
      }
      else
      {
        v22 = (s32)(f32)(100.0f * (f32)(v16 / v14));
        sw_disp_spkazu_demoview(P(v22), v1 + 385, v9, 3, -1);
      }
      disp_sprite(v1 + 425, v11, 105, 0xFFFFFFFF, 18, 4, nullptr);
      if ( G<s16>(0x804A2A84) > 0 )
      {
        disp_sprite(v1 + 453, v7, 807, 0xFFFFFFFF, 18, 6, nullptr);
        v22 = (s32)v17;
        sw_disp_spkazu_demoview(P(v22), v1 + 459, v9, 3, -1);
        v20 = (s32)v15;
        sw_disp_spkazu_demoview(P(v20), v1 + 510, v9, 3, -1);
        disp_sprite(v1 + 498, v10, 110, 0xFFFFFFFF, 18, 4, nullptr);
        if ( 0.0f == v15 )
        {
          sw_disp_spkazu_demoview(P(100), v1 + 559, v9, 3, -1);
        }
        else
        {
          v22 = (s32)(f32)(100.0f * (f32)(v17 / v15));
          sw_disp_spkazu_demoview(P(v22), v1 + 559, v9, 3, -1);
        }
        disp_sprite(v1 + 599, v11, 105, 0xFFFFFFFF, 18, 4, nullptr);
      }
    }
    ++v6;
    v7 += 32;
    v8 += 32;
    v9 += 32;
    v10 += 32;
    v11 += 32;
    ++v5;
  }
  while ( v6 < 10 );
  return;
}

// 800BC800 terminal_get_sys__FP7task_st
void terminal_get_sys(task_st* t) {
    alignas(8) u8 frame_[256] = {};  // original stack layout
    u32 (&v6)[27] = *reinterpret_cast<u32 (*)[27]>(frame_ + 76);
    u16* v1 = nullptr;
    s32 v2 = 0;
    s16 v3 = 0;
    u64 v4 = 0;

  v6[24] = mem<s32>(gc<u8>(0x8026B3A4));
  v6[15] = mem<s32>(gc<u8>(0x8026B3A8));
  v6[16] = mem<s32>(gc<u8>(0x8026B3AC));
  v6[17] = mem<s32>(gc<u8>(0x8026B3B0));
  v6[18] = mem<s32>(gc<u8>(0x8026B3B4));
  v6[19] = mem<s32>(gc<u8>(0x8026B3B8));
  v6[20] = mem<s32>(gc<u8>(0x8026B3BC));
  v6[21] = mem<s32>(gc<u8>(0x8026B3C0));
  v6[22] = mem<s32>(gc<u8>(0x8026B3C4));
  v6[23] = mem<s32>(gc<u8>(0x8026B3C8));
  v6[0] = mem<s32>(gc<u8>(0x8026B358));
  v6[1] = mem<s32>(gc<u8>(0x8026B35C));
  v6[2] = mem<s32>(gc<u8>(0x8026B360));
  v6[3] = mem<s32>(gc<u8>(0x8026B364));
  v6[4] = mem<s32>(gc<u8>(0x8026B368));
  v6[5] = mem<s32>(gc<u8>(0x8026B36C));
  v6[6] = mem<s32>(gc<u8>(0x8026B370));
  v6[7] = mem<s32>(gc<u8>(0x8026B374));
  v6[8] = mem<s32>(gc<u8>(0x8026B378));
  v6[9] = mem<s32>(gc<u8>(0x8026B37C));
  v6[10] = mem<s32>(gc<u8>(0x8026B380));
  v6[11] = mem<s32>(gc<u8>(0x8026B384));
  v6[12] = mem<s32>(gc<u8>(0x8026B388));
  v6[13] = mem<s32>(gc<u8>(0x8026B38C));
  v6[14] = mem<s32>(gc<u8>(0x8026B390));
  disp_sprite(216, 219, 756, 0xFFFFFFFF, 18, 6, nullptr);
  disp_sprite(161, 61, 804, 0xFFFFFFFF, 18, 6, nullptr);
  disp_sprite(56, 279, 805, 0xFFFFFFFF, 18, 6, nullptr);
  v1 = P(v6);
  v2 = 0;
  while ( 1 )
  {
    v3 = 0;
    if ( v2 == 5 )
    {
      if ( g_language )
      {
        if ( g_language == 1 )
        {
          v3 = 10;
        }
        else if ( g_language == 2 )
        {
          v3 = 10;
        }
      }
      else
      {
        v3 = 0;
      }
    }
    else if ( v2 >= 5 )
    {
      if ( v2 < 7 )
      {
        if ( g_language )
        {
          if ( g_language == 1 )
          {
            v3 = -10;
          }
          else if ( g_language == 2 )
          {
            v3 = -10;
          }
        }
        else
        {
          v3 = 0;
        }
      }
    }
    else if ( v2 >= 4 )
    {
      if ( g_language )
      {
        if ( g_language == 1 )
        {
          v3 = -35;
        }
        else if ( g_language == 2 )
        {
          v3 = -30;
        }
      }
      else
      {
        v3 = 0;
      }
    }
    v4 = name2id("heya");
    print_mes2(mem<u16>(v1) + v3 + 6, mem<u16>(v1 + (1)) + 4, 24, -1, -1, v4, v2++ + 33, 4);
    v1 += 3;
    if ( v2 >= 10 )
      break;
  }
}

// 800BCBEC terminal_battle_sys__FP7task_st
void terminal_battle_sys(task_st* t) {
    alignas(8) u8 frame_[352] = {};  // original stack layout
    u32 (&v18)[13] = *reinterpret_cast<u32 (*)[13]>(frame_ + 16);
    u16* v6 = nullptr;
    s32 i = 0;
    u64 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 result = 0;
    s32 v15 = 0;
    u32* v16 = nullptr;
    s32 v17 = 0;
  v18[0] = mem<s32>(gc<u8>(0x8026B2F4));
  v18[1] = mem<s32>(gc<u8>(0x8026B2F8));
  v18[2] = mem<s32>(gc<u8>(0x8026B2FC));
  v18[3] = mem<s32>(gc<u8>(0x8026B300));
  v18[4] = mem<s32>(gc<u8>(0x8026B304));
  v18[5] = mem<s32>(gc<u8>(0x8026B308));
  v18[6] = mem<s32>(gc<u8>(0x8026B30C));
  v18[7] = mem<s32>(gc<u8>(0x8026B310));
  v18[8] = mem<s32>(gc<u8>(0x8026B314));
  v18[9] = mem<s32>(gc<u8>(0x8026B318));
  v18[10] = mem<s32>(gc<u8>(0x8026B31C));
  v18[11] = mem<s32>(gc<u8>(0x8026B320));
  v18[12] = mem<s32>(gc<u8>(0x8026B324));
  mem<u32>(gc<u8>(0x8026B210) + 4 * (0)) = P(mem<s16>(gc<u8>(0x8026B328)));
  disp_sprite(14, 62, 793, 0xFFFFFFFF, 18, 6, nullptr);
  disp_sprite(114, 316, 796, 0xFFFFFFFF, 18, 6, nullptr);
  v6 = P(v18);
  for ( i = 0; i < 9; ++i )
  {
    v8 = name2id("heya");
    print_mes2(mem<u16>(v6) + 6, mem<u16>(v6 + (1)) + 4, 24, -1, -1, v8, i + 23, 4);
    v6 += 3;
  }
  sw_disp_spkazu_demoview(P(mem<s32>(gc<u8>(0x804A3760))), 207, 71, 6, -1);
  if ( check_flag(968) )
  {
    v9 = 7;
    v10 = 7;
  }
  else if ( check_flag(970) )
  {
    v9 = 6;
    v10 = 7;
  }
  else if ( check_flag(935) )
  {
    v9 = 5;
    v10 = 6;
  }
  else if ( check_flag(934) )
  {
    v9 = 4;
    v10 = 7;
  }
  else if ( check_flag(932) )
  {
    v9 = 3;
    v10 = 6;
  }
  else if ( check_flag(909) )
  {
    v9 = 2;
    v10 = 5;
  }
  else if ( check_flag(908) )
  {
    v9 = 1;
    v10 = 4;
  }
  else
  {
    v9 = 0;
    v10 = 3;
  }
  disp_sprite(14, 140, 794, 0xFFFFFFFF, 18, 6, nullptr);
  sw_disp_spkazu_demoview(P(mem<s32>(gc<u8>(0x804A3820))), 546, 325, 6, -1);
  sw_disp_spkazu_demoview(P(mem<s32>(gc<u8>(0x804A3824))), 546, 360, 6, -1);
  sw_disp_spkazu_demoview(P(mem<s32>(gc<u8>(0x804A3828))), 546, 395, 6, -1);
  if ( v10 == 7 )
  {
    v11 = 60;
    v12 = 0;
  }
  else
  {
    v11 = 70;
    v12 = 10;
  }
  v13 = 0;
  result = (s32)&G<u8>(0x804A0000);
  v15 = 0;
  v16 = P((gc<u8>(0x8026B210) + 4 * (14 * v9 + 2)));
  while ( v13 < v10 )
  {
    sw_disp_spkazu_demoview(P(mem<s32>(gc<u8>(0x804A2060) + 4 * (mem<u32>(v16) + 1487))), v12 + v15 + 209, 148, 4, -1);
    sw_disp_spkazu_demoview(P(mem<s32>(gc<u8>(0x804A2060) + 4 * (mem<u32>(v16) + 1494))), v12 + v15 + 209, 185, 4, -1);
    v17 = mem<s32>(gc<u8>(0x804A2060) + 4 * (mem<u32>(v16) + 1501));
    if ( v17 > 9999 )
      v17 = 9999;
    sw_disp_spkazu_demoview(P(v17), v12 + v15 + 209, 222, 4, -1);
    sw_disp_spkazu_demoview(P(mem<s32>(gc<u8>(0x804A2060) + 4 * (mem<u32>(v16) + 1508))), v12 + v15 + 209, 259, 4, -1);
    if ( v9 == 7 && v10 == 7 && mem<u32>(v16) == 2 )
      disp_sprite(v12 + v15 + 210, 117, 799, 0x646464FFu, 18, 6, nullptr);
    else
      disp_sprite(v12 + v15 + 210, 117, mem<u16>(v16) + 797, 0xFFFFFFFF, 18, 6, nullptr);
    disp_sprite(v12 + v15 + 206, 116, 795, 0xFFFFFFFF, 18, 6, nullptr);
    v15 += v11;
    ++v16;
    ++v13;
  }
  return;
}

// 800BD060 terminal_kousin_sys__FP7task_st
void terminal_kousin_sys(task_st* t) {
    alignas(8) u8 frame_[224] = {};  // original stack layout
    u8 (&v53)[144] = *reinterpret_cast<u8 (*)[144]>(frame_ + 16);
    s32& v55 = *reinterpret_cast<s32*>(frame_ + 164);
    f64& v56 = *reinterpret_cast<f64*>(frame_ + 168);
    s32& v58 = *reinterpret_cast<s32*>(frame_ + 180);
    f64 v7 = 0;
    f64 v8 = 0;
    s32 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    s32 v12 = 0;
    char v13 = 0;
    char v14 = 0;
    s8 v15 = 0;
    s8 v16 = 0;
    s32 v17 = 0;
    char* v18 = nullptr;
    s16 v19 = 0;
    s32 v20 = 0;
    s16 v21 = 0;
    s32* v22 = nullptr;
    s32 v23 = 0;
    s32 i = 0;
    s32 v25 = 0;
    s32 v26 = 0;
    s32 v27 = 0;
    char v28 = 0;
    char v29 = 0;
    s32 v30 = 0;
    s16 v31 = 0;
    u32 v32 = 0;
    s32 v33 = 0;
    u32 v34 = 0;
    s64 v35 = 0;
    s8 v36 = 0;
    s32 v37 = 0;
    s16 v38 = 0;
    s32 v39 = 0;
    s32 v40 = 0;
    s16 v41 = 0;
    s16 v42 = 0;
    s16 v43 = 0;
    s32 v44 = 0;
    u64 v45 = 0;
    u64 v46 = 0;
    u32 v47 = 0;
    s32 v48 = 0;
    s32 v49 = 0;
    s32 result = 0;
    u64 v51 = 0;
  v7 = 100.0f;
  t->at<f32>(148) = t->at<f32>(148) + 2.5f;
  if ( t->at<f32>(148) > v7 )
    t->at<f32>(148) = -100.0f;
  v8 = t->at<f32>(148);
  if ( v8 >= 0.0f )
  {
    v56 = (s32)v8;
    v9 = (s32)v8;
  }
  else
  {
    v55 = (s32)-v8;
    v9 = v55;
  }
  v10 = 155.0f;
  t->at<f32>(152) = t->at<f32>(152) + 5.1666665f;
  if ( t->at<f32>(152) > v10 )
    t->at<f32>(152) = -155.0f;
  v11 = t->at<f32>(152);
  if ( v11 >= 0.0f )
  {
    v55 = (s32)v11;
    v12 = (s32)v11;
  }
  else
  {
    v56 = (s32)-v11;
    v12 = ((s32)-v11);
  }
  if ( (g_pad[0].repeat & 8) != 0 )
  {
    v13 = t->at<u8>(142) - 1;
    t->at<u8>(142) = P(v13);
    if ( v13 < 0 )
    {
      t->at<u8>(142) = 0;
      v14 = t->at<u8>(143) - 1;
      t->at<u8>(143) = P(v14);
      if ( v14 < 0 )
      {
        t->at<u8>(142) = 4;
        t->at<u8>(143) = 31;
      }
    }
    t->at<u16>(156) = 0;
  }
  else if ( (g_pad[0].repeat & 4) != 0 )
  {
    v15 = t->at<u8>(142) + 1;
    t->at<u8>(142) = P(v15);
    if ( v15 > 4 )
    {
      t->at<u8>(142) = 4;
      v16 = t->at<u8>(143) + 1;
      t->at<u8>(143) = P(v16);
      if ( v16 > 31 )
      {
        t->at<u8>(142) = 0;
        t->at<u8>(143) = 0;
      }
    }
    t->at<u16>(156) = 0;
  }
  else if ( (g_pad[0].repeat & 1) != 0 )
  {
    t->at<u8>(143) -= 5;
    if ( (t->at<u8>(143) & 0x80u) != 0 )
    {
      t->at<u8>(142) = 0;
      t->at<u8>(143) = 0;
    }
    t->at<u16>(156) = 0;
  }
  else if ( (g_pad[0].repeat & 2) != 0 )
  {
    t->at<u8>(143) += 5;
    if ( (s8)t->at<u8>(143) > 31 )
    {
      t->at<u8>(142) = 4;
      t->at<u8>(143) = 31;
    }
    t->at<u16>(156) = 0;
  }
  else if ( (&G<s16>(0x8047858C))[0] && !t->at<u32>(32) )
  {
    if ( (u16)(g_pad[0].cstickAngle + 0x2000) >> 14 == 2 )
    {
      t->at<u8>(143) += 5;
      if ( (s8)t->at<u8>(143) > 31 )
      {
        t->at<u8>(143) = 31;
        t->at<u8>(142) = 4;
      }
    }
    else if ( !((u16)(g_pad[0].cstickAngle + 0x2000) >> 14) )
    {
      t->at<u8>(143) -= 5;
      if ( (t->at<u8>(143) & 0x80u) != 0 )
      {
        t->at<u8>(143) = 0;
        t->at<u8>(142) = 0;
      }
    }
    t->at<u32>(32) = 10;
  }
  v17 = t->at<u32>(32);
  if ( v17 > 0 )
    t->at<u32>(32) = P(v17 - 1);
  v18 = P(&G<u8>(0x804A29B8));
  v19 = 0;
  v20 = 36;
  do
  {
    if ( mem<u32>(reinterpret_cast<u8*>(v18) + 48) )
    {
      v21 = v19 + 400;
      if ( (mem<s32>(gc<u8>(0x804A2060) + 4 * (((s16)(v19 + 400) >> 5) + 739 + (v21 < 0 && (((u8)v19 - 112) & 0x1F) != 0))) & (1 << (rol32((v21 << 27) - ((u32)v21 >> 31), 5) + (v21 < 0)))) == 0 )
      {
        v22 = P(&(&g_frameCount)[((s16)(v19 + 400) >> 5) + ((s16)(v19 + 400) < 0 && (((u8)v19 - 112) & 0x1F) != 0)]);
        v23 = 4 * (((u64)v19 >> 5) + (v19 < 0 && (v19 & 0x1F) != 0)) + 40;
        mem<s32>(v22 + (739)) |= 1 << (rol32((v21 << 27) - ((u32)v21 >> 31), 5) + (v21 < 0));
        mem<u32>(&(&G<u8>(0x804A29B8))[v23]) |= 1 << (rol32((v19 << 27) - ((u32)v19 >> 31), 5) + (v19 < 0));
      }
    }
    v18 += 4;
    ++v19;
    --v20;
  }
  while ( v20 );
  for ( i = 0; i < 35; ++i )
  {
    v25 = i + 1;
    v26 = i + 3;
    v27 = 36 - (i + 1);
    if ( i + 1 < 36 )
    {
      do
      {
        v28 = (&G<u8>(0x804A29B8))[v26];
        v29 = (&G<u8>(0x804A29B8))[v25 + 3];
        if ( mem<u32>(&(&G<u8>(0x804A29B8))[4 * v28 + 48]) < mem<u32>(&(&G<u8>(0x804A29B8))[4 * v29 + 48]) )
        {
          (&G<u8>(0x804A29B8))[v26] = v29;
          (&G<u8>(0x804A29B8))[v25 + 3] = v28;
        }
        ++v25;
        --v27;
      }
      while ( v27 );
    }
  }
  v30 = 0;
  v31 = 57;
  v32 = ((v9 + 155) << 16) | 0xFF0000FF;
  do
  {
    v33 = (&G<u8>(0x804A29B8))[(s8)t->at<u8>(143) + 3 + v30];
    if ( mem<u32>(&(&G<u8>(0x804A29B8))[4 * v33 + 48]) )
    {
      v35 = (s64)(&G<u8>(0x804A29B8))[(s8)t->at<u8>(143) + 3 + v30] << 27;
      if ( (mem<u32>(&(&G<u8>(0x804A29B8))[4 * (u32)((u64)(v35) >> 32) + 40 + 4 * (v33 < 0 && (v33 & 0x1F) != 0)]) & (1 << (rol32(v35 - ((u32)v33 >> 31), 5) + (v33 < 0)))) != 0 )
        v34 = v32;
      else
        v34 = -1;
    }
    else
    {
      v34 = 1347440895;
    }
    disp_sprite(3, v31, 791, v34, 18, 5, nullptr);
    ++v30;
    v31 += 62;
  }
  while ( v30 < 5 );
  disp_sprite2(9, 62 * (s8)t->at<u8>(142) + 59, P((gc<u8>(0x80315140))), (v12 + 100) | 0xFF000000, 18, 4);
  disp_sprite(622, 57, 792, 0x64FF6480u, 18, 5, nullptr);
  v36 = t->at<u8>(143);
  v56 = v36 ^ 0x80000000;
  v55 = (s32)(f32)((f32)(7.783f * (f32)((f64)(s32)(v36))) + 69.0f);
  v58 = (s32)(f32)((f32)((f32)(7.783f * (f32)((f64)(s32)(v36))) + 69.0f) + 46.727f);
  disp_panel(623, v55, 632, v58, 0xC1C1C1FF, 18, 5);
  v37 = 0;
  v38 = 64;
  v39 = 93;
  v40 = (s8)t->at<u8>(143);
  v41 = 75;
  v42 = 63;
  v43 = 87;
  do
  {
    v44 = 4 * (&G<u8>(0x804A29B8))[v40 + 3];
    if ( mem<u32>(&(&G<u8>(0x804A29B8))[v44 + 48]) )
    {
      v45 = name2id("heya");
      print_mes2(160, v38, 24, -1, -1, v45, mem<u32>(&v53[v44]), 4);
      v46 = name2id("heya");
      print_mes2(20, v38, 24, -1, -1, v46, 47, 4);
      v47 = mem<u32>(&(&G<u8>(0x804A29B8))[4 * (&G<u8>(0x804A29B8))[v40 + 3] + 48]);
      v48 = v47 / 0xE10 % 0x3C;
      v49 = v47 / 0x3C % 0x3C;
      sw_disp_spkazu_demoview(P(v47 / 0x34BC0), 22, v39, 3, -1);
      sw_disp_spkazu_demoview(P(v48), 67, v39, 3, -1);
      sw_disp_spkazu_demoview(P(v49), 108, v39, 3, -1);
      disp_sprite(67, v39, 571, 0xFFFFFFFF, 17, 3, nullptr);
      disp_sprite(108, v39, 571, 0xFFFFFFFF, 17, 3, nullptr);
      if ( v48 < 10 )
        result = sw_disp_spkazu_demoview(0, 54, v39, 3, -1);
      if ( v49 < 10 )
        result = sw_disp_spkazu_demoview(0, 95, v39, 3, -1);
    }
    else
    {
      v51 = name2id("heya");
      print_mes2(14, v41, 24, -1, -1, v51, 21, 4);
      disp_dic(160, v42, 10, 92, 7, 255, 4);
      disp_dic(160, v43, 10, 92, 7, 255, 4);
    }
    ++v37;
    v39 += 62;
    v41 += 62;
    v42 += 62;
    v43 += 62;
    ++v40;
    v38 += 62;
  }
  while ( v37 < 5 );
  return;
}

// 800BD8CC pwvender_sys__FP7task_st
void pwvender_sys(task_st* t) {
    alignas(8) u8 frame_[2304] = {};  // original stack layout
    s16& v66 = *reinterpret_cast<s16*>(frame_ + 24);
    char (&v67)[20] = *reinterpret_cast<char (*)[20]>(frame_ + 28);
    u32 (&v68)[10] = *reinterpret_cast<u32 (*)[10]>(frame_ + 48);
    u32 (&v69)[13] = *reinterpret_cast<u32 (*)[13]>(frame_ + 88);
    s32& v70 = *reinterpret_cast<s32*>(frame_ + 140);
    s32& v71 = *reinterpret_cast<s32*>(frame_ + 144);
    s32& v72 = *reinterpret_cast<s32*>(frame_ + 148);
    s32& v73 = *reinterpret_cast<s32*>(frame_ + 152);
    s32& v74 = *reinterpret_cast<s32*>(frame_ + 156);
    u32 (&v75)[40] = *reinterpret_cast<u32 (*)[40]>(frame_ + 160);
    u8 (&v76)[600] = *reinterpret_cast<u8 (*)[600]>(frame_ + 320);
    s64& v78 = *reinterpret_cast<s64*>(frame_ + 2128);
    s64& v79 = *reinterpret_cast<s64*>(frame_ + 2136);
    s64& v80 = *reinterpret_cast<s64*>(frame_ + 2144);
    f64& v81 = *reinterpret_cast<f64*>(frame_ + 2152);
    f64& v82 = *reinterpret_cast<f64*>(frame_ + 2160);
    s32& v84 = *reinterpret_cast<s32*>(frame_ + 2172);
    s64& v85 = *reinterpret_cast<s64*>(frame_ + 2176);
    s64& v86 = *reinterpret_cast<s64*>(frame_ + 2184);
    s64& v87 = *reinterpret_cast<s64*>(frame_ + 2192);
    f64& v88 = *reinterpret_cast<f64*>(frame_ + 2200);
    f64& v89 = *reinterpret_cast<f64*>(frame_ + 2208);
    s64& v90 = *reinterpret_cast<s64*>(frame_ + 2216);
    s32& v91 = *reinterpret_cast<s32*>(frame_ + 2224);
    s32* v1 = nullptr;
    s32* v3 = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s8 v14 = 0;
    s8 v15 = 0;
    s32 i = 0;
    u16* v17 = nullptr;
    s16 v18 = 0;
    s16 v19 = 0;
    s16 v20 = 0;
    s16 v21 = 0;
    s16 v22 = 0;
    s16 v23 = 0;
    s16 v24 = 0;
    s16 v25 = 0;
    u16* v26 = nullptr;
    s16 v27 = 0;
    s16 v28 = 0;
    s32 v29 = 0;
    s16 v30 = 0;
    u64 a10 = 0;
    u64 v32 = 0;
    s32 v33 = 0;
    u64 v34 = 0;
    u64 v35 = 0;
    s32* v36 = nullptr;
    s32* v37 = nullptr;
    s32 v38 = 0;
    s32 v39 = 0;
    s32 v40 = 0;
    s32 v41 = 0;
    s32 v42 = 0;
    s32 v43 = 0;
    u64 v44 = 0;
    s32 v45 = 0;
    s32 v46 = 0;
    s32 v47 = 0;
    s32 v48 = 0;
    s32 v49 = 0;
    s8 v50 = 0;
    char* v51 = nullptr;
    s32 v52 = 0;
    s32 v53 = 0;
    s32 v54 = 0;
    u32 v55 = 0;
    u32 v56 = 0;
    s8 v57 = 0;
    s32 v58 = 0;
    s32 v59 = 0;
    s32 v60 = 0;
    u64 v61 = 0;
    u64 v62 = 0;
    u64 v63 = 0;
    u64 v64 = 0;

  v1 = P(v75);
  v3 = P((gc<u8>(0x8026AB40)));
  v69[10] = mem<s32>(gc<u8>(0x8026AB20));
  v69[11] = mem<s32>(gc<u8>(0x8026AB24));
  v69[12] = mem<s32>(gc<u8>(0x8026AB28));
  v70 = mem<s32>(gc<u8>(0x8026AB2C));
  v71 = mem<s32>(gc<u8>(0x8026AB30));
  v72 = mem<s32>(gc<u8>(0x8026AB34));
  v73 = mem<s32>(gc<u8>(0x8026AB38));
  v74 = mem<s32>(gc<u8>(0x8026AB3C));
  v75[0] = mem<s32>(gc<u8>(0x8026AB40));
  v4 = 20;
  do
  {
    v5 = mem<s32>(v3 + (1));
    v3 += 2;
    v6 = mem<s32>(v3);
    mem<s32>(v1 + (1)) = P(v5);
    v1 += 2;
    mem<s32>(v1) = P(v6);
    --v4;
  }
  while ( v4 );
  if ( t->at<u8>(24) != 2 )
    goto LABEL_65;
  if ( t->at<u8>(29) != 1 )
  {
    v12 = g_pad[0].repeat & 8;
    if ( v12 && (g_pad[0].repeat & 1) != 0 )
    {
      v13 = (s16)(v75[4 * t->at<s16>(42) + 4]);
      if ( v13 == -1 )
        goto LABEL_35;
      goto LABEL_34;
    }
    if ( v12 && (g_pad[0].repeat & 2) != 0 )
    {
      v13 = (s16)(v75[4 * t->at<s16>(42) + 1]);
      if ( v13 == -1 )
        goto LABEL_35;
      goto LABEL_34;
    }
    if ( (g_pad[0].repeat & 4) != 0 && (g_pad[0].repeat & 1) != 0 )
    {
      v13 = (s16)(v75[4 * t->at<s16>(42) + 3]);
      if ( v13 == -1 )
        goto LABEL_35;
      goto LABEL_34;
    }
    if ( (g_pad[0].repeat & 4) != 0 && (g_pad[0].repeat & 2) != 0 )
    {
      v13 = (s16)(v75[4 * t->at<s16>(42) + 2]);
      if ( v13 == -1 )
        goto LABEL_35;
      goto LABEL_34;
    }
    if ( v12 )
    {
      v13 = (s16)((u32)(v75[4 * t->at<s16>(42) + 1]) >> 16);
      if ( v13 == -1 )
        goto LABEL_35;
      goto LABEL_34;
    }
    if ( (g_pad[0].repeat & 4) != 0 )
    {
      v13 = (s16)((u32)(v75[4 * t->at<s16>(42) + 3]) >> 16);
      if ( v13 == -1 )
        goto LABEL_35;
      goto LABEL_34;
    }
    if ( (g_pad[0].repeat & 1) != 0 )
    {
      v13 = (s16)((u32)(v75[4 * t->at<s16>(42) + 4]) >> 16);
      if ( v13 == -1 )
        goto LABEL_35;
      goto LABEL_34;
    }
    if ( (g_pad[0].repeat & 2) != 0 )
    {
      v13 = (s16)((u32)(v75[4 * t->at<s16>(42) + 2]) >> 16);
      if ( v13 != -1 )
      {
LABEL_34:
        t->at<u16>(42) = P(v13);
        Se_On(0, 0, 0);
      }
    }
  }
LABEL_35:
  if ( (g_pad[0].trig & 0x100) != 0 )
  {
    Se_On(0, 1, 0);
    v14 = t->at<u8>(28);
    if ( v14 < 8 && !t->at<u8>(29) )
    {
      t->at<u8>(28) = P(v14 + 1);
      switch ( t->at<u16>(42) )
      {
        case 0:
          strcat(P(&t->at<u8>(52)), P((gc<u8>(0x805B127C))));
          break;
        case 1:
          strcat(P(&t->at<u8>(52)), P((gc<u8>(0x805B127C) + 1 * (4))));
          break;
        case 2:
          strcat(P(&t->at<u8>(52)), P((gc<u8>(0x805B127C) + 1 * (8))));
          break;
        case 3:
          strcat(P(&t->at<u8>(52)), P((gc<u8>(0x805B127C) + 1 * (12))));
          break;
        case 4:
          strcat(P(&t->at<u8>(52)), P((gc<u8>(0x805B127C) + 1 * (16))));
          break;
        case 5:
          strcat(P(&t->at<u8>(52)), P((gc<u8>(0x805B127C) + 1 * (20))));
          break;
        case 6:
          strcat(P(&t->at<u8>(52)), P((gc<u8>(0x805B127C) + 1 * (24))));
          break;
        case 7:
          strcat(P(&t->at<u8>(52)), P((gc<u8>(0x805B127C) + 1 * (28))));
          break;
        case 8:
          strcat(P(&t->at<u8>(52)), P((gc<u8>(0x805B127C) + 1 * (32))));
          break;
        case 9:
          strcat(P(&t->at<u8>(52)), P((gc<u8>(0x805B127C) + 1 * (36))));
          break;
        default:
          break;
      }
    }
    v15 = t->at<u8>(28);
    if ( v15 < 8 || t->at<u8>(29) )
    {
      if ( v15 >= 8 && t->at<u8>(29) == 1 )
      {
        gc_memset(P((s32)(&t->at<u8>(52))), 0, 20);
        t->at<u8>(28) = 0;
        t->at<u8>(29) = 0;
        t->at<u16>(44) = 0;
        t->at<u32>(32) = 0;
        t->at<u8>(50) = -1;
        t->at<u8>(51) = -1;
        t->at<u16>(48) = 0;
      }
    }
    else
    {
      t->at<u16>(44) = 0;
      if ( t->at<u8>(28) == 8 )
      {
        for ( i = 0; i < 12; ++i )
        {
          v67[0] = 0;
          v17 = P((gc<u8>(0x8026AC08) + 4 * (100 * i + 4)));
          v18 = mem<u16>(v17) - 2650;
          v19 = mem<u16>(v17 + (1)) - 2650;
          v20 = mem<u16>(v17 + (2)) - 2650;
          v21 = mem<u16>(v17 + (3)) - 2650;
          v22 = mem<u16>(v17 + (4)) - 2650;
          v23 = mem<u16>(v17 + (7));
          v24 = mem<u16>(v17 + (5)) - 2650;
          v25 = mem<u16>(v17 + (6)) - 2650;
          v67[16] = 0;
          v67[17] = 0;
          v67[18] = 0;
          v67[19] = 0;
          v67[0] = -126;
          v67[1] = v18;
          v67[2] = -126;
          v67[3] = v19;
          v67[4] = -126;
          v67[5] = v20;
          v67[6] = -126;
          v67[7] = v21;
          v67[8] = -126;
          v67[9] = v22;
          v67[10] = -126;
          v67[11] = v24;
          v67[12] = -126;
          v67[13] = v25;
          v67[14] = -126;
          v67[15] = v23 - 90;
          if ( !strcmp(P((const char *)&t->at<u8>(52)), P(v67)) && !t->at<u16>(44) )
          {
            v26 = P((u16*)((char*)&G<u8>(0x804A2B78) + 2 * i));
            if ( mem<u16>(v26) )
              t->at<u16>(48) = 1;
            else
              mem<u16>(v26) = 1;
            t->at<u8>(31) = P(i);
            t->at<u16>(44) = 1;
            t->at<u8>(50) = P(i);
            i = 13;
            t->at<u8>(51) = 0;
            t->at<u8>(24) = 4;
            t->at<u16>(46) = 0;
          }
        }
      }
      t->at<u8>(29) = 1;
    }
  }
LABEL_65:
  v27 = hiword(v70);
  v28 = v70 + 7;
  print_font(hiword(v70) + 37, v70 + 7, P(&t->at<u8>(52)), 0, 3);
  v91 = mem<s32>(gc<u8>(0x8026B108));
  v68[7] = mem<s32>(gc<u8>(0x8026B100));
  v29 = t->at<s16>(42);
  v69[0] = mem<s32>(gc<u8>(0x8026B0BC));
  v29 *= 4;
  v68[6] = mem<s32>(gc<u8>(0x8026B0FC));
  v69[1] = mem<s32>(gc<u8>(0x8026B0C0));
  v69[2] = mem<s32>(gc<u8>(0x8026B0C4));
  v69[3] = mem<s32>(gc<u8>(0x8026B0C8));
  v69[4] = mem<s32>(gc<u8>(0x8026B0CC));
  v69[5] = mem<s32>(gc<u8>(0x8026B0D0));
  v69[6] = mem<s32>(gc<u8>(0x8026B0D4));
  v69[7] = mem<s32>(gc<u8>(0x8026B0D8));
  v69[8] = mem<s32>(gc<u8>(0x8026B0DC));
  v69[9] = mem<s32>(gc<u8>(0x8026B0E0));
  v68[0] = mem<s32>(gc<u8>(0x8026B0E4));
  v30 = mem<u32>((char*)v69 + v29);
  v68[1] = mem<s32>(gc<u8>(0x8026B0E8));
  v68[2] = mem<s32>(gc<u8>(0x8026B0EC));
  v68[3] = mem<s32>(gc<u8>(0x8026B0F0));
  v68[4] = mem<s32>(gc<u8>(0x8026B0F4));
  v68[5] = mem<s32>(gc<u8>(0x8026B0F8));
  v68[8] = mem<s32>(gc<u8>(0x8026B104));
  v68[9] = mem<s32>(gc<u8>(0x8026B108));
  disp_sprite(v30, P(mem<u32>((char*)v68 + v29)), 784, 0xFFFFFFFF, 18, -1, nullptr);
  t->at<u16>(40) += 4;
  if ( t->at<s16>(40) >= 556 )
    t->at<u16>(40) = -8;
  disp_sprite2(32, 320, P((gc<u8>(0x803151E4))), 0xFFFFFFFF, 18, -1);
  a10 = name2id("white");
  disp_panel2( 12, 320, 76, 437, t->at<u16>(40), 0, 300.0f, 20, 0x80000000, a10, 0.0f, 1.0f, -1);
  v32 = name2id("new4");
  disp_panel2( 12, 320, 628, 437, 0, 0, 200.0f, 21, 0xFFFFFFFF, v32, 0.0f, 1.0f, -1);
  v33 = t->at<u8>(29);
  if ( v33 )
  {
    if ( v33 != 1 || t->at<u16>(44) )
    {
      if ( v33 == 1 && t->at<u16>(44) == 1 )
      {
        v36 = P((s32*)v76);
        v37 = P((gc<u8>(0x8026A854)));
        v38 = mem<s16>(gc<u8>(0x803169DC) + 2 * ((s8)t->at<u8>(31)));
        v39 = 75;
        do
        {
          v40 = mem<s32>(v37 + (1));
          v37 += 2;
          v41 = mem<s32>(v37);
          mem<s32>(v36 + (1)) = P(v40);
          v36 += 2;
          mem<s32>(v36) = P(v41);
          --v39;
        }
        while ( v39 );
        v66 = 0;
        if ( v38 >= 83 )
        {
          v43 = mem<u32>(&v76[4 * v38 + 4]) - 44;
          set_string_dic(0, 12, v43);
          get_dic(12, v43, P(&v66));
        }
        else
        {
          v42 = mem<u32>(&v76[4 * v38 + 4]);
          set_string_dic(0, 1, v42);
          get_dic(1, v42, P(&v66));
        }
        v44 = name2id("kaiwa02");
        print_mes2(64, 339, 24, -1, -1, v44, t->at<u16>(48) + 256, 6);
        t->at<u32>(32) += 25;
        if ( t->at<s32>(32) > 255 )
          t->at<u32>(32) = 255;
        ++t->at<u16>(46);
        v45 = t->at<u32>(32);
        t->at<u32>(300) = P(v45);
        t->at<u32>(276) = P(v45);
        if ( t->at<u8>(24) == 2 )
        {
          unit_matrix(P(&t->at<u8>(120)));
          v46 = 32 * mem<s16>(gc<u8>(0x803169DC) + 2 * ((s8)t->at<u8>(50)));
          v47 = mem<s16>((char*)(gc<u8>(0x8031565C)) + v46);
          v48 = mem<s16>((char*)(gc<u8>(0x8031565E)) + v46);
          v49 = mem<s16>(gc<u8>(0x80315660) + 2 * (v46 / 2u));
          v78 = v47 ^ 0x80000000 | 0x4330000000000000LL;
          v79 = v48 ^ 0x80000000 | 0x4330000000000000LL;
          v80 = v49 ^ 0x80000000 | 0x4330000000000000LL;
          trans_matrix( (f32)((f64)(s32)(v47)), (f32)((f64)(s32)(v48)), (f32)((f64)(s32)(v49)), P(&t->at<u8>(120)));
          v50 = t->at<u8>(50);
          v51 = P((char*)(gc<u8>(0x80315650)) + 32 * mem<s16>(gc<u8>(0x803169DC) + 2 * (v50)));
          v81 = (mem<s16>(reinterpret_cast<u8*>(v51) + 18) + mem<s16>(reinterpret_cast<u8*>(v51) + 20)) ^ 0x80000000;
          scale_matrix( (f32)(0.4f * (f32)((f32)((f32)((f64)(s32)((mem<s16>(reinterpret_cast<u8*>(v51) + 18) + mem<s16>(reinterpret_cast<u8*>(v51) + 20)))) * 0.5f) / 100.0f)), (f32)(0.4f * (f32)((f32)((f32)((f64)(s32)((mem<s16>(reinterpret_cast<u8*>(v51) + 18) + mem<s16>(reinterpret_cast<u8*>(v51) + 20)))) * 0.5f) / 100.0f)), (f32)(0.4f * (f32)((f32)((f32)((f64)(s32)((mem<s16>(reinterpret_cast<u8*>(v51) + 18) + mem<s16>(reinterpret_cast<u8*>(v51) + 20)))) * 0.5f) / 100.0f)), P(&t->at<u8>(120)));
          v52 = t->at<s16>(46);
          v82 = (v52 << 16) ^ 0x80000000;
          v84 = (s32)(((f64)(s32)((v52 << 16))) / 360.0);
          rot_y_matrix(v84, P(&t->at<u8>(120)));
          v53 = mem<s16>(gc<u8>(0x803169DC) + 2 * ((s8)t->at<u8>(50)));
          v54 = mem<s16>(gc<u8>(0x80315660) + 2 * (16 * v53));
          v55 = -mem<s16>((gc<u8>(0x8031565C)) + 2 * (16 * v53)) ^ 0x80000000;
          v56 = -mem<s16>((gc<u8>(0x8031565E)) + 2 * (16 * v53)) ^ 0x80000000;
          v85 = v55 | 0x4330000000000000LL;
          v86 = v56 | 0x4330000000000000LL;
          v87 = -v54 ^ 0x80000000 | 0x4330000000000000LL;
          trans_matrix( (f32)((f64)(s32)((v55) ^ 0x80000000)), (f32)((f64)(s32)((v56) ^ 0x80000000)), (f32)((f64)(s32)(-v54)), P(&t->at<u8>(120)));
          v57 = t->at<u8>(50);
          v58 = mem<s16>(gc<u8>(0x803169DC) + 2 * (v57));
          v59 = mem<s16>((gc<u8>(0x8031565E)) + 2 * (16 * v58)) - 160;
          v60 = mem<s16>(gc<u8>(0x80315660) + 2 * (16 * v58)) + 1000;
          v88 = (mem<s16>((gc<u8>(0x8031565C)) + 2 * (16 * v58)) - 300) ^ 0x80000000;
          v89 = v59 ^ 0x80000000;
          v90 = v60 ^ 0x80000000 | 0x4330000000000000LL;
          trans_matrix( (f32)((f64)(s32)((mem<s16>((gc<u8>(0x8031565C)) + 2 * (16 * v58)) - 300))), (f32)((f64)(s32)(v59)), (f32)((f64)(s32)(v60)), P(&t->at<u8>(120)));
          v61 = name2id(P(mem<u32>((u32)((gc<u8>(0x80315650))) + 4 * (8 * mem<s16>(gc<u8>(0x803169DC) + 2 * ((s8)t->at<u8>(50))) + 7))));
          disp_obj(P(&t->at<u8>(120)), v61, 0xFFFFFFFF, -17, 13);
        }
        unit_matrix(P(&t->at<u8>(72)));
        trans_matrix(0.0f, 0.0f, 500.0f, P(&t->at<u8>(72)));
        v62 = name2id("white");
        disp_free_poly(P(&t->at<u8>(216)), 1, P(&t->at<u8>(72)), v62, 3, 6, -18);
      }
    }
    else
    {
      v35 = name2id("kaiwa02");
      print_mes2(64, 339, 24, -1, -1, v35, 255, 6);
    }
  }
  else
  {
    v34 = name2id("kaiwa02");
    print_mes2(64, 339, 24, -1, -1, v34, 254, 6);
  }
  v63 = name2id("kaiwa02");
  print_mes2(v27 - 96, v28, 24, -1, -1, v63, 252, 6);
  v64 = name2id("heya");
  disp_mes(500, 277, v64, 13, 0, 255, 6);
  disp_sprite(490, 271, 759, 0xFFFFFFFF, 18, -1, nullptr);
  disp_sprite(25, 271, 785, 0xFFFFFFFF, 18, -1, nullptr);
  return disp_sprite(0, 0, 823, 0xFFFFFFFF, 18, -1, nullptr);
}

// 800BE5D0 pwvender__FP7task_st
void pwvender(task_st* t) {
    s32 v2 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  g_plMode = 2;
  g_plStep = 0;
  v2 = (s8)mem<u8>(a1 + 24);
  if ( v2 == 3 )
  {
    g_dispMode = 3;
    pwvender_sys(P(a1));
    disp_sprite(0, 0, 824, 0xFFFFFFFF, 17, -1, nullptr);
    a1 = P((u32)check_fade());
    if ( !a1 )
    {
      g_plStep = 0;
      g_plMode = 0;
      set_fade_in();
      mem<u32>(t->at<u32>(12) + 16) = 1;
      return kill_task(P(t));
    }
  }
  else if ( v2 >= 3 )
  {
    if ( v2 == 5 )
    {
      g_dispMode = 3;
      if ( !arc_sync(0) )
      {
        t->at<u8>(51) = 1;
        t->at<u8>(24) = 2;
      }
      goto LABEL_22;
    }
    if ( v2 < 5 )
    {
      g_dispMode = 3;
      make_arc_tbl( 0, g_word21CE, P(mem<u32>((u32)((gc<u8>(0x80315650))) + 4 * (8 * (s16)mem<s16>(gc<u8>(0x80316910) + 2 * ((s8)mem<u8>(a1 + 50) + 102)) + 6))));
      make_arc_tbl(1, 99, nullptr);
      load_arc(0);
      ++t->at<u8>(24);
      pwvender_sys(P(t));
      return disp_sprite(0, 0, 824, 0xFFFFFFFF, 17, -1, nullptr);
    }
  }
  else
  {
    if ( v2 != 1 )
    {
      if ( v2 < 1 )
      {
        if ( v2 >= 0 )
        {
          set_fade_out();
          t->at<u16>(40) = 0;
          ++t->at<u8>(24);
          t->at<u8>(31) = 0;
          t->at<u32>(32) = 0;
        }
        return;
      }
      g_dispMode = 3;
      if ( (g_pad[0].trig & 0x200) != 0 && !check_fade() && !t->at<u8>(29) )
      {
        set_fade_out();
        ++t->at<u8>(24);
        Se_On(0, 2, 0);
      }
LABEL_22:
      pwvender_sys(P(t));
      return disp_sprite(0, 0, 824, 0xFFFFFFFF, 17, -1, nullptr);
    }
    a1 = P((u32)check_fade());
    if ( !a1 )
    {
      set_fade_in();
      ++t->at<u8>(24);
      unit_matrix(P(&t->at<u8>(168)));
      return set_win_camera(P(&t->at<u8>(168)), 511.0f);
    }
  }
  return;
}

// 800BE894 make_pwvender__FP7task_st
void make_pwvender(task_st* t) {
    u8* task__FPFP7task_st_vP7task_stUl = nullptr;
    f64 v2 = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;

  task__FPFP7task_st_vP7task_stUl = P((u8*)make_task(pwvender, P(t), 0x242A0000u));
  gc_memset(P(task__FPFP7task_st_vP7task_stUl + 52), 0, 20);
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 40) = 0;
  v2 = -2000.0f;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 42) = 0;
  v3 = 0.0f;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 44) = 0;
  v4 = 2000.0f;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 28) = 0;
  v5 = 40.0f;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 29) = 0;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 24) = 0;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 46) = 0;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 50) = -1;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 51) = 0;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 48) = 0;
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 32) = 0;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 216) = v2;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 220) = v2;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 296) = v3;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 272) = v3;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 248) = v3;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 224) = v3;
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 300) = 0;
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 276) = 0;
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 252) = 0;
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 228) = 0;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 232) = v3;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 236) = v3;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 240) = v4;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 244) = v2;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 256) = v5;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 260) = v3;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 264) = v2;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 268) = v4;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 280) = v3;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 284) = v5;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 288) = v4;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 292) = v4;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 304) = v5;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 308) = v5;
  unit_matrix(P((u8*)(task__FPFP7task_st_vP7task_stUl + 72)));
  return trans_matrix( 0.0f, 0.0f, 2000.0f, P((u8*)(task__FPFP7task_st_vP7task_stUl + 72)));
}

// 800BE9A0 figure_memo_sys__FP7task_st
void figure_memo_sys(task_st* t) {
    alignas(8) u8 frame_[768] = {};  // original stack layout
    u8 (&saved_lr)[604] = *reinterpret_cast<u8 (*)[604]>(frame_ + 4);
    f64& v49 = *reinterpret_cast<f64*>(frame_ + 608);
    f64& v50 = *reinterpret_cast<f64*>(frame_ + 616);
    f64& v51 = *reinterpret_cast<f64*>(frame_ + 624);
    s64& v52 = *reinterpret_cast<s64*>(frame_ + 632);
    f64& v53 = *reinterpret_cast<f64*>(frame_ + 640);
    s32& v55 = *reinterpret_cast<s32*>(frame_ + 652);
    s64& v56 = *reinterpret_cast<s64*>(frame_ + 656);
    s64& v57 = *reinterpret_cast<s64*>(frame_ + 664);
    s64& v58 = *reinterpret_cast<s64*>(frame_ + 672);
    s64& v59 = *reinterpret_cast<s64*>(frame_ + 680);
    f64& v60 = *reinterpret_cast<f64*>(frame_ + 688);
    s64& v61 = *reinterpret_cast<s64*>(frame_ + 696);
    s32 v3 = 0;
    s32 v4 = 0;
    s16 v5 = 0;
    s16 v6 = 0;
    s16 v7 = 0;
    s16* v8 = nullptr;
    s16* v9 = nullptr;
    s16 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s16 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s16 v16 = 0;
    s32 v17 = 0;
    u32 v18 = 0;
    s16 v19 = 0;
    f64 v20 = 0;
    f64 v21 = 0;
    f64 v22 = 0;
    f64 v23 = 0;
    f64 v24 = 0;
    f64 v25 = 0;
    s32 v26 = 0;
    s32 v27 = 0;
    s32 v28 = 0;
    s32 v29 = 0;
    u32 v30 = 0;
    s32 v31 = 0;
    u32 v32 = 0;
    u64 v33 = 0;
    s32 v34 = 0;
    s32* v35 = nullptr;
    s32* v36 = nullptr;
    s32 v37 = 0;
    s32 v38 = 0;
    s32 v39 = 0;
    s32 v40 = 0;
    s32 v41 = 0;
    s16 dic2__Fss = 0;
    s32 v43 = 0;
    u64 v44 = 0;
    u64 v45 = 0;

  v3 = t->at<s16>(56);
  v4 = 0;
  v5 = 91;
  v6 = 99;
  v7 = 6 * v3;
  v8 = P((s16*)&(&g_frameCount)[3 * v3]);
  do
  {
    v9 = P(v8);
    v10 = v7;
    v11 = 0;
    v12 = 0;
    v13 = 0;
    do
    {
      if ( mem<s16>(v9 + (1318)) > 0 )
      {
        v14 = mem<s32>(gc<u8>(0x804A2060) + 4 * ((s16)(v10 + 600) / 32 + 739)) & (1 << (rol32(((s16)(v10 + 600) << 27) - ((u32)(s16)(v10 + 600) >> 31), 5) + ((s16)(v10 + 600) < 0)));
        disp_sprite( t->at<u16>(60) + v13 + 163, v5, ((v14 != 0 ? -1 : v14 != 0) >> 31) + 659, 0xFFFFFFFF, 18, 5, nullptr);
        ++v11;
      }
      ++v12;
      ++v10;
      v13 += 34;
      ++v9;
    }
    while ( v12 < 6 );
    if ( v11 <= 0 )
      disp_dic(t->at<u16>(60) + 10, v6, 10, 95, 0, 255, 5);
    else
      disp_dic(t->at<u16>(60) + 10, v6, 12, v3 + 270, 0, 255, 5);
    v15 = mem<s16>(v8 + (1318)) > 0;
    if ( mem<s16>(v8 + (1319)) > 0 )
      ++v15;
    if ( mem<s16>(v8 + (1320)) > 0 )
      ++v15;
    if ( mem<s16>(v8 + (1321)) > 0 )
      ++v15;
    if ( mem<s16>(v8 + (1322)) > 0 )
      ++v15;
    if ( mem<s16>(v8 + (1323)) > 0 )
      ++v15;
    if ( v15 == 6 )
      disp_sprite(t->at<u16>(60) + 8, v5, 656, 0xFFFFFFFF, 18, 7, nullptr);
    ++v4;
    v6 += 46;
    v8 += 6;
    v7 += 6;
    ++v3;
    v5 += 46;
  }
  while ( v4 < 6 );
  disp_sprite( t->at<u16>(60) + 34 * t->at<u16>(50) + 163, 46 * t->at<u16>(52) + 91, 657, 0xFFFFFFFF, 18, 4, nullptr);
  v16 = t->at<u16>(60);
  v49 = t->at<s16>(56) ^ 0x80000000;
  v50 = (s32)(f32)((f32)((f32)((f64)(s32)(t->at<s16>(56))) * 10.52f) + 83.0f);
  v51 = (s32)(f32)(63.120003f + (f32)((f32)((f32)((f64)(s32)(t->at<s16>(56))) * 10.52f) + 83.0f));
  disp_panel(v16 + 375, (s16)(v50), v16 + 382, (s16)(v51), 0xC1C1C1FF, 18, 6);
  v17 = t->at<s16>(46);
  if ( v17 > -1 && t->at<u8>(24) != 8 )
  {
    v18 = 32 * v17;
    v19 = t->at<u16>(114);
    v21 = 0.5f;
    v22 = 100.0f;
    v23 = 2.0f;
    v51 = (mem<s16>((char*)(gc<u8>(0x80315650)) + v18 + 18) + mem<s16>((char*)(gc<u8>(0x80315650)) + v18 + 20)) ^ 0x80000000;
    v24 = v51;
    t->at<u16>(114) = P(v19 + 1);
    v25 = (f32)((f32)v23 * (f32)((f32)((f32)((f32)v24 - (f32)v20) * (f32)v21) / (f32)v22));
    unit_matrix(P(&t->at<u8>(140)));
    v26 = mem<s16>((char*)(gc<u8>(0x80315650)) + v18 + 16);
    v27 = mem<s16>((char*)(gc<u8>(0x80315650)) + v18 + 14);
    v50 = mem<s16>((char*)(gc<u8>(0x80315650)) + v18 + 12) ^ 0x80000000;
    v49 = v27 ^ 0x80000000;
    v52 = v26 ^ 0x80000000 | 0x4330000000000000LL;
    trans_matrix( (f32)((f64)(s32)(mem<s16>((char*)(gc<u8>(0x80315650)) + v18 + 12))), (f32)((f64)(s32)(v27)), (f32)((f64)(s32)(v26)), P(&t->at<u8>(140)));
    scale_matrix(v25, v25, v25, P(&t->at<u8>(140)));
    v28 = t->at<s16>(114);
    v53 = ((v28 + 20) << 16) ^ 0x80000000;
    v55 = (s32)(((f64)(s32)(((v28 + 20) << 16))) / 360.0);
    rot_y_matrix(v55, P(&t->at<u8>(140)));
    v29 = mem<s16>(gc<u8>(0x80315660) + 2 * (v18 / 2));
    v30 = -mem<s16>((char*)(gc<u8>(0x8031565E)) + v18) ^ 0x80000000;
    v56 = -mem<s16>((char*)(gc<u8>(0x8031565C)) + v18) ^ 0x80000000 | 0x4330000000000000LL;
    v57 = v30 | 0x4330000000000000LL;
    v58 = -v29 ^ 0x80000000 | 0x4330000000000000LL;
    trans_matrix( (f32)((f64)(s32)(-mem<s16>((char*)(gc<u8>(0x8031565C)) + v18))), (f32)((f64)(s32)((v30) ^ 0x80000000)), (f32)((f64)(s32)(-v29)), P(&t->at<u8>(140)));
    v31 = mem<s16>((char*)(gc<u8>(0x8031565E)) + v18);
    v32 = (mem<s16>(gc<u8>(0x80315660) + 2 * (v18 / 2)) + 6000) ^ 0x80000000;
    v59 = (mem<s16>((char*)(gc<u8>(0x8031565C)) + v18) + 2400) ^ 0x80000000 | 0x4330000000000000LL;
    v60 = v31 ^ 0x80000000;
    v61 = v32 | 0x4330000000000000LL;
    trans_matrix( (f32)((f64)(s32)((mem<s16>((char*)(gc<u8>(0x8031565C)) + v18) + 2400))), (f32)((f64)(s32)(v31)), (f32)((f64)(s32)((v32) ^ 0x80000000)), P(&t->at<u8>(140)));
    v33 = name2id(P(mem<u32>((char*)(gc<u8>(0x80315650)) + v18 + 28)));
    disp_obj(P(&t->at<u8>(140)), v33, 0xFFFFFFFF, -17, 13);
  }
  v34 = t->at<s16>(52) + t->at<s16>(56);
  if ( *((s16*)&(&g_frameCount)[3 * v34 + 659] + t->at<s16>(50)) > 0 )
  {
    disp_dic(24, 385, 12, v34 + 60, 0, 255, 5);
    v35 = P((s32*)saved_lr);
    v36 = P((gc<u8>(0x8026A854)));
    v37 = (s16)mem<s16>(gc<u8>(0x80316910) + 2 * (6 * t->at<s16>(52) + 6 * t->at<s16>(56) + t->at<s16>(50)));
    v38 = 75;
    do
    {
      v39 = mem<s32>(v36 + (1));
      v36 += 2;
      v40 = mem<s32>(v36);
      mem<s32>(v35 + (1)) = P(v39);
      v35 += 2;
      mem<s32>(v35) = P(v40);
      --v38;
    }
    while ( v38 );
    if ( v37 >= 83 )
    {
      v43 = mem<u32>(&saved_lr[4 * v37 + 4]) - 44;
      disp_dic(24, 413, 12, v43, 0, 255, 5);
      dic2__Fss = get_dic2(12, v43);
    }
    else
    {
      v41 = mem<u32>(&saved_lr[4 * v37 + 4]);
      disp_dic(24, 413, 1, v41, 0, 255, 5);
      dic2__Fss = get_dic2(1, v41);
    }
    v44 = name2id("subgamen");
    v61 = dic2__Fss ^ 0x80000000;
    v60 = (s32)(f32)(34.0f + (f32)((f64)(s32)(dic2__Fss)));
    disp_mes((s16)(v60), 413, v44, 535, 0, 255, 4);
  }
  disp_sprite(t->at<u16>(60), 60, 655, 0xFFFFFFFF, 18, 6, nullptr);
  if ( t->at<u8>(24) != 8 )
    disp_sprite(0, 0, 540, 0xFFFFFFFF, 18, -1, nullptr);
  v45 = name2id("subgamen");
  disp_mes(436, 350, v45, 536, 0, 255, 4);
  return;
}

// 800BF0E8 figure_memo__FP7task_st
void figure_memo(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = mem<u8>(a1 + 24);
  switch ( v2 )
  {
    case 0u:
      set_fade_out();
      ++t->at<u8>(24);
      goto LABEL_61;
    case 1u:
      a1 = P((u32)check_fade());
      if ( !a1 )
      {
        set_fade_in();
        ++t->at<u8>(24);
      }
      goto LABEL_61;
    case 2u:
    case 3u:
      mem<u8>(a1 + 24) = P(v2 + 1);
      disp_sprite(0, 0, 824, 0xFFFFFFFF, 18, 6, nullptr);
      goto LABEL_61;
    case 4u:
      v3 = mem<s16>(a1 + 60);
      if ( v3 != 24 )
      {
        t->at<u16>(60) = P(v3 + 30);
        if ( t->at<s16>(60) > 24 )
        {
          t->at<u16>(60) = 24;
          ++t->at<u8>(24);
        }
      }
      figure_memo_sys(P(t));
      disp_sprite(0, 0, 539, 0xFFFFFFFF, 18, -1, nullptr);
      goto LABEL_61;
    case 5u:
      g_dispMode = 3;
      figure_memo_sys(P(a1));
      disp_sprite(0, 0, 539, 0xFFFFFFFF, 18, -1, nullptr);
      if ( (g_pad[0].repeat & 8) != 0 )
      {
        t->at<u16>(46) = -1;
        t->at<u16>(58) = -1;
        if ( (s16)--t->at<u16>(52) < 0 )
        {
          t->at<u16>(52) = 0;
          v4 = t->at<s16>(56);
          if ( v4 <= 0 )
          {
            t->at<u16>(56) = 19;
            t->at<u16>(52) = 5;
          }
          else
          {
            t->at<u16>(56) = P(v4 - 1);
          }
        }
        t->at<u16>(112) = 0;
        t->at<u16>(114) = 0;
      }
      else if ( (g_pad[0].repeat & 4) != 0 )
      {
        t->at<u16>(46) = -1;
        t->at<u16>(58) = -1;
        if ( (s16)++t->at<u16>(52) > 5 )
        {
          t->at<u16>(52) = 5;
          v5 = t->at<s16>(56);
          if ( v5 >= 19 )
          {
            t->at<u16>(56) = 0;
            t->at<u16>(52) = 0;
          }
          else
          {
            t->at<u16>(56) = P(v5 + 1);
          }
        }
        t->at<u16>(112) = 0;
        t->at<u16>(114) = 0;
      }
      else if ( (g_pad[0].repeat & 1) != 0 )
      {
        t->at<u16>(46) = -1;
        t->at<u16>(58) = -1;
        if ( (s16)--t->at<u16>(50) < 0 )
          t->at<u16>(50) = 5;
        t->at<u16>(112) = 0;
        t->at<u16>(114) = 0;
      }
      else if ( (g_pad[0].repeat & 2) != 0 )
      {
        t->at<u16>(46) = -1;
        t->at<u16>(58) = -1;
        if ( (s16)++t->at<u16>(50) > 5 )
          t->at<u16>(50) = 0;
        t->at<u16>(112) = 0;
        t->at<u16>(114) = 0;
      }
      else if ( (g_pad[0].trig & 0x100) != 0 )
      {
        v6 = t->at<s16>(50);
        v7 = t->at<s16>(52) + t->at<s16>(56);
        if ( mem<s16>(gc<u8>(0x804A2AAC) + 2 * (6 * v7 + v6)) <= 0 )
        {
          t->at<u16>(112) = 3;
        }
        else
        {
          if ( t->at<s16>(58) != v6 + 6 * v7 )
          {
            make_arc_tbl( 0, g_word21CE, P(mem<u32>((u32)((gc<u8>(0x80315650))) + 4 * (8 * (s16)mem<s16>(gc<u8>(0x80316910) + 2 * (6 * v7 + v6)) + 6))));
            make_arc_tbl(1, 99, nullptr);
            load_arc(0);
            t->at<u8>(24) = 7;
            t->at<u16>(58) = P(t->at<u16>(50) + 6 * (t->at<u16>(52) + t->at<u16>(56)));
            t->at<u16>(46) = -1;
            v8 = (s16)(t->at<u16>(50) + 6 * (t->at<u16>(52) + t->at<u16>(56)) + 600);
            mem<s32>(gc<u8>(0x804A2060) + 4 * (v8 / 32 + 739)) |= 1 << (rol32((v8 << 27) - ((u32)v8 >> 31), 5) + (v8 < 0));
          }
          t->at<u16>(112) = 1;
        }
      }
      else if ( (g_pad[0].trig & 0x800) != 0 )
      {
        mem<u8>(t->at<u32>(40)) = -1;
        ++t->at<u8>(24);
        t->at<u16>(112) = 2;
      }
      if ( t->at<u16>(60) == 24 && !t->at<u32>(32) && (&G<s16>(0x8047858C))[0] )
      {
        if ( (u16)(g_pad[0].cstickAngle + 0x2000) >> 14 == 2 )
        {
          t->at<u16>(56) += 6;
          if ( t->at<s16>(56) <= 19 )
          {
            t->at<u32>(32) = 10;
            t->at<u16>(58) = -1;
            t->at<u16>(46) = -1;
          }
          else
          {
            t->at<u16>(56) = 19;
            t->at<u16>(52) = 5;
          }
        }
        else if ( !((u16)(g_pad[0].cstickAngle + 0x2000) >> 14) )
        {
          t->at<u16>(56) -= 6;
          if ( t->at<s16>(56) >= 0 )
          {
            t->at<u32>(32) = 10;
            t->at<u16>(58) = -1;
            t->at<u16>(46) = -1;
          }
          else
          {
            t->at<u16>(56) = 0;
            t->at<u16>(52) = 0;
          }
        }
      }
      v9 = t->at<u32>(32);
      if ( v9 > 0 )
        t->at<u32>(32) = P(v9 - 1);
      a1 = P((u32)g_pad[0].held);
      if ( (g_pad[0].trig & 0x200) != 0 )
      {
        a1 = P((u32)check_fade());
        if ( !a1 )
        {
          a1 = P(t->at<u32>(40));
          if ( mem<u8>(a1) == 100 )
          {
            a1 = P((u32)8);
            t->at<u8>(24) = 8;
            t->at<u16>(112) = 2;
          }
        }
      }
      goto LABEL_61;
    case 6u:
      g_dispMode = 3;
      figure_memo_sys(P(a1));
      disp_sprite(0, 0, 539, 0xFFFFFFFF, 18, -1, nullptr);
      a1 = P((u32)check_fade());
      if ( a1 )
        goto LABEL_61;
      mem<u32>(t->at<u32>(12) + 16) = 1;
      kill_task(P(t));
      break;
    case 7u:
      figure_memo_sys(P(a1));
      disp_sprite(0, 0, 539, 0xFFFFFFFF, 18, -1, nullptr);
      a1 = P((u32)arc_sync(0));
      if ( !a1 )
      {
        unit_matrix(P(&t->at<u8>(188)));
        set_win_camera(P(&t->at<u8>(188)), 512.0f);
        t->at<u8>(24) = 5;
        a1 = P((u32)(gc<u8>(0x80316910) + 2 * (6 * t->at<s16>(52) + 6 * t->at<s16>(56))));
        t->at<u16>(46) = P(mem<u16>((a1 + (2 * t->at<s16>(50)))));
      }
      goto LABEL_61;
    case 8u:
      figure_memo_sys(P(a1));
      a1 = P((u32)t->at<s16>(60));
      t->at<u16>(60) = P((u16)a1 - 30);
      if ( t->at<s16>(60) >= -388 )
        goto LABEL_61;
      mem<u8>(t->at<u32>(40)) = 0;
      kill_task(P(t));
      break;
    default:
LABEL_61:
      v10 = t->at<s16>(112);
      if ( v10 != -1 )
      {
        Se_On(0, v10, 0);
        t->at<u16>(112) = -1;
      }
      break;
  }
  return;
}

// 800BF778 make_figure_memo__FP7task_stPc
s32 make_figure_memo(task_st* t, const char* a2) {
    u8* task__FPFP7task_st_vP7task_stUl = nullptr;
    s16* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;

  task__FPFP7task_st_vP7task_stUl = P((u8*)make_task( figure_memo, P(t), 0x2429FFFFu));
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 40) = P(a2);
  v4 = P((s16*)&g_frameCount);
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 44) = 0;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 48) = -8;
  v5 = P(task__FPFP7task_st_vP7task_stUl + 24);
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 50) = 0;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 52) = 0;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 54) = 0;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 56) = 0;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 46) = -1;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 58) = -1;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 60) = -388;
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 32) = 0;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 112) = -1;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 114) = 0;
  v6 = 25;
  do
  {
    mem<u16>(v5 + 38) = 0;
    if ( mem<s16>(v4 + (1318)) > 0 )
      ++mem<u16>(v5 + 38);
    if ( mem<s16>(v4 + (1319)) > 0 )
      ++mem<u16>(v5 + 38);
    if ( mem<s16>(v4 + (1320)) > 0 )
      ++mem<u16>(v5 + 38);
    if ( mem<s16>(v4 + (1321)) > 0 )
      ++mem<u16>(v5 + 38);
    if ( mem<s16>(v4 + (1322)) > 0 )
      ++mem<u16>(v5 + 38);
    if ( mem<s16>(v4 + (1323)) > 0 )
      ++mem<u16>(v5 + 38);
    v5 += 2;
    v4 += 6;
    --v6;
  }
  while ( v6 );
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 24) = 4;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 25) = 0;
  return 4;
}

// 800BF8D8 figure_one_sys__FP7task_st
void figure_one_sys(task_st* t) {
    alignas(8) u8 frame_[768] = {};  // original stack layout
    u32 (&v64)[5] = *reinterpret_cast<u32 (*)[5]>(frame_ + 8);
    u32 (&v65)[151] = *reinterpret_cast<u32 (*)[151]>(frame_ + 28);
    s64& v66 = *reinterpret_cast<s64*>(frame_ + 632);
    s64& v67 = *reinterpret_cast<s64*>(frame_ + 640);
    s64& v68 = *reinterpret_cast<s64*>(frame_ + 648);
    f64& v69 = *reinterpret_cast<f64*>(frame_ + 656);
    s32& v71 = *reinterpret_cast<s32*>(frame_ + 668);
    f64& v72 = *reinterpret_cast<f64*>(frame_ + 672);
    s32& v74 = *reinterpret_cast<s32*>(frame_ + 684);
    f64& v75 = *reinterpret_cast<f64*>(frame_ + 688);
    s64& v76 = *reinterpret_cast<s64*>(frame_ + 696);
    s64& v77 = *reinterpret_cast<s64*>(frame_ + 704);
    s64& v78 = *reinterpret_cast<s64*>(frame_ + 712);
    f64& v79 = *reinterpret_cast<f64*>(frame_ + 720);
    s64& v80 = *reinterpret_cast<s64*>(frame_ + 728);
    u8* v1 = nullptr;
    s32 v2 = 0;
    s32 v3 = 0;
    char* v4 = nullptr;
    f64 v5 = 0;
    f64 v7 = 0;
    u32 v8 = 0;
    f64 v9 = 0;
    f64 v11 = 0;
    u32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    u32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    u8* v21 = nullptr;
    s32 v22 = 0;
    s32 v23 = 0;
    u8* v24 = nullptr;
    s32 v25 = 0;
    s32 v26 = 0;
    u32 v27 = 0;
    s32 v28 = 0;
    s32 v29 = 0;
    s32 v30 = 0;
    s32 v31 = 0;
    s32 v32 = 0;
    s32 v33 = 0;
    u8* v34 = nullptr;
    s32 v35 = 0;
    u32 v36 = 0;
    u32 v37 = 0;
    u64 v38 = 0;
    s32* v39 = nullptr;
    s32* v40 = nullptr;
    s32 v41 = 0;
    s32 v42 = 0;
    s32 v43 = 0;
    s32 v44 = 0;
    s32 v45 = 0;
    s32 v46 = 0;
    u64 v47 = 0;
    u64 v48 = 0;
    u64 v49 = 0;
    u64 v50 = 0;
    u64 v51 = 0;
    s32 v52 = 0;
    char* v53 = nullptr;
    char* v54 = nullptr;
    char* v55 = nullptr;
    char* v56 = nullptr;
    s32 result = 0;
    char* v58 = nullptr;
    char* v59 = nullptr;
    char* str__FPce = nullptr;
    char* v61 = nullptr;
    char* v62 = nullptr;
    char* v63 = nullptr;

  v1 = P(&t->at<u8>(24));
  v64[0] = mem<s32>(gc<u8>(0x8026AABC));
  v64[1] = mem<s32>(gc<u8>(0x8026AAC0));
  v64[2] = mem<s32>(gc<u8>(0x8026AAC4));
  v64[3] = mem<s32>(gc<u8>(0x8026AAC8));
  v64[4] = mem<s32>(gc<u8>(0x8026AACC));
  v65[0] = mem<s32>(gc<u8>(0x8026AAD0));
  if ( (g_pad[0].held & 8) != 0 )
  {
    t->at<u16>(48) -= 5;
    goto LABEL_20;
  }
  if ( (g_pad[0].held & 4) != 0 )
  {
    t->at<u16>(48) += 5;
    goto LABEL_20;
  }
  if ( (g_pad[0].held & 1) != 0 )
  {
    t->at<u16>(50) += 5;
    goto LABEL_20;
  }
  if ( (g_pad[0].held & 2) != 0 )
  {
    t->at<u16>(50) -= 5;
    goto LABEL_20;
  }
  if ( (g_pad[0].trig & 0x200) != 0 && !check_fade() )
  {
    *v1 = 4;
    at<u16>(v1, 56) = 2;
    goto LABEL_20;
  }
  if ( (g_pad[0].repeat & 0x40) != 0 )
  {
    if ( (s16)--at<u16>(v1, 28) < 0 )
      at<u16>(v1, 28) = 5;
  }
  else
  {
    if ( (g_pad[0].repeat & 0x20) == 0 )
      goto LABEL_20;
    if ( (s16)++at<u16>(v1, 28) > 5 )
      at<u16>(v1, 28) = 0;
  }
  at<u16>(v1, 24) = 0;
  at<u16>(v1, 26) = 0;
  v2 = at<s16>(v1, 28);
  v3 = 6 * at<s16>(v1, 30);
  v4 = P((char*)(gc<u8>(0x80315650)) + 32 * (s16)mem<s16>(gc<u8>(0x80316910) + 2 * (v3 + v64[v2])));
  v66 = ((mem<s16>(reinterpret_cast<u8*>(v4) + 18) + mem<s16>(reinterpret_cast<u8*>(v4) + 20)) / 2) ^ 0x80000000;
  at<f32>(v1, 40) = (f64)(s32)(((mem<s16>(reinterpret_cast<u8*>(v4) + 18) + mem<s16>(reinterpret_cast<u8*>(v4) + 20)) / 2));
LABEL_20:
  if ( (g_pad[0].held & 0x400) != 0 )
  {
    v5 = (f32)(at<f32>(v1, 40) + 1.0f);
    at<f32>(v1, 40) = v5;
    v7 = at<f32>(v1, 40);
    v8 = mem<s16>((u32)((gc<u8>(0x80315650))) + 2 * (16 * (s16)mem<s16>(gc<u8>(0x80316910) + 2 * (6 * at<s16>(v1, 30) + v64[at<s16>(v1, 28)])) + 10)) ^ 0x80000000;
    v66 = v8;
    if ( v7 > (f32)((f64)(s32)((v8) ^ 0x80000000)) )
    {
      v66 = v8 | 0x4330000000000000LL;
      at<f32>(v1, 40) = (f64)(s32)((v8) ^ 0x80000000);
    }
  }
  else if ( (g_pad[0].held & 0x800) != 0 )
  {
    v9 = (f32)(at<f32>(v1, 40) - 1.0f);
    at<f32>(v1, 40) = v9;
    v11 = at<f32>(v1, 40);
    v12 = mem<s16>((u32)((gc<u8>(0x80315650))) + 2 * (16 * (s16)mem<s16>(gc<u8>(0x80316910) + 2 * (6 * at<s16>(v1, 30) + v64[at<s16>(v1, 28)])) + 9)) ^ 0x80000000;
    v66 = v12;
    if ( v11 < (f32)((f64)(s32)((v12) ^ 0x80000000)) )
    {
      v66 = v12 | 0x4330000000000000LL;
      at<f32>(v1, 40) = (f64)(s32)((v12) ^ 0x80000000);
    }
  }
  v13 = v64[at<s16>(v1, 28)];
  if ( v1[v13 + 17] )
  {
    unit_matrix(P(&v1[48 * v13 + 60]));
    v14 = v64[at<s16>(v1, 28)];
    v15 = 32 * (s16)mem<s16>(gc<u8>(0x80316910) + 2 * (6 * at<s16>(v1, 30) + v14));
    v16 = mem<s16>((char*)(gc<u8>(0x8031565C)) + v15);
    v17 = mem<s16>((char*)(gc<u8>(0x8031565E)) + v15);
    v18 = mem<s16>(gc<u8>(0x80315660) + 2 * (v15 / 2));
    v66 = v16 ^ 0x80000000 | 0x4330000000000000LL;
    v67 = v17 ^ 0x80000000 | 0x4330000000000000LL;
    v68 = v18 ^ 0x80000000 | 0x4330000000000000LL;
    trans_matrix( (f32)((f64)(s32)(v16)), (f32)((f64)(s32)(v17)), (f32)((f64)(s32)(v18)), P(&v1[48 * v14 + 60]));
    scale_matrix( (f32)(at<f32>(v1, 40) / 100.0f), (f32)(at<f32>(v1, 40) / 100.0f), (f32)(at<f32>(v1, 40) / 100.0f), P(&v1[48 * v64[at<s16>(v1, 28)] + 60]));
    v19 = at<s16>(v1, 28);
    v20 = at<s16>(v1, 26) << 16;
    v69 = v20 ^ 0x80000000;
    v21 = P(&v1[48 * v64[v19] + 60]);
    v71 = (s32)(((f64)(s32)(v20)) / 360.0);
    rot_y_matrix(v71, P(v21));
    v22 = at<s16>(v1, 28);
    v23 = at<s16>(v1, 24) << 16;
    v72 = v23 ^ 0x80000000;
    v24 = P(&v1[48 * v64[v22] + 60]);
    v74 = (s32)(((f64)(s32)(v23)) / 360.0);
    rot_x_matrix(v74, P(v24));
    v25 = v64[at<s16>(v1, 28)];
    v26 = 6 * at<s16>(v1, 30);
    v27 = 32 * (s16)mem<s16>(gc<u8>(0x80316910) + 2 * (v26 + v25));
    v29 = 48 * v25 + 60;
    v28 = mem<s16>((char*)(gc<u8>(0x8031565C)) + v27);
    v30 = mem<s16>((char*)(gc<u8>(0x8031565E)) + v27);
    v31 = mem<s16>(gc<u8>(0x80315660) + 2 * (v27 / 2));
    v75 = -v28 ^ 0x80000000;
    v76 = -v30 ^ 0x80000000 | 0x4330000000000000LL;
    v77 = -v31 ^ 0x80000000 | 0x4330000000000000LL;
    trans_matrix( (f32)((f64)(s32)(-v28)), (f32)((f64)(s32)(-v30)), (f32)((f64)(s32)(-v31)), P(&v1[v29]));
    v32 = v64[at<s16>(v1, 28)];
    v33 = (s16)mem<s16>(gc<u8>(0x80316910) + 2 * (6 * at<s16>(v1, 30) + v32));
    v33 *= 32;
    v34 = P(&v1[48 * v32 + 60]);
    v35 = mem<s16>((char*)(gc<u8>(0x8031565E)) + v33);
    v36 = mem<s16>((char*)(gc<u8>(0x8031565C)) + v33) ^ 0x80000000;
    v37 = (mem<s16>((char*)(gc<u8>(0x80315660)) + v33) + 2000) ^ 0x80000000;
    v78 = v36 | 0x4330000000000000LL;
    v79 = v35 ^ 0x80000000;
    v80 = v37 | 0x4330000000000000LL;
    trans_matrix( (f32)((f64)(s32)((v36) ^ 0x80000000)), (f32)((f64)(s32)(v35)), (f32)((f64)(s32)((v37) ^ 0x80000000)), P(v34));
    v38 = name2id(P(mem<u32>((u32)((gc<u8>(0x80315650))) + 4 * (8 * (s16)mem<s16>(gc<u8>(0x80316910) + 2 * (6 * at<s16>(v1, 30) + v64[at<s16>(v1, 28)])) + 7))));
    disp_obj(P(&v1[48 * v64[at<s16>(v1, 28)] + 60]), v38, 0xFFFFFFFF, -17, 13);
    v39 = P(v65);
    v40 = P((gc<u8>(0x8026A854)));
    v41 = mem<s16>((u32)((gc<u8>(0x80315650))) + 2 * (16 * (s16)mem<s16>(gc<u8>(0x80316910) + 2 * (6 * at<s16>(v1, 30) + v64[at<s16>(v1, 28)]))));
    v42 = 75;
    do
    {
      v43 = mem<s32>(v40 + (1));
      v40 += 2;
      v44 = mem<s32>(v40);
      mem<s32>(v39 + (1)) = P(v43);
      v39 += 2;
      mem<s32>(v39) = P(v44);
      --v42;
    }
    while ( v42 );
    if ( v41 >= 83 )
    {
      v46 = v65[v41 + 1] - 44;
      disp_dic(168, 406, 12, v46, 0, 255, 5);
      get_dic2(12, v46);
    }
    else
    {
      v45 = v65[v41 + 1];
      disp_dic(168, 406, 1, v45, 0, 255, 5);
      get_dic2(1, v45);
    }
  }
  v47 = name2id("heya");
  disp_mes(37, 9, v47, 18, 0, 255, 6);
  v48 = name2id("heya");
  disp_mes(579, 9, v48, 19, 0, 255, 6);
  v49 = name2id("heya");
  disp_mes(25, 345, v49, 14, 0, 255, 5);
  v50 = name2id("heya");
  disp_mes(25, 375, v50, 15, 0, 255, 5);
  v51 = name2id("heya");
  disp_mes(25, 406, v51, 13, 0, 255, 5);
  disp_sprite(14, 341, 819, 0xFFFFFFFF, 17, 5, nullptr);
  disp_sprite2(141, 402, P((gc<u8>(0x80315190))), 0xFFFFFFFF, 17, 6);
  if ( !G<u8>(0x805ABDB4) )
  {
    G<s32>(0x805ABDB0) = 0;
    G<u8>(0x805ABDB4) = 1;
  }
  if ( (g_pad[1].trig & 0x100) != 0 )
    G<s32>(0x805ABDB0) = P(G<s32>(0x805ABDB0) == 0);
  if ( g_pad[1].cstickLevel )
  {
    v52 = (u16)(g_pad[1].cstickAngle + 0x2000) >> 14;
    if ( (u16)(g_pad[1].cstickAngle + 0x2000) >> 14 )
    {
      switch ( v52 )
      {
        case 2:
          v54 = P((char*)(gc<u8>(0x80315650)) + 32 * (s16)mem<s16>(gc<u8>(0x80316910) + 2 * (6 * at<s16>(v1, 30) + v64[at<s16>(v1, 28)])));
          mem<u16>(reinterpret_cast<u8*>(v54) + 14) += 10;
          break;
        case 3:
          v55 = P((char*)(gc<u8>(0x80315650)) + 32 * (s16)mem<s16>(gc<u8>(0x80316910) + 2 * (6 * at<s16>(v1, 30) + v64[at<s16>(v1, 28)])));
          mem<u16>(reinterpret_cast<u8*>(v55) + 12) -= 10;
          break;
        case 1:
          v56 = P((char*)(gc<u8>(0x80315650)) + 32 * (s16)mem<s16>(gc<u8>(0x80316910) + 2 * (6 * at<s16>(v1, 30) + v64[at<s16>(v1, 28)])));
          mem<u16>(reinterpret_cast<u8*>(v56) + 12) += 10;
          break;
      }
    }
    else
    {
      v53 = P((char*)(gc<u8>(0x80315650)) + 32 * (s16)mem<s16>(gc<u8>(0x80316910) + 2 * (6 * at<s16>(v1, 30) + v64[at<s16>(v1, 28)])));
      mem<u16>(reinterpret_cast<u8*>(v53) + 14) -= 10;
    }
  }
  result = (u16)g_pad[1].held;
  if ( (g_pad[1].held & 8) != 0 )
  {
    v58 = P((char*)(gc<u8>(0x80315650)) + 32 * (s16)mem<s16>(gc<u8>(0x80316910) + 2 * (6 * at<s16>(v1, 30) + v64[at<s16>(v1, 28)])));
    result = mem<s16>(reinterpret_cast<u8*>(v58) + 16);
    mem<u16>(reinterpret_cast<u8*>(v58) + 16) = P(result - 10);
  }
  else if ( (g_pad[1].held & 4) != 0 )
  {
    v59 = P((char*)(gc<u8>(0x80315650)) + 32 * (s16)mem<s16>(gc<u8>(0x80316910) + 2 * (6 * at<s16>(v1, 30) + v64[at<s16>(v1, 28)])));
    result = mem<s16>(reinterpret_cast<u8*>(v59) + 16);
    mem<u16>(reinterpret_cast<u8*>(v59) + 16) = P(result + 10);
  }
  if ( G<s32>(0x805ABDB0) == 1 )
  {
    str__FPce = P((char*)make_str( "center x = %d", mem<s16>((u32)((gc<u8>(0x80315650))) + 2 * (16 * (s16)mem<s16>(gc<u8>(0x80316910) + 2 * (6 * at<s16>(v1, 30) + v64[at<s16>(v1, 28)])) + 6))));
    print_dfont(50, 28, P(str__FPce), 0xFFFFFFFF, 17, 0);
    v61 = P((char*)make_str( "center y = %d", mem<s16>((u32)((gc<u8>(0x80315650))) + 2 * (16 * (s16)mem<s16>(gc<u8>(0x80316910) + 2 * (6 * at<s16>(v1, 30) + v64[at<s16>(v1, 28)])) + 7))));
    print_dfont(50, 52, P(v61), 0xFFFFFFFF, 17, 0);
    v62 = P((char*)make_str( "center z = %d", mem<s16>((u32)((gc<u8>(0x80315650))) + 2 * (16 * (s16)mem<s16>(gc<u8>(0x80316910) + 2 * (6 * at<s16>(v1, 30) + v64[at<s16>(v1, 28)])) + 8))));
    print_dfont(50, 76, P(v62), 0xFFFFFFFF, 17, 0);
    v80 = (s32)at<f32>(v1, 40);
    v63 = P((char*)make_str("size = %d", (u32)v80));
    return print_dfont(50, 100, P(v63), 0xFFFFFFFF, 17, 0);
  }
  return;
}

// 800C05A4 stage_fig_add__Fi
s32 stage_fig_add(s32 a1) {
  switch ( a1 )
  {
    case '(': G<s16>(0x804A2B28) = 1; a1 = (s32)&g_frameCount; break; case ')':
      G<s16>(0x804A2B24) = 1;
      a1 = (s32)&g_frameCount;
      break;
    case '*':
      G<s16>(0x804A2B26) = 1;
      a1 = (s32)&g_frameCount;
      break;
    case '+':
    case '-':
      return a1;
    case ',':
      G<s16>(0x804A2B2C) = 1;
      a1 = (s32)&g_frameCount;
      break;
    case '.':
      G<s16>(0x804A2B2A) = 1;
      a1 = (s32)&g_frameCount;
      break;
    case '/':
      G<s16>(0x804A2B2E) = 1;
      a1 = (s32)&g_frameCount;
      break;
  }
  return a1;
}

// 800C0640 disp_figure_basic__FP7task_st
void disp_figure_basic(task_st* t) {
    alignas(8) u8 frame_[96] = {};  // original stack layout
    s16& v33 = *reinterpret_cast<s16*>(frame_ + 8);
    s16& v34 = *reinterpret_cast<s16*>(frame_ + 10);
    u32 (&v35)[10] = *reinterpret_cast<u32 (*)[10]>(frame_ + 12);
    s32& v36 = *reinterpret_cast<s32*>(frame_ + 52);
    s32& v37 = *reinterpret_cast<s32*>(frame_ + 56);
    s32& v38 = *reinterpret_cast<s32*>(frame_ + 60);
    s32& v40 = *reinterpret_cast<s32*>(frame_ + 68);
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s16 v6 = 0;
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
    s16 v17 = 0;
    s32 dic2__Fss = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    s16 v21 = 0;
    s32 v22 = 0;
    s16 v23 = 0;
    s32 v24 = 0;
    s32 v25 = 0;
    s16 v26 = 0;
    u64 v27 = 0;
    u64 v28 = 0;
    u64 v29 = 0;
    u64 v30 = 0;
    s32 v31 = 0;

  v2 = 0;
  v34 = 0;
  v33 = 0;
  v3 = mem<s32>(gc<u8>(0x8026A828));
  v4 = mem<s32>(gc<u8>(0x8026A82C));
  v5 = mem<s32>(gc<u8>(0x8026A830));
  v6 = t->at<u16>(82) + 5;
  v7 = mem<s32>(gc<u8>(0x8026A834));
  v8 = mem<s32>(gc<u8>(0x8026A838));
  v9 = mem<s32>(gc<u8>(0x8026A83C));
  v10 = mem<s32>(gc<u8>(0x8026A840));
  v11 = mem<s32>(gc<u8>(0x8026A844));
  v12 = mem<s32>(gc<u8>(0x8026A848));
  v13 = mem<s32>(gc<u8>(0x8026A84C));
  v14 = mem<s32>(gc<u8>(0x8026A850));
  v15 = mem<s32>(gc<u8>(0x8026A854));
  v35[0] = mem<s32>(gc<u8>(0x8026A824));
  t->at<u16>(82) = P(v6);
  v16 = t->at<s16>(82);
  v35[1] = v3;
  v35[2] = v4;
  v35[3] = v5;
  v35[4] = v7;
  v35[5] = v8;
  v35[6] = v9;
  v35[7] = v10;
  v35[8] = v11;
  v35[9] = v12;
  v36 = v13;
  v37 = v14;
  v38 = v15;
  if ( v16 > 155 )
    t->at<u16>(82) = -155;
  v17 = t->at<u16>(82);
  if ( v17 < 0 )
    v17 = -v17;
  dic2__Fss = (u16)get_dic2(12, t->at<u16>(54) + 60);
  v19 = (u16)get_dic2(12, t->at<u16>(54) + 270);
  v20 = (466 - (v19 + dic2__Fss)) / 2;
  if ( shiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (3 * t->at<s16>(54) + 659))) > 0 )
    v2 = 1;
  if ( (s16)(mem<s32>(gc<u8>(0x804A2060) + 4 * (3 * t->at<s16>(54) + 659))) > 0 )
    ++v2;
  if ( shiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (3 * t->at<s16>(54) + 660))) > 0 )
    ++v2;
  if ( (s16)(mem<s32>(gc<u8>(0x804A2060) + 4 * (3 * t->at<s16>(54) + 660))) > 0 )
    ++v2;
  if ( shiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (3 * t->at<s16>(54) + 661))) > 0 )
    ++v2;
  if ( (s16)(mem<s32>(gc<u8>(0x804A2060) + 4 * (3 * t->at<s16>(54) + 661))) > 0 )
    ++v2;
  if ( v2 <= 0 )
  {
    get_dic(12, t->at<u16>(54) + 270, P(&v34));
    v21 = v34;
    get_dic(12, t->at<u16>(54) + 60, P(&v34));
    v22 = (466 - 12 * (s16)(v34 + v21 + 1)) / 2;
    get_dic(12, t->at<u16>(54) + 270, P(&v34));
    disp_dic(v22 + 90, 17, 10, v35[v34], 0, 255, 4);
    get_dic(12, t->at<u16>(54) + 60, P(&v33));
    v23 = v19 + v22;
    v24 = v36;
    v25 = 0;
    v26 = v23 + 102;
    while ( v25 < 10 )
    {
      if ( v33 < 10 )
      {
        disp_dic(v26 + 120 * v25, 17, 10, v35[v33], 0, 255, 4);
        v25 = 10;
      }
      else
      {
        v33 -= 10;
        disp_dic(v26 + 120 * v25, 17, 10, v24, 0, 255, 4);
        if ( v33 <= 0 )
          v25 = 10;
      }
      ++v25;
    }
  }
  else
  {
    disp_dic(v20 + 90, 17, 12, t->at<s16>(54) + 270, 0, 255, 4);
    disp_dic(v19 + v20 + 102, 17, 12, t->at<s16>(54) + 60, 0, 255, 4);
  }
  disp_sprite(72, 10, 758, 0xFFFFFFFF, 17, 5, nullptr);
  v27 = name2id("heya");
  disp_mes(37, 9, v27, 18, 0, 255, 6);
  v28 = name2id("heya");
  disp_mes(579, 9, v28, 19, 0, 255, 6);
  v29 = name2id("heya");
  disp_mes(24, 405, v29, 13, 0, 255, 5);
  disp_sprite(16, 400, 759, 0xFFFFFFFF, 17, 5, nullptr);
  v30 = name2id("heya");
  disp_mes(150, 405, v30, 11, 0, 255, 5);
  disp_sprite(141, 400, 759, 0xFFFFFFFF, 17, 5, nullptr);
  v31 = shiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (3 * t->at<s16>(54) + 659))) > 0;
  if ( (s16)(mem<s32>(gc<u8>(0x804A2060) + 4 * (3 * t->at<s16>(54) + 659))) > 0 )
    ++v31;
  if ( shiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (3 * t->at<s16>(54) + 660))) > 0 )
    ++v31;
  if ( (s16)(mem<s32>(gc<u8>(0x804A2060) + 4 * (3 * t->at<s16>(54) + 660))) > 0 )
    ++v31;
  if ( shiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (3 * t->at<s16>(54) + 661))) > 0 )
    ++v31;
  if ( (s16)(mem<s32>(gc<u8>(0x804A2060) + 4 * (3 * t->at<s16>(54) + 661))) > 0 )
    ++v31;
  if ( v31 == 6 )
    disp_sprite(418, 385, 783, 0xFFFFFFFF, 17, 4, nullptr);
  if ( (s8)t->at<u8>(24) >= 4 )
  {
    v40 = (s32)(f32)(246.0f - t->at<f32>(68));
    disp_sprite(0, v40, 816, 0xFFFFFFFF, 18, -1, nullptr);
  }
  else
  {
    v40 = (s32)(f32)(246.0f - t->at<f32>(68));
    disp_sprite(0, v40, 816, 0xFFFFFFFF, 18, 6, nullptr);
  }
  if ( t->at<u8>(25) == 1 && !t->at<u16>(62) )
  {
    disp_sprite2( 80, 34 * t->at<u16>(52) + 190, P((gc<u8>(0x80315108))), (s16)(v17 + 100) | 0xFF000000, 18, 5);
    return disp_sprite(80, 190, 817, 0xFFFFFFFF, 18, 5, nullptr);
  }
  return;
}

// 800C0CA0 figure_sys__FP7task_st
void figure_sys(task_st* t) {
    alignas(8) u8 frame_[736] = {};  // original stack layout
    u32 (&v68)[5] = *reinterpret_cast<u32 (*)[5]>(frame_ + 8);
    u32 (&v69)[151] = *reinterpret_cast<u32 (*)[151]>(frame_ + 28);
    f64& v70 = *reinterpret_cast<f64*>(frame_ + 632);
    s64& v71 = *reinterpret_cast<s64*>(frame_ + 640);
    f64& v72 = *reinterpret_cast<f64*>(frame_ + 648);
    f64& v73 = *reinterpret_cast<f64*>(frame_ + 656);
    f64& v74 = *reinterpret_cast<f64*>(frame_ + 664);
    s64& v75 = *reinterpret_cast<s64*>(frame_ + 672);
    s32 v1 = 0;
    u8* v3 = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    char* v7 = nullptr;
    s32 v8 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    f64 v16 = 0;
    char v17 = 0;
    char* v18 = nullptr;
    char* v19 = nullptr;
    char* v20 = nullptr;
    char* v21 = nullptr;
    char* v22 = nullptr;
    char* v23 = nullptr;
    s32 v24 = 0;
    char* v25 = nullptr;
    s32 v26 = 0;
    char* v27 = nullptr;
    s32* v28 = nullptr;
    s32 v29 = 0;
    s16 v30 = 0;
    s32 result = 0;
    s32 v32 = 0;
    s32 v33 = 0;
    f64 v34 = 0;
    u32 v35 = 0;
    u8* v36 = nullptr;
    u8* v37 = nullptr;
    s32 v38 = 0;
    s32 v39 = 0;
    s32 v40 = 0;
    s32 v41 = 0;
    f64 v42 = 0;
    s16* v43 = nullptr;
    s32 v44 = 0;
    s32 v45 = 0;
    u64 v46 = 0;
    s32 v47 = 0;
    s32 v48 = 0;
    s32 v49 = 0;
    s32 v50 = 0;
    s32 v51 = 0;
    s32* v52 = nullptr;
    s32* v53 = nullptr;
    s32 v54 = 0;
    s32 v55 = 0;
    s32 v56 = 0;
    s32 v57 = 0;
    s32 v58 = 0;
    s32 v59 = 0;
    s16* v60 = nullptr;
    s32 v61 = 0;
    s32 v62 = 0;
    char* str__FPce = nullptr;
    char* v64 = nullptr;
    char* v65 = nullptr;
    char* v66 = nullptr;

  v3 = P(&t->at<u8>(24));
  v4 = (s8)t->at<u8>(24);
  v68[0] = mem<s32>(gc<u8>(0x8026A80C));
  v68[1] = mem<s32>(gc<u8>(0x8026A810));
  v68[2] = mem<s32>(gc<u8>(0x8026A814));
  v68[3] = mem<s32>(gc<u8>(0x8026A818));
  v68[4] = mem<s32>(gc<u8>(0x8026A81C));
  v69[0] = mem<s32>(gc<u8>(0x8026A820));
  if ( v4 != 10 )
  {
    if ( t->at<u8>(25) || t->at<u16>(62) )
    {
      if ( !t->at<u16>(62) )
      {
        if ( (g_pad[0].repeat & 8) != 0 )
        {
          if ( (s16)--t->at<u16>(52) >= 0 )
            t->at<u16>(80) = 0;
          else
            t->at<u16>(52) = 0;
        }
        else if ( (g_pad[0].repeat & 4) != 0 )
        {
          if ( (s16)++t->at<u16>(52) <= 5 )
            t->at<u16>(80) = 0;
          else
            t->at<u16>(52) = 5;
        }
        else if ( (g_pad[0].repeat & 0x40) != 0 )
        {
          g_word21CE -= t->at<u16>(60);
          if ( (s16)--t->at<u16>(54) < 0 )
            t->at<u16>(54) = 24;
          *v3 = 2;
          t->at<u16>(80) = 0;
          t->at<u16>(52) = 0;
        }
        else if ( (g_pad[0].repeat & 0x20) != 0 )
        {
          g_word21CE -= t->at<u16>(60);
          if ( (s16)++t->at<u16>(54) > 24 )
            t->at<u16>(54) = 0;
          *v3 = 2;
          t->at<u16>(80) = 0;
          t->at<u16>(52) = 0;
        }
        else if ( (g_pad[0].trig & 0x100) == 0 || check_fade() )
        {
          if ( (g_pad[0].trig & 0x200) != 0 && !check_fade() )
          {
            v3[1] = 0;
            at<u16>(v3, 38) = 30;
            at<u16>(v3, 56) = 2;
          }
        }
        else
        {
          at<u16>(v3, 24) = 0;
          at<u16>(v3, 26) = 0;
          v5 = at<s16>(v3, 28);
          v6 = 6 * at<s16>(v3, 30);
          v7 = P((char*)(gc<u8>(0x80315650)) + 32 * (s16)mem<s16>(gc<u8>(0x80316910) + 2 * (v6 + v68[v5])));
          v70 = ((mem<s16>(reinterpret_cast<u8*>(v7) + 18) + mem<s16>(reinterpret_cast<u8*>(v7) + 20)) / 2) ^ 0x80000000;
          at<f32>(v3, 40) = (f64)(s32)(((mem<s16>(reinterpret_cast<u8*>(v7) + 18) + mem<s16>(reinterpret_cast<u8*>(v7) + 20)) / 2));
          *v3 = 6;
          at<u16>(v3, 56) = 1;
        }
      }
    }
    else if ( (g_pad[0].repeat & 0x40) != 0 )
    {
      g_word21CE -= t->at<u16>(60);
      if ( (s16)--t->at<u16>(54) < 0 )
        t->at<u16>(54) = 24;
      *v3 = 2;
      t->at<u16>(80) = 0;
    }
    else if ( (g_pad[0].repeat & 0x20) != 0 )
    {
      g_word21CE -= t->at<u16>(60);
      if ( (s16)++t->at<u16>(54) > 24 )
        t->at<u16>(54) = 0;
      *v3 = 2;
      t->at<u16>(80) = 0;
    }
    else if ( (g_pad[0].trig & 0x100) == 0 || check_fade() )
    {
      if ( (g_pad[0].trig & 0x200) != 0 && !check_fade() )
      {
        set_fade_out();
        *v3 = 10;
        at<u16>(v3, 56) = 2;
      }
    }
    else
    {
      v3[1] = 1;
      at<u16>(v3, 38) = 30;
      at<u16>(v3, 56) = 1;
    }
    v8 = at<s16>(v3, 38);
    if ( (u16)v8 && v3[1] == 1 )
    {
      v70 = (30 - v8) ^ 0x80000000;
      v10 = 4.3f;
      v11 = 0.16666667f;
      at<f32>(v3, 48) = -52.0f * (f32)((f64)(s32)((30 - v8)));
      v71 = (30 - at<s16>(v3, 38)) ^ 0x80000000;
      at<f32>(v3, 44) = (f32)v10 * (f32)((f64)(s32)((30 - at<s16>(v3, 38))));
      v72 = (30 - at<s16>(v3, 38)) ^ 0x80000000;
      at<f32>(v3, 52) = (f32)v11 * (f32)((f64)(s32)((30 - at<s16>(v3, 38))));
      if ( !--at<u16>(v3, 38) )
      {
        v12 = 129.0f;
        at<f32>(v3, 48) = -1560.0f;
        v13 = 5.0f;
        at<f32>(v3, 44) = v12;
        at<f32>(v3, 52) = v13;
      }
    }
    else if ( (u16)v8 )
    {
      if ( !v3[1] )
      {
        v14 = -4.3f;
        v15 = -0.16666667f;
        at<f32>(v3, 48) = at<f32>(v3, 48) + 52.0f;
        at<f32>(v3, 44) = at<f32>(v3, 44) + (f32)v14;
        at<f32>(v3, 52) = at<f32>(v3, 52) + (f32)v15;
        if ( !--at<u16>(v3, 38) )
        {
          v16 = 0.0f;
          at<f32>(v3, 48) = 0.0f;
          at<f32>(v3, 44) = v16;
          at<f32>(v3, 52) = v16;
        }
      }
    }
    if ( !G<u8>(0x805ABD9C) )
    {
      G<s32>(0x805ABD98) = 0;
      G<u8>(0x805ABD9C) = 1;
    }
    if ( !G<u8>(0x805ABDA4) )
    {
      G<s32>(0x805ABDA0) = 0;
      G<u8>(0x805ABDA4) = 1;
    }
    if ( !G<u8>(0x805ABDAC) )
    {
      G<s32>(0x805ABDA8) = 0;
      G<u8>(0x805ABDAC) = 1;
    }
    v17 = g_pad[1].trig;
    if ( (g_pad[1].trig & 0x100) != 0 )
      G<s32>(0x805ABD98) = P(G<s32>(0x805ABD98) == 0);
    if ( (g_pad[1].held & 8) != 0 )
    {
      v18 = P((char*)(gc<u8>(0x80315650)) + 32 * (s16)mem<s16>(gc<u8>(0x80316910) + 2 * (6 * at<s16>(v3, 30) + G<s32>(0x805ABDA0))));
      mem<u16>(reinterpret_cast<u8*>(v18) + 6) -= 10;
    }
    else if ( (g_pad[1].held & 4) != 0 )
    {
      v19 = P((char*)(gc<u8>(0x80315650)) + 32 * (s16)mem<s16>(gc<u8>(0x80316910) + 2 * (6 * at<s16>(v3, 30) + G<s32>(0x805ABDA0))));
      mem<u16>(reinterpret_cast<u8*>(v19) + 6) += 10;
    }
    else if ( (g_pad[1].held & 1) != 0 )
    {
      v20 = P((char*)(gc<u8>(0x80315650)) + 32 * (s16)mem<s16>(gc<u8>(0x80316910) + 2 * (6 * at<s16>(v3, 30) + G<s32>(0x805ABDA0))));
      mem<u16>(reinterpret_cast<u8*>(v20) + 4) -= 10;
    }
    else if ( (g_pad[1].held & 2) != 0 )
    {
      v21 = P((char*)(gc<u8>(0x80315650)) + 32 * (s16)mem<s16>(gc<u8>(0x80316910) + 2 * (6 * at<s16>(v3, 30) + G<s32>(0x805ABDA0))));
      mem<u16>(reinterpret_cast<u8*>(v21) + 4) += 10;
    }
    else if ( (g_pad[1].held & 0x40) != 0 )
    {
      v22 = P((char*)(gc<u8>(0x80315650)) + 32 * (s16)mem<s16>(gc<u8>(0x80316910) + 2 * (6 * at<s16>(v3, 30) + G<s32>(0x805ABDA0))));
      mem<u16>(reinterpret_cast<u8*>(v22) + 8) -= 10;
    }
    else if ( (g_pad[1].held & 0x20) != 0 )
    {
      v23 = P((char*)(gc<u8>(0x80315650)) + 32 * (s16)mem<s16>(gc<u8>(0x80316910) + 2 * (6 * at<s16>(v3, 30) + G<s32>(0x805ABDA0))));
      mem<u16>(reinterpret_cast<u8*>(v23) + 8) += 10;
    }
    if ( (v17 & 0x10) != 0 && ++G<s32>(0x805ABDA0) > 5 )
      G<s32>(0x805ABDA0) = 0;
    if ( g_pad[1].cstickLevel )
    {
      if ( (u16)(g_pad[1].cstickAngle + 0x2000) >> 14 )
      {
        if ( (u16)(g_pad[1].cstickAngle + 0x2000) >> 14 == 2 )
        {
          v26 = 6 * at<s16>(v3, 30);
          v27 = P((char*)(gc<u8>(0x80315650)) + 32 * (s16)mem<s16>(gc<u8>(0x80316910) + 2 * (v26 + G<s32>(0x805ABDA0))));
          v72 = mem<s16>(reinterpret_cast<u8*>(v27) + 2) ^ 0x80000000;
          v71 = (s32)(f32)((f32)((f64)(s32)(mem<s16>(reinterpret_cast<u8*>(v27) + 2))) - 1.0f);
          mem<u16>(reinterpret_cast<u8*>(v27) + 2) = P(v71);
        }
      }
      else
      {
        v24 = 6 * at<s16>(v3, 30);
        v25 = P((char*)(gc<u8>(0x80315650)) + 32 * (s16)mem<s16>(gc<u8>(0x80316910) + 2 * (v24 + G<s32>(0x805ABDA0))));
        v72 = mem<s16>(reinterpret_cast<u8*>(v25) + 2) ^ 0x80000000;
        v71 = (s32)(f32)((f32)((f64)(s32)(mem<s16>(reinterpret_cast<u8*>(v25) + 2))) + 1.0f);
        mem<u16>(reinterpret_cast<u8*>(v25) + 2) = P(v71);
      }
    }
  }
  v28 = P(v68);
  v29 = 0;
  v30 = 195;
  do
  {
    result = mem<s32>(v28);
    if ( v3[mem<s32>(v28) + 17] && *v3 == 4 )
    {
      v32 = 6 * at<s16>(v3, 30);
      v33 = v3[1];
      v72 = mem<s16>((u32)((gc<u8>(0x80315650))) + 2 * (16 * (s16)mem<s16>(gc<u8>(0x80316910) + 2 * (v32 + result)) + 1)) ^ 0x80000000;
      v34 = (f32)((f32)((f64)(s32)(mem<s16>((u32)((gc<u8>(0x80315650))) + 2 * (16 * (s16)mem<s16>(gc<u8>(0x80316910) + 2 * (v32 + result)) + 1)))) / 100.0f);
      if ( v33 != 1 || at<u16>(v3, 38) )
      {
        v35 = -1;
      }
      else if ( v68[at<s16>(v3, 28)] == result )
      {
        v35 = -1;
      }
      else
      {
        v35 = 1684300900;
      }
      unit_matrix(P(&v3[48 * result + 60]));
      scale_matrix(v34, v34, v34, P(&v3[48 * mem<s32>(v28) + 60]));
      v36 = P(&v3[48 * mem<s32>(v28) + 60]);
      v72 = (s32)((f32)(65536.0f * at<f32>(v3, 52)) / 360.0);
      rot_x_matrix((s16)(v72), P(v36));
      v37 = P(&v3[48 * mem<s32>(v28) + 60]);
      v71 = (mem<s16>((u32)((gc<u8>(0x80315650))) + 2 * (16 * (s16)mem<s16>(gc<u8>(0x80316910) + 2 * (6 * at<s16>(v3, 30) + mem<s32>(v28))) + 5)) << 16) ^ 0x80000000 | 0x4330000000000000LL;
      v70 = (s32)(((f64)(s32)((mem<s16>((u32)((gc<u8>(0x80315650))) + 2 * (16 * (s16)mem<s16>(gc<u8>(0x80316910) + 2 * (6 * at<s16>(v3, 30) + mem<s32>(v28))) + 5)) << 16))) / 360.0);
      rot_y_matrix((s16)(v70), P(v37));
      v38 = mem<s32>(v28);
      v39 = 6 * at<s16>(v3, 30);
      v40 = mem<s32>(v28);
      v41 = (s16)mem<s16>(gc<u8>(0x80316910) + 2 * (v39 + v40));
      v42 = at<f32>(v3, 48);
      v43 = P((s16*)((char*)(gc<u8>(0x80315650)) + 32 * v41));
      v44 = mem<s16>(v43 + (2));
      v45 = mem<s16>(v43 + (4));
      v74 = mem<s16>(v43 + (3)) ^ 0x80000000;
      v73 = v44 ^ 0x80000000;
      v75 = v45 ^ 0x80000000 | 0x4330000000000000LL;
      trans_matrix( (f32)((f64)(s32)(v44)), (f32)((f32)v42 + (f32)((f64)(s32)(mem<s16>(v43 + (3))))), (f32)((f64)(s32)(v45)), P(&v3[48 * v38 + 60]));
      v46 = name2id(P(mem<u32>((u32)((gc<u8>(0x80315650))) + 4 * (8 * (s16)mem<s16>(gc<u8>(0x80316910) + 2 * (6 * at<s16>(v3, 30) + mem<s32>(v28))) + 7))));
      disp_obj(P(&v3[48 * mem<s32>(v28) + 60]), v46, v35, -17, 13);
      v47 = mem<s16>((u32)((gc<u8>(0x80315650))) + 2 * (16 * (s16)mem<s16>(gc<u8>(0x80316910) + 2 * (6 * at<s16>(v3, 30) + mem<s32>(v28))) + 11));
      if ( v47 == 3 )
      {
        { u64 id_ = name2id("k31"); v50 = (u32)id_; }
        v1 = v50;
      }
      else if ( v47 >= 3 )
      {
        if ( v47 < 5 )
        {
          { u64 id_ = name2id("k32"); v51 = (u32)id_; }
          v1 = v51;
        }
      }
      else if ( v47 == 1 )
      {
        { u64 id_ = name2id("k29"); v48 = (u32)id_; }
        v1 = v48;
      }
      else if ( v47 >= 1 )
      {
        { u64 id_ = name2id("k30"); v49 = (u32)id_; }
        v1 = v49;
      }
      result = (s32)(gc<u8>(0x80315650)) + 32 * (s16)mem<s16>(gc<u8>(0x80316910) + 2 * (6 * at<s16>(v3, 30) + mem<s32>(v28)));
      if ( mem<u16>(result + 22) )
        disp_mdl(P(&v3[48 * mem<s32>(v28) + 60]), v1, -1, 0, 0);
      if ( v3[1] == 1 && !at<u16>(v3, 38) )
      {
        v52 = P(v69);
        v53 = P((gc<u8>(0x8026A854)));
        v54 = mem<s16>((u32)((gc<u8>(0x80315650))) + 2 * (16 * (s16)mem<s16>(gc<u8>(0x80316910) + 2 * (6 * at<s16>(v3, 30) + mem<s32>(v28)))));
        v55 = 75;
        do
        {
          v56 = mem<s32>(v53 + (1));
          v53 += 2;
          v57 = mem<s32>(v53);
          mem<s32>(v52 + (1)) = P(v56);
          v52 += 2;
          mem<s32>(v52) = P(v57);
          --v55;
        }
        while ( v55 );
        if ( v54 >= 83 )
        {
          v59 = v69[v54 + 1] - 44;
          disp_dic(118, v30, 12, v59, 0, 255, 5);
          result = get_dic2(12, v59);
        }
        else
        {
          v58 = v69[v54 + 1];
          disp_dic(118, v30, 1, v58, 0, 255, 5);
          result = get_dic2(1, v58);
        }
      }
    }
    if ( v29 == G<s32>(0x805ABDA0) && G<s32>(0x805ABD98) == 1 )
    {
      v60 = P((s16*)((char*)(gc<u8>(0x80315650)) + 32 * (s16)mem<s16>(gc<u8>(0x80316910) + 2 * (6 * at<s16>(v3, 30) + G<s32>(0x805ABDA0)))));
      v61 = mem<s16>(v60 + (3));
      v62 = mem<s16>(v60 + (4));
      str__FPce = P((char*)make_str("x = %d", mem<s16>(v60 + (2))));
      print_dfont(50, 76, P(str__FPce), 0xFFFFFFFF, 17, 4);
      v64 = P((char*)make_str("y = %d", v61));
      print_dfont(50, 100, P(v64), 0xFFFFFFFF, 17, 4);
      v65 = P((char*)make_str("z = %d", v62));
      print_dfont(50, 124, P(v65), 0xFFFFFFFF, 17, 4);
      v66 = P((char*)make_str( "size = %d", mem<s16>((u32)((gc<u8>(0x80315650))) + 2 * (16 * (s16)mem<s16>(gc<u8>(0x80316910) + 2 * (6 * at<s16>(v3, 30) + G<s32>(0x805ABDA0))) + 1))));
      print_dfont(50, 148, P(v66), 0xFFFFFFFF, 17, 4);
    }
    ++v29;
    v30 += 34;
    ++v28;
  }
  while ( v29 < 6 );
  return;
}

// 800C1ABC figure__FP7task_st
void figure(task_st* t) {
    u8* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s16 v10 = 0;
    s16 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = P(a1 + 24);
  g_plMode = 2;
  g_plStep = 0;
  switch ( mem<u8>(a1 + 24) )
  {
    case 0u:
      set_fade_out();
      a1 = P((u32)(*v2 + 1));
      *v2 = (u8)a1;
      v2[2] = 0;
      at<u16>(v2, 30) = 0;
      break;
    case 1u:
      a1 = P((u32)check_fade());
      if ( !a1 )
      {
        set_fade_in();
        a1 = P((u32)*v2);
        *v2 = (u8)a1 + 1;
      }
      break;
    case 2u:
      g_dispMode = 3;
      disp_figure_basic(P(a1));
      disp_sprite(0, 0, 824, 0xFFFFFFFF, 18, 6, nullptr);
      v3 = 0;
      v2[17] = 0;
      v4 = 0;
      v2[18] = 0;
      v2[19] = 0;
      v2[20] = 0;
      v2[21] = 0;
      v2[22] = 0;
      at<u16>(v2, 36) = 0;
      v5 = 2;
      do
      {
        if ( mem<s16>((char*)&(&G<s16>(0x804A2AAC))[6 * at<s16>(v2, 30)] + v3) > 0 )
        {
          v2[v4 + 17] = 1;
          ++at<u16>(v2, 36);
        }
        v6 = v3 + 2;
        if ( mem<s16>((char*)&(&G<s16>(0x804A2AAC))[6 * at<s16>(v2, 30)] + v6) > 0 )
        {
          v2[v4 + 18] = 1;
          ++at<u16>(v2, 36);
        }
        v7 = v6 + 2;
        if ( mem<s16>((char*)&(&G<s16>(0x804A2AAC))[6 * at<s16>(v2, 30)] + v7) > 0 )
        {
          v2[v4 + 19] = 1;
          ++at<u16>(v2, 36);
        }
        v3 = v7 + 2;
        v4 += 3;
        --v5;
      }
      while ( v5 );
      v8 = 0;
      a1 = P((u32)&G<u8>(0x804A0000));
      v9 = 0;
      v10 = 0;
      do
      {
        if ( v2[v8 + 17] == 1 )
        {
          v11 = g_word21CE++;
          make_arc_tbl( v10++, v11, P(mem<u32>((u32)((gc<u8>(0x80315650))) + 4 * (8 * (s16)mem<s16>(gc<u8>(0x80316910) + 2 * (6 * at<s16>(v2, 30) + v9)) + 6))));
        }
        ++v8;
        ++v9;
      }
      while ( v8 < 6 );
      if ( at<s16>(v2, 36) <= 0 )
      {
        *v2 = 4;
      }
      else
      {
        make_arc_tbl(v10, 99, nullptr);
        load_arc(0);
        a1 = P((u32)*v2);
        *v2 = (u8)a1 + 1;
      }
      break;
    case 3u:
      g_dispMode = 3;
      if ( !arc_sync(0) )
      {
        unit_matrix(P(v2 + 348));
        set_win_camera(P(v2 + 348), 512.0f);
        ++*v2;
      }
      goto LABEL_22;
    case 4u:
      g_dispMode = 3;
      figure_sys(P(a1));
      v12 = at<s16>(v2, 56);
      if ( v12 != -1 )
      {
        Se_On(0, v12, 0);
        at<u16>(v2, 56) = -1;
      }
LABEL_22:
      disp_figure_basic(P(t));
      disp_sprite(0, 0, 824, 0xFFFFFFFF, 18, -1, nullptr);
      break;
    case 6u:
      g_dispMode = 3;
      figure_one_sys(P(a1));
      v13 = at<s16>(v2, 56);
      if ( v13 != -1 )
      {
        Se_On(0, v13, 0);
        at<u16>(v2, 56) = -1;
      }
      disp_sprite(0, 0, 824, 0xFFFFFFFF, 18, -1, nullptr);
      break;
    case 0xAu:
      g_dispMode = 3;
      if ( check_fade() )
      {
        figure_sys(P(t));
        disp_figure_basic(P(t));
        disp_sprite(0, 0, 824, 0xFFFFFFFF, 18, -1, nullptr);
      }
      else
      {
        g_word21CE -= at<u16>(v2, 36);
        Stream_Start(65);
        g_plStep = 0;
        g_plMode = 0;
        set_fade_in();
        mem<u32>(t->at<u32>(12) + 16) = 1;
        kill_task(P(t));
      }
      break;
    default:
      return;
  }
  return;
}

// 800C1EC0 make_figure__FP7task_st
void make_figure(task_st* t) {
    u8* task__FPFP7task_st_vP7task_stUl = nullptr;
    f64 v2 = 0;
    f64 v3 = 0;
    f64 v4 = 0;

  task__FPFP7task_st_vP7task_stUl = P((u8*)make_task(figure, P(t), 0x242A0000u));
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 41) = 0;
  v2 = 0.0f;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 41) = 0;
  v3 = 100.0f;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 41) = 0;
  v4 = 1.0f;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 41) = 0;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 41) = 0;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 41) = 0;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 40) = 6;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 52) = 0;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 56) = 0;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 58) = 0;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 62) = 0;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 68) = v2;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 72) = v2;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 54) = 0;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 48) = 0;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 50) = 0;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 64) = v3;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 76) = v4;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 80) = -1;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 60) = 0;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 82) = 255;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 24) = 0;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 25) = 0;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 26) = 0;
  return;
}

// 800C1F6C design_sys__FP7task_st
void design_sys(task_st* t) {
    s16 v2 = 0;
    u64 v3 = 0;
    u64 v4 = 0;
    u64 v5 = 0;
    u64 v6 = 0;
    u64 v7 = 0;
    u32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 result = 0;
    s32 v12 = 0;
    s8 v13 = 0;
    u64 v14 = 0;
    s8 v15 = 0;
    u64 v16 = 0;
    s8 v17 = 0;
    u64 v18 = 0;
    s32 v19 = 0;

  v2 = 0;
  v19 = mem<s32>(gc<u8>(0x8026A7D4));
  if ( !t->at<u8>(28) )
  {
    if ( g_language )
    {
      if ( g_language == 1 )
      {
        v2 = 280;
      }
      else if ( g_language == 2 )
      {
        v2 = 275;
      }
    }
    else
    {
      v2 = 237;
    }
    v3 = name2id("heya");
    print_mes2(v2, 16, 24, -1, -1, v3, 46, 4);
    disp_sprite(216, 9, 756, 0xFFFFFFFF, 18, 5, nullptr);
    v4 = name2id("heya");
    disp_mes(37, 9, v4, 18, 0, 255, 5);
    v5 = name2id("heya");
    disp_mes(603, 9, v5, 19, 0, 255, 5);
    v6 = name2id("heya");
    disp_mes(35, 405, v6, 13, 0, 255, 4);
    disp_sprite(16, 400, 760, 0xFFFFFFFF, 18, 5, nullptr);
    v7 = name2id("heya");
    print_mes2(208, 405, 24, -1, -1, v7, 16, 3);
    disp_sprite(186, 400, 760, 0xFFFFFFFF, 18, 5, nullptr);
    disp_sprite(438, 19, 761, 0xFFFFFFFF, 18, 5, nullptr);
    sw_disp_spkazu_demoview(P((s8)t->at<u8>(30) + 1), (s16)((u32)(v19) >> 16) - 24, (s16)v19 + 6, 6, -1);
    sw_disp_spkazu_demoview(P(100), (s16)((u32)(v19) >> 16) + 39, (s16)v19 + 6, 6, -1);
    disp_sprite(hiword(v19) + 60, 22, 563, 0xFFFFFFFF, 18, 4, nullptr);
    if ( t->at<u8>(29) == 1 )
      disp_sprite(346, 69, 810, 0xFFFFFFFF, 18, 5, nullptr);
  }
  v8 = (s16)((s8)t->at<u8>(30) + 200);
  v9 = (s32)v8 / 32;
  v10 = v8 << 27;
  result = v8 >> 31;
  if ( (mem<s32>(gc<u8>(0x804A2BEC) + 4 * (v9)) & (1 << (rol32(v10 - result, 5) + result))) == 0 )
  {
    disp_sprite(0, 0, 809, 0xFFFFFFFF, 18, 6, nullptr);
    disp_sprite(0, 0, 824, 0xFFFFFFFF, 17, 6, nullptr);
  }
  v12 = (s8)t->at<u8>(25);
  if ( v12 == 2 )
  {
    if ( !check_fade() )
      ++t->at<u8>(25);
    v13 = t->at<u8>(30);
    if ( (mem<s32>(gc<u8>(0x804A2BEC) + 4 * ((s16)(v13 + 200) / 32)) & (1 << (rol32(((s16)(v13 + 200) << 27) - ((u32)(s16)(v13 + 200) >> 31), 5) + ((s16)(v13 + 200) < 0)))) != 0 )
    {
      if ( t->at<u8>(29) == 1 && !t->at<u8>(28) )
      {
        v14 = name2id("heya");
        disp_mes(364, 85, v14, v13 + 800, 0, 255, 4);
      }
      return disp_sprite(0, 0, (s8)t->at<u8>(30) + 858, 0xFFFFFFFF, 17, 6, nullptr);
    }
    else
    {
      return disp_sprite(0, 0, 809, 0xFFFFFFFF, 17, 6, nullptr);
    }
  }
  else if ( v12 >= 2 )
  {
    if ( v12 == 4 )
    {
      v17 = t->at<u8>(30);
      if ( (mem<s32>(gc<u8>(0x804A2BEC) + 4 * ((s16)(v17 + 200) / 32)) & (1 << (rol32(((s16)(v17 + 200) << 27) - ((u32)(s16)(v17 + 200) >> 31), 5) + ((s16)(v17 + 200) < 0)))) != 0 )
      {
        if ( t->at<u8>(29) == 1 )
        {
          v18 = name2id("heya");
          disp_mes(364, 85, v18, v17 + 800, 0, 255, 4);
        }
        return disp_sprite(0, 0, (s8)t->at<u8>(30) + 858, 0xFFFFFFFF, 17, 5, nullptr);
      }
      else
      {
        return disp_sprite(0, 0, 809, 0xFFFFFFFF, 17, 5, nullptr);
      }
    }
    else if ( v12 < 4 )
    {
      v15 = t->at<u8>(30);
      if ( (mem<s32>(gc<u8>(0x804A2BEC) + 4 * ((s16)(v15 + 200) / 32)) & (1 << (rol32(((s16)(v15 + 200) << 27) - ((u32)(s16)(v15 + 200) >> 31), 5) + ((s16)(v15 + 200) < 0)))) != 0 )
      {
        if ( t->at<u8>(29) == 1 && !t->at<u8>(28) )
        {
          v16 = name2id("heya");
          disp_mes(364, 85, v16, v15 + 800, 0, 255, 4);
        }
        disp_sprite(0, 0, (s8)t->at<u8>(30) + 858, 0xFFFFFFFF, 17, 6, nullptr);
      }
      else
      {
        disp_sprite(0, 0, 809, 0xFFFFFFFF, 17, 6, nullptr);
      }
      result = (u16)g_pad[0].trig;
      if ( (g_pad[0].trig & 0x200) != 0 )
      {
        set_fade_out();
        ++t->at<u8>(24);
        result = t->at<u8>(25) + 1;
        t->at<u8>(25) = P(result);
        t->at<u16>(156) = 2;
      }
      else if ( (g_pad[0].trig & 0x800) != 0 )
      {
        if ( t->at<u8>(28) )
          t->at<u8>(28) = 0;
        else
          t->at<u8>(28) = 1;
        t->at<u16>(156) = 1;
      }
      else if ( (g_pad[0].trig & 0x100) == 0 || t->at<u8>(28) )
      {
        result = (u16)g_pad[0].repeat;
        if ( (g_pad[0].repeat & 8) != 0 )
        {
          result = t->at<u8>(30);
          t->at<u8>(30) = P(result - 10);
          if ( (t->at<u8>(30) & 0x80u) != 0 )
            t->at<u8>(30) = 99;
          t->at<u8>(25) = 0;
          t->at<u16>(156) = 0;
        }
        else if ( (g_pad[0].repeat & 4) != 0 )
        {
          result = t->at<u8>(30);
          t->at<u8>(30) = P(result + 10);
          if ( (s8)t->at<u8>(30) > 99 )
            t->at<u8>(30) = 0;
          t->at<u8>(25) = 0;
          t->at<u16>(156) = 0;
        }
        else if ( (g_pad[0].repeat & 1) != 0 )
        {
          result = t->at<u8>(30) - 1;
          t->at<u8>(30) = P(result);
          if ( (result & 0x80u) != 0 )
            t->at<u8>(30) = 99;
          t->at<u8>(25) = 0;
          t->at<u16>(156) = 0;
        }
        else if ( (g_pad[0].repeat & 2) != 0 )
        {
          result = t->at<u8>(30) + 1;
          t->at<u8>(30) = P(result);
          if ( (s8)result > 99 )
            t->at<u8>(30) = 0;
          t->at<u8>(25) = 0;
          t->at<u16>(156) = 0;
        }
        else if ( (g_pad[0].repeat & 0x40) != 0 )
        {
          result = t->at<u8>(30) - 1;
          t->at<u8>(30) = P(result);
          if ( (result & 0x80u) != 0 )
            t->at<u8>(30) = 99;
          t->at<u8>(25) = 0;
          t->at<u16>(156) = 0;
        }
        else if ( (g_pad[0].repeat & 0x20) != 0 )
        {
          result = t->at<u8>(30) + 1;
          t->at<u8>(30) = P(result);
          if ( (s8)result > 99 )
            t->at<u8>(30) = 0;
          t->at<u8>(25) = 0;
          t->at<u16>(156) = 0;
        }
      }
    }
  }
  else if ( t->at<u8>(25) )
  {
    if ( v12 >= 0 )
    {
      if ( !arc_sync(0) )
        ++t->at<u8>(25);
      disp_sprite(0, 0, 809, 0xFFFFFFFF, 18, 6, nullptr);
      return disp_sprite(0, 0, 824, 0xFFFFFFFF, 17, 6, nullptr);
    }
  }
  else
  {
    make_arc_tbl(0, g_word21CE, P(mem<u32>(gc<u8>(0x80316D60) + 4 * (2 * (s8)t->at<u8>(30)))));
    make_arc_tbl(1, 99, nullptr);
    load_arc(0);
    ++t->at<u8>(25);
    disp_sprite(0, 0, 809, 0xFFFFFFFF, 18, 6, nullptr);
    return disp_sprite(0, 0, 824, 0xFFFFFFFF, 17, 6, nullptr);
  }
  return;
}

// 800C28C0 design__FP7task_st
void design(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  g_plMode = 2;
  g_plStep = 0;
  v2 = (s8)mem<u8>(a1 + 24);
  if ( v2 == 2 )
  {
    a1 = P((u32)arc_sync(0));
    if ( !a1 )
    {
      set_fade_in();
      ++t->at<u8>(24);
    }
  }
  else if ( v2 >= 2 )
  {
    if ( v2 == 4 )
    {
      g_dispMode = 3;
      design_sys(P(a1));
      disp_sprite(0, 0, 824, 0xFFFFFFFF, 18, 6, nullptr);
      a1 = P((u32)check_fade());
      if ( !a1 )
      {
        --g_word21CE;
        Stream_Start(65);
        g_plStep = 0;
        g_plMode = 0;
        set_fade_in();
        mem<u32>(t->at<u32>(12) + 16) = 1;
        return kill_task(P(t));
      }
    }
    else if ( v2 < 4 )
    {
      g_dispMode = 3;
      design_sys(P(a1));
      v3 = t->at<s16>(156);
      if ( v3 != -1 )
      {
        Se_On(0, v3, 0);
        t->at<u16>(156) = -1;
      }
    }
  }
  else if ( mem<u8>(a1 + 24) )
  {
    if ( v2 >= 0 )
    {
      a1 = P((u32)check_fade());
      if ( !a1 )
      {
        t->at<u8>(25) = 0;
        ++t->at<u8>(24);
        make_arc_tbl(0, g_word21CE, "data/subwin/terminal_win.arc");
        make_arc_tbl(1, 99, nullptr);
        load_arc(0);
        return;
      }
    }
  }
  else
  {
    set_fade_out();
    t->at<u8>(25) = 0;
    ++t->at<u8>(24);
  }
  return;
}

// 800C2A9C make_design__FP7task_st
void make_design(task_st* t) {
    u8* result = nullptr;
    f64 v2 = 0;

  result = P((u8*)make_task(design, P(t), 0x242A0000u));
  v2 = 255.0f;
  mem<u8>(result + 141) = 0;
  mem<u8>(result + 142) = 0;
  mem<u8>(result + 143) = 0;
  mem<u16>(result + 144) = 0;
  mem<f32>(result + 148) = v2;
  mem<u16>(result + 156) = -1;
  mem<u8>(result + 28) = 0;
  mem<u8>(result + 29) = 0;
  mem<u8>(result + 30) = 0;
  mem<u8>(result + 24) = 0;
  mem<u8>(result + 25) = 0;
  return;
}

// 800C2B04 rackfile__FP7task_st
void rackfile(task_st* t) {
    s16 v2 = 0;
    s32 v3 = 0;
    u64 v4 = 0;
    u64 v5 = 0;
    u64 v6 = 0;
    u64 v7 = 0;
    u64 v8 = 0;
    s32 v9 = 0;
    u64 v10 = 0;
    u64 v11 = 0;
    u64 v12 = 0;
    u64 v13 = 0;
    u64 v14 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = 0;
  g_plMode = 2;
  g_plStep = 0;
  v3 = (s8)mem<u8>(a1 + 24);
  if ( v3 == 2 )
  {
    if ( (g_pad[0].trig & 0x200) != 0 && !check_fade() && !t->at<u8>(25) )
    {
      set_fade_out();
      ++t->at<u8>(24);
      t->at<u16>(48) = 2;
    }
    g_dispMode = 3;
    rackfile_sys(P(t));
    if ( g_language )
    {
      if ( g_language == 1 )
      {
        v2 = -13;
      }
      else if ( g_language == 2 )
      {
        v2 = -10;
      }
    }
    else
    {
      v2 = 0;
    }
    v4 = name2id("heya");
    print_mes2(v2 + 300, 16, 24, -1, -1, v4, 90, 3);
    disp_sprite(224, 10, 756, 0xFFFFFFFF, 18, 6, nullptr);
    v5 = name2id("heya");
    disp_mes(37, 9, v5, 18, 0, 255, 6);
    v6 = name2id("heya");
    disp_mes(579, 9, v6, 19, 0, 255, 6);
    v7 = name2id("heya");
    disp_mes(16, 405, v7, 13, 0, 255, 5);
    disp_sprite(8, 400, 759, 0xFFFFFFFF, 18, 6, nullptr);
    v8 = name2id("heya");
    disp_mes(141, 405, v8, 12, 0, 255, 5);
    disp_sprite(133, 400, 759, 0xFFFFFFFF, 18, 6, nullptr);
    v9 = t->at<s16>(48);
    if ( v9 != -1 )
    {
      Se_On(0, v9, 0);
      t->at<u16>(48) = -1;
    }
    return disp_sprite(0, 0, 824, 0xFFFFFFFF, 18, 6, nullptr);
  }
  else if ( v3 >= 2 )
  {
    if ( v3 < 4 )
    {
      g_dispMode = 3;
      rackfile_sys(P(a1));
      if ( g_language )
      {
        if ( g_language == 1 )
        {
          v2 = -13;
        }
        else if ( g_language == 2 )
        {
          v2 = -10;
        }
      }
      else
      {
        v2 = 0;
      }
      v10 = name2id("heya");
      print_mes2(v2 + 300, 16, 24, -1, -1, v10, 90, 3);
      disp_sprite(224, 10, 756, 0xFFFFFFFF, 18, 6, nullptr);
      v11 = name2id("heya");
      disp_mes(37, 9, v11, 18, 0, 255, 6);
      v12 = name2id("heya");
      disp_mes(579, 9, v12, 19, 0, 255, 6);
      v13 = name2id("heya");
      disp_mes(16, 405, v13, 13, 0, 255, 5);
      disp_sprite(8, 400, 759, 0xFFFFFFFF, 18, 6, nullptr);
      v14 = name2id("heya");
      disp_mes(141, 405, v14, 12, 0, 255, 5);
      disp_sprite(133, 400, 759, 0xFFFFFFFF, 18, 6, nullptr);
      disp_sprite(0, 0, 824, 0xFFFFFFFF, 18, 6, nullptr);
      a1 = P((u32)check_fade());
      if ( !a1 )
      {
        Stream_Start(65);
        g_plStep = 0;
        g_plMode = 0;
        set_fade_in();
        mem<u32>(t->at<u32>(12) + 16) = 1;
        return kill_task(P(t));
      }
    }
  }
  else if ( mem<u8>(a1 + 24) )
  {
    if ( v3 >= 0 )
    {
      a1 = P((u32)check_fade());
      if ( !a1 )
      {
        set_fade_in();
        ++t->at<u8>(24);
      }
    }
  }
  else
  {
    set_fade_out();
    t->at<u8>(26) = 0;
    t->at<u8>(25) = 0;
    ++t->at<u8>(24);
    t->at<u32>(32) = 0;
  }
  return;
}

// 800C2FE4 make_rackfile__FP7task_st
void make_rackfile(task_st* t) {
    alignas(8) u8 frame_[112] = {};  // original stack layout
    char& saved_lr = *reinterpret_cast<char*>(frame_ + 4);
    char& v18 = *reinterpret_cast<char*>(frame_ + 8);
    u8* task__FPFP7task_st_vP7task_stUl = nullptr;
    s32* p_saved_lr = nullptr;
    s32* v3 = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s16* v8 = nullptr;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    u32 v13 = 0;
    s32 v14 = 0;
    s32 result = 0;
    s32 v16 = 0;

  task__FPFP7task_st_vP7task_stUl = P((u8*)make_task(rackfile, P(t), 0x242A0000u));
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 40) = 0;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 42) = 0;
  p_saved_lr = P((s32*)&saved_lr);
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 44) = 0;
  v3 = P((gc<u8>(0x8026A780)));
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 46) = 0;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 48) = -1;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 50) = 0;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 52) = 255;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 24) = 0;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 25) = 0;
  v4 = 10;
  do
  {
    v5 = mem<s32>(v3 + (1));
    v3 += 2;
    v6 = mem<s32>(v3);
    mem<s32>(p_saved_lr + (1)) = P(v5);
    p_saved_lr += 2;
    mem<s32>(p_saved_lr) = P(v6);
    --v4;
  }
  while ( v4 );
  v7 = 0;
  v8 = P((s16*)&v18);
  do
  {
    if ( check_flag(mem<s16>(v8)) )
    {
      v9 = (s16)(v7 + 300);
      mem<s32>(gc<u8>(0x804A2060) + 4 * (v9 / 32 + 739)) |= 1 << (rol32((v9 << 27) - ((u32)v9 >> 31), 5) + (v9 < 0));
    }
    ++v7;
    ++v8;
  }
  while ( v7 < 40 );
  v10 = 0;
  v11 = 20;
  do
  {
    if ( (mem<s32>(gc<u8>(0x804A2060) + 4 * ((s16)(v10 + 300) / 32 + 739)) & (1 << (rol32(((s16)(v10 + 300) << 27) - ((u32)(s16)(v10 + 300) >> 31), 5) + ((s16)(v10 + 300) < 0)))) != 0 )
      ++mem<u16>(task__FPFP7task_st_vP7task_stUl + 50);
    v12 = v10 + 1;
    v13 = (s16)(v12 + 300);
    v14 = v13 << 27;
    v16 = (s32)v13 / 32;
    result = v13 >> 31;
    if ( (mem<s32>(gc<u8>(0x804A2060) + 4 * (v16 + 739)) & (1 << (rol32(v14 - result, 5) + result))) != 0 )
    {
      result = mem<s16>(task__FPFP7task_st_vP7task_stUl + 50);
      mem<u16>(task__FPFP7task_st_vP7task_stUl + 50) = P(result + 1);
    }
    v10 = v12 + 1;
    --v11;
  }
  while ( v11 );
  return;
}

// 800C31E0 terminal__FP7task_st
void terminal(task_st* t) {
    s16 v1 = 0;
    s32 v3 = 0;
    s32 result = 0;
    s32 i = 0;
    f64 v6 = 0;
    s8 v7 = 0;
    u64 v8 = 0;
    u64 v9 = 0;
    u64 v10 = 0;
    s32 v11 = 0;
    u64 v12 = 0;
    u64 v13 = 0;
    u64 v14 = 0;
    u64 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    s8 v18 = 0;
    u64 v19 = 0;
    u64 v20 = 0;
    u64 v21 = 0;
    s32 v22 = 0;
    u64 v23 = 0;
    u64 v24 = 0;
    u64 v25 = 0;
    u64 v26 = 0;
    s32 v27 = 0;
    u32 v28[2] = {};
    u32 v29[2] = {};
    u32 v30[2] = {};
    s32 v31 = 0;
    s16 v32 = 0;

  g_plMode = 2;
  g_plStep = 0;
  v3 = (s8)t->at<u8>(24);
  result = mem<u8>(gc<u8>(0x805B11AC));
  v31 = mem<u8>(gc<u8>(0x805B1190));
  v32 = 2.910383e-11f;
  v30[0] = mem<u8>(gc<u8>(0x805B1198));
  v30[1] = mem<u8>(gc<u8>(0x805B119C));
  v29[0] = mem<u8>(gc<u8>(0x805B11A0));
  v29[1] = mem<u8>(gc<u8>(0x805B11A4));
  v28[0] = mem<u8>(gc<u8>(0x805B11A8));
  v28[1] = mem<u8>(gc<u8>(0x805B11AC));
  if ( v3 == 2 )
  {
    result = arc_sync(0);
    if ( !result )
    {
      set_fade_in();
      ++t->at<u8>(24);
    }
  }
  else
  {
    if ( v3 < 2 )
    {
      if ( v3 )
      {
        if ( v3 >= 0 )
        {
          result = check_fade();
          if ( !result )
          {
            t->at<u8>(25) = 0;
            ++t->at<u8>(24);
            make_arc_tbl(0, g_word21CE, "data/subwin/terminal_win.arc");
            make_arc_tbl(1, 99, nullptr);
            return load_arc(0);
          }
        }
      }
      else
      {
        set_fade_out();
        t->at<u8>(25) = 0;
        ++t->at<u8>(24);
        gc_memset(P((s32)&G<u8>(0x804A29E0)), 0, 8);
        for ( i = 0; i < 36; ++i )
          result = open_target_data(i);
        v6 = 255.0f;
        t->at<u32>(32) = 0;
        t->at<f32>(152) = v6;
      }
      return;
    }
    if ( v3 != 4 )
    {
      if ( v3 >= 4 )
        return;
      if ( (g_pad[0].trig & 0x200) != 0 && !check_fade() )
      {
        set_fade_out();
        ++t->at<u8>(24);
        t->at<u16>(156) = 2;
LABEL_27:
        g_dispMode = 3;
        v7 = t->at<u8>(141);
        if ( !t->at<u8>(28) )
        {
          if ( g_language )
          {
            if ( g_language == 1 )
            {
              v1 = mem<u16>((u32)(v29) + 2 * (v7));
            }
            else if ( g_language == 2 )
            {
              v1 = mem<u16>((u32)(v28) + 2 * (v7));
            }
          }
          else
          {
            v1 = mem<u16>((u32)(v30) + 2 * (v7));
          }
          v8 = name2id("heya");
          print_mes2(v1, 16, 24, -1, -1, v8, mem<s8>((u32)(&v31) + 1 * (v7)), 4);
          disp_sprite(216, 9, 756, 0xFFFFFFFF, 18, 6, nullptr);
          v9 = name2id("heya");
          disp_mes(37, 9, v9, 18, 0, 255, 6);
          v10 = name2id("heya");
          disp_mes(579, 9, v10, 19, 0, 255, 6);
        }
        v11 = (s8)t->at<u8>(141);
        if ( v11 > 3 )
        {
          if ( v11 == 4 && !t->at<u8>(28) )
          {
            v13 = name2id("heya");
            disp_mes(35, 405, v13, 13, 0, 255, 5);
            disp_sprite(16, 400, 760, 0xFFFFFFFF, 18, 6, nullptr);
            v14 = name2id("heya");
            print_mes2(208, 405, 24, -1, -1, v14, 16, 3);
            disp_sprite(186, 400, 760, 0xFFFFFFFF, 18, 6, nullptr);
            v15 = name2id("heya");
            print_mes2(368, 405, 24, -1, -1, v15, 17, 3);
            disp_sprite(356, 400, 760, 0xFFFFFFFF, 18, 6, nullptr);
          }
        }
        else
        {
          v12 = name2id("heya");
          disp_mes(35, 405, v12, 13, 0, 255, 5);
          disp_sprite(26, 400, 759, 0xFFFFFFFF, 18, 6, nullptr);
        }
        v16 = (s8)t->at<u8>(141);
        if ( v16 == 2 )
        {
          terminal_get_sys(P(t));
        }
        else if ( v16 >= 2 )
        {
          if ( v16 < 4 )
            terminal_field_sys(P(t));
        }
        else if ( t->at<u8>(141) )
        {
          if ( v16 >= 0 )
            terminal_battle_sys(P(t));
        }
        else
        {
          terminal_kousin_sys(P(t));
        }
        v17 = t->at<s16>(156);
        if ( v17 != -1 )
        {
          Se_On(0, v17, 0);
          t->at<u16>(156) = -1;
        }
        return disp_sprite(0, 0, 824, 0xFFFFFFFF, 18, -1, nullptr);
      }
      if ( (g_pad[0].trig & 0x40) != 0 )
      {
        if ( (--t->at<u8>(141) & 0x80u) != 0 )
          t->at<u8>(141) = 3;
      }
      else
      {
        if ( (g_pad[0].trig & 0x20) == 0 )
          goto LABEL_27;
        if ( (s8)++t->at<u8>(141) > 3 )
          t->at<u8>(141) = 0;
      }
      t->at<u8>(142) = 0;
      t->at<u8>(143) = 0;
      t->at<u8>(28) = 0;
      t->at<u8>(29) = 0;
      t->at<u8>(30) = 0;
      t->at<u8>(25) = 0;
      t->at<u16>(156) = 0;
      goto LABEL_27;
    }
    g_dispMode = 3;
    v18 = t->at<u8>(141);
    if ( !t->at<u8>(28) )
    {
      if ( g_language )
      {
        if ( g_language == 1 )
        {
          v1 = mem<u16>((u32)(v29) + 2 * (v18));
        }
        else if ( g_language == 2 )
        {
          v1 = mem<u16>((u32)(v28) + 2 * (v18));
        }
      }
      else
      {
        v1 = mem<u16>((u32)(v30) + 2 * (v18));
      }
      v19 = name2id("heya");
      print_mes2(v1, 16, 24, -1, -1, v19, mem<s8>((u32)(&v31) + 1 * (v18)), 4);
      disp_sprite(216, 9, 756, 0xFFFFFFFF, 18, 6, nullptr);
      v20 = name2id("heya");
      disp_mes(37, 9, v20, 18, 0, 255, 6);
      v21 = name2id("heya");
      disp_mes(579, 9, v21, 19, 0, 255, 6);
    }
    v22 = (s8)t->at<u8>(141);
    if ( v22 > 3 )
    {
      if ( v22 == 4 && !t->at<u8>(28) )
      {
        v24 = name2id("heya");
        disp_mes(35, 405, v24, 13, 0, 255, 5);
        disp_sprite(16, 400, 760, 0xFFFFFFFF, 18, 6, nullptr);
        v25 = name2id("heya");
        print_mes2(208, 405, 24, -1, -1, v25, 16, 3);
        disp_sprite(186, 400, 760, 0xFFFFFFFF, 18, 6, nullptr);
        v26 = name2id("heya");
        print_mes2(368, 405, 24, -1, -1, v26, 17, 3);
        disp_sprite(356, 400, 760, 0xFFFFFFFF, 18, 6, nullptr);
      }
    }
    else
    {
      v23 = name2id("heya");
      disp_mes(35, 405, v23, 13, 0, 255, 5);
      disp_sprite(26, 400, 759, 0xFFFFFFFF, 18, 6, nullptr);
    }
    v27 = (s8)t->at<u8>(141);
    if ( v27 == 2 )
    {
      terminal_get_sys(P(t));
    }
    else if ( v27 >= 2 )
    {
      if ( v27 < 4 )
        terminal_field_sys(P(t));
    }
    else if ( t->at<u8>(141) )
    {
      if ( v27 >= 0 )
        terminal_battle_sys(P(t));
    }
    else
    {
      terminal_kousin_sys(P(t));
    }
    disp_sprite(0, 0, 824, 0xFFFFFFFF, 18, 6, nullptr);
    result = check_fade();
    if ( !result )
    {
      gc_memset(P((s32)&G<u8>(0x804A29E0)), 0, 8);
      Stream_Start(65);
      g_plStep = 0;
      g_plMode = 0;
      set_fade_in();
      mem<u32>(t->at<u32>(12) + 16) = 1;
      return kill_task(P(t));
    }
  }
  return;
}

// 800C3B1C make_terminal__FP7task_st
void make_terminal(task_st* t) {
    alignas(8) u8 frame_[120] = {};  // original stack layout
    s32 (&v43)[28] = *reinterpret_cast<s32 (*)[28]>(frame_ + 8);
    u8* task__FPFP7task_st_vP7task_stUl = nullptr;
    s32 v2 = 0;
    f64 v3 = 0;
    s32 result = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32* v9 = nullptr;
    s32* v10 = nullptr;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32* v17 = nullptr;
    s32 v18 = 0;
    s32 v19 = 0;
    s32* v20 = nullptr;
    char v21 = 0;
    s32 v22 = 0;
    s32* v23 = nullptr;
    s32 v24 = 0;
    s32* v25 = nullptr;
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
    s32 i = 0;
    s32 j = 0;
    s32 k = 0;
    s32 m = 0;
    s32 n = 0;
    s32 ii = 0;

  task__FPFP7task_st_vP7task_stUl = P((u8*)make_task(terminal, P(t), 0x242A0000u));
  v2 = 0;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 141) = 0;
  v3 = 255.0f;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 142) = 0;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 143) = 0;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 144) = 0;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 148) = v3;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 156) = -1;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 28) = 0;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 29) = 0;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 30) = 0;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 24) = 0;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 25) = 0;
  result = (u16)g_pad[1].held;
  if ( (g_pad[1].held & 0x100) != 0 )
  {
    v5 = 0;
    v6 = 62;
    do
    {
      v7 = (s16)(v5 + 1);
      v8 = (s16)(v5 + 2);
      v9 = P(&(&g_frameCount)[((s16)v5 >> 5) + ((v5 & 0x8000u) != 0 && (v5 & 0x1F) != 0)]);
      mem<s32>(v9 + (739)) |= 1 << (rol32(((s16)v5 << 27) - ((u32)(s16)v5 >> 31), 5) + ((v5 & 0x8000u) != 0));
      v10 = P(&(&g_frameCount)[v7 / 32]);
      v11 = (s16)(v5 + 3);
      v12 = mem<s32>(v10 + (739)) | (1 << (rol32((v7 << 27) - ((u32)v7 >> 31), 5) + (v7 < 0)));
      v13 = (s16)(v5 + 4);
      mem<s32>(v10 + (739)) = P(v12);
      mem<s32>(gc<u8>(0x804A2060) + 4 * (v8 / 32 + 739)) |= 1 << (rol32((v8 << 27) - ((u32)v8 >> 31), 5) + (v8 < 0));
      mem<s32>(gc<u8>(0x804A2060) + 4 * (v11 / 32 + 739)) |= 1 << (rol32((v11 << 27) - ((u32)v11 >> 31), 5) + (v11 < 0));
      mem<s32>(gc<u8>(0x804A2060) + 4 * (v13 / 32 + 739)) |= 1 << (rol32((v13 << 27) - ((u32)v13 >> 31), 5) + (v13 < 0));
      v14 = (s16)(v5 + 5);
      v16 = (s16)(v5 + 7);
      v17 = P(&(&g_frameCount)[v14 / 32]);
      v18 = mem<s32>(v17 + (739)) | (1 << (rol32((v14 << 27) - ((u32)v14 >> 31), 5) + (v14 < 0)));
      v15 = (s16)(v5 + 6);
      mem<s32>(v17 + (739)) = P(v18);
      v5 += 8;
      mem<s32>(gc<u8>(0x804A2060) + 4 * (v15 / 32 + 739)) |= 1 << (rol32((v15 << 27) - ((u32)v15 >> 31), 5) + (v15 < 0));
      mem<s32>(gc<u8>(0x804A2060) + 4 * (v16 / 32 + 739)) |= 1 << (rol32((v16 << 27) - ((u32)v16 >> 31), 5) + (v16 < 0));
      --v6;
    }
    while ( v6 );
    v19 = 500 - v5;
    if ( v5 < 500 )
    {
      do
      {
        v20 = P(&(&g_frameCount)[((s16)v5 >> 5) + ((v5 & 0x8000u) != 0 && (v5 & 0x1F) != 0)]);
        v21 = rol32(((s16)v5 << 27) - ((u32)(s16)v5 >> 31), 5) + ((v5 & 0x8000u) != 0);
        ++v5;
        mem<s32>(v20 + (739)) |= 1 << v21;
        --v19;
      }
      while ( v19 );
    }
    v22 = 0;
    v23 = P(&g_frameCount);
    v24 = 0;
    v25 = P(&g_frameCount);
    v26 = 6;
    do
    {
      v27 = mem<s32>(gc<u8>(0x804A2068) + 4 * (0)) + 196608 + v24;
      v24 += 60;
      mem<s32>(v25 + (610)) = P(v27 + 19392);
      mem<s32>(v25 + (611)) = P(mem<s32>(gc<u8>(0x804A2068) + 4 * (0)) + 196608 + 10 * (v22 + 1) + 19392);
      v28 = 10 * (v22 + 3);
      v29 = 10 * (v22 + 4);
      mem<s32>(v25 + (612)) = P(mem<s32>(gc<u8>(0x804A2068) + 4 * (0)) + 196608 + 10 * (v22 + 2) + 19392);
      v30 = 10 * (v22 + 5);
      v22 += 6;
      mem<s32>(v25 + (613)) = P(mem<s32>(gc<u8>(0x804A2068) + 4 * (0)) + 196608 + v28 + 19392);
      mem<s32>(v25 + (614)) = P(mem<s32>(gc<u8>(0x804A2068) + 4 * (0)) + 196608 + v29 + 19392);
      mem<s32>(v25 + (615)) = P(mem<s32>(gc<u8>(0x804A2068) + 4 * (0)) + 196608 + v30 + 19392);
      v25 += 6;
      --v26;
    }
    while ( v26 );
    result = 1;
    v31 = 5;
    do
    {
      mem<u16>(reinterpret_cast<u8*>(v23) + 2636) = 1;
      mem<u16>(reinterpret_cast<u8*>(v23) + 2638) = 1;
      mem<u16>(reinterpret_cast<u8*>(v23) + 2640) = 1;
      mem<u16>(reinterpret_cast<u8*>(v23) + 2642) = 1;
      mem<u16>(reinterpret_cast<u8*>(v23) + 2644) = 1;
      mem<u16>(reinterpret_cast<u8*>(v23) + 2646) = 1;
      mem<u16>(reinterpret_cast<u8*>(v23) + 2648) = 1;
      mem<u16>(reinterpret_cast<u8*>(v23) + 2650) = 1;
      mem<u16>(reinterpret_cast<u8*>(v23) + 2652) = 1;
      mem<u16>(reinterpret_cast<u8*>(v23) + 2654) = 1;
      mem<u16>(reinterpret_cast<u8*>(v23) + 2656) = 1;
      mem<u16>(reinterpret_cast<u8*>(v23) + 2658) = 1;
      mem<u16>(reinterpret_cast<u8*>(v23) + 2660) = 1;
      mem<u16>(reinterpret_cast<u8*>(v23) + 2662) = 1;
      mem<u16>(reinterpret_cast<u8*>(v23) + 2664) = 1;
      mem<u16>(reinterpret_cast<u8*>(v23) + 2666) = 1;
      mem<u16>(reinterpret_cast<u8*>(v23) + 2668) = 1;
      mem<u16>(reinterpret_cast<u8*>(v23) + 2670) = 1;
      mem<u16>(reinterpret_cast<u8*>(v23) + 2672) = 1;
      mem<u16>(reinterpret_cast<u8*>(v23) + 2674) = 1;
      mem<u16>(reinterpret_cast<u8*>(v23) + 2676) = 1;
      mem<u16>(reinterpret_cast<u8*>(v23) + 2678) = 1;
      mem<u16>(reinterpret_cast<u8*>(v23) + 2680) = 1;
      mem<u16>(reinterpret_cast<u8*>(v23) + 2682) = 1;
      mem<u16>(reinterpret_cast<u8*>(v23) + 2684) = 1;
      mem<u16>(reinterpret_cast<u8*>(v23) + 2686) = 1;
      mem<u16>(reinterpret_cast<u8*>(v23) + 2688) = 1;
      mem<u16>(reinterpret_cast<u8*>(v23) + 2690) = 1;
      mem<u16>(reinterpret_cast<u8*>(v23) + 2692) = 1;
      mem<u16>(reinterpret_cast<u8*>(v23) + 2694) = 1;
      v23 += 15;
      --v31;
    }
    while ( v31 );
  }
  else if ( (g_pad[1].held & 0x40) != 0 )
  {
    v32 = mem<s32>(gc<u8>(0x8026B4E4));
    v33 = mem<s32>(gc<u8>(0x8026B4E8));
    v34 = mem<s32>(gc<u8>(0x8026B4EC));
    v35 = mem<s32>(gc<u8>(0x8026B4F0));
    v36 = mem<s32>(gc<u8>(0x8026B4F4));
    do
    {
      result = v2 == v32;
      if ( v2 == v33 )
        ++result;
      if ( v2 == v34 )
        ++result;
      if ( v2 == v35 )
        ++result;
      if ( v2 == v36 )
        ++result;
      if ( !result )
        result = check_target_data(v2);
      ++v2;
    }
    while ( v2 < 36 );
  }
  else if ( (g_pad[1].held & 0x20) != 0 )
  {
    for ( i = 1504; i < 1907; ++i )
      flag_on(i);
    for ( j = 0; j < 35; ++j )
      flag_on(j + 1468);
    flag_on(1531);
    flag_on(1532);
    flag_on(1533);
    flag_on(1534);
    for ( k = 1383; k < 1415; ++k )
      flag_on(k);
    for ( m = 1461; m < 1464; ++m )
      flag_on(m);
    for ( n = 1464; n < 1467; ++n )
      flag_on(n);
    flag_off(1536);
  }
  if ( (g_pad[1].held & 0x40) != 0 )
  {
    for ( ii = 0; ii < 10; ++ii )
    {
      gc_memset(P((s32)v43), 0, 16);
      dv_get_item_data_on(ii + 1, P(v43), 3);
    }
    flag_off(1531);
    return flag_off(1536);
  }
  return;
}

// 800C40CC poster_sys__FP7task_st
void poster_sys(task_st* t) {
    alignas(8) u8 frame_[416] = {};  // original stack layout
    u32 (&v32)[10] = *reinterpret_cast<u32 (*)[10]>(frame_ + 24);
    u32 (&v33)[10] = *reinterpret_cast<u32 (*)[10]>(frame_ + 64);
    u32 (&v34)[9] = *reinterpret_cast<u32 (*)[9]>(frame_ + 104);
    char& v36 = *reinterpret_cast<char*>(frame_ + 220);
    char& v37 = *reinterpret_cast<char*>(frame_ + 224);
    s32*& v38 = *reinterpret_cast<s32**>(frame_ + 304);
    s32& v39 = *reinterpret_cast<s32*>(frame_ + 308);
    s32& v40 = *reinterpret_cast<s32*>(frame_ + 312);
    s32& v41 = *reinterpret_cast<s32*>(frame_ + 316);
    s32& v42 = *reinterpret_cast<s32*>(frame_ + 320);
    s32& v43 = *reinterpret_cast<s32*>(frame_ + 324);
    s32& v44 = *reinterpret_cast<s32*>(frame_ + 328);
    s32& v45 = *reinterpret_cast<s32*>(frame_ + 332);
    s32& v46 = *reinterpret_cast<s32*>(frame_ + 336);
    s32& v47 = *reinterpret_cast<s32*>(frame_ + 340);
    s32 v1 = 0;
    s32* v3 = nullptr;
    s32* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v13 = 0;
    s16 v14 = 0;
    u64 v15 = 0;
    s32 v16 = 0;
    s16* v17 = nullptr;
    u32 v18 = 0;
    u64 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    u64 v24 = 0;
    u64 v25 = 0;
    s32 v26 = 0;
    s16 v27 = 0;
    u64 v28 = 0;
    u64 v29 = 0;
    u64 v30 = 0;

  v3 = P((s32*)&v36);
  v4 = P((gc<u8>(0x8026A668)));
  v38 = P(&g_frameCount);
  v5 = 10;
  do
  {
    v6 = mem<s32>(v4 + (1));
    v4 += 2;
    v7 = mem<s32>(v4);
    mem<s32>(v3 + (1)) = P(v6);
    v3 += 2;
    mem<s32>(v3) = P(v7);
    --v5;
  }
  while ( v5 );
  v47 = mem<s32>(gc<u8>(0x8026A760));
  v46 = mem<s32>(gc<u8>(0x804A2BEC) + 4 * (0)) | 0x400;
  v13 = 0;
  v39 = mem<s32>(gc<u8>(0x8026A764));
  v40 = mem<s32>(gc<u8>(0x8026A768));
  v33[9] = mem<s32>(gc<u8>(0x8026A758));
  v41 = mem<s32>(gc<u8>(0x8026A76C));
  v32[1] = mem<s32>(gc<u8>(0x8026A760));
  v42 = mem<s32>(gc<u8>(0x8026A770));
  v32[2] = mem<s32>(gc<u8>(0x8026A764));
  v43 = mem<s32>(gc<u8>(0x8026A774));
  v32[3] = mem<s32>(gc<u8>(0x8026A768));
  v44 = mem<s32>(gc<u8>(0x8026A778));
  v32[4] = mem<s32>(gc<u8>(0x8026A76C));
  v32[5] = mem<s32>(gc<u8>(0x8026A770));
  v32[6] = mem<s32>(gc<u8>(0x8026A774));
  v32[7] = mem<s32>(gc<u8>(0x8026A778));
  v32[8] = mem<s32>(gc<u8>(0x8026A77C));
  v45 = mem<s32>(gc<u8>(0x8026A77C));
  v34[0] = mem<s32>(gc<u8>(0x8026A70C));
  v34[1] = mem<s32>(gc<u8>(0x8026A710));
  v34[2] = mem<s32>(gc<u8>(0x8026A714));
  v34[3] = mem<s32>(gc<u8>(0x8026A718));
  v34[4] = mem<s32>(gc<u8>(0x8026A71C));
  v34[5] = mem<s32>(gc<u8>(0x8026A720));
  v34[6] = mem<s32>(gc<u8>(0x8026A724));
  v34[7] = mem<s32>(gc<u8>(0x8026A728));
  v34[8] = mem<s32>(gc<u8>(0x8026A72C));
  mem<u32>(gc<u8>(0x8026A6B8) + 4 * (0)) = P(mem<s32>(gc<u8>(0x8026A730)));
  v33[0] = mem<s32>(gc<u8>(0x8026A734));
  v33[1] = mem<s32>(gc<u8>(0x8026A738));
  v33[2] = mem<s32>(gc<u8>(0x8026A73C));
  v33[3] = mem<s32>(gc<u8>(0x8026A740));
  v33[4] = mem<s32>(gc<u8>(0x8026A744));
  v33[5] = mem<s32>(gc<u8>(0x8026A748));
  v33[6] = mem<s32>(gc<u8>(0x8026A74C));
  v33[7] = mem<s32>(gc<u8>(0x8026A750));
  v33[8] = mem<s32>(gc<u8>(0x8026A754));
  v32[0] = mem<s32>(gc<u8>(0x8026A75C));
  v32[9] = mem<s32>(gc<u8>(0x8026A780));
  mem<s32>(gc<u8>(0x804A2BEC) + 4 * (0)) |= 0x400u;
  do
  {
    v14 = t->at<u16>(44);
    if ( (mem<s32>(gc<u8>(0x804A2060) + 4 * ((s16)(v14 + 10) / 32 + 739)) & (1 << (rol32(((s16)(v14 + 10) << 27) - ((u32)(s16)(v14 + 10) >> 31), 5) + ((s16)(v14 + 10) < 0)))) != 0 )
    {
      disp_sprite(13, 10, v14 + 847, 0xFFFFFFFF, 18, 5, nullptr);
      if ( g_language )
      {
        if ( g_language == 1 )
        {
          v1 = v33[t->at<s16>(44)];
        }
        else if ( g_language == 2 )
        {
          v1 = v32[t->at<s16>(44)];
        }
      }
      else
      {
        v1 = v34[t->at<s16>(44)];
      }
      v15 = name2id("heya");
      print_mes2(v1 + 92, 288, 24, -1, -1, v15, t->at<u16>(44) + 210, 5);
    }
    else
    {
      disp_sprite(13, 10, 857, 0xFFFFFFFF, 18, 5, nullptr);
    }
    ++v13;
  }
  while ( v13 < 9 );
  v16 = 0;
  v17 = P((s16*)&v37);
  do
  {
    if ( v16 != 9 || (mem<s32>(gc<u8>(0x804A2BEC) + 4 * (0)) & (1 << rol32(-1744830464, 5))) != 0 )
    {
      if ( (mem<s32>(gc<u8>(0x804A2060) + 4 * ((s16)(v16 + 10) / 32 + 739)) & (1 << (rol32(((s16)(v16 + 10) << 27) - ((u32)(s16)(v16 + 10) >> 31), 5) + ((s16)(v16 + 10) < 0)))) != 0 )
        disp_sprite(mem<s16>(v17) + 1, mem<s16>(v17 + (1)) + 1, v16 + 836, 0xFFFFFFFF, 18, 5, nullptr);
      else
        disp_sprite(mem<s16>(v17) + 1, mem<s16>(v17 + (1)) + 1, 846, 0xFFFFFFFF, 18, 5, nullptr);
      if ( v16 != t->at<s16>(44) )
        disp_panel(mem<s16>(v17) + 1, mem<s16>(v17 + (1)) + 1, mem<s16>(v17) + 65, mem<s16>(v17 + (1)) + 45, 0xA0u, 18, 4);
      v18 = 830472447;
      if ( t->at<s16>(44) == v16 )
        v18 = 301232639;
      disp_panel(mem<s16>(v17), mem<s16>(v17 + (1)), mem<s16>(v17) + 66, mem<s16>(v17 + (1)) + 46, v18, 18, 6);
    }
    ++v16;
    v17 += 4;
  }
  while ( v16 < 10 );
  if ( t->at<u8>(25) == 1 )
  {
    v26 = t->child_done;
    if ( v26 == 2 )
    {
      mem<u8>(reinterpret_cast<u8*>(v38) + 2394) = P(t->at<u16>(44));
      set_fade_out();
      ++t->at<u8>(24);
      ++t->at<u8>(25);
    }
    else if ( v26 == 3 )
    {
      t->at<u8>(25) = 0;
    }
    else if ( v26 >= 100 )
    {
      v27 = v26 - 100;
      t->child_done = 0;
      v28 = name2id("heya");
      make_kaiwawin(v28, v27, P(t));
    }
  }
  else if ( !t->at<u8>(25) )
  {
    t->child_done = 0;
    if ( (g_pad[0].trig & 0x100) != 0 )
    {
      t->at<u16>(50) = 3;
      if ( (mem<s32>(gc<u8>(0x804A2BEC) + 4 * ((s16)(t->at<u16>(44) + 10) / 32)) & (1 << (rol32( ((s16)(t->at<u16>(44) + 10) << 27) - ((u32)(s16)(t->at<u16>(44) + 10) >> 31), 5) + ((s16)(t->at<u16>(44) + 10) < 0)))) != 0 )
      {
        ++t->at<u8>(25);
        t->child_done = 0;
        v19 = name2id("heya");
        make_kaiwawin(v19, 6, P(t));
        t->at<u16>(50) = 1;
      }
    }
    else if ( (g_pad[0].trig & 0x200) == 0 || check_fade() )
    {
      if ( (g_pad[0].repeat & 8) != 0 )
      {
        if ( !t->at<u16>(48) )
        {
          v20 = shiword(P(mem<u32>(gc<u8>(0x8026A6B8) + 4 * (2 * t->at<s16>(44) + 1))));
          if ( v20 != -1 )
          {
            t->at<u16>(44) = P(v20);
            t->at<u16>(50) = 0;
          }
        }
      }
      else if ( (g_pad[0].repeat & 4) != 0 )
      {
        v21 = (s16)(mem<u32>(gc<u8>(0x8026A6B8) + 4 * (2 * t->at<s16>(44) + 1)));
        if ( v21 != -1 )
        {
          t->at<u16>(44) = P(v21);
          t->at<u16>(50) = 0;
          if ( t->at<u16>(44) == 9 && (mem<s32>(gc<u8>(0x804A2BEC) + 4 * (0)) & (1 << rol32(-1744830464, 5))) == 0 )
            t->at<u16>(44) = 6;
        }
      }
      else if ( (g_pad[0].repeat & 1) == 0 || t->child_done )
      {
        if ( (g_pad[0].repeat & 2) != 0 && !t->child_done )
        {
          v23 = (s16)(mem<u32>(gc<u8>(0x8026A6B8) + 4 * (2 * t->at<s16>(44) + 2)));
          if ( v23 != -1 )
          {
            t->at<u16>(44) = P(v23);
            t->at<u16>(50) = 0;
          }
        }
      }
      else
      {
        v22 = shiword(P(mem<u32>(gc<u8>(0x8026A6B8) + 4 * (2 * t->at<s16>(44) + 2))));
        if ( v22 != -1 )
        {
          t->at<u16>(44) = P(v22);
          t->at<u16>(50) = 0;
        }
      }
    }
    else
    {
      set_fade_out();
      ++t->at<u8>(24);
      t->at<u8>(25) = 3;
      t->at<u16>(50) = 2;
    }
    if ( (mem<s32>(gc<u8>(0x804A2BEC) + 4 * ((s16)(t->at<u16>(44) + 10) / 32)) & (1 << (rol32( ((s16)(t->at<u16>(44) + 10) << 27) - ((u32)(s16)(t->at<u16>(44) + 10) >> 31), 5) + ((s16)(t->at<u16>(44) + 10) < 0)))) != 0 )
    {
      v24 = name2id("heya");
      disp_mes(104, 312, v24, 8, 0, 255, 6);
    }
    else
    {
      v25 = name2id("heya");
      disp_mes(104, 312, v25, 9, 0, 255, 6);
    }
  }
  t->at<u16>(42) += 4;
  if ( t->at<s16>(42) >= 556 )
    t->at<u16>(42) = -8;
  disp_sprite2(32, 320, P((gc<u8>(0x803151E4))), 0xFFFFFFFF, 18, 6);
  v29 = name2id("white");
  disp_panel2( 12, 320, 76, 437, t->at<u16>(42), 0, 300.0f, 20, 0x80000000, v29, 0.0f, 1.0f, 6);
  v30 = name2id("new4");
  disp_panel2( 12, 320, 628, 437, 0, 0, 200.0f, 21, 0xFFFFFFFF, v30, 0.0f, 1.0f, 6);
  return disp_sprite2(74, 282, P((gc<u8>(0x803150C8))), 0xFFFFFFFF, 18, 6);
}

// 800C4A14 poster__FP7task_st
void poster(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  g_plMode = 2;
  g_plStep = 0;
  v2 = (s8)mem<u8>(a1 + 24);
  if ( v2 == 2 )
  {
    g_dispMode = 3;
    poster_sys(P(a1));
    v3 = t->at<s16>(50);
    if ( v3 != -1 )
    {
      Se_On(0, v3, 0);
      t->at<u16>(50) = -1;
    }
    return disp_sprite(0, 0, 824, 0xFFFFFFFF, 18, 6, nullptr);
  }
  else if ( v2 >= 2 )
  {
    if ( v2 < 4 )
    {
      g_dispMode = 3;
      poster_sys(P(a1));
      disp_sprite(0, 0, 824, 0xFFFFFFFF, 18, 6, nullptr);
      a1 = P((u32)check_fade());
      if ( !a1 )
      {
        Stream_Start(65);
        g_plStep = 0;
        g_plMode = 0;
        set_fade_in();
        mem<u32>(t->at<u32>(12) + 16) = 1;
        return kill_task(P(t));
      }
    }
  }
  else if ( mem<u8>(a1 + 24) )
  {
    if ( v2 >= 0 )
    {
      g_dispMode = 3;
      a1 = P((u32)check_fade());
      if ( !a1 )
      {
        set_fade_in();
        ++t->at<u8>(24);
      }
    }
  }
  else
  {
    g_dispMode = 3;
    set_fade_out();
    t->at<u8>(25) = 0;
    ++t->at<u8>(24);
  }
  return;
}

// 800C4BB0 make_poster__FP7task_st
void make_poster(task_st* t) {
    u8* result = nullptr;

  result = P((u8*)make_task(poster, P(t), 0x24200000u));
  mem<u16>(result + 42) = 0;
  mem<u16>(result + 44) = 0;
  mem<u16>(result + 46) = 0;
  mem<u32>(result + 48) = 0xFFFF;
  mem<u8>(result + 24) = 0;
  return;
}

// 800C4C00 disp_bgmplayer_jog__FP7task_st
void disp_bgmplayer_jog(task_st* t) {
    alignas(8) u8 frame_[496] = {};  // original stack layout
    s32& v107 = *reinterpret_cast<s32*>(frame_ + 8);
    u32 (&v108)[2] = *reinterpret_cast<u32 (*)[2]>(frame_ + 12);
    char (&v109)[8] = *reinterpret_cast<char (*)[8]>(frame_ + 20);
    s32& v110 = *reinterpret_cast<s32*>(frame_ + 28);
    s32& v111 = *reinterpret_cast<s32*>(frame_ + 32);
    s32& v112 = *reinterpret_cast<s32*>(frame_ + 36);
    char& v114 = *reinterpret_cast<char*>(frame_ + 64);
    s64& v115 = *reinterpret_cast<s64*>(frame_ + 224);
    f64& v116 = *reinterpret_cast<f64*>(frame_ + 232);
    f64& v117 = *reinterpret_cast<f64*>(frame_ + 240);
    f64& v118 = *reinterpret_cast<f64*>(frame_ + 248);
    f64& v119 = *reinterpret_cast<f64*>(frame_ + 256);
    f64& v120 = *reinterpret_cast<f64*>(frame_ + 264);
    f64& v121 = *reinterpret_cast<f64*>(frame_ + 272);
    f64& v122 = *reinterpret_cast<f64*>(frame_ + 280);
    f64& v123 = *reinterpret_cast<f64*>(frame_ + 288);
    s32& v125 = *reinterpret_cast<s32*>(frame_ + 300);
    s64& v126 = *reinterpret_cast<s64*>(frame_ + 304);
    f64& v127 = *reinterpret_cast<f64*>(frame_ + 312);
    s32& v129 = *reinterpret_cast<s32*>(frame_ + 324);
    u32* v8 = nullptr;
    s32* v9 = nullptr;
    s32 v13 = 0;
    bool v14 = 0;
    s32 v15 = 0;
    f64 v16 = 0;
    f64 v17 = 0;
    f32* v18 = nullptr;
    u32* v20 = nullptr;
    f64 v21 = 0;
    s32 i = 0;
    u64 v23 = 0;
    f64 v24 = 0;
    s32 v25 = 0;
    u64 v26 = 0;
    s32 v27 = 0;
    s32 v28 = 0;
    s32 v29 = 0;
    char* v30 = nullptr;
    s32 v31 = 0;
    char* v32 = nullptr;
    f64 v33 = 0;
    f64 v34 = 0;
    s32 v35 = 0;
    s32 result = 0;
    f64 v37 = 0;
    f64 v38 = 0;
    u32 v39 = 0;
    f64 v40 = 0;
    s32 v41 = 0;
    s32 v42 = 0;
    s32 v43 = 0;
    f64 v45 = 0;
    f64 v46 = 0;
    f64 v47 = 0;
    s32 v48 = 0;
    f64 v49 = 0;
    f32* v50 = nullptr;
    f64 v51 = 0;
    u32* v52 = nullptr;
    f64 v53 = 0;
    s32 v54 = 0;
    s32 v55 = 0;
    f32* v56 = nullptr;
    f64 v57 = 0;
    f64 v58 = 0;
    f64 v59 = 0;
    f64 v60 = 0;
    s32 v61 = 0;
    s32 v62 = 0;
    s32 v63 = 0;
    f64 v64 = 0;
    f32* v65 = nullptr;
    f64 v66 = 0;
    f64 v67 = 0;
    f64 v68 = 0;
    f64 v69 = 0;
    s32 v70 = 0;
    u64 v71 = 0;
    f64 v72 = 0;
    f64 v73 = 0;
    f64 v74 = 0;
    f64 v75 = 0;
    s32 v76 = 0;
    u64 v77 = 0;
    f64 v78 = 0;
    f64 v79 = 0;
    f64 v80 = 0;
    f64 v81 = 0;
    s32 v82 = 0;
    s32 v83 = 0;
    s32 v84 = 0;
    char* str__FPce = nullptr;
    f64 v86 = 0;
    f64 v87 = 0;
    f64 v88 = 0;
    f64 v89 = 0;
    s32 v90 = 0;
    char* v91 = nullptr;
    f64 v92 = 0;
    f64 v93 = 0;
    f64 v94 = 0;
    f64 v95 = 0;
    f64 v96 = 0;
    u32 v97 = 0;
    f64 v98 = 0;
    f64 v99 = 0;
    f64 v100 = 0;
  v13 = 5;
  mem<u32>(v8 + (1)) = P(mem<s32>(v9 + (1)));
  v14 = t->at<u8>(28) == 0;
  v107 = mem<s32>(gc<u8>(0x8026A648));
  v108[0] = mem<s32>(gc<u8>(0x8026A64C));
  v108[1] = mem<s32>(gc<u8>(0x8026A650));
  strcpy(P(v109), "\n\n\nx\n\n\n");
  v110 = mem<s32>(gc<u8>(0x8026A65C));
  v111 = mem<s32>(gc<u8>(0x8026A660));
  v112 = mem<s32>(gc<u8>(0x8026A664));
  mem<u32>(gc<u8>(0x8026A590) + 4 * (0)) = P(mem<s32>(gc<u8>(0x8026A668)));
  if ( v14 )
    v13 = 15;
  if ( t->at<u32>(32) )
  {
    if ( t->at<u8>(55) )
    {
      v41 = 1;
      v42 = 9;
      v43 = t->at<s16>(40) - 3;
      if ( v43 < 1 )
        v43 += 51;
    }
    else
    {
      v41 = 0;
      v42 = 8;
      v43 = t->at<s16>(40) - 4;
      if ( v43 < 1 )
        v43 += 51;
    }
    v45 = 390.0f;
    result = 1717960704;
    v46 = 34.0f;
    v47 = 2.0f;
    v48 = v41;
    v49 = 5.0f;
    v50 = P((f32*)(gc<u8>(0x8026A590) + 4 * (5 * v41 + 1)));
    v51 = 33.0f;
    v52 = P(&v108[v41 - 1]);
    v53 = v13 ^ 0x80000000;
    while ( v48 < v42 )
    {
      v54 = v48 - 1;
      if ( !t->at<u8>(55) )
        v54 = v48 + 1;
      if ( t->at<s16>(44) == v43 )
      {
        v55 = t->at<u32>(32);
        v118 = v13 ^ 0x80000000;
        v56 = P((f32*)(gc<u8>(0x8026A590) + 4 * (5 * v54 + 1)));
        v57 = mem<f32>(v50);
        v58 = (f32)(mem<f32>(v56) - mem<f32>(v50));
        v115 = v13 ^ 0x80000000;
        v59 = mem<f32>(v50 + (1));
        v60 = (f32)(mem<f32>(v56 + (1)) - mem<f32>(v50 + (1)));
        v119 = (v13 - v55) ^ 0x80000000;
        v116 = ((v13 - v55) ^ 0x80000000);
        v117 = (s32)(f32)((f32)((f32)((f32)((f64)(s32)((v13 - v55))) * (f32)((f32)v58 / (f32)((f64)(s32)(v13)))) + (f32)v57) - 10.0f);
        v120 = (s32)(f32)(5.0f + (f32)((f32)((f32)((f64)(s32)((((v13 - v55) ^ 0x80000000)) ^ 0x80000000)) * (f32)((f32)v60 / (f32)((f64)(s32)(v13)))) + (f32)v59));
        disp_sprite((s16)(v117), (s16)(v120), 790, 0xFFFFFFFF, 18, 6, P((gc<u8>(0x805AB830))));
      }
      v61 = t->at<u32>(32);
      v62 = v13 - v61;
      v63 = (u8)mem<u32>(v52) + (v13 - v61) * (((u8)v108[v54 - 1] - (u8)mem<u32>(v52)) / v13);
      if ( v63 > 255 )
        v63 = 255;
      v119 = v53;
      v64 = mem<f32>(v50 + (1));
      v65 = P((f32*)(gc<u8>(0x8026A590) + 4 * (5 * v54 + 1)));
      v66 = (f32)(mem<f32>(v65 + (1)) - mem<f32>(v50 + (1)));
      v117 = v53;
      v67 = mem<f32>(v50);
      v68 = (f32)(mem<f32>(v65) - mem<f32>(v50));
      v120 = v62 ^ 0x80000000;
      v118 = v62 ^ 0x80000000;
      v69 = (f32)((f32)((f32)((f64)(s32)(v62)) * (f32)((f32)v66 / (f32)((f64)(s32)(v13)))) + (f32)v64);
      v115 = (s32)v69;
      v122 = (s32)(f32)((f32)v46 + (f32)v69);
      v116 = (s32)(f32)((f32)((f32)((f64)(s32)(v62)) * (f32)((f32)v68 / (f32)((f64)(s32)(v13)))) + (f32)v67);
      v121 = (s32)(f32)((f32)v45 + (f32)((f32)((f32)((f64)(s32)(v62)) * (f32)((f32)v68 / (f32)((f64)(s32)(v13)))) + (f32)v67));
      disp_panel((s16)(v116), (s32)v69, (s16)(v121), (s16)(v122), v63 | 0xA0A0A00, 18, 6);
      if ( (mem<s32>(gc<u8>(0x804A2060) + 4 * ((s16)(v43 - 1 + 50) / 32 + 739)) & (1 << (rol32(((s16)(v43 - 1 + 50) << 27) - ((u32)(s16)(v43 - 1 + 50) >> 31), 5) + ((s16)(v43 - 1 + 50) < 0)))) != 0 )
      {
        v70 = v13 - t->at<u32>(32);
        v71 = name2id("heya");
        v121 = v13 ^ 0x80000000;
        v72 = mem<f32>(v50);
        v73 = (f32)(mem<f32>(v65) - (f32)v72);
        v118 = v13 ^ 0x80000000;
        v74 = mem<f32>(v50 + (1));
        v75 = mem<f32>(v65 + (1));
        v122 = v70 ^ 0x80000000;
        v119 = v70 ^ 0x80000000;
        v117 = (s32)(f32)(5.0f + (f32)((f32)((f32)((f64)(s32)(v70)) * (f32)((f32)((f32)v75 - (f32)v74) / (f32)((f64)(s32)(v13)))) + (f32)v74));
        v120 = (s32)(f32)(72.0f + (f32)(28.0f + (f32)(5.0f + (f32)((f32)((f32)((f64)(s32)(v70)) * (f32)((f32)v73 / (f32)((f64)(s32)(v13)))) + (f32)v72))));
        disp_mes((s16)(v120), (s16)(v117), v71, v43 + 249, 0, 255, 6);
      }
      v76 = v13 - t->at<u32>(32);
      v77 = name2id("heya");
      v121 = v53;
      v78 = mem<f32>(v50);
      v79 = (f32)(mem<f32>(v65) - mem<f32>(v50));
      v118 = v53;
      v80 = mem<f32>(v50 + (1));
      v81 = mem<f32>(v65 + (1));
      v122 = v76 ^ 0x80000000;
      v119 = v76 ^ 0x80000000;
      v120 = (s32)(f32)((f32)v47 + (f32)((f32)v49 + (f32)((f32)((f32)((f64)(s32)(v76)) * (f32)((f32)v79 / (f32)((f64)(s32)(v13)))) + (f32)v78)));
      v117 = (s32)(f32)((f32)v49 + (f32)((f32)((f32)((f64)(s32)(v76)) * (f32)((f32)((f32)v81 - (f32)v80) / (f32)((f64)(s32)(v13)))) + (f32)v80));
      disp_mes((s16)(v120), (s16)(v117), v77, 60, 0, 255, 6);
      v82 = 0;
      v83 = v43 / 10;
      if ( g_language == 2 )
        v82 = 13;
      if ( v83 > 0 )
      {
        v84 = v13 - t->at<u32>(32);
        str__FPce = P((char*)make_str("%2d", v83));
        v120 = v13 ^ 0x80000000;
        v86 = mem<f32>(v50);
        v87 = (f32)(mem<f32>(v65) - mem<f32>(v50));
        v117 = v13 ^ 0x80000000;
        v88 = mem<f32>(v50 + (1));
        v89 = mem<f32>(v65 + (1));
        v121 = v84 ^ 0x80000000;
        v118 = v84 ^ 0x80000000;
        v122 = v82 ^ 0x80000000;
        v119 = (s32)(f32)((f32)((f64)(s32)(v82)) + (f32)(21.0f + (f32)((f32)((f32)((f64)(s32)(v84)) * (f32)((f32)v87 / (f32)((f64)(s32)(v13)))) + (f32)v86)));
        v116 = (s32)(f32)(5.0f + (f32)((f32)((f32)((f64)(s32)(v84)) * (f32)((f32)((f32)v89 - (f32)v88) / (f32)((f64)(s32)(v13)))) + (f32)v88));
        print_number_font((s16)(v119), (s16)(v116), P(str__FPce), 0, 6);
      }
      v90 = v13 - t->at<u32>(32);
      v91 = P((char*)make_str("%2d", v43 % 10));
      v120 = v53;
      v92 = mem<f32>(v50);
      v93 = (f32)(mem<f32>(v65) - mem<f32>(v50));
      v117 = v53;
      v94 = mem<f32>(v50 + (1));
      v95 = mem<f32>(v65 + (1));
      v121 = v90 ^ 0x80000000;
      v118 = v90 ^ 0x80000000;
      v122 = v82 ^ 0x80000000;
      v119 = (s32)(f32)((f32)((f64)(s32)(v82)) + (f32)((f32)v51 + (f32)((f32)((f32)((f64)(s32)(v90)) * (f32)((f32)v93 / (f32)((f64)(s32)(v13)))) + (f32)v92)));
      v116 = (s32)(f32)((f32)v49 + (f32)((f32)((f32)((f64)(s32)(v90)) * (f32)((f32)((f32)v95 - (f32)v94) / (f32)((f64)(s32)(v13)))) + (f32)v94));
      print_number_font((s16)(v119), (s16)(v116), P(v91), 0, 6);
      v123 = v53;
      v96 = mem<f32>(v50);
      v97 = (v13 - t->at<u32>(32)) ^ 0x80000000;
      v98 = (f32)(mem<f32>(v65) - mem<f32>(v50));
      v127 = v53;
      v99 = mem<f32>(v50 + (1));
      v100 = (f32)(mem<f32>(v65 + (1)) - mem<f32>(v50 + (1)));
      v115 = v97 | 0x4330000000000000LL;
      v126 = v115;
      v125 = (s32)(f32)((f32)((f32)((f64)(s32)((v97) ^ 0x80000000)) * (f32)((f32)v98 / (f32)((f64)(s32)(v13)))) + (f32)v96);
      v129 = (s32)(f32)((f32)((f32)((f64)(s32)((v97) ^ 0x80000000)) * (f32)((f32)v100 / (f32)((f64)(s32)(v13)))) + (f32)v99);
      disp_sprite(v125, v129, 786, 0xFFFFFFFF, 18, 6, P((gc<u8>(0x805AB830))));
      if ( ++v43 > 51 )
        v43 -= 51;
      v50 += 5;
      ++v52;
      ++v48;
    }
  }
  else
  {
    v15 = t->at<s16>(40) - 3;
    if ( v15 < 1 )
      v15 += 51;
    v16 = 2.0f;
    v17 = 5.0f;
    v18 = P((f32*)&v114);
    v20 = P(v108);
    v21 = 33.0f;
    for ( i = 1; i < 8; ++i )
    {
      if ( (mem<s32>(gc<u8>(0x804A2060) + 4 * ((s16)(v15 - 1 + 50) / 32 + 739)) & (1 << (rol32(((s16)(v15 - 1 + 50) << 27) - ((u32)(s16)(v15 - 1 + 50) >> 31), 5) + ((s16)(v15 - 1 + 50) < 0)))) != 0 )
      {
        v23 = name2id("heya");
        v24 = (f32)(72.0f + (f32)(28.0f + (f32)(5.0f + mem<f32>(v18))));
        v116 = (s32)(f32)(5.0f + mem<f32>(v18 + (1)));
        v115 = (s32)v24;
        disp_mes((s32)v24, (s16)(v116), v23, v15 + 249, 0, 255, 6);
      }
      if ( t->at<s16>(44) == v15 )
      {
        v25 = (s32)(f32)(5.0f + mem<f32>(v18 + (1)));
        v116 = (s32)(f32)(mem<f32>(v18) - 10.0f);
        v115 = v25;
        disp_sprite((s16)(v116), v25, 790, 0xFFFFFFFF, 18, 6, P((gc<u8>(0x805AB830))));
      }
      v26 = name2id("heya");
      v27 = (s32)(f32)((f32)v16 + (f32)((f32)v17 + mem<f32>(v18)));
      v115 = (s32)(f32)((f32)v17 + mem<f32>(v18 + (1)));
      v116 = v27;
      disp_mes(v27, v115, v26, 60, 0, 255, 6);
      v28 = 0;
      v29 = v15 / 10;
      if ( g_language == 2 )
        v28 = 13;
      if ( v29 > 0 )
      {
        v30 = P((char*)make_str("%2d", v29));
        v116 = v28 ^ 0x80000000;
        v31 = (s32)(f32)((f32)((f64)(s32)(v28)) + (f32)(21.0f + mem<f32>(v18)));
        v117 = (s32)(f32)(5.0f + mem<f32>(v18 + (1)));
        v115 = v31;
        print_number_font(v31, (s16)(v117), P(v30), 0, 6);
      }
      v32 = P((char*)make_str("%2d", v15 % 10));
      v33 = mem<f32>(v18);
      v117 = v28 ^ 0x80000000;
      v34 = (f32)((f32)v17 + mem<f32>(v18 + (1)));
      v115 = (s32)v34;
      v116 = (s32)(f32)((f32)((f64)(s32)(v28)) + (f32)((f32)v21 + (f32)v33));
      print_number_font((s16)(v116), (s32)v34, P(v32), 0, 6);
      v35 = (s32)mem<f32>(v18 + (1));
      v118 = (s32)mem<f32>(v18);
      v119 = v35;
      disp_sprite((s16)(v118), v35, 786, 0xFFFFFFFF, 18, 6, P((gc<u8>(0x805AB830))));
      if ( i != 4 )
      {
        v37 = mem<f32>(v18 + (1));
        v38 = (f32)(390.0f + mem<f32>(v18));
        v39 = mem<u32>(v20);
        v40 = (f32)(34.0f + mem<f32>(v18 + (1)));
        v119 = (s32)mem<f32>(v18);
        v118 = (s32)v37;
        v117 = (s32)v38;
        v116 = (s32)v40;
        disp_panel((s16)(v119), (s32)v37, (s32)v38, (s32)v40, v39, 18, 3);
      }
      if ( ++v15 > 51 )
        v15 -= 51;
      ++v20;
      v18 += 5;
    }
  }
  return;
}

// 800C57D0 bgmplayer__FP7task_st
void bgmplayer(task_st* t) {
    s32 v1 = 0;
    s32 v3 = 0;
    s32 result = 0;
    s32 v5 = 0;
    s32 v7 = 0;
    s16 v8 = 0;
    s16 v9 = 0;
    s16 v10 = 0;
    s32 v11 = 0;
    s16 v12 = 0;
    s16 v13 = 0;
    s16 v14 = 0;
    s32 v15 = 0;
    char v16 = 0;
    s8 v17 = 0;
    s32 v18 = 0;
    s32 v20 = 0;
    s32 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    s8 v25 = 0;
    s32 v27 = 0;
    s32 v28 = 0;
    s16 v29 = 0;
    s32 v30 = 0;
    s8 v31 = 0;
    s32 v32 = 0;
    s32 v33 = 0;
    s32 v34 = 0;
    s32 v35 = 0;
    s16 v36 = 0;
    s16 v37 = 0;
    s16 v38 = 0;

  v1 = 0;
  v3 = 51;
  do
    --v3;
  while ( v3 );
  result = (s32)(gc<u8>(0x803E0000));
  g_plMode = 2;
  g_plStep = 0;
  v5 = (s8)t->at<u8>(24);
  if ( v5 == 2 )
  {
    if ( !check_fade() )
      ++t->at<u8>(24);
    disp_bgmplayer_jog(P(t));
    v7 = t->at<u8>(52);
    v8 = 770;
    if ( !v7 )
      v8 = 762;
    v9 = 771;
    if ( v7 == 1 )
      v9 = 763;
    v10 = 773;
    if ( v7 == 2 )
      v10 = 765;
    disp_sprite(20, 205, v8, 0xFFFFFFFF, 17, 3, nullptr);
    disp_sprite(66, 205, v9 + (s8)t->at<u8>(53), 0xFFFFFFFF, 17, 3, nullptr);
    disp_sprite(110, 205, v10 + (s8)t->at<u8>(54), 0xFFFFFFFF, 17, 3, nullptr);
    disp_sprite(0, 0, 811, 0xFFFFFFFF, 18, 3, nullptr);
    disp_sprite(0, 84, 812, 0xFFFFFFFF, 18, 6, nullptr);
    disp_sprite(0, 367, 813, 0xFFFFFFFF, 18, 3, nullptr);
    return disp_sprite(0, 70, 814, 0xFFFFFFFF, 18, 5, nullptr);
  }
  else
  {
    if ( v5 < 2 )
    {
      if ( t->at<u8>(24) )
      {
        if ( v5 >= 0 )
        {
          result = check_fade();
          if ( !result )
          {
            set_fade_in();
            Stream_Stop_All();
            ++t->at<u8>(24);
          }
        }
      }
      else
      {
        set_fade_out();
        ++t->at<u8>(24);
      }
      return;
    }
    if ( v5 != 4 )
    {
      if ( v5 >= 4 )
        return;
      g_dispMode = 3;
      disp_bgmplayer_jog(P(t));
      v11 = t->at<u8>(52);
      v12 = 770;
      if ( !v11 )
        v12 = 762;
      v13 = 771;
      if ( v11 == 1 )
        v13 = 763;
      v14 = 773;
      if ( v11 == 2 )
        v14 = 765;
      disp_sprite(20, 205, v12, 0xFFFFFFFF, 17, 3, nullptr);
      disp_sprite(66, 205, v13 + (s8)t->at<u8>(53), 0xFFFFFFFF, 17, 3, nullptr);
      disp_sprite(110, 205, v14 + (s8)t->at<u8>(54), 0xFFFFFFFF, 17, 3, nullptr);
      disp_sprite(0, 0, 811, 0xFFFFFFFF, 18, 3, nullptr);
      disp_sprite(0, 84, 812, 0xFFFFFFFF, 18, 6, nullptr);
      disp_sprite(0, 367, 813, 0xFFFFFFFF, 18, 3, nullptr);
      disp_sprite(0, 70, 814, 0xFFFFFFFF, 18, 5, nullptr);
      v15 = t->at<u8>(58);
      if ( v15 )
        t->at<u8>(58) = P(v15 - 1);
      if ( !t->at<u32>(32) )
      {
        if ( (g_pad[0].held & 4) != 0 )
        {
          t->at<u32>(32) = 15;
          t->at<u8>(55) = 0;
          t->at<u16>(56) = 602;
          goto LABEL_75;
        }
        if ( (g_pad[0].held & 8) != 0 )
        {
          t->at<u32>(32) = 15;
          t->at<u8>(55) = 1;
          t->at<u16>(56) = 602;
          goto LABEL_75;
        }
        if ( (g_pad[0].repeat & 1) != 0 )
        {
          v16 = t->at<u8>(52) - 1;
          t->at<u8>(52) = P(v16);
          if ( v16 < 0 )
            t->at<u8>(52) = 0;
          t->at<u16>(56) = 0;
          goto LABEL_75;
        }
        if ( (g_pad[0].repeat & 2) != 0 )
        {
          v17 = t->at<u8>(52) + 1;
          t->at<u8>(52) = P(v17);
          if ( v17 > 2 )
            t->at<u8>(52) = 2;
          t->at<u16>(56) = 0;
          goto LABEL_75;
        }
        if ( (g_pad[0].trig & 0x100) == 0 || t->at<u8>(58) )
        {
          if ( (g_pad[0].trig & 0x200) != 0 )
          {
            set_fade_out();
            ++t->at<u8>(24);
            Stream_Stop_All();
            t->at<u16>(56) = 2;
          }
        }
        else
        {
          v18 = t->at<u8>(52);
          if ( !v18 )
          {
            set_fade_out();
            ++t->at<u8>(24);
            Stream_Stop_All();
            t->at<u16>(56) = 1;
            goto LABEL_75;
          }
          if ( v18 == 1 )
          {
            if ( t->at<s32>(48) > -1 )
            {
              v20 = t->at<s16>(40);
              if ( (mem<s32>(gc<u8>(0x804A2060) + 4 * ((s16)(v20 - 1 + 50) / 32 + 739)) & (1 << (rol32(((s16)(v20 - 1 + 50) << 27) - ((u32)(s16)(v20 - 1 + 50) >> 31), 5) + ((s16)(v20 - 1 + 50) < 0)))) != 0 )
              {
                if ( t->at<s16>(42) == v20 )
                {
                  t->at<u8>(53) = 0;
                  t->at<u32>(48) = 0;
                  t->at<u16>(42) = 0;
                  t->at<u16>(44) = 0;
                  v21 = Stream_Check(2);
                  if ( v21 )
                    Stream_Stop_All();
                  t->at<u16>(56) = 1;
                  t->at<u16>(44) = 0;
                }
                else
                {
                  t->at<u16>(42) = P(v20);
                  t->at<u8>(53) = 1;
                  Stream_Start(mem<s16>(gc<u8>(0x80316CF8) + 2 * (t->at<s16>(40) - 1)));
                  t->at<u16>(56) = 1;
                  t->at<u8>(58) = 30;
                  t->at<u16>(44) = P(t->at<u16>(40));
                  t->at<u32>(48) = 0;
                }
                goto LABEL_75;
              }
              t->at<u8>(53) = 0;
              t->at<u32>(48) = 0;
              t->at<u16>(42) = 0;
              t->at<u16>(44) = 0;
              v22 = Stream_Check(2);
              if ( !v22 )
              {
                t->at<u16>(56) = 3;
                goto LABEL_75;
              }
LABEL_57:
              Stream_Stop_All();
              t->at<u16>(56) = 1;
              goto LABEL_75;
            }
            if ( !t->at<u16>(44) )
              goto LABEL_75;
            v23 = t->at<s16>(40);
            if ( (mem<s32>(gc<u8>(0x804A2060) + 4 * ((s16)(v23 - 1 + 50) / 32 + 739)) & (1 << (rol32(((s16)(v23 - 1 + 50) << 27) - ((u32)(s16)(v23 - 1 + 50) >> 31), 5) + ((s16)(v23 - 1 + 50) < 0)))) == 0 )
            {
              t->at<u8>(53) = 0;
              t->at<u32>(48) = 0;
              t->at<u16>(42) = 0;
              t->at<u16>(44) = 0;
              v22 = Stream_Check(2);
              if ( !v22 )
              {
                t->at<u16>(56) = 3;
                goto LABEL_75;
              }
              goto LABEL_57;
            }
            if ( t->at<s16>(42) == v23 )
            {
              t->at<u8>(53) = 0;
              t->at<u32>(48) = 0;
              t->at<u16>(42) = 0;
              t->at<u16>(44) = 0;
              v24 = Stream_Check(2);
              if ( v24 )
                Stream_Stop_All();
              t->at<u16>(56) = 1;
              t->at<u16>(44) = 0;
            }
            else
            {
              t->at<u16>(42) = P(v23);
              t->at<u16>(44) = P(t->at<u16>(40));
              t->at<u8>(53) = 1;
              Stream_Start(mem<s16>(gc<u8>(0x80316CF8) + 2 * (t->at<s16>(40) - 1)));
              t->at<u16>(56) = 1;
              t->at<u8>(58) = 30;
              t->at<u32>(48) = 0;
            }
          }
          else if ( v18 == 2 && t->at<s32>(48) > -1 )
          {
            v25 = t->at<u8>(54) + 1;
            t->at<u8>(54) = P(v25);
            if ( v25 > 2 )
              t->at<u8>(54) = 0;
            t->at<u16>(56) = 1;
          }
        }
      }
LABEL_75:
      v27 = t->at<u32>(32);
      if ( v27 > 0 )
        t->at<u32>(32) = P(v27 - 1);
      if ( !t->at<u32>(32) )
      {
        v28 = t->at<u8>(55);
        if ( v28 == 1 )
        {
          v29 = t->at<u16>(40) + 1;
          t->at<u16>(40) = P(v29);
          if ( v29 > 51 )
            t->at<u16>(40) = 1;
          t->at<u8>(55) = -1;
        }
        else if ( !(u8)v28 )
        {
          if ( (s16)--t->at<u16>(40) < 1 )
            t->at<u16>(40) = 51;
          t->at<u8>(55) = -1;
        }
      }
      if ( t->at<u8>(53) == 1 )
      {
        v30 = t->at<u32>(48);
        if ( v30 >= 0 )
        {
          t->at<u32>(48) = P(v30 + 1);
          if ( v30 + 1 > mem<s32>(gc<u8>(0x80316BB8) + 4 * (t->at<s16>(40) - 1)) )
          {
            t->at<u32>(48) = -240;
            Stream_FadeOut_Stereo(6000);
          }
        }
      }
      result = t->at<u32>(48);
      if ( result >= 0 )
        goto LABEL_104;
      t->at<u32>(48) = P(result + 1);
      if ( t->at<u32>(48) )
        goto LABEL_104;
      Stream_Stop_All();
      v31 = t->at<u8>(54);
      result = v31;
      if ( v31 == 2 )
      {
        t->at<u8>(53) = 0;
        t->at<u32>(48) = 0;
        t->at<u16>(42) = 0;
        t->at<u16>(44) = 0;
        goto LABEL_104;
      }
      if ( v31 )
      {
        if ( v31 != 1 )
          goto LABEL_104;
        v32 = t->at<s16>(44) + 1;
        v33 = 52 - v32;
        if ( v32 < 52 )
        {
          do
          {
            if ( v1 != 1 && (mem<s32>(gc<u8>(0x804A2060) + 4 * ((s16)(v32 - 1 + 50) / 32 + 739)) & (1 << (rol32(((s16)(v32 - 1 + 50) << 27) - ((u32)(s16)(v32 - 1 + 50) >> 31), 5) + ((s16)(v32 - 1 + 50) < 0)))) != 0 )
            {
              t->at<u16>(44) = P(v32);
              v1 = 1;
              t->at<u16>(42) = P(t->at<u16>(44));
            }
            v32 = set_loword(v32, v32 + 1);
            --v33;
          }
          while ( v33 );
        }
        if ( !v1 )
        {
          t->at<u16>(44) = 1;
          t->at<u16>(42) = P(t->at<u16>(44));
        }
      }
      result = (s32)Stream_Start(mem<s16>(gc<u8>(0x80316CF8) + 2 * (t->at<s16>(44) - 1)));
LABEL_104:
      v34 = t->at<s16>(56);
      if ( v34 != -1 )
      {
        Se_On(0, v34, 0);
        t->at<u16>(56) = -1;
      }
      return;
    }
    g_dispMode = 3;
    disp_bgmplayer_jog(P(t));
    v35 = t->at<u8>(52);
    v36 = 770;
    if ( !v35 )
      v36 = 762;
    v37 = 771;
    if ( v35 == 1 )
      v37 = 763;
    v38 = 773;
    if ( v35 == 2 )
      v38 = 765;
    disp_sprite(20, 205, v36, 0xFFFFFFFF, 17, 3, nullptr);
    disp_sprite(66, 205, v37 + (s8)t->at<u8>(53), 0xFFFFFFFF, 17, 3, nullptr);
    disp_sprite(110, 205, v38 + (s8)t->at<u8>(54), 0xFFFFFFFF, 17, 3, nullptr);
    disp_sprite(0, 0, 811, 0xFFFFFFFF, 18, 3, nullptr);
    disp_sprite(0, 84, 812, 0xFFFFFFFF, 18, 6, nullptr);
    disp_sprite(0, 367, 813, 0xFFFFFFFF, 18, 3, nullptr);
    disp_sprite(0, 70, 814, 0xFFFFFFFF, 18, 5, nullptr);
    result = check_fade();
    if ( !result )
    {
      Stream_Start(65);
      g_plStep = 0;
      g_plMode = 0;
      set_fade_in();
      mem<u32>(t->at<u32>(12) + 16) = 1;
      return kill_task(P(t));
    }
  }
  return;
}

// 800C6330 make_bgmplayer__FP7task_st
void make_bgmplayer(task_st* t) {
    u8* result = nullptr;

  result = P((u8*)make_task(bgmplayer, P(t), 0x242A0000u));
  mem<u8>(result + 52) = 1;
  mem<u32>(result + 48) = 0;
  mem<u16>(result + 40) = 1;
  mem<u16>(result + 42) = 0;
  mem<u8>(result + 53) = 0;
  mem<u16>(result + 54) = 255;
  mem<u32>(result + 32) = 0;
  mem<u8>(result + 28) = 0;
  mem<u8>(result + 24) = 0;
  mem<u8>(result + 25) = 0;
  mem<u16>(result + 56) = -1;
  mem<u8>(result + 58) = 0;
  mem<u16>(result + 44) = 0;
  return;
}

// 800C63A4 disp_demoview__FP7task_st
void disp_demoview(task_st* t) {
    alignas(8) u8 frame_[1584] = {};  // original stack layout
    u32 (&v208)[9] = *reinterpret_cast<u32 (*)[9]>(frame_ + 8);
    s32& v209 = *reinterpret_cast<s32*>(frame_ + 44);
    u32 (&v210)[7] = *reinterpret_cast<u32 (*)[7]>(frame_ + 48);
    u32 (&v211)[60] = *reinterpret_cast<u32 (*)[60]>(frame_ + 76);
    u32 (&v212)[59] = *reinterpret_cast<u32 (*)[59]>(frame_ + 316);
    u8 (&v213)[380] = *reinterpret_cast<u8 (*)[380]>(frame_ + 552);
    char& v214 = *reinterpret_cast<char*>(frame_ + 932);
    u32 (&v215)[120] = *reinterpret_cast<u32 (*)[120]>(frame_ + 936);
    f64& v216 = *reinterpret_cast<f64*>(frame_ + 1416);
    f64& v217 = *reinterpret_cast<f64*>(frame_ + 1424);
    f64& v218 = *reinterpret_cast<f64*>(frame_ + 1432);
    f64& v219 = *reinterpret_cast<f64*>(frame_ + 1440);
    f64& v220 = *reinterpret_cast<f64*>(frame_ + 1448);
    f64& v221 = *reinterpret_cast<f64*>(frame_ + 1456);
    f64& v222 = *reinterpret_cast<f64*>(frame_ + 1464);
    f64& v223 = *reinterpret_cast<f64*>(frame_ + 1472);
    s32* v5 = nullptr;
    s32* v6 = nullptr;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    char* v10 = nullptr;
    s32* v11 = nullptr;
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
    u32* v76 = nullptr;
    s32* v77 = nullptr;
    s32 v78 = 0;
    s32 v79 = 0;
    s32 v80 = 0;
    s32 v81 = 0;
    u32* v82 = nullptr;
    s32* v83 = nullptr;
    s32 v84 = 0;
    s32 v85 = 0;
    s32 v86 = 0;
    s32 v87 = 0;
    s32 v88 = 0;
    bool v89 = 0;
    f64 v90 = 0;
    u32* v91 = nullptr;
    f64 v92 = 0;
    f32* v93 = nullptr;
    f64 v94 = 0;
    s32 i = 0;
    s32 v96 = 0;
    s32 v97 = 0;
    s32 v98 = 0;
    s64 v99 = 0;
    s16 v100 = 0;
    u32* v101 = nullptr;
    u64 v102 = 0;
    s32 v103 = 0;
    s32 v104 = 0;
    f64 v105 = 0;
    f64 v106 = 0;
    f64 v107 = 0;
    f64 v108 = 0;
    s32 v109 = 0;
    f32* v110 = nullptr;
    s32 v111 = 0;
    s32 v112 = 0;
    s32 v113 = 0;
    f32* v114 = nullptr;
    s32 v115 = 0;
    s32 v116 = 0;
    s32 v117 = 0;
    s32 v118 = 0;
    s32 v119 = 0;
    s32 v120 = 0;
    s32 v121 = 0;
    s32 v122 = 0;
    f32* v123 = nullptr;
    f32* v124 = nullptr;
    s32 v125 = 0;
    s32 v126 = 0;
    f32* v127 = nullptr;
    f64 v128 = 0;
    f64 v129 = 0;
    f64 v130 = 0;
    f64 v131 = 0;
    f64 v132 = 0;
    f64 v133 = 0;
    f64 v134 = 0;
    f64 v135 = 0;
    f64 v136 = 0;
    f64 v137 = 0;
    f64 v138 = 0;
    f64 v139 = 0;
    f64 v140 = 0;
    f64 v141 = 0;
    f64 v142 = 0;
    f64 v143 = 0;
    f64 v144 = 0;
    f32* v145 = nullptr;
    f64 v146 = 0;
    f64 v147 = 0;
    f64 v148 = 0;
    f64 v149 = 0;
    f64 v150 = 0;
    f64 v151 = 0;
    f64 v152 = 0;
    f64 v153 = 0;
    f64 v154 = 0;
    f64 v155 = 0;
    f64 v156 = 0;
    f64 v157 = 0;
    f64 v158 = 0;
    f64 v159 = 0;
    f64 v160 = 0;
    f64 v161 = 0;
    f64 v162 = 0;
    f32* v163 = nullptr;
    f64 v164 = 0;
    f64 v165 = 0;
    f64 v166 = 0;
    s32* v167 = nullptr;
    s32* v168 = nullptr;
    s32 v169 = 0;
    s32 v170 = 0;
    u8* v171 = nullptr;
    s32 v172 = 0;
    s32 v173 = 0;
    s64 v174 = 0;
    u32* v175 = nullptr;
    u64 v176 = 0;
    s32 v177 = 0;
    f64 v178 = 0;
    f64 v179 = 0;
    f64 v180 = 0;
    f64 v181 = 0;
    s32 v182 = 0;
    s32 v183 = 0;
    s32 v184 = 0;
    u64 v185 = 0;
    s16 v186 = 0;
    s32 v187 = 0;
    s32 v188 = 0;
    char* str__FPce = nullptr;
    char* v190 = nullptr;
    s32 v191 = 0;
    s32 v192 = 0;
    s64 v193 = 0;
    u64 v194 = 0;
    u64 v195 = 0;
    s32 v196 = 0;
    s32 v197 = 0;
    s32 v198 = 0;
    s32 v199 = 0;
    s16 v200 = 0;
    s16 v201 = 0;
    s16 v202 = 0;
    s16 v203 = 0;

  v5 = P((s32*)v213);
  v6 = P((gc<u8>(0x8026A108)));
  v209 = mem<s32>(gc<u8>(0x8026A0C4));
  v210[0] = mem<s32>(gc<u8>(0x8026A0C8));
  v210[1] = mem<s32>(gc<u8>(0x8026A0CC));
  v210[2] = mem<s32>(gc<u8>(0x8026A0D0));
  v210[3] = mem<s32>(gc<u8>(0x8026A0D4));
  v210[4] = mem<s32>(gc<u8>(0x8026A0D8));
  v210[5] = mem<s32>(gc<u8>(0x8026A0DC));
  v210[6] = mem<s32>(gc<u8>(0x8026A0E0));
  v211[0] = mem<s32>(gc<u8>(0x8026A0E4));
  v208[0] = mem<s32>(gc<u8>(0x8026A0E8));
  v208[1] = mem<s32>(gc<u8>(0x8026A0EC));
  v208[2] = mem<s32>(gc<u8>(0x8026A0F0));
  v208[3] = mem<s32>(gc<u8>(0x8026A0F4));
  v208[4] = mem<s32>(gc<u8>(0x8026A0F8));
  v208[5] = mem<s32>(gc<u8>(0x8026A0FC));
  v208[6] = mem<s32>(gc<u8>(0x8026A100));
  v208[7] = mem<s32>(gc<u8>(0x8026A104));
  v208[8] = mem<s32>(gc<u8>(0x8026A108));
  v7 = 25;
  do
  {
    v8 = mem<s32>(v6 + (1));
    v6 += 2;
    v9 = mem<s32>(v6);
    mem<s32>(v5 + (1)) = P(v8);
    v5 += 2;
    mem<s32>(v5) = P(v9);
    --v7;
  }
  while ( v7 );
  v10 = P(&v214);
  v11 = P((s32*)(gc<u8>(0x8026A1D4)));
  v12 = 60;
  do
  {
    v13 = mem<s32>(v11 + (1));
    v11 += 2;
    v14 = mem<s32>(v11);
    mem<u32>(reinterpret_cast<u8*>(v10) + 4) = P(v13);
    v10 += 8;
    mem<u32>(v10) = v14;
    --v12;
  }
  while ( v12 );
  { u64 id_ = name2id("d01000"); v215[0] = (u32)(id_ >> 32); v15 = (u32)id_; }
  v215[1] = v15;
  { u64 id_ = name2id("d01000"); v215[2] = (u32)(id_ >> 32); v16 = (u32)id_; }
  v215[3] = v16;
  { u64 id_ = name2id("d01010"); v215[4] = (u32)(id_ >> 32); v17 = (u32)id_; }
  v215[5] = v17;
  { u64 id_ = name2id("d01020"); v215[6] = (u32)(id_ >> 32); v18 = (u32)id_; }
  v215[7] = v18;
  { u64 id_ = name2id("d01030"); v215[8] = (u32)(id_ >> 32); v19 = (u32)id_; }
  v215[9] = v19;
  { u64 id_ = name2id("d01040"); v215[10] = (u32)(id_ >> 32); v20 = (u32)id_; }
  v215[11] = v20;
  { u64 id_ = name2id("d02000"); v215[12] = (u32)(id_ >> 32); v21 = (u32)id_; }
  v215[13] = v21;
  { u64 id_ = name2id("d02010"); v215[14] = (u32)(id_ >> 32); v22 = (u32)id_; }
  v215[15] = v22;
  { u64 id_ = name2id("d02020"); v215[16] = (u32)(id_ >> 32); v23 = (u32)id_; }
  v215[17] = v23;
  { u64 id_ = name2id("d02030"); v215[18] = (u32)(id_ >> 32); v24 = (u32)id_; }
  v215[19] = v24;
  { u64 id_ = name2id("d02041"); v215[20] = (u32)(id_ >> 32); v25 = (u32)id_; }
  v215[21] = v25;
  { u64 id_ = name2id("d02050"); v215[22] = (u32)(id_ >> 32); v26 = (u32)id_; }
  v215[23] = v26;
  { u64 id_ = name2id("d02060"); v215[24] = (u32)(id_ >> 32); v27 = (u32)id_; }
  v215[25] = v27;
  { u64 id_ = name2id("d02061"); v215[26] = (u32)(id_ >> 32); v28 = (u32)id_; }
  v215[27] = v28;
  { u64 id_ = name2id("d02062"); v215[28] = (u32)(id_ >> 32); v29 = (u32)id_; }
  v215[29] = v29;
  { u64 id_ = name2id("d02090"); v215[30] = (u32)(id_ >> 32); v30 = (u32)id_; }
  v215[31] = v30;
  { u64 id_ = name2id("d03020"); v215[32] = (u32)(id_ >> 32); v31 = (u32)id_; }
  v215[33] = v31;
  { u64 id_ = name2id("d03040"); v215[34] = (u32)(id_ >> 32); v32 = (u32)id_; }
  v215[35] = v32;
  { u64 id_ = name2id("d03080"); v215[36] = (u32)(id_ >> 32); v33 = (u32)id_; }
  v215[37] = v33;
  { u64 id_ = name2id("d03100"); v215[38] = (u32)(id_ >> 32); v34 = (u32)id_; }
  v215[39] = v34;
  { u64 id_ = name2id("d04020"); v215[40] = (u32)(id_ >> 32); v35 = (u32)id_; }
  v215[41] = v35;
  { u64 id_ = name2id("d04030"); v215[42] = (u32)(id_ >> 32); v36 = (u32)id_; }
  v215[43] = v36;
  { u64 id_ = name2id("d04040"); v215[44] = (u32)(id_ >> 32); v37 = (u32)id_; }
  v215[45] = v37;
  { u64 id_ = name2id("d04050"); v215[46] = (u32)(id_ >> 32); v38 = (u32)id_; }
  v215[47] = v38;
  { u64 id_ = name2id("d04051"); v215[48] = (u32)(id_ >> 32); v39 = (u32)id_; }
  v215[49] = v39;
  { u64 id_ = name2id("d04070"); v215[50] = (u32)(id_ >> 32); v40 = (u32)id_; }
  v215[51] = v40;
  { u64 id_ = name2id("d04090"); v215[52] = (u32)(id_ >> 32); v41 = (u32)id_; }
  v215[53] = v41;
  { u64 id_ = name2id("d05020"); v215[54] = (u32)(id_ >> 32); v42 = (u32)id_; }
  v215[55] = v42;
  { u64 id_ = name2id("d05051"); v215[56] = (u32)(id_ >> 32); v43 = (u32)id_; }
  v215[57] = v43;
  { u64 id_ = name2id("d05060"); v215[58] = (u32)(id_ >> 32); v44 = (u32)id_; }
  v215[59] = v44;
  { u64 id_ = name2id("d05070"); v215[60] = (u32)(id_ >> 32); v45 = (u32)id_; }
  v215[61] = v45;
  { u64 id_ = name2id("d05080"); v215[62] = (u32)(id_ >> 32); v46 = (u32)id_; }
  v215[63] = v46;
  { u64 id_ = name2id("d05090"); v215[64] = (u32)(id_ >> 32); v47 = (u32)id_; }
  v215[65] = v47;
  { u64 id_ = name2id("d06000"); v215[66] = (u32)(id_ >> 32); v48 = (u32)id_; }
  v215[67] = v48;
  { u64 id_ = name2id("d06020"); v215[68] = (u32)(id_ >> 32); v49 = (u32)id_; }
  v215[69] = v49;
  { u64 id_ = name2id("d06050"); v215[70] = (u32)(id_ >> 32); v50 = (u32)id_; }
  v215[71] = v50;
  { u64 id_ = name2id("d06060"); v215[72] = (u32)(id_ >> 32); v51 = (u32)id_; }
  v215[73] = v51;
  { u64 id_ = name2id("d06070"); v215[74] = (u32)(id_ >> 32); v52 = (u32)id_; }
  v215[75] = v52;
  { u64 id_ = name2id("d06080"); v215[76] = (u32)(id_ >> 32); v53 = (u32)id_; }
  v215[77] = v53;
  { u64 id_ = name2id("d06090"); v215[78] = (u32)(id_ >> 32); v54 = (u32)id_; }
  v215[79] = v54;
  { u64 id_ = name2id("d07010"); v215[80] = (u32)(id_ >> 32); v55 = (u32)id_; }
  v215[81] = v55;
  { u64 id_ = name2id("d07050"); v215[82] = (u32)(id_ >> 32); v56 = (u32)id_; }
  v215[83] = v56;
  { u64 id_ = name2id("d07060"); v215[84] = (u32)(id_ >> 32); v57 = (u32)id_; }
  v215[85] = v57;
  { u64 id_ = name2id("d08040"); v215[86] = (u32)(id_ >> 32); v58 = (u32)id_; }
  v215[87] = v58;
  { u64 id_ = name2id("d08060"); v215[88] = (u32)(id_ >> 32); v59 = (u32)id_; }
  v215[89] = v59;
  { u64 id_ = name2id("d08070"); v215[90] = (u32)(id_ >> 32); v60 = (u32)id_; }
  v215[91] = v60;
  { u64 id_ = name2id("d08110"); v215[92] = (u32)(id_ >> 32); v61 = (u32)id_; }
  v215[93] = v61;
  { u64 id_ = name2id("d08120"); v215[94] = (u32)(id_ >> 32); v62 = (u32)id_; }
  v215[95] = v62;
  { u64 id_ = name2id("d09010"); v215[96] = (u32)(id_ >> 32); v63 = (u32)id_; }
  v215[97] = v63;
  { u64 id_ = name2id("d09100"); v215[98] = (u32)(id_ >> 32); v64 = (u32)id_; }
  v215[99] = v64;
  { u64 id_ = name2id("d09110"); v215[100] = (u32)(id_ >> 32); v65 = (u32)id_; }
  v215[101] = v65;
  { u64 id_ = name2id("d09120"); v215[102] = (u32)(id_ >> 32); v66 = (u32)id_; }
  v215[103] = v66;
  { u64 id_ = name2id("d10010"); v215[104] = (u32)(id_ >> 32); v67 = (u32)id_; }
  v215[105] = v67;
  { u64 id_ = name2id("d10050"); v215[106] = (u32)(id_ >> 32); v68 = (u32)id_; }
  v215[107] = v68;
  { u64 id_ = name2id("d10060"); v215[108] = (u32)(id_ >> 32); v69 = (u32)id_; }
  v215[109] = v69;
  { u64 id_ = name2id("d10061"); v215[110] = (u32)(id_ >> 32); v70 = (u32)id_; }
  v215[111] = v70;
  { u64 id_ = name2id("d10070"); v215[112] = (u32)(id_ >> 32); v71 = (u32)id_; }
  v215[113] = v71;
  { u64 id_ = name2id("d10080"); v215[114] = (u32)(id_ >> 32); v72 = (u32)id_; }
  v215[115] = v72;
  { u64 id_ = name2id("d10090"); v215[116] = (u32)(id_ >> 32); v73 = (u32)id_; }
  v215[117] = v73;
  { u64 id_ = name2id("d10100"); v74 = (u32)(id_ >> 32); v75 = (u32)id_; }
  v215[119] = v75;
  v76 = P(v212);
  v77 = P((s32*)(gc<u8>(0x8026A3B4)));
  v215[118] = v74;
  v78 = 29;
  do
  {
    v79 = mem<s32>(v77 + (1));
    v77 += 2;
    v80 = mem<s32>(v77);
    mem<u32>(v76 + (1)) = P(v79);
    v76 += 2;
    mem<u32>(v76) = P(v80);
    --v78;
  }
  while ( v78 );
  v81 = mem<s32>(v77 + (1));
  v82 = P(v211);
  v83 = P((s32*)(gc<u8>(0x8026A4A0)));
  mem<u32>(v76 + (1)) = P(v81);
  v84 = 30;
  do
  {
    v85 = mem<s32>(v83 + (1));
    v83 += 2;
    v86 = mem<s32>(v83);
    mem<u32>(v82 + (1)) = P(v85);
    v82 += 2;
    mem<u32>(v82) = P(v86);
    --v84;
  }
  while ( v84 );
  v87 = t->at<u32>(32);
  v216 = (s32)t->at<f32>(44);
  v89 = v87 != 0;
  v88 = ((s32)t->at<f32>(44));
  if ( v89 )
  {
    v118 = t->at<u8>(50);
    if ( v118 )
    {
      v119 = 1;
      v120 = 10;
    }
    else
    {
      v119 = 0;
      v120 = 9;
    }
    if ( v118 )
      v121 = t->at<s16>(40) - 3;
    else
      v121 = t->at<s16>(40) - 4;
    if ( v121 < 1 )
      v121 += 57;
    v122 = v119;
    v123 = P((f32*)&v213[20 * v119 + 4]);
    v124 = P((f32*)&v213[20 * v119 + 204]);
    v125 = v120 - v119;
    if ( v119 < v120 )
    {
      do
      {
        v126 = t->at<u32>(32);
        if ( t->at<u8>(50) )
        {
          v222 = v88 ^ 0x80000000;
          v145 = P((f32*)&v213[20 * v122 - 16]);
          v146 = mem<f32>(v123);
          v148 = (f32)(mem<f32>(v145) - mem<f32>(v123));
          v220 = v88 ^ 0x80000000;
          v218 = v88 ^ 0x80000000;
          v149 = mem<f32>(v123 + (1));
          v150 = mem<f32>(v145 + (1));
          v151 = (f32)((f32)v148 / (f32)((f64)(s32)(v88)));
          v216 = v88 ^ 0x80000000;
          v152 = mem<f32>(v123 + (2));
          v153 = (f32)((f32)v150 - (f32)v149);
          v154 = mem<f32>(v123 + (3));
          v155 = mem<f32>(v145 + (3));
          v156 = (f32)(mem<f32>(v145 + (2)) - (f32)v152);
          v223 = (v88 - v126) ^ 0x80000000;
          v157 = (f32)((f32)v153 / (f32)((f64)(s32)(v88)));
          v221 = ((v88 - v126) ^ 0x80000000);
          v219 = ((v88 - v126) ^ 0x80000000);
          v158 = (f32)((f64)(s32)((((v88 - v126) ^ 0x80000000)) ^ 0x80000000));
          v159 = v219;
          v160 = (f32)((f64)(s32)(v88));
          v217 = ((v88 - v126) ^ 0x80000000);
          v161 = (f32)((f32)v156 / (f32)((f64)(s32)(v88)));
          v162 = v217;
          mem<f32>(v124 - (5)) = (f32)((f32)((f64)(s32)((v88 - v126))) * (f32)v151) + (f32)v146;
          mem<f32>(v124 - (4)) = (f32)((f32)v158 * (f32)v157) + (f32)v149;
          mem<f32>(v124 - (3)) = (f32)((f32)((f32)v159 - (f32)v147) * (f32)v161) + (f32)v152;
          mem<f32>(v124 - (2)) = (f32)((f32)((f32)v162 - (f32)v147) * (f32)((f32)((f32)v155 - (f32)v154) / (f32)v160)) + (f32)v154;
          mem<u32>((u32)(v124) - 4 * (1)) = v121;
        }
        else
        {
          v218 = v88 ^ 0x80000000;
          v127 = P((f32*)&v213[20 * v122 + 24]);
          v128 = mem<f32>(v123);
          v130 = (f32)(mem<f32>(v127) - mem<f32>(v123));
          v216 = v88 ^ 0x80000000;
          v221 = v88 ^ 0x80000000;
          v131 = mem<f32>(v123 + (1));
          v132 = mem<f32>(v127 + (1));
          v133 = (f32)((f32)v130 / (f32)((f64)(s32)(v88)));
          v223 = v88 ^ 0x80000000;
          v134 = mem<f32>(v123 + (2));
          v135 = (f32)((f32)v132 - (f32)v131);
          v136 = mem<f32>(v123 + (3));
          v137 = mem<f32>(v127 + (3));
          v138 = (f32)(mem<f32>(v127 + (2)) - (f32)v134);
          v219 = (v88 - v126) ^ 0x80000000;
          v139 = (f32)((f32)v135 / (f32)((f64)(s32)(v88)));
          v217 = ((v88 - v126) ^ 0x80000000);
          v220 = ((v88 - v126) ^ 0x80000000);
          v140 = (f32)((f64)(s32)((((v88 - v126) ^ 0x80000000)) ^ 0x80000000));
          v141 = v220;
          v142 = (f32)((f64)(s32)(v88));
          v222 = ((v88 - v126) ^ 0x80000000);
          v143 = (f32)((f32)v138 / (f32)((f64)(s32)(v88)));
          v144 = v222;
          mem<f32>(v124) = (f32)((f32)((f64)(s32)((v88 - v126))) * (f32)v133) + (f32)v128;
          mem<f32>(v124 + (1)) = (f32)((f32)v140 * (f32)v139) + (f32)v131;
          mem<f32>(v124 + (2)) = (f32)((f32)((f32)v141 - (f32)v129) * (f32)v143) + (f32)v134;
          mem<f32>(v124 + (3)) = (f32)((f32)((f32)v144 - (f32)v129) * (f32)((f32)((f32)v137 - (f32)v136) / (f32)v142)) + (f32)v136;
          mem<u32>(reinterpret_cast<u8*>(v124) + 16) = P(v121);
        }
        if ( ++v121 > 57 )
          v121 -= 57;
        v123 += 5;
        v124 += 5;
        ++v122;
        --v125;
      }
      while ( v125 );
    }
    v163 = P((f32*)&G<u8>(0x805614C0));
    v164 = 0.0f;
    v165 = 1.0f;
    v166 = 2.0f;
    v167 = P(v208);
    v168 = P(&v209);
    v169 = 0;
    do
    {
      if ( t->at<u8>(50) )
        v170 = mem<s32>(v168);
      else
        v170 = mem<s32>(v167);
      v171 = P(&v213[20 * v170 + 204]);
      v172 = at<u32>(v171, 16);
      v173 = mem<s16>(gc<u8>(0x80316C84) + 2 * (v172 - 1));
      v174 = (s64)mem<s16>(gc<u8>(0x80316C84) + 2 * (v172 - 1)) << 27;
      if ( (mem<s32>(gc<u8>(0x804A2060) + 4 * ((u32)((u64)(v174) >> 32) + 739 + (v173 < 0 && (v173 & 0x1F) != 0))) & (1 << (rol32(v174 - ((u32)v173 >> 31), 5) + (v173 < 0)))) != 0 )
      {
        v175 = P(&v215[2 * v172]);
        v176 = set_hidword(v176, P(mem<u32>(v175)));
        v177 = mem<u32>(v175 + (1));
      }
      else
      {
        v176 = name2id("dff");
      }
      v178 = mem<f32>(v171);
      v176 = set_lodword(v176, P(v177));
      v179 = at<f32>(v171, 4);
      mem<f32>(v163) = mem<f32>(v171);
      v180 = at<f32>(v171, 8);
      mem<f32>(v163 + (1)) = v179;
      v181 = at<f32>(v171, 12);
      mem<f32>(v163 + (4)) = v164;
      mem<f32>(v163 + (5)) = v164;
      mem<f32>(v163 + (6)) = v180;
      mem<f32>(v163 + (7)) = v179;
      mem<f32>(v163 + (10)) = v165;
      mem<f32>(v163 + (11)) = v164;
      mem<f32>(v163 + (12)) = v178;
      mem<f32>(v163 + (13)) = v181;
      mem<f32>(v163 + (16)) = v164;
      mem<f32>(v163 + (17)) = v165;
      mem<f32>(v163 + (18)) = v180;
      mem<f32>(v163 + (19)) = v181;
      mem<f32>(v163 + (22)) = v165;
      mem<f32>(v163 + (23)) = v165;
      mem<f32>(v163 + (20)) = v164;
      mem<f32>(v163 + (14)) = v164;
      mem<f32>(v163 + (8)) = v164;
      mem<f32>(v163 + (2)) = v164;
      mem<f32>(v163 + (9)) = NAN;
      mem<f32>(v163 + (3)) = NAN;
      mem<f32>(v163 + (21)) = NAN;
      mem<f32>(v163 + (15)) = NAN;
      disp_free_sprite(P((u8*)v163), 1, v176, 18, 5);
      v182 = (s32)(f32)(at<f32>(v171, 4) - (f32)v166);
      v183 = (s32)(f32)((f32)v166 + at<f32>(v171, 8));
      v184 = (s32)(f32)((f32)v166 + at<f32>(v171, 12));
      v223 = (s32)(f32)(mem<f32>(v171) - (f32)v166);
      v222 = v182;
      v221 = v183;
      v220 = v184;
      disp_panel((s16)(v223), v182, v183, v184, 0x969696FF, 18, 5);
      ++v169;
      ++v168;
      v163 += 24;
      ++v167;
    }
    while ( v169 < 8 );
  }
  else
  {
    v90 = 0.0f;
    v91 = P(v210);
    v92 = 1.0f;
    v93 = P((f32*)&G<u8>(0x80561520));
    v94 = 2.0f;
    for ( i = 1; i < 8; ++i )
    {
      v96 = mem<u32>(v91 - (1));
      v97 = t->at<s16>(40) + v96 - 4;
      if ( v97 < 1 )
        v97 += 57;
      if ( v97 > 57 )
        v97 -= 57;
      v98 = mem<s16>(gc<u8>(0x80316C84) + 2 * (v97 - 1));
      v99 = (s64)mem<s16>(gc<u8>(0x80316C84) + 2 * (v97 - 1)) << 27;
      v100 = (~((v96 - 4) | (4 - v96)) >> 31) + 6;
      if ( (mem<s32>(gc<u8>(0x804A2060) + 4 * ((u32)((u64)(v99) >> 32) + 739 + (v98 < 0 && (v98 & 0x1F) != 0))) & (1 << (rol32(v99 - ((u32)v98 >> 31), 5) + (v98 < 0)))) != 0 )
      {
        v101 = P(&v215[2 * v97]);
        v102 = set_hidword(v102, P(mem<u32>(v101)));
        v103 = mem<u32>(v101 + (1));
      }
      else
      {
        v102 = name2id("dff");
      }
      v102 = set_lodword(v102, P(v103));
      v104 = 20 * mem<u32>(v91 - (1));
      v105 = mem<f32>(&v213[v104 + 4]);
      mem<f32>(v93) = mem<f32>(&v213[v104 + 4]);
      v106 = mem<f32>(&v213[v104 + 8]);
      v107 = mem<f32>(&v213[v104 + 12]);
      mem<f32>(v93 + (1)) = mem<f32>(&v213[v104 + 8]);
      v108 = mem<f32>(&v213[v104 + 16]);
      mem<f32>(v93 + (4)) = v90;
      mem<f32>(v93 + (5)) = v90;
      mem<f32>(v93 + (6)) = v107;
      mem<f32>(v93 + (7)) = v106;
      mem<f32>(v93 + (10)) = v92;
      mem<f32>(v93 + (11)) = v90;
      mem<f32>(v93 + (12)) = v105;
      mem<f32>(v93 + (13)) = v108;
      mem<f32>(v93 + (16)) = v90;
      mem<f32>(v93 + (17)) = v92;
      mem<f32>(v93 + (18)) = v107;
      mem<f32>(v93 + (19)) = v108;
      mem<f32>(v93 + (22)) = v92;
      mem<f32>(v93 + (23)) = v92;
      mem<f32>(v93 + (20)) = v90;
      mem<f32>(v93 + (14)) = v90;
      mem<f32>(v93 + (8)) = v90;
      mem<f32>(v93 + (2)) = v90;
      mem<f32>(v93 + (9)) = NAN;
      mem<f32>(v93 + (3)) = NAN;
      mem<f32>(v93 + (21)) = NAN;
      mem<f32>(v93 + (15)) = NAN;
      disp_free_sprite(P((u8*)v93), 1, v102, 18, v100);
      v109 = mem<u32>(v91 - (1));
      if ( v109 != 4 )
      {
        v110 = P((f32*)&v213[20 * v109 + 4]);
        v111 = (s32)(f32)(mem<f32>(v110 + (1)) - 2.0f);
        v112 = (s32)(f32)(2.0f + mem<f32>(v110 + (2)));
        v113 = (s32)(f32)(2.0f + mem<f32>(v110 + (3)));
        v216 = (s32)(f32)(mem<f32>(v110) - 2.0f);
        v217 = v111;
        v218 = v112;
        v219 = v113;
        disp_panel((s16)(v216), v111, v112, v113, 0x969696FF, 18, v100);
      }
      v114 = P((f32*)&v213[20 * mem<u32>(v91 - (1)) + 4]);
      v115 = (s32)(f32)(mem<f32>(v114 + (1)) - (f32)v94);
      v116 = (s32)(f32)((f32)v94 + mem<f32>(v114 + (2)));
      v117 = (s32)(f32)((f32)v94 + mem<f32>(v114 + (3)));
      v219 = (s32)(f32)(mem<f32>(v114) - (f32)v94);
      v218 = v115;
      v217 = v116;
      v216 = v117;
      disp_panel((s16)(v219), v115, v116, v117, 0xFF00FFu, 18, v100);
      v93 += 24;
      ++v91;
    }
  }
  disp_sprite(0, 273, 815, 0xFFFFFFFF, 18, -1, nullptr);
  v185 = name2id("heya");
  disp_mes(259, 294, v185, 60, 0, 255, 4);
  v186 = 0;
  v187 = t->at<s16>(40) / 10;
  v188 = t->at<s16>(40) % 10;
  if ( g_language == 2 )
    v186 = 13;
  if ( v187 > 0 )
  {
    str__FPce = P((char*)make_str("%3d", v187));
    print_number_font(v186 + 252, 294, P(str__FPce), 0, 4);
  }
  v190 = P((char*)make_str("%3d", v188));
  print_number_font(v186 + 264, 294, P(v190), 0, 4);
  v191 = t->at<s16>(40);
  v192 = mem<s16>(gc<u8>(0x80316C84) + 2 * (v191 - 1));
  v193 = (s64)mem<s16>(gc<u8>(0x80316C84) + 2 * (v191 - 1)) << 27;
  if ( (mem<s32>(gc<u8>(0x804A2060) + 4 * ((u32)((u64)(v193) >> 32) + 739 + (v192 < 0 && (v192 & 0x1F) != 0))) & (1 << (rol32(v193 - ((u32)v192 >> 31), 5) + (v192 < 0)))) != 0 )
  {
    v194 = name2id("heya");
    disp_mes(354, 294, v194, v212[v191], 0, 255, 4);
    v195 = name2id("heya");
    disp_mes(247, 327, v195, v211[t->at<s16>(40)], 0, 255, 4);
    v196 = mem<s32>(gc<u8>(0x80316AD4) + 4 * (t->at<s16>(40) - 1));
    v197 = v196 / 3600;
    v198 = v196 % 3600 / 60;
    disp_sprite(178, 337, 571, 0xFFFFFFFF, 18, 4, nullptr);
    if ( v198 < 10 )
      sw_disp_spkazu_demoview(0, 192, 337, 1, -100);
    sw_disp_spkazu_demoview(P(v197), 146, 337, 2, -100);
    sw_disp_spkazu_demoview(P(v198), 192, 337, 2, -100);
  }
  else
  {
    disp_dic(354, 294, 10, 95, 0, 255, 4);
    disp_dic(247, 327, 10, 95, 0, 255, 4);
  }
  v199 = t->at<u8>(48);
  v200 = 770;
  if ( !v199 )
    v200 = 762;
  v201 = 771;
  if ( v199 == 1 )
    v201 = 763;
  v202 = 776;
  if ( v199 == 2 )
    v202 = 768;
  v203 = 777;
  if ( v199 == 3 )
    v203 = 769;
  disp_sprite(56, 286, v200, 0xFFFFFFFF, 18, 5, nullptr);
  disp_sprite(102, 286, v201, 0xFFFFFFFF, 18, 5, nullptr);
  disp_sprite(147, 286, v202, 0xFFFFFFFF, 18, 5, nullptr);
  disp_sprite(192, 286, v203, 0xFFFFFFFF, 18, 5, nullptr);
  return;
}

// 800C73E4 demoview__FP7task_st
void demoview(task_st* t) {
    alignas(8) u8 frame_[144] = {};  // original stack layout
    s32& v31 = *reinterpret_cast<s32*>(frame_ + 132);
    u32* v1 = nullptr;
    char* v3 = nullptr;
    s32 result = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s64 v10 = 0;
    s32 v11 = 0;
    s8 v12 = 0;
    s8 v13 = 0;
    s32 v14 = 0;
    s8 v15 = 0;
    char v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s16 v19 = 0;
    s32 v20 = 0;
    s16 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    u64 v24 = 0;
    u64 v25 = 0;
    s32 v26 = 0;
    u64 v27 = 0;
    u64 v28 = 0;
  mem<u16>(reinterpret_cast<u8*>(v1) + 4) = P(mem<u16>(reinterpret_cast<u8*>(v3) + 4));
  v7 = (s8)t->at<u8>(24);
  if ( v7 == 4 )
  {
    if ( t->at<s32>(16) > 0 )
    {
      if ( g_stage == 2 )
      {
        if ( g_area == 24 )
        {
          make_arc_tbl(0, 1, P(mem<u32>(gc<u8>(0x803151A8) + 4 * (g_language + 12))));
        }
        else if ( g_area == 23 )
        {
          make_arc_tbl(0, 1, P(mem<u32>(gc<u8>(0x803151A8) + 4 * (g_language))));
        }
      }
      make_arc_tbl(1, 99, nullptr);
      g_word21CE = 2;
      load_arc(0);
      reset_toon_texture();
      ++t->at<u8>(24);
    }
  }
  else if ( v7 >= 4 )
  {
    if ( v7 == 100 )
    {
      if ( !check_fade() )
        t->at<u8>(24) = 2;
      goto LABEL_103;
    }
    if ( v7 < 100 )
    {
      if ( v7 == 6 )
      {
        disp_demoview(P(t));
        disp_sprite(0, 0, 824, 0xFFFFFFFF, 18, -1, nullptr);
        result = check_fade();
        if ( !result )
        {
          g_gameMode = 7;
          g_gameMode2 = -1;
          mem<u32>(t->at<u32>(12) + 16) = 1;
          return kill_task(P(t));
        }
      }
      else if ( v7 < 6 )
      {
        result = arc_sync(0);
        if ( !result )
        {
          result = (s32)Stream_Start(65);
          t->at<u8>(24) = 0;
        }
      }
    }
  }
  else if ( v7 == 1 )
  {
    result = arc_sync(0);
    if ( !result )
    {
      set_fade_in();
      t->at<u8>(24) = 100;
    }
  }
  else
  {
    if ( v7 < 1 )
    {
      if ( v7 >= 0 )
      {
        make_arc_tbl(0, g_word21CE, "data/subwin/video.arc");
        make_arc_tbl(1, 99, nullptr);
        load_arc(0);
        ++t->at<u8>(24);
      }
      return;
    }
    if ( v7 < 3 )
    {
      if ( !t->at<u32>(32) )
      {
        if ( (g_pad[0].trig & 0x100) != 0 )
        {
          v8 = (s8)t->at<u8>(48);
          if ( v8 == 2 )
          {
            v31 = (s32)t->at<f32>(44);
            t->at<u32>(32) = P(v31);
            t->at<u8>(50) = 0;
            t->at<u16>(52) = 602;
          }
          else if ( v8 >= 2 )
          {
            if ( v8 < 4 )
            {
              v31 = (s32)t->at<f32>(44);
              t->at<u32>(32) = P(v31);
              t->at<u8>(50) = 1;
              t->at<u16>(52) = 602;
            }
          }
          else if ( t->at<u8>(48) )
          {
            if ( v8 >= 0 )
            {
              v9 = mem<s16>(gc<u8>(0x80316C84) + 2 * (t->at<s16>(40) - 1));
              v10 = (s64)mem<s16>(gc<u8>(0x80316C84) + 2 * (t->at<s16>(40) - 1)) << 27;
              if ( (mem<s32>(gc<u8>(0x804A2060) + 4 * ((u32)((u64)(v10) >> 32) + 739 + (v9 < 0 && (v9 & 0x1F) != 0))) & (1 << (rol32(v10 - ((u32)v9 >> 31), 5) + (v9 < 0)))) != 0 )
              {
                set_fade_out();
                ++t->at<u8>(24);
                t->at<u16>(52) = 1;
              }
              else
              {
                t->at<u16>(52) = 3;
              }
            }
          }
          else
          {
            set_fade_out();
            t->at<u8>(24) = 6;
            t->at<u16>(52) = 1;
          }
        }
        else if ( (g_pad[0].repeat & 0x40) != 0 )
        {
          if ( !t->at<u8>(51) )
          {
            v31 = (s32)t->at<f32>(44);
            t->at<u32>(32) = P(v31);
            t->at<u8>(50) = 0;
            t->at<u16>(52) = 602;
          }
        }
        else if ( (g_pad[0].repeat & 0x20) != 0 && !t->at<u8>(51) )
        {
          v31 = (s32)t->at<f32>(44);
          t->at<u32>(32) = P(v31);
          t->at<u8>(50) = 1;
          t->at<u16>(52) = 602;
        }
      }
      if ( (g_pad[0].trig & 0x200) != 0 )
      {
        set_fade_out();
        t->at<u8>(24) = 6;
        t->at<u16>(52) = 2;
      }
      if ( !t->at<u8>(51) )
      {
        if ( (g_pad[0].held & 0x100) != 0 && (s8)t->at<u8>(48) > 1 )
        {
          v11 = t->at<u32>(36) + 1;
          t->at<u32>(36) = P(v11);
          if ( v11 > 30 )
          {
            if ( t->at<u8>(50) == 1 )
            {
              t->at<u8>(51) = 9;
              v12 = t->at<u8>(51);
              if ( v12 < 1 )
                t->at<u8>(51) = P(v12 + 57);
            }
            else
            {
              t->at<u8>(51) = 9;
              v13 = t->at<u8>(51);
              if ( v13 > 57 )
                t->at<u8>(51) = P(v13 - 57);
            }
            t->at<u32>(36) = 0;
            v14 = (s8)t->at<u8>(48);
            if ( v14 == 3 )
            {
              t->at<u8>(50) = 1;
            }
            else if ( v14 == 2 )
            {
              t->at<u8>(50) = 0;
            }
          }
        }
        else if ( (g_pad[0].repeat & 2) != 0 )
        {
          v15 = t->at<u8>(48) + 1;
          t->at<u8>(48) = P(v15);
          if ( v15 > 3 )
            t->at<u8>(48) = 3;
          t->at<u16>(52) = 0;
        }
        else if ( (g_pad[0].repeat & 1) != 0 )
        {
          v16 = t->at<u8>(48) - 1;
          t->at<u8>(48) = P(v16);
          if ( v16 < 0 )
            t->at<u8>(48) = 0;
          t->at<u16>(52) = 0;
        }
        else
        {
          t->at<u32>(36) = 0;
        }
      }
      if ( !t->at<u8>(28) )
      {
        v17 = t->at<u32>(32);
        if ( v17 > 0 )
          t->at<u32>(32) = P(v17 - 1);
        if ( !t->at<u32>(32) )
        {
          v18 = t->at<u8>(50);
          if ( v18 == 1 )
          {
            v19 = t->at<u16>(40) + 1;
            t->at<u16>(40) = P(v19);
            if ( v19 > 57 )
              t->at<u16>(40) = 1;
            if ( t->at<u8>(51) )
            {
              t->at<f32>(44) = 5.0f;
              v31 = (s32)t->at<f32>(44);
              t->at<u32>(32) = P(v31);
              v20 = t->at<u8>(51) - 1;
              t->at<u8>(51) = P(v20);
              if ( !v20 )
                t->at<f32>(44) = 15.0f;
              t->at<u16>(52) = 602;
            }
            else
            {
              t->at<u8>(50) = -1;
            }
          }
          else if ( !(u8)v18 )
          {
            v21 = t->at<u16>(40) - 1;
            t->at<u16>(40) = P(v21);
            if ( v21 < 1 )
              t->at<u16>(40) = 57;
            if ( t->at<u8>(51) )
            {
              t->at<f32>(44) = 5.0f;
              v31 = (s32)t->at<f32>(44);
              t->at<u32>(32) = P(v31);
              v22 = t->at<u8>(51) - 1;
              t->at<u8>(51) = P(v22);
              if ( !v22 )
                t->at<f32>(44) = 15.0f;
              t->at<u16>(52) = 602;
            }
            else
            {
              t->at<u8>(50) = -1;
            }
          }
        }
      }
      v23 = t->at<s16>(52);
      if ( v23 != -1 )
      {
        Se_On(0, v23, 0);
        t->at<u16>(52) = -1;
      }
LABEL_103:
      v27 = name2id("heya");
      disp_mes(37, 9, v27, 18, 0, 255, 6);
      v28 = name2id("heya");
      disp_mes(579, 9, v28, 19, 0, 255, 6);
      disp_demoview(P(t));
      return disp_sprite(0, 0, 824, 0xFFFFFFFF, 18, -1, nullptr);
    }
    v24 = name2id("heya");
    disp_mes(37, 9, v24, 18, 0, 255, 6);
    v25 = name2id("heya");
    disp_mes(579, 9, v25, 19, 0, 255, 6);
    disp_demoview(P(t));
    disp_sprite(0, 0, 824, 0xFFFFFFFF, 18, -1, nullptr);
    result = check_fade();
    if ( !result )
    {
      g_gameMode = 4;
      v26 = mem<s16>((gc<u8>(0x8026A03C) + 16) + (2 * t->at<s16>(40) + 2));
      g_gameMode2 = v26;
      if ( v26 == 16 )
      {
        mem<u8>(gc<u8>(0x802AF0EC) + 1 * (0)) = 1;
        mem<u8>(gc<u8>(0x802AF0ED)) = 1;
        mem<u8>(gc<u8>(0x802AF0F0)) = 1;
        mem<u8>(gc<u8>(0x802AF0F1)) = 1;
        mem<u8>(gc<u8>(0x802AF102)) = 1;
        mem<u8>(gc<u8>(0x802AF103)) = 1;
      }
      t->child_done = -1;
      make_demo(P(t));
      ++t->at<u8>(24);
    }
  }
  return;
}

// 800C7CE4 heya_status_init__Fv
s32 heya_status_init() {
    alignas(8) u8 frame_[112] = {};  // original stack layout
    char& saved_lr = *reinterpret_cast<char*>(frame_ + 4);
    char& v29 = *reinterpret_cast<char*>(frame_ + 8);
    char* p_saved_lr = nullptr;
    s32* v1 = nullptr;
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32* v6 = nullptr;
    s32 v7 = 0;
    s32 v8 = 0;
    char v9 = 0;
    char v10 = 0;
    char v11 = 0;
    char v12 = 0;
    char v13 = 0;
    s32 v14 = 0;
    char v15 = 0;
    char v16 = 0;
    s32 v17 = 0;
    char* v18 = nullptr;
    s32 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    s32 v25 = 0;
    s32 v26 = 0;
    s32 result = 0;

  p_saved_lr = P(&saved_lr);
  v1 = P((s32*)(gc<u8>(0x80269EC4)));
  v2 = 11;
  do
  {
    v3 = mem<s32>(v1 + (1));
    v1 += 2;
    v4 = mem<s32>(v1);
    mem<u32>(reinterpret_cast<u8*>(p_saved_lr) + 4) = P(v3);
    p_saved_lr += 8;
    mem<u32>(p_saved_lr) = v4;
    --v2;
  }
  while ( v2 );
  mem<u32>(reinterpret_cast<u8*>(p_saved_lr) + 4) = P(mem<s32>(v1 + (1)));
  gc_memset(P((s32)&G<u8>(0x804A29B8)), 0, 732);
  v5 = 25;
  do
    --v5;
  while ( v5 );
  v6 = P(&g_frameCount);
  v7 = 0;
  v8 = 2;
  do
  {
    mem<u8>(reinterpret_cast<u8*>(v6) + 2395) = P(v7);
    mem<u8>(reinterpret_cast<u8*>(v6) + 2396) = P(v7 + 1);
    v9 = v7 + 7;
    mem<u8>(reinterpret_cast<u8*>(v6) + 2397) = P(v7 + 2);
    v10 = v7 + 8;
    mem<u8>(reinterpret_cast<u8*>(v6) + 2398) = P(v7 + 3);
    v11 = v7 + 9;
    mem<u8>(reinterpret_cast<u8*>(v6) + 2399) = P(v7 + 4);
    v12 = v7 + 10;
    mem<u8>(reinterpret_cast<u8*>(v6) + 2400) = P(v7 + 5);
    v13 = v7 + 11;
    v14 = v7 + 6;
    mem<u8>(reinterpret_cast<u8*>(v6) + 2401) = P(v14);
    mem<u8>(reinterpret_cast<u8*>(v6) + 2402) = P(v9);
    v15 = v14 + 7;
    mem<u8>(reinterpret_cast<u8*>(v6) + 2403) = P(v10);
    v16 = v14 + 8;
    v14 += 6;
    mem<u8>(reinterpret_cast<u8*>(v6) + 2404) = P(v11);
    mem<u8>(reinterpret_cast<u8*>(v6) + 2405) = P(v12);
    mem<u8>(reinterpret_cast<u8*>(v6) + 2406) = P(v13);
    mem<u8>(reinterpret_cast<u8*>(v6) + 2407) = P(v14);
    mem<u8>(reinterpret_cast<u8*>(v6) + 2408) = P(v15);
    mem<u8>(reinterpret_cast<u8*>(v6) + 2409) = P(v16);
    mem<u8>(reinterpret_cast<u8*>(v6) + 2410) = P(v14 + 3);
    mem<u8>(reinterpret_cast<u8*>(v6) + 2411) = P(v14 + 4);
    mem<u8>(reinterpret_cast<u8*>(v6) + 2412) = P(v14 + 5);
    v7 = v14 + 6;
    v6 = P((s32*)((char*)v6 + 18));
    --v8;
  }
  while ( v8 );
  v17 = 0;
  v18 = P(&v29);
  do
  {
    flag_on(mem<u32>(v18));
    ++v17;
    v18 += 4;
  }
  while ( v17 < 23 );
  v19 = 0;
  v20 = 2;
  do
  {
    v21 = (s16)(v19 + 300);
    v22 = (s16)(v19 + 301);
    v23 = (s16)(v19 + 302);
    mem<s32>(gc<u8>(0x804A2060) + 4 * (v21 / 32 + 739)) |= 1 << (rol32((v21 << 27) - ((u32)v21 >> 31), 5) + (v21 < 0));
    v24 = (s16)(v19 + 303);
    v25 = (s16)(v19 + 304);
    mem<s32>(gc<u8>(0x804A2060) + 4 * (v22 / 32 + 739)) |= 1 << (rol32((v22 << 27) - ((u32)v22 >> 31), 5) + (v22 < 0));
    mem<s32>(gc<u8>(0x804A2060) + 4 * (v23 / 32 + 739)) |= 1 << (rol32((v23 << 27) - ((u32)v23 >> 31), 5) + (v23 < 0));
    mem<s32>(gc<u8>(0x804A2060) + 4 * (v24 / 32 + 739)) |= 1 << (rol32((v24 << 27) - ((u32)v24 >> 31), 5) + (v24 < 0));
    mem<s32>(gc<u8>(0x804A2060) + 4 * (v25 / 32 + 739)) |= 1 << (rol32((v25 << 27) - ((u32)v25 >> 31), 5) + (v25 < 0));
    v26 = (s16)(v19 + 305);
    v19 += 6;
    mem<s32>(gc<u8>(0x804A2060) + 4 * (v26 / 32 + 739)) |= 1 << (rol32((v26 << 27) - ((u32)v26 >> 31), 5) + (v26 < 0));
    --v20;
  }
  while ( v20 );
  mem<s32>(gc<u8>(0x804A2BEC) + 4 * (0)) |= 0x100000u;
  result = G<s32>(0x804A2BF0) | 0x40000;
  mem<s32>(gc<u8>(0x804A2BEC) + 4 * (0)) |= 0x403u;
  G<s32>(0x804A2C04) |= 0x100u;
  G<s32>(0x804A2BF0) |= 0x40000u;
  G<s32>(0x804A2BF8) |= 0x20u;
  return result;
}

// 800C803C make_demoview__FP7task_st
void make_demoview(task_st* t) {
    u8* result = nullptr;
    f64 v2 = 0;

  result = P((u8*)make_task(demoview, P(t), 0x24200000u));
  mem<u8>(result + 48) = 1;
  v2 = 15.0f;
  mem<u16>(result + 40) = 1;
  mem<u16>(result + 49) = 255;
  mem<u8>(result + 51) = 0;
  mem<f32>(result + 44) = v2;
  mem<u32>(result + 32) = 0;
  mem<u32>(result + 36) = 0;
  mem<u8>(result + 28) = 0;
  mem<u8>(result + 24) = 0;
  mem<u8>(result + 25) = 0;
  mem<u16>(result + 52) = -1;
  return;
}
