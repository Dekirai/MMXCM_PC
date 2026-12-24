// battle.o: draft translation, see work/tools/dec2cpp.py.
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

// 800D350C b_get_boss_id__Fv
s32 b_get_boss_id() {
    char v0 = 0;

  v0 = mem<u8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 17);
  if ( v0 == -1 )
    return -1;
  else
    return mem<s16>(G<s32>(0x805ABDF8) + 43896 * (v0 + 3) + 2);
}

// 800D354C b_pl_recover_bed__Fv
s32 b_pl_recover_bed() {
    s32 v0 = 0;
    s32 result = 0;
    s32* v2 = nullptr;
    char v3 = 0;
    s32* v4 = nullptr;

  v0 = 0;
  result = 0;
  v2 = P(&g_frameCount);
  while ( v0 < mem<u8>(gc<u8>(0x804A3294)) )
  {
    v3 = mem<u8>(reinterpret_cast<u8*>(v2) + 4661);
    v2 = P((s32*)((char*)v2 + 1));
    ++v0;
    v4 = P(&(&g_frameCount)[53 * v3]);
    mem<s32>(v4 + (789)) = P(mem<s32>(v4 + (791)));
    mem<u16>(reinterpret_cast<u8*>(v4) + 3352) = P(mem<u16>(reinterpret_cast<u8*>(v4) + 3354));
    mem<u16>(reinterpret_cast<u8*>(v4) + 3350) = 0;
    mem<s16>(gc<u8>(0x804A329E)) = P(100 * mem<u8>(gc<u8>(0x804A329C)));
  }
  return result;
}

// 800D35B4 b_get_fm_recipe__FP11B_FM_RECIPEi
s32 b_get_fm_recipe(u8* a1, s32 a2) {
    alignas(8) u8 frame_[48] = {};  // original stack layout
    s32& v27 = *reinterpret_cast<s32*>(frame_ + 8);
    s32& v28 = *reinterpret_cast<s32*>(frame_ + 12);
    s32& v29 = *reinterpret_cast<s32*>(frame_ + 24);
    s32& v30 = *reinterpret_cast<s32*>(frame_ + 28);
    s32 v2 = 0;
    s32* v3 = nullptr;
    s32* v4 = nullptr;
    char* v5 = nullptr;
    s32* v6 = nullptr;
    s32 v7 = 0;
    s32* v8 = nullptr;
    s32 v9 = 0;
    s32 v10 = 0;
    u32* v11 = nullptr;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    u32* v15 = nullptr;
    s32 v16 = 0;
    s32 v17 = 0;
    u32* v18 = nullptr;
    s32 v19 = 0;
    u8* v20 = nullptr;
    s32 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    s32 v25 = 0;

  v2 = 84 * a2;
  v3 = P(&v29);
  v4 = P(&v27);
  v5 = P((char*)(gc<u8>(0x80324510)) + 84 * a2);
  v6 = P(&v29);
  v7 = mem<u32>(reinterpret_cast<u8*>(v5) + 52);
  v8 = P(&v27);
  v9 = 0;
  if ( v7 != -1 && v7 )
  {
    v10 = mem<u32>(reinterpret_cast<u8*>(v5) + 56);
    v6 = P(&v30);
    v29 = mem<u32>(reinterpret_cast<u8*>(v5) + 52);
    v8 = P(&v28);
    v9 = 1;
    v27 = v10;
  }
  v11 = P(v5 + 8);
  v12 = mem<u32>(v11 + (13));
  if ( v12 != -1 && v12 )
  {
    v13 = mem<u32>(v11 + (14));
    ++v9;
    mem<s32>(v6++) = P(v12);
    mem<s32>(v8++) = P(v13);
  }
  v14 = mem<u32>(v11 + (15));
  v15 = P(v11 + 2);
  if ( v14 != -1 && v14 )
  {
    v16 = mem<u32>(v15 + (14));
    ++v9;
    mem<s32>(v6++) = P(v14);
    mem<s32>(v8++) = P(v16);
  }
  v17 = mem<u32>(v15 + (15));
  v18 = P(v15 + 2);
  if ( v17 != -1 && v17 )
  {
    v19 = mem<u32>(v18 + (14));
    ++v9;
    mem<s32>(v6) = P(v17);
    mem<s32>(v8) = P(v19);
  }
  v20 = P(a1);
  v21 = v9;
  if ( v9 > 0 )
  {
    do
    {
      v22 = mem<s32>(v3) & 0xF0000;
      v23 = (u16)mem<s32>(v3);
      if ( v22 == 0x20000 )
      {
        v24 = 2;
      }
      else
      {
        if ( (mem<s32>(v3) & 0xF0000u) >= 0x20000 )
          goto LABEL_24;
        if ( v22 == 0x10000 )
        {
          v24 = 1;
        }
        else
        {
          if ( (mem<s32>(v3) & 0xF0000u) >= 0x10000 || v22 )
          {
LABEL_24:
            v24 = 3;
            goto LABEL_25;
          }
          v24 = 0;
        }
      }
LABEL_25:
      at<u32>(v20, 12) = P(v24);
      ++v3;
      v25 = mem<s32>(v4++);
      at<u32>(v20, 16) = P(v23);
      at<u32>(v20, 20) = P(v25);
      v20 += 12;
      --v21;
    }
    while ( v21 );
  }
  mem<u32>(a1) = v9;
  at<u32>(a1, 4) = P(mem<u32>((char*)(gc<u8>(0x80324510)) + v2 + 48));
  at<u32>(a1, 8) = P(mem<s16>((char*)(gc<u8>(0x80324510)) + v2 + 46));
  return (s32)a1;
}

// 800D374C b_get_range__Fi
s32 b_get_range(s32 a1) {
    s32* v1 = nullptr;
    s32* v2 = nullptr;
    s32 v3 = 0;
    s32* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32* v8 = nullptr;
    s32 v9 = 0;
    s32 v10 = 0;

  v1 = P(&g_frameCount);
  v2 = P(&g_frameCount);
  v3 = mem<u8>(gc<u8>(0x804A3294));
  if ( mem<u8>(gc<u8>(0x804A3294)) <= 0 )
  {
LABEL_12:
    v6 = 0;
  }
  else
  {
    while ( 1 )
    {
      v4 = P(&(&g_frameCount)[53 * mem<s8>(reinterpret_cast<u8*>(v2) + 4661)]);
      if ( mem<u16>(reinterpret_cast<u8*>(v4) + 3336) == 81 )
        v5 = 1;
      else
        v5 = mem<u16>(reinterpret_cast<u8*>(v4) + 3338) == 81
          || hiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * mem<s8>(reinterpret_cast<u8*>(v2) + 4661) + 835))) == 81
          || loword(mem<s32>(gc<u8>(0x804A2064) + 4 * (53 * mem<s8>(reinterpret_cast<u8*>(v2) + 4661) + 834))) == 81;
      if ( v5 )
        break;
      v2 = P((s32*)((char*)v2 + 1));
      if ( !--v3 )
        goto LABEL_12;
    }
    v6 = 1;
  }
  if ( v6 )
    a1 *= 2;
  v7 = mem<u8>(gc<u8>(0x804A3294));
  if ( mem<u8>(gc<u8>(0x804A3294)) <= 0 )
  {
LABEL_26:
    v10 = 0;
  }
  else
  {
    while ( 1 )
    {
      v8 = P(&(&g_frameCount)[53 * mem<s8>(reinterpret_cast<u8*>(v1) + 4661)]);
      if ( mem<u16>(reinterpret_cast<u8*>(v8) + 3336) == 82 )
        v9 = 1;
      else
        v9 = mem<u16>(reinterpret_cast<u8*>(v8) + 3338) == 82
          || hiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * mem<s8>(reinterpret_cast<u8*>(v1) + 4661) + 835))) == 82
          || loword(mem<s32>(gc<u8>(0x804A2064) + 4 * (53 * mem<s8>(reinterpret_cast<u8*>(v1) + 4661) + 834))) == 82;
      if ( v9 )
        break;
      v1 = P((s32*)((char*)v1 + 1));
      if ( !--v7 )
        goto LABEL_26;
    }
    v10 = 1;
  }
  if ( v10 )
    a1 /= 2;
  return a1;
}

// 800D38A8 party_fm_equip_check__Fi
s32 party_fm_equip_check(s32 a1) {
    s32* v1 = nullptr;
    s32 v2 = 0;
    s32* v3 = nullptr;
    s32 v4 = 0;

  v1 = P(&g_frameCount);
  v2 = mem<u8>(gc<u8>(0x804A3294));
  if ( mem<u8>(gc<u8>(0x804A3294)) <= 0 )
    return 0;
  while ( 1 )
  {
    v3 = P(&(&g_frameCount)[53 * mem<s8>(reinterpret_cast<u8*>(v1) + 4661)]);
    if ( mem<s16>(reinterpret_cast<u8*>(v3) + 3336) == a1 )
      v4 = 1;
    else
      v4 = mem<s16>(reinterpret_cast<u8*>(v3) + 3338) == a1
        || shiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * mem<s8>(reinterpret_cast<u8*>(v1) + 4661) + 835))) == a1
        || (s16)loword(mem<s32>(gc<u8>(0x804A2064) + 4 * (53 * mem<s8>(reinterpret_cast<u8*>(v1) + 4661) + 834))) == a1;
    if ( v4 )
      break;
    v1 = P((s32*)((char*)v1 + 1));
    if ( !--v2 )
      return 0;
  }
  return 1;
}

// 800D394C pl_fm_equip_check__Fii
s32 pl_fm_equip_check(s32 a1, s32 a2) {
    s32* v2 = nullptr;
    s32 v4 = 0;
    char* v5 = nullptr;
    s32 v6 = 0;
    char* v7 = nullptr;

  v2 = P(&(&g_frameCount)[53 * a1]);
  if ( mem<s16>(reinterpret_cast<u8*>(v2) + 3336) == a2 )
    return 1;
  v4 = mem<s16>(reinterpret_cast<u8*>(v2) + 3338);
  v5 = P((char*)v2 + 2);
  if ( v4 == a2 )
    return 1;
  v6 = mem<s16>(reinterpret_cast<u8*>(v5) + 3338);
  v7 = P(v5 + 2);
  return v6 == a2 || mem<s16>(reinterpret_cast<u8*>(v7) + 3338) == a2;
}

// 800D39BC b_disp_menu_num__FiiiiUlii
s32 b_disp_menu_num(s32 a1, s32 a2, s32 a3, s32 a4, u32 a5, s32 a6, s32 a7) {
    alignas(8) u8 frame_[1064] = {};  // original stack layout
    char (&v17)[264] = *reinterpret_cast<char (*)[264]>(frame_ + 8);
    s16 v7 = 0;
    s16 v8 = 0;
    s16 v11 = 0;
    s32 result = 0;
    s32 v13 = 0;
    s16 v14 = 0;
    char* v15 = nullptr;
    s32 i = 0;

  v7 = a1;
  v8 = a2;
  v11 = a7;
  sprintf(P(v17), P((const char *)mem<u32>(gc<u8>(0x80317B08) + 4 * (a3))), a4);
  result = strlen(P(v17));
  v13 = result;
  v14 = v7;
  v15 = P(v17);
  for ( i = 0; i < v13; ++i )
  {
    result = *v15;
    if ( result >= 48 && *v15 <= 57 )
      disp_sprite(v14, v8, result + 47, a5, a6, v11, nullptr);
    ++v15;
    v14 += 13;
  }
  return result;
}

// 800D3A80 b_fm_sort__Fi
s32 b_fm_sort(s32 a1) {
    alignas(8) u8 frame_[816] = {};  // original stack layout
    u8 (&v71)[400] = *reinterpret_cast<u8 (*)[400]>(frame_ + 8);
    u8 (&v72)[400] = *reinterpret_cast<u8 (*)[400]>(frame_ + 408);
    s32* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32* v6 = nullptr;
    s32 v7 = 0;
    s32 v8 = 0;
    char v9 = 0;
    u8* v10 = nullptr;
    char v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32* v14 = nullptr;
    s32 v15 = 0;
    char v16 = 0;
    u8* v17 = nullptr;
    char v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    s32 i = 0;
    u16* v22 = nullptr;
    s32 v23 = 0;
    s32 v24 = 0;
    char v25 = 0;
    u8* v26 = nullptr;
    char v27 = 0;
    s32* v28 = nullptr;
    s32 v29 = 0;
    s32 v30 = 0;
    s32 v31 = 0;
    u8* v32 = nullptr;
    char v33 = 0;
    char v34 = 0;
    s32 v35 = 0;
    s32 v36 = 0;
    s32* v37 = nullptr;
    u8* v38 = nullptr;
    char v39 = 0;
    char v40 = 0;
    s32 v41 = 0;
    s32 v42 = 0;
    s32* v43 = nullptr;
    u8* v44 = nullptr;
    char v45 = 0;
    char v46 = 0;
    s32 v47 = 0;
    s32 v48 = 0;
    s32* v49 = nullptr;
    u8* v50 = nullptr;
    char v51 = 0;
    char v52 = 0;
    s32 result = 0;
    s32 v54 = 0;
    u8* v55 = nullptr;
    u32 v56 = 0;
    char v57 = 0;
    char v58 = 0;
    s16 v59 = 0;
    char v60 = 0;
    s16 v61 = 0;
    s16 v62 = 0;
    s16 v63 = 0;
    s16 v64 = 0;
    s16 v65 = 0;
    s16 v66 = 0;
    u8* v67 = nullptr;
    s32* v68 = nullptr;
    s32 v69 = 0;
    char v70 = 0;

  gc_memset(P((s32)v72), 0, 400);
  gc_memset(P((s32)v71), 0, 400);
  v2 = P(&g_frameCount);
  v3 = 0;
  v4 = 0;
  v5 = 0;
  v6 = P(&g_frameCount);
  v7 = 50;
  do
  {
    if ( mem<u8>(reinterpret_cast<u8*>(v6) + 4810) + mem<u8>(reinterpret_cast<u8*>(v6) + 4811) )
    {
      v8 = mem<u16>(reinterpret_cast<u8*>(v6) + 4808);
      if ( a1 == mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v8 + 11)) )
      {
        v9 = mem<u8>(reinterpret_cast<u8*>(v6) + 4810);
        v10 = P(&v72[v3]);
        v11 = mem<u8>(reinterpret_cast<u8*>(v6) + 4811);
        mem<u16>(v10) = v8;
        ++v4;
        v3 += 4;
        v10[2] = v9;
        mem<u8>(reinterpret_cast<u8*>(v6) + 4811) = 0;
        v10[3] = v11;
        mem<u8>(reinterpret_cast<u8*>(v6) + 4810) = 0;
      }
    }
    v12 = mem<u8>(reinterpret_cast<u8*>(v6) + 4814);
    v13 = mem<u8>(reinterpret_cast<u8*>(v6) + 4815);
    v14 = P(v6 + 1);
    if ( v12 + v13 )
    {
      v15 = mem<u16>(reinterpret_cast<u8*>(v14) + 4808);
      if ( a1 == mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v15 + 11)) )
      {
        v16 = mem<u8>(reinterpret_cast<u8*>(v14) + 4810);
        v17 = P(&v72[v3]);
        v18 = mem<u8>(reinterpret_cast<u8*>(v14) + 4811);
        mem<u16>(v17) = v15;
        ++v4;
        v3 += 4;
        v17[2] = v16;
        mem<u8>(reinterpret_cast<u8*>(v14) + 4811) = 0;
        v17[3] = v18;
        mem<u8>(reinterpret_cast<u8*>(v14) + 4810) = 0;
      }
    }
    v6 = P(v14 + 1);
    ++v5;
    --v7;
  }
  while ( v7 );
  v19 = 0;
  v20 = 0;
  for ( i = 0; i <= 100; ++i )
  {
    v22 = P((u16*)v72);
    v23 = v4;
    if ( v4 > 0 )
    {
      do
      {
        if ( mem<u8>(reinterpret_cast<u8*>(v22) + 2) + mem<u8>(reinterpret_cast<u8*>(v22) + 3) )
        {
          v24 = mem<u16>(v22);
          if ( i == mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v24 + 12)) )
          {
            v25 = mem<u8>(reinterpret_cast<u8*>(v22) + 2);
            v26 = P(&v71[v20]);
            v27 = mem<u8>(reinterpret_cast<u8*>(v22) + 3);
            mem<u16>(v26) = v24;
            ++v19;
            v20 += 4;
            v26[2] = v25;
            mem<u8>(reinterpret_cast<u8*>(v22) + 3) = 0;
            v26[3] = v27;
            mem<u8>(reinterpret_cast<u8*>(v22) + 2) = 0;
          }
        }
        v22 += 2;
        --v23;
      }
      while ( v23 );
    }
  }
  v28 = P(&g_frameCount);
  v29 = 4 * v19;
  v30 = 0;
  v31 = 25;
  do
  {
    if ( mem<u8>(reinterpret_cast<u8*>(v28) + 4810) + mem<u8>(reinterpret_cast<u8*>(v28) + 4811) )
    {
      v32 = P(&v71[v29]);
      v33 = mem<u8>(reinterpret_cast<u8*>(v28) + 4810);
      mem<u16>(v32) = mem<u16>(reinterpret_cast<u8*>(v28) + 4808);
      ++v19;
      v34 = mem<u8>(reinterpret_cast<u8*>(v28) + 4811);
      v29 += 4;
      v32[2] = v33;
      v32[3] = v34;
    }
    v35 = mem<u8>(reinterpret_cast<u8*>(v28) + 4814);
    v36 = mem<u8>(reinterpret_cast<u8*>(v28) + 4815);
    v37 = P(v28 + 1);
    if ( v35 + v36 )
    {
      v38 = P(&v71[v29]);
      v39 = mem<u8>(reinterpret_cast<u8*>(v37) + 4810);
      mem<u16>(v38) = mem<u16>(reinterpret_cast<u8*>(v37) + 4808);
      ++v19;
      v40 = mem<u8>(reinterpret_cast<u8*>(v37) + 4811);
      v29 += 4;
      v38[2] = v39;
      v38[3] = v40;
    }
    v41 = mem<u8>(reinterpret_cast<u8*>(v37) + 4814);
    v42 = mem<u8>(reinterpret_cast<u8*>(v37) + 4815);
    v43 = P(v37 + 1);
    if ( v41 + v42 )
    {
      v44 = P(&v71[v29]);
      v45 = mem<u8>(reinterpret_cast<u8*>(v43) + 4810);
      mem<u16>(v44) = mem<u16>(reinterpret_cast<u8*>(v43) + 4808);
      ++v19;
      v46 = mem<u8>(reinterpret_cast<u8*>(v43) + 4811);
      v29 += 4;
      v44[2] = v45;
      v44[3] = v46;
    }
    v47 = mem<u8>(reinterpret_cast<u8*>(v43) + 4814);
    v48 = mem<u8>(reinterpret_cast<u8*>(v43) + 4815);
    v49 = P(v43 + 1);
    if ( v47 + v48 )
    {
      v50 = P(&v71[v29]);
      v51 = mem<u8>(reinterpret_cast<u8*>(v49) + 4810);
      mem<u16>(v50) = mem<u16>(reinterpret_cast<u8*>(v49) + 4808);
      ++v19;
      v52 = mem<u8>(reinterpret_cast<u8*>(v49) + 4811);
      v29 += 4;
      v50[2] = v51;
      v50[3] = v52;
    }
    v28 = P(v49 + 1);
    v30 += 3;
    --v31;
  }
  while ( v31 );
  result = gc_memset(P((s32)(gc<u8>(0x804A3328))), 0, 400);
  v54 = 0;
  if ( v19 > 0 )
  {
    if ( v19 > 8 )
    {
      v55 = P(v71);
      v56 = (u32)(v19 - 8 + 7) >> 3;
      do
      {
        v54 += 8;
        v57 = v55[2];
        mem<u16>(reinterpret_cast<u8*>(v2) + 4808) = P(mem<u16>(v55));
        v58 = v55[3];
        mem<u8>(reinterpret_cast<u8*>(v2) + 4810) = P(v57);
        v59 = at<u16>(v55, 4);
        mem<u8>(reinterpret_cast<u8*>(v2) + 4811) = P(v58);
        v60 = v55[6];
        mem<u16>(reinterpret_cast<u8*>(v2) + 4812) = P(v59);
        v59 = set_lobyte(v59, v55[7]);
        mem<u8>(reinterpret_cast<u8*>(v2) + 4814) = P(v60);
        v61 = at<u16>(v55, 8);
        mem<u8>(reinterpret_cast<u8*>(v2) + 4815) = P(v59);
        v59 = set_lobyte(v59, v55[10]);
        mem<u16>(reinterpret_cast<u8*>(v2) + 4816) = P(v61);
        v61 = set_lobyte(v61, v55[11]);
        mem<u8>(reinterpret_cast<u8*>(v2) + 4818) = P(v59);
        v62 = at<u16>(v55, 12);
        mem<u8>(reinterpret_cast<u8*>(v2) + 4819) = P(v61);
        v61 = set_lobyte(v61, v55[14]);
        mem<u16>(reinterpret_cast<u8*>(v2) + 4820) = P(v62);
        v62 = set_lobyte(v62, v55[15]);
        mem<u8>(reinterpret_cast<u8*>(v2) + 4822) = P(v61);
        v63 = at<u16>(v55, 16);
        mem<u8>(reinterpret_cast<u8*>(v2) + 4823) = P(v62);
        v62 = set_lobyte(v62, v55[18]);
        mem<u16>(reinterpret_cast<u8*>(v2) + 4824) = P(v63);
        v63 = set_lobyte(v63, v55[19]);
        mem<u8>(reinterpret_cast<u8*>(v2) + 4826) = P(v62);
        v64 = at<u16>(v55, 20);
        mem<u8>(reinterpret_cast<u8*>(v2) + 4827) = P(v63);
        v63 = set_lobyte(v63, v55[22]);
        mem<u16>(reinterpret_cast<u8*>(v2) + 4828) = P(v64);
        v64 = set_lobyte(v64, v55[23]);
        mem<u8>(reinterpret_cast<u8*>(v2) + 4830) = P(v63);
        v65 = at<u16>(v55, 24);
        mem<u8>(reinterpret_cast<u8*>(v2) + 4831) = P(v64);
        v64 = set_lobyte(v64, v55[26]);
        mem<u16>(reinterpret_cast<u8*>(v2) + 4832) = P(v65);
        v65 = set_lobyte(v65, v55[27]);
        mem<u8>(reinterpret_cast<u8*>(v2) + 4834) = P(v64);
        v66 = at<u16>(v55, 28);
        mem<u8>(reinterpret_cast<u8*>(v2) + 4835) = P(v65);
        v65 = set_lobyte(v65, v55[30]);
        mem<u16>(reinterpret_cast<u8*>(v2) + 4836) = P(v66);
        v66 = set_lobyte(v66, v55[31]);
        v55 += 32;
        mem<u8>(reinterpret_cast<u8*>(v2) + 4838) = P(v65);
        mem<u8>(reinterpret_cast<u8*>(v2) + 4839) = P(v66);
        v2 += 8;
        --v56;
      }
      while ( v56 );
    }
    result = (s32)&g_frameCount;
    v67 = P(&v71[4 * v54]);
    v68 = P(&(&g_frameCount)[v54]);
    v69 = v19 - v54;
    if ( v54 < v19 )
    {
      do
      {
        result = (u8)v67[2];
        mem<u16>(reinterpret_cast<u8*>(v68) + 4808) = P(mem<u16>(v67));
        v70 = v67[3];
        v67 += 4;
        mem<u8>(reinterpret_cast<u8*>(v68) + 4810) = P(result);
        *((u8*)v68++ + 4811) = v70;
        --v69;
      }
      while ( v69 );
    }
  }
  return result;
}

