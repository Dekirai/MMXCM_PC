// OpenGL backend: embedded frame buffer (EFB), draw submission and the
// display copy (XFB) that is presented to the window.
#include "platform/gx/gx_internal.h"
#include "platform/gx/gx_present.h"
#include "platform/host.h"
#include "platform/perf.h"

#include "common/log.h"

#include <SDL3/SDL_video.h>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <vector>

#ifndef GL_MAX_TEXTURE_MAX_ANISOTROPY_EXT
#define GL_MAX_TEXTURE_MAX_ANISOTROPY_EXT 0x84FF
#endif

using namespace gxi;

namespace {

constexpr int kEfbW = 640;
constexpr int kEfbH = 448;
// GX clips points and lines only against a guard band, not the viewport: a
// point whose centre leaves the viewport is still drawn where it reaches into
// the scissor box. The GL viewport is widened by this many EFB pixels on each
// side (more than the largest point/line half size, 255/12) and clip x/y are
// scaled down to match, so window coordinates stay the same.
constexpr f32 kGuardBand = 64.0f;

GLuint g_efbFbo = 0, g_efbColor = 0, g_efbDepth = 0;
GLuint g_xfbFbo = 0, g_xfbColor = 0;
// Frame interpolation: the display copy of an in-between frame, and whether gx_present shows it
GLuint g_interpFbo = 0, g_interpColor = 0;
int g_interpW = 0, g_interpH = 0;
bool g_presentInterp = false;
GLuint g_vao = 0, g_vbo = 0;
int g_scale = 2;
// Native widescreen (gx_set_targets_w): the logical width of the EFB, the display copy and
// full-screen EFB copies (kEfbW, or a wider one: kGxWideWidth for 16:9, up to kGxMaxWideWidth), and
// the left edge of the game's centred 640 columns in it.
// The game keeps drawing a 640x448 screen; render_draw places each draw in the wider EFB.
int g_efbW = kEfbW;
int g_off = 0;
int g_hint = GX_WS_HINT_NONE;  // gx_ws_hint
// 2D over a 3D view (over_3d): EFB colour clears so far (the copies' clears: a frame, or a pass drawn
// for a texture), the count at the last perspective 3D draw in the full viewport (kWide), and at the
// last opaque cover of the whole screen (a menu's background, a fade at its end: a 2D screen until
// the next clear, even with 3D drawn after it); and the count at the last draw that can reach the
// side columns (any placement but kCenter), so a menu's background can blank them (blank_sides)
u32 g_clears = 0, g_wideDrawn = 0xFFFFFFFFu, g_screen2d = 0xFFFFFFFFu, g_sidesDrawn = 0xFFFFFFFFu;

bool over_3d() { return g_wideDrawn == g_clears && g_screen2d != g_clears; }

bool g_xfbValid = false;
bool g_displayFilter = false;
std::vector<Vertex> g_triangles;

// Frame interpolation: while frames are recorded, every draw puts its GL vertices into the buffer of
// its frame (three in turn: the frame being recorded, the last one and the one before it, which the
// replays between the last two frames draw from), so a replay uploads no vertices of its own (only
// the 2D draws it blends on the CPU), and a mesh found in both frames blends its positions and
// normals on the GPU. Capacity and use in vertices; a frame that needs more than its buffer holds
// draws the rest as usual (the next frames' buffers are a quarter larger than it needed).
// (vao: the Vertex layout from the buffer's start, draws pick their vertices with the first vertex of
// glDrawArrays; map: the persistent mapping, see below; fence: set when the frame two after it began,
// all its replays queued)
struct FrameBuffer {
    GLuint vbo = 0, vao = 0;
    Vertex* map = nullptr;
    size_t cap = 0, used = 0;
    GLsync fence = nullptr;
};
FrameBuffer g_frameBufs[3];
int g_frameBuf = 0;
size_t g_frameCap = 0, g_frameWanted = 0;
GLuint g_interpVao = 0;

// Persistent mapped vertex buffers (OpenGL 4.4 / ARB_buffer_storage, checked at render_init): draws
// write their GL vertices straight into memory the GPU reads (the frame buffers above, and a ring for
// every other draw), with fences so nothing a queued draw still reads is overwritten. Without them
// glBufferData / glBufferSubData as before; the GPU gets the same vertices either way. (Large
// glBufferSubData / glBufferData calls made the driver copy every vertex and wait for its own
// thread.)
bool g_persistent = false;
constexpr GLbitfield kPersistentFlags = GL_MAP_WRITE_BIT | GL_MAP_PERSISTENT_BIT | GL_MAP_COHERENT_BIT;
// The ring: kRingSegments segments, each with a fence set once every draw that reads it is queued
// (when the writing has left it) and waited for when the writing comes back (a lap holds about three
// frames of the busiest scenes).
constexpr u32 kRingVertices = 1u << 18;
constexpr int kRingSegments = 8;
constexpr u32 kSegmentVertices = kRingVertices / kRingSegments;
struct StreamRing {
    GLuint vbo = 0, vao = 0;
    Vertex* map = nullptr;
    u32 pos = 0;   // the next free vertex
    int seg = 0;   // the segment being written
    u32 left = 0;  // segments the last reservation ran through (bits): fenced after its draw
    GLsync fence[kRingSegments] = {};
};
StreamRing g_ring;

void set_fence(GLsync& f) {
    if (f) gl.DeleteSync(f);
    f = gl.FenceSync(GL_SYNC_GPU_COMMANDS_COMPLETE, 0);
}

void wait_fence(GLsync& f) {
    if (!f) return;
    // (set a frame or more before: as a rule long signalled)
    gl.ClientWaitSync(f, GL_SYNC_FLUSH_COMMANDS_BIT, 1000000000ull);
    gl.DeleteSync(f);
    f = nullptr;
}

void drop_fence(GLsync& f) {
    if (f) gl.DeleteSync(f);
    f = nullptr;
}

// The draw of the last ring reservation is queued: the fences of the segments it ran through (a fence
// set before the draw would not cover it, and the writing would overwrite its vertices there on the
// next lap while the GPU may still read them).
void ring_drawn() {
    StreamRing& r = g_ring;
    for (int s = 0; r.left; ++s) {
        if (!(r.left & (1u << s))) continue;
        set_fence(r.fence[s]);
        r.left &= ~(1u << s);
    }
}

// Room for n (1..kRingVertices) vertices in the ring: the first of them. A draw may run over segment
// boundaries (one of quads has up to 98298 GL vertices, almost three segments): the segments it
// starts in and runs through get their fences after it (ring_drawn), the one it ends in when a later
// draw leaves that.
u32 ring_reserve(u32 n) {
    StreamRing& r = g_ring;
    ring_drawn();  // (a reservation that was not drawn)
    if (r.pos + n > kRingVertices) {
        // (the rest of the ring is left out this lap: every draw that reads this segment is queued)
        set_fence(r.fence[r.seg]);
        r.seg = 0;
        r.pos = 0;
        wait_fence(r.fence[0]);
    }
    const int last = static_cast<int>((r.pos + n - 1) / kSegmentVertices);
    while (r.seg != last) {
        r.left |= 1u << r.seg;
        ++r.seg;
        wait_fence(r.fence[r.seg]);
    }
    const u32 first = r.pos;
    r.pos += n;
    return first;
}

// A draw's GL vertices into dst: the vertices, or the triangles of its quads (0 1 2, 0 2 3).
void put_vertices(Vertex* dst, const Vertex* v, int count, bool quads) {
    if (!quads) {
        std::memcpy(dst, v, sizeof(Vertex) * static_cast<size_t>(count));
        return;
    }
    for (int i = 0; i + 3 < count; i += 4, dst += 6) {
        dst[0] = v[i];
        dst[1] = v[i + 1];
        dst[2] = v[i + 2];
        dst[3] = v[i];
        dst[4] = v[i + 2];
        dst[5] = v[i + 3];
    }
}

// The interpolation vertex array's attributes: the Vertex layout from vbo at vertex first and, with
// prevVbo, the positions and normals of prevVbo at prevFirst as attributes 13 and 14 (the blended
// vertex shader, gx_shader.cpp).
void interp_layout(GLuint vbo, u32 first, GLuint prevVbo, u32 prevFirst) {
    const GLsizei stride = sizeof(Vertex);
    const auto at = [](u32 v, size_t offset) { return reinterpret_cast<void*>(static_cast<std::uintptr_t>(v) * sizeof(Vertex) + offset); };
    gl.BindVertexArray(g_interpVao);
    gl.BindBuffer(GL_ARRAY_BUFFER, vbo);
    gl.VertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, at(first, offsetof(Vertex, pos)));
    gl.VertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride, at(first, offsetof(Vertex, nrm)));
    gl.VertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, stride, at(first, offsetof(Vertex, clr)));
    gl.VertexAttribPointer(3, 4, GL_FLOAT, GL_FALSE, stride, at(first, offsetof(Vertex, clr) + 16));
    for (int i = 0; i < 8; ++i)
        gl.VertexAttribPointer(4 + i, 2, GL_FLOAT, GL_FALSE, stride, at(first, offsetof(Vertex, tex) + i * 8));
    gl.VertexAttribPointer(12, 1, GL_FLOAT, GL_FALSE, stride, at(first, offsetof(Vertex, mtxIdx)));
    if (prevVbo) {
        gl.BindBuffer(GL_ARRAY_BUFFER, prevVbo);
        gl.VertexAttribPointer(13, 3, GL_FLOAT, GL_FALSE, stride, at(prevFirst, offsetof(Vertex, pos)));
        gl.VertexAttribPointer(14, 3, GL_FLOAT, GL_FALSE, stride, at(prevFirst, offsetof(Vertex, nrm)));
        gl.EnableVertexAttribArray(13);
        gl.EnableVertexAttribArray(14);
    } else {
        gl.DisableVertexAttribArray(13);
        gl.DisableVertexAttribArray(14);
    }
}

// MSAA (msaa > 1): every draw and clear goes to a multisampled EFB of the same size; the EFB above
// (g_efbFbo) then holds its resolve, made before each read of the EFB: texture copies
// (efb_copy_pass, texture_copy_efb), the display copy (resolved straight into the XFB) and Z
// peeks (efb_depth). Without MSAA none of this exists and every path is the single-sample one.
struct MsTargets {
    GLuint fbo = 0, color = 0, depth = 0;
};
MsTargets g_ms;
int g_samples = 1;
bool g_msDirty = false;  // the multisampled EFB changed since its last resolve into g_efbFbo

// Multisample textures (not renderbuffers) for both attachments: efb_depth reads the depth samples
// in a shader, and textures on both keep the attachments' sample counts and locations equal.
bool create_ms(int w, int h, int samples, MsTargets& t) {
    gl.GenFramebuffers(1, &t.fbo);
    glGenTextures(1, &t.color);
    glGenTextures(1, &t.depth);
    glBindTexture(GL_TEXTURE_2D_MULTISAMPLE, t.color);
    gl.TexImage2DMultisample(GL_TEXTURE_2D_MULTISAMPLE, samples, GL_RGBA8, w, h, GL_TRUE);
    glBindTexture(GL_TEXTURE_2D_MULTISAMPLE, t.depth);
    gl.TexImage2DMultisample(GL_TEXTURE_2D_MULTISAMPLE, samples, GL_DEPTH_COMPONENT24, w, h, GL_TRUE);
    glBindTexture(GL_TEXTURE_2D_MULTISAMPLE, 0);
    gl.BindFramebuffer(GL_FRAMEBUFFER, t.fbo);
    gl.FramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D_MULTISAMPLE, t.color, 0);
    gl.FramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D_MULTISAMPLE, t.depth, 0);
    return gl.CheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE;
}

void delete_ms(MsTargets& t) {
    if (t.fbo) gl.DeleteFramebuffers(1, &t.fbo);
    if (t.color) glDeleteTextures(1, &t.color);
    if (t.depth) glDeleteTextures(1, &t.depth);
    t = MsTargets{};
}

// MSAA: the multisampled EFB resolved into g_efbFbo: colour (each pixel the average of its
// samples), or colour and depth (gx_set_targets only, to carry the contents over; a depth resolve
// is implementation-defined, efb_depth reads the samples itself). A blit ignores the colour mask on
// most drivers, not on all: every channel is written so a copy made while the game has colour
// updates off still sees the picture.
void resolve(GLbitfield buffers) {
    const int w = g_efbW * g_scale, h = kEfbH * g_scale;
    glDisable(GL_SCISSOR_TEST);
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    if (buffers & GL_DEPTH_BUFFER_BIT) glDepthMask(GL_TRUE);
    gl.BindFramebuffer(GL_READ_FRAMEBUFFER, g_ms.fbo);
    gl.BindFramebuffer(GL_DRAW_FRAMEBUFFER, g_efbFbo);
    gl.BlitFramebuffer(0, 0, w, h, 0, 0, w, h, buffers, GL_NEAREST);
    g_msDirty = false;
}

// MSAA: OpenGL errors, logged (8 at most; an error can come from any GL call since the last check).
// glGetError waits for the driver's thread (NVIDIA's threaded optimisation), so the display copies
// check only in the first frames after a change of the render targets (g_errorChecks), the Z peek
// after its readback (which waits anyway), and nothing checks once 8 are logged.
int g_errorChecks = 0;  // display copies left that check for OpenGL errors
void check_gl_errors() {
    static int reported = 0;
    while (reported < 8) {
        const GLenum e = glGetError();
        if (e == GL_NO_ERROR) return;
        log_warn("OpenGL error 0x%04X since the last check (MSAA %dx, internal resolution %dx)", e, g_samples,
                 g_scale);
        ++reported;
    }
}

