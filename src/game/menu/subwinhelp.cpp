// subwinhelp.o: draft translation, see work/tools/dec2cpp.py.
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

// 800C80AC help_at_absolute__FP9HELP_WORK
s32 help_at_absolute(u8* a1) {
    s32 v2 = 0;
    u64 v3 = 0;
    u64 v4 = 0;
    u64 v5 = 0;

  v2 = (s8)a1[1];
  if ( v2 == 2 )
  {
    disp_sprite(320, 60, 703, 0xFFFFFFFF, 18, 5, nullptr);
    if ( g_language == 1 )
      disp_sprite(24, 228, 661, 0xFFFFFFFF, 18, 5, nullptr);
    else
      disp_sprite(24, 204, 661, 0xFFFFFFFF, 18, 5, nullptr);
    disp_sprite(24, 348, 662, 0xFFFFFFFF, 18, 5, nullptr);
    v3 = name2id("subgamen");
    print_mes2(24, 60, 24, -1, -1, v3, 517, 4);
  }
  else if ( v2 == 1 && !arc_sync(0) )
  {
    ++a1[1];
  }
  v4 = name2id("subgamen");
  disp_mes(528, 20, v4, 360, 0, 255, 4);
  v5 = name2id("subgamen");
  print_mes2(24, 20, 24, -1, -1, v5, 415, 4);
  disp_sprite(0, 0, 540, 0xFFFFFFFF, 18, 6, nullptr);
  disp_sprite(0, 0, 539, 0xFFFFFFFF, 17, 6, nullptr);
  return help_flag_on(13);
}

// 800C829C help_at_ultimate__FP9HELP_WORK
s32 help_at_ultimate(u8* a1) {
    s32 v2 = 0;
    u64 v3 = 0;
    u64 v4 = 0;
    u64 v5 = 0;

  v2 = (s8)a1[1];
  if ( v2 == 2 )
  {
    disp_sprite(320, 60, 702, 0xFFFFFFFF, 18, 5, nullptr);
    if ( g_language == 1 )
      disp_sprite(24, 132, 661, 0xFFFFFFFF, 18, 5, nullptr);
    else
      disp_sprite(24, 156, 661, 0xFFFFFFFF, 18, 5, nullptr);
    disp_sprite(24, 300, 662, 0xFFFFFFFF, 18, 5, nullptr);
    disp_sprite(24, 348, 663, 0xFFFFFFFF, 18, 5, nullptr);
    v3 = name2id("subgamen");
    print_mes2(24, 60, 24, -1, -1, v3, 515, 4);
  }
  else if ( v2 == 1 && !arc_sync(0) )
  {
    ++a1[1];
  }
  v4 = name2id("subgamen");
  disp_mes(528, 20, v4, 360, 0, 255, 4);
  v5 = name2id("subgamen");
  print_mes2(24, 20, 24, -1, -1, v5, 414, 4);
  disp_sprite(0, 0, 540, 0xFFFFFFFF, 18, 6, nullptr);
  disp_sprite(0, 0, 539, 0xFFFFFFFF, 17, 6, nullptr);
  return help_flag_on(12);
}

// 800C84AC help_at_xfire__FP9HELP_WORK
s32 help_at_xfire(u8* a1) {
    s32 v2 = 0;
    u64 v3 = 0;
    u64 v4 = 0;
    u64 v5 = 0;

  v2 = (s8)a1[1];
  if ( v2 == 2 )
  {
    disp_sprite(320, 60, 701, 0xFFFFFFFF, 18, 5, nullptr);
    disp_sprite(24, 156, 661, 0xFFFFFFFF, 18, 5, nullptr);
    disp_sprite(24, 228, 662, 0xFFFFFFFF, 18, 5, nullptr);
    disp_sprite(24, 300, 663, 0xFFFFFFFF, 18, 5, nullptr);
    v3 = name2id("subgamen");
    print_mes2(24, 60, 24, -1, -1, v3, 447, 4);
  }
  else if ( v2 == 1 && !arc_sync(0) )
  {
    ++a1[1];
  }
  v4 = name2id("subgamen");
  disp_mes(528, 20, v4, 360, 0, 255, 4);
  v5 = name2id("subgamen");
  print_mes2(24, 20, 24, -1, -1, v5, 413, 4);
  disp_sprite(0, 0, 540, 0xFFFFFFFF, 18, 6, nullptr);
  { disp_sprite(0, 0, 539, 0xFFFFFFFF, 17, 6, nullptr); return 0; }
}

// 800C867C help_at_axl__FP9HELP_WORK
s32 help_at_axl(u8* a1) {
    s32 v2 = 0;
    u64 v3 = 0;
    u64 v4 = 0;
    u64 v5 = 0;

  v2 = (s8)a1[1];
  if ( v2 == 2 )
  {
    if ( g_language )
      disp_sprite(356, 60, 750, 0xFFFFFFFF, 18, 5, nullptr);
    else
      disp_sprite(320, 60, 700, 0xFFFFFFFF, 18, 5, nullptr);
    disp_sprite(24, 156, 661, 0xFFFFFFFF, 18, 5, nullptr);
    disp_sprite(24, 228, 662, 0xFFFFFFFF, 18, 5, nullptr);
    disp_sprite(24, 348, 663, 0xFFFFFFFF, 18, 5, nullptr);
    v3 = name2id("subgamen");
    print_mes2(24, 60, 24, -1, -1, v3, 445, 4);
  }
  else if ( v2 == 1 && !arc_sync(0) )
  {
    ++a1[1];
  }
  v4 = name2id("subgamen");
  disp_mes(528, 20, v4, 360, 0, 255, 4);
  v5 = name2id("subgamen");
  print_mes2(24, 20, 24, -1, -1, v5, 412, 4);
  disp_sprite(0, 0, 540, 0xFFFFFFFF, 18, 6, nullptr);
  disp_sprite(0, 0, 539, 0xFFFFFFFF, 17, 6, nullptr);
  return help_flag_on(11);
}

// 800C888C help_at_cinnamon__FP9HELP_WORK
s32 help_at_cinnamon(u8* a1) {
    s32 v2 = 0;
    u64 v3 = 0;
    u64 v4 = 0;
    u64 v5 = 0;

  v2 = (s8)a1[1];
  if ( v2 == 2 )
  {
    disp_sprite(320, 60, 699, 0xFFFFFFFF, 18, 5, nullptr);
    disp_sprite(24, 132, 661, 0xFFFFFFFF, 18, 5, nullptr);
    disp_sprite(24, 204, 662, 0xFFFFFFFF, 18, 5, nullptr);
    disp_sprite(24, 348, 663, 0xFFFFFFFF, 18, 5, nullptr);
    v3 = name2id("subgamen");
    print_mes2(24, 60, 24, -1, -1, v3, 443, 4);
  }
  else if ( v2 == 1 && !arc_sync(0) )
  {
    ++a1[1];
  }
  v4 = name2id("subgamen");
  disp_mes(528, 20, v4, 360, 0, 255, 4);
  v5 = name2id("subgamen");
  print_mes2(24, 20, 24, -1, -1, v5, 411, 4);
  disp_sprite(0, 0, 540, 0xFFFFFFFF, 18, 6, nullptr);
  disp_sprite(0, 0, 539, 0xFFFFFFFF, 17, 6, nullptr);
  return help_flag_on(10);
}

