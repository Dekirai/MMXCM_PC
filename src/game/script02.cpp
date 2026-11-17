// script02.o: stage 2 event scripts.
#include "game/field.h"
#include "game/gimmick.h"
#include "game/mdlware.h"
#include "game/memory.h"
#include "game/script.h"
#include "game/sound.h"
#include "game/subsystems.h"

void script02_000(task_st* t);
void script02_020(task_st* t);
void script02_040(task_st* t);
void script02_060(task_st* t);
void script02_080(task_st* t);
void script02_100(task_st* t);
void script02_120(task_st* t);
void script02_140(task_st* t);
void script02_160(task_st* t);
void script02_180(task_st* t);
void script02_200(task_st* t);

// 80068B40 script02_000__FP7task_st
void script02_000(task_st* t) {
    u64 v2 = 0;
    u64 v3 = 0;
    s32 v4 = 0;
    u64 v5 = 0;
    u64 v6 = 0;
    u64 v7 = 0;
    u64 v8 = 0;
    u64 v9 = 0;
    u64 v10 = 0;
    s16 v11 = 0;
    s32 v12 = 0;
    u64 v13 = 0;
    u64 v14 = 0;
    u64 v15 = 0;
    u64 v16 = 0;
    u64 v17 = 0;
    u64 v18 = 0;
    u64 v19 = 0;
    u64 v20 = 0;
    u64 v21 = 0;
    s32 v22 = 0;
    u64 v23 = 0;
    u64 v24 = 0;
    u64 v25 = 0;
    u64 v26 = 0;
    u64 v27 = 0;
    u64 v28 = 0;
    u64 v29 = 0;
    u64 v30 = 0;
    s32 v31 = 0;
    u64 v32 = 0;
    u64 v33 = 0;
    u64 v34 = 0;
    u64 v35 = 0;
    s16 v36 = 0;
    u64 v37 = 0;
    u64 v38 = 0;
    u64 v39 = 0;
    u64 v40 = 0;
    u64 v41 = 0;
    u64 v42 = 0;
    u64 v43 = 0;
    u64 v44 = 0;
    u64 v45 = 0;
    u64 v46 = 0;
    u64 v47 = 0;
    u64 v48 = 0;
    s32 v49 = 0;
    s16 v50 = 0;
    u64 v51 = 0;
    s32 v52 = 0;
    u64 v53 = 0;
    u64 v54 = 0;
    u64 v55 = 0;
    u64 v56 = 0;
    s32 v57 = 0;
    s16 v58 = 0;
    u64 v59 = 0;
    s32 v60 = 0;
    u64 v61 = 0;
    u64 v62 = 0;
    u64 v63 = 0;
    s32 v64 = 0;
    u64 v65 = 0;
    u64 v66 = 0;
    u64 v67 = 0;
    u64 v68 = 0;
    u64 v69 = 0;
    u64 v70 = 0;
    u64 v71 = 0;
    u64 v72 = 0;
    u64 v73 = 0;
    u64 v74 = 0;
    u64 v75 = 0;
    u64 v76 = 0;
    u64 v77 = 0;
    u64 v78 = 0;
    u64 v79 = 0;
    u64 v80 = 0;
    u64 v81 = 0;
    u64 v82 = 0;
    u64 v83 = 0;
    u64 v84 = 0;
    u64 v85 = 0;
    u64 v86 = 0;
    u64 v87 = 0;
    u64 v88 = 0;
    u64 v89 = 0;
    u64 v90 = 0;
    u64 v91 = 0;
    u64 v92 = 0;
    u64 v93 = 0;
    s32 v94 = 0;
    u64 v95 = 0;
    u64 v96 = 0;
    s16 v97 = 0;
    u64 v98 = 0;
    s32 v99 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  switch ( mem<u16>(a1 + 40) )
  {
    case ' ':
      if ( !mem<u8>(a1 + 24) )
        goto LABEL_331;
      return;
    case '!':
      if ( !mem<u8>(a1 + 24) )
      {
        if ( !check_flag(282) )
          flag_on(282);
        goto LABEL_337;
      }
      return;
    case '"':
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v4 = mem<u32>(a1 + 16);
        if ( v4 == 1 )
          goto LABEL_331;
        if ( v4 >= 100 )
          goto LABEL_162;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        if ( check_flag(400) )
        {
          v3 = name2id("kaiwa02");
          make_kaiwawin(v3, 16, P(t));
        }
        else
        {
          flag_on(400);
          v2 = name2id("kaiwa02");
          make_kaiwawin(v2, 15, P(t));
        }
        ++t->at<u8>(24);
      }
      return;
    case '#':
      switch ( mem<u8>(a1 + 24) )
      {
        case 0u:
          mem<u32>(a1 + 16) = 0;
          if ( g_scenario == 4 )
          {
            if ( !check_flag(743) )
            {
              flag_on(743);
              flag_on(1921);
              v5 = name2id("kaiwa11");
              make_kaiwawin(v5, 90, P(t));
              t->at<u8>(24) = 10;
              return;
            }
            if ( !check_flag(744) )
            {
              flag_on(744);
              v6 = name2id("kaiwa11");
              make_kaiwawin(v6, 91, P(t));
              goto LABEL_39;
            }
            goto LABEL_38;
          }
          if ( g_scenario == 6 )
          {
            if ( !check_flag(962) )
            {
              v7 = name2id("kaiwa11");
              make_kaiwawin(v7, 149, P(t));
              goto LABEL_39;
            }
            if ( !check_flag(963) )
            {
              flag_on(963);
              g_gameMode = 4;
              g_gameMode2 = 48;
              mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
              mem<u32>(t->at<u32>(12) + 16) = 1;
              return kill_task(P(t));
            }
            goto LABEL_38;
          }
          if ( g_scenario != 9 )
          {
            if ( g_scenario == 10 )
            {
              v9 = name2id("kaiwa11");
              make_kaiwawin(v9, 114, P(t));
              goto LABEL_39;
            }
            goto LABEL_38;
          }
          if ( check_flag(1147) )
          {
LABEL_38:
            v10 = name2id("kaiwa11");
            make_kaiwawin(v10, 140, P(t));
            goto LABEL_39;
          }
          if ( check_flag(1146) )
          {
            flag_on(1147);
            g_gameMode = 4;
            g_gameMode2 = 77;
            mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
            mem<u32>(t->at<u32>(12) + 16) = 1;
            return kill_task(P(t));
          }
          v8 = name2id("kaiwa11");
          make_kaiwawin(v8, 132, P(t));
LABEL_39:
          ++t->at<u8>(24);
          break;
        case 1u:
          a1 = mem<u32>(a1 + 16);
          if ( a1 == (u32)1 || a1 == (u32)3 )
            goto LABEL_337;
          if ( (s32)a1 >= 100 )
          {
            v11 = (u16)a1 - 100;
            v12 = (v12 & 0xFFFF0000) | (u16)(v11);
            t->child_done = 0;
            if ( v11 == 144 )
            {
              ++t->at<u8>(24);
            }
            else if ( v11 == 147 )
            {
              flag_on(359);
              t->at<u8>(24) = 5;
            }
            goto LABEL_90;
          }
          if ( a1 == (u32)2 )
          {
            flag_off(359);
            t->at<u8>(24) = 3;
          }
          return;
        case 2u:
          a1 = mem<u32>(a1 + 16);
          if ( a1 == (u32)1 )
          {
            Stream_FadeOut_Stereo(1000);
            make_haken(P(t));
            mem<u32>(t->at<u32>(12) + 16) = 1;
            return kill_task(P(t));
          }
          else if ( (s32)a1 >= 100 )
          {
            goto LABEL_216;
          }
          return;
        case 3u:
          mem<u32>(a1 + 16) = 0;
          switch ( g_scenario )
          {
            case 4:
              if ( check_flag(908) )
              {
                v14 = name2id("kaiwa11");
                make_kaiwawin(v14, 104, P(t));
              }
              else
              {
                v13 = name2id("kaiwa11");
                make_kaiwawin(v13, 100, P(t));
              }
              break;
            case 5:
              if ( check_flag(932) )
              {
                if ( !check_flag(934) )
                {
                  v16 = name2id("kaiwa11");
                  make_kaiwawin(v16, 111, P(t));
                }
              }
              else
              {
                v15 = name2id("kaiwa11");
                make_kaiwawin(v15, 108, P(t));
              }
              break;
            case 6:
              if ( check_flag(965) )
              {
                v18 = name2id("kaiwa11");
                make_kaiwawin(v18, 122, P(t));
              }
              else
              {
                v17 = name2id("kaiwa11");
                make_kaiwawin(v17, 118, P(t));
              }
              break;
            case 7:
              v19 = name2id("kaiwa11");
              make_kaiwawin(v19, 125, P(t));
              break;
            case 8:
              v20 = name2id("kaiwa11");
              make_kaiwawin(v20, 128, P(t));
              break;
            case 9:
              v21 = name2id("kaiwa11");
              make_kaiwawin(v21, 133, P(t));
              break;
            case 10:
              break;
            default:
              goto LABEL_331;
          }
          ++t->at<u8>(24);
          return;
        case 4u:
          v22 = mem<u32>(a1 + 16);
          if ( v22 == 1 )
            goto LABEL_331;
          if ( v22 >= 100 )
          {
            v12 = (s16)(v22 - 100);
            mem<u32>(a1 + 16) = 0;
            if ( v12 == 102 || v12 == 106 || v12 == 110 || v12 == 113 || v12 == 116 || v12 == 120 || v12 == 124 || v12 == 127 || v12 == 130 || v12 == 135 )
            {
              ++mem<u8>(a1 + 24);
            }
LABEL_90:
            v23 = name2id("kaiwa11");
            return make_kaiwawin(v23, v12, P(t));
          }
          return;
        case 5u:
          a1 = mem<u32>(a1 + 16);
          if ( a1 == (u32)1 )
          {
            flag_off(385);
            flag_off(386);
            flag_off(387);
            flag_off(388);
            flag_off(389);
            flag_off(390);
            flag_off(391);
            flag_off(392);
            flag_on(358);
            g_gameMode2 = 137042;
            mem<u32>(t->at<u32>(12) + 16) = 1;
            mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
            ++t->at<u8>(24);
          }
          else if ( (s32)a1 >= 100 )
          {
            goto LABEL_216;
          }
          return;
        case 0xAu:
          a1 = mem<u32>(a1 + 16);
          if ( a1 == (u32)1 )
          {
            set_fade_out();
            ++t->at<u8>(24);
          }
          else if ( (s32)a1 >= 100 )
          {
            goto LABEL_216;
          }
          return;
        case 0xBu:
          a1 = (u32)check_fade();
          if ( !a1 )
          {
            mem<u32>(t->at<u32>(12) + 16) = 1;
            set_fade_in();
            make_help(P(t), 19, 1);
            ++t->at<u8>(24);
          }
          return;
        case 0xCu:
          a1 = (u32)&g_plMode;
          g_plMode = 2;
          g_plStep = 0;
          if ( t->child_done == 2 )
          {
            set_fade_in();
            ++t->at<u8>(24);
          }
          return;
        case 0xDu:
          a1 = (u32)check_fade();
          if ( a1 )
          {
            g_plMode = 0;
            g_plStep = 0;
            return kill_task(P(t));
          }
          return;
        default:
          return;
      }
      return;
    case '$':
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v4 = mem<u32>(a1 + 16);
        if ( v4 == 1 )
          goto LABEL_331;
        if ( v4 >= 100 )
          goto LABEL_162;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        if ( g_scenario == 2 )
        {
          if ( check_flag(397) )
          {
            v25 = name2id("kaiwa02");
            make_kaiwawin(v25, 12, P(t));
          }
          else
          {
            flag_on(397);
            v24 = name2id("kaiwa02");
            make_kaiwawin(v24, 11, P(t));
          }
        }
        else
        {
          v26 = name2id("kaiwa02");
          make_kaiwawin(v26, 43, P(t));
        }
        ++t->at<u8>(24);
      }
      return;
    case '%':
      if ( !mem<u8>(a1 + 24) )
      {
        last_door_flg_on();
        if ( check_flag(342) )
        {
          g_gameMode = 7;
          g_gameMode2 = 132687;
        }
        else
        {
          flag_on(342);
          g_gameMode = 4;
          g_gameMode2 = 6;
        }
        return kill_task(P(t));
      }
      return;
    case '&':
      if ( !mem<u8>(a1 + 24) )
      {
        if ( !check_flag(343) )
        {
          Stream_FadeOut_Stereo(2500);
          flag_on(343);
          flag_on(184);
          g_gameMode = 4;
          g_gameMode2 = 7;
          mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
        }
        goto LABEL_337;
      }
      return;
    case '\'':
      if ( !mem<u8>(a1 + 24) )
      {
        if ( !check_flag(344) )
        {
          last_door_flg_seton(133461);
          flag_on(344);
          flag_on(1915);
          g_gameMode = 4;
          g_gameMode2 = 9;
          mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
          minimap_flag_on(4);
        }
        goto LABEL_337;
      }
      return;
    case '(': if ( mem<u8>(a1 + 24) == 1 ) { v4 = mem<u32>(a1 + 16); if ( v4 == 1 ) goto LABEL_331; if ( v4 >= 100 ) goto LABEL_162; } else if ( !mem<u8>(a1 + 24) ) { mem<u32>(a1 + 16) = 0; if ( g_scenario == 2 ) { if ( check_flag(393) ) { v28 = name2id("kaiwa02"); make_kaiwawin(v28, 1, P(t)); } else { flag_on(393); v27 = name2id("kaiwa02"); make_kaiwawin(v27, 0, P(t)); } } else if ( check_flag(395) ) { v30 = name2id("kaiwa02"); make_kaiwawin(v30, 6, P(t)); } else { flag_on(395); v29 = name2id("kaiwa02"); make_kaiwawin(v29, 5, P(t)); } a1 = (u32)t->at<u8>(24); t->at<u8>(24) = (u8)a1 + 1; } return; case ')':
      v31 = (s8)mem<u8>(a1 + 24);
      if ( v31 == 1 )
      {
        v4 = mem<u32>(a1 + 16);
        if ( v4 == 1 )
        {
          if ( g_scenario != 2 )
            goto LABEL_331;
          goto LABEL_159;
        }
        if ( v4 >= 100 )
        {
LABEL_162:
          mem<u32>(a1 + 16) = 0;
          v36 = v4 - 100;
          v37 = name2id("kaiwa02");
          return make_kaiwawin(v37, v36, P(t));
        }
      }
      else if ( v31 >= 1 )
      {
        if ( v31 < 3 && mem<u32>(a1 + 16) == 1 )
          goto LABEL_331;
      }
      else if ( v31 >= 0 )
      {
        mem<u32>(a1 + 16) = 0;
        if ( g_scenario == 2 )
        {
          if ( check_flag(394) )
          {
            v33 = name2id("kaiwa02");
            make_kaiwawin(v33, 3, P(t));
          }
          else
          {
            flag_on(394);
            v32 = name2id("kaiwa02");
            make_kaiwawin(v32, 2, P(t));
          }
        }
        else if ( check_flag(396) )
        {
          v35 = name2id("kaiwa02");
          make_kaiwawin(v35, 8, P(t));
        }
        else
        {
          flag_on(396);
          v34 = name2id("kaiwa02");
          make_kaiwawin(v34, 7, P(t));
        }
        ++t->at<u8>(24);
      }
      return;
    case '*':
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v49 = mem<u32>(a1 + 16);
        if ( v49 == 1 )
          goto LABEL_331;
        if ( v49 >= 100 )
        {
          mem<u32>(a1 + 16) = 0;
          v50 = v49 - 100;
          v51 = name2id("kaiwa12");
          return make_kaiwawin(v51, v50, P(t));
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        switch ( g_scenario )
        {
          case 2:
            if ( check_flag(343) )
            {
              v40 = name2id("kaiwa12");
              make_kaiwawin(v40, 29, P(t));
            }
            else if ( check_flag(549) )
            {
              v39 = name2id("kaiwa12");
              make_kaiwawin(v39, 22, P(t));
            }
            else
            {
              flag_on(549);
              v38 = name2id("kaiwa12");
              make_kaiwawin(v38, 21, P(t));
            }
            break;
          case 5:
            if ( check_flag(932) )
            {
              if ( check_flag(551) )
              {
                v44 = name2id("kaiwa12");
                make_kaiwawin(v44, 241, P(t));
              }
              else
              {
                flag_on(551);
                v43 = name2id("kaiwa12");
                make_kaiwawin(v43, 240, P(t));
              }
            }
            else if ( check_flag(550) )
            {
              v42 = name2id("kaiwa12");
              make_kaiwawin(v42, 201, P(t));
            }
            else
            {
              flag_on(550);
              v41 = name2id("kaiwa12");
              make_kaiwawin(v41, 200, P(t));
            }
            break;
          case 7:
            if ( check_flag(552) )
            {
              v46 = name2id("kaiwa12");
              make_kaiwawin(v46, 367, P(t));
            }
            else
            {
              flag_on(552);
              v45 = name2id("kaiwa12");
              make_kaiwawin(v45, 366, P(t));
            }
            break;
          case 9:
            if ( check_flag(553) )
            {
              v48 = name2id("kaiwa12");
              make_kaiwawin(v48, 447, P(t));
            }
            else
            {
              flag_on(553);
              v47 = name2id("kaiwa12");
              make_kaiwawin(v47, 446, P(t));
            }
            break;
          default:
            goto LABEL_331;
        }
        ++t->at<u8>(24);
      }
      return;
    case '+':
      v52 = (s8)mem<u8>(a1 + 24);
      if ( v52 == 1 )
      {
        v57 = mem<u32>(a1 + 16);
        if ( v57 == 1 )
          goto LABEL_331;
        if ( v57 >= 100 )
          goto LABEL_354;
      }
      else if ( v52 >= 1 )
      {
        if ( v52 < 3 )
        {
          a1 = mem<u32>(a1 + 16);
          if ( a1 == (u32)1 )
          {
            b_pl_recover_bed();
            Se_On(0, 49, 0);
            mem<u32>(t->at<u32>(12) + 16) = 1;
            return kill_task(P(t));
          }
          else if ( (s32)a1 >= 100 )
          {
LABEL_216:
            t->child_done = 0;
            v58 = (u16)a1 - 100;
            v59 = name2id("kaiwa11");
            return make_kaiwawin(v59, v58, P(t));
          }
        }
      }
      else if ( v52 >= 0 )
      {
        mem<u32>(a1 + 16) = 0;
        if ( check_flag(370) )
        {
          if ( check_flag(598) )
          {
            v56 = name2id("kaiwa11");
            make_kaiwawin(v56, 3, P(t));
          }
          else
          {
            flag_on(598);
            v55 = name2id("kaiwa11");
            make_kaiwawin(v55, 2, P(t));
          }
          t->at<u8>(24) = 2;
        }
        else
        {
          if ( check_flag(592) )
          {
            v54 = name2id("kaiwa11");
            make_kaiwawin(v54, 1, P(t));
          }
          else
          {
            v53 = name2id("kaiwa11");
            make_kaiwawin(v53, 0, P(t));
            flag_on(592);
            flag_off(238);
            flag_on(250);
            flag_on(249);
            flag_on(290);
          }
          ++t->at<u8>(24);
        }
      }
      return;
    case ',':
      if ( !mem<u8>(a1 + 24) )
      {
        if ( !check_flag(592) )
          flag_on(238);
        goto LABEL_337;
      }
      return;
    case '-':
      v60 = (s8)mem<u8>(a1 + 24);
      if ( v60 == 2 )
      {
        if ( mem<u32>(a1 + 16) == 1 )
          goto LABEL_331;
      }
      else if ( v60 >= 2 )
      {
        if ( v60 < 4 )
        {
          v57 = mem<u32>(a1 + 16);
          if ( v57 == 1 )
            goto LABEL_331;
          if ( v57 >= 100 )
            goto LABEL_354;
        }
      }
      else if ( mem<u8>(a1 + 24) )
      {
        if ( v60 >= 0 )
        {
          v57 = mem<u32>(a1 + 16);
          if ( v57 == 1 )
          {
LABEL_159:
            mem<u32>(mem<u32>(a1 + 12) + 16) = 10;
            mem<u32>(a1 + 16) = 0;
            make_shop(P(a1), 0, 0);
            ++t->at<u8>(24);
          }
          else if ( v57 >= 100 )
          {
            goto LABEL_354;
          }
        }
      }
      else
      {
        mem<u32>(a1 + 16) = 0;
        if ( g_scenario == 2 && g_areaTimer > 0 )
        {
          v61 = name2id("kaiwa11");
          make_kaiwawin(v61, 16, P(t));
          t->at<u8>(24) = 3;
        }
        else
        {
          if ( check_flag(597) )
          {
            v63 = name2id("kaiwa11");
            make_kaiwawin(v63, 13, P(t));
          }
          else
          {
            flag_on(597);
            v62 = name2id("kaiwa11");
            make_kaiwawin(v62, 12, P(t));
          }
          ++t->at<u8>(24);
        }
      }
      return;
    case '.':
      v64 = (s8)mem<u8>(a1 + 24);
      if ( v64 == 2 )
      {
        if ( mem<u32>(a1 + 16) == 1 )
          goto LABEL_331;
      }
      else if ( v64 >= 2 )
      {
        if ( v64 < 4 )
        {
          v57 = mem<u32>(a1 + 16);
          if ( v57 == 1 )
            goto LABEL_331;
          if ( v57 >= 100 )
            goto LABEL_354;
        }
      }
      else if ( mem<u8>(a1 + 24) )
      {
        if ( v64 >= 0 )
        {
          v57 = mem<u32>(a1 + 16);
          if ( v57 == 1 )
          {
            mem<u32>(mem<u32>(a1 + 12) + 16) = 10;
            mem<u32>(a1 + 16) = 0;
            make_shop(P(a1), 1, 0);
            ++t->at<u8>(24);
          }
          else if ( v57 >= 100 )
          {
            goto LABEL_354;
          }
        }
      }
      else
      {
        mem<u32>(a1 + 16) = 0;
        if ( g_scenario == 2 && g_areaTimer > 0 )
        {
          v65 = name2id("kaiwa11");
          make_kaiwawin(v65, 15, P(t));
          t->at<u8>(24) = 3;
        }
        else
        {
          if ( check_flag(599) )
          {
            v67 = name2id("kaiwa11");
            make_kaiwawin(v67, 11, P(t));
          }
          else
          {
            flag_on(599);
            v66 = name2id("kaiwa11");
            make_kaiwawin(v66, 10, P(t));
          }
          ++t->at<u8>(24);
        }
      }
      return;
    case '/':
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v57 = mem<u32>(a1 + 16);
        if ( v57 == 1 )
          goto LABEL_331;
        if ( v57 >= 100 )
          goto LABEL_354;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        if ( g_scenario != 2 || g_areaTimer <= 0 || check_flag(372) )
        {
          if ( check_flag(372) )
          {
            v70 = name2id("kaiwa11");
            make_kaiwawin(v70, 40, P(t));
          }
          else if ( check_flag(595) )
          {
            v72 = name2id("kaiwa11");
            make_kaiwawin(v72, 9, P(t));
          }
          else
          {
            flag_on(595);
            flag_on(1916);
            flag_off(247);
            v71 = name2id("kaiwa11");
            make_kaiwawin(v71, 8, P(t));
          }
        }
        else if ( check_flag(596) )
        {
          v69 = name2id("kaiwa11");
          make_kaiwawin(v69, 23, P(t));
        }
        else
        {
          flag_on(596);
          v68 = name2id("kaiwa11");
          make_kaiwawin(v68, 22, P(t));
        }
        ++t->at<u8>(24);
      }
      return;
    case '0':
      if ( mem<u8>(a1 + 24) != 1 )
      {
        if ( mem<u8>(a1 + 24) )
          return;
        mem<u32>(a1 + 16) = 0;
        switch ( g_scenario )
        {
          case 3:
            if ( check_flag(681) )
            {
              v74 = name2id("kaiwa11");
              make_kaiwawin(v74, 251, P(t));
            }
            else
            {
              flag_on(681);
              v73 = name2id("kaiwa11");
              make_kaiwawin(v73, 250, P(t));
            }
LABEL_329:
            ++t->at<u8>(24);
            return;
          case 4:
            if ( check_flag(908) )
            {
              if ( check_flag(682) )
              {
                v77 = name2id("kaiwa11");
                make_kaiwawin(v77, 257, P(t));
              }
              else
              {
                flag_on(682);
                v76 = name2id("kaiwa11");
                make_kaiwawin(v76, 253, P(t));
              }
            }
            else
            {
              v75 = name2id("kaiwa11");
              make_kaiwawin(v75, 252, P(t));
            }
            goto LABEL_329;
          case 5:
            if ( check_flag(932) )
            {
              if ( check_flag(683) )
              {
                v80 = name2id("kaiwa11");
                make_kaiwawin(v80, 260, P(t));
              }
              else
              {
                flag_on(683);
                v79 = name2id("kaiwa11");
                make_kaiwawin(v79, 259, P(t));
              }
            }
            else
            {
              v78 = name2id("kaiwa11");
              make_kaiwawin(v78, 258, P(t));
            }
            goto LABEL_329;
          case 6:
            if ( check_flag(965) )
            {
              v83 = name2id("kaiwa11");
              make_kaiwawin(v83, 264, P(t));
            }
            else if ( check_flag(684) )
            {
              v82 = name2id("kaiwa11");
              make_kaiwawin(v82, 263, P(t));
            }
            else
            {
              flag_on(684);
              v81 = name2id("kaiwa11");
              make_kaiwawin(v81, 262, P(t));
            }
            goto LABEL_329;
          case 7:
            if ( check_flag(685) )
            {
              v85 = name2id("kaiwa11");
              make_kaiwawin(v85, 266, P(t));
            }
            else
            {
              flag_on(685);
              v84 = name2id("kaiwa11");
              make_kaiwawin(v84, 265, P(t));
            }
            goto LABEL_329;
          case 8:
            if ( check_flag(686) )
            {
              v87 = name2id("kaiwa11");
              make_kaiwawin(v87, 268, P(t));
            }
            else
            {
              flag_on(686);
              v86 = name2id("kaiwa11");
              make_kaiwawin(v86, 267, P(t));
            }
            goto LABEL_329;
          case 9:
            if ( check_flag(1146) )
            {
              if ( check_flag(688) )
              {
                v91 = name2id("kaiwa11");
                make_kaiwawin(v91, 275, P(t));
              }
              else
              {
                flag_on(688);
                v90 = name2id("kaiwa11");
                make_kaiwawin(v90, 274, P(t));
              }
            }
            else if ( check_flag(687) )
            {
              v89 = name2id("kaiwa11");
              make_kaiwawin(v89, 272, P(t));
            }
            else
            {
              flag_on(687);
              v88 = name2id("kaiwa11");
              make_kaiwawin(v88, 271, P(t));
            }
            goto LABEL_329;
          case 10:
            if ( check_flag(689) )
            {
              v93 = name2id("kaiwa11");
              make_kaiwawin(v93, 277, P(t));
            }
            else
            {
              flag_on(689);
              v92 = name2id("kaiwa11");
              make_kaiwawin(v92, 276, P(t));
            }
            goto LABEL_329;
        }
        goto LABEL_331;
      }
      v57 = mem<u32>(a1 + 16);
      if ( v57 == 1 )
      {
LABEL_331:
        mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
        return kill_task(P(a1));
      }
      if ( v57 >= 100 )
        goto LABEL_354;
      return;
    case '1':
      if ( !mem<u8>(a1 + 24) )
      {
        if ( !check_flag(346) )
        {
          flag_on(346);
          g_gameMode = 4;
          g_gameMode2 = 12;
          mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
        }
        goto LABEL_337;
      }
      return;
    case '2':
      v94 = (s8)mem<u8>(a1 + 24);
      if ( v94 == 1 )
      {
        a1 = mem<u32>(a1 + 32);
        t->at<u32>(32) = a1 + 1;
        if ( (s32)(a1 + 1) > 60 )
        {
          t->child_done = 0;
          v95 = name2id("kaiwa11");
          make_kaiwawin(v95, 30, P(t));
          t->at<u8>(25) = 0x80;
          v96 = name2id("f0b");
          make_npc_face(0, v96, P((char*)&t->at<u8>(25)), P(t->at<u32>(20) + 1), P(t));
          ++t->at<u8>(24);
        }
      }
      else if ( v94 >= 1 )
      {
        if ( v94 < 3 )
        {
          v57 = mem<u32>(a1 + 16);
          if ( v57 == 1 )
          {
            mem<u8>(a1 + 25) = -1;
            g_plMode = 0;
            g_plStep = 0;
            mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
            return kill_task(P(a1));
          }
          else if ( v57 >= 100 )
          {
LABEL_354:
            mem<u32>(a1 + 16) = 0;
            v97 = v57 - 100;
            v98 = name2id("kaiwa11");
            return make_kaiwawin(v98, v97, P(t));
          }
        }
      }
      else if ( v94 >= 0 )
      {
        if ( check_flag(372) || !check_flag(347) || check_flag(377) )
          goto LABEL_337;
        flag_on(377);
        g_plMode = 2;
        g_plStep = 0;
        t->at<u32>(32) = 0;
        Se_On(0, 332, 0);
        ++t->at<u8>(24);
      }
      return;
    case '3':
      v99 = (s8)mem<u8>(a1 + 24);
      if ( v99 == 1 )
      {
        eventeye_on( 0, 5780.0f, -2550.0f, -30150.0f, 1330.0f, -1050.0f, -28970.0f, 54);
        flag_on(283);
        flag_on(285);
        ++t->at<u8>(24);
      }
      else if ( v99 >= 1 )
      {
        if ( v99 < 3 )
          return eventeye_on( 0, 5780.0f, -2550.0f, -30150.0f, 1330.0f, -1050.0f, -28970.0f, 54);
      }
      else if ( v99 >= 0 )
      {
        if ( check_flag(371) )
        {
LABEL_337:
          mem<u32>(t->at<u32>(12) + 16) = 1;
          return kill_task(P(t));
        }
        else
        {
          g_plMode = 2;
          g_plStep = 0;
          ++t->at<u8>(24);
        }
      }
      return;
    default:
      return;
  }
}