void create_targets() {
    int w = g_efbW * g_scale, h = kEfbH * g_scale;
    if (!g_efbFbo) {
        gl.GenFramebuffers(1, &g_efbFbo);
        glGenTextures(1, &g_efbColor);
        gl.GenRenderbuffers(1, &g_efbDepth);
        gl.GenFramebuffers(1, &g_xfbFbo);
        glGenTextures(1, &g_xfbColor);
    }
    glBindTexture(GL_TEXTURE_2D, g_efbColor);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    gl.BindRenderbuffer(GL_RENDERBUFFER, g_efbDepth);
    gl.RenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, w, h);
    gl.BindFramebuffer(GL_FRAMEBUFFER, g_efbFbo);
    gl.FramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, g_efbColor, 0);
    gl.FramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, g_efbDepth);
    if (gl.CheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) log_error("EFB framebuffer incomplete");
    glClearColor(0, 0, 0, 1);
    glClearDepth(1.0);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glBindTexture(GL_TEXTURE_2D, g_xfbColor);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    gl.BindFramebuffer(GL_FRAMEBUFFER, g_xfbFbo);
    gl.FramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, g_xfbColor, 0);
    glClear(GL_COLOR_BUFFER_BIT);
    gl.BindFramebuffer(GL_FRAMEBUFFER, g_efbFbo);
}

GLenum blend_factor(int f, bool src) {
    switch (f) {
    case 0: return GL_ZERO;
    case 1: return GL_ONE;
    case 2: return src ? GL_DST_COLOR : GL_SRC_COLOR;
    case 3: return src ? GL_ONE_MINUS_DST_COLOR : GL_ONE_MINUS_SRC_COLOR;
    case 4: return GL_SRC_ALPHA;
    case 5: return GL_ONE_MINUS_SRC_ALPHA;
    case 6: return GL_DST_ALPHA;
    default: return GL_ONE_MINUS_DST_ALPHA;
    }
}

GLenum logic_op(int op) {
    static const GLenum ops[16] = {GL_CLEAR,        GL_AND,  GL_AND_REVERSE, GL_COPY,  GL_AND_INVERTED, GL_NOOP,
                                   GL_XOR,          GL_OR,   GL_NOR,         GL_EQUIV, GL_INVERT,       GL_OR_REVERSE,
                                   GL_COPY_INVERTED, GL_OR_INVERTED, GL_NAND, GL_SET};
    return ops[op & 15];
}

// vp / sc / proj: the draw's viewport, scissor and projection (the game's own, or with native
// widescreen the ones render_draw placed it with)
void apply_pixel_state(const f32* vp, const int* sc) {
    int s = g_scale;
    glViewport(static_cast<GLint>((vp[0] - kGuardBand) * s),
               static_cast<GLint>((kEfbH - (vp[1] + vp[3]) - kGuardBand) * s),
               static_cast<GLsizei>((vp[2] + 2.0f * kGuardBand) * s), static_cast<GLsizei>((vp[3] + 2.0f * kGuardBand) * s));
    glDepthRange(vp[4], vp[5]);
    glEnable(GL_SCISSOR_TEST);
    glScissor(sc[0] * s, (kEfbH - (sc[1] + sc[3])) * s, sc[2] * s, sc[3] * s);

    if (g.zEnable) {
        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_NEVER + (g.zFunc & 7));
        glDepthMask(g.zUpdate ? GL_TRUE : GL_FALSE);
    } else {
        glDisable(GL_DEPTH_TEST);
        glDepthMask(GL_FALSE);
    }
    // The game keeps GXInit's GX_PF_RGB8_Z24 EFB: it has no alpha channel, so alpha writes are
    // dropped and EFB copies / destination alpha read 0xFF (the clear alpha of 255 stays in the GL EFB).
    glColorMask(g.colorUpdate, g.colorUpdate, g.colorUpdate, GL_FALSE);

    glDisable(GL_COLOR_LOGIC_OP);
    switch (g.blendType) {
    case 1:
        glEnable(GL_BLEND);
        gl.BlendEquationSeparate(GL_FUNC_ADD, GL_FUNC_ADD);
        gl.BlendFuncSeparate(blend_factor(g.blendSrc, true), blend_factor(g.blendDst, false),
                             blend_factor(g.blendSrc, true), blend_factor(g.blendDst, false));
        break;
    case 2:
        glDisable(GL_BLEND);
        glEnable(GL_COLOR_LOGIC_OP);
        glLogicOp(logic_op(g.blendOp));
        break;
    case 3:
        glEnable(GL_BLEND);
        gl.BlendEquationSeparate(GL_FUNC_REVERSE_SUBTRACT, GL_FUNC_REVERSE_SUBTRACT);
        gl.BlendFuncSeparate(GL_ONE, GL_ONE, GL_ONE, GL_ONE);
        break;
    default: glDisable(GL_BLEND); break;
    }

    // GX treats clockwise primitives as front facing.
    switch (g.cullMode) {
    case GX_CULL_FRONT:
        glEnable(GL_CULL_FACE);
        glCullFace(GL_BACK);
        break;
    case GX_CULL_BACK:
        glEnable(GL_CULL_FACE);
        glCullFace(GL_FRONT);
        break;
    case GX_CULL_ALL:
        glEnable(GL_CULL_FACE);
        glCullFace(GL_FRONT_AND_BACK);
        break;
    default: glDisable(GL_CULL_FACE); break;
    }
}

void upload_uniforms(const ShaderProgram& p, const f32* proj, const f32* vp) {
    gl.Uniform4fv(p.uPosMtx, 30, &g.posMtx[0][0]);
    gl.Uniform4fv(p.uNrmMtx, 30, &g.nrmMtx[0][0]);
    gl.Uniform4fv(p.uTexMtx, 30, &g.texMtx[0][0]);
    gl.Uniform4fv(p.uProj, 4, proj);
    gl.Uniform4fv(p.uTevColor, 4, &g.tevColor[0][0]);
    gl.Uniform4fv(p.uKColor, 4, &g.kColor[0][0]);
    gl.Uniform4fv(p.uAmb, 2, &g.ambColor[0][0]);
    gl.Uniform4fv(p.uMat, 2, &g.matColor[0][0]);
    f32 pos[8][4], dir[8][4], col[8][4], cs[8][4], ds[8][4];
    for (int i = 0; i < 8; ++i) {
        std::memcpy(pos[i], g.lights[i].pos, sizeof(pos[i]));
        std::memcpy(dir[i], g.lights[i].dir, sizeof(dir[i]));
        std::memcpy(col[i], g.lights[i].color, sizeof(col[i]));
        std::memcpy(cs[i], g.lights[i].cosAtt, sizeof(cs[i]));
        std::memcpy(ds[i], g.lights[i].distAtt, sizeof(ds[i]));
    }
    gl.Uniform4fv(p.uLightPos, 8, &pos[0][0]);
    gl.Uniform4fv(p.uLightDir, 8, &dir[0][0]);
    gl.Uniform4fv(p.uLightColor, 8, &col[0][0]);
    gl.Uniform4fv(p.uLightCos, 8, &cs[0][0]);
    gl.Uniform4fv(p.uLightDist, 8, &ds[0][0]);
    gl.Uniform4f(p.uAlphaRef, static_cast<f32>(g.alphaRef0), static_cast<f32>(g.alphaRef1), 0, 0);
    gl.Uniform4f(p.uFog, g.fogA, g.fogB, g.fogC, 0.0f);
    gl.Uniform4fv(p.uFogColor, 1, g.fogColor);
    gl.Uniform4f(p.uGuard, vp[2] / (vp[2] + 2.0f * kGuardBand), vp[3] / (vp[3] + 2.0f * kGuardBand), 0.0f, 0.0f);
}

// GXInit loads the render mode's copy filter (GXSetCopyFilter with vfilter
// 8,8,10,12,10,8,8 in every mode of this game) and GXSetCopyClamp(top |
// bottom); the game never changes them. An EFB copy mixes the line above, the
// line and the line below 16:32:16 >> 6 (Dolphin TextureConverterShaderGen,
// "verified on hardware"), with the rows clamped to the copy rectangle, and
// then encodes the copy format.
const char* kCopyVs = R"(#version 330 core
void main() {
    vec2 p = vec2(float((gl_VertexID << 1) & 2), float(gl_VertexID & 2));
    gl_Position = vec4(p * 2.0 - 1.0, 0.0, 1.0);
}
)";
const char* kCopyFs = R"(#version 330 core
uniform sampler2D uEfb;
uniform vec4 uRect;   // copy rectangle in EFB texels, GL rows (bottom-up): x, y, w, h
uniform int uLine;    // texels per EFB line (render scale)
uniform int uFlip;    // 1: output row 0 = top row of the rectangle (texture copies)
uniform int uFmt;     // GXTexFmt of a texture copy, -1 = display copy
uniform int uFilter;  // apply the vertical copy filter
out vec4 o;
vec3 row(ivec4 r, int x, int y) {
    y = clamp(y, r.y, r.y + r.w - 1);
    return floor(texelFetch(uEfb, ivec2(x, y), 0).rgb * 255.0 + 0.5);
}
void main() {
    ivec4 r = ivec4(uRect);
    ivec2 d = ivec2(gl_FragCoord.xy);
    int x = r.x + d.x;
    int y = uFlip != 0 ? r.y + r.w - 1 - d.y : r.y + d.y;
    vec3 c = row(r, x, y);
    if (uFilter != 0)
        c = floor((row(r, x, y + uLine) * 16.0 + c * 32.0 + row(r, x, y - uLine) * 16.0) / 64.0);
    if (uFmt == 5) {  // GX_TF_RGB5A3 from the RGB8 EFB: alpha 255 -> RGB555, sampled as (v << 3) | (v >> 2)
        vec3 v = floor(c / 8.0);
        c = v * 8.0 + floor(v / 4.0);
    }
    o = vec4(c / 255.0, 1.0);
}
)";
// MSAA Z peek: the nearest depth sample of one pixel (efb_depth).
const char* kPeekFs = R"(#version 330 core
uniform sampler2DMS uDepth;
uniform vec4 uPos;    // the pixel, GL coordinates
uniform int uSamples;
out vec4 o;
void main() {
    ivec2 p = ivec2(uPos.xy);
    float z = texelFetch(uDepth, p, 0).r;
    for (int i = 1; i < uSamples; ++i) z = min(z, texelFetch(uDepth, p, i).r);
    o = vec4(z, 0.0, 0.0, 1.0);
}
)";

// ---- native widescreen: where render_draw puts a draw in the wider EFB
//
// The game draws a 640x448 screen. With native widescreen the EFB is g_efbW wide and the game's
// centred 640 columns start at g_off. Hor+: the 3D view keeps its vertical field of view and its
// focal length in pixels, so a 3D point the game projects to x (GXProject: the game never sees the
// wider EFB) lands at x + g_off, and 2D drawn at x stays aligned with it there. Each draw gets one
// placement, from the projection, the viewport and (2D) its textures:
//   wide       3D in the full viewport: the whole wide EFB, the same view widened at the sides
//   center     2D with a texture (menus, HUD, logos, title and chapter cards), snap panels that
//              reach past a screen edge, and 3D in a sub viewport (the minimap window): moved into
//              the centre, clipped to it like a 4:3 screen
//   unclipped  as center, not clipped to it: 2D over a 3D view (over_3d; what slides past the 4:3
//              edge goes on over the side columns) and gx_ws_hint (2D anchored to the 3D view)
//   snap       2D panels of the game's "white" texture, untextured 2D and the full-screen textured
//              layers named in gx_tag_texture (fades, flashes, letterbox bars, shades): a vertex
//              at a screen edge moves to the wide EFB's edge, every other one into the centre; the
//              corners of shapes that are not upright rectangles move into the centre as well
//   copy       2D sampling an EFB copy (blur, glare, focus, heat haze): as snap, and the texture
//              coordinates follow so the copy stays screen-locked; the whole copy turned on a quad
//              (the encounter swirl) is drawn as the whole wide copy turned
//   stretch    a single upright quad from edge to edge of either kind: stretched over the wide EFB
// HUD anchored to a screen edge (gx_ws_hint LEFT / RIGHT, honoured with widescreen_hud=edges or 16:9
// only): a 2D draw that does not span the whole screen is placed unclipped and moved with its edge
// by the side columns' width (shift: -g_off left, so the game's x 0 is the wide EFB's x 0; +g_off
// right; 16:9: at most the 107 columns of a centred 16:9 area);
// a sub viewport (the minimap window) moves the same way, clipped to the moved 640 columns. Draws
// that span the whole screen (fades, bands) and 3D in the full viewport keep the placements above.
// (Reached only with the option on: off, every draw goes through the original path.)
enum WideClass { kWide, kCenter, kUnclipped, kSnap, kCopy, kStretch };
const char* const kWideClassNames[] = {"wide", "center", "unclipped", "snap", "copy", "stretch"};

struct Placement {
    f32 vp[6];
    int sc[4];
    f32 proj[16];
    int cls;
    int shift;   // HUD anchored to a screen edge: logical pixels added to the centred placement
    bool blank;  // the side columns go back to the clear colour first (blank_sides)
};
std::vector<Vertex> g_wideVertices;
std::vector<f32> g_wideX, g_wideY;
std::vector<u8> g_wideKeep;

// The textures a 2D draw samples: 0 none or only snap textures, 1 an EFB copy as well, 2 another one.
int texture_kind() {
    int kind = 0;
    for (int i = 0; i < g.numTevStages; ++i) {
        const TevStage& st = g.tev[i];
        if (st.texMap == 0xFF || !g.texMapValid[st.texMap & 7]) continue;
        const u8* image = g.texMaps[st.texMap & 7].image;
        if (!image) continue;
        const int snap = texture_snap(image);
        if (texture_is_efb_copy(image))
            kind = 1;
        else if (snap != kSnapAlways && !(snap == kSnapOver3d && over_3d()))
            return 2;
    }
    return kind;
}

