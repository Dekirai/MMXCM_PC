// script01.o: stage 1 event scripts.
#include "game/field.h"
#include "game/gimmick.h"
#include "game/mdlware.h"
#include "game/memory.h"
#include "game/script.h"
#include "game/sound.h"
#include "game/subsystems.h"

// 80073E98 script01__FP7task_st
void script01(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    u64 v5 = 0;
    u64 v6 = 0;
    u64 v7 = 0;
    u64 v8 = 0;
    u64 v9 = 0;
    u64 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    u64 v14 = 0;
    u64 v15 = 0;
    u64 v16 = 0;
    u64 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    u64 v21 = 0;
    u64 v22 = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    s16 v25 = 0;
    u64 v26 = 0;
    s32 v27 = 0;
    u64 v28 = 0;
    u64 v29 = 0;
    u64 v30 = 0;
    s32 v31 = 0;
    s32 v32 = 0;
    s32 v33 = 0;
    s16 v34 = 0;
    u64 v35 = 0;
    u64 v36 = 0;
    s32 v37 = 0;
    u64 v38 = 0;
    s32 v39 = 0;
    s32 v40 = 0;
    u64 v41 = 0;
    u64 v42 = 0;
    u64 v43 = 0;
    u64 v44 = 0;
    s32 v45 = 0;
    u64 v46 = 0;
    u64 v47 = 0;
    s32 v48 = 0;
    u64 v49 = 0;
    u64 v50 = 0;
    s32 v51 = 0;
    u64 v52 = 0;
    u64 v53 = 0;
    s32 v54 = 0;
    s32 v55 = 0;
    s16 v56 = 0;
    u64 v57 = 0;
    u64 v58 = 0;
    u64 v59 = 0;
    u64 v60 = 0;
    u64 v61 = 0;
    s32 v62 = 0;
    s8 v63 = 0;
    u64 v64 = 0;
    u64 v65 = 0;
    s32 v66 = 0;
    s32 v67 = 0;
    s16 v68 = 0;
    u64 v69 = 0;
    u64 v70 = 0;
    u64 v71 = 0;
    s32 v72 = 0;
    s32 v73 = 0;
    u64 v74 = 0;
    s32 v75 = 0;
    s32 v76 = 0;
    s32 v77 = 0;
    s32 v78 = 0;
    u64 v79 = 0;
    u64 v80 = 0;
    u64 v81 = 0;
    u64 v82 = 0;
    u64 v83 = 0;
    u64 v84 = 0;
    s32 v85 = 0;
    s32 v86 = 0;
    u64 v87 = 0;
    s32 v88 = 0;
    u64 v89 = 0;
    u64 v90 = 0;
    s16 v91 = 0;
    u64 v92 = 0;
    s32 v93 = 0;
    u64 v94 = 0;
    u64 v95 = 0;
    s32 v96 = 0;
    u64 v97 = 0;
    s32 v98 = 0;
    u64 v99 = 0;
    s32 v100 = 0;
    u64 v101 = 0;
    s16 v102 = 0;
    u64 v103 = 0;
    u64 v104 = 0;
    s16 v105 = 0;
    u64 v106 = 0;
    s32 v107 = 0;
    u64 v108 = 0;
    s32 v109 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = mem<s16>(a1 + 40);
  switch ( mem<u16>(a1 + 40) )
  {
    case 1:
      if ( !mem<u8>(a1 + 24) )
        goto LABEL_464;
      return;
    case 2:
    case 3:
    case 4:
    case 5:
      v3 = (s8)mem<u8>(a1 + 24);
      if ( v3 == 2 )
      {
        a1 = mem<u32>(a1 + 32);
        t->at<u32>(32) = a1 + 1;
        if ( (s32)(a1 + 1) > 60 )
        {
          t->at<u32>(32) = 0;
          t->child_done = 0;
          v9 = name2id("kaiwa01");
          make_kaiwawin(v9, 3, t);
          t->at<u8>(25) = -94;
          v10 = name2id("f01");
          make_npc_face(0, v10, (s8*)&t->at<u8>(25), P(t->at<u32>(20) + 1), t);
          ++t->at<u8>(24);
        }
      }
      else if ( v3 >= 2 )
      {
        if ( v3 < 4 )
        {
          v11 = mem<u32>(a1 + 16);
          if ( v11 == 1 )
          {
            flag_on(14);
            t->at<u8>(25) = -1;
            g_plMode = 0;
            g_plStep = 0;
            g_plCollide = 1;
            g_plBlend = 17;
            mem<u32>(t->at<u32>(12) + 16) = 1;
            return kill_task(t);
          }
          else if ( v11 >= 100 )
          {
            v12 = (s8)mem<u8>(a1 + 28);
            if ( v12 == 2 )
            {
              mem<u8>(a1 + 25) = -117;
            }
            else if ( v12 >= 2 )
            {
              if ( v12 < 4 )
                mem<u8>(a1 + 25) = -94;
            }
            else if ( mem<u8>(a1 + 28) )
            {
              if ( v12 >= 0 )
                mem<u8>(a1 + 25) = -94;
            }
            else
            {
              mem<u8>(a1 + 25) = 1;
            }
            goto LABEL_121;
          }
        }
      }
      else if ( mem<u8>(a1 + 24) )
      {
        if ( v3 >= 0 )
        {
          a1 = mem<u32>(a1 + 16);
          if ( a1 == (u32)1 )
          {
            if ( check_flag(31) != 1
              || check_flag(32) != 1
              || check_flag(33) != 1
              || check_flag(34) != 1
              || check_flag(19) )
            {
              goto LABEL_225;
            }
            flag_on(19);
            g_plMode = 2;
            g_plStep = 0;
            t->child_done = 0;
            Se_On(0, 332, 0);
            t->at<u32>(32) = 0;
            t->at<u8>(28) = 0;
            t->at<u8>(25) = 0;
            t->at<u8>(26) = 0;
            ++t->at<u8>(24);
          }
          else if ( (s32)a1 >= 100 )
          {
            goto LABEL_410;
          }
        }
      }
      else
      {
        mem<u32>(a1 + 16) = 0;
        a1 = (u32)mem<u8>(a1 + 24);
        t->at<u8>(24) = (u8)a1 + 1;
        v4 = t->at<s16>(40);
        if ( v4 == 4 )
        {
          flag_on(33);
          v7 = name2id("kaiwa01");
          return make_kaiwawin(v7, 16, t);
        }
        else if ( v4 >= 4 )
        {
          if ( v4 < 6 )
          {
            flag_on(34);
            v8 = name2id("kaiwa01");
            return make_kaiwawin(v8, 17, t);
          }
        }
        else if ( v4 == 2 )
        {
          flag_on(31);
          v5 = name2id("kaiwa01");
          return make_kaiwawin(v5, 14, t);
        }
        else if ( v4 >= 2 )
        {
          flag_on(32);
          v6 = name2id("kaiwa01");
          return make_kaiwawin(v6, 15, t);
        }
      }
      return;
    case 6:
    case 7:
      v13 = (s8)mem<u8>(a1 + 24);
      if ( v13 == 2 )
      {
        a1 = mem<u32>(a1 + 32);
        t->at<u32>(32) = a1 + 1;
        if ( (s32)(a1 + 1) > 60 )
        {
          t->at<u32>(32) = 0;
          t->child_done = 0;
          v16 = name2id("kaiwa01");
          make_kaiwawin(v16, 4, t);
          t->at<u8>(25) = -94;
          v17 = name2id("f01");
          make_npc_face(0, v17, (s8*)&t->at<u8>(25), P(t->at<u32>(20) + 1), t);
          ++t->at<u8>(24);
        }
      }
      else if ( v13 >= 2 )
      {
        if ( v13 < 4 )
        {
          v18 = mem<u32>(a1 + 16);
          if ( v18 == 1 )
          {
LABEL_73:
            flag_on(13);
            t->at<u8>(25) = -1;
            g_plMode = 0;
            g_plStep = 0;
            g_plCollide = 1;
            g_plBlend = 17;
            mem<u32>(t->at<u32>(12) + 16) = 1;
            return kill_task(t);
          }
          else if ( v18 >= 100 )
          {
            v19 = (s8)mem<u8>(a1 + 28);
            if ( v19 == 2 )
            {
              mem<u8>(a1 + 25) = -117;
            }
            else if ( v19 >= 2 )
            {
              if ( v19 < 4 )
                mem<u8>(a1 + 25) = -94;
            }
            else if ( mem<u8>(a1 + 28) )
            {
              if ( v19 >= 0 )
                mem<u8>(a1 + 25) = -94;
            }
            else
            {
              mem<u8>(a1 + 25) = 1;
            }
LABEL_121:
            ++mem<u8>(a1 + 28);
            v33 = mem<u32>(a1 + 16) - 100;
            mem<u32>(a1 + 16) = 0;
            v34 = v33;
            v35 = name2id("kaiwa01");
            return make_kaiwawin(v35, v34, t);
          }
        }
      }
      else if ( mem<u8>(a1 + 24) )
      {
        if ( v13 >= 0 )
        {
          a1 = mem<u32>(a1 + 16);
          if ( a1 == (u32)1 )
          {
            if ( check_flag(35) != 1 || check_flag(36) != 1 || check_flag(21) )
              goto LABEL_225;
            flag_on(21);
            t->child_done = 0;
            Se_On(0, 332, 0);
            t->at<u32>(32) = 0;
            ++t->at<u8>(24);
          }
          else if ( (s32)a1 >= 100 )
          {
            goto LABEL_410;
          }
        }
      }
      else
      {
        if ( v2 == 7 )
        {
          mem<u32>(a1 + 16) = 0;
          flag_on(35);
          v15 = name2id("kaiwa01");
          make_kaiwawin(v15, 18, t);
        }
        else if ( v2 == 6 )
        {
          mem<u32>(a1 + 16) = 0;
          flag_on(36);
          v14 = name2id("kaiwa01");
          make_kaiwawin(v14, 19, t);
        }
        if ( check_flag(35) == 1 && check_flag(36) == 1 )
          flag_on(38);
        t->at<u8>(28) = 0;
        t->at<u8>(25) = 0;
        t->at<u8>(26) = 0;
        ++t->at<u8>(24);
      }
      return;
    case 8:
      v20 = mem<u8>(a1 + 24);
      switch ( v20 )
      {
        case 0u:
          mem<u32>(a1 + 16) = 0;
          mem<u8>(a1 + 28) = 0;
          mem<u8>(a1 + 29) = 0;
          mem<u8>(a1 + 26) = 0;
          mem<u32>(a1 + 36) = 0;
          if ( check_flag(25) )
          {
            ++t->at<u8>(24);
            v22 = name2id("kaiwa01");
            make_kaiwawin(v22, 28, t);
          }
          else
          {
            ++t->at<u8>(24);
            v21 = name2id("kaiwa01");
            make_kaiwawin(v21, 20, t);
          }
          break;
        case 1u:
          v23 = mem<u32>(a1 + 16);
          if ( v23 == 1 )
          {
            mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
            a1 = (u32)mem<u8>(a1 + 24);
            t->at<u8>(24) = (u8)a1 + 1;
          }
          else if ( v23 >= 100 )
          {
            mem<u8>(a1 + 24) = v20 + 1;
            v24 = mem<u32>(a1 + 16) - 100;
            mem<u32>(a1 + 16) = 0;
            v25 = v24;
            v26 = name2id("kaiwa01");
            make_kaiwawin(v26, v25, t);
          }
          break;
        case 2u:
          v27 = mem<u32>(a1 + 16);
          if ( v27 == 1 )
            goto LABEL_464;
          if ( v27 != 2 )
          {
            if ( v27 == 3 )
              goto LABEL_464;
            if ( v27 >= 100 )
              goto LABEL_98;
          }
          break;
        case 3u:
          if ( g_plMode == 6 )
          {
            a1 = mem<u32>(a1 + 16);
            if ( (s32)a1 >= 100 )
              goto LABEL_410;
          }
          else
          {
            flag_on(25);
            v28 = name2id("kaiwa01");
            make_kaiwawin(v28, P(t->at<u32>(36)), t);
            t->child_done = 0;
            ++t->at<u8>(24);
          }
          break;
        case 4u:
          a1 = mem<u32>(a1 + 16);
          if ( a1 == (u32)1 )
            goto LABEL_104;
          if ( (s32)a1 >= 100 )
            goto LABEL_410;
          break;
        case 5u:
          a1 = mem<u32>(a1 + 32);
          t->at<u32>(32) = a1 + 1;
          if ( (s32)(a1 + 1) > 60 )
          {
            t->at<u32>(32) = 0;
            t->at<u8>(28) = 0;
            t->child_done = 0;
            v29 = name2id("kaiwa01");
            make_kaiwawin(v29, 1, t);
            t->at<u8>(25) = -94;
            v30 = name2id("f01");
            make_npc_face(0, v30, (s8*)&t->at<u8>(25), P(t->at<u32>(20) + 1), t);
            ++t->at<u8>(24);
          }
          break;
        case 6u:
          v31 = mem<u32>(a1 + 16);
          if ( v31 == 1 )
            goto LABEL_73;
          if ( v31 >= 100 )
          {
            v32 = (s8)mem<u8>(a1 + 28);
            if ( v32 == 2 )
            {
              mem<u8>(a1 + 25) = -117;
            }
            else if ( v32 >= 2 )
            {
              if ( v32 < 4 )
                mem<u8>(a1 + 25) = -94;
            }
            else if ( mem<u8>(a1 + 28) )
            {
              if ( v32 >= 0 )
                mem<u8>(a1 + 25) = -94;
            }
            else
            {
              mem<u8>(a1 + 25) = 1;
            }
            goto LABEL_121;
          }
          break;
        default:
          return;
      }
      return;
    case 9:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v37 = mem<u32>(a1 + 16);
        if ( v37 == 1 )
          goto LABEL_464;
        if ( v37 >= 100 )
          goto LABEL_462;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        v36 = name2id("kaiwa01");
        make_kaiwawin(v36, 23, t);
        ++t->at<u8>(24);
      }
      return;
    case 0xA:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v37 = mem<u32>(a1 + 16);
        if ( v37 == 1 )
        {
          g_plMode = 0;
          g_plStep = 0;
          mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
          mem<u32>(a1 + 16) = 0;
          return kill_task(P(a1));
        }
        else if ( v37 >= 100 )
        {
          goto LABEL_462;
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        g_plMode = 2;
        g_plStep = 0;
        mem<u32>(a1 + 16) = 0;
        v38 = name2id("kaiwa01");
        make_kaiwawin(v38, 29, t);
        ++t->at<u8>(24);
      }
      return;
    case 0xB:
      v39 = (s8)mem<u8>(a1 + 24);
      if ( v39 == 1 )
      {
        v40 = mem<u32>(a1 + 32) + 1;
        mem<u32>(a1 + 32) = v40;
        if ( v40 > 60 )
        {
          mem<u32>(a1 + 32) = 0;
          mem<u8>(a1 + 28) = 0;
          mem<u32>(a1 + 16) = 0;
          v41 = name2id("kaiwa01");
          make_kaiwawin(v41, 100, t);
          t->at<u8>(25) = -94;
          v42 = name2id("f01");
          make_npc_face(0, v42, (s8*)&t->at<u8>(25), P(t->at<u32>(20) + 1), t);
          ++t->at<u8>(24);
        }
      }
      else
      {
        if ( v39 < 1 )
        {
          if ( v39 >= 0 )
          {
            if ( check_flag(24) )
              goto LABEL_225;
            g_plMode = 2;
            g_plStep = 0;
            flag_on(24);
            Se_On(0, 332, 0);
            t->at<u32>(32) = 0;
            ++t->at<u8>(24);
          }
          return;
        }
        if ( v39 >= 3 )
          return;
      }
      a1 = t->child_done;
      if ( a1 == (u32)1 )
      {
        g_plMode = 0;
        g_plStep = 0;
        t->at<u8>(25) = -1;
        mem<u32>(t->at<u32>(12) + 16) = 1;
        return kill_task(t);
      }
      else if ( (s32)a1 >= 100 )
      {
        goto LABEL_410;
      }
      return;
    case 0xC:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v37 = mem<u32>(a1 + 16);
        if ( v37 == 1 )
          goto LABEL_186;
        if ( v37 >= 100 )
          goto LABEL_462;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        if ( check_flag(23) )
          goto LABEL_225;
        flag_off(16);
        flag_on(23);
        g_plMode = 2;
        g_plStep = 0;
        t->child_done = 0;
        v43 = name2id("kaiwa01");
        make_kaiwawin(v43, 11, t);
        t->at<u8>(25) = 34;
        v44 = name2id("f01");
        make_npc_face(0, v44, (s8*)&t->at<u8>(25), P(t->at<u32>(20) + 1), t);
        ++t->at<u8>(24);
      }
      return;
    case 0xD:
      v45 = (s8)mem<u8>(a1 + 24);
      if ( v45 == 1 )
      {
        a1 = mem<u32>(a1 + 32);
        t->at<u32>(32) = a1 + 1;
        if ( (s32)(a1 + 1) > 60 )
        {
          t->at<u32>(32) = 0;
          t->child_done = 0;
          v46 = name2id("kaiwa01");
          make_kaiwawin(v46, 0, t);
          t->at<u8>(25) = -94;
          v47 = name2id("f01");
          make_npc_face(0, v47, (s8*)&t->at<u8>(25), P(t->at<u32>(20) + 1), t);
          ++t->at<u8>(24);
        }
      }
      else if ( v45 >= 1 )
      {
        if ( v45 < 3 )
        {
          v37 = mem<u32>(a1 + 16);
          if ( v37 == 1 )
            goto LABEL_186;
          if ( v37 >= 100 )
            goto LABEL_462;
        }
      }
      else if ( v45 >= 0 )
      {
        if ( check_flag(17) )
          goto LABEL_225;
        flag_on(17);
        g_plMode = 2;
        g_plStep = 0;
        flag_on(6);
        Se_On(0, 332, 0);
        t->at<u32>(32) = 0;
        ++t->at<u8>(24);
      }
      return;
    case 0xE:
      v48 = (s8)mem<u8>(a1 + 24);
      if ( v48 == 1 )
      {
        a1 = mem<u32>(a1 + 32);
        t->at<u32>(32) = a1 + 1;
        if ( (s32)(a1 + 1) > 60 )
        {
          t->at<u32>(32) = 0;
          t->child_done = 0;
          v49 = name2id("kaiwa01");
          make_kaiwawin(v49, 2, t);
          t->at<u8>(25) = -94;
          v50 = name2id("f01");
          make_npc_face(0, v50, (s8*)&t->at<u8>(25), P(t->at<u32>(20) + 1), t);
          ++t->at<u8>(24);
        }
      }
      else if ( v48 >= 1 )
      {
        if ( v48 < 3 )
        {
          v37 = mem<u32>(a1 + 16);
          if ( v37 == 1 )
          {
LABEL_186:
            mem<u8>(a1 + 25) = -1;
            g_plMode = 0;
            g_plStep = 0;
            g_plCollide = 1;
            g_plBlend = 17;
            mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
            return kill_task(P(a1));
          }
          else if ( v37 >= 100 )
          {
            goto LABEL_462;
          }
        }
      }
      else if ( v48 >= 0 )
      {
        if ( check_flag(20) )
          goto LABEL_225;
        flag_on(20);
        g_plMode = 2;
        g_plStep = 0;
        Se_On(0, 332, 0);
        t->at<u32>(32) = 0;
        ++t->at<u8>(24);
      }
      return;
    case 0x10:
      v51 = (s8)mem<u8>(a1 + 24);
      if ( v51 == 3 )
      {
        eventeye_on(
                          0,
                          8000.0f,
                          -950.0f,
                          3030.0f,
                          5850.0f,
                          -1050.0f,
                          4900.0f,
                          54);
        v54 = t->child_done;
        if ( v54 == 1 )
        {
          mem<u32>(t->at<u32>(12) + 16) = 1;
          ++t->at<u8>(24);
        }
        else if ( v54 >= 100 )
        {
          t->at<u8>(25) = 2;
          v55 = t->child_done;
          t->child_done = 0;
          v56 = v55 - 100;
          t->at<u8>(25) = 34;
          v57 = name2id("kaiwa01");
          return make_kaiwawin(v57, v56, t);
        }
      }
      else if ( v51 >= 3 )
      {
        if ( v51 == 5 )
        {
          a1 = mem<u32>(a1 + 16);
          if ( a1 == (u32)1 )
          {
            g_gameMode = 4;
            g_gameMode2 = 2;
            a1 = mem<u32>(t->at<u32>(12) + 12);
            mem<u32>(a1 + 16) = 1;
          }
          else if ( (s32)a1 >= 100 )
          {
            goto LABEL_410;
          }
        }
        else if ( v51 < 5 )
        {
          eventeye_on(
            0,
            8000.0f,
            -950.0f,
            3030.0f,
            5850.0f,
            -1050.0f,
            4900.0f,
            54);
          a1 = t->child_done;
          if ( a1 == (u32)1 )
          {
            t->at<u8>(25) = -1;
            t->child_done = 0;
            set_string_dic(0, 0, 1);
            v58 = name2id("common");
            make_kaiwawin(v58, 100, t);
            ++t->at<u8>(24);
          }
          else if ( (s32)a1 >= 100 )
          {
            goto LABEL_410;
          }
        }
      }
      else if ( v51 == 1 )
      {
        eventeye_on(
          0,
          8000.0f,
          -950.0f,
          3030.0f,
          5850.0f,
          -1050.0f,
          4900.0f,
          54);
        a1 = t->at<u32>(32);
        t->at<u32>(32) = a1 + 1;
        if ( (s32)(a1 + 1) > 60 )
        {
          t->at<u32>(32) = 0;
          ++t->at<u8>(24);
        }
      }
      else if ( v51 >= 1 )
      {
        eventeye_on(
          0,
          8000.0f,
          -950.0f,
          3030.0f,
          5850.0f,
          -1050.0f,
          4900.0f,
          54);
        flag_off(16);
        t->child_done = 0;
        v52 = name2id("kaiwa01");
        make_kaiwawin(v52, 31, t);
        t->at<u8>(25) = 1;
        v53 = name2id("p00");
        make_npc_face(0, v53, (s8*)&t->at<u8>(25), P(t->at<u32>(20) + 1), t);
        ++t->at<u8>(24);
      }
      else if ( v51 >= 0 )
      {
        if ( check_flag(7) )
          goto LABEL_225;
        pl_add(1);
        eventeye_on(
          0,
          8000.0f,
          -950.0f,
          3030.0f,
          5850.0f,
          -1050.0f,
          4900.0f,
          54);
        flag_on(7);
        g_plMode = 2;
        g_plStep = 0;
        t->at<u32>(32) = 0;
        ++t->at<u8>(24);
      }
      return;
    case 0x11:
      if ( !mem<u8>(a1 + 24) )
      {
        last_door_flg_on();
        if ( check_flag(9) )
        {
          g_gameMode = 7;
          g_gameMode2 = 66372;
        }
        else
        {
          flag_on(9);
          g_gameMode = 4;
          g_gameMode2 = 1;
        }
        return kill_task(t);
      }
      return;
    case 0x12:
      if ( !mem<u8>(a1 + 24) )
      {
        if ( check_flag(11) )
        {
          last_door_flg_on();
          g_gameMode = 7;
          g_gameMode2 = 70218;
        }
        else
        {
          pl_del(1);
          flag_on(11);
          g_gameMode = 4;
          g_gameMode2 = 3;
        }
        goto LABEL_225;
      }
      return;
    case 0x13:
      switch ( mem<u8>(a1 + 24) )
      {
        case 0u:
          if ( check_flag(8) )
          {
            if ( check_flag(22) || check_flag(39) != 1 )
              goto LABEL_225;
            g_plMode = 2;
            flag_on(22);
            Se_On(0, 332, 0);
            t->at<u32>(32) = 0;
            ++t->at<u8>(24);
          }
          else
          {
            flag_on(6);
            mem<u32>(t->at<u32>(12) + 16) = 1;
            kill_task(t);
          }
          break;
        case 1u:
          a1 = mem<u32>(a1 + 32);
          t->at<u32>(32) = a1 + 1;
          if ( (s32)(a1 + 1) > 60 )
          {
            t->at<u32>(32) = 0;
            t->child_done = 0;
            v59 = name2id("kaiwa01");
            make_kaiwawin(v59, 10, t);
            t->at<u8>(25) = -94;
            v60 = name2id("f01");
            make_npc_face(0, v60, (s8*)&t->at<u8>(25), P(t->at<u32>(20) + 1), t);
            ++t->at<u8>(24);
          }
          break;
        case 2u:
          a1 = mem<u32>(a1 + 16);
          if ( a1 == (u32)1 )
          {
            t->child_done = 0;
            t->at<u8>(25) = -1;
            ++t->at<u8>(24);
            v61 = name2id("common");
            make_kaiwawin(v61, 95, t);
          }
          else if ( (s32)a1 >= 100 )
          {
            goto LABEL_410;
          }
          break;
        case 3u:
          if ( mem<u32>(a1 + 16) == 1 )
          {
            set_fade_out();
            ++t->at<u8>(24);
          }
          break;
        case 4u:
          a1 = (u32)check_fade();
          if ( !a1 )
            goto LABEL_264;
          break;
        case 5u:
          make_help(P(a1), 16, 1);
          ++t->at<u8>(24);
          break;
        case 6u:
          if ( mem<u32>(a1 + 16) == 2 )
            goto LABEL_264;
          break;
        case 7u:
          a1 = (u32)check_fade();
          if ( a1 )
          {
            g_plMode = 0;
            g_plStep = 0;
            mem<u32>(t->at<u32>(12) + 16) = 1;
            kill_task(t);
          }
          break;
        default:
          return;
      }
      return;
    case 0x14:
      v62 = (s8)mem<u8>(a1 + 24);
      if ( v62 == 2 )
      {
        eventeye_on(
          0,
          18000.0f,
          -2000.0f,
          -11000.0f,
          14000.0f,
          -1000.0f,
          -14000.0f,
          54);
        a1 = (u32)(t->at<u8>(25) + 1);
        t->at<u8>(25) = (u8)a1;
        if ( (s8)a1 > 120 )
        {
          ++t->at<u8>(24);
          t->at<u8>(25) = 0;
          return set_fade_out();
        }
      }
      else if ( v62 >= 2 )
      {
        if ( v62 == 4 )
        {
          a1 = (u32)check_fade();
          if ( !a1 )
          {
            g_plMode = 0;
            g_plStep = 0;
            g_plCollide = 1;
            g_plBlend = 17;
            mem<u32>(t->at<u32>(12) + 16) = -1;
            return kill_task(t);
          }
        }
        else if ( v62 < 4 )
        {
          eventeye_on(
            0,
            18000.0f,
            -2000.0f,
            -11000.0f,
            14000.0f,
            -1000.0f,
            -14000.0f,
            54);
          a1 = (u32)check_fade();
          if ( !a1 )
          {
LABEL_264:
            set_fade_in();
            ++t->at<u8>(24);
          }
        }
      }
      else if ( mem<u8>(a1 + 24) )
      {
        if ( v62 >= 0 )
        {
          a1 = (u32)check_fade();
          if ( !a1 )
          {
            ++t->at<u8>(24);
            t->at<u8>(25) = 0;
            return set_fade_in();
          }
        }
      }
      else
      {
        if ( check_flag(27) )
          goto LABEL_225;
        g_plMode = 2;
        flag_on(27);
        set_fade_out();
        ++t->at<u8>(24);
      }
      return;
    case 0x15:
      v63 = mem<u8>(a1 + 24);
      if ( v63 == 9 )
      {
        v37 = mem<u32>(a1 + 16);
        if ( v37 == 1 )
          goto LABEL_464;
        if ( v37 >= 100 )
          goto LABEL_462;
      }
      else if ( v63 >= 9 )
      {
        if ( v63 == 14 )
        {
          a1 = (u32)gc<u8>(0x803E0000);
          if ( g_plMode != 6 )
            t->at<u8>(24) = 15;
          return;
        }
        if ( v63 >= 14 )
        {
          if ( v63 != 100 )
          {
            if ( v63 < 16 )
            {
              if ( mem<u8>(a1 + 28) == 7 )
              {
                flag_on(26);
                v83 = name2id("kaiwa01");
                make_kaiwawin(v83, 27, t);
              }
              else
              {
                v84 = name2id("kaiwa01");
                make_kaiwawin(v84, 26, t);
                a1 = (u32)10;
                t->at<u8>(24) = 10;
              }
              t->child_done = 0;
              t->at<u8>(24) = t->at<u8>(28);
            }
            return;
          }
          v85 = mem<u32>(a1 + 16);
          if ( v85 == 1 )
            goto LABEL_464;
          if ( v85 >= 100 )
            goto LABEL_296;
        }
        else if ( v63 == 12 )
        {
          g_plMode = 2;
          g_plStep = 0;
          Se_On(0, 332, 0);
          t->at<u32>(32) = 0;
          ++t->at<u8>(24);
        }
        else if ( v63 >= 12 )
        {
          a1 = mem<u32>(a1 + 32);
          t->at<u32>(32) = a1 + 1;
          if ( (s32)(a1 + 1) > 60 )
          {
            t->child_done = 0;
            v78 = (s8)t->at<u8>(26);
            if ( v78 == 8 )
            {
              v80 = name2id("kaiwa01");
              make_kaiwawin(v80, 6, t);
            }
            else if ( v78 >= 8 )
            {
              if ( v78 == 11 )
              {
                v81 = name2id("kaiwa01");
                make_kaiwawin(v81, 7, t);
              }
            }
            else if ( v78 == 5 )
            {
              v79 = name2id("kaiwa01");
              make_kaiwawin(v79, 5, t);
            }
            t->at<u8>(25) = -94;
            v82 = name2id("f01");
            make_npc_face(0, v82, (s8*)&t->at<u8>(25), P(t->at<u32>(20) + 1), t);
            t->at<u8>(24) = t->at<u8>(26);
          }
        }
        else if ( v63 >= 11 )
        {
          a1 = mem<u32>(a1 + 16);
          if ( a1 == (u32)1 )
          {
            if ( check_flag(28) )
            {
              if ( check_flag(29) )
              {
                if ( !check_flag(30) )
                  flag_on(30);
              }
              else
              {
                flag_on(29);
              }
            }
            else
            {
              flag_on(28);
            }
            t->at<u8>(25) = -1;
            t->at<u32>(32) = 0;
            t->at<u8>(24) = 6;
            return;
          }
          else if ( (s32)a1 >= 100 )
          {
            goto LABEL_410;
          }
        }
        else
        {
          a1 = mem<u32>(a1 + 16);
          if ( a1 == (u32)1 )
          {
            t->at<u8>(26) = 11;
            t->at<u8>(24) = 12;
            return;
          }
          else if ( (s32)a1 >= 100 )
          {
            goto LABEL_410;
          }
        }
      }
      else
      {
        if ( v63 == 4 )
        {
          if ( mem<u32>(a1 + 16) == 1 )
          {
            mem<u8>(a1 + 26) = 5;
            mem<u8>(a1 + 24) = 12;
            return;
          }
          return;
        }
        if ( v63 >= 4 )
        {
          if ( v63 == 7 )
          {
            a1 = mem<u32>(a1 + 16);
            if ( a1 == (u32)1 )
            {
              t->at<u8>(26) = 8;
              t->at<u8>(24) = 12;
              return;
            }
            else if ( (s32)a1 >= 100 )
            {
              goto LABEL_410;
            }
          }
          else if ( v63 >= 7 )
          {
            a1 = mem<u32>(a1 + 16);
            if ( a1 == (u32)1 )
            {
              flag_on(15);
              flag_on(15);
              flag_off(6);
              t->at<u8>(25) = -1;
              g_gameMode = 7;
              g_gameMode2 = -1;
              mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
              return kill_task(t);
            }
            else if ( (s32)a1 >= 100 )
            {
              goto LABEL_410;
            }
          }
          else if ( v63 >= 6 )
          {
            ++mem<u32>(a1 + 32);
            flag_off(37);
            v72 = t->at<u32>(32);
            if ( v72 >= 60 && v72 < 64 || v72 >= 120 && v72 < 124 || v72 >= 180 && v72 < 184 )
              flag_on(37);
            v73 = t->at<u32>(32);
            if ( v73 == 60 || v73 == 120 || v73 == 180 )
            {
              Se_On(0, 60, 0);
            }
            else if ( v73 > 200 )
            {
              v74 = name2id("kaiwa01");
              make_kaiwawin(v74, 26, t);
              t->at<u8>(24) = 10;
              t->child_done = 0;
              return;
            }
            if ( check_flag(30) == 1 )
            {
              v75 = 160;
              v76 = 200;
            }
            else
            {
              v75 = 170;
              v76 = 190;
            }
            v77 = t->at<u32>(32);
            if ( v77 <= v75 || v77 >= v76 )
            {
              a1 = (u32)g_pad;
              if ( (G<s16>(0x80478582) & 0x100) != 0 )
              {
                t->at<u8>(28) = 10;
                t->at<u8>(24) = 14;
                g_plMode = 6;
                g_plStep = 0;
                return;
              }
            }
            else
            {
              a1 = (u32)g_pad;
              if ( (G<s16>(0x80478582) & 0x100) != 0 )
              {
                t->at<u8>(28) = 7;
                t->at<u8>(24) = 14;
                g_plMode = 6;
                g_plStep = 0;
                return;
              }
            }
          }
          else
          {
            a1 = mem<u32>(a1 + 16);
            if ( a1 == (u32)1 )
            {
              t->at<u32>(32) = 0;
              t->at<u8>(25) = -1;
              ++t->at<u8>(24);
            }
            else if ( (s32)a1 >= 100 )
            {
              goto LABEL_410;
            }
          }
        }
        else
        {
          if ( v63 != 1 )
          {
            if ( v63 >= 1 )
            {
              if ( v63 >= 3 )
              {
                if ( g_plMode == 6 )
                {
                  a1 = mem<u32>(a1 + 16);
                  if ( (s32)a1 >= 100 )
                    goto LABEL_410;
                }
                else if ( check_flag(38) == 1 )
                {
                  flag_on(26);
                  v70 = name2id("kaiwa01");
                  make_kaiwawin(v70, P(t->at<u32>(36)), t);
                  ++t->at<u8>(24);
                }
                else
                {
                  t->child_done = 0;
                  v71 = name2id("kaiwa01");
                  make_kaiwawin(v71, 26, t);
                  t->at<u8>(24) = 9;
                }
              }
              else
              {
                v27 = mem<u32>(a1 + 16);
                if ( v27 == 1 )
                  goto LABEL_464;
                if ( v27 != 2 )
                {
                  if ( v27 == 3 )
                    goto LABEL_464;
                  if ( v27 >= 100 )
                  {
LABEL_98:
                    g_plAnim = 7;
                    g_plMode = 6;
                    g_plStep = 0;
                    mem<u32>(a1 + 36) = v27 - 100;
                    mem<u32>(a1 + 16) = 0;
                    a1 = (u32)mem<u8>(a1 + 24);
                    t->at<u8>(24) = (u8)a1 + 1;
                  }
                }
              }
            }
            else if ( v63 >= 0 )
            {
              mem<u32>(a1 + 16) = 0;
              mem<u8>(a1 + 28) = 0;
              mem<u32>(a1 + 32) = 0;
              mem<u32>(a1 + 36) = 0;
              if ( check_flag(26) )
              {
                t->at<u8>(24) = 100;
                v65 = name2id("kaiwa01");
                return make_kaiwawin(v65, 30, t);
              }
              else
              {
                ++t->at<u8>(24);
                v64 = name2id("kaiwa01");
                return make_kaiwawin(v64, 24, t);
              }
            }
            return;
          }
          v66 = mem<u32>(a1 + 16);
          if ( v66 == 1 )
          {
            mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
            a1 = (u32)mem<u8>(a1 + 24);
            t->at<u8>(24) = (u8)a1 + 1;
            return;
          }
          if ( v66 >= 100 )
          {
LABEL_296:
            mem<u8>(a1 + 24) = v63 + 1;
            v67 = mem<u32>(a1 + 16) - 100;
            mem<u32>(a1 + 16) = 0;
            v68 = v67;
            v69 = name2id("kaiwa01");
            return make_kaiwawin(v69, v68, t);
          }
        }
      }
      return;
    case 0x16:
      v86 = (s8)mem<u8>(a1 + 24);
      if ( v86 == 2 )
      {
        eventeye_on(
          0,
          15873.0f,
          -2350.0f,
          -11210.0f,
          20894.0f,
          -1050.0f,
          -11593.0f,
          54);
        a1 = t->child_done;
        if ( a1 == (u32)1 )
        {
LABEL_104:
          Se_On(0, 332, 0);
          t->at<u32>(32) = 0;
          ++t->at<u8>(24);
          return;
        }
        if ( (s32)a1 < 100 )
          return;
        goto LABEL_410;
      }
      if ( v86 >= 2 )
      {
        if ( v86 != 4 )
        {
          if ( v86 < 4 )
          {
            eventeye_on(
              0,
              15873.0f,
              -2350.0f,
              -11210.0f,
              20894.0f,
              -1050.0f,
              -11593.0f,
              54);
            a1 = t->at<u32>(32);
            t->at<u32>(32) = a1 + 1;
            if ( (s32)(a1 + 1) > 60 )
            {
              t->at<u32>(32) = 0;
              t->child_done = 0;
              v89 = name2id("kaiwa01");
              make_kaiwawin(v89, 9, t);
              t->at<u8>(25) = -94;
              v90 = name2id("f01");
              make_npc_face(0, v90, (s8*)&t->at<u8>(25), P(t->at<u32>(20) + 1), t);
              ++t->at<u8>(24);
            }
          }
          return;
        }
        eventeye_on(
          0,
          15873.0f,
          -2350.0f,
          -11210.0f,
          20894.0f,
          -1050.0f,
          -11593.0f,
          54);
        a1 = t->child_done;
        if ( a1 == (u32)1 )
        {
          flag_on(39);
          flag_on(6);
          g_gameMode = 8;
          g_gameMode2 = 268435457;
          a1 = mem<u32>(t->at<u32>(12) + 12);
          mem<u32>(a1 + 16) = 1;
          return;
        }
        if ( (s32)a1 < 100 )
          return;
LABEL_410:
        t->child_done = 0;
        v91 = (u16)a1 - 100;
        v92 = name2id("kaiwa01");
        return make_kaiwawin(v92, v91, t);
      }
      if ( mem<u8>(a1 + 24) )
      {
        if ( v86 < 0 )
          return;
        eventeye_on(
          0,
          15873.0f,
          -2350.0f,
          -11210.0f,
          20894.0f,
          -1050.0f,
          -11593.0f,
          54);
        g_plAnim = 8;
        g_plMode = 7;
        g_plStep = 0;
        v88 = t->at<u32>(32);
        if ( v88 > 0 )
        {
          t->at<u32>(32) = v88 + 1;
          if ( v88 > 20 )
          {
            ++t->at<u8>(24);
            t->child_done = 1;
            t->at<u8>(25) = 1;
          }
        }
        a1 = t->child_done;
        if ( a1 == (u32)1 )
        {
          mem<u32>(t->at<u32>(12) + 16) = 1;
          a1 = t->at<u32>(32);
          t->at<u32>(32) = a1 + 1;
          return;
        }
        if ( (s32)a1 >= 100 )
          goto LABEL_410;
      }
      else
      {
        eventeye_on(
          0,
          15873.0f,
          -2350.0f,
          -11210.0f,
          20894.0f,
          -1050.0f,
          -11593.0f,
          54);
        if ( check_flag(8) )
          goto LABEL_225;
        flag_off(6);
        flag_on(8);
        t->at<u32>(32) = 0;
        ++t->at<u8>(24);
        t->child_done = 0;
        v87 = name2id("kaiwa01");
        return make_kaiwawin(v87, 8, t);
      }
      return;
    case 0x17:
      v93 = (s8)mem<u8>(a1 + 24);
      if ( v93 == 1 )
      {
        a1 = mem<u32>(a1 + 32);
        t->at<u32>(32) = a1 + 1;
        if ( (s32)(a1 + 1) > 60 )
        {
          t->at<u32>(32) = 0;
          t->child_done = 0;
          v94 = name2id("kaiwa01");
          make_kaiwawin(v94, 36, t);
          t->at<u8>(25) = -94;
          v95 = name2id("f01");
          make_npc_face(0, v95, (s8*)&t->at<u8>(25), P(t->at<u32>(20) + 1), t);
          ++t->at<u8>(24);
        }
      }
      else if ( v93 >= 1 )
      {
        if ( v93 < 3 )
        {
          v37 = mem<u32>(a1 + 16);
          if ( v37 == 1 )
          {
            mem<u8>(a1 + 25) = -1;
            g_plMode = 0;
            g_plStep = 0;
            mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
            return kill_task(P(a1));
          }
          else if ( v37 >= 100 )
          {
            goto LABEL_462;
          }
        }
      }
      else if ( v93 >= 0 )
      {
        if ( check_flag(19) )
          goto LABEL_225;
        t->at<u32>(32) = 0;
        g_plMode = 2;
        g_plStep = 0;
        Se_On(0, 332, 0);
        t->at<u32>(32) = 0;
        ++t->at<u8>(24);
      }
      return;
    case 0x18:
      v96 = (s8)mem<u8>(a1 + 24);
      if ( v96 == 1 )
      {
        v37 = mem<u32>(a1 + 16);
        if ( v37 == 1 )
        {
          mem<u32>(mem<u32>(a1 + 12) + 16) = 10;
          mem<u32>(a1 + 16) = 0;
          make_shop(P(a1), 0, 1);
          ++t->at<u8>(24);
        }
        else if ( v37 >= 100 )
        {
          goto LABEL_462;
        }
      }
      else if ( v96 >= 1 )
      {
        if ( v96 < 3 && mem<u32>(a1 + 16) == 1 )
          goto LABEL_464;
      }
      else if ( v96 >= 0 )
      {
        mem<u32>(a1 + 16) = 0;
        v97 = name2id("kaiwa01");
        make_kaiwawin(v97, 111, t);
        ++t->at<u8>(24);
      }
      return;
    case 0x19:
      v98 = (s8)mem<u8>(a1 + 24);
      if ( v98 == 1 )
      {
        v37 = mem<u32>(a1 + 16);
        if ( v37 == 1 )
        {
          mem<u32>(mem<u32>(a1 + 12) + 16) = 10;
          mem<u32>(a1 + 16) = 0;
          make_shop(P(a1), 1, 1);
          ++t->at<u8>(24);
        }
        else if ( v37 >= 100 )
        {
          goto LABEL_462;
        }
      }
      else if ( v98 >= 1 )
      {
        if ( v98 < 3 && mem<u32>(a1 + 16) == 1 )
          goto LABEL_464;
      }
      else if ( v98 >= 0 )
      {
        mem<u32>(a1 + 16) = 0;
        v99 = name2id("kaiwa01");
        make_kaiwawin(v99, 112, t);
        ++t->at<u8>(24);
      }
      return;
    case 0x1A:
      v100 = (s8)mem<u8>(a1 + 24);
      if ( v100 == 1 )
      {
        v37 = mem<u32>(a1 + 16);
        if ( v37 == 1 )
        {
          mem<u32>(mem<u32>(a1 + 12) + 16) = 10;
          mem<u32>(a1 + 16) = 0;
          make_shop(P(a1), 2, 1);
          ++t->at<u8>(24);
        }
        else if ( v37 >= 100 )
        {
LABEL_462:
          mem<u32>(a1 + 16) = 0;
          v102 = v37 - 100;
          v103 = name2id("kaiwa01");
          return make_kaiwawin(v103, v102, t);
        }
      }
      else if ( v100 >= 1 )
      {
        if ( v100 < 3 && mem<u32>(a1 + 16) == 1 )
        {
LABEL_464:
          mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
          return kill_task(P(a1));
        }
      }
      else if ( v100 >= 0 )
      {
        mem<u32>(a1 + 16) = 0;
        v101 = name2id("kaiwa01");
        make_kaiwawin(v101, 113, t);
        ++t->at<u8>(24);
      }
      return;
    case 0x1B:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        a1 = mem<u32>(a1 + 16);
        if ( a1 == (u32)1 )
        {
          g_plMode = 0;
          g_plStep = 0;
          flag_on(1237);
          set_metto(14);
          mem<u32>(t->at<u32>(12) + 16) = 1;
          return kill_task(t);
        }
        else if ( (s32)a1 >= 100 )
        {
          goto LABEL_471;
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        set_string_dic(0, 12, 254);
        v104 = name2id("common");
        make_kaiwawin(v104, 104, t);
        ++t->at<u8>(24);
      }
      return;
    case 0x1C:
      v107 = (s8)mem<u8>(a1 + 24);
      if ( v107 == 1 )
      {
        a1 = mem<u32>(a1 + 16);
        if ( a1 == (u32)1 )
        {
          t->at<u32>(32) = 0;
          Se_On(0, 50, 0);
          flag_on(1908);
          ++t->at<u8>(24);
        }
        else if ( (s32)a1 >= 100 )
        {
LABEL_471:
          t->child_done = 0;
          v105 = (u16)a1 - 100;
          v106 = name2id("common");
          return make_kaiwawin(v106, v105, t);
        }
      }
      else if ( v107 >= 1 )
      {
        if ( v107 < 3 )
        {
          v109 = mem<u32>(a1 + 32);
          mem<u32>(a1 + 32) = v109 + 1;
          if ( v109 > 30 )
          {
            g_plMode = 0;
            g_plStep = 0;
            mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
            return kill_task(P(a1));
          }
        }
      }
      else if ( v107 >= 0 )
      {
        if ( !check_flag(1922) || check_flag(1908) )
        {
LABEL_225:
          mem<u32>(t->at<u32>(12) + 16) = 1;
          return kill_task(t);
        }
        else
        {
          g_plMode = 2;
          g_plStep = 0;
          t->child_done = 0;
          set_string_dic(0, 2, 8);
          v108 = name2id("common");
          make_kaiwawin(v108, 186, t);
          ++t->at<u8>(24);
        }
      }
      return;
    default:
      return;
  }
}
