// shop.o: draft translation, see work/tools/dec2cpp.py.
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

// 800CD7C4 shop_search_num__Fiii
s32 shop_search_num(s32 a1, s32 a2, s32 a3) {
    u16* v3 = nullptr;
    s32 v4 = 0;
    u16* v5 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;

  v4 = 0;
  if ( a2 == 2 )
  {
    v4 = 50;
    v3 = P((u16*)(gc<u8>(0x804A3698)));
  }
  else if ( a2 >= 2 )
  {
    if ( a2 < 4 )
    {
      v4 = 100;
      v3 = P((gc<u8>(0x804A3328)));
    }
  }
  else if ( a2 )
  {
    if ( a2 >= 0 )
    {
      v4 = 120;
      v3 = P((u16*)(gc<u8>(0x804A34B8)));
    }
  }
  else
  {
    v4 = 32;
    v3 = P((u16*)(gc<u8>(0x804A32A8)));
  }
  v5 = P(v3);
  v6 = 0;
  v7 = v4;
  if ( v4 <= 0 )
    return 0;
  while ( 1 )
  {
    if ( a1 == mem<u16>(v5) )
    {
      if ( !a3 )
        return hibyte(mem<u16>(v3 + (2 * v6 + 1)));
      if ( a3 == 1 )
        return lobyte(mem<u16>(v3 + (2 * v6 + 1)));
      if ( a3 == 2 )
        break;
    }
    v5 += 2;
    ++v6;
    if ( !--v7 )
      return 0;
  }
  return hibyte(mem<u16>(v3 + (2 * v6 + 1))) + lobyte(mem<u16>(v3 + (2 * v6 + 1)));
}

// 800CD8C0 shop_nandemo_list__FiPi
s32 shop_nandemo_list(s32 a1, s32* a2) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32* v4 = nullptr;
    u32* v5 = nullptr;
    s32 v6 = 0;
    s32* v7 = nullptr;
    s32 jj = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 kk = 0;
    s32* v12 = nullptr;
    u32* v13 = nullptr;
    s32 v14 = 0;
    s32* v15 = nullptr;
    s32 n = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 ii = 0;
    s32* v20 = nullptr;
    u32* v21 = nullptr;
    s32 v22 = 0;
    s32* v23 = nullptr;
    s32 i = 0;
    s32 v25 = 0;
    s32 v26 = 0;
    s32 j = 0;
    s32* v28 = nullptr;
    u32* v29 = nullptr;
    s32 v30 = 0;
    s32* v31 = nullptr;
    s32 k = 0;
    s32 v33 = 0;
    s32 v34 = 0;
    s32 m = 0;
    s32* v36 = nullptr;
    s32 mm = 0;
    s32 v38 = 0;
    s32* v39 = nullptr;
    s32 v40 = 0;
    s32 v41 = 0;

  v2 = 0;
  v3 = g_scenario - 2;
  if ( a1 == 2 )
  {
    v20 = P(a2);
    v21 = P((gc<u8>(0x80317580)));
    v22 = g_scenario - 2;
    if ( v3 > 0 )
    {
      do
      {
        v23 = P(v20);
        for ( i = 0; i < 16; ++i )
        {
          v25 = mem<u32>(v21 + (i));
          if ( v25 == -1 )
          {
            i = 16;
          }
          else
          {
            v26 = 0;
            for ( j = 0; j < v2; ++j )
            {
              if ( mem<s32>(a2 + (j)) == mem<u32>(v21 + (i)) )
              {
                j = v2;
                ++v26;
              }
            }
            if ( !v26 )
            {
              mem<s32>(v23++) = P(v25);
              ++v20;
              ++v2;
            }
          }
        }
        v21 += 16;
        --v22;
      }
      while ( v22 );
    }
  }
  else if ( a1 >= 2 )
  {
    if ( a1 < 4 )
    {
      v28 = P(a2);
      v29 = P((gc<u8>(0x80317800)));
      v30 = g_scenario - 2;
      if ( v3 > 0 )
      {
        do
        {
          v31 = P(v28);
          for ( k = 0; k < 16; ++k )
          {
            v33 = mem<u32>(v29 + (k));
            if ( v33 == -1 )
            {
              k = 16;
            }
            else
            {
              v34 = 0;
              for ( m = 0; m < v2; ++m )
              {
                if ( mem<s32>(a2 + (m)) == mem<u32>(v29 + (k)) )
                {
                  m = v2;
                  ++v34;
                }
              }
              if ( !v34 )
              {
                mem<s32>(v31++) = P(v33);
                ++v28;
                ++v2;
              }
            }
          }
          v29 += 16;
          --v30;
        }
        while ( v30 );
      }
    }
  }
  else if ( a1 )
  {
    if ( a1 >= 0 )
    {
      v12 = P(a2);
      v13 = P((gc<u8>(0x80317300)));
      v14 = g_scenario - 2;
      if ( v3 > 0 )
      {
        do
        {
          v15 = P(v12);
          for ( n = 0; n < 16; ++n )
          {
            v17 = mem<u32>(v13 + (n));
            if ( v17 == -1 )
            {
              n = 16;
            }
            else
            {
              v18 = 0;
              for ( ii = 0; ii < v2; ++ii )
              {
                if ( mem<s32>(a2 + (ii)) == mem<u32>(v13 + (n)) )
                {
                  ii = v2;
                  ++v18;
                }
              }
              if ( !v18 )
              {
                mem<s32>(v15++) = P(v17);
                ++v12;
                ++v2;
              }
            }
          }
          v13 += 16;
          --v14;
        }
        while ( v14 );
      }
    }
  }
  else
  {
    v4 = P(a2);
    v5 = P((gc<u8>(0x80317080)));
    v6 = g_scenario - 2;
    if ( v3 > 0 )
    {
      do
      {
        v7 = P(v4);
        for ( jj = 0; jj < 16; ++jj )
        {
          v9 = mem<u32>(v5 + (jj));
          if ( v9 == -1 )
          {
            jj = 16;
          }
          else
          {
            v10 = 0;
            for ( kk = 0; kk < v2; ++kk )
            {
              if ( mem<s32>(a2 + (kk)) == mem<u32>(v5 + (jj)) )
              {
                kk = v2;
                ++v10;
              }
            }
            if ( !v10 )
            {
              mem<s32>(v7++) = P(v9);
              ++v4;
              ++v2;
            }
          }
        }
        v5 += 16;
        --v6;
      }
      while ( v6 );
    }
  }
  v36 = P(a2);
  for ( mm = 0; mm < v2; ++mm )
  {
    v38 = mm + 1;
    v39 = P((a2 + (mm + 1)));
    v40 = v2 - (mm + 1);
    if ( mm + 1 < v2 )
    {
      do
      {
        v41 = mem<s32>(v36);
        if ( mem<s32>(v36) > mem<s32>(v39) )
        {
          mem<s32>(v36) = P(mem<s32>(v39));
          mem<s32>(v39) = P(v41);
        }
        ++v39;
        ++v38;
        --v40;
      }
      while ( v40 );
    }
    ++v36;
  }
  mem<s32>(a2 + (v2)) = -1;
  return v2;
}

// 800CDBF0 shop_disp_spkazu__Fiiiii
s32 shop_disp_spkazu(s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    alignas(8) u8 frame_[144] = {};  // original stack layout
    char (&v12)[32] = *reinterpret_cast<char (*)[32]>(frame_ + 8);
    s32 (&v13)[4] = *reinterpret_cast<s32 (*)[4]>(frame_ + 40);
    s32& v14 = *reinterpret_cast<s32*>(frame_ + 44);
    s32& v15 = *reinterpret_cast<s32*>(frame_ + 48);
    s32 v5 = 0;
    s16 v6 = 0;
    s16 v7 = 0;
    u32 v9 = 0;
    char* v10 = nullptr;
    s32 i = 0;

  v5 = a1;
  v6 = a2;
  v7 = a3;
  v9 = -1;
  if ( a5 )
  {
    switch ( a5 )
    {
      case -1:
        a1 = -65536;
        v9 = -65281;
        break;
      case -2:
        a1 = -4587520;
        v9 = -4574465;
        break;
      case -3:
        a1 = -16711680;
        v9 = -16743681;
        break;
      case -4:
        a1 = 16580608;
        v9 = 16578815;
        break;
      case -7:
        a1 = 2021130240;
        v9 = 2021161215;
        break;
      case -10:
        a1 = -10158080;
        v9 = -10172161;
        break;
      default:
        if ( a5 >= 0 )
        {
          b_get_status( P(v13), mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * *((char*)&(&g_frameCount)[1140] + a5 + 1) + 787)));
          a1 = v15;
          if ( v14 < v15 )
          {
            if ( v14 < v15 / 2 )
            {
              if ( v14 )
              {
                a1 = -65536;
                v9 = -65281;
              }
              else
              {
                a1 = -16777216;
                v9 = -16776961;
              }
            }
            else
            {
              v9 = -1;
            }
          }
          else
          {
            v9 = -1;
          }
        }
        break;
    }
  }
  else
  {
    v9 = -1;
  }
  switch ( a4 )
  {
    case 1:
      a1 = sprintf(P(v12), "%d", v5);
      break;
    case 2:
      a1 = sprintf(P(v12), "%2d", v5);
      break;
    case 3:
      a1 = sprintf(P(v12), "%3d", v5);
      break;
    case 4:
      a1 = sprintf(P(v12), "%4d", v5);
      break;
    case 5:
      a1 = sprintf(P(v12), "%5d", v5);
      break;
    case 6:
      a1 = sprintf(P(v12), "%6d", v5);
      break;
    case 7:
      a1 = sprintf(P(v12), "%7d", v5);
      break;
    default:
      break;
  }
  v10 = P(v12);
  for ( i = 0; i < a4; ++i )
  {
    a1 = *v10;
    if ( a1 >= 48 && *v10 <= 57 )
      disp_sprite(v6, v7, a1 + 47, v9, 18, 4, nullptr);
    ++v10;
    v6 += 13;
  }
  return a1;
}

// 800CDE50 shop_disp_caption__FP9SHOP_WORKi
s32 shop_disp_caption(u8* a1, s32 a2) {
    s32 a7 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 sub_wep_nedan__Fi = 0;
    u16* v6 = nullptr;
    s32 result = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    u16* v15 = nullptr;
    u64 v16 = 0;
    u64 v17 = 0;
    u64 v18 = 0;
    u64 v19 = 0;
    u64 v20 = 0;
    u32 v21[6] = {};

  result = mem<s32>(gc<u8>(0x8026D9A8));
  v21[0] = mem<s32>(gc<u8>(0x8026D9A0));
  v21[1] = mem<s32>(gc<u8>(0x8026D9A4));
  v21[2] = mem<s32>(gc<u8>(0x8026D9A8));
  v21[3] = mem<s32>(gc<u8>(0x8026D9AC));
  if ( a2 == 2 )
  {
    v9 = (s8)a1[44];
    if ( v9 == 2 )
    {
      v6 = P((u16*)(gc<u8>(0x804A3698)));
      v12 = (s8)a1[46] + at<s16>(a1, 32);
      v4 = hiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (v12 + 1422)));
      v3 = byte2(mem<s32>(gc<u8>(0x804A2060) + 4 * (v12 + 1422)));
      sub_wep_nedan__Fi = b_get_sub_wep_nedan(v4);
    }
    else if ( v9 >= 2 )
    {
      if ( v9 < 4 )
      {
        v6 = P((gc<u8>(0x804A3328)));
        v13 = (s8)a1[46] + at<s16>(a1, 32);
        v4 = hiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (v13 + 1202)));
        v3 = byte2(mem<s32>(gc<u8>(0x804A2060) + 4 * (v13 + 1202)));
        sub_wep_nedan__Fi = b_get_fm_nedan(v4);
      }
    }
    else if ( a1[44] )
    {
      if ( v9 >= 0 )
      {
        v6 = P((u16*)(gc<u8>(0x804A34B8)));
        v11 = (s8)a1[46] + at<s16>(a1, 32);
        v4 = hiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (v11 + 1302)));
        v3 = byte2(mem<s32>(gc<u8>(0x804A2060) + 4 * (v11 + 1302)));
        sub_wep_nedan__Fi = b_get_wep_nedan(v4);
      }
    }
    else
    {
      v6 = P((u16*)(gc<u8>(0x804A32A8)));
      v10 = (s8)a1[46] + at<s16>(a1, 32);
      v4 = hiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (v10 + 1170)));
      v3 = byte2(mem<s32>(gc<u8>(0x804A2060) + 4 * (v10 + 1170)));
      sub_wep_nedan__Fi = b_get_item_nedan(v4);
    }
    v14 = a1[44];
    if ( v14 )
    {
      switch ( v14 )
      {
        case 1u:
          b_set_wep_caption_string(v4);
          a7 = b_get_wep_caption(v4);
          break;
        case 2u:
          b_set_sub_wep_caption_string(v4);
          a7 = b_get_sub_wep_caption(v4);
          break;
        case 3u:
          b_set_fm_caption_string(v4);
          a7 = b_get_fm_caption(v4);
          break;
      }
    }
    else
    {
      b_set_item_caption_string(v4);
      a7 = b_get_item_caption(v4);
    }
    if ( a1[43] )
    {
      v19 = name2id("subgamen");
      print_mes2(24, 20, 24, -1, -1, v19, 582, 4);
    }
    else
    {
      v15 = P((v6 + (2 * (s8)a1[46] + 2 * at<s16>(a1, 32))));
      if ( mem<u8>(reinterpret_cast<u8*>(v15) + 2) || !mem<u8>(reinterpret_cast<u8*>(v15) + 3) )
      {
        if ( sub_wep_nedan__Fi == -1 )
        {
          set_string_dic(7, v21[(s8)a1[44]], v4);
          v17 = name2id("subgamen");
          print_mes2(24, 20, 24, -1, -1, v17, 580, 4);
        }
        else
        {
          v18 = name2id("subgamen");
          print_mes2(24, 20, 24, -1, -1, v18, (s8)a1[44] + 575, 4);
        }
      }
      else
      {
        v16 = name2id("subgamen");
        print_mes2(24, 20, 24, -1, -1, v16, 579, 4);
      }
    }
    if ( a7 > 0 && v3 > 0 )
    {
      v20 = name2id("caption");
      { print_mes2(24, 380, 24, -1, -1, v20, a7, 4); return 0; }
    }
  }
  return result;
}

// 800CE204 disp_buy_win__FP9SHOP_WORKiii
s32 disp_buy_win(u8* a1, s32 a2, s32 a3, s32 a4) {
    s32 sub_wep_nedan__Fi = 0;
    s32 v5 = 0;
    s32 v9 = 0;
    char* str__FPce = nullptr;
    u64 v11 = 0;
    u64 v12 = 0;
    u64 v13 = 0;
    u64 v14 = 0;

  if ( a4 == 2 )
  {
    v5 = 11;
  }
  else if ( a4 >= 2 )
  {
    if ( a4 < 4 )
      v5 = 5;
  }
  else if ( a4 )
  {
    if ( a4 >= 0 )
      v5 = 4;
  }
  else
  {
    v5 = 3;
  }
  if ( a4 == 2 )
  {
    sub_wep_nedan__Fi = b_get_sub_wep_nedan(a2);
  }
  else if ( a4 >= 2 )
  {
    if ( a4 < 4 )
      sub_wep_nedan__Fi = b_get_fm_nedan(a2);
  }
  else if ( a4 )
  {
    if ( a4 >= 0 )
      sub_wep_nedan__Fi = b_get_wep_nedan(a2);
  }
  else
  {
    sub_wep_nedan__Fi = b_get_item_nedan(a2);
  }
  v9 = sub_wep_nedan__Fi / 4;
  str__FPce = P((char*)make_str("%d", at<s16>(a1, 24)));
  print_number_font(420, 176, P(str__FPce), 0, 4);
  disp_dic(187, 148, v5, a2, 4, 255, 4);
  if ( a3 )
  {
    shop_disp_spkazu(sub_wep_nedan__Fi * at<s16>(a1, 24), 347, 210, 7, -100);
    shop_disp_spkazu(mem<s32>(gc<u8>(0x804A2C94)) - sub_wep_nedan__Fi * at<s16>(a1, 24), 347, 238, 7, -100);
    v12 = name2id("subgamen");
    disp_mes2(187, 176, v12, 562, 0, 255, 4, 24, 24);
  }
  else
  {
    shop_disp_spkazu(v9 * at<s16>(a1, 24), 347, 210, 7, -100);
    shop_disp_spkazu(mem<s32>(gc<u8>(0x804A2C94)) + v9 * at<s16>(a1, 24), 347, 238, 7, -100);
    v11 = name2id("subgamen");
    disp_mes2(187, 176, v11, 581, 0, 255, 4, 24, 24);
  }
  v13 = name2id("subgamen");
  disp_mes2(187, 204, v13, 563, 0, 255, 4, 24, 24);
  v14 = name2id("subgamen");
  disp_mes2(187, 232, v14, 564, 0, 255, 4, 24, 24);
  disp_sprite(442, 215, 568, 0xFFFFFFFF, 18, 4, nullptr);
  disp_sprite(442, 243, 568, 0xFFFFFFFF, 18, 4, nullptr);
  disp_sprite(391, 176, 964, 0xFFFFFFFF, 18, 4, nullptr);
  disp_sprite(439, 176, 965, 0xFFFFFFFF, 18, 4, nullptr);
  { disp_sprite(160, 136, 967, 0xFFFFFFFF, 18, 4, nullptr); return 0; }
}

