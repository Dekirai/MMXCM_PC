// memcard.o: draft translation, see work/tools/dec2cpp.py.
#include "game/menu/menu.h"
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

// 800AF88C disp_mc__FP7task_stl
s32 disp_mc(task_st* t, s32 a2) {
    alignas(8) u8 frame_[4208] = {};  // original stack layout
    char (&v78)[4] = *reinterpret_cast<char (*)[4]>(frame_ + 24);
    s32& v79 = *reinterpret_cast<s32*>(frame_ + 28);
    s32& v80 = *reinterpret_cast<s32*>(frame_ + 32);
    s32& v81 = *reinterpret_cast<s32*>(frame_ + 36);
    s32& v82 = *reinterpret_cast<s32*>(frame_ + 40);
    s32& v83 = *reinterpret_cast<s32*>(frame_ + 44);
    char (&v84)[256] = *reinterpret_cast<char (*)[256]>(frame_ + 64);
    char (&v85)[256] = *reinterpret_cast<char (*)[256]>(frame_ + 320);
    char (&v86)[256] = *reinterpret_cast<char (*)[256]>(frame_ + 576);
    char (&v87)[256] = *reinterpret_cast<char (*)[256]>(frame_ + 832);
    char (&v88)[256] = *reinterpret_cast<char (*)[256]>(frame_ + 1088);
    char (&v89)[256] = *reinterpret_cast<char (*)[256]>(frame_ + 1344);
    char (&v90)[256] = *reinterpret_cast<char (*)[256]>(frame_ + 1600);
    char (&v91)[256] = *reinterpret_cast<char (*)[256]>(frame_ + 1856);
    char (&v92)[256] = *reinterpret_cast<char (*)[256]>(frame_ + 2112);
    char (&v93)[256] = *reinterpret_cast<char (*)[256]>(frame_ + 2368);
    char (&v94)[256] = *reinterpret_cast<char (*)[256]>(frame_ + 2624);
    char (&v95)[256] = *reinterpret_cast<char (*)[256]>(frame_ + 2880);
    char (&v96)[268] = *reinterpret_cast<char (*)[268]>(frame_ + 3136);
    s16 v2 = 0;
    s32 v3 = 0;
    u32 v4 = 0;
    s32 result = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s16 v11 = 0;
    s16 v12 = 0;
    s16 v13 = 0;
    s32 v14 = 0;
    char* v15 = nullptr;
    s32 v16 = 0;
    s16 v17 = 0;
    s32 v18 = 0;
    char* v19 = nullptr;
    s32 v20 = 0;
    s16 v21 = 0;
    s32 v22 = 0;
    char* v23 = nullptr;
    s32 v24 = 0;
    s16 v25 = 0;
    s32 v26 = 0;
    char* v27 = nullptr;
    s32 v28 = 0;
    s16 v29 = 0;
    s32 v30 = 0;
    char* v31 = nullptr;
    s32 v32 = 0;
    s16 v33 = 0;
    s32 v34 = 0;
    char* v35 = nullptr;
    s32 v36 = 0;
    s16 v37 = 0;
    s32 v38 = 0;
    s32 v39 = 0;
    char* v40 = nullptr;
    s32 v41 = 0;
    s16 v42 = 0;
    s32 v43 = 0;
    u32 v44 = 0;
    u32 v45 = 0;
    s32 v46 = 0;
    char* v47 = nullptr;
    s32 v48 = 0;
    s16 v49 = 0;
    s32 v50 = 0;
    char* v51 = nullptr;
    s32 v52 = 0;
    s16 v53 = 0;
    s32 v54 = 0;
    char* v55 = nullptr;
    s32 v56 = 0;
    s16 v57 = 0;
    s32 v58 = 0;
    char* v59 = nullptr;
    s32 v60 = 0;
    s16 v61 = 0;
    s32 v62 = 0;
    char* v63 = nullptr;
    s32 v64 = 0;
    s16 v65 = 0;
    s32 v66 = 0;
    char* v67 = nullptr;
    s32 v68 = 0;
    s16 v69 = 0;
    s32 v70 = 0;
    s32 i = 0;
    s32 v72 = 0;
    s32 v73 = 0;
    s32 v74 = 0;
    s32 v75 = 0;
    u64 a10 = 0;
    u64 v77 = 0;

  v8 = t->at<u32>(248);
  result = t->at<u32>(168);
  if ( result == 0x80000000 )
  {
    if ( a2 != 201 )
      return result;
    if ( g_language )
      disp_mes(56, 318, mem<u64>(&t->at<u8>(176)), 201, 0, 255, 4);
    else
      disp_mes(104, 318, mem<u64>(&t->at<u8>(176)), 201, 0, 255, 4);
    goto LABEL_170;
  }
  if ( a2 == 1002 || a2 == 1001 )
  {
    t->at<u32>(268) += 5;
    if ( t->at<s32>(268) > 155 )
      t->at<u32>(268) = -155;
    result = t->at<u32>(268);
    if ( result < 0 )
      result = -result;
    v3 = result + 100;
  }
  if ( a2 < 224 )
  {
    if ( a2 != 213 )
    {
      if ( a2 >= 213 )
      {
        if ( a2 == 219 )
          return result;
        if ( a2 >= 219 )
        {
          if ( a2 >= 221 )
            return result;
        }
        else if ( a2 < 218 )
        {
          return result;
        }
      }
      else if ( a2 != 209 && (a2 > 202 || a2 < 201) )
      {
        return result;
      }
    }
    goto LABEL_37;
  }
  if ( a2 == 254 )
    goto LABEL_37;
  if ( a2 < 254 )
  {
    if ( a2 != 228 && a2 > 225 )
      return result;
LABEL_37:
    if ( g_language )
      { disp_mes(56, 318, mem<u64>(&t->at<u8>(176)), a2, 0, 255, 4); return 0; }
    else
      { disp_mes(104, 318, mem<u64>(&t->at<u8>(176)), a2, 0, 255, 4); return 0; }
  }
  if ( a2 != 1002 )
  {
    if ( a2 >= 1002 )
    {
      if ( a2 >= 1004 )
        return result;
    }
    else if ( a2 < 1001 )
    {
      return result;
    }
    goto LABEL_144;
  }
  if ( t->at<u32>(168) != 0x10000000 )
  {
    if ( !g_discError )
    {
      disp_sprite2(0, 0, P((gc<u8>(0x80312298))), 0xFFFFFFFF, 18, 5);
      disp_sprite(42, 32 * static_cast<u16>(t->at<u32>(188)) + 65, 979, v3 | 0xFF000000, 18, 4, nullptr);
      v9 = v8;
      v10 = 0;
      v11 = 74;
      v12 = 70;
      v13 = 68;
      do
      {
        sprintf(P(v96), P(mem<u32>(gc<u8>(0x80312524) + 4 * (0))), v10 + 1);
        v14 = strlen(P(v96));
        v15 = P(v96);
        v16 = 0;
        v17 = 51;
        while ( v16 < v14 )
        {
          if ( *v15 >= 48 && *v15 <= 57 )
            disp_sprite(v17, v11, *v15 + 47, 0xFFFFFFFF, 18, 4, nullptr);
          ++v15;
          v17 += 13;
          ++v16;
        }
        if ( mem<u32>(v9 + 9816) )
        {
          OSTicksToCalendarTime(mem<u64>(v9 + 9808), P(v78));
          sprintf(P(v95), P(mem<u32>(gc<u8>(0x80312524) + 4 * (0))), v81);
          v18 = strlen(P(v95));
          v19 = P(v95);
          v20 = 0;
          v21 = 90;
          while ( v20 < v18 )
          {
            if ( *v19 >= 48 && *v19 <= 57 )
              disp_sprite(v21, v11, *v19 + 47, 0xFFFFFFFF, 18, 4, nullptr);
            ++v19;
            v21 += 13;
            ++v20;
          }
          sprintf(P(v94), P(mem<u32>(gc<u8>(0x80312524) + 4 * (0))), v82 + 1);
          v22 = strlen(P(v94));
          v23 = P(v94);
          v24 = 0;
          v25 = 126;
          while ( v24 < v22 )
          {
            if ( *v23 >= 48 && *v23 <= 57 )
              disp_sprite(v25, v11, *v23 + 47, 0xFFFFFFFF, 18, 4, nullptr);
            ++v23;
            v25 += 13;
            ++v24;
          }
          sprintf(P(v93), P(mem<u32>(gc<u8>(0x8031252C) + 4 * (0))), v83);
          v26 = strlen(P(v93));
          v27 = P(v93);
          v28 = 0;
          v29 = 172;
          while ( v28 < v26 )
          {
            if ( *v27 >= 48 && *v27 <= 57 )
              disp_sprite(v29, v11, *v27 + 47, 0xFFFFFFFF, 18, 4, nullptr);
            ++v27;
            v29 += 13;
            ++v28;
          }
          sprintf(P(v92), P(mem<u32>(gc<u8>(0x80312524) + 4 * (0))), v80);
          v30 = strlen(P(v92));
          v31 = P(v92);
          v32 = 0;
          v33 = 253;
          while ( v32 < v30 )
          {
            if ( *v31 >= 48 && *v31 <= 57 )
              disp_sprite(v33, v11, *v31 + 47, 0xFFFFFFFF, 18, 4, nullptr);
            ++v31;
            v33 += 13;
            ++v32;
          }
          sprintf(P(v91), P(mem<u32>(gc<u8>(0x80312524) + 4 * (0))), v79);
          v34 = strlen(P(v91));
          v35 = P(v91);
          v36 = 0;
          v37 = 287;
          while ( v36 < v34 )
          {
            if ( *v35 >= 48 && *v35 <= 57 )
              disp_sprite(v37, v11, *v35 + 47, 0xFFFFFFFF, 18, 4, nullptr);
            ++v35;
            v37 += 13;
            ++v36;
          }
          if ( !challenge_card_mark(v10, v12) && mem<u32>(v9 + 9820) )  // port: challenge runs (True Ironman)
            disp_sprite(325, v12, 977, 0xFFFFFFFF, 18, 4, nullptr);
        }
        else
        {
          disp_sprite2(84, v13, P((gc<u8>(0x803123A8))), 0xFFFFFFFF, 18, 4);
        }
        ++v10;
        v9 += 40;
        v12 += 32;
        v13 += 32;
        v11 += 32;
      }
      while ( v10 < 8 );
      v38 = mem<u32>(v8 + 9800);
      if ( v38 != -1 && mem<u32>(v8 + 40 * v38 + 9816) )
        disp_sprite(8, 32 * v38 + 64, 976, 0xFFFFFFFF, 18, 4, nullptr);
      if ( mem<u32>(v8 + 40 * t->at<u32>(188) + 9816) )
      {
        disp_mes(374, 86, mem<u64>(&t->at<u8>(176)), 304, 0, 255, 4);
        sprintf(P(v90), P((const char *)mem<u32>(gc<u8>(0x803124FC))), P(mem<u32>(v8 + 40 * t->at<u32>(188) + 9832)));
        v39 = strlen(P(v90));
        v40 = P(v90);
        v41 = 0;
        v42 = 576;
        while ( v41 < v39 )
        {
          if ( *v40 >= 48 && *v40 <= 57 )
            disp_sprite(v42, 92, *v40 + 47, 0xFFFFFFFF, 18, 4, nullptr);
          ++v40;
          v42 += 13;
          ++v41;
        }
        v43 = mem<u32>(v8 + 40 * t->at<u32>(188) + 9828) - 1;
        if ( v43 < 0 )
          v43 = set_loword(v43, 0);
        disp_mes(374, 116, mem<u64>(&t->at<u8>(176)), v43 + 310, 0, 255, 4);
        disp_mes(374, 148, mem<u64>(&t->at<u8>(176)), 305, 0, 255, 4);
        v44 = mem<u32>(v8 + 40 * t->at<u32>(188) + 9824);
        v45 = v44 / 0x34BC0;
        if ( v44 / 0x34BC0 >= 0x64 )
        {
          if ( v45 > 0x3E7 )
          {
            sprintf(P(v87), P(mem<u32>(gc<u8>(0x80312528) + 4 * (0))), 999);
            v54 = strlen(P(v87));
            v55 = P(v87);
            v56 = 0;
            v57 = 525;
            while ( v56 < v54 )
            {
              if ( *v55 >= 48 && *v55 <= 57 )
                disp_sprite(v57, 156, *v55 + 47, 0xFFFFFFFF, 18, 4, nullptr);
              ++v55;
              v57 += 13;
              ++v56;
            }
          }
          else
          {
            sprintf(P(v88), P(mem<u32>(gc<u8>(0x80312528) + 4 * (0))), v44 / 0x34BC0);
            v50 = strlen(P(v88));
            v51 = P(v88);
            v52 = 0;
            v53 = 525;
            while ( v52 < v50 )
            {
              if ( *v51 >= 48 && *v51 <= 57 )
                disp_sprite(v53, 156, *v51 + 47, 0xFFFFFFFF, 18, 4, nullptr);
              ++v51;
              v53 += 13;
              ++v52;
            }
          }
        }
        else
        {
          sprintf(P(v89), P(mem<u32>(gc<u8>(0x80312524) + 4 * (0))), v44 / 0x34BC0);
          v46 = strlen(P(v89));
          v47 = P(v89);
          v48 = 0;
          v49 = 537;
          while ( v48 < v46 )
          {
            if ( *v47 >= 48 && *v47 <= 57 )
              disp_sprite(v49, 156, *v47 + 47, 0xFFFFFFFF, 18, 4, nullptr);
            ++v47;
            v49 += 13;
            ++v48;
          }
        }
        if ( v45 > 0x3E7 )
        {
          sprintf(P(v85), P(mem<u32>(gc<u8>(0x80312524) + 4 * (0))), 99);
          v62 = strlen(P(v85));
          v63 = P(v85);
          v64 = 0;
          v65 = 573;
          while ( v64 < v62 )
          {
            if ( *v63 >= 48 && *v63 <= 57 )
              disp_sprite(v65, 156, *v63 + 47, 0xFFFFFFFF, 18, 4, nullptr);
            ++v63;
            v65 += 13;
            ++v64;
          }
        }
        else
        {
          sprintf(P(v86), P(mem<u32>(gc<u8>(0x80312524) + 4 * (0))), (mem<u32>(v8 + 40 * t->at<u32>(188) + 9824) - 216000 * v45) / 0xE10);
          v58 = strlen(P(v86));
          v59 = P(v86);
          v60 = 0;
          v61 = 573;
          while ( v60 < v58 )
          {
            if ( *v59 >= 48 && *v59 <= 57 )
              disp_sprite(v61, 156, *v59 + 47, 0xFFFFFFFF, 18, 4, nullptr);
            ++v59;
            v61 += 13;
            ++v60;
          }
        }
        disp_sprite(564, 158, 109, 0xFFFFFFFF, 18, 4, nullptr);
        disp_sprite(pl_level_x(mem<u32>(v8 + 40 * t->at<u32>(188) + 9836), 538, 525), 188, 549, 0xFFFFFFFF, 18, 4, nullptr);  // port: level limit (digits)
        if ( !party_card_name(374, 180, (u32)(v8 + 40 * t->at<u32>(188) + 9840)) )  // port: Solo battles, the fighter alone
          disp_mes(374, 180, mem<u64>(&t->at<u8>(176)), 306, 0, 255, 4);
        sprintf(P(v84), P((const char *)mem<u32>(gc<u8>(0x803124FC))), P(mem<u32>(v8 + 40 * t->at<u32>(188) + 9836)));
        v66 = strlen(P(v84));
        v67 = P(v84);
        v68 = 0;
        v69 = pl_level_x(mem<u32>(v8 + 40 * t->at<u32>(188) + 9836), 576, 563);  // port: level limit (digits)
        while ( v68 < v66 )
        {
          if ( *v67 >= 48 && *v67 <= 57 )
            disp_sprite(v69, 188, *v67 + 47, 0xFFFFFFFF, 18, 4, nullptr);
          ++v67;
          v69 += 13;
          ++v68;
        }
        v70 = 0;
        for ( i = 0; ; i += 2 )
        {
          v73 = 40 * t->at<u32>(188);
          v74 = mem<s8>(v8 + v73 + 9840);
          if ( v70 >= v74 )
            break;
          v72 = mem<s8>(v8 + v73 + v70 + 9841);
          if ( v70 >= 3 )
            disp_sprite( mem<s16>(gc<u8>(0x80312410) + 2 * (14 * v74 - 14 + i)), mem<s16>(gc<u8>(0x80312410) + 2 * (14 * v74 - 13 + i)), mem<s16>(gc<u8>(0x803124E4) + 2 * (v72)), 0xFFFFFFFF, 18, 6, nullptr);
          else
            disp_sprite( mem<s16>(gc<u8>(0x80312410) + 2 * (14 * v74 - 14 + i)), mem<s16>(gc<u8>(0x80312410) + 2 * (14 * v74 - 13 + i)), mem<s16>(gc<u8>(0x803124D4) + 2 * (v72)), 0xFFFFFFFF, 18, 6, nullptr);
          ++v70;
        }
      }
    }
LABEL_144:
    v75 = t->at<u32>(168);
    if ( v75 != 0x10000000 )
    {
      if ( g_language )
      {
        if ( g_language == 1 )
        {
          v2 = -72;
        }
        else if ( g_language == 2 )
        {
          v2 = -72;
        }
      }
      else
      {
        v2 = -24;
      }
      if ( (v75 & 0x20000000) != 0 )
      {
        disp_mes(v2 + 440, 20, mem<u64>(&t->at<u8>(176)), 300, 0, 255, 4);
      }
      else if ( (v75 & 0x40000000) != 0 )
      {
        disp_mes(v2 + 440, 20, mem<u64>(&t->at<u8>(176)), 301, 0, 255, 4);
      }
      disp_sprite(352, 16, 971, 0xFFFFFFFF, 18, 6, nullptr);
      if ( t->at<u32>(196) == 1 )
        disp_sprite(42, 20, 974, 0xFFFFFFFF, 17, 4, nullptr);
      else
        disp_sprite(42, 20, 974, 0x808080FF, 17, 4, nullptr);
      if ( t->at<u32>(200) == 1 )
        disp_sprite(186, 20, 975, 0xFFFFFFFF, 17, 4, nullptr);
      else
        disp_sprite(186, 20, 975, 0x808080FF, 17, 4, nullptr);
      disp_sprite(42, 20, 970, 0xFFFFFFFF, 18, 5, nullptr);
      disp_sprite(186, 20, 970, 0xFFFFFFFF, 18, 5, nullptr);
      if ( a2 != 1003 )
      {
        if ( a2 == 1001 )
        {
          v4 = v3 | 0xFF000000;
        }
        else if ( a2 == 1002 )
        {
          v4 = 0xFFFF;
        }
        if ( t->at<u32>(184) )
          disp_sprite(186, 20, 978, v4, 18, 4, nullptr);
        else
          disp_sprite(42, 20, 978, v4, 18, 4, nullptr);
      }
      disp_sprite(0, 0, 969, 0xFFFFFFFF, 17, 6, nullptr);
    }
  }
LABEL_170:
  t->at<u16>(266) += 4;
  if ( t->at<s16>(266) >= 556 )
    t->at<u16>(266) = 4;
  disp_sprite2(32, 319, P((gc<u8>(0x80312544))), 0xFFFFFFFF, 18, 5);
  a10 = name2id("white");
  disp_panel2( 12, 319, 76, 436, t->at<u16>(266), 0, 300.0f, 20, 0x80000000, a10, 0.0f, 1.0f, 5);
  v77 = name2id("new4");
  { disp_panel2( 12, 319, 628, 436, 0, 0, 200.0f, 21, 0xFFFFFFFF, v77, 0.0f, 1.0f, 5); return 0; }
}

