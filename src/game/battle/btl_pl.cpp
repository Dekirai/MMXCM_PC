// btl_pl.o: draft translation, see work/tools/dec2cpp.py.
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

// 8011B6B8 btl_pl_le_reset__FP11BTL_FIGHTER
s32 btl_pl_le_reset(u8* a1) {
    s32 v1 = 0;
    s32 v2 = 0;
    u32 v3 = 0;
    u32 v4 = 0;
    s32* v5 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;

  v1 = mem<u32>(a1 + 344);
  v2 = mem<u32>(a1 + 42836);
  v3 = mem<u32>(a1 + 336);
  if ( v1 != v2 )
  {
    v4 = (s32)((u64)(1717986919LL * ((s32)(10 * v3 * v2) / v1 + 5)) >> 32) >> 2;
    v3 = v4 + (v4 >> 31);
  }
  v5 = P(&(&G<s32>(0x804A2CA8))[53 * mem<s16>(a1 + 2)]);
  mem<u32>(a1 + 324) = P(mem<s32>(v5));
  mem<u32>(a1 + 328) = P(mem<s32>(v5 + (1)));
  mem<u32>(a1 + 332) = P(mem<s32>(v5 + (2)));
  mem<u32>(a1 + 336) = P(mem<s32>(v5 + (3)));
  mem<u32>(a1 + 340) = P(mem<s32>(v5 + (4)));
  mem<u32>(a1 + 344) = P(mem<s32>(v5 + (5)));
  mem<u32>(a1 + 348) = P(mem<s32>(v5 + (6)));
  mem<u32>(a1 + 352) = P(mem<s32>(v5 + (7)));
  mem<u32>(a1 + 356) = P(mem<s32>(v5 + (8)));
  mem<u32>(a1 + 360) = P(mem<s32>(v5 + (9)));
  mem<u32>(a1 + 364) = P(mem<s32>(v5 + (10)));
  mem<u32>(a1 + 368) = P(mem<s32>(v5 + (11)));
  mem<u32>(a1 + 372) = P(mem<s32>(v5 + (12)));
  mem<u32>(a1 + 376) = P(mem<s32>(v5 + (13)));
  mem<u32>(a1 + 380) = P(mem<s32>(v5 + (14)));
  mem<u32>(a1 + 384) = P(mem<s32>(v5 + (15)));
  mem<u32>(a1 + 388) = P(mem<s32>(v5 + (16)));
  mem<u32>(a1 + 392) = P(mem<s32>(v5 + (17)));
  mem<u32>(a1 + 396) = P(mem<s32>(v5 + (18)));
  mem<u32>(a1 + 400) = P(mem<s32>(v5 + (19)));
  mem<u32>(a1 + 404) = P(mem<s32>(v5 + (20)));
  mem<u32>(a1 + 408) = P(mem<s32>(v5 + (21)));
  mem<u32>(a1 + 412) = P(mem<s32>(v5 + (22)));
  v6 = mem<s32>(v5 + (24));
  mem<u32>(a1 + 416) = P(mem<s32>(v5 + (23)));
  mem<u32>(a1 + 420) = P(v6);
  v7 = mem<s32>(v5 + (26));
  mem<u32>(a1 + 424) = P(mem<s32>(v5 + (25)));
  mem<u32>(a1 + 428) = P(v7);
  v8 = mem<s32>(v5 + (28));
  mem<u32>(a1 + 432) = P(mem<s32>(v5 + (27)));
  mem<u32>(a1 + 436) = P(v8);
  mem<u32>(a1 + 440) = P(mem<s32>(v5 + (29)));
  v9 = mem<s32>(v5 + (31));
  mem<u32>(a1 + 444) = P(mem<s32>(v5 + (30)));
  mem<u32>(a1 + 448) = P(v9);
  v10 = mem<s32>(v5 + (33));
  mem<u32>(a1 + 452) = P(mem<s32>(v5 + (32)));
  mem<u32>(a1 + 456) = P(v10);
  v11 = mem<s32>(v5 + (35));
  mem<u32>(a1 + 460) = P(mem<s32>(v5 + (34)));
  mem<u32>(a1 + 464) = P(v11);
  v12 = mem<s32>(v5 + (37));
  mem<u32>(a1 + 468) = P(mem<s32>(v5 + (36)));
  mem<u32>(a1 + 472) = P(v12);
  v13 = mem<s32>(v5 + (39));
  mem<u32>(a1 + 476) = P(mem<s32>(v5 + (38)));
  mem<u32>(a1 + 480) = P(v13);
  v14 = mem<s32>(v5 + (41));
  mem<u32>(a1 + 484) = P(mem<s32>(v5 + (40)));
  mem<u32>(a1 + 488) = P(v14);
  mem<u32>(a1 + 492) = P(mem<s32>(v5 + (42)));
  mem<u32>(a1 + 496) = P(mem<s32>(v5 + (43)));
  mem<u32>(a1 + 500) = P(mem<s32>(v5 + (44)));
  mem<u32>(a1 + 504) = P(mem<s32>(v5 + (45)));
  mem<u32>(a1 + 344) = P(mem<u32>(a1 + 42836));
  mem<u32>(a1 + 336) = P(v3);
  v15 = mem<u32>(a1 + 344);
  if ( mem<u32>(a1 + 336) > v15 )
    mem<u32>(a1 + 336) = P(v15);
  if ( mem<s32>(a1 + 336) <= 0 )
    mem<u32>(a1 + 336) = 1;
  return (s32)a1;
}

