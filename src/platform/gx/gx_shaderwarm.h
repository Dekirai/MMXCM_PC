// The GX programs are compiled ahead of time (shader_warmup, on by default in played games): from the
// start on, a thread with an OpenGL context of its own, sharing the game's, goes through the shader
// set-ups the game is known to draw with (gx_shader_states.inc, made by scripts/shader_states.py from
// recorded runs, and those this player's own sessions met: gx_shadercache.h) and loads each program from
// shader_cache.bin or compiles it, for the settings as they are (MSAA, frame interpolation). It also
// writes shader_cache.bin, right after that and later whenever something new came up. A program that is
// needed before its turn, or that the thread cannot make, is made on the main thread, as without the
// warm-up; so are all when the driver refuses the second context.
#pragma once

#include "platform/gx/gx_shader.h"

namespace shaderwarm {

// Main thread: the program of these sources (their hash) if the thread has made it or is making it now
// (then it is waited for). False: the caller makes it (the thread leaves it out).
bool take(u64 source, gxi::ShaderProgram& program);
// Main thread: a program was made there; its set-up (nullptr: one of the port's own programs) is
// remembered for the next start if it is not known yet.
void made_here(const gxi::ShaderConfig* config);

}  // namespace shaderwarm
