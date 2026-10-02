// btl_cockpit.o: draft translation, see work/tools/dec2cpp.py.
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

// 800F7834 battle_cockpit__FP7task_st
void battle_cockpit(task_st* t) {
    u8* v1 = nullptr;
    s32 v2 = 0;
    s32 result = 0;

  v1 = P(&t->at<u8>(24));
  if ( (mem<u32>(G<s32>(0x805ABDF8) + 1921536) & 1) != 0 )
  {
    disp_data(P(v1));
    disp_xorder(P(v1));
  }
  if ( (mem<u32>(G<s32>(0x805ABDF8) + 1921536) & 0x10) != 0 )
    disp_back_up_player_disp();
  if ( (mem<u32>(G<s32>(0x805ABDF8) + 1921536) & 2) != 0 )
    disp_navi(P(v1));
  v2 = mem<u32>(G<s32>(0x805ABDF8) + 1921536);
  if ( (v2 & 4) != 0 && (v2 & 0x20) == 0 )
    disp_fs(P(v1));
  if ( (mem<u32>(G<s32>(0x805ABDF8) + 1921536) & 8) != 0 )
    disp_fs_navi(P(v1));
  result = G<s32>(0x805ABDF8) + 1900544;
  at<u32>(v1, 16) = P(mem<u32>(G<s32>(0x805ABDF8) + 1921536));
  return;
}

