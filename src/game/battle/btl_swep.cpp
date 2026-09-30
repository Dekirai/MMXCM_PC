// btl_swep.o: draft translation, see work/tools/dec2cpp.py.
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

// 80123A60 b_pl_swep05556__FiiP11BTL_FIGHTERP7task_st
s32 b_pl_swep05556(s32 a1, s32 a2, u8* a3, task_st* t) {
    s32 result = 0;
    s32 v8 = 0;
    s32 v9 = 0;

  result = b_absolute_zero_check(P(a3));
  if ( result )
  {
    v8 = 2048;
    mem<u32>(G<s32>(0x805ABDF8) + 589824 + 4 * a1 + 24928) = 1;
    mem<u32>(G<s32>(0x805ABDF8) + 589824 + 28 * a1 + 24936) = P(mem<u32>(a3 + 144));
    t->at<u32>(228) = 2;
    if ( !a1 )
      v8 = 1024;
    v9 = mem<s16>(a3 + 42906);
    mem<u16>(a3 + 42906) = P(v9 + 1);
    result = (s32)&a3[4 * v9 + 0x10000];
    mem<u32>(result - 22628) = P(v8);
    mem<u16>(a3 + 6) = 14;
  }
  return result;
}

// 80123B1C b_pl_swep054__FiiP11BTL_FIGHTERP7task_st
s32 b_pl_swep054(s32 a1, s32 a2, u8* a3, task_st* t) {
    s32 v7 = 0;
    u8* v8 = nullptr;
    u16* v9 = nullptr;
    f32* v10 = nullptr;
    s16* v11 = nullptr;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;

  v7 = 43896 * mem<u32>(a3 + 144);
  v8 = P(a3 + 0x10000);
  v9 = P((gc<u8>(0x80343868) + 2 * (18 * a2)));
  v10 = P((f32*)(G<s32>(0x805ABDF8) + v7));
  v11 = P((gc<u8>(0x8034406C) + 2 * (46 * a2)));
  mem<f32>((u32)(v8) - 4 * (5734)) = mem<f32>(G<s32>(0x805ABDF8) + v7 + 72) + mem<f32>(G<s32>(0x805ABDF8) + v7 + 84);
  mem<f32>((u32)(v8) - 4 * (5733)) = mem<f32>(v10 + (19)) + mem<f32>(v10 + (22));
  mem<f32>((u32)(v8) - 4 * (5732)) = mem<f32>(v10 + (20)) + mem<f32>(v10 + (23));
  if ( mem<u16>(v9 + (13)) )
  {
    if ( mem<u16>(v9 + (13)) == 1 )
    {
      mem<u32>(G<s32>(0x805ABDF8) + 589824 + 4 * a1 + 24928) = 1;
      mem<u32>(G<s32>(0x805ABDF8) + 589824 + 28 * a1 + 24936) = P(mem<u32>(a3 + 144));
    }
    else
    {
      v12 = 0;
      v13 = 3;
      v14 = 0;
      do
      {
        if ( b_life_check(v13) )
        {
          ++v12;
          v15 = G<s32>(0x805ABDF8) + v14 + 614760;
          v14 += 4;
          mem<u32>(28 * a1 + v15) = P(v13);
        }
        ++v13;
      }
      while ( v13 < 7 );
      mem<u32>(G<s32>(0x805ABDF8) + 589824 + 4 * a1 + 24928) = P(v12);
    }
    v16 = 0;
    v17 = 0;
    while ( v16 < mem<u32>(4 * a1 + G<s32>(0x805ABDF8) + 614752) )
    {
      b_add_judgment_list( mem<s16>(a3 + 12), P(mem<u32>(28 * a1 + G<s32>(0x805ABDF8) + v17 + 614760)), a2, a1 + 1, P((u8*)(G<s32>(0x805ABDF8) + 1940976)), 100);
      v17 += 4;
      ++v16;
    }
  }
  else
  {
    b_add_judgment_list( mem<s16>(a3 + 12), mem<s16>(a3 + 12), a2, a1 + 1, P((u8*)(G<s32>(0x805ABDF8) + 1940976)), 100);
  }
  v18 = mem<s16>(v11 + (7));
  if ( v18 >= 0 )
    make_efc( v18, P(a3 + 156), 0, P(a3 + 42600), 0, mem<f32>(a3 + 72), mem<f32>(a3 + 76), mem<f32>(a3 + 80), 1.0f);
  mem<u16>(a3 + 232) = 20;
  mem<u16>(mem<u32>(a3 + 252) + 8) = P(mem<u16>(a3 + 232));
  mem<u16>(mem<u32>(a3 + 252) + 12) = 0;
  mem<u16>(mem<u32>(a3 + 252) + 14) = 0;
  set_chr_anim(P(mem<u32>(a3 + 252)));
  mem<u16>(a3 + 150) = P(get_atan2( (f32)(mem<f32>(a3 + 42600) - mem<f32>(a3 + 72)), (f32)(mem<f32>(a3 + 42608) - mem<f32>(a3 + 80))));
  { Se_On(0, 394, 0); return 0; }
}

