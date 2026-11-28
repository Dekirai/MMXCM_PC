// GX state machine and immediate-mode vertex assembly.
#include "platform/gx/gx_internal.h"
#include "platform/gx/gx_glyphs.h"

#include "common/log.h"
#include "game/be_check.h"

#include <cmath>
#include <vector>

namespace gxi {
State g;
}
using namespace gxi;

namespace {

// ---------------------------------------------------------------- vertices

struct Assembly {
    int primitive = 0;
    int format = 0;
    int remaining = 0;
    int active[GX_VA_MAX_ATTR] = {};
    int activeCount = 0;
    int cursor = 0;
    Vertex vertex{};
    std::vector<Vertex> batch;
} a;

void reset_vertex() {
    Vertex& v = a.vertex;
    v = Vertex{};
    v.nrm[2] = 1.0f;
    for (int c = 0; c < 2; ++c)
        for (int k = 0; k < 4; ++k) v.clr[c][k] = 1.0f;
    v.mtxIdx = static_cast<f32>(g.currentMtx);
}

template <typename T>
T read_value(const u8* p, bool bigEndian) {
    T value;
    if (bigEndian) {
        value = be<T>::load(p);
    } else {
        std::memcpy(&value, p, sizeof(T));
    }
    return value;
}

f32 read_component(const u8* p, int type, int frac, bool bigEndian) {
    f32 scale = 1.0f / static_cast<f32>(1u << frac);
    switch (type) {
    case GX_U8: return static_cast<f32>(*p) * scale;
    case GX_S8: return static_cast<f32>(static_cast<s8>(*p)) * scale;
    case GX_U16: return static_cast<f32>(read_value<u16>(p, bigEndian)) * scale;
    case GX_S16: return static_cast<f32>(read_value<s16>(p, bigEndian)) * scale;
    default: return read_value<f32>(p, bigEndian);
    }
}

int component_size(int type) {
    switch (type) {
    case GX_U8:
    case GX_S8: return 1;
    case GX_U16:
    case GX_S16: return 2;
    default: return 4;
    }
}

void unpack_color(u32 rgba, f32* out) {
    out[0] = static_cast<f32>((rgba >> 24) & 0xFF) / 255.0f;
    out[1] = static_cast<f32>((rgba >> 16) & 0xFF) / 255.0f;
    out[2] = static_cast<f32>((rgba >> 8) & 0xFF) / 255.0f;
    out[3] = static_cast<f32>(rgba & 0xFF) / 255.0f;
}

void read_color(const u8* p, int type, bool bigEndian, f32* out) {
    switch (type) {
    case GX_RGB565: {
        u16 v = read_value<u16>(p, bigEndian);
        out[0] = static_cast<f32>((v >> 11) & 31) / 31.0f;
        out[1] = static_cast<f32>((v >> 5) & 63) / 63.0f;
        out[2] = static_cast<f32>(v & 31) / 31.0f;
        out[3] = 1.0f;
        break;
    }
    case GX_RGB8:
        out[0] = p[0] / 255.0f;
        out[1] = p[1] / 255.0f;
        out[2] = p[2] / 255.0f;
        out[3] = 1.0f;
        break;
    case GX_RGBX8: {
        u32 v = read_value<u32>(p, bigEndian);
        unpack_color(v | 0xFF, out);
        break;
    }
    case GX_RGBA4: {
        u16 v = read_value<u16>(p, bigEndian);
        out[0] = static_cast<f32>((v >> 12) & 15) / 15.0f;
        out[1] = static_cast<f32>((v >> 8) & 15) / 15.0f;
        out[2] = static_cast<f32>((v >> 4) & 15) / 15.0f;
        out[3] = static_cast<f32>(v & 15) / 15.0f;
        break;
    }
    case GX_RGBA6: {
        u32 v = (static_cast<u32>(p[0]) << 16) | (static_cast<u32>(p[1]) << 8) | p[2];
        out[0] = static_cast<f32>((v >> 18) & 63) / 63.0f;
        out[1] = static_cast<f32>((v >> 12) & 63) / 63.0f;
        out[2] = static_cast<f32>((v >> 6) & 63) / 63.0f;
        out[3] = static_cast<f32>(v & 63) / 63.0f;
        break;
    }
    default: unpack_color(read_value<u32>(p, bigEndian), out); break;
    }
}

int color_size(int type) {
    switch (type) {
    case GX_RGB565:
    case GX_RGBA4: return 2;
    case GX_RGB8:
    case GX_RGBA6: return 3;
    default: return 4;
    }
}

// Reads attribute `attr` of element `index` from its array into the vertex.
void fetch_indexed(int attr, u32 index) {
    const ArrayDesc& arr = g.arrays[attr];
    if (!arr.base) {
        log_once("GX: indexed attribute %d without array", attr);
        return;
    }
    const VtxAttrFmt& f = g.vat[a.format][attr];
    const u8* p = arr.base + static_cast<size_t>(index) * arr.stride;
    Vertex& v = a.vertex;
    if (attr == GX_VA_POS) {
        int n = f.cnt == GX_POS_XY ? 2 : 3;
        int sz = component_size(f.type);
        for (int i = 0; i < n; ++i) v.pos[i] = read_component(p + i * sz, f.type, f.frac, arr.bigEndian);
        if (n == 2) v.pos[2] = 0.0f;
    } else if (attr == GX_VA_NRM) {
        int frac = f.type == GX_S8 ? 6 : f.type == GX_S16 ? 14 : 0;
        int sz = component_size(f.type);
        for (int i = 0; i < 3; ++i) v.nrm[i] = read_component(p + i * sz, f.type, frac, arr.bigEndian);
    } else if (attr == GX_VA_CLR0 || attr == GX_VA_CLR1) {
        read_color(p, f.type, arr.bigEndian, v.clr[attr - GX_VA_CLR0]);
    } else if (attr >= GX_VA_TEX0 && attr <= GX_VA_TEX0 + 7) {
        int n = f.cnt == GX_TEX_S ? 1 : 2;
        int sz = component_size(f.type);
        f32* t = v.tex[attr - GX_VA_TEX0];
        for (int i = 0; i < n; ++i) t[i] = read_component(p + i * sz, f.type, f.frac, arr.bigEndian);
    }
}

void finish_attribute() {
    if (++a.cursor < a.activeCount) return;
    a.cursor = 0;
    a.batch.push_back(a.vertex);
    reset_vertex();
    if (--a.remaining == 0) {
        render_draw(a.primitive, a.batch.data(), static_cast<int>(a.batch.size()));
        a.batch.clear();
    }
}

int current_attr() {
    if (a.remaining <= 0 || a.activeCount == 0) {
        log_once("GX: vertex data outside GXBegin/GXEnd");
        return -1;
    }
    return a.active[a.cursor];
}

void feed_index(u32 index) {
    int attr = current_attr();
    if (attr < 0) return;
    if (attr < GX_VA_POS) {
        if (attr == GX_VA_PNMTXIDX) a.vertex.mtxIdx = static_cast<f32>(index / 3);
    } else {
        fetch_indexed(attr, index);
    }
    finish_attribute();
}

void feed_direct(const f32* values, int count) {
    int attr = current_attr();
    if (attr < 0) return;
    Vertex& v = a.vertex;
    if (attr == GX_VA_POS) {
        for (int i = 0; i < 3; ++i) v.pos[i] = i < count ? values[i] : 0.0f;
    } else if (attr == GX_VA_NRM) {
        for (int i = 0; i < 3 && i < count; ++i) v.nrm[i] = values[i];
    } else if (attr >= GX_VA_TEX0 && attr <= GX_VA_TEX0 + 7) {
        for (int i = 0; i < 2 && i < count; ++i) v.tex[attr - GX_VA_TEX0][i] = values[i];
    } else if (attr == GX_VA_PNMTXIDX) {
        v.mtxIdx = values[0] / 3.0f;
    }
    finish_attribute();
}

void feed_color(u32 rgba) {
    int attr = current_attr();
    if (attr < 0) return;
    if (attr == GX_VA_CLR0 || attr == GX_VA_CLR1) unpack_color(rgba, a.vertex.clr[attr - GX_VA_CLR0]);
    finish_attribute();
}

void color_to_float(GXColor c, f32* out) {
    out[0] = c.r / 255.0f;
    out[1] = c.g / 255.0f;
    out[2] = c.b / 255.0f;
    out[3] = c.a / 255.0f;
}

}  // namespace

