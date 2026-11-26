// Mdlware.o: environment-mapped models (mdl2), projected light + reflection
// on skinned models, 3D sprites, sprite strings, screen effects and data
// table accessors.
#include "game/mdlware.h"

#include "game/be_check.h"
#include "game/game.h"

#include <cstdlib>

void apply_material(const u8* m, s16 texIndexOverride);
void eob_skin_public(const EobEntry* e, const MATRIX* bones, VECTOR3D* pos, VECTOR3D* nrm);
f32 anten_value();
s16 anten_param();
s16 anten_alpha();
s16 focus_mode();
f32 focus_value();
s16 focus_alpha();

namespace {
inline u64 mat_tex(const u8* m) { return fd64(m, 0); }
inline u32 mat_flags(const u8* m) { return fd32(m, 8); }
inline u16 mat_first(const u8* m) { return fd16(m, 12); }
inline u16 mat_count(const u8* m) { return fd16(m, 14); }
inline bool mat_alpha_test(const u8* m) { return (fd32(m, 4) & 0xFF) == 0x5F; }
inline s32 layer_state(u32 table, u32 layer) { return gc<be_s32>(table)[layer]; }
inline VECTOR3D dol_vec(u32 a) { return VECTOR3D{gc<be_f32>(a)[0], gc<be_f32>(a)[1], gc<be_f32>(a)[2]}; }

s16 find_mdl(u64 id) {
    s16 i = 0;
    while (g_mdl[i].id != id && i != 159) ++i;
    return i;
}

void inv_transpose_sphere(const MATRIX& src, u32 texmtx) {
    MATRIX n = src;
    PSMTXInverse(n.m, n.m);
    PSMTXTranspose(n.m, n.m);
    MATRIX s;
    unit_matrix(&s);
    scale_matrix(0.5f, -0.5f, 0.0f, &s);
    trans_matrix(0.5f, 0.5f, 1.0f, &s);
    mul_matrix(&s, &n, &n);
    GXLoadTexMtxImm(n.m, texmtx, GX_MTX3x4);
}
}  // namespace

// -------------------------------------------------- light + cube on eob

void draw_eob_light_cube(cmd_st* c) {
    set_render_state(4);
    set_render_state(7);
    set_render_state(12);
    GXSetChanCtrl(4, 0, 0, 0, 0, 2, 2);
    GXSetChanAmbColor(4, GXColor{0, 0, 0, 0});
    set_material(c->at<u32>(24), -1);
    const u8* extra = c->at<u8*>(36);
    u32 grey = extra[3];
    set_material((grey << 24) | (grey << 16) | (grey << 8) | 0xFF, 0);
    MATRIX mv;
    mul_matrix(&g_view, c->at<MATRIX*>(16), &mv);
    set_matrix(&mv);
    f32 ts = ppc_fadds(0.5f, ppc_fdivs(static_cast<f32>(static_cast<s8>(extra[1])), 640.0f));
    f32 tt = ppc_fadds(0.5f, ppc_fdivs(static_cast<f32>(static_cast<s8>(extra[2])), 480.0f));
    MATRIX proj, view, tmp;
    if (gx_ws_on()) {
        // (port, native widescreen: the frame copy holds the wider view, gx.h)
        const f32 w = gx_ws_width(), x = ppc_fmuls(80.0f, w / 640.0f);
        ts = ppc_fadds(0.5f, ppc_fdivs(static_cast<f32>(static_cast<s8>(extra[1])), w));
        C_MTXLightFrustum(proj.m, -60.0f, 60.0f, -x, x, ppc_fmuls(g_persp, 0.25f), 0.5f, 0.5f, ts, tt);
    } else {
        C_MTXLightFrustum(proj.m, -60.0f, 60.0f, -80.0f, 80.0f, ppc_fmuls(g_persp, 0.25f), 0.5f, 0.5f, ts, tt);
    }
    make_view_matrix(&g_camera, &view);
    mul_matrix(&proj, &view, &tmp);
    mul_matrix(&tmp, c->at<MATRIX*>(16), &proj);
    GXLoadTexMtxImm(proj.m, GX_TEXMTX0, GX_MTX3x4);
    inv_transpose_sphere(*c->at<MATRIX*>(16), GX_TEXMTX0 + 3);
    GXSetTexCoordGen2(1, GX_MTX3x4, 1, GX_TEXMTX0 + 3, 0, GX_PTIDENTITY);
    GXSetNumTexGens(2);
    GXSetNumTevStages(2);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetTexCoordGen2(0, GX_MTX3x4, 0, GX_TEXMTX0, 0, GX_PTIDENTITY);
    GXSetTevOrder(1, 1, 1, 0xFF);
    GXSetTevColorIn(1, 0, 8, 2, 15);
    GXSetTevColorOp(1, 0, 0, 0, 1, 0);
    set_current_texture(123456789, 0);
    set_current_texture2(name2id("spher"), 0, 1);
    s16 i = 0;
    while (g_eob[i].id != c->at<u64>(8) && i != 95) ++i;
    EobEntry& e = g_eob[i];
    auto* pos = static_cast<VECTOR3D*>(alloc_coord_buf(12 * e.vtxCount));
    auto* nrm = static_cast<VECTOR3D*>(alloc_coord_buf(12 * e.vtxCount));
    eob_skin_public(&e, c->at<MATRIX*>(20), pos, nrm);
    set_vertex_array(pos, nrm, nullptr, reinterpret_cast<VECTOR2D*>(e.uv));
    for (u32 layer = 0; layer < 8; ++layer) {
        const u8* mat = e.mats;
        for (s32 k = 0; k < e.matCount; ++k, mat += 16) {
            if ((mat_flags(mat) & 0xF) != layer) continue;
            s32 blend = c->at<s32>(28);
            set_render_state(blend == 17 ? layer_state(0x802AF1CC, layer) : blend);
            set_render_state(mat_alpha_test(mat) ? 2 : 1);
            draw_poly(e.polys + 12 * mat_first(mat), 2, mat_count(mat));
        }
    }
    set_render_state(11);
    set_render_state(10);
    set_texel_offset(0.1f, 0.1f);
    set_texel_offset(0.0f, 0.0f);
    set_render_state(14);
}

