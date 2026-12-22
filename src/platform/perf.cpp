// Profiling test switches (perf.h): per-frame phase and zone timings as CSV, and a sampling profile of
// the main thread resolved with the executable's PDB (DbgHelp).
#include "platform/perf.h"

#include "common/log.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <dbghelp.h>
#include <mmsystem.h>

#include <SDL3/SDL_opengl.h>

#include <algorithm>
#include <atomic>
#include <cstdio>
#include <cstring>
#include <map>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#pragma comment(lib, "dbghelp.lib")
#pragma comment(lib, "winmm.lib")

namespace perf {

bool g_on = false;
int g_ctx = 0;
u64 g_zone[2][kZoneCount] = {};
u32 g_count[2][kCounterCount] = {};
u64 g_keptTicks[kZoneCount] = {};
u32 g_keptCount[kZoneCount] = {};

namespace {

const char* const kPhaseNames[kPhaseCount] = {"logic", "draw", "copydisp", "timers", "host", "picture", "wait"};
const char* const kZoneNames[kZoneCount] = {"render",  "interp_record", "place",      "shader",       "shader_build",
                                            "uniforms", "textures",      "tex_hash",   "tex_upload",   "pixel",
                                            "upload",  "drawcall",      "efb_copy",   "peekz",        "display_copy",
                                            "interp_end", "match_wait", "replay",     "present",    "overlay",
                                            "swap"};
const char* const kCounterNames[kCounterCount] = {"draws",     "vertices",   "program_binds", "shader_builds",
                                                  "uniform_calls", "tex_binds", "tex_hashes",  "tex_hash_kib",
                                                  "tex_uploads", "efb_copies", "peeks",       "pictures",
                                                  "tex_stream_kib"};

bool g_logging = false;   // --perf-log
bool g_sampling = false;  // --perf-sample
std::string g_logPath, g_samplePath;
u32 g_from = 0, g_to = 0xFFFFFFFFu;

Phase g_phase = kLogic;
u64 g_phaseStart = 0;
u64 g_phaseTicks[kPhaseCount] = {};
u64 g_rowStart = 0;

struct Row {
    u32 frame;
    u64 wall;
    u64 phase[kPhaseCount];
    u64 zone[2][kZoneCount];
    u32 count[2][kCounterCount];
};
std::vector<Row> g_rows;

// calibration of the time stamp counter against the performance counter
LARGE_INTEGER g_qpc0{};
u64 g_tsc0 = 0;

// ---- sampling profiler

constexpr int kDepth = 32;
struct Sample {
    u32 frame;
    u8 phase;
    u8 n;      // addresses in pc
    u8 outer;  // pc[0] is outside the executable (a library or the driver); pc[1] its caller in it
    u32 pc[kDepth];
};
constexpr size_t kMaxSamples = 150000;
Sample* g_samples = nullptr;
std::atomic<size_t> g_sampleCount{0};
std::atomic<bool> g_stop{false};
std::atomic<u32> g_frameNow{0};
std::atomic<int> g_phaseNow{kLogic};
HANDLE g_mainThread = nullptr;
HANDLE g_samplerThread = nullptr;
u32 g_stackBase = 0;
u32 g_textLo = 0, g_textHi = 0;  // the executable's image

bool in_exe(u32 a) { return a >= g_textLo && a < g_textHi; }

// a return address: the instruction before it is a call
bool after_call(u32 ret) {
    if (!in_exe(ret - 7)) return false;
    const u8* p = reinterpret_cast<const u8*>(static_cast<uintptr_t>(ret));
    if (p[-5] == 0xE8) return true;                              // call rel32
    if (p[-6] == 0xFF && ((p[-5] >> 3) & 7) == 2) return true;   // call [disp32] / [reg+disp32]
    if (p[-3] == 0xFF && ((p[-2] >> 3) & 7) == 2) return true;   // call [reg+disp8]
    if (p[-2] == 0xFF && ((p[-1] >> 3) & 7) == 2) return true;   // call reg / [reg]
    if (p[-7] == 0xFF && ((p[-6] >> 3) & 7) == 2) return true;   // call [sib+disp32]
    return false;
}

void take_sample() {
    const size_t i = g_sampleCount.load(std::memory_order_relaxed);
    if (i >= kMaxSamples) return;
    if (SuspendThread(g_mainThread) == static_cast<DWORD>(-1)) return;
    CONTEXT c{};
    c.ContextFlags = CONTEXT_CONTROL | CONTEXT_INTEGER;
    if (GetThreadContext(g_mainThread, &c)) {
        // (no allocation or lock while the main thread is suspended: it may hold the heap's lock)
        Sample& s = g_samples[i];
        s.frame = g_frameNow.load(std::memory_order_relaxed);
        s.phase = static_cast<u8>(g_phaseNow.load(std::memory_order_relaxed));
        s.n = 0;
        s.outer = 0;
        s.pc[s.n++] = c.Eip;
        const u32 esp = c.Esp;
        if (!in_exe(c.Eip) && esp >= 0x1000 && esp < g_stackBase) {
            // in a library or the driver: the first return address into the executable on the stack
            for (u32 p = esp; p + 4 <= g_stackBase && p < esp + 16384; p += 4) {
                const u32 v = *reinterpret_cast<const u32*>(static_cast<uintptr_t>(p));
                if (in_exe(v) && after_call(v)) {
                    s.pc[s.n++] = v;
                    s.outer = 1;
                    break;
                }
            }
        }
        // the frame pointer chain (the executable keeps frame pointers, /Oy-)
        u32 fp = c.Ebp;
        while (s.n < kDepth && fp >= esp && fp + 8 <= g_stackBase && (fp & 3) == 0) {
            const u32 next = *reinterpret_cast<const u32*>(static_cast<uintptr_t>(fp));
            const u32 ret = *reinterpret_cast<const u32*>(static_cast<uintptr_t>(fp) + 4);
            if (in_exe(ret) && (s.n == 0 || s.pc[s.n - 1] != ret)) s.pc[s.n++] = ret;
            if (next <= fp) break;
            fp = next;
        }
        g_sampleCount.store(i + 1, std::memory_order_relaxed);
    }
    ResumeThread(g_mainThread);
}

DWORD WINAPI sampler_main(void*) {
    timeBeginPeriod(1);
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_TIME_CRITICAL);
    while (!g_stop.load()) {
        Sleep(1);
        const u32 f = g_frameNow.load(std::memory_order_relaxed);
        if (f >= g_from && f <= g_to) take_sample();
    }
    timeEndPeriod(1);
    return 0;
}

double tsc_per_ms() {
    LARGE_INTEGER q, freq;
    QueryPerformanceCounter(&q);
    QueryPerformanceFrequency(&freq);
    const u64 tsc = ticks();
    const double ms = static_cast<double>(q.QuadPart - g_qpc0.QuadPart) * 1000.0 / static_cast<double>(freq.QuadPart);
    return ms > 0.0 ? static_cast<double>(tsc - g_tsc0) / ms : 1.0;
}

std::string gl_text(GLenum name) {
    const char* s = reinterpret_cast<const char*>(glGetString(name));
    return s ? s : "?";
}

void write_log(double perMs) {
    std::FILE* f = std::fopen(g_logPath.c_str(), "w");
    if (!f) {
        log_warn("--perf-log: cannot write %s", g_logPath.c_str());
        return;
    }
    std::fprintf(f, "# MMXCM_PC perf log; GL %s | %s | %s; times in ms\n", gl_text(GL_VENDOR).c_str(),
                 gl_text(GL_RENDERER).c_str(), gl_text(GL_VERSION).c_str());
    std::fprintf(f, "frame,wall");
    for (const char* n : kPhaseNames) std::fprintf(f, ",ph_%s", n);
    for (int c = 0; c < 2; ++c)
        for (const char* n : kZoneNames) std::fprintf(f, ",%s%s", c ? "p_" : "z_", n);
    for (int c = 0; c < 2; ++c)
        for (const char* n : kCounterNames) std::fprintf(f, ",%s%s", c ? "pc_" : "c_", n);
    std::fprintf(f, "\n");
    for (const Row& r : g_rows) {
        std::fprintf(f, "%u,%.4f", r.frame, r.wall / perMs);
        for (u64 t : r.phase) std::fprintf(f, ",%.4f", t / perMs);
        for (int c = 0; c < 2; ++c)
            for (u64 t : r.zone[c]) std::fprintf(f, ",%.4f", t / perMs);
        for (int c = 0; c < 2; ++c)
            for (u32 n : r.count[c]) std::fprintf(f, ",%u", n);
        std::fprintf(f, "\n");
    }
    std::fclose(f);
    log_info("--perf-log: %zu frames written to %s", g_rows.size(), g_logPath.c_str());
}

// ---- the sampling profile's report

std::string module_of(u32 a) {
    HMODULE m = nullptr;
    if (!GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                            reinterpret_cast<LPCSTR>(static_cast<uintptr_t>(a)), &m))
        return "?";
    char path[MAX_PATH] = {};
    GetModuleFileNameA(m, path, MAX_PATH);
    const char* base = std::strrchr(path, '\\');
    return base ? base + 1 : path;
}