// The shapes of a draw: f(first, n, fan) for each quad (n = 4 vertices from first), triangle (3;
// strips and fans as their triangles, a fan's (fan = true) as vertex 0, first and first + 1) and
// line (2; strips as their lines). Points are not shapes here.
template <typename F>
void for_each_shape(int primitive, int count, F f) {
    switch (primitive & 0xF8) {
    case GX_QUADS:
        for (int i = 0; i + 3 < count; i += 4) f(i, 4, false);
        break;
    case GX_TRIANGLES:
        for (int i = 0; i + 2 < count; i += 3) f(i, 3, false);
        break;
    case GX_TRIANGLESTRIP:
        for (int i = 0; i + 2 < count; ++i) f(i, 3, false);
        break;
    case GX_TRIANGLEFAN:
        for (int i = 1; i + 1 < count; ++i) f(i, 3, true);
        break;
    case GX_LINES:
        for (int i = 0; i + 1 < count; i += 2) f(i, 2, false);
        break;
    case GX_LINESTRIP:
        for (int i = 0; i + 1 < count; ++i) f(i, 2, false);
        break;
    default: break;
    }
}

// The draw reaches both edges of the 640x448 screen (2D in the full viewport): a full width panel,
// which a HUD anchor does not move.
bool spans_screen(const Vertex* v, int count) {
    f32 x0 = 1e30f, x1 = -1e30f;
    for (int i = 0; i < count; ++i) {
        const int m = static_cast<int>(v[i].mtxIdx + 0.5f);
        if (m < 0 || m >= 10) return false;
        const f32* r = g.posMtx[m];
        const f32 x = r[0] * v[i].pos[0] + r[1] * v[i].pos[1] + r[2] * v[i].pos[2] + r[3];
        const f32 gx = (g.proj[0] * x + g.proj[3] + 1.0f) * 320.0f;
        x0 = std::min(x0, gx);
        x1 = std::max(x1, gx);
    }
    return x0 <= 1.0f && x1 >= 639.0f;
}

// A single quad over the whole 640x448 screen (2D in the full viewport).
bool whole_screen_quad(int primitive, const Vertex* v, int count) {
    if ((primitive & 0xF8) != GX_QUADS || count != 4) return false;
    f32 x0 = 1e30f, x1 = -1e30f, y0 = 1e30f, y1 = -1e30f;
    for (int i = 0; i < count; ++i) {
        const int m = static_cast<int>(v[i].mtxIdx + 0.5f);
        if (m < 0 || m >= 10) return false;
        const f32* r = g.posMtx[m];
        const f32 x = r[0] * v[i].pos[0] + r[1] * v[i].pos[1] + r[2] * v[i].pos[2] + r[3];
        const f32 y = r[4] * v[i].pos[0] + r[5] * v[i].pos[1] + r[6] * v[i].pos[2] + r[7];
        const f32 gx = (g.proj[0] * x + g.proj[3] + 1.0f) * 320.0f;
        const f32 gy = (1.0f - (g.proj[5] * y + g.proj[7])) * 224.0f;
        x0 = std::min(x0, gx);
        x1 = std::max(x1, gx);
        y0 = std::min(y0, gy);
        y1 = std::max(y1, gy);
    }
    return x0 <= 1.0f && x1 >= 639.0f && y0 <= 1.0f && y1 >= 447.0f;
}

// snap / copy: the vertices moved so that the wide viewport puts each where it belongs (a copy in
// g_wideVertices). Returns the placement: kStretch (vertices kept), kCenter for a panel that reaches
// past a screen edge (one sliding in or out, the chapter card's shutters and light streaks: the 4:3
// picture's composition), or when a position matrix rotates x into y or z (a moved x would move the
// others as well).
int snap_vertices(int primitive, const Vertex*& v, int count, int cls) {
    const f32 off = static_cast<f32>(g_off), wide = static_cast<f32>(g_efbW);
    g_wideX.resize(static_cast<size_t>(count));
    g_wideY.resize(static_cast<size_t>(count));
    f32 minX = 1e30f, maxX = -1e30f;
    for (int i = 0; i < count; ++i) {
        const int m = static_cast<int>(v[i].mtxIdx + 0.5f);
        if (m < 0 || m >= 10) return kCenter;
        const f32* r = g.posMtx[m];
        if (r[0] == 0.0f || r[4] != 0.0f || r[8] != 0.0f) return kCenter;
        // the game's screen position (the 2D projection in the full 640x448 viewport)
        const f32 x = r[0] * v[i].pos[0] + r[1] * v[i].pos[1] + r[2] * v[i].pos[2] + r[3];
        const f32 y = r[5] * v[i].pos[1] + r[6] * v[i].pos[2] + r[7];
        const f32 gx = (g.proj[0] * x + g.proj[3] + 1.0f) * 320.0f;
        g_wideX[static_cast<size_t>(i)] = gx;
        g_wideY[static_cast<size_t>(i)] = (1.0f - (g.proj[5] * y + g.proj[7])) * 224.0f;
        minX = std::min(minX, gx);
        maxX = std::max(maxX, gx);
    }
    // Shapes that are not upright rectangles (diagonal lines and streaks, chevrons, the chapter
    // card's shutters, a turned picture) keep the 4:3 picture's shape: their vertices never move to
    // the wide EFB's edge. Upright: each corner of a quad or triangle on its box's sides, a line
    // horizontal or vertical.
    g_wideKeep.assign(static_cast<size_t>(count), 0);
    bool upright = true;
    for_each_shape(primitive, count, [&](int first, int n, bool fan) {
        int ix[4];
        for (int k = 0; k < n; ++k) ix[k] = fan && k == 0 ? 0 : fan ? first + k - 1 : first + k;
        f32 x0 = 1e30f, x1 = -1e30f, y0 = 1e30f, y1 = -1e30f;
        for (int k = 0; k < n; ++k) {
            const f32 x = g_wideX[static_cast<size_t>(ix[k])], y = g_wideY[static_cast<size_t>(ix[k])];
            x0 = std::min(x0, x);
            x1 = std::max(x1, x);
            y0 = std::min(y0, y);
            y1 = std::max(y1, y);
        }
        bool box = true;
        if (n == 2) {
            box = x1 - x0 <= 0.5f || y1 - y0 <= 0.5f;
        } else {
            for (int k = 0; k < n; ++k) {
                const f32 x = g_wideX[static_cast<size_t>(ix[k])], y = g_wideY[static_cast<size_t>(ix[k])];
                if ((x - x0 > 0.5f && x1 - x > 0.5f) || (y - y0 > 0.5f && y1 - y > 0.5f)) box = false;
            }
        }
        if (box) return;
        upright = false;
        for (int k = 0; k < n; ++k) g_wideKeep[static_cast<size_t>(ix[k])] = 1;
    });
    // a single upright quad from edge to edge (fades, flashes, letterbox bars, the encounter zoom
    // before it turns): the wide viewport stretches it as it is
    const bool single = (primitive & 0xF8) == GX_QUADS && count == 4;
    if (single && upright && minX <= 1.0f && maxX >= 639.0f) return kStretch;
    // copy: the texture coordinates (vertex attributes TEX0..7) of the stages sampling an EFB copy
    u32 fixTex = 0;
    if (cls == kCopy)
        for (int i = 0; i < g.numTevStages; ++i) {
            const TevStage& st = g.tev[i];
            if (st.texMap == 0xFF || !g.texMapValid[st.texMap & 7] || st.texCoord >= g.numTexGens) continue;
            if (!texture_is_efb_copy(g.texMaps[st.texMap & 7].image)) continue;
            const int src = g.texGens[st.texCoord].src;  // GX_TG_TEX0..7 = 4..11
            if (src >= 4 && src <= 11) fixTex |= 1u << (src - 4);
        }
    g_wideVertices.assign(v, v + count);
    // A single quad showing the whole frame copy turned (the encounter swirl): Hor+ turns the whole
    // wide copy. Each vertex moves away from its partner on the other side (texture s 0 and 1) by
    // the side columns' share, the copy's coordinates stay.
    if (cls == kCopy && single && !upright && fixTex) {
        int k = 0;
        while (!(fixTex & (1u << k))) ++k;
        auto corner = [](f32 c) { return std::fabs(c) <= 1e-4f || std::fabs(c - 1.0f) <= 1e-4f; };
        bool whole = true;
        int partner[4] = {-1, -1, -1, -1};
        for (int i = 0; i < 4; ++i) {
            const f32 s = v[i].tex[k][0], t = v[i].tex[k][1];
            // (y moves too: the position matrix must keep y separate as well)
            const f32* r = g.posMtx[static_cast<int>(v[i].mtxIdx + 0.5f)];
            if (!corner(s) || !corner(t) || r[1] != 0.0f || r[5] == 0.0f) whole = false;
            for (int j = 0; j < 4; ++j)
                if (j != i && std::fabs(v[j].tex[k][1] - t) <= 1e-4f && std::fabs(v[j].tex[k][0] - s) > 0.5f)
                    partner[i] = j;
            if (partner[i] < 0) whole = false;
        }
        if (whole) {
            for (int i = 0; i < 4; ++i) {
                Vertex& o = g_wideVertices[static_cast<size_t>(i)];
                const size_t a = static_cast<size_t>(i), b = static_cast<size_t>(partner[i]);
                const f32 ex = g_wideX[a] + (g_wideX[a] - g_wideX[b]) * (off / 640.0f) + off;
                const f32 ey = g_wideY[a] + (g_wideY[a] - g_wideY[b]) * (off / 640.0f);
                const f32* r = g.posMtx[static_cast<int>(o.mtxIdx + 0.5f)];
                o.pos[0] += (ex * 640.0f / wide - g_wideX[a]) / (g.proj[0] * r[0] * 320.0f);
                o.pos[1] -= (ey - g_wideY[a]) / (g.proj[5] * r[5] * 224.0f);
            }
            v = g_wideVertices.data();
            return cls;
        }
    }
    // The edge zone: 1 pixel (a UI panel near an edge stays with the centred UI); full-width frame
    // copy layers drawn a few pixels off (glare: up to 8, focus: 2) keep that offset from the edge.
    const f32 edge = (cls == kCopy && minX <= 16.0f && maxX >= 624.0f) ? 16.0f : 1.0f;
    // A panel reaching past an edge slides in or out (or is a shutter or streak of the chapter
    // card): the 4:3 picture's composition, clipped to it like a 4:3 screen.
    if (cls == kSnap && (minX < -edge || maxX > 640.0f + edge)) return kCenter;
    for (int i = 0; i < count; ++i) {
        Vertex& o = g_wideVertices[static_cast<size_t>(i)];
        const f32 gx = g_wideX[static_cast<size_t>(i)];
        const bool keep = cls == kSnap && g_wideKeep[static_cast<size_t>(i)];
        const f32 ex = keep ? gx + off : gx <= edge ? gx : gx >= 640.0f - edge ? gx + 2.0f * off : gx + off;
        // the wide viewport maps the game's x to x * wide / 640: x moves to ex * 640 / wide
        const f32* r = g.posMtx[static_cast<int>(o.mtxIdx + 0.5f)];
        o.pos[0] += (ex * 640.0f / wide - gx) / (g.proj[0] * r[0] * 320.0f);
        // the copy's texel under the vertex: the copy is the wide EFB
        for (int k = 0; k < 8; ++k)
            if (fixTex & (1u << k)) o.tex[k][0] = (640.0f * o.tex[k][0] + (ex - gx)) / wide;
    }
    v = g_wideVertices.data();
    return cls;
}

// The scissor's x range placed: kWide keeps edges near the screen's at the wide EFB's; the centred
// kinds move it into the centre (kCenter: clipped to the centre columns), HUD anchored to a screen
// edge by shift more (Placement::shift); the others make the whole screen the whole wide EFB.
void place_scissor(int cls, int* sc, int shift) {
    const int off = g_off, x0 = sc[0], x1 = sc[0] + sc[2];
    int n0 = x0 + off + shift, n1 = x1 + off + shift;
    switch (cls) {
    case kWide:  // (the battle shadow pass: 2..638 -> 2..W-2)
        n0 = x0 <= 8 ? x0 : x0 + off;
        n1 = x1 >= 632 ? x1 + 2 * off : x1 + off;
        break;
    case kCenter:
        n0 = std::max(n0, off + shift);
        n1 = std::min(n1, off + shift + kEfbW);
        break;
    default:
        if (x0 <= 0 && x1 >= kEfbW) {
            n0 = x0;
            n1 = x1 + 2 * off;
        }
        break;
    }
    sc[0] = n0;
    sc[2] = std::max(0, n1 - n0);
}