// ----------------------------------------------------------------- mdl2

// Projects the vertices of model `src` to the screen and uses them as the
// texture coordinates of model `dst` textured with the frame copy
// (refraction of the sea surface).
void mdl2mdl(u64 src, u64 dst) {
    MdlEntry& a = g_mdl[find_mdl(src)];
    MdlEntry& b = g_mdl[find_mdl(dst)];
    f32 proj[7], vp[6];
    for (s32 j = 0; j < b.w28; ++j) {
        const u8* p = a.pos + 12 * j;
        GXGetProjectionv(proj);
        GXGetViewportv(vp);
        f32 sx, sy, sz;
        GXProject(rdf32(p), rdf32(p + 4), rdf32(p + 8), g_view.m, proj, vp, &sx, &sy, &sz);
        f32 width = 640.0f;
        if (gx_ws_on()) {
            // (port, native widescreen: the frame copy holds the wider view; the game's x is a centred
            // one, gx.h)
            sx = ppc_fadds(sx, gx_ws_off());
            width = gx_ws_width();
        }
        if (sx < 0.0f) sx = 0.0f;
        if (sy < 0.0f) sy = 0.0f;
        if (sx > width) sx = width;
        if (sy > 448.0f) sy = 448.0f;
        f32 u = ppc_fdivs(sx, width), v = ppc_fdivs(sy, 448.0f);
        if (u < 0.0f) u = ppc_fmuls(u, -1.0f);
        if (v < 0.0f) v = ppc_fmuls(v, -1.0f);
        if (u > 1.0f) u = ppc_fmuls(u, -1.0f);
        if (v > 1.0f) v = ppc_fmuls(v, -1.0f);
        wrf32(b.uv + 8 * j, u);
        wrf32(b.uv + 8 * j + 4, v);
    }
    for (s32 k = 0; k < b.matCount; ++k) {
        wr32(b.mats + 16 * k, 0);
        wr32(b.mats + 16 * k + 4, 123456789);
    }
    for (s32 t = 0; t < b.w36; ++t) {
        u8* tri = b.polys + 18 * t;
        wr16(tri + 4, fd16(tri, 0));
        wr16(tri + 10, fd16(tri, 6));
        wr16(tri + 16, fd16(tri, 12));
    }
}

