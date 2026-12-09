// gamemain.o: the in-game mode switch (field, battle, demo, world map ...)
// and field part (gimmick) creation.
#include "game/field.h"
#include "game/gimmick.h"
#include "game/mdlware.h"
#include "game/sound.h"
#include "game/subsystems.h"
#include "game/memory.h"
#include "game/script.h"
#include "platform/challenge.h"

namespace {
void gamemain(task_st* t) {
    ++g_skipFrames;
    check_target_data(0);
    check_target_data(1);
    check_target_data(6);
    s8 m = t->mode;
    if (m == 1) {
        if (g_resetRequest || g_bootTarget < 0) {
            set_fade_shape(0);
            set_fade_out();
            ++t->mode;
        } else if (t->child_done) {
            if (g_gameMode == 11) {
                set_fade_out();
                Stream_FadeOut_Stereo(500);
                ++t->mode;
            } else {
                t->mode = 0;
            }
        }
    } else if (m >= 1) {
        if (m < 3 && !check_fade()) {
            init_gbaradar_status();
            last_door_flg_clear();
            g_pauseCount = 0;
            g_dispMode = 0;
            t->parent->child_done = 1;
            ex_kill_task(0x24100000u, 0x24F00000u);
            kill_task(t);
            set_fog(300000.0f, 300000.0f, 0, 1);
            Stream_Stop_All();
            vibration_stop();
            DVDCancelAll();
            Se_Off_Grp(-1);
            while (static_cast<s16>(Serch_PushARAM()) != 1) Se_Pop();
            movie_stop();
            movie_close();
            g_gameMode = 0;
        }
    } else if (m >= 0) {
        t->child_done = 0;
        switch (g_gameMode) {
        case 0: make_task(s_title, t, 0x24200000u)->mode = 0; break;
        case 1: {
            task_st* c = make_task(s_result, t, 0x24200000u);
            b_pl_recover_bed();
            c->at<s16>(74) = 0;
            c->mode = 0;
            c->at<s32>(32) = 0;
            c->at<s32>(36) = 0;
            set_fade_in();
            break;
        }
        case 2: make_task(thankyou, t, 0x24200000u)->mode = 0; break;
        case 3: {
            task_st* c = make_task(mdemo, t, 0x24200000u);
            c->at<s16>(44) = 16;
            c->mode = -1;
            break;
        }
        case 4: make_demo(t); break;
        case 5: make_worldmap(t); break;
        case 6: make_demoview(t); break;
        case 7: make_field(t); break;
        case 8: make_battle(t); break;
        case 9: {
            task_st* c = make_task(staff, t, 0x24200000u);
            c->at<s32>(36) = 0;
            c->mode = 0;
            break;
        }
        case 10: make_task(gameover, t, 0x24200000u)->mode = 0; break;
        default: break;
        }
        ++t->mode;
    }
}
}  // namespace

void make_part(u8* info, s16 count, task_st* parent) {
    for (s32 i = 0; i < count; ++i, info += 12) {
        u8* list = ptr<u8>(rd32(info + 4));
        s16 n = rds16(info + 8);
        auto each = [&](s32 size, auto fn) {
            for (s32 k = 0; k < n; ++k) fn(list + size * k, parent);
        };
        bool demo = g_gameMode == 4;
        switch (rds32(info)) {
        case 0:
            g_word21AC = 0;
            each(40, make_door);
            break;
        case 1: each(20, make_door2); break;
        case 2:
            if (!demo) {
                each(20, make_itembox);
                make_ibg_stopper(parent);
            }
            break;
        case 4: each(36, make_lift); break;
        case 5: each(24, make_stopper); break;
        case 6: each(40, make_portal); break;
        case 7:
            if (!demo) each(24, make_floortrg);
            break;
        case 8:
            if (!demo) each(20, make_walltrg);
            break;
        case 9: each(20, make_trans); break;
        case 10: each(20, make_recover); break;
        case 11: each(20, make_kaijyo); break;
        case 12:
            if (!demo) each(28, make_guard_roid);
            break;
        case 13: each(28, make_conveyor); break;
        case 14: each(16, make_foot_panel); break;
        case 15:
            if (!demo) each(24, make_alarm);
            break;
        case 16: each(16, make_emtrans); break;
        case 17: each(32, make_gplate); break;
        case 18: each(24, make_jamming); break;
        case 19: each(16, make_elevator); break;
        case 20: each(24, make_vender); break;
        case 21:
            if (!demo) each(28, make_npc0);
            break;
        case 22: each(16, make_gadget); break;
        case 23:
            clear_texscroll();
            each(20, make_texscroll);
            break;
        case 24:
            G<s32>(0x805ABE3C) = 0;  // 80175BF0 (misnamed make_effect): empties the part effect list
            each(12, make_part_effect);
            break;
        default: break;
        }
    }
}

void make_gamemain(task_st* parent) {
    task_st* t = make_task(gamemain, parent, 0x24000000u);
    g_fld7610 = 40000.0f;
    g_fld7614 = 1000.0f;
    g_fld7618 = 10;
    g_subeyePitch = -3640;
    g_subeyeYaw = 0;
    g_subeyeDist = 4000.0f;
    g_subeyeFov = 54;
    g_word2090 = 0;
    g_dispMode = 0;
    g_gameDisp1 = 0;
    g_gameDisp2 = 0;
    t->mode = 0;
}

// ---------------------------------------------------------------- endings, titles

POLY_DIRECT* get_gameover_poly(s16 a1);
void gameover(task_st* t);
POLY_DIRECT* get_staff_poly(s16 a1);
void staff(task_st* t);
void mdemo(task_st* t);
void thankyou(task_st* t);
void s_result(task_st* t);