// 80066EC4 script02_020__FP7task_st
void script02_020(task_st* t) {
    s32 v2 = 0;
    u64 v3 = 0;
    u64 v4 = 0;
    u64 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    u64 v8 = 0;
    u64 v9 = 0;
    s32 v10 = 0;
    u64 v11 = 0;
    s32 v12 = 0;
    u64 v13 = 0;
    u64 v14 = 0;
    s32 v15 = 0;
    u64 v16 = 0;
    u64 v17 = 0;
    u64 v18 = 0;
    u64 v19 = 0;
    s32 v20 = 0;
    u64 v21 = 0;
    u64 v22 = 0;
    s32 v23 = 0;
    u64 v24 = 0;
    u64 v25 = 0;
    u64 v26 = 0;
    s32 v27 = 0;
    u64 v28 = 0;
    u64 v29 = 0;
    s32 v30 = 0;
    u64 v31 = 0;
    u64 v32 = 0;
    s16 v33 = 0;
    u64 v34 = 0;
    s32 v35 = 0;
    u64 v36 = 0;
    u64 v37 = 0;
    s16 v38 = 0;
    u64 v39 = 0;
    s32 v40 = 0;
    u64 v41 = 0;
    u64 v42 = 0;
    s32 v43 = 0;
    s32 v44 = 0;
    u64 v45 = 0;
    u64 v46 = 0;
    u64 v47 = 0;
    u64 v48 = 0;
    s32 v49 = 0;
    u64 v50 = 0;
    u64 v51 = 0;
    u64 v52 = 0;
    u64 v53 = 0;
    u64 v54 = 0;
    u64 v55 = 0;
    u64 v56 = 0;
    u64 v57 = 0;
    u64 v58 = 0;
    u64 v59 = 0;
    s16 v60 = 0;
    u64 v61 = 0;
    u64 v62 = 0;
    u64 v63 = 0;
    s32 v64 = 0;
    u64 v65 = 0;
    s16 v66 = 0;
    u64 v67 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  switch ( mem<u16>(a1 + 40) )
  {
    case '4':
      v2 = (s8)mem<u8>(a1 + 24);
      if ( v2 == 1 )
      {
        v6 = mem<u32>(a1 + 16);
        if ( v6 == 1 )
          goto LABEL_298;
        if ( v6 >= 100 )
          goto LABEL_176;
      }
      else if ( v2 >= 1 )
      {
        if ( v2 < 3 )
        {
          a1 = mem<u32>(a1 + 16);
          if ( a1 == (u32)1 )
          {
            flag_on(369);
            g_areaTimer = 7200;
            flag_off(284);
            flag_off(328);
            flag_off(329);
            flag_off(330);
            flag_off(280);
            flag_off(281);
            flag_off(282);
            flag_on(347);
            mem<u32>(t->at<u32>(12) + 16) = 1;
            kill_task(P(t));
          }
          else if ( (s32)a1 >= 100 )
          {
            goto LABEL_194;
          }
        }
      }
      else if ( v2 >= 0 )
      {
        if ( check_flag(372) )
        {
          t->child_done = 0;
          v3 = name2id("kaiwa11");
          make_kaiwawin(v3, 41, P(t));
          ++t->at<u8>(24);
        }
        else if ( check_flag(626) )
        {
          t->child_done = 0;
          v5 = name2id("kaiwa11");
          make_kaiwawin(v5, 21, P(t));
          ++t->at<u8>(24);
        }
        else
        {
          flag_on(626);
          t->child_done = 0;
          v4 = name2id("kaiwa11");
          make_kaiwawin(v4, 20, P(t));
          t->at<u8>(24) = 2;
        }
      }
      break;
    case '5':
      v7 = (s8)mem<u8>(a1 + 24);
      if ( v7 == 2 )
      {
        eventeye_on( 0, 5580.0f, -8950.0f, -18370.0f, 3300.0f, -9050.0f, -15650.0f, 54);
        a1 = t->child_done;
        if ( a1 == (u32)1 )
        {
          t->at<u8>(25) = -1;
          t->at<u32>(32) = 0;
          ++t->at<u8>(24);
        }
        else if ( (s32)a1 >= 100 )
        {
          goto LABEL_194;
        }
      }
      else if ( v7 >= 2 )
      {
        if ( v7 == 4 )
        {
          eventeye_on( 0, 5580.0f, -8950.0f, -18370.0f, 3300.0f, -9050.0f, -15650.0f, 54);
          a1 = t->at<u32>(32);
          t->at<u32>(32) = a1 + 1;
          if ( (s32)(a1 + 1) > 60 )
          {
            g_plMode = 0;
            g_plStep = 0;
            flag_on(374);
            mem<u32>(t->at<u32>(12) + 16) = 1;
            kill_task(P(t));
          }
        }
        else if ( v7 < 4 )
        {
          eventeye_on( 0, 5580.0f, -8950.0f, -18370.0f, 3300.0f, -9050.0f, -15650.0f, 54);
          a1 = t->at<u32>(32);
          t->at<u32>(32) = a1 + 1;
          if ( (s32)(a1 + 1) > 60 )
          {
            Se_On(0, 50, 0);
            flag_on(354);
            t->at<u32>(32) = 0;
            ++t->at<u8>(24);
          }
        }
      }
      else if ( mem<u8>(a1 + 24) )
      {
        if ( v7 >= 0 )
        {
          eventeye_on( 0, 5580.0f, -8950.0f, -18370.0f, 3300.0f, -9050.0f, -15650.0f, 54);
          a1 = t->at<u32>(32);
          t->at<u32>(32) = a1 + 1;
          if ( (s32)(a1 + 1) > 60 )
          {
            t->child_done = 0;
            v8 = name2id("kaiwa11");
            make_kaiwawin(v8, 29, P(t));
            t->at<u8>(25) = 0x80;
            v9 = name2id("f0b");
            make_npc_face(0, v9, P((char*)&t->at<u8>(25)), P(t->at<u32>(20) + 1), P(t));
            ++t->at<u8>(24);
          }
        }
      }
      else
      {
        if ( check_flag(372) || !check_flag(347) || check_flag(374) )
          goto LABEL_202;
        g_plMode = 2;
        g_plStep = 0;
        Se_On(0, 332, 0);
        t->at<u32>(32) = 0;
        ++t->at<u8>(24);
      }
      break;
    case '6':
      v10 = (s8)mem<u8>(a1 + 24);
      if ( v10 == 1 )
      {
        v6 = mem<u32>(a1 + 16);
        if ( v6 == 1 )
          goto LABEL_298;
        if ( v6 >= 100 )
          goto LABEL_176;
      }
      else if ( v10 >= 1 )
      {
        if ( v10 < 3 )
        {
          v6 = mem<u32>(a1 + 16);
          if ( v6 == 1 )
          {
            mem<u32>(mem<u32>(a1 + 12) + 16) = 2;
            kill_task(P(a1));
          }
          else if ( v6 >= 100 )
          {
            goto LABEL_176;
          }
        }
      }
      else if ( v10 >= 0 )
      {
        if ( check_flag(372) )
        {
          t->child_done = 0;
          v11 = name2id("kaiwa11");
          make_kaiwawin(v11, 39, P(t));
          t->at<u8>(24) = 2;
        }
        else
        {
          flag_on(372);
          mem<u32>(t->at<u32>(12) + 16) = 1;
          kill_task(P(t));
        }
      }
      break;
    case '7':
      v12 = (s8)mem<u8>(a1 + 24);
      if ( v12 == 1 )
      {
        a1 = mem<u32>(a1 + 32);
        t->at<u32>(32) = a1 + 1;
        if ( (s32)(a1 + 1) > 60 )
        {
          v13 = name2id("kaiwa11");
          make_kaiwawin(v13, 33, P(t));
          t->at<u8>(25) = 0x80;
          v14 = name2id("f0b");
          make_npc_face(0, v14, P((char*)&t->at<u8>(25)), P(t->at<u32>(20) + 1), P(t));
          ++t->at<u8>(24);
        }
      }
      else if ( v12 >= 1 )
      {
        if ( v12 < 3 )
        {
          v6 = mem<u32>(a1 + 16);
          if ( v6 == 1 )
            goto LABEL_174;
          if ( v6 >= 100 )
            goto LABEL_176;
        }
      }
      else if ( v12 >= 0 )
      {
        if ( check_flag(372) || !check_flag(347) || check_flag(380) )
          goto LABEL_202;
        flag_on(380);
        g_plMode = 2;
        g_plStep = 0;
        Se_On(0, 332, 0);
        t->at<u32>(32) = 0;
        ++t->at<u8>(24);
      }
      break;
    case '8':
      v15 = (s8)mem<u8>(a1 + 24);
      if ( v15 == 1 )
      {
        a1 = mem<u32>(a1 + 32);
        t->at<u32>(32) = a1 + 1;
        if ( (s32)(a1 + 1) > 60 )
        {
          v16 = name2id("kaiwa11");
          make_kaiwawin(v16, 37, P(t));
          t->at<u8>(25) = 0x80;
          v17 = name2id("f0b");
          make_npc_face(0, v17, P((char*)&t->at<u8>(25)), P(t->at<u32>(20) + 1), P(t));
          ++t->at<u8>(24);
        }
      }
      else if ( v15 >= 1 )
      {
        if ( v15 < 3 )
        {
          v6 = mem<u32>(a1 + 16);
          if ( v6 == 1 )
            goto LABEL_174;
          if ( v6 >= 100 )
            goto LABEL_176;
        }
      }
      else if ( v15 >= 0 )
      {
        if ( check_flag(372) || !check_flag(347) || check_flag(379) )
          goto LABEL_202;
        flag_on(379);
        g_plMode = 2;
        g_plStep = 0;
        t->child_done = 0;
        Se_On(0, 332, 0);
        t->at<u32>(32) = 0;
        ++t->at<u8>(24);
      }
      break;
    case '9':
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v6 = mem<u32>(a1 + 16);
        if ( v6 == 1 )
          goto LABEL_174;
        if ( v6 >= 100 )
          goto LABEL_176;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        if ( check_flag(372) || !check_flag(347) || check_flag(373) )
          goto LABEL_202;
        flag_on(373);
        g_plMode = 2;
        g_plStep = 0;
        t->child_done = 0;
        v18 = name2id("kaiwa11");
        make_kaiwawin(v18, 25, P(t));
        t->at<u8>(25) = 0;
        v19 = name2id("f0b");
        make_npc_face(0, v19, P((char*)&t->at<u8>(25)), P(t->at<u32>(20) + 1), P(t));
        ++t->at<u8>(24);
      }
      break;
    case ':':
      v20 = (s8)mem<u8>(a1 + 24);
      if ( v20 == 1 )
      {
        a1 = mem<u32>(a1 + 32);
        t->at<u32>(32) = a1 + 1;
        if ( (s32)(a1 + 1) > 60 )
        {
          t->child_done = 0;
          v21 = name2id("kaiwa11");
          make_kaiwawin(v21, 26, P(t));
          t->at<u8>(25) = 0x80;
          v22 = name2id("f0b");
          make_npc_face(0, v22, P((char*)&t->at<u8>(25)), P(t->at<u32>(20) + 1), P(t));
          ++t->at<u8>(24);
        }
      }
      else if ( v20 >= 1 )
      {
        if ( v20 < 3 )
        {
          v6 = mem<u32>(a1 + 16);
          if ( v6 == 1 )
            goto LABEL_174;
          if ( v6 >= 100 )
            goto LABEL_176;
        }
      }
      else if ( v20 >= 0 )
      {
        if ( check_flag(372) || !check_flag(347) || check_flag(375) )
          goto LABEL_202;
        flag_on(375);
        g_plMode = 2;
        g_plStep = 0;
        Se_On(0, 332, 0);
        t->at<u32>(32) = 0;
        ++t->at<u8>(24);
      }
      break;
    case ';':
      v23 = (s8)mem<u8>(a1 + 24);
      if ( v23 == 1 )
      {
        a1 = mem<u32>(a1 + 32);
        t->at<u32>(32) = a1 + 1;
        if ( (s32)(a1 + 1) > 60 )
        {
          t->child_done = 0;
          v24 = name2id("kaiwa11");
          make_kaiwawin(v24, 28, P(t));
          t->at<u8>(25) = 0x80;
          v25 = name2id("f0b");
          make_npc_face(0, v25, P((char*)&t->at<u8>(25)), P(t->at<u32>(20) + 1), P(t));
          ++t->at<u8>(24);
        }
      }
      else if ( v23 >= 1 )
      {
        if ( v23 < 3 )
        {
          v6 = mem<u32>(a1 + 16);
          if ( v6 == 1 )
            goto LABEL_174;
          if ( v6 >= 100 )
            goto LABEL_176;
        }
      }
      else if ( v23 >= 0 )
      {
        if ( check_flag(372) || !check_flag(347) || check_flag(376) )
          goto LABEL_202;
        flag_on(376);
        g_plMode = 2;
        g_plStep = 0;
        Se_On(0, 332, 0);
        t->at<u32>(32) = 0;
        ++t->at<u8>(24);
      }
      break;
    case '<':
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v6 = mem<u32>(a1 + 16);
        if ( v6 == 1 )
        {
          g_gameMode = 8;
          g_gameMode2 = 268435465;
          mem<u32>(mem<u32>(mem<u32>(a1 + 12) + 12) + 16) = 1;
          mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
          kill_task(P(a1));
        }
        else if ( v6 >= 100 )
        {
          goto LABEL_176;
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        g_plAnim = 8;
        g_plMode = 7;
        g_plStep = 0;
        mem<u32>(a1 + 16) = 0;
        v26 = name2id("kaiwa11");
        make_kaiwawin(v26, 44, P(t));
        flag_on(290);
        ++t->at<u8>(24);
      }
      break;
    case '=':
      v27 = (s8)mem<u8>(a1 + 24);
      if ( v27 == 1 )
      {
        a1 = mem<u32>(a1 + 32);
        t->at<u32>(32) = a1 + 1;
        if ( (s32)(a1 + 1) > 60 )
        {
          t->child_done = 0;
          v28 = name2id("kaiwa11");
          make_kaiwawin(v28, 35, P(t));
          t->at<u8>(25) = 0x80;
          v29 = name2id("f0b");
          make_npc_face(0, v29, P((char*)&t->at<u8>(25)), P(t->at<u32>(20) + 1), P(t));
          ++t->at<u8>(24);
        }
      }
      else if ( v27 >= 1 )
      {
        if ( v27 < 3 )
        {
          v6 = mem<u32>(a1 + 16);
          if ( v6 == 1 )
            goto LABEL_174;
          if ( v6 >= 100 )
            goto LABEL_176;
        }
      }
      else if ( v27 >= 0 )
      {
        if ( check_flag(372) || !check_flag(347) || check_flag(381) )
          goto LABEL_202;
        flag_on(381);
        g_plMode = 2;
        g_plStep = 0;
        Se_On(0, 332, 0);
        t->at<u32>(32) = 0;
        ++t->at<u8>(24);
      }
      break;
    case '>':
      v30 = (s8)mem<u8>(a1 + 24);
      if ( v30 == 1 )
      {
        a1 = mem<u32>(a1 + 32);
        t->at<u32>(32) = a1 + 1;
        if ( (s32)(a1 + 1) > 60 )
        {
          t->child_done = 0;
          v31 = name2id("kaiwa11");
          make_kaiwawin(v31, 36, P(t));
          t->at<u8>(25) = 0x80;
          v32 = name2id("f0b");
          make_npc_face(0, v32, P((char*)&t->at<u8>(25)), P(t->at<u32>(20) + 1), P(t));
          ++t->at<u8>(24);
        }
      }
      else if ( v30 >= 1 )
      {
        if ( v30 < 3 )
        {
          v6 = mem<u32>(a1 + 16);
          if ( v6 == 1 )
          {
LABEL_174:
            mem<u8>(a1 + 25) = -1;
            g_plMode = 0;
            g_plStep = 0;
            mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
            kill_task(P(a1));
          }
          else if ( v6 >= 100 )
          {
LABEL_176:
            mem<u32>(a1 + 16) = 0;
            v33 = v6 - 100;
            v34 = name2id("kaiwa11");
            make_kaiwawin(v34, v33, P(t));
          }
        }
      }
      else if ( v30 >= 0 )
      {
        if ( check_flag(372) || !check_flag(347) || check_flag(378) )
          goto LABEL_202;
        flag_on(378);
        g_plMode = 2;
        g_plStep = 0;
        Se_On(0, 332, 0);
        t->at<u32>(32) = 0;
        ++t->at<u8>(24);
      }
      break;
    case '?':
      v35 = (s8)mem<u8>(a1 + 24);
      if ( v35 == 2 )
      {
        eventeye_on( 0, -2080.0f, -1450.0f, -6500.0f, 440.0f, -1050.0f, -2380.0f, 54);
        a1 = t->at<u32>(32);
        t->at<u32>(32) = a1 + 1;
        if ( (s32)(a1 + 1) > 60 )
        {
          t->child_done = 0;
          v36 = name2id("kaiwa11");
          make_kaiwawin(v36, 4, P(t));
          t->at<u8>(25) = 0;
          v37 = name2id("ff4");
          make_npc_face(0, v37, P((char*)&t->at<u8>(25)), P(t->at<u32>(20) + 1), P(t));
          ++t->at<u8>(24);
        }
      }
      else if ( v35 >= 2 )
      {
        if ( v35 < 4 )
        {
          eventeye_on( 0, -2080.0f, -1450.0f, -6500.0f, 440.0f, -1050.0f, -2380.0f, 54);
          a1 = t->child_done;
          if ( a1 == (u32)1 )
          {
            flag_off(250);
            flag_off(249);
            flag_off(290);
            g_gameMode = 8;
            g_gameMode2 = 268435460;
            mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
            mem<u32>(t->at<u32>(12) + 16) = 1;
            t->at<u8>(25) = -1;
            kill_task(P(t));
          }
          else if ( (s32)a1 >= 100 )
          {
LABEL_194:
            t->child_done = 0;
            v38 = (u16)a1 - 100;
            v39 = name2id("kaiwa11");
            make_kaiwawin(v39, v38, P(t));
          }
        }
      }
      else if ( mem<u8>(a1 + 24) )
      {
        if ( v35 >= 0 )
        {
          eventeye_on( 0, -2080.0f, -1450.0f, -6500.0f, 440.0f, -1050.0f, -2380.0f, 54);
          a1 = (u32)check_fade();
          if ( !a1 )
          {
            flag_on(251);
            flag_on(252);
            t->at<u32>(32) = 0;
            ++t->at<u8>(24);
          }
        }
      }
      else
      {
        if ( check_flag(370) )
          goto LABEL_202;
        flag_on(370);
        flag_on(238);
        g_plAnim = 8;
        g_plMode = 7;
        g_plStep = 0;
        ++t->at<u8>(24);
      }
      break;
    case '@':
      if ( !mem<u8>(a1 + 24) )
      {
        if ( g_scenario != 10 || check_flag(1209) )
        {
          last_door_flg_on();
          if ( check_flag(348) )
          {
            set_fade_color(0xFFu, 0xFFu, 0xFFu);
            g_gameMode = 7;
            g_gameMode2 = 136531;
          }
          else
          {
            minimap_flag_on2(21, 0);
            flag_on(348);
            pl_add(2);
            mem<u8>(gc<u8>(0x802AF0EC) + 1 * (0)) = 1;
            g_gameMode = 4;
            g_gameMode2 = 16;
            mem<u8>(gc<u8>(0x802AF0ED)) = 1;
            mem<u8>(gc<u8>(0x802AF0F0)) = 1;
            mem<u8>(gc<u8>(0x802AF0F1)) = 1;
            mem<u8>(gc<u8>(0x802AF102)) = 1;
            mem<u8>(gc<u8>(0x802AF103)) = 1;
          }
LABEL_202:
          mem<u32>(t->at<u32>(12) + 16) = 1;
          kill_task(P(t));
        }
        else
        {
          dv_flag_on(P((u32*)&G<s32>(0x804A2BEC)), 36, 300);
          flag_on(1929);
          flag_on(1209);
          g_gameMode = 4;
          g_gameMode2 = 82;
          mem<u32>(t->at<u32>(12) + 16) = 1;
          kill_task(P(t));
        }
      }
      break;
    case 'A':
      v40 = (s8)mem<u8>(a1 + 24);
      if ( v40 == 1 )
      {
        v43 = mem<u32>(a1 + 16);
        if ( v43 == 1 )
        {
          mem<u32>(mem<u32>(a1 + 12) + 16) = 10;
          mem<u32>(a1 + 16) = 0;
          make_shop(P(a1), 1, 0);
          ++t->at<u8>(24);
        }
        else if ( v43 >= 100 )
        {
          goto LABEL_283;
        }
      }
      else if ( v40 >= 1 )
      {
        if ( v40 < 3 && mem<u32>(a1 + 16) == 1 )
          goto LABEL_298;
      }
      else if ( v40 >= 0 )
      {
        mem<u32>(a1 + 16) = 0;
        if ( g_scenario >= 10 )
        {
          v42 = name2id("kaiwa12");
          make_kaiwawin(v42, 460, P(t));
        }
        else
        {
          v41 = name2id("kaiwa12");
          make_kaiwawin(v41, 41, P(t));
        }
        ++t->at<u8>(24);
      }
      break;
    case 'B':
      v44 = (s8)mem<u8>(a1 + 24);
      if ( v44 == 1 )
      {
        v43 = mem<u32>(a1 + 16);
        if ( v43 == 1 )
        {
          mem<u32>(mem<u32>(a1 + 12) + 16) = 10;
          mem<u32>(a1 + 16) = 0;
          make_shop(P(a1), 2, 0);
          ++t->at<u8>(24);
        }
        else if ( v43 >= 100 )
        {
          goto LABEL_283;
        }
      }
      else if ( v44 >= 1 )
      {
        if ( v44 < 3 && mem<u32>(a1 + 16) == 1 )
          goto LABEL_298;
      }
      else if ( v44 >= 0 )
      {
        mem<u32>(a1 + 16) = 0;
        if ( g_scenario >= 10 )
        {
          v46 = name2id("kaiwa12");
          make_kaiwawin(v46, 463, P(t));
        }
        else
        {
          v45 = name2id("kaiwa12");
          make_kaiwawin(v45, 44, P(t));
        }
        ++t->at<u8>(24);
      }
      break;
    case 'C':
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v43 = mem<u32>(a1 + 16);
        if ( v43 == 1 )
        {
          g_gameMode = 5;
          g_gameMode2 = -1;
          mem<u32>(mem<u32>(mem<u32>(a1 + 12) + 12) + 16) = 1;
          mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
          kill_task(P(a1));
        }
        else if ( v43 >= 100 )
        {
          goto LABEL_283;
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        if ( g_scenario >= 10 )
        {
          v48 = name2id("kaiwa12");
          make_kaiwawin(v48, 462, P(t));
        }
        else
        {
          v47 = name2id("kaiwa12");
          make_kaiwawin(v47, 43, P(t));
        }
        ++t->at<u8>(24);
      }
      break;
    case 'D':
      v49 = (s8)mem<u8>(a1 + 24);
      if ( v49 == 1 )
      {
        v43 = mem<u32>(a1 + 16);
        if ( v43 == 1 )
        {
          mem<u32>(mem<u32>(a1 + 12) + 16) = 10;
          mem<u32>(a1 + 16) = 0;
          make_shop(P(a1), 0, 0);
          ++t->at<u8>(24);
        }
        else if ( v43 >= 100 )
        {
          goto LABEL_283;
        }
      }
      else if ( v49 >= 1 )
      {
        if ( v49 < 3 && mem<u32>(a1 + 16) == 1 )
          goto LABEL_298;
      }
      else if ( v49 >= 0 )
      {
        mem<u32>(a1 + 16) = 0;
        if ( g_scenario >= 10 )
        {
          v51 = name2id("kaiwa12");
          make_kaiwawin(v51, 461, P(t));
        }
        else
        {
          v50 = name2id("kaiwa12");
          make_kaiwawin(v50, 42, P(t));
        }
        ++t->at<u8>(24);
      }
      break;
    case 'E':
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v43 = mem<u32>(a1 + 16);
        if ( v43 == 1 )
          goto LABEL_298;
        if ( v43 >= 100 )
        {
LABEL_283:
          mem<u32>(a1 + 16) = 0;
          v60 = v43 - 100;
          v61 = name2id("kaiwa12");
          make_kaiwawin(v61, v60, P(t));
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        switch ( g_scenario )
        {
          case 2:
            if ( check_flag(512) )
            {
              v53 = name2id("kaiwa12");
              make_kaiwawin(v53, 19, P(t));
            }
            else
            {
              flag_on(512);
              v52 = name2id("kaiwa12");
              make_kaiwawin(v52, 18, P(t));
            }
            break;
          case 3:
            if ( check_flag(801) )
            {
              if ( check_flag(514) )
              {
                v57 = name2id("kaiwa12");
                make_kaiwawin(v57, 101, P(t));
              }
              else
              {
                flag_on(514);
                v56 = name2id("kaiwa12");
                make_kaiwawin(v56, 100, P(t));
              }
            }
            else if ( check_flag(513) )
            {
              v55 = name2id("kaiwa12");
              make_kaiwawin(v55, 61, P(t));
            }
            else
            {
              flag_on(513);
              v54 = name2id("kaiwa12");
              make_kaiwawin(v54, 60, P(t));
            }
            break;
          case 8:
            if ( check_flag(515) )
            {
              v59 = name2id("kaiwa12");
              make_kaiwawin(v59, 393, P(t));
            }
            else
            {
              flag_on(515);
              v58 = name2id("kaiwa12");
              make_kaiwawin(v58, 392, P(t));
            }
            break;
          default:
            goto LABEL_298;
        }
        ++t->at<u8>(24);
      }
      break;
    case 'F':
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v64 = mem<u32>(a1 + 16);
        if ( v64 == 1 )
          goto LABEL_298;
        if ( v64 >= 100 )
          goto LABEL_300;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        if ( check_flag(730) )
        {
          v63 = name2id("kaiwa02");
          make_kaiwawin(v63, 148, P(t));
        }
        else
        {
          flag_on(730);
          v62 = name2id("kaiwa02");
          make_kaiwawin(v62, 147, P(t));
        }
        ++t->at<u8>(24);
      }
      break;
    case 'G':
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v64 = mem<u32>(a1 + 16);
        if ( v64 == 1 )
        {
LABEL_298:
          mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
          kill_task(P(a1));
        }
        else if ( v64 >= 100 )
        {
LABEL_300:
          mem<u32>(a1 + 16) = 0;
          v66 = v64 - 100;
          v67 = name2id("kaiwa02");
          make_kaiwawin(v67, v66, P(t));
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        v65 = name2id("kaiwa02");
        make_kaiwawin(v65, 79, P(t));
        ++t->at<u8>(24);
      }
      break;
    default:
      return;
  }
  return;
}

