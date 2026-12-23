// btl_lib0.o: draft translation, see work/tools/dec2cpp.py.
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

// 80112B3C b_max_counter_check__Fi
s32 b_max_counter_check(s32 a1) {
  if ( a1 > 9999999 )
    return 9999999;
  return a1;
}

// 80112B54 b_stream_start__Fi
s32 b_stream_start(s32 a1) {
    s32 v1 = 0;

  if ( mem<u32>(G<s32>(0x805ABDF8) + 1940940) != a1 )
    goto LABEL_5;
  v1 = mem<u32>(G<s32>(0x805ABDF8) + 1940944) - mem<u32>(G<s32>(0x805ABDF8) + 1940976);
  if ( (s32)(mem<u32>(G<s32>(0x805ABDF8) + 1940976) - mem<u32>(G<s32>(0x805ABDF8) + 1940944)) >= 0 )
    v1 = mem<u32>(G<s32>(0x805ABDF8) + 1940976) - mem<u32>(G<s32>(0x805ABDF8) + 1940944);
  if ( v1 >= 30 )
  {
LABEL_5:
    mem<u32>(G<s32>(0x805ABDF8) + 1940940) = P(a1);
    mem<u32>(G<s32>(0x805ABDF8) + 1940944) = P(mem<u32>(G<s32>(0x805ABDF8) + 1940976));
    return P(Stream_Start(a1));
  }
  return a1;
}

// 80112BC0 b_boss_die_check__Fi
s32 b_boss_die_check(s32 a1) {
    s32 v1 = 0;
    s32 v3 = 0;

  v1 = mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 17);
  if ( v1 == -1 )
    return 0;
  if ( a1 != v1 + 3 )
    return 0;
  v3 = mem<u32>(G<s32>(0x805ABDF8) + 43896 * a1 + 336);
  if ( !v3 )
    return 1;
  return mem<u16>(G<s32>(0x805ABDF8) + 589824 + 2 * a1 + 24724) && v3 == 1;
}

// 80112C48 btl_out_memory_info__Fi
s32 btl_out_memory_info(s32 a1) {
  return a1;
}

// 80112C4C btl_make_skill_file__Fiiii
s32 btl_make_skill_file(s32 a1, s32 a2, s32 a3, s32 a4) {
    alignas(8) u8 frame_[1056] = {};  // original stack layout
    u32 (&v20)[256] = *reinterpret_cast<u32 (*)[256]>(frame_ + 8);
    s16 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    u32* v7 = nullptr;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    u32* v16 = nullptr;
    s32 i = 0;
    u8* v18 = nullptr;

  v4 = a4;
  v5 = 0;
  if ( a1 == 3 )
  {
    v6 = 108 * a2;
    if ( !mem<u16>((gc<u8>(0x8033D73C)) + 2 * (54 * a2 + 8)) )
    {
      v7 = P((gc<u8>(0x8031D2F0) + 4 * (26 * a3)));
      if ( mem<u32>(v7 + (3)) )
      {
        v20[0] = mem<u32>(v7 + (3));
        v5 = 1;
      }
    }
    v8 = mem<u32>((gc<u8>(0x8033D73C)) + 4 * (27 * a2));
    if ( v8 )
      v20[v5++] = v8;
    v9 = mem<u32>((char*)(gc<u8>(0x8033D73C)) + v6 + 4);
    if ( v9 )
      v20[v5++] = v9;
  }
  else if ( a1 >= 3 )
  {
    if ( a1 < 5 )
    {
      v13 = 27 * a2;
      v14 = mem<s32>(gc<u8>(0x80326964) + 4 * (27 * a2));
      if ( v14 )
      {
        v20[0] = v14;
        v5 = 1;
      }
      v15 = mem<s32>(gc<u8>(0x80326964) + 4 * (v13 + 1));
      if ( v15 )
        v20[v5++] = v15;
    }
  }
  else if ( !a1 )
  {
    v10 = 108 * a2;
    v11 = mem<u32>((gc<u8>(0x80337100)) + 4 * (27 * a2));
    if ( v11 )
    {
      v20[0] = v11;
      v5 = 1;
    }
    v12 = mem<u32>((char*)(gc<u8>(0x80337100)) + v10 + 4);
    if ( v12 )
      v20[v5++] = v12;
  }
  v16 = P((const char **)v20);
  for ( i = 0; i < v5; ++i )
  {
    v18 = P(mem<u32>(v16));
    if ( mem<u32>(v16) )
    {
      strcpy(P(&(&G<u8>(0x80563178))[32 * (s16)i]), "data/battle/");
      strcat(P(&(&G<u8>(0x80563178))[32 * (s16)i]), P(v18));
      strcat(P(&(&G<u8>(0x80563178))[32 * (s16)i]), ".arc");
      make_arc_tbl(i, v4 + i, P(&(&G<u8>(0x80563178))[32 * (s16)i]));
    }
    else
    {
      make_arc_tbl(i, v4 + i, nullptr);
    }
    ++v16;
  }
  make_arc_tbl(v5, 99, nullptr);
  return v5;
}

// 80112E7C b_get_h_lv__Fii
s32 b_get_h_lv(s32 a1, s32 a2) {
    f64 v2 = 0;

  v2 = (f32)((f32)((f64)(s32)(a2)) / (f32)((f64)(s32)(mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * a1 + 836)))));
  if ( v2 <= 1.0f )
    return 0;
  if ( v2 <= 1.1f )
    return 1;
  if ( v2 <= 1.2f )
    return 2;
  if ( v2 <= 1.35f )
    return 3;
  if ( v2 <= 1.5f )
    return 4;
  if ( v2 <= 1.6f )
    return 5;
  if ( v2 <= 1.7f )
    return 6;
  if ( v2 > 1.8f )
    return 8;
  return 7;
}

// 80112F94 b_get_pl_fm_sin__Fiiiii
s32 b_get_pl_fm_sin(s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    alignas(8) u8 frame_[32] = {};  // original stack layout
    u32 (&v12)[6] = *reinterpret_cast<u32 (*)[6]>(frame_ + 8);
    s32 v5 = 0;
    s32* v6 = nullptr;
    s32 result = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;

  v5 = 0;
  v12[0] = a2;
  v6 = P(v12);
  result = 0;
  v12[1] = a3;
  v8 = 0;
  v12[2] = a4;
  v12[3] = a5;
  v9 = 2;
  do
  {
    v10 = mem<s32>(v6);
    if ( mem<s32>(v6) >= 0 )
      result += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v10 + 4));
    if ( v10 < 87 && v10 >= 84 )
      v5 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v10 + 6));
    v11 = mem<s32>(v6 + (1));
    if ( v11 >= 0 )
      result += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v11 + 4));
    if ( v11 < 87 && v11 >= 84 )
      v5 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v11 + 6));
    v6 += 2;
    ++v8;
    --v9;
  }
  while ( v9 );
  if ( v5 )
  {
    if ( v5 >= 100 )
      v5 = 100;
    result -= result * v5 / 100;
  }
  if ( result < 0 )
    return 0;
  return result;
}

// 8011309C b_get_pl_we_add__Fiiiii
s32 b_get_pl_we_add(s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    s32 result = 0;

  result = mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * a1 + 793));
  if ( a2 == 39 || a2 <= 9 && a2 >= 7 )
    result += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * a2 + 6));
  if ( a3 == 39 || a3 <= 9 && a3 >= 7 )
    result += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * a3 + 6));
  if ( a4 == 39 || a4 <= 9 && a4 >= 7 )
    result += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * a4 + 6));
  if ( a5 == 39 || a5 <= 9 && a5 >= 7 )
    result += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * a5 + 6));
  if ( result > 100 )
    return 100;
  return result;
}

// 80113194 b_get_pl_we__Fiiiii
s32 b_get_pl_we(s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    s32 result = 0;

  result = mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * a1 + 792));
  if ( a2 < 7 && a2 >= 5 )
    result += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * a2 + 6));
  if ( a3 < 7 && a3 >= 5 )
    result += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * a3 + 6));
  if ( a4 < 7 && a4 >= 5 )
    result += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * a4 + 6));
  if ( a5 < 7 && a5 >= 5 )
    result += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * a5 + 6));
  if ( result > 100 )
    return 100;
  return result;
}

// 80113250 b_camera_reset__Fv
s32 b_camera_reset() {
  return b_set_camera2(P((u8*)(G<s32>(0x805ABDF8) + 614628)));
}

// 8011327C set_string_num__Fii
s32 set_string_num(s32 a1, s32 a2) {
    alignas(8) u8 frame_[272] = {};  // original stack layout
    u16 (&v10)[130] = *reinterpret_cast<u16 (*)[130]>(frame_ + 8);
    char* str__FPce = nullptr;
    u16* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;

  str__FPce = P((char*)make_str("%d", a2));
  v4 = P(v10);
  v5 = 0;
  v6 = 4;
  do
  {
    v7 = *str__FPce;
    if ( *str__FPce )
    {
      if ( v7 < 97 || v7 > 122 )
      {
        if ( v7 < 65 || v7 > 90 )
        {
          if ( v7 < 48 || v7 > 57 )
          {
            if ( v7 == 45 )
              v7 = 36;
          }
          else
          {
            v7 -= 48;
          }
        }
        else
        {
          v7 -= 55;
        }
      }
      else
      {
        v7 -= 87;
      }
      mem<u16>(v4) = P(mem<u16>(mem<u32>(gc<u8>(0x805AB890)) + 2 * (v7)));
    }
    else
    {
      mem<u16>(v4) = 0;
    }
    v8 = str__FPce[1];
    if ( str__FPce[1] )
    {
      if ( v8 < 97 || v8 > 122 )
      {
        if ( v8 < 65 || v8 > 90 )
        {
          if ( v8 < 48 || v8 > 57 )
          {
            if ( v8 == 45 )
              v8 = 36;
          }
          else
          {
            v8 -= 48;
          }
        }
        else
        {
          v8 -= 55;
        }
      }
      else
      {
        v8 -= 87;
      }
      mem<u16>(v4 + (1)) = P(mem<u16>(mem<u32>(gc<u8>(0x805AB890)) + 2 * (v8)));
    }
    else
    {
      mem<u16>(v4 + (1)) = 0;
    }
    v4 += 2;
    v5 += 2;
    str__FPce += 2;
    --v6;
  }
  while ( v6 );
  v10[v5] = 0;
  { set_string(a1, P((u8*)v10)); return 0; }
}

// 801133E0 b_asc_to_sjis__FPsPc
s32 b_asc_to_sjis(s16* a1, char* a2) {
    s16* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;

  v2 = P(a1);
  v3 = 0;
  v4 = 4;
  do
  {
    v5 = *a2;
    if ( *a2 )
    {
      if ( v5 < 97 || v5 > 122 )
      {
        if ( v5 < 65 || v5 > 90 )
        {
          if ( v5 < 48 || v5 > 57 )
          {
            if ( v5 == 45 )
              v5 = 36;
          }
          else
          {
            v5 -= 48;
          }
        }
        else
        {
          v5 -= 55;
        }
      }
      else
      {
        v5 -= 87;
      }
      wr16(v2, mem<u16>(mem<u32>(gc<u8>(0x805AB890)) + 2 * (v5)));
    }
    else
    {
      mem<s16>(v2) = 0;
    }
    v6 = a2[1];
    if ( a2[1] )
    {
      if ( v6 < 97 || v6 > 122 )
      {
        if ( v6 < 65 || v6 > 90 )
        {
          if ( v6 < 48 || v6 > 57 )
          {
            if ( v6 == 45 )
              v6 = 36;
          }
          else
          {
            v6 -= 48;
          }
        }
        else
        {
          v6 -= 55;
        }
      }
      else
      {
        v6 -= 87;
      }
      wr16(v2 + 1, mem<u16>(mem<u32>(gc<u8>(0x805AB890)) + 2 * (v6)));
    }
    else
    {
      mem<s16>(v2 + (1)) = 0;
    }
    v2 += 2;
    v3 += 2;
    a2 += 2;
    --v4;
  }
  while ( v4 );
  mem<s16>(a1 + (v3)) = 0;
  return (s32)a1;
}

// 80113508 b_disp_task_kill_check__FP11BTL_FIGHTER
s32 b_disp_task_kill_check(u8* a1) {
    s32 v1 = 0;

  v1 = 0;
  if ( at<s16>(a1, 12) >= 3 )
  {
    if ( !mem<u16>(a1) || (mem<u16>(a1) & 0x10) != 0 )
      return 1;
  }
  else if ( !mem<u16>(a1) || at<u16>(a1, 6) == 13 )
  {
    return 1;
  }
  return v1;
}

// 80113558 btl_normal_disp__FP11BTL_FIGHTERPcPcPc
s32 btl_normal_disp(u8* a1, const char* a2, const char* a3, const char* a4) {
    u8* v4 = nullptr;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    u32 v10 = 0;
    u32 v11 = 0;
    u32 v12 = 0;
    s32 v13 = 0;
    u64 v14 = 0;
    u64 v15 = 0;
    u64 v16 = 0;

  v4 = P(a1);
  v7 = at<u32>(a1, 16);
  v8 = at<u32>(a1, 24);
  v9 = at<u32>(a1, 28);
  v10 = at<u32>(a1, 36);
  v11 = at<u32>(a1, 32);
  v12 = at<u32>(a1, 40);
  v13 = at<u32>(a1, 20);
  if ( a2 )
  {
    v14 = name2id(P(a2));
    disp_eob_extra( P(v4 + 156), P((u8*)(at<u32>(v4, 252) + 3864)), v14, v11, v7, v8, P(v4 + 48));
  }
  if ( v9 && a3 )
  {
    v15 = name2id(P(a3));
    disp_eob_extra( P(v4 + 156), P((u8*)(at<u32>(v4, 252) + 3864)), v15, v12, v13, 12, nullptr);
  }
  if ( a4 )
  {
    v16 = name2id(P(a4));
    { disp_eob_extra( P(v4 + 156), P((u8*)(at<u32>(v4, 252) + 3864)), v16, v10, 17, -1, nullptr); return 0; }
  }
  return (s32)a1;
}

// 80113654 b_obj_disp_check__FP11BTL_FIGHTER
s32 b_obj_disp_check(u8* a1) {
    s32 v1 = 0;
    s32 result = 0;

  v1 = at<s16>(a1, 4);
  result = 0;
  if ( v1 )
    return (mem<u32>(G<s32>(0x805ABDF8) + 614600) & 2) != 0;
  return result;
}

// 80113680 b_get_color__FUlUl
s32 b_get_color(u32 a1, u32 a2) {
    u8 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;

  v2 = a1;
  v3 = (s32)(hibyte(a1) * hibyte(a2)) / 255;
  v5 = byte1(a1) * byte1(a2) / 255;
  v4 = (u64)(2155905153LL * byte2(a1) * byte2(a2)) >> 32;
  return v2 | (((v4 >> 7) + ((u32)v4 >> 31)) << 8) | (v3 << 24) | (v5 << 16);
}

// 80113708 get_bone_matrix__FP6MATRIXP8chr_infoi
s32 get_bone_matrix(u8* a1, u8* a2, s32 a3) {
    u8* bone__FP8chr_info = nullptr;

  bone__FP8chr_info = P(get_bone(P(a2)));
  unit_matrix(P(a1));
  a3 *= 20;
  rot_z_matrix(mem<u16>(bone__FP8chr_info + a3 + 6), P(a1));
  rot_y_matrix(mem<u16>(bone__FP8chr_info + a3 + 4), P(a1));
  { rot_x_matrix(mem<u16>(bone__FP8chr_info + a3 + 2), P(a1)); return 0; }
}

// 8011378C b_lod_check__FP11BTL_FIGHTER
s32 b_lod_check(u8* a1) {
  return at<s16>(a1, 14);
}

// 80113794 b_out_line_check__Ffff
s32 b_out_line_check(f64 a1, f64 a2, f64 a3) {
    alignas(8) u8 frame_[80] = {};  // original stack layout
    f32& v15 = *reinterpret_cast<f32*>(frame_ + 8);
    f32& v16 = *reinterpret_cast<f32*>(frame_ + 12);
    f32& v17 = *reinterpret_cast<f32*>(frame_ + 16);
    s32 v9 = 0;
    s32 result = 0;
    f64 v11 = 0;

  v9 = mem<u32>(G<s32>(0x805ABDF8) + 614548);
  if ( mem<u16>(v9 + 8) )
  {
    result = mem<s16>(v9 + 10);
  }
  else
  {
    b_get_camera(P((u8*)&v15));
    v11 = get_sqrt((f32)ppc_fmadds((f32)(v17 - (f32)a3), (f32)(v17 - (f32)a3), (f32)ppc_fmadds((f32)(v15 - (f32)a1), (f32)(v15 - (f32)a1), (f32)((f32)(v16 - (f32)a2) * (f32)(v16 - (f32)a2)))));
    result = v11 <= 8000.0f;
  }
  return result;
}