void draw_mdl2(cmd_st* c) {
    set_render_state(c->at<s32>(24));
    set_render_state(10);
    set_render_state(12);
    MATRIX mv;
    if (c->at<s32>(28) >= 0) {
        mul_matrix(&g_view, c->at<MATRIX*>(16), &mv);
    } else {
        c->at<s32>(28) = -c->at<s32>(28);
        mul_matrix(&g_winView, c->at<MATRIX*>(16), &mv);
    }
    set_render_state(c->at<s32>(28));
    if (c->at<s32>(32) >= 0) {
        set_render_state(7);
    } else {
        set_render_state(9);
        c->at<s32>(32) = 0;
    }
    set_matrix(&mv);
    if (c->at<u64>(8) == name2id("sea2")) mdl2mdl(name2id("sea"), name2id("sea2"));
    s16 i = find_mdl(c->at<u64>(8));
    if (i == 159) return;
    MdlEntry& e = g_mdl[i];
    VECTOR3D* nrm = nullptr;
    s32 type = 0;
    u32* colors = reinterpret_cast<u32*>(e.color);
    s32 mode = c->at<s32>(32);
    if (mode == 1) {  // animated water reflection
        set_texel_offset(0.0f, 0.0f);
        type = 1;
        nrm = reinterpret_cast<VECTOR3D*>(e.pos + 12 * e.w28);
        f32 wx = ppc_fsubs(static_cast<f32>(static_cast<s32>(g_camPos.x) % 30000), 15000.0f);
        f32 wz = ppc_fsubs(static_cast<f32>(static_cast<s32>(g_camPos.z) % 30000), 15000.0f);
        get_sqrt(ppc_fmadds(wx, wx, ppc_fmuls(wz, wz)));
        s32 angle = get_atan2(wx, wz);
        MATRIX m;
        unit_matrix(&m);
        rot_y_matrix(static_cast<s16>(angle), &m);
        mul_matrix(&m, &g_view, &m);
        inv_transpose_sphere(m, GX_TEXMTX0);
        GXSetTexCoordGen2(0, GX_MTX3x4, 1, GX_TEXMTX0, 0, GX_PTIDENTITY);
    } else if (mode == 2) {  // environment map
        set_texel_offset(0.0f, 0.0f);
        type = 1;
        nrm = reinterpret_cast<VECTOR3D*>(e.pos + 12 * e.w28);
        inv_transpose_sphere(mv, GX_TEXMTX0);
        GXSetTexCoordGen2(0, GX_MTX3x4, 1, GX_TEXMTX0, 0, GX_PTIDENTITY);
    }
    if (c->at<s32>(20) != -1) {  // tint vertex colors
        u32 tint = c->at<u32>(20);
        f32 tr = ppc_fmuls(255.0f, ppc_fdivs(static_cast<f32>(tint >> 24), 255.0f));
        f32 tg = ppc_fmuls(255.0f, ppc_fdivs(static_cast<f32>((tint >> 16) & 0xFF), 255.0f));
        f32 tb = ppc_fmuls(255.0f, ppc_fdivs(static_cast<f32>((tint >> 8) & 0xFF), 255.0f));
        f32 ta = ppc_fmuls(255.0f, ppc_fdivs(static_cast<f32>(tint & 0xFF), 255.0f));
        auto* out = static_cast<u32*>(alloc_color_buf(4 * e.w30));
        for (s32 k = 0; k < e.w30; ++k) {
            u32 v = fd32(e.color, 4 * k);
            u32 r = static_cast<u32>(static_cast<s32>(ppc_fmuls(tr, ppc_fdivs(static_cast<f32>(v >> 24), 255.0f))));
            u32 g_ = static_cast<u32>(static_cast<s32>(ppc_fmuls(tg, ppc_fdivs(static_cast<f32>((v >> 16) & 0xFF), 255.0f))));
            u32 b = static_cast<u32>(static_cast<s32>(ppc_fmuls(tb, ppc_fdivs(static_cast<f32>((v >> 8) & 0xFF), 255.0f))));
            u32 a = static_cast<u32>(static_cast<s32>(ppc_fmuls(ta, ppc_fdivs(static_cast<f32>(v & 0xFF), 255.0f))));
            out[k] = (a & 0xFF) | ((b << 8) & 0xFF00) | (r << 24) | ((g_ << 16) & 0xFF0000);
        }
        colors = out;
    }
    set_vertex_array(reinterpret_cast<VECTOR3D*>(e.pos), nrm, colors, reinterpret_cast<VECTOR2D*>(e.uv));
    const u8* mat = e.mats;
    for (s32 k = 0; k < e.matCount; ++k, mat += 16) {
        set_render_state(mat_alpha_test(mat) ? 2 : 1);
        set_texel_offset(c->at<f32>(36), c->at<f32>(40));
        set_current_texture(mat_tex(mat), c->at<s16>(44));
        draw_poly(e.polys + 18 * mat_first(mat), type, static_cast<s16>(mat_count(mat)));
    }
    if (c->at<s32>(32)) {
        set_texel_offset(0.1f, 0.1f);
        set_texel_offset(0.0f, 0.0f);
    }
}

void draw_mdl2_billboard(cmd_st* c) {
    VECTOR3D origin = dol_vec(0x8024C4FC), p, cam;
    MATRIX* m = c->at<MATRIX*>(16);
    rot_trans_vect(&origin, &p, m);
    rot_trans_vect(&origin, &cam, &g_camera);
    if (c->at<s32>(28) >= 0) {
        MATRIX r = *m;
        r.m[0][3] = 0.0f;
        r.m[1][3] = 0.0f;
        r.m[2][3] = 0.0f;
        MATRIX o = g_camera;
        mul_matrix(&o, &r, &o);
        trans_matrix(ppc_fsubs(p.x, cam.x), ppc_fsubs(p.y, cam.y), ppc_fsubs(p.z, cam.z), &o);
        *m = o;
    } else {
        m->m[0][3] = p.x;
        m->m[1][3] = p.y;
        m->m[2][3] = p.z;
    }
    draw_mdl2(c);
}

// ------------------------------------------------------------ 3d sprites