// 800651B0 script02_040__FP7task_st
void script02_040(task_st* t) {
    s32 v2 = 0;
    u64 v3 = 0;
    u64 v4 = 0;
    u64 v5 = 0;
    u64 v6 = 0;
    u64 v7 = 0;
    u64 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    u64 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    u64 v14 = 0;
    u64 v15 = 0;
    u64 v16 = 0;
    u64 v17 = 0;
    u64 v18 = 0;
    s32 v19 = 0;
    s16 v20 = 0;
    u64 v21 = 0;
    u64 v22 = 0;
    u64 v23 = 0;
    u64 v24 = 0;
    u64 v25 = 0;
    u64 v26 = 0;
    u64 v27 = 0;
    u64 v28 = 0;
    u64 v29 = 0;
    u64 v30 = 0;
    s32 v31 = 0;
    u64 v32 = 0;
    u64 v33 = 0;
    u64 v34 = 0;
    u64 v35 = 0;
    u64 v36 = 0;
    u64 v37 = 0;
    u64 v38 = 0;
    u64 v39 = 0;
    u64 v40 = 0;
    u64 v41 = 0;
    u64 v42 = 0;
    u64 v43 = 0;
    u64 v44 = 0;
    u64 v45 = 0;
    u64 v46 = 0;
    u64 v47 = 0;
    u64 v48 = 0;
    u64 v49 = 0;
    u64 v50 = 0;
    u64 v51 = 0;
    u64 v52 = 0;
    u64 v53 = 0;
    u64 v54 = 0;
    u64 v55 = 0;
    u64 v56 = 0;
    u64 v57 = 0;
    u64 v58 = 0;
    u64 v59 = 0;
    u64 v60 = 0;
    u64 v61 = 0;
    u64 v62 = 0;
    u64 v63 = 0;
    u64 v64 = 0;
    u64 v65 = 0;
    u64 v66 = 0;
    u64 v67 = 0;
    u64 v68 = 0;
    u64 v69 = 0;
    u64 v70 = 0;
    u64 v71 = 0;
    s32 v72 = 0;
    u64 v73 = 0;
    u64 v74 = 0;
    u64 v75 = 0;
    u64 v76 = 0;
    u64 v77 = 0;
    u64 v78 = 0;
    u64 v79 = 0;
    u64 v80 = 0;
    u64 v81 = 0;
    u64 v82 = 0;
    u64 v83 = 0;
    u64 v84 = 0;
    u64 v85 = 0;
    u64 v86 = 0;
    u64 v87 = 0;
    u64 v88 = 0;
    u64 v89 = 0;
    u64 v90 = 0;
    s32 v91 = 0;
    s16 v92 = 0;
    u64 v93 = 0;
    u64 v94 = 0;
    u64 v95 = 0;
    u64 v96 = 0;
    u64 v97 = 0;
    u64 v98 = 0;
    u64 v99 = 0;
    u64 v100 = 0;
    u64 v101 = 0;
    u64 v102 = 0;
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
    s16 v113 = 0;
    u64 v114 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  switch ( mem<u16>(a1 + 40) )
  {
    case 'H':
      if ( !mem<u8>(a1 + 24) )
      {
        if ( check_flag(358) )
        {
          a1 = (u32)(gc<u8>(0x803E0000));
          if ( !g_plMode )
          {
            g_plMode = 2;
            g_plStep = 0;
            return;
          }
        }
        else
        {
          flag_off(358);
          mem<u32>(t->at<u32>(12) + 16) = 1;
          return kill_task(P(t));
        }
      }
      return;
    case 'I':
      if ( !mem<u8>(a1 + 24) )
      {
        if ( !check_flag(290) )
          flag_on(290);
        goto LABEL_210;
      }
      return;
    case 'J':
      v2 = (s8)mem<u8>(a1 + 24);
      if ( v2 == 1 )
      {
        v9 = mem<u32>(a1 + 16);
        if ( v9 == 1 )
          goto LABEL_341;
        if ( v9 >= 100 )
        {
          v10 = (s16)(v9 - 100);
          mem<u32>(a1 + 16) = 0;
          if ( v10 == 152 || v10 == 157 )
            ++mem<u8>(a1 + 24);
          goto LABEL_35;
        }
      }
      else if ( v2 >= 1 )
      {
        if ( v2 < 3 )
        {
          v12 = mem<u32>(a1 + 16);
          if ( v12 == 1 )
            goto LABEL_341;
          if ( v12 >= 100 )
            goto LABEL_323;
        }
      }
      else if ( v2 >= 0 )
      {
        mem<u32>(a1 + 16) = 0;
        g_plMode = 2;
        g_plStep = 0;
        if ( g_scenario > 4 )
        {
          if ( check_flag(746) )
          {
            v8 = name2id("kaiwa11");
            make_kaiwawin(v8, 159, P(t));
          }
          else
          {
            v7 = name2id("kaiwa11");
            make_kaiwawin(v7, 155, P(t));
            flag_on(746);
          }
        }
        else if ( check_flag(321) )
        {
          if ( check_flag(746) )
          {
            v4 = name2id("kaiwa11");
            make_kaiwawin(v4, 154, P(t));
          }
          else
          {
            v3 = name2id("kaiwa11");
            make_kaiwawin(v3, 150, P(t));
            flag_on(746);
          }
        }
        else if ( check_flag(908) )
        {
          v6 = name2id("kaiwa11");
          make_kaiwawin(v6, 161, P(t));
        }
        else
        {
          v5 = name2id("kaiwa11");
          make_kaiwawin(v5, 160, P(t));
          flag_on(746);
        }
        ++t->at<u8>(24);
      }
      return;
    case 'K':
      v13 = (s8)mem<u8>(a1 + 24);
      if ( v13 == 2 )
      {
        a1 = mem<u32>(a1 + 32);
        t->at<u32>(32) = a1 + 1;
        if ( (s32)(a1 + 1) > 60 )
        {
          t->child_done = 0;
          v15 = name2id("kaiwa11");
          make_kaiwawin(v15, 48, P(t));
          t->at<u8>(25) = 0x80;
          v16 = name2id("f0b");
          make_npc_face(0, v16, P((char*)&t->at<u8>(25)), P(t->at<u32>(20) + 1), P(t));
          ++t->at<u8>(24);
        }
      }
      else if ( v13 >= 2 )
      {
        if ( v13 < 4 )
        {
          v12 = mem<u32>(a1 + 16);
          if ( v12 == 1 )
          {
            mem<u8>(a1 + 25) = -1;
            g_plMode = 0;
            g_plStep = 0;
            mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
            return kill_task(P(a1));
          }
          else if ( v12 >= 100 )
          {
            goto LABEL_323;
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
            g_areaTimer = 0;
            Stream_Start(1);
            flag_on(355);
            Se_On(0, 332, 0);
            t->at<u32>(32) = 0;
            ++t->at<u8>(24);
          }
          else if ( (s32)a1 >= 100 )
          {
            goto LABEL_294;
          }
        }
      }
      else
      {
        a1 = (u32)check_flag(372);
        if ( a1 )
        {
          a1 = (u32)check_flag(355);
          if ( !a1 )
          {
            a1 = (u32)(gc<u8>(0x803E0000));
            if ( !g_plMode )
            {
              t->child_done = 0;
              v14 = name2id("kaiwa11");
              make_kaiwawin(v14, 38, P(t));
              g_plMode = 2;
              g_plStep = 0;
              ++t->at<u8>(24);
            }
          }
        }
      }
      return;
    case 'L':
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v19 = mem<u32>(a1 + 16);
        if ( v19 == 1 )
          goto LABEL_341;
        if ( v19 >= 100 )
          goto LABEL_68;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        if ( check_flag(398) )
        {
          v18 = name2id("kaiwa02");
          make_kaiwawin(v18, 14, P(t));
        }
        else
        {
          flag_on(398);
          v17 = name2id("kaiwa02");
          make_kaiwawin(v17, 13, P(t));
        }
        ++t->at<u8>(24);
      }
      return;
    case 'M':
      if ( mem<u8>(a1 + 24) != 1 )
      {
        if ( mem<u8>(a1 + 24) )
          return;
        mem<u32>(a1 + 16) = 0;
        if ( g_scenario == 2 )
        {
          if ( check_flag(507) )
          {
            v23 = name2id("kaiwa12");
            make_kaiwawin(v23, 17, P(t));
          }
          else
          {
            flag_on(507);
            v22 = name2id("kaiwa12");
            make_kaiwawin(v22, 16, P(t));
          }
          goto LABEL_92;
        }
        if ( g_scenario != 4 )
        {
          if ( g_scenario == 7 )
          {
            if ( check_flag(510) )
            {
              v28 = name2id("kaiwa12");
              make_kaiwawin(v28, 355, P(t));
            }
            else
            {
              flag_on(510);
              v27 = name2id("kaiwa12");
              make_kaiwawin(v27, 354, P(t));
            }
          }
          else
          {
            if ( g_scenario != 9 )
              goto LABEL_341;
            if ( check_flag(511) )
            {
              v30 = name2id("kaiwa12");
              make_kaiwawin(v30, 435, P(t));
            }
            else
            {
              flag_on(511);
              v29 = name2id("kaiwa12");
              make_kaiwawin(v29, 434, P(t));
            }
          }
          goto LABEL_92;
        }
        if ( check_flag(908) )
        {
          if ( !check_flag(509) )
          {
            flag_on(509);
            v26 = name2id("kaiwa12");
            make_kaiwawin(v26, 132, P(t));
            goto LABEL_92;
          }
        }
        else if ( !check_flag(508) )
        {
          flag_on(508);
          v24 = name2id("kaiwa12");
          make_kaiwawin(v24, 132, P(t));
LABEL_92:
          ++t->at<u8>(24);
          return;
        }
        v25 = name2id("kaiwa12");
        make_kaiwawin(v25, 133, P(t));
        goto LABEL_92;
      }
      v31 = mem<u32>(a1 + 16);
      if ( v31 == 1 )
        goto LABEL_341;
      if ( v31 >= 100 )
        goto LABEL_343;
      return;
    case 'N':
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v31 = mem<u32>(a1 + 16);
        if ( v31 == 1 )
          goto LABEL_341;
        if ( v31 >= 100 )
          goto LABEL_343;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        switch ( g_scenario )
        {
          case 2:
            if ( check_flag(499) )
            {
              v33 = name2id("kaiwa12");
              make_kaiwawin(v33, 15, P(t));
            }
            else
            {
              flag_on(499);
              v32 = name2id("kaiwa12");
              make_kaiwawin(v32, 14, P(t));
            }
            break;
          case 5:
            if ( check_flag(932) )
            {
              if ( check_flag(501) )
              {
                v37 = name2id("kaiwa12");
                make_kaiwawin(v37, 231, P(t));
              }
              else
              {
                flag_on(501);
                v36 = name2id("kaiwa12");
                make_kaiwawin(v36, 230, P(t));
              }
            }
            else if ( check_flag(500) )
            {
              v35 = name2id("kaiwa12");
              make_kaiwawin(v35, 191, P(t));
            }
            else
            {
              flag_on(500);
              v34 = name2id("kaiwa12");
              make_kaiwawin(v34, 190, P(t));
            }
            break;
          case 8:
            if ( check_flag(502) )
            {
              v39 = name2id("kaiwa12");
              make_kaiwawin(v39, 397, P(t));
            }
            else
            {
              flag_on(502);
              v38 = name2id("kaiwa12");
              make_kaiwawin(v38, 396, P(t));
            }
            break;
          case 9:
            if ( check_flag(503) )
            {
              v41 = name2id("kaiwa12");
              make_kaiwawin(v41, 437, P(t));
            }
            else
            {
              flag_on(503);
              v40 = name2id("kaiwa12");
              make_kaiwawin(v40, 436, P(t));
            }
            break;
          case 10:
            if ( check_flag(504) )
            {
              v43 = name2id("kaiwa12");
              make_kaiwawin(v43, 487, P(t));
            }
            else
            {
              flag_on(504);
              v42 = name2id("kaiwa12");
              make_kaiwawin(v42, 486, P(t));
            }
            break;
          default:
            goto LABEL_341;
        }
        ++t->at<u8>(24);
      }
      return;
    case 'O':
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v31 = mem<u32>(a1 + 16);
        if ( v31 == 1 )
          goto LABEL_341;
        if ( v31 >= 100 )
          goto LABEL_343;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        switch ( g_scenario )
        {
          case 3:
            if ( check_flag(572) )
            {
              v45 = name2id("kaiwa12");
              make_kaiwawin(v45, 75, P(t));
            }
            else
            {
              flag_on(572);
              v44 = name2id("kaiwa12");
              make_kaiwawin(v44, 74, P(t));
            }
            break;
          case 6:
            if ( check_flag(965) )
            {
              if ( check_flag(574) )
              {
                v49 = name2id("kaiwa12");
                make_kaiwawin(v49, 323, P(t));
              }
              else
              {
                flag_on(574);
                v48 = name2id("kaiwa12");
                make_kaiwawin(v48, 322, P(t));
              }
            }
            else if ( check_flag(573) )
            {
              v47 = name2id("kaiwa12");
              make_kaiwawin(v47, 283, P(t));
            }
            else
            {
              flag_on(573);
              v46 = name2id("kaiwa12");
              make_kaiwawin(v46, 282, P(t));
            }
            break;
          case 8:
            if ( check_flag(575) )
            {
              v51 = name2id("kaiwa12");
              make_kaiwawin(v51, 406, P(t));
            }
            else
            {
              flag_on(575);
              v50 = name2id("kaiwa12");
              make_kaiwawin(v50, 405, P(t));
            }
            break;
          default:
            goto LABEL_341;
        }
        ++t->at<u8>(24);
      }
      return;
    case 'P':
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v31 = mem<u32>(a1 + 16);
        if ( v31 == 1 )
          goto LABEL_341;
        if ( v31 >= 100 )
          goto LABEL_343;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        switch ( g_scenario )
        {
          case 3:
            if ( check_flag(576) )
            {
              v53 = name2id("kaiwa12");
              make_kaiwawin(v53, 77, P(t));
            }
            else
            {
              flag_on(576);
              v52 = name2id("kaiwa12");
              make_kaiwawin(v52, 76, P(t));
            }
            break;
          case 5:
            if ( check_flag(932) )
            {
              if ( check_flag(578) )
              {
                v57 = name2id("kaiwa12");
                make_kaiwawin(v57, 243, P(t));
              }
              else
              {
                flag_on(578);
                v56 = name2id("kaiwa12");
                make_kaiwawin(v56, 242, P(t));
              }
            }
            else if ( check_flag(577) )
            {
              v55 = name2id("kaiwa12");
              make_kaiwawin(v55, 203, P(t));
            }
            else
            {
              flag_on(577);
              v54 = name2id("kaiwa12");
              make_kaiwawin(v54, 202, P(t));
            }
            break;
          case 7:
            if ( check_flag(578) )
            {
              v59 = name2id("kaiwa12");
              make_kaiwawin(v59, 331, P(t));
            }
            else
            {
              flag_on(578);
              v58 = name2id("kaiwa12");
              make_kaiwawin(v58, 330, P(t));
            }
            break;
          case 9:
            if ( check_flag(579) )
            {
              v61 = name2id("kaiwa12");
              make_kaiwawin(v61, 445, P(t));
            }
            else
            {
              flag_on(579);
              v60 = name2id("kaiwa12");
              make_kaiwawin(v60, 444, P(t));
            }
            break;
          default:
            goto LABEL_341;
        }
        ++t->at<u8>(24);
      }
      return;
    case 'Q':
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v31 = mem<u32>(a1 + 16);
        if ( v31 == 1 )
          goto LABEL_341;
        if ( v31 >= 100 )
          goto LABEL_343;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        switch ( g_scenario )
        {
          case 2:
            if ( check_flag(554) )
            {
              v63 = name2id("kaiwa12");
              make_kaiwawin(v63, 24, P(t));
            }
            else
            {
              flag_on(554);
              v62 = name2id("kaiwa12");
              make_kaiwawin(v62, 23, P(t));
            }
            break;
          case 4:
            if ( check_flag(508) )
            {
              v65 = name2id("kaiwa12");
              make_kaiwawin(v65, 135, P(t));
            }
            else
            {
              flag_on(508);
              v64 = name2id("kaiwa12");
              make_kaiwawin(v64, 134, P(t));
            }
            break;
          case 8:
            if ( check_flag(509) )
            {
              v67 = name2id("kaiwa12");
              make_kaiwawin(v67, 402, P(t));
            }
            else
            {
              flag_on(509);
              v66 = name2id("kaiwa12");
              make_kaiwawin(v66, 401, P(t));
            }
            break;
          default:
            goto LABEL_341;
        }
        ++t->at<u8>(24);
      }
      return;
    case 'R':
      if ( !mem<u8>(a1 + 24) )
      {
        last_door_flg_on();
        Stream_FadeOut_Stereo(2500);
        g_gameMode = 7;
        g_gameMode2 = 137539;
        return kill_task(P(t));
      }
      return;
    case 'S':
      if ( !mem<u8>(a1 + 24) )
      {
        if ( check_flag(341) )
          goto LABEL_210;
        a1 = (u32)(u8)g_plMode;
        if ( !g_plMode || g_plMode == 1 )
        {
          flag_on(341);
          g_gameMode = 0;
          g_gameMode2 = 2;
          mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
          mem<u32>(t->at<u32>(12) + 16) = 1;
          return kill_task(P(t));
        }
      }
      return;
    case 'T':
      if ( !mem<u8>(a1 + 24) )
      {
        if ( !check_flag(369) )
        {
          g_plMode = 2;
          g_plStep = 0;
          flag_on(284);
        }
        goto LABEL_210;
      }
      return;
    case 'U':
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v12 = mem<u32>(a1 + 16);
        if ( v12 == 1 )
        {
          g_gameMode = 8;
          g_gameMode2 = 268435462;
          mem<u32>(mem<u32>(mem<u32>(a1 + 12) + 12) + 16) = 1;
          mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
          return kill_task(P(a1));
        }
        else if ( v12 >= 100 )
        {
          goto LABEL_323;
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        if ( check_flag(360) || !check_flag(347) )
          goto LABEL_210;
        flag_on(360);
        g_plAnim = 8;
        g_plMode = 7;
        g_plStep = 0;
        t->child_done = 0;
        v68 = name2id("kaiwa11");
        make_kaiwawin(v68, 27, P(t));
        ++t->at<u8>(24);
      }
      return;
    case 'V':
      if ( mem<u8>(a1 + 24) == 1 )
      {
        a1 = mem<u32>(a1 + 16);
        if ( a1 == (u32)1 )
        {
          g_gameMode = 8;
          g_gameMode2 = 268435463;
          mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
          mem<u32>(t->at<u32>(12) + 16) = 1;
          flag_on(280);
          flag_on(281);
          return kill_task(P(t));
        }
        else if ( (s32)a1 >= 100 )
        {
          goto LABEL_294;
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        if ( check_flag(361) || !check_flag(347) )
        {
LABEL_210:
          mem<u32>(t->at<u32>(12) + 16) = 1;
          return kill_task(P(t));
        }
        else
        {
          flag_on(361);
          g_plAnim = 8;
          g_plMode = 7;
          g_plStep = 0;
          t->child_done = 0;
          v69 = name2id("kaiwa11");
          make_kaiwawin(v69, 32, P(t));
          ++t->at<u8>(24);
        }
      }
      return;
    case 'W':
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v19 = mem<u32>(a1 + 16);
        if ( v19 == 1 )
          goto LABEL_341;
        if ( v19 >= 100 )
        {
LABEL_68:
          mem<u32>(a1 + 16) = 0;
          v20 = v19 - 100;
          v21 = name2id("kaiwa02");
          return make_kaiwawin(v21, v20, P(t));
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        if ( check_flag(401) )
        {
          v71 = name2id("kaiwa02");
          make_kaiwawin(v71, 18, P(t));
        }
        else
        {
          flag_on(401);
          v70 = name2id("kaiwa02");
          make_kaiwawin(v70, 17, P(t));
        }
        ++t->at<u8>(24);
      }
      return;
    case 'Y':
      v72 = (s8)mem<u8>(a1 + 24);
      if ( v72 == 2 )
      {
        a1 = mem<u32>(a1 + 16);
        if ( a1 == (u32)1 )
        {
          flag_off(385);
          flag_off(386);
          flag_off(387);
          flag_off(388);
          flag_off(389);
          flag_off(390);
          flag_off(391);
          flag_off(392);
          flag_on(358);
          flag_off(359);
          g_gameMode2 = 137042;
          mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
          mem<u32>(t->at<u32>(12) + 16) = 1;
          ++t->at<u8>(24);
        }
        else if ( (s32)a1 >= 100 )
        {
LABEL_294:
          t->child_done = 0;
          v92 = (u16)a1 - 100;
          v93 = name2id("kaiwa11");
          return make_kaiwawin(v93, v92, P(t));
        }
      }
      else if ( v72 < 2 )
      {
        if ( mem<u8>(a1 + 24) )
        {
          if ( v72 >= 0 )
          {
            v91 = mem<u32>(a1 + 16);
            if ( v91 == 1 )
              goto LABEL_341;
            if ( v91 >= 100 )
            {
              v10 = (s16)(v91 - 100);
              mem<u32>(a1 + 16) = 0;
              if ( v10 == 52 || v10 == 56 )
                ++mem<u8>(a1 + 24);
LABEL_35:
              v11 = name2id("kaiwa11");
              return make_kaiwawin(v11, v10, P(t));
            }
          }
        }
        else
        {
          mem<u32>(a1 + 16) = 0;
          switch ( g_scenario )
          {
            case 3:
              if ( check_flag(801) )
              {
                v74 = name2id("kaiwa11");
                make_kaiwawin(v74, 54, P(t));
              }
              else
              {
                v73 = name2id("kaiwa11");
                make_kaiwawin(v73, 50, P(t));
              }
              break;
            case 4:
              if ( check_flag(908) )
              {
                v77 = name2id("kaiwa11");
                make_kaiwawin(v77, 60, P(t));
              }
              else if ( check_flag(716) )
              {
                v76 = name2id("kaiwa11");
                make_kaiwawin(v76, 59, P(t));
              }
              else
              {
                flag_on(716);
                v75 = name2id("kaiwa11");
                make_kaiwawin(v75, 58, P(t));
              }
              break;
            case 5:
              if ( check_flag(932) )
              {
                if ( check_flag(934) )
                {
                  v80 = name2id("kaiwa11");
                  make_kaiwawin(v80, 63, P(t));
                }
                else
                {
                  v79 = name2id("kaiwa11");
                  make_kaiwawin(v79, 62, P(t));
                }
              }
              else
              {
                v78 = name2id("kaiwa11");
                make_kaiwawin(v78, 61, P(t));
              }
              break;
            case 6:
              if ( check_flag(965) )
              {
                v82 = name2id("kaiwa11");
                make_kaiwawin(v82, 65, P(t));
              }
              else
              {
                v81 = name2id("kaiwa11");
                make_kaiwawin(v81, 64, P(t));
              }
              break;
            case 7:
              v83 = name2id("kaiwa11");
              make_kaiwawin(v83, 66, P(t));
              break;
            case 8:
              v84 = name2id("kaiwa11");
              make_kaiwawin(v84, 67, P(t));
              break;
            case 9:
              if ( check_flag(1146) )
              {
                if ( check_flag(717) )
                {
                  v87 = name2id("kaiwa11");
                  make_kaiwawin(v87, 70, P(t));
                }
                else
                {
                  flag_on(717);
                  v86 = name2id("kaiwa11");
                  make_kaiwawin(v86, 69, P(t));
                }
              }
              else
              {
                v85 = name2id("kaiwa11");
                make_kaiwawin(v85, 68, P(t));
              }
              break;
            case 10:
              if ( check_flag(718) )
              {
                if ( check_flag(719) )
                {
                  v90 = name2id("kaiwa11");
                  make_kaiwawin(v90, 73, P(t));
                }
                else
                {
                  flag_on(719);
                  v89 = name2id("kaiwa11");
                  make_kaiwawin(v89, 72, P(t));
                }
              }
              else
              {
                flag_on(718);
                v88 = name2id("kaiwa11");
                make_kaiwawin(v88, 71, P(t));
              }
              break;
            default:
              goto LABEL_341;
          }
          ++t->at<u8>(24);
        }
      }
      return;
    case 'Z':
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v12 = mem<u32>(a1 + 16);
        if ( v12 == 1 )
          goto LABEL_341;
        if ( v12 >= 100 )
        {
LABEL_323:
          mem<u32>(a1 + 16) = 0;
          v105 = v12 - 100;
          v106 = name2id("kaiwa11");
          return make_kaiwawin(v106, v105, P(t));
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        switch ( g_scenario )
        {
          case 3:
            if ( check_flag(801) )
            {
              if ( check_flag(701) )
              {
                v97 = name2id("kaiwa11");
                make_kaiwawin(v97, 203, P(t));
              }
              else
              {
                flag_on(701);
                v96 = name2id("kaiwa11");
                make_kaiwawin(v96, 202, P(t));
              }
            }
            else if ( check_flag(700) )
            {
              v95 = name2id("kaiwa11");
              make_kaiwawin(v95, 201, P(t));
            }
            else
            {
              flag_on(700);
              v94 = name2id("kaiwa11");
              make_kaiwawin(v94, 200, P(t));
            }
            break;
          case 4:
            if ( check_flag(908) )
            {
              v99 = name2id("kaiwa11");
              make_kaiwawin(v99, 205, P(t));
            }
            else
            {
              v98 = name2id("kaiwa11");
              make_kaiwawin(v98, 204, P(t));
            }
            break;
          case 5:
            if ( check_flag(932) )
            {
              v101 = name2id("kaiwa11");
              make_kaiwawin(v101, 207, P(t));
            }
            else
            {
              v100 = name2id("kaiwa11");
              make_kaiwawin(v100, 206, P(t));
            }
            break;
          case 6:
            if ( check_flag(965) )
            {
              v104 = name2id("kaiwa11");
              make_kaiwawin(v104, 210, P(t));
            }
            else if ( check_flag(702) )
            {
              v103 = name2id("kaiwa11");
              make_kaiwawin(v103, 209, P(t));
            }
            else
            {
              flag_on(702);
              v102 = name2id("kaiwa11");
              make_kaiwawin(v102, 208, P(t));
            }
            break;
          default:
            goto LABEL_341;
        }
        ++t->at<u8>(24);
      }
      return;
    case '[':
      if ( mem<u8>(a1 + 24) != 1 )
      {
        if ( mem<u8>(a1 + 24) )
          return;
        mem<u32>(a1 + 16) = 0;
        if ( g_scenario == 2 )
        {
          if ( check_flag(556) )
          {
            v108 = name2id("kaiwa12");
            make_kaiwawin(v108, 26, P(t));
          }
          else
          {
            flag_on(556);
            v107 = name2id("kaiwa12");
            make_kaiwawin(v107, 25, P(t));
          }
LABEL_339:
          ++t->at<u8>(24);
          return;
        }
        if ( g_scenario == 6 )
        {
          if ( check_flag(965) )
          {
            if ( check_flag(558) )
            {
              v112 = name2id("kaiwa12");
              make_kaiwawin(v112, 325, P(t));
            }
            else
            {
              flag_on(558);
              v111 = name2id("kaiwa12");
              make_kaiwawin(v111, 324, P(t));
            }
          }
          else if ( check_flag(557) )
          {
            v110 = name2id("kaiwa12");
            make_kaiwawin(v110, 285, P(t));
          }
          else
          {
            flag_on(557);
            v109 = name2id("kaiwa12");
            make_kaiwawin(v109, 284, P(t));
          }
          goto LABEL_339;
        }
        goto LABEL_341;
      }
      v31 = mem<u32>(a1 + 16);
      if ( v31 == 1 )
      {
LABEL_341:
        mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
        return kill_task(P(a1));
      }
      if ( v31 >= 100 )
      {
LABEL_343:
        mem<u32>(a1 + 16) = 0;
        v113 = v31 - 100;
        v114 = name2id("kaiwa12");
        return make_kaiwawin(v114, v113, P(t));
      }
      return;
    default:
      return;
  }
}

