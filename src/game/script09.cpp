// script09.o: stage event scripts.
#include "game/field.h"
#include "game/gimmick.h"
#include "game/mdlware.h"
#include "game/memory.h"
#include "game/script.h"
#include "game/sound.h"
#include "game/subsystems.h"

// 80083F8C script09__FP7task_st
void script09(task_st* t) {
    s32 v2 = 0;
    u64 v3 = 0;
    s16 v4 = 0;
    u64 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    u64 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    u64 v11 = 0;
    u64 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    u64 v15 = 0;
    u64 v16 = 0;
    s32 v17 = 0;
    u64 v18 = 0;
    u64 v19 = 0;
    s16 v20 = 0;
    u64 v21 = 0;
    u64 v22 = 0;
    s8 v23 = 0;
    s32 v24 = 0;
    s32 v25 = 0;
    u64 v26 = 0;
    s16 v27 = 0;
    u64 v28 = 0;
    s32 v29 = 0;
    u64 v30 = 0;
    u64 v31 = 0;
    u64 v32 = 0;
    u64 v33 = 0;
    s32 v34 = 0;
    s32 v35 = 0;
    s32 v36 = 0;
    s16 v37 = 0;
    u64 v38 = 0;
    s32 v39 = 0;
    u64 v40 = 0;
    u64 v41 = 0;
    s32 v42 = 0;
    s8 v43 = 0;
    s32 v44 = 0;
    u64 v45 = 0;
    u64 v46 = 0;
    s16 v47 = 0;
    u64 v48 = 0;
    s32 v49 = 0;
    u64 v50 = 0;
    u64 v51 = 0;
    s32 v52 = 0;
    s32 v53 = 0;
    s32 v54 = 0;
    s16 v55 = 0;
    u64 v56 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  switch ( mem<u16>(a1 + 40) )
  {
    case 0x221:
      if ( !mem<u8>(a1 + 24) )
        goto LABEL_181;
      return;
    case 0x222:
      v2 = mem<u8>(a1 + 24);
      switch ( v2 )
      {
        case 0u:
          mem<u32>(a1 + 32) = 0;
          mem<u32>(a1 + 16) = 0;
          if ( !check_flag(1186) )
            goto LABEL_6;
          goto LABEL_43;
        case 1u:
          a1 = mem<u32>(a1 + 16);
          if ( (s32)a1 >= 100 )
            goto LABEL_9;
          return;
        case 2u:
          if ( mem<u32>(a1 + 16) == 1 )
            goto LABEL_185;
          return;
        case 3u:
          v6 = mem<u32>(a1 + 16);
          if ( v6 == 2 )
          {
            g_plAnim = 7;
            g_plMode = 6;
            g_plStep = 0;
            mem<u8>(a1 + 24) = v2 + 1;
            return;
          }
          if ( v6 )
            goto LABEL_185;
          return;
        case 4u:
          a1 = (u32)gc<u8>(0x803E0000);
          if ( g_plMode == 2 )
          {
            if ( check_flag(1188) == 1 )
            {
              flag_off(1188);
              flag_on(1191);
            }
            else if ( check_flag(1189) == 1 )
            {
              flag_off(1189);
              flag_on(1192);
            }
            else if ( check_flag(1190) == 1 )
            {
              flag_off(1190);
              flag_on(1193);
            }
            else if ( check_flag(1191) == 1 )
            {
              flag_off(1191);
              flag_on(1194);
            }
            else if ( check_flag(1192) == 1 )
            {
              flag_off(1192);
              flag_on(1195);
            }
            else if ( check_flag(1193) == 1 )
            {
              flag_off(1193);
              flag_on(1188);
            }
            else if ( check_flag(1194) == 1 )
            {
              flag_off(1194);
              flag_on(1189);
            }
            else if ( check_flag(1195) == 1 )
            {
              flag_off(1195);
              flag_on(1190);
            }
            else
            {
              flag_on(1191);
              flag_off(1188);
              flag_off(1189);
              flag_off(1190);
              flag_off(1192);
              flag_off(1193);
              flag_off(1194);
              flag_off(1195);
            }
            ++t->at<u8>(24);
          }
          return;
        case 5u:
          a1 = mem<u32>(a1 + 32);
          t->at<u32>(32) = a1 + 1;
          if ( (s32)(a1 + 1) > 60 )
          {
            flag_on(1196);
            t->at<u32>(32) = 0;
            ++t->at<u8>(24);
          }
          return;
        case 6u:
          a1 = (u32)check_flag(1196);
          if ( !a1 )
          {
            a1 = t->at<u32>(32);
            t->at<u32>(32) = a1 + 1;
            if ( (s32)(a1 + 1) >= 60 )
            {
              ++t->at<u8>(24);
            }
          }
          return;
        case 7u:
          goto LABEL_40;
        default:
          return;
      }
    case 0x223:
      v7 = mem<u8>(a1 + 24);
      switch ( v7 )
      {
        case 0u:
          mem<u32>(a1 + 32) = 0;
          mem<u32>(a1 + 16) = 0;
          if ( check_flag(1186) )
          {
LABEL_43:
            v8 = name2id("kaiwa09");
            make_kaiwawin(v8, 2, t);
            t->at<u8>(24) = 2;
          }
          else
          {
LABEL_6:
            v3 = name2id("kaiwa09");
            make_kaiwawin(v3, 0, t);
            t->at<u8>(24) = 1;
          }
          break;
        case 1u:
          a1 = mem<u32>(a1 + 16);
          if ( (s32)a1 >= 100 )
          {
LABEL_9:
            t->child_done = 0;
            v4 = (u16)a1 - 100;
            v5 = name2id("kaiwa09");
            make_kaiwawin(v5, v4, t);
            t->at<u8>(24) = 3;
          }
          break;
        case 2u:
          if ( mem<u32>(a1 + 16) == 1 )
            goto LABEL_185;
          break;
        case 3u:
          v9 = mem<u32>(a1 + 16);
          if ( v9 == 2 )
          {
            g_plAnim = 7;
            g_plMode = 6;
            g_plStep = 0;
            mem<u8>(a1 + 24) = v7 + 1;
            a1 = 0;
          }
          else if ( v9 )
          {
            goto LABEL_185;
          }
          break;
        case 4u:
          a1 = (u32)gc<u8>(0x803E0000);
          if ( g_plMode == 2 )
          {
            if ( check_flag(1188) == 1 )
            {
              flag_off(1188);
              flag_on(1194);
            }
            else if ( check_flag(1189) == 1 )
            {
              flag_off(1189);
              flag_on(1195);
            }
            else if ( check_flag(1190) == 1 )
            {
              flag_off(1190);
              flag_on(1188);
            }
            else if ( check_flag(1191) == 1 )
            {
              flag_off(1191);
              flag_on(1189);
            }
            else if ( check_flag(1192) == 1 )
            {
              flag_off(1192);
              flag_on(1190);
            }
            else if ( check_flag(1193) == 1 )
            {
              flag_off(1193);
              flag_on(1191);
            }
            else if ( check_flag(1194) == 1 )
            {
              flag_off(1194);
              flag_on(1192);
            }
            else if ( check_flag(1195) == 1 )
            {
              flag_off(1195);
              flag_on(1193);
            }
            else
            {
              flag_on(1194);
              flag_off(1188);
              flag_off(1189);
              flag_off(1190);
              flag_off(1191);
              flag_off(1192);
              flag_off(1193);
              flag_off(1195);
            }
            ++t->at<u8>(24);
          }
          break;
        case 5u:
          a1 = mem<u32>(a1 + 32);
          t->at<u32>(32) = a1 + 1;
          if ( (s32)(a1 + 1) > 60 )
          {
            flag_on(1197);
            t->at<u32>(32) = 0;
            ++t->at<u8>(24);
          }
          break;
        case 6u:
          a1 = (u32)check_flag(1197);
          if ( !a1 )
          {
            a1 = t->at<u32>(32);
            t->at<u32>(32) = a1 + 1;
            if ( (s32)(a1 + 1) >= 60 )
            {
              ++t->at<u8>(24);
            }
          }
          break;
        case 7u:
LABEL_40:
          flag_on(1162);
          flag_on(1186);
          mem<u32>(t->at<u32>(12) + 16) = 1;
          kill_task(t);
          break;
        default:
          return;
      }
      return;
    case 0x224:
      if ( mem<u8>(a1 + 24) )
        return;
      if ( !check_flag(1144) )
        flag_on(1144);
      goto LABEL_165;
    case 0x225:
      v10 = (s8)mem<u8>(a1 + 24);
      if ( v10 == 1 )
      {
        v13 = mem<u32>(a1 + 16);
        if ( v13 == 1 )
          goto LABEL_185;
        if ( v13 < 100 )
          return;
      }
      else
      {
        if ( v10 < 1 )
        {
          if ( v10 < 0 )
            return;
          mem<u32>(a1 + 16) = 0;
          if ( check_flag(1165) )
            goto LABEL_87;
          a1 = (u32)check_flag(1165);
          if ( a1 )
            return;
          goto LABEL_89;
        }
        if ( v10 >= 3 )
          return;
        v13 = mem<u32>(a1 + 16);
        if ( v13 == 1 )
          goto LABEL_181;
        if ( v13 < 100 )
          return;
      }
      goto LABEL_187;
    case 0x226:
      v14 = (s8)mem<u8>(a1 + 24);
      if ( v14 == 1 )
      {
        v13 = mem<u32>(a1 + 16);
        if ( v13 == 1 )
          goto LABEL_185;
        if ( v13 < 100 )
          return;
        goto LABEL_187;
      }
      if ( v14 < 1 )
      {
        if ( v14 >= 0 )
        {
          mem<u32>(a1 + 16) = 0;
          if ( check_flag(1166) )
          {
LABEL_87:
            v11 = name2id("kaiwa09");
            make_kaiwawin(v11, 18, t);
            t->at<u8>(24) = 1;
          }
          else
          {
            a1 = (u32)check_flag(1166);
            if ( !a1 )
            {
LABEL_89:
              v12 = name2id("kaiwa09");
              make_kaiwawin(v12, 13, t);
              t->at<u8>(24) = 2;
            }
          }
        }
        return;
      }
      if ( v14 >= 3 )
        return;
      v13 = mem<u32>(a1 + 16);
      if ( v13 != 1 )
      {
        if ( v13 < 100 )
          return;
        goto LABEL_187;
      }
      goto LABEL_181;
    case 0x227:
      if ( mem<u8>(a1 + 24) != 1 )
      {
        if ( !mem<u8>(a1 + 24) )
        {
          a1 = (u32)check_flag(1165);
          if ( a1 )
          {
            a1 = (u32)check_flag(1166);
            if ( a1 )
            {
              a1 = (u32)check_flag(1163);
              if ( !a1 )
              {
                a1 = (u32)(u8)g_plMode;
                if ( !g_plMode || g_plMode == 1 )
                {
                  flag_on(1163);
                  g_plMode = 2;
                  g_plStep = 0;
                  t->child_done = 0;
                  v15 = name2id("kaiwa09");
                  make_kaiwawin(v15, 14, t);
                  ++t->at<u8>(24);
                }
              }
            }
          }
        }
        return;
      }
      v13 = mem<u32>(a1 + 16);
      if ( v13 == 1 )
      {
        g_plMode = 0;
        g_plStep = 0;
        mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
        return kill_task(P(a1));
      }
      if ( v13 >= 100 )
        goto LABEL_187;
      return;
    case 0x229:
      if ( !mem<u8>(a1 + 24) )
      {
        set_fade_color(0xFFu, 0xFFu, 0xFFu);
        if ( check_flag(1153) )
        {
          last_door_flg_on();
          g_gameMode = 7;
          g_gameMode2 = 594498;
        }
        else
        {
          minimap_flag_on2(18, 0);
          flag_on(1153);
          g_gameMode = 4;
          g_gameMode2 = 79;
        }
        t->child_done = 0;
        return kill_task(t);
      }
      return;
    case 0x22C:
      if ( check_flag(1162) == 1 )
      {
        if ( check_flag(1188) )
        {
          g_gameMode2 = 591954;
        }
        else if ( check_flag(1189) )
        {
          g_gameMode2 = 592211;
        }
        else if ( check_flag(1190) )
        {
          g_gameMode2 = 592468;
        }
        else if ( check_flag(1191) )
        {
          g_gameMode2 = 592727;
        }
        else if ( check_flag(1192) )
        {
          g_gameMode2 = 592985;
        }
        else if ( check_flag(1193) )
        {
          g_gameMode2 = 593242;
        }
        else if ( check_flag(1194) )
        {
          g_gameMode2 = 593474;
        }
        else if ( check_flag(1195) )
        {
          g_gameMode2 = 593732;
        }
        else
        {
          g_gameMode2 = 591954;
        }
        g_gameMode = 7;
        flag_off(1186);
        flag_off(1141);
        flag_off(1142);
        flag_off(1143);
        flag_off(1162);
      }
      last_door_flg_on();
      t->child_done = 0;
      return kill_task(t);
    case 0x22D:
      a1 = (u32)check_flag(1141);
      if ( a1 == (u32)1 )
        goto LABEL_165;
      if ( t->at<u8>(24) != 1 )
      {
        if ( t->at<u8>(24) )
          return;
        goto LABEL_168;
      }
      a1 = t->child_done;
      if ( a1 == (u32)1 )
      {
        g_gameMode = 8;
        g_gameMode2 = 268435546;
        flag_on(1141);
        mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
        return kill_task(t);
      }
      if ( (s32)a1 >= 100 )
        goto LABEL_313;
      return;
    case 0x22E:
      a1 = (u32)check_flag(1142);
      if ( a1 == (u32)1 )
        goto LABEL_165;
      if ( t->at<u8>(24) == 1 )
      {
        if ( t->child_done == 1 )
        {
          g_gameMode = 8;
          g_gameMode2 = 268435547;
          flag_on(1142);
          mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
          return kill_task(t);
        }
        return;
      }
      if ( t->at<u8>(24) )
        return;
      goto LABEL_168;
    case 0x22F:
      a1 = (u32)check_flag(1143);
      if ( a1 == (u32)1 )
        goto LABEL_165;
      if ( t->at<u8>(24) == 1 )
      {
        if ( t->child_done == 1 )
        {
          g_gameMode = 8;
          g_gameMode2 = 268435548;
          flag_on(1143);
          mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
          return kill_task(t);
        }
      }
      else if ( !t->at<u8>(24) )
      {
LABEL_168:
        g_plMode = 2;
        g_plStep = 0;
        t->child_done = 0;
        v16 = name2id("kaiwa09");
        make_kaiwawin(v16, 4, t);
        ++t->at<u8>(24);
      }
      return;
    case 0x230:
      v17 = (s8)mem<u8>(a1 + 24);
      if ( v17 == 1 )
      {
        v13 = mem<u32>(a1 + 16);
        if ( v13 == 1 )
        {
LABEL_181:
          mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
          return kill_task(P(a1));
        }
        if ( v13 >= 100 )
          goto LABEL_187;
      }
      else
      {
        if ( v17 < 1 )
        {
          if ( v17 >= 0 )
          {
            mem<u32>(a1 + 16) = 0;
            if ( check_flag(1164) )
            {
              v19 = name2id("kaiwa09");
              make_kaiwawin(v19, 17, t);
              t->at<u8>(24) = 2;
            }
            else
            {
              v18 = name2id("kaiwa09");
              make_kaiwawin(v18, 12, t);
              t->at<u8>(24) = 1;
            }
          }
          return;
        }
        if ( v17 >= 3 )
          return;
        v13 = mem<u32>(a1 + 16);
        if ( v13 == 1 )
        {
LABEL_185:
          mem<u32>(mem<u32>(a1 + 12) + 16) = 2;
          return kill_task(P(a1));
        }
        if ( v13 >= 100 )
        {
LABEL_187:
          mem<u32>(a1 + 16) = 0;
          v20 = v13 - 100;
          v21 = name2id("kaiwa09");
          return make_kaiwawin(v21, v20, t);
        }
      }
      return;
    case 0x231:
      if ( mem<u8>(a1 + 24) != 1 )
      {
        if ( !mem<u8>(a1 + 24) )
        {
          if ( check_flag(1145) )
          {
LABEL_165:
            mem<u32>(t->at<u32>(12) + 16) = 1;
            return kill_task(t);
          }
          else
          {
            g_plAnim = 8;
            g_plMode = 7;
            g_plStep = 0;
            t->child_done = 0;
            v22 = name2id("kaiwa09");
            make_kaiwawin(v22, 10, t);
            ++t->at<u8>(24);
          }
        }
        return;
      }
      a1 = mem<u32>(a1 + 16);
      if ( a1 == (u32)1 )
      {
        g_gameMode = 8;
        g_gameMode2 = 268435550;
        flag_on(1145);
        mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
        return kill_task(t);
      }
      if ( (s32)a1 >= 100 )
        goto LABEL_313;
      return;
    case 0x232:
      v23 = mem<u8>(a1 + 24);
      if ( v23 == 1 )
      {
        mem<u8>(a1 + 24) = v23 + 1;
      }
      else if ( v23 >= 1 )
      {
        if ( v23 < 3 )
        {
          v24 = rds16(ptr<u8>(rd32(rd32(gc<u8>(0x802BDD08) + 4 * (32 * g_stage + g_area)) + 16)));
          g_gameMode = 8;
          g_gameMode2 = v24 | (g_stage << 16) | (g_area << 8);
          mem<u32>(mem<u32>(mem<u32>(mem<u32>(a1 + 12) + 12) + 12) + 16) = 1;
          return kill_task(P(a1));
        }
      }
      else if ( v23 >= 0 )
      {
        mem<u8>(a1 + 24) = v23 + 1;
      }
      return;
    case 0x233:
      if ( mem<u8>(a1 + 24) )
        return;
      if ( check_flag(1148) )
        goto LABEL_165;
      a1 = (u32)gc<u8>(0x803E0000);
      if ( !g_plMode )
      {
        flag_on(1148);
        g_gameMode = 0;
        g_gameMode2 = 9;
        mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
        mem<u32>(t->at<u32>(12) + 16) = 1;
        return kill_task(t);
      }
      return;
    case 0x234:
      v25 = (s8)mem<u8>(a1 + 24);
      if ( v25 == 3 )
      {
        eventeye_on(
          0,
          37000.0f,
          -2450.0f,
          -15270.0f,
          37000.0f,
          -2050.0f,
          -11770.0f,
          54);
        a1 = t->at<u32>(32);
        t->at<u32>(32) = a1 + 1;
        if ( (s32)a1 > 60 )
        {
          set_fade_out();
          ++t->at<u8>(24);
        }
      }
      else if ( v25 >= 3 )
      {
        if ( v25 == 5 )
        {
          a1 = (u32)check_fade();
          if ( !a1 )
          {
            g_plMode = 0;
            g_plStep = 0;
            mem<u32>(t->at<u32>(12) + 16) = 1;
            return kill_task(t);
          }
        }
        else if ( v25 < 5 )
        {
          eventeye_on(
            0,
            37000.0f,
            -2450.0f,
            -15270.0f,
            37000.0f,
            -2050.0f,
            -11770.0f,
            54);
          a1 = (u32)check_fade();
          if ( !a1 )
          {
            set_fade_in();
            ++t->at<u8>(24);
          }
        }
      }
      else if ( v25 == 1 )
      {
        a1 = (u32)check_fade();
        if ( !a1 )
        {
          set_fade_in();
          t->at<u32>(32) = 0;
          ++t->at<u8>(24);
        }
      }
      else if ( v25 >= 1 )
      {
        eventeye_on(
          0,
          37000.0f,
          -2450.0f,
          -15270.0f,
          37000.0f,
          -2050.0f,
          -11770.0f,
          54);
        a1 = t->at<u32>(32);
        t->at<u32>(32) = a1 + 1;
        if ( (s32)a1 > 60 )
        {
          t->at<u32>(32) = 0;
          flag_on(1140);
          ++t->at<u8>(24);
        }
      }
      else if ( v25 >= 0 )
      {
        a1 = (u32)check_flag(1140);
        if ( !a1 )
        {
          a1 = (u32)check_flag(1164);
          if ( a1 )
          {
            a1 = (u32)gc<u8>(0x803E0000);
            if ( !g_plMode )
            {
              g_plMode = 2;
              g_plStep = 0;
              set_fade_out();
              ++t->at<u8>(24);
            }
          }
        }
      }
      return;
    case 0x235:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        a1 = mem<u32>(a1 + 16);
        if ( a1 == (u32)1 )
        {
          g_plMode = 0;
          g_plStep = 0;
          flag_on(1246);
          set_metto(23);
          mem<u32>(t->at<u32>(12) + 16) = 1;
          return kill_task(t);
        }
        else if ( (s32)a1 >= 100 )
        {
          t->child_done = 0;
          v27 = (u16)a1 - 100;
          v28 = name2id("common");
          return make_kaiwawin(v28, v27, t);
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        set_string_dic(0, 12, 263);
        v26 = name2id("common");
        make_kaiwawin(v26, 104, t);
        ++t->at<u8>(24);
      }
      return;
    case 0x236:
      a1 = (u32)check_flag(1201);
      if ( a1 )
        return kill_task(t);
      v29 = (s8)t->at<u8>(24);
      if ( v29 != 2 )
      {
        if ( v29 < 2 )
        {
          if ( t->at<u8>(24) )
          {
            if ( v29 >= 0 )
            {
              if ( t->at<u8>(25) == 1 )
              {
                eventeye_on(
                  0,
                  18635.0f,
                  -2150.0f,
                  -12374.0f,
                  24668.0f,
                  -1450.0f,
                  -12839.0f,
                  54);
                a1 = t->at<u32>(32);
                t->at<u32>(32) = a1 + 1;
                if ( (s32)(a1 + 1) > 60 )
                {
                  t->at<u32>(32) = 0;
                  t->at<u8>(25) = 0;
                  ++t->at<u8>(24);
                }
              }
              else if ( !t->at<u8>(25) )
              {
                eventeye_on(
                  0,
                  24547.0f,
                  -1450.0f,
                  -14544.0f,
                  16311.0f,
                  -2050.0f,
                  -10891.0f,
                  54);
                a1 = t->at<u32>(32);
                t->at<u32>(32) = a1 + 1;
                if ( (s32)(a1 + 1) > 60 )
                {
                  t->at<u32>(32) = 0;
                  ++t->at<u8>(25);
                }
              }
            }
          }
          else if ( t->at<u8>(25) == 1 )
          {
            a1 = t->child_done;
            if ( a1 == (u32)1 )
            {
              t->at<u8>(26) = -1;
              t->at<u8>(25) = 0;
              ++t->at<u8>(24);
              return;
            }
            if ( (s32)a1 >= 100 )
            {
LABEL_313:
              t->child_done = 0;
              v47 = (u16)a1 - 100;
              v48 = name2id("kaiwa09");
              return make_kaiwawin(v48, v47, t);
            }
          }
          else if ( !t->at<u8>(25) )
          {
            g_plMode = 2;
            g_plStep = 0;
            t->child_done = 0;
            v30 = name2id("kaiwa09");
            make_kaiwawin(v30, 19, t);
            t->at<u8>(26) = 0;
            v31 = name2id("f04");
            make_npc_face(0, v31, (s8*)&t->at<u8>(26), P(t->at<u32>(20) + 1), t);
            ++t->at<u8>(25);
          }
          return;
        }
        if ( v29 != 4 )
        {
          if ( v29 >= 4 )
            return;
          v39 = t->at<u32>(32) + 1;
          t->at<u32>(32) = v39;
          if ( v39 > 60 )
            ++t->at<u8>(24);
          return eventeye_on(
                   0,
                   28914.0f,
                   -2250.0f,
                   -15059.0f,
                   20678.0f,
                   -2050.0f,
                   -11406.0f,
                   54);
        }
        eventeye_on(
                          0,
                          28914.0f,
                          -2250.0f,
                          -15059.0f,
                          20678.0f,
                          -2050.0f,
                          -11406.0f,
                          54);
        if ( t->at<u8>(25) != 1 )
        {
          if ( !t->at<u8>(25) )
          {
            t->child_done = 0;
            v40 = name2id("kaiwa09");
            make_kaiwawin(v40, 22, t);
            t->at<u8>(26) = 3;
            v41 = name2id("f02");
            make_npc_face(0, v41, (s8*)&t->at<u8>(26), P(t->at<u32>(20) + 1), t);
            t->at<u8>(28) = 0;
            ++t->at<u8>(25);
          }
          return;
        }
        v42 = t->child_done;
        if ( v42 == 1 )
        {
          t->at<u8>(26) = -1;
          g_plMode = 0;
          g_plStep = 0;
          flag_on(1201);
          return kill_task(t);
        }
        if ( v42 < 100 )
          return;
        v43 = t->at<u8>(28);
        if ( v43 == 1 )
        {
          t->at<u8>(26) = 1;
          ++t->at<u8>(28);
        }
        else if ( v43 >= 1 )
        {
          if ( v43 < 3 )
            t->at<u8>(28) = v43 + 1;
        }
        else if ( v43 >= 0 )
        {
          t->at<u8>(26) = 34;
          ++t->at<u8>(28);
        }
LABEL_273:
        v36 = t->child_done - 100;
        t->child_done = 0;
        v37 = v36;
        v38 = name2id("kaiwa09");
        return make_kaiwawin(v38, v37, t);
      }
      if ( t->at<u8>(25) != 1 )
      {
        if ( !t->at<u8>(25) )
        {
          g_plMode = 2;
          g_plStep = 0;
          t->child_done = 0;
          v32 = name2id("kaiwa09");
          make_kaiwawin(v32, 20, t);
          t->at<u8>(26) = 0;
          v33 = name2id("f04");
          make_npc_face(0, v33, (s8*)&t->at<u8>(26), P(t->at<u32>(20) + 1), t);
          t->at<u8>(28) = 0;
          ++t->at<u8>(25);
        }
        return;
      }
      v34 = t->child_done;
      if ( v34 == 1 )
      {
        t->at<u8>(26) = -1;
        t->at<u8>(25) = 0;
        t->at<u32>(32) = 0;
        ++t->at<u8>(24);
        return;
      }
      if ( v34 >= 100 )
      {
        v35 = t->at<u8>(28);
        if ( v35 == 1 )
        {
          t->at<u8>(28) = v35 + 1;
        }
        else if ( !v35 )
        {
          t->at<u8>(26) = 6;
          ++t->at<u8>(28);
        }
        goto LABEL_273;
      }
      return;
    case 0x237:
      v44 = (s8)mem<u8>(a1 + 24);
      if ( v44 == 3 )
      {
        v49 = mem<u32>(a1 + 32) + 1;
        mem<u32>(a1 + 32) = v49;
        if ( v49 > 60 )
          ++mem<u8>(a1 + 24);
        return eventeye_on(
                 0,
                 28914.0f,
                 -2250.0f,
                 -15059.0f,
                 20678.0f,
                 -2050.0f,
                 -11406.0f,
                 54);
      }
      if ( v44 >= 3 )
      {
        if ( v44 == 5 )
        {
          flag_on(1200);
          g_plMode = 0;
          g_plStep = 0;
          return kill_task(t);
        }
        if ( v44 >= 5 )
          return;
        if ( mem<u8>(a1 + 25) == 1 )
        {
          v52 = mem<u32>(a1 + 16);
          if ( v52 == 1 )
          {
            mem<u8>(a1 + 26) = -1;
            mem<u8>(a1 + 25) = 0;
            ++mem<u8>(a1 + 24);
          }
          else if ( v52 >= 100 )
          {
            v53 = mem<u8>(a1 + 28);
            if ( v53 == 1 )
            {
              t->at<u8>(28) = v53 + 1;
            }
            else if ( !v53 )
            {
              t->at<u8>(26) = 1;
              ++t->at<u8>(28);
            }
            v54 = t->child_done - 100;
            t->child_done = 0;
            v55 = v54;
            v56 = name2id("kaiwa09");
            make_kaiwawin(v56, v55, t);
          }
        }
        else if ( !mem<u8>(a1 + 25) )
        {
          mem<u32>(a1 + 16) = 0;
          v50 = name2id("kaiwa09");
          make_kaiwawin(v50, 27, t);
          t->at<u8>(26) = 7;
          v51 = name2id("f06");
          make_npc_face(0, v51, (s8*)&t->at<u8>(26), P(t->at<u32>(20) + 1), t);
          t->at<u8>(28) = 0;
          ++t->at<u8>(25);
        }
        return eventeye_on(
                 0,
                 28914.0f,
                 -2250.0f,
                 -15059.0f,
                 20678.0f,
                 -2050.0f,
                 -11406.0f,
                 54);
      }
      if ( v44 == 1 )
      {
        a1 = mem<u32>(a1 + 32);
        t->at<u32>(32) = a1 + 1;
        if ( (s32)(a1 + 1) > 60 )
        {
          ++t->at<u8>(24);
        }
        return;
      }
      if ( v44 < 1 )
      {
        if ( v44 >= 0 )
        {
          a1 = (u32)check_flag(1200);
          if ( !a1 )
          {
            a1 = (u32)check_flag(1199);
            if ( a1 )
            {
              a1 = (u32)gc<u8>(0x803E0000);
              if ( !g_plMode )
              {
                g_plMode = 2;
                g_plStep = 0;
                t->at<u32>(32) = 0;
                ++t->at<u8>(24);
              }
            }
          }
        }
        return;
      }
      if ( mem<u8>(a1 + 25) != 1 )
      {
        if ( !mem<u8>(a1 + 25) )
        {
          mem<u32>(a1 + 16) = 0;
          v45 = name2id("kaiwa09");
          make_kaiwawin(v45, 26, t);
          t->at<u8>(26) = 6;
          v46 = name2id("f05");
          make_npc_face(0, v46, (s8*)&t->at<u8>(26), P(t->at<u32>(20) + 1), t);
          t->at<u8>(28) = 0;
          ++t->at<u8>(25);
        }
        return;
      }
      a1 = mem<u32>(a1 + 16);
      if ( a1 == (u32)1 )
      {
        t->at<u32>(32) = 0;
        t->at<u8>(26) = -1;
        t->at<u8>(25) = 0;
        ++t->at<u8>(24);
        return;
      }
      if ( (s32)a1 >= 100 )
        goto LABEL_313;
      return;
    case 0x238:
      if ( !mem<u8>(a1 + 24) )
      {
        flag_on(1188);
        flag_off(1189);
        flag_off(1190);
        flag_off(1191);
        flag_off(1192);
        flag_off(1193);
        flag_off(1194);
        flag_off(1195);
        last_door_flg_on();
        g_gameMode = 7;
        g_gameMode2 = 591694;
        mem<u32>(t->at<u32>(12) + 16) = 1;
        ++t->at<u8>(24);
      }
      return;
    case 0x239:
      if ( !mem<u8>(a1 + 24) )
      {
        flag_on(1190);
        flag_off(1188);
        flag_off(1189);
        flag_off(1191);
        flag_off(1192);
        flag_off(1193);
        flag_off(1194);
        flag_off(1195);
        last_door_flg_on();
        g_gameMode = 7;
        g_gameMode2 = 591694;
        mem<u32>(t->at<u32>(12) + 16) = 1;
        ++t->at<u8>(24);
      }
      return;
    default:
      return;
  }
}