struct Symbol {
    std::string name;
    u32 start = 0;
};

class Resolver {
public:
    Resolver() {
        SymSetOptions(SYMOPT_UNDNAME | SYMOPT_DEFERRED_LOADS | SYMOPT_LOAD_LINES);
        ok_ = SymInitialize(GetCurrentProcess(), nullptr, TRUE) != FALSE;
    }
    ~Resolver() {
        if (ok_) SymCleanup(GetCurrentProcess());
    }
    const Symbol& at(u32 a) {
        auto it = cache_.find(a);
        if (it != cache_.end()) return it->second;
        Symbol s;
        alignas(SYMBOL_INFO) char buf[sizeof(SYMBOL_INFO) + 512];
        SYMBOL_INFO* info = reinterpret_cast<SYMBOL_INFO*>(buf);
        std::memset(buf, 0, sizeof(buf));
        info->SizeOfStruct = sizeof(SYMBOL_INFO);
        info->MaxNameLen = 511;
        DWORD64 disp = 0;
        const std::string mod = in_exe(a) ? "" : module_of(a) + "!";
        if (ok_ && SymFromAddr(GetCurrentProcess(), a, &disp, info)) {
            s.name = mod + info->Name;
            s.start = static_cast<u32>(info->Address);
        } else {
            char hex[16];
            std::snprintf(hex, sizeof(hex), "%08X", a);
            s.name = mod + hex;
            s.start = a;
        }
        return cache_.emplace(a, std::move(s)).first->second;
    }

private:
    bool ok_ = false;
    std::unordered_map<u32, Symbol> cache_;
};

