// btl_menu.o: draft translation, see work/tools/dec2cpp.py.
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

// 80117B00 b_menu_z_sub_tank_task__FP7task_st
void b_menu_z_sub_tank_task(task_st* t) {
    alignas(8) u8 frame_[80] = {};  // original stack layout
    f32& v49 = *reinterpret_cast<f32*>(frame_ + 16);
    f32& v50 = *reinterpret_cast<f32*>(frame_ + 20);
    f32 (&v51)[5] = *reinterpret_cast<f32 (*)[5]>(frame_ + 24);
    u8* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    u8* v6 = nullptr;
    s32 v7 = 0;
    u32* v8 = nullptr;
    s32 i = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 j = 0;
    char v14 = 0;
    s32 v15 = 0;
    char v16 = 0;
    s32 k = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    s32 m = 0;
    char v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    s32 v26 = 0;
    s32 v27 = 0;
    s32 v28 = 0;
    s32 v29 = 0;
    bool v30 = 0;
    s32 v31 = 0;
    s32 v32 = 0;
    u32 v33 = 0;
    s16 v34 = 0;
    s32 v35 = 0;
    s32 v36 = 0;
    s32 v37 = 0;
    s32 v38 = 0;
    s32 v39 = 0;
    u32* v40 = nullptr;
    s32 v41 = 0;
    s32 v42 = 0;
    s32 v43 = 0;
    s32 v44 = 0;
    s32 v45 = 0;
    s32 v46 = 0;
    s32 v47 = 0;
    u64 v48 = 0;

  v2 = P(&t->at<u8>(24));
  v3 = 1;
  v4 = t->at<u8>(25);
  v5 = t->at<u32>(12);
  switch ( v4 )
  {
    case 0u:
      t->at<u16>(98) = 1;
      t->at<u16>(84) = -400;
      t->at<u16>(86) = 88;
      v6 = P(&t->at<u8>(24));
      v7 = 0;
      t->at<u16>(88) = 24;
      t->at<u16>(96) = 30;
      t->at<u16>(110) = 6;
      t->at<u16>(108) = 0;
      t->at<u16>(90) = -400;
      t->at<u16>(94) = 24;
      t->at<u16>(92) = 296;
      do
      {
        b_get_fighter_target_cur_pos(P(v51), P(&v50), P(&v49), v7);
        at<u32>(v6, 32) = 0;
        make_efc(44, 0, P(v6 + 32), 0, P(t), v51[0], v50, v49, 1.0f);
        ++v7;
        v6 += 4;
      }
      while ( v7 < 7 );
      v8 = P((gc<u8>(0x80335918)));
      for ( i = 0; i < at<s16>(v2, 86); ++i )
      {
        v10 = mem<u32>(v8 + (11));
        v8 += 9;
        v2[i + 98] = mem<s16>(gc<u8>(0x804A329E)) >= v10;
      }
      ++v2[1];
      goto LABEL_69;
    case 1u:
      if ( t->at<s16>(84) == t->at<s16>(88) )
      {
        mem<u32>(G<s32>(0x805ABDF8) + 1921548) = 1;
        t->at<u16>(102) = 1;
        ++t->at<u8>(25);
      }
      goto LABEL_69;
    case 2u:
      t->at<u16>(104) = P(t->at<u16>(108));
      if ( (g_pad[0].repeat & 8) != 0 )
        --t->at<u16>(108);
      if ( (g_pad[0].repeat & 4) != 0 )
        ++t->at<u16>(108);
      if ( t->at<s16>(108) < 0 )
        t->at<u16>(108) = P(t->at<u16>(110) - 1);
      if ( t->at<s16>(108) >= t->at<s16>(110) )
        t->at<u16>(108) = 0;
      if ( t->at<s16>(104) != t->at<s16>(108) )
        Se_On(0, 0, 0);
      if ( (g_pad[0].trig & 0x200) != 0 )
      {
        at<u16>(v2, 64) = -400;
        at<u16>(v2, 70) = -400;
        at<u16>(v2, 78) = 0;
        v2[1] = 10;
      }
      else if ( (g_pad[0].trig & 0x100) != 0 )
      {
        if ( v2[at<s16>(v2, 84) + 98] )
        {
          at<u16>(v2, 60) = -400;
          at<u16>(v2, 64) = -400;
          at<u16>(v2, 66) = -400;
          at<u16>(v2, 70) = -400;
          Se_On(0, 1, 0);
          ++v2[1];
          v2[2] = 0;
        }
        else
        {
          Se_On(0, 3, 0);
        }
      }
      goto LABEL_69;
    case 3u:
      if ( t->at<s16>(84) == t->at<s16>(88) )
      {
        t->at<u8>(25) = P(v4 + 1);
        v3 = 0;
        t->at<u8>(26) = 0;
      }
      goto LABEL_69;
    case 4u:
      v3 = 0;
      if ( t->at<u8>(26) != 1 )
      {
        if ( !t->at<u8>(26) )
        {
          b_make_target_list( loword(mem<s32>(gc<u8>(0x80335918) + 4 * (9 * t->at<s16>(108) + 15))), P(mem<u32>(G<s32>(0x805ABDF8) + 614712)));
          v11 = 0;
          v12 = 0;
          while ( v11 < mem<s8>(G<s32>(0x805ABDF8) + 614825) )
          {
            for ( j = G<s32>(0x805ABDF8) + v12; ; ++j )
            {
              v14 = mem<u8>(j + 614826);
              if ( v14 == -1 )
                goto LABEL_36;
              if ( v14 == mem<u32>(G<s32>(0x805ABDF8) + 614712) )
                break;
            }
            mem<u8>(G<s32>(0x805ABDF8) + 614824) = P(v11);
LABEL_36:
            v12 += 7;
            ++v11;
          }
          ++v2[2];
        }
        goto LABEL_69;
      }
      b_target_select();
      v15 = 0;
      at<u32>(v2, 32) = 0;
      at<u32>(v2, 36) = 0;
      at<u32>(v2, 40) = 0;
      at<u32>(v2, 44) = 0;
      at<u32>(v2, 48) = 0;
      at<u32>(v2, 52) = 0;
      at<u32>(v2, 56) = 0;
      while ( 1 )
      {
        v16 = mem<u8>(G<s32>(0x805ABDF8) + 7 * mem<s8>(G<s32>(0x805ABDF8) + 614824) + v15 + 614826);
        if ( v16 == -1 )
          break;
        ++v15;
        mem<u32>(&v2[4 * v16 + 32]) = 1;
      }
      for ( k = 0; k < 8; ++k )
      {
        v18 = 0;
        v19 = 0;
        for ( m = G<s32>(0x805ABDF8) + 7 * mem<s8>(G<s32>(0x805ABDF8) + 614824); mem<s8>(m + 614826) != -1; ++m )
        {
          if ( mem<s8>(G<s32>(0x805ABDF8) + k + 1921568) == mem<s8>(G<s32>(0x805ABDF8) + 7 * mem<s8>(G<s32>(0x805ABDF8) + 614824) + v19 + 614826) )
            v18 = 1;
          ++v19;
        }
        if ( v18 )
          xorder_cursor_disp(k);
      }
      if ( (g_pad[0].trig & 0x200) != 0 )
      {
        at<u32>(v2, 32) = 0;
        at<u32>(v2, 36) = 0;
        at<u32>(v2, 40) = 0;
        at<u32>(v2, 44) = 0;
        at<u32>(v2, 48) = 0;
        at<u32>(v2, 52) = 0;
        at<u32>(v2, 56) = 0;
        b_make_target_list(1, P(mem<u32>(G<s32>(0x805ABDF8) + 614712)));
        v21 = 0;
        v22 = G<s32>(0x805ABDF8);
        v23 = mem<s8>(G<s32>(0x805ABDF8) + 614825);
        if ( v23 > 0 )
        {
          while ( mem<s8>(v22 + 614826) != mem<u32>(G<s32>(0x805ABDF8) + 614716) )
          {
            v22 += 7;
            ++v21;
            if ( !--v23 )
              goto LABEL_56;
          }
          mem<u8>(G<s32>(0x805ABDF8) + 614824) = P(v21);
        }
LABEL_56:
        ++v2[1];
        v2[2] = 0;
LABEL_69:
        v26 = at<s16>(v2, 70);
        v27 = at<s16>(v2, 66);
        v28 = at<s16>(v2, 72);
        v29 = v27 - v26;
        if ( v26 - v27 >= 0 )
          v29 = v26 - v27;
        if ( v29 >= v28 )
        {
          v30 = v27 <= v26;
          v26 = set_loword(v26, v27 + v28);
          if ( !v30 )
            v26 = set_loword(v26, v27 - v28);
        }
        at<u16>(v2, 66) = P(v26);
        v31 = at<s16>(v2, 68);
        v32 = at<s16>(v2, 66);
        b_disp_menu_num(v32 + 109, v31 + 5, 4, mem<s16>(gc<u8>(0x804A329E)), 0xFFFFFFFF, 18, 5);
        disp_sprite2(v32, v31, P((gc<u8>(0x80327A90))), 0xFFFFFFFF, 18, 6);
        if ( v3 )
        {
          if ( at<u16>(v2, 74) == 1 )
          {
            at<u16>(v2, 88) += 5;
            if ( at<s16>(v2, 88) > 155 )
              at<u16>(v2, 88) = -155;
            v34 = at<u16>(v2, 88);
            if ( v34 < 0 )
              v34 = -v34;
            v33 = (s16)(v34 + 100) | 0xFF000000;
          }
          else
          {
            v33 = 0xFFFF;
          }
          v35 = at<s16>(v2, 64);
          v36 = at<s16>(v2, 60);
          v37 = at<s16>(v2, 72);
          v38 = v36 - v35;
          if ( v35 - v36 >= 0 )
            v38 = v35 - v36;
          if ( v38 >= v37 )
          {
            v30 = v36 <= v35;
            v35 = set_loword(v35, v36 + v37);
            if ( !v30 )
              v35 = set_loword(v35, v36 - v37);
          }
          v39 = 0;
          at<u16>(v2, 60) = P(v35);
          v40 = P((gc<u8>(0x80335918)));
          v41 = 0;
          while ( v39 < at<s16>(v2, 86) )
          {
            v42 = 0;
            v43 = at<s16>(v2, 60) + 10;
            v44 = at<s16>(v2, 62) + v41 + 31;
            if ( !v2[v39 + 98] )
              v42 = 7;
            if ( v39 == at<s16>(v2, 84) )
              disp_sprite( at<u16>(v2, 60) + 7, at<u16>(v2, 62) + v41 + 29, 630, v33, 18, 5, nullptr);
            disp_dic2(v43, v44, 6, v39 + 1, v42, 255, 5, 24, 24);
            b_disp_menu_num(v43 + 242, v44 + 5, 3, P(mem<u32>(v40 + (11))), 0xFFFFFFFF, 18, 5);
            v41 += 28;
            v40 += 9;
            ++v39;
          }
          { u64 id_ = name2id("caption"); v45 = (u32)(id_ >> 32); v46 = (u32)id_; }
          at<u32>(v2, 20) = P(v46);
          at<u32>(v2, 16) = P(v45);
          at<u16>(v2, 76) = P(b_get_waza_caption(at<s16>(v2, 84) + 1));
          b_set_waza_caption_string(at<s16>(v2, 84) + 1);
          v47 = 4 * g_language;
          v48 = name2id("subgamen");
          disp_mes( at<u16>(v2, 60) + mem<u16>((char*)(gc<u8>(0x80327AE0)) + v47), at<u16>(v2, 62) + mem<u16>((char*)(gc<u8>(0x80327AE0)) + v47 + 2), v48, 151, 0, 255, 6);
          disp_sprite2( at<u16>(v2, 60), at<u16>(v2, 62), P((gc<u8>(0x80327AB0))), 0xFFFFFFFF, 18, 6);
        }
        if ( at<u16>(v2, 78) )
        {
          print_mes2(32, 24, 24, -1, -1, at<u64>(v2, 16), at<u16>(v2, 76), 5);
          return disp_sprite(0, 22, 540, 0xFFFFFFFF, 18, 6, nullptr);
        }
        return;
      }
      if ( (g_pad[0].trig & 0x100) == 0 )
        goto LABEL_69;
      at<u32>(v2, 32) = 3;
      at<u32>(v2, 36) = 3;
      at<u32>(v2, 40) = 3;
      at<u32>(v2, 44) = 3;
      at<u32>(v2, 48) = 3;
      at<u32>(v2, 52) = 3;
      at<u32>(v2, 56) = 3;
      at<u16>(v2, 78) = 0;
      v24 = mem<s16>(gc<u8>(0x804A329E)) - mem<s32>(gc<u8>(0x80335918) + 4 * (9 * at<s16>(v2, 84) + 11));
      mem<s16>(gc<u8>(0x804A329E)) -= hiword(mem<s32>(gc<u8>(0x80335918) + 4 * (9 * at<s16>(v2, 84) + 11)));
      if ( (v24 & 0x8000u) != 0 )
        mem<s16>(gc<u8>(0x804A329E)) = 0;
      Se_On(0, 1, 0);
      mem<u16>(v5 + 182) = P(at<u16>(v2, 84) + 1);
      mem<u32>(t->at<u32>(12) + 16) = 2;
      return kill_task(P(t));
    case 5u:
      if ( t->at<u8>(26) == 1 )
      {
        if ( t->at<s16>(84) == t->at<s16>(88) )
        {
          t->at<u8>(25) = 2;
          t->at<u16>(102) = 1;
        }
      }
      else if ( !t->at<u8>(26) )
      {
        t->at<u16>(88) = 24;
        t->at<u16>(94) = 24;
        ++t->at<u8>(26);
      }
      goto LABEL_69;
    case 6u:
      v3 = 0;
      goto LABEL_69;
    case 0xAu:
      if ( t->at<s16>(84) != t->at<s16>(88) )
        goto LABEL_69;
      t->at<u32>(56) = 3;
      t->at<u32>(60) = 3;
      t->at<u32>(64) = 3;
      t->at<u32>(68) = 3;
      t->at<u32>(72) = 3;
      t->at<u32>(76) = 3;
      t->at<u32>(80) = 3;
      mem<u32>(G<s32>(0x805ABDF8) + 1921548) = 0;
      mem<u32>(t->at<u32>(12) + 16) = 1;
      return kill_task(P(t));
    default:
      goto LABEL_69;
  }
}