// 800D3EC0 b_sub_weapon_sort__Fi
s32 b_sub_weapon_sort(s32 a1) {
    alignas(8) u8 frame_[416] = {};  // original stack layout
    u8 (&v59)[200] = *reinterpret_cast<u8 (*)[200]>(frame_ + 8);
    u8 (&v60)[200] = *reinterpret_cast<u8 (*)[200]>(frame_ + 208);
    s32* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32* v6 = nullptr;
    s32 v7 = 0;
    s32 v8 = 0;
    char v9 = 0;
    u8* v10 = nullptr;
    char v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32* v14 = nullptr;
    s32 v15 = 0;
    char v16 = 0;
    u8* v17 = nullptr;
    char v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    s32 i = 0;
    u16* v22 = nullptr;
    s32 v23 = 0;
    s32 v24 = 0;
    char v25 = 0;
    u8* v26 = nullptr;
    char v27 = 0;
    s32* v28 = nullptr;
    s32 v29 = 0;
    s32 v30 = 0;
    s32 v31 = 0;
    u8* v32 = nullptr;
    char v33 = 0;
    char v34 = 0;
    s32 v35 = 0;
    s32 v36 = 0;
    s32* v37 = nullptr;
    u8* v38 = nullptr;
    char v39 = 0;
    char v40 = 0;
    s32 result = 0;
    s32 v42 = 0;
    u8* v43 = nullptr;
    u32 v44 = 0;
    char v45 = 0;
    char v46 = 0;
    s16 v47 = 0;
    char v48 = 0;
    s16 v49 = 0;
    s16 v50 = 0;
    s16 v51 = 0;
    s16 v52 = 0;
    s16 v53 = 0;
    s16 v54 = 0;
    u8* v55 = nullptr;
    s32* v56 = nullptr;
    s32 v57 = 0;
    char v58 = 0;

  gc_memset(P((s32)v60), 0, 200);
  gc_memset(P((s32)v59), 0, 200);
  v2 = P(&g_frameCount);
  v3 = 0;
  v4 = 0;
  v5 = 0;
  v6 = P(&g_frameCount);
  v7 = 25;
  do
  {
    if ( mem<u8>(reinterpret_cast<u8*>(v6) + 5690) + mem<u8>(reinterpret_cast<u8*>(v6) + 5691) )
    {
      v8 = mem<u16>(reinterpret_cast<u8*>(v6) + 5688);
      if ( a1 == mem<s16>(gc<u8>(0x80343868) + 2 * (18 * v8 + 9)) )
      {
        v9 = mem<u8>(reinterpret_cast<u8*>(v6) + 5690);
        v10 = P(&v60[v3]);
        v11 = mem<u8>(reinterpret_cast<u8*>(v6) + 5691);
        mem<u16>(v10) = v8;
        ++v4;
        v3 += 4;
        v10[2] = v9;
        mem<u8>(reinterpret_cast<u8*>(v6) + 5691) = 0;
        v10[3] = v11;
        mem<u8>(reinterpret_cast<u8*>(v6) + 5690) = 0;
      }
    }
    v12 = mem<u8>(reinterpret_cast<u8*>(v6) + 5694);
    v13 = mem<u8>(reinterpret_cast<u8*>(v6) + 5695);
    v14 = P(v6 + 1);
    if ( v12 + v13 )
    {
      v15 = mem<u16>(reinterpret_cast<u8*>(v14) + 5688);
      if ( a1 == mem<s16>(gc<u8>(0x80343868) + 2 * (18 * v15 + 9)) )
      {
        v16 = mem<u8>(reinterpret_cast<u8*>(v14) + 5690);
        v17 = P(&v60[v3]);
        v18 = mem<u8>(reinterpret_cast<u8*>(v14) + 5691);
        mem<u16>(v17) = v15;
        ++v4;
        v3 += 4;
        v17[2] = v16;
        mem<u8>(reinterpret_cast<u8*>(v14) + 5691) = 0;
        v17[3] = v18;
        mem<u8>(reinterpret_cast<u8*>(v14) + 5690) = 0;
      }
    }
    v6 = P(v14 + 1);
    ++v5;
    --v7;
  }
  while ( v7 );
  v19 = 0;
  v20 = 0;
  for ( i = 0; i <= 50; ++i )
  {
    v22 = P((u16*)v60);
    v23 = v4;
    if ( v4 > 0 )
    {
      do
      {
        if ( mem<u8>(reinterpret_cast<u8*>(v22) + 2) + mem<u8>(reinterpret_cast<u8*>(v22) + 3) )
        {
          v24 = mem<u16>(v22);
          if ( i == mem<s16>(gc<u8>(0x80343868) + 2 * (18 * v24 + 10)) )
          {
            v25 = mem<u8>(reinterpret_cast<u8*>(v22) + 2);
            v26 = P(&v59[v20]);
            v27 = mem<u8>(reinterpret_cast<u8*>(v22) + 3);
            mem<u16>(v26) = v24;
            ++v19;
            v20 += 4;
            v26[2] = v25;
            mem<u8>(reinterpret_cast<u8*>(v22) + 3) = 0;
            v26[3] = v27;
            mem<u8>(reinterpret_cast<u8*>(v22) + 2) = 0;
          }
        }
        v22 += 2;
        --v23;
      }
      while ( v23 );
    }
  }
  v28 = P(&g_frameCount);
  v29 = 4 * v19;
  v30 = 0;
  v31 = 25;
  do
  {
    if ( mem<u8>(reinterpret_cast<u8*>(v28) + 5690) + mem<u8>(reinterpret_cast<u8*>(v28) + 5691) )
    {
      v32 = P(&v59[v29]);
      v33 = mem<u8>(reinterpret_cast<u8*>(v28) + 5690);
      mem<u16>(v32) = mem<u16>(reinterpret_cast<u8*>(v28) + 5688);
      ++v19;
      v34 = mem<u8>(reinterpret_cast<u8*>(v28) + 5691);
      v29 += 4;
      v32[2] = v33;
      v32[3] = v34;
    }
    v35 = mem<u8>(reinterpret_cast<u8*>(v28) + 5694);
    v36 = mem<u8>(reinterpret_cast<u8*>(v28) + 5695);
    v37 = P(v28 + 1);
    if ( v35 + v36 )
    {
      v38 = P(&v59[v29]);
      v39 = mem<u8>(reinterpret_cast<u8*>(v37) + 5690);
      mem<u16>(v38) = mem<u16>(reinterpret_cast<u8*>(v37) + 5688);
      ++v19;
      v40 = mem<u8>(reinterpret_cast<u8*>(v37) + 5691);
      v29 += 4;
      v38[2] = v39;
      v38[3] = v40;
    }
    v28 = P(v37 + 1);
    ++v30;
    --v31;
  }
  while ( v31 );
  result = gc_memset(P((s32)(gc<u8>(0x804A3698))), 0, 200);
  v42 = 0;
  if ( v19 > 0 )
  {
    if ( v19 > 8 )
    {
      v43 = P(v59);
      v44 = (u32)(v19 - 8 + 7) >> 3;
      do
      {
        v42 += 8;
        v45 = v43[2];
        mem<u16>(reinterpret_cast<u8*>(v2) + 5688) = P(mem<u16>(v43));
        v46 = v43[3];
        mem<u8>(reinterpret_cast<u8*>(v2) + 5690) = P(v45);
        v47 = at<u16>(v43, 4);
        mem<u8>(reinterpret_cast<u8*>(v2) + 5691) = P(v46);
        v48 = v43[6];
        mem<u16>(reinterpret_cast<u8*>(v2) + 5692) = P(v47);
        v47 = set_lobyte(v47, v43[7]);
        mem<u8>(reinterpret_cast<u8*>(v2) + 5694) = P(v48);
        v49 = at<u16>(v43, 8);
        mem<u8>(reinterpret_cast<u8*>(v2) + 5695) = P(v47);
        v47 = set_lobyte(v47, v43[10]);
        mem<u16>(reinterpret_cast<u8*>(v2) + 5696) = P(v49);
        v49 = set_lobyte(v49, v43[11]);
        mem<u8>(reinterpret_cast<u8*>(v2) + 5698) = P(v47);
        v50 = at<u16>(v43, 12);
        mem<u8>(reinterpret_cast<u8*>(v2) + 5699) = P(v49);
        v49 = set_lobyte(v49, v43[14]);
        mem<u16>(reinterpret_cast<u8*>(v2) + 5700) = P(v50);
        v50 = set_lobyte(v50, v43[15]);
        mem<u8>(reinterpret_cast<u8*>(v2) + 5702) = P(v49);
        v51 = at<u16>(v43, 16);
        mem<u8>(reinterpret_cast<u8*>(v2) + 5703) = P(v50);
        v50 = set_lobyte(v50, v43[18]);
        mem<u16>(reinterpret_cast<u8*>(v2) + 5704) = P(v51);
        v51 = set_lobyte(v51, v43[19]);
        mem<u8>(reinterpret_cast<u8*>(v2) + 5706) = P(v50);
        v52 = at<u16>(v43, 20);
        mem<u8>(reinterpret_cast<u8*>(v2) + 5707) = P(v51);
        v51 = set_lobyte(v51, v43[22]);
        mem<u16>(reinterpret_cast<u8*>(v2) + 5708) = P(v52);
        v52 = set_lobyte(v52, v43[23]);
        mem<u8>(reinterpret_cast<u8*>(v2) + 5710) = P(v51);
        v53 = at<u16>(v43, 24);
        mem<u8>(reinterpret_cast<u8*>(v2) + 5711) = P(v52);
        v52 = set_lobyte(v52, v43[26]);
        mem<u16>(reinterpret_cast<u8*>(v2) + 5712) = P(v53);
        v53 = set_lobyte(v53, v43[27]);
        mem<u8>(reinterpret_cast<u8*>(v2) + 5714) = P(v52);
        v54 = at<u16>(v43, 28);
        mem<u8>(reinterpret_cast<u8*>(v2) + 5715) = P(v53);
        v53 = set_lobyte(v53, v43[30]);
        mem<u16>(reinterpret_cast<u8*>(v2) + 5716) = P(v54);
        v54 = set_lobyte(v54, v43[31]);
        v43 += 32;
        mem<u8>(reinterpret_cast<u8*>(v2) + 5718) = P(v53);
        mem<u8>(reinterpret_cast<u8*>(v2) + 5719) = P(v54);
        v2 += 8;
        --v44;
      }
      while ( v44 );
    }
    result = (s32)&g_frameCount;
    v55 = P(&v59[4 * v42]);
    v56 = P(&(&g_frameCount)[v42]);
    v57 = v19 - v42;
    if ( v42 < v19 )
    {
      do
      {
        result = (u8)v55[2];
        mem<u16>(reinterpret_cast<u8*>(v56) + 5688) = P(mem<u16>(v55));
        v58 = v55[3];
        v55 += 4;
        mem<u8>(reinterpret_cast<u8*>(v56) + 5690) = P(result);
        *((u8*)v56++ + 5691) = v58;
        --v57;
      }
      while ( v57 );
    }
  }
  return result;
}

// 800D4288 b_weapon_sort__Fi
s32 b_weapon_sort(s32 a1) {
    alignas(8) u8 frame_[976] = {};  // original stack layout
    u8 (&v71)[480] = *reinterpret_cast<u8 (*)[480]>(frame_ + 8);
    u8 (&v72)[480] = *reinterpret_cast<u8 (*)[480]>(frame_ + 488);
    s32* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32* v6 = nullptr;
    s32 v7 = 0;
    s32 v8 = 0;
    char v9 = 0;
    u8* v10 = nullptr;
    char v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32* v14 = nullptr;
    s32 v15 = 0;
    char v16 = 0;
    u8* v17 = nullptr;
    char v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    s32 i = 0;
    u16* v22 = nullptr;
    s32 v23 = 0;
    s32 v24 = 0;
    char v25 = 0;
    u8* v26 = nullptr;
    char v27 = 0;
    s32* v28 = nullptr;
    s32 v29 = 0;
    s32 v30 = 0;
    s32 v31 = 0;
    u8* v32 = nullptr;
    char v33 = 0;
    char v34 = 0;
    s32 v35 = 0;
    s32 v36 = 0;
    s32* v37 = nullptr;
    u8* v38 = nullptr;
    char v39 = 0;
    char v40 = 0;
    s32 v41 = 0;
    s32 v42 = 0;
    s32* v43 = nullptr;
    u8* v44 = nullptr;
    char v45 = 0;
    char v46 = 0;
    s32 v47 = 0;
    s32 v48 = 0;
    s32* v49 = nullptr;
    u8* v50 = nullptr;
    char v51 = 0;
    char v52 = 0;
    s32 result = 0;
    s32 v54 = 0;
    u8* v55 = nullptr;
    u32 v56 = 0;
    char v57 = 0;
    char v58 = 0;
    s16 v59 = 0;
    char v60 = 0;
    s16 v61 = 0;
    s16 v62 = 0;
    s16 v63 = 0;
    s16 v64 = 0;
    s16 v65 = 0;
    s16 v66 = 0;
    u8* v67 = nullptr;
    s32* v68 = nullptr;
    s32 v69 = 0;
    char v70 = 0;

  gc_memset(P((s32)v72), 0, 480);
  gc_memset(P((s32)v71), 0, 480);
  v2 = P(&g_frameCount);
  v3 = 0;
  v4 = 0;
  v5 = 0;
  v6 = P(&g_frameCount);
  v7 = 60;
  do
  {
    if ( mem<u8>(reinterpret_cast<u8*>(v6) + 5210) + mem<u8>(reinterpret_cast<u8*>(v6) + 5211) )
    {
      v8 = mem<u16>(reinterpret_cast<u8*>(v6) + 5208);
      if ( a1 == mem<u16>((gc<u8>(0x80345508)) + 2 * (22 * v8 + 9)) )
      {
        v9 = mem<u8>(reinterpret_cast<u8*>(v6) + 5210);
        v10 = P(&v72[v3]);
        v11 = mem<u8>(reinterpret_cast<u8*>(v6) + 5211);
        mem<u16>(v10) = v8;
        ++v4;
        v3 += 4;
        v10[2] = v9;
        mem<u8>(reinterpret_cast<u8*>(v6) + 5211) = 0;
        v10[3] = v11;
        mem<u8>(reinterpret_cast<u8*>(v6) + 5210) = 0;
      }
    }
    v12 = mem<u8>(reinterpret_cast<u8*>(v6) + 5214);
    v13 = mem<u8>(reinterpret_cast<u8*>(v6) + 5215);
    v14 = P(v6 + 1);
    if ( v12 + v13 )
    {
      v15 = mem<u16>(reinterpret_cast<u8*>(v14) + 5208);
      if ( a1 == mem<u16>((gc<u8>(0x80345508)) + 2 * (22 * v15 + 9)) )
      {
        v16 = mem<u8>(reinterpret_cast<u8*>(v14) + 5210);
        v17 = P(&v72[v3]);
        v18 = mem<u8>(reinterpret_cast<u8*>(v14) + 5211);
        mem<u16>(v17) = v15;
        ++v4;
        v3 += 4;
        v17[2] = v16;
        mem<u8>(reinterpret_cast<u8*>(v14) + 5211) = 0;
        v17[3] = v18;
        mem<u8>(reinterpret_cast<u8*>(v14) + 5210) = 0;
      }
    }
    v6 = P(v14 + 1);
    ++v5;
    --v7;
  }
  while ( v7 );
  v19 = 0;
  v20 = 0;
  for ( i = 0; i <= 120; ++i )
  {
    v22 = P((u16*)v72);
    v23 = v4;
    if ( v4 > 0 )
    {
      do
      {
        if ( mem<u8>(reinterpret_cast<u8*>(v22) + 2) + mem<u8>(reinterpret_cast<u8*>(v22) + 3) )
        {
          v24 = mem<u16>(v22);
          if ( i == mem<u16>((gc<u8>(0x80345508)) + 2 * (22 * v24 + 10)) )
          {
            v25 = mem<u8>(reinterpret_cast<u8*>(v22) + 2);
            v26 = P(&v71[v20]);
            v27 = mem<u8>(reinterpret_cast<u8*>(v22) + 3);
            mem<u16>(v26) = v24;
            ++v19;
            v20 += 4;
            v26[2] = v25;
            mem<u8>(reinterpret_cast<u8*>(v22) + 3) = 0;
            v26[3] = v27;
            mem<u8>(reinterpret_cast<u8*>(v22) + 2) = 0;
          }
        }
        v22 += 2;
        --v23;
      }
      while ( v23 );
    }
  }
  v28 = P(&g_frameCount);
  v29 = 4 * v19;
  v30 = 0;
  v31 = 30;
  do
  {
    if ( mem<u8>(reinterpret_cast<u8*>(v28) + 5210) + mem<u8>(reinterpret_cast<u8*>(v28) + 5211) )
    {
      v32 = P(&v71[v29]);
      v33 = mem<u8>(reinterpret_cast<u8*>(v28) + 5210);
      mem<u16>(v32) = mem<u16>(reinterpret_cast<u8*>(v28) + 5208);
      ++v19;
      v34 = mem<u8>(reinterpret_cast<u8*>(v28) + 5211);
      v29 += 4;
      v32[2] = v33;
      v32[3] = v34;
    }
    v35 = mem<u8>(reinterpret_cast<u8*>(v28) + 5214);
    v36 = mem<u8>(reinterpret_cast<u8*>(v28) + 5215);
    v37 = P(v28 + 1);
    if ( v35 + v36 )
    {
      v38 = P(&v71[v29]);
      v39 = mem<u8>(reinterpret_cast<u8*>(v37) + 5210);
      mem<u16>(v38) = mem<u16>(reinterpret_cast<u8*>(v37) + 5208);
      ++v19;
      v40 = mem<u8>(reinterpret_cast<u8*>(v37) + 5211);
      v29 += 4;
      v38[2] = v39;
      v38[3] = v40;
    }
    v41 = mem<u8>(reinterpret_cast<u8*>(v37) + 5214);
    v42 = mem<u8>(reinterpret_cast<u8*>(v37) + 5215);
    v43 = P(v37 + 1);
    if ( v41 + v42 )
    {
      v44 = P(&v71[v29]);
      v45 = mem<u8>(reinterpret_cast<u8*>(v43) + 5210);
      mem<u16>(v44) = mem<u16>(reinterpret_cast<u8*>(v43) + 5208);
      ++v19;
      v46 = mem<u8>(reinterpret_cast<u8*>(v43) + 5211);
      v29 += 4;
      v44[2] = v45;
      v44[3] = v46;
    }
    v47 = mem<u8>(reinterpret_cast<u8*>(v43) + 5214);
    v48 = mem<u8>(reinterpret_cast<u8*>(v43) + 5215);
    v49 = P(v43 + 1);
    if ( v47 + v48 )
    {
      v50 = P(&v71[v29]);
      v51 = mem<u8>(reinterpret_cast<u8*>(v49) + 5210);
      mem<u16>(v50) = mem<u16>(reinterpret_cast<u8*>(v49) + 5208);
      ++v19;
      v52 = mem<u8>(reinterpret_cast<u8*>(v49) + 5211);
      v29 += 4;
      v50[2] = v51;
      v50[3] = v52;
    }
    v28 = P(v49 + 1);
    v30 += 3;
    --v31;
  }
  while ( v31 );
  result = gc_memset(P((s32)(gc<u8>(0x804A34B8))), 0, 480);
  v54 = 0;
  if ( v19 > 0 )
  {
    if ( v19 > 8 )
    {
      v55 = P(v71);
      v56 = (u32)(v19 - 8 + 7) >> 3;
      do
      {
        v54 += 8;
        v57 = v55[2];
        mem<u16>(reinterpret_cast<u8*>(v2) + 5208) = P(mem<u16>(v55));
        v58 = v55[3];
        mem<u8>(reinterpret_cast<u8*>(v2) + 5210) = P(v57);
        v59 = at<u16>(v55, 4);
        mem<u8>(reinterpret_cast<u8*>(v2) + 5211) = P(v58);
        v60 = v55[6];
        mem<u16>(reinterpret_cast<u8*>(v2) + 5212) = P(v59);
        v59 = set_lobyte(v59, v55[7]);
        mem<u8>(reinterpret_cast<u8*>(v2) + 5214) = P(v60);
        v61 = at<u16>(v55, 8);
        mem<u8>(reinterpret_cast<u8*>(v2) + 5215) = P(v59);
        v59 = set_lobyte(v59, v55[10]);
        mem<u16>(reinterpret_cast<u8*>(v2) + 5216) = P(v61);
        v61 = set_lobyte(v61, v55[11]);
        mem<u8>(reinterpret_cast<u8*>(v2) + 5218) = P(v59);
        v62 = at<u16>(v55, 12);
        mem<u8>(reinterpret_cast<u8*>(v2) + 5219) = P(v61);
        v61 = set_lobyte(v61, v55[14]);
        mem<u16>(reinterpret_cast<u8*>(v2) + 5220) = P(v62);
        v62 = set_lobyte(v62, v55[15]);
        mem<u8>(reinterpret_cast<u8*>(v2) + 5222) = P(v61);
        v63 = at<u16>(v55, 16);
        mem<u8>(reinterpret_cast<u8*>(v2) + 5223) = P(v62);
        v62 = set_lobyte(v62, v55[18]);
        mem<u16>(reinterpret_cast<u8*>(v2) + 5224) = P(v63);
        v63 = set_lobyte(v63, v55[19]);
        mem<u8>(reinterpret_cast<u8*>(v2) + 5226) = P(v62);
        v64 = at<u16>(v55, 20);
        mem<u8>(reinterpret_cast<u8*>(v2) + 5227) = P(v63);
        v63 = set_lobyte(v63, v55[22]);
        mem<u16>(reinterpret_cast<u8*>(v2) + 5228) = P(v64);
        v64 = set_lobyte(v64, v55[23]);
        mem<u8>(reinterpret_cast<u8*>(v2) + 5230) = P(v63);
        v65 = at<u16>(v55, 24);
        mem<u8>(reinterpret_cast<u8*>(v2) + 5231) = P(v64);
        v64 = set_lobyte(v64, v55[26]);
        mem<u16>(reinterpret_cast<u8*>(v2) + 5232) = P(v65);
        v65 = set_lobyte(v65, v55[27]);
        mem<u8>(reinterpret_cast<u8*>(v2) + 5234) = P(v64);
        v66 = at<u16>(v55, 28);
        mem<u8>(reinterpret_cast<u8*>(v2) + 5235) = P(v65);
        v65 = set_lobyte(v65, v55[30]);
        mem<u16>(reinterpret_cast<u8*>(v2) + 5236) = P(v66);
        v66 = set_lobyte(v66, v55[31]);
        v55 += 32;
        mem<u8>(reinterpret_cast<u8*>(v2) + 5238) = P(v65);
        mem<u8>(reinterpret_cast<u8*>(v2) + 5239) = P(v66);
        v2 += 8;
        --v56;
      }
      while ( v56 );
    }
    result = (s32)&g_frameCount;
    v67 = P(&v71[4 * v54]);
    v68 = P(&(&g_frameCount)[v54]);
    v69 = v19 - v54;
    if ( v54 < v19 )
    {
      do
      {
        result = (u8)v67[2];
        mem<u16>(reinterpret_cast<u8*>(v68) + 5208) = P(mem<u16>(v67));
        v70 = v67[3];
        v67 += 4;
        mem<u8>(reinterpret_cast<u8*>(v68) + 5210) = P(result);
        *((u8*)v68++ + 5211) = v70;
        --v69;
      }
      while ( v69 );
    }
  }
  return result;
}