// ------------------------------------------------------------------ vertex

void GXClearVtxDesc() {
    for (auto& d : g.vtxDesc) d = GX_NONE;
    g.vtxDesc[GX_VA_POS] = GX_DIRECT;
}
void GXSetVtxDesc(int attr, int type) {
    if (attr >= 0 && attr < GX_VA_MAX_ATTR) g.vtxDesc[attr] = static_cast<u8>(type);
}
void GXSetVtxAttrFmt(int vtxfmt, int attr, int cnt, int type, u8 frac) {
    if (vtxfmt < 0 || vtxfmt >= 8 || attr < 0 || attr >= GX_VA_MAX_ATTR) return;
    g.vat[vtxfmt][attr] = VtxAttrFmt{static_cast<u8>(cnt), static_cast<u8>(type), frac};
}
void GXSetArray(int attr, const void* base, u8 stride) {
    MMX_BE_CHECK("GXSetArray(base)", base, 4, nullptr, kBeRead);
    if (attr >= 0 && attr < GX_VA_MAX_ATTR) g.arrays[attr] = ArrayDesc{static_cast<const u8*>(base), stride, false};
}
void GXSetArrayBE(int attr, const void* base, u8 stride) {
    MMX_BE_CHECK("GXSetArrayBE(base)", base, 4, nullptr, kBeExpected);
    if (attr >= 0 && attr < GX_VA_MAX_ATTR) g.arrays[attr] = ArrayDesc{static_cast<const u8*>(base), stride, true};
}
void GXInvalidateVtxCache() {}