// 8000EFA8 get_gameover_poly__Fs
POLY_DIRECT* get_gameover_poly(s16 a1) {
    u32 v1 = 0;
    u8* v2 = nullptr;
    f64 v3 = 0;
    f64 v4 = 0;
    f64 v5 = 0;
    f64 v6 = 0;

  if ( a1 == 256 )
    a1 = 255;
  if ( a1 == -256 )
    a1 = -255;
  if ( a1 >= 0 )
    v1 = a1 | 0xFFFFFF00;
  else
    v1 = (-256 * a1) | (-16777216 * a1) | (-65536 * a1) | 0xFF;
  v2 = (u8*)alloc_coord_buf(96);
  v3 = 0.0f;
  v4 = 640.0f;
  *(f32*)v2 = 0.0f;
  v5 = 1.0f;
  mem<f32>(v2 + 4) = v3;
  v6 = 448.0f;
  mem<f32>(v2 + 8) = v3;
  mem<u32>(v2 + 12) = v1;
  mem<f32>(v2 + 16) = v3;
  mem<f32>(v2 + 20) = v3;
  mem<f32>(v2 + 24) = v4;
  mem<f32>(v2 + 28) = v3;
  mem<f32>(v2 + 32) = v3;
  mem<u32>(v2 + 36) = v1;
  mem<f32>(v2 + 40) = v5;
  mem<f32>(v2 + 44) = v3;
  mem<f32>(v2 + 48) = v3;
  mem<f32>(v2 + 52) = v6;
  mem<f32>(v2 + 56) = v3;
  mem<u32>(v2 + 60) = v1;
  mem<f32>(v2 + 64) = v3;
  mem<f32>(v2 + 68) = v5;
  mem<f32>(v2 + 72) = v4;
  mem<f32>(v2 + 76) = v6;
  mem<f32>(v2 + 80) = v3;
  mem<u32>(v2 + 84) = v1;
  mem<f32>(v2 + 88) = v5;
  mem<f32>(v2 + 92) = v5;
  return reinterpret_cast<POLY_DIRECT*>(v2);
}

