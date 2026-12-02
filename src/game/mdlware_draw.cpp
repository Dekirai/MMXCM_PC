// Mdlware.o: 2D drawing, fades, frame sections, camera, collision helpers,
// value sequences.
#include "game/mdlware.h"

#include "game/be_check.h"
#include "game/game.h"
#include "platform/accessibility.h"
#include "platform/host.h"

// ---------------------------------------------------------------- globals


namespace {
MMX_BSS(s16, g_shakeOn, 0x804A4144);
MMX_BSS(s16, g_shakeIndex, 0x804A4146);
MMX_BSS(s16, g_shakeRx, 0x804A4150);
MMX_BSS(s16, g_shakeRy, 0x804A4152);
MMX_BSS(s16, g_shadowRx, 0x804A41D0);
MMX_BSS(s16, g_shadowRy, 0x804A41D2);
MMX_BSS(f32, g_shadowDist, 0x804A41D4);
MMX_BSS(s16, g_focusOn, 0x804A420C);
MMX_BSS(s16, g_focusSet, 0x804A420E);
MMX_BSS(f32, g_focusValue, 0x804A4210);
MMX_BSS(s16, g_focusAlpha, 0x804A4214);
MMX_BSS(s16, g_antenOn, 0x804A4218);
MMX_BSS(s16, g_antenSet, 0x804A421A);
MMX_BSS(f32, g_antenValue, 0x804A421C);
MMX_BSS(s16, g_antenParam, 0x804A4220);
MMX_BSS(s16, g_antenAlpha, 0x804A4224);
MMX_BSS(u8[4], g_clgColor, 0x805ABC60);
MMX_BSS(s32, g_fadeMode, 0x805ABC74);
MMX_BSS(s32, g_fadeValue, 0x805ABC78);
MMX_BSS(s32, g_fadeStep, 0x805ABC7C);
MMX_BSS(u8[3], g_fadeColor, 0x805ABC80);
MMX_BSS(s16, g_fadePrio, 0x805ABC84);
MMX_BSS(s16, g_fadeShape, 0x805ABC86);

const u64 kWhite = name2id("white");
}  // namespace

// ------------------------------------------------------------- collision

namespace {

CLG_RECT* rect_hit(f32 x, f32 y) {
    for (CLG_RECT* r : g_clgRects) {
        if (r && r->disabled != 1 && x >= r->x0 && x <= r->x1 && y >= r->y0 && y <= r->y1) return r;
    }
    return nullptr;
}
}  // namespace

void remove_clg_circle(CLG_CIRCLE* c) {
    for (auto& e : g_clgCircles)
        if (e == c) e = nullptr;
}
void entry_clg_circle(CLG_CIRCLE* c) {
    MMX_BE_CHECK("entry_clg_circle(c)", c, sizeof(CLG_CIRCLE), "xxfff", kBeRead);
    for (auto& e : g_clgCircles)
        if (!e) {
            e = c;
            return;
        }
}
void clear_clg_circle() {
    for (auto& e : g_clgCircles) e = nullptr;
}
void init_clg_circle() { clear_clg_circle(); }

s32 clg_rect_check(f32* px, f32* py, f32 r) {
    MMX_BE_CHECK("clg_rect_check(x)", px, 4, "f", kBeRead);
    MMX_BE_CHECK("clg_rect_check(y)", py, 4, "f", kBeRead);
    s32 res = 0;
    {
        f32 y = ppc_fadds(*py, r);
        if (CLG_RECT* c = rect_hit(*px, y)) {
            res = 1;
            c->hit = 1;
            *py = ppc_fsubs(*py, ppc_fsubs(y, c->y0));
        }
    }
    if (!(res & 1)) {
        f32 y = ppc_fsubs(*py, r);
        if (CLG_RECT* c = rect_hit(*px, y)) {
            res |= 1;
            c->hit = 1;
            *py = ppc_fadds(*py, ppc_fsubs(c->y1, y));
        }
    }
    {
        f32 x = ppc_fadds(*px, r);
        if (CLG_RECT* c = rect_hit(x, *py)) {
            res |= 2;
            c->hit = 1;
            *px = ppc_fsubs(*px, ppc_fsubs(x, c->x0));
        }
    }
    if (!(res & 2)) {
        f32 x = ppc_fsubs(*px, r);
        if (CLG_RECT* c = rect_hit(x, *py)) {
            res |= 2;
            c->hit = 1;
            *px = ppc_fadds(*px, ppc_fsubs(c->x1, x));
        }
    }
    // corners: both overlaps computed first, the smaller one is pushed out
    if (!res) {
        f32 x = ppc_fadds(*px, r), y = ppc_fadds(*py, r);
        if (CLG_RECT* c = rect_hit(x, y)) {
            res = 3;
            c->hit = 1;
            const f32 ox = ppc_fsubs(x, c->x0), oy = ppc_fsubs(y, c->y0);
            if (ox >= oy)
                *py = ppc_fsubs(*py, oy);
            else
                *px = ppc_fsubs(*px, ox);
        }
    }
    if (!res) {
        f32 x = ppc_fsubs(*px, r), y = ppc_fadds(*py, r);
        if (CLG_RECT* c = rect_hit(x, y)) {
            res = 3;
            c->hit = 1;
            const f32 ox = ppc_fsubs(c->x1, x), oy = ppc_fsubs(y, c->y0);
            if (ox >= oy)
                *py = ppc_fsubs(*py, oy);
            else
                *px = ppc_fadds(*px, ox);
        }
    }
    if (!res) {
        f32 x = ppc_fadds(*px, r), y = ppc_fsubs(*py, r);
        if (CLG_RECT* c = rect_hit(x, y)) {
            res = 3;
            c->hit = 1;
            const f32 ox = ppc_fsubs(x, c->x0), oy = ppc_fsubs(c->y1, y);
            if (ox >= oy)
                *py = ppc_fadds(*py, oy);
            else
                *px = ppc_fsubs(*px, ox);
        }
    }
    if (!res) {
        f32 x = ppc_fsubs(*px, r), y = ppc_fsubs(*py, r);
        if (CLG_RECT* c = rect_hit(x, y)) {
            res = 3;
            c->hit = 1;
            const f32 ox = ppc_fsubs(c->x1, x), oy = ppc_fsubs(c->y1, y);
            if (ox >= oy)
                *py = ppc_fadds(*py, oy);
            else
                *px = ppc_fadds(*px, ox);
        }
    }
    return res != 0;
}

