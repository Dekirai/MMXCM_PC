// OS, VI, PAD and ARAM replacements.
#include "platform/sdk/dolphin.h"

#include "common/log.h"
#include "platform/gba.h"
#include "platform/host.h"
#include "platform/perf.h"

#include <algorithm>
#include <chrono>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <vector>

// ------------------------------------------------------------------- os

namespace {
// Seconds between 1970-01-01 and 2000-01-01 (the GameCube epoch).
constexpr s64 kEpoch2000 = 946684800;
u32 g_soundMode = 1;
u32 g_euRgb60 = 0;  // IPL setting; the port always runs the 60 Hz timing

s64 local_seconds_since_2000() {
    std::time_t now = std::time(nullptr);
    std::tm local{};
    localtime_s(&local, &now);
    std::tm utc{};
    gmtime_s(&utc, &now);
    utc.tm_isdst = local.tm_isdst;
    s64 offset = static_cast<s64>(std::difftime(std::mktime(&local), std::mktime(&utc)));
    return static_cast<s64>(now) + offset - kEpoch2000;
}
}  // namespace

void OSInit() {}
void OSInitAlarm() {}

// ---------------------------------------------------------------- alarms

void* gc_function(u32 address);  // func_table.cpp
void x87_drop_results();         // gclib.cpp

namespace {
struct Timer {
    u32 alarm = 0;           // OSAlarm address (0 for native timers)
    void (*native)() = nullptr;
    u32 handler = 0;         // alarm handler
    u64 fire = 0;            // emulated time of the next call
    u64 period = 0;          // 0: one shot
};
std::vector<Timer> g_timers;
u64 g_emuTime = 0;
bool g_inTimers = false;

void call_handler(const Timer& t) {
    if (t.native) {
        t.native();
        return;
    }
    void* fn = (t.handler >= 0x80003100u && t.handler < 0x802430A0u)
                   ? gc_function(t.handler)
                   : reinterpret_cast<void*>(static_cast<std::uintptr_t>(t.handler));
    if (fn) {
        reinterpret_cast<void (*)(u32, u32)>(fn)(t.alarm, 0);
        x87_drop_results();
    }
}

u32 addr_of_alarm(void* alarm) { return static_cast<u32>(reinterpret_cast<std::uintptr_t>(alarm)); }

void add_timer(const Timer& t) {
    if (t.alarm) OSCancelAlarm(reinterpret_cast<void*>(static_cast<std::uintptr_t>(t.alarm)));
    g_timers.push_back(t);
}

// Fires everything due up to `until`, earliest first. With dvd_timing the
// drive's command completions take part: a read callback that queues the
// next chunk does so at the moment the drive finished, ahead of a read an
// alarm queues later in the same field.
void run_timers(u64 until) {
    g_inTimers = true;
    for (;;) {
        size_t next = g_timers.size();
        for (size_t i = 0; i < g_timers.size(); ++i)
            if (g_timers[i].fire <= until && (next == g_timers.size() || g_timers[i].fire < g_timers[next].fire))
                next = i;
        u64 drive = 0;
        if (dvd_next_completion(&drive) && drive <= until &&
            (next == g_timers.size() || drive <= g_timers[next].fire)) {
            g_emuTime = std::max(g_emuTime, drive);
            dvd_complete_next();
            continue;
        }
        if (next == g_timers.size()) break;
        Timer t = g_timers[next];
        g_emuTime = std::max(g_emuTime, t.fire);
        if (t.period) {
            g_timers[next].fire += t.period;
        } else {
            g_timers.erase(g_timers.begin() + static_cast<std::ptrdiff_t>(next));
        }
        call_handler(t);
    }
    // (a retrace that passed during os_cpu_wait lies behind the clock already)
    g_emuTime = std::max(g_emuTime, until);
    g_inTimers = false;
}
}  // namespace

u64 os_emu_time() { return g_emuTime; }

bool os_cpu_wait(u64 ticks) {
    // From an alarm handler the wait is not modelled: the clock belongs to the alarm loop there.
    if (g_inTimers) return false;
    run_timers(g_emuTime + ticks);
    return true;
}

void OSCreateAlarm(void* alarm) { OSCancelAlarm(alarm); }

void OSSetAlarm(void* alarm, OSTime tick, u32 handler) {
    add_timer({addr_of_alarm(alarm), nullptr, handler, g_emuTime + static_cast<u64>(tick < 1 ? 1 : tick), 0});
}

