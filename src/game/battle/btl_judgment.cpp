// btl_judgment.o: draft translation, see work/tools/dec2cpp.py.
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

// 80110FB4 kill_enemy__FiP11BTL_FIGHTER
s32 kill_enemy(s32 a1, u8* a2) {
    s32* v3 = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s16* v11 = nullptr;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 result = 0;
    s32 v16 = 0;

  if ( a1 < 3 )
  {
    v3 = P(&(&g_frameCount)[mem<s16>(G<s32>(0x805ABDF8) + 43896 * a1 + 2)]);
    ++mem<s32>(v3 + (1494));
    mem<s32>(v3 + (1494)) = P(b_max_counter_check(mem<s32>(v3 + (1494))));
    v4 = mem<u32>(a2 + 43016);
    if ( v4 == 2 )
    {
      ++G<s32>(0x804A381C);
      G<s32>(0x804A381C) = P(b_max_counter_check(G<s32>(0x804A381C)));
      if ( G<s32>(0x804A381C) == 100 )
        check_target_data(34);
    }
    else if ( v4 == 1 )
    {
      ++G<s32>(0x804A3818);
      G<s32>(0x804A3818) = P(b_max_counter_check(G<s32>(0x804A3818)));
      if ( G<s32>(0x804A3818) == 100 )
        check_target_data(33);
    }
  }
  v5 = mem<s16>(a2 + 2);
  v6 = v5 < 0 && (v5 & 7) != 0;
  (&G<u8>(0x804A38E4))[(v5 >> 3) + v6] |= 1 << (rol32((v5 << 29) - ((u32)v5 >> 31), 3) + (v5 < 0));
  v7 = G<s32>(0x804A37B8) + G<s32>(0x804A37BC) + G<s32>(0x804A37C0) + G<s32>(0x804A37C4) + G<s32>(0x804A37C8) + G<s32>(0x804A37CC) + G<s32>(0x804A37D0);
  switch ( v7 )
  {
    case 100:
      check_target_data(9);
      break;
    case 500:
      check_target_data(10);
      break;
    case 1000:
      check_target_data(11);
      break;
  }
  v8 = 0;
  v9 = 0;
  v10 = 137;
  do
  {
    if ( (*((u8*)&(&g_frameCount)[1569] + ((u64)v9 >> 3) + (v9 < 0 && (v9 & 7) != 0)) & (1 << (rol32((v9 << 29) - ((u32)v9 >> 31), 3) + (v9 < 0)))) != 0 )
      ++v8;
    ++v9;
    --v10;
  }
  while ( v10 );
  if ( v8 > 30 )
    flag_on(1268);
  if ( v8 > 40 )
    flag_on(1269);
  if ( v8 > 50 )
    flag_on(1270);
  v11 = P((s16*)(gc<u8>(0x80327A28)));
  v12 = 0;
  v13 = 17;
  do
  {
    v14 = mem<s16>(v11);
    v16 = ((u64)mem<s16>(v11) >> 3) + (v14 < 0 && (v14 & 7) != 0);
    result = (u32)v14 >> 31;
    if ( (*((u8*)&(&g_frameCount)[1569] + v16) & (1 << (rol32((mem<s16>(v11) << 29) - result, 3) + result))) != 0 )
      ++v12;
    ++v11;
    --v13;
  }
  while ( v13 );
  if ( v12 >= 16 )
    flag_on(1336);
  if ( (G<u8>(0x804A38F1) & 8) != 0 )
    { flag_on(1338); return 0; }
  return result;
}

// 80111268 make_judgment_task__FP7task_st
void make_judgment_task(task_st* t) {
  { b_make_task(judgment_main_task, P(t), 0x24270000u); return; }
}