// 80123D7C b_pl_swep053__FiiP11BTL_FIGHTERP7task_st
s32 b_pl_swep053(s32 a1, s32 a2, u8* a3, task_st* t) {
    s32 v7 = 0;
    u8* v8 = nullptr;
    u16* v9 = nullptr;
    f32* v10 = nullptr;
    s16* v11 = nullptr;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;

  v7 = 43896 * mem<u32>(a3 + 144);
  v8 = P(a3 + 0x10000);
  v9 = P((gc<u8>(0x80343868) + 2 * (18 * a2)));
  v10 = P((f32*)(G<s32>(0x805ABDF8) + v7));
  v11 = P((gc<u8>(0x8034406C) + 2 * (46 * a2)));
  mem<f32>((u32)(v8) - 4 * (5734)) = mem<f32>(G<s32>(0x805ABDF8) + v7 + 72) + mem<f32>(G<s32>(0x805ABDF8) + v7 + 84);
  mem<f32>((u32)(v8) - 4 * (5733)) = mem<f32>(v10 + (19)) + mem<f32>(v10 + (22));
  mem<f32>((u32)(v8) - 4 * (5732)) = mem<f32>(v10 + (20)) + mem<f32>(v10 + (23));
  if ( mem<u16>(v9 + (13)) )
  {
    if ( mem<u16>(v9 + (13)) == 1 )
    {
      mem<u32>(G<s32>(0x805ABDF8) + 589824 + 4 * a1 + 24928) = 1;
      mem<u32>(G<s32>(0x805ABDF8) + 589824 + 28 * a1 + 24936) = P(mem<u32>(a3 + 144));
    }
    else
    {
      v12 = 0;
      v13 = 3;
      v14 = 0;
      do
      {
        if ( b_life_check(v13) )
        {
          ++v12;
          v15 = G<s32>(0x805ABDF8) + v14 + 614760;
          v14 += 4;
          mem<u32>(28 * a1 + v15) = P(v13);
        }
        ++v13;
      }
      while ( v13 < 7 );
      mem<u32>(G<s32>(0x805ABDF8) + 589824 + 4 * a1 + 24928) = P(v12);
    }
    v16 = 0;
    v17 = 0;
    while ( v16 < mem<u32>(4 * a1 + G<s32>(0x805ABDF8) + 614752) )
    {
      b_add_judgment_list( mem<s16>(a3 + 12), P(mem<u32>(28 * a1 + G<s32>(0x805ABDF8) + v17 + 614760)), a2, a1 + 1, P((u8*)(G<s32>(0x805ABDF8) + 1940976)), 100);
      v17 += 4;
      ++v16;
    }
  }
  else
  {
    b_add_judgment_list( mem<s16>(a3 + 12), mem<s16>(a3 + 12), a2, a1 + 1, P((u8*)(G<s32>(0x805ABDF8) + 1940976)), 100);
  }
  v18 = mem<s16>(v11 + (7));
  if ( v18 >= 0 )
    make_efc( v18, P(a3 + 156), 0, P(a3 + 42600), 0, mem<f32>(a3 + 72), mem<f32>(a3 + 76), mem<f32>(a3 + 80), 1.0f);
  mem<u16>(a3 + 232) = 19;
  mem<u16>(mem<u32>(a3 + 252) + 8) = P(mem<u16>(a3 + 232));
  mem<u16>(mem<u32>(a3 + 252) + 12) = 0;
  mem<u16>(mem<u32>(a3 + 252) + 14) = 0;
  set_chr_anim(P(mem<u32>(a3 + 252)));
  mem<u16>(a3 + 150) = P(get_atan2( (f32)(mem<f32>(a3 + 42600) - mem<f32>(a3 + 72)), (f32)(mem<f32>(a3 + 42608) - mem<f32>(a3 + 80))));
  { Se_On(0, 394, 0); return 0; }
}