void OSSetPeriodicAlarm(void* alarm, OSTime, OSTime period, u32 handler) {
    const u64 p = period < 1 ? 1 : static_cast<u64>(period);
    add_timer({addr_of_alarm(alarm), nullptr, handler, g_emuTime + p, p});
}

void OSCancelAlarm(void* alarm) {
    const u32 a = addr_of_alarm(alarm);
    for (size_t i = 0; i < g_timers.size(); ++i)
        if (g_timers[i].alarm == a) g_timers.erase(g_timers.begin() + static_cast<std::ptrdiff_t>(i--));
}

void os_add_timer_callback(void (*fn)(), OSTime period) {
    os_remove_timer_callback(fn);
    g_timers.push_back({0, fn, 0, g_emuTime + static_cast<u64>(period), static_cast<u64>(period)});
}

void os_remove_timer_callback(void (*fn)()) {
    for (size_t i = 0; i < g_timers.size(); ++i)
        if (g_timers[i].native == fn) g_timers.erase(g_timers.begin() + static_cast<std::ptrdiff_t>(i--));
}

OSTime OSGetTime() {
    using namespace std::chrono;
    static const s64 base = local_seconds_since_2000();
    static const auto start = steady_clock::now();
    s64 us = duration_cast<microseconds>(steady_clock::now() - start).count();
    return base * static_cast<s64>(OS_TIMER_CLOCK) + us * (OS_TIMER_CLOCK / 1000) / 1000;
}

OSTick OSGetTick() { return static_cast<OSTick>(OSGetTime()); }

void OSTicksToCalendarTime(OSTime ticks, OSCalendarTime* td) {
    s64 secs = ticks / OS_TIMER_CLOCK;
    s64 rem = ticks % OS_TIMER_CLOCK;
    std::time_t t = static_cast<std::time_t>(secs + kEpoch2000);
    std::tm tm{};
    gmtime_s(&tm, &t);
    td->sec = tm.tm_sec;
    td->min = tm.tm_min;
    td->hour = tm.tm_hour;
    td->mday = tm.tm_mday;
    td->mon = tm.tm_mon;
    td->year = tm.tm_year + 1900;
    td->wday = tm.tm_wday;
    td->yday = tm.tm_yday;
    td->msec = static_cast<int>(rem / (OS_TIMER_CLOCK / 1000));
    td->usec = static_cast<int>((rem % (OS_TIMER_CLOCK / 1000)) / (OS_TIMER_CLOCK / 1000000));
}

void OSReport(const char* fmt, ...) {
    char buf[1024];
    va_list args;
    va_start(args, fmt);
    std::vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);
    log_info("OSReport: %s", buf);
}

void OSPanic(const char* file, int line, const char* fmt, ...) {
    char buf[1024];
    va_list args;
    va_start(args, fmt);
    std::vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);
    host_fatal("OSPanic %s:%d: %s", file, line, buf);
}

int OSDisableInterrupts() { return 1; }
int OSEnableInterrupts() { return 1; }
int OSRestoreInterrupts(int level) { return level; }
namespace {
// The console keeps the sound mode in SRAM, so a change survives power-off;
// the port keeps it in save/sram_soundmode.
std::filesystem::path sound_mode_file() { return host_save_dir() / "sram_soundmode"; }
bool g_soundModeLoaded = false;
}  // namespace

u32 OSGetSoundMode() {
    if (!g_soundModeLoaded) {
        g_soundModeLoaded = true;
        FILE* f = nullptr;
        _wfopen_s(&f, sound_mode_file().wstring().c_str(), L"rb");
        if (f) {
            const int c = std::fgetc(f);
            if (c == 0 || c == 1) g_soundMode = static_cast<u32>(c);
            std::fclose(f);
        }
    }
    return g_soundMode;
}
void OSSetSoundMode(u32 mode) {
    OSGetSoundMode();        // load first so the stored value cannot overwrite this one
    g_soundMode = mode & 1;  // SRAM flag: 0 mono, 1 stereo
    FILE* f = nullptr;
    _wfopen_s(&f, sound_mode_file().wstring().c_str(), L"wb");
    if (f) {
        std::fputc(static_cast<int>(g_soundMode), f);
        std::fclose(f);
    }
}
u32 OSGetLanguage() { return static_cast<u32>(host_config().language); }
u32 OSGetEuRgb60Mode() { return g_euRgb60; }
void OSSetEuRgb60Mode(u32 on) { g_euRgb60 = on; }
u32 OSGetResetButtonState() { return 0; }
void OSResetSystem(int, u32, int) { host_fatal("the game requested a system reset"); }

