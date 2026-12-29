// btl_calc.o: draft translation, see work/tools/dec2cpp.py.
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

// 800E9770 em22_skill184_calc__FP17_BTL_JUDGMENT_REQP16BTL_JUDGMENT_TBL
s32 em22_skill184_calc(u8* a1, u8* a2) {
    s32 v2 = 0;
    s32 v3 = 0;

  v2 = G<s32>(0x805ABDF8);
  v3 = 43896 * at<s16>(a1, 50);
  mem<u32>(a2) = 1;
  at<u32>(a2, 48) = P(mem<u32>(v2 + v3 + 336) - 1);
  if ( mem<s32>(v2 + v3 + 416) >= 6 )
    at<u32>(a2, 48) = 0;
  return btl_damage(at<s16>(a1, 50), at<u32>(a2, 48), 0, 3);
}

// 800E97E0 skill073_calc__FP17_BTL_JUDGMENT_REQP16BTL_JUDGMENT_TBL
s32 skill073_calc(u8* a1, u8* a2) {
    s32 v3 = 0;
    s32 result = 0;
    u32* v5 = nullptr;
    s32 v6 = 0;

  v3 = 43896 * at<s16>(a1, 50);
  result = G<s32>(0x805ABDF8) + 43896 * at<s16>(a1, 48);
  v5 = P((u32*)(G<s32>(0x805ABDF8) + v3));
  if ( mem<u32>(a2) && at<s32>(a2, 48) > 0 )
  {
    v6 = 25;
    if ( mem<u32>(result + 324) >= mem<u32>(v5 + (81)) )
      v6 = 50;
    result = game_rand();
    if ( v6 > result % 101 )
    {
      at<u16>(a2, 46) = 2;
      mem<u32>(v5 + (70)) = P(mem<u32>(v5 + (71)));
      return b_speed_reel_cheange_req();
    }
  }
  return result;
}

// 800E98AC skill039_calc__FP17_BTL_JUDGMENT_REQP16BTL_JUDGMENT_TBL
s32 skill039_calc(u8* a1, u8* a2) {
    s32 v2 = 0;

  v2 = 43896 * at<s16>(a1, 50) + 548;
  mem<u32>(G<s32>(0x805ABDF8) + v2) |= 1u;
  return b_damage_mess_entry(at<s16>(a1, 50), 7, 0, 0);
}

// 800E9900 b_virvration__FP16BTL_JUDGMENT_TBL
s32 b_virvration(u8* a1) {
    s32 v1 = 0;
    s32 v2 = 0;

  v1 = -1;
  if ( mem<u32>(a1) && at<s32>(a1, 48) > 0 )
  {
    if ( mem<u32>(G<s32>(0x805ABDF8) + 1921716) )
    {
      v2 = at<s16>(a1, 22);
      if ( v2 == 1 || v2 == 2 )
        v1 = 4;
      else
        v1 = 5;
    }
    else if ( !at<u16>(a1, 22) )
    {
      a1 = P((u8*)at<s16>(a1, 24));
      switch ( (u32)a1 )
      {
        case 0x6Fu:
          v1 = 8;
          break;
        case 0x72u:
          v1 = 25;
          break;
        case 0x7Au:
          v1 = 9;
          break;
        case 0x7Bu:
          v1 = 10;
          break;
        case 0x7Cu:
          v1 = 11;
          break;
        case 0x7Du:
          v1 = 12;
          break;
        case 0x7Eu:
          v1 = 13;
          break;
        case 0x87u:
          v1 = 14;
          break;
        case 0x88u:
          v1 = 15;
          break;
        case 0x89u:
          v1 = 16;
          break;
        case 0x8Au:
          v1 = 17;
          break;
        case 0x8Bu:
          v1 = 18;
          break;
        case 0x8Cu:
          v1 = 19;
          break;
        case 0x8Du:
          v1 = 20;
          break;
        case 0x8Eu:
          v1 = 21;
          break;
        case 0x8Fu:
          v1 = 22;
          break;
        case 0x91u:
          v1 = 26;
          break;
        case 0x92u:
          v1 = 27;
          break;
        case 0x96u:
          v1 = 28;
          break;
        case 0x9Au:
          v1 = 29;
          break;
        case 0x9Cu:
          v1 = 32;
          break;
        case 0x9Du:
          v1 = 33;
          break;
        case 0x9Eu:
          v1 = 34;
          break;
        case 0x9Fu:
          v1 = 35;
          break;
        case 0xA0u:
          v1 = 36;
          break;
        case 0xA1u:
          v1 = 37;
          break;
        default:
          break;
      }
    }
    if ( v1 != -1 )
      { vibration_entry(v1); return 0; }
  }
  return (s32)a1;
}

// 800E9A84 skill071_calc__FP17_BTL_JUDGMENT_REQP16BTL_JUDGMENT_TBL
s32 skill071_calc(u8* a1, u8* a2) {
    s32 result = 0;
    f32* v3 = nullptr;

  result = 43896 * at<s16>(a1, 50);
  if ( mem<u32>(a2) )
  {
    if ( at<u16>(a2, 38) != 1 )
    {
      v3 = P((f32*)(G<s32>(0x805ABDF8) + result));
      return make_efc( 60, P(v3 + 39), 0, P(v3 + 10650), 0, (f32)(mem<f32>(v3 + (18)) + mem<f32>(v3 + (21))), (f32)(mem<f32>(v3 + (19)) + mem<f32>(v3 + (22))), (f32)(mem<f32>(v3 + (20)) + mem<f32>(v3 + (23))), 1.0f);
    }
  }
  return result;
}

// 800E9B18 b_operation_reset__Fv
s32 b_operation_reset() {
    s32 result = 0;

  mem<u32>(G<s32>(0x805ABDF8) + 576) = 0;
  mem<u32>(G<s32>(0x805ABDF8) + 44472) = 0;
  mem<u32>(G<s32>(0x805ABDF8) + 88368) = 0;
  mem<u32>(G<s32>(0x805ABDF8) + 132264) = 0;
  mem<u32>(G<s32>(0x805ABDF8) + 176160) = 0;
  mem<u32>(G<s32>(0x805ABDF8) + 220056) = 0;
  mem<u32>(G<s32>(0x805ABDF8) + 263952) = 0;
  result = G<s32>(0x805ABDF8) + 589824;
  mem<u32>(G<s32>(0x805ABDF8) + 614976) = 0;
  return result;
}

// 800E9B7C sub_800E9B7C
s32 sub_800E9B7C(s32 a1, s32* a2) {
    u8* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;

  v4 = P((u8*)(a1 + 8));
  v6 = mem<s16>(a1 + 50);
  v5 = mem<s16>(a1 + 48);
  v7 = G<s32>(0x805ABDF8) + 43896 * v5;
  mem<s32>(a2) = P(btl_hit_calc(v5, v6, P(v4)));
  if ( !mem<s32>(a2) )
    return b_damage_mess_entry(mem<s16>(a1 + 50), 14, 0, 0);
  mem<s32>(a2 + (12)) = P(mem<u32>(v7 + 336) / mem<u32>(gc<u8>(0x80343868) + 2 * (18 * mem<s16>(a1 + 56) + 2)));
  btl_damage(mem<s16>(a1 + 50), mem<s32>(a2 + (12)), 0, 3);
  return b_hit_effect_entry(P((u8*)a1));
}

// 800E9D48 pl_waza068_calc__FP17_BTL_JUDGMENT_REQP16BTL_JUDGMENT_TBL
s32 pl_waza068_calc(u8* a1, u8* a2) {
    s32 result = 0;
    s32 v3 = 0;

  result = at<s16>(a1, 50);
  v3 = G<s32>(0x805ABDF8) + 43896 * result;
  if ( mem<u32>(v3 + 336) )
  {
    b_format(P((u8*)(G<s32>(0x805ABDF8) + 43896 * result)));
    b_damage_mess_entry(mem<s16>(v3 + 12), 6, 0, 0);
    return make_efc( 211, P(v3 + 156), 0, P(v3 + 42600), 0, mem<f32>(v3 + 72), mem<f32>(v3 + 76), mem<f32>(v3 + 80), 1.0f);
  }
  return result;
}

// 800E9DD8 pl_waza057_calc__FP17_BTL_JUDGMENT_REQP16BTL_JUDGMENT_TBL
s32 pl_waza057_calc(u8* a1, u8* a2) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    u32* v8 = nullptr;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    u32 v12 = 0;

  v2 = at<s16>(a1, 50);
  v3 = G<s32>(0x805ABDF8);
  v4 = 43896 * at<s16>(a1, 48);
  mem<u32>(a2) = 1;
  v5 = at<u16>(a1, 30) & 0xF0;
  v6 = v3 + v4;
  v7 = mem<u32>(v3 + v4 + 56);
  v8 = P((u32*)(v3 + 43896 * v2));
  if ( v5 == 64 )
  {
    v9 = mem<u32>(v8 + (106));
  }
  else
  {
    if ( (at<u16>(a1, 30) & 0xF0u) >= 0x40 )
    {
LABEL_23:
      v9 = mem<u32>(v8 + (107));
      goto LABEL_24;
    }
    if ( v5 == 32 )
    {
      v9 = mem<u32>(v8 + (105));
      if ( v9 != 7 )
      {
        v11 = mem<u32>(v8 + (137));
        if ( (v11 & 0x20) != 0 )
        {
          v9 += 2;
        }
        else if ( (v11 & 0x10) != 0 )
        {
          ++v9;
        }
        if ( v9 >= 7 )
          v9 = 6;
      }
    }
    else
    {
      if ( (at<u16>(a1, 30) & 0xF0u) >= 0x20 || v5 != 16 )
        goto LABEL_23;
      v9 = mem<u32>(v8 + (104));
      if ( v9 != 7 )
      {
        v10 = mem<u32>(v8 + (137));
        if ( (v10 & 8) != 0 )
        {
          v9 += 2;
        }
        else if ( (v10 & 4) != 0 )
        {
          ++v9;
        }
        if ( v9 >= 7 )
          v9 = 6;
      }
    }
  }
LABEL_24:
  v12 = (s32)((u64)(1374389535LL * v7 * mem<s16>(gc<u8>(0x8031B278) + 2 * (v9))) >> 32) >> 5;
  at<u32>(a2, 48) = P(v12 + (v12 >> 31));
  mem<u32>(v6 + 56) = 0;
  return btl_damage(at<s16>(a1, 50), at<u32>(a2, 48), 0, 3);
}

// 800E9F34 btl_dmg_post_calc__FP17_BTL_JUDGMENT_REQP16BTL_JUDGMENT_TBL
s32 btl_dmg_post_calc(u8* a1, u8* a2) {
    s32 v4 = 0;
    s32 result = 0;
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

  v4 = at<s16>(a1, 50);
  result = 43896 * at<s16>(a1, 48);
  v6 = G<s32>(0x805ABDF8) + result;
  v7 = G<s32>(0x805ABDF8) + 43896 * v4;
  if ( mem<u32>(a2) != 1 )
    return result;
  result = at<s16>(a1, 54);
  if ( result != 3 )
  {
    if ( result >= 3 )
      return result;
    if ( at<u16>(a1, 54) )
    {
      if ( result >= 0 )
      {
        if ( at<u16>(a1, 56) == 30 )
        {
          v17 = at<u32>(a2, 48);
          if ( v17 > 0 )
          {
            mem<f32>(v7 + 42740) = mem<f32>(v7 + 72) + mem<f32>(v7 + 84);
            mem<f32>(v7 + 42744) = mem<f32>(v7 + 76) + mem<f32>(v7 + 88);
            mem<f32>(v7 + 42748) = mem<f32>(v7 + 80) + mem<f32>(v7 + 92);
            mem<f32>(v7 + 42752) = mem<f32>(v6 + 72) + mem<f32>(v6 + 84);
            mem<f32>(v7 + 42756) = mem<f32>(v6 + 76) + mem<f32>(v6 + 88);
            mem<f32>(v7 + 42760) = mem<f32>(v6 + 80) + mem<f32>(v6 + 92);
            mem<s32>(gc<u8>(0x80343314)) = P(v17);
            if ( result == 1 )
            {
              b_add_judgment_list( at<s16>(a1, 48), at<s16>(a1, 48), 2, 5, P((u8*)(G<s32>(0x805ABDF8) + 1940976)), 100);
              result = make_efc( mem<s16>(gc<u8>(0x805AB86A)), P(v7 + 156), 0, P(v7 + 42600), 0, 0.0f, 0.0f, 0.0f, 1.0f);
            }
            else
            {
              b_add_judgment_list( at<s16>(a1, 48), at<s16>(a1, 48), 2, 5, P((u8*)(G<s32>(0x805ABDF8) + 1940976)), 100);
              result = make_efc( mem<s16>(gc<u8>(0x805AB86C)), P(v7 + 156), 0, P(v7 + 42600), 0, 0.0f, 0.0f, 0.0f, 1.0f);
            }
          }
        }
        if ( at<u16>(a2, 12) == 2 )
          goto LABEL_99;
        result = pl_fm_equip_check(mem<s16>(v6 + 2), 77);
        if ( !result )
          goto LABEL_99;
        result = (s32)&g_frameCount;
        if ( mem<u8>(gc<u8>(0x804A3294)) >= 3 )
        {
          result = G<s32>(0x805ABDF8) + 589824;
          if ( (mem<u16>(G<s32>(0x805ABDF8) + 614552) & 2) != 0 )
          {
            v18 = 0;
          }
          else if ( mem<u32>(G<s32>(0x805ABDF8) + 336) )
          {
            result = G<s32>(0x805ABDF8) + 43896;
            if ( mem<u32>(G<s32>(0x805ABDF8) + 44232) )
            {
              result = G<s32>(0x805ABDF8) + 109432;
              v18 = mem<u32>(G<s32>(0x805ABDF8) + 88128) != 0;
            }
            else
            {
              v18 = 0;
            }
          }
          else
          {
            v18 = 0;
          }
        }
        else
        {
          v18 = 0;
        }
        if ( v18 && (result = mem<u32>(v7 + 336), result >= 4) && (v19 = at<u32>(a2, 48), v19 > 0) && result <= v19 )
        {
          at<u32>(a2, 48) = P(result - 4);
        }
        else
        {
LABEL_99:
          if ( at<u16>(a1, 56) == 9 )
          {
            result = mem<u32>(v7 + 336);
            if ( result >= 4 )
            {
              v20 = at<u32>(a2, 48);
              if ( v20 > 0 && result <= v20 )
                at<u32>(a2, 48) = P(result - 4);
            }
          }
        }
      }
      return result;
    }
    v13 = at<s16>(a1, 56);
    if ( v13 != 39 )
    {
      if ( v13 < 39 )
      {
        if ( v13 != 36 )
        {
          if ( v13 == 13 )
          {
            result = mem<u32>(v7 + 336);
            if ( result >= 4 )
            {
              v14 = at<u32>(a2, 48);
              if ( v14 > 0 && result <= v14 )
                at<u32>(a2, 48) = P(result - 1);
            }
          }
          goto LABEL_55;
        }
        goto LABEL_47;
      }
      if ( v13 != 59 )
      {
        if ( v13 != 58 )
        {
LABEL_55:
          if ( at<u16>(a2, 12) != 2 )
          {
            result = pl_fm_equip_check(mem<s16>(v6 + 2), 77);
            if ( result )
            {
              result = (s32)&g_frameCount;
              if ( mem<u8>(gc<u8>(0x804A3294)) >= 3 )
              {
                result = G<s32>(0x805ABDF8) + 589824;
                if ( (mem<u16>(G<s32>(0x805ABDF8) + 614552) & 2) != 0 )
                {
                  v15 = 0;
                }
                else if ( mem<u32>(G<s32>(0x805ABDF8) + 336) )
                {
                  result = G<s32>(0x805ABDF8) + 43896;
                  if ( mem<u32>(G<s32>(0x805ABDF8) + 44232) )
                  {
                    result = G<s32>(0x805ABDF8) + 109432;
                    v15 = mem<u32>(G<s32>(0x805ABDF8) + 88128) != 0;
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
              if ( v15 )
              {
                v16 = at<s16>(a1, 50);
                if ( v16 >= 3 )
                {
                  result = G<s32>(0x805ABDF8) + 1966080 + 4 * v16;
                  if ( mem<s32>(result - 28320) >= 4 )
                  {
                    result = mem<u32>(v7 + 336);
                    if ( result <= (s32)(at<u32>(a2, 48)) )
                      at<u32>(a2, 48) = P(result - 1);
                  }
                }
              }
            }
          }
          return result;
        }
LABEL_47:
        result = at<u32>(a2, 48);
        if ( result > 0 && (s32)(mem<u32>(v7 + 336)) <= result )
        {
          result = v7 + 0x10000;
          if ( mem<s16>(v7 + 43856) < 200 )
          {
            Se_On(0, 439, 0);
            make_efc( 341, P(v7 + 156), 0, P(v7 + 42600), 0, (f32)(mem<f32>(v7 + 72) + mem<f32>(v7 + 84)), (f32)(mem<f32>(v7 + 76) + mem<f32>(v7 + 88)), (f32)(mem<f32>(v7 + 80) + mem<f32>(v7 + 92)), 1.0f);
            result = mem<s16>(v7 + 43856);
            mem<u16>(v7 + 43856) = P(result + 100);
          }
        }
        goto LABEL_55;
      }
    }
    result = at<u32>(a2, 48);
    if ( result > 0 && (s32)(mem<u32>(v7 + 336)) <= result )
    {
      result = v7 + 0x10000;
      if ( mem<s16>(v7 + 43858) < 200 )
      {
        Se_On(0, 438, 0);
        make_efc( 342, P(v7 + 156), 0, P(v7 + 42600), 0, (f32)(mem<f32>(v7 + 72) + mem<f32>(v7 + 84)), (f32)(mem<f32>(v7 + 76) + mem<f32>(v7 + 88)), (f32)(mem<f32>(v7 + 80) + mem<f32>(v7 + 92)), 1.0f);
        result = mem<s16>(v7 + 43858);
        mem<u16>(v7 + 43858) = P(result + 100);
      }
    }
    goto LABEL_55;
  }
  v8 = at<s16>(a1, 56);
  if ( v8 == 93 )
  {
    v9 = at<u16>(a1, 30) & 0xF0;
    if ( v9 == 64 )
    {
      v10 = mem<u32>(v7 + 424);
    }
    else
    {
      if ( (at<u16>(a1, 30) & 0xF0u) >= 0x40 )
        goto LABEL_33;
      if ( v9 == 32 )
      {
        v10 = mem<u32>(v7 + 420);
        if ( v10 != 7 )
        {
          v12 = mem<u32>(v7 + 548);
          if ( (v12 & 0x20) != 0 )
          {
            v10 += 2;
          }
          else if ( (v12 & 0x10) != 0 )
          {
            ++v10;
          }
          if ( v10 >= 7 )
            v10 = 6;
        }
        goto LABEL_34;
      }
      if ( (at<u16>(a1, 30) & 0xF0u) < 0x20 && v9 == 16 )
      {
        v10 = mem<u32>(v7 + 416);
        if ( v10 != 7 )
        {
          v11 = mem<u32>(v7 + 548);
          if ( (v11 & 8) != 0 )
          {
            v10 += 2;
          }
          else if ( (v11 & 4) != 0 )
          {
            ++v10;
          }
          if ( v10 >= 7 )
            v10 = 6;
        }
      }
      else
      {
LABEL_33:
        v10 = mem<u32>(v7 + 428);
      }
    }
LABEL_34:
    result = (u32)((u64)(1374389535LL * mem<u32>(v6 + 56) * mem<s16>(gc<u8>(0x8031B278) + 2 * (v10))) >> 32) >> 31;
    at<u32>(a2, 48) = P((s32)(mem<u32>(v6 + 56) * mem<s16>(gc<u8>(0x8031B278) + 2 * (v10))) / 100);
    return result;
  }
  if ( v8 == 7 )
  {
    result = mem<u32>(v7 + 336);
    if ( result <= (s32)(at<u32>(a2, 48)) )
      at<u32>(a2, 48) = P(result - 1);
  }
  return result;
}

// 800EA644 btl_sp007_calc__FP17_BTL_JUDGMENT_REQP16BTL_JUDGMENT_TBL
s32 btl_sp007_calc(u8* a1, u8* a2) {
    s32 v2 = 0;
    s32 v3 = 0;

  v2 = G<s32>(0x805ABDF8);
  v3 = 43896 * at<s16>(a1, 50);
  mem<u32>(a2) = 1;
  at<u32>(a2, 48) = P((s32)(mem<u32>(v2 + v3 + 344) * at<u32>(a1, 12)) / 100);
  return btl_damage(at<s16>(a1, 50), at<u32>(a2, 48), 0, 3);
}

// 800EA6BC pl_waza045_calc__FP17_BTL_JUDGMENT_REQP16BTL_JUDGMENT_TBL
s32 pl_waza045_calc(u8* a1, u8* a2) {
    s32 v3 = 0;
    s32 v4 = 0;
    s32 result = 0;
    u32* v6 = nullptr;
    s32 v7 = 0;
    s32 v8 = 0;
    char v9 = 0;
    s32 v10 = 0;

  v3 = at<s16>(a1, 48);
  v4 = 43896 * at<s16>(a1, 50);
  result = G<s32>(0x805ABDF8) + 589824;
  v6 = P((u32*)(G<s32>(0x805ABDF8) + v4));
  v7 = mem<s16>(G<s32>(0x805ABDF8) + v4 + 12);
  if ( v7 != mem<u32>(G<s32>(0x805ABDF8) + 614712) && mem<u32>(a2) && at<s32>(a2, 48) > 0 )
  {
    v8 = 0;
    v9 = mem<u8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 17);
    if ( v9 >= 0 )
      v8 = v7 == v9 + 3;
    if ( v8 )
    {
      v10 = 12;
    }
    else if ( mem<u32>(G<s32>(0x805ABDF8) + 43896 * v3 + 324) < mem<u32>(v6 + (81)) )
    {
      v10 = 25;
    }
    else
    {
      v10 = 50;
    }
    result = game_rand();
    if ( v10 > result % 101 )
    {
      at<u16>(a2, 46) = 2;
      mem<u32>(v6 + (70)) = P(mem<u32>(v6 + (71)));
      return b_speed_reel_cheange_req();
    }
  }
  return result;
}

// 800EA7D8 pl_waza147_calc__FP17_BTL_JUDGMENT_REQP16BTL_JUDGMENT_TBL
s32 pl_waza147_calc(u8* a1, u8* a2) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 result = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;

  v2 = G<s32>(0x805ABDF8) + 43896 * at<s16>(a1, 50);
  v3 = G<s32>(0x805ABDF8) + 43896 * at<s16>(a1, 48);
  if ( mem<s32>(v2 + 43032) <= 0 && mem<s32>(v2 + 43036) <= 0 )
    return b_mess_entry(mem<s16>(v3 + 12), 0, 29, 1);
  v5 = v2 + 8;
  v6 = 2;
  v7 = 2;
  while ( 1 )
  {
    result = v5 + 0x10000;
    if ( mem<s32>(v5 + 43024) > 0 )
      break;
    v5 += 4;
    ++v6;
    if ( !--v7 )
      return result;
  }
  v8 = 4 * v6;
  v9 = v2 + 0x10000 + 4 * v6;
  v10 = mem<u32>(v9 - 22496);
  v11 = v10 & 0xF0000;
  if ( (v10 & 0xF0000) == 0x20000 )
  {
    set_string_dic(1, 5, (u16)v10);
  }
  else if ( (v10 & 0xF0000u) >= 0x20000 )
  {
    if ( v11 == 0x40000 )
    {
      set_string_dic(1, 12, (u16)v10);
    }
    else if ( (v10 & 0xF0000u) < 0x40000 && v11 == 196608 )
    {
      set_string_dic(1, 11, (u16)v10);
    }
  }
  else if ( v11 == 0x10000 )
  {
    set_string_dic(1, 4, (u16)v10);
  }
  else if ( (v10 & 0xF0000u) < 0x10000 && !v11 )
  {
    set_string_dic(1, 3, (u16)v10);
  }
  b_mess_entry(mem<s16>(v3 + 12), 0, 27, 1);
  item_add(P(mem<u32>(v9 - 22496)));
  mem<u32>(v2 + 0x10000 + v8 - 22512) = -1;
  result = b_max_counter_check(++mem<s32>(gc<u8>(0x804A38D8)));
  mem<s32>(gc<u8>(0x804A38D8)) = P(result);
  if ( result >= 50 )
    { flag_on(1325); return 0; }
  return result;
}

// 800EA9A4 pl_swep029_calc__FP17_BTL_JUDGMENT_REQP16BTL_JUDGMENT_TBL
s32 pl_swep029_calc(u8* a1, u8* a2) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 result = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    u32 v8 = 0;
    s32 v9 = 0;

  v2 = G<s32>(0x805ABDF8) + 43896 * at<s16>(a1, 50);
  v3 = G<s32>(0x805ABDF8) + 43896 * at<s16>(a1, 48);
  if ( mem<s32>(v2 + 43032) <= 0 && mem<s32>(v2 + 43036) <= 0 )
    return b_mess_entry(mem<s16>(v3 + 12), 0, 29, 1);
  v5 = v2 + 8;
  v6 = 2;
  while ( mem<s32>(v5 + 43024) <= 0 || game_rand() % 101 > (s32)(mem<u32>(v5 + 43024)) )
  {
    ++v6;
    v5 += 4;
    if ( v6 >= 4 )
      return b_mess_entry(mem<s16>(v3 + 12), 0, 28, 1);
  }
  v7 = v2 + 0x10000 + 4 * v6;
  v8 = mem<u32>(v7 - 22496) & 0xF0000;
  v9 = (u16)mem<u32>(v7 - 22496);
  if ( v8 == 0x20000 )
  {
    set_string_dic(1, 5, v9);
  }
  else if ( v8 >= 0x20000 )
  {
    if ( v8 == 0x40000 )
    {
      set_string_dic(1, 12, v9);
    }
    else if ( (mem<u32>(v7 - 22496) & 0xF0000u) < 0x40000 && v8 == 196608 )
    {
      set_string_dic(1, 11, v9);
    }
  }
  else if ( v8 == 0x10000 )
  {
    set_string_dic(1, 4, v9);
  }
  else if ( (mem<u32>(v7 - 22496) & 0xF0000u) < 0x10000 && !v8 )
  {
    set_string_dic(1, 3, v9);
  }
  b_mess_entry(mem<s16>(v3 + 12), 0, 27, 1);
  item_add(P(mem<u32>(v7 - 22496)));
  mem<u32>(v2 + 0x10000 + 4 * v6 - 22512) = -1;
  result = b_max_counter_check(++mem<s32>(gc<u8>(0x804A38D8)));
  mem<s32>(gc<u8>(0x804A38D8)) = P(result);
  if ( result >= 50 )
    { flag_on(1325); return 0; }
  return result;
}

// 800EAB9C btl_pre_calc__FP17_BTL_JUDGMENT_REQP16BTL_JUDGMENT_TBL
s32 btl_pre_calc(u8* a1, u8* a2) {
    u8* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    f64 v10 = 0;
    u8* v11 = nullptr;
    s32 v12 = 0;

  v2 = P(a1);
  v3 = at<s16>(a1, 54);
  if ( v3 == 3 )
  {
    if ( at<u16>(a1, 56) == 214 )
    {
      v12 = at<s16>(a1, 58);
      if ( v12 == 2 )
      {
        at<u16>(a2, 4) &= 0xF0u;
        at<u16>(a2, 4) |= 2u;
        at<u16>(a1, 30) = P(at<u16>(a2, 4));
      }
      else if ( v12 >= 2 )
      {
        if ( v12 < 4 )
        {
          at<u16>(a2, 4) &= 0xF0u;
          at<u16>(a2, 4) |= 4u;
          at<u16>(a1, 30) = P(at<u16>(a2, 4));
        }
      }
      else if ( v12 >= 1 )
      {
        at<u16>(a2, 4) &= 0xF0u;
        at<u16>(a2, 4) |= 1u;
        at<u16>(a1, 30) = P(at<u16>(a2, 4));
      }
    }
  }
  else if ( v3 < 3 && !at<u16>(a1, 54) )
  {
    v4 = at<s16>(a1, 56);
    if ( v4 == 114 )
    {
      if ( at<u16>(a1, 58) == 1 )
        at<u32>(a1, 16) = 100;
      else
        at<u32>(a1, 16) = 10;
    }
    else if ( v4 >= 114 )
    {
      if ( v4 == 149 )
      {
        at<u16>(a1, 58) = 1;
      }
      else if ( v4 == 138 )
      {
        v5 = at<s16>(a1, 58);
        if ( v5 == 2 )
        {
          at<u16>(a2, 4) &= 0xF0u;
          at<u16>(a2, 4) |= 2u;
          at<u16>(a1, 30) = P(at<u16>(a2, 4));
        }
        else if ( v5 >= 2 )
        {
          if ( v5 < 4 )
          {
            at<u16>(a2, 4) &= 0xF0u;
            at<u16>(a2, 4) |= 4u;
            at<u16>(a1, 30) = P(at<u16>(a2, 4));
          }
        }
        else if ( v5 >= 1 )
        {
          at<u16>(a2, 4) &= 0xF0u;
          at<u16>(a2, 4) |= 1u;
          at<u16>(a1, 30) = P(at<u16>(a2, 4));
        }
      }
    }
    else if ( v4 == 67 )
    {
      v7 = G<s32>(0x805ABDF8);
      v8 = at<s16>(a1, 50);
      at<u16>(a1, 32) &= ~0x8000u;
      a1 = P((u8*)(43896 * v8));
      at<u16>(v2, 32) &= ~0x4000u;
      at<u16>(v2, 32) &= ~0x2000u;
      at<u16>(v2, 32) &= ~0x1000u;
      v9 = at<s16>(v2, 58);
      if ( v9 == 3 )
      {
        at<u16>(v2, 32) |= 0x2000u;
      }
      else if ( v9 >= 3 )
      {
        if ( v9 == 5 )
        {
          at<u16>(v2, 36) &= ~4u;
        }
        else if ( v9 < 5 )
        {
          at<u16>(v2, 32) |= 0x1000u;
        }
      }
      else if ( v9 == 1 )
      {
        v10 = 1.0f;
        at<u16>(v2, 32) |= 0x8000u;
        make_efc( 53, P(v7 + 43896 * v8 + 156), 0, P(v7 + 43896 * v8 + 42600), 0, mem<f32>(v7 + 43896 * v8 + 72), mem<f32>(v7 + 43896 * v8 + 76), mem<f32>(v7 + 43896 * v8 + 80), v10);
        Se_On(0, 275, 0);
      }
      else if ( v9 >= 1 )
      {
        at<u16>(v2, 32) |= 0x4000u;
      }
      at<u16>(v2, 58) = 1;
    }
    else if ( v4 >= 67 )
    {
      if ( v4 < 82 && v4 >= 75 )
      {
        a1 = P((u8*)(43896 * at<s16>(a1, 50)));
        v11 = P(&a1[G<s32>(0x805ABDF8)]);
        switch ( at<u16>(v2, 56) )
        {
          case 'K':
            a1 = P(v11 + 0x10000);
            if ( at<u32>(v11, 43016) == 2 )
              at<u16>(v2, 74) = 75;
            break;
          case 'L':
            a1 = P(v11 + 0x10000);
            if ( at<u32>(v11, 43016) == 4 )
              at<u16>(v2, 74) = 75;
            break;
          case 'M':
            a1 = P(v11 + 0x10000);
            if ( !at<u32>(v11, 43016) )
              at<u16>(v2, 74) = 75;
            break;
          case 'N':
            a1 = P(v11 + 0x10000);
            if ( at<u32>(v11, 43016) == 5 )
              at<u16>(v2, 74) = 75;
            break;
          case 'O':
            a1 = P(v11 + 0x10000);
            if ( at<u32>(v11, 43016) == 3 )
              at<u16>(v2, 74) = 75;
            break;
          case 'P':
            a1 = P(v11 + 0x10000);
            if ( at<u32>(v11, 43016) == 1 )
              at<u16>(v2, 74) = 75;
            break;
          case 'Q':
            a1 = P(v11 + 0x10000);
            if ( at<u32>(v11, 43016) == 7 )
              at<u16>(v2, 74) = 75;
            break;
          default:
            return (s32)a1;
        }
      }
    }
    else if ( v4 == 62 )
    {
      v6 = at<s16>(a1, 58);
      if ( v6 == 2 )
      {
        at<u16>(a1, 74) = 25;
      }
      else if ( v6 == 1 )
      {
        a1 = P((u8*)at<s16>(a1, 40));
        at<u16>(v2, 40) = P((u16)a1 + 25);
      }
    }
  }
  return (s32)a1;
}

