// haken.o: draft translation, see work/tools/dec2cpp.py.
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

// 8008A25C set_hakensaki__Fi
s32 set_hakensaki(s32 a1) {
    char* v1 = nullptr;
    s16 v2 = 0;
    u16* v3 = nullptr;
    s16* v4 = nullptr;
    s16* v5 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    char* v10 = nullptr;

  if ( !*((u8*)&(&g_frameCount)[268] + a1) )
  {
    (&G<u8>(0x804A2490))[a1] = 2;
    v1 = P((char*)(gc<u8>(0x802FD5F0)) + 212 * a1);
    v2 = mem<u16>(reinterpret_cast<u8*>(v1) + 16);
    v3 = P((u16*)&g_frameCount + 5 * a1);
    mem<u16>(v3 + (541)) = P(mem<u16>(reinterpret_cast<u8*>(v1) + 12));
    v4 = P((s16*)((char*)&G<u8>(0x804A249E) + 10 * a1));
    v5 = P((s16*)((char*)&G<u8>(0x804A24A0) + 10 * a1));
    a1 = 0;
    v6 = 0;
    mem<u16>(v3 + (542)) = P(v2);
    mem<u16>(v3 + (543)) = 0;
    mem<u16>(v3 + (544)) = 0;
    v7 = 8;
    do
    {
      if ( mem<u32>(reinterpret_cast<u8*>(v1) + 52) != -1 )
      {
        a1 = mem<s16>(v4);
        mem<s16>(v4) = P(a1 | (1 << (15 - v6)));
      }
      if ( mem<u32>(reinterpret_cast<u8*>(v1) + 148) != -1 )
      {
        a1 = mem<s16>(v5);
        mem<s16>(v5) = P(a1 | (1 << (15 - v6)));
      }
      v8 = mem<u32>(reinterpret_cast<u8*>(v1) + 56);
      v9 = v6 + 1;
      v10 = P(v1 + 4);
      if ( v8 != -1 )
      {
        a1 = mem<s16>(v4);
        mem<s16>(v4) = P(a1 | (1 << (15 - v9)));
      }
      if ( mem<u32>(reinterpret_cast<u8*>(v10) + 148) != -1 )
      {
        a1 = mem<s16>(v5);
        mem<s16>(v5) = P(a1 | (1 << (15 - v9)));
      }
      v1 = P(v10 + 4);
      v6 = v9 + 1;
      --v7;
    }
    while ( v7 );
  }
  return a1;
}

// 8008A364 set_metto__Fi
s32 set_metto(s32 a1) {
    s32* v1 = nullptr;
    s32 v2 = 0;
    s32 v3 = 0;
    u16* v4 = nullptr;
    u16* v5 = nullptr;
    s16 v6 = 0;
    s16 v7 = 0;
    s16 v8 = 0;
    s16 v9 = 0;
    s32 result = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    char* v13 = nullptr;
    s32 v14 = 0;
    char* v15 = nullptr;
    s32 v16 = 0;
    char* v17 = nullptr;
    s32 v18 = 0;
    char* v19 = nullptr;
    s32 v20 = 0;
    char* v21 = nullptr;
    s32 v22 = 0;
    char* v23 = nullptr;
    s32 v24 = 0;
    char* v25 = nullptr;

  v1 = P(&g_frameCount);
  v2 = 0;
  v3 = 0;
  v4 = P((u16*)&g_frameCount + 7 * a1);
  mem<u16>(v4 + (580)) = 1;
  v5 = P((u16*)((char*)(gc<u8>(0x802FDFB0)) + 24 * a1));
  v6 = mem<u16>(v5 + (3));
  mem<u16>(v4 + (581)) = P(mem<u16>(v5 + (2)));
  v7 = mem<u16>(v5 + (4));
  mem<u16>(v4 + (582)) = P(v6);
  v8 = mem<u16>(v5 + (5));
  mem<u16>(v4 + (583)) = P(v7);
  v9 = mem<u16>(v5 + (6));
  mem<u16>(v4 + (584)) = P(v8);
  result = (s16)mem<u16>(v5 + (7));
  mem<u16>(v4 + (585)) = P(v9);
  mem<u16>(v4 + (586)) = P(result);
  v11 = 3;
  do
  {
    if ( mem<u16>(reinterpret_cast<u8*>(v1) + 1160) )
      ++v2;
    v12 = mem<s16>(reinterpret_cast<u8*>(v1) + 1174);
    v13 = P((char*)v1 + 14);
    if ( v12 )
      ++v2;
    v14 = mem<s16>(reinterpret_cast<u8*>(v13) + 1174);
    v15 = P(v13 + 14);
    if ( v14 )
      ++v2;
    v16 = mem<s16>(reinterpret_cast<u8*>(v15) + 1174);
    v17 = P(v15 + 14);
    if ( v16 )
      ++v2;
    v18 = mem<s16>(reinterpret_cast<u8*>(v17) + 1174);
    v19 = P(v17 + 14);
    if ( v18 )
      ++v2;
    v20 = mem<s16>(reinterpret_cast<u8*>(v19) + 1174);
    v21 = P(v19 + 14);
    if ( v20 )
      ++v2;
    v22 = mem<s16>(reinterpret_cast<u8*>(v21) + 1174);
    v23 = P(v21 + 14);
    if ( v22 )
      ++v2;
    v24 = mem<s16>(reinterpret_cast<u8*>(v23) + 1174);
    v25 = P(v23 + 14);
    if ( v24 )
      ++v2;
    v1 = P((s32*)(v25 + 14));
    v3 += 7;
    --v11;
  }
  while ( v11 );
  if ( v2 == 24 )
    return check_target_data(20);
  return result;
}

// 8008A4A0 haken_status_init__Fv
s32 haken_status_init() {
    s32 v0 = 0;
    s32* v1 = nullptr;
    s32 v2 = 0;
    s32* v3 = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;
    char* v6 = nullptr;
    s32 v7 = 0;
    char* v8 = nullptr;
    s32 v9 = 0;
    char* v10 = nullptr;
    s32 v11 = 0;
    char* v12 = nullptr;
    s32 v13 = 0;
    char* v14 = nullptr;
    s32 v15 = 0;
    char* v16 = nullptr;
    s32 v17 = 0;
    char* v18 = nullptr;
    s32 v19 = 0;
    s32 v20 = 0;
    s32* v21 = nullptr;
    s32 v22 = 0;
    s32 v23 = 0;
    char* v24 = nullptr;
    s32 v25 = 0;
    char* v26 = nullptr;
    s32 v27 = 0;
    char* v28 = nullptr;
    s32 v29 = 0;
    char* v30 = nullptr;
    s32 v31 = 0;
    char* v32 = nullptr;
    s32 v33 = 0;
    char* v34 = nullptr;
    s32 v35 = 0;
    char* v36 = nullptr;
    s32 v37 = 0;
    s32 v38 = 0;
    s32 result = 0;
    s32 v40 = 0;
    s32 v41 = 0;
    char* v42 = nullptr;
    s32 v43 = 0;
    char* v44 = nullptr;
    s32 v45 = 0;
    char* v46 = nullptr;
    s32 v47 = 0;
    char* v48 = nullptr;
    s32 v49 = 0;
    char* v50 = nullptr;
    s32 v51 = 0;
    char* v52 = nullptr;
    s32 v53 = 0;
    char* v54 = nullptr;

  gc_memset(P((s32)&G<u8>(0x804A2490)), 0, 1320);
  v0 = 0;
  v1 = P(&g_frameCount);
  v2 = 0;
  v3 = P(&g_frameCount);
  (&G<u8>(0x804A2490))[0] = 0;
  G<u8>(0x804A2491) = 0;
  G<u8>(0x804A2492) = 0;
  G<u8>(0x804A2493) = 0;
  G<u8>(0x804A2494) = 0;
  G<u8>(0x804A2495) = 0;
  G<u8>(0x804A2496) = 0;
  G<u8>(0x804A2497) = 0;
  G<s16>(0x804A24E8) = 1;
  G<s16>(0x804A24EA) = mem<s16>(gc<u8>(0x802FDFB4));
  G<s16>(0x804A24EC) = mem<s16>(gc<u8>(0x802FDFB4) + 2);
  G<s16>(0x804A24EE) = mem<s16>(gc<u8>(0x802FDFB8));
  G<s16>(0x804A24F0) = mem<s16>(gc<u8>(0x802FDFB8) + 2);
  G<s16>(0x804A24F2) = mem<s16>(gc<u8>(0x802FDFBC));
  G<s16>(0x804A24F4) = mem<s16>(gc<u8>(0x802FDFBC) + 2);
  v4 = 3;
  do
  {
    if ( mem<u16>(reinterpret_cast<u8*>(v3) + 1160) )
      ++v0;
    v5 = mem<s16>(reinterpret_cast<u8*>(v3) + 1174);
    v6 = P((char*)v3 + 14);
    if ( v5 )
      ++v0;
    v7 = mem<s16>(reinterpret_cast<u8*>(v6) + 1174);
    v8 = P(v6 + 14);
    if ( v7 )
      ++v0;
    v9 = mem<s16>(reinterpret_cast<u8*>(v8) + 1174);
    v10 = P(v8 + 14);
    if ( v9 )
      ++v0;
    v11 = mem<s16>(reinterpret_cast<u8*>(v10) + 1174);
    v12 = P(v10 + 14);
    if ( v11 )
      ++v0;
    v13 = mem<s16>(reinterpret_cast<u8*>(v12) + 1174);
    v14 = P(v12 + 14);
    if ( v13 )
      ++v0;
    v15 = mem<s16>(reinterpret_cast<u8*>(v14) + 1174);
    v16 = P(v14 + 14);
    if ( v15 )
      ++v0;
    v17 = mem<s16>(reinterpret_cast<u8*>(v16) + 1174);
    v18 = P(v16 + 14);
    if ( v17 )
      ++v0;
    v3 = P((s32*)(v18 + 14));
    v2 += 7;
    --v4;
  }
  while ( v4 );
  if ( v0 == 24 )
    check_target_data(20);
  v19 = 0;
  v20 = 0;
  v21 = P(&g_frameCount);
  G<s16>(0x804A2558) = 1;
  G<s16>(0x804A255A) = mem<s16>(gc<u8>(0x802FE074));
  G<s16>(0x804A255C) = mem<s16>(gc<u8>(0x802FE076));
  G<s16>(0x804A255E) = mem<s16>(gc<u8>(0x802FE078));
  G<s16>(0x804A2560) = mem<s16>(gc<u8>(0x802FE07A));
  G<s16>(0x804A2562) = mem<s16>(gc<u8>(0x802FE07C));
  G<s16>(0x804A2564) = mem<s16>(gc<u8>(0x802FE07E));
  v22 = 3;
  do
  {
    if ( mem<u16>(reinterpret_cast<u8*>(v21) + 1160) )
      ++v19;
    v23 = mem<s16>(reinterpret_cast<u8*>(v21) + 1174);
    v24 = P((char*)v21 + 14);
    if ( v23 )
      ++v19;
    v25 = mem<s16>(reinterpret_cast<u8*>(v24) + 1174);
    v26 = P(v24 + 14);
    if ( v25 )
      ++v19;
    v27 = mem<s16>(reinterpret_cast<u8*>(v26) + 1174);
    v28 = P(v26 + 14);
    if ( v27 )
      ++v19;
    v29 = mem<s16>(reinterpret_cast<u8*>(v28) + 1174);
    v30 = P(v28 + 14);
    if ( v29 )
      ++v19;
    v31 = mem<s16>(reinterpret_cast<u8*>(v30) + 1174);
    v32 = P(v30 + 14);
    if ( v31 )
      ++v19;
    v33 = mem<s16>(reinterpret_cast<u8*>(v32) + 1174);
    v34 = P(v32 + 14);
    if ( v33 )
      ++v19;
    v35 = mem<s16>(reinterpret_cast<u8*>(v34) + 1174);
    v36 = P(v34 + 14);
    if ( v35 )
      ++v19;
    v21 = P((s32*)(v36 + 14));
    v20 += 7;
    --v22;
  }
  while ( v22 );
  if ( v19 == 24 )
    check_target_data(20);
  v37 = 0;
  v38 = 0;
  result = mem<s16>(gc<u8>(0x802FE13E));
  G<s16>(0x804A25C8) = 1;
  G<s16>(0x804A25CA) = mem<s16>(gc<u8>(0x802FE134));
  G<s16>(0x804A25CC) = mem<s16>(gc<u8>(0x802FE136));
  G<s16>(0x804A25CE) = mem<s16>(gc<u8>(0x802FE138));
  G<s16>(0x804A25D0) = mem<s16>(gc<u8>(0x802FE13A));
  G<s16>(0x804A25D2) = mem<s16>(gc<u8>(0x802FE13C));
  G<s16>(0x804A25D4) = mem<s16>(gc<u8>(0x802FE13E));
  v40 = 3;
  do
  {
    if ( mem<u16>(reinterpret_cast<u8*>(v1) + 1160) )
      ++v37;
    v41 = mem<s16>(reinterpret_cast<u8*>(v1) + 1174);
    v42 = P((char*)v1 + 14);
    if ( v41 )
      ++v37;
    v43 = mem<s16>(reinterpret_cast<u8*>(v42) + 1174);
    v44 = P(v42 + 14);
    if ( v43 )
      ++v37;
    v45 = mem<s16>(reinterpret_cast<u8*>(v44) + 1174);
    v46 = P(v44 + 14);
    if ( v45 )
      ++v37;
    v47 = mem<s16>(reinterpret_cast<u8*>(v46) + 1174);
    v48 = P(v46 + 14);
    if ( v47 )
      ++v37;
    v49 = mem<s16>(reinterpret_cast<u8*>(v48) + 1174);
    v50 = P(v48 + 14);
    if ( v49 )
      ++v37;
    v51 = mem<s16>(reinterpret_cast<u8*>(v50) + 1174);
    v52 = P(v50 + 14);
    if ( v51 )
      ++v37;
    v53 = mem<s16>(reinterpret_cast<u8*>(v52) + 1174);
    v54 = P(v52 + 14);
    if ( v53 )
      ++v37;
    v1 = P((s32*)(v54 + 14));
    v38 += 7;
    --v40;
  }
  while ( v40 );
  if ( v37 == 24 )
    return check_target_data(20);
  return result;
}

// 8008A840 disp_get_item_info__FP10HAKEN_WORK
s32 disp_get_item_info(u8* a1) {
    s32 v1 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 result = 0;
    char* v6 = nullptr;
    s32 v7 = 0;
    s16 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    char* str__FPce = nullptr;
    char v17 = 0;
    char v18 = 0;
    s32 v19 = 0;
    char v20 = 0;
    s32 v21 = 0;
    u64 v22 = 0;
    char* v23 = nullptr;
    s32 v24 = 0;
    s16 v25 = 0;
    s16 v26 = 0;

  v3 = 28 * at<s16>(a1, 30);
  v4 = (s8)a1[1];
  result = (s32)&(&g_frameCount)[v3];
  v6 = P((char*)&G<u8>(0x804A2638) + v3 * 4);
  if ( (s8)v4 == 3 )
  {
LABEL_45:
    v17 = v6[75];
    if ( v17 >= 0 && (s8)a1[1] < 4 )
      disp_para_win(v17, 360, 86);
    if ( at<u32>(a1, 8) == 3 )
      disp_kekka(4, 2, P(a1));
LABEL_50:
    v18 = v6[73];
    if ( v18 >= 0 && (s8)a1[1] < 4 )
      disp_para_win(v18, 360, 86);
    v19 = at<u32>(a1, 8);
    if ( v19 == 2 )
    {
      disp_kekka(3, 1, P(a1));
    }
    else if ( v19 == 3 )
    {
      disp_kekka(2, 1, P(a1));
    }
    goto LABEL_57;
  }
  if ( (s8)v4 >= 3 )
  {
    if ( v4 >= 11 )
      return result;
    if ( v4 >= 5 )
    {
      v7 = 0;
      v8 = 46;
      do
      {
        v9 = -1;
        v10 = mem<s16>(reinterpret_cast<u8*>(v6) + 68);
        v11 = at<s16>(a1, 314) + v7;
        if ( v11 >= v10 )
        {
          v13 = mem<s16>(reinterpret_cast<u8*>(v6) + 6);
          if ( v11 >= v10 + v13 )
          {
            if ( v11 < mem<s16>(reinterpret_cast<u8*>(v6) + 42) + v10 + v13 )
            {
              v15 = mem<u32>(&v6[4 * (v11 - v10 - v13) + 44]);
              v9 = (u16)v15;
              v1 = v15 & 0xF0000;
            }
          }
          else
          {
            v14 = mem<u32>(&v6[4 * (v11 - v10) + 8]);
            v9 = (u16)v14;
            v1 = v14 & 0xF0000;
          }
        }
        else
        {
          v12 = mem<s32>(gc<u8>(0x802FD5F0) + 4 * (53 * at<s16>(a1, 30) - 1 + mem<s16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (270) + 2 * (5 * at<s16>(a1, 30)))));
          v9 = (u16)v12;
          v1 = v12 & 0xF0000;
        }
        if ( v9 > 0 )
        {
          if ( v1 == 196608 )
          {
            disp_sprite(361, v8, 995, 0xFFFFFFFF, 17, 6, nullptr);
            disp_dic(385, v8, 11, v9, 0, 255, 6);
          }
          else if ( v1 >= 196608 )
          {
            if ( v1 == 458752 )
            {
              disp_sprite(361, v8, 998, 0xFFFFFFFF, 17, 6, nullptr);
              disp_dic(385, v8, 2, v9, 0, 255, 6);
            }
            else if ( v1 >= 458752 )
            {
              if ( v1 == 0x80000 )
              {
                if ( v9 < 50 || v9 > 199 )
                  disp_sprite(361, v8, 1002, 0xFFFFFFFF, 17, 6, nullptr);
                else
                  disp_sprite(361, v8, 1004, 0xFFFFFFFF, 17, 6, nullptr);
                disp_dic(385, v8, 13, v9, 0, 255, 6);
              }
            }
            else if ( v1 == 0x40000 )
            {
              disp_sprite(361, v8, 1000, 0xFFFFFFFF, 17, 6, nullptr);
              disp_dic(385, v8, 12, v9, 0, 255, 6);
            }
          }
          else if ( v1 == 0x10000 )
          {
            disp_sprite(361, v8, 994, 0xFFFFFFFF, 17, 6, nullptr);
            disp_dic(385, v8, 4, v9, 0, 255, 6);
          }
          else if ( v1 >= 0x10000 )
          {
            if ( v1 == 0x20000 )
            {
              disp_sprite(361, v8, 996, 0xFFFFFFFF, 17, 6, nullptr);
              disp_dic(385, v8, 5, v9, 0, 255, 6);
            }
          }
          else if ( !v1 )
          {
            disp_sprite(361, v8, 997, 0xFFFFFFFF, 17, 6, nullptr);
            disp_dic(385, v8, 3, v9, 0, 255, 6);
          }
        }
        ++v7;
        v8 += 27;
      }
      while ( v7 < 8 );
      str__FPce = P((char*)make_str("%5d", mem<s16>(reinterpret_cast<u8*>(v6) + 66)));
      print_number_font(456, 280, P(str__FPce), 0, 6);
    }
    disp_sprite(360, 280, 555, 0xFFFFFFFF, 18, 6, nullptr);
    disp_sprite(351, 15, 526, 0xFFFFFFFF, 18, 6, nullptr);
    goto LABEL_45;
  }
  if ( v4 != 1 )
  {
    if ( v4 < 1 )
    {
      if ( v4 < 0 )
        return result;
      goto LABEL_66;
    }
    goto LABEL_50;
  }
LABEL_57:
  v20 = v6[71];
  if ( v20 >= 0 && (s8)a1[1] < 4 )
    disp_para_win(v20, 360, 86);
  v21 = at<u32>(a1, 8);
  switch ( v21 )
  {
    case 1:
      disp_kekka(2, 0, P(a1));
      break;
    case 2:
      disp_kekka(1, 0, P(a1));
      break;
    case 3:
      disp_kekka(0, 0, P(a1));
      break;
  }
LABEL_66:
  v22 = name2id("haken");
  disp_mes(93, 22, v22, at<u16>(a1, 30), 0, 255, 6);
  disp_sprite(17, 58, 484, 0xFFFFFFFF, 18, -1, nullptr);
  disp_sprite(17, 160, 485, 0xFFFFFFFF, 18, -1, nullptr);
  disp_sprite(15, 15, 489, 0xFFFFFFFF, 18, -1, nullptr);
  v23 = P(v6);
  v24 = 0;
  v25 = 67;
  v26 = 66;
  do
  {
    result = (u8)v23[71];
    if ( (result & 0x80u) == 0 )
    {
      disp_dic(60, v25, 12, mem<s16>((u32)((gc<u8>(0x802FDFB0))) + 2 * (12 * (s8)result)), 0, 255, 5);
      result = mem<s16>((gc<u8>(0x802FDFB0)) + 2 * (12 * v23[71] + 1));
      if ( (u16)result )
      {
        if ( result == 1 )
        {
          disp_sprite(28, v26, 494, 0xFFFFFFFF, 17, 5, nullptr);
        }
        else if ( result == 2 )
        {
          disp_sprite(28, v26, 495, 0xFFFFFFFF, 17, 5, nullptr);
        }
      }
      else
      {
        disp_sprite(28, v26, 493, 0xFFFFFFFF, 17, 5, nullptr);
      }
    }
    ++v24;
    v25 += 29;
    v26 += 29;
    v23 += 2;
  }
  while ( v24 < 3 );
  return result;
}

// 8008AF28 disp_kekka__FssP10HAKEN_WORK
s32 disp_kekka(s16 a1, s16 a2, u8* a3) {
    s32 v4 = 0;
    s32 v7 = 0;
    char* v8 = nullptr;
    s32 v9 = 0;
    s16 v10 = 0;
    char* v11 = nullptr;
    s32 v12 = 0;
    s8 v13 = 0;
    s16 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s16 v17 = 0;
    u32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;
    s16 v22 = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    s16 v25 = 0;
    s32 v26 = 0;
    s32 v27 = 0;
    s16 v28 = 0;
    s32 v29 = 0;
    s32 v30 = 0;
    s16 v31 = 0;
    char* v32 = nullptr;
    f64 v33 = 0;
    u32 v34 = 0;
    u8* v35 = nullptr;
    s32 v36 = 0;
    s16 v39 = 0;

  v4 = a2;
  v7 = 12 * a2;
  v8 = P((char*)&G<u8>(0x804A2638) + 112 * at<s16>(a3, 30));
  v9 = mem<s16>(&v8[v7 + 80]);
  v39 = mem<s16>(gc<u8>(0x80252990));
  if ( v9 <= 0 )
  {
    v11 = P(&v8[v7]);
    if ( mem<s16>(&v8[v7 + 82]) <= 0 )
    {
      if ( mem<s16>(reinterpret_cast<u8*>(v11) + 84) <= 0 )
      {
        if ( mem<s16>(reinterpret_cast<u8*>(v11) + 86) <= 0 )
          v10 = 0;
        else
          v10 = 511;
      }
      else
      {
        v10 = 507;
      }
    }
    else
    {
      v10 = 509;
    }
  }
  else
  {
    v10 = 505;
  }
  if ( v10 )
  {
    v12 = 2 * a2;
    if ( !v8[v12 + 70] )
    {
      if ( (mem<s32>(gc<u8>(0x804A2060) + 4 * (0)) & 0x3Cu) < 0x1E )
      {
        disp_sprite(mem<u16>(gc<u8>(0x80252988) + 2 * (a1)) + 20, 228, v10 + 1, 0xFFFFFFFF, 18, 5, nullptr);
        v13 = a3[1];
        if ( v13 == a2 + 1 && v13 < 4 )
        {
          v14 = mem<u16>(&v8[v7 + 78]);
          if ( v14 )
          {
            v15 = mem<s16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (291) + 2 * (7 * v8[v12 + 71]));
            if ( v15 < 100 )
            {
              v16 = 0;
              v17 = 472;
              v18 = (s32)((u64)(1717986919LL * (s16)(v14 + (s16)v15 % 10)) >> 32) >> 2;
              v19 = v18 + (v18 >> 31);
              while ( v16 < v19 )
              {
                disp_sprite( v17 + 8 * (mem<s16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (291) + 2 * (7 * v8[v12 + 71])) / 10), 99, 504, 0xFFFFFFFF, 17, 3, nullptr);
                v17 += 8;
                ++v16;
              }
            }
          }
          v20 = mem<s16>(&v8[v7 + 80]);
          if ( (u16)v20 )
          {
            v21 = 0;
            v22 = 472;
            while ( v21 < v20 )
            {
              disp_sprite( v22 + 8 * mem<u16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (291) + 2 * (7 * v8[v12 + 71] + 1)), 130, 504, 0xFFFFFFFF, 17, 3, nullptr);
              v22 += 8;
              ++v21;
            }
          }
          v23 = mem<s16>(&v8[v7 + 82]);
          if ( (u16)v23 )
          {
            v24 = 0;
            v25 = 472;
            while ( v24 < v23 )
            {
              disp_sprite( v25 + 8 * mem<u16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (292) + 2 * (7 * v8[v12 + 71])), 161, 504, 0xFFFFFFFF, 17, 3, nullptr);
              v25 += 8;
              ++v24;
            }
          }
          v26 = mem<s16>(&v8[v7 + 84]);
          if ( (u16)v26 )
          {
            v27 = 0;
            v28 = 472;
            while ( v27 < v26 )
            {
              disp_sprite( v28 + 8 * mem<u16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (292) + 2 * (7 * v8[v12 + 71] + 1)), 192, 504, 0xFFFFFFFF, 17, 3, nullptr);
              v28 += 8;
              ++v27;
            }
          }
          v29 = mem<s16>(&v8[v7 + 86]);
          if ( (u16)v29 )
          {
            v30 = 0;
            v31 = 472;
            while ( v30 < v29 )
            {
              disp_sprite( v31 + 8 * mem<u16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (293) + 2 * (7 * v8[v12 + 71])), 223, 504, 0xFFFFFFFF, 17, 3, nullptr);
              v31 += 8;
              ++v30;
            }
          }
        }
      }
      else
      {
        disp_sprite(mem<u16>(gc<u8>(0x80252988) + 2 * (a1)) + 20, 228, v10, 0xFFFFFFFF, 18, 5, nullptr);
      }
    }
  }
  unit_matrix(P(&a3[48 * v4 + 44]));
  v32 = P(&v8[2 * v4 + 71]);
  v33 = (f32)(mem<f32>(gc<u8>(0x802FD430) + 4 * (4 * *v32 + 2)) / 100.0f);
  scale_matrix(v33, v33, v33, P(&a3[48 * v4 + 44]));
  if ( v8[2 * v4 + 70] )
  {
    disp_sprite(277, 29 * a2 + 66, 498, 0xFFFFFFFF, 18, 4, nullptr);
    v35 = P(&a3[4 * v4]);
    v34 = -2139062017;
    mem<u16>(at<u32>(v35, 236) + 8) = 1;
    mem<u16>(at<u32>(v35, 236) + 12) = 0;
    mem<u16>(at<u32>(v35, 236) + 14) = 1;
    set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v35) + 236)));
  }
  else
  {
    disp_sprite(277, 29 * a2 + 66, 497, 0xFFFFFFFF, 18, 4, nullptr);
    if ( mem<s32>(gc<u8>(0x804A2060) + 4 * (0)) % 0xB4u < 4 )
      disp_sprite(277, 29 * a2 + 66, (mem<s32>(gc<u8>(0x804A2060) + 4 * (0)) & 3) + 517, 0xFFFFFFFF, 18, 3, nullptr);
    rot_y_matrix(-1820, P(&a3[48 * v4 + 44]));
    v34 = -1;
    if ( !g_pauseCount )
      do_chr_anim(P(mem<u32>(&a3[4 * v4 + 236])));
  }
  trans_matrix((f32)(-4800.0f + mem<f32>(gc<u8>(0x80252994) + 4 * (a1))), 1200.0f, 47000.0f, P(&a3[48 * v4 + 44]));
  disp_selecteob( P(&a3[48 * v4 + 44]), P((u8*)(mem<u32>(&a3[4 * v4 + 236]) + 792)), P((u8*)(mem<u32>(&a3[4 * v4 + 236]) + 3864)), *(u64*)mem<u32>(&a3[4 * v4 + 236]), v34, -19, 13);
  v36 = mem<s16>(gc<u8>(0x80252988) + 2 * (a1));
  disp_sprite(v36 + 15, 281, 492, 0xFFFFFFFF, 18, 6, nullptr);
  if ( mem<s16>((u32)(&G<s32>(0x804A24EA)) + 2 * (7 * *v32)) < 10 )
  {
    disp_sprite(v36 + 26, 288, 549, 0xFFFFFFFF, 18, 5, nullptr);
    b_disp_menu_num(v36 + 48, 288, 1, mem<s16>((u32)(&G<s32>(0x804A24EA)) + 2 * (7 * *v32)), 0xFFFFFFFF, 17, 3);
  }
  else
  {
    disp_sprite(v36 + 26, 285, 496, 0xFFFFFFFF, 18, 5, nullptr);
    disp_sprite(v36 + 10, 283, ((mem<s32>(gc<u8>(0x804A2060) + 4 * (0)) % 0x14u) >> 2) + 521, 0xFFFFFFFF, 18, 4, nullptr);
  }
  if ( mem<s16>((u32)(&G<s32>(0x804A24EA)) + 2 * (7 * *v32)) + mem<s16>(&v8[v7 + 76]) < 10 )
  {
    disp_sprite(v36 + 78, 288, 549, 0xFFFFFFFF, 18, 5, nullptr);
    return b_disp_menu_num( v36 + 99, 288, 1, mem<s16>((u32)(&G<s32>(0x804A24EA)) + 2 * (7 * *v32)) + mem<s16>(&v8[v7 + 76]), 0xFFFFFFFF, 17, 3);
  }
  else
  {
    disp_sprite(v36 + 78, 285, 496, 0xFFFFFFFF, 18, 5, nullptr);
    { disp_sprite( v36 + 62, 283, ((mem<s32>(gc<u8>(0x804A2060) + 4 * (0)) % 0x14u) >> 2) + 521, 0xFFFFFFFF, 18, 4, nullptr); return 0; }
  }
}

