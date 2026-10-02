// demo.o: key-frame cut scenes (camera, characters, models, captions,
// sound and screen effects driven by a text key table per demo).
#include "game/field.h"
#include "game/mdlware.h"
#include "game/memory.h"
#include "game/script.h"
#include "game/sound.h"
#include "game/subsystems.h"

#include <cstdio>

void demomenu(task_st* t);
void make_demomenu(task_st* t);
s32 hokan_cel_key(u8* a1);
s32 hokan_fog_key(u8* a1);
f32 hokan_efc_key(u8* a1);
s32 hokan_bgm_key(u8* a1);
f32 hokan_se_key(u8* a1);
s32 hokan_fcs_key(u8* a1);
s32 hokan_tex_key(u8* a1);
s32 hokan_fad_key(u8* a1);
s32 hokan_vib_key(u8* a1);
s32 hokan_shk_key(u8* a1);
s32 hokan_cap_key(u8* a1);
s32 hokan_cam_key(u8* a1);
f32 hokan_chr_key(u8* a1);
f32 hokan_obj_key(u8* a1);
f32 hokan_mdl_key(u8* a1);
s32 do_cel(u8* a1);
s32 disp_tex(u8* a1);
s32 do_fad(u8* a1);
s32 disp_chr_list(u8* a1);
s32 load_key(u8* a1);
void demo(task_st* t);
void make_demo(task_st* t);
s32 get_demo_chr(u64 a1, u8* a2, u8* a3, u8* a4);
void disp_loading();

// 8004EE2C demomenu__FP7task_st
void demomenu(task_st* t) {
    s32 v2 = 0;
    s16 v3 = 0;
    s16 v4 = 0;
    s16 v5 = 0;
    s16 v6 = 0;
    u8* task__FPFP7task_st_vP7task_stUl = nullptr;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = (s8)mem<u8>(a1 + 24);
  if ( v2 == 2 )
  {
    if ( mem<s32>(a1 + 16) > 0 )
    {
      set_fade_in();
      t->at<u8>(24) = 0;
    }
  }
  else if ( v2 >= 2 )
  {
    if ( v2 < 4 )
    {
      a1 = (u32)check_fade();
      if ( !a1 )
      {
        mem<u32>(t->at<u32>(12) + 16) = 1;
        kill_task(P(t));
      }
    }
  }
  else if ( mem<u8>(a1 + 24) )
  {
    if ( v2 >= 0 )
    {
      a1 = (u32)check_fade();
      if ( !a1 )
      {
        g_gameMode = 4;
        g_gameMode2 = t->at<s16>(40);
        t->child_done = -1;
        task__FPFP7task_st_vP7task_stUl = (u8*)make_task( demo, P(t), 0x24200000u);
        G<u8*>(0x805ABCE4) = task__FPFP7task_st_vP7task_stUl + 100;
        G<s32>(0x805ABCE0) = (s32)&G<u8>(0x80523120);
        mem<u8>(task__FPFP7task_st_vP7task_stUl + 24) = -1;
        ++t->at<u8>(24);
      }
    }
  }
  else
  {
    if ( g_resetRequest )
    {
      set_fade_out();
      t->at<u8>(24) = 3;
    }
    if ( (g_pad[0].repeat & 8) != 0 )
    {
      v3 = t->at<u16>(40) - 1;
      t->at<u16>(40) = v3;
      if ( v3 < 0 )
        t->at<u16>(40) = 104;
    }
    else if ( (g_pad[0].repeat & 4) != 0 )
    {
      v4 = t->at<u16>(40) + 1;
      t->at<u16>(40) = v4;
      if ( v4 >= 105 )
        t->at<u16>(40) = 0;
    }
    else if ( (g_pad[0].repeat & 2) != 0 )
    {
      v5 = t->at<u16>(40) + 10;
      t->at<u16>(40) = v5;
      if ( v5 >= 105 )
        t->at<u16>(40) = 0;
    }
    else if ( (g_pad[0].repeat & 1) != 0 )
    {
      v6 = t->at<u16>(40) - 10;
      t->at<u16>(40) = v6;
      if ( v6 < 0 )
        t->at<u16>(40) = 104;
    }
    a1 = (u32)g_pad[0].held;
    if ( (g_pad[0].trig & 0x100) != 0 )
    {
      set_fade_out();
      ++t->at<u8>(24);
    }
  }
  if ( (s8)t->at<u8>(24) < 2 )
  {
    print_font(224, 64, P(gc<u8>(0x8024DFA0)), 0, 2);
    return print_font(200, 160, gc_str(rd32(rd32(gc<u8>(0x802C3958) + 4 * t->at<s16>(40)))), 0, 2);
  }
  return;
}

// 8004F078 make_demomenu__FP7task_st
void make_demomenu(task_st* t) {
    u8* task__FPFP7task_st_vP7task_stUl = nullptr;

  task__FPFP7task_st_vP7task_stUl = (u8*)make_task(demomenu, P(t), 0x40000000u);
  mem<u16>(task__FPFP7task_st_vP7task_stUl + 40) = 0;
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 24) = 0;
  return set_fade_in();
}

// 8004F0B8 hokan_cel_key__FP9DEMO_WORK
s32 hokan_cel_key(u8* a1) {
    u32* v1 = nullptr;
    s32 v2 = 0;
    u32* v3 = nullptr;
    s32 v4 = 0;
    u32* v5 = nullptr;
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
    s16 v16 = 0;
    u32* v17 = nullptr;
    s16 v18 = 0;
    s16 v19 = 0;
    s32 v20 = 0;
    s16 v21 = 0;
    s16 v22 = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    char* v25 = nullptr;
    s32 v26 = 0;
    s32 v27 = 0;
    s32 v28 = 0;
    s32 v29 = 0;
    s32 v30 = 0;
    s32 v31 = 0;
    s32 v32 = 0;
    u32 v33 = 0;
    s32 v34 = 0;
    u32 v35 = 0;
    u32 v36 = 0;
    u32 v37 = 0;
    u32 v38 = 0;
    u32 v39 = 0;
    u32 v40 = 0;
    u32 v41 = 0;
    u32 v42 = 0;
    u32 v43 = 0;
    u32 v44 = 0;
    u32 v45 = 0;
    u32 v46 = 0;
    u32 v47 = 0;
    u32 v48 = 0;
    u32 v49 = 0;
    f64 v51 = 0;
    f64 v52 = 0;
    f64 v53 = 0;
    s64 v54 = 0;
    s64 v55 = 0;
    s64 v56 = 0;
    f64 v57 = 0;
    f64 v58 = 0;
    s64 v59 = 0;
    s64 v60 = 0;
    s64 v61 = 0;
    f64 v62 = 0;
    f64 v63 = 0;
    s64 v64 = 0;
    s64 v65 = 0;
    s64 v66 = 0;
    f64 v67 = 0;
    s64 v68 = 0;
    s64 v69 = 0;
    s64 v70 = 0;
    f64 v71 = 0;
    s64 v72 = 0;
    s64 v73 = 0;
    s64 v74 = 0;
    f64 v75 = 0;
    s64 v76 = 0;
    s64 v77 = 0;
    s64 v78 = 0;
    f64 v79 = 0;
    s64 v80 = 0;
    s64 v81 = 0;
    s64 v82 = 0;
    f64 v83 = 0;
    f64 v84 = 0;
    s64 v85 = 0;
    s64 v86 = 0;
    f64 v87 = 0;
    s64 v88 = 0;
    s64 v89 = 0;
    s64 v90 = 0;
    f64 v91 = 0;
    s64 v92 = 0;
    s64 v93 = 0;
    s64 v94 = 0;
    f64 v95 = 0;
    f64 v96 = 0;
    s64 v97 = 0;
    s64 v98 = 0;
    s64 v99 = 0;
    f64 v100 = 0;

  v1 = P(&G<u8>(0x80524F00));
  v2 = 0;
  v3 = P(&G<u8>(0x80524F00));
  v4 = mem<s16>(a1 + 82);
  if ( v4 > 0 )
  {
    while ( mem<s16>(a1 + 76) != *v3 || v3[1] != 14 )
    {
      v3 += 12;
      ++v2;
      if ( !--v4 )
        goto LABEL_6;
    }
    v5 = (u32*)((char*)&G<u8>(0x80524F00) + 48 * v2);
    v6 = v5[4];
    v7 = v5[5];
    v8 = v5[6];
    v9 = v5[7];
    v10 = v5[8];
    v11 = v5[9];
    v12 = v5[10];
    v13 = v5[11];
    v14 = v5[2];
    G<s32>(0x80524ED0) = v5[3];
    G<s32>(0x80524ED8) = v6;
    G<s32>(0x80524EDC) = v7;
    G<s32>(0x80524EE0) = v8;
    G<s32>(0x80524EE4) = v9;
    G<s32>(0x80524EE8) = v10;
    G<s32>(0x80524EEC) = v11;
    G<s32>(0x80524EF0) = v12;
    G<s32>(0x80524EF4) = v13;
    G<s32>(0x80524EF8) = v14;
  }
LABEL_6:
  v15 = mem<s16>(a1 + 82);
  if ( v2 == v15 )
  {
    v16 = 0;
    v17 = P(&G<u8>(0x80524F00));
    G<s32>(0x80524ED0) = 0;
    v18 = -1;
    v19 = -1;
    v20 = v15;
    if ( v15 > 0 )
    {
      do
      {
        if ( (s32)*v17 < mem<s16>(a1 + 76) && v17[1] == 14 && (s32)*v17 > v18 )
        {
          v18 = *v17;
          v19 = v16;
        }
        v17 += 12;
        ++v16;
        --v20;
      }
      while ( v20 );
    }
    if ( v19 >= 0 )
    {
      v21 = 10000;
      v22 = -1;
      v23 = 0;
      v24 = v15;
      if ( v15 > 0 )
      {
        do
        {
          if ( *v1 > mem<s16>(a1 + 76) && v1[1] == 14 && *v1 < v21 )
          {
            v21 = *v1;
            v22 = v23;
          }
          v1 += 12;
          ++v23;
          --v24;
        }
        while ( v24 );
      }
      if ( v22 >= 0 && *((u32*)&G<u8>(0x80524F00) + 12 * v22 + 3) == 2 )
      {
        v33 = *((u32*)&G<u8>(0x80524F10) + 12 * v22);
        v51 = (mem<s16>(a1 + 76) - v18) ^ 0x80000000;
        v52 = (v21 - v18) ^ 0x80000000;
        v34 = 48 * v19;
        v35 = mem<u32>((char*)&G<u8>(0x80524F10) + v34);
        v54 = byte1(v35) | 0x4330000000000000LL;
        v53 = hibyte(v35);
        v57 = hibyte(v33);
        v55 = byte2(v35) | 0x4330000000000000LL;
        v56 = (u8)v35 | 0x4330000000000000LL;
        v36 = mem<u32>((char*)&G<u8>(0x80524F14) + v34);
        v37 = *((u32*)&G<u8>(0x80524F14) + 12 * v22);
        v58 = hibyte(v36);
        v62 = hibyte(v37);
        v59 = byte1(v36) | 0x4330000000000000LL;
        v61 = (u8)v36 | 0x4330000000000000LL;
        v60 = byte2(v36) | 0x4330000000000000LL;
        G<s32>(0x80524ED8) = (s16)(s32)(f32)((f32)((f32)((f32)((f64)(s32)((mem<s16>(a1 + 76) - v18))) / (f32)((f64)(s32)((v21 - v18)))) * (f32)((f32)((f64)(u32)((u8)v33)) - (f32)((f64)(u32)((u8)v35)))) + (f32)((f64)(u32)((u8)v35)))
                       | ((s16)(s32)(f32)((f32)((f32)((f32)((f64)(s32)((mem<s16>(a1 + 76) - v18))) / (f32)((f64)(s32)((v21 - v18)))) * (f32)((f32)((f64)(u32)(byte2(v33))) - (f32)((f64)(u32)(byte2(v35))))) + (f32)((f64)(u32)(byte2(v35)))) << 8)
                       | ((s16)(s32)(f32)((f32)((f32)((f32)((f64)(s32)((mem<s16>(a1 + 76) - v18))) / (f32)((f64)(s32)((v21 - v18)))) * (f32)((f32)((f64)(u32)(hibyte(v33))) - (f32)((f64)(u32)(hibyte(v35))))) + (f32)((f64)(u32)(hibyte(v35)))) << 24)
                       | ((s16)(s32)(f32)((f32)((f32)((f32)((f64)(s32)((mem<s16>(a1 + 76) - v18))) / (f32)((f64)(s32)((v21 - v18)))) * (f32)((f32)((f64)(u32)(byte1(v33))) - (f32)((f64)(u32)(byte1(v35))))) + (f32)((f64)(u32)(byte1(v35)))) << 16);
        v38 = mem<u32>((char*)&G<u8>(0x80524F18) + v34);
        v39 = *((u32*)&G<u8>(0x80524F18) + 12 * v22);
        v63 = hibyte(v38);
        v64 = byte1(v38) | 0x4330000000000000LL;
        v65 = byte2(v38) | 0x4330000000000000LL;
        v66 = (u8)v38 | 0x4330000000000000LL;
        v67 = hibyte(v39);
        v68 = byte1(v39) | 0x4330000000000000LL;
        v69 = byte2(v39) | 0x4330000000000000LL;
        v70 = (u8)v39 | 0x4330000000000000LL;
        G<s32>(0x80524EDC) = (s16)(s32)(f32)((f32)((f32)((f32)((f64)(s32)((mem<s16>(a1 + 76) - v18))) / (f32)((f64)(s32)((v21 - v18)))) * (f32)((f32)((f64)(u32)((u8)v37)) - (f32)((f64)(u32)((u8)v36)))) + (f32)((f64)(u32)((u8)v36)))
                       | ((s16)(s32)(f32)((f32)((f32)((f32)((f64)(s32)((mem<s16>(a1 + 76) - v18))) / (f32)((f64)(s32)((v21 - v18)))) * (f32)((f32)((f64)(u32)(byte2(v37))) - (f32)((f64)(u32)(byte2(v36))))) + (f32)((f64)(u32)(byte2(v36)))) << 8)
                       | ((s32)(f32)((f32)((f32)((f32)((f64)(s32)((mem<s16>(a1 + 76) - v18))) / (f32)((f64)(s32)((v21 - v18)))) * (f32)((f32)((f64)(u32)(hibyte(v37))) - (f32)((f64)(u32)(hibyte(v36))))) + (f32)((f64)(u32)(hibyte(v36)))) << 24)
                       | ((s32)(f32)((f32)((f32)((f32)((f64)(s32)((mem<s16>(a1 + 76) - v18))) / (f32)((f64)(s32)((v21 - v18)))) * (f32)((f32)((f64)(u32)(byte1(v37))) - (f32)((f64)(u32)(byte1(v36))))) + (f32)((f64)(u32)(byte1(v36)))) << 16);
        v40 = mem<u32>((char*)&G<u8>(0x80524F1C) + v34);
        v41 = *((u32*)&G<u8>(0x80524F1C) + 12 * v22);
        v71 = hibyte(v40);
        v72 = byte1(v40) | 0x4330000000000000LL;
        v73 = byte2(v40) | 0x4330000000000000LL;
        v74 = (u8)v40 | 0x4330000000000000LL;
        v75 = hibyte(v41);
        v76 = byte1(v41) | 0x4330000000000000LL;
        v77 = byte2(v41) | 0x4330000000000000LL;
        v78 = (u8)v41 | 0x4330000000000000LL;
        G<s32>(0x80524EE0) = (s16)(s32)(f32)((f32)((f32)((f32)((f64)(s32)((mem<s16>(a1 + 76) - v18))) / (f32)((f64)(s32)((v21 - v18)))) * (f32)((f32)((f64)(u32)((u8)v39)) - (f32)((f64)(u32)((u8)v38)))) + (f32)((f64)(u32)((u8)v38)))
                       | ((s16)(s32)(f32)((f32)((f32)((f32)((f64)(s32)((mem<s16>(a1 + 76) - v18))) / (f32)((f64)(s32)((v21 - v18)))) * (f32)((f32)((f64)(u32)(byte2(v39))) - (f32)((f64)(u32)(byte2(v38))))) + (f32)((f64)(u32)(byte2(v38)))) << 8)
                       | ((s16)(s32)(f32)((f32)((f32)((f32)((f64)(s32)((mem<s16>(a1 + 76) - v18))) / (f32)((f64)(s32)((v21 - v18)))) * (f32)((f32)((f64)(u32)(hibyte(v39))) - (f32)((f64)(u32)(hibyte(v38))))) + (f32)((f64)(u32)(hibyte(v38)))) << 24)
                       | ((s16)(s32)(f32)((f32)((f32)((f32)((f64)(s32)((mem<s16>(a1 + 76) - v18))) / (f32)((f64)(s32)((v21 - v18)))) * (f32)((f32)((f64)(u32)(byte1(v39))) - (f32)((f64)(u32)(byte1(v38))))) + (f32)((f64)(u32)(byte1(v38)))) << 16);
        v42 = mem<u32>((char*)&G<u8>(0x80524F20) + v34);
        v43 = *((u32*)&G<u8>(0x80524F20) + 12 * v22);
        v79 = hibyte(v42);
        v80 = byte1(v42) | 0x4330000000000000LL;
        v81 = byte2(v42) | 0x4330000000000000LL;
        v82 = (u8)v42 | 0x4330000000000000LL;
        v83 = hibyte(v43);
        G<s32>(0x80524EE4) = (s16)(s32)(f32)((f32)((f32)((f32)((f64)(s32)((mem<s16>(a1 + 76) - v18))) / (f32)((f64)(s32)((v21 - v18)))) * (f32)((f32)((f64)(u32)((u8)v41)) - (f32)((f64)(u32)((u8)v40)))) + (f32)((f64)(u32)((u8)v40)))
                       | ((s16)(s32)(f32)((f32)((f32)((f32)((f64)(s32)((mem<s16>(a1 + 76) - v18))) / (f32)((f64)(s32)((v21 - v18)))) * (f32)((f32)((f64)(u32)(byte2(v41))) - (f32)((f64)(u32)(byte2(v40))))) + (f32)((f64)(u32)(byte2(v40)))) << 8)
                       | ((s16)(s32)(f32)((f32)((f32)((f32)((f64)(s32)((mem<s16>(a1 + 76) - v18))) / (f32)((f64)(s32)((v21 - v18)))) * (f32)((f32)((f64)(u32)(hibyte(v41))) - (f32)((f64)(u32)(hibyte(v40))))) + (f32)((f64)(u32)(hibyte(v40)))) << 24)
                       | ((s16)(s32)(f32)((f32)((f32)((f32)((f64)(s32)((mem<s16>(a1 + 76) - v18))) / (f32)((f64)(s32)((v21 - v18)))) * (f32)((f32)((f64)(u32)(byte1(v41))) - (f32)((f64)(u32)(byte1(v40))))) + (f32)((f64)(u32)(byte1(v40)))) << 16);
        v44 = mem<u32>((char*)&G<u8>(0x80524F24) + v34);
        v45 = *((u32*)&G<u8>(0x80524F24) + 12 * v22);
        v84 = hibyte(v44);
        v85 = byte1(v44) | 0x4330000000000000LL;
        v86 = (u8)v44 | 0x4330000000000000LL;
        v87 = hibyte(v45);
        v88 = byte1(v45) | 0x4330000000000000LL;
        v89 = byte2(v45) | 0x4330000000000000LL;
        v90 = (u8)v45 | 0x4330000000000000LL;
        G<s32>(0x80524EE8) = (s16)(s32)(f32)((f32)((f32)((f32)((f64)(s32)((mem<s16>(a1 + 76) - v18))) / (f32)((f64)(s32)((v21 - v18)))) * (f32)((f32)((f64)(u32)((u8)v43)) - (f32)((f64)(u32)((u8)v42)))) + (f32)((f64)(u32)((u8)v42)))
                       | ((s16)(s32)(f32)((f32)((f32)((f32)((f64)(s32)((mem<s16>(a1 + 76) - v18))) / (f32)((f64)(s32)((v21 - v18)))) * (f32)((f32)((f64)(u32)(byte2(v43))) - (f32)((f64)(u32)(byte2(v42))))) + (f32)((f64)(u32)(byte2(v42)))) << 8)
                       | ((s16)(s32)(f32)((f32)((f32)((f32)((f64)(s32)((mem<s16>(a1 + 76) - v18))) / (f32)((f64)(s32)((v21 - v18)))) * (f32)((f32)((f64)(u32)(hibyte(v43))) - (f32)((f64)(u32)(hibyte(v42))))) + (f32)((f64)(u32)(hibyte(v42)))) << 24)
                       | ((s32)(f32)((f32)((f32)((f32)((f64)(s32)((mem<s16>(a1 + 76) - v18))) / (f32)((f64)(s32)((v21 - v18)))) * (f32)((f32)((f64)(u32)(byte1(v43))) - (f32)((f64)(u32)(byte1(v42))))) + (f32)((f64)(u32)(byte1(v42)))) << 16);
        v46 = mem<u32>((char*)&G<u8>(0x80524F28) + v34);
        v47 = *((u32*)&G<u8>(0x80524F28) + 12 * v22);
        v91 = hibyte(v46);
        v92 = byte1(v46) | 0x4330000000000000LL;
        v95 = hibyte(v47);
        v93 = byte2(v46) | 0x4330000000000000LL;
        v94 = (u8)v46 | 0x4330000000000000LL;
        G<s32>(0x80524EEC) = (s16)(s32)(f32)((f32)((f32)((f32)((f64)(s32)((mem<s16>(a1 + 76) - v18))) / (f32)((f64)(s32)((v21 - v18)))) * (f32)((f32)((f64)(u32)((u8)v45)) - (f32)((f64)(u32)((u8)v44)))) + (f32)((f64)(u32)((u8)v44)))
                       | ((s16)(s32)(f32)((f32)((f32)((f32)((f64)(s32)((mem<s16>(a1 + 76) - v18))) / (f32)((f64)(s32)((v21 - v18)))) * (f32)((f32)((f64)(u32)(byte2(v45))) - (f32)((f64)(u32)(byte2(v44))))) + (f32)((f64)(u32)(byte2(v44)))) << 8)
                       | ((s32)(f32)((f32)((f32)((f32)((f64)(s32)((mem<s16>(a1 + 76) - v18))) / (f32)((f64)(s32)((v21 - v18)))) * (f32)((f32)((f64)(u32)(hibyte(v45))) - (f32)((f64)(u32)(hibyte(v44))))) + (f32)((f64)(u32)(hibyte(v44)))) << 24)
                       | ((s32)(f32)((f32)((f32)((f32)((f64)(s32)((mem<s16>(a1 + 76) - v18))) / (f32)((f64)(s32)((v21 - v18)))) * (f32)((f32)((f64)(u32)(byte1(v45))) - (f32)((f64)(u32)(byte1(v44))))) + (f32)((f64)(u32)(byte1(v44)))) << 16);
        G<s32>(0x80524EF0) = (s16)(s32)(f32)((f32)((f32)((f32)((f64)(s32)((mem<s16>(a1 + 76) - v18))) / (f32)((f64)(s32)((v21 - v18)))) * (f32)((f32)((f64)(u32)((u8)v47)) - (f32)((f64)(u32)((u8)v46)))) + (f32)((f64)(u32)((u8)v46)))
                       | ((s16)(s32)(f32)((f32)((f32)((f32)((f64)(s32)((mem<s16>(a1 + 76) - v18))) / (f32)((f64)(s32)((v21 - v18)))) * (f32)((f32)((f64)(u32)(byte2(v47))) - (f32)((f64)(u32)(byte2(v46))))) + (f32)((f64)(u32)(byte2(v46)))) << 8)
                       | ((s32)(f32)((f32)((f32)((f32)((f64)(s32)((mem<s16>(a1 + 76) - v18))) / (f32)((f64)(s32)((v21 - v18)))) * (f32)((f32)((f64)(u32)(hibyte(v47))) - (f32)((f64)(u32)(hibyte(v46))))) + (f32)((f64)(u32)(hibyte(v46)))) << 24)
                       | ((s32)(f32)((f32)((f32)((f32)((f64)(s32)((mem<s16>(a1 + 76) - v18))) / (f32)((f64)(s32)((v21 - v18)))) * (f32)((f32)((f64)(u32)(byte1(v47))) - (f32)((f64)(u32)(byte1(v46))))) + (f32)((f64)(u32)(byte1(v46)))) << 16);
        v48 = (&G<s32>(0x80524F2C))[v34 / 4u];
        v49 = (&G<s32>(0x80524F2C))[12 * v22];
        v96 = hibyte(v48);
        v97 = byte1(v48) | 0x4330000000000000LL;
        v100 = hibyte(v49);
        v98 = byte2(v48) | 0x4330000000000000LL;
        v99 = (u8)v48 | 0x4330000000000000LL;
        G<s32>(0x80524EF8) = mem<u32>((char*)&G<u8>(0x80524F00) + v34 + 8);
        G<s32>(0x80524EF4) = (s16)(s32)(f32)((f32)((f32)((f32)((f64)(s32)((mem<s16>(a1 + 76) - v18))) / (f32)((f64)(s32)((v21 - v18)))) * (f32)((f32)((f64)(u32)((u8)v49)) - (f32)((f64)(u32)((u8)v48)))) + (f32)((f64)(u32)((u8)v48)))
                       | ((s16)(s32)(f32)((f32)((f32)((f32)((f64)(s32)((mem<s16>(a1 + 76) - v18))) / (f32)((f64)(s32)((v21 - v18)))) * (f32)((f32)((f64)(u32)(byte2(v49))) - (f32)((f64)(u32)(byte2(v48))))) + (f32)((f64)(u32)(byte2(v48)))) << 8)
                       | ((s16)(s32)(f32)((f32)((f32)((f32)((f64)(s32)((mem<s16>(a1 + 76) - v18))) / (f32)((f64)(s32)((v21 - v18)))) * (f32)((f32)((f64)(u32)(hibyte(v49))) - (f32)((f64)(u32)(hibyte(v48))))) + (f32)((f64)(u32)(hibyte(v48)))) << 24)
                       | ((s32)(f32)((f32)((f32)((f32)((f64)(s32)((mem<s16>(a1 + 76) - v18))) / (f32)((f64)(s32)((v21 - v18)))) * (f32)((f32)((f64)(u32)(byte1(v49))) - (f32)((f64)(u32)(byte1(v48))))) + (f32)((f64)(u32)(byte1(v48)))) << 16);
        return (s32)&G<s32>(0x80524ED0);
      }
      else
      {
        v25 = (char*)&G<u8>(0x80524F00) + 48 * v19;
        v26 = mem<u32>(reinterpret_cast<u8*>(v25) + 20);
        v27 = mem<u32>(reinterpret_cast<u8*>(v25) + 24);
        v28 = mem<u32>(reinterpret_cast<u8*>(v25) + 28);
        v29 = mem<u32>(reinterpret_cast<u8*>(v25) + 32);
        v30 = mem<u32>(reinterpret_cast<u8*>(v25) + 36);
        v31 = mem<u32>(reinterpret_cast<u8*>(v25) + 40);
        a1 = P(mem<u32>(reinterpret_cast<u8*>(v25) + 44));
        v32 = mem<u32>(reinterpret_cast<u8*>(v25) + 8);
        G<s32>(0x80524ED8) = mem<u32>(reinterpret_cast<u8*>(v25) + 16);
        G<s32>(0x80524EDC) = v26;
        G<s32>(0x80524EE0) = v27;
        G<s32>(0x80524EE4) = v28;
        G<s32>(0x80524EE8) = v29;
        G<s32>(0x80524EEC) = v30;
        G<s32>(0x80524EF0) = v31;
        G<s32>(0x80524EF4) = (s32)a1;
        G<s32>(0x80524EF8) = v32;
      }
    }
  }
  return (s32)a1;
}

