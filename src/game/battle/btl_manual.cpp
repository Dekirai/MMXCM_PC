// Battle functions reconstructed by hand: ones the decompiler did not define
// (small state functions split off by the compiler) and ones whose draft
// translation needed restructuring. work/tools/gen_module.py skips every
// function listed here when it regenerates the battle modules.
#include "game/battle/battle.h"

#include "game/decl_auto.h"
#include "game/game.h"
#include "game/mdlware.h"
#include "game/memory.h"
#include "game/sound.h"
#include "game/subsystems.h"

#include <cstdlib>
#include <cstring>

namespace {
u32 battle_work() { return static_cast<u32>(G<s32>(0x805ABDF8)); }
}  // namespace

// 80113858 b_make_task__FPFP7task_st_vP7task_stUl
// Task with a cleared work area; func may be an original code address
// (taken from game data) or a ported function.
s32 b_make_task(CodeAddr func, task_st* parent, u32 prio) {
    task_st* t = make_task(reinterpret_cast<TaskFunc>(resolve_fn(func.v)), parent, prio);
    if (t) std::memset(&t->at<u8>(24), 0, 488);
    return P(t);
}

// 80110E18 make_battle__FP7task_st
void make_battle(task_st* t) {
    // The battle work lived in archive memory on the GameCube; it holds only
    // run-time (native) data, so the port keeps it in a host buffer.
    static u8* battleWork = static_cast<u8*>(std::calloc(1, 1940992));
    alloc_arc_memory(1, 0);
    std::memset(battleWork, 0, 1940992);
    G<s32>(0x805ABDF8) = P(battleWork);
    b_make_arc_tbl(0, 2, "b_enc");
    b_make_arc_tbl2(1, 3, "b_com");
    b_make_arc_tbl2(2, 4, "b_mes");
    b_make_arc_tbl2(3, 99, nullptr);
    load_arc(0);
    if (g_gameMode2 == -1) {
        mem<u32>(b_make_task(P(b_d_menu_init), t, 0x24200000u) + 40) = 1;
        set_fade_in();
        return;
    }
    s32 task = b_make_task(P(battle_in_init), t, 0x24200000u);
    mem<u32>(task + 40) = 0;
    mem<u32>(task + 56) = P(g_gameMode2);
}

// 800E7EDC battle_appear_300: plays the appearance jingle when the encounter
// has one (battle info +6), otherwise finishes.
void battle_appear_300(task_st* t) {
    u32 info = mem<u32>(battle_work() + 614548);
    if (mem<s16>(info + 6) >= 0) {
        t->func = &battle_appear_310;
        t->at<u32>(32) = 0;
        t->mode = 0;
    } else {
        t->func = &battle_appear_400;
    }
}

// 800E8050 battle_appear_200: warning cut-in (battle info +4) or straight on.
void battle_appear_200(task_st* t) {
    u32 info = mem<u32>(battle_work() + 614548);
    if (mem<s16>(info + 4) != 0) {
        t->mode = 0;
        t->func = &battle_appear_210;
    } else {
        t->func = &battle_appear_300;
    }
}

// 8011C76C nullsub_2
void player_task_idle(task_st*) {}

// 8011CB50 player_task_appear_wait: counts t+32 down, then appears.
void player_task_appear_wait(task_st* t) {
    if (t->at<s32>(32) == 0)
        t->func = &player_task_appear;
    else
        --t->at<s32>(32);
}

// 80109D8C battle_sensei_wait: waits for the child task, then battle_sensei.
void battle_sensei_wait(task_st* t) {
    if (t->child_done) t->func = &battle_sensei;
}

// 8010ACB8 damage_mess_disp__FP7task_st
// Damage numbers: rise with gravity for 30 frames, one sprite per digit.
void damage_mess_disp(task_st* t) {
    u8* w = &t->at<u8>(24);
    f32 x = 0.0f, y = 0.0f;
    s32 onScreen = b_get2d_adr(t->at<f32>(40), t->at<f32>(44), t->at<f32>(48), &x, &y);
    if (!g_pauseCount) {
        at<f32>(w, 36) = ppc_fadds(at<f32>(w, 36), at<f32>(w, 28));
        at<f32>(w, 40) = ppc_fadds(at<f32>(w, 40), at<f32>(w, 32));
        at<f32>(w, 32) = ppc_fadds(at<f32>(w, 32), 0.21818182f);
        if (at<f32>(w, 32) > 0.0f) at<f32>(w, 32) = 0.0f;
        at<s32>(w, 8) = at<s32>(w, 8) + 1;
        if (at<s32>(w, 8) > 30) {
            kill_task(t);
            return;
        }
    }
    x = ppc_fadds(x, at<f32>(w, 36));
    y = ppc_fadds(y, at<f32>(w, 40));
    if (!onScreen) return;
    for (s32 i = 0; i < at<s16>(w, 124); ++i) {
        s32 age = at<s32>(w, 8);
        s32 kind = age > 44 ? 3 : (age > 28 ? 2 : 1);
        s32 sx = static_cast<s32>(ppc_fadds(x, static_cast<f32>(at<s16>(w, 64 + 2 * i))));
        s32 sy = static_cast<s32>(ppc_fadds(y, static_cast<f32>(at<s16>(w, 126))));
        disp_sprite(sx, sy, at<s16>(w, 44 + 2 * i), at<u32>(w, 84 + 4 * i), 17, kind, nullptr);
    }
}

// ------------------------------------------------- enemy request callbacks
// Three small handlers enemy skills store in the fighter work (IDA left
// them undefined: they are only reached through those pointers).

// 80136BC8 sub_80136BC8
void sub_80136BC8(task_st* t) {
    t->at<u32>(168) = 2;
}

// 801397F0 sub_801397F0
void sub_801397F0(task_st* t) {
    const u32 f = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(156);
    const s32 state = mem<s16>(f + 8);
    if (state == 214 || state == 216 || state == 215) {
        mem<u32>(f + 496) = 0;
        mem<u32>(f + 400) = 0;
        mem<u32>(f + 408) = 0;
        mem<u32>(f + 572) &= ~8u;
        mem<u32>(f + 568) &= ~2u;
        t->at<u32>(168) = 2;
    }
    ++t->at<u8>(25);
    t->at<u8>(26) = 0;
    t->at<u8>(27) = 0;
}

// 801399C8 sub_801399C8
void sub_801399C8(task_st* t) {
    const u32 f = G<s32>(0x805ABDF8) + 43896 * t->at<u32>(156);
    if (t->at<u8>(26)) return;
    if (mem<u8>(f + 43713)) {
        mem<u8>(f + 43713) = 0;
        mem<u32>(f + 496) = 0;
        t->at<u32>(168) = 2;
        t->at<u8>(26) = 0;
    }
    ++t->at<u8>(25);
}