// 80123FDC b_pl_swep052__FiiP11BTL_FIGHTERP7task_st
s32 b_pl_swep052(s32 a1, s32 a2, u8* a3, task_st* t) {
    s32 v7 = 0;
    u16* v8 = nullptr;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;

  v7 = mem<s16>(gc<u8>(0x8034406C) + 2 * (46 * a2 + 7));
  v8 = P((gc<u8>(0x80343868) + 2 * (18 * a2)));
  if ( v7 >= 0 )
    make_efc( v7, P(a3 + 156), 0, P(a3 + 42600), 0, mem<f32>(a3 + 72), mem<f32>(a3 + 76), mem<f32>(a3 + 80), 1.0f);
  if ( mem<u16>(v8 + (13)) )
  {
    if ( mem<u16>(v8 + (13)) == 1 )
    {
      mem<u32>(G<s32>(0x805ABDF8) + 589824 + 4 * a1 + 24928) = 1;
      mem<u32>(G<s32>(0x805ABDF8) + 589824 + 28 * a1 + 24936) = P(mem<u32>(a3 + 144));
    }
    else
    {
      v9 = 0;
      v10 = 3;
      v11 = 0;
      do
      {
        if ( b_life_check(v10) )
        {
          ++v9;
          v12 = G<s32>(0x805ABDF8) + v11 + 614760;
          v11 += 4;
          mem<u32>(28 * a1 + v12) = P(v10);
        }
        ++v10;
      }
      while ( v10 < 7 );
      mem<u32>(G<s32>(0x805ABDF8) + 589824 + 4 * a1 + 24928) = P(v9);
    }
    v13 = 0;
    v14 = 0;
    while ( v13 < mem<u32>(4 * a1 + G<s32>(0x805ABDF8) + 614752) )
    {
      b_add_judgment_list( mem<s16>(a3 + 12), P(mem<u32>(28 * a1 + G<s32>(0x805ABDF8) + v14 + 614760)), a2, a1 + 1, P((u8*)(G<s32>(0x805ABDF8) + 1940976)), 100);
      v14 += 4;
      ++v13;
    }
  }
  else
  {
    b_add_judgment_list( mem<s16>(a3 + 12), mem<s16>(a3 + 12), a2, a1 + 1, P((u8*)(G<s32>(0x805ABDF8) + 1940976)), 100);
  }
  if ( (s32)++mem<u32>(a3 + 544) > 2 )
    mem<u32>(a3 + 544) = 2;
  if ( mem<u32>(a3 + 544) == 1 )
    return b_damage_mess_entry(mem<s16>(a3 + 12), 4, 0, 0);
  else
    return b_damage_mess_entry(mem<s16>(a3 + 12), 5, 0, 0);
}

// 801241E4 b_pl_swep051__FiiP11BTL_FIGHTERP7task_st
s32 b_pl_swep051(s32 a1, s32 a2, u8* a3, task_st* t) {
    s32 v7 = 0;
    u8* v8 = nullptr;
    u16* v9 = nullptr;
    f32* v10 = nullptr;
    s16* v11 = nullptr;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 result = 0;

  v7 = 43896 * mem<u32>(a3 + 144);
  v8 = P(a3 + 0x10000);
  v9 = P((gc<u8>(0x80343868) + 2 * (18 * a2)));
  v10 = P((f32*)(G<s32>(0x805ABDF8) + v7));
  v11 = P((gc<u8>(0x8034406C) + 2 * (46 * a2)));
  mem<f32>((u32)(v8) - 4 * (5734)) = mem<f32>(G<s32>(0x805ABDF8) + v7 + 72) + mem<f32>(G<s32>(0x805ABDF8) + v7 + 84);
  mem<f32>((u32)(v8) - 4 * (5733)) = mem<f32>(v10 + (19)) + mem<f32>(v10 + (22));
  mem<f32>((u32)(v8) - 4 * (5732)) = mem<f32>(v10 + (20)) + mem<f32>(v10 + (23));
  if ( mem<u16>(v9 + (13)) )
  {
    if ( mem<u16>(v9 + (13)) == 1 )
    {
      mem<u32>(G<s32>(0x805ABDF8) + 589824 + 4 * a1 + 24928) = 1;
      mem<u32>(G<s32>(0x805ABDF8) + 589824 + 28 * a1 + 24936) = P(mem<u32>(a3 + 144));
    }
    else
    {
      v12 = 0;
      v13 = 3;
      v14 = 0;
      do
      {
        if ( b_life_check(v13) )
        {
          ++v12;
          v15 = G<s32>(0x805ABDF8) + v14 + 614760;
          v14 += 4;
          mem<u32>(28 * a1 + v15) = P(v13);
        }
        ++v13;
      }
      while ( v13 < 7 );
      mem<u32>(G<s32>(0x805ABDF8) + 589824 + 4 * a1 + 24928) = P(v12);
    }
    v16 = 0;
    v17 = 0;
    while ( v16 < mem<u32>(4 * a1 + G<s32>(0x805ABDF8) + 614752) )
    {
      b_add_judgment_list( mem<s16>(a3 + 12), P(mem<u32>(28 * a1 + G<s32>(0x805ABDF8) + v17 + 614760)), a2, a1 + 1, P((u8*)(G<s32>(0x805ABDF8) + 1940976)), 100);
      v17 += 4;
      ++v16;
    }
  }
  else
  {
    b_add_judgment_list( mem<s16>(a3 + 12), mem<s16>(a3 + 12), a2, a1 + 1, P((u8*)(G<s32>(0x805ABDF8) + 1940976)), 100);
  }
  v18 = mem<s16>(v11 + (7));
  if ( v18 >= 0 )
    make_efc( v18, P(a3 + 156), 0, P(a3 + 42600), 0, mem<f32>(a3 + 72), mem<f32>(a3 + 76), mem<f32>(a3 + 80), 1.0f);
  mem<u16>(a3 + 232) = 19;
  mem<u16>(mem<u32>(a3 + 252) + 8) = P(mem<u16>(a3 + 232));
  mem<u16>(mem<u32>(a3 + 252) + 12) = 0;
  mem<u16>(mem<u32>(a3 + 252) + 14) = 0;
  set_chr_anim(P(mem<u32>(a3 + 252)));
  mem<u32>(G<s32>(0x805ABDF8) + 589824 + 4 * a1 + 24928) = 1;
  mem<u32>(G<s32>(0x805ABDF8) + 589824 + 28 * a1 + 24936) = P(mem<u32>(a3 + 144));
  Se_On(0, 152, 0);
  result = get_atan2( (f32)(mem<f32>(a3 + 42600) - mem<f32>(a3 + 72)), (f32)(mem<f32>(a3 + 42608) - mem<f32>(a3 + 80)));
  mem<u16>(a3 + 150) = P(result);
  return result;
}

