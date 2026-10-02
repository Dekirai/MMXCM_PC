// script05.o: stage event scripts.
#include "game/field.h"
#include "game/gimmick.h"
#include "game/mdlware.h"
#include "game/memory.h"
#include "game/script.h"
#include "game/sound.h"
#include "game/subsystems.h"

void script05(task_st* t);

// 801CC7E8 script05__FP7task_st
void script05(task_st* t) {
    f32* v1 = nullptr;
    f32 cam_[6] = {};
    s32 v3 = 0;
    u64 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    u64 v7 = 0;
    u64 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    u64 v11 = 0;
    s32 v12 = 0;
    u64 v13 = 0;
    s32 v14 = 0;
    u64 v15 = 0;
    s8 v16 = 0;
    u64 v17 = 0;
    u64 v18 = 0;
    u64 v19 = 0;
    u64 v20 = 0;
    u64 v21 = 0;
    u64 v22 = 0;
    u64 v23 = 0;
    u64 v24 = 0;
    char* v25 = nullptr;
    s32* v26 = nullptr;
    s32 v27 = 0;
    s32 v28 = 0;
    s32 v29 = 0;
    s32 v30 = 0;
    u64 v31 = 0;
    s32 v32 = 0;
    char* p_saved_lr = nullptr;
    s32* v34 = nullptr;
    s32 v35 = 0;
    s32 v36 = 0;
    s32 v37 = 0;
    s32 v38 = 0;
    u64 v39 = 0;
    s32 v40 = 0;
    u64 v41 = 0;
    u64 v42 = 0;
    s32 v43 = 0;
    s32 v44 = 0;
    s32 v45 = 0;
    s16 v46 = 0;
    u64 v47 = 0;
    s32 v48 = 0;
    u64 v49 = 0;
    u64 v50 = 0;
    u64 v51 = 0;
    u64 v52 = 0;
    s32 v53 = 0;
    s16 v54 = 0;
    u64 v55 = 0;
    s32 v56 = 0;
    u64 v57 = 0;
    u64 v58 = 0;
    u64 v59 = 0;
    u64 v60 = 0;
    s16 v61 = 0;
    u64 v62 = 0;
    s8 v63 = 0;
    u64 v64 = 0;
    u64 v65 = 0;
    s32 v66 = 0;
    u64 v67 = 0;
    u64 v68 = 0;
    u64 v69 = 0;
    s32 v70 = 0;
    u64 v71 = 0;
    u64 v72 = 0;
    s16 v73 = 0;
    u64 v74 = 0;
    s16 i = 0;
    s32 v76 = 0;
    s16 j = 0;
    u64 v78 = 0;
    s16 v79 = 0;
    u64 v80 = 0;
    char saved_lr = 0;
    char v83 = 0;
    char v84 = 0;
    char v85 = 0;
    char v86 = 0;
    char v87 = 0;
    char v88 = 0;
    char v89 = 0;
    char v90 = 0;
    char v91 = 0;
    char v92 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  switch ( mem<u16>(a1 + 40) )
  {
    case 0x159:
      if ( !mem<u8>(a1 + 24) )
        goto LABEL_376;
      break;
    case 0x15A:
      if ( !mem<u8>(a1 + 24) )
      {
        if ( check_flag(937) )
          goto LABEL_398;
        a1 = (u32)(gc<u8>(0x803E0000));
        if ( !g_plMode )
        {
          flag_on(937);
          g_gameMode = 0;
          g_gameMode2 = 5;
          mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
          mem<u32>(t->at<u32>(12) + 16) = 1;
          kill_task(P(t));
        }
      }
      break;
    case 0x15B:
      v3 = (s8)mem<u8>(a1 + 24);
      if ( v3 == 2 )
      {
        g_plMode = 2;
        g_plStep = 0;
        mem<u32>(a1 + 16) = 0;
        v4 = name2id("kaiwa05");
        make_kaiwawin(v4, 0, P(t));
        ++t->at<u8>(24);
      }
      else if ( v3 >= 2 )
      {
        if ( v3 < 4 )
        {
          v5 = mem<u32>(a1 + 16);
          if ( v5 == 1 )
          {
            mem<u8>(a1 + 25) = -1;
            mem<u8>(a1 + 26) = -1;
            g_plMode = 0;
            g_plStep = 0;
            g_plCollide = 1;
            g_plBlend = 17;
            mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
            kill_task(P(a1));
          }
          else if ( v5 >= 100 )
          {
            v6 = (s8)mem<u8>(a1 + 28);
            if ( v6 == 2 )
            {
              mem<u8>(a1 + 25) = 7;
              ++mem<u8>(a1 + 28);
            }
            else
            {
              if ( v6 >= 2 )
              {
                if ( v6 >= 4 )
                  goto LABEL_265;
              }
              else
              {
                if ( !mem<u8>(a1 + 28) )
                {
                  mem<u8>(a1 + 25) = 0;
                  v7 = name2id("f06");
                  make_npc_face(0, v7, P((char*)&t->at<u8>(25)), P(t->at<u32>(20) + 1), P(t));
                  ++t->at<u8>(28);
                  goto LABEL_265;
                }
                if ( v6 < 0 )
                  goto LABEL_265;
              }
              mem<u8>(a1 + 25) = 6;
              ++mem<u8>(a1 + 28);
            }
            goto LABEL_265;
          }
        }
      }
      else if ( mem<u8>(a1 + 24) )
      {
        if ( v3 >= 0 )
        {
          a1 = mem<u32>(a1 + 32);
          t->at<u32>(32) = a1 + 1;
          if ( t->at<s32>(32) > 180 )
            goto LABEL_20;
        }
      }
      else
      {
        if ( check_flag(928) )
          goto LABEL_398;
        flag_on(928);
        g_plMode = 2;
        g_plStep = 0;
        Se_On(0, 105, 0);
        t->at<u32>(32) = 0;
        t->at<u8>(28) = 0;
        ++t->at<u8>(24);
      }
      break;
    case 0x15C:
      if ( !mem<u8>(a1 + 24) )
      {
        if ( !check_flag(932) )
        {
          flag_on(932);
          g_gameMode = 4;
          g_gameMode2 = 39;
          mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
          pl_add(6);
        }
        goto LABEL_158;
      }
      break;
    case 0x15D:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v9 = mem<u32>(a1 + 16);
        if ( v9 == 1 )
          goto LABEL_376;
        if ( v9 >= 100 )
          goto LABEL_407;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        v8 = name2id("kaiwa05");
        make_kaiwawin(v8, 36, P(t));
        ++t->at<u8>(24);
      }
      break;
    case 0x15E:
      if ( !mem<u8>(a1 + 24) )
      {
        if ( !check_flag(933) )
        {
          flag_on(933);
          g_gameMode = 4;
          g_gameMode2 = 40;
          mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
        }
        goto LABEL_158;
      }
      break;
    case 0x15F:
      v10 = (s8)mem<u8>(a1 + 24);
      if ( v10 == 2 )
      {
        mem<u32>(a1 + 16) = 0;
        v11 = name2id("kaiwa05");
        make_kaiwawin(v11, 51, P(t));
        t->at<u8>(28) = 0;
        ++t->at<u8>(24);
      }
      else if ( v10 >= 2 )
      {
        if ( v10 == 4 )
        {
          a1 = mem<u32>(a1 + 16);
          if ( a1 == (u32)1 )
          {
            flag_on(936);
            flag_off(939);
            g_plMode = 0;
            g_plStep = 0;
            g_plCollide = 1;
            g_plBlend = 17;
            mem<u32>(t->at<u32>(12) + 16) = 1;
            kill_task(P(t));
          }
          else if ( (s32)a1 >= 100 )
          {
            goto LABEL_339;
          }
        }
        else if ( v10 < 4 )
        {
          v12 = mem<u32>(a1 + 16);
          if ( v12 == 1 )
          {
            mem<u8>(a1 + 25) = -1;
            mem<u8>(a1 + 26) = -1;
            mem<u32>(a1 + 16) = 0;
            set_string_dic(0, 0, 1);
            v13 = name2id("common");
            make_kaiwawin(v13, 102, P(t));
            ++t->at<u8>(24);
          }
          else if ( v12 >= 100 )
          {
            v14 = (s8)mem<u8>(a1 + 28);
            if ( v14 == 1 )
            {
              mem<u8>(a1 + 25) = 34;
              ++mem<u8>(a1 + 28);
            }
            else if ( v14 >= 1 )
            {
              if ( v14 < 3 )
              {
                mem<u8>(a1 + 25) = 1;
                ++mem<u8>(a1 + 28);
              }
            }
            else if ( v14 >= 0 )
            {
              mem<u8>(a1 + 25) = 3;
              v15 = name2id("f02");
              make_npc_face(0, v15, P((char*)&t->at<u8>(25)), P(t->at<u32>(20) + 1), P(t));
              ++t->at<u8>(28);
            }
            goto LABEL_265;
          }
        }
      }
      else if ( mem<u8>(a1 + 24) )
      {
        if ( v10 >= 0 )
        {
          a1 = mem<u32>(a1 + 32);
          t->at<u32>(32) = a1 + 1;
          if ( t->at<s32>(32) > 180 )
          {
LABEL_20:
            Se_Off(0, 105);
            t->at<u32>(32) = 0;
            ++t->at<u8>(24);
          }
        }
      }
      else
      {
        if ( check_flag(931) )
          goto LABEL_398;
        pl_add(17);
        flag_on(931);
        g_plMode = 2;
        g_plStep = 0;
        Se_On(0, 105, 0);
        t->at<u32>(32) = 0;
        ++t->at<u8>(24);
      }
      break;
    case 0x160:
      if ( !mem<u8>(a1 + 24) )
      {
        last_door_flg_on();
        if ( check_flag(935) )
        {
          g_gameMode = 7;
          g_gameMode2 = 329811;
        }
        else
        {
          minimap_flag_on2(8, 0);
          flag_on(935);
          g_gameMode = 4;
          g_gameMode2 = 42;
        }
        kill_task(P(t));
      }
      break;
    case 0x161:
      v16 = mem<u8>(a1 + 24);
      if ( v16 == 2 )
      {
        g_plMode = 3;
        g_plStep = 0;
        g_plTargetX = 1000.0f;
        g_plTargetZ = -15000.0f;
        mem<u8>(a1 + 24) = v16 + 1;
        a1 = 0;
      }
      else if ( v16 >= 2 )
      {
        if ( v16 < 4 && g_plMode != 3 )
          goto LABEL_323;
      }
      else
      {
        if ( !v16 )
        {
          if ( !check_flag(934) || check_flag(935) )
            goto LABEL_398;
          goto LABEL_94;
        }
        if ( v16 >= 0 )
        {
          a1 = mem<u32>(a1 + 16);
          if ( a1 == (u32)1 )
          {
            t->child_done = 0;
            t->at<u32>(32) = 0;
            t->at<u8>(25) = -1;
            ++t->at<u8>(24);
          }
          else if ( (s32)a1 >= 100 )
          {
            goto LABEL_382;
          }
        }
      }
      break;
    case 0x163:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v9 = mem<u32>(a1 + 16);
        if ( v9 == 1 )
        {
          mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
          g_gameMode = 8;
          g_gameMode2 = 268435518;
          mem<u32>(mem<u32>(mem<u32>(a1 + 12) + 12) + 16) = 1;
          kill_task(P(a1));
        }
        else if ( v9 >= 100 )
        {
          goto LABEL_407;
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        g_plAnim = 8;
        g_plMode = 7;
        g_plStep = 0;
        flag_on(920);
        v19 = name2id("kaiwa05");
        make_kaiwawin(v19, 11, P(t));
        ++t->at<u8>(24);
      }
      break;
    case 0x164:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v9 = mem<u32>(a1 + 16);
        if ( v9 == 1 )
        {
          mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
          g_gameMode = 8;
          g_gameMode2 = 268435519;
          mem<u32>(mem<u32>(mem<u32>(a1 + 12) + 12) + 16) = 1;
          kill_task(P(a1));
        }
        else if ( v9 >= 100 )
        {
          goto LABEL_407;
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        g_plAnim = 8;
        g_plMode = 7;
        g_plStep = 0;
        flag_on(921);
        v20 = name2id("kaiwa05");
        make_kaiwawin(v20, 12, P(t));
        ++t->at<u8>(24);
      }
      break;
    case 0x165:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v9 = mem<u32>(a1 + 16);
        if ( v9 == 1 )
        {
          mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
          g_gameMode = 8;
          g_gameMode2 = 268435520;
          mem<u32>(mem<u32>(mem<u32>(a1 + 12) + 12) + 16) = 1;
          kill_task(P(a1));
        }
        else if ( v9 >= 100 )
        {
          goto LABEL_407;
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        g_plAnim = 8;
        g_plMode = 7;
        g_plStep = 0;
        flag_on(922);
        v21 = name2id("kaiwa05");
        make_kaiwawin(v21, 13, P(t));
        ++t->at<u8>(24);
      }
      break;
    case 0x166:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v9 = mem<u32>(a1 + 16);
        if ( v9 == 1 )
        {
          mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
          g_gameMode = 8;
          g_gameMode2 = 268435521;
          mem<u32>(mem<u32>(mem<u32>(a1 + 12) + 12) + 16) = 1;
          kill_task(P(a1));
        }
        else if ( v9 >= 100 )
        {
          goto LABEL_407;
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        g_plAnim = 8;
        g_plMode = 7;
        g_plStep = 0;
        flag_on(923);
        v22 = name2id("kaiwa05");
        make_kaiwawin(v22, 14, P(t));
        ++t->at<u8>(24);
      }
      break;
    case 0x167:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v9 = mem<u32>(a1 + 16);
        if ( v9 == 1 )
        {
          mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
          g_gameMode = 8;
          g_gameMode2 = 268435522;
          mem<u32>(mem<u32>(mem<u32>(a1 + 12) + 12) + 16) = 1;
          kill_task(P(a1));
        }
        else if ( v9 >= 100 )
        {
          goto LABEL_407;
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        g_plAnim = 8;
        g_plMode = 7;
        g_plStep = 0;
        flag_on(924);
        v23 = name2id("kaiwa05");
        make_kaiwawin(v23, 15, P(t));
        ++t->at<u8>(24);
      }
      break;
    case 0x168:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v9 = mem<u32>(a1 + 16);
        if ( v9 == 1 )
        {
          mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
          g_gameMode = 8;
          g_gameMode2 = 268435523;
          mem<u32>(mem<u32>(mem<u32>(a1 + 12) + 12) + 16) = 1;
          kill_task(P(a1));
        }
        else if ( v9 >= 100 )
        {
          goto LABEL_407;
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        g_plAnim = 8;
        g_plMode = 7;
        g_plStep = 0;
        flag_on(925);
        v24 = name2id("kaiwa05");
        make_kaiwawin(v24, 16, P(t));
        ++t->at<u8>(24);
      }
      break;
    case 0x169:
      if ( !mem<u8>(a1 + 24) )
      {
        a1 = (u32)check_flag(941);
        if ( a1 == (u32)1 )
        {
          flag_off(941);
          t->child_done = 0;
          kill_task(P(t));
        }
      }
      break;
    case 0x16A:
      if ( !mem<u8>(a1 + 24) )
      {
        a1 = (u32)check_flag(942);
        if ( a1 == (u32)1 )
        {
          flag_off(942);
          t->child_done = 0;
          kill_task(P(t));
        }
      }
      break;
    case 0x16B:
      if ( !mem<u8>(a1 + 24) )
      {
        g_gameMode2 = rds16(ptr<u8>(rd32(rd32(gc<u8>(0x802BDD08) + 4 * (32 * g_stage + g_area)) + 16)))
                       | (g_stage << 16)
                       | (g_area << 8);
        g_gameMode = 8;
        mem<u32>(mem<u32>(mem<u32>(a1 + 12) + 12) + 16) = 1;
        mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
        kill_task(P(a1));
        ++t->at<u8>(24);
      }
      break;
    case 0x16C:
      if ( !mem<u8>(a1 + 24) )
      {
        a1 = (u32)check_flag(934);
        if ( a1 == (u32)1 )
        {
          if ( check_flag(943) )
            flag_off(943);
          else
            flag_on(943);
          goto LABEL_158;
        }
      }
      break;
    case 0x16D:
    case 0x176:
    case 0x177:
    case 0x178:
      // the camera records (six floats each) of the big-endian table at 0x802736A8
      switch ( t->at<s16>(40) )
      {
        case 365:
          for ( s32 k = 0; k < 6; ++k )
            cam_[k] = rdf32(gc<u8>(0x802736A8) + 4 * k);
          break;
        case 374:
          for ( s32 k = 0; k < 6; ++k )
            cam_[k] = rdf32(gc<u8>(0x802736C0) + 4 * k);
          break;
        case 375:
          for ( s32 k = 0; k < 6; ++k )
            cam_[k] = rdf32(gc<u8>(0x802736D8) + 4 * k);
          break;
        case 376:
          for ( s32 k = 0; k < 6; ++k )
            cam_[k] = rdf32(gc<u8>(0x802736F0) + 4 * k);
          break;
      }
      v1 = cam_;
      a1 = (u32)t->at<u8>(24);
      if ( (s8)a1 == 2 )
      {
        if ( t->child_done == 1 )
        {
          t->at<u8>(24) = (u8)a1 + 1;
          eventeye_on(0, *v1, v1[1], v1[2], v1[3], v1[4], v1[5], 54);
        }
      }
      else if ( (s8)a1 >= 2 )
      {
        if ( (s8)a1 == 4 )
        {
          mem<u32>(t->at<u32>(12) + 16) = 1;
          kill_task(P(t));
        }
        else if ( (s8)a1 < 4 )
        {
          eventeye_on(0, *v1, v1[1], v1[2], v1[3], v1[4], v1[5], 54);
          a1 = t->at<u32>(32);
          t->at<u32>(32) = a1 + 1;
          v32 = t->at<u32>(32);
          if ( v32 == 60 )
          {
            Se_On(0, 193, 0);
            if ( check_flag(941) )
            {
              a1 = (u32)check_flag(941);
              if ( a1 )
                flag_off(941);
            }
            else
            {
              flag_on(941);
            }
          }
          else if ( v32 >= 150 )
          {
            ++t->at<u8>(24);
          }
        }
      }
      else
      {
        if ( !(u8)a1 )
          goto LABEL_177;
        if ( (s8)a1 >= 0 )
        {
          a1 = (u32)(gc<u8>(0x803E0000));
          if ( g_plMode != 6 )
          {
            t->child_done = 0;
            v31 = name2id("kaiwa05");
            make_kaiwawin(v31, 17, P(t));
            ++t->at<u8>(24);
          }
        }
      }
      break;
    case 0x16E:
    case 0x179:
    case 0x17A:
    case 0x17B:
    case 0x17C:
      // the camera records (six floats each) of the big-endian table at 0x80273708
      switch ( t->at<s16>(40) )
      {
        case 366:
          for ( s32 k = 0; k < 6; ++k )
            cam_[k] = rdf32(gc<u8>(0x80273708) + 4 * k);
          break;
        case 377:
          for ( s32 k = 0; k < 6; ++k )
            cam_[k] = rdf32(gc<u8>(0x80273720) + 4 * k);
          break;
        case 378:
          for ( s32 k = 0; k < 6; ++k )
            cam_[k] = rdf32(gc<u8>(0x80273738) + 4 * k);
          break;
        case 379:
          for ( s32 k = 0; k < 6; ++k )
            cam_[k] = rdf32(gc<u8>(0x80273750) + 4 * k);
          break;
        case 380:
          for ( s32 k = 0; k < 6; ++k )
            cam_[k] = rdf32(gc<u8>(0x80273768) + 4 * k);
          break;
      }
      v1 = cam_;
      a1 = (u32)t->at<u8>(24);
      if ( (s8)a1 == 2 )
      {
        if ( t->child_done == 1 )
        {
          t->at<u8>(24) = (u8)a1 + 1;
          eventeye_on(0, *v1, v1[1], v1[2], v1[3], v1[4], v1[5], 54);
        }
      }
      else if ( (s8)a1 >= 2 )
      {
        if ( (s8)a1 == 4 )
        {
          mem<u32>(t->at<u32>(12) + 16) = 1;
          kill_task(P(t));
        }
        else if ( (s8)a1 < 4 )
        {
          eventeye_on(0, *v1, v1[1], v1[2], v1[3], v1[4], v1[5], 54);
          a1 = t->at<u32>(32);
          t->at<u32>(32) = a1 + 1;
          v40 = t->at<u32>(32);
          if ( v40 == 60 )
          {
            Se_On(0, 193, 0);
            if ( check_flag(942) )
            {
              a1 = (u32)check_flag(942);
              if ( a1 )
                flag_off(942);
            }
            else
            {
              flag_on(942);
            }
          }
          else if ( v40 >= 150 )
          {
            ++t->at<u8>(24);
          }
        }
      }
      else if ( (u8)a1 )
      {
        if ( (s8)a1 >= 0 )
        {
          a1 = (u32)(gc<u8>(0x803E0000));
          if ( g_plMode != 6 )
          {
            t->child_done = 0;
            v39 = name2id("kaiwa05");
            make_kaiwawin(v39, 17, P(t));
            ++t->at<u8>(24);
          }
        }
      }
      else
      {
LABEL_177:
        g_plAnim = 7;
        g_plMode = 6;
        g_plStep = 0;
        t->at<u32>(32) = 0;
        ++t->at<u8>(24);
      }
      break;
    case 0x16F:
      if ( !mem<u8>(a1 + 24) )
        goto LABEL_376;
      break;
    case 0x170:
      if ( !mem<u8>(a1 + 24) )
      {
        if ( !check_flag(920) )
          flag_on(920);
        goto LABEL_398;
      }
      break;
    case 0x171:
      if ( !mem<u8>(a1 + 24) )
      {
        if ( !check_flag(921) )
          flag_on(921);
        goto LABEL_398;
      }
      break;
    case 0x172:
      if ( !mem<u8>(a1 + 24) )
      {
        if ( !check_flag(922) )
          flag_on(922);
        goto LABEL_398;
      }
      break;
    case 0x173:
      if ( !mem<u8>(a1 + 24) )
      {
        if ( !check_flag(923) )
          flag_on(923);
        goto LABEL_398;
      }
      break;
    case 0x174:
      if ( !mem<u8>(a1 + 24) )
      {
        if ( !check_flag(924) )
          flag_on(924);
        goto LABEL_398;
      }
      break;
    case 0x175:
      if ( !mem<u8>(a1 + 24) )
      {
        if ( !check_flag(925) )
          flag_on(925);
        goto LABEL_398;
      }
      break;
    case 0x17D:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v43 = mem<u32>(a1 + 16);
        if ( v43 == 1 )
        {
          mem<u8>(a1 + 25) = -1;
          mem<u8>(a1 + 26) = -1;
          g_gameMode = 4;
          g_gameMode2 = 40;
          mem<u32>(mem<u32>(mem<u32>(a1 + 12) + 12) + 16) = 1;
          mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
          kill_task(P(a1));
        }
        else if ( v43 >= 100 )
        {
          v44 = (s8)mem<u8>(a1 + 28);
          if ( v44 == 2 )
          {
            mem<u8>(a1 + 25) = 3;
            ++mem<u8>(a1 + 28);
          }
          else if ( v44 >= 2 )
          {
            if ( v44 < 4 )
            {
              mem<u8>(a1 + 25) = 1;
              ++mem<u8>(a1 + 28);
            }
          }
          else if ( v44 >= 1 )
          {
            mem<u8>(a1 + 25) = 7;
            ++mem<u8>(a1 + 28);
          }
LABEL_265:
          v45 = t->child_done - 100;
          t->child_done = 0;
          v46 = v45;
          v47 = name2id("kaiwa05");
          make_kaiwawin(v47, v46, P(t));
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        if ( check_flag(933) )
          goto LABEL_398;
        flag_on(933);
        g_plMode = 2;
        g_plStep = 0;
        t->child_done = 0;
        t->at<u8>(25) = 0;
        t->at<u8>(26) = 0xFF;
        v41 = name2id("f02");
        make_npc_face(0, v41, P((char*)&t->at<u8>(25)), P(t->at<u32>(20) + 1), P(t));
        t->at<u8>(28) = 1;
        v42 = name2id("kaiwa05");
        make_kaiwawin(v42, 26, P(t));
        ++t->at<u8>(24);
      }
      break;
    case 0x17E:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        a1 = (u32)check_fade();
        if ( !a1 )
        {
          g_gameMode = 4;
          g_gameMode2 = 41;
          a1 = mem<u32>(t->at<u32>(12) + 12);
          mem<u32>(a1 + 16) = 1;
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        if ( check_flag(934) )
        {
LABEL_158:
          t->child_done = 0;
          kill_task(P(t));
        }
        else
        {
          flag_on(934);
          set_fade_out();
          g_plMode = 4;
          g_plStep = 0;
          g_plTargetX = 0.0f;
          g_plTargetZ = 0.0f;
          ++t->at<u8>(24);
        }
      }
      break;
    case 0x17F:
      if ( !mem<u8>(a1 + 24) )
      {
        set_fade_color(0xFFu, 0xFFu, 0xFFu);
        g_gameMode = 7;
        g_gameMode2 = 329552;
        mem<u32>(t->at<u32>(12) + 16) = 1;
        kill_task(P(t));
      }
      break;
    case 0x180:
      if ( !mem<u8>(a1 + 24) )
      {
        set_fade_color(0xFFu, 0xFFu, 0xFFu);
        g_gameMode = 7;
        g_gameMode2 = 330834;
        mem<u32>(t->at<u32>(12) + 16) = 1;
        kill_task(P(t));
      }
      break;
    case 0x181:
      v48 = (s8)mem<u8>(a1 + 24);
      if ( v48 == 1 )
      {
        v9 = mem<u32>(a1 + 16);
        if ( v9 == 1 )
          goto LABEL_376;
        if ( v9 >= 100 )
          goto LABEL_407;
      }
      else if ( v48 >= 1 )
      {
        if ( v48 < 3 )
        {
          a1 = mem<u32>(a1 + 16);
          if ( a1 == (u32)1 )
          {
            t->child_done = 0;
            v51 = name2id("kaiwa05");
            make_kaiwawin(v51, 38, P(t));
            t->at<u8>(24) = 1;
            a1 = (u32)item_add(196620);
          }
          else if ( (s32)a1 >= 100 )
          {
            goto LABEL_382;
          }
        }
      }
      else if ( v48 >= 0 )
      {
        mem<u32>(a1 + 16) = 0;
        if ( check_flag(929) )
          goto LABEL_284;
        flag_on(929);
        v50 = name2id("kaiwa05");
        make_kaiwawin(v50, 37, P(t));
        t->at<u8>(24) = 2;
      }
      break;
    case 0x182:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v53 = mem<u32>(a1 + 16);
        if ( v53 == 1 )
          goto LABEL_323;
        if ( v53 >= 100 )
          goto LABEL_300;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        if ( check_flag(938) )
          goto LABEL_398;
        g_plMode = 2;
        g_plStep = 0;
        flag_on(938);
        set_string_dic(0, 0, 6);
        v52 = name2id("common");
        make_kaiwawin(v52, 100, P(t));
        t->at<u8>(24) = 1;
      }
      break;
    case 0x183:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v9 = mem<u32>(a1 + 16);
        if ( v9 == 1 )
          goto LABEL_405;
        if ( v9 >= 100 )
          goto LABEL_407;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        if ( check_flag(939) )
          goto LABEL_398;
