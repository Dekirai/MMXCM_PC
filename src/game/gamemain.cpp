// gamemain.o: the in-game mode switch (field, battle, demo, world map ...)
// and field part (gimmick) creation.
#include "game/field.h"
#include "game/gimmick.h"
#include "game/mdlware.h"
#include "game/sound.h"
#include "game/subsystems.h"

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
        case 24: each(12, make_part_effect); break;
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