// 800CE558 disp_basic_win__FP9SHOP_WORKiii
s32 disp_basic_win(u8* a1, s32 a2, s32 a3, s32 a4) {
    alignas(8) u8 frame_[448] = {};  // original stack layout
    u32 (&v31)[4] = *reinterpret_cast<u32 (*)[4]>(frame_ + 20);
    u32 (&v32)[6] = *reinterpret_cast<u32 (*)[6]>(frame_ + 36);
    u32 (&v33)[11] = *reinterpret_cast<u32 (*)[11]>(frame_ + 60);
    u32 (&v35)[5] = *reinterpret_cast<u32 (*)[5]>(frame_ + 204);
    s32& v36 = *reinterpret_cast<s32*>(frame_ + 224);
    s32& v37 = *reinterpret_cast<s32*>(frame_ + 228);
    s32& v38 = *reinterpret_cast<s32*>(frame_ + 232);
    s32& v39 = *reinterpret_cast<s32*>(frame_ + 236);
    s32& v40 = *reinterpret_cast<s32*>(frame_ + 240);
    s32& v41 = *reinterpret_cast<s32*>(frame_ + 244);
    s32& v42 = *reinterpret_cast<s32*>(frame_ + 248);
    s32& v43 = *reinterpret_cast<s32*>(frame_ + 252);
    s32& v44 = *reinterpret_cast<s32*>(frame_ + 256);
    s32& v45 = *reinterpret_cast<s32*>(frame_ + 260);
    s32& v46 = *reinterpret_cast<s32*>(frame_ + 264);
    s32& v47 = *reinterpret_cast<s32*>(frame_ + 268);
    s32& v48 = *reinterpret_cast<s32*>(frame_ + 272);
    s32& v49 = *reinterpret_cast<s32*>(frame_ + 276);
    s32& v50 = *reinterpret_cast<s32*>(frame_ + 280);
    u32 (&v51)[5] = *reinterpret_cast<u32 (*)[5]>(frame_ + 284);
    s32& v52 = *reinterpret_cast<s32*>(frame_ + 304);
    s32& v53 = *reinterpret_cast<s32*>(frame_ + 308);
    s32& v54 = *reinterpret_cast<s32*>(frame_ + 312);
    s32& v55 = *reinterpret_cast<s32*>(frame_ + 316);
    s32& v56 = *reinterpret_cast<s32*>(frame_ + 320);
    s32& v57 = *reinterpret_cast<s32*>(frame_ + 324);
    s32& v58 = *reinterpret_cast<s32*>(frame_ + 328);
    s32& v59 = *reinterpret_cast<s32*>(frame_ + 332);
    s32& v60 = *reinterpret_cast<s32*>(frame_ + 336);
    s32& v61 = *reinterpret_cast<s32*>(frame_ + 340);
    s32& v62 = *reinterpret_cast<s32*>(frame_ + 344);
    s32& v63 = *reinterpret_cast<s32*>(frame_ + 348);
    s32& v64 = *reinterpret_cast<s32*>(frame_ + 352);
    s32& v65 = *reinterpret_cast<s32*>(frame_ + 356);
    s32& v66 = *reinterpret_cast<s32*>(frame_ + 360);
    s32*& v67 = *reinterpret_cast<s32**>(frame_ + 364);
    s32& v68 = *reinterpret_cast<s32*>(frame_ + 368);
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s8 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    u32* v18 = nullptr;
    s32 v19 = 0;
    s16 v20 = 0;
    u64 v21 = 0;
    s32 result = 0;
    s32 v23 = 0;
    s32* v24 = nullptr;
    s32 v25 = 0;
    u32* v26 = nullptr;
    s32 v27 = 0;
    s32 v28 = 0;
    u64 v29 = 0;
  v33[0] = mem<s32>(gc<u8>(0x8026D948));
  v33[1] = mem<s32>(gc<u8>(0x8026D94C));
  v33[2] = mem<s32>(gc<u8>(0x8026D950));
  v33[3] = mem<s32>(gc<u8>(0x8026D954));
  v33[4] = mem<s32>(gc<u8>(0x8026D958));
  v33[5] = mem<s32>(gc<u8>(0x8026D95C));
  v33[6] = mem<s32>(gc<u8>(0x8026D960));
  v33[7] = mem<s32>(gc<u8>(0x8026D964));
  v33[8] = mem<s32>(gc<u8>(0x8026D968));
  v33[9] = mem<s32>(gc<u8>(0x8026D96C));
  v33[10] = mem<s32>(gc<u8>(0x8026D970));
  mem<u32>(gc<u8>(0x8026D8E4) + 4 * (0)) = P(mem<s32>(gc<u8>(0x8026D974)));
  v32[0] = mem<s32>(gc<u8>(0x8026D978));
  v32[1] = mem<s32>(gc<u8>(0x8026D97C));
  v32[2] = mem<s32>(gc<u8>(0x8026D980));
  v32[3] = mem<s32>(gc<u8>(0x8026D984));
  v32[4] = mem<s32>(gc<u8>(0x8026D988));
  v32[5] = mem<s32>(gc<u8>(0x8026D98C));
  if ( a2 == 1 || (v15 = a1[39], v15 == 3) )
  {
    disp_sprite(52, 104, (s8)a1[44] + 575, 0xFFFFFFFF, 18, 6, nullptr);
  }
  else if ( a2 == 2 )
  {
    disp_sprite(52, 104, 576, 0xFFFFFFFF, 18, 6, nullptr);
  }
  else
  {
    disp_sprite(52, 104, v33[4 * v15 + (s8)a1[44]], 0xFFFFFFFF, 18, 6, nullptr);
  }
  if ( a2 == 1 )
  {
    v16 = 4;
  }
  else if ( a2 == 2 )
  {
    v16 = 5;
  }
  else
  {
    v16 = (s8)a1[39];
  }
  disp_sprite(30, 60, 599, 0xFFFFFFFF, 18, 6, nullptr);
  v17 = v32[v16];
  v18 = P((gc<u8>(0x8026D8E4) + 4 * (4 * v16 + 1)));
  v19 = 0;
  v20 = 78;
  while ( v19 < v17 )
  {
    disp_sprite(v20, 60, P(mem<u32>(v18++)), 0xFFFFFFFF, 18, 6, nullptr);
    v20 += 48;
    ++v19;
  }
  disp_sprite(48 * v17 + 78, 60, 600, 0xFFFFFFFF, 18, 6, nullptr);
  disp_sprite(48 * (s8)a1[44] + 75, 57, 590, 0xFFFFFFFF, 18, 4, nullptr);
  disp_sprite(24, 114, 959, 0xFFFFFFFF, 18, 6, nullptr);
  v21 = name2id("subgamen");
  disp_mes2(427, 301, v21, 558, 0, 255, 4, 24, 24);
  disp_sprite(416, 294, 962, 0xFFFFFFFF, 18, 6, nullptr);
  shop_disp_spkazu(mem<s32>(gc<u8>(0x804A2C94)), 435, 340, 7, -100);
  disp_sprite2(416, 334, P((gc<u8>(0x80317A80))), 0xFFFFFFFF, 18, 6);
  disp_panel(0, 0, 640, 52, 0x9Bu, 18, 6);
  disp_panel(0, 368, 640, 448, 0x9Bu, 18, 6);
  result = mem<s32>(gc<u8>(0x8026D998));
  v31[0] = mem<s32>(gc<u8>(0x8026D990));
  v31[1] = mem<s32>(gc<u8>(0x8026D994));
  v31[2] = mem<s32>(gc<u8>(0x8026D998));
  v31[3] = mem<s32>(gc<u8>(0x8026D99C));
  if ( a4 == 1 )
  {
    v23 = 0;
    v67 = P(&g_frameCount);
    v24 = P(&g_frameCount);
    while ( v23 < mem<s8>(reinterpret_cast<u8*>(v67) + 4660) )
    {
      if ( b_wep_equip_check(a3, mem<s8>(reinterpret_cast<u8*>(v24) + 4661)) )
      {
        b_get_status(P((u8*)v51), mem<s8>(reinterpret_cast<u8*>(v24) + 4661));
        v68 = v66;
        v48 = v64;
        v25 = mem<s8>(reinterpret_cast<u8*>(v24) + 4661);
        v35[0] = v51[0];
        v35[1] = v51[1];
        v35[2] = v51[2];
        v35[3] = v51[3];
        v35[4] = v51[4];
        v36 = v52;
        v37 = v53;
        v38 = v54;
        v39 = v55;
        v40 = v56;
        v41 = v57;
        v42 = v58;
        v43 = v59;
        v44 = v60;
        v45 = v61;
        v46 = v62;
        v47 = v63;
        v49 = v65;
        v50 = v66;
        b_get_status_wep_change(P((u8*)v35), v25, a3);
        v26 = P(v31);
        v27 = 0;
        v28 = 190;
        do
        {
          v29 = name2id("subgamen");
          disp_mes2(428, v28, v29, P(mem<u32>(v26)), 0, 255, 4, 16, 16);
          if ( v27 )
          {
            switch ( v27 )
            {
              case 1:
                v4 = v54;
                v5 = v38;
                break;
              case 2:
                v4 = v53;
                v5 = v37;
                break;
              case 3:
                v4 = v55;
                v5 = v39;
                break;
            }
          }
          else
          {
            v4 = v52;
            v5 = v36;
          }
          if ( v4 <= v5 )
          {
            if ( v4 >= v5 )
            {
              if ( v4 == v5 )
                v6 = 0;
            }
            else
            {
              v6 = -4;
            }
          }
          else
          {
            v6 = -2;
          }
          shop_disp_spkazu(v5, 537, v28, 3, v6);
          ++v27;
          v28 += 22;
          ++v26;
        }
        while ( v27 < 4 );
      }
      v24 = P((s32*)((char*)v24 + 1));
      ++v23;
    }
    { disp_sprite(416, 182, 961, 0xFFFFFFFF, 18, 6, nullptr); return 0; }
  }
  return result;
}

