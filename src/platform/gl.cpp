#include "platform/gl.h"

#include "common/log.h"

#include <SDL3/SDL_video.h>

GlFuncs gl;

bool gl_load() {
    bool ok = true;
#define MMX_GL_LOAD(type, name)                                                         \
    gl.name = reinterpret_cast<type>(SDL_GL_GetProcAddress("gl" #name));                \
    if (!gl.name) {                                                                     \
        log_error("missing OpenGL function gl" #name);                                  \
        ok = false;                                                                     \
    }
    MMX_GL_FUNCS(MMX_GL_LOAD)
#undef MMX_GL_LOAD
#define MMX_GL_LOAD_OPTIONAL(type, name) gl.name = reinterpret_cast<type>(SDL_GL_GetProcAddress("gl" #name));
    MMX_GL_OPTIONAL_FUNCS(MMX_GL_LOAD_OPTIONAL)
#undef MMX_GL_LOAD_OPTIONAL
    return ok;
}