void remove_clg_rect(CLG_RECT* r) {
    for (auto& e : g_clgRects)
        if (e == r) e = nullptr;
}
void entry_clg_rect(CLG_RECT* r) {
    MMX_BE_CHECK("entry_clg_rect(r)", r, sizeof(CLG_RECT), "xxffff", kBeRead);
    for (auto& e : g_clgRects)
        if (!e) {
            e = r;
            return;
        }
}
void clear_clg_rect() {
    for (auto& e : g_clgRects) e = nullptr;
}
void init_clg_rect() { clear_clg_rect(); }
void set_clg_color(u8 r, u8 g, u8 b) {
    g_clgColor[0] = r;
    g_clgColor[1] = g;
    g_clgColor[2] = b;
    g_clgColor[3] = 1;
}
void init_clg() {}

// ------------------------------------------------------------ circles

namespace {
// 24 triangles of a unit circle: index triples into 2D points (main.dol).
inline s16 circle_index(int tri, int k) { return gc<be_s16>(0x802AA718)[tri * 3 + k]; }
inline f32 circle_x(int i) { return gc<be_f32>(0x802AA650)[i * 2]; }
inline f32 circle_y(int i) { return gc<be_f32>(0x802AA650)[i * 2 + 1]; }

// Builds the disc (scale 1: 24 quads) or the disc + ring (48 quads).
s16 build_circle(POLY_DIRECT* v, f32 scale, f32 size, u32 c0, u32 c1, u32 c2, u32 c3) {
    if (scale == 1.0f) {
        for (int t = 0; t < 24; ++t, v += 4) {
            int b = circle_index(t, 1), c = circle_index(t, 2);
            v[0] = {0, 0, 0, c0, 0, 0};
            v[1] = {ppc_fmuls(size, circle_x(b)), ppc_fmuls(size, circle_y(b)), 0, c1, 1, 0};
            v[2] = {0, 0, 0, c0, 1, 1};
            v[3] = {ppc_fmuls(size, circle_x(c)), ppc_fmuls(size, circle_y(c)), 0, c1, 0, 1};
        }
        return 24;
    }
    // draw_free_circle (size 1) has no size multiply; 1 * x is exact
    for (int t = 0; t < 24; ++t, v += 8) {
        int a = circle_index(t, 0), b = circle_index(t, 1), c = circle_index(t, 2);
        f32 bx = ppc_fmuls(size, ppc_fmuls(ppc_fsubs(circle_x(b), circle_x(a)), scale));
        f32 by = ppc_fmuls(size, ppc_fmuls(ppc_fsubs(circle_y(b), circle_y(a)), scale));
        f32 cx = ppc_fmuls(size, ppc_fmuls(ppc_fsubs(circle_x(c), circle_x(a)), scale));
        f32 cy = ppc_fmuls(size, ppc_fmuls(ppc_fsubs(circle_y(c), circle_y(a)), scale));
        v[0] = {0, 0, 0, c0, 0, 0};
        v[1] = {bx, by, 0, c1, 1, 0};
        v[2] = {0, 0, 0, c0, 1, 1};
        v[3] = {cx, cy, 0, c1, 0, 1};
        v[4] = {bx, by, 0, c2, 0, 0};
        v[5] = {ppc_fmuls(size, circle_x(b)), ppc_fmuls(size, circle_y(b)), 0, c3, 1, 0};
        v[6] = {cx, cy, 0, c2, 1, 1};
        v[7] = {ppc_fmuls(size, circle_x(c)), ppc_fmuls(size, circle_y(c)), 0, c3, 0, 1};
    }
    return 48;
}

void draw_free_circle(cmd_st* c) {
    set_render_state(2);
    set_render_state(3);
    set_render_state(7);
    set_render_state(10);
    set_render_state(12);
    set_render_state(c->at<s32>(32));
    MATRIX m;
    mul_matrix(&g_view, c->at<MATRIX*>(8), &m);
    set_matrix(&m);
    static POLY_DIRECT v[192];
    s16 n = build_circle(v, c->at<f32>(12), 1.0f, c->at<u32>(16), c->at<u32>(20), c->at<u32>(24), c->at<u32>(28));
    set_current_texture(kWhite, 0);
    set_texel_offset(0.0f, 0.0f);
    draw_poly(v, 4, n);
}

void draw_sprite3d3(cmd_st* c) {
    set_render_state(2);
    set_render_state(3);
    set_render_state(7);
    set_render_state(10);
    set_render_state(12);
    set_render_state(c->at<s32>(48));
    f32 dy = ppc_fsubs(c->at<f32>(12), g_camPos.y);
    f32 dx = ppc_fsubs(c->at<f32>(8), g_camPos.x);
    f32 dz = ppc_fsubs(c->at<f32>(16), g_camPos.z);
    f32 d = get_sqrt(ppc_fmadds(dz, dz, ppc_fmadds(dx, dx, ppc_fmuls(dy, dy))));
    s16 off = c->at<s16>(20);
    f32 size = c->at<f32>(24);
    if (off) {
        f32 k = ppc_fdivs(ppc_fadds(d, static_cast<f32>(off)), d);
        dx = ppc_fmuls(dx, k);
        dy = ppc_fmuls(dy, k);
        dz = ppc_fmuls(dz, k);
    } else if (!(size >= 0.0f)) {  // fcmpo + cror: NaN takes this branch too
        size = ppc_fmuls(size, -1.0f);
    } else {
        f32 k = ppc_fdivs(ppc_fsubs(d, c->at<f32>(24)), d);
        dx = ppc_fmuls(dx, k);
        dy = ppc_fmuls(dy, k);
        dz = ppc_fmuls(dz, k);
    }
    MATRIX m = g_camera;
    trans_matrix(dx, dy, dz, &m);
    mul_matrix(&g_view, &m, &m);
    set_matrix(&m);
    static POLY_DIRECT v[192];
    s16 n = build_circle(v, c->at<f32>(28), size, c->at<u32>(32), c->at<u32>(36), c->at<u32>(40), c->at<u32>(44));
    set_current_texture(kWhite, 0);
    set_texel_offset(0.0f, 0.0f);
    draw_poly(v, 4, n);
}
}  // namespace

void disp_free_circle(MATRIX* m, f32 scale, u32 c0, u32 c1, u32 c2, u32 c3, s32 blend) {
    MMX_BE_CHECK("disp_free_circle(m)", m, 48, MMX_BE_MTX, kBeRead);
    cmd_st* c = alloc_cmd();
    c->func = draw_free_circle;
    c->at<MATRIX*>(8) = m;
    c->at<f32>(12) = scale;
    c->at<u32>(16) = c0;
    c->at<u32>(20) = c1;
    c->at<u32>(24) = c2;
    c->at<u32>(28) = c3;
    c->at<s32>(32) = blend;
    entry_cmd(c, blend == 17 ? 22 : 19);
}

void init_lens() {}