// 800C8A64 help_at_marino__FP9HELP_WORK
s32 help_at_marino(u8* a1) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    u64 v5 = 0;
    u64 v6 = 0;
    u64 v7 = 0;
    u64 v8 = 0;
    u64 v9 = 0;
    u64 v10 = 0;
    f64 v12 = 0;

  v2 = (s8)a1[1];
  if ( v2 == 2 )
  {
    if ( at<u16>(a1, 20) )
    {
      disp_sprite(24, 69, 718, 0xFFFFFFFF, 18, 5, nullptr);
      disp_sprite(24, 141, 719, 0xFFFFFFFF, 18, 5, nullptr);
      if ( (mem<s16>(gc<u8>(0x804A327C)) & 2) != 0 )
        disp_sprite(24, 213, 720, 0xFFFFFFFF, 18, 5, nullptr);
      if ( (mem<s16>(gc<u8>(0x804A327C)) & 4) != 0 )
        disp_sprite(24, 285, 721, 0xFFFFFFFF, 18, 5, nullptr);
    }
    else
    {
      disp_sprite(320, 60, 698, 0xFFFFFFFF, 18, 5, nullptr);
      disp_sprite(24, 156, 661, 0xFFFFFFFF, 18, 5, nullptr);
      disp_sprite(24, 276, 662, 0xFFFFFFFF, 18, 5, nullptr);
      disp_sprite(24, 382, 717, 0xFFFFFFFF, 18, 5, nullptr);
    }
    if ( (g_pad[0].repeat & 8) != 0 )
    {
      if ( (s16)--at<u16>(a1, 20) < 0 )
      {
        at<u16>(a1, 20) = 0;
        goto LABEL_19;
      }
    }
    else
    {
      if ( (g_pad[0].repeat & 4) == 0 )
        goto LABEL_19;
      if ( (s16)++at<u16>(a1, 20) > 1 )
      {
        at<u16>(a1, 20) = 1;
        goto LABEL_19;
      }
    }
    Se_On(0, 0, 0);
LABEL_19:
    v3 = at<s16>(a1, 20);
    disp_sprite(616, 60, 660, 0xFFFFFFFF, 18, 6, nullptr);
    v12 = v3 ^ 0x80000000;
    disp_panel( 620, (s32)(f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v12)) ^ 0x80000000)), 173.0f, 75.0f), 627, (s32)(f32)(173.0f + (f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v12)) ^ 0x80000000)), 173.0f, 75.0f)), 0xC1C1C1FF, 18, 3);
    v4 = at<s16>(a1, 20);
    if ( v4 == 1 )
    {
      if ( (mem<s16>(gc<u8>(0x804A327C)) & 4) != 0 )
      {
        v5 = name2id("subgamen");
        print_mes2(24, 60, 24, -1, -1, v5, 441, 4);
      }
      else if ( (mem<s16>(gc<u8>(0x804A327C)) & 2) != 0 )
      {
        v6 = name2id("subgamen");
        print_mes2(24, 60, 24, -1, -1, v6, 440, 4);
      }
      else
      {
        v7 = name2id("subgamen");
        print_mes2(24, 60, 24, -1, -1, v7, 439, 4);
      }
    }
    else
    {
      v8 = name2id("subgamen");
      print_mes2(24, 60, 24, -1, -1, v8, v4 + 438, 4);
    }
    goto LABEL_26;
  }
  if ( v2 == 1 && !arc_sync(0) )
    ++a1[1];
LABEL_26:
  v9 = name2id("subgamen");
  disp_mes(528, 20, v9, 360, 0, 255, 4);
  v10 = name2id("subgamen");
  print_mes2(24, 20, 24, -1, -1, v10, 410, 4);
  disp_sprite(0, 0, 540, 0xFFFFFFFF, 18, 6, nullptr);
  disp_sprite(0, 0, 539, 0xFFFFFFFF, 17, 6, nullptr);
  return help_flag_on(9);
}

// 800C8EEC help_at_massimo__FP9HELP_WORK
s32 help_at_massimo(u8* a1) {
    s32 v2 = 0;
    u64 v3 = 0;
    u64 v4 = 0;
    u64 v5 = 0;

  v2 = (s8)a1[1];
  if ( v2 == 2 )
  {
    if ( g_language )
      disp_sprite(356, 60, 749, 0xFFFFFFFF, 18, 5, nullptr);
    else
      disp_sprite(320, 60, 697, 0xFFFFFFFF, 18, 5, nullptr);
    disp_sprite(24, 132, 661, 0xFFFFFFFF, 18, 5, nullptr);
    disp_sprite(24, 252, 662, 0xFFFFFFFF, 18, 5, nullptr);
    disp_sprite(24, 324, 663, 0xFFFFFFFF, 18, 5, nullptr);
    v3 = name2id("subgamen");
    print_mes2(24, 60, 24, -1, -1, v3, 436, 4);
  }
  else if ( v2 == 1 && !arc_sync(0) )
  {
    ++a1[1];
  }
  v4 = name2id("subgamen");
  disp_mes(528, 20, v4, 360, 0, 255, 4);
  v5 = name2id("subgamen");
  print_mes2(24, 20, 24, -1, -1, v5, 409, 4);
  help_flag_on(8);
  disp_sprite(0, 0, 540, 0xFFFFFFFF, 18, 6, nullptr);
  { disp_sprite(0, 0, 539, 0xFFFFFFFF, 17, 6, nullptr); return 0; }
}

// 800C90FC help_at_spider__FP9HELP_WORK
s32 help_at_spider(u8* a1) {
    s32 v2 = 0;
    u64 v3 = 0;
    u64 v4 = 0;
    u64 v5 = 0;

  v2 = (s8)a1[1];
  if ( v2 == 2 )
  {
    disp_sprite(320, 60, 696, 0xFFFFFFFF, 18, 5, nullptr);
    disp_sprite(24, 180, 661, 0xFFFFFFFF, 18, 5, nullptr);
    disp_sprite(24, 276, 662, 0xFFFFFFFF, 18, 5, nullptr);
    disp_sprite(24, 348, 663, 0xFFFFFFFF, 18, 5, nullptr);
    v3 = name2id("subgamen");
    print_mes2(24, 60, 24, -1, -1, v3, 434, 4);
  }
  else if ( v2 == 1 && !arc_sync(0) )
  {
    ++a1[1];
  }
  v4 = name2id("subgamen");
  disp_mes(528, 20, v4, 360, 0, 255, 4);
  v5 = name2id("subgamen");
  print_mes2(24, 20, 24, -1, -1, v5, 408, 4);
  disp_sprite(0, 0, 540, 0xFFFFFFFF, 18, 6, nullptr);
  disp_sprite(0, 0, 539, 0xFFFFFFFF, 17, 6, nullptr);
  return help_flag_on(7);
}

// 800C92D4 help_at_zero__FP9HELP_WORK
s32 help_at_zero(u8* a1) {
    s32 v2 = 0;
    u64 v3 = 0;
    u64 v4 = 0;
    u64 v5 = 0;

  v2 = (s8)a1[1];
  if ( v2 == 2 )
  {
    disp_sprite(320, 60, 695, 0xFFFFFFFF, 18, 5, nullptr);
    disp_sprite(24, 156, 661, 0xFFFFFFFF, 18, 5, nullptr);
    disp_sprite(24, 276, 662, 0xFFFFFFFF, 18, 5, nullptr);
    disp_sprite(24, 348, 663, 0xFFFFFFFF, 18, 5, nullptr);
    v3 = name2id("subgamen");
    print_mes2(24, 60, 24, -1, -1, v3, 432, 4);
  }
  else if ( v2 == 1 && !arc_sync(0) )
  {
    ++a1[1];
  }
  v4 = name2id("subgamen");
  disp_mes(528, 20, v4, 360, 0, 255, 4);
  v5 = name2id("subgamen");
  print_mes2(24, 20, 24, -1, -1, v5, 407, 4);
  disp_sprite(0, 0, 540, 0xFFFFFFFF, 18, 6, nullptr);
  disp_sprite(0, 0, 539, 0xFFFFFFFF, 17, 6, nullptr);
  return help_flag_on(6);
}

// 800C94AC help_at_x__FP9HELP_WORK
s32 help_at_x(u8* a1) {
    s32 v2 = 0;
    u64 v3 = 0;
    u64 v4 = 0;
    u64 v5 = 0;

  v2 = (s8)a1[1];
  if ( v2 == 2 )
  {
    disp_sprite(320, 60, 694, 0xFFFFFFFF, 18, 5, nullptr);
    disp_sprite(24, 156, 661, 0xFFFFFFFF, 18, 5, nullptr);
    disp_sprite(24, 228, 662, 0xFFFFFFFF, 18, 5, nullptr);
    disp_sprite(24, 300, 663, 0xFFFFFFFF, 18, 5, nullptr);
    v3 = name2id("subgamen");
    print_mes2(24, 60, 24, -1, -1, v3, 430, 4);
  }
  else if ( v2 == 1 && !arc_sync(0) )
  {
    ++a1[1];
  }
  v4 = name2id("subgamen");
  disp_mes(528, 20, v4, 360, 0, 255, 4);
  v5 = name2id("subgamen");
  print_mes2(24, 20, 24, -1, -1, v5, 406, 4);
  disp_sprite(0, 0, 540, 0xFFFFFFFF, 18, 6, nullptr);
  { disp_sprite(0, 0, 539, 0xFFFFFFFF, 17, 6, nullptr); return 0; }
}