// 8008B77C disp_haken_check__FP10HAKEN_WORK
s32 disp_haken_check(u8* a1) {
    alignas(8) u8 frame_[112] = {};  // original stack layout
    u32& v27 = *reinterpret_cast<u32*>(frame_ + 28);
    u8 (&v28)[2] = *reinterpret_cast<u8 (*)[2]>(frame_ + 32);
    s16& v29 = *reinterpret_cast<s16*>(frame_ + 34);
    s16& v30 = *reinterpret_cast<s16*>(frame_ + 36);
    s16& v31 = *reinterpret_cast<s16*>(frame_ + 38);
    s16& v32 = *reinterpret_cast<s16*>(frame_ + 40);
    s16& v33 = *reinterpret_cast<s16*>(frame_ + 42);
    u64 v2 = 0;
    s32 v3 = 0;
    s16 v4 = 0;
    u64 v5 = 0;
    s32 v6 = 0;
    u8* v7 = nullptr;
    u8* v8 = nullptr;
    u8* v9 = nullptr;
    u32* v10 = nullptr;
    s32 v11 = 0;
    s16 v12 = 0;
    s16 v13 = 0;
    s16 v14 = 0;
    s16 v15 = 0;
    s32 result = 0;
    char* str__FPce = nullptr;
    s32 v18 = 0;
    f64 v19 = 0;
    s32 i = 0;
    s32 j = 0;
    s32 k = 0;
    s32 m = 0;
    s32 n = 0;
    s32 ii = 0;

  v27 = mem<s32>(gc<u8>(0x80252984));
  v2 = name2id("haken");
  print_mes2(93, 22, 24, -1, -1, v2, at<u16>(a1, 30), 4);
  disp_sprite(14, 14, 481, 0xFFFFFFFF, 18, 6, nullptr);
  disp_sprite(10, 127, 483, 0xFFFFFFFF, 18, 6, nullptr);
  disp_sprite(312, 13, 484, 0xFFFFFFFF, 18, -1, nullptr);
  disp_sprite(312, 153, 485, 0xFFFFFFFF, 18, -1, nullptr);
  v3 = 0;
  v4 = 138;
  do
  {
    v5 = name2id("haken");
    print_mes2(42, v4, 24, -1, -1, v5, v3++ + 36, 5);
    v4 += 31;
  }
  while ( v3 < 5 );
  gc_memset(P((s32)v28), 0, 12);
  v6 = (a1[249] & 0x80u) == 0;
  if ( (a1[251] & 0x80u) == 0 )
    ++v6;
  if ( (a1[253] & 0x80u) == 0 )
    ++v6;
  v7 = P(a1);
  v8 = P(a1);
  v9 = P(a1);
  v10 = P(gc<u8>(0x80252978));
  v11 = 0;
  v12 = 22;
  v13 = 23;
  v14 = 27;
  v15 = 21;
  do
  {
    result = v7[249];
    if ( (result & 0x80u) != 0 )
      goto LABEL_57;
    disp_dic(356, v12, 12, mem<s16>((u32)((gc<u8>(0x802FDFB0))) + 2 * (12 * (s8)result)), 0, 255, 6);
    if ( mem<s16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (290) + 2 * (7 * (s8)v7[249] + 1)) < 10 )
    {
      disp_sprite(576, v14, 549, 0xFFFFFFFF, 18, 6, nullptr);
      str__FPce = P((char*)make_str("%2d", mem<s16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (290) + 2 * (7 * (s8)v7[249] + 1))));
      print_number_font(580, v13, P(str__FPce), 0, 6);
    }
    else
    {
      disp_sprite(580, v13, 496, 0xFFFFFFFF, 18, 6, nullptr);
      disp_sprite(564, v13 - 2, ((mem<s32>(gc<u8>(0x804A2060) + 4 * (0)) % 0x14u) >> 2) + 521, 0xFFFFFFFF, 18, 5, nullptr);
    }
    v18 = mem<s16>((u32)((gc<u8>(0x802FDFB0))) + 2 * (12 * (s8)v7[249] + 1));
    if ( (u16)v18 )
    {
      if ( v18 == 1 )
      {
        disp_sprite(323, v15, 494, 0xFFFFFFFF, 17, 6, nullptr);
      }
      else if ( v18 == 2 )
      {
        disp_sprite(323, v15, 495, 0xFFFFFFFF, 17, 6, nullptr);
      }
    }
    else
    {
      disp_sprite(323, v15, 493, 0xFFFFFFFF, 17, 6, nullptr);
    }
    unit_matrix(P(v8 + 44));
    v19 = (f32)(mem<f32>(gc<u8>(0x802FD430) + 4 * (4 * (s8)v7[249] + 2)) / 100.0f);
    scale_matrix(v19, v19, v19, P(v8 + 44));
    rot_y_matrix(1820, P(v8 + 44));
    do_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v9) + 236)));
    if ( !v11 )
    {
      if ( v6 != 1 )
      {
        if ( v6 == 2 )
        {
          trans_matrix(1950.0f, 1000.0f, 47000.0f, P(v8 + 44));
        }
        else if ( v6 == 3 )
        {
          trans_matrix(1000.0f, 1000.0f, 47000.0f, P(v8 + 44));
        }
        goto LABEL_32;
      }
LABEL_20:
      trans_matrix(2900.0f, 1000.0f, 47000.0f, P(v8 + 44));
      goto LABEL_32;
    }
    if ( v11 != 1 )
    {
      if ( v11 == 2 )
        trans_matrix(4800.0f, 1000.0f, 47000.0f, P(v8 + 44));
      goto LABEL_32;
    }
    if ( v6 == 2 )
    {
      trans_matrix(3850.0f, 1000.0f, 47000.0f, P(v8 + 44));
    }
    else if ( v6 == 3 )
    {
      goto LABEL_20;
    }
LABEL_32:
    disp_selecteob( P(v8 + 44), P((u8*)(at<u32>(v9, 236) + 792)), P((u8*)(at<u32>(v9, 236) + 3864)), *(u64*)at<u32>(v9, 236), 0xFFFFFFFF, -19, 13);
    for ( i = 0; i < mem<s16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (291) + 2 * (7 * (s8)v7[249])) / 10; ++i )
    {
      if ( v29 < 18 )
        disp_sprite(8 * v29++ + 122, 140, 504, P(mem<u32>(v10)), 17, 5, nullptr);
    }
    for ( j = 0; j < mem<s16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (291) + 2 * (7 * (s8)v7[249] + 1)); ++j )
    {
      if ( v30 < 18 )
        disp_sprite(8 * v30++ + 122, 171, 504, P(mem<u32>(v10)), 17, 5, nullptr);
    }
    for ( k = 0; k < mem<s16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (292) + 2 * (7 * (s8)v7[249])); ++k )
    {
      if ( v31 < 18 )
        disp_sprite(8 * v31++ + 122, 202, 504, P(mem<u32>(v10)), 17, 5, nullptr);
    }
    for ( m = 0; m < mem<s16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (292) + 2 * (7 * (s8)v7[249] + 1)); ++m )
    {
      if ( v32 < 18 )
        disp_sprite(8 * v32++ + 122, 233, 504, P(mem<u32>(v10)), 17, 5, nullptr);
    }
    for ( n = 0; ; ++n )
    {
      result = (s32)&g_frameCount + 14 * (s8)v7[249];
      if ( n >= mem<s16>(result + 1172) )
        break;
      if ( v33 < 18 )
        disp_sprite(8 * v33++ + 122, 264, 504, P(mem<u32>(v10)), 17, 5, nullptr);
    }
LABEL_57:
    ++v11;
    v7 += 2;
    v12 += 29;
    v13 += 29;
    v14 += 29;
    v15 += 29;
    v8 += 48;
    v9 += 4;
    ++v10;
  }
  while ( v11 < 3 );
  for ( ii = 0; ii < at<s16>(a1, 260); ++ii )
  {
    if ( v29 < 18 )
    {
      disp_sprite(8 * v29 + 122, 140, 504, v27, 17, 5, nullptr);
      result = v29++;
    }
    if ( v30 < 18 )
    {
      disp_sprite(8 * v30 + 122, 171, 504, v27, 17, 5, nullptr);
      result = v30++;
    }
    if ( v31 < 18 )
    {
      disp_sprite(8 * v31 + 122, 202, 504, v27, 17, 5, nullptr);
      result = v31++;
    }
    if ( v32 < 18 )
    {
      disp_sprite(8 * v32 + 122, 233, 504, v27, 17, 5, nullptr);
      result = v32++;
    }
    if ( v33 < 18 )
    {
      disp_sprite(8 * v33 + 122, 264, 504, v27, 17, 5, nullptr);
      result = v33++;
    }
  }
  return result;
}

// 8008C024 disp_member__FP10HAKEN_WORK
s32 disp_member(u8* a1) {
    s32 v2 = 0;
    s16 v3 = 0;
    s16 v4 = 0;
    s16 v5 = 0;
    s16 v6 = 0;
    s16 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    char* str__FPce = nullptr;
    s32 v11 = 0;
    u64 v12 = 0;
    u64 v13 = 0;

  v2 = 0;
  v3 = 45;
  v4 = 48;
  v5 = 49;
  v6 = 42;
  v7 = 44;
  do
  {
    v8 = at<s16>(a1, 314) + v2;
    if ( mem<u16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (290) + 2 * (7 * v8)) )
    {
      if ( (s8)a1[249] == (s16)v8 )
        v9 = 1;
      else
        v9 = (s8)a1[251] == (s16)v8 || (s8)a1[253] == (s16)v8;
      if ( v9 )
        disp_sprite(304, v3 - 2, 529, 0xFFFFu, 18, 4, nullptr);
      disp_dic(337, v3, 12, mem<s16>((u32)((gc<u8>(0x802FDFB0))) + 2 * (12 * at<s16>(a1, 314) + 12 * v2)), 0, 255, 6);
      if ( mem<s16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (290) + 2 * (7 * at<s16>(a1, 314) + 7 * v2 + 1)) < 10 )
      {
        disp_sprite(557, v5, 549, 0xFFFFFFFF, 18, 6, nullptr);
        str__FPce = P((char*)make_str( "%2d", mem<s16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (290) + 2 * (7 * at<s16>(a1, 314) + 7 * v2 + 1))));
        print_number_font(565, v3, P(str__FPce), 0, 6);
      }
      else
      {
        disp_sprite(562, v4, 496, 0xFFFFFFFF, 18, 6, nullptr);
        disp_sprite(546, v4 - 2, ((mem<s32>(gc<u8>(0x804A2060) + 4 * (0)) % 0x14u) >> 2) + 521, 0xFFFFFFFF, 18, 5, nullptr);
      }
      if ( mem<u16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (290) + 2 * (7 * at<s16>(a1, 314) + 7 * v2)) == 2 )
      {
        disp_sprite(408, v6, 499, 0xFFFFFFFF, 18, 3, nullptr);
        if ( mem<s32>(gc<u8>(0x804A2060) + 4 * (0)) % 0x78u < 4 )
          disp_sprite(408, v6, (byte1(mem<s32>(gc<u8>(0x804A2060) + 4 * (0))) & 3) + 513, 0xFFFFFFFF, 18, 2, nullptr);
      }
      v11 = mem<s16>((u32)((gc<u8>(0x802FDFB0))) + 2 * (12 * at<s16>(a1, 314) + 12 * v2 + 1));
      if ( (u16)v11 )
      {
        if ( v11 == 1 )
        {
          disp_sprite(305, v7, 494, 0xFFFFFFFF, 17, 6, nullptr);
        }
        else if ( v11 == 2 )
        {
          disp_sprite(305, v7, 495, 0xFFFFFFFF, 17, 6, nullptr);
        }
      }
      else
      {
        disp_sprite(305, v7, 493, 0xFFFFFFFF, 17, 6, nullptr);
      }
    }
    else
    {
      v12 = name2id("haken");
      print_mes2(337, v3, 24, -1, -1, v12, 74, 6);
    }
    ++v2;
    v4 += 27;
    v5 += 27;
    v6 += 27;
    v7 += 27;
    v3 += 27;
  }
  while ( v2 < 8 );
  if ( at<u16>(a1, 26) != 2 )
  {
    v13 = name2id("haken");
    print_mes2(360, 278, 24, -1, -1, v13, 102, 6);
  }
  { disp_sprite(297, 19, 480, 0xFFFFFFFF, 18, 6, nullptr); return 0; }
}

// 8008C42C disp_hakensaki__FP10HAKEN_WORK
s32 disp_hakensaki(u8* a1) {
    s32 v1 = 0;
    s32* v2 = nullptr;
    s16 v3 = 0;
    s16 v4 = 0;
    char v5 = 0;
    s16 v6 = 0;
    u64 v7 = 0;
    u64 v8 = 0;

  v1 = 0;
  v2 = P(&g_frameCount);
  v3 = 48;
  v4 = 53;
  do
  {
    v5 = mem<u8>(reinterpret_cast<u8*>(v2) + 1072);
    switch ( v5 )
    {
      case 0:
        goto LABEL_13;
      case 1:
        v6 = 7;
        break;
      case 2:
        v6 = 0;
        break;
      case 3:
        v6 = 0;
        disp_sprite(110, v3, 499, 0xFFFFFFFF, 18, 4, nullptr);
        if ( mem<s32>(gc<u8>(0x804A2060) + 4 * (0)) % 0x78u < 4 )
          goto LABEL_11;
        break;
      default:
        v6 = 0;
        disp_sprite(110, v3, 500, 0xFFFFFFFF, 18, 4, nullptr);
        if ( mem<s32>(gc<u8>(0x804A2060) + 4 * (0)) % 0x78u < 4 )
LABEL_11:
          disp_sprite(110, v3, (byte1(mem<s32>(gc<u8>(0x804A2060) + 4 * (0))) & 3) + 513, 0xFFFFFFFF, 18, 3, nullptr);
        break;
    }
    v7 = name2id("haken");
    disp_mes(37, v4, v7, v1, v6, 255, 5);
LABEL_13:
    ++v1;
    v3 += 27;
    v4 += 27;
    v2 = P((s32*)((char*)v2 + 1));
  }
  while ( v1 < 8 );
  v8 = name2id("haken");
  print_mes2(95, 286, 24, -1, -1, v8, 43, 5);
  { disp_sprite(28, 9, 479, 0xFFFFFFFF, 18, 5, nullptr); return 0; }
}

// 8008C62C disp_koumoku_r__FP10HAKEN_WORK
s32 disp_koumoku_r(u8* a1) {
    s16* v1 = nullptr;
    s32 v2 = 0;
    s32 v3 = 0;
    s32* v4 = nullptr;
    char* v5 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    char v10 = 0;
    u64 v11 = 0;
    char* str__FPce = nullptr;
    u64 v13 = 0;
    char* v14 = nullptr;
    u64 v15 = 0;
    char* v16 = nullptr;
    u64 v17 = 0;
    char* v18 = nullptr;
    s32 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    s32 v25 = 0;
    s16* v26 = nullptr;
    s32 v27 = 0;
    s16* v28 = nullptr;
    u64 v29 = 0;
    char* v30 = nullptr;
    u64 v31 = 0;
    char* v32 = nullptr;
    u64 v33 = 0;
    char* v34 = nullptr;
    u64 v35 = 0;
    char* v36 = nullptr;

  v1 = P((s16*)&g_frameCount);
  v2 = 0;
  v3 = 0;
  v4 = P(&g_frameCount);
  v5 = P((char*)&g_frameCount);
  v6 = 0;
  v7 = 0;
  v8 = 0;
  v9 = 8;
  do
  {
    v10 = mem<u8>(reinterpret_cast<u8*>(v4) + 1072);
    if ( v10 )
    {
      switch ( v10 )
      {
        case 1:
          ++v8;
          break;
        case 2:
          ++v7;
          break;
        case 3:
          ++v6;
          break;
        default:
          if ( v5[1567] >= 0 )
            ++v2;
          if ( v5[1569] >= 0 )
            ++v2;
          if ( v5[1571] >= 0 )
            ++v2;
          ++v3;
          break;
      }
    }
    v4 = P((s32*)((char*)v4 + 1));
    v5 += 112;
    --v9;
  }
  while ( v9 );
  v11 = name2id("haken");
  print_mes2(347, 36, 24, -1, -1, v11, 20, 6);
  str__FPce = P((char*)make_str("%2d", v7));
  print_number_font(539, 36, P(str__FPce), 0, 6);
  v13 = name2id("haken");
  print_mes2(347, 65, 24, -1, -1, v13, 21, 6);
  v14 = P((char*)make_str("%2d", v6));
  print_number_font(539, 65, P(v14), 0, 6);
  v15 = name2id("haken");
  print_mes2(347, 94, 24, -1, -1, v15, 22, 6);
  v16 = P((char*)make_str("%2d", v3));
  print_number_font(539, 94, P(v16), 0, 6);
  v17 = name2id("haken");
  print_mes2(347, 123, 24, -1, -1, v17, 23, 6);
  v18 = P((char*)make_str("%2d", v8));
  print_number_font(539, 123, P(v18), 0, 6);
  v19 = 0;
  v20 = 0;
  v21 = 0;
  v22 = 0;
  v23 = 8;
  do
  {
    v24 = mem<s16>(v1 + (580));
    if ( (u16)v24 )
    {
      if ( v24 == 3 )
      {
        ++v21;
        ++v19;
      }
      else if ( v24 == 2 )
      {
        if ( mem<s16>(v1 + (581)) >= 10 )
          ++v21;
        ++v20;
      }
      else
      {
        ++v19;
      }
    }
    v25 = mem<s16>(v1 + (587));
    v26 = P(v1 + 7);
    if ( (u16)v25 )
    {
      if ( v25 == 3 )
      {
        ++v21;
        ++v19;
      }
      else if ( v25 == 2 )
      {
        if ( mem<s16>(v26 + (581)) >= 10 )
          ++v21;
        ++v20;
      }
      else
      {
        ++v19;
      }
    }
    v27 = mem<s16>(v26 + (587));
    v28 = P(v26 + 7);
    if ( (u16)v27 )
    {
      if ( v27 == 3 )
      {
        ++v21;
        ++v19;
      }
      else if ( v27 == 2 )
      {
        if ( mem<s16>(v28 + (581)) >= 10 )
          ++v21;
        ++v20;
      }
      else
      {
        ++v19;
      }
    }
    v1 = P(v28 + 7);
    v22 += 2;
    --v23;
  }
  while ( v23 );
  v29 = name2id("haken");
  print_mes2(347, 180, 24, -1, -1, v29, 24, 6);
  v30 = P((char*)make_str("%2d", v19));
  print_number_font(539, 180, P(v30), 0, 6);
  v31 = name2id("haken");
  print_mes2(347, 209, 24, -1, -1, v31, 25, 6);
  v32 = P((char*)make_str("%2d", v20 - v2));
  print_number_font(539, 209, P(v32), 0, 6);
  v33 = name2id("haken");
  print_mes2(347, 238, 24, -1, -1, v33, 26, 6);
  v34 = P((char*)make_str("%2d", v2));
  print_number_font(539, 238, P(v34), 0, 6);
  v35 = name2id("haken");
  print_mes2(347, 267, 24, -1, -1, v35, 27, 6);
  v36 = P((char*)make_str("%2d", v21));
  print_number_font(539, 267, P(v36), 0, 6);
  { disp_sprite(325, 28, 478, 0xFFFFFFFF, 18, 6, nullptr); return 0; }
}

// 8008CB1C disp_metto__FP10HAKEN_WORK
s32 disp_metto(u8* a1) {
    s32 v6 = 0;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    char* str__FPce = nullptr;
    s32 v12 = 0;
    u64 v13 = 0;
    u64 v14 = 0;
    u64 v15 = 0;
    u64 v16 = 0;
    u64 v17 = 0;
    u64 v18 = 0;
    s32 result = 0;

  if ( !g_pauseCount )
    do_chr_anim(P(mem<u32>(a1 + 236)));
  v6 = 4 * at<s16>(a1, 312);
  v7 = mem<f32>(gc<u8>(0x802FD430) + 4 * (v6));
  v8 = mem<f32>(gc<u8>(0x802FD430) + 4 * (v6 + 1));
  v9 = mem<f32>(gc<u8>(0x802FD430) + 4 * (v6 + 2));
  v10 = mem<f32>(gc<u8>(0x802FD430) + 4 * (v6 + 3));
  unit_matrix(P(a1 + 44));
  scale_matrix( (f32)((f32)v9 / 100.0f), (f32)((f32)v9 / 100.0f), (f32)((f32)v9 / 100.0f), P(a1 + 44));
  rot_y_matrix((s32)((f32)(65536.0f * (f32)v10) / 360.0), P(a1 + 44));
  trans_matrix(v7, v8, 26900.0f, P(a1 + 44));
  disp_selecteob( P(a1 + 44), P((u8*)(at<u32>(a1, 236) + 792)), P((u8*)(at<u32>(a1, 236) + 3864)), *(u64*)at<u32>(a1, 236), at<u16>(a1, 262) | 0xFFFFFF00, -19, 13);
  disp_dic(215, 37, 12, mem<s16>((u32)((gc<u8>(0x802FDFB0))) + 2 * (12 * at<s16>(a1, 312))), 0, 255, 4);
  if ( mem<s16>((u32)(&G<s32>(0x804A24EA)) + 2 * (7 * at<s16>(a1, 312))) < 10 )
  {
    disp_sprite(436, 42, 549, 0xFFFFFFFF, 18, 5, nullptr);
    str__FPce = P((char*)make_str("%2d", mem<s16>((u32)(&G<s32>(0x804A24EA)) + 2 * (7 * at<s16>(a1, 312)))));
    print_number_font(438, 38, P(str__FPce), 0, 5);
  }
  else
  {
    disp_sprite(438, 38, 496, 0xFFFFFFFF, 18, 5, nullptr);
    disp_sprite(422, 36, ((mem<s32>(gc<u8>(0x804A2060) + 4 * (0)) % 0x14u) >> 2) + 521, 0xFFFFFFFF, 18, 4, nullptr);
  }
  v12 = mem<s16>((u32)((gc<u8>(0x802FDFB0))) + 2 * (12 * at<s16>(a1, 312) + 1));
  if ( (u16)v12 )
  {
    if ( v12 == 1 )
    {
      disp_sprite(181, 36, 494, 0xFFFFFFFF, 17, 5, nullptr);
    }
    else if ( v12 == 2 )
    {
      disp_sprite(181, 36, 495, 0xFFFFFFFF, 17, 5, nullptr);
    }
  }
  else
  {
    disp_sprite(181, 36, 493, 0xFFFFFFFF, 17, 5, nullptr);
  }
  disp_sprite(34, 33, 486, 0xFFFFFFFF, 18, 5, nullptr);
  disp_sprite(34, 73, 487, 0xFFFFFFFF, 18, -1, nullptr);
  disp_para_win(at<u16>(a1, 312), 79, 86);
  v13 = name2id("heya");
  disp_mes(37, 9, v13, 18, 0, 255, 6);
  v14 = name2id("heya");
  disp_mes(579, 9, v14, 19, 0, 255, 6);
  v15 = name2id("haken");
  print_mes2(97, 264, 24, -1, -1, v15, 43, 4);
  v16 = name2id("haken");
  print_mes2(104, 320, 32, 320, 364, v16, at<u16>(a1, 28), 5);
  at<u16>(a1, 32) += 4;
  if ( at<s16>(a1, 32) >= 556 )
    at<u16>(a1, 32) = 4;
  disp_sprite2(32, 319, P((gc<u8>(0x802FD240))), 0xFFFFFFFF, 18, 5);
  v17 = name2id("white");
  disp_panel2( 12, 319, 76, 436, at<u16>(a1, 32), 0, 300.0f, 20, 0x80000000, v17, 0.0f, 1.0f, 5);
  v18 = name2id("new4");
  disp_panel2( 12, 319, 628, 436, 0, 0, 200.0f, 21, 0xFFFFFFFF, v18, 0.0f, 1.0f, 5);
  return result;
}

// 8008CFE8 disp_para_win__Fsss
s32 disp_para_win(s16 a1, s16 a2, s16 a3) {
    s32 v8 = 0;
    s16 v9 = 0;
    s16 v10 = 0;
    u64 v11 = 0;
    s16 v12 = 0;
    s16* v13 = nullptr;
    s16 v14 = 0;
    s32 i = 0;
    s16 v16 = 0;
    s32 j = 0;
    s16 v18 = 0;
    s32 k = 0;
    s16 v20 = 0;
    s32 m = 0;
    s32 n = 0;

  v8 = 0;
  v9 = a3 + 11;
  v10 = a2 + 34;
  do
  {
    v11 = name2id("haken");
    print_mes2(v10, v9, 24, -1, -1, v11, v8++ + 36, 4);
    v9 += 31;
  }
  while ( v8 < 5 );
  v12 = a2 + 112;
  v13 = P((s16*)&g_frameCount + 7 * a1);
  v14 = a2 + 112;
  for ( i = 0; i < mem<s16>((u32)(&G<s32>(0x804A24EA)) + 2 * (7 * a1 + 1)) / 10; ++i )
  {
    disp_sprite(v14, a3 + 13, 504, 0xFD9201FF, 17, 4, nullptr);
    v14 += 8;
  }
  v16 = a2 + 112;
  for ( j = 0; j < mem<s16>(v13 + (583)); ++j )
  {
    disp_sprite(v16, a3 + 44, 504, 0xFD9201FF, 17, 4, nullptr);
    v16 += 8;
  }
  v18 = v12;
  for ( k = 0; k < mem<s16>(v13 + (584)); ++k )
  {
    disp_sprite(v18, a3 + 75, 504, 0xFD9201FF, 17, 4, nullptr);
    v18 += 8;
  }
  v20 = v12;
  for ( m = 0; m < mem<s16>(v13 + (585)); ++m )
  {
    disp_sprite(v20, a3 + 106, 504, 0xFD9201FF, 17, 4, nullptr);
    v20 += 8;
  }
  for ( n = 0; n < mem<s16>(v13 + (586)); ++n )
  {
    disp_sprite(v12, a3 + 137, 504, 0xFD9201FF, 17, 4, nullptr);
    v12 += 8;
  }
  { disp_sprite(a2, a3, 488, 0xFFFFFFFF, 17, 4, nullptr); return 0; }
}