// 800634E4 script02_060__FP7task_st
void script02_060(task_st* t) {
    u64 v2 = 0;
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
    u64 v15 = 0;
    u64 v16 = 0;
    u64 v17 = 0;
    u64 v18 = 0;
    s32 v19 = 0;
    u64 v20 = 0;
    u64 v21 = 0;
    u64 v22 = 0;
    u64 v23 = 0;
    u64 v24 = 0;
    u64 v25 = 0;
    u64 v26 = 0;
    u64 v27 = 0;
    u64 v28 = 0;
    u64 v29 = 0;
    s32 v30 = 0;
    u64 v31 = 0;
    u64 v32 = 0;
    u64 v33 = 0;
    u64 v34 = 0;
    u64 v35 = 0;
    u64 v36 = 0;
    s16 v37 = 0;
    u64 v38 = 0;
    u64 v39 = 0;
    s32 v40 = 0;
    s16 v41 = 0;
    u64 v42 = 0;
    u64 v43 = 0;
    u64 v44 = 0;
    u64 v45 = 0;
    u64 v46 = 0;
    u64 v47 = 0;
    u64 v48 = 0;
    u64 v49 = 0;
    u64 v50 = 0;
    u64 v51 = 0;
    u64 v52 = 0;
    u64 v53 = 0;
    u64 v54 = 0;
    u64 v55 = 0;
    u64 v56 = 0;
    u64 v57 = 0;
    s32 v58 = 0;
    u64 v59 = 0;
    u64 v60 = 0;
    u64 v61 = 0;
    u64 v62 = 0;
    u64 v63 = 0;
    u64 v64 = 0;
    u64 v65 = 0;
    u64 v66 = 0;
    u64 v67 = 0;
    u64 v68 = 0;
    u64 v69 = 0;
    u64 v70 = 0;
    u64 v71 = 0;
    u64 v72 = 0;
    u64 v73 = 0;
    u64 v74 = 0;
    u64 v75 = 0;
    u64 v76 = 0;
    u64 v77 = 0;
    u64 v78 = 0;
    u64 v79 = 0;
    u64 v80 = 0;
    u64 v81 = 0;
    u64 v82 = 0;
    u64 v83 = 0;
    u64 v84 = 0;
    u64 v85 = 0;
    u64 v86 = 0;
    u64 v87 = 0;
    u64 v88 = 0;
    u64 v89 = 0;
    u64 v90 = 0;
    u64 v91 = 0;
    u64 v92 = 0;
    u64 v93 = 0;
    u64 v94 = 0;
    u64 v95 = 0;
    u64 v96 = 0;
    u64 v97 = 0;
    u64 v98 = 0;
    u64 v99 = 0;
    u64 v100 = 0;
    u64 v101 = 0;
    u64 v102 = 0;
    u64 v103 = 0;
    u64 v104 = 0;
    u64 v105 = 0;
    s32 v106 = 0;
    u64 v107 = 0;
    u64 v108 = 0;
    u64 v109 = 0;
    s16 v110 = 0;
    u64 v111 = 0;
    s32 v112 = 0;
    s32 v113 = 0;
    u64 v114 = 0;
    u64 v115 = 0;
    u64 v116 = 0;
    s32 v117 = 0;
    s32 v118 = 0;
    u64 v119 = 0;
    s32 v120 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  switch ( mem<u16>(a1 + 40) )
  {
    case '\\':
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v19 = mem<u32>(a1 + 16);
        if ( v19 == 1 )
          goto LABEL_340;
        if ( v19 >= 100 )
          goto LABEL_108;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        switch ( g_scenario )
        {
          case 2:
            if ( check_flag(559) )
            {
              v3 = name2id("kaiwa12");
              make_kaiwawin(v3, 28, P(t));
            }
            else
            {
              flag_on(559);
              v2 = name2id("kaiwa12");
              make_kaiwawin(v2, 27, P(t));
            }
            break;
          case 3:
            if ( check_flag(560) )
            {
              v5 = name2id("kaiwa12");
              make_kaiwawin(v5, 73, P(t));
            }
            else
            {
              flag_on(560);
              v4 = name2id("kaiwa12");
              make_kaiwawin(v4, 72, P(t));
            }
            break;
          case 4:
            if ( check_flag(561) )
            {
              v7 = name2id("kaiwa12");
              make_kaiwawin(v7, 139, P(t));
            }
            else
            {
              flag_on(561);
              v6 = name2id("kaiwa12");
              make_kaiwawin(v6, 138, P(t));
            }
            break;
          case 6:
            if ( check_flag(965) )
            {
              if ( check_flag(563) )
              {
                v11 = name2id("kaiwa12");
                make_kaiwawin(v11, 321, P(t));
              }
              else
              {
                flag_on(563);
                v10 = name2id("kaiwa12");
                make_kaiwawin(v10, 320, P(t));
              }
            }
            else if ( check_flag(562) )
            {
              v9 = name2id("kaiwa12");
              make_kaiwawin(v9, 281, P(t));
            }
            else
            {
              flag_on(562);
              v8 = name2id("kaiwa12");
              make_kaiwawin(v8, 280, P(t));
            }
            break;
          case 7:
            if ( check_flag(564) )
            {
              v13 = name2id("kaiwa12");
              make_kaiwawin(v13, 361, P(t));
            }
            else
            {
              flag_on(564);
              v12 = name2id("kaiwa12");
              make_kaiwawin(v12, 360, P(t));
            }
            break;
          case 8:
            v14 = name2id("kaiwa12");
            make_kaiwawin(v14, 400, P(t));
            break;
          case 9:
            if ( check_flag(565) )
            {
              v16 = name2id("kaiwa12");
              make_kaiwawin(v16, 441, P(t));
            }
            else
            {
              flag_on(565);
              v15 = name2id("kaiwa12");
              make_kaiwawin(v15, 440, P(t));
            }
            break;
          case 10:
            if ( check_flag(566) )
            {
              v18 = name2id("kaiwa12");
              make_kaiwawin(v18, 491, P(t));
            }
            else
            {
              flag_on(566);
              v17 = name2id("kaiwa12");
              make_kaiwawin(v17, 490, P(t));
            }
            break;
          default:
            goto LABEL_340;
        }
        ++t->at<u8>(24);
      }
      return;
    case ']':
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v19 = mem<u32>(a1 + 16);
        if ( v19 == 1 )
          goto LABEL_340;
        if ( v19 >= 100 )
          goto LABEL_108;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        switch ( g_scenario )
        {
          case 3:
            if ( check_flag(567) )
            {
              v21 = name2id("kaiwa12");
              make_kaiwawin(v21, 71, P(t));
            }
            else
            {
              flag_on(567);
              v20 = name2id("kaiwa12");
              make_kaiwawin(v20, 70, P(t));
            }
            break;
          case 7:
            if ( check_flag(568) )
            {
              v23 = name2id("kaiwa12");
              make_kaiwawin(v23, 363, P(t));
            }
            else
            {
              flag_on(560);
              v22 = name2id("kaiwa12");
              make_kaiwawin(v22, 362, P(t));
            }
            break;
          case 9:
            if ( check_flag(569) )
            {
              v25 = name2id("kaiwa12");
              make_kaiwawin(v25, 443, P(t));
            }
            else
            {
              flag_on(569);
              v24 = name2id("kaiwa12");
              make_kaiwawin(v24, 442, P(t));
            }
            break;
          case 10:
            if ( check_flag(570) )
            {
              v27 = name2id("kaiwa12");
              make_kaiwawin(v27, 493, P(t));
            }
            else
            {
              flag_on(570);
              v26 = name2id("kaiwa12");
              make_kaiwawin(v26, 492, P(t));
            }
            break;
          default:
            goto LABEL_340;
        }
        ++t->at<u8>(24);
      }
      return;
    case '^':
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v19 = mem<u32>(a1 + 16);
        if ( v19 == 1 )
          goto LABEL_340;
        if ( v19 >= 100 )
          goto LABEL_108;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        if ( g_scenario != 10 )
          goto LABEL_340;
        if ( check_flag(571) )
        {
          v29 = name2id("kaiwa12");
          make_kaiwawin(v29, 497, P(t));
        }
        else
        {
          flag_on(571);
          v28 = name2id("kaiwa12");
          make_kaiwawin(v28, 496, P(t));
        }
        ++t->at<u8>(24);
      }
      return;
    case '_':
      v30 = (s8)mem<u8>(a1 + 24);
      if ( v30 == 1 )
      {
        v19 = mem<u32>(a1 + 16);
        if ( v19 == 1 )
        {
          mem<u32>(mem<u32>(a1 + 12) + 16) = 10;
          mem<u32>(a1 + 16) = 0;
          make_shop(P(a1), 3, 0);
          ++t->at<u8>(24);
        }
        else if ( v19 >= 100 )
        {
          goto LABEL_108;
        }
      }
      else if ( v30 >= 1 )
      {
        if ( v30 < 3 && mem<u32>(a1 + 16) == 1 )
          goto LABEL_340;
      }
      else if ( v30 >= 0 )
      {
        mem<u32>(a1 + 16) = 0;
        if ( g_scenario >= 10 )
        {
          v32 = name2id("kaiwa12");
          make_kaiwawin(v32, 464, P(t));
        }
        else
        {
          v31 = name2id("kaiwa12");
          make_kaiwawin(v31, 45, P(t));
        }
        ++t->at<u8>(24);
      }
      return;
    case '`':
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v19 = mem<u32>(a1 + 16);
        if ( v19 == 1 )
          goto LABEL_340;
        if ( v19 >= 100 )
        {
LABEL_108:
          mem<u32>(a1 + 16) = 0;
          v37 = v19 - 100;
          v38 = name2id("kaiwa12");
          return make_kaiwawin(v38, v37, P(t));
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        if ( g_scenario != 3 )
          goto LABEL_340;
        if ( check_flag(801) )
        {
          if ( check_flag(474) )
          {
            v36 = name2id("kaiwa12");
            make_kaiwawin(v36, 93, P(t));
          }
          else
          {
            flag_on(474);
            v35 = name2id("kaiwa12");
            make_kaiwawin(v35, 92, P(t));
          }
        }
        else if ( check_flag(473) )
        {
          v34 = name2id("kaiwa12");
          make_kaiwawin(v34, 53, P(t));
        }
        else
        {
          flag_on(473);
          v33 = name2id("kaiwa12");
          make_kaiwawin(v33, 52, P(t));
        }
        ++t->at<u8>(24);
      }
      return;
    case 'a':
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v40 = mem<u32>(a1 + 16);
        if ( v40 == 1 )
          goto LABEL_340;
        if ( v40 >= 100 )
        {
          mem<u32>(a1 + 16) = 0;
          v41 = v40 - 100;
          v42 = name2id("kaiwa02");
          return make_kaiwawin(v42, v41, P(t));
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        v39 = name2id("kaiwa02");
        make_kaiwawin(v39, 4, P(t));
        ++t->at<u8>(24);
      }
      return;
    case 'b':
      if ( !mem<u8>(a1 + 24) )
      {
        mem<u8>(gc<u8>(0x802AF100)) = 1;
        mem<u8>(gc<u8>(0x802AF101)) = 1;
        mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
        return kill_task(P(a1));
      }
      return;
    case 'c':
      if ( !mem<u8>(a1 + 24) )
      {
        mem<u8>(gc<u8>(0x802AF0EC) + 1 * (0)) = 3;
        mem<u8>(gc<u8>(0x802AF0ED)) = 0;
        mem<u8>(gc<u8>(0x802AF0F0)) = 4;
        mem<u8>(gc<u8>(0x802AF0F1)) = 0;
        mem<u8>(gc<u8>(0x802AF100)) = 3;
        mem<u8>(gc<u8>(0x802AF101)) = 0;
        mem<u8>(gc<u8>(0x802AF102)) = 5;
        mem<u8>(gc<u8>(0x802AF103)) = 0;
        mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
        return kill_task(P(a1));
      }
      return;
    case 'd':
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v58 = mem<u32>(a1 + 16);
        if ( v58 == 1 )
          goto LABEL_340;
        if ( v58 >= 100 )
          goto LABEL_302;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        switch ( g_scenario )
        {
          case 5:
            if ( check_flag(932) )
            {
              v45 = name2id("kaiwa11");
              make_kaiwawin(v45, 352, P(t));
            }
            else if ( check_flag(704) )
            {
              v44 = name2id("kaiwa11");
              make_kaiwawin(v44, 351, P(t));
            }
            else
            {
              flag_on(704);
              v43 = name2id("kaiwa11");
              make_kaiwawin(v43, 350, P(t));
            }
            break;
          case 6:
            if ( check_flag(965) )
            {
              if ( check_flag(706) )
              {
                v49 = name2id("kaiwa11");
                make_kaiwawin(v49, 356, P(t));
              }
              else
              {
                flag_on(706);
                v48 = name2id("kaiwa11");
                make_kaiwawin(v48, 355, P(t));
              }
            }
            else if ( check_flag(705) )
            {
              v47 = name2id("kaiwa11");
              make_kaiwawin(v47, 354, P(t));
            }
            else
            {
              flag_on(705);
              v46 = name2id("kaiwa11");
              make_kaiwawin(v46, 353, P(t));
            }
            break;
          case 7:
            if ( check_flag(707) )
            {
              v51 = name2id("kaiwa11");
              make_kaiwawin(v51, 358, P(t));
            }
            else
            {
              flag_on(707);
              v50 = name2id("kaiwa11");
              make_kaiwawin(v50, 357, P(t));
            }
            break;
          case 8:
            if ( check_flag(708) )
            {
              v53 = name2id("kaiwa11");
              make_kaiwawin(v53, 360, P(t));
            }
            else
            {
              flag_on(708);
              v52 = name2id("kaiwa11");
              make_kaiwawin(v52, 359, P(t));
            }
            break;
          case 9:
            if ( check_flag(1146) )
            {
              v56 = name2id("kaiwa11");
              make_kaiwawin(v56, 365, P(t));
            }
            else if ( check_flag(709) )
            {
              v55 = name2id("kaiwa11");
              make_kaiwawin(v55, 364, P(t));
            }
            else
            {
              flag_on(709);
              v54 = name2id("kaiwa11");
              make_kaiwawin(v54, 363, P(t));
            }
            break;
          case 10:
            v57 = name2id("kaiwa11");
            make_kaiwawin(v57, 366, P(t));
            break;
          default:
            goto LABEL_340;
        }
        ++t->at<u8>(24);
      }
      return;
    case 'e':
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v58 = mem<u32>(a1 + 16);
        if ( v58 == 1 )
          goto LABEL_340;
        if ( v58 >= 100 )
          goto LABEL_302;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        switch ( g_scenario )
        {
          case 4:
            if ( check_flag(690) )
            {
              v60 = name2id("kaiwa11");
              make_kaiwawin(v60, 301, P(t));
            }
            else
            {
              flag_on(690);
              v59 = name2id("kaiwa11");
              make_kaiwawin(v59, 300, P(t));
            }
            break;
          case 5:
            if ( check_flag(932) )
            {
              if ( check_flag(692) )
              {
                v64 = name2id("kaiwa11");
                make_kaiwawin(v64, 305, P(t));
              }
              else
              {
                flag_on(692);
                v63 = name2id("kaiwa11");
                make_kaiwawin(v63, 304, P(t));
              }
            }
            else if ( check_flag(691) )
            {
              v62 = name2id("kaiwa11");
              make_kaiwawin(v62, 303, P(t));
            }
            else
            {
              flag_on(691);
              v61 = name2id("kaiwa11");
              make_kaiwawin(v61, 302, P(t));
            }
            break;
          case 6:
            if ( check_flag(965) )
            {
              v67 = name2id("kaiwa11");
              make_kaiwawin(v67, 308, P(t));
            }
            else if ( check_flag(693) )
            {
              v66 = name2id("kaiwa11");
              make_kaiwawin(v66, 307, P(t));
            }
            else
            {
              flag_on(693);
              v65 = name2id("kaiwa11");
              make_kaiwawin(v65, 306, P(t));
            }
            break;
          case 7:
            if ( check_flag(695) )
            {
              v69 = name2id("kaiwa11");
              make_kaiwawin(v69, 310, P(t));
            }
            else
            {
              flag_on(695);
              v68 = name2id("kaiwa11");
              make_kaiwawin(v68, 309, P(t));
            }
            break;
          case 8:
            if ( check_flag(696) )
            {
              v71 = name2id("kaiwa11");
              make_kaiwawin(v71, 312, P(t));
            }
            else
            {
              flag_on(696);
              v70 = name2id("kaiwa11");
              make_kaiwawin(v70, 311, P(t));
            }
            break;
          case 9:
            if ( check_flag(1146) )
            {
              if ( check_flag(698) )
              {
                v75 = name2id("kaiwa11");
                make_kaiwawin(v75, 316, P(t));
              }
              else
              {
                flag_on(698);
                v74 = name2id("kaiwa11");
                make_kaiwawin(v74, 315, P(t));
              }
            }
            else if ( check_flag(697) )
            {
              v73 = name2id("kaiwa11");
              make_kaiwawin(v73, 314, P(t));
            }
            else
            {
              flag_on(697);
              v72 = name2id("kaiwa11");
              make_kaiwawin(v72, 313, P(t));
            }
            break;
          case 10:
            if ( check_flag(699) )
            {
              v77 = name2id("kaiwa11");
              make_kaiwawin(v77, 318, P(t));
            }
            else
            {
              flag_on(699);
              v76 = name2id("kaiwa11");
              make_kaiwawin(v76, 317, P(t));
            }
            break;
          default:
            goto LABEL_340;
        }
        ++t->at<u8>(24);
      }
      return;
    case 'f':
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v58 = mem<u32>(a1 + 16);
        if ( v58 == 1 )
          goto LABEL_340;
        if ( v58 >= 100 )
          goto LABEL_302;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        switch ( g_scenario )
        {
          case 6:
            if ( check_flag(737) )
            {
              v79 = name2id("kaiwa11");
              make_kaiwawin(v79, 402, P(t));
            }
            else
            {
              flag_on(737);
              v78 = name2id("kaiwa11");
              make_kaiwawin(v78, 401, P(t));
            }
            break;
          case 7:
            if ( check_flag(738) )
            {
              v81 = name2id("kaiwa11");
              make_kaiwawin(v81, 405, P(t));
            }
            else
            {
              flag_on(738);
              v80 = name2id("kaiwa11");
              make_kaiwawin(v80, 404, P(t));
            }
            break;
          case 8:
            if ( check_flag(739) )
            {
              v83 = name2id("kaiwa11");
              make_kaiwawin(v83, 407, P(t));
            }
            else
            {
              flag_on(739);
              v82 = name2id("kaiwa11");
              make_kaiwawin(v82, 406, P(t));
            }
            break;
          case 9:
            if ( check_flag(1146) )
            {
              if ( check_flag(741) )
              {
                v87 = name2id("kaiwa11");
                make_kaiwawin(v87, 413, P(t));
              }
              else
              {
                flag_on(741);
                v86 = name2id("kaiwa11");
                make_kaiwawin(v86, 412, P(t));
              }
            }
            else if ( check_flag(740) )
            {
              v85 = name2id("kaiwa11");
              make_kaiwawin(v85, 411, P(t));
            }
            else
            {
              flag_on(740);
              v84 = name2id("kaiwa11");
              make_kaiwawin(v84, 410, P(t));
            }
            break;
          case 10:
            if ( check_flag(732) )
            {
              v89 = name2id("kaiwa11");
              make_kaiwawin(v89, 415, P(t));
            }
            else
            {
              flag_on(732);
              v88 = name2id("kaiwa11");
              make_kaiwawin(v88, 414, P(t));
            }
            break;
          default:
            goto LABEL_340;
        }
        ++t->at<u8>(24);
      }
      return;
    case 'g':
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v58 = mem<u32>(a1 + 16);
        if ( v58 == 1 )
          goto LABEL_340;
        if ( v58 >= 100 )
          goto LABEL_302;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        switch ( g_scenario )
        {
          case 5:
            if ( check_flag(720) )
            {
              v91 = name2id("kaiwa11");
              make_kaiwawin(v91, 451, P(t));
            }
            else
            {
              flag_on(720);
              v90 = name2id("kaiwa11");
              make_kaiwawin(v90, 450, P(t));
            }
            break;
          case 6:
            if ( check_flag(965) )
            {
              if ( check_flag(722) )
              {
                v95 = name2id("kaiwa11");
                make_kaiwawin(v95, 457, P(t));
              }
              else
              {
                flag_on(722);
                v94 = name2id("kaiwa11");
                make_kaiwawin(v94, 456, P(t));
              }
            }
            else if ( check_flag(721) )
            {
              v93 = name2id("kaiwa11");
              make_kaiwawin(v93, 455, P(t));
            }
            else
            {
              flag_on(721);
              v92 = name2id("kaiwa11");
              make_kaiwawin(v92, 454, P(t));
            }
            break;
          case 7:
            if ( check_flag(723) )
            {
              v97 = name2id("kaiwa11");
              make_kaiwawin(v97, 459, P(t));
            }
            else
            {
              flag_on(723);
              v96 = name2id("kaiwa11");
              make_kaiwawin(v96, 458, P(t));
            }
            break;
          case 8:
            if ( check_flag(724) )
            {
              v99 = name2id("kaiwa11");
              make_kaiwawin(v99, 461, P(t));
            }
            else
            {
              flag_on(724);
              v98 = name2id("kaiwa11");
              make_kaiwawin(v98, 460, P(t));
            }
            break;
          case 9:
            if ( check_flag(1146) )
            {
              if ( check_flag(726) )
              {
                v103 = name2id("kaiwa11");
                make_kaiwawin(v103, 468, P(t));
              }
              else
              {
                flag_on(726);
                v102 = name2id("kaiwa11");
                make_kaiwawin(v102, 467, P(t));
              }
            }
            else if ( check_flag(725) )
            {
              v101 = name2id("kaiwa11");
              make_kaiwawin(v101, 466, P(t));
            }
            else
            {
              flag_on(725);
              v100 = name2id("kaiwa11");
              make_kaiwawin(v100, 465, P(t));
            }
            break;
          case 10:
            if ( check_flag(727) )
            {
              v105 = name2id("kaiwa11");
              make_kaiwawin(v105, 470, P(t));
            }
            else
            {
              flag_on(727);
              v104 = name2id("kaiwa11");
              make_kaiwawin(v104, 469, P(t));
            }
            break;
          default:
            goto LABEL_340;
        }
        ++t->at<u8>(24);
      }
      return;
    case 'h':
      if ( !mem<u8>(a1 + 24) )
      {
        last_door_flg_on();
        if ( g_scenario != 6 || check_flag(962) )
        {
          g_gameMode = 7;
          g_gameMode2 = 135758;
        }
        else
        {
          flag_on(962);
          g_gameMode = 4;
          g_gameMode2 = 47;
        }
        return kill_task(P(t));
      }
      return;
    case 'j':
      v106 = (s8)mem<u8>(a1 + 24);
      if ( v106 == 2 )
      {
        if ( mem<u32>(a1 + 16) == 1 )
          goto LABEL_340;
      }
      else if ( v106 >= 2 )
      {
        if ( v106 < 4 )
        {
          v58 = mem<u32>(a1 + 16);
          if ( v58 == 1 )
            goto LABEL_340;
          if ( v58 >= 100 )
          {
LABEL_302:
            mem<u32>(a1 + 16) = 0;
            v110 = v58 - 100;
            v111 = name2id("kaiwa11");
            return make_kaiwawin(v111, v110, P(t));
          }
        }
      }
      else if ( mem<u8>(a1 + 24) )
      {
        if ( v106 < 0 )
          return;
        v58 = mem<u32>(a1 + 16);
        if ( v58 == 1 )
        {
          mem<u32>(mem<u32>(a1 + 12) + 16) = 10;
          mem<u32>(a1 + 16) = 0;
          make_shop(P(a1), 2, 0);
          ++t->at<u8>(24);
          return;
        }
        if ( v58 >= 100 )
          goto LABEL_302;
      }
      else
      {
        mem<u32>(a1 + 16) = 0;
        if ( g_scenario == 2 && g_areaTimer > 0 )
        {
          v107 = name2id("kaiwa11");
          make_kaiwawin(v107, 14, P(t));
          t->at<u8>(24) = 3;
        }
        else
        {
          if ( check_flag(600) )
          {
            v109 = name2id("kaiwa11");
            make_kaiwawin(v109, 7, P(t));
          }
          else
          {
            flag_on(600);
            v108 = name2id("kaiwa11");
            make_kaiwawin(v108, 6, P(t));
          }
          ++t->at<u8>(24);
        }
      }
      return;
    case 'k':
      if ( !mem<u8>(a1 + 24) )
      {
        last_door_flg_on();
        g_gameMode = 7;
        if ( g_scenario == 2 )
          g_gameMode2 = 136015;
        else
          g_gameMode2 = 137039;
        flag_off(358);
        return kill_task(P(t));
      }
      return;
    case 'm':
      v112 = (s8)mem<u8>(a1 + 24);
      if ( v112 == 1 )
      {
        eventeye_on( 0, 2170.0f, -1050.0f, 18150.0f, 550.0f, -1050.0f, 21250.0f, 54);
        flag_on(328);
        flag_on(329);
        flag_on(330);
        t->at<u32>(32) = 0;
        ++t->at<u8>(24);
      }
      else if ( v112 >= 1 )
      {
        if ( v112 < 3 )
          return eventeye_on( 0, 2170.0f, -1050.0f, 18150.0f, 550.0f, -1050.0f, 21250.0f, 54);
      }
      else if ( v112 >= 0 )
      {
        if ( check_flag(362) || !check_flag(347) )
          goto LABEL_323;
        g_plMode = 2;
        g_plStep = 0;
        ++t->at<u8>(24);
      }
      return;
    case 'n':
      if ( mem<u8>(a1 + 24) == 1 )
      {
        a1 = (u32)check_fade();
        if ( !a1 )
        {
          flag_on(247);
          mem<u32>(t->at<u32>(12) + 16) = 1;
          return kill_task(P(t));
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        if ( check_flag(1916) )
        {
LABEL_323:
          mem<u32>(t->at<u32>(12) + 16) = 1;
          return kill_task(P(t));
        }
        else
        {
          g_plMode = 2;
          g_plStep = 0;
          ++t->at<u8>(24);
        }
      }
      return;
    case 'o':
      v113 = (s8)mem<u8>(a1 + 24);
      if ( v113 != 1 )
      {
        if ( v113 < 1 )
        {
          if ( v113 >= 0 )
          {
            mem<u32>(a1 + 16) = 0;
            if ( g_area == 4 )
            {
              v114 = name2id("kaiwa12");
              make_kaiwawin(v114, 950, P(t));
            }
            else if ( g_scenario != 9 || check_flag(1146) )
            {
              v116 = name2id("kaiwa11");
              make_kaiwawin(v116, 950, P(t));
            }
            else
            {
              v115 = name2id("kaiwa11");
              make_kaiwawin(v115, 954, P(t));
            }
            ++t->at<u8>(24);
          }
          return;
        }
        if ( v113 >= 3 )
          return;
        v120 = mem<u32>(a1 + 16);
        if ( v120 == 1 )
        {
          Stream_FadeOut_Stereo(1000);
          g_gameMode = 7;
          if ( g_area == 4 )
            g_gameMode2 = 132172;
          else
            g_gameMode2 = 135756;
          flag_off(745);
          mem<u32>(t->at<u32>(12) + 16) = 1;
          mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
          return kill_task(P(t));
        }
        if ( v120 < 100 )
          return;
        mem<u32>(a1 + 16) = 0;
        v118 = (v118 & 0xFFFF0000) | (u16)(v120 - 100);
        if ( g_area != 4 )
          goto LABEL_347;
        goto LABEL_345;
      }
      v117 = mem<u32>(a1 + 16);
      if ( v117 == 1 )
      {
LABEL_340:
        mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
        return kill_task(P(a1));
      }
      if ( v117 >= 100 )
      {
        v118 = (s16)(v117 - 100);
        mem<u32>(a1 + 16) = 0;
        if ( v118 == 952 )
          ++mem<u8>(a1 + 24);
        if ( g_area != 4 )
        {
LABEL_347:
          v119 = name2id("kaiwa11");
          return make_kaiwawin(v119, v118, P(t));
        }
LABEL_345:
        v119 = name2id("kaiwa12");
        return make_kaiwawin(v119, v118, P(t));
      }
      return;
    default:
      return;
  }
}

