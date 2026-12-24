// The GX programs compiled ahead of time (gx_shaderwarm.h).
#include "platform/gx/gx_shaderwarm.h"

#include "common/log.h"
#include "platform/gx/gx_present.h"
#include "platform/gx/gx_shadercache.h"
#include "platform/host.h"

#include <SDL3/SDL.h>
#include <windows.h>

#include <algorithm>
#include <chrono>
#include <condition_variable>
#include <deque>
#include <mutex>
#include <system_error>
#include <thread>
#include <unordered_map>
#include <unordered_set>

using namespace gxi;

namespace {

const char* const kStates[] = {
#include "platform/gx/gx_shader_states.inc"
};

// What the settings make of a set-up: other sources, so another program.
struct Variants {
    bool on = false, centroid = false, vertexBlend = false;
    bool operator==(const Variants&) const = default;
};
struct Job {
    u64 source = 0;
    ShaderSources sources;
};
struct Warmup {
    std::mutex mutex;
    std::condition_variable work, done;
    std::thread thread;
    SDL_Window* window = nullptr;  // (never shown: the thread's context needs a window of its own)
    SDL_GLContext context = nullptr;
    bool stop = false;
    bool changed = false;  // `wanted` is new
    Variants wanted;
    std::deque<Job> jobs;
    u64 current = 0;                                // being made (0: none)
    std::unordered_map<u64, ShaderProgram> ready;   // made, not taken yet
    std::unordered_set<u64> known;                  // every program made, here or on the main thread
    std::unordered_set<u64> wantedSources;          // the programs for the settings as they are
};
Warmup* g_warm = nullptr;
bool g_failed = false;
constexpr auto kSaveAfter = std::chrono::seconds(10);  // new programs wait this long for others before they are saved

// The thread's list for the wanted settings, the most common set-ups first.
std::vector<Job> make_jobs(const Variants& v) {
    std::vector<Job> jobs;
    std::unordered_set<u64> seen;
    const auto add = [&](ShaderSources s) {
        const u64 source = source_hash(s);
        if (seen.insert(source).second) jobs.push_back({source, std::move(s)});
    };
    if (!v.on) return jobs;
    for (ShaderSources& s : helper_sources(v.centroid)) add(std::move(s));
    std::vector<std::string> rows(std::begin(kStates), std::end(kStates));
    for (std::string& row : shadercache::learned()) rows.push_back(std::move(row));
    for (const std::string& row : rows) {
        ShaderConfig c;
        if (!config_from_text(row, c)) {
            log_warn("shader warm-up: a set-up cannot be read: %s", row.c_str());
            continue;
        }
        c.centroid = v.centroid;
        add(shader_sources(c));
        if (!v.vertexBlend) continue;
        c.vertexBlend = true;
        add(shader_sources(c));
    }
    return jobs;
}

void run(Warmup& w) {
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL);
    if (!SDL_GL_MakeCurrent(w.window, w.context)) {
        log_warn("shader warm-up: no OpenGL context for its thread (%s): shaders are compiled when they are needed",
                 SDL_GetError());
        return;
    }
    const auto ms_since = [](u64 start) {
        return static_cast<double>(SDL_GetPerformanceCounter() - start) * 1000.0 /
               static_cast<double>(SDL_GetPerformanceFrequency());
    };
    u64 start = 0;
    int made = 0;
    std::unique_lock<std::mutex> lock(w.mutex);
    for (;;) {
        const auto something = [&] { return w.stop || w.changed || !w.jobs.empty(); };
        if (!something()) {
            if (shadercache::unsaved()) {
                // (what the main thread made, or the last batch: a moment later, as more may follow)
                if (!w.work.wait_for(lock, kSaveAfter, something)) {
                    lock.unlock();
                    shadercache::save();
                    lock.lock();
                }
            } else {
                w.work.wait(lock);
            }
            continue;
        }
        if (w.stop) break;
        if (w.changed) {
            w.changed = false;
            const Variants v = w.wanted;
            lock.unlock();
            std::vector<Job> jobs = make_jobs(v);
            lock.lock();
            if (w.changed) continue;
            w.wantedSources.clear();
            w.jobs.clear();
            for (Job& j : jobs) {
                w.wantedSources.insert(j.source);
                if (!w.known.count(j.source)) w.jobs.push_back(std::move(j));
            }
            start = SDL_GetPerformanceCounter();
            made = 0;
            continue;
        }
        const Job job = std::move(w.jobs.front());
        w.jobs.pop_front();
        w.current = job.source;
        lock.unlock();
        // (--test-shader-fail compile: none can be made here)
        const ShaderProgram p =
            host_config().testShaderFail == "compile" ? ShaderProgram{} : make_program(job.sources, job.source);
        glFinish();  // (complete before the main thread's context uses it)
        lock.lock();
        w.current = 0;
        if (p.program) {  // (else the main thread tries it itself when it is needed)
            w.known.insert(job.source);
            w.ready.emplace(job.source, p);
            ++made;
        }
        w.done.notify_all();
        if (w.jobs.empty()) {
            log_info("shader warm-up: %d programs in %.0f ms", made, ms_since(start));
            lock.unlock();
            shadercache::save();
            lock.lock();
        }
    }
    lock.unlock();
    glFinish();
    SDL_GL_MakeCurrent(nullptr, nullptr);
}