// 800D46C8 b_item_sort__Fi
s32 b_item_sort(s32 a1) {
    alignas(8) u8 frame_[272] = {};  // original stack layout
    u8 (&v76)[128] = *reinterpret_cast<u8 (*)[128]>(frame_ + 8);
    u8 (&v77)[128] = *reinterpret_cast<u8 (*)[128]>(frame_ + 136);
    s32 v2 = 0;
    s32* v3 = nullptr;
    s32* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    s32* v7 = nullptr;
    s32 v8 = 0;
    s32* v9 = nullptr;
    s32 v10 = 0;
    s32* v11 = nullptr;
    s32* v12 = nullptr;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    char v18 = 0;
    u8* v19 = nullptr;
    char v20 = 0;
    s32 v21 = 0;
    s32* v22 = nullptr;
    s32 v23 = 0;
    char v24 = 0;
    u8* v25 = nullptr;
    char v26 = 0;
    s32 v27 = 0;
    s32 v28 = 0;
    s32 i = 0;
    u16* v30 = nullptr;
    s32 v31 = 0;
    s32 v32 = 0;
    char v33 = 0;
    u8* v34 = nullptr;
    char v35 = 0;
    s32* v36 = nullptr;
    s32 v37 = 0;
    s32 v38 = 0;
    s32 v39 = 0;
    u8* v40 = nullptr;
    char v41 = 0;
    char v42 = 0;
    s32 v43 = 0;
    s32* v44 = nullptr;
    u8* v45 = nullptr;
    char v46 = 0;
    char v47 = 0;
    s32 v48 = 0;
    s32* v49 = nullptr;
    u8* v50 = nullptr;
    char v51 = 0;
    char v52 = 0;
    s32 v53 = 0;
    s32* v54 = nullptr;
    u8* v55 = nullptr;
    char v56 = 0;
    char v57 = 0;
    s32 result = 0;
    s32 v59 = 0;
    u8* v60 = nullptr;
    u32 v61 = 0;
    char v62 = 0;
    char v63 = 0;
    s16 v64 = 0;
    char v65 = 0;
    s16 v66 = 0;
    s16 v67 = 0;
    s16 v68 = 0;
    s16 v69 = 0;
    s16 v70 = 0;
    s16 v71 = 0;
    u8* v72 = nullptr;
    s32* v73 = nullptr;
    s32 v74 = 0;
    char v75 = 0;

  gc_memset(P((s32)v77), 0, 128);
  gc_memset(P((s32)v76), 0, 128);
  v2 = 0;
  v3 = P(&g_frameCount);
  v4 = P(&g_frameCount);
  v5 = 8;
  do
  {
    if ( mem<u8>(reinterpret_cast<u8*>(v4) + 4682) && !mem<u16>(reinterpret_cast<u8*>(v4) + 4680) )
      mem<u8>(reinterpret_cast<u8*>(v4) + 4682) = 0;
    v6 = mem<u8>(reinterpret_cast<u8*>(v4) + 4686);
    v7 = P(v4 + 1);
    if ( v6 && !mem<u16>(reinterpret_cast<u8*>(v7) + 4680) )
      mem<u8>(reinterpret_cast<u8*>(v7) + 4682) = 0;
    v8 = mem<u8>(reinterpret_cast<u8*>(v7) + 4686);
    v9 = P(v7 + 1);
    if ( v8 && !mem<u16>(reinterpret_cast<u8*>(v9) + 4680) )
      mem<u8>(reinterpret_cast<u8*>(v9) + 4682) = 0;
    v10 = mem<u8>(reinterpret_cast<u8*>(v9) + 4686);
    v11 = P(v9 + 1);
    if ( v10 && !mem<u16>(reinterpret_cast<u8*>(v11) + 4680) )
      mem<u8>(reinterpret_cast<u8*>(v11) + 4682) = 0;
    v4 = P(v11 + 1);
    v2 += 3;
    --v5;
  }
  while ( v5 );
  v12 = P(&g_frameCount);
  v13 = 0;
  v14 = 0;
  v15 = 0;
  v16 = 16;
  do
  {
    if ( mem<u8>(reinterpret_cast<u8*>(v12) + 4682) )
    {
      v17 = mem<u16>(reinterpret_cast<u8*>(v12) + 4680);
      if ( a1 == mem<s16>(gc<u8>(0x803263E8) + 2 * (18 * v17 + 9)) )
      {
        v18 = mem<u8>(reinterpret_cast<u8*>(v12) + 4682);
        v19 = P(&v77[v14]);
        v20 = mem<u8>(reinterpret_cast<u8*>(v12) + 4683);
        mem<u16>(v19) = v17;
        ++v13;
        v14 += 4;
        v19[2] = v18;
        v19[3] = v20;
        mem<u8>(reinterpret_cast<u8*>(v12) + 4682) = 0;
      }
    }
    v21 = mem<u8>(reinterpret_cast<u8*>(v12) + 4686);
    v22 = P(v12 + 1);
    if ( v21 )
    {
      v23 = mem<u16>(reinterpret_cast<u8*>(v22) + 4680);
      if ( a1 == mem<s16>(gc<u8>(0x803263E8) + 2 * (18 * v23 + 9)) )
      {
        v24 = mem<u8>(reinterpret_cast<u8*>(v22) + 4682);
        v25 = P(&v77[v14]);
        v26 = mem<u8>(reinterpret_cast<u8*>(v22) + 4683);
        mem<u16>(v25) = v23;
        ++v13;
        v14 += 4;
        v25[2] = v24;
        v25[3] = v26;
        mem<u8>(reinterpret_cast<u8*>(v22) + 4682) = 0;
      }
    }
    v12 = P(v22 + 1);
    ++v15;
    --v16;
  }
  while ( v16 );
  v27 = 0;
  v28 = 0;
  for ( i = 0; i <= 32; ++i )
  {
    v30 = P((u16*)v77);
    v31 = v13;
    if ( v13 > 0 )
    {
      do
      {
        if ( mem<u8>(reinterpret_cast<u8*>(v30) + 2) )
        {
          v32 = mem<u16>(v30);
          if ( i == mem<s16>(gc<u8>(0x803263E8) + 2 * (18 * v32 + 10)) )
          {
            v33 = mem<u8>(reinterpret_cast<u8*>(v30) + 2);
            v34 = P(&v76[v28]);
            v35 = mem<u8>(reinterpret_cast<u8*>(v30) + 3);
            mem<u16>(v34) = v32;
            ++v27;
            v28 += 4;
            v34[2] = v33;
            v34[3] = v35;
            mem<u8>(reinterpret_cast<u8*>(v30) + 2) = 0;
          }
        }
        v30 += 2;
        --v31;
      }
      while ( v31 );
    }
  }
  v36 = P(&g_frameCount);
  v37 = 4 * v27;
  v38 = 0;
  v39 = 8;
  do
  {
    if ( mem<u8>(reinterpret_cast<u8*>(v36) + 4682) )
    {
      v40 = P(&v76[v37]);
      v41 = mem<u8>(reinterpret_cast<u8*>(v36) + 4682);
      mem<u16>(v40) = mem<u16>(reinterpret_cast<u8*>(v36) + 4680);
      ++v27;
      v42 = mem<u8>(reinterpret_cast<u8*>(v36) + 4683);
      v37 += 4;
      v40[2] = v41;
      v40[3] = v42;
    }
    v43 = mem<u8>(reinterpret_cast<u8*>(v36) + 4686);
    v44 = P(v36 + 1);
    if ( v43 )
    {
      v45 = P(&v76[v37]);
      v46 = mem<u8>(reinterpret_cast<u8*>(v44) + 4682);
      mem<u16>(v45) = mem<u16>(reinterpret_cast<u8*>(v44) + 4680);
      ++v27;
      v47 = mem<u8>(reinterpret_cast<u8*>(v44) + 4683);
      v37 += 4;
      v45[2] = v46;
      v45[3] = v47;
    }
    v48 = mem<u8>(reinterpret_cast<u8*>(v44) + 4686);
    v49 = P(v44 + 1);
    if ( v48 )
    {
      v50 = P(&v76[v37]);
      v51 = mem<u8>(reinterpret_cast<u8*>(v49) + 4682);
      mem<u16>(v50) = mem<u16>(reinterpret_cast<u8*>(v49) + 4680);
      ++v27;
      v52 = mem<u8>(reinterpret_cast<u8*>(v49) + 4683);
      v37 += 4;
      v50[2] = v51;
      v50[3] = v52;
    }
    v53 = mem<u8>(reinterpret_cast<u8*>(v49) + 4686);
    v54 = P(v49 + 1);
    if ( v53 )
    {
      v55 = P(&v76[v37]);
      v56 = mem<u8>(reinterpret_cast<u8*>(v54) + 4682);
      mem<u16>(v55) = mem<u16>(reinterpret_cast<u8*>(v54) + 4680);
      ++v27;
      v57 = mem<u8>(reinterpret_cast<u8*>(v54) + 4683);
      v37 += 4;
      v55[2] = v56;
      v55[3] = v57;
    }
    v36 = P(v54 + 1);
    v38 += 3;
    --v39;
  }
  while ( v39 );
  result = gc_memset(P((s32)(gc<u8>(0x804A32A8))), 0, 128);
  v59 = 0;
  if ( v27 > 0 )
  {
    if ( v27 > 8 )
    {
      v60 = P(v76);
      v61 = (u32)(v27 - 8 + 7) >> 3;
      do
      {
        v59 += 8;
        v62 = v60[2];
        mem<u16>(reinterpret_cast<u8*>(v3) + 4680) = P(mem<u16>(v60));
        v63 = v60[3];
        mem<u8>(reinterpret_cast<u8*>(v3) + 4682) = P(v62);
        v64 = at<u16>(v60, 4);
        mem<u8>(reinterpret_cast<u8*>(v3) + 4683) = P(v63);
        v65 = v60[6];
        mem<u16>(reinterpret_cast<u8*>(v3) + 4684) = P(v64);
        v64 = set_lobyte(v64, v60[7]);
        mem<u8>(reinterpret_cast<u8*>(v3) + 4686) = P(v65);
        v66 = at<u16>(v60, 8);
        mem<u8>(reinterpret_cast<u8*>(v3) + 4687) = P(v64);
        v64 = set_lobyte(v64, v60[10]);
        mem<u16>(reinterpret_cast<u8*>(v3) + 4688) = P(v66);
        v66 = set_lobyte(v66, v60[11]);
        mem<u8>(reinterpret_cast<u8*>(v3) + 4690) = P(v64);
        v67 = at<u16>(v60, 12);
        mem<u8>(reinterpret_cast<u8*>(v3) + 4691) = P(v66);
        v66 = set_lobyte(v66, v60[14]);
        mem<u16>(reinterpret_cast<u8*>(v3) + 4692) = P(v67);
        v67 = set_lobyte(v67, v60[15]);
        mem<u8>(reinterpret_cast<u8*>(v3) + 4694) = P(v66);
        v68 = at<u16>(v60, 16);
        mem<u8>(reinterpret_cast<u8*>(v3) + 4695) = P(v67);
        v67 = set_lobyte(v67, v60[18]);
        mem<u16>(reinterpret_cast<u8*>(v3) + 4696) = P(v68);
        v68 = set_lobyte(v68, v60[19]);
        mem<u8>(reinterpret_cast<u8*>(v3) + 4698) = P(v67);
        v69 = at<u16>(v60, 20);
        mem<u8>(reinterpret_cast<u8*>(v3) + 4699) = P(v68);
        v68 = set_lobyte(v68, v60[22]);
        mem<u16>(reinterpret_cast<u8*>(v3) + 4700) = P(v69);
        v69 = set_lobyte(v69, v60[23]);
        mem<u8>(reinterpret_cast<u8*>(v3) + 4702) = P(v68);
        v70 = at<u16>(v60, 24);
        mem<u8>(reinterpret_cast<u8*>(v3) + 4703) = P(v69);
        v69 = set_lobyte(v69, v60[26]);
        mem<u16>(reinterpret_cast<u8*>(v3) + 4704) = P(v70);
        v70 = set_lobyte(v70, v60[27]);
        mem<u8>(reinterpret_cast<u8*>(v3) + 4706) = P(v69);
        v71 = at<u16>(v60, 28);
        mem<u8>(reinterpret_cast<u8*>(v3) + 4707) = P(v70);
        v70 = set_lobyte(v70, v60[30]);
        mem<u16>(reinterpret_cast<u8*>(v3) + 4708) = P(v71);
        v71 = set_lobyte(v71, v60[31]);
        v60 += 32;
        mem<u8>(reinterpret_cast<u8*>(v3) + 4710) = P(v70);
        mem<u8>(reinterpret_cast<u8*>(v3) + 4711) = P(v71);
        v3 += 8;
        --v61;
      }
      while ( v61 );
    }
    result = (s32)&g_frameCount;
    v72 = P(&v76[4 * v59]);
    v73 = P(&(&g_frameCount)[v59]);
    v74 = v27 - v59;
    if ( v59 < v27 )
    {
      do
      {
        result = (u8)v72[2];
        mem<u16>(reinterpret_cast<u8*>(v73) + 4680) = P(mem<u16>(v72));
        v75 = v72[3];
        v72 += 4;
        mem<u8>(reinterpret_cast<u8*>(v73) + 4682) = P(result);
        *((u8*)v73++ + 4683) = v75;
        --v74;
      }
      while ( v74 );
    }
  }
  return result;
}

// 800D4B7C b_item_check__Fv
s32 b_item_check() {
    s32* v0 = nullptr;
    s32 v1 = 0;
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32* v5 = nullptr;
    s32 v6 = 0;
    s32* v7 = nullptr;
    s32 v8 = 0;
    s32* v9 = nullptr;

  v0 = P(&g_frameCount);
  v1 = 0;
  result = 0;
  v3 = 8;
  do
  {
    if ( mem<u8>(reinterpret_cast<u8*>(v0) + 4682) && !mem<u16>(reinterpret_cast<u8*>(v0) + 4680) )
      mem<u8>(reinterpret_cast<u8*>(v0) + 4682) = 0;
    v4 = mem<u8>(reinterpret_cast<u8*>(v0) + 4686);
    v5 = P(v0 + 1);
    if ( v4 && !mem<u16>(reinterpret_cast<u8*>(v5) + 4680) )
      mem<u8>(reinterpret_cast<u8*>(v5) + 4682) = 0;
    v6 = mem<u8>(reinterpret_cast<u8*>(v5) + 4686);
    v7 = P(v5 + 1);
    if ( v6 && !mem<u16>(reinterpret_cast<u8*>(v7) + 4680) )
      mem<u8>(reinterpret_cast<u8*>(v7) + 4682) = 0;
    v8 = mem<u8>(reinterpret_cast<u8*>(v7) + 4686);
    v9 = P(v7 + 1);
    if ( v8 )
    {
      if ( !mem<u16>(reinterpret_cast<u8*>(v9) + 4680) )
        mem<u8>(reinterpret_cast<u8*>(v9) + 4682) = 0;
    }
    v0 = P(v9 + 1);
    v1 += 3;
    --v3;
  }
  while ( v3 );
  return result;
}

// 800D4C20 ctrl_cursor__FP8B_CURSORii
s32 ctrl_cursor(u8* a1, s32 a2, s32 a3) {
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
  if ( a2 )
  {
    if ( (g_pad[0].repeat & 1) != 0 || mem<u32>(G<s32>(0x805ABDF8) + 1940964) )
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
    else if ( (g_pad[0].repeat & 2) != 0 || mem<u32>(G<s32>(0x805ABDF8) + 1940968) )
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

// 800D4E7C b_get_sub_wep_nedan__Fi
s32 b_get_sub_wep_nedan(s32 a1) {
    u16* v1 = nullptr;

  v1 = P((gc<u8>(0x80343868) + 2 * (18 * a1)));
  if ( (mem<u16>(v1 + (8)) & 4) != 0 )
    return -1;
  else
    return mem<u32>(reinterpret_cast<u8*>(v1) + 12);
}

// 800D4EA8 b_get_wep_nedan__Fi
s32 b_get_wep_nedan(s32 a1) {
    char* v1 = nullptr;

  v1 = P((char*)(gc<u8>(0x80345508)) + 44 * a1);
  if ( (mem<u16>(reinterpret_cast<u8*>(v1) + 16) & 4) != 0 )
    return -1;
  else
    return mem<u32>(reinterpret_cast<u8*>(v1) + 12);
}

// 800D4ED4 b_get_fm_nedan__Fi
s32 b_get_fm_nedan(s32 a1) {
    u16* v1 = nullptr;

  v1 = P((gc<u8>(0x80324510) + 2 * (42 * a1)));
  if ( (mem<u16>(v1 + (10)) & 4) != 0 )
    return -1;
  else
    return mem<u32>(reinterpret_cast<u8*>(v1) + 16);
}

// 800D4F00 b_get_item_nedan__Fi
s32 b_get_item_nedan(s32 a1) {
    u16* v1 = nullptr;

  v1 = P((gc<u8>(0x803263E8) + 2 * (18 * a1)));
  if ( (mem<u16>(v1 + (8)) & 4) != 0 )
    return -1;
  else
    return mem<u32>(reinterpret_cast<u8*>(v1) + 12);
}

// 800D4F2C b_set_item_caption_string__Fi
s32 b_set_item_caption_string(s32 a1) {
    s32 v1 = 0;
    u16* v2 = nullptr;
    u16* v3 = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;
    u16 v6 = 0;

  v1 = 18 * a1;
  v2 = P((gc<u8>(0x803263E8) + 2 * (18 * a1)));
  if ( mem<u16>(v2 + (15)) == 9 )
  {
LABEL_11:
    set_string_dic(0, 10, 3);
    goto LABEL_12;
  }
  if ( mem<u16>(v2 + (15)) >= 9u )
  {
    if ( mem<u16>(v2 + (15)) < 0xBu )
    {
LABEL_9:
      set_string_dic(0, 10, 1);
      goto LABEL_12;
    }
    goto LABEL_11;
  }
  if ( !mem<u16>(v2 + (15)) )
  {
    set_string_dic(0, 10, 0);
    goto LABEL_12;
  }
  if ( mem<u16>(v2 + (15)) < 5u )
    goto LABEL_9;
  set_string_dic(0, 10, 2);
LABEL_12:
  set_string_num(1, P(mem<u32>(gc<u8>(0x803263E8) + 2 * (v1 + 2))));
  set_string_num(2, P(mem<u32>(gc<u8>(0x803263E8) + 2 * (v1 + 4))));
  v3 = P((gc<u8>(0x803263E8) + 2 * (v1 + 11)));
  v4 = mem<s16>(gc<u8>(0x803263E8) + 2 * (v1 + 11)) & 0xF0;
  if ( v4 == 64 )
  {
    set_string_dic(3, 10, 6);
  }
  else
  {
    if ( (mem<s16>(gc<u8>(0x803263E8) + 2 * (v1 + 11)) & 0xF0u) < 0x40 )
    {
      if ( v4 == 32 )
      {
        set_string_dic(3, 10, 5);
        goto LABEL_23;
      }
      if ( (mem<s16>(gc<u8>(0x803263E8) + 2 * (v1 + 11)) & 0xF0u) < 0x20 && v4 == 16 )
      {
        set_string_dic(3, 10, 4);
        goto LABEL_23;
      }
    }
    set_string_dic(3, 10, 7);
  }
LABEL_23:
  v5 = mem<u16>(v3) & 7;
  if ( v5 != 3 )
  {
    if ( (mem<u16>(v3) & 7u) >= 3 )
    {
      if ( (mem<u16>(v3) & 7u) < 5 )
      {
        set_string_dic(4, 10, 11);
        goto LABEL_33;
      }
    }
    else
    {
      if ( v5 == 1 )
      {
        set_string_dic(4, 10, 9);
        goto LABEL_33;
      }
      if ( (mem<u16>(v3) & 7) != 0 )
      {
        set_string_dic(4, 10, 10);
        goto LABEL_33;
      }
    }
  }
  set_string_dic(4, 10, 8);
LABEL_33:
  v6 = mem<s16>(gc<u8>(0x803263E8) + 2 * (v1 + 12));
  if ( (v6 & 4) != 0 )
  {
    set_string_dic(5, 10, 12);
  }
  else if ( (v6 & 8) != 0 )
  {
    set_string_dic(5, 10, 13);
  }
  else if ( (v6 & 0x10) != 0 )
  {
    set_string_dic(5, 10, 14);
  }
  else if ( (v6 & 0x20) != 0 )
  {
    set_string_dic(5, 10, 15);
  }
  else if ( (v6 & 0x40) != 0 )
  {
    set_string_dic(5, 10, 16);
  }
  else if ( (v6 & 0x80) != 0 )
  {
    set_string_dic(5, 10, 17);
  }
  else
  {
    set_string(5, nullptr);
  }
  if ( (mem<s16>(gc<u8>(0x803263E8) + 2 * (v1 + 12)) & 0x1000) != 0 )
    { set_string_dic(6, 10, 18); return 0; }
  if ( (mem<s16>(gc<u8>(0x803263E8) + 2 * (v1 + 12)) & 0x2000) != 0 )
    { set_string_dic(6, 10, 19); return 0; }
  if ( (mem<s16>(gc<u8>(0x803263E8) + 2 * (v1 + 12)) & 0x4000) != 0 )
    { set_string_dic(6, 10, 20); return 0; }
  if ( (mem<s16>(gc<u8>(0x803263E8) + 2 * (v1 + 12)) & 0x8000) != 0 )
    { set_string_dic(6, 10, 21); return 0; }
  { set_string(6, nullptr); return 0; }
}

// 800D5268 b_item_use_sub_gamen__Fii
s32 b_item_use_sub_gamen(s32 a1, s32 a2) {
    s32 v2 = 0;
    s32* v3 = nullptr;
    s16 v4 = 0;
    u16* v5 = nullptr;
    s32* v6 = nullptr;
    s16 v7 = 0;
    u16* v8 = nullptr;
    s32 v9 = 0;
    s32* v10 = nullptr;
    s32 v11 = 0;
    s32* v12 = nullptr;
    s32 i = 0;
    char v14 = 0;
    s32* v15 = nullptr;
    u32* v16 = nullptr;
    s32 v17 = 0;
    s32 v18 = 0;
    s32* v19 = nullptr;
    s32* v20 = nullptr;
    s32 v21 = 0;
    s16 v22 = 0;

  v2 = 0;
  switch ( a1 )
  {
    case 1:
      v3 = P(&(&g_frameCount)[53 * a2]);
      v4 = mem<u16>(reinterpret_cast<u8*>(v3) + 3350);
      v5 = P((u16*)v3 + 1675);
      if ( (v4 & 1) != 0 )
      {
        v2 = 1;
        mem<u16>(v5) &= ~1u;
      }
      break;
    case 5:
      v6 = P(&(&g_frameCount)[53 * a2]);
      v7 = mem<u16>(reinterpret_cast<u8*>(v6) + 3350);
      v8 = P((u16*)v6 + 1675);
      if ( (v7 & 8) != 0 )
      {
        v2 = 1;
        mem<u16>(v8) &= ~8u;
      }
      break;
    case 6:
      if ( (mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * a2 + 837)) & 9) != 0 )
      {
        v2 = 1;
        mem<u16>((gc<u8>(0x804A2D76)) + 2 * (106 * a2)) &= 0xFFF6u;
      }
      break;
    case 7:
      v9 = 0;
      v10 = P(&g_frameCount);
      v11 = mem<u8>(gc<u8>(0x804A3294));
      if ( mem<u8>(gc<u8>(0x804A3294)) > 0 )
      {
        do
        {
          if ( (mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * mem<s8>(reinterpret_cast<u8*>(v10) + 4661) + 837)) & 9) != 0 )
            ++v9;
          v10 = P((s32*)((char*)v10 + 1));
          --v11;
        }
        while ( v11 );
      }
      if ( v9 )
      {
        v12 = P(&g_frameCount);
        for ( i = 0; i < mem<u8>(gc<u8>(0x804A3294)); ++i )
        {
          v14 = mem<u8>(reinterpret_cast<u8*>(v12) + 4661);
          v12 = P((s32*)((char*)v12 + 1));
          mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * v14 + 837)) = P(set_loword(mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * v14 + 837)), loword(mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * v14 + 837))) & (0xFFF6u)));
        }
        v2 = 1;
      }
      break;
    case 15:
      v15 = P(&(&g_frameCount)[53 * a2]);
      v16 = P((u32*)((char*)(gc<u8>(0x804A2CBC)) + 212 * a2));
      v17 = mem<u32>(gc<u8>(0x803263E8) + 2 * (18 * a1 + 2));
      mem<s32>(v15 + (790)) += v17;
      mem<s32>(v15 + (791)) += v17;
      v18 = mem<s32>(v15 + (791));
      v19 = P(v15 + 790);
      if ( v18 > 9999 )
        mem<u32>(v16) = 9999;
      if ( mem<s32>(v19) > 9999 )
        mem<s32>(v19) = 9999;
      v2 = 1;
      break;
    case 16:
      mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * a2 + 794)) += mem<u32>(gc<u8>(0x803263E8) + 2 * (18 * a1 + 2));
      if ( mem<s32>((gc<u8>(0x804A2CC8)) + 4 * (53 * a2)) > 999 )
        mem<u32>((gc<u8>(0x804A2CC8)) + 4 * (53 * a2)) = 999;
      v2 = 1;
      break;
    case 17:
      mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * a2 + 795)) += mem<u32>(gc<u8>(0x803263E8) + 2 * (18 * a1 + 2));
      if ( mem<s32>((gc<u8>(0x804A2CCC)) + 4 * (53 * a2)) > 999 )
        mem<u32>((gc<u8>(0x804A2CCC)) + 4 * (53 * a2)) = 999;
      v2 = 1;
      break;
    case 18:
      mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * a2 + 796)) += mem<u32>(gc<u8>(0x803263E8) + 2 * (18 * a1 + 2));
      if ( mem<s32>((gc<u8>(0x804A2CD0)) + 4 * (53 * a2)) > 999 )
        mem<u32>((gc<u8>(0x804A2CD0)) + 4 * (53 * a2)) = 999;
      v2 = 1;
      break;
    case 19:
      mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * a2 + 797)) += mem<u32>(gc<u8>(0x803263E8) + 2 * (18 * a1 + 2));
      if ( mem<s32>((gc<u8>(0x804A2CD4)) + 4 * (53 * a2)) > 200 )
        mem<u32>((gc<u8>(0x804A2CD4)) + 4 * (53 * a2)) = 200;
      v2 = 1;
      break;
    case 28:
      mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * a2 + 792)) += mem<u32>(gc<u8>(0x803263E8) + 2 * (18 * a1 + 2));
      if ( mem<s32>((gc<u8>(0x804A2CC0)) + 4 * (53 * a2)) > 100 )
        mem<u32>((gc<u8>(0x804A2CC0)) + 4 * (53 * a2)) = 100;
      v2 = 1;
      break;
    case 30:
      mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * a2 + 838)) = P(set_loword(mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * a2 + 838)), loword(mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * a2 + 838))) + (mem<u32>(gc<u8>(0x803263E8) + 2 * (18 * a1 + 2)))));
      if ( mem<s16>((gc<u8>(0x804A2D7A)) + 2 * (106 * a2)) > 99 )
        mem<u16>((gc<u8>(0x804A2D7A)) + 2 * (106 * a2)) = 99;
      v2 = 1;
      break;
    case 31:
      v20 = P(&(&g_frameCount)[53 * a2]);
      v21 = mem<s16>(reinterpret_cast<u8*>(v20) + 3354);
      if ( v21 != mem<s16>(reinterpret_cast<u8*>(v20) + 3352) )
      {
        mem<u16>(reinterpret_cast<u8*>(v20) + 3352) = P(v21);
        v2 = 1;
      }
      break;
    default:
      break;
  }
  if ( v2 )
  {
    v22 = mem<s16>(gc<u8>(0x803263E8) + 2 * (18 * a1 + 14));
    if ( v22 )
      Se_On(0, v22, 0);
  }
  else
  {
    Se_On(0, 3, 0);
  }
  return v2;
}