// 80124474 b_pl_swep049__FiiP11BTL_FIGHTERP7task_st
s32 b_pl_swep049(s32 a1, s32 a2, u8* a3, task_st* t) {
    s16* v8 = nullptr;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 i = 0;
    s32 v19 = 0;
    f32* v20 = nullptr;
    s32 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    s32 result = 0;
    f64 v25 = 0;

  v8 = P((gc<u8>(0x8034406C) + 2 * (46 * a2)));
  if ( mem<u32>(G<s32>(0x805ABDF8) + 1921716) )
  {
    v9 = 28 * a1;
    v10 = 0;
    v11 = 0;
    v12 = 0;
    v13 = 0;
    while ( v11 < mem<u32>(G<s32>(0x805ABDF8) + 1937804) )
    {
      v14 = mem<u32>(G<s32>(0x805ABDF8) + v12 + 1937808);
      v15 = G<s32>(0x805ABDF8) + v10 + 614760;
      v10 += 4;
      v12 += 4;
      ++v11;
      mem<u32>(v9 + v15) = P(v14 + 3);
      ++v13;
    }
    mem<u32>(G<s32>(0x805ABDF8) + 589824 + 4 * a1 + 24928) = P(v13);
  }
  else
  {
    v16 = 0;
    v17 = 0;
    for ( i = 3; i < 7; ++i )
    {
      if ( b_life_check(i) )
      {
        ++v16;
        v19 = G<s32>(0x805ABDF8) + v17 + 614760;
        v17 += 4;
        mem<u32>(28 * a1 + v19) = P(i);
      }
    }
    mem<u32>(G<s32>(0x805ABDF8) + 589824 + 4 * a1 + 24928) = P(v16);
  }
  v20 = P((f32*)(G<s32>(0x805ABDF8) + 43896 * mem<u32>(G<s32>(0x805ABDF8) + 589824 + 28 * a1 + 24936)));
  mem<f32>(a3 + 42600) = mem<f32>(v20 + (18)) + mem<f32>(v20 + (21));
  mem<f32>(a3 + 42604) = mem<f32>(v20 + (19)) + mem<f32>(v20 + (22));
  mem<f32>(a3 + 42608) = mem<f32>(v20 + (20)) + mem<f32>(v20 + (23));
  v21 = mem<s16>(v8 + (7));
  if ( v21 >= 0 )
  {
    v25 = a1 ^ 0x80000000;
    make_efc( v21, P(a3 + 156), 0, P(a3 + 42600), P(t), (f32)(mem<f32>(a3 + 72) + mem<f32>(a3 + 84)), (f32)(mem<f32>(a3 + 76) + mem<f32>(a3 + 88)), (f32)(mem<f32>(a3 + 80) + mem<f32>(a3 + 92)), (f32)((f64)(s32)(a1)));
  }
  v22 = 0;
  v23 = 0;
  while ( v22 < mem<u32>(4 * a1 + G<s32>(0x805ABDF8) + 614752) )
  {
    b_add_judgment_list( mem<s16>(a3 + 12), P(mem<u32>(28 * a1 + G<s32>(0x805ABDF8) + v23 + 614760)), a2, a1 + 1, P((u8*)(G<s32>(0x805ABDF8) + 1940976)), 100);
    v23 += 4;
    ++v22;
  }
  result = mem<s16>(a3 + 232);
  if ( !(u16)result || result == 1 || result == 7 )
  {
    mem<u16>(a3 + 232) = 18;
    mem<u16>(mem<u32>(a3 + 252) + 8) = P(mem<u16>(a3 + 232));
    mem<u16>(mem<u32>(a3 + 252) + 12) = 0;
    mem<u16>(mem<u32>(a3 + 252) + 14) = 0;
    { set_chr_anim(P(mem<u32>(a3 + 252))); return 0; }
  }
  return result;
}

