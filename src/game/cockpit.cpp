// cockpit.o: field overlays: the area name banner shown when a stage starts
// and the lock-on marker over objects the player can act on (wall triggers,
// item boxes, recovery stations ...).
#include "game/battle/battle.h"  // get2d_adr
#include "game/field.h"
#include "game/game.h"
#include "game/mdlware.h"
#include "game/sound.h"
#include "game/subsystems.h"

namespace {
// A lock-on candidate registered this frame by entry_lockon.
struct LockonEntry {
    s16* id;
    f32* x;
    f32* y;
    f32* z;
    s32* state;  // -1 while locked on, 1 when A was pressed, 0 otherwise
    f32 dist;    // from a point 800 units behind the player
    s16 angle;   // degrees from the player's facing (0..359)
    s16 pad;
};
static_assert(sizeof(LockonEntry) == 28);

MMX_BSS(LockonEntry[32], g_lockonEntry, 0x8051DCC0);
MMX_BSS(LockonEntry* [32], g_lockonCand, 0x8051E040);
MMX_BSS(POLY_DIRECT[4], g_stageNameBand, 0x8051E0C0);
MMX_BSS(s16, g_lockonCount, 0x805ABCD8);

// Float math in this file as the original's single-precision instructions
// (fsubs/fmadds/...), so no compiler-dependent intermediates.
f32 dist3(f32 dx, f32 dy, f32 dz) { return get_sqrt(ppc_fmadds(dz, dz, ppc_fmadds(dx, dx, ppc_fmuls(dy, dy)))); }

// Angle off the player's facing folded to 0..180 the way the sort compares it.
s16 off_axis(const LockonEntry* e) { return e->angle <= 30 ? e->angle : static_cast<s16>(360 - e->angle); }

void draw_lockon(task_st* t) {
    if (t->mode <= 0) return;
    f32* x = t->at<f32*>(48);
    f32* y = t->at<f32*>(52);
    f32* z = t->at<f32*>(56);
    f32 toTarget = dist3(ppc_fsubs(g_plX, *x), ppc_fsubs(g_plY, *y), ppc_fsubs(g_plZ, *z));
    f32 toCamera = dist3(ppc_fsubs(g_plX, g_camPos.x), ppc_fsubs(g_plY, g_camPos.y), ppc_fsubs(g_plZ, g_camPos.z));
    if (toTarget >= toCamera) return;
    f32 sx, sy;
    get2d_adr(reinterpret_cast<s32>(&sx), reinterpret_cast<s32>(&sy), *x, *y, *z);
    // screen-space quad around the target (kept in the work area)
    f32 size = static_cast<f32>(t->at<s16>(40));
    POLY_DIRECT* q = &t->at<POLY_DIRECT>(160);
    q[0] = {ppc_fsubs(sx, size), ppc_fsubs(sy, size), 0.0f, 0xFFFFFFFFu, 0.0f, 0.0f};
    q[1] = {ppc_fadds(sx, size), ppc_fsubs(sy, size), 0.0f, 0xFFFFFFFFu, 1.0f, 0.0f};
    q[2] = {ppc_fsubs(sx, size), ppc_fadds(sy, size), 0.0f, 0xFFFFFFFFu, 0.0f, 1.0f};
    q[3] = {ppc_fadds(sx, size), ppc_fadds(sy, size), 0.0f, 0xFFFFFFFFu, 1.0f, 1.0f};
    dist3(ppc_fsubs(g_eyeX, *x), ppc_fsubs(g_eyeY, *y), ppc_fsubs(g_eyeZ, *z));
    t->at<u16>(42) += 364;
    MATRIX* m0 = &t->at<MATRIX>(64);
    MATRIX* m1 = &t->at<MATRIX>(112);
    unit_matrix(m0);
    rot_z_matrix(static_cast<s16>(-t->at<u16>(42)), m0);
    trans_matrix(*x, *y, *z, m0);
    unit_matrix(m1);
    rot_z_matrix(static_cast<s16>(t->at<u16>(42)), m1);
    trans_matrix(*x, *y, *z, m1);
    f32 scale = ppc_fmuls(10.0f, size);
    if (g_plBlend <= 100)
        disp_sprite3d(*x, *y, *z, 0, scale, 2, 0x197B30FFu, 20);
    else
        disp_sprite3d(*x, *y, *z, 0, scale, 2, 0x197B31FFu, 21);
    if (t->at<s16>(40) > 42)
        t->at<s32>(32) = 0;
    else
        ++t->at<s32>(32);
}
}  // namespace