// 800EAFF0 pl_waza148_calc__FP17_BTL_JUDGMENT_REQP16BTL_JUDGMENT_TBL
s32 pl_waza148_calc(u8* a1, u8* a2) {
    f32* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    u32* v5 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;

  v2 = P((f32*)(G<s32>(0x805ABDF8) + 43896 * at<s16>(a1, 48)));
  v3 = G<s32>(0x805ABDF8) + 43896 * at<s16>(a1, 50);
  if ( at<s16>(a1, 58) == at<s16>(a1, 60) )
  {
    v4 = mem<u32>(v3 + 21872);
    v5 = P((u32*)(G<s32>(0x805ABDF8) + 43896 * at<s16>(a1, 50)));
    v6 = 0;
    v7 = v4 + 1;
    if ( v4 >= 0 )
    {
      do
      {
        if ( mem<u32>(v5 + (5482)) == at<u32>(a1, 64) && mem<u32>(v5 + (5469)) )
          v6 += mem<u32>(v5 + (5481));
        v5 += 16;
        --v7;
      }
      while ( v7 );
    }
    if ( v6 > 0 )
    {
      mem<f32>(v3 + 42740) = mem<f32>(v3 + 72) + mem<f32>(v3 + 84);
      mem<f32>(v3 + 42744) = mem<f32>(v3 + 76) + mem<f32>(v3 + 88);
      mem<f32>(v3 + 42748) = mem<f32>(v3 + 80) + mem<f32>(v3 + 92);
      mem<f32>(v3 + 42752) = mem<f32>(v2 + (18)) + mem<f32>(v2 + (21));
      mem<f32>(v3 + 42756) = mem<f32>(v2 + (19)) + mem<f32>(v2 + (22));
      mem<f32>(v3 + 42760) = mem<f32>(v2 + (20)) + mem<f32>(v2 + (23));
      mem<s32>(gc<u8>(0x80343410)) = P(v6);
      b_add_judgment_list( at<s16>(a1, 48), at<s16>(a1, 48), 9, 5, P((u8*)(G<s32>(0x805ABDF8) + 1940976)), 100);
      return make_efc( mem<s16>(gc<u8>(0x805AB868)), P(v3 + 156), 0, P(v3 + 42600), 0, 0.0f, 0.0f, 0.0f, 1.0f);
    }
  }
  return (s32)a1;
}

// 800EB158 pl_waza144_calc__FP17_BTL_JUDGMENT_REQP16BTL_JUDGMENT_TBL
s32 pl_waza144_calc(u8* a1, u8* a2) {
    alignas(8) u8 frame_[32] = {};  // original stack layout
    u32 (&v14)[4] = *reinterpret_cast<u32 (*)[4]>(frame_ + 8);
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32* v8 = nullptr;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;

  v3 = G<s32>(0x805ABDF8) + 43896 * at<s16>(a1, 50);
  v4 = mem<u32>(v3 + 464);
  v5 = mem<s16>(v3 + 518);
  v6 = mem<s16>(v3 + 520);
  v7 = mem<s16>(v3 + 522);
  v14[0] = mem<s16>(v3 + 516);
  v14[1] = v5;
  v14[2] = v6;
  v14[3] = v7;
  if ( v4 == 10 )
    goto LABEL_24;
  v8 = P(v14);
  v9 = 0;
  v10 = 2;
  while ( 1 )
  {
    v11 = mem<s32>(v8);
    if ( mem<s32>(v8) == 62 )
    {
LABEL_10:
      v4 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v11 + 6));
      if ( v4 > 9 )
        v4 = 9;
      goto LABEL_13;
    }
    if ( mem<s32>(v8) >= 62 )
    {
      if ( v11 < 64 )
      {
LABEL_12:
        v4 = 10;
        goto LABEL_24;
      }
    }
    else
    {
      if ( v11 == 60 )
        goto LABEL_10;
      if ( v11 >= 60 )
        goto LABEL_12;
    }
LABEL_13:
    v12 = mem<s32>(v8 + (1));
    if ( v12 == 62 )
      goto LABEL_20;
    if ( v12 >= 62 )
      break;
    if ( v12 == 60 )
    {
LABEL_20:
      v4 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v12 + 6));
      if ( v4 > 9 )
        v4 = 9;
      goto LABEL_23;
    }
    if ( v12 >= 60 )
      goto LABEL_22;
LABEL_23:
    v8 += 2;
    ++v9;
    if ( !--v10 )
      goto LABEL_24;
  }
  if ( v12 >= 64 )
    goto LABEL_23;
LABEL_22:
  v4 = 10;
LABEL_24:
  if ( v4 == 10 )
    return b_damage_mess_entry(at<s16>(a1, 50), 2, 0, 0);
  mem<u32>(v3 + 336) = 0;
  at<u16>(a2, 16) |= 4u;
  at<u16>(a2, 8) = 1;
  b_damage_mess_entry(at<s16>(a1, 50), 0, 0, 0);
  make_efc( 59, P(v3 + 156), 0, P(v3 + 42600), 0, (f32)(mem<f32>(v3 + 72) + mem<f32>(v3 + 84)), (f32)(mem<f32>(v3 + 76) + mem<f32>(v3 + 88)), (f32)(mem<f32>(v3 + 80) + mem<f32>(v3 + 92)), 1.0f);
  mem<u16>(G<s32>(0x805ABDF8) + 1900544 + 2 * at<s16>(a1, 50) + 21070) = 0;
  { vibration_entry(23); return 0; }
}

// 800EB354 sub_800EB354
s32 sub_800EB354(s32 a1) {
    s32 v1 = 0;
    s32 v2 = 0;
    s32 v3 = 0;
    s32 result = 0;

  v1 = mem<s16>(a1 + 50);
  v2 = mem<u32>(a1 + 12);
  v3 = G<s32>(0x805ABDF8) + 43896 * v1 + 0x10000;
  result = mem<u32>(G<s32>(0x805ABDF8) + 43896 * v1 + 42824);
  mem<u32>(v3 - 22712) = P(result + v2);
  if ( mem<s32>(v3 - 22712) > 100 )
    mem<u32>(v3 - 22712) = 100;
  return result;
}

// 800EB398 btl_sp002_calc__FP17_BTL_JUDGMENT_REQP16BTL_JUDGMENT_TBL
s32 btl_sp002_calc(u8* a1, u8* a2) {
  return btl_damage(at<s16>(a1, 50), -at<u32>(a1, 12), 0, 3);
}

// 800EB3CC btl_sp001_calc__FP17_BTL_JUDGMENT_REQP16BTL_JUDGMENT_TBL
s32 btl_sp001_calc(u8* a1, u8* a2) {
    s32 v2 = 0;
    s32 v3 = 0;

  v2 = G<s32>(0x805ABDF8);
  v3 = 43896 * at<s16>(a1, 50);
  mem<u32>(a2) = 1;
  at<u32>(a2, 48) = P((s32)(mem<u32>(v2 + v3 + 344) * at<u32>(a1, 12)) / 100);
  return btl_damage(at<s16>(a1, 50), at<u32>(a2, 48), 0, 3);
}

// 800EB444 pl_item031_calc__FP17_BTL_JUDGMENT_REQP16BTL_JUDGMENT_TBL
s32 pl_item031_calc(u8* a1, u8* a2) {
    s32 v2 = 0;

  v2 = G<s32>(0x805ABDF8) + 43896 * at<s16>(a1, 50);
  mem<u32>(v2 + 588) = P((s16)loword(mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * mem<s16>(v2 + 2) + 838))));
  set_string_dic(12, 0, mem<s16>(v2 + 2));
  return b_mess_entry(mem<s16>(v2 + 12), 0, 79, 1);
}

// 800EB4C0 pl_item014_calc__FP17_BTL_JUDGMENT_REQP16BTL_JUDGMENT_TBL
s32 pl_item014_calc(u8* a1, u8* a2) {
    s32 v3 = 0;
    s32 v4 = 0;

  v3 = at<s16>(a1, 50);
  v4 = G<s32>(0x805ABDF8) + 43896 * v3;
  if ( mem<u32>(v4 + 584) )
    return b_damage_mess_entry(v3, 14, 0, 0);
  if ( (mem<u32>(v4 + 536) & 1) != 0 )
  {
    b_mess_entry(at<s16>(a1, 48), 0, 74, 1);
    return b_damage_mess_entry(at<s16>(a1, 50), 14, 0, 0);
  }
  else
  {
    set_string_dic(12, 0, mem<s16>(v4 + 2));
    b_mess_entry(at<s16>(a1, 50), 0, 75, 1);
    b_damage_mess_entry(at<s16>(a1, 50), 19, 0, 0);
    b_damage_mess_entry(at<s16>(a1, 50), 20, 0, 0);
    b_damage_mess_entry(at<s16>(a1, 50), 21, 0, 0);
    b_damage_mess_entry(at<s16>(a1, 50), 22, 0, 0);
    mem<u32>(v4 + 536) |= 1u;
    mem<u32>(v4 + 540) = 4;
    return b_speed_reel_cheange_req();
  }
}

// 800EB5EC b_get_hangeki__FP11BTL_FIGHTERi
s32 b_get_hangeki(u8* a1, s32 a2) {
    s32 v2 = 0;
    s32 v3 = 0;
    u8* v4 = nullptr;
    s32 v5 = 0;
    u8* v6 = nullptr;

  if ( a2 == 64 )
    return 0;
  if ( a2 >= 64 )
  {
    if ( a2 != 128 )
      return v2;
    return 0;
  }
  if ( a2 == 32 )
  {
    if ( at<u16>(a1, 42804) )
      return 100;
    v5 = 0;
    if ( (at<u32>(a1, 568) & 2) != 0 )
      v5 = 75;
    if ( (s32)(at<u32>(a1, 496)) > v5 )
      v5 = at<u32>(a1, 496);
    if ( at<u16>(a1, 516) == 34 )
      v5 += mem<s32>(gc<u8>(0x80325044));
    if ( at<u16>(a1, 518) == 34 )
      v5 += mem<s32>(gc<u8>(0x80325044));
    v6 = P(a1 + 4);
    if ( at<u16>(v6, 516) == 34 )
      v5 += mem<s32>(gc<u8>(0x80325044));
    if ( at<u16>(v6, 518) == 34 )
      v5 += mem<s32>(gc<u8>(0x80325044));
    if ( v5 > 100 )
      return 100;
    return v5;
  }
  else if ( a2 == 16 )
  {
    if ( at<u16>(a1, 42804) )
      return 100;
    v3 = 0;
    if ( (at<u32>(a1, 568) & 1) != 0 )
      v3 = 75;
    if ( (s32)(at<u32>(a1, 492)) > v3 )
      v3 = at<u32>(a1, 492);
    if ( at<u16>(a1, 516) == 34 )
      v3 += mem<s32>(gc<u8>(0x80325044));
    if ( at<u16>(a1, 518) == 34 )
      v3 += mem<s32>(gc<u8>(0x80325044));
    v4 = P(a1 + 4);
    if ( at<u16>(v4, 516) == 34 )
      v3 += mem<s32>(gc<u8>(0x80325044));
    if ( at<u16>(v4, 518) == 34 )
      v3 += mem<s32>(gc<u8>(0x80325044));
    if ( v3 > 100 )
      return 100;
    return v3;
  }
  return v2;
}

// 800EB768 b_le_drain_custom__FP17_BTL_JUDGMENT_REQP16BTL_JUDGMENT_TBL
s32 b_le_drain_custom(u8* a1, u8* a2) {
    f32* v2 = nullptr;
    f32* v3 = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;

  v2 = P((f32*)(G<s32>(0x805ABDF8) + 43896 * at<s16>(a1, 48)));
  v3 = P((f32*)(G<s32>(0x805ABDF8) + 43896 * at<s16>(a1, 50)));
  if ( at<u16>(a1, 54) == 3 )
  {
    v4 = at<s16>(a1, 56);
    if ( v4 == 183 )
    {
      if ( at<u16>(a2, 18) )
      {
        v5 = at<u32>(a2, 48);
        if ( v5 )
          goto LABEL_16;
      }
    }
    else
    {
      if ( v4 >= 183 )
      {
        if ( v4 != 210 )
          return (s32)a1;
      }
      else
      {
        if ( v4 == 105 )
        {
          if ( at<u16>(a2, 18) )
            return btl_damage(at<s16>(a1, 48), -at<u32>(a2, 48), 0, 3);
          else
            return b_damage_mess_entry(at<s16>(a1, 48), 14, 0, 0);
        }
        if ( v4 != 40 )
          return (s32)a1;
      }
      if ( at<u16>(a2, 18) )
      {
        v5 = at<u32>(a2, 48);
        if ( v5 )
        {
LABEL_16:
          mem<f32>(v3 + (10685)) = mem<f32>(v3 + (18)) + mem<f32>(v3 + (21));
          mem<f32>(v3 + (10686)) = mem<f32>(v3 + (19)) + mem<f32>(v3 + (22));
          mem<f32>(v3 + (10687)) = mem<f32>(v3 + (20)) + mem<f32>(v3 + (23));
          mem<f32>(v3 + (10688)) = mem<f32>(v2 + (18)) + mem<f32>(v2 + (21));
          mem<f32>(v3 + (10689)) = mem<f32>(v2 + (19)) + mem<f32>(v2 + (22));
          mem<f32>(v3 + (10690)) = mem<f32>(v2 + (20)) + mem<f32>(v2 + (23));
          mem<s32>(gc<u8>(0x80343314)) = P(v5);
          b_add_judgment_list( at<s16>(a1, 48), at<s16>(a1, 48), 2, 5, P((u8*)(G<s32>(0x805ABDF8) + 1940976)), 100);
          return make_efc( mem<s16>(gc<u8>(0x805AB868)), P(v3 + 39), 0, P(v3 + 10650), 0, 0.0f, 0.0f, 0.0f, 1.0f);
        }
      }
    }
  }
  return (s32)a1;
}

// 800EBA00 b_check_chg_b__FP11BTL_FIGHTERiiii
s32 b_check_chg_b(u8* a1, s32 a2, s32 a3, s32 a4, s32 a5) {
  if ( a2 == -1 )
    return 0;
  if ( a2 < 40 )
    return 0;
  if ( a4 != -1 && a4 < 40 )
    return 0;
  if ( !b_chg_b_hantei(P(a1), a2, a3) )
    return 0;
  a1[a2 / 8 + 43756] |= 1 << (rol32((a2 << 29) - ((u32)a2 >> 31), 3) + (a2 < 0));
  if ( a4 == -1 )
    return 1;
  if ( !b_chg_b_hantei(P(a1), a4, a5) )
    return 0;
  a1[a4 / 8 + 43756] |= 1 << (rol32((a4 << 29) - ((u32)a4 >> 31), 3) + (a4 < 0));
  return 1;
}

// 800EBB44 b_chg_b_hantei__FP11BTL_FIGHTERii
s32 b_chg_b_hantei(u8* a1, s32 a2, s32 a3) {
    s32 v5 = 0;
    s32 v6 = 0;
    s32 i = 0;
    s32 v8 = 0;
    s32 j = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 k = 0;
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
    s32 m = 0;
    s32 v38 = 0;
    s32 v39 = 0;
    s32 v40 = 0;
    s32 v41 = 0;
    s32 v42 = 0;
    s32 v43 = 0;
    s32 v44 = 0;
    s32 v45 = 0;
    s32 v46 = 0;
    s32 n = 0;

  v5 = 0;
  switch ( a2 )
  {
    case '(': if ( a3 ) v5 = at<u32>(a1, 344) / a3 >= at<u32>(a1, 336); break; case ')':
      if ( a3 )
        v5 = at<u32>(a1, 344) / a3 <= at<u32>(a1, 336);
      break;
    case '*':
      if ( a3 )
        v5 = (s32)(at<u32>(a1, 336)) <= a3;
      break;
    case '+':
      if ( a3 )
        v5 = (s32)(at<u32>(a1, 336)) >= a3;
      break;
    case ',':
      if ( a3 )
      {
        v6 = 3;
        for ( i = 131688; !b_life_check(v6) || mem<u32>(G<s32>(0x805ABDF8) + i + 344) / a3 < mem<u32>(G<s32>(0x805ABDF8) + i + 336); i += 43896 )
        {
          if ( ++v6 >= 7 )
            return v5;
        }
        v5 = 1;
      }
      break;
    case '-':
      v8 = 0;
      for ( j = 0; !b_life_check(v8) || (s32)(mem<u32>(G<s32>(0x805ABDF8) + j + 42824)) < a3; j += 43896 )
      {
        if ( ++v8 >= 3 )
          return v5;
      }
      v5 = 1;
      break;
    case '.':
      v10 = 0;
      v11 = 0;
      do
      {
        if ( b_life_check(v10) && (s32)(mem<u32>(G<s32>(0x805ABDF8) + v11 + 42824)) > a3 )
          break;
        ++v10;
        v11 += 43896;
      }
      while ( v10 < 3 );
      if ( v10 == 3 )
        v5 = 1;
      break;
    case '/':
      v12 = 0;
      v13 = 0;
      do
      {
        if ( b_life_check(v12) && (s32)(mem<u32>(G<s32>(0x805ABDF8) + v13 + 42824)) < a3 )
          break;
        ++v12;
        v13 += 43896;
      }
      while ( v12 < 3 );
      if ( v12 == 3 )
        v5 = 1;
      break;
    case '0':
      v14 = 0;
      for ( k = 0; !b_life_check(v14) || mem<u32>(G<s32>(0x805ABDF8) + k + 42824) != 100; k += 43896 )
      {
        if ( ++v14 >= 3 )
          return v5;
      }
      v5 = 1;
      break;
    case '1':
      v5 = mem<u32>(G<s32>(0x805ABDF8) + 614700) > 0;
      break;
    case '2':
      v5 = mem<u32>(G<s32>(0x805ABDF8) + 614700) == 0;
      break;
    case '3':
      v5 = mem<u32>(G<s32>(0x805ABDF8) + 614696) == 1;
      break;
    case '4':
      v5 = (s32)(mem<u32>(G<s32>(0x805ABDF8) + 614696)) <= a3;
      break;
    case '5':
      v16 = 3;
      v17 = 131688;
      do
      {
        if ( b_life_check(v16) && (mem<u32>(G<s32>(0x805ABDF8) + v17 + 568) & 0x10) != 0 )
          break;
        ++v16;
        v17 += 43896;
      }
      while ( v16 < 7 );
      if ( v16 == 7 )
        v5 = 1;
      break;
    case '6':
      v18 = 3;
      v19 = 131688;
      do
      {
        if ( b_life_check(v18) && (mem<u32>(G<s32>(0x805ABDF8) + v19 + 568) & 0x20) != 0 )
          break;
        ++v18;
        v19 += 43896;
      }
      while ( v18 < 7 );
      if ( v18 == 7 )
        v5 = 1;
      break;
    case '7':
      v20 = 3;
      v21 = 131688;
      do
      {
        if ( b_life_check(v20) && (mem<u32>(G<s32>(0x805ABDF8) + v21 + 568) & 0x20) != 0 )
          break;
        ++v20;
        v21 += 43896;
      }
      while ( v20 < 7 );
      if ( v20 != 7 )
        v5 = 1;
      break;
    case '8':
      v22 = 999999999;
      v23 = 3;
      v24 = 131688;
      do
      {
        if ( b_life_check(v23) && (s32)(mem<u32>(G<s32>(0x805ABDF8) + v24 + 368)) < v22 )
          v22 = mem<u32>(G<s32>(0x805ABDF8) + v24 + 368);
        ++v23;
        v24 += 43896;
      }
      while ( v23 < 7 );
      if ( at<u32>(a1, 368) == v22 )
        v5 = 1;
      break;
    case '9':
      v25 = 3;
      v26 = 131688;
      do
      {
        if ( b_life_check(v25) && (mem<u32>(G<s32>(0x805ABDF8) + v26 + 552) & 0x1F) != 0 )
          break;
        ++v25;
        v26 += 43896;
      }
      while ( v25 < 7 );
      if ( v25 != 7 )
        v5 = 1;
      break;
    case ':':
      v27 = 0;
      v28 = 0;
      do
      {
        if ( b_life_check(v27) && mem<u32>(G<s32>(0x805ABDF8) + v28 + 584) )
          break;
        ++v27;
        v28 += 43896;
      }
      while ( v27 < 3 );
      if ( v27 != 3 )
        v5 = 1;
      break;
    case ';':
      v29 = 0;
      v30 = 0;
      do
      {
        if ( b_life_check(v29) && mem<u32>(G<s32>(0x805ABDF8) + v30 + 584) )
          break;
        ++v29;
        v30 += 43896;
      }
      while ( v29 < 3 );
      if ( v29 == 3 )
        v5 = 1;
      break;
    case '<':
      v5 = mem<s16>(&a1[2 * a3 + 43726]);
      break;
    case '=':
      v31 = 0;
      v32 = 25;
      while ( 1 )
      {
        if ( v31 != a2 && (a1[(u32)((u64)v31 >> 3) + 43756 + (v31 < 0 && (v31 & 7) != 0)] & (u8)(1 << (rol32((v31 << 29) - ((u32)v31 >> 31), 3) + (v31 < 0)))) != 0 )
        {
          return 1;
        }
        v33 = v31 + 1;
        if ( v33 != a2 && (a1[(u32)((u64)v33 >> 3) + 43756 + (v33 < 0 && (v33 & 7) != 0)] & (u8)(1 << (rol32((v33 << 29) - ((u32)v33 >> 31), 3) + (v33 < 0)))) != 0 )
        {
          return 1;
        }
        v34 = v33 + 1;
        if ( v34 != a2 && (a1[(u32)((u64)v34 >> 3) + 43756 + (v34 < 0 && (v34 & 7) != 0)] & (u8)(1 << (rol32((v34 << 29) - ((u32)v34 >> 31), 3) + (v34 < 0)))) != 0 )
        {
          return 1;
        }
        v35 = v34 + 1;
        if ( v35 != a2 && (a1[(u32)((u64)v35 >> 3) + 43756 + (v35 < 0 && (v35 & 7) != 0)] & (u8)(1 << (rol32((v35 << 29) - ((u32)v35 >> 31), 3) + (v35 < 0)))) != 0 )
        {
          break;
        }
        v31 = v35 + 1;
        if ( !--v32 )
          return v5;
      }
      v5 = 1;
      break;
    case '>':
      v5 = (u8)(a1[a3 / 8 + 43756] & (1 << (rol32((a3 << 29) - ((u32)a3 >> 31), 3) + (a3 < 0)))) != 0;
      break;
    case '?':
      v5 = mem<u32>(&a1[4 * a3 + 43024]) != 0;
      break;
    case '@':
      v36 = 0;
      for ( m = 0; !b_life_check(v36) || a3 != mem<s16>(G<s32>(0x805ABDF8) + m + 2); m += 43896 )
      {
        if ( ++v36 >= 3 )
          return v5;
      }
      v5 = 1;
      break;
    case 'A':
      v38 = 0;
      v39 = 0;
      do
      {
        if ( b_life_check(v38) )
          ++v39;
        ++v38;
      }
      while ( v38 < 3 );
      if ( v39 == a3 )
        v5 = 1;
      break;
    case 'B':
      v40 = 0;
      v41 = 0;
      do
      {
        if ( b_life_check(v40) )
          ++v41;
        ++v40;
      }
      while ( v40 < 3 );
      if ( v41 >= a3 )
        v5 = 1;
      break;
    case 'C':
      v5 = mem<s32>(gc<u8>(0x804A2CA8) + 4 * (0)) + a3 <= (s32)(at<u32>(a1, 324));
      break;
    case 'D':
      v5 = mem<s32>(gc<u8>(0x804A2CA8) + 4 * (0)) >= (s32)(at<u32>(a1, 324) + a3);
      break;
    case 'E':
      v5 = at<s16>(a1, 43778) >= a3;
      break;
    case 'F':
      v5 = at<s16>(a1, 43780) >= a3;
      break;
    case 'G':
      v5 = (at<u16>(a1, 43780) & 1) == 0;
      break;
    case 'H':
      v5 = (at<u16>(a1, 43780) & 1) == 1;
      break;
    case 'I':
      if ( a3 )
        v5 = at<s16>(a1, 43780) % a3 == 0;
      break;
    case 'J':
      if ( a3 )
        v5 = at<s16>(a1, 43780) % a3 != 0;
      break;
    case 'K':
      v42 = 3;
      v43 = 131688;
      do
      {
        if ( b_life_check(v42) && (mem<u32>(G<s32>(0x805ABDF8) + v43 + 568) & 0x10) != 0 )
          break;
        ++v42;
        v43 += 43896;
      }
      while ( v42 < 7 );
      if ( v42 != 7 )
        v5 = 1;
      break;
    case 'L':
      v5 = (at<u32>(a1, 572) & 8) != 0;
      break;
    case 'M':
      v5 = (at<u32>(a1, 572) & 0x10) != 0;
      break;
    case 'N':
      v5 = (at<u32>(a1, 572) & 0x20) != 0;
      break;
    case 'O':
      v5 = (at<u32>(a1, 572) & 0x40) != 0;
      break;
    case 'P':
      v5 = at<s16>(a1, 43772) >= a3;
      break;
    case 'Q':
      v5 = at<s16>(a1, 43776) >= a3;
      break;
    case 'R':
      v5 = at<s16>(a1, 43774) >= a3;
      break;
    case 'S':
      v44 = at<u32>(a1, 572);
      if ( (v44 & 8) != 0 )
        v5 = (v44 & 0x10) != 0;
      break;
    case 'T':
      v45 = at<u32>(a1, 572);
      if ( (v45 & 0x20) != 0 )
        v5 = (v45 & 0x40) != 0;
      break;
    case 'U':
      if ( a3 )
      {
        v46 = 0;
        for ( n = 0; !b_life_check(v46) || mem<u32>(G<s32>(0x805ABDF8) + n + 344) / a3 < mem<u32>(G<s32>(0x805ABDF8) + n + 336); n += 43896 )
        {
          if ( ++v46 >= 3 )
            return v5;
        }
        v5 = 1;
      }
      break;
    default:
      v5 = 0;
      break;
  }
  return v5;
}

// 800EC584 b_check_chg_a__FP11BTL_FIGHTERiiii
s32 b_check_chg_a(u8* a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    u8* v11 = nullptr;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    u8* v15 = nullptr;
    s32 i = 0;

  if ( a2 >= 40 || a4 >= 40 )
    return 0;
  if ( a2 == -1 )
    return 0;
  v11 = P(a1);
  v12 = 0;
  v13 = 1 << (rol32((a2 << 29) - ((u32)a2 >> 31), 3) + (a2 < 0));
  v14 = a2 / 8 + 43756;
  while ( v12 < (s32)(at<u32>(a1, 21872)) )
  {
    if ( b_chg_a_hantei(P(a1), P(v11 + 21876), a2, a3) )
    {
      a1[v14] |= v13;
      if ( a4 == -1 )
        return 1;
      v15 = P(a1);
      for ( i = 0; i < (s32)(at<u32>(a1, 21872)); ++i )
      {
        if ( b_chg_a_hantei(P(a1), P(v15 + 21876), a4, a5) )
        {
          a1[a4 / 8 + 43756] |= 1 << (rol32((a4 << 29) - ((u32)a4 >> 31), 3) + (a4 < 0));
          return 1;
        }
        v15 += 64;
      }
    }
    v11 += 64;
    ++v12;
  }
  return 0;
}

// 800EC6F0 b_chg_a_hantei__FP11BTL_FIGHTERP16BTL_JUDGMENT_TBLii
s32 b_chg_a_hantei(u8* a1, u8* a2, s32 a3, s32 a4) {
    s32 v4 = 0;
    s32 v5 = 0;

  v4 = 0;
  switch ( a3 )
  {
    case 0:
      v4 = 0;
      break;
    case 1:
      if ( (at<u16>(a2, 4) & 7) == 1 )
        v4 = mem<u32>(a2) != 0;
      break;
    case 2:
      if ( (at<u16>(a2, 4) & 7) == 2 )
        v4 = mem<u32>(a2) != 0;
      break;
    case 3:
      if ( (at<u16>(a2, 4) & 7) == 4 )
        v4 = mem<u32>(a2) != 0;
      break;
    case 4:
      v4 = at<s16>(a2, 6);
      break;
    case 5:
      v4 = at<s16>(a2, 10) & mem<u32>(a2);
      break;
    case 6:
      if ( at<u16>(a2, 12) == 2 )
        v4 = mem<u32>(a2) != 0;
      break;
    case 7:
      v4 = at<u32>(a2, 48) > 0;
      break;
    case 8:
      v4 = at<s16>(a2, 14) & mem<u32>(a2);
      break;
    case 9:
      if ( (at<u16>(a2, 4) & 0xF0) == 0x10 && mem<u32>(a2) )
        v4 = at<u32>(a2, 48) > 0;
      break;
    case 10:
      if ( (at<u16>(a2, 4) & 0xF0) == 0x20 && mem<u32>(a2) )
        v4 = at<u32>(a2, 48) > 0;
      break;
    case 11:
      if ( (at<u16>(a2, 4) & 0xF0) == 0x40 && mem<u32>(a2) )
        v4 = at<u32>(a2, 48) > 0;
      break;
    case 12:
      if ( (at<u16>(a2, 4) & 0xF0) == 0x80 && mem<u32>(a2) )
        v4 = at<u32>(a2, 48) > 0;
      break;
    case 13:
      v4 = 0;
      break;
    case 14:
      v4 = (at<u16>(a2, 16) & 0x80) != 0;
      break;
    case 15:
      v4 = (at<u16>(a2, 16) & 0x10) != 0;
      break;
    case 16:
      v4 = (at<u16>(a2, 16) & 0x40) != 0;
      break;
    case 17:
      v4 = (at<u16>(a2, 16) & 0x20) != 0;
      break;
    case 18:
      v4 = (at<u16>(a2, 16) & 8) != 0;
      break;
    case 19:
      v4 = at<s16>(a2, 30);
      break;
    case 20:
      v4 = at<s16>(a2, 32);
      break;
    case 21:
      v4 = at<s16>(a2, 18);
      break;
    case 22:
      v4 = mem<u32>(&a1[4 * a4 + 43032]) == -1;
      break;
    case 23:
      if ( at<s16>(a2, 24) == a4 )
        v4 = at<u16>(a2, 22) == 0;
      break;
    case 24:
      if ( at<s16>(a2, 24) == a4 )
        v4 = at<s16>(a2, 22) == 4;
      break;
    case 25:
      v4 = 0;
      break;
    case 26:
      v4 = (s32)(at<u32>(a1, 43704)) <= a4;
      break;
    case 27:
      v4 = (at<u32>(a1, 572) & 8) != 0;
      break;
    case 28:
      v4 = (at<u32>(a1, 572) & 0x10) != 0;
      break;
    case 29:
      v4 = (at<u32>(a1, 572) & 0x20) != 0;
      break;
    case 30:
      v4 = (at<u32>(a1, 572) & 0x40) != 0;
      break;
    case 31:
      if ( (at<u32>(a1, 572) & 8) != 0 )
        v4 = (at<u32>(a1, 572) & 0x10) != 0;
      break;
    case 32:
      if ( (at<u32>(a1, 572) & 0x20) != 0 )
        v4 = (at<u32>(a1, 572) & 0x40) != 0;
      break;
    case 33:
      if ( at<s16>(a2, 24) == a4 )
        v4 = at<s16>(a2, 22) == 3;
      break;
    case 34:
      if ( at<s16>(a2, 24) == a4 )
      {
        v5 = at<s16>(a2, 22);
        if ( v5 == 1 || v5 == 2 )
          v4 = 1;
      }
      break;
    case 35:
      v4 = at<s16>(a1, 43782) >= a4;
      break;
    case 36:
      v4 = at<s16>(a1, 43784) >= a4;
      break;
    case 37:
      v4 = at<s16>(a1, 43786) >= a4;
      break;
    default:
      return v4;
  }
  return v4;
}