// 800CEB38 shop_sell_menu__FP9SHOP_WORK
s32 shop_sell_menu(u8* a1) {
    alignas(8) u8 frame_[288] = {};  // original stack layout
    u32 (&v76)[4] = *reinterpret_cast<u32 (*)[4]>(frame_ + 16);
    u32 (&v77)[4] = *reinterpret_cast<u32 (*)[4]>(frame_ + 32);
    u32 (&v78)[14] = *reinterpret_cast<u32 (*)[14]>(frame_ + 48);
    s64& v79 = *reinterpret_cast<s64*>(frame_ + 104);
    f64& v80 = *reinterpret_cast<f64*>(frame_ + 112);
    s32& v82 = *reinterpret_cast<s32*>(frame_ + 124);
    f64& v83 = *reinterpret_cast<f64*>(frame_ + 128);
    s32& v84 = *reinterpret_cast<s32*>(frame_ + 136);
    s32& v85 = *reinterpret_cast<s32*>(frame_ + 140);
    s32 sub_wep_nedan__Fi = 0;
    s32 fm_nedan__Fi = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    u16* v5 = nullptr;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    u64 v14 = 0;
    f64 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v19 = 0;
    f64 v20 = 0;
    s32 v21 = 0;
    s32 i = 0;
    s32 v23 = 0;
    u16* v24 = nullptr;
    s32 v25 = 0;
    s32 v26 = 0;
    s32 v27 = 0;
    bool v28 = 0;
    u32* v29 = nullptr;
    s32 v30 = 0;
    s32* v31 = nullptr;
    s32 v32 = 0;
    s32 v33 = 0;
    s32 v34 = 0;
    s32 v35 = 0;
    s32 v36 = 0;
    s32* v37 = nullptr;
    s32* v38 = nullptr;
    u16* v39 = nullptr;
    u32* v40 = nullptr;
    s32 j = 0;
    s32 v42 = 0;
    s32 v43 = 0;
    s16 v44 = 0;
    s32 v45 = 0;
    u16* v46 = nullptr;
    s16 v47 = 0;
    s32 v48 = 0;
    s32 v49 = 0;
    s32 v50 = 0;
    u16* v51 = nullptr;
    char* str__FPce = nullptr;
    s32 result = 0;
    s32 v54 = 0;
    s32 v55 = 0;
    u16 v56 = 0;
    s32 v57 = 0;
    s32 v58 = 0;
    char v59 = 0;
    s16 v60 = 0;
    s8 v61 = 0;
    s16 v62 = 0;
    char v63 = 0;
    s8 v64 = 0;
    u16* v65 = nullptr;
    s32 v66 = 0;
    s32 v67 = 0;
    s16 v68 = 0;
    s16 v69 = 0;
    char v70 = 0;
    s8 v71 = 0;
    f32 FP30 = 0;

  v11 = a1[46];
  v12 = (s8)*a1;
  v85 = v11;
  v84 = at<s16>(a1, 32);
  v85 = (s8)v11;
  if ( !v12 )
  {
    a1[44] = 0;
    at<u16>(a1, 32) = 0;
    a1[46] = 0;
    at<u16>(a1, 24) = 1;
    *a1 = 0;
    a1[47] = 2;
    ++*a1;
  }
  v13 = (s8)a1[44];
  if ( v13 == 2 )
  {
    v4 = 40;
  }
  else if ( v13 >= 2 )
  {
    if ( v13 == 4 )
    {
      v4 = 22;
    }
    else if ( v13 < 4 )
    {
      v4 = 88;
    }
  }
  else if ( a1[44] )
  {
    if ( v13 >= 0 )
      v4 = 112;
  }
  else
  {
    v4 = 24;
  }
  if ( v13 == 2 )
  {
    v3 = 11;
    v5 = P((u16*)(gc<u8>(0x804A3698)));
  }
  else if ( v13 >= 2 )
  {
    if ( v13 < 4 )
    {
      v3 = 5;
      v5 = P((gc<u8>(0x804A3328)));
    }
  }
  else if ( a1[44] )
  {
    if ( v13 >= 0 )
    {
      v3 = 4;
      v5 = P((u16*)(gc<u8>(0x804A34B8)));
    }
  }
  else
  {
    v3 = 3;
    v5 = P((u16*)(gc<u8>(0x804A32A8)));
  }
  if ( (s8)a1[43] > 0 )
  {
    disp_buy_win(P(a1), mem<u16>(v5 + (2 * (s8)a1[46] + 2 * at<s16>(a1, 32))), 0, v13);
    disp_sprite(307, 32 * (s8)a1[5] + 282, 475, at<s16>(a1, 18) | 0xFF000000, 18, 2, nullptr);
    v14 = name2id("subgamen");
    print_mes2(349, 284, 32, -1, -1, v14, 200, 2);
    at<u16>(a1, 34) += 4;
    if ( at<s16>(a1, 34) >= 194 )
      at<u16>(a1, 34) = -4;
    disp_sprite(289, 271, 466, 0xFFFFFFFF, 18, 2, nullptr);
  }
  if ( a1[43] )
    disp_sprite(32, 28 * (s8)a1[46] + 127, 960, 0xFFFFu, 18, 4, nullptr);
  else
    disp_sprite(32, 28 * (s8)a1[46] + 127, 960, at<s16>(a1, 18) | 0xFF000000, 18, 4, nullptr);
  v15 = 0.0f;
  v16 = (s8)a1[44];
  if ( v16 == 2 )
  {
    v15 = 32.0f;
    FP30 = 6.0f;
  }
  else if ( v16 >= 2 )
  {
    if ( v16 == 4 )
    {
      v15 = 66.0f;
      FP30 = 3.0f;
    }
    else if ( v16 < 4 )
    {
      v15 = 15.0f;
      FP30 = 12.0f;
    }
  }
  else if ( a1[44] )
  {
    if ( v16 >= 0 )
    {
      v15 = 11.6f;
      FP30 = 15.0f;
    }
  }
  else
  {
    v15 = 49.0f;
    FP30 = 4.0f;
  }
  v80 = at<s16>(a1, 32) ^ 0x80000000;
  v79 = (at<s16>(a1, 32) ^ 0x80000000) | 0x4330000000000000LL;
  v82 = (s32)(f32)((f32)((f32)((f64)(s32)(((at<s16>(a1, 32) ^ 0x80000000)) ^ 0x80000000)) * 0.25f) + (f32)((f32)((f32)((f64)(s32)(at<s16>(a1, 32))) * (f32)((f32)v15 * 0.125f)) + 130.0f));
  v83 = (s32)(f32)((f32)v15 + (f32)((f32)((f32)((f64)(s32)(((at<s16>(a1, 32) ^ 0x80000000)) ^ 0x80000000)) * 0.25f) + (f32)((f32)((f32)((f64)(s32)(at<s16>(a1, 32))) * (f32)((f32)v15 * 0.125f)) + 130.0f)));
  disp_panel(396, v82, 403, (s16)(v83), 0xC1C1C1FF, 18, 5);
  v17 = 0;
  v19 = 0;
  v20 = (f32)(2.0f + (f32)v15);
  v21 = 0;
  for ( i = 8; ; i += 8 )
  {
    v83 = v21 ^ 0x80000000;
    if ( (f32)((f64)(s32)(v21)) >= FP30 )
      break;
    v23 = v17;
    v24 = P((v5 + (v19)));
    v25 = i - v17;
    if ( v17 >= i )
    {
LABEL_49:
      v26 = 0;
    }
    else
    {
      while ( mem<u8>(reinterpret_cast<u8*>(v24) + 2) + mem<u8>(reinterpret_cast<u8*>(v24) + 3) <= 0 )
      {
        v24 += 2;
        ++v23;
        if ( !--v25 )
          goto LABEL_49;
      }
      v26 = 1;
    }
    if ( v26 == 1 )
    {
      v83 = v21 ^ 0x80000000;
      v82 = (s32)(f32)((f32)((f32)((f64)(s32)(v21)) * (f32)v20) + 130.0f);
      v80 = (s32)(f32)((f32)v15 + (f32)((f32)((f32)((f64)(s32)(v21)) * (f32)v20) + 130.0f));
      disp_panel(396, v82, 403, (s16)(v80), 0xC94A00FF, 18, 5);
    }
    v17 += 8;
    v19 += 16;
    ++v21;
  }
  v27 = 0;
  v28 = a1[44] == 0;
  v78[0] = mem<s32>(gc<u8>(0x8026D890));
  v78[1] = mem<s32>(gc<u8>(0x8026D894));
  v78[2] = mem<s32>(gc<u8>(0x8026D898));
  v78[3] = mem<s32>(gc<u8>(0x8026D89C));
  v78[4] = mem<s32>(gc<u8>(0x8026D8A0));
  v78[5] = mem<s32>(gc<u8>(0x8026D8A4));
  v78[6] = mem<s32>(gc<u8>(0x8026D8A8));
  v78[7] = mem<s32>(gc<u8>(0x8026D8AC));
  v78[8] = mem<s32>(gc<u8>(0x8026D8B0));
  v78[9] = mem<s32>(gc<u8>(0x8026D8B4));
  v78[10] = mem<s32>(gc<u8>(0x8026D8B8));
  v78[11] = mem<s32>(gc<u8>(0x8026D8BC));
  v78[12] = mem<s32>(gc<u8>(0x8026D8C0));
  v78[13] = mem<s32>(gc<u8>(0x8026D8C4));
  v77[0] = mem<s32>(gc<u8>(0x8026D8C8));
  v77[1] = mem<s32>(gc<u8>(0x8026D8CC));
  v77[2] = mem<s32>(gc<u8>(0x8026D8D0));
  v77[3] = mem<s32>(gc<u8>(0x8026D8D4));
  v76[0] = mem<s32>(gc<u8>(0x8026D8D8));
  v76[1] = mem<s32>(gc<u8>(0x8026D8DC));
  v76[2] = mem<s32>(gc<u8>(0x8026D8E0));
  v76[3] = mem<s32>(gc<u8>(0x8026D8E4));
  if ( !v28 )
  {
    v29 = P(v78);
    v30 = 0;
    v31 = P(&g_frameCount);
    while ( v30 < mem<u8>(gc<u8>(0x804A3294)) )
    {
      v32 = (s8)a1[44];
      if ( v32 == 2 )
      {
        v27 = b_sub_wep_equip_check(mem<u16>(v5 + (2 * (s8)a1[46] + 2 * at<s16>(a1, 32))), mem<s8>(reinterpret_cast<u8*>(v31) + 4661));
      }
      else if ( v32 >= 2 )
      {
        if ( v32 < 4 )
          v27 = b_fm_equip_check(mem<u16>(v5 + (2 * (s8)a1[46] + 2 * at<s16>(a1, 32))), mem<s8>(reinterpret_cast<u8*>(v31) + 4661));
      }
      else if ( v32 >= 1 )
      {
        v27 = b_wep_equip_check(mem<u16>(v5 + (2 * (s8)a1[46] + 2 * at<s16>(a1, 32))), mem<s8>(reinterpret_cast<u8*>(v31) + 4661));
      }
      if ( v27 == 1 )
      {
        v33 = 0;
        v34 = (s8)a1[44];
        v35 = mem<u16>(v5 + (2 * (s8)a1[46] + 2 * at<s16>(a1, 32)));
        v36 = mem<s8>(reinterpret_cast<u8*>(v31) + 4661);
        if ( v34 == 2 )
        {
          v37 = P(&(&g_frameCount)[53 * v36]);
          v33 = mem<s16>(reinterpret_cast<u8*>(v37) + 3330) == v35;
          if ( mem<s16>(reinterpret_cast<u8*>(v37) + 3332) == v35 )
            ++v33;
        }
        else if ( v34 >= 2 )
        {
          if ( v34 < 4 )
          {
            v38 = P(&(&g_frameCount)[53 * v36]);
            v33 = mem<s16>(reinterpret_cast<u8*>(v38) + 3336) == v35;
            if ( mem<s16>(reinterpret_cast<u8*>(v38) + 3338) == v35 )
              ++v33;
            if ( shiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * v36 + 835))) == v35 )
              ++v33;
            if ( (s16)(mem<s32>(gc<u8>(0x804A2064) + 4 * (53 * v36 + 834))) == v35 )
              ++v33;
          }
        }
        else if ( v34 >= 1 )
        {
          v33 = shiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * v36 + 832))) == v35;
        }
        v39 = P(v76);
        v40 = P(v77);
        for ( j = 0; j < v33; ++j )
        {
          disp_sprite(P(mem<u32>(v29) + mem<u32>(v40)), mem<u16>(reinterpret_cast<u8*>(v29) + 4) + mem<u16>(v39), 566, 0xFFFF00FF, 17, 5, nullptr);
          v39 += 2;
          ++v40;
        }
        disp_sprite(P(mem<u32>(v29)), P(mem<u32>(v29 + (1))), mem<s8>(reinterpret_cast<u8*>(v31) + 4661) + 542, 0xFFFFFFFF, 17, 5, nullptr);
        v29 += 2;
      }
      v31 = P((s32*)((char*)v31 + 1));
      ++v30;
    }
  }
  v42 = at<s16>(a1, 32);
  v43 = 0;
  v44 = 130;
  v45 = 133;
  v46 = P((v5 + (2 * v42)));
  v47 = 138;
  do
  {
    if ( v42 < v4 + 8 && mem<u8>(reinterpret_cast<u8*>(v46) + 2) + mem<u8>(reinterpret_cast<u8*>(v46) + 3) > 0 )
    {
      v48 = mem<u16>(v46);
      v49 = (s8)a1[44];
      if ( v49 == 2 )
      {
        sub_wep_nedan__Fi = b_get_sub_wep_nedan(v48);
      }
      else if ( v49 >= 2 )
      {
        if ( v49 < 4 )
          sub_wep_nedan__Fi = b_get_fm_nedan(v48);
      }
      else if ( a1[44] )
      {
        if ( v49 >= 0 )
          sub_wep_nedan__Fi = b_get_wep_nedan(v48);
      }
      else
      {
        sub_wep_nedan__Fi = b_get_item_nedan(v48);
      }
      v50 = (sub_wep_nedan__Fi >> 31) & 7;
      if ( !mem<u8>(reinterpret_cast<u8*>(v46) + 2) && mem<u8>(reinterpret_cast<u8*>(v46) + 3) )
        v50 = 7;
      disp_dic(34, v44, v3, mem<u16>(v46), v50, 255, 4);
      if ( sub_wep_nedan__Fi != -1 )
      {
        shop_disp_spkazu(sub_wep_nedan__Fi / 4, 299, v45, 6, -v50);
        disp_sprite(379, v47, 568, 0xFFFFFFFF, 17, 5, nullptr);
      }
    }
    ++v43;
    ++v42;
    v44 += 28;
    v45 += 28;
    v47 += 28;
    v46 += 2;
  }
  while ( v43 < 8 );
  v51 = P((v5 + (2 * (s8)a1[46] + 2 * at<s16>(a1, 32))));
  str__FPce = P((char*)make_str("%d", mem<u8>(reinterpret_cast<u8*>(v51) + 2) + mem<u8>(reinterpret_cast<u8*>(v51) + 3)));
  print_number_font(526, 301, P(str__FPce), 0, 4);
  disp_basic_win(P(a1), 1, mem<u16>(v5 + (2 * (s8)a1[46] + 2 * at<s16>(a1, 32))), (s8)a1[44]);
  result = shop_disp_caption(P(a1), (s8)a1[47]);
  if ( (s8)a1[1] < 100 )
  {
    v54 = a1[43];
    if ( v54 )
    {
      if ( v54 == 1 )
      {
        if ( (g_pad[0].trig & 0x100) != 0 )
        {
          if ( a1[5] == 1 )
          {
            result = 1;
            a1[5] = 0;
            a1[43] = 0;
            at<u16>(a1, 24) = 1;
            at<u16>(a1, 36) = 2;
            goto LABEL_196;
          }
          v65 = P((v5 + (2 * (s8)a1[46] + 2 * at<s16>(a1, 32))));
          mem<u8>(reinterpret_cast<u8*>(v65) + 2) -= at<u16>(a1, 24);
          v66 = (s8)a1[44];
          v67 = mem<u16>(v5 + (2 * (s8)a1[46] + 2 * at<s16>(a1, 32)));
          if ( v66 == 2 )
          {
            fm_nedan__Fi = b_get_sub_wep_nedan(v67);
          }
          else if ( v66 >= 2 )
          {
            if ( v66 < 4 )
              fm_nedan__Fi = b_get_fm_nedan(v67);
          }
          else if ( a1[44] )
          {
            if ( v66 >= 0 )
              fm_nedan__Fi = b_get_wep_nedan(v67);
          }
          else
          {
            fm_nedan__Fi = b_get_item_nedan(v67);
          }
          mem<s32>(gc<u8>(0x804A2C94)) += at<s16>(a1, 24) * (fm_nedan__Fi / 4);
          if ( mem<s32>(gc<u8>(0x804A2C94)) > 9999999 )
            mem<s32>(gc<u8>(0x804A2C94)) = 9999999;
          at<u16>(a1, 24) = 1;
          a1[43] = 0;
          at<u16>(a1, 36) = 46;
          a1[5] = 0;
        }
        else if ( (g_pad[0].trig & 0x200) != 0 )
        {
          a1[43] = 0;
          at<u16>(a1, 24) = 1;
          at<u16>(a1, 36) = 2;
          a1[5] = 0;
        }
        else if ( (g_pad[0].repeat & 1) != 0 )
        {
          v68 = at<u16>(a1, 24) - 1;
          at<u16>(a1, 24) = P(v68);
          if ( v68 < 1 )
            at<u16>(a1, 24) = P(hibyte(mem<u16>(v5 + (2 * (s8)a1[46] + 1 + 2 * at<s16>(a1, 32)))));
          at<u16>(a1, 36) = 0;
        }
        else if ( (g_pad[0].repeat & 2) != 0 )
        {
          v69 = at<u16>(a1, 24) + 1;
          at<u16>(a1, 24) = P(v69);
          if ( v69 > (s32)hibyte(mem<u16>(v5 + (2 * (s8)a1[46] + 1 + 2 * at<s16>(a1, 32)))) )
            at<u16>(a1, 24) = 1;
          at<u16>(a1, 36) = 0;
        }
        else if ( (g_pad[0].repeat & 8) != 0 )
        {
          v70 = a1[5] - 1;
          a1[5] = v70;
          if ( v70 >= 0 )
            at<u16>(a1, 36) = 0;
          else
            a1[5] = 0;
        }
        else if ( (g_pad[0].repeat & 4) != 0 )
        {
          v71 = a1[5] + 1;
          a1[5] = v71;
          if ( v71 <= 1 )
            at<u16>(a1, 36) = 0;
          else
            a1[5] = 1;
        }
      }
    }
    else
    {
      v55 = -1;
      if ( (&G<s16>(0x8047858C))[0] && !at<u32>(a1, 8) )
      {
        v56 = g_pad[0].cstickAngle + 0x2000;
        at<u32>(a1, 8) = 10;
        v55 = v56 >> 14;
      }
      if ( (g_pad[0].trig & 0x100) != 0 )
      {
        v57 = (s8)a1[44];
        v58 = mem<u16>(v5 + (2 * (s8)a1[46] + 2 * at<s16>(a1, 32)));
        if ( v57 == 2 )
        {
          fm_nedan__Fi = b_get_sub_wep_nedan(v58);
        }
        else if ( v57 >= 2 )
        {
          if ( v57 < 4 )
            fm_nedan__Fi = b_get_fm_nedan(v58);
        }
        else if ( a1[44] )
        {
          if ( v57 >= 0 )
            fm_nedan__Fi = b_get_wep_nedan(v58);
        }
        else
        {
          fm_nedan__Fi = b_get_item_nedan(v58);
        }
        if ( fm_nedan__Fi > -1 && hibyte(mem<u16>(v5 + (2 * (s8)a1[46] + 1 + 2 * at<s16>(a1, 32)))) )
        {
          a1[43] = 1;
          at<u16>(a1, 36) = 1;
        }
        else
        {
          at<u16>(a1, 36) = 3;
        }
      }
      else if ( (g_pad[0].trig & 0x200) != 0 )
      {
        a1[45] = 0;
        at<u16>(a1, 36) = 2;
      }
      else if ( (g_pad[0].repeat & 8) != 0 )
      {
        v59 = a1[46] - 1;
        a1[46] = v59;
        if ( v59 >= 0 )
        {
          at<u16>(a1, 36) = 0;
        }
        else
        {
          a1[46] = 0;
          v60 = at<u16>(a1, 32) - 1;
          at<u16>(a1, 32) = P(v60);
          if ( v60 >= 0 )
          {
            at<u16>(a1, 36) = 0;
          }
          else
          {
            at<u16>(a1, 32) = P(v4);
            a1[46] = 7;
          }
        }
      }
      else if ( (g_pad[0].repeat & 4) != 0 )
      {
        v61 = a1[46] + 1;
        a1[46] = v61;
        if ( v61 <= 7 )
        {
          at<u16>(a1, 36) = 0;
        }
        else
        {
          a1[46] = 7;
          v62 = at<u16>(a1, 32) + 1;
          at<u16>(a1, 32) = P(v62);
          if ( v62 <= v4 )
          {
            at<u16>(a1, 36) = 0;
          }
          else
          {
            at<u16>(a1, 32) = 0;
            a1[46] = 0;
          }
        }
      }
      else if ( (g_pad[0].repeat & 0x40) != 0 )
      {
        v63 = a1[44] - 1;
        a1[44] = v63;
        if ( v63 < 0 )
          a1[44] = 3;
        at<u16>(a1, 32) = 0;
        a1[46] = 0;
        at<u16>(a1, 36) = 0;
      }
      else if ( (g_pad[0].repeat & 0x20) != 0 )
      {
        v64 = a1[44] + 1;
        a1[44] = v64;
        if ( v64 > 3 )
          a1[44] = 0;
        at<u16>(a1, 32) = 0;
        a1[46] = 0;
        at<u16>(a1, 36) = 0;
      }
      else if ( v55 == 2 || (g_pad[0].repeat & 2) != 0 )
      {
        at<u16>(a1, 32) += 8;
        if ( at<s16>(a1, 32) > v4 )
        {
          at<u16>(a1, 32) = P(v4);
          a1[46] = 7;
        }
      }
      else if ( !v55 || (g_pad[0].repeat & 1) != 0 )
      {
        at<u16>(a1, 32) -= 8;
        if ( at<s16>(a1, 32) < 0 )
        {
          at<u16>(a1, 32) = 0;
          a1[46] = 0;
        }
      }
    }
    if ( v85 != (s8)a1[46] )
      at<u16>(a1, 36) = 0;
    if ( v84 != at<s16>(a1, 32) )
      at<u16>(a1, 36) = 0;
    result = at<u32>(a1, 8);
    if ( result > 0 )
      at<u32>(a1, 8) = P(result - 1);
  }