// 800F7904 disp_fs_navi__FP19BATTLE_COCKPIT_WORK
s32 disp_fs_navi(u8* a1) {
    alignas(8) u8 frame_[1080] = {};  // original stack layout
    f32& v24 = *reinterpret_cast<f32*>(frame_ + 16);
    f32& v25 = *reinterpret_cast<f32*>(frame_ + 20);
    s32& v26 = *reinterpret_cast<s32*>(frame_ + 24);
    s32& v27 = *reinterpret_cast<s32*>(frame_ + 28);
    s32& v28 = *reinterpret_cast<s32*>(frame_ + 32);
    char (&v29)[260] = *reinterpret_cast<char (*)[260]>(frame_ + 36);
    f64& v30 = *reinterpret_cast<f64*>(frame_ + 296);
    s32& v32 = *reinterpret_cast<s32*>(frame_ + 308);
    f64& v33 = *reinterpret_cast<f64*>(frame_ + 312);
    s32& v35 = *reinterpret_cast<s32*>(frame_ + 324);
    s32 v1 = 0;
    s32 v2 = 0;
    s32 v3 = 0;
    u32 v4 = 0;
    s32 v5 = 0;
    s16 v6 = 0;
    s32 v7 = 0;
    u16* v8 = nullptr;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    char* v14 = nullptr;
    u32 v15 = 0;
    s16 v16 = 0;
    char* v17 = nullptr;
    u32 v18 = 0;
    s16 v19 = 0;
    char* v20 = nullptr;
    s32 v21 = 0;
    s16 v22 = 0;
    s32 result = 0;

  v1 = mem<u32>(G<s32>(0x805ABDF8) + 1921628);
  if ( v1 != 2 )
  {
    if ( v1 < 2 )
    {
      if ( v1 )
      {
        if ( v1 >= 0 )
        {
          if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
            disp_sprite(441, 72, 243, 0xFFFFFFFF, 18, 4, nullptr);
          if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
            disp_sprite(408, 45, 236, 0xFFFFFFFF, 18, 5, nullptr);
          if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
            disp_sprite(233, 25, 235, 0xFFFFFFFF, 18, 5, nullptr);
          v7 = 0;
          v8 = P((gc<u8>(0x805AB878)));
          do
          {
            if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
              disp_dic2(mem<u16>(v8) + 12, mem<u16>(v8 + (1)), 11, 50, 0, 255, 3, 16, 16);
            ++v7;
            v8 += 2;
          }
          while ( v7 < 2 );
          v9 = 0;
          v10 = 0;
          while ( v9 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 1937804)) )
          {
            v11 = mem<u32>(G<s32>(0x805ABDF8) + v10 + 1937808);
            if ( mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 17) != v11 )
            {
              v12 = G<s32>(0x805ABDF8) + 43896 * (v11 + 3);
              if ( !mem<u32>(v12 + 336) )
              {
                if ( b_get2d_adr( (f32)(mem<f32>(v12 + 72) + mem<f32>(v12 + 84)), (f32)(mem<f32>(v12 + 76) + mem<f32>(v12 + 88)), (f32)(mem<f32>(v12 + 80) + mem<f32>(v12 + 92)), P(&v25), P(&v24)) )
                {
                  v13 = mem<u32>(G<s32>(0x805ABDF8) + 614600);
                  v30 = (mem<s16>(gc<u8>(0x802B8E6C)) / 2) ^ 0x80000000;
                  v33 = (mem<s16>(gc<u8>(0x802B8E6E)) / 2) ^ 0x80000000;
                  v32 = (s32)(f32)(v25 - (f32)((f64)(s32)(((u32)(s64)(v30)) ^ 0x80000000)));
                  v35 = (s32)(f32)(v24 - (f32)((f64)(s32)(((u32)(s64)(v33)) ^ 0x80000000)));
                  if ( (v13 & 4) != 0 )
                    disp_sprite(v32, v35, 188, 0xFFFFFFFF, 18, 5, nullptr);
                }
              }
            }
            v10 += 4;
            ++v9;
          }
        }
      }
      else
      {
        if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
          disp_sprite(304, 65, 246, 0xFFFFFFFF, 18, 4, nullptr);
        if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
          disp_sprite(440, 59, 244, 0xFFFFFFFF, 18, 4, nullptr);
        if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
          disp_sprite(408, 45, 236, 0xFFFFFFFF, 18, 5, nullptr);
        if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
          disp_sprite(334, 62, 237, 0xFFFFFFFF, 18, 5, nullptr);
        v2 = ((u32)mem<s32>(gc<u8>(0x804A2064) + 4 * (0)) >> 3) - 3 * ((u32)((2863311531u * (u64)((u32)mem<s32>(gc<u8>(0x804A2064) + 4 * (0)) >> 3)) >> 32) >> 1);
        if ( v2 == 1 )
        {
          v26 = 250;
          v27 = 248;
          v28 = 249;
        }
        else if ( v2 >= 1 )
        {
          if ( v2 < 3 )
          {
            v26 = 249;
            v27 = 250;
            v28 = 248;
          }
        }
        else if ( v2 >= 0 )
        {
          v26 = 248;
          v27 = 249;
          v28 = 250;
        }
        v3 = mem<u32>(G<s32>(0x805ABDF8) + 1937840);
        if ( v3 < 120 )
        {
          if ( v3 < 60 )
            v4 = -16776961;
          else
            v4 = -8453889;
        }
        else
        {
          v4 = -65281;
        }
        v5 = 0;
        v6 = 0;
        do
        {
          if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
            disp_sprite(418, 42 - v6, *(&v26 + 2 - v5), v4, 18, 3, nullptr);
          ++v5;
          v6 += 5;
        }
        while ( v5 < 3 );
      }
      goto LABEL_80;
    }
    if ( v1 == 4 )
    {
      if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
        disp_sprite(16, 154, 204, 0xFFFFFFFF, 18, 3, nullptr);
      if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
        disp_sprite(128, 154, 205, 0xFFFFFFFF, 18, 3, nullptr);
      if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
        disp_sprite(216, 154, 206, 0xFFFFFFFF, 18, 3, nullptr);
      sprintf(P(v29), "%d", P(mem<u32>(G<s32>(0x805ABDF8) + 1937836)));
      v14 = P(v29);
      v15 = 0;
      v16 = 248;
      while ( v15 < strlen(P(v29)) )
      {
        if ( *v14 >= 48 && *v14 <= 57 && (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
          disp_sprite(v16, 154, *v14 + 141, 0xFFFFFFFF, 17, 3, nullptr);
        ++v14;
        v16 += 40;
        ++v15;
      }
      if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
        disp_sprite(40 * v15 + 248, 154, 207, 0xFFFFFFFF, 18, 3, nullptr);
    }
    else if ( v1 >= 4 )
    {
      goto LABEL_80;
    }
    if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
      disp_sprite(16, 126, 202, 0xFFFFFFFF, 18, 3, nullptr);
    sprintf(P(v29), "%d", P(mem<u32>(G<s32>(0x805ABDF8) + 1921756)));
    v17 = P(v29);
    v18 = 0;
    v19 = 168;
    while ( v18 < strlen(P(v29)) )
    {
      if ( *v17 >= 48 && *v17 <= 57 && (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
        disp_sprite(v19, 122, *v17 + 160, 0xFFFFFFFF, 17, 3, nullptr);
      ++v17;
      v19 += 24;
      ++v18;
    }
  }
  if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
    disp_sprite( mem<s16>(gc<u8>(0x8031CB00) + 2 * (2 * g_language)), mem<s16>(gc<u8>(0x8031CB00) + 2 * (2 * g_language + 1)), 203, 0xFFFFFFFF, 18, 3, nullptr);
LABEL_80:
  if ( mem<s32>(G<s32>(0x805ABDF8) + 1921628) < 2 )
  {
    if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
      disp_panel(360 - 40 * mem<u32>(G<s32>(0x805ABDF8) + 1937828) / 60 + 36, 51, 396, 58, 0xD9D8FFu, 17, 4);
    if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
      disp_sprite(5, 49, 241, 0xFFFFFFFF, 18, 3, nullptr);
  }
  if ( mem<u32>(G<s32>(0x805ABDF8) + 1921628) )
  {
    sprintf(P(v29), "%3d", P(mem<u32>(G<s32>(0x805ABDF8) + 1921724)));
    v20 = P(v29);
    v21 = 0;
    v22 = 8;
    do
    {
      if ( *v20 >= 48 && *v20 <= 57 && (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
        disp_sprite(v22, 66, *v20 + 141, 0xFFFFFFFF, 17, 3, nullptr);
      ++v21;
      v22 += 40;
      ++v20;
    }
    while ( v21 < 3 );
    if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
      disp_sprite(138, 62, 199, 0xFFFFFFFF, 18, 3, nullptr);
  }
  result = G<s32>(0x805ABDF8) + 589824;
  if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
    { disp_sprite(20, 22, 242, 0xFFFFFFFF, 18, 3, nullptr); return 0; }
  return result;
}

// 800F820C disp_fs__FP19BATTLE_COCKPIT_WORK
s32 disp_fs(u8* a1) {
    alignas(8) u8 frame_[80] = {};  // original stack layout
    f32& v13 = *reinterpret_cast<f32*>(frame_ + 8);
    f32& v14 = *reinterpret_cast<f32*>(frame_ + 12);
    f64& v15 = *reinterpret_cast<f64*>(frame_ + 16);
    s32& v17 = *reinterpret_cast<s32*>(frame_ + 28);
    s32& v19 = *reinterpret_cast<s32*>(frame_ + 36);
    s32 v1 = 0;
    u8* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s16 v9 = 0;
    s16 v10 = 0;
    s32 v11 = 0;

  if ( (at<u32>(a1, 16) & 4) == 0 )
  {
    at<u16>(a1, 318) = 100;
    at<u16>(a1, 320) = 100;
    at<u16>(a1, 322) = 100;
    at<u16>(a1, 324) = 100;
  }
  v1 = 0;
  v2 = P(a1);
  v3 = 0;
  v4 = 0;
  do
  {
    v5 = 43896 * (v4 + 3);
    v6 = mem<s16>(G<s32>(0x805ABDF8) + v5 + 2);
    if ( v6 != 29 && v6 != 30 )
    {
      a1 = P((u8*)(v1 + 1921620));
      if ( mem<u16>(G<s32>(0x805ABDF8) + v1 + 1921620) )
      {
        v7 = 100 * mem<u32>(G<s32>(0x805ABDF8) + v5 + 336) / mem<u32>(G<s32>(0x805ABDF8) + v3 + 1937772);
        if ( v7 > 100 )
          v7 = set_loword(v7, 100);
        at<u16>(v2, 318) = P(v7);
        a1 = P((u8*)b_get2d_adr( (f32)(mem<f32>(G<s32>(0x805ABDF8) + v5 + 72) + mem<f32>(G<s32>(0x805ABDF8) + v5 + 84)), (f32)(mem<f32>(G<s32>(0x805ABDF8) + v5 + 76) + mem<f32>(G<s32>(0x805ABDF8) + v5 + 88)), (f32)(mem<f32>(G<s32>(0x805ABDF8) + v5 + 80) + mem<f32>(G<s32>(0x805ABDF8) + v5 + 92)), P(&v14), P(&v13)));
        if ( a1 )
        {
          v8 = at<s16>(v2, 318);
          v15 = (mem<s16>(gc<u8>(0x802B8E54)) / 2) ^ 0x80000000;
          v19 = (s32)(f32)(20.0f + v13);
          v9 = v19;
          v17 = (s32)(f32)(v14 - (f32)((f64)(s32)(((u32)(s64)(v15)) ^ 0x80000000)));
          v10 = v17;
          if ( v8 <= 25 )
          {
            if ( mem<s32>(G<s32>(0x805ABDF8) + v5 + 336) >= 1 )
            {
              v11 = 80 * v8 / 100;
              if ( v11 <= 1 )
                v11 = set_loword(v11, 2);
              if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
                disp_panel(v17 + 2, v19 + 2, v17 + v11 + 2, v19 + 6, 0xFFAB12FF, 17, 5);
            }
          }
          else
          {
            if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
              disp_panel(v17 + 22, v19 + 2, 80 * v8 / 100 + v17 + 2, v19 + 6, 0xFFFF00FF, 17, 5);
            if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
              disp_panel(v10 + 2, v9 + 2, v10 + 22, v9 + 6, 0xFFAB12FF, 17, 5);
          }
          a1 = P((u8*)(G<s32>(0x805ABDF8) + 589824));
          if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
            disp_sprite(v10, v9, 187, 0xFFFFFFFF, 18, 5, nullptr);
        }
      }
    }
    ++v4;
    v3 += 4;
    v2 += 2;
    v1 += 2;
  }
  while ( v4 < 4 );
  return (s32)a1;
}

// 800F84F8 disp_navi__FP19BATTLE_COCKPIT_WORK
s32 disp_navi(u8* a1) {
    alignas(8) u8 frame_[64] = {};  // original stack layout
    s32& v16 = *reinterpret_cast<s32*>(frame_ + 16);
    s32& v17 = *reinterpret_cast<s32*>(frame_ + 20);
    s32& v18 = *reinterpret_cast<s32*>(frame_ + 24);
    s32 v1 = 0;
    u16* v2 = nullptr;
    s32 v3 = 0;
    s16* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    s16 v7 = 0;
    s16 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    u32 v13 = 0;
    s16 v14 = 0;
    s32 result = 0;

  v1 = 0;
  v2 = P((gc<u8>(0x805AB878)));
  v3 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(G<s32>(0x805ABDF8) + 614712);
  v4 = P((s16*)v3);
  do
  {
    v5 = 0;
    if ( !mem<s16>(v4 + (21436)) )
      v5 = 7;
    v6 = mem<s16>(v4 + (21441));
    if ( v6 >= 0 )
    {
      if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
        disp_dic2(mem<u16>(v2) + 12, mem<u16>(v2 + (1)), 11, v6, v5, 255, 3, 16, 16);
      if ( v1 )
      {
        v7 = 239;
        v8 = 50;
      }
      else
      {
        v7 = 579;
        v8 = 72;
      }
      if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
        disp_sprite(v7, v8, 221, 0xFFFFFFFF, 18, 3, nullptr);
      if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
        b_disp_menu_num(v7 + 22, v8, 2, mem<s16>(v4 + (21434)), 0xFFFFFFFF, 17, 3);
    }
    ++v1;
    v2 += 2;
    ++v4;
  }
  while ( v1 < 2 );
  if ( mem<u16>(v3 + 42876) )
  {
    if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
      disp_sprite(299, 65, 245, 0xFFFFFFFF, 18, 4, nullptr);
  }
  else if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
  {
    disp_sprite(304, 65, 246, 0xFFFFFFFF, 18, 4, nullptr);
  }
  if ( mem<u16>(v3 + 42878) )
  {
    if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
      disp_sprite(441, 72, 243, 0xFFFFFFFF, 18, 4, nullptr);
  }
  else if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
  {
    disp_sprite(440, 45, 244, 0xFFFFFFFF, 18, 4, nullptr);
  }
  v9 = mem<u32>(v3 + 42824);
  if ( v9 < 50 )
  {
    if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
      disp_sprite(497, 24, 247, 0x808080FF, 18, 4, nullptr);
  }
  else
  {
    v10 = ((u32)mem<s32>(gc<u8>(0x804A2064) + 4 * (0)) >> 3) - 3 * ((u32)((2863311531u * (u64)((u32)mem<s32>(gc<u8>(0x804A2064) + 4 * (0)) >> 3)) >> 32) >> 1);
    if ( v10 == 1 )
    {
      v16 = 250;
      v17 = 248;
      v18 = 249;
    }
    else if ( v10 >= 1 )
    {
      if ( v10 < 3 )
      {
        v16 = 249;
        v17 = 250;
        v18 = 248;
      }
    }
    else if ( v10 >= 0 )
    {
      v16 = 248;
      v17 = 249;
      v18 = 250;
    }
    v11 = -16776961;
    if ( v9 < 100 )
      v11 = -8453889;
    v12 = 0;
    v13 = v11;
    v14 = 0;
    do
    {
      if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
        disp_sprite(467, 26 - v14, *(&v16 + 2 - v12), v13, 18, 4, nullptr);
      ++v12;
      v14 += 5;
    }
    while ( v12 < 3 );
    if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
      disp_sprite(497, 24, 247, 0xFFFFFFFF, 18, 4, nullptr);
  }
  if ( mem<u16>(v3 + 42880) && (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
    disp_sprite(20, 316, 240, 0xFFFFFFFF, 18, 5, nullptr);
  if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
    disp_sprite(233, 25, 235, 0xFFFFFFFF, 18, 5, nullptr);
  if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
    disp_sprite(408, 45, 236, 0xFFFFFFFF, 18, 5, nullptr);
  if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
    disp_sprite(334, 62, 237, 0xFFFFFFFF, 18, 5, nullptr);
  if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
    disp_sprite(334, 77, 238, 0xFFFFFFFF, 18, 5, nullptr);
  result = G<s32>(0x805ABDF8) + 589824;
  if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
    { disp_sprite(446, 24, 239, 0xFFFFFFFF, 18, 5, nullptr); return 0; }
  return result;
}

// 800F8A24 xorder_cursor_disp__Fi
s32 xorder_cursor_disp(s32 a1) {
    s16 v1 = 0;
    s32 result = 0;

  v1 = a1;
  if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
    disp_sprite( 41 * a1 + 302, 312, mem<u16>((char*)(gc<u8>(0x805AB870)) + (((u32)((3435973837u * (u64)(mem<s32>(gc<u8>(0x804A2064) + 4 * (0)) % 0x14u)) >> 32) >> 1) & 0x7FFFFFFE)), 0xFFFFFFFF, 18, 3, nullptr);
  result = G<s32>(0x805ABDF8) + 589824;
  if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
    { disp_sprite(41 * v1 + 301, 343, 226, 0xFFFFFFFF, 18, 3, nullptr); return 0; }
  return result;
}

// 800F8AF4 disp_xorder__FP19BATTLE_COCKPIT_WORK
s32 disp_xorder(u8* a1) {
    u8* v1 = nullptr;
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 result = 0;
    u8* v12 = nullptr;
    s32 v13 = 0;
    u8* v14 = nullptr;
    s16 v15 = 0;
    s16 v16 = 0;
    s32 v17 = 0;

  v1 = P(a1);
  v2 = at<s16>(a1, 104);
  if ( v2 == 3 )
  {
    xorder_change(P(a1));
    goto LABEL_27;
  }
  if ( v2 >= 3 )
  {
    if ( v2 == 5 )
    {
      xorder_re_disp(P(a1));
      goto LABEL_27;
    }
    if ( v2 >= 5 )
      goto LABEL_27;
LABEL_9:
    xorder_appear(P(a1));
    goto LABEL_27;
  }
  if ( v2 == 1 )
    goto LABEL_27;
  if ( v2 >= 1 )
    goto LABEL_9;
  if ( v2 >= 0 )
  {
    v3 = mem<u32>(G<s32>(0x805ABDF8) + 1921556);
    if ( v3 < 2 )
    {
      if ( v3 == 1 )
      {
        v4 = 0;
        v5 = 8;
        do
        {
          v6 = mem<s8>(G<s32>(0x805ABDF8) + v4 + 1921568);
          if ( mem<u32>(G<s32>(0x805ABDF8) + 43896 * v6 + 320) )
          {
            v8 = 2 * v6 + 1921576;
            v7 = at<s16>(a1, 114);
            v9 = mem<s16>(G<s32>(0x805ABDF8) + v8);
            v10 = v9 - v7;
            if ( v9 != v7 )
            {
              v9 = v10 / 15;
              if ( !(v10 / 15) )
              {
                if ( v10 <= 0 )
                  v9 = set_loword(v9, -1);
                else
                  v9 = set_loword(v9, 1);
              }
              v9 = set_loword(v9, v7 + v9);
            }
            at<u16>(a1, 114) = P(v9);
            at<u16>(a1, 110) = P((s16)(60 * (100 - at<u16>(a1, 114))) / 100 + 345);
            at<u16>(a1, 120) = P(at<u16>(a1, 110) + 20);
          }
          a1 += 24;
          ++v4;
          --v5;
        }
        while ( v5 );
      }
    }
    else
    {
      at<u16>(a1, 104) = P(v3);
      mem<u32>(G<s32>(0x805ABDF8) + 1921556) |= 0x100u;
      at<u16>(a1, 106) = 0;
      at<u16>(a1, 114) = P(mem<u16>(G<s32>(0x805ABDF8) + 1900544 + 2 * mem<s8>(G<s32>(0x805ABDF8) + 1921568) + 21032));
      at<u16>(a1, 138) = P(mem<u16>(G<s32>(0x805ABDF8) + 1900544 + 2 * mem<s8>(G<s32>(0x805ABDF8) + 1921569) + 21032));
      at<u16>(a1, 162) = P(mem<u16>(G<s32>(0x805ABDF8) + 1900544 + 2 * mem<s8>(G<s32>(0x805ABDF8) + 1921570) + 21032));
      at<u16>(a1, 186) = P(mem<u16>(G<s32>(0x805ABDF8) + 1900544 + 2 * mem<s8>(G<s32>(0x805ABDF8) + 1921571) + 21032));
      at<u16>(a1, 210) = P(mem<u16>(G<s32>(0x805ABDF8) + 1900544 + 2 * mem<s8>(G<s32>(0x805ABDF8) + 1921572) + 21032));
      at<u16>(a1, 234) = P(mem<u16>(G<s32>(0x805ABDF8) + 1900544 + 2 * mem<s8>(G<s32>(0x805ABDF8) + 1921573) + 21032));
      at<u16>(a1, 258) = P(mem<u16>(G<s32>(0x805ABDF8) + 1900544 + 2 * mem<s8>(G<s32>(0x805ABDF8) + 1921574) + 21032));
      at<u16>(a1, 282) = P(mem<u16>(G<s32>(0x805ABDF8) + 1900544 + 2 * mem<s8>(G<s32>(0x805ABDF8) + 1921575) + 21032));
    }
  }
LABEL_27:
  result = G<s32>(0x805ABDF8) + 1900544;
  if ( mem<u32>(G<s32>(0x805ABDF8) + 1921556) )
  {
    if ( at<u16>(v1, 300) )
    {
      v12 = P(v1);
      v13 = 0;
      v14 = P((u8*)(gc<u8>(0x8031CAC0)));
      v15 = 302;
      v16 = 301;
      do
      {
        if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
          disp_sprite( at<u16>(v12, 108), at<u16>(v12, 110), at<u16>(v12, 112), 0xFFFFFFFF, 17, 4, P(v14));
        if ( at<u16>(v12, 116) == 1 && (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
          disp_panel( at<u16>(v12, 118), at<u16>(v12, 120), at<u16>(v12, 122), at<u16>(v12, 124), at<u32>(v12, 128), 18, 4);
        v17 = mem<s8>(G<s32>(0x805ABDF8) + v13 + 1921568);
        if ( mem<u32>(G<s32>(0x805ABDF8) + 1921552) == v17 && v17 >= 3 )
        {
          if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
            disp_sprite( v15, 312, mem<u16>((char*)(gc<u8>(0x805AB870)) + (((u32)((3435973837u * (u64)(mem<s32>(gc<u8>(0x804A2064) + 4 * (0)) % 0x14u)) >> 32) >> 1) & 0x7FFFFFFE)), 0xFFFFFFFF, 18, 3, nullptr);
          if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
            disp_sprite(v16, 343, 226, 0xFFFFFFFF, 18, 3, nullptr);
        }
        ++v13;
        v14 += 8;
        v15 += 41;
        v16 += 41;
        v12 += 24;
      }
      while ( v13 < 8 );
    }
    result = G<s32>(0x805ABDF8) + 589824;
    if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
      { disp_sprite(269, 345, 224, 0xFFFFFFFF, 18, 5, nullptr); return 0; }
  }
  return result;
}

// 800F8F50 xorder_re_disp__FP19BATTLE_COCKPIT_WORK
s32 xorder_re_disp(u8* a1) {
    s32 v1 = 0;
    s32 v2 = 0;
    u8* v3 = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    char v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    char v10 = 0;
    u32 v11 = 0;
    u8* v12 = nullptr;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;

  v1 = at<s16>(a1, 106);
  if ( v1 == 2 )
  {
    v2 = at<u32>(a1, 8);
    at<u32>(a1, 8) = P(v2 + 1);
    if ( v2 > 5 )
    {
      v3 = P(a1);
      v4 = 0;
      v5 = 339;
      v6 = 4;
      do
      {
        v7 = mem<u8>(G<s32>(0x805ABDF8) + v4 + 1921568);
        v8 = v4 + 1;
        at<u16>(v3, 108) = P(v5);
        v9 = v5 + 41;
        at<u16>(v3, 114) = P(mem<u16>(G<s32>(0x805ABDF8) + 2 * v7 + 1921576));
        at<u16>(v3, 110) = P((s16)(60 * (100 - at<u16>(v3, 114))) / 100 + 345);
        at<u16>(v3, 112) = P(mem<u16>(G<s32>(0x805ABDF8) + 43896 * v7 + 318));
        at<u16>(v3, 116) = 0;
        v10 = mem<u8>(G<s32>(0x805ABDF8) + v8 + 1921568);
        v4 = v8 + 1;
        at<u16>(v3, 132) = P(v9);
        v5 = v9 + 41;
        at<u16>(v3, 138) = P(mem<u16>(G<s32>(0x805ABDF8) + 2 * v10 + 1921576));
        v11 = (s32)((u64)(82463372100LL * (100 - at<s16>(v3, 138))) >> 32) >> 5;
        at<u16>(v3, 134) = P(v11 + (v11 >> 31) + 345);
        at<u16>(v3, 136) = P(mem<u16>(G<s32>(0x805ABDF8) + 43896 * v10 + 318));
        at<u16>(v3, 140) = 0;
        v3 += 48;
        --v6;
      }
      while ( v6 );
      ++at<u16>(a1, 106);
    }
  }
  else if ( v1 >= 2 )
  {
    if ( v1 < 4 )
    {
      at<u16>(a1, 108) -= 3;
      at<u16>(a1, 132) -= 3;
      at<u16>(a1, 156) -= 3;
      at<u16>(a1, 180) -= 3;
      at<u16>(a1, 204) -= 3;
      at<u16>(a1, 228) -= 3;
      at<u16>(a1, 252) -= 3;
      at<u16>(a1, 276) -= 3;
      if ( at<s16>(a1, 108) <= 298 )
      {
        v12 = P(a1);
        v13 = 0;
        v14 = 306;
        v15 = 336;
        v16 = 4;
        do
        {
          if ( mem<s8>(G<s32>(0x805ABDF8) + v13 + 1921568) >= 3 )
            at<u32>(v12, 128) = -1066336128;
          else
            at<u32>(v12, 128) = 1872618112;
          at<u16>(v12, 118) = P(v14);
          v17 = v13 + 1;
          at<u16>(v12, 120) = 425;
          v18 = v14 + 41;
          at<u16>(v12, 122) = P(v15);
          v19 = v15 + 41;
          at<u16>(v12, 124) = 425;
          at<u16>(v12, 116) = 1;
          if ( mem<s8>(G<s32>(0x805ABDF8) + v17 + 1921568) >= 3 )
            at<u32>(v12, 152) = -1066336128;
          else
            at<u32>(v12, 152) = 1872618112;
          at<u16>(v12, 142) = P(v18);
          v14 = v18 + 41;
          at<u16>(v12, 144) = 425;
          v13 = v17 + 1;
          at<u16>(v12, 146) = P(v19);
          v15 = v19 + 41;
          at<u16>(v12, 148) = 425;
          at<u16>(v12, 140) = 1;
          v12 += 48;
          --v16;
        }
        while ( v16 );
        mem<u32>(G<s32>(0x805ABDF8) + 1921556) = 1;
        at<u16>(a1, 104) = 0;
      }
    }
  }
  else if ( at<u16>(a1, 106) )
  {
    if ( v1 >= 0 )
    {
      at<u16>(a1, 108) -= 3;
      at<u16>(a1, 132) -= 3;
      at<u16>(a1, 156) -= 3;
      at<u16>(a1, 180) -= 3;
      at<u16>(a1, 204) -= 3;
      at<u16>(a1, 228) -= 3;
      at<u16>(a1, 252) -= 3;
      at<u16>(a1, 276) -= 3;
      if ( at<s16>(a1, 108) <= 257 )
      {
        mem<u32>(G<s32>(0x805ABDF8) + 1921632) = 0;
        at<u32>(a1, 8) = 0;
        ++at<u16>(a1, 106);
      }
    }
  }
  else
  {
    at<u16>(a1, 116) = 0;
    at<u16>(a1, 140) = 0;
    at<u16>(a1, 164) = 0;
    at<u16>(a1, 188) = 0;
    at<u16>(a1, 212) = 0;
    at<u16>(a1, 236) = 0;
    at<u16>(a1, 260) = 0;
    at<u16>(a1, 284) = 0;
    ++at<u16>(a1, 106);
  }
  return (s32)a1;
}

// 800F92E0 xorder_change__FP19BATTLE_COCKPIT_WORK
s32 xorder_change(u8* a1) {
    alignas(8) u8 frame_[32] = {};  // original stack layout
    u8 (&v44)[20] = *reinterpret_cast<u8 (*)[20]>(frame_ + 8);
    u8* v1 = nullptr;
    s32 v2 = 0;
    s32 i = 0;
    u8* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    u8* v8 = nullptr;
    s16* v9 = nullptr;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    u8* v19 = nullptr;
    s32 v20 = 0;
    s16 v21 = 0;
    s16 v22 = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    u32 v25 = 0;
    s32 v26 = 0;
    s32 v27 = 0;
    s32 v28 = 0;
    s16* v29 = nullptr;
    s32 v30 = 0;
    s32 v31 = 0;
    s32 v32 = 0;
    s32 v33 = 0;
    s32 v34 = 0;
    u8* v35 = nullptr;
    s32 v36 = 0;
    s32 v37 = 0;
    s32 v38 = 0;
    s32 v39 = 0;
    s32 v40 = 0;
    s32 v41 = 0;
    s32 v42 = 0;

  v1 = P(a1);
  v2 = at<s16>(a1, 106);
  if ( v2 == 2 )
  {
    a1 = P(mem<u32>(a1 + 8));
    at<u32>(v1, 8) = P(a1 + 1);
    if ( (s32)a1 > 5 )
    {
      v19 = P(v1);
      v20 = 0;
      v21 = 339;
      v22 = 257;
      v23 = 8;
      do
      {
        v24 = mem<s8>(G<s32>(0x805ABDF8) + v20 + 1921568);
        at<u16>(v19, 114) = P(mem<u16>(G<s32>(0x805ABDF8) + 2 * v24 + 1921576));
        v25 = (s32)((u64)(82463372100LL * (100 - at<s16>(v19, 114))) >> 32) >> 5;
        at<u16>(v19, 110) = P(v25 + (v25 >> 31) + 345);
        at<u16>(v19, 112) = P(mem<u16>(G<s32>(0x805ABDF8) + 43896 * v24 + 318));
        v26 = (s8)v1[v20 + 310];
        if ( v26 == 2 )
        {
          at<u16>(v19, 108) = P(v21);
        }
        else if ( v26 == 3 )
        {
          at<u16>(v19, 108) = P(v22);
        }
        v19 += 24;
        v21 += 41;
        v22 += 41;
        ++v20;
        --v23;
      }
      while ( v23 );
      a1 = P((u8*)at<s16>(v1, 106));
      at<u16>(v1, 106) = P((u16)a1 + 1);
    }
  }
  else if ( v2 >= 2 )
  {
    if ( v2 < 4 )
    {
      v27 = 0;
      v28 = 0;
      v29 = P((s16*)a1);
      v30 = 298;
      v31 = 4;
      do
      {
        v32 = (s8)v1[v28 + 310];
        if ( v32 == 3 )
        {
          a1 = P((u8*)(mem<s16>(v29 + (54)) + 3));
          mem<s16>(v29 + (54)) = P((s16)a1);
          mem<s16>(v29 + (58)) = 0;
          if ( mem<s16>(v29 + (54)) >= v30 )
            ++v27;
        }
        else if ( v32 == 2 )
        {
          a1 = P((u8*)(mem<s16>(v29 + (54)) - 3));
          mem<s16>(v29 + (54)) = P((s16)a1);
          mem<s16>(v29 + (58)) = 0;
          if ( mem<s16>(v29 + (54)) <= v30 )
            ++v27;
        }
        v33 = v30 + 41;
        v34 = (s8)v1[v28 + 311];
        if ( v34 == 3 )
        {
          a1 = P((u8*)(mem<s16>(v29 + (66)) + 3));
          mem<s16>(v29 + (66)) = P((s16)a1);
          mem<s16>(v29 + (70)) = 0;
          if ( mem<s16>(v29 + (66)) >= v33 )
            ++v27;
        }
        else if ( v34 == 2 )
        {
          a1 = P((u8*)(mem<s16>(v29 + (66)) - 3));
          mem<s16>(v29 + (66)) = P((s16)a1);
          mem<s16>(v29 + (70)) = 0;
          if ( mem<s16>(v29 + (66)) <= v33 )
            ++v27;
        }
        v29 += 24;
        v30 = v33 + 41;
        v28 += 2;
        --v31;
      }
      while ( v31 );
      if ( v27 )
      {
        v35 = P(v1);
        v36 = 0;
        v37 = 306;
        v38 = 336;
        v39 = 4;
        do
        {
          if ( mem<s8>(G<s32>(0x805ABDF8) + v36 + 1921568) >= 3 )
            at<u32>(v35, 128) = -1066336128;
          else
            at<u32>(v35, 128) = 1872618112;
          at<u16>(v35, 118) = P(v37);
          v40 = v36 + 1;
          v41 = v37 + 41;
          at<u16>(v35, 120) = P(at<u16>(v35, 110) + 20);
          at<u16>(v35, 122) = P(v38);
          v42 = v38 + 41;
          at<u16>(v35, 124) = 425;
          at<u16>(v35, 116) = 1;
          if ( mem<s8>(G<s32>(0x805ABDF8) + v40 + 1921568) >= 3 )
            at<u32>(v35, 152) = -1066336128;
          else
            at<u32>(v35, 152) = 1872618112;
          at<u16>(v35, 142) = P(v41);
          v37 = v41 + 41;
          v36 = v40 + 1;
          at<u16>(v35, 144) = P(at<u16>(v35, 134) + 20);
          at<u16>(v35, 146) = P(v42);
          v38 = v42 + 41;
          at<u16>(v35, 148) = 425;
          at<u16>(v35, 140) = 1;
          v35 += 48;
          --v39;
        }
        while ( v39 );
        a1 = P((u8*)(G<s32>(0x805ABDF8) + 1900544));
        mem<u32>(G<s32>(0x805ABDF8) + 1921556) = 1;
        at<u16>(v1, 104) = 0;
      }
    }
  }
  else if ( at<u16>(a1, 106) )
  {
    if ( v2 >= 0 )
    {
      v9 = P((s16*)a1);
      v10 = 0;
      v11 = 0;
      v12 = 339;
      v13 = 257;
      v14 = 4;
      do
      {
        v15 = (s8)v1[v11 + 302];
        if ( v15 == 3 )
        {
          a1 = P((u8*)(mem<s16>(v9 + (54)) + 3));
          mem<s16>(v9 + (54)) = P((s16)a1);
          mem<s16>(v9 + (58)) = 0;
          if ( mem<s16>(v9 + (54)) >= v12 )
            ++v10;
        }
        else if ( v15 == 2 )
        {
          a1 = P((u8*)(mem<s16>(v9 + (54)) - 3));
          mem<s16>(v9 + (54)) = P((s16)a1);
          mem<s16>(v9 + (58)) = 0;
          if ( mem<s16>(v9 + (54)) <= v13 )
            ++v10;
        }
        v16 = v12 + 41;
        v17 = v13 + 41;
        v18 = (s8)v1[v11 + 303];
        if ( v18 == 3 )
        {
          a1 = P((u8*)(mem<s16>(v9 + (66)) + 3));
          mem<s16>(v9 + (66)) = P((s16)a1);
          mem<s16>(v9 + (70)) = 0;
          if ( mem<s16>(v9 + (66)) >= v16 )
            ++v10;
        }
        else if ( v18 == 2 )
        {
          a1 = P((u8*)(mem<s16>(v9 + (66)) - 3));
          mem<s16>(v9 + (66)) = P((s16)a1);
          mem<s16>(v9 + (70)) = 0;
          if ( mem<s16>(v9 + (66)) <= v17 )
            ++v10;
        }
        v9 += 24;
        v12 = v16 + 41;
        v13 = v17 + 41;
        v11 += 2;
        --v14;
      }
      while ( v14 );
      if ( v10 )
      {
        at<u32>(v1, 8) = 0;
        a1 = P((u8*)at<s16>(v1, 106));
        at<u16>(v1, 106) = P((u16)a1 + 1);
      }
    }
  }
  else
  {
    gc_memset(P((s32)(a1 + 302)), 0, 8);
    gc_memset(P((s32)(v1 + 310)), 0, 8);
    gc_memset(P((s32)v44), 0, 8);
    for ( i = 0; i < 8; ++i )
    {
      v4 = P(v44);
      v5 = G<s32>(0x805ABDF8);
      v6 = 0;
      v7 = 8;
      while ( *v4 || mem<s8>(G<s32>(0x805ABDF8) + i + 1921560) != mem<s8>(v5 + 1921568) )
      {
        ++v4;
        ++v5;
        ++v6;
        if ( !--v7 )
          goto LABEL_18;
      }
      v44[v6] = 1;
      if ( i == v6 )
      {
        v1[i + 302] = 1;
        v1[v6 + 310] = 1;
      }
      else if ( i <= v6 )
      {
        v1[i + 302] = 3;
        v1[v6 + 310] = 3;
      }
      else
      {
        v1[i + 302] = 2;
        v1[v6 + 310] = 2;
      }
LABEL_18:
      v8 = P(&v1[i]);
      if ( !v1[i + 302] )
        v8[302] = 3;
      if ( !v8[310] )
        v8[310] = 2;
    }
    a1 = P((u8*)at<s16>(v1, 106));
    at<u16>(v1, 106) = P((u16)a1 + 1);
  }
  return (s32)a1;
}

// 800F987C xorder_appear__FP19BATTLE_COCKPIT_WORK
s32 xorder_appear(u8* a1) {
    u8* v1 = nullptr;
    s32 v2 = 0;
    s16 v3 = 0;
    s16 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s16* v9 = nullptr;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;

  if ( at<u16>(a1, 106) == 1 )
  {
    v9 = P((s16*)a1);
    v10 = 0;
    v11 = 8;
    do
    {
      v12 = mem<s16>(v9 + (55));
      v13 = 60 * (100 - mem<s16>(v9 + (57))) / 100 + 345;
      if ( v12 - v13 >= 7 )
      {
        mem<s16>(v9 + (55)) = P(v12 - 7);
      }
      else
      {
        mem<s16>(v9 + (55)) = P(v13);
        ++v10;
      }
      if ( at<s16>(a1, 110) < 447 )
      {
        mem<s16>(v9 + (58)) = 1;
        v14 = mem<s16>(v9 + (60));
        v15 = 60 * (100 - mem<s16>(v9 + (57))) / 100 + 365;
        if ( v14 - v15 >= 7 )
        {
          mem<s16>(v9 + (60)) = P(v14 - 7);
        }
        else
        {
          mem<s16>(v9 + (60)) = P(v15);
          ++v10;
        }
      }
      v9 += 12;
      --v11;
    }
    while ( v11 );
    if ( v10 == 16 )
    {
      mem<u32>(G<s32>(0x805ABDF8) + 1921556) = 1;
      at<u16>(a1, 104) = 0;
    }
  }
  else if ( !at<u16>(a1, 106) )
  {
    v1 = P(a1);
    v2 = 0;
    v3 = 298;
    v4 = 447;
    v5 = 306;
    v6 = 336;
    v7 = 8;
    do
    {
      v8 = mem<s8>(G<s32>(0x805ABDF8) + v2 + 1921568);
      at<u16>(v1, 108) = P(v3);
      at<u16>(v1, 110) = P(v4);
      at<u16>(v1, 112) = P(mem<u16>(G<s32>(0x805ABDF8) + 43896 * v8 + 318));
      if ( v8 >= 3 )
        at<u32>(v1, 128) = -1066336128;
      else
        at<u32>(v1, 128) = 1872618112;
      at<u16>(v1, 118) = P(v5);
      v3 += 41;
      at<u16>(v1, 120) = 425;
      v4 += 14;
      v5 += 41;
      ++v2;
      at<u16>(v1, 122) = P(v6);
      v6 += 41;
      at<u16>(v1, 124) = 425;
      at<u16>(v1, 116) = 0;
      v1 += 24;
      --v7;
    }
    while ( v7 );
    at<u16>(a1, 300) = 1;
    ++at<u16>(a1, 106);
  }
  return (s32)a1;
}

// 800F9A48 disp_back_up_player_disp__Fv
s32 disp_back_up_player_disp() {
    s32 v0 = 0;
    s32* v1 = nullptr;
    s32 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    u32 v10 = 0;
    s32 v11 = 0;
    u32 v12 = 0;
    u32 v13 = 0;
    u32 v14 = 0;
    u32 v15 = 0;
    s16 v16 = 0;
    u32 v17 = 0;
    s32 v18 = 0;

  v0 = mem<u8>(gc<u8>(0x804A3294)) - 3;
  if ( v0 < 0 )
    v0 = 0;
  v1 = P(&g_frameCount);
  v2 = 0;
  result = 1374420992;
  v4 = 88;
  while ( v2 < v0 )
  {
    v5 = mem<s8>(reinterpret_cast<u8*>(v1) + 4664);
    v6 = mem<u32>(G<s32>(0x805ABDF8) + 43896 * v5 + 350096);
    v7 = mem<u32>(G<s32>(0x805ABDF8) + 43896 * v5 + 307608);
    v8 = v6 + mem<u32>(G<s32>(0x805ABDF8) + 43896 * v5 + 350100);
    v9 = mem<u32>(G<s32>(0x805ABDF8) + 43896 * v5 + 307616);
    if ( v8 > 100 )
      v8 = 100;
    if ( v7 < v9 / 2 )
    {
      if ( v7 )
        v10 = -65281;
      else
        v10 = -16776961;
    }
    else
    {
      v10 = -1;
    }
    v11 = 2 * v5;
    if ( mem<u16>(G<s32>(0x805ABDF8) + 2 * v5 + 616964) )
      v10 = -16776961;
    if ( v5 == 2 )
    {
      if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
        disp_sprite(20, v4 + 4, 90, v10, 18, 3, nullptr);
    }
    else if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
    {
      disp_sprite(20, v4 + 2, v5 + 88, v10, 18, 3, nullptr);
    }
    v12 = -1;
    if ( (mem<u16>(G<s32>(0x805ABDF8) + v11 + 616964) & 1) != 0 )
      v12 = -16776961;
    if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
      disp_sprite(96, v4 + 1, 220, v12, 18, 3, nullptr);
    if ( v7 < v9 )
    {
      if ( v7 < v9 / 2 )
      {
        if ( v7 )
          v13 = -65281;
        else
          v13 = -16776961;
      }
      else
      {
        v13 = -1;
      }
    }
    else
    {
      v13 = -2130706433;
    }
    if ( (mem<u16>(G<s32>(0x805ABDF8) + v11 + 616964) & 1) != 0 )
      v13 = -16776961;
    b_disp_menu_num(128, v4 + 1, 4, v7, v13, 18, 3);
    v14 = -1;
    if ( (mem<u16>(G<s32>(0x805ABDF8) + v11 + 616964) & 2) != 0 )
      v14 = -16776961;
    if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
      disp_sprite(184, v4 + 1, 221, v14, 18, 3, nullptr);
    if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
      disp_sprite(248, v4 + 1, 222, v14, 18, 3, nullptr);
    v15 = -2130738945;
    if ( v6 )
    {
      if ( v6 < 50 )
        v15 = -438693121;
    }
    else
    {
      v15 = -13931265;
    }
    if ( (mem<u16>(G<s32>(0x805ABDF8) + v11 + 616964) & 2) != 0 )
      v15 = -16776961;
    b_disp_menu_num(209, v4 + 1, 3, v6, v15, 17, 3);
    v16 = v4 + 19;
    v17 = 533412607;
    v18 = 160 * v6 / 100;
    if ( v6 < 50 )
      v17 = -438693121;
    if ( v6 && (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
      disp_panel(98, v16, v18 + 98, v4 + 22, v17, 17, 4);
    if ( v6 != 100 && (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
      disp_panel( v18 + 98 + 160 * (v8 - v6) / 100 - 2, v16, v18 + 98 + 160 * (v8 - v6) / 100 + 2, v4 + 22, 0xFF0000FF, 17, 4);
    if ( mem<u16>(G<s32>(0x805ABDF8) + v11 + 616964) && (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
      disp_sprite(16, v4, 225, 0xFFFFFFFF, 18, 6, nullptr);
    result = G<s32>(0x805ABDF8) + 589824;
    if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
      disp_sprite(16, v4, 219, 0xFFFFFFFF, 18, 5, nullptr);
    v4 += 28;
    v1 = P((s32*)((char*)v1 + 1));
    ++v2;
  }
  return result;
}

// 800F9EEC disp_data__FP19BATTLE_COCKPIT_WORK
s32 disp_data(u8* a1) {
    u8* v1 = nullptr;
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    u8* v7 = nullptr;
    s32 v8 = 0;
    s32 i = 0;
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
    u32 v31 = 0;
    s32 v32 = 0;
    u32 v33 = 0;
    s32 v34 = 0;
    s32 v35 = 0;
    u32 v36 = 0;
    u32 v37 = 0;
    s32 v38 = 0;
    u32 v39 = 0;
    s32 v40 = 0;
    s16 v41 = 0;
    u32 v42 = 0;
    s32 v43 = 0;
    s32 v44 = 0;
    s32 v45 = 0;
    s32 result = 0;

  if ( (at<u32>(a1, 16) & 1) == 0 || mem<u32>(G<s32>(0x805ABDF8) + 1921632) == 1 )
  {
    v1 = P(a1);
    v2 = 0;
    v3 = 0;
    while ( v2 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614704)) )
    {
      v4 = mem<u32>(G<s32>(0x805ABDF8) + v3 + 42828);
      if ( mem<u32>(G<s32>(0x805ABDF8) + v3 + 580) )
        v4 /= 2;
      at<u32>(v1, 20) = P(mem<s16>(G<s32>(0x805ABDF8) + v3 + 2));
      ++v2;
      at<u32>(v1, 24) = P(mem<u32>(G<s32>(0x805ABDF8) + v3 + 336));
      at<u32>(v1, 28) = P(mem<u32>(G<s32>(0x805ABDF8) + v3 + 344));
      at<u32>(v1, 32) = P(mem<u32>(G<s32>(0x805ABDF8) + v3 + 42824));
      at<u32>(v1, 36) = P(v4 + mem<u32>(G<s32>(0x805ABDF8) + v3 + 42824) + mem<u32>(G<s32>(0x805ABDF8) + 616960));
      at<u32>(v1, 40) = P(mem<s16>(G<s32>(0x805ABDF8) + v3 + 2));
      v5 = mem<u32>(G<s32>(0x805ABDF8) + v3 + 584);
      v3 += 43896;
      at<u32>(v1, 44) = P(v5);
      v1 += 28;
    }
  }
  v6 = 0;
  v7 = P(a1);
  v8 = 345;
  for ( i = 0; ; i += 43896 )
  {
    result = G<s32>(0x805ABDF8) + 589824;
    if ( v6 >= (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614704)) )
      break;
    v10 = at<u32>(v7, 24);
    v11 = mem<u32>(G<s32>(0x805ABDF8) + i + 336);
    v12 = v11 - v10;
    if ( v11 != v10 )
    {
      v13 = v12 / 30;
      if ( !(v12 / 30) )
      {
        if ( v12 <= 0 )
          v13 = -1;
        else
          v13 = 1;
      }
      v11 = v10 + v13;
    }
    at<u32>(v7, 24) = P(v11);
    v14 = at<u32>(v7, 32);
    v15 = mem<u32>(G<s32>(0x805ABDF8) + i + 42824);
    v16 = v15 - v14;
    if ( v15 != v14 )
    {
      v17 = v16 / 30;
      if ( !(v16 / 30) )
      {
        if ( v16 <= 0 )
          v17 = -1;
        else
          v17 = 1;
      }
      v15 = v14 + v17;
    }
    at<u32>(v7, 32) = P(v15);
    v18 = at<u32>(v7, 28);
    v19 = mem<u32>(G<s32>(0x805ABDF8) + i + 344);
    v20 = v19 - v18;
    if ( v19 != v18 )
    {
      v21 = v20 / 30;
      if ( !(v20 / 30) )
      {
        if ( v20 <= 0 )
          v21 = -1;
        else
          v21 = 1;
      }
      v19 = v18 + v21;
    }
    at<u32>(v7, 28) = P(v19);
    v22 = 100;
    v23 = 0;
    v24 = 0;
    v25 = mem<u32>(G<s32>(0x805ABDF8) + 616960) + mem<u32>(G<s32>(0x805ABDF8) + i + 42828);
    do
    {
      if ( b_life_check(v23) )
      {
        v26 = G<s32>(0x805ABDF8) + v24;
        if ( mem<u16>(G<s32>(0x805ABDF8) + v24 + 2) == 5 && mem<u32>(v26 + 584) && mem<s32>(v26 + 588) >= 2 )
          v22 = 125;
      }
      ++v23;
      v24 += 43896;
    }
    while ( v23 < 3 );
    v27 = v25 * v22 / 100;
    if ( mem<u32>(G<s32>(0x805ABDF8) + i + 580) )
      v27 /= 2;
    if ( at<u32>(v7, 32) == at<u32>(v7, 36) )
      at<u32>(v7, 36) = P(v27 + mem<u32>(G<s32>(0x805ABDF8) + i + 42824));
    v28 = v27 + mem<u32>(G<s32>(0x805ABDF8) + i + 42824);
    if ( (s32)(at<u32>(v7, 36)) > v28 )
      at<u32>(v7, 36) = P(v28);
    v29 = v27 + mem<u32>(G<s32>(0x805ABDF8) + i + 42824);
    if ( (s32)(at<u32>(v7, 36)) < v29 )
      at<u32>(v7, 36) = P(v29);
    if ( at<s32>(v7, 36) > 100 )
      at<u32>(v7, 36) = 100;
    at<u32>(v7, 20) = P(mem<s16>(G<s32>(0x805ABDF8) + i + 2));
    v30 = at<u32>(v7, 24);
    if ( v30 < (s32)(at<u32>(v7, 28) / 2) )
    {
      if ( v30 )
        v31 = -65281;
      else
        v31 = -16776961;
    }
    else
    {
      v31 = -1;
    }
    v32 = at<u32>(v7, 20);
    if ( mem<u16>(G<s32>(0x805ABDF8) + 2 * v32 + 616964) )
      v31 = -16776961;
    if ( v32 == 2 )
    {
      if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
        disp_sprite(20, v8 + 4, 90, v31, 18, 3, nullptr);
    }
    else if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
    {
      disp_sprite(20, v8 + 2, v32 + 88, v31, 18, 3, nullptr);
    }
    v33 = -1;
    if ( (mem<u16>(G<s32>(0x805ABDF8) + 2 * at<u32>(v7, 20) + 616964) & 1) != 0 )
      v33 = -16776961;
    if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
      disp_sprite(96, v8 + 1, 220, v33, 18, 3, nullptr);
    v34 = at<u32>(v7, 24);
    v35 = at<u32>(v7, 28);
    if ( v34 < v35 )
    {
      if ( v34 < v35 / 2 )
      {
        if ( v34 )
          v36 = -65281;
        else
          v36 = -16776961;
      }
      else
      {
        v36 = -1;
      }
    }
    else
    {
      v36 = -2130706433;
    }
    if ( (mem<u16>(G<s32>(0x805ABDF8) + 2 * at<u32>(v7, 20) + 616964) & 1) != 0 )
      v36 = -16776961;
    if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
      b_disp_menu_num(128, v8 + 1, 4, v34, v36, 18, 3);
    if ( mem<u32>(G<s32>(0x805ABDF8) + 1921548) )
    {
      if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
        disp_sprite(183, v8 + 1, 223, 0xFFFFFFFF, 17, 3, nullptr);
      if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
        b_disp_menu_num(196, v8 + 1, 5, at<u32>(v7, 28), 0xFFFFFFFF, 18, 3);
    }
    else
    {
      v37 = -1;
      if ( (mem<u16>(G<s32>(0x805ABDF8) + 2 * at<u32>(v7, 20) + 616964) & 2) != 0 )
        v37 = -16776961;
      if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
        disp_sprite(184, v8 + 1, 221, v37, 18, 3, nullptr);
      if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
        disp_sprite(248, v8 + 1, 222, v37, 18, 3, nullptr);
      v38 = at<u32>(v7, 32);
      v39 = -2130738945;
      if ( v38 )
      {
        if ( v38 < 50 )
          v39 = -438693121;
      }
      else
      {
        v39 = -13931265;
      }
      if ( (mem<u16>(G<s32>(0x805ABDF8) + 2 * at<u32>(v7, 20) + 616964) & 2) != 0 )
        v39 = -16776961;
      if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
        b_disp_menu_num(209, v8 + 1, 3, v38, v39, 17, 3);
    }
    v40 = at<u32>(v7, 32);
    v41 = v8 + 19;
    v42 = 533412607;
    v43 = 160 * v40 / 100;
    if ( v40 < 50 )
      v42 = -438693121;
    if ( v40 && (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
      disp_panel(98, v41, v43 + 98, v8 + 22, v42, 17, 4);
    v44 = at<u32>(v7, 32);
    if ( v44 != 100 && (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
    {
      v45 = (s32)(160 * ((s32)(at<u32>(v7, 36) - v44))) / 100;
      disp_panel(v43 + 98 + v45 - 2, v41, v43 + 98 + v45 + 2, v8 + 22, 0xFF0000FF, 17, 4);
    }
    if ( (mem<u32>(G<s32>(0x805ABDF8) + 1921544) == v6 || mem<u16>(G<s32>(0x805ABDF8) + 2 * at<u32>(v7, 20) + 616964)) && (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
    {
      disp_sprite(16, v8, 225, 0xFFFFFFFF, 18, 6, nullptr);
    }
    if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
      disp_sprite(16, v8, 219, 0xFFFFFFFF, 18, 5, nullptr);
    v8 += 28;
    ++v6;
    v7 += 28;
  }
  return result;
}

// 800FA784 make_battle_cockpit__FP7task_st
void make_battle_cockpit(task_st* t) {
    s32 v1 = 0;
    s32 result = 0;

  v1 = b_make_task(battle_cockpit, P(t), 0x242B0000u) + 24;
  gc_memset(P(v1), 0, 328);
  result = G<s32>(0x805ABDF8) + 1900544;
  mem<u32>(v1 + 16) = P(mem<u32>(G<s32>(0x805ABDF8) + 1921536));
  return;
}