// 8004FC60 hokan_fog_key__FP9DEMO_WORK
s32 hokan_fog_key(u8* a1) {
    u32* v1 = nullptr;
    u32* v2 = nullptr;
    s32 v3 = 0;
    s32 v4 = 0;
    u32* v5 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s32 v9 = 0;
    s32 v10 = 0;
    s32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s16 v14 = 0;
    u32* v15 = nullptr;
    s16 v16 = 0;
    s16 v17 = 0;
    s32 v18 = 0;
    s16 v19 = 0;
    s16 v20 = 0;
    s16 v21 = 0;
    s32 v22 = 0;
    char* v23 = nullptr;
    s32 v24 = 0;
    s32 v25 = 0;
    s32 v26 = 0;
    s32 v27 = 0;
    s32 v28 = 0;

  v1 = P(&G<u8>(0x80524F00));
  v2 = P(&G<u8>(0x80524F00));
  v3 = 0;
  v4 = mem<s16>(a1 + 82);
  if ( v4 > 0 )
  {
    while ( mem<s16>(a1 + 76) != *v2 || v2[1] != 13 )
    {
      v2 += 12;
      ++v3;
      if ( !--v4 )
        goto LABEL_6;
    }
    v5 = (u32*)((char*)&G<u8>(0x80524F00) + 48 * v3);
    v6 = v5[4];
    v7 = v5[5];
    v8 = v5[6];
    v9 = v5[7];
    v10 = v5[8];
    v11 = v5[9];
    v12 = v5[10];
    G<s32>(0x80524ECC) = v5[3];
    G<s16>(0x80524EBC) = v6;
    G<s16>(0x80524EBE) = v7;
    G<s16>(0x80524EC0) = v8;
    G<s16>(0x80524EC2) = v9;
    G<s16>(0x80524EC4) = v10;
    G<s16>(0x80524EC6) = v11;
    G<s32>(0x80524EC8) = v12;
  }
LABEL_6:
  v13 = mem<s16>(a1 + 82);
  if ( v3 == v13 )
  {
    v14 = 0;
    v15 = P(&G<u8>(0x80524F00));
    G<s32>(0x80524ECC) = 0;
    v16 = -1;
    v17 = -1;
    v18 = v13;
    if ( v13 > 0 )
    {
      do
      {
        if ( (s32)*v15 < mem<s16>(a1 + 76) && v15[1] == 13 && (s32)*v15 > v16 )
        {
          v16 = *v15;
          v17 = v14;
        }
        v15 += 12;
        ++v14;
        --v18;
      }
      while ( v18 );
    }
    if ( v17 >= 0 )
    {
      v19 = 10000;
      v20 = -1;
      v21 = 0;
      v22 = v13;
      if ( v13 > 0 )
      {
        do
        {
          if ( *v1 > mem<s16>(a1 + 76) && v1[1] == 13 && *v1 < v19 )
          {
            v19 = *v1;
            v20 = v21;
          }
          v1 += 12;
          ++v21;
          --v22;
        }
        while ( v22 );
      }
      if ( v20 < 0 || (a1 = (u8*)&G<u8>(0x80524F00) + 48 * v20, mem<u32>(a1 + 12) != 2) )
      {
        v23 = (char*)&G<u8>(0x80524F00) + 48 * v17;
        v24 = mem<u32>(reinterpret_cast<u8*>(v23) + 20);
        v25 = mem<u32>(reinterpret_cast<u8*>(v23) + 24);
        v26 = mem<u32>(reinterpret_cast<u8*>(v23) + 28);
        v27 = mem<u32>(reinterpret_cast<u8*>(v23) + 32);
        a1 = P(mem<u32>(reinterpret_cast<u8*>(v23) + 36));
        v28 = mem<u32>(reinterpret_cast<u8*>(v23) + 40);
        G<s16>(0x80524EBC) = mem<u32>(reinterpret_cast<u8*>(v23) + 16);
        G<s16>(0x80524EBE) = v24;
        G<s16>(0x80524EC0) = v25;
        G<s16>(0x80524EC2) = v26;
        G<s16>(0x80524EC4) = v27;
        G<s16>(0x80524EC6) = (s16)a1;
        G<s32>(0x80524EC8) = v28;
      }
    }
  }
  return (s32)a1;
}

// 8004FE68 hokan_efc_key__FP9DEMO_WORK
f32 hokan_efc_key(u8* a1) {
    s32 v1 = 0;
    f32* v2 = nullptr;
    u32* v3 = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;
    f32* v7 = nullptr;
    u32 v8 = 0;
    s32 v9 = 0;
    u32 v10 = 0;
    s32 v11 = 0;
    s64 v12 = 0;
    f64 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s16 v16 = 0;
    u32* v17 = nullptr;
    s16 v18 = 0;
    s16 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;
    u32* v22 = nullptr;
    s16 v23 = 0;
    s16 v24 = 0;
    s16 v25 = 0;
    s32 v26 = 0;
    u32* v28 = nullptr;
    u32 v29 = 0;
    f64 v30 = 0;
    s32 v31 = 0;
    s32 v32 = 0;
    s32 v33 = 0;
    f64 v35 = 0;
    f64 v36 = 0;
    f64 v37 = 0;

  v1 = 0;
  v2 = (f32*)&G<u8>(0x80524DCC);
  do
  {
    v3 = P(&G<u8>(0x80524F00));
    v4 = 0;
    v5 = mem<s16>(a1 + 82);
    if ( v5 > 0 )
    {
      while ( mem<s16>(a1 + 76) != *v3 || v3[1] != 12 || v1 != v3[2] )
      {
        v3 += 12;
        ++v4;
        if ( !--v5 )
          goto LABEL_8;
      }
      v7 = (f32*)((char*)&G<u8>(0x80524F00) + 48 * v4);
      v35 = mem<u32>(reinterpret_cast<u8*>(v7) + 24) ^ 0x80000000;
      v8 = mem<u32>(reinterpret_cast<u8*>(v7) + 28) ^ 0x80000000;
      v9 = mem<u32>(reinterpret_cast<u8*>(v7) + 16);
      *v2 = v7[3];
      v10 = mem<u32>(reinterpret_cast<u8*>(v7) + 32) ^ 0x80000000;
      v11 = mem<u32>(reinterpret_cast<u8*>(v7) + 20);
      mem<u16>(reinterpret_cast<u8*>(v2) + 4) = v9;
      v12 = v8 | 0x4330000000000000LL;
      mem<u16>(reinterpret_cast<u8*>(v2) + 6) = v11;
      v13 = (f32)((f64)(s32)((v8) ^ 0x80000000));
      v14 = mem<u32>(reinterpret_cast<u8*>(v7) + 36);
      v2[2] = (f64)(s32)(mem<u32>(reinterpret_cast<u8*>(v7) + 24));
      v15 = mem<u32>(reinterpret_cast<u8*>(v7) + 40);
      v2[3] = (f64)(s32)((v8) ^ 0x80000000);
      v2[4] = (f64)(s32)((v10) ^ 0x80000000);
      mem<u16>(reinterpret_cast<u8*>(v2) + 20) = v14;
      mem<u16>(reinterpret_cast<u8*>(v2) + 22) = v15;
    }
LABEL_8:
    if ( v4 == mem<s16>(a1 + 82) )
    {
      v16 = 0;
      v17 = P(&G<u8>(0x80524F00));
      *v2 = 0.0;
      v18 = -1;
      v19 = -1;
      v20 = mem<s16>(a1 + 82);
      v21 = v20;
      if ( v20 > 0 )
      {
        do
        {
          if ( (s32)*v17 < mem<s16>(a1 + 76) && v17[1] == 12 && v1 == v17[2] && (s32)*v17 > v18 )
          {
            v18 = *v17;
            v19 = v16;
          }
          v17 += 12;
          ++v16;
          --v21;
        }
        while ( v21 );
      }
      if ( v19 >= 0 )
      {
        v22 = P(&G<u8>(0x80524F00));
        v23 = 10000;
        v24 = -1;
        v25 = 0;
        v26 = mem<s16>(a1 + 82);
        if ( v20 > 0 )
        {
          do
          {
            if ( *v22 > mem<s16>(a1 + 76) && v22[1] == 12 && v1 == v22[2] && *v22 < v23 )
            {
              v23 = *v22;
              v24 = v25;
            }
            v22 += 12;
            ++v25;
            --v26;
          }
          while ( v26 );
        }
        if ( v24 < 0 || *((u32*)&G<u8>(0x80524F00) + 12 * v24 + 3) != 2 )
        {
          v28 = (u32*)((char*)&G<u8>(0x80524F00) + 48 * v19);
          v37 = v28[6] ^ 0x80000000;
          v29 = v28[8] ^ 0x80000000;
          v36 = v28[7] ^ 0x80000000;
          v30 = (f32)((f64)(s32)(v28[6]));
          v31 = v28[5];
          mem<u16>(reinterpret_cast<u8*>(v2) + 4) = v28[4];
          mem<u16>(reinterpret_cast<u8*>(v2) + 6) = v31;
          v13 = (f32)((f64)(s32)(v28[7]));
          v32 = v28[9];
          v33 = v28[10];
          v2[2] = v30;
          v2[3] = (f64)(s32)(v28[7]);
          v2[4] = (f64)(s32)((v29) ^ 0x80000000);
          mem<u16>(reinterpret_cast<u8*>(v2) + 20) = v32;
          mem<u16>(reinterpret_cast<u8*>(v2) + 22) = v33;
        }
      }
    }
    ++v1;
    v2 += 6;
  }
  while ( v1 < 10 );
  return (f32)v13;
}

// 80050120 hokan_bgm_key__FP9DEMO_WORK
s32 hokan_bgm_key(u8* a1) {
    u32* v1 = nullptr;
    s32 v2 = 0;
    u32* v3 = nullptr;
    s32 v4 = 0;
    char* v5 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s16 v9 = 0;
    u32* v10 = nullptr;
    s16 v11 = 0;
    s16 v12 = 0;
    s32 v13 = 0;
    s16 v14 = 0;
    s16 v15 = 0;
    s16 v16 = 0;
    s32 v17 = 0;

  v1 = P(&G<u8>(0x80524F00));
  v2 = 0;
  v3 = P(&G<u8>(0x80524F00));
  v4 = mem<s16>(a1 + 82);
  if ( v4 > 0 )
  {
    while ( mem<s16>(a1 + 76) != *v3 || v3[1] != 11 )
    {
      v3 += 12;
      ++v2;
      if ( !--v4 )
        goto LABEL_6;
    }
    v5 = (char*)&G<u8>(0x80524F00) + 48 * v2;
    v6 = mem<u32>(reinterpret_cast<u8*>(v5) + 16);
    v7 = mem<u32>(reinterpret_cast<u8*>(v5) + 12);
    G<s16>(0x805ABD00) = v6;
    G<s32>(0x805ABD04) = v7;
  }
LABEL_6:
  v8 = mem<s16>(a1 + 82);
  if ( v2 == v8 )
  {
    v9 = 0;
    v10 = P(&G<u8>(0x80524F00));
    G<s32>(0x805ABD04) = 0;
    v11 = -1;
    v12 = -1;
    v13 = v8;
    if ( v8 > 0 )
    {
      do
      {
        if ( (s32)*v10 < mem<s16>(a1 + 76) && v10[1] == 11 && (s32)*v10 > v11 )
        {
          v11 = *v10;
          v12 = v9;
        }
        v10 += 12;
        ++v9;
        --v13;
      }
      while ( v13 );
    }
    if ( v12 >= 0 )
    {
      v14 = 10000;
      v15 = -1;
      v16 = 0;
      v17 = v8;
      if ( v8 > 0 )
      {
        do
        {
          if ( *v1 > mem<s16>(a1 + 76) && v1[1] == 11 && *v1 < v14 )
          {
            v14 = *v1;
            v15 = v16;
          }
          v1 += 12;
          ++v16;
          --v17;
        }
        while ( v17 );
      }
      if ( v15 < 0 || (a1 = (u8*)&G<u8>(0x80524F00) + 48 * v15, mem<u32>(a1 + 12) != 2) )
      {
        a1 = (u8*)&G<u8>(0x80524F00) + 48 * v12;
        G<s16>(0x805ABD00) = mem<u32>(a1 + 16);
      }
    }
  }
  return (s32)a1;
}

// 800502A0 hokan_se_key__FP9DEMO_WORK
f32 hokan_se_key(u8* a1) {
    u32* v1 = nullptr;
    s32 v2 = 0;
    u32* v3 = nullptr;
    s32 v4 = 0;
    u32* v5 = nullptr;
    u32 v6 = 0;
    s32 v7 = 0;
    f64 v8 = 0;
    s32 v9 = 0;
    s16 v10 = 0;
    u32* v11 = nullptr;
    s16 v12 = 0;
    s16 v13 = 0;
    s32 v14 = 0;
    s16 v15 = 0;
    s16 v16 = 0;
    s16 v17 = 0;
    s32 v18 = 0;
    u32* v19 = nullptr;
    f64 v21 = 0;
    s64 v22 = 0;
    f64 v23 = 0;
    s64 v24 = 0;
    f64 v25 = 0;

  v1 = P(&G<u8>(0x80524F00));
  v2 = 0;
  v3 = P(&G<u8>(0x80524F00));
  v4 = mem<s16>(a1 + 82);
  if ( v4 > 0 )
  {
    while ( mem<s16>(a1 + 76) != *v3 || v3[1] != 10 )
    {
      v3 += 12;
      ++v2;
      if ( !--v4 )
        goto LABEL_6;
    }
    v5 = (u32*)((char*)&G<u8>(0x80524F00) + 48 * v2);
    v21 = v5[5] ^ 0x80000000;
    v6 = v5[7] ^ 0x80000000;
    v7 = v5[4];
    v23 = v5[6] ^ 0x80000000;
    v8 = (f32)((f64)(s32)(v5[6]));
    G<s32>(0x80524DC8) = v5[3];
    G<s16>(0x80524DB8) = v7;
    G<f32>(0x80524DBC) = (f64)(s32)(v5[5]);
    G<f32>(0x80524DC0) = (f64)(s32)(v5[6]);
    G<f32>(0x80524DC4) = (f64)(s32)((v6) ^ 0x80000000);
  }
LABEL_6:
  v9 = mem<s16>(a1 + 82);
  if ( v2 == v9 )
  {
    v10 = 0;
    v11 = P(&G<u8>(0x80524F00));
    G<s32>(0x80524DC8) = 0;
    v12 = -1;
    v13 = -1;
    v14 = v9;
    if ( v9 > 0 )
    {
      do
      {
        if ( (s32)*v11 < mem<s16>(a1 + 76) && v11[1] == 10 && (s32)*v11 > v12 )
        {
          v12 = *v11;
          v13 = v10;
        }
        v11 += 12;
        ++v10;
        --v14;
      }
      while ( v14 );
    }
    if ( v13 >= 0 )
    {
      v15 = 10000;
      v16 = -1;
      v17 = 0;
      v18 = v9;
      if ( v9 > 0 )
      {
        do
        {
          if ( *v1 > mem<s16>(a1 + 76) && v1[1] == 10 && *v1 < v15 )
          {
            v15 = *v1;
            v16 = v17;
          }
          v1 += 12;
          ++v17;
          --v18;
        }
        while ( v18 );
      }
      if ( v16 < 0 || *((u32*)&G<u8>(0x80524F00) + 12 * v16 + 3) != 2 )
      {
        v19 = (u32*)((char*)&G<u8>(0x80524F00) + 48 * v13);
        v25 = v19[5] ^ 0x80000000;
        v24 = v19[6] ^ 0x80000000 | 0x4330000000000000LL;
        v22 = v19[7] ^ 0x80000000 | 0x4330000000000000LL;
        v8 = (f32)((f64)(s32)(v19[6]));
        G<s16>(0x80524DB8) = v19[4];
        G<f32>(0x80524DBC) = (f64)(s32)(v19[5]);
        G<f32>(0x80524DC0) = (f64)(s32)(v19[6]);
        G<f32>(0x80524DC4) = (f64)(s32)(v19[7]);
      }
    }
  }
  return (f32)v8;
}