// 800ECAC4 b_get_atr_d_atr__FiP11BTL_FIGHTER
s32 b_get_atr_d_atr(s32 a1, u8* a2) {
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

  if ( a1 == 3 )
    return 2;
  if ( a1 >= 3 )
  {
    if ( a1 >= 5 )
      return 2;
    v10 = at<u32>(a2, 440);
    v11 = at<s16>(a2, 518);
    v12 = at<s16>(a2, 520);
    v13 = at<s16>(a2, 522);
    v14 = at<s16>(a2, 516);
    if ( v10 != 7 )
    {
      if ( v14 == 49 )
      {
        return 7;
      }
      else
      {
        if ( v14 < 49 && v14 >= 47 )
        {
          v10 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v14 + 6));
          if ( v10 > 5 )
            v10 = 5;
        }
        if ( v11 == 49 )
        {
          return 7;
        }
        else
        {
          if ( v11 < 49 && v11 >= 47 )
          {
            v10 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v11 + 6));
            if ( v10 > 5 )
              v10 = 5;
          }
          if ( v12 == 49 )
          {
            return 7;
          }
          else
          {
            if ( v12 < 49 && v12 >= 47 )
            {
              v10 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v12 + 6));
              if ( v10 > 5 )
                v10 = 5;
            }
            if ( v13 == 49 )
            {
              return 7;
            }
            else if ( v13 < 49 && v13 >= 47 )
            {
              v10 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v13 + 6));
              if ( v10 > 5 )
                return 5;
            }
          }
        }
      }
    }
    return v10;
  }
  else if ( a1 == 1 )
  {
    if ( (at<u32>(a2, 548) & 1) != 0 )
    {
      return 1;
    }
    else
    {
      v3 = at<u32>(a2, 432);
      v4 = at<s16>(a2, 516);
      v15 = at<s16>(a2, 518);
      v16 = at<s16>(a2, 520);
      v17 = at<s16>(a2, 522);
      if ( v3 != 7 )
      {
        if ( v4 == 43 )
        {
          return 7;
        }
        else
        {
          if ( v4 < 43 && v4 >= 41 )
          {
            v3 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v4 + 6));
            if ( v3 > 5 )
              v3 = 5;
          }
          if ( v15 == 43 )
          {
            return 7;
          }
          else
          {
            if ( v15 < 43 && v15 >= 41 )
            {
              v3 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v15 + 6));
              if ( v3 > 5 )
                v3 = 5;
            }
            if ( v16 == 43 )
            {
              return 7;
            }
            else
            {
              if ( v16 < 43 && v16 >= 41 )
              {
                v3 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v16 + 6));
                if ( v3 > 5 )
                  v3 = 5;
              }
              if ( v17 == 43 )
              {
                return 7;
              }
              else if ( v17 < 43 && v17 >= 41 )
              {
                v3 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v17 + 6));
                if ( v3 > 5 )
                  return 5;
              }
            }
          }
        }
      }
      return v3;
    }
  }
  else
  {
    if ( a1 < 1 )
      return 2;
    v5 = at<u32>(a2, 436);
    v6 = at<s16>(a2, 518);
    v7 = at<s16>(a2, 520);
    v8 = at<s16>(a2, 522);
    v9 = at<s16>(a2, 516);
    if ( v5 != 7 )
    {
      if ( v9 == 46 )
      {
        return 7;
      }
      else
      {
        if ( v9 < 46 && v9 >= 44 )
        {
          v5 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v9 + 6));
          if ( v5 > 5 )
            v5 = 5;
        }
        if ( v6 == 46 )
        {
          return 7;
        }
        else
        {
          if ( v6 < 46 && v6 >= 44 )
          {
            v5 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v6 + 6));
            if ( v5 > 5 )
              v5 = 5;
          }
          if ( v7 == 46 )
          {
            return 7;
          }
          else
          {
            if ( v7 < 46 && v7 >= 44 )
            {
              v5 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v7 + 6));
              if ( v5 > 5 )
                v5 = 5;
            }
            if ( v8 == 46 )
            {
              return 7;
            }
            else if ( v8 < 46 && v8 >= 44 )
            {
              v5 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v8 + 6));
              if ( v5 > 5 )
                return 5;
            }
          }
        }
      }
    }
    return v5;
  }
}

// 800ECEB0 b_get_d_atr_thunder__FP8B_STATUSiiii
s32 b_get_d_atr_thunder(u8* a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    s32 result = 0;

  result = at<u32>(a1, 116);
  if ( result != 7 )
  {
    if ( a2 == 49 )
    {
      return 7;
    }
    else
    {
      if ( a2 < 49 && a2 >= 47 )
      {
        result += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * a2 + 6));
        if ( result > 5 )
          result = 5;
      }
      if ( a3 == 49 )
      {
        return 7;
      }
      else
      {
        if ( a3 < 49 && a3 >= 47 )
        {
          result += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * a3 + 6));
          if ( result > 5 )
            result = 5;
        }
        if ( a4 == 49 )
        {
          return 7;
        }
        else
        {
          if ( a4 < 49 && a4 >= 47 )
          {
            result += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * a4 + 6));
            if ( result > 5 )
              result = 5;
          }
          if ( a5 == 49 )
          {
            return 7;
          }
          else if ( a5 < 49 && a5 >= 47 )
          {
            result += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * a5 + 6));
            if ( result > 5 )
              return 5;
          }
        }
      }
    }
  }
  return result;
}

// 800ECFC0 b_get_d_atr_ice__FP8B_STATUSiiii
s32 b_get_d_atr_ice(u8* a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    s32 result = 0;

  result = at<u32>(a1, 112);
  if ( result != 7 )
  {
    if ( a2 == 46 )
    {
      return 7;
    }
    else
    {
      if ( a2 < 46 && a2 >= 44 )
      {
        result += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * a2 + 6));
        if ( result > 5 )
          result = 5;
      }
      if ( a3 == 46 )
      {
        return 7;
      }
      else
      {
        if ( a3 < 46 && a3 >= 44 )
        {
          result += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * a3 + 6));
          if ( result > 5 )
            result = 5;
        }
        if ( a4 == 46 )
        {
          return 7;
        }
        else
        {
          if ( a4 < 46 && a4 >= 44 )
          {
            result += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * a4 + 6));
            if ( result > 5 )
              result = 5;
          }
          if ( a5 == 46 )
          {
            return 7;
          }
          else if ( a5 < 46 && a5 >= 44 )
          {
            result += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * a5 + 6));
            if ( result > 5 )
              return 5;
          }
        }
      }
    }
  }
  return result;
}

// 800ED0D0 b_get_d_atr_fire__FP8B_STATUSiiii
s32 b_get_d_atr_fire(u8* a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    s32 result = 0;

  result = at<u32>(a1, 108);
  if ( result != 7 )
  {
    if ( a2 == 43 )
    {
      return 7;
    }
    else
    {
      if ( a2 < 43 && a2 >= 41 )
      {
        result += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * a2 + 6));
        if ( result > 5 )
          result = 5;
      }
      if ( a3 == 43 )
      {
        return 7;
      }
      else
      {
        if ( a3 < 43 && a3 >= 41 )
        {
          result += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * a3 + 6));
          if ( result > 5 )
            result = 5;
        }
        if ( a4 == 43 )
        {
          return 7;
        }
        else
        {
          if ( a4 < 43 && a4 >= 41 )
          {
            result += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * a4 + 6));
            if ( result > 5 )
              result = 5;
          }
          if ( a5 == 43 )
          {
            return 7;
          }
          else if ( a5 < 43 && a5 >= 41 )
          {
            result += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * a5 + 6));
            if ( result > 5 )
              return 5;
          }
        }
      }
    }
  }
  return result;
}

// 800ED1E0 b_get_pl_def__FP11BTL_FIGHTERP14BTL_SKILL_DATA
s32 b_get_pl_def(u8* a1, u8* a2) {
    s32 v5 = 0;
    s32 v6 = 0;
    s32* v7 = nullptr;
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
    s32 v39 = 0;
    s32 v40 = 0;
    s32 v41 = 0;
    s32 v42 = 0;
    s32 v43 = 0;
    s32 v44 = 0;

  if ( at<u16>(a1, 2) == 1 && at<u32>(a1, 584) != 2 && at<u32>(a1, 508) == 67 )
    return 0;
  v5 = 0;
  v6 = 0;
  do
  {
    if ( (mem<u16>(G<s32>(0x805ABDF8) + v6) & 1) != 0 )
      b_fighter_to_player(v5, mem<s16>(G<s32>(0x805ABDF8) + v6 + 2));
    ++v5;
    v6 += 43896;
  }
  while ( v5 < 3 );
  v7 = P(&g_frameCount);
  v8 = 0;
  v9 = 0;
  v10 = mem<u8>(gc<u8>(0x804A3294));
  if ( mem<u8>(gc<u8>(0x804A3294)) > 0 )
  {
    do
    {
      v11 = G<s32>(0x805ABDF8) + 43896 * mem<s8>(reinterpret_cast<u8*>(v7) + 4661) + 307272;
      if ( (mem<u32>(v11 + 552) & 4) != 0 )
      {
        v12 = 0;
      }
      else
      {
        v13 = mem<s16>(v11 + 516);
        v14 = mem<u32>(v11 + 360) + mem<s16>((u32)((gc<u8>(0x80345508))) + 2 * (22 * mem<u32>(v11 + 508) + 14));
        v42 = mem<s16>(v11 + 518);
        v43 = mem<s16>(v11 + 520);
        v44 = mem<s16>(v11 + 522);
        if ( v13 >= 0 )
          v14 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v13 + 16));
        if ( v42 >= 0 )
          v14 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v42 + 16));
        if ( v43 >= 0 )
          v14 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v43 + 16));
        if ( v44 >= 0 )
          v14 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v44 + 16));
        if ( v14 > 999 )
          v14 = 999;
        v12 = v14 * mem<s16>(v11 + 530) / 100;
        v15 = (mem<u32>(v11 + 536) & 1) != 0 && mem<u32>(v11 + 540) != 0;
        if ( v15 >= 1 )
          v12 = 150 * v12 / 100;
        if ( v12 > 2000 )
          v12 = 2000;
      }
      v9 += v12;
      if ( (mem<u32>(v11 + 552) & 4) != 0 )
      {
        v16 = 0;
      }
      else
      {
        v17 = mem<s16>(v11 + 516);
        v18 = mem<u32>(v11 + 364) + mem<s16>((u32)((gc<u8>(0x80345508))) + 2 * (22 * mem<u32>(v11 + 508) + 15));
        v39 = mem<s16>(v11 + 518);
        v40 = mem<s16>(v11 + 520);
        v41 = mem<s16>(v11 + 522);
        if ( v17 >= 0 )
          v18 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v17 + 17));
        if ( v39 >= 0 )
          v18 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v39 + 17));
        if ( v40 >= 0 )
          v18 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v40 + 17));
        if ( v41 >= 0 )
          v18 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v41 + 17));
        if ( v18 > 999 )
          v18 = 999;
        v16 = v18 * mem<s16>(v11 + 532) / 100;
        v19 = (mem<u32>(v11 + 536) & 1) != 0 && mem<u32>(v11 + 540) != 0;
        if ( v19 >= 1 )
          v16 = 150 * v16 / 100;
        if ( v16 > 2000 )
          v16 = 2000;
      }
      v8 += v16;
      v7 = P((s32*)((char*)v7 + 1));
      --v10;
    }
    while ( v10 );
  }
  v20 = v9 / mem<u8>(gc<u8>(0x804A3294));
  v21 = v8 / mem<u8>(gc<u8>(0x804A3294));
  if ( (at<u32>(a1, 552) & 4) != 0 )
  {
    v22 = 0;
  }
  else
  {
    v23 = at<s16>(a1, 516);
    v24 = at<s16>(a1, 518);
    v25 = at<s16>(a1, 520);
    v26 = at<s16>(a1, 522);
    v27 = at<u32>(a1, 360) + mem<s16>((u32)((gc<u8>(0x80345508))) + 2 * (22 * at<u32>(a1, 508) + 14));
    if ( v23 >= 0 )
      v27 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v23 + 16));
    if ( v24 >= 0 )
      v27 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v24 + 16));
    if ( v25 >= 0 )
      v27 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v25 + 16));
    if ( v26 >= 0 )
      v27 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v26 + 16));
    if ( v27 > 999 )
      v27 = 999;
    v22 = v27 * at<s16>(a1, 530) / 100;
    v28 = (at<u32>(a1, 536) & 1) != 0 && at<u32>(a1, 540) != 0;
    if ( v28 >= 1 )
      v22 = 150 * v22 / 100;
    if ( v22 > 2000 )
      v22 = 2000;
  }
  v29 = v20 + v22;
  if ( (at<u32>(a1, 552) & 4) != 0 )
  {
    v30 = 0;
  }
  else
  {
    v31 = at<s16>(a1, 516);
    v32 = at<s16>(a1, 518);
    v33 = at<s16>(a1, 520);
    v34 = at<s16>(a1, 522);
    v35 = at<u32>(a1, 364) + mem<s16>((u32)((gc<u8>(0x80345508))) + 2 * (22 * at<u32>(a1, 508) + 15));
    if ( v31 >= 0 )
      v35 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v31 + 17));
    if ( v32 >= 0 )
      v35 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v32 + 17));
    if ( v33 >= 0 )
      v35 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v33 + 17));
    if ( v34 >= 0 )
      v35 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v34 + 17));
    if ( v35 > 999 )
      v35 = 999;
    v30 = v35 * at<s16>(a1, 532) / 100;
    v36 = (at<u32>(a1, 536) & 1) != 0 && at<u32>(a1, 540) != 0;
    if ( v36 >= 1 )
      v30 = 150 * v30 / 100;
    if ( v30 > 2000 )
      v30 = 2000;
  }
  v37 = v21 + v30;
  v38 = at<u16>(a2, 22) & 0xF0;
  if ( v38 != 64 && (at<u16>(a2, 22) & 0xF0u) < 0x40 )
  {
    if ( v38 == 32 )
      return v37 / 2;
    if ( (at<u16>(a2, 22) & 0xF0u) < 0x20 && v38 == 16 )
      return v29 / 2;
  }
  return (v29 / 2 + v37 / 2) / 2;
}

// 800ED93C b_get_em_def__FP11BTL_FIGHTERP14BTL_SKILL_DATA
s32 b_get_em_def(u8* a1, u8* a2) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    u32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;

  if ( (at<u32>(a1, 552) & 4) != 0 )
  {
    v2 = 0;
  }
  else
  {
    v3 = at<s16>(a1, 516);
    v4 = at<s16>(a1, 518);
    v5 = at<s16>(a1, 522);
    v6 = at<s16>(a1, 520);
    v7 = at<u32>(a1, 360) + mem<s16>((u32)((gc<u8>(0x80345508))) + 2 * (22 * at<u32>(a1, 508) + 14));
    if ( v3 >= 0 )
      v7 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v3 + 16));
    if ( v4 >= 0 )
      v7 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v4 + 16));
    if ( v6 >= 0 )
      v7 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v6 + 16));
    if ( v5 >= 0 )
      v7 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v5 + 16));
    if ( v7 > 999 )
      v7 = 999;
    v2 = v7 * at<s16>(a1, 530) / 100;
    v8 = (at<u32>(a1, 536) & 1) != 0 && at<u32>(a1, 540) != 0;
    if ( v8 >= 1 )
    {
      v9 = (s32)((u64)(206158430250LL * v2) >> 32) >> 5;
      v2 = v9 + (v9 >> 31);
    }
    if ( v2 > 2000 )
      v2 = 2000;
  }
  if ( (at<u32>(a1, 552) & 4) != 0 )
  {
    v10 = 0;
  }
  else
  {
    v11 = at<s16>(a1, 516);
    v12 = at<s16>(a1, 518);
    v13 = at<s16>(a1, 520);
    v14 = at<s16>(a1, 522);
    v15 = at<u32>(a1, 364) + mem<s16>((u32)((gc<u8>(0x80345508))) + 2 * (22 * at<u32>(a1, 508) + 15));
    if ( v11 >= 0 )
      v15 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v11 + 17));
    if ( v12 >= 0 )
      v15 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v12 + 17));
    if ( v13 >= 0 )
      v15 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v13 + 17));
    if ( v14 >= 0 )
      v15 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v14 + 17));
    if ( v15 > 999 )
      v15 = 999;
    v10 = v15 * at<s16>(a1, 532) / 100;
    v16 = (at<u32>(a1, 536) & 1) != 0 && at<u32>(a1, 540) != 0;
    if ( v16 >= 1 )
      v10 = 150 * v10 / 100;
    if ( v10 > 2000 )
      v10 = 2000;
  }
  v17 = at<u16>(a2, 22) & 0xF0;
  if ( v17 != 64 && (at<u16>(a2, 22) & 0xF0u) < 0x40 )
  {
    if ( v17 == 32 )
      return v10;
    if ( (at<u16>(a2, 22) & 0xF0u) < 0x20 && v17 == 16 )
      return v2;
  }
  return (v2 + v10) / 2;
}

// 800EDC7C b_get_d_st_death__FP8B_STATUSiiii
s32 b_get_d_st_death(u8* a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    alignas(8) u8 frame_[32] = {};  // original stack layout
    u32 (&v11)[6] = *reinterpret_cast<u32 (*)[6]>(frame_ + 8);
    s32 result = 0;
    s32* v6 = nullptr;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;

  result = at<u32>(a1, 140);
  v11[0] = a2;
  v11[1] = a3;
  v11[2] = a4;
  v11[3] = a5;
  if ( result != 10 )
  {
    v6 = P(v11);
    v7 = 0;
    v8 = 2;
    while ( 1 )
    {
      v9 = mem<s32>(v6);
      if ( mem<s32>(v6) == 62 )
        break;
      if ( mem<s32>(v6) >= 62 )
      {
        if ( v9 < 64 )
          return 10;
      }
      else
      {
        if ( v9 == 60 )
          break;
        if ( v9 >= 60 )
          return 10;
      }
LABEL_13:
      v10 = mem<s32>(v6 + (1));
      if ( v10 == 62 )
        goto LABEL_20;
      if ( v10 >= 62 )
      {
        if ( v10 < 64 )
          return 10;
      }
      else
      {
        if ( v10 == 60 )
        {
LABEL_20:
          result += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v10 + 6));
          if ( result > 9 )
            result = 9;
          goto LABEL_23;
        }
        if ( v10 >= 60 )
          return 10;
      }
LABEL_23:
      v6 += 2;
      ++v7;
      if ( !--v8 )
        return result;
    }
    result += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v9 + 6));
    if ( result > 9 )
      result = 9;
    goto LABEL_13;
  }
  return result;
}

// 800EDD74 b_get_d_st_virus__FP8B_STATUSiiii
s32 b_get_d_st_virus(u8* a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    alignas(8) u8 frame_[32] = {};  // original stack layout
    u32 (&v11)[6] = *reinterpret_cast<u32 (*)[6]>(frame_ + 8);
    s32 result = 0;
    s32* v6 = nullptr;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;

  result = at<u32>(a1, 120);
  v11[0] = a2;
  v11[1] = a3;
  v11[2] = a4;
  v11[3] = a5;
  if ( result != 10 )
  {
    v6 = P(v11);
    v7 = 0;
    v8 = 2;
    while ( 1 )
    {
      v9 = mem<s32>(v6);
      if ( mem<s32>(v6) == 62 )
        break;
      if ( mem<s32>(v6) >= 62 )
      {
        if ( v9 < 64 )
          return 10;
      }
      else
      {
        if ( v9 == 51 )
          return 10;
        if ( v9 == 50 )
          break;
      }
LABEL_13:
      v10 = mem<s32>(v6 + (1));
      if ( v10 == 62 )
        goto LABEL_20;
      if ( v10 >= 62 )
      {
        if ( v10 < 64 )
          return 10;
      }
      else
      {
        if ( v10 == 51 )
          return 10;
        if ( v10 == 50 )
        {
LABEL_20:
          result += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v10 + 6));
          if ( result > 9 )
            result = 9;
        }
      }
      v6 += 2;
      ++v7;
      if ( !--v8 )
        return result;
    }
    result += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v9 + 6));
    if ( result > 9 )
      result = 9;
    goto LABEL_13;
  }
  return result;
}

// 800EDE84 b_get_d_st_blind__FP8B_STATUSiiii
s32 b_get_d_st_blind(u8* a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    alignas(8) u8 frame_[32] = {};  // original stack layout
    u32 (&v11)[6] = *reinterpret_cast<u32 (*)[6]>(frame_ + 8);
    s32 result = 0;
    s32* v6 = nullptr;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;

  result = at<u32>(a1, 136);
  v11[0] = a2;
  v11[1] = a3;
  v11[2] = a4;
  v11[3] = a5;
  if ( result != 10 )
  {
    v6 = P(v11);
    v7 = 0;
    v8 = 2;
    while ( 1 )
    {
      v9 = mem<s32>(v6);
      if ( mem<s32>(v6) == 62 )
        break;
      if ( mem<s32>(v6) >= 62 )
      {
        if ( v9 < 64 )
          return 10;
      }
      else
      {
        if ( v9 == 59 )
          return 10;
        if ( v9 == 58 )
          break;
      }
LABEL_13:
      v10 = mem<s32>(v6 + (1));
      if ( v10 == 62 )
        goto LABEL_20;
      if ( v10 >= 62 )
      {
        if ( v10 < 64 )
          return 10;
      }
      else
      {
        if ( v10 == 59 )
          return 10;
        if ( v10 == 58 )
        {
LABEL_20:
          result += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v10 + 6));
          if ( result > 9 )
            result = 9;
        }
      }
      v6 += 2;
      ++v7;
      if ( !--v8 )
        return result;
    }
    result += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v9 + 6));
    if ( result > 9 )
      result = 9;
    goto LABEL_13;
  }
  return result;
}

// 800EDF94 b_get_d_st_bousou__FP8B_STATUSiiii
s32 b_get_d_st_bousou(u8* a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    alignas(8) u8 frame_[32] = {};  // original stack layout
    u32 (&v11)[6] = *reinterpret_cast<u32 (*)[6]>(frame_ + 8);
    s32 result = 0;
    s32* v6 = nullptr;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;

  result = at<u32>(a1, 132);
  v11[0] = a2;
  v11[1] = a3;
  v11[2] = a4;
  v11[3] = a5;
  if ( result != 10 )
  {
    v6 = P(v11);
    v7 = 0;
    v8 = 2;
    while ( 1 )
    {
      v9 = mem<s32>(v6);
      if ( mem<s32>(v6) == 62 )
        break;
      if ( mem<s32>(v6) >= 62 )
      {
        if ( v9 < 64 )
          return 10;
      }
      else
      {
        if ( v9 == 57 )
          return 10;
        if ( v9 == 56 )
          break;
      }
LABEL_13:
      v10 = mem<s32>(v6 + (1));
      if ( v10 == 62 )
        goto LABEL_20;
      if ( v10 >= 62 )
      {
        if ( v10 < 64 )
          return 10;
      }
      else
      {
        if ( v10 == 57 )
          return 10;
        if ( v10 == 56 )
        {
LABEL_20:
          result += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v10 + 6));
          if ( result > 9 )
            result = 9;
        }
      }
      v6 += 2;
      ++v7;
      if ( !--v8 )
        return result;
    }
    result += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v9 + 6));
    if ( result > 9 )
      result = 9;
    goto LABEL_13;
  }
  return result;
}

// 800EE0A4 b_get_d_st_bind__FP8B_STATUSiiii
s32 b_get_d_st_bind(u8* a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    alignas(8) u8 frame_[32] = {};  // original stack layout
    u32 (&v11)[6] = *reinterpret_cast<u32 (*)[6]>(frame_ + 8);
    s32 result = 0;
    s32* v6 = nullptr;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;

  result = at<u32>(a1, 124);
  v11[0] = a2;
  v11[1] = a3;
  v11[2] = a4;
  v11[3] = a5;
  if ( result != 10 )
  {
    v6 = P(v11);
    v7 = 0;
    v8 = 2;
    while ( 1 )
    {
      v9 = mem<s32>(v6);
      if ( mem<s32>(v6) == 62 )
        break;
      if ( mem<s32>(v6) >= 62 )
      {
        if ( v9 < 64 )
          return 10;
      }
      else
      {
        if ( v9 == 53 )
          return 10;
        if ( v9 == 52 )
          break;
      }
LABEL_13:
      v10 = mem<s32>(v6 + (1));
      if ( v10 == 62 )
        goto LABEL_20;
      if ( v10 >= 62 )
      {
        if ( v10 < 64 )
          return 10;
      }
      else
      {
        if ( v10 == 53 )
          return 10;
        if ( v10 == 52 )
        {
LABEL_20:
          result += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v10 + 6));
          if ( result > 9 )
            result = 9;
        }
      }
      v6 += 2;
      ++v7;
      if ( !--v8 )
        return result;
    }
    result += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v9 + 6));
    if ( result > 9 )
      result = 9;
    goto LABEL_13;
  }
  return result;
}

// 800EE1B4 b_get_d_st_ice__FP8B_STATUSiiii
s32 b_get_d_st_ice(u8* a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    alignas(8) u8 frame_[32] = {};  // original stack layout
    u32 (&v11)[6] = *reinterpret_cast<u32 (*)[6]>(frame_ + 8);
    s32 result = 0;
    s32* v6 = nullptr;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;

  result = at<u32>(a1, 128);
  v11[0] = a2;
  v11[1] = a3;
  v11[2] = a4;
  v11[3] = a5;
  if ( result != 10 )
  {
    v6 = P(v11);
    v7 = 0;
    v8 = 2;
    while ( 1 )
    {
      v9 = mem<s32>(v6);
      if ( mem<s32>(v6) == 62 )
        break;
      if ( mem<s32>(v6) >= 62 )
      {
        if ( v9 < 64 )
          return 10;
      }
      else
      {
        if ( v9 == 55 )
          return 10;
        if ( v9 == 54 )
          break;
      }
LABEL_13:
      v10 = mem<s32>(v6 + (1));
      if ( v10 == 62 )
        goto LABEL_20;
      if ( v10 >= 62 )
      {
        if ( v10 < 64 )
          return 10;
      }
      else
      {
        if ( v10 == 55 )
          return 10;
        if ( v10 == 54 )
        {
LABEL_20:
          result += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v10 + 6));
          if ( result > 9 )
            result = 9;
        }
      }
      v6 += 2;
      ++v7;
      if ( !--v8 )
        return result;
    }
    result += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v9 + 6));
    if ( result > 9 )
      result = 9;
    goto LABEL_13;
  }
  return result;
}

// 800EE2C4 b_crush_check__FiiP16BTL_JUDGMENT_TBLP14BTL_SKILL_DATA
s32 b_crush_check(s32 a1, s32 a2, u8* a3, u8* a4) {
    alignas(8) u8 frame_[48] = {};  // original stack layout
    u32 (&v21)[5] = *reinterpret_cast<u32 (*)[5]>(frame_ + 8);
    s32 v7 = 0;
    s32 result = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32* v15 = nullptr;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;

  v7 = G<s32>(0x805ABDF8) + 43896 * a2;
  if ( a2 >= 3 && mem<u16>(G<s32>(0x805ABDF8) + 589824 + 2 * a2 + 24724) )
    return b_damage_mess_entry(a2, 2, 0, 0);
  v9 = mem<u32>(G<s32>(0x805ABDF8) + 43896 * a1 + 324) - mem<u32>(v7 + 324);
  if ( v9 <= 20 )
  {
    if ( v9 <= 10 )
    {
      if ( v9 <= 5 )
      {
        if ( v9 <= 0 )
        {
          if ( v9 <= -5 )
          {
            if ( v9 <= -10 )
            {
              if ( v9 <= -20 )
                v10 = 1;
              else
                v10 = 2;
            }
            else
            {
              v10 = 4;
            }
          }
          else
          {
            v10 = 6;
          }
        }
        else
        {
          v10 = 8;
        }
      }
      else
      {
        v10 = 12;
      }
    }
    else
    {
      v10 = 16;
    }
  }
  else
  {
    v10 = 24;
  }
  v11 = mem<u32>(v7 + 464);
  v12 = mem<s16>(v7 + 518);
  v13 = mem<s16>(v7 + 520);
  v14 = mem<s16>(v7 + 522);
  v21[0] = mem<s16>(v7 + 516);
  v21[1] = v12;
  v21[2] = v13;
  v21[3] = v14;
  if ( v11 == 10 )
    goto LABEL_42;
  v15 = P(v21);
  v16 = 0;
  v17 = 2;
  while ( 1 )
  {
    v18 = mem<s32>(v15);
    if ( mem<s32>(v15) == 62 )
    {
LABEL_28:
      v11 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v18 + 6));
      if ( v11 > 9 )
        v11 = 9;
      goto LABEL_31;
    }
    if ( mem<s32>(v15) >= 62 )
    {
      if ( v18 < 64 )
      {
LABEL_30:
        v11 = 10;
        goto LABEL_42;
      }
    }
    else
    {
      if ( v18 == 60 )
        goto LABEL_28;
      if ( v18 >= 60 )
        goto LABEL_30;
    }
LABEL_31:
    v19 = mem<s32>(v15 + (1));
    if ( v19 == 62 )
      goto LABEL_38;
    if ( v19 >= 62 )
      break;
    if ( v19 == 60 )
    {
LABEL_38:
      v11 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v19 + 6));
      if ( v11 > 9 )
        v11 = 9;
      goto LABEL_41;
    }
    if ( v19 >= 60 )
      goto LABEL_40;
LABEL_41:
    v15 += 2;
    ++v16;
    if ( !--v17 )
      goto LABEL_42;
  }
  if ( v19 >= 64 )
    goto LABEL_41;
LABEL_40:
  v11 = 10;
LABEL_42:
  if ( v11 == 10 )
    return b_damage_mess_entry(a2, 2, 0, 0);
  result = (u32)((u64)(1717986919LL * v10 * (10 - v11)) >> 32) >> 31;
  v20 = v10 * (10 - v11) / 10;
  if ( v20 )
  {
    if ( !at<u16>(a3, 22) && at<u16>(a3, 24) == 149 )
      v20 *= 2;
    result = game_rand();
    if ( v20 >= result % 101 || (at<u16>(a4, 28) & 0x2000) != 0 )
    {
      if ( a2 < 3 )
        flag_on(1310);
      mem<u32>(v7 + 336) = 0;
      at<u16>(a3, 16) |= 4u;
      at<u16>(a3, 8) = 1;
      b_damage_mess_entry(a2, 0, 0, 0);
      return make_efc( 59, P(v7 + 156), 0, P(v7 + 42600), 0, (f32)(mem<f32>(v7 + 72) + mem<f32>(v7 + 84)), (f32)(mem<f32>(v7 + 76) + mem<f32>(v7 + 88)), (f32)(mem<f32>(v7 + 80) + mem<f32>(v7 + 92)), 1.0f);
    }
  }
  return result;
}

