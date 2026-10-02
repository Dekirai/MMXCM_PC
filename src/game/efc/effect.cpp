// effect.o: draft translation, see work/tools/dec2cpp.py.
#include "game/efc/efc.h"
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

// 80175844 make_effectdemo__FssssP6MATRIX
f32 make_effectdemo(s16 a1, s16 a2, s16 a3, s16 a4, u8* a5) {
    s32 v6 = 0;
    u32 task__FPFP7task_st_vP7task_stUl = 0;
    f64 v12 = 0;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    s32 v19 = 0;
    f64 v20 = 0;
    f64 v22 = 0;

  v6 = a1;
  if ( a1 >= 0 )
  {
    if ( mem<u32>(gc<u8>(0x8037D590) + 4 * (a1)) )
    {
      task__FPFP7task_st_vP7task_stUl = P((u8*)make_task(nullptr, nullptr, 0x24290800u));
      if ( task__FPFP7task_st_vP7task_stUl )
      {
        v13 = P(task__FPFP7task_st_vP7task_stUl + 24);
        if ( a3 == 1 )
          mem<u32>(task__FPFP7task_st_vP7task_stUl) = reinterpret_cast<u32>(&ptcl_demo);
        else
          mem<u32>(task__FPFP7task_st_vP7task_stUl) = mem<u32>(gc<u8>(0x8037D590) + 4 * (v6));
        init_efc_work(P((u8*)(task__FPFP7task_st_vP7task_stUl + 24)));
        if ( a5 )
        {
          v14 = at<u32>(a5, 4);
          mem<u32>(v13 + 112) = P(mem<u32>(a5));
          mem<u32>(v13 + 116) = P(v14);
          v15 = at<u32>(a5, 12);
          mem<u32>(v13 + 120) = P(at<u32>(a5, 8));
          mem<u32>(v13 + 124) = P(v15);
          v16 = at<u32>(a5, 20);
          mem<u32>(v13 + 128) = P(at<u32>(a5, 16));
          mem<u32>(v13 + 132) = P(v16);
          v17 = at<u32>(a5, 28);
          mem<u32>(v13 + 136) = P(at<u32>(a5, 24));
          mem<u32>(v13 + 140) = P(v17);
          v18 = at<u32>(a5, 36);
          mem<u32>(v13 + 144) = P(at<u32>(a5, 32));
          mem<u32>(v13 + 148) = P(v18);
          v19 = at<u32>(a5, 44);
          mem<u32>(v13 + 152) = P(at<u32>(a5, 40));
          mem<u32>(v13 + 156) = P(v19);
        }
        else
        {
          unit_matrix(P((u8*)(v13 + 112)));
        }
        mem<u32>(v13 + 160) = P(v13 + 112);
        mem<u32>(v13 + 172) = 0;
        if ( a3 == 1 )
          mem<u16>(v13 + 16) = P(v6 + 2574);
        else
          mem<u16>(v13 + 16) = P(a1);
        v20 = 0.0f;
        mem<f32>(v13 + 20) = 0.0f;
        mem<f32>(v13 + 24) = v20;
        mem<f32>(v13 + 28) = v20;
        mem<u16>(v13 + 180) = P(a4);
        mem<u16>(v13 + 182) = P(a2);
        mem<u16>(v13 + 184) = P(a3);
        mem<u16>(v13 + 18) |= 0x40u;
        if ( a3 )
        {
          v22 = a3 ^ 0x80000000;
          v12 = (f32)((f64)(s32)(((u32)(s64)(v22)) ^ 0x80000000));
          mem<f32>(v13 + 32) = (f32)((f64)(s32)(((u32)(s64)(v22)) ^ 0x80000000)) / 100.0f;
        }
        else
        {
          mem<f32>(v13 + 32) = 1.0f;
        }
      }
    }
  }
  return (f32)v12;
}

// 80175B38 sub_80175B38
s32 sub_80175B38(s32 result) {
  if ( !g_pauseCount )
    mem<u16>(result + 44) = P(mem<u16>(mem<u32>(mem<u32>(result + 40) + 4) + 2 * (++mem<u32>(result + 32) % mem<s16>(mem<u32>(result + 40) + 8))));
  return result;
}

// 80175BF0 make_effect__FsffffP6MATRIXPiPvP7task_st
s32 make_effect(s16 a1, f64 a2, f64 a3, f64 a4, f64 a5, u8* a6, s32* a7, u8* a8, task_st* t) {
    s32 result = 0;

  G<s32>(0x805ABE3C) = 0;
  result = set_loword(result, a1);
  return result;
}