// 800504F0 hokan_fcs_key__FP9DEMO_WORK
s32 hokan_fcs_key(u8* a1) {
    u32* v1 = nullptr;
    s32 v2 = 0;
    u32* v3 = nullptr;
    s32 v4 = 0;
    u32* v5 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;
    s16 v8 = 0;
    u32* v9 = nullptr;
    s16 v10 = 0;
    s16 v11 = 0;
    s32 v12 = 0;
    s16 v13 = 0;
    s16 v14 = 0;
    s16 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    s64 v19 = 0;
    f64 v20 = 0;

  v1 = P(&G<u8>(0x80524F00));
  v2 = 0;
  v3 = P(&G<u8>(0x80524F00));
  v4 = mem<s16>(a1 + 82);
  if ( v4 > 0 )
  {
    while ( mem<s16>(a1 + 76) != *v3 || v3[1] != 9 )
    {
      v3 += 12;
      ++v2;
      if ( !--v4 )
        goto LABEL_6;
    }
    v5 = (u32*)((char*)&G<u8>(0x80524F00) + 48 * v2);
    v6 = v5[4];
    v19 = v5[5] ^ 0x80000000 | 0x4330000000000000LL;
    G<s32>(0x80524DB4) = v5[3];
    G<s16>(0x80524DAC) = v6;
    G<f32>(0x80524DB0) = (f64)(s32)(v5[5]);
  }
LABEL_6:
  v7 = mem<s16>(a1 + 82);
  if ( v2 == v7 )
  {
    v8 = 0;
    v9 = P(&G<u8>(0x80524F00));
    G<s32>(0x80524DB4) = 0;
    v10 = -1;
    v11 = -1;
    v12 = v7;
    if ( v7 > 0 )
    {
      do
      {
        if ( (s32)*v9 < mem<s16>(a1 + 76) && v9[1] == 9 && (s32)*v9 > v10 )
        {
          v10 = *v9;
          v11 = v8;
        }
        v9 += 12;
        ++v8;
        --v12;
      }
      while ( v12 );
    }
    if ( v11 >= 0 )
    {
      v13 = 10000;
      v14 = -1;
      v15 = 0;
      v16 = v7;
      if ( v7 > 0 )
      {
        do
        {
          if ( *v1 > mem<s16>(a1 + 76) && v1[1] == 9 && *v1 < v13 )
          {
            v13 = *v1;
            v14 = v15;
          }
          v1 += 12;
          ++v15;
          --v16;
        }
        while ( v16 );
      }
      if ( v14 < 0 || (a1 = (u8*)&G<u8>(0x80524F00) + 48 * v14, mem<u32>(a1 + 12) != 2) )
      {
        v17 = 48 * v11;
        v20 = mem<u32>((char*)&G<u8>(0x80524F00) + v17 + 20) ^ 0x80000000;
        G<s16>(0x80524DAC) = mem<u32>((char*)&G<u8>(0x80524F00) + v17 + 16);
        G<f32>(0x80524DB0) = (f64)(s32)(mem<u32>((char*)&G<u8>(0x80524F00) + v17 + 20));
        return (s32)&G<s16>(0x80524DAC);
      }
    }
  }
  return (s32)a1;
}

// 800506CC hokan_tex_key__FP9DEMO_WORK
s32 hokan_tex_key(u8* a1) {
    u32* v1 = nullptr;
    s32 v2 = 0;
    u32* v3 = nullptr;
    s32 v4 = 0;
    char* v5 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s16 v9 = 0;
    u32* v10 = nullptr;
    s16 v11 = 0;
    s16 v12 = 0;
    s32 v13 = 0;
    s16 v14 = 0;
    s16 v15 = 0;
    s16 v16 = 0;
    s32 v17 = 0;

  v1 = P(&G<u8>(0x80524F00));
  v2 = 0;
  v3 = P(&G<u8>(0x80524F00));
  v4 = mem<s16>(a1 + 82);
  if ( v4 > 0 )
  {
    while ( mem<s16>(a1 + 76) != *v3 || v3[1] != 8 )
    {
      v3 += 12;
      ++v2;
      if ( !--v4 )
        goto LABEL_6;
    }
    v5 = (char*)&G<u8>(0x80524F00) + 48 * v2;
    v6 = mem<u32>(reinterpret_cast<u8*>(v5) + 16);
    v7 = mem<u32>(reinterpret_cast<u8*>(v5) + 12);
    G<s16>(0x80524DA0) = v6;
    G<s32>(0x80524DA8) = v7;
  }
LABEL_6:
  v8 = mem<s16>(a1 + 82);
  if ( v2 == v8 )
  {
    v9 = 0;
    v10 = P(&G<u8>(0x80524F00));
    G<s32>(0x80524DA8) = 0;
    v11 = -1;
    v12 = -1;
    v13 = v8;
    if ( v8 > 0 )
    {
      do
      {
        if ( (s32)*v10 < mem<s16>(a1 + 76) && v10[1] == 8 && (s32)*v10 > v11 )
        {
          v11 = *v10;
          v12 = v9;
        }
        v10 += 12;
        ++v9;
        --v13;
      }
      while ( v13 );
    }
    if ( v12 >= 0 )
    {
      v14 = 10000;
      v15 = -1;
      v16 = 0;
      v17 = v8;
      if ( v8 > 0 )
      {
        do
        {
          if ( *v1 > mem<s16>(a1 + 76) && v1[1] == 8 && *v1 < v14 )
          {
            v14 = *v1;
            v15 = v16;
          }
          v1 += 12;
          ++v16;
          --v17;
        }
        while ( v17 );
      }
      if ( v15 < 0 )
      {
        G<s16>(0x80524DA0) = *((u32*)&G<u8>(0x80524F00) + 12 * v12 + 4);
        return (s32)&G<u8>(0x80520000);
      }
    }
  }
  return (s32)a1;
}

// 80050834 hokan_fad_key__FP9DEMO_WORK
s32 hokan_fad_key(u8* a1) {
    u32* v1 = nullptr;
    s32 v2 = 0;
    u32* v3 = nullptr;
    s32 v4 = 0;
    char* v5 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s16 v9 = 0;
    u32* v10 = nullptr;
    s16 v11 = 0;
    s16 v12 = 0;
    s32 v13 = 0;
    s16 v14 = 0;
    s16 v15 = 0;
    s16 v16 = 0;
    s32 v17 = 0;

  v1 = P(&G<u8>(0x80524F00));
  v2 = 0;
  v3 = P(&G<u8>(0x80524F00));
  v4 = mem<s16>(a1 + 82);
  if ( v4 > 0 )
  {
    while ( mem<s16>(a1 + 76) != *v3 || v3[1] != 7 )
    {
      v3 += 12;
      ++v2;
      if ( !--v4 )
        goto LABEL_6;
    }
    v5 = (char*)&G<u8>(0x80524F00) + 48 * v2;
    v6 = mem<u32>(reinterpret_cast<u8*>(v5) + 16);
    v7 = mem<u32>(reinterpret_cast<u8*>(v5) + 12);
    G<s16>(0x805ABCF8) = v6;
    G<s32>(0x805ABCFC) = v7;
  }
LABEL_6:
  v8 = mem<s16>(a1 + 82);
  if ( v2 == v8 )
  {
    v9 = 0;
    v10 = P(&G<u8>(0x80524F00));
    G<s32>(0x805ABCFC) = 0;
    v11 = -1;
    v12 = -1;
    v13 = v8;
    if ( v8 > 0 )
    {
      do
      {
        if ( (s32)*v10 < mem<s16>(a1 + 76) && v10[1] == 7 && (s32)*v10 > v11 )
        {
          v11 = *v10;
          v12 = v9;
        }
        v10 += 12;
        ++v9;
        --v13;
      }
      while ( v13 );
    }
    if ( v12 >= 0 )
    {
      v14 = 10000;
      v15 = -1;
      v16 = 0;
      v17 = v8;
      if ( v8 > 0 )
      {
        do
        {
          if ( *v1 > mem<s16>(a1 + 76) && v1[1] == 7 && *v1 < v14 )
          {
            v14 = *v1;
            v15 = v16;
          }
          v1 += 12;
          ++v16;
          --v17;
        }
        while ( v17 );
      }
      if ( v15 < 0 || (a1 = (u8*)&G<u8>(0x80524F00) + 48 * v15, mem<u32>(a1 + 12) != 2) )
      {
        a1 = (u8*)&G<u8>(0x80524F00) + 48 * v12;
        G<s16>(0x805ABCF8) = mem<u32>(a1 + 16);
      }
    }
  }
  return (s32)a1;
}

// 800509B4 hokan_vib_key__FP9DEMO_WORK
s32 hokan_vib_key(u8* a1) {
    u32* v1 = nullptr;
    s32 v2 = 0;
    u32* v3 = nullptr;
    s32 v4 = 0;
    char* v5 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s16 v9 = 0;
    u32* v10 = nullptr;
    s16 v11 = 0;
    s16 v12 = 0;
    s32 v13 = 0;
    s16 v14 = 0;
    s16 v15 = 0;
    s16 v16 = 0;
    s32 v17 = 0;

  v1 = P(&G<u8>(0x80524F00));
  v2 = 0;
  v3 = P(&G<u8>(0x80524F00));
  v4 = mem<s16>(a1 + 82);
  if ( v4 > 0 )
  {
    while ( mem<s16>(a1 + 76) != *v3 || v3[1] != 6 )
    {
      v3 += 12;
      ++v2;
      if ( !--v4 )
        goto LABEL_6;
    }
    v5 = (char*)&G<u8>(0x80524F00) + 48 * v2;
    v6 = mem<u32>(reinterpret_cast<u8*>(v5) + 16);
    v7 = mem<u32>(reinterpret_cast<u8*>(v5) + 12);
    G<s16>(0x805ABCF0) = v6;
    G<s32>(0x805ABCF4) = v7;
  }
LABEL_6:
  v8 = mem<s16>(a1 + 82);
  if ( v2 == v8 )
  {
    v9 = 0;
    v10 = P(&G<u8>(0x80524F00));
    G<s32>(0x805ABCF4) = 0;
    v11 = -1;
    v12 = -1;
    v13 = v8;
    if ( v8 > 0 )
    {
      do
      {
        if ( (s32)*v10 < mem<s16>(a1 + 76) && v10[1] == 6 && (s32)*v10 > v11 )
        {
          v11 = *v10;
          v12 = v9;
        }
        v10 += 12;
        ++v9;
        --v13;
      }
      while ( v13 );
    }
    if ( v12 >= 0 )
    {
      v14 = 10000;
      v15 = -1;
      v16 = 0;
      v17 = v8;
      if ( v8 > 0 )
      {
        do
        {
          if ( *v1 > mem<s16>(a1 + 76) && v1[1] == 6 && *v1 < v14 )
          {
            v14 = *v1;
            v15 = v16;
          }
          v1 += 12;
          ++v16;
          --v17;
        }
        while ( v17 );
      }
      if ( v15 < 0 || (a1 = (u8*)&G<u8>(0x80524F00) + 48 * v15, mem<u32>(a1 + 12) != 2) )
      {
        a1 = (u8*)&G<u8>(0x80524F00) + 48 * v12;
        G<s16>(0x805ABCF0) = mem<u32>(a1 + 16);
      }
    }
  }
  return (s32)a1;
}

// 80050B34 hokan_shk_key__FP9DEMO_WORK
s32 hokan_shk_key(u8* a1) {
    u32* v1 = nullptr;
    s32 v2 = 0;
    u32* v3 = nullptr;
    s32 v4 = 0;
    char* v5 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s16 v9 = 0;
    u32* v10 = nullptr;
    s16 v11 = 0;
    s16 v12 = 0;
    s32 v13 = 0;
    s16 v14 = 0;
    s16 v15 = 0;
    s16 v16 = 0;
    s32 v17 = 0;

  v1 = P(&G<u8>(0x80524F00));
  v2 = 0;
  v3 = P(&G<u8>(0x80524F00));
  v4 = mem<s16>(a1 + 82);
  if ( v4 > 0 )
  {
    while ( mem<s16>(a1 + 76) != *v3 || v3[1] != 5 )
    {
      v3 += 12;
      ++v2;
      if ( !--v4 )
        goto LABEL_6;
    }
    v5 = (char*)&G<u8>(0x80524F00) + 48 * v2;
    v6 = mem<u32>(reinterpret_cast<u8*>(v5) + 16);
    v7 = mem<u32>(reinterpret_cast<u8*>(v5) + 12);
    G<s16>(0x805ABCE8) = v6;
    G<s32>(0x805ABCEC) = v7;
  }
LABEL_6:
  v8 = mem<s16>(a1 + 82);
  if ( v2 == v8 )
  {
    v9 = 0;
    v10 = P(&G<u8>(0x80524F00));
    G<s32>(0x805ABCEC) = 0;
    v11 = -1;
    v12 = -1;
    v13 = v8;
    if ( v8 > 0 )
    {
      do
      {
        if ( (s32)*v10 < mem<s16>(a1 + 76) && v10[1] == 5 && (s32)*v10 > v11 )
        {
          v11 = *v10;
          v12 = v9;
        }
        v10 += 12;
        ++v9;
        --v13;
      }
      while ( v13 );
    }
    if ( v12 >= 0 )
    {
      v14 = 10000;
      v15 = -1;
      v16 = 0;
      v17 = v8;
      if ( v8 > 0 )
      {
        do
        {
          if ( *v1 > mem<s16>(a1 + 76) && v1[1] == 5 && *v1 < v14 )
          {
            v14 = *v1;
            v15 = v16;
          }
          v1 += 12;
          ++v16;
          --v17;
        }
        while ( v17 );
      }
      if ( v15 < 0 || (a1 = (u8*)&G<u8>(0x80524F00) + 48 * v15, mem<u32>(a1 + 12) != 2) )
      {
        a1 = (u8*)&G<u8>(0x80524F00) + 48 * v12;
        G<s16>(0x805ABCE8) = mem<u32>(a1 + 16);
      }
    }
  }
  return (s32)a1;
}

// 80050CB4 hokan_cap_key__FP9DEMO_WORK
s32 hokan_cap_key(u8* a1) {
    u32* v1 = nullptr;
    s32 v2 = 0;
    u32* v3 = nullptr;
    s32 v4 = 0;
    char* v5 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s16 v9 = 0;
    u32* v10 = nullptr;
    s16 v11 = 0;
    s16 v12 = 0;
    s32 v13 = 0;
    s16 v14 = 0;
    s16 v15 = 0;
    s16 v16 = 0;
    s32 v17 = 0;

  v1 = P(&G<u8>(0x80524F00));
  v2 = 0;
  v3 = P(&G<u8>(0x80524F00));
  v4 = mem<s16>(a1 + 82);
  if ( v4 > 0 )
  {
    while ( mem<s16>(a1 + 76) != *v3 || v3[1] != 4 )
    {
      v3 += 12;
      ++v2;
      if ( !--v4 )
        goto LABEL_6;
    }
    v5 = (char*)&G<u8>(0x80524F00) + 48 * v2;
    v6 = mem<u32>(reinterpret_cast<u8*>(v5) + 16);
    v7 = mem<u32>(reinterpret_cast<u8*>(v5) + 12);
    G<s16>(0x80524D98) = v6;
    G<s32>(0x80524D9C) = v7;
  }
LABEL_6:
  v8 = mem<s16>(a1 + 82);
  if ( v2 == v8 )
  {
    v9 = 0;
    v10 = P(&G<u8>(0x80524F00));
    G<s32>(0x80524D9C) = 0;
    v11 = -1;
    v12 = -1;
    v13 = v8;
    if ( v8 > 0 )
    {
      do
      {
        if ( (s32)*v10 < mem<s16>(a1 + 76) && v10[1] == 4 && (s32)*v10 > v11 )
        {
          v11 = *v10;
          v12 = v9;
        }
        v10 += 12;
        ++v9;
        --v13;
      }
      while ( v13 );
    }
    if ( v12 >= 0 )
    {
      v14 = 10000;
      v15 = -1;
      v16 = 0;
      v17 = v8;
      if ( v8 > 0 )
      {
        do
        {
          if ( *v1 > mem<s16>(a1 + 76) && v1[1] == 4 && *v1 < v14 )
          {
            v14 = *v1;
            v15 = v16;
          }
          v1 += 12;
          ++v16;
          --v17;
        }
        while ( v17 );
      }
      if ( v15 < 0 || (a1 = (u8*)&G<u8>(0x80524F00) + 48 * v15, mem<u32>(a1 + 12) != 2) )
      {
        G<s16>(0x80524D98) = *((u32*)&G<u8>(0x80524F00) + 12 * v12 + 4);
        return (s32)&G<s32>(0x80524D88);
      }
    }
  }
  return (s32)a1;
}

