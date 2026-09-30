// script06.o: stage 6 event scripts.
#include "game/field.h"
#include "game/gimmick.h"
#include "game/mdlware.h"
#include "game/memory.h"
#include "game/script.h"
#include "game/sound.h"
#include "game/subsystems.h"

// 80076A98 check_kills__Fi
s32 check_kills(s32 a1) {
    s32 result = 0;

  flag_on(a1);
  result = check_flag(953);
  if ( result == 1 )
  {
    result = check_flag(954);
    if ( result == 1 )
    {
      result = check_flag(955);
      if ( result == 1 )
        flag_on(969);
  return 0;
    }
  }
  return result;
}

// 80076AF4 set_turuhasi__Fi
void set_turuhasi(s32 a1) {
    s16 v1 = 0;

  v1 = a1;
  flag_off(1937);
  flag_off(1940);
  flag_off(1939);
  flag_off(1938);
  flag_off(1941);
  return flag_on(v1);
}

// 80076B4C set_turuhasi_string__Fv
void set_turuhasi_string() {
    s32 result = 0;

  if ( check_flag(1937) == 1 )
    return set_string_dic(0, 2, 23);
  if ( check_flag(1938) == 1 )
    return set_string_dic(0, 2, 24);
  if ( check_flag(1939) == 1 )
    return set_string_dic(0, 2, 25);
  if ( check_flag(1940) == 1 )
    return set_string_dic(0, 2, 26);
  result = check_flag(1941);
  if ( result == 1 )
    return set_string_dic(0, 2, 27);
  return;
}