// 8000F09C gameover__FP7task_st
void gameover(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    u64 v4 = 0;
    s32 v5 = 0;
    u8* v6 = nullptr;
    u64 v7 = 0;
    s32 v8 = 0;
    u8* v9 = nullptr;
    u64 v10 = 0;
    s32 v11 = 0;
    u8* v12 = nullptr;
    u64 v13 = 0;
    s32 v14 = 0;
    u8* v15 = nullptr;
    u64 v16 = 0;
    s32 v17 = 0;
    u8* v18 = nullptr;
    u64 v19 = 0;
    u64 v20 = 0;
    u8* v21 = nullptr;
    u64 v22 = 0;
    s32 v23 = 0;
    u8* v24 = nullptr;
    u64 v25 = 0;
    u32 v26 = 0;
    u32 v27 = 0;
    u8* v28 = nullptr;
    u64 v29 = 0;
    s16 v30 = 0;
    u32 v31 = 0;
    u32 v32 = 0;
    u8* v33 = nullptr;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = (s8)mem<u8>(a1 + 24);
  if ( v2 == 2 )
  {
    switch ( mem<u8>(a1 + 25) )
    {
      case 0u:
        mem<u16>(a1 + 40) = 0;
        mem<u16>(a1 + 42) = 0;
        mem<u16>(a1 + 44) = 0;
        mem<u16>(a1 + 46) = 0;
        mem<u16>(a1 + 48) = 0;
        mem<u32>(a1 + 32) = 0;
        a1 = (u32)mem<u8>(a1 + 25);
        t->at<u8>(25) = (u8)a1 + 1;
        goto LABEL_41;
      case 1u:
        v3 = mem<u32>(a1 + 32);
        t->at<u32>(32) = v3 + 1;
        if ( v3 == 19 )
          Stream_Start(55);
        a1 = (u32)t->at<s16>(40);
        t->at<u16>(40) = (u16)a1 + 4;
        if ( t->at<u16>(40) == 192 )
        {
          ++t->at<u8>(25);
        }
        goto LABEL_41;
      case 2u:
        mem<u16>(a1 + 40) += 4;
        a1 = (u32)mem<s16>(a1 + 42);
        t->at<u16>(42) = (u16)a1 + 4;
        if ( t->at<u16>(40) == 256 )
        {
          ++t->at<u8>(25);
        }
        goto LABEL_41;
      case 3u:
        a1 = (u32)mem<s16>(a1 + 42);
        t->at<u16>(42) = (u16)a1 + 4;
        if ( t->at<u16>(42) == 256 )
        {
          t->at<u32>(32) = 0;
          ++t->at<u8>(25);
        }
        goto LABEL_41;
      case 4u:
        a1 = mem<u32>(a1 + 32);
        t->at<u32>(32) = a1 + 1;
        if ( a1 == (u32)9 )
        {
          ++t->at<u8>(25);
        }
        goto LABEL_41;
      case 5u:
        a1 = (u32)mem<s16>(a1 + 44);
        t->at<u16>(44) = (u16)a1 + 4;
        if ( t->at<u16>(44) == 256 )
        {
          ++t->at<u8>(25);
        }
        goto LABEL_41;
      case 6u:
        a1 = (u32)mem<s16>(a1 + 48);
        t->at<u16>(48) = (u16)a1 + 32;
        if ( t->at<u16>(48) == 256 )
        {
          t->at<u16>(46) = 256;
          ++t->at<u8>(25);
        }
        goto LABEL_41;
      case 7u:
        a1 = (u32)mem<s16>(a1 + 48);
        t->at<u16>(48) = (u16)a1 - 26;
        if ( t->at<s16>(48) < 0 )
        {
          t->at<u16>(48) = 0;
          t->at<u32>(32) = 0;
          ++t->at<u8>(25);
        }
        goto LABEL_41;
      case 8u:
        a1 = mem<u32>(a1 + 32);
        t->at<u32>(32) = a1 + 1;
        if ( a1 == (u32)179 )
        {
          set_fade_out();
          ++t->at<u8>(25);
        }
        goto LABEL_41;
      case 9u:
        a1 = (u32)check_fade();
        if ( a1 )
          goto LABEL_41;
LABEL_40:
        g_gameMode = 11;
        g_gameMode2 = -1;
        mem<u32>(t->at<u32>(12) + 16) = 1;
        kill_task(P(t));
        break;
      default:
LABEL_41:
        if ( t->at<u16>(40) )
        {
          v4 = name2id("gameov1");
          disp_free_sprite(get_gameover_poly(t->at<s16>(40)), 1, v4, 18, 6);
        }
        if ( t->at<u16>(44) )
        {
          v7 = name2id("gameov3");
          disp_free_sprite(get_gameover_poly(t->at<s16>(44)), 1, v7, 18, 5);
        }
        if ( t->at<u16>(42) )
        {
          v10 = name2id("gameov2");
          disp_free_sprite(get_gameover_poly(t->at<s16>(42)), 1, v10, 18, 4);
        }
        if ( t->at<u16>(46) )
        {
          v13 = name2id("gameover");
          disp_free_sprite(get_gameover_poly(t->at<s16>(46)), 1, v13, 18, 3);
        }
        if ( t->at<u16>(48) )
        {
          v16 = name2id("white");
          disp_free_sprite(get_gameover_poly(t->at<s16>(48)), 1, v16, 18, 2);
        }
        if ( t->at<u16>(48) )
        {
          v19 = name2id("gameov5");
          disp_free_sprite(get_gameover_poly(static_cast<s16>(-t->at<s16>(48))), 1, v19, 20, 2);
        }
        break;
    }
  }
  else if ( v2 >= 2 )
  {
    if ( v2 < 4 )
    {
      switch ( mem<u8>(a1 + 25) )
      {
        case 0u:
          Stream_Start(55);
          t->at<u16>(40) = 0;
          t->at<u16>(42) = 0;
          t->at<u16>(44) = 0;
          ++t->at<u8>(25);
          break;
        case 1u:
          a1 = (u32)mem<s16>(a1 + 42);
          t->at<u16>(42) = (u16)a1 + 4;
          if ( t->at<u16>(42) == 256 )
          {
            t->at<u32>(32) = 0;
            ++t->at<u8>(25);
          }
          break;
        case 2u:
          a1 = mem<u32>(a1 + 32);
          t->at<u32>(32) = a1 + 1;
          if ( a1 == (u32)99 )
          {
            ++t->at<u8>(25);
          }
          break;
        case 3u:
          a1 = (u32)mem<s16>(a1 + 44);
          t->at<u16>(44) = (u16)a1 + 64;
          if ( t->at<u16>(44) == 256 )
          {
            t->at<u16>(40) = 256;
            t->at<u32>(32) = 0;
            ++t->at<u8>(25);
          }
          break;
        case 4u:
          a1 = mem<u32>(a1 + 32);
          t->at<u32>(32) = a1 + 1;
          if ( a1 == (u32)9 )
          {
            ++t->at<u8>(25);
          }
          break;
        case 5u:
          a1 = (u32)mem<s16>(a1 + 44);
          t->at<u16>(44) = (u16)a1 - 24;
          if ( t->at<s16>(44) < 0 )
          {
            t->at<u16>(44) = 0;
            t->at<u32>(32) = 0;
            ++t->at<u8>(25);
          }
          break;
        case 6u:
          a1 = mem<u32>(a1 + 32);
          t->at<u32>(32) = a1 + 1;
          if ( a1 == (u32)179 )
          {
            set_fade_out();
            ++t->at<u8>(25);
          }
          break;
        case 7u:
          a1 = (u32)check_fade();
          if ( !a1 )
            goto LABEL_40;
          break;
        default:
          break;
      }
      if ( t->at<u16>(40) )
      {
        v22 = name2id("gameov4");
        disp_free_sprite(get_gameover_poly(t->at<s16>(40)), 1, v22, 18, 4);
      }
      if ( t->at<u16>(42) )
      {
        v25 = name2id("gameove2");
        disp_free_sprite(get_gameover_poly(t->at<s16>(42)), 1, v25, 18, 3);
      }
      if ( t->at<u16>(44) )
      {
        v29 = name2id("white");
        disp_free_sprite(get_gameover_poly(t->at<s16>(44)), 1, v29, 18, 2);
      }
    }
  }
  else if ( mem<u8>(a1 + 24) )
  {
    if ( v2 >= 0 )
    {
      a1 = (u32)arc_sync(0);
      if ( !a1 )
      {
        set_fade_in_fast();
        a1 = (u32)g_frameCount;
        if ( g_scenario == 10 )
          t->at<u8>(24) = 3;
        else
          t->at<u8>(24) = 2;
        t->at<u8>(25) = 0;
      }
    }
  }
  else
  {
    if ( g_language )
    {
      if ( g_language == 1 )
        load_arc(27);
      else
        load_arc(28);
    }
    else
    {
      load_arc(26);
    }
    ++t->at<u8>(24);
  }
  return;
}

// 8000F770 get_staff_poly__Fs
POLY_DIRECT* get_staff_poly(s16 a1) {
    f32 x0 = 0.0f, x1 = 640.0f;
    if (a1 == 1) {
        x1 = 320.0f;
    } else if (a1 == 2) {
        x0 = 320.0f;
    }
    auto* v = static_cast<POLY_DIRECT*>(alloc_coord_buf(96));
    v[0] = {x0, 0.0f, 0.0f, 0xFFFFFFFFu, 0.0f, 0.0f};
    v[1] = {x1, 0.0f, 0.0f, 0xFFFFFFFFu, 1.0f, 0.0f};
    v[2] = {x0, 448.0f, 0.0f, 0xFFFFFFFFu, 0.0f, 1.0f};
    v[3] = {x1, 448.0f, 0.0f, 0xFFFFFFFFu, 1.0f, 1.0f};
    return v;
}