namespace {
// 3D sprite pattern (40 bytes, main.dol 0x802A9458).
struct Sprite3dPattern {
    be_u64 tex;          // +0
    be_s16 texW, texH;   // +8 +10
    be_s16 cellsX, cellsY;  // +12 +14
    be_f32 w, h;         // +16 +20
    be_s32 quartered;    // +24 four mirrored quads
    be_s32 blend;        // +28
    be_u32 frames;       // +32 {u16 u, u16 v, s16 w, s16 h} per frame
    u32 pad;
};
static_assert(sizeof(Sprite3dPattern) == 40);
inline const Sprite3dPattern& sprite3d(s16 i) { return gc<Sprite3dPattern>(0x802A9458)[i]; }

void rot2(f32 x, f32 y, s16 r, f32* ox, f32* oy) {
    // Inlined in the originals: x' = fmsubs(x, cos, y*sin), y' = fmadds(x, sin, y*cos)
    *ox = ppc_fmsubs(x, get_cos(r), ppc_fmuls(y, get_sin(r)));
    *oy = ppc_fmadds(x, get_sin(r), ppc_fmuls(y, get_cos(r)));
}

void draw_sprite3d2(cmd_st* c) {
    const Sprite3dPattern& p = sprite3d(c->at<s16>(26));
    set_render_state(2);
    set_render_state(4);
    set_render_state(7);
    set_render_state(10);
    set_render_state(12);
    s32 blend = p.blend;
    if (blend > 100) blend -= 100;
    set_render_state(blend);
    f32 dy = ppc_fsubs(c->at<f32>(12), g_camPos.y);
    f32 dx = ppc_fsubs(c->at<f32>(8), g_camPos.x);
    f32 dz = ppc_fsubs(c->at<f32>(16), g_camPos.z);
    f32 d = get_sqrt(ppc_fmadds(dz, dz, ppc_fmadds(dx, dx, ppc_fmuls(dy, dy))));
    s16 off = c->at<s16>(20);
    f32 w = ppc_fmuls(p.w, c->at<f32>(32));
    f32 h = ppc_fmuls(p.h, c->at<f32>(36));
    if (off) {
        f32 k = ppc_fdivs(ppc_fadds(d, static_cast<f32>(off)), d);
        dx = ppc_fmuls(dx, k);
        dy = ppc_fmuls(dy, k);
        dz = ppc_fmuls(dz, k);
    } else if (w < 0.0f) {
        w = ppc_fmuls(w, -1.0f);
    } else {
        f32 k = ppc_fdivs(ppc_fsubs(d, w), d);
        dx = ppc_fmuls(dx, k);
        dy = ppc_fmuls(dy, k);
        dz = ppc_fmuls(dz, k);
    }
    MATRIX m = g_camera;
    trans_matrix(dx, dy, dz, &m);
    mul_matrix(&g_view, &m, &m);
    set_matrix(&m);
    f32 u0, v0, du, dv;
    s16 frame = c->at<s16>(28);
    if (u32 frames = p.frames) {
        const u8* f = ptr<u8>(frames) + 8 * frame;
        u0 = ppc_fdivs(static_cast<f32>(rd16(f)), static_cast<f32>(p.texW));
        v0 = ppc_fdivs(static_cast<f32>(rd16(f + 2)), static_cast<f32>(p.texH));
        du = ppc_fdivs(static_cast<f32>(rds16(f + 4)), static_cast<f32>(p.texW));
        dv = ppc_fdivs(static_cast<f32>(rds16(f + 6)), static_cast<f32>(p.texH));
    } else {
        du = ppc_fdivs(1.0f, static_cast<f32>(p.cellsX));
        dv = ppc_fdivs(1.0f, static_cast<f32>(p.cellsY));
        u0 = ppc_fmuls(du, static_cast<f32>(frame % p.cellsX));
        v0 = ppc_fmuls(dv, static_cast<f32>(frame / p.cellsX));
    }
    u32 color = c->at<u32>(40);
    s16 r = c->at<s16>(22);
    POLY_DIRECT v[16];
    auto corner = [&](f32 x, f32 y, f32* ox, f32* oy) {
        if (r)
            rot2(x, y, r, ox, oy);
        else {
            *ox = x;
            *oy = y;
        }
    };
    if (p.quartered) {
        // Four quads meeting in the center; each maps the whole cell.
        // The insets are double fadd/fsub with double constants, then frsp.
        f32 ua = static_cast<f32>(static_cast<f64>(u0) + 0.004), va = static_cast<f32>(static_cast<f64>(v0) + 0.004);
        const f32 dw = static_cast<f32>(static_cast<f64>(du) - 0.008), dh = static_cast<f32>(static_cast<f64>(dv) - 0.008);
        f32 ub = ppc_fadds(ua, dw), vb = ppc_fadds(va, dh);
        f32 x[9], y[9];
        corner(-w, -h, &x[0], &y[0]);
        corner(w, -h, &x[2], &y[2]);
        corner(-w, h, &x[6], &y[6]);
        corner(w, h, &x[8], &y[8]);
        x[1] = ppc_fmuls(ppc_fadds(x[0], x[2]), 0.5f);
        y[1] = ppc_fmuls(ppc_fadds(y[0], y[2]), 0.5f);
        x[3] = ppc_fmuls(ppc_fadds(x[0], x[6]), 0.5f);
        y[3] = ppc_fmuls(ppc_fadds(y[0], y[6]), 0.5f);
        x[5] = ppc_fmuls(ppc_fadds(x[2], x[8]), 0.5f);
        y[5] = ppc_fmuls(ppc_fadds(y[2], y[8]), 0.5f);
        x[7] = ppc_fmuls(ppc_fadds(x[6], x[8]), 0.5f);
        y[7] = ppc_fmuls(ppc_fadds(y[6], y[8]), 0.5f);
        x[4] = 0.0f;
        y[4] = 0.0f;
        if (!r) {
            x[1] = 0.0f;
            y[1] = -h;
            x[3] = -w;
            y[3] = 0.0f;
            x[5] = w;
            y[5] = 0.0f;
            x[7] = 0.0f;
            y[7] = h;
        }
        // quad order (strip corners): TL quad, TR quad (mirrored in u), BL, BR
        const int quads[4][4] = {{0, 1, 3, 4}, {1, 2, 4, 5}, {3, 4, 6, 7}, {4, 5, 7, 8}};
        const f32 us[4][4] = {{ua, ub, ua, ub}, {ub, ua, ub, ua}, {ua, ub, ua, ub}, {ub, ua, ub, ua}};
        const f32 vs[4][4] = {{va, va, vb, vb}, {va, va, vb, vb}, {vb, vb, va, va}, {vb, vb, va, va}};
        for (int q = 0; q < 4; ++q)
            for (int k = 0; k < 4; ++k) v[q * 4 + k] = {x[quads[q][k]], y[quads[q][k]], 0.0f, color, us[q][k], vs[q][k]};
        set_current_texture(p.tex, 0);
        set_texel_offset(0.0f, 0.0f);
        draw_poly(v, 4, 4);
        return;
    }
    f32 ua = static_cast<f32>(static_cast<f64>(u0) + 0.002), va = static_cast<f32>(static_cast<f64>(v0) + 0.002);
    const f32 dw = static_cast<f32>(static_cast<f64>(du) - 0.004), dh = static_cast<f32>(static_cast<f64>(dv) - 0.004);
    f32 ub = ppc_fadds(ua, dw), vb = ppc_fadds(va, dh);
    f32 x0, y0, x1, y1, x2, y2, x3, y3;
    corner(-w, -h, &x0, &y0);
    corner(w, -h, &x1, &y1);
    corner(-w, h, &x2, &y2);
    corner(w, h, &x3, &y3);
    v[0] = {x0, y0, 0.0f, color, ua, va};
    v[1] = {x1, y1, 0.0f, color, ub, va};
    v[2] = {x2, y2, 0.0f, color, ua, vb};
    v[3] = {x3, y3, 0.0f, color, ub, vb};
    set_current_texture(p.tex, 0);
    set_texel_offset(0.0f, 0.0f);
    draw_poly(v, 4, 1);
}
}  // namespace