// The placement of the current draw (v: its vertices, replaced by moved ones for snap and copy).
void place_draw(int primitive, const Vertex*& v, int count, Placement& p) {
    std::memcpy(p.vp, g.viewport, sizeof(p.vp));
    std::memcpy(p.sc, g.scissor, sizeof(p.sc));
    std::memcpy(p.proj, g.proj, sizeof(p.proj));
    const bool ortho = g.projType == GX_ORTHOGRAPHIC;
    // set_projection(0): C_MTXOrtho(0, 448, 0, 640) (with the identity position matrix); the game's
    // only other projections are its 3D frustums and the field shadow pass's centred ortho
    const bool screen2d = ortho && std::fabs(g.proj[0] - 0.003125f) < 1e-7f && std::fabs(g.proj[3] + 1.0f) < 1e-6f;
    const bool fullView = g.viewport[0] == 0.0f && g.viewport[1] == 0.0f && g.viewport[2] == 640.0f &&
                          g.viewport[3] == 448.0f;
    p.blank = false;
    // HUD anchored to a screen edge (gx_ws_hint): -1 left, 1 right; 0 none, or widescreen_hud=center
    const int hud = host_config().widescreenHud;
    const int edge = hud != 1 && hud != 2 ? 0
                     : g_hint == GX_WS_HINT_LEFT  ? -1
                     : g_hint == GX_WS_HINT_RIGHT ? 1
                                                  : 0;
    bool anchored = false;
    int cls;
    if (!screen2d) {
        cls = fullView ? kWide : kCenter;
        anchored = edge != 0 && cls == kCenter;
        // (a 3D view: the field shadow pass's ortho draws its shadow blobs in menu frames too)
        if (cls == kWide && !ortho) g_wideDrawn = g_clears;
    } else if (!fullView) {
        cls = kCenter;
        anchored = edge != 0;
    } else if (edge != 0 && !spans_screen(v, count)) {
        cls = kUnclipped;
        anchored = true;
    } else if (g_hint == GX_WS_HINT_UNCLIPPED) {
        cls = kUnclipped;
    } else {
        const int kind = g_hint == GX_WS_HINT_SNAP ? 0 : texture_kind();
        cls = kind == 2 ? kCenter : kind == 1 ? kCopy : kSnap;
        if (cls != kCenter) cls = snap_vertices(primitive, v, count, cls);
        if (cls == kCenter) {
            // Over a 3D view the screen is the whole wide EFB: 2D that slides past the 4:3 picture's
            // edge goes on over the side columns instead of ending at an invisible line. On a 2D
            // screen (menus, title and chapter cards, movies) it stays clipped to the 4:3 picture.
            if (over_3d()) cls = kUnclipped;
            // an opaque textured quad over the whole screen (blending off): a 2D screen's background.
            // In the 4:3 picture it hides everything drawn before it; the side columns, which it
            // does not reach, go back to the clear colour, as on a 2D screen without 3D (the field
            // that keeps being drawn under the save menu of a save point).
            if (kind == 2 && g.blendType == 0 && whole_screen_quad(primitive, v, count)) {
                p.blank = g_sidesDrawn == g_clears && g.colorUpdate;
                g_screen2d = g_clears;
            }
        } else if (cls == kStretch && kind == 0 && whole_screen_quad(primitive, v, count)) {
            // a panel covering the whole screen opaquely (a fade at its end): the 3D view is gone,
            // what follows is a 2D screen (blending off, or alpha blending at full vertex alpha)
            bool opaque = g.blendType == 0;
            if (g.blendType == 1 && g.blendSrc == 4 && g.blendDst == 5) {  // GX_BL_SRCALPHA, GX_BL_INVSRCALPHA
                opaque = true;
                for (int i = 0; i < count; ++i) opaque = opaque && v[i].clr[0][3] >= 0.999f;
            }
            if (opaque) g_screen2d = g_clears;
        }
    }
    p.cls = cls;
    // (widescreen_hud=16:9: the edges of a centred 16:9 area, the screen's own in 16:9 and narrower)
    p.shift = !anchored ? 0 : hud == 2 ? edge * std::min(g_off, (kGxWideWidth - kEfbW) / 2) : edge * g_off;
    if (cls != kCenter || anchored) g_sidesDrawn = g_clears;
    const f32 off = static_cast<f32>(g_off), wide = static_cast<f32>(g_efbW);
    if (cls == kCenter || cls == kUnclipped) {
        p.vp[0] += off + static_cast<f32>(p.shift);
    } else {
        p.vp[2] = wide;
        if (cls == kWide) {
            // the same focal length over the wider viewport: row 0 of the projection times 640/W
            const f32 k = 640.0f / wide;
            p.proj[0] *= k;
            if (ortho)
                p.proj[3] *= k;
            else
                p.proj[2] *= k;
        }
    }
    place_scissor(cls, p.sc, p.shift);
}

// The side columns of the wide EFB back to the copy clear's colour (Placement::blank), colour only:
// the game's EFB has no alpha channel (apply_pixel_state). The EFB must be bound.
void blank_sides() {
    const int s = g_scale, right = g_off + kEfbW;
    glEnable(GL_SCISSOR_TEST);
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_FALSE);
    glClearColor(g.clearColor.r / 255.0f, g.clearColor.g / 255.0f, g.clearColor.b / 255.0f, 1.0f);
    glScissor(0, 0, g_off * s, kEfbH * s);
    glClear(GL_COLOR_BUFFER_BIT);
    glScissor(right * s, 0, (g_efbW - right) * s, kEfbH * s);
    glClear(GL_COLOR_BUFFER_BIT);
    g_msDirty = true;
}

GLuint copy_shader(GLenum type, const char* src) {
    GLuint sh = gl.CreateShader(type);
    gl.ShaderSource(sh, 1, &src, nullptr);
    gl.CompileShader(sh);
    GLint ok = 0;
    gl.GetShaderiv(sh, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char buf[2048];
        gl.GetShaderInfoLog(sh, sizeof(buf), nullptr, buf);
        log_error("EFB copy shader compile failed: %s", buf);
    }
    return sh;
}

}  // namespace

namespace gxi {

// The Vertex layout's attribute pointers for the bound vertex array and buffer.
void vertex_layout() {
    GLsizei stride = sizeof(Vertex);
    gl.VertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<void*>(offsetof(Vertex, pos)));
    gl.VertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<void*>(offsetof(Vertex, nrm)));
    gl.VertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<void*>(offsetof(Vertex, clr)));
    gl.VertexAttribPointer(3, 4, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<void*>(offsetof(Vertex, clr) + 16));
    for (int i = 0; i < 8; ++i)
        gl.VertexAttribPointer(4 + i, 2, GL_FLOAT, GL_FALSE, stride,
                               reinterpret_cast<void*>(offsetof(Vertex, tex) + i * 8));
    gl.VertexAttribPointer(12, 1, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<void*>(offsetof(Vertex, mtxIdx)));
    for (int i = 0; i <= 12; ++i) gl.EnableVertexAttribArray(i);
}

// A persistent mapped buffer of `vertices` vertices (a new one in vbo; vao made once) with the Vertex
// layout from its start in vao: its mapping (nullptr: failed).
Vertex* create_persistent(GLuint& vbo, GLuint& vao, size_t vertices) {
    if (!vao) gl.GenVertexArrays(1, &vao);
    if (vbo) gl.DeleteBuffers(1, &vbo);
    gl.GenBuffers(1, &vbo);
    gl.BindVertexArray(vao);
    gl.BindBuffer(GL_ARRAY_BUFFER, vbo);
    const GLsizeiptr bytes = static_cast<GLsizeiptr>(sizeof(Vertex) * vertices);
    gl.BufferStorage(GL_ARRAY_BUFFER, bytes, nullptr, kPersistentFlags);
    void* p = gl.MapBufferRange(GL_ARRAY_BUFFER, 0, bytes, kPersistentFlags);
    vertex_layout();
    return static_cast<Vertex*>(p);
}

void render_init() {
    create_targets();
    gl.GenVertexArrays(1, &g_vao);
    gl.GenBuffers(1, &g_vbo);
    gl.BindVertexArray(g_vao);
    gl.BindBuffer(GL_ARRAY_BUFFER, g_vbo);
    vertex_layout();
    // persistent mapped vertex buffers when the driver has them
    if (gl.BufferStorage && gl.MapBufferRange && gl.FenceSync && gl.ClientWaitSync && gl.DeleteSync &&
        SDL_GL_ExtensionSupported("GL_ARB_buffer_storage")) {
        g_ring.map = create_persistent(g_ring.vbo, g_ring.vao, kRingVertices);
        g_persistent = g_ring.map != nullptr;
        if (!g_persistent) log_warn("OpenGL: persistent vertex buffers could not be mapped; using glBufferData");
    }
    gl.BindVertexArray(g_vao);
    // Defaults the SDK establishes in GXInit.
    GXClearVtxDesc();
    for (int i = 0; i < 8; ++i) GXSetTevOrder(i, i, i, 4);
    GXSetTevOp(0, 4);
    GXSetNumTevStages(1);
    GXSetNumChans(0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, GX_MTX2x4, 4, GX_IDENTITY, 0, GX_PTIDENTITY);
    f32 identity[3][4] = {{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}};
    for (int i = 0; i < 10; ++i) {
        GXLoadPosMtxImm(identity, i * 3);
        GXLoadNrmMtxImm(identity, i * 3);
        GXLoadTexMtxImm(identity, GX_TEXMTX0 + i * 3, GX_MTX3x4);
    }
    GXSetChanCtrl(4, 0, 0, 1, 0, 0, 2);
    GXSetChanCtrl(5, 0, 0, 1, 0, 0, 2);
    GXSetChanMatColor(4, GXColor{255, 255, 255, 255});
    GXSetChanAmbColor(4, GXColor{0, 0, 0, 255});
    GXSetBlendMode(1, 4, 5, 0);
    GXSetZMode(1, GX_LEQUAL, 1);
    GXSetCullMode(GX_CULL_BACK);
    GXSetAlphaCompare(GX_ALWAYS, 0, 0, GX_ALWAYS, 0);
    GXSetViewport(0, 0, 640, 448, 0, 1);
    GXSetScissor(0, 0, 640, 448);
}

GLuint efb_framebuffer() { return g_efbFbo; }
int efb_scale() { return g_scale; }
int efb_width() { return g_efbW; }
int ws_off() { return g_off; }
void efb_cleared() { ++g_clears; }
int efb_samples() { return g_samples; }
void efb_bind() { gl.BindFramebuffer(GL_FRAMEBUFFER, g_samples > 1 ? g_ms.fbo : g_efbFbo); }

void efb_resolve() {
    if (g_samples > 1 && g_msDirty) resolve(GL_COLOR_BUFFER_BIT);
}

void efb_changed() { g_msDirty = true; }

f32 efb_depth(int x, int y) {
    GLfloat depth = 1.0f;
    if (g_samples <= 1) {
        gl.BindFramebuffer(GL_READ_FRAMEBUFFER, g_efbFbo);
        glReadPixels(x, y, 1, 1, GL_DEPTH_COMPONENT, GL_FLOAT, &depth);
        efb_bind();
        return depth;
    }
    // MSAA: the nearest of the pixel's depth samples, read in a shader into a 1x1 float target. A
    // blit resolve of depth is implementation-defined (any value between the samples' minimum and
    // maximum, possibly a blend of two surfaces); the minimum is always a real surface's depth, and
    // a pixel that geometry covers even partly does not read as the far plane, so the lens flare
    // (GXPeekZ against the sky's Z) never shines through an object's anti-aliased edge.
    static GLuint prog = 0, vao = 0, fbo = 0, tex = 0;
    static GLint uPos = -1, uSamples = -1;
    if (!prog) {
        GLuint vs = copy_shader(GL_VERTEX_SHADER, kCopyVs), fs = copy_shader(GL_FRAGMENT_SHADER, kPeekFs);
        prog = gl.CreateProgram();
        gl.AttachShader(prog, vs);
        gl.AttachShader(prog, fs);
        gl.BindFragDataLocation(prog, 0, "o");
        gl.LinkProgram(prog);
        GLint ok = 0;
        gl.GetProgramiv(prog, GL_LINK_STATUS, &ok);
        if (!ok) log_error("EFB depth peek program link failed");
        gl.DeleteShader(vs);
        gl.DeleteShader(fs);
        uPos = gl.GetUniformLocation(prog, "uPos");
        uSamples = gl.GetUniformLocation(prog, "uSamples");
        gl.UseProgram(prog);
        gl.Uniform1i(gl.GetUniformLocation(prog, "uDepth"), 0);
        gl.GenVertexArrays(1, &vao);
        glGenTextures(1, &tex);
        glBindTexture(GL_TEXTURE_2D, tex);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_R32F, 1, 1, 0, GL_RED, GL_FLOAT, nullptr);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glBindTexture(GL_TEXTURE_2D, 0);
        gl.GenFramebuffers(1, &fbo);
        gl.BindFramebuffer(GL_FRAMEBUFFER, fbo);
        gl.FramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, tex, 0);
    }
    // Draw state is restored by apply_pixel_state() before the next GX draw.
    gl.BindFramebuffer(GL_FRAMEBUFFER, fbo);
    glViewport(0, 0, 1, 1);
    glDisable(GL_SCISSOR_TEST);
    glDisable(GL_BLEND);
    glDisable(GL_COLOR_LOGIC_OP);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    gl.UseProgram(prog);
    gl.Uniform4f(uPos, static_cast<f32>(x), static_cast<f32>(y), 0.0f, 0.0f);
    gl.Uniform1i(uSamples, g_samples);
    gl.ActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D_MULTISAMPLE, g_ms.depth);
    gl.BindVertexArray(vao);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    glBindTexture(GL_TEXTURE_2D_MULTISAMPLE, 0);  // the EFB is drawn into next
    gl.BindFramebuffer(GL_READ_FRAMEBUFFER, fbo);
    glReadPixels(0, 0, 1, 1, GL_RED, GL_FLOAT, &depth);
    check_gl_errors();
    efb_bind();
    return depth;
}