void GXBegin(int type, int vtxfmt, u16 nverts) {
    if (a.remaining > 0) log_once("GX: GXBegin while a primitive is still open");
    a.primitive = type;
    a.format = vtxfmt & 7;
    a.remaining = nverts;
    a.activeCount = 0;
    a.cursor = 0;
    a.batch.clear();
    for (int attr = 0; attr <= GX_VA_TEX0 + 7; ++attr)
        if (g.vtxDesc[attr] != GX_NONE) a.active[a.activeCount++] = attr;
    reset_vertex();
}
void GXEnd() {
    if (a.remaining != 0) {
        log_once("GX: GXEnd with %d vertices missing", a.remaining);
        a.remaining = 0;
        a.batch.clear();
    }
}
void GXPosition3f32(f32 x, f32 y, f32 z) {
    f32 v[3] = {x, y, z};
    feed_direct(v, 3);
}
void GXPosition2f32(f32 x, f32 y) {
    f32 v[3] = {x, y, 0};
    feed_direct(v, 2);
}
void GXPosition3s16(s16 x, s16 y, s16 z) {
    f32 s = 1.0f / static_cast<f32>(1u << g.vat[a.format][GX_VA_POS].frac);
    f32 v[3] = {x * s, y * s, z * s};
    feed_direct(v, 3);
}
void GXPosition2s16(s16 x, s16 y) {
    f32 s = 1.0f / static_cast<f32>(1u << g.vat[a.format][GX_VA_POS].frac);
    f32 v[3] = {x * s, y * s, 0};
    feed_direct(v, 2);
}
void GXPosition1x16(u16 index) { feed_index(index); }
void GXPosition1x8(u8 index) { feed_index(index); }
void GXNormal3f32(f32 x, f32 y, f32 z) {
    f32 v[3] = {x, y, z};
    feed_direct(v, 3);
}
void GXNormal1x16(u16 index) { feed_index(index); }
void GXColor4u8(u8 r, u8 g_, u8 b, u8 a_) {
    feed_color((static_cast<u32>(r) << 24) | (static_cast<u32>(g_) << 16) | (static_cast<u32>(b) << 8) | a_);
}
void GXColor1u32(u32 rgba) { feed_color(rgba); }
void GXColor1x16(u16 index) { feed_index(index); }
void GXColor1x8(u8 index) { feed_index(index); }
void GXTexCoord2f32(f32 s, f32 t) {
    f32 v[2] = {s, t};
    feed_direct(v, 2);
}
void GXTexCoord2s16(s16 s, s16 t) {
    int attr = a.activeCount ? a.active[a.cursor] : GX_VA_TEX0;
    f32 sc = 1.0f / static_cast<f32>(1u << g.vat[a.format][attr].frac);
    f32 v[2] = {s * sc, t * sc};
    feed_direct(v, 2);
}
void GXTexCoord1x16(u16 index) { feed_index(index); }
void GXTexCoord1x8(u8 index) { feed_index(index); }
void GXMatrixIndex1x8(u8 index) { feed_index(index); }

// --------------------------------------------------------------- transform

void GXSetProjection(const Mtx44 m, int type) {
    MMX_BE_CHECK("GXSetProjection(m)", m, 64, MMX_BE_MTX44, kBeRead);
    g.projType = type;
    for (int r = 0; r < 4; ++r)
        for (int c = 0; c < 4; ++c) g.proj[r * 4 + c] = 0.0f;
    g.proj[0] = m[0][0];
    g.proj[5] = m[1][1];
    g.proj[10] = m[2][2];
    g.proj[11] = m[2][3];
    if (type == GX_ORTHOGRAPHIC) {
        g.proj[3] = m[0][3];
        g.proj[7] = m[1][3];
        g.proj[15] = 1.0f;
    } else {
        g.proj[2] = m[0][2];
        g.proj[6] = m[1][2];
        g.proj[14] = -1.0f;
    }
}
void GXLoadPosMtxImm(const Mtx m, u32 id) {
    MMX_BE_CHECK("GXLoadPosMtxImm(m)", m, 48, MMX_BE_MTX, kBeRead);
    u32 i = id / 3;
    if (i < 10) std::memcpy(g.posMtx[i], m, sizeof(f32) * 12);
}
void GXLoadNrmMtxImm(const Mtx m, u32 id) {
    MMX_BE_CHECK("GXLoadNrmMtxImm(m)", m, 48, MMX_BE_MTX, kBeRead);
    u32 i = id / 3;
    if (i >= 10) return;
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) g.nrmMtx[i][r * 4 + c] = m[r][c];
        g.nrmMtx[i][r * 4 + 3] = 0.0f;
    }
}
void GXLoadTexMtxImm(const Mtx m, u32 id, int type) {
    MMX_BE_CHECK("GXLoadTexMtxImm(m)", m, 32, "ffffffff", kBeRead);
    if (id < GX_TEXMTX0 || id >= GX_IDENTITY) return;  // post-transform matrices are not used
    u32 i = (id - GX_TEXMTX0) / 3;
    // A 2x4 load writes only rows 0-1 (8 words); row 2 of that matrix memory
    // keeps what an earlier 3x4 load put there.
    std::memcpy(g.texMtx[i], m, sizeof(f32) * (type == GX_MTX2x4 ? 8 : 12));
}
void GXSetCurrentMtx(u32 id) { g.currentMtx = id / 3; }
void GXSetViewport(f32 x, f32 y, f32 w, f32 h, f32 nearz, f32 farz) {
    g.viewport[0] = x;
    g.viewport[1] = y;
    g.viewport[2] = w;
    g.viewport[3] = h;
    g.viewport[4] = nearz;
    g.viewport[5] = farz;
}
void GXSetScissor(u32 x, u32 y, u32 w, u32 h) {
    g.scissor[0] = static_cast<int>(x);
    g.scissor[1] = static_cast<int>(y);
    g.scissor[2] = static_cast<int>(w);
    g.scissor[3] = static_cast<int>(h);
}

