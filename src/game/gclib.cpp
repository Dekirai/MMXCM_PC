// gclib.o: tasks, draw command queue, controller input, matrix helpers,
// graphics setup, texture table, file loading and the main heap.
#include "game/be_check.h"
#include "game/battle/battle_manual.h"
#include "game/engine.h"
#include "game/game.h"
#include "game/memory.h"

#include "common/log.h"
#include "platform/host.h"

#include <cstdio>
#include <string>

// ================================================================= ARAM

namespace {
MMX_BSS(u8[256], g_aramClear, 0x804A1A80);
MMX_BSS(volatile s32, g_aramDone, 0x805ABBDC);
MMX_BSS(u32, g_aramTop, 0x805ABBD8);
void aram_callback(u32) { g_aramDone = 1; }
}  // namespace

void ARAMInit() {
    ARInit(nullptr, 0);
    ARQInit();
    std::memset(g_aramClear, 0, sizeof(g_aramClear));
    g_aramDone = 0;
    static u8 request[32];
    ARQPostRequest(reinterpret_cast<ARQRequest*>(request), 0, 0, 1, addr(g_aramClear), 0x4000, 256, reinterpret_cast<const void*>(aram_callback));
    while (!g_aramDone) VIWaitForRetrace();
    g_aramTop = 0x200000;
}

// ================================================================ tasks

namespace {
MMX_BSS(task_st[256], g_taskPool, 0x80481678);  // [0] = list head, [1] = list tail
MMX_BSS(task_st* [256], g_taskFree, 0x804A1678);  // ring of free tasks
MMX_BSS(u16, g_taskAlloc, 0x805ABBD2);
MMX_BSS(u16, g_taskRelease, 0x805ABBD4);
task_st* const kTaskEnd = reinterpret_cast<task_st*>(static_cast<std::uintptr_t>(0xFFFFFFFFu));
}  // namespace

s32 get_task_count() {
    if (g_taskAlloc <= g_taskRelease) return g_taskRelease - g_taskAlloc;
    return 256 - (g_taskAlloc - g_taskRelease);
}

namespace {
// Task functions taken from game data are original code addresses; they are
// mapped to the reconstructed functions on first use. One that is not
// ported yet finishes at once so its parent does not wait forever.
void missing_task(task_st* t) {
    if (t->parent) t->parent->child_done = 1;
    kill_task(t);
}

void resolve_task_func(task_st* t) {
    const auto a = static_cast<u32>(reinterpret_cast<std::uintptr_t>(t->func));
    if (a - 0x80003100u >= 0x802430A0u - 0x80003100u) return;
    void* fn = resolve_fn(a);
    t->func = fn ? reinterpret_cast<TaskFunc>(fn) : &missing_task;
}
}  // namespace

u32 gc_address_of(const void* fn);

// Pops x87 registers a callee left behind (see memory.h). Not inlined: at its
// entry the calling convention leaves nothing on the x87 stack but such
// leftovers. fxam on an empty st(0) reports C3 and C0 set.
__declspec(noinline) void x87_drop_results() {
#if defined(_M_IX86)
    for (int i = 0; i < 8; ++i) {
        unsigned short sw;
        __asm fxam
        __asm fnstsw sw
        if ((sw & 0x4500) == 0x4100) break;
        __asm fstp st(0)
    }
#endif
}

namespace {
// Debug aid (--trace-tasks N): the running tasks by original address.
void trace_tasks() {
    const int every = host_config().traceTasks;
    if (!every || host_frame_count() % static_cast<u32>(every) != 0) return;
    std::string line;
    for (task_st* t = g_taskPool[0].next; t->next != kTaskEnd; t = t->next) {
        char buf[48];
        std::snprintf(buf, sizeof(buf), " %08X/%d.%d.%d", gc_address_of(reinterpret_cast<const void*>(t->func)), t->mode,
                      static_cast<s8>(t->at<u8>(25)), static_cast<s8>(t->at<u8>(26)));
        line += buf;
    }
    log_info("tasks @%u:%s", host_frame_count(), line.c_str());
}
}  // namespace

s32 task_loop() {
    trace_tasks();
    // (port: widescreen_hud=edges / 16:9: tasks whose HUD belongs to a screen edge, hud_task_edge)
    const bool edges = gx_ws_on() && host_config().widescreenHud != 0;
    s32 count = 0;
    for (task_st* t = g_taskPool[0].next; t->next != kTaskEnd; t = t->next) {
        ++count;
        resolve_task_func(t);
        const s32 edge = edges ? hud_task_edge(t->func) : kHudNone;
        if (edge != kHudNone) hud_edge(edge);
        t->func(t);
        if (edge != kHudNone) hud_edge(kHudNone);
        x87_drop_results();
    }
    return count;
}

void ex_kill_task(u32 low, u32 high) {
    for (task_st* t = g_taskPool[0].next;; t = t->next) {
        if (t->prio > high) break;
        if (t->prio >= low) {
            t->prev->next = t->next;
            t->next->prev = t->prev;
            g_taskFree[g_taskRelease] = t;
            g_taskRelease = static_cast<u8>(g_taskRelease + 1);
        }
    }
}

void kill_task(task_st* t) {
    t->prev->next = t->next;
    t->next->prev = t->prev;
    g_taskFree[g_taskRelease] = t;
    g_taskRelease = static_cast<u8>(g_taskRelease + 1);
}

task_st* make_task(TaskFunc func, task_st* parent, u32 prio) {
    if (g_taskAlloc == g_taskRelease) return nullptr;
    task_st* t = g_taskFree[g_taskAlloc];
    g_taskAlloc = static_cast<u8>(g_taskAlloc + 1);
    MMX_WIDTH_FORGET(reinterpret_cast<std::uintptr_t>(t), static_cast<int>(sizeof(task_st)));
    t->func = func;
    t->parent = parent;
    t->child_done = 0;
    t->prio = prio;
    task_st* at = &g_taskPool[0];
    while (at->next->prio <= prio) at = at->next;
    t->prev = at;
    t->next = at->next;
    at->next->prev = t;
    at->next = t;
    return t;
}

void init_task() {
    for (int i = 0; i < 256; ++i) g_taskFree[i] = &g_taskPool[i];
    std::memset(g_taskPool, 0, sizeof(g_taskPool));
    task_st& head = g_taskPool[0];
    task_st& tail = g_taskPool[1];
    head.func = nullptr;
    head.prev = nullptr;
    head.next = &tail;
    head.prio = 0;
    tail.func = nullptr;
    tail.prev = &head;
    tail.next = kTaskEnd;
    tail.prio = 0xFFFFFFFFu;
    g_taskAlloc = 2;
    g_taskRelease = 0;
}

// ============================================================= commands

namespace {
MMX_BSS(cmd_st[576], g_cmdPool, 0x804785EC);
MMX_BSS(cmd_st* [35], g_cmdList, 0x804815EC);
MMX_BSS(u16, g_cmdCount, 0x805ABBD0);
// Port: widescreen_hud=edges / 16:9 (hud_edge, engine.h): the screen edge each pool command belongs to,
// and the edge commands allocated now get (port state, not game memory).
u8 g_cmdEdge[576];
s32 g_hudEdge = kHudNone;
}  // namespace

s32 hud_edge(s32 edge) {
    const s32 before = g_hudEdge;
    g_hudEdge = gx_ws_on() && host_config().widescreenHud != 0 ? edge : kHudNone;
    return before;
}