// 80111298 judgment_em_exec__FP13JUDGMENT_WORKiP11BTL_FIGHTER
s32 judgment_em_exec(u8* a1, s32 a2, u8* a3) {
    s32 v3 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    u8* v10 = nullptr;
    s32 v11 = 0;
    u8* v12 = nullptr;
    s32 v13 = 0;
    u32* v14 = nullptr;
    s32 v15 = 0;
    u8* v16 = nullptr;
    u8* v17 = nullptr;
    s32 result = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    s32* v21 = nullptr;
    s32 v22 = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    s32 v25 = 0;
    s32 v26 = 0;
    s32 v27 = 0;
    s32 v28 = 0;
    u8* v29 = nullptr;
    s32 v30 = 0;
    u8* v31 = nullptr;
    s32 v32 = 0;
    u8* v33 = nullptr;
    s32 v34 = 0;
    s32 v35 = 0;
    s32 v36 = 0;

  if ( !mem<u16>(a3 + 238) && mem<u16>(mem<u32>(a3 + 252) + 18) )
  {
    v7 = mem<s16>(a3 + 232);
    if ( v7 != 257 || mem<s16>(a3 + 43882) == -1 )
    {
      if ( (u16)(v7 - 256) <= 1u || v7 == 512 )
      {
        mem<u16>(a3 + 232) = P(mem<u16>(a3 + 234));
        B_EM_SET_ANIM( P(a3), mem<s16>(a3 + 232), -mem<s16>((u32)((gc<u8>(0x8031D2F0))) + 2 * (52 * mem<s16>(a3 + 2) + 29)), 1);
      }
    }
    else
    {
      mem<u16>(a3 + 232) = 512;
      B_EM_SET_ANIM(P(a3), mem<s16>(a3 + 232), 0, 0);
    }
  }
  v8 = 4 * a2;
  v9 = 2 * a2;
  v10 = P(a3);
  v11 = 0;
  v12 = P(&a1[4 * a2]);
  v13 = 2 * a2 + 100;
  do
  {
    v14 = P(mem<u32>(reinterpret_cast<u8*>(v10) + 592));
    if ( v14 && mem<u32>(v14) == at<u32>(v10, 596) )
    {
      v15 = mem<u32>(a3 + 21872);
      if ( v15 >= 266 )
      {
LABEL_71:
        at<u32>(v10, 592) = 0;
        goto LABEL_72;
      }
      v16 = P(&a3[64 * v15 + 21876]);
      btl_calc(P(v10 + 592), P(v16));
      ++mem<u32>(a3 + 21872);
      if ( at<u16>(v16, 8) )
      {
        v17 = P(&a1[v8]);
        at<u32>(v17, 16) = 2;
        at<u32>(v17, 44) = 0;
        at<u32>(v17, 72) = 0;
        at<u32>(v17, 116) = 0;
        mem<u16>(a3 + 152) = 0;
        mem<f32>(a3 + 80) = mem<f32>(a3 + 68);
        mem<u16>(a3 + 6) = 2;
        mem<u16>(a3 + 238) |= 0x40u;
        return kill_enemy(at<u32>(v16, 56), P(a3));
      }
      if ( !mem<u32>(a3 + 336) && !at<u32>(v16, 60) )
        kill_enemy(at<u32>(v16, 56), P(a3));
      v19 = at<u32>(v16, 56);
      if ( v19 < 3 )
      {
        v20 = mem<s16>(G<s32>(0x805ABDF8) + 43896 * v19 + 2);
        b_max_damage_check(v20, at<u32>(v16, 48));
        if ( at<u16>(v16, 38) )
        {
          v21 = P(&(&G<s32>(0x804A37F0))[v20]);
          ++mem<s32>(v21);
          mem<s32>(v21) = P(b_max_counter_check(mem<s32>(v21)));
          if ( (&G<s32>(0x804A37F0))[0] + G<s32>(0x804A37F4) + G<s32>(0x804A37F8) + G<s32>(0x804A37FC) + G<s32>(0x804A3800) + G<s32>(0x804A3804) + G<s32>(0x804A3808) == 100 )
            check_target_data(12);
        }
        if ( mem<u16>(G<s32>(0x805ABDF8) + 43896 * at<u32>(v16, 56) + 2) == 3 )
        {
          v22 = at<u32>(v16, 48);
          if ( v22 > 0 )
            mem<u32>(G<s32>(0x805ABDF8) + 1921712) += v22;
        }
      }
      if ( !mem<u32>(v16) )
      {
        mem<u16>(a3 + 238) |= 0x10u;
        at<u32>(v12, 72) = 1;
        mem<u16>(&a1[v13]) = 0;
        goto LABEL_71;
      }
      if ( mem<u32>(v16) != 1 && !at<u16>(v16, 18) )
        goto LABEL_71;
      if ( !at<u16>(v16, 22) )
      {
        v23 = at<u32>(v16, 48);
        if ( v23 > 0 )
          mem<u32>(v8 + G<s32>(0x805ABDF8) + 1937776) += v23;
      }
      if ( mem<u32>(v16) == 1 && at<s32>(v16, 48) > 0 )
      {
        if ( (mem<u32>(a3 + 572) & 0x200) != 0 )
          ++mem<u16>(a3 + 43786);
        v24 = at<u16>(v16, 4) & 0xF0;
        if ( v24 == 32 )
        {
          if ( (mem<u32>(a3 + 572) & 0x80) != 0 )
            ++mem<u16>(a3 + 43782);
        }
        else if ( v24 == 16 && (mem<u32>(a3 + 572) & 0x100) != 0 )
        {
          ++mem<u16>(a3 + 43784);
        }
      }
      b_post_entry(0, a2);
      v25 = (mem<u32>(a3 + 552) & 0x20) == 0;
      if ( (mem<u32>(a3 + 552) & 0x40) != 0 && mem<u32>(a3 + 43704) )
        v25 = 0;
      if ( !v25 )
        goto LABEL_71;
      mem<u16>(a3 + 238) &= ~0x10u;
      at<u32>(v12, 72) = 0;
      mem<u16>(&a1[v13]) = 0;
      mem<u16>(a3 + 152) = 0;
      if ( at<u16>(v16, 40) )
      {
        at<u32>(v12, 116) = 60;
        mem<u16>(a3 + 238) |= 0x20u;
        goto LABEL_71;
      }
      if ( at<s32>(v16, 48) <= 0 )
        goto LABEL_71;
      v26 = at<s16>(v16, 46);
      if ( !(u16)v26 )
      {
        if ( at<u16>(v16, 34) || at<u16>(v16, 38) )
          v26 = 2;
        else
          v26 = 1;
      }
      if ( (mem<u32>(a3 + 552) & 0x40) != 0 )
        v26 = 2;
      if ( v26 == 2 )
      {
        mem<u16>(a3 + 232) = P(mem<u16>(a3 + 248));
        v3 = mem<s16>(a3 + 250);
        v28 = mem<s16>((u32)((gc<u8>(0x8031D2F0))) + 2 * (52 * mem<s16>(a3 + 2) + 32));
        if ( (v28 & 0x8000u) == 0 )
          b_stream_start(v28);
        goto LABEL_68;
      }
      if ( v26 >= 2 )
      {
        if ( v26 >= 4 )
          goto LABEL_68;
        mem<u16>(a3 + 232) = P(mem<u16>(a3 + 244));
        v3 = mem<s16>(a3 + 246);
        v27 = mem<s16>((u32)((gc<u8>(0x8031D2F0))) + 2 * (52 * mem<s16>(a3 + 2) + 31));
        if ( (v27 & 0x8000u) != 0 )
          goto LABEL_68;
      }
      else
      {
        if ( v26 < 1 )
          goto LABEL_68;
        mem<u16>(a3 + 232) = P(mem<u16>(a3 + 240));
        v3 = mem<s16>(a3 + 242);
        v27 = mem<s16>((u32)((gc<u8>(0x8031D2F0))) + 2 * (52 * mem<s16>(a3 + 2) + 30));
        if ( (v27 & 0x8000u) != 0 )
          goto LABEL_68;
      }
      Se_On(0, v27, 0);
LABEL_68:
      if ( at<u16>(v16, 38) )
        Se_On(0, 25, 0);
      B_EM_SET_ANIM(P(a3), mem<s16>(a3 + 232), v3, 0);
      goto LABEL_71;
    }
LABEL_72:
    ++v11;
    v10 += 80;
  }
  while ( v11 < 266 );
  if ( mem<u16>(a3 + 6) == 2 )
  {
    result = (s32)&a1[v8];
    mem<u32>(result + 16) = 2;
    mem<u32>(result + 44) = 0;
    mem<u32>(result + 72) = 0;
    mem<u32>(result + 116) = 0;
    mem<u16>(a3 + 152) = 0;
    mem<f32>(a3 + 80) = mem<f32>(a3 + 68);
  }
  else
  {
    v29 = P(&a1[v8]);
    v30 = mem<u32>(&a1[v8 + 72]);
    if ( v30 )
    {
      if ( v30 > 5 )
      {
        if ( v30 > 10 && v30 <= 25 )
          mem<u16>(&a1[v9 + 100]) += 364;
      }
      else
      {
        mem<u16>(&a1[v9 + 100]) -= 1092;
      }
      if ( (s32)++at<u32>(v29, 72) > 30 )
      {
        mem<u16>(a3 + 238) &= ~0x10u;
        at<u32>(v29, 72) = 0;
        mem<u16>(&a1[v9 + 100]) = 0;
      }
      mem<u16>(a3 + 152) = P(mem<u16>(&a1[v9 + 100]));
    }
    v31 = P(&a1[v8]);
    v32 = mem<u32>(&a1[v8 + 116]);
    if ( v32 )
    {
      at<u32>(v31, 116) = P(v32 - 1);
      if ( !at<u32>(v31, 116) )
        mem<u16>(a3 + 238) &= ~0x20u;
    }
    if ( !at<u32>(v29, 72) && !at<u32>(v31, 116) )
    {
      v33 = P(a3);
      v34 = 0;
      v35 = 38;
      do
      {
        if ( at<u32>(v33, 592) )
          break;
        ++v34;
        if ( at<u32>(v33, 672) )
          break;
        ++v34;
        if ( at<u32>(v33, 752) )
          break;
        ++v34;
        if ( at<u32>(v33, 832) )
          break;
        ++v34;
        if ( at<u32>(v33, 912) )
          break;
        ++v34;
        if ( at<u32>(v33, 992) )
          break;
        ++v34;
        if ( at<u32>(v33, 1072) )
          break;
        v33 += 560;
        ++v34;
        --v35;
      }
      while ( v35 );
      if ( v34 == 266 )
      {
        v36 = mem<u32>(a3 + 552);
        if ( (v36 & 4) != 0 )
        {
          --mem<u32>(G<s32>(0x805ABDF8) + 1921636);
          mem<u32>(&a1[v8 + 16]) = 0;
        }
        else if ( (v36 & 0x40) != 0 )
        {
          if ( (mem<u16>(a3 + 232) & 0xFF00) == (mem<u16>(a3 + 234) & 0xFF00) )
          {
            --mem<u32>(G<s32>(0x805ABDF8) + 1921636);
            mem<u32>(&a1[v8 + 16]) = 0;
          }
        }
        else if ( mem<s16>(a3 + 232) == mem<s16>(a3 + 234) )
        {
          --mem<u32>(G<s32>(0x805ABDF8) + 1921636);
          mem<u32>(&a1[v8 + 16]) = 0;
        }
      }
    }
    if ( mem<s16>(a3 + 43782) > 255 )
      mem<u16>(a3 + 43782) = 255;
    if ( mem<s16>(a3 + 43784) > 255 )
      mem<u16>(a3 + 43784) = 255;
    result = (s32)(a3 + 0x10000);
    if ( mem<s16>(a3 + 43786) > 255 )
      mem<u16>(a3 + 43786) = 255;
  }
  return result;
}

