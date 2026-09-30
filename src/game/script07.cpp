// script07.o: stage event scripts.
#include "game/field.h"
#include "game/gimmick.h"
#include "game/mdlware.h"
#include "game/memory.h"
#include "game/script.h"
#include "game/sound.h"
#include "game/subsystems.h"

// 80085EE4 script07__FP7task_st
void script07(task_st* t) {
    s32 v1 = 0;
    s32 result = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    u64 v20 = 0;
    u64 v21 = 0;
    s32 v22 = 0;
    u64 v23 = 0;
    s32 v24 = 0;
    s16 v25 = 0;
    u64 v26 = 0;
    s32 v27 = 0;
    u64 v28 = 0;
    u64 v29 = 0;
    s32 v30 = 0;
    s32 v31 = 0;
    s8 v32 = 0;
    s32 v33 = 0;
    f64 v34 = 0;
    f64 v35 = 0;
    f64 v36 = 0;
    s32 v37 = 0;
    s8 v38 = 0;
    s32 v39 = 0;
    s32 v40 = 0;
    s32 v41 = 0;
    u64 v42 = 0;
    u64 v43 = 0;
    s32 v44 = 0;
    s32 v45 = 0;
    u64 v46 = 0;
    u64 v47 = 0;
    s32 v48 = 0;
    s16 v49 = 0;
    u64 v50 = 0;
    u64 v51 = 0;
    u64 v52 = 0;
    s32 v53 = 0;
    s32 v54 = 0;
    s32 v55 = 0;
    s32 v56 = 0;
    s32 v57 = 0;
    s32 v58 = 0;
    s32 v59 = 0;
    s32 v60 = 0;
    s32 v61 = 0;
    s32 v62 = 0;
    s32 v63 = 0;
    s32 v64 = 0;
    s32 v65 = 0;
    s32 v66 = 0;
    u64 v67 = 0;
    u64 v68 = 0;
    u64 v69 = 0;
    u64 v70 = 0;
    s32 v71 = 0;
    s32 v72 = 0;
    s16 v73 = 0;
    u64 v74 = 0;
    s32 v75 = 0;
    u64 v76 = 0;
    s32 v77 = 0;
    s32 v78 = 0;
    u64 v79 = 0;
    s32 v80 = 0;
    s32 v81 = 0;
    u64 v82 = 0;
    s32 v83 = 0;
    s32 v84 = 0;
    u64 v85 = 0;
    s32 v86 = 0;
    u64 v87 = 0;
    s32 v88 = 0;
    u64 v89 = 0;
    s32 v90 = 0;
    u64 v91 = 0;
    u64 v92 = 0;
    u64 v93 = 0;
    s32 v94 = 0;
    u64 v95 = 0;
    u64 v96 = 0;
    u64 v97 = 0;
    s16 v98 = 0;
    u64 v99 = 0;
    u64 v100 = 0;
    u64 v101 = 0;
    s32 v102 = 0;
    u64 v103 = 0;
    s32 v104 = 0;
    u64 v105 = 0;
    u64 v106 = 0;
    s32 v107 = 0;
    u64 v108 = 0;
    s32 v109 = 0;
    u64 v110 = 0;
    s32 v111 = 0;
    u64 v112 = 0;
    s32 v113 = 0;
    u64 v114 = 0;
    u64 v115 = 0;
    u64 v116 = 0;
    s16 v117 = 0;
    u64 v118 = 0;
    f64 v122 = 0;
    s64 v124 = 0;
    f64 v125 = 0;
    f64 v126 = 0;
    f64 v127 = 0;
  v18 = t->at<s16>(40);
  switch ( t->at<u16>(40) )
  {
    case 0x1C4:
      if ( !t->at<u8>(24) )
        goto LABEL_664;
      return;
    case 0x1C5:
      v19 = (s8)t->at<u8>(24);
      if ( v19 != 1 )
      {
        if ( v19 >= 1 )
        {
          if ( v19 < 3 )
          {
            result = t->at<u32>(32);
            t->at<u32>(32) = result + 1;
            if ( result + 1 > 8 )
            {
              g_gameMode = 0;
              g_gameMode2 = 7;
              mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
              mem<u32>(t->at<u32>(12) + 16) = 1;
              return kill_task(t);
            }
          }
          return;
        }
        if ( v19 < 0 )
          return;
        if ( !check_flag(1022) )
        {
          result = (s32)gc<u8>(0x803E0000);
          if ( !g_plMode )
          {
            flag_on(1022);
            g_plMode = 2;
            g_plStep = 0;
            t->child_done = 0;
            v20 = name2id("kaiwa07");
            make_kaiwawin(v20, 0, t);
            t->at<u8>(25) = 34;
            v21 = name2id("f01");
            make_npc_face(0, v21, (s8*)&t->at<u8>(25), P(t->at<u32>(20) + 1), t);
            ++t->at<u8>(24);
          }
          return;
        }
        goto LABEL_664;
      }
      eventeye_on(0, -43500.0f, -2200.0f, -40000.0f, -41500.0f, -2200.0f, -37000.0f, 54);
      result = t->child_done;
      if ( result == 1 )
      {
        t->at<u8>(25) = -1;
        t->at<u32>(32) = 0;
        ++t->at<u8>(24);
        return;
      }
      if ( result < 100 )
        return;
      goto LABEL_702;
    case 0x1C6:
      if ( t->at<u8>(24) )
        return;
      if ( !check_flag(1027) )
      {
        flag_on(1027);
        g_gameMode = 4;
        g_gameMode2 = 57;
        mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
      }
      goto LABEL_664;
    case 0x1C7:
    case 0x1C8:
    case 0x1C9:
    case 0x1CA:
    case 0x1CB:
    case 0x1CC:
      v22 = t->at<u8>(24);
      switch ( v22 )
      {
        case 0u:
          if ( v18 == 458 )
          {
            result = check_flag(1059);
            if ( result )
            {
              t->at<u8>(24) = 8;
              return;
            }
          }
          else if ( v18 >= 458 )
          {
            if ( v18 == 460 )
            {
              result = check_flag(1061);
              if ( result )
              {
                t->at<u8>(24) = 8;
                return;
              }
            }
            else if ( v18 < 460 )
            {
              result = check_flag(1060);
              if ( result )
              {
                t->at<u8>(24) = 8;
                return;
              }
            }
          }
          else if ( v18 == 456 )
          {
            result = check_flag(1057);
            if ( result )
            {
              t->at<u8>(24) = 8;
              return;
            }
          }
          else if ( v18 >= 456 )
          {
            result = check_flag(1058);
            if ( result )
            {
              t->at<u8>(24) = 8;
              return;
            }
          }
          else if ( v18 >= 455 )
          {
            result = check_flag(1056);
            if ( result )
            {
              t->at<u8>(24) = 8;
              return;
            }
          }
          t->child_done = 0;
          v23 = name2id("kaiwa07");
          make_kaiwawin(v23, 15, t);
          ++t->at<u8>(24);
          return;
        case 1u:
          result = t->child_done;
          if ( result == 3 )
          {
            t->at<u8>(24) = 7;
            return;
          }
          if ( result == 117 )
          {
            g_plAnim = 7;
            g_plMode = 6;
            g_plStep = 0;
            t->at<u8>(24) = v22 + 1;
            return;
          }
          if ( result >= 100 )
            goto LABEL_702;
          return;
        case 2u:
          t->at<u8>(24) = v22 + 1;
          return;
        case 3u:
          result = (s32)gc<u8>(0x803E0000);
          if ( g_plMode == 2 )
          {
            v24 = t->child_done - 100;
            t->child_done = 0;
            v25 = v24;
            v26 = name2id("kaiwa07");
            make_kaiwawin(v26, v25, t);
            ++t->at<u8>(24);
          }
          return;
        case 4u:
          result = t->child_done;
          if ( result == 1 )
          {
            t->at<u8>(24) = v22 + 1;
            return;
          }
          if ( result >= 100 )
            goto LABEL_702;
          return;
        case 5u:
          if ( v18 == 458 )
          {
            if ( !check_flag(1059) )
            {
              flag_on(1059);
              t->child_done = 1059;
            }
          }
          else if ( v18 >= 458 )
          {
            if ( v18 == 460 )
            {
              if ( !check_flag(1061) )
              {
                flag_on(1061);
                t->child_done = 1061;
              }
            }
            else if ( v18 < 460 && !check_flag(1060) )
            {
              flag_on(1060);
              t->child_done = 1060;
            }
          }
          else if ( v18 == 456 )
          {
            if ( !check_flag(1057) )
            {
              flag_on(1057);
              t->child_done = 1057;
            }
          }
          else if ( v18 >= 456 )
          {
            if ( !check_flag(1058) )
            {
              flag_on(1058);
              t->child_done = 1058;
            }
          }
          else if ( v18 >= 455 && !check_flag(1056) )
          {
            flag_on(1056);
            t->child_done = 1056;
          }
          flag_off(t->child_done);
          make_script(461, t);
          ++t->at<u8>(24);
          return;
        case 6u:
          if ( t->child_done != -1 )
            return;
          result = check_fade();
          if ( result )
            return;
          v27 = t->at<s16>(40);
          if ( v27 >= 458 )
          {
            if ( v27 >= 461 )
              return;
            if ( !check_flag(1055) )
              goto LABEL_557;
          }
          else if ( v27 == 455 )
          {
            if ( !check_flag(1053) )
              goto LABEL_557;
          }
          else
          {
            if ( v27 < 455 )
              return;
            if ( !check_flag(1054) )
            {
LABEL_557:
              g_plMode = 0;
              g_plStep = 0;
              mem<u32>(t->at<u32>(12) + 16) = 1;
              return kill_task(t);
            }
          }
          t->child_done = 0;
          v28 = name2id("kaiwa07");
          make_kaiwawin(v28, 19, t);
          t->at<u8>(24) = 10;
          return;
        case 7u:
          goto LABEL_664;
        case 8u:
          t->child_done = 0;
          v29 = name2id("kaiwa07");
          make_kaiwawin(v29, 18, t);
          ++t->at<u8>(24);
          return;
        case 9u:
          if ( t->child_done )
            t->at<u8>(24) = 7;
          return;
        case 0xAu:
          result = t->child_done;
          if ( result == 1 )
            goto LABEL_557;
          if ( result >= 100 )
            goto LABEL_702;
          return;
        default:
          return;
      }
    case 0x1CD:
      result = t->at<u32>(12);
      v30 = mem<u32>(result + 16);
      if ( v30 >= 1059 )
      {
        if ( v30 < 1062 )
          v1 = 2;
      }
      else if ( v30 == 1056 )
      {
        v1 = 0;
      }
      else if ( v30 >= 1056 )
      {
        v1 = 1;
      }
      v31 = (s8)t->at<u8>(24);
      if ( v31 != 3 )
      {
        if ( v31 >= 3 )
        {
          if ( v31 == 5 )
          {
            eventeye_on(
              0,
              rdf32(gc<u8>(0x80252854) + 24 * v1 + 4),
              rdf32(gc<u8>(0x80252854) + 24 * v1 + 8),
              rdf32(gc<u8>(0x80252854) + 24 * v1 + 12),
              rdf32(gc<u8>(0x80252854) + 24 * v1 + 16),
              rdf32(gc<u8>(0x80252854) + 24 * v1 + 20),
              rdf32(gc<u8>(0x80252854) + 24 * v1 + 24),
              54);
            result = check_fade();
            if ( !result )
            {
              set_fade_in();
              mem<u32>(t->at<u32>(12) + 16) = -1;
              return kill_task(t);
            }
          }
          else if ( v31 < 5 )
          {
            v38 = t->at<u8>(25) + 1;
            t->at<u8>(25) = v38;
            if ( v38 > 120 )
            {
              set_fade_out();
              ++t->at<u8>(24);
            }
            return eventeye_on(
                     0,
                     rdf32(gc<u8>(0x80252854) + 24 * v1 + 4),
                     rdf32(gc<u8>(0x80252854) + 24 * v1 + 8),
                     rdf32(gc<u8>(0x80252854) + 24 * v1 + 12),
                     rdf32(gc<u8>(0x80252854) + 24 * v1 + 16),
                     rdf32(gc<u8>(0x80252854) + 24 * v1 + 20),
                     rdf32(gc<u8>(0x80252854) + 24 * v1 + 24),
                     54);
          }
        }
        else if ( v31 == 1 )
        {
          result = check_fade();
          if ( !result )
          {
            ++t->at<u8>(24);
            t->at<u8>(25) = 0;
            return set_fade_in();
          }
        }
        else if ( v31 >= 1 )
        {
          v32 = t->at<u8>(25);
          v33 = 24 * v1;
          *(u64*)&v122 = v32 ^ 0x80000000 | 0x4330000000000000LL;
          v34 = (f32)((f32)((f32)((f32)v122 - (f32)4503601774854144.0) * rdf32(gc<u8>(0x8025289C) + 24 * v1 + 4))
                      + rdf32(gc<u8>(0x8025280C) + 24 * v1 + 4));
          v125 = v122;
          v35 = (f32)((f32)((f32)((f64)(s32)(v32)) * rdf32(gc<u8>(0x8025289C) + v33 + 8))
                      + rdf32(gc<u8>(0x8025280C) + v33 + 8));
          v126 = v122;
          v36 = (f32)((f32)((f32)((f32)*(f64*)&v124 - (f32)4503601774854144.0) * rdf32(gc<u8>(0x8025289C) + v33 + 12))
                      + rdf32(gc<u8>(0x8025280C) + v33 + 12));
          v127 = v122;
          eventeye_on(
            0,
            v34,
            v35,
            v36,
            (f32)((f32)((f32)((f32)v122 - (f32)4503601774854144.0) * rdf32(gc<u8>(0x8025289C) + v33 + 16))
                  + rdf32(gc<u8>(0x8025280C) + v33 + 16)),
            (f32)((f32)((f32)((f32)v122 - (f32)4503601774854144.0) * rdf32(gc<u8>(0x8025289C) + v33 + 20))
                  + rdf32(gc<u8>(0x8025280C) + v33 + 20)),
            (f32)((f32)((f32)((f32)v122 - (f32)4503601774854144.0) * rdf32(gc<u8>(0x8025289C) + v33 + 24))
                  + rdf32(gc<u8>(0x8025280C) + v33 + 24)),
            54);
          result = t->at<u8>(25) + 1;
          t->at<u8>(25) = result;
          if ( (s8)result > 120 )
          {
            ++t->at<u8>(24);
          }
        }
        else if ( v31 >= 0 )
        {
          result = (s32)gc<u8>(0x803E0000);
          if ( g_plMode == 2 )
          {
            set_fade_out();
            ++t->at<u8>(24);
          }
        }
        return;
      }
      t->at<u8>(25) = 60;
      v37 = mem<u32>(t->at<u32>(12) + 16);
      if ( v37 == 1059 )
      {
        flag_on(1059);
        if ( !check_flag(1060) || !check_flag(1061) || check_flag(1055) )
          goto LABEL_162;
      }
      else
      {
        if ( v37 < 1059 )
        {
          if ( v37 == 1057 )
          {
            flag_on(1057);
            if ( !check_flag(1058) || check_flag(1054) )
              goto LABEL_162;
          }
          else
          {
            if ( v37 < 1057 )
            {
              if ( v37 >= 1056 )
              {
                flag_on(1056);
                if ( !check_flag(1053) )
                {
                  flag_on(1053);
                  t->at<u8>(25) = 0;
                }
              }
              goto LABEL_162;
            }
            flag_on(1058);
            if ( !check_flag(1057) || check_flag(1054) )
            {
LABEL_162:
              eventeye_on(
                0,
                rdf32(gc<u8>(0x80252854) + 24 * v1 + 4),
                rdf32(gc<u8>(0x80252854) + 24 * v1 + 8),
                rdf32(gc<u8>(0x80252854) + 24 * v1 + 12),
                rdf32(gc<u8>(0x80252854) + 24 * v1 + 16),
                rdf32(gc<u8>(0x80252854) + 24 * v1 + 20),
                rdf32(gc<u8>(0x80252854) + 24 * v1 + 24),
                54);
              ++t->at<u8>(24);
              return;
            }
          }
          flag_on(1054);
          t->at<u8>(25) = 0;
          goto LABEL_162;
        }
        if ( v37 == 1061 )
        {
          flag_on(1061);
          if ( !check_flag(1059) || !check_flag(1060) || check_flag(1055) )
            goto LABEL_162;
        }
        else
        {
          if ( v37 >= 1061 )
            goto LABEL_162;
          flag_on(1060);
          if ( !check_flag(1059) || !check_flag(1061) || check_flag(1055) )
            goto LABEL_162;
        }
      }
      flag_on(1055);
      t->at<u8>(25) = 0;
      goto LABEL_162;
    case 0x1CE:
      v39 = t->at<u32>(12);
      if ( mem<u32>(v39 + 96) )
        return;
      v40 = mem<s8>(v39 + 24);
      if ( v40 == 4 )
      {
        if ( t->at<u8>(24) == 1 )
        {
          result = mem<u32>(v39 + 36);
          mem<u32>(v39 + 36) = result + 1;
          if ( result + 1 > 60 )
          {
            if ( check_flag(1029) || mem<u32>(v39 + 92) )
            {
              if ( check_flag(1028) )
              {
                mem<u32>(v39 + 100) = 0;
              }
              else
              {
                last_door_flg_on();
                flag_on(1028);
                g_gameMode = 4;
                g_gameMode2 = 59;
                *((u32*)rd32(gc<u8>(0x802C3A44) + 4 * (0)) + 13) = mem<u32>(mem<u32>(mem<u32>(v39 + 156) + 4)
                                                              + 28 * mem<u32>(v39 + 92)
                                                              + 4);
                mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
              }
              ++t->at<u8>(24);
            }
            else
            {
              minimap_flag_on2(8, 0);
              last_door_flg_on();
              flag_on(1029);
              g_gameMode = 4;
              g_gameMode2 = 60;
              mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
              ++t->at<u8>(24);
            }
          }
        }
        else if ( !t->at<u8>(24) )
        {
          mem<u32>(v39 + 100) = 1;
          ++t->at<u8>(24);
        }
        return;
      }
      if ( v40 != 3 )
        return;
      v41 = (s8)t->at<u8>(24);
      if ( v41 != 1 )
      {
        if ( v41 >= 1 )
        {
          if ( v41 < 3 )
          {
            result = t->at<u32>(32);
            t->at<u32>(32) = result + 1;
            if ( result + 1 >= 30 )
            {
              t->at<u8>(24) = 0;
              mem<u32>(v39 + 100) = 0;
            }
          }
        }
        else if ( v41 >= 0 )
        {
          mem<u32>(v39 + 100) = 1;
          t->child_done = 0;
          set_string(1, (u8*)*(gc<u8>(0x802FD030) + 4 * g_language + mem<u32>(v39 + 88)));
          if ( check_flag(1036) )
          {
            v42 = name2id("kaiwa07");
            make_kaiwawin(v42, 32, t);
          }
          else
          {
            v43 = name2id("kaiwa07");
            make_kaiwawin(v43, 30, t);
          }
          t->at<u8>(25) = 0;
          ++t->at<u8>(24);
        }
        return;
      }
      result = t->child_done;
      if ( !result )
        return;
      if ( result < 100 )
      {
        if ( check_flag(1036) )
        {
          v44 = t->child_done;
          if ( v44 == 6 )
            mem<u32>(v39 + 92) = mem<u32>(v39 + 88);
          else
            mem<u32>(v39 + 92) = v44 - 2;
        }
        else
        {
          v45 = t->child_done;
          if ( v45 == 5 )
            mem<u32>(v39 + 92) = mem<u32>(v39 + 88);
          else
            mem<u32>(v39 + 92) = v45 - 1;
        }
        t->at<u32>(32) = 0;
        ++t->at<u8>(24);
        return;
      }
      goto LABEL_702;
    case 0x1CF:
      if ( t->at<u8>(24) )
        return;
      if ( g_sclCur != 3 && g_sclNext != 3 )
        goto LABEL_240;
      if ( check_flag(1065) )
      {
        mem<u32>(t->at<u32>(12) + 16) = 2;
        flag_on(1081);
      }
      else if ( check_flag(1066) )
      {
        mem<u32>(t->at<u32>(12) + 16) = 1;
        flag_on(1032);
      }
      else
      {
        mem<u32>(t->at<u32>(12) + 16) = 0;
      }
      goto LABEL_248;
    case 0x1D0:
      if ( t->at<u8>(24) )
        return;
      if ( g_sclCur != 2 && g_sclNext != 2 )
        goto LABEL_240;
      if ( check_flag(1069) )
      {
        if ( check_flag(1068) )
        {
          mem<u32>(t->at<u32>(12) + 16) = 7;
          flag_on(1083);
        }
        else if ( check_flag(1067) )
        {
          mem<u32>(t->at<u32>(12) + 16) = 6;
          flag_on(1033);
        }
        else
        {
          mem<u32>(t->at<u32>(12) + 16) = 5;
        }
      }
      else if ( check_flag(1071) )
      {
        mem<u32>(t->at<u32>(12) + 16) = 4;
        flag_on(1082);
      }
      else
      {
        mem<u32>(t->at<u32>(12) + 16) = 3;
      }
      goto LABEL_248;
    case 0x1D1:
      if ( t->at<u8>(24) )
        return;
      if ( g_sclCur != 1 && g_sclNext != 1 )
        goto LABEL_240;
      if ( check_flag(1077) )
      {
        mem<u32>(t->at<u32>(12) + 16) = 12;
        flag_on(1085);
      }
      else if ( check_flag(1074) )
      {
        if ( check_flag(1072) )
        {
          mem<u32>(t->at<u32>(12) + 16) = 11;
          flag_on(1034);
        }
        else
        {
          mem<u32>(t->at<u32>(12) + 16) = 10;
        }
      }
      else if ( check_flag(1073) )
      {
        mem<u32>(t->at<u32>(12) + 16) = 9;
        flag_on(1084);
      }
      else
      {
        mem<u32>(t->at<u32>(12) + 16) = 8;
      }
      goto LABEL_248;
    case 0x1D2:
      if ( t->at<u8>(24) )
        return;
      if ( g_sclCur && g_sclNext )
      {
LABEL_240:
        mem<u32>(t->at<u32>(12) + 16) = 100;
        return kill_task(t);
      }
      else
      {
        if ( check_flag(1079) )
        {
          mem<u32>(t->at<u32>(12) + 16) = 16;
          flag_on(1086);
        }
        else if ( check_flag(1078) )
        {
          mem<u32>(t->at<u32>(12) + 16) = 15;
        }
        else if ( check_flag(1080) )
        {
          mem<u32>(t->at<u32>(12) + 16) = 14;
          flag_on(1035);
        }
        else
        {
          mem<u32>(t->at<u32>(12) + 16) = 13;
        }
LABEL_248:
        ++t->at<u8>(24);
        return kill_task(t);
      }
    case 0x1D3:
      if ( t->at<u8>(24) == 1 )
      {
        v48 = t->child_done;
        if ( v48 == 1 )
        {
          t->at<u8>(25) = -1;
          g_plMode = 0;
          g_plStep = 0;
          mem<u32>(t->at<u32>(12) + 16) = 1;
          kill_task(t);
        }
        else if ( v48 >= 100 )
        {
          t->child_done = 0;
          v49 = v48 - 100;
          v50 = name2id("kaiwa07");
          make_kaiwawin(v50, v49, t);
        }
      }
      else if ( !t->at<u8>(24) )
      {
        if ( check_flag(1023) )
          goto LABEL_664;
        flag_on(1023);
        g_plMode = 2;
        g_plStep = 0;
        t->child_done = 0;
        v46 = name2id("kaiwa07");
        make_kaiwawin(v46, 20, t);
        t->at<u8>(25) = 0;
        v47 = name2id("f02");
        make_npc_face(0, v47, (s8*)&t->at<u8>(25), P(t->at<u32>(20) + 1), t);
        ++t->at<u8>(24);
      }
      return eventeye_on(
               0,
               -17000.0f,
               -9000.0f,
               17000.0f,
               -26000.0f,
               -4050.0f,
               26000.0f,
               54);
    case 0x1D4:
      if ( t->at<u8>(24) != 1 )
      {
        if ( !t->at<u8>(24) )
        {
          result = check_flag(1024);
          if ( !result )
          {
            result = check_flag(1037);
            if ( result )
            {
              flag_on(1024);
              g_plMode = 2;
              g_plStep = 0;
              t->child_done = 0;
              v51 = name2id("kaiwa07");
              make_kaiwawin(v51, 21, t);
              t->at<u8>(25) = 0;
              v52 = name2id("f02");
              make_npc_face(0, v52, (s8*)&t->at<u8>(25), P(t->at<u32>(20) + 1), t);
              ++t->at<u8>(24);
            }
          }
        }
        return;
      }
      result = t->child_done;
      if ( result == 1 )
        goto LABEL_700;
      if ( result >= 100 )
        goto LABEL_702;
      return;
    case 0x1D6:
      v53 = t->at<u8>(24);
      switch ( v53 )
      {
        case 0u:
          set_fade_out();
          t->at<u8>(25) = mem<u32>(t->at<u32>(12) + 16);
          ++t->at<u8>(24);
          return;
        case 1u:
          result = check_fade();
          if ( !result )
            goto LABEL_271;
          return;
        case 2u:
          v54 = (s8)t->at<u8>(25);
          if ( v54 >= 8 )
          {
            if ( v54 < 17 )
            {
              if ( v54 >= 13 )
                eventeye_on(
                  0,
                  17000.0f,
                  -1000.0f,
                  -17000.0f,
                  26000.0f,
                  3950.0f,
                  -26000.0f,
                  54);
              else
                eventeye_on(
                  0,
                  -17000.0f,
                  -1000.0f,
                  -17000.0f,
                  -26000.0f,
                  3950.0f,
                  -26000.0f,
                  54);
            }
          }
          else if ( v54 >= 3 )
          {
            eventeye_on(
              0,
              17000.0f,
              -9000.0f,
              17000.0f,
              26000.0f,
              -4050.0f,
              26000.0f,
              54);
          }
          else if ( v54 >= 0 )
          {
            eventeye_on(
              0,
              -17000.0f,
              -9000.0f,
              17000.0f,
              -26000.0f,
              -4050.0f,
              26000.0f,
              54);
          }
          result = check_fade();
          if ( !result )
          {
            result = t->at<u32>(32);
            t->at<u32>(32) = result + 1;
            if ( result + 1 > 120 )
            {
              set_fade_out();
              t->at<u32>(32) = 0;
              ++t->at<u8>(24);
            }
          }
          return;
        case 3u:
          v55 = (s8)t->at<u8>(25);
          if ( v55 >= 8 )
          {
            if ( v55 < 17 )
            {
              if ( v55 >= 13 )
                eventeye_on(
                  0,
                  17000.0f,
                  -1000.0f,
                  -17000.0f,
                  26000.0f,
                  3950.0f,
                  -26000.0f,
                  54);
              else
                eventeye_on(
                  0,
                  -17000.0f,
                  -1000.0f,
                  -17000.0f,
                  -26000.0f,
                  3950.0f,
                  -26000.0f,
                  54);
            }
          }
          else if ( v55 >= 3 )
          {
            eventeye_on(
              0,
              17000.0f,
              -9000.0f,
              17000.0f,
              26000.0f,
              -4050.0f,
              26000.0f,
              54);
          }
          else if ( v55 >= 0 )
          {
            eventeye_on(
              0,
              -17000.0f,
              -9000.0f,
              17000.0f,
              -26000.0f,
              -4050.0f,
              26000.0f,
              54);
          }
          result = check_fade();
          if ( !result )
          {
LABEL_271:
            set_fade_in();
            t->at<u32>(32) = 0;
            ++t->at<u8>(24);
          }
          break;
        case 4u:
          switch ( t->at<u8>(25) )
          {
            case 1u:
              v56 = t->at<u32>(32);
              if ( v56 == 30 )
              {
                flag_on(1048);
              }
              else if ( v56 >= 120 )
              {
                set_fade_out();
                t->at<u8>(24) = 10;
              }
              eventeye_on(
                0,
                -31130.0f,
                -4950.0f,
                24400.0f,
                -35850.0f,
                -5550.0f,
                20900.0f,
                54);
              break;
            case 5u:
              v60 = t->at<u32>(32);
              if ( v60 == 50 )
              {
                flag_on(1045);
              }
              else if ( v60 >= 120 )
              {
                t->at<u8>(24) = v53 + 1;
              }
              eventeye_on(
                0,
                21000.0f,
                -5050.0f,
                21000.0f,
                21000.0f,
                -5050.0f,
                17000.0f,
                54);
              break;
            case 6u:
              v57 = t->at<u32>(32);
              if ( v57 == 30 )
              {
                flag_on(1049);
              }
              else if ( v57 >= 120 )
              {
                set_fade_out();
                t->at<u8>(24) = 10;
              }
              eventeye_on(
                0,
                24300.0f,
                -4950.0f,
                31200.0f,
                21480.0f,
                -5500.0f,
                34800.0f,
                54);
              break;
            case 0xAu:
              v61 = t->at<u32>(32);
              if ( v61 == 50 )
              {
                flag_on(1046);
              }
              else if ( v61 >= 120 )
              {
                t->at<u8>(24) = v53 + 1;
              }
              eventeye_on(
                0,
                -32000.0f,
                2950.0f,
                -21000.0f,
                -35000.0f,
                2950.0f,
                -21000.0f,
                54);
              break;
            case 0xBu:
              v58 = t->at<u32>(32);
              if ( v58 == 30 )
              {
                flag_on(1050);
              }
              else if ( v58 >= 120 )
              {
                set_fade_out();
                t->at<u8>(24) = 10;
              }
              eventeye_on(
                0,
                -20630.0f,
                2950.0f,
                -18200.0f,
                -16000.0f,
                1950.0f,
                -21000.0f,
                54);
              break;
            case 0xEu:
              v59 = t->at<u32>(32);
              if ( v59 == 30 )
              {
                flag_on(1051);
              }
              else if ( v59 >= 120 )
              {
                set_fade_out();
                t->at<u8>(24) = 10;
              }
              eventeye_on(
                0,
                20400.0f,
                2950.0f,
                -33900.0f,
                16000.0f,
                1950.0f,
                -30900.0f,
                54);
              break;
            case 0xFu:
              v62 = t->at<u32>(32);
              if ( v62 == 50 )
              {
                flag_on(1047);
              }
              else if ( v62 >= 120 )
              {
                t->at<u8>(24) = v53 + 1;
              }
              eventeye_on(
                0,
                24000.0f,
                2950.0f,
                -20000.0f,
                21000.0f,
                2950.0f,
                -17000.0f,
                54);
              break;
            default:
              goto LABEL_366;
          }
          result = check_fade();
          if ( !result )
          {
            result = t->at<u32>(32);
            t->at<u32>(32) = result + 1;
          }
          break;
        case 5u:
          v63 = (s8)t->at<u8>(25);
          v64 = rds16(ptr<u8>(rd32(rd32(gc<u8>(0x802BDD08) + 4 * (32 * g_stage + g_area)) + 16)))
              | (g_stage << 16)
              | (g_area << 8);
          if ( v63 == 10 )
          {
            eventeye_on(
              0,
              -32000.0f,
              2950.0f,
              -21000.0f,
              -35000.0f,
              2950.0f,
              -21000.0f,
              54);
          }
          else if ( v63 >= 10 )
          {
            if ( v63 == 15 )
              eventeye_on(
                0,
                24000.0f,
                2950.0f,
                -20000.0f,
                21000.0f,
                2950.0f,
                -17000.0f,
                54);
          }
          else if ( v63 == 5 )
          {
            eventeye_on(
              0,
              21000.0f,
              -5050.0f,
              21000.0f,
              21000.0f,
              -5050.0f,
              17000.0f,
              54);
          }
          g_gameMode = 8;
          g_gameMode2 = v64;
          mem<u32>(mem<u32>(t->at<u32>(12) + 12) + 16) = 1;
          ++t->at<u8>(24);
          break;
        case 6u:
          v65 = (s8)t->at<u8>(25);
          if ( v65 == 10 )
          {
            eventeye_on(
                       0,
                       -32000.0f,
                       2950.0f,
                       -21000.0f,
                       -35000.0f,
                       2950.0f,
                       -21000.0f,
                       54);
          }
          else if ( v65 >= 10 )
          {
            if ( v65 == 15 )
              eventeye_on(
                         0,
                         24000.0f,
                         2950.0f,
                         -20000.0f,
                         21000.0f,
                         2950.0f,
                         -17000.0f,
                         54);
          }
          else if ( v65 == 5 )
          {
            eventeye_on(
                       0,
                       21000.0f,
                       -5050.0f,
                       21000.0f,
                       21000.0f,
                       -5050.0f,
                       17000.0f,
                       54);
          }
          break;
        case 0xAu:
          switch ( t->at<u8>(25) )
          {
            case 1u:
              eventeye_on(
                0,
                -31130.0f,
                -4950.0f,
                24400.0f,
                -35850.0f,
                -5550.0f,
                20900.0f,
                54);
              break;
            case 6u:
              eventeye_on(
                0,
                24300.0f,
                -4950.0f,
                31200.0f,
                21480.0f,
                -5500.0f,
                34800.0f,
                54);
              break;
            case 0xBu:
              eventeye_on(
                0,
                -20630.0f,
                2950.0f,
                -18200.0f,
                -16000.0f,
                1950.0f,
                -21000.0f,
                54);
              break;
            case 0xEu:
              eventeye_on(
                0,
                20400.0f,
                2950.0f,
                -33900.0f,
                16000.0f,
                1950.0f,
                -30900.0f,
                54);
              break;
            default:
              break;
          }
          result = check_fade();
          if ( !result )
          {
            set_fade_in();
            ++t->at<u8>(24);
          }
          break;
        case 0xBu:
          switch ( t->at<u8>(25) )
          {
            case 1u:
              flag_on(1037);
              break;
            case 6u:
              flag_on(1038);
              break;
            case 0xBu:
              flag_on(1039);
              break;
            case 0xEu:
              flag_on(1040);
              break;
            default:
              goto LABEL_366;
          }
          goto LABEL_366;
        default:
          return;
      }
      return;
    case 0x1D8:
      result = (s32)g_frameCount;
      if ( g_sclCur == 10 || (result = g_sclNext, g_sclNext == 10) )
      {
        v1 = 0;
      }
      else if ( g_sclCur == 2 || g_sclNext == 2 )
      {
        v1 = 1;
      }
      else if ( g_sclCur && g_sclNext )
      {
        if ( g_sclCur == 8 || g_sclNext == 8 )
          v1 = 2;
      }
      else
      {
        v1 = 3;
      }
      v66 = (s8)t->at<u8>(24);
      if ( v66 == 2 )
      {
        if ( check_flag(rds32(gc<u8>(0x802FD060) + 4 * (0)))
          && check_flag(rds32(gc<u8>(0x802FD064)))
          && check_flag(rds32(gc<u8>(0x802FD068)))
          && check_flag(rds32(gc<u8>(0x802FD06C)))
          && !check_flag(1036) )
        {
          result = t->at<u32>(32);
          t->at<u32>(32) = result + 1;
          if ( result + 1 > 40 )
          {
            ++t->at<u8>(24);
          }
        }
        else
        {
LABEL_366:
          g_plMode = 0;
          g_plStep = 0;
          return kill_task(t);
        }
        return;
      }
      if ( v66 >= 2 )
      {
        if ( v66 == 4 )
        {
          v71 = t->child_done;
          if ( v71 == 1 )
          {
            t->at<u8>(25) = -1;
            g_plMode = 0;
            g_plStep = 0;
            mem<u32>(t->at<u32>(12) + 16) = 1;
            flag_on(1036);
            return kill_task(t);
          }
          else if ( v71 >= 100 )
          {
            if ( t->at<u8>(28) == 1 )
            {
              t->at<u8>(25) = 3;
            }
            else if ( !t->at<u8>(28) )
            {
              t->at<u8>(25) = -116;
            }
            ++t->at<u8>(28);
            v72 = t->child_done - 100;
            t->child_done = 0;
            v73 = v72;
            v74 = name2id("kaiwa07");
            return make_kaiwawin(v74, v73, t);
          }
        }
        else if ( v66 < 4 )
        {
          t->child_done = 0;
          v69 = name2id("kaiwa07");
          make_kaiwawin(v69, 46, t);
          t->at<u8>(25) = 0;
          v70 = name2id("f02");
          make_npc_face(0, v70, (s8*)&t->at<u8>(25), P(t->at<u32>(20) + 1), t);
          ++t->at<u8>(24);
        }
        return;
      }
      if ( !t->at<u8>(24) )
      {
        if ( check_flag(rds32(gc<u8>(0x802FD060) + 4 * (v1))) )
          return kill_task(t);
        result = check_flag(rds32(gc<u8>(0x802FD070) + 4 * (v1)));
        if ( result )
        {
          result = (s32)gc<u8>(0x803E0000);
          if ( !g_plMode )
          {
            flag_on(rds32(gc<u8>(0x802FD060) + 4 * (v1)));
            if ( !v1 )
              flag_on(1030);
            g_plMode = 2;
            g_plStep = 0;
            t->child_done = 0;
            v67 = name2id("kaiwa07");
            make_kaiwawin(v67, v1 + 50, t);
            t->at<u8>(25) = 0;
            v68 = name2id("f02");
            make_npc_face(0, v68, (s8*)&t->at<u8>(25), P(t->at<u32>(20) + 1), t);
            ++t->at<u8>(24);
          }
        }
        return;
      }
      if ( v66 < 0 )
        return;
      result = t->child_done;
      if ( result == 1 )
      {
        t->at<u8>(25) = -1;
        t->at<u32>(32) = 0;
        mem<u32>(t->at<u32>(12) + 16) = 1;
        ++t->at<u8>(24);
        return;
      }
      if ( result >= 100 )
        goto LABEL_702;
      return;
    case 0x1D9:
      result = check_flag(1041);
      if ( result )
      {
        v77 = (s8)t->at<u8>(24);
        if ( v77 != 1 )
        {
          if ( v77 < 1 )
          {
            if ( v77 >= 0 )
              goto LABEL_500;
            return;
          }
          if ( v77 >= 3 )
            return;
          return kill_task(t);
        }
        result = t->child_done;
        if ( result == 1 )
        {
          t->at<u8>(25) = -1;
          t->at<u32>(32) = 0;
          mem<u32>(t->at<u32>(12) + 16) = 2;
          ++t->at<u8>(24);
          return;
        }
        if ( result < 100 )
          return;
      }
      else
      {
        v75 = (s8)t->at<u8>(24);
        if ( v75 != 1 )
        {
          if ( v75 < 1 )
          {
            if ( v75 >= 0 )
            {
              t->child_done = 0;
              v76 = name2id("kaiwa07");
              make_kaiwawin(v76, 55, t);
              ++t->at<u8>(24);
            }
            return;
          }
          if ( v75 >= 3 )
            return;
          return kill_task(t);
        }
        result = t->child_done;
        if ( result == 1 )
        {
          t->at<u8>(25) = -1;
          t->at<u32>(32) = 0;
          mem<u32>(t->at<u32>(12) + 16) = 1;
          ++t->at<u8>(24);
          return;
        }
        if ( result < 100 )
          return;
      }
      goto LABEL_702;
    case 0x1DA:
      result = check_flag(1042);
      if ( result )
      {
        v80 = (s8)t->at<u8>(24);
        if ( v80 != 1 )
        {
          if ( v80 < 1 )
          {
            if ( v80 >= 0 )
              goto LABEL_500;
            return;
          }
          if ( v80 >= 3 )
            return;
          return kill_task(t);
        }
        result = t->child_done;
        if ( result == 1 )
        {
          t->at<u8>(25) = -1;
          t->at<u32>(32) = 0;
          mem<u32>(t->at<u32>(12) + 16) = 2;
          ++t->at<u8>(24);
          return;
        }
        if ( result < 100 )
          return;
      }
      else
      {
        v78 = (s8)t->at<u8>(24);
        if ( v78 != 1 )
        {
          if ( v78 < 1 )
          {
            if ( v78 >= 0 )
            {
              t->child_done = 0;
              v79 = name2id("kaiwa07");
              make_kaiwawin(v79, 58, t);
              ++t->at<u8>(24);
            }
            return;
          }
          if ( v78 >= 3 )
            return;
          return kill_task(t);
        }
        result = t->child_done;
        if ( result == 1 )
        {
          t->at<u8>(25) = -1;
          t->at<u32>(32) = 0;
          mem<u32>(t->at<u32>(12) + 16) = 1;
          ++t->at<u8>(24);
          return;
        }
        if ( result < 100 )
          return;
      }
      goto LABEL_702;
    case 0x1DB:
      result = check_flag(1044);
      if ( result )
      {
        v83 = (s8)t->at<u8>(24);
        if ( v83 != 1 )
        {
          if ( v83 < 1 )
          {
            if ( v83 >= 0 )
              goto LABEL_500;
            return;
          }
          if ( v83 >= 3 )
            return;
          return kill_task(t);
        }
        result = t->child_done;
        if ( result == 1 )
        {
          t->at<u8>(25) = -1;
          t->at<u32>(32) = 0;
          mem<u32>(t->at<u32>(12) + 16) = 2;
          ++t->at<u8>(24);
          return;
        }
        if ( result < 100 )
          return;
      }
      else
      {
        v81 = (s8)t->at<u8>(24);
        if ( v81 != 1 )
        {
          if ( v81 < 1 )
          {
            if ( v81 >= 0 )
            {
              t->child_done = 0;
              v82 = name2id("kaiwa07");
              make_kaiwawin(v82, 56, t);
              ++t->at<u8>(24);
            }
            return;
          }
          if ( v81 >= 3 )
            return;
          return kill_task(t);
        }
        result = t->child_done;
        if ( result == 1 )
        {
          t->at<u8>(25) = -1;
          t->at<u32>(32) = 0;
          mem<u32>(t->at<u32>(12) + 16) = 1;
          ++t->at<u8>(24);
          return;
        }
        if ( result < 100 )
          return;
      }
      goto LABEL_702;
    case 0x1DC:
      result = check_flag(1043);
      if ( result )
      {
        v86 = (s8)t->at<u8>(24);
        if ( v86 == 1 )
        {
          result = t->child_done;
          if ( result == 1 )
          {
            t->at<u8>(25) = -1;
            t->at<u32>(32) = 0;
            mem<u32>(t->at<u32>(12) + 16) = 2;
            ++t->at<u8>(24);
            return;
          }
          if ( result >= 100 )
            goto LABEL_702;
        }
        else
        {
          if ( v86 >= 1 )
          {
            if ( v86 >= 3 )
              return;
            return kill_task(t);
          }
          if ( v86 >= 0 )
          {
LABEL_500:
            t->child_done = 0;
            v87 = name2id("kaiwa07");
            make_kaiwawin(v87, 54, t);
            ++t->at<u8>(24);
          }
        }
      }
      else
      {
        v84 = (s8)t->at<u8>(24);
        if ( v84 != 1 )
        {
          if ( v84 < 1 )
          {
            if ( v84 >= 0 )
            {
              t->child_done = 0;
              v85 = name2id("kaiwa07");
              make_kaiwawin(v85, 57, t);
              ++t->at<u8>(24);
            }
            return;
          }
          if ( v84 >= 3 )
            return;
          return kill_task(t);
        }
        result = t->child_done;
        if ( result == 1 )
        {
          t->at<u8>(25) = -1;
          t->at<u32>(32) = 0;
          mem<u32>(t->at<u32>(12) + 16) = 1;
          ++t->at<u8>(24);
          return;
        }
        if ( result >= 100 )
        {
LABEL_702:
          t->child_done = 0;
          v117 = result - 100;
          v118 = name2id("kaiwa07");
          return make_kaiwawin(v118, v117, t);
        }
      }
      return;
    case 0x1DD:
      last_door_flg_on();
      g_gameMode = 7;
      g_gameMode2 = 459075;
      mem<u32>(t->at<u32>(12) + 16) = 1;
      return kill_task(t);
    case 0x1DE:
      last_door_flg_on();
      g_gameMode = 7;
      g_gameMode2 = 460369;
      mem<u32>(t->at<u32>(12) + 16) = 1;
      return kill_task(t);
    case 0x1DF:
      v88 = (s8)t->at<u8>(24);
      if ( v88 == 1 )
      {
        result = t->child_done;
        if ( result == 1 )
        {
          g_plMode = 0;
          g_plStep = 0;
          flag_on(1229);
          set_metto(6);
          mem<u32>(t->at<u32>(12) + 16) = 1;
          return kill_task(t);
        }
        if ( result < 100 )
          return;
      }
      else
      {
        if ( v88 < 1 )
        {
          if ( v88 < 0 )
            return;
          t->child_done = 0;
          set_string_dic(0, 12, 246);
          set_string_dic(1, 2, 33);
          if ( check_flag(1947) )
          {
            flag_off(1947);
            v89 = name2id("common");
            make_kaiwawin(v89, 106, t);
            ++t->at<u8>(24);
            return;
          }
          goto LABEL_550;
        }
        if ( v88 >= 3 )
          return;
        result = t->child_done;
        if ( result == 1 )
          goto LABEL_557;
        if ( result < 100 )
          return;
      }
      goto LABEL_566;
    case 0x1E0:
      v90 = (s8)t->at<u8>(24);
      if ( v90 == 1 )
      {
        result = t->child_done;
        if ( result == 1 )
        {
          g_plMode = 0;
          g_plStep = 0;
          flag_on(1236);
          set_metto(13);
          mem<u32>(t->at<u32>(12) + 16) = 1;
          return kill_task(t);
        }
        if ( result < 100 )
          return;
      }
      else
      {
        if ( v90 < 1 )
        {
          if ( v90 < 0 )
            return;
          t->child_done = 0;
          set_string_dic(0, 12, 253);
          set_string_dic(1, 2, 30);
          if ( check_flag(1934) )
          {
            flag_off(1934);
            v91 = name2id("common");
            make_kaiwawin(v91, 106, t);
            ++t->at<u8>(24);
            return;
          }
          if ( check_flag(1935) )
          {
            flag_off(1935);
            v92 = name2id("common");
            make_kaiwawin(v92, 106, t);
            ++t->at<u8>(24);
            return;
          }
          if ( check_flag(1944) )
          {
            flag_off(1944);
            v93 = name2id("common");
            make_kaiwawin(v93, 106, t);
            ++t->at<u8>(24);
            return;
          }
          goto LABEL_550;
        }
        if ( v90 >= 3 )
          return;
        result = t->child_done;
        if ( result == 1 )
          goto LABEL_557;
        if ( result < 100 )
          return;
      }
      goto LABEL_566;
    case 0x1E1:
      v94 = (s8)t->at<u8>(24);
      if ( v94 == 1 )
      {
        result = t->child_done;
        if ( result == 1 )
        {
          g_plMode = 0;
          g_plStep = 0;
          flag_on(1243);
          set_metto(20);
          mem<u32>(t->at<u32>(12) + 16) = 1;
          return kill_task(t);
        }
        if ( result < 100 )
          return;
        goto LABEL_566;
      }
      if ( v94 < 1 )
      {
        if ( v94 >= 0 )
        {
          t->child_done = 0;
          set_string_dic(0, 12, 260);
          set_string_dic(1, 2, 31);
          if ( check_flag(1945) )
          {
            flag_off(1945);
            v96 = name2id("common");
            make_kaiwawin(v96, 106, t);
            ++t->at<u8>(24);
          }
          else
          {
LABEL_550:
            v95 = name2id("common");
            make_kaiwawin(v95, 105, t);
            t->at<u8>(24) = 2;
          }
        }
        return;
      }
      if ( v94 >= 3 )
        return;
      result = t->child_done;
      if ( result != 1 )
      {
        if ( result < 100 )
          return;
        goto LABEL_566;
      }
      goto LABEL_557;
    case 0x1E2:
      if ( t->at<u8>(24) == 1 )
      {
        result = t->child_done;
        if ( result == 1 )
        {
          g_plMode = 0;
          g_plStep = 0;
          flag_on(1946);
          flag_on(1930);
          mem<u32>(t->at<u32>(12) + 16) = 1;
          return kill_task(t);
        }
        else if ( result >= 100 )
        {
LABEL_566:
          t->child_done = 0;
          v98 = result - 100;
          v99 = name2id("common");
          return make_kaiwawin(v99, v98, t);
        }
      }
      else if ( !t->at<u8>(24) )
      {
        t->child_done = 0;
        v97 = name2id("common");
        make_kaiwawin(v97, 103, t);
        ++t->at<u8>(24);
      }
      return;
    case 0x1E3:
      if ( t->at<u8>(24) != 1 )
      {
        if ( t->at<u8>(24) )
          return;
        if ( !check_flag(1027) )
        {
          g_plMode = 2;
          g_plStep = 0;
          t->child_done = 0;
          v100 = name2id("kaiwa07");
          make_kaiwawin(v100, 60, t);
          t->at<u8>(25) = 34;
          v101 = name2id("f01");
          make_npc_face(0, v101, (s8*)&t->at<u8>(25), P(t->at<u32>(20) + 1), t);
          ++t->at<u8>(24);
          return;
        }
        goto LABEL_664;
      }
      result = t->child_done;
      if ( result == 1 )
        goto LABEL_700;
      if ( result >= 100 )
        goto LABEL_702;
      return;
    case 0x1E4:
      v102 = (s8)t->at<u8>(24);
      if ( v102 == 1 )
      {
        result = t->child_done;
        if ( result == 1 )
          goto LABEL_664;
        if ( result < 100 )
          return;
      }
      else
      {
        if ( v102 < 1 )
        {
          if ( v102 < 0 )
            return;
          t->child_done = 0;
          if ( check_flag(1461) )
            goto LABEL_598;
          goto LABEL_661;
        }
        if ( v102 >= 3 )
          return;
        result = t->child_done;
        if ( result == 1 )
        {
          item_add(458782);
          flag_on(1461);
          t->child_done = 0;
          v103 = name2id("kaiwa07");
          make_kaiwawin(v103, 62, t);
          t->at<u8>(24) = 1;
          return;
        }
        if ( result < 100 )
          return;
      }
      goto LABEL_702;
    case 0x1E5:
      v104 = (s8)t->at<u8>(24);
      if ( v104 == 1 )
      {
        result = t->child_done;
        if ( result == 1 )
          goto LABEL_664;
        if ( result < 100 )
          return;
      }
      else
      {
        if ( v104 < 1 )
        {
          if ( v104 < 0 )
            return;
          t->child_done = 0;
          if ( !check_flag(1462) )
            goto LABEL_661;
          goto LABEL_598;
        }
        if ( v104 >= 3 )
          return;
        result = t->child_done;
        if ( result == 1 )
        {
          set_string_dic(0, 12, 11);
          item_add(262155);
          flag_on(1462);
          t->child_done = 0;
          v106 = name2id("kaiwa07");
          make_kaiwawin(v106, 63, t);
          t->at<u8>(24) = 1;
          return;
        }
        if ( result < 100 )
          return;
      }
      goto LABEL_702;
    case 0x1E6:
      v107 = (s8)t->at<u8>(24);
      if ( v107 == 1 )
      {
        result = t->child_done;
        if ( result == 1 )
          goto LABEL_664;
        if ( result < 100 )
          return;
      }
      else
      {
        if ( v107 < 1 )
        {
          if ( v107 < 0 )
            return;
          t->child_done = 0;
          if ( !check_flag(1463) )
            goto LABEL_661;
          goto LABEL_598;
        }
        if ( v107 >= 3 )
          return;
        result = t->child_done;
        if ( result == 1 )
        {
          item_add(65593);
          flag_on(1463);
          t->child_done = 0;
          v108 = name2id("kaiwa07");
          make_kaiwawin(v108, 64, t);
          t->at<u8>(24) = 1;
          return;
        }
        if ( result < 100 )
          return;
      }
      goto LABEL_702;
    case 0x1E7:
      v109 = (s8)t->at<u8>(24);
      if ( v109 == 1 )
      {
        result = t->child_done;
        if ( result == 1 )
          goto LABEL_664;
        if ( result < 100 )
          return;
      }
      else
      {
        if ( v109 < 1 )
        {
          if ( v109 < 0 )
            return;
          t->child_done = 0;
          if ( check_flag(1464) )
            goto LABEL_598;
          goto LABEL_661;
        }
        if ( v109 >= 3 )
          return;
        result = t->child_done;
        if ( result == 1 )
        {
          set_string_dic(0, 12, 13);
          item_add(262157);
          flag_on(1464);
          t->child_done = 0;
          v110 = name2id("kaiwa07");
          make_kaiwawin(v110, 63, t);
          t->at<u8>(24) = 1;
          return;
        }
        if ( result < 100 )
          return;
      }
      goto LABEL_702;
    case 0x1E8:
      v111 = (s8)t->at<u8>(24);
      if ( v111 == 1 )
      {
        result = t->child_done;
        if ( result == 1 )
          goto LABEL_664;
        if ( result < 100 )
          return;
      }
      else
      {
        if ( v111 < 1 )
        {
          if ( v111 < 0 )
            return;
          t->child_done = 0;
          if ( !check_flag(1465) )
            goto LABEL_661;
          goto LABEL_598;
        }
        if ( v111 >= 3 )
          return;
        result = t->child_done;
        if ( result == 1 )
        {
          set_string_dic(0, 12, 13);
          item_add(262157);
          flag_on(1465);
          t->child_done = 0;
          v112 = name2id("kaiwa07");
          make_kaiwawin(v112, 63, t);
          t->at<u8>(24) = 1;
          return;
        }
        if ( result < 100 )
          return;
      }
      goto LABEL_702;
    case 0x1E9:
      v113 = (s8)t->at<u8>(24);
      if ( v113 == 1 )
      {
        result = t->child_done;
        if ( result == 1 )
          goto LABEL_664;
        if ( result < 100 )
          return;
      }
      else
      {
        if ( v113 < 1 )
        {
          if ( v113 >= 0 )
          {
            t->child_done = 0;
            if ( check_flag(1466) )
            {
LABEL_598:
              v105 = name2id("kaiwa07");
              make_kaiwawin(v105, 65, t);
              t->at<u8>(24) = 1;
            }
            else
            {
LABEL_661:
              v114 = name2id("kaiwa07");
              make_kaiwawin(v114, 61, t);
              t->at<u8>(24) = 2;
            }
          }
          return;
        }
        if ( v113 >= 3 )
          return;
        result = t->child_done;
        if ( result == 1 )
        {
          set_string_dic(0, 12, 13);
          item_add(262157);
          flag_on(1466);
          t->child_done = 0;
          v115 = name2id("kaiwa07");
          make_kaiwawin(v115, 63, t);
          t->at<u8>(24) = 1;
          return;
        }
        if ( result < 100 )
          return;
      }
      goto LABEL_702;
    case 0x1EA:
      if ( t->at<u8>(24) != 1 )
      {
        if ( t->at<u8>(24) )
          return;
        if ( check_flag(1032) )
          goto LABEL_664;
        goto LABEL_697;
      }
      result = t->child_done;
      if ( result == 1 )
        goto LABEL_700;
      if ( result < 100 )
        return;
      goto LABEL_702;
    case 0x1EB:
      if ( t->at<u8>(24) != 1 )
      {
        if ( t->at<u8>(24) )
          return;
        if ( !check_flag(1033) )
          goto LABEL_697;
        goto LABEL_664;
      }
      result = t->child_done;
      if ( result == 1 )
        goto LABEL_700;
      if ( result < 100 )
        return;
      goto LABEL_702;
    case 0x1EC:
      if ( t->at<u8>(24) != 1 )
      {
        if ( t->at<u8>(24) )
          return;
        if ( !check_flag(1034) )
          goto LABEL_697;
        goto LABEL_664;
      }
      result = t->child_done;
      if ( result == 1 )
        goto LABEL_700;
      if ( result < 100 )
        return;
      goto LABEL_702;
    case 0x1ED:
      if ( t->at<u8>(24) != 1 )
      {
        if ( !t->at<u8>(24) )
        {
          if ( check_flag(1035) )
          {
LABEL_664:
            mem<u32>(t->at<u32>(12) + 16) = 1;
            return kill_task(t);
          }
          else
          {
LABEL_697:
            g_plMode = 2;
            g_plStep = 0;
            t->child_done = 0;
            v116 = name2id("kaiwa07");
            make_kaiwawin(v116, 35, t);
            ++t->at<u8>(24);
          }
        }
        return;
      }
      result = t->child_done;
      if ( result == 1 )
      {
LABEL_700:
        t->at<u8>(25) = -1;
        g_plMode = 0;
        g_plStep = 0;
        mem<u32>(t->at<u32>(12) + 16) = 1;
        return kill_task(t);
      }
      if ( result >= 100 )
        goto LABEL_702;
      return;
    default:
      return;
  }
}