// 800D56AC b_item_sub_gamen_check__Fi
s32 b_item_sub_gamen_check(s32 a1) {
  return mem<s16>(gc<u8>(0x803263E8) + 2 * (18 * a1 + 8)) & 1;
}

// 800D56C8 b_item_soro_check__Fi
s32 b_item_soro_check(s32 a1) {
    u16* v1 = nullptr;

  v1 = P((gc<u8>(0x803263E8) + 2 * (18 * a1)));
  return mem<u16>(v1 + (15)) == 10 || mem<u16>(v1 + (15)) <= 4u;
}

// 800D570C b_get_item_caption__Fi
s32 b_get_item_caption(s32 a1) {
  return mem<u32>(gc<u8>(0x803263E8) + 2 * (18 * a1));
}

// 800D5720 b_get_status_wep_change__FP17B_SUB_GAME_STATUSii
s32 b_get_status_wep_change(u8* a1, s32 a2, s32 a3) {
  return btl_get_status( P(a1), a2, shiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * a2 + 834))), (s16)loword(mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * a2 + 834))), shiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * a2 + 835))), (s16)loword(mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * a2 + 835))), a3);
}

// 800D5764 b_get_status_fm_change__FP17B_SUB_GAME_STATUSiii
s32 b_get_status_fm_change(u8* a1, s32 a2, s32 a3, s32 a4) {
    alignas(8) u8 frame_[32] = {};  // original stack layout
    s32& v10 = *reinterpret_cast<s32*>(frame_ + 8);
    s32& v11 = *reinterpret_cast<s32*>(frame_ + 12);
    s32& v12 = *reinterpret_cast<s32*>(frame_ + 16);
    s32& v13 = *reinterpret_cast<s32*>(frame_ + 20);
    s16* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;

  v4 = P((s16*)&(&g_frameCount)[53 * a2]);
  v5 = mem<s16>(v4 + (1669));
  v6 = mem<s16>(v4 + (1670));
  v7 = mem<s16>(v4 + (1671));
  v10 = mem<s16>(v4 + (1668));
  v8 = mem<s16>(v4 + (1664));
  v11 = v5;
  v12 = v6;
  v13 = v7;
  *(&v10 + a3) = a4;
  return btl_get_status(P(a1), a2, v10, v11, v12, v13, v8);
}

// 800D57D4 b_get_status__FP17B_SUB_GAME_STATUSi
s32 b_get_status(u8* a1, s32 a2) {
    s16* v2 = nullptr;

  v2 = P((s16*)&(&g_frameCount)[53 * a2]);
  return btl_get_status(P(a1), a2, mem<s16>(v2 + (1668)), mem<s16>(v2 + (1669)), mem<s16>(v2 + (1670)), mem<s16>(v2 + (1671)), mem<s16>(v2 + (1664)));
}

// 800D5818 btl_get_status__FP17B_SUB_GAME_STATUSiiiiii
s32 btl_get_status(u8* a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7) {
    s32 v9 = 0;
    s32* v12 = nullptr;
    s32 v16 = 0;
    u8* v17 = nullptr;
    s32 h_lv__Fii = 0;
    s32 result = 0;

  v9 = 53 * a2;
  v12 = P(&(&g_frameCount)[53 * a2]);
  mem<u16>(a1) = mem<s32>(v12 + (786));
  at<u32>(a1, 4) = P(mem<s32>(v12 + (789)));
  at<u32>(a1, 8) = P(get_pl_max_le(a2, a3, a4, a5, a6));
  if ( at<s32>(a1, 8) > 9999 )
    at<u32>(a1, 8) = 9999;
  v16 = at<u32>(a1, 8);
  if ( (s32)(at<u32>(a1, 4)) > v16 )
    at<u32>(a1, 4) = P(v16);
  at<u32>(a1, 12) = P(b_get_pl_we(a2, a3, a4, a5, a6));
  at<u32>(a1, 16) = P(b_get_pl_we_add(a2, a3, a4, a5, a6));
  if ( at<s32>(a1, 12) > 100 )
    at<u32>(a1, 12) = 100;
  if ( at<s32>(a1, 16) > 100 )
    at<u32>(a1, 16) = 100;
  v17 = P((u8*)(gc<u8>(0x804A2CA8) + 4 * (v9)));
  at<u32>(a1, 20) = P(b_get_power_wfm(P(v17), a7, a3, a4, a5, a6));
  at<u32>(a1, 28) = P(b_get_armor_wfm(P(v17), a7, a3, a4, a5, a6));
  at<u32>(a1, 24) = P(b_get_shield_wfm(P(v17), a7, a3, a4, a5, a6));
  at<u32>(a1, 32) = P(b_get_speed_wfm(P(v17), a7, a3, a4, a5, a6));
  at<u32>(a1, 40) = P(b_get_pl_fm_sin(a2, a3, a4, a5, a6));
  h_lv__Fii = b_get_h_lv(a2, at<u32>(a1, 40));
  if ( h_lv__Fii )
  {
    if ( h_lv__Fii > 4 )
      at<u32>(a1, 36) = 2;
    else
      at<u32>(a1, 36) = 1;
  }
  else
  {
    at<u32>(a1, 36) = 0;
  }
  at<u32>(a1, 44) = P(b_get_d_atr_fire(P(v17), a3, a4, a5, a6));
  at<u32>(a1, 48) = P(b_get_d_atr_ice(P(v17), a3, a4, a5, a6));
  at<u32>(a1, 52) = P(b_get_d_atr_thunder(P(v17), a3, a4, a5, a6));
  at<u32>(a1, 56) = P(b_get_d_st_virus(P(v17), a3, a4, a5, a6));
  at<u32>(a1, 60) = P(b_get_d_st_bind(P(v17), a3, a4, a5, a6));
  at<u32>(a1, 64) = P(b_get_d_st_ice(P(v17), a3, a4, a5, a6));
  at<u32>(a1, 68) = P(b_get_d_st_bousou(P(v17), a3, a4, a5, a6));
  at<u32>(a1, 72) = P(b_get_d_st_blind(P(v17), a3, a4, a5, a6));
  result = b_get_d_st_death(P(v17), a3, a4, a5, a6);
  at<u32>(a1, 76) = P(result);
  return result;
}

// 800D5B00 b_get_fm_sin__Fi
s32 b_get_fm_sin(s32 a1) {
  return mem<u32>(gc<u8>(0x80324510) + 2 * (42 * a1 + 4));
}

// 800D5B18 b_fm_equip_check__Fii
s32 b_fm_equip_check(s32 a1, s32 a2) {
    s32 v2 = 0;
    s32 v4 = 0;

  v2 = (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * a1 + 14));
  if ( v2 == -1 )
    return 1;
  v4 = v2 & mem<s16>(gc<u8>(0x80317AF8) + 2 * (a2));
  return (-v4 | (u32)v4) >> 31;
}

// 800D5B60 b_set_fm_caption_string__Fi
s32 b_set_fm_caption_string(s32 a1) {
    s32 v1 = 0;
    u16* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;

  v1 = 42 * a1;
  set_string_num(51, P(mem<u32>(gc<u8>(0x80324510) + 2 * (42 * a1 + 4))));
  set_string_num(52, P(mem<u32>(gc<u8>(0x80324510) + 2 * (v1 + 6))));
  v2 = P((gc<u8>(0x80324510) + 2 * (v1 + 13)));
  v3 = mem<s16>(gc<u8>(0x80324510) + 2 * (v1 + 13)) & 0xF0;
  if ( v3 == 64 )
  {
    set_string_dic(53, 10, 6);
  }
  else
  {
    if ( (mem<s16>(gc<u8>(0x80324510) + 2 * (v1 + 13)) & 0xF0u) < 0x40 )
    {
      if ( v3 == 32 )
      {
        set_string_dic(53, 10, 5);
        goto LABEL_12;
      }
      if ( (mem<s16>(gc<u8>(0x80324510) + 2 * (v1 + 13)) & 0xF0u) < 0x20 && v3 == 16 )
      {
        set_string_dic(53, 10, 4);
        goto LABEL_12;
      }
    }
    set_string_dic(53, 10, 7);
  }
LABEL_12:
  v4 = mem<u16>(v2) & 7;
  if ( v4 != 3 )
  {
    if ( (mem<u16>(v2) & 7u) >= 3 )
    {
      if ( (mem<u16>(v2) & 7u) < 5 )
      {
        set_string_dic(54, 10, 11);
        goto LABEL_22;
      }
    }
    else
    {
      if ( v4 == 1 )
      {
        set_string_dic(54, 10, 9);
        goto LABEL_22;
      }
      if ( (mem<u16>(v2) & 7) != 0 )
      {
        set_string_dic(54, 10, 10);
        goto LABEL_22;
      }
    }
  }
  set_string_dic(54, 10, 8);
LABEL_22:
  set_string_num(60, (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (v1 + 15)));
  set_string_num(61, (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (v1 + 16)));
  set_string_num(62, (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (v1 + 17)));
  v5 = (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (v1 + 18));
  v6 = -v5;
  if ( (v5 & 0x8000u) == 0 )
    v6 = (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (v1 + 18));
  set_string_num(63, v6);
  set_string_num(64, (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (v1 + 19)));
  set_string_num(65, (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (v1 + 20)));
  set_string_num(66, (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (v1 + 21)));
  set_string_num(67, (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (v1 + 22)));
  return set_string_num(68, (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (v1 + 23)));
}

// 800D5DB4 b_get_fm_recipe_caption__Fi
s32 b_get_fm_recipe_caption(s32 a1) {
  return mem<u32>(gc<u8>(0x80324510) + 2 * (42 * a1 + 2));
}

// 800D5DCC b_get_fm_caption__Fi
s32 b_get_fm_caption(s32 a1) {
  return mem<u32>(gc<u8>(0x80324510) + 2 * (42 * a1));
}

// 800D5DE0 b_wep_equip_check__Fii
s32 b_wep_equip_check(s32 a1, s32 a2) {
    s32 v2 = 0;
    s32 v4 = 0;

  v2 = mem<s16>((gc<u8>(0x80345508)) + 2 * (22 * a1 + 12));
  if ( v2 == -1 )
    return 1;
  v4 = v2 & mem<s16>(gc<u8>(0x80317AF8) + 2 * (a2));
  return (-v4 | (u32)v4) >> 31;
}

// 800D5E28 b_set_wep_caption_string__Fi
s32 b_set_wep_caption_string(s32 a1) {
    s32 v1 = 0;
    u16* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;

  v1 = 44 * a1;
  set_string_num(31, P(mem<u32>((gc<u8>(0x80345508)) + 4 * (11 * a1 + 1))));
  set_string_num(32, P(mem<u32>((char*)(gc<u8>(0x80345508)) + v1 + 8)));
  v2 = P((u16*)((char*)(gc<u8>(0x8034551E)) + v1));
  v3 = mem<u16>((u8*)(gc<u8>(0x8034551E)) + v1) & 0xF0;
  if ( v3 == 64 )
  {
    set_string_dic(33, 10, 6);
  }
  else
  {
    if ( (mem<u16>((u8*)(gc<u8>(0x8034551E)) + v1) & 0xF0u) < 0x40 )
    {
      if ( v3 == 32 )
      {
        set_string_dic(33, 10, 5);
        goto LABEL_12;
      }
      if ( (mem<u16>((u8*)(gc<u8>(0x8034551E)) + v1) & 0xF0u) < 0x20 && v3 == 16 )
      {
        set_string_dic(33, 10, 4);
        goto LABEL_12;
      }
    }
    set_string_dic(33, 10, 7);
  }
LABEL_12:
  v4 = mem<u16>(v2) & 7;
  if ( v4 != 3 )
  {
    if ( (mem<u16>(v2) & 7u) >= 3 )
    {
      if ( (mem<u16>(v2) & 7u) < 5 )
      {
        set_string_dic(34, 10, 11);
        goto LABEL_22;
      }
    }
    else
    {
      if ( v4 == 1 )
      {
        set_string_dic(34, 10, 9);
        goto LABEL_22;
      }
      if ( (mem<u16>(v2) & 7) != 0 )
      {
        set_string_dic(34, 10, 10);
        goto LABEL_22;
      }
    }
  }
  set_string_dic(34, 10, 8);
LABEL_22:
  set_string_num(40, mem<s16>((char*)(gc<u8>(0x80345508)) + v1 + 26));
  set_string_num(41, mem<s16>((char*)(gc<u8>(0x80345508)) + v1 + 28));
  set_string_num(42, mem<s16>((char*)(gc<u8>(0x80345508)) + v1 + 30));
  v5 = mem<s16>((char*)(gc<u8>(0x80345508)) + v1 + 32);
  v6 = -v5;
  if ( (v5 & 0x8000u) == 0 )
    v6 = mem<s16>((char*)(gc<u8>(0x80345508)) + v1 + 32);
  set_string_num(43, v6);
  set_string_num(44, mem<s16>((char*)(gc<u8>(0x80345508)) + v1 + 34));
  set_string_num(45, mem<s16>((char*)(gc<u8>(0x80345508)) + v1 + 36));
  set_string_num(46, mem<s16>((char*)(gc<u8>(0x80345508)) + v1 + 38));
  set_string_num(47, mem<s16>((char*)(gc<u8>(0x80345508)) + v1 + 40));
  return set_string_num(48, mem<s16>((char*)(gc<u8>(0x80345508)) + v1 + 42));
}

// 800D607C b_get_wep_caption__Fi
s32 b_get_wep_caption(s32 a1) {
  return mem<u32>((gc<u8>(0x80345508)) + 4 * (11 * a1));
}

// 800D6090 b_sub_wep_equip_check__Fii
s32 b_sub_wep_equip_check(s32 a1, s32 a2) {
    s32 v2 = 0;
    s32 v4 = 0;

  v2 = mem<s16>(gc<u8>(0x8034406C) + 2 * (46 * a1 + 4));
  if ( v2 == -1 )
    return 1;
  v4 = v2 & mem<s16>(gc<u8>(0x80317AF8) + 2 * (a2));
  return (-v4 | (u32)v4) >> 31;
}

// 800D60D8 b_set_sub_wep_caption_string__Fi
s32 b_set_sub_wep_caption_string(s32 a1) {
    s32 v1 = 0;
    u16* v2 = nullptr;
    u16* v3 = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;
    u16 v6 = 0;

  v1 = 18 * a1;
  v2 = P((gc<u8>(0x80343868) + 2 * (18 * a1)));
  if ( mem<u16>(v2 + (13)) == 9 )
  {
LABEL_11:
    set_string_dic(20, 10, 3);
    goto LABEL_12;
  }
  if ( mem<u16>(v2 + (13)) >= 9u )
  {
    if ( mem<u16>(v2 + (13)) < 0xBu )
    {
LABEL_9:
      set_string_dic(20, 10, 1);
      goto LABEL_12;
    }
    goto LABEL_11;
  }
  if ( !mem<u16>(v2 + (13)) )
  {
    set_string_dic(20, 10, 0);
    goto LABEL_12;
  }
  if ( mem<u16>(v2 + (13)) < 5u )
    goto LABEL_9;
  set_string_dic(20, 10, 2);
LABEL_12:
  set_string_num(21, P(mem<u32>(gc<u8>(0x80343868) + 2 * (v1 + 2))));
  set_string_num(22, P(mem<u32>(gc<u8>(0x80343868) + 2 * (v1 + 4))));
  v3 = P((gc<u8>(0x80343868) + 2 * (v1 + 11)));
  v4 = mem<s16>(gc<u8>(0x80343868) + 2 * (v1 + 11)) & 0xF0;
  if ( v4 == 64 )
  {
    set_string_dic(23, 10, 6);
  }
  else
  {
    if ( (mem<s16>(gc<u8>(0x80343868) + 2 * (v1 + 11)) & 0xF0u) < 0x40 )
    {
      if ( v4 == 32 )
      {
        set_string_dic(23, 10, 5);
        goto LABEL_23;
      }
      if ( (mem<s16>(gc<u8>(0x80343868) + 2 * (v1 + 11)) & 0xF0u) < 0x20 && v4 == 16 )
      {
        set_string_dic(23, 10, 4);
        goto LABEL_23;
      }
    }
    set_string_dic(23, 10, 7);
  }
LABEL_23:
  v5 = mem<u16>(v3) & 7;
  if ( v5 != 3 )
  {
    if ( (mem<u16>(v3) & 7u) >= 3 )
    {
      if ( (mem<u16>(v3) & 7u) < 5 )
      {
        set_string_dic(24, 10, 11);
        goto LABEL_33;
      }
    }
    else
    {
      if ( v5 == 1 )
      {
        set_string_dic(24, 10, 9);
        goto LABEL_33;
      }
      if ( (mem<u16>(v3) & 7) != 0 )
      {
        set_string_dic(24, 10, 10);
        goto LABEL_33;
      }
    }
  }
  set_string_dic(24, 10, 8);
LABEL_33:
  v6 = mem<s16>(gc<u8>(0x80343868) + 2 * (v1 + 12));
  if ( (v6 & 4) != 0 )
  {
    set_string_dic(25, 10, 12);
  }
  else if ( (v6 & 8) != 0 )
  {
    set_string_dic(25, 10, 13);
  }
  else if ( (v6 & 0x10) != 0 )
  {
    set_string_dic(25, 10, 14);
  }
  else if ( (v6 & 0x20) != 0 )
  {
    set_string_dic(25, 10, 15);
  }
  else if ( (v6 & 0x40) != 0 )
  {
    set_string_dic(25, 10, 16);
  }
  else if ( (v6 & 0x80) != 0 )
  {
    set_string_dic(25, 10, 17);
  }
  else
  {
    set_string(25, nullptr);
  }
  if ( (mem<s16>(gc<u8>(0x80343868) + 2 * (v1 + 12)) & 0x1000) != 0 )
  {
    set_string_dic(26, 10, 18);
  }
  else if ( (mem<s16>(gc<u8>(0x80343868) + 2 * (v1 + 12)) & 0x2000) != 0 )
  {
    set_string_dic(26, 10, 19);
  }
  else if ( (mem<s16>(gc<u8>(0x80343868) + 2 * (v1 + 12)) & 0x4000) != 0 )
  {
    set_string_dic(26, 10, 20);
  }
  else if ( (mem<s16>(gc<u8>(0x80343868) + 2 * (v1 + 12)) & 0x8000) != 0 )
  {
    set_string_dic(26, 10, 21);
  }
  else
  {
    set_string(26, nullptr);
  }
  set_string_num(27, (s16)mem<s16>(gc<u8>(0x80343868) + 2 * (v1 + 15)));
  set_string_num(28, (s16)mem<s16>(gc<u8>(0x80343868) + 2 * (v1 + 16)));
  return set_string_num(29, (s16)mem<s16>(gc<u8>(0x80343868) + 2 * (v1 + 17)));
}

// 800D645C b_get_sub_wep_caption__Fi
s32 b_get_sub_wep_caption(s32 a1) {
  return mem<u32>(gc<u8>(0x80343868) + 2 * (18 * a1));
}

// 800D6470 b_waza_sub_gamen__Fii
s32 b_waza_sub_gamen(s32 a1, s32 a2) {
    s32 v2 = 0;
    s32* v3 = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;
    u32* v6 = nullptr;
    u32* v7 = nullptr;
    s32 v8 = 0;
    s32* v9 = nullptr;
    s32 v10 = 0;
    s32* v11 = nullptr;
    s32* v12 = nullptr;
    s32 v13 = 0;
    s32 i = 0;
    s32* v15 = nullptr;
    u32* v16 = nullptr;
    u32* v17 = nullptr;

  v2 = 0;
  if ( a1 >= 4 )
  {
    if ( a1 < 7 )
    {
      v8 = 0;
      v9 = P(&g_frameCount);
      v10 = mem<u8>(gc<u8>(0x804A3294));
      if ( mem<u8>(gc<u8>(0x804A3294)) > 0 )
      {
        do
        {
          v11 = P(&(&g_frameCount)[53 * mem<s8>(reinterpret_cast<u8*>(v9) + 4661)]);
          if ( mem<s32>(v11 + (789)) != mem<s32>(v11 + (791)) )
            ++v8;
          v9 = P((s32*)((char*)v9 + 1));
          --v10;
        }
        while ( v10 );
      }
      if ( v8 )
      {
        v12 = P(&g_frameCount);
        v13 = mem<s32>(gc<u8>(0x80335918) + 4 * (9 * a1 + 1));
        for ( i = 0; i < mem<u8>(gc<u8>(0x804A3294)); ++i )
        {
          v15 = P(&(&g_frameCount)[53 * mem<s8>(reinterpret_cast<u8*>(v12) + 4661)]);
          v16 = P((u32*)((char*)(gc<u8>(0x804A2CBC)) + 212 * mem<s8>(reinterpret_cast<u8*>(v12) + 4661)));
          v17 = P((u32*)((char*)(gc<u8>(0x804A2CB4)) + 212 * mem<s8>(reinterpret_cast<u8*>(v12) + 4661)));
          mem<s32>(v15 + (789)) += mem<s32>(v15 + (791)) * v13 / 100;
          if ( mem<s32>(v15 + (789)) > (s32)(mem<u32>(v16)) )
            mem<u32>(v17) = P(mem<u32>(v16));
          v12 = P((s32*)((char*)v12 + 1));
        }
        mem<s32>(gc<u8>(0x80335918) + 4 * (9 * a1 + 1)) = P(v13);
        v2 = 1;
      }
    }
  }
  else if ( a1 >= 1 )
  {
    v3 = P(&(&g_frameCount)[53 * a2]);
    v4 = mem<s32>(v3 + (789));
    v5 = mem<s32>(v3 + (791));
    v6 = P((u32*)((char*)(gc<u8>(0x804A2CB4)) + 212 * a2));
    v7 = P((u32*)((char*)(gc<u8>(0x804A2CBC)) + 212 * a2));
    if ( v4 != v5 )
    {
      mem<u32>(v6) += v5 * mem<s32>(gc<u8>(0x80335918) + 4 * (9 * a1 + 1)) / 100;
      if ( mem<u32>(v6) > mem<u32>(v7) )
        mem<u32>(v6) = P(mem<u32>(v7));
      v2 = 1;
    }
  }
  if ( !v2 )
    Se_On(0, 3, 0);
  return v2;
}

// 800D6650 b_waza_cost_sub_tank__Fi
s32 b_waza_cost_sub_tank(s32 a1) {
  return mem<s32>(gc<u8>(0x80335918) + 4 * (9 * a1 + 2));
}