// 8011B8B8 pl_item029_waza__FP7task_st
void pl_item029_waza(task_st* t) {
    alignas(8) u8 frame_[48] = {};  // original stack layout
    f32& v27 = *reinterpret_cast<f32*>(frame_ + 8);
    f32& v28 = *reinterpret_cast<f32*>(frame_ + 12);
    f32 (&v29)[3] = *reinterpret_cast<f32 (*)[3]>(frame_ + 16);
    s32 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    f64 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 j = 0;
    s16 v20 = 0;
    s32 v21 = 0;
    s32 v22 = 0;
    s32 i = 0;
    f64 v24 = 0;
    s32 v25 = 0;
    s32 v26 = 0;

  v2 = t->at<u32>(140);
  result = G<s32>(0x805ABDF8);
  v4 = G<s32>(0x805ABDF8) + 43896 * v2;
  if ( !mem<u16>(v4 + 238) )
    do_chr_anim(P(mem<u32>(v4 + 252)));
  v5 = (s8)t->at<u8>(24);
  if ( v5 == 3 )
  {
    result = t->at<u32>(36);
    t->at<u32>(36) = P(result - 1);
    if ( result == 1 )
    {
      v21 = 0;
      v22 = 0;
      for ( i = 0; ; i += 4 )
      {
        v26 = G<s32>(0x805ABDF8);
        if ( v21 >= mem<s16>(G<s32>(0x805ABDF8) + 1940926) )
          break;
        v24 = 0.0f;
        v25 = 43896 * mem<s16>(G<s32>(0x805ABDF8) + v22 + 1940912);
        mem<u32>(G<s32>(0x805ABDF8) + i + 1940884) = 1;
        make_efc( 513, P(v26 + v25 + 156), P(G<s32>(0x805ABDF8) + i + 1940884), P(v26 + v25 + 42600), P(t), v24, v24, v24, 1.0f);
        v22 += 2;
        ++v21;
      }
      t->at<u32>(36) = 120;
      ++t->at<u8>(24);
    }
  }
  else if ( v5 >= 3 )
  {
    if ( v5 == 5 )
    {
      result = t->at<u32>(36);
      t->at<u32>(36) = P(result - 1);
      if ( result == 1 )
      {
        mem<u16>(v4 + 6) = 0;
        mem<u32>(v4 + 42796) &= ~t->at<u32>(148);
        mem<u32>(t) = reinterpret_cast<u32>(&player_task);
        result = mem<u32>(G<s32>(0x805ABDF8) + 1921636);
        mem<u32>(G<s32>(0x805ABDF8) + 1921636) = P(result - 1);
        t->at<u8>(24) = 0;
      }
    }
    else if ( v5 < 5 )
    {
      result = t->at<u32>(36);
      if ( result )
        t->at<u32>(36) = P(result - 1);
      if ( !t->at<u32>(36) )
      {
        mem<u32>(G<s32>(0x805ABDF8) + 1940880) = 2;
        if ( mem<u16>(G<s32>(0x805ABDF8) + 1940926) )
          b_mess_entry(mem<s16>(v4 + 12), 0, 23, 1);
        else
          b_mess_entry(mem<s16>(v4 + 12), 0, 21, 1);
        t->at<u32>(36) = 120;
        ++t->at<u8>(24);
      }
    }
  }
  else if ( v5 == 1 )
  {
    result = mem<u32>(v4 + 252);
    if ( mem<u16>(result + 12) == 80 )
    {
      b_camera_reset();
      mem<u16>(v4 + 14) = 0;
      if ( mem<u16>(G<s32>(0x805ABDF8) + 131688) )
        mem<u16>(G<s32>(0x805ABDF8) + 131692) = 1;
      if ( mem<u16>(G<s32>(0x805ABDF8) + 175584) )
        mem<u16>(G<s32>(0x805ABDF8) + 175588) = 1;
      if ( mem<u16>(G<s32>(0x805ABDF8) + 219480) )
        mem<u16>(G<s32>(0x805ABDF8) + 219484) = 1;
      if ( mem<u16>(G<s32>(0x805ABDF8) + 263376) )
        mem<u16>(G<s32>(0x805ABDF8) + 263380) = 1;
      Se_On(0, 426, 0);
      mem<u32>(G<s32>(0x805ABDF8) + 1940880) = 1;
      ++t->at<u8>(24);
    }
  }
  else if ( v5 >= 1 )
  {
    result = mem<u32>(v4 + 252);
    if ( mem<u16>(result + 18) )
    {
      if ( (mem<u32>(v4 + 552) & 1) != 0 )
      {
        v20 = 7;
      }
      else if ( 100 * mem<u32>(v4 + 336) / mem<u32>(v4 + 344) > 20 )
      {
        v20 = 0;
      }
      else
      {
        v20 = (mem<u16>(v4 + 2) || !mem<u32>(v4 + 584))
           && b_absolute_zero_check(P((u8*)v4)) == 0;
      }
      mem<u16>(v4 + 232) = P(v20);
      mem<u16>(mem<u32>(v4 + 252) + 8) = P(mem<u16>(v4 + 232));
      mem<u16>(mem<u32>(v4 + 252) + 12) = -11;
      mem<u16>(mem<u32>(v4 + 252) + 14) = 1;
      set_chr_anim(P(mem<u32>(v4 + 252)));
      mem<u32>(G<s32>(0x805ABDF8) + 1940880) = 1;
      t->at<u32>(36) = 60;
      ++t->at<u8>(24);
    }
  }
  else if ( v5 >= 0 )
  {
    t->at<u32>(32) = P(mem<u32>(G<s32>(0x805ABDF8) + 614724));
    b_get_fighter_target_cur_pos(P(v29), P(&v28), P(&v27), P(t->at<u32>(32)));
    v6 = 1.0f;
    mem<u32>(G<s32>(0x805ABDF8) + 1940880) = 0;
    make_efc(373, 0, P(G<s32>(0x805ABDF8) + 1940880), 0, P(t), v29[0], v28, v27, v6);
    v7 = 0;
    mem<u32>(G<s32>(0x805ABDF8) + 614976) = 1;
    v8 = 0;
    mem<u32>(G<s32>(0x805ABDF8) + 614980) = P(t->at<u32>(140));
    mem<u32>(G<s32>(0x805ABDF8) + 614984) = P(mem<s16>(v4 + 2));
    mem<u32>(G<s32>(0x805ABDF8) + 614988) = P(t->at<u32>(32));
    mem<u32>(G<s32>(0x805ABDF8) + 614992) = P(mem<s16>(G<s32>(0x805ABDF8) + 43896 * t->at<u32>(32) + 2));
    mem<u16>(G<s32>(0x805ABDF8) + 1940926) = 0;
    v9 = 3;
    do
    {
      if ( v8 != t->at<u32>(140) && (mem<u32>(G<s32>(0x805ABDF8) + v7 + 552) & 0x10) != 0 )
      {
        mem<u32>(G<s32>(0x805ABDF8) + v7 + 576) = 1;
        v10 = G<s32>(0x805ABDF8);
        v11 = mem<s16>(G<s32>(0x805ABDF8) + 1940926);
        mem<u16>(G<s32>(0x805ABDF8) + 1940926) = P(v11 + 1);
        mem<u16>(v10 + 2 * v11 + 1940912) = P(v8);
      }
      ++v8;
      v7 += 43896;
      --v9;
    }
    while ( v9 );
    v12 = 3;
    v13 = 131688;
    do
    {
      if ( v12 != t->at<u32>(32) && b_life_check(v12) )
      {
        v14 = G<s32>(0x805ABDF8) + v13;
        if ( (mem<u32>(G<s32>(0x805ABDF8) + v13 + 552) & 0x10) != 0 )
        {
          mem<u32>(v14 + 576) = 1;
          v15 = G<s32>(0x805ABDF8);
          v16 = mem<s16>(G<s32>(0x805ABDF8) + 1940926);
          mem<u16>(G<s32>(0x805ABDF8) + 1940926) = P(v16 + 1);
          mem<u16>(v15 + 2 * v16 + 1940912) = P(v12);
        }
        else if ( (mem<u32>(v14 + 568) & 0x20) != 0 )
        {
          mem<u32>(v14 + 576) = 1;
          v17 = G<s32>(0x805ABDF8);
          v18 = mem<s16>(G<s32>(0x805ABDF8) + 1940926);
          mem<u16>(G<s32>(0x805ABDF8) + 1940926) = P(v18 + 1);
          mem<u16>(v17 + 2 * v18 + 1940912) = P(v12);
        }
      }
      ++v12;
      v13 += 43896;
    }
    while ( v12 < 7 );
    Se_On(0, mem<s16>(gc<u8>(0x80327BBC) + 2 * (mem<s16>(v4 + 2))), 0);
    mem<u16>(v4 + 14) = 1;
    b_set_camera3(180, 1, 3, P(t->at<u32>(140)));
    for ( j = 0; j < 4; ++j )
    {
      if ( b_life_check(j + 3) )
        mem<u16>(G<s32>(0x805ABDF8) + 43896 * (j + 3) + 4) = 0;
    }
    if ( mem<s16>(gc<u8>(0x803275BC)) > 0 )
      make_efc( mem<s16>(gc<u8>(0x803275BC)), P(v4 + 156), 0, P(v4 + 42600), 0, mem<f32>(v4 + 72), mem<f32>(v4 + 76), mem<f32>(v4 + 80), 1.0f);
    mem<u16>(v4 + 232) = 8;
    mem<u16>(mem<u32>(v4 + 252) + 8) = P(mem<u16>(v4 + 232));
    mem<u16>(mem<u32>(v4 + 252) + 12) = -3;
    mem<u16>(mem<u32>(v4 + 252) + 14) = 0;
    set_chr_anim(P(mem<u32>(v4 + 252)));
    ++t->at<u8>(24);
  }
  return;
}