// 801184C8 b_menu_z_item_task__FP7task_st
void b_menu_z_item_task(task_st* t) {
    alignas(8) u8 frame_[64] = {};  // original stack layout
    f32& v23 = *reinterpret_cast<f32*>(frame_ + 16);
    f32& v24 = *reinterpret_cast<f32*>(frame_ + 20);
    f32 (&v25)[3] = *reinterpret_cast<f32 (*)[3]>(frame_ + 24);
    s32 v2 = 0;
    u8* v3 = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;
    u8* v6 = nullptr;
    s32 v7 = 0;
    s32 v8 = 0;
    s32* v9 = nullptr;
    bool v10 = 0;
    u16* v11 = nullptr;
    s32 v12 = 0;
    char v13 = 0;
    s32 i = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 j = 0;
    char v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    u16 v21 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = 1;
  v3 = P(a1 + 24);
  v4 = mem<u8>(a1 + 25);
  v5 = mem<u32>(a1 + 12) + 24;
  switch ( (s8)v4 )
  {
    case 0:
      mem<u16>(a1 + 98) = 2;
      mem<u16>(a1 + 84) = -400;
      mem<u16>(a1 + 86) = 80;
      v6 = P(a1 + 24);
      v7 = 0;
      mem<u16>(a1 + 88) = 24;
      mem<u16>(a1 + 96) = 30;
      mem<u16>(a1 + 108) = 0;
      mem<u16>(a1 + 48) = 0;
      mem<u16>(a1 + 52) = 32;
      mem<u16>(a1 + 50) = 0;
      mem<u16>(a1 + 54) = 8;
      do
      {
        b_get_fighter_target_cur_pos(P(v25), P(&v24), P(&v23), v7);
        at<u32>(v6, 32) = 0;
        make_efc(44, 0, P(v6 + 32), 0, P(t), v25[0], v24, v23, 1.0f);
        ++v7;
        v6 += 4;
      }
      while ( v7 < 7 );
      v8 = 0;
      v9 = P(&g_frameCount);
      while ( v8 < at<s16>(v3, 28) )
      {
        if ( mem<u8>(reinterpret_cast<u8*>(v9) + 4682) )
        {
          v11 = P((gc<u8>(0x803263E8) + 2 * (18 * mem<u16>(reinterpret_cast<u8*>(v9) + 4680))));
          if ( (mem<u16>(v11 + (8)) & 2) != 0 )
          {
            if ( mem<u16>(v11 + (15)) == 10 )
            {
              v10 = (mem<u16>(G<s32>(0x805ABDF8)) & 0x11) == 17;
              if ( (mem<u16>(G<s32>(0x805ABDF8) + 43896) & 0x11) == 0x11 )
                v10 = 1;
              if ( (mem<u16>(G<s32>(0x805ABDF8) + 87792) & 0x11) == 0x11 )
                v10 = 1;
            }
            else
            {
              v10 = 1;
            }
          }
          else
          {
            v10 = 0;
          }
        }
        else
        {
          v10 = 0;
        }
        ++v9;
        v3[v8 + 98] = v10;
        ++v8;
      }
      ++v3[1];
      goto LABEL_62;
    case 1:
      a1 = P((u32)mem<s16>(a1 + 84));
      if ( a1 == (u32)at<s16>(v3, 64) )
      {
        if ( at<s16>(v3, 28) > 0 )
          at<u16>(v3, 78) = 1;
        ++v3[1];
      }
      goto LABEL_62;
    case 2:
      ctrl_cursor(P(a1 + 48), 1, 1);
      a1 = P((u32)(u16)g_pad[0].trig);
      if ( (g_pad[0].trig & 0x200) != 0 )
      {
        a1 = 0;
        at<u16>(v3, 64) = -400;
        at<u16>(v3, 78) = 0;
        v3[1] = 10;
      }
      else if ( (g_pad[0].trig & 0x100) != 0 )
      {
        if ( v3[at<s16>(v3, 24) + 98] && at<s16>(v3, 28) > 0 )
        {
          at<u16>(v3, 60) = -400;
          at<u16>(v3, 64) = -400;
          Se_On(0, 1, 0);
          a1 = P((u32)(v3[1] + 1));
          v3[1] = (u8)a1;
          v3[2] = 0;
        }
        else
        {
          Se_On(0, 3, 0);
        }
      }
      goto LABEL_62;
    case 3:
      a1 = P((u32)mem<s16>(a1 + 84));
      if ( a1 == (u32)at<s16>(v3, 64) )
      {
        a1 = P((u32)(v4 + 1));
        v3[1] = v4 + 1;
        v2 = 0;
        v3[2] = 0;
      }
      goto LABEL_62;
    case 4:
      v2 = 0;
      if ( mem<u8>(a1 + 26) == 1 )
      {
        b_target_select();
        v12 = 0;
        at<u32>(v3, 32) = 0;
        at<u32>(v3, 36) = 0;
        at<u32>(v3, 40) = 0;
        at<u32>(v3, 44) = 0;
        at<u32>(v3, 48) = 0;
        at<u32>(v3, 52) = 0;
        at<u32>(v3, 56) = 0;
        while ( 1 )
        {
          v13 = mem<u8>(G<s32>(0x805ABDF8) + 7 * mem<s8>(G<s32>(0x805ABDF8) + 614824) + v12 + 614826);
          if ( v13 == -1 )
            break;
          ++v12;
          mem<u32>(&v3[4 * v13 + 32]) = 1;
        }
        for ( i = 0; i < 8; ++i )
        {
          v15 = 0;
          v16 = 0;
          for ( j = G<s32>(0x805ABDF8) + 7 * mem<s8>(G<s32>(0x805ABDF8) + 614824); mem<s8>(j + 614826) != -1; ++j )
          {
            if ( mem<s8>(G<s32>(0x805ABDF8) + i + 1921568) == mem<s8>(G<s32>(0x805ABDF8) + 7 * mem<s8>(G<s32>(0x805ABDF8) + 614824) + v16 + 614826) )
              v15 = 1;
            ++v16;
          }
          if ( v15 )
            xorder_cursor_disp(i);
        }
        a1 = P((u32)(u16)g_pad[0].trig);
        if ( (g_pad[0].trig & 0x200) != 0 )
        {
          at<u32>(v3, 32) = 0;
          at<u32>(v3, 36) = 0;
          at<u32>(v3, 40) = 0;
          at<u32>(v3, 44) = 0;
          at<u32>(v3, 48) = 0;
          at<u32>(v3, 52) = 0;
          at<u32>(v3, 56) = 0;
          b_make_target_list(1, P(mem<u32>(G<s32>(0x805ABDF8) + 614712)));
          v18 = 0;
          v19 = G<s32>(0x805ABDF8);
          v20 = mem<s8>(G<s32>(0x805ABDF8) + 614825);
          if ( v20 > 0 )
          {
            while ( mem<s8>(v19 + 614826) != mem<u32>(G<s32>(0x805ABDF8) + 614716) )
            {
              v19 += 7;
              ++v18;
              if ( !--v20 )
                goto LABEL_51;
            }
            mem<u8>(G<s32>(0x805ABDF8) + 614824) = P(v18);
          }
LABEL_51:
          a1 = P((u32)(v3[1] + 1));
          v3[1] = (u8)a1;
          v3[2] = 0;
          goto LABEL_62;
        }
        if ( (g_pad[0].trig & 0x100) != 0 )
        {
          at<u32>(v3, 32) = 3;
          at<u32>(v3, 36) = 3;
          at<u32>(v3, 40) = 3;
          at<u32>(v3, 44) = 3;
          at<u32>(v3, 48) = 3;
          at<u32>(v3, 52) = 3;
          at<u32>(v3, 56) = 3;
          at<u16>(v3, 78) = 0;
          v21 = hiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (at<s16>(v3, 24) + 1170)));
          item_sub(v21);
          Se_On(0, 1, 0);
          mem<u16>(v5 + 158) = P(v21);
          mem<u32>(t->at<u32>(12) + 16) = 2;
          return kill_task(P(t));
        }
      }
      else if ( !mem<u8>(a1 + 26) )
      {
        b_make_target_list( mem<s16>(gc<u8>(0x803263E8) + 2 * (18 * hiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (mem<s16>(a1 + 48) + 1170))) + 15)), P(mem<u32>(G<s32>(0x805ABDF8) + 614712)));
        ++v3[2];
      }