// 80050E44 hokan_cam_key__FP9DEMO_WORK
s32 hokan_cam_key(u8* a1) {
    u32* v2 = nullptr;
    s32 v3 = 0;
    u32* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    u32 v7 = 0;
    u32 v8 = 0;
    u32 v9 = 0;
    u32 v10 = 0;
    u32 v11 = 0;
    s32 v12 = 0;
    u32 v13 = 0;
    u32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s16 v17 = 0;
    u32* v18 = nullptr;
    s16 v19 = 0;
    s16 v20 = 0;
    s32 v21 = 0;
    u32 v22 = 0;
    s32 v23 = 0;
    u32* v24 = nullptr;
    s16 v25 = 0;
    s16 v26 = 0;
    s16 v27 = 0;
    s32 v28 = 0;
    u32 v29 = 0;
    s32 v30 = 0;
    u32 v31 = 0;
    u32 v32 = 0;
    u32 v33 = 0;
    u32 v34 = 0;
    s32 v35 = 0;
    u32 v36 = 0;
    u32 v37 = 0;
    u32 v38 = 0;
    u32 v39 = 0;
    u32 v40 = 0;
    s32 v41 = 0;
    u32 v42 = 0;
    s32 v43 = 0;
    s32 v44 = 0;
    s32 v45 = 0;
    u32* v46 = nullptr;
    s16 v47 = 0;
    s16 v48 = 0;
    s16 v49 = 0;
    f64 v50 = 0;
    s32 v51 = 0;
    s16 v52 = 0;
    s16 v53 = 0;
    s16 v54 = 0;
    s32 v55 = 0;
    s32 v56 = 0;
    u32 v57 = 0;
    s16 v58 = 0;
    u32 v59 = 0;
    u32 v60 = 0;
    s32 v61 = 0;
    u32 v62 = 0;
    u32 v63 = 0;
    u32 v64 = 0;
    f64 v65 = 0;
    s32 v66 = 0;
    u32 v67 = 0;
    u32 v68 = 0;
    u32 v69 = 0;
    u32 v70 = 0;
    u32 v71 = 0;
    u32 v72 = 0;
    u32 v73 = 0;
    u32 v74 = 0;
    s32 v75 = 0;
    s32 v76 = 0;
    s32 v77 = 0;
    u32 v78 = 0;
    u32 v79 = 0;
    u32 v80 = 0;
    u32 v81 = 0;
    u32 v82 = 0;
    u32 v83 = 0;
    u32 v84 = 0;
    u32 v85 = 0;
    u32 v86 = 0;
    s32 v87 = 0;
    s32 v88 = 0;
    u32 v89 = 0;
    s32 v90 = 0;
    u32 v91 = 0;
    u32 v92 = 0;
    u32 v93 = 0;
    u32 v94 = 0;
    u32 v95 = 0;
    u32 v96 = 0;
    u32 v97 = 0;
    s32 v98 = 0;
    u32 v99 = 0;
    u32 v100 = 0;
    u32 v101 = 0;
    s32 v102 = 0;
    s32 v103 = 0;
    u32 v104 = 0;
    s32 v105 = 0;
    s32 v106 = 0;
    s32 v107 = 0;
    u32 v108 = 0;
    u32 v109 = 0;
    u32 v110 = 0;
    u32 v111 = 0;
    s32 v112 = 0;
    s32 v113 = 0;
    f64 v114 = 0;
    f32 v117 = 0;
    f32 v118 = 0;
    f32 v119 = 0;
    f32 v120 = 0;
    f32 v121 = 0;
    f32 v122 = 0;
    f32 v123 = 0;
    f32 v124 = 0;
    f32 v125 = 0;
    f32 v126 = 0;
    f32 v127 = 0;
    f32 v128 = 0;
    f32 v129 = 0;
    f32 v130 = 0;
    f32 v131 = 0;
    f32 v132 = 0;
    s64 v133 = 0;
    s64 v134 = 0;
    s64 v135 = 0;
    s64 v136 = 0;
    s64 v137 = 0;
    s64 v138 = 0;
    s64 v139 = 0;
    s64 v140 = 0;
    s64 v141 = 0;
    s64 v142 = 0;
    s64 v143 = 0;
    s64 v144 = 0;
    s64 v145 = 0;
    s64 v146 = 0;
    s64 v147 = 0;
    s64 v148 = 0;
    s64 v149 = 0;
    s64 v150 = 0;

  v2 = P(&G<u8>(0x80524F00));
  v3 = 0;
  v4 = P(&G<u8>(0x80524F00));
  v5 = mem<s16>(a1 + 82);
  if ( v5 <= 0 )
  {
LABEL_7:
    v16 = mem<s16>(a1 + 82);
    if ( v3 == v16 )
    {
      v17 = 0;
      v18 = P(&G<u8>(0x80524F00));
      G<s32>(0x80524D60) = 0;
      v19 = -1;
      v20 = -1;
      v21 = v16;
      if ( v16 > 0 )
      {
        do
        {
          if ( (s32)*v18 < mem<s16>(a1 + 76) && v18[1] == 3 && (s32)*v18 > v19 )
          {
            v19 = *v18;
            v20 = v17;
          }
          v18 += 12;
          ++v17;
          --v21;
        }
        while ( v21 );
      }
      if ( v20 >= 0 )
      {
        v22 = 48 * v20;
        v23 = mem<u32>((char*)&G<u8>(0x80524F0C) + v22);
        if ( v23 != 3 )
        {
          v24 = P(&G<u8>(0x80524F00));
          v25 = 10000;
          v26 = -1;
          v27 = 0;
          v28 = v16;
          if ( v16 > 0 )
          {
            do
            {
              if ( *v24 > mem<s16>(a1 + 76) && v24[1] == 3 && *v24 < v25 )
              {
                v25 = *v24;
                v26 = v27;
              }
              v24 += 12;
              ++v27;
              --v28;
            }
            while ( v28 );
          }
          if ( v26 >= 0 && (v29 = 48 * v26, v30 = mem<u32>((char*)&G<u8>(0x80524F0C) + v29), v30 >= 2) )
          {
            if ( v26 >= 0 && v30 == 3 )
            {
              v37 = mem<u32>((char*)&G<u8>(0x80524F00) + v29 + 20) ^ 0x80000000;
              v38 = mem<u32>((char*)&G<u8>(0x80524F00) + v29 + 24) ^ 0x80000000;
              v39 = mem<u32>((char*)&G<u8>(0x80524F00) + v29 + 28) ^ 0x80000000;
              v40 = mem<u32>((char*)&G<u8>(0x80524F00) + v29 + 32) ^ 0x80000000;
              v41 = mem<u32>((char*)&G<u8>(0x80524F00) + v29 + 44);
              v42 = mem<u32>((char*)&G<u8>(0x80524F00) + v29 + 36) ^ 0x80000000;
              a1 = (u8*)(mem<u32>((char*)&G<u8>(0x80524F00) + v29 + 40) ^ 0x80000000);
              v140 = mem<u32>((char*)&G<u8>(0x80524F00) + v29 + 16) ^ 0x80000000;
              G<f32>(0x80524D64) = (f32)(0.1f * (f32)((f32)((f64)mem<s32>((char*)&G<u8>(0x80524F00) + v29 + 16)) - G<f32>(0x80524D64)))
                           + G<f32>(0x80524D64);
              G<f32>(0x80524D68) = (f32)(0.1f * (f32)((f32)((f64)(s32)((v37) ^ 0x80000000)) - G<f32>(0x80524D68)))
                           + G<f32>(0x80524D68);
              G<f32>(0x80524D6C) = (f32)(0.1f * (f32)((f32)((f64)(s32)((v38) ^ 0x80000000)) - G<f32>(0x80524D6C)))
                           + G<f32>(0x80524D6C);
              G<f32>(0x80524D70) = (f32)(0.1f * (f32)((f32)((f64)(s32)((v39) ^ 0x80000000)) - G<f32>(0x80524D70)))
                           + G<f32>(0x80524D70);
              G<f32>(0x80524D74) = (f32)(0.1f * (f32)((f32)((f64)(s32)((v40) ^ 0x80000000)) - G<f32>(0x80524D74)))
                           + G<f32>(0x80524D74);
              G<f32>(0x80524D78) = (f32)(0.1f * (f32)((f32)((f64)(s32)((v42) ^ 0x80000000)) - G<f32>(0x80524D78)))
                           + G<f32>(0x80524D78);
              G<f32>(0x80524D7C) = (f32)(0.1f * (f32)((f32)((f64)(s32)(((u32)a1) ^ 0x80000000)) - G<f32>(0x80524D7C)))
                           + G<f32>(0x80524D7C);
              G<f32>(0x80524D80) = (f32)(0.1f * (f32)((f32)((f64)(s32)(v41)) - G<f32>(0x80524D80)))
                           + G<f32>(0x80524D80);
            }
            else
            {
              v43 = v25;
              v44 = mem<s16>(a1 + 76) - v19;
              v45 = v25 - v19;
              v46 = P(&G<u8>(0x80524F00));
              v140 = v44 ^ 0x80000000;
              v47 = 10000;
              v48 = -1;
              v49 = 0;
              v139 = v45 ^ 0x80000000;
              v50 = (f32)((f32)v44 / (f32)v45);
              v51 = v16;
              if ( v16 > 0 )
              {
                do
                {
                  if ( *v46 > v43 && v46[1] == 3 && *v46 < v47 )
                  {
                    v47 = *v46;
                    v48 = v49;
                  }
                  v46 += 12;
                  ++v49;
                  --v51;
                }
                while ( v51 );
              }
              v52 = -1;
              v53 = -1;
              v54 = 0;
              v55 = v16;
              if ( v16 > 0 )
              {
                do
                {
                  if ( (s32)*v2 < v19 && v2[1] == 3 && (s32)*v2 > v52 )
                  {
                    v52 = *v2;
                    v53 = v54;
                  }
                  v2 += 12;
                  ++v54;
                  --v55;
                }
                while ( v55 );
              }
              if ( v23 == 2 )
              {
                if ( v48 >= 0 && (v75 = 48 * v48, mem<u32>((char*)&G<u8>(0x80524F0C) + v75) == 2) )
                {
                  v86 = (v47 - v52) ^ 0x80000000;
                  v145 = (v19 - v52) ^ 0x80000000;
                  v144 = v86 | 0x4330000000000000LL;
                  v87 = 48 * v53;
                  v88 = mem<u32>((char*)&G<u8>(0x80524F10) + v87);
                  v143 = (v43 - v52) ^ 0x80000000;
                  v89 = v88 ^ 0x80000000;
                  v90 = mem<u32>((char*)&G<u8>(0x80524F14) + v87);
                  v91 = v90 ^ 0x80000000;
                  v92 = mem<u32>((char*)&G<u8>(0x80524F18) + v87) ^ 0x80000000;
                  v93 = mem<u32>((char*)&G<u8>(0x80524F10) + v22) ^ 0x80000000;
                  v94 = mem<u32>((char*)&G<u8>(0x80524F14) + v22) ^ 0x80000000;
                  v95 = mem<u32>((char*)&G<u8>(0x80524F18) + v22) ^ 0x80000000;
                  v142 = v144;
                  v141 = v89 | 0x4330000000000000LL;
                  v140 = v91 | 0x4330000000000000LL;
                  v139 = v92 | 0x4330000000000000LL;
                  v138 = v93 | 0x4330000000000000LL;
                  v137 = v94 | 0x4330000000000000LL;
                  v136 = v95 | 0x4330000000000000LL;
                  v117 = 0.0f;
                  v118 = (f32)((f64)(s32)(v106))
                       / (f32)((f64)(s32)((v111) ^ 0x80000000));
                  v119 = (f32)((f64)(s32)(mem<u32>((char*)&G<u8>(0x80524F18) + v56)))
                       / (f32)((f64)(s32)((v113 - v112)));
                  v120 = 1.0f;
                  v121 = (f64)(s32)((v73) ^ 0x80000000);
                  v122 = (f64)(s32)(v12);
                  v123 = (f64)(s32)((v14) ^ 0x80000000);
                  v124 = (f64)(s32)((v13) ^ 0x80000000);
                  v125 = (f64)(s32)((v11) ^ 0x80000000);
                  v126 = (f64)(s32)((v10) ^ 0x80000000);
                  v58 = 4;
                  v96 = mem<u32>((char*)&G<u8>(0x80524F14) + v29) ^ 0x80000000;
                  v97 = mem<u32>((char*)&G<u8>(0x80524F18) + v29) ^ 0x80000000;
                  v98 = mem<u32>((char*)&G<u8>(0x80524F18) + v75);
                  v99 = mem<u32>((char*)&G<u8>(0x80524F10) + v75) ^ 0x80000000;
                  v100 = mem<u32>((char*)&G<u8>(0x80524F14) + v75) ^ 0x80000000;
                  v135 = mem<u32>((char*)&G<u8>(0x80524F10) + v29) ^ 0x80000000;
                  v134 = v96 | 0x4330000000000000LL;
                  v133 = v97 | 0x4330000000000000LL;
                  v146 = v99 | 0x4330000000000000LL;
                  v147 = v100 | 0x4330000000000000LL;
                  v148 = v98 ^ 0x80000000 | 0x4330000000000000LL;
                  v127 = (f64)(s32)((v9) ^ 0x80000000);
                  v128 = (f64)(s32)((v8) ^ 0x80000000);
                  v129 = (f64)(s32)((v7) ^ 0x80000000);
                  v130 = (f64)(s32)((v110) ^ 0x80000000);
                  v131 = (f64)(s32)((v109) ^ 0x80000000);
                  v132 = (f64)(s32)((v108) ^ 0x80000000);
                  v101 = (mem<s16>(a1 + 76) - v52) ^ 0x80000000;
                  v150 = v142;
                  v149 = v101 | 0x4330000000000000LL;
                  v65 = (f32)((f32)((f64)(s32)((v104) ^ 0x80000000)) / (f32)((f64)(s32)((v113 - v112))));
                }
                else
                {
                  v145 = (v19 - v52) ^ 0x80000000;
                  v144 = (v43 - v52) ^ 0x80000000;
                  v76 = 48 * v53;
                  v77 = mem<u32>((char*)&G<u8>(0x80524F10) + v22);
                  v78 = v77 ^ 0x80000000;
                  v79 = mem<u32>((char*)&G<u8>(0x80524F10) + v76) ^ 0x80000000;
                  v80 = mem<u32>((char*)&G<u8>(0x80524F14) + v76) ^ 0x80000000;
                  v81 = mem<u32>((char*)&G<u8>(0x80524F18) + v76) ^ 0x80000000;
                  v82 = mem<u32>((char*)&G<u8>(0x80524F14) + v22) ^ 0x80000000;
                  v83 = mem<u32>((char*)&G<u8>(0x80524F18) + v22) ^ 0x80000000;
                  v84 = mem<u32>((char*)&G<u8>(0x80524F10) + v29) ^ 0x80000000;
                  v85 = mem<u32>((char*)&G<u8>(0x80524F14) + v29) ^ 0x80000000;
                  v143 = v79 | 0x4330000000000000LL;
                  v142 = v80 | 0x4330000000000000LL;
                  v141 = v81 | 0x4330000000000000LL;
                  v140 = v78 | 0x4330000000000000LL;
                  v139 = v82 | 0x4330000000000000LL;
                  v138 = v83 | 0x4330000000000000LL;
                  v137 = v84 | 0x4330000000000000LL;
                  v136 = v85 | 0x4330000000000000LL;
                  v117 = 0.0f;
                  v118 = (f32)((f64)(s32)(v106))
                       / (f32)((f64)(s32)((v111) ^ 0x80000000));
                  v119 = 1.0f;
                  v121 = (f64)(s32)(mem<u32>((char*)&G<u8>(0x80524F18) + v56));
                  v122 = (f64)(s32)((v113 - v112));
                  v123 = (f64)(s32)((v73) ^ 0x80000000);
                  v124 = (f64)(s32)(v12);
                  v125 = (f64)(s32)((v14) ^ 0x80000000);
                  v126 = (f64)(s32)((v13) ^ 0x80000000);
                  v127 = (f64)(s32)((v11) ^ 0x80000000);
                  v128 = (f64)(s32)((v10) ^ 0x80000000);
                  v58 = 3;
                  v135 = mem<u32>((char*)&G<u8>(0x80524F18) + v29) ^ 0x80000000 | 0x4330000000000000LL;
                  v133 = (u32)v144 | 0x4330000000000000LL;
                  v129 = (f64)(s32)((v9) ^ 0x80000000);
                  v134 = (mem<s16>(a1 + 76) - v52) ^ 0x80000000 | 0x4330000000000000LL;
                  v65 = (f32)((f32)((f64)(s32)((v8) ^ 0x80000000)) / (f32)((f64)(s32)((v7) ^ 0x80000000)));
                }
              }
              else if ( v48 >= 0 && (v56 = 48 * v48, mem<u32>((char*)&G<u8>(0x80524F0C) + v56) == 2) )
              {
                v140 = v45 ^ 0x80000000;
                v139 = (v47 - v19) ^ 0x80000000;
                v66 = *((u32*)&G<u8>(0x80524F10) + 12 * v20);
                v67 = v66 ^ 0x80000000;
                v68 = *((u32*)&G<u8>(0x80524F14) + 12 * v20) ^ 0x80000000;
                v69 = *((u32*)&G<u8>(0x80524F18) + 12 * v20) ^ 0x80000000;
                v70 = mem<u32>((char*)&G<u8>(0x80524F10) + v29) ^ 0x80000000;
                v71 = mem<u32>((char*)&G<u8>(0x80524F14) + v29) ^ 0x80000000;
                v72 = mem<u32>((char*)&G<u8>(0x80524F18) + v29) ^ 0x80000000;
                v73 = mem<u32>((char*)&G<u8>(0x80524F10) + v56) ^ 0x80000000;
                v74 = mem<u32>((char*)&G<u8>(0x80524F14) + v56) ^ 0x80000000;
                v138 = v67 | 0x4330000000000000LL;
                v137 = v68 | 0x4330000000000000LL;
                v136 = v69 | 0x4330000000000000LL;
                v135 = v70 | 0x4330000000000000LL;
                v134 = v71 | 0x4330000000000000LL;
                v133 = v72 | 0x4330000000000000LL;
                v141 = v73 | 0x4330000000000000LL;
                v142 = v74 | 0x4330000000000000LL;
                v117 = 0.0f;
                v118 = (f32)((f64)(s32)(v12))
                     / (f32)((f64)(s32)((v14) ^ 0x80000000));
                v119 = 1.0f;
                v121 = (f64)(s32)((v13) ^ 0x80000000);
                v122 = (f64)(s32)((v11) ^ 0x80000000);
                v123 = (f64)(s32)((v10) ^ 0x80000000);
                v124 = (f64)(s32)((v9) ^ 0x80000000);
                v125 = (f64)(s32)((v8) ^ 0x80000000);
                v126 = (f64)(s32)((v7) ^ 0x80000000);
                v127 = (f64)(s32)((v73) ^ 0x80000000);
                v128 = (f64)(s32)((v113 - v112));
                v58 = 3;
                v143 = mem<u32>((char*)&G<u8>(0x80524F18) + v56) ^ 0x80000000 | 0x4330000000000000LL;
                v145 = (u32)v139 | 0x4330000000000000LL;
                v129 = (f64)(s32)(mem<u32>((char*)&G<u8>(0x80524F18) + v56));
                v144 = (mem<s16>(a1 + 76) - v19) ^ 0x80000000 | 0x4330000000000000LL;
                v65 = (f32)((f32)((f64)(s32)((v111) ^ 0x80000000)) / (f32)((f64)(s32)(v106)));
              }
              else
              {
                v57 = v45 ^ 0x80000000;
                v58 = 2;
                v59 = *((u32*)&G<u8>(0x80524F14) + 12 * v20) ^ 0x80000000;
                v60 = mem<u32>((char*)&G<u8>(0x80524F18) + v22) ^ 0x80000000;
                v61 = mem<u32>((char*)&G<u8>(0x80524F18) + v29);
                v62 = mem<u32>((char*)&G<u8>(0x80524F10) + v29) ^ 0x80000000;
                v63 = mem<u32>((char*)&G<u8>(0x80524F14) + v29) ^ 0x80000000;
                v140 = mem<u32>((char*)&G<u8>(0x80524F10) + v22) ^ 0x80000000;
                v139 = v59 | 0x4330000000000000LL;
                v138 = v60 | 0x4330000000000000LL;
                v137 = v62 | 0x4330000000000000LL;
                v136 = v63 | 0x4330000000000000LL;
                v135 = v61 ^ 0x80000000 | 0x4330000000000000LL;
                v117 = 0.0f;
                v118 = 1.0f;
                v121 = (f64)(s32)(v12);
                v122 = (f64)(s32)((v14) ^ 0x80000000);
                v123 = (f64)(s32)((v13) ^ 0x80000000);
                v124 = (f64)(s32)((v11) ^ 0x80000000);
                v125 = (f64)(s32)((v10) ^ 0x80000000);
                v126 = (f64)(s32)((v9) ^ 0x80000000);
                v64 = (mem<s16>(a1 + 76) - v19) ^ 0x80000000;
                v133 = v57 | 0x4330000000000000LL;
                v134 = v64 | 0x4330000000000000LL;
                v65 = (f32)((f32)((f64)(s32)((v8) ^ 0x80000000)) / (f32)((f64)(s32)((v7) ^ 0x80000000)));
              }
              {
                // Rebuilt from the asm (8005144C..80051AF8): t[] at sp+8, key
                // positions (+16/+20/+24) at sp+0x18 for the key before the
                // previous one (v53), the previous (v20), the next (v26) and the
                // one after it (v48). The branch bodies above only produce dead
                // values (stale operands, separate scalars instead of arrays).
                const s32* key = &G<s32>(0x80524F00);
                const s32 cur = mem<s16>(a1 + 76);
                const bool nextSpline = v48 >= 0 && key[12 * v48 + 3] == 2;
                f32 tk[4] = {0.0f, 0.0f, 0.0f, 0.0f};
                VECTOR3D pts[4] = {};
                s32 ki[4] = {v20, v26, 0, 0};
                s16 pointCount = 2;
                f32 tAt = 0.0f;
                if ( v23 == 2 && nextSpline )
                {
                  pointCount = 4;
                  tk[1] = (f32)(v19 - v52) / (f32)(v47 - v52);
                  tk[2] = (f32)(v43 - v52) / (f32)(v47 - v52);
                  tk[3] = 1.0f;
                  ki[0] = v53; ki[1] = v20; ki[2] = v26; ki[3] = v48;
                  tAt = (f32)(cur - v52) / (f32)(v47 - v52);
                }
                else if ( v23 == 2 )
                {
                  pointCount = 3;
                  tk[1] = (f32)(v19 - v52) / (f32)(v43 - v52);
                  tk[2] = 1.0f;
                  ki[0] = v53; ki[1] = v20; ki[2] = v26;
                  tAt = (f32)(cur - v52) / (f32)(v43 - v52);
                }
                else if ( nextSpline )
                {
                  pointCount = 3;
                  tk[1] = (f32)v45 / (f32)(v47 - v19);
                  tk[2] = 1.0f;
                  ki[0] = v20; ki[1] = v26; ki[2] = v48;
                  tAt = (f32)(cur - v19) / (f32)(v47 - v19);
                }
                else
                {
                  tk[1] = 1.0f;
                  tAt = (f32)(cur - v19) / (f32)v45;
                }
                for ( s32 p = 0; p < pointCount; ++p )
                {
                  pts[p].x = (f32)key[12 * ki[p] + 4];
                  pts[p].y = (f32)key[12 * ki[p] + 5];
                  pts[p].z = (f32)key[12 * ki[p] + 6];
                }
                get_lagrange(tk, pts, pointCount, tAt, &G<f32>(0x80524D64), &G<f32>(0x80524D68), &G<f32>(0x80524D6C));
              }
              v102 = mem<u32>((char*)&G<u8>(0x80524F1C) + v22);
              v103 = mem<u32>((char*)&G<u8>(0x80524F20) + v22);
              v104 = v102 ^ 0x80000000;
              v105 = mem<u32>((char*)&G<u8>(0x80524F1C) + v29) - v102;
              v106 = mem<u32>((char*)&G<u8>(0x80524F24) + v22);
              v107 = mem<u32>((char*)&G<u8>(0x80524F28) + v22);
              v108 = (mem<u32>((char*)&G<u8>(0x80524F20) + v29) - v103) ^ 0x80000000;
              v109 = v103 ^ 0x80000000;
              v110 = (mem<u32>((char*)&G<u8>(0x80524F24) + v29) - v106) ^ 0x80000000;
              v111 = (mem<u32>((char*)&G<u8>(0x80524F28) + v29) - v107) ^ 0x80000000;
              v150 = v105 ^ 0x80000000 | 0x4330000000000000LL;
              v112 = (&G<s32>(0x80524F2C))[v22 / 4];
              v113 = (&G<s32>(0x80524F2C))[v29 / 4];
              v149 = v104 | 0x4330000000000000LL;
              v148 = v108 | 0x4330000000000000LL;
              v147 = v109 | 0x4330000000000000LL;
              v146 = v110 | 0x4330000000000000LL;
              v145 = v106 ^ 0x80000000 | 0x4330000000000000LL;
              v144 = v111 | 0x4330000000000000LL;
              v143 = v107 ^ 0x80000000;
              v142 = (v113 - v112) ^ 0x80000000 | 0x4330000000000000LL;
              G<f32>(0x80524D70) = (f32)((f32)v50 * (f32)((f64)(s32)(v105)))
                           + (f32)((f64)(s32)((v104) ^ 0x80000000));
              v114 = (f32)((f64)(s32)((v113 - v112)));
              G<f32>(0x80524D74) = (f32)((f32)v50 * (f32)((f64)(s32)((v108) ^ 0x80000000)))
                           + (f32)((f64)(s32)((v109) ^ 0x80000000));
              G<f32>(0x80524D78) = (f32)((f32)v50 * (f32)((f64)(s32)((v110) ^ 0x80000000)))
                           + (f32)((f64)(s32)(v106));
              G<f32>(0x80524D7C) = (f32)((f32)v50 * (f32)((f64)(s32)((v111) ^ 0x80000000)))
                           + (f32)((f64)(s32)(v107));
              if ( v114 <= 180.0f )
              {
                if ( v114 < -180.0f )
                  v114 = (f32)((f32)((f64)(s32)((v113 - v112))) + 360.0f);
              }
              else
              {
                v114 = (f32)((f32)((f64)(s32)((v113 - v112))) - 360.0f);
              }
              v150 = v112 ^ 0x80000000;
              a1 = (u8*)&G<s32>(0x80524D60);
              G<f32>(0x80524D80) = (f32)((f32)v114 * (f32)v50) + (f32)((f64)(s32)(v112));
            }
          }
          else
          {
            v31 = mem<u32>((char*)&G<u8>(0x80524F00) + v22 + 20) ^ 0x80000000;
            v32 = mem<u32>((char*)&G<u8>(0x80524F00) + v22 + 24) ^ 0x80000000;
            v33 = mem<u32>((char*)&G<u8>(0x80524F00) + v22 + 28) ^ 0x80000000;
            v34 = mem<u32>((char*)&G<u8>(0x80524F00) + v22 + 32) ^ 0x80000000;
            v35 = mem<u32>((char*)&G<u8>(0x80524F00) + v22 + 44);
            v36 = mem<u32>((char*)&G<u8>(0x80524F00) + v22 + 36) ^ 0x80000000;
            a1 = (u8*)(mem<u32>((char*)&G<u8>(0x80524F00) + v22 + 40) ^ 0x80000000);
            v140 = mem<u32>((char*)&G<u8>(0x80524F00) + v22 + 16) ^ 0x80000000;
            G<f32>(0x80524D64) = (f64)mem<s32>((char*)&G<u8>(0x80524F00) + v22 + 16);
            G<f32>(0x80524D68) = (f64)(s32)((v31) ^ 0x80000000);
            G<f32>(0x80524D6C) = (f64)(s32)((v32) ^ 0x80000000);
            G<f32>(0x80524D70) = (f64)(s32)((v33) ^ 0x80000000);
            G<f32>(0x80524D74) = (f64)(s32)((v34) ^ 0x80000000);
            G<f32>(0x80524D78) = (f64)(s32)((v36) ^ 0x80000000);
            G<f32>(0x80524D7C) = (f64)(s32)(((u32)a1) ^ 0x80000000);
            G<f32>(0x80524D80) = (f64)(s32)(v35);
          }
        }
      }
    }
    goto LABEL_54;
  }
  while ( mem<s16>(a1 + 76) != *v4 || v4[1] != 3 )
  {
    v4 += 12;
    ++v3;
    if ( !--v5 )
      goto LABEL_7;
  }
  v6 = 48 * v3;
  if ( *((u32*)&G<u8>(0x80524F0C) + 12 * v3) != 3 )
  {
    v7 = mem<u32>((char*)&G<u8>(0x80524F00) + v6 + 16) ^ 0x80000000;
    v8 = mem<u32>((char*)&G<u8>(0x80524F00) + v6 + 20) ^ 0x80000000;
    v9 = mem<u32>((char*)&G<u8>(0x80524F00) + v6 + 24) ^ 0x80000000;
    v10 = mem<u32>((char*)&G<u8>(0x80524F00) + v6 + 28) ^ 0x80000000;
    v11 = mem<u32>((char*)&G<u8>(0x80524F00) + v6 + 32) ^ 0x80000000;
    v12 = mem<u32>((char*)&G<u8>(0x80524F00) + v6 + 44);
    v14 = mem<u32>((char*)&G<u8>(0x80524F00) + v6 + 40) ^ 0x80000000;
    v13 = mem<u32>((char*)&G<u8>(0x80524F00) + v6 + 36) ^ 0x80000000;
    v15 = *((u32*)&G<u8>(0x80524F0C) + 12 * v3);
    v133 = v7 | 0x4330000000000000LL;
    v134 = v8 | 0x4330000000000000LL;
    v135 = v9 | 0x4330000000000000LL;
    v136 = v10 | 0x4330000000000000LL;
    v137 = v11 | 0x4330000000000000LL;
    v138 = v13 | 0x4330000000000000LL;
    v139 = v14 | 0x4330000000000000LL;
    v140 = v12 ^ 0x80000000 | 0x4330000000000000LL;
    G<s32>(0x80524D60) = v15;
    G<f32>(0x80524D64) = (f64)(s32)((v7) ^ 0x80000000);
    G<f32>(0x80524D68) = (f64)(s32)((v8) ^ 0x80000000);
    G<f32>(0x80524D6C) = (f64)(s32)((v9) ^ 0x80000000);
    G<f32>(0x80524D70) = (f64)(s32)((v10) ^ 0x80000000);
    G<f32>(0x80524D74) = (f64)(s32)((v11) ^ 0x80000000);
    G<f32>(0x80524D78) = (f64)(s32)((v13) ^ 0x80000000);
    G<f32>(0x80524D7C) = (f64)(s32)((v14) ^ 0x80000000);
    G<f32>(0x80524D80) = (f64)(s32)(v12);
    goto LABEL_7;
  }
LABEL_54:
  return (s32)a1;
}