// 800EE5E0 b_speed_down_check__FiiP14BTL_SKILL_DATAP16BTL_JUDGMENT_TBL
s32 b_speed_down_check(s32 a1, s32 a2, u8* a3, u8* a4) {
    s32 result = 0;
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

  result = 43896 * a1;
  v8 = 43896 * a2;
  v9 = G<s32>(0x805ABDF8) + 43896 * a2;
  v10 = at<s16>(a4, 40) != 0;
  if ( !at<u16>(a4, 40) )
  {
    v11 = G<s32>(0x805ABDF8) + 43896 * a2;
    v12 = mem<u32>(v9 + 488);
    v13 = 0;
    v14 = 2;
    do
    {
      v15 = mem<s16>(v11 + 516);
      if ( v15 == 66 )
      {
        v12 = 10;
      }
      else if ( v15 < 66 && v15 >= 64 && v12 < 9 )
      {
        v12 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v15 + 6));
        if ( v12 > 9 )
          v12 = 9;
      }
      v16 = mem<s16>(v11 + 518);
      if ( v16 == 66 )
      {
        v12 = 10;
      }
      else if ( v16 < 66 && v16 >= 64 && v12 < 9 )
      {
        v12 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v16 + 6));
        if ( v12 > 9 )
          v12 = 9;
      }
      v11 += 4;
      ++v13;
      --v14;
    }
    while ( v14 );
    result = mem<u32>(G<s32>(0x805ABDF8) + result + 324);
    if ( v12 )
    {
      if ( v12 == 10 )
      {
        v17 = 0;
      }
      else if ( (at<u16>(a3, 28) & 0x2000) != 0 )
      {
        v17 = 1;
      }
      else
      {
        result = ((s32)(result - mem<u32>(v9 + 324))) / 2;
        if ( result >= -25 )
        {
          if ( result > 25 )
            result = 25;
        }
        else
        {
          result = -25;
        }
        v18 = result + 10 * (10 - v12);
        v17 = false;
        if ( v18 > 0 )
        {
          result = game_rand();
          if ( v18 >= result % 101 )
            v17 = true;
        }
      }
    }
    else
    {
      v17 = 1;
    }
    if ( v17 )
    {
      v19 = at<u32>(a3, 8);
      v20 = G<s32>(0x805ABDF8) + v8;
      v21 = -v19;
      mem<u16>(v20 + 534) = P(mem<u16>(G<s32>(0x805ABDF8) + v8 + 534) - v19);
      if ( mem<s16>(v20 + 534) < 50 )
        mem<u16>(v20 + 534) = 50;
      if ( mem<s16>(v20 + 534) > 150 )
        mem<u16>(v20 + 534) = 150;
      v22 = mem<s16>(v20 + 534);
      if ( v22 == 50 )
      {
        b_damage_mess_entry(a2, 18, -1000, 0);
      }
      else if ( v22 == 150 )
      {
        b_damage_mess_entry(a2, 18, 1000, 0);
      }
      else
      {
        b_damage_mess_entry(a2, 18, v21, 0);
      }
      result = b_speed_reel_cheange_req();
      if ( v21 >= 0 )
        Se_On(0, 135, 0);
      if ( a2 < 3 && v21 < 0 )
      {
        result = b_max_counter_check(++mem<s32>(gc<u8>(0x804A38E0)));
        mem<s32>(gc<u8>(0x804A38E0)) = P(result);
        if ( result >= 30 )
          flag_on(1314);
      }
    }
    else
    {
      v10 = 1;
    }
  }
  if ( v10 && mem<u32>(a4) == -1 )
    return b_damage_mess_entry(a2, 14, 0, 0);
  return result;
}

// 800EE8DC b_shield_down_check__FiiP14BTL_SKILL_DATAP16BTL_JUDGMENT_TBL
s32 b_shield_down_check(s32 a1, s32 a2, u8* a3, u8* a4) {
    s32 result = 0;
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

  result = 43896 * a1;
  v8 = 43896 * a2;
  v9 = G<s32>(0x805ABDF8) + 43896 * a2;
  v10 = at<s16>(a4, 40) != 0;
  if ( !at<u16>(a4, 40) )
  {
    v11 = G<s32>(0x805ABDF8) + 43896 * a2;
    v12 = mem<u32>(v9 + 484);
    v13 = 0;
    v14 = 2;
    do
    {
      v15 = mem<s16>(v11 + 516);
      if ( v15 == 66 )
      {
        v12 = 10;
      }
      else if ( v15 < 66 && v15 >= 64 && v12 < 9 )
      {
        v12 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v15 + 6));
        if ( v12 > 9 )
          v12 = 9;
      }
      v16 = mem<s16>(v11 + 518);
      if ( v16 == 66 )
      {
        v12 = 10;
      }
      else if ( v16 < 66 && v16 >= 64 && v12 < 9 )
      {
        v12 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v16 + 6));
        if ( v12 > 9 )
          v12 = 9;
      }
      v11 += 4;
      ++v13;
      --v14;
    }
    while ( v14 );
    result = mem<u32>(G<s32>(0x805ABDF8) + result + 324);
    if ( v12 )
    {
      if ( v12 == 10 )
      {
        v17 = 0;
      }
      else if ( (at<u16>(a3, 28) & 0x2000) != 0 )
      {
        v17 = 1;
      }
      else
      {
        result = ((s32)(result - mem<u32>(v9 + 324))) / 2;
        if ( result >= -25 )
        {
          if ( result > 25 )
            result = 25;
        }
        else
        {
          result = -25;
        }
        v18 = result + 10 * (10 - v12);
        v17 = false;
        if ( v18 > 0 )
        {
          result = game_rand();
          if ( v18 >= result % 101 )
            v17 = true;
        }
      }
    }
    else
    {
      v17 = 1;
    }
    if ( v17 )
    {
      v19 = at<u32>(a3, 8);
      v20 = G<s32>(0x805ABDF8) + v8;
      v21 = -v19;
      mem<u16>(v20 + 532) = P(mem<u16>(G<s32>(0x805ABDF8) + v8 + 532) - v19);
      if ( mem<s16>(v20 + 532) < 50 )
        mem<u16>(v20 + 532) = 50;
      if ( mem<s16>(v20 + 532) > 150 )
        mem<u16>(v20 + 532) = 150;
      v22 = mem<s16>(v20 + 532);
      if ( v22 == 50 )
      {
        result = b_damage_mess_entry(a2, 17, -1000, 0);
      }
      else if ( v22 == 150 )
      {
        result = b_damage_mess_entry(a2, 17, 1000, 0);
      }
      else
      {
        result = b_damage_mess_entry(a2, 17, v21, 0);
      }
      if ( v21 >= 0 )
        Se_On(0, 135, 0);
      if ( a2 < 3 && v21 < 0 )
      {
        result = b_max_counter_check(++mem<s32>(gc<u8>(0x804A38E0)));
        mem<s32>(gc<u8>(0x804A38E0)) = P(result);
        if ( result >= 30 )
          flag_on(1314);
      }
    }
    else
    {
      v10 = 1;
    }
  }
  if ( v10 && mem<u32>(a4) == -1 )
    return b_damage_mess_entry(a2, 14, 0, 0);
  return result;
}

// 800EEBD4 b_armor_down_check__FiiP14BTL_SKILL_DATAP16BTL_JUDGMENT_TBL
s32 b_armor_down_check(s32 a1, s32 a2, u8* a3, u8* a4) {
    s32 result = 0;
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

  result = 43896 * a1;
  v8 = 43896 * a2;
  v9 = G<s32>(0x805ABDF8) + 43896 * a2;
  v10 = at<s16>(a4, 40) != 0;
  if ( !at<u16>(a4, 40) )
  {
    v11 = G<s32>(0x805ABDF8) + 43896 * a2;
    v12 = mem<u32>(v9 + 480);
    v13 = 0;
    v14 = 2;
    do
    {
      v15 = mem<s16>(v11 + 516);
      if ( v15 == 66 )
      {
        v12 = 10;
      }
      else if ( v15 < 66 && v15 >= 64 && v12 < 9 )
      {
        v12 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v15 + 6));
        if ( v12 > 9 )
          v12 = 9;
      }
      v16 = mem<s16>(v11 + 518);
      if ( v16 == 66 )
      {
        v12 = 10;
      }
      else if ( v16 < 66 && v16 >= 64 && v12 < 9 )
      {
        v12 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v16 + 6));
        if ( v12 > 9 )
          v12 = 9;
      }
      v11 += 4;
      ++v13;
      --v14;
    }
    while ( v14 );
    result = mem<u32>(G<s32>(0x805ABDF8) + result + 324);
    if ( v12 )
    {
      if ( v12 == 10 )
      {
        v17 = 0;
      }
      else if ( (at<u16>(a3, 28) & 0x2000) != 0 )
      {
        v17 = 1;
      }
      else
      {
        result = ((s32)(result - mem<u32>(v9 + 324))) / 2;
        if ( result >= -25 )
        {
          if ( result > 25 )
            result = 25;
        }
        else
        {
          result = -25;
        }
        v18 = result + 10 * (10 - v12);
        v17 = false;
        if ( v18 > 0 )
        {
          result = game_rand();
          if ( v18 >= result % 101 )
            v17 = true;
        }
      }
    }
    else
    {
      v17 = 1;
    }
    if ( v17 )
    {
      v19 = at<u32>(a3, 8);
      v20 = G<s32>(0x805ABDF8) + v8;
      v21 = -v19;
      mem<u16>(v20 + 530) = P(mem<u16>(G<s32>(0x805ABDF8) + v8 + 530) - v19);
      if ( mem<s16>(v20 + 530) < 50 )
        mem<u16>(v20 + 530) = 50;
      if ( mem<s16>(v20 + 530) > 150 )
        mem<u16>(v20 + 530) = 150;
      v22 = mem<s16>(v20 + 530);
      if ( v22 == 50 )
      {
        result = b_damage_mess_entry(a2, 16, -1000, 0);
      }
      else if ( v22 == 150 )
      {
        result = b_damage_mess_entry(a2, 16, 1000, 0);
      }
      else
      {
        result = b_damage_mess_entry(a2, 16, v21, 0);
      }
      if ( v21 >= 0 )
        Se_On(0, 135, 0);
      if ( a2 < 3 && v21 < 0 )
      {
        result = b_max_counter_check(++mem<s32>(gc<u8>(0x804A38E0)));
        mem<s32>(gc<u8>(0x804A38E0)) = P(result);
        if ( result >= 30 )
          flag_on(1314);
      }
    }
    else
    {
      v10 = 1;
    }
  }
  if ( v10 && mem<u32>(a4) == -1 )
    return b_damage_mess_entry(a2, 14, 0, 0);
  return result;
}

// 800EEECC b_str_down_check__FiiP14BTL_SKILL_DATAP16BTL_JUDGMENT_TBL
s32 b_str_down_check(s32 a1, s32 a2, u8* a3, u8* a4) {
    s32 result = 0;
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

  result = 43896 * a1;
  v8 = 43896 * a2;
  v9 = G<s32>(0x805ABDF8) + 43896 * a2;
  v10 = at<s16>(a4, 40) != 0;
  if ( !at<u16>(a4, 40) )
  {
    v11 = mem<u32>(v9 + 476);
    if ( v11 != 10 )
    {
      v12 = G<s32>(0x805ABDF8) + 43896 * a2;
      v13 = 0;
      v14 = 2;
      while ( 1 )
      {
        v15 = mem<s16>(v12 + 516);
        if ( v15 == 66 )
        {
          v11 = 10;
          goto LABEL_17;
        }
        if ( v15 < 66 && v15 >= 64 )
        {
          v11 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v15 + 6));
          if ( v11 > 9 )
            v11 = 9;
        }
        v16 = mem<s16>(v12 + 518);
        if ( v16 == 66 )
          break;
        if ( v16 < 66 && v16 >= 64 )
        {
          v11 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v16 + 6));
          if ( v11 > 9 )
            v11 = 9;
        }
        v12 += 4;
        ++v13;
        if ( !--v14 )
          goto LABEL_17;
      }
      v11 = 10;
    }
LABEL_17:
    result = mem<u32>(G<s32>(0x805ABDF8) + result + 324);
    if ( v11 )
    {
      if ( v11 == 10 )
      {
        v17 = 0;
      }
      else if ( (at<u16>(a3, 28) & 0x2000) != 0 )
      {
        v17 = 1;
      }
      else
      {
        result = ((s32)(result - mem<u32>(v9 + 324))) / 2;
        if ( result >= -25 )
        {
          if ( result > 25 )
            result = 25;
        }
        else
        {
          result = -25;
        }
        v18 = result + 10 * (10 - v11);
        v17 = false;
        if ( v18 > 0 )
        {
          result = game_rand();
          if ( v18 >= result % 101 )
            v17 = true;
        }
      }
    }
    else
    {
      v17 = 1;
    }
    if ( v17 )
    {
      v19 = at<u32>(a3, 8);
      v20 = G<s32>(0x805ABDF8) + v8;
      v21 = -v19;
      mem<u16>(v20 + 528) = P(mem<u16>(G<s32>(0x805ABDF8) + v8 + 528) - v19);
      if ( mem<s16>(v20 + 528) < 50 )
        mem<u16>(v20 + 528) = 50;
      if ( mem<s16>(v20 + 528) > 150 )
        mem<u16>(v20 + 528) = 150;
      v22 = mem<s16>(v20 + 528);
      if ( v22 == 50 )
      {
        result = b_damage_mess_entry(a2, 15, -1000, 0);
      }
      else if ( v22 == 150 )
      {
        result = b_damage_mess_entry(a2, 15, 1000, 0);
      }
      else
      {
        result = b_damage_mess_entry(a2, 15, v21, 0);
      }
      if ( v21 >= 0 )
        Se_On(0, 135, 0);
      if ( a2 < 3 && v21 < 0 )
      {
        result = b_max_counter_check(++mem<s32>(gc<u8>(0x804A38E0)));
        mem<s32>(gc<u8>(0x804A38E0)) = P(result);
        if ( result >= 30 )
          flag_on(1314);
      }
    }
    else
    {
      v10 = 1;
    }
  }
  if ( v10 && mem<u32>(a4) == -1 )
    return b_damage_mess_entry(a2, 14, 0, 0);
  return result;
}

// 800EF1C8 b_we_drain_check__FiiP14BTL_SKILL_DATAP16BTL_JUDGMENT_TBL
s32 b_we_drain_check(s32 a1, s32 a2, u8* a3, u8* a4) {
    s32 v7 = 0;
    s32 result = 0;
    u32* v9 = nullptr;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;

  v7 = 43896 * a2;
  result = G<s32>(0x805ABDF8) + 43896 * a1;
  v9 = P((u32*)(G<s32>(0x805ABDF8) + 43896 * a2));
  v10 = at<s16>(a4, 40) != 0;
  if ( !at<u16>(a4, 40) )
  {
    v11 = mem<u32>(v9 + (118));
    if ( a2 >= 3 )
      goto LABEL_28;
    result = mem<u32>(result + 324);
    if ( v11 )
    {
      if ( v11 == 10 )
      {
        v12 = 0;
      }
      else if ( (at<u16>(a3, 28) & 0x2000) != 0 )
      {
        v12 = 1;
      }
      else
      {
        result = ((s32)(result - mem<u32>(v9 + (81)))) / 2;
        if ( result >= -25 )
        {
          if ( result > 25 )
            result = 25;
        }
        else
        {
          result = -25;
        }
        v13 = result + 10 * (10 - v11);
        v12 = false;
        if ( v13 > 0 )
        {
          result = game_rand();
          if ( v13 >= result % 101 )
            v12 = true;
        }
      }
    }
    else
    {
      v12 = 1;
    }
    if ( v12 )
    {
      v14 = G<s32>(0x805ABDF8) + v7;
      result = (u32)((u64)(1374389535LL * mem<u32>(v9 + (10706)) * at<u32>(a3, 8)) >> 32) >> 31;
      v15 = (s32)(mem<u32>(v9 + (10706)) * at<u32>(a3, 8)) / 100;
      if ( v15 )
      {
        mem<u32>(v14 + 42824) -= v15;
        if ( mem<s32>(v14 + 42824) < 0 )
          mem<u32>(v14 + 42824) = 0;
        if ( mem<s32>(v14 + 42824) > 100 )
          mem<u32>(v14 + 42824) = 100;
        if ( v15 < 0 && mem<u32>(v14 + 42824) == 100 )
          result = b_damage_mess_entry(a2, 13, 0, 0);
        else
          result = b_damage_mess_entry(a2, 12, v15, 0);
      }
      at<u16>(a4, 20) = 1;
    }
    else
    {
LABEL_28:
      v10 = 1;
    }
  }
  if ( v10 && mem<u32>(a4) == -1 )
    return b_damage_mess_entry(a2, 14, 0, 0);
  return result;
}

// 800EF3F0 b_le_drain_check__FiiP14BTL_SKILL_DATAP16BTL_JUDGMENT_TBL
s32 b_le_drain_check(s32 a1, s32 a2, u8* a3, u8* a4) {
    s32 result = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;

  result = G<s32>(0x805ABDF8) + 43896 * a1;
  v8 = G<s32>(0x805ABDF8) + 43896 * a2;
  v9 = at<s16>(a4, 40) != 0;
  if ( !at<u16>(a4, 40) )
  {
    v10 = mem<u32>(v8 + 468);
    result = mem<u32>(result + 324);
    if ( v10 )
    {
      if ( v10 == 10 )
      {
        v11 = 0;
      }
      else if ( (at<u16>(a3, 28) & 0x2000) != 0 )
      {
        v11 = 1;
      }
      else
      {
        result = ((s32)(result - mem<u32>(v8 + 324))) / 2;
        if ( result >= -25 )
        {
          if ( result > 25 )
            result = 25;
        }
        else
        {
          result = -25;
        }
        v12 = result + 10 * (10 - v10);
        v11 = false;
        if ( v12 > 0 )
        {
          result = game_rand();
          if ( v12 >= result % 101 )
            v11 = true;
        }
      }
    }
    else
    {
      v11 = 1;
    }
    if ( v11 )
    {
      at<u32>(a4, 48) = P((s32)(mem<u32>(v8 + 336) * at<u32>(a3, 8)) / 100);
      btl_damage(a2, at<u32>(a4, 48), 0, 3);
      at<u16>(a4, 18) = 1;
      result = make_efc( 0, P(v8 + 156), 0, P(v8 + 42600), 0, (f32)(mem<f32>(v8 + 72) + mem<f32>(v8 + 84)), (f32)(mem<f32>(v8 + 76) + mem<f32>(v8 + 88)), (f32)(mem<f32>(v8 + 80) + mem<f32>(v8 + 92)), 1.0f);
    }
    else
    {
      v9 = 1;
    }
  }
  if ( v9 && mem<u32>(a4) == -1 )
    return b_damage_mess_entry(a2, 14, 0, 0);
  return result;
}

// 800EF5CC b_virus_check__FiiP16BTL_JUDGMENT_TBLP14BTL_SKILL_DATA
s32 b_virus_check(s32 a1, s32 a2, u8* a3, u8* a4) {
    alignas(8) u8 frame_[48] = {};  // original stack layout
    u32 (&v23)[4] = *reinterpret_cast<u32 (*)[4]>(frame_ + 8);
    s32 v4 = 0;
    s32 result = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32* v15 = nullptr;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;
    f64 v22 = 0;

  result = 43896 * a1;
  v8 = G<s32>(0x805ABDF8) + result;
  v9 = G<s32>(0x805ABDF8) + 43896 * a2;
  v10 = at<s16>(a3, 40) != 0;
  if ( (mem<u32>(v9 + 552) & 1) != 0 )
    v10 = 1;
  if ( v10 )
    goto LABEL_44;
  v11 = mem<u32>(v9 + 444);
  v12 = mem<s16>(v9 + 518);
  v13 = mem<s16>(v9 + 520);
  v14 = mem<s16>(v9 + 522);
  v23[0] = mem<s16>(v9 + 516);
  v23[1] = v12;
  v23[2] = v13;
  v23[3] = v14;
  if ( v11 == 10 )
    goto LABEL_27;
  v15 = P(v23);
  v16 = 0;
  v17 = 2;
  while ( 1 )
  {
    v18 = mem<s32>(v15);
    if ( mem<s32>(v15) == 62 )
    {
LABEL_13:
      v11 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v18 + 6));
      if ( v11 > 9 )
        v11 = 9;
      goto LABEL_16;
    }
    if ( mem<s32>(v15) >= 62 )
    {
      if ( v18 < 64 )
      {
LABEL_15:
        v11 = 10;
        goto LABEL_27;
      }
    }
    else
    {
      if ( v18 == 51 )
        goto LABEL_15;
      if ( v18 == 50 )
        goto LABEL_13;
    }
LABEL_16:
    v19 = mem<s32>(v15 + (1));
    if ( v19 == 62 )
      goto LABEL_23;
    if ( v19 >= 62 )
      break;
    if ( v19 == 51 )
      goto LABEL_25;
    if ( v19 == 50 )
    {
LABEL_23:
      v11 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v19 + 6));
      if ( v11 > 9 )
        v11 = 9;
    }
LABEL_26:
    v15 += 2;
    ++v16;
    if ( !--v17 )
      goto LABEL_27;
  }
  if ( v19 >= 64 )
    goto LABEL_26;
LABEL_25:
  v11 = 10;
LABEL_27:
  result = mem<u32>(v8 + 324);
  v4 = v11;
  if ( v11 )
  {
    if ( v11 == 10 )
    {
      v20 = 0;
    }
    else if ( (at<u16>(a4, 28) & 0x2000) != 0 )
    {
      v20 = 1;
    }
    else
    {
      result = ((s32)(result - mem<u32>(v9 + 324))) / 2;
      if ( result >= -25 )
      {
        if ( result > 25 )
          result = 25;
      }
      else
      {
        result = -25;
      }
      v21 = result + 10 * (10 - v11);
      v20 = false;
      if ( v21 > 0 )
      {
        result = game_rand();
        if ( v21 >= result % 101 )
          v20 = true;
      }
    }
  }
  else
  {
    v20 = 1;
  }
  if ( v20 )
  {
    v22 = 1.0f;
    at<u16>(a3, 16) |= 0x80u;
    mem<u32>(v9 + 552) |= 1u;
    make_efc( 436, P(v9 + 156), 0, P(v9 + 42600), 0, (f32)(mem<f32>(v9 + 72) + mem<f32>(v9 + 84)), (f32)(mem<f32>(v9 + 76) + mem<f32>(v9 + 88)), (f32)(mem<f32>(v9 + 80) + mem<f32>(v9 + 92)), v22);
    Se_On(0, 31, 0);
  }
  else
  {
    v10 = 1;
  }
LABEL_44:
  if ( v10 )
  {
    if ( v4 == 10 || at<u16>(a3, 40) )
    {
      return b_damage_mess_entry(a2, 2, 0, 0);
    }
    else if ( mem<u32>(a3) == -1 )
    {
      return b_damage_mess_entry(a2, 14, 0, 0);
    }
  }
  return result;
}

// 800EF8D8 b_blind_check__FiiP16BTL_JUDGMENT_TBLP14BTL_SKILL_DATA
s32 b_blind_check(s32 a1, s32 a2, u8* a3, u8* a4) {
    alignas(8) u8 frame_[48] = {};  // original stack layout
    u32 (&v23)[4] = *reinterpret_cast<u32 (*)[4]>(frame_ + 8);
    s32 v4 = 0;
    s32 result = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32* v15 = nullptr;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;
    f64 v22 = 0;

  result = 43896 * a1;
  v8 = G<s32>(0x805ABDF8) + result;
  v9 = G<s32>(0x805ABDF8) + 43896 * a2;
  v10 = at<s16>(a3, 40) != 0;
  if ( (mem<u32>(v9 + 552) & 8) != 0 )
    v10 = 1;
  if ( v10 )
    goto LABEL_44;
  v11 = mem<u32>(v9 + 460);
  v12 = mem<s16>(v9 + 518);
  v13 = mem<s16>(v9 + 520);
  v14 = mem<s16>(v9 + 522);
  v23[0] = mem<s16>(v9 + 516);
  v23[1] = v12;
  v23[2] = v13;
  v23[3] = v14;
  if ( v11 == 10 )
    goto LABEL_27;
  v15 = P(v23);
  v16 = 0;
  v17 = 2;
  while ( 1 )
  {
    v18 = mem<s32>(v15);
    if ( mem<s32>(v15) == 62 )
    {
LABEL_13:
      v11 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v18 + 6));
      if ( v11 > 9 )
        v11 = 9;
      goto LABEL_16;
    }
    if ( mem<s32>(v15) >= 62 )
    {
      if ( v18 < 64 )
      {
LABEL_15:
        v11 = 10;
        goto LABEL_27;
      }
    }
    else
    {
      if ( v18 == 59 )
        goto LABEL_15;
      if ( v18 == 58 )
        goto LABEL_13;
    }
LABEL_16:
    v19 = mem<s32>(v15 + (1));
    if ( v19 == 62 )
      goto LABEL_23;
    if ( v19 >= 62 )
      break;
    if ( v19 == 59 )
      goto LABEL_25;
    if ( v19 == 58 )
    {
LABEL_23:
      v11 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v19 + 6));
      if ( v11 > 9 )
        v11 = 9;
    }
LABEL_26:
    v15 += 2;
    ++v16;
    if ( !--v17 )
      goto LABEL_27;
  }
  if ( v19 >= 64 )
    goto LABEL_26;
LABEL_25:
  v11 = 10;
LABEL_27:
  result = mem<u32>(v8 + 324);
  v4 = v11;
  if ( v11 )
  {
    if ( v11 == 10 )
    {
      v20 = 0;
    }
    else if ( (at<u16>(a4, 28) & 0x2000) != 0 )
    {
      v20 = 1;
    }
    else
    {
      result = ((s32)(result - mem<u32>(v9 + 324))) / 2;
      if ( result >= -25 )
      {
        if ( result > 25 )
          result = 25;
      }
      else
      {
        result = -25;
      }
      v21 = result + 10 * (10 - v11);
      v20 = false;
      if ( v21 > 0 )
      {
        result = game_rand();
        if ( v21 >= result % 101 )
          v20 = true;
      }
    }
  }
  else
  {
    v20 = 1;
  }
  if ( v20 )
  {
    v22 = 1.0f;
    at<u16>(a3, 16) |= 0x10u;
    mem<u32>(v9 + 552) |= 8u;
    make_efc( 435, P(v9 + 156), 0, P(v9 + 42600), 0, (f32)(mem<f32>(v9 + 72) + mem<f32>(v9 + 84)), (f32)(mem<f32>(v9 + 76) + mem<f32>(v9 + 88)), (f32)(mem<f32>(v9 + 80) + mem<f32>(v9 + 92)), v22);
    Se_On(0, 31, 0);
  }
  else
  {
    v10 = 1;
  }
LABEL_44:
  if ( v10 )
  {
    if ( v4 == 10 || at<u16>(a3, 40) )
    {
      return b_damage_mess_entry(a2, 2, 0, 0);
    }
    else if ( mem<u32>(a3) == -1 )
    {
      return b_damage_mess_entry(a2, 14, 0, 0);
    }
  }
  return result;
}

// 800EFBE4 b_bousou_check__FiiP16BTL_JUDGMENT_TBLP14BTL_SKILL_DATA
s32 b_bousou_check(s32 a1, s32 a2, u8* a3, u8* a4) {
    alignas(8) u8 frame_[48] = {};  // original stack layout
    u32 (&v23)[4] = *reinterpret_cast<u32 (*)[4]>(frame_ + 8);
    s32 v4 = 0;
    s32 result = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32* v15 = nullptr;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;
    f64 v22 = 0;

  result = 43896 * a1;
  v8 = G<s32>(0x805ABDF8) + result;
  v9 = G<s32>(0x805ABDF8) + 43896 * a2;
  v10 = at<s16>(a3, 40) != 0;
  if ( (mem<u32>(v9 + 552) & 0x16) != 0 )
    v10 = 1;
  if ( v10 )
    goto LABEL_44;
  v11 = mem<u32>(v9 + 456);
  v12 = mem<s16>(v9 + 518);
  v13 = mem<s16>(v9 + 520);
  v14 = mem<s16>(v9 + 522);
  v23[0] = mem<s16>(v9 + 516);
  v23[1] = v12;
  v23[2] = v13;
  v23[3] = v14;
  if ( v11 == 10 )
    goto LABEL_27;
  v15 = P(v23);
  v16 = 0;
  v17 = 2;
  while ( 1 )
  {
    v18 = mem<s32>(v15);
    if ( mem<s32>(v15) == 62 )
    {
LABEL_13:
      v11 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v18 + 6));
      if ( v11 > 9 )
        v11 = 9;
      goto LABEL_16;
    }
    if ( mem<s32>(v15) >= 62 )
    {
      if ( v18 < 64 )
      {
LABEL_15:
        v11 = 10;
        goto LABEL_27;
      }
    }
    else
    {
      if ( v18 == 57 )
        goto LABEL_15;
      if ( v18 == 56 )
        goto LABEL_13;
    }
LABEL_16:
    v19 = mem<s32>(v15 + (1));
    if ( v19 == 62 )
      goto LABEL_23;
    if ( v19 >= 62 )
      break;
    if ( v19 == 57 )
      goto LABEL_25;
    if ( v19 == 56 )
    {
LABEL_23:
      v11 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v19 + 6));
      if ( v11 > 9 )
        v11 = 9;
    }
LABEL_26:
    v15 += 2;
    ++v16;
    if ( !--v17 )
      goto LABEL_27;
  }
  if ( v19 >= 64 )
    goto LABEL_26;
LABEL_25:
  v11 = 10;
LABEL_27:
  result = mem<u32>(v8 + 324);
  v4 = v11;
  if ( v11 )
  {
    if ( v11 == 10 )
    {
      v20 = 0;
    }
    else if ( (at<u16>(a4, 28) & 0x2000) != 0 )
    {
      v20 = 1;
    }
    else
    {
      result = ((s32)(result - mem<u32>(v9 + 324))) / 2;
      if ( result >= -25 )
      {
        if ( result > 25 )
          result = 25;
      }
      else
      {
        result = -25;
      }
      v21 = result + 10 * (10 - v11);
      v20 = false;
      if ( v21 > 0 )
      {
        result = game_rand();
        if ( v21 >= result % 101 )
          v20 = true;
      }
    }
  }
  else
  {
    v20 = 1;
  }
  if ( v20 )
  {
    v22 = 1.0f;
    at<u16>(a3, 16) |= 8u;
    mem<u32>(v9 + 552) |= 0x10u;
    mem<u32>(v9 + 564) = 8;
    make_efc( 176, P(v9 + 156), 0, P(v9 + 42600), 0, (f32)(mem<f32>(v9 + 72) + mem<f32>(v9 + 84)), (f32)(mem<f32>(v9 + 76) + mem<f32>(v9 + 88)), (f32)(mem<f32>(v9 + 80) + mem<f32>(v9 + 92)), v22);
    result = b_stream_start(589);
  }
  else
  {
    v10 = 1;
  }
LABEL_44:
  if ( v10 )
  {
    if ( v4 == 10 || at<u16>(a3, 40) )
    {
      return b_damage_mess_entry(a2, 2, 0, 0);
    }
    else if ( mem<u32>(a3) == -1 )
    {
      return b_damage_mess_entry(a2, 14, 0, 0);
    }
  }
  return result;
}

// 800EFEF0 b_bind_check__FiiP16BTL_JUDGMENT_TBLP14BTL_SKILL_DATA
s32 b_bind_check(s32 a1, s32 a2, u8* a3, u8* a4) {
    alignas(8) u8 frame_[48] = {};  // original stack layout
    u32 (&v22)[4] = *reinterpret_cast<u32 (*)[4]>(frame_ + 8);
    s32 v4 = 0;
    s32 result = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32* v15 = nullptr;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;

  result = 43896 * a1;
  v8 = G<s32>(0x805ABDF8) + result;
  v9 = G<s32>(0x805ABDF8) + 43896 * a2;
  v10 = at<s16>(a3, 40) != 0;
  if ( (mem<u32>(v9 + 552) & 6) != 0 )
    v10 = 1;
  if ( v10 )
    goto LABEL_44;
  v11 = mem<u32>(v9 + 448);
  v12 = mem<s16>(v9 + 518);
  v13 = mem<s16>(v9 + 520);
  v14 = mem<s16>(v9 + 522);
  v22[0] = mem<s16>(v9 + 516);
  v22[1] = v12;
  v22[2] = v13;
  v22[3] = v14;
  if ( v11 == 10 )
    goto LABEL_27;
  v15 = P(v22);
  v16 = 0;
  v17 = 2;
  while ( 1 )
  {
    v18 = mem<s32>(v15);
    if ( mem<s32>(v15) == 62 )
    {
LABEL_13:
      v11 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v18 + 6));
      if ( v11 > 9 )
        v11 = 9;
      goto LABEL_16;
    }
    if ( mem<s32>(v15) >= 62 )
    {
      if ( v18 < 64 )
      {
LABEL_15:
        v11 = 10;
        goto LABEL_27;
      }
    }
    else
    {
      if ( v18 == 53 )
        goto LABEL_15;
      if ( v18 == 52 )
        goto LABEL_13;
    }