// 800B07D8 set_load_data__FP9CARD_WORK
s32 set_load_data(u8* a1) {
  std::memcpy(P(&g_frameCount), P(a1 + 0x4000), 0x1898);
  randomizer_loaded(a1 + 0x4000);  // port: randomizer
  g_errorCount = 0;
  g_word2198 = 0;
  g_word219C = 0;
  g_word21A0 = 1;
  if ( OSGetSoundMode() )
  {
    if ( g_soundMode == 1 )
    {
      g_soundMode = 1;
      Sound_OutputMode(2);
    }
    else
    {
      g_soundMode = 0;
    }
  }
  else
  {
    g_soundMode = 2;
    Sound_OutputMode(0);
  }
  Se_Master_Vol(g_seVolume);
  vibration_set_mode(g_vibrationOff);
  { reset_toon_texture(); return 0; }
}

// 800B08AC __as__11MASTER_WORKFRC11MASTER_WORK
s32 _as__11MASTER_WORKFRC11MASTER_WORK(u8* a1, u8* a2) {
    u8* v2 = nullptr;
    u8* v3 = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    u8* v7 = nullptr;
    u8* v8 = nullptr;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    u8* v12 = nullptr;
    u8* v13 = nullptr;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    u8* v17 = nullptr;
    u8* v18 = nullptr;
    s32 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;
    s32 v22 = 0;
    u8* v23 = nullptr;
    u8* v24 = nullptr;
    s32 v25 = 0;
    s32 v26 = 0;
    s32 v27 = 0;

  v2 = P(a2 + 48);
  v3 = P(a1 + 48);
  mem<u32>(a1) = mem<u32>(a2);
  at<u32>(a1, 4) = P(at<u32>(a2, 4));
  at<u32>(a1, 8) = P(at<u32>(a2, 8));
  at<u32>(a1, 12) = P(at<u32>(a2, 12));
  at<u32>(a1, 16) = P(at<u32>(a2, 16));
  at<u32>(a1, 20) = P(at<u32>(a2, 20));
  at<u32>(a1, 24) = P(at<u32>(a2, 24));
  at<u32>(a1, 28) = P(at<u32>(a2, 28));
  at<u32>(a1, 32) = P(at<u32>(a2, 32));
  at<u32>(a1, 36) = P(at<u32>(a2, 36));
  at<u32>(a1, 40) = P(at<u32>(a2, 40));
  at<u32>(a1, 44) = P(at<u32>(a2, 44));
  at<u32>(a1, 48) = P(at<u32>(a2, 48));
  v4 = 32;
  do
  {
    v5 = at<u32>(v2, 4);
    v2 += 8;
    v6 = mem<u32>(v2);
    at<u32>(v3, 4) = P(v5);
    v3 += 8;
    mem<u32>(v3) = v6;
    --v4;
  }
  while ( v4 );
  v7 = P(a1 + 364);
  v8 = P(a2 + 364);
  at<u32>(a1, 308) = P(at<u32>(a2, 308));
  at<u32>(a1, 312) = P(at<u32>(a2, 312));
  at<u32>(a1, 316) = P(at<u32>(a2, 316));
  at<u32>(a1, 320) = P(at<u32>(a2, 320));
  at<u32>(a1, 324) = P(at<u32>(a2, 324));
  at<u16>(a1, 328) = P(at<u16>(a2, 328));
  at<u16>(a1, 330) = P(at<u16>(a2, 330));
  at<u32>(a1, 332) = P(at<u32>(a2, 332));
  at<u16>(a1, 336) = P(at<u16>(a2, 336));
  at<u16>(a1, 338) = P(at<u16>(a2, 338));
  at<u32>(a1, 340) = P(at<u32>(a2, 340));
  at<u32>(a1, 344) = P(at<u32>(a2, 344));
  at<u32>(a1, 348) = P(at<u32>(a2, 348));
  a1[352] = a2[352];
  a1[353] = a2[353];
  a1[354] = a2[354];
  a1[355] = a2[355];
  a1[356] = a2[356];
  a1[357] = a2[357];
  a1[358] = a2[358];
  a1[359] = a2[359];
  at<u16>(a1, 360) = P(at<u16>(a2, 360));
  at<u16>(a1, 362) = P(at<u16>(a2, 362));
  at<u16>(a1, 364) = P(at<u16>(a2, 364));
  at<u16>(a1, 366) = P(at<u16>(a2, 366));
  v9 = 88;
  do
  {
    v10 = at<u32>(v8, 4);
    v8 += 8;
    v11 = mem<u32>(v8);
    at<u32>(v7, 4) = P(v10);
    v7 += 8;
    mem<u32>(v7) = v11;
    --v9;
  }
  while ( v9 );
  v12 = P(a1 + 1068);
  v13 = P(a2 + 1068);
  v14 = 165;
  do
  {
    v15 = at<u32>(v13, 4);
    v13 += 8;
    v16 = mem<u32>(v13);
    at<u32>(v12, 4) = P(v15);
    v12 += 8;
    mem<u32>(v12) = v16;
    --v14;
  }
  while ( v14 );
  v17 = P(a1 + 2388);
  v18 = P(a2 + 2388);
  v19 = 91;
  do
  {
    v20 = at<u32>(v18, 4);
    v18 += 8;
    v21 = mem<u32>(v18);
    at<u32>(v17, 4) = P(v20);
    v17 += 8;
    mem<u32>(v17) = v21;
    --v19;
  }
  while ( v19 );
  v22 = at<u32>(v18, 4);
  v23 = P(a1 + 3120);
  v24 = P(a2 + 3120);
  at<u32>(v17, 4) = P(v22);
  v25 = 396;
  do
  {
    v26 = at<u32>(v24, 4);
    v24 += 8;
    v27 = mem<u32>(v24);
    at<u32>(v23, 4) = P(v26);
    v23 += 8;
    mem<u32>(v23) = v27;
    --v25;
  }
  while ( v25 );
  at<u32>(v23, 4) = P(at<u32>(v24, 4));
  return (s32)a1;
}

// 800B0AA4 set_save_data__FP9CARD_WORKP12MEMCARD_WORK
s32 set_save_data(u8* a1, u8* a2) {
    alignas(8) u8 frame_[80] = {};  // original stack layout
    u8 (&v42)[44] = *reinterpret_cast<u8 (*)[44]>(frame_ + 8);
    u8* v4 = nullptr;
    s64 v5 = 0;
    s32 v6 = 0;
    u8* v7 = nullptr;
    u32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    u32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    u32 v18 = 0;
    u32 v19 = 0;
    u32 v20 = 0;
    u32 v21 = 0;
    u8* v22 = nullptr;
    s32 v23 = 0;
    s32 v24 = 0;
    u32 v25 = 0;
    u8* v26 = nullptr;
    s32 v27 = 0;
    s32 v28 = 0;
    s32 v29 = 0;
    s32 v30 = 0;
    u32 v31 = 0;
    s32 v32 = 0;
    s32 v33 = 0;
    s32 v34 = 0;
    s32 v35 = 0;
    u32 v36 = 0;
    u32 v37 = 0;
    u32 v38 = 0;
    u32 v39 = 0;
    s32 result = 0;
    s32 v41 = 0;

  v4 = P(a1 + 0x4000);
  v5 = OSGetTime();
  OSTicksToCalendarTime(v5, P(v42));
  sprintf(P((char*)a1), "Mega Man X Command Mission");
  if ( g_language )
  {
    if ( g_language == 1 )
    {
      sprintf(P((char*)a1 + 32), "Donnees de sauvegarde");
    }
    else if ( g_language == 2 )
    {
      sprintf(P((char*)a1 + 32), "Speicherdaten");
    }
  }
  else
  {
    sprintf(P((char*)a1 + 32), "Save Data");
  }
  ++g_word21B8;
  check_target_data(2);
  v6 = 0;
  mem<s32>(gc<u8>(0x804A38CC)) = 0;
  v7 = P(a1);
  v8 = -1;
  at<u32>(a1, 9800) = P(at<u32>(a2, 164));
  at<u32>(a1, 9804) = P(at<u32>(a2, 160));
  mem<u64>(&a1[40 * at<u32>(a2, 164) + 9808]) = v5;
  mem<u32>(&a1[40 * at<u32>(a2, 164) + 9816]) = g_word21B8;
  mem<u32>(&a1[40 * at<u32>(a2, 164) + 9820]) = g_word21BC;
  mem<u32>(&a1[40 * at<u32>(a2, 164) + 9824]) = g_skipFrames;
  mem<u32>(&a1[40 * at<u32>(a2, 164) + 9828]) = g_stage;
  mem<u32>(&a1[40 * at<u32>(a2, 164) + 9832]) = g_scenario;
  mem<u32>(&a1[40 * at<u32>(a2, 164) + 9836]) = party_card_level(mem<s32>(gc<u8>(0x804A2CA8)));  // port: Solo battles, the fighter alone
  a1[40 * at<u32>(a2, 164) + 9840] = mem<u8>(gc<u8>(0x804A3294));
  a1[40 * at<u32>(a2, 164) + 9841] = mem<u8>(gc<u8>(0x804A3295) + 1 * (0));
  a1[40 * at<u32>(a2, 164) + 9842] = mem<u8>(gc<u8>(0x804A3296));
  a1[40 * at<u32>(a2, 164) + 9843] = mem<u8>(gc<u8>(0x804A3297));
  a1[40 * at<u32>(a2, 164) + 9844] = mem<u8>(gc<u8>(0x804A3298));
  a1[40 * at<u32>(a2, 164) + 9845] = mem<u8>(gc<u8>(0x804A3299));
  a1[40 * at<u32>(a2, 164) + 9846] = mem<u8>(gc<u8>(0x804A329A));
  a1[40 * at<u32>(a2, 164) + 9847] = mem<u8>(gc<u8>(0x804A329B));
  at<u32>(a1, 10128) = P(g_language);
  v9 = 1266;
  do
  {
    v6 += 8;
    v10 = v7[2];
    v11 = v7[3];
    v12 = v7[4];
    v13 = (v8 >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v8 ^ *v7)) & 0x3FC));
    v14 = v7[5];
    v15 = v7[6];
    v16 = v7[7];
    v17 = mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v13 ^ v7[1])) & 0x3FC));
    v7 += 8;
    v18 = (((v13 >> 8) ^ v17) >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * ((v13 >> 8) ^ v17 ^ v10)) & 0x3FC));
    v19 = (v18 >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v18 ^ v11)) & 0x3FC));
    v20 = (v19 >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v19 ^ v12)) & 0x3FC));
    v21 = (v20 >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v20 ^ v14)) & 0x3FC));
    v8 = (((v21 >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v21 ^ v15)) & 0x3FC))) >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * ((v21 >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v21 ^ v15)) & 0x3FC)) ^ v16)) & 0x3FC));
    --v9;
  }
  while ( v9 );
  v22 = P(&a1[v6]);
  v23 = 10132 - v6;
  if ( v6 < 10132 )
  {
    do
    {
      v24 = *v22++;
      v8 = (v8 >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v8 ^ v24)) & 0x3FC));
      --v23;
    }
    while ( v23 );
  }
  at<u32>(a1, 10132) = P(~v8);
  std::memcpy(P(v4), P(&g_frameCount), 0x1898);
  party_save_image(v4);  // port: Solo battles, the fighter alone
  mem<u32>(v4) = 0;
  v25 = -1;
  v26 = P(v4);
  at<u32>(v4, 4) = 0;
  at<u32>(v4, 12) = 0;
  at<u32>(v4, 16) = 0;
  at<u32>(v4, 324) = 0;
  at<u32>(v4, 24) = -1;
  v27 = 787;
  do
  {
    v28 = v26[2];
    v29 = v26[3];
    v31 = (v25 >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v25 ^ *v26)) & 0x3FC));
    v30 = v26[4];
    v32 = v26[5];
    v33 = v26[6];
    v34 = v26[7];
    v35 = mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v31 ^ v26[1])) & 0x3FC));
    v26 += 8;
    v36 = (((v31 >> 8) ^ v35) >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * ((v31 >> 8) ^ v35 ^ v28)) & 0x3FC));
    v37 = (v36 >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v36 ^ v29)) & 0x3FC));
    v38 = (((v37 >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v37 ^ v30)) & 0x3FC))) >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * ((v37 >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v37 ^ v30)) & 0x3FC)) ^ v32)) & 0x3FC));
    v39 = (v38 >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v38 ^ v33)) & 0x3FC));
    v25 = (v39 >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v39 ^ v34)) & 0x3FC));
    --v27;
  }
  while ( v27 );
  at<u32>(v4, 6296) = P(~v25);
  result = (s32)(a1 + 0x4000);
  v41 = 630;
  do
  {
    mem<u8>(result) ^= 0x5Au;
    mem<u8>(result + 1) ^= 0x5Au;
    mem<u8>(result + 2) ^= 0x5Au;
    mem<u8>(result + 3) ^= 0x5Au;
    mem<u8>(result + 4) ^= 0x5Au;
    mem<u8>(result + 5) ^= 0x5Au;
    mem<u8>(result + 6) ^= 0x5Au;
    mem<u8>(result + 7) ^= 0x5Au;
    mem<u8>(result + 8) ^= 0x5Au;
    mem<u8>(result + 9) ^= 0x5Au;
    result += 10;
    --v41;
  }
  while ( v41 );
  return result;
}

// 800B0F94 mc_end__FP7task_st
void mc_end(task_st* t) {
    u8* v2 = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;

  v2 = P(&t->at<u8>(196));
  if ( t->at<u8>(24) != 1 )
  {
    if ( !t->at<u8>(24) )
    {
      if ( (g_resetState & 1) != 0 )
        g_resetState |= 2u;
      if ( t->at<u16>(222) )
      {
        CARDClose(P(&t->at<u8>(40)));
        at<u16>(v2, 26) = 0;
      }
      if ( at<u16>(v2, 24) )
      {
        CARDUnmount(P(t->at<u32>(184)));
        at<u16>(v2, 24) = 0;
      }
      if ( t->at<s32>(168) < 0 )
      {
        mem<u32>(t->at<u32>(12) + 16) = 1;
        g_pauseCount = 0;
        return kill_task(P(t));
      }
      set_fade_out();
      v4 = t->at<u32>(168);
      if ( (v4 & 0x20000000) != 0 || (v4 & 0x40000000) != 0 )
      {
        v5 = t->at<u32>(272);
        if ( v5 == -1 )
          Stream_Stop_All();
        else
        {
          music_start_again();  // port: music shuffle
          Stream_Start(v5);
        }
      }
      ++t->at<u8>(24);
    }
    { disp_mc(P(t), 1003); return; }
  }
  if ( check_fade() )
    { disp_mc(P(t), 1003); return; }
  v6 = t->at<u32>(168);
  if ( (v6 & 0x20000000) != 0 )
  {
    if ( at<u16>(v2, 30) == 1 )
      mem<u32>(t->at<u32>(12) + 16) = 2;
    else
      mem<u32>(t->at<u32>(12) + 16) = 1;
  }
  else if ( (v6 & 0x40000000) != 0 )
  {
    if ( at<u16>(v2, 28) == 1 )
      mem<u32>(t->at<u32>(12) + 16) = 2;
    else
      mem<u32>(t->at<u32>(12) + 16) = 1;
  }
  else
  {
    mem<u32>(t->at<u32>(12) + 16) = 1;
  }
  g_pauseCount = 0;
  return kill_task(P(t));
}

