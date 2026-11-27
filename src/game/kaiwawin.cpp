// kaiwawin.o / framewin.o: message windows (dialogue, yes/no and list
// selections) and their animated frame.
#include "game/game.h"
#include "game/mdlware.h"
#include "game/sound.h"
#include "game/subsystems.h"

namespace {
MMX_BSS(s16, g_kaiwaChoice, 0x805ABD18);  // last selected answer

// ---------------------------------------------------------------- frame
// +32 step counter, +40 LINE* (+112), +44 rect (+240: x0, y0, x1, y1),
// +48 center, +60 height, +64 width, +68/+76 height from/to, +72/+80
// width from/to, +84 line color, +88 corner color, +92 fade, +96 fade
// speed, +100 state, +102 prio, +106 style, +108 u8* shared state
// (0 opening, 1 open, 2 close request, 3 closed).
struct FrameWin {
    static f32* rect(task_st* t) { return &t->at<f32>(240); }
};

// Float math below as the original's single-precision instructions
// (fwin00_move*), so no compiler-dependent intermediates.
void frame_resize(task_st* t) {
    f32 k = ppc_fmuls(static_cast<f32>(t->at<s32>(32)), 0.25f);
    f32 h = ppc_fmuls(ppc_fadds(t->at<f32>(68), ppc_fmuls(ppc_fsubs(t->at<f32>(76), t->at<f32>(68)), k)), 0.5f);
    f32 w = ppc_fmuls(ppc_fadds(t->at<f32>(72), ppc_fmuls(ppc_fsubs(t->at<f32>(80), t->at<f32>(72)), k)), 0.5f);
    f32* r = FrameWin::rect(t);
    f32 cx = t->at<f32>(48), cy = t->at<f32>(52);
    r[0] = ppc_fsubs(cx, w);
    r[1] = ppc_fsubs(cy, h);
    r[2] = ppc_fadds(cx, w);
    r[3] = ppc_fadds(cy, h);
}

void set_line_box_xy(LINE* lines, const f32* r, f32 dx, f32 dy) {
    f32* v = reinterpret_cast<f32*>(lines);
    f32 x0 = ppc_fsubs(r[0], dx), y0 = ppc_fsubs(r[1], dy), x1 = ppc_fadds(r[2], dx), y1 = ppc_fadds(r[3], dy);
    const f32 pts[8][2] = {{x0, y0}, {x1, y0}, {x1, y0}, {x1, y1}, {x1, y1}, {x0, y1}, {x0, y1}, {x0, y0}};
    for (s32 i = 0; i < 8; ++i) {
        v[4 * i] = pts[i][0];
        v[4 * i + 1] = pts[i][1];
        v[4 * i + 2] = 0.0f;
    }
}

void frame_line_color(task_st* t, f32 percent) {
    u32 c = t->at<u32>(84);
    auto ch = [&](s32 shift) {
        const f32 v = ppc_fdivs(ppc_fmuls(static_cast<f32>((c >> shift) & 0xFF), percent), 100.0f);
        return static_cast<u32>(static_cast<s32>(v)) & 0xFF;
    };
    u32 col = ch(0) | (ch(8) << 8) | (ch(24) << 24) | (ch(16) << 16);
    u32* v = reinterpret_cast<u32*>(t->ref<LINE*>(40));
    for (s32 i = 0; i < 8; ++i) v[4 * i + 3] = col;
}

void frame_fade(task_st* t) {
    f32& fade = t->ref<f32>(92);
    frame_line_color(t, ppc_fsubs(100.0f, fade));
    u32 g = static_cast<u32>(static_cast<s32>(ppc_fdivs(ppc_fmuls(255.0f, ppc_fsubs(100.0f, fade)), 100.0f))) & 0xFF;
    t->at<u32>(88) = g | (g << 8) | (g << 24) | (g << 16);
    fade = ppc_fadds(fade, t->at<f32>(96));
    if (fade > 100.0f) fade = 100.0f;
}

void frame_draw(task_st* t, s32 blend) {
    const f32* r = FrameWin::rect(t);
    s16 prio = t->at<s16>(102);
    u32 c = t->at<u32>(88);
    disp_sprite(static_cast<s16>(r[0]), static_cast<s16>(r[1]), 471, c, blend, prio, nullptr);
    disp_sprite(static_cast<s16>(ppc_fsubs(r[2], 48.0f)), static_cast<s16>(r[1]), 473, c, blend, prio, nullptr);
    disp_sprite(static_cast<s16>(ppc_fsubs(r[2], 48.0f)), static_cast<s16>(ppc_fsubs(r[3], 20.0f)), 474, c, blend, prio,
                nullptr);
    disp_sprite(static_cast<s16>(r[0]), static_cast<s16>(ppc_fsubs(r[3], 20.0f)), 472, c, blend, prio, nullptr);
    disp_free_line(t->at<LINE*>(40), 4, 4, blend, prio);
}

void framewin(task_st* t) {
    s16& state = t->ref<s16>(100);
    s32& n = t->ref<s32>(32);
    u8& shared = *t->at<u8*>(108);
    switch (state) {
    case 0:  // init
        if (!shared) {
            Se_On(0, 507, nullptr);
            t->at<LINE*>(40) = &t->at<LINE>(112);
            t->at<u32>(84) = 0x50D250FFu;
            t->at<u32>(88) = 0xFFFFFFFFu;
            t->at<f32>(80) = t->at<f32>(64);
            n = 0;
            ++state;
        }
        break;
    case 1:  // widen
        frame_resize(t);
        set_line_box_xy(t->at<LINE*>(40), FrameWin::rect(t), -6.0f, -8.0f);
        frame_line_color(t, 100.0f);
        if (n == 4) {
            t->at<f32>(72) = t->at<f32>(80);
            t->at<f32>(76) = t->at<f32>(60);
            n = 0;
            ++state;
        } else {
            ++n;
        }
        frame_draw(t, 17);
        break;
    case 2:  // open vertically
        frame_resize(t);
        set_line_box_xy(t->at<LINE*>(40), FrameWin::rect(t), -6.0f, -8.0f);
        frame_line_color(t, 100.0f);
        t->at<u32>(84) = (static_cast<u32>(21 * n + 80) << 8) | (static_cast<u32>(15 * n + 80) << 24) |
                         (static_cast<u32>(-3 * n + 210) << 16) | 0xFF;
        if (n == 4) {
            t->at<f32>(68) = t->at<f32>(76);
            shared = 1;
            ++state;
        } else {
            ++n;
        }
        frame_draw(t, 17);
        break;
    case 3:  // open, wait for the close request
        if (shared == 2) {
            n = 0;
            t->at<s32>(36) = 0;
            t->at<f32>(80) = 96.0f;
            t->at<f32>(92) = 0.0f;
            t->at<f32>(96) = 11.111111f;
            ++state;
        }
        t->at<f32>(92) = ppc_fadds(t->at<f32>(92), t->at<f32>(96));
        if (t->at<f32>(92) > 100.0f) t->at<f32>(92) = 100.0f;
        frame_draw(t, 18);
        break;
    case 4:  // narrow
        frame_resize(t);
        set_line_box_xy(t->at<LINE*>(40), FrameWin::rect(t), -6.0f, -8.0f);
        frame_fade(t);
        if (n == 4) {
            t->at<f32>(72) = t->at<f32>(80);
            t->at<f32>(76) = 40.0f;
            n = 0;
            ++state;
        } else {
            ++n;
        }
        frame_draw(t, 18);
        break;
    case 5:  // close vertically
        frame_resize(t);
        set_line_box_xy(t->at<LINE*>(40), FrameWin::rect(t), -6.0f, -8.0f);
        frame_fade(t);
        if (n == 4) {
            t->at<f32>(68) = t->at<f32>(76);
            n = 0;
            ++state;
        } else {
            ++n;
        }
        frame_draw(t, 18);
        break;
    case 6:
        set_line_box_xy(t->at<LINE*>(40), FrameWin::rect(t), -6.0f, -8.0f);
        frame_fade(t);
        ++state;
        frame_draw(t, 18);
        break;
    case 7:
        shared = 3;
        kill_task(t);
        break;
    default: break;
    }
}

// ---------------------------------------------------------------- window
// Task work (t+24 = KAIWAWIN_WORK): +28 window type, +29 variant,
// +32 timer, +40 message id, +48 message index, +52 message info (BE:
// +4 kind, +6 style, +8 position, +10 answers, +12 flags, +16 results),
// +56 PRINT_INFO, +80 window x/y/w/h, +88 margin, +90 shine, +94 cursor,
// +96 last answer, +98 cursor pos, +102 arrow pos, +106 prio, +108 blink,
// +110 frame state.
struct Kaiwa {
    task_st* t;
    u8& type() { return t->ref<u8>(28); }
    s8 variant() { return t->at<s8>(29); }
    u64 id() { return t->at<u64>(40); }
    s16 index() { return t->at<s16>(48); }
    const u8* info() { return ptr<u8>(t->at<u32>(52)); }
    PRINT_INFO& print() { return t->at<PRINT_INFO>(56); }
    s16& winX() { return t->ref<s16>(80); }
    s16& winY() { return t->ref<s16>(82); }
    s16& winW() { return t->ref<s16>(84); }
    s16& winH() { return t->ref<s16>(86); }
    s16& margin() { return t->ref<s16>(88); }
    s16& shine() { return t->ref<s16>(90); }
    s16& cursor() { return t->ref<s16>(94); }
    s16& last() { return t->ref<s16>(96); }
    s16 prio() { return t->at<s16>(106); }
    u8& frame() { return t->ref<u8>(110); }
};

void message_panel(Kaiwa& k) {
    u8 type = k.type();
    k.shine() = static_cast<s16>(k.shine() + 4);
    if (type == 0 ? k.shine() >= k.winW() - k.margin() + 10 : (type == 1 && k.shine() >= k.winW() - k.margin() + 40))
        k.shine() = -8;
    s16 prio = static_cast<s16>(k.prio() + 1);
    if (type == 0)
        disp_sprite2(k.winX(), k.winY(), gc<SPPAT2_TBL>(0x802C3C08), 0xFFFFFFFFu, 18, prio);
    else if (type == 1)
        disp_sprite2(k.winX(), k.winY(), gc<SPPAT2_TBL>(0x802C3C20), 0xFFFFFFFFu, 18, prio);
    if (type > 1) return;
    s16 x0 = static_cast<s16>(k.winX() - k.margin());
    disp_panel2(x0, k.winY(), static_cast<s16>(x0 + 48), static_cast<s16>(k.winY() + k.winH()), k.shine(), 0, 300.0f, 20,
                0x80000000u, name2id("white"), 0.0f, 1.0f, prio);
    disp_panel2(x0, k.winY(), static_cast<s16>(k.winX() + k.winW() + k.margin()), static_cast<s16>(k.winY() + k.winH()), 0, 0,
                200.0f, 21, 0xFFFFFFFFu, name2id("new4"), 0.0f, 1.0f, type == 0 ? prio : 5);
}

// 80054F5C minibig_select_winpanel__FP13KAIWAWIN_WORK: the choice window (types 4/5 small, 8/9 big)
void select_panel(Kaiwa& k) {
    u8 type = k.type();
    k.shine() = static_cast<s16>(k.shine() + 4);
    if (type == 4 || type == 5) {
        if (k.shine() >= k.winW() - k.margin() + 40) k.shine() = -4;
    } else if (type == 8 || type == 9) {
        if (k.shine() >= k.winW() - k.margin() + 25) k.shine() = -4;
    }
    s16 prio = static_cast<s16>(k.prio() + 1);
    if (type == 4 || type == 5)
        disp_sprite2(k.winX(), k.winY(), gc<SPPAT2_TBL>(0x802C3BF8), 0xFFFFFFFFu, 18, prio);
    else if (type == 8 || type == 9)
        disp_sprite2(k.winX(), k.winY(), gc<SPPAT2_TBL>(rd32(gc<u8>(0x8024E050) + 4 * k.variant())), 0xFFFFFFFFu, 18, prio);
    if (type != 6 && type != 7) {
        s16 x0 = static_cast<s16>(k.winX() - k.margin());
        disp_panel2(x0, k.winY(), static_cast<s16>(x0 + 48), static_cast<s16>(k.winY() + k.winH()), k.shine(), 0, 300.0f,
                    20, 0x80000000u, name2id("white"), 0.0f, 1.0f, prio);
    }
    if (type == 4 || type == 5) {
        disp_panel2(static_cast<s16>(k.winX() - k.margin()), k.winY(),
                    static_cast<s16>(k.winX() + k.winW() + k.margin()), static_cast<s16>(k.winY() + k.winH()), 0, 0, 200.0f,
                    21, 0xFFFFFFFFu, name2id("new2"), 0.0f, 1.0f, prio);
    } else if (type == 8 || type == 9) {
        s32 rows = k.variant() + 2;
        s16 top = 0, bottom = 0;
        for (s32 i = 1; i < rows + 1; ++i) {
            bottom = static_cast<s16>(bottom + ((i == 1 || i == rows) ? 46 : 32));
            disp_panel2(static_cast<s16>(k.winX() - k.margin() - 2), static_cast<s16>(k.winY() + top),
                        static_cast<s16>(k.winX() + k.winW() + k.margin() - 2), static_cast<s16>(k.winY() + bottom), 0,
                        0, 200.0f, 21, 0xFFFFFFFFu, name2id("new3"), ppc_fdivs(static_cast<f32>(top), 212.0f),
                        ppc_fdivs(static_cast<f32>(bottom), 212.0f), prio);
            top = bottom;
        }
    }
}

void select_cursor(Kaiwa& k) {
    s16& blink = k.t->ref<s16>(108);
    blink = static_cast<s16>(blink + 5);
    if (blink > 155) blink = -155;
    s32 b = blink < 0 ? -blink : blink;
    u8 type = k.type();
    s16 x = k.t->at<s16>(98), y = static_cast<s16>(k.t->at<s16>(100) + 32 * k.cursor());
    u32 color = static_cast<u32>(b + 100) | 0xFF000000u;
    if (type == 4 || type == 5)
        disp_sprite(x, y, 475, color, 18, k.prio(), nullptr);
    else if (type == 8 || type == 9)
        disp_sprite(x, y, 476, color, 18, k.prio(), nullptr);
    PRINT_INFO& p = k.print();
    print_mes2(p.x, p.y, p.lineStep, p.centerX, p.centerY, k.id(), k.index(), k.prio());
    select_panel(k);
}

void kaiwawin(task_st* t) {
    Kaiwa k{t};
    if (g_dispMode != 3) g_dispMode = 0;
    u8& sub = t->ref<u8>(25);
    const u8* info = k.info();
    switch (t->mode) {
    case 0:
        if (sub == 0) {
            k.frame() = 0;
            s16 fprio = static_cast<s16>(k.prio() + 1);
            u32 tprio = t->prio + 1;
            switch (k.type()) {
            case 0: make_framewin(0, k.winX(), k.winY(), 472, 114, &k.frame(), fprio, tprio, t); break;
            case 1: make_framewin(0, k.winX(), k.winY(), 576, 114, &k.frame(), fprio, tprio, t); break;
            case 4:
            case 5: make_framewin(0, k.winX(), k.winY(), 184, 82, &k.frame(), fprio, tprio, t); break;
            case 8:
            case 9:
                make_framewin(0, k.winX(), k.winY(), 328, static_cast<s16>(32 * k.variant() + 92), &k.frame(), fprio,
                              tprio, t);
                break;
            default: k.frame() = 1; break;
            }
            ++sub;
        } else if (sub == 1 && k.frame() == 1) {
            ++sub;
            if (rds16(info + 4) >= 3) {
                t->mode = 2;
                sub = 0;
                s16 answers = rds16(info + 10);
                k.last() = answers >= 2 ? static_cast<s16>(answers - 1) : 1;
                k.cursor() = rds16(info + 12) >= 2 ? k.last() : 0;
                select_panel(k);
            } else {
                t->mode = 1;
                sub = 0;
                k.print().shown = 0;
                message_panel(k);
            }
        }
        break;
    case 1:
        if (sub == 1) {
            print_mes(&k.print(), k.id(), k.index(), k.prio());
            message_panel(k);
            if (t->parent->child_done || rds16(info + 16) != g_kaiwaChoice) {
                t->mode = 3;
                sub = 0;
            }
        } else if (sub == 0) {
            if (print_mes(&k.print(), k.id(), k.index(), k.prio())) {
                switch (rds16(info + 4)) {
                case 0:
                    t->parent->child_done = 1;
                    t->mode = 3;
                    sub = 0;
                    break;
                case 1:
                    g_kaiwaChoice = rds16(info + 16);
                    t->parent->child_done = rds16(info + 16) + 100;
                    sub = 1;
                    break;
                default:
                    t->parent->child_done = rds16(info + 16) + 100;
                    t->mode = 3;
                    sub = 0;
                    break;
                }
            }
            if (k.print().shown == -2) {
                u32 fade = 255u - 5u * gc<u8>(0x802C3D10)[g_frameCount & 0x3F];
                disp_sprite(t->at<s16>(102), t->at<s16>(104), 65, (fade & 0xFF) | 0xFFFFFF00u, 18, 3, nullptr);
            }
            message_panel(k);
        } else {
            return;
        }
        print_dfont(32, 80, id2name(k.id()), 0xFFFFFFFFu, 17, 0);
        print_dfont(32, 96, make_str("TAG_ID = %d", k.index()), 0xFFFFFFFFu, 17, 0);
        break;
    case 2:
        if (sub == 1) {
            s16 r = rds16(info + 2 * k.cursor() + 16);
            if (r < 0) {
                t->parent->child_done = k.cursor() + 2;
            } else {
                g_kaiwaChoice = r;
                t->parent->child_done = r + 100;
            }
            t->mode = 3;
            sub = 0;
            select_cursor(k);
            return;
        }
        if (sub) return;
        if (g_pad[0].repeat & BTN_UP) {
            if (--k.cursor() < 0)
                k.cursor() = 0;
            else
                Se_On(0, 0, nullptr);
        } else if (g_pad[0].repeat & BTN_DOWN) {
            if (++k.cursor() <= k.last())
                Se_On(0, 0, nullptr);
            else
                k.cursor() = k.last();
        } else if (g_pad[0].trig & BTN_A) {
            Se_On(0, 1, nullptr);
            t->at<s32>(32) = 0;
            ++sub;
        } else if ((g_pad[0].trig & BTN_B) && !(rd16(info + 12) & 1)) {
            Se_On(0, 2, nullptr);
            t->at<s32>(32) = 0;
            k.cursor() = k.last();
            ++sub;
        }
        select_cursor(k);
        break;
    case 3:
        if (sub == 0) {
            u8 type = k.type();
            k.frame() = (type == 2 || type == 3 || type == 6 || type == 7) ? 3 : 2;
            ++sub;
        } else if (sub == 1) {
            if (k.frame() == 3) ++sub;
        } else if (sub == 2) {
            kill_task(t);
        }
        break;
    default: break;
    }
}
}  // namespace