// 8011BF7C b_sub_weapon_motion_check__FP11BTL_FIGHTER
s32 b_sub_weapon_motion_check(u8* a1) {
    u8* v1 = nullptr;
    s16 v2 = 0;
    s16 v3 = 0;
    s32 v4 = 0;
    s16 v5 = 0;

  v1 = P(a1);
  if ( mem<u16>(a1 + 232) == 16 )
  {
    a1 = P(mem<u32>(a1 + 252));
    if ( mem<u16>(a1 + 18) )
    {
      if ( (at<u32>(v1, 552) & 1) != 0 )
      {
        v2 = 7;
      }
      else if ( 100 * at<u32>(v1, 336) / at<u32>(v1, 344) > 20 )
      {
        v2 = 0;
      }
      else
      {
        v2 = (at<u16>(v1, 2) || !at<u32>(v1, 584)) && b_absolute_zero_check(P(v1)) == 0;
      }
      at<u16>(v1, 232) = P(v2);
      mem<u16>(at<u32>(v1, 252) + 8) = P(at<u16>(v1, 232));
      mem<u16>(at<u32>(v1, 252) + 12) = -11;
      mem<u16>(at<u32>(v1, 252) + 14) = 1;
      set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v1) + 252)));
    }
  }
  if ( !at<u16>(v1, 2) && at<u32>(v1, 584) == 1 && at<u16>(v1, 232) == 19 )
  {
    a1 = P(mem<u32>(reinterpret_cast<u8*>(v1) + 252));
    if ( mem<u16>(a1 + 18) )
    {
      if ( (at<u32>(v1, 552) & 1) != 0 )
        v3 = 7;
      else
        v3 = 0;
      at<u16>(v1, 232) = P(v3);
      mem<u16>(at<u32>(v1, 252) + 8) = P(at<u16>(v1, 232));
      mem<u16>(at<u32>(v1, 252) + 12) = -11;
      mem<u16>(at<u32>(v1, 252) + 14) = 1;
      set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v1) + 252)));
    }
  }
  if ( !at<u16>(v1, 2) && at<u32>(v1, 584) == 2 )
  {
    v4 = at<s16>(v1, 232);
    if ( v4 == 19 || v4 == 20 || v4 == 18 )
    {
      a1 = P(mem<u32>(reinterpret_cast<u8*>(v1) + 252));
      if ( mem<u16>(a1 + 18) )
      {
        if ( (at<u32>(v1, 552) & 1) != 0 )
          v5 = 7;
        else
          v5 = 0;
        at<u16>(v1, 232) = P(v5);
        mem<u16>(at<u32>(v1, 252) + 8) = P(at<u16>(v1, 232));
        mem<u16>(at<u32>(v1, 252) + 12) = -11;
        mem<u16>(at<u32>(v1, 252) + 14) = 1;
        { set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v1) + 252))); return 0; }
      }
    }
  }
  return (s32)a1;
}