LABEL_62:
      if ( v2 )
        a1 = P((u32)disp_item_menu(P(v3), P((u8*)v5), P(t)));
      if ( at<u16>(v3, 78) )
      {
        print_mes2(32, 24, 24, -1, -1, at<u64>(v3, 16), at<u16>(v3, 76), 5);
        return disp_sprite(0, 22, 540, 0xFFFFFFFF, 18, 6, nullptr);
      }
      return;
    case 5:
      if ( mem<u8>(a1 + 26) == 1 )
      {
        a1 = P((u32)mem<s16>(a1 + 84));
        if ( a1 == (u32)at<s16>(v3, 64) )
        {
          a1 = P((u32)2);
          v3[1] = 2;
          at<u16>(v3, 78) = 1;
        }
      }
      else if ( !mem<u8>(a1 + 26) )
      {
        mem<u16>(a1 + 88) = 24;
        a1 = P((u32)mem<u8>(a1 + 26));
        v3[2] = (u8)a1 + 1;
      }
      goto LABEL_62;
    case 6:
      v2 = 0;
      goto LABEL_62;
    case 10:
      if ( mem<s16>(a1 + 84) != mem<s16>(a1 + 88) )
        goto LABEL_62;
      mem<u32>(a1 + 56) = 3;
      mem<u32>(a1 + 60) = 3;
      mem<u32>(a1 + 64) = 3;
      mem<u32>(a1 + 68) = 3;
      mem<u32>(a1 + 72) = 3;
      mem<u32>(a1 + 76) = 3;
      mem<u32>(a1 + 80) = 3;
      mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
      return kill_task(P(a1));
    default:
      goto LABEL_62;
  }
}

// 80118B70 b_menu_z_hyper_task__FP7task_st
void b_menu_z_hyper_task(task_st* t) {
    u8* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s16 v7 = 0;
    s16 v8 = 0;
    s16 v9 = 0;
    u64 v10 = 0;

  v2 = P(&t->at<u8>(24));
  v3 = t->at<u32>(12);
  v4 = (s8)t->at<u8>(25);
  v5 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(G<s32>(0x805ABDF8) + 614712);
  if ( (s8)v4 == 1 )
  {
    ctrl_cursor(P(&t->at<u8>(48)), 0, 1);
    if ( (g_pad[0].trig & 0x200) != 0 )
    {
      mem<u32>(t->at<u32>(12) + 16) = 1;
      return kill_task(P(t));
    }
    if ( (g_pad[0].trig & 0x100) != 0 )
    {
      Se_On(0, 1, 0);
      mem<u16>(v3 + 180) = P(mem<u16>(&v2[2 * at<s16>(v2, 24) + 94]));
      mem<u32>(t->at<u32>(12) + 16) = 2;
      return kill_task(P(t));
    }
  }
  else if ( (s8)v4 < 1 && v4 >= 0 )
  {
    t->at<u16>(84) = 24;
    t->at<u16>(86) = 88;
    t->at<u16>(48) = 0;
    t->at<u16>(52) = 1;
    t->at<u16>(50) = 0;
    t->at<u16>(118) = P(mem<u16>(v5 + 2) + 83);
    if ( mem<u16>(v5 + 2) || !check_flag(1918) )
    {
      if ( mem<u16>(v5 + 2) == 1 && check_flag(1919) )
      {
        at<u16>(v2, 28) = 2;
        at<u16>(v2, 94) = 91;
        at<u16>(v2, 96) = P(mem<u16>(v5 + 2) + 83);
      }
    }
    else
    {
      at<u16>(v2, 28) = 2;
      at<u16>(v2, 94) = 90;
      at<u16>(v2, 96) = P(mem<u16>(v5 + 2) + 83);
    }
    at<u16>(v2, 30) = P(at<u16>(v2, 28));
    ++v2[1];
  }
  v7 = at<u16>(v2, 60) + 195;
  v8 = at<u16>(v2, 62) + 85;
  if ( at<u16>(v2, 28) == 1 )
  {
    disp_dic2( at<u16>(v2, 60) + 211, at<u16>(v2, 62) + 98, 6, at<s16>(v2, 94), 0, 255, 6, 24, 24);
    disp_sprite(v7, v8, 233, 0xFFFFFFFF, 18, 6, nullptr);
  }
  else
  {
    disp_dic2( at<u16>(v2, 60) + 211, at<u16>(v2, 62) + 98, 6, at<s16>(v2, 94), 0, 255, 6, 24, 24);
    disp_dic2(v7 + 16, v8 + 41, 6, at<s16>(v2, 96), 0, 255, 6, 24, 24);
    disp_sprite(v7, v8, 234, 0xFFFFFFFF, 18, 6, nullptr);
  }
  at<u16>(v2, 76) = 18;
  set_string_dic(14, 6, mem<s16>(&v2[2 * at<s16>(v2, 24) + 94]));
  at<u16>(v2, 90) += 5;
  if ( at<s16>(v2, 90) > 155 )
    at<u16>(v2, 90) = -155;
  v9 = at<u16>(v2, 90);
  if ( v9 < 0 )
    v9 = -v9;
  disp_sprite( v7 + 13, v8 + 28 * at<u16>(v2, 24) + 12, 630, (s16)(v9 + 100) | 0xFF000000, 18, 5, nullptr);
  v10 = name2id("battle");
  print_mes2(32, 24, 24, -1, -1, v10, at<u16>(v2, 76), 5);
  return disp_sprite(0, 22, 540, 0xFFFFFFFF, 18, 6, nullptr);
}

