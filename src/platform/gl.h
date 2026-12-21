// Minimal OpenGL 3.3 core function loader (through SDL).
#pragma once

#include <SDL3/SDL_opengl.h>
#include <SDL3/SDL_opengl_glext.h>

#define MMX_GL_FUNCS(X)                                                                        \
    X(PFNGLGENBUFFERSPROC, GenBuffers)                                                         \
    X(PFNGLBINDBUFFERPROC, BindBuffer)                                                         \
    X(PFNGLBUFFERDATAPROC, BufferData)                                                         \
    X(PFNGLBUFFERSUBDATAPROC, BufferSubData)                                                   \
    X(PFNGLDELETEBUFFERSPROC, DeleteBuffers)                                                   \
    X(PFNGLGENVERTEXARRAYSPROC, GenVertexArrays)                                               \
    X(PFNGLBINDVERTEXARRAYPROC, BindVertexArray)                                               \
    X(PFNGLDELETEVERTEXARRAYSPROC, DeleteVertexArrays)                                         \
    X(PFNGLVERTEXATTRIBPOINTERPROC, VertexAttribPointer)                                       \
    X(PFNGLENABLEVERTEXATTRIBARRAYPROC, EnableVertexAttribArray)                               \
    X(PFNGLDISABLEVERTEXATTRIBARRAYPROC, DisableVertexAttribArray)                             \
    X(PFNGLCREATESHADERPROC, CreateShader)                                                     \
    X(PFNGLSHADERSOURCEPROC, ShaderSource)                                                     \
    X(PFNGLCOMPILESHADERPROC, CompileShader)                                                   \
    X(PFNGLGETSHADERIVPROC, GetShaderiv)                                                       \
    X(PFNGLGETSHADERINFOLOGPROC, GetShaderInfoLog)                                             \
    X(PFNGLDELETESHADERPROC, DeleteShader)                                                     \
    X(PFNGLCREATEPROGRAMPROC, CreateProgram)                                                   \
    X(PFNGLATTACHSHADERPROC, AttachShader)                                                     \
    X(PFNGLBINDATTRIBLOCATIONPROC, BindAttribLocation)                                         \
    X(PFNGLBINDFRAGDATALOCATIONPROC, BindFragDataLocation)                                     \
    X(PFNGLLINKPROGRAMPROC, LinkProgram)                                                       \
    X(PFNGLDELETEPROGRAMPROC, DeleteProgram)                                                   \
    X(PFNGLGETPROGRAMIVPROC, GetProgramiv)                                                     \
    X(PFNGLGETPROGRAMINFOLOGPROC, GetProgramInfoLog)                                           \
    X(PFNGLUSEPROGRAMPROC, UseProgram)                                                         \
    X(PFNGLGETUNIFORMLOCATIONPROC, GetUniformLocation)                                         \
    X(PFNGLGETUNIFORMBLOCKINDEXPROC, GetUniformBlockIndex)                                     \
    X(PFNGLUNIFORMBLOCKBINDINGPROC, UniformBlockBinding)                                       \
    X(PFNGLBINDBUFFERBASEPROC, BindBufferBase)                                                 \
    X(PFNGLUNIFORM1IPROC, Uniform1i)                                                           \
    X(PFNGLUNIFORM1FPROC, Uniform1f)                                                           \
    X(PFNGLUNIFORM4FPROC, Uniform4f)                                                           \
    X(PFNGLUNIFORM4FVPROC, Uniform4fv)                                                         \
    X(PFNGLUNIFORMMATRIX4FVPROC, UniformMatrix4fv)                                             \
    X(PFNGLACTIVETEXTUREPROC, ActiveTexture)                                                   \
    X(PFNGLBLENDFUNCSEPARATEPROC, BlendFuncSeparate)                                           \
    X(PFNGLBLENDEQUATIONSEPARATEPROC, BlendEquationSeparate)                                   \
    X(PFNGLGENFRAMEBUFFERSPROC, GenFramebuffers)                                               \
    X(PFNGLBINDFRAMEBUFFERPROC, BindFramebuffer)                                               \
    X(PFNGLFRAMEBUFFERTEXTURE2DPROC, FramebufferTexture2D)                                     \
    X(PFNGLGENRENDERBUFFERSPROC, GenRenderbuffers)                                             \
    X(PFNGLBINDRENDERBUFFERPROC, BindRenderbuffer)                                             \
    X(PFNGLRENDERBUFFERSTORAGEPROC, RenderbufferStorage)                                       \
    X(PFNGLRENDERBUFFERSTORAGEMULTISAMPLEPROC, RenderbufferStorageMultisample)                 \
    X(PFNGLFRAMEBUFFERRENDERBUFFERPROC, FramebufferRenderbuffer)                               \
    X(PFNGLCHECKFRAMEBUFFERSTATUSPROC, CheckFramebufferStatus)                                 \
    X(PFNGLBLITFRAMEBUFFERPROC, BlitFramebuffer)                                               \
    X(PFNGLDELETEFRAMEBUFFERSPROC, DeleteFramebuffers)                                         \
    X(PFNGLDELETERENDERBUFFERSPROC, DeleteRenderbuffers)                                       \
    X(PFNGLGENERATEMIPMAPPROC, GenerateMipmap)                                                 \
    X(PFNGLTEXIMAGE2DMULTISAMPLEPROC, TexImage2DMultisample)

// Functions used when the driver has them (nullptr otherwise): persistent mapped vertex buffers
// (OpenGL 4.4 / ARB_buffer_storage, with the fences of OpenGL 3.2), linked programs as binaries
// (OpenGL 4.1 / ARB_get_program_binary).
#define MMX_GL_OPTIONAL_FUNCS(X)                                                               \
    X(PFNGLBUFFERSTORAGEPROC, BufferStorage)                                                   \
    X(PFNGLMAPBUFFERRANGEPROC, MapBufferRange)                                                 \
    X(PFNGLFENCESYNCPROC, FenceSync)                                                           \
    X(PFNGLCLIENTWAITSYNCPROC, ClientWaitSync)                                                 \
    X(PFNGLDELETESYNCPROC, DeleteSync)                                                         \
    X(PFNGLGETPROGRAMBINARYPROC, GetProgramBinary)                                             \
    X(PFNGLPROGRAMBINARYPROC, ProgramBinary)                                                   \
    X(PFNGLPROGRAMPARAMETERIPROC, ProgramParameteri)

struct GlFuncs {
#define MMX_GL_DECLARE(type, name) type name = nullptr;
    MMX_GL_FUNCS(MMX_GL_DECLARE)
    MMX_GL_OPTIONAL_FUNCS(MMX_GL_DECLARE)
#undef MMX_GL_DECLARE
};

extern GlFuncs gl;

// Loads all functions; returns false if one is missing.
bool gl_load();