LABEL_196:
  return result;
}

// 800CFAC0 shop_trade_menu__FP9SHOP_WORK
s32 shop_trade_menu(u8* a1) {
    alignas(8) u8 frame_[1024] = {};  // original stack layout
    s32 (&v90)[200] = *reinterpret_cast<s32 (*)[200]>(frame_ + 16);
    f64& v91 = *reinterpret_cast<f64*>(frame_ + 816);
    f64& v92 = *reinterpret_cast<f64*>(frame_ + 824);
    s64& v93 = *reinterpret_cast<s64*>(frame_ + 832);
    f64& v94 = *reinterpret_cast<f64*>(frame_ + 840);
    s32& v96 = *reinterpret_cast<s32*>(frame_ + 852);
    f64& v97 = *reinterpret_cast<f64*>(frame_ + 856);
    s32& v98 = *reinterpret_cast<s32*>(frame_ + 864);
    s32& v99 = *reinterpret_cast<s32*>(frame_ + 868);
    s32 v6 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32* v13 = nullptr;
    s32 v14 = 0;
    bool v15 = 0;
    s32 v16 = 0;
    s32* v17 = nullptr;
    s32 v18 = 0;
    s32 v19 = 0;
    s32* v20 = nullptr;
    s32* v21 = nullptr;
    s32* v22 = nullptr;
    s32* v23 = nullptr;
    s32* v24 = nullptr;
    s32* v25 = nullptr;
    s32* v26 = nullptr;
    s32* v27 = nullptr;
    s32* v28 = nullptr;
    s32 v29 = 0;
    s32 v30 = 0;
    s32 v31 = 0;
    s32* v32 = nullptr;
    s32 v33 = 0;
    s32 wep_nedan__Fi = 0;
    s32 v35 = 0;
    s32 v36 = 0;
    u64 v37 = 0;
    u64 v38 = 0;
    u64 v39 = 0;
    s32 v40 = 0;
    f64 v41 = 0;
    f64 v42 = 0;
    s32 v43 = 0;
    f64 v45 = 0;
    f64 v46 = 0;
    s32 v47 = 0;
    char* str__FPce = nullptr;
    s32 i = 0;
    s32 v50 = 0;
    s32* v51 = nullptr;
    s16 v52 = 0;
    s32 v53 = 0;
    s16 v54 = 0;
    s32 v55 = 0;
    s32 v56 = 0;
    s32 v57 = 0;
    s16* v58 = nullptr;
    s32 v59 = 0;
    s32 v60 = 0;
    s16 wep_caption__Fi = 0;
    u64 v62 = 0;
    u64 v63 = 0;
    u64 v64 = 0;
    u64 v65 = 0;
    u64 v66 = 0;
    u64 v67 = 0;
    s32 v68 = 0;
    s32 v69 = 0;
    u16 v70 = 0;
    s16 v71 = 0;
    s32 v72 = 0;
    s16 v73 = 0;
    s32 result = 0;
    s32 v75 = 0;
    s32 v76 = 0;
    char* v77 = nullptr;
    s32* v78 = nullptr;
    s32* v79 = nullptr;
    s32 v80 = 0;
    s32 v81 = 0;
    s32* v82 = nullptr;
    char v83 = 0;
    s8 v84 = 0;

  v6 = a1[46];
  v99 = 0;
  v8 = -1;
  v9 = 0;
  v11 = at<s16>(a1, 32);
  v10 = (s8)a1[39];
  v98 = v11;
  if ( v10 == 1 )
  {
    v12 = a1[40];
    if ( v12 )
      v13 = P((s32*)(gc<u8>(0x80317540)));
    else
      v13 = P((s32*)((char*)(gc<u8>(0x80317300)) + 64 * g_scenario - 128));
    v15 = v12 == 0;
    v14 = 0;
    if ( v15 )
      v16 = g_scenario - 2;
    else
      v16 = 9;
    v17 = P((s32*)((char*)(gc<u8>(0x80317300)) + 64 * v16));
    v18 = 0;
    v19 = 2;
    do
    {
      if ( mem<s32>(v17) <= -1 )
        break;
      ++v14;
      v20 = P(v17 + 1);
      if ( mem<s32>(v20) <= -1 )
        break;
      ++v14;
      v21 = P(v20 + 1);
      if ( mem<s32>(v21) <= -1 )
        break;
      ++v14;
      v22 = P(v21 + 1);
      if ( mem<s32>(v22) <= -1 )
        break;
      ++v14;
      v23 = P(v22 + 1);
      if ( mem<s32>(v23) <= -1 )
        break;
      ++v14;
      v24 = P(v23 + 1);
      if ( mem<s32>(v24) <= -1 )
        break;
      ++v14;
      v25 = P(v24 + 1);
      if ( mem<s32>(v25) <= -1 )
        break;
      ++v14;
      v26 = P(v25 + 1);
      if ( mem<s32>(v26) <= -1 )
        break;
      ++v14;
      v27 = P(v26 + 1);
      if ( mem<s32>(v27) <= -1 )
        break;
      ++v14;
      v28 = P(v27 + 1);
      if ( mem<s32>(v28) <= -1 )
        break;
      ++v14;
      v17 = P(v28 + 1);
      v18 += 9;
      --v19;
    }
    while ( v19 );
    v29 = v14;
  }
  else
  {
    gc_memset(P((s32)v90), -1, 4);
    v13 = P(v90);
    v29 = shop_nandemo_list(1, P(v90));
  }
  v30 = v29 - 8;
  if ( v29 - 8 < 0 )
    v30 = 0;
  if ( (s8)a1[1] < 100 )
  {
    if ( !*a1 )
    {
      a1[44] = 0;
      at<u16>(a1, 32) = 0;
      a1[46] = 0;
      at<u16>(a1, 24) = 1;
      *a1 = 0;
      a1[47] = 1;
      ++*a1;
    }
    v31 = 0;
    v32 = P(&g_frameCount);
    while ( v31 < mem<u8>(gc<u8>(0x804A3294)) )
    {
      if ( b_wep_equip_check(mem<s32>(v13 + ((s8)a1[46] + at<s16>(a1, 32))), mem<s8>(reinterpret_cast<u8*>(v32) + 4661)) == 1 )
        v8 = mem<s8>(reinterpret_cast<u8*>(v32) + 4661);
      v32 = P((s32*)((char*)v32 + 1));
      ++v31;
    }
  }
  if ( a1[43] == 1 )
  {
    v33 = mem<s32>(v13 + ((s8)a1[46] + at<s16>(a1, 32)));
    wep_nedan__Fi = b_get_wep_nedan(v33);
    v35 = wep_nedan__Fi - b_get_wep_nedan(shiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * v8 + 832)))) / 4;
    v36 = mem<s32>(gc<u8>(0x804A2C94)) - v35;
    if ( mem<s32>(gc<u8>(0x804A2C94)) - v35 < 0 )
      v36 = 0;
    shop_disp_spkazu(v35, 347, 182, 7, -100);
    shop_disp_spkazu(v36, 347, 210, 7, -100);
    disp_dic(187, 148, 4, v33, 4, 255, 4);
    v37 = name2id("subgamen");
    disp_mes2(187, 176, v37, 563, 0, 255, 4, 24, 24);
    v38 = name2id("subgamen");
    disp_mes2(187, 204, v38, 564, 0, 255, 4, 24, 24);
    disp_sprite(160, 136, 968, 0xFFFFFFFF, 18, 4, nullptr);
    disp_sprite(307, 32 * (s8)a1[5] + 252, 475, at<s16>(a1, 18) | 0xFF000000, 18, 2, nullptr);
    v39 = name2id("subgamen");
    print_mes2(349, 254, 32, -1, -1, v39, 200, 2);
    at<u16>(a1, 34) += 4;
    if ( at<s16>(a1, 34) >= 194 )
      at<u16>(a1, 34) = -4;
    disp_sprite(289, 241, 466, 0xFFFFFFFF, 18, 2, nullptr);
    v99 = 0;
  }
  if ( a1[43] )
    disp_sprite(32, 28 * (s8)a1[46] + 127, 960, 0xFFFFu, 18, 4, nullptr);
  else
    disp_sprite(32, 28 * (s8)a1[46] + 127, 960, at<s16>(a1, 18) | 0xFF000000, 18, 4, nullptr);
  v91 = (v29 / 8) ^ 0x80000000;
  v40 = v29;
  v41 = (f32)((f64)(s32)((v29 / 8)));
  if ( (s32)(rol32((v29 << 29) - ((u32)v29 >> 31), 3) + ((u32)v29 >> 31)) > 0 )
    v41 = (f32)((f32)((f64)(s32)((v29 / 8))) + 1.0f);
  v92 = (v29 - 8) ^ 0x80000000;
  v42 = (f32)((f32)(204.0f / (f32)v41) - 2.0f);
  if ( (f32)((f64)(s32)((v29 - 8))) <= (f64)0.0f )
    v40 = 9;
  v94 = v40 ^ 0x80000000;
  v93 = at<s16>(a1, 32) ^ 0x80000000 | 0x4330000000000000LL;
  v96 = (s32)(f32)((f32)((f32)((f64)(s32)(at<s16>(a1, 32))) * (f32)((f32)(202.0f - (f32)((f32)(204.0f / (f32)v41) - 2.0f)) / (f32)((f32)((f64)(s32)(v40)) - 8.0f))) + 130.0f);
  v97 = (s32)(f32)((f32)((f32)(204.0f / (f32)v41) - 2.0f) + (f32)((f32)((f32)((f64)(s32)(at<s16>(a1, 32))) * (f32)((f32)(202.0f - (f32)((f32)(204.0f / (f32)v41) - 2.0f)) / (f32)((f32)((f64)(s32)(v40)) - 8.0f))) + 130.0f));
  disp_panel(396, v96, 403, (s16)(v97), 0xC1C1C1FF, 18, 6);
  v43 = 0;
  v45 = (f32)(2.0f + (f32)v42);
  v46 = 130.0f;
  while ( 1 )
  {
    v97 = v43 ^ 0x80000000;
    if ( (f32)((f64)(s32)(v43)) >= v41 )
      break;
    v97 = v43 ^ 0x80000000;
    v96 = (s32)(f32)((f32)((f32)((f64)(s32)(v43)) * (f32)v45) + (f32)v46);
    v94 = (s32)(f32)((f32)v42 + (f32)((f32)((f32)((f64)(s32)(v43)) * (f32)v45) + (f32)v46));
    disp_panel(396, v96, 403, (s16)(v94), 0xC94A00FF, 18, 6);
    ++v43;
  }
  v47 = shop_search_num(mem<s32>(v13 + ((s8)a1[46] + at<s16>(a1, 32))), 1, 2);
  str__FPce = P((char*)make_str("%d", v47));
  print_number_font(526, 301, P(str__FPce), 0, 4);
  disp_basic_win(P(a1), 2, mem<s32>(v13 + ((s8)a1[46] + at<s16>(a1, 32))), 1);
  for ( i = 0; i < mem<u8>(gc<u8>(0x804A3294)); ++i )
  {
    if ( b_wep_equip_check(mem<s32>(v13 + ((s8)a1[46] + at<s16>(a1, 32))), mem<u8>(gc<u8>(0x804A3295) + 1 * (i))) == 1 )
    {
      disp_sprite(416, 116, mem<u8>(gc<u8>(0x804A3295) + 1 * (i)) + 542, 0xFFFFFFFF, 17, 5, nullptr);
      i = mem<u8>(gc<u8>(0x804A3294));
    }
  }
  v50 = 0;
  v51 = P((v13 + (at<s16>(a1, 32))));
  v52 = 130;
  v53 = 133;
  v54 = 138;
  do
  {
    if ( mem<s32>(v51) == -1 )
      break;
    v55 = b_get_wep_nedan(mem<s32>(v51));
    if ( b_wep_equip_check(mem<s32>(v51), v8) )
      v56 = v55 - b_get_wep_nedan(mem<s16>(gc<u8>(0x804A2D60) + 2 * (106 * v8))) / 4;
    else
      v56 = v55;
    disp_dic(34, v52, 4, mem<s32>(v51), ((mem<s32>(gc<u8>(0x804A2C94)) - v56) >> 31) & 7, 255, 4);
    if ( v55 != -1 )
    {
      shop_disp_spkazu(v56, 299, v53, 6, -((v56 >> 31) & 4));
      disp_sprite(379, v54, 568, 0xFFFFFFFF, 17, 5, nullptr);
    }
    ++v50;
    v52 += 28;
    v53 += 28;
    v54 += 28;
    ++v51;
  }
  while ( v50 < 8 );
  v57 = b_get_wep_nedan(mem<s32>(v13 + ((s8)a1[46] + at<s16>(a1, 32))));
  v58 = P((gc<u8>(0x804A2D60) + 2 * (106 * v8)));
  v59 = 0;
  v60 = v57 - b_get_wep_nedan(mem<s16>(v58)) / 4;
  if ( v8 == -1 )
  {
    v59 = 1;
  }
  else if ( b_get_wep_nedan(mem<s16>(v58)) == -1 )
  {
    v59 = 4;
  }
  else if ( shop_search_num(mem<s32>(v13 + ((s8)a1[46] + at<s16>(a1, 32))), 1, 2) < 9 )
  {
    if ( mem<s32>(gc<u8>(0x804A2C94)) - v60 < 0 )
      v59 = 2;
  }
  else
  {
    v59 = 3;
  }
  b_set_wep_caption_string(mem<s32>(v13 + ((s8)a1[46] + at<s16>(a1, 32))));
  wep_caption__Fi = b_get_wep_caption(mem<s32>(v13 + ((s8)a1[46] + at<s16>(a1, 32))));
  if ( v8 != -1 )
  {
    set_string_dic(5, 0, v8);
    set_string_dic(6, 4, mem<s16>(v58));
  }
  switch ( v59 )
  {
    case 1:
      v62 = name2id("subgamen");
      print_mes2(24, 20, 24, -1, -1, v62, 583, 4);
      break;
    case 2:
      v63 = name2id("subgamen");
      print_mes2(24, 20, 24, -1, -1, v63, 560, 4);
      break;
    case 3:
      v64 = name2id("subgamen");
      print_mes2(24, 20, 24, -1, -1, v64, 561, 4);
      break;
    case 4:
      set_string_dic(7, 4, mem<s16>(v58));
      v65 = name2id("subgamen");
      print_mes2(24, 20, 24, -1, -1, v65, 571, 4);
      break;
    default:
      v66 = name2id("subgamen");
      print_mes2(24, 20, 24, -1, -1, v66, 570, 4);
      break;
  }
  v67 = name2id("caption");
  print_mes2(24, 380, 24, -1, -1, v67, wep_caption__Fi, 4);
  v68 = a1[43];
  if ( v68 || v99 )
  {
    if ( v68 == 1 )
    {
      if ( (g_pad[0].trig & 0x100) != 0 )
      {
        if ( a1[5] == 1 )
        {
          result = 1;
          a1[5] = 0;
          a1[43] = 0;
          at<u16>(a1, 24) = 1;
          at<u16>(a1, 36) = 2;
          goto LABEL_155;
        }
        v75 = 0;
        mem<s32>(gc<u8>(0x804A2C94)) -= v60;
        at<u16>(a1, 24) = 1;
        a1[43] = 0;
        at<u16>(a1, 36) = 4;
        a1[5] = 0;
        while ( v75 < mem<u8>(gc<u8>(0x804A3294)) )
        {
          if ( mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * *((char*)&(&g_frameCount)[1165] + v75 + 1) + 787)) == v8 )
          {
            v9 = v75;
            v75 = 100;
          }
          ++v75;
        }
        v76 = 0;
        v77 = P((gc<u8>(0x804A3295) + 1 * (v9)));
        while ( v76 < 120 )
        {
          v78 = P(&(&g_frameCount)[v76]);
          if ( mem<u16>(reinterpret_cast<u8*>(v78) + 5208) == shiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * *v77 + 832))) )
          {
            v76 = 120;
            --mem<u8>(reinterpret_cast<u8*>(v78) + 5211);
            mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * *v77 + 832)) = P(set_hiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * *v77 + 832)), mem<s32>(v13 + ((s8)a1[46] + at<s16>(a1, 32)))));
          }
          ++v76;
        }
        item_add(mem<s32>(v13 + ((s8)a1[46] + at<s16>(a1, 32))) | 0x10000);
        v79 = P(&g_frameCount);
        v80 = 0;
        v81 = 120;
        while ( mem<u16>(reinterpret_cast<u8*>(v79) + 5208) != mem<s32>(v13 + ((s8)a1[46] + at<s16>(a1, 32))) )
        {
          ++v79;
          ++v80;
          if ( !--v81 )
            goto LABEL_135;
        }
        v82 = P(&(&g_frameCount)[v80]);
        --mem<u8>(reinterpret_cast<u8*>(v82) + 5210);
        ++mem<u8>(reinterpret_cast<u8*>(v82) + 5211);