void efb_copy_pass(GLuint dstFbo, int x, int y, int w, int h, bool flip, int fmt, bool filter) {
    static GLuint prog = 0, vao = 0;
    static GLint uRect = -1, uLine = -1, uFlip = -1, uFmt = -1, uFilter = -1;
    if (!prog) {
        GLuint vs = copy_shader(GL_VERTEX_SHADER, kCopyVs), fs = copy_shader(GL_FRAGMENT_SHADER, kCopyFs);
        prog = gl.CreateProgram();
        gl.AttachShader(prog, vs);
        gl.AttachShader(prog, fs);
        gl.BindFragDataLocation(prog, 0, "o");
        gl.LinkProgram(prog);
        GLint ok = 0;
        gl.GetProgramiv(prog, GL_LINK_STATUS, &ok);
        if (!ok) log_error("EFB copy program link failed");
        gl.DeleteShader(vs);
        gl.DeleteShader(fs);
        uRect = gl.GetUniformLocation(prog, "uRect");
        uLine = gl.GetUniformLocation(prog, "uLine");
        uFlip = gl.GetUniformLocation(prog, "uFlip");
        uFmt = gl.GetUniformLocation(prog, "uFmt");
        uFilter = gl.GetUniformLocation(prog, "uFilter");
        gl.UseProgram(prog);
        gl.Uniform1i(gl.GetUniformLocation(prog, "uEfb"), 0);
        gl.GenVertexArrays(1, &vao);
    }
    efb_resolve();  // (MSAA: the copy reads the resolved EFB)
    // Draw state is restored by apply_pixel_state() before the next GX draw.
    const int s = g_scale;
    gl.BindFramebuffer(GL_FRAMEBUFFER, dstFbo);
    glViewport(0, 0, w * s, h * s);
    glDisable(GL_SCISSOR_TEST);
    glDisable(GL_BLEND);
    glDisable(GL_COLOR_LOGIC_OP);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    gl.UseProgram(prog);
    gl.Uniform4f(uRect, static_cast<f32>(x * s), static_cast<f32>((kEfbH - (y + h)) * s), static_cast<f32>(w * s),
                 static_cast<f32>(h * s));
    gl.Uniform1i(uLine, s);
    gl.Uniform1i(uFlip, flip ? 1 : 0);
    gl.Uniform1i(uFmt, fmt);
    gl.Uniform1i(uFilter, filter ? 1 : 0);
    gl.ActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, g_efbColor);
    gl.BindVertexArray(vao);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    glBindTexture(GL_TEXTURE_2D, 0);  // the EFB is drawn into next
    efb_bind();
}

// --trace-gx N: every draw of frame N with the state that decides its colour
void trace_draw(int primitive, const Vertex* v, int count) {
    log_info("gx draw prim %02X n %d pos0 (%.1f %.1f %.1f) clr0 (%.3f %.3f %.3f %.3f) mtx %u proj %d",
             primitive, count, v[0].pos[0], v[0].pos[1], v[0].pos[2], v[0].clr[0][0], v[0].clr[0][1],
             v[0].clr[0][2], v[0].clr[0][3], g.currentMtx, g.projType);
    log_info("  blend %d %d %d %d z %d %d %d cupd %d aupd %d acomp %d/%d %d %d/%d fog %d (%.2f %.2f %.2f)",
             g.blendType, g.blendSrc, g.blendDst, g.blendOp, g.zEnable, g.zFunc, g.zUpdate, g.colorUpdate,
             g.alphaUpdate, g.alphaComp0, g.alphaRef0, g.alphaOp, g.alphaComp1, g.alphaRef1, g.fogType,
             g.fogColor[0], g.fogColor[1], g.fogColor[2]);
    log_info("  chans %d c0 en %d amb %d mat %d mat0 (%.3f %.3f %.3f %.3f) a0 en %d mat %d", g.numChans,
             g.chans[0].enable, g.chans[0].ambSrc, g.chans[0].matSrc, g.matColor[0][0], g.matColor[0][1],
             g.matColor[0][2], g.matColor[0][3], g.chans[2].enable, g.chans[2].matSrc);
    for (int i = 0; i < g.numTevStages; ++i) {
        const TevStage& s = g.tev[i];
        log_info("  tev%d tc %d map %d ch %d  c %d %d %d %d op %d b %d s %d out %d  a %d %d %d %d op %d out %d  k %d/%d",
                 i, s.texCoord, s.texMap, s.channel, s.ca, s.cb, s.cc, s.cd, s.cop, s.cbias, s.cscale, s.cout,
                 s.aa, s.ab, s.ac, s.ad, s.aop, s.aout, s.kcsel, s.kasel);
        if (s.texMap != 0xFF && g.texMapValid[s.texMap & 7]) {
            const TexObjData& t = g.texMaps[s.texMap & 7];
            log_info("       tex %ux%u fmt %u %s", t.width, t.height, t.format, texture_name(t.image));
        }
    }
    log_info("  tevreg (%.3f %.3f %.3f %.3f) (%.3f %.3f %.3f %.3f) k0 (%.3f %.3f %.3f %.3f)", g.tevColor[1][0],
             g.tevColor[1][1], g.tevColor[1][2], g.tevColor[1][3], g.tevColor[2][0], g.tevColor[2][1],
             g.tevColor[2][2], g.tevColor[2][3], g.kColor[0][0], g.kColor[0][1], g.kColor[0][2], g.kColor[0][3]);
}

void render_draw(int primitive, const Vertex* v, int count) {
    if (count <= 0) return;
    perf::Scope perfZone(perf::kRender);
    perf::count(perf::kDraws);
    if (g_interpRecord && !g_interpReplay) {
        perf::Scope zone(perf::kInterpRecord);
        interp_draw(primitive, v, count);  // (frame interpolation)
    }
    const bool trace = !g_interpReplay && host_config().traceGx >= 0 &&
                       static_cast<u32>(host_config().traceGx) == host_frame_count();
    if (trace) trace_draw(primitive, v, count);
    // the viewport, scissor and projection the draw is made with: the game's, or with native
    // widescreen its placement in the wider EFB
    const f32* vp = g.viewport;
    const int* sc = g.scissor;
    const f32* proj = g.proj;
    Placement placed;
    const Vertex* const given = v;
    if (g_off) {
        perf::Scope zone(perf::kPlace);
        place_draw(primitive, v, count, placed);
        vp = placed.vp;
        sc = placed.sc;
        proj = placed.proj;
        if (trace)
            log_info("  widescreen: %s%s, viewport x %.1f w %.1f, scissor x %d w %d", kWideClassNames[placed.cls],
                     placed.shift < 0 ? " left" : placed.shift > 0 ? " right" : "", vp[0], vp[2], sc[0], sc[2]);
    }
    // (frame interpolation: a replayed draw's GL vertices are in a frame buffer already, unless the
    // widescreen placement moved them)
    const ReplaySource* src = g_interpReplay && g_replaySource && v == given ? g_replaySource : nullptr;
    GLenum mode;
    int n = count;
    bool quads = false;  // (GL gets the quads as two triangles each)
    switch (primitive & 0xF8) {
    case GX_QUADS:
        mode = GL_TRIANGLES;
        if (src) {
            n = src->n;
            break;
        }
        quads = true;
        n = count / 4 * 6;
        break;
    case GX_TRIANGLES: mode = GL_TRIANGLES; break;
    case GX_TRIANGLESTRIP: mode = GL_TRIANGLE_STRIP; break;
    case GX_TRIANGLEFAN: mode = GL_TRIANGLE_FAN; break;
    case GX_LINES: mode = GL_LINES; break;
    case GX_LINESTRIP: mode = GL_LINE_STRIP; break;
    default: mode = GL_POINTS; break;
    }
    efb_bind();
    // GX point sizes and line widths are given in 1/6 EFB pixels (GXSetPointSize/GXSetLineWidth).
    g.drawingPoints = static_cast<u8>(mode == GL_POINTS);
    // a size or width of 0 covers no pixels
    if ((mode == GL_POINTS && g.pointSize == 0) || ((mode == GL_LINES || mode == GL_LINE_STRIP) && g.lineWidth == 0))
        return;
    if (mode == GL_POINTS) {
        f32 size = static_cast<f32>(g.pointSize) * static_cast<f32>(g_scale) / 6.0f;
        glPointSize(size < 1.0f ? 1.0f : size);
    } else if (mode == GL_LINES || mode == GL_LINE_STRIP) {
        f32 width = static_cast<f32>(g.lineWidth) * static_cast<f32>(g_scale) / 6.0f;
        glLineWidth(width < 1.0f ? 1.0f : width);
    }
    if (g_off && placed.blank) blank_sides();
    g_vertexBlend = src && src->prevBuf >= 0;  // (the blended vertex shader)
    const ShaderProgram* pp;
    {
        perf::Scope zone(perf::kShader);
        pp = &shader_for_state();
    }
    const ShaderProgram& p = *pp;
    g_vertexBlend = false;
    {
        perf::Scope zone(perf::kUniforms);
        if (perf::g_on) {
            static GLuint lastProgram = 0;
            if (p.program != lastProgram) perf::count(perf::kProgramBinds);
            lastProgram = p.program;
            perf::count(perf::kUniformCalls, 20);
        }
        gl.UseProgram(p.program);
        upload_uniforms(p, proj, vp);
        if (p.uVertBlend >= 0) gl.Uniform1f(p.uVertBlend, src ? src->t : 1.0f);
    }
    {
        perf::Scope zone(perf::kTextures);
        for (int i = 0; i < g.numTevStages; ++i) {
            const TevStage& s = g.tev[i];
            if (s.texMap == 0xFF || !g.texMapValid[s.texMap & 7]) continue;
            gl.ActiveTexture(GL_TEXTURE0 + (s.texMap & 7));
            texture_get(s.texMap & 7);
            perf::count(perf::kTexBinds);
        }
        gl.ActiveTexture(GL_TEXTURE0);
    }
    {
        perf::Scope zone(perf::kPixel);
        apply_pixel_state(vp, sc);
    }
    const u64 uploadStart = perf::g_on ? perf::ticks() : 0;
    FrameBuffer* fb = g_interpRecord && !g_interpReplay && g_interpVao ? &g_frameBufs[g_frameBuf] : nullptr;
    // (the GL vertices in one block for glBufferData / glBufferSubData)
    const auto linear = [&]() -> const Vertex* {
        if (!quads) return v;
        g_triangles.resize(static_cast<size_t>(n));
        put_vertices(g_triangles.data(), v, count, true);
        return g_triangles.data();
    };
    GLint first = 0;
    if (src) {
        // a replay: from the last frame's buffer (blended with the frame before's)
        if (src->prevBuf >= 0) {
            interp_layout(g_frameBufs[src->buf].vbo, src->first, g_frameBufs[src->prevBuf].vbo, src->prevFirst);
        } else {
            gl.BindVertexArray(g_frameBufs[src->buf].vao);
            first = static_cast<GLint>(src->first);
        }
    } else if (fb && fb->used + static_cast<size_t>(n) <= fb->cap) {
        // recording: into the frame's buffer, where its replays find it
        if (fb->map) {
            put_vertices(fb->map + fb->used, v, count, quads);
        } else {
            gl.BindBuffer(GL_ARRAY_BUFFER, fb->vbo);
            gl.BufferSubData(GL_ARRAY_BUFFER, static_cast<GLintptr>(sizeof(Vertex) * fb->used),
                             static_cast<GLsizeiptr>(sizeof(Vertex) * n), linear());
        }
        interp_uploaded(g_frameBuf, static_cast<u32>(fb->used), n, v != given);
        gl.BindVertexArray(fb->vao);
        first = static_cast<GLint>(fb->used);
        fb->used += static_cast<size_t>(n);
        g_frameWanted += static_cast<size_t>(n);
    } else {
        if (fb) g_frameWanted += static_cast<size_t>(n);
        if (g_persistent && n > 0) {
            first = static_cast<GLint>(ring_reserve(static_cast<u32>(n)));
            put_vertices(g_ring.map + first, v, count, quads);
            gl.BindVertexArray(g_ring.vao);
        } else {
            gl.BindVertexArray(g_vao);
            gl.BindBuffer(GL_ARRAY_BUFFER, g_vbo);
            gl.BufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(sizeof(Vertex) * n), linear(), GL_STREAM_DRAW);
        }
    }
    // MSAA: lines are rasterised single-sample (every sample of a pixel the line covers). Multisampled
    // wide lines are rectangles with the width across the line, so diagonal ones come out up to 41 %
    // wider than the GX width and the bars of the Action Trigger frame half-covered rows; the
    // single-sample rule puts the width along the minor axis like GX, so lines match MSAA off pixel
    // for pixel (they keep their stair steps, as on the console).
    const bool singleSample = g_samples > 1 && (mode == GL_LINES || mode == GL_LINE_STRIP);
    if (perf::g_on) {
        perf::g_zone[perf::g_ctx][perf::kUpload] += perf::ticks() - uploadStart;
        perf::count(perf::kVertices, static_cast<u32>(n));
    }
    perf::Scope drawZone(perf::kDrawCall);
    if (singleSample) glDisable(GL_MULTISAMPLE);
    glDrawArrays(mode, first, n);
    if (g_ring.left) ring_drawn();  // (a ring draw over segment boundaries: those segments' fences)
    if (singleSample) glEnable(GL_MULTISAMPLE);
    g_msDirty = true;
}

const ReplaySource* g_replaySource = nullptr;
bool g_vertexBlend = false;