// 800B11AC mc_err__FP7task_st
void mc_err(task_st* t) {
    u8* v2 = nullptr;
    s32 v3 = 0;
    s32 v5 = 0;
    u8* v6 = nullptr;
    s32 v7 = 0;
    s32 v8 = 0;
    s8 v9 = 0;
    s32 v10 = 0;
    s16 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s8 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;

  v2 = P(&t->at<u8>(196));
  v3 = t->at<u32>(168);
  if ( v3 == 0x80000000 )
  {
    disp_mc(P(t), 201);
    if ( (g_resetState & 1) != 0 )
      g_resetState |= 2u;
    if ( at<u16>(v2, 26) )
    {
      CARDClose(P(&t->at<u8>(40)));
      at<u16>(v2, 26) = 0;
    }
    if ( at<u16>(v2, 24) )
    {
      CARDUnmount(P(t->at<u32>(184)));
      at<u16>(v2, 24) = 0;
    }
    mem<u32>(t) = reinterpret_cast<u32>(&mc_lang_check);
    t->at<u8>(24) = 0;
    t->at<u8>(25) = 0;
    t->at<u8>(26) = 0;
    t->at<u8>(27) = 0;
    return;
  }
  if ( ((v3 & 0x20000000) != 0 || (v3 & 0x40000000) != 0) && g_discError )
  {
    mem<u32>(t) = reinterpret_cast<u32>(&mc_slot_select);
    t->at<u8>(24) = 0;
    t->at<u8>(25) = 0;
    t->at<u8>(26) = 0;
    t->at<u8>(27) = 0;
    { disp_mc(P(t), 1001); return; }
  }
  if ( !t->at<u8>(25) && (g_resetState & 1) != 0 )
    g_resetState |= 2u;
  v5 = 0;
  v6 = P(&t->at<u8>(196));
  do
  {
    do
      v7 = CARDProbeEx(v5, 0, 0);
    while ( v7 == -1 );
    if ( v7 >= -1 )
    {
      if ( v7 < 1 )
      {
LABEL_22:
        v8 = 1;
        goto LABEL_24;
      }
    }
    else if ( v7 >= -2 )
    {
      goto LABEL_22;
    }
    v8 = 0;
LABEL_24:
    ++v5;
    mem<u32>(v6) = v8;
    v6 += 4;
  }
  while ( v5 < 2 );
  v9 = t->at<u8>(24);
  if ( !v9 || mem<u32>(&v2[4 * t->at<u32>(184)]) )
  {
    if ( (t->at<u32>(168) & 0x10000000) == 0 )
      goto LABEL_45;
    mem<u16>(&v2[2 * t->at<u32>(184) + 8]) = v9;
    v10 = 2 * t->at<u32>(184);
    switch ( mem<u16>(&v2[v10 + 8]) )
    {
      case 0:
        v11 = 4;
        break;
      case 1:
      case 2:
      case 8:
      case 9:
        v11 = 5;
        break;
      case 4:
        v11 = 2;
        break;
      case 7:
        v11 = 6;
        break;
      default:
        v11 = 1;
        break;
    }
    mem<u16>(&v2[v10 + 12]) = v11;
    if ( mem<u16>(&v2[2 * t->at<u32>(184) + 12]) == 5 && at<u16>(v2, 34) == 1 )
    {
LABEL_45:
      switch ( t->at<u8>(24) )
      {
        case 0u:
          if ( t->at<u8>(25) == 1 )
          {
            if ( mem<u32>(&v2[4 * t->at<u32>(184)]) == 1 )
            {
              ex_kill_task(0x242B0000u, 0x242BFFFFu);
              mem<u32>(t) = reinterpret_cast<u32>(&mc_mount);
              t->at<u8>(24) = 0;
              t->at<u8>(25) = 0;
              t->at<u8>(26) = 0;
              t->at<u8>(27) = 0;
            }
            else
            {
              v13 = t->child_done;
              switch ( v13 )
              {
                case 1:
                  mem<u32>(t) = reinterpret_cast<u32>(&mc_slot_select);
                  t->at<u8>(24) = 0;
                  t->at<u8>(25) = 0;
                  t->at<u8>(26) = 0;
                  t->at<u8>(27) = 0;
                  break;
                case 2:
                  mem<u32>(t) = reinterpret_cast<u32>(&mc_end);
                  t->at<u8>(24) = 0;
                  t->at<u8>(25) = 0;
                  t->at<u8>(26) = 0;
                  t->at<u8>(27) = 0;
                  break;
                case 3:
                  mem<u32>(t) = reinterpret_cast<u32>(&mc_slot_select);
                  t->at<u8>(24) = 0;
                  t->at<u8>(25) = 0;
                  t->at<u8>(26) = 0;
                  t->at<u8>(27) = 0;
                  break;
                default:
                  if ( v13 >= 100 )
                    goto LABEL_216;
                  break;
              }
            }
          }
          else if ( !t->at<u8>(25) )
          {
            ex_kill_task(0x242B0000u, 0x242BFFFFu);
            if ( at<u16>(v2, 26) )
            {
              CARDClose(P(&t->at<u8>(40)));
              at<u16>(v2, 26) = 0;
            }
            if ( at<u16>(v2, 24) )
            {
              CARDUnmount(P(t->at<u32>(184)));
              at<u16>(v2, 24) = 0;
            }
            t->child_done = 0;
            v12 = t->at<u32>(168);
            if ( (v12 & 0x20000000) != 0 )
            {
              make_kaiwawin(mem<u64>(&t->at<u8>(176)), 243, P(t));
            }
            else if ( (v12 & 0x40000000) != 0 )
            {
              make_kaiwawin(mem<u64>(&t->at<u8>(176)), 233, P(t));
            }
            ++t->at<u8>(25);
          }
          break;
        case 1u:
          v14 = t->at<u8>(25);
          if ( v14 == 2 )
          {
            t->child_done = 0;
            make_kaiwawin(mem<u64>(&t->at<u8>(176)), 240, P(t));
            ++t->at<u8>(25);
          }
          else if ( v14 >= 2 )
          {
            if ( v14 < 4 )
            {
              v13 = t->child_done;
              if ( v13 == 2 )
              {
                mem<u32>(t) = reinterpret_cast<u32>(&mc_format);
                t->at<u8>(24) = 0;
                t->at<u8>(25) = 0;
                t->at<u8>(26) = 0;
                t->at<u8>(27) = 0;
              }
              else if ( v13 == 3 )
              {
                if ( (t->at<u32>(168) & 0x10000000) != 0 )
                {
                  t->at<u16>(264) = 0;
                  mem<u32>(t) = reinterpret_cast<u32>(&mc_start_check);
                }
                else
                {
                  mem<u32>(t) = reinterpret_cast<u32>(&mc_slot_select);
                }
                t->at<u8>(24) = 0;
                t->at<u8>(25) = 0;
                t->at<u8>(26) = 0;
                t->at<u8>(27) = 0;
              }
              else if ( v13 >= 100 )
              {
                goto LABEL_216;
              }
            }
          }
          else if ( v14 )
          {
            if ( v14 >= 0 )
            {
              if ( (t->at<u32>(168) & 0x40000000) != 0 )
              {
                if ( t->child_done == 2 )
                  t->at<u8>(25) = P(v14 + 1);
                v13 = t->child_done;
                if ( v13 == 3 )
                {
                  mem<u32>(t) = reinterpret_cast<u32>(&mc_slot_select);
                  t->at<u8>(24) = 0;
                  t->at<u8>(25) = 0;
                  t->at<u8>(26) = 0;
                  t->at<u8>(27) = 0;
                }
                else if ( v13 >= 100 )
                {
                  goto LABEL_216;
                }
              }
              else
              {
                if ( t->child_done == 2 )
                {
                  mem<u32>(t) = reinterpret_cast<u32>(&mc_end);
                  t->at<u8>(24) = 0;
                  t->at<u8>(25) = 0;
                  t->at<u8>(26) = 0;
                  t->at<u8>(27) = 0;
                }
                if ( t->child_done == 4 )
                {
                  if ( (t->at<u32>(168) & 0x10000000) != 0 )
                  {
                    t->at<u16>(264) = 0;
                    mem<u32>(t) = reinterpret_cast<u32>(&mc_start_check);
                  }
                  else
                  {
                    mem<u32>(t) = reinterpret_cast<u32>(&mc_slot_select);
                  }
                  t->at<u8>(24) = 0;
                  t->at<u8>(25) = 0;
                  t->at<u8>(26) = 0;
                  t->at<u8>(27) = 0;
                }
                v13 = t->child_done;
                if ( v13 == 3 )
                {
                  ++t->at<u8>(25);
                }
                else if ( v13 >= 100 )
                {
                  goto LABEL_216;
                }
              }
            }
          }
          else
          {
            t->child_done = 0;
            if ( (t->at<u32>(168) & 0x40000000) != 0 )
              make_kaiwawin(mem<u64>(&t->at<u8>(176)), 216, P(t));
            else
              make_kaiwawin(mem<u64>(&t->at<u8>(176)), 238, P(t));
            ++t->at<u8>(25);
          }
          break;
        case 2u:
          if ( t->at<u8>(25) == 1 )
          {
            v13 = t->child_done;
            if ( v13 == 1 )
            {
              if ( (t->at<u32>(168) & 0x10000000) != 0 )
              {
                t->at<u16>(264) = 5;
                mem<u32>(t) = reinterpret_cast<u32>(&mc_start_check);
              }
              else
              {
                mem<u32>(t) = reinterpret_cast<u32>(&mc_slot_select);
              }
              t->at<u8>(24) = 0;
              t->at<u8>(25) = 0;
              t->at<u8>(26) = 0;
              t->at<u8>(27) = 0;
            }
            else if ( v13 >= 100 )
            {
              goto LABEL_216;
            }
          }
          else if ( !t->at<u8>(25) )
          {
            t->child_done = 0;
            make_kaiwawin(mem<u64>(&t->at<u8>(176)), 211, P(t));
            ++t->at<u8>(25);
          }
          break;
        case 3u:
        case 0xAu:
          if ( t->at<u8>(25) == 1 )
          {
            v13 = t->child_done;
            if ( v13 == 1 )
            {
              mem<u32>(t) = reinterpret_cast<u32>(&mc_slot_select);
              t->at<u8>(24) = 0;
              t->at<u8>(25) = 0;
              t->at<u8>(26) = 0;
              t->at<u8>(27) = 0;
            }
            else if ( v13 >= 100 )
            {
              goto LABEL_216;
            }
          }
          else if ( !t->at<u8>(25) )
          {
            if ( at<u16>(v2, 26) )
            {
              CARDClose(P(&t->at<u8>(40)));
              at<u16>(v2, 26) = 0;
            }
            if ( at<u16>(v2, 24) )
            {
              CARDUnmount(P(t->at<u32>(184)));
              at<u16>(v2, 24) = 0;
            }
            t->child_done = 0;
            v17 = t->at<u32>(168);
            if ( (v17 & 0x20000000) != 0 )
            {
              make_kaiwawin(mem<u64>(&t->at<u8>(176)), 219, P(t));
            }
            else if ( (v17 & 0x40000000) != 0 )
            {
              make_kaiwawin(mem<u64>(&t->at<u8>(176)), 226, P(t));
            }
            ++t->at<u8>(25);
          }
          break;
        case 4u:
          if ( t->at<u8>(25) == 1 )
          {
            v13 = t->child_done;
            if ( v13 == 2 )
            {
              mem<u32>(t) = reinterpret_cast<u32>(&mc_end);
              t->at<u8>(24) = 0;
              t->at<u8>(25) = 0;
              t->at<u8>(26) = 0;
              t->at<u8>(27) = 0;
            }
            else if ( v13 == 3 )
            {
              mem<u32>(t) = reinterpret_cast<u32>(&mc_slot_select);
              t->at<u8>(24) = 0;
              t->at<u8>(25) = 0;
              t->at<u8>(26) = 0;
              t->at<u8>(27) = 0;
            }
            else if ( v13 >= 100 )
            {
              goto LABEL_216;
            }
          }
          else if ( !t->at<u8>(25) )
          {
            if ( at<u16>(v2, 26) )
            {
              CARDClose(P(&t->at<u8>(40)));
              at<u16>(v2, 26) = 0;
            }
            if ( at<u16>(v2, 24) )
            {
              CARDUnmount(P(t->at<u32>(184)));
              at<u16>(v2, 24) = 0;
            }
            t->child_done = 0;
            make_kaiwawin(mem<u64>(&t->at<u8>(176)), 205, P(t));
            ++t->at<u8>(25);
          }
          break;
        case 5u:
          if ( t->at<u8>(25) == 1 )
          {
            v13 = t->child_done;
            if ( v13 == 1 )
            {
              mem<u32>(t) = reinterpret_cast<u32>(&mc_slot_select);
              t->at<u8>(24) = 0;
              t->at<u8>(25) = 0;
              t->at<u8>(26) = 0;
              t->at<u8>(27) = 0;
            }
            else if ( v13 >= 100 )
            {
              goto LABEL_216;
            }
          }
          else if ( !t->at<u8>(25) )
          {
            if ( at<u16>(v2, 26) )
            {
              CARDClose(P(&t->at<u8>(40)));
              at<u16>(v2, 26) = 0;
            }
            if ( at<u16>(v2, 24) )
            {
              CARDUnmount(P(t->at<u32>(184)));
              at<u16>(v2, 24) = 0;
            }
            t->child_done = 0;
            make_kaiwawin(mem<u64>(&t->at<u8>(176)), 223, P(t));
            ++t->at<u8>(25);
          }
          break;
        case 6u:
          if ( t->at<u8>(25) == 1 )
          {
            v13 = t->child_done;
            switch ( v13 )
            {
              case 1:
                mem<u32>(t) = reinterpret_cast<u32>(&mc_slot_select);
                t->at<u8>(24) = 0;
                t->at<u8>(25) = 0;
                t->at<u8>(26) = 0;
                t->at<u8>(27) = 0;
                break;
              case 2:
                mem<u32>(t) = reinterpret_cast<u32>(&mc_end);
                t->at<u8>(24) = 0;
                t->at<u8>(25) = 0;
                t->at<u8>(26) = 0;
                t->at<u8>(27) = 0;
                break;
              case 3:
                mem<u32>(t) = reinterpret_cast<u32>(&mc_slot_select);
                t->at<u8>(24) = 0;
                t->at<u8>(25) = 0;
                t->at<u8>(26) = 0;
                t->at<u8>(27) = 0;
                break;
              default:
                if ( v13 >= 100 )
                  goto LABEL_216;
                break;
            }
          }
          else if ( !t->at<u8>(25) )
          {
            if ( at<u16>(v2, 26) )
            {
              CARDClose(P(&t->at<u8>(40)));
              at<u16>(v2, 26) = 0;
            }
            if ( at<u16>(v2, 24) )
            {
              CARDUnmount(P(t->at<u32>(184)));
              at<u16>(v2, 24) = 0;
            }
            t->child_done = 0;
            v15 = t->at<u32>(168);
            if ( (v15 & 0x20000000) != 0 )
            {
              make_kaiwawin(mem<u64>(&t->at<u8>(176)), 237, P(t));
            }
            else if ( (v15 & 0x40000000) != 0 )
            {
              make_kaiwawin(mem<u64>(&t->at<u8>(176)), 251, P(t));
            }
            ++t->at<u8>(25);
          }
          break;
        case 7u:
          if ( t->at<u8>(25) == 1 )
          {
            v13 = t->child_done;
            switch ( v13 )
            {
              case 1:
                mem<u32>(t) = reinterpret_cast<u32>(&mc_slot_select);
                t->at<u8>(24) = 0;
                t->at<u8>(25) = 0;
                t->at<u8>(26) = 0;
                t->at<u8>(27) = 0;
                break;
              case 2:
                mem<u32>(t) = reinterpret_cast<u32>(&mc_end);
                t->at<u8>(24) = 0;
                t->at<u8>(25) = 0;
                t->at<u8>(26) = 0;
                t->at<u8>(27) = 0;
                break;
              case 3:
                mem<u32>(t) = reinterpret_cast<u32>(&mc_slot_select);
                t->at<u8>(24) = 0;
                t->at<u8>(25) = 0;
                t->at<u8>(26) = 0;
                t->at<u8>(27) = 0;
                break;
              default:
                if ( v13 >= 100 )
                  goto LABEL_216;
                break;
            }
          }
          else if ( !t->at<u8>(25) )
          {
            if ( at<u16>(v2, 26) )
            {
              CARDClose(P(&t->at<u8>(40)));
              at<u16>(v2, 26) = 0;
            }
            if ( at<u16>(v2, 24) )
            {
              CARDUnmount(P(t->at<u32>(184)));
              at<u16>(v2, 24) = 0;
            }
            t->child_done = 0;
            v16 = t->at<u32>(168);
            if ( (v16 & 0x20000000) != 0 )
            {
              make_kaiwawin(mem<u64>(&t->at<u8>(176)), 236, P(t));
            }
            else if ( (v16 & 0x40000000) != 0 )
            {
              make_kaiwawin(mem<u64>(&t->at<u8>(176)), 247, P(t));
            }
            ++t->at<u8>(25);
          }
          break;
        case 8u:
          if ( t->at<u8>(25) == 1 )
          {
            v13 = t->child_done;
            switch ( v13 )
            {
              case 2:
                mem<u32>(t) = reinterpret_cast<u32>(&mc_end);
                t->at<u8>(24) = 0;
                t->at<u8>(25) = 0;
                t->at<u8>(26) = 0;
                t->at<u8>(27) = 0;
                break;
              case 3:
                mem<u32>(t) = reinterpret_cast<u32>(&mc_delete);
                t->at<u8>(24) = 0;
                t->at<u8>(25) = 0;
                t->at<u8>(26) = 0;
                t->at<u8>(27) = 0;
                break;
              case 4:
                if ( (t->at<u32>(168) & 0x10000000) != 0 )
                {
                  t->at<u16>(264) = 0;
                  mem<u32>(t) = reinterpret_cast<u32>(&mc_start_check);
                }
                else
                {
                  mem<u32>(t) = reinterpret_cast<u32>(&mc_slot_select);
                }
                t->at<u8>(24) = 0;
                t->at<u8>(25) = 0;
                t->at<u8>(26) = 0;
                t->at<u8>(27) = 0;
                break;
              default:
                if ( v13 >= 100 )
                  goto LABEL_216;
                break;
            }
          }
          else if ( !t->at<u8>(25) )
          {
            t->child_done = 0;
            if ( (t->at<u32>(168) & 0x20000000) != 0 )
              make_kaiwawin(mem<u64>(&t->at<u8>(176)), 257, P(t));
            else
              make_kaiwawin(mem<u64>(&t->at<u8>(176)), 253, P(t));
            ++t->at<u8>(25);
          }
          break;
        case 9u:
          if ( t->at<u8>(25) == 1 )
          {
            v13 = t->child_done;
            if ( v13 == 1 )
            {
              mem<u32>(t) = reinterpret_cast<u32>(&mc_err);
              t->at<u8>(24) = 6;
              t->at<u8>(25) = 0;
              t->at<u8>(26) = 0;
              t->at<u8>(27) = 0;
            }
            else if ( v13 >= 100 )
            {
LABEL_216:
              t->child_done = 0;
              make_kaiwawin(mem<u64>(&t->at<u8>(176)), v13 - 100, P(t));
            }
          }
          else if ( !t->at<u8>(25) )
          {
            t->child_done = 0;
            make_kaiwawin(mem<u64>(&t->at<u8>(176)), 256, P(t));
            ++t->at<u8>(25);
          }
          break;
        default:
          { disp_mc(P(t), 1001); return; }
      }
    }
    else
    {
      if ( at<u16>(v2, 26) )
      {
        CARDClose(P(&t->at<u8>(40)));
        at<u16>(v2, 26) = 0;
      }
      if ( at<u16>(v2, 24) )
      {
        CARDUnmount(P(t->at<u32>(184)));
        at<u16>(v2, 24) = 0;
      }
      mem<u32>(t) = reinterpret_cast<u32>(&mc_start_check);
      t->at<u8>(24) = 0;
      t->at<u8>(25) = 0;
      t->at<u8>(26) = 0;
      t->at<u8>(27) = 0;
      disp_mc(P(t), 201);
    }
  }
  else
  {
    ex_kill_task(0x242B0000u, 0x242BFFFFu);
    if ( (t->at<u32>(168) & 0x10000000) != 0 )
    {
      t->at<u16>(264) = 0;
      mem<u32>(t) = reinterpret_cast<u32>(&mc_start_check);
    }
    t->at<u8>(24) = 0;
    t->at<u8>(25) = 0;
    t->at<u8>(26) = 0;
    t->at<u8>(27) = 0;
  }
  { disp_mc(P(t), 1001); return; }
}

