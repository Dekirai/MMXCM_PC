// system.o: the root task. Boot sequence (language, memory card check,
// EuRGB60 prompt, start logos) and dispatch to the game.
#include "game/game.h"
#include "platform/host.h"

#include "game/mdlware.h"
#include "game/menu/menu.h"
#include "game/sound.h"
#include "game/subsystems.h"

void make_demomenu(task_st* t);  // demo.cpp

namespace {
MMX_BSS(s32, g_zHeldAtBoot, 0x805ABCC8);   // Z held when the system starts
MMX_BSS(s32, g_rgb60Asked, 0x805ABCCC);

// Common task fields used by the boot tasks.
inline s32& child_done(task_st* t) { return t->child_done; }
inline s32& timer(task_st* t) { return t->ref<s32>(32); }

void lang_check(task_st* t);
void eurgb60_check(task_st* t);
void startlogo(task_st* t);

void load_lang_arc(s32 english, s32 french, s32 german) {
    if (g_language == 0)
        load_arc(static_cast<s16>(english));
    else if (g_language == 1)
        load_arc(static_cast<s16>(french));
    else
        load_arc(static_cast<s16>(german));
}
}  // namespace

void system_task(task_st* t) {
    if ((t->mode & 0x80) && (g_word390C = 0, g_resetRequest)) {
        set_fade_out_fast();
        t->mode = 10;
        return;
    }
    switch (t->mode) {
    case -10: {
        g_zHeldAtBoot = (g_pad[0].held & BTN_B) != 0;
        battle_status_init();
        u32 lang = OSGetLanguage();
        if (lang == 1) {
            g_language = 2;
            load_arc(3);
        } else if (lang) {
            if (lang >= 3) {
                load_arc(1);
            } else {
                g_language = 1;
                load_arc(2);
            }
        } else {
            g_language = 0;
            load_arc(1);
        }
        ++t->mode;
        break;
    }
    case -9:
        if (!arc_sync(0)) ++t->mode;
        break;
    case -8:
        child_done(t) = 0;
        make_memcard(3, t);
        ++t->mode;
        break;
    case -7:
        if (child_done(t)) {
            child_done(t) = 0;
            if (g_language < 0) {
                task_st* c = make_task(lang_check, t, 0x10000000u);
                c->at<s16>(42) = 255;
                c->at<s16>(40) = 0;
                c->at<s32>(32) = 0;
                c->mode = 0;
                set_fade_in();
            } else {
                child_done(t) = 1;
            }
            ++t->mode;
        }
        break;
    case -6:
        if (child_done(t)) {
            child_done(t) = 0;
            if (!g_rgb60Asked && (g_zHeldAtBoot || OSGetEuRgb60Mode())) {
                task_st* c = make_task(eurgb60_check, t, 0x10000000u);
                c->at<s16>(42) = 255;
                c->at<s16>(40) = 0;
                c->at<s32>(32) = 0;
                load_lang_arc(1, 2, 3);
                c->mode = -1;
            } else {
                child_done(t) = 1;
            }
            ++t->mode;
        }
        break;
    case -5:
        if (child_done(t)) {
            child_done(t) = 0;
            task_st* c = make_task(startlogo, t, 0x10000000u);
            c->at<s32>(40) = 0;
            load_lang_arc(4, 5, 6);
            c->at<s32>(32) = 0;
            set_fade_in();
            c->mode = 0;
            ++t->mode;
        }
        break;
    case -4:
        if (child_done(t)) {
            child_done(t) = 0;
            make_memcard(0, t);
            ++t->mode;
        }
        break;
    case -3:
        if (child_done(t)) {
            G<s32>(0x805AC4E8) = 1;
            t->at<s8>(27) = 0;
            ++t->mode;
        }
        break;
    case -2:
        load_gba_image(reinterpret_cast<char*>(&t->at<s8>(27)));
        if (t->at<s8>(27) == 2) {
            t->at<s8>(27) = 0;
            ++t->mode;
        }
        break;
    case -1:
        load_serial(&t->at<s8>(27));
        if (t->at<s8>(27) == 2) t->mode = 3;
        break;
    case 3:
        g_bootTarget = host_config().bootTarget;  // port: --boot selects the debug menus
        t->mode = 5;
        break;
    case 4:
        if (child_done(t)) t->mode = static_cast<s8>(t->mode + 1);
        break;
    case 5:
        child_done(t) = 0;
        switch (g_bootTarget) {
        case 0: make_game(t); break;
        case 1: make_play(t); break;
        case 4:
            g_gameMode = 8;
            g_gameMode2 = -1;
            make_battle(t);
            break;
        // the other debug menus (2 and 9, the test task, are empty or not
        // in the port)
        case 5: make_sound_test(t); break;
        case 6: make_demomenu(t); break;
        case 7: make_face_viewer(t); break;
        case 8: make_kaiwatest(t); break;
        default: break;
        }
        ++t->mode;
        break;
    case 6:
        if (child_done(t)) {
            timer(t) = 0;
            ++t->mode;
        }
        break;
    case 7:
        if (g_bootTarget < 0 || timer(t)++ == 59) t->mode = 3;
        break;
    case 10:
        ex_kill_task(0x10000000u, 0x10000000u);
        ex_kill_task(t->prio + 1, t->prio + 1);
        ex_kill_task(0x21000000u, 0x2F000000u);
        DVDCancelAll();
        if (Serch_PushARAM()) Se_Pop();
        g_language = -1;
        G<s32>(0x805AC4E8) = 0;
        timer(t) = 0;
        ++t->mode;
        break;
    case 11:
        if (timer(t)++ == 119) t->mode = -10;
        break;
    default: break;
    }
}