// 8000F86C staff__FP7task_st
void staff(task_st* t) {
    s32 result = 0;
    s8 v3 = 0;
    s32 v4 = 0;
    s32 v5 = 0;
    u64 v6 = 0;
    s32 v7 = 0;
    u8* v8 = nullptr;
    s32 v9 = 0;
    s32 v10 = 0;
    u64 v11 = 0;
    s32 v12 = 0;
    u8* v13 = nullptr;
    s32 v14 = 0;
    u8* v15 = nullptr;
    u64 v16 = 0;
    s32 v17 = 0;
    u8* v18 = nullptr;
    s32 v19 = 0;
    u8* v20 = nullptr;
    s32 v21 = 0;
    u64 v22 = 0;
    u32 v23 = 0;
    u32 v24 = 0;
    u8* v25 = nullptr;
    u64 v26 = 0;
    u32 v27 = 0;
    u32 v28 = 0;
    u8* v29 = nullptr;

  v3 = t->at<u8>(24);
  result = (s32)(gc<u8>(0x80290000));
  if ( v3 == 2 )
  {
    switch ( t->at<u8>(25) )
    {
      case 0u:
        v4 = t->at<u32>(32);
        t->at<u32>(32) = v4 + 1;
        if ( !v4 )
        {
          Stream_Start(44);
          t->at<u32>(32) = 0;
          set_fade_in();
          ++t->at<u8>(25);
        }
        break;
      case 1u:
        v5 = t->at<u32>(32);
        t->at<u32>(32) = v5 + 1;
        if ( v5 == 421 )
        {
          set_fade_out();
          ++t->at<u8>(25);
        }
        goto LABEL_21;
      case 2u:
        if ( !check_fade() )
        {
          t->at<u16>(40) = 0;
          t->at<u32>(32) = 0;
          set_fade_in();
          ++t->at<u8>(25);
        }
LABEL_21:
        disp_free_sprite(get_staff_poly(0), 1, name2id("logo_00"), 17, -1);
        break;
      case 3u:
        v9 = t->at<u32>(32) + 1;
        t->at<u32>(32) = v9;
        v10 = 2 * t->at<s16>(40);
        if ( v9 == rds16(gc<u8>(0x8028BD98) + 2 * (v10)) - 32 )
        {
          if ( rds16(gc<u8>(0x8028BD98) + 2 * (v10 + 1)) == rds16(gc<u8>(0x8028BD98) + 2 * (v10 + 3)) )
            set_fade_shape(2);
          set_fade_out();
          ++t->at<u8>(25);
        }
        disp_free_sprite(get_staff_poly(1), 1, name2id(P(rd32(gc<u8>(0x8028BCEC) + 4 * (rds16(gc<u8>(0x8028BD98) + 2 * (2 * t->at<s16>(40) + 1)))))), 17, -1);
        disp_free_sprite(get_staff_poly(2), 1, name2id(P(rd32(gc<u8>(0x8028BD24) + 4 * (t->at<s16>(40))))), 17, -1);
        break;
      case 4u:
        disp_free_sprite(get_staff_poly(1), 1, name2id(P(rd32(gc<u8>(0x8028BCEC) + 4 * (rds16(gc<u8>(0x8028BD98) + 2 * (2 * t->at<s16>(40) + 1)))))), 17, -1);
        disp_free_sprite(get_staff_poly(2), 1, name2id(P(rd32(gc<u8>(0x8028BD24) + 4 * (t->at<s16>(40))))), 17, -1);
        if ( !check_fade() )
        {
          ++t->at<u16>(40);
          t->at<u32>(32) = 0;
          set_fade_in();
          if ( rds16(gc<u8>(0x8028BD98) + 2 * (2 * t->at<s16>(40))) >= 0 )
            --t->at<u8>(25);
          else
            ++t->at<u8>(25);
        }
        break;
      case 5u:
        v21 = t->at<u32>(32);
        t->at<u32>(32) = v21 + 1;
        if ( v21 == 121 )
        {
          set_fade_out();
          ++t->at<u8>(25);
        }
        disp_free_sprite(get_staff_poly(0), 1, name2id("logo_01"), 17, -1);
        break;
      case 6u:
        if ( !check_fade() )
          ++t->at<u8>(24);
        disp_free_sprite(get_staff_poly(0), 1, name2id("logo_01"), 17, -1);
        break;
      default:
        break;
    }
    result = t->at<u32>(36);
    t->at<u32>(36) = result + 1;
  }
  else if ( v3 >= 2 )
  {
    if ( v3 < 4 )
    {
      if ( g_gameMode2 == 999 )
      {
        g_gameMode = 11;
        g_gameMode2 = -1;
      }
      else
      {
        g_gameMode = 4;
        g_gameMode2 = 104;
      }
      mem<u32>(t->at<u32>(12) + 16) = 1;
      return kill_task(P(t));
    }
  }
  else if ( v3 )
  {
    if ( v3 >= 0 )
    {
      result = arc_sync(0);
      if ( !result )
      {
        t->at<u32>(32) = 0;
        ++t->at<u8>(24);
        t->at<u8>(25) = 0;
      }
    }
  }
  else
  {
    if ( g_language )
    {
      if ( g_language == 1 )
        load_arc(24);
      else
        load_arc(25);
    }
    else
    {
      load_arc(23);
    }
    ++t->at<u8>(24);
  }
  return;
}