void exec_cmd(s32 mode) {
    if (mode) {
        const cmd_st* pool = &g_cmdPool[0];
        for (int prio = 34; prio >= 0; --prio) {
            for (cmd_st* c = g_cmdList[prio]; c; c = c->next) {
                if (mode != 2 || prio >= 31 || prio <= 9) {
                    // (port: HUD at a screen edge; what the command allocates inherits the edge)
                    const ptrdiff_t i = c - pool;
                    const s32 edge = i >= 0 && i < 576 ? g_cmdEdge[i] : kHudNone;
                    if (edge != kHudNone) {
                        g_hudEdge = edge;
                        gx_ws_hint(edge == kHudLeft ? GX_WS_HINT_LEFT : GX_WS_HINT_RIGHT);
                    }
                    // (port: frame interpolation finds the command's draws again in the next frame; photo mode
                    // reads the priority)
                    gx_interp_cmd(reinterpret_cast<const void*>(c->func), c->data, prio);
                    c->func(c);
                    x87_drop_results();
                    gx_interp_cmd(nullptr, nullptr);
                    if (edge != kHudNone) {
                        g_hudEdge = kHudNone;
                        gx_ws_hint(GX_WS_HINT_NONE);
                    }
                }
            }
        }
    }
    for (auto& l : g_cmdList) l = nullptr;
    g_cmdCount = 0;
}

void entry_cmd(cmd_st* cmd, s16 prio) {
    cmd->next = g_cmdList[prio];
    g_cmdList[prio] = cmd;
}

cmd_st* alloc_cmd() {
    g_cmdEdge[g_cmdCount] = static_cast<u8>(g_hudEdge);
    cmd_st* c = &g_cmdPool[g_cmdCount++];
    if (g_cmdCount >= 576) g_cmdCount = 575;
    return c;
}

void init_cmd() {
    for (auto& l : g_cmdList) l = nullptr;
    g_cmdCount = 0;
}

// ============================================================ vibration

namespace {
MMX_BSS(const u8*, g_vibPattern, 0x805ABBC4);  // {period, frames} pairs
MMX_BSS(u8[2], g_vibSingle, 0x805ABBC8);
MMX_BSS(u8, g_vibCounter, 0x805ABBCA);
MMX_BSS(u8, g_vibEnabled, 0x805ABBCB);
MMX_BSS(s32, g_vibMotorOn, 0x805ABBCC);
}  // namespace

void vibration_set_mode(s32 mode) { g_vibEnabled = mode == 0; }

void vibration_entry(s32 pattern) {
    if (g_vibEnabled) {
        g_vibCounter = 0;
        g_vibPattern = gc<const u8>(gc<be_u32>(0x8028C000)[pattern]);
    } else {
        g_vibPattern = nullptr;
        g_vibCounter = 0;
        g_vibMotorOn = 0;
        PADControlMotor(0, 2);
    }
}

void vibration_stop() {
    g_vibPattern = nullptr;
    g_vibCounter = 0;
    g_vibMotorOn = 0;
    PADControlMotor(0, 2);
}

void vibration_start(s16 frames) {
    if (g_vibEnabled) {
        g_vibSingle[0] = static_cast<u8>(frames);
        g_vibSingle[1] = 0xFF;
        g_vibPattern = g_vibSingle;
        g_vibCounter = 0;
    } else {
        vibration_stop();
    }
}

void vibration_control() {
    if (!g_vibPattern) return;
    bool changed = false;
    if (g_vibPattern[0]) {
        if (g_vibCounter % g_vibPattern[0]) {
            if (g_vibMotorOn) {
                changed = true;
                g_vibMotorOn = 0;
            }
        } else if (g_vibMotorOn != 1) {
            changed = true;
            g_vibMotorOn = 1;
        }
    } else if (g_vibMotorOn) {
        changed = true;
        g_vibMotorOn = 0;
    }
    u8 frames = g_vibPattern[1];
    if (frames != 0xFF) {
        if (g_vibCounter++ >= frames) {
            g_vibCounter = 0;
            g_vibPattern += 2;
        }
        if (!g_vibPattern[1]) {
            vibration_stop();
            changed = false;
        }
    }
    if (changed) PADControlMotor(0, g_vibMotorOn);
}

// ============================================================= controls

namespace {
const u32 kPadResetMask[4] = {0x80000000u, 0x40000000u, 0x20000000u, 0x10000000u};  // 0x8028BFE0

s16 stick_level(s8 x, s8 y, s32 div) {
    // the game's inlined get_sqrt
    const f32 len = gekko_sqrt(static_cast<f32>(x * x + y * y));
    return static_cast<s16>(static_cast<s16>(static_cast<s32>(len)) / div);
}
}  // namespace

// 8001290C _get_control__Fi
void get_control(s32 chan) {
    PADStatus& ps = g_padStatus[chan];
    PadState& p = g_pad[chan];
    if (ps.err == -1) PADReset(kPadResetMask[chan]);
    p.stickLevel = stick_level(ps.stickX, ps.stickY, 9);
    if (p.stickLevel <= 0) {
        p.stickAngle = 0;
    } else {
        if (p.stickLevel > 7) p.stickLevel = 7;
        f32 a = static_cast<f32>(msl_atan2(static_cast<f64>(ps.stickX), static_cast<f64>(ps.stickY)));
        p.stickAngle = static_cast<s16>(static_cast<s32>(ppc_fdivs(ppc_fmuls(32768.0f, a), kPi)));
    }
    p.cstickLevel = stick_level(ps.substickX, ps.substickY, 6);
    if (p.cstickLevel <= 0) {
        p.cstickAngle = 0;
    } else {
        if (p.cstickLevel > 7) p.cstickLevel = 7;
        f32 a = static_cast<f32>(msl_atan2(static_cast<f64>(ps.substickX), static_cast<f64>(ps.substickY)));
        p.cstickAngle = static_cast<s16>(static_cast<s32>(ppc_fdivs(ppc_fmuls(32768.0f, a), kPi)));
    }
    u16 buttons = ps.button;
    if (ps.triggerL >= 0x40) buttons |= BTN_L;
    if (ps.triggerR >= 0x40) buttons |= BTN_R;
    if (p.ignoreStick) {
        p.ignoreStick = 0;
    } else {
        if (ps.stickX < -32) buttons |= BTN_LEFT;
        if (ps.stickX > 32) buttons |= BTN_RIGHT;
        if (ps.stickY < -32) buttons |= BTN_DOWN;
        if (ps.stickY > 32) buttons |= BTN_UP;
    }
    p.trig = buttons & (buttons ^ p.held);
    if (buttons && p.held) {
        if (buttons == p.held) {
            p.repeat = 0;
            if (--p.repeatTimer == 0) {
                p.repeat = buttons;
                p.repeatTimer = 8;
            }
        } else {
            if (buttons & 0xF & p.held)
                p.repeat = buttons & 0xFF00;
            else
                p.repeat = buttons;
            p.repeatTimer = 32;
        }
    } else {
        p.repeat = buttons;
        p.repeatTimer = 32;
    }
    p.held = buttons;
}

void get_control() {
    PADRead(g_padStatus);
    PADClamp(g_padStatus);
    // port: auto battle (auto_battle, btl_auto_manual.cpp) reads the C stick in battle and adds the
    // presses of the command input it chose; nothing with the option off
    battle_auto_pad(&g_padStatus[0]);
    get_control(0);
    // port: the retail game turns only controller 1 into g_pad[0]; its developers' debug inputs read
    // g_pad[1], which therefore stays empty. The Cheats tab's "Controller 2 debug inputs"
    // (debug_controller2=on) reads controller 2 the same way, so they work.
    if (host_config().debugController2) get_control(1);
}

void init_control() {
    std::memset(g_pad, 0, sizeof(g_pad));
    PADInit();
    g_vibMotorOn = 0;
    g_vibPattern = nullptr;
    g_vibCounter = 0;
    g_vibEnabled = 1;
}

// ================================================================= math

// Vectors can come from big-endian data (offset tables in the DOL, model
// data) or from native work memory: load and store them through mem<f32>,
// which picks the byte order by address.
static Vec load_vec(const void* p) {
    const auto a = reinterpret_cast<std::uintptr_t>(p);
    return Vec{mem<f32>(a), mem<f32>(a + 4), mem<f32>(a + 8)};
}
static void store_vec(void* p, const Vec& v) {
    const auto a = reinterpret_cast<std::uintptr_t>(p);
    mem<f32>(a) = v.x;
    mem<f32>(a + 4) = v.y;
    mem<f32>(a + 8) = v.z;
}

