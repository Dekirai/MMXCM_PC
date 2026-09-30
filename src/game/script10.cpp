// script10.o: stage event scripts.
#include "game/field.h"
#include "game/gimmick.h"
#include "game/mdlware.h"
#include "game/memory.h"
#include "game/script.h"
#include "game/sound.h"
#include "game/subsystems.h"

// 8009A730 script10__FP7task_st
void script10(task_st* t) {
    u64 v2 = 0;
    u64 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    u64 v7 = 0;
    s32 v8 = 0;
    u64 v9 = 0;
    u64 v10 = 0;
    u64 v11 = 0;
    u64 v12 = 0;
    s32 v13 = 0;
    u64 v14 = 0;
    u64 v15 = 0;
    u64 v16 = 0;
    u64 v17 = 0;
    u64 v18 = 0;
    u64 v19 = 0;
    u64 v20 = 0;
    u64 v21 = 0;
    u64 v22 = 0;
    u64 v23 = 0;
    s32 v24 = 0;
    u64 v25 = 0;
    s16 v26 = 0;
    u64 v27 = 0;
    s32 v28 = 0;
    u64 v29 = 0;
    s32 v30 = 0;
    u64 v31 = 0;
    s32 v32 = 0;
    u64 v33 = 0;
    s32 v34 = 0;
    u64 v35 = 0;
    s8 v36 = 0;
    u64 v37 = 0;
    s32 v38 = 0;
    u64 v39 = 0;
    s32 v40 = 0;
    u64 v41 = 0;
    u64 v42 = 0;
    u64 v43 = 0;
    s32 v44 = 0;
    u64 v45 = 0;
    u64 v46 = 0;
    s16 v47 = 0;
    u64 v48 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  switch ( mem<u16>(a1 + 40) )
  {
    case 0x240:
      if ( !mem<u8>(a1 + 24) )
        goto LABEL_190;
      break;
    case 0x242:
      if ( !mem<u8>(a1 + 24) )
      {
        last_door_flg_on();
        g_gameMode = 4;
        g_gameMode2 = 95;
        kill_task(t);
      }
      break;
    case 0x243:
      if ( !mem<u8>(a1 + 24) )
      {
        last_door_flg_on();
        g_gameMode = 4;
        g_gameMode2 = 101;
        kill_task(t);
      }
      break;
    case 0x244:
      if ( !mem<u8>(a1 + 24) )
      {
        last_door_flg_on();
        if ( check_flag(1212) )
        {
          g_gameMode = 7;
          g_gameMode2 = 657985;
        }
        else
        {
          minimap_flag_on2(8, 0);
          dv_flag_on((u32*)&G<u8>(0x804A2BEC), 37, 300);
          flag_on(1212);
          g_gameMode = 4;
          g_gameMode2 = 86;
          mem<u32>(t->at<u32>(12) + 16) = 1;
        }
        goto LABEL_234;
      }
      break;
    case 0x245:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v4 = mem<u32>(a1 + 16);
        if ( v4 == 1 )
        {
          g_gameMode = 8;
          g_gameMode2 = 268435554;
          mem<u32>(mem<u32>(mem<u32>(a1 + 12) + 12) + 16) = 1;
          mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
          kill_task(P(a1));
        }
        else if ( v4 >= 100 )
        {
          v5 = (s16)(v4 - 100);
          mem<u32>(a1 + 16) = 0;
          if ( v5 == 26 )
            mem<u8>(a1 + 25) = 8;
          goto LABEL_284;
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        if ( check_flag(1204) )
          goto LABEL_204;
        flag_on(1204);
        g_plAnim = 8;
        g_plMode = 7;
        g_plStep = 0;
        t->child_done = 0;
        v2 = name2id("kaiwa10");
        make_kaiwawin(v2, 25, t);
        t->at<u8>(25) = 1;
        v3 = name2id("p00");
        make_npc_face(0, v3, (s8*)&t->at<u8>(25), P(t->at<u32>(20) + 1), t);
        ++t->at<u8>(24);
      }
      break;
    case 0x24C:
      if ( !mem<u8>(a1 + 24) )
      {
        last_door_flg_on();
        g_gameMode = 4;
        g_gameMode2 = 97;
        kill_task(t);
      }
      break;
    case 0x24D:
      if ( !mem<u8>(a1 + 24) )
      {
        last_door_flg_on();
        g_gameMode = 4;
        g_gameMode2 = 96;
        kill_task(t);
      }
      break;
    case 0x24E:
      a1 = (u32)mem<u8>(a1 + 24);
      if ( (s8)a1 == 1 )
      {
        last_door_flg_on();
        g_gameMode = 7;
        g_gameMode2 = 658753;
        kill_task(t);
      }
      else if ( !(u8)a1 )
      {
        t->at<u8>(24) = 1;
      }
      break;
    case 0x24F:
      a1 = (u32)mem<u8>(a1 + 24);
      if ( (s8)a1 == 1 )
      {
        last_door_flg_on();
        g_gameMode = 7;
        g_gameMode2 = 659009;
        kill_task(t);
      }
      else if ( !(u8)a1 )
      {
        t->at<u8>(24) = 1;
      }
      break;
    case 0x250:
      a1 = (u32)mem<u8>(a1 + 24);
      if ( (s8)a1 == 1 )
      {
        last_door_flg_on();
        g_gameMode = 7;
        g_gameMode2 = 659265;
        kill_task(t);
      }
      else if ( !(u8)a1 )
      {
        t->at<u8>(24) = 1;
      }
      break;
    case 0x251:
      a1 = (u32)mem<u8>(a1 + 24);
      if ( (s8)a1 == 1 )
      {
        last_door_flg_on();
        g_gameMode = 7;
        g_gameMode2 = 659521;
        kill_task(t);
      }
      else if ( !(u8)a1 )
      {
        t->at<u8>(24) = 1;
      }
      break;
    case 0x252:
      v6 = (s8)mem<u8>(a1 + 24);
      if ( v6 == 1 )
      {
        v8 = mem<u32>(a1 + 16);
        if ( v8 == 1 )
          goto LABEL_51;
        if ( v8 >= 100 )
          goto LABEL_298;
      }
      else if ( v6 >= 1 )
      {
        if ( v6 < 3 && mem<u32>(a1 + 16) == 1 )
          goto LABEL_190;
      }
      else if ( v6 >= 0 )
      {
        mem<u32>(a1 + 16) = 0;
        v7 = name2id("kaiwa10");
        make_kaiwawin(v7, 5, t);
        ++t->at<u8>(24);
      }
      break;
    case 0x253:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v8 = mem<u32>(a1 + 16);
        if ( v8 == 1 )
          goto LABEL_60;
        if ( v8 >= 100 )
          goto LABEL_298;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        g_plMode = 2;
        g_plStep = 0;
        v9 = name2id("kaiwa10");
        make_kaiwawin(v9, 15, t);
        t->at<u8>(25) = 34;
        v10 = name2id("f01");
        make_npc_face(0, v10, (s8*)&t->at<u8>(25), P(t->at<u32>(20) + 1), t);
        ++t->at<u8>(24);
      }
      break;
    case 0x254:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v13 = mem<u32>(a1 + 16);
        if ( v13 == 1 )
        {
          g_gameMode = 0;
          g_gameMode2 = 10;
          mem<u32>(mem<u32>(mem<u32>(a1 + 12) + 12) + 16) = 1;
          mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
          kill_task(P(a1));
        }
        else if ( v13 >= 100 )
        {
          v5 = (s16)(v13 - 100);
          mem<u32>(a1 + 16) = 0;
          switch ( v5 )
          {
            case 12:
              mem<u8>(a1 + 25) = 7;
              break;
            case 13:
              mem<u8>(a1 + 25) = 6;
              break;
            case 14:
              mem<u8>(a1 + 25) = 1;
              break;
          }
          goto LABEL_284;
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        if ( check_flag(1220) )
          goto LABEL_204;
        flag_on(1220);
        g_plMode = 2;
        g_plStep = 0;
        t->child_done = 0;
        v11 = name2id("kaiwa10");
        make_kaiwawin(v11, 11, t);
        t->at<u8>(25) = 5;
        v12 = name2id("f04");
        make_npc_face(0, v12, (s8*)&t->at<u8>(25), P(t->at<u32>(20) + 1), t);
        ++t->at<u8>(24);
      }
      break;
    case 0x255:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v8 = mem<u32>(a1 + 16);
        if ( v8 == 1 )
        {
LABEL_60:
          g_plMode = 0;
          g_plStep = 0;
          mem<u8>(a1 + 25) = -1;
          mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
          kill_task(P(a1));
        }
        else if ( v8 >= 100 )
        {
          goto LABEL_298;
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        goto LABEL_80;
      }
      break;
    case 0x256:
      switch ( mem<u8>(a1 + 24) )
      {
        case 0u:
          flag_on(1215);
          if ( check_flag(1205) )
          {
            if ( check_flag(1206) )
            {
              if ( check_flag(1207) )
              {
                if ( check_flag(1208) )
                  goto LABEL_204;
                g_plMode = 2;
                g_plStep = 0;
                t->child_done = 0;
                v22 = name2id("kaiwa10");
                make_kaiwawin(v22, 55, t);
                t->at<u8>(25) = 0;
                v23 = name2id("fe2");
                make_npc_face(0, v23, (s8*)&t->at<u8>(25), P(t->at<u32>(20) + 1), t);
                t->at<u8>(24) = 4;
              }
              else
              {
                g_plMode = 2;
                g_plStep = 0;
                t->child_done = 0;
                v20 = name2id("kaiwa10");
                make_kaiwawin(v20, 50, t);
                t->at<u8>(25) = 0;
                v21 = name2id("f1a");
                make_npc_face(0, v21, (s8*)&t->at<u8>(25), P(t->at<u32>(20) + 1), t);
                t->at<u8>(24) = 3;
              }
            }
            else
            {
              g_plMode = 2;
              g_plStep = 0;
              t->child_done = 0;
              v18 = name2id("kaiwa10");
              make_kaiwawin(v18, 45, t);
              t->at<u8>(25) = 0;
              v19 = name2id("fe1");
              make_npc_face(0, v19, (s8*)&t->at<u8>(25), P(t->at<u32>(20) + 1), t);
              t->at<u8>(24) = 2;
            }
          }
          else
          {
            g_plMode = 2;
            g_plStep = 0;
            t->child_done = 0;
            v16 = name2id("kaiwa10");
            make_kaiwawin(v16, 40, t);
            t->at<u8>(25) = 0;
            v17 = name2id("fe0");
            make_npc_face(0, v17, (s8*)&t->at<u8>(25), P(t->at<u32>(20) + 1), t);
            t->at<u8>(24) = 1;
          }
          break;
        case 1u:
          a1 = mem<u32>(a1 + 16);
          if ( a1 == (u32)1 )
          {
            flag_on(1216);
            flag_on(1205);
            g_gameMode = 8;
            g_gameMode2 = 268435555;
            mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
            mem<u32>(t->at<u32>(12) + 16) = 1;
            kill_task(t);
          }
          else if ( (s32)a1 >= 100 )
          {
            v24 = (s16)((u16)a1 - 100);
            if ( v24 == 41 )
              t->at<u8>(25) = 5;
            goto LABEL_194;
          }
          break;
        case 2u:
          a1 = mem<u32>(a1 + 16);
          if ( a1 == (u32)1 )
          {
            flag_on(1217);
            flag_on(1206);
            g_gameMode = 8;
            g_gameMode2 = 268435556;
            mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
            mem<u32>(t->at<u32>(12) + 16) = 1;
            kill_task(t);
          }
          else if ( (s32)a1 >= 100 )
          {
            v24 = (s16)((u16)a1 - 100);
            if ( v24 == 46 )
            {
              t->at<u8>(25) = 6;
            }
            else if ( v24 == 47 )
            {
              t->at<u8>(25) = 7;
            }
            goto LABEL_194;
          }
          break;
        case 3u:
          a1 = mem<u32>(a1 + 16);
          if ( a1 == (u32)1 )
          {
            flag_on(1218);
            flag_on(1207);
            g_gameMode = 8;
            g_gameMode2 = 268435557;
            mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
            mem<u32>(t->at<u32>(12) + 16) = 1;
            kill_task(t);
          }
          else if ( (s32)a1 >= 100 )
          {
            v24 = (s16)((u16)a1 - 100);
            if ( v24 == 51 )
              t->at<u8>(25) = 3;
            goto LABEL_194;
          }
          break;
        case 4u:
          a1 = mem<u32>(a1 + 16);
          if ( a1 == (u32)1 )
            goto LABEL_115;
          if ( (s32)a1 >= 100 )
          {
            v24 = (s16)((u16)a1 - 100);
            if ( v24 != 56 )
              goto LABEL_194;
            t->at<u8>(25) = 0x80;
            ++t->at<u8>(24);
          }
          break;
        case 5u:
          mem<u8>(a1 + 25) = 34;
          mem<u32>(a1 + 16) = 0;
          v25 = name2id("kaiwa10");
          make_kaiwawin(v25, 56, t);
          ++t->at<u8>(24);
          break;
        case 6u:
          a1 = mem<u32>(a1 + 16);
          if ( a1 == (u32)1 )
          {
LABEL_115:
            flag_on(1219);
            flag_on(1208);
            g_gameMode = 8;
            g_gameMode2 = 268435558;
            mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
            mem<u32>(t->at<u32>(12) + 16) = 1;
            kill_task(t);
          }
          else if ( (s32)a1 >= 100 )
          {
            goto LABEL_123;
          }
          break;
        default:
          return;
      }
      break;
    case 0x257:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        flag_on(1216);
        g_gameMode = 8;
        g_gameMode2 = 268435555;
        mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
        mem<u32>(t->at<u32>(12) + 16) = 1;
        kill_task(t);
      }
      else if ( !mem<u8>(a1 + 24) )
      {
LABEL_80:
        g_plMode = 2;
        g_plStep = 0;
        mem<u32>(a1 + 16) = 0;
        v14 = name2id("kaiwa10");
        make_kaiwawin(v14, 20, t);
        t->at<u8>(25) = 0;
        v15 = name2id("f02");
        make_npc_face(0, v15, (s8*)&t->at<u8>(25), P(t->at<u32>(20) + 1), t);
        ++t->at<u8>(24);
      }
      break;
    case 0x258:
      v28 = (s8)mem<u8>(a1 + 24);
      if ( v28 == 1 )
      {
        v8 = mem<u32>(a1 + 16);
        if ( v8 == 1 )
        {
          mem<u32>(mem<u32>(a1 + 12) + 16) = 10;
          mem<u32>(a1 + 16) = 0;
          make_shop(P(a1), 0, 0);
          ++t->at<u8>(24);
        }
        else if ( v8 >= 100 )
        {
          goto LABEL_298;
        }
      }
      else if ( v28 >= 1 )
      {
        if ( v28 < 3 && mem<u32>(a1 + 16) == 1 )
          goto LABEL_190;
      }
      else if ( v28 >= 0 )
      {
        mem<u32>(a1 + 16) = 0;
        v29 = name2id("kaiwa10");
        make_kaiwawin(v29, 8, t);
        ++t->at<u8>(24);
      }
      break;
    case 0x259:
      v30 = (s8)mem<u8>(a1 + 24);
      if ( v30 == 1 )
      {
        v8 = mem<u32>(a1 + 16);
        if ( v8 == 1 )
        {
          mem<u32>(mem<u32>(a1 + 12) + 16) = 10;
          mem<u32>(a1 + 16) = 0;
          make_shop(P(a1), 1, 0);
          ++t->at<u8>(24);
        }
        else if ( v8 >= 100 )
        {
          goto LABEL_298;
        }
      }
      else if ( v30 >= 1 )
      {
        if ( v30 < 3 && mem<u32>(a1 + 16) == 1 )
          goto LABEL_190;
      }
      else if ( v30 >= 0 )
      {
        mem<u32>(a1 + 16) = 0;
        v31 = name2id("kaiwa10");
        make_kaiwawin(v31, 7, t);
        ++t->at<u8>(24);
      }
      break;
    case 0x25A:
      v32 = (s8)mem<u8>(a1 + 24);
      if ( v32 == 1 )
      {
        v8 = mem<u32>(a1 + 16);
        if ( v8 == 1 )
        {
          mem<u32>(mem<u32>(a1 + 12) + 16) = 10;
          mem<u32>(a1 + 16) = 0;
          make_shop(P(a1), 2, 0);
          ++t->at<u8>(24);
        }
        else if ( v8 >= 100 )
        {
          goto LABEL_298;
        }
      }
      else if ( v32 >= 1 )
      {
        if ( v32 < 3 && mem<u32>(a1 + 16) == 1 )
          goto LABEL_190;
      }
      else if ( v32 >= 0 )
      {
        mem<u32>(a1 + 16) = 0;
        v33 = name2id("kaiwa10");
        make_kaiwawin(v33, 6, t);
        ++t->at<u8>(24);
      }
      break;
    case 0x25B:
      v34 = (s8)mem<u8>(a1 + 24);
      if ( v34 == 1 )
      {
        v8 = mem<u32>(a1 + 16);
        if ( v8 == 1 )
        {
LABEL_51:
          mem<u32>(mem<u32>(a1 + 12) + 16) = 10;
          mem<u32>(a1 + 16) = 0;
          make_shop(P(a1), 3, 0);
          ++t->at<u8>(24);
        }
        else if ( v8 >= 100 )
        {
          goto LABEL_298;
        }
      }
      else if ( v34 >= 1 )
      {
        if ( v34 < 3 && mem<u32>(a1 + 16) == 1 )
          goto LABEL_190;
      }
      else if ( v34 >= 0 )
      {
        mem<u32>(a1 + 16) = 0;
        v35 = name2id("kaiwa10");
        make_kaiwawin(v35, 9, t);
        ++t->at<u8>(24);
      }
      break;
    case 0x25C:
      v36 = mem<u8>(a1 + 24);
      if ( v36 == 3 )
      {
        a1 = (u32)check_fade();
        if ( !a1 )
        {
          b_pl_recover_bed();
          Se_On(0, 49, 0);
          mem<u32>(t->at<u32>(12) + 16) = 10;
          t->at<u32>(32) = 0;
          ++t->at<u8>(24);
        }
      }
      else if ( v36 >= 3 )
      {
        if ( v36 == 5 )
        {
          a1 = (u32)check_fade();
          if ( !a1 )
            goto LABEL_204;
        }
        else if ( v36 < 5 )
        {
          a1 = mem<u32>(a1 + 32);
          t->at<u32>(32) = a1 + 1;
          if ( (s32)a1 > 30 )
          {
            set_fade_in();
            ++t->at<u8>(24);
          }
        }
      }
      else if ( v36 == 1 )
      {
        v38 = mem<u32>(a1 + 16);
        if ( v38 == 1 )
          goto LABEL_190;
        if ( v38 >= 100 )
        {
          v24 = (s16)(v38 - 100);
          if ( v24 == 71 )
            mem<u8>(a1 + 24) = v36 + 1;
LABEL_194:
          t->child_done = 0;
          v39 = name2id("kaiwa10");
          make_kaiwawin(v39, v24, t);
        }
      }
      else if ( v36 >= 1 )
      {
        a1 = mem<u32>(a1 + 16);
        if ( a1 == (u32)1 )
          goto LABEL_196;
        if ( (s32)a1 >= 100 )
        {
LABEL_123:
          t->child_done = 0;
          v26 = (u16)a1 - 100;
          v27 = name2id("kaiwa10");
          make_kaiwawin(v27, v26, t);
        }
      }
      else if ( v36 >= 0 )
      {
        mem<u32>(a1 + 16) = 0;
        v37 = name2id("kaiwa10");
        make_kaiwawin(v37, 10, t);
        ++t->at<u8>(24);
      }
      break;
    case 0x25D:
      if ( !mem<u8>(a1 + 24) )
      {
        last_door_flg_on();
        g_gameMode = 4;
        g_gameMode2 = 99;
        kill_task(t);
      }
      break;
    case 0x25E:
      if ( !mem<u8>(a1 + 24) )
      {
        last_door_flg_on();
        g_gameMode = 4;
        g_gameMode2 = 100;
        kill_task(t);
      }
      break;
    case 0x25F:
      if ( !mem<u8>(a1 + 24) )
      {
        last_door_flg_on();
        g_gameMode = 4;
        g_gameMode2 = 98;
        kill_task(t);
      }
      break;
    case 0x260:
      if ( !mem<u8>(a1 + 24) )
      {
        last_door_flg_on();
        g_gameMode = 4;
        g_gameMode2 = 102;
        kill_task(t);
      }
      break;
    case 0x261:
      if ( !mem<u8>(a1 + 24) )
      {
        last_door_flg_on();
        g_gameMode = 4;
        g_gameMode2 = 103;
        kill_task(t);
      }
      break;
    case 0x262:
      if ( !mem<u8>(a1 + 24) )
      {
        if ( check_flag(1213) )
        {
          g_gameMode = 7;
          g_gameMode2 = 656961;
        }
        else
        {
          flag_on(1213);
          g_gameMode = 4;
          g_gameMode2 = 86;
          mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
          mem<u32>(t->at<u32>(12) + 16) = 1;
        }
        goto LABEL_234;
      }
      break;
    case 0x263:
      if ( !mem<u8>(a1 + 24) )
      {
        flag_on(1205);
        flag_on(1206);
        flag_on(1207);
        flag_on(1208);
        flag_on(1215);
        if ( !check_flag(1218) )
        {
          flag_off(1215);
          flag_off(1207);
        }
        goto LABEL_234;
      }
      break;
    case 0x264:
      if ( !mem<u8>(a1 + 24) )
      {
        flag_on(1205);
        flag_on(1206);
        flag_on(1207);
        flag_on(1208);
        flag_on(1215);
        if ( !check_flag(1219) )
        {
          flag_off(1215);
          flag_off(1208);
        }
        goto LABEL_234;
      }
      break;
    case 0x265:
      if ( !mem<u8>(a1 + 24) )
      {
        flag_on(1205);
        flag_on(1206);
        flag_on(1207);
        flag_on(1208);
        flag_on(1215);
        if ( !check_flag(1216) )
        {
          flag_off(1215);
          flag_off(1205);
        }
        goto LABEL_234;
      }
      break;
    case 0x266:
      if ( !mem<u8>(a1 + 24) )
      {
        flag_on(1205);
        flag_on(1206);
        flag_on(1207);
        flag_on(1208);
        flag_on(1215);
        if ( !check_flag(1217) )
        {
          flag_off(1215);
          flag_off(1206);
        }
LABEL_234:
        kill_task(t);
      }
      break;
    case 0x267:
      v40 = (s8)mem<u8>(a1 + 24);
      if ( v40 == 2 )
      {
        eventeye_on(
          0,
          0.0f,
          -3000.0f,
          22000.0f,
          0.0f,
          -1300.0f,
          26500.0f,
          54);
        a1 = t->at<u32>(32);
        t->at<u32>(32) = a1 + 1;
        if ( (s32)(a1 + 1) > 60 )
        {
          Se_On(0, 50, 0);
          flag_on(1214);
          t->at<u32>(32) = 0;
          ++t->at<u8>(24);
        }
      }
      else if ( v40 >= 2 )
      {
        if ( v40 == 4 )
        {
          eventeye_on(
            0,
            0.0f,
            -3000.0f,
            22000.0f,
            0.0f,
            -1300.0f,
            26500.0f,
            54);
          a1 = (u32)check_fade();
          if ( !a1 )
          {
            set_fade_in();
            g_plMode = 0;
            g_plStep = 0;
            kill_task(t);
          }
        }
        else if ( v40 < 4 )
        {
          eventeye_on(
            0,
            0.0f,
            -3000.0f,
            22000.0f,
            0.0f,
            -1300.0f,
            26500.0f,
            54);
          a1 = t->at<u32>(32);
          t->at<u32>(32) = a1 + 1;
          if ( (s32)(a1 + 1) > 60 )
          {
LABEL_196:
            set_fade_out();
            ++t->at<u8>(24);
          }
        }
      }
      else if ( mem<u8>(a1 + 24) )
      {
        if ( v40 >= 0 )
        {
          a1 = (u32)check_fade();
          if ( !a1 )
          {
            set_fade_in();
            t->at<u32>(32) = 0;
            ++t->at<u8>(24);
          }
        }
      }
      else
      {
        if ( check_flag(1214)
          || !check_flag(1216)
          || !check_flag(1217)
          || !check_flag(1218)
          || !check_flag(1219) )
        {
          goto LABEL_204;
        }
        a1 = (u32)(u8)g_plMode;
        if ( !g_plMode || g_plMode == 1 )
        {
          g_plMode = 2;
          g_plStep = 0;
          flag_off(1214);
          set_fade_out();
          ++t->at<u8>(24);
        }
      }
      break;
    case 0x268:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v8 = mem<u32>(a1 + 16);
        if ( v8 == 1 )
          goto LABEL_269;
        if ( v8 >= 100 )
          goto LABEL_298;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        if ( check_flag(1215) || g_plMode && g_plMode != 1 )
          goto LABEL_204;
        t->child_done = 0;
        g_plMode = 2;
        g_plStep = 0;
        v41 = name2id("kaiwa10");
        make_kaiwawin(v41, 59, t);
        ++t->at<u8>(24);
      }
      break;
    case 0x269:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v44 = mem<u32>(a1 + 16);
        if ( v44 == 1 )
        {
          g_gameMode = 8;
          g_gameMode2 = 268435559;
          mem<u32>(mem<u32>(mem<u32>(a1 + 12) + 12) + 16) = 1;
          mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
          kill_task(P(a1));
        }
        else if ( v44 >= 100 )
        {
          v5 = (s16)(v44 - 100);
          mem<u32>(a1 + 16) = 0;
          if ( v5 == 61 )
          {
            mem<u8>(a1 + 25) = 1;
          }
          else if ( v5 == 62 )
          {
            mem<u8>(a1 + 25) = 13;
          }
LABEL_284:
          v45 = name2id("kaiwa10");
          make_kaiwawin(v45, v5, t);
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        if ( check_flag(1203) )
        {
LABEL_204:
          mem<u32>(t->at<u32>(12) + 16) = 1;
          kill_task(t);
        }
        else
        {
          flag_on(1203);
          g_plAnim = 8;
          g_plMode = 7;
          g_plStep = 0;
          t->child_done = 0;
          v42 = name2id("kaiwa10");
          make_kaiwawin(v42, 60, t);
          t->at<u8>(25) = 0;
          v43 = name2id("f26");
          make_npc_face(0, v43, (s8*)&t->at<u8>(25), P(t->at<u32>(20) + 1), t);
          ++t->at<u8>(24);
        }
      }
      break;
    case 0x26A:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        a1 = (u32)check_fade();
        if ( !a1 )
        {
          dv_flag_on((u32*)&G<u8>(0x804A2BEC), 38, 300);
          dv_flag_on((u32*)&G<u8>(0x804A2BEC), 39, 300);
          g_gameMode = 4;
          g_gameMode2 = 88;
          a1 = mem<u32>(t->at<u32>(12) + 12);
          mem<u32>(a1 + 16) = 1;
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        set_fade_out();
        g_plMode = 4;
        g_plStep = 0;
        g_plTargetX = -100.0f;
        g_plTargetZ = 46600.0f;
        ++t->at<u8>(24);
      }
      break;
    case 0x26B:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v8 = mem<u32>(a1 + 16);
        if ( v8 == 1 )
        {
LABEL_269:
          g_plMode = 0;
          g_plStep = 0;
          mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
          kill_task(P(a1));
        }
        else if ( v8 >= 100 )
        {
LABEL_298:
          mem<u32>(a1 + 16) = 0;
          v47 = v8 - 100;
          v48 = name2id("kaiwa10");
          make_kaiwawin(v48, v47, t);
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        if ( g_plMode && g_plMode != 1 )
        {
LABEL_190:
          mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
          kill_task(P(a1));
        }
        else
        {
          mem<u32>(a1 + 16) = 0;
          g_plMode = 2;
          g_plStep = 0;
          v46 = name2id("kaiwa10");
          make_kaiwawin(v46, 1, t);
          ++t->at<u8>(24);
        }
      }
      break;
    default:
      return;
  }
  return;
}