// 8011389C b_set_arc_tbl__Fi
s32 b_set_arc_tbl(s32 a1) {
    char v1 = 0;
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    u32* v6 = nullptr;
    u8* v7 = nullptr;
    s16 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32* v11 = nullptr;
    s32 i = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    u8* v15 = nullptr;
    s16 v16 = 0;
    s32 v17 = 0;
    s16 v18 = 0;
    u8* v19 = nullptr;
    s32 v20 = 0;
    s32 v21 = 0;
    s32 v22 = 0;
    s32 v23 = 0;
    s16 v24 = 0;
    u8* v25 = nullptr;

  v1 = a1;
  v2 = 0;
  if ( (a1 & 1) != 0 )
  {
    v3 = mem<u32>(G<s32>(0x805ABDF8) + 614672);
    v4 = mem<s16>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 2);
    if ( v3 )
      mem<u32>(G<s32>(0x805ABDF8) + 614676) = P(v3);
    else
      mem<u32>(G<s32>(0x805ABDF8) + 614672) = P(mem<u32>(G<s32>(0x805ABDF8) + 614676));
    v6 = P((gc<u8>(0x80348228) + 4 * (21 * v4)));
    v5 = mem<u32>(G<s32>(0x805ABDF8) + 614676);
    v2 = 1;
    v7 = P(mem<u32>(v6 + (1)));
    v8 = v5;
    mem<u32>(G<s32>(0x805ABDF8) + 614676) = P(v5 + 1);
    if ( v7 )
    {
      strcpy(P(&G<u8>(0x80563178)), "data/battle/");
      strcat(P(&G<u8>(0x80563178)), P(v7));
      strcat(P(&G<u8>(0x80563178)), ".arc");
      make_arc_tbl(0, v8, P(&G<u8>(0x80563178)));
    }
    else
    {
      make_arc_tbl(0, v5, nullptr);
    }
  }
  if ( (v1 & 2) != 0 )
  {
    v9 = mem<u8>(gc<u8>(0x804A3294));
    if ( mem<u8>(gc<u8>(0x804A3294)) > 3 )
      v9 = 3;
    v10 = mem<u32>(G<s32>(0x805ABDF8) + 614664);
    if ( v10 )
      mem<u32>(G<s32>(0x805ABDF8) + 614676) = P(v10);
    else
      mem<u32>(G<s32>(0x805ABDF8) + 614664) = P(mem<u32>(G<s32>(0x805ABDF8) + 614676));
    v11 = P(&g_frameCount);
    for ( i = 0; i < v9; ++i )
    {
      v13 = (s16)v2;
      v14 = v2 + 1;
      v15 = P(mem<u32>(gc<u8>(0x8033553C) + 4 * (mem<s8>(reinterpret_cast<u8*>(v11) + 4661))));
      v16 = (mem<u32>(G<s32>(0x805ABDF8) + 614676))++;
      if ( v15 )
      {
        strcpy(P(&(&G<u8>(0x80563178))[32 * v13]), "data/battle/");
        strcat(P(&(&G<u8>(0x80563178))[32 * v13]), P(v15));
        strcat(P(&(&G<u8>(0x80563178))[32 * v13]), ".arc");
        make_arc_tbl(v13, v16, P(&(&G<u8>(0x80563178))[32 * v13]));
      }
      else
      {
        make_arc_tbl(v13, v16, nullptr);
      }
      v17 = (s16)v14;
      v2 = v14 + 1;
      v18 = mem<u32>(G<s32>(0x805ABDF8) + 614676);
      v19 = P(mem<u32>(gc<u8>(0x803355B4) + 4 * (mem<u32>((u32)((gc<u8>(0x80345508))) + 4 * (11 * shiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * mem<s8>(reinterpret_cast<u8*>(v11) + 4661) + 832))) + 1)))));
      ++mem<u32>(G<s32>(0x805ABDF8) + 614676);
      if ( v19 )
      {
        strcpy(P(&(&G<u8>(0x80563178))[32 * v17]), "data/battle/");
        strcat(P(&(&G<u8>(0x80563178))[32 * v17]), P(v19));
        strcat(P(&(&G<u8>(0x80563178))[32 * v17]), ".arc");
        make_arc_tbl(v17, v18, P(&(&G<u8>(0x80563178))[32 * v17]));
      }
      else
      {
        make_arc_tbl(v17, v18, nullptr);
      }
      v11 = P((s32*)((char*)v11 + 1));
    }
  }
  if ( (v1 & 4) != 0 )
  {
    v20 = mem<u32>(G<s32>(0x805ABDF8) + 614668);
    if ( v20 )
      mem<u32>(G<s32>(0x805ABDF8) + 614676) = P(v20);
    else
      mem<u32>(G<s32>(0x805ABDF8) + 614668) = P(mem<u32>(G<s32>(0x805ABDF8) + 614676));
    v21 = 0;
    v22 = 0;
    while ( v21 < mem<s16>(G<s32>(0x805ABDF8) + 1921660) )
    {
      v23 = (s16)v2;
      v24 = mem<u32>(G<s32>(0x805ABDF8) + 614676);
      v2 = set_loword(v2, v2 + 1);
      v25 = P(mem<u32>(gc<u8>(0x803353A4) + 4 * (mem<s16>(G<s32>(0x805ABDF8) + v22 + 1921662))));
      ++mem<u32>(G<s32>(0x805ABDF8) + 614676);
      if ( v25 )
      {
        strcpy(P(&(&G<u8>(0x80563178))[32 * v23]), "data/battle/");
        strcat(P(&(&G<u8>(0x80563178))[32 * v23]), P(v25));
        strcat(P(&(&G<u8>(0x80563178))[32 * v23]), ".arc");
        make_arc_tbl(v23, v24, P(&(&G<u8>(0x80563178))[32 * v23]));
      }
      else
      {
        make_arc_tbl(v23, v24, nullptr);
      }
      v22 += 2;
      ++v21;
    }
  }
  { make_arc_tbl(v2, 99, nullptr); return 0; }
}

// 80113C58 b_make_arc_tbl2__FssPc
s32 b_make_arc_tbl2(s16 a1, s16 a2, const char* a3) {
    char* v6 = nullptr;

  if ( !a3 )
    { make_arc_tbl(a1, a2, nullptr); return 0; }
  if ( g_language )
  {
    if ( g_language == 1 )
      strcpy(P(&(&G<u8>(0x80563178))[32 * a1]), "data/battle/fr/");
    else
      strcpy(P(&(&G<u8>(0x80563178))[32 * a1]), "data/battle/ge/");
  }
  else
  {
    strcpy(P(&(&G<u8>(0x80563178))[32 * a1]), "data/battle/en/");
  }
  strcat(P(&(&G<u8>(0x80563178))[32 * a1]), P(a3));
  v6 = P(&(&G<u8>(0x80563178))[32 * a1]);
  strcat(P(v6), ".arc");
  { make_arc_tbl(a1, a2, P(v6)); return 0; }
}

// 80113D60 b_make_arc_tbl__FssPc
s32 b_make_arc_tbl(s16 a1, s16 a2, const char* a3) {
  if ( !a3 )
    { make_arc_tbl(a1, a2, nullptr); return 0; }
  strcpy(P(&(&G<u8>(0x80563178))[32 * a1]), "data/battle/");
  strcat(P(&(&G<u8>(0x80563178))[32 * a1]), P(a3));
  strcat(P(&(&G<u8>(0x80563178))[32 * a1]), ".arc");
  { make_arc_tbl(a1, a2, P(&(&G<u8>(0x80563178))[32 * a1])); return 0; }
}

// 80113E00 pl_status_set__Fi
s32 pl_status_set(s32 a1) {
    s32* v2 = nullptr;
    s32* v3 = nullptr;
    s16* v4 = nullptr;
    s32* v5 = nullptr;
    s32* v6 = nullptr;
    s32* v7 = nullptr;
    s32* v8 = nullptr;
    s32* v9 = nullptr;
    s32* v10 = nullptr;
    u32* v11 = nullptr;
    u32* v12 = nullptr;
    u16* v13 = nullptr;
    u16* v14 = nullptr;
    u16* v15 = nullptr;
    s32 v16 = 0;
    s16* v17 = nullptr;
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
    s32 result = 0;
    s16* v30 = nullptr;
    s16* v31 = nullptr;
    s16* v32 = nullptr;
    u32* v33 = nullptr;

  v2 = P((gc<u8>(0x804A2CA8) + 4 * (53 * a1)));
  v3 = P((s32*)((char*)(gc<u8>(0x804A2CB8)) + 212 * a1));
  v4 = P((s16*)((char*)(gc<u8>(0x804A2D6E)) + 212 * a1));
  v33 = P((gc<u8>(0x803282D8) + 4 * (495 * a1)));
  v5 = P((s32*)((char*)(gc<u8>(0x804A2CBC)) + 212 * a1));
  v6 = P((s32*)((char*)(gc<u8>(0x804A2CB4)) + 212 * a1));
  v32 = P((s16*)((char*)(gc<u8>(0x804A2D68)) + 212 * a1));
  v7 = P((s32*)((char*)(gc<u8>(0x804A2CC8)) + 212 * a1));
  v8 = P((s32*)((char*)(gc<u8>(0x804A2CCC)) + 212 * a1));
  v31 = P((s16*)((char*)(gc<u8>(0x804A2D6A)) + 212 * a1));
  v9 = P((s32*)((char*)(gc<u8>(0x804A2CD0)) + 212 * a1));
  v10 = P((s32*)((char*)(gc<u8>(0x804A2CD4)) + 212 * a1));
  v30 = P((s16*)((char*)(gc<u8>(0x804A2D6C)) + 212 * a1));
  v11 = P((u32*)((char*)(gc<u8>(0x804A2CC4)) + 212 * a1));
  v12 = P((u32*)((char*)(gc<u8>(0x804A2D70)) + 212 * a1));
  v13 = P((u16*)((char*)(gc<u8>(0x804A2D76)) + 212 * a1));
  v14 = P((u16*)((char*)(gc<u8>(0x804A2D7A)) + 212 * a1));
  v15 = P((u16*)((char*)(gc<u8>(0x804A2D78)) + 212 * a1));
  while ( 1 )
  {
    result = b_check_lv_up(a1);
    if ( result != 1 )
      break;
    v16 = mem<s32>(v2) + 1;
    v17 = P((s16*)(v33 + (5 * mem<s32>(v2))));
    if ( !a1 && mem<s32>(v2) == 29 )
      check_target_data(30);
    mem<s32>(v3) += mem<s16>(v17 + (2));
    v18 = mem<s16>(v32);
    v19 = mem<s32>(v3);
    v20 = mem<s16>(v31);
    v21 = mem<s16>(v30);
    v22 = mem<s16>(v4);
    if ( v18 >= 1 && v18 <= 4 )
      v19 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v18 + 6));
    if ( v20 >= 1 && v20 <= 4 )
      v19 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v20 + 6));
    if ( v21 >= 1 && v21 <= 4 )
      v19 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v21 + 6));
    if ( v22 >= 1 && v22 <= 4 )
      v19 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v22 + 6));
    if ( v19 > 9999 )
      v19 = 9999;
    mem<s32>(v5) = P(v19);
    v23 = mem<s16>(v17 + (4));
    v24 = mem<s16>(v17 + (5));
    mem<s32>(v6) = P(mem<s32>(v5));
    v25 = mem<s16>(v17 + (6));
    v26 = mem<s16>(v17 + (7));
    v27 = mem<s16>(v17 + (8));
    mem<s32>(v7) += v23;
    v28 = mem<s16>(v17 + (9));
    mem<s32>(v8) += v24;
    mem<s32>(v9) += v25;
    mem<s32>(v10) += v26;
    mem<u32>(v11) += v27;
    mem<u32>(v12) += v28;
    mem<u16>(v13) &= 0xFFF6u;
    mem<s32>(v2) = P(v16);
    if ( a1 == 4 )
      b_pl04_act_trg_lv_check(v16);
    mem<u16>(v15) = P(mem<u16>(v14));
    if ( mem<s32>(v7) > 999 )
      mem<s32>(v7) = 999;
    if ( mem<s32>(v8) > 999 )
      mem<s32>(v8) = 999;
    if ( mem<s32>(v9) > 999 )
      mem<s32>(v9) = 999;
    if ( mem<s32>(v10) > 200 )
      mem<s32>(v10) = 200;
  }
  return result;
}

// 8011408C pl_lvup__Fii
s32 pl_lvup(s32 a1, s32 a2) {
    s16* v4 = nullptr;
    s32 v5 = 0;
    s32* v6 = nullptr;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32* v14 = nullptr;
    s32 v15 = 0;
    s32* v16 = nullptr;
    s32* v17 = nullptr;
    s32 v18 = 0;
    s32* v19 = nullptr;
    s32 v20 = 0;
    s32 v21 = 0;
    s32* v22 = nullptr;
    bool v23 = 0;
    s32 result = 0;

  v4 = P((s16*)(gc<u8>(0x803282D8) + 4 * (495 * a1 - 5 + 5 * a2)));
  if ( !a1 && a2 == 30 )
    check_target_data(30);
  v5 = 53 * a1;
  v6 = P(&(&g_frameCount)[53 * a1]);
  mem<s32>(v6 + (790)) += mem<s16>(v4 + (2));
  v7 = mem<s16>(reinterpret_cast<u8*>(v6) + 3336);
  v8 = mem<s16>(reinterpret_cast<u8*>(v6) + 3338);
  v9 = mem<s16>(reinterpret_cast<u8*>(v6) + 3340);
  v10 = mem<s16>(reinterpret_cast<u8*>(v6) + 3342);
  v11 = mem<s32>(v6 + (790));
  if ( v7 >= 1 && v7 <= 4 )
    v11 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v7 + 6));
  if ( v8 >= 1 && v8 <= 4 )
    v11 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v8 + 6));
  if ( v9 >= 1 && v9 <= 4 )
    v11 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v9 + 6));
  if ( v10 >= 1 && v10 <= 4 )
    v11 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v10 + 6));
  if ( v11 > 9999 )
    v11 = 9999;
  v12 = mem<s16>(v4 + (4));
  v13 = mem<s16>(v4 + (5));
  v14 = P(&(&g_frameCount)[v5]);
  mem<s32>(v14 + (791)) = P(v11);
  v15 = mem<s16>(v4 + (6));
  v16 = P((s32*)((char*)(gc<u8>(0x804A2CC8)) + v5 * 4));
  v17 = P((s32*)((char*)(gc<u8>(0x804A2CCC)) + v5 * 4));
  v18 = mem<s16>(v4 + (7));
  mem<s32>(v14 + (789)) = P(mem<s32>(gc<u8>(0x804A2060) + 4 * (v5 + 791)));
  v20 = mem<s16>(v4 + (8));
  v21 = mem<s16>(v4 + (9));
  v22 = P((s32*)((char*)(gc<u8>(0x804A2CD4)) + v5 * 4));
  mem<s32>(v14 + (794)) = P(mem<s32>(gc<u8>(0x804A2060) + 4 * (v5 + 794)) + v12);
  mem<s32>(v14 + (795)) = P(mem<s32>(gc<u8>(0x804A2060) + 4 * (v5 + 795)) + v13);
  mem<s32>(v14 + (796)) = P(mem<s32>(gc<u8>(0x804A2060) + 4 * (v5 + 796)) + v15);
  mem<s32>(v14 + (797)) = P(mem<s32>(gc<u8>(0x804A2060) + 4 * (v5 + 797)) + v18);
  mem<s32>(v14 + (793)) = P(mem<s32>(gc<u8>(0x804A2060) + 4 * (v5 + 793)) + v20);
  mem<s32>(v14 + (836)) = P(mem<s32>(gc<u8>(0x804A2060) + 4 * (v5 + 836)) + v21);
  mem<u16>(reinterpret_cast<u8*>(v14) + 3350) = P(mem<s32>(gc<u8>(0x804A2060) + 4 * (v5 + 837)) & 0xFFF6);
  mem<s32>(v14 + (786)) = P(a2);
  v23 = a1 != 4;
  v19 = P((s32*)((char*)(gc<u8>(0x804A2CD0)) + v5 * 4));
  if ( !v23 )
    b_pl04_act_trg_lv_check(a2);
  result = (s32)&(&g_frameCount)[v5];
  mem<s32>(gc<u8>(0x804A2060) + 4 * (v5 + 838)) = P(set_hiword(mem<s32>(gc<u8>(0x804A2060) + 4 * (v5 + 838)), mem<s32>(gc<u8>(0x804A2060) + 4 * (v5 + 838))));
  if ( mem<s32>(v16) > 999 )
    mem<s32>(v16) = 999;
  if ( mem<s32>(v17) > 999 )
    mem<s32>(v17) = 999;
  if ( mem<s32>(v19) > 999 )
    mem<s32>(v19) = 999;
  if ( mem<s32>(v22) > 200 )
    mem<s32>(v22) = 200;
  return result;
}

// 801142C0 get_pl_max_le__Fiiiii
s32 get_pl_max_le(s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    s32 result = 0;

  result = mem<s32>(gc<u8>(0x804A2060) + 4 * (53 * a1 + 790));
  if ( a2 >= 1 && a2 <= 4 )
    result += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * a2 + 6));
  if ( a3 >= 1 && a3 <= 4 )
    result += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * a3 + 6));
  if ( a4 >= 1 && a4 <= 4 )
    result += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * a4 + 6));
  if ( a5 >= 1 && a5 <= 4 )
    result += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * a5 + 6));
  if ( result > 9999 )
    return 9999;
  return result;
}

// 8011436C b_battle_req__Fv
s32 b_battle_req() {
    s32 result = 0;

  if ( mem<u32>(G<s32>(0x805ABDF8) + 614652) )
  {
    mem<u32>(G<s32>(0x805ABDF8) + 614652) = 0;
    mem<f32>(G<s32>(0x805ABDF8) + 80) = mem<f32>(G<s32>(0x805ABDF8) + 68);
    mem<f32>(G<s32>(0x805ABDF8) + 43976) = mem<f32>(G<s32>(0x805ABDF8) + 43964);
    mem<f32>(G<s32>(0x805ABDF8) + 87872) = mem<f32>(G<s32>(0x805ABDF8) + 87860);
  }
  if ( mem<u32>(G<s32>(0x805ABDF8) + 614656) )
  {
    mem<u32>(G<s32>(0x805ABDF8) + 614656) = 0;
    mem<u16>(G<s32>(0x805ABDF8) + 4) = 1;
    mem<u16>(G<s32>(0x805ABDF8) + 43900) = 1;
    mem<u16>(G<s32>(0x805ABDF8) + 87796) = 1;
  }
  result = G<s32>(0x805ABDF8);
  if ( mem<u32>(G<s32>(0x805ABDF8) + 614660) )
  {
    mem<u32>(G<s32>(0x805ABDF8) + 614660) = 0;
    mem<u16>(G<s32>(0x805ABDF8) + 131692) = 1;
    mem<u16>(G<s32>(0x805ABDF8) + 175588) = 1;
    mem<u16>(G<s32>(0x805ABDF8) + 219484) = 1;
    result = G<s32>(0x805ABDF8) + 0x40000;
    mem<u16>(G<s32>(0x805ABDF8) + 263380) = 1;
  }
  return result;
}

// 80114448 get_battle_back__FUx
s32 get_battle_back(u64 a1) {
    u32* v1 = nullptr;
    s32 v2 = 0;
    u32 v3 = 0;
    u32 v4 = 0;
    u64 v6 = 0;

  v1 = P((gc<u8>(0x80348228)));
  v2 = 0;
  v3 = (u32)((u64)(a1) >> 32);
  v4 = a1;
  while ( 1 )
  {
    if ( !mem<u32>(v1) )
      return 0;
    v6 = name2id(P(mem<u32>(v1)));
    if ( v6 == ((u64)(v3) << 32 | (u32)(v4)) )
      break;
    v1 += 21;
    ++v2;
  }
  return v2;
}

// 801144D4 b_state_check__FUl
s32 b_state_check(u32 a1) {
  if ( (a1 & 4) != 0 )
  {
    a1 &= 0xFFFFFFED;
  }
  else if ( (a1 & 2) != 0 )
  {
    a1 &= ~0x10u;
  }
  if ( (a1 & 0x80) != 0 )
  {
    a1 &= 0xFFFFFCFF;
  }
  else if ( (a1 & 0x100) != 0 )
  {
    a1 &= ~0x200u;
  }
  return a1;
}

// 80114514 b_get_base_time__FP11BTL_FIGHTER
s32 b_get_base_time(u8* a1) {
    s32 result = 0;

  result = 101 - b_get_speed(P(a1)) / 2;
  if ( (at<u32>(a1, 552) & 2) != 0 )
    result *= 2;
  if ( at<u16>(a1, 2) == 117 )
    result *= 2;
  return result;
}

// 80114578 b_speed_set__FiP11BTL_FIGHTER
s32 b_speed_set(s32 a1, u8* a2) {
    s32 result = 0;

  at<u32>(a2, 284) = P(at<u32>(a2, 280) + at<u32>(a2, 312) * a1);
  at<u32>(a2, 288) = P(at<u32>(a2, 284) + 20 * at<u32>(a2, 312));
  at<u32>(a2, 292) = P(at<u32>(a2, 288) + 20 * at<u32>(a2, 312));
  at<u32>(a2, 296) = P(at<u32>(a2, 292) + 20 * at<u32>(a2, 312));
  at<u32>(a2, 300) = P(at<u32>(a2, 296) + 20 * at<u32>(a2, 312));
  at<u32>(a2, 304) = P(at<u32>(a2, 300) + 20 * at<u32>(a2, 312));
  result = at<u32>(a2, 304);
  at<u32>(a2, 308) = P(result + 20 * at<u32>(a2, 312));
  return result;
}