int frame_buffer_begin() {
    if (!g_interpVao) {
        gl.GenVertexArrays(1, &g_interpVao);
        gl.BindVertexArray(g_interpVao);
        for (int i = 0; i <= 12; ++i) gl.EnableVertexAttribArray(i);
        if (!g_persistent) {
            for (FrameBuffer& b : g_frameBufs) {
                gl.GenBuffers(1, &b.vbo);
                gl.GenVertexArrays(1, &b.vao);
                gl.BindVertexArray(b.vao);
                gl.BindBuffer(GL_ARRAY_BUFFER, b.vbo);
                vertex_layout();
            }
        }
    }
    // (the frame before needed more than the buffers hold: room for a quarter more than that)
    if (g_frameWanted > g_frameCap) g_frameCap = g_frameWanted + g_frameWanted / 4;
    g_frameWanted = 0;
    // (the frame two before this one: its replays are queued now)
    if (g_persistent) set_fence(g_frameBufs[(g_frameBuf + 2) % 3].fence);
    g_frameBuf = (g_frameBuf + 1) % 3;
    FrameBuffer& b = g_frameBufs[g_frameBuf];
    if (g_persistent) {
        if (g_frameCap && b.cap != g_frameCap) {
            // a larger buffer (queued draws keep reading the old one, which GL deletes after them)
            drop_fence(b.fence);
            b.map = create_persistent(b.vbo, b.vao, g_frameCap);
            b.cap = b.map ? g_frameCap : 0;
        } else {
            wait_fence(b.fence);  // (the replays that read the frame three before)
        }
    } else {
        // (a new store: replays of the frame two before may still be drawing from the old one)
        if (g_frameCap) {
            gl.BindBuffer(GL_ARRAY_BUFFER, b.vbo);
            gl.BufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(sizeof(Vertex) * g_frameCap), nullptr, GL_STREAM_DRAW);
        }
        b.cap = g_frameCap;
    }
    b.used = 0;
    return g_frameBuf;
}

void frame_buffers_free() {
    for (FrameBuffer& b : g_frameBufs) {
        drop_fence(b.fence);
        if (b.vbo) gl.DeleteBuffers(1, &b.vbo);
        if (b.vao) gl.DeleteVertexArrays(1, &b.vao);
        b = FrameBuffer{};
    }
    if (g_interpVao) gl.DeleteVertexArrays(1, &g_interpVao);
    g_interpVao = 0;
    g_frameCap = g_frameWanted = 0;
}

}  // namespace gxi

namespace gxi {
void display_copy(GLuint dstFbo) {
    if (g_displayFilter) {
        // the console's display copy with its deflicker filter (setting; resolves the EFB first
        // with MSAA)
        efb_copy_pass(dstFbo, 0, 0, g_efbW, kEfbH, false, -1, true);
    } else {
        int w = g_efbW * g_scale, h = kEfbH * g_scale;
        glDisable(GL_SCISSOR_TEST);
        // MSAA: the multisampled EFB resolved straight into the display copy (every channel, see
        // resolve())
        if (g_samples > 1) glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
        gl.BindFramebuffer(GL_READ_FRAMEBUFFER, g_samples > 1 ? g_ms.fbo : g_efbFbo);
        gl.BindFramebuffer(GL_DRAW_FRAMEBUFFER, dstFbo);
        gl.BlitFramebuffer(0, 0, w, h, 0, 0, w, h, GL_COLOR_BUFFER_BIT, GL_NEAREST);
    }
}

RenderCounters render_counters() { return {g_clears, g_wideDrawn, g_screen2d, g_sidesDrawn, g_hint}; }

void set_render_counters(const RenderCounters& c) {
    g_clears = c.clears;
    g_wideDrawn = c.wideDrawn;
    g_screen2d = c.screen2d;
    g_sidesDrawn = c.sidesDrawn;
    g_hint = c.hint;
}

void efb_snapshot_free(EfbSnapshot& s) {
    if (s.fbo) gl.DeleteFramebuffers(1, &s.fbo);
    if (s.color) gl.DeleteRenderbuffers(1, &s.color);
    if (s.depth) gl.DeleteRenderbuffers(1, &s.depth);
    s = EfbSnapshot{};
}

void efb_save(EfbSnapshot& s, bool cleared) {
    const int w = g_efbW * g_scale, h = kEfbH * g_scale;
    if (s.fbo && (s.w != w || s.h != h || s.samples != g_samples)) efb_snapshot_free(s);
    if (cleared) {
        // (no copy of the EFB: with MSAA reading the multisampled EFB every frame cost bandwidth, and
        // changed the rounding of the next frame's pixels in places by 1)
        s.w = w;
        s.h = h;
        s.samples = g_samples;
        s.cleared = true;
        s.clearColor = g.clearColor;
        s.clearZ = g.clearZ;
        s.valid = true;
        return;
    }
    s.cleared = false;
    if (!s.fbo) {
        // renderbuffers of the EFB's formats and sample count (a blit between them copies every sample)
        gl.GenFramebuffers(1, &s.fbo);
        gl.GenRenderbuffers(1, &s.color);
        gl.GenRenderbuffers(1, &s.depth);
        gl.BindRenderbuffer(GL_RENDERBUFFER, s.color);
        if (g_samples > 1) gl.RenderbufferStorageMultisample(GL_RENDERBUFFER, g_samples, GL_RGBA8, w, h);
        else gl.RenderbufferStorage(GL_RENDERBUFFER, GL_RGBA8, w, h);
        gl.BindRenderbuffer(GL_RENDERBUFFER, s.depth);
        if (g_samples > 1) gl.RenderbufferStorageMultisample(GL_RENDERBUFFER, g_samples, GL_DEPTH_COMPONENT24, w, h);
        else gl.RenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, w, h);
        gl.BindFramebuffer(GL_FRAMEBUFFER, s.fbo);
        gl.FramebufferRenderbuffer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_RENDERBUFFER, s.color);
        gl.FramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, s.depth);
        if (gl.CheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
            log_warn("frame interpolation: the EFB snapshot framebuffer is incomplete");
            efb_snapshot_free(s);
            efb_bind();
            return;
        }
        s.w = w;
        s.h = h;
        s.samples = g_samples;
    }
    glDisable(GL_SCISSOR_TEST);
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    glDepthMask(GL_TRUE);
    gl.BindFramebuffer(GL_READ_FRAMEBUFFER, g_samples > 1 ? g_ms.fbo : g_efbFbo);
    gl.BindFramebuffer(GL_DRAW_FRAMEBUFFER, s.fbo);
    gl.BlitFramebuffer(0, 0, w, h, 0, 0, w, h, GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT, GL_NEAREST);
    s.valid = true;
    efb_bind();
}

bool efb_load(const EfbSnapshot& s) {
    const int w = g_efbW * g_scale, h = kEfbH * g_scale;
    if (!s.valid || s.w != w || s.h != h || s.samples != g_samples) return false;
    glDisable(GL_SCISSOR_TEST);
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    glDepthMask(GL_TRUE);
    if (s.cleared) {
        // GXCopyDisp's clear of the whole EFB (alpha 1)
        efb_bind();
        glClearColor(s.clearColor.r / 255.0f, s.clearColor.g / 255.0f, s.clearColor.b / 255.0f, 1.0f);
        glClearDepth(static_cast<f64>(s.clearZ) / 16777215.0);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        g_msDirty = true;
        return true;
    }
    gl.BindFramebuffer(GL_READ_FRAMEBUFFER, s.fbo);
    gl.BindFramebuffer(GL_DRAW_FRAMEBUFFER, g_samples > 1 ? g_ms.fbo : g_efbFbo);
    gl.BlitFramebuffer(0, 0, w, h, 0, 0, w, h, GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT, GL_NEAREST);
    g_msDirty = true;
    efb_bind();
    return true;
}

GLuint interp_xfb_framebuffer() {
    const int w = g_efbW * g_scale, h = kEfbH * g_scale;
    if (!g_interpFbo) {
        gl.GenFramebuffers(1, &g_interpFbo);
        glGenTextures(1, &g_interpColor);
    }
    if (g_interpW != w || g_interpH != h) {
        glBindTexture(GL_TEXTURE_2D, g_interpColor);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glBindTexture(GL_TEXTURE_2D, 0);
        gl.BindFramebuffer(GL_FRAMEBUFFER, g_interpFbo);
        gl.FramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, g_interpColor, 0);
        efb_bind();
        g_interpW = w;
        g_interpH = h;
    }
    return g_interpFbo;
}

void interp_targets_free() {
    if (g_interpFbo) gl.DeleteFramebuffers(1, &g_interpFbo);
    if (g_interpColor) glDeleteTextures(1, &g_interpColor);
    g_interpFbo = g_interpColor = 0;
    g_interpW = g_interpH = 0;
    g_presentInterp = false;
}
}  // namespace gxi

void gx_present_interp(bool on) { g_presentInterp = on && g_interpFbo && g_interpW == g_efbW * g_scale; }

void gx_interp_read(std::vector<u8>& rgba, int& w, int& h) {
    w = g_interpW;
    h = g_interpH;
    rgba.assign(static_cast<size_t>(w) * h * 4, 0);
    if (!g_interpFbo || w <= 0 || h <= 0) return;
    gl.BindFramebuffer(GL_READ_FRAMEBUFFER, g_interpFbo);
    glReadPixels(0, 0, w, h, GL_RGBA, GL_UNSIGNED_BYTE, rgba.data());
    gl.BindFramebuffer(GL_READ_FRAMEBUFFER, 0);
    efb_bind();
}

void GXCopyDisp(void*, int clear) {
    perf::Scope perfZone(perf::kDisplayCopy);
    display_copy(g_xfbFbo);
    g_xfbValid = true;
    efb_bind();
    if (clear) {
        // Same update enables as GXCopyTex's clear (vsync() sets alpha and Z
        // update right before this copy for that reason); EFB alpha stays 1.
        // (MSAA: the multisampled EFB is the one bound and cleared.)
        glColorMask(g.colorUpdate, g.colorUpdate, g.colorUpdate, GL_TRUE);
        glDepthMask(g.zUpdate ? GL_TRUE : GL_FALSE);
        glClearColor(g.clearColor.r / 255.0f, g.clearColor.g / 255.0f, g.clearColor.b / 255.0f, 1.0f);
        glClearDepth(static_cast<f64>(g.clearZ) / 16777215.0);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        g_msDirty = true;
        if (g.colorUpdate) efb_cleared();
    }
    if (g_samples > 1 && g_errorChecks > 0) {
        --g_errorChecks;
        check_gl_errors();
    }
    // (frame interpolation: the frame's record is complete)
    if (g_interpRecord) {
        perf::Scope zone(perf::kInterpEnd);
        interp_frame_end(clear && g.colorUpdate && g.zUpdate);
    }
    texture_new_frame();
}

int gx_width_for_aspect(double aspect) {
    const long w = 2 * std::lround(240.0 * aspect);
    return static_cast<int>(std::clamp<long>(w, kEfbW, kGxMaxWideWidth));
}

void gx_init(int scale, int width) {
    g_scale = scale < 1 ? 1 : scale;
    if (width > kEfbW) {
        g_efbW = std::min(width, kGxMaxWideWidth);
        g_off = (g_efbW - kEfbW) / 2;
        log_info("native widescreen: %dx%d logical EFB, the game's 640 columns at %d", g_efbW, kEfbH, g_off);
    }
    render_init();
}

bool gx_ws_on() { return g_off != 0; }
f32 gx_ws_width() { return static_cast<f32>(g_efbW); }
f32 gx_ws_off() { return static_cast<f32>(g_off); }
void gx_ws_hint(int hint) { g_hint = hint; }
bool gx_widescreen() { return g_off != 0; }
int gx_efb_width() { return g_efbW; }

void gx_set_display_filter(bool on) { g_displayFilter = on; }

namespace {

// The window output with the picture options: the display copy sampled through its own filter
// (area: trilinear over a mip chain made each frame), then the colour vision filter (a 3x3 matrix,
// the identity without one), gamma and brightness.
const char* kPresentFs = R"(#version 330 core
uniform sampler2D uXfb;
uniform vec4 uRect;   // destination rectangle in window pixels: x, y, w, h
uniform vec4 uLevel;  // brightness factor, 1 / gamma
uniform vec4 uColor[3];  // colour vision filter: the matrix rows
out vec4 o;
void main() {
    vec2 uv = (gl_FragCoord.xy - uRect.xy) / uRect.zw;
    vec3 c = texture(uXfb, uv).rgb;
    c = clamp(vec3(dot(uColor[0].rgb, c), dot(uColor[1].rgb, c), dot(uColor[2].rgb, c)), 0.0, 1.0);
    o = vec4(clamp(pow(c, vec3(uLevel.y)) * uLevel.x, 0.0, 1.0), 1.0);
}
)";

void present_pass(int dx, int dy, int dw, int dh, const PresentOptions& o) {
    static GLuint prog = 0, vao = 0;
    static GLint uRect = -1, uLevel = -1, uColor = -1;
    if (!prog) {
        GLuint vs = copy_shader(GL_VERTEX_SHADER, kCopyVs), fs = copy_shader(GL_FRAGMENT_SHADER, kPresentFs);
        prog = gl.CreateProgram();
        gl.AttachShader(prog, vs);
        gl.AttachShader(prog, fs);
        gl.BindFragDataLocation(prog, 0, "o");
        gl.LinkProgram(prog);
        GLint ok = 0;
        gl.GetProgramiv(prog, GL_LINK_STATUS, &ok);
        if (!ok) log_error("present program link failed");
        gl.DeleteShader(vs);
        gl.DeleteShader(fs);
        uRect = gl.GetUniformLocation(prog, "uRect");
        uLevel = gl.GetUniformLocation(prog, "uLevel");
        uColor = gl.GetUniformLocation(prog, "uColor");
        gl.UseProgram(prog);
        gl.Uniform1i(gl.GetUniformLocation(prog, "uXfb"), 0);
        gl.GenVertexArrays(1, &vao);
    }
    // Draw state is restored by apply_pixel_state() before the next GX draw.
    glViewport(dx, dy, dw, dh);
    glDisable(GL_BLEND);
    glDisable(GL_COLOR_LOGIC_OP);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    gl.UseProgram(prog);
    gl.Uniform4f(uRect, static_cast<f32>(dx), static_cast<f32>(dy), static_cast<f32>(dw), static_cast<f32>(dh));
    gl.Uniform4f(uLevel, o.brightness / 100.0f, 100.0f / static_cast<f32>(o.gamma), 0.0f, 0.0f);
    const f32 rows[12] = {o.colorMatrix[0], o.colorMatrix[1], o.colorMatrix[2], 0.0f,
                          o.colorMatrix[3], o.colorMatrix[4], o.colorMatrix[5], 0.0f,
                          o.colorMatrix[6], o.colorMatrix[7], o.colorMatrix[8], 0.0f};
    gl.Uniform4fv(uColor, 3, rows);
    gl.ActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, g_presentInterp ? g_interpColor : g_xfbColor);
    if (o.filter == 2) {
        gl.GenerateMipmap(GL_TEXTURE_2D);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    } else {
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, o.filter == 1 ? GL_NEAREST : GL_LINEAR);
    }
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, o.filter == 1 ? GL_NEAREST : GL_LINEAR);
    gl.BindVertexArray(vao);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glBindTexture(GL_TEXTURE_2D, 0);
}

