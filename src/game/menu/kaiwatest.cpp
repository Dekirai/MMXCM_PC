// kaiwatest.o: draft translation, see work/tools/dec2cpp.py.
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

// 8007EFC0 kaiwatest__FP7task_st
void kaiwatest(task_st* t) {
    alignas(8) u8 frame_[592] = {};  // original stack layout
    u8 (&saved_lr)[576] = *reinterpret_cast<u8 (*)[576]>(frame_ + 4);
    u32* v1 = nullptr;
    s32* v2 = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s16 v8 = 0;
    s16 v9 = 0;
    s16 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s16 v13 = 0;
    s16 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    char* str__FPce = nullptr;
    char* v19 = nullptr;
    s32 v20 = 0;
    s32 v21 = 0;
    u64 v22 = 0;
    u8* result = nullptr;
    u64 v24 = 0;
    u64 v25 = 0;
    s32 v26 = 0;
    s16 v27 = 0;
    u64 v28 = 0;
    u64 v29 = 0;
    char* v30 = nullptr;

  v1 = P(saved_lr);
  v2 = P((s32*)(gc<u8>(0x80251EA0)));
  v4 = 70;
  do
  {
    v5 = mem<s32>(v2 + (1));
    v2 += 2;
    v6 = mem<s32>(v2);
    mem<u32>(v1 + (1)) = P(v5);
    v1 += 2;
    mem<u32>(v1) = P(v6);
    --v4;
  }
  while ( v4 );
  mem<u32>(v1 + (1)) = P(mem<s32>(v2 + (1)));
  if ( t->at<u8>(24) != 3 && g_resetRequest )
  {
    set_fade_out();
    t->at<u8>(24) = 100;
  }
  v7 = (s8)t->at<u8>(24);
  if ( v7 == 4 )
    goto LABEL_162;
  if ( v7 >= 4 )
  {
    if ( v7 == 100 )
    {
      if ( !check_fade() )
      {
        ex_kill_task(0x24210000u, 0x242F0000u);
        mem<u32>(t->at<u32>(12) + 16) = 1;
        return kill_task(P(t));
      }
    }
    else if ( v7 < 100 )
    {
      if ( v7 == 6 )
      {
        v29 = name2id(P(*(char **)&saved_lr[4 * t->at<s16>(48) + 4]));
        disp_caption(v29, t->at<u16>(50));
        if ( (g_pad[0].trig & 0x100) != 0 || (g_pad[0].trig & 0x200) != 0 )
          t->at<u8>(24) = 0;
      }
      else if ( v7 < 6 )
      {
        disp_dic(256, 340, t->at<s16>(52), t->at<s16>(50), 0, 255, 4);
        if ( (g_pad[0].trig & 0x100) != 0 || (g_pad[0].trig & 0x200) != 0 )
          t->at<u8>(24) = 0;
      }
    }
    goto LABEL_162;
  }
  if ( v7 == 1 )
  {
    if ( !arc_sync(0) )
    {
      if ( t->at<s16>(52) >= 0 )
      {
        v20 = t->at<s16>(48);
        if ( v20 == 10 && (v21 = t->at<s16>(50), v21 >= 700) )
        {
          v22 = name2id("kaiwa02");
          result = P(get_mes_info(v22, v21));
          if ( !result )
          {
            t->at<u8>(24) = 0;
            return;
          }
          ++t->at<u8>(24);
        }
        else
        {
          v24 = name2id(P(*(char **)&saved_lr[4 * v20 + 4]));
          result = P(get_mes_info(v24, t->at<u16>(50)));
          if ( !result )
          {
            t->at<u8>(24) = 0;
            return;
          }
          ++t->at<u8>(24);
        }
      }
      else
      {
        t->at<u8>(24) = 6;
        t->at<u16>(52) = 0;
      }
    }
    goto LABEL_162;
  }
  if ( v7 >= 1 )
  {
    if ( v7 >= 3 )
    {
      v26 = t->child_done;
      if ( v26 == 1 )
      {
        t->at<u8>(24) = 0;
      }
      else if ( v26 < 100 )
      {
        if ( v26 >= 2 )
          t->at<u8>(24) = 0;
      }
      else
      {
        t->child_done = 0;
        v27 = v26 - 100;
        v28 = name2id(P(*(char **)&saved_lr[4 * t->at<s16>(48) + 4]));
        make_kaiwawin(v28, v27, P(t));
      }
    }
    else
    {
      t->child_done = 0;
      v25 = name2id(P(*(char **)&saved_lr[4 * t->at<s16>(48) + 4]));
      make_kaiwawin(v25, t->at<u16>(50), P(t));
      ++t->at<u8>(24);
    }
    goto LABEL_162;
  }
  if ( v7 >= 0 )
  {
    if ( (g_pad[0].repeat & 0x200) != 0 )
    {
      v8 = t->at<u16>(40) + 1;
      t->at<u16>(40) = P(v8);
      if ( v8 >= 2 )
        t->at<u16>(40) = 0;
    }
    if ( t->at<u16>(40) )
    {
      if ( (g_pad[0].trig & 1) != 0 )
      {
        v13 = t->at<u16>(42) + 1;
        t->at<u16>(42) = P(v13);
        if ( v13 >= 3 )
          t->at<u16>(42) = 2;
      }
      else if ( (g_pad[0].trig & 2) != 0 )
      {
        v14 = t->at<u16>(42) - 1;
        t->at<u16>(42) = P(v14);
        if ( v14 < 0 )
          t->at<u16>(42) = 0;
      }
      else
      {
        if ( (g_pad[0].repeat & 4) != 0 )
        {
          v15 = t->at<s16>(42);
          if ( (u16)v15 )
          {
            if ( v15 == 1 )
            {
              t->at<u16>(50) -= 10;
            }
            else if ( v15 == 2 )
            {
              t->at<u16>(50) -= 100;
            }
          }
          else
          {
            --t->at<u16>(50);
          }
        }
        if ( (g_pad[0].repeat & 8) != 0 )
        {
          v16 = t->at<s16>(42);
          if ( (u16)v16 )
          {
            if ( v16 == 1 )
            {
              t->at<u16>(50) += 10;
            }
            else if ( v16 == 2 )
            {
              t->at<u16>(50) += 100;
            }
          }
          else
          {
            ++t->at<u16>(50);
          }
        }
      }
      if ( t->at<s16>(50) < 0 )
        t->at<u16>(50) = 0;
      if ( t->at<s16>(50) > 1024 )
        t->at<u16>(50) = 1023;
    }
    else
    {
      if ( (g_pad[0].trig & 1) != 0 )
      {
        v9 = t->at<u16>(44) + 1;
        t->at<u16>(44) = P(v9);
        if ( v9 >= 3 )
          t->at<u16>(44) = 2;
      }
      else if ( (g_pad[0].trig & 2) != 0 )
      {
        v10 = t->at<u16>(44) - 1;
        t->at<u16>(44) = P(v10);
        if ( v10 < 0 )
          t->at<u16>(44) = 0;
      }
      else
      {
        if ( (g_pad[0].repeat & 4) != 0 )
        {
          v11 = t->at<s16>(44);
          if ( (u16)v11 )
          {
            if ( v11 == 1 )
            {
              t->at<u16>(48) -= 10;
            }
            else if ( v11 == 2 )
            {
              t->at<u16>(48) -= 100;
            }
          }
          else
          {
            --t->at<u16>(48);
          }
        }
        if ( (g_pad[0].repeat & 8) != 0 )
        {
          v12 = t->at<s16>(44);
          if ( (u16)v12 )
          {
            if ( v12 == 1 )
            {
              t->at<u16>(48) += 10;
            }
            else if ( v12 == 2 )
            {
              t->at<u16>(48) += 100;
            }
          }
          else
          {
            ++t->at<u16>(48);
          }
        }
      }
      if ( t->at<s16>(48) < 0 )
        t->at<u16>(48) = 140;
      if ( t->at<s16>(48) >= 141 )
        t->at<u16>(48) = 0;
    }
    if ( (g_pad[0].trig & 0x100) == 0 )
      goto LABEL_136;
    v17 = t->at<s16>(48);
    if ( v17 < 10 )
    {
      if ( g_language )
      {
        if ( g_language == 1 )
          make_arc_tbl(0, 1, P(mem<u32>(gc<u8>(0x802B7C64) + 4 * (v17 + 1))));
        else
          make_arc_tbl(0, 1, P(mem<u32>(gc<u8>(0x802B7C90) + 4 * (v17 + 1))));
      }
      else
      {
        make_arc_tbl(0, 1, P(mem<u32>(gc<u8>(0x802B7C38) + 4 * (v17 + 1))));
      }
LABEL_130:
      make_arc_tbl(1, 99, nullptr);
      load_arc(0);
      ++t->at<u8>(24);
      goto LABEL_136;
    }
    if ( v17 < 12 )
    {
      if ( g_language )
      {
        if ( g_language == 1 )
        {
          make_arc_tbl(0, 1, "data/scommon2F.arc");
          make_arc_tbl(1, 2, "data/mes/fre/kaiwa02.arc");
        }
        else
        {
          make_arc_tbl(0, 1, "data/scommon2G.arc");
          make_arc_tbl(1, 2, "data/mes/ger/kaiwa02.arc");
        }
      }
      else
      {
        make_arc_tbl(0, 1, "data/scommon2E.arc");
        make_arc_tbl(1, 2, "data/mes/eng/kaiwa02.arc");
      }
      make_arc_tbl(2, 99, nullptr);
      load_arc(0);
      ++t->at<u8>(24);
      goto LABEL_136;
    }
    if ( v17 == 12 )
    {
      t->at<u16>(52) = 9;
      t->at<u8>(24) = 5;
    }
    else if ( v17 == 13 )
    {
      t->at<u16>(52) = 8;
      t->at<u8>(24) = 5;
    }
    else if ( v17 >= 17 )
    {
      if ( v17 >= 20 )
      {
        switch ( v17 )
        {
          case 20:
            t->at<u16>(52) = 4;
            t->at<u8>(24) = 5;
            break;
          case 21:
            t->at<u16>(52) = 10;
            t->at<u8>(24) = 5;
            break;
          case 22:
            t->at<u16>(52) = 1;
            t->at<u8>(24) = 5;
            break;
          case 23:
            t->at<u16>(52) = 5;
            t->at<u8>(24) = 5;
            break;
          case 24:
            t->at<u16>(52) = 3;
            t->at<u8>(24) = 5;
            break;
          case 25:
            t->at<u16>(52) = 2;
            t->at<u8>(24) = 5;
            break;
          case 26:
            t->at<u16>(52) = 0;
            t->at<u8>(24) = 5;
            break;
          case 27:
            t->at<u16>(52) = 7;
            t->at<u8>(24) = 5;
            break;
          case 28:
            t->at<u16>(52) = 11;
            t->at<u8>(24) = 5;
            break;
          case 29:
            t->at<u16>(52) = 6;
            t->at<u8>(24) = 5;
            break;
          default:
            if ( v17 >= 106 )
            {
              if ( v17 != 135 )
              {
                if ( v17 == 136 )
                {
                  if ( g_language )
                  {
                    if ( g_language == 1 )
                      make_arc_tbl(0, 1, "data/scommon2F.arc");
                    else
                      make_arc_tbl(0, 1, "data/scommon2G.arc");
                  }
                  else
                  {
                    make_arc_tbl(0, 1, "data/scommon2E.arc");
                  }
                  goto LABEL_130;
                }
                if ( v17 != 137 )
                {
                  if ( v17 != 138 )
                  {
                    if ( v17 == 139 )
                    {
                      t->at<u16>(52) = 13;
                      t->at<u8>(24) = 5;
                    }
                    else if ( v17 == 140 )
                    {
                      t->at<u16>(52) = 12;
                      t->at<u8>(24) = 5;
                    }
                    else
                    {
                      t->at<u8>(24) = 2;
                    }
                    break;
                  }
                  if ( g_language )
                  {
                    if ( g_language == 1 )
                      make_arc_tbl(0, 1, "data/worldmapF.arc");
                    else
                      make_arc_tbl(0, 1, "data/worldmapG.arc");
                  }
                  else
                  {
                    make_arc_tbl(0, 1, "data/worldmapE.arc");
                  }
                  goto LABEL_130;
                }
                t->at<u8>(24) = 2;
              }
            }
            else
            {
              strcpy(P(&G<u8>(0x80530F50)), "data/demo/");
              strcat(P(&G<u8>(0x80530F50)), P(*(const char **)&saved_lr[4 * t->at<s16>(48) + 4]));
              strcat(P(&G<u8>(0x80530F50)), ".arc");
              make_arc_tbl(0, 1, P(&G<u8>(0x80530F50)));
              make_arc_tbl(1, 99, nullptr);
              load_arc(0);
              t->at<u16>(52) = -1;
              ++t->at<u8>(24);
            }
            break;
        }
      }
      else
      {
        t->at<u8>(24) = 2;
      }
    }
    else
    {
      make_arc_tbl(0, 1, "data/battle/us/b_mes.arc");
      make_arc_tbl(1, 99, nullptr);
      load_arc(0);
      ++t->at<u8>(24);
    }
LABEL_136:
    print_dfont(208, 32 * t->at<u16>(40) + 96, "*", 0xFFFFFFFF, 17, 2);
    str__FPce = P((char*)make_str( "NO     %3d %s", t->at<s16>(48), *(const char **)&saved_lr[4 * t->at<s16>(48) + 4]));
    print_dfont(224, 96, P(str__FPce), 0xFFFFFFFF, 17, 2);
    print_dfont(368 - 16 * t->at<u16>(44), 100, "_", 0xFF4040FF, 17, 2);
    print_dfont(368 - 16 * t->at<u16>(42), 132, "_", 0xFF4040FF, 17, 2);
    v19 = P((char*)make_str("NUMBER %3d", t->at<s16>(50)));
    print_dfont(224, 128, P(v19), 0xFFFFFFFF, 17, 2);
    print_dfont(164, 160, "PAD B    > CHANGE", 0x8080FFFF, 17, 2);
    print_dfont(164, 176, "PAD A    > KAIWA START", 0x8080FFFF, 17, 2);
    print_dfont(164, 192, "PAD UP   > +", 0x8080FFFF, 17, 2);
    print_dfont(164, 208, "PAD DOWN > -", 0x8080FFFF, 17, 2);
  }
LABEL_162:
  v30 = P((char*)make_str( "*** %s NO %3d", *(const char **)&saved_lr[4 * t->at<s16>(48) + 4], t->at<s16>(50)));
  print_dfont(0, 16, P(v30), 0xFFFFFFFF, 17, 2);
  return print_dfont(348, 16, "    KAIWA TEST ***", 0xFFFFFFFF, 17, 2);
}

// 8007FC24 make_kaiwatest__FP7task_st
void make_kaiwatest(task_st* t) {
    u8* task__FPFP7task_st_vP7task_stUl = nullptr;

  task__FPFP7task_st_vP7task_stUl = P((u8*)make_task( kaiwatest, P(t), 0x50000000u));
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 46) = 0;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 44) = 0;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 42) = 0;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 40) = 0;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 52) = 0;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 50) = 0;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 48) = 0;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 24) = 0;
  set_fade_in_fast();
  return clear_chr_info();
}