void GXGetProjectionv(f32* p) {
    MMX_BE_CHECK("GXGetProjectionv(p)", p, 28, nullptr, kBeWrite);
    p[0] = static_cast<f32>(g.projType);
    p[1] = g.proj[0];
    p[3] = g.proj[5];
    p[5] = g.proj[10];
    p[6] = g.proj[11];
    if (g.projType == GX_ORTHOGRAPHIC) {
        p[2] = g.proj[3];
        p[4] = g.proj[7];
    } else {
        p[2] = g.proj[2];
        p[4] = g.proj[6];
    }
}
void GXGetViewportv(f32* vp) {
    MMX_BE_CHECK("GXGetViewportv(vp)", vp, 24, nullptr, kBeWrite);
    std::memcpy(vp, g.viewport, sizeof(f32) * 6);
}
void GXProject(f32 x, f32 y, f32 z, const Mtx m, const f32* pm, const f32* vp, f32* sx, f32* sy, f32* sz) {
    if (g_checkBe) {
        void* caller = _ReturnAddress();
        MMX_BE_CHECK_AT("GXProject(m)", m, 48, MMX_BE_MTX, kBeRead, caller);
        MMX_BE_CHECK_AT("GXProject(pm)", pm, 28, "fffffff", kBeRead, caller);
        MMX_BE_CHECK_AT("GXProject(vp)", vp, 24, "ffffff", kBeRead, caller);
        MMX_BE_CHECK_AT("GXProject(sx)", sx, 4, nullptr, kBeWrite, caller);
        MMX_BE_CHECK_AT("GXProject(sy)", sy, 4, nullptr, kBeWrite, caller);
        MMX_BE_CHECK_AT("GXProject(sz)", sz, 4, nullptr, kBeWrite, caller);
    }
    f32 ex = m[0][0] * x + m[0][1] * y + m[0][2] * z + m[0][3];
    f32 ey = m[1][0] * x + m[1][1] * y + m[1][2] * z + m[1][3];
    f32 ez = m[2][0] * x + m[2][1] * y + m[2][2] * z + m[2][3];
    f32 xc, yc, zc, wc;
    if (pm[0] == 0.0f) {
        xc = ex * pm[1] + ez * pm[2];
        yc = ey * pm[3] + ez * pm[4];
        zc = pm[6] + ez * pm[5];
        wc = 1.0f / -ez;
    } else {
        xc = ex * pm[1] + pm[2];
        yc = ey * pm[3] + pm[4];
        zc = pm[6] + ez * pm[5];
        wc = 1.0f;
    }
    *sx = vp[2] / 2.0f + vp[0] + wc * xc * vp[2] / 2.0f;
    *sy = vp[3] / 2.0f + vp[1] - wc * yc * vp[3] / 2.0f;
    *sz = vp[5] + wc * zc * (vp[5] - vp[4]);
}

// ------------------------------------------------------------------ texgen

void GXSetNumTexGens(u8 n) { g.numTexGens = n > kMaxTexGens ? kMaxTexGens : n; }
void GXSetTexCoordGen2(int dst, int func, int src, int mtx, int normalize, int postmtx) {
    if (dst < 0 || dst >= kMaxTexGens) return;
    g.texGens[dst] = TexGen{static_cast<u8>(func), static_cast<u8>(src), static_cast<u8>(mtx),
                            static_cast<u8>(normalize), static_cast<u8>(postmtx)};
}

// ---------------------------------------------------------------- lighting