// 8008D240 disp_hosi_list__FssP10HAKEN_WORK
s32 disp_hosi_list(s16 a1, s16 a2, u8* a3) {
    u64 v6 = 0;
    s16 v8 = 0;
    s16 v9 = 0;
    u64 v10 = 0;
    u64 v11 = 0;
    u64 v12 = 0;
    u64 v13 = 0;
    s16 v14 = 0;
    s16 v15 = 0;
    s16 v16 = 0;
    s32 i = 0;
    u64 v18 = 0;
    u64 v19 = 0;
    u64 v20 = 0;
    u64 v21 = 0;
    u32 v22 = 0;
    s32 v23 = 0;
    s16 v24 = 0;
    s32 j = 0;
    u64 v26 = 0;
    s32 v27 = 0;
    s32 v28 = 0;
    s16 v29 = 0;
    s32 k = 0;
    u64 v31 = 0;
    s32 v32 = 0;
    s32 v33 = 0;
    s32 v34 = 0;
    s32 v35 = 0;
    s32 v36 = 0;
    s32 v37 = 0;
    s32 v38 = 0;
    s32 v39 = 0;
    s32 v40 = 0;
    s32 v41 = 0;
    s32 v42 = 0;
    s32 v43 = 0;
    s32 v44 = 0;
    s32 v45 = 0;
    s32 v46 = 0;
    s32 v47 = 0;
    s32 v48 = 0;
    s32 v49 = 0;
    s32 v50 = 0;
    s32 v51 = 0;
    s32 v52 = 0;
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
    s32 v67 = 0;
    s32 v68 = 0;
    s32 v69 = 0;
    s32 v70 = 0;
    s32 v71 = 0;
    s32 v72 = 0;
    s32 v73 = 0;
    s32 v74 = 0;
    s32 v75 = 0;
    s32 v76 = 0;
    s32 v77 = 0;
    s32 v78 = 0;
    s32 v79 = 0;
    s32 v80 = 0;
    s32 v81 = 0;
    s32 v82 = 0;
    s32 v83 = 0;
    s16 v84 = 0;
    s32 m = 0;
    u64 v86 = 0;
    s32 v87 = 0;
    s32 v88 = 0;
    s32 v89 = 0;
    s32 v90 = 0;
    s32 v91 = 0;
    s32 v92 = 0;
    s32 v93 = 0;
    s32 v94 = 0;
    s32 v95 = 0;
    s32 v96 = 0;
    s32 v97 = 0;
    s32 v98 = 0;
    s32 v99 = 0;
    s32 v100 = 0;
    s32 v101 = 0;
    s32 v102 = 0;
    s32 v103 = 0;
    s32 v104 = 0;
    s32 v105 = 0;
    s32 v106 = 0;
    s32 v107 = 0;
    s32 v108 = 0;
    s32 v109 = 0;
    s32 v110 = 0;
    s32 v111 = 0;
    s32 v112 = 0;
    s32 v113 = 0;
    s32 v114 = 0;
    s32 v115 = 0;
    s32 v116 = 0;
    s32 v117 = 0;
    s32 v118 = 0;
    s32 v119 = 0;
    s32 v120 = 0;
    s32 v121 = 0;
    s32 v122 = 0;
    s32 v123 = 0;
    s32 v124 = 0;
    s32 v125 = 0;
    s32 v126 = 0;
    s32 v127 = 0;
    s32 v128 = 0;
    s32 v129 = 0;
    s32 v130 = 0;
    s32 v131 = 0;
    s32 v132 = 0;
    s32 v133 = 0;
    s32 v134 = 0;
    s32 v135 = 0;
    s32 v136 = 0;
    s32 v137 = 0;
    s32 v138 = 0;
    s32 n = 0;
    u64 v140 = 0;
    s32 v141 = 0;
    u64 v142 = 0;
    u64 v144 = 0;
    u64 v145 = 0;
    u64 v146 = 0;

  v8 = a1 + 24;
  v9 = a2 + 17;
  v6 = name2id("haken");
  print_mes2(a1 + 24, a2 + 17, 24, -1, -1, v6, 32, 4);
  v10 = name2id("haken");
  print_mes2(v8, a2 + 45, 24, -1, -1, v10, 33, 4);
  v11 = name2id("haken");
  print_mes2(v8, a2 + 73, 24, -1, -1, v11, 34, 4);
  v12 = name2id("haken");
  print_mes2(v8, a2 + 101, 24, -1, -1, v12, 35, 4);
  v13 = name2id("haken");
  v14 = a2 + 129;
  print_mes2(v8, a2 + 129, 24, -1, -1, v13, 41, 4);
  v15 = a1 + 136;
  v16 = a1 + 136;
  for ( i = 0; i < 5; ++i )
  {
    v18 = name2id("haken");
    print_mes2(v16, a2 + 19, 24, -1, -1, v18, 30, 4);
    v19 = name2id("haken");
    print_mes2(v16, a2 + 47, 24, -1, -1, v19, 30, 4);
    v20 = name2id("haken");
    print_mes2(v16, a2 + 75, 24, -1, -1, v20, 30, 4);
    v21 = name2id("haken");
    print_mes2(v16, a2 + 103, 24, -1, -1, v21, 30, 4);
    v16 += 24;
  }
  v22 = mem<u16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (270) + 2 * (5 * at<s16>(a3, 30) + 1));
  if ( v22 > 0xF )
  {
    if ( v22 > 0x1E )
    {
      if ( v22 > 0x2D )
      {
        if ( v22 > 0x3C )
          v23 = 5;
        else
          v23 = 4;
      }
      else
      {
        v23 = 3;
      }
    }
    else
    {
      v23 = 2;
    }
  }
  else
  {
    v23 = 1;
  }
  v24 = a1 + 136;
  for ( j = 0; j < v23; ++j )
  {
    v26 = name2id("haken");
    print_mes2(v24, v9, 24, -1, -1, v26, 28, 3);
    v24 += 24;
  }
  v27 = mem<s16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (271) + 2 * (5 * at<s16>(a3, 30)));
  if ( (u16)v27 )
  {
    if ( v27 > 2000 )
    {
      if ( v27 > 4000 )
      {
        if ( v27 > 6000 )
        {
          if ( v27 > 8000 )
            v28 = 5;
          else
            v28 = 4;
        }
        else
        {
          v28 = 3;
        }
      }
      else
      {
        v28 = 2;
      }
    }
    else
    {
      v28 = 1;
    }
  }
  else
  {
    v28 = 0;
  }
  v29 = a1 + 136;
  for ( k = 0; k < v28; ++k )
  {
    v31 = name2id("haken");
    print_mes2(v29, a2 + 45, 24, -1, -1, v31, 29, 3);
    v29 += 24;
  }
  v32 = 0;
  v33 = 0;
  v34 = mem<s16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (271) + 2 * (5 * at<s16>(a3, 30) + 1));
  v35 = 2;
  do
  {
    if ( ((v34 >> v33) & 1) != 0 )
      ++v32;
    v36 = v33 + 1;
    if ( ((v34 >> v36) & 1) != 0 )
      ++v32;
    v37 = v36 + 1;
    if ( ((v34 >> v37) & 1) != 0 )
      ++v32;
    v38 = v37 + 1;
    if ( ((v34 >> v38) & 1) != 0 )
      ++v32;
    v39 = v38 + 1;
    if ( ((v34 >> v39) & 1) != 0 )
      ++v32;
    v40 = v39 + 1;
    if ( ((v34 >> v40) & 1) != 0 )
      ++v32;
    v41 = v40 + 1;
    if ( ((v34 >> v41) & 1) != 0 )
      ++v32;
    v42 = v41 + 1;
    if ( ((v34 >> v42) & 1) != 0 )
      ++v32;
    v33 = v42 + 1;
    --v35;
  }
  while ( v35 );
  if ( (u16)v32 )
  {
    v44 = 0;
    v45 = 0;
    v46 = 2;
    do
    {
      if ( ((v34 >> v45) & 1) != 0 )
        ++v44;
      v47 = v45 + 1;
      if ( ((v34 >> v47) & 1) != 0 )
        ++v44;
      v48 = v47 + 1;
      if ( ((v34 >> v48) & 1) != 0 )
        ++v44;
      v49 = v48 + 1;
      if ( ((v34 >> v49) & 1) != 0 )
        ++v44;
      v50 = v49 + 1;
      if ( ((v34 >> v50) & 1) != 0 )
        ++v44;
      v51 = v50 + 1;
      if ( ((v34 >> v51) & 1) != 0 )
        ++v44;
      v52 = v51 + 1;
      if ( ((v34 >> v52) & 1) != 0 )
        ++v44;
      v53 = v52 + 1;
      if ( ((v34 >> v53) & 1) != 0 )
        ++v44;
      v45 = v53 + 1;
      --v46;
    }
    while ( v46 );
    if ( (s16)v44 > 3 )
    {
      v54 = 0;
      v55 = 0;
      v56 = 2;
      do
      {
        if ( ((v34 >> v55) & 1) != 0 )
          ++v54;
        v57 = v55 + 1;
        if ( ((v34 >> v57) & 1) != 0 )
          ++v54;
        v58 = v57 + 1;
        if ( ((v34 >> v58) & 1) != 0 )
          ++v54;
        v59 = v58 + 1;
        if ( ((v34 >> v59) & 1) != 0 )
          ++v54;
        v60 = v59 + 1;
        if ( ((v34 >> v60) & 1) != 0 )
          ++v54;
        v61 = v60 + 1;
        if ( ((v34 >> v61) & 1) != 0 )
          ++v54;
        v62 = v61 + 1;
        if ( ((v34 >> v62) & 1) != 0 )
          ++v54;
        v63 = v62 + 1;
        if ( ((v34 >> v63) & 1) != 0 )
          ++v54;
        v55 = v63 + 1;
        --v56;
      }
      while ( v56 );
      if ( (s16)v54 > 6 )
      {
        v64 = 0;
        v65 = 0;
        v66 = 2;
        do
        {
          if ( ((v34 >> v65) & 1) != 0 )
            ++v64;
          v67 = v65 + 1;
          if ( ((v34 >> v67) & 1) != 0 )
            ++v64;
          v68 = v67 + 1;
          if ( ((v34 >> v68) & 1) != 0 )
            ++v64;
          v69 = v68 + 1;
          if ( ((v34 >> v69) & 1) != 0 )
            ++v64;
          v70 = v69 + 1;
          if ( ((v34 >> v70) & 1) != 0 )
            ++v64;
          v71 = v70 + 1;
          if ( ((v34 >> v71) & 1) != 0 )
            ++v64;
          v72 = v71 + 1;
          if ( ((v34 >> v72) & 1) != 0 )
            ++v64;
          v73 = v72 + 1;
          if ( ((v34 >> v73) & 1) != 0 )
            ++v64;
          v65 = v73 + 1;
          --v66;
        }
        while ( v66 );
        if ( (s16)v64 > 9 )
        {
          v74 = 0;
          v75 = 0;
          v76 = 2;
          do
          {
            if ( ((v34 >> v75) & 1) != 0 )
              ++v74;
            v77 = v75 + 1;
            if ( ((v34 >> v77) & 1) != 0 )
              ++v74;
            v78 = v77 + 1;
            if ( ((v34 >> v78) & 1) != 0 )
              ++v74;
            v79 = v78 + 1;
            if ( ((v34 >> v79) & 1) != 0 )
              ++v74;
            v80 = v79 + 1;
            if ( ((v34 >> v80) & 1) != 0 )
              ++v74;
            v81 = v80 + 1;
            if ( ((v34 >> v81) & 1) != 0 )
              ++v74;
            v82 = v81 + 1;
            if ( ((v34 >> v82) & 1) != 0 )
              ++v74;
            v83 = v82 + 1;
            if ( ((v34 >> v83) & 1) != 0 )
              ++v74;
            v75 = v83 + 1;
            --v76;
          }
          while ( v76 );
          if ( (s16)v74 > 12 )
            v43 = 5;
          else
            v43 = 4;
        }
        else
        {
          v43 = 3;
        }
      }
      else
      {
        v43 = 2;
      }
    }
    else
    {
      v43 = 1;
    }
  }
  else
  {
    v43 = 0;
  }
  v84 = a1 + 136;
  for ( m = 0; m < v43; ++m )
  {
    v86 = name2id("haken");
    print_mes2(v84, a2 + 73, 24, -1, -1, v86, 29, 3);
    v84 += 24;
  }
  v87 = 0;
  v88 = 0;
  v89 = mem<s16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (272) + 2 * (5 * at<s16>(a3, 30)));
  v90 = 2;
  do
  {
    if ( ((v89 >> v88) & 1) != 0 )
      ++v87;
    v91 = v88 + 1;
    if ( ((v89 >> v91) & 1) != 0 )
      ++v87;
    v92 = v91 + 1;
    if ( ((v89 >> v92) & 1) != 0 )
      ++v87;
    v93 = v92 + 1;
    if ( ((v89 >> v93) & 1) != 0 )
      ++v87;
    v94 = v93 + 1;
    if ( ((v89 >> v94) & 1) != 0 )
      ++v87;
    v95 = v94 + 1;
    if ( ((v89 >> v95) & 1) != 0 )
      ++v87;
    v96 = v95 + 1;
    if ( ((v89 >> v96) & 1) != 0 )
      ++v87;
    v97 = v96 + 1;
    if ( ((v89 >> v97) & 1) != 0 )
      ++v87;
    v88 = v97 + 1;
    --v90;
  }
  while ( v90 );
  if ( (u16)v87 )
  {
    v99 = 0;
    v100 = 0;
    v101 = 2;
    do
    {
      if ( ((v89 >> v100) & 1) != 0 )
        ++v99;
      v102 = v100 + 1;
      if ( ((v89 >> v102) & 1) != 0 )
        ++v99;
      v103 = v102 + 1;
      if ( ((v89 >> v103) & 1) != 0 )
        ++v99;
      v104 = v103 + 1;
      if ( ((v89 >> v104) & 1) != 0 )
        ++v99;
      v105 = v104 + 1;
      if ( ((v89 >> v105) & 1) != 0 )
        ++v99;
      v106 = v105 + 1;
      if ( ((v89 >> v106) & 1) != 0 )
        ++v99;
      v107 = v106 + 1;
      if ( ((v89 >> v107) & 1) != 0 )
        ++v99;
      v108 = v107 + 1;
      if ( ((v89 >> v108) & 1) != 0 )
        ++v99;
      v100 = v108 + 1;
      --v101;
    }
    while ( v101 );
    if ( (s16)v99 > 3 )
    {
      v109 = 0;
      v110 = 0;
      v111 = 2;
      do
      {
        if ( ((v89 >> v110) & 1) != 0 )
          ++v109;
        v112 = v110 + 1;
        if ( ((v89 >> v112) & 1) != 0 )
          ++v109;
        v113 = v112 + 1;
        if ( ((v89 >> v113) & 1) != 0 )
          ++v109;
        v114 = v113 + 1;
        if ( ((v89 >> v114) & 1) != 0 )
          ++v109;
        v115 = v114 + 1;
        if ( ((v89 >> v115) & 1) != 0 )
          ++v109;
        v116 = v115 + 1;
        if ( ((v89 >> v116) & 1) != 0 )
          ++v109;
        v117 = v116 + 1;
        if ( ((v89 >> v117) & 1) != 0 )
          ++v109;
        v118 = v117 + 1;
        if ( ((v89 >> v118) & 1) != 0 )
          ++v109;
        v110 = v118 + 1;
        --v111;
      }
      while ( v111 );
      if ( (s16)v109 > 6 )
      {
        v119 = 0;
        v120 = 0;
        v121 = 2;
        do
        {
          if ( ((v89 >> v120) & 1) != 0 )
            ++v119;
          v122 = v120 + 1;
          if ( ((v89 >> v122) & 1) != 0 )
            ++v119;
          v123 = v122 + 1;
          if ( ((v89 >> v123) & 1) != 0 )
            ++v119;
          v124 = v123 + 1;
          if ( ((v89 >> v124) & 1) != 0 )
            ++v119;
          v125 = v124 + 1;
          if ( ((v89 >> v125) & 1) != 0 )
            ++v119;
          v126 = v125 + 1;
          if ( ((v89 >> v126) & 1) != 0 )
            ++v119;
          v127 = v126 + 1;
          if ( ((v89 >> v127) & 1) != 0 )
            ++v119;
          v128 = v127 + 1;
          if ( ((v89 >> v128) & 1) != 0 )
            ++v119;
          v120 = v128 + 1;
          --v121;
        }
        while ( v121 );
        if ( (s16)v119 > 9 )
        {
          v129 = 0;
          v130 = 0;
          v131 = 2;
          do
          {
            if ( ((v89 >> v130) & 1) != 0 )
              ++v129;
            v132 = v130 + 1;
            if ( ((v89 >> v132) & 1) != 0 )
              ++v129;
            v133 = v132 + 1;
            if ( ((v89 >> v133) & 1) != 0 )
              ++v129;
            v134 = v133 + 1;
            if ( ((v89 >> v134) & 1) != 0 )
              ++v129;
            v135 = v134 + 1;
            if ( ((v89 >> v135) & 1) != 0 )
              ++v129;
            v136 = v135 + 1;
            if ( ((v89 >> v136) & 1) != 0 )
              ++v129;
            v137 = v136 + 1;
            if ( ((v89 >> v137) & 1) != 0 )
              ++v129;
            v138 = v137 + 1;
            if ( ((v89 >> v138) & 1) != 0 )
              ++v129;
            v130 = v138 + 1;
            --v131;
          }
          while ( v131 );
          if ( (s16)v129 > 12 )
            v98 = 5;
          else
            v98 = 4;
        }
        else
        {
          v98 = 3;
        }
      }
      else
      {
        v98 = 2;
      }
    }
    else
    {
      v98 = 1;
    }
  }
  else
  {
    v98 = 0;
  }
  for ( n = 0; n < v98; ++n )
  {
    v140 = name2id("haken");
    print_mes2(v15, a2 + 101, 24, -1, -1, v140, 29, 3);
    v15 += 24;
  }
  if ( a1 != 48 )
    disp_sprite(a1, a2, 482, 0xFFFFFFFF, 18, 4, nullptr);
  v141 = at<s16>(a3, 30);
  switch ( v141 )
  {
    case 1:
    case 6:
      v142 = name2id("haken");
      { print_mes2(a1 + 160, v14, 24, -1, -1, v142, 38, 3); return 0; }
    case 2:
    case 5:
      v144 = name2id("haken");
      { print_mes2(a1 + 160, v14, 24, -1, -1, v144, 39, 3); return 0; }
    case 3:
    case 7:
      v145 = name2id("haken");
      { print_mes2(a1 + 160, v14, 24, -1, -1, v145, 37, 3); return 0; }
    default:
      v146 = name2id("haken");
      { print_mes2(a1 + 160, v14, 24, -1, -1, v146, 40, 3); return 0; }
  }
}

// 8008E024 disp_cursor__FP10HAKEN_WORKs
s32 disp_cursor(u8* a1, s16 a2) {
    s32 v2 = 0;

  at<u16>(a1, 264) += 5;
  if ( at<s16>(a1, 264) > 155 )
    at<u16>(a1, 264) = -155;
  v2 = at<s16>(a1, 264);
  if ( (v2 & 0x8000u) != 0 )
    v2 = -v2;
  if ( a2 == 12 )
    { disp_sprite( at<u16>(a1, 16) - 4, at<u16>(a1, 18) - 2, 529, (v2 + 100) | 0xFF000000, 18, 4, nullptr); return 0; }
  if ( a2 == 13 )
    { disp_sprite( at<u16>(a1, 16) - 2, at<u16>(a1, 18) - 1, 528, (v2 + 100) | 0xFF000000, 18, 4, nullptr); return 0; }
  { disp_sprite2( at<u16>(a1, 16) - 2, at<u16>(a1, 18), P((u8*)mem<u32>(gc<u8>(0x802FD3F8) + 4 * (a2))), (v2 + 100) | 0xFF000000, 18, 4); return 0; }
}

// 8008E128 disp_haken_debug__FP10HAKEN_WORK
s32 disp_haken_debug(u8* a1) {
    s16* v2 = nullptr;
    u64 v3 = 0;
    char* str__FPce = nullptr;
    u8* v5 = nullptr;
    s32 v6 = 0;
    s16 v7 = 0;
    s8 v8 = 0;
    char* v9 = nullptr;
    char* v10 = nullptr;
    char* v11 = nullptr;
    char* v12 = nullptr;
    u8* v13 = nullptr;
    s32 v14 = 0;
    s32 v15 = 0;
    s16 v16 = 0;
    s32 v17 = 0;
    char* v18 = nullptr;
    char* v19 = nullptr;
    char* v20 = nullptr;
    char* v21 = nullptr;
    char* v22 = nullptr;
    s32 v23 = 0;
    s16 v24 = 0;
    s32 v25 = 0;
    char* v26 = nullptr;
    s32 v27 = 0;
    s32 v28 = 0;
    s16 v29 = 0;
    char* v30 = nullptr;
    char* v31 = nullptr;
    char* v32 = nullptr;
    s32 v33 = 0;
    s16 v34 = 0;
    s32 v35 = 0;
    char* v36 = nullptr;
    s32 v37 = 0;
    s32 v38 = 0;
    s16 v39 = 0;
    char* v40 = nullptr;
    char* v41 = nullptr;
    char* v42 = nullptr;
    char* v43 = nullptr;
    char* v44 = nullptr;
    u8* v46 = nullptr;
    s16* v47 = nullptr;
    s32 v48 = 0;
    s16 v49 = 0;
    s16 v50 = 0;
    s16 v51 = 0;
    s32 v52 = 0;
    char* v53 = nullptr;
    char* v54 = nullptr;
    s32 v55 = 0;
    char* v56 = nullptr;
    char* v57 = nullptr;
    s32 v58 = 0;
    char* v59 = nullptr;
    char* v60 = nullptr;
    s32 v61 = 0;
    char* v62 = nullptr;
    char* v63 = nullptr;
    s32 v64 = 0;
    char* v65 = nullptr;
    char* v66 = nullptr;
    s32 v67 = 0;
    char* v68 = nullptr;
    char* v69 = nullptr;
    char* v70 = nullptr;
    char* v71 = nullptr;

  v2 = P((s16*)((char*)&G<u8>(0x804A2638) + 112 * at<s16>(a1, 30)));
  print_font2(164, 24, P((gc<u8>(0x802529A8))), 2, 255, 5);
  if ( *a1 == 19 )
  {
    print_font2(24, 72, P((gc<u8>(0x805B0DF0))), 2, 255, 5);
    v3 = name2id("haken");
    disp_mes(144, 72, v3, at<u16>(a1, 30), 0, 255, 4);
    print_font2(368, 72, P((gc<u8>(0x802529C4))), 2, 255, 5);
    str__FPce = P((char*)make_str("%d", at<s16>(a1, 296)));
    print_number_font(512, 72, P(str__FPce), 0, 5);
    print_font2(24, 120, P((gc<u8>(0x802529D0))), 2, 255, 5);
    v5 = P(a1);
    v6 = 0;
    v7 = 144;
    do
    {
      v8 = v5[249];
      if ( v8 >= 0 )
      {
        v9 = P((char*)make_str("%d", v8));
        print_number_font(v7, 120, P(v9), 0, 5);
      }
      ++v6;
      v7 += 72;
      v5 += 2;
    }
    while ( v6 < 3 );
    print_font2(24, 96, P((gc<u8>(0x805B0DF0) + 1 * (8))), 2, 255, 5);
    v10 = P((char*)make_str("%d", at<s16>(a1, 260)));
    print_number_font(144, 96, P(v10), 0, 5);
    print_font2(264, 96, P((gc<u8>(0x805B0DF0) + 1 * (12))), 2, 255, 5);
    v11 = P((char*)make_str("%2d", G<s32>(0x805ABD4C)));
    print_number_font(336, 96, P(v11), 0, 5);
    print_font2(384, 96, P((gc<u8>(0x805B0DF0) + 1 * (20))), 0, 255, 5);
    v12 = P((char*)make_str("%2d", G<s32>(0x805ABD50)));
    print_number_font(408, 96, P(v12), 0, 5);
    print_font2(24, 144, P((gc<u8>(0x805B0DF0) + 1 * (24))), 2, 255, 5);
    v13 = P(a1);
    v14 = 0;
    v15 = 0;
    v16 = 144;
    do
    {
      v17 = v13[248];
      if ( v17 )
      {
        if ( v17 == 1 )
        {
          ++v14;
          print_font2(v16, 144, P((gc<u8>(0x805B0DF0) + 1 * (36))), 3, 255, 5);
        }
      }
      else
      {
        print_font2(v16, 144, P((gc<u8>(0x805B0DF0) + 1 * (32))), 6, 255, 5);
      }
      ++v15;
      v16 += 74;
      v13 += 2;
    }
    while ( v15 < 3 );
    print_font2(24, 168, P((gc<u8>(0x805B0DF0) + 1 * (40))), 2, 255, 5);
    v18 = P((char*)make_str("%3d", at<u32>(a1, 300)));
    print_dfont(120, 172, P(v18), 0xFFFFFFFF, 17, 2);
    if ( at<s16>(a1, 296) > 1 )
    {
      v19 = P((char*)make_str("%3d", at<u32>(a1, 304)));
      print_dfont(192, 172, P(v19), 0xFFFFFFFF, 17, 2);
    }
    if ( at<s16>(a1, 296) > 2 )
    {
      v20 = P((char*)make_str("%3d", at<u32>(a1, 308)));
      print_dfont(264, 172, P(v20), 0xFFFFFFFF, 17, 2);
    }
    if ( v14 == at<s16>(a1, 296) )
      print_font2(160, 192, P((gc<u8>(0x802529DC))), 3, 255, 5);
    else
      print_font2(160, 192, P((gc<u8>(0x802529EC))), 5, 255, 5);
    print_font2(24, 216, P((gc<u8>(0x802529FC))), 2, 255, 5);
    v21 = P((char*)make_str("%4d", G<s32>(0x805ABD40)));
    print_number_font(144, 216, P(v21), 0, 5);
    print_font2(368, 216, P((gc<u8>(0x80252A0C))), 2, 255, 5);
    v22 = P((char*)make_str("%d", mem<s16>(v2 + (3))));
    print_number_font(512, 216, P(v22), 0, 5);
    v23 = 0;
    v24 = 24;
    v25 = mem<s16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (271) + 2 * (5 * at<s16>(a1, 30) + 1));
    do
    {
      v26 = P((char*)make_str("%d", (v25 >> (15 - v23)) & 1));
      print_dfont(v24, 240, P(v26), 0xFFFFFFFF, 17, 2);
      ++v23;
      v24 += 16;
    }
    while ( v23 < 16 );
    v27 = mem<s16>(v2 + (20));
    v28 = 0;
    v29 = 368;
    do
    {
      v30 = P((char*)make_str("%d", (v27 >> (15 - v28)) & 1));
      print_dfont(v29, 240, P(v30), 0xFFFFFFFF, 17, 2);
      ++v28;
      v29 += 16;
    }
    while ( v28 < 16 );
    print_font2(24, 288, P((gc<u8>(0x80252A18))), 2, 255, 5);
    v31 = P((char*)make_str("%4d", G<s32>(0x805ABD44)));
    print_number_font(144, 288, P(v31), 0, 5);
    print_font2(368, 288, P((gc<u8>(0x805B0E28))), 2, 255, 5);
    v32 = P((char*)make_str("%d", mem<s16>(v2 + (21))));
    print_number_font(512, 288, P(v32), 0, 5);
    v33 = 0;
    v34 = 24;
    v35 = mem<s16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (272) + 2 * (5 * at<s16>(a1, 30)));
    do
    {
      v36 = P((char*)make_str("%d", (v35 >> (15 - v33)) & 1));
      print_dfont(v34, 312, P(v36), 0xFFFFFFFF, 17, 2);
      ++v33;
      v34 += 16;
    }
    while ( v33 < 16 );
    v37 = mem<s16>(v2 + (32));
    v38 = 0;
    v39 = 368;
    do
    {
      v40 = P((char*)make_str("%d", (v37 >> (15 - v38)) & 1));
      print_dfont(v39, 312, P(v40), 0xFFFFFFFF, 17, 2);
      ++v38;
      v39 += 16;
    }
    while ( v38 < 16 );
    print_font2(24, 360, P((gc<u8>(0x80252A24))), 2, 255, 5);
    v41 = P((char*)make_str("%d", G<s32>(0x805ABD48)));
    print_number_font(232, 360, P(v41), 0, 5);
    print_font2(368, 360, P((gc<u8>(0x80252A30))), 2, 255, 5);
    v42 = P((char*)make_str("%d", at<s16>(a1, 34)));
    print_number_font(512, 360, P(v42), 0, 5);
    print_font2(24, 384, P((gc<u8>(0x80252A3C))), 2, 255, 5);
    v43 = P((char*)make_str("%d", mem<s16>((u32)(&G<u8>(0x804A249C)) + 2 * (5 * at<s16>(a1, 30)))));
    print_number_font(144, 384, P(v43), 0, 5);
    print_font2(368, 384, P((gc<u8>(0x80252A48))), 2, 255, 5);
    v44 = P((char*)make_str("%d", mem<s16>((u32)(&G<u8>(0x804A249C)) + 2 * (5 * at<s16>(a1, 30))) - at<s16>(a1, 34)));
    { print_number_font(512, 384, P(v44), 0, 5); return 0; }
  }
  else
  {
    print_font2(24, 72, P((gc<u8>(0x80252A54))), 2, 255, 5);
    v46 = P(a1);
    v47 = P(v2);
    v48 = 0;
    v49 = 120;
    v50 = 144;
    v51 = 168;
    do
    {
      if ( (v46[249] & 0x80u) == 0 )
      {
        print_font2(24, v49, P((gc<u8>(0x805B0E28) + 1 * (8))), 2, 255, 5);
        disp_dic(96, v49, 12, mem<s16>((u32)((gc<u8>(0x802FDFB0))) + 2 * (12 * (s8)v46[249])), 0, 255, 5);
        print_font2(24, v50, P((gc<u8>(0x80252A74))), 2, 255, 5);
        v52 = ((-mem<s16>(v47 + (38)) | mem<s16>(v47 + (38))) >> 31) & 3;
        v53 = P((char*)make_str("%2d", mem<s16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (290) + 2 * (7 * (s8)v46[249] + 1))));
        print_number_font(96, v50, P(v53), 0, 5);
        v54 = P((char*)make_str("%2d", mem<s16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (290) + 2 * (7 * (s8)v46[249] + 1)) + mem<s16>(v47 + (38))));
        print_number_font(168, v50, P(v54), v52, 5);
        print_font2(24, v51, P((gc<u8>(0x80252A84))), 2, 255, 5);
        v55 = ((-mem<s16>(v47 + (39)) | mem<s16>(v47 + (39))) >> 31) & 3;
        v56 = P((char*)make_str("%2d", mem<s16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (291) + 2 * (7 * (s8)v46[249]))));
        print_number_font(96, v51, P(v56), 0, 5);
        v57 = P((char*)make_str("%2d", mem<s16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (291) + 2 * (7 * (s8)v46[249])) + mem<s16>(v47 + (39))));
        print_number_font(168, v51, P(v57), v55, 5);
        print_font2(216, v50, P((gc<u8>(0x80252A94))), 2, 255, 5);
        v58 = ((-mem<s16>(v47 + (40)) | mem<s16>(v47 + (40))) >> 31) & 3;
        v59 = P((char*)make_str("%2d", mem<s16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (291) + 2 * (7 * (s8)v46[249] + 1))));
        print_number_font(288, v50, P(v59), 0, 5);
        v60 = P((char*)make_str("%2d", mem<s16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (291) + 2 * (7 * (s8)v46[249] + 1)) + mem<s16>(v47 + (40))));
        print_number_font(360, v50, P(v60), v58, 5);
        print_font2(216, v51, P((gc<u8>(0x80252AA4))), 2, 255, 5);
        v61 = ((-mem<s16>(v47 + (41)) | mem<s16>(v47 + (41))) >> 31) & 3;
        v62 = P((char*)make_str("%2d", mem<s16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (292) + 2 * (7 * (s8)v46[249]))));
        print_number_font(288, v51, P(v62), 0, 5);
        v63 = P((char*)make_str("%2d", mem<s16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (292) + 2 * (7 * (s8)v46[249])) + mem<s16>(v47 + (41))));
        print_number_font(360, v51, P(v63), v61, 5);
        print_font2(408, v50, P((gc<u8>(0x80252AB4))), 2, 255, 5);
        v64 = ((-mem<s16>(v47 + (42)) | mem<s16>(v47 + (42))) >> 31) & 3;
        v65 = P((char*)make_str("%2d", mem<s16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (292) + 2 * (7 * (s8)v46[249] + 1))));
        print_number_font(480, v50, P(v65), 0, 5);
        v66 = P((char*)make_str("%2d", mem<s16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (292) + 2 * (7 * (s8)v46[249] + 1)) + mem<s16>(v47 + (42))));
        print_number_font(552, v50, P(v66), v64, 5);
        print_font2(408, v51, P((gc<u8>(0x80252AC4))), 2, 255, 5);
        v67 = ((-mem<s16>(v47 + (43)) | mem<s16>(v47 + (43))) >> 31) & 3;
        v68 = P((char*)make_str("%2d", mem<s16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (293) + 2 * (7 * (s8)v46[249]))));
        print_number_font(480, v51, P(v68), 0, 5);
        v69 = P((char*)make_str("%2d", mem<s16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (293) + 2 * (7 * (s8)v46[249])) + mem<s16>(v47 + (43))));
        print_number_font(552, v51, P(v69), v67, 5);
      }
      ++v48;
      v49 += 96;
      v50 += 96;
      v47 += 6;
      v51 += 96;
      v46 += 2;
    }
    while ( v48 < 3 );
    print_font2(24, 408, P((gc<u8>(0x80252AD4))), 2, 255, 5);
    v70 = P((char*)make_str("%d", G<s32>(0x805ABD54)));
    print_number_font(232, 408, P(v70), 0, 5);
    print_font2(368, 408, P((gc<u8>(0x80252AE0))), 2, 255, 5);
    v71 = P((char*)make_str("%d", G<s32>(0x805ABD58)));
    { print_number_font(512, 408, P(v71), 0, 5); return 0; }
  }
}