// The thread and its context (once; on the main thread, whose context it shares).
bool start() {
    if (g_warm || g_failed) return g_warm != nullptr;
    g_failed = true;
    SDL_Window* const window = SDL_GL_GetCurrentWindow();
    const SDL_GLContext context = SDL_GL_GetCurrentContext();
    if (!window || !context) return false;
    Warmup* w = new Warmup;  // (never freed: an exit without gx_finish_shaders must not end in std::terminate)
    SDL_GL_SetAttribute(SDL_GL_SHARE_WITH_CURRENT_CONTEXT, 1);
    int major = 0;
    SDL_GL_GetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, &major);
    // (--test-shader-fail context: a version no driver has)
    if (host_config().testShaderFail == "context") SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 9);
    w->window = SDL_CreateWindow("MMXCM_PC", 16, 16, SDL_WINDOW_OPENGL | SDL_WINDOW_HIDDEN | SDL_WINDOW_UTILITY);
    if (w->window) w->context = SDL_GL_CreateContext(w->window);
    std::string error = w->context ? "" : SDL_GetError();
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, major);
    SDL_GL_SetAttribute(SDL_GL_SHARE_WITH_CURRENT_CONTEXT, 0);
    // The game's context again. Unbound first: a context that could not be made leaves none current while
    // SDL still believes in the game's, and it does nothing when that one is asked for.
    SDL_GL_MakeCurrent(nullptr, nullptr);
    if (!SDL_GL_MakeCurrent(window, context))
        log_error("shader warm-up: the game's OpenGL context cannot be used any more (%s)", SDL_GetError());
    if (w->context) {
        try {
            w->thread = std::thread(run, std::ref(*w));
            g_warm = w;
            g_failed = false;
            return true;
        } catch (const std::system_error& e) {
            error = e.what();
        }
    }
    log_warn("shader warm-up: cannot start (%s): shaders are compiled when they are needed", error.c_str());
    if (w->context) SDL_GL_DestroyContext(w->context);
    if (w->window) SDL_DestroyWindow(w->window);
    delete w;
    return false;
}

}  // namespace

namespace shaderwarm {

bool take(u64 source, ShaderProgram& program) {
    if (!g_warm) return false;
    Warmup& w = *g_warm;
    std::unique_lock<std::mutex> lock(w.mutex);
    if (w.current == source) {
        // (at the game's own priority while the game waits for it)
        SetThreadPriority(w.thread.native_handle(), THREAD_PRIORITY_NORMAL);
        w.done.wait(lock, [&] { return w.current != source; });
        SetThreadPriority(w.thread.native_handle(), THREAD_PRIORITY_BELOW_NORMAL);
    }
    const auto it = w.ready.find(source);
    if (it != w.ready.end()) {
        program = it->second;
        w.ready.erase(it);
        return true;
    }
    w.known.insert(source);
    std::erase_if(w.jobs, [&](const Job& j) { return j.source == source; });
    return false;
}

void made_here(const ShaderConfig* config) {
    if (config) {
        const std::string row = config_text(*config);
        if (std::none_of(std::begin(kStates), std::end(kStates), [&](const char* known) { return row == known; }))
            shadercache::learn(row);
    }
    if (!g_warm) return;
    { std::lock_guard<std::mutex> lock(g_warm->mutex); }  // (the thread is not just about to sleep)
    g_warm->work.notify_one();                            // (it saves the program)
}

}  // namespace shaderwarm

void gx_warm_shaders(bool on, bool interpolation) {
    const Variants v{on, on && efb_samples() > 1, on && interpolation};
    static Variants last;
    if (v == last) return;
    last = v;
    if (!start()) return;
    {
        std::lock_guard<std::mutex> lock(g_warm->mutex);
        g_warm->wanted = v;
        g_warm->changed = true;
    }
    g_warm->work.notify_one();
}

GxShaderStatus gx_shader_status() {
    GxShaderStatus s;
    if (!g_warm) return s;
    std::lock_guard<std::mutex> lock(g_warm->mutex);
    s.total = static_cast<int>(g_warm->wantedSources.size());
    for (const u64 source : g_warm->wantedSources) s.ready += g_warm->known.count(source) != 0;
    return s;
}

void gx_finish_shaders() {
    if (g_warm) {
        {
            std::lock_guard<std::mutex> lock(g_warm->mutex);
            g_warm->stop = true;
        }
        g_warm->work.notify_one();
        if (g_warm->thread.joinable()) g_warm->thread.join();
    }
    shadercache::save();
    if (g_warm) {
        SDL_GL_DestroyContext(g_warm->context);
        SDL_DestroyWindow(g_warm->window);
        g_warm = nullptr;
    }
}