void top(std::FILE* f, const char* title, const std::map<std::string, u32>& m, size_t total, size_t n) {
    std::vector<std::pair<u32, std::string>> v;
    v.reserve(m.size());
    for (const auto& [name, c] : m) v.emplace_back(c, name);
    std::sort(v.begin(), v.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
    std::fprintf(f, "\n== %s (%zu samples)\n", title, total);
    for (size_t i = 0; i < v.size() && i < n; ++i)
        std::fprintf(f, "%7u %6.2f %%  %s\n", v[i].first, total ? 100.0 * v[i].first / total : 0.0, v[i].second.c_str());
}

void write_samples() {
    std::FILE* f = std::fopen(g_samplePath.c_str(), "w");
    if (!f) {
        log_warn("--perf-sample: cannot write %s", g_samplePath.c_str());
        return;
    }
    const size_t n = g_sampleCount.load();
    Resolver r;
    // per phase (index kPhaseCount: all)
    std::map<std::string, u32> self[kPhaseCount + 1], incl[kPhaseCount + 1], modules[kPhaseCount + 1],
        outerCallers[kPhaseCount + 1];
    size_t total[kPhaseCount + 1] = {};
    for (size_t i = 0; i < n; ++i) {
        const Sample& s = g_samples[i];
        const int ph = s.phase < kPhaseCount ? s.phase : kLogic;
        const Symbol& leaf = r.at(s.pc[0]);
        const std::string mod = in_exe(s.pc[0]) ? "MMXCM_PC.exe" : module_of(s.pc[0]);
        std::unordered_set<std::string> seen;
        for (int k = 0; k < s.n; ++k) seen.insert(r.at(s.pc[k]).name);
        for (int p : {ph, static_cast<int>(kPhaseCount)}) {
            ++total[p];
            ++self[p][leaf.name];
            ++modules[p][mod];
            if (s.outer) ++outerCallers[p][mod + " <- " + r.at(s.pc[1]).name];
            for (const std::string& name : seen) ++incl[p][name];
        }
    }
    std::fprintf(f, "MMXCM_PC sampling profile: %zu samples of the main thread (about 1 a millisecond)", n);
    if (g_from || g_to != 0xFFFFFFFFu) std::fprintf(f, ", frames %u..%u", g_from, g_to);
    std::fprintf(f, "\nGL %s | %s\n\nsamples by phase:\n", gl_text(GL_VENDOR).c_str(), gl_text(GL_RENDERER).c_str());
    for (int p = 0; p < kPhaseCount; ++p)
        std::fprintf(f, "  %-9s %7zu %6.2f %%\n", kPhaseNames[p], total[p], n ? 100.0 * total[p] / n : 0.0);
    top(f, "modules (exclusive)", modules[kPhaseCount], total[kPhaseCount], 20);
    top(f, "functions, exclusive", self[kPhaseCount], total[kPhaseCount], 80);
    top(f, "functions, inclusive", incl[kPhaseCount], total[kPhaseCount], 120);
    top(f, "time in libraries/driver by the executable's caller", outerCallers[kPhaseCount], total[kPhaseCount], 60);
    for (int p : {kLogic, kDraw, kCopyDisp, kTimers, kHost, kPicture}) {
        if (!total[p]) continue;
        char title[96];
        std::snprintf(title, sizeof(title), "phase %s: functions, exclusive", kPhaseNames[p]);
        top(f, title, self[p], total[p], 40);
        std::snprintf(title, sizeof(title), "phase %s: functions, inclusive", kPhaseNames[p]);
        top(f, title, incl[p], total[p], 60);
        std::snprintf(title, sizeof(title), "phase %s: libraries/driver by caller", kPhaseNames[p]);
        top(f, title, outerCallers[p], total[p], 30);
    }
    std::fclose(f);
    log_info("--perf-sample: %zu samples written to %s", n, g_samplePath.c_str());
}

}  // namespace