// 8011C208 pl_item_waza__FP7task_st
void pl_item_waza(task_st* t) {
    s32 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    char* v8 = nullptr;
    s32 v9 = 0;
    s32 i = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s16 v13 = 0;

  v2 = t->at<u32>(140);
  result = G<s32>(0x805ABDF8);
  v4 = G<s32>(0x805ABDF8) + 43896 * v2;
  if ( !mem<u16>(v4 + 238) )
    do_chr_anim(P(mem<u32>(v4 + 252)));
  v5 = (s8)t->at<u8>(24);
  if ( v5 == 2 )
  {
    v11 = t->at<s16>(136);
    if ( (u16)v11 && v11 == t->at<u32>(132) )
    {
      b_camera_reset();
      t->at<u16>(136) = 0;
      mem<u16>(v4 + 14) = 0;
      if ( mem<u16>(G<s32>(0x805ABDF8) + 131688) )
        mem<u16>(G<s32>(0x805ABDF8) + 131692) = 1;
      if ( mem<u16>(G<s32>(0x805ABDF8) + 175584) )
        mem<u16>(G<s32>(0x805ABDF8) + 175588) = 1;
      if ( mem<u16>(G<s32>(0x805ABDF8) + 219480) )
        mem<u16>(G<s32>(0x805ABDF8) + 219484) = 1;
      if ( mem<u16>(G<s32>(0x805ABDF8) + 263376) )
        mem<u16>(G<s32>(0x805ABDF8) + 263380) = 1;
      if ( mem<u16>(v4 + 10) == 4 )
        Se_On(0, 10, 0);
    }
    ++t->at<u32>(132);
    v12 = t->at<u32>(144);
    if ( v12 )
      t->at<u32>(144) = P(v12 - 1);
    result = mem<u32>(v4 + 252);
    if ( mem<u16>(result + 18) )
    {
      if ( (mem<u32>(v4 + 552) & 1) != 0 )
      {
        v13 = 7;
      }
      else if ( 100 * mem<u32>(v4 + 336) / mem<u32>(v4 + 344) > 20 )
      {
        v13 = 0;
      }
      else
      {
        v13 = (mem<u16>(v4 + 2) || !mem<u32>(v4 + 584))
           && b_absolute_zero_check(P((u8*)v4)) == 0;
      }
      mem<u16>(v4 + 232) = P(v13);
      mem<u16>(mem<u32>(v4 + 252) + 8) = P(mem<u16>(v4 + 232));
      mem<u16>(mem<u32>(v4 + 252) + 12) = -11;
      mem<u16>(mem<u32>(v4 + 252) + 14) = 1;
      set_chr_anim(P(mem<u32>(v4 + 252)));
      ++t->at<u8>(24);
    }
  }
  else if ( v5 >= 2 )
  {
    if ( v5 < 4 )
    {
      ++t->at<u32>(132);
      result = t->at<u32>(144);
      if ( result )
        t->at<u32>(144) = P(result - 1);
      if ( !t->at<u32>(144) )
      {
        result = b_get_judgment_cnt();
        if ( !result )
        {
          mem<u16>(v4 + 6) = 0;
          mem<u32>(v4 + 42796) &= ~t->at<u32>(148);
          mem<u32>(t) = reinterpret_cast<u32>(&player_task);
          result = mem<u32>(G<s32>(0x805ABDF8) + 1921636);
          mem<u32>(G<s32>(0x805ABDF8) + 1921636) = P(result - 1);
        }
      }
    }
  }
  else if ( t->at<u8>(24) )
  {
    if ( v5 >= 0 )
    {
      result = mem<u32>(v4 + 252);
      if ( mem<s16>(result + 12) >= 0 )
      {
        t->at<u32>(132) = 2;
        ++t->at<u8>(24);
      }
    }
  }
  else
  {
    v6 = 0;
    v7 = 0;
    t->at<u32>(132) = 0;
    while ( v7 < mem<u32>(G<s32>(0x805ABDF8) + 614720) )
    {
      b_add_judgment_list( P(t->at<u32>(140)), P(mem<u32>(G<s32>(0x805ABDF8) + v6 + 614724)), mem<s16>(v4 + 8), mem<s16>(v4 + 10), P(&t->at<u8>(40)), 100);
      v6 += 4;
      ++v7;
    }
    if ( mem<u16>(v4 + 10) == 4 )
      v8 = P((char*)(gc<u8>(0x80326964) + 4 * (27 * mem<s16>(v4 + 8))));
    else
      v8 = P((char*)(gc<u8>(0x80337100)) + 108 * mem<s16>(v4 + 8));
    v9 = mem<s16>(reinterpret_cast<u8*>(v8) + 24);
    if ( (v9 & 0x8000u) == 0 )
    {
      b_set_camera3(v9, 1, 3, P(t->at<u32>(140)));
      for ( i = 0; i < 4; ++i )
      {
        if ( b_life_check(i + 3) )
          mem<u16>(G<s32>(0x805ABDF8) + 43896 * (i + 3) + 4) = 0;
      }
    }
    Se_On(0, mem<s16>(gc<u8>(0x80327BBC) + 2 * (mem<s16>(v4 + 2))), 0);
    Se_On(0, 277, 0);
    mem<u16>(v4 + 232) = 8;
    mem<u16>(mem<u32>(v4 + 252) + 8) = P(mem<u16>(v4 + 232));
    mem<u16>(mem<u32>(v4 + 252) + 12) = -3;
    mem<u16>(mem<u32>(v4 + 252) + 14) = 0;
    set_chr_anim(P(mem<u32>(v4 + 252)));
    mem<u16>(v4 + 14) = 1;
    ++t->at<u8>(24);
  }
  return;
}

