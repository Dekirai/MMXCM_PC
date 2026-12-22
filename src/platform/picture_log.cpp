// picture_log.h: the pictures and game frames of a run as CSV.
#include "platform/picture_log.h"

#include "common/log.h"
#include "platform/audio.h"

#include <SDL3/SDL_timer.h>

#include <cstdio>
#include <vector>

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <intrin.h>

namespace picture_log {
namespace {
struct FrameRow : Frame {
    u64 cycles = 0;  // the thread's CPU time so far (time stamp counter)
    audio::Stats sound;
};
std::string g_path;
std::vector<Picture> g_pictures;
std::vector<FrameRow> g_frames;
u64 g_firstTick = 0, g_firstCycle = 0;
}  // namespace

void open(const std::string& path) {
    g_path = path;
    g_pictures.reserve(1 << 16);
    g_frames.reserve(1 << 14);
    g_firstTick = SDL_GetPerformanceCounter();
    g_firstCycle = __rdtsc();
}

bool active() { return !g_path.empty(); }

void add(const Picture& p) {
    if (g_path.empty()) return;
    g_pictures.push_back(p);
}

void add(const Frame& f) {
    if (g_path.empty()) return;
    FrameRow row;
    static_cast<Frame&>(row) = f;
    ULONG64 cycles = 0;
    QueryThreadCycleTime(GetCurrentThread(), &cycles);
    row.cycles = cycles;
    if (audio::active()) row.sound = audio::stats();
    g_frames.push_back(row);
}

void write() {
    if (g_path.empty()) return;
    const double msPerTick = 1000.0 / static_cast<double>(SDL_GetPerformanceFrequency());
    const double ms = static_cast<double>(SDL_GetPerformanceCounter() - g_firstTick) * msPerTick;
    const double msPerCycle = ms / static_cast<double>(__rdtsc() - g_firstCycle);
    std::FILE* pictures = std::fopen(g_path.c_str(), "w");
    std::FILE* frames = std::fopen((g_path + ".frames.csv").c_str(), "w");
    if (pictures && frames) {
        std::fprintf(pictures, "time_ms,frame,alpha,blended,shows_ms,swap_ms,shown_ms,input_ms\n");
        for (const Picture& p : g_pictures)
            std::fprintf(pictures, "%.3f,%u,%.3f,%d,%.3f,%.3f,%.3f,%.3f\n", p.back * msPerTick, p.frame, p.alpha, p.blended ? 1 : 0,
                         p.shows * msPerTick, p.swap * msPerTick, p.shown * msPerTick, p.input * msPerTick);
        std::fprintf(frames, "frame,due_ms,letgo_ms,done_ms,input_ms,cpu_ms,mixed,gaps,dropped,waiting,speed\n");
        for (const FrameRow& f : g_frames)
            std::fprintf(frames, "%u,%.3f,%.3f,%.3f,%.3f,%.3f,%llu,%llu,%llu,%.0f,%.3f\n", f.frame, f.due * msPerTick,
                         f.letGo * msPerTick, f.done * msPerTick, f.input * msPerTick, f.cycles * msPerCycle, f.sound.mixed,
                         f.sound.gaps, f.sound.dropped, f.sound.waiting, f.sound.speed);
    } else {
        log_warn("--interp-log: cannot write %s", g_path.c_str());
    }
    if (pictures) std::fclose(pictures);
    if (frames) std::fclose(frames);
    g_path.clear();
}

}  // namespace picture_log