// 801246F8 b_pl_swep043__FiiP11BTL_FIGHTERP7task_st
s32 b_pl_swep043(s32 a1, s32 a2, u8* a3, task_st* t) {
    s32 v5 = 0;
    s32 result = 0;

  v5 = mem<s16>(gc<u8>(0x8034406C) + 2 * (46 * a2 + 7));
  if ( v5 >= 0 )
    make_efc( v5, P(a3 + 156), 0, P(a3 + 42600), 0, mem<f32>(a3 + 72), mem<f32>(a3 + 76), mem<f32>(a3 + 80), 1.0f);
  result = mem<s16>(a3 + 42804);
  mem<u16>(a3 + 42804) = P(result + 1);
  if ( mem<s16>(a3 + 42804) > 2 )
    mem<u16>(a3 + 42804) = 2;
  return result;
}

// 80124788 b_pl_swep040__FiiP11BTL_FIGHTERP7task_st
s32 b_pl_swep040(s32 a1, s32 a2, u8* a3, task_st* t) {
    s32 result = 0;

  result = mem<s16>(gc<u8>(0x8034406C) + 2 * (46 * a2 + 7));
  if ( result >= 0 )
    result = make_efc( result, P(a3 + 156), 0, P(a3 + 42600), 0, mem<f32>(a3 + 72), mem<f32>(a3 + 76), mem<f32>(a3 + 80), 1.0f);
  if ( a2 == 40 || a2 == 42 )
  {
    result = mem<u32>(a3 + 548);
    if ( (result & 4) != 0 )
      mem<u32>(a3 + 548) = P(result | 8);
    else
      mem<u32>(a3 + 548) = P(result | 4);
  }
  if ( a2 == 41 || a2 == 42 )
  {
    result = mem<u32>(a3 + 548);
    if ( (result & 0x10) != 0 )
      mem<u32>(a3 + 548) = P(result | 0x20);
    else
      mem<u32>(a3 + 548) = P(result | 0x10);
  }
  return result;
}

// 80124860 b_otori_reset__FP11BTL_FIGHTER
s32 b_otori_reset(u8* a1) {
    s32 result = 0;
    u8* v3 = nullptr;
    s32 i = 0;
    s32 v5 = 0;

  result = (s32)(a1 + 0x10000);
  if ( mem<u16>(result - 22730) )
  {
    v3 = P(a1);
    mem<u16>(result - 22730) = 0;
    for ( i = 0; i < 4; ++i )
    {
      result = (s32)(v3 + 0x10000);
      if ( at<u16>(v3, 42808) )
      {
        result = b_life_check(i + 3);
        if ( result )
        {
          v5 = 43896 * (i + 3) + 568;
          result = mem<u32>(G<s32>(0x805ABDF8) + v5);
          mem<u32>(G<s32>(0x805ABDF8) + v5) = P(result & ~mem<s32>(gc<u8>(0x803454E8) + 4 * (mem<s16>(a1 + 2))));
        }
      }
      v3 += 2;
    }
  }
  return result;
}

// 80124920 b_pl_swep037__FiiP11BTL_FIGHTERP7task_st
s32 b_pl_swep037(s32 a1, s32 a2, u8* a3, task_st* t) {
    s32 v5 = 0;
    u8* v6 = nullptr;
    s32 i = 0;
    s32 v8 = 0;
    s32 result = 0;

  v5 = mem<s16>(gc<u8>(0x8034406C) + 2 * (46 * a2 + 7));
  if ( v5 >= 0 )
    make_efc( v5, P(a3 + 156), 0, P(a3 + 42600), 0, mem<f32>(a3 + 72), mem<f32>(a3 + 76), mem<f32>(a3 + 80), 1.0f);
  mem<u16>(a3 + 42806) = 1;
  v6 = P(a3);
  for ( i = 0; i < 4; ++i )
  {
    if ( b_life_check(i + 3) )
    {
      v8 = 43896 * (i + 3);
      at<u16>(v6, 42808) = P((mem<u32>(G<s32>(0x805ABDF8) + v8 + 568) & mem<s32>(gc<u8>(0x803454E8) + 4 * (mem<s16>(a3 + 2)))) == 0);
      result = (s32)(gc<u8>(0x803454E8));
      mem<u32>(G<s32>(0x805ABDF8) + v8 + 568) |= mem<s32>(gc<u8>(0x803454E8) + 4 * (mem<s16>(a3 + 2)));
    }
    else
    {
      result = (s32)(v6 + 0x10000);
      at<u16>(v6, 42808) = 0;
    }
    v6 += 2;
  }
  return result;
}