LABEL_135:
        ++G<s32>(0x804A2A90);
        G<s32>(0x804A2A94) += b_get_wep_nedan(mem<s32>(v13 + ((s8)a1[46] + at<s16>(a1, 32))));
        if ( G<s32>(0x804A2A90) > 99999999 )
          G<s32>(0x804A2A90) = 99999999;
        if ( G<s32>(0x804A2A94) > 99999999 )
          G<s32>(0x804A2A94) = 99999999;
      }
      else if ( (g_pad[0].trig & 0x200) != 0 )
      {
        a1[43] = 0;
        at<u16>(a1, 36) = 2;
        a1[5] = 0;
      }
      else if ( (g_pad[0].repeat & 8) != 0 )
      {
        v83 = a1[5] - 1;
        a1[5] = v83;
        if ( v83 >= 0 )
          at<u16>(a1, 36) = 0;
        else
          a1[5] = 0;
      }
      else if ( (g_pad[0].repeat & 4) != 0 )
      {
        v84 = a1[5] + 1;
        a1[5] = v84;
        if ( v84 <= 1 )
          at<u16>(a1, 36) = 0;
        else
          a1[5] = 1;
      }
    }
  }
  else
  {
    v69 = -1;
    if ( (&G<s16>(0x8047858C))[0] && !at<u32>(a1, 8) )
    {
      v70 = g_pad[0].cstickAngle + 0x2000;
      at<u32>(a1, 8) = 10;
      v69 = v70 >> 14;
    }
    if ( (g_pad[0].trig & 0x100) != 0 )
    {
      if ( v59 )
      {
        at<u16>(a1, 36) = 3;
      }
      else
      {
        a1[43] = 1;
        at<u16>(a1, 36) = 1;
      }
    }
    else if ( (g_pad[0].trig & 0x200) != 0 )
    {
      a1[45] = 0;
      at<u16>(a1, 36) = 2;
    }
    else if ( (g_pad[0].repeat & 8) != 0 )
    {
      if ( (--a1[46] & 0x80u) != 0 )
      {
        if ( v29 >= 8 )
        {
          a1[46] = 0;
          v71 = at<u16>(a1, 32) - 1;
          at<u16>(a1, 32) = P(v71);
          if ( v71 < 0 )
          {
            at<u16>(a1, 32) = P(v29 - 8);
            a1[46] = 7;
          }
        }
        else
        {
          a1[46] = v29 - 1;
        }
      }
      at<u16>(a1, 36) = 0;
    }
    else if ( (g_pad[0].repeat & 4) != 0 )
    {
      v72 = (s8)++a1[46];
      if ( v72 <= v29 - 1 )
      {
        if ( v72 > 7 )
        {
          a1[46] = 7;
          v73 = at<u16>(a1, 32) + 1;
          at<u16>(a1, 32) = P(v73);
          if ( v73 <= v30 )
          {
            at<u16>(a1, 36) = 0;
          }
          else
          {
            at<u16>(a1, 32) = 0;
            a1[46] = 0;
          }
        }
      }
      else
      {
        a1[46] = 0;
      }
      at<u16>(a1, 36) = 0;
    }
    else if ( v69 == 2 || (g_pad[0].repeat & 2) != 0 )
    {
      if ( v29 >= 8 )
        at<u16>(a1, 32) += 8;
      else
        a1[46] = v29 - 1;
      if ( at<s16>(a1, 32) > v30 )
      {
        at<u16>(a1, 32) = P(v30);
        a1[46] = 7;
      }
    }
    else if ( !v69 || (g_pad[0].repeat & 1) != 0 )
    {
      at<u16>(a1, 32) -= 8;
      if ( at<s16>(a1, 32) < 0 )
      {
        at<u16>(a1, 32) = 0;
        a1[46] = 0;
      }
    }
  }
  if ( v6 != a1[46] )
    at<u16>(a1, 36) = 0;
  if ( v98 != at<s16>(a1, 32) )
    at<u16>(a1, 36) = 0;
  result = at<u32>(a1, 8);
  if ( result > 0 )
    at<u32>(a1, 8) = P(result - 1);
LABEL_155:
  return result;
}