// 80111AA4 judgment_pl_exec__FP13JUDGMENT_WORKiP11BTL_FIGHTER
s32 judgment_pl_exec(u8* a1, s32 a2, u8* a3) {
    s16 v3 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    u8* v10 = nullptr;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    u32* v14 = nullptr;
    s32 v15 = 0;
    u8* v16 = nullptr;
    s32 result = 0;
    s32 v18 = 0;
    u8* v19 = nullptr;
    s32 v20 = 0;
    s32 v21 = 0;
    s32 v22 = 0;

  if ( mem<u16>(a3 + 238) || !mem<u16>(mem<u32>(a3 + 252) + 18) )
    goto LABEL_19;
  v7 = mem<s16>(a3 + 232);
  if ( v7 == 12 )
  {
    if ( !mem<u32>(a3 + 580) )
      goto LABEL_18;
  }
  else if ( v7 == 13 )
  {
    mem<u16>(a3 + 232) = 12;
    mem<u16>(mem<u32>(a3 + 252) + 8) = P(mem<u16>(a3 + 232));
    mem<u16>(mem<u32>(a3 + 252) + 12) = 0;
    mem<u16>(mem<u32>(a3 + 252) + 14) = 1;
    set_chr_anim(P(mem<u32>(a3 + 252)));
  }
  else
  {
    if ( v7 != mem<s16>(a3 + 240) && v7 != mem<s16>(a3 + 248) && v7 != mem<s16>(a3 + 244) )
    {
      if ( mem<u16>(a3 + 232) > 1u && v7 != 7 || mem<s16>(a3 + 232) == b_get_pl_fwmt(P(a3)) )
      {
        goto LABEL_19;
      }
      goto LABEL_18;
    }
    if ( !mem<u32>(a3 + 580) || mem<u32>(a3 + 584) == 2 )
    {
LABEL_18:
      mem<u16>(a3 + 232) = P(b_get_pl_fwmt(P(a3)));
      mem<u16>(mem<u32>(a3 + 252) + 8) = P(mem<u16>(a3 + 232));
      mem<u16>(mem<u32>(a3 + 252) + 12) = -11;
      mem<u16>(mem<u32>(a3 + 252) + 14) = 1;
      set_chr_anim(P(mem<u32>(a3 + 252)));
      goto LABEL_19;
    }
    mem<u16>(a3 + 232) = 12;
    mem<u16>(mem<u32>(a3 + 252) + 8) = P(mem<u16>(a3 + 232));
    mem<u16>(mem<u32>(a3 + 252) + 12) = -11;
    mem<u16>(mem<u32>(a3 + 252) + 14) = 1;
    set_chr_anim(P(mem<u32>(a3 + 252)));
  }
LABEL_19:
  v8 = 4 * a2;
  v9 = 2 * a2;
  v10 = P(a3);
  v11 = 0;
  v12 = 4 * a2 + 72;
  v13 = 2 * a2 + 100;
  do
  {
    v14 = P(mem<u32>(reinterpret_cast<u8*>(v10) + 592));
    if ( v14 && mem<u32>(v14) == at<u32>(v10, 596) )
    {
      v15 = mem<u32>(a3 + 21872);
      if ( v15 < 266 )
      {
        v16 = P(&a3[64 * v15 + 21876]);
        btl_calc(P(v10 + 592), P(v16));
        ++mem<u32>(a3 + 21872);
        if ( !mem<u32>(a3 + 336) )
        {
          result = (s32)&a1[v8];
          ++mem<u32>(G<s32>(0x805ABDF8) + 1940952);
          mem<u32>(result + 16) = 2;
          mem<u32>(result + 44) = 0;
          mem<u32>(result + 72) = 0;
          mem<u16>(a3 + 152) = 0;
          mem<f32>(a3 + 80) = mem<f32>(a3 + 68);
          return result;
        }
        if ( mem<u32>(v16) )
        {
          if ( mem<u32>(v16) == 1 || at<u16>(v16, 18) || at<u16>(v16, 20) )
          {
            b_post_entry(0, a2);
            if ( at<s32>(v16, 48) > 1 && at<s32>(v16, 56) >= 3 )
            {
              mem<u32>(a3 + 42824) += mem<s16>(a3 + 42934);
              if ( mem<s32>(a3 + 42824) > 100 )
                mem<u32>(a3 + 42824) = 100;
            }
            if ( (mem<u32>(a3 + 552) & 0x60) == 0 )
            {
              mem<u16>(a3 + 238) &= ~0x10u;
              mem<u32>(&a1[v12]) = 0;
              mem<u16>(&a1[v13]) = 0;
              mem<u16>(a3 + 152) = 0;
              if ( at<u16>(v16, 40) )
              {
                if ( mem<u32>(a3 + 580) == 1 )
                {
                  if ( mem<u32>(a3 + 584) != 2 )
                    mem<u16>(a3 + 232) = 13;
                }
                else if ( mem<u32>(a3 + 584) != 2 )
                {
                  mem<u16>(a3 + 232) = 12;
                }
                if ( mem<u32>(a3 + 584) != 2 )
                {
                  mem<u16>(mem<u32>(a3 + 252) + 8) = P(mem<u16>(a3 + 232));
                  mem<u16>(mem<u32>(a3 + 252) + 12) = 0;
                  mem<u16>(mem<u32>(a3 + 252) + 14) = 0;
                  set_chr_anim(P(mem<u32>(a3 + 252)));
                }
                Se_On(0, 26, 0);
              }
              else if ( at<s32>(v16, 48) > 0 || at<u16>(v16, 20) )
              {
                v18 = at<s16>(v16, 46);
                if ( !(u16)v18 )
                {
                  if ( at<u16>(v16, 34) || at<u16>(v16, 38) )
                    v18 = 2;
                  else
                    v18 = 1;
                }
                if ( mem<u32>(a3 + 584) == 2 )
                  v18 = 1;
                if ( v18 == 2 )
                {
                  vibration_entry(3);
                  mem<u16>(a3 + 232) = P(mem<u16>(a3 + 248));
                  v3 = mem<u16>(a3 + 250);
                  b_stream_start(mem<s16>(gc<u8>(0x80327A18) + 2 * (mem<s16>(a3 + 2))));
                }
                else if ( v18 >= 2 )
                {
                  if ( v18 < 4 )
                  {
                    mem<u16>(a3 + 232) = P(mem<u16>(a3 + 244));
                    v3 = mem<u16>(a3 + 246);
                    Se_On(0, mem<s16>(gc<u8>(0x80327A08) + 2 * (mem<s16>(a3 + 2))), 0);
                  }
                }
                else if ( v18 >= 1 )
                {
                  mem<u16>(a3 + 232) = P(mem<u16>(a3 + 240));
                  v3 = mem<u16>(a3 + 242);
                  Se_On(0, mem<s16>(gc<u8>(0x803279F8) + 2 * (mem<s16>(a3 + 2))), 0);
                }
                if ( at<u16>(v16, 38) )
                  Se_On(0, 27, 0);
                else
                  Se_On(0, 26, 0);
                mem<u16>(mem<u32>(a3 + 252) + 8) = P(mem<u16>(a3 + 232));
                mem<u16>(mem<u32>(a3 + 252) + 12) = P(v3);
                mem<u16>(mem<u32>(a3 + 252) + 14) = 0;
                set_chr_anim(P(mem<u32>(a3 + 252)));
              }
            }
          }
        }
        else if ( mem<u32>(a3 + 584) != 2 )
        {
          mem<u16>(a3 + 238) |= 0x10u;
          mem<u32>(&a1[v12]) = 1;
          mem<u16>(&a1[v13]) = 0;
        }
      }
      at<u32>(v10, 592) = 0;
    }
    ++v11;
    v10 += 80;
  }
  while ( v11 < 266 );
  v19 = P(&a1[v8]);
  v20 = mem<u32>(&a1[v8 + 72]);
  if ( v20 )
  {
    if ( v20 > 5 )
    {
      if ( v20 > 10 && v20 <= 25 )
        mem<u16>(&a1[v9 + 100]) += 364;
    }
    else
    {
      mem<u16>(&a1[v9 + 100]) -= 1092;
    }
    if ( (s32)++at<u32>(v19, 72) > 30 )
    {
      mem<u16>(a3 + 238) &= ~0x10u;
      at<u32>(v19, 72) = 0;
      mem<u16>(&a1[v9 + 100]) = 0;
    }
    mem<u16>(a3 + 152) = P(mem<u16>(&a1[v9 + 100]));
    return (s32)&a1[v9];
  }
  else
  {
    result = (s32)a3;
    v21 = 0;
    v22 = 38;
    do
    {
      if ( mem<u32>(result + 592) )
        break;
      ++v21;
      if ( mem<u32>(result + 672) )
        break;
      ++v21;
      if ( mem<u32>(result + 752) )
        break;
      ++v21;
      if ( mem<u32>(result + 832) )
        break;
      ++v21;
      if ( mem<u32>(result + 912) )
        break;
      ++v21;
      if ( mem<u32>(result + 992) )
        break;
      ++v21;
      if ( mem<u32>(result + 1072) )
        break;
      result += 560;
      ++v21;
      --v22;
    }
    while ( v22 );
    if ( v21 == 266 )
    {
      if ( (mem<u32>(a3 + 552) & 4) != 0 )
      {
        --mem<u32>(G<s32>(0x805ABDF8) + 1921636);
        mem<u32>(&a1[v8 + 16]) = 0;
        return (s32)&a1[v8];
      }
      else if ( mem<u32>(a3 + 580) == 1 && mem<u16>(a3 + 232) == 12 || (result = b_get_pl_fwmt(P(a3)), mem<s16>(a3 + 232) == result) )
      {
        --mem<u32>(G<s32>(0x805ABDF8) + 1921636);
        mem<u32>(&a1[v8 + 16]) = 0;
        return (s32)&a1[v8];
      }
    }
  }
  return result;
}