void disp_sprite3d3(f32 x, f32 y, f32 z, s16 offset, f32 size, f32 scale, u32 c0, u32 c1, u32 c2, u32 c3,
                    s32 blend) {
    cmd_st* c = alloc_cmd();
    c->func = draw_sprite3d3;
    c->at<f32>(8) = x;
    c->at<f32>(12) = y;
    c->at<f32>(16) = z;
    c->at<s16>(20) = offset;
    c->at<f32>(24) = size;
    c->at<f32>(28) = scale;
    c->at<u32>(32) = c0;
    c->at<u32>(36) = c1;
    c->at<u32>(40) = c2;
    c->at<u32>(44) = c3;
    c->at<s32>(48) = blend;
    entry_cmd(c, blend == 17 ? 22 : 19);
}

void init_sprite3d() {}

// ------------------------------------------------------------- scm / scl

namespace {
// Material record in original data: u64 texture id, u32 flags, u16 first, u16 count.
inline u64 mat_tex(const u8* m) { return fd64(m, 0); }
inline u32 mat_flags(const u8* m) { return fd32(m, 8); }
inline u16 mat_first(const u8* m) { return fd16(m, 12); }
inline u16 mat_count(const u8* m) { return fd16(m, 14); }
// Texture names starting with '_' use alpha testing.
inline bool mat_alpha_test(const u8* m) { return (fd32(m, 4) & 0xFF) == 0x5F; }
}  // namespace

// Draws `count` indexed triangles (type 0 layout) in batches of 15000.
void draw_tris_batched(u8* polys, u32 first, u32 count) {
    while (count > 15000) {
        draw_poly(polys + 18 * first, 0, 15000);
        first += 15000;
        count -= 15000;
    }
    draw_poly(polys + 18 * first, 0, static_cast<s16>(count));
}

// Selects texture scroll / texture animation of a material.
void apply_material(const u8* m, s16 texIndexOverride) {
    u32 flags = mat_flags(m);
    if (flags & 0x8000) {
        f32 u, v;
        get_ts_offset(static_cast<s16>((flags >> 8) & 0x7F), &u, &v);
        set_texel_offset(u, v);
    } else {
        set_texel_offset(0.0f, 0.0f);
    }
    if (texIndexOverride >= 0) {
        set_current_texture(mat_tex(m), texIndexOverride);
    } else if (flags & 0x800000) {
        s16 frame;
        get_ta_offset(static_cast<s16>((flags >> 16) & 0x7F), &frame);
        set_current_texture(mat_tex(m), frame);
    } else {
        set_current_texture(mat_tex(m), 0);
    }
}

static void draw_scm(cmd_st* c) {
    set_render_state(4);
    set_render_state(g_gameDisp2 == 1 ? 6 : 7);
    set_render_state(10);
    set_render_state(12);
    set_render_state(17);
    MATRIX m;
    unit_matrix(&m);
    scale_matrix(1.0f, 0.0f, 1.0f, &m);
    mul_matrix(&g_winView, &m, &m);
    set_matrix(&m);
    MdlEntry& e = g_scm[c->at<s16>(12)][c->at<s16>(8)];
    if (!e.w36) return;
    set_vertex_array(reinterpret_cast<VECTOR3D*>(e.pos), nullptr, reinterpret_cast<u32*>(e.color),
                     reinterpret_cast<VECTOR2D*>(e.uv));
    const u8* mat = e.mats;
    for (s32 i = 0; i < e.matCount; ++i, mat += 16) {
        set_render_state(mat_alpha_test(mat) ? 2 : 1);
        set_texel_offset(0.0f, 0.0f);
        set_current_texture(mat_tex(mat), 0);
        draw_poly(e.polys + 18 * mat_first(mat), 0, static_cast<s16>(mat_count(mat)));
    }
}

void disp_scm(s16 group, s16 index) {
    cmd_st* c = alloc_cmd();
    c->func = draw_scm;
    c->at<s16>(8) = index;
    c->at<s16>(12) = group;
    entry_cmd(c, 8);
}
void init_scm() {}

static void draw_scl(cmd_st* c) {
    set_render_state(4);
    set_render_state(7);
    set_render_state(10);
    set_render_state(12);
    set_matrix(&g_view);
    MdlEntry& e = g_scl[c->at<s16>(8)];
    if (!e.w36) return;
    set_vertex_array(reinterpret_cast<VECTOR3D*>(e.pos), nullptr, reinterpret_cast<u32*>(e.color),
                     reinterpret_cast<VECTOR2D*>(e.uv));
    for (u32 layer = 0; layer < 8; ++layer) {
        const u8* mat = e.mats;
        for (s32 i = 0; i < e.matCount; ++i, mat += 16) {
            if ((mat_flags(mat) & 0xF) != layer) continue;
            set_render_state(gc<be_s32>(0x802AF20C)[layer]);
            set_render_state(mat_alpha_test(mat) ? 2 : 1);
            apply_material(mat, -1);
            draw_tris_batched(e.polys, mat_first(mat), mat_count(mat));
        }
    }
}

void disp_scl(s16 index) {
    cmd_st* c = alloc_cmd();
    c->func = draw_scl;
    c->at<s16>(8) = index;
    entry_cmd(c, 22);
}
void init_scl() {}

// ------------------------------------------------------------ flash/fade

static void draw_panel(cmd_st* c);

// port: reduce_flashing (accessibility.h): the panels of fade_proc are drawn through this, so
// draw_panel limits them as fades (accessibility::kFadeStep); off, queue_panel queues draw_panel
static bool g_fadePanel = false;
static void draw_fade_panel(cmd_st* c) {
    g_fadePanel = true;
    draw_panel(c);
    g_fadePanel = false;
}

static void queue_panel(s16 x0, s16 x1, u32 color, s16 prio, bool fade = false) {
    cmd_st* c = alloc_cmd();
    c->func = fade && host_config().reduceFlashing ? draw_fade_panel : draw_panel;
    c->at<s16>(8) = x0;
    c->at<s16>(10) = 0;
    c->at<s16>(12) = x1;
    c->at<s16>(14) = 448;
    c->at<u32>(16) = color;
    c->at<s32>(20) = 18;
    entry_cmd(c, prio);
}

void flash_proc() {
    if (g_flashValue) {
        u32 a = g_flashValue > 255 ? 255u : static_cast<u32>(g_flashValue);
        queue_panel(0, 640, a | 0xFFFFFF00u, 1);
    }
    switch (g_flashMode) {
    case 1:
        g_flashValue += 64;
        if (g_flashValue == 256) g_flashMode = 2;
        break;
    case 2: g_flashMode = 3; break;
    case 3:
        if (g_flashValue == 64) g_flashMode = 0;
        g_flashValue -= 64;
        break;
    case 4:
        g_flashValue += 48;
        if (g_flashValue == 192) g_flashMode = 5;
        break;
    case 5: g_flashMode = 6; break;
    case 6:
        if (g_flashValue == 3) g_flashMode = 0;
        g_flashValue -= 3;
        break;
    default: break;
    }
}

void init_flash() {
    g_flashMode = 0;
    g_flashValue = 0;
}