void GXSetNumChans(u8 n) { g.numChans = n; }
void GXSetChanCtrl(int chan, int enable, int ambSrc, int matSrc, u32 lightMask, int diffFn, int attnFn) {
    ChanCtrl c{static_cast<u8>(enable), static_cast<u8>(ambSrc), static_cast<u8>(matSrc),
               static_cast<u8>(diffFn), static_cast<u8>(attnFn), static_cast<u8>(lightMask)};
    // GX_COLOR0=0 GX_COLOR1=1 GX_ALPHA0=2 GX_ALPHA1=3 GX_COLOR0A0=4 GX_COLOR1A1=5
    switch (chan) {
    case 0: g.chans[0] = c; break;
    case 1: g.chans[1] = c; break;
    case 2: g.chans[2] = c; break;
    case 3: g.chans[3] = c; break;
    case 4:
        g.chans[0] = c;
        g.chans[2] = c;
        break;
    case 5:
        g.chans[1] = c;
        g.chans[3] = c;
        break;
    default: break;
    }
}
static void set_chan_color(f32 (*dst)[4], int chan, GXColor color) {
    f32 c[4];
    color_to_float(color, c);
    switch (chan) {
    case 0:
    case 1: std::memcpy(dst[chan], c, sizeof(f32) * 3); break;
    case 2:
    case 3: dst[chan - 2][3] = c[3]; break;
    case 4:
    case 5: std::memcpy(dst[chan - 4], c, sizeof(f32) * 4); break;
    default: break;
    }
}
void GXSetChanAmbColor(int chan, GXColor color) { set_chan_color(g.ambColor, chan, color); }
void GXSetChanMatColor(int chan, GXColor color) { set_chan_color(g.matColor, chan, color); }

void GXInitLightPos(GXLightObj* obj, f32 x, f32 y, f32 z) {
    MMX_BE_CHECK("GXInitLightPos(obj)", obj, 64, nullptr, kBeWrite);
    auto* l = reinterpret_cast<LightObjData*>(obj);
    l->pos[0] = x;
    l->pos[1] = y;
    l->pos[2] = z;
}
void GXInitLightDir(GXLightObj* obj, f32 nx, f32 ny, f32 nz) {
    MMX_BE_CHECK("GXInitLightDir(obj)", obj, 64, nullptr, kBeWrite);
    auto* l = reinterpret_cast<LightObjData*>(obj);
    l->dir[0] = -nx;
    l->dir[1] = -ny;
    l->dir[2] = -nz;
}
void GXInitLightColor(GXLightObj* obj, GXColor color) {
    MMX_BE_CHECK("GXInitLightColor(obj)", obj, 64, nullptr, kBeWrite);
    auto* l = reinterpret_cast<LightObjData*>(obj);
    l->color[0] = color.r;
    l->color[1] = color.g;
    l->color[2] = color.b;
    l->color[3] = color.a;
}
void GXInitLightAttn(GXLightObj* obj, f32 a0, f32 a1, f32 a2, f32 k0, f32 k1, f32 k2) {
    MMX_BE_CHECK("GXInitLightAttn(obj)", obj, 64, nullptr, kBeWrite);
    auto* l = reinterpret_cast<LightObjData*>(obj);
    l->a[0] = a0;
    l->a[1] = a1;
    l->a[2] = a2;
    l->k[0] = k0;
    l->k[1] = k1;
    l->k[2] = k2;
}
void GXLoadLightObjImm(const GXLightObj* obj, u32 light) {
    MMX_BE_CHECK("GXLoadLightObjImm(obj)", obj, 64, nullptr, kBeRead);
    int index = 0;
    while (index < 8 && !(light & (1u << index))) ++index;
    if (index >= 8) return;
    const auto* l = reinterpret_cast<const LightObjData*>(obj);
    Light& dst = g.lights[index];
    for (int i = 0; i < 3; ++i) {
        dst.pos[i] = l->pos[i];
        dst.dir[i] = l->dir[i];
        dst.cosAtt[i] = std::isfinite(l->a[i]) ? l->a[i] : 0.0f;
        dst.distAtt[i] = std::isfinite(l->k[i]) ? l->k[i] : 0.0f;
    }
    for (int i = 0; i < 4; ++i) dst.color[i] = l->color[i] / 255.0f;
}

// --------------------------------------------------------------------- tev