// 800D0BE4 shop_buy_menu__FP9SHOP_WORK
s32 shop_buy_menu(u8* a1) {
    alignas(8) u8 frame_[992] = {};  // original stack layout
    u32 (&v151)[4] = *reinterpret_cast<u32 (*)[4]>(frame_ + 16);
    u32 (&v152)[4] = *reinterpret_cast<u32 (*)[4]>(frame_ + 32);
    u32 (&v153)[4] = *reinterpret_cast<u32 (*)[4]>(frame_ + 48);
    u32 (&v154)[14] = *reinterpret_cast<u32 (*)[14]>(frame_ + 64);
    s32 (&v155)[150] = *reinterpret_cast<s32 (*)[150]>(frame_ + 120);
    f64& v156 = *reinterpret_cast<f64*>(frame_ + 720);
    f64& v157 = *reinterpret_cast<f64*>(frame_ + 728);
    s64& v158 = *reinterpret_cast<s64*>(frame_ + 736);
    f64& v159 = *reinterpret_cast<f64*>(frame_ + 744);
    s32& v161 = *reinterpret_cast<s32*>(frame_ + 756);
    s64& v162 = *reinterpret_cast<s64*>(frame_ + 760);
    s32& v163 = *reinterpret_cast<s32*>(frame_ + 768);
    s32& v164 = *reinterpret_cast<s32*>(frame_ + 772);
    s32& v165 = *reinterpret_cast<s32*>(frame_ + 776);
    s32& v166 = *reinterpret_cast<s32*>(frame_ + 780);
    s32& a7 = *reinterpret_cast<s32*>(frame_ + 784);
    s32& fm_caption__Fi = *reinterpret_cast<s32*>(frame_ + 788);
    s32& v169 = *reinterpret_cast<s32*>(frame_ + 792);
    s32& v170 = *reinterpret_cast<s32*>(frame_ + 796);
    s32& v171 = *reinterpret_cast<s32*>(frame_ + 800);
    s32& v172 = *reinterpret_cast<s32*>(frame_ + 804);
    s32& v173 = *reinterpret_cast<s32*>(frame_ + 808);
    s32& item_nedan__Fi = *reinterpret_cast<s32*>(frame_ + 812);
    s32& fm_nedan__Fi = *reinterpret_cast<s32*>(frame_ + 816);
    s32& v176 = *reinterpret_cast<s32*>(frame_ + 820);
    s32& v177 = *reinterpret_cast<s32*>(frame_ + 824);
    s32& v178 = *reinterpret_cast<s32*>(frame_ + 828);
    s32 v1 = 0;
    s32* v2 = nullptr;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    s32* v18 = nullptr;
    s32 v19 = 0;
    s32* v20 = nullptr;
    s32* v21 = nullptr;
    s32* v22 = nullptr;
    s32* v23 = nullptr;
    s32* v24 = nullptr;
    s32* v25 = nullptr;
    s32* v26 = nullptr;
    s32* v27 = nullptr;
    s32* v28 = nullptr;
    s32 v29 = 0;
    s32 v30 = 0;
    s32 v31 = 0;
    s32 v32 = 0;
    s32 v33 = 0;
    s32 v34 = 0;
    s32* v35 = nullptr;
    s32 v36 = 0;
    s32* v37 = nullptr;
    s32* v38 = nullptr;
    s32* v39 = nullptr;
    s32* v40 = nullptr;
    s32* v41 = nullptr;
    s32* v42 = nullptr;
    s32* v43 = nullptr;
    s32* v44 = nullptr;
    s32* v45 = nullptr;
    s32 v46 = 0;
    s32 v47 = 0;
    s32 v48 = 0;
    s32 v49 = 0;
    s32* v50 = nullptr;
    s32 v51 = 0;
    s32* v52 = nullptr;
    s32* v53 = nullptr;
    s32* v54 = nullptr;
    s32* v55 = nullptr;
    s32* v56 = nullptr;
    s32* v57 = nullptr;
    s32* v58 = nullptr;
    s32* v59 = nullptr;
    s32* v60 = nullptr;
    s32 v61 = 0;
    s32 v62 = 0;
    s32 v63 = 0;
    s32 v64 = 0;
    s32* v65 = nullptr;
    s32 v66 = 0;
    s32* v67 = nullptr;
    s32* v68 = nullptr;
    s32* v69 = nullptr;
    s32* v70 = nullptr;
    s32* v71 = nullptr;
    s32* v72 = nullptr;
    s32* v73 = nullptr;
    s32* v74 = nullptr;
    s32* v75 = nullptr;
    s32 v76 = 0;
    s32 v77 = 0;
    s32* v78 = nullptr;
    s32 v79 = 0;
    s32 v80 = 0;
    s32* v81 = nullptr;
    s32 v82 = 0;
    s32 v83 = 0;
    u64 v84 = 0;
    s32 v85 = 0;
    f64 v86 = 0;
    f64 v87 = 0;
    s64 v88 = 0;
    f64 v90 = 0;
    f64 v91 = 0;
    s32 v92 = 0;
    char* str__FPce = nullptr;
    u32* v94 = nullptr;
    s32 v95 = 0;
    s32* v96 = nullptr;
    s32 v97 = 0;
    s32 v98 = 0;
    s32 v99 = 0;
    s32 v100 = 0;
    s32* v101 = nullptr;
    s32* v102 = nullptr;
    s32 v103 = 0;
    char* v104 = nullptr;
    s32 v105 = 0;
    char* v106 = nullptr;
    u16* v107 = nullptr;
    u32* v108 = nullptr;
    s32 i = 0;
    s32 v110 = 0;
    s16 v111 = 0;
    s32* v112 = nullptr;
    s32 v113 = 0;
    s16 v114 = 0;
    s32 v115 = 0;
    s32 v116 = 0;
    s32 sub_wep_nedan__Fi = 0;
    s32 v118 = 0;
    s32 v119 = 0;
    s32 v120 = 0;
    u64 v121 = 0;
    u64 v122 = 0;
    u64 v123 = 0;
    s32 v124 = 0;
    s32 v125 = 0;
    u16 v126 = 0;
    s32 v127 = 0;
    s32 v128 = 0;
    s32 v129 = 0;
    s16 v130 = 0;
    s32 v131 = 0;
    s16 v132 = 0;
    s32 v133 = 0;
    s32 v134 = 0;
    s32 v135 = 0;
    s32 wep_nedan__Fi = 0;
    s32 j = 0;
    s32 result = 0;
    s32 v139 = 0;
    s32 v140 = 0;
    s32 v141 = 0;
    s16 v142 = 0;
    s16 v143 = 0;
    char v144 = 0;
    s8 v145 = 0;

  v9 = a1[46];
  v10 = (s8)a1[1];
  v164 = v9;
  v11 = 0;
  v163 = at<s16>(a1, 32);
  v12 = 6;
  v164 = (s8)v9;
  a7 = 0;
  v165 = 1;
  if ( v10 < 100 )
  {
    if ( !*a1 )
    {
      a1[44] = 0;
      at<u16>(a1, 32) = 0;
      a1[46] = 0;
      at<u16>(a1, 24) = 1;
      *a1 = 0;
      a1[47] = 0;
      ++*a1;
    }
    v13 = (s8)a1[39];
    if ( v13 == 2 )
    {
      v61 = a1[40];
      v62 = 0;
      if ( v61 )
        v63 = 9;
      else
        v63 = g_scenario - 2;
      v64 = 0;
      v65 = P((s32*)((char*)(gc<u8>(0x80317800)) + 64 * v63));
      v66 = 2;
      do
      {
        if ( mem<s32>(v65) <= -1 )
          break;
        ++v62;
        v67 = P(v65 + 1);
        if ( mem<s32>(v67) <= -1 )
          break;
        ++v62;
        v68 = P(v67 + 1);
        if ( mem<s32>(v68) <= -1 )
          break;
        ++v62;
        v69 = P(v68 + 1);
        if ( mem<s32>(v69) <= -1 )
          break;
        ++v62;
        v70 = P(v69 + 1);
        if ( mem<s32>(v70) <= -1 )
          break;
        ++v62;
        v71 = P(v70 + 1);
        if ( mem<s32>(v71) <= -1 )
          break;
        ++v62;
        v72 = P(v71 + 1);
        if ( mem<s32>(v72) <= -1 )
          break;
        ++v62;
        v73 = P(v72 + 1);
        if ( mem<s32>(v73) <= -1 )
          break;
        ++v62;
        v74 = P(v73 + 1);
        if ( mem<s32>(v74) <= -1 )
          break;
        ++v62;
        v75 = P(v74 + 1);
        if ( mem<s32>(v75) <= -1 )
          break;
        ++v62;
        v65 = P(v75 + 1);
        v64 += 9;
        --v66;
      }
      while ( v66 );
      v12 = v62;
      if ( v61 )
        v2 = P((s32*)(gc<u8>(0x80317A40)));
      else
        v2 = P((s32*)((char*)(gc<u8>(0x80317800)) + 64 * g_scenario - 128));
      v11 = 3;
      v76 = at<s16>(a1, 32);
      v1 = 5;
      v77 = (s8)a1[46];
      v166 = 0;
      b_set_fm_caption_string(mem<s32>(v2 + (v77 + v76)));
      fm_caption__Fi = b_get_fm_caption(mem<s32>(v2 + ((s8)a1[46] + at<s16>(a1, 32))));
    }
    else if ( v13 >= 2 )
    {
      if ( v13 < 4 )
      {
        v78 = P(v155);
        v79 = 0;
        v80 = 3;
        do
        {
          mem<s32>(v78) = -1;
          v79 += 48;
          mem<s32>(v78 + (1)) = -1;
          mem<s32>(v78 + (2)) = -1;
          mem<s32>(v78 + (3)) = -1;
          mem<s32>(v78 + (4)) = -1;
          mem<s32>(v78 + (5)) = -1;
          mem<s32>(v78 + (6)) = -1;
          mem<s32>(v78 + (7)) = -1;
          mem<s32>(v78 + (8)) = -1;
          mem<s32>(v78 + (9)) = -1;
          mem<s32>(v78 + (10)) = -1;
          mem<s32>(v78 + (11)) = -1;
          mem<s32>(v78 + (12)) = -1;
          mem<s32>(v78 + (13)) = -1;
          mem<s32>(v78 + (14)) = -1;
          mem<s32>(v78 + (15)) = -1;
          mem<s32>(v78 + (16)) = -1;
          mem<s32>(v78 + (17)) = -1;
          mem<s32>(v78 + (18)) = -1;
          mem<s32>(v78 + (19)) = -1;
          mem<s32>(v78 + (20)) = -1;
          mem<s32>(v78 + (21)) = -1;
          mem<s32>(v78 + (22)) = -1;
          mem<s32>(v78 + (23)) = -1;
          mem<s32>(v78 + (24)) = -1;
          mem<s32>(v78 + (25)) = -1;
          mem<s32>(v78 + (26)) = -1;
          mem<s32>(v78 + (27)) = -1;
          mem<s32>(v78 + (28)) = -1;
          mem<s32>(v78 + (29)) = -1;
          mem<s32>(v78 + (30)) = -1;
          mem<s32>(v78 + (31)) = -1;
          mem<s32>(v78 + (32)) = -1;
          mem<s32>(v78 + (33)) = -1;
          mem<s32>(v78 + (34)) = -1;
          mem<s32>(v78 + (35)) = -1;
          mem<s32>(v78 + (36)) = -1;
          mem<s32>(v78 + (37)) = -1;
          mem<s32>(v78 + (38)) = -1;
          mem<s32>(v78 + (39)) = -1;
          mem<s32>(v78 + (40)) = -1;
          mem<s32>(v78 + (41)) = -1;
          mem<s32>(v78 + (42)) = -1;
          mem<s32>(v78 + (43)) = -1;
          mem<s32>(v78 + (44)) = -1;
          mem<s32>(v78 + (45)) = -1;
          mem<s32>(v78 + (46)) = -1;
          mem<s32>(v78 + (47)) = -1;
          v78 += 48;
          --v80;
        }
        while ( v80 );
        v81 = P(&v155[v79]);
        v82 = 150 - v79;
        if ( v79 < 150 )
        {
          do
          {
            mem<s32>(v81++) = -1;
            --v82;
          }
          while ( v82 );
        }
        v83 = (s8)a1[44];
        if ( v83 == 2 )
        {
          v11 = 2;
          v2 = P(v155);
          v12 = shop_nandemo_list(2, P(v155));
          v1 = 11;
          b_set_sub_wep_caption_string(v155[(s8)a1[46] + at<s16>(a1, 32)]);
          fm_caption__Fi = b_get_sub_wep_caption(v155[(s8)a1[46] + at<s16>(a1, 32)]);
        }
        else if ( v83 >= 2 )
        {
          if ( v83 < 4 )
          {
            v11 = 3;
            v2 = P(v155);
            v12 = shop_nandemo_list(3, P(v155));
            v1 = 5;
            b_set_fm_caption_string(v155[(s8)a1[46] + at<s16>(a1, 32)]);
            fm_caption__Fi = b_get_fm_caption(v155[(s8)a1[46] + at<s16>(a1, 32)]);
          }
        }
        else if ( a1[44] )
        {
          if ( v83 >= 0 )
          {
            v11 = 1;
            v2 = P(v155);
            v12 = shop_nandemo_list(1, P(v155));
            v1 = 4;
            b_set_wep_caption_string(v155[(s8)a1[46] + at<s16>(a1, 32)]);
            fm_caption__Fi = b_get_wep_caption(v155[(s8)a1[46] + at<s16>(a1, 32)]);
          }
        }
        else
        {
          v11 = 0;
          v2 = P(v155);
          v12 = shop_nandemo_list(0, P(v155));
          v1 = 3;
          b_set_item_caption_string(v155[(s8)a1[46] + at<s16>(a1, 32)]);
          fm_caption__Fi = b_get_item_caption(v155[(s8)a1[46] + at<s16>(a1, 32)]);
        }
        v166 = 3;
      }
    }
    else if ( a1[39] )
    {
      if ( v13 >= 0 )
      {
        if ( a1[44] == 1 )
        {
          v46 = a1[40];
          v47 = 0;
          if ( v46 )
            v48 = 9;
          else
            v48 = g_scenario - 2;
          v49 = 0;
          v50 = P((s32*)((char*)(gc<u8>(0x80317580)) + 64 * v48));
          v51 = 2;
          do
          {
            if ( mem<s32>(v50) <= -1 )
              break;
            ++v47;
            v52 = P(v50 + 1);
            if ( mem<s32>(v52) <= -1 )
              break;
            ++v47;
            v53 = P(v52 + 1);
            if ( mem<s32>(v53) <= -1 )
              break;
            ++v47;
            v54 = P(v53 + 1);
            if ( mem<s32>(v54) <= -1 )
              break;
            ++v47;
            v55 = P(v54 + 1);
            if ( mem<s32>(v55) <= -1 )
              break;
            ++v47;
            v56 = P(v55 + 1);
            if ( mem<s32>(v56) <= -1 )
              break;
            ++v47;
            v57 = P(v56 + 1);
            if ( mem<s32>(v57) <= -1 )
              break;
            ++v47;
            v58 = P(v57 + 1);
            if ( mem<s32>(v58) <= -1 )
              break;
            ++v47;
            v59 = P(v58 + 1);
            if ( mem<s32>(v59) <= -1 )
              break;
            ++v47;
            v60 = P(v59 + 1);
            if ( mem<s32>(v60) <= -1 )
              break;
            ++v47;
            v50 = P(v60 + 1);
            v49 += 9;
            --v51;
          }
          while ( v51 );
          v12 = v47;
          if ( v46 )
            v2 = P((s32*)(gc<u8>(0x803177C0)));
          else
            v2 = P((s32*)((char*)(gc<u8>(0x80317580)) + 64 * g_scenario - 128));
          v11 = 2;
          v1 = 11;
          b_set_sub_wep_caption_string(mem<s32>(v2 + ((s8)a1[46] + at<s16>(a1, 32))));
          fm_caption__Fi = b_get_sub_wep_caption(mem<s32>(v2 + ((s8)a1[46] + at<s16>(a1, 32))));
        }
        else if ( !a1[44] )
        {
          v31 = a1[40];
          v32 = 0;
          if ( v31 )
            v33 = 9;
          else
            v33 = g_scenario - 2;
          v34 = 0;
          v35 = P((s32*)((char*)(gc<u8>(0x80317300)) + 64 * v33));
          v36 = 2;
          do
          {
            if ( mem<s32>(v35) <= -1 )
              break;
            ++v32;
            v37 = P(v35 + 1);
            if ( mem<s32>(v37) <= -1 )
              break;
            ++v32;
            v38 = P(v37 + 1);
            if ( mem<s32>(v38) <= -1 )
              break;
            ++v32;
            v39 = P(v38 + 1);
            if ( mem<s32>(v39) <= -1 )
              break;
            ++v32;
            v40 = P(v39 + 1);
            if ( mem<s32>(v40) <= -1 )
              break;
            ++v32;
            v41 = P(v40 + 1);
            if ( mem<s32>(v41) <= -1 )
              break;
            ++v32;
            v42 = P(v41 + 1);
            if ( mem<s32>(v42) <= -1 )
              break;
            ++v32;
            v43 = P(v42 + 1);
            if ( mem<s32>(v43) <= -1 )
              break;
            ++v32;
            v44 = P(v43 + 1);
            if ( mem<s32>(v44) <= -1 )
              break;
            ++v32;
            v45 = P(v44 + 1);
            if ( mem<s32>(v45) <= -1 )
              break;
            ++v32;
            v35 = P(v45 + 1);
            v34 += 9;
            --v36;
          }
          while ( v36 );
          v12 = v32;
          if ( v31 )
            v2 = P((s32*)(gc<u8>(0x80317540)));
          else
            v2 = P((s32*)((char*)(gc<u8>(0x80317300)) + 64 * g_scenario - 128));
          v11 = 1;
          v1 = 4;
          b_set_wep_caption_string(mem<s32>(v2 + ((s8)a1[46] + at<s16>(a1, 32))));
          fm_caption__Fi = b_get_wep_caption(mem<s32>(v2 + ((s8)a1[46] + at<s16>(a1, 32))));
        }
        v166 = 1;
      }
    }
    else
    {
      v14 = a1[40];
      v15 = 0;
      if ( v14 )
        v16 = 9;
      else
        v16 = g_scenario - 2;
      v17 = 0;
      v18 = P((s32*)((char*)(gc<u8>(0x80317080)) + 64 * v16));
      v19 = 2;
      do
      {
        if ( mem<s32>(v18) <= -1 )
          break;
        ++v15;
        v20 = P(v18 + 1);
        if ( mem<s32>(v20) <= -1 )
          break;
        ++v15;
        v21 = P(v20 + 1);
        if ( mem<s32>(v21) <= -1 )
          break;
        ++v15;
        v22 = P(v21 + 1);
        if ( mem<s32>(v22) <= -1 )
          break;
        ++v15;
        v23 = P(v22 + 1);
        if ( mem<s32>(v23) <= -1 )
          break;
        ++v15;
        v24 = P(v23 + 1);
        if ( mem<s32>(v24) <= -1 )
          break;
        ++v15;
        v25 = P(v24 + 1);
        if ( mem<s32>(v25) <= -1 )
          break;
        ++v15;
        v26 = P(v25 + 1);
        if ( mem<s32>(v26) <= -1 )
          break;
        ++v15;
        v27 = P(v26 + 1);
        if ( mem<s32>(v27) <= -1 )
          break;
        ++v15;
        v28 = P(v27 + 1);
        if ( mem<s32>(v28) <= -1 )
          break;
        ++v15;
        v18 = P(v28 + 1);
        v17 += 9;
        --v19;
      }
      while ( v19 );
      v12 = v15;
      if ( v14 )
        v2 = P((s32*)(gc<u8>(0x803172C0)));
      else
        v2 = P((s32*)((char*)(gc<u8>(0x80317080)) + 64 * g_scenario - 128));
      v11 = 0;
      v29 = at<s16>(a1, 32);
      v1 = 3;
      v30 = (s8)a1[46];
      v166 = 0;
      b_set_item_caption_string(mem<s32>(v2 + (v30 + v29)));
      fm_caption__Fi = b_get_item_caption(mem<s32>(v2 + ((s8)a1[46] + at<s16>(a1, 32))));
    }
    v169 = v12 - 8;
    if ( v12 - 8 < 0 )
      v169 = 0;
  }
  if ( a1[43] == 1 )
  {
    disp_buy_win(P(a1), mem<s32>(v2 + ((s8)a1[46] + at<s16>(a1, 32))), 1, v11);
    disp_sprite(307, 32 * (s8)a1[5] + 282, 475, at<s16>(a1, 18) | 0xFF000000, 18, 2, nullptr);
    v84 = name2id("subgamen");
    print_mes2(349, 284, 32, -1, -1, v84, 200, 2);
    at<u16>(a1, 34) += 4;
    if ( at<s16>(a1, 34) >= 194 )
      at<u16>(a1, 34) = -4;
    disp_sprite(289, 271, 466, 0xFFFFFFFF, 18, 2, nullptr);
  }
  if ( a1[43] )
    disp_sprite(32, 28 * (s8)a1[46] + 127, 960, 0xFFFFu, 18, 4, nullptr);
  else
    disp_sprite(32, 28 * (s8)a1[46] + 127, 960, at<s16>(a1, 18) | 0xFF000000, 18, 4, nullptr);
  v156 = (v12 / 8) ^ 0x80000000;
  v85 = v12;
  v86 = (f32)((f64)(s32)((v12 / 8)));
  if ( (s32)(rol32((v12 << 29) - ((u32)v12 >> 31), 3) + ((u32)v12 >> 31)) > 0 )
    v86 = (f32)((f32)((f64)(s32)((v12 / 8))) + 1.0f);
  v157 = (v12 - 8) ^ 0x80000000;
  v87 = (f32)((f32)(204.0f / (f32)v86) - 2.0f);
  if ( (f32)((f64)(s32)((v12 - 8))) <= (f64)0.0f )
    v85 = 9;
  v159 = v85 ^ 0x80000000;
  v158 = at<s16>(a1, 32) ^ 0x80000000 | 0x4330000000000000LL;
  v161 = (s32)(f32)((f32)((f32)((f64)(s32)(at<s16>(a1, 32))) * (f32)((f32)(202.0f - (f32)((f32)(204.0f / (f32)v86) - 2.0f)) / (f32)((f32)((f64)(s32)(v85)) - 8.0f))) + 130.0f);
  v162 = (s32)(f32)((f32)((f32)(204.0f / (f32)v86) - 2.0f) + (f32)((f32)((f32)((f64)(s32)(at<s16>(a1, 32))) * (f32)((f32)(202.0f - (f32)((f32)(204.0f / (f32)v86) - 2.0f)) / (f32)((f32)((f64)(s32)(v85)) - 8.0f))) + 130.0f));
  disp_panel(396, v161, 403, v162, 0xC1C1C1FF, 18, 6);
  v88 = 0x4330000000000000LL;
  v90 = (f32)(2.0f + (f32)v87);
  v91 = 130.0f;
  while ( 1 )
  {
    v162 = v88 ^ 0x80000000LL;
    if ( (f32)((f32)(s32)(v88)) >= v86 )
      break;
    v162 = v88 ^ 0x80000000LL;
    v161 = (s32)(f32)((f32)((f32)((f32)(s32)(v88)) * (f32)v90) + (f32)v91);
    v159 = (s32)(f32)((f32)v87 + (f32)((f32)((f32)((f32)(s32)(v88)) * (f32)v90) + (f32)v91));
    disp_panel(396, v161, 403, (s16)(v159), 0xC94A00FF, 18, 6);
    v88 = v88 + 1;
  }
  v92 = shop_search_num(mem<s32>(v2 + ((s8)a1[46] + at<s16>(a1, 32))), v11, 2);
  str__FPce = P((char*)make_str("%d", v92));
  print_number_font(526, 301, P(str__FPce), 0, 4);
  disp_basic_win(P(a1), 0, mem<s32>(v2 + ((s8)a1[46] + at<s16>(a1, 32))), v11);
  v178 = mem<s32>(gc<u8>(0x8026D874));
  v176 = mem<s32>(gc<u8>(0x8026D878));
  v153[2] = mem<s32>(gc<u8>(0x8026D868));
  v152[1] = mem<s32>(gc<u8>(0x8026D874));
  v152[2] = mem<s32>(gc<u8>(0x8026D878));
  v177 = mem<s32>(gc<u8>(0x8026D87C));
  v154[0] = mem<s32>(gc<u8>(0x8026D828));
  v154[1] = mem<s32>(gc<u8>(0x8026D82C));
  v154[2] = mem<s32>(gc<u8>(0x8026D830));
  v154[3] = mem<s32>(gc<u8>(0x8026D834));
  v154[4] = mem<s32>(gc<u8>(0x8026D838));
  v154[5] = mem<s32>(gc<u8>(0x8026D83C));
  v154[6] = mem<s32>(gc<u8>(0x8026D840));
  v154[7] = mem<s32>(gc<u8>(0x8026D844));
  v154[8] = mem<s32>(gc<u8>(0x8026D848));
  v154[9] = mem<s32>(gc<u8>(0x8026D84C));
  v154[10] = mem<s32>(gc<u8>(0x8026D850));
  v154[11] = mem<s32>(gc<u8>(0x8026D854));
  v154[12] = mem<s32>(gc<u8>(0x8026D858));
  v154[13] = mem<s32>(gc<u8>(0x8026D85C));
  v153[0] = mem<s32>(gc<u8>(0x8026D860));
  v153[1] = mem<s32>(gc<u8>(0x8026D864));
  v153[3] = mem<s32>(gc<u8>(0x8026D86C));
  v152[0] = mem<s32>(gc<u8>(0x8026D870));
  v152[3] = mem<s32>(gc<u8>(0x8026D87C));
  if ( v11 )
  {
    v94 = P(v154);
    v95 = 0;
    v96 = P(&g_frameCount);
    while ( v95 < mem<u8>(gc<u8>(0x804A3294)) )
    {
      if ( v11 == 2 )
      {
        v97 = b_sub_wep_equip_check(mem<s32>(v2 + ((s8)a1[46] + at<s16>(a1, 32))), mem<s8>(reinterpret_cast<u8*>(v96) + 4661));
      }
      else if ( v11 >= 2 )
      {
        v97 = b_fm_equip_check(mem<s32>(v2 + ((s8)a1[46] + at<s16>(a1, 32))), mem<s8>(reinterpret_cast<u8*>(v96) + 4661));
      }
      else
      {
        v97 = b_wep_equip_check(mem<s32>(v2 + ((s8)a1[46] + at<s16>(a1, 32))), mem<s8>(reinterpret_cast<u8*>(v96) + 4661));
      }
      if ( v97 == 1 )
      {
        v98 = mem<s8>(reinterpret_cast<u8*>(v96) + 4661);
        v99 = mem<s32>(v2 + ((s8)a1[46] + at<s16>(a1, 32)));
        if ( v11 == 2 )
        {
          v101 = P(&(&g_frameCount)[53 * v98]);
          v100 = mem<s16>(reinterpret_cast<u8*>(v101) + 3330) == v99;
          if ( mem<s16>(reinterpret_cast<u8*>(v101) + 3332) == v99 )
            ++v100;
        }
        else if ( v11 >= 2 )
        {
          v102 = P(&(&g_frameCount)[53 * v98]);
          v100 = mem<s16>(reinterpret_cast<u8*>(v102) + 3336) == v99;
          v103 = mem<s16>(reinterpret_cast<u8*>(v102) + 3338);
          v104 = P((char*)v102 + 2);
          if ( v103 == v99 )
            ++v100;
          v105 = mem<s16>(reinterpret_cast<u8*>(v104) + 3338);
          v106 = P(v104 + 2);
          if ( v105 == v99 )
            ++v100;
          if ( mem<s16>(reinterpret_cast<u8*>(v106) + 3338) == v99 )
            ++v100;
        }
        else
        {
          v100 = shiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * v98 + 832))) == v99;
        }
        v107 = P(v152);
        v108 = P(v153);
        for ( i = 0; i < v100; ++i )
        {
          disp_sprite(P(mem<u32>(v94) + mem<u32>(v108)), mem<u16>(reinterpret_cast<u8*>(v94) + 4) + mem<u16>(v107), 566, 0xFFFF00FF, 17, 5, nullptr);
          v107 += 2;
          ++v108;
        }
        disp_sprite(P(mem<u32>(v94)), P(mem<u32>(v94 + (1))), mem<s8>(reinterpret_cast<u8*>(v96) + 4661) + 542, 0xFFFFFFFF, 17, 5, nullptr);
        v94 += 2;
      }
      v96 = P((s32*)((char*)v96 + 1));
      ++v95;
    }
  }
  v110 = 0;
  v111 = 130;
  v112 = P((v2 + (at<s16>(a1, 32))));
  v113 = 133;
  v114 = 138;
  do
  {
    v115 = mem<s32>(v112);
    v116 = 0;
    if ( mem<s32>(v112) == -1 )
      break;
    if ( v11 == 2 )
    {
      sub_wep_nedan__Fi = b_get_sub_wep_nedan(v115);
    }
    else if ( v11 >= 2 )
    {
      sub_wep_nedan__Fi = b_get_fm_nedan(v115);
    }
    else
    {
      sub_wep_nedan__Fi = v11 ? b_get_wep_nedan(v115) : b_get_item_nedan(v115);
    }
    if ( mem<s32>(gc<u8>(0x804A2C94)) - sub_wep_nedan__Fi >= 0 )
    {
      if ( shop_search_num(mem<s32>(v112), v11, 2) == 9 )
        v116 = 7;
    }
    else
    {
      v116 = 7;
    }
    disp_dic(34, v111, v1, mem<s32>(v112), v116, 255, 4);
    shop_disp_spkazu(sub_wep_nedan__Fi, 299, v113, 6, -v116);
    disp_sprite(379, v114, 568, 0xFFFFFFFF, 17, 5, nullptr);
    ++v110;
    v111 += 28;
    v113 += 28;
    v114 += 28;
    ++v112;
  }
  while ( v110 < 8 );
  v118 = (s8)a1[46] + at<s16>(a1, 32);
  v151[0] = mem<s32>(gc<u8>(0x8026D880));
  v119 = mem<s32>(v2 + (v118));
  v151[1] = mem<s32>(gc<u8>(0x8026D884));
  v151[2] = mem<s32>(gc<u8>(0x8026D888));
  v151[3] = mem<s32>(gc<u8>(0x8026D88C));
  if ( shop_search_num(v119, v11, 2) < 9 )
  {
    v120 = mem<s32>(v2 + ((s8)a1[46] + at<s16>(a1, 32)));
    if ( v11 == 2 )
    {
      fm_nedan__Fi = b_get_sub_wep_nedan(v120);
    }
    else if ( v11 >= 2 )
    {
      fm_nedan__Fi = b_get_fm_nedan(v120);
    }
    else if ( v11 )
    {
      fm_nedan__Fi = b_get_wep_nedan(v120);
    }
    else
    {
      fm_nedan__Fi = b_get_item_nedan(v120);
    }
    if ( mem<s32>(gc<u8>(0x804A2C94)) - fm_nedan__Fi < 0 )
      a7 = 560;
  }
  else
  {
    a7 = 561;
  }
  if ( !a7 )
    a7 = v151[v11];
  if ( a1[43] )
  {
    v122 = name2id("subgamen");
    print_mes2(24, 20, 24, -1, -1, v122, 565, 4);
  }
  else
  {
    v121 = name2id("subgamen");
    print_mes2(24, 20, 24, -1, -1, v121, a7, 4);
  }
  if ( fm_caption__Fi > 0 )
  {
    v123 = name2id("caption");
    print_mes2(24, 380, 24, -1, -1, v123, fm_caption__Fi, 4);
  }
  v124 = a1[43];
  if ( v124 )
  {
    if ( v124 == 1 )
    {
      v135 = mem<s32>(v2 + ((s8)a1[46] + at<s16>(a1, 32)));
      if ( v11 == 2 )
      {
        wep_nedan__Fi = b_get_sub_wep_nedan(v135);
      }
      else if ( v11 >= 2 )
      {
        wep_nedan__Fi = b_get_fm_nedan(v135);
      }
      else if ( v11 )
      {
        wep_nedan__Fi = b_get_wep_nedan(v135);
      }
      else
      {
        wep_nedan__Fi = b_get_item_nedan(v135);
      }
      for ( j = 1; j < 10 - shop_search_num(mem<s32>(v2 + ((s8)a1[46] + at<s16>(a1, 32))), v11, 2); ++j )
      {
        if ( mem<s32>(gc<u8>(0x804A2C94)) >= wep_nedan__Fi * j )
          v165 = j;
        if ( !(((u32)(wep_nedan__Fi * j) >> 31) + (mem<s32>(gc<u8>(0x804A2C94)) >= (u32)(wep_nedan__Fi * j)) + (mem<s32>(gc<u8>(0x804A2C94)) >> 31)) )
          j = 100;
      }
      if ( (g_pad[0].trig & 0x100) != 0 )
      {
        if ( a1[5] == 1 )
        {
          result = 1;
          a1[5] = 0;
          a1[43] = 0;
          at<u16>(a1, 24) = 1;
          at<u16>(a1, 36) = 2;
          goto LABEL_318;
        }
        v139 = mem<s32>(v2 + ((s8)a1[46] + at<s16>(a1, 32)));
        if ( v11 == 2 )
        {
          item_nedan__Fi = b_get_sub_wep_nedan(v139);
        }
        else if ( v11 >= 2 )
        {
          item_nedan__Fi = b_get_fm_nedan(v139);
        }
        else if ( v11 )
        {
          item_nedan__Fi = b_get_wep_nedan(v139);
        }
        else
        {
          item_nedan__Fi = b_get_item_nedan(v139);
        }
        v140 = 0;
        mem<s32>(gc<u8>(0x804A2C94)) -= at<s16>(a1, 24) * item_nedan__Fi;
        while ( 1 )
        {
          v141 = at<s16>(a1, 24);
          if ( v140 >= v141 )
            break;
          if ( v11 == 2 )
          {
            item_add(mem<s32>(v2 + ((s8)a1[46] + at<s16>(a1, 32))) | 0x30000);
          }
          else if ( v11 >= 2 )
          {
            item_add(mem<s32>(v2 + ((s8)a1[46] + at<s16>(a1, 32))) | 0x20000);
          }
          else if ( v11 )
          {
            item_add(mem<s32>(v2 + ((s8)a1[46] + at<s16>(a1, 32))) | 0x10000);
          }
          else
          {
            item_add(mem<s32>(v2 + ((s8)a1[46] + at<s16>(a1, 32))));
          }
          ++v140;
        }
        if ( v11 == 2 )
        {
          G<s32>(0x804A2A98) += v141;
          v171 = b_get_sub_wep_nedan(mem<s32>(v2 + ((s8)a1[46] + at<s16>(a1, 32))));
          G<s32>(0x804A2A9C) += at<s16>(a1, 24) * v171;
          if ( G<s32>(0x804A2A98) > 99999999 )
            G<s32>(0x804A2A98) = 99999999;
          if ( G<s32>(0x804A2A9C) > 99999999 )
            G<s32>(0x804A2A9C) = 99999999;
        }
        else if ( v11 >= 2 )
        {
          G<s32>(0x804A2AA0) += v141;
          v170 = b_get_fm_nedan(mem<s32>(v2 + ((s8)a1[46] + at<s16>(a1, 32))));
          G<s32>(0x804A2AA4) += at<s16>(a1, 24) * v170;
          if ( G<s32>(0x804A2AA0) > 99999999 )
            G<s32>(0x804A2AA0) = 99999999;
          if ( G<s32>(0x804A2AA4) > 99999999 )
            G<s32>(0x804A2AA4) = 99999999;
        }
        else if ( v11 )
        {
          G<s32>(0x804A2A90) += v141;
          v172 = b_get_wep_nedan(mem<s32>(v2 + ((s8)a1[46] + at<s16>(a1, 32))));
          G<s32>(0x804A2A94) += at<s16>(a1, 24) * v172;
          if ( G<s32>(0x804A2A90) > 99999999 )
            G<s32>(0x804A2A90) = 99999999;
          if ( G<s32>(0x804A2A94) > 99999999 )
            G<s32>(0x804A2A94) = 99999999;
          check_target_data(4);
        }
        else
        {
          G<s32>(0x804A2A88) += v141;
          v173 = b_get_item_nedan(mem<s32>(v2 + ((s8)a1[46] + at<s16>(a1, 32))));
          G<s32>(0x804A2A8C) += at<s16>(a1, 24) * v173;
          if ( G<s32>(0x804A2A90) > 99999999 )
            G<s32>(0x804A2A90) = 99999999;
          if ( G<s32>(0x804A2A94) > 99999999 )
            G<s32>(0x804A2A94) = 99999999;
          check_target_data(5);
        }
        check_target_data(3);
        at<u16>(a1, 36) = 46;
        a1[5] = 0;
        at<u16>(a1, 24) = 1;
        a1[43] = 0;
      }
      else if ( (g_pad[0].trig & 0x200) != 0 )
      {
        a1[43] = 0;
        at<u16>(a1, 24) = 1;
        at<u16>(a1, 36) = 2;
        a1[5] = 0;
      }
      else if ( (g_pad[0].repeat & 1) != 0 )
      {
        v142 = at<u16>(a1, 24) - 1;
        at<u16>(a1, 24) = P(v142);
        if ( v142 < 1 )
          at<u16>(a1, 24) = P(v165);
        at<u16>(a1, 36) = 0;
      }
      else if ( (g_pad[0].repeat & 2) != 0 )
      {
        v143 = at<u16>(a1, 24) + 1;
        at<u16>(a1, 24) = P(v143);
        if ( v143 > v165 )
          at<u16>(a1, 24) = 1;
        at<u16>(a1, 36) = 0;
      }
      else if ( (g_pad[0].repeat & 8) != 0 )
      {
        v144 = a1[5] - 1;
        a1[5] = v144;
        if ( v144 >= 0 )
          at<u16>(a1, 36) = 0;
        else
          a1[5] = 0;
      }
      else if ( (g_pad[0].repeat & 4) != 0 )
      {
        v145 = a1[5] + 1;
        a1[5] = v145;
        if ( v145 <= 1 )
          at<u16>(a1, 36) = 0;
        else
          a1[5] = 1;
      }
    }
  }
  else
  {
    v125 = -1;
    if ( (&G<s16>(0x8047858C))[0] && !at<u32>(a1, 8) )
    {
      v126 = g_pad[0].cstickAngle + 0x2000;
      at<u32>(a1, 8) = 10;
      v125 = v126 >> 14;
    }
    if ( (g_pad[0].trig & 0x100) != 0 )
    {
      v127 = shop_search_num(mem<s32>(v2 + ((s8)a1[46] + at<s16>(a1, 32))), v11, 2) < 9;
      v128 = mem<s32>(v2 + ((s8)a1[46] + at<s16>(a1, 32)));
      if ( v11 == 2 )
      {
        v129 = b_get_sub_wep_nedan(v128);
      }
      else if ( v11 >= 2 )
      {
        v129 = b_get_fm_nedan(v128);
      }
      else if ( v11 )
      {
        v129 = b_get_wep_nedan(v128);
      }
      else
      {
        v129 = b_get_item_nedan(v128);
      }
      if ( mem<s32>(gc<u8>(0x804A2C94)) - v129 < 0 )
        v127 = 0;
      if ( v127 )
      {
        a1[43] = 1;
        at<u16>(a1, 36) = 1;
      }
      else
      {
        at<u16>(a1, 36) = 3;
      }
    }
    else if ( (g_pad[0].trig & 0x200) != 0 )
    {
      a1[45] = 0;
      at<u16>(a1, 36) = 2;
    }
    else if ( (g_pad[0].repeat & 8) != 0 )
    {
      if ( (--a1[46] & 0x80u) != 0 )
      {
        if ( v12 >= 8 )
        {
          a1[46] = 0;
          v130 = at<u16>(a1, 32) - 1;
          at<u16>(a1, 32) = P(v130);
          if ( v130 < 0 )
          {
            at<u16>(a1, 32) = P(v12 - 8);
            a1[46] = 7;
          }
        }
        else
        {
          a1[46] = v12 - 1;
        }
      }
      at<u16>(a1, 36) = 0;
    }
    else if ( (g_pad[0].repeat & 4) != 0 )
    {
      v131 = (s8)++a1[46];
      if ( v131 <= v12 - 1 )
      {
        if ( v131 > 7 )
        {
          a1[46] = 7;
          v132 = at<u16>(a1, 32) + 1;
          at<u16>(a1, 32) = P(v132);
          if ( v132 <= v169 )
          {
            at<u16>(a1, 36) = 0;
          }
          else
          {
            at<u16>(a1, 32) = 0;
            a1[46] = 0;
          }
        }
      }
      else
      {
        a1[46] = 0;
      }
      at<u16>(a1, 36) = 0;
    }
    else if ( (g_pad[0].repeat & 0x40) != 0 )
    {
      at<u16>(a1, 36) = 0;
      if ( (--a1[44] & 0x80u) != 0 )
        a1[44] = v166;
      v133 = (s8)a1[39];
      if ( v133 == 1 || v133 == 3 )
      {
        at<u16>(a1, 32) = 0;
        a1[46] = 0;
      }
    }
    else if ( (g_pad[0].repeat & 0x20) != 0 )
    {
      at<u16>(a1, 36) = 0;
      if ( (s8)++a1[44] > v166 )
        a1[44] = 0;
      v134 = (s8)a1[39];
      if ( v134 == 1 || v134 == 3 )
      {
        at<u16>(a1, 32) = 0;
        a1[46] = 0;
      }
    }
    else if ( v125 == 2 || (g_pad[0].repeat & 2) != 0 )
    {
      if ( v12 >= 8 )
        at<u16>(a1, 32) += 8;
      else
        a1[46] = v12 - 1;
      if ( at<s16>(a1, 32) > v169 )
      {
        at<u16>(a1, 32) = P(v169);
        a1[46] = 7;
      }
    }
    else if ( !v125 || (g_pad[0].repeat & 1) != 0 )
    {
      at<u16>(a1, 32) -= 8;
      if ( at<s16>(a1, 32) < 0 )
      {
        at<u16>(a1, 32) = 0;
        a1[46] = 0;
      }
    }
  }
  if ( v164 != (s8)a1[46] )
    at<u16>(a1, 36) = 0;
  if ( v163 != at<s16>(a1, 32) )
    at<u16>(a1, 36) = 0;
  result = at<u32>(a1, 8);
  if ( result > 0 )
    at<u32>(a1, 8) = P(result - 1);