LABEL_16:
    v19 = mem<s32>(v15 + (1));
    if ( v19 == 62 )
      goto LABEL_23;
    if ( v19 >= 62 )
      break;
    if ( v19 == 53 )
      goto LABEL_25;
    if ( v19 == 52 )
    {
LABEL_23:
      v11 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v19 + 6));
      if ( v11 > 9 )
        v11 = 9;
    }
LABEL_26:
    v15 += 2;
    ++v16;
    if ( !--v17 )
      goto LABEL_27;
  }
  if ( v19 >= 64 )
    goto LABEL_26;
LABEL_25:
  v11 = 10;
LABEL_27:
  result = mem<u32>(v8 + 324);
  v4 = v11;
  if ( v11 )
  {
    if ( v11 == 10 )
    {
      v20 = 0;
    }
    else if ( (at<u16>(a4, 28) & 0x2000) != 0 )
    {
      v20 = 1;
    }
    else
    {
      result = ((s32)(result - mem<u32>(v9 + 324))) / 2;
      if ( result >= -25 )
      {
        if ( result > 25 )
          result = 25;
      }
      else
      {
        result = -25;
      }
      v21 = result + 10 * (10 - v11);
      v20 = false;
      if ( v21 > 0 )
      {
        result = game_rand();
        if ( v21 >= result % 101 )
          v20 = true;
      }
    }
  }
  else
  {
    v20 = 1;
  }
  if ( v20 )
  {
    at<u16>(a3, 16) |= 0x40u;
    mem<u32>(v9 + 552) &= ~0x10u;
    mem<u32>(v9 + 552) |= 2u;
    b_speed_reel_cheange_req();
    mem<u32>(v9 + 560) = 8;
    Se_On(0, 32, 0);
  }
  else
  {
    v10 = 1;
  }
LABEL_44:
  if ( v10 )
  {
    if ( v4 == 10 || at<u16>(a3, 40) )
    {
      return b_damage_mess_entry(a2, 2, 0, 0);
    }
    else if ( mem<u32>(a3) == -1 )
    {
      return b_damage_mess_entry(a2, 14, 0, 0);
    }
  }
  return result;
}

// 800F01D0 b_ice_check__FiiP16BTL_JUDGMENT_TBLP14BTL_SKILL_DATA
s32 b_ice_check(s32 a1, s32 a2, u8* a3, u8* a4) {
    alignas(8) u8 frame_[48] = {};  // original stack layout
    u32 (&v22)[4] = *reinterpret_cast<u32 (*)[4]>(frame_ + 8);
    s32 v4 = 0;
    s32 result = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32* v15 = nullptr;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;

  result = 43896 * a1;
  v8 = G<s32>(0x805ABDF8) + result;
  v9 = G<s32>(0x805ABDF8) + 43896 * a2;
  v10 = at<s16>(a3, 40) != 0;
  if ( (mem<u32>(v9 + 552) & 4) != 0 )
    v10 = 1;
  if ( v10 )
    goto LABEL_44;
  v11 = mem<u32>(v9 + 452);
  v12 = mem<s16>(v9 + 518);
  v13 = mem<s16>(v9 + 520);
  v14 = mem<s16>(v9 + 522);
  v22[0] = mem<s16>(v9 + 516);
  v22[1] = v12;
  v22[2] = v13;
  v22[3] = v14;
  if ( v11 == 10 )
    goto LABEL_27;
  v15 = P(v22);
  v16 = 0;
  v17 = 2;
  while ( 1 )
  {
    v18 = mem<s32>(v15);
    if ( mem<s32>(v15) == 62 )
    {
LABEL_13:
      v11 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v18 + 6));
      if ( v11 > 9 )
        v11 = 9;
      goto LABEL_16;
    }
    if ( mem<s32>(v15) >= 62 )
    {
      if ( v18 < 64 )
      {
LABEL_15:
        v11 = 10;
        goto LABEL_27;
      }
    }
    else
    {
      if ( v18 == 55 )
        goto LABEL_15;
      if ( v18 == 54 )
        goto LABEL_13;
    }
LABEL_16:
    v19 = mem<s32>(v15 + (1));
    if ( v19 == 62 )
      goto LABEL_23;
    if ( v19 >= 62 )
      break;
    if ( v19 == 55 )
      goto LABEL_25;
    if ( v19 == 54 )
    {
LABEL_23:
      v11 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v19 + 6));
      if ( v11 > 9 )
        v11 = 9;
    }
LABEL_26:
    v15 += 2;
    ++v16;
    if ( !--v17 )
      goto LABEL_27;
  }
  if ( v19 >= 64 )
    goto LABEL_26;
LABEL_25:
  v11 = 10;
LABEL_27:
  result = mem<u32>(v8 + 324);
  v4 = v11;
  if ( v11 )
  {
    if ( v11 == 10 )
    {
      v20 = 0;
    }
    else if ( (at<u16>(a4, 28) & 0x2000) != 0 )
    {
      v20 = 1;
    }
    else
    {
      result = ((s32)(result - mem<u32>(v9 + 324))) / 2;
      if ( result >= -25 )
      {
        if ( result > 25 )
          result = 25;
      }
      else
      {
        result = -25;
      }
      v21 = result + 10 * (10 - v11);
      v20 = false;
      if ( v21 > 0 )
      {
        result = game_rand();
        if ( v21 >= result % 101 )
          v20 = true;
      }
    }
  }
  else
  {
    v20 = 1;
  }
  if ( v20 )
  {
    at<u16>(a3, 16) |= 0x20u;
    mem<u32>(v9 + 552) &= 0xFFFFFFED;
    mem<u32>(v9 + 552) |= 4u;
    mem<u32>(v9 + 556) = 8;
    Se_On(0, 33, 0);
  }
  else
  {
    v10 = 1;
  }
LABEL_44:
  if ( v10 )
  {
    if ( v4 == 10 || at<u16>(a3, 40) )
    {
      return b_damage_mess_entry(a2, 2, 0, 0);
    }
    else if ( mem<u32>(a3) == -1 )
    {
      return b_damage_mess_entry(a2, 14, 0, 0);
    }
  }
  return result;
}

// 800F04B0 b_get_speed__FP11BTL_FIGHTER
s32 b_get_speed(u8* a1) {
    s32 v1 = 0;
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;

  v1 = at<s16>(a1, 516);
  v2 = at<s16>(a1, 518);
  v3 = at<s16>(a1, 522);
  v4 = at<s16>(a1, 520);
  v5 = at<u32>(a1, 368) + mem<s16>((u32)((gc<u8>(0x80345508))) + 2 * (22 * at<u32>(a1, 508) + 16));
  if ( v1 >= 0 )
    v5 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v1 + 18));
  if ( v2 >= 0 )
    v5 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v2 + 18));
  if ( v4 >= 0 )
    v5 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v4 + 18));
  if ( v3 >= 0 )
    v5 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v3 + 18));
  if ( v5 < 0 )  // port: no speed below 0 (New Game+, weapon stats)
    v5 = 0;
  if ( v5 > 200 )
    v5 = 200;
  v6 = v5 * at<s16>(a1, 534) / 100;
  v7 = (at<u32>(a1, 536) & 1) != 0 && at<u32>(a1, 540) != 0;
  if ( v7 >= 1 )
    v6 = 150 * v6 / 100;
  if ( v6 >= 200 )
    return 200;
  return v6;
}

// 800F060C b_barrier_check__FP11BTL_FIGHTERP14BTL_SKILL_DATA
s32 b_barrier_check(u8* a1, u8* a2) {
    s16 v3 = 0;
    s32 v4 = 0;
    u8* v5 = nullptr;
    s32 v6 = 0;

  if ( (at<u16>(a2, 28) & 0x4000) != 0 )
    return 0;
  if ( at<u32>(a1, 580) )
    return 1;
  v3 = at<u16>(a2, 22);
  if ( (v3 & 0x10) != 0 )
  {
    v4 = at<u32>(a1, 396);
  }
  else if ( (v3 & 0x20) != 0 )
  {
    v4 = at<u32>(a1, 400);
  }
  else if ( (v3 & 0x40) != 0 )
  {
    v4 = at<u32>(a1, 404);
  }
  else
  {
    v4 = at<u32>(a1, 408);
  }
  if ( at<u16>(a1, 516) == 71 )
    v4 += mem<s32>(gc<u8>(0x80325C68));
  if ( at<u16>(a1, 518) == 71 )
    v4 += mem<s32>(gc<u8>(0x80325C68));
  v5 = P(a1 + 4);
  if ( at<u16>(v5, 516) == 71 )
    v4 += mem<s32>(gc<u8>(0x80325C68));
  if ( at<u16>(v5, 518) == 71 )
    v4 += mem<s32>(gc<u8>(0x80325C68));
  if ( !v4 )
    return 0;
  v6 = game_rand();
  return ((u32)(v6 % 100 + 1) >> 31) + (v4 >= (u32)(v6 % 100 + 1)) + (v4 >> 31);
}

// 800F0728 b_get_power__FP11BTL_FIGHTERP17_BTL_JUDGMENT_REQ
s32 b_get_power(u8* a1, u8* a2) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    u32 v12 = 0;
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
    s32 v24 = 0;
    s32 v25 = 0;
    s32 v26 = 0;

  v2 = at<s16>(a1, 516);
  v3 = at<u32>(a1, 356) + mem<s16>((u32)((gc<u8>(0x80345508))) + 2 * (22 * at<u32>(a1, 508) + 13));
  v24 = at<s16>(a1, 518);
  v25 = at<s16>(a1, 520);
  v26 = at<s16>(a1, 522);
  if ( v2 >= 0 )
    v3 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v2 + 15));
  if ( v24 >= 0 )
    v3 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v24 + 15));
  if ( v25 >= 0 )
    v3 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v25 + 15));
  if ( v26 >= 0 )
    v3 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v26 + 15));
  if ( v3 > 999 )
    v3 = 999;
  v4 = v3;
  if ( !at<u16>(a2, 54) && at<u16>(a2, 56) == 26 )
  {
    if ( (at<u32>(a1, 552) & 4) != 0 )
    {
      v5 = 0;
    }
    else
    {
      v6 = at<s16>(a1, 516);
      v7 = at<s16>(a1, 518);
      v8 = at<s16>(a1, 520);
      v9 = at<s16>(a1, 522);
      v10 = at<u32>(a1, 360) + mem<s16>((u32)((gc<u8>(0x80345508))) + 2 * (22 * at<u32>(a1, 508) + 14));
      if ( v6 >= 0 )
        v10 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v6 + 16));
      if ( v7 >= 0 )
        v10 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v7 + 16));
      if ( v8 >= 0 )
        v10 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v8 + 16));
      if ( v9 >= 0 )
        v10 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v9 + 16));
      if ( v10 > 999 )
        v10 = 999;
      v5 = v10 * at<s16>(a1, 530) / 100;
      v11 = (at<u32>(a1, 536) & 1) != 0 && at<u32>(a1, 540) != 0;
      if ( v11 >= 1 )
      {
        v12 = (s32)((u64)(206158430250LL * v5) >> 32) >> 5;
        v5 = v12 + (v12 >> 31);
      }
      if ( v5 > 2000 )
        v5 = 2000;
    }
    if ( (at<u32>(a1, 552) & 4) != 0 )
    {
      v13 = 0;
    }
    else
    {
      v14 = at<s16>(a1, 516);
      v15 = at<s16>(a1, 518);
      v16 = at<s16>(a1, 520);
      v17 = at<s16>(a1, 522);
      v18 = at<u32>(a1, 364) + mem<s16>((u32)((gc<u8>(0x80345508))) + 2 * (22 * at<u32>(a1, 508) + 15));
      if ( v14 >= 0 )
        v18 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v14 + 17));
      if ( v15 >= 0 )
        v18 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v15 + 17));
      if ( v16 >= 0 )
        v18 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v16 + 17));
      if ( v17 >= 0 )
        v18 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v17 + 17));
      if ( v18 > 999 )
        v18 = 999;
      v13 = v18 * at<s16>(a1, 532) / 100;
      v19 = (at<u32>(a1, 536) & 1) != 0 && at<u32>(a1, 540) != 0;
      if ( v19 >= 1 )
        v13 = 150 * v13 / 100;
      if ( v13 > 2000 )
        v13 = 2000;
    }
    v4 += (v5 + v13) / 2;
  }
  v20 = v4 * at<s16>(a1, 528) / 100;
  v21 = (at<u32>(a1, 536) & 1) != 0 && at<u32>(a1, 540) != 0;
  if ( v21 >= 1 )
    v20 = 150 * v20 / 100;
  v22 = at<u32>(a1, 544);
  if ( v22 )
  {
    if ( v22 == 1 )
    {
      v20 += v20 / 2;
    }
    else if ( v22 == 2 )
    {
      v20 *= 2;
    }
  }
  if ( v20 > 2000 )
    return 2000;
  return v20;
}

// 800F0BF4 b_get_speed_wfm__FP8B_STATUSiiiii
s32 b_get_speed_wfm(u8* a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6) {
    s32 result = 0;

  result = at<u32>(a1, 44) + mem<s16>((gc<u8>(0x80345508)) + 2 * (22 * a2 + 16));
  if ( a3 >= 0 )
    result += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * a3 + 18));
  if ( a4 >= 0 )
    result += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * a4 + 18));
  if ( a5 >= 0 )
    result += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * a5 + 18));
  if ( a6 >= 0 )
    result += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * a6 + 18));
  if ( result < 0 )  // port: no speed below 0 (New Game+, weapon stats)
    return 0;
  if ( result > 200 )
    return 200;
  return result;
}

// 800F0C88 b_get_shield_wfm__FP8B_STATUSiiiii
s32 b_get_shield_wfm(u8* a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6) {
    s32 result = 0;

  result = at<u32>(a1, 40) + mem<s16>((gc<u8>(0x80345508)) + 2 * (22 * a2 + 15));
  if ( a3 >= 0 )
    result += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * a3 + 17));
  if ( a4 >= 0 )
    result += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * a4 + 17));
  if ( a5 >= 0 )
    result += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * a5 + 17));
  if ( a6 >= 0 )
    result += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * a6 + 17));
  if ( result > 999 )
    return 999;
  return result;
}

// 800F0D1C b_get_armor_wfm__FP8B_STATUSiiiii
s32 b_get_armor_wfm(u8* a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6) {
    s32 result = 0;

  result = at<u32>(a1, 36) + mem<s16>((gc<u8>(0x80345508)) + 2 * (22 * a2 + 14));
  if ( a3 >= 0 )
    result += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * a3 + 16));
  if ( a4 >= 0 )
    result += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * a4 + 16));
  if ( a5 >= 0 )
    result += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * a5 + 16));
  if ( a6 >= 0 )
    result += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * a6 + 16));
  if ( result > 999 )
    return 999;
  return result;
}

// 800F0DB0 b_get_power_wfm__FP8B_STATUSiiiii
s32 b_get_power_wfm(u8* a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6) {
    s32 result = 0;

  result = at<u32>(a1, 32) + mem<s16>((gc<u8>(0x80345508)) + 2 * (22 * a2 + 13));
  if ( a3 >= 0 )
    result += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * a3 + 15));
  if ( a4 >= 0 )
    result += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * a4 + 15));
  if ( a5 >= 0 )
    result += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * a5 + 15));
  if ( a6 >= 0 )
    result += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * a6 + 15));
  if ( result > 999 )
    return 999;
  return result;
}

// 800F0E44 b_get_armor__FP11BTL_FIGHTER
s32 b_get_armor(u8* a1) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;

  if ( (at<u32>(a1, 552) & 4) != 0 )
    return 0;
  v2 = at<s16>(a1, 516);
  v3 = at<s16>(a1, 518);
  v4 = at<s16>(a1, 522);
  v5 = at<s16>(a1, 520);
  v6 = at<u32>(a1, 360) + mem<s16>((u32)((gc<u8>(0x80345508))) + 2 * (22 * at<u32>(a1, 508) + 14));
  if ( v2 >= 0 )
    v6 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v2 + 16));
  if ( v3 >= 0 )
    v6 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v3 + 16));
  if ( v5 >= 0 )
    v6 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v5 + 16));
  if ( v4 >= 0 )
    v6 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v4 + 16));
  if ( v6 > 999 )
    v6 = 999;
  v7 = v6 * at<s16>(a1, 530) / 100;
  v8 = (at<u32>(a1, 536) & 1) != 0 && at<u32>(a1, 540) != 0;
  if ( v8 >= 1 )
    v7 = 150 * v7 / 100;
  if ( v7 > 2000 )
    return 2000;
  return v7;
}

// 800F0FB4 b_get_shield__FP11BTL_FIGHTER
s32 b_get_shield(u8* a1) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;

  if ( (at<u32>(a1, 552) & 4) != 0 )
    return 0;
  v2 = at<s16>(a1, 516);
  v3 = at<s16>(a1, 518);
  v4 = at<s16>(a1, 522);
  v5 = at<s16>(a1, 520);
  v6 = at<u32>(a1, 364) + mem<s16>((u32)((gc<u8>(0x80345508))) + 2 * (22 * at<u32>(a1, 508) + 15));
  if ( v2 >= 0 )
    v6 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v2 + 17));
  if ( v3 >= 0 )
    v6 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v3 + 17));
  if ( v5 >= 0 )
    v6 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v5 + 17));
  if ( v4 >= 0 )
    v6 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v4 + 17));
  if ( v6 > 999 )
    v6 = 999;
  v7 = v6 * at<s16>(a1, 532) / 100;
  v8 = (at<u32>(a1, 536) & 1) != 0 && at<u32>(a1, 540) != 0;
  if ( v8 >= 1 )
    v7 = 150 * v7 / 100;
  if ( v7 > 2000 )
    return 2000;
  return v7;
}

// 800F1124 btl_hit_calc__FiiP14BTL_SKILL_DATA
s32 btl_hit_calc(s32 a1, s32 a2, u8* a3) {
    s32 v6 = 0;
    s32 v7 = 0;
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
    u32 v24 = 0;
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

  v6 = G<s32>(0x805ABDF8) + 43896 * a1;
  v7 = G<s32>(0x805ABDF8) + 43896 * a2;
  if ( (mem<u32>(v6 + 548) & 2) != 0 )
    return 1;
  v9 = 0;
  if ( (at<u16>(a3, 28) & 0x8000) == 0 )
  {
    if ( a2 < 3 && pl_fm_equip_check(mem<s16>(v7 + 2), 72) && !mem<u16>(v7 + 42816) )
    {
      mem<u16>(v7 + 42816) = 1;
      return 0;
    }
    if ( a1 >= 3 )
    {
      v15 = mem<u32>(v6 + 376);
    }
    else
    {
      v10 = mem<s16>(v6 + 516);
      v11 = mem<u32>(v6 + 376) + mem<s16>((u32)((gc<u8>(0x80345508))) + 2 * (22 * mem<u32>(v6 + 508) + 17));
      if ( (v10 & 0x8000u) == 0 )
        v11 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v10 + 19));
      v12 = mem<s16>(v6 + 518);
      if ( (v12 & 0x8000u) == 0 )
        v11 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v12 + 19));
      v13 = mem<s16>(v6 + 520);
      if ( (v13 & 0x8000u) == 0 )
        v11 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v13 + 19));
      v14 = mem<s16>(v6 + 522);
      if ( (v14 & 0x8000u) == 0 )
        v11 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v14 + 19));
      v15 = v11;
    }
    v16 = v15 + at<s16>(a3, 32);
    if ( (mem<u32>(v6 + 552) & 8) != 0 )
      v16 -= 20;
    v17 = mem<s16>(v6 + 516);
    v18 = mem<s16>(v6 + 518);
    v19 = mem<s16>(v6 + 520);
    v20 = mem<s16>(v6 + 522);
    v21 = mem<u32>(v6 + 368) + mem<s16>(gc<u8>(0x80345528) + 2 * (22 * mem<u32>(v6 + 508)));
    if ( v17 >= 0 )
      v21 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v17 + 18));
    if ( v18 >= 0 )
      v21 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v18 + 18));
    if ( v19 >= 0 )
      v21 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v19 + 18));
    if ( v20 >= 0 )
      v21 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v20 + 18));
    if ( v21 < 0 )  // port: no speed below 0 (New Game+, weapon stats)
      v21 = 0;
    if ( v21 > 200 )
      v21 = 200;
    v22 = v21 * mem<s16>(v6 + 534) / 100;
    v23 = (mem<u32>(v6 + 536) & 1) != 0 && mem<u32>(v6 + 540) != 0;
    if ( v23 >= 1 )
    {
      v24 = (s32)((u64)(206158430250LL * v22) >> 32) >> 5;
      v22 = v24 + (v24 >> 31);
    }
    if ( v22 >= 200 )
      v22 = 200;
    v25 = mem<s16>(v7 + 516);
    v26 = 44 * mem<u32>(v7 + 508);
    v27 = mem<s16>(v7 + 518);
    v28 = mem<s16>(v7 + 520);
    v29 = mem<s16>(v7 + 522);
    v30 = mem<u32>(v7 + 368) + mem<s16>(gc<u8>(0x80345528) + 2 * (v26 / 2u));
    if ( v25 >= 0 )
      v30 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v25 + 18));
    if ( v27 >= 0 )
      v30 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v27 + 18));
    if ( v28 >= 0 )
      v30 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v28 + 18));
    if ( v29 >= 0 )
      v30 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v29 + 18));
    if ( v30 < 0 )  // port: no speed below 0 (New Game+, weapon stats)
      v30 = 0;
    if ( v30 > 200 )
      v30 = 200;
    v31 = v30 * mem<s16>(v7 + 534) / 100;
    v32 = (mem<u32>(v7 + 536) & 1) != 0 && mem<u32>(v7 + 540) != 0;
    if ( v32 >= 1 )
      v31 = 150 * v31 / 100;
    if ( v31 >= 200 )
      v31 = 200;
    if ( v22 )
    {
      v33 = 10 * v31 / v22;
      if ( v33 < 15 )
      {
        if ( v33 <= 13 )
        {
          if ( v33 <= 12 )
          {
            if ( v33 <= 11 )
            {
              if ( v33 <= 10 )
              {
                if ( v33 <= 9 )
                {
                  if ( v33 <= 8 )
                  {
                    if ( v33 <= 7 )
                    {
                      if ( v33 <= 6 )
                      {
                        if ( v33 < 5 )
                          v34 = (u64)(171798691875LL * v16) >> 32;
                        else
                          v34 = (u64)(164926744200LL * v16) >> 32;
                        v16 = (v34 >> 5) + ((u32)v34 >> 31);
                      }
                      else
                      {
                        v16 = 115 * v16 / 100;
                      }
                    }
                    else
                    {
                      v16 = 110 * v16 / 100;
                    }
                  }
                  else
                  {
                    v16 = 105 * v16 / 100;
                  }
                }
                else
                {
                  v16 = 100 * v16 / 100;
                }
              }
              else
              {
                v16 = 100 * v16 / 100;
              }
            }
            else
            {
              v16 = 100 * v16 / 100;
            }
          }
          else
          {
            v16 = 100 * v16 / 100;
          }
        }
        else
        {
          v16 = 100 * v16 / 100;
        }
      }
      else
      {
        v16 = 100 * v16 / 100;
      }
    }
    v35 = at<u16>(a3, 22) & 0xF0;
    if ( a2 >= 3 )
    {
      v47 = mem<u32>(v7 + 568) & 4;
      if ( v47 )
      {
        v48 = 80;
      }
      else if ( mem<u16>(v7 + 236) )
      {
        v48 = 70;
      }
      else
      {
        v48 = 0;
      }
      v37 = v48;
      v46 = ((-v47 | v47) >> 31) & 0x50;
    }
    else
    {
      v36 = mem<s16>(v7 + 516);
      v37 = mem<u32>(v7 + 380) + mem<s16>((char*)(gc<u8>(0x80345508)) + v26 + 38);
      if ( (v36 & 0x8000u) == 0 )
        v37 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v36 + 21));
      v38 = mem<s16>(v7 + 518);
      if ( (v38 & 0x8000u) == 0 )
        v37 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v38 + 21));
      v39 = mem<s16>(v7 + 520);
      if ( (v39 & 0x8000u) == 0 )
        v37 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v39 + 21));
      v40 = mem<s16>(v7 + 522);
      if ( (v40 & 0x8000u) == 0 )
        v37 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v40 + 21));
      v41 = mem<s16>(v7 + 516);
      v42 = mem<u32>(v7 + 384) + mem<s16>((char*)(gc<u8>(0x80345508)) + v26 + 40);
      if ( (v41 & 0x8000u) == 0 )
        v42 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v41 + 22));
      v43 = mem<s16>(v7 + 518);
      if ( (v43 & 0x8000u) == 0 )
        v42 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v43 + 22));
      v44 = mem<s16>(v7 + 520);
      if ( (v44 & 0x8000u) == 0 )
        v42 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v44 + 22));
      v45 = mem<s16>(v7 + 522);
      if ( (v45 & 0x8000u) == 0 )
        v42 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v45 + 22));
      v46 = v42;
    }
    if ( v35 == 64 )
      goto LABEL_112;
    if ( (at<u16>(a3, 22) & 0xF0u) >= 0x40 )
      goto LABEL_111;
    if ( v35 != 32 )
    {
      if ( (at<u16>(a3, 22) & 0xF0u) >= 0x20 || v35 != 16 )
      {
LABEL_111:
        v46 = (v37 + v46) / 2;
        goto LABEL_112;
      }
      v46 = v37;
    }
LABEL_112:
    v49 = v16 - v46;
    if ( (mem<u32>(v7 + 552) & 0xC) != 0 )
      v49 += 50;
    if ( v49 >= game_rand() % 101 )
      return 1;
    return v9;
  }
  return 1;
}

// 800F1930 b_critical_check__FP17_BTL_JUDGMENT_REQ
s32 b_critical_check(u8* a1) {
    s32 v2 = 0;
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

  if ( (g_pad[1].held & 0x200) != 0 )
    return 1;
  v2 = at<s16>(a1, 48);
  v3 = at<s16>(a1, 54);
  v4 = G<s32>(0x805ABDF8) + 43896 * v2;
  if ( v3 == 3 )
  {
    if ( at<u16>(a1, 56) == 216 && at<s16>(a1, 58) == at<s16>(a1, 60) )
      return 1;
  }
  else if ( v3 < 3 && !at<u16>(a1, 54) )
  {
    v5 = at<s16>(a1, 56);
    if ( v5 == 143 )
    {
      if ( at<s16>(a1, 58) == at<s16>(a1, 60) )
        return 1;
    }
    else if ( v5 == 111 && mem<u32>(v4 + 43248) == 100 )
    {
      return 1;
    }
  }
  if ( (at<u16>(a1, 36) & 0x800) != 0 )
    return 0;
  if ( (at<u16>(a1, 36) & 0x1000) != 0 )
    return 1;
  if ( v2 >= 3 )
  {
    if ( (mem<u32>(v4 + 568) & 8) != 0 )
    {
      v8 = 75;
    }
    else
    {
      v12 = at<s16>(a1, 74);
      if ( (u16)v12 )
        v8 = v12;
      else
        v8 = 2;
    }
  }
  else
  {
    v6 = at<s16>(a1, 74);
    if ( !at<u16>(a1, 74) )
      v6 = mem<u32>(v4 + 388);
    v7 = mem<s16>(v4 + 516);
    v8 = v6 + mem<s16>((u32)((gc<u8>(0x80345508))) + 2 * (22 * mem<u32>(v4 + 508) + 18));
    if ( (v7 & 0x8000u) == 0 )
      v8 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v7 + 20));
    v9 = mem<s16>(v4 + 518);
    if ( (v9 & 0x8000u) == 0 )
      v8 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v9 + 20));
    v10 = mem<s16>(v4 + 520);
    if ( (v10 & 0x8000u) == 0 )
      v8 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v10 + 20));
    v11 = mem<s16>(v4 + 522);
    if ( (v11 & 0x8000u) == 0 )
      v8 += (s16)mem<s16>(gc<u8>(0x80324510) + 2 * (42 * v11 + 20));
  }
  if ( !v8 )
    return 0;
  v13 = game_rand();
  return (((v8 ^ (v13 % 101)) >> 1) - ((v8 ^ (v13 % 101)) & (u32)v8)) >> 31;
}

// 800F1B68 b_jakuten_check__FP17_BTL_JUDGMENT_REQ
s32 b_jakuten_check(u8* a1) {
    s32 v1 = 0;
    s32 v2 = 0;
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
    s32 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;

  v1 = 0;
  v2 = at<u16>(a1, 30) & 7;
  v3 = G<s32>(0x805ABDF8) + 43896 * at<s16>(a1, 50);
  if ( v2 == 3 )
    goto LABEL_85;
  if ( (at<u16>(a1, 30) & 7u) >= 3 )
  {
    if ( (at<u16>(a1, 30) & 7u) >= 5 )
    {
LABEL_85:
      v4 = 2;
      goto LABEL_86;
    }
    v4 = mem<u32>(v3 + 440);
    v10 = mem<s16>(v3 + 518);
    v11 = mem<s16>(v3 + 520);
    v12 = mem<s16>(v3 + 522);
    v13 = mem<s16>(v3 + 516);
    if ( v4 != 7 )
    {
      if ( v13 == 49 )
      {
        v4 = 7;
      }
      else
      {
        if ( v13 < 49 && v13 >= 47 )
        {
          v4 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v13 + 6));
          if ( v4 > 5 )
            v4 = 5;
        }
        if ( v10 == 49 )
        {
          v4 = 7;
        }
        else
        {
          if ( v10 < 49 && v10 >= 47 )
          {
            v4 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v10 + 6));
            if ( v4 > 5 )
              v4 = 5;
          }
          if ( v11 == 49 )
          {
            v4 = 7;
          }
          else
          {
            if ( v11 < 49 && v11 >= 47 )
            {
              v4 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v11 + 6));
              if ( v4 > 5 )
                v4 = 5;
            }
            if ( v12 == 49 )
            {
              v4 = 7;
            }
            else if ( v12 < 49 && v12 >= 47 )
            {
              v4 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v12 + 6));
              if ( v4 > 5 )
                v4 = 5;
            }
          }
        }
      }
    }
  }
  else if ( v2 == 1 )
  {
    if ( (mem<u32>(v3 + 548) & 1) != 0 )
    {
      v4 = 1;
    }
    else
    {
      v4 = mem<u32>(v3 + 432);
      v5 = mem<s16>(v3 + 516);
      v19 = mem<s16>(v3 + 518);
      v20 = mem<s16>(v3 + 520);
      v21 = mem<s16>(v3 + 522);
      if ( v4 != 7 )
      {
        if ( v5 == 43 )
        {
          v4 = 7;
        }
        else
        {
          if ( v5 < 43 && v5 >= 41 )
          {
            v4 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v5 + 6));
            if ( v4 > 5 )
              v4 = 5;
          }
          if ( v19 == 43 )
          {
            v4 = 7;
          }
          else
          {
            if ( v19 < 43 && v19 >= 41 )
            {
              v4 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v19 + 6));
              if ( v4 > 5 )
                v4 = 5;
            }
            if ( v20 == 43 )
            {
              v4 = 7;
            }
            else
            {
              if ( v20 < 43 && v20 >= 41 )
              {
                v4 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v20 + 6));
                if ( v4 > 5 )
                  v4 = 5;
              }
              if ( v21 == 43 )
              {
                v4 = 7;
              }
              else if ( v21 < 43 && v21 >= 41 )
              {
                v4 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v21 + 6));
                if ( v4 > 5 )
                  v4 = 5;
              }
            }
          }
        }
      }
    }
  }
  else
  {
    if ( (at<u16>(a1, 30) & 7) == 0 )
      goto LABEL_85;
    v4 = mem<u32>(v3 + 436);
    v6 = mem<s16>(v3 + 518);
    v7 = mem<s16>(v3 + 520);
    v8 = mem<s16>(v3 + 522);
    v9 = mem<s16>(v3 + 516);
    if ( v4 != 7 )
    {
      if ( v9 == 46 )
      {
        v4 = 7;
      }
      else
      {
        if ( v9 < 46 && v9 >= 44 )
        {
          v4 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v9 + 6));
          if ( v4 > 5 )
            v4 = 5;
        }
        if ( v6 == 46 )
        {
          v4 = 7;
        }
        else
        {
          if ( v6 < 46 && v6 >= 44 )
          {
            v4 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v6 + 6));
            if ( v4 > 5 )
              v4 = 5;
          }
          if ( v7 == 46 )
          {
            v4 = 7;
          }
          else
          {
            if ( v7 < 46 && v7 >= 44 )
            {
              v4 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v7 + 6));
              if ( v4 > 5 )
                v4 = 5;
            }
            if ( v8 == 46 )
            {
              v4 = 7;
            }
            else if ( v8 < 46 && v8 >= 44 )
            {
              v4 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v8 + 6));
              if ( v4 > 5 )
                v4 = 5;
            }
          }
        }
      }
    }
  }