// 80124A5C b_get_pl_atk_bit__Fi
s32 b_get_pl_atk_bit(s32 a1) {
  return mem<s32>(gc<u8>(0x803454E8) + 4 * (a1));
}

// 80124A70 b_pl_swep036__FiiP11BTL_FIGHTERP7task_st
s32 b_pl_swep036(s32 a1, s32 a2, u8* a3, task_st* t) {
    s32 v5 = 0;
    s32 result = 0;

  v5 = mem<s16>(gc<u8>(0x8034406C) + 2 * (46 * a2 + 7));
  if ( v5 >= 0 )
    make_efc( v5, P(a3 + 156), 0, P(a3 + 42600), 0, mem<f32>(a3 + 72), mem<f32>(a3 + 76), mem<f32>(a3 + 80), 1.0f);
  result = G<s32>(0x805ABDF8) + 589824;
  mem<u32>(G<s32>(0x805ABDF8) + 616960) = P(mem<u32>(gc<u8>(0x80343868) + 2 * (18 * a2 + 2)));
  return result;
}

// 80124AFC b_pl_swep035__FiiP11BTL_FIGHTERP7task_st
s32 b_pl_swep035(s32 a1, s32 a2, u8* a3, task_st* t) {
    s32 v6 = 0;

  v6 = mem<s16>(gc<u8>(0x8034406C) + 2 * (46 * a2 + 7));
  if ( v6 >= 0 )
    make_efc( v6, P(a3 + 156), 0, P(a3 + 42600), 0, mem<f32>(a3 + 72), mem<f32>(a3 + 76), mem<f32>(a3 + 80), 1.0f);
  if ( mem<u16>(a3 + 2) == 2 && mem<u32>(a3 + 584) )
    return b_damage_mess_entry(mem<s16>(a3 + 12), 12, 0, 0);
  mem<u32>(a3 + 42824) += mem<u32>(gc<u8>(0x80343868) + 2 * (18 * a2 + 2));
  if ( mem<s32>(a3 + 42824) <= 100 )
    return b_damage_mess_entry(mem<s16>(a3 + 12), 12, -mem<u32>(gc<u8>(0x80343868) + 2 * (18 * a2 + 2)), 0);
  b_damage_mess_entry(mem<s16>(a3 + 12), 13, 0, 0);
  mem<u32>(a3 + 42824) = 100;
  return (s32)(a3 + 0x10000);
}

// 80124C10 b_pl_swep034__FiiP11BTL_FIGHTERP7task_st
s32 b_pl_swep034(s32 a1, s32 a2, u8* a3, task_st* t) {
    s32 v6 = 0;
    s32 result = 0;

  make_p01_kagerou(mem<s16>(a3 + 42800), mem<s16>(a3 + 12));
  v6 = mem<s16>(gc<u8>(0x8034406C) + 2 * (46 * a2 + 7));
  if ( v6 >= 0 )
    make_efc( v6, P(a3 + 156), 0, P(a3 + 42600), 0, mem<f32>(a3 + 72), mem<f32>(a3 + 76), mem<f32>(a3 + 80), 1.0f);
  Se_On(0, 130, 0);
  result = mem<s16>(a3 + 42800) + 1;
  mem<u16>(a3 + 42800) = P(result);
  mem<u16>(a3 + 42802) = 1;
  return result;
}

// 80124CC0 b_pl_swep033__FiiP11BTL_FIGHTERP7task_st
s32 b_pl_swep033(s32 a1, s32 a2, u8* a3, task_st* t) {
    s32 v5 = 0;
    s32 result = 0;

  v5 = mem<s16>(gc<u8>(0x8034406C) + 2 * (46 * a2 + 7));
  if ( v5 >= 0 )
    make_efc( v5, P(a3 + 156), 0, P(a3 + 42600), 0, mem<f32>(a3 + 72), mem<f32>(a3 + 76), mem<f32>(a3 + 80), 1.0f);
  result = t->at<s16>(188);
  t->at<u16>(188) = P(result + 1);
  return result;
}