void disp_sprite3d2(f32 x, f32 y, f32 z, s16 offset, s16 rot, s16 pattern, s16 frame, f32 sx, f32 sy, u32 color) {
    cmd_st* c = alloc_cmd();
    c->func = draw_sprite3d2;
    c->at<f32>(8) = x;
    c->at<f32>(12) = y;
    c->at<f32>(16) = z;
    c->at<s16>(20) = offset;
    c->at<s16>(22) = rot;
    c->at<s16>(26) = pattern;
    c->at<s16>(28) = frame;
    c->at<f32>(32) = sx;
    c->at<f32>(36) = sy;
    c->at<u32>(40) = color;
    s32 blend = sprite3d(pattern).blend;
    if (blend > 100)
        entry_cmd(c, 16);
    else
        entry_cmd(c, blend == 17 ? 22 : 19);
}

namespace {
// Texture cell of the simple 3D sprites (24 bytes, main.dol 0x802BDCC0).
struct Sprite3dCell {
    be_u64 tex;           // +0
    be_u16 u, v;          // +8 +10 top left texel
    be_s16 w, h;          // +12 +14
    be_s16 texW, texH;    // +16 +18
    u32 pad;
};
static_assert(sizeof(Sprite3dCell) == 24);

// A camera-facing quad: square, or twice as tall when rotated.
void draw_sprite3d(cmd_st* c) {
    set_render_state(2);
    set_render_state(3);
    set_render_state(10);
    set_render_state(12);
    set_render_state(c->at<s32>(32));
    if (c->at<s16>(24) == 2)
        set_render_state(c->at<u32>(28) == 0x197B31FFu ? 6 : 9);
    else
        set_render_state(7);
    f32 dy = ppc_fsubs(c->at<f32>(12), g_camPos.y);
    f32 dx = ppc_fsubs(c->at<f32>(8), g_camPos.x);
    f32 dz = ppc_fsubs(c->at<f32>(16), g_camPos.z);
    f32 d = get_sqrt(ppc_fmadds(dz, dz, ppc_fmadds(dx, dx, ppc_fmuls(dy, dy))));
    f32 size = c->at<f32>(20);
    if (size < 0.0f) {
        size = ppc_fmuls(size, -1.0f);
    } else {
        f32 k = ppc_fdivs(ppc_fsubs(d, c->at<f32>(20)), d);
        dx = ppc_fmuls(dx, k);
        dy = ppc_fmuls(dy, k);
        dz = ppc_fmuls(dz, k);
    }
    MATRIX m = g_camera;
    trans_matrix(dx, dy, dz, &m);
    mul_matrix(&g_view, &m, &m);
    set_matrix(&m);
    const Sprite3dCell& cell = gc<Sprite3dCell>(0x802BDCC0)[c->at<s16>(24)];
    const f32 texW = static_cast<f32>(cell.texW), texH = static_cast<f32>(cell.texH);
    const f32 u0 = ppc_fdivs(static_cast<f32>(cell.u), texW), v0 = ppc_fdivs(static_cast<f32>(cell.v), texH);
    const f32 u1 = ppc_fdivs(static_cast<f32>(cell.u + cell.w - 1), texW);
    const f32 v1 = ppc_fdivs(static_cast<f32>(cell.v + cell.h - 1), texH);
    const u32 color = c->at<u32>(28);
    POLY_DIRECT v[4];
    if (s16 r = c->at<s16>(26)) {
        f32 x[4], y[4];
        const f32 top = ppc_fmuls(-2.0f, size), bottom = ppc_fmuls(2.0f, size);
        rot2(-size, top, r, &x[0], &y[0]);
        rot2(size, top, r, &x[1], &y[1]);
        rot2(-size, bottom, r, &x[2], &y[2]);
        rot2(size, bottom, r, &x[3], &y[3]);
        v[0] = {x[0], y[0], 0.0f, color, u0, v0};
        v[1] = {x[1], y[1], 0.0f, color, u1, v0};
        v[2] = {x[2], y[2], 0.0f, color, u0, v1};
        v[3] = {x[3], y[3], 0.0f, color, u1, v1};
    } else {
        v[0] = {-size, -size, 0.0f, color, u0, v0};
        v[1] = {size, -size, 0.0f, color, u1, v0};
        v[2] = {-size, size, 0.0f, color, u0, v1};
        v[3] = {size, size, 0.0f, color, u1, v1};
    }
    set_current_texture(cell.tex, 0);
    set_texel_offset(0.0f, 0.0f);
    draw_poly(v, 4, 1);
}
}  // namespace

