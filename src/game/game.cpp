// game.o: game flow task (logo -> title -> game main), event flags.
#include "game/game.h"

#include "game/mdlware.h"
#include "game/sound.h"
#include "game/subsystems.h"

s32 check_flag(s16 flag) { return (g_flags[flag / 32] & (1u << (flag % 32))) != 0; }
void flag_off(s16 flag) { g_flags[flag / 32] &= ~(1u << (flag % 32)); }
void flag_on(s16 flag) { g_flags[flag / 32] |= 1u << (flag % 32); }

namespace {
void logo(task_st* t) {
    s8 m = t->mode;
    if (m == 1) {
        if (!arc_sync(0)) {
            set_fade_in();
            t->at<s32>(32) = 0;
            t->mode = 2;
        }
    } else if (m >= 1) {
        if (m == 3) {
            if (!check_fade()) {
                g_word3910 = 0;
                t->parent->child_done = 1;
                kill_task(t);
                return;
            }
        } else if (m < 3) {
            if (t->at<s32>(32)++ == 99 || (g_pad[0].trig & BTN_START)) {
                set_fade_out();
                ++t->mode;
            }
        }
    } else if (m == -1) {
        if (t->at<s32>(32)++ == 59) ++t->mode;
    } else if (m >= -1) {
        load_arc(19);
        ++t->mode;
    }
    auto* v = static_cast<POLY_DIRECT*>(alloc_coord_buf(96));
    v[0] = {0.0f, 0.0f, 0.0f, 0xFFFFFFFFu, 0.0f, 0.0f};
    v[1] = {640.0f, 0.0f, 0.0f, 0xFFFFFFFFu, 1.0f, 0.0f};
    v[2] = {0.0f, 448.0f, 0.0f, 0xFFFFFFFFu, 0.0f, 1.0f};
    v[3] = {640.0f, 448.0f, 0.0f, 0xFFFFFFFFu, 1.0f, 1.0f};
    if (t->mode >= 2) {
        disp_free_sprite(v, 1, name2id("cap_logo"), 17, -1);
        if (g_word3910) print_dfont(32, 424, make_str("%s", g_serial), 0xC0A0A0FFu, 17, 2);
    }
}
}  // namespace

void game_task(task_st* t) {
    if (t->mode < 4) {
        g_word390C = 0;
        if (g_resetRequest) {
            g_gameMode2 = 0;
            set_fade_out();
            t->mode = 5;
        }
    }
    switch (t->mode) {
    case 0:
        if (g_gameMode2 == -2) {
            t->child_done = 0;
            task_st* c = make_task(title_task, t, 0x23000000u);
            c->at<s16>(42) = 0;
            c->at<s16>(44) = 0;
            c->at<s32>(32) = 0;
            c->at<s32>(36) = 0;
            c->mode = -2;
            t->mode = 3;
        } else {
            t->child_done = 0;
            task_st* c = make_task(logo, t, 0x22000000u);
            c->mode = 0;
            c->at<s32>(32) = 0;
            c->mode = -1;
            ++t->mode;
        }
        break;
    case 1:
        if (t->child_done) {
            t->child_done = 0;
            make_movie(t, 0);
            ++t->mode;
        }
        break;
    case 2:
        if ((g_pad[0].trig & BTN_START) && !t->child_done) t->child_done = 1;
        if (t->child_done == 2) {
            t->child_done = 0;
            task_st* c = make_task(title_task, t, 0x23000000u);
            c->at<s16>(42) = 0;
            c->at<s16>(44) = 0;
            c->at<s32>(32) = 0;
            c->at<s32>(36) = 0;
            c->mode = -2;
            ++t->mode;
        }
        break;
    case 3:
        if (t->child_done == 2) {
            t->child_done = 0;
            make_gamemain(t);
            ++t->mode;
        } else if (t->child_done == 1) {
            t->mode = 0;
        }
        break;
    case 4:
        if (t->child_done) t->mode = 0;
        break;
    case 5:
        if (!check_fade()) {
            ex_kill_task(0x21000000u, 0x2F000000u);
            ex_kill_task(0x20000001u, 0x20000001u);
            Stream_Stop_All();
            vibration_stop();
            DVDCancelAll();
            Se_Off_Grp(-1);
            while (static_cast<s16>(Serch_PushARAM()) != 1) Se_Pop();
            movie_stop();
            movie_close();
            t->mode = 0;
        }
        break;
    default: break;
    }
}

void make_game(task_st* parent) {
    task_st* t = make_task(game_task, parent, 0x20000000u);
    t->mode = 0;
}