// 800C967C help_field_gba__FP9HELP_WORK
s32 help_field_gba(u8* a1) {
    s32 v2 = 0;
    s32 v3 = 0;
    u64 v4 = 0;
    u64 v5 = 0;
    u64 v6 = 0;
    f64 v8 = 0;

  v2 = (s8)a1[1];
  if ( v2 == 2 )
  {
    disp_sprite(348, 64, 683, 0xFFFFFFFF, 18, 5, nullptr);
    disp_sprite(360, 264, 684, 0xFFFFFFFF, 18, 5, nullptr);
    if ( at<u16>(a1, 20) == 1 )
    {
      if ( g_language == 2 )
      {
        disp_sprite(65, 84, 667, 0xFFFFFFFF, 18, 5, nullptr);
        disp_sprite(161, 84, 668, 0xFFFFFFFF, 18, 5, nullptr);
        disp_sprite(113, 132, 669, 0xFFFFFFFF, 18, 5, nullptr);
        disp_sprite(210, 132, 670, 0xFFFFFFFF, 18, 5, nullptr);
      }
      else if ( g_language == 1 )
      {
        disp_sprite(163, 84, 667, 0xFFFFFFFF, 18, 5, nullptr);
        disp_sprite(221, 84, 668, 0xFFFFFFFF, 18, 5, nullptr);
        disp_sprite(255, 132, 669, 0xFFFFFFFF, 18, 5, nullptr);
        disp_sprite(314, 132, 670, 0xFFFFFFFF, 18, 5, nullptr);
      }
      else
      {
        disp_sprite(65, 84, 667, 0xFFFFFFFF, 18, 5, nullptr);
        disp_sprite(137, 84, 668, 0xFFFFFFFF, 18, 5, nullptr);
        disp_sprite(113, 132, 669, 0xFFFFFFFF, 18, 5, nullptr);
        disp_sprite(185, 132, 670, 0xFFFFFFFF, 18, 5, nullptr);
      }
      disp_sprite(24, 276, 661, 0xFFFFFFFF, 18, 5, nullptr);
      disp_sprite(24, 348, 662, 0xFFFFFFFF, 18, 5, nullptr);
    }
    if ( check_fade() )
      goto LABEL_21;
    if ( (g_pad[0].repeat & 8) != 0 )
    {
      if ( (s16)--at<u16>(a1, 20) < 0 )
      {
        at<u16>(a1, 20) = 0;
LABEL_21:
        v3 = at<s16>(a1, 20);
        disp_sprite(616, 60, 660, 0xFFFFFFFF, 18, 6, nullptr);
        v8 = v3 ^ 0x80000000;
        disp_panel( 620, (s32)(f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)), 173.0f, 75.0f), 627, (s32)(f32)(173.0f + (f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)), 173.0f, 75.0f)), 0xC1C1C1FF, 18, 3);
        v4 = name2id("subgamen");
        print_mes2(24, 60, 24, -1, -1, v4, at<u16>(a1, 20) + 510, 4);
        goto LABEL_22;
      }
    }
    else
    {
      if ( (g_pad[0].repeat & 4) == 0 )
        goto LABEL_21;
      if ( (s16)++at<u16>(a1, 20) > 1 )
      {
        at<u16>(a1, 20) = 1;
        goto LABEL_21;
      }
    }
    Se_On(0, 0, 0);
    goto LABEL_21;
  }
  if ( v2 == 1 && !arc_sync(0) )
    ++a1[1];
LABEL_22:
  v5 = name2id("subgamen");
  disp_mes(528, 20, v5, 360, 0, 255, 4);
  v6 = name2id("subgamen");
  print_mes2(24, 20, 24, -1, -1, v6, 404, 4);
  help_flag_on(5);
  disp_sprite(0, 0, 540, 0xFFFFFFFF, 18, 6, nullptr);
  { disp_sprite(0, 0, 539, 0xFFFFFFFF, 17, 6, nullptr); return 0; }
}

// 800C9B2C help_field_status__FP9HELP_WORK
s32 help_field_status(u8* a1) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    u64 v5 = 0;
    u64 v6 = 0;
    u64 v7 = 0;
    f64 v9 = 0;

  v2 = (s8)a1[1];
  if ( v2 == 2 )
  {
    if ( g_language )
      disp_sprite(356, 56, 748, 0xFFFFFFFF, 18, 5, nullptr);
    else
      disp_sprite(320, 56, 682, 0xFFFFFFFF, 18, 5, nullptr);
    v3 = at<s16>(a1, 20);
    if ( (u16)v3 )
    {
      if ( v3 == 1 )
      {
        disp_sprite(24, 60, 663, 0xFFFFFFFF, 18, 5, nullptr);
      }
      else if ( v3 == 2 )
      {
        disp_sprite(24, 60, 664, 0xFFFFFFFF, 18, 5, nullptr);
        if ( g_language == 2 )
          disp_sprite(24, 204, 665, 0xFFFFFFFF, 18, 5, nullptr);
        else
          disp_sprite(24, 180, 665, 0xFFFFFFFF, 18, 5, nullptr);
        if ( g_language == 1 )
          disp_sprite(24, 252, 666, 0xFFFFFFFF, 18, 5, nullptr);
        else
          disp_sprite(24, 276, 666, 0xFFFFFFFF, 18, 5, nullptr);
      }
    }
    else
    {
      if ( g_language == 2 )
        disp_sprite(24, 180, 661, 0xFFFFFFFF, 18, 5, nullptr);
      else
        disp_sprite(24, 156, 661, 0xFFFFFFFF, 18, 5, nullptr);
      disp_sprite(24, 276, 662, 0xFFFFFFFF, 18, 5, nullptr);
    }
    if ( (g_pad[0].repeat & 8) != 0 )
    {
      if ( (s16)--at<u16>(a1, 20) < 0 )
      {
        at<u16>(a1, 20) = 0;
LABEL_30:
        v4 = at<s16>(a1, 20);
        disp_sprite(616, 60, 660, 0xFFFFFFFF, 18, 6, nullptr);
        v9 = v4 ^ 0x80000000;
        disp_panel( 620, (s32)(f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)), 115.333336f, 75.0f), 627, (s32)(f32)(115.333336f + (f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)), 115.333336f, 75.0f)), 0xC1C1C1FF, 18, 3);
        v5 = name2id("subgamen");
        print_mes2(24, 60, 24, -1, -1, v5, at<u16>(a1, 20) + 505, 4);
        goto LABEL_31;
      }
    }
    else
    {
      if ( (g_pad[0].repeat & 4) == 0 )
        goto LABEL_30;
      if ( (s16)++at<u16>(a1, 20) > 2 )
      {
        at<u16>(a1, 20) = 2;
        goto LABEL_30;
      }
    }
    Se_On(0, 0, 0);
    goto LABEL_30;
  }
  if ( v2 == 1 && !arc_sync(0) )
    ++a1[1];
LABEL_31:
  v6 = name2id("subgamen");
  disp_mes(528, 20, v6, 360, 0, 255, 4);
  v7 = name2id("subgamen");
  print_mes2(24, 20, 24, -1, -1, v7, 403, 4);
  disp_sprite(0, 0, 540, 0xFFFFFFFF, 18, 6, nullptr);
  { disp_sprite(0, 0, 539, 0xFFFFFFFF, 17, 6, nullptr); return 0; }
}

// 800C9F64 help_field_fmg__FP9HELP_WORK
s32 help_field_fmg(u8* a1) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    u64 v5 = 0;
    u64 v6 = 0;
    u64 v7 = 0;
    f64 v9 = 0;

  v2 = (s8)a1[1];
  if ( v2 == 2 )
  {
    if ( g_language )
      disp_sprite(356, 56, 747, 0xFFFFFFFF, 18, 5, nullptr);
    else
      disp_sprite(320, 56, 681, 0xFFFFFFFF, 18, 5, nullptr);
    v3 = at<s16>(a1, 20);
    if ( (u16)v3 )
    {
      if ( v3 == 1 )
      {
        disp_sprite(24, 60, 662, 0xFFFFFFFF, 18, 5, nullptr);
        if ( g_language == 2 )
          disp_sprite(24, 180, 663, 0xFFFFFFFF, 18, 5, nullptr);
        else
          disp_sprite(24, 156, 663, 0xFFFFFFFF, 18, 5, nullptr);
      }
      else
      {
        disp_sprite(24, 60, 664, 0xFFFFFFFF, 18, 5, nullptr);
      }
    }
    else
    {
      disp_sprite(24, 108, 661, 0xFFFFFFFF, 18, 5, nullptr);
    }
    if ( check_fade() )
      goto LABEL_24;
    if ( (g_pad[0].repeat & 8) != 0 )
    {
      if ( (s16)--at<u16>(a1, 20) < 0 )
      {
        at<u16>(a1, 20) = 0;
LABEL_24:
        v4 = at<s16>(a1, 20);
        disp_sprite(616, 60, 660, 0xFFFFFFFF, 18, 6, nullptr);
        v9 = v4 ^ 0x80000000;
        disp_panel( 620, (s32)(f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)), 115.333336f, 75.0f), 627, (s32)(f32)(115.333336f + (f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)), 115.333336f, 75.0f)), 0xC1C1C1FF, 18, 3);
        v5 = name2id("subgamen");
        print_mes2(24, 60, 24, -1, -1, v5, at<u16>(a1, 20) + 502, 4);
        goto LABEL_25;
      }
    }
    else
    {
      if ( (g_pad[0].repeat & 4) == 0 )
        goto LABEL_24;
      if ( (s16)++at<u16>(a1, 20) > 2 )
      {
        at<u16>(a1, 20) = 2;
        goto LABEL_24;
      }
    }
    Se_On(0, 0, 0);
    goto LABEL_24;
  }
  if ( v2 == 1 && !arc_sync(0) )
    ++a1[1];