// 8011C638 pl_base_attack__FP7task_st
void pl_base_attack(task_st* t) {
    s32 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;

  v2 = t->at<u32>(140);
  result = G<s32>(0x805ABDF8);
  v4 = G<s32>(0x805ABDF8) + 43896 * v2;
  if ( !mem<u16>(v4 + 238) )
    do_chr_anim(P(mem<u32>(v4 + 252)));
  if ( t->at<u8>(24) == 1 )
  {
    ++t->at<u32>(132);
    while ( 1 )
    {
      result = b_seq(P(&t->at<u8>(40)), P(t), P(t->at<u32>(140)));
      if ( !result )
        break;
      if ( mem<u16>(result + 2) == 49 )
      {
        result = mem<u32>(G<s32>(0x805ABDF8) + 1921636);
        mem<u32>(G<s32>(0x805ABDF8) + 1921636) = P(result - 1);
        return;
      }
    }
  }
  else if ( !t->at<u8>(24) )
  {
    v5 = 0;
    v6 = 0;
    while ( v5 < mem<u32>(G<s32>(0x805ABDF8) + 614720) )
    {
      b_add_judgment_list2( P(t->at<u32>(140)), P(mem<u32>(G<s32>(0x805ABDF8) + v6 + 614724)), mem<s16>(v4 + 8), mem<s16>(v4 + 10), P(&t->at<u8>(40)), 100);
      v6 += 4;
      ++v5;
    }
    ++t->at<u8>(24);
  }
  return;
}

// 8011C770 player_task_esc__FP7task_st
void player_task_esc(task_st* t) {
    s32 v2 = 0;
    s32 result = 0;

  v2 = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(140);
  do_chr_anim(P(mem<u32>(v2 + 252)));
  ++t->at<u32>(132);
  while ( 1 )
  {
    result = b_seq(P(&t->at<u8>(40)), P(t), P(t->at<u32>(140)));
    if ( !result )
      break;
    if ( mem<u16>(result + 2) == 49 )
    {
      mem<u16>(v2 + 6) = 11;
      t->func = &player_task_idle;
      return;
    }
  }
  return;
}

// 8011C80C player_task_gaurd__FP7task_st
void player_task_gaurd(task_st* t) {
    s32 result = 0;

  do_chr_anim(P(mem<u32>(G<s32>(0x805ABDF8) + 43896 * t->at<u32>(140) + 252)));
  ++t->at<u32>(132);
  do
    result = b_seq(P(&t->at<u8>(40)), P(t), P(t->at<u32>(140)));
  while ( result && mem<u16>(result + 2) != 49 );
  return;
}