void GXSetNumTevStages(u8 n) { g.numTevStages = n == 0 ? 1 : (n > kMaxTevStages ? kMaxTevStages : n); }
void GXSetTevOrder(int stage, int coord, int map, int color) {
    if (stage < 0 || stage >= kMaxTevStages) return;
    TevStage& s = g.tev[stage];
    s.texCoord = static_cast<u8>(coord);
    s.texMap = (map & 0x100) ? 0xFF : static_cast<u8>(map);
    s.channel = static_cast<u8>(color);
}
void GXSetTevOp(int stage, int mode) {
    if (stage < 0 || stage >= kMaxTevStages) return;
    int rasc = stage == 0 ? 10 : 0;  // RASC or CPREV
    int rasa = stage == 0 ? 5 : 0;   // RASA or APREV
    switch (mode) {
    case 0:  // MODULATE
        GXSetTevColorIn(stage, 15, 8, rasc, 15);
        GXSetTevAlphaIn(stage, 7, 4, rasa, 7);
        break;
    case 1:  // DECAL
        GXSetTevColorIn(stage, rasc, 8, 9, 15);
        GXSetTevAlphaIn(stage, 7, 7, 7, rasa);
        break;
    case 2:  // BLEND
        GXSetTevColorIn(stage, rasc, 12, 8, 15);
        GXSetTevAlphaIn(stage, 7, 4, rasa, 7);
        break;
    case 3:  // REPLACE
        GXSetTevColorIn(stage, 15, 15, 15, 8);
        GXSetTevAlphaIn(stage, 7, 7, 7, 4);
        break;
    default:  // PASSCLR
        GXSetTevColorIn(stage, 15, 15, 15, rasc);
        GXSetTevAlphaIn(stage, 7, 7, 7, rasa);
        break;
    }
    GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
}
void GXSetTevColorIn(int stage, int a_, int b, int c, int d) {
    if (stage < 0 || stage >= kMaxTevStages) return;
    TevStage& s = g.tev[stage];
    s.ca = static_cast<u8>(a_);
    s.cb = static_cast<u8>(b);
    s.cc = static_cast<u8>(c);
    s.cd = static_cast<u8>(d);
}
void GXSetTevAlphaIn(int stage, int a_, int b, int c, int d) {
    if (stage < 0 || stage >= kMaxTevStages) return;
    TevStage& s = g.tev[stage];
    s.aa = static_cast<u8>(a_);
    s.ab = static_cast<u8>(b);
    s.ac = static_cast<u8>(c);
    s.ad = static_cast<u8>(d);
}
void GXSetTevColorOp(int stage, int op, int bias, int scale, int clamp, int outReg) {
    if (stage < 0 || stage >= kMaxTevStages) return;
    TevStage& s = g.tev[stage];
    s.cop = static_cast<u8>(op);
    s.cbias = static_cast<u8>(bias);
    s.cscale = static_cast<u8>(scale);
    s.cclamp = static_cast<u8>(clamp);
    s.cout = static_cast<u8>(outReg);
}
void GXSetTevAlphaOp(int stage, int op, int bias, int scale, int clamp, int outReg) {
    if (stage < 0 || stage >= kMaxTevStages) return;
    TevStage& s = g.tev[stage];
    s.aop = static_cast<u8>(op);
    s.abias = static_cast<u8>(bias);
    s.ascale = static_cast<u8>(scale);
    s.aclamp = static_cast<u8>(clamp);
    s.aout = static_cast<u8>(outReg);
}
void GXSetTevColor(int reg, GXColor color) {
    if (reg >= 0 && reg < 4) color_to_float(color, g.tevColor[reg]);
}
void GXSetTevColorS10(int reg, GXColorS10 color) {
    if (reg < 0 || reg >= 4) return;
    g.tevColor[reg][0] = color.r / 255.0f;
    g.tevColor[reg][1] = color.g / 255.0f;
    g.tevColor[reg][2] = color.b / 255.0f;
    g.tevColor[reg][3] = color.a / 255.0f;
}
void GXSetTevKColor(int reg, GXColor color) {
    if (reg >= 0 && reg < 4) color_to_float(color, g.kColor[reg]);
}
void GXSetTevKColorSel(int stage, int sel) {
    if (stage >= 0 && stage < kMaxTevStages) g.tev[stage].kcsel = static_cast<u8>(sel);
}
void GXSetTevKAlphaSel(int stage, int sel) {
    if (stage >= 0 && stage < kMaxTevStages) g.tev[stage].kasel = static_cast<u8>(sel);
}
void GXSetTevSwapMode(int stage, int rasSel, int texSel) {
    if (stage < 0 || stage >= kMaxTevStages) return;
    g.tev[stage].rasSwap = static_cast<u8>(rasSel);
    g.tev[stage].texSwap = static_cast<u8>(texSel);
}
void GXSetTevSwapModeTable(int table, int red, int green, int blue, int alpha) {
    if (table < 0 || table >= 4) return;
    g.swapTable[table][0] = static_cast<u8>(red);
    g.swapTable[table][1] = static_cast<u8>(green);
    g.swapTable[table][2] = static_cast<u8>(blue);
    g.swapTable[table][3] = static_cast<u8>(alpha);
}

// ------------------------------------------------------------------- pixel