// 800B222C mc_delete__FP7task_st
void mc_delete(task_st* t) {
    u8* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    s32* v5 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;

  v2 = P(&t->at<u8>(196));
  v3 = t->at<u32>(168);
  if ( ((v3 & 0x20000000) != 0 || (v3 & 0x40000000) != 0) && g_discError )
  {
    mem<u32>(t) = reinterpret_cast<u32>(&mc_slot_select);
    t->at<u8>(24) = 0;
    t->at<u8>(25) = 0;
    t->at<u8>(26) = 0;
    t->at<u8>(27) = 0;
    { disp_mc(P(t), 1001); return; }
  }
  v4 = 0;
  v5 = P((s32*)v2);
  do
  {
    do
      v6 = CARDProbeEx(v4, 0, 0);
    while ( v6 == -1 );
    if ( v6 >= -1 )
    {
      if ( v6 < 1 )
      {
LABEL_11:
        v7 = 1;
        goto LABEL_13;
      }
    }
    else if ( v6 >= -2 )
    {
      goto LABEL_11;
    }
    v7 = 0;
LABEL_13:
    ++v4;
    mem<s32>(v5++) = P(v7);
  }
  while ( v4 < 2 );
  if ( !mem<u32>(&v2[4 * t->at<u32>(184)]) )
  {
    mem<u32>(t) = reinterpret_cast<u32>(&mc_err);
    t->at<u8>(24) = 0;
    t->at<u8>(25) = 0;
    t->at<u8>(26) = 0;
    t->at<u8>(27) = 0;
    { disp_mc(P(t), 1001); return; }
  }
  v8 = (s8)t->at<u8>(24);
  if ( v8 != 2 )
  {
    if ( v8 >= 2 )
    {
      if ( v8 < 4 )
      {
        v10 = t->child_done;
        if ( v10 == 1 )
        {
          v11 = t->at<u32>(168);
          if ( (v11 & 0x10000000) != 0 )
          {
            mem<u32>(t) = reinterpret_cast<u32>(&mc_end);
            t->at<u8>(24) = 0;
            t->at<u8>(25) = 0;
            t->at<u8>(26) = 0;
            t->at<u8>(27) = 0;
          }
          else if ( (v11 & 0x20000000) != 0 )
          {
            if ( at<u16>(v2, 26) )
            {
              CARDClose(P(&t->at<u8>(40)));
              at<u16>(v2, 26) = 0;
            }
            if ( at<u16>(v2, 24) )
            {
              CARDUnmount(P(t->at<u32>(184)));
              at<u16>(v2, 24) = 0;
            }
            mem<u32>(t) = reinterpret_cast<u32>(&mc_mount);
            t->at<u8>(24) = 0;
            t->at<u8>(25) = 0;
            t->at<u8>(26) = 0;
            t->at<u8>(27) = 0;
            at<u16>(v2, 32) = 1;
          }
          else
          {
            mem<u32>(t) = reinterpret_cast<u32>(&mc_slot_select);
            t->at<u8>(24) = 0;
            t->at<u8>(25) = 0;
            t->at<u8>(26) = 0;
            t->at<u8>(27) = 0;
          }
        }
        else if ( v10 >= 100 )
        {
          t->child_done = 0;
          make_kaiwawin(mem<u64>(&t->at<u8>(176)), v10 - 100, P(t));
        }
      }
    }
    else if ( t->at<u8>(24) )
    {
      if ( v8 >= 0 )
      {
        disp_mc(P(t), 254);
        t->at<u32>(192) = P(CARDDeleteAsync(P(t->at<u32>(184)), "RockmanX CM", 0));
        ++t->at<u8>(24);
      }
    }
    else
    {
      disp_mc(P(t), 254);
      g_resetState |= 1u;
      ++t->at<u8>(24);
    }
    { disp_mc(P(t), 1001); return; }
  }
  disp_mc(P(t), 254);
  t->at<u32>(192) = P(CARDGetResultCode(P(t->at<u32>(184))));
  v9 = t->at<u32>(192);
  if ( v9 == -1 )
    { disp_mc(P(t), 1001); return; }
  if ( v9 < -1 )
  {
    if ( v9 == -3 )
    {
      mem<u32>(t) = reinterpret_cast<u32>(&mc_err);
      t->at<u8>(24) = 0;
      t->at<u8>(25) = 0;
      t->at<u8>(26) = 0;
      t->at<u8>(27) = 0;
      { disp_mc(P(t), 1001); return; }
    }
LABEL_34:
    mem<u32>(t) = reinterpret_cast<u32>(&mc_err);
    t->at<u8>(24) = 9;
    t->at<u8>(25) = 0;
    t->at<u8>(26) = 0;
    t->at<u8>(27) = 0;
    { disp_mc(P(t), 1001); return; }
  }
  if ( v9 >= 1 )
    goto LABEL_34;
  if ( (g_resetState & 1) != 0 )
    g_resetState |= 2u;
  t->child_done = 0;
  make_kaiwawin(mem<u64>(&t->at<u8>(176)), 255, P(t));
  ++t->at<u8>(24);
  { disp_mc(P(t), 1001); return; }
}

// 800B25C8 mc_format__FP7task_st
void mc_format(task_st* t) {
    u8* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    s32* v5 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;

  v2 = P(&t->at<u8>(196));
  v3 = t->at<u32>(168);
  if ( ((v3 & 0x20000000) != 0 || (v3 & 0x40000000) != 0) && g_discError )
  {
    mem<u32>(t) = reinterpret_cast<u32>(&mc_slot_select);
    t->at<u8>(24) = 0;
    t->at<u8>(25) = 0;
    t->at<u8>(26) = 0;
    t->at<u8>(27) = 0;
    { disp_mc(P(t), 1001); return; }
  }
  v4 = 0;
  v5 = P((s32*)v2);
  do
  {
    do
      v6 = CARDProbeEx(v4, 0, 0);
    while ( v6 == -1 );
    if ( v6 >= -1 )
    {
      if ( v6 < 1 )
      {
LABEL_11:
        v7 = 1;
        goto LABEL_13;
      }
    }
    else if ( v6 >= -2 )
    {
      goto LABEL_11;
    }
    v7 = 0;
LABEL_13:
    ++v4;
    mem<s32>(v5++) = P(v7);
  }
  while ( v4 < 2 );
  if ( !mem<u32>(&v2[4 * t->at<u32>(184)]) )
  {
    mem<u32>(t) = reinterpret_cast<u32>(&mc_err);
    t->at<u8>(24) = 0;
    t->at<u8>(25) = 0;
    t->at<u8>(26) = 0;
    t->at<u8>(27) = 0;
    { disp_mc(P(t), 1001); return; }
  }
  v8 = (s8)t->at<u8>(24);
  if ( v8 != 2 )
  {
    if ( v8 >= 2 )
    {
      if ( v8 < 4 )
      {
        v11 = t->child_done;
        if ( v11 == 1 )
        {
          if ( (t->at<u32>(168) & 0x10000000) != 0 )
            mem<u32>(t) = reinterpret_cast<u32>(&mc_end);
          else
            mem<u32>(t) = reinterpret_cast<u32>(&mc_slot_select);
          t->at<u8>(24) = 0;
          t->at<u8>(25) = 0;
          t->at<u8>(26) = 0;
          t->at<u8>(27) = 0;
        }
        else if ( v11 >= 100 )
        {
          t->child_done = 0;
          make_kaiwawin(mem<u64>(&t->at<u8>(176)), v11 - 100, P(t));
        }
      }
    }
    else if ( t->at<u8>(24) )
    {
      if ( v8 >= 0 )
      {
        disp_mc(P(t), 218);
        v9 = t->at<u32>(32);
        t->at<u32>(32) = P(v9 - 1);
        if ( !v9 )
        {
          t->at<u32>(192) = P(CARDFormatAsync(P(t->at<u32>(184)), 0));
          ++t->at<u8>(24);
        }
      }
    }
    else
    {
      disp_mc(P(t), 218);
      g_resetState |= 1u;
      ++t->at<u8>(24);
      t->at<u32>(32) = 60;
    }
    { disp_mc(P(t), 1001); return; }
  }
  disp_mc(P(t), 218);
  t->at<u32>(192) = P(CARDGetResultCode(P(t->at<u32>(184))));
  v10 = t->at<u32>(192);
  if ( v10 == -1 )
    { disp_mc(P(t), 1001); return; }
  if ( v10 < -1 )
  {
    if ( v10 == -3 )
    {
      mem<u32>(t) = reinterpret_cast<u32>(&mc_err);
      t->at<u8>(24) = 0;
      t->at<u8>(25) = 0;
      t->at<u8>(26) = 0;
      t->at<u8>(27) = 0;
      { disp_mc(P(t), 1001); return; }
    }
LABEL_35:
    mem<u32>(t) = reinterpret_cast<u32>(&mc_err);
    t->at<u8>(24) = 2;
    t->at<u8>(25) = 0;
    t->at<u8>(26) = 0;
    t->at<u8>(27) = 0;
    { disp_mc(P(t), 1001); return; }
  }
  if ( v10 >= 1 )
    goto LABEL_35;
  if ( (g_resetState & 1) != 0 )
    g_resetState |= 2u;
  t->child_done = 0;
  make_kaiwawin(mem<u64>(&t->at<u8>(176)), 231, P(t));
  ++t->at<u8>(24);
  { disp_mc(P(t), 1001); return; }
}

// 800B290C mc_load__FP7task_st
void mc_load(task_st* t) {
    u8* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    u8* v5 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    u8* v10 = nullptr;
    s32 v11 = 0;
    u32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    u32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    u32 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    u32 v24 = 0;
    u32 v25 = 0;
    u32 v26 = 0;
    u32 v27 = 0;
    s32 v28 = 0;
    s32 v29 = 0;
    s32 v30 = 0;
    s32 v31 = 0;
    u32 v32 = 0;
    s32 v33 = 0;
    s32 v34 = 0;
    s32 v35 = 0;
    s32 v36 = 0;
    s32 v37 = 0;
    u32 v38 = 0;
    s32 v39 = 0;
    s32 v40 = 0;
    u32 v41 = 0;
    s32 v42 = 0;
    s32 v43 = 0;
    u32 v44 = 0;
    u32 v45 = 0;
    u32 v46 = 0;
    u8* v47 = nullptr;
    s32 v48 = 0;
    s32 v49 = 0;
    s32 v50 = 0;

  v2 = P(&t->at<u8>(196));
  v3 = t->at<u32>(168);
  if ( ((v3 & 0x20000000) != 0 || (v3 & 0x40000000) != 0) && g_discError )
  {
    mem<u32>(t) = reinterpret_cast<u32>(&mc_slot_select);
    t->at<u8>(24) = 0;
    t->at<u8>(25) = 0;
    t->at<u8>(26) = 0;
    t->at<u8>(27) = 0;
    { disp_mc(P(t), 1002); return; }
  }
  v4 = 0;
  v5 = P(&t->at<u8>(196));
  do
  {
    do
      v6 = CARDProbeEx(v4, 0, 0);
    while ( v6 == -1 );
    if ( v6 >= -1 )
    {
      if ( v6 < 1 )
      {
LABEL_11:
        v7 = 1;
        goto LABEL_13;
      }
    }
    else if ( v6 >= -2 )
    {
      goto LABEL_11;
    }
    v7 = 0;
LABEL_13:
    ++v4;
    mem<u32>(v5) = v7;
    v5 += 4;
  }
  while ( v4 < 2 );
  if ( mem<u32>(&v2[4 * t->at<u32>(184)]) || t->at<u8>(24) == 4 )
  {
    switch ( t->at<u8>(24) )
    {
      case 0u:
        g_resetState |= 1u;
        disp_mc(P(t), 225);
        ++t->at<u8>(24);
        break;
      case 1u:
        disp_mc(P(t), 225);
        t->at<u32>(192) = P(CARDReadAsync( P(&t->at<u8>(40)), P(t->at<u32>(248) + 0x4000), 0x2000, (t->at<u32>(188) << 13) + 0x4000, 0));
        ++t->at<u8>(24);
        break;
      case 2u:
        disp_mc(P(t), 225);
        t->at<u32>(192) = P(CARDGetResultCode(P(t->at<u32>(184))));
        v8 = t->at<u32>(192);
        if ( v8 )
        {
          if ( v8 != -1 )
          {
            mem<u32>(t) = reinterpret_cast<u32>(&mc_err);
            t->at<u8>(24) = 10;
            t->at<u8>(25) = 0;
            t->at<u8>(26) = 0;
            t->at<u8>(27) = 0;
          }
        }
        else
        {
          ++t->at<u8>(24);
        }
        break;
      case 3u:
        if ( (g_resetState & 1) != 0 )
          g_resetState |= 2u;
        disp_mc(P(t), 225);
        v9 = t->at<u32>(248) + 0x4000;
        v10 = P((u8*)v9);
        v11 = 630;
        do
        {
          *v10 ^= 0x5Au;
          v10[1] ^= 0x5Au;
          v10[2] ^= 0x5Au;
          v10[3] ^= 0x5Au;
          v10[4] ^= 0x5Au;
          v10[5] ^= 0x5Au;
          v10[6] ^= 0x5Au;
          v10[7] ^= 0x5Au;
          v10[8] ^= 0x5Au;
          v10[9] ^= 0x5Au;
          v10 += 10;
          --v11;
        }
        while ( v11 );
        v12 = -1;
        v13 = 0;
        v14 = 787;
        do
        {
          v15 = mem<u8>(v9 + v13 + 2);
          v16 = mem<u8>(v9 + v13 + 3);
          v18 = (v12 >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v12 ^ mem<u8>(v9 + v13))) & 0x3FC));
          v17 = mem<u8>(v9 + v13 + 4);
          v19 = mem<u8>(v9 + v13 + 5);
          v20 = mem<u8>(v9 + v13 + 6);
          v21 = v18 >> 8;
          v22 = mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v18 ^ mem<u8>(v9 + v13 + 1))) & 0x3FC));
          v23 = mem<u8>(v9 + v13 + 7);
          v13 += 8;
          v24 = ((v21 ^ v22) >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v21 ^ v22 ^ v15)) & 0x3FC));
          v25 = (v24 >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v24 ^ v16)) & 0x3FC));
          v26 = (((v25 >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v25 ^ v17)) & 0x3FC))) >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * ((v25 >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v25 ^ v17)) & 0x3FC)) ^ v19)) & 0x3FC));
          v27 = (v26 >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v26 ^ v20)) & 0x3FC));
          v12 = (v27 >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v27 ^ v23)) & 0x3FC));
          --v14;
        }
        while ( v14 );
        if ( ~v12 == mem<u32>(v9 + 6296) )
        {
          set_load_data(P(t->at<u32>(248)));
          t->child_done = 0;
          make_kaiwawin(mem<u64>(&t->at<u8>(176)), 227, P(t));
          ++t->at<u8>(24);
        }
        else
        {
          t->child_done = 0;
          set_string_num(1, P(t->at<u32>(188) + 1));
          make_kaiwawin(mem<u64>(&t->at<u8>(176)), 248, P(t));
          t->at<u8>(24) += 2;
        }
        break;
      case 4u:
        v28 = t->child_done;
        if ( v28 == 1 )
        {
          at<u16>(v2, 28) = 1;
          mem<u32>(t) = reinterpret_cast<u32>(&mc_end);
          t->at<u8>(24) = 0;
          t->at<u8>(25) = 0;
          t->at<u8>(26) = 0;
          t->at<u8>(27) = 0;
        }
        else if ( v28 >= 100 )
        {
          goto LABEL_36;
        }
        break;
      case 5u:
        v28 = t->child_done;
        if ( v28 == 2 )
        {
          v29 = t->at<u32>(248);
          gc_memmove(v29 + 64, (u32)(gc<u8>(0x8031295C)), 6144);
          gc_memmove(v29 + 6208, (u32)(gc<u8>(0x8031415C)), 3072);
          gc_memmove(v29 + 9280, (u32)(gc<u8>(0x80314D5C)), 512);
          v30 = t->at<u32>(188);
          v31 = t->at<u32>(248);
          gc_memset(P(v31 + 40 * v30 + 9808), 0, 40);
          mem<u32>(v31 + 9800) = P(v30);
          v32 = -1;
          v33 = 0;
          v34 = 1266;
          do
          {
            v35 = mem<u8>(v31 + v33 + 2);
            v36 = mem<u8>(v31 + v33 + 3);
            v38 = (v32 >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v32 ^ mem<u8>(v31 + v33))) & 0x3FC));
            v37 = mem<u8>(v31 + v33 + 4);
            v39 = mem<u8>(v31 + v33 + 5);
            v40 = mem<u8>(v31 + v33 + 6);
            v41 = v38 >> 8;
            v42 = mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v38 ^ mem<u8>(v31 + v33 + 1))) & 0x3FC));
            v43 = mem<u8>(v31 + v33 + 7);
            v33 += 8;
            v44 = ((v41 ^ v42) >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v41 ^ v42 ^ v35)) & 0x3FC));
            v45 = (v44 >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v44 ^ v36)) & 0x3FC));
            v46 = (((v45 >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v45 ^ v37)) & 0x3FC))) >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * ((v45 >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v45 ^ v37)) & 0x3FC)) ^ v39)) & 0x3FC));
            v32 = (((v46 >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v46 ^ v40)) & 0x3FC))) >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * ((v46 >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v46 ^ v40)) & 0x3FC)) ^ v43)) & 0x3FC));
            --v34;
          }
          while ( v34 );
          v47 = P((u8*)(v31 + v33));
          v48 = 10132 - v33;
          if ( v33 < 10132 )
          {
            do
            {
              v49 = *v47++;
              v32 = (v32 >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v32 ^ v49)) & 0x3FC));
              --v48;
            }
            while ( v48 );
          }
          mem<u32>(v31 + 10132) = P(~v32);
          ++t->at<u8>(24);
        }
        else if ( v28 == 3 )
        {
          mem<u32>(t) = reinterpret_cast<u32>(&mc_selection);
          t->at<u8>(24) = 0;
          t->at<u8>(25) = 0;
          t->at<u8>(26) = 0;
          t->at<u8>(27) = 0;
        }
        else if ( v28 >= 100 )
        {
LABEL_36:
          t->child_done = 0;
          make_kaiwawin(mem<u64>(&t->at<u8>(176)), v28 - 100, P(t));
        }
        break;
      case 6u:
        g_resetState |= 1u;
        disp_mc(P(t), 254);
        t->at<u32>(192) = P(CARDWriteAsync(P(&t->at<u8>(40)), P(t->at<u32>(248)), 0x4000, 0, 0));
        ++t->at<u8>(24);
        break;
      case 7u:
        disp_mc(P(t), 254);
        t->at<u32>(192) = P(CARDGetResultCode(P(t->at<u32>(184))));
        v50 = t->at<u32>(192);
        if ( v50 )
        {
          if ( v50 != -1 )
          {
            mem<u32>(t) = reinterpret_cast<u32>(&mc_err);
            t->at<u8>(24) = 9;
            t->at<u8>(25) = 0;
            t->at<u8>(26) = 0;
            t->at<u8>(27) = 0;
          }
        }
        else
        {
          mem<u32>(t) = reinterpret_cast<u32>(&mc_selection);
          t->at<u8>(24) = 0;
          t->at<u8>(25) = 0;
          t->at<u8>(26) = 0;
          t->at<u8>(27) = 0;
        }
        break;
      default:
        { disp_mc(P(t), 1002); return; }
    }
  }
  else
  {
    mem<u32>(t) = reinterpret_cast<u32>(&mc_err);
    t->at<u8>(24) = 0;
    t->at<u8>(25) = 0;
    t->at<u8>(26) = 0;
    t->at<u8>(27) = 0;
  }
  { disp_mc(P(t), 1002); return; }
}

