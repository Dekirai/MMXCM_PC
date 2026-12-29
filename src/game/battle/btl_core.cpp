// btl_core.o: draft translation, see work/tools/dec2cpp.py.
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

// 800FA7E0 b_fm_fukkatu__FP12_BATTLE_WORK
s32 b_fm_fukkatu(u8* a1) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 result = 0;
    u32* v5 = nullptr;
    s32 v6 = 0;
    f64 v7 = 0;
    s32 v8 = 0;

  if ( mem<u16>(G<s32>(0x805ABDF8) + 1966080 + 2 * mem<s16>(G<s32>(0x805ABDF8) + 1940874) - 25214) )
    v2 = mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 17) + 2;
  else
    v2 = mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 17) + 4;
  v3 = G<s32>(0x805ABDF8) + 43896 * v2;
  result = 43896 * (mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 17) + 3);
  v5 = P((u32*)(G<s32>(0x805ABDF8) + result));
  if ( a1[1] == 1 )
  {
    ++at<u32>(a1, 8);
    result = G<s32>(0x805ABDF8) + 1900544;
    if ( mem<u32>(G<s32>(0x805ABDF8) + 1921636) )
    {
      v8 = 0;
    }
    else
    {
      result = b_mess_busy_check();
      if ( result )
      {
        v8 = 0;
      }
      else
      {
        result = b_damage_mess_busy_check();
        v8 = result == 0;
      }
    }
    if ( v8 && at<s32>(a1, 8) > 220 )
    {
      if ( ++mem<u16>(G<s32>(0x805ABDF8) + 1940874) >= mem<u16>(G<s32>(0x805ABDF8) + 1940872) )
      {
        result = *a1;
        *a1 = result + 1;
      }
      else
      {
        --a1[1];
      }
    }
  }
  else if ( !a1[1] )
  {
    result = G<s32>(0x805ABDF8) + 1900544;
    if ( mem<u32>(G<s32>(0x805ABDF8) + 1921636) )
    {
      v6 = 0;
    }
    else
    {
      result = b_mess_busy_check();
      if ( result )
      {
        v6 = 0;
      }
      else
      {
        result = b_damage_mess_busy_check();
        v6 = result == 0;
      }
    }
    if ( v6 )
    {
      set_string_dic(0, 1, mem<s16>(v3 + 2));
      b_mess_entry(mem<s16>(v3 + 12), 0, 134, 1);
      v7 = 1.0f;
      mem<u32>(v3 + 336) = P(mem<u32>(v3 + 344));
      mem<u16>(v3) &= ~0x10u;
      mem<u16>(v3 + 4) = 1;
      make_efc(17, P(v3 + 156), 0, P(v3 + 42600), 0, mem<f32>(v3 + 72), mem<f32>(v3 + 76), mem<f32>(v3 + 80), v7);
      at<u32>(a1, 8) = 0;
      if ( mem<u16>(v3 + 2) == 29 )
      {
        mem<u32>(v5 + (138)) |= 0x80u;
      }
      else
      {
        mem<u32>(v5 + (99)) = 100;
        mem<u32>(v5 + (100)) = 100;
        mem<u32>(v5 + (101)) = 100;
        mem<u32>(v5 + (102)) = 100;
      }
      ++mem<u32>(G<s32>(0x805ABDF8) + 614696);
      b_stream_start(649);
      ++a1[1];
    }
  }
  return result;
}

// 800FAA94 b_get_le_min_player_pos__Fv
s32 b_get_le_min_player_pos() {
    alignas(8) u8 frame_[64] = {};  // original stack layout
    u32 (&v11)[3] = *reinterpret_cast<u32 (*)[3]>(frame_ + 8);
    u8 (&v12)[4] = *reinterpret_cast<u8 (*)[4]>(frame_ + 20);
    char& v13 = *reinterpret_cast<char*>(frame_ + 24);
    s32 v0 = 0;
    u32* v1 = nullptr;
    s32 v2 = 0;
    s32 v3 = 0;
    s32 i = 0;
    s32 v5 = 0;
    char* v6 = nullptr;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;

  v0 = 0;
  v1 = P(v12);
  v2 = 0;
  v3 = 0;
  for ( i = 0; i < 3; ++i )
  {
    if ( b_life_check(i) )
    {
      v5 = G<s32>(0x805ABDF8);
      v11[v0] = i;
      ++v3;
      ++v0;
      mem<u32>(v1++) = P(mem<u32>(v5 + v2 + 336));
    }
    v2 += 43896;
  }
  v6 = P(&v13);
  v7 = 0;
  v8 = 1;
  v9 = v3 - 1;
  if ( v3 > 1 )
  {
    do
    {
      if ( mem<u32>(&v12[4 * v7]) > mem<u32>(v6) )
        v7 = v8;
      v6 += 4;
      ++v8;
      --v9;
    }
    while ( v9 );
  }
  return v11[v7];
}

// 800FAB64 b_make_exp_haibun__Fv
s32 b_make_exp_haibun() {
    const OnlyFighter onlyFighter;  // port: Solo battles, the fighter alone
    char* v0 = nullptr;
    s32 v1 = 0;
    s32 v2 = 0;
    s32 v3 = 0;
    s32* v4 = nullptr;
    s32 v5 = 0;
    s32* v6 = nullptr;
    s32 v7 = 0;
    s32 i = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32* v16 = nullptr;
    s32 j = 0;
    char v18 = 0;
    s32 v19 = 0;
    s32* v20 = nullptr;
    s32 k = 0;
    s32 v22 = 0;
    s32 result = 0;
    s32 v24 = 0;
    s32 v25 = 0;
    s32 v26 = 0;
    char* v27 = nullptr;
    u32 v28 = 0;
    s32 v29 = 0;
    s32 v30 = 0;
    s32 v31 = 0;
    s32 v32 = 0;
    s32 v33 = 0;
    s32 v34 = 0;
    s32 v35 = 0;
    s32 v36 = 0;
    s32* v37 = nullptr;
    s32 v38 = 0;
    char v39 = 0;
    s32 v40 = 0;
    s32 v41 = 0;
    s32 v42 = 0;
    s32 v43 = 0;
    s32 v44 = 0;
    u32 v45[11] = {};

  v0 = P((char*)&g_frameCount + 1);
  v1 = mem<u8>(gc<u8>(0x804A3294));
  v2 = mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * mem<u8>(gc<u8>(0x804A3295) + 1 * (0)) + 786));
  v3 = mem<u8>(gc<u8>(0x804A3294)) - 1;
  if ( mem<u8>(gc<u8>(0x804A3294)) > 1 )
  {
    do
    {
      if ( v2 < mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * v0[4661] + 786)) )
        v2 = mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * v0[4661] + 786));
      ++v0;
      --v3;
    }
    while ( v3 );
  }
  v4 = P(&g_frameCount);
  v5 = G<s32>(0x805ABDF8);
  v6 = P(&g_frameCount);
  v7 = 0;
  for ( i = 0; i < v1; ++i )
  {
    v9 = v1;
    v10 = mem<s8>(reinterpret_cast<u8*>(v6) + 4661);
    if ( v1 > 3 )
      v9 = 3;
    v11 = v5;
    v12 = 0;
    v13 = v9;
    if ( v9 > 0 )
    {
      do
      {
        if ( v10 == mem<s16>(v11 + 2) && !mem<u32>(v11 + 336) )
          break;
        ++v12;
        v11 += 43896;
        --v13;
      }
      while ( v13 );
    }
    if ( v12 == v9 )
    {
      v14 = v2 - mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * v10 + 786));
      if ( v14 > 5 )
        v14 = 5;
    }
    else
    {
      v14 = 6;
    }
    v15 = mem<s32>(gc<u8>(0x8031CC64) + 4 * (v14));
    v6 = P((s32*)((char*)v6 + 1));
    v45[v10] = v15;
    v7 += v15;
  }
  v16 = P(&g_frameCount);
  for ( j = 0; j < mem<u8>(gc<u8>(0x804A3294)); ++j )
  {
    v18 = mem<u8>(reinterpret_cast<u8*>(v16) + 4661);
    v16 = P((s32*)((char*)v16 + 1));
    mem<s32>(gc<u8>(0x804A2060) + 4 * (v18 + 1529)) = P((1000 * v45[v18] / v7 + 5) / 10);
  }
  v19 = 0;
  v20 = P(&g_frameCount);
  for ( k = 0; ; ++k )
  {
    result = (u8)mem<u8>(gc<u8>(0x804A3294));
    if ( k >= mem<u8>(gc<u8>(0x804A3294)) )
      break;
    v22 = mem<s8>(reinterpret_cast<u8*>(v20) + 4661);
    if ( pl_fm_equip_check(v22, 92) && v45[v22] )
      ++v19;
    v20 = P((s32*)((char*)v20 + 1));
  }
  if ( v19 )
  {
    v24 = 0;
    v25 = 0;
    if ( mem<u8>(gc<u8>(0x804A3294)) > 0 )
    {
      v26 = mem<u8>(gc<u8>(0x804A3294)) - 8;
      if ( mem<u8>(gc<u8>(0x804A3294)) > 8 )
      {
        v27 = P((char*)&g_frameCount);
        v28 = (u32)(v26 + 7) >> 3;
        if ( v26 > 0 )
        {
          do
          {
            v25 += 8;
            v29 = mem<s32>(gc<u8>(0x804A2060) + 4 * (v27[4661] + 1529));
            v30 = mem<s32>(gc<u8>(0x804A2060) + 4 * (v27[4662] + 1529));
            v31 = mem<s32>(gc<u8>(0x804A2060) + 4 * (v27[4663] + 1529));
            v32 = mem<s32>(gc<u8>(0x804A2060) + 4 * (v27[4664] + 1529));
            v33 = mem<s32>(gc<u8>(0x804A2060) + 4 * (v27[4665] + 1529));
            v34 = mem<s32>(gc<u8>(0x804A2060) + 4 * (v27[4666] + 1529));
            v35 = mem<s32>(gc<u8>(0x804A2060) + 4 * (v27[4667] + 1529));
            v36 = mem<s32>(gc<u8>(0x804A2060) + 4 * (v27[4668] + 1529));
            v27 += 8;
            v24 += v29 + v30 + v31 + v32 + v33 + v34 + v35 + v36;
            --v28;
          }
          while ( v28 );
        }
      }
      v37 = P(&(&g_frameCount)[v25 / 4u]);
      v38 = mem<u8>(gc<u8>(0x804A3294)) - v25;
      if ( v25 < mem<u8>(gc<u8>(0x804A3294)) )
      {
        do
        {
          v39 = mem<u8>(reinterpret_cast<u8*>(v37) + 4661);
          v37 = P((s32*)((char*)v37 + 1));
          v24 += mem<s32>(gc<u8>(0x804A2060) + 4 * (v39 + 1529));
          --v38;
        }
        while ( v38 );
      }
    }
    v40 = 10 * v24 / v19;
    v41 = 0;
    result = (u32)((u64)(1717986919LL * (v40 + 5)) >> 32) >> 31;
    v42 = (v40 + 5) / 10;
    while ( v41 < mem<u8>(gc<u8>(0x804A3294)) )
    {
      v43 = mem<s8>(reinterpret_cast<u8*>(v4) + 4661);
      if ( pl_fm_equip_check(v43, 92) && (v44 = v43, v45[v43]) )
      {
        result = (s32)&(&g_frameCount)[v44];
        mem<s32>(gc<u8>(0x804A2060) + 4 * (v44 + 1529)) = P(v42);
      }
      else
      {
        result = (s32)&(&g_frameCount)[v43];
        mem<u32>(result + 6116) = 0;
      }
      v4 = P((s32*)((char*)v4 + 1));
      ++v41;
    }
  }
  return result;
}

// 800FAF70 b_fukkatu__FP12_BATTLE_WORKi
s32 b_fukkatu(u8* a1, s32 a2) {
    s32 v4 = 0;
    s32 result = 0;
    s16* v6 = nullptr;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;

  v4 = (s8)a1[1];
  result = 43896 * mem<s16>(G<s32>(0x805ABDF8) + 1966080 + 2 * mem<s16>(G<s32>(0x805ABDF8) + 1940874) - 25214);
  v6 = P((s16*)(G<s32>(0x805ABDF8) + result));
  if ( (s8)v4 == 1 )
  {
    result = G<s32>(0x805ABDF8) + 1900544;
    if ( mem<u32>(G<s32>(0x805ABDF8) + 1921636) )
    {
      v14 = 0;
    }
    else
    {
      result = b_mess_busy_check();
      if ( result )
      {
        v14 = 0;
      }
      else
      {
        result = b_damage_mess_busy_check();
        v14 = result == 0;
      }
    }
    if ( v14 )
    {
      if ( ++mem<u16>(G<s32>(0x805ABDF8) + 1940874) >= mem<u16>(G<s32>(0x805ABDF8) + 1940872) )
      {
        result = *a1;
        *a1 = result + 1;
      }
      else
      {
        --a1[1];
      }
    }
  }
  else if ( (s8)v4 < 1 && v4 >= 0 )
  {
    result = G<s32>(0x805ABDF8) + 1900544;
    if ( mem<u32>(G<s32>(0x805ABDF8) + 1921636) )
    {
      v7 = 0;
    }
    else
    {
      result = b_mess_busy_check();
      if ( result )
      {
        v7 = 0;
      }
      else
      {
        result = b_damage_mess_busy_check();
        v7 = result == 0;
      }
    }
    if ( v7 )
    {
      set_string_dic(4, 0, mem<s16>(v6 + (1)));
      if ( a2 )
      {
        b_mess_entry(mem<s16>(v6 + (6)), 0, 73, 1);
        mem<s32>(gc<u8>(0x803433EC)) = P(mem<s32>(gc<u8>(0x80325DB8)));
        v8 = 0;
        v9 = 0;
        v10 = 4;
        while ( 1 )
        {
          v11 = 53 * mem<s16>(v6 + (1));
          if ( mem<u16>((char*)&(&g_frameCount)[v11 + 834] + v9) == 75 )
            break;
          v9 += 2;
          ++v8;
          if ( !--v10 )
            goto LABEL_18;
        }
        v12 = v8;
        mem<u16>(reinterpret_cast<u8*>(&g_frameCount) + 4 * (v11 + 834) + 2 * (v8)) = -1;
        v13 = b_search_fm(75);
        if ( v13 != -1 )
          mem<s32>(gc<u8>(0x804A2060) + 4 * (v13 + 1202)) = P(set_lobyte(mem<s32>(gc<u8>(0x804A2060) + 4 * (v13 + 1202)), lobyte(mem<s32>(gc<u8>(0x804A2060) + 4 * (v13 + 1202))) - 1));
        mem<s16>(v6 + (v12 + 258)) = -1;
      }
      else
      {
        b_mess_entry(mem<s16>(v6 + (6)), 0, 72, 1);
        mem<s32>(gc<u8>(0x803433EC)) = P(mem<s32>(gc<u8>(0x80325D64)));
        mem<s16>(v6 + (21409)) = 1;
      }
LABEL_18:
      b_add_judgment_list(mem<s16>(v6 + (6)), mem<s16>(v6 + (6)), 8, 5, P((u8*)(G<s32>(0x805ABDF8) + 1940976)), 100);
      ++a1[1];
    }
  }
  return result;
}

// 800FB220 b_fm_hz_check__Fv
s32 b_fm_hz_check() {
    s32 result = 0;
    s32* v1 = nullptr;
    s32 i = 0;
    s32 v3 = 0;
    s32 pl_fm_sin__Fiiiii = 0;
    s32 h_lv__Fii = 0;
    s32 v6 = 0;
    s32 v7 = 0;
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
    s32 v18 = 0;

  gc_memset(P(G<s32>(0x805ABDF8) + 616964), 0, 14);
  gc_memset(P(G<s32>(0x805ABDF8) + 616978), 0, 14);
  result = 0x10000;
  v1 = P(&g_frameCount);
  for ( i = 0; i < mem<u8>(gc<u8>(0x804A3294)); ++i )
  {
    v3 = mem<s8>(reinterpret_cast<u8*>(v1) + 4661);
    pl_fm_sin__Fiiiii = b_get_pl_fm_sin( v3, shiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * v3 + 834))), (s16)loword(mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * v3 + 834))), shiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * v3 + 835))), (s16)loword(mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * v3 + 835))));
    h_lv__Fii = b_get_h_lv(v3, pl_fm_sin__Fiiiii);
    h_lv__Fii = cheat_fm_hazard_level(h_lv__Fii);  // port: cheats
    v6 = game_rand();
    v7 = 0;
    v8 = P((s16*)((char*)(gc<u8>(0x8031CBB0)) + 20 * h_lv__Fii));
    v9 = v6 % 101 - mem<s16>(v8);
    if ( v9 > 0 )
    {
      v7 = 1;
      v10 = v9 - mem<s16>(v8 + (1));
      if ( v10 > 0 )
      {
        v7 = 2;
        v11 = v10 - mem<s16>(gc<u8>(0x8031CBB2) + 2 * (10 * h_lv__Fii + 1));
        if ( v11 > 0 )
        {
          v7 = 3;
          v12 = v11 - mem<s16>(gc<u8>(0x8031CBB2) + 2 * (10 * h_lv__Fii + 2));
          if ( v12 > 0 )
          {
            v7 = 4;
            v13 = v12 - mem<s16>(gc<u8>(0x8031CBB2) + 2 * (10 * h_lv__Fii + 3));
            if ( v13 > 0 )
            {
              v7 = 5;
              v14 = v13 - mem<s16>(gc<u8>(0x8031CBB2) + 2 * (10 * h_lv__Fii + 4));
              if ( v14 > 0 )
              {
                v7 = 6;
                v15 = v14 - mem<s16>(gc<u8>(0x8031CBB2) + 2 * (10 * h_lv__Fii + 5));
                if ( v15 > 0 )
                {
                  v7 = 7;
                  v16 = v15 - mem<s16>(gc<u8>(0x8031CBB2) + 2 * (10 * h_lv__Fii + 6));
                  if ( v16 > 0 )
                  {
                    v7 = 8;
                    v17 = v16 - mem<s16>(gc<u8>(0x8031CBB2) + 2 * (10 * h_lv__Fii + 7));
                    if ( v17 > 0 )
                    {
                      v7 = 9;
                      if ( v17 - mem<s16>(gc<u8>(0x8031CBB2) + 2 * (10 * h_lv__Fii + 8)) > 0 )
                        v7 = 10;
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
    result = G<s32>(0x805ABDF8) + 43896 * v3 + 307272;
    switch ( v7 )
    {
      case 1:
        mem<u32>(result + 42836) -= 50 * mem<u32>(result + 42836) / 100;
        mem<u16>(G<s32>(0x805ABDF8) + 2 * v3 + 616978) = 1;
        break;
      case 2:
        mem<u32>(result + 42836) -= 75 * mem<u32>(result + 42836) / 100;
        mem<u16>(G<s32>(0x805ABDF8) + 2 * v3 + 616978) = 1;
        break;
      case 3:
        mem<u32>(result + 42836) -= 95 * mem<u32>(result + 42836) / 100;
        mem<u16>(G<s32>(0x805ABDF8) + 2 * v3 + 616978) = 1;
        break;
      case 4:
        mem<u32>(result + 42832) -= 50 * mem<u32>(result + 42832) / 100;
        mem<u32>(result + 42828) = P(mem<u32>(result + 42832));
        mem<u16>(G<s32>(0x805ABDF8) + 2 * v3 + 616978) = 2;
        break;
      case 5:
        mem<u32>(result + 42832) -= 75 * mem<u32>(result + 42832) / 100;
        mem<u32>(result + 42828) = P(mem<u32>(result + 42832));
        mem<u16>(G<s32>(0x805ABDF8) + 2 * v3 + 616978) = 2;
        break;
      case 6:
        mem<u32>(result + 42836) -= 50 * mem<u32>(result + 42836) / 100;
        mem<u32>(result + 42832) -= 50 * mem<u32>(result + 42832) / 100;
        mem<u32>(result + 42828) = P(mem<u32>(result + 42832));
        mem<u16>(G<s32>(0x805ABDF8) + 2 * v3 + 616978) = 3;
        break;
      case 7:
        mem<u32>(result + 42836) -= 75 * mem<u32>(result + 42836) / 100;
        mem<u32>(result + 42832) -= 50 * mem<u32>(result + 42832) / 100;
        mem<u32>(result + 42828) = P(mem<u32>(result + 42832));
        mem<u16>(G<s32>(0x805ABDF8) + 2 * v3 + 616978) = 3;
        break;
      case 8:
        mem<u32>(result + 42836) -= 75 * mem<u32>(result + 42836) / 100;
        mem<u32>(result + 42832) -= 75 * mem<u32>(result + 42832) / 100;
        mem<u32>(result + 42828) = P(mem<u32>(result + 42832));
        mem<u16>(G<s32>(0x805ABDF8) + 2 * v3 + 616978) = 3;
        break;
      case 9:
        mem<u32>(result + 42836) -= 95 * mem<u32>(result + 42836) / 100;
        mem<u32>(result + 42832) -= 75 * mem<u32>(result + 42832) / 100;
        mem<u32>(result + 42828) = P(mem<u32>(result + 42832));
        mem<u16>(G<s32>(0x805ABDF8) + 2 * v3 + 616978) = 3;
        break;
      default:
        break;
    }
    mem<u32>(result + 344) = P(mem<u32>(result + 42836));
    v18 = mem<u32>(result + 344);
    if ( (s32)(mem<u32>(result + 336)) > v18 )
      mem<u32>(result + 336) = P(v18);
    v1 = P((s32*)((char*)v1 + 1));
  }
  return result;
}

// 800FB764 battle_pause__FP7task_st
void battle_pause(task_st* t) {
    alignas(8) u8 frame_[64] = {};  // original stack layout
    u16 (&v15)[3] = *reinterpret_cast<u16 (*)[3]>(frame_ + 16);
    char& v16 = *reinterpret_cast<char*>(frame_ + 22);
    s32 v1 = 0;
    s32 i = 0;
    s32 v3 = 0;
    char* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    s16 v7 = 0;
    s16 v8 = 0;
    u16* v9 = nullptr;
    s16 a7 = 0;
    u64 v11 = 0;
    u64 v12 = 0;
    u64 v13 = 0;

  v1 = t->at<u32>(196);
  if ( v1 == 1 )
  {
    if ( (g_pad[0].trig & 0x1000) != 0 )
    {
      g_pauseCount = 0;
      mem<u32>(t) = reinterpret_cast<u32>(&battle_core);
    }
    else
    {
      for ( i = 0; ; ++i )
      {
        v3 = mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 16);
        if ( i >= v3 )
          break;
        v15[b_get_em_num(v3, i)] = i;
      }
      v4 = P(&v16);
      v5 = 0;
      v6 = 3;
      v7 = 70;
      v8 = 56;
      while ( v6 < mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 16) + 3 )
      {
        v9 = P((u16*)(G<s32>(0x805ABDF8) + 43896 * (mem<s16>((u32)(v4) - 2 * (3)) + 3)));
        if ( mem<u16>(v9) )
        {
          a7 = v6 + 113;
          if ( (mem<u32>(G<s32>(0x805ABDF8) + 614544) & 0x10000000) != 0 )
            a7 = v6 + 117;
          set_string_dic(v6 + 15, 1, (s16)mem<u16>(v9 + (1)));
          v11 = name2id("battle");
          print_mes2(24, v8, 24, 320, v7, v11, a7, 1);
          v7 += 28;
          v8 += 28;
          ++v5;
        }
        v4 += 2;
        ++v6;
      }
      v12 = name2id("battle");
      print_mes2(360, 280, 24, 500, 294, v12, 124, 1);
      v13 = name2id("battle");
      if ( v5 == 1 )
        print_mes2(24, 24, 24, 320, 38, v13, 115, 1);
      else
        print_mes2(24, 24, 24, 320, 38, v13, 125, 1);
      return disp_panel(0, 0, 640, 448, 0xC0u, 18, 1);
    }
  }
  else if ( !v1 )
  {
    g_pauseCount = 1;
    t->at<u32>(196) = 1;
  }
  return;
}

// 800FB9D8 b_absolute_zero_check__FP11BTL_FIGHTER
s32 b_absolute_zero_check(u8* a1) {
  return at<u16>(a1, 2) == 1 && at<u32>(a1, 584) == 2 && at<s16>(a1, 12) < 3;
}

// 800FBA0C b_make_em_target_list__FP14BTL_SKILL_DATAP11BTL_FIGHTER
s32 b_make_em_target_list(u8* a1, u8* a2) {
    alignas(8) u8 frame_[64] = {};  // original stack layout
    u8 (&v67)[4] = *reinterpret_cast<u8 (*)[4]>(frame_ + 8);
    char& v68 = *reinterpret_cast<char*>(frame_ + 12);
    s32 result = 0;
    s32 v5 = 0;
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
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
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
    u32* v39 = nullptr;
    s32 v40 = 0;
    s16* v41 = nullptr;
    s32 v42 = 0;
    s32 v43 = 0;
    s32 v44 = 0;
    s32 v45 = 0;
    s32 v46 = 0;
    s32 v47 = 0;
    s32 v48 = 0;
    s32 v49 = 0;
    u32* v50 = nullptr;
    u32* v51 = nullptr;
    u32 v52 = 0;
    s32 v53 = 0;
    s32 v54 = 0;
    s32 v55 = 0;
    s32 v56 = 0;
    u32* v57 = nullptr;
    s32 v58 = 0;
    char* v59 = nullptr;
    s32 v60 = 0;
    s32 v61 = 0;
    s32 v62 = 0;
    s32 v63 = 0;
    s16 v64 = 0;
    s32 v65 = 0;
    s32 v66 = 0;

  gc_memset(P(G<s32>(0x805ABDF8) + 614724), 0, 28);
  switch ( at<u16>(a1, 26) )
  {
    case 0:
      mem<u32>(G<s32>(0x805ABDF8) + 614720) = 1;
      result = G<s32>(0x805ABDF8) + 589824;
      mem<u32>(G<s32>(0x805ABDF8) + 614724) = P(mem<u32>(G<s32>(0x805ABDF8) + 614712));
      return result;
    case 1:
      v5 = 0;
      mem<u32>(G<s32>(0x805ABDF8) + 614720) = 0;
      do
      {
        if ( b_life_check(v5) )
        {
          v6 = G<s32>(0x805ABDF8);
          v7 = mem<u32>(G<s32>(0x805ABDF8) + 614720);
          mem<u32>(G<s32>(0x805ABDF8) + 614720) = P(v7 + 1);
          mem<u32>(v6 + 4 * v7 + 614724) = P(v5);
        }
        ++v5;
      }
      while ( v5 < 3 );
      goto LABEL_39;
    case 2:
      v8 = 3;
      mem<u32>(G<s32>(0x805ABDF8) + 614720) = 0;
      do
      {
        if ( b_life_check(v8) )
        {
          v9 = G<s32>(0x805ABDF8);
          v10 = mem<u32>(G<s32>(0x805ABDF8) + 614720);
          mem<u32>(G<s32>(0x805ABDF8) + 614720) = P(v10 + 1);
          mem<u32>(v9 + 4 * v10 + 614724) = P(v8);
        }
        ++v8;
      }
      while ( v8 < 7 );
      goto LABEL_39;
    case 3:
    case 4:
      v11 = 0;
      mem<u32>(G<s32>(0x805ABDF8) + 614720) = 0;
      do
      {
        if ( b_life_check(v11) )
        {
          v12 = G<s32>(0x805ABDF8);
          v13 = mem<u32>(G<s32>(0x805ABDF8) + 614720);
          mem<u32>(G<s32>(0x805ABDF8) + 614720) = P(v13 + 1);
          mem<u32>(v12 + 4 * v13 + 614724) = P(v11);
        }
        ++v11;
      }
      while ( v11 < 7 );
LABEL_39:
      result = G<s32>(0x805ABDF8);
      v29 = mem<u32>(G<s32>(0x805ABDF8) + 614720);
      if ( v29 == 1 )
        return result;
      if ( (at<u16>(a1, 28) & 0x68) != 0 )
      {
        if ( at<u16>(a1, 26) != 2 || (at<u32>(a2, 568) & 0x4000) == 0 )
          return b_make_em_target_list_kaifuku();
        v30 = G<s32>(0x805ABDF8);
        v31 = 0;
        v32 = mem<u32>(G<s32>(0x805ABDF8) + 614720);
        if ( v29 > 0 )
        {
          do
          {
            if ( (mem<u32>(G<s32>(0x805ABDF8) + 43896 * mem<u32>(v30 + 614724) + 568) & 0x10) != 0 )
              ++v31;
            v30 += 4;
            --v32;
          }
          while ( v32 );
        }
        if ( v31 )
        {
          v34 = game_rand();
          v33 = 1;
          mem<u32>(G<s32>(0x805ABDF8) + 614724) = P(mem<u32>(G<s32>(0x805ABDF8) + 589824 + 4 * (v34 % v31) + 24900));
          result = G<s32>(0x805ABDF8) + 589824;
          mem<u32>(G<s32>(0x805ABDF8) + 614720) = 1;
        }
        else
        {
          v33 = 0;
        }
        if ( !v33 )
          return b_make_em_target_list_kaifuku();
        return result;
      }
      v35 = at<u16>(a1, 26);
      if ( v35 == 1 )
      {
        if ( at<u32>(a2, 576) )
        {
          v36 = mem<u32>(G<s32>(0x805ABDF8) + 614988);
          if ( v36 < 3 )
          {
            mem<u32>(G<s32>(0x805ABDF8) + 614724) = P(v36);
            result = G<s32>(0x805ABDF8) + 589824;
            mem<u32>(G<s32>(0x805ABDF8) + 614720) = 1;
            return result;
          }
        }
      }
      if ( v35 == 2 )
      {
        if ( at<u32>(a2, 576) )
        {
          v37 = mem<u32>(G<s32>(0x805ABDF8) + 614988);
          if ( v37 >= 3 )
          {
            mem<u32>(G<s32>(0x805ABDF8) + 614724) = P(v37);
            result = G<s32>(0x805ABDF8) + 589824;
            mem<u32>(G<s32>(0x805ABDF8) + 614720) = 1;
            return result;
          }
        }
      }
      if ( v35 != 1 )
        goto LABEL_72;
      v38 = at<u32>(a2, 568);
      if ( (v38 & 0x3F80) == 0 )
        goto LABEL_72;
      v39 = P((gc<u8>(0x8031CB84)));
      v40 = 0;
      v41 = P((s16*)(gc<u8>(0x8031CBA0)));
      break;
    case 5:
    case 7:
      v14 = 0;
      mem<u32>(G<s32>(0x805ABDF8) + 614720) = 0;
      do
      {
        result = b_life_check(v14);
        if ( result )
        {
          v15 = G<s32>(0x805ABDF8);
          v16 = mem<u32>(G<s32>(0x805ABDF8) + 614720);
          mem<u32>(G<s32>(0x805ABDF8) + 614720) = P(v16 + 1);
          result = 4 * v16 + 614724;
          mem<u32>(v15 + result) = P(v14);
        }
        ++v14;
      }
      while ( v14 < 3 );
      return result;
    case 6:
    case 8:
      v17 = 3;
      mem<u32>(G<s32>(0x805ABDF8) + 614720) = 0;
      do
      {
        result = b_life_check(v17);
        if ( result )
        {
          v18 = G<s32>(0x805ABDF8);
          v19 = mem<u32>(G<s32>(0x805ABDF8) + 614720);
          mem<u32>(G<s32>(0x805ABDF8) + 614720) = P(v19 + 1);
          result = 4 * v19 + 614724;
          mem<u32>(v18 + result) = P(v17);
        }
        ++v17;
      }
      while ( v17 < 7 );
      return result;
    case 9:
      v20 = 0;
      mem<u32>(G<s32>(0x805ABDF8) + 614720) = 0;
      do
      {
        result = b_life_check(v20);
        if ( result )
        {
          v21 = G<s32>(0x805ABDF8);
          v22 = mem<u32>(G<s32>(0x805ABDF8) + 614720);
          mem<u32>(G<s32>(0x805ABDF8) + 614720) = P(v22 + 1);
          result = 4 * v22 + 614724;
          mem<u32>(v21 + result) = P(v20);
        }
        ++v20;
      }
      while ( v20 < 7 );
      return result;
    default:
      result = G<s32>(0x805ABDF8) + 589824;
      mem<u32>(G<s32>(0x805ABDF8) + 614720) = 0;
      v23 = G<s32>(0x805ABDF8);
      if ( (mem<u16>(G<s32>(0x805ABDF8)) & 0x10) != 0 )
      {
        v24 = mem<u32>(G<s32>(0x805ABDF8) + 614720);
        mem<u32>(G<s32>(0x805ABDF8) + 614720) = P(v24 + 1);
        result = 4 * v24 + 614724;
        mem<u32>(v23 + result) = 0;
      }
      v25 = G<s32>(0x805ABDF8);
      if ( (mem<u16>(G<s32>(0x805ABDF8) + 43896) & 0x10) != 0 )
      {
        v26 = mem<u32>(G<s32>(0x805ABDF8) + 614720);
        mem<u32>(G<s32>(0x805ABDF8) + 614720) = P(v26 + 1);
        result = 4 * v26 + 614724;
        mem<u32>(v25 + result) = 1;
      }
      v27 = G<s32>(0x805ABDF8);
      if ( (mem<u16>(G<s32>(0x805ABDF8) + 87792) & 0x10) != 0 )
      {
        v28 = mem<u32>(G<s32>(0x805ABDF8) + 614720);
        mem<u32>(G<s32>(0x805ABDF8) + 614720) = P(v28 + 1);
        result = 4 * v28 + 614724;
        mem<u32>(v27 + result) = 2;
      }
      return result;
  }
  do
  {
    if ( (v38 & mem<u32>(v39)) != 0 )
    {
      v42 = mem<u32>(G<s32>(0x805ABDF8) + 614720);
      v43 = G<s32>(0x805ABDF8);
      v44 = 0;
      v45 = v42;
      if ( v42 > 0 )
      {
        do
        {
          if ( mem<s16>(G<s32>(0x805ABDF8) + 43896 * mem<u32>(v43 + 614724) + 2) == mem<s16>(v41) )
            break;
          v43 += 4;
          ++v44;
          --v45;
        }
        while ( v45 );
      }
      if ( v44 != v42 )
      {
        v46 = 1;
        mem<u32>(G<s32>(0x805ABDF8) + 614724) = P(mem<u32>(G<s32>(0x805ABDF8) + 589824 + 4 * v44 + 24900));
        result = G<s32>(0x805ABDF8) + 589824;
        mem<u32>(G<s32>(0x805ABDF8) + 614720) = 1;
        goto LABEL_71;
      }
    }
    ++v40;
    ++v41;
    ++v39;
  }
  while ( v40 < 7 );
  v46 = 0;
LABEL_71:
  if ( v46 )
    return result;
LABEL_72:
  if ( at<u16>(a1, 26) == 1 && (at<u32>(a2, 568) & 0x40) != 0 )
  {
    v47 = G<s32>(0x805ABDF8);
    v48 = 0;
    v49 = mem<u32>(G<s32>(0x805ABDF8) + 614720);
    if ( v49 > 0 )
    {
      if ( v49 > 8 )
      {
        v50 = P((u32*)G<s32>(0x805ABDF8));
        v51 = P(v67);
        v52 = (u32)(v49 - 8 + 7) >> 3;
        do
        {
          v48 += 8;
          mem<u32>(v51) = P(mem<u32>(v47 + 43896 * mem<u32>(v50 + (153681)) + 336));
          mem<u32>(v51 + (1)) = P(mem<u32>(v47 + 43896 * mem<u32>(v50 + (153682)) + 336));
          mem<u32>(v51 + (2)) = P(mem<u32>(v47 + 43896 * mem<u32>(v50 + (153683)) + 336));
          mem<u32>(v51 + (3)) = P(mem<u32>(v47 + 43896 * mem<u32>(v50 + (153684)) + 336));
          mem<u32>(v51 + (4)) = P(mem<u32>(v47 + 43896 * mem<u32>(v50 + (153685)) + 336));
          mem<u32>(v51 + (5)) = P(mem<u32>(v47 + 43896 * mem<u32>(v50 + (153686)) + 336));
          mem<u32>(v51 + (6)) = P(mem<u32>(v47 + 43896 * mem<u32>(v50 + (153687)) + 336));
          v53 = mem<u32>(v50 + (153688));
          v50 += 8;
          mem<u32>(v51 + (7)) = P(mem<u32>(v47 + 43896 * v53 + 336));
          v51 += 8;
          --v52;
        }
        while ( v52 );
      }
      v54 = G<s32>(0x805ABDF8);
      v55 = G<s32>(0x805ABDF8) + 4 * v48;
      v56 = G<s32>(0x805ABDF8) + 589824;
      v57 = P(&v67[4 * v48]);
      while ( v48 < (s32)(mem<u32>(v56 + 24896)) )
      {
        v58 = mem<u32>(v55 + 614724);
        v55 += 4;
        ++v48;
        mem<u32>(v57++) = P(mem<u32>(v54 + 43896 * v58 + 336));
      }
    }
    v59 = P(&v68);
    v60 = 0;
    v61 = 1;
    v62 = mem<u32>(G<s32>(0x805ABDF8) + 614720);
    v63 = v62 - 1;
    if ( v62 > 1 )
    {
      do
      {
        if ( mem<u32>(&v67[4 * v60]) > mem<u32>(v59) )
          v60 = v61;
        v59 += 4;
        ++v61;
        --v63;
      }
      while ( v63 );
    }
    mem<u32>(G<s32>(0x805ABDF8) + 614724) = P(mem<u32>(G<s32>(0x805ABDF8) + 589824 + 4 * v60 + 24900));
    result = G<s32>(0x805ABDF8) + 589824;
    mem<u32>(G<s32>(0x805ABDF8) + 614720) = 1;
  }
  else
  {
    if ( (at<u16>(a1, 16) & 0x10) != 0 )
      v64 = mem<u16>((u32)((gc<u8>(0x80345508))) + 2 * (22 * at<u32>(a2, 508) + 11));
    else
      v64 = at<u16>(a1, 22);
    v65 = v64 & 0xF0;
    if ( v65 == 16 || v65 == 32 )
    {
      return b_make_em_target_list_normal(v65, v64 & 7);
    }
    else
    {
      v66 = G<s32>(0x805ABDF8);
      mem<u32>(v66 + 614724) = P(mem<u32>(v66 + 589824 + 4 * (game_rand() % mem<u32>(v66 + 614720)) + 24900));
      result = G<s32>(0x805ABDF8) + 589824;
      mem<u32>(G<s32>(0x805ABDF8) + 614720) = 1;
    }
  }
  return result;
}

// 800FC22C b_point_b_add2__FPiPi
s32 b_point_b_add2(s32* a1, s32* a2) {
    alignas(8) u8 frame_[48] = {};  // original stack layout
    s32& v55 = *reinterpret_cast<s32*>(frame_ + 8);
    s32& v56 = *reinterpret_cast<s32*>(frame_ + 12);
    s32& v57 = *reinterpret_cast<s32*>(frame_ + 16);
    s32& v58 = *reinterpret_cast<s32*>(frame_ + 20);
    s32 v2 = 0;
    s32* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32* v9 = nullptr;
    s32* v10 = nullptr;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    u32 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    s32 result = 0;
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

  v2 = 0;
  v4 = P(&v55);
  v5 = G<s32>(0x805ABDF8) + 589824;
  while ( v2 < (s32)(mem<u32>(v5 + 24896)) )
    mem<s32>(v4++) = P(v2++);
  v6 = 0;
  v7 = mem<u32>(G<s32>(0x805ABDF8) + 614720);
  while ( v6 < v7 - 1 )
  {
    v8 = v7 - 1;
    v9 = P((a1 + (v7 - 1)));
    v10 = P(&v55 + v7 - 1);
    v11 = v7 - 1 - v6;
    do
    {
      v12 = mem<s32>(v9 - (1));
      if ( v12 < mem<s32>(v9) )
      {
        v13 = mem<s32>(v10 - (1));
        v14 = mem<s32>(v10);
        mem<s32>(v9 - (1)) = P(mem<s32>(v9));
        mem<s32>(v10 - (1)) = P(v14);
        mem<s32>(v9) = P(v12);
        mem<s32>(v10) = P(v13);
      }
      --v9;
      --v10;
      --v8;
      --v11;
    }
    while ( v11 );
    ++v6;
  }
  v15 = mem<u32>(G<s32>(0x805ABDF8) + 614720);
  if ( v15 != 4 )
  {
    if ( v15 != 3 )
    {
      v54 = v56;
      if ( mem<s32>(a1) == mem<s32>(a1 + (1)) )
      {
        mem<s32>(a2 + (v55)) += 25;
        result = mem<s32>(a2 + (v54));
        mem<s32>(a2 + (v54)) = P(result + 25);
      }
      else
      {
        mem<s32>(a2 + (v55)) += 40;
        result = mem<s32>(a2 + (v54));
        mem<s32>(a2 + (v54)) = P(result + 10);
      }
      return result;
    }
    v43 = mem<s32>(a1);
    v44 = mem<s32>(a1 + (1));
    if ( mem<s32>(a1) == v44 && v43 == mem<s32>(a1 + (2)) )
    {
      v45 = v56;
      v46 = v57;
      mem<s32>(a2 + (v55)) += 16;
      mem<s32>(a2 + (v45)) += 16;
      mem<s32>(a2 + (v46)) += 16;
      v47 = game_rand();
      if ( v47 % 3 == 1 )
      {
        v49 = v57;
        ++mem<s32>(a2 + (v56));
        result = mem<s32>(a2 + (v49));
        mem<s32>(a2 + (v49)) = P(result + 1);
      }
      else
      {
        if ( v47 % 3 )
        {
          v48 = v55;
          ++mem<s32>(a2 + (v57));
        }
        else
        {
          v48 = v56;
          ++mem<s32>(a2 + (v55));
        }
        result = mem<s32>(a2 + (v48));
        mem<s32>(a2 + (v48)) = P(result + 1);
      }
      return result;
    }
    if ( v43 == v44 )
    {
LABEL_49:
      v50 = v56;
      v51 = v57;
      mem<s32>(a2 + (v55)) += 23;
      mem<s32>(a2 + (v50)) += 23;
      result = mem<s32>(a2 + (v51));
      mem<s32>(a2 + (v51)) = P(result + 4);
      return result;
    }
    if ( v44 == mem<s32>(a1 + (2)) )
    {
LABEL_35:
      v38 = v56;
      v39 = v57;
      mem<s32>(a2 + (v55)) += 36;
      mem<s32>(a2 + (v38)) += 7;
      result = mem<s32>(a2 + (v39));
      mem<s32>(a2 + (v39)) = P(result + 7);
      return result;
    }
LABEL_51:
    v52 = v56;
    v53 = v57;
    mem<s32>(a2 + (v55)) += 36;
    mem<s32>(a2 + (v52)) += 10;
    result = mem<s32>(a2 + (v53));
    mem<s32>(a2 + (v53)) = P(result + 4);
    return result;
  }
  v16 = mem<s32>(a1);
  v17 = mem<s32>(a1 + (1));
  if ( mem<s32>(a1) != v17 || v16 != mem<s32>(a1 + (2)) || v16 != mem<s32>(a1 + (3)) )
  {
    if ( v16 == v17 && v16 == mem<s32>(a1 + (2)) )
    {
      v28 = v56;
      v29 = v58;
      v30 = v57;
      mem<s32>(a2 + (v55)) += 16;
      mem<s32>(a2 + (v28)) += 16;
      mem<s32>(a2 + (v30)) += 16;
      result = mem<s32>(a2 + (v29));
      mem<s32>(a2 + (v29)) = P(result + 2);
      return result;
    }
    if ( v16 == v17 )
    {
      if ( mem<s32>(a1 + (2)) == mem<s32>(a1 + (3)) )
      {
        v31 = v56;
        v32 = v58;
        v33 = v57;
        mem<s32>(a2 + (v55)) += 20;
        mem<s32>(a2 + (v31)) += 20;
        mem<s32>(a2 + (v33)) += 5;
        result = mem<s32>(a2 + (v32));
        mem<s32>(a2 + (v32)) = P(result + 5);
        return result;
      }
      goto LABEL_49;
    }
    v34 = mem<s32>(a1 + (2));
    if ( v17 == v34 && v17 == mem<s32>(a1 + (3)) )
    {
      v35 = v56;
      v36 = v58;
      v37 = v57;
      mem<s32>(a2 + (v55)) += 20;
      mem<s32>(a2 + (v35)) += 10;
      mem<s32>(a2 + (v37)) += 10;
      result = mem<s32>(a2 + (v36));
      mem<s32>(a2 + (v36)) = P(result + 10);
      return result;
    }
    if ( v17 == v34 )
      goto LABEL_35;
    if ( v34 == mem<s32>(a1 + (3)) )
    {
      v40 = v56;
      v41 = v58;
      v42 = v57;
      mem<s32>(a2 + (v55)) += 32;
      mem<s32>(a2 + (v40)) += 10;
      mem<s32>(a2 + (v42)) += 4;
      result = mem<s32>(a2 + (v41));
      mem<s32>(a2 + (v41)) = P(result + 4);
      return result;
    }
    goto LABEL_51;
  }
  v18 = v56;
  v19 = v58;
  v20 = v57;
  mem<s32>(a2 + (v55)) += 12;
  mem<s32>(a2 + (v18)) += 12;
  mem<s32>(a2 + (v20)) += 12;
  mem<s32>(a2 + (v19)) += 12;
  v21 = game_rand();
  v22 = rol32((v21 << 30) - (v21 >> 31), 2) + (v21 >> 31);
  if ( v22 == 2 )
  {
    v26 = v58;
    ++mem<s32>(a2 + (v57));
    result = mem<s32>(a2 + (v26));
    mem<s32>(a2 + (v26)) = P(result + 1);
  }
  else
  {
    if ( v22 >= 2 )
      goto LABEL_23;
    if ( !v22 )
    {
      v23 = v56;
      ++mem<s32>(a2 + (v55));
      result = mem<s32>(a2 + (v23));
      mem<s32>(a2 + (v23)) = P(result + 1);
      return result;
    }
    if ( v22 >= 0 )
    {
      v25 = v57;
      ++mem<s32>(a2 + (v56));
      result = mem<s32>(a2 + (v25));
      mem<s32>(a2 + (v25)) = P(result + 1);
    }
    else
    {
LABEL_23:
      v27 = v55;
      ++mem<s32>(a2 + (v58));
      result = mem<s32>(a2 + (v27));
      mem<s32>(a2 + (v27)) = P(result + 1);
    }
  }
  return result;
}

// 800FC934 b_point_b_add__FPiPii
s32 b_point_b_add(s32* a1, s32* a2, s32 a3) {
    alignas(8) u8 frame_[48] = {};  // original stack layout
    s32& v26 = *reinterpret_cast<s32*>(frame_ + 8);
    s32& v27 = *reinterpret_cast<s32*>(frame_ + 12);
    s32& v28 = *reinterpret_cast<s32*>(frame_ + 16);
    s32* v5 = nullptr;
    s32 v6 = 0;
    s32 i = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32* v11 = nullptr;
    s32* v12 = nullptr;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 result = 0;
    s32 v20 = 0;
    s32 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    s32 v25 = 0;

  v5 = P(&v26);
  v6 = G<s32>(0x805ABDF8) + 589824;
  for ( i = 0; i < (s32)(mem<u32>(v6 + 24896)); ++i )
    mem<s32>(v5++) = P(i);
  v8 = 0;
  v9 = mem<u32>(G<s32>(0x805ABDF8) + 614720);
  while ( v8 < v9 - 1 )
  {
    v10 = v9 - 1;
    v11 = P((a1 + (v9 - 1)));
    v12 = P(&v26 + v9 - 1);
    v13 = v9 - 1 - v8;
    do
    {
      v14 = mem<s32>(v11 - (1));
      if ( v14 < mem<s32>(v11) )
      {
        v15 = mem<s32>(v12 - (1));
        v16 = mem<s32>(v12);
        mem<s32>(v11 - (1)) = P(mem<s32>(v11));
        mem<s32>(v12 - (1)) = P(v16);
        mem<s32>(v11) = P(v14);
        mem<s32>(v12) = P(v15);
      }
      --v11;
      --v12;
      --v10;
      --v13;
    }
    while ( v13 );
    ++v8;
  }
  if ( mem<u32>(G<s32>(0x805ABDF8) + 614720) == 3 )
  {
    v17 = mem<s32>(a1);
    v18 = mem<s32>(a1 + (1));
    if ( mem<s32>(a1) == v18 && v17 == mem<s32>(a1 + (2)) )
    {
      mem<s32>(a2) += 3 * a3;
      mem<s32>(a2 + (1)) += 3 * a3;
      mem<s32>(a2 + (2)) += 3 * a3;
      result = 4 * (game_rand() % 3);
      mem<s32>((char*)a2 + result) += a3;
    }
    else if ( v17 == v18 )
    {
      v20 = v27;
      v21 = v28;
      mem<s32>(a2 + (v26)) += 4 * a3;
      mem<s32>(a2 + (v20)) += 4 * a3;
      result = mem<s32>(a2 + (v21));
      mem<s32>(a2 + (v21)) = P(result + 2 * a3);
    }
    else
    {
      if ( v18 == mem<s32>(a1 + (2)) )
      {
        v22 = v27;
        result = 4 * v28;
        mem<s32>(a2 + (v26)) += 6 * a3;
        mem<s32>(a2 + (v22)) += 2 * a3;
        v23 = mem<s32>((char*)a2 + result) + 2 * a3;
      }
      else
      {
        v24 = v27;
        result = 4 * v28;
        mem<s32>(a2 + (v26)) += 6 * a3;
        mem<s32>(a2 + (v24)) += 3 * a3;
        v23 = mem<s32>((char*)a2 + result) + a3;
      }
      mem<s32>((char*)a2 + result) = P(v23);
    }
  }
  else if ( mem<s32>(a1) == mem<s32>(a1 + (1)) )
  {
    result = 4 * v27;
    mem<s32>(a2 + (v26)) += 5 * a3;
    mem<s32>((char*)a2 + result) += 5 * a3;
  }
  else
  {
    v25 = v27;
    mem<s32>(a2 + (v26)) += 6 * a3;
    result = mem<s32>(a2 + (v25));
    mem<s32>(a2 + (v25)) = P(result + 4 * a3);
  }
  return result;
}

// 800FCBFC btl_sort__FPiPii
s32 btl_sort(s32* a1, s32* a2, s32 a3) {
    s32 i = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32* v6 = nullptr;
    s32* v7 = nullptr;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;

  for ( i = 0; i < a3 - 1; ++i )
  {
    v4 = a3 - 1;
    v5 = a3 - 1;
    v6 = P((a1 + (v5)));
    v7 = P((a2 + (v5)));
    v8 = a3 - 1 - i;
    do
    {
      v9 = mem<s32>(v6 - (1));
      if ( v9 < mem<s32>(v6) )
      {
        mem<s32>(v6 - (1)) = P(mem<s32>(v6));
        mem<s32>(v6) = P(v9);
        v10 = mem<s32>(v7 - (1));
        mem<s32>(v7 - (1)) = P(mem<s32>(v7));
        mem<s32>(v7) = P(v10);
      }
      --v6;
      --v7;
      --v4;
      --v8;
    }
    while ( v8 );
  }
  return (s32)a1;
}

// 800FCC70 b_make_em_target_list_normal__Fii
s32 b_make_em_target_list_normal(s32 a1, s32 a2) {
    alignas(8) u8 frame_[96] = {};  // original stack layout
    s32 (&v58)[7] = *reinterpret_cast<s32 (*)[7]>(frame_ + 8);
    s32 (&v59)[9] = *reinterpret_cast<s32 (*)[9]>(frame_ + 36);
    s32 v4 = 0;
    s32* v5 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;
    s32* v8 = nullptr;
    s32 v9 = 0;
    s32 v10 = 0;
    u32* v11 = nullptr;
    s32* v12 = nullptr;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s32* v19 = nullptr;
    s32 v20 = 0;
    s32 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    s32* v25 = nullptr;
    s32 v26 = 0;
    s32 v27 = 0;
    s32 i = 0;
    s32 v29 = 0;
    s32 v30 = 0;
    s32* v31 = nullptr;
    s32 v32 = 0;
    s32 v33 = 0;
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
    s32 v44 = 0;
    s32 v45 = 0;
    s32 v46 = 0;
    s32* v47 = nullptr;
    u32 v48 = 0;
    s32 v49 = 0;
    s32 v50 = 0;
    s32* v51 = nullptr;
    s32 v52 = 0;
    s32 v53 = 0;
    s32* v54 = nullptr;
    s32 v55 = 0;
    s32 result = 0;
    s32 v57 = 0;

  gc_memset(P((s32)v59), 0, 28);
  v4 = G<s32>(0x805ABDF8);
  v5 = P(v58);
  v6 = 0;
  v7 = G<s32>(0x805ABDF8);
  v8 = P(v58);
  v9 = G<s32>(0x805ABDF8) + 589824;
  while ( v6 < (s32)(mem<u32>(v9 + 24896)) )
  {
    v10 = mem<u32>(v7 + 614724);
    v7 += 4;
    ++v6;
    mem<s32>(v8++) = P(mem<u32>(v4 + 43896 * v10 + 42824));
  }
  b_point_b_add(P(v58), P(v59), 2);
  v11 = P((u32*)G<s32>(0x805ABDF8));
  v12 = P(v58);
  v13 = 0;
  v14 = G<s32>(0x805ABDF8);
  v15 = G<s32>(0x805ABDF8) + 589824;
  while ( v13 < (s32)(mem<u32>(v15 + 24896)) )
  {
    v16 = mem<u32>(v14 + 614724);
    v17 = 0;
    if ( v16 != mem<u32>(v11 + (153720)) )
    {
      v17 = 1;
      if ( v16 != mem<u32>(v11 + (153721)) )
      {
        v17 = 2;
        if ( v16 != mem<u32>(v11 + (153722)) )
        {
          v17 = 3;
          if ( v16 != mem<u32>(v11 + (153723)) )
          {
            v17 = 4;
            if ( v16 != mem<u32>(v11 + (153724)) )
            {
              v17 = 5;
              if ( v16 != mem<u32>(v11 + (153725)) )
              {
                v17 = 6;
                if ( v16 != mem<u32>(v11 + (153726)) )
                {
                  v17 = 7;
                  if ( v16 != mem<u32>(v11 + (153727)) )
                    v17 = 8;
                }
              }
            }
          }
        }
      }
    }
    ++v13;
    mem<s32>(v12++) = P(8 - v17);
    v14 += 4;
  }
  b_point_b_add(P(v58), P(v59), 2);
  v18 = G<s32>(0x805ABDF8);
  v19 = P(v58);
  v20 = 0;
  v21 = G<s32>(0x805ABDF8);
  v22 = G<s32>(0x805ABDF8) + 589824;
  while ( v20 < (s32)(mem<u32>(v22 + 24896)) )
  {
    v23 = mem<u32>(v21 + 614724);
    v21 += 4;
    ++v20;
    mem<s32>(v19++) = P(100 - mem<u32>(v18 + 43896 * v23 + 372));
  }
  b_point_b_add(P(v58), P(v59), 2);
  v24 = G<s32>(0x805ABDF8);
  v25 = P(v58);
  v26 = G<s32>(0x805ABDF8);
  v27 = G<s32>(0x805ABDF8) + 589824;
  for ( i = 0; i < (s32)(mem<u32>(v27 + 24896)); ++i )
  {
    v29 = mem<u32>(v26 + 614724);
    v26 += 4;
    mem<s32>(v25++) = P(10000000 - mem<u32>(v24 + 43896 * v29 + 336));
  }
  b_point_b_add(P(v58), P(v59), 1);
  v30 = G<s32>(0x805ABDF8);
  v31 = P(v58);
  v32 = 0;
  v33 = G<s32>(0x805ABDF8);
  v34 = G<s32>(0x805ABDF8) + 589824;
  while ( v32 < (s32)(mem<u32>(v34 + 24896)) )
  {
    ++v32;
    mem<s32>(v31) = P(mem<u32>(v30 + 43896 * mem<u32>(v33 + 614724) + 344));
    v35 = mem<u32>(v33 + 614724);
    v33 += 4;
    mem<s32>(v31++) -= mem<u32>(v30 + 43896 * v35 + 336);
  }
  b_point_b_add(P(v58), P(v59), 1);
  if ( a1 == 16 )
  {
    v36 = 0;
    v37 = 0;
    v38 = P(v58);
    while ( v36 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
    {
      ++v36;
      mem<s32>(v38++) = P(2000 - b_get_armor(P((u8*)(G<s32>(0x805ABDF8) + 43896 * mem<u32>(G<s32>(0x805ABDF8) + v37 + 614724)))));
      v37 += 4;
    }
  }
  else
  {
    v39 = 0;
    v40 = 0;
    v41 = P(v58);
    while ( v39 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
    {
      ++v39;
      mem<s32>(v41++) = P(2000 - b_get_shield(P((u8*)(G<s32>(0x805ABDF8) + 43896 * mem<u32>(G<s32>(0x805ABDF8) + v40 + 614724)))));
      v40 += 4;
    }
  }
  b_point_b_add(P(v58), P(v59), 1);
  v42 = 0;
  v43 = 0;
  while ( v42 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
  {
    ++v42;
    mem<s32>(v5++) = P(10 - b_get_atr_d_atr( a2, P((u8*)(G<s32>(0x805ABDF8) + 43896 * mem<u32>(G<s32>(0x805ABDF8) + v43 + 614724)))));
    v43 += 4;
  }
  b_point_b_add(P(v58), P(v59), 1);
  v44 = 0;
  v45 = 0;
  v46 = mem<u32>(G<s32>(0x805ABDF8) + 614720);
  if ( v46 > 0 )
  {
    if ( v46 > 8 )
    {
      v47 = P(v59);
      v48 = (u32)(v46 - 8 + 7) >> 3;
      do
      {
        v44 += 8;
        v49 = mem<s32>(v47 + (7));
        v50 = v45 + mem<s32>(v47) + mem<s32>(v47 + (1)) + mem<s32>(v47 + (2)) + mem<s32>(v47 + (3)) + mem<s32>(v47 + (4)) + mem<s32>(v47 + (5)) + mem<s32>(v47 + (6));
        v47 += 8;
        v45 = v50 + v49;
        --v48;
      }
      while ( v48 );
    }
    v51 = P(&v59[v44]);
    v52 = v46 - v44;
    if ( v44 < v46 )
    {
      do
      {
        v45 += mem<s32>(v51++);
        --v52;
      }
      while ( v52 );
    }
  }
  v53 = game_rand();
  v54 = P(v59);
  v55 = 0;
  result = v53 % v45;
  v57 = mem<u32>(G<s32>(0x805ABDF8) + 614720);
  if ( v57 <= 0 )
  {
LABEL_46:
    mem<u32>(G<s32>(0x805ABDF8) + 614720) = 1;
  }
  else
  {
    while ( result > mem<s32>(v54) )
    {
      result -= mem<s32>(v54++);
      ++v55;
      if ( !--v57 )
        goto LABEL_46;
    }
    mem<u32>(G<s32>(0x805ABDF8) + 614724) = P(mem<u32>(G<s32>(0x805ABDF8) + 589824 + 4 * v55 + 24900));
    result = G<s32>(0x805ABDF8) + 589824;
    mem<u32>(G<s32>(0x805ABDF8) + 614720) = 1;
  }
  return result;
}

// 800FD1D8 b_make_em_target_list_kaifuku__Fv
s32 b_make_em_target_list_kaifuku() {
    alignas(8) u8 frame_[80] = {};  // original stack layout
    s32 (&v26)[7] = *reinterpret_cast<s32 (*)[7]>(frame_ + 8);
    s32 (&v27)[10] = *reinterpret_cast<s32 (*)[10]>(frame_ + 36);
    s32 v0 = 0;
    s32* v1 = nullptr;
    s32 v2 = 0;
    s32* v3 = nullptr;
    s32 v4 = 0;
    s32 i = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32* v15 = nullptr;
    u32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s32* v19 = nullptr;
    s32 v20 = 0;
    s32 v21 = 0;
    s32* v22 = nullptr;
    s32 v23 = 0;
    s32 result = 0;
    s32 v25 = 0;

  gc_memset(P((s32)v27), 0, 28);
  v0 = G<s32>(0x805ABDF8);
  v1 = P(v26);
  v2 = G<s32>(0x805ABDF8);
  v3 = P(v26);
  v4 = G<s32>(0x805ABDF8) + 589824;
  for ( i = 0; i < (s32)(mem<u32>(v4 + 24896)); ++i )
  {
    v6 = mem<u32>(v2 + 614724);
    v2 += 4;
    mem<s32>(v3++) = P(1000000 - mem<u32>(v0 + 43896 * v6 + 336));
  }
  b_point_b_add2(P(v26), P(v27));
  v7 = G<s32>(0x805ABDF8);
  v8 = 0;
  v9 = G<s32>(0x805ABDF8);
  v10 = G<s32>(0x805ABDF8) + 589824;
  while ( v8 < (s32)(mem<u32>(v10 + 24896)) )
  {
    ++v8;
    mem<s32>(v1) = P(mem<u32>(v7 + 43896 * mem<u32>(v9 + 614724) + 344));
    v11 = mem<u32>(v9 + 614724);
    v9 += 4;
    mem<s32>(v1++) -= mem<u32>(v7 + 43896 * v11 + 336);
  }
  b_point_b_add2(P(v26), P(v27));
  v12 = 0;
  v13 = 0;
  v14 = mem<u32>(G<s32>(0x805ABDF8) + 614720);
  if ( v14 > 0 )
  {
    if ( v14 > 8 )
    {
      v15 = P(v27);
      v16 = (u32)(v14 - 8 + 7) >> 3;
      do
      {
        v12 += 8;
        v17 = mem<s32>(v15 + (7));
        v18 = v13 + mem<s32>(v15) + mem<s32>(v15 + (1)) + mem<s32>(v15 + (2)) + mem<s32>(v15 + (3)) + mem<s32>(v15 + (4)) + mem<s32>(v15 + (5)) + mem<s32>(v15 + (6));
        v15 += 8;
        v13 = v18 + v17;
        --v16;
      }
      while ( v16 );
    }
    v19 = P(&v27[v12]);
    v20 = v14 - v12;
    if ( v12 < v14 )
    {
      do
      {
        v13 += mem<s32>(v19++);
        --v20;
      }
      while ( v20 );
    }
  }
  v21 = game_rand();
  v22 = P(v27);
  v23 = 0;
  result = v21 % v13;
  v25 = mem<u32>(G<s32>(0x805ABDF8) + 614720);
  if ( v25 <= 0 )
  {
LABEL_17:
    mem<u32>(G<s32>(0x805ABDF8) + 614720) = 1;
  }
  else
  {
    while ( result > mem<s32>(v22) )
    {
      result -= mem<s32>(v22++);
      ++v23;
      if ( !--v25 )
        goto LABEL_17;
    }
    mem<u32>(G<s32>(0x805ABDF8) + 614724) = P(mem<u32>(G<s32>(0x805ABDF8) + 589824 + 4 * v23 + 24900));
    result = G<s32>(0x805ABDF8) + 589824;
    mem<u32>(G<s32>(0x805ABDF8) + 614720) = 1;
  }
  return result;
}

// 800FD420 b_phase_init__FP12_BATTLE_WORKP11BTL_FIGHTER
s32 b_phase_init(u8* a1, u8* a2) {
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
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 result = 0;

  v3 = at<u32>(a2, 540);
  if ( v3 )
  {
    at<u32>(a2, 540) = P(v3 - 1);
    if ( !at<u32>(a2, 540) )
      mem<u32>(G<s32>(0x805ABDF8) + 1921540) |= 2u;
  }
  if ( at<s16>(a2, 12) < 3 )
  {
    if ( pl_fm_equip_check(at<s16>(a2, 2), 39) )
    {
      at<u32>(a2, 336) += (at<u32>(a2, 336) + 5) / 10;
      v4 = at<u32>(a2, 344);
      if ( (s32)(at<u32>(a2, 336)) > v4 )
        at<u32>(a2, 336) = P(v4);
    }
    v5 = 0;
    v6 = 100;
    v7 = 0;
    v8 = at<u32>(a2, 42828) + mem<u32>(G<s32>(0x805ABDF8) + 616960);
    do
    {
      if ( b_life_check(v5) )
      {
        v9 = G<s32>(0x805ABDF8) + v7;
        if ( mem<u16>(G<s32>(0x805ABDF8) + v7 + 2) == 5 && mem<u32>(v9 + 584) && mem<s32>(v9 + 588) >= 2 )
          v6 = 125;
      }
      ++v5;
      v7 += 43896;
    }
    while ( v5 < 3 );
    v10 = v8 * v6 / 100;
    if ( at<u32>(a2, 580) )
      v11 = at<u32>(a2, 42824) + v10 / 2;
    else
      v11 = at<u32>(a2, 42824) + v10;
    at<u32>(a2, 42824) = P(v11);
    if ( at<s32>(a2, 42824) > 100 )
      at<u32>(a2, 42824) = 100;
    if ( at<u16>(a2, 2) == 5 )
      mem<u32>(G<s32>(0x805ABDF8) + 616960) = 0;
    if ( at<u32>(a2, 584) )
    {
      v12 = at<u32>(a2, 588);
      if ( v12 )
        at<u32>(a2, 588) = P(v12 - 1);
    }
    if ( at<u16>(a2, 2) == 1 && at<u32>(a2, 584) == 2 && at<s16>(a2, 12) < 3 )
    {
      if ( at<u32>(a2, 588) )
      {
        at<u16>(a2, 42904) = 0;
        at<u16>(a2, 42906) = 0;
        if ( at<u32>(a2, 336) > 25 * at<u32>(a2, 344) / 100 )
        {
          at<u32>(a2, 552) &= ~0x10u;
          at<u32>(a2, 564) = 0;
        }
        else
        {
          at<u32>(a2, 552) |= 0x10u;
          at<u32>(a2, 564) = 8;
        }
      }
      else
      {
        at<u32>(a2, 552) &= ~0x10u;
        at<u32>(a2, 564) = 0;
      }
    }
    v14 = 3;
    v15 = 131688;
    do
    {
      if ( b_life_check(v14) )
      {
        v16 = G<s32>(0x805ABDF8) + v15 + 0x10000;
        mem<u16>(v16 - 21674) = 0;
        mem<u16>(v16 - 21672) = 0;
        mem<u16>(v16 - 21670) = 0;
      }
      ++v14;
      v15 += 43896;
    }
    while ( v14 < 7 );
    mem<u32>(G<s32>(0x805ABDF8) + 616944) = 0;
    mem<u32>(G<s32>(0x805ABDF8) + 616948) = 0;
    b_otori_reset(P(a2));
  }
  else
  {
    ++at<u16>(a2, 43780);
    if ( (at<u32>(a2, 572) & 4) != 0 )
      ++at<u16>(a2, 43774);
    if ( at<s16>(a2, 43774) > 9999 )
      at<u16>(a2, 43774) = 9999;
    if ( at<s16>(a2, 43780) > 9999 )
      at<u16>(a2, 43780) = 9999;
    at<u32>(a2, 43704) = P(at<u32>(a2, 412));
  }
  if ( at<u32>(a2, 580) && at<s16>(a2, 12) < 3 && at<u32>(a2, 584) != 2 )
  {
    at<u16>(a2, 232) = P(b_get_pl_fwmt(P(a2)));
    mem<u16>(at<u32>(a2, 252) + 8) = P(at<u16>(a2, 232));
    mem<u16>(at<u32>(a2, 252) + 12) = -22;
    mem<u16>(at<u32>(a2, 252) + 14) = 1;
    set_chr_anim(P(mem<u32>(a2 + 252)));
  }
  at<u32>(a2, 580) = 0;
  at<u32>(a2, 548) = 0;
  mem<u32>(G<s32>(0x805ABDF8) + 1921712) = 0;
  mem<u32>(G<s32>(0x805ABDF8) + 1937772) = P(mem<u32>(G<s32>(0x805ABDF8) + 132024));
  mem<u32>(G<s32>(0x805ABDF8) + 1937788) = 0;
  mem<u16>(G<s32>(0x805ABDF8) + 1921620) = 0;
  mem<u32>(G<s32>(0x805ABDF8) + 1937776) = P(mem<u32>(G<s32>(0x805ABDF8) + 175920));
  mem<u32>(G<s32>(0x805ABDF8) + 1937792) = 0;
  mem<u16>(G<s32>(0x805ABDF8) + 1921622) = 0;
  mem<u32>(G<s32>(0x805ABDF8) + 1937780) = P(mem<u32>(G<s32>(0x805ABDF8) + 219816));
  mem<u32>(G<s32>(0x805ABDF8) + 1937796) = 0;
  mem<u16>(G<s32>(0x805ABDF8) + 1921624) = 0;
  mem<u32>(G<s32>(0x805ABDF8) + 1937784) = P(mem<u32>(G<s32>(0x805ABDF8) + 263712));
  mem<u32>(G<s32>(0x805ABDF8) + 1937800) = 0;
  mem<u16>(G<s32>(0x805ABDF8) + 1921626) = 0;
  mem<u32>(G<s32>(0x805ABDF8) + 1937760) = P(mem<u32>(G<s32>(0x805ABDF8) + 336));
  mem<u32>(G<s32>(0x805ABDF8) + 1937764) = P(mem<u32>(G<s32>(0x805ABDF8) + 44232));
  mem<u32>(G<s32>(0x805ABDF8) + 1937768) = P(mem<u32>(G<s32>(0x805ABDF8) + 88128));
  mem<u32>(G<s32>(0x805ABDF8) + 1937844) = 0;
  mem<u32>(G<s32>(0x805ABDF8) + 1937848) = 0;
  mem<u32>(G<s32>(0x805ABDF8) + 1937852) = 0;
  mem<u32>(G<s32>(0x805ABDF8) + 1937856) = 0;
  mem<u32>(G<s32>(0x805ABDF8) + 1937860) = 0;
  mem<u32>(G<s32>(0x805ABDF8) + 1937864) = 0;
  mem<u32>(G<s32>(0x805ABDF8) + 1937868) = 0;
  result = G<s32>(0x805ABDF8) + 1900544;
  mem<u32>(G<s32>(0x805ABDF8) + 1921708) = 0;
  return result;
}

// 800FD95C b_turn_init__FP12_BATTLE_WORK
s32 b_turn_init(u8* a1) {
    s32 v1 = 0;
    s32 v2 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    char* v6 = nullptr;
    s32 v7 = 0;
    s32 i = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 result = 0;

  v1 = 0;
  v2 = 0;
  mem<u32>(G<s32>(0x805ABDF8) + 1921540) &= ~8u;
  do
  {
    b_judgment_clear(v2);
    b_effect_req_clear(v2++);
    mem<u32>(G<s32>(0x805ABDF8) + v1 + 42796) = 0;
    v1 += 43896;
  }
  while ( v2 < 7 );
  v4 = 131688;
  mem<u32>(G<s32>(0x805ABDF8) + 614752) = 0;
  mem<u32>(G<s32>(0x805ABDF8) + 614756) = 0;
  at<u16>(a1, 152) = 0;
  at<u16>(a1, 154) = 0;
  at<u16>(a1, 164) = 0;
  ++mem<u32>(G<s32>(0x805ABDF8) + 1921640);
  v5 = 4;
  do
  {
    if ( (mem<u16>(G<s32>(0x805ABDF8) + v4) & 1) != 0 )
    {
      ++mem<u16>(G<s32>(0x805ABDF8) + v4 + 43778);
      if ( (mem<u32>(G<s32>(0x805ABDF8) + v4 + 572) & 2) != 0 )
        ++mem<u16>(G<s32>(0x805ABDF8) + v4 + 43776);
      if ( mem<s16>(G<s32>(0x805ABDF8) + v4 + 43776) > 9999 )
        mem<u16>(G<s32>(0x805ABDF8) + v4 + 43776) = 9999;
      if ( mem<s16>(G<s32>(0x805ABDF8) + v4 + 43778) > 9999 )
        mem<u16>(G<s32>(0x805ABDF8) + v4 + 43778) = 9999;
    }
    v4 += 43896;
    --v5;
  }
  while ( v5 );
  if ( mem<u8>(gc<u8>(0x804A3294)) > 3 )
  {
    v6 = P((char*)&g_frameCount + 3);
    v7 = 0;
    for ( i = 3; i < mem<u8>(gc<u8>(0x804A3294)); ++i )
    {
      v9 = G<s32>(0x805ABDF8) + 43896 * v6[4661] + 307272;
      if ( mem<u16>(v9 + 516) == 87 )
        v7 += mem<s32>(gc<u8>(0x803261A8));
      if ( mem<u16>(v9 + 518) == 87 )
        v7 += mem<s32>(gc<u8>(0x803261A8));
      if ( mem<u16>(v9 + 520) == 87 )
        v7 += mem<s32>(gc<u8>(0x803261A8));
      if ( mem<u16>(v9 + 522) == 87 )
        v7 += mem<s32>(gc<u8>(0x803261A8));
      mem<u32>(v9 + 336) += mem<u32>(v9 + 344) * v7 / 100;
      v10 = mem<u32>(v9 + 344);
      if ( (s32)(mem<u32>(v9 + 336)) > v10 )
        mem<u32>(v9 + 336) = P(v10);
      ++v6;
    }
  }
  result = G<s32>(0x805ABDF8) + 1966080;
  mem<u32>(G<s32>(0x805ABDF8) + 1940960) = 0;
  return result;
}

// 800FDBD4 battle_event_boss_out__FP7task_st
void battle_event_boss_out(task_st* t) {
    s32 v2 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  if ( mem<u8>(a1 + 24) == 1 )
  {
    if ( mem<u32>(a1 + 16) )
    {
      mem<u32>(a1) = reinterpret_cast<u32>(&battle_event_result_fin);
      mem<u8>(a1 + 24) = 0;
      return;
    }
  }
  else if ( !mem<u8>(a1 + 24) )
  {
    a1 = P((u32)(G<s32>(0x805ABDF8) + 1900544));
    if ( mem<u32>(G<s32>(0x805ABDF8) + 1921636) )
    {
      v2 = 0;
    }
    else
    {
      a1 = P((u32)b_mess_busy_check());
      if ( a1 )
      {
        v2 = 0;
      }
      else
      {
        a1 = P((u32)b_damage_mess_busy_check());
        v2 = a1 == 0;
      }
    }
    if ( v2 )
    {
      mem<u32>(G<s32>(0x805ABDF8) + 1921536) = 0;
      Stream_FadeOut_Stereo(2500);
      t->child_done = 0;
      if ( t->at<u16>(168) == 6 )
        b_make_boss_out_task3(P(t));
      else
        b_make_boss_out_task(P(t));
      ++t->at<u8>(24);
    }
  }
  return;
}

// 800FDCDC battle_event_s10_09__FP7task_st
void battle_event_s10_09(task_st* t) {
    s32 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    s32 v5 = 0;

  v2 = (s8)t->at<u8>(24);
  result = G<s32>(0x805ABDF8) + 43896 * (mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 17) + 3);
  if ( (s8)v2 == 1 )
  {
    v5 = t->at<u32>(32) + 1;
    t->at<u32>(32) = P(v5);
    if ( v5 > 180 )
    {
      B_EM_SET_ANIM(P((u8*)result), 768, -3, 0);
      ++t->at<u8>(24);
    }
  }
  else if ( (s8)v2 >= 1 )
  {
    if ( v2 < 3 )
    {
      result = mem<u32>(result + 252);
      if ( mem<s16>(result + 12) > 180 )
      {
        mem<u32>(t) = reinterpret_cast<u32>(&battle_event_fin);
        t->at<u8>(24) = 0;
        return;
      }
    }
  }
  else if ( v2 >= 0 )
  {
    result = G<s32>(0x805ABDF8) + 1900544;
    if ( mem<u32>(G<s32>(0x805ABDF8) + 1921636) )
    {
      v4 = 0;
    }
    else
    {
      result = b_mess_busy_check();
      if ( result )
      {
        v4 = 0;
      }
      else
      {
        result = b_damage_mess_busy_check();
        v4 = result == 0;
      }
    }
    if ( v4 )
    {
      mem<u32>(G<s32>(0x805ABDF8) + 1921536) = 0;
      b_stream_start(393);
      Stream_FadeOut_Stereo(2500);
      t->at<u32>(32) = 0;
      ++t->at<u8>(24);
    }
  }
  return;
}

// 800FDE34 battle_event_s08_01__FP7task_st
void battle_event_s08_01(task_st* t) {
    s32 v2 = 0;
    s32 result = 0;
    s32 v4 = 0;
    s32 v5 = 0;

  v2 = (s8)t->at<u8>(24);
  result = 43896 * (mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 17) + 3);
  v4 = G<s32>(0x805ABDF8) + result;
  if ( (s8)v2 == 1 )
  {
    result = mem<u32>(v4 + 252);
    if ( mem<u16>(result + 18) )
    {
      mem<u32>(t) = reinterpret_cast<u32>(&battle_event_fin);
      t->at<u8>(24) = 0;
      return;
    }
  }
  else if ( (s8)v2 < 1 && v2 >= 0 )
  {
    result = G<s32>(0x805ABDF8) + 1900544;
    if ( mem<u32>(G<s32>(0x805ABDF8) + 1921636) )
    {
      v5 = 0;
    }
    else
    {
      result = b_mess_busy_check();
      if ( result )
      {
        v5 = 0;
      }
      else
      {
        result = b_damage_mess_busy_check();
        v5 = result == 0;
      }
    }
    if ( v5 )
    {
      mem<u32>(G<s32>(0x805ABDF8) + 1921536) = 0;
      B_EM_SET_ANIM(P((u8*)v4), 768, -3, 0);
      Stream_FadeOut_Stereo(2500);
      ++t->at<u8>(24);
    }
  }
  return;
}

// 800FDF58 battle_event_die__FP7task_st
void battle_event_die(task_st* t) {
    s8 v2 = 0;
    u32* v3 = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = mem<u8>(a1 + 24);
  v3 = P(mem<u32>(a1 + 12));
  if ( v2 == 2 )
  {
    if ( mem<u32>(a1 + 16) )
      mem<u8>(a1 + 24) = P(v2 + 1);
  }
  else if ( v2 >= 2 )
  {
    if ( v2 < 4 )
    {
      v5 = mem<u32>(a1 + 16);
      if ( v5 == 1 )
      {
        v6 = mem<s32>(gc<u8>(0x804A2068) + 4 * (0));
        std::memcpy(P(&g_frameCount), P(&G<u8>(0x80561880)), 0x1898);
        mem<s32>(gc<u8>(0x804A2068) + 4 * (0)) = P(v6);
        b_player_layout(P(t->at<u32>(56)));
        party_battle_built(t->at<s32>(56));  // port: fighters in battle
        gc_memset(P((s32)(gc<u8>(0x804A3830))), 0, 156);
        if ( (s32)++t->at<u32>(52) >= 99999 )
          t->at<u32>(52) = 99999;
        mem<u32>(t) = reinterpret_cast<u32>(&battle_core_init);
        return;
      }
      else
      {
        if ( v5 == 2 )
        {
          mem<u32>(v3 + (11)) = 11;
          mem<u32>(v3 + (12)) = -2;
        }
        else
        {
          mem<u32>(v3 + (11)) = 10;
          mem<u32>(v3 + (12)) = -1;
        }
        mem<u32>(v3 + (13)) = 0;
        mem<u32>(mem<u32>(a1 + 12) + 16) = 1;
        return kill_task(P(a1));
      }
    }
  }
  else if ( v2 )
  {
    if ( v2 >= 0 )
    {
      a1 = P((u32)(G<s32>(0x805ABDF8) + 1900544));
      if ( mem<u32>(G<s32>(0x805ABDF8) + 1921636) )
      {
        v4 = 0;
      }
      else
      {
        a1 = P((u32)b_mess_busy_check());
        if ( a1 )
        {
          v4 = 0;
        }
        else
        {
          a1 = P((u32)b_damage_mess_busy_check());
          v4 = a1 == 0;
        }
      }
      if ( v4 )
      {
        Stream_Stop_All();
        Se_Off_Grp(-1);
        t->child_done = 0;
        b_make_die_task(P(t));
        a1 = P((u32)(t->at<u8>(24) + 1));
        t->at<u8>(24) = P((u8)a1);
        t->at<u8>(25) = 0;
      }
    }
  }
  else
  {
    challenge_battle_lost();  // port: challenge runs (Ironman)
    b_mess_entry(-1, 0, 65, 1);
    ++t->at<u8>(24);
  }
  return;
}

// 800FE160 battle_event_result_fin__FP7task_st
void battle_event_result_fin(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 i = 0;
    s32 v11 = 0;
    s32 j = 0;
    s32 k = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    s32* v18 = nullptr;
    s32 v19 = 0;
    s32* v20 = nullptr;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = (s8)mem<u8>(a1 + 24);
  if ( v2 == 2 )
  {
    if ( !mem<u32>(a1 + 32) && mem<u16>(a1 + 168) != 6 )
    {
      v16 = mem<u32>(G<s32>(0x805ABDF8) + 616952);
      if ( v16 < 3 )
      {
        if ( b_life_check(v16) )
          b_stream_start(mem<s16>(gc<u8>(0x8031CB74) + 2 * (mem<s16>(G<s32>(0x805ABDF8) + 43896 * mem<u32>(G<s32>(0x805ABDF8) + 616952) + 2))));
      }
    }
    a1 = P(t->at<u32>(32));
    t->at<u32>(32) = P(a1 + 1);
    if ( t->at<s32>(32) > 120 )
    {
      ++t->at<u8>(24);
    }
  }
  else if ( v2 >= 2 )
  {
    if ( v2 < 4 )
    {
      b_make_exp_haibun();
      v17 = 100;
      v18 = P(&g_frameCount);
      v19 = mem<u8>(gc<u8>(0x804A3294));
      if ( mem<u8>(gc<u8>(0x804A3294)) > 0 )
      {
        do
        {
          v20 = P(&(&g_frameCount)[53 * mem<s8>(reinterpret_cast<u8*>(v18) + 4661)]);
          if ( mem<u16>(reinterpret_cast<u8*>(v20) + 3336) == 90 )
            v17 += mem<s32>(gc<u8>(0x803262A4));
          if ( mem<u16>(reinterpret_cast<u8*>(v20) + 3338) == 90 )
            v17 += mem<s32>(gc<u8>(0x803262A4));
          if ( hiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * mem<s8>(reinterpret_cast<u8*>(v18) + 4661) + 835))) == 90 )
            v17 += mem<s32>(gc<u8>(0x803262A4));
          if ( loword(mem<s32>(gc<u8>(0x804A2064) + 4 * (53 * mem<s8>(reinterpret_cast<u8*>(v18) + 4661) + 834))) == 90 )
            v17 += mem<s32>(gc<u8>(0x803262A4));
          v18 = P((s32*)((char*)v18 + 1));
          --v19;
        }
        while ( v19 );
      }
      mem<s32>(gc<u8>(0x804A383C)) = P(mem<s32>(gc<u8>(0x804A383C)) * v17 / 100);
      mem<u32>(t) = reinterpret_cast<u32>(&battle_event_fin);
      t->at<u8>(24) = 0;
      return;
    }
  }
  else if ( mem<u8>(a1 + 24) )
  {
    if ( v2 >= 0 )
    {
      mem<u32>(G<s32>(0x805ABDF8) + 1940936) = 0;
      v6 = mem<s16>(a1 + 168);
      if ( v6 == 6 )
      {
        G<s32>(0x805ABE08) = 63;
      }
      else
      {
        if ( v6 == 2 )
          b_stream_start(62);
        else
          b_stream_start(64);
        G<s32>(0x805ABE08) = -1;
      }
      v7 = 1;
      mem<u32>(G<s32>(0x805ABDF8) + 1921536) = 0;
      v8 = mem<u32>(G<s32>(0x805ABDF8) + 616944);
      if ( v8 || mem<u32>(G<s32>(0x805ABDF8) + 616948) )
      {
        if ( mem<s32>(G<s32>(0x805ABDF8) + 616952) >= 3 && v8 == 6 )
        {
          v7 = 0;
        }
        else
        {
          v9 = 0;
          for ( i = 0; i < 3; ++i )
          {
            if ( b_life_check(i) )
              ++v9;
          }
          if ( v9 >= 2 )
            v7 = 0;
        }
      }
      else
      {
        v7 = 0;
      }
      v11 = 0;
      for ( j = 0; j < 3; ++j )
      {
        if ( b_life_check(j) )
          ++v11;
      }
      if ( v11 == 1 )
        v7 = 1;
      if ( v7 )
      {
        for ( k = 0; k < 3; ++k )
        {
          if ( b_life_check(k) )
            break;
        }
        b_set_camera3(5, 2, 0, k);
      }
      else
      {
        b_set_camera3(7, 2, 0, 0);
      }
      v14 = 0;
      v15 = 0;
      do
      {
        if ( b_life_check(v14) )
        {
          mem<u16>(G<s32>(0x805ABDF8) + v15 + 14) = 1;
          mem<u32>(G<s32>(0x805ABDF8) + v15 + 552) &= 9u;
          mem<u16>(G<s32>(0x805ABDF8) + v15 + 6) = 3;
        }
        ++v14;
        v15 += 43896;
      }
      while ( v14 < 3 );
      mem<u16>(G<s32>(0x805ABDF8) + 131692) = 0;
      mem<u16>(G<s32>(0x805ABDF8) + 175588) = 0;
      mem<u16>(G<s32>(0x805ABDF8) + 219484) = 0;
      mem<u16>(G<s32>(0x805ABDF8) + 263380) = 0;
      t->at<u32>(32) = 0;
      ++t->at<u8>(24);
    }
  }
  else
  {
    a1 = P((u32)(G<s32>(0x805ABDF8) + 1900544));
    if ( mem<u32>(G<s32>(0x805ABDF8) + 1921636) )
    {
      v3 = 0;
    }
    else
    {
      a1 = P((u32)b_mess_busy_check());
      if ( a1 )
      {
        v3 = 0;
      }
      else
      {
        a1 = P((u32)b_damage_mess_busy_check());
        v3 = a1 == 0;
      }
    }
    if ( v3 )
    {
      v4 = 0;
      v5 = 0;
      do
      {
        if ( b_life_check(v4) && mem<u16>(G<s32>(0x805ABDF8) + v5 + 6) == 11 )
        {
          G<s32>(0x805ABE08) = 63;
          t->at<u8>(24) = 3;
          return;
        }
        ++v4;
        v5 += 43896;
      }
      while ( v4 < 3 );
      ++t->at<u8>(24);
    }
  }
  return;
}

// 800FE5E8 battle_event_fin__FP7task_st
void battle_event_fin(task_st* t) {
    u32* v2 = nullptr;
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
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32* v17 = nullptr;
    s32 v18 = 0;
    s32 v19 = 0;
    s32* v20 = nullptr;
    s32 v21 = 0;
    s32 v22 = 0;
    s32* v23 = nullptr;
    s32 v24 = 0;
    s32* v25 = nullptr;
    s32 i = 0;
    s32* v27 = nullptr;
    u32* v28 = nullptr;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = P(mem<u32>(a1 + 12));
  v3 = (s8)mem<u8>(a1 + 24);
  if ( v3 == 1 )
  {
    a1 = P((u32)check_fade());
    if ( !a1 )
    {
      v8 = 0;
      v9 = 0;
      do
      {
        v10 = G<s32>(0x805ABDF8) + v9;
        v11 = mem<s16>(G<s32>(0x805ABDF8) + v9 + 2);
        if ( (mem<u16>(G<s32>(0x805ABDF8) + v9) & 0x10) != 0 )
        {
          v12 = 0;
          if ( mem<u16>(v10 + 516) == 70 )
            v12 = mem<s32>(gc<u8>(0x80325C14));
          if ( mem<u16>(v10 + 518) == 70 )
            v12 += mem<s32>(gc<u8>(0x80325C14));
          if ( mem<u16>(v10 + 520) == 70 )
            v12 += mem<s32>(gc<u8>(0x80325C14));
          if ( mem<u16>(v10 + 522) == 70 )
            v12 += mem<s32>(gc<u8>(0x80325C14));
          if ( v12 )
            mem<u32>(v10 + 336) = P(mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * v11 + 791)) * v12 / 100);
          else
            mem<u32>(v10 + 336) = 1;
        }
        else if ( b_life_check(v8) && mem<u32>(G<s32>(0x805ABDF8) + v9 + 584) )
        {
          mem<u32>(G<s32>(0x805ABDF8) + v9 + 584) = 0;
          call_fn<void>(mem<u32>((gc<u8>(0x8032B8FC)) + 4 * (27 * v11 + 18)), G<s32>(0x805ABDF8) + v9);
        }
        ++v8;
        v9 += 43896;
      }
      while ( v8 < 3 );
      v13 = 0;
      v14 = 0;
      do
      {
        if ( b_life_check(v13) )
          b_fighter_to_player(v13, mem<s16>(G<s32>(0x805ABDF8) + v14 + 2));
        ++v13;
        v14 += 43896;
      }
      while ( v13 < 3 );
      v15 = G<s32>(0x805ABDF8);
      v16 = 0;
      v17 = P(&g_frameCount);
      while ( v16 < mem<u8>(gc<u8>(0x804A3294)) )
      {
        v18 = mem<s8>(reinterpret_cast<u8*>(v17) + 4661);
        v19 = v15 + 43896 * v18;
        v20 = P(&(&g_frameCount)[53 * v18]);
        mem<s32>(v20 + (789)) = P(mem<u32>(v19 + 307608));
        v21 = mem<s32>(v20 + (791));
        if ( v21 < mem<s32>(v20 + (789)) )
          mem<s32>(v20 + (789)) = P(v21);
        v17 = P((s32*)((char*)v17 + 1));
        ++v16;
        mem<u16>(reinterpret_cast<u8*>(v20) + 3350) = P(mem<u16>(v19 + 307824) & 9);
        mem<u16>(reinterpret_cast<u8*>(v20) + 3352) = P(mem<u32>(v19 + 307860));
      }
      v22 = 0;
      v23 = P(&g_frameCount);
      v24 = 0;
      do
      {
        if ( mem<u32>(G<s32>(0x805ABDF8) + v24 + 616992) )
        {
          ++mem<s32>(v23 + (1480));
          mem<s32>(v23 + (1480)) = P(b_max_counter_check(mem<s32>(v23 + (1480))));
        }
        ++v22;
        ++v23;
        v24 += 4;
      }
      while ( v22 < 7 );
      v25 = P(&g_frameCount);
      for ( i = 0; i < mem<u8>(gc<u8>(0x804A3294)); ++i )
      {
        v27 = P(&(&g_frameCount)[mem<s8>(reinterpret_cast<u8*>(v25) + 4661)]);
        v28 = P((u32*)((char*)(gc<u8>(0x804A379C)) + 4 * mem<s8>(reinterpret_cast<u8*>(v25) + 4661)));
        mem<s32>(v27 + (1487)) = P(100 * mem<s32>(v27 + (1480)) / mem<s32>(v27 + (1473)));
        if ( mem<s32>(v27 + (1487)) > 100 )
          mem<u32>(v28) = 100;
        v25 = P((s32*)((char*)v25 + 1));
      }
      Se_Off_Grp(-1);
      mem<u32>(t->at<u32>(12) + 16) = 1;
      ++t->at<u8>(24);
    }
  }
  else if ( v3 >= 1 )
  {
    if ( v3 < 3 )
      return kill_task(P(a1));
  }
  else if ( v3 >= 0 )
  {
    a1 = P((u32)(G<s32>(0x805ABDF8) + 1900544));
    if ( mem<u32>(G<s32>(0x805ABDF8) + 1921636) )
    {
      v4 = 0;
    }
    else
    {
      a1 = P((u32)b_mess_busy_check());
      if ( a1 )
      {
        v4 = 0;
      }
      else
      {
        a1 = P((u32)b_damage_mess_busy_check());
        v4 = a1 == 0;
      }
    }
    if ( v4 )
    {
      v5 = 0;
      v6 = 0;
      do
      {
        b_pl06_act_trg_lv_check(mem<s16>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + v6 + 20));
        ++v5;
        v6 += 2;
      }
      while ( v5 < 4 );
      mem<u32>(v2 + (11)) = P(t->at<u32>(40));
      mem<u32>(v2 + (12)) = P(t->at<u32>(44));
      v7 = t->at<s16>(168);
      if ( v7 == 2 || (u16)(v7 - 4) <= 1u || v7 == 6 )
      {
        if ( v7 != 6 )
          set_fade_out();
        mem<u32>(v2 + (13)) = 1;
      }
      else
      {
        set_fade_out();
        mem<u32>(v2 + (13)) = 0;
      }
      ++t->at<u8>(24);
    }
  }
  return;
}

// 800FEA00 battle_event_s05_789_hensin__FP7task_st
void battle_event_s05_789_hensin(task_st* t) {
    s32 v2 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  if ( !mem<u8>(a1 + 24) )
  {
    a1 = P((u32)(G<s32>(0x805ABDF8) + 1900544));
    if ( mem<u32>(G<s32>(0x805ABDF8) + 1921636) )
    {
      v2 = 0;
    }
    else
    {
      a1 = P((u32)b_mess_busy_check());
      if ( a1 )
      {
        v2 = 0;
      }
      else
      {
        a1 = P((u32)b_damage_mess_busy_check());
        v2 = a1 == 0;
      }
    }
    if ( v2 )
    {
      a1 = P((u32)(G<s32>(0x805ABDF8) + 589824));
      mem<u32>(G<s32>(0x805ABDF8) + 614544) = P(t->at<u32>(44));
      mem<u32>(t) = reinterpret_cast<u32>(&battle_tbl_init);
    }
  }
  return;
}

// 800FEAA4 battle_event_s04_02_hensin__FP7task_st
void battle_event_s04_02_hensin(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = (s8)mem<u8>(a1 + 24);
  if ( v2 == 2 )
  {
    mem<u16>(G<s32>(0x805ABDF8) + 175590) = 8;
    mem<u32>(G<s32>(0x805ABDF8) + 614568) = 1;
    a1 = P((u32)mem<u8>(a1 + 24));
    t->at<u8>(24) = P((u8)a1 + 1);
  }
  else if ( v2 >= 2 )
  {
    if ( v2 < 4 )
    {
      a1 = P((u32)(G<s32>(0x805ABDF8) + 196608));
      if ( !mem<u16>(G<s32>(0x805ABDF8) + 175584) )
      {
        mem<u32>(G<s32>(0x805ABDF8) + 614544) = P(t->at<u32>(44));
        a1 = P((u32)(G<s32>(0x805ABDF8) + 1900544));
        mem<u32>(G<s32>(0x805ABDF8) + 1921640) = 0;
        mem<u32>(t) = reinterpret_cast<u32>(&battle_tbl_init);
      }
    }
  }
  else if ( mem<u8>(a1 + 24) )
  {
    if ( v2 >= 0 && mem<u32>(G<s32>(0x805ABDF8) + 614696) == 1 )
    {
      mem<u32>(G<s32>(0x805ABDF8) + 614568) = 0;
      make_em18to19_disp_task(P(a1), 4);
      ++t->at<u8>(24);
    }
  }
  else
  {
    a1 = P((u32)(G<s32>(0x805ABDF8) + 1900544));
    if ( mem<u32>(G<s32>(0x805ABDF8) + 1921636) )
    {
      v3 = 0;
    }
    else
    {
      a1 = P((u32)b_mess_busy_check());
      if ( a1 )
      {
        v3 = 0;
      }
      else
      {
        a1 = P((u32)b_damage_mess_busy_check());
        v3 = a1 == 0;
      }
    }
    if ( v3 )
    {
      Stream_FadeOut_Stereo(2000);
      v4 = 3;
      v5 = 131688;
      do
      {
        if ( v4 != 4 && b_life_check(v4) )
          mem<u16>(G<s32>(0x805ABDF8) + v5 + 6) = 9;
        ++v4;
        v5 += 43896;
      }
      while ( v4 < 7 );
      ++t->at<u8>(24);
    }
  }
  return;
}

// 800FEC64 battle_event_kaiwa__FP7task_st
void battle_event_kaiwa(task_st* t) {
    s32 result = 0;
    s32 v3 = 0;

  result = G<s32>(0x805ABDF8) + 1900544;
  if ( mem<u32>(G<s32>(0x805ABDF8) + 1921636) )
  {
    v3 = 0;
  }
  else
  {
    result = b_mess_busy_check();
    if ( result )
    {
      v3 = 0;
    }
    else
    {
      result = b_damage_mess_busy_check();
      v3 = result == 0;
    }
  }
  if ( v3 )
  {
    mem<u32>(t) = reinterpret_cast<u32>(&battle_core);
    return;
  }
  return;
}

// 800FECE8 b_choice_event_check__FP12_BATTLE_WORKP14BATTLE_ACT_TBL
s32 b_choice_event_check(u8* a1, u8* a2) {
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s16 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 j = 0;
    s32 v19 = 0;
    s32 k = 0;
    char v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    s16 v24 = 0;
    s32 v25 = 0;
    s32 v26 = 0;
    s32 v27 = 0;
    s32 v28 = 0;
    s32 v29 = 0;
    s32 v30 = 0;
    s32 v31 = 0;
    s32 v32 = 0;
    s32 i = 0;
    s32 v34 = 0;
    s32 v35 = 0;
    s32 v36 = 0;
    s32 v37 = 0;
    s32 v38 = 0;
    s32* v39 = nullptr;
    s32 v40 = 0;
    s32 v41 = 0;
    s32 v42 = 0;
    s32 v43 = 0;
    s32 v44 = 0;
    s32 v45 = 0;
    s32 v46 = 0;
    u32 v47 = 0;
    s32 v48 = 0;
    u32 v49 = 0;
    s32 v50 = 0;
    s32 v51 = 0;
    s32 v52 = 0;

  v3 = mem<u32>(a2);
  if ( v3 == 6 )
  {
    if ( at<u32>(a2, 4) != 3 )
      return 0;
    for ( i = 3; i < 7; ++i )
    {
      if ( b_life_check(i) )
        return 0;
    }
    return 1;
  }
  if ( v3 >= 6 )
  {
    if ( v3 >= 15 )
      return 0;
    if ( v3 < 8 )
    {
      v34 = at<u32>(a2, 4);
      switch ( v34 )
      {
        case 4:
          if ( mem<u32>(G<s32>(0x805ABDF8) + 1921640) >= at<u32>(a2, 8) )
            return 1;
          break;
        case 7:
          if ( mem<u32>(G<s32>(0x805ABDF8) + 1921644) >= (u32)(60 * at<u32>(a2, 8)) )
            return 1;
          break;
        case 8:
          if ( mem<u32>(G<s32>(0x805ABDF8) + 1921648) >= (u32)(60 * at<u32>(a2, 8)) )
            return 1;
          break;
        case 9:
          v35 = at<u32>(a2, 8);
          if ( v35 == 5 )
          {
            v36 = mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 17);
            if ( v36 != -1 && mem<u32>(G<s32>(0x805ABDF8) + 614884) == v36 + 3 )
              return 1;
          }
          else if ( v35 >= 5 )
          {
            if ( v35 < 14 )
            {
              if ( v35 >= 7 )
              {
                v37 = mem<u32>(G<s32>(0x805ABDF8) + 614884);
                if ( v37 >= 3 )
                  return 0;
                if ( v35 - 7 == mem<s16>(G<s32>(0x805ABDF8) + 43896 * v37 + 2) )
                  return 1;
              }
              else if ( mem<s32>(G<s32>(0x805ABDF8) + 614884) >= 3 )
              {
                return 1;
              }
            }
          }
          else if ( v35 >= 4 )
          {
            if ( mem<s32>(G<s32>(0x805ABDF8) + 614884) < 3 )
              return 1;
          }
          else if ( v35 >= 1 && mem<u32>(G<s32>(0x805ABDF8) + 614884) == v35 - 1 )
          {
            return 1;
          }
          break;
      }
      return 0;
    }
    v38 = v3 - 8;
    v39 = P(&g_frameCount);
    v40 = G<s32>(0x805ABDF8);
    v41 = 0;
    v42 = mem<u8>(gc<u8>(0x804A3294));
    if ( mem<u8>(gc<u8>(0x804A3294)) <= 0 )
      return 0;
    while ( 1 )
    {
      if ( mem<s8>(reinterpret_cast<u8*>(v39) + 4661) != v38 )
        goto LABEL_161;
      if ( v41 >= 3 )
        return 0;
      v43 = at<u32>(a2, 4);
      if ( v43 == 1 )
      {
        v44 = at<u32>(a2, 8);
        v45 = mem<u32>(v40 + 344);
        v46 = mem<u32>(v40 + 336);
        if ( v44 >= 11 )
        {
          v49 = (s32)((u64)(1717986919LL * v45 * (v44 - 10)) >> 32) >> 2;
          if ( v46 < (s32)(v49 + (v49 >> 31)) )
            goto LABEL_136;
          v48 = 1;
        }
        else
        {
          v47 = (s32)((u64)(1717986919LL * v45 * v44) >> 32) >> 2;
          if ( v46 <= (s32)(v47 + (v47 >> 31)) )
          {
            v48 = 1;
            goto LABEL_137;
          }
LABEL_136:
          v48 = 0;
        }
LABEL_137:
        if ( v48 )
          return 1;
        goto LABEL_161;
      }
      if ( v43 == 2 )
        break;
      if ( v43 == 3 && (mem<u16>(v40) & 0x10) != 0 )
        return 1;
LABEL_161:
      ++v41;
      v40 += 43896;
      v39 = P((s32*)((char*)v39 + 1));
      if ( !--v42 )
        return 0;
    }
    v50 = at<u32>(a2, 8);
    v51 = mem<u32>(v40 + 552);
    if ( v50 == 3 )
    {
      if ( (v51 & 4) != 0 )
      {
        v52 = 1;
        goto LABEL_156;
      }
    }
    else if ( v50 >= 3 )
    {
      if ( v50 < 5 && (mem<u16>(v40) & 0x10) != 0 )
      {
        v52 = 1;
        goto LABEL_156;
      }
    }
    else if ( v50 == 1 )
    {
      if ( (v51 & 1) != 0 )
      {
        v52 = 1;
        goto LABEL_156;
      }
    }
    else if ( v50 >= 1 && (v51 & 2) != 0 )
    {
      v52 = 1;
      goto LABEL_156;
    }
    v52 = 0;
LABEL_156:
    if ( v52 )
      return 1;
    goto LABEL_161;
  }
  if ( v3 != 4 )
  {
    if ( v3 < 4 )
    {
      if ( v3 >= 1 )
      {
        v4 = v3 - 1;
        if ( b_life_check(v3 - 1) )
        {
          v5 = at<u32>(a2, 4);
          if ( v5 == 1 )
          {
            v6 = at<u32>(a2, 8);
            v7 = G<s32>(0x805ABDF8) + 43896 * v4;
            v8 = mem<u32>(v7 + 344);
            v9 = mem<u32>(v7 + 336);
            if ( v6 >= 11 )
            {
              if ( v9 >= v8 * (v6 - 10) / 10 )
              {
                v10 = 1;
                return v10 != 0;
              }
            }
            else if ( v9 <= v8 * v6 / 10 )
            {
              v10 = 1;
              return v10 != 0;
            }
            v10 = 0;
            return v10 != 0;
          }
          if ( v5 == 2 )
          {
            v12 = at<u32>(a2, 8);
            v13 = G<s32>(0x805ABDF8) + 43896 * v4;
            v14 = mem<u16>(v13);
            v15 = mem<u32>(v13 + 552);
            if ( v12 == 3 )
            {
              if ( (v15 & 4) != 0 )
              {
                v16 = 1;
                goto LABEL_37;
              }
            }
            else if ( v12 >= 3 )
            {
              if ( v12 < 5 && (v14 & 0x10) != 0 )
              {
                v16 = 1;
                goto LABEL_37;
              }
            }
            else if ( v12 == 1 )
            {
              if ( (v15 & 1) != 0 )
              {
                v16 = 1;
                goto LABEL_37;
              }
            }
            else if ( v12 >= 1 && (v15 & 2) != 0 )
            {
              v16 = 1;
              goto LABEL_37;
            }
            v16 = 0;
LABEL_37:
            if ( v16 )
              return 1;
          }
        }
      }
      return 0;
    }
    v21 = mem<u8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 17);
    if ( v21 == -1 )
      return 0;
    v22 = v21 + 3;
    v23 = 43896 * v22;
    v24 = mem<u16>(G<s32>(0x805ABDF8) + 43896 * v22);
    if ( !v24 )
      return 0;
    v25 = at<u32>(a2, 4);
    if ( v25 == 1 )
    {
      v26 = at<u32>(a2, 8);
      v27 = mem<u32>(G<s32>(0x805ABDF8) + v23 + 344);
      v28 = mem<u32>(G<s32>(0x805ABDF8) + v23 + 336);
      if ( v26 >= 11 )
      {
        if ( v28 >= v27 * (v26 - 10) / 10 )
        {
          v29 = 1;
          return v29 != 0;
        }
      }
      else if ( v28 <= v27 * v26 / 10 )
      {
        v29 = 1;
        return v29 != 0;
      }
      v29 = 0;
      return v29 != 0;
    }
    if ( v25 != 2 )
    {
      if ( v25 == 3 )
      {
        if ( b_boss_die_check(v22) )
          return 1;
      }
      else if ( v25 == 10 && mem<u32>(G<s32>(0x805ABDF8) + v23 + 56) <= at<u32>(a2, 8) )
      {
        return 1;
      }
      return 0;
    }
    v30 = at<u32>(a2, 8);
    v31 = mem<u32>(G<s32>(0x805ABDF8) + v23 + 552);
    if ( v30 == 3 )
    {
      if ( (v31 & 4) != 0 )
      {
        v32 = 1;
        return v32 != 0;
      }
    }
    else if ( v30 >= 3 )
    {
      if ( v30 < 5 && (v24 & 0x10) != 0 )
      {
        v32 = 1;
        return v32 != 0;
      }
    }
    else if ( v30 == 1 )
    {
      if ( (v31 & 1) != 0 )
      {
        v32 = 1;
        return v32 != 0;
      }
    }
    else if ( v30 >= 1 && (v31 & 2) != 0 )
    {
      v32 = 1;
      return v32 != 0;
    }
    v32 = 0;
    return v32 != 0;
  }
  v17 = at<u32>(a2, 4);
  if ( v17 == 3 )
  {
    for ( j = 0; j < 3; ++j )
    {
      if ( b_life_check(j) )
        return 0;
    }
    return 1;
  }
  else
  {
    if ( v17 != 6 )
      return 0;
    v19 = 0;
    for ( k = 0; !b_life_check(v19) || mem<u16>(G<s32>(0x805ABDF8) + k + 6) != 11; k += 43896 )
    {
      if ( ++v19 >= 3 )
        return 0;
    }
    return 1;
  }
}

// 800FF44C b_set_navi_cockpit__FP12_BATTLE_WORKP11BTL_FIGHTER
s32 b_set_navi_cockpit(u8* a1, u8* a2) {
    s32 v2 = 0;
    s32 v3 = 0;

  v2 = at<s16>(a2, 42842);
  if ( (v2 & 0x8000u) != 0 )
  {
    at<u16>(a2, 42868) = -1;
    at<u16>(a2, 42882) = -1;
  }
  else
  {
    at<u16>(a2, 42868) = P(mem<s16>(gc<u8>(0x80343868) + 2 * (18 * v2 + 15)));
    at<u16>(a2, 42882) = P(at<u16>(a2, 42842));
  }
  v3 = at<s16>(a2, 42844);
  if ( (v3 & 0x8000u) != 0 )
  {
    at<u16>(a2, 42870) = -1;
    at<u16>(a2, 42884) = -1;
  }
  else
  {
    at<u16>(a2, 42870) = P(mem<s16>(gc<u8>(0x80343868) + 2 * (18 * v3 + 15)));
    at<u16>(a2, 42884) = P(at<u16>(a2, 42844));
  }
  if ( at<u32>(a1, 208) )
    at<u16>(a2, 42872) = P((s32)(at<u32>(a2, 42824)) >= at<s16>(a2, 42868));
  else
    at<u16>(a2, 42872) = 0;
  if ( at<u32>(a1, 212) )
    at<u16>(a2, 42874) = P((s32)(at<u32>(a2, 42824)) >= at<s16>(a2, 42870));
  else
    at<u16>(a2, 42874) = 0;
  if ( at<u32>(a1, 224) )
    at<u16>(a2, 42876) = 1;
  else
    at<u16>(a2, 42876) = 0;
  if ( at<u32>(a1, 216) && !at<u16>(a1, 154) )
  {
    at<u16>(a2, 42880) = 1;
    return (s32)(a2 + 0x10000);
  }
  else
  {
    at<u16>(a2, 42880) = 0;
    return (s32)(a2 + 0x10000);
  }
}

// 800FF59C b_xorder_init__Fv
s32 b_xorder_init() {
    s32 v0 = 0;
    s32 v1 = 0;
    s32 v2 = 0;
    s32 result = 0;

  v0 = 0;
  v1 = 0;
  v2 = 0;
  mem<u8>(G<s32>(0x805ABDF8) + 1921560) = P(mem<u32>(G<s32>(0x805ABDF8) + 614944));
  mem<u8>(G<s32>(0x805ABDF8) + 1921568) = P(mem<u32>(G<s32>(0x805ABDF8) + 614944));
  mem<u8>(G<s32>(0x805ABDF8) + 1921561) = P(mem<u32>(G<s32>(0x805ABDF8) + 614948));
  mem<u8>(G<s32>(0x805ABDF8) + 1921569) = P(mem<u32>(G<s32>(0x805ABDF8) + 614948));
  mem<u8>(G<s32>(0x805ABDF8) + 1921562) = P(mem<u32>(G<s32>(0x805ABDF8) + 614952));
  mem<u8>(G<s32>(0x805ABDF8) + 1921570) = P(mem<u32>(G<s32>(0x805ABDF8) + 614952));
  mem<u8>(G<s32>(0x805ABDF8) + 1921563) = P(mem<u32>(G<s32>(0x805ABDF8) + 614956));
  mem<u8>(G<s32>(0x805ABDF8) + 1921571) = P(mem<u32>(G<s32>(0x805ABDF8) + 614956));
  mem<u8>(G<s32>(0x805ABDF8) + 1921564) = P(mem<u32>(G<s32>(0x805ABDF8) + 614960));
  mem<u8>(G<s32>(0x805ABDF8) + 1921572) = P(mem<u32>(G<s32>(0x805ABDF8) + 614960));
  mem<u8>(G<s32>(0x805ABDF8) + 1921565) = P(mem<u32>(G<s32>(0x805ABDF8) + 614964));
  mem<u8>(G<s32>(0x805ABDF8) + 1921573) = P(mem<u32>(G<s32>(0x805ABDF8) + 614964));
  mem<u8>(G<s32>(0x805ABDF8) + 1921566) = P(mem<u32>(G<s32>(0x805ABDF8) + 614968));
  mem<u8>(G<s32>(0x805ABDF8) + 1921574) = P(mem<u32>(G<s32>(0x805ABDF8) + 614968));
  mem<u8>(G<s32>(0x805ABDF8) + 1921567) = P(mem<u32>(G<s32>(0x805ABDF8) + 614972));
  mem<u8>(G<s32>(0x805ABDF8) + 1921575) = P(mem<u32>(G<s32>(0x805ABDF8) + 614972));
  do
  {
    if ( b_life_check(v0) )
    {
      if ( !mem<u32>(G<s32>(0x805ABDF8) + 1921632) )
      {
        if ( mem<u32>(G<s32>(0x805ABDF8) + v1 + 320) )
          mem<u16>(G<s32>(0x805ABDF8) + v2 + 1921576) = P(100 * mem<u32>(G<s32>(0x805ABDF8) + v1 + 336) / mem<u32>(G<s32>(0x805ABDF8) + v1 + 344));
        else
          mem<u16>(G<s32>(0x805ABDF8) + v2 + 1921576) = 100;
      }
    }
    else
    {
      if ( !mem<u32>(G<s32>(0x805ABDF8) + 1921632) )
      {
        if ( mem<u32>(G<s32>(0x805ABDF8) + v1 + 320) )
          mem<u16>(G<s32>(0x805ABDF8) + v2 + 1921576) = P(100 * mem<u32>(G<s32>(0x805ABDF8) + v1 + 336) / mem<u32>(G<s32>(0x805ABDF8) + v1 + 344));
        else
          mem<u16>(G<s32>(0x805ABDF8) + v2 + 1921576) = 100;
      }
      mem<u16>(G<s32>(0x805ABDF8) + v2 + 1921590) = 2;
    }
    result = G<s32>(0x805ABDF8);
    if ( mem<s16>(G<s32>(0x805ABDF8) + v2 + 1921576) > 100 )
      mem<u16>(G<s32>(0x805ABDF8) + v2 + 1921576) = 100;
    ++v0;
    v2 += 2;
    v1 += 43896;
  }
  while ( v0 < 7 );
  return result;
}

// 800FF824 b_set_def_speed_reel__Fv
s32 b_set_def_speed_reel() {
    s32 result = 0;

  mem<u32>(G<s32>(0x805ABDF8) + 614944) = P(mem<u32>(G<s32>(0x805ABDF8) + 614880));
  mem<u32>(G<s32>(0x805ABDF8) + 614948) = P(mem<u32>(G<s32>(0x805ABDF8) + 614884));
  mem<u32>(G<s32>(0x805ABDF8) + 614952) = P(mem<u32>(G<s32>(0x805ABDF8) + 614888));
  mem<u32>(G<s32>(0x805ABDF8) + 614956) = P(mem<u32>(G<s32>(0x805ABDF8) + 614892));
  mem<u32>(G<s32>(0x805ABDF8) + 614960) = P(mem<u32>(G<s32>(0x805ABDF8) + 614896));
  mem<u32>(G<s32>(0x805ABDF8) + 614964) = P(mem<u32>(G<s32>(0x805ABDF8) + 614900));
  mem<u32>(G<s32>(0x805ABDF8) + 614968) = P(mem<u32>(G<s32>(0x805ABDF8) + 614904));
  result = G<s32>(0x805ABDF8) + 589824;
  mem<u32>(G<s32>(0x805ABDF8) + 614972) = P(mem<u32>(G<s32>(0x805ABDF8) + 614908));
  return result;
}

// 800FF8A8 make_speed_reel_chg__Fi
s32 make_speed_reel_chg(s32 a1) {
    alignas(8) u8 frame_[112] = {};  // original stack layout
    u32 (&v31)[7] = *reinterpret_cast<u32 (*)[7]>(frame_ + 8);
    u8 (&v32)[32] = *reinterpret_cast<u8 (*)[32]>(frame_ + 36);
    s32 v1 = 0;
    s32 v3 = 0;
    u32* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32* v11 = nullptr;
    s32* v12 = nullptr;
    s32 i = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 result = 0;
    s32 j = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    s32 v25 = 0;
    u32 v26 = 0;
    s32 v27 = 0;
    u32 v28 = 0;
    s32 v29 = 0;
    u32 v30 = 0;

  v1 = 0;
  v3 = 0;
  v4 = P(v31);
  mem<u32>(G<s32>(0x805ABDF8) + 614912) = 9999999;
  mem<u32>(G<s32>(0x805ABDF8) + 614916) = 9999999;
  mem<u32>(G<s32>(0x805ABDF8) + 614920) = 9999999;
  mem<u32>(G<s32>(0x805ABDF8) + 614924) = 9999999;
  mem<u32>(G<s32>(0x805ABDF8) + 614928) = 9999999;
  mem<u32>(G<s32>(0x805ABDF8) + 614932) = 9999999;
  mem<u32>(G<s32>(0x805ABDF8) + 614936) = 9999999;
  mem<u32>(G<s32>(0x805ABDF8) + 614940) = 9999999;
  v5 = mem<u32>(G<s32>(0x805ABDF8) + 614880);
  v6 = mem<u32>(G<s32>(0x805ABDF8) + 43896 * v5 + 280);
  do
  {
    if ( !b_life_check(v1) || (mem<u32>(G<s32>(0x805ABDF8) + v3 + 552) & 4) != 0 )
      mem<u32>(v4) = -1;
    else
      mem<u32>(v4) = P(mem<s16>(G<s32>(0x805ABDF8) + v3 + 316));
    ++v1;
    ++v4;
    v3 += 43896;
  }
  while ( v1 < 7 );
  v7 = 0;
  v8 = 0;
  v9 = 0;
  v10 = 11;
  do
  {
    if ( v7 == v31[0] )
    {
      mem<u32>(&v32[v9]) = 0;
      ++v8;
      v9 += 4;
    }
    if ( v7 == v31[1] )
    {
      mem<u32>(&v32[v9]) = 1;
      ++v8;
      v9 += 4;
    }
    if ( v7 == v31[2] )
    {
      mem<u32>(&v32[v9]) = 2;
      ++v8;
      v9 += 4;
    }
    if ( v7 == v31[3] )
    {
      mem<u32>(&v32[v9]) = 3;
      ++v8;
      v9 += 4;
    }
    if ( v7 == v31[4] )
    {
      mem<u32>(&v32[v9]) = 4;
      ++v8;
      v9 += 4;
    }
    if ( v7 == v31[5] )
    {
      mem<u32>(&v32[v9]) = 5;
      ++v8;
      v9 += 4;
    }
    if ( v7 == v31[6] )
    {
      mem<u32>(&v32[v9]) = 6;
      ++v8;
      v9 += 4;
    }
    ++v7;
    --v10;
  }
  while ( v10 );
  v11 = P((s32*)v32);
  v12 = P((s32*)v32);
  for ( i = 0; i < v8; ++i )
  {
    v14 = mem<s32>(v12);
    v15 = G<s32>(0x805ABDF8) + 43896 * mem<s32>(v12);
    v16 = mem<u32>(v15 + 312);
    mem<u32>(v15 + 312) = P(b_get_base_time(P((u8*)v15)));
    if ( v14 == v5 )
    {
      b_speed_set(a1, P((u8*)v15));
    }
    else
    {
      mem<u32>(v15 + 280) += mem<u32>(v15 + 312) - v16;
      if ( (s32)(mem<u32>(v15 + 280)) <= v6 )
        mem<u32>(v15 + 280) = P(v6 + 1);
      b_speed_set(20, P((u8*)v15));
    }
    ++v12;
  }
  result = 0x10000;
  for ( j = 0; j < v8; ++j )
  {
    v19 = mem<s32>(v11);
    v20 = 0;
    result = 0;
    v21 = 43896 * mem<s32>(v11);
    do
    {
      v22 = G<s32>(0x805ABDF8);
      v23 = 0;
      v24 = mem<u32>(v21 + G<s32>(0x805ABDF8) + result + 280);
      v25 = 8;
      while ( (s32)(mem<u32>(v22 + 614912)) <= v24 )
      {
        v22 += 4;
        ++v23;
        if ( !--v25 )
          goto LABEL_43;
      }
      v26 = 7 - v23;
      v27 = 28;
      if ( v23 < 7 )
      {
        v28 = v26 >> 2;
        if ( !(v26 >> 2) )
          goto LABEL_39;
        do
        {
          mem<u32>(G<s32>(0x805ABDF8) + v27 + 614880) = P(mem<u32>(G<s32>(0x805ABDF8) + v27 + 614876));
          mem<u32>(G<s32>(0x805ABDF8) + v27 + 614912) = P(mem<u32>(G<s32>(0x805ABDF8) + v27 + 614908));
          v29 = v27 - 4;
          mem<u32>(G<s32>(0x805ABDF8) + v29 + 614880) = P(mem<u32>(G<s32>(0x805ABDF8) + v29 + 614876));
          mem<u32>(G<s32>(0x805ABDF8) + v29 + 614912) = P(mem<u32>(G<s32>(0x805ABDF8) + v29 + 614908));
          v29 -= 4;
          mem<u32>(G<s32>(0x805ABDF8) + v29 + 614880) = P(mem<u32>(G<s32>(0x805ABDF8) + v29 + 614876));
          mem<u32>(G<s32>(0x805ABDF8) + v29 + 614912) = P(mem<u32>(G<s32>(0x805ABDF8) + v29 + 614908));
          v29 -= 4;
          mem<u32>(G<s32>(0x805ABDF8) + v29 + 614880) = P(mem<u32>(G<s32>(0x805ABDF8) + v29 + 614876));
          mem<u32>(G<s32>(0x805ABDF8) + v29 + 614912) = P(mem<u32>(G<s32>(0x805ABDF8) + v29 + 614908));
          v27 = v29 - 4;
          --v28;
        }
        while ( v28 );
        v26 &= 3u;
        if ( v26 )
        {
LABEL_39:
          v30 = v26;
          do
          {
            mem<u32>(G<s32>(0x805ABDF8) + v27 + 614880) = P(mem<u32>(G<s32>(0x805ABDF8) + v27 + 614876));
            mem<u32>(G<s32>(0x805ABDF8) + v27 + 614912) = P(mem<u32>(G<s32>(0x805ABDF8) + v27 + 614908));
            v27 -= 4;
            --v30;
          }
          while ( v30 );
        }
      }
      mem<u32>(G<s32>(0x805ABDF8) + 4 * v23 + 614880) = P(v19);
      mem<u32>(G<s32>(0x805ABDF8) + 4 * v23 + 614912) = P(v24);
LABEL_43:
      ++v20;
      result += 4;
    }
    while ( v20 < 8 );
    ++v11;
  }
  return result;
}

// 800FFCDC make_speed_reel__Fi
s32 make_speed_reel(s32 a1) {
    alignas(8) u8 frame_[144] = {};  // original stack layout
    u32 (&v36)[7] = *reinterpret_cast<u32 (*)[7]>(frame_ + 8);
    u32 (&v37)[7] = *reinterpret_cast<u32 (*)[7]>(frame_ + 36);
    s32& v38 = *reinterpret_cast<s32*>(frame_ + 64);
    char& v39 = *reinterpret_cast<char*>(frame_ + 68);
    u8 (&v40)[28] = *reinterpret_cast<u8 (*)[28]>(frame_ + 92);
    s32 v1 = 0;
    s32 v3 = 0;
    u32* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32* v10 = nullptr;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    u32* v16 = nullptr;
    s32 v17 = 0;
    s32 result = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    s32* v21 = nullptr;
    s32 i = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    s32 v25 = 0;
    s32 v26 = 0;
    s32 v27 = 0;
    s32 v28 = 0;
    s32 v29 = 0;
    s32 v30 = 0;
    u32 v31 = 0;
    s32 v32 = 0;
    u32 v33 = 0;
    s32 v34 = 0;
    u32 v35 = 0;

  v1 = 0;
  v3 = 0;
  v4 = P(v36);
  mem<u32>(G<s32>(0x805ABDF8) + 614912) = 9999999;
  mem<u32>(G<s32>(0x805ABDF8) + 614916) = 9999999;
  mem<u32>(G<s32>(0x805ABDF8) + 614920) = 9999999;
  mem<u32>(G<s32>(0x805ABDF8) + 614924) = 9999999;
  mem<u32>(G<s32>(0x805ABDF8) + 614928) = 9999999;
  mem<u32>(G<s32>(0x805ABDF8) + 614932) = 9999999;
  mem<u32>(G<s32>(0x805ABDF8) + 614936) = 9999999;
  mem<u32>(G<s32>(0x805ABDF8) + 614940) = 9999999;
  do
  {
    if ( !b_life_check(v1) || (mem<u32>(G<s32>(0x805ABDF8) + v3 + 552) & 4) != 0 )
      mem<u32>(v4) = -1;
    else
      mem<u32>(v4) = P(mem<s16>(G<s32>(0x805ABDF8) + v3 + 316));
    ++v1;
    ++v4;
    v3 += 43896;
  }
  while ( v1 < 7 );
  v5 = 0;
  v6 = 0;
  v7 = 0;
  v8 = 11;
  do
  {
    if ( v5 == v36[0] )
    {
      mem<s32>((char*)&v38 + v7) = 0;
      ++v6;
      v7 += 4;
    }
    if ( v5 == v36[1] )
    {
      mem<s32>((char*)&v38 + v7) = 1;
      ++v6;
      v7 += 4;
    }
    if ( v5 == v36[2] )
    {
      mem<s32>((char*)&v38 + v7) = 2;
      ++v6;
      v7 += 4;
    }
    if ( v5 == v36[3] )
    {
      mem<s32>((char*)&v38 + v7) = 3;
      ++v6;
      v7 += 4;
    }
    if ( v5 == v36[4] )
    {
      mem<s32>((char*)&v38 + v7) = 4;
      ++v6;
      v7 += 4;
    }
    if ( v5 == v36[5] )
    {
      mem<s32>((char*)&v38 + v7) = 5;
      ++v6;
      v7 += 4;
    }
    if ( v5 == v36[6] )
    {
      mem<s32>((char*)&v38 + v7) = 6;
      ++v6;
      v7 += 4;
    }
    ++v5;
    --v8;
  }
  while ( v8 );
  v9 = v38;
  v10 = P((s32*)&v39);
  v11 = mem<u32>(G<s32>(0x805ABDF8) + 43896 * v38 + 280);
  v12 = v6 - 1;
  if ( v6 > 1 )
  {
    do
    {
      v13 = 43896 * mem<s32>(v10);
      if ( v11 > (s32)(mem<u32>(G<s32>(0x805ABDF8) + v13 + 280)) )
      {
        v9 = mem<s32>(v10);
        v11 = mem<u32>(G<s32>(0x805ABDF8) + v13 + 280);
      }
      ++v10;
      --v12;
    }
    while ( v12 );
  }
  b_speed_set(a1, P((u8*)(G<s32>(0x805ABDF8) + 43896 * v9)));
  v14 = 0;
  v15 = 0;
  v16 = P(v37);
  do
  {
    if ( !b_life_check(v14) || (mem<u32>(G<s32>(0x805ABDF8) + v15 + 552) & 4) != 0 )
      mem<u32>(v16) = -1;
    else
      mem<u32>(v16) = P(mem<s16>(G<s32>(0x805ABDF8) + v15 + 316));
    ++v14;
    ++v16;
    v15 += 43896;
  }
  while ( v14 < 7 );
  v17 = 0;
  result = 0;
  v19 = 0;
  v20 = 11;
  do
  {
    if ( v17 == v37[0] )
    {
      mem<u32>(&v40[v19]) = 0;
      ++result;
      v19 += 4;
    }
    if ( v17 == v37[1] )
    {
      mem<u32>(&v40[v19]) = 1;
      ++result;
      v19 += 4;
    }
    if ( v17 == v37[2] )
    {
      mem<u32>(&v40[v19]) = 2;
      ++result;
      v19 += 4;
    }
    if ( v17 == v37[3] )
    {
      mem<u32>(&v40[v19]) = 3;
      ++result;
      v19 += 4;
    }
    if ( v17 == v37[4] )
    {
      mem<u32>(&v40[v19]) = 4;
      ++result;
      v19 += 4;
    }
    if ( v17 == v37[5] )
    {
      mem<u32>(&v40[v19]) = 5;
      ++result;
      v19 += 4;
    }
    if ( v17 == v37[6] )
    {
      mem<u32>(&v40[v19]) = 6;
      ++result;
      v19 += 4;
    }
    ++v17;
    --v20;
  }
  while ( v20 );
  v21 = P((s32*)v40);
  for ( i = 0; i < result; ++i )
  {
    v23 = mem<s32>(v21);
    v24 = 0;
    v25 = 0;
    v26 = 43896 * mem<s32>(v21);
    do
    {
      v27 = G<s32>(0x805ABDF8);
      v28 = 0;
      v29 = mem<u32>(v26 + G<s32>(0x805ABDF8) + v25 + 280);
      v30 = 8;
      while ( (s32)(mem<u32>(v27 + 614912)) <= v29 )
      {
        v27 += 4;
        ++v28;
        if ( !--v30 )
          goto LABEL_61;
      }
      v31 = 7 - v28;
      v32 = 28;
      if ( v28 < 7 )
      {
        v33 = v31 >> 2;
        if ( !(v31 >> 2) )
          goto LABEL_57;
        do
        {
          mem<u32>(G<s32>(0x805ABDF8) + v32 + 614880) = P(mem<u32>(G<s32>(0x805ABDF8) + v32 + 614876));
          mem<u32>(G<s32>(0x805ABDF8) + v32 + 614912) = P(mem<u32>(G<s32>(0x805ABDF8) + v32 + 614908));
          v34 = v32 - 4;
          mem<u32>(G<s32>(0x805ABDF8) + v34 + 614880) = P(mem<u32>(G<s32>(0x805ABDF8) + v34 + 614876));
          mem<u32>(G<s32>(0x805ABDF8) + v34 + 614912) = P(mem<u32>(G<s32>(0x805ABDF8) + v34 + 614908));
          v34 -= 4;
          mem<u32>(G<s32>(0x805ABDF8) + v34 + 614880) = P(mem<u32>(G<s32>(0x805ABDF8) + v34 + 614876));
          mem<u32>(G<s32>(0x805ABDF8) + v34 + 614912) = P(mem<u32>(G<s32>(0x805ABDF8) + v34 + 614908));
          v34 -= 4;
          mem<u32>(G<s32>(0x805ABDF8) + v34 + 614880) = P(mem<u32>(G<s32>(0x805ABDF8) + v34 + 614876));
          mem<u32>(G<s32>(0x805ABDF8) + v34 + 614912) = P(mem<u32>(G<s32>(0x805ABDF8) + v34 + 614908));
          v32 = v34 - 4;
          --v33;
        }
        while ( v33 );
        v31 &= 3u;
        if ( v31 )
        {
LABEL_57:
          v35 = v31;
          do
          {
            mem<u32>(G<s32>(0x805ABDF8) + v32 + 614880) = P(mem<u32>(G<s32>(0x805ABDF8) + v32 + 614876));
            mem<u32>(G<s32>(0x805ABDF8) + v32 + 614912) = P(mem<u32>(G<s32>(0x805ABDF8) + v32 + 614908));
            v32 -= 4;
            --v35;
          }
          while ( v35 );
        }
      }
      mem<u32>(G<s32>(0x805ABDF8) + 4 * v28 + 614880) = P(v23);
      mem<u32>(G<s32>(0x805ABDF8) + 4 * v28 + 614912) = P(v29);
LABEL_61:
      ++v24;
      v25 += 4;
    }
    while ( v24 < 8 );
    ++v21;
  }
  return result;
}

// 80100214 b_player_layout__Fi
s32 b_player_layout(s32 a1) {
    const WholeParty wholeParty;  // port: Solo battles, the fighter alone
    alignas(8) u8 frame_[32] = {};  // original stack layout
    u16 (&v21)[8] = *reinterpret_cast<u16 (*)[8]>(frame_ + 8);
    u32 v1 = 0;
    char* v2 = nullptr;
    s32 i = 0;
    s32 v4 = 0;
    u16* v5 = nullptr;
    u16* v6 = nullptr;
    s32 v7 = 0;
    char v8 = 0;
    s32* v9 = nullptr;
    s32 v10 = 0;
    s32 v11 = 0;
    s16* v12 = nullptr;
    s32 j = 0;
    s32 v14 = 0;
    s32* v15 = nullptr;
    s32 v16 = 0;
    char* v17 = nullptr;
    s16 v18 = 0;
    s32 v19 = 0;
    s32* v20 = nullptr;

  if ( (a1 & 0x10000000) != 0 )
  {
    v1 = 4 * (a1 & 0xEFFFFFFF);
    a1 = (s32)(gc<u8>(0x803242E8));
    v2 = P(mem<u32>((char*)(gc<u8>(0x803242E8)) + v1));
    if ( v2[48] != -1 || v2[49] != -1 || v2[50] != -1 )
    {
      for ( i = 0; i < 3; ++i )
      {
        v4 = v2[i + 48];
        if ( v4 != -1 )
          pl_add(v4);
      }
      v5 = P(v21);
      memset(P(v21), 255, 14);
      v6 = P(v21);
      v7 = 0;
      a1 = (s32)&g_frameCount;
      do
      {
        v8 = v2[v7 + 48];
        if ( v8 != -1 )
        {
          v9 = P(&g_frameCount);
          v10 = 0;
          v11 = mem<u8>(gc<u8>(0x804A3294));
          if ( mem<u8>(gc<u8>(0x804A3294)) <= 0 )
          {
LABEL_14:
            v10 = -1;
          }
          else
          {
            while ( mem<s8>(reinterpret_cast<u8*>(v9) + 4661) != v8 )
            {
              v9 = P((s32*)((char*)v9 + 1));
              ++v10;
              if ( !--v11 )
                goto LABEL_14;
            }
          }
          mem<u16>(v6) = P(v8);
          *((u8*)&(&g_frameCount)[1165] + v10 + 1) = -1;
        }
        ++v7;
        ++v6;
      }
      while ( v7 < 3 );
      v12 = P(v21);
      for ( j = 0; j < mem<u8>(gc<u8>(0x804A3294)); ++j )
      {
        if ( mem<s16>(v12) == -1 )
        {
          v14 = 0;
          v15 = P(&g_frameCount);
          v16 = mem<u8>(gc<u8>(0x804A3294));
          if ( mem<u8>(gc<u8>(0x804A3294)) <= 0 )
          {
LABEL_22:
            v14 = -1;
          }
          else
          {
            while ( mem<s8>(reinterpret_cast<u8*>(v15) + 4661) == -1 )
            {
              v15 = P((s32*)((char*)v15 + 1));
              ++v14;
              if ( !--v16 )
                goto LABEL_22;
            }
          }
          if ( v14 >= 0 )
          {
            v17 = P((gc<u8>(0x804A3295) + 1 * (v14)));
            v18 = *v17;
            *v17 = -1;
            mem<s16>(v12) = P(v18);
          }
        }
        ++v12;
      }
      v19 = 0;
      v20 = P(&g_frameCount);
      while ( v19 < mem<u8>(gc<u8>(0x804A3294)) )
      {
        ++v19;
        mem<u8>(reinterpret_cast<u8*>(v20) + 4661) = P(mem<u16>(v5++));
        v20 = P((s32*)((char*)v20 + 1));
      }
    }
  }
  return a1;
}

// 80100434 battle_tbl_set__FP12_BATTLE_WORK
s32 battle_tbl_set(u8* a1) {
    s32 v1 = 0;
    u64 v2 = 0;
    s32 v3 = 0;
    s16* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 result = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    u32* v15 = nullptr;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;

  v1 = mem<u32>(G<s32>(0x805ABDF8) + 614544);
  if ( (v1 & 0x10000000) != 0 )
  {
    mem<u32>(G<s32>(0x805ABDF8) + 614548) = P(mem<u32>(gc<u8>(0x803242E8) + 4 * ((v1 & 0xEFFFFFFF))));
    v2 = name2id(P(mem<u32>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 60)));
    mem<u16>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 2) = P(get_battle_back(v2));
  }
  else
  {
    mem<u32>(G<s32>(0x805ABDF8) + 614548) = P((gc<u8>(0x80320A98)));
    if ( g_scenario < 7 )
      mem<u16>(mem<u32>(G<s32>(0x805ABDF8) + 614548)) = 13;
    else
      mem<u16>(mem<u32>(G<s32>(0x805ABDF8) + 614548)) = 28;
    v3 = 0;
    mem<u16>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 2) = P(at<u32>(a1, 36));
    mem<u16>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 4) = 0;
    mem<u16>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 6) = -1;
    mem<u16>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 54) = P(mem<u16>(at<u32>(a1, 40) + 2));
    mem<u16>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 12) = -1;
    mem<u16>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 14) = -1;
    mem<u8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 16) = P(mem<u8>(at<u32>(a1, 40) + 1));
    mem<u8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 17) = -1;
    mem<u16>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 20) = P(mem<u16>(at<u32>(a1, 40) + 4));
    mem<u16>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 22) = P(mem<u16>(at<u32>(a1, 40) + 6));
    mem<u16>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 24) = P(mem<u16>(at<u32>(a1, 40) + 8));
    mem<u16>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 26) = P(mem<u16>(at<u32>(a1, 40) + 10));
    mem<u16>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 44) = P(mem<u16>(at<u32>(a1, 40) + 12));
    mem<u16>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 46) = P(mem<u16>(at<u32>(a1, 40) + 14));
    v4 = P(mem<u32>(G<s32>(0x805ABDF8) + 614548));
    mem<s16>(v4 + (18)) = -1;
    mem<s16>(v4 + (19)) = -1;
    mem<s16>(v4 + (20)) = -1;
    mem<s16>(v4 + (21)) = -1;
    v5 = mem<s16>(v4 + (10));
    if ( v5 != -1 )
    {
      mem<s16>(v4 + (18)) = P(v5);
      v3 = 1;
    }
    v6 = mem<s16>(v4 + (11));
    if ( v6 != -1 )
    {
      mem<s16>(v4 + (v3 + 18)) = P(v6);
      ++v3;
    }
    v7 = mem<s16>(v4 + (12));
    if ( v7 != -1 )
    {
      mem<s16>(v4 + (v3 + 18)) = P(v7);
      ++v3;
    }
    v8 = mem<s16>(v4 + (13));
    if ( v8 != -1 )
      mem<s16>(v4 + (v3 + 18)) = P(v8);
  }
  result = 0;
  v10 = 0;
  mem<u16>(G<s32>(0x805ABDF8) + 614554) = P(mem<u16>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 28));
  mem<u16>(G<s32>(0x805ABDF8) + 614556) = P(mem<u16>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 30));
  mem<u16>(G<s32>(0x805ABDF8) + 614558) = P(mem<u16>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 32));
  mem<u16>(G<s32>(0x805ABDF8) + 614560) = P(mem<u16>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 34));
  mem<u16>(G<s32>(0x805ABDF8) + 614552) = P(mem<u16>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 18));
  mem<u32>(G<s32>(0x805ABDF8) + 614564) = P(mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 52));
  v11 = G<s32>(0x805ABDF8);
  v12 = G<s32>(0x805ABDF8) + 589824;
  mem<u16>(G<s32>(0x805ABDF8) + 1921660) = 0;
  do
  {
    v13 = mem<s16>(mem<u32>(v12 + 24724) + v10 + 36);
    if ( v13 >= 0 )
    {
      v14 = 0;
      v15 = P((gc<u8>(0x8031D2F0) + 4 * (26 * v13)));
      do
      {
        v16 = mem<s16>(reinterpret_cast<u8*>(v15) + 96);
        if ( v16 >= 0 )
        {
          v17 = mem<s16>(v11 + 1921660);
          if ( v17 < 20 )
          {
            v18 = v11;
            v19 = 0;
            v20 = mem<s16>(v11 + 1921660);
            if ( v17 > 0 )
            {
              do
              {
                if ( mem<s16>(v18 + 1921662) == v16 )
                  break;
                v18 += 2;
                ++v19;
                --v20;
              }
              while ( v20 );
            }
            if ( v19 == v17 )
            {
              v21 = mem<s16>(v11 + 1921660);
              mem<u16>(v11 + 1921660) = P(v21 + 1);
              mem<u16>(v11 + 2 * v21 + 1921662) = P(v16);
            }
          }
        }
        ++v14;
        v15 = P((u32*)((char*)v15 + 2));
      }
      while ( v14 < 4 );
    }
    ++result;
    v10 += 2;
  }
  while ( result < 4 );
  return result;
}

// 801007EC btl_ready_check__Fv
s32 btl_ready_check() {
  if ( mem<u32>(G<s32>(0x805ABDF8) + 1921636) )
    return 0;
  if ( b_mess_busy_check() )
    return 0;
  return b_damage_mess_busy_check() == 0;
}

// 80100844 b_speed_reel_cheange_req__Fv
s32 b_speed_reel_cheange_req() {
    s32 result = 0;

  result = G<s32>(0x805ABDF8) + 1900544;
  mem<u32>(G<s32>(0x805ABDF8) + 1921540) |= 2u;
  return result;
}

// 8010085C b_get_fighter_target_cur_pos__FPfPfPfi
f32 b_get_fighter_target_cur_pos(f32* a1, f32* a2, f32* a3, s32 a4) {
    alignas(8) u8 frame_[80] = {};  // original stack layout
    Vec& v10 = *reinterpret_cast<Vec*>(frame_ + 8);
    Vec& v11 = *reinterpret_cast<Vec*>(frame_ + 20);
    f32 (&v12)[8] = *reinterpret_cast<f32 (*)[8]>(frame_ + 32);
    f32* v7 = nullptr;
    f64 z = 0;

  v7 = P((f32*)(G<s32>(0x805ABDF8) + 43896 * a4));
  b_get_camera(P((u8*)v12));
  v10.x = v12[0] - mem<f32>(v7 + (18));
  v10.y = v12[1] - (f32)ppc_fmadds(mem<f32>(v7 + (25)), mem<f32>(v7 + (53)), mem<f32>(v7 + (19)));
  v10.z = v12[2] - mem<f32>(v7 + (20));
  PSVECNormalize(P(&v10), P(&v11));
  PSVECScale(P(&v11), P(&v11), (f32)(mem<f32>(v7 + (24)) * mem<f32>(v7 + (53))));
  z = v11.z;
  v11.x = v11.x + mem<f32>(v7 + (18));
  v11.y = v11.y + (f32)ppc_fmadds(mem<f32>(v7 + (25)), mem<f32>(v7 + (53)), mem<f32>(v7 + (19)));
  v11.z = v11.z + mem<f32>(v7 + (20));
  mem<f32>(a1) = v11.x;
  mem<f32>(a2) = v11.y;
  mem<f32>(a3) = v11.z;
  return (f32)z;
}

// 80100970 b_make_target_list__Fii
s32 b_make_target_list(s32 a1, s32 a2) {
    char v3 = 0;
    s32 result = 0;
    s32 i = 0;
    s32 v6 = 0;
    char v7 = 0;
    s32 j = 0;
    s32 v9 = 0;
    char v10 = 0;
    s32 k = 0;
    s32 v12 = 0;
    char v13 = 0;
    s32 m = 0;
    s32 v15 = 0;
    char v16 = 0;
    s32 n = 0;
    s32 v18 = 0;
    char v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    s32 v25 = 0;
    s32 v26 = 0;
    s32 ii = 0;
    s32 v28 = 0;
    s32 v29 = 0;
    s32 v30 = 0;
    s32 jj = 0;
    s32 v32 = 0;
    s32 v33 = 0;
    s32 v34 = 0;
    char v35 = 0;
    s32 v36 = 0;
    char v37 = 0;
    s32 v38 = 0;
    char v39 = 0;

  v3 = a2;
  mem<u8>(G<s32>(0x805ABDF8) + 614825) = 0;
  mem<u8>(G<s32>(0x805ABDF8) + 614824) = 0;
  result = gc_memset(P(G<s32>(0x805ABDF8) + 614826), -1, 49);
  switch ( a1 )
  {
    case 0:
      mem<u8>(G<s32>(0x805ABDF8) + 614825) = 1;
      result = G<s32>(0x805ABDF8) + 589824;
      mem<u8>(G<s32>(0x805ABDF8) + 614826) = P(v3);
      break;
    case 1:
      for ( i = 3; i < 7; ++i )
      {
        result = b_life_check(i);
        if ( result == 1 )
        {
          v6 = G<s32>(0x805ABDF8);
          v7 = mem<u8>(G<s32>(0x805ABDF8) + 614825);
          mem<u8>(G<s32>(0x805ABDF8) + 614825) = P(v7 + 1);
          result = 7 * v7 + 614826;
          mem<u8>(v6 + result) = P(i);
        }
      }
      break;
    case 2:
      for ( j = 0; j < 3; ++j )
      {
        result = b_life_check(j);
        if ( result == 1 )
        {
          v9 = G<s32>(0x805ABDF8);
          v10 = mem<u8>(G<s32>(0x805ABDF8) + 614825);
          mem<u8>(G<s32>(0x805ABDF8) + 614825) = P(v10 + 1);
          result = 7 * v10 + 614826;
          mem<u8>(v9 + result) = P(j);
        }
      }
      break;
    case 3:
      for ( k = 3; k < 7; ++k )
      {
        if ( b_life_check(k) == 1 )
        {
          v12 = G<s32>(0x805ABDF8);
          v13 = mem<u8>(G<s32>(0x805ABDF8) + 614825);
          mem<u8>(G<s32>(0x805ABDF8) + 614825) = P(v13 + 1);
          mem<u8>(v12 + 7 * v13 + 614826) = P(k);
        }
      }
      for ( m = 0; m < 3; ++m )
      {
        result = b_life_check(m);
        if ( result == 1 )
        {
          v15 = G<s32>(0x805ABDF8);
          v16 = mem<u8>(G<s32>(0x805ABDF8) + 614825);
          mem<u8>(G<s32>(0x805ABDF8) + 614825) = P(v16 + 1);
          result = 7 * v16 + 614826;
          mem<u8>(v15 + result) = P(m);
        }
      }
      break;
    case 4:
      for ( n = 0; n < 7; ++n )
      {
        result = b_life_check(n);
        if ( result == 1 )
        {
          v18 = G<s32>(0x805ABDF8);
          v19 = mem<u8>(G<s32>(0x805ABDF8) + 614825);
          mem<u8>(G<s32>(0x805ABDF8) + 614825) = P(v19 + 1);
          result = 7 * v19 + 614826;
          mem<u8>(v18 + result) = P(n);
        }
      }
      break;
    case 5:
      v20 = 0;
      v21 = 3;
      mem<u8>(G<s32>(0x805ABDF8) + 614825) = 1;
      do
      {
        result = b_life_check(v21);
        if ( result == 1 )
        {
          result = v20 + 614826;
          mem<u8>(G<s32>(0x805ABDF8) + v20 + 614826) = P(v21);
          ++v20;
        }
        ++v21;
      }
      while ( v21 < 7 );
      break;
    case 6:
      v22 = 0;
      v23 = 0;
      mem<u8>(G<s32>(0x805ABDF8) + 614825) = 1;
      do
      {
        result = b_life_check(v23);
        if ( result == 1 )
        {
          result = v22 + 614826;
          mem<u8>(G<s32>(0x805ABDF8) + v22 + 614826) = P(v23);
          ++v22;
        }
        ++v23;
      }
      while ( v23 < 3 );
      break;
    case 7:
      v24 = 0;
      v25 = 3;
      mem<u8>(G<s32>(0x805ABDF8) + 614825) = 2;
      do
      {
        if ( b_life_check(v25) == 1 )
        {
          mem<u8>(G<s32>(0x805ABDF8) + v24 + 614826) = P(v25);
          ++v24;
        }
        ++v25;
      }
      while ( v25 < 7 );
      v26 = 0;
      for ( ii = 0; ii < 3; ++ii )
      {
        result = b_life_check(ii);
        if ( result == 1 )
        {
          result = v26 + 614833;
          mem<u8>(G<s32>(0x805ABDF8) + v26 + 614833) = P(ii);
          ++v26;
        }
      }
      break;
    case 8:
      v28 = 0;
      v29 = 0;
      mem<u8>(G<s32>(0x805ABDF8) + 614825) = 2;
      do
      {
        if ( b_life_check(v29) == 1 )
        {
          mem<u8>(G<s32>(0x805ABDF8) + v28 + 614826) = P(v29);
          ++v28;
        }
        ++v29;
      }
      while ( v29 < 3 );
      v30 = 0;
      for ( jj = 3; jj < 7; ++jj )
      {
        result = b_life_check(jj);
        if ( result == 1 )
        {
          result = v30 + 614833;
          mem<u8>(G<s32>(0x805ABDF8) + v30 + 614833) = P(jj);
          ++v30;
        }
      }
      break;
    case 9:
      v32 = 0;
      v33 = 0;
      mem<u8>(G<s32>(0x805ABDF8) + 614825) = 1;
      do
      {
        result = b_life_check(v33);
        if ( result == 1 )
        {
          result = v32 + 614826;
          mem<u8>(G<s32>(0x805ABDF8) + v32 + 614826) = P(v33);
          ++v32;
        }
        ++v33;
      }
      while ( v33 < 7 );
      break;
    default:
      v34 = G<s32>(0x805ABDF8);
      if ( (mem<u16>(G<s32>(0x805ABDF8)) & 0x11) == 0x11 )
      {
        v35 = mem<u8>(G<s32>(0x805ABDF8) + 614825);
        mem<u8>(G<s32>(0x805ABDF8) + 614825) = P(v35 + 1);
        result = 7 * v35 + 614826;
        mem<u8>(v34 + result) = 0;
      }
      v36 = G<s32>(0x805ABDF8);
      if ( (mem<u16>(G<s32>(0x805ABDF8) + 43896) & 0x11) == 0x11 )
      {
        v37 = mem<u8>(G<s32>(0x805ABDF8) + 614825);
        mem<u8>(G<s32>(0x805ABDF8) + 614825) = P(v37 + 1);
        result = 7 * v37 + 614826;
        mem<u8>(v36 + result) = 1;
      }
      v38 = G<s32>(0x805ABDF8);
      if ( (mem<u16>(G<s32>(0x805ABDF8) + 87792) & 0x11) == 0x11 )
      {
        v39 = mem<u8>(G<s32>(0x805ABDF8) + 614825);
        mem<u8>(G<s32>(0x805ABDF8) + 614825) = P(v39 + 1);
        result = 7 * v39 + 614826;
        mem<u8>(v38 + result) = 2;
      }
      break;
  }
  return result;
}

// 80100E40 b_target_select__Fv
s32 b_target_select() {
    s32 v0 = 0;
    s32 result = 0;

  v0 = mem<s8>(G<s32>(0x805ABDF8) + 614824);
  if ( (g_pad[0].repeat & 5) != 0 )
    ++mem<u8>(G<s32>(0x805ABDF8) + 614824);
  if ( (g_pad[0].repeat & 0xA) != 0 )
    --mem<u8>(G<s32>(0x805ABDF8) + 614824);
  if ( mem<s8>(G<s32>(0x805ABDF8) + 614824) >= mem<s8>(G<s32>(0x805ABDF8) + 614825) )
    mem<u8>(G<s32>(0x805ABDF8) + 614824) = 0;
  if ( mem<s8>(G<s32>(0x805ABDF8) + 614824) < 0 )
    mem<u8>(G<s32>(0x805ABDF8) + 614824) = P(mem<u8>(G<s32>(0x805ABDF8) + 614825) - 1);
  result = mem<s8>(G<s32>(0x805ABDF8) + 614824);
  if ( result != v0 )
    { Se_On(0, 0, 0); return 0; }
  return result;
}

// 80100F1C b_auto_sub_tank__FP12_BATTLE_WORKP11BTL_FIGHTERP7task_st
s32 b_auto_sub_tank(u8* a1, u8* a2, task_st* t) {
    s32 v4 = 0;
    s32 v5 = 0;
    s32 result = 0;
    s32 v7 = 0;

  v4 = mem<s16>(G<s32>(0x805ABDF8) + 1940864);
  v5 = (s8)a1[2];
  result = 43896 * mem<s16>(G<s32>(0x805ABDF8) + 1966080 + 2 * v4 - 25224);
  v7 = G<s32>(0x805ABDF8) + result;
  if ( (s8)v5 == 2 )
  {
    if ( v4 >= mem<s16>(G<s32>(0x805ABDF8) + 1940862) )
    {
      ++a1[1];
    }
    else
    {
      mem<s16>(gc<u8>(0x804A329E)) -= mem<s32>(gc<u8>(0x80335944));
      if ( mem<s16>(gc<u8>(0x804A329E)) < 0 )
        mem<s16>(gc<u8>(0x804A329E)) = 0;
      mem<u32>(G<s32>(0x805ABDF8) + 614720) = 1;
      mem<u32>(G<s32>(0x805ABDF8) + 614724) = P(mem<s16>(v7 + 12));
      mem<u32>(v7 + 144) = P(mem<s16>(v7 + 12));
      mem<u16>(v7 + 42932) = 1;
      mem<u16>(v7 + 8) = 1;
      mem<u16>(v7 + 10) = 0;
      mem<u16>(v7 + 6) = 2;
      ++a1[2];
    }
  }
  else if ( (s8)v5 >= 2 )
  {
    if ( v5 < 4 )
    {
      result = v7 + 0x10000;
      if ( !mem<u32>(v7 + 42796) )
      {
        mem<u16>(G<s32>(0x805ABDF8) + 1940864) = P(v4 + 1);
        --a1[2];
      }
    }
  }
  else if ( v5 )
  {
    if ( v5 >= 0 )
    {
      result = arc_sync(0);
      if ( !result )
      {
        ++a1[2];
        btl_out_memory_info(P(mem<u32>(G<s32>(0x805ABDF8) + 614676) + at<s16>(a1, 146)));
        mem<u32>(v7 + 42764) = P(g_arcBase[mem<u32>(G<s32>(0x805ABDF8) + 614676) + at<s16>(a1, 146)]);
        return v7 + 0x10000;
      }
    }
  }
  else
  {
    mem<u16>(v7 + 8) = 1;
    mem<u16>(v7 + 10) = 0;
    at<u16>(a1, 146) = P(btl_make_skill_file( mem<s16>(v7 + 10), mem<s16>(v7 + 8), -1, P(mem<u32>(G<s32>(0x805ABDF8) + 614676))));
    if ( at<u16>(a1, 146) )
    {
      load_arc(0);
      ++a1[2];
    }
    else
    {
      result = a1[2];
      a1[2] = result + 2;
    }
  }
  return result;
}

// 8010112C b_player_hangeki__FP12_BATTLE_WORKP11BTL_FIGHTERP7task_st
s32 b_player_hangeki(u8* a1, u8* a2, task_st* t) {
    u8* v3 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    u32 v8 = 0;
    f32* v9 = nullptr;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;

  v3 = P(a1);
  v5 = (s8)a1[2];
  if ( v5 == 2 )
  {
    a1 = P((u8*)arc_sync(0));
    if ( !a1 )
    {
      ++v3[2];
      return btl_out_memory_info(P(mem<u32>(G<s32>(0x805ABDF8) + 614676) + at<s16>(v3, 146)));
    }
  }
  else if ( v5 >= 2 )
  {
    if ( v5 == 4 )
    {
      v10 = 0;
      v11 = 0;
      while ( v10 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
      {
        v12 = mem<u32>(G<s32>(0x805ABDF8) + v11 + 614724);
        if ( v12 >= 3 )
        {
          v13 = G<s32>(0x805ABDF8) + 43896 * v12;
          if ( !mem<u32>(v13 + 336) && mem<u16>(v13 + 6) != 2 )
          {
            mem<u16>(v13 + 6) = 2;
            mem<u16>(v13 + 238) |= 0x40u;
            ++mem<s32>(gc<u8>(0x804A38DC));
            mem<s32>(gc<u8>(0x804A38DC)) = P(b_max_counter_check(mem<s32>(gc<u8>(0x804A38DC))));
            if ( mem<s32>(gc<u8>(0x804A38DC)) >= 3 )
              flag_on(1320);
          }
        }
        v11 += 4;
        ++v10;
      }
      a1 = P(a2 + 0x10000);
      if ( !at<u32>(a2, 42796) )
      {
        a1 = P((u8*)v3[1]);
        v3[1] = (u8)a1 + 1;
      }
    }
    else if ( v5 < 4 )
    {
      at<u32>(a2, 42764) = P(g_arcBase[mem<u32>(G<s32>(0x805ABDF8) + 614676) + at<s16>(a1, 146)]);
      at<u32>(a2, 144) = P(mem<u32>(G<s32>(0x805ABDF8) + 614724));
      v9 = P((f32*)(G<s32>(0x805ABDF8) + 43896 * at<u32>(a2, 144)));
      at<f32>(a2, 132) = mem<f32>(v9 + (18)) + (f32)(mem<f32>(v9 + (51)) + at<f32>(a2, 204));
      at<f32>(a2, 136) = at<f32>(a2, 76);
      at<f32>(a2, 140) = mem<f32>(v9 + (20));
      at<u16>(a2, 6) = 2;
      a1 = P((u8*)v3[2]);
      v3[2] = (u8)a1 + 1;
    }
  }
  else if ( a1[2] )
  {
    if ( v5 >= 0 )
    {
      a1 = P(mem<u32>(a1 + 8));
      at<u32>(v3, 8) = P(a1 + 1);
      if ( at<s32>(v3, 8) >= 60 )
      {
        v6 = at<s16>(a2, 2);
        v7 = at<s16>(a2, 42840);
        if ( v6 == 2 )
        {
          if ( v7 == 33 )
          {
            if ( at<s32>(a2, 42824) >= 75 )
              v7 = set_loword(v7, 38);
          }
          else if ( v7 >= 33 )
          {
            if ( v7 == 35 )
            {
              v8 = game_rand();
              v7 = rol32((v8 << 30) - (v8 >> 31), 2) + (v8 >> 31) + 36;
            }
            else if ( v7 < 35 && at<s32>(a2, 42824) >= 75 )
            {
              v7 = set_loword(v7, 39);
            }
          }
          else if ( v7 == 31 )
          {
            if ( at<s32>(a2, 42824) >= 75 )
              v7 = set_loword(v7, 36);
          }
          else if ( v7 >= 31 && at<s32>(a2, 42824) >= 75 )
          {
            v7 = set_loword(v7, 37);
          }
        }
        at<u16>(a2, 8) = P(v7);
        at<u16>(a2, 10) = 0;
        at<u16>(v3, 146) = P(btl_make_skill_file( at<s16>(a2, 10), at<s16>(a2, 8), -1, P(mem<u32>(G<s32>(0x805ABDF8) + 614676))));
        if ( at<u16>(v3, 146) )
        {
          load_arc(0);
          a1 = P((u8*)v3[2]);
          v3[2] = (u8)a1 + 1;
        }
        else
        {
          a1 = P((u8*)v3[2]);
          v3[2] = (u8)a1 + 2;
        }
      }
    }
  }
  else
  {
    at<u32>(a1, 8) = 0;
    a1 = P((u8*)a1[2]);
    v3[2] = (u8)a1 + 1;
  }
  return (s32)a1;
}

// 80101454 b_normal_attack__FP12_BATTLE_WORKP11BTL_FIGHTERP7task_st
s32 b_normal_attack(u8* a1, u8* a2, task_st* t) {
    u8* v3 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;

  v3 = P(a1);
  v5 = (s8)a1[2];
  if ( v5 == 2 )
  {
    at<u32>(a2, 42764) = P(g_arcBase[mem<u32>(G<s32>(0x805ABDF8) + 614676) + at<s16>(a1, 146)]);
    at<u16>(a2, 6) = 2;
    a1 = P((u8*)a1[2]);
    v3[2] = (u8)a1 + 1;
  }
  else if ( v5 >= 2 )
  {
    if ( v5 < 4 )
    {
      v6 = 0;
      v7 = 0;
      while ( v6 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
      {
        v8 = mem<u32>(G<s32>(0x805ABDF8) + v7 + 614724);
        if ( v8 >= 3 && b_get_judgment_cnt2(v8) )
          mem<u32>(G<s32>(0x805ABDF8) + 1921708) = 1;
        v7 += 4;
        ++v6;
      }
      v9 = 0;
      v10 = 0;
      while ( v9 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
      {
        v11 = mem<u32>(G<s32>(0x805ABDF8) + v10 + 614724);
        if ( v11 >= 3 )
        {
          if ( mem<u32>(G<s32>(0x805ABDF8) + 1921708) )
          {
            if ( !b_get_judgment_cnt2(v11) )
            {
              v12 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(G<s32>(0x805ABDF8) + v10 + 614724);
              if ( !mem<u32>(v12 + 336) && mem<u16>(v12 + 6) != 2 )
              {
                mem<u16>(v12 + 6) = 2;
                mem<u16>(v12 + 238) |= 0x40u;
              }
            }
          }
        }
        v10 += 4;
        ++v9;
      }
      a1 = P(a2 + 0x10000);
      if ( !at<u32>(a2, 42796) )
      {
        v3[1] = 30;
        v3[2] = 0;
        return 30;
      }
    }
  }
  else if ( a1[2] )
  {
    if ( v5 >= 0 )
    {
      a1 = P((u8*)arc_sync(0));
      if ( !a1 )
      {
        ++v3[2];
        return btl_out_memory_info(P(mem<u32>(G<s32>(0x805ABDF8) + 614676) + at<s16>(v3, 146)));
      }
    }
  }
  else
  {
    at<u16>(a1, 146) = P(btl_make_skill_file( at<s16>(a2, 10), at<s16>(a2, 8), -1, P(mem<u32>(G<s32>(0x805ABDF8) + 614676))));
    if ( at<u16>(v3, 146) )
    {
      load_arc(0);
      a1 = P((u8*)v3[2]);
      v3[2] = (u8)a1 + 1;
    }
    else
    {
      a1 = P((u8*)v3[2]);
      v3[2] = (u8)a1 + 2;
    }
  }
  return (s32)a1;
}

// 8010169C b_enemy_hangeki__FP12_BATTLE_WORKP11BTL_FIGHTERP7task_st
s32 b_enemy_hangeki(u8* a1, u8* a2, task_st* t) {
    u8* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    f32* v9 = nullptr;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;

  v4 = P(a1);
  v5 = (s8)a1[2];
  if ( v5 == 3 )
  {
    at<u32>(a2, 42764) = P(g_arcBase[mem<u32>(G<s32>(0x805ABDF8) + 614676) + at<s16>(a1, 146)]);
    at<u16>(a2, 8) = P(at<u32>(a2, 43072));
    at<u16>(a2, 10) = 3;
    if ( mem<u16>((u32)((gc<u8>(0x8033B8B8))) + 2 * (18 * at<s16>(a2, 8) + 13)) == 5 )
    {
      v6 = 0;
      mem<u32>(G<s32>(0x805ABDF8) + 614720) = 0;
      do
      {
        if ( b_life_check(v6) )
        {
          v7 = G<s32>(0x805ABDF8);
          v8 = mem<u32>(G<s32>(0x805ABDF8) + 614720);
          mem<u32>(G<s32>(0x805ABDF8) + 614720) = P(v8 + 1);
          mem<u32>(v7 + 4 * v8 + 614724) = P(v6);
        }
        ++v6;
      }
      while ( v6 < 3 );
    }
    else
    {
      mem<u32>(G<s32>(0x805ABDF8) + 614724) = P(mem<u32>(G<s32>(0x805ABDF8) + 614712));
      mem<u32>(G<s32>(0x805ABDF8) + 614720) = 1;
    }
    at<u32>(a2, 144) = P(mem<u32>(G<s32>(0x805ABDF8) + 614724));
    v9 = P((f32*)(G<s32>(0x805ABDF8) + 43896 * at<u32>(a2, 144)));
    at<f32>(a2, 132) = mem<f32>(v9 + (18)) + (f32)(mem<f32>(v9 + (51)) + at<f32>(a2, 204));
    at<f32>(a2, 136) = at<f32>(a2, 76);
    at<f32>(a2, 140) = mem<f32>(v9 + (20));
    a1 = P((u8*)v4[2]);
    v4[2] = (u8)a1 + 1;
  }
  else if ( v5 >= 3 )
  {
    if ( v5 == 5 )
    {
      a1 = P((u8*)(G<s32>(0x805ABDF8) + 1900544));
      if ( mem<u32>(G<s32>(0x805ABDF8) + 1921636) )
      {
        v14 = 0;
      }
      else
      {
        a1 = P((u8*)b_mess_busy_check());
        if ( a1 )
        {
          v14 = 0;
        }
        else
        {
          a1 = P((u8*)b_damage_mess_busy_check());
          v14 = a1 == nullptr;
        }
      }
      if ( v14 )
      {
        a1 = P((u8*)v4[1]);
        v4[1] = (u8)a1 + 1;
      }
    }
    else if ( v5 < 5 )
    {
      v10 = 0;
      a1 = P((u8*)(G<s32>(0x805ABDF8) + 589824));
      v11 = G<s32>(0x805ABDF8);
      v12 = mem<u32>(G<s32>(0x805ABDF8) + 614720);
      v13 = v12;
      if ( v12 > 0 )
      {
        do
        {
          a1 = P((u8*)(43896 * mem<u32>(v11 + 614724)));
          if ( mem<u16>(&a1[G<s32>(0x805ABDF8) + 6]) )
            break;
          v11 += 4;
          ++v10;
          --v13;
        }
        while ( v13 );
      }
      if ( v10 == v12 )
      {
        at<u16>(a2, 6) = 4;
        a1 = P((u8*)v4[2]);
        v4[2] = (u8)a1 + 1;
      }
    }
  }
  else if ( v5 == 1 )
  {
    a1 = P(mem<u32>(a1 + 8));
    at<u32>(v4, 8) = P(a1 + 1);
    if ( at<s32>(v4, 8) >= 60 )
    {
      at<u16>(a2, 8) = P(at<u32>(a2, 43072));
      at<u16>(a2, 10) = 3;
      at<u16>(v4, 146) = P(btl_make_skill_file( at<s16>(a2, 10), at<s16>(a2, 8), at<s16>(a2, 2), P(mem<u32>(G<s32>(0x805ABDF8) + 614676))));
      if ( at<u16>(v4, 146) )
      {
        load_arc(0);
        a1 = P((u8*)v4[2]);
        v4[2] = (u8)a1 + 1;
      }
      else
      {
        a1 = P((u8*)v4[2]);
        v4[2] = (u8)a1 + 2;
      }
    }
  }
  else if ( v5 >= 1 )
  {
    a1 = P((u8*)arc_sync(0));
    if ( !a1 )
    {
      ++v4[2];
      return btl_out_memory_info(P(mem<u32>(G<s32>(0x805ABDF8) + 614676) + at<s16>(v4, 146)));
    }
  }
  else if ( v5 >= 0 )
  {
    at<u32>(a1, 8) = 0;
    a1 = P((u8*)a1[2]);
    v4[2] = (u8)a1 + 1;
  }
  return (s32)a1;
}

// 801019E4 b_check_final_strike__FP12_BATTLE_WORKP11BTL_FIGHTER
s32 b_check_final_strike(u8* a1, u8* a2) {
    alignas(8) u8 frame_[48] = {};  // original stack layout
    u8 (&v20)[20] = *reinterpret_cast<u8 (*)[20]>(frame_ + 8);
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32* v13 = nullptr;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;

  if ( !pl_fm_equip_check(at<s16>(a2, 2), 77) && pl_fm_equip_check(at<s16>(a2, 2), 78) )
    return 0;
  v5 = b_choice_event_check( P(a1), P((u8*)(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 28 * mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 53) + 64)));
  if ( (-v5 | v5) < 0 )
    return 0;
  if ( mem<u8>(gc<u8>(0x804A3294)) < 3 )
    return 0;
  if ( (mem<u16>(G<s32>(0x805ABDF8) + 614552) & 2) != 0 )
    return 0;
  if ( !mem<u32>(G<s32>(0x805ABDF8) + 336) )
    return 0;
  v6 = mem<u32>(G<s32>(0x805ABDF8) + 552);
  if ( (v6 & 4) != 0 )
    return 0;
  if ( (v6 & 0x10) != 0 )
    return 0;
  if ( !mem<u32>(G<s32>(0x805ABDF8) + 44232) )
    return 0;
  v7 = mem<u32>(G<s32>(0x805ABDF8) + 44448);
  if ( (v7 & 4) != 0 )
    return 0;
  if ( (v7 & 0x10) != 0 )
    return 0;
  if ( !mem<u32>(G<s32>(0x805ABDF8) + 88128) )
    return 0;
  v8 = mem<u32>(G<s32>(0x805ABDF8) + 88344);
  if ( (v8 & 4) != 0 )
    return 0;
  if ( (v8 & 0x10) != 0 )
    return 0;
  v9 = 0;
  v10 = 0;
  v11 = 0;
  do
  {
    if ( b_life_check(v10 + 3) )
    {
      v12 = mem<s16>(G<s32>(0x805ABDF8) + 43896 * (v10 + 3) + 2);
      if ( v12 != 29 && v12 != 30 )
      {
        mem<u32>(&v20[v9]) = v10;
        ++v11;
        v9 += 4;
      }
    }
    ++v10;
  }
  while ( v10 < 4 );
  if ( !v11 )
    return 0;
  v13 = P((s32*)v20);
  mem<u32>(G<s32>(0x805ABDF8) + 1937804) = 0;
  v14 = v11;
  if ( v11 > 0 )
  {
    do
    {
      v15 = mem<s32>(v13);
      v16 = G<s32>(0x805ABDF8);
      v17 = G<s32>(0x805ABDF8) + 4 * mem<s32>(v13);
      v18 = mem<u32>(v17 + 1937772);
      if ( v18 >= 4 && 25 * v18 >= (s32)(100 * mem<u32>(G<s32>(0x805ABDF8) + 43896 * (v15 + 3) + 336)) && mem<s32>(v17 + 1937788) > 0 )
      {
        v19 = mem<u32>(G<s32>(0x805ABDF8) + 1937804);
        mem<u32>(G<s32>(0x805ABDF8) + 1937804) = P(v19 + 1);
        mem<u32>(v16 + 4 * v19 + 1937808) = P(v15);
      }
      ++v13;
      --v14;
    }
    while ( v14 );
  }
  return ((u32)-mem<u32>(G<s32>(0x805ABDF8) + 1937804) | mem<u32>(G<s32>(0x805ABDF8) + 1937804)) >> 31;
}

// 80101C98 b_atk_post__FP12_BATTLE_WORKP11BTL_FIGHTERP7task_st
s32 b_atk_post(u8* a1, u8* a2, task_st* t) {
    alignas(8) u8 frame_[64] = {};  // original stack layout
    f32& v24 = *reinterpret_cast<f32*>(frame_ + 8);
    f32 (&v25)[2] = *reinterpret_cast<f32 (*)[2]>(frame_ + 12);
    s32& v26 = *reinterpret_cast<s32*>(frame_ + 20);
    f64& v27 = *reinterpret_cast<f64*>(frame_ + 24);
    s32& v29 = *reinterpret_cast<s32*>(frame_ + 36);
    f64& v30 = *reinterpret_cast<f64*>(frame_ + 40);
    u8* v5 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    f32* v13 = nullptr;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    char* v18 = nullptr;
    s32 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;
    s32 v22 = 0;

  v5 = P(a1);
  switch ( a1[2] )
  {
    case 0u:
      if ( b_check_final_strike(P(a1), P(a2)) )
      {
        a1 = P((u8*)v5[2]);
        v5[2] = (u8)a1 + 1;
      }
      else
      {
        a1 = P((u8*)(mem<u32>(G<s32>(0x805ABDF8) + 1921536) & 0xFFFFFFFB));
        mem<u32>(G<s32>(0x805ABDF8) + 1921536) = P(a1);
        v5[2] = 10;
      }
      return (s32)a1;
    case 1u:
      a1 = P((u8*)(G<s32>(0x805ABDF8) + 1900544));
      if ( mem<u32>(G<s32>(0x805ABDF8) + 1921636) )
      {
        v6 = 0;
      }
      else
      {
        a1 = P((u8*)b_mess_busy_check());
        if ( a1 )
        {
          v6 = 0;
        }
        else
        {
          a1 = P((u8*)b_damage_mess_busy_check());
          v6 = a1 == nullptr;
        }
      }
      if ( v6 )
      {
        v7 = 0;
        v8 = 0;
        while ( v7 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
        {
          if ( !b_life_check(P(mem<u32>(G<s32>(0x805ABDF8) + v8 + 614724))) )
          {
            v9 = mem<u32>(G<s32>(0x805ABDF8) + v8 + 614724);
            if ( v9 >= 3 )
            {
              v10 = 43896 * v9 + 6;
              if ( mem<u16>(G<s32>(0x805ABDF8) + v10) != 2 )
                mem<u16>(G<s32>(0x805ABDF8) + v10) = 5;
            }
          }
          v8 += 4;
          ++v7;
        }
        mem<u32>(G<s32>(0x805ABDF8) + 1921536) &= ~4u;
        Se_On(0, 187, 0);
        v11 = 0;
        v12 = 0;
        while ( v11 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 1937804)) )
        {
          v13 = P((f32*)(G<s32>(0x805ABDF8) + 43896 * (mem<u32>(G<s32>(0x805ABDF8) + v12 + 1937808) + 3)));
          if ( b_get2d_adr( (f32)(mem<f32>(v13 + (18)) + mem<f32>(v13 + (21))), (f32)(mem<f32>(v13 + (19)) + mem<f32>(v13 + (22))), (f32)(mem<f32>(v13 + (20)) + mem<f32>(v13 + (23))), P(v25), P(&v24)) )
          {
            v26 = (s32)v25[0];
            v29 = (s32)(f32)(20.0f + v24);
            v27 = v26 ^ 0x80000000;
            v30 = v29 ^ 0x80000000;
            make_efc( 465, 0, 0, 0, 0, (f32)((f64)(s32)(((u32)(s64)(v27)) ^ 0x80000000)), (f32)((f64)(s32)(((u32)(s64)(v30)) ^ 0x80000000)), 0.0f, 1.0f);
          }
          v12 += 4;
          ++v11;
        }
        at<u32>(v5, 8) = 0;
        a1 = P((u8*)v5[2]);
        v5[2] = (u8)a1 + 1;
      }
      return (s32)a1;
    case 2u:
      a1 = P(mem<u32>(a1 + 8));
      at<u32>(v5, 8) = P(a1 + 1);
      if ( (s32)(a1 + 1) <= 30 )
        return (s32)a1;
      mem<u32>(G<s32>(0x805ABDF8) + 1921536) |= 8u;
      mem<u32>(G<s32>(0x805ABDF8) + 1921628) = 0;
      v14 = mem<u32>(G<s32>(0x805ABDF8) + 1937804);
      if ( v14 == 3 )
      {
        mem<u32>(G<s32>(0x805ABDF8) + 1937828) = 450;
      }
      else
      {
        if ( v14 >= 3 )
          goto LABEL_33;
        if ( v14 == 1 )
        {
          mem<u32>(G<s32>(0x805ABDF8) + 1937828) = 240;
          goto LABEL_34;
        }
        if ( v14 >= 1 )
          mem<u32>(G<s32>(0x805ABDF8) + 1937828) = 360;
        else
LABEL_33:
          mem<u32>(G<s32>(0x805ABDF8) + 1937828) = 540;
      }
LABEL_34:
      t->child_done = 0;
      make_fs_check_task(P(t));
      a1 = P((u8*)v5[2]);
      v5[2] = (u8)a1 + 1;
      return (s32)a1;
    case 3u:
      v15 = t->child_done;
      if ( v15 )
      {
        if ( v15 == 2 )
        {
          a1 = P((u8*)(mem<u32>(G<s32>(0x805ABDF8) + 1921536) & 0xFFFFFFF7));
          mem<u32>(G<s32>(0x805ABDF8) + 1921536) = P(a1);
          v5[2] = 10;
        }
        else if ( v15 == 1 )
        {
          mem<u32>(G<s32>(0x805ABDF8) + 1940960) = 2;
          ++mem<s32>(gc<u8>(0x804A3820));
          mem<s32>(gc<u8>(0x804A3820)) = P(b_max_counter_check(mem<s32>(gc<u8>(0x804A3820))));
          if ( mem<s32>(gc<u8>(0x804A3820)) == 100 )
            check_target_data(13);
          if ( mem<s32>(gc<u8>(0x804A3820)) >= 100 )
            flag_on(1326);
          if ( mem<s32>(gc<u8>(0x804A3820)) >= 50 )
            flag_on(1327);
          v16 = 0;
          at<u16>(v5, 146) = 0;
          v17 = 0;
          do
          {
            v18 = P(mem<u32>(gc<u8>(0x803356B0) + 4 * (mem<s16>(G<s32>(0x805ABDF8) + v17 + 2))));
            if ( v18 )
            {
              b_make_arc_tbl(at<u16>(v5, 146), mem<u16>(G<s32>(0x805ABDF8) + 614676) + at<u16>(v5, 146), P(v18));
              ++at<u16>(v5, 146);
            }
            ++v16;
            v17 += 43896;
          }
          while ( v16 < 3 );
          b_make_arc_tbl(at<u16>(v5, 146), mem<u16>(G<s32>(0x805ABDF8) + 614676) + at<u16>(v5, 146), "b_plfs");
          b_make_arc_tbl(++at<u16>(v5, 146), 99, nullptr);
          load_arc(0);
          a1 = P((u8*)v5[2]);
          v5[2] = (u8)a1 + 1;
        }
      }
      return (s32)a1;
    case 4u:
      a1 = P((u8*)arc_sync(0));
      if ( !a1 )
      {
        mem<u32>(G<s32>(0x805ABDF8) + 1940936) = 0;
        at<u32>(a2, 42764) = P(g_arcBase[mem<u32>(G<s32>(0x805ABDF8) + 614676) + at<s16>(v5, 146)]);
        btl_out_memory_info(P(mem<u32>(G<s32>(0x805ABDF8) + 614676) + at<s16>(v5, 146)));
        t->child_done = 0;
        make_fs_control_task(P(t));
        a1 = P((u8*)v5[2]);
        v5[2] = (u8)a1 + 1;
      }
      return (s32)a1;
    case 5u:
      if ( t->child_done )
      {
        mem<u32>(G<s32>(0x805ABDF8) + 1921536) &= ~8u;
        a1 = P((u8*)a1[2]);
        v5[2] = (u8)a1 + 1;
      }
      return (s32)a1;
    case 6u:
      v19 = 0;
      v20 = 0;
      while ( v19 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
      {
        v21 = mem<u32>(G<s32>(0x805ABDF8) + v20 + 614724);
        if ( v21 >= 3 && b_life_check(v21) )
          mem<u16>(G<s32>(0x805ABDF8) + 43896 * mem<u32>(G<s32>(0x805ABDF8) + v20 + 614724) + 6) = 5;
        v20 += 4;
        ++v19;
      }
      a1 = P((u8*)v5[2]);
      v5[2] = (u8)a1 + 1;
      return (s32)a1;
    case 7u:
      a1 = P((u8*)(G<s32>(0x805ABDF8) + 1900544));
      if ( mem<u32>(G<s32>(0x805ABDF8) + 1921636) )
      {
        v22 = 0;
      }
      else
      {
        a1 = P((u8*)b_mess_busy_check());
        if ( a1 )
        {
          v22 = 0;
        }
        else
        {
          a1 = P((u8*)b_damage_mess_busy_check());
          v22 = a1 == nullptr;
        }
      }
      if ( v22 )
      {
        mem<u32>(G<s32>(0x805ABDF8) + 616944) = 0;
        mem<u32>(G<s32>(0x805ABDF8) + 616948) = 0;
        a1 = P((u8*)(G<s32>(0x805ABDF8) + 589824));
        mem<u32>(G<s32>(0x805ABDF8) + 616952) = P(at<s16>(a2, 12));
        v5[1] = 110;
        v5[2] = 0;
      }
      return (s32)a1;
    case 0xAu:
      a1[1] = 31;
      return (s32)a1;
    default:
      return (s32)a1;
  }
}

// 80102320 b_act_trg__FP12_BATTLE_WORKP11BTL_FIGHTERP7task_st
s32 b_act_trg(u8* a1, u8* a2, task_st* t) {
    u8* v5 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;

  v5 = P(a1);
  v6 = (s8)a1[2];
  if ( v6 == 2 )
  {
    a1 = P((u8*)(G<s32>(0x805ABDF8) + 1900544));
    if ( mem<u32>(G<s32>(0x805ABDF8) + 1921636) )
    {
      v9 = 0;
    }
    else
    {
      a1 = P((u8*)b_mess_busy_check());
      if ( a1 )
      {
        v9 = 0;
      }
      else
      {
        a1 = P((u8*)b_damage_mess_busy_check());
        v9 = a1 == nullptr;
      }
    }
    if ( v9 )
    {
      mem<u32>(G<s32>(0x805ABDF8) + 616944) = P(at<s16>(a2, 10));
      mem<u32>(G<s32>(0x805ABDF8) + 616948) = P(at<s16>(a2, 8));
      mem<u32>(G<s32>(0x805ABDF8) + 616952) = P(at<s16>(a2, 12));
      mem<u32>(G<s32>(0x805ABDF8) + 1940936) = 0;
      t->child_done = 0;
      mem<u32>(b_make_task(P(mem<u32>(reinterpret_cast<u8*>(v5) + 232)), P(t), P(t->at<u32>(20) + 1)) + 140) = P(mem<u32>(G<s32>(0x805ABDF8) + 614712));
      a1 = P((u8*)v5[2]);
      v5[2] = (u8)a1 + 1;
    }
  }
  else if ( v6 >= 2 )
  {
    if ( v6 < 4 && t->child_done )
    {
      a1 = P((u8*)(G<s32>(0x805ABDF8) + 1900544));
      if ( mem<u32>(G<s32>(0x805ABDF8) + 1921636) )
      {
        v10 = 0;
      }
      else
      {
        a1 = P((u8*)b_mess_busy_check());
        if ( a1 )
        {
          v10 = 0;
        }
        else
        {
          a1 = P((u8*)b_damage_mess_busy_check());
          v10 = a1 == nullptr;
        }
      }
      if ( v10 )
      {
        v5[1] = 30;
        v5[2] = 0;
        return 30;
      }
    }
  }
  else if ( a1[2] )
  {
    if ( v6 >= 0 )
    {
      a1 = P((u8*)arc_sync(0));
      if ( !a1 )
      {
        at<u32>(a2, 42764) = P(g_arcBase[mem<u32>(G<s32>(0x805ABDF8) + 614676) + at<s16>(v5, 146)]);
        ++v5[2];
        return btl_out_memory_info(P(mem<u32>(G<s32>(0x805ABDF8) + 614676) + at<s16>(v5, 146)));
      }
    }
  }
  else
  {
    mem<u32>(G<s32>(0x805ABDF8) + 1940960) = 1;
    at<u16>(a2, 8) = P(at<u16>(a2, 2) + 111);
    at<u16>(a2, 10) = 0;
    v7 = at<s16>(a2, 2);
    if ( (u16)v7 || (v8 = at<u32>(a2, 584)) == 0 )
    {
      if ( v7 == 1 && at<u32>(a2, 584) == 2 )
        at<u16>(a2, 8) = 120;
    }
    else
    {
      at<u16>(a2, 8) = P(v8 + 117);
    }
    ++mem<s32>(gc<u8>(0x804A3810));
    mem<s32>(gc<u8>(0x804A3810)) = P(b_max_counter_check(mem<s32>(gc<u8>(0x804A3810))));
    recipe_trigger_used();  // port: recipes with fewer than three fighters
    if ( mem<s32>(gc<u8>(0x804A3810)) == 100 )
      check_target_data(14);
    at<u16>(v5, 146) = 0;
    b_make_arc_tbl2( at<u16>(v5, 146), mem<u16>(G<s32>(0x805ABDF8) + 614676) + at<u16>(v5, 146), P(mem<u32>(gc<u8>(0x80335670) + 4 * (7 * at<u32>(a2, 584) + (at<s16>(a2, 2))))));
    b_make_arc_tbl2(++at<u16>(v5, 146), 99, nullptr);
    load_arc(0);
    a1 = P((u8*)(v5[2] + 1));
    v5[2] = (u8)a1;
    v5[3] = 0;
  }
  return (s32)a1;
}

// 80102638 b_cool_down__FP12_BATTLE_WORKP11BTL_FIGHTERP7task_st
s32 b_cool_down(u8* a1, u8* a2, task_st* t) {
    u8* v4 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;

  v4 = P(a1);
  v6 = (s8)a1[2];
  if ( v6 == 2 )
  {
    ++at<u32>(a1, 136);
    while ( 1 )
    {
      a1 = P((u8*)b_seq(P(v4 + 44), P(t), at<s16>(a2, 12)));
      if ( !a1 )
        break;
      v7 = at<s16>(a1, 2);
      if ( v7 == 49 )
      {
        ++v4[2];
      }
      else if ( v7 == 71 )
      {
        if ( at<u16>(a1, 4) == 1 )
        {
          a2[48] = 0;
          a2[49] = 0;
          a2[50] = 0;
          a2[51] = 0;
        }
        else if ( !at<u16>(a1, 4) )
        {
          at<u32>(a2, 584) = 0;
          at<u32>(a2, 42596) = 1;
        }
      }
    }
  }
  else
  {
    if ( v6 < 2 )
    {
      if ( a1[2] )
      {
        if ( v6 >= 0 )
        {
          a1 = P((u8*)arc_sync(0));
          if ( !a1 )
          {
            b_seq_init( P(v4 + 44), P(mem<u32>((u32)((gc<u8>(0x8032B8FC))) + 4 * (27 * at<s16>(a2, 2) + at<u32>(a2, 584) + 24))), 1);
            a1 = P((u8*)v4[2]);
            v4[2] = (u8)a1 + 1;
          }
        }
      }
      else
      {
        set_string_dic(15, 6, 92);
        b_mess_entry(at<s16>(a2, 12), 0, 19, 0);
        b_make_arc_tbl(0, P(mem<u32>(G<s32>(0x805ABDF8) + 614676)), "b_hyper");
        b_make_arc_tbl(1, 99, nullptr);
        load_arc(0);
        a1 = P((u8*)v4[2]);
        v4[2] = (u8)a1 + 1;
      }
      return (s32)a1;
    }
    if ( v6 < 4 )
    {
      a1 = P((u8*)(G<s32>(0x805ABDF8) + 1900544));
      if ( mem<u32>(G<s32>(0x805ABDF8) + 1921636) )
      {
        v8 = 0;
      }
      else
      {
        a1 = P((u8*)b_mess_busy_check());
        if ( a1 )
        {
          v8 = 0;
        }
        else
        {
          a1 = P((u8*)b_damage_mess_busy_check());
          v8 = a1 == nullptr;
        }
      }
      if ( v8 )
      {
        at<u16>(v4, 152) = 1;
        if ( v4[1] == 67 )
        {
          v4[1] = 0;
          v4[2] = 0;
          return (s32)a1;
        }
        at<u32>(v4, 208) = 0;
        v9 = at<s16>(a2, 42842);
        if ( (v9 & 0x8000u) == 0 )
          at<u32>(v4, 208) = P(mem<u32>(gc<u8>(0x8034406C) + 2 * (46 * v9)));
        at<u32>(v4, 212) = 0;
        v10 = at<s16>(a2, 42844);
        if ( (v10 & 0x8000u) == 0 )
          at<u32>(v4, 212) = P(mem<u32>(gc<u8>(0x8034406C) + 2 * (46 * v10)));
        if ( mem<u8>(gc<u8>(0x804A3294)) <= 3 )
          at<u32>(v4, 216) = 0;
        else
          at<u32>(v4, 216) = P(reinterpret_cast<u32>(&b_player_chg));
        if ( g_option21C5 == 3 )
        {
          at<u32>(v4, 220) = P(reinterpret_cast<u32>(&b_z_hyper_mode));
        }
        else if ( g_option21C5 >= 3 )
        {
          if ( g_option21C5 == 5 )
          {
            at<u32>(v4, 220) = P(reinterpret_cast<u32>(&b_z_analyzer));
          }
          else
          {
            if ( g_option21C5 >= 5 )
            {
LABEL_48:
              at<u32>(v4, 220) = P(reinterpret_cast<u32>(&b_guard));
              goto LABEL_49;
            }
            at<u32>(v4, 220) = P(reinterpret_cast<u32>(&b_pl_z_esc));
          }
        }
        else if ( g_option21C5 == 1 )
        {
          at<u32>(v4, 220) = P(reinterpret_cast<u32>(&b_z_item));
        }
        else
        {
          if ( g_option21C5 )
            goto LABEL_48;
          at<u32>(v4, 220) = P(reinterpret_cast<u32>(&b_z_sub_tank));
        }
LABEL_49:
        at<u32>(v4, 224) = P(reinterpret_cast<u32>(&b_menu));
        at<u32>(v4, 228) = P(reinterpret_cast<u32>(&b_normal_attack));
        at<u32>(v4, 232) = P(mem<u32>((u32)((gc<u8>(0x8032B8FC))) + 4 * (27 * at<s16>(a2, 2) + 16)));
        mem<u32>(G<s32>(0x805ABDF8) + 1921536) |= 2u;
        v4[1] = 1;
        v4[2] = 0;
        return 1;
      }
    }
  }
  return (s32)a1;
}

// 801029E4 b_hyper_mode__FP12_BATTLE_WORKP11BTL_FIGHTERP7task_st
s32 b_hyper_mode(u8* a1, u8* a2, task_st* t) {
    u8* v5 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;
    u32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;

  v5 = P(a1);
  v6 = (s8)a1[2];
  if ( v6 != 2 )
  {
    if ( v6 < 2 )
    {
      if ( a1[2] )
      {
        if ( v6 >= 0 )
        {
          a1 = P((u8*)arc_sync(0));
          if ( !a1 )
          {
            v7 = at<s16>(a2, 2);
            v8 = ((v7 + 83 - at<s16>(v5, 156)) | (u32)(at<s16>(v5, 156) - (v7 + 83))) >> 31;
            if ( v7 == 5 && mem<u32>((u32)((gc<u8>(0x80345508))) + 4 * (11 * at<u32>(a2, 508) + 1)) == 39 )
              v8 = 1;
            b_seq_init(P(v5 + 44), P(mem<u32>((u32)((gc<u8>(0x8032B8FC))) + 4 * (27 * v7 + v8 + 23))), 1);
            at<u32>(v5, 204) = 2;
            at<u32>(a2, 552) = 0;
            a1 = P((u8*)v5[2]);
            v5[2] = (u8)a1 + 1;
          }
        }
      }
      else
      {
        b_stream_start(mem<s16>(gc<u8>(0x8031CB64) + 2 * (at<s16>(a2, 2))));
        at<u32>(a2, 540) = 0;
        at<u32>(a2, 544) = 0;
        at<u16>(a2, 528) = 100;
        at<u16>(a2, 530) = 100;
        at<u16>(a2, 532) = 100;
        at<u16>(a2, 534) = 100;
        set_string_dic(15, 6, at<s16>(v5, 156));
        b_mess_entry(at<s16>(a2, 12), 0, 19, 0);
        b_make_arc_tbl(0, P(mem<u32>(G<s32>(0x805ABDF8) + 614676)), "b_hyper");
        b_make_arc_tbl(1, 99, nullptr);
        load_arc(0);
        a1 = P((u8*)v5[2]);
        v5[2] = (u8)a1 + 1;
      }
      return (s32)a1;
    }
    if ( v6 >= 4 )
      return (s32)a1;
    a1 = P((u8*)(G<s32>(0x805ABDF8) + 1900544));
    if ( mem<u32>(G<s32>(0x805ABDF8) + 1921636) )
    {
      v10 = 0;
    }
    else
    {
      a1 = P((u8*)b_mess_busy_check());
      if ( a1 )
      {
        v10 = 0;
      }
      else
      {
        a1 = P((u8*)b_damage_mess_busy_check());
        v10 = a1 == nullptr;
      }
    }
    if ( !v10 )
      return (s32)a1;
    ++mem<u32>(G<s32>(0x805ABDF8) + 1940956);
    at<u32>(v5, 208) = 0;
    v11 = at<s16>(a2, 42842);
    if ( (v11 & 0x8000u) == 0 )
      at<u32>(v5, 208) = P(mem<u32>(gc<u8>(0x8034406C) + 2 * (46 * v11)));
    at<u32>(v5, 212) = 0;
    v12 = at<s16>(a2, 42844);
    if ( (v12 & 0x8000u) == 0 )
      at<u32>(v5, 212) = P(mem<u32>(gc<u8>(0x8034406C) + 2 * (46 * v12)));
    if ( mem<u8>(gc<u8>(0x804A3294)) <= 3 )
      at<u32>(v5, 216) = 0;
    else
      at<u32>(v5, 216) = P(reinterpret_cast<u32>(&b_player_chg));
    if ( g_option21C5 == 3 )
    {
      at<u32>(v5, 220) = P(reinterpret_cast<u32>(&b_z_hyper_mode));
    }
    else if ( g_option21C5 >= 3 )
    {
      if ( g_option21C5 == 5 )
      {
        at<u32>(v5, 220) = P(reinterpret_cast<u32>(&b_z_analyzer));
      }
      else
      {
        if ( g_option21C5 >= 5 )
        {
LABEL_52:
          at<u32>(v5, 220) = P(reinterpret_cast<u32>(&b_guard));
          goto LABEL_53;
        }
        at<u32>(v5, 220) = P(reinterpret_cast<u32>(&b_pl_z_esc));
      }
    }
    else if ( g_option21C5 == 1 )
    {
      at<u32>(v5, 220) = P(reinterpret_cast<u32>(&b_z_item));
    }
    else
    {
      if ( g_option21C5 )
        goto LABEL_52;
      at<u32>(v5, 220) = P(reinterpret_cast<u32>(&b_z_sub_tank));
    }
LABEL_53:
    at<u32>(v5, 224) = P(reinterpret_cast<u32>(&b_menu));
    at<u32>(v5, 228) = P(reinterpret_cast<u32>(&b_normal_attack));
    at<u32>(v5, 232) = P(mem<u32>((u32)((gc<u8>(0x8032B8FC))) + 4 * (27 * at<s16>(a2, 2) + 16)));
    mem<u32>(G<s32>(0x805ABDF8) + 1921536) |= 2u;
    at<u16>(v5, 154) = 1;
    v5[1] = 1;
    v5[2] = 0;
    return 1;
  }
  ++at<u32>(a1, 136);
  while ( 1 )
  {
    a1 = P((u8*)b_seq(P(v5 + 44), P(t), at<s16>(a2, 12)));
    if ( !a1 )
      break;
    v9 = at<s16>(a1, 2);
    if ( v9 == 49 )
    {
      at<u32>(v5, 204) = 1;
      make_efc( 50, 0, P(v5 + 204), 0, P(t), (f32)(at<f32>(a2, 72) + at<f32>(a2, 42856)), (f32)(at<f32>(a2, 76) + at<f32>(a2, 42860)), (f32)(at<f32>(a2, 80) + at<f32>(a2, 42864)), 1.0f);
      ++v5[2];
    }
    else if ( v9 == 71 )
    {
      if ( at<u16>(a1, 4) == 1 )
      {
        a2[48] = 1;
        a2[49] = 16;
        a2[50] = 16;
        a2[51] = 0;
      }
      else if ( !at<u16>(a1, 4) )
      {
        if ( at<s16>(v5, 156) == at<s16>(a2, 2) + 83 )
          at<u32>(a2, 584) = 1;
        else
          at<u32>(a2, 584) = 2;
        at<u32>(a2, 42596) = 1;
      }
    }
  }
  return (s32)a1;
}

// 80102E80 b_player_chg__FP12_BATTLE_WORKP11BTL_FIGHTERP7task_st
s32 b_player_chg(u8* a1, u8* a2, task_st* t) {
    u8* v5 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    f64 v12 = 0;
    s32 v13 = 0;

  v5 = P(a1);
  v6 = (s8)a1[2];
  if ( v6 == 2 )
  {
    v8 = a1[3];
    switch ( v8 )
    {
      case 0u:
        b_seq_init(P(a1 + 44), P((gc<u8>(0x8032BEB4))), 1);
        a1 = P((u8*)v5[3]);
        v5[3] = (u8)a1 + 1;
        return (s32)a1;
      case 1u:
        ++at<u32>(a1, 136);
        while ( 1 )
        {
          a1 = P((u8*)b_seq(P(v5 + 44), P(t), at<s16>(a2, 12)));
          if ( !a1 )
            break;
          if ( at<u16>(a1, 2) == 49 )
          {
            a1 = P((u8*)v5[3]);
            v5[3] = (u8)a1 + 1;
            return (s32)a1;
          }
        }
        return (s32)a1;
      case 2u:
        b_seq_init(P(a1 + 44), P((gc<u8>(0x8032BF24))), 1);
        a1 = P((u8*)v5[3]);
        v5[3] = (u8)a1 + 1;
        return (s32)a1;
      case 3u:
        ++at<u32>(a1, 136);
        while ( 1 )
        {
          a1 = P((u8*)b_seq(P(v5 + 44), P(t), at<s16>(a2, 12)));
          if ( !a1 )
            break;
          if ( at<u16>(a1, 2) == 49 )
          {
            a1 = P((u8*)v5[3]);
            v5[3] = (u8)a1 + 1;
            return (s32)a1;
          }
        }
        return (s32)a1;
      case 4u:
        mem<u32>(G<s32>(0x805ABDF8) + 1921632) = 1;
        v9 = at<u32>(a2, 276);
        b_player_to_fighter(at<s16>(a2, 12), at<s16>(a1, 160));
        at<u32>(a2, 276) = P(v9);
        at<u16>(a2, 238) = 0;
        b_make_arc_tbl( 0, mem<u16>(G<s32>(0x805ABDF8) + 614664) + 2 * at<u16>(a2, 12), P(mem<u32>(gc<u8>(0x8033553C) + 4 * (at<s16>(v5, 160)))));
        b_make_arc_tbl( 1, P(mem<u32>(G<s32>(0x805ABDF8) + 614664) + 2 * at<u16>(a2, 12) + 1), P(mem<u32>(gc<u8>(0x803355B4) + 4 * (mem<u32>((u32)((gc<u8>(0x80345508))) + 4 * (11 * at<u32>(a2, 508) + 1))))));
        b_make_arc_tbl(2, 99, nullptr);
        load_arc(0);
        a1 = P((u8*)v5[3]);
        v5[3] = (u8)a1 + 1;
        return (s32)a1;
      case 5u:
        a1 = P((u8*)arc_sync(0));
        if ( !a1 )
        {
          b_make_player_task(at<s16>(a2, 12), at<s16>(a2, 2), P(t));
          a1 = P((u8*)v5[3]);
          v5[3] = (u8)a1 + 1;
        }
        return (s32)a1;
      case 6u:
        at<u16>(a2, 6) = 1;
        at<u16>(a2, 8) = 1;
        a1 = P((u8*)a1[3]);
        v5[3] = (u8)a1 + 1;
        return (s32)a1;
      case 7u:
        if ( !at<u16>(a2, 6) )
          a1[3] = v8 + 1;
        return (s32)a1;
      case 8u:
        at<u32>(a2, 280) = P(at<u32>(a1, 168));
        make_speed_reel_chg(P(mem<u32>(G<s32>(0x805ABDF8) + 614876)));
        mem<u8>(G<s32>(0x805ABDF8) + 1921568) = P(mem<u32>(G<s32>(0x805ABDF8) + 614880));
        mem<u8>(G<s32>(0x805ABDF8) + 1921569) = P(mem<u32>(G<s32>(0x805ABDF8) + 614884));
        mem<u8>(G<s32>(0x805ABDF8) + 1921570) = P(mem<u32>(G<s32>(0x805ABDF8) + 614888));
        mem<u8>(G<s32>(0x805ABDF8) + 1921571) = P(mem<u32>(G<s32>(0x805ABDF8) + 614892));
        mem<u8>(G<s32>(0x805ABDF8) + 1921572) = P(mem<u32>(G<s32>(0x805ABDF8) + 614896));
        mem<u8>(G<s32>(0x805ABDF8) + 1921573) = P(mem<u32>(G<s32>(0x805ABDF8) + 614900));
        mem<u8>(G<s32>(0x805ABDF8) + 1921574) = P(mem<u32>(G<s32>(0x805ABDF8) + 614904));
        mem<u8>(G<s32>(0x805ABDF8) + 1921575) = P(mem<u32>(G<s32>(0x805ABDF8) + 614908));
        mem<u32>(G<s32>(0x805ABDF8) + 1921556) = 5;
        a1 = P((u8*)v5[3]);
        v5[3] = (u8)a1 + 1;
        return (s32)a1;
      case 9u:
        a1 = P((u8*)(G<s32>(0x805ABDF8) + 1900544));
        if ( mem<u32>(G<s32>(0x805ABDF8) + 1921556) == 1 )
          v5[3] = v8 + 1;
        return (s32)a1;
      case 0xAu:
        at<u32>(a1, 208) = 0;
        v10 = at<s16>(a2, 42842);
        if ( (v10 & 0x8000u) == 0 )
          at<u32>(a1, 208) = P(mem<u32>(gc<u8>(0x8034406C) + 2 * (46 * v10)));
        at<u32>(a1, 212) = 0;
        v11 = at<s16>(a2, 42844);
        if ( (v11 & 0x8000u) == 0 )
          at<u32>(a1, 212) = P(mem<u32>(gc<u8>(0x8034406C) + 2 * (46 * v11)));
        if ( mem<u8>(gc<u8>(0x804A3294)) <= 3 )
          at<u32>(a1, 216) = 0;
        else
          at<u32>(a1, 216) = P(reinterpret_cast<u32>(&b_player_chg));
        if ( g_option21C5 == 3 )
        {
          at<u32>(a1, 220) = P(reinterpret_cast<u32>(&b_z_hyper_mode));
          goto LABEL_82;
        }
        if ( g_option21C5 >= 3 )
        {
          if ( g_option21C5 == 5 )
          {
            at<u32>(a1, 220) = P(reinterpret_cast<u32>(&b_z_analyzer));
            goto LABEL_82;
          }
          if ( g_option21C5 < 5 )
          {
            at<u32>(a1, 220) = P(reinterpret_cast<u32>(&b_pl_z_esc));
            goto LABEL_82;
          }
        }
        else
        {
          if ( g_option21C5 == 1 )
          {
            at<u32>(a1, 220) = P(reinterpret_cast<u32>(&b_z_item));
            goto LABEL_82;
          }
          if ( !g_option21C5 )
          {
            at<u32>(a1, 220) = P(reinterpret_cast<u32>(&b_z_sub_tank));
            goto LABEL_82;
          }
        }
        at<u32>(a1, 220) = P(reinterpret_cast<u32>(&b_guard));
LABEL_82:
        at<u32>(a1, 224) = P(reinterpret_cast<u32>(&b_menu));
        at<u32>(a1, 228) = P(reinterpret_cast<u32>(&b_normal_attack));
        v12 = 1.0f;
        at<u32>(a1, 232) = P(mem<u32>((u32)((gc<u8>(0x8032B8FC))) + 4 * (27 * at<s16>(a2, 2) + 16)));
        mem<u32>(G<s32>(0x805ABDF8) + 1921552) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716));
        mem<u32>(G<s32>(0x805ABDF8) + 1921536) |= 2u;
        at<u16>(a2, 42878) = 1;
        at<u32>(a1, 204) = 1;
        make_efc( 50, 0, P(a1 + 204), 0, P(t), (f32)(at<f32>(a2, 72) + at<f32>(a2, 42856)), (f32)(at<f32>(a2, 76) + at<f32>(a2, 42860)), (f32)(at<f32>(a2, 80) + at<f32>(a2, 42864)), v12);
        if ( mem<u32>(G<s32>(0x805ABDF8) + 614716) )
          at<u32>(v5, 176) = 0;
        else
          at<u32>(v5, 176) = 1;
        at<u32>(v5, 180) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716) == 1);
        at<u32>(v5, 184) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716) == 2);
        at<u32>(v5, 188) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716) == 3);
        at<u32>(v5, 192) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716) == 4);
        at<u32>(v5, 196) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716) == 5);
        at<u32>(v5, 200) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716) == 6);
        v5[1] = 1;
        v5[2] = 0;
        at<u16>(v5, 152) = 0;
        at<u16>(v5, 154) = 0;
        a1 = P((u8*)1);
        break;
      default:
        return (s32)a1;
    }
  }
  else if ( v6 >= 2 )
  {
    if ( v6 < 4 )
    {
      a1 = P((u8*)(G<s32>(0x805ABDF8) + 1900544));
      if ( mem<u32>(G<s32>(0x805ABDF8) + 1921636) )
      {
        v13 = 0;
      }
      else
      {
        a1 = P((u8*)b_mess_busy_check());
        if ( a1 )
        {
          v13 = 0;
        }
        else
        {
          a1 = P((u8*)b_damage_mess_busy_check());
          v13 = a1 == nullptr;
        }
      }
      if ( v13 )
      {
        v5[1] = 1;
        v5[2] = 0;
        return 1;
      }
    }
  }
  else if ( a1[2] )
  {
    if ( v6 >= 0 )
    {
      v7 = t->child_done;
      if ( v7 )
      {
        if ( v7 == 2 )
        {
          if ( at<s16>(a2, 12) == mem<u32>(G<s32>(0x805ABDF8) + 614980) || at<s16>(a2, 2) == mem<u32>(G<s32>(0x805ABDF8) + 614988) )
          {
            b_operation_reset();
          }
          at<u32>(a2, 544) = 0;
          at<u32>(a2, 548) = 0;
          mem<u8>(gc<u8>(0x804A3295) + 1 * (mem<u32>(G<s32>(0x805ABDF8) + 614712))) = P(at<u16>(v5, 160));
          mem<u8>(gc<u8>(0x804A3295) + 1 * (at<s16>(v5, 162))) = P(at<u16>(a2, 2));
          at<u32>(v5, 204) = 2;
          a1 = P((u8*)v5[2]);
          v5[2] = (u8)a1 + 1;
          v5[3] = 0;
        }
        else if ( v7 == 1 )
        {
          mem<u32>(G<s32>(0x805ABDF8) + 1921552) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716));
          mem<u32>(G<s32>(0x805ABDF8) + 1921536) |= 2u;
          at<u32>(a1, 204) = 1;
          if ( mem<u32>(G<s32>(0x805ABDF8) + 614716) )
            at<u32>(a1, 176) = 0;
          else
            at<u32>(a1, 176) = 1;
          at<u32>(a1, 180) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716) == 1);
          at<u32>(a1, 184) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716) == 2);
          at<u32>(a1, 188) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716) == 3);
          at<u32>(a1, 192) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716) == 4);
          at<u32>(a1, 196) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716) == 5);
          at<u32>(a1, 200) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716) == 6);
          a1[1] = 1;
          a1[2] = 0;
          return 1;
        }
      }
    }
  }
  else if ( at<u16>(a1, 154) )
  {
    Se_On(0, 3, 0);
    a1 = P((u8*)b_mess_entry(at<s16>(a2, 12), 0, 30, 1));
    v5[2] = 3;
  }
  else
  {
    mem<u32>(G<s32>(0x805ABDF8) + 1921536) &= ~2u;
    at<u32>(a1, 204) = 0;
    mem<u32>(G<s32>(0x805ABDF8) + 1921552) = -1;
    at<u32>(a1, 176) = 0;
    at<u32>(a1, 180) = 0;
    at<u32>(a1, 184) = 0;
    at<u32>(a1, 188) = 0;
    at<u32>(a1, 192) = 0;
    at<u32>(a1, 196) = 0;
    at<u32>(a1, 200) = 0;
    at<u32>(a1, 168) = P(at<u32>(a2, 280));
    t->child_done = 0;
    b_make_player_chg_task(P(t));
    a1 = P((u8*)v5[2]);
    v5[2] = (u8)a1 + 1;
  }
  return (s32)a1;
}

// 80103804 b_guard__FP12_BATTLE_WORKP11BTL_FIGHTERP7task_st
s32 b_guard(u8* a1, u8* a2, task_st* t) {
    s32 result = 0;
    s32 v6 = 0;

  result = a1[2];
  if ( (s8)result == 1 )
  {
    if ( !at<u16>(a2, 6) )
      a1[2] = result + 1;
  }
  else if ( (s8)result >= 1 )
  {
    if ( (s8)result < 3 )
    {
      result = G<s32>(0x805ABDF8) + 1900544;
      if ( mem<u32>(G<s32>(0x805ABDF8) + 1921636) )
      {
        v6 = 0;
      }
      else
      {
        result = b_mess_busy_check();
        if ( result )
        {
          v6 = 0;
        }
        else
        {
          result = b_damage_mess_busy_check();
          v6 = result == 0;
        }
      }
      if ( v6 )
      {
        a1[1] = 110;
        a1[2] = 0;
        return 110;
      }
    }
  }
  else if ( (result & 0x80u) == 0 )
  {
    mem<u32>(G<s32>(0x805ABDF8) + 1921536) &= ~2u;
    at<u32>(a1, 204) = 2;
    mem<u32>(G<s32>(0x805ABDF8) + 1921552) = -1;
    at<u32>(a1, 176) = 3;
    at<u32>(a1, 180) = 3;
    at<u32>(a1, 184) = 3;
    at<u32>(a1, 188) = 3;
    at<u32>(a1, 192) = 3;
    at<u32>(a1, 196) = 3;
    at<u32>(a1, 200) = 3;
    mem<u32>(G<s32>(0x805ABDF8) + 614720) = 0;
    mem<u32>(G<s32>(0x805ABDF8) + 614876) = 10;
    mem<u32>(G<s32>(0x805ABDF8) + 1921540) |= 2u;
    at<u16>(a2, 6) = 9;
    set_string_dic(10, 10, 22);
    b_mess_entry2(at<s16>(a2, 12), 0, 0, 0, 80);
    ++a1[2];
  }
  return result;
}

// 8010399C b_z_sub_tank__FP12_BATTLE_WORKP11BTL_FIGHTERP7task_st
s32 b_z_sub_tank(u8* a1, u8* a2, task_st* t) {
    if ( !a1[2] && challenge_z_blocked(0) )  // port: challenge runs
      return challenge_z_refuse(a1);
    u8* v3 = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    char v9 = 0;

  v3 = P(a1);
  if ( a1[2] == 1 )
  {
    v4 = t->child_done;
    if ( v4 )
    {
      if ( v4 == 2 )
      {
        v5 = 0;
        mem<u32>(G<s32>(0x805ABDF8) + 614716) = P(mem<s8>(G<s32>(0x805ABDF8) + 589824 + 7 * mem<s8>(G<s32>(0x805ABDF8) + 614824) + 25002));
        mem<u32>(G<s32>(0x805ABDF8) + 614720) = 0;
        while ( 1 )
        {
          v8 = G<s32>(0x805ABDF8);
          v9 = mem<u8>(G<s32>(0x805ABDF8) + 7 * mem<s8>(G<s32>(0x805ABDF8) + 614824) + v5 + 614826);
          if ( v9 == -1 )
            break;
          v6 = v9;
          v7 = mem<u32>(G<s32>(0x805ABDF8) + 614720);
          ++v5;
          mem<u32>(G<s32>(0x805ABDF8) + 614720) = P(v7 + 1);
          mem<u32>(v8 + 4 * v7 + 614724) = P(v6);
        }
        mem<u32>(G<s32>(0x805ABDF8) + 1921548) = 0;
        at<u32>(v3, 204) = 2;
        mem<u32>(G<s32>(0x805ABDF8) + 1921552) = -1;
        at<u32>(v3, 176) = 3;
        at<u32>(v3, 180) = 3;
        at<u32>(v3, 184) = 3;
        at<u32>(v3, 188) = 3;
        at<u32>(v3, 192) = 3;
        at<u32>(v3, 196) = 3;
        at<u32>(v3, 200) = 3;
        a1 = P((u8*)at<s16>(v3, 158));
        at<u16>(a2, 8) = P((u16)a1);
        at<u16>(a2, 10) = 0;
        v3[1] = 100;
        v3[2] = 0;
      }
      else if ( v4 == 1 )
      {
        mem<u32>(G<s32>(0x805ABDF8) + 1921552) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716));
        mem<u32>(G<s32>(0x805ABDF8) + 1921536) |= 2u;
        if ( mem<u32>(G<s32>(0x805ABDF8) + 614716) )
          at<u32>(a1, 176) = 0;
        else
          at<u32>(a1, 176) = 1;
        at<u32>(a1, 180) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716) == 1);
        at<u32>(a1, 184) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716) == 2);
        at<u32>(a1, 188) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716) == 3);
        at<u32>(a1, 192) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716) == 4);
        at<u32>(a1, 196) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716) == 5);
        at<u32>(a1, 200) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716) == 6);
        mem<u32>(G<s32>(0x805ABDF8) + 614876) = 20;
        mem<u32>(G<s32>(0x805ABDF8) + 1921540) |= 2u;
        a1[1] = 1;
        a1[2] = 0;
        return 1;
      }
    }
  }
  else if ( !a1[2] )
  {
    mem<u32>(G<s32>(0x805ABDF8) + 1921536) &= ~2u;
    mem<u32>(G<s32>(0x805ABDF8) + 1921552) = -1;
    at<u32>(a1, 176) = 0;
    at<u32>(a1, 180) = 0;
    at<u32>(a1, 184) = 0;
    at<u32>(a1, 188) = 0;
    at<u32>(a1, 192) = 0;
    at<u32>(a1, 196) = 0;
    at<u32>(a1, 200) = 0;
    mem<u32>(G<s32>(0x805ABDF8) + 614876) = 15;
    mem<u32>(G<s32>(0x805ABDF8) + 1921540) |= 2u;
    t->child_done = 0;
    b_make_z_sub_tank_menu_task(P(t));
    a1 = P((u8*)v3[2]);
    v3[2] = (u8)a1 + 1;
  }
  return (s32)a1;
}

// 80103CDC b_z_item__FP12_BATTLE_WORKP11BTL_FIGHTERP7task_st
s32 b_z_item(u8* a1, u8* a2, task_st* t) {
    if ( !a1[2] && challenge_z_blocked(1) )  // port: challenge runs
      return challenge_z_refuse(a1);
    u8* v3 = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    char v9 = 0;

  v3 = P(a1);
  if ( a1[2] == 1 )
  {
    v4 = t->child_done;
    if ( v4 )
    {
      if ( v4 == 2 )
      {
        v5 = 0;
        mem<u32>(G<s32>(0x805ABDF8) + 614716) = P(mem<s8>(G<s32>(0x805ABDF8) + 589824 + 7 * mem<s8>(G<s32>(0x805ABDF8) + 614824) + 25002));
        mem<u32>(G<s32>(0x805ABDF8) + 614720) = 0;
        while ( 1 )
        {
          v8 = G<s32>(0x805ABDF8);
          v9 = mem<u8>(G<s32>(0x805ABDF8) + 7 * mem<s8>(G<s32>(0x805ABDF8) + 614824) + v5 + 614826);
          if ( v9 == -1 )
            break;
          v6 = v9;
          v7 = mem<u32>(G<s32>(0x805ABDF8) + 614720);
          ++v5;
          mem<u32>(G<s32>(0x805ABDF8) + 614720) = P(v7 + 1);
          mem<u32>(v8 + 4 * v7 + 614724) = P(v6);
        }
        at<u32>(v3, 204) = 2;
        mem<u32>(G<s32>(0x805ABDF8) + 1921552) = -1;
        at<u32>(v3, 176) = 3;
        at<u32>(v3, 180) = 3;
        at<u32>(v3, 184) = 3;
        at<u32>(v3, 188) = 3;
        at<u32>(v3, 192) = 3;
        at<u32>(v3, 196) = 3;
        at<u32>(v3, 200) = 3;
        at<u16>(a2, 8) = P(at<u16>(v3, 158));
        at<u16>(a2, 10) = 4;
        v3[1] = 100;
        v3[2] = 0;
        return 100;
      }
      else if ( v4 == 1 )
      {
        mem<u32>(G<s32>(0x805ABDF8) + 1921552) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716));
        mem<u32>(G<s32>(0x805ABDF8) + 1921536) |= 2u;
        if ( mem<u32>(G<s32>(0x805ABDF8) + 614716) )
          at<u32>(a1, 176) = 0;
        else
          at<u32>(a1, 176) = 1;
        at<u32>(a1, 180) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716) == 1);
        at<u32>(a1, 184) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716) == 2);
        at<u32>(a1, 188) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716) == 3);
        at<u32>(a1, 192) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716) == 4);
        at<u32>(a1, 196) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716) == 5);
        at<u32>(a1, 200) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716) == 6);
        mem<u32>(G<s32>(0x805ABDF8) + 614876) = 20;
        mem<u32>(G<s32>(0x805ABDF8) + 1921540) |= 2u;
        a1[1] = 1;
        a1[2] = 0;
        return 1;
      }
    }
  }
  else if ( !a1[2] )
  {
    mem<u32>(G<s32>(0x805ABDF8) + 1921536) &= ~2u;
    mem<u32>(G<s32>(0x805ABDF8) + 1921552) = -1;
    at<u32>(a1, 176) = 0;
    at<u32>(a1, 180) = 0;
    at<u32>(a1, 184) = 0;
    at<u32>(a1, 188) = 0;
    at<u32>(a1, 192) = 0;
    at<u32>(a1, 196) = 0;
    at<u32>(a1, 200) = 0;
    mem<u32>(G<s32>(0x805ABDF8) + 614876) = 15;
    mem<u32>(G<s32>(0x805ABDF8) + 1921540) |= 2u;
    t->child_done = 0;
    b_make_z_item_menu_task(P(t));
    a1 = P((u8*)v3[2]);
    v3[2] = (u8)a1 + 1;
  }
  return (s32)a1;
}

// 80104018 b_z_hyper_mode__FP12_BATTLE_WORKP11BTL_FIGHTERP7task_st
s32 b_z_hyper_mode(u8* a1, u8* a2, task_st* t) {
    u8* v3 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;

  v3 = P(a1);
  v5 = (s8)a1[2];
  if ( v5 == 1 )
  {
    a1 = P((u8*)(G<s32>(0x805ABDF8) + 1900544));
    if ( mem<u32>(G<s32>(0x805ABDF8) + 1921636) )
    {
      v6 = 0;
    }
    else
    {
      a1 = P((u8*)b_mess_busy_check());
      if ( a1 )
      {
        v6 = 0;
      }
      else
      {
        a1 = P((u8*)b_damage_mess_busy_check());
        v6 = a1 == nullptr;
      }
    }
    if ( v6 )
    {
      v3[1] = 1;
      v3[2] = 0;
      return 1;
    }
  }
  else if ( v5 >= 1 )
  {
    if ( v5 < 3 )
    {
      v7 = t->child_done;
      if ( v7 )
      {
        if ( v7 == 2 )
        {
          a1[1] = 65;
          a1[2] = 0;
          return 65;
        }
        else if ( v7 == 1 )
        {
          mem<u32>(G<s32>(0x805ABDF8) + 1921552) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716));
          mem<u32>(G<s32>(0x805ABDF8) + 1921536) |= 2u;
          if ( mem<u32>(G<s32>(0x805ABDF8) + 614716) )
            at<u32>(a1, 176) = 0;
          else
            at<u32>(a1, 176) = 1;
          at<u32>(a1, 180) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716) == 1);
          at<u32>(a1, 184) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716) == 2);
          at<u32>(a1, 188) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716) == 3);
          at<u32>(a1, 192) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716) == 4);
          at<u32>(a1, 196) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716) == 5);
          at<u32>(a1, 200) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716) == 6);
          a1[1] = 1;
          a1[2] = 0;
          return 1;
        }
      }
    }
  }
  else if ( v5 >= 0 )
  {
    if ( at<u16>(a1, 152) )
    {
      Se_On(0, 3, 0);
      b_mess_entry(at<s16>(a2, 12), 0, 33, 1);
      a1 = P((u8*)v3[2]);
      v3[2] = (u8)a1 + 1;
    }
    else if ( at<u32>(a2, 584) )
    {
      Se_On(0, 3, 0);
      b_mess_entry(at<s16>(a2, 12), 0, 26, 1);
      a1 = P((u8*)v3[2]);
      v3[2] = (u8)a1 + 1;
    }
    else if ( at<u32>(a2, 588) && challenge_z_blocked(3) )  // port: challenge runs
    {
      return challenge_z_refuse(a1);
    }
    else if ( at<u32>(a2, 588) )
    {
      mem<u32>(G<s32>(0x805ABDF8) + 1921536) &= ~2u;
      mem<u32>(G<s32>(0x805ABDF8) + 1921552) = -1;
      at<u32>(a1, 176) = 0;
      at<u32>(a1, 180) = 0;
      at<u32>(a1, 184) = 0;
      at<u32>(a1, 188) = 0;
      at<u32>(a1, 192) = 0;
      at<u32>(a1, 196) = 0;
      at<u32>(a1, 200) = 0;
      t->child_done = 0;
      b_make_z_hyper_menu_task(P(t));
      a1 = P((u8*)v3[2]);
      v3[2] = (u8)a1 + 2;
    }
    else
    {
      Se_On(0, 3, 0);
      b_mess_entry(at<s16>(a2, 12), 0, 15, 1);
      a1 = P((u8*)v3[2]);
      v3[2] = (u8)a1 + 1;
    }
  }
  return (s32)a1;
}

// 80104370 b_z_analyzer__FP12_BATTLE_WORKP11BTL_FIGHTERP7task_st
s32 b_z_analyzer(u8* a1, u8* a2, task_st* t) {
    u8* v3 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;

  v3 = P(a1);
  v6 = (s8)a1[2];
  if ( v6 == 1 )
  {
    a1 = P((u8*)(G<s32>(0x805ABDF8) + 1900544));
    if ( mem<u32>(G<s32>(0x805ABDF8) + 1921636) )
    {
      v10 = 0;
    }
    else
    {
      a1 = P((u8*)b_mess_busy_check());
      if ( a1 )
      {
        v10 = 0;
      }
      else
      {
        a1 = P((u8*)b_damage_mess_busy_check());
        v10 = a1 == nullptr;
      }
    }
    if ( v10 )
    {
      v3[1] = 1;
      v3[2] = 0;
      return 1;
    }
  }
  else if ( v6 >= 1 )
  {
    if ( v6 < 3 && t->child_done )
    {
      at<u32>(a1, 204) = 1;
      mem<u32>(G<s32>(0x805ABDF8) + 1921536) |= 2u;
      at<u32>(a1, 204) = 1;
      if ( mem<u32>(G<s32>(0x805ABDF8) + 614716) )
        at<u32>(a1, 176) = 0;
      else
        at<u32>(a1, 176) = 1;
      at<u32>(a1, 180) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716) == 1);
      at<u32>(a1, 184) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716) == 2);
      at<u32>(a1, 188) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716) == 3);
      at<u32>(a1, 192) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716) == 4);
      at<u32>(a1, 196) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716) == 5);
      at<u32>(a1, 200) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716) == 6);
      mem<u32>(G<s32>(0x805ABDF8) + 1921536) |= 1u;
      a1[1] = 1;
      a1[2] = 0;
      return 1;
    }
  }
  else if ( v6 >= 0 )
  {
    v7 = 0;
    v8 = 0;
    v9 = 0;
    while ( !b_life_check(v8) || !pl_fm_equip_check(mem<s16>(G<s32>(0x805ABDF8) + v9 + 2), 79) )
    {
      ++v8;
      v9 += 43896;
      if ( v8 >= 3 )
        goto LABEL_12;
    }
    v7 = 1;
LABEL_12:
    if ( v7 )
    {
      at<u32>(v3, 204) = 0;
      mem<u32>(G<s32>(0x805ABDF8) + 1921536) &= ~2u;
      mem<u32>(G<s32>(0x805ABDF8) + 1921552) = -1;
      at<u32>(v3, 176) = 0;
      at<u32>(v3, 180) = 0;
      at<u32>(v3, 184) = 0;
      at<u32>(v3, 188) = 0;
      at<u32>(v3, 192) = 0;
      at<u32>(v3, 196) = 0;
      at<u32>(v3, 200) = 0;
      mem<u32>(G<s32>(0x805ABDF8) + 1921536) &= ~1u;
      t->child_done = 0;
      b_make_z_analyzer_task(P(t));
      a1 = P((u8*)v3[2]);
      v3[2] = (u8)a1 + 2;
    }
    else
    {
      Se_On(0, 3, 0);
      b_mess_entry(at<s16>(a2, 12), 0, 25, 1);
      a1 = P((u8*)v3[2]);
      v3[2] = (u8)a1 + 1;
    }
  }
  return (s32)a1;
}

// 80104688 b_pl_z_esc__FP12_BATTLE_WORKP11BTL_FIGHTERP7task_st
s32 b_pl_z_esc(u8* a1, u8* a2, task_st* t) {
    u8* v4 = nullptr;
    s32 v5 = 0;

  v4 = P(a1);
  if ( a1[2] == 1 )
  {
    a1 = P((u8*)(G<s32>(0x805ABDF8) + 1900544));
    if ( mem<u32>(G<s32>(0x805ABDF8) + 1921636) )
    {
      v5 = 0;
    }
    else
    {
      a1 = P((u8*)b_mess_busy_check());
      if ( a1 )
      {
        v5 = 0;
      }
      else
      {
        a1 = P((u8*)b_damage_mess_busy_check());
        v5 = a1 == nullptr;
      }
    }
    if ( v5 )
    {
      v4[1] = 1;
      v4[2] = 0;
      return 1;
    }
  }
  else if ( !a1[2] )
  {
    if ( (mem<u16>(G<s32>(0x805ABDF8) + 614552) & 1) != 0 || challenge_blocks_escape() )  // port: challenge runs
    {
      Se_On(0, 3, 0);
      b_mess_entry(at<s16>(a2, 12), 0, 16, 1);
      a1 = P((u8*)v4[2]);
      v4[2] = (u8)a1 + 1;
    }
    else
    {
      at<u32>(a1, 220) = P(reinterpret_cast<u32>(&b_pl_esc));
      return 0x80100000u;
    }
  }
  return (s32)a1;
}

// 80104794 b_pl_esc__FP12_BATTLE_WORKP11BTL_FIGHTERP7task_st
s32 b_pl_esc(u8* a1, u8* a2, task_st* t) {
    u8* v3 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 i = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;

  v3 = P(a1);
  v5 = (s8)a1[2];
  if ( v5 == 2 )
  {
    a1 = P((u8*)(G<s32>(0x805ABDF8) + 1900544));
    if ( mem<u32>(G<s32>(0x805ABDF8) + 1921636) )
    {
      v21 = 0;
    }
    else
    {
      a1 = P((u8*)b_mess_busy_check());
      if ( a1 )
      {
        v21 = 0;
      }
      else
      {
        a1 = P((u8*)b_damage_mess_busy_check());
        v21 = a1 == nullptr;
      }
    }
    if ( v21 )
    {
      v3[1] = 110;
      v3[2] = 0;
      return 110;
    }
  }
  else if ( v5 >= 2 )
  {
    if ( v5 < 4 && at<u16>(a2, 6) == 11 )
    {
      mem<u32>(G<s32>(0x805ABDF8) + 616944) = 7;
      mem<u32>(G<s32>(0x805ABDF8) + 616948) = 0;
      mem<u32>(G<s32>(0x805ABDF8) + 616952) = P(at<s16>(a2, 12));
      mem<s32>(gc<u8>(0x804A3830)) = 1;
      a1 = P((u8*)(G<s32>(0x805ABDF8) + 1900544));
      mem<s32>(gc<u8>(0x804A3838)) /= 4;
      mem<u32>(G<s32>(0x805ABDF8) + 1921540) |= 8u;
      *v3 = 0;
      v3[1] = 0;
      v3[2] = 0;
    }
  }
  else if ( a1[2] )
  {
    if ( v5 >= 0 )
    {
      v6 = 0;
      v7 = 0;
      v8 = 0;
      v9 = 0;
      ++mem<u16>(G<s32>(0x805ABDF8) + 1921702);
      do
      {
        if ( b_life_check(v8) )
        {
          ++v6;
          v7 += mem<u32>(G<s32>(0x805ABDF8) + v9 + 324);
        }
        ++v8;
        v9 += 43896;
      }
      while ( v8 < 3 );
      v10 = v7 / v6;
      v11 = 0;
      v12 = 131688;
      v13 = 0;
      for ( i = 3; i < 7; ++i )
      {
        if ( b_life_check(i) )
        {
          ++v11;
          v13 += mem<u32>(G<s32>(0x805ABDF8) + v12 + 324);
        }
        v12 += 43896;
      }
      v15 = v10 - v13 / v11 + 2 * at<u32>(a2, 372) + 10 * mem<s16>(G<s32>(0x805ABDF8) + 1921702);
      v16 = v15 >= game_rand() % 100 + 1;
      v17 = 0;
      v18 = 0;
      do
      {
        if ( b_life_check(v17) && pl_fm_equip_check(mem<s16>(G<s32>(0x805ABDF8) + v18 + 2), 88) )
          v16 = 1;
        ++v17;
        v18 += 43896;
      }
      while ( v17 < 3 );
      if ( cheat_always_escape() )  // port: cheats
        v16 = 1;
      if ( v16 )
      {
        b_mess_entry(at<s16>(a2, 12), 0, 66, 1);
        mem<u32>(G<s32>(0x805ABDF8) + 1940936) = 0;
        b_stream_start(mem<s16>(gc<u8>(0x8031CB54) + 2 * (at<s16>(a2, 2))));
        v19 = 0;
        v20 = 0;
        do
        {
          if ( b_life_check(v19) )
          {
            mem<u32>(G<s32>(0x805ABDF8) + v20 + 552) &= ~4u;
            mem<u16>(G<s32>(0x805ABDF8) + v20 + 6) = 10;
          }
          ++v19;
          v20 += 43896;
        }
        while ( v19 < 3 );
        at<u16>(a2, 8) = 1;
        v3[2] += 2;
        a1 = P((u8*)b_max_counter_check(++mem<s32>(gc<u8>(0x804A38D4))));
        mem<s32>(gc<u8>(0x804A38D4)) = P((s32)a1);
        if ( (s32)a1 >= 10 )
          { flag_on(1330); return 0; }
      }
      else
      {
        mem<u32>(G<s32>(0x805ABDF8) + 614876) = 25;
        mem<u32>(G<s32>(0x805ABDF8) + 1921540) |= 2u;
        b_mess_entry(at<s16>(a2, 12), 0, 67, 1);
        a1 = P((u8*)v3[2]);
        v3[2] = (u8)a1 + 1;
      }
    }
  }
  else
  {
    mem<u32>(G<s32>(0x805ABDF8) + 1921536) &= ~2u;
    at<u32>(a1, 204) = 2;
    mem<u32>(G<s32>(0x805ABDF8) + 1921552) = -1;
    at<u32>(a1, 176) = 3;
    at<u32>(a1, 180) = 3;
    at<u32>(a1, 184) = 3;
    at<u32>(a1, 188) = 3;
    at<u32>(a1, 192) = 3;
    at<u32>(a1, 196) = 3;
    at<u32>(a1, 200) = 3;
    mem<u32>(G<s32>(0x805ABDF8) + 614720) = 0;
    a1 = P((u8*)a1[2]);
    v3[2] = (u8)a1 + 1;
  }
  return (s32)a1;
}

// 80104BB4 b_menu__FP12_BATTLE_WORKP11BTL_FIGHTERP7task_st
s32 b_menu(u8* a1, u8* a2, task_st* t) {
    u8* v3 = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    char v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    char v14 = 0;

  v3 = P(a1);
  if ( a1[2] == 1 )
  {
    v4 = t->child_done;
    if ( v4 )
    {
      switch ( v4 )
      {
        case 1:
          mem<u32>(G<s32>(0x805ABDF8) + 1921552) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716));
          mem<u32>(G<s32>(0x805ABDF8) + 1921536) |= 2u;
          if ( mem<u32>(G<s32>(0x805ABDF8) + 614716) )
            at<u32>(a1, 176) = 0;
          else
            at<u32>(a1, 176) = 1;
          at<u32>(a1, 180) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716) == 1);
          at<u32>(a1, 184) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716) == 2);
          at<u32>(a1, 188) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716) == 3);
          at<u32>(a1, 192) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716) == 4);
          at<u32>(a1, 196) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716) == 5);
          at<u32>(a1, 200) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716) == 6);
          mem<u32>(G<s32>(0x805ABDF8) + 614876) = 20;
          mem<u32>(G<s32>(0x805ABDF8) + 1921540) |= 2u;
          v3[1] = 1;
          v3[2] = 0;
          a1 = P((u8*)1);
          break;
        case 2:
          v5 = 0;
          mem<u32>(G<s32>(0x805ABDF8) + 614716) = P(mem<s8>(G<s32>(0x805ABDF8) + 589824 + 7 * mem<s8>(G<s32>(0x805ABDF8) + 614824) + 25002));
          mem<u32>(G<s32>(0x805ABDF8) + 614720) = 0;
          while ( 1 )
          {
            v8 = G<s32>(0x805ABDF8);
            v9 = mem<u8>(G<s32>(0x805ABDF8) + 7 * mem<s8>(G<s32>(0x805ABDF8) + 614824) + v5 + 614826);
            if ( v9 == -1 )
              break;
            v6 = v9;
            v7 = mem<u32>(G<s32>(0x805ABDF8) + 614720);
            ++v5;
            mem<u32>(G<s32>(0x805ABDF8) + 614720) = P(v7 + 1);
            mem<u32>(v8 + 4 * v7 + 614724) = P(v6);
          }
          mem<u32>(G<s32>(0x805ABDF8) + 1921548) = 0;
          at<u32>(v3, 204) = 2;
          mem<u32>(G<s32>(0x805ABDF8) + 1921552) = -1;
          at<u32>(v3, 176) = 3;
          at<u32>(v3, 180) = 3;
          at<u32>(v3, 184) = 3;
          at<u32>(v3, 188) = 3;
          at<u32>(v3, 192) = 3;
          at<u32>(v3, 196) = 3;
          at<u32>(v3, 200) = 3;
          a1 = P((u8*)at<s16>(v3, 158));
          at<u16>(a2, 8) = P((u16)a1);
          at<u16>(a2, 10) = 0;
          v3[1] = 100;
          v3[2] = 0;
          break;
        case 3:
          v10 = 0;
          mem<u32>(G<s32>(0x805ABDF8) + 614716) = P(mem<s8>(G<s32>(0x805ABDF8) + 589824 + 7 * mem<s8>(G<s32>(0x805ABDF8) + 614824) + 25002));
          mem<u32>(G<s32>(0x805ABDF8) + 614720) = 0;
          while ( 1 )
          {
            v13 = G<s32>(0x805ABDF8);
            v14 = mem<u8>(G<s32>(0x805ABDF8) + 7 * mem<s8>(G<s32>(0x805ABDF8) + 614824) + v10 + 614826);
            if ( v14 == -1 )
              break;
            v11 = v14;
            v12 = mem<u32>(G<s32>(0x805ABDF8) + 614720);
            ++v10;
            mem<u32>(G<s32>(0x805ABDF8) + 614720) = P(v12 + 1);
            mem<u32>(v13 + 4 * v12 + 614724) = P(v11);
          }
          at<u32>(v3, 204) = 2;
          mem<u32>(G<s32>(0x805ABDF8) + 1921552) = -1;
          at<u32>(v3, 176) = 3;
          at<u32>(v3, 180) = 3;
          at<u32>(v3, 184) = 3;
          at<u32>(v3, 188) = 3;
          at<u32>(v3, 192) = 3;
          at<u32>(v3, 196) = 3;
          at<u32>(v3, 200) = 3;
          at<u16>(a2, 8) = P(at<u16>(v3, 158));
          at<u16>(a2, 10) = 4;
          v3[1] = 100;
          v3[2] = 0;
          a1 = P((u8*)100);
          break;
        case 4:
          v3[1] = 80;
          v3[2] = 0;
          a1 = P((u8*)80);
          break;
        case 5:
          v3[1] = 65;
          v3[2] = 0;
          a1 = P((u8*)65);
          break;
        case 6:
          v3[1] = 90;
          v3[2] = 0;
          a1 = P((u8*)90);
          break;
        case 7:
          v3[1] = 85;
          v3[2] = 0;
          a1 = P((u8*)85);
          break;
        case 8:
          v3[1] = 66;
          v3[2] = 0;
          a1 = P((u8*)66);
          break;
        default:
          return (s32)a1;
      }
    }
  }
  else if ( !a1[2] )
  {
    mem<u32>(G<s32>(0x805ABDF8) + 1921536) &= ~2u;
    mem<u32>(G<s32>(0x805ABDF8) + 1921552) = -1;
    at<u32>(a1, 176) = 0;
    at<u32>(a1, 180) = 0;
    at<u32>(a1, 184) = 0;
    at<u32>(a1, 188) = 0;
    at<u32>(a1, 192) = 0;
    at<u32>(a1, 196) = 0;
    at<u32>(a1, 200) = 0;
    t->child_done = 0;
    b_make_menu_task(P(t));
    a1 = P((u8*)v3[2]);
    v3[2] = (u8)a1 + 1;
  }
  return (s32)a1;
}

// 80105028 b_player_turn__FP12_BATTLE_WORKP11BTL_FIGHTERP7task_st
s32 b_player_turn(u8* a1, u8* a2, task_st* t) {
    alignas(8) u8 frame_[96] = {};  // original stack layout
    Vec& v121 = *reinterpret_cast<Vec*>(frame_ + 8);
    Vec& v122 = *reinterpret_cast<Vec*>(frame_ + 20);
    f32 (&v123)[7] = *reinterpret_cast<f32 (*)[7]>(frame_ + 32);
    s32 v6 = 0;
    s32 v7 = 0;
    u8* v8 = nullptr;
    s32 v9 = 0;
    s32 v10 = 0;
    f32* v11 = nullptr;
    f64 v12 = 0;
    f64 v13 = 0;
    f64 v14 = 0;
    f64 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v19 = 0;
    u8* v20 = nullptr;
    u8* v21 = nullptr;
    s32 v22 = 0;
    u16* v23 = nullptr;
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
    u32 v39 = 0;
    s32 v40 = 0;
    s32 v41 = 0;
    s32 v42 = 0;
    s32 v43 = 0;
    s32 v44 = 0;
    s16 v45 = 0;
    s32 v46 = 0;
    s32 v47 = 0;
    s32 v48 = 0;
    s16 v49 = 0;
    s32 v50 = 0;
    s32 v51 = 0;
    s32 v52 = 0;
    s32 v53 = 0;
    s32 v54 = 0;
    f32* v55 = nullptr;
    s32 v56 = 0;
    s32 v57 = 0;
    s32 v58 = 0;
    s32 v59 = 0;
    s32 v60 = 0;
    s32 v61 = 0;
    s32 v62 = 0;
    u32* v63 = nullptr;
    s32 v64 = 0;
    s32 v65 = 0;
    s32 v66 = 0;
    u32 v67 = 0;
    s32 v68 = 0;
    u32 v69 = 0;
    s32 v70 = 0;
    s32 v71 = 0;
    s32 v72 = 0;
    s32 v73 = 0;
    s32 v74 = 0;
    s32 v75 = 0;
    s32 v76 = 0;
    f32* v77 = nullptr;
    s32 v78 = 0;
    s32 v79 = 0;
    s32 v80 = 0;
    s32 v81 = 0;
    s32 v82 = 0;
    s32 hangeki__FP11BTL_FIGHTERi = 0;
    s32 v84 = 0;
    s32 v85 = 0;
    s32 v86 = 0;
    s32 v87 = 0;
    s32 v88 = 0;
    s32 v89 = 0;
    char v90 = 0;
    s32 v91 = 0;
    s32 v92 = 0;
    s32 v93 = 0;
    s32 v94 = 0;
    s32 v95 = 0;
    s32 i = 0;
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
    s32 j = 0;
    s32 v114 = 0;
    s8 v115 = 0;
    s32 v116 = 0;
    s32 v117 = 0;
    s32 v118 = 0;
    s32 v119 = 0;
    s32 v120 = 0;

  switch ( a1[1] )
  {
    case 0u:
      if ( (at<u32>(a2, 552) & 0x10) != 0 )
      {
        at<u32>(a1, 208) = 0;
        v6 = at<s16>(a2, 42842);
        if ( (v6 & 0x8000u) == 0 )
          at<u32>(a1, 208) = P(mem<u32>(gc<u8>(0x8034406C) + 2 * (46 * v6)));
        at<u32>(a1, 212) = 0;
        v7 = at<s16>(a2, 42844);
        if ( (v7 & 0x8000u) == 0 )
          at<u32>(a1, 212) = P(mem<u32>(gc<u8>(0x8034406C) + 2 * (46 * v7)));
        if ( mem<u8>(gc<u8>(0x804A3294)) <= 3 )
          at<u32>(a1, 216) = 0;
        else
          at<u32>(a1, 216) = P(reinterpret_cast<u32>(&b_player_chg));
        if ( g_option21C5 == 3 )
        {
          at<u32>(a1, 220) = P(reinterpret_cast<u32>(&b_z_hyper_mode));
        }
        else if ( g_option21C5 >= 3 )
        {
          if ( g_option21C5 == 5 )
          {
            at<u32>(a1, 220) = P(reinterpret_cast<u32>(&b_z_analyzer));
          }
          else
          {
            if ( g_option21C5 >= 5 )
            {
LABEL_22:
              at<u32>(a1, 220) = P(reinterpret_cast<u32>(&b_guard));
              goto LABEL_23;
            }
            at<u32>(a1, 220) = P(reinterpret_cast<u32>(&b_pl_z_esc));
          }
        }
        else if ( g_option21C5 == 1 )
        {
          at<u32>(a1, 220) = P(reinterpret_cast<u32>(&b_z_item));
        }
        else
        {
          if ( g_option21C5 )
            goto LABEL_22;
          at<u32>(a1, 220) = P(reinterpret_cast<u32>(&b_z_sub_tank));
        }
LABEL_23:
        at<u32>(a1, 224) = P(reinterpret_cast<u32>(&b_menu));
        at<u32>(a1, 228) = P(reinterpret_cast<u32>(&b_normal_attack));
        at<u32>(a1, 232) = P(mem<u32>((u32)((gc<u8>(0x8032B8FC))) + 4 * (27 * at<s16>(a2, 2) + 16)));
        a1[1] = 4;
        a1[2] = 0;
        return b_set_navi_cockpit(P(a1), P(a2));
      }
      at<u32>(a1, 204) = 1;
      make_efc( 50, 0, P(a1 + 204), 0, P(t), (f32)(at<f32>(a2, 72) + at<f32>(a2, 42856)), (f32)(at<f32>(a2, 76) + at<f32>(a2, 42860)), (f32)(at<f32>(a2, 80) + at<f32>(a2, 42864)), 1.0f);
      v8 = P(a1);
      v9 = 0;
      v10 = 0;
      do
      {
        v11 = P((f32*)(G<s32>(0x805ABDF8) + v10));
        b_get_camera(P((u8*)v123));
        v122.x = v123[0] - mem<f32>(v11 + (18));
        v122.y = v123[1] - (f32)ppc_fmadds(mem<f32>(v11 + (25)), mem<f32>(v11 + (53)), mem<f32>(v11 + (19)));
        v122.z = v123[2] - mem<f32>(v11 + (20));
        PSVECNormalize(P(&v122), P(&v121));
        PSVECScale(P(&v121), P(&v121), (f32)(mem<f32>(v11 + (24)) * mem<f32>(v11 + (53))));
        v12 = (f32)(v121.x + mem<f32>(v11 + (18)));
        v13 = 1.0f;
        v121.x = v121.x + mem<f32>(v11 + (18));
        v14 = (f32)(v121.y + (f32)ppc_fmadds(mem<f32>(v11 + (25)), mem<f32>(v11 + (53)), mem<f32>(v11 + (19))));
        v121.y = v121.y + (f32)ppc_fmadds(mem<f32>(v11 + (25)), mem<f32>(v11 + (53)), mem<f32>(v11 + (19)));
        v15 = (f32)(v121.z + mem<f32>(v11 + (20)));
        v121.z = v121.z + mem<f32>(v11 + (20));
        at<u32>(v8, 176) = 0;
        make_efc(44, 0, P(v8 + 176), 0, P(t), v12, v14, v15, v13);
        ++v9;
        v8 += 4;
        v10 += 43896;
      }
      while ( v9 < 7 );
      b_make_target_list(1, P(mem<u32>(G<s32>(0x805ABDF8) + 614712)));
      mem<u32>(G<s32>(0x805ABDF8) + 614716) = P(mem<s8>(G<s32>(0x805ABDF8) + 589824 + 7 * mem<s8>(G<s32>(0x805ABDF8) + 614824) + 25002));
      mem<u32>(&a1[4 * mem<u32>(G<s32>(0x805ABDF8) + 614716) + 176]) = 1;
      mem<u32>(G<s32>(0x805ABDF8) + 1921552) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716));
      at<u16>(a1, 148) = 1;
      at<u32>(a1, 208) = 0;
      v16 = at<s16>(a2, 42842);
      if ( (v16 & 0x8000u) == 0 )
        at<u32>(a1, 208) = P(mem<u32>(gc<u8>(0x8034406C) + 2 * (46 * v16)));
      at<u32>(a1, 212) = 0;
      v17 = at<s16>(a2, 42844);
      if ( (v17 & 0x8000u) == 0 )
        at<u32>(a1, 212) = P(mem<u32>(gc<u8>(0x8034406C) + 2 * (46 * v17)));
      if ( mem<u8>(gc<u8>(0x804A3294)) <= 3 )
        at<u32>(a1, 216) = 0;
      else
        at<u32>(a1, 216) = P(reinterpret_cast<u32>(&b_player_chg));
      if ( g_option21C5 == 3 )
      {
        at<u32>(a1, 220) = P(reinterpret_cast<u32>(&b_z_hyper_mode));
        goto LABEL_46;
      }
      if ( g_option21C5 >= 3 )
      {
        if ( g_option21C5 == 5 )
        {
          at<u32>(a1, 220) = P(reinterpret_cast<u32>(&b_z_analyzer));
          goto LABEL_46;
        }
        if ( g_option21C5 < 5 )
        {
          at<u32>(a1, 220) = P(reinterpret_cast<u32>(&b_pl_z_esc));
          goto LABEL_46;
        }
      }
      else
      {
        if ( g_option21C5 == 1 )
        {
          at<u32>(a1, 220) = P(reinterpret_cast<u32>(&b_z_item));
          goto LABEL_46;
        }
        if ( !g_option21C5 )
        {
          at<u32>(a1, 220) = P(reinterpret_cast<u32>(&b_z_sub_tank));
          goto LABEL_46;
        }
      }
      at<u32>(a1, 220) = P(reinterpret_cast<u32>(&b_guard));
LABEL_46:
      at<u32>(a1, 224) = P(reinterpret_cast<u32>(&b_menu));
      at<u32>(a1, 228) = P(reinterpret_cast<u32>(&b_normal_attack));
      at<u32>(a1, 232) = P(mem<u32>((u32)((gc<u8>(0x8032B8FC))) + 4 * (27 * at<s16>(a2, 2) + 16)));
      mem<u32>(G<s32>(0x805ABDF8) + 1921536) |= 2u;
      at<u16>(a2, 42878) = 1;
      ++a1[1];
      return b_set_navi_cockpit(P(a1), P(a2));
    case 1u:
      if ( (g_pad[0].trig & 0x1000) != 0 )
      {
        at<u32>(a1, 172) = 0;
        mem<u32>(t) = reinterpret_cast<u32>(&battle_pause);
        return 0x80100000u;
      }
      if ( (g_pad[1].trig & 0x100) != 0 && !G<u8>(0x805ABDEC) && mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 53) > 0 )
      {
        a1[1] = 3;
        return b_set_navi_cockpit(P(a1), P(a2));
      }
      if ( at<u16>(a1, 148) )
      {
        v19 = mem<s8>(G<s32>(0x805ABDF8) + 614824);
        if ( (g_pad[0].repeat & 5) != 0 )
          ++mem<u8>(G<s32>(0x805ABDF8) + 614824);
        if ( (g_pad[0].repeat & 0xA) != 0 )
          --mem<u8>(G<s32>(0x805ABDF8) + 614824);
        if ( mem<s8>(G<s32>(0x805ABDF8) + 614824) >= mem<s8>(G<s32>(0x805ABDF8) + 614825) )
          mem<u8>(G<s32>(0x805ABDF8) + 614824) = 0;
        if ( mem<s8>(G<s32>(0x805ABDF8) + 614824) < 0 )
          mem<u8>(G<s32>(0x805ABDF8) + 614824) = P(mem<u8>(G<s32>(0x805ABDF8) + 614825) - 1);
        if ( mem<s8>(G<s32>(0x805ABDF8) + 614824) != v19 )
          Se_On(0, 0, 0);
        mem<u32>(G<s32>(0x805ABDF8) + 614716) = P(mem<s8>(G<s32>(0x805ABDF8) + 589824 + 7 * mem<s8>(G<s32>(0x805ABDF8) + 614824) + 25002));
        at<u32>(a2, 144) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716));
        mem<u32>(G<s32>(0x805ABDF8) + 1921552) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716));
        if ( mem<u32>(G<s32>(0x805ABDF8) + 614716) )
          at<u32>(a1, 176) = 0;
        else
          at<u32>(a1, 176) = 1;
        at<u32>(a1, 180) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716) == 1);
        at<u32>(a1, 184) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716) == 2);
        at<u32>(a1, 188) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716) == 3);
        at<u32>(a1, 192) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716) == 4);
        at<u32>(a1, 196) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716) == 5);
        at<u32>(a1, 200) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716) == 6);
      }
      v20 = P(a1);
      v21 = P(a2);
      v22 = 0;
      v23 = P((gc<u8>(0x805AB880)));
      do
      {
        if ( ((u16)g_pad[0].trig & mem<u16>(v23)) != 0 )
        {
          if ( at<u32>(v20, 208) && (v24 = at<u32>(a2, 42824), v25 = at<s16>(v21, 42868), v24 >= v25) )
          {
            at<u32>(a2, 42824) = P(v24 - v25);
            if ( mem<s16>(gc<u8>(0x8034406C) + 2 * (46 * at<s16>(v21, 42842) + 5)) )
            {
              if ( mem<u32>(G<s32>(0x805ABDF8) + 43896 * at<u32>(a2, 144) + 336) != 1 && mem<u8>(gc<u8>(0x804A3294)) >= 3 && (mem<u16>(G<s32>(0x805ABDF8) + 614552) & 2) == 0 )
              {
                if ( mem<u32>(G<s32>(0x805ABDF8) + 336) )
                {
                  v26 = mem<u32>(G<s32>(0x805ABDF8) + 552);
                  if ( (v26 & 4) == 0 && (v26 & 0x10) == 0 )
                  {
                    if ( mem<u32>(G<s32>(0x805ABDF8) + 44232) )
                    {
                      v27 = mem<u32>(G<s32>(0x805ABDF8) + 44448);
                      if ( (v27 & 4) == 0 && (v27 & 0x10) == 0 )
                      {
                        if ( mem<u32>(G<s32>(0x805ABDF8) + 88128) )
                        {
                          v28 = mem<u32>(G<s32>(0x805ABDF8) + 88344);
                          if ( (v28 & 4) == 0 && (v28 & 0x10) == 0 )
                            mem<u32>(G<s32>(0x805ABDF8) + 1921536) |= 4u;
                        }
                      }
                    }
                  }
                }
              }
              mem<u16>(G<s32>(0x805ABDF8) + 2 * mem<u32>(G<s32>(0x805ABDF8) + 614716) + 1921614) = 1;
              at<u16>(a1, 148) = 0;
            }
            call_fn<void>(mem<u32>(v20 + 4 * (52)), v22, at<s16>(v21, 42842), a2, t);
            at<u32>(v20, 208) = 0;
            at<u32>(a1, 224) = 0;
            at<u32>(a1, 216) = 0;
            at<u32>(a1, 220) = 0;
          }
          else
          {
            Se_On(0, 3, 0);
          }
        }
        ++v22;
        v20 += 4;
        v21 += 2;
        ++v23;
      }
      while ( v22 < 2 );
      if ( (g_pad[0].trig & 0x40) != 0 )
      {
        if ( !at<u32>(a1, 216) )
        {
LABEL_109:
          Se_On(0, 3, 0);
          return b_set_navi_cockpit(P(a1), P(a2));
        }
        a1[1] = 75;
        a1[2] = 0;
        call_fn<void>(mem<u32>(a1 + 4 * (54)), a1, a2, t);
      }
      else if ( (g_pad[0].trig & 0x10) != 0 )
      {
        if ( !at<u32>(a1, 220) )
          goto LABEL_109;
        a1[1] = 60;
        a1[2] = 0;
        call_fn<void>(mem<u32>(a1 + 4 * (55)), a1, a2, t);
      }
      else if ( (g_pad[0].trig & 0x200) != 0 )
      {
        if ( at<u32>(a1, 224) )
        {
          a1[1] = 70;
          a1[2] = 0;
          call_fn<void>(mem<u32>(a1 + 4 * (56)), a1, a2, t);
        }
        else
        {
          v29 = at<u16>(a2, 2) == 1 && at<u32>(a2, 584) == 2 && at<s16>(a2, 12) < 3;
          if ( v29 && at<u16>(a2, 6) == 14 )
          {
            v30 = at<s16>(a2, 42906);
            at<u16>(a2, 42906) = P(v30 + 1);
            mem<u32>(&a2[4 * v30 + 42908]) = 512;
          }
          at<u16>(a2, 150) = -16384;
          mem<u32>(G<s32>(0x805ABDF8) + 1921536) &= ~2u;
          at<u32>(a1, 204) = 2;
          mem<u32>(G<s32>(0x805ABDF8) + 1921552) = -1;
          at<u32>(a1, 176) = 3;
          at<u32>(a1, 180) = 3;
          at<u32>(a1, 184) = 3;
          at<u32>(a1, 188) = 3;
          at<u32>(a1, 192) = 3;
          at<u32>(a1, 196) = 3;
          at<u32>(a1, 200) = 3;
          mem<u32>(G<s32>(0x805ABDF8) + 1921536) &= ~4u;
          a1[1] = 49;
          a1[2] = 0;
        }
      }
      else if ( (g_pad[0].trig & 0x20) != 0 )
      {
        if ( at<s32>(a2, 42824) < 50 || axl_trigger_refused(a2) )  // port: Axl's forms
          goto LABEL_109;
        v31 = at<u16>(a2, 2) == 1 && at<u32>(a2, 584) == 2 && at<s16>(a2, 12) < 3;
        if ( v31 && at<u16>(a2, 6) == 14 )
        {
          v32 = at<s16>(a2, 42906);
          at<u16>(a2, 42906) = P(v32 + 1);
          mem<u32>(&a2[4 * v32 + 42908]) = 512;
        }
        v33 = 30;
        mem<u32>(G<s32>(0x805ABDF8) + 1921536) &= ~2u;
        v34 = at<s16>(a1, 164);
        if ( v34 == 1 )
        {
          v33 = 23;
        }
        else if ( v34 == 2 )
        {
          v33 = 15;
        }
        mem<u32>(G<s32>(0x805ABDF8) + 614876) = P(v33);
        at<u32>(a1, 204) = 2;
        mem<u32>(G<s32>(0x805ABDF8) + 1921552) = -1;
        at<u32>(a1, 176) = 3;
        at<u32>(a1, 180) = 3;
        at<u32>(a1, 184) = 3;
        at<u32>(a1, 188) = 3;
        at<u32>(a1, 192) = 3;
        at<u32>(a1, 196) = 3;
        at<u32>(a1, 200) = 3;
        at<u32>(a2, 144) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716));
        mem<u32>(G<s32>(0x805ABDF8) + 614720) = 1;
        if ( b_life_check(P(mem<u32>(G<s32>(0x805ABDF8) + 614716))) )
          mem<u32>(G<s32>(0x805ABDF8) + 1921540) |= 2u;
        if ( mem<u32>(G<s32>(0x805ABDF8) + 43896 * at<u32>(a2, 144) + 336) != 1 && mem<u8>(gc<u8>(0x804A3294)) >= 3 && (mem<u16>(G<s32>(0x805ABDF8) + 614552) & 2) == 0 )
        {
          if ( mem<u32>(G<s32>(0x805ABDF8) + 336) )
          {
            v35 = mem<u32>(G<s32>(0x805ABDF8) + 552);
            if ( (v35 & 4) == 0 && (v35 & 0x10) == 0 )
            {
              if ( mem<u32>(G<s32>(0x805ABDF8) + 44232) )
              {
                v36 = mem<u32>(G<s32>(0x805ABDF8) + 44448);
                if ( (v36 & 4) == 0 && (v36 & 0x10) == 0 )
                {
                  if ( mem<u32>(G<s32>(0x805ABDF8) + 88128) )
                  {
                    v37 = mem<u32>(G<s32>(0x805ABDF8) + 88344);
                    if ( (v37 & 4) == 0 && (v37 & 0x10) == 0 )
                      mem<u32>(G<s32>(0x805ABDF8) + 1921536) |= 4u;
                  }
                }
              }
            }
          }
        }
        a1[1] = 20;
        a1[2] = 0;
      }
      else if ( (g_pad[0].trig & 0x100) != 0 )
      {
        v38 = at<s16>(a2, 42840);
        if ( at<u16>(a2, 2) == 2 )
        {
          if ( v38 == 33 )
          {
            if ( at<s32>(a2, 42824) >= 75 )
              v38 = 38;
          }
          else if ( v38 >= 33 )
          {
            if ( v38 == 35 )
            {
              v39 = game_rand();
              v38 = rol32((v39 << 30) - (v39 >> 31), 2) + (v39 >> 31) + 36;
            }
            else if ( v38 < 35 && at<s32>(a2, 42824) >= 75 )
            {
              v38 = 39;
            }
          }
          else if ( v38 == 31 )
          {
            if ( at<s32>(a2, 42824) >= 75 )
              v38 = 36;
          }
          else if ( v38 >= 31 && at<s32>(a2, 42824) >= 75 )
          {
            v38 = 37;
          }
        }
        Se_On(0, 138, 0);
        v40 = 20;
        mem<u32>(G<s32>(0x805ABDF8) + 1921536) &= ~2u;
        v41 = at<s16>(a1, 164);
        if ( v41 == 1 )
        {
          v40 = 15;
        }
        else if ( v41 == 2 )
        {
          v40 = 10;
        }
        if ( mem<u32>(G<s32>(0x805ABDF8) + 614876) != v40 )
        {
          mem<u32>(G<s32>(0x805ABDF8) + 614876) = P(v40);
          if ( b_life_check(P(mem<u32>(G<s32>(0x805ABDF8) + 614716))) )
            mem<u32>(G<s32>(0x805ABDF8) + 1921540) |= 2u;
        }
        if ( loword(mem<s32>(gc<u8>(0x80335918) + 4 * (9 * v38 + 6))) == 5 )
        {
          v42 = 0;
          v43 = 0;
          mem<u32>(G<s32>(0x805ABDF8) + 614720) = 0;
          v44 = 2;
          do
          {
            v45 = mem<u16>(G<s32>(0x805ABDF8) + 43896 * (v42 + 3));
            if ( v45 && (v45 & 1) != 0 && (v45 & 0x10) == 0 )
            {
              mem<u16>(G<s32>(0x805ABDF8) + v43 + 1921620) = 1;
              v46 = G<s32>(0x805ABDF8);
              v47 = mem<u32>(G<s32>(0x805ABDF8) + 614720);
              mem<u32>(G<s32>(0x805ABDF8) + 614720) = P(v47 + 1);
              mem<u32>(v46 + 4 * v47 + 614724) = P(v42 + 3);
            }
            v48 = v43 + 2;
            v49 = mem<u16>(G<s32>(0x805ABDF8) + 43896 * (v42 + 4));
            if ( v49 && (v49 & 1) != 0 && (v49 & 0x10) == 0 )
            {
              mem<u16>(G<s32>(0x805ABDF8) + v48 + 1921620) = 1;
              v50 = G<s32>(0x805ABDF8);
              v51 = mem<u32>(G<s32>(0x805ABDF8) + 614720);
              mem<u32>(G<s32>(0x805ABDF8) + 614720) = P(v51 + 1);
              mem<u32>(v50 + 4 * v51 + 614724) = P(v42 + 4);
            }
            v43 = v48 + 2;
            v42 += 2;
            --v44;
          }
          while ( v44 );
        }
        else
        {
          mem<u32>(G<s32>(0x805ABDF8) + 614720) = 1;
          mem<u32>(G<s32>(0x805ABDF8) + 614724) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716));
          mem<u16>(G<s32>(0x805ABDF8) + 1900544 + 2 * mem<u32>(G<s32>(0x805ABDF8) + 614716) + 21070) = 1;
        }
        v52 = 0;
        at<u32>(a1, 204) = 2;
        v53 = 0;
        mem<u32>(G<s32>(0x805ABDF8) + 1921552) = -1;
        at<u32>(a1, 176) = 3;
        at<u32>(a1, 180) = 3;
        at<u32>(a1, 184) = 3;
        at<u32>(a1, 188) = 3;
        at<u32>(a1, 192) = 3;
        at<u32>(a1, 196) = 3;
        at<u32>(a1, 200) = 3;
        while ( v52 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
        {
          ++v52;
          v54 = mem<u32>(G<s32>(0x805ABDF8) + v53 + 614724);
          v53 += 4;
          mem<u32>(&a1[4 * v54 + 176]) = 2;
        }
        at<u16>(a2, 8) = P(v38);
        at<u16>(a2, 10) = 0;
        at<u32>(a2, 144) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716));
        v55 = P((f32*)(G<s32>(0x805ABDF8) + 43896 * mem<u32>(G<s32>(0x805ABDF8) + 614716)));
        at<f32>(a2, 132) = mem<f32>(v55 + (18)) + (f32)(mem<f32>(v55 + (51)) + at<f32>(a2, 204));
        at<f32>(a2, 136) = at<f32>(a2, 76);
        at<f32>(a2, 140) = mem<f32>(v55 + (20));
        if ( mem<u32>(G<s32>(0x805ABDF8) + 43896 * at<u32>(a2, 144) + 336) != 1 && mem<u8>(gc<u8>(0x804A3294)) >= 3 && (mem<u16>(G<s32>(0x805ABDF8) + 614552) & 2) == 0 )
        {
          if ( mem<u32>(G<s32>(0x805ABDF8) + 336) )
          {
            v56 = mem<u32>(G<s32>(0x805ABDF8) + 552);
            if ( (v56 & 4) == 0 && (v56 & 0x10) == 0 )
            {
              if ( mem<u32>(G<s32>(0x805ABDF8) + 44232) )
              {
                v57 = mem<u32>(G<s32>(0x805ABDF8) + 44448);
                if ( (v57 & 4) == 0 && (v57 & 0x10) == 0 )
                {
                  if ( mem<u32>(G<s32>(0x805ABDF8) + 88128) )
                  {
                    v58 = mem<u32>(G<s32>(0x805ABDF8) + 88344);
                    if ( (v58 & 4) == 0 && (v58 & 0x10) == 0 )
                      mem<u32>(G<s32>(0x805ABDF8) + 1921536) |= 4u;
                  }
                }
              }
            }
          }
        }
        v59 = at<u16>(a2, 2) == 1 && at<u32>(a2, 584) == 2 && at<s16>(a2, 12) < 3;
        if ( v59 && at<u16>(a2, 6) == 14 )
        {
          v60 = at<s16>(a2, 42906);
          at<u16>(a2, 42906) = P(v60 + 1);
          mem<u32>(&a2[4 * v60 + 42908]) = 256;
          v61 = at<s16>(a2, 42906);
          at<u16>(a2, 42906) = P(v61 + 1);
          mem<u32>(&a2[4 * v61 + 42908]) = 512;
          a1[1] = 29;
          a1[2] = 0;
        }
        else
        {
          a1[1] = 10;
          a1[2] = 0;
          call_fn<void>(mem<u32>(a1 + 4 * (57)), a1, a2, t);
        }
      }
      return b_set_navi_cockpit(P(a1), P(a2));
    case 2u:
      v62 = t->child_done;
      if ( v62 == 1 )
      {
        a1[1] = 1;
      }
      else if ( v62 == -1 )
      {
        a1[1] = 3;
      }
      return b_set_navi_cockpit(P(a1), P(a2));
    case 3u:
      at<u32>(a1, 204) = 2;
      mem<u32>(G<s32>(0x805ABDF8) + 1921552) = -1;
      at<u32>(a1, 176) = 3;
      at<u32>(a1, 180) = 3;
      at<u32>(a1, 184) = 3;
      at<u32>(a1, 188) = 3;
      at<u32>(a1, 192) = 3;
      at<u32>(a1, 196) = 3;
      at<u32>(a1, 200) = 3;
      v63 = P((u32*)(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 28 * mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 53) + 64));
      at<u16>(a1, 144) = P(mem<u32>(v63 + (4)));
      at<u32>(a1, 16) = P(mem<u32>(v63 + (5)));
      at<u32>(a1, 20) = P(mem<u32>(v63 + (6)));
      mem<u32>(t) = mem<u32>(gc<u8>(0x8031CB10) + 4 * (at<s16>(a1, 144)));
      *a1 = 0;
      a1[1] = 0;
      a1[2] = 0;
      mem<u32>(G<s32>(0x805ABDF8) + 1921536) &= ~2u;
      mem<u32>(G<s32>(0x805ABDF8) + 1921536) &= ~4u;
      return b_set_navi_cockpit(P(a1), P(a2));
    case 4u:
      if ( at<u32>(a2, 576) && mem<u32>(G<s32>(0x805ABDF8) + 614976) )
      {
        mem<u32>(G<s32>(0x805ABDF8) + 614720) = 1;
        v64 = mem<u32>(G<s32>(0x805ABDF8) + 614988);
        mem<u32>(G<s32>(0x805ABDF8) + 614716) = P(v64);
        mem<u32>(G<s32>(0x805ABDF8) + 614724) = P(v64);
        if ( mem<s32>(G<s32>(0x805ABDF8) + 614988) >= 3 )
        {
          v65 = at<s16>(a2, 2);
          v66 = at<s16>(a2, 42840);
          if ( v65 == 2 )
          {
            if ( v66 == 33 )
            {
              if ( at<s32>(a2, 42824) >= 75 )
                v66 = set_loword(v66, 38);
            }
            else if ( v66 >= 33 )
            {
              if ( v66 == 35 )
              {
                v67 = game_rand();
                v66 = rol32((v67 << 30) - (v67 >> 31), 2) + (v67 >> 31) + 36;
              }
              else if ( v66 < 35 && at<s32>(a2, 42824) >= 75 )
              {
                v66 = set_loword(v66, 39);
              }
            }
            else if ( v66 == 31 )
            {
              if ( at<s32>(a2, 42824) >= 75 )
                v66 = set_loword(v66, 36);
            }
            else if ( v66 >= 31 && at<s32>(a2, 42824) >= 75 )
            {
              v66 = set_loword(v66, 37);
            }
          }
          at<u16>(a2, 8) = P(v66);
        }
        else
        {
          at<u16>(a2, 8) = P(at<u16>(a2, 42848));
        }
      }
      else
      {
        if ( game_rand() % 100 < 50 )
        {
          v68 = at<s16>(a2, 42840);
          if ( at<u16>(a2, 2) == 2 )
          {
            if ( v68 == 33 )
            {
              if ( at<s32>(a2, 42824) >= 75 )
                v68 = set_loword(v68, 38);
            }
            else if ( v68 >= 33 )
            {
              if ( v68 == 35 )
              {
                v69 = game_rand();
                v68 = rol32((v69 << 30) - (v69 >> 31), 2) + (v69 >> 31) + 36;
              }
              else if ( v68 < 35 && at<s32>(a2, 42824) >= 75 )
              {
                v68 = set_loword(v68, 39);
              }
            }
            else if ( v68 == 31 )
            {
              if ( at<s32>(a2, 42824) >= 75 )
                v68 = set_loword(v68, 36);
            }
            else if ( v68 >= 31 && at<s32>(a2, 42824) >= 75 )
            {
              v68 = set_loword(v68, 37);
            }
          }
          at<u16>(a2, 8) = P(v68);
          b_make_target_list( loword(mem<s32>(gc<u8>(0x80335918) + 4 * (9 * at<s16>(a2, 8) + 6))), P(mem<u32>(G<s32>(0x805ABDF8) + 614712)));
        }
        else
        {
          b_make_target_list( loword(mem<s32>(gc<u8>(0x80335918) + 4 * (9 * at<s16>(a2, 42848) + 6))), P(mem<u32>(G<s32>(0x805ABDF8) + 614712)));
          at<u16>(a2, 8) = P(at<u16>(a2, 42848));
        }
        v70 = game_rand();
        v71 = 0;
        v72 = mem<s8>(G<s32>(0x805ABDF8) + 614825);
        mem<u32>(G<s32>(0x805ABDF8) + 614720) = 0;
        v73 = 7 * (v70 % v72);
        while ( 1 )
        {
          v74 = G<s32>(0x805ABDF8);
          v75 = mem<s8>(v73 + G<s32>(0x805ABDF8) + v71 + 614826);
          if ( v75 == -1 )
            break;
          ++v71;
          v76 = mem<u32>(G<s32>(0x805ABDF8) + 614720);
          mem<u32>(G<s32>(0x805ABDF8) + 614720) = P(v76 + 1);
          mem<u32>(v74 + 4 * v76 + 614724) = P(v75);
        }
        mem<u32>(G<s32>(0x805ABDF8) + 614716) = P(mem<u32>(G<s32>(0x805ABDF8) + 614724));
      }
      ++a1[1];
      return b_set_navi_cockpit(P(a1), P(a2));
    case 5u:
      mem<u32>(G<s32>(0x805ABDF8) + 614876) = 20;
      mem<u32>(G<s32>(0x805ABDF8) + 1921540) |= 2u;
      at<u16>(a2, 10) = 0;
      at<u32>(a2, 144) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716));
      v77 = P((f32*)(G<s32>(0x805ABDF8) + 43896 * mem<u32>(G<s32>(0x805ABDF8) + 614716)));
      at<f32>(a2, 132) = mem<f32>(v77 + (18)) + (f32)(mem<f32>(v77 + (51)) + at<f32>(a2, 204));
      at<f32>(a2, 136) = at<f32>(a2, 76);
      at<f32>(a2, 140) = mem<f32>(v77 + (20));
      a1[1] = 10;
      a1[2] = 0;
      call_fn<void>(mem<u32>(a1 + 4 * (57)), a1, a2, t);
      return b_set_navi_cockpit(P(a1), P(a2));
    case 9u:
      if ( mem<u32>(G<s32>(0x805ABDF8) + 1921636) )
      {
        v78 = 0;
      }
      else if ( b_mess_busy_check() )
      {
        v78 = 0;
      }
      else
      {
        v78 = b_damage_mess_busy_check() == 0;
      }
      if ( v78 )
        a1[1] = 110;
      return b_set_navi_cockpit(P(a1), P(a2));
    case 0xAu:
      call_fn<void>(mem<u32>(a1 + 4 * (57)), a1, a2, t);
      return b_set_navi_cockpit(P(a1), P(a2));
    case 0x14u:
      b_act_trg(P(a1), P(a2), P(t));
      return b_set_navi_cockpit(P(a1), P(a2));
    case 0x1Du:
      if ( mem<u32>(G<s32>(0x805ABDF8) + 1921636) )
      {
        v79 = 0;
      }
      else if ( b_mess_busy_check() )
      {
        v79 = 0;
      }
      else
      {
        v79 = b_damage_mess_busy_check() == 0;
      }
      if ( v79 )
        ++a1[1];
      return b_set_navi_cockpit(P(a1), P(a2));
    case 0x1Eu:
      v80 = mem<u32>(G<s32>(0x805ABDF8) + 1937856) + mem<u32>(G<s32>(0x805ABDF8) + 1937860) + mem<u32>(G<s32>(0x805ABDF8) + 1937864) + mem<u32>(G<s32>(0x805ABDF8) + 1937868);
      if ( v80 >= 3000 )
        flag_on(1260);
      if ( v80 >= 5000 )
        flag_on(1261);
      if ( v80 >= 10000 )
        flag_on(1262);
      recipe_turn_damage(v80);  // port: recipes with fewer than three fighters
      b_atk_post(P(a1), P(a2), P(t));
      return b_set_navi_cockpit(P(a1), P(a2));
    case 0x1Fu:
      if ( (mem<s32>(gc<u8>(0x80335918) + 4 * (9 * at<s16>(a2, 8) + 7)) & 0x4000000) == 0 || (v81 = at<u32>(a2, 144), v82 = G<s32>(0x805ABDF8) + 43896 * v81, !b_life_check(v81)) || (mem<u32>(v82 + 552) & 4) != 0 || b_boss_die_check(at<u32>(a2, 144)) || (hangeki__FP11BTL_FIGHTERi = b_get_hangeki(P((u8*)v82), at<s16>(a2, 524)), game_rand() % 100 >= hangeki__FP11BTL_FIGHTERi) )
      {
        a1[1] = 40;
      }
      else
      {
        set_string_dic(10, 10, 31);
        b_mess_entry(at<s16>(a2, 12), 0, 0, 0);
        mem<u32>(G<s32>(0x805ABDF8) + 1921536) &= ~2u;
        mem<u32>(v82 + 144) = P(at<s16>(a2, 12));
        ++a1[1];
        a1[2] = 0;
      }
      return b_set_navi_cockpit(P(a1), P(a2));
    case 0x20u:
      if ( mem<u32>(G<s32>(0x805ABDF8) + 1921636) )
      {
        v84 = 0;
      }
      else if ( b_mess_busy_check() )
      {
        v84 = 0;
      }
      else
      {
        v84 = b_damage_mess_busy_check() == 0;
      }
      if ( v84 )
      {
        v85 = 0;
        v86 = 0;
        mem<u8>(G<s32>(0x805ABDF8) + 614816) = P(mem<u32>(G<s32>(0x805ABDF8) + 614720));
        while ( v85 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
        {
          v87 = mem<u32>(G<s32>(0x805ABDF8) + v86 + 614724);
          v86 += 4;
          mem<u8>(G<s32>(0x805ABDF8) + v85 + 614817) = P(v87);
          ++v85;
        }
        ++a1[1];
      }
      return b_set_navi_cockpit(P(a1), P(a2));
    case 0x21u:
      b_enemy_hangeki( P(a1), P((u8*)(G<s32>(0x805ABDF8) + 43896 * at<u32>(a2, 144))), P(t));
      return b_set_navi_cockpit(P(a1), P(a2));
    case 0x22u:
      v88 = 0;
      v89 = 0;
      mem<u32>(G<s32>(0x805ABDF8) + 614720) = P(mem<s8>(G<s32>(0x805ABDF8) + 614816));
      while ( v88 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
      {
        v90 = mem<u8>(G<s32>(0x805ABDF8) + v88 + 614817);
        ++v88;
        mem<u32>(G<s32>(0x805ABDF8) + v89 + 614724) = P(v90);
        v89 += 4;
      }
      if ( at<u32>(a2, 336) )
        a1[1] = 40;
      else
        a1[1] = 50;
      return b_set_navi_cockpit(P(a1), P(a2));
    case 0x28u:
      if ( at<u16>(a2, 2) == 3 )
        b_pl03_act_trg_lv_check(P(mem<u32>(G<s32>(0x805ABDF8) + 1921712)));
      a1[1] = 50;
      return b_set_navi_cockpit(P(a1), P(a2));
    case 0x31u:
      if ( mem<u32>(G<s32>(0x805ABDF8) + 1921636) )
      {
        v91 = 0;
      }
      else if ( b_mess_busy_check() )
      {
        v91 = 0;
      }
      else
      {
        v91 = b_damage_mess_busy_check() == 0;
      }
      if ( v91 && !mem<u32>(G<s32>(0x805ABDF8) + 1921540) && mem<u32>(G<s32>(0x805ABDF8) + 1921556) == 1 )
      {
        mem<u32>(G<s32>(0x805ABDF8) + 614876) = 15;
        mem<u32>(G<s32>(0x805ABDF8) + 1921540) |= 2u;
        mem<u32>(G<s32>(0x805ABDF8) + 614720) = 0;
        ++a1[1];
      }
      return b_set_navi_cockpit(P(a1), P(a2));
    case 0x32u:
      v92 = 0;
      v93 = 0;
      v94 = 0;
      do
      {
        v95 = 0;
        for ( i = 0; ; i += 4 )
        {
          v103 = G<s32>(0x805ABDF8);
          if ( v95 >= (s32)(mem<u32>(v94 + G<s32>(0x805ABDF8) + 614752)) )
            break;
          v97 = mem<u32>(G<s32>(0x805ABDF8) + 614720);
          v98 = G<s32>(0x805ABDF8);
          v99 = 0;
          v100 = v97;
          if ( v97 > 0 )
          {
            do
            {
              if ( mem<u32>(v98 + 614724) == mem<u32>(G<s32>(0x805ABDF8) + v93 + i + 614760) )
                break;
              v98 += 4;
              ++v99;
              --v100;
            }
            while ( v100 );
          }
          if ( v99 == v97 )
          {
            v101 = mem<u32>(G<s32>(0x805ABDF8) + 614720);
            v102 = mem<u32>(v93 + G<s32>(0x805ABDF8) + i + 614760);
            mem<u32>(G<s32>(0x805ABDF8) + 614720) = P(v101 + 1);
            mem<u32>(v103 + 4 * v101 + 614724) = P(v102);
          }
          ++v95;
        }
        ++v92;
        v94 += 4;
        v93 += 28;
      }
      while ( v92 < 2 );
      v104 = 0;
      at<u16>(a1, 150) = 0;
      v105 = 0;
      while ( v104 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
      {
        if ( !b_life_check(P(mem<u32>(G<s32>(0x805ABDF8) + v105 + 614724))) )
          ++at<u16>(a1, 150);
        v105 += 4;
        ++v104;
      }
      if ( at<u16>(a1, 150) )
        ++a1[1];
      else
        a1[1] += 2;
      return b_set_navi_cockpit(P(a1), P(a2));
    case 0x33u:
      if ( mem<u32>(G<s32>(0x805ABDF8) + 1921636) )
      {
        v106 = 0;
      }
      else if ( b_mess_busy_check() )
      {
        v106 = 0;
      }
      else
      {
        v106 = b_damage_mess_busy_check() == 0;
      }
      if ( v106 )
        ++a1[1];
      return b_set_navi_cockpit(P(a1), P(a2));
    case 0x34u:
      v107 = 0;
      v108 = 0;
      while ( v107 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
      {
        v109 = mem<u32>(G<s32>(0x805ABDF8) + v108 + 614724);
        if ( v109 >= 3 )
        {
          v110 = 43896 * v109 + 6;
          if ( mem<u16>(G<s32>(0x805ABDF8) + v110) != 2 )
            mem<u16>(G<s32>(0x805ABDF8) + v110) = 5;
        }
        v108 += 4;
        ++v107;
      }
      if ( at<u16>(a1, 150) )
        ++a1[1];
      else
        a1[1] += 2;
      return b_set_navi_cockpit(P(a1), P(a2));
    case 0x35u:
      if ( mem<u32>(G<s32>(0x805ABDF8) + 1921636) )
      {
        v111 = 0;
      }
      else if ( b_mess_busy_check() )
      {
        v111 = 0;
      }
      else
      {
        v111 = b_damage_mess_busy_check() == 0;
      }
      if ( v111 )
        ++a1[1];
      return b_set_navi_cockpit(P(a1), P(a2));
    case 0x36u:
      v112 = 0;
      for ( j = 0; v112 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)); j += 4 )
      {
        v114 = mem<u32>(G<s32>(0x805ABDF8) + j + 614724);
        if ( v114 >= 3 && b_life_check(v114) && mem<u16>(G<s32>(0x805ABDF8) + 43896 * mem<u32>(G<s32>(0x805ABDF8) + j + 614724) + 6) )
        {
          break;
        }
        ++v112;
      }
      if ( v112 == mem<u32>(G<s32>(0x805ABDF8) + 614720) )
      {
        a1[1] = 110;
        a1[2] = 0;
      }
      return b_set_navi_cockpit(P(a1), P(a2));
    case 0x3Cu:
      call_fn<void>(mem<u32>(a1 + 4 * (55)), a1, a2, t);
      return b_set_navi_cockpit(P(a1), P(a2));
    case 0x41u:
      b_hyper_mode(P(a1), P(a2), P(t));
      return b_set_navi_cockpit(P(a1), P(a2));
    case 0x42u:
    case 0x43u:
      b_cool_down(P(a1), P(a2), P(t));
      return b_set_navi_cockpit(P(a1), P(a2));
    case 0x46u:
      call_fn<void>(mem<u32>(a1 + 4 * (56)), a1, a2, t);
      return b_set_navi_cockpit(P(a1), P(a2));
    case 0x4Bu:
      call_fn<void>(mem<u32>(a1 + 4 * (54)), a1, a2, t);
      return b_set_navi_cockpit(P(a1), P(a2));
    case 0x50u:
      v115 = a1[2];
      if ( v115 == 1 )
      {
        if ( !at<u16>(a2, 6) )
          a1[2] = v115 + 1;
      }
      else if ( v115 >= 1 )
      {
        if ( v115 < 3 )
        {
          if ( mem<u32>(G<s32>(0x805ABDF8) + 1921636) )
            v116 = 0;
          else
            v116 = !b_mess_busy_check() && b_damage_mess_busy_check() == 0;
          if ( v116 )
          {
            a1[1] = 110;
            a1[2] = 0;
          }
        }
      }
      else if ( v115 >= 0 )
      {
        mem<u32>(G<s32>(0x805ABDF8) + 1921536) &= ~2u;
        at<u32>(a1, 204) = 2;
        mem<u32>(G<s32>(0x805ABDF8) + 1921552) = -1;
        at<u32>(a1, 176) = 3;
        at<u32>(a1, 180) = 3;
        at<u32>(a1, 184) = 3;
        at<u32>(a1, 188) = 3;
        at<u32>(a1, 192) = 3;
        at<u32>(a1, 196) = 3;
        at<u32>(a1, 200) = 3;
        mem<u32>(G<s32>(0x805ABDF8) + 614720) = 0;
        mem<u32>(G<s32>(0x805ABDF8) + 614876) = 10;
        mem<u32>(G<s32>(0x805ABDF8) + 1921540) |= 2u;
        at<u16>(a2, 6) = 9;
        set_string_dic(10, 10, 22);
        b_mess_entry2(at<s16>(a2, 12), 0, 0, 0, 80);
        ++a1[2];
      }
      return b_set_navi_cockpit(P(a1), P(a2));
    case 0x55u:
      if ( a1[2] == 1 )
      {
        if ( t->child_done )
        {
          at<u32>(a1, 204) = 1;
          mem<u32>(G<s32>(0x805ABDF8) + 1921552) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716));
          mem<u32>(G<s32>(0x805ABDF8) + 1921536) |= 2u;
          if ( mem<u32>(G<s32>(0x805ABDF8) + 614716) )
            at<u32>(a1, 176) = 0;
          else
            at<u32>(a1, 176) = 1;
          at<u32>(a1, 180) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716) == 1);
          at<u32>(a1, 184) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716) == 2);
          at<u32>(a1, 188) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716) == 3);
          at<u32>(a1, 192) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716) == 4);
          at<u32>(a1, 196) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716) == 5);
          at<u32>(a1, 200) = P(mem<u32>(G<s32>(0x805ABDF8) + 614716) == 6);
          mem<u32>(G<s32>(0x805ABDF8) + 614876) = 20;
          mem<u32>(G<s32>(0x805ABDF8) + 1921540) |= 2u;
          a1[1] = 1;
          a1[2] = 0;
        }
      }
      else if ( !a1[2] )
      {
        at<u32>(a1, 204) = 0;
        t->child_done = 0;
        b_make_analyzer_task(P(t));
        ++a1[2];
      }
      return b_set_navi_cockpit(P(a1), P(a2));
    case 0x5Au:
      b_pl_esc(P(a1), P(a2), P(t));
      return b_set_navi_cockpit(P(a1), P(a2));
    case 0x64u:
      b_normal_attack(P(a1), P(a2), P(t));
      return b_set_navi_cockpit(P(a1), P(a2));
    case 0x6Eu:
      at<u16>(a2, 42800) = 0;
      v117 = b_choice_event_check( P(a1), P((u8*)(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 28 * mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 53) + 64)));
      if ( (-v117 | v117) >= 0 )
      {
        if ( (at<u32>(a2, 552) & 1) != 0 )
          ++a1[1];
        else
          a1[1] = 115;
      }
      else
      {
        a1[1] = 120;
      }
      return b_set_navi_cockpit(P(a1), P(a2));
    case 0x6Fu:
      if ( mem<u32>(G<s32>(0x805ABDF8) + 1921636) )
      {
        v118 = 0;
      }
      else if ( b_mess_busy_check() )
      {
        v118 = 0;
      }
      else
      {
        v118 = b_damage_mess_busy_check() == 0;
      }
      if ( v118 )
      {
        b_add_judgment_list( at<s16>(a2, 12), at<s16>(a2, 12), 1, 5, P((u8*)(G<s32>(0x805ABDF8) + 1940976)), 100);
        b_mess_entry(at<s16>(a2, 12), 0, 130, 1);
        ++a1[1];
      }
      return b_set_navi_cockpit(P(a1), P(a2));
    case 0x70u:
      if ( mem<u32>(G<s32>(0x805ABDF8) + 1921636) )
      {
        v119 = 0;
      }
      else if ( b_mess_busy_check() )
      {
        v119 = 0;
      }
      else
      {
        v119 = b_damage_mess_busy_check() == 0;
      }
      if ( v119 )
        a1[1] = 115;
      return b_set_navi_cockpit(P(a1), P(a2));
    case 0x73u:
      if ( mem<u32>(G<s32>(0x805ABDF8) + 616944) || mem<u32>(G<s32>(0x805ABDF8) + 616948) != 47 || at<s32>(a2, 336) <= 0 )
      {
        a1[1] = 120;
      }
      else
      {
        b_add_judgment_list( at<s16>(a2, 12), at<s16>(a2, 12), 7, 5, P((u8*)(G<s32>(0x805ABDF8) + 1940976)), 100);
        ++a1[1];
      }
      return b_set_navi_cockpit(P(a1), P(a2));
    case 0x74u:
      if ( mem<u32>(G<s32>(0x805ABDF8) + 1921636) )
      {
        v120 = 0;
      }
      else if ( b_mess_busy_check() )
      {
        v120 = 0;
      }
      else
      {
        v120 = b_damage_mess_busy_check() == 0;
      }
      if ( v120 )
        a1[1] = 120;
      return b_set_navi_cockpit(P(a1), P(a2));
    case 0x78u:
      *a1 = 30;
      a1[1] = 0;
      a1[2] = 0;
      return b_set_navi_cockpit(P(a1), P(a2));
    default:
      return b_set_navi_cockpit(P(a1), P(a2));
  }
}

// 80107418 b_enemy_attack__FP12_BATTLE_WORKP11BTL_FIGHTERP7task_st
s32 b_enemy_attack(u8* a1, u8* a2, task_st* t) {
    u8* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;

  v4 = P(a1);
  v5 = (s8)a1[2];
  if ( v5 == 2 )
  {
    at<u32>(a2, 42764) = P(g_arcBase[mem<u32>(G<s32>(0x805ABDF8) + 614676) + at<s16>(a1, 146)]);
    b_make_em_target_list( P((u8*)(gc<u8>(0x8033B8B8)) + 36 * at<s16>(a2, 8)), P(a2));
    at<u32>(a2, 144) = P(mem<u32>(G<s32>(0x805ABDF8) + 614724));
    at<u16>(a2, 6) = 4;
    a1 = P((u8*)v4[2]);
    v4[2] = (u8)a1 + 1;
  }
  else if ( v5 >= 2 )
  {
    if ( v5 == 4 )
    {
      a1 = P((u8*)(G<s32>(0x805ABDF8) + 1900544));
      if ( mem<u32>(G<s32>(0x805ABDF8) + 1921636) )
      {
        v10 = 0;
      }
      else
      {
        a1 = P((u8*)b_mess_busy_check());
        if ( a1 )
        {
          v10 = 0;
        }
        else
        {
          a1 = P((u8*)b_damage_mess_busy_check());
          v10 = a1 == nullptr;
        }
      }
      if ( v10 )
      {
        a1 = P((u8*)(v4[1] + 1));
        v4[1] = (u8)a1;
        v4[2] = 0;
      }
    }
    else if ( v5 < 4 )
    {
      a1 = P((u8*)(G<s32>(0x805ABDF8) + 1900544));
      if ( mem<u32>(G<s32>(0x805ABDF8) + 1921636) )
      {
        v6 = 0;
      }
      else
      {
        a1 = P((u8*)b_mess_busy_check());
        if ( a1 )
        {
          v6 = 0;
        }
        else
        {
          a1 = P((u8*)b_damage_mess_busy_check());
          v6 = a1 == nullptr;
        }
      }
      if ( v6 )
      {
        v7 = 0;
        v8 = 0;
        while ( v7 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
        {
          v9 = mem<u32>(G<s32>(0x805ABDF8) + v8 + 614724);
          if ( v9 >= 3 )
            mem<u16>(G<s32>(0x805ABDF8) + 43896 * v9 + 6) = 5;
          v8 += 4;
          ++v7;
        }
        a1 = P((u8*)v4[2]);
        v4[2] = (u8)a1 + 1;
      }
    }
  }
  else if ( a1[2] )
  {
    if ( v5 >= 0 )
    {
      a1 = P((u8*)arc_sync(0));
      if ( !a1 )
      {
        ++v4[2];
        return btl_out_memory_info(P(mem<u32>(G<s32>(0x805ABDF8) + 614676) + at<s16>(v4, 146)));
      }
    }
  }
  else
  {
    at<u16>(a1, 146) = P(btl_make_skill_file( at<s16>(a2, 10), at<s16>(a2, 8), at<s16>(a2, 2), P(mem<u32>(G<s32>(0x805ABDF8) + 614676))));
    if ( at<u16>(v4, 146) )
    {
      load_arc(0);
      a1 = P((u8*)v4[2]);
      v4[2] = (u8)a1 + 1;
    }
    else
    {
      a1 = P((u8*)v4[2]);
      v4[2] = (u8)a1 + 2;
    }
  }
  return (s32)a1;
}

// 80107690 b_enemy_turn__FP12_BATTLE_WORKP11BTL_FIGHTERP7task_st
s32 b_enemy_turn(u8* a1, u8* a2, task_st* t) {
    u8* v3 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    u32 v10 = 0;
    s32 v11 = 0;
    u32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 hangeki__FP11BTL_FIGHTERi = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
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

  v3 = P(a1);
  v5 = a1[1];
  switch ( v5 )
  {
    case 0u:
      a1 = P((u8*)a1[2]);
      if ( (s8)a1 == 2 )
      {
        if ( (at<u32>(a2, 576) & mem<u32>(G<s32>(0x805ABDF8) + 614976)) != 0 )
        {
          if ( mem<s32>(G<s32>(0x805ABDF8) + 614988) < 3 )
          {
            mem<u32>(G<s32>(0x805ABDF8) + 614876) = 20;
            at<u16>(a2, 8) = P(at<u32>(a2, 43072));
          }
          else
          {
            mem<u32>(G<s32>(0x805ABDF8) + 614876) = 20;
            at<u16>(a2, 8) = 71;
          }
          a1 = P((u8*)v3[2]);
          v3[2] = (u8)a1 + 1;
        }
        else if ( (at<u32>(a2, 552) & 0x10) != 0 )
        {
          if ( game_rand() % 100 < 50 )
          {
            mem<u32>(G<s32>(0x805ABDF8) + 614876) = 20;
            at<u16>(a2, 8) = 71;
          }
          else
          {
            mem<u32>(G<s32>(0x805ABDF8) + 614876) = 20;
            at<u16>(a2, 8) = P(at<u32>(a2, 43072));
          }
          a1 = P((u8*)v3[2]);
          v3[2] = (u8)a1 + 1;
        }
        else
        {
          mem<u16>(G<s32>(0x805ABDF8) + 43896 * mem<u32>(G<s32>(0x805ABDF8) + 614712) + 6) = 6;
          a1 = P((u8*)v3[1]);
          v3[1] = (u8)a1 + 1;
        }
      }
      else if ( (s8)a1 >= 2 )
      {
        if ( (s8)a1 < 4 )
        {
          mem<u32>(G<s32>(0x805ABDF8) + 1921540) |= 2u;
          at<u16>(a2, 10) = 3;
          v3[1] = 3;
          v3[2] = 0;
          return 3;
        }
      }
      else if ( (u8)a1 )
      {
        if ( (s8)a1 >= 0 )
        {
          a1 = P(mem<u32>(reinterpret_cast<u8*>(v3) + 8));
          if ( a1 )
            at<u32>(v3, 8) = P(a1 - 1);
          if ( !at<u32>(v3, 8) )
          {
            a1 = P((u8*)v3[2]);
            v3[2] = (u8)a1 + 1;
          }
        }
      }
      else if ( (at<u32>(a2, 552) & 0x10) != 0 )
      {
        set_string_dic(0, 1, at<s16>(a2, 2));
        b_mess_entry(at<s16>(a2, 12), 0, 36, 1);
        a1 = P((u8*)(v3[2] + 1));
        v3[2] = (u8)a1;
        at<u32>(v3, 8) = 150;
      }
      else
      {
        v3[2] = 2;
      }
      return (s32)a1;
    case 1u:
      a1 = P((u8*)(G<s32>(0x805ABDF8) + 1900544));
      if ( mem<u32>(G<s32>(0x805ABDF8) + 1921636) )
      {
        v6 = 0;
      }
      else
      {
        a1 = P((u8*)b_mess_busy_check());
        if ( a1 )
        {
          v6 = 0;
        }
        else
        {
          a1 = P((u8*)b_damage_mess_busy_check());
          v6 = a1 == nullptr;
        }
      }
      if ( v6 )
      {
        a1 = P((u8*)v3[1]);
        v3[1] = (u8)a1 + 1;
      }
      return (s32)a1;
    case 2u:
      v7 = at<u32>(a2, 552);
      v8 = 0;
      if ( (v7 & 0x80) != 0 )
      {
        v8 = at<u32>(a2, 336) / 2;
      }
      else if ( (v7 & 0x100) != 0 )
      {
        v8 = at<u32>(a2, 336) / 4;
      }
      else if ( (v7 & 0x200) != 0 )
      {
        v8 = at<u32>(a2, 336) / 8;
      }
      if ( v8 )
      {
        Se_On(0, 49, 0);
        btl_damage(at<s16>(a2, 12), -v8, 0, 3);
      }
      v9 = at<u32>(a2, 344);
      if ( (s32)(at<u32>(a2, 336)) > v9 )
        at<u32>(a2, 336) = P(v9);
      v10 = game_rand();
      v11 = mem<u32>(&a2[4 * rol32((v10 << 30) - (v10 >> 31), 2) + 43056 + 4 * (v10 >> 31)]);
      if ( v11 == 2 )
      {
        mem<u32>(G<s32>(0x805ABDF8) + 614876) = 10;
        a1 = P((u8*)(mem<u32>(G<s32>(0x805ABDF8) + 1921540) | 2));
        mem<u32>(G<s32>(0x805ABDF8) + 1921540) = P(a1);
        at<u16>(a2, 6) = 7;
        v3[1] = 10;
      }
      else
      {
        if ( v11 >= 2 )
          goto LABEL_52;
        if ( !v11 )
        {
          mem<u32>(G<s32>(0x805ABDF8) + 614876) = 20;
          mem<u32>(G<s32>(0x805ABDF8) + 1921540) |= 2u;
          at<u16>(a2, 8) = P(at<u32>(a2, 43072));
          at<u16>(a2, 10) = 3;
          a1 = P((u8*)(v3[1] + 1));
          v3[1] = (u8)a1;
          v3[2] = 0;
          return (s32)a1;
        }
        if ( v11 >= 0 )
        {
          mem<u32>(G<s32>(0x805ABDF8) + 614876) = 20;
          mem<u32>(G<s32>(0x805ABDF8) + 1921540) |= 2u;
          v12 = game_rand();
          at<u16>(a2, 8) = P(mem<u32>(&a2[4 * rol32((v12 << 29) - (v12 >> 31), 3) + 43076 + 4 * (v12 >> 31)]));
          at<u16>(a2, 10) = 3;
          a1 = P((u8*)(v3[1] + 1));
          v3[1] = (u8)a1;
          v3[2] = 0;
        }
        else
        {
LABEL_52:
          if ( at<s16>(a2, 12) == mem<u32>(G<s32>(0x805ABDF8) + 614980) )
            b_operation_reset();
          mem<u32>(G<s32>(0x805ABDF8) + 616944) = 6;
          mem<u32>(G<s32>(0x805ABDF8) + 616948) = 0;
          mem<u32>(G<s32>(0x805ABDF8) + 616952) = P(at<s16>(a2, 12));
          b_mess_entry(P(mem<u32>(G<s32>(0x805ABDF8) + 614712)), 0, 68, 1);
          mem<u16>(G<s32>(0x805ABDF8) + 43896 * mem<u32>(G<s32>(0x805ABDF8) + 614712) + 6) = 9;
          Se_On(0, 29, 0);
          v3[1] = 20;
        }
      }
      return (s32)a1;
    case 3u:
      return b_enemy_attack(P(a1), P(a2), P(t));
    case 4u:
      a1 = P((u8*)(G<s32>(0x805ABDF8) + 1900544));
      if ( mem<u32>(G<s32>(0x805ABDF8) + 1921636) )
      {
        v13 = 0;
      }
      else
      {
        a1 = P((u8*)b_mess_busy_check());
        if ( a1 )
        {
          v13 = 0;
        }
        else
        {
          a1 = P((u8*)b_damage_mess_busy_check());
          v13 = a1 == nullptr;
        }
      }
      if ( v13 )
      {
        a1 = P((u8*)(gc<u8>(0x8033B8B8)) + 36 * at<s16>(a2, 8));
        v14 = at<u16>(a1, 26);
        if ( v14 == 2 || v14 == 6 || v14 == 9 )
        {
          a1 = P((u8*)v3[1]);
          v3[1] = (u8)a1 + 1;
        }
        else if ( (at<u16>(a1, 28) & 0x400) != 0 && (v15 = at<u32>(a2, 144), v16 = G<s32>(0x805ABDF8) + 43896 * v15, (a1 = (u8*)b_life_check(v15)) != nullptr) && (mem<u32>(v16 + 552) & 4) == 0 && (hangeki__FP11BTL_FIGHTERi = b_get_hangeki( P((u8*)v16), at<s16>(a2, 524)), a1 = (u8*)game_rand(), (s32)a1 % 100 < hangeki__FP11BTL_FIGHTERi) )
        {
          mem<u32>(v16 + 144) = P(at<s16>(a2, 12));
          v3[1] = 40;
          v3[2] = 0;
          return 40;
        }
        else
        {
          v3[1] = 7;
        }
      }
      return (s32)a1;
    case 5u:
      a1 = P((u8*)(G<s32>(0x805ABDF8) + 1900544));
      if ( mem<u32>(G<s32>(0x805ABDF8) + 1921636) )
      {
        v18 = 0;
      }
      else
      {
        a1 = P((u8*)b_mess_busy_check());
        if ( a1 )
        {
          v18 = 0;
        }
        else
        {
          a1 = P((u8*)b_damage_mess_busy_check());
          v18 = a1 == nullptr;
        }
      }
      if ( v18 )
      {
        v19 = 0;
        v20 = 0;
        while ( v19 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
        {
          v21 = mem<u32>(G<s32>(0x805ABDF8) + v20 + 614724);
          if ( v21 >= 3 && mem<u16>(G<s32>(0x805ABDF8) + 43896 * v21) && !b_life_check(v21) )
            mem<u16>(G<s32>(0x805ABDF8) + 43896 * mem<u32>(G<s32>(0x805ABDF8) + v20 + 614724) + 6) = 5;
          v20 += 4;
          ++v19;
        }
        a1 = P((u8*)v3[1]);
        v3[1] = (u8)a1 + 1;
      }
      return (s32)a1;
    case 6u:
      a1 = P((u8*)(G<s32>(0x805ABDF8) + 1900544));
      if ( mem<u32>(G<s32>(0x805ABDF8) + 1921636) )
      {
        v22 = 0;
      }
      else
      {
        a1 = P((u8*)b_mess_busy_check());
        if ( a1 )
        {
          v22 = 0;
        }
        else
        {
          a1 = P((u8*)b_damage_mess_busy_check());
          v22 = a1 == nullptr;
        }
      }
      if ( v22 )
      {
        a1 = P((u8*)v3[1]);
        v3[1] = (u8)a1 + 1;
      }
      return (s32)a1;
    case 7u:
      v23 = 0;
      at<u16>(a1, 150) = 0;
      v24 = 0;
      while ( v23 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
      {
        v25 = mem<u32>(G<s32>(0x805ABDF8) + v24 + 614724);
        if ( mem<u16>(G<s32>(0x805ABDF8) + 43896 * v25) && !b_life_check(v25) )
          ++at<u16>(v3, 150);
        v24 += 4;
        ++v23;
      }
      if ( at<u16>(v3, 150) )
        ++v3[1];
      else
        v3[1] += 2;
      goto LABEL_102;
    case 8u:
LABEL_102:
      a1 = P((u8*)(G<s32>(0x805ABDF8) + 1900544));
      if ( mem<u32>(G<s32>(0x805ABDF8) + 1921636) )
      {
        v26 = 0;
      }
      else
      {
        a1 = P((u8*)b_mess_busy_check());
        if ( a1 )
        {
          v26 = 0;
        }
        else
        {
          a1 = P((u8*)b_damage_mess_busy_check());
          v26 = a1 == nullptr;
        }
      }
      if ( v26 )
      {
        a1 = P((u8*)v3[1]);
        v3[1] = (u8)a1 + 1;
      }
      return (s32)a1;
    case 9u:
      a1[1] = 30;
      return (s32)a1;
    case 0xAu:
      a1 = P((u8*)(G<s32>(0x805ABDF8) + 1900544));
      if ( mem<u32>(G<s32>(0x805ABDF8) + 1921636) )
      {
        v27 = 0;
      }
      else
      {
        a1 = P((u8*)b_mess_busy_check());
        if ( a1 )
        {
          v27 = 0;
        }
        else
        {
          a1 = P((u8*)b_damage_mess_busy_check());
          v27 = a1 == nullptr;
        }
      }
      if ( v27 )
        v3[1] = 30;
      return (s32)a1;
    case 0x14u:
      a1 = P((u8*)(G<s32>(0x805ABDF8) + 1900544));
      if ( mem<u32>(G<s32>(0x805ABDF8) + 1921636) )
      {
        v28 = 0;
      }
      else
      {
        a1 = P((u8*)b_mess_busy_check());
        if ( a1 )
        {
          v28 = 0;
        }
        else
        {
          a1 = P((u8*)b_damage_mess_busy_check());
          v28 = a1 == nullptr;
        }
      }
      if ( v28 )
      {
        a1 = P((u8*)(mem<u32>(G<s32>(0x805ABDF8) + 1921540) | 8));
        mem<u32>(G<s32>(0x805ABDF8) + 1921540) = P(a1);
        *v3 = 0;
        v3[1] = 0;
        v3[2] = 0;
      }
      return (s32)a1;
    case 0x1Eu:
      if ( (at<u32>(a2, 552) & 1) != 0 )
      {
        mem<u32>(G<s32>(0x805ABDF8) + 616944) = 5;
        mem<u32>(G<s32>(0x805ABDF8) + 616948) = 1;
        mem<u32>(G<s32>(0x805ABDF8) + 616952) = P(at<s16>(a2, 12));
        b_add_judgment_list( at<s16>(a2, 12), at<s16>(a2, 12), 1, 5, P((u8*)(G<s32>(0x805ABDF8) + 1940976)), 100);
        b_mess_entry(at<s16>(a2, 12), 0, 130, 1);
        a1 = P((u8*)v3[1]);
        v3[1] = (u8)a1 + 1;
      }
      else
      {
        a1[1] = v5 + 3;
      }
      return (s32)a1;
    case 0x1Fu:
      a1 = P((u8*)(G<s32>(0x805ABDF8) + 1900544));
      if ( mem<u32>(G<s32>(0x805ABDF8) + 1921636) )
      {
        v29 = 0;
      }
      else
      {
        a1 = P((u8*)b_mess_busy_check());
        if ( a1 )
        {
          v29 = 0;
        }
        else
        {
          a1 = P((u8*)b_damage_mess_busy_check());
          v29 = a1 == nullptr;
        }
      }
      if ( v29 )
      {
        if ( at<u32>(a2, 336) )
        {
          a1 = P((u8*)v3[1]);
          v3[1] = (u8)a1 + 2;
        }
        else
        {
          at<u16>(a2, 6) = 5;
          a1 = P((u8*)v3[1]);
          v3[1] = (u8)a1 + 1;
        }
      }
      return (s32)a1;
    case 0x20u:
      a1 = P((u8*)(G<s32>(0x805ABDF8) + 1900544));
      if ( mem<u32>(G<s32>(0x805ABDF8) + 1921636) )
      {
        v30 = 0;
      }
      else
      {
        a1 = P((u8*)b_mess_busy_check());
        if ( a1 )
        {
          v30 = 0;
        }
        else
        {
          a1 = P((u8*)b_damage_mess_busy_check());
          v30 = a1 == nullptr;
        }
      }
      if ( v30 )
      {
        a1 = P((u8*)v3[1]);
        v3[1] = (u8)a1 + 1;
      }
      return (s32)a1;
    case 0x21u:
      mem<u16>(G<s32>(0x805ABDF8) + 1940862) = 0;
      v31 = b_choice_event_check( P(a1), P((u8*)(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 28 * mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 53) + 64)));
      if ( (-v31 | v31) >= 0 )
      {
        v32 = 0;
        v33 = 0;
        v34 = 0;
        do
        {
          if ( mem<u32>(G<s32>(0x805ABDF8) + v33 + 1937844) )
          {
            if ( b_life_check(v32) )
            {
              v35 = G<s32>(0x805ABDF8) + v34;
              if ( (mem<u32>(G<s32>(0x805ABDF8) + v34 + 552) & 4) == 0 && mem<u32>(v35 + 336) < mem<u32>(v35 + 344) / 4 )
              {
                if ( pl_fm_equip_check(mem<s16>(v35 + 2), 69) )
                {
                  v36 = G<s32>(0x805ABDF8);
                  v37 = mem<s16>(G<s32>(0x805ABDF8) + 1940862);
                  if ( mem<s16>(gc<u8>(0x804A329E)) >= mem<s32>(gc<u8>(0x80335944)) * (v37 + 1) && !mem<u16>(G<s32>(0x805ABDF8) + v34 + 42932) )
                  {
                    mem<u16>(G<s32>(0x805ABDF8) + 1940862) = P(v37 + 1);
                    mem<u16>(v36 + 2 * v37 + 1940856) = P(v32);
                  }
                }
              }
            }
          }
          ++v32;
          v33 += 4;
          v34 += 43896;
        }
        while ( v32 < 3 );
      }
      if ( mem<u16>(G<s32>(0x805ABDF8) + 1940862) )
      {
        mem<u16>(G<s32>(0x805ABDF8) + 1940864) = 0;
        a1 = P((u8*)v3[1]);
        v3[1] = (u8)a1 + 1;
        v3[2] = 0;
      }
      else
      {
        a1 = P((u8*)v3[1]);
        v3[1] = (u8)a1 + 2;
      }
      return (s32)a1;
    case 0x22u:
      return b_auto_sub_tank(P(a1), P(a2), P(t));
    case 0x23u:
      *a1 = 30;
      a1[1] = 0;
      a1[2] = 0;
      return 30;
    case 0x28u:
      a1 = P((u8*)(G<s32>(0x805ABDF8) + 1900544));
      if ( mem<u32>(G<s32>(0x805ABDF8) + 1921636) )
      {
        v38 = 0;
      }
      else
      {
        a1 = P((u8*)b_mess_busy_check());
        if ( a1 )
        {
          v38 = 0;
        }
        else
        {
          a1 = P((u8*)b_damage_mess_busy_check());
          v38 = a1 == nullptr;
        }
      }
      if ( v38 )
      {
        v39 = 0;
        v40 = 0;
        mem<u8>(G<s32>(0x805ABDF8) + 614816) = P(mem<u32>(G<s32>(0x805ABDF8) + 614720));
        while ( v39 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614720)) )
        {
          v41 = mem<u32>(G<s32>(0x805ABDF8) + v40 + 614724);
          v40 += 4;
          mem<u8>(G<s32>(0x805ABDF8) + v39 + 614817) = P(v41);
          ++v39;
        }
        v42 = G<s32>(0x805ABDF8) + 43896 * at<u32>(a2, 144);
        if ( mem<u16>(v42 + 42804) )
          --mem<u16>(v42 + 42804);
        mem<u32>(G<s32>(0x805ABDF8) + 614720) = 1;
        mem<u32>(G<s32>(0x805ABDF8) + 614724) = P(mem<u32>(v42 + 144));
        set_string_dic(10, 10, 31);
        b_mess_entry(mem<s16>(v42 + 12), 0, 0, 0);
        a1 = P((u8*)(v3[1] + 1));
        v3[1] = (u8)a1;
        v3[2] = 0;
      }
      return (s32)a1;
    case 0x29u:
      return b_player_hangeki( P(a1), P((u8*)(G<s32>(0x805ABDF8) + 43896 * at<u32>(a2, 144))), P(t));
    case 0x2Au:
      a1 = P((u8*)(G<s32>(0x805ABDF8) + 1900544));
      if ( mem<u32>(G<s32>(0x805ABDF8) + 1921636) )
      {
        v43 = 0;
      }
      else
      {
        a1 = P((u8*)b_mess_busy_check());
        if ( a1 )
        {
          v43 = 0;
        }
        else
        {
          a1 = P((u8*)b_damage_mess_busy_check());
          v43 = a1 == nullptr;
        }
      }
      if ( v43 )
      {
        a1 = P((u8*)b_life_check(at<s16>(a2, 12)));
        if ( a1 )
        {
          v3[1] = 30;
        }
        else
        {
          if ( at<u16>(a2, 6) != 2 )
            at<u16>(a2, 6) = 5;
          v3[1] = 32;
        }
      }
      return (s32)a1;
    default:
      return (s32)a1;
  }
}

// 801084BC battle_core__FP7task_st
void battle_core(task_st* t) {
    alignas(8) u8 frame_[48] = {};  // original stack layout
    u16 (&v99)[3] = *reinterpret_cast<u16 (*)[3]>(frame_ + 8);
    char& v100 = *reinterpret_cast<char*>(frame_ + 14);
    u8* v2 = nullptr;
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
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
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
    s32 i = 0;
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
    s32 v84 = 0;
    s32 j = 0;
    s32 v86 = 0;
    char* v87 = nullptr;
    s32 v88 = 0;
    s16 v89 = 0;
    s32 v90 = 0;
    char* str__FPce = nullptr;
    s32 v92 = 0;
    char* v93 = nullptr;
    char* v94 = nullptr;
    s32 v95 = 0;
    s32 arc_size__Fs = 0;
    char* v97 = nullptr;

  v2 = P(&t->at<u8>(24));
  switch ( t->at<u8>(24) )
  {
    case 0u:
      v3 = 0;
      v4 = 0;
      while ( v3 < (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614564)) )
      {
        v5 = mem<u32>(G<s32>(0x805ABDF8) + 614548) + v4 + 64;
        if ( b_choice_event_check(P(v2), P((u8*)v5)) )
        {
          v6 = mem<u32>(v5 + 16);
          if ( v6 == 7 )
          {
            b_stream_start(P(mem<u32>(v5 + 20)));
          }
          else
          {
            if ( v6 != 8 )
            {
              at<u16>(v2, 144) = P(v6);
              v7 = 1;
              at<u32>(v2, 16) = P(mem<u32>(v5 + 20));
              at<u32>(v2, 20) = P(mem<u32>(v5 + 24));
              goto LABEL_12;
            }
            Se_On(0, (s16)mem<u32>(v5 + 20), 0);
          }
        }
        v4 += 28;
        ++v3;
      }
      v7 = 0;
LABEL_12:
      if ( v7 )
      {
        mem<u32>(G<s32>(0x805ABDF8) + 1940936) = 0;
        mem<u32>(t) = mem<u32>(gc<u8>(0x8031CB10) + 4 * (at<s16>(v2, 144)));
        *v2 = 0;
      }
      else
      {
        ++*v2;
      }
      break;
    case 1u:
      b_camera_reset();
      v8 = 0;
      v9 = 0;
      do
      {
        v10 = 0;
        v11 = G<s32>(0x805ABDF8) + v9;
        if ( (mem<u32>(G<s32>(0x805ABDF8) + v9 + 552) & 4) != 0 )
        {
          v12 = mem<u32>(v11 + 556);
          if ( v12 )
            mem<u32>(v11 + 556) = P(v12 - 1);
          if ( !mem<u32>(v11 + 556) )
          {
            v10 = 1;
            mem<u32>(v11 + 552) &= ~4u;
            if ( v8 >= 3 )
            {
              v13 = mem<s16>(v11 + 234);
              if ( mem<s16>(v11 + 232) != v13 )
              {
                mem<u16>(v11 + 232) = P(v13);
                B_EM_SET_ANIM( P((u8*)v11), mem<s16>(v11 + 232), -mem<s16>((u32)((gc<u8>(0x8031D2F0))) + 2 * (52 * mem<s16>(v11 + 2) + 29)), 1);
              }
            }
            else if ( mem<s16>(v11 + 232) != b_get_pl_fwmt(P((u8*)v11)) )
            {
              mem<u16>(v11 + 232) = P(b_get_pl_fwmt(P((u8*)v11)));
              mem<u16>(mem<u32>(v11 + 252) + 8) = P(mem<u16>(v11 + 232));
              mem<u16>(mem<u32>(v11 + 252) + 12) = -11;
              mem<u16>(mem<u32>(v11 + 252) + 14) = 1;
              set_chr_anim(P(mem<u32>(v11 + 252)));
            }
          }
        }
        if ( (mem<u32>(v11 + 552) & 2) != 0 )
        {
          v14 = mem<u32>(v11 + 560);
          if ( v14 )
            mem<u32>(v11 + 560) = P(v14 - 1);
          if ( !mem<u32>(v11 + 560) )
          {
            v10 = 1;
            mem<u32>(v11 + 552) &= ~2u;
            mem<u32>(G<s32>(0x805ABDF8) + 1921540) |= 2u;
          }
        }
        if ( (mem<u32>(v11 + 552) & 0x10) != 0 )
        {
          v15 = mem<u32>(v11 + 564);
          if ( v15 )
            mem<u32>(v11 + 564) = P(v15 - 1);
          if ( !mem<u32>(v11 + 564) )
          {
            v10 = 1;
            mem<u32>(v11 + 552) &= ~0x10u;
          }
        }
        if ( v10 )
          b_damage_mess_entry(v8, 3, 0, 0);
        ++v8;
        v9 += 43896;
      }
      while ( v8 < 7 );
      ++*v2;
      break;
    case 2u:
      mem<u32>(G<s32>(0x805ABDF8) + 1940936) = 1;
      b_camera_reset();
      if ( mem<u32>(G<s32>(0x805ABDF8) + 1921540) == 8 && mem<u32>(G<s32>(0x805ABDF8) + 1921556) == 1 )
      {
        mem<u32>(G<s32>(0x805ABDF8) + 1921540) = 0;
        v16 = 0;
        v17 = 0;
        mem<u32>(G<s32>(0x805ABDF8) + 1921556) = 5;
        v18 = mem<u32>(G<s32>(0x805ABDF8) + 43896 * mem<u32>(G<s32>(0x805ABDF8) + 614880) + 280);
        do
        {
          if ( b_life_check(v16) && (mem<u32>(G<s32>(0x805ABDF8) + v17 + 552) & 4) == 0 )
            mem<u32>(G<s32>(0x805ABDF8) + v17 + 280) -= v18;
          ++v16;
          v17 += 43896;
        }
        while ( v16 < 7 );
        v19 = 0;
        v20 = 0;
        mem<u32>(G<s32>(0x805ABDF8) + 43896 * mem<u32>(G<s32>(0x805ABDF8) + 614880) + 280) = P(mem<u32>(G<s32>(0x805ABDF8) + 43896 * mem<u32>(G<s32>(0x805ABDF8) + 614880) + 312) * mem<u32>(G<s32>(0x805ABDF8) + 614876));
        do
        {
          if ( b_life_check(v19) )
            b_speed_set(20, P((u8*)(G<s32>(0x805ABDF8) + v20)));
          ++v19;
          v20 += 43896;
        }
        while ( v19 < 7 );
        mem<u32>(G<s32>(0x805ABDF8) + 614876) = 20;
        make_speed_reel(P(mem<u32>(G<s32>(0x805ABDF8) + 614876)));
        mem<u32>(G<s32>(0x805ABDF8) + 614944) = P(mem<u32>(G<s32>(0x805ABDF8) + 614880));
        mem<u32>(G<s32>(0x805ABDF8) + 614948) = P(mem<u32>(G<s32>(0x805ABDF8) + 614884));
        mem<u32>(G<s32>(0x805ABDF8) + 614952) = P(mem<u32>(G<s32>(0x805ABDF8) + 614888));
        mem<u32>(G<s32>(0x805ABDF8) + 614956) = P(mem<u32>(G<s32>(0x805ABDF8) + 614892));
        mem<u32>(G<s32>(0x805ABDF8) + 614960) = P(mem<u32>(G<s32>(0x805ABDF8) + 614896));
        mem<u32>(G<s32>(0x805ABDF8) + 614964) = P(mem<u32>(G<s32>(0x805ABDF8) + 614900));
        mem<u32>(G<s32>(0x805ABDF8) + 614968) = P(mem<u32>(G<s32>(0x805ABDF8) + 614904));
        mem<u32>(G<s32>(0x805ABDF8) + 614972) = P(mem<u32>(G<s32>(0x805ABDF8) + 614908));
        mem<u8>(G<s32>(0x805ABDF8) + 1921560) = P(mem<u32>(G<s32>(0x805ABDF8) + 614880));
        mem<u8>(G<s32>(0x805ABDF8) + 1921568) = P(mem<u32>(G<s32>(0x805ABDF8) + 614880));
        mem<u8>(G<s32>(0x805ABDF8) + 1921561) = P(mem<u32>(G<s32>(0x805ABDF8) + 614884));
        mem<u8>(G<s32>(0x805ABDF8) + 1921569) = P(mem<u32>(G<s32>(0x805ABDF8) + 614884));
        mem<u8>(G<s32>(0x805ABDF8) + 1921562) = P(mem<u32>(G<s32>(0x805ABDF8) + 614888));
        mem<u8>(G<s32>(0x805ABDF8) + 1921570) = P(mem<u32>(G<s32>(0x805ABDF8) + 614888));
        mem<u8>(G<s32>(0x805ABDF8) + 1921563) = P(mem<u32>(G<s32>(0x805ABDF8) + 614892));
        mem<u8>(G<s32>(0x805ABDF8) + 1921571) = P(mem<u32>(G<s32>(0x805ABDF8) + 614892));
        mem<u8>(G<s32>(0x805ABDF8) + 1921564) = P(mem<u32>(G<s32>(0x805ABDF8) + 614896));
        mem<u8>(G<s32>(0x805ABDF8) + 1921572) = P(mem<u32>(G<s32>(0x805ABDF8) + 614896));
        mem<u8>(G<s32>(0x805ABDF8) + 1921565) = P(mem<u32>(G<s32>(0x805ABDF8) + 614900));
        mem<u8>(G<s32>(0x805ABDF8) + 1921573) = P(mem<u32>(G<s32>(0x805ABDF8) + 614900));
        mem<u8>(G<s32>(0x805ABDF8) + 1921566) = P(mem<u32>(G<s32>(0x805ABDF8) + 614904));
        mem<u8>(G<s32>(0x805ABDF8) + 1921574) = P(mem<u32>(G<s32>(0x805ABDF8) + 614904));
        mem<u8>(G<s32>(0x805ABDF8) + 1921567) = P(mem<u32>(G<s32>(0x805ABDF8) + 614908));
        mem<u8>(G<s32>(0x805ABDF8) + 1921575) = P(mem<u32>(G<s32>(0x805ABDF8) + 614908));
      }
      if ( mem<u32>(G<s32>(0x805ABDF8) + 1921556) == 1 && !mem<u32>(G<s32>(0x805ABDF8) + 1921540) )
      {
        if ( mem<u32>(G<s32>(0x805ABDF8) + 1921636) )
          v21 = 0;
        else
          v21 = !b_mess_busy_check() && b_damage_mess_busy_check() == 0;
        if ( v21 )
          ++*v2;
      }
      break;
    case 3u:
      b_turn_init(P(v2));
      b_camera_reset();
      mem<u32>(G<s32>(0x805ABDF8) + 614712) = P(mem<u32>(G<s32>(0x805ABDF8) + 614880));
      v22 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(G<s32>(0x805ABDF8) + 614712);
      b_phase_init(P(v2), P((u8*)v22));
      v23 = mem<u32>(G<s32>(0x805ABDF8) + 614712);
      if ( v23 < 3 )
      {
        mem<u32>(G<s32>(0x805ABDF8) + 1921544) = P(v23);
        mem<u32>(G<s32>(0x805ABDF8) + 1921552) = -1;
        v24 = mem<u32>(v22 + 584);
        if ( !v24 || mem<u32>(v22 + 588) )
        {
          if ( v24 )
          {
            set_string_num(3, P(mem<u32>(v22 + 588)));
            b_mess_entry(mem<s16>(v22 + 12), 0, 31, 1);
            at<u32>(v2, 8) = 120;
            *v2 = 9;
            v2[1] = 0;
          }
          else if ( (mem<u32>(v22 + 552) & 0x10) != 0 )
          {
            *v2 = 9;
            v2[1] = 1;
          }
          else
          {
            *v2 = 10;
            v2[1] = 0;
          }
        }
        else
        {
          *v2 = 10;
          v2[1] = 67;
        }
      }
      else
      {
        mem<u32>(G<s32>(0x805ABDF8) + 1921544) = -1;
        mem<u32>(G<s32>(0x805ABDF8) + 1921552) = -1;
        *v2 = 20;
        v2[1] = 0;
      }
      break;
    case 9u:
      v25 = (s8)t->at<u8>(25);
      v26 = G<s32>(0x805ABDF8) + 43896 * mem<u32>(G<s32>(0x805ABDF8) + 614712);
      if ( v25 == 1 )
      {
        if ( (mem<u32>(v26 + 552) & 0x10) != 0 )
        {
          set_string_dic(11, 0, mem<s16>(v26 + 2));
          b_mess_entry(mem<s16>(v26 + 12), 0, 37, 1);
          at<u32>(v2, 8) = 120;
          ++v2[1];
        }
        else
        {
          *v2 = 10;
          t->at<u8>(25) = 0;
        }
      }
      else if ( v25 >= 1 )
      {
        if ( v25 < 3 )
        {
          v28 = t->at<u32>(32);
          if ( v28 )
            at<u32>(v2, 8) = P(v28 - 1);
          if ( !at<u32>(v2, 8) )
          {
            *v2 = 10;
            v2[1] = 0;
          }
        }
      }
      else if ( v25 >= 0 )
      {
        v27 = t->at<u32>(32);
        if ( v27 )
          at<u32>(v2, 8) = P(v27 - 1);
        if ( !at<u32>(v2, 8) )
          ++v2[1];
      }
      break;
    case 0xAu:
      b_player_turn( P(v2), P((u8*)(G<s32>(0x805ABDF8) + 43896 * mem<u32>(G<s32>(0x805ABDF8) + 614712))), P(t));
      break;
    case 0x14u:
      b_enemy_turn( P(v2), P((u8*)(G<s32>(0x805ABDF8) + 43896 * mem<u32>(G<s32>(0x805ABDF8) + 614712))), P(t));
      break;
    case 0x1Eu:
      v29 = 0;
      v30 = 0;
      do
      {
        b_judgment_clear(v29);
        b_effect_req_clear(v29++);
        mem<u32>(G<s32>(0x805ABDF8) + v30 + 42796) = 0;
        v30 += 43896;
      }
      while ( v29 < 7 );
      mem<u32>(G<s32>(0x805ABDF8) + 614752) = 0;
      mem<u32>(G<s32>(0x805ABDF8) + 614756) = 0;
      v31 = b_choice_event_check( P(v2), P((u8*)(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 28 * mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 53) + 64)));
      if ( (-v31 | v31) >= 0 )
        goto LABEL_98;
      v32 = 0;
      for ( i = 0; i < 3; ++i )
      {
        if ( b_life_check(i) )
          ++v32;
      }
      if ( v32 )
      {
        *v2 = 40;
      }
      else
      {
LABEL_98:
        v34 = 0;
        v35 = 0;
        v36 = 0;
        mem<u16>(G<s32>(0x805ABDF8) + 1940872) = 0;
        do
        {
          if ( mem<u32>(G<s32>(0x805ABDF8) + v35 + 1937760) )
          {
            v37 = G<s32>(0x805ABDF8) + v36;
            if ( mem<u16>(G<s32>(0x805ABDF8) + v36) )
            {
              if ( !mem<u32>(v37 + 336) && pl_fm_equip_check(mem<s16>(v37 + 2), 74) && !mem<u16>(v37 + 42818) )
              {
                v38 = G<s32>(0x805ABDF8);
                v39 = mem<s16>(G<s32>(0x805ABDF8) + 1940872);
                mem<u16>(G<s32>(0x805ABDF8) + 1940872) = P(v39 + 1);
                mem<u16>(v38 + 2 * v39 + 1940866) = P(v34);
              }
            }
          }
          ++v34;
          v35 += 4;
          v36 += 43896;
        }
        while ( v34 < 3 );
        if ( mem<u16>(G<s32>(0x805ABDF8) + 1940872) )
        {
          mem<u16>(G<s32>(0x805ABDF8) + 1940874) = 0;
          ++*v2;
          v2[1] = 0;
        }
        else
        {
          *v2 += 2;
        }
      }
      break;
    case 0x1Fu:
      b_fukkatu(P(v2), 0);
      break;
    case 0x20u:
      v40 = 0;
      v41 = 0;
      v42 = 0;
      mem<u16>(G<s32>(0x805ABDF8) + 1940872) = 0;
      do
      {
        if ( mem<u32>(G<s32>(0x805ABDF8) + v41 + 1937760) )
        {
          v43 = G<s32>(0x805ABDF8) + v42;
          if ( mem<u16>(G<s32>(0x805ABDF8) + v42) )
          {
            if ( !mem<u32>(v43 + 336) && pl_fm_equip_check(mem<s16>(v43 + 2), 75) )
            {
              v44 = G<s32>(0x805ABDF8);
              v45 = mem<s16>(G<s32>(0x805ABDF8) + 1940872);
              mem<u16>(G<s32>(0x805ABDF8) + 1940872) = P(v45 + 1);
              mem<u16>(v44 + 2 * v45 + 1940866) = P(v40);
            }
          }
        }
        ++v40;
        v41 += 4;
        v42 += 43896;
      }
      while ( v40 < 3 );
      if ( mem<u16>(G<s32>(0x805ABDF8) + 1940872) )
      {
        mem<u16>(G<s32>(0x805ABDF8) + 1940874) = 0;
        ++*v2;
        v2[1] = 0;
      }
      else
      {
        *v2 += 2;
      }
      break;
    case 0x21u:
      b_fukkatu(P(v2), 1);
      break;
    case 0x22u:
      *v2 = 40;
      break;
    case 0x28u:
      mem<u16>(G<s32>(0x805ABDF8) + 1940872) = 0;
      mem<u16>(G<s32>(0x805ABDF8) + 1940874) = 0;
      if ( mem<u16>(G<s32>(0x805ABDF8) + 1940930) || mem<u16>(G<s32>(0x805ABDF8) + 1940932) )
      {
        v46 = b_choice_event_check( P(v2), P((u8*)(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 28 * mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 53) + 64)));
        if ( (-v46 | v46) < 0 && at<u32>(v2, 32) == 268435560 )
        {
          v47 = G<s32>(0x805ABDF8) + 1966080;
          if ( mem<u16>(G<s32>(0x805ABDF8) + 1940930) )
          {
            v48 = mem<s16>(G<s32>(0x805ABDF8) + 1940872);
            mem<u16>(G<s32>(0x805ABDF8) + 1940872) = P(v48 + 1);
            mem<u16>(v47 + 2 * v48 - 25214) = 0;
          }
          v49 = G<s32>(0x805ABDF8) + 1966080;
          if ( mem<u16>(G<s32>(0x805ABDF8) + 1940932) )
          {
            v50 = mem<s16>(G<s32>(0x805ABDF8) + 1940872);
            mem<u16>(G<s32>(0x805ABDF8) + 1940872) = P(v50 + 1);
            mem<u16>(v49 + 2 * v50 - 25214) = 1;
          }
        }
        else
        {
          if ( mem<u16>(G<s32>(0x805ABDF8) + 1940930) )
          {
            --mem<u16>(G<s32>(0x805ABDF8) + 1940930);
            v51 = G<s32>(0x805ABDF8);
            if ( !mem<u16>(G<s32>(0x805ABDF8) + 1940930) )
            {
              v52 = mem<s16>(G<s32>(0x805ABDF8) + 1940872);
              mem<u16>(G<s32>(0x805ABDF8) + 1940872) = P(v52 + 1);
              mem<u16>(v51 + 2 * v52 + 1940866) = 0;
            }
          }
          if ( mem<u16>(G<s32>(0x805ABDF8) + 1940932) )
          {
            --mem<u16>(G<s32>(0x805ABDF8) + 1940932);
            v53 = G<s32>(0x805ABDF8);
            if ( !mem<u16>(G<s32>(0x805ABDF8) + 1940932) )
            {
              v54 = mem<s16>(G<s32>(0x805ABDF8) + 1940872);
              mem<u16>(G<s32>(0x805ABDF8) + 1940872) = P(v54 + 1);
              mem<u16>(v53 + 2 * v54 + 1940866) = 1;
            }
          }
        }
      }
      v55 = b_choice_event_check( P(v2), P((u8*)(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 28 * mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 53) + 64)));
      if ( (-v55 | v55) < 0 && at<u32>(v2, 32) == 268435561 )
        mem<u16>(G<s32>(0x805ABDF8) + 1940872) = 0;
      if ( mem<s16>(G<s32>(0x805ABDF8) + 1940872) <= 0 )
      {
        *v2 = 50;
      }
      else
      {
        ++*v2;
        v2[1] = 0;
      }
      break;
    case 0x29u:
      b_fm_fukkatu(P(v2));
      break;
    case 0x2Au:
      *v2 = 50;
      break;
    case 0x32u:
      mem<u32>(G<s32>(0x805ABDF8) + 1921540) |= 8u;
      *v2 = 0;
      t->at<u8>(25) = 0;
      t->at<u8>(26) = 0;
      break;
    default:
      break;
  }
  v56 = 0;
  v57 = 0;
  v58 = 0;
  do
  {
    if ( b_life_check(v56) )
    {
      if ( !mem<u32>(G<s32>(0x805ABDF8) + 1921632) )
      {
        if ( mem<u32>(G<s32>(0x805ABDF8) + v57 + 320) )
          mem<u16>(G<s32>(0x805ABDF8) + v58 + 1921576) = P(100 * mem<u32>(G<s32>(0x805ABDF8) + v57 + 336) / mem<u32>(G<s32>(0x805ABDF8) + v57 + 344));
        else
          mem<u16>(G<s32>(0x805ABDF8) + v58 + 1921576) = 100;
      }
    }
    else
    {
      if ( !mem<u32>(G<s32>(0x805ABDF8) + 1921632) )
      {
        if ( mem<u32>(G<s32>(0x805ABDF8) + v57 + 320) )
          mem<u16>(G<s32>(0x805ABDF8) + v58 + 1921576) = P(100 * mem<u32>(G<s32>(0x805ABDF8) + v57 + 336) / mem<u32>(G<s32>(0x805ABDF8) + v57 + 344));
        else
          mem<u16>(G<s32>(0x805ABDF8) + v58 + 1921576) = 100;
      }
      mem<u16>(G<s32>(0x805ABDF8) + v58 + 1921590) = 2;
    }
    if ( mem<s16>(G<s32>(0x805ABDF8) + v58 + 1921576) > 100 )
      mem<u16>(G<s32>(0x805ABDF8) + v58 + 1921576) = 100;
    ++v56;
    v58 += 2;
    v57 += 43896;
  }
  while ( v56 < 7 );
  v59 = mem<u32>(G<s32>(0x805ABDF8) + 1921540);
  if ( v59 && mem<u32>(G<s32>(0x805ABDF8) + 1921556) == 1 )
  {
    if ( (v59 & 1) != 0 )
    {
      mem<u32>(G<s32>(0x805ABDF8) + 1921540) = P(v59 & 0xFFFFFFFE);
      mem<u32>(G<s32>(0x805ABDF8) + 1921556) = 2;
    }
    else if ( (v59 & 2) != 0 )
    {
      make_speed_reel_chg(P(mem<u32>(G<s32>(0x805ABDF8) + 614876)));
      v60 = 0;
      v61 = G<s32>(0x805ABDF8);
      v62 = G<s32>(0x805ABDF8);
      v63 = 2;
      do
      {
        if ( mem<u32>(v62 + 614880) != mem<s8>(v61 + 1921568) )
          break;
        v64 = v61 + 1;
        v65 = v62 + 4;
        ++v60;
        if ( mem<u32>(v65 + 614880) != mem<s8>(v64 + 1921568) )
          break;
        v66 = v64 + 1;
        v67 = v65 + 4;
        ++v60;
        if ( mem<u32>(v67 + 614880) != mem<s8>(v66 + 1921568) )
          break;
        v68 = v66 + 1;
        v69 = v67 + 4;
        ++v60;
        if ( mem<u32>(v69 + 614880) != mem<s8>(v68 + 1921568) )
          break;
        v61 = v68 + 1;
        v62 = v69 + 4;
        ++v60;
        --v63;
      }
      while ( v63 );
      mem<u32>(G<s32>(0x805ABDF8) + 1921540) &= ~2u;
      if ( v60 != 8 )
      {
        mem<u32>(G<s32>(0x805ABDF8) + 1921556) = 3;
        mem<u8>(G<s32>(0x805ABDF8) + 1921560) = P(mem<u8>(G<s32>(0x805ABDF8) + 1921568));
        mem<u8>(G<s32>(0x805ABDF8) + 1921568) = P(mem<u32>(G<s32>(0x805ABDF8) + 614880));
        mem<u8>(G<s32>(0x805ABDF8) + 1921561) = P(mem<u8>(G<s32>(0x805ABDF8) + 1921569));
        mem<u8>(G<s32>(0x805ABDF8) + 1921569) = P(mem<u32>(G<s32>(0x805ABDF8) + 614884));
        mem<u8>(G<s32>(0x805ABDF8) + 1921562) = P(mem<u8>(G<s32>(0x805ABDF8) + 1921570));
        mem<u8>(G<s32>(0x805ABDF8) + 1921570) = P(mem<u32>(G<s32>(0x805ABDF8) + 614888));
        mem<u8>(G<s32>(0x805ABDF8) + 1921563) = P(mem<u8>(G<s32>(0x805ABDF8) + 1921571));
        mem<u8>(G<s32>(0x805ABDF8) + 1921571) = P(mem<u32>(G<s32>(0x805ABDF8) + 614892));
        mem<u8>(G<s32>(0x805ABDF8) + 1921564) = P(mem<u8>(G<s32>(0x805ABDF8) + 1921572));
        mem<u8>(G<s32>(0x805ABDF8) + 1921572) = P(mem<u32>(G<s32>(0x805ABDF8) + 614896));
        mem<u8>(G<s32>(0x805ABDF8) + 1921565) = P(mem<u8>(G<s32>(0x805ABDF8) + 1921573));
        mem<u8>(G<s32>(0x805ABDF8) + 1921573) = P(mem<u32>(G<s32>(0x805ABDF8) + 614900));
        mem<u8>(G<s32>(0x805ABDF8) + 1921566) = P(mem<u8>(G<s32>(0x805ABDF8) + 1921574));
        mem<u8>(G<s32>(0x805ABDF8) + 1921574) = P(mem<u32>(G<s32>(0x805ABDF8) + 614904));
        mem<u8>(G<s32>(0x805ABDF8) + 1921567) = P(mem<u8>(G<s32>(0x805ABDF8) + 1921575));
        mem<u8>(G<s32>(0x805ABDF8) + 1921575) = P(mem<u32>(G<s32>(0x805ABDF8) + 614908));
      }
    }
    else if ( (v59 & 4) != 0 )
    {
      mem<u32>(G<s32>(0x805ABDF8) + 1921540) = P(v59 & 0xFFFFFFFB);
      mem<u32>(G<s32>(0x805ABDF8) + 1921556) = 4;
    }
  }
  ++mem<u32>(G<s32>(0x805ABDF8) + 1940976);
  mem<u32>(G<s32>(0x805ABDF8) + 1940964) = 0;
  mem<u32>(G<s32>(0x805ABDF8) + 1940968) = 0;
  if ( (&G<s16>(0x8047858C))[0] && !mem<u32>(G<s32>(0x805ABDF8) + 1940972) )
  {
    if ( (u16)(g_pad[0].cstickAngle + 0x2000) >> 14 == 2 )
    {
      mem<u32>(G<s32>(0x805ABDF8) + 1940968) = 1;
      mem<u32>(G<s32>(0x805ABDF8) + 1940964) = 0;
    }
    else if ( !((u16)(g_pad[0].cstickAngle + 0x2000) >> 14) )
    {
      mem<u32>(G<s32>(0x805ABDF8) + 1940964) = 1;
      mem<u32>(G<s32>(0x805ABDF8) + 1940968) = 0;
    }
    mem<u32>(G<s32>(0x805ABDF8) + 1940972) = 10;
  }
  v70 = mem<u32>(G<s32>(0x805ABDF8) + 1940972);
  if ( v70 )
    mem<u32>(G<s32>(0x805ABDF8) + 1940972) = P(v70 - 1);
  if ( !G<u8>(0x805ABDEC) )
  {
    if ( !G<s16>(0x805ABDFC) && g_pad[1].cstickLevel > 5 )
    {
      G<s16>(0x805ABDFC) = 1;
      if ( g_pad[1].cstickAngle < -8192 || g_pad[1].cstickAngle > 0x2000 )
      {
        if ( g_pad[1].cstickAngle > -24576 && g_pad[1].cstickAngle < 24576 )
        {
          if ( g_pad[1].cstickAngle > -8192 || g_pad[1].cstickAngle < -24576 )
          {
            if ( g_pad[1].cstickAngle >= 0x2000 && g_pad[1].cstickAngle <= 24576 && (g_pad[1].held & 0x20) == 0 )
            {
              v83 = 0;
              v84 = 0;
              do
              {
                if ( b_life_check(v83) )
                {
                  mem<u32>(G<s32>(0x805ABDF8) + v84 + 336) = P(mem<u32>(G<s32>(0x805ABDF8) + v84 + 344));
                  mem<u32>(G<s32>(0x805ABDF8) + v84 + 42824) = 100;
                }
                ++v83;
                v84 += 43896;
              }
              while ( v83 < 3 );
            }
          }
          else if ( (g_pad[1].held & 0x20) != 0 )
          {
            v79 = 3;
            v80 = 131688;
            do
            {
              if ( b_life_check(v79) )
                mem<u32>(G<s32>(0x805ABDF8) + v80 + 336) = 10;
              ++v79;
              v80 += 43896;
            }
            while ( v79 < 7 );
          }
          else
          {
            v81 = 0;
            v82 = 0;
            do
            {
              if ( b_life_check(v81) )
              {
                mem<u32>(G<s32>(0x805ABDF8) + v82 + 336) = 10;
                mem<u32>(G<s32>(0x805ABDF8) + v82 + 42824) = 10;
              }
              ++v81;
              v82 += 43896;
            }
            while ( v81 < 3 );
          }
        }
        else if ( (g_pad[1].held & 0x20) != 0 )
        {
          v75 = 3;
          v76 = 131688;
          do
          {
            if ( b_life_check(v75) )
              mem<u32>(G<s32>(0x805ABDF8) + v76 + 336) = P(mem<u32>(G<s32>(0x805ABDF8) + v76 + 344) / 4);
            ++v75;
            v76 += 43896;
          }
          while ( v75 < 7 );
        }
        else
        {
          v77 = 0;
          v78 = 0;
          do
          {
            if ( b_life_check(v77) )
            {
              mem<s32>(G<s32>(0x805ABDF8) + v78 + 336) /= 2;
              if ( !mem<u32>(G<s32>(0x805ABDF8) + v78 + 336) )
                mem<u32>(G<s32>(0x805ABDF8) + v78 + 336) = 1;
              mem<u32>(G<s32>(0x805ABDF8) + v78 + 42824) = 10;
            }
            ++v77;
            v78 += 43896;
          }
          while ( v77 < 3 );
        }
      }
      else if ( (g_pad[1].held & 0x20) != 0 )
      {
        v71 = 3;
        v72 = 131688;
        do
        {
          if ( b_life_check(v71) )
            mem<u32>(G<s32>(0x805ABDF8) + v72 + 336) = P(mem<u32>(G<s32>(0x805ABDF8) + v72 + 344));
          ++v71;
          v72 += 43896;
        }
        while ( v71 < 7 );
      }
      else
      {
        v73 = 0;
        v74 = 0;
        do
        {
          if ( b_life_check(v73) )
          {
            mem<u32>(G<s32>(0x805ABDF8) + v74 + 336) = 9999;
            mem<u32>(G<s32>(0x805ABDF8) + v74 + 42824) = 100;
          }
          ++v73;
          v74 += 43896;
        }
        while ( v73 < 3 );
      }
    }
    if ( !g_pad[1].cstickLevel )
      G<s16>(0x805ABDFC) = 0;
  }
  for ( j = 0; ; ++j )
  {
    v86 = mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 16);
    if ( j >= v86 )
      break;
    v99[b_get_em_num(v86, j)] = j;
  }
  v87 = P(&v100);
  v88 = 3;
  v89 = 64;
  while ( v88 < mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 16) + 3 )
  {
    v90 = G<s32>(0x805ABDF8) + 43896 * (mem<s16>((u32)(v87) - 2 * (3)) + 3);
    if ( mem<u16>(v90) )
    {
      str__FPce = P((char*)make_str("E%1d LE %6d/%6d", v88 - 2, P(mem<u32>(v90 + 336)), P(mem<u32>(v90 + 344))));
      print_dfont(32, v89, P(str__FPce), 0xFFFFFFFF, 17, 0);
      v89 += 16;
    }
    v87 += 2;
    ++v88;
  }
  v92 = mem<u32>(G<s32>(0x805ABDF8) + 614544);
  if ( (v92 & 0x10000000) != 0 )
  {
    print_dfont(32, 252, "EVENT BATTLE", 0xFFFFFFFF, 17, 0);
    print_dfont(240, 252, P(mem<u32>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 56)), 0xFFFFFFFF, 17, 0);
  }
  else
  {
    v93 = P((char*)make_str("ENCOUNT BATTLE %x", v92));
    print_dfont(32, 252, P(v93), 0xFFFFFFFF, 17, 0);
  }
  v94 = P((char*)make_str("BUSY CNT = %d", P(mem<u32>(G<s32>(0x805ABDF8) + 1921636))));
  print_dfont(32, 316, P(v94), 0xFFFFFFFF, 17, 0);
  v95 = 14221312 - get_arc_size(P(mem<u32>(G<s32>(0x805ABDF8) + 614676)));
  arc_size__Fs = get_arc_size(P(mem<u32>(G<s32>(0x805ABDF8) + 614676)));
  v97 = P((char*)make_str("NOW ARC_SIZE = %8X,%8X", arc_size__Fs, v95));
  return print_dfont(32, 332, P(v97), 0xFFFFFFFF, 17, 0);
}

// 80109C64 battle_sensei__FP7task_st
void battle_sensei(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 result = 0;

  v2 = mem<u32>(G<s32>(0x805ABDF8) + 614692);
  if ( v2 == 1 )
  {
    b_mess_entry(-1, 0, 63, 0);
    v3 = game_rand();
    b_stream_start(mem<s16>(gc<u8>(0x8031CB44) + 2 * (mem<s16>(G<s32>(0x805ABDF8) + 43896 * (v3 % mem<u32>(G<s32>(0x805ABDF8) + 614704)) + 2))));
    t->at<u8>(24) = 2;
  }
  else if ( v2 == 2 )
  {
    b_mess_entry(-1, 0, 64, 0);
    t->at<u8>(24) = 2;
    ++mem<s32>(gc<u8>(0x804A38D0));
    mem<s32>(gc<u8>(0x804A38D0)) = P(b_max_counter_check(mem<s32>(gc<u8>(0x804A38D0))));
    if ( mem<s32>(gc<u8>(0x804A38D0)) >= 30 )
      flag_on(1332);
  }
  else
  {
    t->at<u8>(24) = 3;
  }
  t->at<u8>(25) = 0;
  mem<u32>(t) = reinterpret_cast<u32>(&battle_core);
  result = G<s32>(0x805ABDF8) + 1966080;
  mem<u32>(G<s32>(0x805ABDF8) + 1940936) = 1;
  return;
}

// 80109DA8 battle_appear_wait__FP7task_st
void battle_appear_wait(task_st* t) {
    s32 v2 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  if ( mem<u8>(a1 + 24) == 1 )
  {
    if ( mem<u32>(a1 + 16) )
    {
      v2 = 0;
      if ( !mem<u16>(G<s32>(0x805ABDF8) + 616978) )
      {
        v2 = 1;
        if ( !mem<u16>(G<s32>(0x805ABDF8) + 616980) )
        {
          v2 = 2;
          if ( !mem<u16>(G<s32>(0x805ABDF8) + 616982) )
          {
            v2 = 3;
            if ( !mem<u16>(G<s32>(0x805ABDF8) + 616984) )
            {
              v2 = 4;
              if ( !mem<u16>(G<s32>(0x805ABDF8) + 616986) )
              {
                v2 = 5;
                if ( !mem<u16>(G<s32>(0x805ABDF8) + 616988) )
                {
                  v2 = 6;
                  if ( !mem<u16>(G<s32>(0x805ABDF8) + 616990) )
                    v2 = 7;
                }
              }
            }
          }
        }
      }
      if ( v2 == 7 )
      {
        a1 = P(0x80110000u);
        mem<u32>(t) = reinterpret_cast<u32>(&battle_sensei);
      }
      else
      {
        mem<u32>(a1 + 16) = 0;
        make_fm_hz_task(P(a1));
        a1 = P(0x80110000u);
        mem<u32>(t) = 0x80109D8Cu;
      }
      t->at<u8>(24) = 0;
    }
  }
  else if ( !mem<u8>(a1 + 24) )
  {
    mem<u32>(a1 + 16) = 0;
    make_appear_task(P(a1));
    ++t->at<u8>(24);
  }
  return;
}

// 80109F00 battle_tbl_init__FP7task_st
void battle_tbl_init(task_st* t) {
    alignas(8) u8 frame_[104] = {};  // original stack layout
    s32 (&v12)[24] = *reinterpret_cast<s32 (*)[24]>(frame_ + 8);
    u8* v2 = nullptr;
    s32 v3 = 0;
    u8* cam_info__Fi = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    s16 v7 = 0;
    u8* v8 = nullptr;
    s32 v9 = 0;
    bool v10 = 0;

  v2 = P(&t->at<u8>(24));
  battle_tbl_set(P(&t->at<u8>(24)));
  set_battle_shadow( P((gc<u8>(0x80348234) + 1 * (84 * mem<s16>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 2)))), P((gc<u8>(0x80348234) + 1 * (84 * mem<s16>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 2) + 12))));
  mem<u32>(G<s32>(0x805ABDF8) + 614648) = P(mem<u32>(gc<u8>(0x80348228) + 4 * (21 * mem<s16>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 2) + 2)));
  b_get_camera(P(v12));
  b_set_camera3(1, 4, 0, 0);
  b_get_camera(P((u8*)(G<s32>(0x805ABDF8) + 614628)));
  v3 = mem<s16>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 54);
  if ( (mem<u32>(G<s32>(0x805ABDF8) + 614544) & 0x10000000) != 0 )
  {
    if ( v3 >= 0 )
    {
      b_set_camera3(v3, 1, 0, 0);
      b_get_camera(P((u8*)(G<s32>(0x805ABDF8) + 614628)));
    }
  }
  else if ( v3 >= 0 )
  {
    cam_info__Fi = P(get_cam_info(v3));
    mem<f32>(G<s32>(0x805ABDF8) + 614628) = mem<f32>(cam_info__Fi);
    mem<f32>(G<s32>(0x805ABDF8) + 614632) = mem<f32>(cam_info__Fi + 4);
    mem<f32>(G<s32>(0x805ABDF8) + 614636) = mem<f32>(cam_info__Fi + 8);
    mem<u16>(G<s32>(0x805ABDF8) + 614640) = P(mem<u16>(cam_info__Fi + 12));
    mem<u16>(G<s32>(0x805ABDF8) + 614642) = P(mem<u16>(cam_info__Fi + 14));
    mem<u16>(G<s32>(0x805ABDF8) + 614644) = P(mem<u16>(cam_info__Fi + 16));
    mem<u8>(G<s32>(0x805ABDF8) + 614646) = -1;
    mem<u8>(G<s32>(0x805ABDF8) + 614647) = 0;
  }
  b_set_camera2(P(v12));
  v5 = G<s32>(0x805ABDF8);
  v6 = at<u32>(v2, 32);
  gc_memset(P(G<s32>(0x805ABDF8) + 614584), 0, 16);
  mem<u32>(G<s32>(0x805ABDF8) + 614708) = 0;
  mem<u32>(v5 + 614544) = P(v6);
  v7 = Serch_PushARAM();
  v9 = mem<u32>(G<s32>(0x805ABDF8) + 614688);
  v10 = v9 == v7;
  v8 = P(G<s32>(0x805ABDF8) + 589824);
  if ( !v10 )
  {
    while ( 1 )
    {
      v8 = P(Serch_PushARAM());
      if ( v9 >= (s16)v8 )
        break;
      v8 = P((u8*)Se_Off_Grp((s16)v9++));
    }
  }
  while ( mem<u32>(G<s32>(0x805ABDF8) + 614688) != (s16)Serch_PushARAM() )
    v8 = P(Se_Pop());
  mem<u32>(t) = reinterpret_cast<u32>(&battle_appear_wait);
  *v2 = 0;
  return;
}

// 8010A150 battle_core_init__FP7task_st
void battle_core_init(task_st* t) {
    u32* v2 = nullptr;
    s32 v3 = 0;
    s32 result = 0;
    s32 v5 = 0;
    s32* v6 = nullptr;
    s32* v7 = nullptr;
    char v8 = 0;

  set_fog(300000.0f, 300000.0f, 0, 1);
  clear_chr_info();
  init_particle(P(t), 606732288);
  set_battle_shadow(nullptr, nullptr);
  v2 = P((u32*)G<s32>(0x805ABDF8));
  v3 = gc_memset(P(G<s32>(0x805ABDF8)), 0, 1940992);
  mem<u32>(v2 + (153671)) = P((s16)Serch_PushARAM());
  mem<u32>(v2 + (153672)) = P(mem<u32>(G<s32>(0x805ABDF8) + 614684));
  mem<u32>(v2 + (153669)) = 5;
  mem<u32>(v2 + (480426)) = P(t->at<u32>(52));
  mem<u32>(v2 + (153636)) = P(t->at<u32>(56));
  mem<u32>(v2 + (153662)) = -1;
  make_battle_eye(P(t));
  make_judgment_task(P(t));
  make_battle_world(P(t));
  make_battle_post(P(t));
  make_battle_dmg_mess(P(t));
  make_battle_mess(P(t));
  mem<u32>(G<s32>(0x805ABDF8) + 1921536) = 0;
  make_battle_cockpit(P(t));
  mem<u32>(t) = reinterpret_cast<u32>(&battle_tbl_init);
  ++mem<s32>(gc<u8>(0x804A3760));
  mem<s32>(gc<u8>(0x804A3760)) = P(b_max_counter_check(mem<s32>(gc<u8>(0x804A3760))));
  if ( mem<s32>(gc<u8>(0x804A3760)) == 100 )
    check_target_data(7);
  if ( mem<s32>(gc<u8>(0x804A3760)) == 500 )
    check_target_data(8);
  ++mem<s32>(gc<u8>(0x804A38CC));
  mem<s32>(gc<u8>(0x804A38CC)) = P(b_max_counter_check(mem<s32>(gc<u8>(0x804A38CC))));
  if ( mem<s32>(gc<u8>(0x804A38CC)) >= 30 )
    flag_on(1331);
  result = (s32)&G<u8>(0x804A0000);
  v5 = 0;
  v6 = P(&g_frameCount);
  while ( v5 < mem<u8>(gc<u8>(0x804A3294)) )
  {
    v7 = P(&(&g_frameCount)[mem<s8>(reinterpret_cast<u8*>(v6) + 4661)]);
    ++mem<s32>(v7 + (1473));
    result = b_max_counter_check(mem<s32>(gc<u8>(0x804A2060) + 4 * (mem<s8>(reinterpret_cast<u8*>(v6) + 4661) + 1473)));
    v8 = mem<u8>(reinterpret_cast<u8*>(v6) + 4661);
    v6 = P((s32*)((char*)v6 + 1));
    ++v5;
    mem<s32>(gc<u8>(0x804A2060) + 4 * (v8 + 1473)) = P(result);
  }
  return;
}

// 8010A348 make_battle_core__FP7task_stiP7ENC_TBLi
s32 make_battle_core(task_st* t, s32 a2, u8* a3, s32 a4) {
    s32* task__FPFP7task_st_vP7task_stUl = nullptr;

  task__FPFP7task_st_vP7task_stUl = P((s32*)b_make_task( battle_core_init, P(t), 0x24200001u));
  std::memcpy(P(&G<u8>(0x80561880)), P(&g_frameCount), 0x1898);
  mem<u32>(G<s32>(0x805ABDF8) + 1940976) = 0;
  mem<s32>(task__FPFP7task_st_vP7task_stUl + (14)) = P(a2);
  mem<s32>(task__FPFP7task_st_vP7task_stUl + (16)) = P((s32)a3);
  mem<s32>(task__FPFP7task_st_vP7task_stUl + (15)) = P(a4);
  b_player_layout(mem<s32>(task__FPFP7task_st_vP7task_stUl + (14)));
  party_battle_built(mem<s32>(task__FPFP7task_st_vP7task_stUl + (14)));  // port: fighters in battle
  return gc_memset(P((s32)(gc<u8>(0x804A3830))), 0, 156);
}