// 801121AC judgment_die__FP13JUDGMENT_WORKiP11BTL_FIGHTER
s32 judgment_die(u8* a1, s32 a2, u8* a3) {
    u8* v4 = nullptr;
    s32 v5 = 0;
    u8* v6 = nullptr;
    s32 v7 = 0;
    s32 v8 = 0;
    u8* v9 = nullptr;
    s32 v10 = 0;
    s32 v11 = 0;

  v4 = P(&a1[4 * a2]);
  v5 = at<u32>(v4, 44);
  if ( v5 == 1 )
  {
    a1 = P(mem<u32>(a3 + 252));
    if ( mem<u16>(a1 + 18) )
    {
      mem<u16>(a3) |= 0x10u;
      mem<u16>(a3 + 232) = 6;
      mem<u16>(mem<u32>(a3 + 252) + 8) = P(mem<u16>(a3 + 232));
      mem<u16>(mem<u32>(a3 + 252) + 12) = -11;
      mem<u16>(mem<u32>(a3 + 252) + 14) = 1;
      set_chr_anim(P(mem<u32>(a3 + 252)));
      --mem<u32>(G<s32>(0x805ABDF8) + 1921636);
      at<u32>(v4, 16) = 3;
    }
  }
  else if ( !v5 )
  {
    v6 = P(a3);
    v7 = 0;
    v8 = 11;
    do
    {
      at<u32>(v6, 592) = 0;
      v7 += 24;
      at<u32>(v6, 672) = 0;
      at<u32>(v6, 752) = 0;
      at<u32>(v6, 832) = 0;
      at<u32>(v6, 912) = 0;
      at<u32>(v6, 992) = 0;
      at<u32>(v6, 1072) = 0;
      at<u32>(v6, 1152) = 0;
      at<u32>(v6, 1232) = 0;
      at<u32>(v6, 1312) = 0;
      at<u32>(v6, 1392) = 0;
      at<u32>(v6, 1472) = 0;
      at<u32>(v6, 1552) = 0;
      at<u32>(v6, 1632) = 0;
      at<u32>(v6, 1712) = 0;
      at<u32>(v6, 1792) = 0;
      at<u32>(v6, 1872) = 0;
      at<u32>(v6, 1952) = 0;
      at<u32>(v6, 2032) = 0;
      at<u32>(v6, 2112) = 0;
      at<u32>(v6, 2192) = 0;
      at<u32>(v6, 2272) = 0;
      at<u32>(v6, 2352) = 0;
      at<u32>(v6, 2432) = 0;
      v6 += 1920;
      --v8;
    }
    while ( v8 );
    v9 = P(&a3[80 * v7]);
    v10 = 266 - v7;
    if ( v7 < 266 )
    {
      do
      {
        at<u32>(v9, 592) = 0;
        v9 += 80;
        --v10;
      }
      while ( v10 );
    }
    mem<u16>(a3 + 238) = 0;
    mem<u16>(a3 + 232) = 4;
    mem<u16>(mem<u32>(a3 + 252) + 8) = P(mem<u16>(a3 + 232));
    mem<u16>(mem<u32>(a3 + 252) + 12) = -3;
    mem<u16>(mem<u32>(a3 + 252) + 14) = 0;
    set_chr_anim(P(mem<u32>(a3 + 252)));
    b_stream_start(mem<s16>(gc<u8>(0x803279E8) + 2 * (mem<s16>(a3 + 2))));
    if ( mem<u16>(a3 + 2) == 5 )
      mem<u32>(G<s32>(0x805ABDF8) + 616960) = 0;
    b_otori_reset(P(a3));
    v11 = mem<s16>(a3 + 12);
    if ( v11 == mem<u32>(G<s32>(0x805ABDF8) + 614980) || v11 == mem<u32>(G<s32>(0x805ABDF8) + 614988) )
      b_operation_reset();
    mem<u32>(a3 + 552) = 0;
    b_format(P(a3));
    a1 = P(mem<u32>(reinterpret_cast<u8*>(v4) + 44));
    at<u32>(v4, 44) = P(a1 + 1);
  }
  return (s32)a1;
}