// 800B3094 mc_save__FP7task_st
void mc_save(task_st* t) {
    u8* v2 = nullptr;
    u8* v3 = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;
    u8* v6 = nullptr;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;

  v2 = P(&t->at<u8>(24));
  v3 = P(&t->at<u8>(196));
  v4 = t->at<u32>(168);
  if ( ((v4 & 0x20000000) != 0 || (v4 & 0x40000000) != 0) && g_discError )
  {
    mem<u32>(t) = reinterpret_cast<u32>(&mc_slot_select);
    t->at<u8>(24) = 0;
    t->at<u8>(25) = 0;
    t->at<u8>(26) = 0;
    t->at<u8>(27) = 0;
    { disp_mc(P(t), 1002); return; }
  }
  v5 = 0;
  v6 = P(&t->at<u8>(196));
  do
  {
    do
      v7 = CARDProbeEx(v5, 0, 0);
    while ( v7 == -1 );
    if ( v7 >= -1 )
    {
      if ( v7 < 1 )
      {
LABEL_11:
        v8 = 1;
        goto LABEL_13;
      }
    }
    else if ( v7 >= -2 )
    {
      goto LABEL_11;
    }
    v8 = 0;
LABEL_13:
    ++v5;
    mem<u32>(v6) = v8;
    v6 += 4;
  }
  while ( v5 < 2 );
  if ( mem<u32>(&v3[4 * at<u32>(v2, 160)]) )
  {
    v9 = (s8)*v2;
    if ( v9 == 2 )
    {
      disp_mc(P(t), 220);
      at<u32>(v2, 168) = P(CARDGetResultCode(at<u32>(v2, 160)));
      v11 = at<u32>(v2, 168);
      if ( v11 )
      {
        if ( v11 != -1 )
        {
          mem<u32>(t) = reinterpret_cast<u32>(&mc_err);
          t->at<u8>(24) = 10;
          t->at<u8>(25) = 0;
          t->at<u8>(26) = 0;
          t->at<u8>(27) = 0;
        }
      }
      else if ( (s8)v2[1] < 1 )
      {
        --*v2;
      }
      else
      {
        ++*v2;
        v2[1] = 0;
      }
    }
    else if ( v9 >= 2 )
    {
      if ( v9 == 4 )
      {
        v13 = t->child_done;
        if ( v13 == 1 )
        {
          at<u16>(v3, 30) = 1;
          mem<u32>(t) = reinterpret_cast<u32>(&mc_end);
          t->at<u8>(24) = 0;
          t->at<u8>(25) = 0;
          t->at<u8>(26) = 0;
          t->at<u8>(27) = 0;
        }
        else if ( v13 >= 100 )
        {
          t->child_done = 0;
          make_kaiwawin(at<u64>(v2, 152), v13 - 100, P(t));
        }
      }
      else if ( v9 < 4 )
      {
        disp_mc(P(t), 220);
        v12 = at<u32>(v2, 168);
        if ( v12 )
        {
          if ( v12 != -1 )
          {
            mem<u32>(t) = reinterpret_cast<u32>(&mc_err);
            t->at<u8>(24) = 10;
            t->at<u8>(25) = 0;
            t->at<u8>(26) = 0;
            t->at<u8>(27) = 0;
          }
        }
        else
        {
          if ( (g_resetState & 1) != 0 )
            g_resetState |= 2u;
          t->child_done = 0;
          make_kaiwawin(at<u64>(v2, 152), 221, P(t));
          ++*v2;
        }
      }
    }
    else if ( *v2 )
    {
      if ( v9 >= 0 )
      {
        disp_mc(P(t), 220);
        if ( (s8)v2[1] == -1 )
          at<u32>(v2, 168) = P(CARDWriteAsync( P(v2 + 16), P(at<u32>(v2, 224) + 0x4000), 0x2000, (at<u32>(v2, 164) << 13) + 0x4000, 0));
        else
          at<u32>(v2, 168) = P(CARDWriteAsync(P(v2 + 16), P(at<u32>(v2, 224)), 0x4000, 0, 0));
        ++*v2;
        ++v2[1];
      }
    }
    else
    {
      g_resetState |= 1u;
      disp_mc(P(t), 220);
      v10 = at<u32>(v2, 224);
      gc_memmove(v10 + 64, (u32)(gc<u8>(0x8031295C)), 6144);
      gc_memmove(v10 + 6208, (u32)(gc<u8>(0x8031415C)), 3072);
      gc_memmove(v10 + 9280, (u32)(gc<u8>(0x80314D5C)), 512);
      set_save_data(P(mem<u32>(reinterpret_cast<u8*>(v2) + 224)), P(v2));
      ++*v2;
      v2[1] = -1;
    }
  }
  else
  {
    mem<u32>(t) = reinterpret_cast<u32>(&mc_err);
    t->at<u8>(24) = 0;
    t->at<u8>(25) = 0;
    t->at<u8>(26) = 0;
    t->at<u8>(27) = 0;
  }
  { disp_mc(P(t), 1002); return; }
}

// 800B3488 mc_create__FP7task_st
void mc_create(task_st* t) {
    alignas(8) u8 frame_[80] = {};  // original stack layout
    u8 (&v34)[48] = *reinterpret_cast<u8 (*)[48]>(frame_ + 8);
    u8* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    u8* v5 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s64 v11 = 0;
    u32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    u32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    u32 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    u32 v24 = 0;
    u32 v25 = 0;
    u32 v26 = 0;
    u8* v27 = nullptr;
    s32 v28 = 0;
    s32 v29 = 0;
    s32 v30 = 0;
    s32 v31 = 0;
    s32 v32 = 0;

  v2 = P(&t->at<u8>(196));
  v3 = t->at<u32>(168);
  if ( ((v3 & 0x20000000) != 0 || (v3 & 0x40000000) != 0) && g_discError )
  {
    mem<u32>(t) = reinterpret_cast<u32>(&mc_slot_select);
    t->at<u8>(24) = 0;
    t->at<u8>(25) = 0;
    t->at<u8>(26) = 0;
    t->at<u8>(27) = 0;
    { disp_mc(P(t), 1001); return; }
  }
  v4 = 0;
  v5 = P(&t->at<u8>(196));
  do
  {
    do
      v6 = CARDProbeEx(v4, 0, 0);
    while ( v6 == -1 );
    if ( v6 >= -1 )
    {
      if ( v6 < 1 )
      {
LABEL_11:
        v7 = 1;
        goto LABEL_13;
      }
    }
    else if ( v6 >= -2 )
    {
      goto LABEL_11;
    }
    v7 = 0;
LABEL_13:
    ++v4;
    mem<u32>(v5) = v7;
    v5 += 4;
  }
  while ( v4 < 2 );
  if ( mem<u32>(&v2[4 * t->at<u32>(184)]) )
  {
    switch ( t->at<u8>(24) )
    {
      case 0u:
        g_resetState |= 1u;
        disp_mc(P(t), 228);
        ++t->at<u8>(24);
        break;
      case 1u:
        disp_mc(P(t), 228);
        t->at<u32>(192) = P(CARDCreateAsync(P(t->at<u32>(184)), "RockmanX CM", 81920, P(&t->at<u8>(40)), 0));
        ++t->at<u8>(24);
        break;
      case 2u:
        disp_mc(P(t), 228);
        t->at<u32>(192) = P(CARDGetResultCode(P(t->at<u32>(184))));
        v8 = t->at<u32>(192);
        if ( v8 )
        {
          if ( v8 != -1 )
          {
            mem<u32>(t) = reinterpret_cast<u32>(&mc_err);
            t->at<u8>(24) = 10;
            t->at<u8>(25) = 0;
            t->at<u8>(26) = 0;
            t->at<u8>(27) = 0;
          }
        }
        else
        {
          ++t->at<u8>(24);
        }
        break;
      case 3u:
        disp_mc(P(t), 228);
        v9 = t->at<u32>(248);
        gc_memmove(v9 + 64, (u32)(gc<u8>(0x8031295C)), 6144);
        gc_memmove(v9 + 6208, (u32)(gc<u8>(0x8031415C)), 3072);
        gc_memmove(v9 + 9280, (u32)(gc<u8>(0x80314D5C)), 512);
        t->at<u32>(116) = 0;
        t->at<u32>(108) = 64;
        t->at<u8>(106) = P(t->at<u8>(106) & 0xFC | 2);
        t->at<u8>(106) &= ~4u;
        t->at<u16>(112) = P(t->at<u16>(112) & 0xFFFC | 1);
        t->at<u16>(114) = P(t->at<u16>(114) & 0xFFFC | 3);
        t->at<u16>(112) = P(t->at<u16>(112) & 0xFFF3 | 4);
        t->at<u16>(114) = P(t->at<u16>(114) & 0xFFF3 | 0xC);
        t->at<u16>(112) = P(t->at<u16>(112) & 0xFFCF | 0x10);
        t->at<u16>(114) = P(t->at<u16>(114) & 0xFFCF | 0x30);
        t->at<u16>(112) &= 0xFF3Fu;
        t->at<u16>(114) &= 0xFF3Fu;
        v10 = t->at<u32>(248);
        v11 = OSGetTime();
        OSTicksToCalendarTime(v11, P(v34));
        sprintf(P((char*)v10), "Mega Man X Command Mission");
        if ( g_language )
        {
          if ( g_language == 1 )
          {
            sprintf(P((char*)(v10 + 32)), "Donnees de sauvegarde");
          }
          else if ( g_language == 2 )
          {
            sprintf(P((char*)(v10 + 32)), "Speicherdaten");
          }
        }
        else
        {
          sprintf(P((char*)(v10 + 32)), "Save Data");
        }
        gc_memset(P(v10 + 0x4000), 0, 6300);
        gc_memset(P(v10 + 9808), 0, 320);
        v12 = -1;
        mem<u32>(v10 + 9792) = 67642378;
        v13 = 0;
        mem<u32>(v10 + 9796) = 60536;
        mem<u32>(v10 + 9800) = -1;
        mem<u32>(v10 + 9804) = P(t->at<u32>(184));
        mem<u32>(v10 + 10128) = P(g_language);
        v14 = 1266;
        do
        {
          v15 = mem<u8>(v10 + v13 + 2);
          v16 = mem<u8>(v10 + v13 + 3);
          v18 = (v12 >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v12 ^ mem<u8>(v10 + v13))) & 0x3FC));
          v17 = mem<u8>(v10 + v13 + 4);
          v19 = mem<u8>(v10 + v13 + 5);
          v20 = mem<u8>(v10 + v13 + 6);
          v21 = v18 >> 8;
          v22 = mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v18 ^ mem<u8>(v10 + v13 + 1))) & 0x3FC));
          v23 = mem<u8>(v10 + v13 + 7);
          v13 += 8;
          v24 = ((v21 ^ v22) >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v21 ^ v22 ^ v15)) & 0x3FC));
          v25 = (v24 >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v24 ^ v16)) & 0x3FC));
          v26 = (((v25 >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v25 ^ v17)) & 0x3FC))) >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * ((v25 >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v25 ^ v17)) & 0x3FC)) ^ v19)) & 0x3FC));
          v12 = (((v26 >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v26 ^ v20)) & 0x3FC))) >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * ((v26 >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v26 ^ v20)) & 0x3FC)) ^ v23)) & 0x3FC));
          --v14;
        }
        while ( v14 );
        v27 = P((u8*)(v10 + v13));
        v28 = 10132 - v13;
        if ( v13 < 10132 )
        {
          do
          {
            v29 = *v27++;
            v12 = (v12 >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v12 ^ v29)) & 0x3FC));
            --v28;
          }
          while ( v28 );
        }
        mem<u32>(v10 + 10132) = P(~v12);
        ++t->at<u8>(24);
        t->at<u8>(25) = -1;
        break;
      case 4u:
        disp_mc(P(t), 228);
        v30 = (s8)t->at<u8>(25);
        if ( v30 == -1 )
          t->at<u32>(192) = P(CARDWriteAsync(P(&t->at<u8>(40)), P(t->at<u32>(248)), 0x4000, 0, 0));
        else
          t->at<u32>(192) = P(CARDWriteAsync(P(&t->at<u8>(40)), P(t->at<u32>(248) + 0x4000), 0x2000, (v30 << 13) + 0x4000, 0));
        ++t->at<u8>(24);
        ++t->at<u8>(25);
        break;
      case 5u:
        disp_mc(P(t), 228);
        t->at<u32>(192) = P(CARDGetResultCode(P(t->at<u32>(184))));
        v31 = t->at<u32>(192);
        if ( v31 )
        {
          if ( v31 != -1 )
          {
            mem<u32>(t) = reinterpret_cast<u32>(&mc_err);
            t->at<u8>(24) = 10;
            t->at<u8>(25) = 0;
            t->at<u8>(26) = 0;
            t->at<u8>(27) = 0;
          }
        }
        else if ( t->at<u8>(25) == 8 )
        {
          t->at<u32>(192) = P(CARDSetStatusAsync(P(t->at<u32>(184)), P(t->at<u32>(44)), P(&t->at<u8>(60)), 0));
          ++t->at<u8>(24);
          t->at<u8>(25) = 0;
        }
        else
        {
          --t->at<u8>(24);
        }
        break;
      case 6u:
        disp_mc(P(t), 228);
        t->at<u32>(192) = P(CARDGetResultCode(P(t->at<u32>(184))));
        v32 = t->at<u32>(192);
        if ( v32 )
        {
          if ( v32 != -1 )
          {
            mem<u32>(t) = reinterpret_cast<u32>(&mc_err);
            t->at<u8>(24) = 10;
            t->at<u8>(25) = 0;
            t->at<u8>(26) = 0;
            t->at<u8>(27) = 0;
          }
        }
        else
        {
          if ( at<u16>(v2, 26) )
          {
            CARDClose(P(&t->at<u8>(40)));
            at<u16>(v2, 26) = 0;
          }
          if ( (t->at<u32>(168) & 0x10000000) != 0 )
          {
            mem<u16>(&v2[2 * t->at<u32>(184) + 12]) = 0;
            mem<u32>(t) = reinterpret_cast<u32>(&mc_start_check);
            t->at<u8>(24) = 0;
            t->at<u8>(25) = 0;
            t->at<u8>(26) = 0;
            t->at<u8>(27) = 0;
          }
          else
          {
            mem<u32>(t) = reinterpret_cast<u32>(&mc_open);
          }
          t->at<u8>(24) = 0;
          t->at<u8>(25) = 0;
          t->at<u8>(26) = 0;
          t->at<u8>(27) = 0;
        }
        break;
      default:
        { disp_mc(P(t), 1001); return; }
    }
  }
  else
  {
    mem<u32>(t) = reinterpret_cast<u32>(&mc_err);
    t->at<u8>(24) = 0;
    t->at<u8>(25) = 0;
    t->at<u8>(26) = 0;
    t->at<u8>(27) = 0;
  }
  { disp_mc(P(t), 1001); return; }
}