// 8008EE48 haken_result_add_metto__Fi
s32 haken_result_add_metto(s32 a1) {
    s32* v2 = nullptr;
    s16* v3 = nullptr;
    s16* v4 = nullptr;
    s32 i = 0;
    s16* v6 = nullptr;
    s32 j = 0;
    s16* v8 = nullptr;
    s16* v9 = nullptr;
    s32 v10 = 0;
    char* v11 = nullptr;
    char* v12 = nullptr;
    char* v13 = nullptr;
    char* v14 = nullptr;
    char* v15 = nullptr;
    char* v16 = nullptr;
    s32 v17 = 0;
    s16* v18 = nullptr;
    char v19 = 0;
    char* v20 = nullptr;
    s32 v21 = 0;
    char* v22 = nullptr;
    s32 v23 = 0;
    s32 v24 = 0;
    s32 v25 = 0;
    s32 v26 = 0;
    s32 v27 = 0;
    s32 v28 = 0;
    s32 v29 = 0;
    s32 v30 = 0;
    s32 v31 = 0;
    s32 v32 = 0;
    s32 v33 = 0;
    s32 v34 = 0;
    s32 v35 = 0;
    s32 v36 = 0;
    s32 v37 = 0;
    s32 v38 = 0;
    s32 v39 = 0;
    s32 v40 = 0;
    s32 v41 = 0;
    s32 v42 = 0;
    s32 v43 = 0;
    s32 v44 = 0;

  v2 = P(&(&g_frameCount)[28 * a1]);
  v3 = P((s16*)(v2 + 374));
  if ( mem<u16>(reinterpret_cast<u8*>(v2) + 1564) )
    item_add(mem<s32>(gc<u8>(0x802FD5F0) + 4 * (53 * a1 - 1 + mem<s16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (270) + 2 * (5 * a1)))));
  v4 = P(v3);
  for ( i = 0; i < mem<s16>(v3 + (3)); ++i )
  {
    item_add(P(mem<u32>(reinterpret_cast<u8*>(v4) + 8)));
    v4 += 2;
  }
  v6 = P(v3);
  for ( j = 0; j < mem<s16>(v3 + (21)); ++j )
  {
    item_add(P(mem<u32>(reinterpret_cast<u8*>(v6) + 44)));
    v6 += 2;
  }
  v8 = P(v3);
  v9 = P(v3);
  mem<s32>(gc<u8>(0x804A2C94)) += mem<s16>(v3 + (33));
  G<s32>(0x804A2A80) += mem<s16>(v3 + (33));
  v10 = 3;
  do
  {
    if ( !mem<u8>(reinterpret_cast<u8*>(v8) + 70) )
    {
      v11 = P((char*)&g_frameCount + 14 * mem<s8>(reinterpret_cast<u8*>(v8) + 71));
      mem<u16>(reinterpret_cast<u8*>(v11) + 1162) += mem<s16>(v9 + (38));
      v12 = P((char*)&g_frameCount + 14 * mem<s8>(reinterpret_cast<u8*>(v8) + 71));
      mem<u16>(reinterpret_cast<u8*>(v12) + 1164) += mem<s16>(v9 + (39));
      v13 = P((char*)&g_frameCount + 14 * mem<s8>(reinterpret_cast<u8*>(v8) + 71));
      mem<u16>(reinterpret_cast<u8*>(v13) + 1166) += mem<s16>(v9 + (40));
      v14 = P((char*)&g_frameCount + 14 * mem<s8>(reinterpret_cast<u8*>(v8) + 71));
      mem<u16>(reinterpret_cast<u8*>(v14) + 1168) += mem<s16>(v9 + (41));
      v15 = P((char*)&g_frameCount + 14 * mem<s8>(reinterpret_cast<u8*>(v8) + 71));
      mem<u16>(reinterpret_cast<u8*>(v15) + 1170) += mem<s16>(v9 + (42));
      v16 = P((char*)&g_frameCount + 14 * mem<s8>(reinterpret_cast<u8*>(v8) + 71));
      mem<u16>(reinterpret_cast<u8*>(v16) + 1172) += mem<s16>(v9 + (43));
    }
    ++v8;
    v9 += 6;
    --v10;
  }
  while ( v10 );
  v17 = 0;
  v18 = P(v3);
  do
  {
    v19 = mem<u8>(reinterpret_cast<u8*>(v18) + 71);
    if ( v19 >= 0 )
    {
      v20 = P((char*)&g_frameCount + 14 * v19);
      if ( mem<s16>(reinterpret_cast<u8*>(v20) + 1162) < 10 )
      {
        mem<u16>(reinterpret_cast<u8*>(v20) + 1160) = 1;
      }
      else
      {
        mem<u16>(reinterpret_cast<u8*>(v20) + 1160) = 3;
        v21 = 24;
        do
          --v21;
        while ( v21 );
      }
    }
    ++v17;
    ++v18;
  }
  while ( v17 < 3 );
  gc_memset(P((s32)v3), 0, 112);
  v22 = P((char*)&g_frameCount + 10 * a1);
  if ( mem<u16>(reinterpret_cast<u8*>(v22) + 1084) )
    goto LABEL_61;
  v23 = 0;
  v24 = 0;
  v25 = mem<s16>(reinterpret_cast<u8*>(v22) + 1086);
  v26 = 2;
  do
  {
    if ( ((v25 >> v24) & 1) != 0 )
      ++v23;
    v27 = v24 + 1;
    if ( ((v25 >> v27) & 1) != 0 )
      ++v23;
    v28 = v27 + 1;
    if ( ((v25 >> v28) & 1) != 0 )
      ++v23;
    v29 = v28 + 1;
    if ( ((v25 >> v29) & 1) != 0 )
      ++v23;
    v30 = v29 + 1;
    if ( ((v25 >> v30) & 1) != 0 )
      ++v23;
    v31 = v30 + 1;
    if ( ((v25 >> v31) & 1) != 0 )
      ++v23;
    v32 = v31 + 1;
    if ( ((v25 >> v32) & 1) != 0 )
      ++v23;
    v33 = v32 + 1;
    if ( ((v25 >> v33) & 1) != 0 )
      ++v23;
    v24 = v33 + 1;
    --v26;
  }
  while ( v26 );
  if ( (u16)v23 )
    goto LABEL_61;
  v34 = 0;
  v35 = 0;
  v36 = mem<s16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (272) + 2 * (5 * a1));
  v37 = 2;
  do
  {
    if ( ((v36 >> v35) & 1) != 0 )
      ++v34;
    v38 = v35 + 1;
    if ( ((v36 >> v38) & 1) != 0 )
      ++v34;
    v39 = v38 + 1;
    if ( ((v36 >> v39) & 1) != 0 )
      ++v34;
    v40 = v39 + 1;
    if ( ((v36 >> v40) & 1) != 0 )
      ++v34;
    v41 = v40 + 1;
    if ( ((v36 >> v41) & 1) != 0 )
      ++v34;
    v42 = v41 + 1;
    if ( ((v36 >> v42) & 1) != 0 )
      ++v34;
    v43 = v42 + 1;
    if ( ((v36 >> v43) & 1) != 0 )
      ++v34;
    v44 = v43 + 1;
    if ( ((v36 >> v44) & 1) != 0 )
      ++v34;
    v35 = v44 + 1;
    --v37;
  }
  while ( v37 );
  if ( (u16)v34 )
  {
LABEL_61:
    *((u8*)&(&g_frameCount)[268] + a1) = 2;
    return (s32)&g_frameCount + a1;
  }
  else
  {
    *((u8*)&(&g_frameCount)[268] + a1) = 1;
    return (s32)&g_frameCount + a1;
  }
}

// 8008F284 metto_lv_set__FP10HAKEN_WORK
s32 metto_lv_set(u8* a1) {
    s32 v2 = 0;
    s16 v3 = 0;
    s32 v4 = 0;
    s16 v5 = 0;
    u32* v6 = nullptr;
    u32 v7 = 0;
    s32 v8 = 0;
    s16 v9 = 0;
    s16 v10 = 0;
    u32 v11 = 0;
    u16* v12 = nullptr;
    s32 v13 = 0;
    u8* v14 = nullptr;
    char* v15 = nullptr;
    char* v16 = nullptr;
    s32 v17 = 0;
    s32 v18 = 0;
    s32* v19 = nullptr;
    s8 v20 = 0;
    u16* v21 = nullptr;
    s16 v22 = 0;
    s16 v23 = 0;
    s16 v24 = 0;
    s16 v25 = 0;
    s16 v26 = 0;
    s32 v27 = 0;
    s32 v28 = 0;
    s32 v29 = 0;
    char* v30 = nullptr;
    char* v31 = nullptr;
    s32 result = 0;

  v2 = at<s16>(a1, 34);
  if ( v2 > 100 )
  {
    if ( v2 > 200 )
    {
      if ( v2 > 300 )
      {
        if ( v2 > 400 )
        {
          if ( v2 > 500 )
          {
            if ( v2 > 600 )
            {
              if ( v2 > 700 )
              {
                if ( v2 > 800 )
                {
                  if ( v2 > 900 )
                    v3 = 10;
                  else
                    v3 = 9;
                }
                else
                {
                  v3 = 8;
                }
              }
              else
              {
                v3 = 7;
              }
            }
            else
            {
              v3 = 6;
            }
          }
          else
          {
            v3 = 5;
          }
        }
        else
        {
          v3 = 4;
        }
      }
      else
      {
        v3 = 3;
      }
    }
    else
    {
      v3 = 2;
    }
  }
  else
  {
    v3 = 1;
  }
  v4 = at<s16>(a1, 36) + at<s16>(a1, 38) + v3;
  if ( v4 > 4 )
  {
    if ( v4 > 8 )
    {
      if ( v4 > 12 )
      {
        if ( v4 > 16 )
        {
          if ( v4 > 20 )
          {
            if ( v4 > 24 )
            {
              if ( v4 > 28 )
              {
                if ( v4 > 32 )
                {
                  if ( v4 > 36 )
                    v5 = 20;
                  else
                    v5 = 18;
                }
                else
                {
                  v5 = 16;
                }
              }
              else
              {
                v5 = 15;
              }
            }
            else
            {
              v5 = 14;
            }
          }
          else
          {
            v5 = 13;
          }
        }
        else
        {
          v5 = 12;
        }
      }
      else
      {
        v5 = 11;
      }
    }
    else
    {
      v5 = 10;
    }
  }
  else
  {
    v5 = 9;
  }
  v6 = P((gc<u8>(0x802FD5F0) + 4 * (53 * at<s16>(a1, 30))));
  v7 = (s32)((u64)(1717986919LL * v5 * (mem<s16>(reinterpret_cast<u8*>(v6) + 14) + mem<s16>(reinterpret_cast<u8*>(v6) + 12))) >> 32) >> 2;
  v8 = (s16)(v7 + (v7 >> 31));
  G<s32>(0x805ABD54) = P(v8);
  if ( v8 > 20 )
  {
    if ( v8 > 40 )
    {
      if ( v8 > 60 )
      {
        if ( v8 > 80 )
        {
          if ( v8 > 100 )
          {
            if ( v8 > 120 )
            {
              if ( v8 > 140 )
              {
                if ( v8 > 160 )
                {
                  if ( v8 > 180 )
                    v9 = 10;
                  else
                    v9 = 9;
                }
                else
                {
                  v9 = 8;
                }
              }
              else
              {
                v9 = 7;
              }
            }
            else
            {
              v9 = 6;
            }
          }
          else
          {
            v9 = 5;
          }
        }
        else
        {
          v9 = 4;
        }
      }
      else
      {
        v9 = 3;
      }
    }
    else
    {
      v9 = 2;
    }
  }
  else
  {
    v9 = 1;
  }
  G<s32>(0x805ABD58) = P(v9);
  if ( !a1[259] )
  {
    G<s32>(0x805ABD58) = 0;
    G<s32>(0x805ABD54) = 0;
  }
  v10 = 0;
  v11 = game_rand();
  v12 = P(&G<u8>(0x80531390));
  v13 = (s16)(rol32((v11 << 28) - (v11 >> 31), 4) + (v11 >> 31));
  v14 = P(a1);
  v15 = P((char*)(gc<u8>(0x802FDDD0)) + 3 * v13);
  v16 = P((char*)(gc<u8>(0x802FDC90)) + 2 * v13);
  v17 = 0;
  v18 = 0;
  do
  {
    v19 = P(&(&g_frameCount)[28 * at<s16>(a1, 30) + 393 + v18]);
    gc_memset(P((s32)v19), 0, 12);
    v20 = v14[249];
    if ( v20 >= 0 )
    {
      v21 = P((u16*)&G<s32>(0x804A24EA) + 7 * v20);
      v22 = mem<u16>(v21 + (1));
      mem<u16>(v12) = P(mem<u16>(v21));
      v23 = mem<u16>(v21 + (2));
      mem<u16>(v12 + (1)) = P(v22);
      v24 = mem<u16>(v21 + (3));
      mem<u16>(v12 + (2)) = P(v23);
      v25 = mem<u16>(v21 + (4));
      mem<u16>(v12 + (3)) = P(v24);
      v26 = mem<u16>(v21 + (5));
      mem<u16>(v12 + (4)) = P(v25);
      mem<u16>(v12 + (5)) = P(v26);
    }
    if ( !v14[248] )
    {
      v27 = v17 + 256;
      a1[v17 + 256] = v9;
      v28 = (s8)a1[259];
      if ( v28 == 2 )
      {
        a1[v27] = v16[32 * (s8)a1[v27] - 32 + v10];
      }
      else if ( v28 == 3 )
      {
        a1[v27] = v15[48 * (s8)a1[v27] - 48 + v10];
      }
      if ( mem<s16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (290) + 2 * (7 * (s8)v14[249] + 1)) + (s8)a1[v27] > 10 )
        a1[v27] = 10 - mem<u16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (290) + 2 * (7 * (s8)v14[249] + 1));
      v29 = at<s16>(a1, 30);
      switch ( v29 )
      {
        case 1:
        case 6:
          if ( mem<s16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (292) + 2 * (7 * (s8)v14[249])) + (s8)a1[v27] > 10 )
            a1[v27] = 10 - mem<u16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (292) + 2 * (7 * (s8)v14[249]));
          mem<u16>(reinterpret_cast<u8*>(v19) + 6) = P((s8)a1[v27]);
          break;
        case 2:
        case 5:
          if ( mem<s16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (292) + 2 * (7 * (s8)v14[249] + 1)) + (s8)a1[v27] > 10 )
            a1[v27] = 10 - mem<u16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (292) + 2 * (7 * (s8)v14[249] + 1));
          mem<u16>(reinterpret_cast<u8*>(v19) + 8) = P((s8)a1[v27]);
          break;
        case 3:
        case 7:
          if ( mem<s16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (291) + 2 * (7 * (s8)v14[249] + 1)) + (s8)a1[v27] > 10 )
            a1[v27] = 10 - mem<u16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (291) + 2 * (7 * (s8)v14[249] + 1));
          mem<u16>(reinterpret_cast<u8*>(v19) + 4) = P((s8)a1[v27]);
          break;
        default:
          if ( mem<s16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (293) + 2 * (7 * (s8)v14[249])) + (s8)a1[v27] > 10 )
            a1[v27] = 10 - mem<u16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (293) + 2 * (7 * (s8)v14[249]));
          mem<u16>(reinterpret_cast<u8*>(v19) + 10) = P((s8)a1[v27]);
          break;
      }
      ++v10;
      mem<u16>(v19) = (s8)a1[v27];
      mem<u16>(reinterpret_cast<u8*>(v19) + 2) = P(2 * (s8)a1[v27]);
    }
    ++v17;
    v14 += 2;
    v12 += 6;
    v18 += 3;
  }
  while ( v17 < 3 );
  v30 = P((char*)&G<u8>(0x804A267E) + 112 * at<s16>(a1, 30));
  *v30 = a1[248];
  v30[1] = a1[249];
  v31 = P((char*)&G<u8>(0x804A2680) + 112 * at<s16>(a1, 30));
  *v31 = a1[250];
  v31[1] = a1[251];
  result = (s32)&G<u8>(0x804A2682) + 112 * at<s16>(a1, 30);
  mem<u8>(result) = a1[252];
  mem<u8>(result + 1) = P(a1[253]);
  return result;
}