LABEL_25:
  v6 = name2id("subgamen");
  disp_mes(528, 20, v6, 360, 0, 255, 4);
  v7 = name2id("subgamen");
  print_mes2(24, 20, 24, -1, -1, v7, 402, 4);
  disp_sprite(0, 0, 540, 0xFFFFFFFF, 18, 6, nullptr);
  disp_sprite(0, 0, 539, 0xFFFFFFFF, 17, 6, nullptr);
  flag_on(1352);
  return help_flag_on(4);
}

// 800CA310 help_field_fm__FP9HELP_WORK
s32 help_field_fm(u8* a1) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    u64 v5 = 0;
    u64 v6 = 0;
    u64 v7 = 0;
    f64 v9 = 0;

  v2 = (s8)a1[1];
  if ( v2 == 2 )
  {
    if ( g_language )
      disp_sprite(364, 60, 746, 0xFFFFFFFF, 18, 5, nullptr);
    else
      disp_sprite(328, 60, 680, 0xFFFFFFFF, 18, 5, nullptr);
    v3 = at<s16>(a1, 20);
    if ( (u16)v3 )
    {
      if ( v3 == 1 )
      {
        disp_sprite(24, 60, 663, 0xFFFFFFFF, 18, 5, nullptr);
        disp_sprite(24, 204, 616, 0xFFFFFFFF, 18, 5, nullptr);
      }
      else if ( v3 == 2 )
      {
        disp_sprite(24, 60, 664, 0xFFFFFFFF, 18, 5, nullptr);
      }
    }
    else if ( g_language == 1 )
    {
      disp_sprite(24, 156, 661, 0xFFFFFFFF, 18, 5, nullptr);
      disp_sprite(24, 276, 662, 0xFFFFFFFF, 18, 5, nullptr);
    }
    else
    {
      disp_sprite(24, 132, 661, 0xFFFFFFFF, 18, 5, nullptr);
      disp_sprite(24, 252, 662, 0xFFFFFFFF, 18, 5, nullptr);
    }
    if ( check_fade() )
      goto LABEL_25;
    if ( (g_pad[0].repeat & 8) != 0 )
    {
      if ( (s16)--at<u16>(a1, 20) < 0 )
      {
        at<u16>(a1, 20) = 0;
LABEL_25:
        v4 = at<s16>(a1, 20);
        disp_sprite(616, 60, 660, 0xFFFFFFFF, 18, 6, nullptr);
        v9 = v4 ^ 0x80000000;
        disp_panel( 620, (s32)(f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)), 115.333336f, 75.0f), 627, (s32)(f32)(115.333336f + (f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)), 115.333336f, 75.0f)), 0xC1C1C1FF, 18, 3);
        v5 = name2id("subgamen");
        print_mes2(24, 60, 24, -1, -1, v5, at<u16>(a1, 20) + 497, 4);
        goto LABEL_26;
      }
    }
    else
    {
      if ( (g_pad[0].repeat & 4) == 0 )
        goto LABEL_25;
      if ( (s16)++at<u16>(a1, 20) > 2 )
      {
        at<u16>(a1, 20) = 2;
        goto LABEL_25;
      }
    }
    Se_On(0, 0, 0);
    goto LABEL_25;
  }
  if ( v2 == 1 && !arc_sync(0) )
    ++a1[1];
LABEL_26:
  v6 = name2id("subgamen");
  disp_mes(528, 20, v6, 360, 0, 255, 4);
  v7 = name2id("subgamen");
  print_mes2(24, 20, 24, -1, -1, v7, 401, 4);
  help_flag_on(3);
  disp_sprite(0, 0, 540, 0xFFFFFFFF, 18, 6, nullptr);
  { disp_sprite(0, 0, 539, 0xFFFFFFFF, 17, 6, nullptr); return 0; }
}

// 800CA6FC help_field_subtank__FP9HELP_WORK
s32 help_field_subtank(u8* a1) {
    s32 v2 = 0;
    s32 v3 = 0;
    u64 v4 = 0;
    u64 v5 = 0;
    u64 v6 = 0;
    f64 v8 = 0;

  v2 = (s8)a1[1];
  if ( v2 == 2 )
  {
    if ( g_language )
      disp_sprite(356, 56, 745, 0xFFFFFFFF, 18, 5, nullptr);
    else
      disp_sprite(320, 56, 679, 0xFFFFFFFF, 18, 5, nullptr);
    if ( at<u16>(a1, 20) )
    {
      disp_sprite(24, 60, 664, 0xFFFFFFFF, 18, 5, nullptr);
    }
    else
    {
      disp_sprite(24, 108, 661, 0xFFFFFFFF, 18, 5, nullptr);
      if ( g_language == 1 )
      {
        disp_sprite(24, 252, 662, 0xFFFFFFFF, 18, 5, nullptr);
        disp_sprite(24, 324, 663, 0xFFFFFFFF, 18, 5, nullptr);
      }
      else
      {
        disp_sprite(24, 276, 662, 0xFFFFFFFF, 18, 5, nullptr);
        disp_sprite(24, 348, 663, 0xFFFFFFFF, 18, 5, nullptr);
      }
    }
    if ( (g_pad[0].repeat & 8) != 0 )
    {
      if ( (s16)--at<u16>(a1, 20) < 0 )
      {
        at<u16>(a1, 20) = 0;
LABEL_21:
        v3 = at<s16>(a1, 20);
        disp_sprite(616, 60, 660, 0xFFFFFFFF, 18, 6, nullptr);
        v8 = v3 ^ 0x80000000;
        disp_panel( 620, (s32)(f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)), 173.0f, 75.0f), 627, (s32)(f32)(173.0f + (f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)), 173.0f, 75.0f)), 0xC1C1C1FF, 18, 3);
        v4 = name2id("subgamen");
        print_mes2(24, 60, 24, -1, -1, v4, at<u16>(a1, 20) + 494, 4);
        goto LABEL_22;
      }
    }
    else
    {
      if ( (g_pad[0].repeat & 4) == 0 )
        goto LABEL_21;
      if ( (s16)++at<u16>(a1, 20) > 1 )
      {
        at<u16>(a1, 20) = 1;
        goto LABEL_21;
      }
    }
    Se_On(0, 0, 0);
    goto LABEL_21;
  }
  if ( v2 == 1 && !arc_sync(0) )
    ++a1[1];
LABEL_22:
  v5 = name2id("subgamen");
  disp_mes(528, 20, v5, 360, 0, 255, 4);
  v6 = name2id("subgamen");
  print_mes2(24, 20, 24, -1, -1, v6, 400, 4);
  disp_sprite(0, 0, 540, 0xFFFFFFFF, 18, 6, nullptr);
  { disp_sprite(0, 0, 539, 0xFFFFFFFF, 17, 6, nullptr); return 0; }
}