// 80076C18 script06__FP7task_st
void script06(task_st* t) {
    s16 v1 = 0;
    s16 v2 = 0;
    s32 v3 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    u64 v7 = 0;
    u64 v8 = 0;
    u64 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s16 v12 = 0;
    u64 v13 = 0;
    s8 v14 = 0;
    u64 v15 = 0;
    s32 v16 = 0;
    u64 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    u64 v20 = 0;
    u64 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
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
    s32 v45 = 0;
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
    s32 v59 = 0;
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
    s16 v88 = 0;
    u64 v89 = 0;
    u64 v90 = 0;
    u64 v91 = 0;
    u64 v92 = 0;
    s32 v93 = 0;
    s32 v94 = 0;
    u64 v95 = 0;
    s32 v96 = 0;
    s32 v97 = 0;
    s32 v98 = 0;
    u64 v99 = 0;
    u64 v100 = 0;
    u64 v101 = 0;
    s16 v102 = 0;
    u64 v103 = 0;
    s32 v104 = 0;
    s32 v105 = 0;
    u64 v106 = 0;
    u64 v107 = 0;
    u64 v108 = 0;
    s32 v109 = 0;
    u64 v110 = 0;
    s32 v111 = 0;
    u64 v112 = 0;
    s32 v113 = 0;
    u64 v114 = 0;
    u64 v115 = 0;
    s16 v116 = 0;
    u64 v117 = 0;
    u64 v118 = 0;
    s16 v119 = 0;
    u64 v120 = 0;
    s32 i = 0;
    u32 a1 = reinterpret_cast<u32>(t);

  v3 = 0;
  v5 = mem<s16>(a1 + 40);
  switch ( mem<u16>(a1 + 40) )
  {
    case 0x196:
      if ( !mem<u8>(a1 + 24) )
        goto LABEL_548;
      return;
    case 0x197:
      v6 = (s8)mem<u8>(a1 + 24);
      if ( v6 == 2 )
      {
        a1 = mem<u32>(a1 + 32);
        t->at<u32>(32) = a1 + 1;
        if ( (s32)(a1 + 1) > 60 )
        {
          t->child_done = 0;
          v8 = name2id("kaiwa06");
          make_kaiwawin(v8, 61, t);
          t->at<u8>(25) = -118;
          v9 = name2id("f09");
          make_npc_face(0, v9, (s8*)&t->at<u8>(25), P(t->at<u32>(20) + 1), t);
          t->at<u8>(28) = 0;
          t->at<u32>(32) = 0;
          ++t->at<u8>(24);
        }
      }
      else if ( v6 >= 2 )
      {
        if ( v6 < 4 )
        {
          v10 = mem<u32>(a1 + 16);
          if ( v10 == 1 )
          {
            flag_on(1943);
            t->at<u8>(25) = -1;
            g_plMode = 0;
            g_plStep = 0;
            mem<u32>(t->at<u32>(12) + 16) = 1;
            return kill_task(t);
          }
          else if ( v10 >= 100 )
          {
            if ( (mem<u8>(a1 + 28) & 1 ^ ((u32)(s8)mem<u8>(a1 + 28) >> 31)) == (u32)(s8)mem<u8>(a1 + 28) >> 31 )
              mem<u8>(a1 + 25) = 3;
            else
              mem<u8>(a1 + 25) = -118;
            if ( mem<u8>(a1 + 28) == 4 )
              mem<u8>(a1 + 25) = -1;
            ++mem<u8>(a1 + 28);
            v11 = mem<u32>(a1 + 16) - 100;
            mem<u32>(a1 + 16) = 0;
            v12 = v11;
            v13 = name2id("kaiwa06");
            return make_kaiwawin(v13, v12, t);
          }
        }
      }
      else if ( mem<u8>(a1 + 24) )
      {
        if ( v6 >= 0 )
        {
          a1 = mem<u32>(a1 + 16);
          if ( a1 == (u32)1 )
          {
            Se_On(0, 332, 0);
            t->at<u32>(32) = 0;
            ++t->at<u8>(24);
          }
          else if ( (s32)a1 >= 100 )
          {
            goto LABEL_596;
          }
        }
      }
      else if ( check_flag(952) )
      {
        if ( check_flag(972) )
          goto LABEL_508;
        flag_on(972);
        t->child_done = 0;
        v7 = name2id("kaiwa06");
        make_kaiwawin(v7, 72, t);
        g_plMode = 2;
        g_plStep = 0;
        ++t->at<u8>(24);
      }
      else
      {
        flag_on(952);
        mem<u32>(t->at<u32>(12) + 16) = 1;
        return kill_task(t);
      }
      return;
    case 0x198:
      switch ( mem<u8>(a1 + 24) )
      {
        case 0u:
          v14 = mem<u8>(a1 + 25);
          if ( v14 == 1 )
          {
            a1 = (u32)gc<u8>(0x803E0000);
            if ( g_plMode == 2 )
            {
              g_plMode = 5;
              g_plStep = 0;
              g_plTargetYaw = g_eyeYaw + 0x8000;
              t->at<u8>(25) = v14 + 1;
              return;
            }
          }
          else if ( v14 >= 1 )
          {
            if ( v14 < 3 )
            {
              a1 = (u32)gc<u8>(0x803E0000);
              if ( g_plMode == 2 )
              {
                t->child_done = 0;
                v15 = name2id("kaiwa06");
                make_kaiwawin(v15, 54, t);
                t->at<u8>(25) = 0;
                t->at<u8>(24) = 1;
                return;
              }
            }
          }
          else if ( v14 >= 0 )
          {
            if ( g_area == 1 )
              g_plTargetX = 25000.0f;
            else
              g_plTargetX = 16000.0f;
            goto LABEL_41;
          }
          return;
        case 1u:
          a1 = mem<u32>(a1 + 16);
          if ( a1 == (u32)2 )
          {
            t->at<u8>(25) = 1;
            t->at<u8>(24) = 7;
            return;
          }
          else if ( a1 == (u32)3 )
          {
            t->at<u8>(25) = 2;
            t->at<u8>(24) = 7;
            return;
          }
          else if ( a1 == (u32)4 )
          {
            t->at<u8>(25) = 3;
            t->at<u8>(24) = 7;
            return;
          }
          else if ( a1 == (u32)5 )
          {
            t->at<u8>(25) = 4;
            t->at<u8>(24) = 7;
            return;
          }
          else if ( a1 == (u32)6 )
          {
            t->at<u8>(25) = 0;
            t->at<u8>(24) = 15;
            return;
          }
          else if ( (s32)a1 >= 100 )
          {
            goto LABEL_596;
          }
          return;
        case 7u:
          if ( g_area == 1 && mem<u8>(a1 + 25) == 1
            || g_area == 2 && mem<u8>(a1 + 25) == 2
            || g_area == 7 && mem<u8>(a1 + 25) == 3
            || g_area == 11 && mem<u8>(a1 + 25) == 4 )
          {
            mem<u8>(a1 + 24) = 15;
            mem<u8>(a1 + 25) = 0;
            return;
          }
          last_door_flg_on();
          v16 = (s8)t->at<u8>(25);
          if ( v16 == 3 )
          {
            if ( check_flag(971) != 1 )
            {
              t->at<u8>(24) = 15;
              t->at<u8>(25) = 0;
              return;
            }
            g_gameMode2 = 395092;
          }
          else if ( v16 >= 3 )
          {
            if ( v16 < 5 )
            {
              if ( check_flag(974) != 1 )
              {
                t->at<u8>(24) = 15;
                t->at<u8>(25) = 0;
                return;
              }
              g_gameMode2 = 396097;
            }
          }
          else if ( v16 == 1 )
          {
            g_gameMode2 = 393539;
          }
          else if ( v16 >= 1 )
          {
            g_gameMode2 = 393801;
          }
          mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
          a1 = (u32)(t->at<u8>(24) + 1);
          t->at<u8>(24) = (u8)a1;
          t->at<u8>(25) = 0;
          break;
        case 0xFu:
          if ( mem<u8>(a1 + 25) == 1 )
          {
            if ( g_plMode == 2 )
            {
              g_plMode = 0;
              g_plStep = 0;
              g_plCollide = 1;
              g_plBlend = 17;
              mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
              return kill_task(P(a1));
            }
          }
          else if ( !mem<u8>(a1 + 25) )
          {
            if ( g_area == 1 )
              g_plTargetX = 23000.0f;
            else
              g_plTargetX = 14000.0f;
LABEL_41:
            g_plTargetZ = 0.0f;
            g_plCollide = 0;
            g_plMode = 3;
            g_plStep = 0;
            g_eyeFlags = 1;
            g_eyeTurnFrom = get_atan2((f32)(g_plX - g_eyeX), (f32)(g_plZ - g_eyeZ));
            g_eyeTurnTo = g_plYaw;
            g_eyeFrames = 0;
            t->at<u32>(32) = 0;
            ++t->at<u8>(25);
          }
          return;
        default:
          return;
      }
      return;
    case 0x199:
      if ( !mem<u8>(a1 + 24) )
      {
        a1 = (u32)check_flag(964);
        if ( !a1 )
        {
          a1 = (u32)gc<u8>(0x803E0000);
          if ( !g_plMode )
          {
            flag_on(964);
            g_gameMode = 4;
            g_gameMode2 = 49;
            mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
            t->child_done = 0;
            return kill_task(t);
          }
        }
      }
      return;
    case 0x19A:
      if ( !mem<u8>(a1 + 24) )
        goto LABEL_548;
      return;
    case 0x19B:
      if ( !mem<u8>(a1 + 24) )
        goto LABEL_548;
      return;
    case 0x19C:
      if ( !mem<u8>(a1 + 24) )
      {
        if ( !check_flag(965) )
          flag_on(965);
        goto LABEL_508;
      }
      return;
    case 0x19D:
      if ( !mem<u8>(a1 + 24) )
      {
        if ( !check_flag(966) )
          flag_on(966);
        goto LABEL_508;
      }
      return;
    case 0x19E:
      if ( !mem<u8>(a1 + 24) )
      {
        if ( !check_flag(967) )
          flag_on(967);
        mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
        return kill_task(t);
      }
      return;
    case 0x19F:
      if ( !mem<u8>(a1 + 24) )
      {
        last_door_flg_on();
        if ( check_flag(968) || !check_flag(969) )
        {
          g_gameMode = 7;
          g_gameMode2 = 396616;
        }
        else
        {
          minimap_flag_on2(13, 0);
          flag_on(968);
          g_gameMode = 4;
          g_gameMode2 = 53;
        }
        goto LABEL_508;
      }
      return;
    case 0x1A0:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        v18 = mem<u32>(a1 + 16);
        if ( v18 == 1 )
          goto LABEL_669;
        if ( v18 >= 100 )
          goto LABEL_671;
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        if ( check_flag(970) )
          goto LABEL_508;
        g_plMode = 2;
        g_plStep = 0;
        flag_on(970);
        set_string_dic(0, 0, 1);
        v17 = name2id("common");
        make_kaiwawin(v17, 102, t);
        ++t->at<u8>(24);
      }
      return;
    case 0x1A1:
      v19 = (s8)mem<u8>(a1 + 24);
      if ( v19 == 1 )
      {
        v22 = mem<u32>(a1 + 16);
        if ( v22 == 1 )
          goto LABEL_548;
        if ( v22 >= 100 )
          goto LABEL_504;
      }
      else if ( v19 >= 1 )
      {
        if ( v19 < 3 )
        {
          v22 = mem<u32>(a1 + 16);
          if ( v22 == 1 )
          {
            mem<u32>(mem<u32>(a1 + 12) + 16) = 2;
            return kill_task(P(a1));
          }
          else if ( v22 >= 100 )
          {
            goto LABEL_504;
          }
        }
      }
      else if ( v19 >= 0 )
      {
        mem<u32>(a1 + 16) = 0;
        if ( check_flag(971) )
        {
          v21 = name2id("kaiwa06");
          make_kaiwawin(v21, 77, t);
          t->at<u8>(24) = 2;
        }
        else
        {
          v20 = name2id("kaiwa06");
          make_kaiwawin(v20, 76, t);
          t->at<u8>(24) = 1;
        }
      }
      return;
    case 0x1A3:
      v23 = (s8)mem<u8>(a1 + 24);
      if ( v23 == 1 )
      {
        v22 = mem<u32>(a1 + 16);
        if ( v22 == 1 )
          goto LABEL_548;
        if ( v22 >= 100 )
          goto LABEL_504;
      }
      else if ( v23 >= 1 )
      {
        if ( v23 < 3 )
        {
          a1 = mem<u32>(a1 + 16);
          if ( a1 == (u32)1 )
          {
            item_add(131138);
            mem<u32>(t->at<u32>(12) + 16) = 1;
            return kill_task(t);
          }
          else if ( (s32)a1 >= 100 )
          {
            goto LABEL_596;
          }
        }
      }
      else if ( v23 >= 0 )
      {
        mem<u32>(a1 + 16) = 0;
        if ( check_flag(973) )
        {
          if ( check_flag(980) == 1 )
          {
            v25 = name2id("kaiwa06");
            make_kaiwawin(v25, 40, t);
            ++t->at<u8>(24);
          }
          else if ( check_flag(1936) )
          {
            if ( check_flag(1936) == 1 && !check_flag(974) && check_flag(1942) == 1 )
            {
              flag_on(974);
              flag_on(980);
              v27 = name2id("kaiwa06");
              make_kaiwawin(v27, 38, t);
              t->at<u8>(24) = 2;
            }
            else if ( check_flag(1942) == 1 )
            {
              flag_on(980);
              v28 = name2id("kaiwa06");
              make_kaiwawin(v28, 39, t);
              t->at<u8>(24) = 2;
            }
            else if ( check_flag(959) == 1 )
            {
              v29 = name2id("kaiwa06");
              make_kaiwawin(v29, 37, t);
              ++t->at<u8>(24);
            }
            else
            {
              a1 = (u32)check_flag(1936);
              if ( a1 == (u32)1 )
              {
                flag_on(974);
                flag_on(959);
                v30 = name2id("kaiwa06");
                make_kaiwawin(v30, 36, t);
                ++t->at<u8>(24);
              }
            }
          }
          else
          {
            v26 = name2id("kaiwa06");
            make_kaiwawin(v26, 35, t);
            ++t->at<u8>(24);
          }
        }
        else
        {
          flag_on(973);
          flag_on(1937);
          v24 = name2id("kaiwa06");
          make_kaiwawin(v24, 34, t);
          ++t->at<u8>(24);
        }
      }
      return;
    case 0x1A4:
      v31 = (s8)mem<u8>(a1 + 24);
      if ( v31 == 2 )
      {
        v22 = mem<u32>(a1 + 16);
        if ( v22 == 1 )
          goto LABEL_548;
        if ( v22 >= 100 )
          goto LABEL_504;
        if ( v22 == 2 )
        {
          g_plMode = 2;
          g_plStep = 0;
          if ( check_flag(983) == 1 )
          {
            v3 = 1939;
          }
          else if ( check_flag(982) == 1 )
          {
            v3 = 1940;
          }
          else if ( check_flag(984) == 1 )
          {
            v3 = 1938;
          }
          else if ( check_flag(985) == 1 )
          {
            v3 = 1941;
          }
          flag_off(982);
          flag_off(983);
          flag_off(984);
          flag_off(985);
          if ( check_flag(1937) == 1 )
          {
            set_turuhasi(v3);
            flag_on(981);
            flag_on(1936);
            if ( check_flag(981) == 1
              && check_flag(986) == 1
              && check_flag(991) == 1
              && check_flag(996) == 1 )
            {
              flag_on(1942);
            }
          }
          else
          {
            if ( check_flag(1940) == 1 )
            {
              flag_on(982);
            }
            else if ( check_flag(1939) == 1 )
            {
              flag_on(983);
            }
            else if ( check_flag(1938) == 1 )
            {
              flag_on(984);
            }
            else if ( check_flag(1941) == 1 )
            {
              flag_on(985);
            }
            set_turuhasi(v3);
          }
          if ( check_flag(981) == 1 )
          {
            v40 = name2id("kaiwa06");
            make_kaiwawin(v40, 6, t);
          }
          else if ( check_flag(984) == 1 )
          {
            v41 = name2id("kaiwa06");
            make_kaiwawin(v41, 7, t);
          }
          else if ( check_flag(982) == 1 )
          {
            v42 = name2id("kaiwa06");
            make_kaiwawin(v42, 9, t);
          }
          else if ( check_flag(983) == 1 )
          {
            v43 = name2id("kaiwa06");
            make_kaiwawin(v43, 8, t);
          }
          else if ( check_flag(985) == 1 )
          {
            v44 = name2id("kaiwa06");
            make_kaiwawin(v44, 10, t);
          }
          ++t->at<u8>(24);
        }
        else if ( v22 == 3 )
        {
          goto LABEL_548;
        }
      }
      else if ( v31 >= 2 )
      {
        if ( v31 == 4 )
        {
          v22 = mem<u32>(a1 + 16);
          if ( v22 == 1 )
            goto LABEL_548;
          if ( v22 >= 100 )
            goto LABEL_504;
        }
        else if ( v31 < 4 )
        {
          a1 = mem<u32>(a1 + 16);
          if ( a1 == (u32)1 )
          {
            if ( check_flag(1942) != 1 )
              goto LABEL_508;
            goto LABEL_498;
          }
          if ( (s32)a1 >= 100 )
            goto LABEL_596;
        }
      }
      else if ( mem<u8>(a1 + 24) )
      {
        if ( v31 >= 0 )
        {
          a1 = mem<u32>(a1 + 16);
          if ( a1 == (u32)1 )
          {
            v39 = name2id("kaiwa06");
            make_kaiwawin(v39, 41, t);
            set_turuhasi_string();
            if ( check_flag(984) == 1 )
            {
              set_string_dic(1, 2, 24);
            }
            else if ( check_flag(983) == 1 )
            {
              set_string_dic(1, 2, 25);
            }
            else if ( check_flag(982) == 1 )
            {
              set_string_dic(1, 2, 26);
            }
            else if ( check_flag(985) == 1 )
            {
              set_string_dic(1, 2, 27);
            }
            t->child_done = 0;
            ++t->at<u8>(24);
          }
          else if ( (s32)a1 >= 100 )
          {
            goto LABEL_596;
          }
        }
      }
      else
      {
        mem<u32>(a1 + 16) = 0;
        if ( check_flag(973) )
        {
          if ( check_flag(1942) == 1 )
            goto LABEL_431;
          if ( check_flag(981) == 1 )
          {
            v33 = name2id("kaiwa06");
            make_kaiwawin(v33, 11, t);
            t->at<u8>(24) = 4;
          }
          else
          {
            a1 = (u32)check_flag(981);
            if ( !a1 )
            {
              ++t->at<u8>(24);
              if ( check_flag(984) == 1 )
              {
                v34 = name2id("kaiwa06");
                return make_kaiwawin(v34, 7, t);
              }
              else if ( check_flag(983) == 1 )
              {
                v35 = name2id("kaiwa06");
                return make_kaiwawin(v35, 8, t);
              }
              else if ( check_flag(982) == 1 )
              {
                v36 = name2id("kaiwa06");
                return make_kaiwawin(v36, 9, t);
              }
              else if ( check_flag(985) == 1 )
              {
                v37 = name2id("kaiwa06");
                return make_kaiwawin(v37, 10, t);
              }
              else
              {
                flag_on(984);
                v38 = name2id("kaiwa06");
                return make_kaiwawin(v38, 7, t);
              }
            }
          }
        }
        else
        {
          v32 = name2id("kaiwa06");
          make_kaiwawin(v32, 5, t);
          t->at<u8>(24) = 4;
        }
      }
      return;
    case 0x1A5:
      v45 = (s8)mem<u8>(a1 + 24);
      if ( v45 == 2 )
      {
        v22 = mem<u32>(a1 + 16);
        if ( v22 == 1 )
          goto LABEL_548;
        if ( v22 >= 100 )
          goto LABEL_504;
        if ( v22 == 2 )
        {
          g_plMode = 2;
          g_plStep = 0;
          if ( check_flag(989) == 1 )
          {
            v3 = 1939;
          }
          else if ( check_flag(988) == 1 )
          {
            v3 = 1940;
          }
          else if ( check_flag(987) == 1 )
          {
            v3 = 1937;
          }
          else if ( check_flag(990) == 1 )
          {
            v3 = 1941;
          }
          flag_off(988);
          flag_off(989);
          flag_off(987);
          flag_off(990);
          if ( check_flag(1938) == 1 )
          {
            set_turuhasi(v3);
            flag_on(986);
            if ( check_flag(981) == 1
              && check_flag(986) == 1
              && check_flag(991) == 1
              && check_flag(996) == 1 )
            {
              flag_on(1942);
            }
          }
          else
          {
            if ( check_flag(1940) == 1 )
            {
              flag_on(988);
            }
            else if ( check_flag(1939) == 1 )
            {
              flag_on(989);
            }
            else if ( check_flag(1937) == 1 )
            {
              flag_on(987);
            }
            else if ( check_flag(1941) == 1 )
            {
              flag_on(990);
            }
            set_turuhasi(v3);
          }
          if ( check_flag(986) == 1 )
          {
            v54 = name2id("kaiwa06");
            make_kaiwawin(v54, 14, t);
          }
          else if ( check_flag(989) == 1 )
          {
            v55 = name2id("kaiwa06");
            make_kaiwawin(v55, 15, t);
          }
          else if ( check_flag(988) == 1 )
          {
            v56 = name2id("kaiwa06");
            make_kaiwawin(v56, 16, t);
          }
          else if ( check_flag(987) == 1 )
          {
            v57 = name2id("kaiwa06");
            make_kaiwawin(v57, 13, t);
          }
          else if ( check_flag(990) == 1 )
          {
            v58 = name2id("kaiwa06");
            make_kaiwawin(v58, 17, t);
          }
          ++t->at<u8>(24);
        }
        else if ( v22 == 3 )
        {
          goto LABEL_548;
        }
      }
      else if ( v45 >= 2 )
      {
        if ( v45 == 4 )
        {
          v22 = mem<u32>(a1 + 16);
          if ( v22 == 1 )
            goto LABEL_548;
          if ( v22 >= 100 )
            goto LABEL_504;
        }
        else if ( v45 < 4 )
        {
          a1 = mem<u32>(a1 + 16);
          if ( a1 == (u32)1 )
          {
            if ( check_flag(1942) == 1 )
              goto LABEL_498;
            goto LABEL_508;
          }
          if ( (s32)a1 >= 100 )
            goto LABEL_596;
        }
      }
      else if ( mem<u8>(a1 + 24) )
      {
        if ( v45 >= 0 )
        {
          a1 = mem<u32>(a1 + 16);
          if ( a1 == (u32)1 )
          {
            v53 = name2id("kaiwa06");
            make_kaiwawin(v53, 41, t);
            set_turuhasi_string();
            if ( check_flag(987) == 1 )
            {
              set_string_dic(1, 2, 23);
            }
            else if ( check_flag(989) == 1 )
            {
              set_string_dic(1, 2, 25);
            }
            else if ( check_flag(988) == 1 )
            {
              set_string_dic(1, 2, 26);
            }
            else if ( check_flag(990) == 1 )
            {
              set_string_dic(1, 2, 27);
            }
            t->child_done = 0;
            ++t->at<u8>(24);
          }
          else if ( (s32)a1 >= 100 )
          {
            goto LABEL_596;
          }
        }
      }
      else
      {
        mem<u32>(a1 + 16) = 0;
        if ( check_flag(973) )
        {
          if ( check_flag(1942) == 1 )
            goto LABEL_431;
          if ( check_flag(986) == 1 )
          {
            v47 = name2id("kaiwa06");
            make_kaiwawin(v47, 18, t);
            t->at<u8>(24) = 4;
          }
          else
          {
            a1 = (u32)check_flag(986);
            if ( !a1 )
            {
              ++t->at<u8>(24);
              if ( check_flag(987) == 1 )
              {
                v48 = name2id("kaiwa06");
                return make_kaiwawin(v48, 13, t);
              }
              else if ( check_flag(989) == 1 )
              {
                v49 = name2id("kaiwa06");
                return make_kaiwawin(v49, 15, t);
              }
              else if ( check_flag(988) == 1 )
              {
                v50 = name2id("kaiwa06");
                return make_kaiwawin(v50, 16, t);
              }
              else if ( check_flag(990) == 1 )
              {
                v51 = name2id("kaiwa06");
                return make_kaiwawin(v51, 17, t);
              }
              else
              {
                flag_on(989);
                v52 = name2id("kaiwa06");
                return make_kaiwawin(v52, 15, t);
              }
            }
          }
        }
        else
        {
          v46 = name2id("kaiwa06");
          make_kaiwawin(v46, 12, t);
          t->at<u8>(24) = 4;
        }
      }
      return;
    case 0x1A6:
      v59 = (s8)mem<u8>(a1 + 24);
      if ( v59 == 2 )
      {
        v22 = mem<u32>(a1 + 16);
        if ( v22 == 1 )
          goto LABEL_548;
        if ( v22 >= 100 )
          goto LABEL_504;
        if ( v22 == 2 )
        {
          g_plMode = 2;
          g_plStep = 0;
          if ( check_flag(994) == 1 )
          {
            v3 = 1938;
          }
          else if ( check_flag(993) == 1 )
          {
            v3 = 1939;
          }
          else if ( check_flag(992) == 1 )
          {
            v3 = 1937;
          }
          else if ( check_flag(995) == 1 )
          {
            v3 = 1941;
          }
          flag_off(994);
          flag_off(993);
          flag_off(992);
          flag_off(995);
          if ( check_flag(1940) == 1 )
          {
            set_turuhasi(v3);
            flag_on(991);
            if ( check_flag(981) == 1
              && check_flag(986) == 1
              && check_flag(991) == 1
              && check_flag(996) == 1 )
            {
              flag_on(1942);
            }
          }
          else
          {
            if ( check_flag(1937) == 1 )
            {
              flag_on(992);
            }
            else if ( check_flag(1939) == 1 )
            {
              flag_on(993);
            }
            else if ( check_flag(1938) == 1 )
            {
              flag_on(994);
            }
            else if ( check_flag(1941) == 1 )
            {
              flag_on(995);
            }
            set_turuhasi(v3);
          }
          if ( check_flag(991) == 1 )
          {
            v67 = name2id("kaiwa06");
            make_kaiwawin(v67, 23, t);
          }
          else if ( check_flag(994) == 1 )
          {
            v68 = name2id("kaiwa06");
            make_kaiwawin(v68, 21, t);
          }
          else if ( check_flag(993) == 1 )
          {
            v69 = name2id("kaiwa06");
            make_kaiwawin(v69, 22, t);
          }
          else if ( check_flag(992) == 1 )
          {
            v70 = name2id("kaiwa06");
            make_kaiwawin(v70, 20, t);
          }
          else if ( check_flag(995) == 1 )
          {
            v71 = name2id("kaiwa06");
            make_kaiwawin(v71, 24, t);
          }
          ++t->at<u8>(24);
        }
        else if ( v22 == 3 )
        {
          goto LABEL_548;
        }
      }
      else if ( v59 >= 2 )
      {
        if ( v59 == 4 )
        {
          v22 = mem<u32>(a1 + 16);
          if ( v22 == 1 )
            goto LABEL_548;
          if ( v22 >= 100 )
            goto LABEL_504;
        }
        else if ( v59 < 4 )
        {
          a1 = mem<u32>(a1 + 16);
          if ( a1 == (u32)1 )
          {
            if ( check_flag(1942) == 1 )
              goto LABEL_498;
            goto LABEL_508;
          }
          if ( (s32)a1 >= 100 )
            goto LABEL_596;
        }
      }
      else if ( mem<u8>(a1 + 24) )
      {
        if ( v59 >= 0 )
        {
          a1 = mem<u32>(a1 + 16);
          if ( a1 == (u32)1 )
          {
            v66 = name2id("kaiwa06");
            make_kaiwawin(v66, 41, t);
            set_turuhasi_string();
            if ( check_flag(992) == 1 )
            {
              set_string_dic(1, 2, 23);
            }
            else if ( check_flag(993) == 1 )
            {
              set_string_dic(1, 2, 25);
            }
            else if ( check_flag(994) == 1 )
            {
              set_string_dic(1, 2, 24);
            }
            else if ( check_flag(995) == 1 )
            {
              set_string_dic(1, 2, 27);
            }
            t->child_done = 0;
            ++t->at<u8>(24);
          }
          else if ( (s32)a1 >= 100 )
          {
            goto LABEL_596;
          }
        }
      }
      else
      {
        mem<u32>(a1 + 16) = 0;
        if ( check_flag(973) )
        {
          if ( check_flag(1942) == 1 )
            goto LABEL_431;
          if ( check_flag(991) == 1 )
          {
            v61 = name2id("kaiwa06");
            make_kaiwawin(v61, 25, t);
            t->at<u8>(24) = 4;
          }
          else
          {
            a1 = (u32)check_flag(991);
            if ( !a1 )
            {
              ++t->at<u8>(24);
              if ( check_flag(992) == 1 )
              {
                v62 = name2id("kaiwa06");
                return make_kaiwawin(v62, 20, t);
              }
              else if ( check_flag(993) == 1 )
              {
                v63 = name2id("kaiwa06");
                return make_kaiwawin(v63, 22, t);
              }
              else if ( check_flag(994) == 1 )
              {
                v64 = name2id("kaiwa06");
                return make_kaiwawin(v64, 21, t);
              }
              else
              {
                if ( check_flag(995) != 1 )
                  flag_on(995);
                v65 = name2id("kaiwa06");
                return make_kaiwawin(v65, 24, t);
              }
            }
          }
        }
        else
        {
          v60 = name2id("kaiwa06");
          make_kaiwawin(v60, 19, t);
          t->at<u8>(24) = 4;
        }
      }
      return;
    case 0x1A7:
      v72 = (s8)mem<u8>(a1 + 24);
      if ( v72 == 2 )
      {
        v22 = mem<u32>(a1 + 16);
        if ( v22 == 1 )
          goto LABEL_548;
        if ( v22 < 100 )
        {
          if ( v22 == 2 )
          {
            g_plMode = 2;
            g_plStep = 0;
            if ( check_flag(999) == 1 )
            {
              v3 = 1938;
            }
            else if ( check_flag(998) == 1 )
            {
              v3 = 1940;
            }
            else if ( check_flag(997) == 1 )
            {
              v3 = 1937;
            }
            else if ( check_flag(1000) == 1 )
            {
              v3 = 1941;
            }
            flag_off(999);
            flag_off(998);
            flag_off(997);
            flag_off(1000);
            if ( check_flag(1939) == 1 )
            {
              set_turuhasi(v3);
              flag_on(996);
              if ( check_flag(981) == 1
                && check_flag(986) == 1
                && check_flag(991) == 1
                && check_flag(996) == 1 )
              {
                flag_on(1942);
              }
            }
            else
            {
              if ( check_flag(1940) == 1 )
              {
                flag_on(998);
              }
              else if ( check_flag(1937) == 1 )
              {
                flag_on(997);
              }
              else if ( check_flag(1938) == 1 )
              {
                flag_on(999);
              }
              else if ( check_flag(1941) == 1 )
              {
                flag_on(1000);
              }
              set_turuhasi(v3);
            }
            if ( check_flag(996) == 1 )
            {
              v82 = name2id("kaiwa06");
              make_kaiwawin(v82, 29, t);
            }
            else if ( check_flag(999) == 1 )
            {
              v83 = name2id("kaiwa06");
              make_kaiwawin(v83, 28, t);
            }
            else if ( check_flag(998) == 1 )
            {
              v84 = name2id("kaiwa06");
              make_kaiwawin(v84, 30, t);
            }
            else if ( check_flag(997) == 1 )
            {
              v85 = name2id("kaiwa06");
              make_kaiwawin(v85, 27, t);
            }
            else if ( check_flag(1000) == 1 )
            {
              v86 = name2id("kaiwa06");
              make_kaiwawin(v86, 31, t);
            }
            ++t->at<u8>(24);
          }
          else if ( v22 == 3 )
          {
            goto LABEL_548;
          }
          return;
        }
        goto LABEL_504;
      }
      if ( v72 < 2 )
      {
        if ( mem<u8>(a1 + 24) )
        {
          if ( v72 >= 0 )
          {
            a1 = mem<u32>(a1 + 16);
            if ( a1 == (u32)1 )
            {
              v81 = name2id("kaiwa06");
              make_kaiwawin(v81, 41, t);
              set_turuhasi_string();
              if ( check_flag(997) == 1 )
              {
                set_string_dic(1, 2, 23);
              }
              else if ( check_flag(998) == 1 )
              {
                set_string_dic(1, 2, 26);
              }
              else if ( check_flag(999) == 1 )
              {
                set_string_dic(1, 2, 24);
              }
              else if ( check_flag(1000) == 1 )
              {
                set_string_dic(1, 2, 27);
              }
              t->child_done = 0;
              ++t->at<u8>(24);
            }
            else if ( (s32)a1 >= 100 )
            {
              goto LABEL_596;
            }
          }
        }
        else
        {
          mem<u32>(a1 + 16) = 0;
          if ( check_flag(973) )
          {
            if ( check_flag(1942) == 1 )
            {
LABEL_431:
              v74 = name2id("kaiwa06");
              make_kaiwawin(v74, 33, t);
              t->at<u8>(24) = 4;
            }
            else if ( check_flag(996) == 1 )
            {
              v75 = name2id("kaiwa06");
              make_kaiwawin(v75, 32, t);
              t->at<u8>(24) = 4;
            }
            else
            {
              a1 = (u32)check_flag(996);
              if ( !a1 )
              {
                ++t->at<u8>(24);
                if ( check_flag(997) == 1 )
                {
                  v76 = name2id("kaiwa06");
                  return make_kaiwawin(v76, 27, t);
                }
                else if ( check_flag(998) == 1 )
                {
                  v77 = name2id("kaiwa06");
                  return make_kaiwawin(v77, 30, t);
                }
                else if ( check_flag(999) == 1 )
                {
                  v78 = name2id("kaiwa06");
                  return make_kaiwawin(v78, 28, t);
                }
                else if ( check_flag(1000) == 1 )
                {
                  v79 = name2id("kaiwa06");
                  return make_kaiwawin(v79, 31, t);
                }
                else
                {
                  flag_on(998);
                  v80 = name2id("kaiwa06");
                  return make_kaiwawin(v80, 30, t);
                }
              }
            }
          }
          else
          {
            v73 = name2id("kaiwa06");
            make_kaiwawin(v73, 26, t);
            t->at<u8>(24) = 4;
          }
        }
        return;
      }
      if ( v72 != 4 )
      {
        if ( v72 < 4 )
        {
          a1 = mem<u32>(a1 + 16);
          if ( a1 == (u32)1 )
          {
            if ( check_flag(1942) != 1 )
              goto LABEL_508;
LABEL_498:
            t->child_done = 0;
            v87 = name2id("kaiwa06");
            make_kaiwawin(v87, 43, t);
            ++t->at<u8>(24);
          }
          else if ( (s32)a1 >= 100 )
          {
            goto LABEL_596;
          }
        }
        return;
      }
      v22 = mem<u32>(a1 + 16);
      if ( v22 == 1 )
        goto LABEL_548;
      if ( v22 >= 100 )
      {
LABEL_504:
        mem<u32>(a1 + 16) = 0;
        v88 = v22 - 100;
        v89 = name2id("kaiwa06");
        return make_kaiwawin(v89, v88, t);
      }
      return;
    case 0x1A8:
      if ( !mem<u8>(a1 + 24) )
      {
        if ( !check_flag(965) )
        {
          flag_on(965);
          g_gameMode = 4;
          g_gameMode2 = 50;
          mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
        }
        goto LABEL_508;
      }
      return;
    case 0x1AA:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        a1 = mem<u32>(a1 + 16);
        if ( a1 == (u32)1 )
        {
          mem<u32>(t->at<u32>(12) + 16) = 1;
          g_gameMode = 8;
          g_gameMode2 = 268435531;
          check_kills(953);
          mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
          return kill_task(t);
        }
        else if ( (s32)a1 >= 100 )
        {
          goto LABEL_596;
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        if ( !check_flag(953) )
        {
          g_plMode = 2;
          g_plStep = 0;
          v90 = name2id("kaiwa06");
          make_kaiwawin(v90, 0, t);
        }
        ++t->at<u8>(24);
      }
      return;
    case 0x1AB:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        a1 = mem<u32>(a1 + 16);
        if ( a1 == (u32)1 )
        {
          mem<u32>(t->at<u32>(12) + 16) = 1;
          g_gameMode = 8;
          g_gameMode2 = 268435532;
          check_kills(954);
          mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
          return kill_task(t);
        }
        else if ( (s32)a1 >= 100 )
        {
          goto LABEL_596;
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        if ( !check_flag(954) )
        {
          g_plMode = 2;
          g_plStep = 0;
          v91 = name2id("kaiwa06");
          make_kaiwawin(v91, 1, t);
        }
        ++t->at<u8>(24);
      }
      return;
    case 0x1AC:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        a1 = mem<u32>(a1 + 16);
        if ( a1 == (u32)1 )
        {
          mem<u32>(t->at<u32>(12) + 16) = 1;
          g_gameMode = 8;
          g_gameMode2 = 268435533;
          check_kills(955);
          mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
          return kill_task(t);
        }
        else if ( (s32)a1 >= 100 )
        {
          goto LABEL_596;
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        if ( !check_flag(955) )
        {
          g_plMode = 2;
          g_plStep = 0;
          v92 = name2id("kaiwa06");
          make_kaiwawin(v92, 2, t);
        }
        ++t->at<u8>(24);
      }
      return;
    case 0x1AD:
    case 0x1AE:
    case 0x1AF:
      switch ( v5 )
      {
        case 429:
          v2 = 976;
          v1 = 953;
          break;
        case 430:
          v2 = 977;
          v1 = 954;
          break;
        case 431:
          v2 = 978;
          v1 = 955;
          break;
      }
      v93 = (s8)mem<u8>(a1 + 24);
      if ( v93 == 2 )
      {
        eventeye_on(
          0,
          -3000.0f,
          -3000.0f,
          -23000.0f,
          0.0f,
          -4000.0f,
          -27000.0f,
          54);
        a1 = (u32)check_fade();
        if ( !a1 )
        {
          set_fade_in();
          g_plMode = 0;
          g_plStep = 0;
          ++t->at<u8>(24);
        }
      }
      else if ( v93 >= 2 )
      {
        if ( v93 < 4 )
        {
LABEL_548:
          mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
          return kill_task(P(a1));
        }
      }
      else if ( mem<u8>(a1 + 24) )
      {
        if ( v93 >= 0 )
        {
          eventeye_on(
            0,
            -3000.0f,
            -3000.0f,
            -23000.0f,
            0.0f,
            -4000.0f,
            -27000.0f,
            54);
          if ( t->at<u32>(32) == 60 )
          {
            v94 = t->at<s16>(40);
            switch ( v94 )
            {
              case 429:
                flag_on(956);
                break;
              case 430:
                flag_on(957);
                break;
              case 431:
                flag_on(958);
                break;
            }
          }
          if ( t->at<u32>(32) == 120 && check_flag(969) )
            Se_On(0, 50, 0);
          a1 = t->at<u32>(32);
          t->at<u32>(32) = a1 + 1;
          if ( (s32)(a1 + 1) > 210 )
          {
            set_fade_out();
            a1 = (u32)(t->at<u8>(24) + 1);
            t->at<u8>(24) = (u8)a1;
            t->at<u32>(32) = 0;
          }
        }
      }
      else
      {
        a1 = (u32)check_flag(v1);
        if ( a1 )
        {
          a1 = (u32)check_flag(v1);
          if ( a1 )
          {
            a1 = (u32)check_flag(v2);
            if ( !a1 )
            {
              g_plMode = 2;
              g_plStep = 0;
              flag_on(v2);
              eventeye_on(
                0,
                -3000.0f,
                -3000.0f,
                -23000.0f,
                0.0f,
                -4000.0f,
                -27000.0f,
                54);
              t->at<u32>(32) = 0;
              ++t->at<u8>(24);
            }
          }
        }
        else
        {
          t->at<u8>(24) = 3;
        }
      }
      return;
    case 0x1B0:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        a1 = mem<u32>(a1 + 16);
        if ( a1 == (u32)1 )
        {
          flag_on(952);
          mem<u32>(t->at<u32>(12) + 16) = 1;
          g_gameMode = 8;
          g_gameMode2 = 268435535;
          mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
          return kill_task(t);
        }
        else if ( (s32)a1 >= 100 )
        {
          goto LABEL_596;
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        g_plAnim = 8;
        g_plMode = 7;
        g_plStep = 0;
        mem<u32>(a1 + 16) = 0;
        v95 = name2id("kaiwa06");
        make_kaiwawin(v95, 71, t);
        ++t->at<u8>(24);
      }
      return;
    case 0x1B1:
      v96 = mem<u32>(a1 + 12);
      if ( !mem<u32>(v96 + 96) && mem<u8>(v96 + 24) == 3 )
      {
        v97 = (s8)mem<u8>(a1 + 24);
        if ( v97 == 1 )
        {
          a1 = mem<u32>(a1 + 16);
          if ( a1 )
          {
            if ( (s32)a1 < 100 )
            {
              v104 = t->at<u8>(28);
              if ( v104 )
              {
                if ( v104 == 1 )
                {
                  if ( a1 == (u32)5 )
                    mem<u32>(v96 + 92) = mem<u32>(v96 + 88);
                  else
                    mem<u32>(v96 + 92) = a1 - 2;
                }
                else if ( v104 == 17 )
                {
                  if ( a1 == (u32)6 )
                    mem<u32>(v96 + 92) = mem<u32>(v96 + 88);
                  else
                    mem<u32>(v96 + 92) = a1 - 2;
                }
              }
              else if ( a1 == (u32)4 )
              {
                mem<u32>(v96 + 92) = mem<u32>(v96 + 88);
              }
              else
              {
                mem<u32>(v96 + 92) = a1 - 2;
              }
              t->at<u32>(32) = 0;
              ++t->at<u8>(24);
            }
            else
            {
LABEL_596:
              t->child_done = 0;
              v102 = (u16)a1 - 100;
              v103 = name2id("kaiwa06");
              return make_kaiwawin(v103, v102, t);
            }
          }
        }
        else if ( v97 >= 1 )
        {
          if ( v97 < 3 )
          {
            a1 = mem<u32>(a1 + 32);
            t->at<u32>(32) = a1 + 1;
            if ( (s32)(a1 + 1) >= 30 )
            {
              t->at<u8>(24) = 0;
              mem<u32>(v96 + 100) = 0;
            }
          }
        }
        else if ( v97 >= 0 )
        {
          mem<u8>(a1 + 28) = 0;
          if ( check_flag(971) )
            t->at<u8>(28) |= 1u;
          if ( check_flag(974) )
            t->at<u8>(28) |= 0x10u;
          mem<u32>(v96 + 100) = 1;
          set_string_dic(1, 9, P(mem<u32>(v96 + 88) + 165));
          t->child_done = 0;
          v98 = t->at<u8>(28);
          if ( v98 )
          {
            if ( v98 == 1 )
            {
              v100 = name2id("kaiwa06");
              make_kaiwawin(v100, 56, t);
            }
            else if ( v98 == 17 )
            {
              v101 = name2id("kaiwa06");
              make_kaiwawin(v101, 58, t);
            }
          }
          else
          {
            v99 = name2id("kaiwa06");
            make_kaiwawin(v99, 54, t);
          }
          t->at<u8>(25) = 0;
          ++t->at<u8>(24);
        }
      }
      return;
    case 0x1B2:
      v105 = (s8)mem<u8>(a1 + 24);
      if ( v105 == 1 )
      {
        a1 = mem<u32>(a1 + 16);
        if ( a1 == (u32)1 )
        {
          g_plMode = 0;
          g_plStep = 0;
          flag_on(1228);
          set_metto(5);
          mem<u32>(t->at<u32>(12) + 16) = 1;
          return kill_task(t);
        }
        else if ( (s32)a1 >= 100 )
        {
          goto LABEL_678;
        }
      }
      else if ( v105 >= 1 )
      {
        if ( v105 < 3 )
        {
          v18 = mem<u32>(a1 + 16);
          if ( v18 == 1 )
            goto LABEL_669;
          if ( v18 >= 100 )
            goto LABEL_671;
        }
      }
      else if ( v105 >= 0 )
      {
        mem<u32>(a1 + 16) = 0;
        set_string_dic(0, 12, 245);
        set_string_dic(1, 2, 30);
        if ( check_flag(1934) )
        {
          flag_off(1934);
          v106 = name2id("common");
          make_kaiwawin(v106, 106, t);
          ++t->at<u8>(24);
        }
        else if ( check_flag(1935) )
        {
          flag_off(1935);
          v107 = name2id("common");
          make_kaiwawin(v107, 106, t);
          ++t->at<u8>(24);
        }
        else
        {
          if ( !check_flag(1944) )
            goto LABEL_662;
          flag_off(1944);
          v108 = name2id("common");
          make_kaiwawin(v108, 106, t);
          ++t->at<u8>(24);
        }
      }
      return;
    case 0x1B3:
      v109 = (s8)mem<u8>(a1 + 24);
      if ( v109 == 1 )
      {
        a1 = mem<u32>(a1 + 16);
        if ( a1 == (u32)1 )
        {
          t->at<u32>(32) = 0;
          Se_On(0, 50, 0);
          flag_on(1910);
          ++t->at<u8>(24);
        }
        else if ( (s32)a1 >= 100 )
        {
          goto LABEL_678;
        }
      }
      else if ( v109 >= 1 )
      {
        if ( v109 < 3 )
        {
          v111 = mem<u32>(a1 + 32);
          mem<u32>(a1 + 32) = v111 + 1;
          if ( v111 > 30 )
            goto LABEL_669;
        }
      }
      else if ( v109 >= 0 )
      {
        if ( !check_flag(1924) || check_flag(1910) )
        {
LABEL_508:
          mem<u32>(t->at<u32>(12) + 16) = 1;
          return kill_task(t);
        }
        else
        {
          g_plMode = 2;
          g_plStep = 0;
          t->child_done = 0;
          set_string_dic(0, 2, 10);
          v110 = name2id("common");
          make_kaiwawin(v110, 186, t);
          ++t->at<u8>(24);
        }
      }
      return;
    case 0x1B4:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        a1 = mem<u32>(a1 + 16);
        if ( a1 == (u32)1 )
        {
          g_plMode = 0;
          g_plStep = 0;
          flag_on(1235);
          set_metto(12);
          mem<u32>(t->at<u32>(12) + 16) = 1;
          return kill_task(t);
        }
        else if ( (s32)a1 >= 100 )
        {
          goto LABEL_678;
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        set_string_dic(0, 12, 252);
        v112 = name2id("common");
        make_kaiwawin(v112, 104, t);
        ++t->at<u8>(24);
      }
      return;
    case 0x1B5:
      v113 = (s8)mem<u8>(a1 + 24);
      if ( v113 == 1 )
      {
        a1 = mem<u32>(a1 + 16);
        if ( a1 == (u32)1 )
        {
          g_plMode = 0;
          g_plStep = 0;
          flag_on(1245);
          set_metto(22);
          mem<u32>(t->at<u32>(12) + 16) = 1;
          return kill_task(t);
        }
        else if ( (s32)a1 >= 100 )
        {
          goto LABEL_678;
        }
      }
      else if ( v113 >= 1 )
      {
        if ( v113 < 3 )
        {
          v18 = mem<u32>(a1 + 16);
          if ( v18 == 1 )
          {
LABEL_669:
            g_plMode = 0;
            g_plStep = 0;
            mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
            return kill_task(P(a1));
          }
          else if ( v18 >= 100 )
          {
LABEL_671:
            mem<u32>(a1 + 16) = 0;
            v116 = v18 - 100;
            v117 = name2id("common");
            return make_kaiwawin(v117, v116, t);
          }
        }
      }
      else if ( v113 >= 0 )
      {
        mem<u32>(a1 + 16) = 0;
        set_string_dic(0, 12, 262);
        set_string_dic(1, 2, 35);
        if ( check_flag(1949) )
        {
          flag_off(1949);
          v115 = name2id("common");
          make_kaiwawin(v115, 106, t);
          ++t->at<u8>(24);
        }
        else
        {
LABEL_662:
          v114 = name2id("common");
          make_kaiwawin(v114, 105, t);
          t->at<u8>(24) = 2;
        }
      }
      return;
    case 0x1B6:
      if ( mem<u8>(a1 + 24) == 1 )
      {
        a1 = mem<u32>(a1 + 16);
        if ( a1 == (u32)1 )
        {
          g_plMode = 0;
          g_plStep = 0;
          flag_on(1240);
          set_metto(17);
          mem<u32>(t->at<u32>(12) + 16) = 1;
          return kill_task(t);
        }
        else if ( (s32)a1 >= 100 )
        {
LABEL_678:
          t->child_done = 0;
          v119 = (u16)a1 - 100;
          v120 = name2id("common");
          return make_kaiwawin(v120, v119, t);
        }
      }
      else if ( !mem<u8>(a1 + 24) )
      {
        mem<u32>(a1 + 16) = 0;
        set_string_dic(0, 12, 257);
        v118 = name2id("common");
        make_kaiwawin(v118, 104, t);
        ++t->at<u8>(24);
      }
      return;
    case 0x1B7:
    case 0x1B8:
    case 0x1B9:
    case 0x1BA:
    case 0x1BB:
    case 0x1BC:
    case 0x1BD:
    case 0x1BE:
      if ( !mem<u8>(a1 + 24) )
      {
        last_door_flg_on();
        for ( i = 1363; i < 1377; ++i )
          flag_off(i);
        switch ( t->at<u16>(40) )
        {
          case 0x1B7:
            g_gameMode2 = 394057;
            break;
          case 0x1B8:
            g_gameMode2 = 394314;
            break;
          case 0x1B9:
            g_gameMode2 = 394571;
            break;
          case 0x1BA:
            g_gameMode2 = 394829;
            break;
          case 0x1BB:
            g_gameMode2 = 393797;
            break;
          case 0x1BC:
            g_gameMode2 = 393798;
            break;
          case 0x1BD:
            g_gameMode2 = 393799;
            break;
          case 0x1BE:
            g_gameMode2 = 393800;
            break;
          default:
            break;
        }
        g_gameMode = 7;
        mem<u32>(t->at<u32>(12) + 16) = 1;
        return kill_task(t);
      }
      return;
    default:
      return;
  }
}