// 8004E18C stage_name__FP7task_st
void stage_name(task_st* t) {
    if (g_dispMode != 1) {
        kill_task(t);
        return;
    }
    if (g_pauseCount) return;
    s16& alpha = t->ref<s16>(40);
    s16& height = t->ref<s16>(42);
    s32& counter = t->ref<s32>(32);
    switch (t->mode) {
    case 0:  // short delay
        if (counter++ == 9) ++t->mode;
        break;
    case 1:  // open the band
        height = static_cast<s16>(height + 4);
        if (height >= 52) {
            height = 52;
            ++t->mode;
        }
        break;
    case 2:  // fade the name in
        alpha = static_cast<s16>(alpha + 16);
        if (alpha >= 255) {
            alpha = 255;
            counter = 0;
            ++t->mode;
        }
        break;
    case 3:  // hold
        if (counter++ == 99) ++t->mode;
        break;
    case 4:  // fade the name out
        alpha = static_cast<s16>(alpha - 16);
        if (alpha <= 0) {
            alpha = 0;
            ++t->mode;
        }
        break;
    case 5:  // close the band
        height = static_cast<s16>(height - 4);
        if (height <= 0) {
            height = 0;
            kill_task(t);
            return;
        }
        break;
    default: break;
    }
    // (port, widescreen_hud=edges: the name, right-aligned, with the right screen edge)
    hud_edge(kHudRight);
    disp_stage_name(160.0f, 24.0f, 0.0f, 48.0f, alpha);
    hud_edge(kHudNone);
    // a full-width band behind the name, fading in from the left
    const s32 h = height;
    const f32 top = static_cast<f32>(60 - h), bottom = static_cast<f32>(h + 60);
    const u32 edge = static_cast<u32>(255 * h / 52) | 0xFFFFFF00u;
    g_stageNameBand[0] = {0.0f, top, 0.0f, 0xFFFFFF00u, 0.0f, 0.0f};
    g_stageNameBand[1] = {640.0f, top, 0.0f, edge, 1.0f, 0.0f};
    g_stageNameBand[2] = {0.0f, bottom, 0.0f, 0xFFFFFF00u, 0.0f, 1.0f};
    g_stageNameBand[3] = {640.0f, bottom, 0.0f, edge, 1.0f, 1.0f};
    disp_free_sprite(g_stageNameBand, 1, name2id("fwin_00"), 18, 6);
}

// 8004E454 make_stage_name__FP7task_st
void make_stage_name(task_st* parent) {
    // no banner in these stages
    switch (g_gameMode2) {
    case 66374:
    case 132172:
    case 132430:
    case 132431:
    case 134984:
    case 136018:
    case 135756:
    case 137042: return;
    default: break;
    }
    task_st* t = make_task(stage_name, parent, 0x242C0000u);
    t->at<s16>(40) = 0;
    t->at<s16>(42) = 0;
    t->at<s32>(32) = 0;
    t->mode = 0;
}