// 80124D38 b_pl_swep032__FiiP11BTL_FIGHTERP7task_st
s32 b_pl_swep032(s32 a1, s32 a2, u8* a3, task_st* t) {
    s32 result = 0;

  result = mem<s16>(gc<u8>(0x8034406C) + 2 * (46 * a2 + 7));
  if ( result >= 0 )
    result = make_efc( result, P(a3 + 156), 0, P(a3 + 42600), 0, mem<f32>(a3 + 72), mem<f32>(a3 + 76), mem<f32>(a3 + 80), 1.0f);
  mem<u32>(a3 + 548) |= 2u;
  return result;
}

// 80124DB0 b_pl_swep028__FiiP11BTL_FIGHTERP7task_st
s32 b_pl_swep028(s32 a1, s32 a2, u8* a3, task_st* t) {
  return b_pl_base_swep_attack(a1, a2, P(a3), P(t));
}

// 80124DD0 b_pl_swep021_022_023__FiiP11BTL_FIGHTERP7task_st
s32 b_pl_swep021_022_023(s32 a1, s32 a2, u8* a3, task_st* t) {
    s32 v7 = 0;
    u8* v8 = nullptr;
    u16* v10 = nullptr;
    f32* v11 = nullptr;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 result = 0;
    u16* v20 = nullptr;
    f64 v21 = 0;

  v7 = 18 * a2;
  v10 = P((gc<u8>(0x80343868) + 2 * (18 * a2)));
  v8 = P(a3 + 0x10000);
  v11 = P((f32*)(G<s32>(0x805ABDF8) + 43896 * mem<u32>(a3 + 144)));
  mem<f32>((u32)(v8) - 4 * (5734)) = mem<f32>(v11 + (18)) + mem<f32>(v11 + (21));
  mem<f32>((u32)(v8) - 4 * (5733)) = mem<f32>(v11 + (19)) + mem<f32>(v11 + (22));
  mem<f32>((u32)(v8) - 4 * (5732)) = mem<f32>(v11 + (20)) + mem<f32>(v11 + (23));
  if ( mem<u16>(v10 + (13)) )
  {
    if ( mem<u16>(v10 + (13)) == 1 )
    {
      mem<u32>(G<s32>(0x805ABDF8) + 589824 + 4 * a1 + 24928) = 1;
      mem<u32>(G<s32>(0x805ABDF8) + 589824 + 28 * a1 + 24936) = P(mem<u32>(a3 + 144));
    }
    else
    {
      v12 = 0;
      v13 = 3;
      v14 = 0;
      do
      {
        if ( b_life_check(v13) )
        {
          ++v12;
          v15 = G<s32>(0x805ABDF8) + v14 + 614760;
          v14 += 4;
          mem<u32>(28 * a1 + v15) = P(v13);
        }
        ++v13;
      }
      while ( v13 < 7 );
      mem<u32>(G<s32>(0x805ABDF8) + 589824 + 4 * a1 + 24928) = P(v12);
    }
    v16 = 0;
    v17 = 0;
    while ( v16 < mem<u32>(4 * a1 + G<s32>(0x805ABDF8) + 614752) )
    {
      b_add_judgment_list( mem<s16>(a3 + 12), P(mem<u32>(28 * a1 + G<s32>(0x805ABDF8) + v17 + 614760)), a2, a1 + 1, P((u8*)(G<s32>(0x805ABDF8) + 1940976)), 100);
      v17 += 4;
      ++v16;
    }
  }
  else
  {
    b_add_judgment_list( mem<s16>(a3 + 12), mem<s16>(a3 + 12), a2, a1 + 1, P((u8*)(G<s32>(0x805ABDF8) + 1940976)), 100);
  }
  v18 = mem<s16>(gc<u8>(0x8034406C) + 2 * (46 * a2 + 7));
  if ( v18 >= 0 )
  {
    v21 = a1 ^ 0x80000000;
    make_efc( v18, P(a3 + 156), 0, P(a3 + 42600), P(t), (f32)(mem<f32>(a3 + 72) + mem<f32>(a3 + 84)), (f32)(mem<f32>(a3 + 76) + mem<f32>(a3 + 88)), (f32)(mem<f32>(a3 + 80) + mem<f32>(a3 + 92)), (f32)((f64)(s32)(a1)));
  }
  Se_On(0, (s16)(a1 + 41), 0);
  result = mem<u32>(G<s32>(0x805ABDF8) + 589824 + 28 * a1 + 24936);
  v20 = P((u16*)(G<s32>(0x805ABDF8) + 43896 * result));
  switch ( a2 )
  {
    case 21:
      mem<u16>(v20 + (21931)) += mem<s16>(gc<u8>(0x80343868) + 2 * (v7 + 2));
      return (s32)(gc<u8>(0x80343868) + 2 * (v7));
    case 22:
      mem<u16>(v20 + (21932)) += mem<s16>(gc<u8>(0x80343868) + 2 * (v7 + 2));
      return (s32)(gc<u8>(0x80343868) + 2 * (v7));
    case 23:
      mem<u16>(v20 + (21933)) += mem<s16>(gc<u8>(0x80343868) + 2 * (v7 + 2));
      return (s32)(gc<u8>(0x80343868) + 2 * (v7));
  }
  return result;
}