// 80114608 get_se_buf__FP11BTL_FIGHTER
s32 get_se_buf(u8* a1) {
    u8* v1 = nullptr;
    s32 v2 = 0;
    s32 v3 = 0;

  v1 = P(a1);
  v2 = 0;
  v3 = 32;
  do
  {
    if ( !at<u32>(v1, 42212) )
      return (s32)&a1[12 * v2 + 42212];
    v1 += 12;
    ++v2;
    --v3;
  }
  while ( v3 );
  return 0;
}

// 80114654 get_effect_buf__FP11BTL_FIGHTER
s32 get_effect_buf(u8* a1) {
    u8* v1 = nullptr;
    s32 v2 = 0;
    s32 v3 = 0;

  v1 = P(a1);
  v2 = 0;
  v3 = 266;
  do
  {
    if ( !at<u32>(v1, 38900) )
      return (s32)&a1[12 * v2 + 38900];
    v1 += 12;
    ++v2;
    --v3;
  }
  while ( v3 );
  return 0;
}

// 801146A0 get_judgment_buf__FP11BTL_FIGHTER
s32 get_judgment_buf(u8* a1) {
    u8* v1 = nullptr;
    s32 v2 = 0;
    s32 v3 = 0;

  v1 = P(a1);
  v2 = 0;
  v3 = 266;
  do
  {
    if ( !at<u32>(a1, 592) )
      return (s32)&v1[80 * v2 + 592];
    a1 += 80;
    ++v2;
    --v3;
  }
  while ( v3 );
  return 0;
}

// 801146E0 b_add_judgment_list2__FiiiiP8SEQ_CTRLi
s32 b_add_judgment_list2(s32 a1, s32 a2, s32 a3, s32 a4, u8* a5, s32 a6) {
    s32 v11 = 0;
    s32 result = 0;
    s32 v13 = 0;
    char* v14 = nullptr;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    u32* v18 = nullptr;
    u32* v19 = nullptr;
    s32 v20 = 0;
    s16 v21 = 0;
    s16 v22 = 0;
    s16 v23 = 0;
    s16 v24 = 0;
    s32 v25 = 0;
    u16* v26 = nullptr;
    u32 v27 = 0;
    char* v28 = nullptr;
    s32 v29 = 0;
    s32 v30 = 0;
    s32 v31 = 0;
    s32 v32 = 0;
    s32 v33 = 0;
    u16* v34 = nullptr;
    u32 v35 = 0;
    char* v36 = nullptr;
    s32 v37 = 0;
    s32 v38 = 0;
    s32 v39 = 0;
    s32 v40 = 0;
    u32* v41 = nullptr;
    s32 v42 = 0;
    char* v43 = nullptr;
    u32* v44 = nullptr;
    u32* v45 = nullptr;
    s16* v46 = nullptr;
    s32 v47 = 0;
    s16 v48 = 0;
    s16 v49 = 0;
    s32 v50 = 0;
    s32 v51 = 0;
    s32 v52 = 0;
    s32 v53 = 0;
    s32 v54 = 0;
    u16* v55 = nullptr;
    u32 v56 = 0;
    s32 v57 = 0;
    u32* v58 = nullptr;
    s32 v59 = 0;
    s32 v60 = 0;
    s16 v61 = 0;
    s16 v62 = 0;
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
    s16 v82 = 0;
    s16 v83 = 0;
    s32 v84 = 0;
    s32 v85 = 0;
    s32 v86 = 0;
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
    u32* v102 = nullptr;
    u32* v103 = nullptr;
    u16* v104 = nullptr;
    u16* v105 = nullptr;
    u32* v106 = nullptr;
    u16* v107 = nullptr;
    u16* v108 = nullptr;
    u16* v109 = nullptr;
    u16* v110 = nullptr;
    u32* v111 = nullptr;
    u32* v112 = nullptr;
    u32* v113 = nullptr;
    s16 v114 = 0;
    s16 v115 = 0;
    s32 v116 = 0;
    s32 v117 = 0;
    s32 v118 = 0;
    s32 v119 = 0;
    s32 v120 = 0;
    s32 v121 = 0;
    s32 v122 = 0;
    s32 v123 = 0;

  v11 = G<s32>(0x805ABDF8) + 43896 * a1;
  if ( a4 )
  {
    if ( a4 == 3 )
    {
      b_add_judgment_list(a1, a2, a3, 3, P(a5), a6);
      result = v11 + 0x10000;
      if ( mem<u16>(v11 + 42800) )
      {
        v39 = 108 * a3;
        result = (s32)(gc<u8>(0x8033D73C));
        v40 = mem<s16>((gc<u8>(0x8033D73C)) + 2 * (54 * a3 + 8));
        if ( v40 != 1 )
        {
          v42 = 30 * a6;
          v44 = P((u32*)((char*)(gc<u8>(0x8033D766)) + v39));
          v43 = P((char*)(gc<u8>(0x8033D73C)) + v39);
          v41 = P((u32*)((char*)(gc<u8>(0x8033D73C)) + v39));
          v113 = P((u32*)((char*)(gc<u8>(0x8033D740)) + v39));
          v112 = P((u32*)((char*)(gc<u8>(0x8033D744)) + v39));
          v111 = P((u32*)((char*)(gc<u8>(0x8033D748)) + v39));
          v110 = P((u16*)((char*)(gc<u8>(0x8033D74E)) + v39));
          v45 = P((u32*)((char*)(gc<u8>(0x8033D786)) + v39));
          v109 = P((u16*)((char*)(gc<u8>(0x8033D750)) + v39));
          v70 = mem<u32>((char*)(gc<u8>(0x8033D73C)) + v39 + 62);
          v108 = P((u16*)((char*)(gc<u8>(0x8033D752)) + v39));
          v72 = mem<u32>((char*)(gc<u8>(0x8033D73C)) + v39 + 70);
          v107 = P((u16*)((char*)(gc<u8>(0x8033D754)) + v39));
          v73 = mem<u32>((char*)(gc<u8>(0x8033D73C)) + v39 + 74);
          v106 = P((u32*)((char*)(gc<u8>(0x8033D756)) + v39));
          v74 = mem<u32>((char*)(gc<u8>(0x8033D73C)) + v39 + 78);
          v105 = P((u16*)((char*)(gc<u8>(0x8033D75A)) + v39));
          v75 = mem<u32>((char*)(gc<u8>(0x8033D73C)) + v39 + 82);
          v104 = P((u16*)((char*)(gc<u8>(0x8033D75C)) + v39));
          v60 = mem<u32>((char*)(gc<u8>(0x8033D73C)) + v39 + 26);
          v103 = P((u32*)((char*)(gc<u8>(0x8033D75E)) + v39));
          v76 = mem<u32>((char*)(gc<u8>(0x8033D73C)) + v39 + 86);
          v102 = P((u32*)((char*)(gc<u8>(0x8033D762)) + v39));
          v119 = mem<u32>((gc<u8>(0x8033D73C)) + 4 * (27 * a3));
          v77 = mem<u32>((char*)(gc<u8>(0x8033D73C)) + v39 + 90);
          v118 = mem<u32>((char*)(gc<u8>(0x8033D73C)) + v39 + 4);
          v117 = mem<u32>((char*)(gc<u8>(0x8033D73C)) + v39 + 8);
          v78 = mem<u32>((char*)(gc<u8>(0x8033D73C)) + v39 + 94);
          v64 = mem<u32>((char*)(gc<u8>(0x8033D73C)) + v39 + 38);
          v65 = mem<u32>((char*)(gc<u8>(0x8033D73C)) + v39 + 42);
          v79 = mem<u32>((char*)(gc<u8>(0x8033D73C)) + v39 + 98);
          v61 = mem<u16>((char*)(gc<u8>(0x8033D73C)) + v39 + 30);
          v47 = 0;
          v62 = mem<u16>((char*)(gc<u8>(0x8033D73C)) + v39 + 32);
          v48 = mem<u16>((char*)(gc<u8>(0x8033D73C)) + v39 + 22);
          v63 = mem<u32>((char*)(gc<u8>(0x8033D73C)) + v39 + 34);
          v49 = mem<u16>((char*)(gc<u8>(0x8033D73C)) + v39 + 24);
          v116 = mem<u32>((char*)(gc<u8>(0x8033D73C)) + v39 + 12);
          v115 = mem<u16>((char*)(gc<u8>(0x8033D73C)) + v39 + 18);
          v114 = mem<u16>((char*)(gc<u8>(0x8033D73C)) + v39 + 20);
          v66 = mem<u32>((char*)(gc<u8>(0x8033D73C)) + v39 + 46);
          v67 = mem<u32>((char*)(gc<u8>(0x8033D73C)) + v39 + 50);
          v68 = mem<u32>((char*)(gc<u8>(0x8033D73C)) + v39 + 54);
          v69 = mem<u32>((char*)(gc<u8>(0x8033D73C)) + v39 + 58);
          v71 = mem<u32>((char*)(gc<u8>(0x8033D73C)) + v39 + 66);
          v80 = mem<u32>((char*)(gc<u8>(0x8033D73C)) + v39 + 102);
          v46 = P((s16*)((char*)(gc<u8>(0x8033D74C)) + v39));
          v50 = mem<s16>(gc<u8>(0x8033B8DA) + 2 * (18 * a3));
          if ( v50 > 0 )
          {
            do
            {
              if ( mem<s16>(v45) != -1 || v47 )
                v51 = set_loword(v51, mem<u16>(reinterpret_cast<u8*>(v43) + 74));
              else
                v51 = mem<u32>(v11 + 4 * mem<s16>(v46) + 43136);
              ++v47;
              mem<u16>(reinterpret_cast<u8*>(v43) + 74) = P(v51 + 10);
              v43 += 2;
              --v50;
            }
            while ( v50 );
          }
          b_add_judgment_list(a1, a2, a3, 3, P(a5), v42 / 100);
          if ( mem<u16>(v11 + 42800) == 2 )
          {
            v52 = 0;
            v53 = mem<s16>((gc<u8>(0x8033B8B8)) + 2 * (18 * a3 + 17));
            if ( v53 > 0 )
            {
              v54 = v53 - 8;
              if ( v53 > 8 )
              {
                v55 = P(v41);
                v56 = (u32)(v54 + 7) >> 3;
                if ( v54 > 0 )
                {
                  do
                  {
                    v52 += 8;
                    mem<u16>(v55 + (37)) += 10;
                    mem<u16>(v55 + (38)) += 10;
                    mem<u16>(v55 + (39)) += 10;
                    mem<u16>(v55 + (40)) += 10;
                    mem<u16>(v55 + (41)) += 10;
                    mem<u16>(v55 + (42)) += 10;
                    mem<u16>(v55 + (43)) += 10;
                    mem<u16>(v55 + (44)) += 10;
                    v55 += 8;
                    --v56;
                  }
                  while ( v56 );
                }
              }
              v57 = mem<s16>(gc<u8>(0x8033B8DA) + 2 * (18 * a3));
              v58 = P((v41 + (v52 / 2u)));
              v59 = v57 - v52;
              if ( v52 < v57 )
              {
                do
                {
                  mem<u16>(reinterpret_cast<u8*>(v58) + 74) += 10;
                  v58 = P((u32*)((char*)v58 + 2));
                  --v59;
                }
                while ( v59 );
              }
            }
            b_add_judgment_list(a1, a2, a3, 3, P(a5), v42 / 100);
          }
          mem<u32>(v41) = P(v119);
          mem<u32>(v113) = P(v118);
          mem<u32>(v112) = P(v117);
          mem<u32>(v111) = P(v116);
          mem<u16>((gc<u8>(0x8033D74C)) + 2 * (54 * a3)) = P(v40);
          mem<u16>(v110) = P(v115);
          mem<u16>(v109) = P(v114);
          mem<u16>(v108) = P(v48);
          mem<u16>(v107) = P(v49);
          mem<u32>(v106) = P(v60);
          mem<u16>(v105) = P(v61);
          mem<u16>(v104) = P(v62);
          mem<u32>(v103) = P(v63);
          mem<u32>(v102) = P(v64);
          mem<u32>(v44) = P(v65);
          mem<u32>(v44 + (1)) = P(v66);
          mem<u32>(v44 + (2)) = P(v67);
          mem<u32>(v44 + (3)) = P(v68);
          mem<u32>(v44 + (4)) = P(v69);
          mem<u32>(v44 + (5)) = P(v70);
          mem<u32>(v44 + (6)) = P(v71);
          mem<u32>(v44 + (7)) = P(v72);
          mem<u32>(v45) = P(v73);
          mem<u32>(v45 + (1)) = P(v74);
          mem<u32>(v45 + (2)) = P(v75);
          mem<u32>(v45 + (3)) = P(v76);
          mem<u32>(v45 + (4)) = P(v77);
          mem<u32>(v45 + (5)) = P(v78);
          mem<u32>(v45 + (6)) = P(v79);
          mem<u32>(v45 + (7)) = P(v80);
          return v79;
        }
      }
    }
    else
    {
      return b_add_judgment_list(a1, a2, a3, a4, P(a5), 100);
    }
  }
  else
  {
    b_add_judgment_list(a1, a2, a3, 0, P(a5), a6);
    result = v11 + 0x10000;
    if ( mem<u16>(v11 + 42800) )
    {
      v13 = 0;
      v14 = P((char*)(gc<u8>(0x80337100)) + 108 * a3);
      v15 = 9 * a3;
      v16 = 30 * a6 / 100;
      v17 = (s16)loword(mem<s32>(gc<u8>(0x80335918) + 4 * (9 * a3 + 8)));
      v93 = mem<u32>(reinterpret_cast<u8*>(v14) + 72);
      v95 = mem<u32>(reinterpret_cast<u8*>(v14) + 80);
      v18 = P((u32*)((char*)(gc<u8>(0x8033712C)) + 108 * a3));
      v96 = mem<u32>(reinterpret_cast<u8*>(v14) + 84);
      v19 = P((u32*)((char*)(gc<u8>(0x8033714C)) + 108 * a3));
      v97 = mem<u32>(reinterpret_cast<u8*>(v14) + 88);
      v98 = mem<u32>(reinterpret_cast<u8*>(v14) + 92);
      v99 = mem<u32>(reinterpret_cast<u8*>(v14) + 96);
      v81 = mem<u32>(reinterpret_cast<u8*>(v14) + 28);
      v82 = mem<u16>(reinterpret_cast<u8*>(v14) + 32);
      v83 = mem<u16>(reinterpret_cast<u8*>(v14) + 34);
      v84 = mem<u32>(reinterpret_cast<u8*>(v14) + 36);
      v100 = mem<u32>(reinterpret_cast<u8*>(v14) + 100);
      v123 = mem<u32>(v14);
      v20 = mem<u32>(reinterpret_cast<u8*>(v14) + 16);
      v122 = mem<u32>(reinterpret_cast<u8*>(v14) + 4);
      v21 = mem<u16>(reinterpret_cast<u8*>(v14) + 24);
      v121 = mem<u32>(reinterpret_cast<u8*>(v14) + 8);
      v22 = mem<u16>(reinterpret_cast<u8*>(v14) + 22);
      v120 = mem<u32>(reinterpret_cast<u8*>(v14) + 12);
      v23 = mem<u16>(reinterpret_cast<u8*>(v14) + 20);
      v85 = mem<u32>(reinterpret_cast<u8*>(v14) + 40);
      v24 = mem<u16>(reinterpret_cast<u8*>(v14) + 26);
      v86 = mem<u32>(reinterpret_cast<u8*>(v14) + 44);
      v87 = mem<u32>(reinterpret_cast<u8*>(v14) + 48);
      v88 = mem<u32>(reinterpret_cast<u8*>(v14) + 52);
      v89 = mem<u32>(reinterpret_cast<u8*>(v14) + 56);
      v90 = mem<u32>(reinterpret_cast<u8*>(v14) + 60);
      v91 = mem<u32>(reinterpret_cast<u8*>(v14) + 64);
      v92 = mem<u32>(reinterpret_cast<u8*>(v14) + 68);
      v94 = mem<u32>(reinterpret_cast<u8*>(v14) + 76);
      v101 = mem<u32>(reinterpret_cast<u8*>(v14) + 104);
      if ( v17 > 0 )
      {
        v25 = v17 - 8;
        if ( v17 > 8 )
        {
          v26 = P((u16*)((char*)(gc<u8>(0x80337100)) + 108 * a3));
          v27 = (u32)(v25 + 7) >> 3;
          if ( v25 > 0 )
          {
            do
            {
              v13 += 8;
              mem<u16>(v26 + (38)) += 10;
              mem<u16>(v26 + (39)) += 10;
              mem<u16>(v26 + (40)) += 10;
              mem<u16>(v26 + (41)) += 10;
              mem<u16>(v26 + (42)) += 10;
              mem<u16>(v26 + (43)) += 10;
              mem<u16>(v26 + (44)) += 10;
              mem<u16>(v26 + (45)) += 10;
              v26 += 8;
              --v27;
            }
            while ( v27 );
          }
        }
        v28 = P(&v14[2 * v13]);
        v29 = (s16)loword(mem<s32>(gc<u8>(0x80335918) + 4 * (v15 + 8)));
        v30 = v29 - v13;
        if ( v13 < v29 )
        {
          do
          {
            mem<u16>(reinterpret_cast<u8*>(v28) + 76) += 10;
            v28 += 2;
            --v30;
          }
          while ( v30 );
        }
      }
      b_add_judgment_list(a1, a2, a3, 0, P(a5), v16);
      if ( mem<u16>(v11 + 42800) == 2 )
      {
        v31 = (s16)loword(mem<s32>(gc<u8>(0x80335918) + 4 * (9 * a3 + 8)));
        v32 = 0;
        if ( v31 > 0 )
        {
          v33 = v31 - 8;
          if ( v31 > 8 )
          {
            v34 = P((u16*)((char*)(gc<u8>(0x80337100)) + 108 * a3));
            v35 = (u32)(v33 + 7) >> 3;
            if ( v33 > 0 )
            {
              do
              {
                v32 += 8;
                mem<u16>(v34 + (38)) += 10;
                mem<u16>(v34 + (39)) += 10;
                mem<u16>(v34 + (40)) += 10;
                mem<u16>(v34 + (41)) += 10;
                mem<u16>(v34 + (42)) += 10;
                mem<u16>(v34 + (43)) += 10;
                mem<u16>(v34 + (44)) += 10;
                mem<u16>(v34 + (45)) += 10;
                v34 += 8;
                --v35;
              }
              while ( v35 );
            }
          }
          v36 = P(&v14[2 * v32]);
          v37 = (s16)loword(mem<s32>(gc<u8>(0x80335918) + 4 * (v15 + 8)));
          v38 = v37 - v32;
          if ( v32 < v37 )
          {
            do
            {
              mem<u16>(reinterpret_cast<u8*>(v36) + 76) += 10;
              v36 += 2;
              --v38;
            }
            while ( v38 );
          }
        }
        b_add_judgment_list(a1, a2, a3, 0, P(a5), v16);
      }
      mem<u32>(v14) = v123;
      mem<u32>((gc<u8>(0x80337104)) + 4 * (27 * a3)) = P(v122);
      mem<u32>((gc<u8>(0x80337108)) + 4 * (27 * a3)) = P(v121);
      mem<u32>((gc<u8>(0x8033710C)) + 4 * (27 * a3)) = P(v120);
      mem<u32>((gc<u8>(0x80337110)) + 4 * (27 * a3)) = P(v20);
      mem<u16>((gc<u8>(0x80337114)) + 2 * (54 * a3)) = P(v23);
      mem<u16>((gc<u8>(0x80337116)) + 2 * (54 * a3)) = P(v22);
      mem<u16>((gc<u8>(0x80337118)) + 2 * (54 * a3)) = P(v21);
      mem<u16>((gc<u8>(0x8033711A)) + 2 * (54 * a3)) = P(v24);
      mem<u32>((gc<u8>(0x8033711C)) + 4 * (27 * a3)) = P(v81);
      mem<u16>((gc<u8>(0x80337120)) + 2 * (54 * a3)) = P(v82);
      mem<u16>((gc<u8>(0x80337122)) + 2 * (54 * a3)) = P(v83);
      mem<u32>((gc<u8>(0x80337124)) + 4 * (27 * a3)) = P(v84);
      mem<u32>((gc<u8>(0x80337128)) + 4 * (27 * a3)) = P(v85);
      mem<u32>(v18) = P(v86);
      mem<u32>(v18 + (1)) = P(v87);
      mem<u32>(v18 + (2)) = P(v88);
      mem<u32>(v18 + (3)) = P(v89);
      mem<u32>(v18 + (4)) = P(v90);
      mem<u32>(v18 + (5)) = P(v91);
      mem<u32>(v18 + (6)) = P(v92);
      mem<u32>(v18 + (7)) = P(v93);
      mem<u32>(v19) = P(v94);
      mem<u32>(v19 + (1)) = P(v95);
      mem<u32>(v19 + (2)) = P(v96);
      mem<u32>(v19 + (3)) = P(v97);
      mem<u32>(v19 + (4)) = P(v98);
      mem<u32>(v19 + (5)) = P(v99);
      mem<u32>(v19 + (6)) = P(v100);
      mem<u32>(v19 + (7)) = P(v101);
      return v100;
    }
  }
  return result;
}