LABEL_86:
  if ( v4 <= 1 )
    v1 = 1;
  v14 = at<u16>(a1, 30) & 0xF0;
  if ( v14 == 64 )
  {
    v15 = mem<u32>(v3 + 424);
    goto LABEL_111;
  }
  if ( (at<u16>(a1, 30) & 0xF0u) >= 0x40 )
    goto LABEL_110;
  if ( v14 == 32 )
  {
    v15 = mem<u32>(v3 + 420);
    if ( v15 != 7 )
    {
      v17 = mem<u32>(v3 + 548);
      if ( (v17 & 0x20) != 0 )
      {
        v15 += 2;
      }
      else if ( (v17 & 0x10) != 0 )
      {
        ++v15;
      }
      if ( v15 >= 7 )
        v15 = 6;
    }
  }
  else
  {
    if ( (at<u16>(a1, 30) & 0xF0u) >= 0x20 || v14 != 16 )
    {
LABEL_110:
      v15 = mem<u32>(v3 + 428);
      goto LABEL_111;
    }
    v15 = mem<u32>(v3 + 416);
    if ( v15 != 7 )
    {
      v16 = mem<u32>(v3 + 548);
      if ( (v16 & 8) != 0 )
      {
        v15 += 2;
      }
      else if ( (v16 & 4) != 0 )
      {
        ++v15;
      }
      if ( v15 >= 7 )
        v15 = 6;
    }
  }
LABEL_111:
  if ( v15 <= 1 )
    v1 = 1;
  if ( at<s16>(a1, 50) >= 3 && at<s16>(a1, 48) < 3 && v1 == 1 )
    mem<u32>(G<s32>(0x805ABDF8) + 1940948) = 1;
  return v1;
}

// 800F2078 b_hit_effect_entry__FP17_BTL_JUDGMENT_REQ
s32 b_hit_effect_entry(u8* a1) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s16 v5 = 0;
    s32 v6 = 0;
    s32 result = 0;
    s32 v8 = 0;

  v2 = at<s16>(a1, 50);
  v3 = at<u16>(a1, 30) & 7;
  v4 = G<s32>(0x805ABDF8) + 43896 * v2;
  if ( v3 == 3 )
    goto LABEL_17;
  if ( (at<u16>(a1, 30) & 7u) >= 3 )
  {
    if ( (at<u16>(a1, 30) & 7u) >= 5 )
    {
LABEL_17:
      v5 = 0;
      goto LABEL_18;
    }
    v5 = 7;
    if ( v2 < 3 && recipe_victim(mem<u16>(v4 + 2)) )  // port: recipes with fewer than three fighters
      flag_on(1297);
  }
  else if ( v3 == 1 )
  {
    v5 = 5;
    if ( v2 < 3 && recipe_victim(mem<u16>(v4 + 2)) )  // port: recipes with fewer than three fighters
      flag_on(1291);
  }
  else
  {
    if ( (at<u16>(a1, 30) & 7) == 0 )
      goto LABEL_17;
    v5 = 24;
    if ( v2 < 3 && recipe_victim(mem<u16>(v4 + 2)) )  // port: recipes with fewer than three fighters
      flag_on(1294);
  }
LABEL_18:
  v6 = at<u16>(a1, 30) & 0xF0;
  if ( v6 == 64 )
  {
    if ( mem<s16>(v4 + 42792) >= 0 )
      v5 = mem<u16>(v4 + 42792);
  }
  else
  {
    if ( (at<u16>(a1, 30) & 0xF0u) >= 0x40 )
      goto LABEL_31;
    if ( v6 == 32 )
    {
      if ( mem<s16>(v4 + 42790) >= 0 )
        v5 = mem<u16>(v4 + 42790);
    }
    else
    {
      if ( (at<u16>(a1, 30) & 0xF0u) >= 0x20 || v6 != 16 )
      {
LABEL_31:
        if ( mem<s16>(v4 + 42794) >= 0 )
          v5 = mem<u16>(v4 + 42794);
        goto LABEL_33;
      }
      if ( mem<s16>(v4 + 42788) >= 0 )
        v5 = mem<u16>(v4 + 42788);
    }
  }
LABEL_33:
  result = make_efc( v5, P(v4 + 156), 0, P(v4 + 42600), 0, (f32)(mem<f32>(v4 + 72) + mem<f32>(v4 + 84)), (f32)(mem<f32>(v4 + 76) + mem<f32>(v4 + 88)), (f32)(mem<f32>(v4 + 80) + mem<f32>(v4 + 92)), 1.0f);
  v8 = at<s16>(a1, 76);
  if ( v8 > 0 )
  {
    result = make_efc( at<s16>(a1, 76), P(v4 + 156), 0, P(v4 + 42600), 0, (f32)(mem<f32>(v4 + 72) + mem<f32>(v4 + 84)), (f32)(mem<f32>(v4 + 76) + mem<f32>(v4 + 88)), (f32)(mem<f32>(v4 + 80) + mem<f32>(v4 + 92)), 1.0f);
    if ( v8 == 5 )
    {
      Se_On(0, 322, 0);
    }
    else if ( v8 == 24 )
    {
      Se_On(0, 33, 0);
    }
  }
  if ( at<s16>(a1, 50) >= 3 )
    { Se_On(0, 24, 0); return 0; }
  return result;
}

// 800F22E0 b_main_damage_calc__FiiiiP14BTL_SKILL_DATAP17_BTL_JUDGMENT_REQ
s32 b_main_damage_calc(s32 a1, s32 a2, s32 a3, s32 a4, u8* a5, u8* a6) {
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 em_def__FP11BTL_FIGHTERP14BTL_SKILL_DATA = 0;
    s32 v14 = 0;
    u32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    f64 v19 = 0;
    s32 v20 = 0;
    u32 v21 = 0;
    s32 v22 = 0;
    u32 v23 = 0;
    s16 v24 = 0;
    s32 v25 = 0;
    u32 v26 = 0;
    s32 v27 = 0;
    s32 v28 = 0;
    s32 v29 = 0;
    s32 v30 = 0;
    s32 v31 = 0;
    s32 v32 = 0;
    s32 v33 = 0;
    s32 v34 = 0;
    s32 v35 = 0;
    s32 result = 0;
    s16 v37 = 0;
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
    u32 v53 = 0;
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
    f64 v66 = 0;
    f64 v67 = 0;

  v10 = G<s32>(0x805ABDF8) + 43896 * a2;
  v11 = G<s32>(0x805ABDF8) + 43896 * a3;
  v12 = b_get_power(P((u8*)v10), P(a6)) * at<u32>(a5, 4) / 100 * a4 / 100;
  if ( (at<u16>(a5, 16) & 0x40) != 0 )
  {
    em_def__FP11BTL_FIGHTERP14BTL_SKILL_DATA = 0;
  }
  else if ( a3 >= 3 )
  {
    em_def__FP11BTL_FIGHTERP14BTL_SKILL_DATA = b_get_em_def(P((u8*)v11), P(a5));
  }
  else
  {
    em_def__FP11BTL_FIGHTERP14BTL_SKILL_DATA = b_get_pl_def(P((u8*)v11), P(a5));
  }
  v14 = 10 * (v12 - em_def__FP11BTL_FIGHTERP14BTL_SKILL_DATA);
  if ( v14 < 0 )
    v14 = 0;
  if ( a2 >= 3 )
  {
    v15 = game_rand();
    v16 = rol32((v15 << 29) - (v15 >> 31), 3) + (v15 >> 31);
    v17 = mem<u32>(v10 + 324) - mem<u32>(v11 + 324);
    if ( v17 < -5 )
    {
      if ( v17 < -10 )
      {
        if ( v17 < -15 )
        {
          if ( v17 < -20 )
          {
            if ( v17 < -25 )
            {
              if ( v17 < -30 )
              {
                if ( v17 < -35 )
                {
                  if ( v17 < -40 )
                    v18 = 12;
                  else
                    v18 = 11;
                }
                else
                {
                  v18 = 10;
                }
              }
              else
              {
                v18 = 9;
              }
            }
            else
            {
              v18 = 8;
            }
          }
          else
          {
            v18 = 7;
          }
        }
        else
        {
          v18 = 6;
        }
      }
      else
      {
        v18 = 5;
      }
    }
    else
    {
      v18 = 4;
    }
    v14 += mem<u32>(v10 + 392) * mem<u8>(gc<u8>(0x805AB860) + 1 * (v16)) / v18;
  }
  v66 = v14 ^ 0x80000000;
  v67 = v14 ^ 0x80000000;
  v19 = 0.8f;
  if ( (f32)(1.0f - (f32)((f32)((f64)(s32)(((u32)(s64)(v66)) ^ 0x80000000)) / 1000.0f)) >= (f64)0.8f )
    v19 = (f32)(1.0f - (f32)((f32)((f64)(s32)(((u32)(s64)(v66)) ^ 0x80000000)) / 5000.0f));
  v20 = (s32)(f32)((f32)((f64)(s32)(((u32)(s64)(v67)) ^ 0x80000000)) * (f32)v19);
  v21 = game_rand();
  v22 = v20 * mem<s16>(gc<u8>(0x8031B268) + 2 * (rol32((v21 << 29) - (v21 >> 31), 3) + (v21 >> 31))) / 100;
  v23 = game_rand();
  v24 = at<u16>(a5, 22);
  v25 = v24 & 0xF0;
  v26 = v22 + (v23 & 1 ^ (v23 >> 31)) - (v23 >> 31);
  if ( v25 == 64 )
  {
    v27 = mem<u32>(v11 + 424);
    goto LABEL_52;
  }
  if ( (v24 & 0xF0u) >= 0x40 )
    goto LABEL_51;
  if ( v25 == 32 )
  {
    v27 = mem<u32>(v11 + 420);
    if ( v27 != 7 )
    {
      v29 = mem<u32>(v11 + 548);
      if ( (v29 & 0x20) != 0 )
      {
        v27 += 2;
      }
      else if ( (v29 & 0x10) != 0 )
      {
        ++v27;
      }
      if ( v27 >= 7 )
        v27 = 6;
    }
  }
  else
  {
    if ( (v24 & 0xF0u) >= 0x20 || v25 != 16 )
    {
LABEL_51:
      v27 = mem<u32>(v11 + 428);
      goto LABEL_52;
    }
    v27 = mem<u32>(v11 + 416);
    if ( v27 != 7 )
    {
      v28 = mem<u32>(v11 + 548);
      if ( (v28 & 8) != 0 )
      {
        v27 += 2;
      }
      else if ( (v28 & 4) != 0 )
      {
        ++v27;
      }
      if ( v27 >= 7 )
        v27 = 6;
    }
  }
LABEL_52:
  v30 = (s32)(v26 * mem<s16>(gc<u8>(0x8031B278) + 2 * (v27))) / 100;
  if ( (v24 & 7) == 3 )
    goto LABEL_136;
  if ( (v24 & 7u) >= 3 )
  {
    if ( (v24 & 7u) < 5 )
    {
      v31 = mem<u32>(v11 + 440);
      v34 = mem<s16>(v11 + 516);
      v57 = mem<s16>(v11 + 518);
      v58 = mem<s16>(v11 + 520);
      v59 = mem<s16>(v11 + 522);
      if ( v31 != 7 )
      {
        if ( v34 == 49 )
        {
          v31 = 7;
        }
        else
        {
          if ( v34 < 49 && v34 >= 47 )
          {
            v31 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v34 + 6));
            if ( v31 > 5 )
              v31 = 5;
          }
          if ( v57 == 49 )
          {
            v31 = 7;
          }
          else
          {
            if ( v57 < 49 && v57 >= 47 )
            {
              v31 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v57 + 6));
              if ( v31 > 5 )
                v31 = 5;
            }
            if ( v58 == 49 )
            {
              v31 = 7;
            }
            else
            {
              if ( v58 < 49 && v58 >= 47 )
              {
                v31 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v58 + 6));
                if ( v31 > 5 )
                  v31 = 5;
              }
              if ( v59 == 49 )
              {
                v31 = 7;
              }
              else if ( v59 < 49 && v59 >= 47 )
              {
                v31 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v59 + 6));
                if ( v31 > 5 )
                  v31 = 5;
              }
            }
          }
        }
      }
      goto LABEL_137;
    }
LABEL_136:
    v31 = 2;
    goto LABEL_137;
  }
  if ( (v24 & 7) == 1 )
  {
    if ( (mem<u32>(v11 + 548) & 1) != 0 )
    {
      v31 = 1;
    }
    else
    {
      v31 = mem<u32>(v11 + 432);
      v32 = mem<s16>(v11 + 516);
      v63 = mem<s16>(v11 + 518);
      v64 = mem<s16>(v11 + 520);
      v65 = mem<s16>(v11 + 522);
      if ( v31 != 7 )
      {
        if ( v32 == 43 )
        {
          v31 = 7;
        }
        else
        {
          if ( v32 < 43 && v32 >= 41 )
          {
            v31 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v32 + 6));
            if ( v31 > 5 )
              v31 = 5;
          }
          if ( v63 == 43 )
          {
            v31 = 7;
          }
          else
          {
            if ( v63 < 43 && v63 >= 41 )
            {
              v31 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v63 + 6));
              if ( v31 > 5 )
                v31 = 5;
            }
            if ( v64 == 43 )
            {
              v31 = 7;
            }
            else
            {
              if ( v64 < 43 && v64 >= 41 )
              {
                v31 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v64 + 6));
                if ( v31 > 5 )
                  v31 = 5;
              }
              if ( v65 == 43 )
              {
                v31 = 7;
              }
              else if ( v65 < 43 && v65 >= 41 )
              {
                v31 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v65 + 6));
                if ( v31 > 5 )
                  v31 = 5;
              }
            }
          }
        }
      }
    }
  }
  else
  {
    if ( (v24 & 7) == 0 )
      goto LABEL_136;
    v31 = mem<u32>(v11 + 436);
    v33 = mem<s16>(v11 + 516);
    v60 = mem<s16>(v11 + 518);
    v61 = mem<s16>(v11 + 520);
    v62 = mem<s16>(v11 + 522);
    if ( v31 != 7 )
    {
      if ( v33 == 46 )
      {
        v31 = 7;
      }
      else
      {
        if ( v33 < 46 && v33 >= 44 )
        {
          v31 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v33 + 6));
          if ( v31 > 5 )
            v31 = 5;
        }
        if ( v60 == 46 )
        {
          v31 = 7;
        }
        else
        {
          if ( v60 < 46 && v60 >= 44 )
          {
            v31 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v60 + 6));
            if ( v31 > 5 )
              v31 = 5;
          }
          if ( v61 == 46 )
          {
            v31 = 7;
          }
          else
          {
            if ( v61 < 46 && v61 >= 44 )
            {
              v31 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v61 + 6));
              if ( v31 > 5 )
                v31 = 5;
            }
            if ( v62 == 46 )
            {
              v31 = 7;
            }
            else if ( v62 < 46 && v62 >= 44 )
            {
              v31 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v62 + 6));
              if ( v31 > 5 )
                v31 = 5;
            }
          }
        }
      }
    }
  }
LABEL_137:
  v35 = (u64)(1374389535LL * v30 * mem<s16>(gc<u8>(0x8031B288) + 2 * (v31))) >> 32;
  result = (v35 >> 5) + ((u32)v35 >> 31);
  if ( !a1 )
    return result;
  v37 = at<u16>(a5, 22);
  v38 = v37 & 0xF0;
  if ( v38 == 64 )
  {
    v39 = mem<u32>(v11 + 424);
    goto LABEL_161;
  }
  if ( (v37 & 0xF0u) >= 0x40 )
    goto LABEL_160;
  if ( v38 == 32 )
  {
    v39 = mem<u32>(v11 + 420);
    if ( v39 != 7 )
    {
      v41 = mem<u32>(v11 + 548);
      if ( (v41 & 0x20) != 0 )
      {
        v39 += 2;
      }
      else if ( (v41 & 0x10) != 0 )
      {
        ++v39;
      }
      if ( v39 >= 7 )
        v39 = 6;
    }
  }
  else
  {
    if ( (v37 & 0xF0u) >= 0x20 || v38 != 16 )
    {
LABEL_160:
      v39 = mem<u32>(v11 + 428);
      goto LABEL_161;
    }
    v39 = mem<u32>(v11 + 416);
    if ( v39 != 7 )
    {
      v40 = mem<u32>(v11 + 548);
      if ( (v40 & 8) != 0 )
      {
        v39 += 2;
      }
      else if ( (v40 & 4) != 0 )
      {
        ++v39;
      }
      if ( v39 >= 7 )
        v39 = 6;
    }
  }
LABEL_161:
  v42 = v12 / 3 * mem<s16>(gc<u8>(0x8031B278) + 2 * (v39)) / 100;
  if ( (v37 & 7) != 3 )
  {
    if ( (v37 & 7u) >= 3 )
    {
      if ( (v37 & 7u) < 5 )
      {
        v43 = mem<u32>(v11 + 440);
        v49 = mem<s16>(v11 + 518);
        v50 = mem<s16>(v11 + 520);
        v51 = mem<s16>(v11 + 522);
        v52 = mem<s16>(v11 + 516);
        if ( v43 != 7 )
        {
          if ( v52 == 49 )
          {
            v43 = 7;
          }
          else
          {
            if ( v52 < 49 && v52 >= 47 )
            {
              v43 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v52 + 6));
              if ( v43 > 5 )
                v43 = 5;
            }
            if ( v49 == 49 )
            {
              v43 = 7;
            }
            else
            {
              if ( v49 < 49 && v49 >= 47 )
              {
                v43 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v49 + 6));
                if ( v43 > 5 )
                  v43 = 5;
              }
              if ( v50 == 49 )
              {
                v43 = 7;
              }
              else
              {
                if ( v50 < 49 && v50 >= 47 )
                {
                  v43 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v50 + 6));
                  if ( v43 > 5 )
                    v43 = 5;
                }
                if ( v51 == 49 )
                {
                  v43 = 7;
                }
                else if ( v51 < 49 && v51 >= 47 )
                {
                  v43 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v51 + 6));
                  if ( v43 > 5 )
                    v43 = 5;
                }
              }
            }
          }
        }
        goto LABEL_246;
      }
    }
    else
    {
      if ( (v37 & 7) == 1 )
      {
        if ( (mem<u32>(v11 + 548) & 1) != 0 )
        {
          v43 = 1;
        }
        else
        {
          v43 = mem<u32>(v11 + 432);
          v44 = mem<s16>(v11 + 516);
          v54 = mem<s16>(v11 + 518);
          v55 = mem<s16>(v11 + 520);
          v56 = mem<s16>(v11 + 522);
          if ( v43 != 7 )
          {
            if ( v44 == 43 )
            {
              v43 = 7;
            }
            else
            {
              if ( v44 < 43 && v44 >= 41 )
              {
                v43 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v44 + 6));
                if ( v43 > 5 )
                  v43 = 5;
              }
              if ( v54 == 43 )
              {
                v43 = 7;
              }
              else
              {
                if ( v54 < 43 && v54 >= 41 )
                {
                  v43 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v54 + 6));
                  if ( v43 > 5 )
                    v43 = 5;
                }
                if ( v55 == 43 )
                {
                  v43 = 7;
                }
                else
                {
                  if ( v55 < 43 && v55 >= 41 )
                  {
                    v43 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v55 + 6));
                    if ( v43 > 5 )
                      v43 = 5;
                  }
                  if ( v56 == 43 )
                  {
                    v43 = 7;
                  }
                  else if ( v56 < 43 && v56 >= 41 )
                  {
                    v43 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v56 + 6));
                    if ( v43 > 5 )
                      v43 = 5;
                  }
                }
              }
            }
          }
        }
        goto LABEL_246;
      }
      if ( (v37 & 7) != 0 )
      {
        v43 = mem<u32>(v11 + 436);
        v45 = mem<s16>(v11 + 518);
        v46 = mem<s16>(v11 + 520);
        v47 = mem<s16>(v11 + 522);
        v48 = mem<s16>(v11 + 516);
        if ( v43 != 7 )
        {
          if ( v48 == 46 )
          {
            v43 = 7;
          }
          else
          {
            if ( v48 < 46 && v48 >= 44 )
            {
              v43 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v48 + 6));
              if ( v43 > 5 )
                v43 = 5;
            }
            if ( v45 == 46 )
            {
              v43 = 7;
            }
            else
            {
              if ( v45 < 46 && v45 >= 44 )
              {
                v43 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v45 + 6));
                if ( v43 > 5 )
                  v43 = 5;
              }
              if ( v46 == 46 )
              {
                v43 = 7;
              }
              else
              {
                if ( v46 < 46 && v46 >= 44 )
                {
                  v43 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v46 + 6));
                  if ( v43 > 5 )
                    v43 = 5;
                }
                if ( v47 == 46 )
                {
                  v43 = 7;
                }
                else if ( v47 < 46 && v47 >= 44 )
                {
                  v43 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v47 + 6));
                  if ( v43 > 5 )
                    v43 = 5;
                }
              }
            }
          }
        }
        goto LABEL_246;
      }
    }
  }
  v43 = 2;
LABEL_246:
  v53 = (s32)((u64)(1374389535LL * v42 * mem<s16>(gc<u8>(0x8031B288) + 2 * (v43))) >> 32) >> 5;
  result += 10 * (v53 + (v53 >> 31));
  return result;
}

// 800F2F88 b_sub_damage_calc__FiiiP14BTL_SKILL_DATAP17_BTL_JUDGMENT_REQ
s32 b_sub_damage_calc(s32 a1, s32 a2, s32 a3, u8* a4, u8* a5) {
    s32 v8 = 0;
    u8* v11 = nullptr;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 power__FP11BTL_FIGHTERP17_BTL_JUDGMENT_REQ = 0;
    s32 v15 = 0;
    s32 em_def__FP11BTL_FIGHTERP14BTL_SKILL_DATA = 0;
    f64 v17 = 0;
    u32 v18 = 0;
    s16 v19 = 0;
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
    s32 result = 0;
    s16 v31 = 0;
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
    u32 v47 = 0;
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
    f64 v61 = 0;
    f64 v62 = 0;
    f64 v63 = 0;

  v8 = story_boss_sub_amount(a2, a3, at<u16>(a4, 28), at<u32>(a4, 4));  // port: randomized story bosses
  v11 = P((u8*)(G<s32>(0x805ABDF8) + 43896 * a2));
  v12 = G<s32>(0x805ABDF8) + 43896 * a3;
  v13 = game_rand();
  if ( (((v13 & 1 ^ (v13 < 0)) - (v13 < 0)) & 1) != 0 )
    v8 += 5 * v8 / 100;
  power__FP11BTL_FIGHTERP17_BTL_JUDGMENT_REQ = b_get_power(P(v11), P(a5));
  v62 = power__FP11BTL_FIGHTERP17_BTL_JUDGMENT_REQ ^ 0x80000000;
  v61 = v8 ^ 0x80000000;
  v15 = (s32)(f32)((f32)((f64)(s32)(((u32)(s64)(v61)) ^ 0x80000000)) * (f32)(1.0f + (f32)((f32)((f64)(s32)(((u32)(s64)(v62)) ^ 0x80000000)) / 100.0f)));
  if ( (at<u16>(a4, 16) & 0x40) != 0 )
  {
    em_def__FP11BTL_FIGHTERP14BTL_SKILL_DATA = 0;
  }
  else if ( a3 >= 3 )
  {
    em_def__FP11BTL_FIGHTERP14BTL_SKILL_DATA = b_get_em_def(P((u8*)v12), P(a4));
  }
  else
  {
    em_def__FP11BTL_FIGHTERP14BTL_SKILL_DATA = b_get_pl_def(P((u8*)v12), P(a4));
  }
  v17 = (f32)(1.0f - (f32)((f32)((f64)(s32)(em_def__FP11BTL_FIGHTERP14BTL_SKILL_DATA)) / 500.0f));
  if ( v17 < 0.25f )
    v17 = 0.25f;
  v18 = game_rand();
  v63 = v15 ^ 0x80000000;
  v19 = at<u16>(a4, 22);
  v20 = rol32((v18 << 29) - (v18 >> 31), 3) + (v18 >> 31);
  v21 = v19 & 0xF0;
  v22 = (s32)(f32)((f32)((f64)(s32)(((u32)(s64)(v63)) ^ 0x80000000)) * (f32)v17) * mem<s16>(gc<u8>(0x8031B258) + 2 * (v20)) / 100;
  if ( v21 == 64 )
  {
    v23 = mem<u32>(v12 + 424);
    goto LABEL_33;
  }
  if ( (v19 & 0xF0u) >= 0x40 )
    goto LABEL_32;
  if ( v21 == 32 )
  {
    v23 = mem<u32>(v12 + 420);
    if ( v23 != 7 )
    {
      v25 = mem<u32>(v12 + 548);
      if ( (v25 & 0x20) != 0 )
      {
        v23 += 2;
      }
      else if ( (v25 & 0x10) != 0 )
      {
        ++v23;
      }
      if ( v23 >= 7 )
        v23 = 6;
    }
  }
  else
  {
    if ( (v19 & 0xF0u) >= 0x20 || v21 != 16 )
    {
LABEL_32:
      v23 = mem<u32>(v12 + 428);
      goto LABEL_33;
    }
    v23 = mem<u32>(v12 + 416);
    if ( v23 != 7 )
    {
      v24 = mem<u32>(v12 + 548);
      if ( (v24 & 8) != 0 )
      {
        v23 += 2;
      }
      else if ( (v24 & 4) != 0 )
      {
        ++v23;
      }
      if ( v23 >= 7 )
        v23 = 6;
    }
  }
LABEL_33:
  if ( (v19 & 7) == 3 )
    goto LABEL_117;
  if ( (v19 & 7u) >= 3 )
  {
    if ( (v19 & 7u) < 5 )
    {
      v26 = mem<u32>(v12 + 440);
      v29 = mem<s16>(v12 + 516);
      v52 = mem<s16>(v12 + 518);
      v53 = mem<s16>(v12 + 520);
      v54 = mem<s16>(v12 + 522);
      if ( v26 != 7 )
      {
        if ( v29 == 49 )
        {
          v26 = 7;
        }
        else
        {
          if ( v29 < 49 && v29 >= 47 )
          {
            v26 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v29 + 6));
            if ( v26 > 5 )
              v26 = 5;
          }
          if ( v52 == 49 )
          {
            v26 = 7;
          }
          else
          {
            if ( v52 < 49 && v52 >= 47 )
            {
              v26 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v52 + 6));
              if ( v26 > 5 )
                v26 = 5;
            }
            if ( v53 == 49 )
            {
              v26 = 7;
            }
            else
            {
              if ( v53 < 49 && v53 >= 47 )
              {
                v26 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v53 + 6));
                if ( v26 > 5 )
                  v26 = 5;
              }
              if ( v54 == 49 )
              {
                v26 = 7;
              }
              else if ( v54 < 49 && v54 >= 47 )
              {
                v26 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v54 + 6));
                if ( v26 > 5 )
                  v26 = 5;
              }
            }
          }
        }
      }
      goto LABEL_118;
    }
LABEL_117:
    v26 = 2;
    goto LABEL_118;
  }
  if ( (v19 & 7) == 1 )
  {
    if ( (mem<u32>(v12 + 548) & 1) != 0 )
    {
      v26 = 1;
    }
    else
    {
      v26 = mem<u32>(v12 + 432);
      v27 = mem<s16>(v12 + 516);
      v58 = mem<s16>(v12 + 518);
      v59 = mem<s16>(v12 + 520);
      v60 = mem<s16>(v12 + 522);
      if ( v26 != 7 )
      {
        if ( v27 == 43 )
        {
          v26 = 7;
        }
        else
        {
          if ( v27 < 43 && v27 >= 41 )
          {
            v26 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v27 + 6));
            if ( v26 > 5 )
              v26 = 5;
          }
          if ( v58 == 43 )
          {
            v26 = 7;
          }
          else
          {
            if ( v58 < 43 && v58 >= 41 )
            {
              v26 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v58 + 6));
              if ( v26 > 5 )
                v26 = 5;
            }
            if ( v59 == 43 )
            {
              v26 = 7;
            }
            else
            {
              if ( v59 < 43 && v59 >= 41 )
              {
                v26 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v59 + 6));
                if ( v26 > 5 )
                  v26 = 5;
              }
              if ( v60 == 43 )
              {
                v26 = 7;
              }
              else if ( v60 < 43 && v60 >= 41 )
              {
                v26 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v60 + 6));
                if ( v26 > 5 )
                  v26 = 5;
              }
            }
          }
        }
      }
    }
  }
  else
  {
    if ( (v19 & 7) == 0 )
      goto LABEL_117;
    v26 = mem<u32>(v12 + 436);
    v28 = mem<s16>(v12 + 516);
    v55 = mem<s16>(v12 + 518);
    v56 = mem<s16>(v12 + 520);
    v57 = mem<s16>(v12 + 522);
    if ( v26 != 7 )
    {
      if ( v28 == 46 )
      {
        v26 = 7;
      }
      else
      {
        if ( v28 < 46 && v28 >= 44 )
        {
          v26 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v28 + 6));
          if ( v26 > 5 )
            v26 = 5;
        }
        if ( v55 == 46 )
        {
          v26 = 7;
        }
        else
        {
          if ( v55 < 46 && v55 >= 44 )
          {
            v26 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v55 + 6));
            if ( v26 > 5 )
              v26 = 5;
          }
          if ( v56 == 46 )
          {
            v26 = 7;
          }
          else
          {
            if ( v56 < 46 && v56 >= 44 )
            {
              v26 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v56 + 6));
              if ( v26 > 5 )
                v26 = 5;
            }
            if ( v57 == 46 )
            {
              v26 = 7;
            }
            else if ( v57 < 46 && v57 >= 44 )
            {
              v26 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v57 + 6));
              if ( v26 > 5 )
                v26 = 5;
            }
          }
        }
      }
    }
  }