// 80051CAC hokan_chr_key__FP9DEMO_WORK
f32 hokan_chr_key(u8* a1) {
    f64 v1 = 0;
    s16* v2 = nullptr;
    s32 i = 0;
    u32* v5 = nullptr;
    s32 v6 = 0;
    s32 v7 = 0;
    u32* v9 = nullptr;
    u32 v10 = 0;
    u32 v11 = 0;
    s32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s16 v19 = 0;
    u32* v20 = nullptr;
    s16 v21 = 0;
    s16 v22 = 0;
    s32 v23 = 0;
    s32 v24 = 0;
    u32* v25 = nullptr;
    s16 v26 = 0;
    s16 v27 = 0;
    s16 v28 = 0;
    s32 v29 = 0;
    u32* v30 = nullptr;
    u32* v32 = nullptr;
    u32 v33 = 0;
    u32 v34 = 0;
    f64 v35 = 0;
    s32 v36 = 0;
    s32 v37 = 0;
    s32 v38 = 0;
    u32* v40 = nullptr;
    s32 v41 = 0;
    s32 v42 = 0;
    s32 v43 = 0;
    f64 v44 = 0;
    u32 v45 = 0;
    u32 v46 = 0;
    s32 v47 = 0;
    u32 v48 = 0;
    f64 v49 = 0;
    f64 v50 = 0;
    s64 v51 = 0;
    f64 v52 = 0;
    s32 v53 = 0;
    s32 v54 = 0;
    s32 v55 = 0;
    f64 v57 = 0;
    f64 v58 = 0;
    s64 v59 = 0;
    s64 v60 = 0;
    s64 v61 = 0;
    f64 v62 = 0;
    f64 v63 = 0;
    f64 v64 = 0;
    f64 v65 = 0;

  v2 = (s16*)&G<u8>(0x80523120);
  for ( i = 0; i < mem<s16>(a1 + 68); ++i )
  {
    v5 = P(&G<u8>(0x80524F00));
    v6 = 0;
    v7 = mem<s16>(a1 + 82);
    if ( v7 > 0 )
    {
      while ( mem<s16>(a1 + 76) != *v5 || v5[1] != 2 || i != v5[2] )
      {
        v5 += 12;
        ++v6;
        if ( !--v7 )
          goto LABEL_17;
      }
      v9 = (u32*)((char*)&G<u8>(0x80524F00) + 48 * v6);
      v57 = v9[5] ^ 0x80000000;
      v58 = v9[6] ^ 0x80000000;
      v10 = v9[7] ^ 0x80000000;
      v11 = v9[8] ^ 0x80000000;
      mem<u32>(reinterpret_cast<u8*>(v2) + 8) = v9[3];
      v12 = v9[9];
      mem<u32>(reinterpret_cast<u8*>(v2) + 12) = v9[4];
      mem<f32>(reinterpret_cast<u8*>(v2) + 16) = (f64)(s32)(v9[5]);
      v1 = (f32)((f64)(s32)((v10) ^ 0x80000000));
      mem<f32>(reinterpret_cast<u8*>(v2) + 20) = (f64)(s32)(v9[6]);
      v13 = v9[10];
      mem<f32>(reinterpret_cast<u8*>(v2) + 24) = (f64)(s32)((v10) ^ 0x80000000);
      v14 = v9[11];
      mem<f32>(reinterpret_cast<u8*>(v2) + 28) = (f64)(s32)((v11) ^ 0x80000000);
      v2[40] = v12;
      v2[41] = (v12 >> 28) & 0xF;
      v2[42] = hibyte(v12) & 0xF;
      v2[43] = (v12 >> 20) & 0xF;
      v2[44] = byte1(v12) & 0xF;
      mem<u32>(reinterpret_cast<u8*>(v2) + 96) = v13;
      mem<u32>(reinterpret_cast<u8*>(v2) + 92) = v14;
      if ( mem<u16>(a1 + 78) )
      {
        v15 = mem<u32>(reinterpret_cast<u8*>(v2) + 104);
        v16 = v2[40];
        if ( mem<s16>(v15 + 8) != v16 )
        {
          mem<u16>(v15 + 8) = v16;
          mem<u16>(mem<u32>(reinterpret_cast<u8*>(v2) + 104) + 12) = -9 * (1 - (mem<s32>(reinterpret_cast<u8*>(v2) + 96) >> 1));
          mem<u16>(mem<u32>(reinterpret_cast<u8*>(v2) + 104) + 14) = mem<u32>(reinterpret_cast<u8*>(v2) + 96) & 1;
          set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v2) + 104)));
        }
      }
      else
      {
        mem<u16>(mem<u32>(reinterpret_cast<u8*>(v2) + 104) + 8) = v2[40];
        mem<u16>(mem<u32>(reinterpret_cast<u8*>(v2) + 104) + 12) = 0;
        mem<u16>(mem<u32>(reinterpret_cast<u8*>(v2) + 104) + 14) = mem<u32>(reinterpret_cast<u8*>(v2) + 96) & 1;
        set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v2) + 104)));
      }
      v17 = v2[41];
      switch ( v17 )
      {
        case 1:
          entry_facial(*(u64*)v2, v2[44] | (16 * v2[43]) | (v2[42] << 8) | 0x1000);
          break;
        case 2:
          entry_facial(*(u64*)v2, -1);
          break;
        case 3:
          v18 = mem<u32>(reinterpret_cast<u8*>(v2) + 4);
          G<s32>(0x80524D90) = *(u32*)v2;
          G<s32>(0x80524D94) = v18;
          break;
      }
    }
LABEL_17:
    if ( v6 == mem<s16>(a1 + 82) )
    {
      v19 = 0;
      v20 = P(&G<u8>(0x80524F00));
      mem<u32>(reinterpret_cast<u8*>(v2) + 8) = 0;
      v21 = -1;
      v22 = -1;
      v23 = mem<s16>(a1 + 82);
      v24 = v23;
      if ( v23 > 0 )
      {
        do
        {
          if ( (s32)*v20 < mem<s16>(a1 + 76) && v20[1] == 2 && i == v20[2] && (s32)*v20 > v21 )
          {
            v21 = *v20;
            v22 = v19;
          }
          v20 += 12;
          ++v19;
          --v24;
        }
        while ( v24 );
      }
      if ( v22 >= 0 )
      {
        v25 = P(&G<u8>(0x80524F00));
        v26 = 10000;
        v27 = -1;
        v28 = 0;
        v29 = mem<s16>(a1 + 82);
        if ( v23 > 0 )
        {
          do
          {
            if ( *v25 > mem<s16>(a1 + 76) && v25[1] == 2 && i == v25[2] && *v25 < v26 )
            {
              v26 = *v25;
              v27 = v28;
            }
            v25 += 12;
            ++v28;
            --v29;
          }
          while ( v29 );
        }
        if ( v27 >= 0 && (v30 = (u32*)((char*)&G<u8>(0x80524F00) + 48 * v27), v30[3] == 2) )
        {
          v63 = (mem<s16>(a1 + 76) - v21) ^ 0x80000000;
          v61 = (v26 - v21) ^ 0x80000000 | 0x4330000000000000LL;
          v40 = (u32*)((char*)&G<u8>(0x80524F00) + 48 * v22);
          v41 = v40[5];
          v42 = v40[6];
          v43 = v40[7];
          v44 = (f32)((f32)((f64)(s32)((mem<s16>(a1 + 76) - v21))) / (f32)((f64)(s32)((v26 - v21))));
          v45 = (v30[6] - v42) ^ 0x80000000;
          v46 = (v30[7] - v43) ^ 0x80000000;
          v59 = (v30[5] - v41) ^ 0x80000000 | 0x4330000000000000LL;
          v47 = v40[8];
          v48 = (v30[8] - v47) ^ 0x80000000;
          v49 = 180.0f;
          v50 = (f32)((f32)((f32)((f32)((f64)(s32)((mem<s16>(a1 + 76) - v21))) / (f32)((f64)(s32)((v26 - v21)))) * (f32)((f64)(s32)((v30[5] - v41)))) + (f32)((f64)(s32)(v41)));
          mem<u32>(reinterpret_cast<u8*>(v2) + 12) = v40[4];
          mem<f32>(reinterpret_cast<u8*>(v2) + 16) = v50;
          v64 = v43 ^ 0x80000000;
          v51 = v48 | 0x4330000000000000LL;
          mem<f32>(reinterpret_cast<u8*>(v2) + 20) = (f32)((f32)v44 * (f32)((f64)(s32)((v45) ^ 0x80000000)))
                             + (f32)((f64)(s32)(v42));
          v52 = (f32)((f64)(s32)((v48) ^ 0x80000000));
          mem<f32>(reinterpret_cast<u8*>(v2) + 24) = (f32)((f32)v44 * (f32)((f64)(s32)((v46) ^ 0x80000000)))
                             + (f32)((f64)(s32)(v43));
          if ( v52 <= v49 )
          {
            if ( v52 < -180.0f )
              v52 = (f32)((f32)((f64)(s32)((v48) ^ 0x80000000)) + 360.0f);
          }
          else
          {
            v52 = (f32)((f32)((f64)(s32)((v48) ^ 0x80000000)) - 360.0f);
          }
          v65 = v47 ^ 0x80000000;
          v53 = v40[9];
          v1 = 0.0f;
          v54 = v40[10];
          v55 = v40[11];
          mem<f32>(reinterpret_cast<u8*>(v2) + 28) = (f32)((f32)v52 * (f32)v44) + (f32)((f64)(s32)(v47));
          v2[40] = v53;
          v2[41] = (v53 >> 28) & 0xF;
          v2[42] = hibyte(v53) & 0xF;
          v2[43] = (v53 >> 20) & 0xF;
          v2[44] = byte1(v53) & 0xF;
          mem<u32>(reinterpret_cast<u8*>(v2) + 96) = v54;
          mem<u32>(reinterpret_cast<u8*>(v2) + 92) = v55;
        }
        else
        {
          v32 = (u32*)((char*)&G<u8>(0x80524F00) + 48 * v22);
          v62 = v32[5] ^ 0x80000000;
          v33 = v32[8] ^ 0x80000000;
          v34 = v32[7] ^ 0x80000000;
          v60 = v32[6] ^ 0x80000000 | 0x4330000000000000LL;
          v35 = (f32)((f64)(s32)(v32[5]));
          v36 = v32[9];
          mem<u32>(reinterpret_cast<u8*>(v2) + 12) = v32[4];
          mem<f32>(reinterpret_cast<u8*>(v2) + 16) = v35;
          v1 = (f32)((f64)(s32)((v34) ^ 0x80000000));
          v37 = v32[10];
          mem<f32>(reinterpret_cast<u8*>(v2) + 20) = (f64)(s32)(v32[6]);
          v38 = v32[11];
          mem<f32>(reinterpret_cast<u8*>(v2) + 24) = (f64)(s32)((v34) ^ 0x80000000);
          mem<f32>(reinterpret_cast<u8*>(v2) + 28) = (f64)(s32)((v33) ^ 0x80000000);
          v2[40] = v36;
          v2[41] = (v36 >> 28) & 0xF;
          v2[42] = hibyte(v36) & 0xF;
          v2[43] = (v36 >> 20) & 0xF;
          v2[44] = byte1(v36) & 0xF;
          mem<u32>(reinterpret_cast<u8*>(v2) + 96) = v37;
          mem<u32>(reinterpret_cast<u8*>(v2) + 92) = v38;
        }
      }
    }
    v2 += 56;
  }
  return (f32)v1;
}

// 80052310 hokan_obj_key__FP9DEMO_WORK
f32 hokan_obj_key(u8* a1) {
    f64 v1 = 0;
    s32 v2 = 0;
    f32* v3 = nullptr;
    u32* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    f32* v8 = nullptr;
    u32 v9 = 0;
    s64 v10 = 0;
    f64 v11 = 0;
    u32 v12 = 0;
    f64 v13 = 0;
    s64 v14 = 0;
    s16 v15 = 0;
    u32* v16 = nullptr;
    s16 v17 = 0;
    s16 v18 = 0;
    s32 v19 = 0;
    s32 v20 = 0;
    u32* v21 = nullptr;
    s16 v22 = 0;
    s16 v23 = 0;
    s16 v24 = 0;
    s32 v25 = 0;
    u32* v26 = nullptr;
    s32 v27 = 0;
    u32 v29 = 0;
    f64 v30 = 0;
    u32 v31 = 0;
    f32* v33 = nullptr;
    s32 v34 = 0;
    s32 v35 = 0;
    u32 v36 = 0;
    s32 v37 = 0;
    f64 v38 = 0;
    u32 v39 = 0;
    u32 v40 = 0;
    u32 v41 = 0;
    s32 v42 = 0;
    u32 v43 = 0;
    f64 v44 = 0;
    f64 v45 = 0;
    s64 v46 = 0;
    f64 v47 = 0;
    f64 v49 = 0;
    s64 v50 = 0;
    s64 v51 = 0;
    f64 v52 = 0;
    f64 v53 = 0;
    f64 v54 = 0;

  v2 = 0;
  v3 = (f32*)&G<u8>(0x80521D20);
  while ( v2 < mem<s16>(a1 + 66) )
  {
    v4 = P(&G<u8>(0x80524F00));
    v5 = 0;
    v6 = mem<s16>(a1 + 82);
    if ( v6 > 0 )
    {
      while ( mem<s16>(a1 + 76) != *v4 || v4[1] != 1 || v2 != v4[2] )
      {
        v4 += 12;
        ++v5;
        if ( !--v6 )
          goto LABEL_8;
      }
      v8 = (f32*)((char*)&G<u8>(0x80524F00) + 48 * v5);
      v49 = mem<u32>(reinterpret_cast<u8*>(v8) + 20) ^ 0x80000000;
      v10 = mem<u32>(reinterpret_cast<u8*>(v8) + 24) ^ 0x80000000 | 0x4330000000000000LL;
      v9 = mem<u32>(reinterpret_cast<u8*>(v8) + 28) ^ 0x80000000;
      v11 = (f32)((f64)(s32)(mem<u32>(reinterpret_cast<u8*>(v8) + 20)));
      v12 = mem<u32>(reinterpret_cast<u8*>(v8) + 32) ^ 0x80000000;
      v3[2] = v8[3];
      v13 = (f32)((f64)(s32)(mem<u32>(reinterpret_cast<u8*>(v8) + 24)));
      v3[3] = v8[4];
      v14 = v9 | 0x4330000000000000LL;
      v3[4] = v11;
      v1 = (f32)((f64)(s32)((v9) ^ 0x80000000));
      v3[5] = v13;
      v3[6] = (f64)(s32)((v9) ^ 0x80000000);
      v3[7] = (f64)(s32)((v12) ^ 0x80000000);
    }
LABEL_8:
    if ( v5 == mem<s16>(a1 + 82) )
    {
      v15 = 0;
      v16 = P(&G<u8>(0x80524F00));
      v3[2] = 0.0;
      v17 = -1;
      v18 = -1;
      v19 = mem<s16>(a1 + 82);
      v20 = v19;
      if ( v19 > 0 )
      {
        do
        {
          if ( (s32)*v16 < mem<s16>(a1 + 76) && v16[1] == 1 && v2 == v16[2] && (s32)*v16 > v17 )
          {
            v17 = *v16;
            v18 = v15;
          }
          v16 += 12;
          ++v15;
          --v20;
        }
        while ( v20 );
      }
      if ( v18 >= 0 )
      {
        v21 = P(&G<u8>(0x80524F00));
        v22 = 10000;
        v23 = -1;
        v24 = 0;
        v25 = mem<s16>(a1 + 82);
        if ( v19 > 0 )
        {
          do
          {
            if ( *v21 > mem<s16>(a1 + 76) && v21[1] == 1 && v2 == v21[2] && *v21 < v22 )
            {
              v22 = *v21;
              v23 = v24;
            }
            v21 += 12;
            ++v24;
            --v25;
          }
          while ( v25 );
        }
        if ( v23 >= 0 && (v26 = (u32*)((char*)&G<u8>(0x80524F00) + 48 * v23), v26[3] == 2) )
        {
          v53 = (mem<s16>(a1 + 76) - v17) ^ 0x80000000;
          v51 = (v22 - v17) ^ 0x80000000 | 0x4330000000000000LL;
          v33 = (f32*)((char*)&G<u8>(0x80524F00) + 48 * v18);
          v34 = mem<u32>(reinterpret_cast<u8*>(v33) + 20);
          v35 = mem<u32>(reinterpret_cast<u8*>(v33) + 24);
          v36 = (v26[5] - v34) ^ 0x80000000;
          v37 = mem<u32>(reinterpret_cast<u8*>(v33) + 28);
          v38 = (f32)((f32)((f64)(s32)((mem<s16>(a1 + 76) - v17))) / (f32)((f64)(s32)((v22 - v17))));
          v39 = (v26[6] - v35) ^ 0x80000000;
          v40 = v37 ^ 0x80000000;
          v41 = (v26[7] - v37) ^ 0x80000000;
          v42 = mem<u32>(reinterpret_cast<u8*>(v33) + 32);
          v43 = (v26[8] - v42) ^ 0x80000000;
          v44 = 180.0f;
          v45 = (f32)((f32)((f32)((f32)((f64)(s32)((mem<s16>(a1 + 76) - v17))) / (f32)((f64)(s32)((v22 - v17)))) * (f32)((f64)(s32)((v36) ^ 0x80000000))) + (f32)((f64)(s32)(v34)));
          v3[3] = v33[4];
          v3[4] = v45;
          v46 = v43 | 0x4330000000000000LL;
          v3[5] = (f32)((f32)v38 * (f32)((f64)(s32)((v39) ^ 0x80000000)))
                + (f32)((f64)(s32)(v35));
          v47 = (f32)((f64)(s32)((v43) ^ 0x80000000));
          v3[6] = (f32)((f32)v38 * (f32)((f64)(s32)((v41) ^ 0x80000000)))
                + (f32)((f64)(s32)((v40) ^ 0x80000000));
          if ( v47 <= v44 )
          {
            if ( v47 < -180.0f )
              v47 = (f32)((f32)((f64)(s32)((v43) ^ 0x80000000)) + 360.0f);
          }
          else
          {
            v47 = (f32)((f32)((f64)(s32)((v43) ^ 0x80000000)) - 360.0f);
          }
          v54 = v42 ^ 0x80000000;
          v1 = 0.0f;
          v3[7] = (f32)((f32)v47 * (f32)v38) + (f32)((f64)(s32)(v42));
        }
        else
        {
          v27 = 48 * v18;
          v52 = mem<u32>((char*)&G<u8>(0x80524F00) + v27 + 20) ^ 0x80000000;
          v29 = mem<u32>((char*)&G<u8>(0x80524F00) + v27 + 28) ^ 0x80000000;
          v50 = mem<u32>((char*)&G<u8>(0x80524F00) + v27 + 24) ^ 0x80000000 | 0x4330000000000000LL;
          v30 = (f32)((f64)(s32)(mem<u32>((char*)&G<u8>(0x80524F00) + v27 + 20)));
          v31 = mem<u32>((char*)&G<u8>(0x80524F00) + v27 + 32) ^ 0x80000000;
          v3[3] = mem<f32>((char*)&G<u8>(0x80524F00) + v27 + 16);
          v3[4] = v30;
          v1 = (f32)((f64)(s32)((v29) ^ 0x80000000));
          v3[5] = (f64)(s32)(mem<u32>((char*)&G<u8>(0x80524F00) + v27 + 24));
          v3[6] = (f64)(s32)((v29) ^ 0x80000000);
          v3[7] = (f64)(s32)((v31) ^ 0x80000000);
        }
      }
    }
    v3 += 20;
    ++v2;
  }
  return (f32)v1;
}

