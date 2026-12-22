// Generates GLSL programs that reproduce the GX lighting, texgen and TEV
// configuration. Programs are cached by the configuration bytes.
#include "platform/gx/gx_internal.h"
#include "platform/gx/gx_shadercache.h"

#include "common/log.h"
#include "platform/perf.h"

#include <cstdio>
#include <string>
#include <unordered_map>
#include <utility>

using namespace gxi;

namespace {

std::unordered_map<std::string, ShaderProgram> g_programs;

std::string make_key() {
    std::string key;
    key.reserve(256);
    auto put = [&](u8 v) { key.push_back(static_cast<char>(v)); };
    put(g.numChans);
    for (int i = 0; i < 4; ++i) {
        const ChanCtrl& c = g.chans[i];
        put(c.enable);
        put(c.ambSrc);
        put(c.matSrc);
        put(c.enable ? c.diffFn : 0);
        put(c.enable ? c.attnFn : 0);
        put(c.enable ? c.lightMask : 0);
    }
    put(g.numTexGens);
    for (int i = 0; i < g.numTexGens; ++i) {
        const TexGen& t = g.texGens[i];
        put(t.type);
        put(t.src);
        put(t.mtx);
    }
    put(g.numTevStages);
    for (int i = 0; i < g.numTevStages; ++i) {
        const TevStage& s = g.tev[i];
        bool hasTex = s.texMap != 0xFF && g.texMapValid[s.texMap & 7];
        put(s.texCoord);
        put(hasTex ? s.texMap : 0xFF);
        put(s.channel);
        put(s.ca); put(s.cb); put(s.cc); put(s.cd);
        put(s.cop); put(s.cbias); put(s.cscale); put(s.cclamp); put(s.cout);
        put(s.aa); put(s.ab); put(s.ac); put(s.ad);
        put(s.aop); put(s.abias); put(s.ascale); put(s.aclamp); put(s.aout);
        put(s.kcsel); put(s.kasel);
        put(s.rasSwap); put(s.texSwap);
    }
    for (int i = 0; i < 4; ++i)
        for (int k = 0; k < 4; ++k) put(g.swapTable[i][k]);
    put(g.alphaComp0);
    put(g.alphaOp);
    put(g.alphaComp1);
    put(g.fogType);
    put(g.drawingPoints ? g.pointTexEnable : static_cast<u8>(0));
    put(g.drawingPoints ? g.pointTexOff : static_cast<u8>(0));
    put(static_cast<u8>(efb_samples() > 1));  // MSAA: centroid interpolation (use_centroid)
    put(static_cast<u8>(g_vertexBlend));      // frame interpolation: positions blended from two frames
    return key;
}

const char* kVertexHeader = R"(#version 330 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNrm;
layout(location = 2) in vec4 aClr0;
layout(location = 3) in vec4 aClr1;
layout(location = 4) in vec2 aTex0;
layout(location = 5) in vec2 aTex1;
layout(location = 6) in vec2 aTex2;
layout(location = 7) in vec2 aTex3;
layout(location = 8) in vec2 aTex4;
layout(location = 9) in vec2 aTex5;
layout(location = 10) in vec2 aTex6;
layout(location = 11) in vec2 aTex7;
layout(location = 12) in float aMtx;
uniform vec4 uPosMtx[30];
uniform vec4 uNrmMtx[30];
uniform vec4 uTexMtx[30];
uniform vec4 uProj[4];
uniform vec4 uAmb[2];
uniform vec4 uMat[2];
uniform vec4 uLightPos[8];
uniform vec4 uLightDir[8];
uniform vec4 uLightColor[8];
uniform vec4 uLightCos[8];
uniform vec4 uLightDist[8];
uniform vec4 uGuard;
out vec4 vClr0;
out vec4 vClr1;
out vec3 vTex[8];
vec3 xform(vec4 r0, vec4 r1, vec4 r2, vec4 v) { return vec3(dot(r0, v), dot(r1, v), dot(r2, v)); }
void main() {
    int m = int(aMtx + 0.5) * 3;
    vec4 p = vec4(aPos, 1.0);
    vec3 vp = xform(uPosMtx[m], uPosMtx[m + 1], uPosMtx[m + 2], p);
    vec3 vn = vec3(dot(uNrmMtx[m].xyz, aNrm), dot(uNrmMtx[m + 1].xyz, aNrm), dot(uNrmMtx[m + 2].xyz, aNrm));
    float nl = length(vn);
    vn = nl > 0.0 ? vn / nl : vec3(0.0, 0.0, 1.0);
    vec4 vp4 = vec4(vp, 1.0);
    vec4 clip = vec4(dot(uProj[0], vp4), dot(uProj[1], vp4), dot(uProj[2], vp4), dot(uProj[3], vp4));
    clip.z = clip.z * 2.0 + clip.w;
    clip.xy *= uGuard.xy;  // guard band: the GL viewport is wider than the GX viewport
    gl_Position = clip;
    ivec4 lacc;
    vec3 ldir;
    float dist;
    float diff;
    float att;
)";

std::string light_code(int chanIndex, bool alpha) {
    // chanIndex 0/1 = COLOR0/COLOR1 (rgb) or ALPHA0/ALPHA1 (a)
    const ChanCtrl& c = g.chans[chanIndex + (alpha ? 2 : 0)];
    std::string vtx = chanIndex == 0 ? "aClr0" : "aClr1";
    std::string mat = c.matSrc ? vtx : "uMat[" + std::to_string(chanIndex) + "]";
    std::string out;
    std::string target = std::string(chanIndex == 0 ? "vClr0" : "vClr1") + (alpha ? ".a" : ".rgb");
    std::string sw = alpha ? ".a" : ".rgb";
    if (!c.enable) {
        out += "    " + target + " = (" + mat + ")" + sw + ";\n";
        return out;
    }
    std::string amb = c.ambSrc ? vtx : "uAmb[" + std::to_string(chanIndex) + "]";
    // XF lighting is integer: 8-bit ambient and light colours, each light term
    // rounded, the sum clamped to 0..255, then (mat * (lacc + (lacc >> 7))) >> 8
    // (Dolphin LightingShaderGen).
    out += "    lacc = ivec4(round(" + amb + " * 255.0));\n";
    for (int l = 0; l < 8; ++l) {
        if (!(c.lightMask & (1 << l))) continue;
        std::string L = std::to_string(l);
        out += "    ldir = uLightPos[" + L + "].xyz - vp; dist = length(ldir); ldir = dist > 0.0 ? ldir / dist : vec3(0.0, 0.0, 1.0);\n";
        if (c.diffFn == 0)
            out += "    diff = 1.0;\n";
        else if (c.diffFn == 1)
            out += "    diff = dot(vn, ldir);\n";
        else
            out += "    diff = max(dot(vn, ldir), 0.0);\n";
        if (c.attnFn == 1) {
            out += "    { float cs = max(0.0, dot(ldir, uLightDir[" + L + "].xyz));\n";
            out += "      att = max(0.0, uLightCos[" + L + "].x + uLightCos[" + L + "].y * cs + uLightCos[" + L + "].z * cs * cs)"
                   " / max(1e-6, uLightDist[" + L + "].x + uLightDist[" + L + "].y * dist + uLightDist[" + L + "].z * dist * dist); }\n";
        } else {
            out += "    att = 1.0;\n";
        }
        out += "    lacc += ivec4(round(diff * att * round(uLightColor[" + L + "] * 255.0)));\n";
    }
    out += "    lacc = clamp(lacc, 0, 255);\n";
    out += "    { ivec4 mi = ivec4(round((" + mat + ") * 255.0)); " + target +
           " = (vec4((mi * (lacc + (lacc >> 7))) >> 8) / 255.0)" + sw + "; }\n";
    return out;
}

std::string texgen_code(int i) {
    const TexGen& t = g.texGens[i];
    std::string I = std::to_string(i);
    std::string src;
    if (t.type == 10) {  // SRTG: color as coordinate
        std::string c = t.src == 20 ? "vClr1" : "vClr0";
        return "    vTex[" + I + "] = vec3(" + c + ".r, " + c + ".g, 1.0);\n";
    }
    if (t.type >= 2 && t.type <= 9) {  // bump: pass-through of the source coordinate
        return "    vTex[" + I + "] = vec3(aTex" + std::to_string(t.src >= 4 && t.src <= 11 ? t.src - 4 : 0) + ", 1.0);\n";
    }
    if (t.src == 0)
        src = "vec4(aPos, 1.0)";
    else if (t.src == 1)
        src = "vec4(aNrm, 1.0)";
    else if (t.src >= 4 && t.src <= 11)
        src = "vec4(aTex" + std::to_string(t.src - 4) + ", 1.0, 1.0)";
    else
        src = "vec4(aTex0, 1.0, 1.0)";
    if (t.mtx == GX_IDENTITY) {
        return "    vTex[" + I + "] = vec3((" + src + ").xy, 1.0);\n";
    }
    std::string arr = t.mtx < 30 ? "uPosMtx" : "uTexMtx";
    int row = t.mtx < 30 ? t.mtx : t.mtx - 30;
    std::string r0 = arr + "[" + std::to_string(row) + "]";
    std::string r1 = arr + "[" + std::to_string(row + 1) + "]";
    std::string r2 = arr + "[" + std::to_string(row + 2) + "]";
    std::string s = "    { vec4 s = " + src + ";\n";
    if (t.type == GX_MTX2x4)
        s += "      vTex[" + I + "] = vec3(dot(" + r0 + ", s), dot(" + r1 + ", s), 1.0); }\n";
    else
        s += "      vTex[" + I + "] = vec3(dot(" + r0 + ", s), dot(" + r1 + ", s), dot(" + r2 + ", s)); }\n";
    return s;
}

// MSAA: the colours and texture coordinates are interpolated at a covered sample (centroid), not at
// the pixel centre, which can lie outside a primitive that covers the pixel only partly (texture
// coordinates beyond the primitive's edge would pick texels of a neighbouring atlas image). Without
// MSAA the shaders stay as they are.
void use_centroid(std::string& s, const char* storage) {
    if (efb_samples() <= 1) return;
    for (const char* v : {" vec4 vClr0;", " vec4 vClr1;", " vec3 vTex[8];"}) {
        const size_t at = s.find(std::string(storage) + v);
        if (at != std::string::npos) s.insert(at, "centroid ");
    }
}

std::string build_vertex() {
    std::string s = kVertexHeader;
    use_centroid(s, "out");
    s += "    vClr0 = vec4(0.0);\n    vClr1 = vec4(0.0);\n";
    if (g.numChans >= 1) {
        s += light_code(0, false);
        s += light_code(0, true);
    }
    if (g.numChans >= 2) {
        s += light_code(1, false);
        s += light_code(1, true);
    }
    s += "    vClr0 = clamp(vClr0, 0.0, 1.0);\n    vClr1 = clamp(vClr1, 0.0, 1.0);\n";
    for (int i = 0; i < 8; ++i) {
        if (i < g.numTexGens)
            s += texgen_code(i);
        else
            s += "    vTex[" + std::to_string(i) + "] = vec3(0.0, 0.0, 1.0);\n";
    }
    s += "}\n";
    if (g_vertexBlend) {
        // frame interpolation: the positions and normals between the frame before (attributes 13 and
        // 14) and the last frame (aPos, aNrm) at uVertBlend, in place of aPos and aNrm
        const std::string mainLine = "void main() {\n";
        const size_t at = s.find(mainLine);
        std::string body = s.substr(at + mainLine.size());
        for (const auto& [from, to] : {std::pair<std::string, std::string>{"aPos", "bPos"}, {"aNrm", "bNrm"}})
            for (size_t i = body.find(from); i != std::string::npos; i = body.find(from, i + to.size()))
                body.replace(i, from.size(), to);
        s = s.substr(0, at) +
            "layout(location = 13) in vec3 aPos0;\nlayout(location = 14) in vec3 aNrm0;\nuniform float uVertBlend;\n" +
            mainLine + "    vec3 bPos = mix(aPos0, aPos, uVertBlend);\n    vec3 bNrm = mix(aNrm0, aNrm, uVertBlend);\n" +
            body;
    }
    return s;
}

const char* kFragmentHeader = R"(#version 330 core
in vec4 vClr0;
in vec4 vClr1;
in vec3 vTex[8];
uniform sampler2D uSampler[8];
uniform vec4 uTevColor[4];
uniform vec4 uKColor[4];
uniform vec4 uAlphaRef;
uniform vec4 uFog;
uniform vec4 uFogColor;
out vec4 fragColor;
vec3 tevClamp(vec3 v, bool c) { return c ? clamp(v, 0.0, 1.0) : clamp(v, -1024.0 / 255.0, 1023.0 / 255.0); }
float tevClamp(float v, bool c) { return c ? clamp(v, 0.0, 1.0) : clamp(v, -1024.0 / 255.0, 1023.0 / 255.0); }
float q8(float v) { return floor(clamp(v, 0.0, 1.0) * 255.0 + 0.5); }
void main() {
    vec4 prev = uTevColor[0];
    vec4 c0 = uTevColor[1];
    vec4 c1 = uTevColor[2];
    vec4 c2 = uTevColor[3];
    vec4 tex = vec4(0.0);
    vec4 ras = vec4(0.0);
    vec4 konst = vec4(1.0);
)";

const char* kSwizzle = "rgba";

std::string swizzle(int table) {
    std::string s = ".";
    for (int i = 0; i < 4; ++i) s += kSwizzle[g.swapTable[table][i] & 3];
    return s;
}

std::string color_arg(int a) {
    switch (a) {
    case 0: return "prev.rgb";
    case 1: return "prev.aaa";
    case 2: return "c0.rgb";
    case 3: return "c0.aaa";
    case 4: return "c1.rgb";
    case 5: return "c1.aaa";
    case 6: return "c2.rgb";
    case 7: return "c2.aaa";
    case 8: return "tex.rgb";
    case 9: return "tex.aaa";
    case 10: return "ras.rgb";
    case 11: return "ras.aaa";
    case 12: return "vec3(1.0)";
    case 13: return "vec3(0.5)";
    case 14: return "konst.rgb";
    default: return "vec3(0.0)";
    }
}

std::string alpha_arg(int a) {
    switch (a) {
    case 0: return "prev.a";
    case 1: return "c0.a";
    case 2: return "c1.a";
    case 3: return "c2.a";
    case 4: return "tex.a";
    case 5: return "ras.a";
    case 6: return "konst.a";
    default: return "0.0";
    }
}

std::string konst_color(int sel) {
    static const char* frac[8] = {"1.0", "0.875", "0.75", "0.625", "0.5", "0.375", "0.25", "0.125"};
    if (sel < 8) return std::string("vec3(") + frac[sel] + ")";
    if (sel >= 12 && sel <= 15) return "uKColor[" + std::to_string(sel - 12) + "].rgb";
    if (sel >= 16 && sel <= 31) {
        int reg = (sel - 16) & 3;
        int comp = (sel - 16) >> 2;
        return "uKColor[" + std::to_string(reg) + "]." + std::string(3, kSwizzle[comp]);
    }
    return "vec3(1.0)";
}

std::string konst_alpha(int sel) {
    static const char* frac[8] = {"1.0", "0.875", "0.75", "0.625", "0.5", "0.375", "0.25", "0.125"};
    if (sel < 8) return frac[sel];
    if (sel >= 16 && sel <= 31) {
        int reg = (sel - 16) & 3;
        int comp = (sel - 16) >> 2;
        return "uKColor[" + std::to_string(reg) + "]." + std::string(1, kSwizzle[comp]);
    }
    return "1.0";
}

const char* reg_name(int r) {
    switch (r) {
    case 1: return "c0";
    case 2: return "c1";
    case 3: return "c2";
    default: return "prev";
    }
}

const char* scale_str(int s) {
    switch (s) {
    case 1: return "2.0";
    case 2: return "4.0";
    case 3: return "0.5";
    default: return "1.0";
    }
}

const char* bias_str(int b) {
    switch (b) {
    case 1: return " + 0.5";
    case 2: return " - 0.5";
    default: return "";
    }
}

std::string compare_code(const std::string& a, const std::string& b, int op, bool alpha) {
    // op 8..15: R8_GT, R8_EQ, GR16_GT, GR16_EQ, BGR24_GT, BGR24_EQ, RGB8_GT/A8_GT, RGB8_EQ/A8_EQ
    bool gt = (op & 1) == 0;
    if (alpha || op >= 14) {
        if (alpha) return gt ? "(q8(" + a + ") > q8(" + b + ") ? 1.0 : 0.0)" : "(q8(" + a + ") == q8(" + b + ") ? 1.0 : 0.0)";
        return gt ? "vec3(greaterThan(floor(clamp(" + a + ",0.0,1.0)*255.0+0.5), floor(clamp(" + b + ",0.0,1.0)*255.0+0.5)))"
                  : "vec3(equal(floor(clamp(" + a + ",0.0,1.0)*255.0+0.5), floor(clamp(" + b + ",0.0,1.0)*255.0+0.5)))";
    }
    std::string ka, kb;
    if (op <= 9) {
        ka = "q8((" + a + ").r)";
        kb = "q8((" + b + ").r)";
    } else if (op <= 11) {
        ka = "(q8((" + a + ").g) * 256.0 + q8((" + a + ").r))";
        kb = "(q8((" + b + ").g) * 256.0 + q8((" + b + ").r))";
    } else {
        ka = "(q8((" + a + ").b) * 65536.0 + q8((" + a + ").g) * 256.0 + q8((" + a + ").r))";
        kb = "(q8((" + b + ").b) * 65536.0 + q8((" + b + ").g) * 256.0 + q8((" + b + ").r))";
    }
    return gt ? "vec3(" + ka + " > " + kb + " ? 1.0 : 0.0)" : "vec3(" + ka + " == " + kb + " ? 1.0 : 0.0)";
}

std::string build_fragment() {
    std::string s = kFragmentHeader;
    use_centroid(s, "in");
    for (int i = 0; i < g.numTevStages; ++i) {
        const TevStage& t = g.tev[i];
        bool hasTex = t.texMap != 0xFF && g.texMapValid[t.texMap & 7];
        int coord = t.texCoord < 8 ? t.texCoord : 0;
        s += "    // stage " + std::to_string(i) + "\n";
        if (hasTex) {
            std::string C = std::to_string(coord);
            std::string st = "vTex[" + C + "].xy";
            // Point sprites: with GXEnableTexOffsets(point) the coordinate runs from the vertex value at
            // the top-left corner to value + 1/N at the bottom-right (N from GXSetPointSize's GXTexOffset).
            static const int kTexOffsetDiv[8] = {0, 16, 8, 4, 2, 1, 1, 1};
            const int div = kTexOffsetDiv[g.pointTexOff & 7];
            if (g.drawingPoints && ((g.pointTexEnable >> coord) & 1) && div)
                st = "(" + st + " + gl_PointCoord * " + std::to_string(1.0 / div) + ")";
            s += "    tex = texture(uSampler[" + std::to_string(t.texMap & 7) + "], " + st + " / (vTex[" + C +
                 "].z == 0.0 ? 1.0 : vTex[" + C + "].z))" + swizzle(t.texSwap & 3) + ";\n";
        } else {
            s += "    tex = vec4(1.0);\n";
        }
        switch (t.channel) {
        case 0:
        case 2:
        case 4: s += "    ras = vClr0" + swizzle(t.rasSwap & 3) + ";\n"; break;
        case 1:
        case 3:
        case 5: s += "    ras = vClr1" + swizzle(t.rasSwap & 3) + ";\n"; break;
        default: s += "    ras = vec4(0.0);\n"; break;
        }
        s += "    konst = vec4(" + konst_color(t.kcsel) + ", " + konst_alpha(t.kasel) + ");\n";
        // color
        std::string ca = color_arg(t.ca), cb = color_arg(t.cb), cc = color_arg(t.cc), cd = color_arg(t.cd);
        std::string cres;
        if (t.cop <= 1) {
            std::string lerp = "mix(" + ca + ", " + cb + ", " + cc + ")";
            cres = "(" + cd + (t.cop == 1 ? " - " : " + ") + lerp + ")" + bias_str(t.cbias);
            cres = "(" + cres + ") * " + scale_str(t.cscale);
        } else {
            cres = cd + " + " + compare_code(ca, cb, t.cop, false) + " * " + cc;
        }
        std::string aa = alpha_arg(t.aa), ab = alpha_arg(t.ab), ac = alpha_arg(t.ac), ad = alpha_arg(t.ad);
        std::string ares;
        if (t.aop <= 1) {
            std::string lerp = "mix(" + aa + ", " + ab + ", " + ac + ")";
            ares = "(" + ad + (t.aop == 1 ? " - " : " + ") + lerp + ")" + bias_str(t.abias);
            ares = "(" + ares + ") * " + scale_str(t.ascale);
        } else {
            ares = ad + " + " + compare_code(aa, ab, t.aop, true) + " * " + ac;
        }
        s += "    { vec3 cr = tevClamp(" + cres + ", " + (t.cclamp ? "true" : "false") + ");\n";
        s += "      float ar = tevClamp(" + ares + ", " + (t.aclamp ? "true" : "false") + ");\n";
        s += "      " + std::string(reg_name(t.cout)) + ".rgb = cr;\n";
        s += "      " + std::string(reg_name(t.aout)) + ".a = ar; }\n";
    }
    // alpha test
    auto cmp = [](int c, const char* ref) -> std::string {
        std::string a = "q8(prev.a)";
        switch (c) {
        case GX_NEVER: return "false";
        case GX_LESS: return "(" + a + " < " + ref + ")";
        case GX_EQUAL: return "(" + a + " == " + ref + ")";
        case GX_LEQUAL: return "(" + a + " <= " + ref + ")";
        case GX_GREATER: return "(" + a + " > " + ref + ")";
        case GX_NEQUAL: return "(" + a + " != " + ref + ")";
        case GX_GEQUAL: return "(" + a + " >= " + ref + ")";
        default: return "true";
        }
    };
    if (!(g.alphaComp0 == GX_ALWAYS && g.alphaComp1 == GX_ALWAYS)) {
        std::string c0 = cmp(g.alphaComp0, "uAlphaRef.x");
        std::string c1 = cmp(g.alphaComp1, "uAlphaRef.y");
        std::string e;
        switch (g.alphaOp) {
        case 0: e = c0 + " && " + c1; break;
        case 1: e = c0 + " || " + c1; break;
        case 2: e = c0 + " != " + c1; break;
        default: e = c0 + " == " + c1; break;
        }
        s += "    if (!(" + e + ")) discard;\n";
    }
    if (g.fogType != 0) {
        int type = g.fogType & 7;
        // hardware fog from the screen depth (GXSetFog's A, B, C in uFog)
        if (g.fogType & 8)
            s += "    { float ze = uFog.x * gl_FragCoord.z - uFog.z;\n";
        else
            s += "    { float ze = uFog.x == 0.0 ? -uFog.z : uFog.x / (uFog.y - gl_FragCoord.z) - uFog.z;\n";
        s += "      float f = clamp(ze, 0.0, 1.0);\n";
        if (type == 4)
            s += "      f = 1.0 - exp2(-8.0 * f);\n";
        else if (type == 5)
            s += "      f = 1.0 - exp2(-8.0 * f * f);\n";
        else if (type == 6)
            s += "      f = exp2(-8.0 * (1.0 - f));\n";
        else if (type == 7)
            s += "      f = exp2(-8.0 * (1.0 - f) * (1.0 - f));\n";
        s += "      prev.rgb = mix(prev.rgb, uFogColor.rgb, f); }\n";
    }
    s += "    fragColor = prev;\n}\n";
    return s;
}

GLuint compile(GLenum type, const std::string& src) {
    GLuint sh = gl.CreateShader(type);
    const char* p = src.c_str();
    gl.ShaderSource(sh, 1, &p, nullptr);
    gl.CompileShader(sh);
    GLint ok = 0;
    gl.GetShaderiv(sh, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char buf[4096];
        gl.GetShaderInfoLog(sh, sizeof(buf), nullptr, buf);
        log_error("GX shader compile failed: %s\n%s", buf, src.c_str());
    }
    return sh;
}

GLuint link_program(const std::string& vs, const std::string& fs) {
    GLuint v = compile(GL_VERTEX_SHADER, vs);
    GLuint f = compile(GL_FRAGMENT_SHADER, fs);
    const GLuint program = gl.CreateProgram();
    gl.AttachShader(program, v);
    gl.AttachShader(program, f);
    gl.BindFragDataLocation(program, 0, "fragColor");
    shadercache::linking(program);
    gl.LinkProgram(program);
    GLint ok = 0;
    gl.GetProgramiv(program, GL_LINK_STATUS, &ok);
    if (!ok) {
        char buf[4096];
        gl.GetProgramInfoLog(program, sizeof(buf), nullptr, buf);
        log_error("GX program link failed: %s", buf);
    } else {
        shadercache::built(program, vs, fs);
    }
    gl.DeleteShader(v);
    gl.DeleteShader(f);
    return program;
}

ShaderProgram build_program() {
    ShaderProgram p;
    const std::string vs = build_vertex();
    const std::string fs = build_fragment();
    // (compiled in an earlier run: from shader_cache.bin)
    p.program = shadercache::load(vs, fs);
    if (!p.program) p.program = link_program(vs, fs);
    auto loc = [&](const char* n) { return gl.GetUniformLocation(p.program, n); };
    p.uPosMtx = loc("uPosMtx");
    p.uNrmMtx = loc("uNrmMtx");
    p.uTexMtx = loc("uTexMtx");
    p.uProj = loc("uProj");
    p.uTevColor = loc("uTevColor");
    p.uKColor = loc("uKColor");
    p.uAmb = loc("uAmb");
    p.uMat = loc("uMat");
    p.uLightPos = loc("uLightPos");
    p.uLightDir = loc("uLightDir");
    p.uLightColor = loc("uLightColor");
    p.uLightCos = loc("uLightCos");
    p.uLightDist = loc("uLightDist");
    p.uAlphaRef = loc("uAlphaRef");
    p.uFog = loc("uFog");
    p.uFogColor = loc("uFogColor");
    p.uGuard = loc("uGuard");
    p.uVertBlend = loc("uVertBlend");
    for (int i = 0; i < 8; ++i) {
        char name[32];
        std::snprintf(name, sizeof(name), "uSampler[%d]", i);
        p.uSampler[i] = loc(name);
    }
    gl.UseProgram(p.program);
    for (int i = 0; i < 8; ++i)
        if (p.uSampler[i] >= 0) gl.Uniform1i(p.uSampler[i], i);
    return p;
}

}  // namespace

namespace gxi {
const ShaderProgram& shader_for_state() {
    std::string key = make_key();
    auto it = g_programs.find(key);
    if (it != g_programs.end()) return it->second;
    perf::Scope zone(perf::kShaderBuild);
    perf::count(perf::kShaderBuilds);
    auto [pos, inserted] = g_programs.emplace(std::move(key), build_program());
    return pos->second;
}
}  // namespace gxi