// 8000FD30 mdemo__FP7task_st
void mdemo(task_st* t) {
    s32 v2 = 0;
    const u8* v3 = nullptr;
    s32 v4 = 0;
    s32 v5 = 0;
    s32 v6 = 0;
    u64 v7 = 0;
    s32 v8 = 0;
    const u8* v9 = nullptr;
    s32 v10 = 0;
    s32 v11 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  v2 = (s8)mem<u8>(a1 + 24);
  if ( mem<u8>(a1 + 24) )
  {
    if ( (mem<u8>(a1 + 24) & 0x80u) == 0 )
    {
      if ( v2 < 2 )
      {
        if ( !g_option21C6 && g_language > 0 )
        {
          v3 = gc<u8>(0x8028BC6C);  // caption timing: start, end, pad, caption
          v4 = 0;
          v5 = t->at<s16>(44);
          if ( v5 > 0 )
          {
            while ( 1 )
            {
              v6 = t->at<u32>(32);
              if ( v6 >= rds16(v3) && v6 <= rds16(v3 + 2) )
                break;
              v3 += 8;
              ++v4;
              if ( !--v5 )
                goto LABEL_20;
            }
            v7 = name2id("u10090");
            disp_caption(v7, rds16(gc<u8>(0x8028BC6C) + 2 * (4 * v4 + 2)));
          }
        }
LABEL_20:
        v8 = 0;
        a1 = (u32)++t->at<u32>(32);
        g_errorCount = (s32)a1;
        if ( (g_pad[0].held & 0x1000) != 0 )
        {
          a1 = t->at<u32>(40);
          t->at<u32>(40) = a1 + 1;
          v8 = a1 == (u32)119;
        }
        else
        {
          t->at<u32>(40) = 0;
        }
        if ( v8 && !t->child_done )
          t->child_done = 1;
        if ( t->child_done == 2 )
        {
          v9 = gc<u8>(0x8028BC60) + 12 * g_gameMode2;  // movie, next mode, next mode2
          v10 = rds32(v9 + 4);
          v11 = rds32(v9 + 8);
          g_gameMode = v10;
          g_gameMode2 = v11;
          mem<u32>(t->at<u32>(12) + 16) = 1;
          return kill_task(P(t));
        }
      }
    }
    else if ( v2 >= -1 )
    {
      if ( g_language == 2 )
        make_arc_tbl(0, 1, "data/demo/cap/ger/u10090.arc");
      else
        make_arc_tbl(0, 1, "data/demo/cap/fre/u10090.arc");
      make_arc_tbl(1, 99, nullptr);
      load_arc(0);
      ++t->at<u8>(24);
    }
  }
  else
  {
    a1 = (u32)arc_sync(0);
    if ( !a1 )
    {
      t->child_done = 0;
      make_movie(P(t), rds16(gc<u8>(0x8028BC60) + 2 * (6 * g_gameMode2)));
      t->at<u32>(40) = 0;
      t->at<u32>(32) = 0;
      ++t->at<u8>(24);
    }
  }
  return;
}

// 8000FF94 thankyou__FP7task_st
void thankyou(task_st* t) {
    s32 v2 = 0;
    s32 v3 = 0;
    s32 v4 = 0;
    u8* v7 = nullptr;
    f64 v8 = 0;
    u8* v9 = nullptr;
    f64 v10 = 0;
    f64 v11 = 0;
    f64 v12 = 0;
    u64 v13 = 0;

  v2 = (s8)t->at<u8>(24);
  if ( v2 == 2 )
  {
    v3 = 0;
    if ( t->at<s32>(32) > 300 )
      v3 = (g_pad[0].trig & 0x1F00) != 0;
    v4 = t->at<u32>(32);
    t->at<u32>(32) = v4 + 1;
    if ( v4 == 899 || v3 )
    {
      set_fade_out();
      ++t->at<u8>(24);
    }
  }
  else if ( v2 >= 2 )
  {
    if ( v2 < 4 && !check_fade() )
    {
      vibration_stop();
      Stream_Stop_All();
      Se_Off_Grp(-1);
      g_gameMode = 11;
      g_gameMode2 = -1;
      mem<u32>(t->at<u32>(12) + 16) = 1;
      return kill_task(P(t));
    }
  }
  else if ( t->at<u8>(24) )
  {
    if ( v2 >= 0 && !arc_sync(0) )
    {
      set_fade_in();
      t->at<u32>(32) = 0;
      ++t->at<u8>(24);
    }
  }
  else
  {
    load_arc(15);
    ++t->at<u8>(24);
  }
  v7 = (u8*)alloc_coord_buf(96);
  v8 = 0.0f;
  v9 = (u8*)v7;
  *(f32*)v7 = 0.0f;
  v10 = 640.0f;
  mem<f32>(v7 + 4) = v8;
  v11 = 1.0f;
  mem<f32>(v7 + 8) = v8;
  v12 = 448.0f;
  mem<u32>(v7 + 12) = -1;
  mem<f32>(v7 + 16) = v8;
  mem<f32>(v7 + 20) = v8;
  mem<f32>(v7 + 24) = v10;
  mem<f32>(v7 + 28) = v8;
  mem<f32>(v7 + 32) = v8;
  mem<u32>(v7 + 36) = -1;
  mem<f32>(v7 + 40) = v11;
  mem<f32>(v7 + 44) = v8;
  mem<f32>(v7 + 48) = v8;
  mem<f32>(v7 + 52) = v12;
  mem<f32>(v7 + 56) = v8;
  mem<u32>(v7 + 60) = -1;
  mem<f32>(v7 + 64) = v8;
  mem<f32>(v7 + 68) = v11;
  mem<f32>(v7 + 72) = v10;
  mem<f32>(v7 + 76) = v12;
  mem<f32>(v7 + 80) = v8;
  mem<u32>(v7 + 84) = -1;
  mem<f32>(v7 + 88) = v11;
  mem<f32>(v7 + 92) = v11;
  v13 = name2id("thankyou");
  return disp_free_sprite(P(v9), 1, v13, 17, -1);
}