// 801150C0 b_add_judgment_list__FiiiiP8SEQ_CTRLi
s32 b_add_judgment_list(s32 a1, s32 a2, s32 a3, s32 a4, u8* a5, s32 a6) {
    alignas(8) u8 frame_[288] = {};  // original stack layout
    u32 (&v175)[16] = *reinterpret_cast<u32 (*)[16]>(frame_ + 8);
    u8 (&v176)[64] = *reinterpret_cast<u8 (*)[64]>(frame_ + 72);
    u32 (&v177)[4] = *reinterpret_cast<u32 (*)[4]>(frame_ + 136);
    u16& v178 = *reinterpret_cast<u16*>(frame_ + 152);
    u16& v179 = *reinterpret_cast<u16*>(frame_ + 154);
    u16& v180 = *reinterpret_cast<u16*>(frame_ + 156);
    u16& v181 = *reinterpret_cast<u16*>(frame_ + 158);
    u16& v182 = *reinterpret_cast<u16*>(frame_ + 160);
    s16& v183 = *reinterpret_cast<s16*>(frame_ + 162);
    u16& v184 = *reinterpret_cast<u16*>(frame_ + 164);
    s16& v185 = *reinterpret_cast<s16*>(frame_ + 166);
    s16& v186 = *reinterpret_cast<s16*>(frame_ + 168);
    s16& v187 = *reinterpret_cast<s16*>(frame_ + 170);
    s32& v188 = *reinterpret_cast<s32*>(frame_ + 172);
    s32& v189 = *reinterpret_cast<s32*>(frame_ + 176);
    s32& v190 = *reinterpret_cast<s32*>(frame_ + 180);
    s32& v191 = *reinterpret_cast<s32*>(frame_ + 184);
    s32& v192 = *reinterpret_cast<s32*>(frame_ + 188);
    s32& v193 = *reinterpret_cast<s32*>(frame_ + 192);
    s32& v194 = *reinterpret_cast<s32*>(frame_ + 196);
    s32& v195 = *reinterpret_cast<s32*>(frame_ + 200);
    s32& v196 = *reinterpret_cast<s32*>(frame_ + 204);
    s32& v197 = *reinterpret_cast<s32*>(frame_ + 208);
    s32& v198 = *reinterpret_cast<s32*>(frame_ + 212);
    s32 v12 = 0;
    u8* v13 = nullptr;
    s32 v14 = 0;
    u16* v15 = nullptr;
    u8* v16 = nullptr;
    s32 v17 = 0;
    u32* v18 = nullptr;
    u32* v19 = nullptr;
    char* v20 = nullptr;
    s32 v21 = 0;
    s16 v22 = 0;
    s16 v23 = 0;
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
    s32* v42 = nullptr;
    u32* v43 = nullptr;
    s16* v44 = nullptr;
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
    s16* v69 = nullptr;
    s32 v70 = 0;
    s16* v71 = nullptr;
    u32* v72 = nullptr;
    s32* v73 = nullptr;
    s32 v74 = 0;
    s32 v75 = 0;
    s32 v76 = 0;
    s32 v77 = 0;
    s32 v78 = 0;
    s32 v79 = 0;
    s32 v80 = 0;
    s16* v81 = nullptr;
    s32 v82 = 0;
    u16* v83 = nullptr;
    s32 v84 = 0;
    u16 v85 = 0;
    u16 v86 = 0;
    u32* v87 = nullptr;
    u32* v88 = nullptr;
    s32 v89 = 0;
    u32* v90 = nullptr;
    s32 v91 = 0;
    s32 v92 = 0;
    s32 v93 = 0;
    s32 v94 = 0;
    s32 v95 = 0;
    u16 v96 = 0;
    u16 v97 = 0;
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
    u32* v118 = nullptr;
    char* v119 = nullptr;
    s32* v120 = nullptr;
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
    s32 v139 = 0;
    s32 v140 = 0;
    s32 v141 = 0;
    s32 v142 = 0;
    s32 v143 = 0;
    s32 v144 = 0;
    s16 v145 = 0;
    u16 v146 = 0;
    s16 v147 = 0;
    s32 v148 = 0;
    s32 v149 = 0;
    s32 result = 0;
    s32* v151 = nullptr;
    s32* v152 = nullptr;
    s32 v153 = 0;
    s16 v154 = 0;
    u8* v155 = nullptr;
    s32 v156 = 0;
    s32 v157 = 0;
    s32 v158 = 0;
    s32 v159 = 0;
    s32 v160 = 0;
    u8* v161 = nullptr;
    s32 v162 = 0;
    s32 v163 = 0;
    u32* v164 = nullptr;
    s32 v165 = 0;
    s32 v166 = 0;
    s32 v167 = 0;
    u32* v168 = nullptr;
    s32 v169 = 0;
    s32 v170 = 0;
    s32 v171 = 0;
    s32 v172 = 0;
    u32* v173 = nullptr;
    s32 v174 = 0;

  ++G<s32>(0x805ABE00);
  v197 = 43896 * a1;
  v12 = G<s32>(0x805ABDF8) + 43896 * a1;
  v13 = P((u8*)(G<s32>(0x805ABDF8) + 43896 * a2));
  if ( mem<u32>(G<s32>(0x805ABDF8) + 616944) == a4 && mem<u32>(G<s32>(0x805ABDF8) + 616948) == a3 && mem<u32>(G<s32>(0x805ABDF8) + 616952) == a1 && mem<u32>(G<s32>(0x805ABDF8) + 616956) == mem<u32>(G<s32>(0x805ABDF8) + 1940976) )
  {
    v14 = 1;
  }
  else
  {
    mem<u32>(G<s32>(0x805ABDF8) + 616944) = P(a4);
    v14 = 0;
    mem<u32>(G<s32>(0x805ABDF8) + 616948) = P(a3);
    mem<u32>(G<s32>(0x805ABDF8) + 616952) = P(a1);
    mem<u32>(G<s32>(0x805ABDF8) + 616956) = P(mem<u32>(G<s32>(0x805ABDF8) + 1940976));
  }
  if ( a4 )
  {
    switch ( a4 )
    {
      case 1:
      case 2:
        v16 = P(a5);
        v42 = P(v175);
        v23 = 0;
        v15 = P((gc<u8>(0x80343868) + 2 * (18 * a3)));
        v17 = (s16)mem<u16>(v15 + (17));
        v43 = P(v176);
        v44 = P((gc<u8>(0x8034406C) + 2 * (46 * a3)));
        v192 = -1;
        v21 = mem<u32>(reinterpret_cast<u8*>(v44) + 4);
        v193 = 0;
        v22 = mem<s16>(v44 + (6));
        v194 = -1;
        v24 = mem<s16>(v44 + (8));
        v191 = mem<s16>(v44 + (10));
        v25 = mem<s16>(v44 + (9));
        v189 = mem<s16>(v44 + (11));
        v190 = mem<s16>(v44 + (12));
        v188 = mem<s16>(v44 + (13));
        v45 = 2;
        do
        {
          v46 = mem<u32>(a5);
          v47 = mem<u32>(a5) + mem<s16>(v44 + (30));
          v48 = mem<s16>(v44 + (31));
          v49 = mem<s16>(v44 + (32));
          mem<u32>(v43) = P(mem<s16>(v44 + (14)));
          v50 = v46 + v48;
          v51 = v46 + v49;
          v52 = mem<s16>(v44 + (33));
          mem<s32>(v42) = P(v47);
          v53 = v46 + v52;
          v54 = mem<s16>(v44 + (15));
          mem<s32>(v42 + (1)) = P(v50);
          v55 = mem<s16>(v44 + (34));
          mem<s32>(v42 + (2)) = P(v51);
          v56 = v46 + v55;
          v57 = mem<s16>(v44 + (35));
          mem<s32>(v42 + (3)) = P(v53);
          v58 = v46 + v57;
          v59 = mem<s16>(v44 + (36));
          mem<s32>(v42 + (4)) = P(v56);
          v60 = mem<s16>(v44 + (37));
          v61 = v46 + v59;
          mem<s32>(v42 + (5)) = P(v58);
          v62 = v46 + v60;
          v63 = mem<s16>(v44 + (16));
          mem<u32>(v43 + (1)) = P(v54);
          v64 = mem<s16>(v44 + (17));
          mem<u32>(v43 + (2)) = P(v63);
          v65 = mem<s16>(v44 + (18));
          mem<u32>(v43 + (3)) = P(v64);
          v66 = mem<s16>(v44 + (19));
          mem<u32>(v43 + (4)) = P(v65);
          v67 = mem<s16>(v44 + (20));
          mem<u32>(v43 + (5)) = P(v66);
          v68 = mem<s16>(v44 + (21));
          v44 += 8;
          mem<u32>(v43 + (6)) = P(v67);
          mem<s32>(v42 + (6)) = P(v61);
          mem<u32>(v43 + (7)) = P(v68);
          v43 += 8;
          mem<s32>(v42 + (7)) = P(v62);
          v42 += 8;
          --v45;
        }
        while ( v45 );
        break;
      case 3:
        v16 = P(a5 + 92);
        v69 = P((s16*)((char*)(gc<u8>(0x8033D73C)) + 108 * a3));
        v70 = G<s32>(0x805ABDF8) + v197;
        v71 = P(v69);
        v21 = mem<u32>(reinterpret_cast<u8*>(v69) + 12);
        v192 = mem<s16>(v69 + (13));
        v72 = P(v176);
        v15 = P((u16*)((char*)(gc<u8>(0x8033B8B8)) + 36 * a3));
        v193 = mem<s16>(v69 + (12));
        v73 = P(v175);
        v74 = 0;
        v17 = (s16)mem<u16>(v15 + (17));
        v194 = mem<s16>(v69 + (11));
        v22 = mem<s16>(v69 + (9));
        v191 = mem<s16>(v69 + (17));
        v23 = mem<s16>(v69 + (10));
        v189 = mem<s16>(v69 + (18));
        v24 = mem<s16>(v69 + (14));
        v190 = mem<s16>(v69 + (19));
        v25 = mem<s16>(v69 + (16));
        v188 = mem<s16>(v69 + (20));
        v75 = 8;
        do
        {
          v76 = mem<s16>(v71 + (21));
          mem<s32>(v73) = P(mem<s16>(v71 + (37)));
          v77 = mem<s32>(v73);
          mem<u32>(v72) = P(v76);
          if ( v77 == -1 && !v74 )
            mem<s32>(v73) = P(mem<u32>(v70 + 4 * mem<s16>(v69 + (8)) + 43136));
          v78 = mem<s16>(v71 + (38));
          v79 = v74 + 1;
          v80 = mem<s16>(v71 + (22));
          v81 = P(v71 + 1);
          mem<s32>(v73 + (1)) = P(v78);
          v82 = mem<s32>(v73 + (1));
          mem<u32>(v72 + (1)) = P(v80);
          if ( v82 == -1 && !v79 )
            mem<s32>(v73 + (1)) = P(mem<u32>(v70 + 4 * mem<s16>(v69 + (8)) + 43136));
          v71 = P(v81 + 1);
          v72 += 2;
          v73 += 2;
          v74 = v79 + 1;
          --v75;
        }
        while ( v75 );
        if ( (mem<u16>(v15 + (14)) & 8) != 0 || v192 == 61 )
          Se_On(0, 277, 0);
        break;
      case 4:
        v185 = 0;
        v83 = P((gc<u8>(0x803263E8) + 2 * (18 * a3)));
        v15 = P((u16*)v177);
        v84 = mem<u32>(reinterpret_cast<u8*>(v83) + 12);
        v85 = mem<u16>(v83 + (9));
        v16 = P(a5 + 92);
        v86 = mem<u16>(v83 + (10));
        v87 = P(v175);
        v88 = P((gc<u8>(0x80326964) + 4 * (27 * a3)));
        v89 = mem<u16>(v83 + (15));
        v182 = mem<u16>(v83 + (12));
        v90 = P(v176);
        v91 = mem<s16>(reinterpret_cast<u8*>(v88) + 36);
        v17 = 1;
        v198 = v89;
        v184 = mem<u16>(v83 + (16));
        v191 = v91;
        v92 = mem<u32>(v83);
        v190 = mem<s16>(reinterpret_cast<u8*>(v88) + 40);
        v93 = mem<u32>(reinterpret_cast<u8*>(v83) + 4);
        v186 = 0;
        v94 = mem<s16>(reinterpret_cast<u8*>(v88) + 42);
        v95 = mem<u32>(reinterpret_cast<u8*>(v83) + 8);
        v96 = mem<u16>(v83 + (8));
        v97 = mem<u16>(v83 + (11));
        v177[3] = v84;
        v98 = mem<s16>(reinterpret_cast<u8*>(v88) + 28);
        v179 = v85;
        v99 = mem<s16>(reinterpret_cast<u8*>(v88) + 26);
        v180 = v86;
        v100 = mem<s16>(reinterpret_cast<u8*>(v88) + 24);
        v183 = v198;
        v101 = mem<s16>(reinterpret_cast<u8*>(v88) + 38);
        v188 = v94;
        v21 = mem<u32>(v88 + (3));
        v187 = 1;
        v22 = mem<u16>(reinterpret_cast<u8*>(v88) + 20);
        v177[0] = v92;
        v23 = mem<u16>(reinterpret_cast<u8*>(v88) + 22);
        v177[1] = v93;
        v24 = mem<s16>(reinterpret_cast<u8*>(v88) + 30);
        v177[2] = v95;
        v25 = mem<s16>(reinterpret_cast<u8*>(v88) + 34);
        v192 = v98;
        v178 = v96;
        v193 = v99;
        v194 = v100;
        v181 = v97;
        v189 = v101;
        v102 = 2;
        do
        {
          v103 = mem<s16>(reinterpret_cast<u8*>(v88) + 76);
          mem<u32>(v90) = P(mem<s16>(reinterpret_cast<u8*>(v88) + 44));
          v104 = mem<s16>(reinterpret_cast<u8*>(v88) + 46);
          mem<u32>(v87) = P(v103);
          v105 = mem<s16>(reinterpret_cast<u8*>(v88) + 78);
          mem<u32>(v90 + (1)) = P(v104);
          v106 = mem<s16>(reinterpret_cast<u8*>(v88) + 48);
          mem<u32>(v87 + (1)) = P(v105);
          v107 = mem<s16>(reinterpret_cast<u8*>(v88) + 80);
          mem<u32>(v90 + (2)) = P(v106);
          v108 = mem<s16>(reinterpret_cast<u8*>(v88) + 50);
          mem<u32>(v87 + (2)) = P(v107);
          v109 = mem<s16>(reinterpret_cast<u8*>(v88) + 82);
          mem<u32>(v90 + (3)) = P(v108);
          v110 = mem<s16>(reinterpret_cast<u8*>(v88) + 52);
          mem<u32>(v87 + (3)) = P(v109);
          v111 = mem<s16>(reinterpret_cast<u8*>(v88) + 84);
          mem<u32>(v90 + (4)) = P(v110);
          v112 = mem<s16>(reinterpret_cast<u8*>(v88) + 54);
          mem<u32>(v87 + (4)) = P(v111);
          v113 = mem<s16>(reinterpret_cast<u8*>(v88) + 86);
          mem<u32>(v90 + (5)) = P(v112);
          v114 = mem<s16>(reinterpret_cast<u8*>(v88) + 56);
          mem<u32>(v87 + (5)) = P(v113);
          v115 = mem<s16>(reinterpret_cast<u8*>(v88) + 88);
          mem<u32>(v90 + (6)) = P(v114);
          v116 = mem<s16>(reinterpret_cast<u8*>(v88) + 58);
          v117 = mem<s16>(reinterpret_cast<u8*>(v88) + 90);
          v88 += 4;
          mem<u32>(v87 + (6)) = P(v115);
          mem<u32>(v90 + (7)) = P(v116);
          v90 += 8;
          mem<u32>(v87 + (7)) = P(v117);
          v87 += 8;
          --v102;
        }
        while ( v102 );
        break;
      default:
        v15 = P((u16*)((char*)(gc<u8>(0x803432C8)) + 36 * a3));
        v16 = P(a5);
        v17 = (s16)mem<u16>(v15 + (17));
        v118 = P(v176);
        v119 = P((char*)(gc<u8>(0x80343430)) + 108 * a3);
        v120 = P(v175);
        v21 = mem<u32>(reinterpret_cast<u8*>(v119) + 12);
        v192 = mem<s16>(reinterpret_cast<u8*>(v119) + 28);
        v22 = mem<u16>(reinterpret_cast<u8*>(v119) + 20);
        v193 = mem<s16>(reinterpret_cast<u8*>(v119) + 26);
        v23 = mem<u16>(reinterpret_cast<u8*>(v119) + 22);
        v194 = mem<s16>(reinterpret_cast<u8*>(v119) + 24);
        v24 = mem<s16>(reinterpret_cast<u8*>(v119) + 30);
        v191 = mem<s16>(reinterpret_cast<u8*>(v119) + 36);
        v25 = mem<s16>(reinterpret_cast<u8*>(v119) + 34);
        v189 = mem<s16>(reinterpret_cast<u8*>(v119) + 38);
        v190 = mem<s16>(reinterpret_cast<u8*>(v119) + 40);
        v188 = mem<s16>(reinterpret_cast<u8*>(v119) + 42);
        v121 = 2;
        do
        {
          v122 = mem<u32>(a5);
          v123 = mem<u32>(a5) + mem<s16>(reinterpret_cast<u8*>(v119) + 76);
          v124 = mem<s16>(reinterpret_cast<u8*>(v119) + 78);
          v125 = mem<s16>(reinterpret_cast<u8*>(v119) + 80);
          mem<u32>(v118) = P(mem<s16>(reinterpret_cast<u8*>(v119) + 44));
          v126 = v122 + v124;
          v127 = v122 + v125;
          v128 = mem<s16>(reinterpret_cast<u8*>(v119) + 82);
          mem<s32>(v120) = P(v123);
          v129 = v122 + v128;
          v130 = mem<s16>(reinterpret_cast<u8*>(v119) + 46);
          mem<s32>(v120 + (1)) = P(v126);
          v131 = mem<s16>(reinterpret_cast<u8*>(v119) + 84);
          mem<s32>(v120 + (2)) = P(v127);
          v132 = v122 + v131;
          v133 = mem<s16>(reinterpret_cast<u8*>(v119) + 86);
          mem<s32>(v120 + (3)) = P(v129);
          v134 = v122 + v133;
          v135 = mem<s16>(reinterpret_cast<u8*>(v119) + 88);
          mem<s32>(v120 + (4)) = P(v132);
          v136 = mem<s16>(reinterpret_cast<u8*>(v119) + 90);
          v137 = v122 + v135;
          mem<s32>(v120 + (5)) = P(v134);
          v138 = v122 + v136;
          v139 = mem<s16>(reinterpret_cast<u8*>(v119) + 48);
          mem<u32>(v118 + (1)) = P(v130);
          v140 = mem<s16>(reinterpret_cast<u8*>(v119) + 50);
          mem<u32>(v118 + (2)) = P(v139);
          v141 = mem<s16>(reinterpret_cast<u8*>(v119) + 52);
          mem<u32>(v118 + (3)) = P(v140);
          v142 = mem<s16>(reinterpret_cast<u8*>(v119) + 54);
          mem<u32>(v118 + (4)) = P(v141);
          v143 = mem<s16>(reinterpret_cast<u8*>(v119) + 56);
          mem<u32>(v118 + (5)) = P(v142);
          v144 = mem<s16>(reinterpret_cast<u8*>(v119) + 58);
          v119 += 16;
          mem<u32>(v118 + (6)) = P(v143);
          mem<s32>(v120 + (6)) = P(v137);
          mem<u32>(v118 + (7)) = P(v144);
          v118 += 8;
          mem<s32>(v120 + (7)) = P(v138);
          v120 += 8;
          --v121;
        }
        while ( v121 );
        break;
    }
  }
  else
  {
    v15 = P((u16*)(gc<u8>(0x80335918) + 4 * (9 * a3)));
    v16 = P(a5 + 92);
    v17 = (s16)mem<u16>(v15 + (17));
    v18 = P(v176);
    v19 = P(v175);
    v20 = P((char*)(gc<u8>(0x80337100)) + 108 * a3);
    v21 = mem<u32>(reinterpret_cast<u8*>(v20) + 12);
    v192 = mem<s16>(reinterpret_cast<u8*>(v20) + 28);
    v22 = mem<u16>(reinterpret_cast<u8*>(v20) + 20);
    v193 = mem<s16>(reinterpret_cast<u8*>(v20) + 26);
    v23 = mem<u16>(reinterpret_cast<u8*>(v20) + 22);
    v194 = mem<s16>(reinterpret_cast<u8*>(v20) + 24);
    v24 = mem<s16>(reinterpret_cast<u8*>(v20) + 30);
    v191 = mem<s16>(reinterpret_cast<u8*>(v20) + 36);
    v25 = mem<s16>(reinterpret_cast<u8*>(v20) + 34);
    v189 = mem<s16>(reinterpret_cast<u8*>(v20) + 38);
    v190 = mem<s16>(reinterpret_cast<u8*>(v20) + 40);
    v188 = mem<s16>(reinterpret_cast<u8*>(v20) + 42);
    v26 = 2;
    do
    {
      v27 = mem<s16>(reinterpret_cast<u8*>(v20) + 76);
      mem<u32>(v18) = P(mem<s16>(reinterpret_cast<u8*>(v20) + 44));
      v28 = mem<s16>(reinterpret_cast<u8*>(v20) + 46);
      mem<u32>(v19) = P(v27);
      v29 = mem<s16>(reinterpret_cast<u8*>(v20) + 78);
      mem<u32>(v18 + (1)) = P(v28);
      v30 = mem<s16>(reinterpret_cast<u8*>(v20) + 48);
      mem<u32>(v19 + (1)) = P(v29);
      v31 = mem<s16>(reinterpret_cast<u8*>(v20) + 80);
      mem<u32>(v18 + (2)) = P(v30);
      v32 = mem<s16>(reinterpret_cast<u8*>(v20) + 50);
      mem<u32>(v19 + (2)) = P(v31);
      v33 = mem<s16>(reinterpret_cast<u8*>(v20) + 82);
      mem<u32>(v18 + (3)) = P(v32);
      v34 = mem<s16>(reinterpret_cast<u8*>(v20) + 52);
      mem<u32>(v19 + (3)) = P(v33);
      v35 = mem<s16>(reinterpret_cast<u8*>(v20) + 84);
      mem<u32>(v18 + (4)) = P(v34);
      v36 = mem<s16>(reinterpret_cast<u8*>(v20) + 54);
      mem<u32>(v19 + (4)) = P(v35);
      v37 = mem<s16>(reinterpret_cast<u8*>(v20) + 86);
      mem<u32>(v18 + (5)) = P(v36);
      v38 = mem<s16>(reinterpret_cast<u8*>(v20) + 56);
      mem<u32>(v19 + (5)) = P(v37);
      v39 = mem<s16>(reinterpret_cast<u8*>(v20) + 88);
      mem<u32>(v18 + (6)) = P(v38);
      v40 = mem<s16>(reinterpret_cast<u8*>(v20) + 58);
      v41 = mem<s16>(reinterpret_cast<u8*>(v20) + 90);
      v20 += 16;
      mem<u32>(v19 + (6)) = P(v39);
      mem<u32>(v18 + (7)) = P(v40);
      v18 += 8;
      mem<u32>(v19 + (7)) = P(v41);
      v19 += 8;
      --v26;
    }
    while ( v26 );
  }
  v145 = b_barrier_check(P(v13), P((u8*)v15));
  v146 = mem<u16>(v15 + (8));
  v147 = v145;
  if ( (v146 & 0x10) != 0 )
    v196 = mem<u16>((u32)((gc<u8>(0x80345508))) + 2 * (22 * mem<u32>(G<s32>(0x805ABDF8) + v197 + 508) + 11)) & 0xF0;
  else
    v196 = mem<u16>(v15 + (11)) & 0xF0;
  if ( (v146 & 0x20) != 0 )
    v195 = mem<u16>((u32)((gc<u8>(0x80345508))) + 2 * (22 * mem<u32>(G<s32>(0x805ABDF8) + v197 + 508) + 11)) & 7;
  else
    v195 = mem<u16>(v15 + (11)) & 7;
  if ( (v146 & 0x4000) != 0 && v194 >= 0 && !v14 )
  {
    if ( a1 >= 3 )
    {
      v149 = a1;
      v148 = a2;
    }
    else
    {
      v148 = a1;
      v149 = a2;
    }
    b_set_camera3(v194, 1, v149, v148);
    if ( a4 == 3 )
    {
      mem<u16>(G<s32>(0x805ABDF8) + 4) = 0;
      mem<u16>(G<s32>(0x805ABDF8) + 43900) = 0;
      mem<u16>(G<s32>(0x805ABDF8) + 87796) = 0;
    }
  }
  if ( v192 > 0 && !v14 )
    make_efc( (s16)v192, P(v12 + 156), 0, P(v12 + 42600), 0, mem<f32>(v12 + 72), mem<f32>(v12 + 76), mem<f32>(v12 + 80), 1.0f);
  result = v196;
  v151 = P(v175);
  v152 = P((s32*)v176);
  v153 = 0;
  v154 = v196 | v195;
  while ( v153 < v17 )
  {
    v155 = P(v13);
    v156 = 0;
    v157 = 266;
    do
    {
      if ( !at<u32>(v155, 592) )
      {
        result = (s32)&v13[80 * v156 + 592];
        goto LABEL_57;
      }
      v155 += 80;
      ++v156;
      --v157;
    }
    while ( v157 );
    result = 0;
LABEL_57:
    if ( result )
    {
      v158 = mem<s32>(v151);
      mem<u32>(result) = v16;
      v159 = v25 + v158;
      v160 = mem<s32>(v152);
      mem<u32>(result + 4) = P(v159);
      mem<u16>(result + 48) = P(a1);
      mem<u16>(result + 50) = P(a2);
      mem<u16>(result + 52) = P(v147);
      mem<u16>(result + 54) = P(a4);
      mem<u16>(result + 56) = P(a3);
      mem<u16>(result + 58) = P(v153 + 1);
      mem<u16>(result + 60) = P(v17);
      mem<u32>(result + 8) = P(mem<u32>(v15));
      mem<u32>(result + 12) = P(mem<u32>(reinterpret_cast<u8*>(v15) + 4));
      mem<u32>(result + 16) = P(mem<u32>(reinterpret_cast<u8*>(v15) + 8));
      mem<u32>(result + 20) = P(mem<u32>(reinterpret_cast<u8*>(v15) + 12));
      mem<u16>(result + 24) = P(mem<u16>(v15 + (8)));
      mem<u16>(result + 26) = P(mem<u16>(v15 + (9)));
      mem<u16>(result + 28) = P(mem<u16>(v15 + (10)));
      mem<u16>(result + 30) = P(mem<u16>(v15 + (11)));
      mem<u16>(result + 32) = P(mem<u16>(v15 + (12)));
      mem<u16>(result + 34) = P(mem<u16>(v15 + (13)));
      mem<u16>(result + 36) = P(mem<u16>(v15 + (14)));
      mem<u16>(result + 38) = P(mem<u16>(v15 + (15)));
      mem<u16>(result + 40) = P(mem<u16>(v15 + (16)));
      mem<u16>(result + 42) = P(mem<u16>(v15 + (17)));
      mem<u16>(result + 72) = P(v22);
      mem<u16>(result + 74) = P(v23);
      mem<u16>(result + 76) = P(v160);
      mem<u32>(result + 44) = P(v21);
      mem<u32>(result + 64) = P(G<s32>(0x805ABE00));
      mem<u32>(result + 68) = P(a6);
      mem<u16>(result + 30) = P(v154);
      if ( v24 >= 0 )
      {
        v161 = P(v13);
        v162 = 0;
        v163 = 266;
        do
        {
          result = at<u32>(v161, 38900);
          if ( !result )
          {
            result = 12 * v162;
            v164 = P((u32*)&v13[12 * v162 + 38900]);
            goto LABEL_64;
          }
          v161 += 12;
          ++v162;
          --v163;
        }
        while ( v163 );
        v164 = nullptr;
LABEL_64:
        if ( v164 )
        {
          mem<u32>(v164) = P(v16);
          result = mem<s32>(v151);
          mem<u32>(v164 + (1)) = P((u8*)mem<s32>(v151));
          mem<u32>(v164 + (2)) = P((u8*)v24);
        }
      }
    }
    ++v151;
    ++v152;
    ++v153;
  }
  if ( v193 )
  {
    if ( !v14 )
    {
      result = v175[0];
      at<u16>(a5, 96) = P(loword(v175[0]) - 8);
      if ( at<s16>(a5, 96) < 1 )
        at<u16>(a5, 96) = 2;
    }
  }
  if ( v191 > 0 && !v14 )
  {
    v165 = v12;
    v166 = 0;
    v167 = 10;
    do
    {
      result = v165 + 0x10000;
      if ( !mem<u32>(v165 + 42092) )
      {
        result = 12 * v166;
        v168 = P((u32*)(v12 + 12 * v166 + 42092));
        goto LABEL_79;
      }
      v165 += 12;
      ++v166;
      --v167;
    }
    while ( v167 );
    v168 = nullptr;
LABEL_79:
    if ( v168 )
    {
      result = v175[0];
      v169 = v189;
      mem<u32>(v168) = P(v16);
      mem<u32>(v168 + (1)) = P((u8*)(result + v169));
      mem<u32>(v168 + (2)) = P((u8*)v191);
    }
  }
  if ( v190 > 0 && !v14 )
  {
    v170 = v12;
    v171 = 0;
    v172 = 32;
    do
    {
      result = v170 + 0x10000;
      if ( !mem<u32>(v170 + 42212) )
      {
        result = 12 * v171;
        v173 = P((u32*)(v12 + 12 * v171 + 42212));
        goto LABEL_88;
      }
      v170 += 12;
      ++v171;
      --v172;
    }
    while ( v172 );
    v173 = nullptr;
LABEL_88:
    if ( v173 )
    {
      result = v175[0];
      v174 = v188;
      mem<u32>(v173) = P(v16);
      mem<u32>(v173 + (1)) = P((u8*)(result + v174));
      mem<u32>(v173 + (2)) = P((u8*)v190);
    }
  }
  mem<u16>(v12 + 524) = P(v196);
  mem<u16>(v12 + 526) = P(v195);
  return result;
}