bool active() { return g_on; }

Phase phase(Phase p) {
    const Phase before = g_phase;
    if (!g_on) return before;
    const u64 now = ticks();
    g_phaseTicks[g_phase] += now - g_phaseStart;
    g_phaseStart = now;
    g_phase = p;
    g_ctx = p == kPicture ? 1 : 0;
    g_phaseNow.store(p, std::memory_order_relaxed);
    return before;
}

void frame_end(u32 frame) {
    if (!g_on) return;
    phase(kLogic);
    const u64 now = ticks();
    g_frameNow.store(frame + 1, std::memory_order_relaxed);
    if (g_logging && frame >= g_from && frame <= g_to && g_rowStart) {
        Row r;
        r.frame = frame;
        r.wall = now - g_rowStart;
        std::memcpy(r.phase, g_phaseTicks, sizeof(r.phase));
        std::memcpy(r.zone, g_zone, sizeof(r.zone));
        std::memcpy(r.count, g_count, sizeof(r.count));
        g_rows.push_back(r);
    }
    g_rowStart = now;
    std::memset(g_phaseTicks, 0, sizeof(g_phaseTicks));
    std::memset(g_zone, 0, sizeof(g_zone));
    std::memset(g_count, 0, sizeof(g_count));
}

void init(const char* logPath, const char* samplePath, u32 from, u32 to) {
    g_logging = logPath && *logPath;
    g_sampling = samplePath && *samplePath;
    if (!g_logging && !g_sampling) return;
    if (g_logging) g_logPath = logPath;
    if (g_sampling) g_samplePath = samplePath;
    g_from = from;
    g_to = to ? to : 0xFFFFFFFFu;
    QueryPerformanceCounter(&g_qpc0);
    g_tsc0 = ticks();
    g_phaseStart = g_tsc0;
    g_on = true;
    if (g_logging) g_rows.reserve(20000);
    if (g_sampling) {
        const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(GetModuleHandleA(nullptr));
        const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS*>(reinterpret_cast<const u8*>(dos) + dos->e_lfanew);
        g_textLo = static_cast<u32>(reinterpret_cast<uintptr_t>(dos));
        g_textHi = g_textLo + nt->OptionalHeader.SizeOfImage;
        g_stackBase = static_cast<u32>(reinterpret_cast<uintptr_t>(reinterpret_cast<NT_TIB*>(NtCurrentTeb())->StackBase));
        DuplicateHandle(GetCurrentProcess(), GetCurrentThread(), GetCurrentProcess(), &g_mainThread,
                        THREAD_SUSPEND_RESUME | THREAD_GET_CONTEXT | THREAD_QUERY_INFORMATION, FALSE, 0);
        g_samples = static_cast<Sample*>(VirtualAlloc(nullptr, sizeof(Sample) * kMaxSamples, MEM_COMMIT | MEM_RESERVE,
                                                      PAGE_READWRITE));
        if (g_samples && g_mainThread) g_samplerThread = CreateThread(nullptr, 0, sampler_main, nullptr, 0, nullptr);
        if (!g_samplerThread) log_warn("--perf-sample: the sampling thread could not start");
    }
    log_info("perf: %s%s%s (frames %u..%u)", g_logging ? "frame timings" : "", g_logging && g_sampling ? " and " : "",
             g_sampling ? "sampling profile" : "", g_from, g_to);
}

void finish() {
    if (!g_on) return;
    if (g_samplerThread) {
        g_stop.store(true);
        WaitForSingleObject(g_samplerThread, 2000);
        CloseHandle(g_samplerThread);
        g_samplerThread = nullptr;
    }
    const double perMs = tsc_per_ms();
    if (g_logging) write_log(perMs);
    if (g_sampling && g_samples) write_samples();
    g_on = false;
}

}  // namespace perf