LABEL_318:
  return result;
}

// 800D2B8C shop_main_menu__FP9SHOP_WORK
s32 shop_main_menu(u8* a1) {
    s32 v2 = 0;
    s32 v3 = 0;
    char v4 = 0;
    s8 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s16 v8 = 0;
    u64 v9 = 0;
    s32 v10 = 0;
    s16 v11 = 0;
    s16 v12 = 0;
    u64 v13 = 0;
    u64 v14 = 0;
    u32 v16[4] = {};
    u32 v17[17] = {};

  v2 = (s8)a1[1];
  v17[0] = mem<s32>(gc<u8>(0x8026D7C8));
  v17[1] = mem<s32>(gc<u8>(0x8026D7CC));
  v17[2] = mem<s32>(gc<u8>(0x8026D7D0));
  v17[3] = mem<s32>(gc<u8>(0x8026D7D4));
  v17[4] = mem<s32>(gc<u8>(0x8026D7D8));
  v17[5] = mem<s32>(gc<u8>(0x8026D7DC));
  v17[6] = mem<s32>(gc<u8>(0x8026D7E0));
  v17[7] = mem<s32>(gc<u8>(0x8026D7E4));
  v17[8] = mem<s32>(gc<u8>(0x8026D7E8));
  v17[9] = mem<s32>(gc<u8>(0x8026D7EC));
  v17[10] = mem<s32>(gc<u8>(0x8026D7F0));
  v17[11] = mem<s32>(gc<u8>(0x8026D7F4));
  v17[12] = mem<s32>(gc<u8>(0x8026D7F8));
  v17[13] = mem<s32>(gc<u8>(0x8026D7FC));
  v17[14] = mem<s32>(gc<u8>(0x8026D800));
  v17[15] = mem<s32>(gc<u8>(0x8026D804));
  v16[0] = mem<s32>(gc<u8>(0x8026D808));
  v16[1] = mem<s32>(gc<u8>(0x8026D80C));
  v16[2] = mem<s32>(gc<u8>(0x8026D810));
  v16[3] = mem<s32>(gc<u8>(0x8026D814));
  if ( v2 < 100 )
  {
    if ( *a1 == 1 )
    {
      if ( (g_pad[0].trig & 0x100) != 0 )
      {
        v3 = (s8)a1[42];
        if ( v3 == v16[(s8)a1[39]] )
          a1[1] = 100;
        else
          a1[45] = v3 + 1;
        at<u16>(a1, 36) = 1;
        *a1 = 0;
      }
      else if ( (g_pad[0].trig & 0x200) != 0 )
      {
        a1[1] = 100;
        at<u16>(a1, 36) = 2;
      }
      else if ( (g_pad[0].repeat & 8) != 0 )
      {
        v4 = a1[42] - 1;
        a1[42] = v4;
        if ( v4 < 0 )
          a1[42] = v16[(s8)a1[39]];
        at<u16>(a1, 36) = 0;
      }
      else if ( (g_pad[0].repeat & 4) != 0 )
      {
        v5 = a1[42] + 1;
        a1[42] = v5;
        if ( v5 > v16[(s8)a1[39]] )
          a1[42] = 0;
        at<u16>(a1, 36) = 0;
      }
    }
    else if ( !*a1 && !check_fade() )
    {
      ++*a1;
    }
  }
  if ( a1[43] )
    disp_sprite2(49, 28 * (s8)a1[42] + 74, P((gc<u8>(0x80317A98))), at<s16>(a1, 18) | 0xFF00, 18, 4);
  else
    disp_sprite2( 49, 28 * (s8)a1[42] + 74, P((gc<u8>(0x80317A98))), at<s16>(a1, 18) | 0xFF000000, 18, 4);
  if ( v16[(s8)a1[39]] == 2 )
  {
    v6 = 0;
    v7 = 550;
    v8 = 75;
    do
    {
      if ( v7 == 551 )
        v7 = 552;
      v9 = name2id("subgamen");
      disp_mes2(60, v8, v9, v7, 0, 255, 4, 24, 24);
      ++v6;
      ++v7;
      v8 += 28;
    }
    while ( v6 < 3 );
  }
  else
  {
    v10 = 0;
    v11 = 550;
    v12 = 75;
    do
    {
      v13 = name2id("subgamen");
      disp_mes2(60, v12, v13, v11, 0, 255, 4, 24, 24);
      ++v10;
      ++v11;
      v12 += 28;
    }
    while ( v10 < 4 );
  }
  v14 = name2id("subgamen");
  disp_mes2(24, 20, v14, v17[4 * (s8)a1[39] + (s8)a1[42]], 0, 255, 4, 24, 24);
  disp_sprite(32, 62, 966, 0xFFFFFFFF, 18, 6, nullptr);
  disp_panel(0, 0, 640, 52, 0x9Bu, 18, 6);
  { disp_panel(0, 368, 640, 448, 0x9Bu, 18, 6); return 0; }
}

