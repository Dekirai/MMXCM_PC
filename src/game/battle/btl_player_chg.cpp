// btl_player_chg.o: draft translation, see work/tools/dec2cpp.py.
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

// 8011D500 disp_player_chg__FP17B_PLAYER_CHG_WORK
s32 disp_player_chg(u8* a1) {
    s32* v1 = nullptr;
    s16* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    u32 v12 = 0;
    u32 v13 = 0;
    u32 v14 = 0;
    s32 v15 = 0;
    u32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;

  v1 = P(&g_frameCount);
  v2 = P((s16*)a1);
  v3 = 0;
  v4 = 0;
  while ( v3 < mem<s16>(v2 + (10)) )
  {
    v5 = mem<s8>(reinterpret_cast<u8*>(v1) + 4664);
    v6 = mem<s16>(v2 + (12));
    v7 = mem<s16>(v2 + (13)) + v4;
    v8 = mem<u32>(G<s32>(0x805ABDF8) + 43896 * v5 + 350096);
    v9 = mem<u32>(G<s32>(0x805ABDF8) + 43896 * v5 + 307608);
    v10 = v8 + mem<u32>(G<s32>(0x805ABDF8) + 43896 * v5 + 350100);
    v11 = mem<u32>(G<s32>(0x805ABDF8) + 43896 * v5 + 307616);
    if ( v10 > 100 )
      v10 = 100;
    if ( v9 < v11 / 2 )
    {
      if ( v9 )
        v12 = -65281;
      else
        v12 = -16776961;
    }
    else
    {
      v12 = -1;
    }
    if ( v5 == 2 )
      disp_sprite(v6 + 4, v7 + 4, 90, v12, 18, 3, nullptr);
    else
      disp_sprite(v6 + 4, v7 + 2, v5 + 88, v12, 18, 3, nullptr);
    disp_sprite(v6 + 80, v7 + 1, 220, 0xFFFFFFFF, 18, 3, nullptr);
    if ( v9 < v11 )
    {
      if ( v9 < v11 / 2 )
      {
        if ( v9 )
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
    b_disp_menu_num(v6 + 112, v7 + 1, 4, v9, v13, 18, 3);
    v14 = -2130738945;
    if ( v8 )
    {
      if ( v8 < 50 )
        v14 = -438693121;
    }
    else
    {
      v14 = -13931265;
    }
    disp_sprite(v6 + 168, v7 + 1, 221, 0xFFFFFFFF, 18, 3, nullptr);
    disp_sprite(v6 + 232, v7 + 1, 222, 0xFFFFFFFF, 18, 3, nullptr);
    b_disp_menu_num(v6 + 193, v7 + 1, 3, v8, v14, 17, 3);
    v15 = v6 + 82;
    v16 = 533412607;
    v17 = 160 * v8 / 100;
    if ( v8 < 50 )
      v16 = -438693121;
    if ( v8 )
      disp_panel(v15, v7 + 19, v15 + v17, v7 + 22, v16, 17, 4);
    if ( v8 != 100 )
    {
      v18 = v15 + v17 + 160 * (v10 - v8) / 100;
      disp_panel(v18 - 2, v7 + 19, v18 + 2, v7 + 22, 0xFF0000FF, 17, 4);
    }
    if ( mem<s16>(v2 + (8)) == v3 )
      disp_sprite(v6, v7, 225, 0xFFFFFFFF, 18, 6, nullptr);
    disp_sprite(v6, v7, 219, 0xFFFFFFFF, 18, 5, nullptr);
    v4 += 28;
    v1 = P((s32*)((char*)v1 + 1));
    ++v3;
  }
  return (s32)a1;
}

// 8011D868 b_player_chg_task__FP7task_st
void b_player_chg_task(task_st* t) {
    u8* v1 = nullptr;
    s32 v2 = 0;
    s32 v3 = 0;
    u64 v4 = 0;
    s32 result = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    bool v10 = 0;

  v1 = P(&t->at<u8>(24));
  v2 = t->at<u8>(24);
  v3 = t->at<u32>(12);
  switch ( v2 )
  {
    case 0u:
      t->at<u16>(48) = -280;
      t->at<u16>(50) = 88;
      t->at<u16>(52) = 16;
      t->at<u16>(54) = 20;
      t->at<u16>(40) = 0;
      t->at<u16>(44) = P(mem<u8>(gc<u8>(0x804A3294)) - 3);
      t->at<u16>(42) = 0;
      t->at<u16>(46) = 4;
      ++*v1;
      goto LABEL_15;
    case 1u:
      if ( t->at<s16>(48) == t->at<s16>(52) )
        *v1 = v2 + 1;
      goto LABEL_15;
    case 2u:
      ctrl_cursor(P(&t->at<u8>(40)), 0, 1);
      if ( (g_pad[0].trig & 0x200) != 0 || (g_pad[0].trig & 0x40) != 0 )
      {
        at<u16>(v1, 28) = -280;
        *v1 = 10;
        v1[1] = 0;
      }
      else if ( (g_pad[0].trig & 0x100) != 0 )
      {
        Se_On(0, 1, 0);
        mem<u16>(v3 + 184) = P(*((char*)&(&g_frameCount)[1166] + at<s16>(v1, 16)));
        mem<u16>(v3 + 186) = P(at<u16>(v1, 16) + 3);
        at<u16>(v1, 28) = -280;
        *v1 = 5;
        v1[1] = 0;
      }
      set_string_dic(4, 0, mem<s16>(G<s32>(0x805ABDF8) + 43896 * mem<u32>(G<s32>(0x805ABDF8) + 614712) + 2));
      v4 = name2id("battle");
      print_mes2(32, 24, 24, -1, -1, v4, 20, 5);
      disp_sprite(0, 22, 540, 0xFFFFFFFF, 18, 6, nullptr);
      goto LABEL_15;
    case 5u:
      if ( t->at<s16>(48) != t->at<s16>(52) )
        goto LABEL_15;
      mem<u32>(v3 + 16) = 2;
      kill_task(P(t));
      break;
    case 0xAu:
      if ( t->at<s16>(48) != t->at<s16>(52) )
        goto LABEL_15;
      mem<u32>(v3 + 16) = 1;
      kill_task(P(t));
      break;
    default:
LABEL_15:
      v6 = at<s16>(v1, 28);
      v7 = at<s16>(v1, 24);
      v8 = at<s16>(v1, 30);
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
      at<u16>(v1, 24) = P(v6);
      result = disp_player_chg(P(v1));
      break;
  }
  return;
}

// 8011DAE8 b_make_player_chg_task__FP7task_st
void b_make_player_chg_task(task_st* t) {
  { b_make_task(b_player_chg_task, P(t), P(t->at<u32>(20) + 1)); return; }
}