void fade_proc() {
    if (g_fadeValue) {
        u32 a = g_fadeValue > 255 ? 255u : static_cast<u32>(g_fadeValue);
        u32 color = a | (static_cast<u32>(g_fadeColor[2]) << 8) | (static_cast<u32>(g_fadeColor[0]) << 24) |
                    (static_cast<u32>(g_fadeColor[1]) << 16);
        s16 prio = g_fadePrio < 0 ? 31 : (g_fadePrio == 256 ? 25 : g_fadePrio);
        switch (g_fadeShape) {
        case 0: queue_panel(0, 640, color, prio, true); break;
        case 1: queue_panel(0, 320, color, prio, true); break;
        case 2: queue_panel(320, 640, color, prio, true); break;
        default: break;
        }
    }
    if (g_fadeMode == 1) {
        bool done = g_fadeValue == g_fadeStep;
        g_fadeValue -= g_fadeStep;
        if (done) {
            g_fadeColor[0] = g_fadeColor[1] = g_fadeColor[2] = 0;
            g_fadePrio = 1;
            g_fadeShape = 0;
            g_fadeMode = 0;
        }
    } else if (g_fadeMode == 2) {
        g_fadeValue += g_fadeStep;
        if (g_fadeValue > 256) {
            g_fadeValue = 256;
            g_fadeMode = 0;
        }
    }
}

s32 check_fade() { return g_fadeMode != 0; }
void set_fade_out2() {
    g_fadeMode = 2;
    g_fadeValue = 0;
    g_fadeStep = 16;
}
void set_fade_in2() {
    g_fadeMode = 1;
    g_fadeValue = 256;
    g_fadeStep = 16;
}
void set_fade_out_fast() {
    g_fadeMode = 2;
    g_fadeValue = 256;
    g_fadeStep = 8;
}
void set_fade_out() {
    g_fadeMode = 2;
    g_fadeValue = 0;
    g_fadeStep = 8;
}
void set_fade_in_fast() {
    g_fadeMode = 1;
    g_fadeValue = 8;
    g_fadeStep = 8;
}
void set_fade_in() {
    g_fadeMode = 1;
    g_fadeValue = 256;
    g_fadeStep = 8;
}
s32 get_fade_alpha() { return g_fadeValue > 255 ? 255 : g_fadeValue; }
void set_fade_shape(s16 shape) { g_fadeShape = shape; }
void set_fade_prio(s16 prio) { g_fadePrio = prio; }
void set_fade_color(u8 r, u8 g, u8 b) {
    g_fadeColor[0] = r;
    g_fadeColor[1] = g;
    g_fadeColor[2] = b;
}
void init_fade() {
    g_fadeMode = 0;
    g_fadeValue = 0;
    g_fadeColor[0] = g_fadeColor[1] = g_fadeColor[2] = 0;
    g_fadePrio = 1;
    g_fadeShape = 0;
}

void do_blur() {
    set_render_state(1);
    set_render_state(3);
    set_render_state(18);
    set_render_state(10);
    set_render_state(12);
    set_render_state(6);
    // The color field holds a float NaN pattern in the original: 0xFFFFFF80.
    POLY_DIRECT v[4] = {{0, 0, 0, 0xFFFFFF80u, 0, 0},
                        {640, 0, 0, 0xFFFFFF80u, 1, 0},
                        {0, 448, 0, 0xFFFFFF80u, 0, 1},
                        {640, 448, 0, 0xFFFFFF80u, 1, 1}};
    set_current_texture(123456789, 0);
    set_texel_offset(0.0f, 0.0f);
    draw_poly(v, 4, 1);
}

// ------------------------------------------------------------- sections

void do_glare();
void do_anten();
void do_focus();

static void draw_section(cmd_st* c) {
    switch (c->at<s32>(8)) {
    case 0:
        fog_off();
        if (g_shadowMode) {
            set_projection(ppc_fmuls(-25.0f, g_shadowScale));
            set_view(0, 0, 640, 448, 0, 0, 640, 448);
        } else {
            GXSetCullMode(GX_CULL_FRONT);
            set_view(0, 0, 640, 448, 2, 2, 636, 444);
            Mtx44 p;
            C_MTXFrustum(p, 60.0f, -60.0f, -80.0f, 80.0f, ppc_fmuls(g_persp, 0.25f), 100000.0f);
            GXSetProjection(p, GX_PERSPECTIVE);
        }
        break;
    case 1:
        if (g_fxEnable) fmb2texture(g_shadowMode ? 0 : 1);
        set_projection(0.0f);
        set_view(0, 0, 640, 448, 0, 0, 640, 448);
        break;
    case 2: set_projection(ppc_fmuls(g_persp, g_bg3dProjection)); break;
    case 3: set_projection(0.0f); break;
    case 4:
        set_projection(g_persp);
        set_light();
        break;
    case 5:
        set_projection(g_persp);
        if (g_fogEnable) fog_on();
        set_light();
        break;
    case 6:
        fog_off();
        set_projection(0.0f);
        if (g_fxEnable && g_antenOn) do_anten();
        set_projection(g_persp);
        break;
    case 7:
        set_projection(g_persp);
        if (g_fxEnable) fmb2texture(0);
        break;
    case 8:
        set_projection(0.0f);
        if (g_fxEnable) {
            if (g_focusOn)
                do_focus();
            else if (g_glare)
                do_glare();
        } else if (g_blur) {
            do_blur();
            fmb2texture(0);
        }
        break;
    case 9:
        set_projection(0.0f);
        if (g_lensFlare) {
            GXDrawDone();
            // (port, native widescreen: the flare follows the sun into the side columns, gx.h)
            if (gx_ws_on()) gx_ws_hint(GX_WS_HINT_UNCLIPPED);
            lens_flare();
            if (gx_ws_on()) gx_ws_hint(GX_WS_HINT_NONE);
        }
        break;
    case 10: set_projection(g_persp); break;
    case 11:
        set_projection(g_winPersp);
        if (g_dispMode == 3)
            set_view(0, 0, 640, 448, 0, 0, 640, 448);
        else if (g_dispMode == 2)
            set_view(32, 60, 576, 356, 32, 60, 576, 356);
        else if (g_winPersp == 512.0f)
            set_view(433, 272, 181, 127, 460, 272, 127, 127);
        else
            set_view(0, 0, 640, 448, 0, 0, 640, 448);
        break;
    case 12:
        g_toonLight = VECTOR3D{465000.0f, 350000.0f, 45000.0f};
        g_toonLightWorld = 0;
        g_fxEnable = 1;
        if (!g_clgColor[3]) g_clgColor[0] = g_clgColor[1] = g_clgColor[2] = 0xFF;
        g_clgColor[3] = 0;
        if (!g_focusSet && g_focusOn) {
            g_focusAlpha = static_cast<s16>(g_focusAlpha - 8);
            if (!g_focusAlpha) g_focusOn = 0;
        }
        g_focusSet = 0;
        if (!g_antenSet && g_antenOn) {
            g_antenAlpha = static_cast<s16>(g_antenAlpha - 8);
            if (!g_antenAlpha) g_antenOn = 0;
        }
        g_antenSet = 0;
        g_glare = 0;
        g_blur = 0;
        g_lensFlare = 0;
        g_fogEnable = 1;
        g_bg3dProjection = 0.75f;
        set_projection(0.0f);
        set_view(0, 0, 640, 448, 0, 0, 640, 448);
        break;
    default: break;
    }
}