// 800B3BAC mc_open__FP7task_st
void mc_open(task_st* t) {
    alignas(8) u8 frame_[80] = {};  // original stack layout
    u8 (&v60)[48] = *reinterpret_cast<u8 (*)[48]>(frame_ + 8);
    u8* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    u8* v5 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v13 = 0;
    u32* v14 = nullptr;
    s32 v15 = 0;
    u32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;
    u32 v22 = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    u32 v25 = 0;
    s32 v26 = 0;
    s32 v27 = 0;
    u32 v28 = 0;
    u32 v29 = 0;
    u32 v30 = 0;
    u8* v31 = nullptr;
    s32 v32 = 0;
    s32 v33 = 0;
    s32 v34 = 0;
    s32 v35 = 0;
    s32 v36 = 0;
    s32 v37 = 0;
    s64 v38 = 0;
    u32 v39 = 0;
    s32 v40 = 0;
    s32 v41 = 0;
    s32 v42 = 0;
    s32 v43 = 0;
    s32 v44 = 0;
    u32 v45 = 0;
    s32 v46 = 0;
    s32 v47 = 0;
    u32 v48 = 0;
    s32 v49 = 0;
    s32 v50 = 0;
    u32 v51 = 0;
    u32 v52 = 0;
    u32 v53 = 0;
    u8* v54 = nullptr;
    s32 v55 = 0;
    s32 v56 = 0;
    s32 v57 = 0;
    s32 v58 = 0;

  v2 = P(&t->at<u8>(196));
  v3 = t->at<u32>(168);
  if ( ((v3 & 0x20000000) != 0 || (v3 & 0x40000000) != 0) && g_discError )
  {
    mem<u32>(t) = reinterpret_cast<u32>(&mc_slot_select);
    t->at<u8>(24) = 0;
    t->at<u8>(25) = 0;
    t->at<u8>(26) = 0;
    t->at<u8>(27) = 0;
    { disp_mc(P(t), 1001); return; }
  }
  v4 = 0;
  v5 = P(&t->at<u8>(196));
  do
  {
    do
      v6 = CARDProbeEx(v4, 0, 0);
    while ( v6 == -1 );
    if ( v6 >= -1 )
    {
      if ( v6 < 1 )
      {
LABEL_11:
        v7 = 1;
        goto LABEL_13;
      }
    }
    else if ( v6 >= -2 )
    {
      goto LABEL_11;
    }
    v7 = 0;
LABEL_13:
    ++v4;
    mem<u32>(v5) = v7;
    v5 += 4;
  }
  while ( v4 < 2 );
  if ( mem<u32>(&v2[4 * t->at<u32>(184)]) )
  {
    switch ( t->at<u8>(24) )
    {
      case 0u:
        disp_mc(P(t), 201);
        g_resetState |= 1u;
        t->at<u32>(192) = P(CARDOpen(P(t->at<u32>(184)), "RockmanX CM", P(&t->at<u8>(40))));
        v8 = t->at<u32>(192);
        if ( v8 )
        {
          if ( v8 == -4 )
          {
            v9 = t->at<u32>(168);
            if ( (v9 & 0x20000000) != 0 || (v9 & 0x10000000) != 0 )
            {
              ++t->at<u8>(24);
            }
            else if ( v9 >= 0 )
            {
              if ( (v9 & 0x40000000) != 0 )
              {
                mem<u32>(t) = reinterpret_cast<u32>(&mc_err);
                t->at<u8>(24) = 5;
                t->at<u8>(25) = 0;
                t->at<u8>(26) = 0;
                t->at<u8>(27) = 0;
              }
            }
            else
            {
              mem<u32>(t) = reinterpret_cast<u32>(&mc_lang_check);
              t->at<u8>(24) = 0;
              t->at<u8>(25) = 0;
              t->at<u8>(26) = 0;
              t->at<u8>(27) = 0;
            }
          }
          else
          {
            mem<u32>(t) = reinterpret_cast<u32>(&mc_err);
            t->at<u8>(24) = 3;
            t->at<u8>(25) = 0;
            t->at<u8>(26) = 0;
            t->at<u8>(27) = 0;
          }
        }
        else
        {
          at<u16>(v2, 26) = 1;
          t->at<u8>(24) += 2;
        }
        break;
      case 1u:
        disp_mc(P(t), 201);
        v10 = CARDFreeBlocks(P(t->at<u32>(184)), P(v2 + 40), P(v2 + 44));
        at<s32>(v2, 40) /= 0x2000;
        t->at<u32>(192) = P(v10);
        if ( t->at<u32>(192) )
        {
          mem<u32>(t) = reinterpret_cast<u32>(&mc_err);
          t->at<u8>(24) = 6;
          t->at<u8>(25) = 0;
          t->at<u8>(26) = 0;
          t->at<u8>(27) = 0;
        }
        else if ( at<s32>(v2, 40) >= 10 && at<u32>(v2, 44) )
        {
          v11 = t->at<u32>(168);
          if ( (v11 & 0x10000000) != 0 )
            goto LABEL_35;
          if ( v11 >= 0 )
          {
            if ( (v11 & 0x20000000) != 0 )
              t->at<u8>(24) = 20;
          }
          else
          {
            mem<u32>(t) = reinterpret_cast<u32>(&mc_lang_check);
            t->at<u8>(24) = 0;
            t->at<u8>(25) = 0;
            t->at<u8>(26) = 0;
            t->at<u8>(27) = 0;
          }
        }
        else
        {
          mem<u32>(t) = reinterpret_cast<u32>(&mc_err);
          t->at<u8>(24) = 4;
          t->at<u8>(25) = 0;
          t->at<u8>(26) = 0;
          t->at<u8>(27) = 0;
        }
        break;
      case 2u:
        disp_mc(P(t), 201);
        t->at<u32>(192) = P(CARDGetStatus(P(t->at<u32>(184)), P(t->at<u32>(44)), P(&t->at<u8>(60))));
        if ( t->at<u32>(192) )
        {
          mem<u32>(t) = reinterpret_cast<u32>(&mc_err);
          t->at<u8>(24) = 6;
          t->at<u8>(25) = 0;
          t->at<u8>(26) = 0;
          t->at<u8>(27) = 0;
        }
        else if ( t->at<u32>(108) == 64 && !t->at<u32>(116) )
        {
          ++t->at<u8>(24);
        }
        else
        {
          mem<u32>(t) = reinterpret_cast<u32>(&mc_err);
          t->at<u8>(24) = 8;
          t->at<u8>(25) = 0;
          t->at<u8>(26) = 0;
          t->at<u8>(27) = 0;
        }
        break;
      case 3u:
        if ( t->at<s32>(168) >= 0 )
          disp_mc(P(t), 202);
        else
          disp_mc(P(t), 201);
        t->at<u32>(192) = P(CARDReadAsync(P(&t->at<u8>(40)), P(t->at<u32>(248)), 0x4000, 0, 0));
        ++t->at<u8>(24);
        break;
      case 4u:
        if ( t->at<s32>(168) >= 0 )
          disp_mc(P(t), 202);
        else
          disp_mc(P(t), 201);
        t->at<u32>(192) = P(CARDGetResultCode(P(t->at<u32>(184))));
        v13 = t->at<u32>(192);
        if ( v13 )
        {
          if ( v13 != -1 )
          {
            mem<u32>(t) = reinterpret_cast<u32>(&mc_err);
            t->at<u8>(24) = 6;
            t->at<u8>(25) = 0;
            t->at<u8>(26) = 0;
            t->at<u8>(27) = 0;
          }
        }
        else
        {
          ++t->at<u8>(24);
        }
        break;
      case 5u:
        if ( t->at<s32>(168) >= 0 )
          disp_mc(P(t), 202);
        else
          disp_mc(P(t), 201);
        v14 = P(t->at<u32>(248));
        if ( mem<u32>(v14 + (2448)) == 67642378 )
        {
          if ( mem<u32>(v14 + (2449)) == 60536 )
          {
            v16 = -1;
            v17 = 0;
            v18 = 1266;
            do
            {
              v19 = byte2(mem<u32>(v14 + (v17)));
              v20 = lobyte(mem<u32>(v14 + (v17)));
              v22 = (v16 >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v16 ^ hibyte(mem<u32>(v14 + (v17))))) & 0x3FC));
              v21 = hibyte(mem<u32>(v14 + (v17 + 1)));
              v23 = byte1(mem<u32>(v14 + (v17 + 1)));
              v24 = byte2(mem<u32>(v14 + (v17 + 1)));
              v25 = v22 >> 8;
              v26 = mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v22 ^ byte1(mem<u32>(v14 + (v17))))) & 0x3FC));
              v27 = lobyte(mem<u32>(v14 + (v17 + 1)));
              v17 += 2;
              v28 = ((v25 ^ v26) >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v25 ^ v26 ^ v19)) & 0x3FC));
              v29 = (v28 >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v28 ^ v20)) & 0x3FC));
              v30 = (((v29 >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v29 ^ v21)) & 0x3FC))) >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * ((v29 >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v29 ^ v21)) & 0x3FC)) ^ v23)) & 0x3FC));
              v16 = (((v30 >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v30 ^ v24)) & 0x3FC))) >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * ((v30 >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v30 ^ v24)) & 0x3FC)) ^ v27)) & 0x3FC));
              --v18;
            }
            while ( v18 );
            v31 = P((u8*)(v14 + (v17)));
            v32 = 10132 - v17 * 4;
            if ( v17 < 2533 )
            {
              do
              {
                v33 = *v31++;
                v16 = (v16 >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v16 ^ v33)) & 0x3FC));
                --v32;
              }
              while ( v32 );
            }
            if ( mem<u32>(v14 + (2533)) == ~v16 )
            {
              if ( !at<u32>(v2, 36) )
                g_language = mem<u32>(v14 + (2532));
              v15 = 1;
              at<u32>(v2, 36) = 1;
            }
            else
            {
              v15 = 0;
            }
          }
          else
          {
            v15 = 0;
          }
        }
        else
        {
          v15 = 0;
        }
        if ( v15 == 1 )
        {
          v34 = t->at<u32>(168);
          if ( (v34 & 0x10000000) != 0 )
          {
LABEL_35:
            mem<u16>(&v2[2 * t->at<u32>(184) + 12]) = 0;
            mem<u32>(t) = reinterpret_cast<u32>(&mc_start_check);
            t->at<u8>(24) = 0;
            t->at<u8>(25) = 0;
            t->at<u8>(26) = 0;
            t->at<u8>(27) = 0;
          }
          else
          {
            if ( v34 >= 0 )
              mem<u32>(t) = reinterpret_cast<u32>(&mc_selection);
            else
              mem<u32>(t) = reinterpret_cast<u32>(&mc_end);
            t->at<u8>(24) = 0;
            t->at<u8>(25) = 0;
            t->at<u8>(26) = 0;
            t->at<u8>(27) = 0;
          }
        }
        else
        {
          mem<u32>(t) = reinterpret_cast<u32>(&mc_err);
          t->at<u8>(24) = 8;
          t->at<u8>(25) = 0;
          t->at<u8>(26) = 0;
          t->at<u8>(27) = 0;
        }
        break;
      case 6u:
        if ( (g_resetState & 1) != 0 )
          g_resetState |= 2u;
        set_string_dic(0, 10, P(t->at<u32>(184) + 100));
        t->child_done = 0;
        make_kaiwawin(mem<u64>(&t->at<u8>(176)), 244, P(t));
        ++t->at<u8>(24);
        break;
      case 7u:
        v35 = t->child_done;
        if ( v35 == 2 )
        {
          v36 = t->at<u32>(248);
          gc_memmove(v36 + 64, (u32)(gc<u8>(0x8031295C)), 6144);
          gc_memmove(v36 + 6208, (u32)(gc<u8>(0x8031415C)), 3072);
          gc_memmove(v36 + 9280, (u32)(gc<u8>(0x80314D5C)), 512);
          v37 = t->at<u32>(248);
          v38 = OSGetTime();
          OSTicksToCalendarTime(v38, P(v60));
          sprintf(P((char*)v37), "Mega Man X Command Mission");
          if ( g_language )
          {
            if ( g_language == 1 )
            {
              sprintf(P((char*)(v37 + 32)), "Donnees de sauvegarde");
            }
            else if ( g_language == 2 )
            {
              sprintf(P((char*)(v37 + 32)), "Speicherdaten");
            }
          }
          else
          {
            sprintf(P((char*)(v37 + 32)), "Save Data");
          }
          gc_memset(P(v37 + 0x4000), 0, 6300);
          gc_memset(P(v37 + 9808), 0, 320);
          v39 = -1;
          mem<u32>(v37 + 9792) = 67642378;
          v40 = 0;
          mem<u32>(v37 + 9796) = 60536;
          mem<u32>(v37 + 9800) = -1;
          mem<u32>(v37 + 9804) = P(t->at<u32>(184));
          mem<u32>(v37 + 10128) = P(g_language);
          v41 = 1266;
          do
          {
            v42 = mem<u8>(v37 + v40 + 2);
            v43 = mem<u8>(v37 + v40 + 3);
            v45 = (v39 >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v39 ^ mem<u8>(v37 + v40))) & 0x3FC));
            v44 = mem<u8>(v37 + v40 + 4);
            v46 = mem<u8>(v37 + v40 + 5);
            v47 = mem<u8>(v37 + v40 + 6);
            v48 = v45 >> 8;
            v49 = mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v45 ^ mem<u8>(v37 + v40 + 1))) & 0x3FC));
            v50 = mem<u8>(v37 + v40 + 7);
            v40 += 8;
            v51 = ((v48 ^ v49) >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v48 ^ v49 ^ v42)) & 0x3FC));
            v52 = (v51 >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v51 ^ v43)) & 0x3FC));
            v53 = (((v52 >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v52 ^ v44)) & 0x3FC))) >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * ((v52 >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v52 ^ v44)) & 0x3FC)) ^ v46)) & 0x3FC));
            v39 = (((v53 >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v53 ^ v47)) & 0x3FC))) >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * ((v53 >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v53 ^ v47)) & 0x3FC)) ^ v50)) & 0x3FC));
            --v41;
          }
          while ( v41 );
          v54 = P((u8*)(v37 + v40));
          v55 = 10132 - v40;
          if ( v40 < 10132 )
          {
            do
            {
              v56 = *v54++;
              v39 = (v39 >> 8) ^ mem<s32>((char*)(gc<u8>(0x8031255C)) + ((4 * (v39 ^ v56)) & 0x3FC));
              --v55;
            }
            while ( v55 );
          }
          mem<u32>(v37 + 10132) = P(~v39);
          ++t->at<u8>(24);
        }
        else if ( v35 == 3 )
        {
          mem<u32>(t) = reinterpret_cast<u32>(&mc_slot_select);
          t->at<u8>(24) = 0;
          t->at<u8>(25) = 0;
          t->at<u8>(26) = 0;
          t->at<u8>(27) = 0;
        }
        else if ( v35 >= 100 )
        {
          goto LABEL_126;
        }
        break;
      case 8u:
        disp_mc(P(t), 220);
        g_resetState |= 1u;
        t->at<u32>(192) = P(CARDWriteAsync(P(&t->at<u8>(40)), P(t->at<u32>(248)), 0x4000, 0, 0));
        ++t->at<u8>(24);
        break;
      case 9u:
        disp_mc(P(t), 220);
        t->at<u32>(192) = P(CARDGetResultCode(P(t->at<u32>(184))));
        v57 = t->at<u32>(192);
        if ( v57 )
        {
          if ( v57 != -1 )
          {
            mem<u32>(t) = reinterpret_cast<u32>(&mc_err);
            t->at<u8>(24) = 6;
            t->at<u8>(25) = 0;
            t->at<u8>(26) = 0;
            t->at<u8>(27) = 0;
          }
        }
        else
        {
          t->at<u32>(116) = 0;
          t->at<u32>(108) = 64;
          t->at<u8>(106) = P(t->at<u8>(106) & 0xFC | 2);
          t->at<u8>(106) &= ~4u;
          t->at<u16>(112) = P(t->at<u16>(112) & 0xFFFC | 1);
          t->at<u16>(114) = P(t->at<u16>(114) & 0xFFFC | 3);
          t->at<u16>(112) = P(t->at<u16>(112) & 0xFFF3 | 4);
          t->at<u16>(114) = P(t->at<u16>(114) & 0xFFF3 | 0xC);
          t->at<u16>(112) = P(t->at<u16>(112) & 0xFFCF | 0x10);
          t->at<u16>(114) = P(t->at<u16>(114) & 0xFFCF | 0x30);
          t->at<u16>(112) &= 0xFF3Fu;
          t->at<u16>(114) &= 0xFF3Fu;
          t->at<u32>(192) = P(CARDSetStatusAsync(P(t->at<u32>(184)), P(t->at<u32>(44)), P(&t->at<u8>(60)), 0));
          ++t->at<u8>(24);
        }
        break;
      case 0xAu:
        disp_mc(P(t), 220);
        t->at<u32>(192) = P(CARDGetResultCode(P(t->at<u32>(184))));
        v58 = t->at<u32>(192);
        if ( v58 )
        {
          if ( v58 != -1 )
          {
            mem<u32>(t) = reinterpret_cast<u32>(&mc_err);
            t->at<u8>(24) = 6;
            t->at<u8>(25) = 0;
            t->at<u8>(26) = 0;
            t->at<u8>(27) = 0;
          }
        }
        else
        {
          if ( (t->at<u32>(168) & 0x10000000) != 0 )
          {
            mem<u16>(&v2[2 * t->at<u32>(184) + 12]) = 0;
            mem<u32>(t) = reinterpret_cast<u32>(&mc_start_check);
          }
          else
          {
            mem<u32>(t) = reinterpret_cast<u32>(&mc_selection);
          }
          t->at<u8>(24) = 0;
          t->at<u8>(25) = 0;
          t->at<u8>(26) = 0;
          t->at<u8>(27) = 0;
        }
        break;
      case 0x14u:
        if ( (g_resetState & 1) != 0 )
          g_resetState |= 2u;
        t->child_done = 0;
        if ( at<u16>(v2, 32) )
          make_kaiwawin(mem<u64>(&t->at<u8>(176)), 244, P(t));
        else
          make_kaiwawin(mem<u64>(&t->at<u8>(176)), 210, P(t));
        at<u16>(v2, 32) = 0;
        ++t->at<u8>(24);
        break;
      case 0x15u:
        v35 = t->child_done;
        if ( v35 == 2 )
        {
          mem<u32>(t) = reinterpret_cast<u32>(&mc_create);
          t->at<u8>(24) = 0;
          t->at<u8>(25) = 0;
          t->at<u8>(26) = 0;
          t->at<u8>(27) = 0;
        }
        else if ( v35 == 3 )
        {
          mem<u32>(t) = reinterpret_cast<u32>(&mc_slot_select);
          t->at<u8>(24) = 0;
          t->at<u8>(25) = 0;
          t->at<u8>(26) = 0;
          t->at<u8>(27) = 0;
        }
        else if ( v35 >= 100 )
        {
LABEL_126:
          t->child_done = 0;
          make_kaiwawin(mem<u64>(&t->at<u8>(176)), v35 - 100, P(t));
        }
        break;
      default:
        { disp_mc(P(t), 1001); return; }
    }
  }
  else
  {
    if ( t->at<s32>(168) < 0 )
      disp_mc(P(t), 201);
    mem<u32>(t) = reinterpret_cast<u32>(&mc_err);
    t->at<u8>(24) = 0;
    t->at<u8>(25) = 0;
    t->at<u8>(26) = 0;
    t->at<u8>(27) = 0;
  }
  { disp_mc(P(t), 1001); return; }
}