// integer_scale: the height is a whole multiple of the internal height (or the internal height
// divided by a whole number when the window is smaller) and the width follows 4:3 (native
// widescreen: 4:3 * W / 640). The 640 pixel wide picture has non-square pixels, so the columns
// cannot be whole multiples as well.
bool integer_rect(int windowW, int windowH, int& dw, int& dh) {
    const int srcH = kEfbH * g_scale;
    int h = 0;
    if (windowH >= srcH) {
        h = srcH * (windowH / srcH);
    } else {
        for (int d = 2; d <= srcH; ++d)
            if (srcH % d == 0 && srcH / d <= windowH) {
                h = srcH / d;
                break;
            }
    }
    const int w = g_off ? h * 4 * g_efbW / (3 * kEfbW) : h * 4 / 3;
    if (h <= 0 || w > windowW) return false;
    dw = w;
    dh = h;
    return true;
}

}  // namespace

int g_presentRect[4] = {};  // the picture's place in the window at the last present (top-left origin)

void gx_present_rect(int& x, int& y, int& w, int& h) {
    x = g_presentRect[0];
    y = g_presentRect[1];
    w = g_presentRect[2];
    h = g_presentRect[3];
}

void gx_present(int windowW, int windowH, const PresentOptions& o, unsigned target) {
    gl.BindFramebuffer(GL_DRAW_FRAMEBUFFER, target);
    glDisable(GL_SCISSOR_TEST);
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    glViewport(0, 0, windowW, windowH);
    glClearColor(0, 0, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT);
    if (!g_xfbValid || windowW <= 0 || windowH <= 0) {
        g_presentRect[0] = g_presentRect[1] = 0;
        g_presentRect[2] = std::max(windowW, 0);
        g_presentRect[3] = std::max(windowH, 0);
        efb_bind();
        return;
    }
    // The original picture is 640x448 shown on a 4:3 display.
    int dw = windowW, dh = windowH;
    if (!o.stretch && !(o.integer && integer_rect(windowW, windowH, dw, dh))) {
        if (g_off) {
            // native widescreen: the same pixel shape, W/640 times as wide (854: 1.779, 16:9 is
            // 1.778; 1138: 2.371, 2560x1080 is 2.370; 1706: 3.554, 32:9 is 3.556); a window within
            // 0.5 % of that shape is filled
            const double shape = 4.0 * g_efbW / (3.0 * kEfbW), window = static_cast<double>(windowW) / windowH;
            if (std::fabs(window / shape - 1.0) > 0.005) {
                if (window > shape)
                    dw = static_cast<int>(std::lround(windowH * shape));
                else
                    dh = static_cast<int>(std::lround(windowW / shape));
            }
        } else if (windowW * 3 > windowH * 4) {
            dw = windowH * 4 / 3;
        } else {
            dh = windowW * 3 / 4;
        }
    }
    int dx = (windowW - dw) / 2, dy = (windowH - dh) / 2;
    g_presentRect[0] = dx;
    g_presentRect[1] = windowH - dy - dh;  // (GL rows are bottom-up)
    g_presentRect[2] = dw;
    g_presentRect[3] = dh;
    if (o.filter == 2 || o.brightness != 100 || o.gamma != 100 || o.colorFilter) {
        present_pass(dx, dy, dw, dh, o);
    } else {
        gl.BindFramebuffer(GL_READ_FRAMEBUFFER, g_presentInterp ? g_interpFbo : g_xfbFbo);
        gl.BlitFramebuffer(0, 0, g_efbW * g_scale, kEfbH * g_scale, dx, dy, dx + dw, dy + dh, GL_COLOR_BUFFER_BIT,
                           o.filter == 1 ? GL_NEAREST : GL_LINEAR);
        gl.BindFramebuffer(GL_READ_FRAMEBUFFER, 0);
    }
    efb_bind();
}

// GL limits read by gx_caps: texture and renderbuffer size, the smaller viewport dimension
namespace {
int g_limitTex = 0, g_limitRb = 0, g_limitVp = 0;
}  // namespace

GxCaps gx_caps() {
    static GxCaps caps;
    static bool done = false;
    if (done) return caps;
    done = true;
    GLint tex = 0, rb = 0, vp[2] = {};
    glGetIntegerv(GL_MAX_TEXTURE_SIZE, &tex);
    glGetIntegerv(GL_MAX_RENDERBUFFER_SIZE, &rb);
    glGetIntegerv(GL_MAX_VIEWPORT_DIMS, vp);
    // the viewport is widened by the guard band on both sides
    const int byViewport = std::min(vp[0], vp[1]) / (kEfbW + 2 * static_cast<int>(kGuardBand));
    caps.maxScale = std::max(1, std::min({8, tex / kEfbW, rb / kEfbW, byViewport}));
    g_limitTex = tex;
    g_limitRb = rb;
    g_limitVp = std::min(vp[0], vp[1]);
    caps.maxScaleWide = gx_max_scale(kGxWideWidth);
    if (SDL_GL_ExtensionSupported("GL_EXT_texture_filter_anisotropic") ||
        SDL_GL_ExtensionSupported("GL_ARB_texture_filter_anisotropic")) {
        GLfloat maxAniso = 0;
        glGetFloatv(GL_MAX_TEXTURE_MAX_ANISOTROPY_EXT, &maxAniso);
        caps.maxAnisotropy = static_cast<int>(maxAniso);
    }
    // MSAA: multisample textures of the EFB's colour (RGBA8) and depth (24 bit) formats. The general
    // limits first, then (OpenGL 4.2 / ARB_internalformat_query) the sample counts each format lists.
    GLint maxSamples = 0, colorSamples = 0, depthSamples = 0, major = 0, minor = 0;
    glGetIntegerv(GL_MAX_SAMPLES, &maxSamples);
    glGetIntegerv(GL_MAX_COLOR_TEXTURE_SAMPLES, &colorSamples);
    glGetIntegerv(GL_MAX_DEPTH_TEXTURE_SAMPLES, &depthSamples);
    glGetIntegerv(GL_MAJOR_VERSION, &major);
    glGetIntegerv(GL_MINOR_VERSION, &minor);
    const int limit = std::min({8, static_cast<int>(maxSamples), static_cast<int>(colorSamples),
                                static_cast<int>(depthSamples)});
    PFNGLGETINTERNALFORMATIVPROC query = nullptr;
    if (major > 4 || (major == 4 && minor >= 2) || SDL_GL_ExtensionSupported("GL_ARB_internalformat_query"))
        query = reinterpret_cast<PFNGLGETINTERNALFORMATIVPROC>(SDL_GL_GetProcAddress("glGetInternalformativ"));
    auto listed = [&](GLenum format, int samples) {
        if (!query) return true;
        GLint count = 0;
        query(GL_TEXTURE_2D_MULTISAMPLE, format, GL_NUM_SAMPLE_COUNTS, 1, &count);
        if (count <= 0) return true;  // (no list: the general limits decide)
        std::vector<GLint> counts(static_cast<size_t>(count));
        query(GL_TEXTURE_2D_MULTISAMPLE, format, GL_SAMPLES, count, counts.data());
        return std::find(counts.begin(), counts.end(), samples) != counts.end();
    };
    for (int n = 2; n <= limit && listed(GL_RGBA8, n) && listed(GL_DEPTH_COMPONENT24, n); n *= 2) caps.maxMsaa = n;
    while (glGetError() != GL_NO_ERROR) {
    }
    log_info("GL limits: internal resolution up to %dx, anisotropic filtering up to %dx, MSAA up to %dx "
             "(max samples %d, colour %d, depth %d)",
             caps.maxScale, caps.maxAnisotropy, caps.maxMsaa, maxSamples, colorSamples, depthSamples);
    return caps;
}

int gx_max_scale(int width) {
    gx_caps();  // (the limits)
    // the viewport is widened by the guard band on both sides
    const int byViewport = g_limitVp / (width + 2 * static_cast<int>(kGuardBand));
    return std::max(1, std::min({8, g_limitTex / width, g_limitRb / width, byViewport}));
}

u64 gx_target_bytes_w(int scale, int msaa, int width) {
    // EFB colour, EFB depth (24 bits, usually stored in 32), display copy, and one full-screen EFB copy
    // texture; MSAA adds the multisampled colour and depth (4 + 4 bytes per sample)
    const u64 pixels = static_cast<u64>(width) * kEfbH * scale * scale;
    return pixels * 16 + (msaa > 1 ? pixels * 8 * static_cast<u64>(msaa) : 0);
}

u64 gx_target_bytes(int scale, int msaa) { return gx_target_bytes_w(scale, msaa, g_efbW); }

int gx_scale() { return g_scale; }

int gx_msaa() { return g_samples; }

void gx_rebind() { efb_bind(); }

bool gx_set_scale(int scale) { return gx_set_targets(scale, g_samples); }

bool gx_set_msaa(int samples) { return gx_set_targets(g_scale, samples); }

bool gx_set_targets(int scale, int samples) { return gx_set_targets_w(scale, samples, g_efbW); }

bool gx_set_targets_w(int scale, int samples, int width) {
    if (scale < 1 || samples < 1) return false;
    const int efbW = std::clamp(width, kEfbW, kGxMaxWideWidth);
    if (scale == g_scale && samples == g_samples && efbW == g_efbW) return true;
    const bool rescale = scale != g_scale || efbW != g_efbW;
    const int ow = g_efbW * g_scale, oh = kEfbH * g_scale, w = efbW * scale, h = kEfbH * scale;
    while (glGetError() != GL_NO_ERROR) {
    }
    GLuint color = 0, depth = 0, xfb = 0, fbo[2] = {};
    bool ok = true;
    if (rescale) {
        glGenTextures(1, &color);
        glBindTexture(GL_TEXTURE_2D, color);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        gl.GenRenderbuffers(1, &depth);
        gl.BindRenderbuffer(GL_RENDERBUFFER, depth);
        gl.RenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, w, h);
        glGenTextures(1, &xfb);
        glBindTexture(GL_TEXTURE_2D, xfb);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glBindTexture(GL_TEXTURE_2D, 0);
        gl.GenFramebuffers(2, fbo);
        gl.BindFramebuffer(GL_FRAMEBUFFER, fbo[0]);
        gl.FramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, color, 0);
        gl.FramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, depth);
        ok = gl.CheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE;
        gl.BindFramebuffer(GL_FRAMEBUFFER, fbo[1]);
        gl.FramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, xfb, 0);
        ok = ok && gl.CheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE;
    }
    // the multisampled EFB at the new size or sample count (MSAA)
    MsTargets ms;
    if (ok && samples > 1) ok = create_ms(w, h, samples, ms);
    if (glGetError() == GL_OUT_OF_MEMORY) ok = false;
    if (!ok) {
        if (rescale) {
            gl.DeleteFramebuffers(2, fbo);
            glDeleteTextures(1, &color);
            gl.DeleteRenderbuffers(1, &depth);
            glDeleteTextures(1, &xfb);
        }
        delete_ms(ms);
        efb_bind();
        if (samples > 1)
            log_warn("cannot create the %dx%d render targets for internal resolution %dx with %dx MSAA", w, h, scale,
                     samples);
        else
            log_warn("cannot create the %dx%d render targets for internal resolution %dx", w, h, scale);
        return false;
    }
    // the old contents, resampled: the paused picture and EFB copies made earlier stay valid
    glDisable(GL_SCISSOR_TEST);
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    glDepthMask(GL_TRUE);
    // (MSAA: the multisampled EFB resolved into the single-sample one first, colour and depth)
    if (g_samples > 1) resolve(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    if (rescale && efbW == g_efbW) {
        gl.BindFramebuffer(GL_READ_FRAMEBUFFER, g_efbFbo);
        gl.BindFramebuffer(GL_DRAW_FRAMEBUFFER, fbo[0]);
        gl.BlitFramebuffer(0, 0, ow, oh, 0, 0, w, h, GL_COLOR_BUFFER_BIT, GL_LINEAR);
        gl.BlitFramebuffer(0, 0, ow, oh, 0, 0, w, h, GL_DEPTH_BUFFER_BIT, GL_NEAREST);
        gl.BindFramebuffer(GL_READ_FRAMEBUFFER, g_xfbFbo);
        gl.BindFramebuffer(GL_DRAW_FRAMEBUFFER, fbo[1]);
        gl.BlitFramebuffer(0, 0, ow, oh, 0, 0, w, h, GL_COLOR_BUFFER_BIT, GL_LINEAR);
    } else if (rescale) {
        // native widescreen switched: the centre columns both widths have, black (far) beside them
        const int cw = std::min(g_efbW, efbW);
        const int sx = (g_efbW - cw) / 2 * g_scale, sw = cw * g_scale, dx = (efbW - cw) / 2 * scale, dw = cw * scale;
        glClearColor(0, 0, 0, 1);
        glClearDepth(1.0);
        gl.BindFramebuffer(GL_DRAW_FRAMEBUFFER, fbo[0]);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        gl.BindFramebuffer(GL_READ_FRAMEBUFFER, g_efbFbo);
        gl.BlitFramebuffer(sx, 0, sx + sw, oh, dx, 0, dx + dw, h, GL_COLOR_BUFFER_BIT, GL_LINEAR);
        gl.BlitFramebuffer(sx, 0, sx + sw, oh, dx, 0, dx + dw, h, GL_DEPTH_BUFFER_BIT, GL_NEAREST);
        gl.BindFramebuffer(GL_DRAW_FRAMEBUFFER, fbo[1]);
        glClear(GL_COLOR_BUFFER_BIT);
        gl.BindFramebuffer(GL_READ_FRAMEBUFFER, g_xfbFbo);
        gl.BlitFramebuffer(sx, 0, sx + sw, oh, dx, 0, dx + dw, h, GL_COLOR_BUFFER_BIT, GL_LINEAR);
    }
    if (rescale) {
        // the EFB and display copy framebuffers keep their names (other code holds them)
        gl.BindFramebuffer(GL_FRAMEBUFFER, g_efbFbo);
        gl.FramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, color, 0);
        gl.FramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, depth);
        gl.BindFramebuffer(GL_FRAMEBUFFER, g_xfbFbo);
        gl.FramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, xfb, 0);
        gl.DeleteFramebuffers(2, fbo);
        glDeleteTextures(1, &g_efbColor);
        gl.DeleteRenderbuffers(1, &g_efbDepth);
        glDeleteTextures(1, &g_xfbColor);
        g_efbColor = color;
        g_efbDepth = depth;
        g_xfbColor = xfb;
        const int old = g_scale, oldW = g_efbW;
        g_scale = scale;
        g_efbW = efbW;
        g_off = (efbW - kEfbW) / 2;
        texture_rescale_efb_copies(old, scale, oldW, efbW);
        if (oldW != efbW) {
            if (g_off)
                log_info("native widescreen: %dx%d logical EFB, the game's 640 columns at %d", g_efbW, kEfbH, g_off);
            else
                log_info("native widescreen off");
        }
    }
    // MSAA: the new multisampled EFB starts with those contents, each pixel's value in all of its
    // samples (a blit into a multisampled framebuffer replicates the source sample)
    if (samples > 1) {
        gl.BindFramebuffer(GL_READ_FRAMEBUFFER, g_efbFbo);
        gl.BindFramebuffer(GL_DRAW_FRAMEBUFFER, ms.fbo);
        gl.BlitFramebuffer(0, 0, w, h, 0, 0, w, h, GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT, GL_NEAREST);
    }
    const bool msaaChange = samples != g_samples;
    interp_reset();  // (frame interpolation: frames recorded with the old targets are not drawn again)
    delete_ms(g_ms);
    g_ms = ms;
    g_samples = samples;
    g_msDirty = false;
    g_errorChecks = samples > 1 ? 600 : 0;  // about 10 seconds of display copies (check_gl_errors)
    efb_bind();
    if (rescale) log_info("internal resolution %dx (%dx%d)", scale, w, h);
    if (samples > 1 || msaaChange) {
        for (GLenum e = glGetError(); e != GL_NO_ERROR; e = glGetError())
            log_warn("OpenGL error 0x%04X while setting up the render targets", e);
        if (samples > 1)
            log_info("MSAA %dx at %dx%d: render targets about %u MB", samples, w, h,
                     static_cast<unsigned>(gx_target_bytes(scale, samples) >> 20));
        else
            log_info("MSAA off");
    }
    return true;
}