// 80118F28 b_menu_armor__FP7task_st
void b_menu_armor(task_st* t) {
    u8* v1 = nullptr;
    s32 v2 = 0;
    s32 v3 = 0;
    s16 v4 = 0;
    s16 v5 = 0;
    s16 v6 = 0;

  v1 = P(&t->at<u8>(24));
  v2 = t->at<u32>(12) + 24;
  v3 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(G<s32>(0x805ABDF8) + 614712);
  disp_main_menu( P(&t->at<u8>(24)), P((u8*)v2), P(t), P((u8*)v3));
  if ( v1[1] == 1 )
  {
    ctrl_cursor(P(v1 + 24), 0, 1);
    if ( (g_pad[0].trig & 0x200) != 0 )
    {
      at<u16>(v1, 74) = 0;
      v1[1] = 2;
      v1[2] = 0;
    }
    else if ( (g_pad[0].trig & 0x100) != 0 )
    {
      mem<u16>(v2 + 156) = P(mem<u16>(&v1[2 * at<s16>(v1, 24) + 94]));
      at<u16>(v1, 92) = 5;
      ++v1[1];
      Se_On(0, 1, 0);
    }
  }
  else if ( !v1[1] )
  {
    at<u16>(v1, 24) = 0;
    at<u16>(v1, 28) = 1;
    at<u16>(v1, 26) = 0;
    at<u16>(v1, 94) = P(mem<u16>(v3 + 2) + 83);
    if ( mem<u16>(v3 + 2) || !check_flag(1918) )
    {
      if ( mem<u16>(v3 + 2) == 1 && check_flag(1919) )
      {
        at<u16>(v1, 28) = 2;
        at<u16>(v1, 94) = 91;
        at<u16>(v1, 96) = P(mem<u16>(v3 + 2) + 83);
      }
    }
    else
    {
      at<u16>(v1, 28) = 2;
      at<u16>(v1, 94) = 90;
      at<u16>(v1, 96) = P(mem<u16>(v3 + 2) + 83);
    }
    at<u16>(v1, 30) = P(at<u16>(v1, 28));
    ++v1[1];
  }
  v4 = at<u16>(v1, 60) + 195;
  v5 = at<u16>(v1, 62) + 85;
  if ( at<u16>(v1, 28) == 1 )
  {
    disp_dic2( at<u16>(v1, 60) + 211, at<u16>(v1, 62) + 98, 6, at<s16>(v1, 94), 0, 255, 6, 24, 24);
    disp_sprite(v4, v5, 233, 0xFFFFFFFF, 18, 6, nullptr);
  }
  else
  {
    disp_dic2( at<u16>(v1, 60) + 211, at<u16>(v1, 62) + 98, 6, at<s16>(v1, 94), 0, 255, 6, 24, 24);
    disp_dic2(v4 + 16, v5 + 41, 6, at<s16>(v1, 96), 0, 255, 6, 24, 24);
    disp_sprite(v4, v5, 234, 0xFFFFFFFF, 18, 6, nullptr);
  }
  at<u16>(v1, 76) = 18;
  set_string_dic(14, 6, mem<s16>(&v1[2 * at<s16>(v1, 24) + 94]));
  at<u16>(v1, 90) += 5;
  if ( at<s16>(v1, 90) > 155 )
    at<u16>(v1, 90) = -155;
  v6 = at<u16>(v1, 90);
  if ( v6 < 0 )
    v6 = -v6;
  return disp_sprite( v4 + 13, v5 + 28 * at<u16>(v1, 24) + 12, 630, (s16)(v6 + 100) | 0xFF000000, 18, 5, nullptr);
}

// 80119284 disp_item_menu__FP11B_MENU_WORKP12_BATTLE_WORKP7task_st
s32 disp_item_menu(u8* a1, u8* a2, task_st* t) {
    u32 v4 = 0;
    s16 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    bool v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s16 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s16 v16 = 0;
    s16 v17 = 0;
    s32* v18 = nullptr;
    u8* v19 = nullptr;
    char* str__FPce = nullptr;
    s32 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    s32 v25 = 0;
    f64 v26 = 0;
    s32 v27 = 0;
    f64 v28 = 0;
    s32 v29 = 0;
    s32 v30 = 0;
    s16 v31 = 0;
    s16 v32 = 0;
    s32 v33 = 0;
    f64 v35 = 0;
    f64 v36 = 0;
    f64 v37 = 0;
    f64 v38 = 0;

  if ( at<u16>(a1, 74) == 2 )
  {
    at<u16>(a1, 88) += 5;
    if ( at<s16>(a1, 88) > 155 )
      at<u16>(a1, 88) = -155;
    v5 = at<u16>(a1, 88);
    if ( v5 < 0 )
      v5 = -v5;
    v4 = (s16)(v5 + 100) | 0xFF000000;
  }
  else
  {
    v4 = 0xFFFF;
  }
  v6 = at<s16>(a1, 64);
  v7 = at<s16>(a1, 60);
  v8 = at<s16>(a1, 72);
  v9 = v7 - v6;
  if ( v6 - v7 >= 0 )
    v9 = v6 - v7;
  if ( v9 >= v8 )
  {
    v10 = v7 <= v6;
    v6 = set_loword(v6, v7 + v8);
    if ( !v10 )
      v6 = set_loword(v6, v7 - v8);
  }
  at<u16>(a1, 60) = P(v6);
  v11 = at<s16>(a1, 28);
  if ( v11 > 8 )
    v11 = 8;
  v12 = 0;
  v13 = 0;
  while ( v12 < v11 )
  {
    v14 = 0;
    v15 = at<s16>(a1, 26) + v12;
    v16 = at<u16>(a1, 60) + 10;
    v17 = at<u16>(a1, 62) + v13 + 21;
    if ( !a1[v15 + 98] )
      v14 = 7;
    if ( v15 == at<s16>(a1, 24) )
      disp_sprite(at<u16>(a1, 60) + 7, at<u16>(a1, 62) + v13 + 20, 630, v4, 18, 5, nullptr);
    v18 = P(&(&g_frameCount)[v15]);
    v19 = P((u8*)v18 + 4682);
    if ( mem<u8>(reinterpret_cast<u8*>(v18) + 4682) )
    {
      disp_dic2(v16, v17, 3, mem<u16>(reinterpret_cast<u8*>(v18) + 4680), v14, 255, 5, 24, 24);
      str__FPce = P((char*)make_str("%2d", *v19));
      print_number_font(v16 + 225, v17, P(str__FPce), 0, 5);
    }
    v13 += 28;
    ++v12;
  }
  if ( at<s16>(a1, 28) > 0 )
  {
    if ( byte2(mem<s32>(gc<u8>(0x804A2060) + 4 * (at<s16>(a1, 24) + 1170))) )
    {
      at<u16>(a1, 78) = 1;
      { u64 id_ = name2id("caption"); v21 = (u32)(id_ >> 32); v22 = (u32)id_; }
      at<u32>(a1, 20) = P(v22);
      at<u32>(a1, 16) = P(v21);
      at<u16>(a1, 76) = P(b_get_item_caption(mem<u16>((u32)((gc<u8>(0x804A32A8))) + 2 * (2 * at<s16>(a1, 24)))));
      b_set_item_caption_string(mem<u16>((u32)((gc<u8>(0x804A32A8))) + 2 * (2 * at<s16>(a1, 24))));
    }
    else
    {
      at<u16>(a1, 78) = 0;
    }
  }
  v23 = at<s16>(a1, 28);
  v24 = at<s16>(a1, 30);
  v25 = at<s16>(a1, 62) + 23;
  if ( v23 > v24 )
  {
    v35 = v24 ^ 0x80000000;
    v37 = v23 ^ 0x80000000;
    v26 = (f32)((f32)((f64)(s32)(((u32)(s64)(v35)) ^ 0x80000000)) / (f32)((f64)(s32)(((u32)(s64)(v37)) ^ 0x80000000)));
  }
  else
  {
    v26 = 1.0f;
  }
  if ( v23 > v24 )
  {
    v27 = at<s16>(a1, 26);
    if ( (u16)v27 )
    {
      v38 = v23 ^ 0x80000000;
      v28 = (f32)((f32)((f64)(s32)(v27)) / (f32)((f64)(s32)(((u32)(s64)(v38)) ^ 0x80000000)));
    }
    else
    {
      v28 = 0.0f;
    }
    v36 = v25 ^ 0x80000000;
    v25 = (s32)(f32)ppc_fmadds(206.0f, (f32)v28, (f32)((f64)(s32)(((u32)(s64)(v36)) ^ 0x80000000)));
  }
  disp_panel( at<u16>(a1, 60) + 283, v25, at<u16>(a1, 60) + 291, v25 + (s32)(f32)(206.0f * (f32)v26) + 1, 0xC1C1C1FF, 18, 4);
  v29 = 0;
  v30 = 0;
  v31 = at<u16>(a1, 60) + 283;
  v32 = at<u16>(a1, 62) + 23;
  while ( v29 < at<s16>(a1, 28) / at<s16>(a1, 30) )
  {
    v33 = byte2(mem<s32>(gc<u8>(0x804A2060) + 4 * (v30 + 1170))) != 0;
    if ( byte2(mem<s32>(gc<u8>(0x804A2060) + 4 * (v30 + 1171))) )
      ++v33;
    if ( byte2(mem<s32>(gc<u8>(0x804A2060) + 4 * (v30 + 1172))) )
      ++v33;
    if ( byte2(mem<s32>(gc<u8>(0x804A2060) + 4 * (v30 + 1173))) )
      ++v33;
    if ( byte2(mem<s32>(gc<u8>(0x804A2060) + 4 * (v30 + 1174))) )
      ++v33;
    if ( byte2(mem<s32>(gc<u8>(0x804A2060) + 4 * (v30 + 1175))) )
      ++v33;
    if ( byte2(mem<s32>(gc<u8>(0x804A2060) + 4 * (v30 + 1176))) )
      ++v33;
    if ( byte2(mem<s32>(gc<u8>(0x804A2060) + 4 * (v30 + 1177))) )
      ++v33;
    if ( v33 > 0 )
      disp_panel(v31, v32, v31 + 7, v32 + 49, 0xC94A00FF, 18, 4);
    v30 += 8;
    v32 += 51;
    ++v29;
  }
  disp_panel( at<u16>(a1, 60) + 283, at<u16>(a1, 62) + 23, at<u16>(a1, 60) + 291, at<u16>(a1, 62) + 230, 0x14912FFu, 18, 4);
  disp_sprite(at<u16>(a1, 60) + 25, at<u16>(a1, 62), 575, 0xFFFFFFFF, 18, 6, nullptr);
  { disp_sprite(at<u16>(a1, 60), at<u16>(a1, 62), 601, 0xFFFFFFFF, 18, 6, nullptr); return 0; }
}