// 800B49D8 mc_mount__FP7task_st
void mc_mount(task_st* t) {
    u8* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    s32* v5 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 i = 0;
    s32 v11 = 0;

  v2 = P(&t->at<u8>(196));
  v3 = t->at<u32>(168);
  if ( ((v3 & 0x20000000) != 0 || (v3 & 0x40000000) != 0) && g_discError )
  {
    mem<u32>(t) = reinterpret_cast<u32>(&mc_slot_select);
    t->at<u8>(24) = 0;
    t->at<u8>(25) = 0;
    t->at<u8>(26) = 0;
    t->at<u8>(27) = 0;
    { disp_mc(P(t), 1001); return; }
  }
  v4 = 0;
  v5 = P((s32*)v2);
  do
  {
    do
      v6 = CARDProbeEx(v4, 0, 0);
    while ( v6 == -1 );
    if ( v6 >= -1 )
    {
      if ( v6 < 1 )
      {
LABEL_11:
        v7 = 1;
        goto LABEL_13;
      }
    }
    else if ( v6 >= -2 )
    {
      goto LABEL_11;
    }
    v7 = 0;
LABEL_13:
    ++v4;
    mem<s32>(v5++) = P(v7);
  }
  while ( v4 < 2 );
  if ( mem<u32>(&v2[4 * t->at<u32>(184)]) )
  {
    v8 = (s8)t->at<u8>(24);
    if ( v8 == 3 )
    {
      disp_mc(P(t), 201);
      t->at<u32>(192) = P(CARDMountAsync(P(t->at<u32>(184)), P(t->at<u32>(244)), 0, 0));
      ++t->at<u8>(24);
    }
    else if ( v8 >= 3 )
    {
      if ( v8 == 5 )
      {
        disp_mc(P(t), 201);
        t->at<u32>(192) = P(CARDGetResultCode(P(t->at<u32>(184))));
        v11 = t->at<u32>(192);
        if ( v11 != -1 )
        {
          if ( v11 >= -1 )
          {
            if ( v11 < 1 )
            {
              mem<u32>(t) = reinterpret_cast<u32>(&mc_open);
              t->at<u8>(24) = 0;
              t->at<u8>(25) = 0;
              t->at<u8>(26) = 0;
              t->at<u8>(27) = 0;
              { disp_mc(P(t), 1001); return; }
            }
          }
          else if ( v11 == -6 )
          {
            mem<u32>(t) = reinterpret_cast<u32>(&mc_err);
            t->at<u8>(24) = 1;
            t->at<u8>(25) = 0;
            t->at<u8>(26) = 0;
            t->at<u8>(27) = 0;
            { disp_mc(P(t), 1001); return; }
          }
          mem<u32>(t) = reinterpret_cast<u32>(&mc_err);
          t->at<u8>(24) = 6;
          t->at<u8>(25) = 0;
          t->at<u8>(26) = 0;
          t->at<u8>(27) = 0;
        }
      }
      else if ( v8 < 5 )
      {
        disp_mc(P(t), 201);
        t->at<u32>(192) = P(CARDGetResultCode(P(t->at<u32>(184))));
        switch ( t->at<u32>(192) )
        {
          case 0xFFFFFFF3:
            at<u16>(v2, 24) = 1;
            mem<u32>(t) = reinterpret_cast<u32>(&mc_err);
            t->at<u8>(24) = 1;
            t->at<u8>(25) = 0;
            t->at<u8>(26) = 0;
            t->at<u8>(27) = 0;
            break;
          case 0xFFFFFFFA:
          case 0:
            at<u16>(v2, 24) = 1;
            t->at<u32>(192) = P(CARDCheckAsync(P(t->at<u32>(184)), 0));
            ++t->at<u8>(24);
            break;
          case 0xFFFFFFFB:
            mem<u32>(t) = reinterpret_cast<u32>(&mc_err);
            t->at<u8>(24) = 6;
            t->at<u8>(25) = 0;
            t->at<u8>(26) = 0;
            t->at<u8>(27) = 0;
            break;
          case 0xFFFFFFFE:
            mem<u32>(t) = reinterpret_cast<u32>(&mc_err);
            t->at<u8>(24) = 7;
            t->at<u8>(25) = 0;
            t->at<u8>(26) = 0;
            t->at<u8>(27) = 0;
            break;
          case 0xFFFFFFFF:
            { disp_mc(P(t), 1001); return; }
          default:
            mem<u32>(t) = reinterpret_cast<u32>(&mc_err);
            t->at<u8>(24) = 6;
            t->at<u8>(25) = 0;
            t->at<u8>(26) = 0;
            t->at<u8>(27) = 0;
            break;
        }
      }
    }
    else if ( v8 == 1 )
    {
      disp_mc(P(t), 201);
      ++t->at<u8>(24);
    }
    else if ( v8 >= 1 )
    {
      disp_mc(P(t), 201);
      v9 = t->at<u32>(184);
      for ( i = CARDProbeEx(v9, P(v2 + 16), P(v2 + 20)); i == -1; i = CARDProbeEx(v9, P(v2 + 16), P(v2 + 20)) )
        ;
      t->at<u32>(192) = P(i);
      if ( t->at<u32>(192) == -2 )
      {
        mem<u32>(t) = reinterpret_cast<u32>(&mc_err);
        t->at<u8>(24) = 7;
        t->at<u8>(25) = 0;
        t->at<u8>(26) = 0;
        t->at<u8>(27) = 0;
      }
      else if ( at<u32>(v2, 20) == 0x2000 )
      {
        ++t->at<u8>(24);
      }
      else
      {
        mem<u32>(t) = reinterpret_cast<u32>(&mc_err);
        t->at<u8>(24) = 0;
        t->at<u8>(25) = 0;
        t->at<u8>(26) = 0;
        t->at<u8>(27) = 0;
      }
    }
    else if ( v8 >= 0 )
    {
      disp_mc(P(t), 201);
      g_resetState |= 1u;
      ++t->at<u8>(24);
    }
  }
  else
  {
    if ( t->at<s32>(168) < 0 )
      disp_mc(P(t), 201);
    mem<u32>(t) = reinterpret_cast<u32>(&mc_err);
    t->at<u8>(24) = 0;
    t->at<u8>(25) = 0;
    t->at<u8>(26) = 0;
    t->at<u8>(27) = 0;
  }
  { disp_mc(P(t), 1001); return; }
}

// 800B4E5C mc_lang_check__FP7task_st
void mc_lang_check(task_st* t) {
    u8* v2 = nullptr;
    s32 v3 = 0;
    u8* v4 = nullptr;
    s32 v5 = 0;
    s32 result = 0;
    s32 v7 = 0;
    s32 v8 = 0;

  v2 = P(&t->at<u8>(196));
  v3 = 0;
  v4 = P(&t->at<u8>(196));
  v5 = t->at<u32>(248);
  do
  {
    do
      result = CARDProbeEx(v3, 0, 0);
    while ( result == -1 );
    if ( result >= -1 )
    {
      if ( result < 1 )
      {
LABEL_7:
        v7 = 1;
        goto LABEL_9;
      }
    }
    else if ( result >= -2 )
    {
      goto LABEL_7;
    }
    v7 = 0;
LABEL_9:
    ++v3;
    mem<u32>(v4) = v7;
    v4 += 4;
  }
  while ( v3 < 2 );
  v8 = t->at<s16>(264);
  if ( v8 == 2 )
  {
    disp_mc(P(t), 201);
    if ( at<u16>(v2, 26) )
    {
      CARDClose(P(&t->at<u8>(40)));
      at<u16>(v2, 26) = 0;
    }
    if ( at<u16>(v2, 24) )
    {
      CARDUnmount(P(t->at<u32>(184)));
      at<u16>(v2, 24) = 0;
    }
    t->at<u32>(184) = 1;
    mem<u16>(&v2[2 * t->at<u32>(184) + 12]) = 0;
    mem<u16>(&v2[2 * t->at<u32>(184) + 8]) = -1;
    mem<u32>(t) = reinterpret_cast<u32>(&mc_mount);
    t->at<u8>(24) = 0;
    t->at<u8>(25) = 0;
    t->at<u8>(26) = 0;
    t->at<u8>(27) = 0;
    result = t->at<s16>(264);
    t->at<u16>(264) = P(result + 1);
  }
  else if ( v8 >= 2 )
  {
    if ( v8 < 4 )
    {
      disp_mc(P(t), 201);
      mem<u32>(t) = reinterpret_cast<u32>(&mc_end);
      t->at<u8>(24) = 0;
      t->at<u8>(25) = 0;
      t->at<u8>(26) = 0;
      t->at<u8>(27) = 0;
      return;
    }
  }
  else if ( t->at<u16>(264) )
  {
    if ( v8 >= 0 )
    {
      disp_mc(P(t), 201);
      if ( at<u16>(v2, 26) )
      {
        CARDClose(P(&t->at<u8>(40)));
        at<u16>(v2, 26) = 0;
      }
      if ( at<u16>(v2, 24) )
      {
        CARDUnmount(P(t->at<u32>(184)));
        at<u16>(v2, 24) = 0;
      }
      t->at<u32>(184) = 0;
      mem<u16>(&v2[2 * t->at<u32>(184) + 12]) = 0;
      mem<u16>(&v2[2 * t->at<u32>(184) + 8]) = -1;
      mem<u32>(t) = reinterpret_cast<u32>(&mc_mount);
      t->at<u8>(24) = 0;
      t->at<u8>(25) = 0;
      t->at<u8>(26) = 0;
      t->at<u8>(27) = 0;
      result = t->at<s16>(264);
      t->at<u16>(264) = P(result + 1);
    }
  }
  else
  {
    disp_mc(P(t), 201);
    if ( (g_resetState & 1) != 0 )
      g_resetState |= 2u;
    if ( at<u16>(v2, 26) )
    {
      CARDClose(P(&t->at<u8>(40)));
      at<u16>(v2, 26) = 0;
    }
    if ( at<u16>(v2, 24) )
    {
      CARDUnmount(P(t->at<u32>(184)));
      at<u16>(v2, 24) = 0;
    }
    at<u16>(v2, 34) = 0;
    mem<u32>(v5 + 9804) = 0;
    result = t->at<s16>(264);
    t->at<u16>(264) = P(result + 1);
  }
  return;
}

// 800B510C mc_start_check__FP7task_st
void mc_start_check(task_st* t) {
    u8* v2 = nullptr;
    s32 v3 = 0;
    u8* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;

  v2 = P(&t->at<u8>(196));
  v3 = 0;
  v4 = P(&t->at<u8>(196));
  v5 = t->at<u32>(248);
  do
  {
    do
      v6 = CARDProbeEx(v3, 0, 0);
    while ( v6 == -1 );
    if ( v6 >= -1 )
    {
      if ( v6 < 1 )
      {
LABEL_7:
        v7 = 1;
        goto LABEL_9;
      }
    }
    else if ( v6 >= -2 )
    {
      goto LABEL_7;
    }
    v7 = 0;
LABEL_9:
    ++v3;
    mem<u32>(v4) = v7;
    v4 += 4;
  }
  while ( v3 < 2 );
  switch ( t->at<u16>(264) )
  {
    case 0:
      disp_mc(P(t), 201);
      if ( (g_resetState & 1) != 0 )
        g_resetState |= 2u;
      if ( at<u16>(v2, 26) )
      {
        CARDClose(P(&t->at<u8>(40)));
        at<u16>(v2, 26) = 0;
      }
      if ( at<u16>(v2, 24) )
      {
        CARDUnmount(P(t->at<u32>(184)));
        at<u16>(v2, 24) = 0;
      }
      at<u16>(v2, 34) = 0;
      mem<u32>(v5 + 9804) = 0;
      t->at<u32>(32) = 60;
      ++t->at<u16>(264);
      break;
    case 1:
      disp_mc(P(t), 201);
      v8 = t->at<u32>(32);
      t->at<u32>(32) = P(v8 - 1);
      if ( !v8 )
      {
        if ( at<u16>(v2, 26) )
        {
          CARDClose(P(&t->at<u8>(40)));
          at<u16>(v2, 26) = 0;
        }
        if ( at<u16>(v2, 24) )
        {
          CARDUnmount(P(t->at<u32>(184)));
          at<u16>(v2, 24) = 0;
        }
        t->at<u32>(184) = 0;
        mem<u16>(&v2[2 * t->at<u32>(184) + 12]) = 0;
        mem<u16>(&v2[2 * t->at<u32>(184) + 8]) = -1;
        set_string_dic(0, 10, P(t->at<u32>(184) + 100));
        mem<u32>(t) = reinterpret_cast<u32>(&mc_mount);
        t->at<u8>(24) = 0;
        t->at<u8>(25) = 0;
        t->at<u8>(26) = 0;
        t->at<u8>(27) = 0;
        ++t->at<u16>(264);
      }
      break;
    case 2:
      disp_mc(P(t), 201);
      if ( at<u16>(v2, 26) )
      {
        CARDClose(P(&t->at<u8>(40)));
        at<u16>(v2, 26) = 0;
      }
      if ( at<u16>(v2, 24) )
      {
        CARDUnmount(P(t->at<u32>(184)));
        at<u16>(v2, 24) = 0;
      }
      t->at<u32>(184) = 1;
      mem<u16>(&v2[2 * t->at<u32>(184) + 12]) = 0;
      mem<u16>(&v2[2 * t->at<u32>(184) + 8]) = -1;
      set_string_dic(0, 10, P(t->at<u32>(184) + 100));
      mem<u32>(t) = reinterpret_cast<u32>(&mc_mount);
      t->at<u8>(24) = 0;
      t->at<u8>(25) = 0;
      t->at<u8>(26) = 0;
      t->at<u8>(27) = 0;
      ++t->at<u16>(264);
      break;
    case 3:
      if ( (g_resetState & 1) != 0 )
        g_resetState |= 2u;
      if ( at<u16>(v2, 26) )
      {
        CARDClose(P(&t->at<u8>(40)));
        at<u16>(v2, 26) = 0;
      }
      if ( at<u16>(v2, 24) )
      {
        CARDUnmount(P(t->at<u32>(184)));
        at<u16>(v2, 24) = 0;
      }
      ex_kill_task(0x242B0000u, 0x242BFFFFu);
      t->child_done = 0;
      v9 = at<s16>(v2, 12);
      if ( (u16)v9 )
      {
        if ( v9 == 5 )
        {
          at<u16>(v2, 34) = 1;
          at<u16>(v2, 8) = -1;
          t->at<u32>(32) = 1;
          t->at<u16>(264) = 1;
        }
        else if ( v9 == 1 && at<u16>(v2, 14) == 1 )
        {
          make_kaiwawin(mem<u64>(&t->at<u8>(176)), 270, P(t));
          t->at<u16>(264) = 6;
        }
        else if ( v9 == 2 && at<u16>(v2, 14) == 2 )
        {
          make_kaiwawin(mem<u64>(&t->at<u8>(176)), 265, P(t));
          t->at<u16>(264) = 6;
        }
        else if ( v9 == 6 && at<u16>(v2, 14) == 6 )
        {
          make_kaiwawin(mem<u64>(&t->at<u8>(176)), 252, P(t));
          t->at<u16>(264) = 6;
        }
        else
        {
          switch ( v9 )
          {
            case 1:
              set_string_dic(0, 10, 100);
              make_kaiwawin(mem<u64>(&t->at<u8>(176)), 207, P(t));
              t->at<u16>(264) = 6;
              break;
            case 2:
              set_string_dic(0, 10, 100);
              make_kaiwawin(mem<u64>(&t->at<u8>(176)), 205, P(t));
              t->at<u16>(264) = 6;
              break;
            case 6:
              set_string_dic(0, 10, 100);
              make_kaiwawin(mem<u64>(&t->at<u8>(176)), 236, P(t));
              t->at<u16>(264) = 6;
              break;
            default:
              v10 = at<s16>(v2, 14);
              if ( (u16)v10 )
              {
                switch ( v10 )
                {
                  case 5:
                    at<u16>(v2, 34) = 1;
                    at<u16>(v2, 10) = -1;
                    t->at<u16>(264) = 2;
                    break;
                  case 1:
                    set_string_dic(0, 10, 101);
                    make_kaiwawin(mem<u64>(&t->at<u8>(176)), 207, P(t));
                    t->at<u16>(264) = 6;
                    break;
                  case 2:
                    set_string_dic(0, 10, 101);
                    make_kaiwawin(mem<u64>(&t->at<u8>(176)), 205, P(t));
                    t->at<u16>(264) = 6;
                    break;
                  case 6:
                    set_string_dic(0, 10, 101);
                    make_kaiwawin(mem<u64>(&t->at<u8>(176)), 236, P(t));
                    t->at<u16>(264) = 6;
                    break;
                  default:
                    if ( v9 == 4 && v10 == 4 && (mem<u32>(v2) == 1 || at<u32>(v2, 4) == 1) )
                    {
                      t->at<u16>(264) = 0;
                    }
                    else
                    {
                      make_kaiwawin(mem<u64>(&t->at<u8>(176)), 261, P(t));
                      t->at<u16>(264) = 6;
                    }
                    break;
                }
              }
              else
              {
                mem<u32>(t) = reinterpret_cast<u32>(&mc_end);
                t->at<u8>(24) = 0;
                t->at<u8>(25) = 0;
                t->at<u8>(26) = 0;
                t->at<u8>(27) = 0;
              }
              break;
          }
        }
      }
      else
      {
        mem<u32>(t) = reinterpret_cast<u32>(&mc_end);
        t->at<u8>(24) = 0;
        t->at<u8>(25) = 0;
        t->at<u8>(26) = 0;
        t->at<u8>(27) = 0;
      }
      break;
    case 4:
      if ( at<u16>(v2, 12) == 4 && at<u16>(v2, 14) == 4 && (mem<u32>(v2) == 1 || at<u32>(v2, 4) == 1) )
        goto LABEL_75;
      v11 = t->child_done;
      if ( v11 == 1 )
      {
        ++t->at<u16>(264);
      }
      else if ( v11 >= 100 )
      {
        goto LABEL_91;
      }
      break;
    case 5:
      t->child_done = 0;
      make_kaiwawin(mem<u64>(&t->at<u8>(176)), 208, P(t));
      ++t->at<u16>(264);
      break;
    case 6:
      if ( at<u16>(v2, 12) == 4 && at<u16>(v2, 14) == 4 && (mem<u32>(v2) == 1 || at<u32>(v2, 4) == 1) )
      {
LABEL_75:
        ex_kill_task(0x242B0000u, 0x242BFFFFu);
        t->at<u16>(264) = 0;
      }
      else
      {
        v11 = t->child_done;
        if ( v11 == 2 )
        {
          mem<u32>(t) = reinterpret_cast<u32>(&mc_end);
          t->at<u8>(24) = 0;
          t->at<u8>(25) = 0;
          t->at<u8>(26) = 0;
          t->at<u8>(27) = 0;
        }
        else if ( v11 == 3 )
        {
          t->at<u16>(264) = 0;
        }
        else if ( v11 >= 100 )
        {
LABEL_91:
          t->child_done = 0;
          make_kaiwawin(mem<u64>(&t->at<u8>(176)), v11 - 100, P(t));
        }
      }
      break;
    default:
      { disp_mc(P(t), 1001); return; }
  }
  { disp_mc(P(t), 1001); return; }
}

