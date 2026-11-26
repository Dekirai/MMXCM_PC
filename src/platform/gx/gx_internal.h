// Internal GX state shared by the GX implementation files.
#pragma once

#include "platform/gx/gx.h"
#include "platform/gl.h"

#include <string>
#include <vector>

namespace gxi {

constexpr int kMaxTexGens = 8;
constexpr int kMaxTevStages = 16;
constexpr int kMaxLights = 8;
constexpr int kEfbWidth = 640;
constexpr int kEfbHeight = 528;  // largest EFB height the hardware supports

struct VtxAttrFmt {
    u8 cnt = 0, type = 0, frac = 0;
};
struct ArrayDesc {
    const u8* base = nullptr;
    u8 stride = 0;
    bool bigEndian = false;
};
struct TexGen {
    u8 type = 0;     // GXTexGenType
    u8 src = 4;      // GXTexGenSrc
    u8 mtx = GX_IDENTITY;
    u8 normalize = 0;
    u8 postMtx = GX_PTIDENTITY;
};
struct ChanCtrl {
    u8 enable = 0, ambSrc = 0, matSrc = 0, diffFn = 0, attnFn = 2;
    u8 lightMask = 0;
};
struct TevStage {
    u8 texCoord = 0xFF, texMap = 0xFF, channel = 0xFF;
    u8 ca = 15, cb = 15, cc = 15, cd = 10;
    u8 cop = 0, cbias = 0, cscale = 0, cclamp = 1, cout = 0;
    u8 aa = 7, ab = 7, ac = 7, ad = 5;
    u8 aop = 0, abias = 0, ascale = 0, aclamp = 1, aout = 0;
    u8 kcsel = 0, kasel = 0;
    u8 rasSwap = 0, texSwap = 0;
};

// Layout of the opaque SDK objects.
struct TexObjData {
    const u8* image;
    u16 width, height;
    u8 format, wrapS, wrapT, mipmap;
    u8 minFilter, magFilter, isCI, pad;
    f32 minLod, maxLod, lodBias;
    u32 tlutName;
};
static_assert(sizeof(TexObjData) <= sizeof(GXTexObj));
struct TlutObjData {
    const u8* lut;
    u16 format;
    u16 entries;
};
static_assert(sizeof(TlutObjData) <= sizeof(GXTlutObj));
struct LightObjData {
    f32 pos[3];
    f32 dir[3];
    f32 a[3];
    f32 k[3];
    u8 color[4];
};
static_assert(sizeof(LightObjData) <= sizeof(GXLightObj));

struct Light {
    f32 pos[4] = {0, 0, 0, 0};
    f32 dir[4] = {0, 0, 0, 0};
    f32 color[4] = {0, 0, 0, 0};
    f32 cosAtt[4] = {1, 0, 0, 0};
    f32 distAtt[4] = {1, 0, 0, 0};
};

struct State {
    // vertex
    u8 vtxDesc[GX_VA_MAX_ATTR] = {};
    VtxAttrFmt vat[8][GX_VA_MAX_ATTR];
    ArrayDesc arrays[GX_VA_MAX_ATTR];
    // transform
    f32 posMtx[10][12] = {};
    f32 nrmMtx[10][12] = {};
    f32 texMtx[10][12] = {};
    f32 proj[16] = {};
    int projType = 0;
    u32 currentMtx = 0;
    f32 viewport[6] = {0, 0, 640, 448, 0, 1};
    int scissor[4] = {0, 0, 640, 448};
    // texgen / lighting
    u8 numTexGens = 1;
    TexGen texGens[kMaxTexGens];
    u8 numChans = 1;
    ChanCtrl chans[4];  // COLOR0, COLOR1, ALPHA0, ALPHA1
    f32 ambColor[2][4] = {};
    f32 matColor[2][4] = {};
    Light lights[kMaxLights];
    // tev
    u8 numTevStages = 1;
    TevStage tev[kMaxTevStages];
    f32 tevColor[4][4] = {};
    f32 kColor[4][4] = {};
    u8 swapTable[4][4] = {{0, 1, 2, 3}, {0, 0, 0, 3}, {1, 1, 1, 3}, {2, 2, 2, 3}};
    // pixel
    u8 alphaComp0 = GX_ALWAYS, alphaRef0 = 0, alphaOp = 0, alphaComp1 = GX_ALWAYS, alphaRef1 = 0;
    u8 zEnable = 1, zFunc = GX_LEQUAL, zUpdate = 1;
    u8 blendType = 0, blendSrc = 1, blendDst = 0, blendOp = 0;
    u8 colorUpdate = 1, alphaUpdate = 1;
    u8 cullMode = GX_CULL_BACK;
    u8 fogType = 0;
    f32 fogA = 0, fogB = 0.5f, fogC = 0;  // the SDK's fog parameters (GXSetFog)
    f32 fogColor[4] = {};
    u8 lineWidth = 6, pointSize = 6;
    u8 lineTexOff = 0, pointTexOff = 0;        // GXTexOffset of GXSetLineWidth/GXSetPointSize
    u8 lineTexEnable = 0, pointTexEnable = 0;  // per-texcoord bits of GXEnableTexOffsets
    u8 drawingPoints = 0;                      // render_draw: current primitive is GX_POINTS
    // textures
    TexObjData texMaps[8] = {};
    bool texMapValid[8] = {};
    TlutObjData tluts[20] = {};
    // copies
    GXColor clearColor = {0, 0, 0, 255};
    u32 clearZ = 0xFFFFFF;
    u16 texCopySrc[4] = {0, 0, 640, 448};
    u16 texCopyDst[2] = {640, 448};
    u8 texCopyFmt = 0;
    u16 dispCopySrc[4] = {0, 0, 640, 448};
};

extern State g;

// Vertex as sent to OpenGL.
struct Vertex {
    f32 pos[3];
    f32 nrm[3];
    f32 clr[2][4];
    f32 tex[8][2];
    f32 mtxIdx;
};

// gx_render.cpp
void render_init();
void render_draw(int primitive, const Vertex* vertices, int count);
// The single-sample EFB framebuffer (colour texture, depth). With MSAA it holds the resolve of the
// multisampled EFB and is current only after efb_resolve().
GLuint efb_framebuffer();
int efb_scale();
// Samples per EFB pixel: 1 without MSAA.
int efb_samples();
// Binds the EFB for drawing: the multisampled one with MSAA.
void efb_bind();
// MSAA: resolves the multisampled EFB's colour into efb_framebuffer() if it changed since the last
// resolve (changes the framebuffer bindings). Nothing without MSAA.
void efb_resolve();
// MSAA: the EFB was drawn into or cleared outside render_draw (the next read resolves it again).
void efb_changed();
// Depth (0..1) of the EFB pixel (x, y) in GL coordinates at the internal resolution (GXPeekZ). With
// MSAA the nearest of the pixel's samples.
f32 efb_depth(int x, int y);
// Native widescreen: the logical EFB width (640 without it, kGxWideWidth with it) and the left edge
// of the centred 640 columns in it.
int efb_width();
int ws_off();
// The EFB's colour was cleared (a copy's clear): native widescreen's test for 2D over a 3D view.
void efb_cleared();
// Copies the EFB rectangle (x, y, w, h; logical EFB coordinates) into dstFbo through the
// hardware's copy path: optional vertical copy filter and the copy format's quantisation
// (fmt = GXTexFmt, -1 for the display copy); flip puts the top row at texture row 0. Resolves
// the EFB first with MSAA.
void efb_copy_pass(GLuint dstFbo, int x, int y, int w, int h, bool flip, int fmt, bool filter);

// gx_shader.cpp
struct ShaderProgram {
    GLuint program = 0;
    GLint uPosMtx = -1, uNrmMtx = -1, uTexMtx = -1, uProj = -1;
    GLint uTevColor = -1, uKColor = -1, uAmb = -1, uMat = -1;
    GLint uLightPos = -1, uLightDir = -1, uLightColor = -1, uLightCos = -1, uLightDist = -1;
    GLint uAlphaRef = -1, uFog = -1, uFogColor = -1, uTexMtxIdx = -1, uGuard = -1;
    GLint uSampler[8] = {-1, -1, -1, -1, -1, -1, -1, -1};
};
const ShaderProgram& shader_for_state();

// gx_texture.cpp
GLuint texture_get(int map);
void texture_copy_efb(void* dest, int srcX, int srcY, int srcW, int srcH, int dstW, int dstH, int fmt);
void texture_invalidate(const void* start, u32 size);
// gx_tag_texture tagged an image as a button prompt page: a cached texture of it is checked again.
void texture_tagged(const void* image);
// A GX texture (level 0) as RGBA, rows top-down (the cache's decoder; --glyph-sheet).
void texture_decode(const u8* src, int fmt, int w, int h, const u8* lut, int lutFmt, std::vector<u32>& out);
void texture_new_frame();
// gx_set_scale: every EFB copy texture is reallocated at the new scale with its old contents.
// Native widescreen switched (oldWidth != newWidth, logical EFB widths): a copy of the whole old
// EFB becomes one of the whole new EFB with the old picture in its centre.
void texture_rescale_efb_copies(int oldScale, int newScale, int oldWidth, int newWidth);
// Native widescreen (render_draw): the image is an EFB copy, or the texture of a full-screen 2D layer
// that spans the wide screen (the game's "white" panels and the few textured layers gx_tag_texture
// names): always, or only over a 3D view (gx_render.cpp over_3d; on a 2D screen the layer stays
// with the 4:3 picture). set_texture tags every TPL
// image with its chunk's name and image index (texture_name, "" for other images; --trace-gx prints
// it).
enum TextureSnap { kSnapNever, kSnapAlways, kSnapOver3d };
bool texture_is_efb_copy(const void* image);
int texture_snap(const void* image);
const char* texture_name(const void* image);
void texture_tag_name(const void* image, std::string name, int snap);
void texture_untag_names(const void* start, u32 size);

}  // namespace gxi