// 8001017C s_result__FP7task_st
void s_result(task_st* t) {
    u64 v2 = 0;
    u64 v3 = 0;
    u64 v4 = 0;
    u64 v5 = 0;
    u64 v6 = 0;
    u64 v7 = 0;
    s16 v8 = 0;
    u64 v9 = 0;
    u64 v10 = 0;
    u64 v11 = 0;
    const u8* v12 = nullptr;
    s32 v13 = 0;
    s32 v14 = 0;
    s32 v15 = 0;
    u64 v16 = 0;
    s32 v17 = 0;
    s32 v18 = 0;
    u64 v19 = 0;
    s32 v20 = 0;
    s32 v21 = 0;
    u64 v23 = 0;
    u64 v24 = 0;
    u32 a1 = reinterpret_cast<u32>(t);
  switch ( mem<u8>(a1 + 24) )
  {
    case 0u:
      a1 = (u32)check_fade();
      if ( !a1 )
      {
        t->child_done = 0;
        switch ( g_scenario )
        {
          case 1:
            set_string_dic(0, 0, 1);
            v2 = name2id("common");
            make_kaiwawin(v2, 101, P(t));
            ++t->at<u8>(24);
            break;
          case 2:
            set_string_dic(0, 0, 2);
            v3 = name2id("common");
            make_kaiwawin(v3, 100, P(t));
            ++t->at<u8>(24);
            break;
          case 4:
            t->at<u32>(32) = 1;
            set_string_dic(0, 0, 5);
            v4 = name2id("common");
            make_kaiwawin(v4, 100, P(t));
            ++t->at<u8>(24);
            break;
          case 6:
            pl_del(2);
            set_string_dic(0, 0, 2);
            v5 = name2id("common");
            make_kaiwawin(v5, 101, P(t));
            ++t->at<u8>(24);
            break;
          default:
            if ( g_scenario == 10 )
              challenge::game_cleared();  // port: the badges of a challenge run (platform/challenge.h)
            if ( g_scenario != 10 || (++g_word21BC, check_target_data(19), check_flag(1926)) )
            {
              set_fade_in();
              t->at<u8>(24) = 4;
            }
            else
            {
              flag_on(1926);
              v6 = name2id("common");
              make_kaiwawin(v6, 185, P(t));
              ++t->at<u8>(24);
            }
            break;
        }
      }
      return;
    case 1u:
      a1 = mem<u32>(a1 + 16);
      if ( a1 == (u32)1 )
      {
        if ( t->at<u32>(32) == 1 )
        {
          t->at<u32>(32) = 0;
          t->child_done = 0;
          v7 = name2id("common");
          return make_kaiwawin(v7, 98, P(t));
        }
        else
        {
          set_fade_out();
          ++t->at<u8>(24);
        }
      }
      else if ( (s32)a1 >= 100 )
      {
        t->child_done = 0;
        v8 = (u16)a1 - 100;
        v9 = name2id("common");
        return make_kaiwawin(v9, v8, P(t));
      }
      return;
    case 2u:
      a1 = (u32)check_fade();
      if ( !a1 )
      {
        set_fade_in();
        a1 = (u32)g_frameCount;
        if ( g_scenario == 4 )
        {
          t->child_done = 0;
          make_help(P(t), 17, 1);
          ++t->at<u8>(24);
        }
        else
        {
          t->at<u8>(24) = 4;
        }
      }
      return;
    case 3u:
      if ( mem<u32>(a1 + 16) == 2 )
      {
        pl_add(5);
        set_fade_in();
        ++t->at<u8>(24);
      }
      return;
    case 4u:
      if ( !check_fade() )
      {
        Stream_Start(70);
        t->child_done = 0;
        if ( g_scenario == 10 )
        {
          t->at<u16>(74) = 1;
          v10 = name2id("common");
          make_kaiwawin(v10, 180, P(t));
        }
        else
        {
          set_string_num(99, g_scenario);
          v11 = name2id("common");
          make_kaiwawin(v11, 150, P(t));
          ++g_scenario;
        }
        last_door_flg_clear();
        g_prevStage = -1;
        g_areaTimer = 0;
        set_flag_on();
        g_stage = 2;
        v12 = gc<u8>(0x8028BBE8) + 12 * g_gameMode2;  // chapter, next mode, next mode2
        v13 = rds32(v12 + 8);
        g_gameMode = rds32(v12 + 4);
        g_gameMode2 = v13;
        ++t->at<u8>(24);
      }
      goto LABEL_69;
    case 5u:
      v14 = mem<u32>(a1 + 16);
      if ( v14 == 2 )
      {
        set_fade_out();
        t->at<u8>(24) = 7;
      }
      else if ( v14 >= 100 )
      {
        t->child_done = 0;
        v15 = (s16)(v14 - 100);
        v16 = name2id("common");
        make_kaiwawin(v16, v15, P(t));
        if ( v15 == 152 || v15 == 182 )
          ++t->at<u8>(24);
      }
      goto LABEL_69;
    case 6u:
      v17 = mem<u32>(a1 + 16);
      if ( v17 == 2 )
      {
        set_fade_out();
        t->at<u8>(24) = 9;
      }
      else if ( v17 >= 100 )
      {
        t->child_done = 0;
        v18 = (s16)(v17 - 100);
        v19 = name2id("common");
        make_kaiwawin(v19, v18, P(t));
        if ( v18 == 150 || v18 == 180 )
          --t->at<u8>(24);
      }
      goto LABEL_69;
    case 7u:
      if ( !check_fade() )
      {
        t->child_done = 0;
        make_memcard(1u, P(t));
        ++t->at<u8>(24);
      }
      goto LABEL_69;
    case 8u:
      v20 = mem<u32>(a1 + 16);
      if ( v20 == 1 )
      {
        set_fade_in();
        t->at<u8>(24) = 11;
      }
      else if ( v20 == 2 )
      {
        Stream_FadeOut_Stereo(2000);
        t->at<u8>(24) = 10;
      }
      return;
    case 9u:
      if ( !check_fade() )
        ++t->at<u8>(24);
      goto LABEL_69;
    case 0xAu:
      if ( check_fade() )
        return disp_panel(0, 0, 640, 448, 0xFFu, 17, 6);
      v21 = t->at<u32>(36);
      t->at<u32>(36) = v21 + 1;
      if ( v21 <= 10 )
        return disp_panel(0, 0, 640, 448, 0xFFu, 17, 6);
      if ( t->at<u16>(74) == 1 )
      {
        g_gameMode = 11;
        g_gameMode2 = -1;
      }
      vibration_stop();
      Stream_Stop_All();
      Se_Off_Grp(-1);
      mem<u32>(t->at<u32>(12) + 16) = 1;
      return kill_task(P(t));
    case 0xBu:
      if ( !check_fade() )
      {
        t->child_done = 0;
        if ( t->at<u16>(74) == 1 )
        {
          v23 = name2id("common");
          make_kaiwawin(v23, 182, P(t));
        }
        else
        {
          v24 = name2id("common");
          make_kaiwawin(v24, 152, P(t));
        }
        t->at<u8>(24) = 6;
      }
LABEL_69:
      disp_sprite(0, 0, 539, 0xFFFFFFFF, 17, 6, nullptr);
      break;
    default:
      return;
  }
  return;
}