void GXSetAlphaCompare(int comp0, u8 ref0, int op, int comp1, u8 ref1) {
    g.alphaComp0 = static_cast<u8>(comp0);
    g.alphaRef0 = ref0;
    g.alphaOp = static_cast<u8>(op);
    g.alphaComp1 = static_cast<u8>(comp1);
    g.alphaRef1 = ref1;
}
void GXSetZMode(int enable, int func, int update) {
    g.zEnable = static_cast<u8>(enable);
    g.zFunc = static_cast<u8>(func);
    g.zUpdate = static_cast<u8>(update);
}
void GXSetZCompLoc(int) {}
void GXSetBlendMode(int type, int src, int dst, int op) {
    g.blendType = static_cast<u8>(type);
    g.blendSrc = static_cast<u8>(src);
    g.blendDst = static_cast<u8>(dst);
    g.blendOp = static_cast<u8>(op);
}
void GXSetColorUpdate(int enable) { g.colorUpdate = static_cast<u8>(enable); }
void GXSetAlphaUpdate(int enable) { g.alphaUpdate = static_cast<u8>(enable); }
void GXSetDstAlpha(int, u8) {}
void GXSetCullMode(int mode) { g.cullMode = static_cast<u8>(mode); }
void GXSetFog(int type, f32 startz, f32 endz, f32 nearz, f32 farz, GXColor color) {
    // The hardware evaluates fog from the screen depth z of each pixel:
    // ze = A / (B - z) - C (perspective) or A * z - C (orthographic), with
    // the parameters the SDK derives here. Equal start/end or near/far mean
    // no fog (A = 0), as on the console.
    g.fogType = static_cast<u8>(type);
    if (farz == nearz || endz == startz) {
        g.fogA = 0.0f;
        g.fogB = 0.5f;
        g.fogC = 0.0f;
    } else if (type & 8) {
        g.fogA = (farz - nearz) / (endz - startz);
        g.fogB = 0.0f;
        g.fogC = (startz - nearz) / (endz - startz);
    } else {
        g.fogA = (farz * nearz) / ((farz - nearz) * (endz - startz));
        g.fogB = farz / (farz - nearz);
        g.fogC = startz / (endz - startz);
    }
    color_to_float(color, g.fogColor);
}
void GXSetLineWidth(u8 width, int texOffsets) {
    g.lineWidth = width;
    g.lineTexOff = static_cast<u8>(texOffsets & 7);
}
void GXSetPointSize(u8 size, int texOffsets) {
    g.pointSize = size;
    g.pointTexOff = static_cast<u8>(texOffsets & 7);
}
void GXEnableTexOffsets(int coord, int lineEnable, int pointEnable) {
    if (coord < 0 || coord >= kMaxTexGens) return;
    const u8 bit = static_cast<u8>(1u << coord);
    g.lineTexEnable = static_cast<u8>(lineEnable ? (g.lineTexEnable | bit) : (g.lineTexEnable & ~bit));
    g.pointTexEnable = static_cast<u8>(pointEnable ? (g.pointTexEnable | bit) : (g.pointTexEnable & ~bit));
}
void GXPeekZ(u16 x, u16 y, u32* z) {
    MMX_BE_CHECK("GXPeekZ(z)", z, 4, nullptr, kBeWrite);
    if (!z) return;
    *z = 0xFFFFFF;
    int px = x;
    if (ws_off()) {
        // native widescreen: the game's x is a centred 640x448 position (left of the centre
        // columns: negative)
        px = static_cast<s16>(x) + ws_off();
        if (px < 0 || px >= efb_width() || y >= 448) return;
    } else if (x >= 640 || y >= 448) {
        return;
    }
    // 24-bit Z of the EFB pixel (0xFFFFFF = far plane) like the hardware's
    // Z peek. The EFB is stored bottom-up at efb_scale() times the size (with MSAA: the nearest of
    // the pixel's depth samples, see efb_depth).
    const int s = efb_scale();
    const f32 depth = efb_depth(px * s + s / 2, (447 - y) * s + s / 2);
    *z = static_cast<u32>(depth * 16777215.0f + 0.5f);
}

// ---------------------------------------------------------------- textures

void GXInitTexObj(GXTexObj* obj, const void* image, u16 width, u16 height, int format, int wrapS, int wrapT,
                  int mipmap) {
    if (g_checkBe) {
        void* caller = _ReturnAddress();
        MMX_BE_CHECK_AT("GXInitTexObj(obj)", obj, sizeof(GXTexObj), nullptr, kBeWrite, caller);
        MMX_BE_CHECK_AT("GXInitTexObj(image)", image, 32, nullptr, kBeExpected, caller);
    }
    std::memset(obj, 0, sizeof(*obj));
    auto* t = reinterpret_cast<TexObjData*>(obj);
    t->image = static_cast<const u8*>(image);
    t->width = width;
    t->height = height;
    t->format = static_cast<u8>(format);
    t->wrapS = static_cast<u8>(wrapS);
    t->wrapT = static_cast<u8>(wrapT);
    t->mipmap = static_cast<u8>(mipmap);
    t->minFilter = mipmap ? 5 : 1;
    t->magFilter = 1;
    t->maxLod = mipmap ? 10.0f : 0.0f;
}
void GXInitTexObjCI(GXTexObj* obj, const void* image, u16 width, u16 height, int format, int wrapS, int wrapT,
                    int mipmap, u32 tlutName) {
    GXInitTexObj(obj, image, width, height, format, wrapS, wrapT, mipmap);
    auto* t = reinterpret_cast<TexObjData*>(obj);
    t->isCI = 1;
    t->tlutName = tlutName;
}
void GXInitTexObjLOD(GXTexObj* obj, int minFilt, int magFilt, f32 minLod, f32 maxLod, f32 lodBias, int, int,
                     int) {
    auto* t = reinterpret_cast<TexObjData*>(obj);
    t->minFilter = static_cast<u8>(minFilt);
    t->magFilter = static_cast<u8>(magFilt);
    t->minLod = minLod;
    t->maxLod = maxLod;
    t->lodBias = lodBias;
}
void GXInitTexObjWrapMode(GXTexObj* obj, int wrapS, int wrapT) {
    auto* t = reinterpret_cast<TexObjData*>(obj);
    t->wrapS = static_cast<u8>(wrapS);
    t->wrapT = static_cast<u8>(wrapT);
}
void GXInitTlutObj(GXTlutObj* obj, const void* lut, int format, u16 entries) {
    if (g_checkBe) {
        void* caller = _ReturnAddress();
        MMX_BE_CHECK_AT("GXInitTlutObj(obj)", obj, sizeof(GXTlutObj), nullptr, kBeWrite, caller);
        MMX_BE_CHECK_AT("GXInitTlutObj(lut)", lut, 2, nullptr, kBeExpected, caller);
    }
    std::memset(obj, 0, sizeof(*obj));
    auto* t = reinterpret_cast<TlutObjData*>(obj);
    t->lut = static_cast<const u8*>(lut);
    t->format = static_cast<u16>(format);
    t->entries = entries;
}
void GXLoadTexObj(const GXTexObj* obj, int map) {
    MMX_BE_CHECK("GXLoadTexObj(obj)", obj, sizeof(GXTexObj), nullptr, kBeRead);
    if (map < 0 || map >= 8) return;
    g.texMaps[map] = *reinterpret_cast<const TexObjData*>(obj);
    g.texMapValid[map] = true;
}
void GXLoadTlut(const GXTlutObj* obj, u32 tlutName) {
    MMX_BE_CHECK("GXLoadTlut(obj)", obj, sizeof(GXTlutObj), nullptr, kBeRead);
    if (tlutName < 20) g.tluts[tlutName] = *reinterpret_cast<const TlutObjData*>(obj);
}
void GXInvalidateTexAll() {}
void* GXGetTexObjData(const GXTexObj* obj) {
    return const_cast<u8*>(reinterpret_cast<const TexObjData*>(obj)->image);
}
u16 GXGetTexObjWidth(const GXTexObj* obj) { return reinterpret_cast<const TexObjData*>(obj)->width; }
u16 GXGetTexObjHeight(const GXTexObj* obj) { return reinterpret_cast<const TexObjData*>(obj)->height; }

