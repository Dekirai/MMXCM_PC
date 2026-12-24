// The generated GX programs: the part of the GX state their GLSL is made from, and the programs
// (gx_shader.cpp). Private to the GX implementation; everything but shader_for_state() can be called
// on a thread with an OpenGL context of its own (gx_shaderwarm.cpp).
#pragma once

#include "platform/gx/gx_internal.h"

#include <string>

namespace gxi {

// What a program's sources depend on, with everything that does not reach them at its default: equal
// set-ups that differ only in unused values have the same sources.
struct ShaderConfig {
    u8 numChans = 0;
    ChanCtrl chans[4];  // COLOR0, COLOR1, ALPHA0, ALPHA1
    u8 numTexGens = 0;
    TexGen texGens[kMaxTexGens];
    u8 numTevStages = 0;
    TevStage tev[kMaxTevStages];  // (texMap 0xFF: no texture)
    u8 swapTable[4][4] = {{0, 1, 2, 3}, {0, 1, 2, 3}, {0, 1, 2, 3}, {0, 1, 2, 3}};
    u8 alphaComp0 = GX_ALWAYS, alphaOp = 0, alphaComp1 = GX_ALWAYS;
    u8 fogType = 0;
    u8 pointTexEnable = 0, pointTexOff = 0;  // (0 unless points are drawn)
    // the variants made by the port's settings, not part of the game's set-up (config_text)
    bool centroid = false;     // MSAA (use_centroid)
    bool vertexBlend = false;  // frame interpolation: positions blended from two frames
};
// The configuration of the current GX state.
ShaderConfig current_config();
// A configuration without its variants as a row of hexadecimal digits, and back (false: not one).
std::string config_text(const ShaderConfig& c);
bool config_from_text(const std::string& text, ShaderConfig& c);

struct ShaderSources {
    std::string vertex, fragment;
};
ShaderSources shader_sources(const ShaderConfig& c);
u64 source_hash(const ShaderSources& s);  // names the program (shader_cache.bin)

// Makes the program in the current context: from shader_cache.bin (fromFile) or compiled and linked, with
// its uniforms looked up and its samplers set (it is bound then). Program 0: failed, logged.
ShaderProgram make_program(const ShaderSources& s, u64 source, bool* fromFile = nullptr);
// The program of a screen pass (copies, the window's picture): made ahead by the warm-up or now.
GLuint helper_program(const ShaderSources& s);
// gx_render.cpp: the sources of the screen passes that a session needs sooner or later (msaa: with
// multisample anti-aliasing).
std::vector<ShaderSources> helper_sources(bool msaa);

}  // namespace gxi