// 800620D8 script02_080__FP7task_st
void script02_080(task_st* t) {
    s32 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    f64 v16 = 0;
    f64 v17 = 0;
    f64 v18 = 0;
    u64 v19 = 0;
    u64 v20 = 0;
    s32 v21 = 0;
    s16 v22 = 0;
    u64 v23 = 0;
    u64 v24 = 0;
    s32 v25 = 0;
    s32 v26 = 0;
    u64 v27 = 0;
    s16 v28 = 0;
    u64 v29 = 0;
    u32 v30 = 0;
    u32* v31 = nullptr;
    s16 i = 0;
    u64 v33 = 0;
    u64 v34 = 0;
    s32 v35 = 0;
    u64 v36 = 0;
    s16 v37 = 0;
    u64 v38 = 0;
    u8* v39 = nullptr;
    s16 k = 0;
    u8* v41 = nullptr;
    s16 j = 0;
    u8* v43 = nullptr;
    s16 m = 0;
    u8* v45 = nullptr;
    s16 n = 0;
    s32 v47 = 0;
    u32 back_chain[2] = {};
    u32 v57[5] = {};
    f32 v58 = 0;
    f32 v59 = 0;
    f32 v60 = 0;
    f32 v61 = 0;
    f32 v62 = 0;
    f32 v63 = 0;
    f32 v64 = 0;
    f32 v65 = 0;
    f32 v66 = 0;
    f32 v67 = 0;
    f32 v68 = 0;
    f32 v69 = 0;
    f64 v70 = 0;
    f64 v71 = 0;
    f64 v72 = 0;
    f64 v73 = 0;
    f64 v74 = 0;
    f64 v75 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  switch ( mem<u16>(a1 + 40) )
  {
    case 'p':
      if ( !mem<u8>(a1 + 24) )
      {
        flag_off(358);
        mem<u32>(t->at<u32>(12) + 16) = 1;
        kill_task(P(t));
      }
      goto LABEL_191;
    case 'q':
      v9 = (s8)mem<u8>(a1 + 24);
      a1 = (u32)rds32(gc<u8>(0x8024E9B4));
      v58 = rdf32(gc<u8>(0x8024E988));
      v59 = rdf32(gc<u8>(0x8024E98C));
      v60 = rdf32(gc<u8>(0x8024E990));
      v61 = rdf32(gc<u8>(0x8024E994));
      v62 = rdf32(gc<u8>(0x8024E998));
      v63 = rdf32(gc<u8>(0x8024E99C));
      v64 = rdf32(gc<u8>(0x8024E9A0));
      v65 = rdf32(gc<u8>(0x8024E9A4));
      v66 = rdf32(gc<u8>(0x8024E9A8));
      v67 = rdf32(gc<u8>(0x8024E9AC));
      v68 = rdf32(gc<u8>(0x8024E9B0));
      v69 = rdf32(gc<u8>(0x8024E9B4));
      if ( v9 == 2 )
      {
        v10 = v58;
        v11 = v59;
        v12 = 300.0f;
        v13 = ppc_fsubs(v65, v59);
        v14 = v60;
        v15 = v66;
        v16 = ppc_fdivs(ppc_fsubs(v64, v58), 300.0f);
        v17 = v61;
        v18 = v67;
        *(u64*)&v75 = ++t->at<u32>(32) ^ 0x80000000 | 0x4330000000000000LL;
        v74 = v75;
        v73 = v75;
        v72 = v75;
        v71 = v75;
        v70 = v75;
        // start + n * (end - start) / 300 as fsubs, fdivs, fmadds
        eventeye_on( 0, ppc_fmadds((f32)((f64)(s32)(t->at<u32>(32))), (f32)v16, (f32)v10), ppc_fmadds((f32)((f64)(s32)(t->at<u32>(32))), ppc_fdivs((f32)v13, (f32)v12), (f32)v11), ppc_fmadds((f32)((f64)(s32)(t->at<u32>(32))), ppc_fdivs(ppc_fsubs((f32)v15, (f32)v14), (f32)v12), (f32)v14), ppc_fmadds((f32)((f64)(s32)(t->at<u32>(32))), ppc_fdivs(ppc_fsubs((f32)v18, (f32)v17), (f32)v12), (f32)v17), ppc_fmadds((f32)((f64)(s32)(t->at<u32>(32))), ppc_fdivs(ppc_fsubs(v68, v62), (f32)v12), v62), ppc_fmadds((f32)((f64)(s32)(t->at<u32>(32))), ppc_fdivs(ppc_fsubs(v69, v63), (f32)v12), v63), 60);
        a1 = (u32)check_fade();
        if ( !a1 )
        {
          set_fade_in();
          g_plMode = 0;
          g_plStep = 0;
          ++t->at<u8>(24);
        }
      }
      else if ( v9 >= 2 )
      {
        if ( v9 < 4 )
        {
          a1 = (u32)check_fade();
          if ( !a1 )
          {
            mem<u32>(t->at<u32>(12) + 16) = 1;
            kill_task(P(t));
          }
        }
      }
      else if ( v9 )
      {
        if ( v9 >= 0 )
        {
          a1 = t->at<u32>(32);
          t->at<u32>(32) = a1 + 1;
          if ( (s32)a1 < 300 )
          {
            *(u64*)&v70 = t->at<u32>(32) ^ 0x80000000 | 0x4330000000000000LL;
            v71 = v70;
            v72 = v70;
            v73 = v70;
            v74 = v70;
            v75 = v70;
            // start + n * (end - start) / 300 as fsubs, fdivs, fmadds
            eventeye_on( 0, ppc_fmadds((f32)((f64)(s32)(t->at<u32>(32))), ppc_fdivs(ppc_fsubs(v64, v58), 300.0f), v58), ppc_fmadds((f32)((f64)(s32)(t->at<u32>(32))), ppc_fdivs(ppc_fsubs(v65, v59), 300.0f), v59), ppc_fmadds((f32)((f64)(s32)(t->at<u32>(32))), ppc_fdivs(ppc_fsubs(v66, v60), 300.0f), v60), ppc_fmadds((f32)((f64)(s32)(t->at<u32>(32))), ppc_fdivs(ppc_fsubs(v67, v61), 300.0f), v61), ppc_fmadds((f32)((f64)(s32)(t->at<u32>(32))), ppc_fdivs(ppc_fsubs(v68, v62), 300.0f), v62), ppc_fmadds((f32)((f64)(s32)(t->at<u32>(32))), ppc_fdivs(ppc_fsubs(v69, v63), 300.0f), v63), 60);
          }
          if ( t->at<s32>(32) > 250 )
          {
            ++t->at<u8>(24);
            t->at<u8>(25) = 0;
            set_fade_out();
          }
        }
      }
      else if ( check_flag(383) )
      {
        mem<u32>(t->at<u32>(12) + 16) = -1;
        kill_task(P(t));
      }
      else
      {
        flag_on(383);
        g_plMode = 2;
        g_plStep = 0;
        t->at<u32>(32) = 0;
        ++t->at<u8>(24);
      }
      goto LABEL_191;
    case 'r':
      if ( !mem<u8>(a1 + 24) )
      {
        last_door_flg_on();
        set_fade_color(0xFFu, 0xFFu, 0xFFu);
        Stream_FadeOut_Stereo(2500);
        g_gameMode = 7;
        g_gameMode2 = 133204;
        mem<u32>(t->at<u32>(12) + 16) = 1;
        kill_task(P(t));
      }
      goto LABEL_191;
    case 's':
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v21 = mem<u32>(a1 + 16);
        if ( v21 == 1 )
          goto LABEL_99;
        if ( v21 >= 100 )
        {
          mem<u32>(a1 + 16) = 0;
          v22 = v21 - 100;
          v23 = name2id("kaiwa02");
          make_kaiwawin(v23, v22, P(t));
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        if ( check_flag(399) )
        {
          v20 = name2id("kaiwa02");
          make_kaiwawin(v20, 20, P(t));
        }
        else
        {
          flag_on(399);
          v19 = name2id("kaiwa02");
          make_kaiwawin(v19, 19, P(t));
        }
        ++t->at<u8>(24);
      }
      goto LABEL_191;
    case 't':
      if ( mem<u8>(a1 + 24) != 1 )
      {
        if ( !mem<u8>(a1 + 24) )
        {
          mem<u32>(a1 + 16) = 0;
          v24 = name2id("heya");
          make_kaiwawin(v24, 2, P(t));
          ++t->at<u8>(24);
        }
        goto LABEL_191;
      }
      v25 = mem<u32>(a1 + 16);
      switch ( v25 )
      {
        case 1:
        case 4:
          goto LABEL_88;
        case 2:
          g_plMode = 2;
          g_plStep = 0;
          make_bgmplayer(P(a1));
          mem<u32>(t->at<u32>(12) + 16) = 1;
          kill_task(P(t));
          goto LABEL_191;
        case 3:
          g_gameMode = 6;
          g_gameMode2 = 0;
          mem<u32>(mem<u32>(mem<u32>(a1 + 12) + 12) + 16) = 1;
          mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
          kill_task(P(a1));
          goto LABEL_191;
      }
      if ( v25 >= 100 )
        goto LABEL_96;
      goto LABEL_191;
    case 'u':
      v26 = (s8)mem<u8>(a1 + 24);
      v57[0] = rds32(gc<u8>(0x8024E9B8));
      v57[1] = rds32(gc<u8>(0x8024E9BC));
      v57[2] = rds32(gc<u8>(0x8024E9C0));
      v57[3] = rds32(gc<u8>(0x8024E9C4));
      v57[4] = rds32(gc<u8>(0x8024E9C8));
      switch ( v26 )
      {
        case 0:
          mem<u32>(a1 + 16) = 0;
          v27 = name2id("heya");
          make_kaiwawin(v27, 0, P(t));
          t->at<u8>(28) = 0;
          t->at<u8>(29) = 0;
          t->at<u8>(30) = 0;
          t->at<u8>(25) = 0;
          ++t->at<u8>(24);
          goto LABEL_191;
        case 1:
          v25 = mem<u32>(a1 + 16);
          switch ( v25 )
          {
            case 2:
              g_plMode = 2;
              g_plStep = 0;
              make_terminal(P(a1));
              t->at<u8>(24) = 10;
              goto LABEL_191;
            case 3:
              mem<u32>(a1 + 16) = 0;
              v28 = 0;
              mem<u8>(a1 + 24) = 3;
              mem<u8>(a1 + 25) = 0;
              while ( v28 < 5 )
              {
                if ( dv_check_flag(P((u32*)&G<s32>(0x804A2BEC)), v28, 0) )
                  set_string_dic((s8)t->at<u8>(25)++, 13, v28);
                ++v28;
              }
              v29 = name2id("heya");
              make_kaiwawin(v29, (s8)t->at<u8>(25) + 48, P(t));
              goto LABEL_191;
            case 4:
              goto LABEL_88;
          }
          if ( v25 >= 100 )
            goto LABEL_96;
          goto LABEL_191;
        case 3:
          v30 = P(mem<u32>(a1 + 16));
          if ( (s32)v30 >= 2 )
          {
            a1 = (u32)(s8)mem<u8>(a1 + 25);
            if ( a1 + 2 == v30 )
            {
              t->at<u8>(24) = 6;
            }
            else
            {
              if ( v30 == (u32)7 )
                t->at<u8>(24) = 5;
              v31 = v57;
              for ( i = 0; i < 5; ++i )
              {
                if ( dv_check_flag(P((u32*)&G<s32>(0x804A2BEC)), i, 0) )
                  *v31++ = i;
              }
              t->at<u8>(29) = (u32)(t->child_done - 2) < 5 ? (u8)v57[t->child_done - 2] : 0;  // lwzx sp+4*n: v57 is at sp+8
              ++t->at<u8>(24);
            }
          }
          goto LABEL_191;
        case 4:
          mem<u32>(a1 + 16) = 0;
          ++mem<u8>(a1 + 24);
          set_string_dic(0, 13, (s8)mem<u8>(a1 + 29));
          if ( G<u8>(0x804A29B8) == (s8)t->at<u8>(29) )
          {
            v33 = name2id("heya");
            make_kaiwawin(v33, 55, P(t));
          }
          else
          {
            G<u8>(0x804A29B8) = t->at<u8>(29);
            v34 = name2id("heya");
            make_kaiwawin(v34, 54, P(t));
          }
          goto LABEL_191;
        case 5:
          if ( mem<u32>(a1 + 16) )
            goto LABEL_88;
          goto LABEL_191;
        case 6:
          goto LABEL_88;
        case 10:
          mem<u32>(a1 + 16) = 0;
          a1 = (u32)mem<u8>(a1 + 24);
          t->at<u8>(24) = (u8)a1 + 1;
          goto LABEL_191;
        case 11:
          if ( mem<u32>(a1 + 16) == 1 )
            goto LABEL_99;
          goto LABEL_191;
        default:
          goto LABEL_191;
      }
    case 'v':
      v35 = (s8)mem<u8>(a1 + 24);
      if ( v35 == 2 )
      {
        mem<u32>(a1 + 16) = 0;
        a1 = (u32)mem<u8>(a1 + 24);
        t->at<u8>(24) = (u8)a1 + 1;
      }
      else if ( v35 >= 2 )
      {
        if ( v35 < 4 && mem<u32>(a1 + 16) == 1 )
        {
LABEL_99:
          mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
          kill_task(P(a1));
        }
      }
      else if ( mem<u8>(a1 + 24) )
      {
        if ( v35 >= 0 )
        {
          v25 = mem<u32>(a1 + 16);
          switch ( v25 )
          {
            case 1:
            case 5:
LABEL_88:
              g_plMode = 0;
              g_plStep = 0;
              mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
              kill_task(P(a1));
              break;
            case 2:
              g_plMode = 2;
              g_plStep = 0;
              make_figure(P(a1));
              ++t->at<u8>(24);
              break;
            case 3:
              g_plMode = 2;
              g_plStep = 0;
              make_design(P(a1));
              ++t->at<u8>(24);
              break;
            case 4:
              g_plMode = 2;
              g_plStep = 0;
              make_rackfile(P(a1));
              ++t->at<u8>(24);
              break;
            default:
              if ( v25 >= 100 )
              {
LABEL_96:
                mem<u32>(a1 + 16) = 0;
                v37 = v25 - 100;
                v38 = name2id("heya");
                make_kaiwawin(v38, v37, P(t));
              }
              break;
          }
        }
      }
      else
      {
        mem<u32>(a1 + 16) = 0;
        v36 = name2id("heya");
        make_kaiwawin(v36, 4, P(t));
        ++t->at<u8>(24);
      }
LABEL_191:
      return;
    case 'w':
      if ( mem<u8>(a1 + 24) == 1 )
      {
        a1 = mem<u32>(a1 + 32);
        t->at<u32>(32) = a1 + 1;
        if ( (s32)(a1 + 1) >= 30 )
        {
          a1 = (u32)check_fade();
          if ( !a1 )
            flag_on(747);
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        last_door_flg_on();
        flag_on(363);
        flag_on(368);
        flag_off(749);
        g_gameMode = 7;
        g_gameMode2 = 131394;
        flag_on(763);
        flag_on(764);
        flag_on(765);
        flag_on(766);
        t->at<u32>(32) = 0;
        ++t->at<u8>(24);
      }
      goto LABEL_191;
    case 'x':
      if ( !mem<u8>(a1 + 24) )
      {
        last_door_flg_on();
        if ( check_flag(749) )
        {
          g_gameMode = 7;
          g_gameMode2 = 131395;
        }
        else
        {
          g_gameMode = 7;
          g_gameMode2 = 131909;
        }
        ++t->at<u8>(24);
      }
      goto LABEL_191;
    case 'y':
      if ( !mem<u8>(a1 + 24) )
      {
        last_door_flg_on();
        if ( check_flag(749) )
        {
          flag_off(749);
          g_gameMode = 7;
          g_gameMode2 = 131395;
          if ( !check_flag(750) )
            flag_off(759);
          if ( !check_flag(751) )
            flag_off(760);
          if ( !check_flag(752) )
            flag_off(761);
          if ( !check_flag(753) )
            flag_off(762);
          flag_on(763);
          flag_on(764);
          flag_on(765);
          flag_on(766);
        }
        else
        {
          flag_off(747);
          flag_off(363);
          flag_off(368);
          g_gameMode = 7;
          g_gameMode2 = 131651;
        }
        ++t->at<u8>(24);
      }
      goto LABEL_191;
    case 'z':
      if ( !mem<u8>(a1 + 24) )
      {
        last_door_flg_on();
        if ( check_flag(749) )
        {
          g_gameMode = 7;
          g_gameMode2 = 131652;
        }
        else
        {
          g_gameMode = 7;
          g_gameMode2 = 131394;
          flag_on(759);
          flag_on(760);
          flag_on(761);
          flag_on(762);
          flag_on(749);
          if ( !check_flag(754) )
            flag_off(763);
          if ( !check_flag(755) )
            flag_off(764);
          if ( !check_flag(756) )
            flag_off(765);
          if ( !check_flag(757) )
            flag_off(766);
        }
        ++t->at<u8>(24);
      }
      goto LABEL_191;
    case '{':
      if ( g_area == 1 )
      {
        if ( check_flag(749) )
        {
          v41 = (u8*)(gc<u8>(0x802DC2DC));
          for ( j = 0; j < 10; ++j )
          {
            make_itembox(P(v41), P(t));
            v41 += 20;
          }
          make_ibg_stopper(P(t));
          set_fog(2000.0f, 70000.0f, 0x1E4614FFu, 1);
          kill_task(P(t));
        }
        else
        {
          v39 = (u8*)(gc<u8>(0x802DC214));
          for ( k = 0; k < 10; ++k )
          {
            make_itembox(P(v39), P(t));
            v39 += 20;
          }
          make_ibg_stopper(P(t));
          set_fog(2000.0f, 80000.0f, 0x32141EFFu, 1);
          kill_task(P(t));
        }
      }
      else if ( check_flag(747) )
      {
        v43 = (u8*)(gc<u8>(0x802DC3A4));
        for ( m = 0; m < 15; ++m )
        {
          make_itembox(P(v43), P(t));
          v43 += 20;
        }
        make_ibg_stopper(P(t));
        set_fog(0.0f, 30000.0f, 0x30AFFu, 1);
        kill_task(P(t));
      }
      else
      {
        v45 = (u8*)(gc<u8>(0x802DBE2C));
        for ( n = 0; (u32)n < 4; ++n )
        {
          make_itembox(P(v45), P(t));
          v45 += 20;
        }
        make_ibg_stopper(P(t));
        kill_task(P(t));
      }
      goto LABEL_191;
    case '~':
      v47 = 0;
      if ( !mem<u8>(a1 + 24) )
      {
        if ( !check_flag(747) )
          goto LABEL_186;
        if ( g_area == 2 )
        {
          if ( !check_flag(758) )
          {
            v47 = 268435572;
            flag_on(758);
            flag_on(767);
          }
        }
        else if ( check_flag(749) )
        {
          if ( !check_on(-21000.0f, -6000.0f, -14000.0f, -3000.0f) || check_flag(754) )
          {
            if ( !check_on(-6000.0f, 14000.0f, -3000.0f, 21000.0f) || check_flag(755) )
            {
              if ( !check_on(14000.0f, 3000.0f, 21000.0f, 6000.0f) || check_flag(756) )
              {
                if ( check_on(3000.0f, -21000.0f, 6000.0f, -14000.0f) && !check_flag(757) )
                {
                  v47 = 268435571;
                  flag_on(757);
                  flag_on(766);
                }
              }
              else
              {
                v47 = 268435570;
                flag_on(756);
                flag_on(765);
              }
            }
            else
            {
              v47 = 268435569;
              flag_on(755);
              flag_on(764);
            }
          }
          else
          {
            v47 = 268435568;
            flag_on(754);
            flag_on(763);
          }
        }
        else if ( !check_on(-21000.0f, -6000.0f, -14000.0f, -3000.0f) || check_flag(750) )
        {
          if ( !check_on(-6000.0f, 14000.0f, -3000.0f, 21000.0f) || check_flag(751) )
          {
            if ( !check_on(14000.0f, 3000.0f, 21000.0f, 6000.0f) || check_flag(752) )
            {
              if ( check_on(3000.0f, -21000.0f, 6000.0f, -14000.0f) && !check_flag(753) )
              {
                v47 = 268435567;
                flag_on(753);
                flag_on(762);
              }
            }
            else
            {
              v47 = 268435566;
              flag_on(752);
              flag_on(761);
            }
          }
          else
          {
            v47 = 268435565;
            flag_on(751);
            flag_on(760);
          }
        }
        else
        {
          v47 = 268435564;
          flag_on(750);
          flag_on(759);
        }
        if ( v47 )
        {
          g_gameMode = 8;
          g_gameMode2 = v47;
          mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
          ++t->at<u8>(24);
        }
        else
        {
LABEL_186:
          kill_task(P(t));
        }
      }
      goto LABEL_191;
    case '\x7F':
      if ( !mem<u8>(a1 + 24) )
      {
        g_plMode = 2;
        g_plStep = 0;
        make_poster(P(a1));
        mem<u32>(t->at<u32>(12) + 16) = 1;
        kill_task(P(t));
      }
      goto LABEL_191;
    default:
      goto LABEL_191;
  }
}

// 8005F3AC script02_100__FP7task_st
void script02_100(task_st* t) {
    u64 v2 = 0;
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
    s32 v14 = 0;
    u64 v15 = 0;
    u64 v16 = 0;
    u64 v17 = 0;
    u64 v18 = 0;
    u64 v19 = 0;
    u64 v20 = 0;
    u64 v21 = 0;
    u64 v22 = 0;
    u64 v23 = 0;
    u64 v24 = 0;
    u64 v25 = 0;
    u64 v26 = 0;
    u64 v27 = 0;
    u64 v28 = 0;
    u64 v29 = 0;
    u64 v30 = 0;
    u64 v31 = 0;
    u64 v32 = 0;
    u64 v33 = 0;
    u64 v34 = 0;
    u64 v35 = 0;
    u64 v36 = 0;
    u64 v37 = 0;
    u64 v38 = 0;
    u64 v39 = 0;
    u64 v40 = 0;
    u64 v41 = 0;
    u64 v42 = 0;
    u64 v43 = 0;
    u64 v44 = 0;
    u64 v45 = 0;
    u64 v46 = 0;
    u64 v47 = 0;
    u64 v48 = 0;
    u64 v49 = 0;
    u64 v50 = 0;
    u64 v51 = 0;
    u64 v52 = 0;
    u64 v53 = 0;
    u64 v54 = 0;
    u64 v55 = 0;
    u64 v56 = 0;
    u64 v57 = 0;
    u64 v58 = 0;
    u64 v59 = 0;
    u64 v60 = 0;
    u64 v61 = 0;
    u64 v62 = 0;
    u64 v63 = 0;
    u64 v64 = 0;
    u64 v65 = 0;
    u64 v66 = 0;
    u64 v67 = 0;
    u64 v68 = 0;
    u64 v69 = 0;
    u64 v70 = 0;
    u64 v71 = 0;
    u64 v72 = 0;
    u64 v73 = 0;
    u64 v74 = 0;
    u64 v75 = 0;
    u64 v76 = 0;
    u64 v77 = 0;
    u64 v78 = 0;
    u64 v79 = 0;
    u64 v80 = 0;
    u64 v81 = 0;
    u64 v82 = 0;
    u64 v83 = 0;
    u64 v84 = 0;
    u64 v85 = 0;
    u64 v86 = 0;
    u64 v87 = 0;
    u64 v88 = 0;
    u64 v89 = 0;
    u64 v90 = 0;
    u64 v91 = 0;
    u64 v92 = 0;
    u64 v93 = 0;
    u64 v94 = 0;
    u64 v95 = 0;
    u64 v96 = 0;
    u64 v97 = 0;
    u64 v98 = 0;
    u64 v99 = 0;
    u64 v100 = 0;
    u64 v101 = 0;
    u64 v102 = 0;
    u64 v103 = 0;
    u64 v104 = 0;
    u64 v105 = 0;
    u64 v106 = 0;
    u64 v107 = 0;
    u64 v108 = 0;
    u64 v109 = 0;
    u64 v110 = 0;
    u64 v111 = 0;
    u64 v112 = 0;
    u64 v113 = 0;
    u64 v114 = 0;
    u64 v115 = 0;
    u64 v116 = 0;
    u64 v117 = 0;
    u64 v118 = 0;
    u64 v119 = 0;
    u64 v120 = 0;
    u64 v121 = 0;
    u64 v122 = 0;
    u64 v123 = 0;
    u64 v124 = 0;
    u64 v125 = 0;
    u64 v126 = 0;
    u64 v127 = 0;
    u64 v128 = 0;
    u64 v129 = 0;
    u64 v130 = 0;
    u64 v131 = 0;
    u64 v132 = 0;
    u64 v133 = 0;
    u64 v134 = 0;
    u64 v135 = 0;
    u64 v136 = 0;
    u64 v137 = 0;
    u64 v138 = 0;
    u64 v139 = 0;
    u64 v140 = 0;
    u64 v141 = 0;
    u64 v142 = 0;
    u64 v143 = 0;
    u64 v144 = 0;
    u64 v145 = 0;
    u64 v146 = 0;
    u64 v147 = 0;
    u64 v148 = 0;
    u64 v149 = 0;
    u64 v150 = 0;
    u64 v151 = 0;
    u64 v152 = 0;
    u64 v153 = 0;
    u64 v154 = 0;
    u64 v155 = 0;
    u64 v156 = 0;
    u64 v157 = 0;
    u64 v158 = 0;
    u64 v159 = 0;
    u64 v160 = 0;
    u64 v161 = 0;
    u64 v162 = 0;
    u64 v163 = 0;
    u64 v164 = 0;
    u64 v165 = 0;
    u64 v166 = 0;
    u64 v167 = 0;
    u64 v168 = 0;
    u64 v169 = 0;
    u64 v170 = 0;
    u64 v171 = 0;
    u64 v172 = 0;
    u64 v173 = 0;
    u64 v174 = 0;
    u64 v175 = 0;
    u64 v176 = 0;
    u64 v177 = 0;
    u64 v178 = 0;
    u64 v179 = 0;
    u64 v180 = 0;
    u64 v181 = 0;
    u64 v182 = 0;
    u64 v183 = 0;
    u64 v184 = 0;
    u64 v185 = 0;
    u64 v186 = 0;
    u64 v187 = 0;
    u64 v188 = 0;
    u64 v189 = 0;
    u64 v190 = 0;
    u64 v191 = 0;
    u64 v192 = 0;
    u64 v193 = 0;
    u64 v194 = 0;
    u64 v195 = 0;
    u64 v196 = 0;
    u64 v197 = 0;
    u64 v198 = 0;
    u64 v199 = 0;
    s16 v200 = 0;
    u64 v201 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  switch ( mem<u16>(a1 + 40) )
  {
    case 0x84:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v14 = mem<u32>(a1 + 16);
        if ( v14 == 1 )
          goto LABEL_543;
        if ( v14 >= 100 )
          goto LABEL_545;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        switch ( g_scenario )
        {
          case 3:
            if ( check_flag(801) )
            {
              if ( check_flag(403) )
              {
                v5 = name2id("kaiwa12");
                make_kaiwawin(v5, 81, P(t));
              }
              else
              {
                flag_on(403);
                v4 = name2id("kaiwa12");
                make_kaiwawin(v4, 80, P(t));
              }
            }
            else if ( check_flag(402) )
            {
              v3 = name2id("kaiwa12");
              make_kaiwawin(v3, 32, P(t));
            }
            else
            {
              flag_on(402);
              v2 = name2id("kaiwa12");
              make_kaiwawin(v2, 31, P(t));
            }
            break;
          case 5:
            if ( check_flag(932) )
            {
              if ( check_flag(405) )
              {
                v9 = name2id("kaiwa12");
                make_kaiwawin(v9, 213, P(t));
              }
              else
              {
                flag_on(405);
                v8 = name2id("kaiwa12");
                make_kaiwawin(v8, 212, P(t));
              }
            }
            else if ( check_flag(404) )
            {
              v7 = name2id("kaiwa12");
              make_kaiwawin(v7, 173, P(t));
            }
            else
            {
              flag_on(404);
              v6 = name2id("kaiwa12");
              make_kaiwawin(v6, 172, P(t));
            }
            break;
          case 7:
            if ( check_flag(406) )
            {
              v11 = name2id("kaiwa12");
              make_kaiwawin(v11, 331, P(t));
            }
            else
            {
              flag_on(406);
              v10 = name2id("kaiwa12");
              make_kaiwawin(v10, 330, P(t));
            }
            break;
          case 10:
            if ( check_flag(407) )
            {
              v13 = name2id("kaiwa12");
              make_kaiwawin(v13, 451, P(t));
            }
            else
            {
              flag_on(407);
              v12 = name2id("kaiwa12");
              make_kaiwawin(v12, 450, P(t));
            }
            break;
          default:
            goto LABEL_543;
        }
        ++t->at<u8>(24);
      }
      return;
    case 0x85:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v14 = mem<u32>(a1 + 16);
        if ( v14 == 1 )
          goto LABEL_543;
        if ( v14 >= 100 )
          goto LABEL_545;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        switch ( g_scenario )
        {
          case 3:
            if ( check_flag(801) )
            {
              if ( check_flag(409) )
              {
                v18 = name2id("kaiwa12");
                make_kaiwawin(v18, 83, P(t));
              }
              else
              {
                flag_on(409);
                v17 = name2id("kaiwa12");
                make_kaiwawin(v17, 82, P(t));
              }
            }
            else if ( check_flag(408) )
            {
              v16 = name2id("kaiwa12");
              make_kaiwawin(v16, 34, P(t));
            }
            else
            {
              flag_on(408);
              v15 = name2id("kaiwa12");
              make_kaiwawin(v15, 33, P(t));
            }
            break;
          case 7:
            if ( check_flag(410) )
            {
              v20 = name2id("kaiwa12");
              make_kaiwawin(v20, 335, P(t));
            }
            else
            {
              flag_on(410);
              v19 = name2id("kaiwa12");
              make_kaiwawin(v19, 334, P(t));
            }
            break;
          case 9:
            if ( check_flag(411) )
            {
              v22 = name2id("kaiwa12");
              make_kaiwawin(v22, 413, P(t));
            }
            else
            {
              flag_on(411);
              v21 = name2id("kaiwa12");
              make_kaiwawin(v21, 412, P(t));
            }
            break;
          default:
            goto LABEL_543;
        }
        ++t->at<u8>(24);
      }
      return;
    case 0x86:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v14 = mem<u32>(a1 + 16);
        if ( v14 == 1 )
          goto LABEL_543;
        if ( v14 >= 100 )
          goto LABEL_545;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        switch ( g_scenario )
        {
          case 3:
            if ( check_flag(801) )
            {
              if ( check_flag(413) )
              {
                v26 = name2id("kaiwa12");
                make_kaiwawin(v26, 85, P(t));
              }
              else
              {
                flag_on(413);
                v25 = name2id("kaiwa12");
                make_kaiwawin(v25, 84, P(t));
              }
            }
            else if ( check_flag(412) )
            {
              v24 = name2id("kaiwa12");
              make_kaiwawin(v24, 36, P(t));
            }
            else
            {
              flag_on(412);
              v23 = name2id("kaiwa12");
              make_kaiwawin(v23, 35, P(t));
            }
            break;
          case 5:
            if ( check_flag(932) )
            {
              if ( check_flag(415) )
              {
                v30 = name2id("kaiwa12");
                make_kaiwawin(v30, 211, P(t));
              }
              else
              {
                flag_on(415);
                v29 = name2id("kaiwa12");
                make_kaiwawin(v29, 210, P(t));
              }
            }
            else if ( check_flag(414) )
            {
              v28 = name2id("kaiwa12");
              make_kaiwawin(v28, 171, P(t));
            }
            else
            {
              flag_on(414);
              v27 = name2id("kaiwa12");
              make_kaiwawin(v27, 170, P(t));
            }
            break;
          case 8:
            if ( check_flag(416) )
            {
              v32 = name2id("kaiwa12");
              make_kaiwawin(v32, 375, P(t));
            }
            else
            {
              flag_on(416);
              v31 = name2id("kaiwa12");
              make_kaiwawin(v31, 374, P(t));
            }
            break;
          default:
            goto LABEL_543;
        }
        ++t->at<u8>(24);
      }
      return;
    case 0x87:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v14 = mem<u32>(a1 + 16);
        if ( v14 == 1 )
          goto LABEL_543;
        if ( v14 >= 100 )
          goto LABEL_545;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        if ( g_scenario == 3 )
        {
          if ( check_flag(801) )
          {
            if ( check_flag(418) )
            {
              v36 = name2id("kaiwa12");
              make_kaiwawin(v36, 87, P(t));
            }
            else
            {
              flag_on(418);
              v35 = name2id("kaiwa12");
              make_kaiwawin(v35, 86, P(t));
            }
          }
          else if ( check_flag(417) )
          {
            v34 = name2id("kaiwa12");
            make_kaiwawin(v34, 38, P(t));
          }
          else
          {
            flag_on(417);
            v33 = name2id("kaiwa12");
            make_kaiwawin(v33, 37, P(t));
          }
        }
        else
        {
          if ( g_scenario != 8 )
            goto LABEL_543;
          if ( check_flag(419) )
          {
            v38 = name2id("kaiwa12");
            make_kaiwawin(v38, 377, P(t));
          }
          else
          {
            flag_on(419);
            v37 = name2id("kaiwa12");
            make_kaiwawin(v37, 376, P(t));
          }
        }
        ++t->at<u8>(24);
      }
      return;
    case 0x88:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v14 = mem<u32>(a1 + 16);
        if ( v14 == 1 )
          goto LABEL_543;
        if ( v14 >= 100 )
          goto LABEL_545;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        if ( g_scenario != 9 )
          goto LABEL_543;
        if ( check_flag(420) )
        {
          v40 = name2id("kaiwa12");
          make_kaiwawin(v40, 417, P(t));
        }
        else
        {
          flag_on(420);
          v39 = name2id("kaiwa12");
          make_kaiwawin(v39, 416, P(t));
        }
        ++t->at<u8>(24);
      }
      return;
    case 0x89:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v14 = mem<u32>(a1 + 16);
        if ( v14 == 1 )
          goto LABEL_543;
        if ( v14 >= 100 )
          goto LABEL_545;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        if ( g_scenario == 4 )
        {
          if ( check_flag(908) )
          {
            if ( check_flag(422) )
            {
              v44 = name2id("kaiwa12");
              make_kaiwawin(v44, 141, P(t));
            }
            else
            {
              flag_on(422);
              v43 = name2id("kaiwa12");
              make_kaiwawin(v43, 140, P(t));
            }
          }
          else if ( check_flag(421) )
          {
            v42 = name2id("kaiwa12");
            make_kaiwawin(v42, 109, P(t));
          }
          else
          {
            flag_on(421);
            v41 = name2id("kaiwa12");
            make_kaiwawin(v41, 108, P(t));
          }
        }
        else
        {
          if ( g_scenario != 6 )
            goto LABEL_543;
          if ( check_flag(965) )
          {
            if ( check_flag(424) )
            {
              v48 = name2id("kaiwa12");
              make_kaiwawin(v48, 295, P(t));
            }
            else
            {
              flag_on(424);
              v47 = name2id("kaiwa12");
              make_kaiwawin(v47, 294, P(t));
            }
          }
          else if ( check_flag(423) )
          {
            v46 = name2id("kaiwa12");
            make_kaiwawin(v46, 254, P(t));
          }
          else
          {
            flag_on(423);
            v45 = name2id("kaiwa12");
            make_kaiwawin(v45, 253, P(t));
          }
        }
        ++t->at<u8>(24);
      }
      return;
    case 0x8A:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v14 = mem<u32>(a1 + 16);
        if ( v14 == 1 )
          goto LABEL_543;
        if ( v14 >= 100 )
          goto LABEL_545;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        if ( g_scenario == 4 )
        {
          if ( check_flag(908) )
          {
            if ( check_flag(426) )
            {
              v52 = name2id("kaiwa12");
              make_kaiwawin(v52, 143, P(t));
            }
            else
            {
              flag_on(426);
              v51 = name2id("kaiwa12");
              make_kaiwawin(v51, 142, P(t));
            }
          }
          else if ( check_flag(425) )
          {
            v50 = name2id("kaiwa12");
            make_kaiwawin(v50, 111, P(t));
          }
          else
          {
            flag_on(425);
            v49 = name2id("kaiwa12");
            make_kaiwawin(v49, 110, P(t));
          }
        }
        else
        {
          if ( g_scenario != 6 )
            goto LABEL_543;
          if ( check_flag(965) )
          {
            if ( check_flag(427) )
            {
              v55 = name2id("kaiwa12");
              make_kaiwawin(v55, 291, P(t));
            }
            else
            {
              flag_on(427);
              v54 = name2id("kaiwa12");
              make_kaiwawin(v54, 290, P(t));
            }
          }
          else
          {
            v53 = name2id("kaiwa12");
            make_kaiwawin(v53, 250, P(t));
          }
        }
        ++t->at<u8>(24);
      }
      return;
    case 0x8B:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v14 = mem<u32>(a1 + 16);
        if ( v14 == 1 )
          goto LABEL_543;
        if ( v14 >= 100 )
          goto LABEL_545;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        switch ( g_scenario )
        {
          case 4:
            if ( check_flag(908) )
            {
              v58 = name2id("kaiwa12");
              make_kaiwawin(v58, 144, P(t));
            }
            else if ( check_flag(428) )
            {
              v57 = name2id("kaiwa12");
              make_kaiwawin(v57, 113, P(t));
            }
            else
            {
              flag_on(428);
              v56 = name2id("kaiwa12");
              make_kaiwawin(v56, 112, P(t));
            }
            break;
          case 5:
            if ( check_flag(932) )
            {
              if ( check_flag(430) )
              {
                v62 = name2id("kaiwa12");
                make_kaiwawin(v62, 215, P(t));
              }
              else
              {
                flag_on(430);
                v61 = name2id("kaiwa12");
                make_kaiwawin(v61, 214, P(t));
              }
            }
            else if ( check_flag(429) )
            {
              v60 = name2id("kaiwa12");
              make_kaiwawin(v60, 175, P(t));
            }
            else
            {
              flag_on(429);
              v59 = name2id("kaiwa12");
              make_kaiwawin(v59, 174, P(t));
            }
            break;
          case 9:
            if ( check_flag(431) )
            {
              v64 = name2id("kaiwa12");
              make_kaiwawin(v64, 415, P(t));
            }
            else
            {
              flag_on(431);
              v63 = name2id("kaiwa12");
              make_kaiwawin(v63, 414, P(t));
            }
            break;
          case 10:
            if ( check_flag(432) )
            {
              v66 = name2id("kaiwa12");
              make_kaiwawin(v66, 455, P(t));
            }
            else
            {
              flag_on(432);
              v65 = name2id("kaiwa12");
              make_kaiwawin(v65, 454, P(t));
            }
            break;
          default:
            goto LABEL_543;
        }
        ++t->at<u8>(24);
      }
      return;
    case 0x8C:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v14 = mem<u32>(a1 + 16);
        if ( v14 == 1 )
          goto LABEL_543;
        if ( v14 >= 100 )
          goto LABEL_545;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        switch ( g_scenario )
        {
          case 4:
            if ( check_flag(908) )
            {
              v69 = name2id("kaiwa12");
              make_kaiwawin(v69, 145, P(t));
            }
            else if ( check_flag(433) )
            {
              v68 = name2id("kaiwa12");
              make_kaiwawin(v68, 115, P(t));
            }
            else
            {
              flag_on(433);
              v67 = name2id("kaiwa12");
              make_kaiwawin(v67, 114, P(t));
            }
            break;
          case 7:
            if ( check_flag(434) )
            {
              v71 = name2id("kaiwa12");
              make_kaiwawin(v71, 337, P(t));
            }
            else
            {
              flag_on(434);
              v70 = name2id("kaiwa12");
              make_kaiwawin(v70, 336, P(t));
            }
            break;
          case 8:
            if ( check_flag(435) )
            {
              v73 = name2id("kaiwa12");
              make_kaiwawin(v73, 373, P(t));
            }
            else
            {
              flag_on(435);
              v72 = name2id("kaiwa12");
              make_kaiwawin(v72, 372, P(t));
            }
            break;
          case 10:
            if ( check_flag(436) )
            {
              v75 = name2id("kaiwa12");
              make_kaiwawin(v75, 453, P(t));
            }
            else
            {
              flag_on(436);
              v74 = name2id("kaiwa12");
              make_kaiwawin(v74, 452, P(t));
            }
            break;
          default:
            goto LABEL_543;
        }
        ++t->at<u8>(24);
      }
      return;
    case 0x8D:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v14 = mem<u32>(a1 + 16);
        if ( v14 == 1 )
          goto LABEL_543;
        if ( v14 >= 100 )
          goto LABEL_545;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        switch ( g_scenario )
        {
          case 2:
            if ( check_flag(447) )
            {
              v77 = name2id("kaiwa12");
              make_kaiwawin(v77, 1, P(t));
            }
            else
            {
              flag_on(447);
              v76 = name2id("kaiwa12");
              make_kaiwawin(v76, 0, P(t));
            }
            break;
          case 4:
            if ( check_flag(448) )
            {
              v79 = name2id("kaiwa12");
              make_kaiwawin(v79, 117, P(t));
            }
            else
            {
              flag_on(448);
              v78 = name2id("kaiwa12");
              make_kaiwawin(v78, 116, P(t));
            }
            break;
          case 9:
            if ( check_flag(449) )
            {
              v81 = name2id("kaiwa12");
              make_kaiwawin(v81, 421, P(t));
            }
            else
            {
              flag_on(449);
              v80 = name2id("kaiwa12");
              make_kaiwawin(v80, 420, P(t));
            }
            break;
          default:
            goto LABEL_543;
        }
        ++t->at<u8>(24);
      }
      return;
    case 0x8E:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v14 = mem<u32>(a1 + 16);
        if ( v14 == 1 )
          goto LABEL_543;
        if ( v14 >= 100 )
          goto LABEL_545;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        switch ( g_scenario )
        {
          case 2:
            if ( check_flag(450) )
            {
              v83 = name2id("kaiwa12");
              make_kaiwawin(v83, 3, P(t));
            }
            else
            {
              flag_on(450);
              v82 = name2id("kaiwa12");
              make_kaiwawin(v82, 2, P(t));
            }
            break;
          case 3:
            if ( check_flag(801) )
            {
              if ( check_flag(452) )
              {
                v87 = name2id("kaiwa12");
                make_kaiwawin(v87, 91, P(t));
              }
              else
              {
                flag_on(452);
                v86 = name2id("kaiwa12");
                make_kaiwawin(v86, 90, P(t));
              }
            }
            else if ( check_flag(451) )
            {
              v85 = name2id("kaiwa12");
              make_kaiwawin(v85, 51, P(t));
            }
            else
            {
              flag_on(451);
              v84 = name2id("kaiwa12");
              make_kaiwawin(v84, 50, P(t));
            }
            break;
          case 4:
            if ( check_flag(453) )
            {
              v89 = name2id("kaiwa12");
              make_kaiwawin(v89, 155, P(t));
            }
            else
            {
              flag_on(453);
              v88 = name2id("kaiwa12");
              make_kaiwawin(v88, 154, P(t));
            }
            break;
          case 5:
            if ( check_flag(932) )
            {
              if ( check_flag(455) )
              {
                v93 = name2id("kaiwa12");
                make_kaiwawin(v93, 225, P(t));
              }
              else
              {
                flag_on(455);
                v92 = name2id("kaiwa12");
                make_kaiwawin(v92, 224, P(t));
              }
            }
            else if ( check_flag(454) )
            {
              v91 = name2id("kaiwa12");
              make_kaiwawin(v91, 185, P(t));
            }
            else
            {
              flag_on(454);
              v90 = name2id("kaiwa12");
              make_kaiwawin(v90, 184, P(t));
            }
            break;
          case 9:
            if ( check_flag(456) )
            {
              v95 = name2id("kaiwa12");
              make_kaiwawin(v95, 423, P(t));
            }
            else
            {
              flag_on(456);
              v94 = name2id("kaiwa12");
              make_kaiwawin(v94, 422, P(t));
            }
            break;
          default:
            goto LABEL_543;
        }
        ++t->at<u8>(24);
      }
      return;
    case 0x8F:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v14 = mem<u32>(a1 + 16);
        if ( v14 == 1 )
          goto LABEL_543;
        if ( v14 >= 100 )
          goto LABEL_545;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        if ( g_scenario == 2 )
        {
          if ( check_flag(457) )
          {
            v97 = name2id("kaiwa12");
            make_kaiwawin(v97, 5, P(t));
          }
          else
          {
            flag_on(457);
            v96 = name2id("kaiwa12");
            make_kaiwawin(v96, 4, P(t));
          }
        }
        else
        {
          if ( g_scenario != 9 )
            goto LABEL_543;
          if ( check_flag(458) )
          {
            v99 = name2id("kaiwa12");
            make_kaiwawin(v99, 425, P(t));
          }
          else
          {
            flag_on(458);
            v98 = name2id("kaiwa12");
            make_kaiwawin(v98, 424, P(t));
          }
        }
        ++t->at<u8>(24);
      }
      return;
    case 0x90:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v14 = mem<u32>(a1 + 16);
        if ( v14 == 1 )
          goto LABEL_543;
        if ( v14 >= 100 )
          goto LABEL_545;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        switch ( g_scenario )
        {
          case 2:
            if ( check_flag(459) )
            {
              v101 = name2id("kaiwa12");
              make_kaiwawin(v101, 7, P(t));
            }
            else
            {
              flag_on(459);
              v100 = name2id("kaiwa12");
              make_kaiwawin(v100, 6, P(t));
            }
            break;
          case 3:
            if ( check_flag(801) )
            {
              if ( check_flag(460) )
              {
                v105 = name2id("kaiwa12");
                make_kaiwawin(v105, 97, P(t));
              }
              else
              {
                flag_on(460);
                v104 = name2id("kaiwa12");
                make_kaiwawin(v104, 96, P(t));
              }
            }
            else if ( check_flag(459) )
            {
              v103 = name2id("kaiwa12");
              make_kaiwawin(v103, 57, P(t));
            }
            else
            {
              flag_on(459);
              v102 = name2id("kaiwa12");
              make_kaiwawin(v102, 56, P(t));
            }
            break;
          case 4:
            if ( check_flag(908) )
            {
              if ( check_flag(462) )
              {
                v109 = name2id("kaiwa12");
                make_kaiwawin(v109, 159, P(t));
              }
              else
              {
                flag_on(462);
                v108 = name2id("kaiwa12");
                make_kaiwawin(v108, 158, P(t));
              }
            }
            else if ( check_flag(461) )
            {
              v107 = name2id("kaiwa12");
              make_kaiwawin(v107, 121, P(t));
            }
            else
            {
              flag_on(461);
              v106 = name2id("kaiwa12");
              make_kaiwawin(v106, 120, P(t));
            }
            break;
          default:
            goto LABEL_543;
        }
        ++t->at<u8>(24);
      }
      return;
    case 0x91:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v14 = mem<u32>(a1 + 16);
        if ( v14 == 1 )
          goto LABEL_543;
        if ( v14 >= 100 )
          goto LABEL_545;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        switch ( g_scenario )
        {
          case 2:
            if ( check_flag(463) )
            {
              v111 = name2id("kaiwa12");
              make_kaiwawin(v111, 9, P(t));
            }
            else
            {
              flag_on(463);
              v110 = name2id("kaiwa12");
              make_kaiwawin(v110, 8, P(t));
            }
            break;
          case 4:
            if ( check_flag(908) )
            {
              if ( check_flag(465) )
              {
                v115 = name2id("kaiwa12");
                make_kaiwawin(v115, 157, P(t));
              }
              else
              {
                flag_on(465);
                v114 = name2id("kaiwa12");
                make_kaiwawin(v114, 156, P(t));
              }
            }
            else if ( check_flag(464) )
            {
              v113 = name2id("kaiwa12");
              make_kaiwawin(v113, 119, P(t));
            }
            else
            {
              flag_on(464);
              v112 = name2id("kaiwa12");
              make_kaiwawin(v112, 118, P(t));
            }
            break;
          case 5:
            if ( check_flag(932) )
            {
              if ( check_flag(467) )
              {
                v119 = name2id("kaiwa12");
                make_kaiwawin(v119, 223, P(t));
              }
              else
              {
                flag_on(467);
                v118 = name2id("kaiwa12");
                make_kaiwawin(v118, 222, P(t));
              }
            }
            else if ( check_flag(466) )
            {
              v117 = name2id("kaiwa12");
              make_kaiwawin(v117, 183, P(t));
            }
            else
            {
              flag_on(466);
              v116 = name2id("kaiwa12");
              make_kaiwawin(v116, 182, P(t));
            }
            break;
          case 6:
            if ( check_flag(965) )
            {
              if ( check_flag(469) )
              {
                v123 = name2id("kaiwa12");
                make_kaiwawin(v123, 304, P(t));
              }
              else
              {
                flag_on(469);
                v122 = name2id("kaiwa12");
                make_kaiwawin(v122, 303, P(t));
              }
            }
            else if ( check_flag(468) )
            {
              v121 = name2id("kaiwa12");
              make_kaiwawin(v121, 262, P(t));
            }
            else
            {
              flag_on(468);
              v120 = name2id("kaiwa12");
              make_kaiwawin(v120, 261, P(t));
            }
            break;
          case 7:
            if ( check_flag(470) )
            {
              v125 = name2id("kaiwa12");
              make_kaiwawin(v125, 342, P(t));
            }
            else
            {
              flag_on(470);
              v124 = name2id("kaiwa12");
              make_kaiwawin(v124, 341, P(t));
            }
            break;
          case 8:
            if ( check_flag(471) )
            {
              v127 = name2id("kaiwa12");
              make_kaiwawin(v127, 381, P(t));
            }
            else
            {
              flag_on(471);
              v126 = name2id("kaiwa12");
              make_kaiwawin(v126, 380, P(t));
            }
            break;
          case 10:
            if ( check_flag(472) )
            {
              v129 = name2id("kaiwa12");
              make_kaiwawin(v129, 471, P(t));
            }
            else
            {
              flag_on(472);
              v128 = name2id("kaiwa12");
              make_kaiwawin(v128, 470, P(t));
            }
            break;
          default:
            goto LABEL_543;
        }
        ++t->at<u8>(24);
      }
      return;
    case 0x92:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v14 = mem<u32>(a1 + 16);
        if ( v14 == 1 )
          goto LABEL_543;
        if ( v14 >= 100 )
          goto LABEL_545;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        switch ( g_scenario )
        {
          case 3:
            if ( check_flag(801) )
            {
              if ( check_flag(476) )
              {
                v133 = name2id("kaiwa12");
                make_kaiwawin(v133, 95, P(t));
              }
              else
              {
                flag_on(476);
                v132 = name2id("kaiwa12");
                make_kaiwawin(v132, 94, P(t));
              }
            }
            else if ( check_flag(475) )
            {
              v131 = name2id("kaiwa12");
              make_kaiwawin(v131, 55, P(t));
            }
            else
            {
              flag_on(475);
              v130 = name2id("kaiwa12");
              make_kaiwawin(v130, 54, P(t));
            }
            break;
          case 5:
            if ( check_flag(932) )
            {
              if ( check_flag(478) )
              {
                v137 = name2id("kaiwa12");
                make_kaiwawin(v137, 221, P(t));
              }
              else
              {
                flag_on(478);
                v136 = name2id("kaiwa12");
                make_kaiwawin(v136, 220, P(t));
              }
            }
            else if ( check_flag(477) )
            {
              v135 = name2id("kaiwa12");
              make_kaiwawin(v135, 181, P(t));
            }
            else
            {
              flag_on(477);
              v134 = name2id("kaiwa12");
              make_kaiwawin(v134, 180, P(t));
            }
            break;
          case 6:
            if ( check_flag(965) )
            {
              if ( check_flag(480) )
              {
                v141 = name2id("kaiwa12");
                make_kaiwawin(v141, 302, P(t));
              }
              else
              {
                flag_on(480);
                v140 = name2id("kaiwa12");
                make_kaiwawin(v140, 301, P(t));
              }
            }
            else if ( check_flag(479) )
            {
              v139 = name2id("kaiwa12");
              make_kaiwawin(v139, 260, P(t));
            }
            else
            {
              flag_on(479);
              v138 = name2id("kaiwa12");
              make_kaiwawin(v138, 259, P(t));
            }
            break;
          case 10:
            if ( check_flag(481) )
            {
              v143 = name2id("kaiwa12");
              make_kaiwawin(v143, 477, P(t));
            }
            else
            {
              flag_on(481);
              v142 = name2id("kaiwa12");
              make_kaiwawin(v142, 476, P(t));
            }
            break;
          default:
            goto LABEL_543;
        }
        ++t->at<u8>(24);
      }
      return;
    case 0x93:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v14 = mem<u32>(a1 + 16);
        if ( v14 == 1 )
          goto LABEL_543;
        if ( v14 >= 100 )
          goto LABEL_545;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        switch ( g_scenario )
        {
          case 4:
            if ( check_flag(908) )
            {
              if ( check_flag(483) )
              {
                v147 = name2id("kaiwa12");
                make_kaiwawin(v147, 161, P(t));
              }
              else
              {
                flag_on(483);
                v146 = name2id("kaiwa12");
                make_kaiwawin(v146, 160, P(t));
              }
            }
            else if ( check_flag(482) )
            {
              v145 = name2id("kaiwa12");
              make_kaiwawin(v145, 123, P(t));
            }
            else
            {
              flag_on(482);
              v144 = name2id("kaiwa12");
              make_kaiwawin(v144, 122, P(t));
            }
            break;
          case 5:
            if ( check_flag(932) )
            {
              if ( check_flag(485) )
              {
                v151 = name2id("kaiwa12");
                make_kaiwawin(v151, 227, P(t));
              }
              else
              {
                flag_on(485);
                v150 = name2id("kaiwa12");
                make_kaiwawin(v150, 226, P(t));
              }
            }
            else if ( check_flag(484) )
            {
              v149 = name2id("kaiwa12");
              make_kaiwawin(v149, 187, P(t));
            }
            else
            {
              flag_on(484);
              v148 = name2id("kaiwa12");
              make_kaiwawin(v148, 186, P(t));
            }
            break;
          case 6:
            if ( check_flag(965) )
            {
              if ( check_flag(487) )
              {
                v155 = name2id("kaiwa12");
                make_kaiwawin(v155, 308, P(t));
              }
              else
              {
                flag_on(487);
                v154 = name2id("kaiwa12");
                make_kaiwawin(v154, 307, P(t));
              }
            }
            else if ( check_flag(486) )
            {
              v153 = name2id("kaiwa12");
              make_kaiwawin(v153, 266, P(t));
            }
            else
            {
              flag_on(486);
              v152 = name2id("kaiwa12");
              make_kaiwawin(v152, 265, P(t));
            }
            break;
          case 9:
            if ( check_flag(488) )
            {
              v157 = name2id("kaiwa12");
              make_kaiwawin(v157, 427, P(t));
            }
            else
            {
              flag_on(488);
              v156 = name2id("kaiwa12");
              make_kaiwawin(v156, 426, P(t));
            }
            break;
          default:
            goto LABEL_543;
        }
        ++t->at<u8>(24);
      }
      return;
    case 0x94:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v14 = mem<u32>(a1 + 16);
        if ( v14 == 1 )
          goto LABEL_543;
        if ( v14 >= 100 )
          goto LABEL_545;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        switch ( g_scenario )
        {
          case 3:
            if ( check_flag(801) )
            {
              if ( check_flag(517) )
              {
                v161 = name2id("kaiwa12");
                make_kaiwawin(v161, 103, P(t));
              }
              else
              {
                flag_on(517);
                v160 = name2id("kaiwa12");
                make_kaiwawin(v160, 102, P(t));
              }
            }
            else if ( check_flag(516) )
            {
              v159 = name2id("kaiwa12");
              make_kaiwawin(v159, 63, P(t));
            }
            else
            {
              flag_on(516);
              v158 = name2id("kaiwa12");
              make_kaiwawin(v158, 62, P(t));
            }
            break;
          case 4:
            if ( check_flag(518) )
            {
              v163 = name2id("kaiwa12");
              make_kaiwawin(v163, 127, P(t));
            }
            else
            {
              flag_on(518);
              v162 = name2id("kaiwa12");
              make_kaiwawin(v162, 126, P(t));
            }
            break;
          case 7:
            if ( check_flag(519) )
            {
              v165 = name2id("kaiwa12");
              make_kaiwawin(v165, 351, P(t));
            }
            else
            {
              flag_on(519);
              v164 = name2id("kaiwa12");
              make_kaiwawin(v164, 350, P(t));
            }
            break;
          case 9:
            if ( check_flag(520) )
            {
              v167 = name2id("kaiwa12");
              make_kaiwawin(v167, 433, P(t));
            }
            else
            {
              flag_on(520);
              v166 = name2id("kaiwa12");
              make_kaiwawin(v166, 432, P(t));
            }
            break;
          case 10:
            if ( check_flag(521) )
            {
              v169 = name2id("kaiwa12");
              make_kaiwawin(v169, 483, P(t));
            }
            else
            {
              flag_on(521);
              v168 = name2id("kaiwa12");
              make_kaiwawin(v168, 482, P(t));
            }
            break;
          default:
            goto LABEL_543;
        }
        ++t->at<u8>(24);
      }
      return;
    case 0x95:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v14 = mem<u32>(a1 + 16);
        if ( v14 == 1 )
          goto LABEL_543;
        if ( v14 >= 100 )
          goto LABEL_545;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        switch ( g_scenario )
        {
          case 3:
            if ( check_flag(801) )
            {
              if ( check_flag(523) )
              {
                v173 = name2id("kaiwa12");
                make_kaiwawin(v173, 105, P(t));
              }
              else
              {
                flag_on(523);
                v172 = name2id("kaiwa12");
                make_kaiwawin(v172, 104, P(t));
              }
            }
            else if ( check_flag(522) )
            {
              v171 = name2id("kaiwa12");
              make_kaiwawin(v171, 65, P(t));
            }
            else
            {
              flag_on(522);
              v170 = name2id("kaiwa12");
              make_kaiwawin(v170, 64, P(t));
            }
            break;
          case 6:
            if ( check_flag(965) )
            {
              if ( check_flag(525) )
              {
                v177 = name2id("kaiwa12");
                make_kaiwawin(v177, 311, P(t));
              }
              else
              {
                flag_on(525);
                v176 = name2id("kaiwa12");
                make_kaiwawin(v176, 310, P(t));
              }
            }
            else if ( check_flag(524) )
            {
              v175 = name2id("kaiwa12");
              make_kaiwawin(v175, 271, P(t));
            }
            else
            {
              flag_on(524);
              v174 = name2id("kaiwa12");
              make_kaiwawin(v174, 270, P(t));
            }
            break;
          case 9:
            if ( check_flag(526) )
            {
              v179 = name2id("kaiwa12");
              make_kaiwawin(v179, 431, P(t));
            }
            else
            {
              flag_on(526);
              v178 = name2id("kaiwa12");
              make_kaiwawin(v178, 430, P(t));
            }
            break;
          default:
            goto LABEL_543;
        }
        ++t->at<u8>(24);
      }
      return;
    case 0x96:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v14 = mem<u32>(a1 + 16);
        if ( v14 == 1 )
          goto LABEL_543;
        if ( v14 >= 100 )
          goto LABEL_545;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        switch ( g_scenario )
        {
          case 3:
            if ( check_flag(801) )
            {
              if ( check_flag(528) )
              {
                v183 = name2id("kaiwa12");
                make_kaiwawin(v183, 107, P(t));
              }
              else
              {
                flag_on(528);
                v182 = name2id("kaiwa12");
                make_kaiwawin(v182, 106, P(t));
              }
            }
            else if ( check_flag(527) )
            {
              v181 = name2id("kaiwa12");
              make_kaiwawin(v181, 67, P(t));
            }
            else
            {
              flag_on(527);
              v180 = name2id("kaiwa12");
              make_kaiwawin(v180, 66, P(t));
            }
            break;
          case 5:
            if ( check_flag(932) )
            {
              if ( check_flag(530) )
              {
                v187 = name2id("kaiwa12");
                make_kaiwawin(v187, 237, P(t));
              }
              else
              {
                flag_on(530);
                v186 = name2id("kaiwa12");
                make_kaiwawin(v186, 236, P(t));
              }
            }
            else if ( check_flag(529) )
            {
              v185 = name2id("kaiwa12");
              make_kaiwawin(v185, 197, P(t));
            }
            else
            {
              flag_on(529);
              v184 = name2id("kaiwa12");
              make_kaiwawin(v184, 196, P(t));
            }
            break;
          case 6:
            if ( check_flag(965) )
            {
              if ( check_flag(532) )
              {
                v191 = name2id("kaiwa12");
                make_kaiwawin(v191, 313, P(t));
              }
              else
              {
                flag_on(532);
                v190 = name2id("kaiwa12");
                make_kaiwawin(v190, 312, P(t));
              }
            }
            else if ( check_flag(531) )
            {
              v189 = name2id("kaiwa12");
              make_kaiwawin(v189, 273, P(t));
            }
            else
            {
              flag_on(531);
              v188 = name2id("kaiwa12");
              make_kaiwawin(v188, 272, P(t));
            }
            break;
          default:
            goto LABEL_543;
        }
        ++t->at<u8>(24);
      }
      return;
    case 0x97:
      if ( mem<u8>(a1 + 24) != 1 )
      {
        if ( mem<u8>(a1 + 24) )
          return;
        mem<u32>(a1 + 16) = 0;
        switch ( g_scenario )
        {
          case 4:
            if ( check_flag(908) )
            {
              if ( check_flag(535) )
              {
                v195 = name2id("kaiwa12");
                make_kaiwawin(v195, 163, P(t));
              }
              else
              {
                flag_on(535);
                v194 = name2id("kaiwa12");
                make_kaiwawin(v194, 162, P(t));
              }
            }
            else if ( check_flag(534) )
            {
              v193 = name2id("kaiwa12");
              make_kaiwawin(v193, 129, P(t));
            }
            else
            {
              flag_on(534);
              v192 = name2id("kaiwa12");
              make_kaiwawin(v192, 128, P(t));
            }
LABEL_541:
            ++t->at<u8>(24);
            return;
          case 7:
            if ( check_flag(536) )
            {
              v197 = name2id("kaiwa12");
              make_kaiwawin(v197, 357, P(t));
            }
            else
            {
              flag_on(536);
              v196 = name2id("kaiwa12");
              make_kaiwawin(v196, 356, P(t));
            }
            goto LABEL_541;
          case 10:
            if ( check_flag(537) )
            {
              v199 = name2id("kaiwa12");
              make_kaiwawin(v199, 485, P(t));
            }
            else
            {
              flag_on(537);
              v198 = name2id("kaiwa12");
              make_kaiwawin(v198, 484, P(t));
            }
            goto LABEL_541;
        }
        goto LABEL_543;
      }
      v14 = mem<u32>(a1 + 16);
      if ( v14 == 1 )
      {
LABEL_543:
        mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
        return kill_task(P(a1));
      }
      if ( v14 >= 100 )
      {
LABEL_545:
        mem<u32>(a1 + 16) = 0;
        v200 = v14 - 100;
        v201 = name2id("kaiwa12");
        return make_kaiwawin(v201, v200, P(t));
      }
      return;
    default:
      return;
  }
}