void make_system() {
    task_st* t = make_task(system_task, nullptr, 0);
    g_rgb60Asked = 0;
    t->mode = -10;
}

namespace {
void eurgb60_check(task_st* t) {
    u8 mode = static_cast<u8>(t->mode);
    s16& sel = t->ref<s16>(40);
    switch (mode) {
    case 0xFF:
        if (!arc_sync(0)) {
            set_fade_in();
            ++t->mode;
        }
        break;
    case 0:
        if (g_pad[0].trig & BTN_UP) {
            if (--sel < 0)
                sel = 0;
            else
                Se_On(0, 0, nullptr);
        } else if (g_pad[0].trig & BTN_DOWN) {
            if (++sel <= 1)
                Se_On(0, 0, nullptr);
            else
                sel = 1;
        } else if (timer(t)++ == 599 || (g_pad[0].trig & BTN_A)) {
            Se_On(0, 1, nullptr);
            set_fade_out();
            ++t->mode;
        }
        break;
    case 1:
        if (!check_fade()) ++t->mode;
        break;
    case 2:
        if (sel) {
            OSSetEuRgb60Mode(0);
        } else {
            set_eurgb60();
            g_mode60Hz = 1;
            OSSetEuRgb60Mode(1);
        }
        g_rgb60Asked = 1;
        timer(t) = 0;
        ++t->mode;
        break;
    case 3:
        if (timer(t)++ == 99) {
            timer(t) = 0;
            set_fade_in();
            ++t->mode;
        }
        break;
    case 4:
        if (timer(t)++ == 299 || (!check_fade() && (g_pad[0].trig & BTN_A))) {
            set_fade_out();
            ++t->mode;
        }
        break;
    case 5:
        if (!check_fade()) {
            t->parent->child_done = 1;
            kill_task(t);
            return;
        }
        break;
    default: break;
    }
    s8 m = t->mode;
    if (m == 0 || m == 1) {
        u64 common = name2id("common");
        print_mes2(g_language <= 0 ? 184 : 104, 180, 32, 320, -1, common, 10, 2);
        print_mes2(288, 244, 32, -1, -1, common, 11, 2);
        t->at<s16>(42) = static_cast<s16>(t->at<s16>(42) + 5);
        if (t->at<s16>(42) > 155) t->at<s16>(42) = -155;
        s32 a = t->at<s16>(42);
        if (a < 0) a = -a;
        disp_sprite(236, static_cast<s16>(32 * sel + 242), 475, static_cast<u32>(a + 100) | 0xFF000000u, 18, 2,
                    nullptr);
    } else if (m >= 4) {
        print_mes2(140, 180, 32, 320, 224, name2id("common"), static_cast<s16>(sel + 12), 2);
    }
}

void startlogo(task_st* t) {
    if (!t->at<s32>(40) && !arc_sync(0)) t->at<s32>(40) = 1;
    s8 m = t->mode;
    if (m == 2) {
        if (++timer(t) >= 200 && t->at<s32>(40)) {
            set_fade_out();
            ++t->mode;
        }
    } else if (m >= 2) {
        if (m < 4 && !check_fade()) {
            t->parent->child_done = 1;
            kill_task(t);
            return;
        }
    } else if (m) {
        if (m >= 0 && !check_fade()) {
            set_fade_in();
            ++t->mode;
        }
    } else if (timer(t)++ == 99) {
        set_fade_out();
        ++t->mode;
    }
    auto* v = static_cast<POLY_DIRECT*>(alloc_coord_buf(96));
    v[0] = {0.0f, 0.0f, 0.0f, 0xFFFFFFFFu, 0.0f, 0.0f};
    v[1] = {640.0f, 0.0f, 0.0f, 0xFFFFFFFFu, 1.0f, 0.0f};
    v[2] = {0.0f, 448.0f, 0.0f, 0xFFFFFFFFu, 0.0f, 1.0f};
    v[3] = {640.0f, 448.0f, 0.0f, 0xFFFFFFFFu, 1.0f, 1.0f};
    disp_free_sprite(v, 1, name2id(t->mode >= 2 ? "gc_dlb" : "gc_usa"), 17, -1);
}

void lang_check(task_st* t) {
    s16& sel = t->ref<s16>(40);
    if (t->mode == 1) {
        if (!check_fade()) {
            g_language = sel;
            t->parent->child_done = 1;
            kill_task(t);
            return;
        }
    } else if (!t->mode) {
        if (g_pad[0].repeat & BTN_UP) {
            if (--sel < 0) sel = 0;
        } else if (g_pad[0].repeat & BTN_DOWN) {
            if (++sel > 2) sel = 2;
        } else if (g_pad[0].trig & BTN_A) {
            set_fade_out();
            ++t->mode;
        }
    }
    disp_sprite(192, 149, 76, sel == 0 ? 0xFFFFFFFFu : 0x404040FFu, 17, 2, nullptr);
    disp_sprite(192, 238, 77, sel == 1 ? 0xFFFFFFFFu : 0x404040FFu, 17, 2, nullptr);
    disp_sprite(192, 327, 78, sel == 2 ? 0xFFFFFFFFu : 0x404040FFu, 17, 2, nullptr);
    disp_sprite(0, 0, 75, 0xFFFFFFFFu, 17, 3, nullptr);
}
}  // namespace