// 801250B8 b_pl_swep019__FiiP11BTL_FIGHTERP7task_st
s32 b_pl_swep019(s32 a1, s32 a2, u8* a3, task_st* t) {
  return b_pl_base_swep_attack(a1, a2, P(a3), P(t));
}

// 801250D8 b_pl_base_swep_attack__FiiP11BTL_FIGHTERP7task_st
s32 b_pl_base_swep_attack(s32 a1, s32 a2, u8* a3, task_st* t) {
    u8* v7 = nullptr;
    u16* v9 = nullptr;
    f32* v10 = nullptr;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 result = 0;
    s32 v19 = 0;
    f64 v20 = 0;

  v9 = P((gc<u8>(0x80343868) + 2 * (18 * a2)));
  v7 = P(a3 + 0x10000);
  v10 = P((f32*)(G<s32>(0x805ABDF8) + 43896 * mem<u32>(a3 + 144)));
  mem<f32>((u32)(v7) - 4 * (5734)) = mem<f32>(v10 + (18)) + mem<f32>(v10 + (21));
  mem<f32>((u32)(v7) - 4 * (5733)) = mem<f32>(v10 + (19)) + mem<f32>(v10 + (22));
  mem<f32>((u32)(v7) - 4 * (5732)) = mem<f32>(v10 + (20)) + mem<f32>(v10 + (23));
  if ( mem<u16>(v9 + (13)) )
  {
    if ( mem<u16>(v9 + (13)) == 1 )
    {
      mem<u32>(G<s32>(0x805ABDF8) + 589824 + 4 * a1 + 24928) = 1;
      mem<u32>(G<s32>(0x805ABDF8) + 589824 + 28 * a1 + 24936) = P(mem<u32>(a3 + 144));
    }
    else
    {
      v11 = 0;
      v12 = 3;
      v13 = 0;
      do
      {
        if ( b_life_check(v12) )
        {
          ++v11;
          v14 = G<s32>(0x805ABDF8) + v13 + 614760;
          v13 += 4;
          mem<u32>(28 * a1 + v14) = P(v12);
        }
        ++v12;
      }
      while ( v12 < 7 );
      mem<u32>(G<s32>(0x805ABDF8) + 589824 + 4 * a1 + 24928) = P(v11);
    }
    v15 = 0;
    v16 = 0;
    while ( v15 < mem<u32>(4 * a1 + G<s32>(0x805ABDF8) + 614752) )
    {
      b_add_judgment_list( mem<s16>(a3 + 12), P(mem<u32>(28 * a1 + G<s32>(0x805ABDF8) + v16 + 614760)), a2, a1 + 1, P((u8*)(G<s32>(0x805ABDF8) + 1940976)), 100);
      v16 += 4;
      ++v15;
    }
  }
  else
  {
    b_add_judgment_list( mem<s16>(a3 + 12), mem<s16>(a3 + 12), a2, a1 + 1, P((u8*)(G<s32>(0x805ABDF8) + 1940976)), 100);
  }
  v17 = mem<s16>(gc<u8>(0x8034406C) + 2 * (46 * a2 + 7));
  if ( v17 >= 0 )
  {
    v20 = a1 ^ 0x80000000;
    make_efc( v17, P(a3 + 156), 0, P(a3 + 42600), P(t), (f32)(mem<f32>(a3 + 72) + mem<f32>(a3 + 84)), (f32)(mem<f32>(a3 + 76) + mem<f32>(a3 + 88)), (f32)(mem<f32>(a3 + 80) + mem<f32>(a3 + 92)), (f32)((f64)(s32)(a1)));
  }
  result = mem<s16>(a3 + 232);
  if ( !(u16)result || result == 1 || result == 7 )
  {
    mem<u16>(a3 + 232) = 16;
    mem<u16>(mem<u32>(a3 + 252) + 8) = P(mem<u16>(a3 + 232));
    mem<u16>(mem<u32>(a3 + 252) + 12) = 0;
    mem<u16>(mem<u32>(a3 + 252) + 14) = 0;
    set_chr_anim(P(mem<u32>(a3 + 252)));
  }
  v19 = (s16)mem<u16>(v9 + (17));
  switch ( v19 )
  {
    case 1:
      { Se_On(0, (s16)(a1 + 41), 0); return 0; }
    case 2:
      if ( a1 )
        { Se_On(0, 417, 0); return 0; }
      else
        { Se_On(0, 189, 0); return 0; }
    case 4:
      { Se_On(0, (s16)(a1 + 415), 0); return 0; }
  }
  return result;
}