void* OSAllocFromHeap(int, u32 size) {
    void* p = _aligned_malloc(size, 32);
    if (!p) host_fatal("out of memory (%u bytes)", size);
    std::memset(p, 0, size);
    return p;
}
void OSFreeToHeap(int, void* ptr) { _aligned_free(ptr); }
void DCFlushRange(void*, u32) {}
void DCFlushRangeNoSync(void*, u32) {}
void DCStoreRangeNoSync(void*, u32) {}
void PPCSync() {}
void AIReset() {}
void AIInit(u8*) {}
void DCStoreRange(void*, u32) {}
void DCInvalidateRange(void*, u32) {}

// ------------------------------------------------------------------- vi

namespace {
u32 g_retraceCount = 0;
// Field durations in OS timer ticks: 59.94 Hz (NTSC, MPAL, EuRGB60) and 50 Hz (PAL).
constexpr u64 kField60 = static_cast<u64>(OS_TIMER_CLOCK) * 1001 / 60000;
constexpr u64 kField50 = OS_TIMER_CLOCK / 50;
// The port runs the 59.94 Hz timing throughout. --console-boot starts in PAL
// 50 Hz like a PAL console (the mode the IPL leaves and the game's first
// VIConfigure keeps) and follows the game's VIConfigure calls from there,
// so the boot until the EuRGB60 prompt takes as long as on the console.
u64 g_fieldTicks = 0;       // current field; 0 until the first use
u64 g_configuredTicks = 0;  // set by VIConfigure, latched by VIFlush
u64 g_flushedTicks = 0;     // takes effect at the next retrace
u64 field_ticks() {
    if (!g_fieldTicks) g_fieldTicks = host_config().consoleBoot ? kField50 : kField60;
    return g_fieldTicks;
}
u64 g_retraceTime = 0;  // emulated time of the last retrace

void retrace() {
    // a mode set with VIConfigure + VIFlush applies from this retrace on (the
    // field that just ended kept its timing)
    if (g_flushedTicks) {
        g_fieldTicks = g_flushedTicks;
        g_flushedTicks = 0;
    }
    dvd_process();
    card_process();
    gba::process();  // the virtual GBA's frames (nothing while none is connected)
    host_frame();
    ++g_retraceCount;
}
}  // namespace

u64 vi_field_ticks() { return field_ticks(); }

void VIInit() {}
void VIWaitForRetrace() {
    if (g_inTimers) {  // from an alarm handler: the alarm loop owns the clock
        retrace();
        return;
    }
    perf::phase(perf::kTimers);  // (--perf-log)
    // Retraces that came while the CPU was busy (os_cpu_wait) have passed
    // already: the picture stayed and the controller polls went on. Then
    // the one the CPU waits for, a field after the last.
    for (;;) {
        const u64 next = g_retraceTime + field_ticks();
        const bool passed = next <= g_emuTime;
        run_timers(next);
        g_retraceTime = next;
        retrace();
        if (!passed) break;
    }
}
void VIFlush() {
    if (g_configuredTicks) g_flushedTicks = g_configuredTicks;
    g_configuredTicks = 0;
}
void VISetNextFrameBuffer(void*) {}
void VISetBlack(int) {}
void VIConfigure(const void* renderMode) {
    if (!host_config().consoleBoot || !renderMode) return;
    // GXRenderModeObj.viTVMode = format << 2 | interlace; format 1 is PAL (50 Hz),
    // the others (NTSC, MPAL, EuRGB60) run 59.94 fields per second
    const u32 format = rd32(renderMode) >> 2;
    g_configuredTicks = format == 1 ? kField50 : kField60;
}
u32 VIGetRetraceCount() { return g_retraceCount; }

// ------------------------------------------------------------------ pad

u32 PADInit() { return 1; }
u32 PADRead(PADStatus* status) {
    for (int i = 0; i < 4; ++i) host_read_pad(i, &status[i]);
    return 1;
}

