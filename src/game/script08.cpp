// script08.o: stage event scripts.
#include "game/field.h"
#include "game/gimmick.h"
#include "game/mdlware.h"
#include "game/memory.h"
#include "game/script.h"
#include "game/sound.h"
#include "game/subsystems.h"

void script08(task_st* t);

// 80097994 script08__FP7task_st
void script08(task_st* t) {
    u64 v2 = 0;
    s32 v3 = 0;
    u64 v4 = 0;
    u64 v5 = 0;
    u64 v6 = 0;
    u64 v7 = 0;
    s8 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s8 v11 = 0;
    s8 v12 = 0;
    s8 v13 = 0;
    s8 v14 = 0;
    s8 v15 = 0;
    s8 v16 = 0;
    s8 v17 = 0;
    s8 v18 = 0;
    u64 v19 = 0;
    s16 v20 = 0;
    u64 v21 = 0;
    s32 v22 = 0;
    u64 v23 = 0;
    u64 v24 = 0;
    u64 v25 = 0;
    u64 v26 = 0;
    s16 v27 = 0;
    u64 v28 = 0;
    u64 v29 = 0;
    u64 v30 = 0;
    u64 v31 = 0;
    u64 v32 = 0;
    s32 v33 = 0;
    s32 v34 = 0;
    u64 v35 = 0;
    u64 v36 = 0;
    u64 v37 = 0;
    u64 v38 = 0;
    s32 v39 = 0;
    u64 v40 = 0;
    u64 v41 = 0;
    s16 v42 = 0;
    u64 v43 = 0;
    s32 v44 = 0;
    s32 v45 = 0;
    s16 v46 = 0;
    u64 v47 = 0;
    u64 v48 = 0;
    s16 v49 = 0;
    u64 v50 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  switch ( mem<u16>(a1 + 40) )
  {
    case 0x1EE:
      if ( !mem<u8>(a1 + 24) )
        goto LABEL_359;
      return;
    case 0x1EF:
      if ( !mem<u8>(a1 + 24) )
      {
        if ( !check_flag(1106) )
        {
          flag_on(1106);
          flag_on(1095);
          g_gameMode = 4;
          g_gameMode2 = 66;
          mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
        }
        goto LABEL_377;
      }
      return;
    case 0x1F0:
      if ( !mem<u8>(a1 + 24) )
      {
        if ( check_flag(1107) )
        {
          g_gameMode = 7;
          g_gameMode2 = 525657;
        }
        else
        {
          flag_on(1107);
          flag_off(1096);
          g_gameMode = 4;
          g_gameMode2 = 68;
        }
        ++t->at<u8>(24);
      }
      return;
    case 0x1F1:
      if ( !mem<u8>(a1 + 24) )
      {
        if ( !check_flag(1109) && check_flag(1108) )
        {
          flag_on(1109);
          flag_on(1115);
          g_gameMode = 4;
          g_gameMode2 = 71;
          mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
        }
        goto LABEL_377;
      }
      return;
    case 0x1F2:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v3 = mem<u32>(a1 + 16);
        if ( v3 == 1 )
          goto LABEL_359;
        if ( v3 >= 100 )
          goto LABEL_524;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        v2 = name2id("kaiwa08");
        make_kaiwawin(v2, 29, P(t));
        ++t->at<u8>(24);
      }
      return;
    case 0x1F3:
      if ( !mem<u8>(a1 + 24) )
      {
        if ( !check_flag(1112) )
        {
          flag_on(1112);
          flag_on(1093);
          g_gameMode = 4;
          g_gameMode2 = 92;
          mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
        }
        goto LABEL_377;
      }
      return;
    case 0x1F4:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        a1 = mem<u32>(a1 + 16);
        if ( a1 == (u32)1 )
        {
          g_gameMode = 8;
          g_gameMode2 = 268435540;
          flag_on(1101);
          flag_on(1100);
          flag_on(1092);
          mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
          return kill_task(P(t));
        }
        else if ( (s32)a1 >= 100 )
        {
          goto LABEL_396;
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        g_plMode = 2;
        g_plStep = 0;
        mem<u32>(a1 + 16) = 0;
        v4 = name2id("kaiwa08");
        make_kaiwawin(v4, 23, P(t));
        ++t->at<u8>(24);
      }
      return;
    case 0x1F5:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        a1 = mem<u32>(a1 + 16);
        if ( a1 == (u32)1 )
        {
          g_gameMode = 8;
          g_gameMode2 = 268435539;
          flag_on(1100);
          flag_on(1101);
          flag_on(1094);
          flag_on(1102);
          mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
          return kill_task(P(t));
        }
        else if ( (s32)a1 >= 100 )
        {
          goto LABEL_396;
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        g_plMode = 2;
        g_plStep = 0;
        mem<u32>(a1 + 16) = 0;
        v5 = name2id("kaiwa08");
        make_kaiwawin(v5, 22, P(t));
        ++t->at<u8>(24);
      }
      return;
    case 0x1F6:
      if ( !mem<u8>(a1 + 24) )
      {
        if ( !check_flag(1113) )
        {
          flag_on(1113);
          flag_on(1090);
          g_gameMode = 4;
          g_gameMode2 = 93;
          mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
        }
        goto LABEL_377;
      }
      return;
    case 0x1F7:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        a1 = mem<u32>(a1 + 16);
        if ( a1 == (u32)1 )
        {
          g_gameMode = 8;
          g_gameMode2 = 268435541;
          flag_on(1097);
          flag_on(1098);
          flag_on(1091);
          flag_on(1099);
          mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
          return kill_task(P(t));
        }
        else if ( (s32)a1 >= 100 )
        {
          goto LABEL_396;
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        g_plMode = 2;
        g_plStep = 0;
        mem<u32>(a1 + 16) = 0;
        v6 = name2id("kaiwa08");
        make_kaiwawin(v6, 25, P(t));
        ++t->at<u8>(24);
      }
      return;
    case 0x1F8:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        a1 = mem<u32>(a1 + 16);
        if ( a1 == (u32)1 )
        {
          g_gameMode = 8;
          g_gameMode2 = 268435542;
          flag_on(1098);
          flag_on(1097);
          flag_on(1089);
          mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
          return kill_task(P(t));
        }
        else if ( (s32)a1 >= 100 )
        {
          goto LABEL_396;
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        v7 = name2id("kaiwa08");
        make_kaiwawin(v7, 26, P(t));
        ++t->at<u8>(24);
      }
      return;
    case 0x1F9:
      if ( !mem<u8>(a1 + 24) )
      {
        if ( check_flag(1114) )
        {
          if ( !check_flag(1109) )
            flag_off(1115);
        }
        else
        {
          flag_on(1114);
          flag_on(1088);
          g_gameMode = 4;
          g_gameMode2 = 94;
          mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
        }
        goto LABEL_377;
      }
      return;
    case 0x1FA:
      v8 = mem<u8>(a1 + 24);
      if ( v8 == 2 )
      {
        v9 = mem<u32>(a1 + 16);
        if ( v9 == 1 )
        {
          if ( mem<u8>(a1 + 25) )
            goto LABEL_359;
          mem<u8>(a1 + 24) = v8 + 1;
        }
        else if ( v9 >= 100 )
        {
          goto LABEL_336;
        }
      }
      else if ( v8 >= 2 )
      {
        if ( v8 < 4 )
        {
          switch ( mem<u8>(a1 + 25) )
          {
            case 0u:
              goto LABEL_86;
            case 1u:
              if ( !check_fade() )
              {
                flag_on(1118);
                ++t->at<u8>(25);
              }
              break;
            case 2u:
              set_fade_in();
              ++t->at<u8>(25);
              break;
            case 3u:
              if ( check_flag(1127) )
              {
LABEL_86:
                set_fade_out();
                ++t->at<u8>(25);
              }
              break;
            case 4u:
              if ( !check_fade() )
              {
                t->at<u32>(32) = 0;
                ++t->at<u8>(25);
              }
              break;
            case 5u:
              v10 = mem<u32>(a1 + 32);
              t->at<u32>(32) = v10 + 1;
              if ( v10 > 5 )
              {
                t->at<u32>(32) = 0;
                set_fade_in();
                ++t->at<u8>(25);
              }
              break;
            case 6u:
              if ( !check_fade() )
                goto LABEL_465;
              break;
            default:
              break;
          }
          a1 = (u32)check_flag(1118);
          if ( a1 )
          {
            a1 = (u32)check_flag(1120);
            if ( a1 )
            {
              a1 = (u32)check_flag(1121);
              if ( a1 )
              {
                a1 = (u32)check_flag(1122);
                if ( a1 )
                {
                  a1 = (u32)check_flag(1123);
                  if ( a1 )
                  {
                    a1 = (u32)check_flag(1124);
                    if ( a1 )
                    {
                      a1 = (u32)check_flag(1125);
                      if ( a1 )
                        check_flag(1126);
  return;
                    }
                  }
                }
              }
            }
          }
        }
      }
      else if ( v8 )
      {
        if ( v8 >= 0 )
          goto LABEL_330;
      }
      else if ( check_flag(1117) )
      {
        t->at<u8>(24) = 1;
        t->at<u8>(25) = 17;
        return;
      }
      else
      {
        a1 = (u32)check_flag(1118);
        t->at<u8>(24) = 1;
        if ( a1 )
        {
          t->at<u8>(25) = 1;
        }
        else
        {
          t->at<u8>(25) = 0;
          return;
        }
      }
      return;
    case 0x1FB:
      v11 = mem<u8>(a1 + 24);
      if ( v11 == 2 )
      {
        v9 = mem<u32>(a1 + 16);
        if ( v9 == 1 )
        {
          if ( mem<u8>(a1 + 25) )
            goto LABEL_359;
          mem<u8>(a1 + 24) = v11 + 1;
        }
        else if ( v9 >= 100 )
        {
          goto LABEL_336;
        }
      }
      else if ( v11 >= 2 )
      {
        if ( v11 < 4 )
        {
          switch ( mem<u8>(a1 + 25) )
          {
            case 0u:
              goto LABEL_342;
            case 1u:
              a1 = (u32)check_fade();
              if ( !a1 )
              {
                flag_on(1119);
                ++t->at<u8>(25);
              }
              break;
            case 2u:
              goto LABEL_340;
            case 3u:
              a1 = (u32)check_flag(1128);
              if ( a1 )
                goto LABEL_342;
              break;
            case 4u:
              a1 = (u32)check_fade();
              if ( !a1 )
              {
                t->at<u32>(32) = 0;
                ++t->at<u8>(25);
              }
              break;
            case 5u:
              a1 = mem<u32>(a1 + 32);
              t->at<u32>(32) = a1 + 1;
              if ( (s32)a1 > 5 )
                goto LABEL_346;
              break;
            case 6u:
              a1 = (u32)check_fade();
              if ( !a1 )
                goto LABEL_465;
              break;
            default:
              return;
          }
        }
      }
      else if ( v11 )
      {
        if ( v11 >= 0 )
          goto LABEL_330;
      }
      else
      {
        if ( check_flag(1117) )
        {
          t->at<u8>(24) = 1;
          t->at<u8>(25) = 17;
        }
        else
        {
          t->at<u8>(24) = 1;
          t->at<u8>(25) = 2;
        }
        return;
      }
      return;
    case 0x1FC:
      v12 = mem<u8>(a1 + 24);
      if ( v12 == 2 )
      {
        v9 = mem<u32>(a1 + 16);
        if ( v9 == 1 )
        {
          if ( mem<u8>(a1 + 25) )
            goto LABEL_359;
          mem<u8>(a1 + 24) = v12 + 1;
        }
        else if ( v9 >= 100 )
        {
          goto LABEL_336;
        }
      }
      else if ( v12 >= 2 )
      {
        if ( v12 < 4 )
        {
          switch ( mem<u8>(a1 + 25) )
          {
            case 0u:
              goto LABEL_342;
            case 1u:
              a1 = (u32)check_fade();
              if ( !a1 )
              {
                flag_on(1120);
                ++t->at<u8>(25);
              }
              break;
            case 2u:
              goto LABEL_340;
            case 3u:
              a1 = (u32)check_flag(1129);
              if ( a1 )
                goto LABEL_342;
              break;
            case 4u:
              a1 = (u32)check_fade();
              if ( !a1 )
              {
                t->at<u32>(32) = 0;
                ++t->at<u8>(25);
              }
              break;
            case 5u:
              a1 = mem<u32>(a1 + 32);
              t->at<u32>(32) = a1 + 1;
              if ( (s32)a1 > 5 )
                goto LABEL_346;
              break;
            case 6u:
              a1 = (u32)check_fade();
              if ( !a1 )
                goto LABEL_465;
              break;
            default:
              return;
          }
        }
      }
      else if ( v12 )
      {
        if ( v12 >= 0 )
          goto LABEL_330;
      }
      else if ( check_flag(1117) )
      {
        t->at<u8>(24) = 1;
        t->at<u8>(25) = 17;
        return;
      }
      else
      {
        if ( check_flag(1120) )
        {
          t->at<u8>(24) = 1;
          t->at<u8>(25) = 4;
        }
        else
        {
          t->at<u8>(24) = 1;
          t->at<u8>(25) = 0;
        }
        return;
      }
      return;
    case 0x1FD:
      v13 = mem<u8>(a1 + 24);
      if ( v13 == 2 )
      {
        v9 = mem<u32>(a1 + 16);
        if ( v9 == 1 )
        {
          if ( mem<u8>(a1 + 25) )
            goto LABEL_359;
          mem<u8>(a1 + 24) = v13 + 1;
        }
        else if ( v9 >= 100 )
        {
          goto LABEL_336;
        }
      }
      else if ( v13 >= 2 )
      {
        if ( v13 < 4 )
        {
          switch ( mem<u8>(a1 + 25) )
          {
            case 0u:
              goto LABEL_342;
            case 1u:
              a1 = (u32)check_fade();
              if ( !a1 )
              {
                flag_on(1121);
                ++t->at<u8>(25);
              }
              break;
            case 2u:
              goto LABEL_340;
            case 3u:
              a1 = (u32)check_flag(1130);
              if ( a1 )
                goto LABEL_342;
              break;
            case 4u:
              a1 = (u32)check_fade();
              if ( !a1 )
              {
                t->at<u32>(32) = 0;
                ++t->at<u8>(25);
              }
              break;
            case 5u:
              a1 = mem<u32>(a1 + 32);
              t->at<u32>(32) = a1 + 1;
              if ( (s32)a1 > 5 )
                goto LABEL_346;
              break;
            case 6u:
              a1 = (u32)check_fade();
              if ( !a1 )
                goto LABEL_465;
              break;
            default:
              return;
          }
        }
      }
      else if ( v13 )
      {
        if ( v13 >= 0 )
          goto LABEL_330;
      }
      else if ( check_flag(1117) )
      {
        t->at<u8>(24) = 1;
        t->at<u8>(25) = 17;
        return;
      }
      else
      {
        if ( check_flag(1121) )
        {
          t->at<u8>(24) = 1;
          t->at<u8>(25) = 6;
        }
        else
        {
          t->at<u8>(24) = 1;
          t->at<u8>(25) = 0;
        }
        return;
      }
      return;
    case 0x1FE:
      v14 = mem<u8>(a1 + 24);
      if ( v14 == 2 )
      {
        v9 = mem<u32>(a1 + 16);
        if ( v9 == 1 )
        {
          if ( mem<u8>(a1 + 25) )
            goto LABEL_359;
          mem<u8>(a1 + 24) = v14 + 1;
        }
        else if ( v9 >= 100 )
        {
          goto LABEL_336;
        }
      }
      else if ( v14 >= 2 )
      {
        if ( v14 < 4 )
        {
          switch ( mem<u8>(a1 + 25) )
          {
            case 0u:
              goto LABEL_342;
            case 1u:
              a1 = (u32)check_fade();
              if ( !a1 )
              {
                flag_on(1122);
                ++t->at<u8>(25);
              }
              break;
            case 2u:
              goto LABEL_340;
            case 3u:
              a1 = (u32)check_flag(1131);
              if ( a1 )
                goto LABEL_342;
              break;
            case 4u:
              a1 = (u32)check_fade();
              if ( !a1 )
              {
                t->at<u32>(32) = 0;
                ++t->at<u8>(25);
              }
              break;
            case 5u:
              a1 = mem<u32>(a1 + 32);
              t->at<u32>(32) = a1 + 1;
              if ( (s32)a1 > 5 )
                goto LABEL_346;
              break;
            case 6u:
              a1 = (u32)check_fade();
              if ( !a1 )
                goto LABEL_465;
              break;
            default:
              return;
          }
        }
      }
      else if ( v14 )
      {
        if ( v14 >= 0 )
          goto LABEL_330;
      }
      else if ( check_flag(1117) )
      {
        t->at<u8>(24) = 1;
        t->at<u8>(25) = 17;
        return;
      }
      else
      {
        if ( check_flag(1122) )
        {
          t->at<u8>(24) = 1;
          t->at<u8>(25) = 8;
        }
        else
        {
          t->at<u8>(24) = 1;
          t->at<u8>(25) = 0;
        }
        return;
      }
      return;
    case 0x1FF:
      v15 = mem<u8>(a1 + 24);
      if ( v15 == 2 )
      {
        v9 = mem<u32>(a1 + 16);
        if ( v9 == 1 )
        {
          if ( mem<u8>(a1 + 25) )
            goto LABEL_359;
          mem<u8>(a1 + 24) = v15 + 1;
        }
        else if ( v9 >= 100 )
        {
          goto LABEL_336;
        }
      }
      else if ( v15 >= 2 )
      {
        if ( v15 < 4 )
        {
          switch ( mem<u8>(a1 + 25) )
          {
            case 0u:
              goto LABEL_342;
            case 1u:
              a1 = (u32)check_fade();
              if ( !a1 )
              {
                flag_on(1123);
                ++t->at<u8>(25);
              }
              break;
            case 2u:
              goto LABEL_340;
            case 3u:
              a1 = (u32)check_flag(1132);
              if ( a1 )
                goto LABEL_342;
              break;
            case 4u:
              a1 = (u32)check_fade();
              if ( !a1 )
              {
                t->at<u32>(32) = 0;
                ++t->at<u8>(25);
              }
              break;
            case 5u:
              a1 = mem<u32>(a1 + 32);
              t->at<u32>(32) = a1 + 1;
              if ( (s32)a1 > 5 )
                goto LABEL_346;
              break;
            case 6u:
              a1 = (u32)check_fade();
              if ( !a1 )
                goto LABEL_465;
              break;
            default:
              return;
          }
        }
      }
      else if ( v15 )
      {
        if ( v15 >= 0 )
          goto LABEL_330;
      }
      else if ( check_flag(1117) )
      {
        t->at<u8>(24) = 1;
        t->at<u8>(25) = 17;
        return;
      }
      else
      {
        if ( check_flag(1123) )
        {
          t->at<u8>(24) = 1;
          t->at<u8>(25) = 10;
        }
        else
        {
          t->at<u8>(24) = 1;
          t->at<u8>(25) = 0;
        }
        return;
      }
      return;
    case 0x200:
      v16 = mem<u8>(a1 + 24);
      if ( v16 == 2 )
      {
        v9 = mem<u32>(a1 + 16);
        if ( v9 == 1 )
        {
          if ( mem<u8>(a1 + 25) )
            goto LABEL_359;
          mem<u8>(a1 + 24) = v16 + 1;
        }
        else if ( v9 >= 100 )
        {
          goto LABEL_336;
        }
      }
      else if ( v16 >= 2 )
      {
        if ( v16 < 4 )
        {
          switch ( mem<u8>(a1 + 25) )
          {
            case 0u:
              goto LABEL_342;
            case 1u:
              a1 = (u32)check_fade();
              if ( !a1 )
              {
                flag_on(1124);
                ++t->at<u8>(25);
              }
              break;
            case 2u:
              goto LABEL_340;
            case 3u:
              a1 = (u32)check_flag(1133);
              if ( a1 )
                goto LABEL_342;
              break;
            case 4u:
              a1 = (u32)check_fade();
              if ( !a1 )
              {
                t->at<u32>(32) = 0;
                ++t->at<u8>(25);
              }
              break;
            case 5u:
              a1 = mem<u32>(a1 + 32);
              t->at<u32>(32) = a1 + 1;
              if ( (s32)a1 > 5 )
              {
                t->at<u32>(32) = 0;
                flag_on(1105);
                flag_on(1117);
                g_gameMode = 4;
                g_gameMode2 = 65;
                mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
                ++t->at<u8>(25);
              }
              break;
            default:
              return;
          }
        }
      }
      else if ( v16 )
      {
        if ( v16 >= 0 )
          goto LABEL_330;
      }
      else if ( check_flag(1117) )
      {
        t->at<u8>(24) = 1;
        t->at<u8>(25) = 17;
        return;
      }
      else if ( check_flag(1124) )
      {
        t->at<u8>(24) = 1;
        t->at<u8>(25) = 12;
        return;
      }
      else
      {
        t->at<u8>(24) = 3;
        t->at<u8>(25) = 0;
        return;
      }
      return;
    case 0x201:
      v17 = mem<u8>(a1 + 24);
      if ( v17 == 2 )
      {
        v9 = mem<u32>(a1 + 16);
        if ( v9 == 1 )
        {
          if ( mem<u8>(a1 + 25) )
            goto LABEL_359;
          mem<u8>(a1 + 24) = v17 + 1;
        }
        else if ( v9 >= 100 )
        {
          goto LABEL_336;
        }
      }
      else if ( v17 >= 2 )
      {
        if ( v17 < 4 )
        {
          switch ( mem<u8>(a1 + 25) )
          {
            case 0u:
              goto LABEL_342;
            case 1u:
              a1 = (u32)check_fade();
              if ( !a1 )
              {
                flag_on(1125);
                ++t->at<u8>(25);
              }
              break;
            case 2u:
              goto LABEL_340;
            case 3u:
              a1 = (u32)check_flag(1134);
              if ( a1 )
                goto LABEL_342;
              break;
            case 4u:
              a1 = (u32)check_fade();
              if ( !a1 )
              {
                t->at<u32>(32) = 0;
                ++t->at<u8>(25);
              }
              break;
            case 5u:
              a1 = mem<u32>(a1 + 32);
              t->at<u32>(32) = a1 + 1;
              if ( (s32)a1 > 5 )
                goto LABEL_346;
              break;
            case 6u:
              a1 = (u32)check_fade();
              if ( !a1 )
                goto LABEL_465;
              break;
            default:
              return;
          }
        }
      }
      else if ( v17 )
      {
        if ( v17 >= 0 )
          goto LABEL_330;
      }
      else if ( check_flag(1117) )
      {
        t->at<u8>(24) = 1;
        t->at<u8>(25) = 17;
        return;
      }
      else
      {
        if ( check_flag(1125) )
        {
          t->at<u8>(24) = 1;
          t->at<u8>(25) = 14;
        }
        else
        {
          t->at<u8>(24) = 1;
          t->at<u8>(25) = 0;
        }
        return;
      }
      return;
    case 0x202:
      v18 = mem<u8>(a1 + 24);
      if ( v18 == 2 )
      {
        v9 = mem<u32>(a1 + 16);
        if ( v9 == 1 )
        {
          if ( mem<u8>(a1 + 25) )
            goto LABEL_359;
          mem<u8>(a1 + 24) = v18 + 1;
        }
        else if ( v9 >= 100 )
        {
LABEL_336:
          mem<u32>(a1 + 16) = 0;
          v20 = v9 - 100;
          v21 = name2id("kaiwa08");
          return make_kaiwawin(v21, v20, P(t));
        }
      }
      else if ( v18 >= 2 )
      {
        if ( v18 < 4 )
        {
          switch ( mem<u8>(a1 + 25) )
          {
            case 0u:
              goto LABEL_342;
            case 1u:
              a1 = (u32)check_fade();
              if ( !a1 )
              {
                flag_on(1126);
                ++t->at<u8>(25);
              }
              break;
            case 2u:
LABEL_340:
              set_fade_in();
              ++t->at<u8>(25);
              break;
            case 3u:
              a1 = (u32)check_flag(1135);
              if ( a1 )
              {
LABEL_342:
                set_fade_out();
                ++t->at<u8>(25);
              }
              break;
            case 4u:
              a1 = (u32)check_fade();
              if ( !a1 )
              {
                t->at<u32>(32) = 0;
                ++t->at<u8>(25);
              }
              break;
            case 5u:
              a1 = mem<u32>(a1 + 32);
              t->at<u32>(32) = a1 + 1;
              if ( (s32)a1 > 5 )
              {
LABEL_346:
                t->at<u32>(32) = 0;
                set_fade_in();
                ++t->at<u8>(25);
              }
              break;
            case 6u:
              a1 = (u32)check_fade();
              if ( !a1 )
                goto LABEL_465;
              break;
            default:
              return;
          }
        }
      }
      else if ( v18 )
      {
        if ( v18 >= 0 )
        {
LABEL_330:
          mem<u32>(a1 + 16) = 0;
          v19 = name2id("kaiwa08");
          make_kaiwawin(v19, (s8)t->at<u8>(25), P(t));
          ++t->at<u8>(24);
        }
      }
      else if ( check_flag(1117) )
      {
        t->at<u8>(24) = 1;
        t->at<u8>(25) = 17;
        return;
      }
      else
      {
        if ( check_flag(1126) )
        {
          t->at<u8>(24) = 1;
          t->at<u8>(25) = 16;
        }
        else
        {
          t->at<u8>(24) = 1;
          t->at<u8>(25) = 0;
        }
        return;
      }
      return;
    case 0x203:
      v22 = (s8)mem<u8>(a1 + 24);
      if ( v22 == 1 )
      {
        v3 = mem<u32>(a1 + 16);
        if ( v3 == 1 )
        {
LABEL_359:
          mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
          return kill_task(P(a1));
        }
        else if ( v3 >= 100 )
        {
          goto LABEL_524;
        }
      }
      else if ( v22 >= 1 )
      {
        if ( v22 < 3 && mem<u32>(a1 + 16) == 1 )
        {
          mem<u32>(mem<u32>(a1 + 12) + 16) = 2;
          return kill_task(P(a1));
        }
      }
      else if ( v22 >= 0 )
      {
        mem<u32>(a1 + 16) = 0;
        if ( check_flag(1116) )
        {
          v24 = name2id("kaiwa08");
          make_kaiwawin(v24, 20, P(t));
          t->at<u8>(24) = 2;
        }
        else
        {
          v23 = name2id("kaiwa08");
          make_kaiwawin(v23, 19, P(t));
          t->at<u8>(24) = 1;
        }
      }
      return;
    case 0x204:
      if ( !mem<u8>(a1 + 24) )
      {
        if ( check_flag(1110) || !check_flag(1109) )
          goto LABEL_368;
        flag_on(1110);
        g_gameMode = 4;
        g_gameMode2 = 72;
        mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
        ++t->at<u8>(24);
      }
      return;
    case 0x205:
      if ( !mem<u8>(a1 + 24) )
      {
        if ( check_flag(1108) || !check_flag(1107) )
        {
LABEL_368:
          mem<u32>(t->at<u32>(12) + 16) = -100;
          return kill_task(P(t));
        }
        else
        {
          flag_on(1108);
          g_gameMode = 4;
          g_gameMode2 = 70;
          mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
          ++t->at<u8>(24);
        }
      }
      return;
    case 0x206:
      if ( !mem<u8>(a1 + 24) )
      {
        if ( !check_flag(1104) )
        {
          flag_on(1104);
          g_gameMode = 4;
          g_gameMode2 = 64;
          mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
        }
LABEL_377:
        t->child_done = 0;
        return kill_task(P(t));
      }
      return;
    case 0x207:
      if ( !mem<u8>(a1 + 24) )
      {
        if ( check_flag(1111) || !check_flag(1110) )
        {
          last_door_flg_on();
          g_gameMode = 7;
          g_gameMode2 = 527681;
          ++t->at<u8>(24);
        }
        else
        {
          minimap_flag_on2(13, 0);
          flag_on(1111);
          g_gameMode = 4;
          g_gameMode2 = 73;
          ++t->at<u8>(24);
        }
      }
      return;
    case 0x208:
      if ( !mem<u8>(a1 + 24) )
      {
        if ( check_flag(1136) )
          goto LABEL_465;
        a1 = (u32)(gc<u8>(0x803E0000));
        if ( !g_plMode )
        {
          flag_on(1136);
          g_gameMode = 0;
          g_gameMode2 = 8;
          mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
          mem<u32>(t->at<u32>(12) + 16) = 1;
          return kill_task(P(t));
        }
      }
      return;
    case 0x209:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        a1 = mem<u32>(a1 + 16);
        if ( a1 == (u32)1 )
        {
          t->at<u8>(25) = -1;
          make_script(512, P(t->at<u32>(12)));
          ++t->at<u8>(24);
        }
        else if ( (s32)a1 >= 100 )
        {
LABEL_396:
          t->child_done = 0;
          v27 = (u16)a1 - 100;
          v28 = name2id("kaiwa08");
          return make_kaiwawin(v28, v27, P(t));
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        if ( check_flag(1105) )
          return kill_task(P(t));
        g_plMode = 2;
        g_plStep = 0;
        t->child_done = 0;
        v25 = name2id("kaiwa08");
        make_kaiwawin(v25, 50, P(t));
        t->at<u8>(25) = 0;
        v26 = name2id("f02");
        make_npc_face(0, v26, P((char*)&t->at<u8>(25)), P(t->at<u32>(20) + 1), P(t));
        ++t->at<u8>(24);
      }
      return;
    case 0x20B:
      if ( !mem<u8>(a1 + 24) )
      {
        if ( !check_flag(1097) )
          flag_on(1089);
        goto LABEL_465;
      }
      return;
    case 0x20C:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v3 = mem<u32>(a1 + 16);
        if ( v3 == 1 )
          goto LABEL_409;
        if ( v3 >= 100 )
          goto LABEL_524;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        if ( check_flag(1098) )
        {
          if ( check_flag(1099) )
            return kill_task(P(t));
          g_plMode = 2;
          g_plStep = 0;
          t->child_done = 0;
          v29 = name2id("kaiwa08");
          make_kaiwawin(v29, 27, P(t));
          t->at<u8>(25) = 0;
          v30 = name2id("f02");
          make_npc_face(0, v30, P((char*)&t->at<u8>(25)), P(t->at<u32>(20) + 1), P(t));
          flag_on(1099);
          ++t->at<u8>(24);
        }
        else
        {
          flag_on(1091);
          mem<u32>(t->at<u32>(12) + 16) = 1;
          return kill_task(P(t));
        }
      }
      return;
    case 0x20D:
      if ( !mem<u8>(a1 + 24) )
      {
        if ( !check_flag(1100) )
          flag_on(1092);
        goto LABEL_465;
      }
      return;
    case 0x20E:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v3 = mem<u32>(a1 + 16);
        if ( v3 == 1 )
        {
LABEL_409:
          g_plMode = 0;
          g_plStep = 0;
          mem<u8>(a1 + 25) = -1;
          return kill_task(P(a1));
        }
        else if ( v3 >= 100 )
        {
          goto LABEL_524;
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        if ( check_flag(1101) )
        {
          if ( check_flag(1102) )
          {
            return kill_task(P(t));
          }
          else
          {
            g_plMode = 2;
            g_plStep = 0;
            t->child_done = 0;
            v31 = name2id("kaiwa08");
            make_kaiwawin(v31, 24, P(t));
            t->at<u8>(25) = 34;
            v32 = name2id("f01");
            make_npc_face(0, v32, P((char*)&t->at<u8>(25)), P(t->at<u32>(20) + 1), P(t));
            flag_on(1102);
            ++t->at<u8>(24);
          }
        }
        else
        {
          flag_on(1094);
          mem<u32>(t->at<u32>(12) + 16) = 1;
          return kill_task(P(t));
        }
      }
      return;
    case 0x20F:
      if ( !mem<u8>(a1 + 24) )
      {
        if ( check_flag(1103) )
        {
          g_gameMode = 7;
          g_gameMode2 = 524867;
        }
        else
        {
          flag_on(1103);
          g_gameMode = 4;
          g_gameMode2 = 63;
        }
        ++t->at<u8>(24);
      }
      return;
    case 0x210:
      v33 = mem<u32>(a1 + 12);
      if ( !mem<u32>(v33 + 96) )
      {
        v34 = mem<s8>(v33 + 24);
        if ( v34 == 4 )
        {
          if ( mem<u8>(a1 + 24) == 1 )
          {
            a1 = mem<u32>(v33 + 36);
            mem<u32>(v33 + 36) = a1 + 1;
            if ( (s32)(a1 + 1) > 60 )
            {
              if ( !check_flag(1108) && check_flag(1107) && g_area == 4 )
              {
                last_door_flg_on();
                flag_on(1108);
                g_gameMode = 4;
                g_gameMode2 = 70;
                mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
                ++t->at<u8>(24);
              }
              else if ( !check_flag(1110) && check_flag(1109) && g_area == 11 )
              {
                last_door_flg_on();
                flag_on(1110);
                g_gameMode = 4;
                g_gameMode2 = 72;
                mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
                ++t->at<u8>(24);
              }
              else
              {
                mem<u32>(v33 + 100) = 0;
                ++t->at<u8>(24);
              }
            }
          }
          else if ( !mem<u8>(a1 + 24) )
          {
            mem<u32>(v33 + 100) = 1;
            a1 = (u32)mem<u8>(a1 + 24);
            t->at<u8>(24) = (u8)a1 + 1;
          }
        }
        else if ( v34 == 3 )
        {
          if ( mem<u8>(a1 + 24) == 1 )
          {
            a1 = mem<u32>(a1 + 32);
            t->at<u32>(32) = a1 + 1;
            if ( (s32)(a1 + 1) >= 30 )
            {
              mem<u32>(v33 + 100) = 0;
              t->at<u8>(24) = 0;
            }
          }
          else if ( !mem<u8>(a1 + 24) )
          {
            mem<u32>(v33 + 100) = 1;
            if ( mem<u32>(v33 + 88) )
              mem<u32>(v33 + 92) = 0;
            else
              mem<u32>(v33 + 92) = 1;
            mem<u32>(a1 + 32) = 0;
            a1 = (u32)mem<u8>(a1 + 24);
            t->at<u8>(24) = (u8)a1 + 1;
          }
        }
      }
      return;
    case 0x211:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v3 = mem<u32>(a1 + 16);
        if ( v3 == 1 )
        {
          g_gameMode = 8;
          g_gameMode2 = 268435562;
          mem<u32>(mem<u32>(mem<u32>(a1 + 12) + 12) + 16) = 1;
          mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
          return kill_task(P(a1));
        }
        else if ( v3 >= 100 )
        {
          goto LABEL_524;
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        v35 = name2id("kaiwa08");
        make_kaiwawin(v35, 70, P(t));
        ++t->at<u8>(24);
      }
      return;
    case 0x212:
      if ( !mem<u8>(a1 + 24) )
      {
        if ( !check_flag(1138) )
          flag_on(1138);
        goto LABEL_465;
      }
      return;
    case 0x213:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        a1 = mem<u32>(a1 + 16);
        if ( a1 == (u32)1 )
        {
          g_plMode = 0;
          g_plStep = 0;
          flag_on(1244);
          set_metto(21);
          mem<u32>(t->at<u32>(12) + 16) = 1;
          return kill_task(P(t));
        }
        else if ( (s32)a1 >= 100 )
        {
          goto LABEL_503;
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        set_string_dic(0, 12, 261);
        v36 = name2id("common");
        make_kaiwawin(v36, 104, P(t));
        ++t->at<u8>(24);
      }
      return;
    case 0x214:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        a1 = mem<u32>(a1 + 16);
        if ( a1 == (u32)1 )
        {
          g_plMode = 0;
          g_plStep = 0;
          flag_on(1238);
          set_metto(15);
          mem<u32>(t->at<u32>(12) + 16) = 1;
          return kill_task(P(t));
        }
        else if ( (s32)a1 >= 100 )
        {
          goto LABEL_503;
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        set_string_dic(0, 12, 255);
        v37 = name2id("common");
        make_kaiwawin(v37, 104, P(t));
        ++t->at<u8>(24);
      }
      return;
    case 0x215:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        a1 = mem<u32>(a1 + 16);
        if ( a1 == (u32)1 )
        {
          g_plMode = 0;
          g_plStep = 0;
          flag_on(1230);
          set_metto(7);
          mem<u32>(t->at<u32>(12) + 16) = 1;
          return kill_task(P(t));
        }
        else if ( (s32)a1 >= 100 )
        {
          goto LABEL_503;
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        set_string_dic(0, 12, 247);
        v38 = name2id("common");
        make_kaiwawin(v38, 104, P(t));
        ++t->at<u8>(24);
      }
      return;
    case 0x216:
      v39 = (s8)mem<u8>(a1 + 24);
      if ( v39 == 2 )
      {
        v44 = mem<u32>(a1 + 32);
        mem<u32>(a1 + 32) = v44 + 1;
        if ( v44 <= 30 )
          return;
        goto LABEL_505;
      }
      if ( v39 >= 2 )
      {
        if ( v39 >= 4 )
          return;
        v45 = mem<u32>(a1 + 16);
        if ( v45 != 1 )
        {
          if ( v45 >= 100 )
          {
            mem<u32>(a1 + 16) = 0;
            v46 = v45 - 100;
            v47 = name2id("common");
            return make_kaiwawin(v47, v46, P(t));
          }
          return;
        }
LABEL_505:
        g_plMode = 0;
        g_plStep = 0;
        mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
        return kill_task(P(a1));
      }
      if ( mem<u8>(a1 + 24) )
      {
        if ( v39 >= 0 )
        {
          a1 = mem<u32>(a1 + 16);
          if ( a1 == (u32)1 )
          {
            t->at<u32>(32) = 0;
            Se_On(0, 50, 0);
            flag_on(1911);
            ++t->at<u8>(24);
          }
          else if ( (s32)a1 >= 100 )
          {
LABEL_503:
            t->child_done = 0;
            v42 = (u16)a1 - 100;
            v43 = name2id("common");
            return make_kaiwawin(v43, v42, P(t));
          }
        }
      }
      else if ( !check_flag(1925) || check_flag(1911) )
      {
        if ( check_flag(1925) )
          goto LABEL_465;
        g_plMode = 2;
        g_plStep = 0;
        t->child_done = 0;
        v41 = name2id("kaiwa08");
        make_kaiwawin(v41, 60, P(t));
        t->at<u8>(24) = 3;
      }
      else
      {
        g_plMode = 2;
        g_plStep = 0;
        t->child_done = 0;
        set_string_dic(0, 2, 11);
        v40 = name2id("common");
        make_kaiwawin(v40, 186, P(t));
        ++t->at<u8>(24);
      }
      return;
    case 0x217:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v3 = mem<u32>(a1 + 16);
        if ( v3 == 1 )
          goto LABEL_515;
        if ( v3 >= 100 )
          goto LABEL_524;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        if ( check_flag(1115) )
          goto LABEL_465;
        goto LABEL_512;
      }
      return;
    case 0x218:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v3 = mem<u32>(a1 + 16);
        if ( v3 == 1 )
        {
LABEL_515:
          mem<u8>(a1 + 25) = -1;
          g_plMode = 0;
          g_plStep = 0;
          mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
          return kill_task(P(a1));
        }
        else if ( v3 >= 100 )
        {
LABEL_524:
          mem<u32>(a1 + 16) = 0;
          v49 = v3 - 100;
          v50 = name2id("kaiwa08");
          return make_kaiwawin(v50, v49, P(t));
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        if ( check_flag(1116) )
        {
LABEL_465:
          mem<u32>(t->at<u32>(12) + 16) = 1;
          return kill_task(P(t));
        }
        else
        {
LABEL_512:
          g_plMode = 2;
          g_plStep = 0;
          t->child_done = 0;
          v48 = name2id("kaiwa08");
          make_kaiwawin(v48, 21, P(t));
          ++t->at<u8>(24);
        }
      }
      return;
    default:
      return;
  }
}
