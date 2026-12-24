// Profiling test switches (--perf-log FILE, --perf-sample FILE): the time of each game frame split
// into its phases and the GX backend's parts, with counters, as CSV (one row per game frame), and a
// sampling profile of the main thread (functions by exclusive and inclusive samples, per phase).
// Off by default: nothing is measured, written or changed (each hook is one test of g_on), but for
// the rare, long zones of kept(): host.cpp names them when a battle falls short of battle_speed.
#pragma once

#include "common/types.h"

#include <intrin.h>

namespace perf {

// Phases of the main thread; together they cover the whole time between two game frames.
enum Phase {
    kLogic,     // the game's task loop (from host_frame's return to disp_section)
    kDraw,      // disp_section and exec_cmd: the draw commands and the GX backend
    kCopyDisp,  // vsync up to VIWaitForRetrace: the display copy
    kTimers,    // VIWaitForRetrace: alarms, sound frames, the drive until host_frame
    kHost,      // host_frame: presenting the game's frame, events, menus
    kPicture,   // frame interpolation: in-between pictures (replay, present, swap)
    kWait,      // frame pacing: sleeping until the next frame is due
    kPhaseCount
};

// Timed parts (inclusive: kRender contains the zones after it up to kDrawCall). Each is counted
// separately for the game's frame and for in-between pictures (phase kPicture).
enum Zone {
    kRender,        // render_draw as a whole
    kInterpRecord,  // frame interpolation: recording the draw (interp_draw)
    kPlace,         // native widescreen placement (place_draw)
    kShader,        // the shader program of the GX state (key, lookup, building)
    kShaderBuild,   // building (compiling, linking) a new program
    kUniforms,      // glUseProgram and the uniform uploads
    kTextures,      // binding the TEV stages' textures (texture_get)
    kTexHash,       // the once-a-frame check of a texture's data
    kTexUpload,     // decoding and uploading a texture
    kPixel,         // viewport, scissor, depth, blend, cull state (apply_pixel_state)
    kUpload,        // the vertices into a GL buffer and the vertex layout
    kDrawCall,      // glDrawArrays
    kEfbCopy,       // GXCopyTex (the copy and its clear)
    kPeekZ,         // GXPeekZ (the depth readback waits for the GPU)
    kDisplayCopy,   // GXCopyDisp (the display copy, its clear, the end of the frame's record)
    kInterpEnd,     // frame interpolation: the end of a frame's record (EFB snapshot, matching handed over)
    kMatchWait,     // frame interpolation: waiting for the matching on its thread (match_join)
    kReplay,        // gx_interp_render (an in-between picture's draws)
    kPresent,       // gx_present: the display copy into the window
    kOverlay,       // the overlay (Dear ImGui), the GBA corner
    kSwap,          // SDL_GL_SwapWindow
    kZoneCount
};

enum Counter {
    kDraws,          // render_draw calls
    kVertices,       // GL vertices drawn
    kProgramBinds,   // glUseProgram calls that changed the program
    kShaderBuilds,   // programs built
    kUniformCalls,   // glUniform* calls
    kTexBinds,       // textures bound for draws
    kTexHashes,      // texture data checks
    kTexHashKiB,     // KiB read by those checks
    kTexUploads,     // textures decoded and uploaded
    kEfbCopies,      // GXCopyTex calls
    kPeeks,          // GXPeekZ calls
    kPictures,       // pictures presented
    kTexStreamKiB,   // KiB of texture pack images uploaded in the background (gx_texstream.cpp)
    kCounterCount
};

extern bool g_on;
extern int g_ctx;  // 0: the game's frame, 1: an in-between picture
extern u64 g_zone[2][kZoneCount];
extern u32 g_count[2][kCounterCount];

inline u64 ticks() { return __rdtsc(); }

// Always counted: the time (ticks) and the number of shader programs and textures built.
constexpr bool kept(Zone z) { return z == kShaderBuild || z == kTexUpload; }
extern u64 g_keptTicks[kZoneCount];
extern u32 g_keptCount[kZoneCount];

// Times its scope into a zone (nothing when off, but for the kept ones).
struct Scope {
    Zone zone;
    u32 built = 1;  // what the kept ones count
    u64 start;
    explicit Scope(Zone z) : zone(z), start(g_on || kept(z) ? ticks() : 0) {}
    ~Scope() {
        if (!g_on && !kept(zone)) return;
        const u64 t = ticks() - start;
        if (g_on) g_zone[g_ctx][zone] += t;
        if (kept(zone)) {
            g_keptTicks[zone] += t;
            g_keptCount[zone] += built;
        }
    }
    Scope(const Scope&) = delete;
    Scope& operator=(const Scope&) = delete;
};

inline void count(Counter c, u32 n = 1) {
    if (g_on) g_count[g_ctx][c] += n;
}

// Switches the main thread's phase; returns the one before (nothing happens when off).
Phase phase(Phase p);
// host_frame hands the game its next frame: the row of the frame that ends here is complete.
void frame_end(u32 frame);
// --perf-log / --perf-sample (empty: off); from..to: the game frames measured (0: all).
void init(const char* logPath, const char* samplePath, u32 from, u32 to);
// Writes the files (shutdown).
void finish();
bool active();

}  // namespace perf