// 800B58C8 mc_slot_select__FP7task_st
void mc_slot_select(task_st* t) {
    u8* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    s32* v5 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;

  v2 = P(&t->at<u8>(196));
  v3 = t->at<u32>(168);
  if ( ((v3 & 0x20000000) != 0 || (v3 & 0x40000000) != 0) && g_discError )
  {
    mem<u32>(t) = reinterpret_cast<u32>(&mc_slot_select);
    t->at<u8>(24) = 0;
    t->at<u8>(25) = 0;
    t->at<u8>(26) = 0;
    t->at<u8>(27) = 0;
    goto LABEL_46;
  }
  v4 = 0;
  v5 = P((s32*)v2);
  do
  {
    do
      v6 = CARDProbeEx(v4, 0, 0);
    while ( v6 == -1 );
    if ( v6 >= -1 )
    {
      if ( v6 < 1 )
      {
LABEL_11:
        v7 = 1;
        goto LABEL_13;
      }
    }
    else if ( v6 >= -2 )
    {
      goto LABEL_11;
    }
    v7 = 0;
LABEL_13:
    ++v4;
    mem<s32>(v5++) = P(v7);
  }
  while ( v4 < 2 );
  if ( !t->at<u8>(24) )
  {
    ex_kill_task(0x242B0000u, 0x242BFFFFu);
    if ( (g_resetState & 1) != 0 )
      g_resetState |= 2u;
    if ( at<u16>(v2, 26) )
    {
      CARDClose(P(&t->at<u8>(40)));
      at<u16>(v2, 26) = 0;
    }
    if ( at<u16>(v2, 24) )
    {
      CARDUnmount(P(t->at<u32>(184)));
      at<u16>(v2, 24) = 0;
    }
    at<u16>(v2, 32) = 0;
    ++t->at<u8>(24);
  }
  if ( (g_pad[0].repeat & 2) != 0 || (g_pad[0].repeat & 4) != 0 )
  {
    if ( t->at<u32>(168) != 0x10000000 )
      Se_On(0, 0, 0);
    v8 = t->at<u32>(184) + 1;
    t->at<u32>(184) = P(v8);
    if ( v8 > 1 )
      t->at<u32>(184) = 0;
  }
  else if ( (g_pad[0].repeat & 1) != 0 || (g_pad[0].repeat & 8) != 0 )
  {
    if ( t->at<u32>(168) != 0x10000000 )
      Se_On(0, 0, 0);
    v9 = t->at<u32>(184);
    t->at<u32>(184) = P(v9 - 1);
    if ( v9 - 1 < 0 )
      t->at<u32>(184) = 1;
  }
  if ( (g_pad[0].trig & 0x100) != 0 )
  {
    if ( mem<u32>(&v2[4 * t->at<u32>(184)]) == 1 )
    {
      if ( t->at<u32>(168) != 0x10000000 )
        Se_On(0, 1, 0);
    }
    else if ( t->at<u32>(168) != 0x10000000 )
    {
      Se_On(0, 1, 0);
    }
    set_string_dic(0, 10, P(t->at<u32>(184) + 100));
    mem<u32>(t) = reinterpret_cast<u32>(&mc_mount);
    t->at<u8>(24) = 0;
    t->at<u8>(25) = 0;
    t->at<u8>(26) = 0;
    t->at<u8>(27) = 0;
  }
  else if ( (g_pad[0].trig & 0x200) != 0 )
  {
    if ( t->at<u32>(168) != 0x10000000 )
      Se_On(0, 2, 0);
    mem<u32>(t) = reinterpret_cast<u32>(&mc_end);
    t->at<u8>(24) = 0;
    t->at<u8>(25) = 0;
    t->at<u8>(26) = 0;
    t->at<u8>(27) = 0;
  }
LABEL_46:
  disp_mc(P(t), 209);
  { disp_mc(P(t), 1001); return; }
}

// 800B5C28 mc_selection__FP7task_st
void mc_selection(task_st* t) {
    u8* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32* v6 = nullptr;
    s32 v7 = 0;
    s32 v8 = 0;
    s8 v9 = 0;
    u32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;

  v2 = P(&t->at<u8>(196));
  v4 = t->at<u32>(248);
  v3 = t->at<u32>(168);
  if ( ((v3 & 0x20000000) != 0 || (v3 & 0x40000000) != 0) && g_discError )
  {
    mem<u32>(t) = reinterpret_cast<u32>(&mc_slot_select);
    t->at<u8>(24) = 0;
    t->at<u8>(25) = 0;
    t->at<u8>(26) = 0;
    t->at<u8>(27) = 0;
    { disp_mc(P(t), 1002); return; }
  }
  v5 = 0;
  v6 = P((s32*)v2);
  do
  {
    do
      v7 = CARDProbeEx(v5, 0, 0);
    while ( v7 == -1 );
    if ( v7 >= -1 )
    {
      if ( v7 < 1 )
      {
LABEL_11:
        v8 = 1;
        goto LABEL_13;
      }
    }
    else if ( v7 >= -2 )
    {
      goto LABEL_11;
    }
    v8 = 0;
LABEL_13:
    ++v5;
    mem<s32>(v6++) = P(v8);
  }
  while ( v5 < 2 );
  if ( mem<u32>(&v2[4 * t->at<u32>(184)]) )
  {
    v9 = t->at<u8>(24);
    if ( v9 == 1 )
    {
      if ( (g_pad[0].repeat & 4) != 0 || (g_pad[0].repeat & 2) != 0 )
      {
        if ( t->at<u32>(168) != 0x10000000 )
          Se_On(0, 0, 0);
        v11 = t->at<u32>(188) + 1;
        t->at<u32>(188) = P(v11);
        if ( v11 >= 8 )
          t->at<u32>(188) = 0;
      }
      else if ( (g_pad[0].repeat & 8) != 0 || (g_pad[0].repeat & 1) != 0 )
      {
        if ( t->at<u32>(168) != 0x10000000 )
          Se_On(0, 0, 0);
        v12 = t->at<u32>(188);
        t->at<u32>(188) = P(v12 - 1);
        if ( v12 - 1 < 0 )
          t->at<u32>(188) = 7;
      }
      else if ( (g_pad[0].trig & 0x100) != 0 )
      {
        v13 = t->at<u32>(168);
        if ( (v13 & 0x20000000) != 0 )
        {
          if ( v13 != 0x10000000 )
            Se_On(0, 1, 0);
          if ( mem<u32>(v4 + 40 * t->at<u32>(188) + 9816) )
          {
            t->child_done = 0;
            make_kaiwawin(mem<u64>(&t->at<u8>(176)), 215, P(t));
          }
          else
          {
            t->child_done = 0;
            make_kaiwawin(mem<u64>(&t->at<u8>(176)), 214, P(t));
          }
          ++t->at<u8>(24);
        }
        else if ( (v13 & 0x40000000) != 0 )
        {
          if ( mem<u32>(v4 + 40 * t->at<u32>(188) + 9816) && !challenge_card_refused(t->at<u32>(188)) )  // port: challenge runs (True Ironman)
          {
            if ( v13 != 0x10000000 )
              Se_On(0, 1, 0);
            mem<u32>(t) = reinterpret_cast<u32>(&mc_load);
            t->at<u8>(24) = 0;
            t->at<u8>(25) = 0;
            t->at<u8>(26) = 0;
            t->at<u8>(27) = 0;
          }
          else if ( v13 != 0x10000000 )
          {
            Se_On(0, 3, 0);
          }
        }
      }
      else if ( (g_pad[0].trig & 0x200) != 0 )
      {
        if ( t->at<u32>(168) != 0x10000000 )
          Se_On(0, 2, 0);
        mem<u32>(t) = reinterpret_cast<u32>(&mc_slot_select);
        t->at<u8>(24) = 0;
        t->at<u8>(25) = 0;
        t->at<u8>(26) = 0;
        t->at<u8>(27) = 0;
      }
    }
    else if ( v9 >= 1 )
    {
      if ( v9 < 3 )
      {
        v14 = t->child_done;
        if ( v14 == 2 )
        {
          mem<u32>(t) = reinterpret_cast<u32>(&mc_save);
          t->at<u8>(24) = 0;
          t->at<u8>(25) = 0;
          t->at<u8>(26) = 0;
          t->at<u8>(27) = 0;
        }
        else if ( v14 == 3 )
        {
          t->at<u8>(24) = P(v9 - 1);
        }
        else if ( v14 >= 100 )
        {
          t->child_done = 0;
          make_kaiwawin(mem<u64>(&t->at<u8>(176)), v14 - 100, P(t));
        }
      }
    }
    else if ( v9 >= 0 )
    {
      if ( (g_resetState & 1) != 0 )
        g_resetState |= 2u;
      v10 = mem<u32>(v4 + 9800);
      if ( v10 >= 8 )
        t->at<u32>(188) = 0;
      else
        t->at<u32>(188) = P(v10);
      ++t->at<u8>(24);
    }
    if ( (s8)t->at<u8>(24) <= 1 )
    {
      v15 = t->at<u32>(168);
      if ( (v15 & 0x20000000) != 0 )
      {
        disp_mc(P(t), 213);
      }
      else if ( (v15 & 0x40000000) != 0 )
      {
        if ( !challenge_card_note(t->at<u32>(188)) )  // port: challenge runs (True Ironman)
          disp_mc(P(t), 224);
      }
    }
  }
  else
  {
    mem<u32>(t) = reinterpret_cast<u32>(&mc_err);
    t->at<u8>(24) = 0;
    t->at<u8>(25) = 0;
    t->at<u8>(26) = 0;
    t->at<u8>(27) = 0;
  }
  { disp_mc(P(t), 1002); return; }
}

// 800B6098 memcard00__FP7task_st
void memcard00(task_st* t) {
    s32 v2 = 0;
    u8* v3 = nullptr;
    u8* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    u32 v11 = 0;

  v2 = 0;
  v3 = P(&t->at<u8>(196));
  v4 = P(&t->at<u8>(196));
  t->at<u32>(244) = P(&G<u8>(0x805514C0));
  t->at<u32>(248) = P(&G<u8>(0x8055B4C0));
  v5 = t->at<u32>(248);
  do
  {
    do
      v6 = CARDProbeEx(v2, 0, 0);
    while ( v6 == -1 );
    if ( v6 >= -1 )
    {
      if ( v6 < 1 )
      {
LABEL_7:
        v7 = 1;
        goto LABEL_9;
      }
    }
    else if ( v6 >= -2 )
    {
      goto LABEL_7;
    }
    v7 = 0;
LABEL_9:
    ++v2;
    mem<u32>(v4) = v7;
    v4 += 4;
  }
  while ( v2 < 2 );
  v8 = (s8)t->at<u8>(24);
  if ( v8 == 1 )
  {
    if ( !check_fade() )
      ++t->at<u8>(24);
  }
  else if ( v8 >= 1 )
  {
    if ( v8 < 3 )
    {
      v10 = t->at<u32>(168);
      v11 = v10 & 0xF0000000;
      if ( (v10 & 0xF0000000) == 0x20000000 )
      {
        mem<u32>(t) = reinterpret_cast<u32>(&mc_slot_select);
      }
      else if ( (s32)(v10 & 0xF0000000) >= 0x20000000 )
      {
        if ( v11 == 0x40000000 )
          mem<u32>(t) = reinterpret_cast<u32>(&mc_slot_select);
      }
      else if ( v11 == 0x10000000 )
      {
        t->at<u16>(264) = 0;
        mem<u32>(t) = reinterpret_cast<u32>(&mc_start_check);
      }
      else if ( v11 == 0x80000000 )
      {
        t->at<u32>(184) = 0;
        t->at<u16>(264) = 0;
        mem<u32>(t) = reinterpret_cast<u32>(&mc_lang_check);
      }
      t->at<u8>(24) = 0;
      t->at<u8>(25) = 0;
      t->at<u8>(26) = 0;
      t->at<u8>(27) = 0;
    }
  }
  else if ( v8 >= 0 )
  {
    t->at<u32>(184) = P(mem<u32>(v5 + 9804) & 1);
    if ( t->at<u32>(184) == 1 )
      t->at<u32>(184) = P(mem<u32>(v3) != 1 && at<u32>(v3, 4) == 1);
    set_fade_in();
    v9 = t->at<u32>(168);
    if ( (v9 & 0x20000000) != 0 || (v9 & 0x40000000) != 0 )
    {
      t->at<u32>(272) = P((s16)Check_Stream_Status(2));
      Stream_Start(70);
    }
    ++t->at<u8>(24);
  }
  { disp_mc(P(t), 1001); return; }
}

// 800B62E4 make_memcard__FUlP7task_st
s32 make_memcard(u32 a1, task_st* t) {
    u8* task__FPFP7task_st_vP7task_stUl = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;

  task__FPFP7task_st_vP7task_stUl = P((u8*)make_task( memcard00, P(t), P(t->at<u32>(20) + 1)));
  v4 = P(task__FPFP7task_st_vP7task_stUl);
  v5 = P(task__FPFP7task_st_vP7task_stUl + 196);
  if ( a1 == 2 )
  {
    set_string_dic(8, 10, 105);
    mem<u32>(v4 + 168) = 0x40000000;
  }
  else if ( (s32)a1 >= 2 )
  {
    if ( (s32)a1 < 4 )
      mem<u32>(task__FPFP7task_st_vP7task_stUl + 168) = 0x80000000;
  }
  else if ( a1 )
  {
    if ( (a1 & 0x80000000) == 0 )
    {
      set_string_dic(8, 10, 105);
      mem<u32>(v4 + 168) = 0x20000000;
    }
  }
  else
  {
    set_string_dic(8, 10, 104);
    mem<u32>(v4 + 168) = 0x10000000;
  }
  g_pauseCount = 1;
  { u64 id_ = name2id("subgamen"); v6 = (u32)(id_ >> 32); v7 = (u32)id_; }
  mem<u32>(v4 + 180) = P(v7);
  mem<u32>(v4 + 176) = P(v6);
  mem<u32>(v4 + 188) = 0;
  mem<u32>(v4 + 184) = 0;
  mem<u16>(v5 + 24) = 0;
  mem<u16>(v5 + 26) = 0;
  mem<u16>(v5 + 28) = 0;
  mem<u16>(v5 + 30) = 0;
  mem<u16>(v5 + 32) = 0;
  mem<u16>(v5 + 34) = 0;
  mem<u32>(v5 + 36) = P(mem<u32>(v4 + 168) != 0x80000000);
  mem<u32>(v4 + 268) = 0;
  mem<u16>(v4 + 266) = 4;
  mem<u8>(v4 + 24) = 0;
  mem<u8>(v4 + 25) = 0;
  mem<u8>(v4 + 26) = 0;
  mem<u8>(v4 + 27) = 0;
  return 0;
}

// 800B6448 init_card__Fv
s32 init_card() {
  { CARDInit(); return 0; }
}