void disp_section() {
    static const struct {
        s32 section;
        s16 prio;
    } kSections[] = {{0, 34}, {1, 32}, {2, 30}, {4, 28}, {5, 24}, {3, 26}, {6, 20},
                     {7, 18}, {8, 15}, {9, 13}, {10, 11}, {11, 9},  {12, 7}};
    for (const auto& s : kSections) {
        cmd_st* c = alloc_cmd();
        c->func = draw_section;
        c->at<s32>(8) = s.section;
        entry_cmd(c, s.prio);
    }
}

// ----------------------------------------------------------- free shapes

static void draw_free_polyline(cmd_st* c) {
    set_render_state(1);
    set_render_state(3);
    set_render_state(c->at<s32>(24));
    set_render_state(10);
    set_render_state(12);
    set_render_state(c->at<s32>(28));
    MATRIX m;
    if (c->at<s16>(20) >= 0) {
        mul_matrix(&g_view, c->at<MATRIX*>(16), &m);
    } else {
        c->at<s16>(20) = static_cast<s16>(-c->at<s16>(20));
        mul_matrix(&g_winView, c->at<MATRIX*>(16), &m);
    }
    set_matrix(&m);
    set_current_texture(kWhite, 0);
    set_texel_offset(0.0f, 0.0f);
    set_line_width(c->at<s16>(20));
    draw_poly(c->at<LINE*>(8), 5, c->at<s16>(12));
}

void disp_free_polyline(LINE* lines, s16 count, MATRIX* m, s16 width, s32 z, s32 blend) {
    if (g_checkBe) {
        void* caller = _ReturnAddress();
        MMX_BE_CHECK_AT("disp_free_polyline(lines)", lines, 32 * (count > 0 ? count : 1), MMX_BE_LINE, kBeMemOrder,
                        caller);
        MMX_BE_CHECK_AT("disp_free_polyline(m)", m, 48, MMX_BE_MTX, kBeRead, caller);
    }
    cmd_st* c = alloc_cmd();
    c->func = draw_free_polyline;
    c->at<LINE*>(8) = lines;
    c->at<s16>(12) = count;
    c->at<MATRIX*>(16) = m;
    c->at<s16>(20) = width;
    c->at<s32>(24) = z;
    c->at<s32>(28) = blend;
    entry_cmd(c, width >= 0 ? 19 : 8);
}

static void draw_free_line(cmd_st* c) {
    set_render_state(1);
    set_render_state(3);
    set_render_state(6);
    set_render_state(10);
    set_render_state(12);
    set_render_state(c->at<s32>(20));
    set_current_texture(kWhite, 0);
    set_texel_offset(0.0f, 0.0f);
    set_line_width(c->at<s16>(16));
    draw_poly(c->at<LINE*>(8), 5, c->at<s16>(12));
}

void disp_free_line(LINE* lines, s16 count, s16 width, s32 blend, s16 prio) {
    MMX_BE_CHECK("disp_free_line(lines)", lines, 32 * (count > 0 ? count : 1), MMX_BE_LINE, kBeMemOrder);
    cmd_st* c = alloc_cmd();
    c->func = draw_free_line;
    c->at<LINE*>(8) = lines;
    c->at<s16>(12) = count;
    c->at<s16>(16) = static_cast<s16>(width >= 0 ? width : -width);
    c->at<s32>(20) = blend;
    if (prio < 0)
        entry_cmd(c, 31);
    else
        entry_cmd(c, width >= 0 ? prio : 25);
}

static void draw_free_poly(cmd_st* c) {
    MATRIX m;
    if (c->at<s32>(36) >= 0) {
        mul_matrix(&g_view, c->at<MATRIX*>(24), &m);
    } else {
        c->at<s32>(36) = -c->at<s32>(36);
        mul_matrix(&g_winView, c->at<MATRIX*>(24), &m);
    }
    set_render_state(c->at<s32>(36));
    set_render_state(2);
    set_render_state(c->at<s32>(28));
    set_render_state(c->at<s32>(32));
    set_render_state(10);
    set_render_state(12);
    set_matrix(&m);
    set_current_texture(c->at<u64>(8), 0);
    set_texel_offset(0.0f, 0.0f);
    draw_poly(c->at<POLY_DIRECT*>(16), 4, c->at<s16>(20));
}

void disp_free_poly(POLY_DIRECT* v, s16 count, MATRIX* m, u64 tex, s32 cull, s32 z, s32 blend) {
    if (g_checkBe) {
        void* caller = _ReturnAddress();
        MMX_BE_CHECK_AT("disp_free_poly(v)", v, 96 * (count > 0 ? count : 1), MMX_BE_POLY, kBeMemOrder, caller);
        MMX_BE_CHECK_AT("disp_free_poly(m)", m, 48, MMX_BE_MTX, kBeRead, caller);
    }
    cmd_st* c = alloc_cmd();
    c->func = draw_free_poly;
    c->at<POLY_DIRECT*>(16) = v;
    c->at<s16>(20) = count;
    c->at<MATRIX*>(24) = m;
    c->at<u64>(8) = tex;
    c->at<s32>(28) = cull;
    c->at<s32>(32) = z;
    c->at<s32>(36) = blend;
    if (blend < 0) {
        entry_cmd(c, 8);
    } else if (blend <= 100) {
        entry_cmd(c, blend == 17 ? 22 : 19);
    } else {
        c->at<s32>(36) = blend - 100;
        entry_cmd(c, 16);
    }
}

static void draw_free_sprite(cmd_st* c) {
    set_render_state(2);
    set_render_state(3);
    set_render_state(6);
    set_render_state(10);
    set_render_state(12);
    set_render_state(c->at<s32>(24));
    set_current_texture(c->at<u64>(8), c->at<s16>(22));
    set_texel_offset(0.0f, 0.0f);
    draw_poly(c->at<POLY_DIRECT*>(16), 4, c->at<s16>(20));
}