// (--check-be: the matrices of these helpers are read and written natively, their vectors
// through mem<f32>; be_check.h)
void rot_vects(VECTOR3D* src, VECTOR3D* dst, MATRIX* m, s16 count) {
    MMX_BE_CHECK("rot_vects(m)", m, 48, MMX_BE_MTX, kBeRead);
    for (s32 i = 0; i < static_cast<u16>(count); ++i) {
        Vec v = load_vec(reinterpret_cast<u8*>(src) + 12 * i);
        PSMTXMultVecSR(m->m, &v, &v);
        store_vec(reinterpret_cast<u8*>(dst) + 12 * i, v);
    }
}
void rot_vect(VECTOR3D* src, VECTOR3D* dst, MATRIX* m) {
    MMX_BE_CHECK("rot_vect(m)", m, 48, MMX_BE_MTX, kBeRead);
    Vec v = load_vec(src);
    PSMTXMultVecSR(m->m, &v, &v);
    store_vec(dst, v);
}
void rot_trans_vects(VECTOR3D* src, VECTOR3D* dst, MATRIX* m, s16 count) {
    MMX_BE_CHECK("rot_trans_vects(m)", m, 48, MMX_BE_MTX, kBeRead);
    for (s32 i = 0; i < static_cast<u16>(count); ++i) {
        Vec v = load_vec(reinterpret_cast<u8*>(src) + 12 * i);
        PSMTXMultVec(m->m, &v, &v);
        store_vec(reinterpret_cast<u8*>(dst) + 12 * i, v);
    }
}
void rot_trans_vect(VECTOR3D* src, VECTOR3D* dst, MATRIX* m) {
    MMX_BE_CHECK("rot_trans_vect(m)", m, 48, MMX_BE_MTX, kBeRead);
    Vec v = load_vec(src);
    PSMTXMultVec(m->m, &v, &v);
    store_vec(dst, v);
}
void make_view_matrix(MATRIX* src, MATRIX* dst) {
    MMX_BE_CHECK("make_view_matrix(src)", src, 48, MMX_BE_MTX, kBeRead);
    MMX_BE_CHECK("make_view_matrix(dst)", dst, 48, nullptr, kBeWrite);
    PSMTXInverse(src->m, dst->m);
    Mtx r;
    PSMTXRotRad(r, 'x', kPi);
    PSMTXConcat(r, dst->m, dst->m);
}
void inverse_matrix(MATRIX* src, MATRIX* dst) {
    MMX_BE_CHECK("inverse_matrix(src)", src, 48, MMX_BE_MTX, kBeRead);
    MMX_BE_CHECK("inverse_matrix(dst)", dst, 48, nullptr, kBeWrite);
    PSMTXInverse(src->m, dst->m);
}
void mul_matrix(MATRIX* a, MATRIX* b, MATRIX* ab) {
    MMX_BE_CHECK("mul_matrix(a)", a, 48, MMX_BE_MTX, kBeRead);
    MMX_BE_CHECK("mul_matrix(b)", b, 48, MMX_BE_MTX, kBeRead);
    MMX_BE_CHECK("mul_matrix(ab)", ab, 48, nullptr, kBeWrite);
    PSMTXConcat(a->m, b->m, ab->m);
}
void trans_matrix(f32 x, f32 y, f32 z, MATRIX* m) {
    MMX_BE_CHECK("trans_matrix(m)", m, 48, MMX_BE_MTX, kBeRead);
    PSMTXTransApply(m->m, m->m, x, y, z);
}
// kPi * angle / 32768 as rot_?_matrix compute it (fmuls, fdivs).
static f32 rot_rad(s16 angle) { return ppc_fdivs(ppc_fmuls(kPi, static_cast<f32>(angle)), 32768.0f); }
void rot_z_matrix(s16 angle, MATRIX* m) {
    MMX_BE_CHECK("rot_z_matrix(m)", m, 48, MMX_BE_MTX, kBeRead);
    Mtx r;
    PSMTXRotRad(r, 'z', rot_rad(angle));
    PSMTXConcat(r, m->m, m->m);
}
void rot_y_matrix(s16 angle, MATRIX* m) {
    MMX_BE_CHECK("rot_y_matrix(m)", m, 48, MMX_BE_MTX, kBeRead);
    Mtx r;
    PSMTXRotRad(r, 'y', rot_rad(angle));
    PSMTXConcat(r, m->m, m->m);
}
void rot_x_matrix(s16 angle, MATRIX* m) {
    MMX_BE_CHECK("rot_x_matrix(m)", m, 48, MMX_BE_MTX, kBeRead);
    Mtx r;
    PSMTXRotRad(r, 'x', rot_rad(angle));
    PSMTXConcat(r, m->m, m->m);
}
void scale_matrix(f32 x, f32 y, f32 z, MATRIX* m) {
    MMX_BE_CHECK("scale_matrix(m)", m, 48, MMX_BE_MTX, kBeRead);
    PSMTXScaleApply(m->m, m->m, x, y, z);
}
void unit_matrix(MATRIX* m) {
    MMX_BE_CHECK("unit_matrix(m)", m, 48, nullptr, kBeWrite);
    PSMTXIdentity(m->m);
}

void get_lagrange(f32* t, VECTOR3D* p, s16 count, f32 at, f32* x, f32* y, f32* z) {
    if (g_checkBe) {
        void* caller = _ReturnAddress();
        const unsigned n = count > 0 ? static_cast<unsigned>(count) : 1u;
        MMX_BE_CHECK_AT("get_lagrange(t)", t, 4 * n, "f", kBeRead, caller);
        MMX_BE_CHECK_AT("get_lagrange(points)", p, 12 * n, MMX_BE_VEC, kBeRead, caller);
        MMX_BE_CHECK_AT("get_lagrange(x)", x, 4, nullptr, kBeWrite, caller);
        MMX_BE_CHECK_AT("get_lagrange(y)", y, 4, nullptr, kBeWrite, caller);
        MMX_BE_CHECK_AT("get_lagrange(z)", z, 4, nullptr, kBeWrite, caller);
    }
    *x = *y = *z = 0.0f;
    for (int i = 0; i < count; ++i) {
        f32 w = 1.0f;
        for (int j = 0; j < count; ++j)
            if (i != j) w = ppc_fmuls(w, ppc_fdivs(ppc_fsubs(at, t[j]), ppc_fsubs(t[i], t[j])));
        *x = ppc_fmadds(w, p[i].x, *x);
        *y = ppc_fmadds(w, p[i].y, *y);
        *z = ppc_fmadds(w, p[i].z, *z);
    }
}

f32 get_sqrt(f32 v) { return gekko_sqrt(v); }
s32 get_atan2(f32 y, f32 x) {
    f32 a = static_cast<f32>(msl_atan2(static_cast<f64>(y), static_cast<f64>(x)));
    return static_cast<s32>(ppc_fdivs(ppc_fmuls(32768.0f, a), kPi));
}
f32 get_tan(s16 a) { return static_cast<f32>(msl_tan(angle_to_rad(a))); }
f32 get_cos(s16 a) { return static_cast<f32>(msl_cos(angle_to_rad(a))); }
f32 get_sin(s16 a) { return static_cast<f32>(msl_sin(angle_to_rad(a))); }

// ============================================================= graphics


