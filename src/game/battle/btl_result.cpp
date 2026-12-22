// btl_result.o: draft translation, see work/tools/dec2cpp.py.
#include "game/battle/battle.h"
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

// 8011E424 b_check_lv_up__Fi
s32 b_check_lv_up(s32 a1) {
    u32 v1 = 0;
    u32 v3 = 0;
    s32 v4 = 0;
    u32* v5 = nullptr;
    u32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    u32* v9 = nullptr;
    u32 v10 = 0;

  v1 = mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * a1 + 786));
  if ( v1 == 99 )
    return 0;
  v3 = 0;
  v4 = 0;
  if ( (s32)(v1 + 1) > 0 )
  {
    if ( (s32)(v1 + 1) > 8 )
    {
      v5 = P((gc<u8>(0x803282D8) + 4 * (495 * a1)));
      v6 = v1 >> 3;
      if ( (s32)(v1 - 7) > 0 )
      {
        do
        {
          v4 += 8;
          v7 = mem<u32>(v5 + (35));
          v8 = v3 + mem<u32>(v5) + mem<u32>(v5 + (5)) + mem<u32>(v5 + (10)) + mem<u32>(v5 + (15)) + mem<u32>(v5 + (20)) + mem<u32>(v5 + (25)) + mem<u32>(v5 + (30));
          v5 += 40;
          v3 = v8 + v7;
          --v6;
        }
        while ( v6 );
      }
    }
    v9 = P((gc<u8>(0x803282D8) + 4 * (495 * a1 + 5 * v4)));
    v10 = v1 + 1 - v4;
    if ( v4 < (s32)(v1 + 1) )
    {
      do
      {
        v3 += mem<u32>(v9);
        v9 += 5;
        --v10;
      }
      while ( v10 );
    }
  }
  return (v3 >> 31) + (mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * a1 + 788)) >= v3) + (mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * a1 + 788)) >> 31);
}

