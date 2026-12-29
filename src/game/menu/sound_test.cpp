// sound_test.o: draft translation, see work/tools/dec2cpp.py.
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

// 80095A84 sound_test__FP7task_st
void sound_test(task_st* t) {
    alignas(8) u8 frame_[704] = {};  // original stack layout
    s32& v75 = *reinterpret_cast<s32*>(frame_ + 8);
    s32& v76 = *reinterpret_cast<s32*>(frame_ + 12);
    u32 (&v77)[165] = *reinterpret_cast<u32 (*)[165]>(frame_ + 16);
    s8 v2 = 0;
    s8 v3 = 0;
    char v4 = 0;
    s16 v5 = 0;
    s16 v6 = 0;
    s16 v7 = 0;
    s16 v8 = 0;
    s16 v9 = 0;
    s16 v10 = 0;
    s32 v11 = 0;
    char v12 = 0;
    s16 Task_Mono = 0;
    s16 Task_Stereo = 0;
    u8* task__FPFP7task_st_vP7task_stUl = nullptr;
    s32* v16 = nullptr;
    s32 v17 = 0;
    char v18 = 0;
    s16 v19 = 0;
    s16 v20 = 0;
    u8* v21 = nullptr;
    u32 v22 = 0;
    s32 v23 = 0;
    char v24 = 0;
    s16 v25 = 0;
    s16 v26 = 0;
    u8* v27 = nullptr;
    s16 v28 = 0;
    char v29 = 0;
    s32 v30 = 0;
    s16 v31 = 0;
    s16 v32 = 0;
    u8* v33 = nullptr;
    char v34 = 0;
    s16 v35 = 0;
    s16 v36 = 0;
    u8* v37 = nullptr;
    s16 v38 = 0;
    char v39 = 0;
    s32 v40 = 0;
    s16 v41 = 0;
    s32 v42 = 0;
    s32 i = 0;
    u8* v44 = nullptr;
    s8 v45 = 0;
    char* str__FPce = nullptr;
    char* v47 = nullptr;
    s16 v48 = 0;
    char* v49 = nullptr;
    char* v50 = nullptr;
    char* v51 = nullptr;
    char* v52 = nullptr;
    u32* v53 = nullptr;
    s32* v54 = nullptr;
    s32 v55 = 0;
    s32 v56 = 0;
    s32 v57 = 0;
    s32 v58 = 0;
    s32 v59 = 0;
    s32 v60 = 0;
    char* v61 = nullptr;
    char* v62 = nullptr;
    char* v63 = nullptr;
    s16 v64 = 0;
    char* v65 = nullptr;
    s16 v66 = 0;
    char* v67 = nullptr;
    s16 v68 = 0;
    char* v69 = nullptr;
    s32 v70 = 0;
    s32 v71 = 0;
    s32 v72 = 0;
    char* v73 = nullptr;

  v2 = t->at<u8>(24);
  if ( v2 != 1 )
  {
    if ( v2 >= 1 )
    {
      if ( v2 < 3 )
      {
        v42 = check_fade();
        if ( !v42 )
        {
          for ( i = 0; i < 127; ++i )
          {
            v42 = Serch_PushARAM();
            if ( (s16)v42 > 1 )
              v42 = Se_Pop();
          }
          Stream_Stop_All();
          mem<u32>(t->at<u32>(12) + 16) = 1;
          kill_task(P(t));
        }
      }
    }
    else if ( v2 >= 0 )
    {
      set_fade_in();
      ++t->at<u8>(24);
    }
    goto LABEL_144;
  }
  if ( g_resetRequest )
  {
    set_fade_out();
    ++t->at<u8>(24);
  }
  if ( (g_pad[0].repeat & 4) != 0 )
  {
    v3 = t->at<u8>(40) + 1;
    t->at<u8>(40) = P(v3);
    if ( v3 > 1 )
      t->at<u8>(40) = 0;
  }
  else if ( (g_pad[0].repeat & 8) != 0 )
  {
    v4 = t->at<u8>(40) - 1;
    t->at<u8>(40) = P(v4);
    if ( v4 < 0 )
      t->at<u8>(40) = 1;
  }
  if ( t->at<u8>(40) != 1 )
  {
    if ( t->at<u8>(40) )
      goto LABEL_144;
    if ( (g_pad[0].repeat & 2) != 0 )
    {
      if ( (g_pad[0].held & 0x10) != 0 )
        t->at<u16>(46) += 10;
      else
        ++t->at<u16>(46);
      if ( t->at<s16>(46) > 800 )
        t->at<u16>(46) = 0;
    }
    else if ( (g_pad[0].repeat & 1) != 0 )
    {
      if ( (g_pad[0].held & 0x10) != 0 )
        t->at<u16>(46) -= 10;
      else
        --t->at<u16>(46);
      if ( t->at<s16>(46) < 0 )
        t->at<u16>(46) = 800;
    }
    if ( (g_pad[0].held & 0x40) != 0 )
    {
      v5 = t->at<u16>(54) - 1;
      t->at<u16>(54) = P(v5);
      if ( v5 < 0 )
        t->at<u16>(54) = 0;
    }
    else
    {
      if ( (g_pad[0].held & 0x20) == 0 )
      {
LABEL_38:
        if ( (g_pad[0].trig & 0x100) != 0 )
          Se_On(0, t->at<s16>(46), 0);
        if ( (g_pad[1].trig & 0x100) != 0 )
          Se_On(1, t->at<s16>(46), 0);
        if ( (g_pad[0].trig & 0x200) != 0 )
          Se_Off(0, t->at<s16>(46));
        if ( (g_pad[1].trig & 0x200) != 0 )
          Se_Off(0, t->at<s16>(46));
        goto LABEL_144;
      }
      v6 = t->at<u16>(54) + 1;
      t->at<u16>(54) = P(v6);
      if ( v6 > 127 )
        t->at<u16>(54) = 127;
    }
    Se_Master_Vol(t->at<s16>(54));
    goto LABEL_38;
  }
  if ( (g_pad[0].repeat & 1) != 0 )
  {
    if ( (g_pad[0].held & 0x10) != 0 )
      t->at<u16>(48) -= 10;
    else
      --t->at<u16>(48);
    if ( t->at<s16>(48) < 0 )
      t->at<u16>(48) = 2368;
  }
  else if ( (g_pad[0].repeat & 2) != 0 )
  {
    if ( (g_pad[0].held & 0x10) != 0 )
      t->at<u16>(48) += 10;
    else
      ++t->at<u16>(48);
    if ( (u32)t->at<s16>(48) > 0x940 )
      t->at<u16>(48) = 0;
  }
  if ( mem<u32>(gc<u8>(0x802FE24C) + 4 * (8 * t->at<s16>(48))) && Stream_Check(2) )
  {
    if ( (g_pad[0].held & 0x40) != 0 )
    {
      v7 = t->at<u16>(60) - 1;
      t->at<u16>(60) = P(v7);
      if ( v7 < 0 )
        t->at<u16>(60) = 0;
LABEL_67:
      Stream_Vol_Stereo(P(t->at<s16>(60)));
      goto LABEL_68;
    }
    if ( (g_pad[0].held & 0x20) != 0 )
    {
      v8 = t->at<u16>(60) + 1;
      t->at<u16>(60) = P(v8);
      if ( v8 > 127 )
        t->at<u16>(60) = 127;
      goto LABEL_67;
    }
  }
LABEL_68:
  if ( !mem<u32>(gc<u8>(0x802FE24C) + 4 * (8 * t->at<s16>(48))) && (Stream_Check(0) || Stream_Check(1)) )
  {
    if ( (g_pad[0].held & 0x40) != 0 )
    {
      v9 = t->at<u16>(58) - 1;
      t->at<u16>(58) = P(v9);
      if ( v9 < 0 )
        t->at<u16>(58) = 0;
    }
    else
    {
      if ( (g_pad[0].held & 0x20) == 0 )
        goto LABEL_79;
      v10 = t->at<u16>(58) + 1;
      t->at<u16>(58) = P(v10);
      if ( v10 > 127 )
        t->at<u16>(58) = 127;
    }
    Stream_Vol_Mono(P(t->at<s16>(58)));
  }
LABEL_79:
  if ( (g_pad[1].trig & 0x100) != 0 )
  {
    v11 = t->at<s16>(48);
    v12 = 0;
    if ( !mem<u16>((gc<u8>(0x802FE240)) + 2 * (16 * v11)) )
    {
      Task_Mono = Stream_Load_Task_Mono(t->at<s16>(48));
      if ( Task_Mono == -1 )
      {
        if ( g_gameMode != 4 )
          goto LABEL_88;
        Task_Mono = 0;
        Stream_Stop_Mono(2);
        v12 = 2;
      }
LABEL_87:
      task__FPFP7task_st_vP7task_stUl = P((u8*)make_task( streamstart, nullptr, 0x242EFFFFu));
      mem<u32>(task__FPFP7task_st_vP7task_stUl + 32) = 0;
      mem<u8>(task__FPFP7task_st_vP7task_stUl + 24) = P(v12);
      mem<u16>(task__FPFP7task_st_vP7task_stUl + 40) = P(v11);
      mem<u16>(task__FPFP7task_st_vP7task_stUl + 42) = P(Task_Mono);
      goto LABEL_88;
    }
    Task_Mono = 2;
    Task_Stereo = Stream_Load_Task_Stereo(t->at<s16>(48));
    if ( Task_Stereo != -1 )
    {
      if ( Task_Stereo == -2 )
        v12 = 2;
      goto LABEL_87;
    }
  }
LABEL_88:
  v16 = P((s32*)&G<u8>(0x80480000));
  if ( (g_pad[0].trig & 0x100) != 0 && t->at<u8>(43) != 1 )
  {
    v17 = t->at<s16>(48);
    v18 = 0;
    if ( mem<u16>((gc<u8>(0x802FE240)) + 2 * (16 * v17)) )
    {
      v19 = 2;
      v20 = Stream_Load_Task_Stereo(t->at<s16>(48));
      if ( v20 == -1 )
        goto LABEL_98;
      if ( v20 == -2 )
        v18 = 2;
    }
    else
    {
      v19 = Stream_Load_Task_Mono(t->at<s16>(48));
      if ( v19 == -1 )
      {
        if ( g_gameMode != 4 )
          goto LABEL_98;
        v19 = 0;
        Stream_Stop_Mono(2);
        v18 = 2;
      }
    }
    v21 = P((u8*)make_task(streamstart, nullptr, 0x242EFFFFu));
    mem<u32>(v21 + 32) = 0;
    mem<u8>(v21 + 24) = P(v18);
    mem<u16>(v21 + 40) = P(v17);
    mem<u16>(v21 + 42) = P(v19);
LABEL_98:
    v22 = 32 * t->at<s16>(48);
    v16 = P((s32*)((char*)(gc<u8>(0x802FE240)) + v22));
    if ( mem<u32>(gc<u8>(0x802FE24C) + 4 * (v22 / 4)) )
      t->at<u16>(60) = P(mem<u16>((char*)(gc<u8>(0x802FE240)) + v22 + 2));
    else
      t->at<u16>(58) = P(mem<u16>((char*)(gc<u8>(0x802FE240)) + v22 + 2));
  }
  if ( (g_pad[0].trig & 0x800) != 0 )
    v16 = P((s32*)Stream_FadeOut_Stereo(2500));
  if ( (g_pad[0].trig & 0x400) == 0 )
    goto LABEL_136;
  v23 = t->at<s16>(48);
  v24 = 0;
  if ( mem<u16>((gc<u8>(0x802FE240)) + 2 * (16 * v23)) )
  {
    v25 = 2;
    v26 = Stream_Load_Task_Stereo(t->at<s16>(48));
    if ( v26 == -1 )
      goto LABEL_112;
    if ( v26 == -2 )
      v24 = 2;
  }
  else
  {
    v25 = Stream_Load_Task_Mono(t->at<s16>(48));
    if ( v25 == -1 )
    {
      if ( g_gameMode != 4 )
        goto LABEL_112;
      v25 = 0;
      Stream_Stop_Mono(2);
      v24 = 2;
    }
  }
  v27 = P((u8*)make_task(streamstart, nullptr, 0x242EFFFFu));
  mem<u32>(v27 + 32) = 0;
  mem<u8>(v27 + 24) = P(v24);
  mem<u16>(v27 + 40) = P(v23);
  mem<u16>(v27 + 42) = P(v25);
LABEL_112:
  v28 = t->at<u16>(48);
  v29 = 0;
  v30 = (s16)(v28 + 1);
  if ( mem<u16>((gc<u8>(0x802FE240)) + 2 * (16 * v30)) )
  {
    v31 = 2;
    v32 = Stream_Load_Task_Stereo((s16)(v28 + 1));
    if ( v32 == -1 )
      goto LABEL_120;
    if ( v32 == -2 )
      v29 = 2;
  }
  else
  {
    v31 = Stream_Load_Task_Mono((s16)(v28 + 1));
    if ( v31 == -1 )
    {
      if ( g_gameMode != 4 )
        goto LABEL_120;
      v31 = 0;
      Stream_Stop_Mono(2);
      v29 = 2;
    }
  }
  v33 = P((u8*)make_task(streamstart, nullptr, 0x242EFFFFu));
  mem<u32>(v33 + 32) = 0;
  mem<u8>(v33 + 24) = P(v29);
  mem<u16>(v33 + 40) = P(v30);
  mem<u16>(v33 + 42) = P(v31);
LABEL_120:
  v34 = 0;
  if ( mem<s16>(gc<u8>(0x802FE260)) )
  {
    v35 = 2;
    v36 = Stream_Load_Task_Stereo(1);
    if ( v36 == -1 )
      goto LABEL_128;
    if ( v36 == -2 )
      v34 = 2;
  }
  else
  {
    v35 = Stream_Load_Task_Mono(1);
    if ( v35 == -1 )
    {
      if ( g_gameMode != 4 )
        goto LABEL_128;
      v35 = 0;
      Stream_Stop_Mono(2);
      v34 = 2;
    }
  }
  v37 = P((u8*)make_task(streamstart, nullptr, 0x242EFFFFu));
  mem<u32>(v37 + 32) = 0;
  mem<u8>(v37 + 24) = P(v34);
  mem<u16>(v37 + 40) = 1;
  mem<u16>(v37 + 42) = P(v35);
LABEL_128:
  v38 = t->at<u16>(48);
  v39 = 0;
  v40 = (s16)(v38 + 2);
  if ( mem<u16>((gc<u8>(0x802FE240)) + 2 * (16 * v40)) )
  {
    v41 = 2;
    v16 = P((s32*)Stream_Load_Task_Stereo((s16)(v38 + 2)));
    if ( (s16)v16 == -1 )
      goto LABEL_136;
    if ( (s16)v16 == -2 )
      v39 = 2;
  }
  else
  {
    v41 = Stream_Load_Task_Mono((s16)(v38 + 2));
    if ( v41 == -1 )
    {
      v16 = P(&g_frameCount);
      if ( g_gameMode != 4 )
        goto LABEL_136;
      v41 = 0;
      Stream_Stop_Mono(2);
      v39 = 2;
    }
  }
  v16 = P((s32*)make_task(streamstart, nullptr, 0x242EFFFFu));
  mem<s32>(v16 + (8)) = 0;
  mem<u8>(reinterpret_cast<u8*>(v16) + 24) = P(v39);
  mem<u16>(reinterpret_cast<u8*>(v16) + 40) = P(v40);
  mem<u16>(reinterpret_cast<u8*>(v16) + 42) = P(v41);
LABEL_136:
  if ( (g_pad[0].trig & 0x200) != 0 )
    Stream_Stop_All();
LABEL_144:
  if ( (g_pad[0].held & 0x1000) != 0 )
  {
    v44 = P((u8*)Se_Off_Grp(-1));
    Stream_Stop_All();
  }
  v45 = t->at<u8>(40);
  v75 = 7;
  v76 = 7;
  v77[0] = 7;
  *(&v75 + v45) = 6;
  print_font(48, 24, P((gc<u8>(0x8026857C))), v75, 2);
  str__FPce = P((char*)make_str("%d", t->at<s16>(46)));
  print_number_font(448, 24, P(str__FPce), v75, 2);
  print_font(48, 48, P((gc<u8>(0x80268590))), v75, 2);
  v47 = P((char*)make_str("%d", t->at<s16>(54)));
  print_number_font(448, 48, P(v47), v75, 2);
  v48 = v76;
  print_font(48, 72, P((gc<u8>(0x802685B4))), v76, 2);
  v49 = P((char*)make_str("%d", t->at<s16>(48)));
  print_number_font(448, 72, P(v49), v48, 2);
  if ( mem<u32>(gc<u8>(0x802FE24C) + 4 * (8 * t->at<s16>(48))) )
  {
    print_font(48, 96, P((gc<u8>(0x802685DC))), v48, 2);
    v51 = P((char*)make_str("%s", (const char *)(mem<u32>((u32)((gc<u8>(0x802FE240))) + 4 * (8 * t->at<s16>(48) + 2)) + 17)));
    print_dfont(200, 100, P(v51), 0xFFFFFFFF, 17, 2);
    v52 = P((char*)make_str("%s", P(mem<u32>(gc<u8>(0x802FE24C) + 4 * (8 * t->at<s16>(48))) + 17)));
    print_dfont(200, 124, P(v52), 0xFFFFFFFF, 17, 2);
  }
  else
  {
    print_font(48, 96, P((gc<u8>(0x802685D0))), v48, 2);
    v50 = P((char*)make_str("%s", (const char *)(mem<u32>((u32)((gc<u8>(0x802FE240))) + 4 * (8 * t->at<s16>(48) + 2)) + 17)));
    print_dfont(200, 100, P(v50), 0xFFFFFFFF, 17, 2);
  }
  v53 = P(v77);
  v54 = P((s32*)(gc<u8>(0x802682F8)));
  v55 = 80;
  do
  {
    v56 = mem<s32>(v54 + (1));
    v54 += 2;
    v57 = mem<s32>(v54);
    mem<u32>(v53 + (1)) = P(v56);
    v53 += 2;
    mem<u32>(v53) = P(v57);
    --v55;
  }
  while ( v55 );
  v58 = Stream_Check(0);
  v59 = Stream_Check(1);
  v60 = Stream_Check(2);
  if ( t->at<u8>(41) )
    v58 = 2;
  if ( t->at<u8>(42) )
    v59 = 2;
  if ( t->at<u8>(43) )
    v60 = 2;
  v61 = P((char*)make_str(P((gc<u8>(0x802685EC))), v77[32 * v58 + 1]));
  print_font(48, 162, P(v61), 6, 2);
  v62 = P((char*)make_str(P((gc<u8>(0x80268600))), v77[32 * v59 + 1]));
  print_font(48, 186, P(v62), 6, 2);
  v63 = P((char*)make_str(P((gc<u8>(0x80268614))), v77[32 * v60 + 1]));
  print_font(48, 210, P(v63), 6, 2);
  v64 = Stream_Vol_Check(0);
  v65 = P((char*)make_str("%4d", v64));
  print_number_font(336, 162, P(v65), 6, 2);
  v66 = Stream_Vol_Check(1);
  v67 = P((char*)make_str("%4d", v66));
  print_number_font(336, 186, P(v67), 6, 2);
  v68 = Stream_Vol_Check(2);
  v69 = P((char*)make_str("%4d", v68));
  print_number_font(336, 210, P(v69), 6, 2);
  v70 = Stream_Check(2);
  v71 = Stream_Check(1);
  v72 = Stream_Check(0);
  v73 = P((char*)make_str("%d %d %d", v72, v71, v70));
  print_dfont(144, 148, P(v73), 0xFFFFFFFF, 17, 2);
  print_font(48, 280, P((gc<u8>(0x80268634))), 6, 2);
  print_font(48, 328, P((gc<u8>(0x80268648))), 6, 2);
  print_font(48, 304, P((gc<u8>(0x8026865C))), 6, 2);
  print_font(48, 352, P((gc<u8>(0x80268678))), 6, 2);
  print_font(48, 376, P((gc<u8>(0x802686A4))), 6, 2);
  return print_font(48, 400, P((gc<u8>(0x802686C0))), 6, 2);
}