// ------------------------------------------------------ chapter title card
// S_TITLE_WORK (t+24): +0 mode, +1 phase, +2 step, +8 timer, +16/+20 cross
// line fades, +24 flash, +28 background level, +30 mask opening,
// +32/+34 caption x, +36/+38 caption velocity, +40 overlay alpha.
// Chapter textures (DOL table, 4 names per chapter): background, title,
// subtitle, overlay.
namespace {
u64 chapter_tex(s32 i) { return name2id(gc_str(rd32(gc<u8>(0x8028BB28) + 16 * g_gameMode2 + 4 * i))); }

void title_quad(POLY_DIRECT* v, f32 x0, f32 y0, f32 x1, f32 y1, u32 c0, u32 c1) {
    v[0] = {x0, y0, 0.0f, c0, 0.0f, 0.0f};
    v[1] = {x1, y0, 0.0f, c0, 1.0f, 0.0f};
    v[2] = {x0, y1, 0.0f, c1, 0.0f, 1.0f};
    v[3] = {x1, y1, 0.0f, c1, 1.0f, 1.0f};
}

void fullscreen(u64 tex, u32 color, s32 blend, s16 prio) {
    auto* v = static_cast<POLY_DIRECT*>(alloc_coord_buf(96));
    title_quad(v, 0.0f, 0.0f, 640.0f, 448.0f, color, color);
    disp_free_sprite(v, 1, tex, blend, prio);
}

// Title and subtitle banners slide in with 7 trailing echo copies.
void disp_title_caps(u8* w) {
    s16 x1 = at<s16>(w, 32);
    if (x1 == -640) return;
    const u8* offs = gc<u8>(0x8028BBD8);
    const u8* alphas = gc<u8>(0x805AB3C0);
    auto layers = [&](s16 x, s16 vel, f32 y0, f32 y1, u64 tex) {
        auto* v = static_cast<POLY_DIRECT*>(alloc_coord_buf(672));
        for (s32 i = 0; i < 7; ++i, v += 4) {
            u32 alpha;
            if (vel)
                alpha = alphas[i];
            else if (i < 6)
                continue;
            else
                alpha = 0xFF;
            u32 color = alpha | 0xFFFFFF00u;
            f32 off = static_cast<f32>(rds16(offs + 2 * i));
            title_quad(v, ppc_fadds(static_cast<f32>(x), off), y0, ppc_fadds(static_cast<f32>(x + 640), off), y1, color,
                       color);
            disp_free_sprite(v, 1, tex, 18, 5);
        }
    };
    layers(x1, at<s16>(w, 36), 94.0f, 190.0f, chapter_tex(1));
    // the original tests the title's x (+0x20) again here, not the
    // subtitle's: the subtitle layer is drawn whenever the title is
    s16 x2 = at<s16>(w, 34);
    f32 dy = (g_language == 1 && g_gameMode2 == 5) ? 29.0f : 0.0f;
    layers(x2, at<s16>(w, 38), ppc_fadds(190.0f, dy), ppc_fadds(318.0f, dy), chapter_tex(2));
}

// Black shutters opening diagonally.
void disp_title_mask(u8* w) {
    s16 m = at<s16>(w, 30);
    if (m == 400) return;
    auto* v = static_cast<POLY_DIRECT*>(alloc_coord_buf(384));
    // the original adds in integers and converts the sums
    auto f = [m](s32 d) { return static_cast<f32>(d + m); };
    auto g = [m](s32 d) { return static_cast<f32>(d - m); };
    const f32 pts[16][2] = {
        {g(0), 0.0f}, {g(64), 0.0f}, {g(0), 448.0f}, {g(290), 244.0f},
        {f(290), 244.0f}, {f(640), 0.0f}, {f(480), 448.0f}, {f(640), 448.0f},
        {64.0f, g(0)}, {640.0f, g(0)}, {290.0f, g(244)}, {290.0f, g(244)},
        {0.0f, f(448)}, {290.0f, f(244)}, {480.0f, f(448)}, {480.0f, f(448)},
    };
    const f32 uv[4][2] = {{0.0f, 0.0f}, {1.0f, 0.0f}, {0.0f, 1.0f}, {1.0f, 1.0f}};
    for (s32 i = 0; i < 16; ++i) v[i] = {pts[i][0], pts[i][1], 0.0f, 0xFFu, uv[i & 3][0], uv[i & 3][1]};
    disp_free_sprite(v, 4, name2id("white"), 17, 6);
}

// Two diagonal light streaks.
void disp_title_cross(u8* w) {
    auto* v = static_cast<POLY_DIRECT*>(alloc_coord_buf(192));
    auto streak = [&](POLY_DIRECT* q, f32 a, f32 x0, f32 x1, f32 x2, f32 x3) {
        u32 c1 = static_cast<u8>(static_cast<s32>(ppc_fmuls(127.0f, a)));
        u32 top = ((c1 + 128) << 24) | ((c1 + 128) << 16) | 0xFF;
        u32 b = static_cast<u32>(static_cast<s32>(ppc_fmuls(255.0f, a)));
        u32 bottom = (b << 24) | ((b << 16) & 0xFF0000) | 0xFF;
        q[0] = {x0, 0.0f, 0.0f, top, 0.0f, 0.0f};
        q[1] = {x1, 0.0f, 0.0f, top, 1.0f, 0.0f};
        q[2] = {x2, 448.0f, 0.0f, bottom, 0.0f, 1.0f};
        q[3] = {x3, 448.0f, 0.0f, bottom, 1.0f, 1.0f};
        disp_free_sprite(q, 1, name2id("white"), 20, 5);
    };
    streak(v, at<f32>(w, 16), 60.0f, 68.0f, 476.0f, 484.0f);
    if (at<s8>(w, 2) >= 5) streak(v + 4, at<f32>(w, 20), 636.0f, 644.0f, -4.0f, 4.0f);
}

void title_card(u8* w) {
    disp_title_mask(w);
    u32 bg = static_cast<u32>(at<s16>(w, 28));
    fullscreen(chapter_tex(0), (bg << 8) | (bg << 24) | (bg << 16) | 0xFF, 17, -1);
    disp_title_caps(w);
    if (at<s16>(w, 40)) fullscreen(chapter_tex(3), static_cast<u32>(at<s16>(w, 40)) | 0xFFFFFF00u, 18, 6);
}

// Moves a caption toward x = 128, bounces back to 0 and stops.
void slide(s16& x, s16& vel) {
    if (vel > 0) {
        x = static_cast<s16>(x + vel);
        if (x >= 128) {
            x = 128;
            vel = static_cast<s16>(-vel);
        }
    } else if (vel < 0) {
        x = static_cast<s16>(x + vel);
        if (x <= 0) {
            x = 0;
            vel = 0;
        }
    }
}
}  // namespace