// 800CAAA0 help_field_itemcarry__FP9HELP_WORK
s32 help_field_itemcarry(u8* a1) {
    s32 v2 = 0;
    s32 v3 = 0;
    u64 v4 = 0;
    u64 v5 = 0;
    u64 v6 = 0;
    f64 v8 = 0;

  v2 = (s8)a1[1];
  if ( v2 == 2 )
  {
    if ( at<u16>(a1, 20) )
    {
      disp_sprite(368, 55, 678, 0xFFFFFFFF, 18, 5, nullptr);
      if ( g_language == 2 )
      {
        disp_sprite(405, 252, 688, 0xFFFFFFFF, 18, 5, nullptr);
      }
      else if ( g_language == 1 )
      {
        disp_sprite(511, 228, 688, 0xFFFFFFFF, 18, 5, nullptr);
      }
      else
      {
        disp_sprite(192, 252, 688, 0xFFFFFFFF, 18, 5, nullptr);
      }
      disp_sprite(24, 60, 662, 0xFFFFFFFF, 18, 5, nullptr);
    }
    else
    {
      disp_sprite(368, 55, 677, 0xFFFFFFFF, 18, 5, nullptr);
      if ( g_language == 1 )
        disp_sprite(24, 204, 661, 0xFFFFFFFF, 18, 5, nullptr);
      else
        disp_sprite(24, 180, 661, 0xFFFFFFFF, 18, 5, nullptr);
    }
    if ( (g_pad[0].repeat & 8) != 0 )
    {
      if ( (s16)--at<u16>(a1, 20) < 0 )
      {
        at<u16>(a1, 20) = 0;
LABEL_23:
        v3 = at<s16>(a1, 20);
        disp_sprite(616, 60, 660, 0xFFFFFFFF, 18, 6, nullptr);
        v8 = v3 ^ 0x80000000;
        disp_panel( 620, (s32)(f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)), 173.0f, 75.0f), 627, (s32)(f32)(173.0f + (f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)), 173.0f, 75.0f)), 0xC1C1C1FF, 18, 3);
        v4 = name2id("subgamen");
        print_mes2(24, 60, 24, -1, -1, v4, at<u16>(a1, 20) + 491, 4);
        goto LABEL_24;
      }
    }
    else
    {
      if ( (g_pad[0].repeat & 4) == 0 )
        goto LABEL_23;
      if ( (s16)++at<u16>(a1, 20) > 1 )
      {
        at<u16>(a1, 20) = 1;
        goto LABEL_23;
      }
    }
    Se_On(0, 0, 0);
    goto LABEL_23;
  }
  if ( v2 == 1 && !arc_sync(0) )
    ++a1[1];
LABEL_24:
  v5 = name2id("subgamen");
  disp_mes(528, 20, v5, 360, 0, 255, 4);
  v6 = name2id("subgamen");
  print_mes2(24, 20, 24, -1, -1, v6, 399, 4);
  disp_sprite(0, 0, 540, 0xFFFFFFFF, 18, 6, nullptr);
  { disp_sprite(0, 0, 539, 0xFFFFFFFF, 17, 6, nullptr); return 0; }
}

// 800CAE58 help_field_save__FP9HELP_WORK
s32 help_field_save(u8* a1) {
    s32 v2 = 0;
    u64 v3 = 0;
    u64 v4 = 0;
    u64 v5 = 0;

  v2 = (s8)a1[1];
  if ( v2 == 2 )
  {
    disp_sprite(320, 56, 676, 0xFFFFFFFF, 18, 5, nullptr);
    v3 = name2id("subgamen");
    print_mes2(24, 60, 24, -1, -1, v3, 489, 4);
  }
  else if ( v2 == 1 && !arc_sync(0) )
  {
    ++a1[1];
  }
  v4 = name2id("subgamen");
  disp_mes(528, 20, v4, 360, 0, 255, 4);
  v5 = name2id("subgamen");
  print_mes2(24, 20, 24, -1, -1, v5, 398, 4);
  disp_sprite(0, 0, 540, 0xFFFFFFFF, 18, 6, nullptr);
  { disp_sprite(0, 0, 539, 0xFFFFFFFF, 17, 6, nullptr); return 0; }
}

// 800CAFC8 help_field_blockmap__FP9HELP_WORK
s32 help_field_blockmap(u8* a1) {
    s32 v2 = 0;
    u64 v3 = 0;
    u64 v4 = 0;
    u64 v5 = 0;

  v2 = (s8)a1[1];
  if ( v2 == 2 )
  {
    disp_sprite(320, 56, 675, 0xFFFFFFFF, 18, 5, nullptr);
    if ( g_language == 2 )
    {
      disp_sprite(24, 180, 661, 0xFFFFFFFF, 18, 5, nullptr);
      disp_sprite(24, 252, 687, 0xFFFFFFFF, 18, 5, nullptr);
    }
    else
    {
      disp_sprite(24, 156, 661, 0xFFFFFFFF, 18, 5, nullptr);
      disp_sprite(24, 228, 687, 0xFFFFFFFF, 18, 5, nullptr);
    }
    disp_sprite(24, 300, 662, 0xFFFFFFFF, 18, 5, nullptr);
    disp_sprite(24, 372, 663, 0xFFFFFFFF, 18, 5, nullptr);
    v3 = name2id("subgamen");
    print_mes2(24, 60, 24, -1, -1, v3, 487, 4);
  }
  else if ( v2 == 1 && !arc_sync(0) )
  {
    ++a1[1];
  }
  v4 = name2id("subgamen");
  disp_mes(528, 20, v4, 360, 0, 255, 4);
  v5 = name2id("subgamen");
  print_mes2(24, 20, 24, -1, -1, v5, 397, 4);
  disp_sprite(0, 0, 540, 0xFFFFFFFF, 18, 6, nullptr);
  { disp_sprite(0, 0, 539, 0xFFFFFFFF, 17, 6, nullptr); return 0; }
}

// 800CB250 help_field_minimap__FP9HELP_WORK
s32 help_field_minimap(u8* a1) {
    s32 v2 = 0;
    u64 v3 = 0;
    u64 v4 = 0;
    u64 v5 = 0;

  v2 = (s8)a1[1];
  if ( v2 == 2 )
  {
    disp_sprite(416, 55, 673, 0xFFFFFFFF, 18, 5, nullptr);
    disp_sprite(416, 189, 674, 0xFFFFFFFF, 18, 5, nullptr);
    disp_sprite(24, 132, 661, 0xFFFFFFFF, 18, 5, nullptr);
    disp_sprite(24, 180, 662, 0xFFFFFFFF, 18, 5, nullptr);
    disp_sprite(24, 276, 663, 0xFFFFFFFF, 18, 5, nullptr);
    disp_sprite(24, 348, 664, 0xFFFFFFFF, 18, 5, nullptr);
    disp_sprite(24, 372, 685, 0xFFFFFFFF, 18, 5, nullptr);
    disp_sprite(24, 396, 686, 0xFFFFFFFF, 18, 5, nullptr);
    v3 = name2id("subgamen");
    print_mes2(24, 60, 24, -1, -1, v3, 485, 4);
  }
  else if ( v2 == 1 && !arc_sync(0) )
  {
    ++a1[1];
  }
  v4 = name2id("subgamen");
  disp_mes(528, 20, v4, 360, 0, 255, 4);
  v5 = name2id("subgamen");
  print_mes2(24, 20, 24, -1, -1, v5, 396, 4);
  disp_sprite(0, 0, 540, 0xFFFFFFFF, 18, 6, nullptr);
  { disp_sprite(0, 0, 539, 0xFFFFFFFF, 17, 6, nullptr); return 0; }
}

// 800CB4A0 help_field_cont__FP9HELP_WORK
s32 help_field_cont(u8* a1) {
    s32 v2 = 0;
    u64 v3 = 0;
    u64 v4 = 0;
    u64 v5 = 0;
    u64 v6 = 0;
    u64 v7 = 0;
    u64 v8 = 0;
    u64 v9 = 0;
    u64 v10 = 0;
    u64 v11 = 0;
    u64 v12 = 0;
    u64 v13 = 0;
    u64 v14 = 0;

  v2 = (s8)a1[1];
  if ( v2 == 2 )
  {
    disp_sprite(0, 0, 671, 0xFFFFFFFF, 18, 5, nullptr);
    v3 = name2id("subgamen");
    print_mes2(48, 56, 24, -1, -1, v3, 474, 4);
    v4 = name2id("subgamen");
    print_mes2(48, 88, 24, -1, -1, v4, 475, 4);
    v5 = name2id("subgamen");
    print_mes2(48, 120, 24, -1, -1, v5, 476, 4);
    v6 = name2id("subgamen");
    print_mes2(24, 184, 24, -1, -1, v6, 477, 4);
    v7 = name2id("subgamen");
    print_mes2(24, 216, 24, -1, -1, v7, 478, 4);
    v8 = name2id("subgamen");
    print_mes2(24, 264, 24, -1, -1, v8, 479, 4);
    v9 = name2id("subgamen");
    print_mes2(24, 288, 24, -1, -1, v9, 480, 4);
    v10 = name2id("subgamen");
    print_mes2(48, 328, 24, -1, -1, v10, 481, 4);
    v11 = name2id("subgamen");
    print_mes2(48, 360, 24, -1, -1, v11, 482, 4);
    v12 = name2id("subgamen");
    print_mes2(48, 392, 24, -1, -1, v12, 483, 4);
  }
  else if ( v2 == 1 && !arc_sync(0) )
  {
    ++a1[1];
  }
  v13 = name2id("subgamen");
  disp_mes(528, 20, v13, 360, 0, 255, 4);
  v14 = name2id("subgamen");
  print_mes2(24, 20, 24, -1, -1, v14, 395, 4);
  disp_sprite(0, 0, 540, 0xFFFFFFFF, 18, 6, nullptr);
  { disp_sprite(0, 0, 539, 0xFFFFFFFF, 17, 6, nullptr); return 0; }
}