// 8005C048 script02_120__FP7task_st
void script02_120(task_st* t) {
    u64 v2 = 0;
    u64 v3 = 0;
    u64 v4 = 0;
    u64 v5 = 0;
    u64 v6 = 0;
    u64 v7 = 0;
    u64 v8 = 0;
    u64 v9 = 0;
    u64 v10 = 0;
    u64 v11 = 0;
    s32 v12 = 0;
    u64 v13 = 0;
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
    u64 v24 = 0;
    u64 v25 = 0;
    u64 v26 = 0;
    u64 v27 = 0;
    u64 v28 = 0;
    u64 v29 = 0;
    u64 v30 = 0;
    u64 v31 = 0;
    u64 v32 = 0;
    s32 v33 = 0;
    u64 v34 = 0;
    u64 v35 = 0;
    u64 v36 = 0;
    u64 v37 = 0;
    u64 v38 = 0;
    u64 v39 = 0;
    u64 v40 = 0;
    u64 v41 = 0;
    u64 v42 = 0;
    u64 v43 = 0;
    u64 v44 = 0;
    u64 v45 = 0;
    u64 v46 = 0;
    u64 v47 = 0;
    u64 v48 = 0;
    u64 v49 = 0;
    u64 v50 = 0;
    u64 v51 = 0;
    u64 v52 = 0;
    u64 v53 = 0;
    u64 v54 = 0;
    u64 v55 = 0;
    u64 v56 = 0;
    u64 v57 = 0;
    u64 v58 = 0;
    u64 v59 = 0;
    u64 v60 = 0;
    u64 v61 = 0;
    u64 v62 = 0;
    u64 v63 = 0;
    u64 v64 = 0;
    u64 v65 = 0;
    u64 v66 = 0;
    u64 v67 = 0;
    u64 v68 = 0;
    u64 v69 = 0;
    u64 v70 = 0;
    u64 v71 = 0;
    u64 v72 = 0;
    u64 v73 = 0;
    u64 v74 = 0;
    u64 v75 = 0;
    u64 v76 = 0;
    u64 v77 = 0;
    u64 v78 = 0;
    u64 v79 = 0;
    u64 v80 = 0;
    u64 v81 = 0;
    u64 v82 = 0;
    u64 v83 = 0;
    u64 v84 = 0;
    u64 v85 = 0;
    u64 v86 = 0;
    u64 v87 = 0;
    u64 v88 = 0;
    u64 v89 = 0;
    u64 v90 = 0;
    u64 v91 = 0;
    u64 v92 = 0;
    u64 v93 = 0;
    u64 v94 = 0;
    u64 v95 = 0;
    u64 v96 = 0;
    u64 v97 = 0;
    u64 v98 = 0;
    u64 v99 = 0;
    u64 v100 = 0;
    u64 v101 = 0;
    u64 v102 = 0;
    u64 v103 = 0;
    u64 v104 = 0;
    u64 v105 = 0;
    u64 v106 = 0;
    u64 v107 = 0;
    u64 v108 = 0;
    u64 v109 = 0;
    u64 v110 = 0;
    u64 v111 = 0;
    u64 v112 = 0;
    u64 v113 = 0;
    u64 v114 = 0;
    u64 v115 = 0;
    u64 v116 = 0;
    u64 v117 = 0;
    u64 v118 = 0;
    u64 v119 = 0;
    u64 v120 = 0;
    u64 v121 = 0;
    u64 v122 = 0;
    u64 v123 = 0;
    u64 v124 = 0;
    u64 v125 = 0;
    u64 v126 = 0;
    u64 v127 = 0;
    u64 v128 = 0;
    u64 v129 = 0;
    u64 v130 = 0;
    u64 v131 = 0;
    u64 v132 = 0;
    u64 v133 = 0;
    u64 v134 = 0;
    u64 v135 = 0;
    u64 v136 = 0;
    u64 v137 = 0;
    u64 v138 = 0;
    u64 v139 = 0;
    u64 v140 = 0;
    u64 v141 = 0;
    u64 v142 = 0;
    u64 v143 = 0;
    u64 v144 = 0;
    u64 v145 = 0;
    u64 v146 = 0;
    u64 v147 = 0;
    u64 v148 = 0;
    u64 v149 = 0;
    u64 v150 = 0;
    u64 v151 = 0;
    u64 v152 = 0;
    u64 v153 = 0;
    u64 v154 = 0;
    u64 v155 = 0;
    u64 v156 = 0;
    u64 v157 = 0;
    u64 v158 = 0;
    u64 v159 = 0;
    u64 v160 = 0;
    u64 v161 = 0;
    u64 v162 = 0;
    u64 v163 = 0;
    u64 v164 = 0;
    u64 v165 = 0;
    u64 v166 = 0;
    u64 v167 = 0;
    u64 v168 = 0;
    u64 v169 = 0;
    u64 v170 = 0;
    u64 v171 = 0;
    u64 v172 = 0;
    u64 v173 = 0;
    u64 v174 = 0;
    u64 v175 = 0;
    u64 v176 = 0;
    u64 v177 = 0;
    u64 v178 = 0;
    u64 v179 = 0;
    u64 v180 = 0;
    u64 v181 = 0;
    u64 v182 = 0;
    u64 v183 = 0;
    u64 v184 = 0;
    u64 v185 = 0;
    u64 v186 = 0;
    u64 v187 = 0;
    u64 v188 = 0;
    u64 v189 = 0;
    u64 v190 = 0;
    u64 v191 = 0;
    u64 v192 = 0;
    u64 v193 = 0;
    u64 v194 = 0;
    u64 v195 = 0;
    u64 v196 = 0;
    u64 v197 = 0;
    u64 v198 = 0;
    u64 v199 = 0;
    u64 v200 = 0;
    u64 v201 = 0;
    u64 v202 = 0;
    u64 v203 = 0;
    u64 v204 = 0;
    u64 v205 = 0;
    u64 v206 = 0;
    u64 v207 = 0;
    u64 v208 = 0;
    u64 v209 = 0;
    u64 v210 = 0;
    u64 v211 = 0;
    u64 v212 = 0;
    u64 v213 = 0;
    u64 v214 = 0;
    u64 v215 = 0;
    u64 v216 = 0;
    u64 v217 = 0;
    u64 v218 = 0;
    u64 v219 = 0;
    u64 v220 = 0;
    u64 v221 = 0;
    u64 v222 = 0;
    u64 v223 = 0;
    u64 v224 = 0;
    u64 v225 = 0;
    u64 v226 = 0;
    s16 v227 = 0;
    u64 v228 = 0;
    u64 v229 = 0;
    u64 v230 = 0;
    u64 v231 = 0;
    u64 v232 = 0;
    u64 v233 = 0;
    u64 v234 = 0;
    u64 v235 = 0;
    u64 v236 = 0;
    u64 v237 = 0;
    u64 v238 = 0;
    u64 v239 = 0;
    u64 v240 = 0;
    u64 v241 = 0;
    u64 v242 = 0;
    u64 v243 = 0;
    u64 v244 = 0;
    u64 v245 = 0;
    u64 v246 = 0;
    u64 v247 = 0;
    u64 v248 = 0;
    s16 v249 = 0;
    u64 v250 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  switch ( mem<u16>(a1 + 40) )
  {
    case 0x98:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v12 = mem<u32>(a1 + 16);
        if ( v12 == 1 )
          goto LABEL_635;
        if ( v12 >= 100 )
          goto LABEL_637;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        switch ( g_scenario )
        {
          case 4:
            if ( check_flag(908) )
            {
              if ( check_flag(539) )
              {
                v5 = name2id("kaiwa12");
                make_kaiwawin(v5, 165, P(t));
              }
              else
              {
                flag_on(539);
                v4 = name2id("kaiwa12");
                make_kaiwawin(v4, 164, P(t));
              }
            }
            else if ( check_flag(538) )
            {
              v3 = name2id("kaiwa12");
              make_kaiwawin(v3, 131, P(t));
            }
            else
            {
              flag_on(538);
              v2 = name2id("kaiwa12");
              make_kaiwawin(v2, 130, P(t));
            }
            break;
          case 6:
            if ( check_flag(965) )
            {
              if ( check_flag(541) )
              {
                v9 = name2id("kaiwa12");
                make_kaiwawin(v9, 317, P(t));
              }
              else
              {
                flag_on(541);
                v8 = name2id("kaiwa12");
                make_kaiwawin(v8, 316, P(t));
              }
            }
            else if ( check_flag(540) )
            {
              v7 = name2id("kaiwa12");
              make_kaiwawin(v7, 277, P(t));
            }
            else
            {
              flag_on(540);
              v6 = name2id("kaiwa12");
              make_kaiwawin(v6, 276, P(t));
            }
            break;
          case 7:
            if ( check_flag(542) )
            {
              v11 = name2id("kaiwa12");
              make_kaiwawin(v11, 353, P(t));
            }
            else
            {
              flag_on(542);
              v10 = name2id("kaiwa12");
              make_kaiwawin(v10, 352, P(t));
            }
            break;
          default:
            goto LABEL_635;
        }
        ++t->at<u8>(24);
      }
      return;
    case 0x99:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v12 = mem<u32>(a1 + 16);
        if ( v12 == 1 )
          goto LABEL_635;
        if ( v12 >= 100 )
          goto LABEL_637;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        switch ( g_scenario )
        {
          case 4:
            if ( check_flag(584) )
            {
              v14 = name2id("kaiwa12");
              make_kaiwawin(v14, 137, P(t));
            }
            else
            {
              flag_on(584);
              v13 = name2id("kaiwa12");
              make_kaiwawin(v13, 136, P(t));
            }
            break;
          case 6:
            if ( check_flag(965) )
            {
              if ( check_flag(586) )
              {
                v18 = name2id("kaiwa12");
                make_kaiwawin(v18, 327, P(t));
              }
              else
              {
                flag_on(586);
                v17 = name2id("kaiwa12");
                make_kaiwawin(v17, 326, P(t));
              }
            }
            else if ( check_flag(585) )
            {
              v16 = name2id("kaiwa12");
              make_kaiwawin(v16, 287, P(t));
            }
            else
            {
              flag_on(585);
              v15 = name2id("kaiwa12");
              make_kaiwawin(v15, 286, P(t));
            }
            break;
          case 8:
            if ( check_flag(587) )
            {
              v20 = name2id("kaiwa12");
              make_kaiwawin(v20, 404, P(t));
            }
            else
            {
              flag_on(587);
              v19 = name2id("kaiwa12");
              make_kaiwawin(v19, 403, P(t));
            }
            break;
          case 10:
            if ( check_flag(588) )
            {
              v22 = name2id("kaiwa12");
              make_kaiwawin(v22, 495, P(t));
            }
            else
            {
              flag_on(588);
              v21 = name2id("kaiwa12");
              make_kaiwawin(v21, 494, P(t));
            }
            break;
          default:
            goto LABEL_635;
        }
        ++t->at<u8>(24);
      }
      return;
    case 0x9A:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v33 = mem<u32>(a1 + 16);
        if ( v33 == 1 )
          goto LABEL_635;
        if ( v33 >= 100 )
          goto LABEL_574;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        switch ( g_scenario )
        {
          case 3:
            v23 = name2id("kaiwa11");
            make_kaiwawin(v23, 500, P(t));
            break;
          case 4:
            v24 = name2id("kaiwa11");
            make_kaiwawin(v24, 546, P(t));
            break;
          case 5:
            if ( check_flag(932) )
            {
              v26 = name2id("kaiwa11");
              make_kaiwawin(v26, 618, P(t));
            }
            else
            {
              v25 = name2id("kaiwa11");
              make_kaiwawin(v25, 586, P(t));
            }
            break;
          case 6:
            v27 = name2id("kaiwa11");
            make_kaiwawin(v27, 630, P(t));
            break;
          case 7:
            v28 = name2id("kaiwa11");
            make_kaiwawin(v28, 686, P(t));
            break;
          case 8:
            v29 = name2id("kaiwa11");
            make_kaiwawin(v29, 711, P(t));
            break;
          case 9:
            if ( check_flag(1146) )
            {
              v31 = name2id("kaiwa11");
              make_kaiwawin(v31, 761, P(t));
            }
            else
            {
              v30 = name2id("kaiwa11");
              make_kaiwawin(v30, 740, P(t));
            }
            break;
          case 10:
            v32 = name2id("kaiwa11");
            make_kaiwawin(v32, 786, P(t));
            break;
          default:
            goto LABEL_635;
        }
        ++t->at<u8>(24);
      }
      return;
    case 0x9B:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v33 = mem<u32>(a1 + 16);
        if ( v33 == 1 )
          goto LABEL_635;
        if ( v33 >= 100 )
          goto LABEL_574;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        switch ( g_scenario )
        {
          case 3:
            v34 = name2id("kaiwa11");
            make_kaiwawin(v34, 501, P(t));
            break;
          case 6:
            if ( check_flag(589) )
            {
              v36 = name2id("kaiwa11");
              make_kaiwawin(v36, 632, P(t));
            }
            else
            {
              flag_on(589);
              v35 = name2id("kaiwa11");
              make_kaiwawin(v35, 631, P(t));
            }
            break;
          case 8:
            if ( check_flag(590) )
            {
              v38 = name2id("kaiwa11");
              make_kaiwawin(v38, 713, P(t));
            }
            else
            {
              flag_on(590);
              v37 = name2id("kaiwa11");
              make_kaiwawin(v37, 712, P(t));
            }
            break;
          case 9:
            if ( check_flag(1146) )
            {
              v40 = name2id("kaiwa11");
              make_kaiwawin(v40, 762, P(t));
            }
            else
            {
              v39 = name2id("kaiwa11");
              make_kaiwawin(v39, 741, P(t));
            }
            break;
          case 10:
            v41 = name2id("kaiwa11");
            make_kaiwawin(v41, 787, P(t));
            break;
          default:
            goto LABEL_635;
        }
        ++t->at<u8>(24);
      }
      return;
    case 0x9C:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v33 = mem<u32>(a1 + 16);
        if ( v33 == 1 )
          goto LABEL_635;
        if ( v33 >= 100 )
          goto LABEL_574;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        switch ( g_scenario )
        {
          case 3:
            v42 = name2id("kaiwa11");
            make_kaiwawin(v42, 503, P(t));
            break;
          case 4:
            v43 = name2id("kaiwa11");
            make_kaiwawin(v43, 547, P(t));
            break;
          case 5:
            v44 = name2id("kaiwa11");
            make_kaiwawin(v44, 587, P(t));
            break;
          case 6:
            if ( check_flag(593) )
            {
              v46 = name2id("kaiwa11");
              make_kaiwawin(v46, 636, P(t));
            }
            else
            {
              flag_on(593);
              v45 = name2id("kaiwa11");
              make_kaiwawin(v45, 635, P(t));
            }
            break;
          case 7:
            v47 = name2id("kaiwa11");
            make_kaiwawin(v47, 687, P(t));
            break;
          case 8:
            v48 = name2id("kaiwa11");
            make_kaiwawin(v48, 716, P(t));
            break;
          case 9:
            if ( check_flag(1146) )
            {
              v50 = name2id("kaiwa11");
              make_kaiwawin(v50, 765, P(t));
            }
            else
            {
              v49 = name2id("kaiwa11");
              make_kaiwawin(v49, 744, P(t));
            }
            break;
          case 10:
            v51 = name2id("kaiwa11");
            make_kaiwawin(v51, 790, P(t));
            break;
          default:
            goto LABEL_635;
        }
        ++t->at<u8>(24);
      }
      return;
    case 0x9D:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v33 = mem<u32>(a1 + 16);
        if ( v33 == 1 )
          goto LABEL_635;
        if ( v33 >= 100 )
          goto LABEL_574;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        switch ( g_scenario )
        {
          case 3:
            v52 = name2id("kaiwa11");
            make_kaiwawin(v52, 504, P(t));
            break;
          case 4:
            v53 = name2id("kaiwa11");
            make_kaiwawin(v53, 548, P(t));
            break;
          case 5:
            v54 = name2id("kaiwa11");
            make_kaiwawin(v54, 588, P(t));
            break;
          case 6:
            if ( check_flag(594) )
            {
              v56 = name2id("kaiwa11");
              make_kaiwawin(v56, 638, P(t));
            }
            else
            {
              flag_on(594);
              v55 = name2id("kaiwa11");
              make_kaiwawin(v55, 637, P(t));
            }
            break;
          case 7:
            v57 = name2id("kaiwa11");
            make_kaiwawin(v57, 688, P(t));
            break;
          case 8:
            v58 = name2id("kaiwa11");
            make_kaiwawin(v58, 717, P(t));
            break;
          case 9:
            if ( check_flag(1146) )
            {
              v60 = name2id("kaiwa11");
              make_kaiwawin(v60, 766, P(t));
            }
            else
            {
              v59 = name2id("kaiwa11");
              make_kaiwawin(v59, 745, P(t));
            }
            break;
          case 10:
            v61 = name2id("kaiwa11");
            make_kaiwawin(v61, 791, P(t));
            break;
          default:
            goto LABEL_635;
        }
        ++t->at<u8>(24);
      }
      return;
    case 0x9E:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v33 = mem<u32>(a1 + 16);
        if ( v33 == 1 )
          goto LABEL_635;
        if ( v33 >= 100 )
          goto LABEL_574;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        switch ( g_scenario )
        {
          case 3:
            if ( check_flag(601) )
            {
              v63 = name2id("kaiwa11");
              make_kaiwawin(v63, 507, P(t));
            }
            else
            {
              flag_on(601);
              v62 = name2id("kaiwa11");
              make_kaiwawin(v62, 506, P(t));
            }
            break;
          case 4:
            if ( check_flag(602) )
            {
              v65 = name2id("kaiwa11");
              make_kaiwawin(v65, 550, P(t));
            }
            else
            {
              flag_on(602);
              v64 = name2id("kaiwa11");
              make_kaiwawin(v64, 549, P(t));
            }
            break;
          case 5:
            if ( check_flag(603) )
            {
              v67 = name2id("kaiwa11");
              make_kaiwawin(v67, 596, P(t));
            }
            else
            {
              flag_on(603);
              v66 = name2id("kaiwa11");
              make_kaiwawin(v66, 595, P(t));
            }
            break;
          case 6:
            if ( check_flag(604) )
            {
              v69 = name2id("kaiwa11");
              make_kaiwawin(v69, 646, P(t));
            }
            else
            {
              flag_on(604);
              v68 = name2id("kaiwa11");
              make_kaiwawin(v68, 645, P(t));
            }
            break;
          case 7:
            if ( check_flag(605) )
            {
              v71 = name2id("kaiwa11");
              make_kaiwawin(v71, 696, P(t));
            }
            else
            {
              flag_on(605);
              v70 = name2id("kaiwa11");
              make_kaiwawin(v70, 695, P(t));
            }
            break;
          default:
            goto LABEL_635;
        }
        ++t->at<u8>(24);
      }
      return;
    case 0x9F:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v33 = mem<u32>(a1 + 16);
        if ( v33 == 1 )
          goto LABEL_635;
        if ( v33 >= 100 )
          goto LABEL_574;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        switch ( g_scenario )
        {
          case 3:
            if ( check_flag(606) )
            {
              v73 = name2id("kaiwa11");
              make_kaiwawin(v73, 509, P(t));
            }
            else
            {
              flag_on(606);
              v72 = name2id("kaiwa11");
              make_kaiwawin(v72, 508, P(t));
            }
            break;
          case 4:
            if ( check_flag(607) )
            {
              v75 = name2id("kaiwa11");
              make_kaiwawin(v75, 552, P(t));
            }
            else
            {
              flag_on(607);
              v74 = name2id("kaiwa11");
              make_kaiwawin(v74, 551, P(t));
            }
            break;
          case 5:
            if ( check_flag(608) )
            {
              v77 = name2id("kaiwa11");
              make_kaiwawin(v77, 590, P(t));
            }
            else
            {
              flag_on(608);
              v76 = name2id("kaiwa11");
              make_kaiwawin(v76, 589, P(t));
            }
            break;
          case 6:
            if ( check_flag(609) )
            {
              v79 = name2id("kaiwa11");
              make_kaiwawin(v79, 641, P(t));
            }
            else
            {
              flag_on(609);
              v78 = name2id("kaiwa11");
              make_kaiwawin(v78, 640, P(t));
            }
            break;
          case 7:
            if ( check_flag(610) )
            {
              v81 = name2id("kaiwa11");
              make_kaiwawin(v81, 690, P(t));
            }
            else
            {
              flag_on(610);
              v80 = name2id("kaiwa11");
              make_kaiwawin(v80, 689, P(t));
            }
            break;
          case 8:
            if ( check_flag(611) )
            {
              v83 = name2id("kaiwa11");
              make_kaiwawin(v83, 722, P(t));
            }
            else
            {
              flag_on(611);
              v82 = name2id("kaiwa11");
              make_kaiwawin(v82, 721, P(t));
            }
            break;
          case 10:
            if ( check_flag(612) )
            {
              v85 = name2id("kaiwa11");
              make_kaiwawin(v85, 795, P(t));
            }
            else
            {
              flag_on(612);
              v84 = name2id("kaiwa11");
              make_kaiwawin(v84, 794, P(t));
            }
            break;
          default:
            goto LABEL_635;
        }
        ++t->at<u8>(24);
      }
      return;
    case 0xA0:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v33 = mem<u32>(a1 + 16);
        if ( v33 == 1 )
          goto LABEL_635;
        if ( v33 >= 100 )
          goto LABEL_574;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        switch ( g_scenario )
        {
          case 3:
            if ( check_flag(613) )
            {
              v87 = name2id("kaiwa11");
              make_kaiwawin(v87, 511, P(t));
            }
            else
            {
              flag_on(613);
              v86 = name2id("kaiwa11");
              make_kaiwawin(v86, 510, P(t));
            }
            break;
          case 4:
            if ( check_flag(614) )
            {
              v89 = name2id("kaiwa11");
              make_kaiwawin(v89, 554, P(t));
            }
            else
            {
              flag_on(614);
              v88 = name2id("kaiwa11");
              make_kaiwawin(v88, 553, P(t));
            }
            break;
          case 5:
            if ( check_flag(615) )
            {
              v91 = name2id("kaiwa11");
              make_kaiwawin(v91, 594, P(t));
            }
            else
            {
              flag_on(615);
              v90 = name2id("kaiwa11");
              make_kaiwawin(v90, 593, P(t));
            }
            break;
          case 6:
            if ( check_flag(616) )
            {
              v93 = name2id("kaiwa11");
              make_kaiwawin(v93, 644, P(t));
            }
            else
            {
              flag_on(616);
              v92 = name2id("kaiwa11");
              make_kaiwawin(v92, 643, P(t));
            }
            break;
          case 8:
            if ( check_flag(617) )
            {
              v95 = name2id("kaiwa11");
              make_kaiwawin(v95, 726, P(t));
            }
            else
            {
              flag_on(617);
              v94 = name2id("kaiwa11");
              make_kaiwawin(v94, 725, P(t));
            }
            break;
          default:
            goto LABEL_635;
        }
        ++t->at<u8>(24);
      }
      return;
    case 0xA1:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v33 = mem<u32>(a1 + 16);
        if ( v33 == 1 )
          goto LABEL_635;
        if ( v33 >= 100 )
          goto LABEL_574;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        switch ( g_scenario )
        {
          case 3:
            v96 = name2id("kaiwa11");
            make_kaiwawin(v96, 512, P(t));
            break;
          case 4:
            if ( check_flag(618) )
            {
              v98 = name2id("kaiwa11");
              make_kaiwawin(v98, 556, P(t));
            }
            else
            {
              flag_on(618);
              v97 = name2id("kaiwa11");
              make_kaiwawin(v97, 555, P(t));
            }
            break;
          case 7:
            if ( check_flag(619) )
            {
              v100 = name2id("kaiwa11");
              make_kaiwawin(v100, 692, P(t));
            }
            else
            {
              flag_on(619);
              v99 = name2id("kaiwa11");
              make_kaiwawin(v99, 691, P(t));
            }
            break;
          case 8:
            if ( check_flag(620) )
            {
              v102 = name2id("kaiwa11");
              make_kaiwawin(v102, 724, P(t));
            }
            else
            {
              flag_on(620);
              v101 = name2id("kaiwa11");
              make_kaiwawin(v101, 723, P(t));
            }
            break;
          default:
            goto LABEL_635;
        }
        ++t->at<u8>(24);
      }
      return;
    case 0xA2:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v33 = mem<u32>(a1 + 16);
        if ( v33 == 1 )
          goto LABEL_635;
        if ( v33 >= 100 )
          goto LABEL_574;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        switch ( g_scenario )
        {
          case 3:
            if ( check_flag(627) )
            {
              v104 = name2id("kaiwa11");
              make_kaiwawin(v104, 516, P(t));
            }
            else
            {
              flag_on(627);
              v103 = name2id("kaiwa11");
              make_kaiwawin(v103, 515, P(t));
            }
            break;
          case 4:
            if ( check_flag(628) )
            {
              v106 = name2id("kaiwa11");
              make_kaiwawin(v106, 558, P(t));
            }
            else
            {
              flag_on(628);
              v105 = name2id("kaiwa11");
              make_kaiwawin(v105, 557, P(t));
            }
            break;
          case 5:
            if ( check_flag(629) )
            {
              v108 = name2id("kaiwa11");
              make_kaiwawin(v108, 601, P(t));
            }
            else
            {
              flag_on(629);
              v107 = name2id("kaiwa11");
              make_kaiwawin(v107, 600, P(t));
            }
            break;
          case 6:
            if ( check_flag(965) )
            {
              v111 = name2id("kaiwa11");
              make_kaiwawin(v111, 671, P(t));
            }
            else if ( check_flag(630) )
            {
              v110 = name2id("kaiwa11");
              make_kaiwawin(v110, 650, P(t));
            }
            else
            {
              flag_on(630);
              v109 = name2id("kaiwa11");
              make_kaiwawin(v109, 649, P(t));
            }
            break;
          case 7:
            v112 = name2id("kaiwa11");
            make_kaiwawin(v112, 700, P(t));
            break;
          case 8:
            v113 = name2id("kaiwa11");
            make_kaiwawin(v113, 730, P(t));
            break;
          case 9:
            if ( check_flag(1146) )
            {
              if ( check_flag(632) )
              {
                v117 = name2id("kaiwa11");
                make_kaiwawin(v117, 776, P(t));
              }
              else
              {
                flag_on(632);
                v116 = name2id("kaiwa11");
                make_kaiwawin(v116, 775, P(t));
              }
            }
            else if ( check_flag(631) )
            {
              v115 = name2id("kaiwa11");
              make_kaiwawin(v115, 750, P(t));
            }
            else
            {
              flag_on(631);
              v114 = name2id("kaiwa11");
              make_kaiwawin(v114, 749, P(t));
            }
            break;
          case 10:
            v118 = name2id("kaiwa11");
            make_kaiwawin(v118, 800, P(t));
            break;
          default:
            goto LABEL_635;
        }
        ++t->at<u8>(24);
      }
      return;
    case 0xA3:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v33 = mem<u32>(a1 + 16);
        if ( v33 == 1 )
          goto LABEL_635;
        if ( v33 >= 100 )
          goto LABEL_574;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        switch ( g_scenario )
        {
          case 3:
            if ( check_flag(801) )
            {
              if ( check_flag(635) )
              {
                v122 = name2id("kaiwa11");
                make_kaiwawin(v122, 537, P(t));
              }
              else
              {
                flag_on(635);
                v121 = name2id("kaiwa11");
                make_kaiwawin(v121, 536, P(t));
              }
            }
            else if ( check_flag(634) )
            {
              v120 = name2id("kaiwa11");
              make_kaiwawin(v120, 520, P(t));
            }
            else
            {
              flag_on(634);
              v119 = name2id("kaiwa11");
              make_kaiwawin(v119, 519, P(t));
            }
            break;
          case 4:
            if ( check_flag(908) )
            {
              if ( check_flag(637) )
              {
                v126 = name2id("kaiwa11");
                make_kaiwawin(v126, 576, P(t));
              }
              else
              {
                flag_on(637);
                v125 = name2id("kaiwa11");
                make_kaiwawin(v125, 575, P(t));
              }
            }
            else if ( check_flag(636) )
            {
              v124 = name2id("kaiwa11");
              make_kaiwawin(v124, 564, P(t));
            }
            else
            {
              flag_on(636);
              v123 = name2id("kaiwa11");
              make_kaiwawin(v123, 563, P(t));
            }
            break;
          case 5:
            if ( check_flag(932) )
            {
              if ( check_flag(639) )
              {
                v130 = name2id("kaiwa11");
                make_kaiwawin(v130, 622, P(t));
              }
              else
              {
                flag_on(639);
                v129 = name2id("kaiwa11");
                make_kaiwawin(v129, 621, P(t));
              }
            }
            else if ( check_flag(638) )
            {
              v128 = name2id("kaiwa11");
              make_kaiwawin(v128, 608, P(t));
            }
            else
            {
              flag_on(638);
              v127 = name2id("kaiwa11");
              make_kaiwawin(v127, 607, P(t));
            }
            break;
          case 6:
            if ( check_flag(965) )
            {
              if ( check_flag(640) )
              {
                v134 = name2id("kaiwa11");
                make_kaiwawin(v134, 673, P(t));
              }
              else
              {
                flag_on(640);
                v133 = name2id("kaiwa11");
                make_kaiwawin(v133, 672, P(t));
              }
            }
            else if ( check_flag(640) )
            {
              v132 = name2id("kaiwa11");
              make_kaiwawin(v132, 652, P(t));
            }
            else
            {
              flag_on(640);
              v131 = name2id("kaiwa11");
              make_kaiwawin(v131, 651, P(t));
            }
            break;
          case 7:
            if ( check_flag(641) )
            {
              v136 = name2id("kaiwa11");
              make_kaiwawin(v136, 703, P(t));
            }
            else
            {
              flag_on(641);
              v135 = name2id("kaiwa11");
              make_kaiwawin(v135, 702, P(t));
            }
            break;
          case 8:
            if ( check_flag(644) )
            {
              v138 = name2id("kaiwa11");
              make_kaiwawin(v138, 732, P(t));
            }
            else
            {
              flag_on(644);
              v137 = name2id("kaiwa11");
              make_kaiwawin(v137, 731, P(t));
            }
            break;
          case 9:
            if ( check_flag(1146) )
            {
              if ( check_flag(643) )
              {
                v142 = name2id("kaiwa11");
                make_kaiwawin(v142, 781, P(t));
              }
              else
              {
                flag_on(643);
                v141 = name2id("kaiwa11");
                make_kaiwawin(v141, 780, P(t));
              }
            }
            else if ( check_flag(642) )
            {
              v140 = name2id("kaiwa11");
              make_kaiwawin(v140, 756, P(t));
            }
            else
            {
              flag_on(642);
              v139 = name2id("kaiwa11");
              make_kaiwawin(v139, 755, P(t));
            }
            break;
          case 10:
            if ( check_flag(645) )
            {
              v144 = name2id("kaiwa11");
              make_kaiwawin(v144, 803, P(t));
            }
            else
            {
              flag_on(645);
              v143 = name2id("kaiwa11");
              make_kaiwawin(v143, 802, P(t));
            }
            break;
          default:
            goto LABEL_635;
        }
        ++t->at<u8>(24);
      }
      return;
    case 0xA4:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v33 = mem<u32>(a1 + 16);
        if ( v33 == 1 )
          goto LABEL_635;
        if ( v33 >= 100 )
          goto LABEL_574;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        switch ( g_scenario )
        {
          case 3:
            if ( check_flag(801) )
            {
              if ( check_flag(647) )
              {
                v148 = name2id("kaiwa11");
                make_kaiwawin(v148, 539, P(t));
              }
              else
              {
                flag_on(647);
                v147 = name2id("kaiwa11");
                make_kaiwawin(v147, 538, P(t));
              }
            }
            else if ( check_flag(646) )
            {
              v146 = name2id("kaiwa11");
              make_kaiwawin(v146, 522, P(t));
            }
            else
            {
              flag_on(646);
              v145 = name2id("kaiwa11");
              make_kaiwawin(v145, 521, P(t));
            }
            break;
          case 4:
            if ( check_flag(908) )
            {
              if ( check_flag(649) )
              {
                v152 = name2id("kaiwa11");
                make_kaiwawin(v152, 574, P(t));
              }
              else
              {
                flag_on(649);
                v151 = name2id("kaiwa11");
                make_kaiwawin(v151, 573, P(t));
              }
            }
            else if ( check_flag(648) )
            {
              v150 = name2id("kaiwa11");
              make_kaiwawin(v150, 562, P(t));
            }
            else
            {
              flag_on(648);
              v149 = name2id("kaiwa11");
              make_kaiwawin(v149, 561, P(t));
            }
            break;
          case 6:
            if ( check_flag(965) )
            {
              if ( check_flag(651) )
              {
                v156 = name2id("kaiwa11");
                make_kaiwawin(v156, 677, P(t));
              }
              else
              {
                flag_on(651);
                v155 = name2id("kaiwa11");
                make_kaiwawin(v155, 676, P(t));
              }
            }
            else if ( check_flag(650) )
            {
              v154 = name2id("kaiwa11");
              make_kaiwawin(v154, 656, P(t));
            }
            else
            {
              flag_on(650);
              v153 = name2id("kaiwa11");
              make_kaiwawin(v153, 655, P(t));
            }
            break;
          case 7:
            if ( check_flag(652) )
            {
              v158 = name2id("kaiwa11");
              make_kaiwawin(v158, 707, P(t));
            }
            else
            {
              flag_on(652);
              v157 = name2id("kaiwa11");
              make_kaiwawin(v157, 706, P(t));
            }
            break;
          case 8:
            if ( check_flag(653) )
            {
              v160 = name2id("kaiwa11");
              make_kaiwawin(v160, 736, P(t));
            }
            else
            {
              flag_on(653);
              v159 = name2id("kaiwa11");
              make_kaiwawin(v159, 735, P(t));
            }
            break;
          case 10:
            if ( check_flag(654) )
            {
              v162 = name2id("kaiwa11");
              make_kaiwawin(v162, 805, P(t));
            }
            else
            {
              flag_on(654);
              v161 = name2id("kaiwa11");
              make_kaiwawin(v161, 804, P(t));
            }
            break;
          default:
            goto LABEL_635;
        }
        ++t->at<u8>(24);
      }
      return;
    case 0xA5:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v33 = mem<u32>(a1 + 16);
        if ( v33 == 1 )
          goto LABEL_635;
        if ( v33 >= 100 )
          goto LABEL_574;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        switch ( g_scenario )
        {
          case 3:
            if ( check_flag(801) )
            {
              if ( check_flag(656) )
              {
                v166 = name2id("kaiwa11");
                make_kaiwawin(v166, 541, P(t));
              }
              else
              {
                flag_on(656);
                v165 = name2id("kaiwa11");
                make_kaiwawin(v165, 540, P(t));
              }
            }
            else if ( check_flag(655) )
            {
              v164 = name2id("kaiwa11");
              make_kaiwawin(v164, 524, P(t));
            }
            else
            {
              flag_on(655);
              v163 = name2id("kaiwa11");
              make_kaiwawin(v163, 523, P(t));
            }
            break;
          case 5:
            if ( check_flag(932) )
            {
              if ( check_flag(658) )
              {
                v170 = name2id("kaiwa11");
                make_kaiwawin(v170, 620, P(t));
              }
              else
              {
                flag_on(658);
                v169 = name2id("kaiwa11");
                make_kaiwawin(v169, 619, P(t));
              }
            }
            else if ( check_flag(657) )
            {
              v168 = name2id("kaiwa11");
              make_kaiwawin(v168, 606, P(t));
            }
            else
            {
              flag_on(657);
              v167 = name2id("kaiwa11");
              make_kaiwawin(v167, 605, P(t));
            }
            break;
          case 6:
            if ( check_flag(965) )
            {
              if ( check_flag(660) )
              {
                v174 = name2id("kaiwa11");
                make_kaiwawin(v174, 675, P(t));
              }
              else
              {
                flag_on(660);
                v173 = name2id("kaiwa11");
                make_kaiwawin(v173, 674, P(t));
              }
            }
            else if ( check_flag(659) )
            {
              v172 = name2id("kaiwa11");
              make_kaiwawin(v172, 654, P(t));
            }
            else
            {
              flag_on(659);
              v171 = name2id("kaiwa11");
              make_kaiwawin(v171, 653, P(t));
            }
            break;
          case 7:
            if ( check_flag(661) )
            {
              v176 = name2id("kaiwa11");
              make_kaiwawin(v176, 705, P(t));
            }
            else
            {
              flag_on(661);
              v175 = name2id("kaiwa11");
              make_kaiwawin(v175, 704, P(t));
            }
            break;
          case 8:
            if ( check_flag(662) )
            {
              v178 = name2id("kaiwa11");
              make_kaiwawin(v178, 734, P(t));
            }
            else
            {
              flag_on(662);
              v177 = name2id("kaiwa11");
              make_kaiwawin(v177, 733, P(t));
            }
            break;
          case 10:
            if ( check_flag(663) )
            {
              v180 = name2id("kaiwa11");
              make_kaiwawin(v180, 807, P(t));
            }
            else
            {
              flag_on(663);
              v179 = name2id("kaiwa11");
              make_kaiwawin(v179, 806, P(t));
            }
            break;
          default:
            goto LABEL_635;
        }
        ++t->at<u8>(24);
      }
      return;
    case 0xA6:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v33 = mem<u32>(a1 + 16);
        if ( v33 == 1 )
          goto LABEL_635;
        if ( v33 >= 100 )
          goto LABEL_574;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        switch ( g_scenario )
        {
          case 3:
            if ( check_flag(801) )
            {
              if ( check_flag(665) )
              {
                v184 = name2id("kaiwa11");
                make_kaiwawin(v184, 543, P(t));
              }
              else
              {
                flag_on(665);
                v183 = name2id("kaiwa11");
                make_kaiwawin(v183, 542, P(t));
              }
            }
            else if ( check_flag(664) )
            {
              v182 = name2id("kaiwa11");
              make_kaiwawin(v182, 526, P(t));
            }
            else
            {
              flag_on(664);
              v181 = name2id("kaiwa11");
              make_kaiwawin(v181, 525, P(t));
            }
            break;
          case 4:
            if ( check_flag(908) )
            {
              if ( check_flag(667) )
              {
                v188 = name2id("kaiwa11");
                make_kaiwawin(v188, 578, P(t));
              }
              else
              {
                flag_on(667);
                v187 = name2id("kaiwa11");
                make_kaiwawin(v187, 577, P(t));
              }
            }
            else if ( check_flag(666) )
            {
              v186 = name2id("kaiwa11");
              make_kaiwawin(v186, 566, P(t));
            }
            else
            {
              flag_on(666);
              v185 = name2id("kaiwa11");
              make_kaiwawin(v185, 565, P(t));
            }
            break;
          case 5:
            if ( check_flag(932) )
            {
              if ( check_flag(669) )
              {
                v192 = name2id("kaiwa11");
                make_kaiwawin(v192, 626, P(t));
              }
              else
              {
                flag_on(669);
                v191 = name2id("kaiwa11");
                make_kaiwawin(v191, 625, P(t));
              }
            }
            else if ( check_flag(668) )
            {
              v190 = name2id("kaiwa11");
              make_kaiwawin(v190, 612, P(t));
            }
            else
            {
              flag_on(668);
              v189 = name2id("kaiwa11");
              make_kaiwawin(v189, 611, P(t));
            }
            break;
          case 6:
            if ( check_flag(965) )
            {
              if ( check_flag(671) )
              {
                v196 = name2id("kaiwa11");
                make_kaiwawin(v196, 679, P(t));
              }
              else
              {
                flag_on(671);
                v195 = name2id("kaiwa11");
                make_kaiwawin(v195, 678, P(t));
              }
            }
            else if ( check_flag(670) )
            {
              v194 = name2id("kaiwa11");
              make_kaiwawin(v194, 658, P(t));
            }
            else
            {
              flag_on(670);
              v193 = name2id("kaiwa11");
              make_kaiwawin(v193, 657, P(t));
            }
            break;
          case 8:
            if ( check_flag(674) )
            {
              v198 = name2id("kaiwa11");
              make_kaiwawin(v198, 738, P(t));
            }
            else
            {
              flag_on(674);
              v197 = name2id("kaiwa11");
              make_kaiwawin(v197, 737, P(t));
            }
            break;
          case 9:
            if ( check_flag(1146) )
            {
              if ( check_flag(673) )
              {
                v202 = name2id("kaiwa11");
                make_kaiwawin(v202, 783, P(t));
              }
              else
              {
                flag_on(673);
                v201 = name2id("kaiwa11");
                make_kaiwawin(v201, 782, P(t));
              }
            }
            else if ( check_flag(672) )
            {
              v200 = name2id("kaiwa11");
              make_kaiwawin(v200, 758, P(t));
            }
            else
            {
              flag_on(672);
              v199 = name2id("kaiwa11");
              make_kaiwawin(v199, 757, P(t));
            }
            break;
          case 10:
            if ( check_flag(675) )
            {
              v204 = name2id("kaiwa11");
              make_kaiwawin(v204, 809, P(t));
            }
            else
            {
              flag_on(675);
              v203 = name2id("kaiwa11");
              make_kaiwawin(v203, 808, P(t));
            }
            break;
          default:
            goto LABEL_635;
        }
        ++t->at<u8>(24);
      }
      return;
    case 0xA7:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v33 = mem<u32>(a1 + 16);
        if ( v33 == 1 )
          goto LABEL_635;
        if ( v33 >= 100 )
          goto LABEL_574;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        switch ( g_scenario )
        {
          case 4:
            if ( check_flag(908) )
            {
              if ( check_flag(677) )
              {
                v208 = name2id("kaiwa11");
                make_kaiwawin(v208, 572, P(t));
              }
              else
              {
                flag_on(677);
                v207 = name2id("kaiwa11");
                make_kaiwawin(v207, 571, P(t));
              }
            }
            else if ( check_flag(676) )
            {
              v206 = name2id("kaiwa11");
              make_kaiwawin(v206, 560, P(t));
            }
            else
            {
              flag_on(676);
              v205 = name2id("kaiwa11");
              make_kaiwawin(v205, 559, P(t));
            }
            break;
          case 5:
            if ( check_flag(932) )
            {
              if ( check_flag(677) )
              {
                v212 = name2id("kaiwa11");
                make_kaiwawin(v212, 624, P(t));
              }
              else
              {
                flag_on(677);
                v211 = name2id("kaiwa11");
                make_kaiwawin(v211, 623, P(t));
              }
            }
            else if ( check_flag(677) )
            {
              v210 = name2id("kaiwa11");
              make_kaiwawin(v210, 610, P(t));
            }
            else
            {
              flag_on(677);
              v209 = name2id("kaiwa11");
              make_kaiwawin(v209, 609, P(t));
            }
            break;
          case 7:
            if ( check_flag(678) )
            {
              v214 = name2id("kaiwa11");
              make_kaiwawin(v214, 709, P(t));
            }
            else
            {
              flag_on(678);
              v213 = name2id("kaiwa11");
              make_kaiwawin(v213, 708, P(t));
            }
            break;
          default:
            goto LABEL_635;
        }
        ++t->at<u8>(24);
      }
      return;
    case 0xA8:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v33 = mem<u32>(a1 + 16);
        if ( v33 == 1 )
          goto LABEL_635;
        if ( v33 >= 100 )
        {
LABEL_574:
          mem<u32>(a1 + 16) = 0;
          v227 = v33 - 100;
          v228 = name2id("kaiwa11");
          return make_kaiwawin(v228, v227, P(t));
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        switch ( g_scenario )
        {
          case 3:
            if ( check_flag(801) )
            {
              if ( check_flag(711) )
              {
                v218 = name2id("kaiwa11");
                make_kaiwawin(v218, 545, P(t));
              }
              else
              {
                flag_on(711);
                v217 = name2id("kaiwa11");
                make_kaiwawin(v217, 544, P(t));
              }
            }
            else if ( check_flag(710) )
            {
              v216 = name2id("kaiwa11");
              make_kaiwawin(v216, 528, P(t));
            }
            else
            {
              flag_on(710);
              v215 = name2id("kaiwa11");
              make_kaiwawin(v215, 527, P(t));
            }
            break;
          case 4:
            if ( check_flag(908) )
            {
              if ( check_flag(713) )
              {
                v222 = name2id("kaiwa11");
                make_kaiwawin(v222, 580, P(t));
              }
              else
              {
                flag_on(713);
                v221 = name2id("kaiwa11");
                make_kaiwawin(v221, 579, P(t));
              }
            }
            else if ( check_flag(712) )
            {
              v220 = name2id("kaiwa11");
              make_kaiwawin(v220, 568, P(t));
            }
            else
            {
              flag_on(712);
              v219 = name2id("kaiwa11");
              make_kaiwawin(v219, 567, P(t));
            }
            break;
          case 6:
            if ( check_flag(965) )
            {
              if ( check_flag(715) )
              {
                v226 = name2id("kaiwa11");
                make_kaiwawin(v226, 681, P(t));
              }
              else
              {
                flag_on(715);
                v225 = name2id("kaiwa11");
                make_kaiwawin(v225, 680, P(t));
              }
            }
            else if ( check_flag(714) )
            {
              v224 = name2id("kaiwa11");
              make_kaiwawin(v224, 660, P(t));
            }
            else
            {
              flag_on(714);
              v223 = name2id("kaiwa11");
              make_kaiwawin(v223, 659, P(t));
            }
            break;
          default:
            goto LABEL_635;
        }
        ++t->at<u8>(24);
      }
      return;
    case 0xA9:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v12 = mem<u32>(a1 + 16);
        if ( v12 == 1 )
          goto LABEL_635;
        if ( v12 >= 100 )
          goto LABEL_637;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        switch ( g_scenario )
        {
          case 5:
            if ( check_flag(932) )
            {
              if ( check_flag(438) )
              {
                v232 = name2id("kaiwa12");
                make_kaiwawin(v232, 217, P(t));
              }
              else
              {
                flag_on(438);
                v231 = name2id("kaiwa12");
                make_kaiwawin(v231, 216, P(t));
              }
            }
            else if ( check_flag(437) )
            {
              v230 = name2id("kaiwa12");
              make_kaiwawin(v230, 177, P(t));
            }
            else
            {
              flag_on(437);
              v229 = name2id("kaiwa12");
              make_kaiwawin(v229, 176, P(t));
            }
            break;
          case 6:
            if ( check_flag(965) )
            {
              if ( check_flag(440) )
              {
                v236 = name2id("kaiwa12");
                make_kaiwawin(v236, 293, P(t));
              }
              else
              {
                flag_on(440);
                v235 = name2id("kaiwa12");
                make_kaiwawin(v235, 292, P(t));
              }
            }
            else if ( check_flag(439) )
            {
              v234 = name2id("kaiwa12");
              make_kaiwawin(v234, 252, P(t));
            }
            else
            {
              flag_on(439);
              v233 = name2id("kaiwa12");
              make_kaiwawin(v233, 251, P(t));
            }
            break;
          case 10:
            if ( check_flag(441) )
            {
              v238 = name2id("kaiwa12");
              make_kaiwawin(v238, 457, P(t));
            }
            else
            {
              flag_on(441);
              v237 = name2id("kaiwa12");
              make_kaiwawin(v237, 456, P(t));
            }
            break;
          default:
            goto LABEL_635;
        }
        ++t->at<u8>(24);
      }
      return;
    case 0xAA:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v12 = mem<u32>(a1 + 16);
        if ( v12 == 1 )
          goto LABEL_635;
        if ( v12 >= 100 )
          goto LABEL_637;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        if ( g_scenario == 6 )
        {
          if ( check_flag(965) )
          {
            if ( check_flag(443) )
            {
              v242 = name2id("kaiwa12");
              make_kaiwawin(v242, 297, P(t));
            }
            else
            {
              flag_on(443);
              v241 = name2id("kaiwa12");
              make_kaiwawin(v241, 296, P(t));
            }
          }
          else if ( check_flag(442) )
          {
            v240 = name2id("kaiwa12");
            make_kaiwawin(v240, 256, P(t));
          }
          else
          {
            flag_on(442);
            v239 = name2id("kaiwa12");
            make_kaiwawin(v239, 255, P(t));
          }
        }
        else
        {
          if ( g_scenario != 8 )
            goto LABEL_635;
          if ( check_flag(444) )
          {
            v244 = name2id("kaiwa12");
            make_kaiwawin(v244, 371, P(t));
          }
          else
          {
            flag_on(444);
            v243 = name2id("kaiwa12");
            make_kaiwawin(v243, 370, P(t));
          }
        }
        ++t->at<u8>(24);
      }
      return;
    case 0xAB:
      if ( mem<u8>(a1 + 24) != 1 )
      {
        if ( mem<u8>(a1 + 24) )
          return;
        mem<u32>(a1 + 16) = 0;
        if ( g_scenario == 7 )
        {
          if ( check_flag(445) )
          {
            v246 = name2id("kaiwa12");
            make_kaiwawin(v246, 333, P(t));
          }
          else
          {
            flag_on(445);
            v245 = name2id("kaiwa12");
            make_kaiwawin(v245, 332, P(t));
          }
LABEL_633:
          ++t->at<u8>(24);
          return;
        }
        if ( g_scenario == 9 )
        {
          if ( check_flag(446) )
          {
            v248 = name2id("kaiwa12");
            make_kaiwawin(v248, 411, P(t));
          }
          else
          {
            flag_on(446);
            v247 = name2id("kaiwa12");
            make_kaiwawin(v247, 410, P(t));
          }
          goto LABEL_633;
        }
        goto LABEL_635;
      }
      v12 = mem<u32>(a1 + 16);
      if ( v12 == 1 )
      {
LABEL_635:
        mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
        return kill_task(P(a1));
      }
      if ( v12 >= 100 )
      {
LABEL_637:
        mem<u32>(a1 + 16) = 0;
        v249 = v12 - 100;
        v250 = name2id("kaiwa12");
        return make_kaiwawin(v250, v249, P(t));
      }
      return;
    default:
      return;
  }
}