void disp_sprite3d(f32 x, f32 y, f32 z, s16 rot, f32 size, s16 cell, u32 color, s32 blend) {
    cmd_st* c = alloc_cmd();
    c->func = draw_sprite3d;
    c->at<f32>(8) = x;
    c->at<f32>(12) = y;
    c->at<f32>(16) = z;
    c->at<s16>(26) = rot;
    c->at<f32>(20) = size;
    c->at<s16>(24) = cell;
    c->at<u32>(28) = color;
    c->at<s32>(32) = blend;
    if (cell == 2)
        entry_cmd(c, 16);
    else if (blend == 25 || blend == 17)
        entry_cmd(c, 22);
    else
        entry_cmd(c, size < 10000.0f ? 19 : 16);
}

// --------------------------------------------------------- sprite strings

struct SPPAT2_TBL;

void draw_sprite_fn(cmd_st* c);

static void draw_sprite2(cmd_st* c) {
    const u8* t = c->at<u8*>(36);
    for (; static_cast<s8>(t[0]) != -1; t += 8) {
        s32 ny = static_cast<s8>(t[0]) ? static_cast<s8>(t[0]) : 1;
        s32 nx = t[1] ? static_cast<s8>(t[1]) : 1;
        s16 pattern = rds16(t + 6);
        const u8* pat = gc<u8>(0x802B7CC0) + 24 * pattern;
        f32 y = ppc_fadds(static_cast<f32>(c->at<s16>(30)), static_cast<f32>(rds16(t + 4)));
        for (s32 j = 0; j < ny; ++j) {
            f32 x = ppc_fadds(static_cast<f32>(c->at<s16>(28)), static_cast<f32>(rds16(t + 2)));
            for (s32 i = 0; i < nx; ++i) {
                c->at<s16>(8) = static_cast<s16>(static_cast<s32>(x));
                c->at<s16>(10) = static_cast<s16>(static_cast<s32>(y));
                c->at<s16>(12) = pattern;
                c->at<s16>(14) = c->at<s16>(42);
                c->at<u32>(16) = c->at<u32>(32);
                c->at<s32>(20) = c->at<s16>(40);
                c->at<void*>(24) = nullptr;
                draw_sprite_fn(c);
                x = ppc_fadds(x, static_cast<f32>(rds16(pat + 12)));
            }
            y = ppc_fadds(y, static_cast<f32>(rds16(pat + 14)));
        }
    }
}