// 800CB82C help_battle_unstate__FP9HELP_WORK
s32 help_battle_unstate(u8* a1) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    u64 v5 = 0;
    u64 v6 = 0;
    u64 v7 = 0;
    f64 v9 = 0;

  v2 = (s8)a1[1];
  if ( v2 == 2 )
  {
    v3 = at<s16>(a1, 20);
    if ( (u16)v3 )
    {
      if ( v3 == 1 )
      {
        disp_sprite(440, 60, 713, 0xFFFFFFFF, 18, 5, nullptr);
        disp_sprite(440, 276, 714, 0xFFFFFFFF, 18, 5, nullptr);
      }
      else if ( v3 == 2 )
      {
        disp_sprite(440, 60, 715, 0xFFFFFFFF, 18, 5, nullptr);
        disp_sprite(440, 276, 716, 0xFFFFFFFF, 18, 5, nullptr);
      }
    }
    else
    {
      disp_sprite(440, 60, 711, 0xFFFFFFFF, 18, 5, nullptr);
      disp_sprite(440, 276, 712, 0xFFFFFFFF, 18, 5, nullptr);
    }
    if ( (g_pad[0].repeat & 8) != 0 )
    {
      if ( (s16)--at<u16>(a1, 20) < 0 )
      {
        at<u16>(a1, 20) = 0;
LABEL_19:
        v4 = at<s16>(a1, 20);
        disp_sprite(616, 60, 660, 0xFFFFFFFF, 18, 6, nullptr);
        v9 = v4 ^ 0x80000000;
        disp_panel( 620, (s32)(f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)), 115.333336f, 75.0f), 627, (s32)(f32)(115.333336f + (f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)), 115.333336f, 75.0f)), 0xC1C1C1FF, 18, 3);
        v5 = name2id("subgamen");
        print_mes2(24, 60, 24, -1, -1, v5, at<u16>(a1, 20) + 468, 4);
        goto LABEL_20;
      }
    }
    else
    {
      if ( (g_pad[0].repeat & 4) == 0 )
        goto LABEL_19;
      if ( (s16)++at<u16>(a1, 20) > 2 )
      {
        at<u16>(a1, 20) = 2;
        goto LABEL_19;
      }
    }
    Se_On(0, 0, 0);
    goto LABEL_19;
  }
  if ( v2 == 1 && !arc_sync(0) )
    ++a1[1];
LABEL_20:
  v6 = name2id("subgamen");
  disp_mes(528, 20, v6, 360, 0, 255, 4);
  v7 = name2id("subgamen");
  print_mes2(24, 20, 24, -1, -1, v7, 384, 4);
  disp_sprite(0, 0, 540, 0xFFFFFFFF, 18, 6, nullptr);
  { disp_sprite(0, 0, 539, 0xFFFFFFFF, 17, 6, nullptr); return 0; }
}

// 800CBB7C help_battle_dispdamage__FP9HELP_WORK
s32 help_battle_dispdamage(u8* a1) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s16 v5 = 0;
    s32 v6 = 0;
    u64 v7 = 0;
    u64 v8 = 0;
    u64 v9 = 0;
    u64 v10 = 0;
    f64 v12 = 0;

  v2 = (s8)a1[1];
  if ( v2 != 2 )
  {
    if ( v2 == 1 && !arc_sync(0) )
      ++a1[1];
    goto LABEL_28;
  }
  v3 = at<s16>(a1, 20);
  if ( (u16)v3 )
  {
    switch ( v3 )
    {
      case 1:
        disp_sprite(24, 60, 728, 0xFFFFFFFF, 18, 5, nullptr);
        disp_sprite(24, 132, 729, 0xFFFFFFFF, 18, 5, nullptr);
        disp_sprite(24, 228, 730, 0xFFFFFFFF, 18, 5, nullptr);
        disp_sprite(24, 300, 731, 0xFFFFFFFF, 18, 5, nullptr);
        disp_sprite(224, 300, 733, 0xFFFFFFFF, 18, 5, nullptr);
        disp_sprite(24, 324, 732, 0xFFFFFFFF, 18, 5, nullptr);
        disp_sprite(224, 324, 734, 0xFFFFFFFF, 18, 5, nullptr);
        break;
      case 2:
        disp_sprite(24, 60, 735, 0xFFFFFFFF, 18, 5, nullptr);
        disp_sprite(24, 132, 736, 0xFFFFFFFF, 18, 5, nullptr);
        disp_sprite(24, 204, 737, 0xFFFFFFFF, 18, 5, nullptr);
        disp_sprite(24, 276, 739, 0xFFFFFFFF, 18, 5, nullptr);
        disp_sprite(24, 348, 740, 0xFFFFFFFF, 18, 5, nullptr);
        break;
      case 3:
        disp_sprite(24, 60, 741, 0xFFFFFFFF, 18, 5, nullptr);
        disp_sprite(224, 60, 742, 0xFFFFFFFF, 18, 5, nullptr);
        disp_sprite(24, 156, 743, 0xFFFFFFFF, 18, 5, nullptr);
        if ( check_flag(809) )
          disp_sprite(24, 228, 744, 0xFFFFFFFF, 18, 5, nullptr);
        break;
    }
  }
  else
  {
    v4 = 0;
    v5 = 60;
    do
    {
      disp_sprite(24, v5, v4++ + 723, 0xFFFFFFFF, 18, 5, nullptr);
      v5 += 72;
    }
    while ( v4 < 5 );
  }
  if ( (g_pad[0].repeat & 8) == 0 )
  {
    if ( (g_pad[0].repeat & 4) == 0 )
      goto LABEL_24;
    if ( (s16)++at<u16>(a1, 20) > 3 )
    {
      at<u16>(a1, 20) = 3;
      goto LABEL_24;
    }
LABEL_23:
    Se_On(0, 0, 0);
    goto LABEL_24;
  }
  if ( (s16)--at<u16>(a1, 20) >= 0 )
    goto LABEL_23;
  at<u16>(a1, 20) = 0;
LABEL_24:
  v6 = at<s16>(a1, 20);
  disp_sprite(616, 60, 660, 0xFFFFFFFF, 18, 6, nullptr);
  v12 = v6 ^ 0x80000000;
  disp_panel( 620, (s32)(f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v12)) ^ 0x80000000)), 86.5f, 75.0f), 627, (s32)(f32)(86.5f + (f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v12)) ^ 0x80000000)), 86.5f, 75.0f)), 0xC1C1C1FF, 18, 3);
  if ( check_flag(809) && at<u16>(a1, 20) == 3 )
  {
    v7 = name2id("subgamen");
    print_mes2(24, 60, 24, -1, -1, v7, 466, 4);
  }
  else
  {
    v8 = name2id("subgamen");
    print_mes2(24, 60, 24, -1, -1, v8, at<u16>(a1, 20) + 462, 4);
  }
LABEL_28:
  v9 = name2id("subgamen");
  disp_mes(528, 20, v9, 360, 0, 255, 4);
  v10 = name2id("subgamen");
  print_mes2(24, 20, 24, -1, -1, v10, 383, 4);
  disp_sprite(0, 0, 540, 0xFFFFFFFF, 18, 6, nullptr);
  { disp_sprite(0, 0, 539, 0xFFFFFFFF, 17, 6, nullptr); return 0; }
}

// 800CC0CC help_battle_fmh__FP9HELP_WORK
s32 help_battle_fmh(u8* a1) {
    s32 v2 = 0;
    u64 v3 = 0;
    u64 v4 = 0;
    u64 v5 = 0;

  v2 = (s8)a1[1];
  if ( v2 == 2 )
  {
    if ( g_language )
      disp_sprite(360, 60, 755, 0xFFFFFFFF, 18, 5, nullptr);
    else
      disp_sprite(324, 60, 710, 0xFFFFFFFF, 18, 5, nullptr);
    v3 = name2id("subgamen");
    print_mes2(24, 60, 24, -1, -1, v3, at<u16>(a1, 20) + 460, 4);
  }
  else if ( v2 == 1 && !arc_sync(0) )
  {
    ++a1[1];
  }
  v4 = name2id("subgamen");
  disp_mes(528, 20, v4, 360, 0, 255, 4);
  v5 = name2id("subgamen");
  print_mes2(24, 20, 24, -1, -1, v5, 382, 4);
  help_flag_on(2);
  disp_sprite(0, 0, 540, 0xFFFFFFFF, 18, 6, nullptr);
  { disp_sprite(0, 0, 539, 0xFFFFFFFF, 17, 6, nullptr); return 0; }
}

