// btl_post.o: draft translation, see work/tools/dec2cpp.py.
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

// 8011DB1C make_battle_post__FP7task_st
void make_battle_post(task_st* t) {
    s32 result = 0;

  b_make_task(b_post, P(t), 0x24270100u);
  result = G<s32>(0x805ABDF8) + 589824;
  mem<u16>(G<s32>(0x805ABDF8) + 614996) = 0;
  return;
}

// 8011DB60 b_post_entry__Fss
s32 b_post_entry(s16 a1_in, s16 a2) {
    s32 a1 = a1_in;  // the register is reused as a word
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 result = 0;

  v2 = G<s32>(0x805ABDF8) + 589824;
  v3 = mem<s16>(G<s32>(0x805ABDF8) + 614996);
  if ( (u16)v3 )
  {
    if ( v3 == 1 && mem<s16>(G<s32>(0x805ABDF8) + 614998) == a1 )
    {
      v4 = mem<s16>(G<s32>(0x805ABDF8) + 615000);
      mem<u16>(G<s32>(0x805ABDF8) + 615000) = P(v4 + 1);
      mem<u32>(&a1) = v2 + 2 * v4;
      mem<u16>(a1 + 25178) = P(a2);
    }
  }
  else
  {
    mem<u16>(G<s32>(0x805ABDF8) + 614996) = 1;
    mem<u16>(G<s32>(0x805ABDF8) + 614998) = P(a1);
    mem<u16>(G<s32>(0x805ABDF8) + 615000) = 1;
    mem<u32>(&a1) = G<s32>(0x805ABDF8) + 589824;
    mem<u16>(G<s32>(0x805ABDF8) + 615002) = P(a2);
  }
  result = set_loword(result, a1);
  return result;
}

// 8011DBD8 b_post__FP7task_st
void b_post(task_st* t) {
    s32 v2 = 0;
    s32 result = 0;
    u32 v4 = 0;

  status_effect_ctrl();
  post_set();
  if ( t->at<u8>(24) == 1 )
  {
    ++t->at<u32>(132);
    while ( 1 )
    {
      v2 = b_seq(P(&t->at<u8>(40)), P(t), -3);
      if ( !v2 )
        break;
      if ( mem<u16>(v2 + 2) == 49 )
      {
        mem<u16>(G<s32>(0x805ABDF8) + 614996) = 0;
        --t->at<u8>(24);
        break;
      }
    }
  }
  else if ( !t->at<u8>(24) && mem<u16>(G<s32>(0x805ABDF8) + 614996) == 1 )
  {
    mem<u16>(G<s32>(0x805ABDF8) + 614996) = 2;
    b_seq_init( P(&t->at<u8>(40)), P((u8*)mem<u32>(gc<u8>(0x805AB898) + 4 * (mem<s16>(G<s32>(0x805ABDF8) + 614998)))), 768);
    ++t->at<u32>(132);
    while ( b_seq(P(&t->at<u8>(40)), P(t), -3) )
      ;
    ++t->at<u8>(24);
  }
  result = G<s32>(0x805ABDF8);
  if ( mem<u32>(G<s32>(0x805ABDF8) + 614608) == 16 )
  {
    v4 = mem<u32>(G<s32>(0x805ABDF8) + 614612);
    mem<u32>(G<s32>(0x805ABDF8) + 614608) = 14;
    mem<u32>(G<s32>(0x805ABDF8) + 614612) = -1;
    return disp_panel(0, 0, 640, 448, 255 - hibyte(v4), 18, 256);
  }
  return;
}

