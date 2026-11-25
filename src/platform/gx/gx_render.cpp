// OpenGL backend: embedded frame buffer (EFB), draw submission and the
// display copy (XFB) that is presented to the window.
#include "platform/gx/gx_internal.h"
#include "platform/gx/gx_present.h"
#include "platform/host.h"

#include "common/log.h"

#include <SDL3/SDL_video.h>

#include <algorithm>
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
GLuint g_vao = 0, g_vbo = 0;
int g_scale = 2;
bool g_xfbValid = false;
bool g_displayFilter = false;
std::vector<Vertex> g_triangles;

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
    const int w = kEfbW * g_scale, h = kEfbH * g_scale;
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
    int w = kEfbW * g_scale, h = kEfbH * g_scale;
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

void apply_pixel_state() {
    int s = g_scale;
    const f32* vp = g.viewport;
    glViewport(static_cast<GLint>((vp[0] - kGuardBand) * s),
               static_cast<GLint>((kEfbH - (vp[1] + vp[3]) - kGuardBand) * s),
               static_cast<GLsizei>((vp[2] + 2.0f * kGuardBand) * s), static_cast<GLsizei>((vp[3] + 2.0f * kGuardBand) * s));
    glDepthRange(vp[4], vp[5]);
    glEnable(GL_SCISSOR_TEST);
    glScissor(g.scissor[0] * s, (kEfbH - (g.scissor[1] + g.scissor[3])) * s, g.scissor[2] * s, g.scissor[3] * s);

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

void upload_uniforms(const ShaderProgram& p) {
    gl.Uniform4fv(p.uPosMtx, 30, &g.posMtx[0][0]);
    gl.Uniform4fv(p.uNrmMtx, 30, &g.nrmMtx[0][0]);
    gl.Uniform4fv(p.uTexMtx, 30, &g.texMtx[0][0]);
    gl.Uniform4fv(p.uProj, 4, g.proj);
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
    gl.Uniform4f(p.uGuard, g.viewport[2] / (g.viewport[2] + 2.0f * kGuardBand),
                 g.viewport[3] / (g.viewport[3] + 2.0f * kGuardBand), 0.0f, 0.0f);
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

void render_init() {
    create_targets();
    gl.GenVertexArrays(1, &g_vao);
    gl.GenBuffers(1, &g_vbo);
    gl.BindVertexArray(g_vao);
    gl.BindBuffer(GL_ARRAY_BUFFER, g_vbo);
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
            log_info("       tex %ux%u fmt %u", t.width, t.height, t.format);
        }
    }
    log_info("  tevreg (%.3f %.3f %.3f %.3f) (%.3f %.3f %.3f %.3f) k0 (%.3f %.3f %.3f %.3f)", g.tevColor[1][0],
             g.tevColor[1][1], g.tevColor[1][2], g.tevColor[1][3], g.tevColor[2][0], g.tevColor[2][1],
             g.tevColor[2][2], g.tevColor[2][3], g.kColor[0][0], g.kColor[0][1], g.kColor[0][2], g.kColor[0][3]);
}

void render_draw(int primitive, const Vertex* v, int count) {
    if (count <= 0) return;
    if (host_config().traceGx >= 0 && static_cast<u32>(host_config().traceGx) == host_frame_count())
        trace_draw(primitive, v, count);
    GLenum mode;
    const Vertex* data = v;
    int n = count;
    switch (primitive & 0xF8) {
    case GX_QUADS:
        g_triangles.clear();
        for (int i = 0; i + 3 < count; i += 4) {
            g_triangles.push_back(v[i]);
            g_triangles.push_back(v[i + 1]);
            g_triangles.push_back(v[i + 2]);
            g_triangles.push_back(v[i]);
            g_triangles.push_back(v[i + 2]);
            g_triangles.push_back(v[i + 3]);
        }
        data = g_triangles.data();
        n = static_cast<int>(g_triangles.size());
        mode = GL_TRIANGLES;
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
    const ShaderProgram& p = shader_for_state();
    gl.UseProgram(p.program);
    upload_uniforms(p);
    for (int i = 0; i < g.numTevStages; ++i) {
        const TevStage& s = g.tev[i];
        if (s.texMap == 0xFF || !g.texMapValid[s.texMap & 7]) continue;
        gl.ActiveTexture(GL_TEXTURE0 + (s.texMap & 7));
        texture_get(s.texMap & 7);
    }
    gl.ActiveTexture(GL_TEXTURE0);
    apply_pixel_state();
    gl.BindVertexArray(g_vao);
    gl.BindBuffer(GL_ARRAY_BUFFER, g_vbo);
    gl.BufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(sizeof(Vertex) * n), data, GL_STREAM_DRAW);
    // MSAA: lines are rasterised single-sample (every sample of a pixel the line covers). Multisampled
    // wide lines are rectangles with the width across the line, so diagonal ones come out up to 41 %
    // wider than the GX width and the bars of the Action Trigger frame half-covered rows; the
    // single-sample rule puts the width along the minor axis like GX, so lines match MSAA off pixel
    // for pixel (they keep their stair steps, as on the console).
    const bool singleSample = g_samples > 1 && (mode == GL_LINES || mode == GL_LINE_STRIP);
    if (singleSample) glDisable(GL_MULTISAMPLE);
    glDrawArrays(mode, 0, n);
    if (singleSample) glEnable(GL_MULTISAMPLE);
    g_msDirty = true;
}

}  // namespace gxi