// 801123E4 b_get_judgment_cnt2__Fi
s32 b_get_judgment_cnt2(s32 a1) {
    s32 result = 0;
    s32 v2 = 0;
    u32* v3 = nullptr;
    s32 v4 = 0;

  v2 = 0;
  v3 = P((u32*)(G<s32>(0x805ABDF8) + 43896 * a1));
  result = 0;
  v4 = 38;
  do
  {
    if ( mem<u32>(v3 + (148)) )
      ++result;
    if ( mem<u32>(v3 + (168)) )
      ++result;
    if ( mem<u32>(v3 + (188)) )
      ++result;
    if ( mem<u32>(v3 + (208)) )
      ++result;
    if ( mem<u32>(v3 + (228)) )
      ++result;
    if ( mem<u32>(v3 + (248)) )
      ++result;
    if ( mem<u32>(v3 + (268)) )
      ++result;
    v3 += 140;
    v2 += 6;
    --v4;
  }
  while ( v4 );
  return result;
}

// 80112488 b_get_judgment_cnt__Fv
s32 b_get_judgment_cnt() {
    s32 v0 = 0;
    s32 v1 = 0;
    s32 v2 = 0;
    s32 v3 = 0;
    u32* v4 = nullptr;
    s32 v5 = 0;

  v0 = 0;
  v1 = 0;
  v2 = 0;
  do
  {
    if ( b_life_check(v1) )
    {
      v3 = 0;
      v4 = P((u32*)(G<s32>(0x805ABDF8) + v0));
      v5 = 38;
      do
      {
        if ( mem<u32>(v4 + (148)) )
          ++v2;
        if ( mem<u32>(v4 + (168)) )
          ++v2;
        if ( mem<u32>(v4 + (188)) )
          ++v2;
        if ( mem<u32>(v4 + (208)) )
          ++v2;
        if ( mem<u32>(v4 + (228)) )
          ++v2;
        if ( mem<u32>(v4 + (248)) )
          ++v2;
        if ( mem<u32>(v4 + (268)) )
          ++v2;
        v4 += 140;
        v3 += 6;
        --v5;
      }
      while ( v5 );
    }
    ++v1;
    v0 += 43896;
  }
  while ( v1 < 7 );
  return v2;
}