// 800D2FBC shop__FP7task_st
void shop(task_st* t) {
    u8* v2 = nullptr;
    s8 v3 = 0;
    s32* v4 = nullptr;
    s32 v5 = 0;
    s32* v6 = nullptr;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32* v10 = nullptr;
    s32 v11 = 0;
    s32 v12 = 0;
    s32* v13 = nullptr;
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
    s32 v29 = 0;
    s32 v30 = 0;
    s32* v31 = nullptr;
    s32 v32 = 0;
    s32 v33 = 0;
    s32* v34 = nullptr;
    s32 v35 = 0;
    s32* v36 = nullptr;
    s32 result = 0;
    s32 v38 = 0;
    s32 v39 = 0;
    s32 v40 = 0;
    s32* v41 = nullptr;
    s32 v42 = 0;
    s32 v43 = 0;
    s32* v44 = nullptr;
    s32 v45 = 0;
    s32 v46 = 0;
    s32* v47 = nullptr;
    s32 v48 = 0;
    s32 v49 = 0;
    s32* v50 = nullptr;
    s32 v51 = 0;
    s32 v52 = 0;
    s32* v53 = nullptr;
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
    s32 v66 = 0;
    s16 v67 = 0;
    s32 v68 = 0;
    s32 v69 = 0;
    s32 v70 = 0;
    s32 v71 = 0;

  v2 = P(&t->at<u8>(24));
  if ( (g_pad[1].trig & 0x20) != 0 )
  {
    v3 = t->at<u8>(63) + 1;
    v2[39] = v3;
    if ( v3 > 3 )
      v2[39] = 0;
  }
  else if ( (g_pad[1].trig & 0x100) != 0 )
  {
    mem<s32>(gc<u8>(0x804A2C94)) += 10000;
  }
  v4 = P(&g_frameCount);
  v5 = 0;
  v6 = P(&g_frameCount);
  v7 = 12;
  do
  {
    if ( mem<u8>(reinterpret_cast<u8*>(v6) + 5210) + mem<u8>(reinterpret_cast<u8*>(v6) + 5211) <= 0 )
      mem<u16>(reinterpret_cast<u8*>(v6) + 5208) = 0;
    v8 = mem<u8>(reinterpret_cast<u8*>(v6) + 5214);
    v9 = mem<u8>(reinterpret_cast<u8*>(v6) + 5215);
    v10 = P(v6 + 1);
    if ( v8 + v9 <= 0 )
      mem<u16>(reinterpret_cast<u8*>(v10) + 5208) = 0;
    v11 = mem<u8>(reinterpret_cast<u8*>(v10) + 5214);
    v12 = mem<u8>(reinterpret_cast<u8*>(v10) + 5215);
    v13 = P(v10 + 1);
    if ( v11 + v12 <= 0 )
      mem<u16>(reinterpret_cast<u8*>(v13) + 5208) = 0;
    v14 = mem<u8>(reinterpret_cast<u8*>(v13) + 5214);
    v15 = mem<u8>(reinterpret_cast<u8*>(v13) + 5215);
    v16 = P(v13 + 1);
    if ( v14 + v15 <= 0 )
      mem<u16>(reinterpret_cast<u8*>(v16) + 5208) = 0;
    v17 = mem<u8>(reinterpret_cast<u8*>(v16) + 5214);
    v18 = mem<u8>(reinterpret_cast<u8*>(v16) + 5215);
    v19 = P(v16 + 1);
    if ( v17 + v18 <= 0 )
      mem<u16>(reinterpret_cast<u8*>(v19) + 5208) = 0;
    v20 = mem<u8>(reinterpret_cast<u8*>(v19) + 5214);
    v21 = mem<u8>(reinterpret_cast<u8*>(v19) + 5215);
    v22 = P(v19 + 1);
    if ( v20 + v21 <= 0 )
      mem<u16>(reinterpret_cast<u8*>(v22) + 5208) = 0;
    v23 = mem<u8>(reinterpret_cast<u8*>(v22) + 5214);
    v24 = mem<u8>(reinterpret_cast<u8*>(v22) + 5215);
    v25 = P(v22 + 1);
    if ( v23 + v24 <= 0 )
      mem<u16>(reinterpret_cast<u8*>(v25) + 5208) = 0;
    v26 = mem<u8>(reinterpret_cast<u8*>(v25) + 5214);
    v27 = mem<u8>(reinterpret_cast<u8*>(v25) + 5215);
    v28 = P(v25 + 1);
    if ( v26 + v27 <= 0 )
      mem<u16>(reinterpret_cast<u8*>(v28) + 5208) = 0;
    v29 = mem<u8>(reinterpret_cast<u8*>(v28) + 5214);
    v30 = mem<u8>(reinterpret_cast<u8*>(v28) + 5215);
    v31 = P(v28 + 1);
    if ( v29 + v30 <= 0 )
      mem<u16>(reinterpret_cast<u8*>(v31) + 5208) = 0;
    v32 = mem<u8>(reinterpret_cast<u8*>(v31) + 5214);
    v33 = mem<u8>(reinterpret_cast<u8*>(v31) + 5215);
    v34 = P((s32)(v31 + 1));
    if ( v32 + v33 <= 0 )
      mem<u16>(v34 + 5208) = 0;
    v6 = P((s32*)(v34 + 4));
    v5 += 9;
    --v7;
  }
  while ( v7 );
  v35 = 0;
  v36 = P(&g_frameCount);
  result = 0;
  v38 = 10;
  do
  {
    if ( mem<u8>(reinterpret_cast<u8*>(v36) + 4810) + mem<u8>(reinterpret_cast<u8*>(v36) + 4811) <= 0 )
      mem<u16>(reinterpret_cast<u8*>(v36) + 4808) = 0;
    v39 = mem<u8>(reinterpret_cast<u8*>(v36) + 4814);
    v40 = mem<u8>(reinterpret_cast<u8*>(v36) + 4815);
    v41 = P(v36 + 1);
    if ( v39 + v40 <= 0 )
      mem<u16>(reinterpret_cast<u8*>(v41) + 4808) = 0;
    v42 = mem<u8>(reinterpret_cast<u8*>(v41) + 4814);
    v43 = mem<u8>(reinterpret_cast<u8*>(v41) + 4815);
    v44 = P(v41 + 1);
    if ( v42 + v43 <= 0 )
      mem<u16>(reinterpret_cast<u8*>(v44) + 4808) = 0;
    v45 = mem<u8>(reinterpret_cast<u8*>(v44) + 4814);
    v46 = mem<u8>(reinterpret_cast<u8*>(v44) + 4815);
    v47 = P(v44 + 1);
    if ( v45 + v46 <= 0 )
      mem<u16>(reinterpret_cast<u8*>(v47) + 4808) = 0;
    v48 = mem<u8>(reinterpret_cast<u8*>(v47) + 4814);
    v49 = mem<u8>(reinterpret_cast<u8*>(v47) + 4815);
    v50 = P(v47 + 1);
    if ( v48 + v49 <= 0 )
      mem<u16>(reinterpret_cast<u8*>(v50) + 4808) = 0;
    v51 = mem<u8>(reinterpret_cast<u8*>(v50) + 4814);
    v52 = mem<u8>(reinterpret_cast<u8*>(v50) + 4815);
    v53 = P(v50 + 1);
    if ( v51 + v52 <= 0 )
      mem<u16>(reinterpret_cast<u8*>(v53) + 4808) = 0;
    v54 = mem<u8>(reinterpret_cast<u8*>(v53) + 4814);
    v55 = mem<u8>(reinterpret_cast<u8*>(v53) + 4815);
    v56 = P(v53 + 1);
    if ( v54 + v55 <= 0 )
      mem<u16>(reinterpret_cast<u8*>(v56) + 4808) = 0;
    v57 = mem<u8>(reinterpret_cast<u8*>(v56) + 4814);
    v58 = mem<u8>(reinterpret_cast<u8*>(v56) + 4815);
    v59 = P(v56 + 1);
    if ( v57 + v58 <= 0 )
      mem<u16>(reinterpret_cast<u8*>(v59) + 4808) = 0;
    v60 = mem<u8>(reinterpret_cast<u8*>(v59) + 4814);
    v61 = mem<u8>(reinterpret_cast<u8*>(v59) + 4815);
    v62 = P(v59 + 1);
    if ( v60 + v61 <= 0 )
      mem<u16>(reinterpret_cast<u8*>(v62) + 4808) = 0;
    v63 = mem<u8>(reinterpret_cast<u8*>(v62) + 4814);
    v64 = mem<u8>(reinterpret_cast<u8*>(v62) + 4815);
    v65 = P((s32)(v62 + 1));
    if ( v63 + v64 <= 0 )
      mem<u16>(v65 + 4808) = 0;
    v36 = P((s32*)(v65 + 4));
    v35 += 9;
    --v38;
  }
  while ( v38 );
  v66 = (s8)v2[41];
  if ( v66 == 1 )
  {
    result = check_fade();
    if ( !result )
    {
      set_fade_in();
      v2[1] = 0;
      ++v2[41];
    }
  }
  else if ( v66 >= 1 )
  {
    if ( v66 < 3 )
    {
      g_dispMode = 3;
      at<u16>(v2, 16) += 5;
      if ( at<s16>(v2, 16) > 155 )
        at<u16>(v2, 16) = -155;
      v67 = at<u16>(v2, 16);
      if ( v67 >= 0 )
        at<u16>(v2, 18) = P(v67);
      else
        at<u16>(v2, 18) = P(-v67);
      v68 = 0;
      at<u16>(v2, 18) += 100;
      do
      {
        if ( mem<u8>(reinterpret_cast<u8*>(v4) + 4810) + mem<u8>(reinterpret_cast<u8*>(v4) + 4811) > 0 )
          dv_flag_on(P((u32*)&G<s32>(0x804A2BEC)), mem<u16>(reinterpret_cast<u8*>(v4) + 4808), 500);
        ++v68;
        ++v4;
      }
      while ( v68 < 100 );
      v69 = v2[39];
      if ( v69 && v69 != 2 )
        call_fn<void>(mem<u32>(gc<u8>(0x80317AC4) + 4 * ((s8)v2[45])), v2, (gc<u8>(0x80317AC4)), v36, v35);
      else
        call_fn<void>(mem<u32>(gc<u8>(0x80317AB8) + 4 * ((s8)v2[45])), v2, (gc<u8>(0x80317AB8)), v36, v35);
      disp_sprite(0, 0, 539, 0xFFFFFFFF, 18, -1, nullptr);
    }
  }
  else if ( v66 >= 0 )
  {
    set_fade_out();
    ++v2[41];
  }
  v70 = at<s16>(v2, 36);
  if ( v70 != -1 )
  {
    Se_On(0, v70, 0);
    at<u16>(v2, 36) = -1;
  }
  v71 = (s8)v2[1];
  if ( v71 == 101 )
  {
    result = check_fade();
    if ( !result )
    {
      set_fade_in();
      mem<u32>(t->at<u32>(12) + 16) = 1;
      return kill_task(P(t));
    }
  }
  else if ( v71 == 100 )
  {
    set_fade_out();
    ++v2[1];
  }
  return;
}

// 800D345C make_shop__FP7task_stss
s32 make_shop(task_st* t, s16 a2, s16 a3) {
    char v3 = 0;
    char v4 = 0;
    u8* result = nullptr;

  v3 = a3;
  v4 = a2;
  result = P((u8*)make_task(shop, P(t), 0x242A0000u));
  mem<u8>(result + 63) = P(v4);
  mem<u8>(result + 64) = P(v3);
  mem<u8>(result + 28) = 0;
  mem<u8>(result + 29) = 0;
  mem<u32>(result + 32) = 0;
  mem<u8>(result + 24) = 0;
  mem<u8>(result + 25) = 0;
  mem<u16>(result + 40) = 255;
  mem<u16>(result + 42) = 255;
  mem<u8>(result + 67) = 0;
  mem<u16>(result + 56) = 0;
  mem<u8>(result + 70) = 0;
  mem<u8>(result + 68) = 0;
  mem<u8>(result + 66) = 0;
  mem<u8>(result + 65) = 0;
  mem<u8>(result + 69) = 0;
  mem<u16>(result + 60) = -1;
  mem<u16>(result + 48) = 1;
  mem<u8>(result + 71) = 0;
  mem<u8>(result + 62) = 0;
  mem<u16>(result + 58) = 0;
  return P(result);
}