// 80052774 hokan_mdl_key__FP9DEMO_WORK
f32 hokan_mdl_key(u8* a1) {
    f64 v1 = 0;
    s32 v2 = 0;
    f32* v3 = nullptr;
    u32* v4 = nullptr;
    s32 v5 = 0;
    s32 v6 = 0;
    f32* v8 = nullptr;
    u32 v9 = 0;
    s64 v10 = 0;
    f64 v11 = 0;
    u32 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s16 v16 = 0;
    u32* v17 = nullptr;
    s16 v18 = 0;
    s16 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;
    u32* v22 = nullptr;
    s16 v23 = 0;
    s16 v24 = 0;
    s16 v25 = 0;
    s32 v26 = 0;
    u32* v27 = nullptr;
    f32* v29 = nullptr;
    u32 v30 = 0;
    f64 v31 = 0;
    u32 v32 = 0;
    s32 v33 = 0;
    s32 v34 = 0;
    s32 v35 = 0;
    f32* v37 = nullptr;
    s32 v38 = 0;
    s32 v39 = 0;
    u32 v40 = 0;
    s32 v41 = 0;
    f64 v42 = 0;
    u32 v43 = 0;
    u32 v44 = 0;
    u32 v45 = 0;
    s32 v46 = 0;
    u32 v47 = 0;
    f64 v48 = 0;
    f64 v49 = 0;
    s64 v50 = 0;
    f64 v51 = 0;
    s32 v52 = 0;
    s32 v53 = 0;
    s32 v54 = 0;
    f64 v56 = 0;
    s64 v57 = 0;
    f64 v58 = 0;
    s64 v59 = 0;
    f64 v60 = 0;
    f64 v61 = 0;
    f64 v62 = 0;

  v2 = 0;
  v3 = (f32*)&G<u8>(0x8051E120);
  while ( v2 < mem<s16>(a1 + 64) )
  {
    v4 = P(&G<u8>(0x80524F00));
    v5 = 0;
    v6 = mem<s16>(a1 + 82);
    if ( v6 > 0 )
    {
      while ( mem<s16>(a1 + 76) != *v4 || v4[1] || v2 != v4[2] )
      {
        v4 += 12;
        ++v5;
        if ( !--v6 )
          goto LABEL_8;
      }
      v8 = (f32*)((char*)&G<u8>(0x80524F00) + 48 * v5);
      v56 = mem<u32>(reinterpret_cast<u8*>(v8) + 20) ^ 0x80000000;
      v10 = mem<u32>(reinterpret_cast<u8*>(v8) + 24) ^ 0x80000000 | 0x4330000000000000LL;
      v9 = mem<u32>(reinterpret_cast<u8*>(v8) + 28) ^ 0x80000000;
      v11 = (f32)((f64)(s32)(mem<u32>(reinterpret_cast<u8*>(v8) + 20)));
      v12 = mem<u32>(reinterpret_cast<u8*>(v8) + 32) ^ 0x80000000;
      v3[2] = v8[3];
      v57 = v9 | 0x4330000000000000LL;
      v13 = mem<u32>(reinterpret_cast<u8*>(v8) + 36);
      v14 = mem<u32>(reinterpret_cast<u8*>(v8) + 40);
      v3[3] = v8[4];
      v3[4] = v11;
      v1 = (f32)((f64)(s32)((v9) ^ 0x80000000));
      v15 = mem<u32>(reinterpret_cast<u8*>(v8) + 44);
      v3[5] = (f64)(s32)(mem<u32>(reinterpret_cast<u8*>(v8) + 24));
      v3[6] = (f64)(s32)((v9) ^ 0x80000000);
      v3[7] = (f64)(s32)((v12) ^ 0x80000000);
      mem<u32>(reinterpret_cast<u8*>(v3) + 80) = v13;
      mem<u32>(reinterpret_cast<u8*>(v3) + 84) = v14;
      mem<u32>(reinterpret_cast<u8*>(v3) + 88) = v15;
    }
LABEL_8:
    if ( v5 == mem<s16>(a1 + 82) )
    {
      v16 = 0;
      v17 = P(&G<u8>(0x80524F00));
      v3[2] = 0.0;
      v18 = -1;
      v19 = -1;
      v20 = mem<s16>(a1 + 82);
      v21 = v20;
      if ( v20 > 0 )
      {
        do
        {
          if ( (s32)*v17 < mem<s16>(a1 + 76) && !v17[1] && v2 == v17[2] && (s32)*v17 > v18 )
          {
            v18 = *v17;
            v19 = v16;
          }
          v17 += 12;
          ++v16;
          --v21;
        }
        while ( v21 );
      }
      if ( v19 >= 0 )
      {
        v22 = P(&G<u8>(0x80524F00));
        v23 = 10000;
        v24 = -1;
        v25 = 0;
        v26 = mem<s16>(a1 + 82);
        if ( v20 > 0 )
        {
          do
          {
            if ( *v22 > mem<s16>(a1 + 76) && !v22[1] && v2 == v22[2] && *v22 < v23 )
            {
              v23 = *v22;
              v24 = v25;
            }
            v22 += 12;
            ++v25;
            --v26;
          }
          while ( v26 );
        }
        if ( v24 >= 0 && (v27 = (u32*)((char*)&G<u8>(0x80524F00) + 48 * v24), v27[3] == 2) )
        {
          v61 = (mem<s16>(a1 + 76) - v18) ^ 0x80000000;
          v59 = (v23 - v18) ^ 0x80000000 | 0x4330000000000000LL;
          v37 = (f32*)((char*)&G<u8>(0x80524F00) + 48 * v19);
          v38 = mem<u32>(reinterpret_cast<u8*>(v37) + 20);
          v39 = mem<u32>(reinterpret_cast<u8*>(v37) + 24);
          v40 = (v27[5] - v38) ^ 0x80000000;
          v41 = mem<u32>(reinterpret_cast<u8*>(v37) + 28);
          v42 = (f32)((f32)((f64)(s32)((mem<s16>(a1 + 76) - v18))) / (f32)((f64)(s32)((v23 - v18))));
          v43 = (v27[6] - v39) ^ 0x80000000;
          v44 = v41 ^ 0x80000000;
          v45 = (v27[7] - v41) ^ 0x80000000;
          v46 = mem<u32>(reinterpret_cast<u8*>(v37) + 32);
          v47 = (v27[8] - v46) ^ 0x80000000;
          v48 = 180.0f;
          v49 = (f32)((f32)((f32)((f32)((f64)(s32)((mem<s16>(a1 + 76) - v18))) / (f32)((f64)(s32)((v23 - v18)))) * (f32)((f64)(s32)((v40) ^ 0x80000000))) + (f32)((f64)(s32)(v38)));
          v3[3] = v37[4];
          v3[4] = v49;
          v50 = v47 | 0x4330000000000000LL;
          v3[5] = (f32)((f32)v42 * (f32)((f64)(s32)((v43) ^ 0x80000000)))
                + (f32)((f64)(s32)(v39));
          v51 = (f32)((f64)(s32)((v47) ^ 0x80000000));
          v3[6] = (f32)((f32)v42 * (f32)((f64)(s32)((v45) ^ 0x80000000)))
                + (f32)((f64)(s32)((v44) ^ 0x80000000));
          if ( v51 <= v48 )
          {
            if ( v51 < -180.0f )
              v51 = (f32)((f32)((f64)(s32)((v47) ^ 0x80000000)) + 360.0f);
          }
          else
          {
            v51 = (f32)((f32)((f64)(s32)((v47) ^ 0x80000000)) - 360.0f);
          }
          v62 = v46 ^ 0x80000000;
          v1 = 0.0f;
          v52 = mem<u32>(reinterpret_cast<u8*>(v37) + 36);
          v53 = mem<u32>(reinterpret_cast<u8*>(v37) + 40);
          v54 = mem<u32>(reinterpret_cast<u8*>(v37) + 44);
          v3[7] = (f32)((f32)v51 * (f32)v42) + (f32)((f64)(s32)(v46));
          mem<u32>(reinterpret_cast<u8*>(v3) + 80) = v52;
          mem<u32>(reinterpret_cast<u8*>(v3) + 84) = v53;
          mem<u32>(reinterpret_cast<u8*>(v3) + 88) = v54;
        }
        else
        {
          v29 = (f32*)((char*)&G<u8>(0x80524F00) + 48 * v19);
          v60 = mem<u32>(reinterpret_cast<u8*>(v29) + 20) ^ 0x80000000;
          v30 = mem<u32>(reinterpret_cast<u8*>(v29) + 28) ^ 0x80000000;
          v58 = mem<u32>(reinterpret_cast<u8*>(v29) + 24) ^ 0x80000000;
          v31 = (f32)((f64)(s32)(mem<u32>(reinterpret_cast<u8*>(v29) + 20)));
          v32 = mem<u32>(reinterpret_cast<u8*>(v29) + 32) ^ 0x80000000;
          v33 = mem<u32>(reinterpret_cast<u8*>(v29) + 36);
          v34 = mem<u32>(reinterpret_cast<u8*>(v29) + 40);
          v3[3] = v29[4];
          v35 = mem<u32>(reinterpret_cast<u8*>(v29) + 44);
          v3[4] = v31;
          v1 = (f32)((f64)(s32)((v30) ^ 0x80000000));
          v3[5] = (f64)(s32)(mem<u32>(reinterpret_cast<u8*>(v29) + 24));
          v3[6] = (f64)(s32)((v30) ^ 0x80000000);
          v3[7] = (f64)(s32)((v32) ^ 0x80000000);
          mem<u32>(reinterpret_cast<u8*>(v3) + 80) = v33;
          mem<u32>(reinterpret_cast<u8*>(v3) + 84) = v34;
          mem<u32>(reinterpret_cast<u8*>(v3) + 88) = v35;
        }
      }
    }
    v3 += 24;
    ++v2;
  }
  return (f32)v1;
}

// 80052C20 do_cel__FP9DEMO_WORK
s32 do_cel(u8* a1) {
    s32 result = 0;
    s32 v2 = 0;
    u64 v3 = 0;

  result = (s32)&G<u8>(0x80520000);
  v2 = G<s32>(0x80524EF8);
  if ( G<s32>(0x80524EF8) )
  {
    if ( G<s32>(0x80524EF8) <= 3 )
    {
      G<f32>(0x8052ECA0) = 320.0f;
      G<f32>(0x8052ECA4) = 0.0f;
      G<f32>(0x8052ECA8) = 0.0f;
      G<s32>(0x8052ECAC) = G<s32>(0x80524EDC);
      G<f32>(0x8052ECB0) = 1.0f;
      G<f32>(0x8052ECB4) = 0.0f;
      G<f32>(0x8052ECB8) = 320.0f;
      G<f32>(0x8052ECBC) = 224.0f;
      G<f32>(0x8052ECC0) = 0.0f;
      G<s32>(0x8052ECC4) = 0;
      G<f32>(0x8052ECC8) = 1.0f;
      G<f32>(0x8052ECCC) = 1.0f;
      G<f32>(0x8052ECD0) = 0.0f;
      G<f32>(0x8052ECD4) = 0.0f;
      G<f32>(0x8052ECD8) = 0.0f;
      G<s32>(0x8052ECDC) = G<s32>(0x80524ED8);
      G<f32>(0x8052ECE0) = 0.0f;
      G<f32>(0x8052ECE4) = 0.0f;
      G<f32>(0x8052ECE8) = 0.0f;
      G<f32>(0x8052ECEC) = 224.0f;
      G<f32>(0x8052ECF0) = 0.0f;
      G<s32>(0x8052ECF4) = G<s32>(0x80524EE4);
      G<f32>(0x8052ECF8) = 0.0f;
      G<f32>(0x8052ECFC) = 1.0f;
      G<f32>(0x8052ED00) = 320.0f;
      G<f32>(0x8052ED04) = 0.0f;
      G<f32>(0x8052ED08) = 0.0f;
      G<s32>(0x8052ED0C) = G<s32>(0x80524EDC);
      G<f32>(0x8052ED10) = 0.0f;
      G<f32>(0x8052ED14) = 0.0f;
      G<f32>(0x8052ED18) = 640.0f;
      G<f32>(0x8052ED1C) = 0.0f;
      G<f32>(0x8052ED20) = 0.0f;
      G<s32>(0x8052ED24) = G<s32>(0x80524EE0);
      G<f32>(0x8052ED28) = 1.0f;
      G<f32>(0x8052ED2C) = 0.0f;
      G<f32>(0x8052ED30) = 320.0f;
      G<f32>(0x8052ED34) = 224.0f;
      G<f32>(0x8052ED38) = 0.0f;
      G<s32>(0x8052ED3C) = 0;
      G<f32>(0x8052ED40) = 0.0f;
      G<f32>(0x8052ED44) = 1.0f;
      G<f32>(0x8052ED48) = 640.0f;
      G<f32>(0x8052ED4C) = 224.0f;
      G<f32>(0x8052ED50) = 0.0f;
      G<s32>(0x8052ED54) = G<s32>(0x80524EE8);
      G<f32>(0x8052ED58) = 1.0f;
      G<f32>(0x8052ED5C) = 1.0f;
      G<f32>(0x8052ED60) = 0.0f;
      G<f32>(0x8052ED64) = 224.0f;
      G<f32>(0x8052ED68) = 0.0f;
      G<s32>(0x8052ED6C) = G<s32>(0x80524EE4);
      G<f32>(0x8052ED70) = 0.0f;
      G<f32>(0x8052ED74) = 0.0f;
      G<f32>(0x8052ED78) = 320.0f;
      G<f32>(0x8052ED7C) = 224.0f;
      G<f32>(0x8052ED80) = 0.0f;
      G<s32>(0x8052ED84) = 0;
      G<f32>(0x8052ED88) = 1.0f;
      G<f32>(0x8052ED8C) = 0.0f;
      G<f32>(0x8052ED90) = 0.0f;
      G<f32>(0x8052ED94) = 448.0f;
      G<f32>(0x8052ED98) = 0.0f;
      G<s32>(0x8052ED9C) = G<s32>(0x80524EEC);
      G<f32>(0x8052EDA0) = 0.0f;
      G<f32>(0x8052EDA4) = 1.0f;
      G<f32>(0x8052EDA8) = 320.0f;
      G<f32>(0x8052EDAC) = 448.0f;
      G<f32>(0x8052EDB0) = 0.0f;
      G<s32>(0x8052EDB4) = G<s32>(0x80524EF0);
      G<f32>(0x8052EDB8) = 1.0f;
      G<f32>(0x8052EDBC) = 1.0f;
      G<f32>(0x8052EDC0) = 640.0f;
      G<f32>(0x8052EDC4) = 224.0f;
      G<f32>(0x8052EDC8) = 0.0f;
      G<s32>(0x8052EDCC) = G<s32>(0x80524EE8);
      G<f32>(0x8052EDD0) = 1.0f;
      G<f32>(0x8052EDD4) = 0.0f;
      G<f32>(0x8052EDD8) = 640.0f;
      G<f32>(0x8052EDDC) = 448.0f;
      G<f32>(0x8052EDE0) = 0.0f;
      G<s32>(0x8052EDE4) = G<s32>(0x80524EF4);
      G<f32>(0x8052EDE8) = 1.0f;
      G<f32>(0x8052EDEC) = 1.0f;
      G<f32>(0x8052EDF0) = 320.0f;
      G<f32>(0x8052EDF4) = 224.0f;
      G<f32>(0x8052EDF8) = 0.0f;
      G<s32>(0x8052EDFC) = 0;
      G<f32>(0x8052EE00) = 0.0f;
      G<f32>(0x8052EE04) = 0.0f;
      G<f32>(0x8052EE08) = 320.0f;
      G<f32>(0x8052EE0C) = 448.0f;
      G<f32>(0x8052EE10) = 0.0f;
      G<s32>(0x8052EE14) = G<s32>(0x80524EF0);
      G<f32>(0x8052EE18) = 0.0f;
      G<f32>(0x8052EE1C) = 1.0f;
      v3 = name2id("white");
      disp_free_sprite(P((u8*)&G<f32>(0x8052ECA0)), 4, v3, rds32(gc<u8>(0x802C3BB8) + 4 * (v2)), 6);
  return 0;
    }
    else
    {
      disp_panel(0, 0, 640, 448, G<s32>(0x80524ED8), rds32(gc<u8>(0x802C3BB8) + 4 * (G<s32>(0x80524EF8))), 6);
  return 0;
    }
  }
  return result;
}

// 80052E88 disp_tex__FP9DEMO_WORK
s32 disp_tex(u8* a1) {
    u64 v1 = 0;

  if ( mem<u16>(a1 + 74) )
  {
    a1 = (u8*)&G<s16>(0x80524DA0);
    if ( G<s16>(0x80524DA0) >= 0 )
    {
      if ( G<s32>(0x80524DA8) == 1 )
      {
        G<s16>(0x80524DA4) = 6;
      }
      else if ( G<s32>(0x80524DA8) == 2 )
      {
        G<s16>(0x80524DA4) = -1;
      }
      G<f32>(0x8052EC40) = 0.0f;
      G<f32>(0x8052EC44) = 0.0f;
      G<f32>(0x8052EC48) = 0.0f;
      G<s32>(0x8052EC4C) = -1;
      G<f32>(0x8052EC50) = 0.0f;
      G<f32>(0x8052EC54) = 0.0f;
      G<f32>(0x8052EC58) = 640.0f;
      G<f32>(0x8052EC5C) = 0.0f;
      G<f32>(0x8052EC60) = 0.0f;
      G<s32>(0x8052EC64) = -1;
      G<f32>(0x8052EC68) = 1.0f;
      G<f32>(0x8052EC6C) = 0.0f;
      G<f32>(0x8052EC70) = 0.0f;
      G<f32>(0x8052EC74) = 448.0f;
      G<f32>(0x8052EC78) = 0.0f;
      G<s32>(0x8052EC7C) = -1;
      G<f32>(0x8052EC80) = 0.0f;
      G<f32>(0x8052EC84) = 1.0f;
      G<f32>(0x8052EC88) = 640.0f;
      G<f32>(0x8052EC8C) = 448.0f;
      G<f32>(0x8052EC90) = 0.0f;
      G<s32>(0x8052EC94) = -1;
      G<f32>(0x8052EC98) = 1.0f;
      G<f32>(0x8052EC9C) = 1.0f;
      v1 = get_texture_id(G<s16>(0x80524DA2) + G<s16>(0x80524DA0));
      disp_free_sprite(P((u8*)&G<f32>(0x8052EC40)), 1, v1, 17, G<s16>(0x80524DA4));
  return 0;
    }
  }
  return (s32)a1;
}

// 80052FAC do_fad__FP9DEMO_WORK
s32 do_fad(u8* a1) {
  if ( G<s32>(0x805ABCFC) && mem<u32>(a1 + 84) )
  {
    switch ( G<s16>(0x805ABCF8) )
    {
      case 0:
        set_fade_prio(5);
        set_fade_in_fast();
        break;
      case 1:
        set_fade_color(0, 0, 0);
        set_fade_prio(5);
        set_fade_out_fast();
        break;
      case 2:
        set_fade_color(0xFFu, 0xFFu, 0xFFu);
        set_fade_prio(5);
        set_fade_out_fast();
        break;
      case 3:
        set_fade_prio(5);
        set_fade_in2();
        break;
      case 4:
        set_fade_color(0, 0, 0);
        set_fade_prio(5);
        set_fade_out2();
        break;
      case 5:
        set_fade_color(0xFFu, 0xFFu, 0xFFu);
        set_fade_prio(5);
        set_fade_out2();
        break;
      case 6:
        set_fade_prio(5);
        set_fade_in();
        break;
      case 7:
        set_fade_color(0, 0, 0);
        set_fade_prio(5);
        set_fade_out();
        break;
      case 8:
        set_fade_color(0xFFu, 0xFFu, 0xFFu);
        set_fade_prio(5);
        set_fade_out();
        break;
      default:
        return (s32)a1;
    }
  }
  return (s32)a1;
}

