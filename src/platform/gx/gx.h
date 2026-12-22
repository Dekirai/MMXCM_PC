// Native implementation of the GameCube GX graphics API subset used by the
// game, rendered with OpenGL. Function names and enum values follow the
// Dolphin SDK so reconstructed game code can call it directly.
#pragma once

#include "common/types.h"

typedef float Mtx[3][4];
typedef float Mtx44[4][4];
typedef float (*MtxPtr)[4];

struct GXColor {
    u8 r, g, b, a;
};
struct GXColorS10 {
    s16 r, g, b, a;
};

// Opaque objects. Sizes match the SDK so they fit into original structures.
struct GXTexObj {
    u32 data[8];
};
struct GXTlutObj {
    u32 data[3];
};
struct GXLightObj {
    u32 data[16];
};
static_assert(sizeof(GXTexObj) == 32 && sizeof(GXTlutObj) == 12 && sizeof(GXLightObj) == 64);

// Packs 0xRRGGBBAA (the numeric color value the game uses) into GXColor.
inline GXColor gx_color(u32 rgba) {
    return GXColor{static_cast<u8>(rgba >> 24), static_cast<u8>(rgba >> 16), static_cast<u8>(rgba >> 8),
                   static_cast<u8>(rgba)};
}

enum GXAttr {
    GX_VA_PNMTXIDX = 0,
    GX_VA_TEX0MTXIDX = 1,
    GX_VA_POS = 9,
    GX_VA_NRM = 10,
    GX_VA_CLR0 = 11,
    GX_VA_CLR1 = 12,
    GX_VA_TEX0 = 13,
    GX_VA_TEX1 = 14,
    GX_VA_MAX_ATTR = 26,
};
enum GXAttrType { GX_NONE = 0, GX_DIRECT = 1, GX_INDEX8 = 2, GX_INDEX16 = 3 };
enum GXCompCnt { GX_POS_XY = 0, GX_POS_XYZ = 1, GX_NRM_XYZ = 0, GX_CLR_RGB = 0, GX_CLR_RGBA = 1, GX_TEX_S = 0, GX_TEX_ST = 1 };
enum GXCompType {
    GX_U8 = 0, GX_S8 = 1, GX_U16 = 2, GX_S16 = 3, GX_F32 = 4,
    GX_RGB565 = 0, GX_RGB8 = 1, GX_RGBX8 = 2, GX_RGBA4 = 3, GX_RGBA6 = 4, GX_RGBA8 = 5
};
enum GXPrimitive {
    GX_QUADS = 0x80, GX_TRIANGLES = 0x90, GX_TRIANGLESTRIP = 0x98, GX_TRIANGLEFAN = 0xA0,
    GX_LINES = 0xA8, GX_LINESTRIP = 0xB0, GX_POINTS = 0xB8
};
enum GXCompare { GX_NEVER, GX_LESS, GX_EQUAL, GX_LEQUAL, GX_GREATER, GX_NEQUAL, GX_GEQUAL, GX_ALWAYS };
enum GXCullMode { GX_CULL_NONE, GX_CULL_FRONT, GX_CULL_BACK, GX_CULL_ALL };
enum GXProjectionType { GX_PERSPECTIVE = 0, GX_ORTHOGRAPHIC = 1 };
enum GXTexFmt {
    GX_TF_I4 = 0, GX_TF_I8 = 1, GX_TF_IA4 = 2, GX_TF_IA8 = 3, GX_TF_RGB565 = 4, GX_TF_RGB5A3 = 5,
    GX_TF_RGBA8 = 6, GX_TF_CI4 = 8, GX_TF_CI8 = 9, GX_TF_CI14 = 10, GX_TF_CMPR = 14
};
enum GXTexMtxType { GX_MTX3x4 = 0, GX_MTX2x4 = 1 };
enum { GX_PNMTX0 = 0, GX_TEXMTX0 = 30, GX_IDENTITY = 60, GX_PTIDENTITY = 125 };
enum { GX_TEVPREV = 0, GX_TEVREG0 = 1, GX_TEVREG1 = 2, GX_TEVREG2 = 3 };

// Vertex setup
void GXClearVtxDesc();
void GXSetVtxDesc(int attr, int type);
void GXSetVtxAttrFmt(int vtxfmt, int attr, int cnt, int type, u8 frac);
void GXSetArray(int attr, const void* base, u8 stride);
// Port extension: array data is big-endian original data.
void GXSetArrayBE(int attr, const void* base, u8 stride);
void GXInvalidateVtxCache();