// 8005A3E4 script02_140__FP7task_st
void script02_140(task_st* t) {
    u64 v2 = 0;
    u64 v3 = 0;
    u64 v4 = 0;
    u64 v5 = 0;
    u64 v6 = 0;
    u64 v7 = 0;
    u64 v8 = 0;
    u64 v9 = 0;
    u64 v10 = 0;
    u64 v11 = 0;
    s32 v12 = 0;
    u64 v13 = 0;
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
    u64 v24 = 0;
    u64 v25 = 0;
    u64 v26 = 0;
    u64 v27 = 0;
    u64 v28 = 0;
    u64 v29 = 0;
    u64 v30 = 0;
    u64 v31 = 0;
    u64 v32 = 0;
    u64 v33 = 0;
    u64 v34 = 0;
    u64 v35 = 0;
    u64 v36 = 0;
    u64 v37 = 0;
    u64 v38 = 0;
    u64 v39 = 0;
    u64 v40 = 0;
    u64 v41 = 0;
    u64 v42 = 0;
    u64 v43 = 0;
    u64 v44 = 0;
    u64 v45 = 0;
    u64 v46 = 0;
    u64 v47 = 0;
    u64 v48 = 0;
    s16 v49 = 0;
    u64 v50 = 0;
    u64 v51 = 0;
    u64 v52 = 0;
    s32 v53 = 0;
    u64 v54 = 0;
    u64 v55 = 0;
    u64 v56 = 0;
    u64 v57 = 0;
    u64 v58 = 0;
    u64 v59 = 0;
    u64 v60 = 0;
    u64 v61 = 0;
    u64 v62 = 0;
    u64 v63 = 0;
    u64 v64 = 0;
    u64 v65 = 0;
    u64 v66 = 0;
    u64 v67 = 0;
    u64 v68 = 0;
    u64 v69 = 0;
    u64 v70 = 0;
    u64 v71 = 0;
    u64 v72 = 0;
    u64 v73 = 0;
    u64 v74 = 0;
    u64 v75 = 0;
    u64 v76 = 0;
    u64 v77 = 0;
    u64 v78 = 0;
    u64 v79 = 0;
    u64 v80 = 0;
    u64 v81 = 0;
    u64 v82 = 0;
    u64 v83 = 0;
    u64 v84 = 0;
    u64 v85 = 0;
    u64 v86 = 0;
    u64 v87 = 0;
    u64 v88 = 0;
    u64 v89 = 0;
    u64 v90 = 0;
    u64 v91 = 0;
    u64 v92 = 0;
    u64 v93 = 0;
    s16 v94 = 0;
    u64 v95 = 0;
    u64 v96 = 0;
    u64 v97 = 0;
    u64 v98 = 0;
    s16 v99 = 0;
    u64 v100 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  switch ( mem<u16>(a1 + 40) )
  {
    case 0xAC:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v12 = mem<u32>(a1 + 16);
        if ( v12 == 1 )
          goto LABEL_328;
        if ( v12 >= 100 )
          goto LABEL_168;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        switch ( g_scenario )
        {
          case 6:
            if ( check_flag(965) )
            {
              if ( check_flag(490) )
              {
                v5 = name2id("kaiwa12");
                make_kaiwawin(v5, 306, P(t));
              }
              else
              {
                flag_on(490);
                v4 = name2id("kaiwa12");
                make_kaiwawin(v4, 305, P(t));
              }
            }
            else if ( check_flag(489) )
            {
              v3 = name2id("kaiwa12");
              make_kaiwawin(v3, 264, P(t));
            }
            else
            {
              flag_on(489);
              v2 = name2id("kaiwa12");
              make_kaiwawin(v2, 263, P(t));
            }
            break;
          case 7:
            if ( check_flag(491) )
            {
              v7 = name2id("kaiwa12");
              make_kaiwawin(v7, 346, P(t));
            }
            else
            {
              flag_on(491);
              v6 = name2id("kaiwa12");
              make_kaiwawin(v6, 345, P(t));
            }
            break;
          case 8:
            if ( check_flag(492) )
            {
              v9 = name2id("kaiwa12");
              make_kaiwawin(v9, 385, P(t));
            }
            else
            {
              flag_on(492);
              v8 = name2id("kaiwa12");
              make_kaiwawin(v8, 384, P(t));
            }
            break;
          case 10:
            if ( check_flag(493) )
            {
              v11 = name2id("kaiwa12");
              make_kaiwawin(v11, 475, P(t));
            }
            else
            {
              flag_on(493);
              v10 = name2id("kaiwa12");
              make_kaiwawin(v10, 474, P(t));
            }
            break;
          default:
            goto LABEL_328;
        }
        ++t->at<u8>(24);
      }
      return;
    case 0xAD:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v12 = mem<u32>(a1 + 16);
        if ( v12 == 1 )
          goto LABEL_328;
        if ( v12 >= 100 )
          goto LABEL_168;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        switch ( g_scenario )
        {
          case 7:
            if ( check_flag(494) )
            {
              v14 = name2id("kaiwa12");
              make_kaiwawin(v14, 344, P(t));
            }
            else
            {
              flag_on(494);
              v13 = name2id("kaiwa12");
              make_kaiwawin(v13, 343, P(t));
            }
            break;
          case 8:
            if ( check_flag(495) )
            {
              v16 = name2id("kaiwa12");
              make_kaiwawin(v16, 383, P(t));
            }
            else
            {
              flag_on(495);
              v15 = name2id("kaiwa12");
              make_kaiwawin(v15, 382, P(t));
            }
            break;
          case 10:
            if ( check_flag(496) )
            {
              v18 = name2id("kaiwa12");
              make_kaiwawin(v18, 473, P(t));
            }
            else
            {
              flag_on(496);
              v17 = name2id("kaiwa12");
              make_kaiwawin(v17, 472, P(t));
            }
            break;
          default:
            goto LABEL_328;
        }
        ++t->at<u8>(24);
      }
      return;
    case 0xAE:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v12 = mem<u32>(a1 + 16);
        if ( v12 == 1 )
          goto LABEL_328;
        if ( v12 >= 100 )
          goto LABEL_168;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        if ( g_scenario == 7 )
        {
          if ( check_flag(497) )
          {
            v20 = name2id("kaiwa12");
            make_kaiwawin(v20, 348, P(t));
          }
          else
          {
            flag_on(497);
            v19 = name2id("kaiwa12");
            make_kaiwawin(v19, 347, P(t));
          }
        }
        else
        {
          if ( g_scenario != 8 )
            goto LABEL_328;
          if ( check_flag(498) )
          {
            v22 = name2id("kaiwa12");
            make_kaiwawin(v22, 387, P(t));
          }
          else
          {
            flag_on(498);
            v21 = name2id("kaiwa12");
            make_kaiwawin(v21, 386, P(t));
          }
        }
        ++t->at<u8>(24);
      }
      return;
    case 0xAF:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v12 = mem<u32>(a1 + 16);
        if ( v12 == 1 )
          goto LABEL_328;
        if ( v12 >= 100 )
          goto LABEL_168;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        if ( g_scenario != 5 )
          goto LABEL_328;
        if ( check_flag(932) )
        {
          if ( check_flag(506) )
          {
            v26 = name2id("kaiwa12");
            make_kaiwawin(v26, 233, P(t));
          }
          else
          {
            flag_on(506);
            v25 = name2id("kaiwa12");
            make_kaiwawin(v25, 232, P(t));
          }
        }
        else if ( check_flag(505) )
        {
          v24 = name2id("kaiwa12");
          make_kaiwawin(v24, 193, P(t));
        }
        else
        {
          flag_on(505);
          v23 = name2id("kaiwa12");
          make_kaiwawin(v23, 192, P(t));
        }
        ++t->at<u8>(24);
      }
      return;
    case 0xB0:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v12 = mem<u32>(a1 + 16);
        if ( v12 == 1 )
          goto LABEL_328;
        if ( v12 >= 100 )
          goto LABEL_168;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        switch ( g_scenario )
        {
          case 5:
            if ( check_flag(932) )
            {
              if ( check_flag(544) )
              {
                v30 = name2id("kaiwa12");
                make_kaiwawin(v30, 235, P(t));
              }
              else
              {
                flag_on(544);
                v29 = name2id("kaiwa12");
                make_kaiwawin(v29, 234, P(t));
              }
            }
            else if ( check_flag(543) )
            {
              v28 = name2id("kaiwa12");
              make_kaiwawin(v28, 195, P(t));
            }
            else
            {
              flag_on(543);
              v27 = name2id("kaiwa12");
              make_kaiwawin(v27, 194, P(t));
            }
            break;
          case 6:
            if ( check_flag(545) )
            {
              v32 = name2id("kaiwa12");
              make_kaiwawin(v32, 315, P(t));
            }
            else
            {
              flag_on(545);
              v31 = name2id("kaiwa12");
              make_kaiwawin(v31, 314, P(t));
            }
            break;
          case 10:
            if ( check_flag(546) )
            {
              v34 = name2id("kaiwa12");
              make_kaiwawin(v34, 481, P(t));
            }
            else
            {
              flag_on(546);
              v33 = name2id("kaiwa12");
              make_kaiwawin(v33, 480, P(t));
            }
            break;
          default:
            goto LABEL_328;
        }
        ++t->at<u8>(24);
      }
      return;
    case 0xB1:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v12 = mem<u32>(a1 + 16);
        if ( v12 == 1 )
          goto LABEL_328;
        if ( v12 >= 100 )
          goto LABEL_168;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        if ( g_scenario != 8 )
          goto LABEL_328;
        if ( check_flag(547) )
        {
          v36 = name2id("kaiwa12");
          make_kaiwawin(v36, 391, P(t));
        }
        else
        {
          flag_on(547);
          v35 = name2id("kaiwa12");
          make_kaiwawin(v35, 390, P(t));
        }
        ++t->at<u8>(24);
      }
      return;
    case 0xB2:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v12 = mem<u32>(a1 + 16);
        if ( v12 == 1 )
          goto LABEL_328;
        if ( v12 >= 100 )
          goto LABEL_168;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        if ( g_scenario != 8 )
          goto LABEL_328;
        if ( check_flag(548) )
        {
          v38 = name2id("kaiwa12");
          make_kaiwawin(v38, 395, P(t));
        }
        else
        {
          flag_on(548);
          v37 = name2id("kaiwa12");
          make_kaiwawin(v37, 394, P(t));
        }
        ++t->at<u8>(24);
      }
      return;
    case 0xB3:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v12 = mem<u32>(a1 + 16);
        if ( v12 == 1 )
          goto LABEL_328;
        if ( v12 >= 100 )
          goto LABEL_168;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        if ( g_scenario != 6 )
          goto LABEL_328;
        if ( check_flag(533) )
        {
          v40 = name2id("kaiwa12");
          make_kaiwawin(v40, 275, P(t));
        }
        else
        {
          flag_on(533);
          v39 = name2id("kaiwa12");
          make_kaiwawin(v39, 274, P(t));
        }
        ++t->at<u8>(24);
      }
      return;
    case 0xB4:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v12 = mem<u32>(a1 + 16);
        if ( v12 == 1 )
          goto LABEL_328;
        if ( v12 >= 100 )
          goto LABEL_168;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        if ( g_scenario != 5 )
          goto LABEL_328;
        if ( check_flag(932) )
        {
          if ( check_flag(581) )
          {
            v44 = name2id("kaiwa12");
            make_kaiwawin(v44, 245, P(t));
          }
          else
          {
            flag_on(581);
            v43 = name2id("kaiwa12");
            make_kaiwawin(v43, 244, P(t));
          }
        }
        else if ( check_flag(580) )
        {
          v42 = name2id("kaiwa12");
          make_kaiwawin(v42, 205, P(t));
        }
        else
        {
          flag_on(580);
          v41 = name2id("kaiwa12");
          make_kaiwawin(v41, 204, P(t));
        }
        ++t->at<u8>(24);
      }
      return;
    case 0xB5:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v12 = mem<u32>(a1 + 16);
        if ( v12 == 1 )
          goto LABEL_328;
        if ( v12 >= 100 )
        {
LABEL_168:
          mem<u32>(a1 + 16) = 0;
          v49 = v12 - 100;
          v50 = name2id("kaiwa12");
          return make_kaiwawin(v50, v49, P(t));
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        if ( g_scenario != 5 )
          goto LABEL_328;
        if ( check_flag(932) )
        {
          if ( check_flag(583) )
          {
            v48 = name2id("kaiwa12");
            make_kaiwawin(v48, 247, P(t));
          }
          else
          {
            flag_on(583);
            v47 = name2id("kaiwa12");
            make_kaiwawin(v47, 246, P(t));
          }
        }
        else if ( check_flag(582) )
        {
          v46 = name2id("kaiwa12");
          make_kaiwawin(v46, 207, P(t));
        }
        else
        {
          flag_on(582);
          v45 = name2id("kaiwa12");
          make_kaiwawin(v45, 206, P(t));
        }
        ++t->at<u8>(24);
      }
      return;
    case 0xB6:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v53 = mem<u32>(a1 + 16);
        if ( v53 == 1 )
          goto LABEL_328;
        if ( v53 >= 100 )
          goto LABEL_330;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        if ( g_scenario != 6 )
          goto LABEL_328;
        if ( check_flag(591) )
        {
          v52 = name2id("kaiwa11");
          make_kaiwawin(v52, 634, P(t));
        }
        else
        {
          flag_on(591);
          v51 = name2id("kaiwa11");
          make_kaiwawin(v51, 633, P(t));
        }
        ++t->at<u8>(24);
      }
      return;
    case 0xB7:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v53 = mem<u32>(a1 + 16);
        if ( v53 == 1 )
          goto LABEL_328;
        if ( v53 >= 100 )
          goto LABEL_330;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        switch ( g_scenario )
        {
          case 5:
            if ( check_flag(621) )
            {
              v55 = name2id("kaiwa11");
              make_kaiwawin(v55, 592, P(t));
            }
            else
            {
              flag_on(621);
              v54 = name2id("kaiwa11");
              make_kaiwawin(v54, 591, P(t));
            }
            break;
          case 6:
            v56 = name2id("kaiwa11");
            make_kaiwawin(v56, 642, P(t));
            break;
          case 7:
            if ( check_flag(622) )
            {
              v58 = name2id("kaiwa11");
              make_kaiwawin(v58, 694, P(t));
            }
            else
            {
              flag_on(622);
              v57 = name2id("kaiwa11");
              make_kaiwawin(v57, 693, P(t));
            }
            break;
          default:
            goto LABEL_328;
        }
        ++t->at<u8>(24);
      }
      return;
    case 0xB8:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v53 = mem<u32>(a1 + 16);
        if ( v53 == 1 )
          goto LABEL_328;
        if ( v53 >= 100 )
          goto LABEL_330;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        switch ( g_scenario )
        {
          case 8:
            if ( check_flag(623) )
            {
              v60 = name2id("kaiwa11");
              make_kaiwawin(v60, 728, P(t));
            }
            else
            {
              flag_on(623);
              v59 = name2id("kaiwa11");
              make_kaiwawin(v59, 727, P(t));
            }
            break;
          case 9:
            if ( check_flag(1146) )
            {
              if ( check_flag(624) )
              {
                v63 = name2id("kaiwa11");
                make_kaiwawin(v63, 771, P(t));
              }
              else
              {
                flag_on(624);
                v62 = name2id("kaiwa11");
                make_kaiwawin(v62, 770, P(t));
              }
            }
            else
            {
              v61 = name2id("kaiwa11");
              make_kaiwawin(v61, 747, P(t));
            }
            break;
          case 10:
            if ( check_flag(625) )
            {
              v65 = name2id("kaiwa11");
              make_kaiwawin(v65, 793, P(t));
            }
            else
            {
              flag_on(625);
              v64 = name2id("kaiwa11");
              make_kaiwawin(v64, 792, P(t));
            }
            break;
          default:
            goto LABEL_328;
        }
        ++t->at<u8>(24);
      }
      return;
    case 0xB9:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v53 = mem<u32>(a1 + 16);
        if ( v53 == 1 )
          goto LABEL_328;
        if ( v53 >= 100 )
          goto LABEL_330;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        switch ( g_scenario )
        {
          case 5:
            if ( check_flag(932) )
            {
              v68 = name2id("kaiwa11");
              make_kaiwawin(v68, 162, P(t));
            }
            else if ( check_flag(703) )
            {
              v67 = name2id("kaiwa11");
              make_kaiwawin(v67, 159, P(t));
            }
            else
            {
              flag_on(703);
              v66 = name2id("kaiwa11");
              make_kaiwawin(v66, 155, P(t));
            }
            break;
          case 6:
            if ( check_flag(965) )
            {
              v71 = name2id("kaiwa11");
              make_kaiwawin(v71, 165, P(t));
            }
            else if ( check_flag(633) )
            {
              v70 = name2id("kaiwa11");
              make_kaiwawin(v70, 164, P(t));
            }
            else
            {
              flag_on(633);
              v69 = name2id("kaiwa11");
              make_kaiwawin(v69, 163, P(t));
            }
            break;
          case 7:
            v72 = name2id("kaiwa11");
            make_kaiwawin(v72, 166, P(t));
            break;
          case 8:
            v73 = name2id("kaiwa11");
            make_kaiwawin(v73, 167, P(t));
            break;
          case 9:
            if ( check_flag(1146) )
            {
              v75 = name2id("kaiwa11");
              make_kaiwawin(v75, 169, P(t));
            }
            else
            {
              v74 = name2id("kaiwa11");
              make_kaiwawin(v74, 168, P(t));
            }
            break;
          case 10:
            v76 = name2id("kaiwa11");
            make_kaiwawin(v76, 170, P(t));
            break;
          default:
            goto LABEL_328;
        }
        ++t->at<u8>(24);
      }
      return;
    case 0xBA:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v53 = mem<u32>(a1 + 16);
        if ( v53 == 1 )
          goto LABEL_328;
        if ( v53 >= 100 )
          goto LABEL_330;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        switch ( g_scenario )
        {
          case 3:
            if ( check_flag(733) )
            {
              v78 = name2id("kaiwa11");
              make_kaiwawin(v78, 532, P(t));
            }
            else
            {
              flag_on(733);
              v77 = name2id("kaiwa11");
              make_kaiwawin(v77, 531, P(t));
            }
            break;
          case 4:
            if ( check_flag(908) )
            {
              if ( check_flag(734) )
              {
                v81 = name2id("kaiwa11");
                make_kaiwawin(v81, 582, P(t));
              }
              else
              {
                flag_on(734);
                v80 = name2id("kaiwa11");
                make_kaiwawin(v80, 581, P(t));
              }
            }
            else
            {
              v79 = name2id("kaiwa11");
              make_kaiwawin(v79, 569, P(t));
            }
            break;
          case 5:
            if ( check_flag(932) )
            {
              if ( check_flag(736) )
              {
                v85 = name2id("kaiwa11");
                make_kaiwawin(v85, 628, P(t));
              }
              else
              {
                flag_on(736);
                v84 = name2id("kaiwa11");
                make_kaiwawin(v84, 627, P(t));
              }
            }
            else if ( check_flag(735) )
            {
              v83 = name2id("kaiwa11");
              make_kaiwawin(v83, 616, P(t));
            }
            else
            {
              flag_on(735);
              v82 = name2id("kaiwa11");
              make_kaiwawin(v82, 615, P(t));
            }
            break;
          case 6:
            v86 = name2id("kaiwa11");
            make_kaiwawin(v86, 661, P(t));
            break;
          default:
            goto LABEL_328;
        }
        ++t->at<u8>(24);
      }
      return;
    case 0xBB:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v53 = mem<u32>(a1 + 16);
        if ( v53 == 1 )
          goto LABEL_328;
        if ( v53 >= 100 )
          goto LABEL_330;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        switch ( g_scenario )
        {
          case 3:
            v87 = name2id("kaiwa11");
            make_kaiwawin(v87, 533, P(t));
            break;
          case 4:
            if ( check_flag(908) )
            {
              v89 = name2id("kaiwa11");
              make_kaiwawin(v89, 583, P(t));
            }
            else
            {
              v88 = name2id("kaiwa11");
              make_kaiwawin(v88, 570, P(t));
            }
            break;
          case 5:
            if ( check_flag(932) )
            {
              v91 = name2id("kaiwa11");
              make_kaiwawin(v91, 629, P(t));
            }
            else
            {
              v90 = name2id("kaiwa11");
              make_kaiwawin(v90, 617, P(t));
            }
            break;
          case 6:
            v92 = name2id("kaiwa11");
            make_kaiwawin(v92, 662, P(t));
            break;
          default:
            goto LABEL_328;
        }
        ++t->at<u8>(24);
      }
      return;
    case 0xBC:
      if ( !mem<u8>(a1 + 24) )
      {
        if ( !check_flag(280) )
          flag_on(280);
        goto LABEL_299;
      }
      return;
    case 0xBD:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        eventeye_on( 0, 2170.0f, -1050.0f, 18150.0f, 550.0f, -1050.0f, 21250.0f, 54);
        a1 = t->child_done;
        if ( a1 == (u32)1 )
        {
          flag_on(362);
          g_gameMode = 8;
          g_gameMode2 = 268435464;
          mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
          mem<u32>(t->at<u32>(12) + 16) = 1;
          t->at<u8>(25) = -1;
          return kill_task(P(t));
        }
        else if ( (s32)a1 >= 100 )
        {
          goto LABEL_309;
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        if ( check_flag(362) || !check_flag(347) )
          goto LABEL_299;
        eventeye_on( 0, 2170.0f, -1050.0f, 18150.0f, 550.0f, -1050.0f, 21250.0f, 54);
        g_plAnim = 8;
        g_plMode = 7;
        g_plStep = 0;
        t->child_done = 0;
        v93 = name2id("kaiwa11");
        make_kaiwawin(v93, 42, P(t));
        ++t->at<u8>(24);
      }
      return;
    case 0xBE:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        eventeye_on( 0, 5780.0f, -2550.0f, -30150.0f, 1330.0f, -1050.0f, -28970.0f, 54);
        a1 = t->child_done;
        if ( a1 == (u32)1 )
        {
          flag_on(371);
          g_gameMode = 8;
          g_gameMode2 = 268435461;
          mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
          mem<u32>(t->at<u32>(12) + 16) = 1;
          t->at<u8>(25) = -1;
          flag_off(284);
          return kill_task(P(t));
        }
        else if ( (s32)a1 >= 100 )
        {
LABEL_309:
          t->child_done = 0;
          v94 = (u16)a1 - 100;
          v95 = name2id("kaiwa11");
          return make_kaiwawin(v95, v94, P(t));
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        if ( check_flag(371) )
        {
LABEL_299:
          mem<u32>(t->at<u32>(12) + 16) = 1;
          return kill_task(P(t));
        }
        else
        {
          eventeye_on( 0, 5780.0f, -2550.0f, -30150.0f, 1330.0f, -1050.0f, -28970.0f, 54);
          g_plAnim = 8;
          g_plMode = 7;
          g_plStep = 0;
          t->child_done = 0;
          v96 = name2id("kaiwa11");
          make_kaiwawin(v96, 19, P(t));
          ++t->at<u8>(24);
        }
      }
      return;
    case 0xBF:
      if ( mem<u8>(a1 + 24) != 1 )
      {
        if ( mem<u8>(a1 + 24) )
          return;
        mem<u32>(a1 + 16) = 0;
        if ( g_scenario == 3 )
        {
          if ( check_flag(742) )
          {
            v98 = name2id("kaiwa11");
            make_kaiwawin(v98, 535, P(t));
          }
          else
          {
            flag_on(742);
            v97 = name2id("kaiwa11");
            make_kaiwawin(v97, 534, P(t));
          }
          ++t->at<u8>(24);
          return;
        }
LABEL_328:
        mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
        return kill_task(P(a1));
      }
      v53 = mem<u32>(a1 + 16);
      if ( v53 == 1 )
        goto LABEL_328;
      if ( v53 >= 100 )
      {
LABEL_330:
        mem<u32>(a1 + 16) = 0;
        v99 = v53 - 100;
        v100 = name2id("kaiwa11");
        return make_kaiwawin(v100, v99, P(t));
      }
      return;
    default:
      return;
  }
}