// 8011E538 disp_result_window__FP18BATTLE_RESULT_WORK
s32 disp_result_window(u8* a1) {
    s8 v4 = 0;
    s32 v5 = 0;
    s16 v6 = 0;
    s16 v7 = 0;
    s16 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    f64 v13 = 0;
    s32 v14 = 0;
    f64 v15 = 0;
    f64 v16 = 0;
    f64 v17 = 0;
    s16 v18 = 0;
    char* str__FPce = nullptr;
    s16 v20 = 0;
    s16 v21 = 0;
    char v22 = 0;
    char* v23 = nullptr;
    s16 v24 = 0;
    char v25 = 0;
    char* v26 = nullptr;
    s16 v27 = 0;
    char v28 = 0;
    char* v29 = nullptr;
    char v30 = 0;
    s32* v31 = nullptr;
    s16 v32 = 0;
    s16 v33 = 0;
    s32 v34 = 0;
    s16 v35 = 0;
    s16 i = 0;
    s32 v37 = 0;
    s32 v38 = 0;
    s16 v39 = 0;
    char* v40 = nullptr;
    char* v41 = nullptr;
    u64 v42 = 0;
    u64 v43 = 0;
    char* v44 = nullptr;
    s16 v45 = 0;
    char v46 = 0;
    s32* v48 = nullptr;
    f64 v49 = 0;
    s32 v50 = 0;
    s16 v51 = 0;
    s16 v52 = 0;
    s16 v53 = 0;
    s16 v54 = 0;
    s16 v55 = 0;
    s16 v56 = 0;
    s16 j = 0;
    s32 v58 = 0;
    u8* v59 = nullptr;
    char* v60 = nullptr;
    s16 v61 = 0;
    char v62 = 0;
    char* v63 = nullptr;
    s16 v64 = 0;
    char v65 = 0;
    char* v66 = nullptr;
    s16 v67 = 0;
    char v68 = 0;
    s32 v69 = 0;
    s32 v70 = 0;
    s32 v71 = 0;
    u32 v72 = 0;
    s32 v73 = 0;
    s32 v74 = 0;
    s32 result = 0;
    s16 v76 = 0;
    u64 v77 = 0;
    f64 v80 = 0;
    f64 v81 = 0;
    f64 v82 = 0;
    f64 v83 = 0;

  v4 = *a1;
  v5 = 1;
  v6 = 0;
  if ( v4 == 4 )
  {
    v14 = at<u32>(a1, 8);
    v81 = v14 ^ 0x80000000;
    v7 = 24;
    v15 = -33.2f;
    v16 = (f32)((f64)(s32)(((u32)(s64)(v81)) ^ 0x80000000));
    v17 = 660.0f;
    at<u32>(a1, 8) = P(v14 + 1);
    v8 = (s32)(f32)ppc_fmadds((f32)v15, (f32)v16, (f32)v17);
    v9 = (s32)(f32)ppc_fmadds((f32)v15, (f32)v16, (f32)v17);
    if ( v14 + 1 >= 10 )
    {
      at<u32>(a1, 8) = 0;
      ++*a1;
    }
    if ( mem<s32>(gc<u8>(0x804A3838)) )
      at<u16>(a1, 338) = 365;
    else
      at<u16>(a1, 338) = 366;
  }
  else if ( v4 >= 4 )
  {
    if ( v4 >= 7 )
    {
LABEL_42:
      v7 = 24;
      v8 = 328;
      v9 = set_loword(v9, 328);
      goto LABEL_43;
    }
    v7 = 24;
    v8 = 328;
    v9 = set_loword(v9, 328);
    if ( mem<s32>(gc<u8>(0x804A3838)) )
      at<u16>(a1, 338) = 365;
    else
      at<u16>(a1, 338) = 366;
  }
  else if ( v4 == 1 )
  {
    v10 = at<u32>(a1, 8);
    v80 = v10 ^ 0x80000000;
    v8 = 660;
    v11 = 32.4f;
    v9 = set_loword(v9, 660);
    v12 = (f32)((f64)(s32)(((u32)(s64)(v80)) ^ 0x80000000));
    v13 = -300.0f;
    at<u32>(a1, 8) = P(v10 + 1);
    v7 = (s32)(f32)ppc_fmadds((f32)v11, (f32)v12, (f32)v13);
    if ( v10 + 1 >= 10 )
    {
      at<u32>(a1, 8) = 0;
      ++*a1;
    }
    if ( at<u32>(a1, 16) || at<u32>(a1, 20) || mem<s32>(gc<u8>(0x804A3880)) )
    {
      if ( mem<s32>(gc<u8>(0x804A383C)) || mem<s32>(gc<u8>(0x804A3834)) || !mem<s32>(gc<u8>(0x804A3880)) )
      {
        if ( at<u16>(a1, 336) )
          at<u16>(a1, 338) = 369;
        else
          at<u16>(a1, 338) = 363;
      }
      else
      {
        at<u16>(a1, 338) = 370;
      }
    }
    else
    {
      at<u16>(a1, 338) = 364;
    }
  }
  else
  {
    if ( v4 < 1 )
    {
      if ( v4 >= 0 )
      {
        v7 = -300;
        v8 = 660;
        v9 = set_loword(v9, 660);
        set_string_num(13, mem<s32>(gc<u8>(0x804A3838)));
        set_string_num(22, mem<s32>(gc<u8>(0x804A3834)));
        set_string_num(23, mem<s32>(gc<u8>(0x804A383C)));
        v5 = (s8)a1[1] >= 2;
        goto LABEL_43;
      }
      goto LABEL_42;
    }
    v7 = 24;
    v8 = 660;
    v9 = set_loword(v9, 660);
    if ( mem<s32>(gc<u8>(0x804A383C)) || mem<s32>(gc<u8>(0x804A3834)) || mem<s32>(gc<u8>(0x804A3880)) )
    {
      if ( mem<s32>(gc<u8>(0x804A383C)) || mem<s32>(gc<u8>(0x804A3834)) || !mem<s32>(gc<u8>(0x804A3880)) )
      {
        if ( at<u16>(a1, 336) )
          at<u16>(a1, 338) = 369;
        else
          at<u16>(a1, 338) = 363;
      }
      else
      {
        at<u16>(a1, 338) = 370;
      }
    }
    else
    {
      at<u16>(a1, 338) = 364;
    }
  }
LABEL_43:
  if ( v5 )
  {
    disp_sprite(0, 0, 539, 0xFFFFFFFF, 18, 6, nullptr);
    disp_sprite(0, 0, 540, 0xFFFFFFFF, 18, 5, nullptr);
  }
  if ( at<u16>(a1, 336) )
    disp_sprite2(v7, 54, P((gc<u8>(0x803351E0) + 1 * (120))), 0xFFFFFFFF, 18, 5);
  else
    disp_sprite2(v7, 54, P((gc<u8>(0x803351E0) + 1 * (96))), 0xFFFFFFFF, 18, 5);
  v18 = v7;
  str__FPce = P((char*)make_str("%7d", at<u32>(a1, 20)));
  v20 = v7 + 188;
  v21 = v20;
  if ( str__FPce )
  {
    while ( 1 )
    {
      v22 = *str__FPce;
      if ( !*str__FPce )
        break;
      if ( v22 != 32 )
        disp_sprite(v21, 71, v22 + 47, 0xFFFFFFFF, 17, 4, nullptr);
      ++str__FPce;
      v21 += 11;
    }
  }
  v23 = P((char*)make_str("%7d", at<u32>(a1, 64)));
  v24 = v20;
  if ( v23 )
  {
    while ( 1 )
    {
      v25 = *v23;
      if ( !*v23 )
        break;
      if ( v25 != 32 )
        disp_sprite(v24, 91, v25 + 47, 0xFFFFFFFF, 17, 4, nullptr);
      ++v23;
      v24 += 11;
    }
  }
  if ( at<u16>(a1, 336) )
  {
    v26 = P((char*)make_str("%7d", at<u32>(a1, 16)));
    v27 = v20;
    if ( v26 )
    {
      while ( 1 )
      {
        v28 = *v26;
        if ( !*v26 )
          break;
        if ( v28 != 32 )
          disp_sprite(v27, 133, v28 + 47, 0xFFFFFFFF, 17, 4, nullptr);
        ++v26;
        v27 += 11;
      }
    }
    v29 = P((char*)make_str("%7d", at<u32>(a1, 60)));
    if ( v29 )
    {
      while ( 1 )
      {
        v30 = *v29;
        if ( !*v29 )
          break;
        if ( v30 != 32 )
          disp_sprite(v20, 153, v30 + 47, 0xFFFFFFFF, 17, 4, nullptr);
        ++v29;
        v20 += 11;
      }
    }
  }
  if ( mem<s32>(gc<u8>(0x804A3880)) )
  {
    v31 = P(&g_frameCount);
    v32 = v18 + 15;
    v33 = v18 + 267;
    v34 = 0;
    v35 = 199;
    for ( i = 143; ; i += 28 )
    {
      if ( v34 >= mem<s32>(gc<u8>(0x804A3880)) )
        goto LABEL_99;
      v37 = mem<s32>(v31 + (1545));
      v38 = v37 & 0xF0000;
      if ( (v37 & 0xF0000) == 0x20000 )
      {
        v39 = 5;
        goto LABEL_90;
      }
      if ( (v37 & 0xF0000u) >= 0x20000 )
      {
        if ( v38 != 0x40000 && (v37 & 0xF0000u) < 0x40000 && v38 == 196608 )
        {
          v39 = 11;
          goto LABEL_90;
        }
      }
      else
      {
        if ( v38 == 0x10000 )
        {
          v39 = 4;
          goto LABEL_90;
        }
        if ( (v37 & 0xF0000u) < 0x10000 && !v38 )
        {
          v39 = 3;
          goto LABEL_90;
        }
      }
      v39 = 12;
LABEL_90:
      if ( at<u16>(a1, 336) )
      {
        disp_dic2(v32, v35, v39, (s16)v37, 0, 255, 4, 24, 24);
        v40 = P((char*)make_str("%1d", mem<s32>(v31 + (1546))));
        print_number_font(v33, v35, P(v40), 0, 4);
      }
      else
      {
        disp_dic2(v32, i, v39, (s16)v37, 0, 255, 4, 24, 24);
        v41 = P((char*)make_str("%1d", mem<s32>(v31 + (1546))));
        print_number_font(v33, i, P(v41), 0, 4);
      }
      v31 += 2;
      v35 += 28;
      ++v34;
    }
  }
  if ( at<u16>(a1, 336) )
  {
    v42 = name2id("caption");
    disp_mes2(v18 + 15, 199, v42, 371, 0, 255, 4, 24, 24);
  }
  else
  {
    v43 = name2id("caption");
    disp_mes2(v18 + 15, 143, v43, 371, 0, 255, 4, 24, 24);
  }
LABEL_99:
  disp_sprite2(v9, 54, P((gc<u8>(0x803351E0) + 1 * (152))), 0xFFFFFFFF, 18, 5);
  v44 = P((char*)make_str("%6d", (s32)at<f32>(a1, 24)));
  v45 = v9 + 192;
  if ( v44 )
  {
    while ( 1 )
    {
      v46 = *v44;
      if ( !*v44 )
        break;
      if ( v46 != 32 )
        disp_sprite(v45, 67, v46 + 47, 0xFFFFFFFF, 17, 4, nullptr);
      ++v44;
      v45 += 11;
    }
  }
  v48 = P(&g_frameCount);
  v49 = 160.0f;
  v50 = 0;
  v51 = 96;
  v52 = 120;
  v53 = 118;
  v54 = 125;
  v55 = 122;
  v56 = 110;
  for ( j = 99; ; j += 48 )
  {
    result = (s32)&g_frameCount;
    if ( v50 >= mem<u8>(gc<u8>(0x804A3294)) )
      break;
    v58 = mem<s8>(reinterpret_cast<u8*>(v48) + 4661);
    if ( v50 >= 3 )
      disp_sprite2(v8, v51, P((gc<u8>(0x803351E0) + 1 * (48))), 0xFFFFFFFF, 18, 5);
    else
      disp_sprite2(v8, v51, P((gc<u8>(0x803351E0))), 0xFFFFFFFF, 18, 5);
    v59 = P(&a1[4 * v58]);
    v60 = P((char*)make_str("%2d", at<u32>(v59, 124)));
    v61 = v8 + 43;
    if ( v60 )
    {
      while ( 1 )
      {
        v62 = *v60;
        if ( !*v60 )
          break;
        if ( v62 != 32 )
          disp_sprite(v61, j, v62 + 47, 0xFFFFFFFF, 17, 4, nullptr);
        ++v60;
        v61 += 11;
      }
    }
    v63 = P((char*)make_str("%4d", at<u32>(v59, 152)));
    v64 = v8 + 122;
    if ( v63 )
    {
      while ( 1 )
      {
        v65 = *v63;
        if ( !*v63 )
          break;
        if ( v65 != 32 )
          disp_sprite(v64, j, v65 + 47, 0xFFFFFFFF, 17, 4, nullptr);
        ++v63;
        v64 += 11;
      }
    }
    v66 = P((char*)make_str("%4d", at<u32>(v59, 180)));
    v67 = v8 + 210;
    if ( v66 )
    {
      while ( 1 )
      {
        v68 = *v66;
        if ( !*v66 )
          break;
        if ( v68 != 32 )
          disp_sprite(v67, j, v68 + 47, 0xFFFFFFFF, 17, 4, nullptr);
        ++v66;
        v67 += 11;
      }
    }
    switch ( v58 )
    {
      case 0:
        v6 = 10;
        break;
      case 1:
        v6 = 7;
        break;
      case 2:
        v6 = 2;
        break;
      case 3:
        v6 = 8;
        break;
      case 4:
        v6 = 7;
        break;
      case 5:
        v6 = 6;
        break;
      case 6:
        v6 = 10;
        break;
      default:
        break;
    }
    if ( v58 == 2 )
      disp_sprite(v8 + v6, v52, 90, 0xFFFFFFFF, 18, 4, nullptr);
    else
      disp_sprite(v8 + v6, v53, v58 + 88, 0xFFFFFFFF, 18, 4, nullptr);
    v69 = at<u32>(a1, 228);
    v70 = mem<s32>(gc<u8>(0x803282D8) + 4 * (495 * v58 + 5 * at<u32>(v59, 124)));
    v71 = at<u32>(v59, 96) - v70;
    v72 = v70 ^ 0x80000000;
    v73 = (s32)(f32)((f32)v49 * (f32)((f32)(at<f32>(v59, 68) - (f32)((f64)(s32)(v71))) / (f32)((f64)(s32)((v72) ^ 0x80000000))));
    if ( v69 )
    {
      v82 = v69 ^ 0x80000000;
      v83 = (s16)v73 ^ 0x80000000;
      v73 = (s32)(f32)ppc_fmadds((f32)((f32)v49 * (f32)(1.0f / (f32)((f64)(s32)((v72) ^ 0x80000000)))), (f32)((f32)((f64)(s32)(at<u32>(a1, 240))) / (f32)((f64)(s32)(((u32)(s64)(v82)) ^ 0x80000000))), (f32)((f64)(s32)(((u32)(s64)(v83)) ^ 0x80000000)));
    }
    if ( (s16)v73 > 160 )
      v73 = set_loword(v73, 160);
    disp_panel(v8 + 117, v55, v8 + 117 + v73, v54, 0xFFFF00FF, 18, 4);
    v74 = at<u32>(v59, 272);
    if ( v74 != -1 )
    {
      if ( at<u32>(v59, 300) )
      {
        at<u32>(v59, 272) = P(v74 + 1);
        if ( v74 + 1 < 10 )
        {
          if ( at<u16>(a1, 340) )
            at<u16>(a1, 338) = 367;
          else
            at<u16>(a1, 338) = 0;
        }
        else
        {
          at<u32>(v59, 272) = -1;
          at<u32>(v59, 272) = 0;
          --at<u32>(v59, 300);
          at<u16>(a1, 338) = 367;
          Se_On(0, 441, 0);
        }
      }
      else
      {
        at<u32>(v59, 272) = P(v74 + 1);
        if ( v74 + 1 < 30 )
        {
          if ( at<u16>(a1, 340) )
            at<u16>(a1, 338) = 367;
          else
            at<u16>(a1, 338) = 0;
        }
        else
        {
          at<u32>(v59, 272) = -1;
          at<u16>(a1, 338) = 367;
        }
      }
      disp_sprite(v8 + 147, v56, 460, 0xFFFFFFFF, 17, 2, nullptr);
    }
    v48 = P((s32*)((char*)v48 + 1));
    v51 += 48;
    v52 += 48;
    v53 += 48;
    v54 += 48;
    v55 += 48;
    v56 += 48;
    ++v50;
  }
  v76 = at<u16>(a1, 338);
  if ( v76 )
  {
    v77 = name2id("caption");
    disp_mes2(32, 20, v77, v76, 0, 255, 4, 24, 24);
  }
  return result;
}