// 8011C888 player_task_win__FP7task_st
void player_task_win(task_st* t) {
    s32 v2 = 0;
    s32 result = 0;

  v2 = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(140);
  do_chr_anim(P(mem<u32>(v2 + 252)));
  result = mem<u32>(v2 + 252);
  if ( mem<u16>(result + 18) )
  {
    mem<u16>(v2 + 6) = 0;
    mem<u32>(t) = reinterpret_cast<u32>(&player_task);
    return;
  }
  return;
}

// 8011C8FC player_task_appear_fin__FP7task_st
void player_task_appear_fin(task_st* t) {
    s32 v2 = 0;
    s32 result = 0;
    s16 v4 = 0;

  v2 = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(140);
  do_chr_anim(P(mem<u32>(v2 + 252)));
  result = mem<u32>(v2 + 252);
  if ( mem<u16>(result + 18) )
  {
    if ( (mem<u32>(v2 + 552) & 1) != 0 )
    {
      v4 = 7;
    }
    else if ( 100 * mem<u32>(v2 + 336) / mem<u32>(v2 + 344) > 20 )
    {
      v4 = 0;
    }
    else
    {
      v4 = (mem<u16>(v2 + 2) || !mem<u32>(v2 + 584))
        && b_absolute_zero_check(P((u8*)v2)) == 0;
    }
    mem<u16>(v2 + 232) = P(v4);
    mem<u16>(mem<u32>(v2 + 252) + 8) = P(mem<u16>(v2 + 232));
    mem<u16>(mem<u32>(v2 + 252) + 12) = -11;
    mem<u16>(mem<u32>(v2 + 252) + 14) = 1;
    set_chr_anim(P(mem<u32>(v2 + 252)));
    mem<u16>(v2 + 6) = 0;
    mem<u32>(t) = reinterpret_cast<u32>(&player_task);
    return;
  }
  return;
}

// 8011CA10 player_task_appear__FP7task_st
void player_task_appear(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 result = 0;
    u32 v7 = 0;
    s32 v8 = 0;

  v2 = t->at<u32>(140);
  v3 = G<s32>(0x805ABDF8);
  ++t->at<u32>(132);
  v4 = v3 + 43896 * v2;
  while ( 1 )
  {
    result = b_seq(P(&t->at<u8>(40)), P(t), P(t->at<u32>(140)));
    if ( !result )
      break;
    v5 = mem<s16>(result + 2);
    switch ( v5 )
    {
      case '"':
        mem<u16>(v4 + 4) = 1;
        mem<u16>(v4 + 44) = 1;
        mem<u16>(v4 + 46) = 0;
        ++t->at<u8>(24);
        break;
      case '1':
        result = 0x80120000u;
        mem<u32>(t) = reinterpret_cast<u32>(&player_task_appear_fin);
        goto LABEL_9;
      case 'G':
        v7 = rand();
        b_stream_start(mem<s16>(gc<u8>(0x80327BA0) + 2 * (2 * mem<s16>(v4 + 2) + (v7 & 1 ^ (v7 >> 31)) - (v7 >> 31))));
        break;
    }
  }
LABEL_9:
  v8 = (s8)t->at<u8>(24);
  if ( v8 == 1 )
  {
    Se_On(0, 16, 0);
    ++t->at<u8>(24);
  }
  else if ( v8 >= 1 && v8 < 3 )
  {
    return do_chr_anim(P(mem<u32>(v4 + 252)));
  }
  return;
}

// 8011CB78 b_get_pl_fwmt__FP11BTL_FIGHTER
s32 b_get_pl_fwmt(u8* a1) {
  if ( (mem<u32>(a1 + 552) & 1) != 0 )
    return 7;
  if ( 100 * mem<u32>(a1 + 336) / mem<u32>(a1 + 344) > 20 )
    return 0;
  if ( mem<u16>(a1 + 2) || !mem<u32>(a1 + 584) )
    return b_absolute_zero_check(P(a1)) == 0;
  return 0;
}

// 8011CC00 b_make_player_task__FiiP7task_st
s32 b_make_player_task(s32 a1, s32 a2, task_st* t) {
    s32 result = 0;

  result = b_make_task(mem<u32>((u32)((gc<u8>(0x8032B8FC))) + 4 * (27 * a2 + 15)), P(t), 0x24210000u);
  mem<u32>(result + 140) = P(a1);
  mem<u32>(result + 148) = 1;
  return result;
}