// 800968A0 make_sound_test__FP7task_st
void make_sound_test(task_st* t) {
    u8* task__FPFP7task_st_vP7task_stUl = nullptr;

  task__FPFP7task_st_vP7task_stUl = P((u8*)make_task( sound_test, P(t), 0x30000000u));
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 24) = 0;
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 32) = 100;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 40) = 0;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 41) = 0;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 42) = 0;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 43) = 0;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 44) = -1;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 50) = 64;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 52) = 64;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 54) = 127;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 56) = 80;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 58) = 80;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 60) = 80;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 46) = 0;
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 48) = 0;
  return clear_chr_info();
}

// 80096928 streamstart__FP7task_st
void streamstart(task_st* t) {
    s32 v2 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = (s8)mem<u8>(a1 + 24);
  if ( v2 == 1 )
  {
    a1 = P((u32)Stream_Check(mem<s16>(a1 + 42)));
    if ( !a1 )
    {
      a1 = P((u32)Stream_Stop_Mono(t->at<s16>(42)));
      if ( !(u16)a1 )
      {
        Set_Stream_Status(t->at<s16>(42));
        return kill_task(P(t));
      }
    }
  }
  else if ( v2 >= 1 )
  {
    if ( v2 < 3 )
    {
      if ( mem<u16>(a1 + 42) == 2 )
      {
        a1 = P((u32)Stream_Check(2));
        if ( !a1 )
        {
          a1 = P((u32)Stream_Load_Task_Stereo(t->at<s16>(40)));
          if ( (s16)a1 == -1 )
          {
            return kill_task(P(t));
          }
          else if ( (s16)a1 == -2 )
          {
            t->at<u8>(24) = 2;
          }
          else
          {
            t->at<u8>(24) = 0;
          }
        }
      }
      else
      {
        a1 = P((u32)Stream_Check(0));
        if ( !a1 )
        {
          a1 = P((u32)Stream_Load_Task_Mono(t->at<s16>(40)));
          t->at<u8>(24) = 0;
        }
      }
    }
  }
  else if ( v2 >= 0 )
  {
    if ( G<s16>(0x805AC4F2) == 1 )
    {
      return kill_task(P(a1));
    }
    else
    {
      a1 = P((u32)Stream_Load_Task_Wait(mem<s16>(a1 + 42)));
      if ( (s16)a1 == 1 )
      {
        if ( t->at<u16>(42) == 2 )
        {
          Stream_Load_Start_Stereo(t->at<s16>(40));
          return kill_task(P(t));
        }
        else
        {
          Stream_Start_Task_Mono(t->at<s16>(40), t->at<s16>(42));
          ++t->at<u8>(24);
        }
      }
    }
  }
  return;
}