// 801197AC b_menu_item__FP7task_st
void b_menu_item(task_st* t) {
    s32 v2 = 0;
    u8* v3 = nullptr;
    s32 v4 = 0;
    s32 result = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32* v8 = nullptr;
    bool v9 = 0;
    u16* v10 = nullptr;
    s32 v11 = 0;
    char v12 = 0;
    s32 i = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 j = 0;
    char v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    u16 v20 = 0;

  v2 = 1;
  v3 = P(&t->at<u8>(24));
  v4 = t->at<u8>(25);
  result = t->at<u32>(12);
  v6 = result + 24;
  switch ( (s8)v4 )
  {
    case 0:
      at<u16>(v3, 60) = -400;
      at<u16>(v3, 62) = 80;
      at<u16>(v3, 64) = 24;
      at<u16>(v3, 72) = 30;
      at<u16>(v3, 84) = 0;
      at<u16>(v3, 24) = 0;
      at<u16>(v3, 28) = 32;
      at<u16>(v3, 26) = 0;
      at<u16>(v3, 30) = 8;
      b_item_check();
      v7 = 0;
      v8 = P(&g_frameCount);
      while ( v7 < at<s16>(v3, 28) )
      {
        if ( mem<u8>(reinterpret_cast<u8*>(v8) + 4682) )
        {
          v10 = P((gc<u8>(0x803263E8) + 2 * (18 * mem<u16>(reinterpret_cast<u8*>(v8) + 4680))));
          if ( (mem<u16>(v10 + (8)) & 2) != 0 )
          {
            if ( mem<u16>(v10 + (15)) == 10 )
            {
              v9 = (mem<u16>(G<s32>(0x805ABDF8)) & 0x11) == 17;
              if ( (mem<u16>(G<s32>(0x805ABDF8) + 43896) & 0x11) == 0x11 )
                v9 = 1;
              if ( (mem<u16>(G<s32>(0x805ABDF8) + 87792) & 0x11) == 0x11 )
                v9 = 1;
            }
            else
            {
              v9 = 1;
            }
          }
          else
          {
            v9 = 0;
          }
        }
        else
        {
          v9 = 0;
        }
        ++v8;
        v3[v7 + 98] = v9;
        ++v7;
      }
      ++v3[1];
      break;
    case 1:
      result = at<s16>(v3, 60);
      if ( result == at<s16>(v3, 64) )
      {
        if ( at<s16>(v3, 28) > 0 )
          at<u16>(v3, 78) = 1;
        ++v3[1];
      }
      break;
    case 2:
      ctrl_cursor(P(v3 + 24), 1, 1);
      result = (u16)g_pad[0].trig;
      if ( (g_pad[0].trig & 0x200) != 0 )
      {
        result = 0;
        at<u16>(v3, 64) = -400;
        at<u16>(v3, 78) = 0;
        v3[1] = 10;
      }
      else if ( (g_pad[0].trig & 0x100) != 0 )
      {
        if ( v3[at<s16>(v3, 24) + 98] && at<s16>(v3, 28) > 0 )
        {
          at<u16>(v3, 60) = -400;
          at<u16>(v3, 64) = -400;
          Se_On(0, 1, 0);
          result = v3[1] + 1;
          v3[1] = result;
          v3[2] = 0;
        }
        else
        {
          Se_On(0, 3, 0);
        }
      }
      break;
    case 3:
      result = at<s16>(v3, 60);
      if ( result == at<s16>(v3, 64) )
      {
        result = v4 + 1;
        v3[1] = v4 + 1;
        v2 = 0;
        v3[2] = 0;
      }
      break;
    case 4:
      v2 = 0;
      if ( v3[2] == 1 )
      {
        b_target_select();
        v11 = 0;
        at<u32>(v3, 32) = 0;
        at<u32>(v3, 36) = 0;
        at<u32>(v3, 40) = 0;
        at<u32>(v3, 44) = 0;
        at<u32>(v3, 48) = 0;
        at<u32>(v3, 52) = 0;
        at<u32>(v3, 56) = 0;
        while ( 1 )
        {
          v12 = mem<u8>(G<s32>(0x805ABDF8) + 7 * mem<s8>(G<s32>(0x805ABDF8) + 614824) + v11 + 614826);
          if ( v12 == -1 )
            break;
          ++v11;
          mem<u32>(&v3[4 * v12 + 32]) = 1;
        }
        for ( i = 0; i < 8; ++i )
        {
          v14 = 0;
          v15 = 0;
          for ( j = G<s32>(0x805ABDF8) + 7 * mem<s8>(G<s32>(0x805ABDF8) + 614824); mem<s8>(j + 614826) != -1; ++j )
          {
            if ( mem<s8>(G<s32>(0x805ABDF8) + i + 1921568) == mem<s8>(G<s32>(0x805ABDF8) + 7 * mem<s8>(G<s32>(0x805ABDF8) + 614824) + v15 + 614826) )
              v14 = 1;
            ++v15;
          }
          if ( v14 )
            xorder_cursor_disp(i);
        }
        result = (u16)g_pad[0].trig;
        if ( (g_pad[0].trig & 0x200) != 0 )
        {
          at<u32>(v3, 32) = 0;
          at<u32>(v3, 36) = 0;
          at<u32>(v3, 40) = 0;
          at<u32>(v3, 44) = 0;
          at<u32>(v3, 48) = 0;
          at<u32>(v3, 52) = 0;
          at<u32>(v3, 56) = 0;
          b_make_target_list(1, P(mem<u32>(G<s32>(0x805ABDF8) + 614712)));
          v17 = 0;
          v18 = G<s32>(0x805ABDF8);
          v19 = mem<s8>(G<s32>(0x805ABDF8) + 614825);
          if ( v19 > 0 )
          {
            while ( mem<s8>(v18 + 614826) != mem<u32>(G<s32>(0x805ABDF8) + 614716) )
            {
              v18 += 7;
              ++v17;
              if ( !--v19 )
                goto LABEL_49;
            }
            mem<u8>(G<s32>(0x805ABDF8) + 614824) = P(v17);
          }
LABEL_49:
          result = v3[1] + 1;
          v3[1] = result;
          v3[2] = 0;
        }
        else if ( (g_pad[0].trig & 0x100) != 0 )
        {
          at<u16>(v3, 78) = 0;
          v20 = hiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (at<s16>(v3, 24) + 1170)));
          item_sub(v20);
          Se_On(0, 1, 0);
          at<u16>(v3, 92) = P(at<u16>(v3, 82) + 2);
          mem<u16>(v6 + 158) = P(v20);
          result = v3[1] + 2;
          v3[1] = result;
          v3[2] = 0;
        }
      }
      else if ( !v3[2] )
      {
        b_make_target_list( mem<s16>(gc<u8>(0x803263E8) + 2 * (18 * hiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (at<s16>(v3, 24) + 1170))) + 15)), P(mem<u32>(G<s32>(0x805ABDF8) + 614712)));
        ++v3[2];
      }
      break;
    case 5:
      if ( v3[2] == 1 )
      {
        result = at<s16>(v3, 60);
        if ( result == at<s16>(v3, 64) )
        {
          result = 2;
          v3[1] = 2;
          at<u16>(v3, 78) = 1;
        }
      }
      else if ( !v3[2] )
      {
        at<u16>(v3, 64) = 24;
        ++v3[2];
      }
      break;
    case 6:
      v2 = 0;
      break;
    case 10:
      result = at<s16>(v3, 60);
      if ( result == at<s16>(v3, 64) )
      {
        at<u16>(v3, 74) = 0;
        v3[1] = 0;
        v3[2] = 0;
      }
      break;
    default:
      break;
  }
  if ( v2 )
    { disp_item_menu(P(v3), P((u8*)v6), P(t)); return; }
  return;
}