// 8008F85C haken_data_set__FP10HAKEN_WORK
s32 haken_data_set(u8* a1) {
    alignas(8) u8 frame_[128] = {};  // original stack layout
    u16 (&v93)[16] = *reinterpret_cast<u16 (*)[16]>(frame_ + 8);
    u8 (&v94)[32] = *reinterpret_cast<u8 (*)[32]>(frame_ + 40);
    f64& v95 = *reinterpret_cast<f64*>(frame_ + 72);
    f64& v96 = *reinterpret_cast<f64*>(frame_ + 80);
    char* v2 = nullptr;
    u8* v3 = nullptr;
    u8* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    u8* v8 = nullptr;
    s16 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    u8* v12 = nullptr;
    s8 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s16 v16 = 0;
    u8* v17 = nullptr;
    s16 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    u8* v21 = nullptr;
    s16 v22 = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    s16 v25 = 0;
    s8 v26 = 0;
    s32 result = 0;
    s32 v28 = 0;
    s32 v29 = 0;
    s32 v30 = 0;
    s32 v31 = 0;
    s32 v32 = 0;
    s32 v33 = 0;
    s32 v34 = 0;
    s32 v35 = 0;
    s32 v36 = 0;
    s32 v37 = 0;
    s32 v38 = 0;
    s32 v39 = 0;
    s32 v40 = 0;
    s32 v41 = 0;
    s32 v42 = 0;
    s32 v43 = 0;
    s32 v44 = 0;
    s32 v45 = 0;
    s32 v46 = 0;
    s32 v47 = 0;
    s32 v48 = 0;
    s32 v49 = 0;
    s32 v50 = 0;
    s16* v51 = nullptr;
    s32 v52 = 0;
    u16* v53 = nullptr;
    s32 v54 = 0;
    u16* v55 = nullptr;
    u32 v56 = 0;
    bool v57 = 0;
    u32 v58 = 0;
    u32 v59 = 0;
    s32 v60 = 0;
    s16* v61 = nullptr;
    s32 v62 = 0;
    s32 v63 = 0;
    s32 v64 = 0;
    s32 v65 = 0;
    u8* v66 = nullptr;
    s16 v67 = 0;
    s32 v68 = 0;
    u8* v69 = nullptr;
    s16 v70 = 0;
    s32 v71 = 0;
    s32 v72 = 0;
    s16 v73 = 0;
    s32 v74 = 0;
    s32 v75 = 0;
    s32 v76 = 0;
    s32 v77 = 0;
    s32 v78 = 0;
    u32* v79 = nullptr;
    u8* v80 = nullptr;
    s16 v81 = 0;
    s32 v82 = 0;
    s32 v83 = 0;
    s16 v84 = 0;
    s16 v85 = 0;
    s16 v86 = 0;
    u32 v87 = 0;
    s32 v88 = 0;
    s16 v89 = 0;
    s16 v90 = 0;
    u32 v91 = 0;
    s32 v92 = 0;

  v2 = P((char*)&G<u8>(0x804A2638) + 112 * at<s16>(a1, 30));
  v3 = P(a1);
  gc_memset(P((s32)v2), 0, 112);
  G<s32>(0x805ABD44) = 0;
  v4 = P(a1);
  v5 = 0;
  G<s32>(0x805ABD40) = 0;
  G<s32>(0x805ABD48) = 0;
  at<u16>(a1, 38) = 0;
  at<u16>(a1, 34) = 0;
  at<u16>(a1, 36) = 0;
  a1[259] = 0;
  while ( v5 < at<s16>(a1, 296) )
  {
    v6 = at<u32>(v3, 300);
    if ( v6 >= -30 )
    {
      if ( v6 >= -20 )
      {
        if ( v6 >= -10 )
        {
          if ( v6 >= 0 )
          {
            if ( v6 >= 10 )
            {
              if ( v6 >= 20 )
              {
                if ( v6 >= 30 )
                {
                  if ( v6 >= 40 )
                    v4[248] = v6 < 50 && game_rand() % 100 > 90;
                  else
                    v4[248] = game_rand() % 100 > 80;
                }
                else
                {
                  v4[248] = game_rand() % 100 > 70;
                }
              }
              else
              {
                v4[248] = game_rand() % 100 > 60;
              }
            }
            else
            {
              v4[248] = game_rand() % 100 > 50;
            }
          }
          else
          {
            v4[248] = game_rand() % 100 > 40;
          }
        }
        else
        {
          v4[248] = game_rand() % 100 > 30;
        }
      }
      else
      {
        v4[248] = game_rand() % 100 > 20;
      }
    }
    else
    {
      v4[248] = game_rand() % 100 > 10;
    }
    v3 += 4;
    v4 += 2;
    ++v5;
  }
  v7 = 0;
  v8 = P(a1);
  v9 = hiword(mem<s32>(gc<u8>(0x802FD5F0) + 4 * (53 * at<s16>(a1, 30) + 3)));
  while ( v7 < at<s16>(a1, 296) )
  {
    v10 = v8[248];
    if ( v10 )
    {
      if ( v10 == 1 )
        v9 += mem<u8>(gc<u8>(0x802FE220) + 1 * (3 * mem<s16>((u32)((gc<u8>(0x802FDFB0))) + 2 * (12 * (s8)v8[249] + 2)) + v7));
    }
    else
    {
      ++a1[259];
    }
    v8 += 2;
    ++v7;
  }
  v11 = 0;
  G<s32>(0x805ABD4C) = P(v9);
  v12 = P(a1);
  G<s32>(0x805ABD50) = 0;
  while ( v11 < at<s16>(a1, 296) )
  {
    v13 = v12[249];
    v12 += 2;
    ++v11;
    v14 = mem<s16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (293) + 2 * (7 * v13));
    v9 -= v14;
    G<s32>(0x805ABD50) += v14;
  }
  v15 = at<s16>(a1, 260);
  v16 = v9 - v15;
  G<s32>(0x805ABD50) += v15;
  if ( G<s32>(0x805ABD50) < 0 )
    G<s32>(0x805ABD50) = 99999;
  if ( v16 < 0 )
    v16 = 0;
  v17 = P(a1);
  v18 = 0;
  mem<u32>(v2) = g_skipFrames;
  mem<u16>(reinterpret_cast<u8*>(v2) + 4) = P(v16);
  v19 = at<s16>(a1, 296);
  v20 = v19;
  if ( v19 > 0 )
  {
    do
    {
      if ( !v17[248] )
        v18 += mem<u16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (292) + 2 * (7 * (s8)v17[249]));
      v17 += 2;
      --v20;
    }
    while ( v20 );
  }
  v21 = P(a1);
  v22 = 0;
  v23 = at<s16>(a1, 296);
  if ( v19 > 0 )
  {
    do
    {
      if ( !v21[248] )
        v22 += mem<u16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (292) + 2 * (7 * (s8)v21[249]));
      v21 += 2;
      --v23;
    }
    while ( v23 );
  }
  v24 = a1[259];
  if ( v24 == 1 )
  {
    v22 *= 3;
  }
  else if ( v24 == 2 )
  {
    v95 = v22 ^ 0x80000000;
    v96 = (s32)(((f64)(s32)(((u32)(s64)(v95)) ^ 0x80000000)) * 1.5);
    v22 = (u16)(s64)(v96);
  }
  v25 = v22 + at<u16>(a1, 260);
  if ( v24 )
    G<s32>(0x805ABD40) = P(v25);
  v26 = a1[259];
  result = v26;
  if ( v26 )
  {
    v28 = (s16)(v18 + 2 * at<u16>(a1, 260));
    if ( v26 == 3 )
    {
      v28 = set_loword(v28, 2 * v28);
    }
    else if ( v26 == 2 )
    {
      v96 = v28 ^ 0x80000000;
      v95 = (s32)(((f64)(s32)(((u32)(s64)(v96)) ^ 0x80000000)) * 1.5);
      v28 = set_loword(v28, (u16)(s64)(v95));
    }
    if ( (s16)v28 >= 5 )
    {
      if ( (s16)v28 >= 10 )
      {
        if ( (s16)v28 >= 15 )
        {
          if ( (s16)v28 >= 20 )
          {
            if ( (s16)v28 >= 25 )
            {
              if ( (s16)v28 >= 30 )
              {
                if ( (s16)v28 >= 35 )
                {
                  if ( (s16)v28 >= 40 )
                  {
                    if ( (s16)v28 >= 45 )
                      v29 = 6;
                    else
                      v29 = 5;
                  }
                  else
                  {
                    v29 = 4;
                  }
                }
                else
                {
                  v29 = 4;
                }
              }
              else
              {
                v29 = 3;
              }
            }
            else
            {
              v29 = 3;
            }
          }
          else
          {
            v29 = 2;
          }
        }
        else
        {
          v29 = 2;
        }
      }
      else
      {
        v29 = 1;
      }
    }
    else
    {
      v29 = 1;
    }
    v30 = 0;
    v31 = 0;
    v32 = mem<s16>((u32)(&G<u8>(0x804A249E)) + 2 * (5 * at<s16>(a1, 30)));
    v33 = 2;
    do
    {
      if ( ((v32 >> v31) & 1) != 0 )
        ++v30;
      v34 = v31 + 1;
      if ( ((v32 >> v34) & 1) != 0 )
        ++v30;
      v35 = v34 + 1;
      if ( ((v32 >> v35) & 1) != 0 )
        ++v30;
      v36 = v35 + 1;
      if ( ((v32 >> v36) & 1) != 0 )
        ++v30;
      v37 = v36 + 1;
      if ( ((v32 >> v37) & 1) != 0 )
        ++v30;
      v38 = v37 + 1;
      if ( ((v32 >> v38) & 1) != 0 )
        ++v30;
      v39 = v38 + 1;
      if ( ((v32 >> v39) & 1) != 0 )
        ++v30;
      v40 = v39 + 1;
      if ( ((v32 >> v40) & 1) != 0 )
        ++v30;
      v31 = v40 + 1;
      --v33;
    }
    while ( v33 );
    if ( (s16)v30 >= (s16)v29 )
    {
      at<u16>(a1, 36) = P(v29);
    }
    else
    {
      v41 = 0;
      v42 = 0;
      v43 = 2;
      do
      {
        if ( ((v32 >> v42) & 1) != 0 )
          ++v41;
        v44 = v42 + 1;
        if ( ((v32 >> v44) & 1) != 0 )
          ++v41;
        v45 = v44 + 1;
        if ( ((v32 >> v45) & 1) != 0 )
          ++v41;
        v46 = v45 + 1;
        if ( ((v32 >> v46) & 1) != 0 )
          ++v41;
        v47 = v46 + 1;
        if ( ((v32 >> v47) & 1) != 0 )
          ++v41;
        v48 = v47 + 1;
        if ( ((v32 >> v48) & 1) != 0 )
          ++v41;
        v49 = v48 + 1;
        if ( ((v32 >> v49) & 1) != 0 )
          ++v41;
        v50 = v49 + 1;
        if ( ((v32 >> v50) & 1) != 0 )
          ++v41;
        v42 = v50 + 1;
        --v43;
      }
      while ( v43 );
      at<u16>(a1, 36) = P(v41);
    }
    gc_memset(P((s32)v94), 0, 32);
    for ( s32 k = 0; k < 16; ++k )
      v93[k] = mem<u16>(gc<u8>(0x802FD5B0) + 2 * k);
    v51 = P((s16*)v94);
    v52 = 0;
    v53 = P(v94);
    do
    {
      v54 = game_rand() % (16 - v52);
      v55 = P(&v93[v54]);
      mem<u16>(v53) = P(mem<u16>(v55));
      v57 = v54 >= 15;
      v56 = 15 - v54;
      if ( !v57 )
      {
        v58 = v56 >> 3;
        if ( !(v56 >> 3) )
          goto LABEL_137;
        do
        {
          mem<u16>(v55) = P(mem<u16>(v55 + (1)));
          mem<u16>(v55 + (1)) = P(mem<u16>(v55 + (2)));
          mem<u16>(v55 + (2)) = P(mem<u16>(v55 + (3)));
          mem<u16>(v55 + (3)) = P(mem<u16>(v55 + (4)));
          mem<u16>(v55 + (4)) = P(mem<u16>(v55 + (5)));
          mem<u16>(v55 + (5)) = P(mem<u16>(v55 + (6)));
          mem<u16>(v55 + (6)) = P(mem<u16>(v55 + (7)));
          mem<u16>(v55 + (7)) = P(mem<u16>(v55 + (8)));
          v55 += 8;
          --v58;
        }
        while ( v58 );
        v56 &= 7u;
        if ( v56 )
        {
LABEL_137:
          v59 = v56;
          do
          {
            mem<u16>(v55) = P(mem<u16>(v55 + (1)));
            ++v55;
            --v59;
          }
          while ( v59 );
        }
      }
      ++v52;
      ++v53;
    }
    while ( v52 < 16 );
    v60 = 0;
    v61 = P((s16*)v94);
    mem<u16>(reinterpret_cast<u8*>(v2) + 6) = 0;
    mem<u16>(reinterpret_cast<u8*>(v2) + 40) = P(mem<u16>((u32)(&G<u8>(0x804A249E)) + 2 * (5 * at<s16>(a1, 30))));
    while ( v60 < (s16)v29 && v60 != 16 )
    {
      v62 = mem<s16>(reinterpret_cast<u8*>(v2) + 40);
      v63 = mem<s16>(v61);
      if ( ((v62 >> v63) & 1) != 0 )
      {
        v64 = 53 * at<s16>(a1, 30);
        if ( mem<s32>(gc<u8>(0x802FD5F0) + 4 * (v64 + 13 + 15 - v63)) == -1 )
        {
          ++v29;
        }
        else if ( mem<s16>((gc<u8>(0x802FD5F0) + 4 * (v64 + 4)) + 2 * (15 - v63 + 1)) > v25 )
        {
          ++v29;
        }
        else
        {
          mem<u16>(reinterpret_cast<u8*>(v2) + 40) = P(v62 & ~(u16)(1 << v63));
          mem<u32>(&v2[4 * (s16)(mem<u16>(reinterpret_cast<u8*>(v2) + 6))++ + 8]) = mem<s32>(gc<u8>(0x802FD5F0) + 4 * (53 * at<s16>(a1, 30) + 13 + 15 - v63));
        }
      }
      else
      {
        ++v29;
      }
      ++v61;
      ++v60;
    }
    v65 = at<s16>(a1, 296);
    v66 = P(a1);
    v67 = 0;
    v68 = v65;
    if ( v65 > 0 )
    {
      do
      {
        if ( !v66[248] )
          v67 += mem<u16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (292) + 2 * (7 * (s8)v66[249] + 1));
        v66 += 2;
        --v68;
      }
      while ( v68 );
    }
    v69 = P(a1);
    v70 = 0;
    v71 = at<s16>(a1, 296);
    if ( v65 > 0 )
    {
      do
      {
        if ( !v69[248] )
          v70 += mem<u16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (292) + 2 * (7 * (s8)v69[249] + 1));
        v69 += 2;
        --v71;
      }
      while ( v71 );
    }
    v72 = (s8)a1[259];
    if ( v72 == 1 )
    {
      v70 *= 3;
    }
    else if ( v72 == 2 )
    {
      v96 = v70 ^ 0x80000000;
      v95 = (s32)(((f64)(s32)(((u32)(s64)(v96)) ^ 0x80000000)) * 1.5);
      v70 = (u16)(s64)(v95);
    }
    v73 = v70 + at<u16>(a1, 260);
    G<s32>(0x805ABD44) = P(v73);
    v74 = (s16)(v67 + 2 * at<u16>(a1, 260));
    if ( v74 >= 5 )
    {
      if ( v74 >= 10 )
      {
        if ( v74 >= 15 )
        {
          if ( v74 >= 20 )
          {
            if ( v74 >= 25 )
            {
              if ( v74 >= 30 )
              {
                if ( v74 >= 35 )
                {
                  if ( v74 >= 40 )
                  {
                    if ( v74 >= 45 )
                      v75 = 6;
                    else
                      v75 = 5;
                  }
                  else
                  {
                    v75 = 4;
                  }
                }
                else
                {
                  v75 = 4;
                }
              }
              else
              {
                v75 = 3;
              }
            }
            else
            {
              v75 = 3;
            }
          }
          else
          {
            v75 = 2;
          }
        }
        else
        {
          v75 = 2;
        }
      }
      else
      {
        v75 = 1;
      }
    }
    else
    {
      v75 = 1;
    }
    at<u16>(a1, 38) = P(v75);
    v76 = 0;
    mem<u16>(reinterpret_cast<u8*>(v2) + 42) = 0;
    mem<u16>(reinterpret_cast<u8*>(v2) + 64) = P(mem<u16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (272) + 2 * (5 * at<s16>(a1, 30))));
    while ( v76 < (s16)v75 && v76 != 16 )
    {
      v77 = at<s16>(a1, 30);
      v78 = mem<s16>(v51);
      if ( ((mem<s16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (272) + 2 * (5 * v77)) >> v78) & 1) != 0 )
      {
        v79 = P((gc<u8>(0x802FD5F0) + 4 * (53 * v77)));
        if ( mem<u32>(v79 + (15 - v78 + 37)) == -1 )
        {
          ++v75;
        }
        else if ( mem<s16>((u32)(v79) + 2 * (15 - v78 + 58)) > v73 )
        {
          ++v75;
        }
        else
        {
          mem<u16>(reinterpret_cast<u8*>(v2) + 64) &= ~(u16)(1 << v78);
          mem<u32>(&v2[4 * (s16)(mem<u16>(reinterpret_cast<u8*>(v2) + 42))++ + 44]) = mem<s32>(gc<u8>(0x802FD5F0) + 4 * (53 * at<s16>(a1, 30) + 37 + 15 - v78));
        }
      }
      else
      {
        ++v75;
      }
      ++v51;
      ++v76;
    }
    v80 = P(a1);
    v81 = 0;
    v82 = at<s16>(a1, 296);
    if ( v82 > 0 )
    {
      do
      {
        if ( !v80[248] )
          v81 += mem<u16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (291) + 2 * (7 * (s8)v80[249] + 1));
        v80 += 2;
        --v82;
      }
      while ( v82 );
    }
    v83 = (s8)a1[259];
    v84 = v81 + 2 * at<u16>(a1, 260);
    v85 = v84;
    if ( v83 == 3 )
    {
      v85 = 2 * v84;
    }
    else if ( v83 == 2 )
    {
      v96 = v84 ^ 0x80000000;
      v95 = (s32)(((f64)(s32)(((u32)(s64)(v96)) ^ 0x80000000)) * 1.5);
      v85 = (u16)(s64)(v95);
    }
    G<s32>(0x805ABD48) = P(v85);
    if ( v85 >= 5 )
    {
      if ( v85 >= 10 )
      {
        if ( v85 >= 15 )
        {
          if ( v85 >= 20 )
          {
            if ( v85 >= 25 )
            {
              if ( v85 >= 30 )
              {
                if ( v85 >= 35 )
                {
                  if ( v85 >= 40 )
                  {
                    if ( v85 >= 45 )
                      v86 = 1000;
                    else
                      v86 = 900;
                  }
                  else
                  {
                    v86 = 800;
                  }
                }
                else
                {
                  v86 = 700;
                }
              }
              else
              {
                v86 = 600;
              }
            }
            else
            {
              v86 = 500;
            }
          }
          else
          {
            v86 = 400;
          }
        }
        else
        {
          v86 = 300;
        }
      }
      else
      {
        v86 = 200;
      }
    }
    else
    {
      v86 = 100;
    }
    v87 = game_rand();
    v88 = (s16)(rol32((v87 << 28) - (v87 >> 31), 4) + (v87 >> 31));
    if ( v88 )
    {
      switch ( v88 )
      {
        case 1:
          v89 = 7 * v86;
          break;
        case 2:
          v89 = 7 * v86;
          break;
        case 3:
          v89 = 8 * v86;
          break;
        case 4:
          v89 = 8 * v86;
          break;
        case 5:
          v89 = 9 * v86;
          break;
        case 6:
          v89 = 9 * v86;
          break;
        case 7:
          v89 = 10 * v86;
          break;
        case 8:
          v89 = 10 * v86;
          break;
        case 9:
          v89 = 11 * v86;
          break;
        case 10:
          v89 = 11 * v86;
          break;
        case 11:
          v89 = 12 * v86;
          break;
        case 12:
          v89 = 12 * v86;
          break;
        case 13:
          v89 = 13 * v86;
          break;
        case 14:
          v89 = 13 * v86;
          break;
        default:
          v89 = 14 * v86;
          break;
      }
    }
    else
    {
      v89 = 6 * v86;
    }
    v90 = v89 / 10;
    v91 = game_rand();
    v92 = (s16)(rol32((v91 << 28) - (v91 >> 31), 4) + (v91 >> 31));
    if ( v92 )
    {
      switch ( v92 )
      {
        case 1:
          v90 -= 6;
          break;
        case 2:
          v90 -= 5;
          break;
        case 3:
          v90 -= 4;
          break;
        case 4:
          v90 -= 3;
          break;
        case 5:
          v90 -= 2;
          break;
        case 6:
          --v90;
          break;
        default:
          if ( v92 != 7 )
          {
            switch ( v92 )
            {
              case 8:
                ++v90;
                break;
              case 9:
                v90 += 2;
                break;
              case 10:
                v90 += 3;
                break;
              case 11:
                v90 += 4;
                break;
              case 12:
                v90 += 5;
                break;
              case 13:
                v90 += 6;
                break;
              case 14:
                v90 += 7;
                break;
              default:
                v90 += 8;
                break;
            }
          }
          break;
      }
    }
    else
    {
      v90 -= 7;
    }
    result = mem<s16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (271) + 2 * (5 * at<s16>(a1, 30)));
    if ( result < v90 )
      v90 = mem<u16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (271) + 2 * (5 * at<s16>(a1, 30)));
    mem<u16>(reinterpret_cast<u8*>(v2) + 66) = P(v90);
    at<u16>(a1, 34) = P(v90);
  }
  return result;
}