// 8011DD44 post_set__Fv
s32 post_set() {
    s32 v0 = 0;
    s32 i = 0;
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    f64 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 result = 0;

  v0 = 0;
  for ( i = 0; i < 7; ++i )
  {
    v2 = G<s32>(0x805ABDF8) + v0;
    if ( (mem<u16>(G<s32>(0x805ABDF8) + v0) & 1) == 0 )
      goto LABEL_33;
    mem<u32>(v2 + 24) = 13;
    mem<u32>(v2 + 16) = 17;
    mem<u32>(v2 + 32) = P(mem<u32>(G<s32>(0x805ABDF8) + 614648));
    mem<u32>(v2 + 36) = P(b_get_color(P(mem<u32>(G<s32>(0x805ABDF8) + 614648)), 0x707070FFu));
    if ( (mem<u32>(v2 + 552) & 0x10) != 0 )
      mem<u32>(v2 + 32) = P(b_get_color( P(mem<u32>(v2 + 32)), mem<s32>((char*)(gc<u8>(0x80335138)) + ((4 * mem<s32>(gc<u8>(0x804A2064) + 4 * (0))) & 0x7C))));
    mem<u32>(v2 + 28) = P(b_out_line_check(mem<f32>(v2 + 72), mem<f32>(v2 + 76), mem<f32>(v2 + 80)));
    v3 = mem<s16>(v2 + 44);
    if ( v3 != 1 || (mem<u32>(v2 + 552) & 4) != 0 )
    {
      if ( v3 == 2 && (mem<u32>(v2 + 552) & 4) == 0 )
      {
        mem<u16>(v2 + 46) -= 8;
        if ( mem<s16>(v2 + 46) > 0 )
        {
          mem<u32>(v2 + 16) = 19;
          mem<u32>(v2 + 32) = P(mem<s16>(v2 + 46) | mem<u32>(v2 + 32) & 0xFFFFFF00);
          mem<u32>(v2 + 36) = P(mem<s16>(v2 + 46) / 4);
          mem<u32>(v2 + 36) = P((mem<u32>(v2 + 36) << 8) | (mem<u32>(v2 + 36) << 24) | (mem<u32>(v2 + 36) << 16) | 0xFF);
        }
        else
        {
          mem<u16>(v2 + 44) = 0;
          mem<u16>(v2 + 4) = 0;
        }
      }
    }
    else
    {
      mem<u16>(v2 + 46) += 8;
      if ( mem<s16>(v2 + 46) < 255 )
      {
        mem<u32>(v2 + 16) = 19;
        mem<u32>(v2 + 32) = P(mem<s16>(v2 + 46) | mem<u32>(v2 + 32) & 0xFFFFFF00);
        mem<u32>(v2 + 36) = P(mem<s16>(v2 + 46) / 4);
        mem<u32>(v2 + 36) = P((mem<u32>(v2 + 36) << 8) | (mem<u32>(v2 + 36) << 24) | (mem<u32>(v2 + 36) << 16) | 0xFF);
      }
      else
      {
        mem<u16>(v2 + 44) = 0;
      }
    }
    v4 = mem<u32>(v2 + 552);
    if ( (v4 & 2) != 0 && mem<u16>(v2 + 4) )
    {
      if ( !(mem<s32>(gc<u8>(0x804A2064) + 4 * (0)) % 0x78u) )
      {
        v5 = 0.0f;
        mem<u32>(v2 + 24) = 2;
        make_eparts( 576, v5, -10.0f, v5, 1.0f, P((u8*)(v2 + 156)), nullptr, nullptr, nullptr);
      }
    }
    else if ( (v4 & 4) != 0 )
    {
      mem<u32>(v2 + 24) = 3;
      mem<u32>(v2 + 28) = 0;
    }
    mem<u32>(v2 + 20) = P(mem<u32>(v2 + 16));
    v6 = mem<u32>(v2 + 16);
    if ( v6 == 19 )
    {
      mem<u32>(v2 + 20) = 19;
      mem<u32>(v2 + 40) = P(mem<u32>(v2 + 32) | 0xFFFFFF00);
      goto LABEL_33;
    }
    v7 = mem<u8>(v2 + 48);
    if ( v7 == 4 )
    {
LABEL_31:
      mem<u32>(v2 + 20) = P(v6);
      goto LABEL_33;
    }
    if ( mem<u8>(v2 + 48) >= 4u )
    {
      if ( v7 == 8 )
        goto LABEL_31;
      if ( mem<u8>(v2 + 48) >= 8u )
        goto LABEL_33;
    }
    else
    {
      if ( !mem<u8>(v2 + 48) )
        goto LABEL_31;
      if ( mem<u8>(v2 + 48) >= 3u )
        goto LABEL_33;
    }
    mem<u32>(v2 + 20) = 19;
    mem<u32>(v2 + 40) = P(mem<u8>(v2 + 51) | 0xFFFFFF00);
LABEL_33:
    v0 += 43896;
  }
  mem<u32>(G<s32>(0x805ABDF8) + 614608) = P(mem<u32>(G<s32>(0x805ABDF8) + 614616));
  result = G<s32>(0x805ABDF8) + 589824;
  mem<u32>(G<s32>(0x805ABDF8) + 614612) = P(mem<u32>(G<s32>(0x805ABDF8) + 614620));
  return result;
}