// 80112580 judgment_pl__FP13JUDGMENT_WORKiP11BTL_FIGHTER
s32 judgment_pl(u8* a1, s32 a2, u8* a3) {
    u8* v3 = nullptr;
    s32 v4 = 0;
    u8* v6 = nullptr;
    s32 v8 = 0;
    u8* v9 = nullptr;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;

  v3 = P(a1);
  v4 = 4 * a2;
  v6 = P(&a1[4 * a2]);
  if ( !at<u32>(v6, 16) && mem<u16>(a3) && (mem<u16>(a3) & 0x10) == 0 )
  {
    a1 = P(a3);
    v8 = 266;
    while ( !mem<u32>(a1 + 592) )
    {
      a1 += 80;
      if ( !--v8 )
        goto LABEL_8;
    }
    at<u32>(v6, 16) = 1;
    a1 = P(mem<u32>(G<s32>(0x805ABDF8) + 1921636));
    mem<u32>(G<s32>(0x805ABDF8) + 1921636) = P(a1 + 1);
  }
LABEL_8:
  if ( at<u32>(v6, 16) == 1 )
    a1 = P((u8*)judgment_pl_exec(P(v3), a2, P(a3)));
  if ( at<u32>(v6, 16) == 2 )
    a1 = P((u8*)judgment_die(P(v3), a2, P(a3)));
  if ( at<u32>(v6, 16) == 3 && mem<u16>(a3) )
  {
    v9 = P(a3);
    v10 = v4 + 16;
    v11 = 0;
    while ( 1 )
    {
      a1 = P(mem<u32>(reinterpret_cast<u8*>(v9) + 592));
      if ( a1 )
      {
        a1 = P(mem<u32>(a1));
        if ( a1 == mem<u32>(reinterpret_cast<u8*>(v9) + 596) )
          break;
      }
LABEL_31:
      ++v11;
      v9 += 80;
      if ( v11 >= 266 )
        goto LABEL_32;
    }
    v12 = at<s16>(v9, 646);
    if ( v12 == 4 )
    {
      v13 = at<s16>(v9, 648);
      if ( v13 == 8 || v13 == 9 )
      {
        v14 = 1;
LABEL_28:
        if ( v14 )
        {
          gc_memset(P((s32)(a3 + 21876)), 0, 17024);
          mem<u32>(a3 + 336) = -1;
          btl_calc(P(v9 + 592), P(a3 + 21876));
          ++mem<u32>(G<s32>(0x805ABDF8) + 1921636);
          mem<u32>(&v3[v10]) = 4;
          b_stream_start(mem<s16>(gc<u8>(0x803279D8) + 2 * (mem<s16>(a3 + 2))));
          mem<u16>(a3 + 232) = 5;
          mem<u16>(mem<u32>(a3 + 252) + 8) = P(mem<u16>(a3 + 232));
          mem<u16>(mem<u32>(a3 + 252) + 12) = -11;
          mem<u16>(mem<u32>(a3 + 252) + 14) = 0;
          set_chr_anim(P(mem<u32>(a3 + 252)));
        }
        at<u32>(v9, 592) = 0;
        goto LABEL_31;
      }
    }
    else if ( v12 == 5 )
    {
      if ( at<u16>(v9, 648) == 8 )
      {
        v14 = 1;
        goto LABEL_28;
      }
    }
    else if ( v12 == 3 && at<u16>(v9, 648) == 61 )
    {
      v14 = 1;
      goto LABEL_28;
    }
    v14 = 0;
    goto LABEL_28;
  }
LABEL_32:
  if ( at<u32>(v6, 16) == 4 )
  {
    a1 = P(mem<u32>(a3 + 252));
    if ( mem<u16>(a1 + 18) )
    {
      mem<u16>(a3) &= ~0x10u;
      mem<u16>(a3 + 232) = P(b_get_pl_fwmt(P(a3)));
      mem<u16>(mem<u32>(a3 + 252) + 8) = P(mem<u16>(a3 + 232));
      mem<u16>(mem<u32>(a3 + 252) + 12) = -11;
      mem<u16>(mem<u32>(a3 + 252) + 14) = 1;
      set_chr_anim(P(mem<u32>(a3 + 252)));
      a1 = P((u8*)(mem<u32>(G<s32>(0x805ABDF8) + 1921636) - 1));
      mem<u32>(G<s32>(0x805ABDF8) + 1921636) = P(a1);
      at<u32>(v6, 16) = 0;
    }
  }
  return (s32)a1;
}