LABEL_94:
        g_plMode = 2;
        g_plStep = 0;
        t->child_done = 0;
        v17 = name2id("kaiwa05");
        make_kaiwawin(v17, 62, P(t));
        t->at<u8>(25) = 34;
        v18 = name2id("f01");
        make_npc_face(0, v18, P((char*)&t->at<u8>(25)), P(t->at<u32>(20) + 1), P(t));
        ++t->at<u8>(24);
      }
      break;
    case 0x184:
      v56 = (s8)mem<u8>(a1 + 24);
      if ( v56 == 1 )
      {
        a1 = mem<u32>(a1 + 16);
        if ( a1 == (u32)1 )
        {
          g_plMode = 0;
          g_plStep = 0;
          item_add(262176);
          flag_on(1225);
          set_metto(2);
          mem<u32>(t->at<u32>(12) + 16) = 1;
          kill_task(P(t));
        }
        else if ( (s32)a1 >= 100 )
        {
          goto LABEL_339;
        }
      }
      else if ( v56 >= 1 )
      {
        if ( v56 < 3 )
        {
          v53 = mem<u32>(a1 + 16);
          if ( v53 == 1 )
          {
LABEL_323:
            g_plMode = 0;
            g_plStep = 0;
            mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
            kill_task(P(a1));
          }
          else if ( v53 >= 100 )
          {
LABEL_300:
            mem<u32>(a1 + 16) = 0;
            v54 = v53 - 100;
            v55 = name2id("common");
            make_kaiwawin(v55, v54, P(t));
          }
        }
      }
      else if ( v56 >= 0 )
      {
        mem<u32>(a1 + 16) = 0;
        set_string_dic(0, 12, 242);
        set_string_dic(1, 2, 32);
        if ( check_flag(1946) )
        {
          flag_off(1946);
          v58 = name2id("common");
          make_kaiwawin(v58, 106, P(t));
          ++t->at<u8>(24);
        }
        else
        {
          v57 = name2id("common");
          make_kaiwawin(v57, 105, P(t));
          t->at<u8>(24) = 2;
        }
      }
      break;
    case 0x185:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        a1 = mem<u32>(a1 + 16);
        if ( a1 == (u32)1 )
        {
          g_plMode = 0;
          g_plStep = 0;
          flag_on(1226);
          set_metto(3);
          mem<u32>(t->at<u32>(12) + 16) = 1;
          kill_task(P(t));
        }
        else if ( (s32)a1 >= 100 )
        {
          goto LABEL_339;
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        set_string_dic(0, 12, 243);
        v59 = name2id("common");
        make_kaiwawin(v59, 104, P(t));
        ++t->at<u8>(24);
      }
      break;
    case 0x186:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        a1 = mem<u32>(a1 + 16);
        if ( a1 == (u32)1 )
        {
          g_plMode = 0;
          g_plStep = 0;
          flag_on(1234);
          set_metto(11);
          mem<u32>(t->at<u32>(12) + 16) = 1;
          kill_task(P(t));
        }
        else if ( (s32)a1 >= 100 )
        {
LABEL_339:
          t->child_done = 0;
          v61 = (u16)a1 - 100;
          v62 = name2id("common");
          make_kaiwawin(v62, v61, P(t));
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        set_string_dic(0, 12, 251);
        v60 = name2id("common");
        make_kaiwawin(v60, 104, P(t));
        ++t->at<u8>(24);
      }
      break;
    case 0x187:
      v63 = mem<u8>(a1 + 24);
      if ( v63 == 3 )
      {
        a1 = (u32)g_frameCount;
        if ( g_areaTimer == 240 )
          t->at<u8>(24) = v63 + 1;
      }
      else if ( v63 >= 3 )
      {
        if ( v63 == 5 )
        {
          v9 = mem<u32>(a1 + 16);
          if ( v9 == 1 )
            goto LABEL_405;
          if ( v9 >= 100 )
            goto LABEL_407;
        }
        else if ( v63 < 5 )
        {
          a1 = (u32)g_frameCount;
          if ( g_areaTimer < 40 )
          {
            t->child_done = 0;
            v68 = name2id("kaiwa05");
            make_kaiwawin(v68, 10, P(t));
            t->at<u8>(25) = 0;
            v69 = name2id("f04");
            make_npc_face(0, v69, P((char*)&t->at<u8>(25)), P(t->at<u32>(20) + 1), P(t));
            ++t->at<u8>(24);
          }
        }
      }
      else if ( v63 == 1 )
      {
        a1 = (u32)(gc<u8>(0x803E0000));
        if ( g_plMode == 2 )
        {
          t->child_done = 0;
          v64 = name2id("kaiwa05");
          make_kaiwawin(v64, 8, P(t));
          t->at<u8>(25) = 0;
          v65 = name2id("f04");
          make_npc_face(0, v65, P((char*)&t->at<u8>(25)), P(t->at<u32>(20) + 1), P(t));
          ++t->at<u8>(24);
        }
      }
      else if ( v63 >= 1 )
      {
        a1 = mem<u32>(a1 + 16);
        if ( a1 == (u32)1 )
        {
          t->at<u8>(25) = -1;
          ++t->at<u8>(24);
        }
        else if ( (s32)a1 >= 100 )
        {
          v66 = (s16)((u16)a1 - 100);
          t->child_done = 0;
          if ( v66 == 9 )
            t->at<u8>(25) = 6;
          v67 = name2id("kaiwa05");
          make_kaiwawin(v67, v66, P(t));
        }
      }
      else if ( v63 >= 0 )
      {
        if ( check_flag(927) )
          goto LABEL_398;
        flag_on(927);
        g_plTargetX = 16000.0f;
        g_plTargetZ = -10000.0f;
        g_plMode = 3;
        g_plStep = 0;
        ++t->at<u8>(24);
      }
      break;
    case 0x188:
      v70 = (s8)mem<u8>(a1 + 24);
      if ( v70 == 1 )
      {
        v9 = mem<u32>(a1 + 16);
        if ( v9 == 1 )
        {
LABEL_376:
          mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
          kill_task(P(a1));
        }
        else if ( v9 >= 100 )
        {
          goto LABEL_407;
        }
      }
      else if ( v70 >= 1 )
      {
        if ( v70 < 3 )
        {
          a1 = mem<u32>(a1 + 16);
          if ( a1 == (u32)1 )
          {
            t->child_done = 0;
            v72 = name2id("kaiwa05");
            make_kaiwawin(v72, 39, P(t));
            t->at<u8>(24) = 1;
            a1 = (u32)item_add(131113);
          }
          else if ( (s32)a1 >= 100 )
          {
LABEL_382:
            t->child_done = 0;
            v73 = (u16)a1 - 100;
            v74 = name2id("kaiwa05");
            make_kaiwawin(v74, v73, P(t));
          }
        }
      }
      else if ( v70 >= 0 )
      {
        mem<u32>(a1 + 16) = 0;
        if ( check_flag(930) )
        {
LABEL_284:
          v49 = name2id("kaiwa05");
          make_kaiwawin(v49, 36, P(t));
          ++t->at<u8>(24);
        }
        else
        {
          flag_on(930);
          v71 = name2id("kaiwa05");
          make_kaiwawin(v71, 37, P(t));
          t->at<u8>(24) = 2;
        }
      }
      break;
    case 0x189:
    case 0x18A:
    case 0x18B:
      last_door_flg_on();
      for ( i = 944; i < 951; ++i )
        flag_off(i);
      v76 = t->at<s16>(40);
      if ( v76 == 394 )
      {
        g_gameMode2 = 328002;
      }
      else if ( v76 >= 394 )
      {
        if ( v76 < 396 )
          g_gameMode2 = 328517;
      }
      else if ( v76 >= 393 )
      {
        g_gameMode2 = 328259;
      }
      g_gameMode = 7;
      mem<u32>(t->at<u32>(12) + 16) = 1;
      kill_task(P(t));
      break;
    case 0x18C:
      for ( j = 944; j < 951; ++j )
        flag_off(j);
      goto LABEL_398;
    case 0x18D:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v9 = mem<u32>(a1 + 16);
        if ( v9 == 1 )
        {
LABEL_405:
          mem<u8>(a1 + 25) = -1;
          g_plMode = 0;
          g_plStep = 0;
          mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
          kill_task(P(a1));
        }
        else if ( v9 >= 100 )
        {
LABEL_407:
          mem<u32>(a1 + 16) = 0;
          v79 = v9 - 100;
          v80 = name2id("kaiwa05");
          make_kaiwawin(v80, v79, P(t));
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        if ( check_flag(936) )
        {
LABEL_398:
          mem<u32>(t->at<u32>(12) + 16) = 1;
          kill_task(P(t));
        }
        else
        {
          g_plMode = 2;
          g_plStep = 0;
          t->child_done = 0;
          v78 = name2id("kaiwa05");
          make_kaiwawin(v78, 61, P(t));
          ++t->at<u8>(24);
        }
      }
      break;
    default:
      return;
  }
  return;
}