// ------------------------------------------------------------------ copies

void GXSetCopyClear(GXColor color, u32 z) {
    g.clearColor = color;
    g.clearZ = z;
}
void GXSetTexCopySrc(u16 left, u16 top, u16 width, u16 height) {
    g.texCopySrc[0] = left;
    g.texCopySrc[1] = top;
    g.texCopySrc[2] = width;
    g.texCopySrc[3] = height;
}
void GXSetTexCopyDst(u16 width, u16 height, int format, int) {
    g.texCopyDst[0] = width;
    g.texCopyDst[1] = height;
    g.texCopyFmt = static_cast<u8>(format);
}
void GXCopyTex(void* dest, int clear) {
    if (g_interpRecord) interp_copy(dest, clear);  // (frame interpolation, gx_interp.cpp)
    copy_tex(dest, clear);
}

namespace gxi {
void copy_tex(void* dest, int clear) {
    int srcX = g.texCopySrc[0], srcW = g.texCopySrc[2], dstW = g.texCopyDst[0];
    if (ws_off()) {
        // native widescreen: a copy of the whole screen (every copy of this game, the frame copy)
        // takes the whole wide EFB; another rectangle is one of the centred 640 columns
        if (srcX == 0 && g.texCopySrc[1] == 0 && srcW == 640 && g.texCopySrc[3] == 448 && dstW == 640 &&
            g.texCopyDst[1] == 448) {
            srcW = dstW = efb_width();
        } else {
            srcX += ws_off();
        }
    }
    texture_copy_efb(dest, srcX, g.texCopySrc[1], srcW, g.texCopySrc[3], dstW, g.texCopyDst[1], g.texCopyFmt);
    if (clear) {
        // The copy clear goes through the current color and Z update enables
        // (pixel engine; Dolphin BPStructs.cpp PE_copy.clear). The EFB has no
        // alpha (GX_PF_RGB8_Z24), so its alpha stays 1. (MSAA: the multisampled EFB is the one
        // bound and cleared.)
        efb_bind();
        glDisable(GL_SCISSOR_TEST);
        glColorMask(g.colorUpdate, g.colorUpdate, g.colorUpdate, GL_TRUE);
        glDepthMask(g.zUpdate ? GL_TRUE : GL_FALSE);
        glClearColor(g.clearColor.r / 255.0f, g.clearColor.g / 255.0f, g.clearColor.b / 255.0f, 1.0f);
        glClearDepth(static_cast<f64>(g.clearZ) / 16777215.0);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        efb_changed();
        if (g.colorUpdate) efb_cleared();
    }
}
}  // namespace gxi
void GXSetDispCopySrc(u16 left, u16 top, u16 width, u16 height) {
    g.dispCopySrc[0] = left;
    g.dispCopySrc[1] = top;
    g.dispCopySrc[2] = width;
    g.dispCopySrc[3] = height;
}
void GXSetDispCopyDst(u16, u16) {}
void GXSetDispCopyYScale(f32) {}
void GXPixModeSync() {}
void GXDrawDone() {}
void GXFlush() {}

void gx_invalidate_memory(const void* start, u32 size) {
    texture_invalidate(start, size);
    glyphs::untag(start, size);
    texture_untag_names(start, size);
}