// 80175BFC sub_80175BFC
s32 sub_80175BFC(s32 result) {
    s32 v1 = 0;
    s32 v2 = 0;
    f64 v3 = 0;
    f64 v4 = 0;
    bool v5 = 0;
    bool v6 = 0;
    s32 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    bool v10 = 0;
    bool v11 = 0;

  if ( !g_pauseCount )
  {
    v1 = mem<u32>(result + 36);
    if ( v1 )
    {
      mem<u32>(result + 36) = P(v1 - 1);
    }
    else
    {
      v2 = mem<u32>(result + 40);
      v3 = mem<f32>(v2 + 4);
      if ( v3 <= 0.0f )
      {
        if ( v3 < 0.0f )
        {
          v6 = (f32)(mem<f32>(result + 44) + mem<f32>(v2 + 4)) < (f64)-1.0f;
          mem<f32>(result + 44) = mem<f32>(result + 44) + mem<f32>(v2 + 4);
          if ( v6 )
            mem<f32>(result + 44) = mem<f32>(result + 44) + 1.0f;
        }
      }
      else
      {
        v4 = 1.0f;
        v5 = (f32)(mem<f32>(result + 44) + mem<f32>(v2 + 4)) > (f64)1.0f;
        mem<f32>(result + 44) = mem<f32>(result + 44) + mem<f32>(v2 + 4);
        if ( v5 )
          mem<f32>(result + 44) = mem<f32>(result + 44) - (f32)v4;
      }
      v7 = mem<u32>(result + 40);
      v8 = mem<f32>(v7 + 8);
      if ( v8 <= 0.0f )
      {
        if ( v8 < 0.0f )
        {
          v11 = (f32)(mem<f32>(result + 48) + mem<f32>(v7 + 8)) < (f64)-1.0f;
          mem<f32>(result + 48) = mem<f32>(result + 48) + mem<f32>(v7 + 8);
          if ( v11 )
            mem<f32>(result + 48) = mem<f32>(result + 48) + 1.0f;
        }
      }
      else
      {
        v9 = 1.0f;
        v10 = (f32)(mem<f32>(result + 48) + mem<f32>(v7 + 8)) > (f64)1.0f;
        mem<f32>(result + 48) = mem<f32>(result + 48) + mem<f32>(v7 + 8);
        if ( v10 )
          mem<f32>(result + 48) = mem<f32>(result + 48) - (f32)v9;
      }
      mem<u32>(result + 36) = P(mem<s16>(mem<u32>(mem<u32>(result + 40) + 12) + 2 * (++mem<u32>(result + 32) % mem<s16>(mem<u32>(result + 40) + 16))));
    }
  }
  return result;
}

// 80175D30 make_texscroll__FP14TEXSCROLL_INFOP7task_st
s32 make_texscroll(u8* a1, task_st* t) {
    u8* task__FPFP7task_st_vP7task_stUl = nullptr;
    f64 v4 = 0;
    s32 v6 = 0;

  task__FPFP7task_st_vP7task_stUl = P((u8*)make_task(reinterpret_cast<TaskFunc>(0x80175BFCu), P(t), 0x24290000u));
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 40) = P(a1);
  v4 = 0.0f;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 44) = 0.0f;
  mem<f32>(task__FPFP7task_st_vP7task_stUl + 48) = v4;
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 32) = 0;
  mem<u32>(task__FPFP7task_st_vP7task_stUl + 36) = P(mem<s16>(mem<u32>(mem<u32>(task__FPFP7task_st_vP7task_stUl + 40) + 12) + 2 * (mem<u32>(task__FPFP7task_st_vP7task_stUl + 32) % mem<s16>(mem<u32>(task__FPFP7task_st_vP7task_stUl + 40) + 16))));
  mem<u8>(task__FPFP7task_st_vP7task_stUl + 24) = 0;
  v6 = G<s32>(0x805ABE38)++;
  (&G<s32>(0x80564E28))[v6] = P(task__FPFP7task_st_vP7task_stUl + 24);
  return (s32)G<s32>(0x80564E28);
}

// 80175DCC clear_texscroll__Fv
s32 clear_texscroll() {
    s32 result = 0;

  G<s32>(0x805ABE38) = 0;
  return result;
}