namespace {
// SDK clamping of the analog values (PADClamp with the standard regions).
void clamp_stick(s8& px, s8& py, int max, int xy, int min) {
    int x = px, y = py;
    int signX = x < 0 ? -1 : 1, signY = y < 0 ? -1 : 1;
    x = x * signX;
    y = y * signY;
    if (x <= min) {
        x = 0;
    } else {
        x -= min;
    }
    if (y <= min) {
        y = 0;
    } else {
        y -= min;
    }
    if (x == 0 && y == 0) {
        px = py = 0;
        return;
    }
    if (xy * y <= xy * x) {
        int d = xy * x + (max - xy) * y;
        if (xy * max < d) {
            x = static_cast<int>(xy * max * x / d);
            y = static_cast<int>(xy * max * y / d);
        }
    } else {
        int d = xy * y + (max - xy) * x;
        if (xy * max < d) {
            x = static_cast<int>(xy * max * x / d);
            y = static_cast<int>(xy * max * y / d);
        }
    }
    px = static_cast<s8>(signX * x);
    py = static_cast<s8>(signY * y);
}
void clamp_trigger(u8& t) {
    if (t <= 30) {
        t = 0;
    } else {
        if (t > 180) t = 180;
        t = static_cast<u8>(t - 30);
    }
}
}  // namespace

void PADClamp(PADStatus* status) {
    for (int i = 0; i < 4; ++i) {
        if (status[i].err != 0) continue;
        // ClampRegion at 0x80273790: triggers 30..180, stick 15/72/40, substick 15/59/31
        clamp_stick(status[i].stickX, status[i].stickY, 72, 40, 15);
        clamp_stick(status[i].substickX, status[i].substickY, 59, 31, 15);
        clamp_trigger(status[i].triggerL);
        clamp_trigger(status[i].triggerR);
    }
}
int PADReset(u32) { return 1; }
int PADRecalibrate(u32) { return 1; }
void PADControlMotor(int chan, u32 command) { host_rumble(chan, command == 1); }

// ------------------------------------------------------------------ ar

namespace {
std::vector<u8> g_aram;
u32 g_aramTop = 0;
// ARAM DMA timing (dvd_timing): the data moves at once and the callbacks run
// at once as before, but the DMA engine counts as busy for the transfer
// time, Dolphin's rate measured on the console (246 CPU cycles per 32
// bytes, about 63 MB/s), one request after the other. arq_wait_idle spends
// that time for code that busy-waits for the transfers.
constexpr u64 kCpuClock = 486000000;
u64 g_arqBusyUntil = 0;
}  // namespace

void arq_wait_idle() {
    const u64 now = os_emu_time();
    if (g_arqBusyUntil > now) os_cpu_wait(g_arqBusyUntil - now);
}

u8* aram_base() {
    if (g_aram.empty()) g_aram.resize(16 * 1024 * 1024);
    return g_aram.data();
}
u32 ARInit(u32*, u32) {
    aram_base();
    g_aramTop = 0x4000;  // the SDK reserves the first 16 KB
    return g_aramTop;
}
u32 ARAlloc(u32 length) {
    u32 at = g_aramTop;
    g_aramTop += (length + 31) & ~31u;
    return at;
}
u32 ARGetSize() { return 16 * 1024 * 1024; }
u32 ARGetBaseAddress() { return 0x4000; }
u32 ARFree(u32* length) {
    if (length) *length = 0;
    return g_aramTop;
}
void ARReset() {}
void ARQReset() {}
u32 ARQGetChunkSize() { return 4096; }
void ARQInit() {}
void ARQPostRequest(ARQRequest* task, u32, u32 type, u32, u32 source, u32 dest, u32 length, const void* cb) {
    const u32 a = static_cast<u32>(reinterpret_cast<std::uintptr_t>(cb));
    auto callback = reinterpret_cast<ARQCallback>((a >= 0x80003100u && a < 0x802430A0u) ? gc_function(a)
                                                                                       : const_cast<void*>(cb));
    u8* aram = aram_base();
    if (type == 0) {  // main RAM -> ARAM
        if (dest + length <= ARGetSize()) std::memcpy(aram + dest, ptr<u8>(source), length);
    } else {  // ARAM -> main RAM
        if (source + length <= ARGetSize()) std::memcpy(ptr<u8>(dest), aram + source, length);
    }
    if (host_config().dvdTiming) {
        const u64 cycles = static_cast<u64>(length) / 32 * 246;
        g_arqBusyUntil = std::max(g_arqBusyUntil, os_emu_time()) + cycles * OS_TIMER_CLOCK / kCpuClock;
    }
    if (callback) {
        callback(addr(task));
        x87_drop_results();
    }
}