void disp_sprite2(s16 x, s16 y, SPPAT2_TBL* tbl, u32 color, s32 blend, s16 prio) {
    MMX_BE_CHECK("disp_sprite2(tbl)", tbl, 8, nullptr, kBeExpected);
    cmd_st* c = alloc_cmd();
    c->func = draw_sprite2;
    c->at<s16>(28) = x;
    c->at<s16>(30) = y;
    c->at<SPPAT2_TBL*>(36) = tbl;
    c->at<u32>(32) = color;
    c->at<s16>(40) = static_cast<s16>(blend);
    if (prio >= 0) {
        c->at<s16>(42) = static_cast<s16>(prio >> 8);
        entry_cmd(c, static_cast<u8>(prio));
    } else {
        entry_cmd(c, 31);
        c->at<s16>(42) = 0;
    }
}

// --------------------------------------------------------- screen effects

void do_glare() {
    set_render_state(1);
    set_render_state(3);
    set_render_state(20);
    set_render_state(10);
    set_render_state(12);
    set_render_state(6);
    for (int i = 0; i < 8; ++i) {
        f32 ox = gc<be_f32>(0x802AA7F8)[2 * i], oy = gc<be_f32>(0x802AA7F8)[2 * i + 1];
        const f32 rx = ppc_fadds(640.0f, ox), by = ppc_fadds(448.0f, oy);
        POLY_DIRECT v[4] = {{ox, oy, 0, 0x101010FFu, 0, 0},
                            {rx, oy, 0, 0x101010FFu, 1, 0},
                            {ox, by, 0, 0x101010FFu, 0, 1},
                            {rx, by, 0, 0x101010FFu, 1, 1}};
        set_current_texture(123456789, 0);
        set_texel_offset(0.0f, 0.0f);
        draw_poly(v, 4, 1);
    }
}

void do_focus() {
    u32 color = static_cast<u32>(focus_alpha()) | 0xFFFFFF00u;
    f32 n = ppc_fmuls(g_persp, 0.25f);
    f32 fv = focus_value();
    const f32 fn = ppc_fsubs(300000.0f, n);
    f32 depth =
        ppc_fadds(1.0f, ppc_fdivs(ppc_fsubs(ppc_fdivs(ppc_fmuls(fv, n), fn), ppc_fdivs(ppc_fmuls(300000.0f, n), fn)), fv));
    set_render_state(1);
    set_render_state(3);
    set_render_state(18);
    set_render_state(10);
    set_render_state(12);
    if (focus_mode() == 1)
        set_render_state(7);
    else if (focus_mode() == -1)
        set_render_state(8);
    f32 z = -depth;
    for (int i = 0; i < 4; ++i) {
        f32 ox = gc<be_f32>(0x802AA7D8)[2 * i], oy = gc<be_f32>(0x802AA7D8)[2 * i + 1];
        const f32 rx = ppc_fadds(640.0f, ox), by = ppc_fadds(448.0f, oy);
        POLY_DIRECT v[4] = {{ox, oy, z, color, 0, 0},
                            {rx, oy, z, color, 1, 0},
                            {ox, by, z, color, 0, 1},
                            {rx, by, z, color, 1, 1}};
        set_current_texture(123456789, 0);
        set_texel_offset(0.0f, 0.0f);
        draw_poly(v, 4, 1);
    }
}

// Transmission overlay of the cut scenes: darkens what lies beyond the
// anten distance and, for parameters 1-3, scrolls static noise over the
// left half, the right half or the whole screen.
void do_anten() {
    static f32 scroll = 0.0f, scroll2 = 0.0f;
    f32 n = ppc_fmuls(g_persp, 0.25f);
    f32 av = anten_value();
    const f32 fn = ppc_fsubs(300000.0f, n);
    f32 depth =
        ppc_fadds(1.0f, ppc_fdivs(ppc_fsubs(ppc_fdivs(ppc_fmuls(av, n), fn), ppc_fdivs(ppc_fmuls(300000.0f, n), fn)), av));
    f32 z = -depth;
    set_render_state(1);
    set_render_state(3);
    set_render_state(18);
    set_render_state(10);
    set_render_state(12);
    set_render_state(7);
    const u32 shade = static_cast<u32>(static_cast<s32>(anten_alpha()));
    POLY_DIRECT v[4] = {{0.0f, 0.0f, z, shade, 0.0f, 0.0f},
                        {640.0f, 0.0f, z, shade, 1.0f, 0.0f},
                        {0.0f, 448.0f, z, shade, 0.0f, 1.0f},
                        {640.0f, 448.0f, z, shade, 1.0f, 1.0f}};
    set_current_texture(name2id("white"), 0);
    set_texel_offset(0.0f, 0.0f);
    draw_poly(v, 4, 1);
    const s16 mode = anten_param();
    if (!mode) return;
    set_render_state(1);
    set_render_state(3);
    set_render_state(18);
    set_render_state(10);
    set_render_state(12);
    set_render_state(mode == 3 ? 6 : 8);
    const f32 x0 = mode == 2 ? 320.0f : 0.0f;
    const f32 x1 = ppc_fadds(x0, mode == 3 ? 640.0f : 320.0f);
    auto layer = [&](u32 color, f32 vOff, const char* tex) {
        const f32 vEnd = ppc_fadds(1.0f, vOff);
        v[0] = {x0, 0.0f, z, color, 0.0f, vOff};
        v[1] = {x1, 0.0f, z, color, 1.0f, vOff};
        v[2] = {x0, 448.0f, z, color, 0.0f, vEnd};
        v[3] = {x1, 448.0f, z, color, 1.0f, vEnd};
        set_current_texture(name2id(tex), 0);
        set_texel_offset(0.0f, 0.0f);
        draw_poly(v, 4, 1);
    };
    layer(mode == 3 ? 0xFFFFFF23u : 0xFFFFFF90u, scroll, "gnoise");
    scroll = ppc_fadds(scroll, 0.005f);
    if (scroll >= 1.0f) scroll = 0.0f;
    const u32 flicker = mode == 3 ? 4 * (game_rand() % 4) + 8 : 20 * (game_rand() % 4) + 64;
    layer(flicker | 0xFFFFFF00u, scroll2, "gnoise2");
    scroll2 = ppc_fadds(scroll2, 0.3f);
    if (scroll2 >= 2.0f) scroll2 = 0.0f;
}