// 80090900 ctrl_haken_cursor__FP7task_st
void ctrl_haken_cursor(task_st* t) {
    u8* v2 = nullptr;
    s32 v3 = 0;
    s32 result = 0;
    char* v5 = nullptr;
    s16 v6 = 0;
    s16 v7 = 0;
    s32 v8 = 0;
    u64 v9 = 0;
    u64 v10 = 0;
    u64 v11 = 0;
    s32 v12 = 0;
    s16 v13 = 0;
    u64 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s16 v17 = 0;
    s16 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    s16 v25 = 0;
    char* v26 = nullptr;
    s32 i = 0;
    char v28 = 0;
    s16 v29 = 0;
    f64 v30 = 0;
    char* v31 = nullptr;
    u8* v32 = nullptr;
    s32 j = 0;
    char v34 = 0;
    u64 v35 = 0;
    u64 v36 = 0;
    u64 v37 = 0;
    u64 v38 = 0;
    s32 v39 = 0;
    s32 v40 = 0;
    s32 v41 = 0;
    f64 v42 = 0;
    u64 v43 = 0;
    u64 v44 = 0;
    u64 v45 = 0;
    u64 v46 = 0;
    s32 v47 = 0;
    s16 v48 = 0;
    u64 v49 = 0;
    s32 v50 = 0;
    s32 v51 = 0;
    s32 v52 = 0;
    u8* v53 = nullptr;
    s32 v54 = 0;
    s32 v55 = 0;
    u8* v56 = nullptr;
    u32 v57 = 0;
    bool v58 = 0;
    u32 v59 = 0;
    u32 v60 = 0;
    s32 v61 = 0;
    s16 v62 = 0;
    s32 v63 = 0;
    s32 v64 = 0;
    s32* v65 = nullptr;
    s32 v66 = 0;
    s32 v67 = 0;
    s32 v68 = 0;
    s32 v69 = 0;
    s32 v70 = 0;
    char* v71 = nullptr;
    s32 v72 = 0;
    char* v73 = nullptr;
    s32 v74 = 0;
    char* v75 = nullptr;
    s32 v76 = 0;
    char* v77 = nullptr;
    s32 v78 = 0;
    char* v79 = nullptr;
    s32 v80 = 0;
    s32 v81 = 0;
    s32 v82 = 0;
    s32 v83 = 0;
    u8* v84 = nullptr;
    s32 v85 = 0;
    s32 v86 = 0;
    s32 v87 = 0;
    s16 v88 = 0;
    s32 v89 = 0;
    s32 v90 = 0;
    u64 v91 = 0;
    u64 v92 = 0;
    u64 v93 = 0;
    s16 v94 = 0;
    s16 v95 = 0;
    u64 v96 = 0;
    u64 v97 = 0;
    u64 v98 = 0;
    s32 v99 = 0;
    s16 v100 = 0;
    s16 a7 = 0;
    u64 v102 = 0;
    u64 v103 = 0;
    u64 v104 = 0;
    s32 v105 = 0;
    char v106 = 0;
    s32 v107 = 0;
    char v108 = 0;
    s32 v109 = 0;
    s32 v110 = 0;
    s32 v111 = 0;
    s32 v112 = 0;
    u64 v113 = 0;
    s32 v114 = 0;
    s16 v115 = 0;
    u64 v116 = 0;
    u32* v117 = nullptr;
    u32* v118 = nullptr;
    u32* v119 = nullptr;
    s32 v120 = 0;
    u64 v121 = 0;
    u64 v122 = 0;
    u64 v123 = 0;

  v2 = P(&t->at<u8>(24));
  v3 = t->at<s16>(50);
  v5 = P((char*)&G<u8>(0x804A2638) + 112 * t->at<s16>(54));
  result = (s32)&(&g_frameCount)[28 * t->at<s16>(54)];
  if ( v3 != 3 )
  {
    if ( v3 >= 3 )
    {
      if ( v3 == 5 )
      {
        switch ( v2[1] )
        {
          case 0u:
            at<u16>(v2, 28) = 350;
            if ( (g_pad[0].trig & 0x100) != 0 || (g_pad[0].trig & 0x200) != 0 )
            {
              at<u32>(v2, 8) = 0;
              if ( v5[71] >= 0 )
                ++at<u32>(v2, 8);
              if ( v5[73] >= 0 )
                ++at<u32>(v2, 8);
              if ( v5[75] >= 0 )
                ++at<u32>(v2, 8);
              goto LABEL_325;
            }
            break;
          case 1u:
            set_string_dic(0, 12, mem<s16>((gc<u8>(0x802FDFB0)) + 2 * (12 * v5[71])));
            if ( v5[70] )
            {
              at<u16>(v2, 28) = 355;
            }
            else
            {
              v105 = mem<s16>(reinterpret_cast<u8*>(v5) + 76);
              if ( (u16)v105 )
              {
                if ( v105 == 1 )
                {
                  at<u16>(v2, 28) = 353;
                }
                else if ( v105 == 2 )
                {
                  at<u16>(v2, 28) = 352;
                }
                else
                {
                  at<u16>(v2, 28) = 351;
                }
              }
              else
              {
                at<u16>(v2, 28) = 354;
              }
            }
            if ( (g_pad[0].trig & 0x100) != 0 || (g_pad[0].trig & 0x200) != 0 )
              goto LABEL_325;
            break;
          case 2u:
            v106 = v5[73];
            if ( v106 < 0 )
            {
              v2[1] = 4;
            }
            else
            {
              set_string_dic(0, 12, mem<s16>((gc<u8>(0x802FDFB0)) + 2 * (12 * v106)));
              if ( v5[72] )
              {
                at<u16>(v2, 28) = 355;
              }
              else
              {
                v107 = mem<s16>(reinterpret_cast<u8*>(v5) + 88);
                if ( (u16)v107 )
                {
                  if ( v107 == 1 )
                  {
                    at<u16>(v2, 28) = 353;
                  }
                  else if ( v107 == 2 )
                  {
                    at<u16>(v2, 28) = 352;
                  }
                  else
                  {
                    at<u16>(v2, 28) = 351;
                  }
                }
                else
                {
                  at<u16>(v2, 28) = 354;
                }
              }
              if ( (g_pad[0].trig & 0x100) != 0 || (g_pad[0].trig & 0x200) != 0 )
                goto LABEL_325;
            }
            break;
          case 3u:
            v108 = v5[75];
            if ( v108 < 0 )
            {
              v2[1] = 4;
            }
            else
            {
              set_string_dic(0, 12, mem<s16>((gc<u8>(0x802FDFB0)) + 2 * (12 * v108)));
              if ( v5[74] )
              {
                at<u16>(v2, 28) = 355;
              }
              else
              {
                v109 = mem<s16>(reinterpret_cast<u8*>(v5) + 100);
                if ( (u16)v109 )
                {
                  if ( v109 == 1 )
                  {
                    at<u16>(v2, 28) = 353;
                  }
                  else if ( v109 == 2 )
                  {
                    at<u16>(v2, 28) = 352;
                  }
                  else
                  {
                    at<u16>(v2, 28) = 351;
                  }
                }
                else
                {
                  at<u16>(v2, 28) = 354;
                }
              }
              if ( (g_pad[0].trig & 0x100) != 0 || (g_pad[0].trig & 0x200) != 0 )
                goto LABEL_325;
            }
            break;
          case 4u:
            at<u16>(v2, 28) = 356;
            if ( (g_pad[0].trig & 0x100) != 0 || (g_pad[0].trig & 0x200) != 0 )
            {
LABEL_325:
              Se_On(0, 1, 0);
              ++v2[1];
            }
            break;
          case 5u:
            v110 = mem<s16>(reinterpret_cast<u8*>(v5) + 6) + mem<s16>(reinterpret_cast<u8*>(v5) + 68);
            if ( v110 < 3 || mem<s16>(reinterpret_cast<u8*>(v5) + 42) < 2 || mem<s16>(reinterpret_cast<u8*>(v5) + 66) < 100 )
            {
              if ( v110 < 3 || mem<s16>(reinterpret_cast<u8*>(v5) + 42) < 2 )
              {
                if ( v110 < 3 || mem<s16>(reinterpret_cast<u8*>(v5) + 66) < 100 )
                {
                  if ( v110 < 2 || mem<s16>(reinterpret_cast<u8*>(v5) + 66) < 100 )
                  {
                    if ( v110 < 3 )
                    {
                      v111 = mem<s16>(reinterpret_cast<u8*>(v5) + 42);
                      if ( v111 < 3 )
                      {
                        v112 = mem<s16>(reinterpret_cast<u8*>(v5) + 66);
                        if ( v112 < 300 )
                        {
                          if ( v110 < 1 && v111 < 1 && v112 < 1 )
                            at<u16>(v2, 28) = 365;
                          else
                            at<u16>(v2, 28) = 364;
                        }
                        else
                        {
                          at<u16>(v2, 28) = 363;
                        }
                      }
                      else
                      {
                        at<u16>(v2, 28) = 362;
                      }
                    }
                    else
                    {
                      at<u16>(v2, 28) = 361;
                    }
                  }
                  else
                  {
                    at<u16>(v2, 28) = 360;
                  }
                }
                else
                {
                  at<u16>(v2, 28) = 359;
                }
              }
              else
              {
                at<u16>(v2, 28) = 358;
              }
            }
            else
            {
              at<u16>(v2, 28) = 357;
            }
            if ( (g_pad[0].trig & 0x100) != 0 || (g_pad[0].trig & 0x200) != 0 )
            {
              Se_On(0, 1, 0);
              t->child_done = 0;
              v113 = name2id("haken");
              make_kaiwawin(v113, 366, P(t));
              ++v2[1];
            }
            haken_ctrl_scroll(1, P(v2));
            break;
          case 6u:
            haken_ctrl_scroll(1, P(v2));
            v114 = t->child_done;
            if ( v114 == 2 )
            {
              set_fade_out();
              ++v2[1];
            }
            else if ( v114 == 3 )
            {
              v2[1] = 5;
            }
            else if ( v114 >= 100 )
            {
              t->child_done = 0;
              v115 = v114 - 100;
              v116 = name2id("haken");
              make_kaiwawin(v116, v115, P(t));
            }
            break;
          case 7u:
            haken_ctrl_scroll(1, P(v2));
            if ( !check_fade() )
            {
              if ( v5[71] >= 0 )
              {
                v117 = P(mem<u32>(reinterpret_cast<u8*>(v2) + 236));
                mem<u32>(v117 + (1)) = 0;
                mem<u32>(v117) = 0;
                --g_word21CE;
              }
              if ( v5[73] >= 0 )
              {
                v118 = P(mem<u32>(reinterpret_cast<u8*>(v2) + 240));
                mem<u32>(v118 + (1)) = 0;
                mem<u32>(v118) = 0;
                --g_word21CE;
              }
              if ( v5[75] >= 0 )
              {
                v119 = P(mem<u32>(reinterpret_cast<u8*>(v2) + 244));
                mem<u32>(v119 + (1)) = 0;
                mem<u32>(v119) = 0;
                --g_word21CE;
              }
              set_fade_in();
              haken_result_add_metto(at<s16>(v2, 30));
              v120 = (&G<u8>(0x804A2490))[0] == 1;
              if ( G<u8>(0x804A2491) == 1 )
                ++v120;
              if ( G<u8>(0x804A2492) == 1 )
                ++v120;
              if ( G<u8>(0x804A2493) == 1 )
                ++v120;
              if ( G<u8>(0x804A2494) == 1 )
                ++v120;
              if ( G<u8>(0x804A2495) == 1 )
                ++v120;
              if ( G<u8>(0x804A2496) == 1 )
                ++v120;
              if ( G<u8>(0x804A2497) == 1 )
                ++v120;
              if ( v120 == 8 )
                check_target_data(25);
              at<u16>(v2, 26) = 1;
              v2[1] = 0;
            }
            break;
          default:
            break;
        }
        disp_get_item_info(P(v2));
        if ( (s8)v2[1] >= 6 )
        {
          at<u16>(v2, 32) += 4;
          if ( at<s16>(v2, 32) >= 556 )
            at<u16>(v2, 32) = 4;
        }
        else
        {
          v121 = name2id("haken");
          print_mes2(104, 320, 32, 320, 364, v121, at<u16>(v2, 28), 5);
          at<u16>(v2, 32) += 4;
          if ( at<s16>(v2, 32) >= 556 )
            at<u16>(v2, 32) = 4;
        }
        disp_sprite2(32, 319, P((gc<u8>(0x802FD240))), 0xFFFFFFFF, 18, 5);
        v122 = name2id("white");
        disp_panel2( 12, 319, 76, 436, at<u16>(v2, 32), 0, 300.0f, 20, 0x80000000, v122, 0.0f, 1.0f, 5);
        v123 = name2id("new4");
        disp_panel2( 12, 319, 628, 436, 0, 0, 200.0f, 21, 0xFFFFFFFF, v123, 0.0f, 1.0f, 5);
        disp_sprite(0, 0, 527, 0xFFFFFFFF, 17, -1, nullptr);
        if ( v2[1] == 5 )
        {
          at<u16>(v2, 316) = 16;
          at<u16>(v2, 16) = 361;
          at<u16>(v2, 18) = P(27 * (at<u16>(v2, 312) - at<u16>(v2, 314)) + 45);
          disp_cursor(P(v2), 10);
          { haken_ctrl_cursor(P(v2 + 312), 1, 0); return; }
        }
      }
      else if ( v3 < 5 )
      {
        if ( (g_pad[0].repeat & 8) != 0 )
        {
          Se_On(0, 0, 0);
          v94 = at<u16>(v2, 22) - 1;
          at<u16>(v2, 22) = P(v94);
          if ( v94 < 0 )
            at<u16>(v2, 22) = 7;
        }
        else if ( (g_pad[0].repeat & 4) != 0 )
        {
          Se_On(0, 0, 0);
          v95 = at<u16>(v2, 22) + 1;
          at<u16>(v2, 22) = P(v95);
          if ( v95 > 7 )
            at<u16>(v2, 22) = 0;
        }
        at<u16>(v2, 16) = 24;
        at<u16>(v2, 18) = P(27 * at<u16>(v2, 22) + 53);
        if ( (g_pad[0].trig & 0x200) != 0 )
        {
          Se_On(0, 2, 0);
          at<u16>(v2, 26) = 0;
        }
        at<u16>(v2, 28) = 113;
        v96 = name2id("haken");
        print_mes2(104, 320, 32, 320, 364, v96, at<u16>(v2, 28), 5);
        at<u16>(v2, 32) += 4;
        if ( at<s16>(v2, 32) >= 556 )
          at<u16>(v2, 32) = 4;
        disp_sprite2(32, 319, P((gc<u8>(0x802FD240))), 0xFFFFFFFF, 18, 5);
        v97 = name2id("white");
        disp_panel2( 12, 319, 76, 436, at<u16>(v2, 32), 0, 300.0f, 20, 0x80000000, v97, 0.0f, 1.0f, 5);
        v98 = name2id("new4");
        disp_panel2( 12, 319, 628, 436, 0, 0, 200.0f, 21, 0xFFFFFFFF, v98, 0.0f, 1.0f, 5);
        disp_sprite(0, 0, 527, 0xFFFFFFFF, 17, -1, nullptr);
        v99 = 0;
        v100 = 53;
        a7 = at<u16>(v2, 22) + 160;
        do
        {
          v102 = name2id("haken");
          print_mes2(28, v100, 24, -1, -1, v102, v99++ + 150, 4);
          v100 += 27;
        }
        while ( v99 < 8 );
        v103 = name2id("haken");
        print_mes2(273, 30, 24, -1, -1, v103, a7, 4);
        disp_sprite(19, 9, 490, 0xFFFFFFFF, 18, 5, nullptr);
        disp_sprite(260, 13, 491, 0xFFFFFFFF, 18, 5, nullptr);
        v104 = name2id("haken");
        print_mes2(86, 286, 24, -1, -1, v104, 43, 4);
        { disp_cursor(P(v2), 9); return; }
      }
    }
    else if ( v3 == 1 )
    {
      v15 = (s8)v2[1];
      if ( v15 == 1 )
      {
        disp_hosi_list(320, 80, P(v2));
        if ( !check_fade() )
        {
          v25 = 0;
          v26 = P(v5);
          for ( i = 0; i < 3; ++i )
          {
            v28 = v26[71];
            if ( v28 >= 0 )
            {
              v29 = g_word21CE++;
              make_arc_tbl(i, v29, P(mem<u32>((u32)((gc<u8>(0x802FDFB0))) + 4 * (6 * v28 + 4))));
              ++v25;
            }
            v26 += 2;
          }
          make_arc_tbl(v25, 99, nullptr);
          load_arc(0);
          ++v2[1];
        }
      }
      else if ( v15 >= 1 )
      {
        if ( v15 < 3 && !arc_sync(0) )
        {
          at<u16>(v2, 312) = 0;
          at<u16>(v2, 314) = 0;
          mem<u16>(reinterpret_cast<u8*>(v5) + 68) = 0;
          unit_matrix(P(v2 + 188));
          v30 = get_tan(910);
          set_win_camera( P(v2 + 188), (f32)(448.0f / (f32)(2.0f * (f32)v30)));
          v31 = P(v5);
          v32 = P(v2);
          for ( j = 0; j < 3; ++j )
          {
            v34 = v31[71];
            if ( v34 >= 0 )
            {
              v35 = name2id(P(mem<u32>((u32)((gc<u8>(0x802FDFB0))) + 4 * (6 * v34 + 5))));
              at<u32>(v32, 236) = P(alloc_chr_info(v35));
              mem<u16>(at<u32>(v32, 236) + 8) = 0;
              mem<u16>(at<u32>(v32, 236) + 12) = 0;
              mem<u16>(at<u32>(v32, 236) + 14) = 1;
              set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v32) + 236)));
              if ( v31[70] != 1 && mem<s16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (270) + 2 * (5 * at<s16>(v2, 30))) <= 3 )
                mem<u16>(reinterpret_cast<u8*>(v5) + 68) = 1;
            }
            v32 += 4;
            v31 += 2;
          }
          v2[1] = 0;
          at<u16>(v2, 26) = 5;
          set_fade_in2();
        }
      }
      else if ( v15 >= 0 )
      {
        v16 = (&G<u8>(0x804A2490))[0] != 0;
        if ( G<u8>(0x804A2491) )
          ++v16;
        if ( G<u8>(0x804A2492) )
          ++v16;
        if ( G<u8>(0x804A2493) )
          ++v16;
        if ( G<u8>(0x804A2494) )
          ++v16;
        if ( G<u8>(0x804A2495) )
          ++v16;
        if ( G<u8>(0x804A2496) )
          ++v16;
        if ( G<u8>(0x804A2497) )
          ++v16;
        if ( v16 )
        {
          if ( (g_pad[0].repeat & 8) != 0 )
          {
            Se_On(0, 0, 0);
            v17 = at<u16>(v2, 30) - 1;
            at<u16>(v2, 30) = P(v17);
            if ( v17 < 0 )
              at<u16>(v2, 30) = P(v16 - 1);
          }
          else if ( (g_pad[0].repeat & 4) != 0 )
          {
            Se_On(0, 0, 0);
            v18 = at<u16>(v2, 30) + 1;
            at<u16>(v2, 30) = P(v18);
            if ( v18 > v16 - 1 )
              at<u16>(v2, 30) = 0;
          }
        }
        if ( (g_pad[0].trig & 0x100) != 0 )
        {
          v19 = *((char*)&(&g_frameCount)[268] + at<s16>(v2, 30));
          if ( v19 == 2 )
          {
            Se_On(0, 1, 0);
            at<u16>(v2, 26) = 3;
          }
          else if ( v19 == 4 )
          {
            Se_On(0, 1, 0);
            set_fade_out2();
            ++v2[1];
          }
          else
          {
            Se_On(0, 3, 0);
          }
          v2[254] = -1;
          v2[252] = -1;
          v2[250] = -1;
          v2[248] = -1;
          v2[255] = -1;
          v2[253] = -1;
          v2[251] = -1;
          v2[249] = -1;
        }
        else if ( (g_pad[0].trig & 0x200) != 0 )
        {
          Se_On(0, 2, 0);
          v2[1] = 0;
          at<u16>(v2, 26) = 0;
        }
        at<u16>(v2, 16) = 35;
        at<u16>(v2, 18) = P(27 * at<u16>(v2, 30) + 53);
        set_string_dic(0, 8, at<s16>(v2, 30) + 1);
        v20 = at<s16>(v2, 30);
        v21 = *((char*)&(&g_frameCount)[268] + v20);
        switch ( v21 )
        {
          case 1:
            at<u16>(v2, 28) = 112;
            break;
          case 2:
            v22 = mem<s16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (270) + 2 * (5 * v20));
            if ( v22 >= 3 )
            {
              at<u16>(v2, 28) = 213;
            }
            else
            {
              v23 = 53 * v20;
              v24 = mem<s32>(gc<u8>(0x802FD5F0) + 4 * (v23 + v22)) & 0xF0000;
              if ( v24 == 196608 )
              {
                at<u16>(v2, 28) = 209;
              }
              else if ( (mem<s32>(gc<u8>(0x802FD5F0) + 4 * (v23 + v22)) & 0xF0000u) >= 0x30000 )
              {
                if ( v24 == 458752 )
                {
                  at<u16>(v2, 28) = 211;
                }
                else if ( (mem<s32>(gc<u8>(0x802FD5F0) + 4 * (v23 + v22)) & 0xF0000u) >= 0x70000 )
                {
                  if ( v24 == 0x80000 )
                  {
                    if ( (u16)mem<s32>(gc<u8>(0x802FD5F0) + 4 * (v23 + v22)) >= 0xAu )
                    {
                      if ( (u16)mem<s32>(gc<u8>(0x802FD5F0) + 4 * (v23 + v22)) >= 0x14u )
                      {
                        if ( (u16)mem<s32>(gc<u8>(0x802FD5F0) + 4 * (v23 + v22)) >= 0x28u )
                        {
                          if ( (u16)mem<s32>(gc<u8>(0x802FD5F0) + 4 * (v23 + v22)) >= 0x32u )
                          {
                            if ( (u16)mem<s32>(gc<u8>(0x802FD5F0) + 4 * (v23 + v22)) >= 0x64u )
                            {
                              if ( (u16)mem<s32>(gc<u8>(0x802FD5F0) + 4 * (v23 + v22)) >= 0xC8u )
                              {
                                if ( (u16)mem<s32>(gc<u8>(0x802FD5F0) + 4 * (v23 + v22)) < 0x12Cu )
                                  at<u16>(v2, 28) = 205;
                              }
                              else
                              {
                                at<u16>(v2, 28) = 204;
                              }
                            }
                            else
                            {
                              at<u16>(v2, 28) = 203;
                            }
                          }
                          else
                          {
                            at<u16>(v2, 28) = 206;
                          }
                        }
                        else
                        {
                          at<u16>(v2, 28) = 202;
                        }
                      }
                      else
                      {
                        at<u16>(v2, 28) = 201;
                      }
                    }
                    else
                    {
                      at<u16>(v2, 28) = 200;
                    }
                  }
                }
                else if ( v24 == 0x40000 )
                {
                  at<u16>(v2, 28) = 212;
                }
              }
              else if ( v24 == 0x10000 )
              {
                at<u16>(v2, 28) = 208;
              }
              else if ( (mem<s32>(gc<u8>(0x802FD5F0) + 4 * (v23 + v22)) & 0xF0000u) >= 0x10000 )
              {
                if ( v24 == 0x20000 )
                  at<u16>(v2, 28) = 210;
              }
              else if ( !v24 )
              {
                at<u16>(v2, 28) = 207;
              }
            }
            break;
          case 3:
            at<u16>(v2, 28) = 110;
            break;
          case 4:
            at<u16>(v2, 28) = 111;
            break;
        }
        disp_hosi_list(320, 80, P(v2));
      }
      disp_sprite(0, 0, 527, 0xFFFFFFFF, 17, -1, nullptr);
      disp_hakensaki(P(v2));
      disp_cursor(P(v2), 9);
      v36 = name2id("haken");
      print_mes2(104, 320, 32, 320, 364, v36, at<u16>(v2, 28), 5);
      at<u16>(v2, 32) += 4;
      if ( at<s16>(v2, 32) >= 556 )
        at<u16>(v2, 32) = 4;
      disp_sprite2(32, 319, P((gc<u8>(0x802FD240))), 0xFFFFFFFF, 18, 5);
      v37 = name2id("white");
      disp_panel2( 12, 319, 76, 436, at<u16>(v2, 32), 0, 300.0f, 20, 0x80000000, v37, 0.0f, 1.0f, 5);
      v38 = name2id("new4");
      return disp_panel2( 12, 319, 628, 436, 0, 0, 200.0f, 21, 0xFFFFFFFF, v38, 0.0f, 1.0f, 5);
    }
    else if ( v3 >= 1 )
    {
      v39 = (s8)v2[1];
      if ( v39 == 1 )
      {
        haken_ctrl_scroll(0, P(v2));
        if ( !check_fade() )
        {
          v40 = at<s16>(v2, 312);
          v41 = mem<s16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (290) + 2 * (7 * v40 + 1));
          if ( v41 < 10 )
          {
            if ( v41 < 8 )
            {
              if ( v41 < 6 )
              {
                if ( v41 < 4 )
                  at<u16>(v2, 28) = P(mem<u16>((gc<u8>(0x802FDFB0)) + 2 * (12 * v40 + 1)) + 375);
                else
                  at<u16>(v2, 28) = 374;
              }
              else
              {
                at<u16>(v2, 28) = 373;
              }
            }
            else
            {
              at<u16>(v2, 28) = 372;
            }
          }
          else
          {
            at<u16>(v2, 28) = 371;
          }
          make_arc_tbl(0, g_word21CE, P(mem<u32>((u32)((gc<u8>(0x802FDFB0))) + 4 * (6 * at<s16>(v2, 312) + 4))));
          make_arc_tbl(1, 99, nullptr);
          load_arc(0);
          ++v2[1];
        }
      }
      else if ( v39 >= 1 )
      {
        if ( v39 < 3 && !arc_sync(0) )
        {
          unit_matrix(P(v2 + 188));
          v42 = get_tan(910);
          set_win_camera( P(v2 + 188), (f32)(448.0f / (f32)(2.0f * (f32)v42)));
          v43 = name2id(P(mem<u32>((u32)((gc<u8>(0x802FDFB0))) + 4 * (6 * at<s16>(v2, 312) + 5))));
          at<u32>(v2, 236) = P(alloc_chr_info(v43));
          mem<u16>(at<u32>(v2, 236) + 8) = 0;
          mem<u16>(at<u32>(v2, 236) + 12) = 0;
          mem<u16>(at<u32>(v2, 236) + 14) = 1;
          set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v2) + 236)));
          set_fade_in2();
          at<u16>(v2, 262) = 0;
          *v2 = 3;
        }
      }
      else if ( v39 >= 0 )
      {
        at<u16>(v2, 316) = 24;
        haken_ctrl_cursor(P(v2 + 312), 1, 0);
        haken_ctrl_scroll(0, P(v2));
        at<u16>(v2, 16) = 308;
        at<u16>(v2, 18) = P(27 * (at<u16>(v2, 312) - at<u16>(v2, 314)) + 45);
        if ( (g_pad[0].trig & 0x200) != 0 )
        {
          Se_On(0, 2, 0);
          at<u16>(v2, 26) = 0;
        }
        else if ( (g_pad[0].trig & 0x100) != 0 )
        {
          if ( mem<u16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (290) + 2 * (7 * at<s16>(v2, 312))) )
          {
            Se_On(0, 1, 0);
            set_fade_out2();
            ++v2[1];
          }
          else
          {
            Se_On(0, 3, 0);
          }
        }
      }
      v44 = name2id("haken");
      print_mes2(104, 320, 32, 320, 364, v44, at<u16>(v2, 28), 5);
      at<u16>(v2, 32) += 4;
      if ( at<s16>(v2, 32) >= 556 )
        at<u16>(v2, 32) = 4;
      disp_sprite2(32, 319, P((gc<u8>(0x802FD240))), 0xFFFFFFFF, 18, 5);
      v45 = name2id("white");
      disp_panel2( 12, 319, 76, 436, at<u16>(v2, 32), 0, 300.0f, 20, 0x80000000, v45, 0.0f, 1.0f, 5);
      v46 = name2id("new4");
      disp_panel2( 12, 319, 628, 436, 0, 0, 200.0f, 21, 0xFFFFFFFF, v46, 0.0f, 1.0f, 5);
      disp_sprite(0, 0, 527, 0xFFFFFFFF, 17, -1, nullptr);
      v47 = 0;
      v48 = 60;
      do
      {
        v49 = name2id("haken");
        print_mes2(39, v48, 24, -1, -1, v49, v47++ + 46, 5);
        v48 += 27;
      }
      while ( v47 < 4 );
      disp_sprite(32, 9, 477, 0xFFFFFFFF, 18, 5, nullptr);
      disp_member(P(v2));
      disp_cursor(P(v2), 12);
      return disp_sprite2(37, 87, P((u8*)mem<u32>(gc<u8>(0x802FD41C))), 0xFFFFu, 18, 4);
    }
    else if ( v3 >= 0 )
    {
      if ( (g_pad[0].repeat & 8) != 0 )
      {
        Se_On(0, 0, 0);
        v6 = at<u16>(v2, 20) - 1;
        at<u16>(v2, 20) = P(v6);
        if ( v6 < 0 )
          at<u16>(v2, 20) = 3;
      }
      else if ( (g_pad[0].repeat & 4) != 0 )
      {
        Se_On(0, 0, 0);
        v7 = at<u16>(v2, 20) + 1;
        at<u16>(v2, 20) = P(v7);
        if ( v7 > 3 )
          at<u16>(v2, 20) = 0;
      }
      at<u16>(v2, 16) = 39;
      at<u16>(v2, 18) = P(27 * at<u16>(v2, 20) + 60);
      at<u16>(v2, 28) = P(at<u16>(v2, 20) + 114);
      if ( (g_pad[0].trig & 0x100) != 0 )
      {
        v8 = at<s16>(v2, 20);
        if ( (u16)v8 )
        {
          if ( v8 == 1 )
          {
            at<u16>(v2, 26) = 2;
          }
          else if ( v8 == 2 )
          {
            at<u16>(v2, 22) = 0;
            at<u16>(v2, 26) = 4;
          }
          else
          {
            *v2 = 100;
          }
        }
        else
        {
          at<u16>(v2, 26) = 1;
        }
        Se_On(0, 1, 0);
        v2[1] = 0;
      }
      else if ( (g_pad[0].trig & 0x200) != 0 )
      {
        Se_On(0, 2, 0);
        *v2 = 100;
      }
      disp_sprite(0, 0, 527, 0xFFFFFFFF, 17, -1, nullptr);
      disp_cursor(P(v2), 9);
      v9 = name2id("haken");
      print_mes2(104, 320, 32, 320, 364, v9, at<u16>(v2, 28), 5);
      at<u16>(v2, 32) += 4;
      if ( at<s16>(v2, 32) >= 556 )
        at<u16>(v2, 32) = 4;
      disp_sprite2(32, 319, P((gc<u8>(0x802FD240))), 0xFFFFFFFF, 18, 5);
      v10 = name2id("white");
      disp_panel2( 12, 319, 76, 436, at<u16>(v2, 32), 0, 300.0f, 20, 0x80000000, v10, 0.0f, 1.0f, 5);
      v11 = name2id("new4");
      disp_panel2( 12, 319, 628, 436, 0, 0, 200.0f, 21, 0xFFFFFFFF, v11, 0.0f, 1.0f, 5);
      v12 = 0;
      v13 = 60;
      do
      {
        v14 = name2id("haken");
        print_mes2(39, v13, 24, -1, -1, v14, v12++ + 46, 5);
        v13 += 27;
      }
      while ( v12 < 4 );
      disp_sprite(32, 9, 477, 0xFFFFFFFF, 18, 5, nullptr);
      { disp_koumoku_r(P(v2)); return; }
    }
    return;
  }
  v50 = mem<s16>(gc<u8>(0x804A24E8) + 2 * (7 * at<s16>(v2, 312)));
  switch ( v50 )
  {
    case 1:
      at<u16>(v2, 28) = 104;
      break;
    case 3:
      at<u16>(v2, 28) = 105;
      break;
    case 2:
      at<u16>(v2, 28) = 103;
      break;
    default:
      at<u16>(v2, 28) = 119;
      break;
  }
  if ( (g_pad[0].trig & 0x200) != 0 )
  {
    v51 = at<s16>(v2, 312);
    if ( mem<s16>(gc<u8>(0x804A24E8) + 2 * (7 * v51)) && ((s8)v2[249] != v51 ? ((s8)v2[251] != v51 ? (v52 = (s8)v2[253] == v51) : (v52 = 1)) : (v52 = 1), v52) )
    {
      Se_On(0, 2, 0);
      v53 = P(v2);
      v54 = 0;
      v55 = 3;
      while ( (s8)v53[249] != at<s16>(v2, 312) )
      {
        v53 += 2;
        ++v54;
        if ( !--v55 )
          goto LABEL_257;
      }
      v56 = P(&v2[2 * v54]);
      v56[249] = -1;
      v58 = v54 >= 3;
      v57 = 3 - v54;
      if ( !v58 )
      {
        v59 = v57 >> 3;
        if ( !(v57 >> 3) )
          goto LABEL_180;
        do
        {
          v56[249] = v56[251];
          v56[251] = v56[253];
          v56[253] = v56[255];
          v56[255] = v56[257];
          v56[257] = v56[259];
          v56[259] = v56[261];
          v56[261] = v56[263];
          v56[263] = v56[265];
          v56 += 16;
          --v59;
        }
        while ( v59 );
        v57 &= 7u;
        if ( v57 )
        {
LABEL_180:
          v60 = v57;
          do
          {
            v56[249] = v56[251];
            v56 += 2;
            --v60;
          }
          while ( v60 );
        }
      }
    }
    else
    {
      Se_On(0, 2, 0);
      at<u16>(v2, 26) = 1;
      v2[254] = -1;
      v2[252] = -1;
      v2[250] = -1;
      v2[248] = -1;
      v2[255] = -1;
      v2[253] = -1;
      v2[251] = -1;
      v2[249] = -1;
    }
    goto LABEL_257;
  }
  if ( (g_pad[0].trig & 0x100) == 0 )
  {
    if ( at<u16>(v2, 312) != 23 || (g_pad[0].repeat & 4) == 0 )
      goto LABEL_257;
    v87 = 0;
    v88 = 0;
    v89 = 24;
    do
    {
      if ( (s8)v2[249] == v88 )
        v90 = 1;
      else
        v90 = (s8)v2[251] == v88 || (s8)v2[253] == v88;
      if ( v90 )
        ++v87;
      ++v88;
      --v89;
    }
    while ( v89 );
    if ( v87 )
      goto LABEL_255;
    goto LABEL_256;
  }
  v61 = 0;
  v62 = 0;
  v63 = 24;
  do
  {
    if ( (s8)v2[249] == v62 )
      v64 = 1;
    else
      v64 = (s8)v2[251] == v62 || (s8)v2[253] == v62;
    if ( v64 )
      ++v61;
    ++v62;
    --v63;
  }
  while ( v63 );
  v65 = P(&g_frameCount);
  v66 = 0;
  v67 = 0;
  v68 = 4;
  do
  {
    v69 = mem<s16>(reinterpret_cast<u8*>(v65) + 1160);
    if ( v69 == 1 || v69 == 3 )
      ++v66;
    v70 = mem<s16>(reinterpret_cast<u8*>(v65) + 1174);
    v71 = P((char*)v65 + 14);
    if ( v70 == 1 || v70 == 3 )
      ++v66;
    v72 = mem<s16>(reinterpret_cast<u8*>(v71) + 1174);
    v73 = P(v71 + 14);
    if ( v72 == 1 || v72 == 3 )
      ++v66;
    v74 = mem<s16>(reinterpret_cast<u8*>(v73) + 1174);
    v75 = P(v73 + 14);
    if ( v74 == 1 || v74 == 3 )
      ++v66;
    v76 = mem<s16>(reinterpret_cast<u8*>(v75) + 1174);
    v77 = P(v75 + 14);
    if ( v76 == 1 || v76 == 3 )
      ++v66;
    v78 = mem<s16>(reinterpret_cast<u8*>(v77) + 1174);
    v79 = P(v77 + 14);
    if ( v78 == 1 || v78 == 3 )
      ++v66;
    v65 = P((s32*)(v79 + 14));
    v67 += 5;
    --v68;
  }
  while ( v68 );
  if ( v66 > 3 )
    v66 = 3;
  v80 = at<s16>(v2, 312);
  v81 = mem<s16>(gc<u8>(0x804A24E8) + 2 * (7 * v80));
  if ( v81 == 2 )
    goto LABEL_256;
  if ( (u16)v81 )
  {
    if ( (s8)v2[249] == v80 )
      v82 = 1;
    else
      v82 = (s8)v2[251] == v80 || (s8)v2[253] == v80;
    if ( v82 || v66 == v61 )
      goto LABEL_255;
    if ( v81 == 1 || v81 == 3 )
    {
      Se_On(0, 1, 0);
      v83 = at<s16>(v2, 312);
      if ( (s8)v2[249] != v83 && (s8)v2[251] != v83 && (s8)v2[253] != v83 )
      {
        v84 = P(v2);
        v85 = 0;
        v86 = 3;
        while ( (v84[249] & 0x80u) == 0 )
        {
          v84 += 2;
          ++v85;
          if ( !--v86 )
            goto LABEL_238;
        }
        v2[2 * v85 + 249] = v83;
      }
LABEL_238:
      if ( v66 != v61 + 1 )
        goto LABEL_257;
      goto LABEL_255;
    }
LABEL_256:
    Se_On(0, 3, 0);
    goto LABEL_257;
  }
  if ( !v61 )
    goto LABEL_256;
LABEL_255:
  Se_On(0, 1, 0);
  *v2 = 9;
LABEL_257:
  at<u16>(v2, 316) = 24;
  haken_ctrl_cursor(P(v2 + 312), 1, 0);
  haken_ctrl_scroll(0, P(v2));
  at<u16>(v2, 16) = 308;
  at<u16>(v2, 18) = P(27 * (at<u16>(v2, 312) - at<u16>(v2, 314)) + 45);
  disp_member(P(v2));
  v91 = name2id("haken");
  print_mes2(104, 320, 32, 320, 364, v91, at<u16>(v2, 28), 5);
  at<u16>(v2, 32) += 4;
  if ( at<s16>(v2, 32) >= 556 )
    at<u16>(v2, 32) = 4;
  disp_sprite2(32, 319, P((gc<u8>(0x802FD240))), 0xFFFFFFFF, 18, 5);
  v92 = name2id("white");
  disp_panel2( 12, 319, 76, 436, at<u16>(v2, 32), 0, 300.0f, 20, 0x80000000, v92, 0.0f, 1.0f, 5);
  v93 = name2id("new4");
  disp_panel2( 12, 319, 628, 436, 0, 0, 200.0f, 21, 0xFFFFFFFF, v93, 0.0f, 1.0f, 5);
  disp_sprite(0, 0, 527, 0xFFFFFFFF, 17, -1, nullptr);
  disp_cursor(P(v2), 12);
  { disp_para_win(at<u16>(v2, 312), 39, 76); return; }
}

// 80092B8C haken_ctrl_scroll__FsP10HAKEN_WORK
s32 haken_ctrl_scroll(s16 a1_in, u8* a2) {
    s32 a1 = a1_in;  // the register is reused as a word
    s32 v2 = 0;
    s16 v3 = 0;
    s16 v4 = 0;
    s32 v5 = 0;
    s16 v6 = 0;
    s16 v7 = 0;
    s32 result = 0;
    f64 v9 = 0;
    f64 v10 = 0;

  if ( a1 )
  {
    if ( a1 == 1 )
    {
      v10 = at<s16>(a2, 314) ^ 0x80000000;
      disp_panel( 611, (s32)(f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)), 0.25f, (f32)ppc_fmadds(11.75f, (f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)), 53.0f)), 618, (s32)(f32)(94.0f + (f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)), 0.25f, (f32)ppc_fmadds(11.75f, (f32)((f64)(s32)(((u32)(s64)(v10)) ^ 0x80000000)), 53.0f))), 0xC1C1C1FF, 18, 3);
      v5 = 0;
      v6 = 147;
      v7 = 53;
      do
      {
        disp_panel(611, v7, 618, v6, 0xC94A00FF, 18, 4);
        ++v5;
        v7 += 96;
        v6 += 96;
      }
      while ( v5 < 2 );
    }
  }
  else
  {
    v9 = at<s16>(a2, 314) ^ 0x80000000;
    disp_panel( 607, (s32)(f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)), 0.25f, (f32)ppc_fmadds(7.75f, (f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)), 53.0f)), 614, (s32)(f32)(62.0f + (f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)), 0.25f, (f32)ppc_fmadds(7.75f, (f32)((f64)(s32)(((u32)(s64)(v9)) ^ 0x80000000)), 53.0f))), 0xC1C1C1FF, 18, 3);
    v2 = 0;
    v3 = 115;
    v4 = 53;
    do
    {
      disp_panel(607, v4, 614, v3, 0xC94A00FF, 18, 4);
      ++v2;
      v4 += 64;
      v3 += 64;
    }
    while ( v2 < 3 );
  }
  result = set_loword(result, a1);
  return result;
}

// 80092D68 haken_ctrl_cursor__FP8H_CURSORii
s32 haken_ctrl_cursor(u8* a1, s32 a2, s32 a3) {
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;

  v3 = mem<s16>(a1);
  if ( (g_pad[0].repeat & 8) != 0 )
  {
    mem<u16>(a1) = v3 - 1;
  }
  else if ( (g_pad[0].repeat & 4) != 0 )
  {
    mem<u16>(a1) = v3 + 1;
  }
  a1[8] = 0;
  a1[9] = 0;
  if ( (&G<s16>(0x8047858C))[0] && !at<u16>(a1, 10) )
  {
    if ( (u16)(g_pad[0].cstickAngle + 0x2000) >> 14 == 2 )
    {
      a1[9] = 1;
      a1[8] = 0;
    }
    else if ( !((u16)(g_pad[0].cstickAngle + 0x2000) >> 14) )
    {
      a1[8] = 1;
      a1[9] = 0;
    }
    at<u16>(a1, 10) = 10;
  }
  if ( at<u16>(a1, 10) )
    --at<u16>(a1, 10);
  if ( a2 )
  {
    if ( (g_pad[0].repeat & 1) != 0 || a1[8] )
    {
      if ( mem<u16>(a1) )
      {
        mem<u16>(a1) -= at<u16>(a1, 6);
        if ( mem<s16>(a1) < 0 )
          mem<u16>(a1) = 0;
        at<u16>(a1, 2) -= at<u16>(a1, 6);
        if ( at<s16>(a1, 2) < 0 )
          at<u16>(a1, 2) = 0;
      }
    }
    else if ( (g_pad[0].repeat & 2) != 0 || a1[9] )
    {
      v4 = mem<s16>(a1);
      if ( v4 < at<s16>(a1, 4) - 1 )
      {
        mem<u16>(a1) = v4 + at<u16>(a1, 6);
        v5 = at<s16>(a1, 4);
        if ( mem<s16>(a1) >= v5 )
          mem<u16>(a1) = v5 - 1;
        at<u16>(a1, 2) += at<u16>(a1, 6);
        v6 = at<s16>(a1, 4) - at<s16>(a1, 6);
        if ( at<s16>(a1, 2) > v6 )
          at<u16>(a1, 2) = P(v6);
        if ( at<s16>(a1, 2) < 0 )
          at<u16>(a1, 2) = 0;
      }
    }
  }
  if ( a3 )
  {
    if ( mem<s16>(a1) < 0 )
      mem<u16>(a1) = at<u16>(a1, 4) - 1;
    if ( mem<s16>(a1) >= at<s16>(a1, 4) )
      mem<u16>(a1) = 0;
  }
  else
  {
    if ( mem<s16>(a1) < 0 )
      mem<u16>(a1) = 0;
    v7 = at<s16>(a1, 4);
    if ( mem<s16>(a1) >= v7 )
      mem<u16>(a1) = v7 - 1;
  }
  if ( at<s16>(a1, 4) > at<s16>(a1, 6) )
  {
    v8 = mem<s16>(a1);
    if ( v8 < at<s16>(a1, 2) )
      at<u16>(a1, 2) = P(v8);
    v9 = mem<s16>(a1);
    v10 = at<s16>(a1, 6);
    if ( v9 - at<s16>(a1, 2) >= v10 )
      at<u16>(a1, 2) = P(v9 - v10 + 1);
    v11 = at<s16>(a1, 6);
    v12 = at<s16>(a1, 4);
    if ( at<s16>(a1, 2) + v11 > v12 )
      at<u16>(a1, 2) = P(v12 - v11);
  }
  if ( at<s16>(a1, 4) <= at<s16>(a1, 6) )
    at<u16>(a1, 2) = 0;
  if ( v3 != mem<s16>(a1) )
    { Se_On(0, 0, 0); return 0; }
  return (s32)a1;
}