// 80115C68 b_effect_req_clear__Fi
s32 b_effect_req_clear(s32 a1) {
    u32* v1 = nullptr;
    u32* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    u32* v5 = nullptr;
    u32* v6 = nullptr;
    s32 v7 = 0;

  v1 = P((u32*)(G<s32>(0x805ABDF8) + 43896 * a1));
  gc_memset(P((s32)(v1 + 9725)), 0, 3192);
  v2 = P(v1);
  v3 = 0;
  v4 = 11;
  do
  {
    mem<u32>(v2 + (9725)) = 0;
    v3 += 24;
    mem<u32>(v2 + (9728)) = 0;
    mem<u32>(v2 + (9731)) = 0;
    mem<u32>(v2 + (9734)) = 0;
    mem<u32>(v2 + (9737)) = 0;
    mem<u32>(v2 + (9740)) = 0;
    mem<u32>(v2 + (9743)) = 0;
    mem<u32>(v2 + (9746)) = 0;
    v5 = P(v2 + 24);
    mem<u32>(v5 + (9725)) = 0;
    mem<u32>(v5 + (9728)) = 0;
    mem<u32>(v5 + (9731)) = 0;
    mem<u32>(v5 + (9734)) = 0;
    mem<u32>(v5 + (9737)) = 0;
    mem<u32>(v5 + (9740)) = 0;
    mem<u32>(v5 + (9743)) = 0;
    mem<u32>(v5 + (9746)) = 0;
    v5 += 24;
    mem<u32>(v5 + (9725)) = 0;
    mem<u32>(v5 + (9728)) = 0;
    mem<u32>(v5 + (9731)) = 0;
    mem<u32>(v5 + (9734)) = 0;
    mem<u32>(v5 + (9737)) = 0;
    mem<u32>(v5 + (9740)) = 0;
    mem<u32>(v5 + (9743)) = 0;
    mem<u32>(v5 + (9746)) = 0;
    v2 = P(v5 + 24);
    --v4;
  }
  while ( v4 );
  v6 = P((v1 + (3 * v3)));
  v7 = 266 - v3;
  if ( v3 < 266 )
  {
    do
    {
      mem<u32>(v6 + (9725)) = 0;
      v6 += 3;
      --v7;
    }
    while ( v7 );
  }
  gc_memset(P((s32)(v1 + 10523)), 0, 120);
  mem<u32>(v1 + (10523)) = 0;
  mem<u32>(v1 + (10526)) = 0;
  mem<u32>(v1 + (10529)) = 0;
  mem<u32>(v1 + (10532)) = 0;
  mem<u32>(v1 + (10535)) = 0;
  mem<u32>(v1 + (10538)) = 0;
  mem<u32>(v1 + (10541)) = 0;
  mem<u32>(v1 + (10544)) = 0;
  mem<u32>(v1 + (10547)) = 0;
  mem<u32>(v1 + (10550)) = 0;
  gc_memset(P((s32)(v1 + 10553)), 0, 384);
  mem<u32>(v1 + (10553)) = 0;
  mem<u32>(v1 + (10556)) = 0;
  mem<u32>(v1 + (10559)) = 0;
  mem<u32>(v1 + (10562)) = 0;
  mem<u32>(v1 + (10565)) = 0;
  mem<u32>(v1 + (10568)) = 0;
  mem<u32>(v1 + (10571)) = 0;
  mem<u32>(v1 + (10574)) = 0;
  mem<u32>(v1 + (10577)) = 0;
  mem<u32>(v1 + (10580)) = 0;
  mem<u32>(v1 + (10583)) = 0;
  mem<u32>(v1 + (10586)) = 0;
  mem<u32>(v1 + (10589)) = 0;
  mem<u32>(v1 + (10592)) = 0;
  mem<u32>(v1 + (10595)) = 0;
  mem<u32>(v1 + (10598)) = 0;
  mem<u32>(v1 + (10601)) = 0;
  mem<u32>(v1 + (10604)) = 0;
  mem<u32>(v1 + (10607)) = 0;
  mem<u32>(v1 + (10610)) = 0;
  mem<u32>(v1 + (10613)) = 0;
  mem<u32>(v1 + (10616)) = 0;
  mem<u32>(v1 + (10619)) = 0;
  mem<u32>(v1 + (10622)) = 0;
  mem<u32>(v1 + (10625)) = 0;
  mem<u32>(v1 + (10628)) = 0;
  mem<u32>(v1 + (10631)) = 0;
  mem<u32>(v1 + (10634)) = 0;
  mem<u32>(v1 + (10637)) = 0;
  mem<u32>(v1 + (10640)) = 0;
  mem<u32>(v1 + (10643)) = 0;
  mem<u32>(v1 + (10646)) = 0;
  return (s32)(v1 + 16456);
}

// 80115E74 b_judgment_clear__Fi
s32 b_judgment_clear(s32 a1) {
    s32 v1 = 0;
    u32* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;

  v1 = G<s32>(0x805ABDF8) + 43896 * a1;
  gc_memset(P(v1 + 592), 0, 21280);
  v2 = P((u32*)v1);
  v3 = 0;
  v4 = 11;
  do
  {
    mem<u32>(v2 + (148)) = 0;
    v3 += 24;
    mem<u32>(v2 + (168)) = 0;
    mem<u32>(v2 + (188)) = 0;
    mem<u32>(v2 + (208)) = 0;
    mem<u32>(v2 + (228)) = 0;
    mem<u32>(v2 + (248)) = 0;
    mem<u32>(v2 + (268)) = 0;
    mem<u32>(v2 + (288)) = 0;
    mem<u32>(v2 + (308)) = 0;
    mem<u32>(v2 + (328)) = 0;
    mem<u32>(v2 + (348)) = 0;
    mem<u32>(v2 + (368)) = 0;
    mem<u32>(v2 + (388)) = 0;
    mem<u32>(v2 + (408)) = 0;
    mem<u32>(v2 + (428)) = 0;
    mem<u32>(v2 + (448)) = 0;
    mem<u32>(v2 + (468)) = 0;
    mem<u32>(v2 + (488)) = 0;
    mem<u32>(v2 + (508)) = 0;
    mem<u32>(v2 + (528)) = 0;
    mem<u32>(v2 + (548)) = 0;
    mem<u32>(v2 + (568)) = 0;
    mem<u32>(v2 + (588)) = 0;
    mem<u32>(v2 + (608)) = 0;
    v2 += 480;
    --v4;
  }
  while ( v4 );
  v5 = v1 + 80 * v3;
  v6 = 266 - v3;
  if ( v3 < 266 )
  {
    do
    {
      mem<u32>(v5 + 592) = 0;
      v5 += 80;
      --v6;
    }
    while ( v6 );
  }
  mem<u32>(v1 + 21872) = 0;
  return gc_memset(P(v1 + 21876), 0, 17024);
}