void disp_free_sprite(POLY_DIRECT* v, s16 count, u64 tex, s32 blend, s16 prio) {
    MMX_BE_CHECK("disp_free_sprite(v)", v, 96 * (count > 0 ? count : 1), MMX_BE_POLY, kBeMemOrder);
    cmd_st* c = alloc_cmd();
    c->func = draw_free_sprite;
    c->at<POLY_DIRECT*>(16) = v;
    c->at<s16>(20) = count;
    if (blend <= 100) {
        c->at<s16>(22) = 0;
        c->at<s32>(24) = blend;
    } else {
        c->at<s16>(22) = static_cast<s16>(blend / 100);
        c->at<s32>(24) = blend % 100;
    }
    c->at<u64>(8) = tex;
    entry_cmd(c, prio >= 0 ? prio : 31);
}

// ---------------------------------------------------------------- panels

static void draw_panel2(cmd_st* c) {
    set_render_state(2);
    set_render_state(3);
    set_render_state(c->at<s32>(48));
    set_render_state(10);
    set_render_state(12);
    set_render_state(7);
    set_current_texture(c->at<u64>(40), 0);
    f32 zv = c->at<f32>(20);
    f32 depth = -ppc_fadds(1.0f, ppc_fdivs(ppc_fsubs(ppc_fdivs(ppc_fmuls(zv, 128.0f), 299872.0f), 128.0546417236328f), zv));
    f32 dx = c->at<s16>(16), dy = c->at<s16>(18);
    f32 x0 = ppc_fadds(c->at<s16>(8), dx), x1 = ppc_fadds(c->at<s16>(12), dx);
    f32 y0 = ppc_fadds(c->at<s16>(10), dy), y1 = ppc_fadds(c->at<s16>(14), dy);
    u32 color = c->at<u32>(36);
    POLY_DIRECT v[4] = {{x0, y0, depth, color, 0.0f, c->at<f32>(24)},
                        {x1, y0, depth, color, 1.0f, c->at<f32>(24)},
                        {x0, y1, depth, color, 0.0f, c->at<f32>(28)},
                        {x1, y1, depth, color, 1.0f, c->at<f32>(28)}};
    if (c->at<u64>(40) == kWhite) {
        set_render_state(1);
        v[0].color = 0;
        v[2].color = 0;
    }
    set_texel_offset(0.0f, 0.0f);
    draw_poly(v, 4, 1);
}

void disp_panel2(s16 x0, s16 y0, s16 x1, s16 y1, s16 dx, s16 dy, f32 z, s32 blend, u32 color, u64 tex, f32 t0,
                 f32 t1, s16 prio) {
    cmd_st* c = alloc_cmd();
    c->func = draw_panel2;
    c->at<s16>(8) = x0;
    c->at<s16>(10) = y0;
    c->at<s16>(12) = x1;
    c->at<s16>(14) = y1;
    c->at<f32>(20) = z;
    c->at<s32>(48) = blend;
    c->at<u32>(36) = color;
    c->at<u64>(40) = tex;
    c->at<s16>(16) = dx;
    c->at<s16>(18) = dy;
    c->at<f32>(24) = t0;
    c->at<f32>(28) = t1;
    entry_cmd(c, prio >= 0 ? prio : 31);
}

static void draw_panel(cmd_st* c) {
    set_render_state(1);
    set_render_state(3);
    set_render_state(6);
    set_render_state(10);
    set_render_state(12);
    set_render_state(c->at<s32>(20));
    f32 x0 = c->at<s16>(8), y0 = c->at<s16>(10), x1 = c->at<s16>(12), y1 = c->at<s16>(14);
    u32 color = c->at<u32>(16);
    // port: reduce_flashing dims the full-screen flashes (fades, flashes and the panels of
    // disp_panel all come here); off, the panel keeps the game's colour
    if (host_config().reduceFlashing)
        color = accessibility::limit_flash(x0, y0, x1, y1, color, c->at<s32>(20), g_fadePanel);
    f32 z = 0.0f;
    if (c->at<s32>(20) == -2) {
        set_render_state(7);
        set_render_state(18);
        set_render_state(9);
        z = -0.9990000128746033f;
    }
    POLY_DIRECT v[4] = {{x0, y0, z, color, 0, 0}, {x1, y0, z, color, 1, 0}, {x0, y1, z, color, 0, 1},
                        {x1, y1, z, color, 1, 1}};
    set_current_texture(kWhite, 0);
    set_texel_offset(0.0f, 0.0f);
    draw_poly(v, 4, 1);
}

void disp_panel(s16 x0, s16 y0, s16 x1, s16 y1, u32 color, s32 blend, s16 prio) {
    cmd_st* c = alloc_cmd();
    c->func = draw_panel;
    c->at<s16>(8) = x0;
    c->at<s16>(10) = y0;
    c->at<s16>(12) = x1;
    c->at<s16>(14) = y1;
    c->at<u32>(16) = color;
    c->at<s32>(20) = blend;
    if (prio < 0)
        entry_cmd(c, 31);
    else
        entry_cmd(c, prio == 256 ? 25 : prio);
}

// --------------------------------------------------------------- sprites

namespace {
// Sprite pattern (24 bytes, main.dol 0x802B7CC0).
struct SpritePattern {
    be_u64 tex;
    be_u16 u, v;
    be_s16 w, h;
    be_s16 texW, texH;
    u8 pad[4];
};
static_assert(sizeof(SpritePattern) == 24);
inline const SpritePattern& sprite_pattern(s16 i) { return gc<SpritePattern>(0x802B7CC0)[i]; }
}  // namespace