void GXCopyDisp(void*, int clear) {
    if (g_displayFilter) {
        // the console's display copy with its deflicker filter (setting; resolves the EFB first
        // with MSAA)
        efb_copy_pass(g_xfbFbo, 0, 0, kEfbW, kEfbH, false, -1, true);
    } else {
        int w = kEfbW * g_scale, h = kEfbH * g_scale;
        glDisable(GL_SCISSOR_TEST);
        // MSAA: the multisampled EFB resolved straight into the display copy (every channel, see
        // resolve())
        if (g_samples > 1) glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
        gl.BindFramebuffer(GL_READ_FRAMEBUFFER, g_samples > 1 ? g_ms.fbo : g_efbFbo);
        gl.BindFramebuffer(GL_DRAW_FRAMEBUFFER, g_xfbFbo);
        gl.BlitFramebuffer(0, 0, w, h, 0, 0, w, h, GL_COLOR_BUFFER_BIT, GL_NEAREST);
    }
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
    }
    if (g_samples > 1 && g_errorChecks > 0) {
        --g_errorChecks;
        check_gl_errors();
    }
    texture_new_frame();
}

void gx_init(int scale) {
    g_scale = scale < 1 ? 1 : scale;
    render_init();
}

void gx_set_display_filter(bool on) { g_displayFilter = on; }

namespace {

// The window output with the picture options: the display copy sampled through its own filter
// (area: trilinear over a mip chain made each frame), then gamma and brightness.
const char* kPresentFs = R"(#version 330 core
uniform sampler2D uXfb;
uniform vec4 uRect;   // destination rectangle in window pixels: x, y, w, h
uniform vec4 uLevel;  // brightness factor, 1 / gamma
out vec4 o;
void main() {
    vec2 uv = (gl_FragCoord.xy - uRect.xy) / uRect.zw;
    vec3 c = texture(uXfb, uv).rgb;
    o = vec4(clamp(pow(c, vec3(uLevel.y)) * uLevel.x, 0.0, 1.0), 1.0);
}
)";

void present_pass(int dx, int dy, int dw, int dh, const PresentOptions& o) {
    static GLuint prog = 0, vao = 0;
    static GLint uRect = -1, uLevel = -1;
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
    gl.ActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, g_xfbColor);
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
// divided by a whole number when the window is smaller) and the width follows 4:3. The 640 pixel
// wide picture has non-square pixels, so the columns cannot be whole multiples as well.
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
    const int w = h * 4 / 3;
    if (h <= 0 || w > windowW) return false;
    dw = w;
    dh = h;
    return true;
}

}  // namespace