// ------------------------------------------------------- data accessors

u8* get_enemy_dat(s32 index) { return index < g_enemyDatCount ? g_enemyDat + 880 * index : nullptr; }

u8* get_cam_info(s32 index) {
    if (index >= g_camInfoCount) index = 0;
    if (fds16(g_camInfo, 20 * index + 16) == -1) index = 0;
    return g_camInfo + 20 * index;
}


s32 get_enc_info(s32 index, ENC_INFO* out) {
    MMX_BE_CHECK("get_enc_info(out)", out, sizeof(ENC_INFO), nullptr, kBeWrite);
    if (index >= g_encCount) return 0;
    const u8* e = g_encTable + 16 * index;
    if (fds32(e, 8) == -1) return 0;
    out->back = (static_cast<u64>(fd32(e, 0)) << 32) | fd32(e, 4);
    out->data = g_encData + 16 * fds32(e, 8);
    return 1;
}

s32 get_enc_cnt() { return g_encCount; }

// Demo clip key lookup: the pattern pair around `frame` and the blend
// weight between them (weights are stored in 1/100 units).
f32 get_clp_pat(s16 clip, s16 frame, s16* p0, s16* q0, s16* r0, s16* p1, s16* q1, s16* r1, f32* t, f32* w) {
    if (g_checkBe) {
        void* caller = _ReturnAddress();
        for (s16* o : {p0, q0, r0, p1, q1, r1}) MMX_BE_CHECK_AT("get_clp_pat(s16 out)", o, 2, nullptr, kBeWrite, caller);
        MMX_BE_CHECK_AT("get_clp_pat(t)", t, 4, nullptr, kBeWrite, caller);
        MMX_BE_CHECK_AT("get_clp_pat(w)", w, 4, nullptr, kBeWrite, caller);
    }
    const u8* base = g_clp[clip];
    u32 count = fd16(base, 6);
    u32 i = 0;
    for (; i < count; ++i) {
        const u8* k = base + 16 * i;
        s32 f = fd16(k, 8);
        if (f == frame) {
            *p1 = *p0 = static_cast<s16>(fd32(k, 16));
            *q1 = *q0 = static_cast<s16>(fd32(k, 20));
            *r1 = *r0 = fds16(k, 10);
            *t = 1.0f;
            *w = ppc_fdivs(static_cast<f32>(fds32(k, 12)), 100.0f);
            return *w;
        }
        if (f > frame) {
            if (i) {
                *p0 = static_cast<s16>(fd32(base, 16 * i));
                *p1 = static_cast<s16>(fd32(k, 16));
                *q0 = static_cast<s16>(fd32(base, 16 * i + 4));
                *q1 = static_cast<s16>(fd32(k, 20));
                *r0 = fds16(base, 16 * i - 6);
                *r1 = fds16(k, 10);
                *t = ppc_fdivs(static_cast<f32>(f - frame), static_cast<f32>(f - fd16(base, 16 * i - 8)));
                s32 prevW = fds32(base, 16 * i - 4);
                *w = ppc_fdivs(ppc_fmadds(*t, static_cast<f32>(fds32(k, 12) - prevW), static_cast<f32>(prevW)), 100.0f);
            } else {
                *p1 = *p0 = static_cast<s16>(fd32(base, 16));
                *q1 = *q0 = static_cast<s16>(fd32(base, 20));
                *r1 = *r0 = fds16(base, 10);
                *t = 1.0f;
                *w = ppc_fdivs(static_cast<f32>(fds32(base, 12)), 100.0f);
            }
            return *w;
        }
    }
    *p1 = *p0 = static_cast<s16>(fd32(base, 16 * i));
    *q1 = *q0 = static_cast<s16>(fd32(base, 16 * i + 4));
    *r1 = *r0 = fds16(base, 16 * i - 6);
    *t = 1.0f;
    *w = ppc_fdivs(static_cast<f32>(fds32(base, 16 * i - 4)), 100.0f);
    return *w;
}

void init_clp() {}
