// btl_cockpit.o functions reconstructed by hand: the battle HUD task and the parts of it that
// belong to different screen edges. Port: with native widescreen and widescreen_hud=edges the
// party status panel, the back-up members and the Final Strike counters belong to the left edge,
// the turn order bar and the command and Final Strike navigators to the right one (hud_edge,
// engine.h); everything drawn over a character (b_get2d_adr) stays with the 3D view. Without the
// option the functions behave as the draft translation did (their bodies are the translator's).
// work/tools/gen_module.py skips every function listed here.
#include "game/battle/battle.h"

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

namespace {
// battle work + 0x1D5200: the parts of the battle HUD battle_cockpit draws
u32 cockpit_flags() { return mem<u32>(G<s32>(0x805ABDF8) + 1921536); }
}  // namespace

// Port: the battle menus belong to the left edge with the party status panel they sit over: the
// menu task (b_menu_task: the command list of b_menu_main, the item, Sub Tank and armour lists, the
// Sub Tank box and the help line) and the menus the battle core starts for a chosen entry (the Sub
// Tank, item and Hyper Mode tasks). What they draw over a character (the target marks, efc 44, are
// tasks of their own) stays with the 3D view; the turn order cursors keep the right edge
// (xorder_cursor_disp). task_loop asks this only while HUD tags are on (engine.h).
s32 hud_task_edge(TaskFunc func) {
    return func == b_menu_task || func == b_menu_z_sub_tank_task || func == b_menu_z_item_task ||
                   func == b_menu_z_hyper_task
               ? kHudLeft
               : kHudNone;
}

// 800F7834 battle_cockpit__FP7task_st
// The battle HUD, once a frame. Its flags pick the parts: 1 the party status panel (disp_data) and
// the turn order bar (disp_xorder), 0x10 the back-up members, 2 the command navigator, 4 (without
// 0x20) the Final Strike gauges over the characters, 8 the Final Strike navigator and counters;
// the frame's flags are kept at work +16. Port: then the enemy information of battle_info
// (btl_info_manual.cpp) and auto battle's badge (btl_auto_manual.cpp), which return at once with
// their options off.
void battle_cockpit(task_st* t) {
    u8* w = P(&t->at<u8>(24));
    if (cockpit_flags() & 1) {
        hud_edge(kHudLeft);
        disp_data(P(w));
        hud_edge(kHudRight);
        disp_xorder(P(w));
        hud_edge(kHudNone);
    }
    if (cockpit_flags() & 0x10) {
        hud_edge(kHudLeft);
        disp_back_up_player_disp();
        hud_edge(kHudNone);
    }
    if (cockpit_flags() & 2) disp_navi(P(w));  // (tags its parts itself)
    const u32 flags = cockpit_flags();
    if ((flags & 4) != 0 && (flags & 0x20) == 0) disp_fs(P(w));  // (over the characters: untagged)
    if (cockpit_flags() & 8) disp_fs_navi(P(w));                // (tags its parts itself)
    battle_info_draw(cockpit_flags());                           // (port: battle_info; tags itself)
    battle_auto_draw(cockpit_flags());                           // (port: auto_battle's badge)
    axl_trigger_note_draw(cockpit_flags());                      // (port: axl_forms.h)
    at<u32>(w, 16) = P(cockpit_flags());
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
  hud_edge(kHudLeft);  // (port: the counters and the timer at the top left)
  if ( v1 != 2 )
  {
    if ( v1 < 2 )
    {
      hud_edge(kHudRight);  // (port: the navigator at the top right, where the command navigator is)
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
          hud_edge(kHudNone);  // (port: the marks over the characters)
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
      hud_edge(kHudLeft);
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
    { disp_sprite(20, 22, 242, 0xFFFFFFFF, 18, 3, nullptr); hud_edge(kHudNone); return 0; }
  hud_edge(kHudNone);
  return result;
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

  hud_edge(kHudRight);  // (port: the navigator at the top right)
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
  if ( v9 < 50 || axl_trigger_none(v3) )  // (port: axl_forms.h)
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
  {
    hud_edge(kHudLeft);  // (port: over the party status panel)
    disp_sprite(20, 316, 240, 0xFFFFFFFF, 18, 5, nullptr);
    hud_edge(kHudRight);
  }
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
    { disp_sprite(446, 24, 239, 0xFFFFFFFF, 18, 5, nullptr); hud_edge(kHudNone); return 0; }
  hud_edge(kHudNone);
  return result;
}

// 800F8A24 xorder_cursor_disp__Fi
// The cursor over entry a1 of the turn order bar (target selection: battle menus, analyzer).
s32 xorder_cursor_disp(s32 a1) {
    s16 v1 = 0;
    s32 result = 0;
    const s32 edge = hud_edge(kHudRight);  // (port: with the turn order bar)

  v1 = a1;
  if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
    disp_sprite( 41 * a1 + 302, 312, mem<u16>((char*)(gc<u8>(0x805AB870)) + (((u32)((3435973837u * (u64)(mem<s32>(gc<u8>(0x804A2064) + 4 * (0)) % 0x14u)) >> 32) >> 1) & 0x7FFFFFFE)), 0xFFFFFFFF, 18, 3, nullptr);
  result = G<s32>(0x805ABDF8) + 589824;
  if ( (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 4) != 0 )
    { disp_sprite(41 * v1 + 301, 343, 226, 0xFFFFFFFF, 18, 3, nullptr); hud_edge(edge); return 0; }
  hud_edge(edge);
  return result;
}