// 8011CC54 b_player_view_task__FP7task_st
void b_player_view_task(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  if ( mem<u8>(a1 + 24) == 1 )
  {
    a1 = P((u32)arc_sync(0));
    if ( !a1 )
    {
      switch ( t->at<u32>(44) )
      {
        case 0:
          sub_8013CF94(P(t->at<u32>(40)), P(t->at<u32>(52)), P(t->at<u32>(56)));
          break;
        case 1:
          b_make_pl01_view_task(P(t->at<u32>(40)), P(t->at<u32>(52)), P(t->at<u32>(56)));
          break;
        case 2:
          b_make_pl02_view_task(P(t->at<u32>(40)), P(t->at<u32>(52)), P(t->at<u32>(56)));
          break;
        case 3:
          sub_80142150(P(t->at<u32>(40)), P(t->at<u32>(52)), P(t->at<u32>(56)));
          break;
        case 4:
          sub_80143648(P(t->at<u32>(40)), P(t->at<u32>(52)), P(t->at<u32>(56)));
          break;
        case 5:
          b_make_pl05_view_task(P(t->at<u32>(40)), P(t->at<u32>(52)), P(t->at<u32>(56)));
          break;
        case 6:
          sub_80146DA8(P(t->at<u32>(40)), P(t->at<u32>(52)), P(t->at<u32>(56)));
          break;
        default:
          return kill_task(P(t));
      }
      return kill_task(P(t));
    }
  }
  else if ( !mem<u8>(a1 + 24) )
  {
    v2 = mem<u32>(a1 + 44);
    switch ( v2 )
    {
      case 0:
        v3 = mem<u32>(a1 + 56);
        if ( v3 )
        {
          if ( v3 == 1 )
            v4 = 7;
          else
            v4 = 8;
        }
        else
        {
          v4 = 0;
        }
        break;
      case 1:
        v5 = mem<u32>(a1 + 56);
        if ( v5 )
        {
          if ( v5 == 1 )
            v4 = 10;
          else
            v4 = 9;
        }
        else
        {
          v4 = 1;
        }
        break;
      case 2:
        v4 = 2;
        break;
      case 3:
        if ( mem<u32>(a1 + 56) )
          v4 = 11;
        else
          v4 = 3;
        break;
      case 4:
        if ( mem<u32>(a1 + 56) )
          v4 = 12;
        else
          v4 = 4;
        break;
      case 5:
        if ( mem<u32>(a1 + 56) )
        {
          v4 = 13;
          if ( mem<u32>((u32)((gc<u8>(0x80345508))) + 4 * (11 * (s16)((u32)((&g_frameCount)[53 * v2 + 832]) >> 16) + 1)) == 39 )
            v4 = 14;
        }
        else
        {
          v4 = 5;
        }
        break;
      default:
        v4 = 6;
        break;
    }
    b_make_arc_tbl(0, P(mem<u32>(a1 + 48)), P(mem<u32>(gc<u8>(0x80335578) + 4 * (v4))));
    v6 = t->at<u32>(44);
    v7 = mem<u32>((u32)((gc<u8>(0x80345508))) + 4 * (11 * (s16)((u32)((&g_frameCount)[53 * v6 + 832]) >> 16) + 1));
    if ( !v6 && t->at<u32>(56) == 2 )
      v7 = 46;
    b_make_arc_tbl(1, t->at<u16>(48) + 1, P(mem<u32>(gc<u8>(0x803355B4) + 4 * (v7))));
    b_make_arc_tbl(2, 99, nullptr);
    load_arc(0);
    ++t->at<u8>(24);
  }
  return;
}

// 8011CF20 b_make_player_viewer__FP6MATRIXiiPii
s32 b_make_player_viewer(u8* a1, s32 a2, s32 a3, s32* a4, s32 a5) {
    s32 result = 0;

  result = b_make_task(b_player_view_task, nullptr, 0x24210000u);
  mem<u32>(result + 40) = P(a1);
  mem<u32>(result + 44) = P(a2);
  mem<u32>(result + 48) = P(a3);
  mem<u32>(result + 52) = P(a4);
  mem<u32>(result + 56) = P(a5);
  return result;
}