// 80119D64 b_menu_sub_tank__FP7task_st
void b_menu_sub_tank(task_st* t) {
    u8* v1 = nullptr;
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    u32* v5 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 k = 0;
    char v11 = 0;
    s32 v12 = 0;
    char v13 = 0;
    s32 i = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 j = 0;
    char v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;
    u32 v22 = 0;
    s16 v23 = 0;
    s32 v24 = 0;
    s32 v25 = 0;
    s32 v26 = 0;
    s32 v27 = 0;
    bool v28 = 0;
    s32 v29 = 0;
    u32* v30 = nullptr;
    s32 v31 = 0;
    s32 v32 = 0;
    s32 v33 = 0;
    s32 v34 = 0;
    s32 v35 = 0;
    s32 v36 = 0;
    s32 v37 = 0;
    u64 v38 = 0;
    u32 a1 = reinterpret_cast<u32>(t);

  v1 = P(a1 + 24);
  v2 = 1;
  v3 = mem<u8>(a1 + 25);
  v4 = mem<u32>(a1 + 12);
  switch ( (s8)v3 )
  {
    case 0:
      mem<u16>(a1 + 84) = -400;
      v5 = P((gc<u8>(0x80335918)));
      mem<u16>(a1 + 86) = 88;
      mem<u16>(a1 + 88) = 24;
      v6 = 0;
      mem<u16>(a1 + 96) = 30;
      mem<u16>(a1 + 110) = 6;
      mem<u16>(a1 + 108) = 0;
      while ( v6 < mem<s16>(a1 + 110) )
      {
        v7 = mem<u32>(v5 + (11));
        v5 += 9;
        v1[v6 + 98] = mem<s16>(gc<u8>(0x804A329E)) >= v7;
        ++v6;
      }
      a1 = P((u32)mem<u8>(a1 + 25));
      v1[1] = (u8)a1 + 1;
      break;
    case 1:
      a1 = P((u32)mem<s16>(a1 + 84));
      if ( a1 == (u32)at<s16>(v1, 64) )
      {
        mem<u32>(G<s32>(0x805ABDF8) + 1921548) = 1;
        at<u16>(v1, 78) = 1;
        ++v1[1];
      }
      break;
    case 2:
      mem<u16>(a1 + 104) = P(mem<u16>(a1 + 108));
      if ( (g_pad[0].repeat & 8) != 0 )
        --mem<u16>(a1 + 108);
      if ( (g_pad[0].repeat & 4) != 0 )
        ++mem<u16>(a1 + 108);
      if ( mem<s16>(a1 + 108) < 0 )
        mem<u16>(a1 + 108) = P(mem<u16>(a1 + 110) - 1);
      if ( mem<s16>(a1 + 108) >= mem<s16>(a1 + 110) )
        mem<u16>(a1 + 108) = 0;
      if ( mem<s16>(a1 + 104) != mem<s16>(a1 + 108) )
        Se_On(0, 0, 0);
      a1 = P((u32)(u16)g_pad[0].trig);
      if ( (g_pad[0].trig & 0x200) != 0 )
      {
        a1 = 0;
        at<u16>(v1, 64) = -400;
        at<u16>(v1, 78) = 0;
        v1[1] = 10;
      }
      else if ( (g_pad[0].trig & 0x100) != 0 )
      {
        if ( v1[at<s16>(v1, 84) + 98] )
        {
          at<u16>(v1, 60) = -400;
          at<u16>(v1, 64) = -400;
          at<u16>(v1, 66) = -200;
          at<u16>(v1, 70) = -200;
          Se_On(0, 1, 0);
          a1 = P((u32)(v1[1] + 1));
          v1[1] = (u8)a1;
          v1[2] = 0;
        }
        else
        {
          Se_On(0, 3, 0);
        }
      }
      break;
    case 3:
      a1 = P((u32)mem<s16>(a1 + 84));
      if ( a1 == (u32)at<s16>(v1, 64) )
      {
        a1 = P((u32)(v3 + 1));
        v1[1] = v3 + 1;
        v2 = 0;
        v1[2] = 0;
      }
      break;
    case 4:
      v2 = 0;
      if ( mem<u8>(a1 + 26) == 1 )
      {
        b_target_select();
        v12 = 0;
        at<u32>(v1, 32) = 0;
        at<u32>(v1, 36) = 0;
        at<u32>(v1, 40) = 0;
        at<u32>(v1, 44) = 0;
        at<u32>(v1, 48) = 0;
        at<u32>(v1, 52) = 0;
        at<u32>(v1, 56) = 0;
        while ( 1 )
        {
          v13 = mem<u8>(G<s32>(0x805ABDF8) + 7 * mem<s8>(G<s32>(0x805ABDF8) + 614824) + v12 + 614826);
          if ( v13 == -1 )
            break;
          ++v12;
          mem<u32>(&v1[4 * v13 + 32]) = 1;
        }
        for ( i = 0; i < 8; ++i )
        {
          v15 = 0;
          v16 = 0;
          for ( j = G<s32>(0x805ABDF8) + 7 * mem<s8>(G<s32>(0x805ABDF8) + 614824); mem<s8>(j + 614826) != -1; ++j )
          {
            if ( mem<s8>(G<s32>(0x805ABDF8) + i + 1921568) == mem<s8>(G<s32>(0x805ABDF8) + 7 * mem<s8>(G<s32>(0x805ABDF8) + 614824) + v16 + 614826) )
              v15 = 1;
            ++v16;
          }
          if ( v15 )
            xorder_cursor_disp(i);
        }
        a1 = P((u32)(u16)g_pad[0].trig);
        if ( (g_pad[0].trig & 0x200) != 0 )
        {
          at<u32>(v1, 32) = 0;
          at<u32>(v1, 36) = 0;
          at<u32>(v1, 40) = 0;
          at<u32>(v1, 44) = 0;
          at<u32>(v1, 48) = 0;
          at<u32>(v1, 52) = 0;
          at<u32>(v1, 56) = 0;
          b_make_target_list(1, P(mem<u32>(G<s32>(0x805ABDF8) + 614712)));
          v18 = 0;
          v19 = G<s32>(0x805ABDF8);
          v20 = mem<s8>(G<s32>(0x805ABDF8) + 614825);
          if ( v20 > 0 )
          {
            while ( mem<s8>(v19 + 614826) != mem<u32>(G<s32>(0x805ABDF8) + 614716) )
            {
              v19 += 7;
              ++v18;
              if ( !--v20 )
                goto LABEL_54;
            }
            mem<u8>(G<s32>(0x805ABDF8) + 614824) = P(v18);
          }
LABEL_54:
          a1 = P((u32)(v1[1] + 1));
          v1[1] = (u8)a1;
          v1[2] = 0;
        }
        else if ( (g_pad[0].trig & 0x100) != 0 )
        {
          at<u16>(v1, 78) = 0;
          v21 = mem<s16>(gc<u8>(0x804A329E)) - mem<s32>(gc<u8>(0x80335918) + 4 * (9 * at<s16>(v1, 84) + 11));
          mem<s16>(gc<u8>(0x804A329E)) -= hiword(mem<s32>(gc<u8>(0x80335918) + 4 * (9 * at<s16>(v1, 84) + 11)));
          if ( (v21 & 0x8000u) != 0 )
            mem<s16>(gc<u8>(0x804A329E)) = 0;
          Se_On(0, 1, 0);
          at<u16>(v1, 92) = P(at<u16>(v1, 82) + 2);
          mem<u16>(v4 + 182) = P(at<u16>(v1, 84) + 1);
          a1 = P((u32)(v1[1] + 2));
          v1[1] = (u8)a1;
          v1[2] = 0;
        }
      }
      else if ( !mem<u8>(a1 + 26) )
      {
        b_make_target_list( loword(mem<s32>(gc<u8>(0x80335918) + 4 * (9 * mem<s16>(a1 + 108) + 15))), P(mem<u32>(G<s32>(0x805ABDF8) + 614712)));
        v8 = 0;
        v9 = 0;
        while ( v8 < mem<s8>(G<s32>(0x805ABDF8) + 614825) )
        {
          for ( k = G<s32>(0x805ABDF8) + v9; ; ++k )
          {
            v11 = mem<u8>(k + 614826);
            if ( v11 == -1 )
              break;
            if ( v11 == mem<u32>(G<s32>(0x805ABDF8) + 614712) )
            {
              mem<u8>(G<s32>(0x805ABDF8) + 614824) = P(v8);
              break;
            }
          }
          v9 += 7;
          ++v8;
        }
        ++v1[2];
      }
      break;
    case 5:
      if ( mem<u8>(a1 + 26) == 1 )
      {
        a1 = P((u32)mem<s16>(a1 + 84));
        if ( a1 == (u32)at<s16>(v1, 64) )
        {
          a1 = P((u32)2);
          v1[1] = 2;
          at<u16>(v1, 78) = 1;
        }
      }
      else if ( !mem<u8>(a1 + 26) )
      {
        mem<u16>(a1 + 88) = 24;
        mem<u16>(a1 + 94) = 24;
        a1 = P((u32)mem<u8>(a1 + 26));
        v1[2] = (u8)a1 + 1;
      }
      break;
    case 6:
      v2 = 0;
      break;
    case 10:
      a1 = P((u32)mem<s16>(a1 + 84));
      if ( a1 == (u32)at<s16>(v1, 64) )
      {
        a1 = P((u32)(G<s32>(0x805ABDF8) + 1900544));
        mem<u32>(G<s32>(0x805ABDF8) + 1921548) = 0;
        at<u16>(v1, 74) = 0;
        v1[1] = 0;
        v1[2] = 0;
      }
      break;
    default:
      break;
  }
  if ( v2 )
  {
    if ( at<u16>(v1, 74) == 1 )
    {
      at<u16>(v1, 88) += 5;
      if ( at<s16>(v1, 88) > 155 )
        at<u16>(v1, 88) = -155;
      v23 = at<u16>(v1, 88);
      if ( v23 < 0 )
        v23 = -v23;
      v22 = (s16)(v23 + 100) | 0xFF000000;
    }
    else
    {
      v22 = 0xFFFF;
    }
    v24 = at<s16>(v1, 64);
    v25 = at<s16>(v1, 60);
    v26 = at<s16>(v1, 72);
    v27 = v25 - v24;
    if ( v24 - v25 >= 0 )
      v27 = v24 - v25;
    if ( v27 >= v26 )
    {
      v28 = v25 <= v24;
      v24 = set_loword(v24, v25 + v26);
      if ( !v28 )
        v24 = set_loword(v24, v25 - v26);
    }
    v29 = 0;
    at<u16>(v1, 60) = P(v24);
    v30 = P((gc<u8>(0x80335918)));
    v31 = 0;
    while ( v29 < at<s16>(v1, 86) )
    {
      v32 = 0;
      v33 = at<s16>(v1, 60) + 10;
      v34 = at<s16>(v1, 62) + v31 + 31;
      if ( !v1[v29 + 98] )
        v32 = 7;
      if ( v29 == at<s16>(v1, 84) )
        disp_sprite(at<u16>(v1, 60) + 7, at<u16>(v1, 62) + v31 + 29, 630, v22, 18, 5, nullptr);
      disp_dic2(v33, v34, 6, v29 + 1, v32, 255, 5, 24, 24);
      b_disp_menu_num(v33 + 242, v34 + 5, 3, P(mem<u32>(v30 + (11))), 0xFFFFFFFF, 18, 5);
      v31 += 28;
      v30 += 9;
      ++v29;
    }
    { u64 id_ = name2id("caption"); v35 = (u32)(id_ >> 32); v36 = (u32)id_; }
    at<u32>(v1, 20) = P(v36);
    at<u32>(v1, 16) = P(v35);
    at<u16>(v1, 76) = P(b_get_waza_caption(at<s16>(v1, 84) + 1));
    b_set_waza_caption_string(at<s16>(v1, 84) + 1);
    v37 = 4 * g_language;
    v38 = name2id("subgamen");
    disp_mes( at<u16>(v1, 60) + mem<u16>((char*)(gc<u8>(0x80327AE0)) + v37), at<u16>(v1, 62) + mem<u16>((char*)(gc<u8>(0x80327AE0)) + v37 + 2), v38, 151, 0, 255, 6);
    return disp_sprite2( at<u16>(v1, 60), at<u16>(v1, 62), P((gc<u8>(0x80327AB0))), 0xFFFFFFFF, 18, 6);
  }
  return;
}