LABEL_118:
  result = v22 * mem<s16>(gc<u8>(0x8031B278) + 2 * (v23)) / 100 * mem<s16>(gc<u8>(0x8031B288) + 2 * (v26)) / 100;
  if ( a1 )
  {
    v31 = at<u16>(a4, 22);
    v32 = v31 & 0xF0;
    if ( v32 == 64 )
    {
      v33 = mem<u32>(v12 + 424);
      goto LABEL_142;
    }
    if ( (v31 & 0xF0u) >= 0x40 )
      goto LABEL_141;
    if ( v32 == 32 )
    {
      v33 = mem<u32>(v12 + 420);
      if ( v33 != 7 )
      {
        v35 = mem<u32>(v12 + 548);
        if ( (v35 & 0x20) != 0 )
        {
          v33 += 2;
        }
        else if ( (v35 & 0x10) != 0 )
        {
          ++v33;
        }
        if ( v33 >= 7 )
          v33 = 6;
      }
    }
    else
    {
      if ( (v31 & 0xF0u) >= 0x20 || v32 != 16 )
      {
LABEL_141:
        v33 = mem<u32>(v12 + 428);
        goto LABEL_142;
      }
      v33 = mem<u32>(v12 + 416);
      if ( v33 != 7 )
      {
        v34 = mem<u32>(v12 + 548);
        if ( (v34 & 8) != 0 )
        {
          v33 += 2;
        }
        else if ( (v34 & 4) != 0 )
        {
          ++v33;
        }
        if ( v33 >= 7 )
          v33 = 6;
      }
    }
LABEL_142:
    v36 = power__FP11BTL_FIGHTERP17_BTL_JUDGMENT_REQ / 3 * mem<s16>(gc<u8>(0x8031B278) + 2 * (v33)) / 100;
    if ( (v31 & 7) != 3 )
    {
      if ( (v31 & 7u) >= 3 )
      {
        if ( (v31 & 7u) < 5 )
        {
          v37 = mem<u32>(v12 + 440);
          v43 = mem<s16>(v12 + 518);
          v44 = mem<s16>(v12 + 520);
          v45 = mem<s16>(v12 + 522);
          v46 = mem<s16>(v12 + 516);
          if ( v37 != 7 )
          {
            if ( v46 == 49 )
            {
              v37 = 7;
            }
            else
            {
              if ( v46 < 49 && v46 >= 47 )
              {
                v37 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v46 + 6));
                if ( v37 > 5 )
                  v37 = 5;
              }
              if ( v43 == 49 )
              {
                v37 = 7;
              }
              else
              {
                if ( v43 < 49 && v43 >= 47 )
                {
                  v37 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v43 + 6));
                  if ( v37 > 5 )
                    v37 = 5;
                }
                if ( v44 == 49 )
                {
                  v37 = 7;
                }
                else
                {
                  if ( v44 < 49 && v44 >= 47 )
                  {
                    v37 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v44 + 6));
                    if ( v37 > 5 )
                      v37 = 5;
                  }
                  if ( v45 == 49 )
                  {
                    v37 = 7;
                  }
                  else if ( v45 < 49 && v45 >= 47 )
                  {
                    v37 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v45 + 6));
                    if ( v37 > 5 )
                      v37 = 5;
                  }
                }
              }
            }
          }
          goto LABEL_227;
        }
      }
      else
      {
        if ( (v31 & 7) == 1 )
        {
          if ( (mem<u32>(v12 + 548) & 1) != 0 )
          {
            v37 = 1;
          }
          else
          {
            v37 = mem<u32>(v12 + 432);
            v38 = mem<s16>(v12 + 516);
            v49 = mem<s16>(v12 + 518);
            v50 = mem<s16>(v12 + 520);
            v51 = mem<s16>(v12 + 522);
            if ( v37 != 7 )
            {
              if ( v38 == 43 )
              {
                v37 = 7;
              }
              else
              {
                if ( v38 < 43 && v38 >= 41 )
                {
                  v37 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v38 + 6));
                  if ( v37 > 5 )
                    v37 = 5;
                }
                if ( v49 == 43 )
                {
                  v37 = 7;
                }
                else
                {
                  if ( v49 < 43 && v49 >= 41 )
                  {
                    v37 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v49 + 6));
                    if ( v37 > 5 )
                      v37 = 5;
                  }
                  if ( v50 == 43 )
                  {
                    v37 = 7;
                  }
                  else
                  {
                    if ( v50 < 43 && v50 >= 41 )
                    {
                      v37 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v50 + 6));
                      if ( v37 > 5 )
                        v37 = 5;
                    }
                    if ( v51 == 43 )
                    {
                      v37 = 7;
                    }
                    else if ( v51 < 43 && v51 >= 41 )
                    {
                      v37 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v51 + 6));
                      if ( v37 > 5 )
                        v37 = 5;
                    }
                  }
                }
              }
            }
          }
          goto LABEL_227;
        }
        if ( (v31 & 7) != 0 )
        {
          v37 = mem<u32>(v12 + 436);
          v39 = mem<s16>(v12 + 518);
          v40 = mem<s16>(v12 + 520);
          v41 = mem<s16>(v12 + 522);
          v42 = mem<s16>(v12 + 516);
          if ( v37 != 7 )
          {
            if ( v42 == 46 )
            {
              v37 = 7;
            }
            else
            {
              if ( v42 < 46 && v42 >= 44 )
              {
                v37 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v42 + 6));
                if ( v37 > 5 )
                  v37 = 5;
              }
              if ( v39 == 46 )
              {
                v37 = 7;
              }
              else
              {
                if ( v39 < 46 && v39 >= 44 )
                {
                  v37 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v39 + 6));
                  if ( v37 > 5 )
                    v37 = 5;
                }
                if ( v40 == 46 )
                {
                  v37 = 7;
                }
                else
                {
                  if ( v40 < 46 && v40 >= 44 )
                  {
                    v37 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v40 + 6));
                    if ( v37 > 5 )
                      v37 = 5;
                  }
                  if ( v41 == 46 )
                  {
                    v37 = 7;
                  }
                  else if ( v41 < 46 && v41 >= 44 )
                  {
                    v37 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v41 + 6));
                    if ( v37 > 5 )
                      v37 = 5;
                  }
                }
              }
            }
          }
          goto LABEL_227;
        }
      }
    }
    v37 = 2;
LABEL_227:
    v47 = (s32)((u64)(1374389535LL * v36 * mem<s16>(gc<u8>(0x8031B288) + 2 * (v37))) >> 32) >> 5;
    result += 10 * (v47 + (v47 >> 31));
  }
  return result;
}

// 800F3BA4 btl_main_calc__FP17_BTL_JUDGMENT_REQP16BTL_JUDGMENT_TBL
s32 btl_main_calc(u8* a1, u8* a2) {
    s32 result = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    u32* v10 = nullptr;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;

  result = btl_hit_calc(at<s16>(a1, 48), at<s16>(a1, 50), P(a1 + 8));
  mem<u32>(a2) = result;
  if ( !result )
    return result;
  at<u16>(a2, 38) = P(b_critical_check(P(a1)));
  v5 = 100;
  v6 = at<s16>(a1, 54);
  v7 = G<s32>(0x805ABDF8) + 43896 * at<s16>(a1, 48);
  if ( v6 == 3 )
  {
    v8 = at<s16>(a1, 56);
    if ( v8 == 200 )
    {
      v5 = 100 * mem<u32>(v7 + 336) / mem<u32>(v7 + 344) + 50;
    }
    else if ( v8 >= 200 )
    {
      if ( v8 == 211 || v8 == 202 )
        v5 = 100 - 100 * mem<u32>(v7 + 336) / mem<u32>(v7 + 344);
    }
    else if ( v8 == 109 )
    {
      v5 = 100 * mem<u32>(v7 + 336) / mem<u32>(v7 + 344) + 100;
    }
    else if ( v8 >= 109 )
    {
      if ( v8 == 147 )
        v5 = game_rand() % 101 + 100;
    }
    else if ( v8 == 3 )
    {
LABEL_6:
      v5 = game_rand() % 151 + 50;
    }
  }
  else if ( v6 < 3 && !at<u16>(a1, 54) && at<u16>(a1, 56) == 125 )
  {
    goto LABEL_6;
  }
  at<u32>(a2, 48) = P(b_main_damage_calc( at<s16>(a2, 38), at<s16>(a1, 48), at<s16>(a1, 50), v5, P(a1 + 8), P(a1)));
  v9 = at<u32>(a1, 68);
  v10 = P((u32*)(G<s32>(0x805ABDF8) + 43896 * at<s16>(a1, 48)));
  if ( v9 != 100 )
    goto LABEL_70;
  v11 = at<s16>(a1, 54);
  v9 = 100;
  if ( v11 == 3 )
  {
    v13 = at<s16>(a1, 56);
    if ( v13 != 124 )
    {
      if ( v13 >= 124 )
      {
        if ( v13 != 159 )
        {
          if ( v13 >= 159 )
          {
            if ( v13 != 197 )
              goto LABEL_70;
          }
          else if ( v13 != 141 && v13 != 138 )
          {
            goto LABEL_70;
          }
        }
      }
      else if ( v13 != 116 )
      {
        if ( v13 >= 116 )
        {
          if ( v13 != 118 )
            goto LABEL_70;
        }
        else if ( v13 != 98 && (v13 > 84 || v13 < 83) )
        {
          goto LABEL_70;
        }
      }
    }
    v9 = at<u32>(a1, 16);
    goto LABEL_70;
  }
  if ( v11 >= 3 )
    goto LABEL_70;
  if ( at<u16>(a1, 54) )
    goto LABEL_70;
  v12 = at<s16>(a1, 56);
  if ( v12 == 108 )
    goto LABEL_70;
  if ( v12 >= 108 )
  {
    if ( v12 != 114 )
    {
      if ( v12 >= 114 )
      {
        if ( v12 != 118 )
          goto LABEL_70;
      }
      else
      {
        if ( v12 == 111 )
        {
          v9 = mem<u32>(v10 + (10812));
          goto LABEL_70;
        }
        if ( v12 > 109 )
          goto LABEL_70;
      }
    }
LABEL_51:
    v9 = at<u32>(a1, 16);
    goto LABEL_70;
  }
  if ( v12 == 24 )
  {
    v9 = 100 * mem<u32>(v10 + (86)) / mem<u32>(v10 + (84)) / 4;
    if ( v9 < 100 )
      v9 = 100;
    if ( v9 > 300 )
      v9 = 300;
    goto LABEL_70;
  }
  if ( v12 >= 24 )
  {
    if ( v12 >= 75 )
    {
      if ( v12 < 97 )
        goto LABEL_70;
    }
    else if ( v12 < 73 )
    {
      goto LABEL_70;
    }
    goto LABEL_51;
  }
  if ( v12 == 15 )
  {
    v9 = (5 * mem<u32>(v10 + (10706)) + 5) / 10 + 100;
    goto LABEL_70;
  }
  if ( v12 == 14 )
    goto LABEL_51;
LABEL_70:
  result = (u32)((u64)(1374389535LL * at<u32>(a2, 48) * v9) >> 32) >> 31;
  at<u32>(a2, 48) = P((s32)(at<u32>(a2, 48) * v9) / 100);
  if ( at<u16>(a1, 52) )
  {
    v14 = at<u32>(a2, 48);
    if ( at<s16>(a1, 50) >= 3 )
      result = 25 * v14 / 100;
    else
      result = v14 / 2;
    at<u32>(a2, 48) = P(result);
  }
  return result;
}

// 800F3FA8 btl_sub_calc__FP17_BTL_JUDGMENT_REQP16BTL_JUDGMENT_TBL
s32 btl_sub_calc(u8* a1, u8* a2) {
    s32 result = 0;
    s32 v5 = 0;
    u32* v6 = nullptr;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;

  result = btl_hit_calc(at<s16>(a1, 48), at<s16>(a1, 50), P(a1 + 8));
  mem<u32>(a2) = result;
  if ( !result )
    return result;
  at<u16>(a2, 38) = P(b_critical_check(P(a1)));
  at<u32>(a2, 48) = P(b_sub_damage_calc( at<s16>(a2, 38), at<s16>(a1, 48), at<s16>(a1, 50), P(a1 + 8), P(a1)));
  v5 = at<u32>(a1, 68);
  v6 = P((u32*)(G<s32>(0x805ABDF8) + 43896 * at<s16>(a1, 48)));
  if ( v5 != 100 )
    goto LABEL_49;
  v7 = at<s16>(a1, 54);
  v5 = 100;
  if ( v7 == 3 )
  {
    v9 = at<s16>(a1, 56);
    if ( v9 != 124 )
    {
      if ( v9 >= 124 )
      {
        if ( v9 != 159 )
        {
          if ( v9 >= 159 )
          {
            if ( v9 != 197 )
              goto LABEL_49;
          }
          else if ( v9 != 141 && v9 != 138 )
          {
            goto LABEL_49;
          }
        }
      }
      else if ( v9 != 116 )
      {
        if ( v9 >= 116 )
        {
          if ( v9 != 118 )
            goto LABEL_49;
        }
        else if ( v9 != 98 && (v9 > 84 || v9 < 83) )
        {
          goto LABEL_49;
        }
      }
    }
    v5 = at<u32>(a1, 16);
    goto LABEL_49;
  }
  if ( v7 >= 3 )
    goto LABEL_49;
  if ( at<u16>(a1, 54) )
    goto LABEL_49;
  v8 = at<s16>(a1, 56);
  if ( v8 == 108 )
    goto LABEL_49;
  if ( v8 >= 108 )
  {
    if ( v8 != 114 )
    {
      if ( v8 >= 114 )
      {
        if ( v8 != 118 )
          goto LABEL_49;
      }
      else
      {
        if ( v8 == 111 )
        {
          v5 = mem<u32>(v6 + (10812));
          goto LABEL_49;
        }
        if ( v8 > 109 )
          goto LABEL_49;
      }
    }
LABEL_30:
    v5 = at<u32>(a1, 16);
    goto LABEL_49;
  }
  if ( v8 == 24 )
  {
    v5 = 100 * mem<u32>(v6 + (86)) / mem<u32>(v6 + (84)) / 4;
    if ( v5 < 100 )
      v5 = 100;
    if ( v5 > 300 )
      v5 = 300;
    goto LABEL_49;
  }
  if ( v8 >= 24 )
  {
    if ( v8 >= 75 )
    {
      if ( v8 < 97 )
        goto LABEL_49;
    }
    else if ( v8 < 73 )
    {
      goto LABEL_49;
    }
    goto LABEL_30;
  }
  if ( v8 == 15 )
  {
    v5 = (5 * mem<u32>(v6 + (10706)) + 5) / 10 + 100;
    goto LABEL_49;
  }
  if ( v8 == 14 )
    goto LABEL_30;
LABEL_49:
  result = (u32)((u64)(1374389535LL * at<u32>(a2, 48) * v5) >> 32) >> 31;
  at<u32>(a2, 48) = P((s32)(at<u32>(a2, 48) * v5) / 100);
  if ( at<u16>(a1, 52) )
  {
    v10 = at<u32>(a2, 48);
    if ( at<s16>(a1, 50) >= 3 )
      result = 25 * v10 / 100;
    else
      result = v10 / 2;
    at<u32>(a2, 48) = P(result);
  }
  return result;
}

// 800F424C btl_wariai_calc__FiiP14BTL_SKILL_DATAP16BTL_JUDGMENT_TBL
s32 btl_wariai_calc(s32 a1, s32 a2, u8* a3, u8* a4) {
    s32 v4 = 0;
    u32* v5 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;

  v4 = at<u16>(a3, 22) & 0xF0;
  v5 = P((u32*)(G<s32>(0x805ABDF8) + 43896 * a2));
  v6 = (s32)(mem<u32>(v5 + (86)) * at<u32>(a3, 4)) / 100;
  if ( v4 == 64 )
  {
    v7 = mem<u32>(v5 + (106));
  }
  else
  {
    if ( (at<u16>(a3, 22) & 0xF0u) >= 0x40 )
      goto LABEL_22;
    if ( v4 == 32 )
    {
      v7 = mem<u32>(v5 + (105));
      if ( v7 != 7 )
      {
        v9 = mem<u32>(v5 + (137));
        if ( (v9 & 0x20) != 0 )
        {
          v7 += 2;
        }
        else if ( (v9 & 0x10) != 0 )
        {
          ++v7;
        }
        if ( v7 >= 7 )
          v7 = 6;
      }
    }
    else
    {
      if ( v4 != 16 )
      {
LABEL_22:
        v7 = mem<u32>(v5 + (107));
        return btl_damage(a2, v6 * mem<s16>(gc<u8>(0x8031B278) + 2 * (v7)) / -100, 0, 3);
      }
      v7 = mem<u32>(v5 + (104));
      if ( v7 != 7 )
      {
        v8 = mem<u32>(v5 + (137));
        if ( (v8 & 8) != 0 )
        {
          v7 += 2;
        }
        else if ( (v8 & 4) != 0 )
        {
          ++v7;
        }
        if ( v7 >= 7 )
          v7 = 6;
      }
    }
  }
  return btl_damage(a2, v6 * mem<s16>(gc<u8>(0x8031B278) + 2 * (v7)) / -100, 0, 3);
}

// 800F43A4 btl_direct_calc__FiiP14BTL_SKILL_DATAP16BTL_JUDGMENT_TBL
s32 btl_direct_calc(s32 a1, s32 a2, u8* a3, u8* a4) {
    u32 v4 = 0;
    s32 v5 = 0;
    u32* v6 = nullptr;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;

  v4 = at<u16>(a3, 22) & 0xF0;
  v5 = at<u32>(a3, 4);
  v6 = P((u32*)(G<s32>(0x805ABDF8) + 43896 * a2));
  if ( v4 == 64 )
  {
    v7 = mem<u32>(v6 + (106));
  }
  else
  {
    if ( v4 >= 0x40 )
      goto LABEL_22;
    if ( v4 == 32 )
    {
      v7 = mem<u32>(v6 + (105));
      if ( v7 != 7 )
      {
        v9 = mem<u32>(v6 + (137));
        if ( (v9 & 0x20) != 0 )
        {
          v7 += 2;
        }
        else if ( (v9 & 0x10) != 0 )
        {
          ++v7;
        }
        if ( v7 >= 7 )
          v7 = 6;
      }
    }
    else
    {
      if ( v4 != 16 )
      {
LABEL_22:
        v7 = mem<u32>(v6 + (107));
        return btl_damage(a2, v5 * mem<s16>(gc<u8>(0x8031B278) + 2 * (v7)) / -100, 0, 3);
      }
      v7 = mem<u32>(v6 + (104));
      if ( v7 != 7 )
      {
        v8 = mem<u32>(v6 + (137));
        if ( (v8 & 8) != 0 )
        {
          v7 += 2;
        }
        else if ( (v8 & 4) != 0 )
        {
          ++v7;
        }
        if ( v7 >= 7 )
          v7 = 6;
      }
    }
  }
  return btl_damage(a2, v5 * mem<s16>(gc<u8>(0x8031B278) + 2 * (v7)) / -100, 0, 3);
}

// 800F44DC btl_status_calc__FiiP14BTL_SKILL_DATAP16BTL_JUDGMENT_TBL
s32 btl_status_calc(s32 a1, s32 a2, u8* a3, u8* a4) {
    s32 v6 = 0;
    u32* v7 = nullptr;
    s32 v8 = 0;
    s32 result = 0;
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

  v6 = 43896 * a2;
  v7 = P((u32*)(G<s32>(0x805ABDF8) + 43896 * a2));
  if ( mem<u32>(v7 + (146)) )
  {
    if ( at<u16>(a4, 22) == 4 )
    {
      v8 = at<s16>(a4, 24);
      if ( v8 < 14 && v8 >= 10 )
        return b_damage_mess_entry(a2, 14, 0, 0);
    }
  }
  if ( (at<u16>(a3, 24) & 0xF000) != 0 )
  {
    at<u16>(a4, 30) = 1;
    v10 = at<u16>(a3, 22) & 0xF0;
    if ( v10 == 64 )
    {
      result = mem<u32>(v7 + (106));
    }
    else
    {
      if ( (at<u16>(a3, 22) & 0xF0u) >= 0x40 )
        goto LABEL_29;
      if ( v10 == 32 )
      {
        result = mem<u32>(v7 + (105));
        if ( result != 7 )
        {
          v12 = mem<u32>(v7 + (137));
          if ( (v12 & 0x20) != 0 )
          {
            result += 2;
          }
          else if ( (v12 & 0x10) != 0 )
          {
            ++result;
          }
          if ( result >= 7 )
            result = 6;
        }
        goto LABEL_30;
      }
      if ( (at<u16>(a3, 22) & 0xF0u) < 0x20 && v10 == 16 )
      {
        result = mem<u32>(v7 + (104));
        if ( result != 7 )
        {
          v11 = mem<u32>(v7 + (137));
          if ( (v11 & 8) != 0 )
          {
            result += 2;
          }
          else if ( (v11 & 4) != 0 )
          {
            ++result;
          }
          if ( result >= 7 )
            result = 6;
        }
      }
      else
      {
LABEL_29:
        result = mem<u32>(v7 + (107));
      }
    }
LABEL_30:
    if ( result < 6 )
    {
      if ( (at<u16>(a3, 24) & 0x8000) != 0 )
      {
        v13 = at<u32>(a3, 8);
        v14 = G<s32>(0x805ABDF8) + v6;
        mem<u16>(v14 + 528) = P(mem<u16>(G<s32>(0x805ABDF8) + v6 + 528) + v13);
        if ( mem<s16>(v14 + 528) < 50 )
          mem<u16>(v14 + 528) = 50;
        if ( mem<s16>(v14 + 528) > 150 )
          mem<u16>(v14 + 528) = 150;
        v15 = mem<s16>(v14 + 528);
        if ( v15 == 50 )
        {
          result = b_damage_mess_entry(a2, 15, -1000, 0);
        }
        else if ( v15 == 150 )
        {
          result = b_damage_mess_entry(a2, 15, 1000, 0);
        }
        else
        {
          result = b_damage_mess_entry(a2, 15, v13, 0);
        }
        if ( v13 >= 0 )
          Se_On(0, 135, 0);
        if ( a2 < 3 && v13 < 0 )
        {
          result = b_max_counter_check(++mem<s32>(gc<u8>(0x804A38E0)));
          mem<s32>(gc<u8>(0x804A38E0)) = P(result);
          if ( result >= 30 )
            flag_on(1314);
        }
      }
      if ( (at<u16>(a3, 24) & 0x4000) != 0 )
      {
        v16 = at<u32>(a3, 8);
        v17 = G<s32>(0x805ABDF8) + v6;
        mem<u16>(v17 + 530) = P(mem<u16>(G<s32>(0x805ABDF8) + v6 + 530) + v16);
        if ( mem<s16>(v17 + 530) < 50 )
          mem<u16>(v17 + 530) = 50;
        if ( mem<s16>(v17 + 530) > 150 )
          mem<u16>(v17 + 530) = 150;
        v18 = mem<s16>(v17 + 530);
        if ( v18 == 50 )
        {
          result = b_damage_mess_entry(a2, 16, -1000, 0);
        }
        else if ( v18 == 150 )
        {
          result = b_damage_mess_entry(a2, 16, 1000, 0);
        }
        else
        {
          result = b_damage_mess_entry(a2, 16, v16, 0);
        }
        if ( v16 >= 0 )
          Se_On(0, 135, 0);
        if ( a2 < 3 && v16 < 0 )
        {
          result = b_max_counter_check(++mem<s32>(gc<u8>(0x804A38E0)));
          mem<s32>(gc<u8>(0x804A38E0)) = P(result);
          if ( result >= 30 )
            flag_on(1314);
        }
      }
      if ( (at<u16>(a3, 24) & 0x2000) != 0 )
      {
        v19 = at<u32>(a3, 8);
        v20 = G<s32>(0x805ABDF8) + v6;
        mem<u16>(v20 + 532) = P(mem<u16>(G<s32>(0x805ABDF8) + v6 + 532) + v19);
        if ( mem<s16>(v20 + 532) < 50 )
          mem<u16>(v20 + 532) = 50;
        if ( mem<s16>(v20 + 532) > 150 )
          mem<u16>(v20 + 532) = 150;
        v21 = mem<s16>(v20 + 532);
        if ( v21 == 50 )
        {
          result = b_damage_mess_entry(a2, 17, -1000, 0);
        }
        else if ( v21 == 150 )
        {
          result = b_damage_mess_entry(a2, 17, 1000, 0);
        }
        else
        {
          result = b_damage_mess_entry(a2, 17, v19, 0);
        }
        if ( v19 >= 0 )
          Se_On(0, 135, 0);
        if ( a2 < 3 && v19 < 0 )
        {
          result = b_max_counter_check(++mem<s32>(gc<u8>(0x804A38E0)));
          mem<s32>(gc<u8>(0x804A38E0)) = P(result);
          if ( result >= 30 )
            flag_on(1314);
        }
      }
      if ( (at<u16>(a3, 24) & 0x1000) != 0 )
      {
        v22 = at<u32>(a3, 8);
        v23 = G<s32>(0x805ABDF8) + v6;
        mem<u16>(v23 + 534) = P(mem<u16>(G<s32>(0x805ABDF8) + v6 + 534) + v22);
        if ( mem<s16>(v23 + 534) < 50 )
          mem<u16>(v23 + 534) = 50;
        if ( mem<s16>(v23 + 534) > 150 )
          mem<u16>(v23 + 534) = 150;
        v24 = mem<s16>(v23 + 534);
        if ( v24 == 50 )
        {
          b_damage_mess_entry(a2, 18, -1000, 0);
        }
        else if ( v24 == 150 )
        {
          b_damage_mess_entry(a2, 18, 1000, 0);
        }
        else
        {
          b_damage_mess_entry(a2, 18, v22, 0);
        }
        result = b_speed_reel_cheange_req();
        if ( v22 >= 0 )
          Se_On(0, 135, 0);
        if ( a2 < 3 && v22 < 0 )
        {
          result = b_max_counter_check(++mem<s32>(gc<u8>(0x804A38E0)));
          mem<s32>(gc<u8>(0x804A38E0)) = P(result);
          if ( result >= 30 )
            { flag_on(1314); return 0; }
        }
      }
    }
    return result;
  }
  v25 = mem<u32>(v7 + (134));
  if ( (v25 & 1) != 0 )
    return b_damage_mess_entry(a2, 14, 0, 0);
  mem<u32>(v7 + (134)) = P(v25 | 1);
  mem<u32>(v7 + (135)) = 10;
  b_speed_reel_cheange_req();
  b_damage_mess_entry(a2, 19, 0, 0);
  b_damage_mess_entry(a2, 20, 0, 0);
  b_damage_mess_entry(a2, 21, 0, 0);
  return b_damage_mess_entry(a2, 22, 0, 0);
}

// 800F4ACC btl_repair_calc__FiiP14BTL_SKILL_DATAP16BTL_JUDGMENT_TBL
s32 btl_repair_calc(s32 a1, s32 a2, u8* a3, u8* a4) {
    s32 result = 0;
    s32 v7 = 0;
    s16 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;

  result = 43896 * a1;
  v7 = 0;
  v8 = at<u16>(a3, 24);
  v9 = G<s32>(0x805ABDF8) + result;
  v10 = G<s32>(0x805ABDF8) + 43896 * a2;
  if ( (v8 & 0xF8) != 0 )
  {
    if ( (v8 & 8) != 0 && (mem<u32>(v10 + 552) & 0x10) != 0 )
    {
      result = b_absolute_zero_check(P((u8*)v10));
      if ( !result )
      {
        v7 = 1;
        mem<u32>(v10 + 552) &= ~0x10u;
      }
    }
    if ( (at<u16>(a3, 24) & 0x10) != 0 )
    {
      result = mem<u32>(v10 + 552);
      if ( (result & 8) != 0 )
      {
        v7 = 1;
        mem<u32>(v10 + 552) = P(result & 0xFFFFFFF7);
      }
    }
    if ( (at<u16>(a3, 24) & 0x20) != 0 )
    {
      result = mem<u32>(v10 + 552);
      if ( (result & 4) != 0 )
      {
        v7 = 1;
        mem<u32>(v10 + 552) = P(result & 0xFFFFFFFB);
        mem<u16>(v10 + 238) &= ~1u;
      }
    }
    if ( (at<u16>(a3, 24) & 0x40) != 0 && (mem<u32>(v10 + 552) & 2) != 0 )
    {
      result = b_speed_reel_cheange_req();
      v7 = 1;
      mem<u32>(v10 + 552) &= ~2u;
    }
    if ( (at<u16>(a3, 24) & 0x80) != 0 )
    {
      result = mem<u32>(v10 + 552);
      if ( (result & 1) != 0 )
      {
        v7 = 1;
        mem<u32>(v10 + 552) = P(result & 0xFFFFFFFE);
      }
    }
    if ( v7 == 1 )
      return b_damage_mess_entry(a2, 3, 0, 0);
  }
  else
  {
    b_format(P((u8*)v10));
    b_mess_entry(mem<s16>(v9 + 12), 0, 70, 1);
    return b_damage_mess_entry(mem<s16>(v10 + 12), 6, 0, 0);
  }
  return result;
}

// 800F4C4C b_item_damage_calc__FiiiP14BTL_SKILL_DATA
s32 b_item_damage_calc(s32 a1, s32 a2, s32 a3, u8* a4) {
    s32 v4 = 0;
    s32 v5 = 0;
    s16 v6 = 0;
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
    s32 v24 = 0;
    s32 v25 = 0;
    s32 v26 = 0;

  v4 = at<u32>(a4, 4);
  v5 = G<s32>(0x805ABDF8) + 43896 * a3;
  if ( a1 )
    v4 = at<u32>(a4, 4) + at<u32>(a4, 4) / 3;
  v6 = at<u16>(a4, 22);
  v7 = v6 & 0xF0;
  if ( v7 == 64 )
  {
    v8 = mem<u32>(v5 + 424);
    goto LABEL_26;
  }
  if ( (v6 & 0xF0u) >= 0x40 )
    goto LABEL_25;
  if ( v7 == 32 )
  {
    v8 = mem<u32>(v5 + 420);
    if ( v8 != 7 )
    {
      v10 = mem<u32>(v5 + 548);
      if ( (v10 & 0x20) != 0 )
      {
        v8 += 2;
      }
      else if ( (v10 & 0x10) != 0 )
      {
        ++v8;
      }
      if ( v8 >= 7 )
        v8 = 6;
    }
  }
  else
  {
    if ( (v6 & 0xF0u) >= 0x20 || v7 != 16 )
    {
LABEL_25:
      v8 = mem<u32>(v5 + 428);
      goto LABEL_26;
    }
    v8 = mem<u32>(v5 + 416);
    if ( v8 != 7 )
    {
      v9 = mem<u32>(v5 + 548);
      if ( (v9 & 8) != 0 )
      {
        v8 += 2;
      }
      else if ( (v9 & 4) != 0 )
      {
        ++v8;
      }
      if ( v8 >= 7 )
        v8 = 6;
    }
  }
LABEL_26:
  v11 = v4 * mem<s16>(gc<u8>(0x8031B278) + 2 * (v8)) / 100;
  if ( (v6 & 7) == 3 )
    goto LABEL_110;
  if ( (v6 & 7u) >= 3 )
  {
    if ( (v6 & 7u) < 5 )
    {
      v12 = mem<u32>(v5 + 440);
      v18 = mem<s16>(v5 + 518);
      v19 = mem<s16>(v5 + 520);
      v20 = mem<s16>(v5 + 516);
      v21 = mem<s16>(v5 + 522);
      if ( v12 != 7 )
      {
        if ( v20 == 49 )
        {
          v12 = 7;
        }
        else
        {
          if ( v20 < 49 && v20 >= 47 )
          {
            v12 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v20 + 6));
            if ( v12 > 5 )
              v12 = 5;
          }
          if ( v18 == 49 )
          {
            v12 = 7;
          }
          else
          {
            if ( v18 < 49 && v18 >= 47 )
            {
              v12 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v18 + 6));
              if ( v12 > 5 )
                v12 = 5;
            }
            if ( v19 == 49 )
            {
              v12 = 7;
            }
            else
            {
              if ( v19 < 49 && v19 >= 47 )
              {
                v12 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v19 + 6));
                if ( v12 > 5 )
                  v12 = 5;
              }
              if ( v21 == 49 )
              {
                v12 = 7;
              }
              else if ( v21 < 49 && v21 >= 47 )
              {
                v12 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v21 + 6));
                if ( v12 > 5 )
                  v12 = 5;
              }
            }
          }
        }
      }
      goto LABEL_111;
    }