// 800530F8 disp_chr_list__FP9DEMO_WORK
s32 disp_chr_list(u8* a1) {
    s16* v1 = nullptr;
    u8* v2 = nullptr;
    s32 i = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    s32 v7 = 0;
    s32 v8 = 0;
    s16 v9 = 0;
    s16 v10 = 0;
    u64 v11 = 0;
    u64 v12 = 0;
    f32 v14 = 0;
    u32 v15 = 0;
    s32 v17 = 0;

  v1 = (s16*)&G<u8>(0x80523120);
  v2 = a1;
  for ( i = 0; i < at<s16>(v2, 68); ++i )
  {
    v4 = mem<u32>(reinterpret_cast<u8*>(v1) + 92);
    if ( v4 == 1 || v4 == 2 && (a1 = (u8*)&G<u8>(0x804A0000), ((&g_frameCount)[0] & 7) == 0) )
      do_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v1) + 104)));
    if ( mem<u32>(reinterpret_cast<u8*>(v1) + 12) )
    {
      v15 = at<u32>(v2, 96);
      if ( v15 == -1 )
        clg_floor_check(mem<f32>(reinterpret_cast<u8*>(v1) + 16), mem<f32>(reinterpret_cast<u8*>(v1) + 24), P(&v14), nullptr, P(&v15));
      v5 = mem<u32>(reinterpret_cast<u8*>(v1) + 12);
      if ( v5 == 2 )
      {
        v6 = v1[50];
        v7 = 17;
        v15 = v6 | 0xFFFFFF00;
        if ( v6 < 255 )
          v7 = 19;
        v8 = v7;
        v9 = v1[50] + 16;
        v1[50] = v9;
        if ( v9 > 255 )
          v1[50] = 255;
      }
      else if ( v5 == 3 )
      {
        a1 = (u8*)v1[50];
        v15 = (u32)a1 | 0xFFFFFF00;
        if ( !a1 )
          goto LABEL_23;
        v10 = (u16)a1 - 16;
        v8 = 19;
        v1[50] = v10;
        if ( v10 < 0 )
          v1[50] = 0;
      }
      else if ( g_gameMode2 == 24 && (v11 = name2id("d04_1"), *(u64*)v1 == v11) )
      {
        unit_matrix(P(&G<u8>(0x80524CD0)));
        scale_matrix(0.9f, 0.99f, 0.9f, P(&G<u8>(0x80524CD0)));
        v17 = (s32)((f32)(65536.0f * mem<f32>(reinterpret_cast<u8*>(v1) + 28)) / 360.0);
        rot_y_matrix(v17, P(&G<u8>(0x80524CD0)));
        trans_matrix(mem<f32>(reinterpret_cast<u8*>(v1) + 16), mem<f32>(reinterpret_cast<u8*>(v1) + 20), mem<f32>(reinterpret_cast<u8*>(v1) + 24), P(&G<u8>(0x80524CD0)));
        v12 = name2id("t03");
        disp_eob( P(&G<u8>(0x80524CD0)), P((u8*)(mem<u32>(reinterpret_cast<u8*>(v1) + 104) + 3864)), v12, g_plFloorColor, 17, 13);
        v8 = 117;
      }
      else
      {
        v8 = 17;
        v1[50] = 0;
      }
      unit_matrix(P((u8*)v1 + 32));
      v17 = (s32)((f32)(65536.0f * mem<f32>(reinterpret_cast<u8*>(v1) + 28)) / 360.0);
      rot_y_matrix(v17, P((u8*)v1 + 32));
      trans_matrix(mem<f32>(reinterpret_cast<u8*>(v1) + 16), mem<f32>(reinterpret_cast<u8*>(v1) + 20), mem<f32>(reinterpret_cast<u8*>(v1) + 24), P((u8*)v1 + 32));
      disp_selecteob( P((u8*)v1 + 32), P((u8*)(mem<u32>(reinterpret_cast<u8*>(v1) + 104) + 792)), P((u8*)(mem<u32>(reinterpret_cast<u8*>(v1) + 104) + 3864)), *(u64*)v1, v15, v8, 13);
    }
LABEL_23:
    v1 += 56;
  }
  return (s32)a1;
}

// 80053384 load_key__FP9DEMO_WORK
s32 load_key(u8* a1) {
    u8* v1 = nullptr;
    char* v2 = nullptr;
    char* v3 = nullptr;
    s32 i = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    u32* v7 = nullptr;
    s32 v9 = 0;

  v1 = a1;
  if ( !G<u8>(0x805ABD14) )
  {
    a1 = nullptr;
    G<s32>(0x805ABD10) = 0;
    G<u8>(0x805ABD14) = 1;
  }
  if ( v1[3] == 1 )
  {
    a1 = (u8*)load_sync(0);
    if ( !a1 )
    {
      v2 = (char*)sgets(P(&G<u8>(0x8052EB40)), P((char*)G<s32>(0x805ABD0C)), P((char*)G<s32>(0x805ABD0C)), G<s32>(0x805ABD10));
      std::sscanf(reinterpret_cast<char*>(&G<u8>(0x8052EB40)), "FRAME MAX %4d", &v9);
      at<u16>(v1, 80) = v9;
      v3 = (char*)&G<u8>(0x80524F00);
      for ( i = 0; i < 832; ++i )
      {
        v2 = (char*)sgets(P(&G<u8>(0x8052EB40)), P(v2), P((char*)G<s32>(0x805ABD0C)), G<s32>(0x805ABD10));
        if ( !v2 )
          break;
        std::sscanf(reinterpret_cast<char*>(&G<u8>(0x8052EB40)), "%12d,%12d,%12d,%12d,%12d,%12d,%12d,%12d,%12d,%12d,%12d,%12d,", v3, v3 + 4, v3 + 8, v3 + 12, v3 + 16, v3 + 20, v3 + 24, v3 + 28, v3 + 32, v3 + 36, v3 + 40, v3 + 44);
        v3 += 48;
      }
      v5 = 831;
      v6 = 104;
      v7 = P(&G<u8>(0x8052EAD0));
      do
      {
        if ( *v7 != -1 )
          break;
        --v5;
        if ( *(v7 - 12) != -1 )
          break;
        --v5;
        if ( *(v7 - 24) != -1 )
          break;
        --v5;
        if ( *(v7 - 36) != -1 )
          break;
        --v5;
        if ( *(v7 - 48) != -1 )
          break;
        --v5;
        if ( *(v7 - 60) != -1 )
          break;
        --v5;
        if ( *(v7 - 72) != -1 )
          break;
        --v5;
        if ( *(v7 - 84) != -1 )
          break;
        v7 -= 96;
        --v5;
        --v6;
      }
      while ( v6 );
      at<u16>(v1, 82) = v5 + 1;
      a1 = (u8*)v1[3];
      v1[3] = (u8)a1 + 1;
    }
  }
  else if ( !v1[3] )
  {
    G<u8*>(0x805ABD0C) = alloc_arc_memory(g_word21CE, 0x20000);
    ++g_word21CE;
    G<s32>(0x805ABD10) = load_file(gc_str(rd32(rd32(gc<u8>(0x802C3958) + 4 * g_gameMode2) + 16)), G<char*>(0x805ABD0C));
    a1 = (u8*)v1[3];
    v1[3] = (u8)a1 + 1;
  }
  return (s32)a1;
}