// 8011A598 disp_main_menu__FP11B_MENU_WORKP12_BATTLE_WORKP7task_stP11BTL_FIGHTER
s32 disp_main_menu(u8* a1, u8* a2, task_st* t, u8* a4) {
    u32 v7 = 0;
    s16 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    bool v13 = 0;
    s16* v14 = nullptr;
    s32 v15 = 0;
    s16 v16 = 0;
    s16 v17 = 0;
    s16 v18 = 0;
    s16 v19 = 0;
    u64 v20 = 0;
    u64 v21 = 0;
    s32 v22 = 0;

  if ( at<u16>(a1, 74) )
  {
    v7 = 0xFFFF;
  }
  else
  {
    at<u16>(a1, 88) += 5;
    if ( at<s16>(a1, 88) > 155 )
      at<u16>(a1, 88) = -155;
    v8 = at<u16>(a1, 88);
    if ( v8 < 0 )
      v8 = -v8;
    v7 = (s16)(v8 + 100) | 0xFF000000;
  }
  v9 = at<s16>(a1, 64);
  v10 = at<s16>(a1, 60);
  v11 = at<s16>(a1, 72);
  v12 = v10 - v9;
  if ( v9 - v10 >= 0 )
    v12 = v9 - v10;
  if ( v12 >= v11 )
  {
    v13 = v10 <= v9;
    v9 = set_loword(v9, v10 + v11);
    if ( !v13 )
      v9 = set_loword(v9, v10 - v11);
  }
  at<u16>(a1, 60) = P(v9);
  v14 = P((s16*)(gc<u8>(0x80327AD4)));
  v15 = 0;
  v16 = 0;
  while ( v15 < at<s16>(a1, 86) )
  {
    v17 = 0;
    v18 = at<u16>(a1, 60) + 7;
    v19 = at<u16>(a1, 62) + v16 + 14;
    if ( !a1[v15 + 98] )
      v17 = 7;
    if ( v15 == at<s16>(a1, 82) )
      disp_sprite(at<u16>(a1, 60) + 4, at<u16>(a1, 62) + v16 + 11, 232, v7, 18, 5, nullptr);
    if ( v15 == 3 && mem<u32>(G<s32>(0x805ABDF8) + 43896 * mem<u32>(G<s32>(0x805ABDF8) + 614712) + 584) )
    {
      v20 = name2id("battle");
      disp_mes2(v18, v19, v20, 4, v17, 255, 5, 24, 24);
    }
    else
    {
      v21 = name2id("battle");
      disp_mes2(v18, v19, v21, mem<s16>(v14), v17, 255, 5, 24, 24);
    }
    if ( !at<u16>(a1, 74) )
    {
      v22 = at<s16>(a1, 82);
      if ( v22 == 3 )
      {
        if ( at<u32>(a4, 584) )
        {
          if ( a1[101] == 1 )
            at<u16>(a1, 76) = 12;
          else
            at<u16>(a1, 76) = 32;
        }
        else if ( a1[101] == 1 )
        {
          set_string_num(3, at<u32>(a4, 588));
          at<u16>(a1, 76) = 11;
        }
        else if ( at<u16>(a2, 152) )
        {
          at<u16>(a1, 76) = 33;
        }
        else
        {
          at<u16>(a1, 76) = 15;
        }
      }
      else if ( v22 >= 3 )
      {
        if ( v22 == 5 )
        {
          at<u16>(a1, 76) = 17;
        }
        else if ( v22 < 5 )
        {
          if ( a1[v22 + 98] )
            at<u16>(a1, 76) = 14;
          else
            at<u16>(a1, 76) = 16;
        }
      }
      else if ( v22 == 1 )
      {
        at<u16>(a1, 76) = 10;
      }
      else if ( v22 >= 1 )
      {
        at<u16>(a1, 76) = 13;
      }
      else if ( v22 >= 0 )
      {
        at<u16>(a1, 76) = 9;
      }
    }
    v16 += 28;
    ++v14;
    ++v15;
  }
  { disp_sprite(at<u16>(a1, 60), at<u16>(a1, 62), 231, 0xFFFFFFFF, 18, 6, nullptr); return 0; }
}