// 800CC284 help_battle_bmenu__FP9HELP_WORK
s32 help_battle_bmenu(u8* a1) {
    s32 v2 = 0;
    u64 v3 = 0;
    u64 v4 = 0;
    u64 v5 = 0;

  v2 = (s8)a1[1];
  if ( v2 == 2 )
  {
    disp_sprite(324, 60, 709, 0xFFFFFFFF, 18, 5, nullptr);
    if ( g_language == 2 )
      disp_sprite(328, 302, 722, 0xFFFFFFFF, 18, 5, nullptr);
    else
      disp_sprite(328, 326, 722, 0xFFFFFFFF, 18, 5, nullptr);
    disp_sprite(24, 156, 661, 0xFFFFFFFF, 18, 5, nullptr);
    v3 = name2id("subgamen");
    print_mes2(24, 60, 24, -1, -1, v3, at<u16>(a1, 20) + 458, 4);
  }
  else if ( v2 == 1 && !arc_sync(0) )
  {
    ++a1[1];
  }
  v4 = name2id("subgamen");
  disp_mes(528, 20, v4, 360, 0, 255, 4);
  v5 = name2id("subgamen");
  print_mes2(24, 20, 24, -1, -1, v5, 381, 4);
  disp_sprite(0, 0, 540, 0xFFFFFFFF, 18, 6, nullptr);
  { disp_sprite(0, 0, 539, 0xFFFFFFFF, 17, 6, nullptr); return 0; }
}

// 800CC474 help_battle_rotation__FP9HELP_WORK
s32 help_battle_rotation(u8* a1) {
    s32 v2 = 0;
    u64 v3 = 0;
    u64 v4 = 0;
    u64 v5 = 0;

  v2 = (s8)a1[1];
  if ( v2 == 2 )
  {
    disp_sprite(324, 60, 708, 0xFFFFFFFF, 18, 5, nullptr);
    disp_sprite(24, 156, 661, 0xFFFFFFFF, 18, 5, nullptr);
    v3 = name2id("subgamen");
    print_mes2(24, 60, 24, -1, -1, v3, at<u16>(a1, 20) + 456, 4);
  }
  else if ( v2 == 1 && !arc_sync(0) )
  {
    ++a1[1];
  }
  v4 = name2id("subgamen");
  disp_mes(528, 20, v4, 360, 0, 255, 4);
  v5 = name2id("subgamen");
  print_mes2(24, 20, 24, -1, -1, v5, 380, 4);
  help_flag_on(1);
  disp_sprite(0, 0, 540, 0xFFFFFFFF, 18, 6, nullptr);
  { disp_sprite(0, 0, 539, 0xFFFFFFFF, 17, 6, nullptr); return 0; }
}

// 800CC614 help_battle_final__FP9HELP_WORK
s32 help_battle_final(u8* a1) {
    s32 v2 = 0;
    s32 v3 = 0;
    u64 v4 = 0;
    u64 v5 = 0;
    s32 v6 = 0;
    u64 v7 = 0;
    u64 v8 = 0;
    f64 v10 = 0;

  v2 = (s8)a1[1];
  if ( v2 != 2 )
  {
    if ( v2 == 1 && !arc_sync(0) )
      ++a1[1];
    goto LABEL_44;
  }
  v3 = at<s16>(a1, 20);
  if ( (u16)v3 )
  {
    if ( v3 == 1 )
    {
      if ( g_language == 1 )
        disp_sprite(360, 60, 752, 0xFFFFFFFF, 18, 5, nullptr);
      else
        disp_sprite(324, 60, 705, 0xFFFFFFFF, 18, 5, nullptr);
      if ( g_language == 2 )
      {
        disp_sprite(24, 204, 661, 0xFFFFFFFF, 18, 5, nullptr);
        disp_sprite(24, 276, 662, 0xFFFFFFFF, 18, 5, nullptr);
      }
      else if ( g_language == 1 )
      {
        disp_sprite(24, 252, 661, 0xFFFFFFFF, 18, 5, nullptr);
        disp_sprite(24, 324, 662, 0xFFFFFFFF, 18, 5, nullptr);
      }
      else
      {
        disp_sprite(24, 228, 661, 0xFFFFFFFF, 18, 5, nullptr);
        disp_sprite(24, 300, 662, 0xFFFFFFFF, 18, 5, nullptr);
      }
    }
    else if ( v3 == 2 )
    {
      if ( g_scenario <= 4 )
      {
        if ( g_language == 1 )
          disp_sprite(360, 60, 753, 0xFFFFFFFF, 18, 5, nullptr);
        else
          disp_sprite(324, 60, 706, 0xFFFFFFFF, 18, 5, nullptr);
      }
      else if ( g_language == 1 )
      {
        disp_sprite(360, 60, 754, 0xFFFFFFFF, 18, 5, nullptr);
      }
      else
      {
        disp_sprite(324, 60, 707, 0xFFFFFFFF, 18, 5, nullptr);
      }
      disp_sprite(24, 60, 661, 0xFFFFFFFF, 18, 5, nullptr);
    }
  }
  else
  {
    if ( g_language == 1 )
      disp_sprite(360, 60, 751, 0xFFFFFFFF, 18, 5, nullptr);
    else
      disp_sprite(324, 60, 704, 0xFFFFFFFF, 18, 5, nullptr);
    if ( g_language == 2 )
      disp_sprite(24, 228, 661, 0xFFFFFFFF, 18, 5, nullptr);
    else
      disp_sprite(24, 204, 661, 0xFFFFFFFF, 18, 5, nullptr);
  }
  if ( !check_fade() )
  {
    if ( (g_pad[0].repeat & 8) != 0 )
    {
      if ( (s16)--at<u16>(a1, 20) < 0 )
      {
        at<u16>(a1, 20) = 0;
        goto LABEL_39;
      }
    }
    else
    {
      if ( (g_pad[0].repeat & 4) == 0 )
        goto LABEL_39;
      if ( (s16)++at<u16>(a1, 20) > 2 )
      {
        at<u16>(a1, 20) = 2;
        goto LABEL_39;
      }
    }
    Se_On(0, 0, 0);
  }
LABEL_39:
  if ( g_scenario > 4 && at<u16>(a1, 20) == 2 )
  {
    v4 = name2id("subgamen");
    print_mes2(24, 60, 24, -1, -1, v4, 452, 4);
  }
  else
  {
    v5 = name2id("subgamen");
    print_mes2(24, 60, 24, -1, -1, v5, at<u16>(a1, 20) + 449, 4);
  }
  v6 = at<s16>(a1, 20);
  disp_sprite(616, 60, 660, 0xFFFFFFFF, 18, 6, nullptr);
  v10 = v6 ^ 0x80000000;
  disp_panel( 620, (s32)(f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)), 115.333336f, 75.0f), 627, (s32)(f32)(115.333336f + (f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)), 115.333336f, 75.0f)), 0xC1C1C1FF, 18, 3);
LABEL_44:
  v7 = name2id("subgamen");
  disp_mes(528, 20, v7, 360, 0, 255, 4);
  v8 = name2id("subgamen");
  print_mes2(24, 20, 24, -1, -1, v8, 379, 4);
  help_flag_on(0);
  disp_sprite(0, 0, 540, 0xFFFFFFFF, 18, 6, nullptr);
  { disp_sprite(0, 0, 539, 0xFFFFFFFF, 17, 6, nullptr); return 0; }
}

// 800CCCC8 sub_800CCCC8
s32 sub_800CCCC8(u8* a1) {
  return help_battle_attack(P(a1));
}