// 80096A8C Stream_Start
s32* Stream_Start(s16 a1) {
    char v1 = 0;
    s16 Task_Mono = 0;
    s32* result = nullptr;

  music_start(a1);  // port: music shuffle
  v1 = 0;
  if ( mem<u16>((gc<u8>(0x802FE240)) + 2 * (16 * a1)) )
  {
    Task_Mono = 2;
    result = P((s32*)Stream_Load_Task_Stereo(a1));
    if ( (s16)result == -1 )
      return result;
    if ( (s16)result == -2 )
      v1 = 2;
  }
  else
  {
    Task_Mono = Stream_Load_Task_Mono(a1);
    if ( Task_Mono == -1 )
    {
      result = P(&g_frameCount);
      if ( g_gameMode != 4 )
        return result;
      Task_Mono = 0;
      Stream_Stop_Mono(2);
      v1 = 2;
    }
  }
  result = P((s32*)make_task(streamstart, nullptr, 0x242EFFFFu));
  mem<s32>(result + (8)) = 0;
  mem<u8>(reinterpret_cast<u8*>(result) + 24) = P(v1);
  mem<u16>(reinterpret_cast<u8*>(result) + 40) = P(a1);
  mem<u16>(reinterpret_cast<u8*>(result) + 42) = P(Task_Mono);
  return result;
}