// Immediate mode
void GXBegin(int type, int vtxfmt, u16 nverts);
void GXEnd();
void GXPosition3f32(f32 x, f32 y, f32 z);
void GXPosition2f32(f32 x, f32 y);
void GXPosition3s16(s16 x, s16 y, s16 z);
void GXPosition2s16(s16 x, s16 y);
void GXPosition1x16(u16 index);
void GXPosition1x8(u8 index);
void GXNormal3f32(f32 x, f32 y, f32 z);
void GXNormal1x16(u16 index);
void GXColor4u8(u8 r, u8 g, u8 b, u8 a);
void GXColor1u32(u32 rgba);
void GXColor1x16(u16 index);
void GXColor1x8(u8 index);
void GXTexCoord2f32(f32 s, f32 t);
void GXTexCoord2s16(s16 s, s16 t);
void GXTexCoord1x16(u16 index);
void GXTexCoord1x8(u8 index);
void GXMatrixIndex1x8(u8 index);
// Port extension: `vertices` vertices of the open primitive from tuples of `stride` 16-bit indices,
// the same as the GX*1x16 call of each attribute of the vertex description in turn: attribute k
// (in GX_VA order, `attrs` of them) takes element map[k] of its tuple, big-endian indices when
// `be`. One call for the whole primitive instead of one per attribute and vertex.
void gx_index_vertices(const s16* tuples, int stride, const u8* map, int attrs, int vertices, bool be);

// Transform
void GXSetProjection(const Mtx44 mtx, int type);
void GXLoadPosMtxImm(const Mtx mtx, u32 id);
void GXLoadNrmMtxImm(const Mtx mtx, u32 id);
void GXLoadTexMtxImm(const Mtx mtx, u32 id, int type);
void GXSetCurrentMtx(u32 id);
void GXSetViewport(f32 x, f32 y, f32 w, f32 h, f32 nearz, f32 farz);
void GXSetScissor(u32 x, u32 y, u32 w, u32 h);
void GXGetProjectionv(f32* p);  // 7 values: type, then the used matrix elements
void GXGetViewportv(f32* vp);   // x, y, w, h, near, far
void GXProject(f32 x, f32 y, f32 z, const Mtx mtx, const f32* pm, const f32* vp, f32* sx, f32* sy, f32* sz);

// Texture coordinates generation
void GXSetNumTexGens(u8 n);
void GXSetTexCoordGen2(int dst, int func, int src, int mtx, int normalize, int postmtx);
inline void GXSetTexCoordGen(int dst, int func, int src, int mtx) { GXSetTexCoordGen2(dst, func, src, mtx, 0, GX_PTIDENTITY); }

// Lighting
void GXSetNumChans(u8 n);
void GXSetChanCtrl(int chan, int enable, int ambSrc, int matSrc, u32 lightMask, int diffFn, int attnFn);
void GXSetChanAmbColor(int chan, GXColor color);
void GXSetChanMatColor(int chan, GXColor color);
void GXInitLightPos(GXLightObj* obj, f32 x, f32 y, f32 z);
void GXInitLightDir(GXLightObj* obj, f32 nx, f32 ny, f32 nz);
void GXInitLightColor(GXLightObj* obj, GXColor color);
void GXInitLightAttn(GXLightObj* obj, f32 a0, f32 a1, f32 a2, f32 k0, f32 k1, f32 k2);
void GXLoadLightObjImm(const GXLightObj* obj, u32 light);

// TEV
void GXSetNumTevStages(u8 n);
void GXSetTevOrder(int stage, int coord, int map, int color);
void GXSetTevOp(int stage, int mode);
void GXSetTevColorIn(int stage, int a, int b, int c, int d);
void GXSetTevAlphaIn(int stage, int a, int b, int c, int d);
void GXSetTevColorOp(int stage, int op, int bias, int scale, int clamp, int outReg);
void GXSetTevAlphaOp(int stage, int op, int bias, int scale, int clamp, int outReg);
void GXSetTevColor(int reg, GXColor color);
void GXSetTevColorS10(int reg, GXColorS10 color);
void GXSetTevKColor(int reg, GXColor color);
void GXSetTevKColorSel(int stage, int sel);
void GXSetTevKAlphaSel(int stage, int sel);
void GXSetTevSwapMode(int stage, int rasSel, int texSel);
void GXSetTevSwapModeTable(int table, int red, int green, int blue, int alpha);

// Pixel pipeline
void GXSetAlphaCompare(int comp0, u8 ref0, int op, int comp1, u8 ref1);
void GXSetZMode(int enable, int func, int update);
void GXSetZCompLoc(int beforeTex);
void GXSetBlendMode(int type, int src, int dst, int op);
void GXSetColorUpdate(int enable);
void GXSetAlphaUpdate(int enable);
void GXSetDstAlpha(int enable, u8 alpha);
void GXSetCullMode(int mode);
void GXSetFog(int type, f32 startz, f32 endz, f32 nearz, f32 farz, GXColor color);
void GXSetLineWidth(u8 width, int texOffsets);
void GXSetPointSize(u8 size, int texOffsets);
void GXEnableTexOffsets(int coord, int lineEnable, int pointEnable);
// Depth at a screen position (EFB peek, 24-bit; 0xFFFFFF is the far plane).
void GXPeekZ(u16 x, u16 y, u32* z);

