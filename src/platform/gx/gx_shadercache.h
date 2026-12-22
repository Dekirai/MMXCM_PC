// The GX programs as the graphics driver compiled them, kept in shader_cache.bin beside the executable
// (shader_cache, on by default in played games). Compiling and linking a program takes the driver about
// 10 ms, and a new place needs several at its first frame; from the file it is well below one. Most
// drivers keep such a cache of their own, which is empty after a driver update, may be switched off or
// be given to other games' programs.
//
// The file belongs to one driver (the hash of its vendor, renderer and version strings) and names each
// program by the hash of its shader sources; every program carries a checksum. Whatever does not fit
// is ignored, and a program the driver refuses is compiled again. New programs are written at exit.
#pragma once

#include "platform/gl.h"

#include <string>

namespace shadercache {

// The linked program of these sources from the file (0: none, or the driver refused it).
GLuint load(const std::string& vertex, const std::string& fragment);
// Before a program is linked: the driver is asked to keep it readable.
void linking(GLuint program);
// It was compiled and linked from these sources: kept for the next start.
void built(GLuint program, const std::string& vertex, const std::string& fragment);

}  // namespace shadercache