// Port: the quick save waits until no message window is open.
bool is_message_task(const task_st* t) { return t->func == kaiwawin || t->func == framewin; }

void make_framewin(u8 style, s16 x, s16 y, s16 w, s16 h, u8* state, s16 prio, u32 taskPrio, task_st* parent) {
    task_st* t = make_task(framewin, parent, taskPrio);
    t->at<u8>(106) = style;
    t->at<f32>(64) = static_cast<f32>(w);
    t->at<f32>(60) = static_cast<f32>(h);
    t->at<f32>(48) = ppc_fmadds(t->at<f32>(64), 0.5f, static_cast<f32>(x));
    t->at<f32>(52) = ppc_fmadds(t->at<f32>(60), 0.5f, static_cast<f32>(y));
    t->at<f32>(72) = 96.0f;
    t->at<f32>(68) = 40.0f;
    t->at<f32>(80) = 96.0f;
    t->at<f32>(76) = 40.0f;
    t->at<u8*>(108) = state;
    t->at<s16>(102) = prio;
    t->mode = 0;
    t->at<u8>(25) = 0;
    t->at<s16>(100) = 0;
}

void disp_mask() {
    disp_panel(0, 0, 640, 34, 0xFFu, 17, 5);
    disp_panel(0, 406, 640, 448, 0xFFu, 17, 5);
}