// 80115F7C b_life_check__Fi
s32 b_life_check(s32 a1) {
    s32 v1 = 0;

  v1 = 43896 * a1;
  if ( (mem<u16>(G<s32>(0x805ABDF8) + v1) & 1) != 0 )
    return (-mem<u32>(G<s32>(0x805ABDF8) + v1 + 336) & (u32)~mem<u32>(G<s32>(0x805ABDF8) + v1 + 336)) >> 31;
  else
    return 0;
}

// 80115FB8 b_format__FP11BTL_FIGHTER
s32 b_format(u8* a1) {
    s32 v2 = 0;
    s32 result = 0;

  at<u16>(a1, 528) = 100;
  at<u16>(a1, 530) = 100;
  at<u16>(a1, 532) = 100;
  at<u16>(a1, 534) = 100;
  at<u32>(a1, 536) = 0;
  at<u32>(a1, 540) = 0;
  at<u32>(a1, 544) = 0;
  at<u32>(a1, 548) = 0;
  at<u32>(a1, 580) = 0;
  at<u32>(a1, 56) = 0;
  at<u16>(a1, 42804) = 0;
  v2 = at<s16>(a1, 12);
  result = G<s32>(0x805ABDF8) + 589824;
  if ( v2 == mem<u32>(G<s32>(0x805ABDF8) + 614980) )
    result = b_operation_reset();
  at<u32>(a1, 576) = 0;
  return result;
}

// 8011603C b_em_footwork_type_set__FP11BTL_FIGHTERi
s32 b_em_footwork_type_set(u8* a1, s32 a2) {
    u8* v2 = nullptr;

  v2 = P(&a1[12 * a2 + 0x10000]);
  at<f32>(a1, 84) = mem<f32>((u32)(v2) - 4 * (5597));
  at<f32>(a1, 88) = mem<f32>((u32)(v2) - 4 * (5596));
  at<f32>(a1, 92) = mem<f32>((u32)(v2) - 4 * (5595));
  at<f32>(a1, 96) = mem<f32>((u32)(v2) - 4 * (5591));
  at<f32>(a1, 100) = mem<f32>((u32)(v2) - 4 * (5590));
  at<f32>(a1, 104) = mem<f32>((u32)(v2) - 4 * (5589));
  at<f32>(a1, 108) = mem<f32>((u32)(v2) - 4 * (5585));
  at<f32>(a1, 112) = mem<f32>((u32)(v2) - 4 * (5584));
  at<f32>(a1, 116) = mem<f32>((u32)(v2) - 4 * (5583));
  at<u16>(a1, 236) = P(a2);
  return (s32)a1;
}

// 80116098 b_enemy_add2__FP7task_stii
s32 b_enemy_add2(task_st* t, s32 a2, s32 a3) {
    s32 v3 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 result = 0;

  v3 = 0;
  v5 = G<s32>(0x805ABDF8);
  v6 = 7;
  do
  {
    v7 = (mem<u16>(v5) & 1) != 0 && mem<u32>(v5 + 336) > 0;
    if ( v7 && (s32)(mem<u32>(v5 + 280)) > v3 )
      v3 = mem<u32>(v5 + 280);
    v5 += 43896;
    --v6;
  }
  while ( v6 );
  ngplus_enemy_called(t->at<s32>(156));  // port: New Game+ enemies
  b_enemy_add(P(t), a2, a3);
  v8 = 43896 * a2;
  mem<u16>(G<s32>(0x805ABDF8) + 43896 * a2 + 4) = 1;
  mem<u16>(G<s32>(0x805ABDF8) + 43896 * a2 + 44) = 1;
  mem<u16>(G<s32>(0x805ABDF8) + 43896 * a2 + 46) = 0;
  v9 = G<s32>(0x805ABDF8) + 43896 * a2;
  result = mem<u32>(v9 + 280);
  if ( result < v3 + 1 )
  {
    mem<u32>(v9 + 280) = P(v3 + 1);
    result = G<s32>(0x805ABDF8) + v8;
    mem<u32>(result + 284) = P(mem<u32>(G<s32>(0x805ABDF8) + v8 + 280) + 20 * mem<u32>(G<s32>(0x805ABDF8) + v8 + 312));
    mem<u32>(result + 288) = P(mem<u32>(result + 284) + 20 * mem<u32>(result + 312));
    mem<u32>(result + 292) = P(mem<u32>(result + 288) + 20 * mem<u32>(result + 312));
    mem<u32>(result + 296) = P(mem<u32>(result + 292) + 20 * mem<u32>(result + 312));
    mem<u32>(result + 300) = P(mem<u32>(result + 296) + 20 * mem<u32>(result + 312));
    mem<u32>(result + 304) = P(mem<u32>(result + 300) + 20 * mem<u32>(result + 312));
    mem<u32>(result + 308) = P(mem<u32>(result + 304) + 20 * mem<u32>(result + 312));
  }
  return result;
}

// 80116218 b_enemy_add__FP7task_stii
s32 b_enemy_add(task_st* t, s32 a2, s32 a3) {
    s32 v6 = 0;
    s32 v7 = 0;
    f32* v8 = nullptr;
    f32* v9 = nullptr;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    f32* v13 = nullptr;
    u8* enemy_dat__Fi = nullptr;
    u32* v15 = nullptr;
    s32* v16 = nullptr;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    u32* v21 = nullptr;
    s32* v22 = nullptr;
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
    u32* v33 = nullptr;
    s32* v34 = nullptr;
    s32 v35 = 0;
    s32 v36 = 0;
    s32 v37 = 0;
    s32 v38 = 0;
    f64 v39 = 0;
    f64 v40 = 0;
    s32 v41 = 0;
    f32* v42 = nullptr;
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
    u32 v55 = 0;
    s32 v56 = 0;
    s32 v57 = 0;
    s32 v58 = 0;
    s32 result = 0;

  v6 = 43896 * a2;
  v7 = G<s32>(0x805ABDF8) + 43896 * a2;
  gc_memset(P(v7), 0, 43896);
  v8 = P((f32*)(G<s32>(0x805ABDF8) + v6 + 60));
  v9 = P((f32*)((char*)mem<u32>(gc<u8>(0x80335394) + 4 * (mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 16) - 1)) + 12 * a2 - 36));
  v10 = mem<f32>(v9);
  v11 = mem<f32>(v9 + (1));
  v12 = mem<f32>(v9 + (2));
  mem<f32>(v8) = mem<f32>(v9);
  mem<f32>(v8 + (1)) = v11;
  mem<f32>(v8 + (2)) = v12;
  v13 = P((f32*)(G<s32>(0x805ABDF8) + v6 + 72));
  mem<f32>(v13) = v10;
  mem<f32>(v13 + (1)) = v11;
  mem<f32>(v13 + (2)) = v12;
  enemy_dat__Fi = P(get_enemy_dat(a3));
  v15 = P((u32*)(v7 + 42820));
  v16 = P((s32*)(enemy_dat__Fi - 4));
  v17 = 29;
  do
  {
    v18 = mem<s32>(v16 + (1));
    v16 += 2;
    v19 = mem<s32>(v16);
    mem<u32>(v15 + (1)) = P(v18);
    v15 += 2;
    mem<u32>(v15) = P(v19);
    --v17;
  }
  while ( v17 );
  v20 = mem<u32>(enemy_dat__Fi + 236);
  v21 = P((u32*)(v7 + 43116));
  v22 = P((s32*)(enemy_dat__Fi + 292));
  mem<u32>(v7 + 43056) = P(mem<u32>(enemy_dat__Fi + 232));
  mem<u32>(v7 + 43060) = P(v20);
  v23 = mem<u32>(enemy_dat__Fi + 244);
  mem<u32>(v7 + 43064) = P(mem<u32>(enemy_dat__Fi + 240));
  mem<u32>(v7 + 43068) = P(v23);
  v24 = mem<u32>(enemy_dat__Fi + 252);
  mem<u32>(v7 + 43072) = P(mem<u32>(enemy_dat__Fi + 248));
  mem<u32>(v7 + 43076) = P(v24);
  v25 = mem<u32>(enemy_dat__Fi + 260);
  mem<u32>(v7 + 43080) = P(mem<u32>(enemy_dat__Fi + 256));
  mem<u32>(v7 + 43084) = P(v25);
  v26 = mem<u32>(enemy_dat__Fi + 268);
  mem<u32>(v7 + 43088) = P(mem<u32>(enemy_dat__Fi + 264));
  mem<u32>(v7 + 43092) = P(v26);
  v27 = mem<u32>(enemy_dat__Fi + 276);
  mem<u32>(v7 + 43096) = P(mem<u32>(enemy_dat__Fi + 272));
  mem<u32>(v7 + 43100) = P(v27);
  v28 = mem<u32>(enemy_dat__Fi + 284);
  mem<u32>(v7 + 43104) = P(mem<u32>(enemy_dat__Fi + 280));
  mem<u32>(v7 + 43108) = P(v28);
  v29 = mem<u32>(enemy_dat__Fi + 292);
  mem<u32>(v7 + 43112) = P(mem<u32>(enemy_dat__Fi + 288));
  mem<u32>(v7 + 43116) = P(v29);
  v30 = 13;
  do
  {
    v31 = mem<s32>(v22 + (1));
    v22 += 2;
    v32 = mem<s32>(v22);
    mem<u32>(v21 + (1)) = P(v31);
    v21 += 2;
    mem<u32>(v21) = P(v32);
    --v30;
  }
  while ( v30 );
  v33 = P((u32*)(v7 + 43220));
  v34 = P((s32*)(enemy_dat__Fi + 396));
  v35 = 60;
  do
  {
    v36 = mem<s32>(v34 + (1));
    v34 += 2;
    v37 = mem<s32>(v34);
    mem<u32>(v33 + (1)) = P(v36);
    v33 += 2;
    mem<u32>(v33) = P(v37);
    --v35;
  }
  while ( v35 );
  v38 = mem<u32>(enemy_dat__Fi + 184);
  v39 = 1.0f;
  v40 = 0.0f;
  v41 = v7 + 0x10000 + 12 * v38;
  mem<f32>(v7 + 84) = mem<f32>(v41 - 22388);
  v42 = P((f32*)((gc<u8>(0x8031D2F0) + 4 * (26 * a3))));
  mem<f32>(v7 + 88) = mem<f32>(v41 - 22384);
  mem<f32>(v7 + 92) = mem<f32>(v41 - 22380);
  mem<f32>(v7 + 96) = mem<f32>(v41 - 22364);
  mem<f32>(v7 + 100) = mem<f32>(v41 - 22360);
  mem<f32>(v7 + 104) = mem<f32>(v41 - 22356);
  mem<f32>(v7 + 108) = mem<f32>(v41 - 22340);
  mem<f32>(v7 + 112) = mem<f32>(v41 - 22336);
  mem<f32>(v7 + 116) = mem<f32>(v41 - 22332);
  mem<u16>(v7 + 236) = P(v38);
  mem<u16>(v7) = 9;
  mem<u16>(v7 + 2) = P(a3);
  mem<u16>(v7 + 4) = 0;
  mem<u16>(v7 + 12) = P(a2);
  mem<u16>(v7 + 148) = 0;
  mem<u16>(v7 + 150) = 0x4000;
  mem<f32>(v7 + 204) = mem<f32>(v42 + (17));
  mem<f32>(v7 + 208) = mem<f32>(v42 + (18));
  mem<f32>(v7 + 212) = mem<f32>(enemy_dat__Fi + 300);
  mem<f32>(v7 + 216) = v39;
  mem<f32>(v7 + 220) = v39;
  mem<f32>(v7 + 224) = v39;
  mem<f32>(v7 + 228) = mem<f32>(v42 + (19));
  mem<u16>(v7 + 234) = P(mem<u32>(enemy_dat__Fi + 296));
  mem<f32>(v7 + 120) = v40;
  mem<f32>(v7 + 124) = v40;
  mem<f32>(v7 + 128) = v40;
  mem<u16>(v7 + 240) = 256;
  mem<u16>(v7 + 244) = 256;
  mem<u16>(v7 + 248) = 257;
  mem<u32>(v7 + 324) = P(mem<u32>(enemy_dat__Fi));
  mem<u32>(v7 + 328) = P(mem<u32>(enemy_dat__Fi + 4));
  mem<u32>(v7 + 332) = P(mem<u32>(enemy_dat__Fi + 8));
  mem<u32>(v7 + 336) = P(mem<u32>(enemy_dat__Fi + 12));
  mem<u32>(v7 + 340) = P(mem<u32>(enemy_dat__Fi + 16));
  mem<u32>(v7 + 344) = P(mem<u32>(enemy_dat__Fi + 20));
  mem<u32>(v7 + 348) = P(mem<u32>(enemy_dat__Fi + 24));
  mem<u32>(v7 + 352) = P(mem<u32>(enemy_dat__Fi + 28));
  mem<u32>(v7 + 356) = P(mem<u32>(enemy_dat__Fi + 32));
  mem<u32>(v7 + 360) = P(mem<u32>(enemy_dat__Fi + 36));
  mem<u32>(v7 + 364) = P(mem<u32>(enemy_dat__Fi + 40));
  mem<u32>(v7 + 368) = P(mem<u32>(enemy_dat__Fi + 44));
  mem<u32>(v7 + 372) = P(mem<u32>(enemy_dat__Fi + 48));
  mem<u32>(v7 + 376) = P(mem<u32>(enemy_dat__Fi + 52));
  mem<u32>(v7 + 380) = P(mem<u32>(enemy_dat__Fi + 56));
  mem<u32>(v7 + 384) = P(mem<u32>(enemy_dat__Fi + 60));
  mem<u32>(v7 + 388) = P(mem<u32>(enemy_dat__Fi + 64));
  mem<u32>(v7 + 392) = P(mem<u32>(enemy_dat__Fi + 68));
  mem<u32>(v7 + 396) = P(mem<u32>(enemy_dat__Fi + 72));
  mem<u32>(v7 + 400) = P(mem<u32>(enemy_dat__Fi + 76));
  mem<u32>(v7 + 404) = P(mem<u32>(enemy_dat__Fi + 80));
  mem<u32>(v7 + 408) = P(mem<u32>(enemy_dat__Fi + 84));
  mem<u32>(v7 + 412) = P(mem<u32>(enemy_dat__Fi + 88));
  v43 = mem<u32>(enemy_dat__Fi + 96);
  mem<u32>(v7 + 416) = P(mem<u32>(enemy_dat__Fi + 92));
  mem<u32>(v7 + 420) = P(v43);
  v44 = mem<u32>(enemy_dat__Fi + 104);
  mem<u32>(v7 + 424) = P(mem<u32>(enemy_dat__Fi + 100));
  mem<u32>(v7 + 428) = P(v44);
  v45 = mem<u32>(enemy_dat__Fi + 112);
  mem<u32>(v7 + 432) = P(mem<u32>(enemy_dat__Fi + 108));
  mem<u32>(v7 + 436) = P(v45);
  mem<u32>(v7 + 440) = P(mem<u32>(enemy_dat__Fi + 116));
  v46 = mem<u32>(enemy_dat__Fi + 124);
  mem<u32>(v7 + 444) = P(mem<u32>(enemy_dat__Fi + 120));
  mem<u32>(v7 + 448) = P(v46);
  v47 = mem<u32>(enemy_dat__Fi + 132);
  mem<u32>(v7 + 452) = P(mem<u32>(enemy_dat__Fi + 128));
  mem<u32>(v7 + 456) = P(v47);
  v48 = mem<u32>(enemy_dat__Fi + 140);
  mem<u32>(v7 + 460) = P(mem<u32>(enemy_dat__Fi + 136));
  mem<u32>(v7 + 464) = P(v48);
  v49 = mem<u32>(enemy_dat__Fi + 148);
  mem<u32>(v7 + 468) = P(mem<u32>(enemy_dat__Fi + 144));
  mem<u32>(v7 + 472) = P(v49);
  v50 = mem<u32>(enemy_dat__Fi + 156);
  mem<u32>(v7 + 476) = P(mem<u32>(enemy_dat__Fi + 152));
  mem<u32>(v7 + 480) = P(v50);
  v51 = mem<u32>(enemy_dat__Fi + 164);
  mem<u32>(v7 + 484) = P(mem<u32>(enemy_dat__Fi + 160));
  mem<u32>(v7 + 488) = P(v51);
  mem<u32>(v7 + 492) = P(mem<u32>(enemy_dat__Fi + 168));
  mem<u32>(v7 + 496) = P(mem<u32>(enemy_dat__Fi + 172));
  mem<u32>(v7 + 500) = P(mem<u32>(enemy_dat__Fi + 176));
  mem<u32>(v7 + 504) = P(mem<u32>(enemy_dat__Fi + 180));
  mem<u32>(v7 + 508) = P(mem<u32>(enemy_dat__Fi + 188));
  mem<u16>(v7 + 512) = -1;
  mem<u16>(v7 + 514) = -1;
  mem<u16>(v7 + 516) = -1;
  mem<u16>(v7 + 518) = -1;
  mem<u16>(v7 + 520) = -1;
  mem<u16>(v7 + 522) = -1;
  mem<u16>(v7 + 528) = 100;
  mem<u16>(v7 + 530) = 100;
  mem<u16>(v7 + 532) = 100;
  mem<u16>(v7 + 534) = 100;
  mem<u32>(v7 + 536) = 0;
  mem<u32>(v7 + 540) = 0;
  mem<u32>(v7 + 544) = 0;
  mem<u32>(v7 + 548) = 0;
  mem<u32>(v7 + 580) = 0;
  mem<u32>(v7 + 56) = 0;
  mem<u16>(v7 + 42804) = 0;
  if ( mem<s16>(v7 + 12) == mem<u32>(G<s32>(0x805ABDF8) + 614980) )
    b_operation_reset();
  mem<u32>(v7 + 576) = 0;
  v52 = mem<u32>(enemy_dat__Fi + 284);
  if ( (v52 & 4) != 0 )
  {
    v52 &= 0xFFFFFFED;
  }
  else if ( (v52 & 2) != 0 )
  {
    v52 &= ~0x10u;
  }
  if ( (v52 & 0x80) != 0 )
  {
    v52 &= 0xFFFFFCFF;
  }
  else if ( (v52 & 0x100) != 0 )
  {
    v52 &= ~0x200u;
  }
  mem<u32>(v7 + 552) = P(v52);
  mem<u32>(v7 + 568) = P(mem<u32>(enemy_dat__Fi + 288));
  mem<u32>(v7 + 572) = P(mem<u32>(enemy_dat__Fi + 292));
  if ( (mem<u32>(v7 + 552) & 4) != 0 )
    mem<u32>(v7 + 556) = 8;
  if ( (mem<u32>(v7 + 552) & 2) != 0 )
    mem<u32>(v7 + 560) = 8;
  if ( (mem<u32>(v7 + 552) & 0x10) != 0 )
    mem<u32>(v7 + 564) = 8;
  mem<u32>(v7 + 43824) = P(mem<u32>(gc<u8>(0x8031D300) + 4 * (26 * mem<s16>(v7 + 2))));
  mem<u32>(v7 + 43828) = P(mem<u32>(gc<u8>(0x8031D300) + 4 * (26 * mem<s16>(v7 + 2) + 1)));
  mem<u32>(v7 + 43832) = P(mem<u32>(gc<u8>(0x8031D300) + 4 * (26 * mem<s16>(v7 + 2) + 2)));
  mem<u32>(v7 + 43836) = P(mem<u32>(gc<u8>(0x8031D300) + 4 * (26 * mem<s16>(v7 + 2) + 3)));
  mem<u32>(v7 + 43840) = P(mem<u32>(gc<u8>(0x8031D300) + 4 * (26 * mem<s16>(v7 + 2) + 4)));
  mem<u32>(v7 + 43844) = P(mem<u32>(gc<u8>(0x8031D300) + 4 * (26 * mem<s16>(v7 + 2) + 5)));
  mem<u32>(v7 + 43848) = P(mem<u32>(gc<u8>(0x8031D300) + 4 * (26 * mem<s16>(v7 + 2) + 6)));
  mem<u32>(v7 + 43852) = P(mem<u32>(gc<u8>(0x8031D300) + 4 * (26 * mem<s16>(v7 + 2) + 7)));
  mem<u16>(v7 + 43878) = P(mem<s16>(gc<u8>(0x8031D340) + 2 * (52 * mem<s16>(v7 + 2))));
  mem<u16>(v7 + 43880) = P(mem<s16>(gc<u8>(0x8031D340) + 2 * (52 * mem<s16>(v7 + 2) + 1)));
  mem<u16>(v7 + 43882) = P(mem<s16>(gc<u8>(0x8031D340) + 2 * (52 * mem<s16>(v7 + 2) + 2)));
  mem<u16>(v7 + 43884) = P(mem<s16>(gc<u8>(0x8031D340) + 2 * (52 * mem<s16>(v7 + 2) + 3)));
  mem<u16>(v7 + 43886) = P(mem<s16>(gc<u8>(0x8031D340) + 2 * (52 * mem<s16>(v7 + 2) + 4)));
  mem<u16>(v7 + 43888) = P(mem<s16>(gc<u8>(0x8031D340) + 2 * (52 * mem<s16>(v7 + 2) + 5)));
  mem<u16>(v7 + 43890) = P(mem<s16>(gc<u8>(0x8031D340) + 2 * (52 * mem<s16>(v7 + 2) + 6)));
  mem<u16>(v7 + 43892) = P(mem<s16>(gc<u8>(0x8031D340) + 2 * (52 * mem<s16>(v7 + 2) + 7)));
  mem<u16>(v7 + 43856) = 100;
  mem<u16>(v7 + 43858) = 100;
  mem<u16>(v7 + 43860) = 100;
  mem<u32>(v7 + 588) = 0;
  mem<u32>(v7 + 42820) = 1;
  mem<u32>(v7 + 43704) = P(mem<u32>(v7 + 412));
  v53 = 101 - b_get_speed(P((u8*)v7)) / 2;
  if ( (mem<u32>(v7 + 552) & 2) != 0 )
    v53 *= 2;
  if ( mem<u16>(v7 + 2) == 117 )
    v53 *= 2;
  mem<u32>(v7 + 312) = P(v53);
  v54 = mem<u32>(v7 + 312);
  v55 = game_rand();
  mem<u32>(v7 + 280) = P(20 * v54 * mem<s32>(gc<u8>(0x80327A6C) + 4 * (rol32((v55 << 29) - (v55 >> 31), 3) + (v55 >> 31))) / 100 + 7);
  mem<u32>(v7 + 284) = P(mem<u32>(v7 + 280) + 20 * mem<u32>(v7 + 312));
  mem<u32>(v7 + 288) = P(mem<u32>(v7 + 284) + 20 * mem<u32>(v7 + 312));
  mem<u32>(v7 + 292) = P(mem<u32>(v7 + 288) + 20 * mem<u32>(v7 + 312));
  mem<u32>(v7 + 296) = P(mem<u32>(v7 + 292) + 20 * mem<u32>(v7 + 312));
  mem<u32>(v7 + 300) = P(mem<u32>(v7 + 296) + 20 * mem<u32>(v7 + 312));
  mem<u32>(v7 + 304) = P(mem<u32>(v7 + 300) + 20 * mem<u32>(v7 + 312));
  mem<u32>(v7 + 308) = P(mem<u32>(v7 + 304) + 20 * mem<u32>(v7 + 312));
  v56 = mem<s8>(mem<u32>(G<s32>(0x805ABDF8) + 614548) + 16);
  if ( v56 == 3 )
  {
    v57 = mem<s32>(gc<u8>(0x80327A50) + 4 * (a2 - 3));
  }
  else if ( v56 < 3 || v56 >= 5 )
  {
    v57 = set_loword(v57, a2 - 3);
  }
  else
  {
    v57 = mem<s32>(gc<u8>(0x80327A50) + 4 * (a2));
  }
  mem<u16>(v7 + 316) = P(v57 + 7);
  v58 = mem<s16>((u32)((gc<u8>(0x8031D2F0))) + 2 * (52 * mem<s16>(v7 + 2) + 28));
  if ( v58 == -1 )
  {
    if ( (mem<u32>(G<s32>(0x805ABDF8) + 614544) & 0x10000000) != 0 )
      v58 = set_loword(v58, v57 + 155);
    else
      v58 = set_loword(v58, v57 + 159);
  }
  mem<u16>(v7 + 318) = P(v58);
  mem<u32>(v7 + 320) = 1;
  if ( mem<s16>(v7 + 318) > 162 )
    mem<u32>(v7 + 320) = 0;
  mem<u32>(v7 + 42612) = P(v7 + 156);
  mem<u32>(v7 + 42768) = P(G<s32>(0x805ABDF8) + 49728 * a2 + 617024);
  mem<u32>(v7 + 42772) = P(G<s32>(0x805ABDF8) + 51200 * a2 + 965120);
  mem<u16>(v7 + 42784) = P(mem<u16>(v7 + 2) + 16);
  mem<u16>(v7 + 42788) = -1;
  mem<u16>(v7 + 42790) = -1;
  mem<u16>(v7 + 42792) = -1;
  mem<u16>(v7 + 42794) = -1;
  ngplus_enemy_setup((u32)v7);  // port: New Game+ enemies
  difficulty_enemy_setup((u32)v7);  // port: difficulty
  b_make_enemy_task(mem<s16>(v7 + 12), a3, P(t));
  result = mem<u32>(G<s32>(0x805ABDF8) + 614696);
  mem<u32>(G<s32>(0x805ABDF8) + 614696) = P(result + 1);
  return result;
}

