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
// The display copy of the EFB into the framebuffer dstFbo (GXCopyDisp without its clear; the
// deflicker filter when it is on).
void display_copy(GLuint dstFbo);

// Frame interpolation (gx_interp.cpp): the render state of gx_render.cpp that decides how a draw is
// placed (native widescreen), which a replayed frame starts from and gives back.
struct RenderCounters {
    u32 clears = 0, wideDrawn = 0, screen2d = 0, sidesDrawn = 0;
    int hint = 0;
};
RenderCounters render_counters();
void set_render_counters(const RenderCounters& c);
// The EFB (colour and depth, multisampled with MSAA) saved at a frame boundary and put back. A frame
// whose display copy cleared the whole EFB (colour and depth: vsync's usual copy) keeps the clear
// values only and is put back with the same clear; any other is copied into renderbuffers of the
// EFB's formats and sample count.
struct EfbSnapshot {
    GLuint fbo = 0, color = 0, depth = 0;
    int w = 0, h = 0, samples = 0;
    bool valid = false;
    bool cleared = false;
    GXColor clearColor = {0, 0, 0, 255};
    u32 clearZ = 0xFFFFFF;
};
void efb_save(EfbSnapshot& s, bool cleared);
bool efb_load(const EfbSnapshot& s);  // false: saved at another size or sample count
void efb_snapshot_free(EfbSnapshot& s);
// The display copy of an in-between frame (its own framebuffer of the display copy's size), and the
// framebuffer dropped (frame interpolation switched off).
GLuint interp_xfb_framebuffer();
void interp_targets_free();

// gx_interp.cpp: recording of each frame's draws and copies while frame interpolation is on
// (g_interpRecord), and their replay for an in-between frame (g_interpReplay: render_draw and the
// copies record nothing, EFB copies go to replay textures, gx_texture.cpp).
extern bool g_interpRecord;
extern bool g_interpReplay;
void interp_draw(int primitive, const Vertex* v, int count);
void interp_copy(void* dest, int clear);
// The frame's display copy was made; cleared: it cleared the whole EFB (colour and depth).
void interp_frame_end(bool cleared);
void interp_movie();
void interp_reset();
// gx.cpp: GXCopyTex without the recording
void copy_tex(void* dest, int clear);
// gx_render.cpp, frame interpolation's vertex buffers: frame_buffer_begin starts the buffer of the
// frame recorded next (returns its index, 0..2); while recording, render_draw puts each draw's GL
// vertices into it and tells interp_uploaded where (first and count in GL vertices, after GX_QUADS
// became triangles; placed: the widescreen placement moved them, a replay cannot use them). A
// replayed draw passes its vertices' place in g_replaySource (nullptr: render_draw uploads the
// vertices it is given): drawn from that buffer and, with prevBuf >= 0, its positions and normals
// blended on the GPU from the frame before's (t: 0 the frame before, 1 the last; the blended vertex
// shader is the one built while g_vertexBlend is set, gx_shader.cpp).
struct ReplaySource {
    int buf = -1;
    u32 first = 0;
    int n = 0;
    int prevBuf = -1;
    u32 prevFirst = 0;
    f32 t = 1.0f;
};
extern const ReplaySource* g_replaySource;
extern bool g_vertexBlend;
int frame_buffer_begin();
void frame_buffers_free();
void interp_uploaded(int buf, u32 first, int n, bool placed);

// gx_shader.cpp
struct ShaderProgram {
    GLuint program = 0;
    GLint uPosMtx = -1, uNrmMtx = -1, uTexMtx = -1, uProj = -1;
    GLint uTevColor = -1, uKColor = -1, uAmb = -1, uMat = -1;
    GLint uLightPos = -1, uLightDir = -1, uLightColor = -1, uLightCos = -1, uLightDist = -1;
    GLint uAlphaRef = -1, uFog = -1, uFogColor = -1, uTexMtxIdx = -1, uGuard = -1;
    GLint uVertBlend = -1;  // the blended vertex shader (frame interpolation, g_vertexBlend)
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
// Frame interpolation: the texture frame counter (texture_new_frame), the start and end of a replay
// (EFB copies then go to replay textures; a copy texture the recorded frame overwrote is sampled as
// it was before that copy until the replay makes its own), and the textures made for it dropped.
u32 texture_frame();
void texture_replay_begin(u32 frame);
void texture_replay_end();
void texture_interp_free();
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