// 8011E084 status_effect_ctrl__Fv
s32 status_effect_ctrl() {
    s32 v0 = 0;
    s32 v1 = 0;
    s32 v2 = 0;
    s32 v3 = 0;
    s32* v4 = nullptr;
    s32 v5 = 0;
    s32* v6 = nullptr;
    s32 v7 = 0;
    s32 i = 0;
    f64 v9 = 0;
    s32 result = 0;

  v0 = 0;
  v1 = 0;
  do
  {
    v2 = G<s32>(0x805ABDF8) + v1;
    if ( mem<u32>(G<s32>(0x805ABDF8) + v1 + 552) != mem<u32>(G<s32>(0x805ABDF8) + v1 + 276) )
    {
      v3 = G<s32>(0x805ABDF8) + v1;
      v4 = P((gc<u8>(0x803351B8)));
      v5 = 0;
      v6 = P((gc<u8>(0x803351B8)));
      do
      {
        if ( (mem<u32>(v2 + 276) & mem<s32>(v6)) != 0 && (mem<u32>(v2 + 552) & mem<s32>(v6)) == 0 )
        {
          mem<u32>(v3 + 256) = 2;
          if ( mem<s32>(v6) == 4 )
          {
            Se_On(0, 324, 0);
            make_efc( 2, 0, 0, P(v2 + 42600), 0, (f32)(mem<f32>(v2 + 72) + mem<f32>(v2 + 84)), (f32)(mem<f32>(v2 + 76) + mem<f32>(v2 + 88)), (f32)(mem<f32>(v2 + 80) + mem<f32>(v2 + 92)), 1.0f);
          }
          else if ( mem<s32>(v6) == 16 )
          {
            if ( v0 >= 3 )
            {
              if ( (mem<u32>(v2 + 568) & 0x20) == 0 )
                mem<u32>(v2 + 576) = 0;
            }
            else
            {
              mem<u32>(v2 + 576) = 0;
            }
          }
        }
        ++v5;
        v3 += 4;
        v6 += 2;
      }
      while ( v5 < 5 );
      v7 = v2;
      for ( i = 0; i < 5; ++i )
      {
        if ( (mem<u32>(v2 + 276) & mem<s32>(v4)) == 0 && (mem<u32>(v2 + 552) & mem<s32>(v4)) != 0 )
        {
          v9 = 0.0f;
          mem<u32>(v7 + 256) = 1;
          make_efc((s16)mem<s32>(v4 + (1)), P(v2 + 156), P(v7 + 256), P(v2 + 42600), 0, v9, v9, v9, 1.0f);
          if ( mem<s32>(v4) == 16 && mem<s16>(v2 + 12) == mem<u32>(G<s32>(0x805ABDF8) + 614980) )
            b_operation_reset();
          if ( v0 < 3 && mem<s32>(v4) == 1 )
            flag_on(1300);
          if ( v0 < 3 && mem<s32>(v4) == 2 )
            flag_on(1302);
          if ( v0 < 3 && mem<s32>(v4) == 4 )
            flag_on(1304);
          if ( v0 < 3 && mem<s32>(v4) == 16 )
            flag_on(1306);
          if ( v0 < 3 && mem<s32>(v4) == 8 )
            flag_on(1308);
        }
        v7 += 4;
        v4 += 2;
      }
    }
    if ( mem<u16>(v2 + 4) )
    {
      if ( (mem<u32>(v2 + 552) & mem<s32>(gc<u8>(0x803351B8))) != 0 )
        mem<u32>(v2 + 256) = 1;
      if ( (mem<u32>(v2 + 552) & mem<s32>(gc<u8>(0x803351C0))) != 0 )
        mem<u32>(v2 + 260) = 1;
      if ( (mem<u32>(v2 + 552) & mem<s32>(gc<u8>(0x803351C8))) != 0 )
        mem<u32>(v2 + 264) = 1;
      if ( (mem<u32>(v2 + 552) & mem<s32>(gc<u8>(0x803351D0))) != 0 )
        mem<u32>(v2 + 268) = 1;
      if ( (mem<u32>(v2 + 552) & mem<s32>(gc<u8>(0x803351D8))) != 0 )
        mem<u32>(v2 + 272) = 1;
    }
    else
    {
      if ( mem<u32>(v2 + 256) == 1 )
        mem<u32>(v2 + 256) = 0;
      if ( mem<u32>(v2 + 260) == 1 )
        mem<u32>(v2 + 260) = 0;
      if ( mem<u32>(v2 + 264) == 1 )
        mem<u32>(v2 + 264) = 0;
      if ( mem<u32>(v2 + 268) == 1 )
        mem<u32>(v2 + 268) = 0;
      if ( mem<u32>(v2 + 272) == 1 )
        mem<u32>(v2 + 272) = 0;
    }
    result = G<s32>(0x805ABDF8) + 1966080;
    if ( !mem<u32>(G<s32>(0x805ABDF8) + 1940936) )
    {
      if ( mem<u32>(v2 + 268) != 2 )
        mem<u32>(v2 + 268) = 0;
      if ( mem<u32>(v2 + 272) != 2 )
        mem<u32>(v2 + 272) = 0;
    }
    mem<u16>(v2 + 238) &= ~1u;
    if ( (mem<u32>(v2 + 552) & 4) != 0 )
      mem<u16>(v2 + 238) |= 1u;
    ++v0;
    mem<u32>(v2 + 276) = P(mem<u32>(v2 + 552));
    v1 += 43896;
  }
  while ( v0 < 7 );
  return result;
}