// 8011A8BC b_menu_main__FP7task_st
void b_menu_main(task_st* t) {
    bool v1 = 0;
    u8* v3 = nullptr;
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

  v3 = P(&t->at<u8>(24));
  v4 = (s8)t->at<u8>(25);
  v5 = t->at<u32>(12) + 24;
  v6 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(G<s32>(0x805ABDF8) + 614712);
  if ( (s8)v4 == 3 )
  {
    v14 = t->at<s16>(106);
    if ( v14 == 2 )
      goto LABEL_75;
    if ( v14 < 2 )
    {
      if ( t->at<u16>(106) )
      {
        if ( v14 >= 0 )
        {
          if ( t->at<u8>(26) == 1 )
          {
            if ( t->at<s16>(84) == t->at<s16>(88) )
            {
              t->at<u16>(98) = 2;
              t->at<u8>(25) = 0;
              t->at<u8>(26) = 0;
            }
          }
          else if ( !t->at<u8>(26) )
          {
            t->at<u16>(102) = 0;
            t->at<u16>(88) = -200;
            t->at<u16>(94) = -200;
            ++t->at<u8>(26);
          }
        }
      }
      else if ( t->at<u8>(26) == 1 )
      {
        if ( t->at<s16>(84) == t->at<s16>(88) )
        {
          t->at<u16>(98) = 1;
          t->at<u8>(25) = 0;
          t->at<u8>(26) = 0;
        }
      }
      else if ( !t->at<u8>(26) )
      {
        t->at<u16>(102) = 0;
        t->at<u16>(88) = -200;
        ++t->at<u8>(26);
      }
      { disp_main_menu( P(v3), P((u8*)v5), P(t), P((u8*)v6)); return; }
    }
    if ( v14 >= 6 )
      { disp_main_menu( P(v3), P((u8*)v5), P(t), P((u8*)v6)); return; }
    if ( v14 >= 4 )
    {
LABEL_75:
      if ( t->at<u8>(26) == 1 )
      {
        if ( t->at<s16>(84) == t->at<s16>(88) )
        {
          t->at<u16>(116) = P(v14 + 2);
          ++t->at<u8>(26);
        }
      }
      else if ( !t->at<u8>(26) )
      {
        t->at<u16>(88) = -200;
        t->at<u16>(94) = -200;
        t->at<u16>(102) = 0;
        ++t->at<u8>(26);
      }
    }
    else if ( mem<u32>(v6 + 584) )
    {
      if ( t->at<u8>(26) == 1 )
      {
        if ( t->at<s16>(84) == t->at<s16>(88) )
        {
          t->at<u16>(116) = 8;
          ++t->at<u8>(26);
        }
      }
      else if ( !t->at<u8>(26) )
      {
        t->at<u16>(88) = -200;
        t->at<u16>(94) = -200;
        t->at<u16>(102) = 0;
        ++t->at<u8>(26);
      }
    }
    else
    {
      t->at<u16>(98) = 3;
      t->at<u8>(25) = 0;
      t->at<u8>(26) = 0;
    }
  }
  else if ( (s8)v4 >= 3 )
  {
    if ( v4 == 10 && t->at<s16>(84) == t->at<s16>(88) )
      t->at<u16>(116) = 1;
  }
  else if ( v4 == 1 )
  {
    if ( t->at<s16>(84) == t->at<s16>(88) )
    {
      t->at<u16>(102) = 1;
      ++t->at<u8>(25);
    }
  }
  else if ( v4 >= 1 )
  {
    t->at<u16>(104) = P(t->at<u16>(106));
    if ( (g_pad[0].repeat & 8) != 0 )
      --t->at<u16>(106);
    if ( (g_pad[0].repeat & 4) != 0 )
      ++t->at<u16>(106);
    if ( t->at<s16>(106) < 0 )
      t->at<u16>(106) = P(t->at<u16>(110) - 1);
    if ( t->at<s16>(106) >= t->at<s16>(110) )
      t->at<u16>(106) = 0;
    if ( t->at<s16>(104) != t->at<s16>(106) )
    {
      Se_On(0, 0, 0);
      v13 = mem<s16>(gc<u8>(0x80327AC8) + 2 * (at<s16>(v3, 82)));
      if ( (s16)v13 > 0 )
      {
        mem<u32>(G<s32>(0x805ABDF8) + 614876) = P(v13);
        b_speed_reel_cheange_req();
      }
    }
    if ( (g_pad[0].trig & 0x200) != 0 )
    {
      at<u16>(v3, 64) = -200;
      at<u16>(v3, 70) = -200;
      at<u16>(v3, 78) = 0;
      v3[1] = 10;
    }
    else if ( (g_pad[0].trig & 0x100) != 0 )
    {
      if ( v3[at<s16>(v3, 82) + 98] )
      {
        Se_On(0, 1, 0);
        ++v3[1];
        v3[2] = 0;
      }
      else
      {
        Se_On(0, 3, 0);
      }
    }
  }
  else if ( v4 >= 0 )
  {
    { u64 id_ = name2id("battle"); v7 = (u32)(id_ >> 32); v8 = (u32)id_; }
    at<u32>(v3, 20) = P(v8);
    at<u32>(v3, 16) = P(v7);
    at<u16>(v3, 60) = -200;
    at<u16>(v3, 62) = 88;
    at<u16>(v3, 64) = 24;
    at<u16>(v3, 72) = 20;
    if ( at<u16>(v3, 66) != 24 )
    {
      at<u16>(v3, 66) = P(at<u16>(v3, 60));
      at<u16>(v3, 68) = 296;
      at<u16>(v3, 70) = 24;
    }
    v9 = 0;
    at<u16>(v3, 86) = 6;
    while ( v9 < at<s16>(v3, 86) )
    {
      if ( v9 == 3 )
      {
        v1 = !mem<u16>(v5 + 152) && !mem<u16>(v5 + 154) && mem<u32>(v6 + 588) != 0;
      }
      else if ( v9 >= 3 )
      {
        if ( v9 == 5 )
        {
          v1 = 0;
          v10 = 0;
          v11 = 0;
          while ( !b_life_check(v10) || !pl_fm_equip_check(mem<s16>(G<s32>(0x805ABDF8) + v11 + 2), 79) )
          {
            ++v10;
            v11 += 43896;
            if ( v10 >= 3 )
              goto LABEL_33;
          }
          v1 = 1;
        }
        else if ( v9 < 5 )
        {
          v1 = (mem<u16>(G<s32>(0x805ABDF8) + 614552) & 1) == 0;
        }
      }
      else if ( v9 == 1 )
      {
        v1 = 1;
      }
      else if ( v9 >= 1 )
      {
        v1 = 1;
      }
      else if ( v9 >= 0 )
      {
        v1 = 1;
      }
LABEL_33:
      v3[v9 + 98] = challenge_battle_row(v9, v1);  // port: challenge runs
      ++v9;
    }
    v12 = mem<s16>(gc<u8>(0x80327AC8) + 2 * (at<s16>(v3, 82)));
    if ( (s16)v12 > 0 )
    {
      mem<u32>(G<s32>(0x805ABDF8) + 614876) = P(v12);
      b_speed_reel_cheange_req();
    }
    ++v3[1];
  }
  { disp_main_menu( P(v3), P((u8*)v5), P(t), P((u8*)v6)); return; }
}

// 8011AEA0 b_menu_task__FP7task_st
void b_menu_task(task_st* t) {
    alignas(8) u8 frame_[64] = {};  // original stack layout
    f32& v16 = *reinterpret_cast<f32*>(frame_ + 16);
    f32& v17 = *reinterpret_cast<f32*>(frame_ + 20);
    f32 (&v18)[5] = *reinterpret_cast<f32 (*)[5]>(frame_ + 24);
    u8* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    u8* v5 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    bool v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = P(a1 + 24);
  if ( mem<u8>(a1 + 24) == 1 )
  {
    v7 = mem<s16>(a1 + 98);
    if ( v7 == 2 )
    {
      b_menu_item(P(a1));
    }
    else if ( v7 >= 2 )
    {
      if ( v7 < 4 )
        b_menu_armor(P(a1));
    }
    else if ( mem<u16>(a1 + 98) )
    {
      if ( v7 >= 0 )
        b_menu_sub_tank(P(a1));
    }
    else
    {
      b_menu_main(P(a1));
    }
    if ( at<u16>(v2, 92) )
    {
      if ( at<u32>(v2, 32) != 2 )
        at<u32>(v2, 32) = 3;
      if ( at<u32>(v2, 36) != 2 )
        at<u32>(v2, 36) = 3;
      if ( at<u32>(v2, 40) != 2 )
        at<u32>(v2, 40) = 3;
      if ( at<u32>(v2, 44) != 2 )
        at<u32>(v2, 44) = 3;
      if ( at<u32>(v2, 48) != 2 )
        at<u32>(v2, 48) = 3;
      if ( at<u32>(v2, 52) != 2 )
        at<u32>(v2, 52) = 3;
      if ( at<u32>(v2, 56) != 2 )
        at<u32>(v2, 56) = 3;
      mem<u32>(t->at<u32>(12) + 16) = P(at<s16>(v2, 92));
      kill_task(P(t));
    }
    v8 = at<s16>(v2, 70);
    v9 = at<s16>(v2, 66);
    v10 = at<s16>(v2, 72);
    v11 = v9 - v8;
    if ( v8 - v9 >= 0 )
      v11 = v8 - v9;
    if ( v11 >= v10 )
    {
      v12 = v9 <= v8;
      v8 = set_loword(v8, v9 + v10);
      if ( !v12 )
        v8 = set_loword(v8, v9 - v10);
    }
    at<u16>(v2, 66) = P(v8);
    v13 = at<s16>(v2, 68);
    v14 = at<s16>(v2, 66);
    b_disp_menu_num(v14 + 109, v13 + 5, 4, mem<s16>(gc<u8>(0x804A329E)), 0xFFFFFFFF, 18, 5);
    disp_sprite2(v14, v13, P((gc<u8>(0x80327A90))), 0xFFFFFFFF, 18, 6);
    if ( at<u16>(v2, 78) )
    {
      if ( !challenge_battle_help(v2) )  // port: challenge runs
        print_mes2(32, 24, 24, -1, -1, at<u64>(v2, 16), at<u16>(v2, 76), 5);
      return disp_sprite(0, 22, 540, 0xFFFFFFFF, 18, 6, nullptr);
    }
  }
  else if ( !mem<u8>(a1 + 24) )
  {
    mem<u16>(a1 + 98) = 0;
    mem<u16>(a1 + 106) = 0;
    mem<u16>(a1 + 100) = 9;
    mem<u16>(a1 + 102) = 0;
    mem<u16>(a1 + 116) = 0;
    { u64 id_ = name2id("battle"); v3 = (u32)(id_ >> 32); v4 = (u32)id_; }
    at<u32>(v2, 20) = P(v4);
    v5 = P(v2);
    v6 = 0;
    at<u32>(v2, 16) = P(v3);
    at<u16>(v2, 66) = -200;
    at<u16>(v2, 70) = -200;
    do
    {
      b_get_fighter_target_cur_pos(P(v18), P(&v17), P(&v16), v6);
      at<u32>(v5, 32) = 0;
      make_efc(44, 0, P(v5 + 32), 0, P(t), v18[0], v17, v16, 1.0f);
      ++v6;
      v5 += 4;
    }
    while ( v6 < 7 );
    a1 = P((u32)*v2);
    *v2 = (u8)a1 + 1;
  }
  return;
}

// 8011B154 b_make_z_sub_tank_menu_task__FP7task_st
void b_make_z_sub_tank_menu_task(task_st* t) {
  { b_make_task( b_menu_z_sub_tank_task, P(t), P(t->at<u32>(20) + 1)); return; }
}

// 8011B188 b_make_z_item_menu_task__FP7task_st
void b_make_z_item_menu_task(task_st* t) {
  { b_make_task(b_menu_z_item_task, P(t), P(t->at<u32>(20) + 1)); return; }
}

// 8011B1BC b_make_z_hyper_menu_task__FP7task_st
void b_make_z_hyper_menu_task(task_st* t) {
  { b_make_task(b_menu_z_hyper_task, P(t), P(t->at<u32>(20) + 1)); return; }
}

// 8011B1F0 b_make_menu_task__FP7task_st
void b_make_menu_task(task_st* t) {
  { b_make_task(b_menu_task, P(t), P(t->at<u32>(20) + 1)); return; }
}