// 800D6668 b_set_waza_caption_string__Fi
s32 b_set_waza_caption_string(s32 a1) {
    s32 v1 = 0;
    u32* v2 = nullptr;
    u16* v3 = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;
    s16 v6 = 0;

  v1 = 9 * a1;
  v2 = P((gc<u8>(0x80335918) + 4 * (9 * a1)));
  if ( mem<u16>(reinterpret_cast<u8*>(v2) + 26) == 9 )
  {
LABEL_11:
    set_string_dic(10, 10, 3);
    goto LABEL_12;
  }
  if ( mem<u16>(reinterpret_cast<u8*>(v2) + 26) >= 9u )
  {
    if ( mem<u16>(reinterpret_cast<u8*>(v2) + 26) < 0xBu )
    {
LABEL_9:
      set_string_dic(10, 10, 1);
      goto LABEL_12;
    }
    goto LABEL_11;
  }
  if ( !mem<u16>(reinterpret_cast<u8*>(v2) + 26) )
  {
    set_string_dic(10, 10, 0);
    goto LABEL_12;
  }
  if ( mem<u16>(reinterpret_cast<u8*>(v2) + 26) < 5u )
    goto LABEL_9;
  set_string_dic(10, 10, 2);
LABEL_12:
  set_string_num(11, mem<s32>(gc<u8>(0x80335918) + 4 * (v1 + 1)));
  set_string_num(12, mem<s32>(gc<u8>(0x80335918) + 4 * (v1 + 2)));
  v3 = P((u16*)(gc<u8>(0x80335918) + 4 * (v1 + 5)) + 1);
  v4 = mem<s32>(gc<u8>(0x80335918) + 4 * (v1 + 5)) & 0xF0;
  if ( v4 == 64 )
  {
    set_string_dic(13, 10, 6);
  }
  else
  {
    if ( (mem<s32>(gc<u8>(0x80335918) + 4 * (v1 + 5)) & 0xF0u) < 0x40 )
    {
      if ( v4 == 32 )
      {
        set_string_dic(13, 10, 5);
        goto LABEL_23;
      }
      if ( (mem<s32>(gc<u8>(0x80335918) + 4 * (v1 + 5)) & 0xF0u) < 0x20 && v4 == 16 )
      {
        set_string_dic(13, 10, 4);
        goto LABEL_23;
      }
    }
    set_string_dic(13, 10, 7);
  }
LABEL_23:
  v5 = mem<u16>(v3) & 7;
  if ( v5 != 3 )
  {
    if ( (mem<u16>(v3) & 7u) >= 3 )
    {
      if ( (mem<u16>(v3) & 7u) < 5 )
      {
        set_string_dic(14, 10, 11);
        goto LABEL_33;
      }
    }
    else
    {
      if ( v5 == 1 )
      {
        set_string_dic(14, 10, 9);
        goto LABEL_33;
      }
      if ( (mem<u16>(v3) & 7) != 0 )
      {
        set_string_dic(14, 10, 10);
        goto LABEL_33;
      }
    }
  }
  set_string_dic(14, 10, 8);
LABEL_33:
  v6 = hiword(mem<s32>(gc<u8>(0x80335918) + 4 * (v1 + 6)));
  if ( (v6 & 4) != 0 )
  {
    set_string_dic(15, 10, 12);
  }
  else if ( (v6 & 8) != 0 )
  {
    set_string_dic(15, 10, 13);
  }
  else if ( (v6 & 0x10) != 0 )
  {
    set_string_dic(15, 10, 14);
  }
  else if ( (v6 & 0x20) != 0 )
  {
    set_string_dic(15, 10, 15);
  }
  else if ( (v6 & 0x40) != 0 )
  {
    set_string_dic(15, 10, 16);
  }
  else if ( (v6 & 0x80) != 0 )
  {
    set_string_dic(15, 10, 17);
  }
  else
  {
    set_string(15, nullptr);
  }
  if ( (mem<s32>(gc<u8>(0x80335918) + 4 * (v1 + 6)) & 0x10000000) != 0 )
  {
    set_string_dic(16, 10, 18);
  }
  else if ( (mem<s32>(gc<u8>(0x80335918) + 4 * (v1 + 6)) & 0x20000000) != 0 )
  {
    set_string_dic(16, 10, 19);
  }
  else if ( (mem<s32>(gc<u8>(0x80335918) + 4 * (v1 + 6)) & 0x40000000) != 0 )
  {
    set_string_dic(16, 10, 20);
  }
  else if ( (mem<s32>(gc<u8>(0x80335918) + 4 * (v1 + 6)) & 0x80000000) != 0 )
  {
    set_string_dic(16, 10, 21);
  }
  else
  {
    set_string(16, nullptr);
  }
  set_string_num(17, (s16)loword(mem<s32>(gc<u8>(0x80335918) + 4 * (v1 + 7))));
  set_string_num(18, shiword(mem<s32>(gc<u8>(0x80335918) + 4 * (v1 + 8))));
  return set_string_num(19, (s16)loword(mem<s32>(gc<u8>(0x80335918) + 4 * (v1 + 8))));
}

// 800D69EC b_get_waza_caption__Fi
s32 b_get_waza_caption(s32 a1) {
  return mem<s32>(gc<u8>(0x80335918) + 4 * (9 * a1));
}

// 800D6A00 b_search_sub_wep__Fi
s32 b_search_sub_wep(s32 a1) {
    s32* v1 = nullptr;
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32* v8 = nullptr;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32* v12 = nullptr;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32* v16 = nullptr;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    s32* v20 = nullptr;

  v1 = P(&g_frameCount);
  v2 = 0;
  v3 = 10;
  do
  {
    if ( mem<u8>(reinterpret_cast<u8*>(v1) + 5690) + mem<u8>(reinterpret_cast<u8*>(v1) + 5691) && mem<u16>(reinterpret_cast<u8*>(v1) + 5688) == a1 )
      return v2;
    v5 = mem<u8>(reinterpret_cast<u8*>(v1) + 5694);
    v6 = v2 + 1;
    v7 = mem<u8>(reinterpret_cast<u8*>(v1) + 5695);
    v8 = P(v1 + 1);
    if ( v5 + v7 && mem<u16>(reinterpret_cast<u8*>(v8) + 5688) == a1 )
      return v6;
    v9 = mem<u8>(reinterpret_cast<u8*>(v8) + 5694);
    v10 = v6 + 1;
    v11 = mem<u8>(reinterpret_cast<u8*>(v8) + 5695);
    v12 = P(v8 + 1);
    if ( v9 + v11 && mem<u16>(reinterpret_cast<u8*>(v12) + 5688) == a1 )
      return v10;
    v13 = mem<u8>(reinterpret_cast<u8*>(v12) + 5694);
    v14 = v10 + 1;
    v15 = mem<u8>(reinterpret_cast<u8*>(v12) + 5695);
    v16 = P(v12 + 1);
    if ( v13 + v15 && mem<u16>(reinterpret_cast<u8*>(v16) + 5688) == a1 )
      return v14;
    v17 = mem<u8>(reinterpret_cast<u8*>(v16) + 5694);
    v18 = v14 + 1;
    v19 = mem<u8>(reinterpret_cast<u8*>(v16) + 5695);
    v20 = P(v16 + 1);
    if ( v17 + v19 && mem<u16>(reinterpret_cast<u8*>(v20) + 5688) == a1 )
      return v18;
    v1 = P(v20 + 1);
    v2 = v18 + 1;
    --v3;
  }
  while ( v3 );
  return -1;
}

// 800D6AFC b_search_wep__Fi
s32 b_search_wep(s32 a1) {
    s32* v1 = nullptr;
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32* v8 = nullptr;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32* v12 = nullptr;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32* v16 = nullptr;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    s32* v20 = nullptr;
    s32 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    s32* v24 = nullptr;

  v1 = P(&g_frameCount);
  v2 = 0;
  v3 = 20;
  do
  {
    if ( mem<u8>(reinterpret_cast<u8*>(v1) + 5210) + mem<u8>(reinterpret_cast<u8*>(v1) + 5211) && mem<u16>(reinterpret_cast<u8*>(v1) + 5208) == a1 )
      return v2;
    v5 = mem<u8>(reinterpret_cast<u8*>(v1) + 5214);
    v6 = v2 + 1;
    v7 = mem<u8>(reinterpret_cast<u8*>(v1) + 5215);
    v8 = P(v1 + 1);
    if ( v5 + v7 && mem<u16>(reinterpret_cast<u8*>(v8) + 5208) == a1 )
      return v6;
    v9 = mem<u8>(reinterpret_cast<u8*>(v8) + 5214);
    v10 = v6 + 1;
    v11 = mem<u8>(reinterpret_cast<u8*>(v8) + 5215);
    v12 = P(v8 + 1);
    if ( v9 + v11 && mem<u16>(reinterpret_cast<u8*>(v12) + 5208) == a1 )
      return v10;
    v13 = mem<u8>(reinterpret_cast<u8*>(v12) + 5214);
    v14 = v10 + 1;
    v15 = mem<u8>(reinterpret_cast<u8*>(v12) + 5215);
    v16 = P(v12 + 1);
    if ( v13 + v15 && mem<u16>(reinterpret_cast<u8*>(v16) + 5208) == a1 )
      return v14;
    v17 = mem<u8>(reinterpret_cast<u8*>(v16) + 5214);
    v18 = v14 + 1;
    v19 = mem<u8>(reinterpret_cast<u8*>(v16) + 5215);
    v20 = P(v16 + 1);
    if ( v17 + v19 && mem<u16>(reinterpret_cast<u8*>(v20) + 5208) == a1 )
      return v18;
    v21 = mem<u8>(reinterpret_cast<u8*>(v20) + 5214);
    v22 = v18 + 1;
    v23 = mem<u8>(reinterpret_cast<u8*>(v20) + 5215);
    v24 = P(v20 + 1);
    if ( v21 + v23 && mem<u16>(reinterpret_cast<u8*>(v24) + 5208) == a1 )
      return v22;
    v1 = P(v24 + 1);
    v2 = v22 + 1;
    --v3;
  }
  while ( v3 );
  return -1;
}

// 800D6C24 b_search_fm__Fi
s32 b_search_fm(s32 a1) {
    s32* v1 = nullptr;
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32* v8 = nullptr;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32* v12 = nullptr;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32* v16 = nullptr;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    s32* v20 = nullptr;

  v1 = P(&g_frameCount);
  v2 = 0;
  v3 = 20;
  do
  {
    if ( mem<u8>(reinterpret_cast<u8*>(v1) + 4810) + mem<u8>(reinterpret_cast<u8*>(v1) + 4811) && mem<u16>(reinterpret_cast<u8*>(v1) + 4808) == a1 )
      return v2;
    v5 = mem<u8>(reinterpret_cast<u8*>(v1) + 4814);
    v6 = v2 + 1;
    v7 = mem<u8>(reinterpret_cast<u8*>(v1) + 4815);
    v8 = P(v1 + 1);
    if ( v5 + v7 && mem<u16>(reinterpret_cast<u8*>(v8) + 4808) == a1 )
      return v6;
    v9 = mem<u8>(reinterpret_cast<u8*>(v8) + 4814);
    v10 = v6 + 1;
    v11 = mem<u8>(reinterpret_cast<u8*>(v8) + 4815);
    v12 = P(v8 + 1);
    if ( v9 + v11 && mem<u16>(reinterpret_cast<u8*>(v12) + 4808) == a1 )
      return v10;
    v13 = mem<u8>(reinterpret_cast<u8*>(v12) + 4814);
    v14 = v10 + 1;
    v15 = mem<u8>(reinterpret_cast<u8*>(v12) + 4815);
    v16 = P(v12 + 1);
    if ( v13 + v15 && mem<u16>(reinterpret_cast<u8*>(v16) + 4808) == a1 )
      return v14;
    v17 = mem<u8>(reinterpret_cast<u8*>(v16) + 4814);
    v18 = v14 + 1;
    v19 = mem<u8>(reinterpret_cast<u8*>(v16) + 4815);
    v20 = P(v16 + 1);
    if ( v17 + v19 && mem<u16>(reinterpret_cast<u8*>(v20) + 4808) == a1 )
      return v18;
    v1 = P(v20 + 1);
    v2 = v18 + 1;
    --v3;
  }
  while ( v3 );
  return -1;
}

// 800D6D20 b_search_item__Fi
s32 b_search_item(s32 a1) {
    s32* v1 = nullptr;
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32* v8 = nullptr;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32* v12 = nullptr;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32* v16 = nullptr;

  v1 = P(&g_frameCount);
  v2 = 0;
  v3 = 8;
  do
  {
    if ( mem<u8>(reinterpret_cast<u8*>(v1) + 4682) + mem<u8>(reinterpret_cast<u8*>(v1) + 4683) && mem<u16>(reinterpret_cast<u8*>(v1) + 4680) == a1 )
      return v2;
    v5 = mem<u8>(reinterpret_cast<u8*>(v1) + 4686);
    v6 = v2 + 1;
    v7 = mem<u8>(reinterpret_cast<u8*>(v1) + 4687);
    v8 = P(v1 + 1);
    if ( v5 + v7 && mem<u16>(reinterpret_cast<u8*>(v8) + 4680) == a1 )
      return v6;
    v9 = mem<u8>(reinterpret_cast<u8*>(v8) + 4686);
    v10 = v6 + 1;
    v11 = mem<u8>(reinterpret_cast<u8*>(v8) + 4687);
    v12 = P(v8 + 1);
    if ( v9 + v11 && mem<u16>(reinterpret_cast<u8*>(v12) + 4680) == a1 )
      return v10;
    v13 = mem<u8>(reinterpret_cast<u8*>(v12) + 4686);
    v14 = v10 + 1;
    v15 = mem<u8>(reinterpret_cast<u8*>(v12) + 4687);
    v16 = P(v12 + 1);
    if ( v13 + v15 && mem<u16>(reinterpret_cast<u8*>(v16) + 4680) == a1 )
      return v14;
    v1 = P(v16 + 1);
    v2 = v14 + 1;
    --v3;
  }
  while ( v3 );
  return -1;
}

// 800D6DF0 sp_item_add__Fi
s32 sp_item_add(s32 a1) {
    s16 v1 = 0;
    s32 v2 = 0;

  if ( a1 < 1 || a1 > 5 )
  {
    if ( a1 < 6 || a1 > 10 )
    {
      switch ( a1 )
      {
        case 11:
          a1 = (u8)mem<u8>(gc<u8>(0x804A329D)) + 1;
          mem<u8>(gc<u8>(0x804A329D)) = P(a1);
          if ( (s8)a1 >= 4 )
          {
            mem<u8>(gc<u8>(0x804A329D)) = 0;
            if ( ++mem<u8>(gc<u8>(0x804A329C)) > 10 )
              mem<u8>(gc<u8>(0x804A329C)) = 10;
            a1 = mem<s16>(gc<u8>(0x804A329E));
            mem<s16>(gc<u8>(0x804A329E)) += 100;
            if ( mem<s16>(gc<u8>(0x804A329E)) > 100 * mem<u8>(gc<u8>(0x804A329C)) )
              mem<s16>(gc<u8>(0x804A329E)) = P(100 * mem<u8>(gc<u8>(0x804A329C)));
          }
          break;
        case 12:
          if ( ++mem<u8>(gc<u8>(0x804A329C)) > 10 )
            mem<u8>(gc<u8>(0x804A329C)) = 10;
          a1 = mem<s16>(gc<u8>(0x804A329E));
          mem<s16>(gc<u8>(0x804A329E)) += 100;
          if ( mem<s16>(gc<u8>(0x804A329E)) > 100 * mem<u8>(gc<u8>(0x804A329C)) )
            mem<s16>(gc<u8>(0x804A329E)) = P(100 * mem<u8>(gc<u8>(0x804A329C)));
          break;
        case 13:
          if ( ++mem<s32>(gc<u8>(0x804A2CA0)) > 9999 )
            mem<s32>(gc<u8>(0x804A2CA0)) = 9999;
          return G<s16>(0x804A2A86)++;
        case 14:
          if ( ++mem<s32>(gc<u8>(0x804A2C9C)) > 9999 )
            mem<s32>(gc<u8>(0x804A2C9C)) = 9999;
          return G<s16>(0x804A2A84)++;
      }
    }
    else
    {
      if ( a1 == 8 )
      {
        v2 = 50;
      }
      else if ( a1 >= 8 )
      {
        if ( a1 == 10 )
          v2 = 100;
        else
          v2 = 75;
      }
      else if ( a1 == 6 )
      {
        v2 = 10;
      }
      else
      {
        v2 = 25;
      }
      a1 = (s32)&g_frameCount;
      if ( g_gameMode == 8 )
      {
        a1 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(G<s32>(0x805ABDF8) + 614712) + 0x10000;
        mem<u32>(a1 - 22712) = P(mem<u32>(G<s32>(0x805ABDF8) + 43896 * mem<u32>(G<s32>(0x805ABDF8) + 614712) + 42824) + v2);
        if ( mem<s32>(a1 - 22712) >= 100 )
          mem<u32>(a1 - 22712) = 100;
      }
    }
  }
  else
  {
    if ( a1 == 3 )
    {
      v1 = 50;
    }
    else if ( a1 >= 3 )
    {
      if ( a1 == 5 )
        v1 = 1000;
      else
        v1 = 100;
    }
    else if ( a1 == 1 )
    {
      v1 = 10;
    }
    else
    {
      v1 = 25;
    }
    a1 = mem<s16>(gc<u8>(0x804A329E));
    mem<s16>(gc<u8>(0x804A329E)) += v1;
    if ( mem<s16>(gc<u8>(0x804A329E)) > 100 * mem<u8>(gc<u8>(0x804A329C)) )
      mem<s16>(gc<u8>(0x804A329E)) = P(100 * mem<u8>(gc<u8>(0x804A329C)));
  }
  return a1;
}