// 8011F328 battle_result__FP7task_st
void battle_result(task_st* t) {
    s32 v4 = 0;
    u8* v5 = nullptr;
    s16 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v10 = 0;
    s32* v11 = nullptr;
    s32 v12 = 0;
    u8* v13 = nullptr;
    s32* v15 = nullptr;
    s32 v16 = 0;
    s32 v17 = 0;
    char v18 = 0;
    s32* v19 = nullptr;
    u8* v20 = nullptr;
    u32* v21 = nullptr;
    s32 v22 = 0;
    f64 v24 = 0;
    s32* v25 = nullptr;
    s32 i = 0;
    char v27 = 0;
    s32 v28 = 0;
    u32 v29 = 0;
    s32* v30 = nullptr;
    s32 v31 = 0;
    char* v32 = nullptr;
    s32 v33 = 0;
    char* v34 = nullptr;
    s32* v35 = nullptr;
    s32 j = 0;
    s32 v37 = 0;
    s32* v38 = nullptr;
    s32* v39 = nullptr;
    u32 v40 = 0;
    s32 v41 = 0;
    s32 v42 = 0;
    s32 v43 = 0;
    u32* v44 = nullptr;
    u32 v45 = 0;
    s32 v46 = 0;
    s32 v47 = 0;
    u32* v48 = nullptr;
    u32 v49 = 0;
    s32 v50 = 0;
    s32 v51 = 0;
    s32 v52 = 0;
    s32 v53 = 0;
    f64 v54 = 0;
    s32 v55 = 0;
    s32 v56 = 0;
    s32 v57 = 0;
    s32 v58 = 0;
    s32 v59 = 0;
    s32 v60 = 0;
    bool v61 = 0;
    s32 v62 = 0;
    s32 v63 = 0;
    s32 v64 = 0;
    bool v65 = 0;
    s32 v66 = 0;
    f64 v67 = 0;
    f64 v68 = 0;
    s32 v69 = 0;
    f64 v71 = 0;
    s32* v72 = nullptr;
    s32 k = 0;
    char v74 = 0;
    u32 v75 = 0;
    u8* v76 = nullptr;
    s32* v77 = nullptr;
    u32* v78 = nullptr;
    s32 v79 = 0;
    s32 v80 = 0;
    s32 v81 = 0;
    u32* v82 = nullptr;
    s32 v83 = 0;
    u32 v84 = 0;
    s32 v85 = 0;
    s32 v86 = 0;
    s32 v87 = 0;
    u32* v88 = nullptr;
    u32 v89 = 0;
    s32 v90 = 0;
    s32 v91 = 0;
    u32* v92 = nullptr;
    s32 v93 = 0;
    s32* v94 = nullptr;
    s32 v95 = 0;
    s32 v96 = 0;
    u8* v97 = nullptr;
    s32* v98 = nullptr;
    s32 v99 = 0;
    s32* v100 = nullptr;
    s32 m = 0;
    char v103 = 0;
    s32 v104 = 0;
    s32* v105 = nullptr;
    u8* v106 = nullptr;
    s32* v107 = nullptr;
    u32* v108 = nullptr;
    s32 v109 = 0;
    s32* v110 = nullptr;
    s32 v111 = 0;
    u8* v112 = nullptr;
    s32 v113 = 0;
    s32 v114 = 0;
    s32 v115 = 0;
    s32* v116 = nullptr;
    s32 v117 = 0;
    char* v118 = nullptr;
    u16* v119 = nullptr;
    s32 v120 = 0;
    u64 v121 = 0;
    s32 v122 = 0;
    s32 v123 = 0;
    s32 v124 = 0;
    s32 result = 0;
    f64 v128 = 0;
    f64 v129 = 0;
    f64 v130 = 0;
    f64 v131 = 0;
    f64 v132 = 0;
    f64 v133 = 0;
    f64 v134 = 0;
    f64 v135 = 0;
    f64 v136 = 0;
    f64 v137 = 0;
    f64 v138 = 0;
    s32 v139 = 0;

  const PartyResults fightersOnly;  // port: fighters in battle
  v4 = 0;
  v5 = P(&t->at<u8>(24));
  v6 = 0;
  v7 = t->at<u8>(24);
  switch ( v7 )
  {
    case 0u:
      v8 = (s8)t->at<u8>(25);
      if ( v8 == 2 )
      {
        if ( !check_fade() )
        {
          if ( G<s32>(0x805ABE08) != -1 )
            b_stream_start(G<s32>(0x805ABE08));
          ++v5[1];
        }
      }
      else if ( v8 >= 2 )
      {
        if ( v8 < 4 )
        {
          v56 = t->at<u32>(32) + 1;
          t->at<u32>(32) = P(v56);
          if ( v56 >= 30 )
          {
            t->at<u32>(32) = 0;
            t->at<u8>(25) = 0;
            ++*v5;
          }
        }
      }
      else if ( t->at<u8>(25) )
      {
        if ( v8 >= 0 )
        {
          v55 = t->at<u32>(32);
          at<u32>(v5, 8) = P(v55 + 1);
          if ( v55 + 1 >= 20 )
          {
            if ( G<s32>(0x805ABE08) != -1 )
              Stream_Stop_All();
            set_fade_in();
            ++v5[1];
          }
        }
      }
      else
      {
        t->at<u32>(40) = P(mem<s32>(gc<u8>(0x804A383C)));
        v128 = mem<s32>(gc<u8>(0x804A3838)) ^ 0x80000000;
        t->at<f32>(48) = (f64)(s32)(((u32)(s64)(v128)) ^ 0x80000000);
        t->at<u32>(44) = P(mem<s32>(gc<u8>(0x804A3834)));
        t->at<u32>(52) = P(mem<s32>(gc<u8>(0x804A3838)));
        G<s32>(0x804A2A78) += mem<s32>(gc<u8>(0x804A3834));
        if ( G<s32>(0x804A2A78) >= 99999999 )
          G<s32>(0x804A2A78) = 99999999;
        v10 = 0;
        v11 = P(&g_frameCount);
        while ( v10 < mem<u8>(gc<u8>(0x804A3294)) )
        {
          v12 = mem<s8>(reinterpret_cast<u8*>(v11) + 4661);
          v13 = P(&v5[4 * v12]);
          at<u32>(v13, 272) = -1;
          at<u32>(v13, 300) = 0;
          if ( v12 == 5 )
            t->at<u16>(360) = 1;
          v11 = P((s32*)((char*)v11 + 1));
          ++v10;
        }
        t->at<u16>(364) = 1;
        v15 = P(&g_frameCount);
        v16 = 0;
        t->at<u32>(84) = P(mem<s32>(gc<u8>(0x804A2C98)));
        t->at<u32>(88) = P(mem<s32>(gc<u8>(0x804A2C94)));
        while ( v16 < mem<u8>(gc<u8>(0x804A3294)) )
        {
          v17 = 0;
          v18 = mem<u8>(reinterpret_cast<u8*>(v15) + 4661);
          v19 = P(&(&g_frameCount)[53 * v18]);
          v20 = P(&v5[4 * v18]);
          v129 = mem<s32>(v19 + (788)) ^ 0x80000000;
          v21 = P((gc<u8>(0x803282D8) + 4 * (495 * v18)));
          at<f32>(v20, 68) = (f64)(s32)(((u32)(s64)(v129)) ^ 0x80000000);
          at<u32>(v20, 124) = P(mem<s32>(v19 + (786)));
          at<u32>(v20, 152) = P(mem<s32>(v19 + (789)));
          at<u32>(v20, 180) = P(mem<s32>(v19 + (791)));
          at<u32>(v20, 96) = 0;
          while ( v17 < (s32)(at<u32>(v20, 124) + 1) )
          {
            ++v17;
            v22 = at<u32>(v20, 96) + mem<u32>(v21);
            v21 += 5;
            at<u32>(v20, 96) = P(v22);
          }
          v15 = P((s32*)((char*)v15 + 1));
          ++v16;
        }
        mem<s32>(gc<u8>(0x804A2C98)) += t->at<u32>(40);
        if ( mem<s32>(gc<u8>(0x804A2C98)) > 9999999 )
          mem<s32>(gc<u8>(0x804A2C98)) = 9999999;
        mem<s32>(gc<u8>(0x804A2C94)) += t->at<u32>(44);
        if ( mem<s32>(gc<u8>(0x804A2C94)) > 9999999 )
          mem<s32>(gc<u8>(0x804A2C94)) = 9999999;
        v24 = 100.0f;
        v25 = P(&g_frameCount);
        for ( i = 0; i < mem<u8>(gc<u8>(0x804A3294)); ++i )
        {
          v27 = mem<u8>(reinterpret_cast<u8*>(v25) + 4661);
          v28 = 100;
          v29 = 4 * v27;
          v130 = mem<s32>(gc<u8>(0x804A2060) + 4 * (v29 / 4 + 1529)) ^ 0x80000000;
          v30 = P(&(&g_frameCount)[53 * v27]);
          mem<u32>(&v5[v29 + 32]) = (s32)(f32)((f32)(at<f32>(v5, 24) * (f32)((f64)(s32)(((u32)(s64)(v130)) ^ 0x80000000))) / (f32)v24);
          if ( mem<u16>(reinterpret_cast<u8*>(v30) + 3336) == 80 )
            v28 = mem<s32>(gc<u8>(0x80325F5C)) + 100;
          v31 = mem<s16>(reinterpret_cast<u8*>(v30) + 3338);
          v32 = P((char*)v30 + 2);
          if ( v31 == 80 )
            v28 += mem<s32>(gc<u8>(0x80325F5C));
          v33 = mem<s16>(reinterpret_cast<u8*>(v32) + 3338);
          v34 = P(v32 + 2);
          if ( v33 == 80 )
            v28 += mem<s32>(gc<u8>(0x80325F5C));
          if ( mem<u16>(reinterpret_cast<u8*>(v34) + 3338) == 80 )
            v28 += mem<s32>(gc<u8>(0x80325F5C));
          v25 = P((s32*)((char*)v25 + 1));
          mem<u32>(&v5[v29 + 32]) = mem<u32>(&v5[v29 + 32]) * v28 / 100;
        }
        v35 = P(&g_frameCount);
        for ( j = 0; j < mem<u8>(gc<u8>(0x804A3294)); ++j )
        {
          v37 = mem<s8>(reinterpret_cast<u8*>(v35) + 4661);
          v38 = P((gc<u8>(0x804A2CB0) + 4 * (53 * v37)));
          mem<s32>(v38) += mem<u32>(&v5[4 * v37 + 32]);
          mem<s32>(v38) = P(b_max_counter_check(mem<s32>(v38)));
          v39 = P((gc<u8>(0x804A2CA8) + 4 * (53 * v37)));
          while ( 1 )
          {
            v40 = mem<s32>(v39);
            if ( mem<s32>(v39) == 99 )
            {
              v41 = 0;
            }
            else
            {
              v42 = 0;
              v43 = 0;
              if ( (s32)(v40 + 1) > 0 )
              {
                if ( (s32)(v40 + 1) > 8 )
                {
                  v44 = P((gc<u8>(0x803282D8) + 4 * (495 * v37)));
                  v45 = v40 >> 3;
                  if ( (s32)(v40 - 7) > 0 )
                  {
                    do
                    {
                      v43 += 8;
                      v46 = mem<u32>(v44 + (35));
                      v47 = v42 + mem<u32>(v44) + mem<u32>(v44 + (5)) + mem<u32>(v44 + (10)) + mem<u32>(v44 + (15)) + mem<u32>(v44 + (20)) + mem<u32>(v44 + (25)) + mem<u32>(v44 + (30));
                      v44 += 40;
                      v42 = v47 + v46;
                      --v45;
                    }
                    while ( v45 );
                  }
                }
                v48 = P((gc<u8>(0x803282D8) + 4 * (495 * v37 + 5 * v43)));
                v49 = v40 + 1 - v43;
                if ( v43 < (s32)(v40 + 1) )
                {
                  do
                  {
                    ++v43;
                    v42 += mem<u32>(v48);
                    v48 += 5;
                    --v49;
                  }
                  while ( v49 );
                }
              }
              v41 = mem<s32>(v38) >= v42;
            }
            if ( !v41 )
              break;
            pl_lvup(v37, v40 + 1);
          }
          v35 = P((s32*)((char*)v35 + 1));
        }
        v50 = at<u32>(v5, 20);
        if ( !v50 )
        {
          at<u32>(v5, 212) = 0;
          at<u32>(v5, 224) = 59;
        }
        if ( v50 <= 30 )
        {
          at<u32>(v5, 212) = 1;
          at<u32>(v5, 224) = P(30 / v50);
        }
        else
        {
          v132 = v50 ^ 0x80000000;
          v51 = (s32)(f32)((f32)((f64)(s32)(((u32)(s64)(v132)) ^ 0x80000000)) / 60.0f);
          if ( v51 < 1 )
            v51 = 1;
          at<u32>(v5, 212) = P(v51);
          at<u32>(v5, 224) = 0;
        }
        v52 = at<u32>(v5, 16);
        if ( !v52 )
        {
          at<u32>(v5, 208) = 0;
          at<u32>(v5, 220) = 59;
        }
        if ( v52 <= 30 )
        {
          at<u32>(v5, 208) = 1;
          at<u32>(v5, 220) = P(30 / v52);
        }
        else
        {
          v133 = v52 ^ 0x80000000;
          v53 = (s32)(f32)((f32)((f64)(s32)(((u32)(s64)(v133)) ^ 0x80000000)) / 60.0f);
          if ( v53 < 1 )
            v53 = 1;
          at<u32>(v5, 208) = P(v53);
          at<u32>(v5, 220) = 0;
        }
        v139 = (s32)at<f32>(v5, 24);
        if ( v139 >= 30 )
        {
          if ( v139 >= 120 )
          {
            v135 = v139 ^ 0x80000000;
            v54 = (f32)((f32)((f64)(s32)(((u32)(s64)(v135)) ^ 0x80000000)) / 120.0f);
          }
          else
          {
            v54 = 1.0f;
          }
        }
        else
        {
          v134 = v139 ^ 0x80000000;
          v54 = (f32)((f32)((f64)(s32)(((u32)(s64)(v134)) ^ 0x80000000)) / 30.0f);
        }
        at<f32>(v5, 216) = v54;
        at<u32>(v5, 332) = 255;
        ++v5[1];
      }
      goto LABEL_202;
    case 2u:
      v57 = t->at<u32>(32) + 1;
      t->at<u32>(32) = P(v57);
      if ( v57 > 30 )
      {
        v58 = t->at<u32>(260) + 1;
        at<u32>(v5, 236) = P(v58);
        if ( v58 >= (s32)(at<u32>(v5, 224)) )
        {
          at<u32>(v5, 236) = 0;
          v59 = at<u32>(v5, 64) + at<u32>(v5, 212);
          at<u32>(v5, 64) = P(v59);
          if ( v59 >= mem<s32>(gc<u8>(0x804A2C94)) )
          {
            at<u32>(v5, 64) = P(mem<s32>(gc<u8>(0x804A2C94)));
            v6 = 1;
          }
          v60 = at<u32>(v5, 212);
          v61 = (s32)(at<u32>(v5, 20) - v60) > 0;
          at<u32>(v5, 20) -= v60;
          if ( !v61 )
            at<u32>(v5, 20) = 0;
          if ( at<u32>(v5, 20) )
            Se_On(0, 601, 0);
        }
        v62 = at<u32>(v5, 232) + 1;
        at<u32>(v5, 232) = P(v62);
        if ( v62 >= (s32)(at<u32>(v5, 220)) )
        {
          at<u32>(v5, 232) = 0;
          v63 = at<u32>(v5, 60) + at<u32>(v5, 208);
          at<u32>(v5, 60) = P(v63);
          if ( v63 >= mem<s32>(gc<u8>(0x804A2C98)) )
          {
            at<u32>(v5, 60) = P(mem<s32>(gc<u8>(0x804A2C98)));
            if ( v6 )
              ++*v5;
          }
          v64 = at<u32>(v5, 208);
          v65 = (s32)(at<u32>(v5, 16) - v64) > 0;
          at<u32>(v5, 16) -= v64;
          if ( !v65 )
            at<u32>(v5, 16) = 0;
          if ( at<u32>(v5, 16) )
            Se_On(0, 601, 0);
        }
        if ( (g_pad[0].trig & 0x100) != 0 )
          ++*v5;
      }
      goto LABEL_202;
    case 3u:
      t->at<u32>(88) = P(mem<s32>(gc<u8>(0x804A2C94)));
      t->at<u32>(84) = P(mem<s32>(gc<u8>(0x804A2C98)));
      t->at<u32>(44) = 0;
      t->at<u32>(40) = 0;
      if ( (g_pad[0].trig & 0x100) != 0 )
      {
        t->at<u32>(32) = 0;
        ++*v5;
      }
      goto LABEL_202;
    case 5u:
      v66 = t->at<u32>(32) + 1;
      t->at<u32>(32) = P(v66);
      if ( v66 > 30 )
      {
        v67 = 0.0f;
        t->at<u32>(264) = 0;
        v68 = (f32)(t->at<f32>(48) - t->at<f32>(240));
        t->at<f32>(48) = t->at<f32>(48) - t->at<f32>(240);
        if ( v68 <= v67 )
        {
          t->at<f32>(48) = v67;
          ++*v5;
        }
        v69 = (s32)t->at<f32>(48);
        if ( v69 != t->at<u32>(52) )
        {
          Se_On(0, 601, 0);
          at<u32>(v5, 28) = P(v69);
        }
        v71 = 100.0f;
        v72 = P(&g_frameCount);
        for ( k = 0; k < mem<u8>(gc<u8>(0x804A3294)); ++k )
        {
          v74 = mem<u8>(reinterpret_cast<u8*>(v72) + 4661);
          v75 = 4 * v74;
          v76 = P(&v5[v75]);
          v136 = mem<s32>(gc<u8>(0x804A2060) + 4 * (v75 / 4 + 1529)) ^ 0x80000000;
          v77 = P((gc<u8>(0x804A2CB0) + 4 * (53 * v74)));
          mem<f32>(&v5[v75 + 68]) = mem<f32>(&v5[v75 + 68]) + (f32)((f32)(at<f32>(v5, 216) * (f32)((f64)(s32)(((u32)(s64)(v136)) ^ 0x80000000))) / (f32)v71);
          v131 = mem<s32>(v77) ^ 0x80000000;
          if ( mem<f32>(&v5[v75 + 68]) > (f64)(f32)((f64)(s32)(((u32)(s64)(v131)) ^ 0x80000000)) )
            at<f32>(v76, 68) = (f64)(s32)(mem<s32>(v77));
          if ( *v5 == 6 )
          {
            v137 = mem<s32>(v77) ^ 0x80000000;
            at<f32>(v76, 68) = (f64)(s32)(((u32)(s64)(v137)) ^ 0x80000000);
          }
          v78 = P((gc<u8>(0x803282D8) + 4 * (495 * v74)));
          while ( 1 )
          {
            v84 = at<u32>(v76, 124);
            if ( v84 == 99 )
            {
              v85 = 0;
            }
            else
            {
              v86 = 0;
              v87 = 0;
              if ( (s32)(v84 + 1) > 0 )
              {
                if ( (s32)(v84 + 1) > 8 )
                {
                  v88 = P(v78);
                  v89 = v84 >> 3;
                  if ( (s32)(v84 - 7) > 0 )
                  {
                    do
                    {
                      v87 += 8;
                      v90 = mem<u32>(v88 + (35));
                      v91 = v86 + mem<u32>(v88) + mem<u32>(v88 + (5)) + mem<u32>(v88 + (10)) + mem<u32>(v88 + (15)) + mem<u32>(v88 + (20)) + mem<u32>(v88 + (25)) + mem<u32>(v88 + (30));
                      v88 += 40;
                      v86 = v91 + v90;
                      --v89;
                    }
                    while ( v89 );
                  }
                }
                v92 = P((v78 + (5 * v87)));
                v93 = v84 + 1 - v87;
                if ( v87 < (s32)(v84 + 1) )
                {
                  do
                  {
                    ++v87;
                    v86 += mem<u32>(v92);
                    v92 += 5;
                    --v93;
                  }
                  while ( v93 );
                }
              }
              v85 = (s32)at<f32>(v76, 68) >= v86;
            }
            if ( !v85 )
              break;
            v79 = at<u32>(v76, 124) + 1;
            at<u32>(v76, 124) = P(v79);
            if ( v79 > 99 )
              at<u32>(v76, 124) = 99;
            v80 = at<u32>(v76, 180) + shiword(P(mem<u32>(v78 + (5 * at<u32>(v76, 124) - 4))));
            at<u32>(v76, 180) = P(v80);
            if ( v80 > 9999 )
              at<u32>(v76, 180) = 9999;
            v81 = 0;
            v82 = P(v78);
            at<u32>(v76, 152) = P(at<u32>(v76, 180));
            at<u32>(v76, 96) = 0;
            while ( v81 < (s32)(at<u32>(v76, 124) + 1) )
            {
              ++v81;
              v83 = at<u32>(v76, 96) + mem<u32>(v82);
              v82 += 5;
              at<u32>(v76, 96) = P(v83);
            }
            if ( at<u32>(v76, 272) == -1 )
              at<u32>(v76, 272) = 0;
            else
              ++at<u32>(v76, 300);
            Se_On(0, 441, 0);
          }
          v72 = P((s32*)((char*)v72 + 1));
        }
        if ( (g_pad[0].trig & 0x100) != 0 )
        {
          v94 = P(&g_frameCount);
          v95 = 0;
          ++*v5;
          while ( v95 < mem<u8>(gc<u8>(0x804A3294)) )
          {
            v96 = mem<s8>(reinterpret_cast<u8*>(v94) + 4661);
            v97 = P(&v5[4 * v96]);
            v98 = P((gc<u8>(0x804A2CA8) + 4 * (53 * v96)));
            if ( mem<s32>(v98) != at<u32>(v97, 124) )
            {
              if ( at<u32>(v97, 272) == -1 )
              {
                at<u32>(v97, 272) = 0;
                at<u32>(v97, 300) = P(mem<s32>(v98) - at<u32>(v97, 124) + at<u32>(v97, 300) - 1);
                Se_On(0, 441, 0);
              }
              else
              {
                at<u32>(v97, 300) += mem<s32>(v98) - at<u32>(v97, 124);
              }
            }
            v94 = P((s32*)((char*)v94 + 1));
            ++v95;
          }
        }
      }
      goto LABEL_202;
    case 6u:
      v99 = (s8)t->at<u8>(25);
      if ( v99 == 2 )
      {
        v113 = t->at<u32>(32) + 1;
        t->at<u32>(32) = P(v113);
        if ( v113 >= 30 )
        {
          t->at<u32>(32) = 0;
          ++t->at<u8>(25);
        }
      }
      else if ( v99 >= 2 )
      {
        if ( v99 < 4 && (g_pad[0].trig & 0x100) != 0 )
        {
          t->at<u8>(25) = 0;
          t->at<u32>(32) = 0;
          ++*v5;
        }
      }
      else if ( t->at<u8>(25) )
      {
        if ( v99 >= 0 )
        {
          v110 = P(&g_frameCount);
          v111 = mem<u8>(gc<u8>(0x804A3294));
          if ( mem<u8>(gc<u8>(0x804A3294)) > 0 )
          {
            do
            {
              v112 = P(&v5[4 * mem<s8>(reinterpret_cast<u8*>(v110) + 4661)]);
              v4 += at<u32>(v112, 300);
              if ( at<u32>(v112, 272) != -1 )
                v4 = 1;
              v110 = P((s32*)((char*)v110 + 1));
              --v111;
            }
            while ( v111 );
          }
          at<u16>(v5, 340) = P(v4);
          if ( !v4 )
          {
            at<u32>(v5, 8) = 0;
            ++v5[1];
          }
        }
      }
      else
      {
        t->at<f32>(48) = 0.0f;
        v100 = P(&g_frameCount);
        for ( m = 0; m < mem<u8>(gc<u8>(0x804A3294)); ++m )
        {
          v103 = mem<u8>(reinterpret_cast<u8*>(v100) + 4661);
          v104 = 0;
          v105 = P(&(&g_frameCount)[53 * v103]);
          v106 = P(&v5[4 * v103]);
          v107 = P((gc<u8>(0x804A2CA8) + 4 * (53 * v103)));
          at<u32>(v106, 124) = P(mem<s32>(v105 + (786)));
          v108 = P((gc<u8>(0x803282D8) + 4 * (495 * v103)));
          at<u32>(v106, 152) = P(mem<s32>(v105 + (789)));
          at<u32>(v106, 180) = P(mem<s32>(v105 + (791)));
          v138 = mem<s32>(v105 + (788)) ^ 0x80000000;
          at<f32>(v106, 68) = (f64)(s32)(((u32)(s64)(v138)) ^ 0x80000000);
          at<u32>(v106, 96) = 0;
          while ( v104 < mem<s32>(v107) + 1 )
          {
            ++v104;
            v109 = at<u32>(v106, 96) + mem<u32>(v108);
            v108 += 5;
            at<u32>(v106, 96) = P(v109);
          }
          v100 = P((s32*)((char*)v100 + 1));
        }
        ++t->at<u8>(25);
      }
      goto LABEL_202;
    case 7u:
      v114 = (s8)t->at<u8>(25);
      if ( v114 == 2 )
      {
        if ( t->child_done )
        {
          v122 = t->at<u32>(352);
          at<u32>(v5, 328) = P(v122 - 1);
          if ( v122 - 1 <= 0 )
            ++v5[1];
          else
            --v5[1];
        }
      }
      else if ( v114 >= 2 )
      {
        if ( v114 < 4 && (g_pad[0].trig & 0x100) != 0 )
        {
          *v5 = v7 + 1;
          t->at<u8>(25) = 0;
        }
      }
      else if ( t->at<u8>(25) )
      {
        if ( v114 >= 0 )
        {
          set_string_dic(4, 0, mem<s32>(gc<u8>(0x804A2060) + 4 * (mem<s32>(gc<u8>(0x804A3860)) - t->at<u32>(352) + 1537)));
          t->child_done = 0;
          v121 = name2id("caption");
          make_kaiwawin2(v121, 368, P(t), 2);
          ++v5[1];
        }
      }
      else
      {
        v115 = 0;
        mem<s32>(gc<u8>(0x804A3860)) = 0;
        v116 = P(&g_frameCount);
        while ( v115 < mem<u8>(gc<u8>(0x804A3294)) )
        {
          v117 = mem<s8>(reinterpret_cast<u8*>(v116) + 4661);
          v118 = P((char*)&g_frameCount + 2 * v117);
          v119 = P(v118 + 4642);
          if ( mem<u16>(reinterpret_cast<u8*>(v118) + 4642) )
          {
            mem<s32>(gc<u8>(0x804A2060) + 4 * (mem<s32>(gc<u8>(0x804A3860))++ + 1537)) = P(v117);
            mem<u16>(reinterpret_cast<u8*>(v118) + 4628) |= mem<u16>(v119);
            mem<u16>(v119) = 0;
          }
          v116 = P((s32*)((char*)v116 + 1));
          ++v115;
        }
        v120 = mem<s32>(gc<u8>(0x804A3860));
        t->at<u32>(352) = P(mem<s32>(gc<u8>(0x804A3860)));
        if ( v120 )
        {
          ++t->at<u8>(25);
        }
        else
        {
          t->at<u8>(25) = 0;
          ++*v5;
        }
      }
      goto LABEL_202;
    case 8u:
      v123 = (s8)t->at<u8>(25);
      if ( v123 == 1 )
      {
        if ( !check_fade() )
        {
          at<u32>(v5, 8) = 0;
          ++v5[1];
        }
      }
      else if ( v123 >= 1 )
      {
        if ( v123 < 3 )
        {
          v124 = t->at<u32>(32) + 1;
          t->at<u32>(32) = P(v124);
          if ( v124 >= 10 )
          {
            g_word2090 = 0;
            kill_task(P(t));
            goto LABEL_203;
          }
        }
      }
      else if ( v123 >= 0 )
      {
        set_fade_out();
        ++v5[1];
      }
LABEL_202:
      result = disp_result_window(P(v5));
LABEL_203:
      return;
    default:
      goto LABEL_202;
  }
}

// 80120424 make_result__FP7task_st
void make_result(task_st* t) {
    s32 result = 0;
    s32 v2 = 0;
    s32* v3 = nullptr;
    s32 i = 0;

  difficulty_results();  // port: difficulty
  b_make_task(battle_result, P(t), 0x242B0000u);
  cheat_results();  // port: cheats
  g_word2090 = 1;
  mem<s32>(gc<u8>(0x804A380C)) += mem<s32>(gc<u8>(0x804A3838));
  mem<s32>(gc<u8>(0x804A380C)) = P(b_max_counter_check(mem<s32>(gc<u8>(0x804A380C))));
  if ( mem<s32>(gc<u8>(0x804A380C)) >= 10000 )
    check_target_data(15);
  if ( mem<s32>(gc<u8>(0x804A380C)) >= 100000 )
    check_target_data(16);
  result = (s32)&G<u8>(0x804A0000);
  v2 = 0;
  v3 = P(&g_frameCount);
  while ( v2 < mem<s32>(gc<u8>(0x804A3880)) )
  {
    for ( i = 0; i < mem<s32>(v3 + (1546)); ++i )
      result = item_add(mem<s32>(v3 + (1545)));
    v3 += 2;
    ++v2;
  }
  return;
}
