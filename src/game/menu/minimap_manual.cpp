// minimap.o functions reconstructed by hand: the field minimap task. Port: with native widescreen
// and widescreen_hud=edges the minimap (its frame, the 3D map in its window and the 2D marks) belongs
// to the right screen edge (hud_edge, engine.h). Without the option the task behaves as the draft
// translation did (its body is the translator's). With chest_markers on, the unopened chests get a
// clearer mark in the minimap's window (chest_markers_manual.cpp). work/tools/gen_module.py skips every function
// listed here.
#include "game/menu/menu.h"
#include "game/menu/menu_manual.h"

#include "game/decl_auto.h"
#include "game/field.h"
#include "game/mdlware.h"
#include "game/memory.h"
#include "game/subsystems.h"
#include "platform/host.h"

namespace {
// Port: the minimap's panel (disp_panel below) and the host frame it was last drawn in, plus one
// (0: never). Port state, not game memory.
constexpr s32 kPanel[4] = {444, 264, 604, 408};
u32 g_panelFrame = 0;
}  // namespace

bool minimap_panel(s32 rect[4]) {
    if (!g_panelFrame || host_frame_count() + 1 - g_panelFrame > 2) return false;
    for (int i = 0; i < 4; ++i) rect[i] = kPanel[i];
    return true;
}

// 8006EE98 minimap__FP7task_st
void minimap(task_st* t) {
    u8* v2 = nullptr;
    s32 result = 0;
    s32 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;
    s16 v7 = 0;
    s16 v8 = 0;

  v2 = P(&t->at<u8>(24));
  if ( g_dispMode == 1 )
  {
    if ( !g_plMode || g_plMode == 1 )
    {
      v4 = t->at<s16>(32);
      if ( v4 < 255 )
      {
        at<u16>(v2, 8) = P(v4 + 31);
        if ( at<s16>(v2, 8) > 255 )
          at<u16>(v2, 8) = 255;
      }
      result = (s32)&g_frameCount;
      if ( g_pauseCount != 3 )
      {
        if ( g_pauseCount )
        {
          v5 = (f32)(9000.0f * at<f32>(v2, 12));
        }
        else
        {
          if ( (g_pad[0].trig & 0x10) != 0 )
          {
            v6 = 0.0f;
            at<f32>(v2, 12) = at<f32>(v2, 12) + 1.0f;
            if ( at<f32>(v2, 12) > v6 )
              at<f32>(v2, 12) = -1.0f;
          }
          v5 = (f32)(9000.0f * at<f32>(v2, 12));
          if ( at<u16>(v2, 6) )
          {
            --at<u16>(v2, 6);
          }
          else
          {
            v7 = at<u16>(v2, 4) - 1;
            at<u16>(v2, 4) = P(v7);
            if ( v7 <= 0 )
            {
              at<u16>(v2, 4) = 100;
              at<u16>(v2, 6) = 90;
            }
            if ( at<u16>(v2, 4) == 76 )
            {
              mem<u16>(v2) = 40;
              at<u16>(v2, 2) = 0;
            }
          }
          if ( mem<u16>(v2) )
            --mem<u16>(v2);
          v8 = at<u16>(v2, 2) + 1;
          at<u16>(v2, 2) = P(v8);
          if ( v8 >= 60 )
            at<u16>(v2, 2) = 60;
        }
        unit_matrix(P(v2 + 16));
        rot_x_matrix(-16384, P(v2 + 16));
        trans_matrix(g_plX, (f32)((f32)v5 - 30000.0f), g_plZ, P(v2 + 16));
        set_win_camera(P(v2 + 16), 512.0f);
        hud_edge(kHudRight);  // (port: the minimap at the bottom right)
        g_panelFrame = host_frame_count() + 1;  // (port: the GBA radar's corner picture keeps clear of it)
        disp_panel(kPanel[0], kPanel[1], kPanel[2], kPanel[3], 0x8000u, -2, 12);
        disp_minimap_3d(P(v2));
        chest_markers_draw(P(v2));  // (port: chest_markers, chest_markers_manual.cpp)
        result = disp_minimap_2d_cocpit(P(v2));
        hud_edge(kHudNone);
      }
    }
    else
    {
      result = 0;
      at<u16>(v2, 8) = 0;
      g_dispMode = 1;
    }
  }
  else
  {
    result = 0;
    at<u16>(v2, 8) = 0;
    g_dispMode = 1;
  }
  return;
}
