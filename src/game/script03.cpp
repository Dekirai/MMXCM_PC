// script03.o: stage event scripts.
#include "game/field.h"
#include "game/gimmick.h"
#include "game/mdlware.h"
#include "game/memory.h"
#include "game/script.h"
#include "game/sound.h"
#include "game/subsystems.h"

// 8006F2B8 script03__FP7task_st
void script03(task_st* t) {
    s8 v2 = 0;
    u64 v3 = 0;
    s32 v4 = 0;
    u64 v5 = 0;
    u64 v6 = 0;
    s32 v7 = 0;
    u64 v8 = 0;
    s16 v9 = 0;
    s16 v10 = 0;
    u64 v11 = 0;
    u64 v12 = 0;
    u64 v13 = 0;
    u64 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    u64 v17 = 0;
    u64 v18 = 0;
    u64 v19 = 0;
    u64 v20 = 0;
    s32 v21 = 0;
    s32 v22 = 0;
    u64 v23 = 0;
    s32 v24 = 0;
    s16 v25 = 0;
    u64 v26 = 0;
    s32 v27 = 0;
    u64 v28 = 0;
    u64 v29 = 0;
    s32 v30 = 0;
    u64 v31 = 0;
    u64 v32 = 0;
    s32 v33 = 0;
    u64 v34 = 0;
    u64 v35 = 0;
    u64 v36 = 0;
    u64 v37 = 0;
    s32 v38 = 0;
    u64 v39 = 0;
    u64 v40 = 0;
    s32 v41 = 0;
    u64 v42 = 0;
    u64 v43 = 0;
    u64 v44 = 0;
    u64 v45 = 0;
    u64 v46 = 0;
    u64 v47 = 0;
    u64 v48 = 0;
    u64 v49 = 0;
    u64 v50 = 0;
    s32 v51 = 0;
    u64 v52 = 0;
    u64 v53 = 0;
    u64 v54 = 0;
    u64 v55 = 0;
    u64 v56 = 0;
    s32 v57 = 0;
    u64 v58 = 0;
    u64 v59 = 0;
    u64 v60 = 0;
    u64 v61 = 0;
    s32 v62 = 0;
    s32 v63 = 0;
    s32 v64 = 0;
    u64 v65 = 0;
    u64 v66 = 0;
    s32 v67 = 0;
    s32 v68 = 0;
    s32 v69 = 0;
    s32 v70 = 0;
    s32 v71 = 0;
    s32 v72 = 0;
    u64 v73 = 0;
    u64 v74 = 0;
    s32 v75 = 0;
    u64 v76 = 0;
    u64 v77 = 0;
    u64 v78 = 0;
    s32 v79 = 0;
    s16 v80 = 0;
    s32 v81 = 0;
    u64 v82 = 0;
    u64 v83 = 0;
    s32 v84 = 0;
    u64 v85 = 0;
    u64 v86 = 0;
    s32 v87 = 0;
    u64 v88 = 0;
    u64 v89 = 0;
    s32 v90 = 0;
    u64 v91 = 0;
    u64 v92 = 0;
    s32 v93 = 0;
    u64 v94 = 0;
    u64 v95 = 0;
    s32 v96 = 0;
    u64 v97 = 0;
    u64 v98 = 0;
    s32 v99 = 0;
    u64 v100 = 0;
    u64 v101 = 0;
    s32 v102 = 0;
    u64 v103 = 0;
    u64 v104 = 0;
    s16 v105 = 0;
    u64 v106 = 0;
    u64 v107 = 0;
    u64 v108 = 0;
    u64 v109 = 0;
    u64 v110 = 0;
    u64 v111 = 0;
    u64 v112 = 0;
    u64 v113 = 0;
    s16 v114 = 0;
    u64 v115 = 0;
    u64 v116 = 0;
    s32 v117 = 0;
    u64 v118 = 0;
    u64 v119 = 0;
    u64 v120 = 0;
    u64 v121 = 0;
    s16 v122 = 0;
    u64 v123 = 0;
    s32 v124 = 0;
    u64 v125 = 0;
    s16 v126 = 0;
    u64 v127 = 0;
    s32 v128 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  switch ( mem<u16>(a1 + 40) )
  {
    case 0xFD:
      if ( !mem<u8>(a1 + 24) )
        goto LABEL_725;
      break;
    case 0xFE:
      if ( !mem<u8>(a1 + 24) )
      {
        if ( check_flag(800) )
          goto LABEL_738;
        a1 = (u32)gc<u8>(0x803E0000);
        if ( !g_plMode )
        {
          flag_on(800);
          g_gameMode = 4;
          g_gameMode2 = 19;
          mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
          mem<u32>(t->at<u32>(12) + 16) = 1;
          kill_task(t);
        }
      }
      break;
    case 0xFF:
      if ( !mem<u8>(a1 + 24) )
      {
        if ( !check_flag(801) )
        {
          flag_on(801);
          g_gameMode = 4;
          g_gameMode2 = 20;
          mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
          pl_add(3);
          flag_on(769);
          flag_off(313);
        }
        goto LABEL_738;
      }
      break;
    case 0x100:
      v2 = mem<u8>(a1 + 24);
      if ( v2 == 3 )
      {
        g_plBlend = 19;
        g_plCollide = 0;
        g_plFloorColor = mem<u32>(a1 + 32) | g_plFloorColor & 0xFFFFFF00;
        disp_wire_chr(1.0f, 1.0f, 255);
        a1 = t->at<u32>(32);
        t->at<u32>(32) = a1 - 8;
        if ( t->at<s32>(32) <= 0 )
        {
          t->at<u32>(32) = 0;
          ++t->at<u8>(24);
        }
      }
      else if ( v2 >= 3 )
      {
        if ( v2 <= 4 )
        {
          disp_wire_chr((f32)((f32)(100.0 - ((f64)(s32)(mem<u32>(a1 + 32)))) / 100.0f), 1.0f, 255);
          a1 = t->at<u32>(32);
          t->at<u32>(32) = a1 + 10;
          if ( (s32)(a1 + 10) >= 100 )
          {
            flag_off(817);
            t->at<u32>(32) = 0;
            set_fade_color(0xFFu, 0xFFu, 0xFFu);
            g_gameMode2 = 197189;
            mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
            mem<u32>(t->at<u32>(12) + 16) = 1;
            ++t->at<u8>(24);
          }
        }
      }
      else if ( v2 == 1 )
      {
        a1 = mem<u32>(a1 + 16);
        if ( a1 == (u32)1 )
        {
          t->at<u32>(32) = 255;
          ++t->at<u8>(24);
        }
        else if ( (s32)a1 >= 100 )
        {
          goto LABEL_678;
        }
      }
      else if ( v2 >= 1 )
      {
        g_plBlend = 19;
        g_plCollide = 0;
        a1 = (u32)(mem<u32>(a1 + 32) | g_plFloorColor & 0xFFFFFF00);
        g_plFloorColor = t->at<u32>(32) | g_plFloorColor & 0xFFFFFF00;
        t->at<u8>(24) = v2 + 1;
      }
      else if ( v2 >= 0 )
      {
        mem<u32>(a1 + 32) = 0;
        mem<u32>(a1 + 16) = 0;
        v3 = name2id("kaiwa03");
        make_kaiwawin(v3, 0, t);
        ++t->at<u8>(24);
      }
      break;
    case 0x101:
      v4 = (s8)mem<u8>(a1 + 24);
      if ( v4 == 2 )
      {
        g_plFloorColor &= 0xFFFFFF00;
        a1 = mem<u32>(a1 + 32);
        t->at<u32>(32) = a1 + 1;
        if ( (s32)a1 >= 20 )
        {
          t->at<u32>(32) = 0;
          ++t->at<u8>(24);
        }
      }
      else if ( v4 >= 2 )
      {
        if ( v4 < 4 )
        {
          g_plBlend = 19;
          g_plCollide = 0;
          v7 = mem<u32>(a1 + 32);
          g_plFloorColor = v7 | (u16)(byte2(g_plFloorColor) << 8) | g_plFloorColor & 0xFFFF0000;
          mem<u32>(a1 + 32) = v7 + 8;
          if ( mem<s32>(a1 + 32) >= 255 )
          {
            g_plMode = 0;
            g_plStep = 0;
            g_plCollide = 1;
            g_plBlend = 17;
            mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
            kill_task(P(a1));
          }
        }
      }
      else if ( mem<u8>(a1 + 24) )
      {
        if ( v4 >= 0 )
        {
          eventeye_on(
            0,
            -43711.0f,
            -1750.0f,
            -605.0f,
            -44401.0f,
            -1350.0f,
            2223.0f,
            55);
          a1 = t->child_done;
          if ( a1 == (u32)1 )
          {
            t->at<u8>(25) = -1;
            g_plMode = 0;
            g_plStep = 0;
            g_plCollide = 1;
            g_plBlend = 17;
            mem<u32>(t->at<u32>(12) + 16) = 1;
            kill_task(t);
          }
          else if ( (s32)a1 >= 100 )
          {
            goto LABEL_678;
          }
        }
      }
      else if ( check_flag(789) )
      {
        if ( check_flag(817) )
          goto LABEL_738;
        flag_on(817);
        g_plBlend = 19;
        g_plCollide = 0;
        g_plMode = 2;
        g_plStep = 0;
        g_plFloorColor &= 0xFFFFFF00;
        t->at<u32>(32) = 0;
        t->at<u8>(24) = 2;
        a1 = (u32)gc<u8>(0x803E0000);
      }
      else
      {
        flag_on(789);
        flag_on(817);
        t->at<u32>(32) = 0;
        g_plMode = 2;
        g_plStep = 0;
        t->child_done = 0;
        v5 = name2id("kaiwa03");
        make_kaiwawin(v5, 1, t);
        t->at<u8>(25) = 0;
        v6 = name2id("f03");
        make_npc_face(0, v6, (s8*)&t->at<u8>(25), P(t->at<u32>(20) + 1), t);
        ++t->at<u8>(24);
      }
      break;
    case 0x102:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        eventeye_on(
          0,
          -12700.0f,
          -3550.0f,
          0.0f,
          -9400.0f,
          -2450.0f,
          0.0f,
          54);
        a1 = t->child_done;
        if ( a1 == (u32)1 )
        {
          t->at<u8>(25) = -1;
          g_plMode = 0;
          g_plStep = 0;
          mem<u32>(t->at<u32>(12) + 16) = 1;
          kill_task(t);
        }
        else if ( (s32)a1 >= 100 )
        {
          v9 = (u16)a1 - 100;
          v10 = v9;
          t->child_done = 0;
          if ( v9 == 82 )
          {
            t->at<u8>(25) = 4;
            v11 = name2id("f03");
            make_npc_face(0, v11, (s8*)&t->at<u8>(25), P(t->at<u32>(20) + 1), t);
          }
          else if ( v9 == 83 )
          {
            t->at<u8>(25) = 1;
          }
          goto LABEL_64;
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        if ( check_flag(820) )
          goto LABEL_738;
        a1 = (u32)gc<u8>(0x803E0000);
        if ( !g_plMode )
        {
          eventeye_on(
            0,
            -12700.0f,
            -3550.0f,
            0.0f,
            -9400.0f,
            -2450.0f,
            0.0f,
            54);
          flag_on(820);
          flag_on(828);
          g_plMode = 2;
          g_plStep = 0;
          t->child_done = 0;
          v8 = name2id("kaiwa03");
          make_kaiwawin(v8, 81, t);
          ++t->at<u8>(24);
        }
      }
      break;
    case 0x103:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        eventeye_on(
          0,
          39000.0f,
          -750.0f,
          800.0f,
          41000.0f,
          -1500.0f,
          3000.0f,
          54);
        a1 = t->child_done;
        if ( a1 == (u32)1 )
        {
          g_gameMode = 8;
          g_gameMode2 = 268435469;
          mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
          mem<u32>(t->at<u32>(12) + 16) = 1;
          flag_on(772);
          kill_task(t);
        }
        else if ( (s32)a1 >= 100 )
        {
          v15 = (s16)((u16)a1 - 100);
          if ( v15 == 26 )
          {
            t->at<u8>(25) = 62;
          }
          else if ( v15 == 27 )
          {
            t->at<u8>(25) = 53;
          }
          goto LABEL_289;
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        if ( check_flag(819) )
          goto LABEL_738;
        flag_on(819);
        g_plMode = 2;
        g_plStep = 0;
        t->child_done = 0;
        v13 = name2id("kaiwa03");
        make_kaiwawin(v13, 29, t);
        t->at<u8>(25) = 0;
        v14 = name2id("ff5");
        make_npc_face(0, v14, (s8*)&t->at<u8>(25), P(t->at<u32>(20) + 1), t);
        ++t->at<u8>(24);
      }
      break;
    case 0x104:
      v16 = (s8)mem<u8>(a1 + 24);
      if ( v16 == 1 )
      {
        eventeye_on(
          0,
          -3000.0f,
          -750.0f,
          -5000.0f,
          -3000.0f,
          -1250.0f,
          -2500.0f,
          54);
        a1 = t->child_done;
        if ( a1 == (u32)1 )
        {
          t->at<u8>(25) = -1;
          g_gameMode = 8;
          g_gameMode2 = 268435467;
          mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
          mem<u32>(t->at<u32>(12) + 16) = 1;
          flag_on(771);
          kill_task(t);
        }
        else if ( (s32)a1 >= 100 )
        {
          v15 = (s16)((u16)a1 - 100);
          if ( v15 == 20 )
          {
            t->at<u8>(25) = 15;
          }
          else if ( v15 == 21 )
          {
            t->at<u8>(25) = 62;
          }
          goto LABEL_289;
        }
      }
      else if ( v16 >= 1 )
      {
        if ( v16 < 3 )
        {
          v21 = mem<u32>(a1 + 16);
          if ( v21 == 1 )
            goto LABEL_98;
          if ( v21 >= 100 )
          {
            v15 = (s16)(v21 - 100);
            if ( v15 == 23 )
            {
              mem<u8>(a1 + 25) = 4;
            }
            else if ( v15 == 24 )
            {
              mem<u8>(a1 + 25) = 1;
            }
            goto LABEL_289;
          }
        }
      }
      else if ( v16 >= 0 )
      {
        if ( check_flag(818) )
        {
          if ( check_flag(796) )
            goto LABEL_738;
          flag_on(796);
          g_plMode = 2;
          g_plStep = 0;
          t->child_done = 0;
          v19 = name2id("kaiwa03");
          make_kaiwawin(v19, 22, t);
          t->at<u8>(25) = 0;
          v20 = name2id("f04");
          make_npc_face(0, v20, (s8*)&t->at<u8>(25), P(t->at<u32>(20) + 1), t);
          t->at<u8>(24) = 2;
        }
        else
        {
          flag_on(818);
          g_plMode = 2;
          g_plStep = 0;
          t->child_done = 0;
          v17 = name2id("kaiwa03");
          make_kaiwawin(v17, 28, t);
          t->at<u8>(25) = 0;
          v18 = name2id("ff5");
          make_npc_face(0, v18, (s8*)&t->at<u8>(25), P(t->at<u32>(20) + 1), t);
          ++t->at<u8>(24);
        }
      }
      break;
    case 0x105:
      v22 = (s8)mem<u8>(a1 + 24);
      if ( v22 == 2 )
      {
        a1 = mem<u32>(a1 + 32);
        t->at<u32>(32) = a1 + 1;
        if ( (s32)(a1 + 1) > 90 )
        {
          g_plAnim = 8;
          g_plMode = 7;
          g_plStep = 0;
          t->child_done = 0;
          v23 = name2id("kaiwa03");
          make_kaiwawin(v23, 61, t);
          ++t->at<u8>(24);
        }
      }
      else if ( v22 >= 2 )
      {
        if ( v22 < 4 )
        {
          v24 = mem<u32>(a1 + 16);
          if ( v24 == 1 )
          {
            g_gameMode2 = rds16(ptr<u8>(rd32(rd32(gc<u8>(0x802BDD08) + 4 * (32 * g_stage + g_area)) + 16)))
                           | (g_stage << 16)
                           | (g_area << 8);
            g_gameMode = 8;
            mem<u32>(mem<u32>(mem<u32>(a1 + 12) + 12) + 16) = 1;
            mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
            kill_task(P(a1));
          }
          else if ( v24 >= 100 )
          {
            mem<u32>(a1 + 16) = 0;
            v25 = v24 - 100;
            v26 = name2id("kaiwa03");
            make_kaiwawin(v26, v25, t);
          }
        }
      }
      else if ( mem<u8>(a1 + 24) )
      {
        if ( v22 >= 0 )
        {
          a1 = mem<u32>(a1 + 32);
          t->at<u32>(32) = a1 + 1;
          if ( (s32)(a1 + 1) > 60 )
          {
            Se_On(0, 106, 0);
            t->at<u32>(32) = 0;
            ++t->at<u8>(24);
          }
        }
      }
      else
      {
        g_plMode = 2;
        g_plStep = 0;
        mem<u32>(a1 + 32) = 0;
        a1 = (u32)mem<u8>(a1 + 24);
        t->at<u8>(24) = (u8)a1 + 1;
      }
      break;
    case 0x106:
      v27 = (s8)mem<u8>(a1 + 24);
      if ( v27 == 2 )
      {
        a1 = mem<u32>(a1 + 32);
        t->at<u32>(32) = a1 + 1;
        if ( (s32)(a1 + 1) > 90 )
        {
          t->at<u32>(32) = 0;
          ++t->at<u8>(24);
        }
      }
      else if ( v27 >= 2 )
      {
        if ( v27 < 4 )
        {
          eventeye_on(
            0,
            15000.0f,
            -1000.0f,
            -24500.0f,
            13700.0f,
            -1000.0f,
            -27700.0f,
            54);
          a1 = t->at<u32>(32);
          t->at<u32>(32) = a1 + 1;
          if ( t->at<u32>(32) == 60 )
          {
            flag_on(829);
            a1 = (u32)Se_On(0, 50, 0);
          }
          if ( t->at<s32>(32) > 150 )
            goto LABEL_688;
        }
      }
      else
      {
        if ( !mem<u8>(a1 + 24) )
        {
          if ( check_flag(829) )
            goto LABEL_738;
          goto LABEL_441;
        }
        if ( v27 >= 0 )
        {
          a1 = mem<u32>(a1 + 32);
          t->at<u32>(32) = a1 + 1;
          if ( (s32)(a1 + 1) > 60 )
            goto LABEL_444;
        }
      }
      break;
    case 0x107:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v30 = mem<u32>(a1 + 16);
        if ( v30 == 1 )
          goto LABEL_725;
        if ( v30 >= 100 )
          goto LABEL_734;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        if ( check_flag(794) )
        {
          v29 = name2id("kaiwa03");
          make_kaiwawin(v29, 11, t);
        }
        else
        {
          item_add(131116);
          flag_on(794);
          v28 = name2id("kaiwa03");
          make_kaiwawin(v28, 10, t);
        }
        ++t->at<u8>(24);
      }
      break;
    case 0x108:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        a1 = mem<u32>(a1 + 16);
        if ( a1 == (u32)1 )
        {
          flag_on(1917);
          mem<u32>(t->at<u32>(12) + 16) = 1;
          kill_task(t);
        }
        else if ( (s32)a1 >= 100 )
        {
          goto LABEL_678;
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        if ( check_flag(790) )
        {
          v32 = name2id("kaiwa03");
          make_kaiwawin(v32, 7, t);
        }
        else
        {
          flag_on(790);
          v31 = name2id("kaiwa03");
          make_kaiwawin(v31, 6, t);
        }
        ++t->at<u8>(24);
      }
      break;
    case 0x109:
      v33 = (s8)mem<u8>(a1 + 24);
      if ( v33 == 2 )
      {
        a1 = mem<u32>(a1 + 32);
        t->at<u32>(32) = a1 + 1;
        if ( (s32)a1 > 10 )
        {
          g_gameMode = 8;
          g_gameMode2 = 268435468;
          mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
          mem<u32>(t->at<u32>(12) + 16) = 1;
          flag_on(774);
          flag_off(775);
        }
      }
      else if ( v33 >= 2 )
      {
        if ( v33 < 4 )
        {
          v30 = mem<u32>(a1 + 16);
          if ( v30 == 1 )
            goto LABEL_725;
          if ( v30 >= 100 )
            goto LABEL_734;
        }
      }
      else if ( mem<u8>(a1 + 24) )
      {
        if ( v33 >= 0 )
        {
          a1 = mem<u32>(a1 + 16);
          if ( a1 == (u32)1 )
            goto LABEL_169;
          if ( (s32)a1 >= 100 )
            goto LABEL_678;
        }
      }
      else
      {
        mem<u32>(a1 + 16) = 0;
        if ( check_flag(791) )
        {
          v35 = name2id("kaiwa03");
          make_kaiwawin(v35, 13, t);
          t->at<u8>(24) = 3;
        }
        else
        {
          flag_on(791);
          v34 = name2id("kaiwa03");
          make_kaiwawin(v34, 12, t);
          ++t->at<u8>(24);
        }
      }
      break;
    case 0x10A:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v30 = mem<u32>(a1 + 16);
        if ( v30 == 1 )
          goto LABEL_725;
        if ( v30 >= 100 )
          goto LABEL_734;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        if ( check_flag(792) )
        {
          v37 = name2id("kaiwa03");
          make_kaiwawin(v37, 9, t);
        }
        else
        {
          flag_on(792);
          v36 = name2id("kaiwa03");
          make_kaiwawin(v36, 8, t);
        }
        ++t->at<u8>(24);
      }
      break;
    case 0x10B:
      v38 = (s8)mem<u8>(a1 + 24);
      if ( v38 == 2 )
      {
        a1 = mem<u32>(a1 + 32);
        t->at<u32>(32) = a1 + 1;
        if ( (s32)a1 > 10 )
        {
          g_gameMode = 8;
          g_gameMode2 = 268435470;
          mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
          mem<u32>(t->at<u32>(12) + 16) = 1;
          flag_on(777);
          flag_off(778);
        }
      }
      else if ( v38 >= 2 )
      {
        if ( v38 < 4 )
        {
          v30 = mem<u32>(a1 + 16);
          if ( v30 == 1 )
            goto LABEL_725;
          if ( v30 >= 100 )
            goto LABEL_734;
        }
      }
      else if ( mem<u8>(a1 + 24) )
      {
        if ( v38 >= 0 )
        {
          a1 = mem<u32>(a1 + 16);
          if ( a1 == (u32)1 )
          {
LABEL_169:
            g_plAnim = 8;
            g_plMode = 7;
            g_plStep = 0;
            t->at<u32>(32) = 0;
            ++t->at<u8>(24);
          }
          else if ( (s32)a1 >= 100 )
          {
            goto LABEL_678;
          }
        }
      }
      else
      {
        mem<u32>(a1 + 16) = 0;
        if ( check_flag(793) )
        {
          v40 = name2id("kaiwa03");
          make_kaiwawin(v40, 15, t);
          t->at<u8>(24) = 3;
        }
        else
        {
          flag_on(793);
          v39 = name2id("kaiwa03");
          make_kaiwawin(v39, 14, t);
          ++t->at<u8>(24);
        }
      }
      break;
    case 0x10C:
      v41 = (s8)mem<u8>(a1 + 24);
      if ( v41 == 1 )
      {
        mem<u32>(a1 + 32) += 6;
        if ( mem<s32>(a1 + 32) > 255 )
        {
          mem<u32>(a1 + 32) = 255;
          g_gameMode = 4;
          g_gameMode2 = 21;
          mem<u32>(mem<u32>(mem<u32>(a1 + 12) + 12) + 16) = 1;
          ++mem<u8>(a1 + 24);
        }
        disp_panel(0, 0, 640, 448, P(mem<u32>(a1 + 32)), 18, 4);
      }
      else if ( v41 >= 1 )
      {
        if ( v41 < 3 )
          disp_panel(0, 0, 640, 448, 0xFFu, 18, 4);
      }
      else if ( v41 >= 0 )
      {
        if ( check_flag(802) )
          goto LABEL_738;
        flag_on(802);
        g_gameMode = 4;
        g_gameMode2 = 21;
        a1 = mem<u32>(t->at<u32>(12) + 12);
        mem<u32>(a1 + 16) = 1;
      }
      break;
    case 0x10D:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        eventeye_on(
          0,
          -3000.0f,
          -1500.0f,
          16000.0f,
          -5000.0f,
          -1000.0f,
          14000.0f,
          54);
        a1 = t->child_done;
        if ( a1 == (u32)1 )
        {
          g_gameMode = 8;
          g_gameMode2 = 268435471;
          mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
          mem<u32>(t->at<u32>(12) + 16) = 1;
          kill_task(t);
          flag_on(780);
          flag_on(781);
          flag_off(782);
          flag_on(783);
          flag_on(808);
        }
        else if ( (s32)a1 >= 100 )
        {
          goto LABEL_678;
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        v42 = name2id("kaiwa03");
        make_kaiwawin(v42, 46, t);
        ++t->at<u8>(24);
      }
      break;
    case 0x10E:
      switch ( mem<u8>(a1 + 24) )
      {
        case 0u:
          if ( check_flag(812) )
            goto LABEL_738;
          flag_on(812);
          g_plMode = 2;
          g_plStep = 0;
          Se_On(0, 332, 0);
          t->at<u32>(32) = 0;
          ++t->at<u8>(24);
          break;
        case 1u:
          a1 = mem<u32>(a1 + 32);
          t->at<u32>(32) = a1 + 1;
          if ( (s32)(a1 + 1) > 60 )
          {
            t->child_done = 0;
            v43 = name2id("kaiwa03");
            make_kaiwawin(v43, 56, t);
            t->at<u8>(25) = 0x80;
            v44 = name2id("f08");
            make_npc_face(0, v44, (s8*)&t->at<u8>(25), P(t->at<u32>(20) + 1), t);
            ++t->at<u8>(24);
          }
          break;
        case 2u:
          a1 = mem<u32>(a1 + 16);
          if ( a1 == (u32)1 )
          {
            t->at<u8>(25) = -1;
            t->at<u32>(32) = 0;
            ++t->at<u8>(24);
          }
          else if ( (s32)a1 >= 100 )
          {
            goto LABEL_678;
          }
          break;
        case 3u:
          a1 = mem<u32>(a1 + 32);
          t->at<u32>(32) = a1 + 1;
          if ( (s32)(a1 + 1) > 10 )
          {
            t->at<u32>(32) = 0;
            ++t->at<u8>(24);
          }
          break;
        case 4u:
          eventeye_on(
            0,
            11000.0f,
            -2000.0f,
            -26000.0f,
            14000.0f,
            0.0f,
            -28000.0f,
            54);
          a1 = t->at<u32>(32);
          t->at<u32>(32) = a1 + 1;
          if ( (s32)(a1 + 1) > 60 )
          {
            t->child_done = 0;
            v45 = name2id("kaiwa03");
            make_kaiwawin(v45, 63, t);
            t->at<u8>(25) = 0x80;
            v46 = name2id("f08");
            make_npc_face(0, v46, (s8*)&t->at<u8>(25), P(t->at<u32>(20) + 1), t);
            ++t->at<u8>(24);
          }
          break;
        case 5u:
          eventeye_on(
            0,
            11000.0f,
            -2000.0f,
            -26000.0f,
            14000.0f,
            0.0f,
            -28000.0f,
            54);
          a1 = t->child_done;
          if ( a1 == (u32)1 )
          {
            t->at<u32>(32) = 0;
            t->at<u8>(25) = -1;
            ++t->at<u8>(24);
          }
          else if ( (s32)a1 >= 100 )
          {
            goto LABEL_678;
          }
          break;
        case 6u:
          eventeye_on(
            0,
            11000.0f,
            -2000.0f,
            -26000.0f,
            14000.0f,
            0.0f,
            -28000.0f,
            54);
          a1 = t->at<u32>(32);
          t->at<u32>(32) = a1 + 1;
          if ( (s32)(a1 + 1) > 10 )
          {
            t->child_done = 0;
            v47 = name2id("kaiwa03");
            make_kaiwawin(v47, 120, t);
            t->at<u8>(25) = 0x80;
            v48 = name2id("f08");
            make_npc_face(0, v48, (s8*)&t->at<u8>(25), P(t->at<u32>(20) + 1), t);
            ++t->at<u8>(24);
          }
          break;
        case 7u:
          a1 = mem<u32>(a1 + 16);
          if ( a1 == (u32)1 )
          {
            t->at<u8>(25) = -1;
            t->at<u32>(32) = 0;
            ++t->at<u8>(24);
          }
          else if ( (s32)a1 >= 100 )
          {
            goto LABEL_678;
          }
          break;
        case 8u:
          eventeye_on(
            0,
            5406.0f,
            -2150.0f,
            -27980.0f,
            9698.0f,
            -1050.0f,
            -27990.0f,
            54);
          a1 = t->at<u32>(32);
          t->at<u32>(32) = a1 + 1;
          if ( t->at<u32>(32) == 60 )
          {
            Se_On(0, 108, 0);
            flag_on(837);
          }
          if ( t->at<u32>(32) == 120 )
          {
            Se_On(0, 107, 0);
            flag_on(836);
          }
          if ( t->at<u32>(32) == 180 )
          {
            t->child_done = 0;
            v49 = name2id("kaiwa03");
            make_kaiwawin(v49, 57, t);
            t->at<u8>(25) = 0;
            v50 = name2id("f03");
            make_npc_face(0, v50, (s8*)&t->at<u8>(25), P(t->at<u32>(20) + 1), t);
            ++t->at<u8>(24);
          }
          break;
        case 9u:
          v30 = mem<u32>(a1 + 16);
          if ( v30 == 1 )
          {
            mem<u32>(a1 + 32) = 0;
            mem<u8>(a1 + 25) = -1;
            g_plMode = 0;
            g_plStep = 0;
            mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
            kill_task(P(a1));
          }
          else if ( v30 >= 100 )
          {
            goto LABEL_734;
          }
          break;
        default:
          return;
      }
      break;
    case 0x110:
      if ( !mem<u8>(a1 + 24) )
      {
        last_door_flg_on();
        if ( check_flag(806) )
        {
          g_gameMode = 7;
          g_gameMode2 = 199769;
        }
        else
        {
          minimap_flag_on2(12, 0);
          flag_on(806);
          g_gameMode = 4;
          g_gameMode2 = 25;
        }
        goto LABEL_738;
      }
      break;
    case 0x111:
      v51 = (s8)mem<u8>(a1 + 24);
      if ( v51 == 1 )
      {
        v30 = mem<u32>(a1 + 16);
        if ( v30 == 1 )
          goto LABEL_725;
        if ( v30 >= 100 )
          goto LABEL_734;
      }
      else if ( v51 >= 1 )
      {
        if ( v51 < 3 && mem<u32>(a1 + 16) == 1 )
          goto LABEL_362;
      }
      else if ( v51 >= 0 )
      {
        mem<u32>(a1 + 16) = 0;
        if ( check_flag(824) )
        {
          v53 = name2id("kaiwa03");
          make_kaiwawin(v53, 38, t);
          t->at<u8>(24) = 2;
        }
        else
        {
          v52 = name2id("kaiwa03");
          make_kaiwawin(v52, 37, t);
          t->at<u8>(24) = 1;
        }
      }
      break;
    case 0x112:
      if ( !mem<u8>(a1 + 24) )
      {
        Se_On(0, 106, 0);
        mem<u32>(t->at<u32>(12) + 16) = 1;
        kill_task(t);
      }
      break;
    case 0x113:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        a1 = mem<u32>(a1 + 16);
        if ( a1 == (u32)1 )
        {
          t->at<u8>(25) = -1;
          flag_on(784);
          flag_on(785);
          flag_off(786);
          flag_off(787);
          flag_on(805);
          flag_on(827);
          g_gameMode = 4;
          g_gameMode2 = 23;
          mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
          pl_del(3);
          flag_on(313);
          mem<u32>(t->at<u32>(12) + 16) = 1;
          kill_task(t);
        }
        else if ( (s32)a1 >= 100 )
        {
          v15 = (s16)((u16)a1 - 100);
          if ( v15 == 67 )
            t->at<u8>(25) = -119;
LABEL_289:
          t->child_done = 0;
          v56 = name2id("kaiwa03");
          make_kaiwawin(v56, v15, t);
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        if ( check_flag(805) )
          goto LABEL_738;
        g_plMode = 2;
        g_plStep = 0;
        t->child_done = 0;
        t->at<u8>(25) = 0;
        v54 = name2id("f03");
        make_npc_face(0, v54, (s8*)&t->at<u8>(25), P(t->at<u32>(20) + 1), t);
        v55 = name2id("kaiwa03");
        make_kaiwawin(v55, 66, t);
        ++t->at<u8>(24);
      }
      break;
    case 0x114:
      v57 = (s8)mem<u8>(a1 + 24);
      if ( v57 == 1 )
      {
        v30 = mem<u32>(a1 + 16);
        if ( v30 == 1 )
          goto LABEL_725;
        if ( v30 >= 100 )
          goto LABEL_734;
      }
      else if ( v57 >= 1 )
      {
        if ( v57 < 3 )
        {
          v30 = mem<u32>(a1 + 16);
          if ( v30 == 1 )
            goto LABEL_362;
          if ( v30 >= 100 )
            goto LABEL_734;
        }
      }
      else if ( v57 >= 0 )
      {
        mem<u32>(a1 + 16) = 0;
        if ( check_flag(825) )
        {
          v59 = name2id("kaiwa03");
          make_kaiwawin(v59, 17, t);
          t->at<u8>(24) = 2;
        }
        else
        {
          v58 = name2id("kaiwa03");
          make_kaiwawin(v58, 16, t);
          t->at<u8>(24) = 1;
        }
      }
      break;
    case 0x115:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v30 = mem<u32>(a1 + 16);
        if ( v30 == 1 )
          goto LABEL_725;
        if ( v30 >= 100 )
          goto LABEL_734;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        if ( check_flag(797) )
        {
          v61 = name2id("kaiwa03");
          make_kaiwawin(v61, 72, t);
        }
        else
        {
          flag_on(797);
          flag_on(798);
          v60 = name2id("kaiwa03");
          make_kaiwawin(v60, 69, t);
        }
        ++t->at<u8>(24);
      }
      break;
    case 0x117:
      v62 = (s8)mem<u8>(a1 + 24);
      if ( v62 == 2 )
      {
        a1 = mem<u32>(a1 + 32);
        t->at<u32>(32) = a1 + 1;
        if ( (s32)(a1 + 1) > 90 )
        {
          t->at<u32>(32) = 0;
          ++t->at<u8>(24);
        }
      }
      else if ( v62 >= 2 )
      {
        if ( v62 < 4 )
        {
          eventeye_on(
            0,
            4300.0f,
            -1000.0f,
            -2500.0f,
            1500.0f,
            -1000.0f,
            -1300.0f,
            54);
          a1 = t->at<u32>(32);
          t->at<u32>(32) = a1 + 1;
          if ( t->at<u32>(32) == 60 )
          {
            flag_on(831);
            a1 = (u32)Se_On(0, 50, 0);
          }
          if ( t->at<s32>(32) > 150 )
            goto LABEL_688;
        }
      }
      else
      {
        if ( !mem<u8>(a1 + 24) )
        {
          if ( !check_flag(831) )
            goto LABEL_441;
          goto LABEL_738;
        }
        if ( v62 >= 0 )
        {
          a1 = mem<u32>(a1 + 32);
          t->at<u32>(32) = a1 + 1;
          if ( (s32)(a1 + 1) > 60 )
            goto LABEL_444;
        }
      }
      break;
    case 0x118:
      v63 = (s8)mem<u8>(a1 + 24);
      if ( v63 == 2 )
      {
        a1 = mem<u32>(a1 + 32);
        t->at<u32>(32) = a1 + 1;
        if ( (s32)(a1 + 1) > 90 )
        {
          t->at<u32>(32) = 0;
          ++t->at<u8>(24);
        }
      }
      else if ( v63 >= 2 )
      {
        if ( v63 < 4 )
        {
          eventeye_on(
            0,
            -5000.0f,
            -1000.0f,
            -2300.0f,
            500.0f,
            -1000.0f,
            -1350.0f,
            54);
          a1 = t->at<u32>(32);
          t->at<u32>(32) = a1 + 1;
          if ( t->at<u32>(32) == 60 )
          {
            flag_on(830);
            a1 = (u32)Se_On(0, 50, 0);
          }
          if ( t->at<s32>(32) > 150 )
            goto LABEL_688;
        }
      }
      else
      {
        if ( !mem<u8>(a1 + 24) )
        {
          if ( !check_flag(830) )
            goto LABEL_441;
          goto LABEL_738;
        }
        if ( v63 >= 0 )
        {
          a1 = mem<u32>(a1 + 32);
          t->at<u32>(32) = a1 + 1;
          if ( (s32)(a1 + 1) > 60 )
            goto LABEL_444;
        }
      }
      break;
    case 0x119:
      v64 = (s8)mem<u8>(a1 + 24);
      if ( v64 == 1 )
      {
        v30 = mem<u32>(a1 + 16);
        if ( v30 == 1 )
          goto LABEL_725;
        if ( v30 >= 100 )
          goto LABEL_734;
      }
      else if ( v64 >= 1 )
      {
        if ( v64 < 3 && mem<u32>(a1 + 16) == 1 )
        {
LABEL_362:
          mem<u32>(mem<u32>(a1 + 12) + 16) = 2;
          kill_task(P(a1));
        }
      }
      else if ( v64 >= 0 )
      {
        mem<u32>(a1 + 16) = 0;
        if ( check_flag(826) )
        {
          v66 = name2id("kaiwa03");
          make_kaiwawin(v66, 19, t);
          t->at<u8>(24) = 2;
        }
        else
        {
          v65 = name2id("kaiwa03");
          make_kaiwawin(v65, 18, t);
          t->at<u8>(24) = 1;
        }
      }
      break;
    case 0x11A:
      v67 = (s8)mem<u8>(a1 + 24);
      if ( v67 == 2 )
      {
        a1 = mem<u32>(a1 + 32);
        t->at<u32>(32) = a1 + 1;
        if ( (s32)(a1 + 1) > 90 )
        {
          t->at<u32>(32) = 0;
          ++t->at<u8>(24);
        }
      }
      else if ( v67 >= 2 )
      {
        if ( v67 < 4 )
        {
          eventeye_on(
            0,
            -22800.0f,
            -1050.0f,
            -1300.0f,
            -23300.0f,
            -1050.0f,
            2200.0f,
            54);
          a1 = t->at<u32>(32);
          t->at<u32>(32) = a1 + 1;
          if ( t->at<u32>(32) == 60 )
          {
            Se_On(0, 50, 0);
            flag_on(832);
          }
          if ( t->at<s32>(32) > 150 )
            goto LABEL_688;
        }
      }
      else
      {
        if ( !mem<u8>(a1 + 24) )
        {
          if ( check_flag(832) )
            goto LABEL_738;
          goto LABEL_441;
        }
        if ( v67 >= 0 )
        {
          a1 = mem<u32>(a1 + 32);
          t->at<u32>(32) = a1 + 1;
          if ( (s32)(a1 + 1) > 60 )
            goto LABEL_444;
        }
      }
      break;
    case 0x11B:
      v68 = (s8)mem<u8>(a1 + 24);
      if ( v68 == 2 )
      {
        a1 = mem<u32>(a1 + 32);
        t->at<u32>(32) = a1 + 1;
        if ( (s32)(a1 + 1) > 90 )
        {
          t->at<u32>(32) = 0;
          ++t->at<u8>(24);
        }
      }
      else if ( v68 >= 2 )
      {
        if ( v68 < 4 )
        {
          eventeye_on(
            0,
            -24500.0f,
            -1000.0f,
            4400.0f,
            -24000.0f,
            -1000.0f,
            2100.0f,
            54);
          a1 = t->at<u32>(32);
          t->at<u32>(32) = a1 + 1;
          if ( t->at<u32>(32) == 60 )
          {
            Se_On(0, 50, 0);
            flag_on(833);
          }
          if ( t->at<s32>(32) > 150 )
            goto LABEL_688;
        }
      }
      else
      {
        if ( !mem<u8>(a1 + 24) )
        {
          if ( !check_flag(833) )
            goto LABEL_441;
          goto LABEL_738;
        }
        if ( v68 >= 0 )
        {
          a1 = mem<u32>(a1 + 32);
          t->at<u32>(32) = a1 + 1;
          if ( (s32)(a1 + 1) > 60 )
            goto LABEL_444;
        }
      }
      break;
    case 0x11C:
      v69 = (s8)mem<u8>(a1 + 24);
      if ( v69 == 2 )
      {
        a1 = mem<u32>(a1 + 32);
        t->at<u32>(32) = a1 + 1;
        if ( (s32)(a1 + 1) > 90 )
        {
          t->at<u32>(32) = 0;
          ++t->at<u8>(24);
        }
      }
      else if ( v69 >= 2 )
      {
        if ( v69 < 4 )
        {
          eventeye_on(
            0,
            -23100.0f,
            -2450.0f,
            2950.0f,
            -25900.0f,
            -1000.0f,
            750.0f,
            54);
          a1 = t->at<u32>(32);
          t->at<u32>(32) = a1 + 1;
          if ( t->at<u32>(32) == 60 )
          {
            flag_on(822);
            a1 = (u32)Se_On(0, 112, 0);
          }
          if ( t->at<s32>(32) > 150 )
            goto LABEL_688;
        }
      }
      else
      {
        if ( !mem<u8>(a1 + 24) )
        {
          if ( check_flag(822) )
            goto LABEL_738;
          goto LABEL_441;
        }
        if ( v69 >= 0 )
        {
          a1 = mem<u32>(a1 + 32);
          t->at<u32>(32) = a1 + 1;
          if ( (s32)(a1 + 1) > 60 )
            goto LABEL_444;
        }
      }
      break;
    case 0x11D:
      v70 = (s8)mem<u8>(a1 + 24);
      if ( v70 == 2 )
      {
        a1 = mem<u32>(a1 + 32);
        t->at<u32>(32) = a1 + 1;
        if ( (s32)(a1 + 1) > 90 )
        {
          t->at<u32>(32) = 0;
          ++t->at<u8>(24);
        }
      }
      else if ( v70 >= 2 )
      {
        if ( v70 < 4 )
        {
          eventeye_on(
            0,
            -23430.0f,
            -2450.0f,
            -24610.0f,
            -21530.0f,
            -1050.0f,
            -21670.0f,
            54);
          a1 = t->at<u32>(32);
          t->at<u32>(32) = a1 + 1;
          if ( t->at<u32>(32) == 60 )
          {
            flag_on(823);
            a1 = (u32)Se_On(0, 112, 0);
          }
          if ( t->at<s32>(32) > 150 )
            goto LABEL_688;
        }
      }
      else
      {
        if ( !mem<u8>(a1 + 24) )
        {
          if ( !check_flag(823) )
            goto LABEL_441;
          goto LABEL_738;
        }
        if ( v70 >= 0 )
        {
          a1 = mem<u32>(a1 + 32);
          t->at<u32>(32) = a1 + 1;
          if ( (s32)(a1 + 1) > 60 )
            goto LABEL_444;
        }
      }
      break;
    case 0x11E:
      v71 = (s8)mem<u8>(a1 + 24);
      if ( v71 == 2 )
      {
        a1 = mem<u32>(a1 + 32);
        t->at<u32>(32) = a1 + 1;
        if ( (s32)(a1 + 1) > 90 )
        {
          t->at<u32>(32) = 0;
          ++t->at<u8>(24);
        }
      }
      else if ( v71 >= 2 )
      {
        if ( v71 < 4 )
        {
          eventeye_on(
            0,
            -18500.0f,
            -1000.0f,
            -26400.0f,
            -22000.0f,
            -1100.0f,
            -25700.0f,
            54);
          a1 = t->at<u32>(32);
          t->at<u32>(32) = a1 + 1;
          if ( t->at<u32>(32) == 60 )
          {
            Se_On(0, 50, 0);
            flag_on(834);
          }
          if ( t->at<s32>(32) > 150 )
            goto LABEL_688;
        }
      }
      else if ( mem<u8>(a1 + 24) )
      {
        if ( v71 >= 0 )
        {
          a1 = mem<u32>(a1 + 32);
          t->at<u32>(32) = a1 + 1;
          if ( (s32)(a1 + 1) > 60 )
          {
LABEL_444:
            Se_On(0, 104, 0);
            t->at<u32>(32) = 0;
            ++t->at<u8>(24);
          }
        }
      }
      else
      {
        if ( check_flag(834) )
          goto LABEL_738;
LABEL_441:
        mem<u32>(t->at<u32>(12) + 16) = -1;
        g_plMode = 2;
        g_plStep = 0;
        t->at<u32>(32) = 0;
        ++t->at<u8>(24);
      }
      break;
    case 0x11F:
      if ( !mem<u8>(a1 + 24) )
      {
        if ( !check_flag(780) )
          flag_on(780);
        goto LABEL_738;
      }
      break;
    case 0x120:
      v72 = (s8)mem<u8>(a1 + 24);
      if ( v72 == 3 )
      {
        a1 = (u32)check_fade();
        if ( !a1 )
        {
          set_fade_in();
          make_help(t, 4, 1);
          ++t->at<u8>(24);
        }
      }
      else if ( v72 >= 3 )
      {
        if ( v72 == 5 )
        {
          a1 = (u32)check_fade();
          if ( a1 )
            goto LABEL_688;
        }
        else if ( v72 < 5 && mem<u32>(a1 + 16) == 2 )
        {
          set_fade_in();
          ++t->at<u8>(24);
        }
      }
      else if ( v72 == 1 )
      {
        a1 = mem<u32>(a1 + 16);
        if ( a1 == (u32)1 )
        {
          t->child_done = 0;
          v74 = name2id("common");
          make_kaiwawin(v74, 96, t);
          ++t->at<u8>(24);
        }
        else if ( (s32)a1 >= 100 )
        {
          goto LABEL_779;
        }
      }
      else if ( v72 >= 1 )
      {
        a1 = mem<u32>(a1 + 16);
        if ( a1 == (u32)1 )
        {
          set_fade_out();
          ++t->at<u8>(24);
        }
        else if ( (s32)a1 >= 100 )
        {
          goto LABEL_779;
        }
      }
      else if ( v72 >= 0 )
      {
        if ( check_flag(809) || !check_flag(801) )
          goto LABEL_738;
        g_plMode = 2;
        g_plStep = 0;
        flag_on(809);
        set_string_dic(0, 0, 3);
        v73 = name2id("common");
        make_kaiwawin(v73, 100, t);
        t->at<u8>(24) = 1;
      }
      break;
    case 0x121:
      v75 = (s8)mem<u8>(a1 + 24);
      if ( v75 == 1 )
      {
        v79 = mem<u32>(a1 + 16);
        if ( v79 == 1 )
          goto LABEL_781;
        if ( v79 >= 100 )
          goto LABEL_765;
      }
      else if ( v75 >= 1 )
      {
        if ( v75 < 3 )
        {
          a1 = mem<u32>(a1 + 16);
          if ( a1 == (u32)1 )
          {
            t->at<u8>(25) = -1;
            g_gameMode = 7;
            g_gameMode2 = 201540;
            flag_on(788);
            flag_off(810);
            flag_on(782);
            flag_on(816);
            mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
            mem<u32>(t->at<u32>(12) + 16) = 1;
            kill_task(t);
            pl_add(19);
            flag_off(313);
          }
          else if ( (s32)a1 >= 100 )
          {
            v80 = (u16)a1 - 100;
            v10 = v80;
            t->child_done = 0;
            switch ( v80 )
            {
              case 'M':
                t->at<u8>(25) = 4;
                break;
              case 'N':
                t->at<u8>(25) = 5;
                break;
              case 'O':
                t->at<u8>(25) = 1;
                break;
            }
LABEL_64:
            v12 = name2id("kaiwa03");
            make_kaiwawin(v12, v10, t);
          }
        }
      }
      else if ( v75 >= 0 )
      {
        if ( check_flag(810) )
        {
          if ( check_flag(799) )
            goto LABEL_738;
          flag_on(799);
          g_plMode = 2;
          g_plStep = 0;
          t->child_done = 0;
          v77 = name2id("kaiwa03");
          make_kaiwawin(v77, 76, t);
          t->at<u8>(25) = 0;
          v78 = name2id("f04");
          make_npc_face(0, v78, (s8*)&t->at<u8>(25), P(t->at<u32>(20) + 1), t);
          t->at<u8>(24) = 2;
        }
        else
        {
          g_plMode = 2;
          g_plStep = 0;
          flag_off(820);
          flag_on(810);
          set_string_dic(0, 0, 3);
          v76 = name2id("common");
          make_kaiwawin(v76, 102, t);
          t->at<u8>(24) = 1;
        }
      }
      break;
    case 0x122:
      v81 = (s8)mem<u8>(a1 + 24);
      if ( v81 == 2 )
      {
        a1 = mem<u32>(a1 + 16);
        if ( a1 == (u32)1 )
        {
          t->at<u8>(25) = -1;
          t->at<u32>(32) = 0;
          ++t->at<u8>(24);
        }
        else if ( (s32)a1 >= 100 )
        {
          goto LABEL_678;
        }
      }
      else if ( v81 >= 2 )
      {
        if ( v81 < 4 )
        {
          eventeye_on(
            0,
            0.0f,
            -2250.0f,
            6434.0f,
            0.0f,
            -1050.0f,
            2934.0f,
            54);
          a1 = t->at<u32>(32);
          t->at<u32>(32) = a1 + 1;
          if ( t->at<u32>(32) == 90 )
          {
            Se_On(0, 108, 0);
            flag_on(838);
          }
          if ( t->at<u32>(32) == 120 )
          {
            Se_On(0, 107, 0);
            flag_on(839);
          }
          if ( t->at<u32>(32) == 150 )
          {
            Se_On(0, 109, 0);
            flag_on(840);
          }
          if ( t->at<u32>(32) == 240 )
            goto LABEL_580;
        }
      }
      else if ( mem<u8>(a1 + 24) )
      {
        if ( v81 >= 0 )
        {
          a1 = mem<u32>(a1 + 32);
          t->at<u32>(32) = a1 + 1;
          if ( (s32)(a1 + 1) > 60 )
          {
            t->child_done = 0;
            v82 = name2id("kaiwa03");
            make_kaiwawin(v82, 122, t);
            t->at<u8>(25) = 0x80;
            v83 = name2id("f08");
            make_npc_face(0, v83, (s8*)&t->at<u8>(25), P(t->at<u32>(20) + 1), t);
            ++t->at<u8>(24);
          }
        }
      }
      else
      {
        if ( check_flag(813) )
          goto LABEL_738;
        flag_on(813);
        g_plMode = 2;
        g_plStep = 0;
        Se_On(0, 332, 0);
        t->at<u32>(32) = 0;
        ++t->at<u8>(24);
      }
      break;
    case 0x123:
      v84 = (s8)mem<u8>(a1 + 24);
      if ( v84 == 2 )
      {
        a1 = mem<u32>(a1 + 16);
        if ( a1 == (u32)1 )
        {
          t->at<u8>(25) = -1;
          t->at<u32>(32) = 0;
          ++t->at<u8>(24);
        }
        else if ( (s32)a1 >= 100 )
        {
          goto LABEL_678;
        }
      }
      else if ( v84 >= 2 )
      {
        if ( v84 < 4 )
        {
          eventeye_on(
            0,
            -17610.0f,
            -2450.0f,
            0.0f,
            -21110.0f,
            -1050.0f,
            0.0f,
            54);
          a1 = t->at<u32>(32);
          t->at<u32>(32) = a1 + 1;
          if ( t->at<u32>(32) == 66 )
          {
            Se_On(0, 109, 0);
            flag_on(841);
          }
          if ( t->at<u32>(32) == 72 )
          {
            Se_On(0, 108, 0);
            flag_on(842);
          }
          if ( t->at<u32>(32) == 78 )
          {
            Se_On(0, 107, 0);
            flag_on(843);
          }
          if ( t->at<u32>(32) == 144 )
            goto LABEL_580;
        }
      }
      else if ( mem<u8>(a1 + 24) )
      {
        if ( v84 >= 0 )
        {
          a1 = mem<u32>(a1 + 32);
          t->at<u32>(32) = a1 + 1;
          if ( (s32)(a1 + 1) > 60 )
          {
            t->child_done = 0;
            v85 = name2id("kaiwa03");
            make_kaiwawin(v85, 124, t);
            t->at<u8>(25) = 0x80;
            v86 = name2id("f08");
            make_npc_face(0, v86, (s8*)&t->at<u8>(25), P(t->at<u32>(20) + 1), t);
            ++t->at<u8>(24);
          }
        }
      }
      else
      {
        if ( check_flag(814) )
          goto LABEL_738;
        flag_on(814);
        g_plMode = 2;
        g_plStep = 0;
        Se_On(0, 332, 0);
        t->at<u32>(32) = 0;
        ++t->at<u8>(24);
      }
      break;
    case 0x124:
      v87 = (s8)mem<u8>(a1 + 24);
      if ( v87 == 2 )
      {
        a1 = mem<u32>(a1 + 16);
        if ( a1 == (u32)1 )
        {
          t->at<u8>(25) = -1;
          t->at<u32>(32) = 0;
          ++t->at<u8>(24);
        }
        else if ( (s32)a1 >= 100 )
        {
          goto LABEL_678;
        }
      }
      else if ( v87 >= 2 )
      {
        if ( v87 < 4 )
        {
          eventeye_on(
            0,
            -24000.0f,
            -2450.0f,
            -17000.0f,
            -24000.0f,
            -1050.0f,
            -20560.0f,
            54);
          a1 = t->at<u32>(32);
          t->at<u32>(32) = a1 + 1;
          if ( t->at<u32>(32) == 66 )
          {
            Se_On(0, 109, 0);
            flag_on(844);
          }
          if ( t->at<u32>(32) == 72 )
          {
            Se_On(0, 107, 0);
            flag_on(845);
          }
          if ( t->at<u32>(32) == 78 )
          {
            Se_On(0, 110, 0);
            flag_on(846);
          }
          if ( t->at<u32>(32) == 84 )
          {
            Se_On(0, 108, 0);
            flag_on(847);
          }
          if ( t->at<u32>(32) == 150 )
          {
LABEL_580:
            t->at<u32>(32) = 0;
            t->at<u8>(25) = -1;
            g_plMode = 0;
            g_plStep = 0;
            mem<u32>(t->at<u32>(12) + 16) = 1;
            kill_task(t);
          }
        }
      }
      else if ( mem<u8>(a1 + 24) )
      {
        if ( v87 >= 0 )
        {
          a1 = mem<u32>(a1 + 32);
          t->at<u32>(32) = a1 + 1;
          if ( (s32)(a1 + 1) > 60 )
          {
            t->child_done = 0;
            v88 = name2id("kaiwa03");
            make_kaiwawin(v88, 126, t);
            t->at<u8>(25) = 0x80;
            v89 = name2id("f08");
            make_npc_face(0, v89, (s8*)&t->at<u8>(25), P(t->at<u32>(20) + 1), t);
            ++t->at<u8>(24);
          }
        }
      }
      else
      {
        if ( check_flag(815) )
          goto LABEL_738;
        flag_on(815);
        g_plMode = 2;
        g_plStep = 0;
        Se_On(0, 332, 0);
        t->at<u32>(32) = 0;
        ++t->at<u8>(24);
      }
      break;
    case 0x125:
      v90 = (s8)mem<u8>(a1 + 24);
      if ( v90 == 1 )
      {
        a1 = mem<u32>(a1 + 32);
        t->at<u32>(32) = a1 + 1;
        if ( (s32)(a1 + 1) > 60 )
        {
          t->child_done = 0;
          v91 = name2id("kaiwa03");
          make_kaiwawin(v91, 68, t);
          t->at<u8>(25) = 0;
          v92 = name2id("f08");
          make_npc_face(0, v92, (s8*)&t->at<u8>(25), P(t->at<u32>(20) + 1), t);
          ++t->at<u8>(24);
        }
      }
      else if ( v90 >= 1 )
      {
        if ( v90 < 3 )
        {
          v30 = mem<u32>(a1 + 16);
          if ( v30 == 1 )
          {
LABEL_98:
            mem<u8>(a1 + 25) = -1;
            g_plMode = 0;
            g_plStep = 0;
            mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
            kill_task(P(a1));
          }
          else if ( v30 >= 100 )
          {
            goto LABEL_734;
          }
        }
      }
      else if ( v90 >= 0 )
      {
        if ( check_flag(816) )
          goto LABEL_738;
        goto LABEL_671;
      }
      break;
    case 0x126:
      v93 = (s8)mem<u8>(a1 + 24);
      if ( v93 == 2 )
      {
        a1 = mem<u32>(a1 + 16);
        if ( a1 == (u32)1 )
        {
          t->at<u8>(25) = -1;
          t->at<u32>(32) = 0;
          ++t->at<u8>(24);
        }
        else if ( (s32)a1 >= 100 )
        {
          goto LABEL_678;
        }
      }
      else if ( v93 >= 2 )
      {
        if ( v93 < 4 )
        {
          eventeye_on(
            0,
            9515.0f,
            -3250.0f,
            -28000.0f,
            13000.0f,
            -1050.0f,
            -28000.0f,
            54);
          a1 = t->at<u32>(32);
          t->at<u32>(32) = a1 + 1;
          if ( t->at<u32>(32) == 60 )
          {
            Se_On(0, 108, 0);
            flag_on(837);
          }
          if ( t->at<u32>(32) == 120 )
          {
            Se_On(0, 107, 0);
            flag_on(836);
          }
          if ( t->at<u32>(32) == 180 )
            goto LABEL_688;
        }
      }
      else
      {
        if ( !mem<u8>(a1 + 24) )
        {
          if ( !check_flag(829) )
            goto LABEL_671;
          goto LABEL_738;
        }
        if ( v93 >= 0 )
        {
          a1 = mem<u32>(a1 + 32);
          t->at<u32>(32) = a1 + 1;
          if ( (s32)(a1 + 1) > 60 )
          {
            t->child_done = 0;
            v94 = name2id("kaiwa03");
            make_kaiwawin(v94, 121, t);
            t->at<u8>(25) = 0x80;
            v95 = name2id("f08");
            make_npc_face(0, v95, (s8*)&t->at<u8>(25), P(t->at<u32>(20) + 1), t);
            ++t->at<u8>(24);
          }
        }
      }
      break;
    case 0x127:
      v96 = (s8)mem<u8>(a1 + 24);
      if ( v96 == 2 )
      {
        a1 = mem<u32>(a1 + 16);
        if ( a1 == (u32)1 )
        {
          t->at<u8>(25) = -1;
          t->at<u32>(32) = 0;
          ++t->at<u8>(24);
        }
        else if ( (s32)a1 >= 100 )
        {
          goto LABEL_678;
        }
      }
      else if ( v96 >= 2 )
      {
        if ( v96 < 4 )
        {
          eventeye_on(
            0,
            0.0f,
            -3250.0f,
            2238.0f,
            0.0f,
            -1050.0f,
            -1564.0f,
            54);
          a1 = t->at<u32>(32);
          t->at<u32>(32) = a1 + 1;
          if ( t->at<u32>(32) == 90 )
          {
            Se_On(0, 108, 0);
            flag_on(838);
          }
          if ( t->at<u32>(32) == 120 )
          {
            Se_On(0, 107, 0);
            flag_on(839);
          }
          if ( t->at<u32>(32) == 150 )
          {
            Se_On(0, 109, 0);
            flag_on(840);
          }
          if ( t->at<u32>(32) == 240 )
            goto LABEL_688;
        }
      }
      else
      {
        if ( !mem<u8>(a1 + 24) )
        {
          if ( !check_flag(831) )
            goto LABEL_671;
          goto LABEL_738;
        }
        if ( v96 >= 0 )
        {
          a1 = mem<u32>(a1 + 32);
          t->at<u32>(32) = a1 + 1;
          if ( (s32)(a1 + 1) > 60 )
          {
            t->child_done = 0;
            v97 = name2id("kaiwa03");
            make_kaiwawin(v97, 123, t);
            t->at<u8>(25) = 0x80;
            v98 = name2id("f08");
            make_npc_face(0, v98, (s8*)&t->at<u8>(25), P(t->at<u32>(20) + 1), t);
            ++t->at<u8>(24);
          }
        }
      }
      break;
    case 0x128:
      v99 = (s8)mem<u8>(a1 + 24);
      if ( v99 == 2 )
      {
        a1 = mem<u32>(a1 + 16);
        if ( a1 == (u32)1 )
        {
          t->at<u8>(25) = -1;
          t->at<u32>(32) = 0;
          ++t->at<u8>(24);
        }
        else if ( (s32)a1 >= 100 )
        {
          goto LABEL_678;
        }
      }
      else if ( v99 >= 2 )
      {
        if ( v99 < 4 )
        {
          eventeye_on(
            0,
            -19600.0f,
            -3750.0f,
            0.0f,
            -23100.0f,
            -1050.0f,
            0.0f,
            54);
          a1 = t->at<u32>(32);
          t->at<u32>(32) = a1 + 1;
          if ( t->at<u32>(32) == 66 )
          {
            Se_On(0, 109, 0);
            flag_on(841);
          }
          if ( t->at<u32>(32) == 72 )
          {
            Se_On(0, 108, 0);
            flag_on(842);
          }
          if ( t->at<u32>(32) == 78 )
          {
            Se_On(0, 107, 0);
            flag_on(843);
          }
          if ( t->at<u32>(32) == 144 )
            goto LABEL_688;
        }
      }
      else
      {
        if ( !mem<u8>(a1 + 24) )
        {
          if ( check_flag(833) )
            goto LABEL_738;
          goto LABEL_671;
        }
        if ( v99 >= 0 )
        {
          a1 = mem<u32>(a1 + 32);
          t->at<u32>(32) = a1 + 1;
          if ( (s32)(a1 + 1) > 60 )
          {
            t->child_done = 0;
            v100 = name2id("kaiwa03");
            make_kaiwawin(v100, 125, t);
            t->at<u8>(25) = 0x80;
            v101 = name2id("f08");
            make_npc_face(0, v101, (s8*)&t->at<u8>(25), P(t->at<u32>(20) + 1), t);
            ++t->at<u8>(24);
          }
        }
      }
      break;
    case 0x129:
      v102 = (s8)mem<u8>(a1 + 24);
      if ( v102 == 2 )
      {
        a1 = mem<u32>(a1 + 16);
        if ( a1 == (u32)1 )
        {
          t->at<u8>(25) = -1;
          t->at<u32>(32) = 0;
          ++t->at<u8>(24);
        }
        else if ( (s32)a1 >= 100 )
        {
LABEL_678:
          t->child_done = 0;
          v105 = (u16)a1 - 100;
          v106 = name2id("kaiwa03");
          make_kaiwawin(v106, v105, t);
        }
      }
      else if ( v102 >= 2 )
      {
        if ( v102 < 4 )
        {
          eventeye_on(
            0,
            -24000.0f,
            -3450.0f,
            -21500.0f,
            -24000.0f,
            -1050.0f,
            -25000.0f,
            54);
          a1 = t->at<u32>(32);
          t->at<u32>(32) = a1 + 1;
          if ( t->at<u32>(32) == 66 )
          {
            Se_On(0, 109, 0);
            flag_on(844);
          }
          if ( t->at<u32>(32) == 72 )
          {
            Se_On(0, 107, 0);
            flag_on(845);
          }
          if ( t->at<u32>(32) == 78 )
          {
            Se_On(0, 110, 0);
            flag_on(846);
          }
          if ( t->at<u32>(32) == 84 )
          {
            Se_On(0, 108, 0);
            flag_on(847);
          }
          if ( t->at<u32>(32) == 150 )
          {
LABEL_688:
            g_plMode = 0;
            g_plStep = 0;
            mem<u32>(t->at<u32>(12) + 16) = 1;
            kill_task(t);
          }
        }
      }
      else if ( mem<u8>(a1 + 24) )
      {
        if ( v102 >= 0 )
        {
          a1 = mem<u32>(a1 + 32);
          t->at<u32>(32) = a1 + 1;
          if ( (s32)(a1 + 1) > 60 )
          {
            t->child_done = 0;
            v103 = name2id("kaiwa03");
            make_kaiwawin(v103, 127, t);
            t->at<u8>(25) = 0x80;
            v104 = name2id("f08");
            make_npc_face(0, v104, (s8*)&t->at<u8>(25), P(t->at<u32>(20) + 1), t);
            ++t->at<u8>(24);
          }
        }
      }
      else
      {
        if ( check_flag(834) )
          goto LABEL_738;
LABEL_671:
        g_plMode = 2;
        g_plStep = 0;
        Se_On(0, 332, 0);
        t->at<u32>(32) = 0;
        ++t->at<u8>(24);
      }
      break;
    case 0x12A:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v30 = mem<u32>(a1 + 16);
        if ( v30 == 1 )
          goto LABEL_725;
        if ( v30 >= 100 )
          goto LABEL_734;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        if ( check_flag(798) )
        {
          v108 = name2id("kaiwa03");
          make_kaiwawin(v108, 73, t);
        }
        else
        {
          flag_on(797);
          flag_on(798);
          v107 = name2id("kaiwa03");
          make_kaiwawin(v107, 69, t);
        }
        ++t->at<u8>(24);
      }
      break;
    case 0x12B:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v30 = mem<u32>(a1 + 16);
        if ( v30 == 1 )
          goto LABEL_725;
        if ( v30 >= 100 )
          goto LABEL_734;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        v109 = name2id("kaiwa03");
        make_kaiwawin(v109, 74, t);
        ++t->at<u8>(24);
      }
      break;
    case 0x12C:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v30 = mem<u32>(a1 + 16);
        if ( v30 == 1 )
          goto LABEL_725;
        if ( v30 >= 100 )
          goto LABEL_734;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        v110 = name2id("kaiwa03");
        make_kaiwawin(v110, 75, t);
        ++t->at<u8>(24);
      }
      break;
    case 0x12D:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v79 = mem<u32>(a1 + 16);
        if ( v79 == 1 )
          goto LABEL_781;
        if ( v79 >= 100 )
          goto LABEL_765;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        if ( check_flag(811) || !check_flag(805) )
          goto LABEL_738;
        flag_on(811);
        flag_on(810);
        flag_on(820);
        g_plMode = 2;
        g_plStep = 0;
        set_string_dic(0, 0, 3);
        v111 = name2id("common");
        make_kaiwawin(v111, 101, t);
        ++t->at<u8>(24);
      }
      break;
    case 0x12E:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v30 = mem<u32>(a1 + 16);
        if ( v30 == 1 )
        {
LABEL_725:
          mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
          kill_task(P(a1));
        }
        else if ( v30 >= 100 )
        {
          goto LABEL_734;
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        v112 = name2id("kaiwa03");
        make_kaiwawin(v112, 47, t);
        ++t->at<u8>(24);
      }
      break;
    case 0x12F:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v30 = mem<u32>(a1 + 16);
        if ( v30 == 1 )
        {
          g_gameMode = 8;
          g_gameMode2 = 268435563;
          mem<u32>(mem<u32>(mem<u32>(a1 + 12) + 12) + 16) = 1;
          mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
          kill_task(P(a1));
        }
        else if ( v30 >= 100 )
        {
LABEL_734:
          mem<u32>(a1 + 16) = 0;
          v114 = v30 - 100;
          v115 = name2id("kaiwa03");
          make_kaiwawin(v115, v114, t);
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        v113 = name2id("kaiwa03");
        make_kaiwawin(v113, 140, t);
        ++t->at<u8>(24);
      }
      break;
    case 0x130:
      if ( !mem<u8>(a1 + 24) )
      {
        if ( !check_flag(835) )
          flag_on(835);
        goto LABEL_738;
      }
      break;
    case 0x131:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        a1 = mem<u32>(a1 + 16);
        if ( a1 == (u32)1 )
        {
          g_plMode = 0;
          g_plStep = 0;
          flag_on(1227);
          set_metto(4);
          mem<u32>(t->at<u32>(12) + 16) = 1;
          kill_task(t);
        }
        else if ( (s32)a1 >= 100 )
        {
          goto LABEL_779;
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        set_string_dic(0, 12, 244);
        v116 = name2id("common");
        make_kaiwawin(v116, 104, t);
        ++t->at<u8>(24);
      }
      break;
    case 0x132:
      v117 = (s8)mem<u8>(a1 + 24);
      if ( v117 == 1 )
      {
        a1 = mem<u32>(a1 + 16);
        if ( a1 == (u32)1 )
        {
          g_plMode = 0;
          g_plStep = 0;
          flag_on(1241);
          set_metto(18);
          mem<u32>(t->at<u32>(12) + 16) = 1;
          kill_task(t);
        }
        else if ( (s32)a1 >= 100 )
        {
          goto LABEL_779;
        }
      }
      else if ( v117 >= 1 )
      {
        if ( v117 < 3 )
        {
          v79 = mem<u32>(a1 + 16);
          if ( v79 == 1 )
            goto LABEL_781;
          if ( v79 >= 100 )
          {
LABEL_765:
            mem<u32>(a1 + 16) = 0;
            v122 = v79 - 100;
            v123 = name2id("common");
            make_kaiwawin(v123, v122, t);
          }
        }
      }
      else if ( v117 >= 0 )
      {
        mem<u32>(a1 + 16) = 0;
        set_string_dic(0, 12, 258);
        set_string_dic(1, 2, 30);
        if ( check_flag(1934) )
        {
          flag_off(1934);
          v118 = name2id("common");
          make_kaiwawin(v118, 106, t);
          ++t->at<u8>(24);
        }
        else if ( check_flag(1935) )
        {
          flag_off(1935);
          v119 = name2id("common");
          make_kaiwawin(v119, 106, t);
          ++t->at<u8>(24);
        }
        else if ( check_flag(1944) )
        {
          flag_off(1944);
          v120 = name2id("common");
          make_kaiwawin(v120, 106, t);
          ++t->at<u8>(24);
        }
        else
        {
          v121 = name2id("common");
          make_kaiwawin(v121, 105, t);
          t->at<u8>(24) = 2;
        }
      }
      break;
    case 0x133:
      v124 = (s8)mem<u8>(a1 + 24);
      if ( v124 == 1 )
      {
        a1 = mem<u32>(a1 + 16);
        if ( a1 == (u32)1 )
        {
          t->at<u32>(32) = 0;
          Se_On(0, 50, 0);
          flag_on(1909);
          ++t->at<u8>(24);
        }
        else if ( (s32)a1 >= 100 )
        {
LABEL_779:
          t->child_done = 0;
          v126 = (u16)a1 - 100;
          v127 = name2id("common");
          make_kaiwawin(v127, v126, t);
        }
      }
      else if ( v124 >= 1 )
      {
        if ( v124 < 3 )
        {
          v128 = mem<u32>(a1 + 32);
          mem<u32>(a1 + 32) = v128 + 1;
          if ( v128 > 30 )
          {
LABEL_781:
            g_plMode = 0;
            g_plStep = 0;
            mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
            kill_task(P(a1));
          }
        }
      }
      else if ( v124 >= 0 )
      {
        if ( !check_flag(1923) || check_flag(1909) )
        {
LABEL_738:
          mem<u32>(t->at<u32>(12) + 16) = 1;
          kill_task(t);
        }
        else
        {
          g_plMode = 2;
          g_plStep = 0;
          t->child_done = 0;
          set_string_dic(0, 2, 9);
          v125 = name2id("common");
          make_kaiwawin(v125, 186, t);
          ++t->at<u8>(24);
        }
      }
      break;
    default:
      return;
  }
  return;
}