// 80116B2C b_get_em_num__Fii
s32 b_get_em_num(s32 a1, s32 a2) {
  if ( a1 == 3 )
    return mem<s32>(gc<u8>(0x80327A50) + 4 * (a2));
  if ( a1 >= 3 && a1 < 5 )
    return mem<s32>(gc<u8>(0x80327A5C) + 4 * (a2));
  return a2;
}

// 80116B74 b_enemy_entry__FP7task_st
void b_enemy_entry(task_st* t) {
    s32 v1 = 0;
    s32 i = 0;
    s32 v4 = 0;
    s32 result = 0;

  v1 = 0;
  for ( i = 0; ; ++i )
  {
    result = mem<u32>(G<s32>(0x805ABDF8) + 614548);
    if ( i >= mem<s8>(result + 16) )
      break;
    v4 = mem<s16>(result + v1 + 20);
    if ( v4 >= 0 )
      b_enemy_add(P(t), i + 3, v4);
    v1 += 2;
  }
  return;
}

// 80116BF8 b_fighter_to_player__Fii
s32 b_fighter_to_player(s32 a1, s32 a2) {
  return P(std::memcpy(P(G<s32>(0x805ABDF8) + 43896 * a2 + 307272), P(G<s32>(0x805ABDF8) + 43896 * a1), 0xAB78));
}

// 80116C3C __as__11BTL_FIGHTERFRC11BTL_FIGHTER
s32 _as__11BTL_FIGHTERFRC11BTL_FIGHTER(s32 result, s32 a2) {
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
    u32* v15 = nullptr;
    s32* v16 = nullptr;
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
    u32* v27 = nullptr;
    s32* v28 = nullptr;
    s32 v29 = 0;
    s32 v30 = 0;
    s32 v31 = 0;
    s32 v32 = 0;
    u32* v33 = nullptr;
    s32* v34 = nullptr;
    s32 v35 = 0;
    s32 v36 = 0;
    s32 v37 = 0;
    u32* v38 = nullptr;
    s32* v39 = nullptr;
    s32 v40 = 0;
    s32 v41 = 0;
    s32 v42 = 0;
    u32* v43 = nullptr;
    s32* v44 = nullptr;
    s32 v45 = 0;
    s32 v46 = 0;
    s32 v47 = 0;
    u32* v48 = nullptr;
    s32* v49 = nullptr;
    s32 v50 = 0;
    s32 v51 = 0;
    s32 v52 = 0;
    s32* v53 = nullptr;
    u32* v54 = nullptr;
    s32 v55 = 0;
    s32 v56 = 0;
    s32 v57 = 0;
    s32 v58 = 0;
    u32* v59 = nullptr;
    s32* v60 = nullptr;
    s32 v61 = 0;
    s32 v62 = 0;
    s32 v63 = 0;
    s32 v64 = 0;
    s32 v65 = 0;
    s32 v66 = 0;

  mem<u16>(result) = mem<u16>(a2);
  mem<u16>(result + 2) = P(mem<u16>(a2 + 2));
  mem<u16>(result + 4) = P(mem<u16>(a2 + 4));
  mem<u16>(result + 6) = P(mem<u16>(a2 + 6));
  mem<u16>(result + 8) = P(mem<u16>(a2 + 8));
  mem<u16>(result + 10) = P(mem<u16>(a2 + 10));
  mem<u16>(result + 12) = P(mem<u16>(a2 + 12));
  mem<u16>(result + 14) = P(mem<u16>(a2 + 14));
  mem<u32>(result + 16) = P(mem<u32>(a2 + 16));
  mem<u32>(result + 20) = P(mem<u32>(a2 + 20));
  mem<u32>(result + 24) = P(mem<u32>(a2 + 24));
  mem<u32>(result + 28) = P(mem<u32>(a2 + 28));
  mem<u32>(result + 32) = P(mem<u32>(a2 + 32));
  mem<u32>(result + 36) = P(mem<u32>(a2 + 36));
  mem<u32>(result + 40) = P(mem<u32>(a2 + 40));
  mem<u16>(result + 44) = P(mem<u16>(a2 + 44));
  mem<u16>(result + 46) = P(mem<u16>(a2 + 46));
  mem<u32>(result + 48) = P(mem<u32>(a2 + 48));
  mem<u32>(result + 52) = P(mem<u32>(a2 + 52));
  mem<u32>(result + 56) = P(mem<u32>(a2 + 56));
  v2 = mem<u32>(a2 + 64);
  mem<u32>(result + 60) = P(mem<u32>(a2 + 60));
  mem<u32>(result + 64) = P(v2);
  mem<u32>(result + 68) = P(mem<u32>(a2 + 68));
  v3 = mem<u32>(a2 + 76);
  mem<u32>(result + 72) = P(mem<u32>(a2 + 72));
  mem<u32>(result + 76) = P(v3);
  mem<u32>(result + 80) = P(mem<u32>(a2 + 80));
  v4 = mem<u32>(a2 + 88);
  mem<u32>(result + 84) = P(mem<u32>(a2 + 84));
  mem<u32>(result + 88) = P(v4);
  mem<u32>(result + 92) = P(mem<u32>(a2 + 92));
  v5 = mem<u32>(a2 + 100);
  mem<u32>(result + 96) = P(mem<u32>(a2 + 96));
  mem<u32>(result + 100) = P(v5);
  mem<u32>(result + 104) = P(mem<u32>(a2 + 104));
  v6 = mem<u32>(a2 + 112);
  mem<u32>(result + 108) = P(mem<u32>(a2 + 108));
  mem<u32>(result + 112) = P(v6);
  mem<u32>(result + 116) = P(mem<u32>(a2 + 116));
  v7 = mem<u32>(a2 + 124);
  mem<u32>(result + 120) = P(mem<u32>(a2 + 120));
  mem<u32>(result + 124) = P(v7);
  mem<u32>(result + 128) = P(mem<u32>(a2 + 128));
  v8 = mem<u32>(a2 + 136);
  mem<u32>(result + 132) = P(mem<u32>(a2 + 132));
  mem<u32>(result + 136) = P(v8);
  mem<u32>(result + 140) = P(mem<u32>(a2 + 140));
  mem<u32>(result + 144) = P(mem<u32>(a2 + 144));
  mem<u16>(result + 148) = P(mem<u16>(a2 + 148));
  mem<u16>(result + 150) = P(mem<u16>(a2 + 150));
  mem<u16>(result + 152) = P(mem<u16>(a2 + 152));
  v9 = mem<u32>(a2 + 160);
  mem<u32>(result + 156) = P(mem<u32>(a2 + 156));
  mem<u32>(result + 160) = P(v9);
  v10 = mem<u32>(a2 + 168);
  mem<u32>(result + 164) = P(mem<u32>(a2 + 164));
  mem<u32>(result + 168) = P(v10);
  v11 = mem<u32>(a2 + 176);
  mem<u32>(result + 172) = P(mem<u32>(a2 + 172));
  mem<u32>(result + 176) = P(v11);
  v12 = mem<u32>(a2 + 184);
  mem<u32>(result + 180) = P(mem<u32>(a2 + 180));
  mem<u32>(result + 184) = P(v12);
  v13 = mem<u32>(a2 + 192);
  mem<u32>(result + 188) = P(mem<u32>(a2 + 188));
  mem<u32>(result + 192) = P(v13);
  v14 = mem<u32>(a2 + 200);
  mem<u32>(result + 196) = P(mem<u32>(a2 + 196));
  mem<u32>(result + 200) = P(v14);
  v15 = P((u32*)(result + 320));
  v16 = P((s32*)(a2 + 320));
  mem<f32>(result + 204) = mem<f32>(a2 + 204);
  mem<f32>(result + 208) = mem<f32>(a2 + 208);
  mem<f32>(result + 212) = mem<f32>(a2 + 212);
  v17 = mem<u32>(a2 + 220);
  mem<u32>(result + 216) = P(mem<u32>(a2 + 216));
  mem<u32>(result + 220) = P(v17);
  mem<u32>(result + 224) = P(mem<u32>(a2 + 224));
  mem<f32>(result + 228) = mem<f32>(a2 + 228);
  mem<u16>(result + 232) = P(mem<u16>(a2 + 232));
  mem<u16>(result + 234) = P(mem<u16>(a2 + 234));
  mem<u16>(result + 236) = P(mem<u16>(a2 + 236));
  mem<u16>(result + 238) = P(mem<u16>(a2 + 238));
  mem<u32>(result + 240) = P(mem<u32>(a2 + 240));
  mem<u32>(result + 244) = P(mem<u32>(a2 + 244));
  mem<u32>(result + 248) = P(mem<u32>(a2 + 248));
  mem<u32>(result + 252) = P(mem<u32>(a2 + 252));
  v18 = mem<u32>(a2 + 260);
  mem<u32>(result + 256) = P(mem<u32>(a2 + 256));
  mem<u32>(result + 260) = P(v18);
  v19 = mem<u32>(a2 + 268);
  mem<u32>(result + 264) = P(mem<u32>(a2 + 264));
  mem<u32>(result + 268) = P(v19);
  mem<u32>(result + 272) = P(mem<u32>(a2 + 272));
  mem<u32>(result + 276) = P(mem<u32>(a2 + 276));
  v20 = mem<u32>(a2 + 284);
  mem<u32>(result + 280) = P(mem<u32>(a2 + 280));
  mem<u32>(result + 284) = P(v20);
  v21 = mem<u32>(a2 + 292);
  mem<u32>(result + 288) = P(mem<u32>(a2 + 288));
  mem<u32>(result + 292) = P(v21);
  v22 = mem<u32>(a2 + 300);
  mem<u32>(result + 296) = P(mem<u32>(a2 + 296));
  mem<u32>(result + 300) = P(v22);
  v23 = mem<u32>(a2 + 308);
  mem<u32>(result + 304) = P(mem<u32>(a2 + 304));
  mem<u32>(result + 308) = P(v23);
  mem<u32>(result + 312) = P(mem<u32>(a2 + 312));
  mem<u16>(result + 316) = P(mem<u16>(a2 + 316));
  mem<u16>(result + 318) = P(mem<u16>(a2 + 318));
  mem<u32>(result + 320) = P(mem<u32>(a2 + 320));
  v24 = 23;
  do
  {
    v25 = mem<s32>(v16 + (1));
    v16 += 2;
    v26 = mem<s32>(v16);
    mem<u32>(v15 + (1)) = P(v25);
    v15 += 2;
    mem<u32>(v15) = P(v26);
    --v24;
  }
  while ( v24 );
  v27 = P((u32*)(result + 588));
  v28 = P((s32*)(a2 + 588));
  mem<u32>(result + 508) = P(mem<u32>(a2 + 508));
  mem<u32>(result + 512) = P(mem<u32>(a2 + 512));
  v29 = mem<u32>(a2 + 520);
  mem<u32>(result + 516) = P(mem<u32>(a2 + 516));
  mem<u32>(result + 520) = P(v29);
  mem<u16>(result + 524) = P(mem<u16>(a2 + 524));
  mem<u16>(result + 526) = P(mem<u16>(a2 + 526));
  mem<u16>(result + 528) = P(mem<u16>(a2 + 528));
  mem<u16>(result + 530) = P(mem<u16>(a2 + 530));
  mem<u16>(result + 532) = P(mem<u16>(a2 + 532));
  mem<u16>(result + 534) = P(mem<u16>(a2 + 534));
  mem<u32>(result + 536) = P(mem<u32>(a2 + 536));
  mem<u32>(result + 540) = P(mem<u32>(a2 + 540));
  mem<u32>(result + 544) = P(mem<u32>(a2 + 544));
  mem<u32>(result + 548) = P(mem<u32>(a2 + 548));
  mem<u32>(result + 552) = P(mem<u32>(a2 + 552));
  mem<u32>(result + 556) = P(mem<u32>(a2 + 556));
  mem<u32>(result + 560) = P(mem<u32>(a2 + 560));
  mem<u32>(result + 564) = P(mem<u32>(a2 + 564));
  mem<u32>(result + 568) = P(mem<u32>(a2 + 568));
  mem<u32>(result + 572) = P(mem<u32>(a2 + 572));
  mem<u32>(result + 576) = P(mem<u32>(a2 + 576));
  mem<u32>(result + 580) = P(mem<u32>(a2 + 580));
  mem<u32>(result + 584) = P(mem<u32>(a2 + 584));
  mem<u32>(result + 588) = P(mem<u32>(a2 + 588));
  v30 = 2660;
  do
  {
    v31 = mem<s32>(v28 + (1));
    v28 += 2;
    v32 = mem<s32>(v28);
    mem<u32>(v27 + (1)) = P(v31);
    v27 += 2;
    mem<u32>(v27) = P(v32);
    --v30;
  }
  while ( v30 );
  v33 = P((u32*)(result + 21872));
  v34 = P((s32*)(a2 + 21872));
  mem<u32>(result + 21872) = P(mem<u32>(a2 + 21872));
  v35 = 2128;
  do
  {
    v36 = mem<s32>(v34 + (1));
    v34 += 2;
    v37 = mem<s32>(v34);
    mem<u32>(v33 + (1)) = P(v36);
    v33 += 2;
    mem<u32>(v33) = P(v37);
    --v35;
  }
  while ( v35 );
  v38 = P((u32*)(result + 38896));
  v39 = P((s32*)(a2 + 38896));
  v40 = 399;
  do
  {
    v41 = mem<s32>(v39 + (1));
    v39 += 2;
    v42 = mem<s32>(v39);
    mem<u32>(v38 + (1)) = P(v41);
    v38 += 2;
    mem<u32>(v38) = P(v42);
    --v40;
  }
  while ( v40 );
  v43 = P((u32*)(result + 42088));
  v44 = P((s32*)(a2 + 42088));
  v45 = 15;
  do
  {
    v46 = mem<s32>(v44 + (1));
    v44 += 2;
    v47 = mem<s32>(v44);
    mem<u32>(v43 + (1)) = P(v46);
    v43 += 2;
    mem<u32>(v43) = P(v47);
    --v45;
  }
  while ( v45 );
  v48 = P((u32*)(result + 42208));
  v49 = P((s32*)(a2 + 42208));
  v50 = 48;
  do
  {
    v51 = mem<s32>(v49 + (1));
    v49 += 2;
    v52 = mem<s32>(v49);
    mem<u32>(v48 + (1)) = P(v51);
    v48 += 2;
    mem<u32>(v48) = P(v52);
    --v50;
  }
  while ( v50 );
  v53 = P((s32*)(a2 + 42596));
  v54 = P((u32*)(result + 42596));
  mem<u32>(result + 42596) = P(mem<u32>(a2 + 42596));
  v55 = 23;
  do
  {
    v56 = mem<s32>(v53 + (1));
    v53 += 2;
    v57 = mem<s32>(v53);
    mem<u32>(v54 + (1)) = P(v56);
    v54 += 2;
    mem<u32>(v54) = P(v57);
    --v55;
  }
  while ( v55 );
  v58 = a2 + 0x10000;
  mem<u32>(v54 + (1)) = P(mem<s32>(v53 + (1)));
  v59 = P((u32*)(result + 42820));
  v60 = P((s32*)(a2 + 42820));
  v61 = mem<u32>(a2 + 42788);
  v62 = mem<u32>(a2 + 42792);
  mem<u32>(result + 42788) = P(v61);
  mem<u32>(result + 42792) = P(v62);
  mem<u32>(result + 42796) = P(mem<u32>(v58 - 22740));
  mem<u16>(result + 42800) = P(mem<u16>(v58 - 22736));
  mem<u16>(result + 42802) = P(mem<u16>(v58 - 22734));
  mem<u16>(result + 42804) = P(mem<u16>(v58 - 22732));
  mem<u16>(result + 42806) = P(mem<u16>(v58 - 22730));
  v63 = mem<u32>(v58 - 22724);
  mem<u32>(result + 42808) = P(mem<u32>(v58 - 22728));
  mem<u32>(result + 42812) = P(v63);
  mem<u16>(result + 42816) = P(mem<u16>(v58 - 22720));
  mem<u16>(result + 42818) = P(mem<u16>(v58 - 22718));
  mem<u32>(result + 42820) = P(mem<u32>(v58 - 22716));
  v64 = 134;
  do
  {
    v65 = mem<s32>(v60 + (1));
    v60 += 2;
    v66 = mem<s32>(v60);
    mem<u32>(v59 + (1)) = P(v65);
    v59 += 2;
    mem<u32>(v59) = P(v66);
    --v64;
  }
  while ( v64 );
  return result;
}