static void draw_sprite(cmd_st* c) {
    set_render_state(2);
    set_render_state(3);
    set_render_state(6);
    set_render_state(10);
    set_render_state(12);
    set_render_state(c->at<s32>(20));
    const SpritePattern& p = sprite_pattern(c->at<s16>(12));
    // the clip rectangle is task work (native) or a table in the DOL
    // (big-endian, e.g. the cockpit's turn-order rects)
    const RECT* clipp = c->at<RECT*>(24);
    RECT clipv{};
    if (clipp) {
        const auto a = reinterpret_cast<std::uintptr_t>(clipp);
        clipv.x0 = mem<s16>(a);
        clipv.y0 = mem<s16>(a + 2);
        clipv.x1 = mem<s16>(a + 4);
        clipv.y1 = mem<s16>(a + 6);
    }
    const RECT* clip = clipp ? &clipv : nullptr;
    f32 x = c->at<s16>(8), y = c->at<s16>(10);
    f32 texW = p.texW, texH = p.texH;
    s32 u = p.u, v = p.v;
    s32 w = p.w, h = p.h;
    u32 color = c->at<u32>(16);
    if (clip) {
        if (!(x < clip->x1 && ppc_fadds(x, static_cast<f32>(w)) >= clip->x0 && y < clip->y1 &&
              ppc_fadds(y, static_cast<f32>(h)) >= clip->y0))
            return;
        if (x < clip->x0) {
            s32 nu = static_cast<u16>(static_cast<s32>(
                ppc_fadds(static_cast<f32>(p.u), ppc_fsubs(static_cast<f32>(clip->x0), x))));
            w = static_cast<s16>(w - (nu - p.u));
            u = nu;
            x = clip->x0;
        }
        if (ppc_fadds(x, static_cast<f32>(w)) > clip->x1)
            w = static_cast<s16>(static_cast<s32>(ppc_fsubs(static_cast<f32>(clip->x1), x)));
        if (y < clip->y0) {
            s32 nv = static_cast<u16>(static_cast<s32>(
                ppc_fadds(static_cast<f32>(p.v), ppc_fsubs(static_cast<f32>(clip->y0), y))));
            h = static_cast<s16>(h - (nv - p.v));
            v = nv;
            y = clip->y0;
        }
        if (ppc_fadds(y, static_cast<f32>(h)) > clip->y1)
            h = static_cast<s16>(static_cast<s32>(ppc_fsubs(static_cast<f32>(clip->y1), y)));
    }
    const f32 x1 = ppc_fadds(x, static_cast<f32>(w)), y1 = ppc_fadds(y, static_cast<f32>(h));
    const f32 u0 = ppc_fdivs(static_cast<f32>(u), texW), u1 = ppc_fdivs(static_cast<f32>(u + w), texW);
    const f32 v0 = ppc_fdivs(static_cast<f32>(v), texH), v1 = ppc_fdivs(static_cast<f32>(v + h), texH);
    POLY_DIRECT q[4] = {
        {x, y, 0.0f, color, u0, v0},
        {x1, y, 0.0f, color, u1, v0},
        {x, y1, 0.0f, color, u0, v1},
        {x1, y1, 0.0f, color, u1, v1},
    };
    set_current_texture(p.tex, c->at<s16>(14));
    set_texel_offset(0.0f, 0.0f);
    draw_poly(q, 4, 1);
}

void draw_sprite_fn(cmd_st* c) { draw_sprite(c); }

void disp_sprite(s16 x, s16 y, s16 pattern, u32 color, s32 blend, s16 prio, RECT* clip) {
    cmd_st* c = alloc_cmd();
    c->func = draw_sprite;
    c->at<s16>(8) = x;
    c->at<s16>(10) = y;
    c->at<s16>(12) = pattern;
    c->at<u32>(16) = color;
    c->at<s32>(20) = blend;
    c->at<RECT*>(24) = clip;
    if (prio >= 0) {
        c->at<s16>(14) = static_cast<s16>(prio >> 8);
        entry_cmd(c, static_cast<u8>(prio));
    } else {
        entry_cmd(c, 31);
        c->at<s16>(14) = 0;
    }
}

// ------------------------------------------------------------ sequences

namespace {
inline s16 seq16(const u8* s, int i) { return any_s16(s + 2 * i); }
}

void do_seq3(SEQ_INFO* s) {
    MMX_BE_CHECK("do_seq3(s)", s, sizeof(SEQ_INFO), "xxxxxx", kBeRead);
    const u8* d = s->seq;
    if (s->frame) {
        for (int k = 0; k < 7; ++k) s->v[k] = seq16(d, 8 * s->frame + 1 + k);
        if (s->time == seq16(d, 8 * s->frame + 8)) {
            ++s->frame;
        } else {
            s->frame = 0;
            ++s->time;
        }
        return;
    }
    for (int n = 0; n < 256; ++n) {
        s16 t = seq16(d, 8 * n);
        if (t == -1) {
            s->end = 1;
            return;
        }
        if (s->time == t) {
            for (int k = 0; k < 7; ++k) s->v[k] = seq16(d, 8 * n + 1 + k);
            if (s->time == seq16(d, 8 * n + 8)) {
                s->frame = static_cast<s16>(n + 1);
            } else {
                s->frame = 0;
                ++s->time;
            }
            return;
        }
        if (t > s->time) {
            s->frame = 0;
            ++s->time;
            return;
        }
    }
}

void do_seq2(SEQ_INFO* s) {
    MMX_BE_CHECK("do_seq2(s)", s, sizeof(SEQ_INFO), "xxxxxx", kBeRead);
    const u8* d = s->seq;
    ++s->time;
    for (int n = 0; n < 256; ++n) {
        s16 t = seq16(d, 8 * n);
        if (t == -1) break;
        if (s->time == t) {
            for (int k = 0; k < 7; ++k) s->v[k] = seq16(d, 8 * n + 1 + k);
            return;
        }
    }
    s16 prevT = -1, prev = -1;
    for (int n = 0; n < 256; ++n) {
        s16 t = seq16(d, 8 * n);
        if (t == -1) break;
        if (t < s->time && t > prevT) {
            prevT = t;
            prev = static_cast<s16>(n);
        }
    }
    if (prev < 0) return;
    s16 nextT = 10000, next = -1;
    for (int n = 0; n < 256; ++n) {
        s16 t = seq16(d, 8 * n);
        if (t == -1) break;
        if (t > s->time && t < nextT) {
            nextT = t;
            next = static_cast<s16>(n);
        }
    }
    if (next >= 0) {
        f32 k = ppc_fdivs(static_cast<f32>(s->time - prevT), static_cast<f32>(nextT - prevT));
        for (int c = 1; c <= 5; ++c) {
            s16 a = seq16(d, 8 * prev + 1 + c), b = seq16(d, 8 * next + 1 + c);
            // 0 < k < 1: the result stays in range, a plain cast matches fctiwz
            s->v[c] = static_cast<s16>(
                static_cast<s32>(ppc_fmadds(k, static_cast<f32>(b - a), static_cast<f32>(a))));
        }
    } else {
        for (int k = 0; k < 7; ++k) s->v[k] = seq16(d, 8 * prev + 1 + k);
        s->end = 1;
    }
}

void do_seq(SEQ_INFO* s) {
    MMX_BE_CHECK("do_seq(s)", s, sizeof(SEQ_INFO), "xxxxxx", kBeRead);
    const u8* d = s->seq;
    s->frame = static_cast<s16>(s->frame + 1);
    if (s->frame == seq16(d, 0)) {
        s16 step = seq16(d, 1);
        if (step) {
            s->seq += 16 * step;
            for (int k = 0; k < 6; ++k) s->v[k] = seq16(s->seq, 2 + k);
        } else {
            s->end = 1;
        }
        s->frame = 0;
    }
}

void set_seq3(u8* seq, SEQ_INFO* s) {
    MMX_BE_CHECK("set_seq3(s)", s, sizeof(SEQ_INFO), nullptr, kBeWrite);
    MMX_BE_CHECK("set_seq3(seq)", seq, 16, nullptr, kBeAnyOrder);
    s->seq = seq;
    s->time = 0;
    s->frame = 0;
    s->end = 0;
    for (int k = 0; k < 7; ++k) s->v[k] = seq16(seq, 1 + k);
}