// 800D70B8 item_add__Fi
s32 item_add(s32 a1) {
    s32 v1 = 0;
    s32 v2 = 0;
    bool v3 = 0;
    u8* v5 = nullptr;
    s32 v6 = 0;
    s32* v7 = nullptr;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32* v11 = nullptr;
    s32 v12 = 0;
    s32 v13 = 0;
    s32* v14 = nullptr;
    s32 v15 = 0;
    s32 v16 = 0;
    s32* v17 = nullptr;
    s32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;
    u8* v22 = nullptr;
    s32 v23 = 0;
    s32 v24 = 0;
    u8* v25 = nullptr;
    s32 v26 = 0;
    s32 v27 = 0;
    u8* v28 = nullptr;
    s32 v29 = 0;
    s32 v30 = 0;
    u8* v31 = nullptr;
    s32 v32 = 0;
    s32 v33 = 0;
    u8* v34 = nullptr;
    s32 v35 = 0;
    s32 v36 = 0;
    u8* v37 = nullptr;
    s32 v38 = 0;
    s32 v39 = 0;
    u8* v40 = nullptr;
    s32* v41 = nullptr;
    u8* v42 = nullptr;
    s32 v43 = 0;
    s32* v44 = nullptr;
    s32 v45 = 0;
    s32 v46 = 0;
    s32 v47 = 0;
    s32* v48 = nullptr;
    s32 v49 = 0;
    s32 v50 = 0;
    s32* v51 = nullptr;
    s32 v52 = 0;
    s32 v53 = 0;
    s32* v54 = nullptr;
    s32 v55 = 0;
    s32 v56 = 0;
    s32* v57 = nullptr;
    s32 v58 = 0;
    s32 v59 = 0;
    s32 v60 = 0;
    s32 v61 = 0;
    u8* v62 = nullptr;
    s32 v63 = 0;
    s32 v64 = 0;
    u8* v65 = nullptr;
    s32 v66 = 0;
    s32 v67 = 0;
    u8* v68 = nullptr;
    s32 v69 = 0;
    s32 v70 = 0;
    u8* v71 = nullptr;
    s32 v72 = 0;
    s32 v73 = 0;
    u8* v74 = nullptr;
    s32 v75 = 0;
    s32 v76 = 0;
    u8* v77 = nullptr;
    s32 v78 = 0;
    s32 v79 = 0;
    u8* v80 = nullptr;
    s32 v81 = 0;
    s32 v82 = 0;
    u8* v83 = nullptr;
    s32 v84 = 0;
    s32 v85 = 0;
    u8* v86 = nullptr;
    s32* v87 = nullptr;
    s32* v88 = nullptr;
    s32 v89 = 0;
    s32 v90 = 0;
    u8* v91 = nullptr;
    u8* v92 = nullptr;
    s32 v93 = 0;
    s32* v94 = nullptr;
    s32 v95 = 0;
    s32 v96 = 0;
    s32 v97 = 0;
    s32* v98 = nullptr;
    s32 v99 = 0;
    s32 v100 = 0;
    s32* v101 = nullptr;
    s32 v102 = 0;
    s32 v103 = 0;
    s32* v104 = nullptr;
    s32 v105 = 0;
    s32 v106 = 0;
    s32* v107 = nullptr;
    s32 v108 = 0;
    s32 v109 = 0;
    s32* v110 = nullptr;
    s32 v111 = 0;
    s32 v112 = 0;
    s32 v113 = 0;
    s32 v114 = 0;
    u8* v115 = nullptr;
    s32 v116 = 0;
    s32 v117 = 0;
    u8* v118 = nullptr;
    s32 v119 = 0;
    s32 v120 = 0;
    u8* v121 = nullptr;
    s32 v122 = 0;
    s32 v123 = 0;
    u8* v124 = nullptr;
    s32 v125 = 0;
    s32 v126 = 0;
    u8* v127 = nullptr;
    s32 v128 = 0;
    s32 v129 = 0;
    u8* v130 = nullptr;
    s32 v131 = 0;
    s32 v132 = 0;
    u8* v133 = nullptr;
    s32 v134 = 0;
    s32 v135 = 0;
    u8* v136 = nullptr;
    s32 v137 = 0;
    s32 v138 = 0;
    u8* v139 = nullptr;
    s32* v140 = nullptr;
    s32* v141 = nullptr;
    s32 v142 = 0;
    s32 v143 = 0;
    u8* v144 = nullptr;
    u8* v145 = nullptr;
    s32 v146 = 0;
    s32* v147 = nullptr;
    s32 v148 = 0;
    s32 v149 = 0;
    s32 v150 = 0;
    s32* v151 = nullptr;
    s32 v152 = 0;
    s32 v153 = 0;
    s32* v154 = nullptr;
    s32 v155 = 0;
    s32 v156 = 0;
    s32* v157 = nullptr;
    s32 v158 = 0;
    s32 v159 = 0;
    s32* v160 = nullptr;
    s32 v161 = 0;
    s32 v162 = 0;
    s32 v163 = 0;
    s32 v164 = 0;
    u8* v165 = nullptr;
    s32 v166 = 0;
    s32 v167 = 0;
    u8* v168 = nullptr;
    s32 v169 = 0;
    s32 v170 = 0;
    u8* v171 = nullptr;
    s32 v172 = 0;
    s32 v173 = 0;
    u8* v174 = nullptr;
    s32 v175 = 0;
    s32 v176 = 0;
    u8* v177 = nullptr;
    s32 v178 = 0;
    s32 v179 = 0;
    u8* v180 = nullptr;
    s32 v181 = 0;
    s32 v182 = 0;
    u8* v183 = nullptr;
    s32 v184 = 0;
    s32 v185 = 0;
    u8* v186 = nullptr;
    s32 v187 = 0;
    s32 v188 = 0;
    u8* v189 = nullptr;
    s32* v190 = nullptr;

  v1 = (u16)a1;
  v3 = a1 != 0;
  v2 = a1 & 0xF0000;
  if ( !v3 )
    return 0;
  if ( v2 == 0x40000 )
  {
    if ( v1 >= 1 && v1 <= 5 && mem<s16>(gc<u8>(0x804A329E)) >= 100 * mem<u8>(gc<u8>(0x804A329C)) )
      return 0;
    sp_item_add(v1);
    check_target_data(27);
    check_target_data(37);
  }
  else if ( v2 >= 0x40000 )
  {
    if ( v2 == 458752 )
    {
      if ( v1 == 37 )
      {
        flag_on(1934);
      }
      else if ( v1 == 38 )
      {
        flag_on(1935);
      }
      else
      {
        flag_on(v1 + 1914);
      }
    }
    else if ( v2 >= 458752 )
    {
      if ( v2 == 0x80000 )
      {
        if ( v1 < 40 || v1 >= 50 )
          dv_flag_on(P((u32*)&G<s32>(0x804A2BEC)), v1, 0);
        else
          stage_fig_add(v1);
        check_target_data(21);
        check_target_data(22);
        check_target_data(23);
        check_target_data(28);
        check_target_data(29);
      }
    }
    else if ( v2 == 393216 )
    {
      if ( mem<s32>(gc<u8>(0x804A2C94)) >= 9999999 )
        return 0;
      mem<s32>(gc<u8>(0x804A2C94)) += v1;
      if ( mem<s32>(gc<u8>(0x804A2C94)) > 9999999 )
        mem<s32>(gc<u8>(0x804A2C94)) = 9999999;
      G<s32>(0x804A2A7C) += v1;
    }
    else if ( v2 == 327680 )
    {
      if ( mem<s32>(gc<u8>(0x804A2C98)) >= 9999999 )
        return 0;
      mem<s32>(gc<u8>(0x804A2C98)) += v1;
      if ( mem<s32>(gc<u8>(0x804A2C98)) > 9999999 )
        mem<s32>(gc<u8>(0x804A2C98)) = 9999999;
    }
  }
  else if ( v2 == 0x20000 )
  {
    v42 = P((u8*)&g_frameCount);
    v43 = 0;
    v44 = P(&g_frameCount);
    v45 = 20;
    while ( !(mem<u8>(reinterpret_cast<u8*>(v44) + 4810) + mem<u8>(reinterpret_cast<u8*>(v44) + 4811)) || mem<u16>(reinterpret_cast<u8*>(v44) + 4808) != v1 )
    {
      v46 = mem<u8>(reinterpret_cast<u8*>(v44) + 4814);
      ++v43;
      v47 = mem<u8>(reinterpret_cast<u8*>(v44) + 4815);
      v48 = P(v44 + 1);
      if ( v46 + v47 )
      {
        if ( mem<u16>(reinterpret_cast<u8*>(v48) + 4808) == v1 )
          break;
      }
      v49 = mem<u8>(reinterpret_cast<u8*>(v48) + 4814);
      ++v43;
      v50 = mem<u8>(reinterpret_cast<u8*>(v48) + 4815);
      v51 = P(v48 + 1);
      if ( v49 + v50 )
      {
        if ( mem<u16>(reinterpret_cast<u8*>(v51) + 4808) == v1 )
          break;
      }
      v52 = mem<u8>(reinterpret_cast<u8*>(v51) + 4814);
      ++v43;
      v53 = mem<u8>(reinterpret_cast<u8*>(v51) + 4815);
      v54 = P(v51 + 1);
      if ( v52 + v53 )
      {
        if ( mem<u16>(reinterpret_cast<u8*>(v54) + 4808) == v1 )
          break;
      }
      v55 = mem<u8>(reinterpret_cast<u8*>(v54) + 4814);
      ++v43;
      v56 = mem<u8>(reinterpret_cast<u8*>(v54) + 4815);
      v57 = P(v54 + 1);
      if ( v55 + v56 )
      {
        if ( mem<u16>(reinterpret_cast<u8*>(v57) + 4808) == v1 )
          break;
      }
      v44 = P(v57 + 1);
      ++v43;
      if ( !--v45 )
      {
        v43 = -1;
        break;
      }
    }
    if ( v43 >= 0 )
    {
      v88 = P(&(&g_frameCount)[v43]);
      v89 = mem<u8>(reinterpret_cast<u8*>(v88) + 4810);
      v90 = mem<u8>(reinterpret_cast<u8*>(v88) + 4811);
      v91 = P((char*)v88 + 4810);
      if ( v89 + v90 >= 9 )
        return 0;
      ++*v91;
    }
    else
    {
      v58 = 0;
      v59 = 10;
      do
      {
        if ( !(v42[4810] + v42[4811]) )
          break;
        v60 = v42[4814];
        ++v58;
        v61 = v42[4815];
        v62 = P(v42 + 4);
        if ( !(v60 + v61) )
          break;
        v63 = v62[4814];
        ++v58;
        v64 = v62[4815];
        v65 = P(v62 + 4);
        if ( !(v63 + v64) )
          break;
        v66 = v65[4814];
        ++v58;
        v67 = v65[4815];
        v68 = P(v65 + 4);
        if ( !(v66 + v67) )
          break;
        v69 = v68[4814];
        ++v58;
        v70 = v68[4815];
        v71 = P(v68 + 4);
        if ( !(v69 + v70) )
          break;
        v72 = v71[4814];
        ++v58;
        v73 = v71[4815];
        v74 = P(v71 + 4);
        if ( !(v72 + v73) )
          break;
        v75 = v74[4814];
        ++v58;
        v76 = v74[4815];
        v77 = P(v74 + 4);
        if ( !(v75 + v76) )
          break;
        v78 = v77[4814];
        ++v58;
        v79 = v77[4815];
        v80 = P(v77 + 4);
        if ( !(v78 + v79) )
          break;
        v81 = v80[4814];
        ++v58;
        v82 = v80[4815];
        v83 = P(v80 + 4);
        if ( !(v81 + v82) )
          break;
        v84 = v83[4814];
        ++v58;
        v85 = v83[4815];
        v86 = P((s32)(v83 + 4));
        if ( !(v84 + v85) )
          break;
        v42 = P((u8*)(v86 + 4));
        ++v58;
        --v59;
      }
      while ( v59 );
      if ( v58 == 100 )
        return 0;
      v87 = P(&(&g_frameCount)[v58]);
      mem<u16>(reinterpret_cast<u8*>(v87) + 4808) = P(v1);
      mem<u8>(reinterpret_cast<u8*>(v87) + 4810) = 1;
      mem<u8>(reinterpret_cast<u8*>(v87) + 4811) = 0;
    }
    dv_flag_on(P((u32*)&G<s32>(0x804A2BEC)), v1, 500);
  }
  else if ( v2 >= 0x20000 )
  {
    if ( v2 == 196608 )
    {
      v145 = P((u8*)&g_frameCount);
      v146 = 0;
      v147 = P(&g_frameCount);
      v148 = 10;
      while ( !(mem<u8>(reinterpret_cast<u8*>(v147) + 5690) + mem<u8>(reinterpret_cast<u8*>(v147) + 5691)) || mem<u16>(reinterpret_cast<u8*>(v147) + 5688) != v1 )
      {
        v149 = mem<u8>(reinterpret_cast<u8*>(v147) + 5694);
        ++v146;
        v150 = mem<u8>(reinterpret_cast<u8*>(v147) + 5695);
        v151 = P(v147 + 1);
        if ( v149 + v150 )
        {
          if ( mem<u16>(reinterpret_cast<u8*>(v151) + 5688) == v1 )
            break;
        }
        v152 = mem<u8>(reinterpret_cast<u8*>(v151) + 5694);
        ++v146;
        v153 = mem<u8>(reinterpret_cast<u8*>(v151) + 5695);
        v154 = P(v151 + 1);
        if ( v152 + v153 )
        {
          if ( mem<u16>(reinterpret_cast<u8*>(v154) + 5688) == v1 )
            break;
        }
        v155 = mem<u8>(reinterpret_cast<u8*>(v154) + 5694);
        ++v146;
        v156 = mem<u8>(reinterpret_cast<u8*>(v154) + 5695);
        v157 = P(v154 + 1);
        if ( v155 + v156 )
        {
          if ( mem<u16>(reinterpret_cast<u8*>(v157) + 5688) == v1 )
            break;
        }
        v158 = mem<u8>(reinterpret_cast<u8*>(v157) + 5694);
        ++v146;
        v159 = mem<u8>(reinterpret_cast<u8*>(v157) + 5695);
        v160 = P(v157 + 1);
        if ( v158 + v159 )
        {
          if ( mem<u16>(reinterpret_cast<u8*>(v160) + 5688) == v1 )
            break;
        }
        v147 = P(v160 + 1);
        ++v146;
        if ( !--v148 )
        {
          v146 = -1;
          break;
        }
      }
      if ( v146 >= 0 )
      {
        if ( byte2(mem<s32>(gc<u8>(0x804A2060) + 4 * (v146 + 1422))) + lobyte(mem<s32>(gc<u8>(0x804A2060) + 4 * (v146 + 1422))) >= 9 )
          return 0;
        ++mem<u8>((gc<u8>(0x804A369A)) + 1 * (4 * v146));
      }
      else
      {
        v161 = 0;
        v162 = 5;
        do
        {
          if ( !(v145[5690] + v145[5691]) )
            break;
          v163 = v145[5694];
          ++v161;
          v164 = v145[5695];
          v165 = P(v145 + 4);
          if ( !(v163 + v164) )
            break;
          v166 = v165[5694];
          ++v161;
          v167 = v165[5695];
          v168 = P(v165 + 4);
          if ( !(v166 + v167) )
            break;
          v169 = v168[5694];
          ++v161;
          v170 = v168[5695];
          v171 = P(v168 + 4);
          if ( !(v169 + v170) )
            break;
          v172 = v171[5694];
          ++v161;
          v173 = v171[5695];
          v174 = P(v171 + 4);
          if ( !(v172 + v173) )
            break;
          v175 = v174[5694];
          ++v161;
          v176 = v174[5695];
          v177 = P(v174 + 4);
          if ( !(v175 + v176) )
            break;
          v178 = v177[5694];
          ++v161;
          v179 = v177[5695];
          v180 = P(v177 + 4);
          if ( !(v178 + v179) )
            break;
          v181 = v180[5694];
          ++v161;
          v182 = v180[5695];
          v183 = P(v180 + 4);
          if ( !(v181 + v182) )
            break;
          v184 = v183[5694];
          ++v161;
          v185 = v183[5695];
          v186 = P(v183 + 4);
          if ( !(v184 + v185) )
            break;
          v187 = v186[5694];
          ++v161;
          v188 = v186[5695];
          v189 = P((s32)(v186 + 4));
          if ( !(v187 + v188) )
            break;
          v145 = P((u8*)(v189 + 4));
          ++v161;
          --v162;
        }
        while ( v162 );
        if ( v161 == 50 )
          return 0;
        v190 = P(&(&g_frameCount)[v161]);
        mem<u16>(reinterpret_cast<u8*>(v190) + 5688) = P(v1);
        mem<u8>(reinterpret_cast<u8*>(v190) + 5690) = 1;
        mem<u8>(reinterpret_cast<u8*>(v190) + 5691) = 0;
      }
    }
  }
  else if ( v2 == 0x10000 )
  {
    v92 = P((u8*)&g_frameCount);
    v93 = 0;
    v94 = P(&g_frameCount);
    v95 = 20;
    while ( !(mem<u8>(reinterpret_cast<u8*>(v94) + 5210) + mem<u8>(reinterpret_cast<u8*>(v94) + 5211)) || mem<u16>(reinterpret_cast<u8*>(v94) + 5208) != v1 )
    {
      v96 = mem<u8>(reinterpret_cast<u8*>(v94) + 5214);
      ++v93;
      v97 = mem<u8>(reinterpret_cast<u8*>(v94) + 5215);
      v98 = P(v94 + 1);
      if ( v96 + v97 )
      {
        if ( mem<u16>(reinterpret_cast<u8*>(v98) + 5208) == v1 )
          break;
      }
      v99 = mem<u8>(reinterpret_cast<u8*>(v98) + 5214);
      ++v93;
      v100 = mem<u8>(reinterpret_cast<u8*>(v98) + 5215);
      v101 = P(v98 + 1);
      if ( v99 + v100 )
      {
        if ( mem<u16>(reinterpret_cast<u8*>(v101) + 5208) == v1 )
          break;
      }
      v102 = mem<u8>(reinterpret_cast<u8*>(v101) + 5214);
      ++v93;
      v103 = mem<u8>(reinterpret_cast<u8*>(v101) + 5215);
      v104 = P(v101 + 1);
      if ( v102 + v103 )
      {
        if ( mem<u16>(reinterpret_cast<u8*>(v104) + 5208) == v1 )
          break;
      }
      v105 = mem<u8>(reinterpret_cast<u8*>(v104) + 5214);
      ++v93;
      v106 = mem<u8>(reinterpret_cast<u8*>(v104) + 5215);
      v107 = P(v104 + 1);
      if ( v105 + v106 )
      {
        if ( mem<u16>(reinterpret_cast<u8*>(v107) + 5208) == v1 )
          break;
      }
      v108 = mem<u8>(reinterpret_cast<u8*>(v107) + 5214);
      ++v93;
      v109 = mem<u8>(reinterpret_cast<u8*>(v107) + 5215);
      v110 = P(v107 + 1);
      if ( v108 + v109 )
      {
        if ( mem<u16>(reinterpret_cast<u8*>(v110) + 5208) == v1 )
          break;
      }
      v94 = P(v110 + 1);
      ++v93;
      if ( !--v95 )
      {
        v93 = -1;
        break;
      }
    }
    if ( v93 >= 0 )
    {
      v141 = P(&(&g_frameCount)[v93]);
      v142 = mem<u8>(reinterpret_cast<u8*>(v141) + 5210);
      v143 = mem<u8>(reinterpret_cast<u8*>(v141) + 5211);
      v144 = P((char*)v141 + 5210);
      if ( v142 + v143 >= 9 )
        return 0;
      ++*v144;
    }
    else
    {
      v111 = 0;
      v112 = 12;
      do
      {
        if ( !(v92[5210] + v92[5211]) )
          break;
        v113 = v92[5214];
        ++v111;
        v114 = v92[5215];
        v115 = P(v92 + 4);
        if ( !(v113 + v114) )
          break;
        v116 = v115[5214];
        ++v111;
        v117 = v115[5215];
        v118 = P(v115 + 4);
        if ( !(v116 + v117) )
          break;
        v119 = v118[5214];
        ++v111;
        v120 = v118[5215];
        v121 = P(v118 + 4);
        if ( !(v119 + v120) )
          break;
        v122 = v121[5214];
        ++v111;
        v123 = v121[5215];
        v124 = P(v121 + 4);
        if ( !(v122 + v123) )
          break;
        v125 = v124[5214];
        ++v111;
        v126 = v124[5215];
        v127 = P(v124 + 4);
        if ( !(v125 + v126) )
          break;
        v128 = v127[5214];
        ++v111;
        v129 = v127[5215];
        v130 = P(v127 + 4);
        if ( !(v128 + v129) )
          break;
        v131 = v130[5214];
        ++v111;
        v132 = v130[5215];
        v133 = P(v130 + 4);
        if ( !(v131 + v132) )
          break;
        v134 = v133[5214];
        ++v111;
        v135 = v133[5215];
        v136 = P(v133 + 4);
        if ( !(v134 + v135) )
          break;
        v137 = v136[5214];
        ++v111;
        v138 = v136[5215];
        v139 = P((s32)(v136 + 4));
        if ( !(v137 + v138) )
          break;
        v92 = P((u8*)(v139 + 4));
        ++v111;
        --v112;
      }
      while ( v112 );
      if ( v111 == 120 )
        return 0;
      v140 = P(&(&g_frameCount)[v111]);
      mem<u16>(reinterpret_cast<u8*>(v140) + 5208) = P(v1);
      mem<u8>(reinterpret_cast<u8*>(v140) + 5210) = 1;
      mem<u8>(reinterpret_cast<u8*>(v140) + 5211) = 0;
    }
    dv_flag_on(P((u32*)&G<s32>(0x804A2BEC)), v1, 800);
  }
  else if ( !v2 )
  {
    v5 = P((u8*)&g_frameCount);
    v6 = 0;
    v7 = P(&g_frameCount);
    v8 = 8;
    while ( !(mem<u8>(reinterpret_cast<u8*>(v7) + 4682) + mem<u8>(reinterpret_cast<u8*>(v7) + 4683)) || mem<u16>(reinterpret_cast<u8*>(v7) + 4680) != v1 )
    {
      v9 = mem<u8>(reinterpret_cast<u8*>(v7) + 4686);
      ++v6;
      v10 = mem<u8>(reinterpret_cast<u8*>(v7) + 4687);
      v11 = P(v7 + 1);
      if ( v9 + v10 )
      {
        if ( mem<u16>(reinterpret_cast<u8*>(v11) + 4680) == v1 )
          break;
      }
      v12 = mem<u8>(reinterpret_cast<u8*>(v11) + 4686);
      ++v6;
      v13 = mem<u8>(reinterpret_cast<u8*>(v11) + 4687);
      v14 = P(v11 + 1);
      if ( v12 + v13 )
      {
        if ( mem<u16>(reinterpret_cast<u8*>(v14) + 4680) == v1 )
          break;
      }
      v15 = mem<u8>(reinterpret_cast<u8*>(v14) + 4686);
      ++v6;
      v16 = mem<u8>(reinterpret_cast<u8*>(v14) + 4687);
      v17 = P(v14 + 1);
      if ( v15 + v16 )
      {
        if ( mem<u16>(reinterpret_cast<u8*>(v17) + 4680) == v1 )
          break;
      }
      v7 = P(v17 + 1);
      ++v6;
      if ( !--v8 )
      {
        v6 = -1;
        break;
      }
    }
    if ( v6 >= 0 )
    {
      if ( mem<u8>((gc<u8>(0x804A32AA)) + 1 * (4 * v6)) >= 9u )
        return 0;
      ++mem<u8>((gc<u8>(0x804A32AA)) + 1 * (4 * v6));
    }
    else
    {
      v18 = 0;
      v19 = 4;
      do
      {
        if ( !(v5[4682] + v5[4683]) )
          break;
        v20 = v5[4686];
        ++v18;
        v21 = v5[4687];
        v22 = P(v5 + 4);
        if ( !(v20 + v21) )
          break;
        v23 = v22[4686];
        ++v18;
        v24 = v22[4687];
        v25 = P(v22 + 4);
        if ( !(v23 + v24) )
          break;
        v26 = v25[4686];
        ++v18;
        v27 = v25[4687];
        v28 = P(v25 + 4);
        if ( !(v26 + v27) )
          break;
        v29 = v28[4686];
        ++v18;
        v30 = v28[4687];
        v31 = P(v28 + 4);
        if ( !(v29 + v30) )
          break;
        v32 = v31[4686];
        ++v18;
        v33 = v31[4687];
        v34 = P(v31 + 4);
        if ( !(v32 + v33) )
          break;
        v35 = v34[4686];
        ++v18;
        v36 = v34[4687];
        v37 = P(v34 + 4);
        if ( !(v35 + v36) )
          break;
        v38 = v37[4686];
        ++v18;
        v39 = v37[4687];
        v40 = P(v37 + 4);
        if ( !(v38 + v39) )
          break;
        v5 = P(v40 + 4);
        ++v18;
        --v19;
      }
      while ( v19 );
      if ( v18 == 32 )
        return 0;
      v41 = P(&(&g_frameCount)[v18]);
      mem<u16>(reinterpret_cast<u8*>(v41) + 4680) = P(v1);
      mem<u8>(reinterpret_cast<u8*>(v41) + 4682) = 1;
      mem<u8>(reinterpret_cast<u8*>(v41) + 4683) = 0;
    }
  }
  check_target_data(26);
  return 1;
}

// 800D7C8C item_sub__Fi
s32 item_sub(s32 a1) {
    s32* v1 = nullptr;
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32* v6 = nullptr;
    s32 v7 = 0;
    s32 v8 = 0;
    s32* v9 = nullptr;
    s32 v10 = 0;
    s32 v11 = 0;
    s32* v12 = nullptr;
    u8* v13 = nullptr;

  v1 = P(&g_frameCount);
  v2 = 0;
  v3 = 8;
  while ( !(mem<u8>(reinterpret_cast<u8*>(v1) + 4682) + mem<u8>(reinterpret_cast<u8*>(v1) + 4683)) || mem<u16>(reinterpret_cast<u8*>(v1) + 4680) != a1 )
  {
    v4 = mem<u8>(reinterpret_cast<u8*>(v1) + 4686);
    ++v2;
    v5 = mem<u8>(reinterpret_cast<u8*>(v1) + 4687);
    v6 = P(v1 + 1);
    if ( v4 + v5 )
    {
      if ( mem<u16>(reinterpret_cast<u8*>(v6) + 4680) == a1 )
        break;
    }
    v7 = mem<u8>(reinterpret_cast<u8*>(v6) + 4686);
    ++v2;
    v8 = mem<u8>(reinterpret_cast<u8*>(v6) + 4687);
    v9 = P(v6 + 1);
    if ( v7 + v8 )
    {
      if ( mem<u16>(reinterpret_cast<u8*>(v9) + 4680) == a1 )
        break;
    }
    v10 = mem<u8>(reinterpret_cast<u8*>(v9) + 4686);
    ++v2;
    v11 = mem<u8>(reinterpret_cast<u8*>(v9) + 4687);
    v12 = P(v9 + 1);
    if ( v10 + v11 )
    {
      if ( mem<u16>(reinterpret_cast<u8*>(v12) + 4680) == a1 )
        break;
    }
    v1 = P(v12 + 1);
    ++v2;
    if ( !--v3 )
    {
      v2 = -1;
      break;
    }
  }
  if ( v2 >= 0 )
  {
    a1 = (s32)&g_frameCount;
    v13 = P((char*)(gc<u8>(0x804A32AA)) + 4 * v2);
    if ( *v13 )
    {
      a1 = (u8)*v13;
      *v13 = a1 - 1;
    }
  }
  return a1;
}