void s_title(task_st* t) {
    u8* w = &t->at<u8>(24);
    s8 mode = t->mode;
    u8& phase = t->ref<u8>(25);
    u8& step = t->ref<u8>(26);
    s32& timer = t->ref<s32>(32);
    f32& flash = t->ref<f32>(48);
    auto grow = [](f32& v, f32 d) {
        v = ppc_fadds(v, d);
        if (v >= 1.0f) {
            v = 1.0f;
            return true;
        }
        return false;
    };
    auto shrink = [](f32& v, f32 d) {
        v = ppc_fsubs(v, d);
        if (v <= 0.0f) {
            v = 0.0f;
            return true;
        }
        return false;
    };
    auto flash_panel = [&] {
        disp_title_cross(w);
        disp_panel(0, 0, 640, 448, static_cast<u32>(static_cast<s32>(ppc_fmuls(255.0f, flash))) | 0xFFFFFF00u, 18, 4);
    };
    if (mode == 0) {
        load_arc(g_language == 0 ? 11 : (g_language == 1 ? 12 : 13));
        ++t->mode;
        return;
    }
    if (mode == 1) {
        if (!arc_sync(0)) {
            t->at<s16>(52) = 255;
            t->at<s16>(54) = 0;
            t->at<s16>(56) = -640;
            t->at<s16>(58) = -640;
            t->at<s16>(60) = 64;
            t->at<s16>(62) = 0;
            t->at<s16>(64) = 0;
            timer = 0;
            set_fade_in();
            ++t->mode;
            phase = 0;
            step = 0xFF;
        }
        return;
    }
    if (mode == 2) {
        if (phase == 0) {
            switch (step) {
            case 0xFF:
                if (!check_fade()) {
                    t->at<f32>(40) = 0.0f;
                    timer = 0;
                    ++step;
                }
                break;
            case 0:
                if (timer++ == 7) {
                    Stream_Start(54);
                    ++step;
                }
                break;
            case 1:
                if (grow(t->ref<f32>(40), 0.2f)) {
                    flash = 0.0f;
                    ++step;
                }
                disp_title_cross(w);
                break;
            case 2:
                if (grow(flash, 0.34f)) ++step;
                flash_panel();
                break;
            case 3:
                if (shrink(flash, 0.34f)) {
                    timer = 0;
                    ++step;
                }
                flash_panel();
                break;
            case 4:
                if (timer++ == 1) {
                    t->at<f32>(44) = 0.0f;
                    ++step;
                }
                disp_title_cross(w);
                break;
            case 5:
                if (grow(t->ref<f32>(44), 0.2f)) ++step;
                disp_title_cross(w);
                break;
            case 6:
            case 9:
                if (grow(flash, 0.34f)) ++step;
                flash_panel();
                break;
            case 7:
                if (shrink(flash, 0.34f)) {
                    timer = 0;
                    ++step;
                }
                flash_panel();
                break;
            case 8:
                if (timer++ == 15) ++step;
                disp_title_cross(w);
                break;
            case 10:
                if (shrink(flash, 0.34f)) {
                    ++phase;
                    step = 0;
                }
                disp_panel(0, 0, 640, 448, static_cast<u32>(static_cast<s32>(ppc_fmuls(255.0f, flash))) | 0xFFFFFF00u, 18,
                           4);
                break;
            default: break;
            }
        } else if (phase == 1) {
            switch (step) {
            case 0: {
                s16& m = t->ref<s16>(54);
                m = static_cast<s16>(m + 22);
                if (m >= 400) {
                    m = 400;
                    timer = 0;
                    ++step;
                }
                break;
            }
            case 1:
                if (timer++ == 14) ++step;
                break;
            case 2: {
                s16& bg = t->ref<s16>(52);
                bg = static_cast<s16>(bg - 5);
                if (bg <= 128) {
                    bg = 128;
                    timer = 0;
                    ++step;
                }
                break;
            }
            case 3:
                if (timer++ == 19) {
                    ++phase;
                    step = 0;
                }
                break;
            default: break;
            }
        } else if (phase == 2) {
            if (step == 0) {
                s16& a = t->ref<s16>(64);
                a = static_cast<s16>(a + 16);
                if (a >= 256) {
                    a = 255;
                    timer = 0;
                    ++step;
                }
            } else if (step == 1 && timer++ == 29) {
                ++phase;
                step = 0;
            }
        } else if (phase == 3) {
            if (step == 0) {
                s16 &x1 = t->ref<s16>(56), &x2 = t->ref<s16>(58);
                s16 &v1 = t->ref<s16>(60), &v2 = t->ref<s16>(62);
                slide(x1, v1);
                if (v1 > 0 && x1 > -128 && x2 == -640) v2 = 64;
                slide(x2, v2);
                if (!v1 && !x1 && !v2 && !x2) {
                    timer = 0;
                    ++step;
                }
            } else if (step == 1) {
                if (timer++ == 239 || (g_pad[0].trig & BTN_START)) {
                    set_fade_out();
                    ++t->mode;
                }
            }
        }
        title_card(w);
        return;
    }
    if (mode == 3) {
        if (check_fade()) {
            title_card(w);
            return;
        }
        vibration_stop();
        Stream_Stop_All();
        Se_Off_Grp(-1);
        g_gameMode = 7;
        if (g_gameMode2 <= 1)
            g_gameMode2 = 66374;
        else if (g_gameMode2 == 2)
            g_gameMode2 = 131649;
        else
            g_gameMode2 = -1;
        t->parent->child_done = 1;
        kill_task(t);
    }
}