namespace {
MMX_BSS(s32, g_viBlackPending, 0x805ABB6C);
MMX_BSS(u8* [2], g_xfb, 0x805ABB74);
MMX_BSS(u8*, g_xfbCurrent, 0x805ABB7C);
MMX_BSS(s32, g_stateAlpha, 0x805ABB90);  // cached render states (-1 = unknown)
MMX_BSS(s32, g_stateBlend, 0x805ABB94);
MMX_BSS(s32, g_stateCull, 0x805ABB98);
MMX_BSS(s32, g_stateZ, 0x805ABB9C);
MMX_BSS(s32, g_stateChan, 0x805ABBA0);
MMX_BSS(s32, g_stateTev, 0x805ABBA4);
MMX_BSS(u8, g_zEnable, 0x805ABBB8);
MMX_BSS(u8*, g_coordBuf, 0x805ABBB0);  // 1 MB per-frame vertex scratch
MMX_BSS(s32, g_coordUsed, 0x805ABBAC);
MMX_BSS(u8[4096], g_colorBuf, 0x80477580);
MMX_BSS(s32, g_colorUsed, 0x805ABBB4);
MMX_BSS(s32, g_texelOffsetMode, 0x805ABBBC);

// Fog state (0x80477540..0x80477578).
struct FogState {
    f32 start, end, r, g, b;        // current
    f32 tStart, tEnd, tR, tG, tB;   // targets
    f32 dStart, dEnd, dR, dG, dB;   // per-frame deltas
};
MMX_BSS(FogState, g_fog, 0x80477540);

// Moves `cur` towards `target` by `delta` and stops there.
void fog_step(f32& cur, f32& delta, f32 target) {
    if (delta < 0.0f) {
        cur = ppc_fadds(cur, delta);
        if (cur <= target) {
            cur = target;
            delta = 0.0f;
        }
    } else if (delta > 0.0f) {
        cur = ppc_fadds(cur, delta);
        if (cur >= target) {
            cur = target;
            delta = 0.0f;
        }
    }
}
}  // namespace

void init_3d() {}

s32 serch_texture(u64 id) {
    s16 i = 0;
    while (i != kTextureCount && g_textures[i].id != id) ++i;
    return i != kTextureCount;
}

void vsync() {
    GXSetAlphaUpdate(1);
    GXSetZMode(1, GX_LEQUAL, 1);
    g_stateTev = g_stateChan = g_stateZ = g_stateCull = g_stateBlend = g_stateAlpha = -1;
    g_currentTexture = 0;
    GXDrawDone();
    gx_interp_camera(G<MATRIX>(0x804A40D0).m);  // (port: frame interpolation, the frame's camera g_view)
    if (g_copyClearDisp) {
        GXCopyDisp(g_xfbCurrent, 1);
    } else {
        GXCopyDisp(g_xfbCurrent, 0);
        g_copyClearDisp = 1;
    }
    GXDrawDone();
    GXInvalidateTexAll();
    GXInvalidateVtxCache();
    g_coordUsed = 0;
    g_colorUsed = 0;
    VISetNextFrameBuffer(g_xfbCurrent);
    if (g_viBlackPending) {
        VISetBlack(0);
        g_viBlackPending = 0;
    }
    VIFlush();
    VIWaitForRetrace();
    g_xfbCurrent = g_xfbCurrent == g_xfb[0] ? g_xfb[1] : g_xfb[0];
}

void screenshot() {}
void fmb_clear_off() { g_copyClearDisp = 0; }

namespace {
// --check-be: the screen quads and lines are read in mem<T>'s byte order, the index lists in the
// one is_original_data() picks.
__declspec(noinline) void check_poly(const void* data, s32 type, s16 count, void* caller) {
    const unsigned n = count > 0 ? static_cast<unsigned>(count) : 1u;
    switch (type) {
    case 4: be_check("draw_poly(POLY_DIRECT)", data, 96 * n, MMX_BE_POLY, kBeMemOrder, caller); break;
    case 5: be_check("draw_poly(LINE)", data, 32 * n, MMX_BE_LINE, kBeMemOrder, caller); break;
    case 0:
    case 1: be_check("draw_poly(indices)", data, 18 * n, nullptr, kBeAnyOrder, caller); break;
    case 6: be_check("draw_poly(indices)", data, 24 * n, nullptr, kBeAnyOrder, caller); break;
    default: be_check("draw_poly(indices)", data, 12 * n, nullptr, kBeAnyOrder, caller); break;
    }
}
}  // namespace

void draw_poly(void* data, s32 type, s16 count) {
    if (g_checkBe) check_poly(data, type, count, _ReturnAddress());
    const s16* ix = static_cast<const s16*>(data);
    const bool be = is_original_data(data);
    auto u = [be](const s16& v) { return be ? rd16(&v) : static_cast<u16>(v); };
    switch (type) {
    case 0:  // indexed triangles: position, color, texcoord
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_INDEX16);
        GXSetVtxDesc(GX_VA_CLR0, GX_INDEX16);
        GXSetVtxDesc(GX_VA_TEX0, GX_INDEX16);
        GXBegin(GX_TRIANGLES, 0, static_cast<u16>(3 * count));
        {
            // (port: GXPosition1x16(ix[0]), GXColor1x16(ix[1]), GXTexCoord1x16(ix[2]) per vertex)
            static const u8 map[3] = {0, 1, 2};
            gx_index_vertices(ix, 3, map, 3, count * 3, be);
        }
        break;
    case 1:  // indexed triangles: position (+normal of the same index), color, texcoord
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_INDEX16);
        GXSetVtxDesc(GX_VA_NRM, GX_INDEX16);
        GXSetVtxDesc(GX_VA_CLR0, GX_INDEX16);
        GXSetVtxDesc(GX_VA_TEX0, GX_INDEX16);
        GXBegin(GX_TRIANGLES, 0, static_cast<u16>(3 * count));
        {
            // (port: GXPosition1x16(ix[0]), GXNormal1x16(ix[0]), GXColor1x16(ix[1]),
            // GXTexCoord1x16(ix[2]) per vertex)
            static const u8 map[4] = {0, 0, 1, 2};
            gx_index_vertices(ix, 3, map, 4, count * 3, be);
        }
        break;
    case 2:  // indexed triangles: position (+normal), texcoord
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_INDEX16);
        GXSetVtxDesc(GX_VA_NRM, GX_INDEX16);
        GXSetVtxDesc(GX_VA_TEX0, GX_INDEX16);
        GXBegin(GX_TRIANGLES, 0, static_cast<u16>(3 * count));
        {
            // (port: GXPosition1x16(ix[0]), GXNormal1x16(ix[0]), GXTexCoord1x16(ix[1]) per vertex)
            static const u8 map[3] = {0, 0, 1};
            gx_index_vertices(ix, 2, map, 3, count * 3, be);
        }
        break;
    case 3:  // indexed triangles: position, color 0, texcoord
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_INDEX16);
        GXSetVtxDesc(GX_VA_CLR0, GX_INDEX16);
        GXSetVtxDesc(GX_VA_TEX0, GX_INDEX16);
        GXBegin(GX_TRIANGLES, 0, static_cast<u16>(3 * count));
        for (int i = 0; i < count * 3; ++i, ix += 2) {
            GXPosition1x16(u(ix[0]));
            GXColor1x16(0);
            GXTexCoord1x16(u(ix[1]));
        }
        break;
    case 4: {  // screen quads from POLY_DIRECT strips (0,1,3,2)
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
        GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
        GXBegin(GX_QUADS, 0, static_cast<u16>(4 * count));
        const POLY_DIRECT* p = static_cast<const POLY_DIRECT*>(data);
        static const int order[4] = {0, 1, 3, 2};
        if (be_region(reinterpret_cast<std::uintptr_t>(data))) {
            // (port: game code fills its quads through mem<T>, so quads in a big-endian region
            // (effect work buffers in archive memory: the Charge Shot beams, afterimages, light
            // parts, the heat haze) hold big-endian words, read like the index lists above)
            for (int q = 0; q < count; ++q, p += 4) {
                for (int k : order) {
                    const u8* b = reinterpret_cast<const u8*>(&p[k]);
                    GXPosition3f32(rdf32(b), rdf32(b + 4), rdf32(b + 8));
                    GXColor1u32(rd32(b + 12));
                    GXTexCoord2f32(rdf32(b + 16), rdf32(b + 20));
                }
            }
            break;
        }
        for (int q = 0; q < count; ++q, p += 4) {
            for (int k : order) {
                GXPosition3f32(p[k].x, p[k].y, p[k].z);
                GXColor1u32(p[k].color);
                GXTexCoord2f32(p[k].u, p[k].v);
            }
        }
        break;
    }
    case 5: {  // lines
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
        GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
        GXBegin(GX_LINES, 0, static_cast<u16>(2 * count));
        const LINE* l = static_cast<const LINE*>(data);
        if (be_region(reinterpret_cast<std::uintptr_t>(data))) {  // (port: as the quads above)
            for (int i = 0; i < count; ++i, ++l) {
                const u8* b = reinterpret_cast<const u8*>(l);
                for (int e = 0; e < 2; ++e, b += 16) {
                    GXPosition3f32(rdf32(b), rdf32(b + 4), rdf32(b + 8));
                    GXColor1u32(rd32(b + 12));
                    GXTexCoord2f32(0.0f, 0.0f);
                }
            }
            break;
        }
        for (int i = 0; i < count; ++i, ++l) {
            GXPosition3f32(l->x0, l->y0, l->z0);
            GXColor1u32(l->color0);
            GXTexCoord2f32(0.0f, 0.0f);
            GXPosition3f32(l->x1, l->y1, l->z1);
            GXColor1u32(l->color1);
            GXTexCoord2f32(0.0f, 0.0f);
        }
        break;
    }
    case 6:  // wireframe of indexed triangles (type 2 layout)
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_INDEX16);
        GXSetVtxDesc(GX_VA_NRM, GX_INDEX16);
        GXSetVtxDesc(GX_VA_TEX0, GX_INDEX16);
        GXBegin(GX_LINES, 0, static_cast<u16>(6 * count));
        for (int i = 0; i < count; ++i, ix += 6) {
            static const int edges[6] = {0, 1, 1, 2, 2, 0};
            for (int e : edges) {
                GXPosition1x16(u(ix[e * 2]));
                GXNormal1x16(u(ix[e * 2]));
                GXTexCoord1x16(u(ix[e * 2 + 1]));
            }
        }
        break;
    case 7:  // position-only triangles (type 2 layout)
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_INDEX16);
        GXBegin(GX_TRIANGLES, 0, static_cast<u16>(3 * count));
        {
            static const u8 map[1] = {0};  // (port: GXPosition1x16(ix[0]) per vertex)
            gx_index_vertices(ix, 2, map, 1, count * 3, be);
        }
        break;
    default: return;
    }
    GXEnd();
}

