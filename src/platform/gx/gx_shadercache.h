// The GX programs as the graphics driver compiled them, kept in shader_cache.bin beside the executable
// (shader_cache, on by default in played games). Compiling and linking a program takes the driver about
// 10 ms; from the file it is well below one. Most drivers keep such a cache of their own, which is empty
// after a driver update, may be switched off or be given to other games' programs.
//
// The file belongs to one driver (the hash of its vendor, renderer and version strings) and names each
// program by the hash of its shader sources; every program carries a checksum. Whatever does not fit
// is ignored, and a program the driver refuses is compiled again. It also keeps the shader set-ups that
// were drawn with and are not in the port's own list (gx_shader_states.inc), as rows of text: these stay
// with another driver too, so their programs are ready the next time as well (gx_shaderwarm.h).
//
// Every function can be called on both threads that build programs (the main thread and the warm-up's),
// each with its own OpenGL context.
#pragma once

#include "common/types.h"
#include "platform/gl.h"

#include <string>
#include <vector>

namespace shadercache {

// The linked program of these sources (their hash) from the file (0: none, or the driver refused it).
GLuint load(u64 source);
// Before a program is linked: the driver is asked to keep it readable.
void linking(GLuint program);
// It was compiled and linked from these sources: kept with the next save().
void built(GLuint program, u64 source);
// A set-up (config_text) that is not in the port's own list was drawn with: kept with the next save().
void learn(const std::string& row);
// The set-ups the file holds.
std::vector<std::string> learned();
// Something new waits for save().
bool unsaved();
// Reads the new programs from the driver and writes the file, also when the last save could not write it.
void save();

}  // namespace shadercache