// 800535F4 demo__FP7task_st
void demo(task_st* t) {
    u8* v5 = nullptr;
    s8 v6 = 0;
    s32 result = 0;
    f64 v8 = 0;
    u8* v9 = nullptr;
    s16 v10 = 0;
    char* v11 = nullptr;
    u8* k = nullptr;
    s32 v13 = 0;
    s16 v14 = 0;
    s16 v15 = 0;
    s32 v16 = 0;
    f64 v17 = 0;
    s32* v18 = nullptr;
    s32 mdl_id__Fs = 0;
    s32 v20 = 0;
    s32 v21 = 0;
    f64 v22 = 0;
    s32* v23 = nullptr;
    s32 obj_id__Fs = 0;
    s32 v25 = 0;
    char* v26 = nullptr;
    s32 v27 = 0;
    f64 v28 = 0;
    s32 chr_id__Fs = 0;
    s32 v30 = 0;
    f64 v31 = 0;
    f64 v32 = 0;
    s64 v33 = 0;
    f64 v34 = 0;
    f32* v35 = nullptr;
    s32 v36 = 0;
    s16* v37 = nullptr;
    s32 v38 = 0;
    u32* v39 = nullptr;
    s32 v40 = 0;
    s32 v41 = 0;
    s32 v42 = 0;
    u64 v43 = 0;
    f64 v44 = 0;
    f64 v45 = 0;
    f64 v46 = 0;
    f64 v47 = 0;
    s16 atan2__Fff = 0;
    s16 v49 = 0;
    f64 v50 = 0;
    char* v51 = nullptr;
    s32 i = 0;
    s32 v53 = 0;
    s32 v54 = 0;
    char* v55 = nullptr;
    s32 j = 0;
    s32 v57 = 0;
    s32 v58 = 0;
    s32* v59 = nullptr;
    s16 v60 = 0;
    f64 v61 = 0;
    s32 v62 = 0;
    s32 v63 = 0;
    char* v64 = nullptr;
    s32 v65 = 0;
    s32* v66 = nullptr;
    s32 v67 = 0;
    s32 v68 = 0;
    s32 v69 = 0;
    u32* v70 = nullptr;
    s32 v71 = 0;
    u32* v72 = nullptr;
    s32 v73 = 0;
    u32* v74 = nullptr;
    s32 v75 = 0;
    u32* v76 = nullptr;
    s32 v77 = 0;
    u32* v78 = nullptr;
    s32 v79 = 0;
    u32* v80 = nullptr;
    s32 v81 = 0;
    u32* v82 = nullptr;
    s16 v87 = 0;
    s16 v88 = 0;
    s16 v89 = 0;
    s16 v90 = 0;
    s16 v91 = 0;
    s16 v92 = 0;
    s16 v93 = 0;
    s16 v94 = 0;
    s16 v95 = 0;
    s16 v96 = 0;
    s16 v97 = 0;
    s16 v98 = 0;
    u32 v99 = 0;
    f32 v100 = 0;
    f32 v101[3] = {};
    s32 v102[52] = {};
    s64 v103 = 0;
    f64 v104 = 0;

  v5 = &t->at<u8>(24);
  v6 = t->at<u8>(24);
  result = (s32)(gc<u8>(0x8024FFE8) + 24);
  if ( v6 == 1 )
  {
    result = load_key(P(v5));
    if ( v5[3] == 2 )
    {
      at<u32>(v5, 116) = get_arc_size(g_word21CE);
      at<u32>(v5, 100) = rd32(rd32(gc<u8>(0x802C3958) + 4 * (g_gameMode2)) + 4 * (12));
      at<u32>(v5, 104) = rd32(rd32(gc<u8>(0x802C3958) + 4 * (g_gameMode2)) + 4 * (13));
      at<u32>(v5, 108) = 0;
      at<u32>(v5, 112) = 0;
      at<u32>(v5, 128) = 0;
      at<u32>(v5, 132) = 0;
      at<u32>(v5, 136) = 0;
      set_fade_prio(5);
      g_gameFrames = -1;
      result = *v5;
      *v5 = result + 1;
    }
  }
  else if ( v6 >= 1 )
  {
    if ( v6 == 3 )
    {
      set_anten(0.0f, -1);
      g_gameMode = at<u32>(v5, 100);
      g_gameMode2 = at<u32>(v5, 104);
      set_fog(300000.0f, 300000.0f, 0, 1);
      g_pauseCount = 0;
      ex_kill_task(0x24210000u, 0x242F0000u);
      if ( g_gameMode == 8 && !mem<u32>(t->at<u32>(12) + 16) )
      {
        g_word2090 = 0;
        make_conline(P(t));
      }
      vibration_stop();
      Stream_Stop_All();
      Se_Off_Grp(-1);
      g_plX = at<f32>(v5, 120);
      g_plZ = at<f32>(v5, 124);
      mem<u32>(t->at<u32>(12) + 16) = 1;
      kill_task(P(t));
    }
    else if ( v6 < 3 )
    {
      v41 = 0;
      if ( mem<u32>(t->at<u32>(12) + 16) == -1 )
      {
        v41 = (g_pad[0].trig & 0x1000) != 0;
      }
      else
      {
        if ( g_gameMode2 != 104 && at<u32>(v5, 136) && (g_pad[0].held & 0x1000) != 0 )
        {
          v42 = at<u32>(v5, 128);
          at<u32>(v5, 128) = v42 + 1;
          v41 = v42 == 119;
        }
        else
        {
          at<u32>(v5, 128) = 0;
        }
        if ( (g_pad[0].trig & 0x1000) != 0 )
        {
          at<u32>(v5, 132) = 1 - at<u32>(v5, 132);
          at<u32>(v5, 136) = 1;
        }
        if ( at<u32>(v5, 132) && g_gameMode2 != 104 )
        {
          v43 = name2id("common");
          print_mes2(80, 8, 32, -1, -1, v43, 18, 4);
        }
      }
      if ( at<s16>(v5, 76) == at<s16>(v5, 80) || v41 )
      {
        if ( at<u32>(v5, 100) == 8 && mem<u32>(t->at<u32>(12) + 16) != -1 )
          set_fade_in_fast();
        else
          set_fade_out_fast();
        ++*v5;
      }
      hokan_mdl_key(P(v5));
      hokan_obj_key(P(v5));
      hokan_chr_key(P(v5));
      hokan_cam_key(P(v5));
      hokan_cap_key(P(v5));
      hokan_shk_key(P(v5));
      hokan_vib_key(P(v5));
      hokan_fad_key(P(v5));
      hokan_tex_key(P(v5));
      hokan_fcs_key(P(v5));
      hokan_se_key(P(v5));
      hokan_bgm_key(P(v5));
      hokan_efc_key(P(v5));
      hokan_fog_key(P(v5));
      hokan_cel_key(P(v5));
      at<u32>(v5, 84) = 1;
      v44 = (f32)(G<f32>(0x80524D78) - G<f32>(0x80524D6C));
      v45 = (f32)(G<f32>(0x80524D70) - G<f32>(0x80524D64));
      v46 = (f32)(G<f32>(0x80524D74) - G<f32>(0x80524D68));
      v47 = get_sqrt((f32)((f32)((f32)(G<f32>(0x80524D70) - G<f32>(0x80524D64)) * (f32)(G<f32>(0x80524D70) - G<f32>(0x80524D64))) + (f32)((f32)(G<f32>(0x80524D78) - G<f32>(0x80524D6C)) * (f32)(G<f32>(0x80524D78) - G<f32>(0x80524D6C)))));
      atan2__Fff = get_atan2(-v46, v47);
      v49 = get_atan2(v45, v44);
      unit_matrix(P(v5 + 16));
      v104 = (s32)((f32)(65536.0f * G<f32>(0x80524D80)) / 360.0);
      rot_z_matrix((s16)(v104), P(v5 + 16));
      rot_x_matrix(atan2__Fff, P(v5 + 16));
      rot_y_matrix(v49, P(v5 + 16));
      trans_matrix(G<f32>(0x80524D64), G<f32>(0x80524D68), G<f32>(0x80524D6C), P(v5 + 16));
      v103 = (s32)((f32)(65536.0f * (f32)(G<f32>(0x80524D7C) * 0.5f)) / 360.0);
      v50 = get_tan(v103);
      set_camera(P(v5 + 16), (f32)(448.0f / (f32)(2.0f * (f32)v50)));
      v51 = (char*)&G<u8>(0x8051E120);
      for ( i = 0; i < at<s16>(v5, 64); ++i )
      {
        if ( mem<u32>(reinterpret_cast<u8*>(v51) + 12) )
        {
          unit_matrix(P((u8*)v51 + 32));
          v104 = (s32)((f32)(65536.0f * mem<f32>(reinterpret_cast<u8*>(v51) + 28)) / 360.0);
          rot_y_matrix((s16)(v104), P((u8*)v51 + 32));
          trans_matrix(mem<f32>(reinterpret_cast<u8*>(v51) + 16), mem<f32>(reinterpret_cast<u8*>(v51) + 20), mem<f32>(reinterpret_cast<u8*>(v51) + 24), P((u8*)v51 + 32));
          v53 = mem<u32>(reinterpret_cast<u8*>(v51) + 80);
          if ( v53 == 2 )
          {
            disp_mdl(P((u8*)v51 + 32), *(u64*)v51, 0, 1, 0);
          }
          else
          {
            v54 = mem<u32>(reinterpret_cast<u8*>(v51) + 88);
            if ( v54 )
              disp_mdl2( P((u8*)v51 + 32), *(u64*)v51, 0xFFFFFFFF, P(mem<u32>(reinterpret_cast<u8*>(v51) + 84) + 3), rds32(gc<u8>(0x802C3B94) + 4 * (v54)), 0, 0.0f, 0.0f, 0);
            else
              disp_mdl(P((u8*)v51 + 32), *(u64*)v51, v53, 0, 0);
          }
        }
        v51 += 96;
      }
      v55 = (char*)&G<u8>(0x80521D20);
      for ( j = 0; j < at<s16>(v5, 66); ++j )
      {
        if ( mem<u32>(reinterpret_cast<u8*>(v55) + 12) )
        {
          v99 = at<u32>(v5, 96);
          if ( v99 == -1 )
            clg_floor_check(mem<f32>(reinterpret_cast<u8*>(v55) + 16), mem<f32>(reinterpret_cast<u8*>(v55) + 24), P(&v100), nullptr, P(&v99));
          unit_matrix(P((u8*)v55 + 32));
          v104 = (s32)((f32)(65536.0f * mem<f32>(reinterpret_cast<u8*>(v55) + 28)) / 360.0);
          rot_y_matrix((s16)(v104), P((u8*)v55 + 32));
          trans_matrix(mem<f32>(reinterpret_cast<u8*>(v55) + 16), mem<f32>(reinterpret_cast<u8*>(v55) + 20), mem<f32>(reinterpret_cast<u8*>(v55) + 24), P((u8*)v55 + 32));
          disp_obj(P((u8*)v55 + 32), *(u64*)v55, v99, 17, 13);
        }
        v55 += 80;
      }
      disp_chr_list(P(v5));
      if ( at<u16>(v5, 70) )
      {
        v57 = rd32(gc<u8>(0x802BDD08) + 4 * (32 * rds16(rd32(gc<u8>(0x802C3958) + 4 * (g_gameMode2)) + 2 * (10))
                         + rds16(rd32(gc<u8>(0x802C3958) + 4 * (g_gameMode2)) + 2 * (11))));
        if ( (u32)(g_gameMode2 - 28) <= 1 || g_gameMode2 == 34 || g_gameMode2 == 35 )
          disp_scl_mdl2(P(rd32(reinterpret_cast<const u8*>(v57) + 32)), rd16(reinterpret_cast<const u8*>(v57) + 36));
        else
          disp_scl_mdl(P(rd32(reinterpret_cast<const u8*>(v57) + 32)), rd16(reinterpret_cast<const u8*>(v57) + 36));
        v58 = 0;
        v59 = &G<s32>(0x80524D20);
        do
        {
          if ( *v59 )
            disp_scl(v58);
          ++v58;
          ++v59;
        }
        while ( v58 < 16 );
        set_shadow(G<f32>(0x80524D70), G<f32>(0x80524D74), G<f32>(0x80524D78), -14563, -8192, 1.0f);
      }
      if ( at<u16>(v5, 72) && G<s16>(0x80524D98) >= 0 )
      {
        if ( G<s32>(0x80524D9C) == 1 && at<u32>(v5, 84) )
        {
          v60 = at<u16>(v5, 92);
          if ( v60 >= 0 && !g_option21C7 )
            Stream_Start((s16)(v60 + G<s16>(0x80524D98)));
          if ( G<u64>(0x80524D90) )
          {
            entry_facial(G<u64>(0x80524D90), G<s16>(0x80524D98));
            G<u64>(0x80524D90) = 0;
          }
        }
        if ( !g_option21C6 )
          disp_caption(G<u64>(0x80524D88), G<s16>(0x80524D98));
      }
      if ( G<s16>(0x805ABCE8) >= 0 )
        shake_camera(G<s16>(0x805ABCE8));
      if ( G<s32>(0x805ABCF4) && at<u32>(v5, 84) )
      {
        if ( G<s16>(0x805ABCF0) == -1 )
          vibration_stop();
        else
          vibration_start(G<s16>(0x805ABCF0) + 1);
      }
      do_fad(P(v5));
      if ( G<s16>(0x80524DAC) >= 0 )
      {
        if ( G<s16>(0x80524DAC) )
        {
          switch ( G<s16>(0x80524DAC) )
          {
            case 1:
              set_focus(-1, G<f32>(0x80524DB0));
              break;
            case 2:
              set_blur();
              break;
            case 3:
              set_anten(G<f32>(0x80524DB0), 0);
              break;
            case 4:
              set_anten(G<f32>(0x80524DB0), 1);
              break;
            case 5:
              set_anten(G<f32>(0x80524DB0), 2);
              break;
            case 6:
              set_anten(G<f32>(0x80524DB0), 3);
              break;
          }
        }
        else
        {
          set_focus(1, G<f32>(0x80524DB0));
        }
      }
      if ( G<s32>(0x80524DC8) && at<u32>(v5, 84) )
      {
        if ( G<s16>(0x80524DB8) < 0 )
        {
          Se_Off_Grp(-1);
        }
        else
        {
          v61 = 0.0f;
          if ( 0.0f == G<f32>(0x80524DBC) && v61 == G<f32>(0x80524DC0) && v61 == G<f32>(0x80524DC4) )
          {
            Se_On(0, G<s16>(0x80524DB8), 0);
          }
          else
          {
            v101[0] = G<f32>(0x80524DBC);
            v101[1] = G<f32>(0x80524DC0);
            v101[2] = G<f32>(0x80524DC4);
            Se_On(0, G<s16>(0x80524DB8), P(v101));
          }
        }
      }
      if ( G<s32>(0x805ABD04) && at<u32>(v5, 84) )
      {
        if ( G<s16>(0x805ABD00) == -2 )
        {
          Stream_Stop_Stereo();
        }
        else if ( G<s16>(0x805ABD00) == -1 )
        {
          Stream_FadeOut_Stereo(1000);
        }
        else
        {
          Stream_Start(G<s16>(0x805ABD00));
        }
      }
      at<u32>(v5, 96) = -1;
      if ( G<s16>(0x80524E90) == 1 )
      {
        g_toonLight.x = G<f32>(0x80524E94);
        v62 = rds32(gc<u8>(0x802C3BA4) + 4 * (G<s16>(0x80524EA0)));
        g_toonLight.y = G<f32>(0x80524E98);
        g_toonLight.z = G<f32>(0x80524E9C);
        g_toonLightWorld = 1;
        at<u32>(v5, 96) = v62;
      }
      else if ( G<s16>(0x80524E90) == 2 )
      {
        at<u32>(v5, 96) = rds32(gc<u8>(0x802C3BA4) + 4 * (G<s16>(0x80524EA0)));
      }
      if ( at<u32>(v5, 84) )
      {
        v63 = 0;
        v64 = (char*)&G<u8>(0x80524DCC);
        do
        {
          if ( *(u32*)v64 )
          {
            unit_matrix(P(v102));
            trans_matrix(mem<f32>(reinterpret_cast<u8*>(v64) + 8), mem<f32>(reinterpret_cast<u8*>(v64) + 12), mem<f32>(reinterpret_cast<u8*>(v64) + 16), P(v102));
            make_effectdemo( mem<u16>(reinterpret_cast<u8*>(v64) + 4), mem<u16>(reinterpret_cast<u8*>(v64) + 20), mem<u16>(reinterpret_cast<u8*>(v64) + 22), mem<u16>(reinterpret_cast<u8*>(v64) + 6), P(v102));
          }
          ++v63;
          v64 += 24;
        }
        while ( v63 < 8 );
      }
      if ( G<s32>(0x80524ECC) && at<u32>(v5, 84) )
      {
        v104 = G<s16>(0x80524EBC) ^ 0x80000000;
        v103 = G<s16>(0x80524EBE) ^ 0x80000000 | 0x4330000000000000LL;
        set_fog( (f32)(1000.0f * (f32)((f64)(s32)(G<s16>(0x80524EBC)))), (f32)(1000.0f * (f32)((f64)(s32)(G<s16>(0x80524EBE)))), (G<s16>(0x80524EC4) << 8) | (G<s16>(0x80524EC0) << 24) | (G<s16>(0x80524EC2) << 16), G<s16>(0x80524EC6));
        v65 = 0;
        v66 = &G<s32>(0x80524D20);
        v67 = G<s32>(0x80524EC8);
        v68 = 2;
        do
        {
          *v66 = (v67 & (1 << v65)) != 0;
          v69 = v65 + 1;
          v70 = P(v66 + 1);
          *v70 = (v67 & (1 << v69)) != 0;
          v71 = v69 + 1;
          v72 = v70 + 1;
          *v72 = (v67 & (1 << v71)) != 0;
          v73 = v71 + 1;
          v74 = v72 + 1;
          *v74 = (v67 & (1 << v73)) != 0;
          v75 = v73 + 1;
          v76 = v74 + 1;
          *v76 = (v67 & (1 << v75)) != 0;
          v77 = v75 + 1;
          v78 = v76 + 1;
          *v78 = (v67 & (1 << v77)) != 0;
          v79 = v77 + 1;
          v80 = v78 + 1;
          *v80 = (v67 & (1 << v79)) != 0;
          v81 = v79 + 1;
          v82 = v80 + 1;
          *v82 = (v67 & (1 << v81)) != 0;
          v66 = P(v82 + 1);
          v65 = v81 + 1;
          --v68;
        }
        while ( v68 );
      }
      do_cel(P(v5));
      disp_tex(P(v5));
      facial_proc();
      at<u32>(v5, 84) = 0;
      disp_mask();
      ++at<u16>(v5, 76);
      result = at<s16>(v5, 78);
      at<u16>(v5, 78) = result + 1;
    }
  }
  else if ( v6 == -1 )
  {
    v8 = 300000.0f;
    at<f32>(v5, 120) = g_plX;
    at<f32>(v5, 124) = g_plZ;
    g_plX = v8;
    g_plZ = v8;
    Stream_Stop_All();
    set_fog(300000.0f, 300000.0f, 0, 1);
    clear_chr_info();
    clear_facial();
    init_particle(P(t), 606666752);
    v9 = gc<u8>(rd32(gc<u8>(0x802C3958) + 4 * (g_gameMode2)));
    make_arc_tbl(0, 1, gc_str(rd32(v9 + 4)));
    make_arc_tbl(1, 2, P(rd32(gc<u8>(0x802B7C0C) + 4 * (rds16(v9 + 20)))));
    make_arc_tbl(2, 3, P(rd32(rd32(gc<u8>(0x802BDD08) + 4 * (32 * rds16(v9 + 20) + rds16(v9 + 22))) + 4)));
    v10 = 3;
    make_arc_tbl(3, 4, gc_str(rd32(v9 + 8)));
    v11 = const_cast<char*>(gc_str(rd32(v9 + 12)));
    if ( v11 )
    {
      if ( g_language )
      {
        if ( g_language == 1 )
          sprintf(P(&G<u8>(0x8052EB00)), "data/demo/cap/fre/%s", v11 + 14);
        else
          sprintf(P(&G<u8>(0x8052EB00)), "data/demo/cap/ger/%s", v11 + 14);
      }
      else
      {
        sprintf(P(&G<u8>(0x8052EB00)), "data/demo/cap/eng/%s", v11 + 14);
      }
      v10 = 4;
      make_arc_tbl(4, 5, P(&G<u8>(0x8052EB00)));
    }
    for ( k = v9; ; k += 2 )
    {
      v13 = rds16(k + 28);
      if ( (v13 & 0x8000u) != 0 )
        break;
      v14 = v10 + 2;
      make_arc_tbl(++v10, v14, P(rd32(gc<u8>(0x802C3AFC) + 4 * (v13))));
    }
    v15 = v10 + 1;
    make_arc_tbl(v15, 99, nullptr);
    load_arc(0);
    g_word21CE = v15 + 1;
    result = *v5;
    *v5 = result + 1;
  }
  else if ( v6 >= -1 )
  {
    if ( !G<u8>(0x805ABD0A) )
    {
      G<s16>(0x805ABD08) = 0;
      G<u8>(0x805ABD0A) = 1;
    }
    if ( g_gameMode2 != 104 )
    {
      disp_sprite( 446, 348, 71, (255 - 5 * rd8(gc<u8>(0x802C3B54) + 1 * ((&g_frameCount)[0] & 0x3F))) | 0xFFFFFF00, 18, 1, nullptr);
      disp_sprite(0, 347, 72, 0xFFFFFF80, 18, 1, nullptr);
      disp_sprite(0, 347, 73, 0xFFFFFFFF, 17, 1, nullptr);
      disp_sprite(G<s16>(0x805ABD08), 347, 74, 0xFFFFFFFF, 17, 1, nullptr);
      disp_panel(0, 347, 640, 391, 0xFFu, 17, 1);
      G<s16>(0x805ABD08) += 6;
      if ( G<s16>(0x805ABD08) >= 720 )
        G<s16>(0x805ABD08) = 0;
    }
    result = arc_sync(0);
    if ( !result )
    {
      at<u16>(v5, 76) = 0;
      at<u16>(v5, 78) = 0;
      at<u32>(v5, 84) = 0;
      at<u32>(v5, 88) = rd32(rd32(gc<u8>(0x802C3958) + 4 * (g_gameMode2)) + 4 * (6));
      at<u16>(v5, 92) = rd16(rd32(gc<u8>(0x802C3958) + 4 * (g_gameMode2)) + 2 * (22)) - 100;
      at<u32>(v5, 96) = -1;
      get_arc_index(1, 1, P(&v97), P(&v98));
      v16 = 0;
      v17 = 0.0f;
      v18 = (s32*)&G<u8>(0x8051E120);
      at<u16>(v5, 64) = v98 - v97 + 1;
      while ( v16 < at<s16>(v5, 64) )
      {
        ++v16;
        *reinterpret_cast<u64*>(v18) = get_mdl_id(v97 + v16 - 1);
        v18[2] = 0;
        v18[3] = 0;
        mem<f32>(reinterpret_cast<u8*>(v18) + 16) = v17;
        mem<f32>(reinterpret_cast<u8*>(v18) + 20) = v17;
        mem<f32>(reinterpret_cast<u8*>(v18) + 24) = v17;
        mem<f32>(reinterpret_cast<u8*>(v18) + 28) = v17;
        v18[20] = 0;
        v18[21] = 1;
        v18[22] = 0;
        v18 += 24;
      }
      get_arc_index(1, 2, P(&v95), P(&v96));
      v21 = 0;
      v22 = 0.0f;
      v23 = (s32*)&G<u8>(0x80521D20);
      at<u16>(v5, 66) = v96 - v95 + 1;
      while ( v21 < at<s16>(v5, 66) )
      {
        ++v21;
        *reinterpret_cast<u64*>(v23) = get_obj_id(v95 + v21 - 1);
        v23[2] = 0;
        v23[3] = 0;
        mem<f32>(reinterpret_cast<u8*>(v23) + 16) = v22;
        mem<f32>(reinterpret_cast<u8*>(v23) + 20) = v22;
        mem<f32>(reinterpret_cast<u8*>(v23) + 24) = v22;
        mem<f32>(reinterpret_cast<u8*>(v23) + 28) = v22;
        v23 += 20;
      }
      get_arc_index(1, 5, P(&v93), P(&v94));
      v26 = (char*)&G<u8>(0x80523120);
      v27 = 0;
      v28 = 0.0f;
      at<u16>(v5, 68) = v94 - v93 + 1;
      while ( v27 < at<s16>(v5, 68) )
      {
        *reinterpret_cast<u64*>(v26) = get_chr_id(v93 + v27);
        mem<u32>(reinterpret_cast<u8*>(v26) + 8) = 0;
        mem<u32>(reinterpret_cast<u8*>(v26) + 12) = 0;
        mem<f32>(reinterpret_cast<u8*>(v26) + 16) = v28;
        mem<f32>(reinterpret_cast<u8*>(v26) + 20) = v28;
        mem<f32>(reinterpret_cast<u8*>(v26) + 24) = v28;
        mem<f32>(reinterpret_cast<u8*>(v26) + 28) = v28;
        mem<chr_info*>(reinterpret_cast<u8*>(v26) + 104) = alloc_chr_info(*(u64*)v26);
        mem<u16>(reinterpret_cast<u8*>(v26) + 80) = 0;
        mem<u16>(reinterpret_cast<u8*>(v26) + 82) = 0;
        mem<u16>(reinterpret_cast<u8*>(v26) + 84) = 0;
        mem<u16>(reinterpret_cast<u8*>(v26) + 86) = 0;
        mem<u16>(reinterpret_cast<u8*>(v26) + 88) = 0;
        mem<u32>(reinterpret_cast<u8*>(v26) + 92) = 1;
        mem<u32>(reinterpret_cast<u8*>(v26) + 96) = 1;
        mem<u16>(reinterpret_cast<u8*>(v26) + 100) = 0;
        mem<u16>(mem<u32>(reinterpret_cast<u8*>(v26) + 104) + 8) = mem<u16>(reinterpret_cast<u8*>(v26) + 80);
        mem<u16>(mem<u32>(reinterpret_cast<u8*>(v26) + 104) + 12) = 0;
        mem<u16>(mem<u32>(reinterpret_cast<u8*>(v26) + 104) + 14) = mem<u32>(reinterpret_cast<u8*>(v26) + 96) & 1;
        set_chr_anim(P(mem<u32>(reinterpret_cast<u8*>(v26) + 104)));
        v26 += 112;
        ++v27;
      }
      get_arc_index(3, 6, P(&v91), P(&v92));
      v31 = 0.0f;
      v32 = 54.0f;
      at<u16>(v5, 70) = v92 - v91 + 1;
      G<s32>(0x80524D20) = 1;
      G<s32>(0x80524D24) = 1;
      G<s32>(0x80524D28) = 1;
      G<s32>(0x80524D2C) = 1;
      G<s32>(0x80524D30) = 1;
      G<s32>(0x80524D34) = 1;
      G<s32>(0x80524D38) = 1;
      G<s32>(0x80524D3C) = 1;
      G<s32>(0x80524D40) = 1;
      G<s32>(0x80524D44) = 1;
      G<s32>(0x80524D48) = 1;
      G<s32>(0x80524D4C) = 1;
      G<s32>(0x80524D50) = 1;
      G<s32>(0x80524D54) = 1;
      G<s32>(0x80524D58) = 1;
      G<s32>(0x80524D5C) = 1;
      G<s32>(0x80524D60) = 0;
      G<f32>(0x80524D64) = v31;
      G<f32>(0x80524D68) = v31;
      G<f32>(0x80524D6C) = v31;
      G<f32>(0x80524D70) = v31;
      G<f32>(0x80524D74) = v31;
      G<f32>(0x80524D78) = v31;
      G<f32>(0x80524D7C) = v32;
      get_arc_index(5, 8, P(&v89), P(&v90));
      at<u16>(v5, 72) = v90 - v89 + 1;
      if ( at<u16>(v5, 72) )
      {
        v33 = get_kaiwa_id(v89);
        G<u64>(0x80524D88) = v33;
        G<u64>(0x80524D90) = 0;
        G<s16>(0x80524D98) = -1;
        G<s32>(0x80524D9C) = 0;
      }
      G<s16>(0x805ABCE8) = -1;
      G<s32>(0x805ABCEC) = 0;
      G<s16>(0x805ABCF0) = -1;
      G<s32>(0x805ABCF4) = 0;
      G<s16>(0x805ABCF8) = 0;
      G<s32>(0x805ABCFC) = 0;
      get_arc_index(1, 0, P(&v87), P(&v88));
      at<u16>(v5, 74) = v88 - v87 + 1;
      if ( at<u16>(v5, 74) )
      {
        G<s16>(0x80524DA0) = -1;
        G<s16>(0x80524DA2) = v87;
      }
      v34 = 0.0f;
      G<s16>(0x80524DAC) = -1;
      v35 = (f32*)&G<u8>(0x80524DCC);
      G<f32>(0x80524DB0) = 0.0f;
      G<s32>(0x80524DB4) = 0;
      G<s16>(0x80524DB8) = -1;
      G<f32>(0x80524DBC) = 0.0f;
      G<f32>(0x80524DC0) = 0.0f;
      G<f32>(0x80524DC4) = 0.0f;
      G<s32>(0x80524DC8) = 0;
      G<s16>(0x805ABD00) = -2;
      G<s32>(0x805ABD04) = 0;
      v36 = 2;
      do
      {
        *v35 = 0.0;
        mem<u16>(reinterpret_cast<u8*>(v35) + 4) = 0;
        mem<u16>(reinterpret_cast<u8*>(v35) + 6) = 0;
        v35[2] = v34;
        v35[3] = v34;
        v35[4] = v34;
        mem<u16>(reinterpret_cast<u8*>(v35) + 20) = 0;
        mem<u16>(reinterpret_cast<u8*>(v35) + 22) = 0;
        v35[6] = 0.0;
        mem<u16>(reinterpret_cast<u8*>(v35) + 28) = 0;
        mem<u16>(reinterpret_cast<u8*>(v35) + 30) = 0;
        v35[8] = v34;
        v35[9] = v34;
        v35[10] = v34;
        mem<u16>(reinterpret_cast<u8*>(v35) + 44) = 0;
        mem<u16>(reinterpret_cast<u8*>(v35) + 46) = 0;
        v35[12] = 0.0;
        mem<u16>(reinterpret_cast<u8*>(v35) + 52) = 0;
        mem<u16>(reinterpret_cast<u8*>(v35) + 54) = 0;
        v35[14] = v34;
        v35[15] = v34;
        v35[16] = v34;
        mem<u16>(reinterpret_cast<u8*>(v35) + 68) = 0;
        mem<u16>(reinterpret_cast<u8*>(v35) + 70) = 0;
        v35[18] = 0.0;
        mem<u16>(reinterpret_cast<u8*>(v35) + 76) = 0;
        mem<u16>(reinterpret_cast<u8*>(v35) + 78) = 0;
        v35[20] = v34;
        v35[21] = v34;
        v35[22] = v34;
        mem<u16>(reinterpret_cast<u8*>(v35) + 92) = 0;
        mem<u16>(reinterpret_cast<u8*>(v35) + 94) = 0;
        v35[24] = 0.0;
        mem<u16>(reinterpret_cast<u8*>(v35) + 100) = 0;
        mem<u16>(reinterpret_cast<u8*>(v35) + 102) = 0;
        v35[26] = v34;
        v35[27] = v34;
        v35[28] = v34;
        mem<u16>(reinterpret_cast<u8*>(v35) + 116) = 0;
        mem<u16>(reinterpret_cast<u8*>(v35) + 118) = 0;
        v35 += 30;
        --v36;
      }
      while ( v36 );
      *(f64*)&v103 = 4.503601774854444e15;
      v104 = 4.503601774854444e15;
      G<s16>(0x80524EBC) = 300;
      G<s16>(0x80524EBE) = 300;
      G<s16>(0x80524EC0) = 0;
      G<s16>(0x80524EC2) = 0;
      G<s16>(0x80524EC4) = 0;
      G<s16>(0x80524EC6) = 1;
      G<s32>(0x80524ECC) = 0;
      set_fog( 300000.0f, 300000.0f, 0, 1);
      G<s32>(0x80524ED0) = 0;
      v37 = (s16*)rd32(gc<u8>(0x802C3958) + 4 * (g_gameMode2));
      G<s32>(0x80524ED4) = 0;
      G<s32>(0x80524ED8) = 128;
      G<s32>(0x80524EDC) = 128;
      G<s32>(0x80524EE0) = 128;
      G<s32>(0x80524EE4) = 128;
      G<s32>(0x80524EE8) = 128;
      G<s32>(0x80524EEC) = 128;
      G<s32>(0x80524EF0) = 128;
      G<s32>(0x80524EF4) = 128;
      G<s32>(0x80524EF8) = 0;
      v38 = rd32(gc<u8>(0x802BDD08) + 4 * (32 * rds16(reinterpret_cast<const u8*>(v37) + 20) + rds16(reinterpret_cast<const u8*>(v37) + 22)));
      make_part(P(rd32(reinterpret_cast<const u8*>(v38) + 40)), rd16(reinterpret_cast<const u8*>(v38) + 44), P(t));
      v39 = P(&G<u8>(0x80524F00));
      v40 = 26;
      do
      {
        *v39 = -1;
        v39[12] = -1;
        v39[24] = -1;
        v39[36] = -1;
        v39[48] = -1;
        v39[60] = -1;
        v39[72] = -1;
        v39[84] = -1;
        v39[96] = -1;
        v39[108] = -1;
        v39[120] = -1;
        v39[132] = -1;
        v39[144] = -1;
        v39[156] = -1;
        v39[168] = -1;
        v39[180] = -1;
        v39[192] = -1;
        v39[204] = -1;
        v39[216] = -1;
        v39[228] = -1;
        v39[240] = -1;
        v39[252] = -1;
        v39[264] = -1;
        v39[276] = -1;
        v39[288] = -1;
        v39[300] = -1;
        v39[312] = -1;
        v39[324] = -1;
        v39[336] = -1;
        v39[348] = -1;
        v39[360] = -1;
        v39[372] = -1;
        v39 += 384;
        --v40;
      }
      while ( v40 );
      v5[3] = 0;
      result = *v5;
      *v5 = result + 1;
    }
  }
  return;
}

// 80054BF0 make_demo__FP7task_st
void make_demo(task_st* t) {
    u8* result = nullptr;

  result = (u8*)make_task(demo, P(t), 0x24200000u);
  G<u8*>(0x805ABCE4) = result + 100;
  G<s32>(0x805ABCE0) = (s32)&G<u8>(0x80523120);
  mem<u8>(result + 24) = -1;
  return;
}

// Demo characters (112 bytes each at the table in 0x805ABCE0): +0 id,
// +12 visible, +16 position, +28 yaw (degrees), +104 chr_info.
s32 get_demo_chr(u64 id, u8* matrix, u8* chrOut, u8* visibleOut) {
    u8* list = G<u8*>(0x805ABCE0);
    for (s32 i = 0; i < 64; ++i) {
        u8* e = list + 112 * i;
        if (*reinterpret_cast<u64*>(e) != id) continue;
        MATRIX* m = reinterpret_cast<MATRIX*>(matrix);
        unit_matrix(m);
        rot_y_matrix(static_cast<s16>(static_cast<s32>(65536.0f * at<f32>(e, 28) / 360.0)), m);
        trans_matrix(at<f32>(e, 16), at<f32>(e, 20), at<f32>(e, 24), m);
        *reinterpret_cast<chr_info**>(chrOut) = at<chr_info*>(e, 104);
        *reinterpret_cast<s32**>(visibleOut) = reinterpret_cast<s32*>(e + 12);
        return 1;
    }
    return 0;
}

// 80054D10 disp_loading__Fv
void disp_loading() {
    s32 result = 0;

  if ( !G<u8>(0x805ABD0A) )
  {
    G<s16>(0x805ABD08) = 0;
    G<u8>(0x805ABD0A) = 1;
  }
  result = (s32)g_frameCount;
  if ( g_gameMode2 != 104 )
  {
    disp_sprite( 446, 348, 71, (255 - 5 * rd8(gc<u8>(0x802C3B54) + 1 * ((&g_frameCount)[0] & 0x3F))) | 0xFFFFFF00, 18, 1, nullptr);
    disp_sprite(0, 347, 72, 0xFFFFFF80, 18, 1, nullptr);
    disp_sprite(0, 347, 73, 0xFFFFFFFF, 17, 1, nullptr);
    disp_sprite(G<s16>(0x805ABD08), 347, 74, 0xFFFFFFFF, 17, 1, nullptr);
    disp_panel(0, 347, 640, 391, 0xFFu, 17, 1);
    result = G<s16>(0x805ABD08) + 6;
    G<s16>(0x805ABD08) += 6;
    if ( (s16)result >= 720 )
      G<s16>(0x805ABD08) = 0;
  }
  return;
}