void set_seq2(u8* seq, SEQ_INFO* s) {
    MMX_BE_CHECK("set_seq2(s)", s, sizeof(SEQ_INFO), nullptr, kBeWrite);
    MMX_BE_CHECK("set_seq2(seq)", seq, 16, nullptr, kBeAnyOrder);
    s->seq = seq;
    s->time = 0;
    s->end = 0;
    for (int k = 0; k < 7; ++k) s->v[k] = seq16(seq, 1 + k);
}

void set_seq(u8* seq, SEQ_INFO* s) {
    MMX_BE_CHECK("set_seq(s)", s, sizeof(SEQ_INFO), nullptr, kBeWrite);
    MMX_BE_CHECK("set_seq(seq)", seq, 16, nullptr, kBeAnyOrder);
    s->seq = seq;
    s->frame = 0;
    s->end = 0;
    for (int k = 0; k < 6; ++k) s->v[k] = seq16(seq, 2 + k);
}

// ---------------------------------------------------------------- misc

void set_bg3d_projection(f32 v) { g_bg3dProjection = v; }
void fog_disable() { g_lensFlare = 1; }
void lens_flare_on() { g_fxEnable = 0; }
void set_blur() {
    g_blur = 1;
    g_fxEnable = 0;
}

void set_anten(f32 v, s16 a2) {
    if (a2 < 0) {
        g_antenAlpha = 0;
        g_antenOn = 0;
        g_antenSet = 0;
    }
    g_antenOn = 1;
    g_antenSet = 1;
    g_antenValue = v;
    g_antenParam = a2;
    g_antenAlpha = static_cast<s16>(g_antenAlpha + 8);
    if (g_antenAlpha > 128) g_antenAlpha = 128;
}

void set_focus(s16 a1, f32 v) {
    g_focusOn = a1;
    g_focusSet = 1;
    g_focusValue = v;
    g_focusAlpha = static_cast<s16>(g_focusAlpha + 8);
    if (g_focusAlpha > 128) g_focusAlpha = 128;
}

void set_battle_shadow(VECTOR3D* eye, VECTOR3D* target) {
    Vec e, t;
    if (eye) {
        // pointers into the battle table in the DOL (big-endian)
        const auto ea = reinterpret_cast<std::uintptr_t>(eye), ta = reinterpret_cast<std::uintptr_t>(target);
        e = Vec{mem<f32>(ea), mem<f32>(ea + 4), mem<f32>(ea + 8)};
        t = Vec{mem<f32>(ta), mem<f32>(ta + 4), mem<f32>(ta + 8)};
    } else {
        e = Vec{0.0f, -12000.0f, 6000.0f};
        t = Vec{0.0f, 0.0f, 0.0f};
    }
    Vec up{gc<be_f32>(0x802AA7CC)[0], gc<be_f32>(0x802AA7CC)[1], gc<be_f32>(0x802AA7CC)[2]};
    C_MTXLookAt(g_battleShadow.m, &e, &up, &t);
    g_shadowMode = 0;
}

void set_shadow(f32 x, f32 y, f32 z, s16 rx, s16 ry, f32 scale) {
    g_shadowRx = rx;
    g_shadowPos = VECTOR3D{x, y, z};
    g_shadowRy = ry;
    g_shadowScale = scale;
    unit_matrix(&g_shadowCam);
    trans_matrix(0.0f, 0.0f, ppc_fmuls(ppc_fmuls(25.0f, -g_shadowDist), g_shadowScale), &g_shadowCam);
    rot_x_matrix(g_shadowRx, &g_shadowCam);
    rot_y_matrix(g_shadowRy, &g_shadowCam);
    trans_matrix(g_shadowPos.x, g_shadowPos.y, g_shadowPos.z, &g_shadowCam);
    make_view_matrix(&g_shadowCam, &g_shadowView);
    g_shadowMode = 1;
}

void set_win_camera(MATRIX* m, f32 persp) {
    MMX_BE_CHECK("set_win_camera(m)", m, 48, MMX_BE_MTX, kBeRead);
    make_view_matrix(m, &g_winView);
    g_winPersp = persp;
}

void set_camera(MATRIX* m, f32 persp) {
    MMX_BE_CHECK("set_camera(m)", m, 48, MMX_BE_MTX, kBeRead);
    VECTOR3D origin{gc<be_f32>(0x8024C4F0)[0], gc<be_f32>(0x8024C4F0)[1], gc<be_f32>(0x8024C4F0)[2]};
    g_camera = *m;
    if (g_shakeOn) {
        MATRIX r;
        unit_matrix(&r);
        rot_x_matrix(g_shakeRx, &r);
        rot_y_matrix(g_shakeRy, &r);
        mul_matrix(&g_camera, &r, &g_camera);
        g_shakeOn = 0;
        g_shakeRx = static_cast<s16>(-g_shakeRx);
        g_shakeRy = static_cast<s16>(-g_shakeRy);
    }
    make_view_matrix(&g_camera, &g_view);
    rot_trans_vect(&origin, &g_camPos, &g_camera);
    g_persp = persp;
}

void shake_camera(s16 index) {
    if (g_shakeIndex != index) {
        g_shakeIndex = index;
        const be_s16* s = gc<be_s16>(0x802AA7A8) + 2 * index;
        g_shakeRx = s[0];
        g_shakeRy = s[1];
    }
    g_shakeOn = 1;
}

void init_sub() {
    unit_matrix(&g_camera);
    make_view_matrix(&g_camera, &g_view);
    g_camPos = VECTOR3D{0.0f, 0.0f, 0.0f};
    g_persp = 512.0f;
    g_shakeOn = 0;
    g_shakeIndex = -1;
    unit_matrix(&g_shadowCam);
    make_view_matrix(&g_shadowCam, &g_shadowView);
    g_shadowPos = VECTOR3D{0.0f, 0.0f, 0.0f};
    g_shadowRx = -16384;
    g_shadowRy = 0;
    g_shadowDist = 1024.0f;
    g_focusOn = g_focusSet = 0;
    g_focusValue = 0.0f;
    g_focusAlpha = 0;
    g_antenOn = g_antenSet = 0;
    g_antenValue = 0.0f;
    g_antenParam = 0;
    g_antenAlpha = 0;
    g_glare = 0;
    g_blur = 0;
    g_fxEnable = 1;
    g_debugFont = 0;
    g_shadowMode = 1;
    g_fogEnable = 1;
    g_bg3dProjection = 0.75f;
    g_toonLight = VECTOR3D{465000.0f, 350000.0f, 45000.0f};
    g_toonLightWorld = 0;
    g_lensFlare = 0;
}


// Accessors for the effect helpers implemented in mdlware_fx.cpp.
f32 anten_value() { return g_antenValue; }
s16 anten_param() { return g_antenParam; }
s16 anten_alpha() { return g_antenAlpha; }
s16 focus_mode() { return g_focusOn; }
f32 focus_value() { return g_focusValue; }
s16 focus_alpha() { return g_focusAlpha; }