// 80059F94 script02_160__FP7task_st
void script02_160(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    u64 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    u64 v7 = 0;
    s16 v8 = 0;
    u64 v9 = 0;
    u64 v10 = 0;
    s32 v11 = 0;
    s16 v12 = 0;
    u64 v13 = 0;
    u64 v14 = 0;
    u64 v15 = 0;
    s32 v16 = 0;
    s16 v17 = 0;
    u64 v18 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = mem<s16>(a1 + 40);
  if ( v2 == 193 )
  {
    if ( mem<u8>(a1 + 24) == 1 )
    {
      a1 = mem<u32>(a1 + 16);
      if ( a1 == (u32)1 )
      {
        flag_on(384);
        g_plMode = 0;
        g_plStep = 0;
        pl_del(1);
        mem<u32>(t->at<u32>(12) + 16) = 1;
        return kill_task(P(t));
      }
      else if ( (s32)a1 >= 100 )
      {
LABEL_18:
        t->child_done = 0;
        v8 = (u16)a1 - 100;
        v9 = name2id("common");
        return make_kaiwawin(v9, v8, P(t));
      }
    }
    else if ( !mem<u8>(a1 + 24) )
    {
      if ( g_scenario != 6 || check_flag(384) )
      {
        flag_off(358);
        mem<u32>(t->at<u32>(12) + 16) = 1;
        return kill_task(P(t));
      }
      else
      {
        g_plMode = 2;
        g_plStep = 0;
        t->child_done = 0;
        set_string_dic(0, 0, 1);
        v14 = name2id("common");
        make_kaiwawin(v14, 101, P(t));
        ++t->at<u8>(24);
      }
    }
  }
  else if ( v2 >= 193 )
  {
    if ( v2 < 195 )
    {
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v16 = mem<u32>(a1 + 16);
        if ( v16 == 1 )
        {
LABEL_26:
          g_plMode = 0;
          g_plStep = 0;
          mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
          return kill_task(P(a1));
        }
        else if ( v16 >= 100 )
        {
          mem<u32>(a1 + 16) = 0;
          v17 = v16 - 100;
          v18 = name2id("kaiwa02");
          return make_kaiwawin(v18, v17, P(t));
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        g_plMode = 2;
        g_plStep = 0;
        mem<u32>(a1 + 16) = 0;
        v15 = name2id("kaiwa02");
        make_kaiwawin(v15, 110, P(t));
        ++t->at<u8>(24);
      }
    }
  }
  else if ( v2 >= 192 )
  {
    v3 = mem<u8>(a1 + 24);
    switch ( v3 )
    {
      case 0u:
        g_plMode = 2;
        g_plStep = 0;
        mem<u32>(a1 + 16) = 0;
        v4 = name2id("common");
        make_kaiwawin(v4, 155, P(t));
        ++t->at<u8>(24);
        break;
      case 1u:
        v5 = mem<u32>(a1 + 16);
        if ( v5 == 1 )
        {
          mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
          kill_task(P(a1));
        }
        else if ( v5 >= 100 )
        {
          v6 = (s16)(v5 - 100);
          if ( v6 == 157 )
            mem<u8>(a1 + 24) = v3 + 1;
          mem<u32>(a1 + 16) = 0;
          v7 = name2id("common");
          make_kaiwawin(v7, v6, P(t));
        }
        break;
      case 2u:
        a1 = mem<u32>(a1 + 16);
        if ( a1 == (u32)1 )
        {
          set_fade_out();
          ++t->at<u8>(24);
        }
        else if ( (s32)a1 >= 100 )
        {
          goto LABEL_18;
        }
        break;
      case 3u:
        a1 = (u32)check_fade();
        if ( !a1 )
        {
          b_pl_recover_bed();
          Se_On(0, 49, 0);
          t->at<u32>(32) = 0;
          ++t->at<u8>(24);
        }
        break;
      case 4u:
        a1 = mem<u32>(a1 + 32);
        t->at<u32>(32) = a1 + 1;
        if ( (s32)a1 > 30 )
        {
          set_fade_in();
          ++t->at<u8>(24);
        }
        break;
      case 5u:
        a1 = (u32)check_fade();
        if ( !a1 )
        {
          t->child_done = 0;
          v10 = name2id("common");
          make_kaiwawin(v10, 159, P(t));
          ++t->at<u8>(24);
        }
        break;
      case 6u:
        v11 = mem<u32>(a1 + 16);
        if ( v11 == 1 )
          goto LABEL_26;
        if ( v11 >= 100 )
        {
          mem<u32>(a1 + 16) = 0;
          v12 = v11 - 100;
          v13 = name2id("common");
          make_kaiwawin(v13, v12, P(t));
        }
        break;
      default:
        return;
    }
  }
  return;
}

// 80059F90 script02_180__FP7task_st
void script02_180(task_st* t) {
  return;
}

// 80059B38 script02_200__FP7task_st
void script02_200(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    u64 v4 = 0;
    s16 v5 = 0;
    u64 v6 = 0;
    s32 v7 = 0;
    u64 v8 = 0;
    s32 v9 = 0;
    u64 v10 = 0;
    s16 v11 = 0;
    u64 v12 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = mem<s16>(a1 + 40);
  if ( v2 != 240 )
  {
    if ( v2 >= 240 )
    {
      if ( v2 == 242 )
      {
        if ( mem<u8>(a1 + 24) != 1 )
        {
          if ( mem<u8>(a1 + 24) )
            return;
          if ( !check_flag(357) )
          {
            g_plMode = 2;
            g_plStep = 0;
            t->child_done = 0;
            v10 = name2id("kaiwa11");
            make_kaiwawin(v10, 46, P(t));
            ++t->at<u8>(24);
            return;
          }
          goto LABEL_42;
        }
        v9 = mem<u32>(a1 + 16);
        if ( v9 == 1 )
          goto LABEL_44;
        if ( v9 < 100 )
          return;
      }
      else
      {
        if ( v2 >= 242 )
          return;
        if ( mem<u8>(a1 + 24) != 1 )
        {
          if ( mem<u8>(a1 + 24) )
            return;
          if ( !check_flag(356) )
          {
            g_plMode = 2;
            g_plStep = 0;
            t->child_done = 0;
            v8 = name2id("kaiwa11");
            make_kaiwawin(v8, 45, P(t));
            ++t->at<u8>(24);
            return;
          }
          goto LABEL_42;
        }
        v9 = mem<u32>(a1 + 16);
        if ( v9 == 1 )
        {
LABEL_44:
          g_plMode = 0;
          g_plStep = 0;
          mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
          return kill_task(P(a1));
        }
        if ( v9 < 100 )
          return;
      }
      mem<u32>(a1 + 16) = 0;
      v11 = v9 - 100;
      v12 = name2id("kaiwa11");
      return make_kaiwawin(v12, v11, P(t));
    }
    if ( v2 == 238 )
    {
      if ( mem<u8>(a1 + 24) == 1 )
      {
        return eventeye_on( 0, 41070.0f, -7250.0f, -32050.0f, 36340.0f, -6350.0f, -29620.0f, 54);
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        eventeye_on( 0, 41070.0f, -7250.0f, -32050.0f, 36340.0f, -6350.0f, -29620.0f, 54);
        a1 = (u32)(gc<u8>(0x803E0000));
        if ( !g_plMode )
        {
          g_plMode = 2;
          g_plStep = 0;
          g_gameMode = 7;
          g_gameMode2 = 132432;
          mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
          mem<u32>(t->at<u32>(12) + 16) = 1;
          ++t->at<u8>(24);
        }
      }
    }
    else
    {
      if ( v2 < 238 )
        return;
      v3 = (s8)mem<u8>(a1 + 24);
      if ( v3 == 1 )
      {
        a1 = mem<u32>(a1 + 16);
        if ( a1 == (u32)1 )
        {
          t->at<u32>(32) = 0;
          Se_On(0, 50, 0);
          flag_on(1912);
          ++t->at<u8>(24);
        }
        else if ( (s32)a1 >= 100 )
        {
          t->child_done = 0;
          v5 = (u16)a1 - 100;
          v6 = name2id("common");
          return make_kaiwawin(v6, v5, P(t));
        }
      }
      else
      {
        if ( v3 < 1 )
        {
          if ( v3 < 0 )
            return;
          if ( check_flag(1926) && !check_flag(1912) )
          {
            g_plMode = 2;
            g_plStep = 0;
            t->child_done = 0;
            set_string_dic(0, 2, 12);
            v4 = name2id("common");
            make_kaiwawin(v4, 186, P(t));
            ++t->at<u8>(24);
            return;
          }
LABEL_42:
          mem<u32>(t->at<u32>(12) + 16) = 1;
          return kill_task(P(t));
        }
        if ( v3 < 3 )
        {
          v7 = mem<u32>(a1 + 32);
          mem<u32>(a1 + 32) = v7 + 1;
          if ( v7 > 30 )
            goto LABEL_44;
        }
      }
    }
  }
  return;
}