// Textures
void GXInitTexObj(GXTexObj* obj, const void* image, u16 width, u16 height, int format, int wrapS, int wrapT, int mipmap);
void GXInitTexObjCI(GXTexObj* obj, const void* image, u16 width, u16 height, int format, int wrapS, int wrapT, int mipmap, u32 tlutName);
void GXInitTexObjLOD(GXTexObj* obj, int minFilt, int magFilt, f32 minLod, f32 maxLod, f32 lodBias, int biasClamp, int edgeLod, int maxAniso);
void GXInitTexObjWrapMode(GXTexObj* obj, int wrapS, int wrapT);
void GXInitTlutObj(GXTlutObj* obj, const void* lut, int format, u16 entries);
void GXLoadTexObj(const GXTexObj* obj, int map);
void GXLoadTlut(const GXTlutObj* obj, u32 tlutName);
void GXInvalidateTexAll();
void* GXGetTexObjData(const GXTexObj* obj);
u16 GXGetTexObjWidth(const GXTexObj* obj);
u16 GXGetTexObjHeight(const GXTexObj* obj);

// Frame buffer copies
void GXSetCopyClear(GXColor color, u32 z);
void GXSetTexCopySrc(u16 left, u16 top, u16 width, u16 height);
void GXSetTexCopyDst(u16 width, u16 height, int format, int mipmap);
void GXCopyTex(void* dest, int clear);
void GXSetDispCopySrc(u16 left, u16 top, u16 width, u16 height);
void GXSetDispCopyDst(u16 width, u16 height);
void GXSetDispCopyYScale(f32 scale);
void GXCopyDisp(void* dest, int clear);
void GXPixModeSync();
void GXDrawDone();
void GXFlush();

// Port specific: memory ranges overwritten by file loads drop cached textures.
void gx_invalidate_memory(const void* start, u32 size);
// Port specific, native widescreen (gx_present.h gx_set_targets): the game keeps drawing a 640x448
// screen and reading it back as such (GXGetViewportv, GXGetProjectionv, GXProject); the GX layer
// draws the 3D view wider (Hor+, the same vertical view) into a wider EFB and keeps the 2D centred.
// gx_ws_on() is false without the option, gx_ws_width() its logical EFB width (640 without it),
// gx_ws_off() the left edge of the centred 640 columns in it ((width - 640) / 2). Game code that
// maps the screen into an EFB copy (the frame copy) asks for these.
bool gx_ws_on();
f32 gx_ws_width();
f32 gx_ws_off();
// Hints for the draws that follow, until gx_ws_hint(GX_WS_HINT_NONE), for 2D the GX layer cannot
// tell apart by itself: a textured full-screen layer that spans the whole wide screen (SNAP), or
// 2D anchored to the 3D view that may reach into the side columns (UNCLIPPED), and HUD that belongs
// to the left or right screen edge (LEFT, RIGHT; game code tags draw commands with hud_edge,
// engine.h): with widescreen_hud=edges moved outward with that edge by the side columns' width (2D
// spanning the whole screen and 3D in the full viewport excepted), with widescreen_hud=center as
// NONE. Nothing without the option.
enum { GX_WS_HINT_NONE = 0, GX_WS_HINT_SNAP = 1, GX_WS_HINT_UNCLIPPED = 2, GX_WS_HINT_LEFT = 3, GX_WS_HINT_RIGHT = 4 };
void gx_ws_hint(int hint);
// Port specific, the button prompts (gx_glyphs.h): set_texture names every TPL image (its chunk's
// name2id name, the image index, its size and the language of the archives loaded), and the
// archive loader offers every message chunk for the one text patch.
void gx_tag_texture(const void* image, u64 name, int index, int width, int height, int language);
void gx_tag_messages(u64 name, void* info, void* codes, int count, int language);
// Port specific, HD font (gx_hdfont.h): set_texture offers every TPL image without mip levels, once
// named, with its format and palette; a font page is rebuilt in the background while the archive
// loads (nothing while hd_font is off).
void gx_prepare_texture(const void* image, int format, int width, int height, const void* tlut, int tlutFormat);
// Port specific, HD texture packs (gx_texstream.h): set_texture offers every TPL image, set up as it
// will be drawn, so a pack's image for it is read in the background while the archive loads. True when
// the pack is known to have one (nothing happens without a pack; with texture_pack_async off only the
// font pages the HD font would rebuild are looked up).
bool gx_prefetch_texture(const GXTexObj* obj, const GXTlutObj* tlut);
// Port specific, frame interpolation (gx_present.h gx_interp_*): exec_cmd names the draw command it
// runs (its function and parameter block; nullptr after it), so the draws it makes can be found
// again in the next frame, and its priority (34 .. 0; photo mode tells the shadow pass, the scene and
// the HUD apart by it), and vsync hands over the camera (view matrix) the frame was drawn with, to
// tell camera cuts. Nothing happens while frame interpolation (or photo mode) does not record.
void gx_interp_cmd(const void* func, const void* data, int prio = -1);
void gx_interp_camera(const f32 (*view)[4]);