// 8011CF84 player_task__FP7task_st
void player_task(task_st* t) {
    char* v1 = nullptr;
    s32 v3 = 0;
    s32 result = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    f32* v7 = nullptr;
    s32 v8 = 0;
    s32 v9 = 0;
    u8* v10 = nullptr;
    s32 v11 = 0;
    u32 v12 = 0;

  v3 = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(140);
  result = b_sub_weapon_motion_check(P((u8*)v3));
  if ( !mem<u16>(v3 + 238) )
  {
    result = (s32)&g_frameCount;
    if ( !g_pauseCount )
      do_chr_anim(P(mem<u32>(v3 + 252)));
  }
  v5 = mem<s16>(v3 + 6);
  switch ( v5 )
  {
    case 1:
      mem<u32>(v3 + 42596) = 0;
      if ( mem<u16>(v3 + 8) )
      {
        b_seq_init(P(&t->at<u8>(40)), P((gc<u8>(0x8032BD84))), P(t->at<u32>(148)));
        t->at<u32>(32) = 0;
      }
      else
      {
        b_seq_init(P(&t->at<u8>(40)), P((gc<u8>(0x8032BD34))), P(t->at<u32>(148)));
        t->at<u32>(32) = P(30 * t->at<u32>(140));
      }
      t->at<u8>(24) = 0;
      mem<u32>(t) = 0x8011CB50u;
      return;
    case 2:
      ++mem<u32>(G<s32>(0x805ABDF8) + 1921636);
      mem<u32>(v3 + 42796) |= t->at<u32>(148);
      v6 = mem<s16>(v3 + 10);
      v7 = P((f32*)(G<s32>(0x805ABDF8) + 43896 * mem<u32>(v3 + 144)));
      if ( (u16)v6 )
      {
        if ( v6 == 4 )
        {
          v9 = mem<s16>(v3 + 8);
          v1 = P((char*)(gc<u8>(0x80326964) + 4 * (27 * v9)));
          set_string_dic(10, 3, v9);
          if ( (mem<s16>(gc<u8>(0x803263E8) + 2 * (18 * mem<s16>(v3 + 8) + 8)) & 0x1000) == 0 )
            b_mess_entry(mem<s16>(v3 + 12), 0, 0, 0);
        }
      }
      else
      {
        v8 = mem<s16>(v3 + 8);
        v1 = P((char*)(gc<u8>(0x80337100)) + 108 * v8);
        if ( (mem<s32>(gc<u8>(0x80335918) + 4 * (9 * v8 + 4)) & 0x10000000) == 0 )
        {
          set_string_dic(10, 6, v8);
          b_mess_entry(mem<s16>(v3 + 12), 0, 0, 0);
        }
      }
      mem<u32>(t) = mem<u32>(reinterpret_cast<u8*>(v1) + 8);
      if ( !mem<u32>(t) )
        mem<u32>(t) = reinterpret_cast<u32>(&pl_base_attack);
      v10 = P(mem<u32>(reinterpret_cast<u8*>(v1) + 16));
      if ( v10 )
        b_seq_init(P(&t->at<u8>(40)), P(v10), P(t->at<u32>(148)));
      v11 = mem<s16>(reinterpret_cast<u8*>(v1) + 32);
      if ( v11 == -1 )
        t->at<u32>(144) = 0;
      else
        t->at<u32>(144) = P(v11 + mem<s16>(reinterpret_cast<u8*>(v1) + 76));
      mem<f32>(v3 + 42600) = mem<f32>(v7 + (15)) + mem<f32>(v7 + (21));
      mem<f32>(v3 + 42604) = mem<f32>(v7 + (16)) + mem<f32>(v7 + (22));
      mem<f32>(v3 + 42608) = mem<f32>(v7 + (17)) + mem<f32>(v7 + (23));
      t->at<u8>(24) = 0;
      return;
    case 3:
      mem<u16>(v3 + 232) = 10;
      mem<u16>(mem<u32>(v3 + 252) + 8) = P(mem<u16>(v3 + 232));
      mem<u16>(mem<u32>(v3 + 252) + 12) = -3;
      mem<u16>(mem<u32>(v3 + 252) + 14) = 0;
      set_chr_anim(P(mem<u32>(v3 + 252)));
      mem<u32>(t) = reinterpret_cast<u32>(&player_task_win);
      return;
    case 4:
      result = call_fn<s32>(mem<u32>((gc<u8>(0x8032B8FC)) + 4 * (27 * mem<s16>(v3 + 2) + 19)), t);
      mem<u16>(v3 + 6) = 0;
      break;
    case 6:
      result = call_fn<s32>(mem<u32>((gc<u8>(0x8032B8FC)) + 4 * (27 * mem<s16>(v3 + 2) + 21)), t);
      mem<u16>(v3 + 6) = 0;
      break;
    case 5:
      result = call_fn<s32>(mem<u32>((gc<u8>(0x8032B8FC)) + 4 * (27 * mem<s16>(v3 + 2) + 20)), t);
      mem<u16>(v3 + 6) = 0;
      break;
    case 7:
      result = (s32)(gc<u8>(0x8032B8FC)) + 108 * mem<s16>(v3 + 2);
      v12 = mem<u32>(result + 88);
      if ( v12 )
        result = call_fn<s32>(v12, P(t));
      mem<u16>(v3 + 6) = 0;
      break;
    case 8:
      result = call_fn<s32>(mem<u32>((gc<u8>(0x8032B8FC)) + 4 * (27 * mem<s16>(v3 + 2) + 18)), v3);
      mem<u16>(v3 + 6) = 0;
      break;
    case 9:
      if ( mem<u32>(v3 + 584) == 2 )
        b_seq_init(P(&t->at<u8>(40)), P((gc<u8>(0x8032BE74))), P(t->at<u32>(148)));
      else
        b_seq_init(P(&t->at<u8>(40)), P((gc<u8>(0x8032BDE4))), P(t->at<u32>(148)));
      mem<u32>(v3 + 580) = 1;
      mem<u32>(t) = reinterpret_cast<u32>(&player_task_gaurd);
      return;
    case 10:
      b_seq_init(P(&t->at<u8>(40)), P((gc<u8>(0x8032BEB4))), P(t->at<u32>(148)));
      mem<u32>(t) = reinterpret_cast<u32>(&player_task_esc);
      return;
    case 12:
      mem<u32>(t) = mem<u32>((u32)((gc<u8>(0x8032B8FC))) + 4 * (27 * mem<s16>(v3 + 2) + 17));
      mem<u32>(v3 + 42896) = 0;
      mem<u32>(v3 + 42900) = 0;
      t->at<u8>(24) = 0;
      return;
    case 13:
      if ( mem<u32>(v3 + 584) )
      {
        mem<u32>(v3 + 584) = 0;
        call_fn<void>(mem<u32>((gc<u8>(0x8032B8FC)) + 4 * (27 * mem<s16>(v3 + 2) + 18)), v3);
      }
      mem<u8>(v3 + 48) = 0;
      mem<u8>(v3 + 49) = 0;
      mem<u8>(v3 + 50) = 0;
      mem<u8>(v3 + 51) = 0;
      b_fighter_to_player(P(t->at<u32>(140)), mem<s16>(v3 + 2));
      mem<u32>(v3 + 552) = 0;
      return kill_task(P(t));
    case 14:
      ++mem<u32>(G<s32>(0x805ABDF8) + 1921636);
      mem<u32>(t) = reinterpret_cast<u32>(&pl01_absolute);
      t->at<u8>(24) = 0;
      return pl01_absolute(P(t));
  }
  return;
}