// 8009303C haken__FP7task_st
void haken(task_st* t) {
    char* v2 = nullptr;
    s8 v3 = 0;
    char v4 = 0;
    char v5 = 0;
    s16 v6 = 0;
    s16 v7 = 0;
    s32 v8 = 0;
    u32* v9 = nullptr;
    s16 v10 = 0;
    s32 v11 = 0;
    u16* v12 = nullptr;
    u16* v13 = nullptr;
    u16* v14 = nullptr;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    u32* v18 = nullptr;
    s32 v19 = 0;
    s32* v20 = nullptr;
    s16 v21 = 0;
    s16 v22 = 0;
    s32* v23 = nullptr;
    u32 v24 = 0;
    char* str__FPce = nullptr;
    s32 v26 = 0;
    s32 v27 = 0;
    s16 v28 = 0;
    char* v29 = nullptr;
    s32 v30 = 0;
    s32 v31 = 0;
    s16 v32 = 0;
    char* v33 = nullptr;
    s16 v34 = 0;
    s16 v35 = 0;
    s32 v36 = 0;
    s16 v37 = 0;
    u16* v38 = nullptr;
    s32* v39 = nullptr;
    s32* v40 = nullptr;
    s16* v41 = nullptr;
    s32 v42 = 0;
    s32 v43 = 0;
    s32 v44 = 0;
    s32 v45 = 0;
    s16 v46 = 0;
    s32* v47 = nullptr;
    s32* v48 = nullptr;
    s16 v49 = 0;
    s32 v50 = 0;
    s16 v51 = 0;
    u64 v52 = 0;
    char* v53 = nullptr;
    char* v54 = nullptr;
    s16 v55 = 0;
    s16 v56 = 0;
    s32 v57 = 0;
    s32* v58 = nullptr;
    u16* v59 = nullptr;
    u16* v60 = nullptr;
    s32 v61 = 0;
    s16 v62 = 0;
    s32 v63 = 0;
    s16 v64 = 0;
    s16 v65 = 0;
    s16 v66 = 0;
    s16 v67 = 0;
    s32 v68 = 0;
    s32 v69 = 0;
    char* v70 = nullptr;
    s32 v71 = 0;
    char* v72 = nullptr;
    s32 v73 = 0;
    char* v74 = nullptr;
    s32 v75 = 0;
    char* v76 = nullptr;
    s32 v77 = 0;
    char* v78 = nullptr;
    s32 v79 = 0;
    char* v80 = nullptr;
    s32 v81 = 0;
    char* v82 = nullptr;
    s32* v83 = nullptr;
    s32 v84 = 0;
    s16* v85 = nullptr;
    s16 v86 = 0;
    s16 v87 = 0;
    s32 v88 = 0;
    s32 v89 = 0;
    s32 v90 = 0;
    s32 v91 = 0;
    s32 v92 = 0;
    s32 v93 = 0;
    s32 v94 = 0;
    s32 v95 = 0;
    s32 v96 = 0;
    s32 v97 = 0;
    s16 v98 = 0;
    u32* v99 = nullptr;
    s32 v100 = 0;
    s32 v101 = 0;
    f64 v102 = 0;
    u64 v103 = 0;
    u32* v104 = nullptr;
    s32 v105 = 0;
    s16 v106 = 0;
    s16 v107 = 0;
    s32 v108 = 0;
    u64 v109 = 0;
    u64 v110 = 0;
    u64 v111 = 0;
    s32 v112 = 0;
    s16 v113 = 0;
    s16 v114 = 0;
    s32 v115 = 0;
    u64 v116 = 0;
    u64 v117 = 0;
    u64 v118 = 0;
    char* v119 = nullptr;
    s16 v120 = 0;
    s32 j = 0;
    char v122 = 0;
    s16 v123 = 0;
    f64 v124 = 0;
    char* v125 = nullptr;
    char* v126 = nullptr;
    s32 i = 0;
    char v128 = 0;
    u64 v129 = 0;
    s16 v130 = 0;
    s16 v131 = 0;
    s16 v132 = 0;
    char* v133 = nullptr;
    char* v134 = nullptr;
    s32 v135 = 0;
    char v136 = 0;
    s32 v137 = 0;
    u64 v138 = 0;
    u64 v139 = 0;
    u64 v140 = 0;
    u64 v141 = 0;
    u64 v142 = 0;
    u64 v143 = 0;
    s32 v144 = 0;
    char v145 = 0;
    char v146 = 0;
    char v147 = 0;
    s16 v148 = 0;
    u64 v149 = 0;
    u64 v150 = 0;
    u64 v151 = 0;
    u64 v152 = 0;
    u64 v153 = 0;
    u64 v154 = 0;
    u32* v155 = nullptr;
    u32* v156 = nullptr;
    u32* v157 = nullptr;
    u32* v158 = nullptr;
    u32* v159 = nullptr;
    u32* v160 = nullptr;
    s32 v161 = 0;
    s16 v162 = 0;
    u64 v163 = 0;
    u64 v164 = 0;
    u64 v165 = 0;
    u64 v166 = 0;
    s32 v167 = 0;
    s16 v168 = 0;
    u64 v169 = 0;
    u64 v170 = 0;
    u64 v171 = 0;
    s32 v172 = 0;
    s16 v173 = 0;
    u64 v174 = 0;
    char* v176 = nullptr;
    char* v177 = nullptr;
    char* v178 = nullptr;
    char* v179 = nullptr;
    char* v180 = nullptr;
    char* v181 = nullptr;
    f64 v182 = 0;
    f64 v183 = 0;
    f64 v184 = 0;

  v2 = P(&t->at<u8>(24));
  g_plMode = 2;
  g_plStep = 0;
  v3 = t->at<u8>(24);
  if ( v3 == 12 )
  {
    g_dispMode = 3;
    disp_haken_check(P((u8*)v2));
    disp_sprite(0, 0, 527, 0xFFFFFFFF, 17, -1, nullptr);
    v138 = name2id("haken");
    print_mes2(104, 320, 32, 320, 364, v138, mem<u16>(reinterpret_cast<u8*>(v2) + 28), 5);
    mem<u16>(reinterpret_cast<u8*>(v2) + 32) += 4;
    if ( mem<s16>(reinterpret_cast<u8*>(v2) + 32) >= 556 )
      mem<u16>(reinterpret_cast<u8*>(v2) + 32) = 4;
    disp_sprite2(32, 319, P((gc<u8>(0x802FD240))), 0xFFFFFFFF, 18, 5);
    v139 = name2id("white");
    disp_panel2( 12, 319, 76, 436, mem<u16>(reinterpret_cast<u8*>(v2) + 32), 0, 300.0f, 20, 0x80000000, v139, 0.0f, 1.0f, 5);
    v140 = name2id("new4");
    disp_panel2( 12, 319, 628, 436, 0, 0, 200.0f, 21, 0xFFFFFFFF, v140, 0.0f, 1.0f, 5);
    if ( (g_pad[0].trig & 0x100) != 0 )
    {
      Se_On(0, 1, 0);
      t->child_done = 0;
      v141 = name2id("haken");
      make_kaiwawin(v141, 106, P(t));
      ++*v2;
    }
    goto LABEL_328;
  }
  if ( v3 >= 12 )
  {
    if ( v3 == 20 )
    {
      g_dispMode = 3;
      disp_haken_debug(P((u8*)v2));
      if ( (g_pad[0].trig & 0x100) != 0 )
      {
        mem<u16>(reinterpret_cast<u8*>(v2) + 26) = 0;
        mem<u16>(reinterpret_cast<u8*>(v2) + 30) = 0;
        if ( v2[249] >= 0 )
        {
          v158 = P(mem<u32>(reinterpret_cast<u8*>(v2) + 236));
          mem<u32>(v158 + (1)) = 0;
          mem<u32>(v158) = 0;
          --g_word21CE;
        }
        if ( v2[251] >= 0 )
        {
          v159 = P(mem<u32>(reinterpret_cast<u8*>(v2) + 240));
          mem<u32>(v159 + (1)) = 0;
          mem<u32>(v159) = 0;
          --g_word21CE;
        }
        if ( v2[253] >= 0 )
        {
          v160 = P(mem<u32>(reinterpret_cast<u8*>(v2) + 244));
          mem<u32>(v160 + (1)) = 0;
          mem<u32>(v160) = 0;
          --g_word21CE;
        }
        v2[254] = -1;
        v2[252] = -1;
        v2[250] = -1;
        v2[248] = -1;
        v2[255] = -1;
        v2[253] = -1;
        v2[251] = -1;
        v2[249] = -1;
        *v2 = 2;
      }
      else if ( (g_pad[0].trig & 0x200) != 0 || (g_pad[0].trig & 1) != 0 )
      {
        --*v2;
      }
      goto LABEL_309;
    }
    if ( v3 >= 20 )
    {
      if ( v3 != 101 )
      {
        if ( v3 >= 101 )
        {
          if ( v3 < 103 )
          {
            g_dispMode = 3;
            disp_sprite(0, 0, 527, 0xFFFFFFFF, 17, -1, nullptr);
            v172 = 0;
            v173 = 60;
            do
            {
              v174 = name2id("haken");
              print_mes2(39, v173, 24, -1, -1, v174, v172++ + 46, 5);
              v173 += 27;
            }
            while ( v172 < 4 );
            disp_sprite(32, 9, 477, 0xFFFFFFFF, 18, 5, nullptr);
            disp_koumoku_r(P((u8*)v2));
            if ( !check_fade() )
            {
              Stream_Start(10);
              g_plStep = 0;
              g_plMode = 0;
              set_fade_in();
              mem<u32>(t->at<u32>(12) + 16) = 1;
              return kill_task(P(t));
            }
          }
        }
        else if ( v3 >= 100 )
        {
          g_dispMode = 3;
          disp_sprite(0, 0, 527, 0xFFFFFFFF, 17, -1, nullptr);
          v161 = 0;
          v162 = 60;
          do
          {
            v163 = name2id("haken");
            print_mes2(39, v162, 24, -1, -1, v163, v161++ + 46, 5);
            v162 += 27;
          }
          while ( v161 < 4 );
          disp_sprite(32, 9, 477, 0xFFFFFFFF, 18, 5, nullptr);
          disp_koumoku_r(P((u8*)v2));
          mem<u16>(reinterpret_cast<u8*>(v2) + 32) += 4;
          if ( mem<s16>(reinterpret_cast<u8*>(v2) + 32) >= 556 )
            mem<u16>(reinterpret_cast<u8*>(v2) + 32) = 4;
          disp_sprite2(32, 319, P((gc<u8>(0x802FD240))), 0xFFFFFFFF, 18, 5);
          v164 = name2id("white");
          disp_panel2( 12, 319, 76, 436, mem<u16>(reinterpret_cast<u8*>(v2) + 32), 0, 300.0f, 20, 0x80000000, v164, 0.0f, 1.0f, 5);
          v165 = name2id("new4");
          disp_panel2( 12, 319, 628, 436, 0, 0, 200.0f, 21, 0xFFFFFFFF, v165, 0.0f, 1.0f, 5);
          t->child_done = 0;
          v166 = name2id("haken");
          make_kaiwawin(v166, 107, P(t));
          ++*v2;
        }
        goto LABEL_328;
      }
      g_dispMode = 3;
      disp_sprite(0, 0, 527, 0xFFFFFFFF, 17, -1, nullptr);
      v167 = 0;
      v168 = 60;
      do
      {
        v169 = name2id("haken");
        print_mes2(39, v168, 24, -1, -1, v169, v167++ + 46, 5);
        v168 += 27;
      }
      while ( v167 < 4 );
      disp_sprite(32, 9, 477, 0xFFFFFFFF, 18, 5, nullptr);
      disp_koumoku_r(P((u8*)v2));
      mem<u16>(reinterpret_cast<u8*>(v2) + 32) += 4;
      if ( mem<s16>(reinterpret_cast<u8*>(v2) + 32) >= 556 )
        mem<u16>(reinterpret_cast<u8*>(v2) + 32) = 4;
      disp_sprite2(32, 319, P((gc<u8>(0x802FD240))), 0xFFFFFFFF, 18, 5);
      v170 = name2id("white");
      disp_panel2( 12, 319, 76, 436, mem<u16>(reinterpret_cast<u8*>(v2) + 32), 0, 300.0f, 20, 0x80000000, v170, 0.0f, 1.0f, 5);
      v171 = name2id("new4");
      disp_panel2( 12, 319, 628, 436, 0, 0, 200.0f, 21, 0xFFFFFFFF, v171, 0.0f, 1.0f, 5);
      if ( t->child_done == 1 )
      {
        Stream_FadeOut_Stereo(2500);
        set_fade_out();
        ++*v2;
      }
      v144 = t->child_done;
      if ( v144 == 3 )
      {
        *v2 = 2;
        goto LABEL_328;
      }
      if ( v144 < 100 )
        goto LABEL_328;
    }
    else
    {
      if ( v3 == 16 )
      {
        g_dispMode = 3;
        disp_sprite(0, 0, 527, 0xFFFFFFFF, 17, -1, nullptr);
        if ( !check_fade() )
        {
          if ( v2[249] >= 0 )
          {
            v155 = P(mem<u32>(reinterpret_cast<u8*>(v2) + 236));
            mem<u32>(v155 + (1)) = 0;
            mem<u32>(v155) = 0;
            --g_word21CE;
          }
          if ( v2[251] >= 0 )
          {
            v156 = P(mem<u32>(reinterpret_cast<u8*>(v2) + 240));
            mem<u32>(v156 + (1)) = 0;
            mem<u32>(v156) = 0;
            --g_word21CE;
          }
          if ( v2[253] >= 0 )
          {
            v157 = P(mem<u32>(reinterpret_cast<u8*>(v2) + 244));
            mem<u32>(v157 + (1)) = 0;
            mem<u32>(v157) = 0;
            --g_word21CE;
          }
          set_fade_in2();
          v2[254] = -1;
          v2[252] = -1;
          v2[250] = -1;
          v2[248] = -1;
          v2[255] = -1;
          v2[253] = -1;
          v2[251] = -1;
          v2[249] = -1;
          *v2 = 2;
        }
        goto LABEL_328;
      }
      if ( v3 >= 16 )
      {
        if ( v3 < 19 )
          goto LABEL_328;
        g_dispMode = 3;
        disp_haken_debug(P((u8*)v2));
        if ( (g_pad[0].trig & 0x100) != 0 || (g_pad[0].trig & 2) != 0 )
          ++*v2;
        goto LABEL_309;
      }
      if ( v3 == 14 )
      {
        g_dispMode = 3;
        disp_haken_check(P((u8*)v2));
        mem<u16>(reinterpret_cast<u8*>(v2) + 32) += 4;
        if ( mem<s16>(reinterpret_cast<u8*>(v2) + 32) >= 556 )
          mem<u16>(reinterpret_cast<u8*>(v2) + 32) = 4;
        disp_sprite2(32, 319, P((gc<u8>(0x802FD240))), 0xFFFFFFFF, 18, 5);
        v150 = name2id("white");
        disp_panel2( 12, 319, 76, 436, mem<u16>(reinterpret_cast<u8*>(v2) + 32), 0, 300.0f, 20, 0x80000000, v150, 0.0f, 1.0f, 5);
        v151 = name2id("new4");
        disp_panel2( 12, 319, 628, 436, 0, 0, 200.0f, 21, 0xFFFFFFFF, v151, 0.0f, 1.0f, 5);
        disp_sprite(0, 0, 527, 0xFFFFFFFF, 17, -1, nullptr);
        set_string_dic(0, 8, mem<s16>(reinterpret_cast<u8*>(v2) + 30) + 1);
        t->child_done = 0;
        v152 = name2id("haken");
        make_kaiwawin(v152, 118, P(t));
        ++*v2;
        goto LABEL_328;
      }
      if ( v3 >= 14 )
      {
        g_dispMode = 3;
        disp_haken_check(P((u8*)v2));
        disp_sprite(0, 0, 527, 0xFFFFFFFF, 17, -1, nullptr);
        mem<u16>(reinterpret_cast<u8*>(v2) + 32) += 4;
        if ( mem<s16>(reinterpret_cast<u8*>(v2) + 32) >= 556 )
          mem<u16>(reinterpret_cast<u8*>(v2) + 32) = 4;
        disp_sprite2(32, 319, P((gc<u8>(0x802FD240))), 0xFFFFFFFF, 18, 5);
        v153 = name2id("white");
        disp_panel2( 12, 319, 76, 436, mem<u16>(reinterpret_cast<u8*>(v2) + 32), 0, 300.0f, 20, 0x80000000, v153, 0.0f, 1.0f, 5);
        v154 = name2id("new4");
        disp_panel2( 12, 319, 628, 436, 0, 0, 200.0f, 21, 0xFFFFFFFF, v154, 0.0f, 1.0f, 5);
        if ( t->child_done )
        {
          mem<u16>(reinterpret_cast<u8*>(v2) + 26) = 1;
          mem<u16>(reinterpret_cast<u8*>(v2) + 30) = 0;
          set_fade_out2();
          ++*v2;
        }
        goto LABEL_328;
      }
      g_dispMode = 3;
      disp_haken_check(P((u8*)v2));
      disp_sprite(0, 0, 527, 0xFFFFFFFF, 17, -1, nullptr);
      mem<u16>(reinterpret_cast<u8*>(v2) + 32) += 4;
      if ( mem<s16>(reinterpret_cast<u8*>(v2) + 32) >= 556 )
        mem<u16>(reinterpret_cast<u8*>(v2) + 32) = 4;
      disp_sprite2(32, 319, P((gc<u8>(0x802FD240))), 0xFFFFFFFF, 18, 5);
      v142 = name2id("white");
      disp_panel2( 12, 319, 76, 436, mem<u16>(reinterpret_cast<u8*>(v2) + 32), 0, 300.0f, 20, 0x80000000, v142, 0.0f, 1.0f, 5);
      v143 = name2id("new4");
      disp_panel2( 12, 319, 628, 436, 0, 0, 200.0f, 21, 0xFFFFFFFF, v143, 0.0f, 1.0f, 5);
      v144 = t->child_done;
      if ( v144 == 1 || v144 == 2 )
      {
        if ( ++G<s16>(0x804A2C7A) == 50 )
          check_target_data(17);
        v145 = v2[249];
        if ( v145 >= 0 )
          mem<u16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (290) + 2 * (7 * v145)) = 2;
        v146 = v2[251];
        if ( v146 >= 0 )
          mem<u16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (290) + 2 * (7 * v146)) = 2;
        v147 = v2[253];
        if ( v147 >= 0 )
          mem<u16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (290) + 2 * (7 * v147)) = 2;
        *((u8*)&(&g_frameCount)[268] + mem<s16>(reinterpret_cast<u8*>(v2) + 30)) = 3;
        haken_data_set(P((u8*)v2));
        metto_lv_set(P((u8*)v2));
        if ( (g_pad[1].held & 0x10) != 0 )
          *v2 = 19;
        else
          ++*v2;
        goto LABEL_328;
      }
      if ( v144 == 3 )
      {
        set_fade_out2();
        *v2 = 16;
        goto LABEL_328;
      }
      if ( v144 < 100 )
        goto LABEL_328;
    }
    t->child_done = 0;
    v148 = v144 - 100;
    v149 = name2id("haken");
    make_kaiwawin(v149, v148, P(t));
    goto LABEL_328;
  }
  if ( v3 == 5 )
  {
    g_dispMode = 3;
    v98 = t->at<u16>(286) - 32;
    mem<u16>(reinterpret_cast<u8*>(v2) + 262) = P(v98);
    if ( v98 <= 0 )
    {
      v99 = P(mem<u32>(reinterpret_cast<u8*>(v2) + 236));
      mem<u32>(v99 + (1)) = 0;
      mem<u32>(v99) = 0;
      v100 = mem<s16>(reinterpret_cast<u8*>(v2) + 312);
      v101 = mem<s16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (290) + 2 * (7 * v100 + 1));
      if ( v101 < 10 )
      {
        if ( v101 < 8 )
        {
          if ( v101 < 6 )
          {
            if ( v101 < 4 )
              mem<u16>(reinterpret_cast<u8*>(v2) + 28) = P(mem<u16>((gc<u8>(0x802FDFB0)) + 2 * (12 * v100 + 1)) + 375);
            else
              mem<u16>(reinterpret_cast<u8*>(v2) + 28) = 374;
          }
          else
          {
            mem<u16>(reinterpret_cast<u8*>(v2) + 28) = 373;
          }
        }
        else
        {
          mem<u16>(reinterpret_cast<u8*>(v2) + 28) = 372;
        }
      }
      else
      {
        mem<u16>(reinterpret_cast<u8*>(v2) + 28) = 371;
      }
      mem<u16>(reinterpret_cast<u8*>(v2) + 262) = 0;
      make_arc_tbl(0, g_word21CE, P(mem<u32>((u32)((gc<u8>(0x802FDFB0))) + 4 * (6 * mem<s16>(reinterpret_cast<u8*>(v2) + 312) + 4))));
      make_arc_tbl(1, 99, nullptr);
      load_arc(0);
      ++*v2;
    }
    goto LABEL_309;
  }
  if ( v3 < 5 )
  {
    if ( v3 == 2 )
    {
      g_dispMode = 3;
      if ( (g_pad[1].trig & 0x20) != 0 )
      {
        ++t->at<u8>(26);
        t->at<u16>(48) = 0;
      }
      if ( (g_pad[1].trig & 0x40) != 0 )
      {
        --t->at<u8>(26);
        t->at<u16>(48) = 0;
      }
      v4 = t->at<u8>(26);
      if ( v4 >= 0 )
      {
        if ( v4 > 3 )
          v2[2] = 0;
      }
      else
      {
        v2[2] = 3;
      }
      v5 = v2[2];
      if ( v5 )
      {
        switch ( v5 )
        {
          case 1:
            if ( (g_pad[0].repeat & 8) != 0 )
            {
              v6 = mem<u16>(reinterpret_cast<u8*>(v2) + 24) - 1;
              mem<u16>(reinterpret_cast<u8*>(v2) + 24) = P(v6);
              if ( v6 < 0 )
                mem<u16>(reinterpret_cast<u8*>(v2) + 24) = 7;
            }
            else if ( (g_pad[0].repeat & 4) != 0 )
            {
              v7 = mem<u16>(reinterpret_cast<u8*>(v2) + 24) + 1;
              mem<u16>(reinterpret_cast<u8*>(v2) + 24) = P(v7);
              if ( v7 >= 8 )
                mem<u16>(reinterpret_cast<u8*>(v2) + 24) = 0;
            }
            if ( (g_pad[0].trig & 0x100) != 0 )
            {
              v8 = mem<s16>(reinterpret_cast<u8*>(v2) + 24);
              if ( !*((u8*)&(&g_frameCount)[268] + v8) )
              {
                (&G<u8>(0x804A2490))[mem<s16>(reinterpret_cast<u8*>(v2) + 24)] = 2;
                v9 = P((gc<u8>(0x802FD5F0) + 4 * (53 * v8)));
                v10 = mem<u16>(reinterpret_cast<u8*>(v9) + 16);
                v12 = P((u16*)&g_frameCount + 5 * v8);
                mem<u16>(v12 + (541)) = P(mem<u16>(reinterpret_cast<u8*>(v9) + 12));
                v13 = P((u16*)((char*)&G<u8>(0x804A249E) + 10 * v8));
                v14 = P((u16*)((char*)&G<u8>(0x804A24A0) + 10 * v8));
                v11 = 0;
                mem<u16>(v12 + (542)) = P(v10);
                mem<u16>(v12 + (543)) = 0;
                mem<u16>(v12 + (544)) = 0;
                v15 = 8;
                do
                {
                  if ( mem<u32>(v9 + (13)) != -1 )
                    mem<u16>(v13) |= 1 << (15 - v11);
                  if ( mem<u32>(v9 + (37)) != -1 )
                    mem<u16>(v14) |= 1 << (15 - v11);
                  v16 = mem<u32>(v9 + (14));
                  v17 = v11 + 1;
                  v18 = P(v9 + 1);
                  if ( v16 != -1 )
                    mem<u16>(v13) |= 1 << (15 - v17);
                  if ( mem<u32>(v18 + (37)) != -1 )
                    mem<u16>(v14) |= 1 << (15 - v17);
                  v9 = P(v18 + 1);
                  v11 = v17 + 1;
                  --v15;
                }
                while ( v15 );
              }
            }
            print_dfont(16, 16 * mem<u16>(reinterpret_cast<u8*>(v2) + 24) + 80, P((gc<u8>(0x805B0E28) + 1 * (64))), 0xFF40FFFF, 17, 2);
            print_dfont(48, 16, "STAGE INFO PAGE 1/3 CHANGE PAD L<->R", 0xFF00FFFF, 17, 2);
            print_dfont(48, 48, "NO MOK TIM ZEN", 0xFFFFFFFF, 17, 2);
            v19 = 0;
            v20 = P(&g_frameCount);
            v21 = 80;
            v22 = 260;
            v23 = P(&g_frameCount);
            do
            {
              v24 = -1;
              if ( mem<u8>(reinterpret_cast<u8*>(v20) + 1072) )
                v24 = -12517377;
              str__FPce = P((char*)make_str( "%2d %3d %3d %3d", v19, mem<s16>(reinterpret_cast<u8*>(v23) + 1080), mem<u16>(reinterpret_cast<u8*>(v23) + 1082), mem<s16>(reinterpret_cast<u8*>(v23) + 1084)));
              print_dfont(48, v21, P(str__FPce), v24, 17, 2);
              v26 = mem<s16>(reinterpret_cast<u8*>(v23) + 1086);
              v27 = 0;
              v28 = 300;
              do
              {
                v29 = P((char*)make_str("%d", (v26 >> (15 - v27)) & 1));
                print_dfont(v28, v21, P(v29), v24, 17, 2);
                ++v27;
                v28 += 16;
              }
              while ( v27 < 16 );
              v30 = mem<s16>(reinterpret_cast<u8*>(v23) + 1088);
              v31 = 0;
              v32 = 300;
              do
              {
                v33 = P((char*)make_str("%d", (v30 >> (15 - v31)) & 1));
                print_dfont(v32, v22, P(v33), v24, 17, 2);
                ++v31;
                v32 += 16;
              }
              while ( v31 < 16 );
              ++v19;
              v23 = P((s32*)((char*)v23 + 10));
              v21 += 16;
              v22 += 16;
              v20 = P((s32*)((char*)v20 + 1));
            }
            while ( v19 < 8 );
            break;
          case 2:
            print_dfont(48, 16, "STAGE INFO PAGE 2/3 CHANGE PAD L<->R", 0xFF00FFFF, 17, 2);
            if ( (g_pad[0].repeat & 8) != 0 )
            {
              v34 = mem<u16>(reinterpret_cast<u8*>(v2) + 24) - 1;
              mem<u16>(reinterpret_cast<u8*>(v2) + 24) = P(v34);
              if ( v34 < 0 )
                mem<u16>(reinterpret_cast<u8*>(v2) + 24) = 7;
            }
            else if ( (g_pad[0].repeat & 4) != 0 )
            {
              v35 = mem<u16>(reinterpret_cast<u8*>(v2) + 24) + 1;
              mem<u16>(reinterpret_cast<u8*>(v2) + 24) = P(v35);
              if ( v35 >= 8 )
                mem<u16>(reinterpret_cast<u8*>(v2) + 24) = 0;
            }
            if ( (g_pad[0].repeat & 1) != 0 )
            {
              v36 = 112 * mem<s16>(reinterpret_cast<u8*>(v2) + 24);
              v37 = mem<u16>((char*)&G<u8>(0x804A263C) + v36) - 1;
              mem<u16>((char*)&G<u8>(0x804A263C) + v36) = P(v37);
              if ( v37 < 0 )
                mem<u16>((u32)(&G<u8>(0x804A263C)) + 2 * (56 * mem<s16>(reinterpret_cast<u8*>(v2) + 24))) = 0;
            }
            else if ( (g_pad[0].repeat & 2) != 0 && mem<s16>((u32)(&G<u8>(0x804A263C)) + 2 * (56 * mem<s16>(reinterpret_cast<u8*>(v2) + 24))) > 0 )
            {
              v38 = P((u16*)((char*)&G<u8>(0x804A263C) + 112 * mem<s16>(reinterpret_cast<u8*>(v2) + 24)));
              ++mem<u16>(v38);
            }
            if ( (g_pad[0].trig & 0x200) != 0 )
            {
              v39 = P(&g_frameCount);
              v40 = P(&g_frameCount);
              v41 = P((s16*)&g_frameCount);
              mem<s32>(gc<u8>(0x804A2060) + 4 * (28 * mem<s16>(reinterpret_cast<u8*>(v2) + 24) + 375)) = P(set_hiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (28 * mem<s16>(reinterpret_cast<u8*>(v2) + 24) + 375)), 0));
              v42 = 8;
              do
              {
                if ( mem<u8>(reinterpret_cast<u8*>(v39) + 1072) == 3 && mem<s16>(reinterpret_cast<u8*>(v40) + 1500) <= (g_skipFrames - mem<s32>(v40 + (374))) / 0x3Cu / 0x3C )
                {
                  mem<u8>(reinterpret_cast<u8*>(v39) + 1072) = 4;
                  v43 = mem<u8>(reinterpret_cast<u8*>(v40) + 1566) == 0;
                  if ( !mem<u8>(reinterpret_cast<u8*>(v40) + 1568) )
                    ++v43;
                  if ( !mem<u8>(reinterpret_cast<u8*>(v40) + 1570) )
                    ++v43;
                  if ( v43 )
                  {
                    v44 = mem<s16>(v41 + (540));
                    if ( v44 <= 3 )
                      mem<s16>(v41 + (540)) = P(v44 + 1);
                    mem<s16>(v41 + (543)) = P(mem<u16>(reinterpret_cast<u8*>(v40) + 1536));
                    mem<s16>(v41 + (544)) = P(mem<u16>(reinterpret_cast<u8*>(v40) + 1560));
                    mem<s16>(v41 + (542)) -= mem<u16>(reinterpret_cast<u8*>(v40) + 1562);
                  }
                }
                v39 = P((s32*)((char*)v39 + 1));
                v40 += 28;
                v41 += 5;
                --v42;
              }
              while ( v42 );
            }
            print_dfont(16, 48 * mem<u16>(reinterpret_cast<u8*>(v2) + 24) + 80, P((gc<u8>(0x805B0E28) + 1 * (64))), 0xFF40FFFF, 17, 2);
            v45 = 0;
            v46 = 80;
            v47 = P(&g_frameCount);
            v48 = P(&g_frameCount);
            do
            {
              v49 = 0;
              print_font2(48, 48, P((gc<u8>(0x80252B5C))), 0, 255, 5);
              v50 = mem<s8>(reinterpret_cast<u8*>(v47) + 1072);
              switch ( v50 )
              {
                case 1:
                  v51 = 7;
                  break;
                case 2:
                  v51 = 0;
                  break;
                case 3:
                  v51 = 1;
                  v49 = (g_skipFrames - mem<s32>(v48 + (374))) / 0x3Cu / 0x3C;
                  break;
                default:
                  v51 = 6;
                  break;
              }
              v52 = name2id("haken");
              disp_mes(48, v46, v52, v45, v51, 255, 5);
              v53 = P((char*)make_str("%2d", v49));
              print_number_font(312, v46, P(v53), 0, 5);
              print_font2(360, v46, P((gc<u8>(0x805B0E28) + 1 * (68))), 0, 255, 5);
              v54 = P((char*)make_str("%2d", mem<s16>(reinterpret_cast<u8*>(v48) + 1500)));
              print_number_font(384, v46, P(v54), 0, 5);
              ++v45;
              v48 += 28;
              v46 += 48;
              v47 = P((s32*)((char*)v47 + 1));
            }
            while ( v45 < 8 );
            break;
          case 3:
            print_dfont(48, 16, "CHAR  INFO PAGE 3/3 CHANGE PAD L<->R", 0xFF00FFFF, 17, 2);
            if ( (g_pad[0].repeat & 8) != 0 )
            {
              v55 = mem<u16>(reinterpret_cast<u8*>(v2) + 24) - 1;
              mem<u16>(reinterpret_cast<u8*>(v2) + 24) = P(v55);
              if ( v55 < 0 )
                mem<u16>(reinterpret_cast<u8*>(v2) + 24) = 23;
            }
            else if ( (g_pad[0].repeat & 4) != 0 )
            {
              v56 = mem<u16>(reinterpret_cast<u8*>(v2) + 24) + 1;
              mem<u16>(reinterpret_cast<u8*>(v2) + 24) = P(v56);
              if ( v56 >= 24 )
                mem<u16>(reinterpret_cast<u8*>(v2) + 24) = 0;
            }
            if ( (g_pad[0].trig & 0x100) != 0 )
            {
              v57 = mem<s16>(reinterpret_cast<u8*>(v2) + 24);
              v58 = P(&g_frameCount);
              v59 = P((u16*)&g_frameCount + 7 * v57);
              if ( !mem<u16>(v59 + (580)) )
              {
                mem<u16>(v59 + (580)) = 1;
                v60 = P((u16*)((char*)(gc<u8>(0x802FDFB0)) + 24 * v57));
                v61 = 0;
                v62 = mem<u16>(v60 + (3));
                mem<u16>(v59 + (581)) = P(mem<u16>(v60 + (2)));
                v63 = 0;
                v64 = mem<u16>(v60 + (4));
                mem<u16>(v59 + (582)) = P(v62);
                v65 = mem<u16>(v60 + (5));
                mem<u16>(v59 + (583)) = P(v64);
                v66 = mem<u16>(v60 + (6));
                mem<u16>(v59 + (584)) = P(v65);
                v67 = mem<u16>(v60 + (7));
                mem<u16>(v59 + (585)) = P(v66);
                mem<u16>(v59 + (586)) = P(v67);
                v68 = 3;
                do
                {
                  if ( mem<u16>(reinterpret_cast<u8*>(v58) + 1160) )
                    ++v61;
                  v69 = mem<s16>(reinterpret_cast<u8*>(v58) + 1174);
                  v70 = P((char*)v58 + 14);
                  if ( v69 )
                    ++v61;
                  v71 = mem<s16>(reinterpret_cast<u8*>(v70) + 1174);
                  v72 = P(v70 + 14);
                  if ( v71 )
                    ++v61;
                  v73 = mem<s16>(reinterpret_cast<u8*>(v72) + 1174);
                  v74 = P(v72 + 14);
                  if ( v73 )
                    ++v61;
                  v75 = mem<s16>(reinterpret_cast<u8*>(v74) + 1174);
                  v76 = P(v74 + 14);
                  if ( v75 )
                    ++v61;
                  v77 = mem<s16>(reinterpret_cast<u8*>(v76) + 1174);
                  v78 = P(v76 + 14);
                  if ( v77 )
                    ++v61;
                  v79 = mem<s16>(reinterpret_cast<u8*>(v78) + 1174);
                  v80 = P(v78 + 14);
                  if ( v79 )
                    ++v61;
                  v81 = mem<s16>(reinterpret_cast<u8*>(v80) + 1174);
                  v82 = P(v80 + 14);
                  if ( v81 )
                    ++v61;
                  v58 = P((s32*)(v82 + 14));
                  v63 += 7;
                  --v68;
                }
                while ( v68 );
                if ( v61 == 24 )
                  check_target_data(20);
              }
            }
            print_dfont(16, 16 * mem<u16>(reinterpret_cast<u8*>(v2) + 24) + 48, P((gc<u8>(0x805B0E28) + 1 * (64))), 0xFF40FFFF, 17, 2);
            v83 = P(&g_frameCount);
            v84 = 0;
            v85 = P((s16*)(gc<u8>(0x802FDFB0)));
            v86 = 48;
            do
            {
              disp_dic(320, v86, 12, mem<s16>(v85), mem<u16>(reinterpret_cast<u8*>(v83) + 1160) == 0 ? 0 : 3, 255, 5);
              ++v84;
              v85 += 12;
              v86 += 16;
              v83 = P((s32*)((char*)v83 + 14));
            }
            while ( v84 < 24 );
            break;
        }
      }
      else
      {
        ctrl_haken_cursor(P(t));
      }
    }
    else if ( v3 >= 2 )
    {
      if ( v3 >= 4 )
      {
        disp_metto(P((u8*)v2));
        disp_sprite(0, 0, 527, 0xFFFFFFFF, 17, -1, nullptr);
        g_dispMode = 3;
        if ( (g_pad[0].trig & 0x40) != 0 )
        {
          v88 = 0;
          v89 = 6;
          do
          {
            if ( (s16)--mem<u16>(reinterpret_cast<u8*>(v2) + 312) < 0 )
              mem<u16>(reinterpret_cast<u8*>(v2) + 312) = P(mem<u16>(reinterpret_cast<u8*>(v2) + 316) - 1);
            v90 = mem<s16>(reinterpret_cast<u8*>(v2) + 312);
            if ( mem<u16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (290) + 2 * (7 * v90)) )
              break;
            mem<u16>(reinterpret_cast<u8*>(v2) + 312) = P(v90 - 1);
            if ( mem<s16>(reinterpret_cast<u8*>(v2) + 312) < 0 )
              mem<u16>(reinterpret_cast<u8*>(v2) + 312) = P(mem<u16>(reinterpret_cast<u8*>(v2) + 316) - 1);
            v91 = mem<s16>(reinterpret_cast<u8*>(v2) + 312);
            if ( mem<u16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (290) + 2 * (7 * v91)) )
              break;
            mem<u16>(reinterpret_cast<u8*>(v2) + 312) = P(v91 - 1);
            if ( mem<s16>(reinterpret_cast<u8*>(v2) + 312) < 0 )
              mem<u16>(reinterpret_cast<u8*>(v2) + 312) = P(mem<u16>(reinterpret_cast<u8*>(v2) + 316) - 1);
            v92 = mem<s16>(reinterpret_cast<u8*>(v2) + 312);
            if ( mem<u16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (290) + 2 * (7 * v92)) )
              break;
            mem<u16>(reinterpret_cast<u8*>(v2) + 312) = P(v92 - 1);
            if ( mem<s16>(reinterpret_cast<u8*>(v2) + 312) < 0 )
              mem<u16>(reinterpret_cast<u8*>(v2) + 312) = P(mem<u16>(reinterpret_cast<u8*>(v2) + 316) - 1);
            if ( mem<u16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (290) + 2 * (7 * mem<s16>(reinterpret_cast<u8*>(v2) + 312))) )
              break;
            v88 += 3;
            --v89;
          }
          while ( v89 );
          ++*v2;
        }
        else if ( (g_pad[0].trig & 0x20) != 0 )
        {
          v93 = 0;
          v94 = 6;
          do
          {
            if ( ++mem<u16>(reinterpret_cast<u8*>(v2) + 312) >= mem<u16>(reinterpret_cast<u8*>(v2) + 316) )
              mem<u16>(reinterpret_cast<u8*>(v2) + 312) = 0;
            v95 = mem<s16>(reinterpret_cast<u8*>(v2) + 312);
            if ( mem<u16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (290) + 2 * (7 * v95)) )
              break;
            mem<u16>(reinterpret_cast<u8*>(v2) + 312) = P(v95 + 1);
            if ( mem<s16>(reinterpret_cast<u8*>(v2) + 312) >= mem<s16>(reinterpret_cast<u8*>(v2) + 316) )
              mem<u16>(reinterpret_cast<u8*>(v2) + 312) = 0;
            v96 = mem<s16>(reinterpret_cast<u8*>(v2) + 312);
            if ( mem<u16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (290) + 2 * (7 * v96)) )
              break;
            mem<u16>(reinterpret_cast<u8*>(v2) + 312) = P(v96 + 1);
            if ( mem<s16>(reinterpret_cast<u8*>(v2) + 312) >= mem<s16>(reinterpret_cast<u8*>(v2) + 316) )
              mem<u16>(reinterpret_cast<u8*>(v2) + 312) = 0;
            v97 = mem<s16>(reinterpret_cast<u8*>(v2) + 312);
            if ( mem<u16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (290) + 2 * (7 * v97)) )
              break;
            mem<u16>(reinterpret_cast<u8*>(v2) + 312) = P(v97 + 1);
            if ( mem<s16>(reinterpret_cast<u8*>(v2) + 312) >= mem<s16>(reinterpret_cast<u8*>(v2) + 316) )
              mem<u16>(reinterpret_cast<u8*>(v2) + 312) = 0;
            if ( mem<u16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (290) + 2 * (7 * mem<s16>(reinterpret_cast<u8*>(v2) + 312))) )
              break;
            v93 += 3;
            --v94;
          }
          while ( v94 );
          ++*v2;
        }
        else if ( (g_pad[0].trig & 0x200) != 0 )
        {
          Se_On(0, 2, 0);
          set_fade_out2();
          *v2 = 7;
        }
      }
      else
      {
        g_dispMode = 3;
        v87 = t->at<u16>(286) + 32;
        mem<u16>(reinterpret_cast<u8*>(v2) + 262) = P(v87);
        if ( v87 >= 255 )
        {
          mem<u16>(reinterpret_cast<u8*>(v2) + 262) = 255;
          ++*v2;
        }
        disp_metto(P((u8*)v2));
        disp_sprite(0, 0, 527, 0xFFFFFFFF, 17, -1, nullptr);
      }
    }
    else if ( v3 )
    {
      if ( v3 >= 0 && !check_fade() )
      {
        set_fade_in();
        mem<u16>(reinterpret_cast<u8*>(v2) + 26) = 0;
        ++*v2;
      }
    }
    else
    {
      Stream_Start(25);
      set_fade_out();
      ++*v2;
    }
    goto LABEL_328;
  }
  if ( v3 == 9 )
  {
    v183 = t->at<s16>(338) ^ 0x80000000;
    disp_panel( 607, (s32)(f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v183)) ^ 0x80000000)), 0.25f, (f32)ppc_fmadds(7.75f, (f32)((f64)(s32)(((u32)(s64)(v183)) ^ 0x80000000)), 53.0f)), 614, (s32)(f32)(62.0f + (f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v183)) ^ 0x80000000)), 0.25f, (f32)ppc_fmadds(7.75f, (f32)((f64)(s32)(((u32)(s64)(v183)) ^ 0x80000000)), 53.0f))), 0xC1C1C1FF, 18, 3);
    v105 = 0;
    v106 = 115;
    v107 = 53;
    do
    {
      disp_panel(607, v107, 614, v106, 0xC94A00FF, 18, 4);
      ++v105;
      v107 += 64;
      v106 += 64;
    }
    while ( v105 < 3 );
    g_dispMode = 3;
    mem<u16>(reinterpret_cast<u8*>(v2) + 16) = 304;
    mem<u16>(reinterpret_cast<u8*>(v2) + 18) = 278;
    if ( (g_pad[0].trig & 0x100) != 0 )
    {
      Se_On(0, 1, 0);
      set_fade_out2();
      ++*v2;
    }
    else if ( (g_pad[0].trig & 0x200) != 0 )
    {
      Se_On(0, 2, 0);
      v2[254] = -1;
      v2[252] = -1;
      v2[250] = -1;
      v2[248] = -1;
      v2[255] = -1;
      v2[253] = -1;
      v2[251] = -1;
      v2[249] = -1;
      *v2 = 2;
    }
    disp_sprite(0, 0, 527, 0xFFFFFFFF, 17, -1, nullptr);
    disp_member(P((u8*)v2));
    mem<u16>(reinterpret_cast<u8*>(v2) + 264) += 5;
    if ( mem<s16>(reinterpret_cast<u8*>(v2) + 264) > 155 )
      mem<u16>(reinterpret_cast<u8*>(v2) + 264) = -155;
    v108 = mem<s16>(reinterpret_cast<u8*>(v2) + 264);
    if ( (v108 & 0x8000u) != 0 )
      v108 = -v108;
    disp_sprite( mem<u16>(reinterpret_cast<u8*>(v2) + 16) - 2, mem<u16>(reinterpret_cast<u8*>(v2) + 18) - 1, 528, (v108 + 100) | 0xFF000000, 18, 4, nullptr);
    v109 = name2id("haken");
    print_mes2(104, 320, 32, 320, 364, v109, mem<u16>(reinterpret_cast<u8*>(v2) + 28), 5);
    mem<u16>(reinterpret_cast<u8*>(v2) + 32) += 4;
    if ( mem<s16>(reinterpret_cast<u8*>(v2) + 32) >= 556 )
      mem<u16>(reinterpret_cast<u8*>(v2) + 32) = 4;
    disp_sprite2(32, 319, P((gc<u8>(0x802FD240))), 0xFFFFFFFF, 18, 5);
    v110 = name2id("white");
    disp_panel2( 12, 319, 76, 436, mem<u16>(reinterpret_cast<u8*>(v2) + 32), 0, 300.0f, 20, 0x80000000, v110, 0.0f, 1.0f, 5);
    v111 = name2id("new4");
    disp_panel2( 12, 319, 628, 436, 0, 0, 200.0f, 21, 0xFFFFFFFF, v111, 0.0f, 1.0f, 5);
    disp_para_win(mem<u16>(reinterpret_cast<u8*>(v2) + 312), 39, 76);
    goto LABEL_328;
  }
  if ( v3 >= 9 )
  {
    if ( v3 >= 11 )
    {
      g_dispMode = 3;
      disp_sprite(0, 0, 527, 0xFFFFFFFF, 17, -1, nullptr);
      if ( !arc_sync(0) )
      {
        unit_matrix(P((u8*)v2 + 188));
        v124 = get_tan(910);
        set_win_camera( P((u8*)v2 + 188), (f32)(448.0f / (f32)(2.0f * (f32)v124)));
        v125 = P(v2);
        v126 = P(v2);
        for ( i = 0; i < 3; ++i )
        {
          v128 = v125[249];
          if ( v128 >= 0 )
          {
            v129 = name2id(P(mem<u32>((u32)((gc<u8>(0x802FDFB0))) + 4 * (6 * v128 + 5))));
            mem<u32>(reinterpret_cast<u8*>(v126) + 236) = P(alloc_chr_info(v129));
            mem<u16>(mem<u32>(reinterpret_cast<u8*>(v126) + 236) + 8) = 0;
            mem<u16>(mem<u32>(reinterpret_cast<u8*>(v126) + 236) + 12) = 0;
            mem<u16>(mem<u32>(reinterpret_cast<u8*>(v126) + 236) + 14) = 1;
            set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v126) + 236)));
          }
          v126 += 4;
          v125 += 2;
        }
        mem<u16>(reinterpret_cast<u8*>(v2) + 296) = 0;
        v130 = 3;
        mem<u16>(reinterpret_cast<u8*>(v2) + 40) = 0;
        v131 = 3;
        v132 = 3;
        mem<u32>(reinterpret_cast<u8*>(v2) + 308) = 0;
        mem<u32>(reinterpret_cast<u8*>(v2) + 304) = 0;
        mem<u32>(reinterpret_cast<u8*>(v2) + 300) = 0;
        if ( v2[249] >= 0 )
        {
          ++mem<u16>(reinterpret_cast<u8*>(v2) + 296);
          v132 = mem<u16>((gc<u8>(0x802FDFB0)) + 2 * (12 * v2[249] + 1));
        }
        if ( v2[251] >= 0 )
        {
          ++mem<u16>(reinterpret_cast<u8*>(v2) + 296);
          v131 = mem<u16>((gc<u8>(0x802FDFB0)) + 2 * (12 * v2[251] + 1));
        }
        if ( v2[253] >= 0 )
        {
          ++mem<u16>(reinterpret_cast<u8*>(v2) + 296);
          v130 = mem<u16>((gc<u8>(0x802FDFB0)) + 2 * (12 * v2[253] + 1));
        }
        v133 = P(v2);
        v134 = P(v2);
        v135 = 0;
        mem<u16>(reinterpret_cast<u8*>(v2) + 260) = P(mem<u8>(gc<u8>(0x802FE1F0) + 1 * (16 * v132 + 4 * v131 + v130)));
        while ( v135 < mem<s16>(reinterpret_cast<u8*>(v2) + 296) )
        {
          v136 = v133[249];
          if ( v136 >= 0 )
            mem<u32>(reinterpret_cast<u8*>(v134) + 300) = P(mem<s16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (291) + 2 * (7 * v136)) + mem<s16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (291) + 2 * (7 * v136 + 1)) + mem<s16>(reinterpret_cast<u8*>(v2) + 260) - (s16)loword(mem<s32>(gc<u8>(0x802FD5F0) + 4 * (53 * mem<s16>(reinterpret_cast<u8*>(v2) + 30) + 3))));
          v133 += 2;
          v134 += 4;
          ++v135;
        }
        mem<u16>(reinterpret_cast<u8*>(v2) + 40) = P(mem<u32>(reinterpret_cast<u8*>(v2) + 300) + mem<u32>(reinterpret_cast<u8*>(v2) + 304) + mem<u32>(reinterpret_cast<u8*>(v2) + 308));
        v137 = mem<s16>(reinterpret_cast<u8*>(v2) + 40);
        if ( v137 > -30 )
        {
          if ( v137 > -10 )
          {
            if ( v137 > 10 )
            {
              if ( v137 > 30 )
              {
                if ( v137 > 50 )
                {
                  if ( v137 > 70 )
                  {
                    if ( v137 > 90 )
                      mem<u16>(reinterpret_cast<u8*>(v2) + 28) = 300;
                    else
                      mem<u16>(reinterpret_cast<u8*>(v2) + 28) = 301;
                  }
                  else
                  {
                    mem<u16>(reinterpret_cast<u8*>(v2) + 28) = 302;
                  }
                }
                else
                {
                  mem<u16>(reinterpret_cast<u8*>(v2) + 28) = 303;
                }
              }
              else
              {
                mem<u16>(reinterpret_cast<u8*>(v2) + 28) = 304;
              }
            }
            else
            {
              mem<u16>(reinterpret_cast<u8*>(v2) + 28) = 305;
            }
          }
          else
          {
            mem<u16>(reinterpret_cast<u8*>(v2) + 28) = 306;
          }
        }
        else
        {
          mem<u16>(reinterpret_cast<u8*>(v2) + 28) = 307;
        }
        ++*v2;
        set_fade_in2();
      }
    }
    else
    {
      v184 = t->at<s16>(338) ^ 0x80000000;
      disp_panel( 607, (s32)(f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v184)) ^ 0x80000000)), 0.25f, (f32)ppc_fmadds(7.75f, (f32)((f64)(s32)(((u32)(s64)(v184)) ^ 0x80000000)), 53.0f)), 614, (s32)(f32)(62.0f + (f32)ppc_fmadds((f32)((f64)(s32)(((u32)(s64)(v184)) ^ 0x80000000)), 0.25f, (f32)ppc_fmadds(7.75f, (f32)((f64)(s32)(((u32)(s64)(v184)) ^ 0x80000000)), 53.0f))), 0xC1C1C1FF, 18, 3);
      v112 = 0;
      v113 = 115;
      v114 = 53;
      do
      {
        disp_panel(607, v114, 614, v113, 0xC94A00FF, 18, 4);
        ++v112;
        v114 += 64;
        v113 += 64;
      }
      while ( v112 < 3 );
      g_dispMode = 3;
      disp_sprite(0, 0, 527, 0xFFFFFFFF, 17, -1, nullptr);
      disp_member(P((u8*)v2));
      mem<u16>(reinterpret_cast<u8*>(v2) + 264) += 5;
      if ( mem<s16>(reinterpret_cast<u8*>(v2) + 264) > 155 )
        mem<u16>(reinterpret_cast<u8*>(v2) + 264) = -155;
      v115 = mem<s16>(reinterpret_cast<u8*>(v2) + 264);
      if ( (v115 & 0x8000u) != 0 )
        v115 = -v115;
      disp_sprite( mem<u16>(reinterpret_cast<u8*>(v2) + 16) - 2, mem<u16>(reinterpret_cast<u8*>(v2) + 18) - 1, 528, (v115 + 100) | 0xFF000000, 18, 4, nullptr);
      v116 = name2id("haken");
      print_mes2(104, 320, 32, 320, 364, v116, mem<u16>(reinterpret_cast<u8*>(v2) + 28), 5);
      mem<u16>(reinterpret_cast<u8*>(v2) + 32) += 4;
      if ( mem<s16>(reinterpret_cast<u8*>(v2) + 32) >= 556 )
        mem<u16>(reinterpret_cast<u8*>(v2) + 32) = 4;
      disp_sprite2(32, 319, P((gc<u8>(0x802FD240))), 0xFFFFFFFF, 18, 5);
      v117 = name2id("white");
      disp_panel2( 12, 319, 76, 436, mem<u16>(reinterpret_cast<u8*>(v2) + 32), 0, 300.0f, 20, 0x80000000, v117, 0.0f, 1.0f, 5);
      v118 = name2id("new4");
      disp_panel2( 12, 319, 628, 436, 0, 0, 200.0f, 21, 0xFFFFFFFF, v118, 0.0f, 1.0f, 5);
      disp_para_win(mem<u16>(reinterpret_cast<u8*>(v2) + 312), 39, 76);
      if ( !check_fade() )
      {
        v119 = P(v2);
        v120 = 0;
        for ( j = 0; j < 3; ++j )
        {
          v122 = v119[249];
          if ( v122 >= 0 )
          {
            v123 = g_word21CE++;
            make_arc_tbl(j, v123, P(mem<u32>((u32)((gc<u8>(0x802FDFB0))) + 4 * (6 * v122 + 4))));
            ++v120;
          }
          v119 += 2;
        }
        make_arc_tbl(v120, 99, nullptr);
        load_arc(0);
        ++*v2;
      }
    }
    goto LABEL_328;
  }
  if ( v3 == 7 )
  {
    g_dispMode = 3;
    disp_metto(P((u8*)v2));
    disp_sprite(0, 0, 527, 0xFFFFFFFF, 17, -1, nullptr);
    if ( !check_fade() )
    {
      set_fade_in2();
      v104 = P(mem<u32>(reinterpret_cast<u8*>(v2) + 236));
      mem<u32>(v104 + (1)) = 0;
      mem<u32>(v104) = 0;
      mem<u16>(reinterpret_cast<u8*>(v2) + 28) = 115;
      *v2 = 2;
      v2[1] = 0;
    }
    goto LABEL_328;
  }
  if ( v3 < 7 )
  {
    g_dispMode = 3;
    if ( !arc_sync(0) )
    {
      unit_matrix(P((u8*)v2 + 188));
      v102 = get_tan(910);
      set_win_camera( P((u8*)v2 + 188), (f32)(448.0f / (f32)(2.0f * (f32)v102)));
      v103 = name2id(P(mem<u32>((u32)((gc<u8>(0x802FDFB0))) + 4 * (6 * mem<s16>(reinterpret_cast<u8*>(v2) + 312) + 5))));
      mem<u32>(reinterpret_cast<u8*>(v2) + 236) = P(alloc_chr_info(v103));
      mem<u16>(mem<u32>(reinterpret_cast<u8*>(v2) + 236) + 8) = 0;
      mem<u16>(mem<u32>(reinterpret_cast<u8*>(v2) + 236) + 12) = 0;
      mem<u16>(mem<u32>(reinterpret_cast<u8*>(v2) + 236) + 14) = 1;
      set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v2) + 236)));
      *v2 = 3;
    }