LABEL_110:
    v12 = 2;
    goto LABEL_111;
  }
  if ( (v6 & 7) == 1 )
  {
    if ( (mem<u32>(v5 + 548) & 1) != 0 )
    {
      v12 = 1;
    }
    else
    {
      v12 = mem<u32>(v5 + 432);
      v13 = mem<s16>(v5 + 516);
      v24 = mem<s16>(v5 + 518);
      v25 = mem<s16>(v5 + 520);
      v26 = mem<s16>(v5 + 522);
      if ( v12 != 7 )
      {
        if ( v13 == 43 )
        {
          v12 = 7;
        }
        else
        {
          if ( v13 < 43 && v13 >= 41 )
          {
            v12 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v13 + 6));
            if ( v12 > 5 )
              v12 = 5;
          }
          if ( v24 == 43 )
          {
            v12 = 7;
          }
          else
          {
            if ( v24 < 43 && v24 >= 41 )
            {
              v12 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v24 + 6));
              if ( v12 > 5 )
                v12 = 5;
            }
            if ( v25 == 43 )
            {
              v12 = 7;
            }
            else
            {
              if ( v25 < 43 && v25 >= 41 )
              {
                v12 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v25 + 6));
                if ( v12 > 5 )
                  v12 = 5;
              }
              if ( v26 == 43 )
              {
                v12 = 7;
              }
              else if ( v26 < 43 && v26 >= 41 )
              {
                v12 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v26 + 6));
                if ( v12 > 5 )
                  v12 = 5;
              }
            }
          }
        }
      }
    }
  }
  else
  {
    if ( (v6 & 7) == 0 )
      goto LABEL_110;
    v12 = mem<u32>(v5 + 436);
    v14 = mem<s16>(v5 + 518);
    v15 = mem<s16>(v5 + 520);
    v16 = mem<s16>(v5 + 516);
    v17 = mem<s16>(v5 + 522);
    if ( v12 != 7 )
    {
      if ( v16 == 46 )
      {
        v12 = 7;
      }
      else
      {
        if ( v16 < 46 && v16 >= 44 )
        {
          v12 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v16 + 6));
          if ( v12 > 5 )
            v12 = 5;
        }
        if ( v14 == 46 )
        {
          v12 = 7;
        }
        else
        {
          if ( v14 < 46 && v14 >= 44 )
          {
            v12 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v14 + 6));
            if ( v12 > 5 )
              v12 = 5;
          }
          if ( v15 == 46 )
          {
            v12 = 7;
          }
          else
          {
            if ( v15 < 46 && v15 >= 44 )
            {
              v12 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v15 + 6));
              if ( v12 > 5 )
                v12 = 5;
            }
            if ( v17 == 46 )
            {
              v12 = 7;
            }
            else if ( v17 < 46 && v17 >= 44 )
            {
              v12 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v17 + 6));
              if ( v12 > 5 )
                v12 = 5;
            }
          }
        }
      }
    }
  }
LABEL_111:
  v22 = (u64)(1374389535LL * v11 * mem<s16>(gc<u8>(0x8031B288) + 2 * (v12))) >> 32;
  return (v22 >> 5) + ((u32)v22 >> 31);
}

// 800F5190 btl_item_calc__FP17_BTL_JUDGMENT_REQP16BTL_JUDGMENT_TBL
s32 btl_item_calc(u8* a1, u8* a2) {
    s32 v4 = 0;
    u32* v5 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 result = 0;
    s32 v10 = 0;

  mem<u32>(a2) = 1;
  at<u16>(a2, 38) = 0;
  at<u32>(a2, 48) = P(b_item_damage_calc( at<s16>(a2, 38), at<s16>(a1, 48), at<s16>(a1, 50), P(a1 + 8)));
  v4 = at<u32>(a1, 68);
  v5 = P((u32*)(G<s32>(0x805ABDF8) + 43896 * at<s16>(a1, 48)));
  if ( v4 != 100 )
    goto LABEL_48;
  v6 = at<s16>(a1, 54);
  v4 = 100;
  if ( v6 == 3 )
  {
    v8 = at<s16>(a1, 56);
    if ( v8 != 124 )
    {
      if ( v8 >= 124 )
      {
        if ( v8 != 159 )
        {
          if ( v8 >= 159 )
          {
            if ( v8 != 197 )
              goto LABEL_48;
          }
          else if ( v8 != 141 && v8 != 138 )
          {
            goto LABEL_48;
          }
        }
      }
      else if ( v8 != 116 )
      {
        if ( v8 >= 116 )
        {
          if ( v8 != 118 )
            goto LABEL_48;
        }
        else if ( v8 != 98 && (v8 > 84 || v8 < 83) )
        {
          goto LABEL_48;
        }
      }
    }
    v4 = at<u32>(a1, 16);
    goto LABEL_48;
  }
  if ( v6 >= 3 )
    goto LABEL_48;
  if ( at<u16>(a1, 54) )
    goto LABEL_48;
  v7 = at<s16>(a1, 56);
  if ( v7 == 108 )
    goto LABEL_48;
  if ( v7 >= 108 )
  {
    if ( v7 != 114 )
    {
      if ( v7 >= 114 )
      {
        if ( v7 != 118 )
          goto LABEL_48;
      }
      else
      {
        if ( v7 == 111 )
        {
          v4 = mem<u32>(v5 + (10812));
          goto LABEL_48;
        }
        if ( v7 > 109 )
          goto LABEL_48;
      }
    }
LABEL_29:
    v4 = at<u32>(a1, 16);
    goto LABEL_48;
  }
  if ( v7 == 24 )
  {
    v4 = 100 * mem<u32>(v5 + (86)) / mem<u32>(v5 + (84)) / 4;
    if ( v4 < 100 )
      v4 = 100;
    if ( v4 > 300 )
      v4 = 300;
    goto LABEL_48;
  }
  if ( v7 >= 24 )
  {
    if ( v7 >= 75 )
    {
      if ( v7 < 97 )
        goto LABEL_48;
    }
    else if ( v7 < 73 )
    {
      goto LABEL_48;
    }
    goto LABEL_29;
  }
  if ( v7 == 15 )
  {
    v4 = (5 * mem<u32>(v5 + (10706)) + 5) / 10 + 100;
    goto LABEL_48;
  }
  if ( v7 == 14 )
    goto LABEL_29;
LABEL_48:
  result = (u32)((u64)(1374389535LL * at<u32>(a2, 48) * v4) >> 32) >> 31;
  at<u32>(a2, 48) = P((s32)(at<u32>(a2, 48) * v4) / 100);
  if ( at<u16>(a1, 52) )
  {
    v10 = at<u32>(a2, 48);
    if ( at<s16>(a1, 50) >= 3 )
      result = 25 * v10 / 100;
    else
      result = v10 / 2;
    at<u32>(a2, 48) = P(result);
  }
  return result;
}

// 800F5418 btl_damage__Fiiii
s32 btl_damage(s32 a1, s32 a2, s32 a3, s32 a4) {
    s32 v5 = 0;
    char v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 result = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;

  a2 = difficulty_damage(a1, a2);  // port: difficulty
  v5 = a2;
  v7 = a4;
  v8 = G<s32>(0x805ABDF8) + 43896 * a1;
  if ( a2 > 0 && (g_pad[1].held & 0x40) != 0 )
  {
    v9 = 75 * mem<u32>(v8 + 336);
    v5 = v9 / 100;
    if ( v9 % 100 )
      ++v5;
  }
  v5 = cheat_damage(a1, v5, a4);  // port: cheats
  if ( v5 >= 1 )
  {
    mem<u32>(v8 + 552) &= 0xFFFFFFEB;
    mem<u16>(v8 + 238) &= ~1u;
  }
  if ( v5 > 0 && mem<u32>(G<s32>(0x805ABDF8) + 1940960) != 2 && (v7 & 1) != 0 )
    mem<u32>(G<s32>(0x805ABDF8) + 1966080 + 4 * a1 - 28236) += v5;
  if ( mem<u32>(G<s32>(0x805ABDF8) + 1921720) )
  {
    if ( (s32)++mem<u32>(G<s32>(0x805ABDF8) + 1921724) > 255 )
      mem<u32>(G<s32>(0x805ABDF8) + 1921724) = 255;
    mem<u32>(G<s32>(0x805ABDF8) + 1900544 + 4 * a1 + 21184) += v5;
    mem<u32>(G<s32>(0x805ABDF8) + 1921756) += v5;
  }
  result = G<s32>(0x805ABDF8) + 1900544;
  if ( !mem<u32>(G<s32>(0x805ABDF8) + 1921720) || mem<u32>(G<s32>(0x805ABDF8) + 1921716) )
  {
    if ( (v7 & 1) != 0 )
    {
      cheat_damage_apply(a1, v5);  // port: cheats
      v11 = mem<u32>(v8 + 336);
      if ( v11 )
      {
        if ( v11 == -1 )
          mem<u32>(v8 + 336) = 0;
        mem<u32>(v8 + 336) -= v5;
      }
      else
      {
        v5 = abs32(v5);
      }
      if ( a1 >= 3 && mem<u16>(G<s32>(0x805ABDF8) + 589824 + 2 * a1 + 24724) && mem<s32>(v8 + 336) <= 0 )
        mem<u32>(v8 + 336) = 1;
      if ( mem<s32>(v8 + 336) < 0 )
        mem<u32>(v8 + 336) = 0;
      v12 = mem<u32>(v8 + 344);
      if ( (s32)(mem<u32>(v8 + 336)) > v12 )
        mem<u32>(v8 + 336) = P(v12);
      if ( v5 > 0 )
      {
        mem<u32>(v8 + 56) += v5;
        if ( mem<s32>(v8 + 56) > 99999 )
          mem<u32>(v8 + 56) = 99999;
      }
      if ( a1 >= 3 )
      {
        mem<u32>(v8 + 43704) -= v5;
        if ( mem<s32>(v8 + 43704) < 0 )
          mem<u32>(v8 + 43704) = 0;
      }
      if ( a1 < 3 && v5 > 0 )
      {
        mem<s32>(gc<u8>(0x804A2CA4) + 4 * (0)) += v5;
        mem<s32>(gc<u8>(0x804A2CA4) + 4 * (0)) = P(b_max_counter_check(mem<s32>(gc<u8>(0x804A2CA4) + 4 * (0))));
        b_pl05_act_trg_lv_check(mem<s32>(gc<u8>(0x804A2CA4) + 4 * (0)));
      }
    }
    result = G<s32>(0x805ABDF8);
    if ( mem<u32>(G<s32>(0x805ABDF8) + 1921720) )
    {
      v13 = mem<u32>(G<s32>(0x805ABDF8) + 1921716);
      if ( v13 == 1 )
      {
        if ( v5 > 0 )
        {
          v14 = mem<u32>(G<s32>(0x805ABDF8) + 1921724);
          result = (u32)((u64)(1717986919LL * v14) >> 32) >> 31;
          if ( !(v14 % 10) )
          {
            Se_On(0, (s16)((++G<u8>(0x805ABDE0) & 1) + 190), 0);
            return make_efc(74, P(v8 + 156), 0, 0, 0, 0.0f, 0.0f, 0.0f, 1.0f);
          }
        }
        return result;
      }
      if ( v13 == 3 )
        return result;
    }
    if ( (v7 & 2) != 0 )
    {
      if ( v5 >= 0 )
      {
        return b_damage_mess_entry(a1, 10, v5, a3);
      }
      else if ( mem<u32>(v8 + 336) == mem<u32>(v8 + 344) )
      {
        return b_damage_mess_entry(a1, 11, 0, 0);
      }
      else
      {
        return b_damage_mess_entry(a1, 10, v5, 0);
      }
    }
  }
  return result;
}

// 800F57D0 em13_skill123_calc__FP17_BTL_JUDGMENT_REQP16BTL_JUDGMENT_TBL
s32 em13_skill123_calc(u8* a1, u8* a2) {
    u8* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;

  v4 = P(a1 + 8);
  v6 = at<s16>(a1, 50);
  v5 = at<s16>(a1, 48);
  v7 = G<s32>(0x805ABDF8) + 43896 * v5;
  v8 = btl_hit_calc(v5, v6, P(v4));
  mem<u32>(a2) = v8;
  if ( !v8 )
    return b_damage_mess_entry(at<s16>(a1, 50), 14, 0, 0);
  at<u32>(a2, 48) = P(mem<u32>(v7 + 336) * at<u32>(a1, 12) / mem<u32>(v7 + 344));
  at<u32>(a2, 48) = P((s32)(at<u32>(a2, 48) * at<u32>(a1, 16)) / 100);
  btl_damage(at<s16>(a1, 50), at<u32>(a2, 48), 0, 3);
  return b_hit_effect_entry(P(a1));
}

// 800F58B0 sub_800F58B0
s32 sub_800F58B0(s32 a1) {
    s32 v1 = 0;
    s32 result = 0;

  v1 = G<s32>(0x805ABDF8) + 43896 * mem<s16>(a1 + 50);
  result = mem<u32>(v1 + 356) + mem<u32>(v1 + 364);
  mem<u32>(v1 + 356) = P(result);
  mem<u32>(v1 + 364) = 0;
  return result;
}

// 800F58E4 skill008_calc__FP17_BTL_JUDGMENT_REQP16BTL_JUDGMENT_TBL
s32 skill008_calc(u8* a1, u8* a2) {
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
    s32 v25 = 0;
    s32 v26 = 0;
    s32 v27 = 0;

  v3 = at<s16>(a1, 48);
  v4 = at<s16>(a1, 50);
  v5 = G<s32>(0x805ABDF8);
  mem<u32>(a2) = 1;
  at<u32>(a2, 48) = P(mem<u32>(v5 + 43896 * v3 + 336));
  v6 = v5 + 43896 * v4;
  v7 = at<u16>(a1, 30) & 0xF0;
  if ( v7 == 64 )
  {
    v8 = mem<u32>(v6 + 424);
    goto LABEL_24;
  }
  if ( (at<u16>(a1, 30) & 0xF0u) >= 0x40 )
    goto LABEL_23;
  if ( v7 == 32 )
  {
    v8 = mem<u32>(v6 + 420);
    if ( v8 != 7 )
    {
      v10 = mem<u32>(v6 + 548);
      if ( (v10 & 0x20) != 0 )
      {
        v8 += 2;
      }
      else if ( (v10 & 0x10) != 0 )
      {
        ++v8;
      }
      if ( v8 >= 7 )
        v8 = 6;
    }
  }
  else
  {
    if ( (at<u16>(a1, 30) & 0xF0u) >= 0x20 || v7 != 16 )
    {
LABEL_23:
      v8 = mem<u32>(v6 + 428);
      goto LABEL_24;
    }
    v8 = mem<u32>(v6 + 416);
    if ( v8 != 7 )
    {
      v9 = mem<u32>(v6 + 548);
      if ( (v9 & 8) != 0 )
      {
        v8 += 2;
      }
      else if ( (v9 & 4) != 0 )
      {
        ++v8;
      }
      if ( v8 >= 7 )
        v8 = 6;
    }
  }
LABEL_24:
  at<u32>(a2, 48) = P((s32)(at<u32>(a2, 48) * mem<s16>(gc<u8>(0x8031B278) + 2 * (v8))) / 100);
  v11 = at<u16>(a1, 30) & 7;
  if ( v11 == 3 )
    goto LABEL_108;
  if ( (at<u16>(a1, 30) & 7u) >= 3 )
  {
    if ( (at<u16>(a1, 30) & 7u) < 5 )
    {
      v12 = mem<u32>(v6 + 440);
      v18 = mem<s16>(v6 + 518);
      v19 = mem<s16>(v6 + 520);
      v20 = mem<s16>(v6 + 516);
      v21 = mem<s16>(v6 + 522);
      if ( v12 != 7 )
      {
        if ( v20 == 49 )
        {
          v12 = 7;
        }
        else
        {
          if ( v20 < 49 && v20 >= 47 )
          {
            v12 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v20 + 6));
            if ( v12 > 5 )
              v12 = 5;
          }
          if ( v18 == 49 )
          {
            v12 = 7;
          }
          else
          {
            if ( v18 < 49 && v18 >= 47 )
            {
              v12 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v18 + 6));
              if ( v12 > 5 )
                v12 = 5;
            }
            if ( v19 == 49 )
            {
              v12 = 7;
            }
            else
            {
              if ( v19 < 49 && v19 >= 47 )
              {
                v12 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v19 + 6));
                if ( v12 > 5 )
                  v12 = 5;
              }
              if ( v21 == 49 )
              {
                v12 = 7;
              }
              else if ( v21 < 49 && v21 >= 47 )
              {
                v12 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v21 + 6));
                if ( v12 > 5 )
                  v12 = 5;
              }
            }
          }
        }
      }
      goto LABEL_109;
    }
LABEL_108:
    v12 = 2;
    goto LABEL_109;
  }
  if ( v11 == 1 )
  {
    if ( (mem<u32>(v6 + 548) & 1) != 0 )
    {
      v12 = 1;
    }
    else
    {
      v12 = mem<u32>(v6 + 432);
      v13 = mem<s16>(v6 + 516);
      v25 = mem<s16>(v6 + 518);
      v26 = mem<s16>(v6 + 520);
      v27 = mem<s16>(v6 + 522);
      if ( v12 != 7 )
      {
        if ( v13 == 43 )
        {
          v12 = 7;
        }
        else
        {
          if ( v13 < 43 && v13 >= 41 )
          {
            v12 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v13 + 6));
            if ( v12 > 5 )
              v12 = 5;
          }
          if ( v25 == 43 )
          {
            v12 = 7;
          }
          else
          {
            if ( v25 < 43 && v25 >= 41 )
            {
              v12 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v25 + 6));
              if ( v12 > 5 )
                v12 = 5;
            }
            if ( v26 == 43 )
            {
              v12 = 7;
            }
            else
            {
              if ( v26 < 43 && v26 >= 41 )
              {
                v12 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v26 + 6));
                if ( v12 > 5 )
                  v12 = 5;
              }
              if ( v27 == 43 )
              {
                v12 = 7;
              }
              else if ( v27 < 43 && v27 >= 41 )
              {
                v12 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v27 + 6));
                if ( v12 > 5 )
                  v12 = 5;
              }
            }
          }
        }
      }
    }
  }
  else
  {
    if ( (at<u16>(a1, 30) & 7) == 0 )
      goto LABEL_108;
    v12 = mem<u32>(v6 + 436);
    v14 = mem<s16>(v6 + 518);
    v15 = mem<s16>(v6 + 520);
    v16 = mem<s16>(v6 + 516);
    v17 = mem<s16>(v6 + 522);
    if ( v12 != 7 )
    {
      if ( v16 == 46 )
      {
        v12 = 7;
      }
      else
      {
        if ( v16 < 46 && v16 >= 44 )
        {
          v12 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v16 + 6));
          if ( v12 > 5 )
            v12 = 5;
        }
        if ( v14 == 46 )
        {
          v12 = 7;
        }
        else
        {
          if ( v14 < 46 && v14 >= 44 )
          {
            v12 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v14 + 6));
            if ( v12 > 5 )
              v12 = 5;
          }
          if ( v15 == 46 )
          {
            v12 = 7;
          }
          else
          {
            if ( v15 < 46 && v15 >= 44 )
            {
              v12 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v15 + 6));
              if ( v12 > 5 )
                v12 = 5;
            }
            if ( v17 == 46 )
            {
              v12 = 7;
            }
            else if ( v17 < 46 && v17 >= 44 )
            {
              v12 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v17 + 6));
              if ( v12 > 5 )
                v12 = 5;
            }
          }
        }
      }
    }
  }
LABEL_109:
  at<u32>(a2, 48) = P((s32)(at<u32>(a2, 48) * mem<s16>(gc<u8>(0x8031B288) + 2 * (v12))) / 100);
  if ( at<u16>(a1, 52) )
  {
    v22 = at<u32>(a2, 48);
    if ( at<s16>(a1, 50) >= 3 )
      v23 = 25 * v22 / 100;
    else
      v23 = v22 / 2;
    at<u32>(a2, 48) = P(v23);
  }
  btl_damage(at<s16>(a1, 50), at<u32>(a2, 48), 0, 3);
  return b_hit_effect_entry(P(a1));
}

// 800F5EB0 btl_calc__FP17_BTL_JUDGMENT_REQP16BTL_JUDGMENT_TBL
s32 btl_calc(u8* a1, u8* a2) {
    u8* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    s16 v7 = 0;
    s32 v8 = 0;
    s16 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    u32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;

  v4 = P(a1 + 8);
  v5 = G<s32>(0x805ABDF8) + 43896 * at<s16>(a1, 50);
  gc_memset(P((s32)a2), 0, 64);
  if ( (at<u16>(v4, 28) & 0x4000) != 0 )
  {
    v6 = 0;
  }
  else if ( mem<u32>(v5 + 580) )
  {
    v6 = 1;
  }
  else
  {
    v7 = at<u16>(v4, 22);
    if ( (v7 & 0x10) != 0 )
    {
      v8 = mem<u32>(v5 + 396);
    }
    else if ( (v7 & 0x20) != 0 )
    {
      v8 = mem<u32>(v5 + 400);
    }
    else if ( (v7 & 0x40) != 0 )
    {
      v8 = mem<u32>(v5 + 404);
    }
    else
    {
      v8 = mem<u32>(v5 + 408);
    }
    if ( mem<u16>(v5 + 516) == 71 )
      v8 += mem<s32>(gc<u8>(0x80325C68));
    if ( mem<u16>(v5 + 518) == 71 )
      v8 += mem<s32>(gc<u8>(0x80325C68));
    if ( mem<u16>(v5 + 520) == 71 )
      v8 += mem<s32>(gc<u8>(0x80325C68));
    if ( mem<u16>(v5 + 522) == 71 )
      v8 += mem<s32>(gc<u8>(0x80325C68));
    if ( v8 )
      v6 = v8 >= game_rand() % 100 + 1;
    else
      v6 = 0;
  }
  at<u16>(a1, 52) = P(v6);
  at<u16>(a2, 4) = P(at<u16>(a1, 30));
  at<u16>(a2, 40) = P(at<u16>(a1, 52));
  at<u16>(a2, 22) = P(at<u16>(a1, 54));
  at<u16>(a2, 24) = P(at<u16>(a1, 56));
  at<u16>(a2, 26) = P(at<u16>(a1, 58));
  at<u16>(a2, 28) = P(at<u16>(a1, 60));
  at<u16>(a2, 46) = P(at<u16>(a1, 72));
  at<u16>(a2, 12) = P(mem<u32>(G<s32>(0x805ABDF8) + 1940960));
  at<u32>(a2, 52) = P(at<u32>(a1, 64));
  at<u32>(a2, 56) = P(at<s16>(a1, 48));
  at<u32>(a2, 60) = 0;
  at<u32>(a2, 48) = 0;
  if ( at<s16>(a1, 50) >= 3 && !mem<u32>(v5 + 336) )
    at<u32>(a2, 60) = 1;
  btl_pre_calc(P(a1), P(a2));
  if ( (at<u16>(v4, 16) & 0x1000) != 0 )
    at<u16>(a2, 10) = 1;
  mem<u32>(a2) = -1;
  at<u16>(a2, 42) = 0;
  v9 = at<u16>(v4, 28);
  if ( (v9 & 0x83) != 0 )
  {
    if ( (v9 & 1) != 0 )
    {
      btl_main_calc(P(a1), P(a2));
      btl_dmg_post_calc(P(a1), P(a2));
      v10 = at<s16>(a1, 50);
      v11 = G<s32>(0x805ABDF8) + 43896 * v10;
      if ( mem<u32>(a2) )
      {
        if ( at<s32>(a2, 48) > 0 && v10 < 3 )
        {
          v12 = b_absolute_zero_check(P((u8*)(G<s32>(0x805ABDF8) + 43896 * v10)))
             || pl_fm_equip_check(mem<s16>(v11 + 2), 73) != 0;
          if ( v12 && 5 * mem<u32>(v11 + 324) >= at<u32>(a2, 48) )
            at<u32>(a2, 48) = 0;
        }
      }
    }
    if ( (at<u16>(v4, 28) & 2) != 0 )
    {
      btl_sub_calc(P(a1), P(a2));
      btl_dmg_post_calc(P(a1), P(a2));
      v13 = at<s16>(a1, 50);
      v14 = G<s32>(0x805ABDF8) + 43896 * v13;
      if ( mem<u32>(a2) )
      {
        if ( at<s32>(a2, 48) > 0 && v13 < 3 )
        {
          v15 = b_absolute_zero_check(P((u8*)(G<s32>(0x805ABDF8) + 43896 * v13)))
             || pl_fm_equip_check(mem<s16>(v14 + 2), 73) != 0;
          if ( v15 && 5 * mem<u32>(v14 + 324) >= at<u32>(a2, 48) )
            at<u32>(a2, 48) = 0;
        }
      }
    }
    if ( (at<u16>(v4, 28) & 0x80) != 0 )
    {
      btl_item_calc(P(a1), P(a2));
      at<u16>(a2, 14) = 1;
    }
    if ( mem<u32>(a2) )
    {
      at<u16>(a2, 34) = P(b_jakuten_check(P(a1)));
      btl_damage(at<s16>(a1, 50), at<u32>(a2, 48), at<s16>(a2, 34), 3);
      if ( at<u16>(a2, 38) )
      {
        make_efc( 60, P(v5 + 156), 0, P(v5 + 42600), 0, (f32)(mem<f32>(v5 + 72) + mem<f32>(v5 + 84)), (f32)(mem<f32>(v5 + 76) + mem<f32>(v5 + 88)), (f32)(mem<f32>(v5 + 80) + mem<f32>(v5 + 92)), 1.0f);
        b_damage_mess_entry(at<s16>(a1, 50), 1, at<u32>(a2, 48), 0);
      }
      b_hit_effect_entry(P(a1));
      at<u16>(a2, 42) = P(at<u16>(a2, 40));
    }
    else
    {
      b_damage_mess_entry(at<s16>(a1, 50), 14, 0, 0);
    }
  }
  if ( (at<u16>(v4, 28) & 4) != 0 && at<u16>(a1, 58) == 1 && mem<s32>(v5 + 336) > 0 )
  {
    at<u16>(a2, 42) = P(at<u16>(a2, 40));
    if ( (at<u16>(v4, 24) & 4) != 0 )
    {
      at<u16>(a2, 6) = 1;
      if ( (at<u16>(v4, 28) & 1) != 0 )
      {
        if ( at<u16>(a1, 52) )
          b_damage_mess_entry(at<s16>(a1, 50), 2, 0, 0);
        else
          b_crush_check(at<s16>(a1, 48), at<s16>(a1, 50), P(a2), P(v4));
      }
      else
      {
        at<u16>(a2, 36) = 1;
        if ( at<u16>(a1, 52) )
          b_damage_mess_entry(at<s16>(a1, 50), 2, 0, 0);
        else
          b_crush_check(at<s16>(a1, 48), at<s16>(a1, 50), P(a2), P(v4));
        if ( !at<u16>(a2, 8) )
          b_damage_mess_entry(at<s16>(a1, 50), 14, 0, 0);
      }
    }
    if ( (at<u16>(v4, 24) & 0x20) != 0 && mem<u32>(a2) )
      b_ice_check(at<s16>(a1, 48), at<s16>(a1, 50), P(a2), P(v4));
    if ( (at<u16>(v4, 24) & 0x40) != 0 && mem<u32>(a2) )
      b_bind_check(at<s16>(a1, 48), at<s16>(a1, 50), P(a2), P(v4));
    if ( (at<u16>(v4, 24) & 8) != 0 && mem<u32>(a2) )
      b_bousou_check(at<s16>(a1, 48), at<s16>(a1, 50), P(a2), P(v4));
    if ( (at<u16>(v4, 24) & 0x10) != 0 && mem<u32>(a2) )
      b_blind_check(at<s16>(a1, 48), at<s16>(a1, 50), P(a2), P(v4));
    if ( (at<u16>(v4, 24) & 0x80) != 0 && mem<u32>(a2) )
      b_virus_check(at<s16>(a1, 48), at<s16>(a1, 50), P(a2), P(v4));
    if ( (at<u16>(v4, 24) & 0x8000) != 0 && mem<u32>(a2) )
      b_str_down_check(at<s16>(a1, 48), at<s16>(a1, 50), P(v4), P(a2));
    if ( (at<u16>(v4, 24) & 0x4000) != 0 && mem<u32>(a2) )
      b_armor_down_check(at<s16>(a1, 48), at<s16>(a1, 50), P(v4), P(a2));
    if ( (at<u16>(v4, 24) & 0x2000) != 0 && mem<u32>(a2) )
      b_shield_down_check(at<s16>(a1, 48), at<s16>(a1, 50), P(v4), P(a2));
    if ( (at<u16>(v4, 24) & 0x1000) != 0 && mem<u32>(a2) )
      b_speed_down_check(at<s16>(a1, 48), at<s16>(a1, 50), P(v4), P(a2));
    if ( (at<u16>(v4, 24) & 0xF000) != 0 )
      at<u16>(a2, 32) = 1;
  }
  if ( (at<u16>(v4, 28) & 4) != 0 && mem<s32>(v5 + 336) > 0 )
  {
    if ( (at<u16>(v4, 24) & 0x400) != 0 )
      b_we_drain_check(at<s16>(a1, 48), at<s16>(a1, 50), P(v4), P(a2));
    if ( (at<u16>(v4, 24) & 0x800) != 0 )
    {
      b_le_drain_check(at<s16>(a1, 48), at<s16>(a1, 50), P(v4), P(a2));
      if ( (at<u16>(a1, 36) & 0x100) != 0 )
        b_le_drain_custom(P(a1), P(a2));
    }
  }
  if ( (at<u16>(v4, 28) & 8) != 0 )
    btl_wariai_calc(at<s16>(a1, 48), at<s16>(a1, 50), P(v4), P(a2));
  if ( (at<u16>(v4, 28) & 0x10) != 0 )
    btl_repair_calc(at<s16>(a1, 48), at<s16>(a1, 50), P(v4), P(a2));
  if ( (at<u16>(v4, 28) & 0x20) != 0 )
  {
    if ( at<u16>(a1, 54) == 3 && at<u16>(a1, 56) == 146 )
      btl_status_calc(at<s16>(a1, 48), at<s16>(a1, 48), P(v4), P(a2));
    else
      btl_status_calc(at<s16>(a1, 48), at<s16>(a1, 50), P(v4), P(a2));
  }
  if ( (at<u16>(v4, 28) & 0x40) != 0 )
    btl_direct_calc(at<s16>(a1, 48), at<s16>(a1, 50), P(v4), P(a2));
  if ( (at<u16>(v4, 28) & 0x100) != 0 )
  {
    v16 = mem<u32>(a1 + 4 * 11);
    if ( v16 )
      call_fn<void>(v16, a1, a2);
  }
  v17 = at<s16>(a1, 48);
  if ( v17 != at<s16>(a1, 50) )
    mem<u32>(G<s32>(0x805ABDF8) + 43896 * v17 + 544) = 0;
  v18 = 0;
  if ( at<u16>(a1, 54) == 3 )
    v18 = at<s16>(a1, 56) == 56;
  if ( v18 )
  {
    v19 = G<s32>(0x805ABDF8) + 43896 * at<s16>(a1, 50);
    ++mem<u32>(v19 + 544);
    v20 = G<s32>(0x805ABDF8) + 43896 * at<s16>(a1, 50);
    if ( mem<s32>(v20 + 544) > 2 )
      mem<u32>(v20 + 544) = 2;
    v21 = at<s16>(a1, 50);
    if ( mem<u32>(G<s32>(0x805ABDF8) + 43896 * v21 + 544) == 1 )
      b_damage_mess_entry(v21, 4, 0, 0);
    else
      b_damage_mess_entry(v21, 5, 0, 0);
  }
  if ( at<u16>(a2, 42) )
  {
    Se_On(0, 253, 0);
    make_efc(135, P(v5 + 156), 0, P(v5 + 42600), 0, 0.0f, 0.0f, 0.0f, 1.0f);
  }
  return b_virvration(P(a2));
}