// 8011281C judgment_main_task__FP7task_st
void judgment_main_task(task_st* t) {
    u8* v1 = nullptr;
    s32 v2 = 0;
    s32 v3 = 0;
    u8* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    u32 a1 = reinterpret_cast<u32>(t);

  v1 = P(a1 + 24);
  v2 = 0;
  v3 = 0;
  v4 = P(a1 + 24);
  do
  {
    v5 = G<s32>(0x805ABDF8) + v3;
    if ( (mem<u16>(G<s32>(0x805ABDF8) + v3) & 1) != 0 )
    {
      unit_matrix(P((u8*)(v5 + 156)));
      scale_matrix( (f32)(mem<f32>(v5 + 216) * (f32)(mem<f32>(v5 + 208) * mem<f32>(v5 + 212))), (f32)(mem<f32>(v5 + 220) * (f32)(mem<f32>(v5 + 208) * mem<f32>(v5 + 212))), (f32)(mem<f32>(v5 + 224) * (f32)(mem<f32>(v5 + 208) * mem<f32>(v5 + 212))), P((u8*)(v5 + 156)));
      rot_y_matrix(0x8000, P((u8*)(v5 + 156)));
      rot_x_matrix(mem<u16>(v5 + 148), P((u8*)(v5 + 156)));
      rot_y_matrix(mem<u16>(v5 + 150) + mem<u16>(v5 + 152), P((u8*)(v5 + 156)));
      trans_matrix( (f32)(mem<f32>(v5 + 72) + mem<f32>(v5 + 120)), (f32)(mem<f32>(v5 + 76) + mem<f32>(v5 + 124)), (f32)(mem<f32>(v5 + 80) + mem<f32>(v5 + 128)), P((u8*)(v5 + 156)));
    }
    if ( v2 >= 3 )
    {
      if ( !at<u32>(v4, 16) && mem<u16>(v5) && (mem<u16>(v5) & 0x10) == 0 )
      {
        a1 = P((u32)v5);
        v6 = 266;
        while ( !mem<u32>(a1 + 592) )
        {
          a1 += 80;
          if ( !--v6 )
            goto LABEL_13;
        }
        at<u32>(v4, 16) = 1;
        a1 = P(mem<u32>(G<s32>(0x805ABDF8) + 1921636));
        mem<u32>(G<s32>(0x805ABDF8) + 1921636) = P(a1 + 1);
      }
LABEL_13:
      if ( at<u32>(v4, 16) == 1 )
        a1 = P((u32)judgment_em_exec(P(v1), v2, P((u8*)v5)));
      if ( at<u32>(v4, 16) == 2 && (!mem<u16>(v5) || (mem<u16>(v5) & 0x10) != 0) )
      {
        v7 = mem<s16>(v5 + 12);
        if ( v7 == mem<u32>(G<s32>(0x805ABDF8) + 614980) || v7 == mem<u32>(G<s32>(0x805ABDF8) + 614988) )
          b_operation_reset();
        at<u32>(v4, 16) = 0;
        a1 = P(mem<u32>(G<s32>(0x805ABDF8) + 1921636));
        mem<u32>(G<s32>(0x805ABDF8) + 1921636) = P(a1 - 1);
      }
    }
    else
    {
      a1 = P((u32)judgment_pl(P(v1), v2, P((u8*)v5)));
    }
    if ( mem<u16>(v5) )
    {
      v8 = 0;
      v9 = v5;
      do
      {
        a1 = P(mem<u32>(v9 + 38900));
        if ( a1 )
        {
          a1 = P(mem<u32>(a1));
          if ( a1 == mem<u32>(v9 + 38904) )
          {
            mem<u32>(v9 + 38900) = 0;
            a1 = P((u32)make_efc( (s16)mem<u32>(v9 + 38908), P(v5 + 156), 0, P(v5 + 42600), 0, mem<f32>(v5 + 72), mem<f32>(v5 + 76), mem<f32>(v5 + 80), 1.0f));
          }
        }
        ++v8;
        v9 += 12;
      }
      while ( v8 < 266 );
    }
    if ( mem<u16>(v5) )
    {
      v10 = 0;
      v11 = v5;
      do
      {
        a1 = P(mem<u32>(v11 + 42092));
        if ( a1 )
        {
          a1 = P(mem<u32>(a1));
          if ( a1 == mem<u32>(v11 + 42096) )
          {
            mem<u32>(v11 + 42092) = 0;
            a1 = P((u32)b_stream_start(P(mem<u32>(v11 + 42100))));
          }
        }
        ++v10;
        v11 += 12;
      }
      while ( v10 < 10 );
    }
    if ( mem<u16>(v5) )
    {
      v12 = 0;
      v13 = v5;
      do
      {
        a1 = P(mem<u32>(v13 + 42212));
        if ( a1 )
        {
          a1 = P(mem<u32>(a1));
          if ( a1 == mem<u32>(v13 + 42216) )
          {
            mem<u32>(v13 + 42212) = 0;
            Se_On(0, (s16)mem<u32>(v13 + 42220), 0);
          }
        }
        ++v12;
        v13 += 12;
      }
      while ( v12 < 32 );
    }
    ++v2;
    v4 += 4;
    v3 += 43896;
  }
  while ( v2 < 7 );
  return;
}