void disp_caption(u64 id, s16 index) {
    if (index < 0) return;
    s16 lines, a, b;
    char* name;
    get_kaiwa_info(id, index, &lines, &a, &b, &name);
    PRINT_INFO p{};
    p.x = -1;
    p.y = 380;
    p.lineStep = 32;
    print_kaiwa_line(&p, id, index, 0, 0, 4);
    if (lines == 2) print_kaiwa_line(&p, id, index, 1, 0, 4);
}

void make_kaiwawin2(u64 id, s16 index, task_st* parent, s16 prio) {
    task_st* t = make_task(kaiwawin, parent, 0x242B0000u);
    if (id == name2id("kaiwa11") && index >= 700) id = name2id("kaiwa02");
    Kaiwa k{t};
    t->at<u64>(40) = id;
    t->at<s16>(48) = index;
    t->at<s16>(106) = prio;
    const u8* info = get_mes_info(id, index);
    t->at<u32>(52) = addr(info);
    PRINT_INFO& p = k.print();
    p.lineStep = 32;
    k.type() = 0;
    t->at<u8>(29) = 0;
    t->at<s16>(108) = 255;
    t->at<s16>(92) = 0;
    k.shine() = 0;
    bool subgamen = id == name2id("subgamen") && index >= 200 && index <= 320 && g_language;
    s16 style = rds16(info + 6), pos = rds16(info + 8), answers = rds16(info + 10);
    if (rds16(info + 4) < 3) {
        p.centerX = 320;
        k.winH() = 117;
        if (style == 0 || style == 2) {
            p.x = 140;
            k.winX() = 84;
            k.winW() = 472;
            k.margin() = 20;
            k.type() = static_cast<u8>(style);
            t->at<s16>(102) = 524;
        } else if (style == 1 || style == 3) {
            p.x = 104;
            k.winX() = 32;
            k.winW() = 576;
            k.margin() = 32;
            k.type() = static_cast<u8>(style);
            t->at<s16>(102) = 576;
        }
        if (subgamen) p.x = static_cast<s16>(p.x - 48);
        if (pos == 0) {
            p.y = 320;
            p.centerY = 364;
            k.winY() = 307;
            t->at<u8>(29) = 0;
            t->at<s16>(104) = 394;
        } else if (pos == 1) {
            p.y = 180;
            k.winY() = 167;
            p.centerY = 224;
            t->at<u8>(29) = 1;
            t->at<s16>(104) = 254;
        } else if (pos == 2) {
            p.y = 40;
            k.winY() = 27;
            p.centerY = 84;
            t->at<u8>(29) = 2;
            t->at<s16>(104) = 114;
        }
    } else if (answers < 2) {  // small yes/no box
        p.centerY = -1;
        p.centerX = -1;
        k.margin() = 30;
        k.winW() = 184;
        k.winH() = 82;
        if (style == 0 || style == 2) {
            p.x = 436;
            t->at<s16>(98) = 392;
            k.winX() = 372;
            k.type() = k.type() ? 4 : 6;
        } else if (style == 1 || style == 3) {
            p.x = 488;
            t->at<s16>(98) = 444;
            k.winX() = 428;
            k.type() = k.type() == 1 ? 7 : 5;
        }
        if (subgamen) p.x = static_cast<s16>(p.x - 16);
        if (pos == 0) {
            p.y = 232;
            t->at<s16>(100) = 232;
            k.winY() = 219;
            t->at<u8>(29) = 0;
        } else if (pos == 1) {
            p.y = 300;
            t->at<s16>(100) = 300;
            k.winY() = 287;
            t->at<u8>(29) = 1;
        } else if (pos == 2) {
            p.y = 160;
            t->at<s16>(100) = 160;
            k.winY() = 147;
            t->at<u8>(29) = 2;
        }
    } else {  // list of answers
        p.centerY = -1;
        p.centerX = -1;
        k.margin() = 24;
        k.winW() = 330;
        p.x = 186;
        t->at<s16>(98) = 169;
        k.winX() = 156;
        if (subgamen) p.x = static_cast<s16>(p.x - 16);
        if (pos == 0) {
            k.type() = 8;
            t->at<s8>(29) = static_cast<s8>(answers - 2);
            p.y = static_cast<s16>(264 - (answers - 1) * p.lineStep);
            t->at<s16>(100) = static_cast<s16>(261 - (answers - 1) * p.lineStep);
            k.winY() = static_cast<s16>(214 - 32 * k.variant());
        } else if (pos == 2) {
            k.type() = 9;
            t->at<s8>(29) = static_cast<s8>(answers - 2);
            p.y = 160;
            t->at<s16>(100) = 157;
            k.winY() = 147;
        }
        k.winH() = static_cast<s16>(32 * k.variant() + 82);
    }
    p.timer = 0;
    p.wait = 4;
    p.page = 0;
    t->mode = 0;
    t->at<u8>(25) = 0;
}

void make_kaiwawin(u64 id, s16 index, task_st* parent) { make_kaiwawin2(id, index, parent, 4); }