unsigned gx_offscreen_target(int w, int h) {
    static GLuint fbo = 0, rb = 0;
    static int fw = 0, fh = 0;
    if (!fbo) {
        gl.GenFramebuffers(1, &fbo);
        gl.GenRenderbuffers(1, &rb);
    }
    if (fw != w || fh != h) {
        gl.BindRenderbuffer(GL_RENDERBUFFER, rb);
        gl.RenderbufferStorage(GL_RENDERBUFFER, GL_RGBA8, w, h);
        gl.BindFramebuffer(GL_FRAMEBUFFER, fbo);
        gl.FramebufferRenderbuffer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_RENDERBUFFER, rb);
        fw = w;
        fh = h;
        efb_bind();
    }
    return fbo;
}

void gx_read_target(unsigned target, int w, int h, std::vector<u8>& rgba) {
    rgba.resize(static_cast<size_t>(w) * h * 4);
    gl.BindFramebuffer(GL_READ_FRAMEBUFFER, target);
    glReadPixels(0, 0, w, h, GL_RGBA, GL_UNSIGNED_BYTE, rgba.data());
    gl.BindFramebuffer(GL_READ_FRAMEBUFFER, 0);
    efb_bind();
}

void gx_draw_rgba(const u8* rgba, int width, int height, int x, int y, int w, int h) {
    if (g_interpRecord) interp_movie();  // (frame interpolation: a movie frame is not drawn again)
    static GLuint tex = 0, fbo = 0;
    static int texW = 0, texH = 0;
    if (!tex) {
        glGenTextures(1, &tex);
        gl.GenFramebuffers(1, &fbo);
    }
    glBindTexture(GL_TEXTURE_2D, tex);
    if (texW != width || texH != height) {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        texW = width;
        texH = height;
        gl.BindFramebuffer(GL_FRAMEBUFFER, fbo);
        gl.FramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, tex, 0);
    }
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, width, height, GL_RGBA, GL_UNSIGNED_BYTE, rgba);
    // rows are top-down: flip while blitting into the bottom-up EFB
    const int s = g_scale;
    x += g_off;  // (native widescreen: in the centre, black beside it)
    glDisable(GL_SCISSOR_TEST);
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    gl.BindFramebuffer(GL_READ_FRAMEBUFFER, fbo);
    gl.BindFramebuffer(GL_DRAW_FRAMEBUFFER, g_efbFbo);
    gl.BlitFramebuffer(0, 0, width, height, x * s, (kEfbH - y) * s, (x + w) * s, (kEfbH - y - h) * s,
                       GL_COLOR_BUFFER_BIT, GL_LINEAR);
    if (g_samples > 1) {
        // MSAA: the same rectangle into every sample of the multisampled EFB (a blit into it cannot
        // scale, so the frame goes through the single-sample EFB)
        const int x0 = x * s, x1 = (x + w) * s, y0 = (kEfbH - y - h) * s, y1 = (kEfbH - y) * s;
        gl.BindFramebuffer(GL_READ_FRAMEBUFFER, g_efbFbo);
        gl.BindFramebuffer(GL_DRAW_FRAMEBUFFER, g_ms.fbo);
        gl.BlitFramebuffer(x0, y0, x1, y1, x0, y0, x1, y1, GL_COLOR_BUFFER_BIT, GL_NEAREST);
        g_msDirty = true;
    }
    efb_bind();
}

namespace {
const char* kImageFs = R"(#version 330 core
uniform sampler2D uImage;
uniform vec4 uRect;     // destination rectangle in GL pixels: x, y (bottom-up), w, h
uniform float uAlpha;
out vec4 o;
void main() {
    vec2 uv = (gl_FragCoord.xy - uRect.xy) / uRect.zw;
    o = vec4(texture(uImage, vec2(uv.x, 1.0 - uv.y)).rgb, uAlpha);
}
)";
}  // namespace

void gx_draw_image(const u8* rgba, int width, int height, int x, int y, int w, int h, int windowW, int windowH,
                   float opacity, bool nearest, unsigned target) {
    static GLuint prog = 0, vao = 0, tex = 0;
    static GLint uRect = -1, uAlpha = -1;
    static int texW = 0, texH = 0;
    if (w <= 0 || h <= 0 || width <= 0 || height <= 0) return;
    if (!prog) {
        GLuint vs = copy_shader(GL_VERTEX_SHADER, kCopyVs), fs = copy_shader(GL_FRAGMENT_SHADER, kImageFs);
        prog = gl.CreateProgram();
        gl.AttachShader(prog, vs);
        gl.AttachShader(prog, fs);
        gl.BindFragDataLocation(prog, 0, "o");
        gl.LinkProgram(prog);
        GLint ok = 0;
        gl.GetProgramiv(prog, GL_LINK_STATUS, &ok);
        if (!ok) log_error("image program link failed");
        gl.DeleteShader(vs);
        gl.DeleteShader(fs);
        uRect = gl.GetUniformLocation(prog, "uRect");
        uAlpha = gl.GetUniformLocation(prog, "uAlpha");
        gl.UseProgram(prog);
        gl.Uniform1i(gl.GetUniformLocation(prog, "uImage"), 0);
        gl.GenVertexArrays(1, &vao);
        glGenTextures(1, &tex);
    }
    gl.ActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, tex);
    if (texW != width || texH != height) {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        texW = width;
        texH = height;
    }
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, width, height, GL_RGBA, GL_UNSIGNED_BYTE, rgba);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, nearest ? GL_NEAREST : GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, nearest ? GL_NEAREST : GL_LINEAR);
    // Draw state is restored by apply_pixel_state() before the next GX draw.
    gl.BindFramebuffer(GL_DRAW_FRAMEBUFFER, target);
    const int gy = windowH - y - h;
    glViewport(x, gy, w, h);
    glDisable(GL_SCISSOR_TEST);
    glDisable(GL_COLOR_LOGIC_OP);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    glEnable(GL_BLEND);
    gl.BlendEquationSeparate(GL_FUNC_ADD, GL_FUNC_ADD);
    gl.BlendFuncSeparate(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_ZERO, GL_ONE);
    gl.UseProgram(prog);
    gl.Uniform4f(uRect, static_cast<f32>(x), static_cast<f32>(gy), static_cast<f32>(w), static_cast<f32>(h));
    gl.Uniform1f(uAlpha, std::clamp(opacity, 0.0f, 1.0f));
    gl.BindVertexArray(vao);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    glDisable(GL_BLEND);
    glBindTexture(GL_TEXTURE_2D, 0);
    efb_bind();
}

void gx_screenshot_xfb(std::vector<u8>& rgba, int& w, int& h) {
    w = g_efbW * g_scale;
    h = kEfbH * g_scale;
    rgba.resize(static_cast<size_t>(w) * h * 4);
    gl.BindFramebuffer(GL_READ_FRAMEBUFFER, g_xfbFbo);
    glReadPixels(0, 0, w, h, GL_RGBA, GL_UNSIGNED_BYTE, rgba.data());
    gl.BindFramebuffer(GL_READ_FRAMEBUFFER, 0);
    efb_bind();
}

bool gx_capture_xfb(int w, int h, std::vector<u8>& rgba) {
    if (!g_xfbValid || w <= 0 || h <= 0) return false;
    // the game's 640x448 in the display copy (centred with native widescreen), bilinear into a target
    // k times the picture's size, then k x k pixels averaged: a small read, no aliasing
    const int sx0 = g_off * g_scale, sx1 = (g_off + kEfbW) * g_scale, sy1 = kEfbH * g_scale;
    const int k = std::clamp((sx1 - sx0) / w, 1, 4);
    const int tw = w * k, th = h * k;
    static GLuint fbo = 0, rb = 0;
    static int fw = 0, fh = 0;
    if (!fbo) {
        gl.GenFramebuffers(1, &fbo);
        gl.GenRenderbuffers(1, &rb);
    }
    if (fw != tw || fh != th) {
        gl.BindRenderbuffer(GL_RENDERBUFFER, rb);
        gl.RenderbufferStorage(GL_RENDERBUFFER, GL_RGBA8, tw, th);
        gl.BindFramebuffer(GL_FRAMEBUFFER, fbo);
        gl.FramebufferRenderbuffer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_RENDERBUFFER, rb);
        fw = tw;
        fh = th;
    }
    const GLboolean scissor = glIsEnabled(GL_SCISSOR_TEST);
    GLboolean mask[4];
    glGetBooleanv(GL_COLOR_WRITEMASK, mask);
    glDisable(GL_SCISSOR_TEST);
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    gl.BindFramebuffer(GL_READ_FRAMEBUFFER, g_xfbFbo);
    gl.BindFramebuffer(GL_DRAW_FRAMEBUFFER, fbo);
    gl.BlitFramebuffer(sx0, 0, sx1, sy1, 0, 0, tw, th, GL_COLOR_BUFFER_BIT, GL_LINEAR);
    std::vector<u8> big(static_cast<size_t>(tw) * th * 4);
    gl.BindFramebuffer(GL_READ_FRAMEBUFFER, fbo);
    glReadPixels(0, 0, tw, th, GL_RGBA, GL_UNSIGNED_BYTE, big.data());
    gl.BindFramebuffer(GL_READ_FRAMEBUFFER, 0);
    gl.BindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);
    glColorMask(mask[0], mask[1], mask[2], mask[3]);
    if (scissor) glEnable(GL_SCISSOR_TEST);
    efb_bind();
    rgba.assign(static_cast<size_t>(w) * h * 4, 255);
    for (int y = 0; y < h; ++y)
        for (int x = 0; x < w; ++x) {
            u32 sum[3] = {};
            for (int j = 0; j < k; ++j) {
                // (GL rows are bottom-up)
                const u8* p = big.data() + (static_cast<size_t>(th - 1 - (y * k + j)) * tw + static_cast<size_t>(x) * k) * 4;
                for (int i = 0; i < k; ++i, p += 4) {
                    sum[0] += p[0];
                    sum[1] += p[1];
                    sum[2] += p[2];
                }
            }
            u8* o = rgba.data() + (static_cast<size_t>(y) * w + x) * 4;
            const u32 n = static_cast<u32>(k * k);
            for (int c = 0; c < 3; ++c) o[c] = static_cast<u8>((sum[c] + n / 2) / n);
        }
    return true;
}