// 8011718C b_player_to_fighter__Fii
s32 b_player_to_fighter(s32 a1, s32 a2) {
    s32 v4 = 0;
    f32* v5 = nullptr;
    f32* v6 = nullptr;
    f64 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f32* v10 = nullptr;
    s32 result = 0;

  v4 = 43896 * a1;
  std::memcpy(P(G<s32>(0x805ABDF8) + 43896 * a1), P(G<s32>(0x805ABDF8) + 43896 * a2 + 307272), 0xAB78);
  v5 = P((f32*)(G<s32>(0x805ABDF8) + v4 + 60));
  v6 = P(((u32)(mem<u32>(gc<u8>(0x80335310) + 4 * (mem<u32>(G<s32>(0x805ABDF8) + 614704) - 1))) + 4 * (3 * a1)));
  v7 = mem<f32>(v6);
  v8 = mem<f32>(v6 + (1));
  v9 = mem<f32>(v6 + (2));
  mem<f32>(v5) = mem<f32>(v6);
  mem<f32>(v5 + (1)) = v8;
  mem<f32>(v5 + (2)) = v9;
  v10 = P((f32*)(G<s32>(0x805ABDF8) + v4 + 72));
  mem<f32>(v10) = v7;
  mem<f32>(v10 + (1)) = v8;
  mem<f32>(v10 + (2)) = v9;
  mem<u32>(G<s32>(0x805ABDF8) + 0x10000 + v4 - 22924) = P(G<s32>(0x805ABDF8) + v4 + 156);
  mem<u32>(G<s32>(0x805ABDF8) + 0x10000 + v4 - 22768) = P(G<s32>(0x805ABDF8) + 49728 * a1 + 617024);
  mem<u32>(G<s32>(0x805ABDF8) + 0x10000 + v4 - 22764) = P(G<s32>(0x805ABDF8) + 51200 * a1 + 965120);
  mem<u16>(G<s32>(0x805ABDF8) + 0x10000 + v4 - 22752) = P(a2);
  mem<u16>(G<s32>(0x805ABDF8) + 0x10000 + v4 - 22750) = P(mem<u32>((u32)((gc<u8>(0x80345508))) + 4 * (11 * mem<u32>(G<s32>(0x805ABDF8) + v4 + 508) + 1)));
  mem<u32>(G<s32>(0x805ABDF8) + 0x10000 + v4 - 22760) = P(G<s32>(0x805ABDF8) + (a1 << 17) + 1528320);
  mem<u32>(G<s32>(0x805ABDF8) + 0x10000 + v4 - 22756) = P(G<s32>(0x805ABDF8) + ((2 * a1 + 1) << 16) + 1528320);
  mem<u16>(G<s32>(0x805ABDF8) + 0x10000 + v4 - 22748) = -1;
  mem<u16>(G<s32>(0x805ABDF8) + 0x10000 + v4 - 22746) = -1;
  mem<u16>(G<s32>(0x805ABDF8) + 0x10000 + v4 - 22744) = -1;
  mem<u16>(G<s32>(0x805ABDF8) + 0x10000 + v4 - 22742) = -1;
  mem<u16>(G<s32>(0x805ABDF8) + v4 + 12) = P(a1);
  result = G<s32>(0x805ABDF8) + 589824 + 4 * a2;
  mem<u32>(result + 27168) = 1;
  return result;
}

// 801173A0 b_player_entry__FP7task_st
void b_player_entry(task_st* t) {
    s32 result = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    s32* v6 = nullptr;
    s32 i = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    f32* v10 = nullptr;
    s32* v11 = nullptr;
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
    u32 v30 = 0;
    s32 v31 = 0;
    s32 v34 = 0;
    s32 v35 = 0;
    s32 v36 = 0;

  result = (s32)(gc<u8>(0x80320000));
  v4 = 0.0f;
  v5 = 1.0f;
  v6 = P(&g_frameCount);
  for ( i = 0; i < mem<u8>(gc<u8>(0x804A3294)); ++i )
  {
    v8 = mem<s8>(reinterpret_cast<u8*>(v6) + 4661);
    v9 = G<s32>(0x805ABDF8) + 43896 * v8 + 307272;
    gc_memset(P(v9), 0, 43896);
    mem<u16>(v9) = 5;
    mem<u16>(v9 + 2) = P(v8);
    mem<u16>(v9 + 4) = 0;
    v10 = P((f32*)((char*)(gc<u8>(0x8032B8FC)) + 108 * v8));
    mem<u16>(v9 + 12) = P(i);
    v11 = P(&(&g_frameCount)[53 * v8]);
    mem<f32>(v9 + 84) = mem<f32>(v10 + (1));
    mem<f32>(v9 + 88) = mem<f32>(v10 + (2));
    mem<f32>(v9 + 92) = mem<f32>(v10 + (3));
    mem<f32>(v9 + 96) = mem<f32>(v10 + (4));
    mem<f32>(v9 + 100) = mem<f32>(v10 + (5));
    mem<f32>(v9 + 104) = mem<f32>(v10 + (6));
    mem<f32>(v9 + 108) = mem<f32>(v10 + (7));
    mem<f32>(v9 + 112) = mem<f32>(v10 + (8));
    mem<f32>(v9 + 116) = mem<f32>(v10 + (9));
    mem<f32>(v9 + 120) = v4;
    mem<f32>(v9 + 124) = v4;
    mem<f32>(v9 + 128) = v4;
    mem<u16>(v9 + 148) = 0;
    mem<u16>(v9 + 150) = -16384;
    mem<f32>(v9 + 204) = mem<f32>(v10);
    mem<f32>(v9 + 208) = mem<f32>(v10 + (13));
    mem<f32>(v9 + 212) = v5;
    mem<f32>(v9 + 216) = v5;
    mem<f32>(v9 + 220) = v5;
    mem<f32>(v9 + 224) = v5;
    mem<f32>(v9 + 228) = mem<f32>(v10 + (14));
    mem<u16>(v9 + 236) = P(mem<u16>(reinterpret_cast<u8*>(v11) + 3348));
    mem<u16>(v9 + 240) = 2;
    mem<u16>(v9 + 244) = 2;
    mem<u16>(v9 + 248) = 3;
    mem<u32>(v9 + 324) = P(mem<s32>(v11 + (786)));
    mem<u32>(v9 + 328) = P(mem<s32>(v11 + (787)));
    mem<u32>(v9 + 332) = P(mem<s32>(v11 + (788)));
    mem<u32>(v9 + 336) = P(mem<s32>(v11 + (789)));
    mem<u32>(v9 + 340) = P(mem<s32>(v11 + (790)));
    mem<u32>(v9 + 344) = P(mem<s32>(v11 + (791)));
    mem<u32>(v9 + 348) = P(mem<s32>(v11 + (792)));
    mem<u32>(v9 + 352) = P(mem<s32>(v11 + (793)));
    mem<u32>(v9 + 356) = P(mem<s32>(v11 + (794)));
    mem<u32>(v9 + 360) = P(mem<s32>(v11 + (795)));
    mem<u32>(v9 + 364) = P(mem<s32>(v11 + (796)));
    mem<u32>(v9 + 368) = P(mem<s32>(v11 + (797)));
    mem<u32>(v9 + 372) = P(mem<s32>(v11 + (798)));
    mem<u32>(v9 + 376) = P(mem<s32>(v11 + (799)));
    mem<u32>(v9 + 380) = P(mem<s32>(v11 + (800)));
    mem<u32>(v9 + 384) = P(mem<s32>(v11 + (801)));
    mem<u32>(v9 + 388) = P(mem<s32>(v11 + (802)));
    mem<u32>(v9 + 392) = P(mem<s32>(v11 + (803)));
    mem<u32>(v9 + 396) = P(mem<s32>(v11 + (804)));
    mem<u32>(v9 + 400) = P(mem<s32>(v11 + (805)));
    mem<u32>(v9 + 404) = P(mem<s32>(v11 + (806)));
    mem<u32>(v9 + 408) = P(mem<s32>(v11 + (807)));
    mem<u32>(v9 + 412) = P(mem<s32>(v11 + (808)));
    v12 = mem<s32>(v11 + (810));
    mem<u32>(v9 + 416) = P(mem<s32>(v11 + (809)));
    mem<u32>(v9 + 420) = P(v12);
    v13 = mem<s32>(v11 + (812));
    mem<u32>(v9 + 424) = P(mem<s32>(v11 + (811)));
    mem<u32>(v9 + 428) = P(v13);
    v14 = mem<s32>(v11 + (814));
    mem<u32>(v9 + 432) = P(mem<s32>(v11 + (813)));
    mem<u32>(v9 + 436) = P(v14);
    mem<u32>(v9 + 440) = P(mem<s32>(v11 + (815)));
    v15 = mem<s32>(v11 + (817));
    mem<u32>(v9 + 444) = P(mem<s32>(v11 + (816)));
    mem<u32>(v9 + 448) = P(v15);
    v16 = mem<s32>(v11 + (819));
    mem<u32>(v9 + 452) = P(mem<s32>(v11 + (818)));
    mem<u32>(v9 + 456) = P(v16);
    v17 = mem<s32>(v11 + (821));
    mem<u32>(v9 + 460) = P(mem<s32>(v11 + (820)));
    mem<u32>(v9 + 464) = P(v17);
    v18 = mem<s32>(v11 + (823));
    mem<u32>(v9 + 468) = P(mem<s32>(v11 + (822)));
    mem<u32>(v9 + 472) = P(v18);
    v19 = mem<s32>(v11 + (825));
    mem<u32>(v9 + 476) = P(mem<s32>(v11 + (824)));
    mem<u32>(v9 + 480) = P(v19);
    v20 = mem<s32>(v11 + (827));
    mem<u32>(v9 + 484) = P(mem<s32>(v11 + (826)));
    mem<u32>(v9 + 488) = P(v20);
    mem<u32>(v9 + 492) = P(mem<s32>(v11 + (828)));
    mem<u32>(v9 + 496) = P(mem<s32>(v11 + (829)));
    mem<u32>(v9 + 500) = P(mem<s32>(v11 + (830)));
    mem<u32>(v9 + 504) = P(mem<s32>(v11 + (831)));
    mem<u32>(v9 + 508) = P(mem<s16>(reinterpret_cast<u8*>(v11) + 3328));
    mem<u16>(v9 + 512) = P(mem<u16>(reinterpret_cast<u8*>(v11) + 3330));
    mem<u16>(v9 + 514) = P(mem<u16>(reinterpret_cast<u8*>(v11) + 3332));
    mem<u16>(v9 + 516) = P(mem<u16>(reinterpret_cast<u8*>(v11) + 3336));
    mem<u16>(v9 + 518) = P(mem<u16>(reinterpret_cast<u8*>(v11) + 3338));
    mem<u16>(v9 + 520) = P(mem<u16>(reinterpret_cast<u8*>(v11) + 3340));
    mem<u16>(v9 + 522) = P(mem<u16>(reinterpret_cast<u8*>(v11) + 3342));
    mem<u16>(v9 + 528) = 100;
    mem<u16>(v9 + 530) = 100;
    mem<u16>(v9 + 532) = 100;
    mem<u16>(v9 + 534) = 100;
    mem<u32>(v9 + 536) = 0;
    mem<u32>(v9 + 540) = 0;
    mem<u32>(v9 + 544) = 0;
    mem<u32>(v9 + 548) = 0;
    mem<u32>(v9 + 580) = 0;
    mem<u32>(v9 + 56) = 0;
    mem<u16>(v9 + 42804) = 0;
    if ( mem<s16>(v9 + 12) == mem<u32>(G<s32>(0x805ABDF8) + 614980) )
      b_operation_reset();
    mem<u32>(v9 + 576) = 0;
    mem<u32>(v9 + 552) = P(mem<u16>(reinterpret_cast<u8*>(v11) + 3350));
    mem<u32>(v9 + 588) = P(mem<s16>(reinterpret_cast<u8*>(v11) + 3352));
    mem<u32>(v9 + 42820) = 0;
    v21 = mem<s16>(v9 + 516);
    v22 = mem<s32>(v11 + (792));
    v34 = mem<s16>(v9 + 518);
    v35 = mem<s16>(v9 + 520);
    v36 = mem<s16>(v9 + 522);
    if ( v21 < 7 && v21 >= 5 )
      v22 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v21 + 6));
    if ( v34 < 7 && v34 >= 5 )
      v22 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v34 + 6));
    if ( v35 < 7 && v35 >= 5 )
      v22 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v35 + 6));
    if ( v36 < 7 && v36 >= 5 )
      v22 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v36 + 6));
    if ( v22 > 100 )
      v22 = 100;
    mem<u32>(v9 + 42824) = P(v22);
    v23 = mem<s16>(v9 + 516);
    v24 = mem<s16>(v9 + 518);
    v25 = mem<s16>(v9 + 520);
    v26 = mem<s16>(v9 + 522);
    v27 = mem<s32>(v11 + (793));
    if ( v23 == 39 || v23 <= 9 && v23 >= 7 )
      v27 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v23 + 6));
    if ( v24 == 39 || v24 <= 9 && v24 >= 7 )
      v27 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v24 + 6));
    if ( v25 == 39 || v25 <= 9 && v25 >= 7 )
      v27 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v25 + 6));
    if ( v26 == 39 || v26 <= 9 && v26 >= 7 )
      v27 += mem<u32>(gc<u8>(0x80324510) + 2 * (42 * v26 + 6));
    if ( v27 > 100 )
      v27 = 100;
    mem<u32>(v9 + 42828) = P(v27);
    mem<u32>(v9 + 42832) = P(mem<u32>(v9 + 42828));
    mem<u32>(v9 + 42836) = P(mem<u32>(v9 + 344));
    mem<f32>(v9 + 42856) = mem<f32>(v10 + (10));
    mem<f32>(v9 + 42860) = mem<f32>(v10 + (11));
    mem<f32>(v9 + 42864) = mem<f32>(v10 + (12));
    v28 = 101 - b_get_speed(P((u8*)v9)) / 2;
    if ( (mem<u32>(v9 + 552) & 2) != 0 )
      v28 *= 2;
    if ( mem<u16>(v9 + 2) == 117 )
      v28 *= 2;
    mem<u32>(v9 + 312) = P(v28);
    v29 = mem<u32>(v9 + 312);
    v30 = game_rand();
    v31 = 0;
    mem<u32>(v9 + 280) = P(20 * v29 * mem<s32>(gc<u8>(0x80327A6C) + 4 * (rol32((v30 << 29) - (v30 >> 31), 3) + (v30 >> 31))) / 100 + 7);
    mem<u32>(v9 + 284) = P(mem<u32>(v9 + 280) + 20 * mem<u32>(v9 + 312));
    mem<u32>(v9 + 288) = P(mem<u32>(v9 + 284) + 20 * mem<u32>(v9 + 312));
    mem<u32>(v9 + 292) = P(mem<u32>(v9 + 288) + 20 * mem<u32>(v9 + 312));
    mem<u32>(v9 + 296) = P(mem<u32>(v9 + 292) + 20 * mem<u32>(v9 + 312));
    mem<u32>(v9 + 300) = P(mem<u32>(v9 + 296) + 20 * mem<u32>(v9 + 312));
    mem<u32>(v9 + 304) = P(mem<u32>(v9 + 300) + 20 * mem<u32>(v9 + 312));
    mem<u32>(v9 + 308) = P(mem<u32>(v9 + 304) + 20 * mem<u32>(v9 + 312));
    mem<u16>(v9 + 316) = P(mem<u16>(v9 + 2));
    mem<u16>(v9 + 318) = P(mem<u16>(v9 + 2) + 147);
    mem<u32>(v9 + 320) = 1;
    if ( mem<u16>(v9 + 516) == 76 )
      v31 = mem<s32>(gc<u8>(0x80325E0C));
    if ( mem<u16>(v9 + 518) == 76 )
      v31 += mem<s32>(gc<u8>(0x80325E0C));
    if ( mem<u16>(v9 + 520) == 76 )
      v31 += mem<s32>(gc<u8>(0x80325E0C));
    if ( mem<u16>(v9 + 522) == 76 )
      v31 += mem<s32>(gc<u8>(0x80325E0C));
    if ( v31 > 100 )
      v31 = set_loword(v31, 100);
    result = v9 + 0x10000;
    v6 = P((s32*)((char*)v6 + 1));
    mem<u16>(v9 + 42934) = P(v31);
  }
  return;
}