void gx_present(int windowW, int windowH, const PresentOptions& o, unsigned target) {
    gl.BindFramebuffer(GL_DRAW_FRAMEBUFFER, target);
    glDisable(GL_SCISSOR_TEST);
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    glViewport(0, 0, windowW, windowH);
    glClearColor(0, 0, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT);
    if (!g_xfbValid || windowW <= 0 || windowH <= 0) {
        efb_bind();
        return;
    }
    // The original picture is 640x448 shown on a 4:3 display.
    int dw = windowW, dh = windowH;
    if (!o.stretch && !(o.integer && integer_rect(windowW, windowH, dw, dh))) {
        if (windowW * 3 > windowH * 4) {
            dw = windowH * 4 / 3;
        } else {
            dh = windowW * 3 / 4;
        }
    }
    int dx = (windowW - dw) / 2, dy = (windowH - dh) / 2;
    if (o.filter == 2 || o.brightness != 100 || o.gamma != 100) {
        present_pass(dx, dy, dw, dh, o);
    } else {
        gl.BindFramebuffer(GL_READ_FRAMEBUFFER, g_xfbFbo);
        gl.BlitFramebuffer(0, 0, kEfbW * g_scale, kEfbH * g_scale, dx, dy, dx + dw, dy + dh, GL_COLOR_BUFFER_BIT,
                           o.filter == 1 ? GL_NEAREST : GL_LINEAR);
        gl.BindFramebuffer(GL_READ_FRAMEBUFFER, 0);
    }
    efb_bind();
}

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

u64 gx_target_bytes(int scale, int msaa) {
    // EFB colour, EFB depth (24 bits, usually stored in 32), display copy, and one full-screen EFB copy
    // texture; MSAA adds the multisampled colour and depth (4 + 4 bytes per sample)
    const u64 pixels = static_cast<u64>(kEfbW) * kEfbH * scale * scale;
    return pixels * 16 + (msaa > 1 ? pixels * 8 * static_cast<u64>(msaa) : 0);
}

int gx_scale() { return g_scale; }

int gx_msaa() { return g_samples; }

void gx_rebind() { efb_bind(); }

bool gx_set_scale(int scale) { return gx_set_targets(scale, g_samples); }

bool gx_set_msaa(int samples) { return gx_set_targets(g_scale, samples); }

bool gx_set_targets(int scale, int samples) {
    if (scale < 1 || samples < 1) return false;
    if (scale == g_scale && samples == g_samples) return true;
    const bool rescale = scale != g_scale;
    const int ow = kEfbW * g_scale, oh = kEfbH * g_scale, w = kEfbW * scale, h = kEfbH * scale;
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
    if (rescale) {
        gl.BindFramebuffer(GL_READ_FRAMEBUFFER, g_efbFbo);
        gl.BindFramebuffer(GL_DRAW_FRAMEBUFFER, fbo[0]);
        gl.BlitFramebuffer(0, 0, ow, oh, 0, 0, w, h, GL_COLOR_BUFFER_BIT, GL_LINEAR);
        gl.BlitFramebuffer(0, 0, ow, oh, 0, 0, w, h, GL_DEPTH_BUFFER_BIT, GL_NEAREST);
        gl.BindFramebuffer(GL_READ_FRAMEBUFFER, g_xfbFbo);
        gl.BindFramebuffer(GL_DRAW_FRAMEBUFFER, fbo[1]);
        gl.BlitFramebuffer(0, 0, ow, oh, 0, 0, w, h, GL_COLOR_BUFFER_BIT, GL_LINEAR);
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
        const int old = g_scale;
        g_scale = scale;
        texture_rescale_efb_copies(old, scale);
    }
    // MSAA: the new multisampled EFB starts with those contents, each pixel's value in all of its
    // samples (a blit into a multisampled framebuffer replicates the source sample)
    if (samples > 1) {
        gl.BindFramebuffer(GL_READ_FRAMEBUFFER, g_efbFbo);
        gl.BindFramebuffer(GL_DRAW_FRAMEBUFFER, ms.fbo);
        gl.BlitFramebuffer(0, 0, w, h, 0, 0, w, h, GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT, GL_NEAREST);
    }
    const bool msaaChange = samples != g_samples;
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

void gx_screenshot_xfb(std::vector<u8>& rgba, int& w, int& h) {
    w = kEfbW * g_scale;
    h = kEfbH * g_scale;
    rgba.resize(static_cast<size_t>(w) * h * 4);
    gl.BindFramebuffer(GL_READ_FRAMEBUFFER, g_xfbFbo);
    glReadPixels(0, 0, w, h, GL_RGBA, GL_UNSIGNED_BYTE, rgba.data());
    gl.BindFramebuffer(GL_READ_FRAMEBUFFER, 0);
    efb_bind();
}