void set_line_width(s16 width) { GXSetLineWidth(static_cast<u8>(6 * width), 0); }

void set_texel_offset(f32 u, f32 v) {
    if (!G<u8>(0x805ABBC0)) {  // function-local static initialization
        g_texelOffsetMode = -1;
        G<u8>(0x805ABBC0) = 1;
    }
    if (u == 0.0f && v == 0.0f) {
        if (g_texelOffsetMode) {
            GXSetTexCoordGen2(0, GX_MTX2x4, 4, GX_IDENTITY, 0, GX_PTIDENTITY);
            g_texelOffsetMode = 0;
        }
    } else {
        if (g_texelOffsetMode != 1) {
            GXSetTexCoordGen2(0, GX_MTX2x4, 4, GX_TEXMTX0 + 3, 0, GX_PTIDENTITY);
            g_texelOffsetMode = 1;
        }
        Mtx m;
        PSMTXIdentity(m);
        PSMTXTransApply(m, m, u, v, 0.0f);
        GXLoadTexMtxImm(m, GX_TEXMTX0 + 3, GX_MTX2x4);
    }
}

namespace {
s16 find_texture(u64 id) {
    s16 i = 0;
    while (i != kTextureCount && g_textures[i].id != id) ++i;
    return i;
}
// Slot `index` images after the texture `id` (the original reads past the
// table for unknown ids; the port clamps to the last slot).
TextureEntry& texture_slot(u64 id, s16 index) {
    int k = find_texture(id) + index;
    if (k < 0 || k > kTextureCount) k = kTextureCount;
    return g_textures[k];
}
}  // namespace

void set_current_texture2(u64 id, s16 index, s16 map) {
    TextureEntry& e = texture_slot(id, index);
    if (e.hasTlut) GXLoadTlut(&e.tlutObj, static_cast<u32>(map));
    GXLoadTexObj(&e.texObj, map);
}

void set_current_texture(u64 id, s16 index) {
    if (g_currentTexture == id && !index) return;
    TextureEntry& e = texture_slot(id, index);
    if (e.hasTlut) GXLoadTlut(&e.tlutObj, 0);
    GXLoadTexObj(&e.texObj, 0);
    g_currentTexture = e.id;
}

void set_vertex_array(VECTOR3D* pos, VECTOR3D* nrm, u32* color, VECTOR2D* uv) {
    // Arrays point either into original data (big-endian) or into
    // runtime buffers (native).
    auto set = [](int attr, const void* p, u8 stride) {
        if (is_original_data(p))
            GXSetArrayBE(attr, p, stride);
        else
            GXSetArray(attr, p, stride);
    };
    if (g_checkBe) {
        void* caller = _ReturnAddress();
        MMX_BE_CHECK_AT("set_vertex_array(pos)", pos, 12, MMX_BE_VEC, kBeAnyOrder, caller);
        MMX_BE_CHECK_AT("set_vertex_array(nrm)", nrm, 12, MMX_BE_VEC, kBeAnyOrder, caller);
        MMX_BE_CHECK_AT("set_vertex_array(color)", color, 4, nullptr, kBeAnyOrder, caller);
        MMX_BE_CHECK_AT("set_vertex_array(uv)", uv, 8, "ff", kBeAnyOrder, caller);
    }
    if (pos) set(GX_VA_POS, pos, 12);
    if (nrm) set(GX_VA_NRM, nrm, 12);
    if (color) set(GX_VA_CLR0, color, 4);
    if (uv) set(GX_VA_TEX0, uv, 8);
}

void* alloc_color_buf(s32 size) {
    s32 at = g_colorUsed;
    s32 aligned = (size + 31) & ~31;
    if (at + aligned > 4096) return g_colorBuf;
    g_colorUsed += aligned;
    return g_colorBuf + at;
}

void* alloc_coord_buf(s32 size) {
    s32 at = g_coordUsed;
    s32 next = at + ((size + 31) & ~31);
    if (next > 0x100000) return g_coordBuf;
    g_coordUsed = next;
    return g_coordBuf + at;
}