// 8004E4EC lockon__FP7task_st
void lockon(task_st* t) {
    if ((g_plMode && g_plMode != 1) || g_pauseCount == 3) {
        g_lockonCount = 0;
        return;
    }
    if (g_pauseCount) {
        g_lockonCount = 0;
        draw_lockon(t);
        return;
    }
    // candidates in front of the player and in range
    s16 n = 0;
    for (LockonEntry*& c : g_lockonCand) c = nullptr;
    if (g_lockonCount) {
        for (s16 i = 0; i < g_lockonCount; ++i) {
            LockonEntry* e = &g_lockonEntry[i];
            if (e->dist <= 3500.0f && (e->angle < 30 || e->angle > 330)) g_lockonCand[n++] = e;
        }
        g_lockonCount = 0;
    } else {
        t->mode = 0;
    }
    if (!n) {
        if (t->mode > 0) {
            *t->at<s32*>(60) = 0;
            t->mode = 0;
        }
        return;
    }
    // one bubble pass: nearer first when either is far, else the one more
    // straight ahead
    for (s16 i = 0; i < n - 1; ++i) {
        LockonEntry* a = g_lockonCand[i];
        LockonEntry* b = g_lockonCand[i + 1];
        bool swap = (a->dist >= 3200.0f || b->dist >= 3200.0f) ? a->dist > b->dist : off_axis(a) >= off_axis(b);
        if (swap) {
            g_lockonCand[i] = b;
            g_lockonCand[i + 1] = a;
        }
    }
    switch (t->mode) {
    case 0: {  // lock on to the best candidate
        const LockonEntry* e = g_lockonCand[0];
        t->at<s16*>(44) = e->id;
        t->at<f32*>(48) = e->x;
        t->at<f32*>(52) = e->y;
        t->at<f32*>(56) = e->z;
        t->at<s32*>(60) = e->state;
        *e->state = -1;
        t->at<s16>(40) = 84;
        Se_On(0, 508, nullptr);
        ++t->mode;
        break;
    }
    case 1:  // locked on: the marker shrinks, A selects
        if (g_pad[0].trig & BTN_A) {
            t->at<s16>(40) = 42;
            *t->at<s32*>(60) = 1;
            t->mode = 2;
        } else {
            t->at<s16>(40) = static_cast<s16>(t->at<s16>(40) - 10);
            if (t->at<s16>(40) <= 42) {
                t->at<s16>(40) = 42;
                // another object became the best candidate: switch to it
                if (*g_lockonCand[0]->state != -1) {
                    *t->at<s32*>(60) = 0;
                    t->mode = 0;
                }
            }
        }
        break;
    case 2:  // selected: wait until the object takes it back
        if (!*t->at<s32*>(60)) {
            t->mode = 1;
            *t->at<s32*>(60) = -1;
            return;
        }
        break;
    default: break;
    }
    draw_lockon(t);
}

// 8004EC80 entry_lockon__FPsPfPfPfPi
void entry_lockon(s16* id, f32* x, f32* y, f32* z, s32* state) {
    if (g_lockonCount >= 32) return;
    LockonEntry* e = &g_lockonEntry[g_lockonCount++];
    e->id = id;
    e->x = x;
    e->y = y;
    e->z = z;
    e->state = state;
    // g_plX - 800 * sin as fnmsubs
    f32 dx = ppc_fsubs(*x, ppc_fnmsubs(800.0f, get_sin(g_plYaw), g_plX));
    f32 dy = ppc_fsubs(ppc_fsubs(*y, g_plY), 1000.0f);
    f32 dz = ppc_fsubs(*z, ppc_fnmsubs(800.0f, get_cos(g_plYaw), g_plZ));
    u16 rel = static_cast<u16>(get_atan2(dx, dz) - g_plYaw);
    e->angle = static_cast<s16>(static_cast<s32>(static_cast<f32>(360.0 * static_cast<f64>(rel) / 65536.0)));
    e->dist = dist3(dx, dy, dz);
}

// 8004EDEC make_lockon__FP7task_st
void make_lockon(task_st* parent) {
    task_st* t = make_task(lockon, parent, 0x242A0000u);
    g_lockonCount = 0;
    t->at<s32>(32) = 0;
    t->mode = 0;
}