// 800CCCCC help_battle_attack__FP9HELP_WORK
s32 help_battle_attack(u8* a1) {
    s32 v2 = 0;
    s32 v3 = 0;
    u64 v4 = 0;
    u64 v5 = 0;
    u64 v6 = 0;
    f64 v8 = 0;

  v2 = (s8)a1[1];
  if ( v2 == 2 )
  {
    disp_sprite(0, 60, 693, 0xFFFFFFFF, 18, 5, nullptr);
    if ( at<u16>(a1, 20) )
    {
      disp_sprite(24, 276, 663, 0xFFFFFFFF, 18, 5, nullptr);
      disp_sprite(24, 348, 664, 0xFFFFFFFF, 18, 5, nullptr);
    }
    else
    {
      disp_sprite(24, 276, 661, 0xFFFFFFFF, 18, 5, nullptr);
      disp_sprite(24, 348, 662, 0xFFFFFFFF, 18, 5, nullptr);
    }
    if ( (g_pad[0].repeat & 8) != 0 )
    {
      if ( (s16)--at<u16>(a1, 20) < 0 )
      {
        at<u16>(a1, 20) = 0;
LABEL_16:
        v3 = at<s16>(a1, 20);
        disp_sprite(616, 60, 660, 0xFFFFFFFF, 18, 6, nullptr);
        v8 = v3 ^ 0x80000000;
        disp_panel( 620, (s32)(f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)), 173.0f, 75.0f), 627, (s32)(f32)(173.0f + (f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v8)) ^ 0x80000000)), 173.0f, 75.0f)), 0xC1C1C1FF, 18, 3);
        v4 = name2id("subgamen");
        print_mes2(24, 60, 24, -1, -1, v4, at<u16>(a1, 20) + 427, 4);
        goto LABEL_17;
      }
    }
    else
    {
      if ( (g_pad[0].repeat & 4) == 0 )
        goto LABEL_16;
      if ( (s16)++at<u16>(a1, 20) > 1 )
      {
        at<u16>(a1, 20) = 1;
        goto LABEL_16;
      }
    }
    Se_On(0, 0, 0);
    goto LABEL_16;
  }
  if ( v2 == 1 && !arc_sync(0) )
    ++a1[1];
LABEL_17:
  v5 = name2id("subgamen");
  disp_mes(528, 20, v5, 360, 0, 255, 4);
  v6 = name2id("subgamen");
  print_mes2(24, 20, 24, -1, -1, v6, 377, 4);
  disp_sprite(0, 0, 540, 0xFFFFFFFF, 18, 6, nullptr);
  { disp_sprite(0, 0, 539, 0xFFFFFFFF, 17, 6, nullptr); return 0; }
}

// 800CCFE4 help_battle_screen__FP9HELP_WORK
s32 help_battle_screen(u8* a1) {
    s32 v2 = 0;
    u64 v3 = 0;
    u64 v4 = 0;
    u64 v5 = 0;

  v2 = (s8)a1[1];
  if ( v2 == 2 )
  {
    disp_sprite(328, 60, 692, 0xFFFFFFFF, 18, 5, nullptr);
    disp_sprite(24, 60, 661, 0xFFFFFFFF, 18, 5, nullptr);
    disp_sprite(24, 132, 662, 0xFFFFFFFF, 18, 5, nullptr);
    disp_sprite(24, 204, 663, 0xFFFFFFFF, 18, 5, nullptr);
    disp_sprite(24, 276, 664, 0xFFFFFFFF, 18, 5, nullptr);
    disp_sprite(24, 324, 665, 0xFFFFFFFF, 18, 5, nullptr);
    v3 = name2id("subgamen");
    print_mes2(24, 60, 24, -1, -1, v3, 425, 4);
  }
  else if ( v2 == 1 && !arc_sync(0) )
  {
    ++a1[1];
  }
  v4 = name2id("subgamen");
  disp_mes(528, 20, v4, 360, 0, 255, 4);
  v5 = name2id("subgamen");
  print_mes2(24, 20, 24, -1, -1, v5, 376, 4);
  disp_sprite(0, 0, 540, 0xFFFFFFFF, 18, 6, nullptr);
  { disp_sprite(0, 0, 539, 0xFFFFFFFF, 17, 6, nullptr); return 0; }
}

// 800CD1F4 help_battle_cont__FP9HELP_WORK
s32 help_battle_cont(u8* a1) {
    s32 v2 = 0;
    u64 v3 = 0;
    u64 v4 = 0;
    u64 v5 = 0;
    u64 v6 = 0;
    u64 v7 = 0;
    u64 v8 = 0;
    u64 v9 = 0;
    u64 v10 = 0;
    u64 v11 = 0;
    u64 v12 = 0;
    u64 v13 = 0;

  v2 = (s8)a1[1];
  if ( v2 == 2 )
  {
    disp_sprite(0, 0, 672, 0xFFFFFFFF, 18, 5, nullptr);
    v3 = name2id("subgamen");
    disp_mes(48, 56, v3, 416, 0, 255, 4);
    v4 = name2id("subgamen");
    disp_mes(48, 88, v4, 417, 0, 255, 4);
    v5 = name2id("subgamen");
    disp_mes(48, 120, v5, 418, 0, 255, 4);
    v6 = name2id("subgamen");
    disp_mes(24, 168, v6, 419, 0, 255, 4);
    v7 = name2id("subgamen");
    disp_mes(24, 208, v7, 420, 0, 255, 4);
    v8 = name2id("subgamen");
    disp_mes(24, 244, v8, 421, 0, 255, 4);
    v9 = name2id("subgamen");
    disp_mes(48, 328, v9, 422, 0, 255, 4);
    v10 = name2id("subgamen");
    disp_mes(48, 360, v10, 423, 0, 255, 4);
    v11 = name2id("subgamen");
    disp_mes(48, 392, v11, 424, 0, 255, 4);
  }
  else if ( v2 == 1 && !arc_sync(0) )
  {
    ++a1[1];
  }
  v12 = name2id("subgamen");
  disp_mes(528, 20, v12, 360, 0, 255, 4);
  v13 = name2id("subgamen");
  print_mes2(24, 20, 24, -1, -1, v13, 375, 4);
  disp_sprite(0, 0, 540, 0xFFFFFFFF, 18, 6, nullptr);
  { disp_sprite(0, 0, 539, 0xFFFFFFFF, 17, 6, nullptr); return 0; }
}

// 800CD4D8 help_main__FP7task_st
void help_main(task_st* t) {
    u8* v2 = nullptr;
    s32 v3 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = P(a1 + 24);
  v3 = (s8)mem<u8>(a1 + 24);
  if ( v3 == 3 )
  {
    call_fn<void>(mem<u32>(gc<u8>(0x803155D4) + 4 * (mem<s16>(a1 + 40))), a1 + 24);
    a1 = P(mem<u32>(reinterpret_cast<u8*>(v2) + 8));
    at<u32>(v2, 8) = P(a1 + 1);
    if ( (s32)(a1 + 1) <= 30 )
      return;
    goto LABEL_23;
  }
  if ( v3 >= 3 )
  {
    if ( v3 == 10 )
    {
      mem<u32>(mem<u32>(a1 + 12) + 16) = 3;
      return kill_task(P(a1));
    }
  }
  else
  {
    if ( v3 != 1 )
    {
      if ( v3 < 1 )
      {
        if ( v3 >= 0 )
        {
          make_arc_tbl(0, g_word21CE, P(mem<u32>(gc<u8>(0x80315430) + 4 * (35 * g_language + (mem<s16>(a1 + 40))))));
          make_arc_tbl(1, 99, nullptr);
          load_arc(0);
          v2[1] = 1;
          call_fn<void>(mem<u32>(gc<u8>(0x803155D4) + 4 * (at<s16>(v2, 16))), v2);
          a1 = P((u32)*v2);
          *v2 = (u8)a1 + 1;
        }
        return;
      }
      call_fn<void>(mem<u32>(gc<u8>(0x803155D4) + 4 * (mem<s16>(a1 + 40))), a1 + 24);
      if ( at<u16>(v2, 18) )
      {
        a1 = P((u32)check_fade());
        if ( a1 )
          return;
      }
LABEL_23:
      mem<u32>(t->at<u32>(12) + 16) = 2;
      return kill_task(P(t));
    }
    if ( mem<u8>(a1 + 25) == 2 )
    {
      if ( mem<u16>(a1 + 42) == 1 )
      {
        if ( (g_pad[0].trig & 0x200) != 0 )
        {
          set_fade_out();
          *v2 = 2;
          Se_On(0, 2, 0);
        }
      }
      else if ( (g_pad[0].trig & 0x200) != 0 )
      {
        *v2 = 10;
        Se_On(0, 2, 0);
      }
      else if ( (g_pad[0].trig & 0x800) != 0 )
      {
        set_fade_out();
        *v2 = 3;
        Se_On(0, 2, 0);
      }
    }
    { call_fn<s32>(mem<u32>(gc<u8>(0x803155D4) + 4 * (at<s16>(v2, 16))), v2); return; }
  }
  return;
}

// 800CD758 make_help__FP7task_stii
s32 make_help(task_st* t, s32 a2, s32 a3) {
    s16 v3 = 0;
    s16 v4 = 0;
    u8* result = nullptr;

  v3 = a3;
  v4 = a2;
  result = P((u8*)make_task(help_main, P(t), P(t->at<u32>(20) + 1)));
  mem<u8>(result + 24) = 0;
  mem<u8>(result + 25) = 0;
  mem<u16>(result + 40) = P(v4);
  mem<u16>(result + 42) = P(v3);
  mem<u16>(result + 44) = 0;
  mem<u32>(result + 32) = 0;
  return P(result);
}
