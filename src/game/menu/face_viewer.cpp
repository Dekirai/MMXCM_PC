// face_viewer.o: draft translation, see work/tools/dec2cpp.py.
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

// 80089BD0 face_viewer__FP7task_st
void face_viewer(task_st* t) {
    alignas(8) u8 frame_[48] = {};  // original stack layout
    s16& v20 = *reinterpret_cast<s16*>(frame_ + 32);
    s16 (&v21)[3] = *reinterpret_cast<s16 (*)[3]>(frame_ + 34);
    s32 result = 0;
    s8 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    s32 obj_id__Fs = 0;
    s32 v7 = 0;
    f64 v8 = 0;
    f64 v9 = 0;
    f64 v10 = 0;
    f64 v11 = 0;
    bool v12 = 0;
    bool v13 = 0;
    s16 v14 = 0;
    s16 v15 = 0;
    f64 v16 = 0;
    f64 v17 = 0;
    char* str__FPce = nullptr;
    char* v19 = nullptr;

  v3 = t->at<u8>(24);
  result = (s32)(gc<u8>(0x8024FFE8) + 24);
  if ( v3 == 2 )
  {
    if ( g_resetRequest )
    {
      set_fade_out();
      ++t->at<u8>(24);
    }
    if ( (g_pad[0].held & 1) != 0 )
    {
      t->at<u16>(54) += 182;
    }
    else if ( (g_pad[0].held & 2) != 0 )
    {
      t->at<u16>(54) -= 182;
    }
    if ( (g_pad[0].held & 8) != 0 )
    {
      t->at<u16>(52) -= 182;
    }
    else if ( (g_pad[0].held & 4) != 0 )
    {
      t->at<u16>(52) += 182;
    }
    if ( (g_pad[0].held & 0x40) != 0 )
    {
      t->at<f32>(48) = t->at<f32>(48) + 10.0f;
    }
    else if ( (g_pad[0].held & 0x20) != 0 )
    {
      t->at<f32>(48) = t->at<f32>(48) - 10.0f;
    }
    if ( (g_pad[0].trig & 0x100) != 0 )
    {
      v10 = t->at<f32>(124);
      if ( v10 <= 0.05f )
      {
        if ( v10 <= 0.005f )
          t->at<f32>(124) = 0.1f;
        else
          t->at<f32>(124) = 0.0f;
      }
      else
      {
        t->at<f32>(124) = 0.02f;
      }
    }
    v11 = (f32)(t->at<f32>(120) - t->at<f32>(124));
    v12 = v11 < 0.0f;
    v13 = v11 == 0.0f;
    t->at<f32>(120) = t->at<f32>(120) - t->at<f32>(124);
    if ( v12 || v13 )
    {
      t->at<f32>(120) = t->at<f32>(120) + 1.0f;
      v14 = static_cast<u16>(t->at<u32>(114) >> 16) + 1;
      t->at<u32>(114) = static_cast<u32>((t->at<u32>(114) & ~(0xFFFFu << 16)) | ((static_cast<u32>(static_cast<u16>(P(v14))) & 0xFFFFu) << 16));
      if ( v14 == t->at<s16>(112) )
        t->at<u32>(114) = static_cast<u32>((t->at<u32>(114) & ~(0xFFFFu << 16)) | ((static_cast<u32>(static_cast<u16>(0)) & 0xFFFFu) << 16));
      v15 = static_cast<u16>(t->at<u32>(114) >> 0) + 1;
      t->at<u32>(114) = static_cast<u32>((t->at<u32>(114) & ~(0xFFFFu << 0)) | ((static_cast<u32>(static_cast<u16>(P(v15))) & 0xFFFFu) << 0));
      if ( v15 == t->at<s16>(112) )
        t->at<u32>(114) = static_cast<u32>((t->at<u32>(114) & ~(0xFFFFu << 0)) | ((static_cast<u32>(static_cast<u16>(0)) & 0xFFFFu) << 0));
    }
    unit_matrix(P(&t->at<u8>(56)));
    trans_matrix(0.0f, t->at<f32>(44), 0.0f, P(&t->at<u8>(56)));
    rot_x_matrix(t->at<u16>(52), P(&t->at<u8>(56)));
    rot_y_matrix(t->at<u16>(54), P(&t->at<u8>(56)));
    trans_matrix(t->at<f32>(40), 0.0f, t->at<f32>(48), P(&t->at<u8>(56)));
    disp_obj2( P(&t->at<u8>(56)), mem<u64>(&t->at<u8>(104)), static_cast<u16>(t->at<u32>(114) >> 16), 0, 0, static_cast<u16>(t->at<u32>(114) >> 0), 0, 0, t->at<f32>(120), 1.0f, 0xFFFFFFFF, 17, 13);
    print_font(64, 32, P((gc<u8>(0x80252938))), 0, 2);
    v16 = t->at<f32>(124);
    if ( v16 > 0.05f )
    {
LABEL_42:
      print_dfont(80, 128, "PLAY", 0xFFFFFFFF, 17, 2);
LABEL_46:
      str__FPce = P((char*)make_str("PREV %02d", static_cast<s16>(t->at<u32>(114) >> 16)));
      print_dfont(80, 80, P(str__FPce), 0xFFFFFFFF, 17, 2);
      v19 = P((char*)make_str("NEXT %02d", static_cast<s16>(t->at<u32>(114) >> 0)));
      print_dfont(80, 96, P(v19), 0xFFFFFFFF, 17, 2);
      return disp_panel(0, 0, 640, 448, 0xC2430FFu, 17, -1);
    }
    if ( v16 > 0.005f )
    {
LABEL_44:
      print_dfont(80, 128, "SLOW", 0xFFFFFFFF, 17, 2);
      goto LABEL_46;
    }
LABEL_45:
    print_dfont(80, 128, "STOP", 0xFFFFFFFF, 17, 2);
    goto LABEL_46;
  }
  if ( v3 >= 2 )
  {
    if ( v3 >= 4 )
      return;
    if ( !check_fade() )
    {
      mem<u32>(t->at<u32>(12) + 16) = 1;
      return kill_task(P(t));
    }
    unit_matrix(P(&t->at<u8>(56)));
    trans_matrix(0.0f, t->at<f32>(44), 0.0f, P(&t->at<u8>(56)));
    rot_x_matrix(t->at<u16>(52), P(&t->at<u8>(56)));
    rot_y_matrix(t->at<u16>(54), P(&t->at<u8>(56)));
    trans_matrix(t->at<f32>(40), 0.0f, t->at<f32>(48), P(&t->at<u8>(56)));
    disp_obj2( P(&t->at<u8>(56)), mem<u64>(&t->at<u8>(104)), static_cast<u16>(t->at<u32>(114) >> 16), 0, 0, static_cast<u16>(t->at<u32>(114) >> 0), 0, 0, t->at<f32>(120), 1.0f, 0xFFFFFFFF, 17, 13);
    print_font(64, 32, P((gc<u8>(0x80252938))), 0, 2);
    v17 = t->at<f32>(124);
    if ( v17 > 0.05f )
      goto LABEL_42;
    if ( v17 > 0.005f )
      goto LABEL_44;
    goto LABEL_45;
  }
  if ( v3 )
  {
    if ( v3 >= 0 )
    {
      result = arc_sync(0);
      if ( !result )
      {
        v4 = 80.0f;
        t->at<f32>(40) = 0.0f;
        v5 = 500.0f;
        t->at<f32>(44) = v4;
        t->at<f32>(48) = v5;
        t->at<u16>(52) = 0;
        t->at<u16>(54) = 0;
        get_arc_index(1, 2, P(v21), P(&v20));
        t->at<u16>(112) = P(v20 - v21[0] + 1);
        obj_id__Fs = get_obj_id(v21[0]);
        t->at<u32>(108) = P(v7);
        v8 = 1.0f;
        t->at<u32>(104) = P(obj_id__Fs);
        v9 = 0.1f;
        t->at<u32>(114) = 1;
        t->at<f32>(120) = v8;
        t->at<f32>(124) = v9;
        unit_matrix(P(&t->at<u8>(56)));
        set_camera(P(&t->at<u8>(56)), 512.0f);
        ++t->at<u8>(24);
      }
    }
  }
  else
  {
    make_arc_tbl(0, 1, "data/facetest.arc");
    make_arc_tbl(1, 99, nullptr);
    load_arc(0);
    ++t->at<u8>(24);
  }
  return;
}

// 8008A220 make_face_viewer__FP7task_st
void make_face_viewer(task_st* t) {
  mem<u8>(make_task(face_viewer, P(t), 0x50000000u) + 24) = 0;
  return set_fade_in();
}