LABEL_309:
    disp_sprite(0, 0, 527, 0xFFFFFFFF, 17, -1, nullptr);
  }
LABEL_328:
  v182 = mem<s16>(reinterpret_cast<u8*>(v2) + 294) ^ 0x80000000;
  v176 = P((char*)make_str( "%d %d %d %d", (s32)mem<f32>(reinterpret_cast<u8*>(v2) + 268), (s32)mem<f32>(reinterpret_cast<u8*>(v2) + 272), (s32)(f32)(100.0f * mem<f32>(reinterpret_cast<u8*>(v2) + 276)), (s32)(f32)(360.0 * ((f64)(s32)(((u32)(s64)(v182)) ^ 0x80000000)) / 65536.0)));
  print_dfont(128, 200, P(v176), 0xFFFFFFFF, 17, 0);
  v177 = P((char*)make_str("%d %03d %d", mem<s16>(reinterpret_cast<u8*>(v2) + 26), mem<s16>(reinterpret_cast<u8*>(v2) + 312), mem<s16>(reinterpret_cast<u8*>(v2) + 24)));
  print_dfont(128, 280, P(v177), 0xFFFFFFFF, 17, 0);
  v178 = P((char*)make_str("%03d %03d %03d", *v2, v2[1], mem<s16>(reinterpret_cast<u8*>(v2) + 26)));
  print_dfont(128, 296, P(v178), 0xFFFFFFFF, 17, 0);
  v179 = P((char*)make_str("%03d %03d %03d %03d", v2[249], v2[251], v2[253], v2[255]));
  print_dfont(128, 312, P(v179), 0xFFFFFFFF, 17, 0);
  v180 = P((char*)make_str( "%03d %03d %03d", mem<s16>(reinterpret_cast<u8*>(v2) + 312), mem<s16>(reinterpret_cast<u8*>(v2) + 314), mem<s16>(reinterpret_cast<u8*>(v2) + 312) - mem<s16>(reinterpret_cast<u8*>(v2) + 314)));
  print_dfont(128, 328, P(v180), 0xFFFFFFFF, 17, 0);
  v181 = P((char*)make_str("%d", 324));
  return print_dfont(168, 400, P(v181), 0xFFFFFFFF, 17, 0);
}

// 8009589C make_haken__FP7task_st
void make_haken(task_st* t) {
    u8* task__FPFP7task_st_vP7task_stUl = nullptr;
    s32* v2 = nullptr;
    s32* v3 = nullptr;
    s16* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;

  task__FPFP7task_st_vP7task_stUl = P((u8*)make_task(haken, P(t), 0x242A0000u));
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 44) = 0;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 336) = 0;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 338) = 0;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 342) = 8;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 340) = 24;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 346) = 0;
  haken_ctrl_cursor(P((u8*)(task__FPFP7task_st_vP7task_stUl + 336)), 1, 0);
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 56) = 0;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 52) = 0;
  v2 = P(&g_frameCount);
  v3 = P(&g_frameCount);
  v4 = P((s16*)&g_frameCount);
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 54) = 0;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 278) = -1;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 276) = -1;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 274) = -1;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 272) = -1;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 279) = -1;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 277) = -1;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 275) = -1;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 273) = -1;
  v5 = 8;
  do
  {
    if ( mem<u8>(reinterpret_cast<u8*>(v2) + 1072) == 3 && mem<s16>(reinterpret_cast<u8*>(v3) + 1500) <= (g_skipFrames - mem<s32>(v3 + (374))) / 0x3Cu / 0x3C )
    {
      mem<u8>(reinterpret_cast<u8*>(v2) + 1072) = 4;
      v6 = mem<u8>(reinterpret_cast<u8*>(v3) + 1566) == 0;
      if ( !mem<u8>(reinterpret_cast<u8*>(v3) + 1568) )
        ++v6;
      if ( !mem<u8>(reinterpret_cast<u8*>(v3) + 1570) )
        ++v6;
      if ( v6 )
      {
        v7 = mem<s16>(v4 + (540));
        if ( v7 <= 3 )
          mem<s16>(v4 + (540)) = P(v7 + 1);
        mem<s16>(v4 + (543)) = P(mem<u16>(reinterpret_cast<u8*>(v3) + 1536));
        mem<s16>(v4 + (544)) = P(mem<u16>(reinterpret_cast<u8*>(v3) + 1560));
        mem<s16>(v4 + (542)) -= mem<u16>(reinterpret_cast<u8*>(v3) + 1562);
      }
    }
    v2 = P((s32*)((char*)v2 + 1));
    v3 += 28;
    v4 += 5;
    --v5;
  }
  while ( v5 );
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 24) = 0;
  v8 = 1100.0f;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 25) = 0;
  v9 = 900.0f;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 286) = 255;
  v10 = 1.0f;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 288) = 255;
  v11 = -4800.0f;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 26) = 0;
  v12 = 47000.0f;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 48) = 0;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 318) = 0;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 316) = 0;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 292) = v8;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 296) = v9;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 300) = v10;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 290) = 0;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 304) = v11;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 308) = v9;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 312) = v12;
  { Stream_Stop_All(); return; }
}