// 800D7D7C pl_del__Fi
s32 pl_del(s32 a1) {
    const WholeParty wholeParty;  // port: Solo battles, the fighter alone
    s32 v1 = 0;
    s32* v2 = nullptr;
    s32 v3 = 0;
    s32* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    char* v8 = nullptr;
    s32 v9 = 0;
    s32 v10 = 0;
    s32* v11 = nullptr;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32* v16 = nullptr;
    s32 v17 = 0;
    s32 v18 = 0;
    s32* v19 = nullptr;
    s32 v20 = 0;
    s32 v21 = 0;
    s32* v22 = nullptr;
    s32 v23 = 0;
    s32 v24 = 0;
    s32* v25 = nullptr;
    s32 v26 = 0;
    s32 v27 = 0;
    s32* v28 = nullptr;
    s32* v29 = nullptr;
    s32 v30 = 0;
    s32* v31 = nullptr;
    s32 v32 = 0;
    s32* v33 = nullptr;
    s32 v34 = 0;
    s32 v35 = 0;
    s32 v36 = 0;
    s32 v37 = 0;
    s32* v38 = nullptr;
    s32 v39 = 0;
    s32 v40 = 0;
    s32* v41 = nullptr;
    s32 v42 = 0;
    s32 v43 = 0;
    s32* v44 = nullptr;
    s32 v45 = 0;
    s32 v46 = 0;
    s32* v47 = nullptr;
    s32* v48 = nullptr;
    s32 i = 0;
    s32 v50 = 0;
    s32* v51 = nullptr;
    s32 v52 = 0;
    s32 v53 = 0;
    s32 v54 = 0;
    s32 v55 = 0;
    s32* v56 = nullptr;
    s32 v57 = 0;
    s32 v58 = 0;
    s32* v59 = nullptr;
    s32 v60 = 0;
    s32 v61 = 0;
    s32* v62 = nullptr;
    s32 v63 = 0;
    s32 v64 = 0;
    s32* v65 = nullptr;
    s32* v66 = nullptr;

  if ( party_keeps_member(a1) )  // port: Solo battles, the chosen fighter
    return a1;
  v1 = 0;
  v2 = P(&g_frameCount);
  v3 = mem<u8>(gc<u8>(0x804A3294));
  if ( mem<u8>(gc<u8>(0x804A3294)) > 0 )
  {
    do
    {
      if ( mem<s8>(reinterpret_cast<u8*>(v2) + 4661) == a1 )
        break;
      v2 = P((s32*)((char*)v2 + 1));
      ++v1;
      --v3;
    }
    while ( v3 );
  }
  if ( v1 != mem<u8>(gc<u8>(0x804A3294)) )
  {
    v4 = P(&g_frameCount);
    v5 = 0;
    v6 = mem<u8>(gc<u8>(0x804A3294));
    if ( mem<u8>(gc<u8>(0x804A3294)) > 0 )
    {
      do
      {
        if ( mem<s8>(reinterpret_cast<u8*>(v4) + 4661) == a1 )
          break;
        v4 = P((s32*)((char*)v4 + 1));
        ++v5;
        --v6;
      }
      while ( v6 );
    }
    v7 = v5;
    v8 = P((char*)&g_frameCount + v5);
    while ( v7 < mem<u8>(gc<u8>(0x804A3294)) - 1 )
    {
      ++v7;
      v8[4661] = v8[4662];
      ++v8;
    }
    v9 = 53 * a1;
    --mem<u8>(gc<u8>(0x804A3294));
    v10 = shiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * a1 + 832)));
    if ( (v10 & 0x8000u) == 0 )
    {
      v11 = P(&g_frameCount);
      v12 = 0;
      v13 = 20;
      while ( !(mem<u8>(reinterpret_cast<u8*>(v11) + 5210) + mem<u8>(reinterpret_cast<u8*>(v11) + 5211)) || mem<u16>(reinterpret_cast<u8*>(v11) + 5208) != v10 )
      {
        v14 = mem<u8>(reinterpret_cast<u8*>(v11) + 5214);
        ++v12;
        v15 = mem<u8>(reinterpret_cast<u8*>(v11) + 5215);
        v16 = P(v11 + 1);
        if ( v14 + v15 )
        {
          if ( mem<u16>(reinterpret_cast<u8*>(v16) + 5208) == v10 )
            break;
        }
        v17 = mem<u8>(reinterpret_cast<u8*>(v16) + 5214);
        ++v12;
        v18 = mem<u8>(reinterpret_cast<u8*>(v16) + 5215);
        v19 = P(v16 + 1);
        if ( v17 + v18 )
        {
          if ( mem<u16>(reinterpret_cast<u8*>(v19) + 5208) == v10 )
            break;
        }
        v20 = mem<u8>(reinterpret_cast<u8*>(v19) + 5214);
        ++v12;
        v21 = mem<u8>(reinterpret_cast<u8*>(v19) + 5215);
        v22 = P(v19 + 1);
        if ( v20 + v21 )
        {
          if ( mem<u16>(reinterpret_cast<u8*>(v22) + 5208) == v10 )
            break;
        }
        v23 = mem<u8>(reinterpret_cast<u8*>(v22) + 5214);
        ++v12;
        v24 = mem<u8>(reinterpret_cast<u8*>(v22) + 5215);
        v25 = P(v22 + 1);
        if ( v23 + v24 )
        {
          if ( mem<u16>(reinterpret_cast<u8*>(v25) + 5208) == v10 )
            break;
        }
        v26 = mem<u8>(reinterpret_cast<u8*>(v25) + 5214);
        ++v12;
        v27 = mem<u8>(reinterpret_cast<u8*>(v25) + 5215);
        v28 = P(v25 + 1);
        if ( v26 + v27 )
        {
          if ( mem<u16>(reinterpret_cast<u8*>(v28) + 5208) == v10 )
            break;
        }
        v11 = P(v28 + 1);
        ++v12;
        if ( !--v13 )
        {
          v12 = -1;
          break;
        }
      }
      if ( v12 != -1 )
      {
        v29 = P(&(&g_frameCount)[v12]);
        --mem<u8>(reinterpret_cast<u8*>(v29) + 5211);
        ++mem<u8>(reinterpret_cast<u8*>(v29) + 5210);
      }
    }
    v30 = 0;
    a1 = (s32)&(&g_frameCount)[v9];
    v31 = P(&(&g_frameCount)[v9]);
    do
    {
      v32 = mem<s16>(reinterpret_cast<u8*>(v31) + 3330);
      if ( (v32 & 0x8000u) == 0 )
      {
        v33 = P(&g_frameCount);
        v34 = 0;
        v35 = 10;
        while ( !(mem<u8>(reinterpret_cast<u8*>(v33) + 5690) + mem<u8>(reinterpret_cast<u8*>(v33) + 5691)) || mem<u16>(reinterpret_cast<u8*>(v33) + 5688) != v32 )
        {
          v36 = mem<u8>(reinterpret_cast<u8*>(v33) + 5694);
          ++v34;
          v37 = mem<u8>(reinterpret_cast<u8*>(v33) + 5695);
          v38 = P(v33 + 1);
          if ( v36 + v37 )
          {
            if ( mem<u16>(reinterpret_cast<u8*>(v38) + 5688) == v32 )
              break;
          }
          v39 = mem<u8>(reinterpret_cast<u8*>(v38) + 5694);
          ++v34;
          v40 = mem<u8>(reinterpret_cast<u8*>(v38) + 5695);
          v41 = P(v38 + 1);
          if ( v39 + v40 )
          {
            if ( mem<u16>(reinterpret_cast<u8*>(v41) + 5688) == v32 )
              break;
          }
          v42 = mem<u8>(reinterpret_cast<u8*>(v41) + 5694);
          ++v34;
          v43 = mem<u8>(reinterpret_cast<u8*>(v41) + 5695);
          v44 = P(v41 + 1);
          if ( v42 + v43 )
          {
            if ( mem<u16>(reinterpret_cast<u8*>(v44) + 5688) == v32 )
              break;
          }
          v45 = mem<u8>(reinterpret_cast<u8*>(v44) + 5694);
          ++v34;
          v46 = mem<u8>(reinterpret_cast<u8*>(v44) + 5695);
          v47 = P(v44 + 1);
          if ( v45 + v46 )
          {
            if ( mem<u16>(reinterpret_cast<u8*>(v47) + 5688) == v32 )
              break;
          }
          v33 = P(v47 + 1);
          ++v34;
          if ( !--v35 )
          {
            v34 = -1;
            break;
          }
        }
        if ( v34 != -1 )
        {
          v48 = P(&(&g_frameCount)[v34]);
          --mem<u8>(reinterpret_cast<u8*>(v48) + 5691);
          ++mem<u8>(reinterpret_cast<u8*>(v48) + 5690);
        }
      }
      ++v30;
      v31 = P((s32*)((char*)v31 + 2));
    }
    while ( v30 < 2 );
    for ( i = 0; i < 4; ++i )
    {
      v50 = mem<s16>(a1 + 3336);
      if ( (v50 & 0x8000u) == 0 )
      {
        v51 = P(&g_frameCount);
        v52 = 0;
        v53 = 20;
        while ( !(mem<u8>(reinterpret_cast<u8*>(v51) + 4810) + mem<u8>(reinterpret_cast<u8*>(v51) + 4811)) || mem<u16>(reinterpret_cast<u8*>(v51) + 4808) != v50 )
        {
          v54 = mem<u8>(reinterpret_cast<u8*>(v51) + 4814);
          ++v52;
          v55 = mem<u8>(reinterpret_cast<u8*>(v51) + 4815);
          v56 = P(v51 + 1);
          if ( v54 + v55 )
          {
            if ( mem<u16>(reinterpret_cast<u8*>(v56) + 4808) == v50 )
              break;
          }
          v57 = mem<u8>(reinterpret_cast<u8*>(v56) + 4814);
          ++v52;
          v58 = mem<u8>(reinterpret_cast<u8*>(v56) + 4815);
          v59 = P(v56 + 1);
          if ( v57 + v58 )
          {
            if ( mem<u16>(reinterpret_cast<u8*>(v59) + 4808) == v50 )
              break;
          }
          v60 = mem<u8>(reinterpret_cast<u8*>(v59) + 4814);
          ++v52;
          v61 = mem<u8>(reinterpret_cast<u8*>(v59) + 4815);
          v62 = P(v59 + 1);
          if ( v60 + v61 )
          {
            if ( mem<u16>(reinterpret_cast<u8*>(v62) + 4808) == v50 )
              break;
          }
          v63 = mem<u8>(reinterpret_cast<u8*>(v62) + 4814);
          ++v52;
          v64 = mem<u8>(reinterpret_cast<u8*>(v62) + 4815);
          v65 = P(v62 + 1);
          if ( v63 + v64 )
          {
            if ( mem<u16>(reinterpret_cast<u8*>(v65) + 4808) == v50 )
              break;
          }
          v51 = P(v65 + 1);
          ++v52;
          if ( !--v53 )
          {
            v52 = -1;
            break;
          }
        }
        if ( v52 != -1 )
        {
          v66 = P(&(&g_frameCount)[v52]);
          --mem<u8>(reinterpret_cast<u8*>(v66) + 4811);
          ++mem<u8>(reinterpret_cast<u8*>(v66) + 4810);
        }
      }
      a1 += 2;
    }
  }
  return a1;
}