void set_matrix(MATRIX* m) {
    MMX_BE_CHECK("set_matrix(m)", m, 48, MMX_BE_MTX, kBeRead);
    GXLoadPosMtxImm(m->m, GX_PNMTX0);
    Mtx inv, nrm;
    PSMTXInverse(m->m, inv);
    PSMTXTranspose(inv, nrm);
    GXLoadNrmMtxImm(nrm, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
}

void set_projection(f32 value) {
    Mtx44 p;
    if (value == 0.0f) {
        C_MTXOrtho(p, 0.0f, 448.0f, 0.0f, 640.0f, 0.0f, 1.0f);
        GXSetProjection(p, GX_ORTHOGRAPHIC);
        Mtx m;
        PSMTXIdentity(m);
        GXLoadPosMtxImm(m, GX_PNMTX0);
        GXSetCurrentMtx(GX_PNMTX0);
    } else if (value >= 0.0f) {
        g_projection = value;
        C_MTXFrustum(p, 60.0f, -60.0f, -80.0f, 80.0f, ppc_fmuls(value, 0.25f), 300000.0f);
        GXSetProjection(p, GX_PERSPECTIVE);
    } else {
        const f32 s = -value;
        C_MTXOrtho(p, ppc_fmuls(224.0f, s), ppc_fmuls(-224.0f, s), ppc_fmuls(-320.0f, s), ppc_fmuls(320.0f, s), 0.0f,
                   300000.0f);
        GXSetProjection(p, GX_ORTHOGRAPHIC);
    }
}

void fog_off() {
    GXSetFog(0, 0.0f, 0.0f, 0.0f, 0.0f, GXColor{0, 0, 0, 0});
}

void fog_on() {
    fog_step(g_fog.start, g_fog.dStart, g_fog.tStart);
    fog_step(g_fog.end, g_fog.dEnd, g_fog.tEnd);
    fog_step(g_fog.r, g_fog.dR, g_fog.tR);
    fog_step(g_fog.g, g_fog.dG, g_fog.tG);
    fog_step(g_fog.b, g_fog.dB, g_fog.tB);
    u32 color = (static_cast<u32>(static_cast<s32>(g_fog.r)) << 24) |
                ((static_cast<u32>(static_cast<s32>(g_fog.g)) << 16) & 0xFF0000) |
                ((static_cast<u32>(static_cast<s32>(g_fog.b)) << 8) & 0xFF00) | 0xFF;
    GXSetFog(4, g_fog.start, g_fog.end, ppc_fmuls(g_projection, 0.25f), 300000.0f, gx_color(color));
}

void set_fog(f32 start, f32 end, u32 color, s16 frames) {
    g_fog.tStart = start;
    g_fog.tEnd = end;
    g_fog.tR = static_cast<f32>(color >> 24);
    g_fog.tG = static_cast<f32>((color >> 16) & 0xFF);
    g_fog.tB = static_cast<f32>((color >> 8) & 0xFF);
    f32 n = static_cast<f32>(frames);
    g_fog.dStart = ppc_fdivs(ppc_fsubs(start, g_fog.start), n);
    g_fog.dEnd = ppc_fdivs(ppc_fsubs(end, g_fog.end), n);
    g_fog.dR = ppc_fdivs(ppc_fsubs(g_fog.tR, g_fog.r), n);
    g_fog.dG = ppc_fdivs(ppc_fsubs(g_fog.tG, g_fog.g), n);
    g_fog.dB = ppc_fdivs(ppc_fsubs(g_fog.tB, g_fog.b), n);
}

void set_material(u32 color, s16 which) {
    if (which < 0)
        GXSetChanMatColor(4, gx_color(color));
    else if (which == 0)
        GXSetTevColor(GX_TEVREG0, gx_color(color));
    else if (which == 1)
        GXSetTevColor(GX_TEVREG1, gx_color(color));
}

void set_toon_light(f32 x, f32 y, f32 z) {
    GXLightObj light;
    GXInitLightPos(&light, x, y, z);
    GXInitLightColor(&light, gx_color(0x800000FFu));
    GXLoadLightObjImm(&light, 1);
    GXSetChanAmbColor(4, gx_color(0x800800FFu));
}

void set_light() {
    GXLightObj light;
    GXInitLightPos(&light, 500000.0f, 400000.0f, 500000.0f);
    GXInitLightColor(&light, gx_color(0xFFFFFFFFu));
    GXLoadLightObjImm(&light, 1);
    GXSetChanAmbColor(4, gx_color(0xC0C0C0FFu));
}

void set_render_state(s32 s) {
    switch (s) {
    case 0:
        GXSetNumChans(1);
        GXSetTevOp(0, 0);
        g_stateTev = g_stateChan = g_stateZ = g_stateCull = g_stateBlend = g_stateAlpha = -1;
        g_zEnable = 1;
        break;
    case 1:  // alpha test off, early z
        if (g_stateAlpha != s) {
            GXSetAlphaCompare(GX_ALWAYS, 0, 0, GX_ALWAYS, 0);
            GXSetZCompLoc(1);
            g_stateAlpha = s;
        }
        break;
    case 2:  // discard alpha == 0
        if (g_stateAlpha != s) {
            GXSetAlphaCompare(GX_GREATER, 0, 0, GX_GREATER, 0);
            GXSetZCompLoc(0);
            g_stateAlpha = s;
        }
        break;
    case 3:
        if (g_stateCull != s) {
            GXSetCullMode(GX_CULL_NONE);
            g_stateCull = s;
        }
        break;
    case 4:
        if (g_stateCull != s) {
            GXSetCullMode(GX_CULL_BACK);
            g_stateCull = s;
        }
        break;
    case 5:
        if (g_stateCull != s) {
            GXSetCullMode(GX_CULL_FRONT);
            g_stateCull = s;
        }
        break;
    case 6:
        if (g_stateZ != s) {
            g_zEnable = 0;
            GXSetZMode(0, GX_LEQUAL, 1);
            g_stateZ = s;
        }
        break;
    case 7:
        if (g_stateZ != s) {
            g_zEnable = 1;
            GXSetZMode(1, GX_LEQUAL, 1);
            g_stateZ = s;
        }
        break;
    case 8:
        if (g_stateZ != s) {
            g_zEnable = 1;
            GXSetZMode(1, GX_GEQUAL, 1);
            g_stateZ = s;
        }
        break;
    case 9:
        if (g_stateBlend != s) {
            GXSetZMode(g_zEnable, GX_ALWAYS, 1);
            g_stateBlend = s;
        }
        break;
    case 10:  // unlit vertex color
        if (g_stateChan != s) {
            GXSetChanCtrl(4, 0, 1, 1, 0, 0, 2);
            g_stateChan = s;
        }
        break;
    case 11:  // lit with light 0
        if (g_stateChan != s) {
            GXSetChanCtrl(0, 1, 0, 0, 1, 1, 2);
            GXSetChanCtrl(2, 0, 0, 0, 0, 0, 2);
            g_stateChan = s;
        }
        break;
    case 12:
        if (g_stateTev != s) {
            GXSetNumTexGens(1);
            GXSetNumTevStages(1);
            GXSetTevOp(0, 0);
            g_stateTev = s;
        }
        break;
    case 13:  // toon shading: base texture * C0, minus toon ramp
        if (g_stateTev != s) {
            GXSetNumTexGens(2);
            GXSetNumTevStages(2);
            GXSetTevOrder(0, 0, 0, 4);
            GXSetTevColorIn(0, 15, 2, 8, 15);
            GXSetTevColorOp(0, 0, 0, 0, 1, 0);
            GXSetTevAlphaIn(0, 7, 1, 4, 7);
            GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
            GXSetTevOrder(1, 1, 1, 4);
            GXSetTevColorIn(1, 15, 12, 8, 0);
            GXSetTevColorOp(1, 1, 0, 0, 1, 0);
            GXSetTevAlphaIn(1, 7, 7, 7, 0);
            GXSetTevAlphaOp(1, 0, 0, 0, 1, 0);
            GXSetTexCoordGen2(1, 10, 19, GX_IDENTITY, 0, GX_PTIDENTITY);
            GXSetChanMatColor(4, gx_color(0xFFFFFFFFu));
            g_stateTev = s;
        }
        break;
    case 14:
        GXSetNumTexGens(1);
        GXSetNumTevStages(1);
        GXSetTevOp(0, 0);
        break;
    case 15:  // texture * raster, then add C1
        GXSetNumTexGens(2);
        GXSetNumTevStages(2);
        GXSetTevOrder(0, 0, 0, 4);
        GXSetTevColorIn(0, 15, 10, 8, 15);
        GXSetTevColorOp(0, 0, 0, 0, 1, 0);
        GXSetTevAlphaIn(0, 7, 5, 4, 7);
        GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
        GXSetTevOrder(1, 0xFF, 0xFF, 0xFF);
        GXSetTevColorIn(1, 0, 15, 15, 4);
        GXSetTevColorOp(1, 0, 0, 0, 1, 0);
        GXSetTevAlphaIn(1, 0, 7, 7, 2);
        GXSetTevAlphaOp(1, 0, 0, 0, 1, 0);
        break;
    case 16:  // texture * raster, then * C1
        GXSetNumTexGens(2);
        GXSetNumTevStages(2);
        GXSetTevOrder(0, 0, 0, 4);
        GXSetTevColorIn(0, 15, 10, 8, 15);
        GXSetTevColorOp(0, 0, 0, 0, 1, 0);
        GXSetTevAlphaIn(0, 7, 5, 4, 7);
        GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
        GXSetTevOrder(1, 0xFF, 0xFF, 0xFF);
        GXSetTevColorIn(1, 15, 0, 4, 15);
        GXSetTevColorOp(1, 0, 0, 0, 1, 0);
        GXSetTevAlphaIn(1, 7, 0, 2, 7);
        GXSetTevAlphaOp(1, 0, 0, 0, 1, 0);
        break;
    case 17:  // opaque
        if (g_stateBlend != s) {
            GXSetBlendMode(0, 1, 0, 0);
            GXSetZMode(g_zEnable, GX_LEQUAL, 1);
            GXSetColorUpdate(1);
            GXSetAlphaUpdate(0);
            g_stateBlend = s;
        }
        break;
    case 18:  // alpha blend, no z write
        if (g_stateBlend != s) {
            GXSetBlendMode(1, 4, 5, 0);
            GXSetZMode(g_zEnable, GX_LEQUAL, 0);
            GXSetColorUpdate(1);
            GXSetAlphaUpdate(0);
            g_stateBlend = s;
        }
        break;
    case 19:  // alpha blend with z write
        if (g_stateBlend != s) {
            GXSetBlendMode(1, 4, 5, 0);
            GXSetZMode(g_zEnable, GX_LEQUAL, 1);
            GXSetColorUpdate(1);
            GXSetAlphaUpdate(0);
            g_stateBlend = s;
        }
        break;
    case 20:  // additive, no z write
        if (g_stateBlend != s) {
            GXSetBlendMode(1, 1, 1, 0);
            GXSetZMode(g_zEnable, GX_LEQUAL, 0);
            GXSetColorUpdate(1);
            GXSetAlphaUpdate(0);
            g_stateBlend = s;
        }
        break;
    case 21:  // additive with z write
        if (g_stateBlend != s) {
            GXSetBlendMode(1, 1, 1, 0);
            GXSetZMode(g_zEnable, GX_LEQUAL, 1);
            GXSetColorUpdate(1);
            GXSetAlphaUpdate(0);
            g_stateBlend = s;
        }
        break;
    case 22:  // multiply-invert (dst * (1 - src)), no z write
        if (g_stateBlend != s) {
            GXSetBlendMode(1, 0, 3, 0);
            GXSetZMode(g_zEnable, GX_LEQUAL, 0);
            GXSetColorUpdate(1);
            GXSetAlphaUpdate(0);
            g_stateBlend = s;
        }
        break;
    case 23:
        if (g_stateBlend != s) {
            GXSetBlendMode(1, 0, 3, 0);
            GXSetZMode(g_zEnable, GX_LEQUAL, 1);
            GXSetColorUpdate(1);
            GXSetAlphaUpdate(0);
            g_stateBlend = s;
        }
        break;
    case 24:  // opaque, color and alpha
        if (g_stateBlend != s) {
            GXSetBlendMode(0, 1, 0, 0);
            GXSetZMode(g_zEnable, GX_LEQUAL, 1);
            GXSetColorUpdate(1);
            GXSetAlphaUpdate(1);
            g_stateBlend = s;
        }
        break;
    case 25:  // alpha only
        if (g_stateBlend != s) {
            GXSetBlendMode(0, 1, 0, 0);
            GXSetZMode(g_zEnable, GX_LEQUAL, 1);
            GXSetColorUpdate(0);
            GXSetAlphaUpdate(1);
            g_stateBlend = s;
        }
        break;
    case 26:  // alpha XOR, no z write
        if (g_stateBlend != s) {
            GXSetBlendMode(2, 1, 0, 6);
            GXSetZMode(g_zEnable, GX_LEQUAL, 0);
            GXSetColorUpdate(0);
            GXSetAlphaUpdate(1);
            g_stateBlend = s;
        }
        break;
    default: break;
    }
}

void fmb2texture(s32 mode) {
    if (mode == 0) {
        GXInvalidateTexAll();
        GXSetTexCopySrc(0, 0, 640, 448);
        GXSetTexCopyDst(640, 448, GX_TF_RGB5A3, 0);
        GXCopyTex(g_frameCopy, 0);
        GXPixModeSync();
    } else if (mode == 1) {
        GXInvalidateTexAll();
        GXSetTexCopySrc(0, 0, 640, 448);
        GXSetTexCopyDst(640, 448, GX_TF_RGB5A3, 0);
        GXCopyTex(g_frameCopy, 1);
        GXPixModeSync();
        GXSetCullMode(GX_CULL_BACK);
        GXSetNumTexGens(1);
        GXSetNumTevStages(1);
        GXSetTevOrder(0, 0, 0, 4);
        GXSetTevOp(0, 0);
        GXLightObj light;
        GXInitLightPos(&light, 500000.0f, 400000.0f, 500000.0f);
        GXInitLightColor(&light, gx_color(0xFFFFFFFFu));
        GXLoadLightObjImm(&light, 1);
        GXSetChanAmbColor(4, gx_color(0xC0C0C0FFu));
        set_render_state(10);
        set_render_state(11);
        set_render_state(3);
        set_render_state(4);
        GXSetViewport(0.0f, 0.0f, 640.0f, 448.0f, 0.0f, 1.0f);
        GXSetScissor(0, 0, 640, 448);
    }
}

void set_view(s16 x, s16 y, s16 w, s16 h, s16 sx, s16 sy, s16 sw, s16 sh) {
    GXSetViewport(static_cast<f32>(x), static_cast<f32>(y), static_cast<f32>(w), static_cast<f32>(h), 0.0f, 1.0f);
    GXSetScissor(static_cast<u32>(sx), static_cast<u32>(sy), static_cast<u32>(sw), static_cast<u32>(sh));
}

u64 get_texture_id(s16 index) { return g_textures[index].id; }

// TPL file (magic 0x0020AF30) structures, fixed up in place.
struct TplImage {
    be_u16 height;       // +0
    be_u16 width;        // +2
    be_u32 format;       // +4
    be_u32 data;         // +8 offset -> pointer
    be_u32 wrapS;        // +12
    be_u32 wrapT;        // +16
    be_u32 minFilter;    // +20
    be_u32 magFilter;    // +24
    be_f32 lodBias;      // +28
    u8 edgeLod;          // +32
    u8 minLod;           // +33
    u8 maxLod;           // +34
    u8 unpacked;         // +35 fixup done
};
struct TplPalette {
    be_u16 entries;      // +0
    u8 unpacked;         // +2
    u8 pad;
    be_u32 format;       // +4
    be_u32 data;         // +8
};
struct TplHeader {
    be_u32 magic;
    be_u32 count;
    be_u32 table;        // offset -> pointer to {image, palette} pairs
};

s16 set_texture(u8* tpl, s32, u64 id, s16 index) {
    MMX_BE_CHECK("set_texture(tpl)", tpl, 12, nullptr, kBeExpected);
    TplHeader* h = reinterpret_cast<TplHeader*>(tpl);
    h->table = h->table + addr(tpl);
    be_u32* table = ptr<be_u32>(h->table);
    u32 count = h->count;
    for (u32 i = 0; i < count; ++i) {
        if (u32 off = table[i * 2]) {
            table[i * 2] = addr(tpl) + off;
            TplImage* img = ptr<TplImage>(table[i * 2]);
            if (!img->unpacked) {
                img->data = img->data + addr(tpl);
                img->unpacked = 1;
            }
        }
        if (u32 off = table[i * 2 + 1]) {
            table[i * 2 + 1] = addr(tpl) + off;
            TplPalette* pal = ptr<TplPalette>(table[i * 2 + 1]);
            if (!pal->unpacked) {
                pal->data = pal->data + addr(tpl);
                pal->unpacked = 1;
            }
        }
    }
    for (u32 i = 0; i < count; ++i, ++index) {
        TextureEntry& e = g_textures[index];
        TplImage* img = ptr<TplImage>(table[i * 2]);
        TplPalette* pal = ptr<TplPalette>(table[i * 2 + 1]);
        bool mip = img->minLod != img->maxLod;
        if (pal) {
            GXInitTlutObj(&e.tlutObj, ptr(pal->data), pal->format, pal->entries);
            GXInitTexObjCI(&e.texObj, ptr(img->data), img->width, img->height, img->format, img->wrapS, img->wrapT,
                           mip, 0);
            e.hasTlut = 1;
        } else {
            GXInitTexObj(&e.texObj, ptr(img->data), img->width, img->height, img->format, img->wrapS, img->wrapT,
                         mip);
            e.hasTlut = 0;
        }
        GXInitTexObjLOD(&e.texObj, img->minFilter, img->magFilter, static_cast<f32>(img->minLod),
                        static_cast<f32>(img->maxLod), img->lodBias, 0, img->edgeLod, 0);
        // The first image uses the chunk name, following ones their table index.
        e.id = i == 0 ? id : static_cast<u64>(static_cast<s64>(index));
        // (port: the button prompt pages are found by their chunk name, gx_glyphs.h)
        gx_tag_texture(ptr(img->data), id, static_cast<int>(i), img->width, img->height, g_language);
        // (port: a texture pack's image for it is read in the background while the archive loads,
        // gx_texstream.h; without one the HD font's pages are rebuilt then, gx_hdfont.h)
        if (!gx_prefetch_texture(&e.texObj, pal ? &e.tlutObj : nullptr) && !mip)
            gx_prepare_texture(ptr(img->data), static_cast<int>(img->format), img->width, img->height,
                               pal ? ptr(pal->data) : nullptr, pal ? static_cast<int>(pal->format) : 0);
    }
    g_currentTexture = 0;
    return index;
}

void set_eurgb60() {
    VIConfigure(gc<void>(0x8028BFA4));  // the EuRGB60 render mode (TV mode 20)
    VIFlush();
    VIWaitForRetrace();
    VIWaitForRetrace();
    GXSetDispCopyYScale(1.0f);
}

void init_graphics() {
    VIInit();
    g_viBlackPending = 1;
    g_copyClearDisp = 1;
    g_xfb[0] = static_cast<u8*>(OSAllocFromHeap(0, 0xA5000));
    g_xfb[1] = static_cast<u8*>(OSAllocFromHeap(0, 0xA5000));
    g_xfbCurrent = g_xfb[0];
    VIConfigure(gc<void>(0x8028BF68));  // the PAL 50 Hz render mode (TV mode 4)
    VIFlush();
    // The console waits two fields for the new mode, so the game's first
    // frame comes two retraces after the start.
    VIWaitForRetrace();
    VIWaitForRetrace();
    GXSetDispCopyYScale(1.0f);
    GXSetViewport(0.0f, 0.0f, 640.0f, 448.0f, 0.0f, 1.0f);
    GXSetScissor(0, 0, 640, 448);
    GXSetDispCopySrc(0, 0, 640, 448);
    GXSetDispCopyDst(640, 448);
    GXSetCopyClear(GXColor{0, 0, 0, 255}, 0xFFFFFF);
    GXSetVtxAttrFmt(0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(0, GX_VA_NRM, GX_NRM_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxAttrFmt(0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    TextureEntry& copy = g_textures[kTextureCount];
    copy.id = 123456789;
    copy.hasTlut = 0;
    GXInitTexObj(&copy.texObj, g_frameCopy, 640, 448, GX_TF_RGB5A3, 0, 0, 0);
    GXInitTexObjLOD(&copy.texObj, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    g_currentTexture = 0;
    set_render_state(0);
    g_fog = FogState{};
    g_fog.start = g_fog.end = g_fog.tStart = g_fog.tEnd = 300000.0f;
    g_coordBuf = static_cast<u8*>(OSAllocFromHeap(0, 0x100000));
    g_coordUsed = 0;
    g_colorUsed = 0;
    GXCopyDisp(g_xfb[0], 1);
    GXCopyDisp(g_xfb[1], 1);
}

// ================================================================ files

namespace {
MMX_BSS(DVDFileInfo, g_loadFile, 0x803E7930);
MMX_BSS(volatile s32, g_loadBusy, 0x805ABB60);
MMX_BSS(s32, g_loadError, 0x805ABB64);
MMX_BSS(u8*, g_loadDest, 0x805ABB68);
MMX_BSS(s32, g_loadTotal, 0x803E7924);  // aligned file size
MMX_BSS(s32, g_loadChunk, 0x803E7928);  // last chunk size
MMX_BSS(s32, g_loadDone, 0x803E792C);   // bytes requested so far

void load_callback(s32 result, DVDFileInfo* info) {
    if (result == -1) {
        g_loadBusy = 0;
        g_loadError = 1;
    } else if (result == -3) {
        g_loadBusy = 0;
    } else if (g_loadDone >= g_loadTotal) {
        DVDClose(info);
        g_loadBusy = 0;
    } else {
        s32 n = g_loadTotal - g_loadDone <= 0x6000 ? (g_loadTotal - g_loadDone + 31) & ~31 : 0x6000;
        g_loadDone += n;
        g_loadDest += g_loadChunk;
        g_loadChunk = n;
        DVDReadAsyncPrio(&g_loadFile, g_loadDest, n, g_loadDone - n, load_callback, 2);
    }
}
}  // namespace

s32 check_load_err() { return g_loadError; }

s32 load_sync(s32 wait) {
    if (!wait) return g_loadBusy;
    while (g_loadBusy) VIWaitForRetrace();
    return 0;
}

s32 load_file(const char* name, void* dest) {
    if (g_loadBusy) return 0;
    g_loadDest = static_cast<u8*>(dest);
    DVDOpen(name, &g_loadFile);  // a missing file reads the last one again, as on the console
    s32 size = static_cast<s32>(g_loadFile.length);
    g_loadTotal = (size + 31) & ~31;
    s32 n = g_loadTotal > 0x6000 ? 0x6000 : g_loadTotal;
    g_loadChunk = n;
    g_loadDone = n;
    DVDReadAsyncPrio(&g_loadFile, dest, n, 0, load_callback, 2);
    g_loadBusy = 1;
    g_loadError = 0;
    return size + 31;
}

void init_file() {
    DVDInit();
    g_loadBusy = 0;
    g_loadError = 0;
}

// ============================================================= the heap

namespace {
// Block header (32 bytes): +0 magic 0xA5, +1 used, +4 size, +8 next, +12 prev.
struct MemBlock {
    u8 magic;
    u8 used;
    u8 pad[2];
    s32 size;
    MemBlock* next;
    MemBlock* prev;
    u8 pad2[16];
};
static_assert(sizeof(MemBlock) == 32);
MMX_BSS(MemBlock, g_memHead, 0x803E7900);
}  // namespace

void* alloc_memory(s32 size) {
    s32 need = ((((size + 31) & ~31) + 33) & ~1);
    MemBlock* b = g_memHead.next;
    for (;; b = b->next) {
        if (b == &g_memHead) return nullptr;
        if (!b->used && b->size >= need) break;
    }
    s32 rest = b->size - need;
    if (rest > 10) {
        MemBlock* n = reinterpret_cast<MemBlock*>(reinterpret_cast<u8*>(b) + need);
        n->size = rest;
        n->magic = 0xA5;
        n->used = 0;
        b->next->prev = n;
        n->next = b->next;
        b->next = n;
        n->prev = b;
        b->size = need;
    }
    b->used = 1;
    return reinterpret_cast<u8*>(b) + 32;
}

void init_memory() {
    auto* block = static_cast<MemBlock*>(OSAllocFromHeap(0, 0xDC0000));
    g_memHead.size = 36;
    g_memHead.magic = 0xA5;
    g_memHead.used = 1;
    g_memHead.prev = block;
    g_memHead.next = block;
    block->size = 0xDC0000;
    block->magic = 0xA5;
    block->used = 0;
    block->prev = &g_memHead;
    block->next = &g_memHead;
}