// 800D81F8 pl_add__Fi
s32 pl_add(s32 a1) {
    const WholeParty wholeParty;  // port: Solo battles, the fighter alone
    s32 result = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    char* v5 = nullptr;
    s32 v6 = 0;
    s32* v7 = nullptr;
    s32 v8 = 0;
    s32 v9 = 0;
    s32* v10 = nullptr;
    s32* v11 = nullptr;
    s32 v12 = 0;
    s32* v13 = nullptr;
    s32* v14 = nullptr;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    s32* v18 = nullptr;
    u32* v19 = nullptr;
    s16 v20 = 0;
    s32 v21 = 0;
    s32 v22 = 0;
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
    u32 v70 = 0;
    s32* v71 = nullptr;
    s32 v72 = 0;
    s32 v73 = 0;
    s32* v74 = nullptr;
    s32* v75 = nullptr;
    s32* v76 = nullptr;
    s32 v77 = 0;
    s32 v78 = 0;
    s32 v79 = 0;
    s32* v80 = nullptr;
    s32 v81 = 0;
    s16 v82 = 0;
    s32 v83 = 0;
    s32 v84 = 0;
    s32 v85 = 0;
    u32 v86 = 0;
    s32* v87 = nullptr;
    s32* v88 = nullptr;
    s32 v89 = 0;
    s32 v90 = 0;
    s32 v91 = 0;
    s32* v92 = nullptr;
    s32 v93 = 0;
    s16 v94 = 0;
    s32 v95 = 0;
    s32 v96 = 0;
    s32 v97 = 0;
    s32* v98 = nullptr;
    s32 v99 = 0;
    s16 v100 = 0;
    s32 v101 = 0;
    s16 v102 = 0;
    s16 v103 = 0;
    u32 v104 = 0;
    s32* v105 = nullptr;
    s32* v106 = nullptr;
    s32 v107 = 0;
    s32 v108 = 0;
    s32 v109 = 0;
    s32* v110 = nullptr;
    s32 v111 = 0;
    s16 v112 = 0;
    s32 v113 = 0;
    s32 v114 = 0;
    s32 v115 = 0;
    s32 v116 = 0;
    s32* v117 = nullptr;
    s32* v118 = nullptr;
    s32 v119 = 0;
    s32 i = 0;
    s32 v121 = 0;
    s32 v122 = 0;
    s32* v123 = nullptr;
    s32 v124 = 0;
    s32 v125 = 0;
    s32 v126 = 0;
    s32 v127 = 0;
    s32 v128 = 0;
    s32* v129 = nullptr;
    s32 v130 = 0;
    s32 v131 = 0;
    s32* v132 = nullptr;
    s32 v133 = 0;
    s32 v134 = 0;
    s32* v135 = nullptr;
    s32 v136 = 0;
    s32 v137 = 0;
    s32* v138 = nullptr;
    s32 v139 = 0;
    s32 v140 = 0;
    s32* v141 = nullptr;
    s32 v142 = 0;
    s32* v143 = nullptr;
    s32 v144 = 0;
    s32 v145 = 0;
    s32 v146 = 0;
    s32 v147 = 0;
    s32 v148 = 0;
    s32* v149 = nullptr;
    s32 v150 = 0;
    s32 v151 = 0;
    s32* v152 = nullptr;
    s32 v153 = 0;
    s32 v154 = 0;
    s32* v155 = nullptr;
    s32 v156 = 0;
    s32 v157 = 0;
    s32* v158 = nullptr;
    s32 v159 = 0;
    s32 v160 = 0;
    s32* v161 = nullptr;
    s32* v162 = nullptr;
    s32 v163 = 0;
    s32 v164 = 0;
    s32 v165 = 0;
    s32 v166 = 0;
    s32 v167 = 0;
    s32* v168 = nullptr;
    s32 v169 = 0;
    s32 v170 = 0;
    s32* v171 = nullptr;
    s32 v172 = 0;
    s32 v173 = 0;
    s32* v174 = nullptr;
    s32 v175 = 0;
    s32 v176 = 0;
    s32* v177 = nullptr;
    s32 v178 = 0;
    s32 v179 = 0;
    s32* v180 = nullptr;
    s32 v181 = 0;
    s32* v182 = nullptr;
    s32* v183 = nullptr;
    s32* v184 = nullptr;
    s32 v185 = 0;
    s32* v186 = nullptr;
    s32 v187 = 0;
    s32 v188 = 0;
    s32 v189 = 0;
    s32 v190 = 0;
    s32* v191 = nullptr;
    s32 v192 = 0;
    s32 v193 = 0;
    s32* v194 = nullptr;
    s32 v195 = 0;
    s32 v196 = 0;
    s32* v197 = nullptr;
    s32 v198 = 0;
    s32 v199 = 0;
    s32* v200 = nullptr;
    s32* v201 = nullptr;
    s32 j = 0;
    s32 v203 = 0;
    s32* v204 = nullptr;
    s32 v205 = 0;
    s32 v206 = 0;
    s32 v207 = 0;
    s32 v208 = 0;
    s32* v209 = nullptr;
    s32 v210 = 0;
    s32 v211 = 0;
    s32* v212 = nullptr;
    s32 v213 = 0;
    s32 v214 = 0;
    s32* v215 = nullptr;
    s32 v216 = 0;
    s32 v217 = 0;
    s32* v218 = nullptr;
    s32* v219 = nullptr;

  const bool ngKeep = a1 < 16 && ngplus_keep_on_join(a1);  // port: New Game+
  v3 = a1 & 0xF;
  result = (s32)&g_frameCount;
  v4 = mem<u8>(gc<u8>(0x804A3294));
  if ( mem<u8>(gc<u8>(0x804A3294)) <= 0 )
  {
LABEL_4:
    v5 = P((char*)&g_frameCount + mem<u8>(gc<u8>(0x804A3294))++);
    v5[4661] = v3;
    if ( ngKeep )
    {
      // port: New Game+: the carried status block stays (its equipment is taken from the stock below)
    }
    else if ( a1 == 33 )
    {
      v6 = 53 * v3;
      v7 = P(&(&g_frameCount)[53 * v3]);
      v8 = mem<s32>(v7 + (787));
      v9 = mem<s32>(v7 + (786));
      v10 = P((gc<u8>(0x804A2CA8) + 4 * (53 * v3)));
      if ( v8 != 1 )
      {
        v11 = P(v10 - 1);
        v13 = P((gc<u8>(0x804A2CB0) + 4 * (53 * v3)));
        v12 = mem<s32>(gc<u8>(0x804A2060) + 4 * (v6 + 788));
        v14 = P((s32*)(gc<u8>(0x80328200)));
        v15 = 23;
        do
        {
          v16 = mem<s32>(v14 + (1));
          v14 += 2;
          v17 = mem<s32>(v14);
          mem<s32>(v11 + (1)) = P(v16);
          v11 += 2;
          mem<s32>(v11) = P(v17);
          --v15;
        }
        while ( v15 );
        v18 = P(&(&g_frameCount)[v6]);
        v19 = P((gc<u8>(0x80327C38) + 4 * (v6)));
        mem<u16>(reinterpret_cast<u8*>(v18) + 3328) = P(mem<s16>(gc<u8>(0x803282BC)));
        v20 = mem<s16>(gc<u8>(0x803282C2));
        mem<s32>((char*)v18 + 3330) = P(mem<s32>(gc<u8>(0x803282BE)));
        v21 = mem<s32>(gc<u8>(0x803282C4));
        mem<u16>(reinterpret_cast<u8*>(v18) + 3334) = P(v20);
        v22 = mem<s32>(gc<u8>(0x803282C8));
        mem<s32>(v18 + (834)) = P(v21);
        v23 = mem<s32>(gc<u8>(0x803282CC));
        mem<s32>(v18 + (835)) = P(v22);
        v22 = set_loword(v22, mem<s16>(gc<u8>(0x803282D0)));
        mem<s32>(v18 + (836)) = P(v23);
        v23 = set_loword(v23, mem<s16>(gc<u8>(0x803282D2)));
        mem<u16>(reinterpret_cast<u8*>(v18) + 3348) = P(v22);
        v22 = set_loword(v22, mem<s16>(gc<u8>(0x803282D4)));
        mem<u16>(reinterpret_cast<u8*>(v18) + 3350) = P(v23);
        v23 = set_loword(v23, mem<s16>(gc<u8>(0x803282D6)));
        mem<u16>(reinterpret_cast<u8*>(v18) + 3352) = P(v22);
        v24 = mem<s32>(gc<u8>(0x80327C38) + 4 * (53 * v3));
        mem<u16>(reinterpret_cast<u8*>(v18) + 3354) = P(v23);
        v25 = mem<u32>(v19 + (1));
        mem<s32>(v10) = P(v24);
        v26 = mem<u32>(v19 + (2));
        mem<u32>((gc<u8>(0x804A2CAC)) + 4 * (53 * v3)) = P(v25);
        v27 = mem<u32>(v19 + (3));
        mem<s32>(v13) = P(v26);
        v28 = mem<u32>(v19 + (4));
        mem<s32>(v18 + (789)) = P(v27);
        v29 = mem<u32>(v19 + (5));
        mem<s32>(v18 + (790)) = P(v28);
        v30 = mem<u32>(v19 + (6));
        mem<s32>(v18 + (791)) = P(v29);
        v31 = mem<u32>(v19 + (7));
        mem<s32>(v18 + (792)) = P(v30);
        v32 = mem<u32>(v19 + (8));
        mem<s32>(v18 + (793)) = P(v31);
        v33 = mem<u32>(v19 + (9));
        mem<s32>(v18 + (794)) = P(v32);
        v34 = mem<u32>(v19 + (10));
        mem<s32>(v18 + (795)) = P(v33);
        v35 = mem<u32>(v19 + (11));
        mem<s32>(v18 + (796)) = P(v34);
        v36 = mem<u32>(v19 + (12));
        mem<s32>(v18 + (797)) = P(v35);
        v37 = mem<u32>(v19 + (13));
        mem<s32>(v18 + (798)) = P(v36);
        v38 = mem<u32>(v19 + (14));
        mem<s32>(v18 + (799)) = P(v37);
        v39 = mem<u32>(v19 + (15));
        mem<s32>(v18 + (800)) = P(v38);
        v40 = mem<u32>(v19 + (16));
        mem<s32>(v18 + (801)) = P(v39);
        v41 = mem<u32>(v19 + (17));
        mem<s32>(v18 + (802)) = P(v40);
        v42 = mem<u32>(v19 + (18));
        mem<s32>(v18 + (803)) = P(v41);
        mem<s32>(v18 + (804)) = P(v42);
        v43 = mem<u32>(v19 + (20));
        mem<s32>(v18 + (805)) = P(mem<u32>(v19 + (19)));
        v44 = mem<u32>(v19 + (21));
        mem<s32>(v18 + (806)) = P(v43);
        v45 = mem<u32>(v19 + (22));
        mem<s32>(v18 + (807)) = P(v44);
        v46 = mem<u32>(v19 + (23));
        mem<s32>(v18 + (808)) = P(v45);
        v47 = mem<u32>(v19 + (24));
        mem<s32>(v18 + (809)) = P(v46);
        v48 = mem<u32>(v19 + (25));
        mem<s32>(v18 + (810)) = P(v47);
        v49 = mem<u32>(v19 + (26));
        mem<s32>(v18 + (811)) = P(v48);
        v50 = mem<u32>(v19 + (27));
        mem<s32>(v18 + (812)) = P(v49);
        v51 = mem<u32>(v19 + (28));
        mem<s32>(v18 + (813)) = P(v50);
        v52 = mem<u32>(v19 + (29));
        mem<s32>(v18 + (814)) = P(v51);
        v53 = mem<u32>(v19 + (30));
        mem<s32>(v18 + (815)) = P(v52);
        v54 = mem<u32>(v19 + (31));
        mem<s32>(v18 + (816)) = P(v53);
        v55 = mem<u32>(v19 + (32));
        mem<s32>(v18 + (817)) = P(v54);
        v56 = mem<u32>(v19 + (33));
        mem<s32>(v18 + (818)) = P(v55);
        v57 = mem<u32>(v19 + (34));
        mem<s32>(v18 + (819)) = P(v56);
        v58 = mem<u32>(v19 + (35));
        mem<s32>(v18 + (820)) = P(v57);
        v59 = mem<u32>(v19 + (36));
        mem<s32>(v18 + (821)) = P(v58);
        v60 = mem<u32>(v19 + (37));
        mem<s32>(v18 + (822)) = P(v59);
        v61 = mem<u32>(v19 + (38));
        mem<s32>(v18 + (823)) = P(v60);
        v62 = mem<u32>(v19 + (39));
        mem<s32>(v18 + (824)) = P(v61);
        v63 = mem<u32>(v19 + (40));
        mem<s32>(v18 + (825)) = P(v62);
        v64 = mem<u32>(v19 + (41));
        mem<s32>(v18 + (826)) = P(v63);
        v65 = mem<u32>(v19 + (42));
        mem<s32>(v18 + (827)) = P(v64);
        v66 = mem<u32>(v19 + (43));
        mem<s32>(v18 + (828)) = P(v65);
        v67 = mem<u32>(v19 + (44));
        mem<s32>(v18 + (829)) = P(v66);
        v68 = mem<u32>(v19 + (45));
        mem<s32>(v18 + (830)) = P(v67);
        v69 = mem<s32>(gc<u8>(0x8032820C));
        mem<s32>(v18 + (831)) = P(v68);
        mem<s32>(v13) = P(v69);
        mem<s32>(v10) = P(v9);
        mem<s32>(v13) += v12;
      }
    }
    else if ( a1 == 19 )
    {
      v70 = 53 * v3;
      v71 = P(&(&g_frameCount)[53 * v3]);
      v72 = mem<s32>(v71 + (787));
      v73 = mem<s32>(v71 + (786));
      v74 = P((gc<u8>(0x804A2CA8) + 4 * (53 * v3)));
      if ( v72 != 3 )
      {
        v75 = P(v74 - 1);
        v76 = P((gc<u8>(0x80327C38) + 4 * (v70 - 1)));
        v77 = 23;
        do
        {
          v78 = mem<s32>(v76 + (1));
          v76 += 2;
          v79 = mem<s32>(v76);
          mem<s32>(v75 + (1)) = P(v78);
          v75 += 2;
          mem<s32>(v75) = P(v79);
          --v77;
        }
        while ( v77 );
        v80 = P(&(&g_frameCount)[v70]);
        v81 = mem<u32>((char*)(gc<u8>(0x80327C38) + 4 * (v70 + 46)) + 2);
        mem<u16>(reinterpret_cast<u8*>(v80) + 3328) = P(hiword(mem<s32>(gc<u8>(0x80327C38) + 4 * (v70 + 46))));
        v82 = mem<s32>(gc<u8>(0x80327C38) + 4 * (v70 + 47));
        mem<s32>((char*)v80 + 3330) = P(v81);
        v83 = mem<s32>(gc<u8>(0x80327C38) + 4 * (v70 + 48));
        mem<u16>(reinterpret_cast<u8*>(v80) + 3334) = P(v82);
        v84 = mem<s32>(gc<u8>(0x80327C38) + 4 * (v70 + 49));
        mem<s32>(v80 + (834)) = P(v83);
        v85 = mem<s32>(gc<u8>(0x80327C38) + 4 * (v70 + 50));
        mem<s32>(v80 + (835)) = P(v84);
        v84 = set_loword(v84, hiword(mem<s32>(gc<u8>(0x80327C38) + 4 * (v70 + 51))));
        mem<s32>(v80 + (836)) = P(v85);
        v85 = set_loword(v85, mem<s32>(gc<u8>(0x80327C38) + 4 * (v70 + 51)));
        mem<u16>(reinterpret_cast<u8*>(v80) + 3348) = P(v84);
        v84 = set_loword(v84, hiword(mem<s32>(gc<u8>(0x80327C38) + 4 * (v70 + 52))));
        mem<u16>(reinterpret_cast<u8*>(v80) + 3350) = P(v85);
        v85 = set_loword(v85, mem<s32>(gc<u8>(0x80327C38) + 4 * (v70 + 52)));
        mem<u16>(reinterpret_cast<u8*>(v80) + 3352) = P(v84);
        mem<u16>(reinterpret_cast<u8*>(v80) + 3354) = P(v85);
        mem<s32>(v74) = P(v73);
      }
    }
    else
    {
      if ( a1 == 17 )
      {
        v86 = 53 * v3;
        if ( mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * v3 + 787)) != 1 )
        {
          v87 = P((gc<u8>(0x804A2CA4) + 4 * (53 * v3)));
          v88 = P((gc<u8>(0x80327C38) + 4 * (v86 - 1)));
          v89 = 23;
          do
          {
            v90 = mem<s32>(v88 + (1));
            v88 += 2;
            v91 = mem<s32>(v88);
            mem<s32>(v87 + (1)) = P(v90);
            v87 += 2;
            mem<s32>(v87) = P(v91);
            --v89;
          }
          while ( v89 );
          v92 = P(&(&g_frameCount)[v86]);
          v93 = mem<u32>((char*)(gc<u8>(0x80327C38) + 4 * (v86 + 46)) + 2);
          mem<u16>(reinterpret_cast<u8*>(v92) + 3328) = P(hiword(mem<s32>(gc<u8>(0x80327C38) + 4 * (v86 + 46))));
          v94 = mem<s32>(gc<u8>(0x80327C38) + 4 * (v86 + 47));
          mem<s32>((char*)v92 + 3330) = P(v93);
          v95 = mem<s32>(gc<u8>(0x80327C38) + 4 * (v86 + 48));
          mem<u16>(reinterpret_cast<u8*>(v92) + 3334) = P(v94);
          v96 = mem<s32>(gc<u8>(0x80327C38) + 4 * (v86 + 49));
          mem<s32>(v92 + (834)) = P(v95);
          v97 = mem<s32>(gc<u8>(0x80327C38) + 4 * (v86 + 50));
          mem<s32>(v92 + (835)) = P(v96);
          v96 = set_loword(v96, hiword(mem<s32>(gc<u8>(0x80327C38) + 4 * (v86 + 51))));
          mem<s32>(v92 + (836)) = P(v97);
          v97 = set_loword(v97, mem<s32>(gc<u8>(0x80327C38) + 4 * (v86 + 51)));
          mem<u16>(reinterpret_cast<u8*>(v92) + 3348) = P(v96);
          v96 = set_loword(v96, hiword(mem<s32>(gc<u8>(0x80327C38) + 4 * (v86 + 52))));
          mem<u16>(reinterpret_cast<u8*>(v92) + 3350) = P(v97);
          v97 = set_loword(v97, mem<s32>(gc<u8>(0x80327C38) + 4 * (v86 + 52)));
          mem<u16>(reinterpret_cast<u8*>(v92) + 3352) = P(v96);
          mem<u16>(reinterpret_cast<u8*>(v92) + 3354) = P(v97);
        }
        v98 = P(&(&g_frameCount)[v86]);
        v99 = mem<s32>(gc<u8>(0x804A2060) + 4 * (v86 + 788));
        v100 = mem<s16>(gc<u8>(0x803282BC));
        v101 = v99 + mem<s32>(gc<u8>(0x8032820C));
        v99 = set_loword(v99, hiword(mem<s32>(gc<u8>(0x803282BE))));
        mem<s32>(v98 + (788)) = P(v101);
        v101 = set_loword(v101, mem<s32>(gc<u8>(0x803282BE)));
        mem<u16>(reinterpret_cast<u8*>(v98) + 3328) = P(v100);
        v102 = hiword(mem<s32>(gc<u8>(0x803282C4)));
        mem<u16>(reinterpret_cast<u8*>(v98) + 3330) = P(v99);
        v99 = set_loword(v99, mem<s32>(gc<u8>(0x803282C4)));
        mem<u16>(reinterpret_cast<u8*>(v98) + 3332) = P(v101);
        v101 = set_loword(v101, hiword(mem<s32>(gc<u8>(0x803282C8))));
        mem<u16>(reinterpret_cast<u8*>(v98) + 3336) = P(v102);
        v103 = mem<s32>(gc<u8>(0x803282C8));
        mem<u16>(reinterpret_cast<u8*>(v98) + 3338) = P(v99);
        mem<u16>(reinterpret_cast<u8*>(v98) + 3340) = P(v101);
        mem<u16>(reinterpret_cast<u8*>(v98) + 3342) = P(v103);
      }
      else
      {
        v104 = 53 * v3;
        v105 = P((gc<u8>(0x804A2CA4) + 4 * (53 * v3)));
        v106 = P((gc<u8>(0x80327C38) + 4 * (53 * v3 - 1)));
        v107 = 23;
        do
        {
          v108 = mem<s32>(v106 + (1));
          v106 += 2;
          v109 = mem<s32>(v106);
          mem<s32>(v105 + (1)) = P(v108);
          v105 += 2;
          mem<s32>(v105) = P(v109);
          --v107;
        }
        while ( v107 );
        v110 = P(&(&g_frameCount)[v104]);
        v111 = mem<u32>((char*)(gc<u8>(0x80327C38) + 4 * (v104 + 46)) + 2);
        mem<u16>(reinterpret_cast<u8*>(v110) + 3328) = P(hiword(mem<s32>(gc<u8>(0x80327C38) + 4 * (v104 + 46))));
        v112 = mem<s32>(gc<u8>(0x80327C38) + 4 * (v104 + 47));
        mem<s32>((char*)v110 + 3330) = P(v111);
        v113 = mem<s32>(gc<u8>(0x80327C38) + 4 * (v104 + 48));
        mem<u16>(reinterpret_cast<u8*>(v110) + 3334) = P(v112);
        v114 = mem<s32>(gc<u8>(0x80327C38) + 4 * (v104 + 49));
        mem<s32>(v110 + (834)) = P(v113);
        v115 = mem<s32>(gc<u8>(0x80327C38) + 4 * (v104 + 50));
        mem<s32>(v110 + (835)) = P(v114);
        v114 = set_loword(v114, hiword(mem<s32>(gc<u8>(0x80327C38) + 4 * (v104 + 51))));
        mem<s32>(v110 + (836)) = P(v115);
        v115 = set_loword(v115, mem<s32>(gc<u8>(0x80327C38) + 4 * (v104 + 51)));
        mem<u16>(reinterpret_cast<u8*>(v110) + 3348) = P(v114);
        v114 = set_loword(v114, hiword(mem<s32>(gc<u8>(0x80327C38) + 4 * (v104 + 52))));
        mem<u16>(reinterpret_cast<u8*>(v110) + 3350) = P(v115);
        v115 = set_loword(v115, mem<s32>(gc<u8>(0x80327C38) + 4 * (v104 + 52)));
        mem<u16>(reinterpret_cast<u8*>(v110) + 3352) = P(v114);
        mem<u16>(reinterpret_cast<u8*>(v110) + 3354) = P(v115);
      }
      item_add(shiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * v3 + 832))) | 0x10000);
      v116 = 0;
      v117 = P(&(&g_frameCount)[53 * v3]);
      v118 = P(v117);
      do
      {
        v119 = mem<s16>(reinterpret_cast<u8*>(v118) + 3330);
        if ( v119 >= 0 )
          item_add(v119 | 0x30000);
        ++v116;
        v118 = P((s32*)((char*)v118 + 2));
      }
      while ( v116 < 2 );
      for ( i = 0; i < 4; ++i )
      {
        v121 = mem<s16>(reinterpret_cast<u8*>(v117) + 3336);
        if ( v121 >= 0 )
          item_add(v121 | 0x20000);
        v117 = P((s32*)((char*)v117 + 2));
      }
    }
    randomizer_on_join(a1);  // port: the randomizer's starting equipment
    v122 = 53 * v3;
    v123 = P(&g_frameCount);
    v124 = shiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * v3 + 832)));
    v125 = 0;
    v126 = 20;
    while ( !(mem<u8>(reinterpret_cast<u8*>(v123) + 5210) + mem<u8>(reinterpret_cast<u8*>(v123) + 5211)) || mem<u16>(reinterpret_cast<u8*>(v123) + 5208) != v124 )
    {
      v127 = mem<u8>(reinterpret_cast<u8*>(v123) + 5214);
      ++v125;
      v128 = mem<u8>(reinterpret_cast<u8*>(v123) + 5215);
      v129 = P(v123 + 1);
      if ( v127 + v128 )
      {
        if ( mem<u16>(reinterpret_cast<u8*>(v129) + 5208) == v124 )
          break;
      }
      v130 = mem<u8>(reinterpret_cast<u8*>(v129) + 5214);
      ++v125;
      v131 = mem<u8>(reinterpret_cast<u8*>(v129) + 5215);
      v132 = P(v129 + 1);
      if ( v130 + v131 )
      {
        if ( mem<u16>(reinterpret_cast<u8*>(v132) + 5208) == v124 )
          break;
      }
      v133 = mem<u8>(reinterpret_cast<u8*>(v132) + 5214);
      ++v125;
      v134 = mem<u8>(reinterpret_cast<u8*>(v132) + 5215);
      v135 = P(v132 + 1);
      if ( v133 + v134 )
      {
        if ( mem<u16>(reinterpret_cast<u8*>(v135) + 5208) == v124 )
          break;
      }
      v136 = mem<u8>(reinterpret_cast<u8*>(v135) + 5214);
      ++v125;
      v137 = mem<u8>(reinterpret_cast<u8*>(v135) + 5215);
      v138 = P(v135 + 1);
      if ( v136 + v137 )
      {
        if ( mem<u16>(reinterpret_cast<u8*>(v138) + 5208) == v124 )
          break;
      }
      v139 = mem<u8>(reinterpret_cast<u8*>(v138) + 5214);
      ++v125;
      v140 = mem<u8>(reinterpret_cast<u8*>(v138) + 5215);
      v141 = P(v138 + 1);
      if ( v139 + v140 )
      {
        if ( mem<u16>(reinterpret_cast<u8*>(v141) + 5208) == v124 )
          break;
      }
      v123 = P(v141 + 1);
      ++v125;
      if ( !--v126 )
      {
        v125 = -1;
        break;
      }
    }
    v142 = v125;
    if ( v125 == -1 )
    {
      v143 = P(&g_frameCount);
      v144 = 0;
      v145 = shiword(mem<s32>(gc<u8>(0x80327C38) + 4 * (53 * v3 + 46)));
      v146 = 20;
      while ( !(mem<u8>(reinterpret_cast<u8*>(v143) + 5210) + mem<u8>(reinterpret_cast<u8*>(v143) + 5211)) || mem<u16>(reinterpret_cast<u8*>(v143) + 5208) != v145 )
      {
        v147 = mem<u8>(reinterpret_cast<u8*>(v143) + 5214);
        ++v144;
        v148 = mem<u8>(reinterpret_cast<u8*>(v143) + 5215);
        v149 = P(v143 + 1);
        if ( v147 + v148 )
        {
          if ( mem<u16>(reinterpret_cast<u8*>(v149) + 5208) == v145 )
            break;
        }
        v150 = mem<u8>(reinterpret_cast<u8*>(v149) + 5214);
        ++v144;
        v151 = mem<u8>(reinterpret_cast<u8*>(v149) + 5215);
        v152 = P(v149 + 1);
        if ( v150 + v151 )
        {
          if ( mem<u16>(reinterpret_cast<u8*>(v152) + 5208) == v145 )
            break;
        }
        v153 = mem<u8>(reinterpret_cast<u8*>(v152) + 5214);
        ++v144;
        v154 = mem<u8>(reinterpret_cast<u8*>(v152) + 5215);
        v155 = P(v152 + 1);
        if ( v153 + v154 )
        {
          if ( mem<u16>(reinterpret_cast<u8*>(v155) + 5208) == v145 )
            break;
        }
        v156 = mem<u8>(reinterpret_cast<u8*>(v155) + 5214);
        ++v144;
        v157 = mem<u8>(reinterpret_cast<u8*>(v155) + 5215);
        v158 = P(v155 + 1);
        if ( v156 + v157 )
        {
          if ( mem<u16>(reinterpret_cast<u8*>(v158) + 5208) == v145 )
            break;
        }
        v159 = mem<u8>(reinterpret_cast<u8*>(v158) + 5214);
        ++v144;
        v160 = mem<u8>(reinterpret_cast<u8*>(v158) + 5215);
        v161 = P(v158 + 1);
        if ( v159 + v160 )
        {
          if ( mem<u16>(reinterpret_cast<u8*>(v161) + 5208) == v145 )
            break;
        }
        v143 = P(v161 + 1);
        ++v144;
        if ( !--v146 )
        {
          v144 = -1;
          break;
        }
      }
      v142 = v144;
      if ( v144 == -1 )
      {
        item_add(v145 | 0x10000);
        v162 = P(&g_frameCount);
        v163 = shiword(mem<s32>(gc<u8>(0x80327C38) + 4 * (53 * v3 + 46)));
        v164 = 0;
        v165 = 20;
        while ( !(mem<u8>(reinterpret_cast<u8*>(v162) + 5210) + mem<u8>(reinterpret_cast<u8*>(v162) + 5211)) || mem<u16>(reinterpret_cast<u8*>(v162) + 5208) != v163 )
        {
          v166 = mem<u8>(reinterpret_cast<u8*>(v162) + 5214);
          ++v164;
          v167 = mem<u8>(reinterpret_cast<u8*>(v162) + 5215);
          v168 = P(v162 + 1);
          if ( v166 + v167 )
          {
            if ( mem<u16>(reinterpret_cast<u8*>(v168) + 5208) == v163 )
              break;
          }
          v169 = mem<u8>(reinterpret_cast<u8*>(v168) + 5214);
          ++v164;
          v170 = mem<u8>(reinterpret_cast<u8*>(v168) + 5215);
          v171 = P(v168 + 1);
          if ( v169 + v170 )
          {
            if ( mem<u16>(reinterpret_cast<u8*>(v171) + 5208) == v163 )
              break;
          }
          v172 = mem<u8>(reinterpret_cast<u8*>(v171) + 5214);
          ++v164;
          v173 = mem<u8>(reinterpret_cast<u8*>(v171) + 5215);
          v174 = P(v171 + 1);
          if ( v172 + v173 )
          {
            if ( mem<u16>(reinterpret_cast<u8*>(v174) + 5208) == v163 )
              break;
          }
          v175 = mem<u8>(reinterpret_cast<u8*>(v174) + 5214);
          ++v164;
          v176 = mem<u8>(reinterpret_cast<u8*>(v174) + 5215);
          v177 = P(v174 + 1);
          if ( v175 + v176 )
          {
            if ( mem<u16>(reinterpret_cast<u8*>(v177) + 5208) == v163 )
              break;
          }
          v178 = mem<u8>(reinterpret_cast<u8*>(v177) + 5214);
          ++v164;
          v179 = mem<u8>(reinterpret_cast<u8*>(v177) + 5215);
          v180 = P(v177 + 1);
          if ( v178 + v179 )
          {
            if ( mem<u16>(reinterpret_cast<u8*>(v180) + 5208) == v163 )
              break;
          }
          v162 = P(v180 + 1);
          ++v164;
          if ( !--v165 )
          {
            v164 = -1;
            break;
          }
        }
        v142 = v164;
      }
    }
    v181 = 0;
    v182 = P(&(&g_frameCount)[v142]);
    v183 = P(&(&g_frameCount)[v122]);
    v184 = P(&(&g_frameCount)[v122]);
    --mem<u8>(reinterpret_cast<u8*>(v182) + 5210);
    ++mem<u8>(reinterpret_cast<u8*>(v182) + 5211);
    do
    {
      v185 = mem<s16>(reinterpret_cast<u8*>(v184) + 3330);
      if ( v185 >= 0 )
      {
        v186 = P(&g_frameCount);
        v187 = 0;
        v188 = 10;
        while ( !(mem<u8>(reinterpret_cast<u8*>(v186) + 5690) + mem<u8>(reinterpret_cast<u8*>(v186) + 5691)) || mem<u16>(reinterpret_cast<u8*>(v186) + 5688) != v185 )
        {
          v189 = mem<u8>(reinterpret_cast<u8*>(v186) + 5694);
          ++v187;
          v190 = mem<u8>(reinterpret_cast<u8*>(v186) + 5695);
          v191 = P(v186 + 1);
          if ( v189 + v190 )
          {
            if ( mem<u16>(reinterpret_cast<u8*>(v191) + 5688) == v185 )
              break;
          }
          v192 = mem<u8>(reinterpret_cast<u8*>(v191) + 5694);
          ++v187;
          v193 = mem<u8>(reinterpret_cast<u8*>(v191) + 5695);
          v194 = P(v191 + 1);
          if ( v192 + v193 )
          {
            if ( mem<u16>(reinterpret_cast<u8*>(v194) + 5688) == v185 )
              break;
          }
          v195 = mem<u8>(reinterpret_cast<u8*>(v194) + 5694);
          ++v187;
          v196 = mem<u8>(reinterpret_cast<u8*>(v194) + 5695);
          v197 = P(v194 + 1);
          if ( v195 + v196 )
          {
            if ( mem<u16>(reinterpret_cast<u8*>(v197) + 5688) == v185 )
              break;
          }
          v198 = mem<u8>(reinterpret_cast<u8*>(v197) + 5694);
          ++v187;
          v199 = mem<u8>(reinterpret_cast<u8*>(v197) + 5695);
          v200 = P(v197 + 1);
          if ( v198 + v199 )
          {
            if ( mem<u16>(reinterpret_cast<u8*>(v200) + 5688) == v185 )
              break;
          }
          v186 = P(v200 + 1);
          ++v187;
          if ( !--v188 )
          {
            v187 = -1;
            break;
          }
        }
        if ( v187 < 0 )
        {
          mem<u16>(reinterpret_cast<u8*>(v184) + 3330) = -1;
        }
        else
        {
          v201 = P(&(&g_frameCount)[v187]);
          if ( mem<u8>(reinterpret_cast<u8*>(v201) + 5690) )
          {
            --mem<u8>(reinterpret_cast<u8*>(v201) + 5690);
            ++mem<u8>(reinterpret_cast<u8*>(v201) + 5691);
          }
          else
          {
            mem<u16>(reinterpret_cast<u8*>(v184) + 3330) = -1;
          }
        }
      }
      ++v181;
      v184 = P((s32*)((char*)v184 + 2));
    }
    while ( v181 < 2 );
    for ( j = 0; j < 4; ++j )
    {
      v203 = mem<s16>(reinterpret_cast<u8*>(v183) + 3336);
      if ( v203 >= 0 )
      {
        v204 = P(&g_frameCount);
        v205 = 0;
        v206 = 20;
        while ( !(mem<u8>(reinterpret_cast<u8*>(v204) + 4810) + mem<u8>(reinterpret_cast<u8*>(v204) + 4811)) || mem<u16>(reinterpret_cast<u8*>(v204) + 4808) != v203 )
        {
          v207 = mem<u8>(reinterpret_cast<u8*>(v204) + 4814);
          ++v205;
          v208 = mem<u8>(reinterpret_cast<u8*>(v204) + 4815);
          v209 = P(v204 + 1);
          if ( v207 + v208 )
          {
            if ( mem<u16>(reinterpret_cast<u8*>(v209) + 4808) == v203 )
              break;
          }
          v210 = mem<u8>(reinterpret_cast<u8*>(v209) + 4814);
          ++v205;
          v211 = mem<u8>(reinterpret_cast<u8*>(v209) + 4815);
          v212 = P(v209 + 1);
          if ( v210 + v211 )
          {
            if ( mem<u16>(reinterpret_cast<u8*>(v212) + 4808) == v203 )
              break;
          }
          v213 = mem<u8>(reinterpret_cast<u8*>(v212) + 4814);
          ++v205;
          v214 = mem<u8>(reinterpret_cast<u8*>(v212) + 4815);
          v215 = P(v212 + 1);
          if ( v213 + v214 )
          {
            if ( mem<u16>(reinterpret_cast<u8*>(v215) + 4808) == v203 )
              break;
          }
          v216 = mem<u8>(reinterpret_cast<u8*>(v215) + 4814);
          ++v205;
          v217 = mem<u8>(reinterpret_cast<u8*>(v215) + 4815);
          v218 = P(v215 + 1);
          if ( v216 + v217 )
          {
            if ( mem<u16>(reinterpret_cast<u8*>(v218) + 4808) == v203 )
              break;
          }
          v204 = P(v218 + 1);
          ++v205;
          if ( !--v206 )
          {
            v205 = -1;
            break;
          }
        }
        if ( v205 < 0 )
        {
          mem<u16>(reinterpret_cast<u8*>(v183) + 3336) = -1;
        }
        else
        {
          v219 = P(&(&g_frameCount)[v205]);
          if ( mem<u8>(reinterpret_cast<u8*>(v219) + 4810) )
          {
            --mem<u8>(reinterpret_cast<u8*>(v219) + 4810);
            ++mem<u8>(reinterpret_cast<u8*>(v219) + 4811);
          }
          else
          {
            mem<u16>(reinterpret_cast<u8*>(v183) + 3336) = -1;
          }
        }
      }
      v183 = P((s32*)((char*)v183 + 2));
    }
    challenge_on_join(v3);  // port: challenge runs
    pl_status_set(v3);
    result = (s32)&(&g_frameCount)[v122];
    mem<u32>(result + 3156) = P(mem<s32>(gc<u8>(0x804A2060) + 4 * (v122 + 791)));
    mem<u16>(result + 3352) = P(mem<s32>(gc<u8>(0x804A2060) + 4 * (v122 + 838)));
    if ( a1 < 16 && !ngKeep )  // port: New Game+ keeps the Action Trigger level
    {
      result = (s32)&g_frameCount + 2 * a1;
      mem<u16>(result + 4642) = 0;
      switch ( a1 )
      {
        case 0:
          result = b_pl00_act_trg_lv_init();
          break;
        case 1:
          result = b_pl01_act_trg_lv_init();
          break;
        case 2:
          result = b_pl02_act_trg_lv_init();
          break;
        case 3:
          result = b_pl03_act_trg_lv_init();
          break;
        case 4:
          result = b_pl04_act_trg_lv_init();
          break;
        case 5:
          result = b_pl05_act_trg_lv_init();
          break;
        default:
          return result;
      }
    }
  }
  else
  {
    party_rejoins(a1);  // port: Solo battles, the chosen fighter
    while ( mem<s8>(result + 4661) != v3 )
    {
      ++result;
      if ( !--v4 )
        goto LABEL_4;
    }
  }
  return result;
}

// 800D8E84 b_get2d_adr__FfffPfPf
s32 b_get2d_adr(f64 a1, f64 a2, f64 a3, f32* a4, f32* a5) {
    alignas(8) u8 frame_[2752] = {};  // original stack layout
    f32& v17 = *reinterpret_cast<f32*>(frame_ + 8);
    u8 (&v18)[24] = *reinterpret_cast<u8 (*)[24]>(frame_ + 12);
    u8 (&v19)[28] = *reinterpret_cast<u8 (*)[28]>(frame_ + 36);
    MATRIX (&v20)[56] = *reinterpret_cast<MATRIX (*)[56]>(frame_ + 64);

  set_projection(g_persp);
  GXGetProjectionv(P(v19));
  GXGetViewportv(P(v18));
  unit_matrix(P(v20));
  mul_matrix(P(&G<u8>(0x804A40D0)), P(v20), P(v20));
  GXProject(a1, a2, a3, reinterpret_cast<const float(*)[4]>(v20), reinterpret_cast<const f32*>(v19), reinterpret_cast<const f32*>(v18), reinterpret_cast<f32*>(a4), reinterpret_cast<f32*>(a5), reinterpret_cast<f32*>(&v17));
  return v17 < (f64)1.0f;
}

// 800D8F70 get2d_adr
s32 get2d_adr(s32 a1, s32 a2, f64 a3, f64 a4, f64 a5) {
    alignas(8) u8 frame_[2752] = {};  // original stack layout
    u8 (&v17)[4] = *reinterpret_cast<u8 (*)[4]>(frame_ + 8);
    u8 (&v18)[24] = *reinterpret_cast<u8 (*)[24]>(frame_ + 12);
    u8 (&v19)[28] = *reinterpret_cast<u8 (*)[28]>(frame_ + 36);
    MATRIX (&v20)[56] = *reinterpret_cast<MATRIX (*)[56]>(frame_ + 64);
    s32 result = 0;

  set_projection(g_persp);
  GXGetProjectionv(P(v19));
  GXGetViewportv(P(v18));
  unit_matrix(P(v20));
  mul_matrix(P(&G<u8>(0x804A40D0)), P(v20), P(v20));
  GXProject(a3, a4, a5, reinterpret_cast<const float(*)[4]>(v20), reinterpret_cast<const f32*>(v19), reinterpret_cast<const f32*>(v18), reinterpret_cast<f32*>(a1), reinterpret_cast<f32*>(a2), reinterpret_cast<f32*>(v17));
  return result;
}
