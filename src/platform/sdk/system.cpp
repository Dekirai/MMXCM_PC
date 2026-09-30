// OS, VI, PAD and ARAM replacements.
#include "platform/sdk/dolphin.h"

#include "common/log.h"
#include "platform/host.h"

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

OSTime OSGetTime() {
    using namespace std::chrono;
    static const s64 base = local_seconds_since_2000();
    static const auto start = steady_clock::now();
    s64 us = duration_cast<microseconds>(steady_clock::now() - start).count();
    return base * static_cast<s64>(OS_TIMER_CLOCK) + us * (OS_TIMER_CLOCK / 1000000);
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
int OSRestoreInterrupts(int level) { return level; }
u32 OSGetSoundMode() { return g_soundMode; }
void OSSetSoundMode(u32 mode) { g_soundMode = mode; }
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
void DCStoreRange(void*, u32) {}
void DCInvalidateRange(void*, u32) {}

// ------------------------------------------------------------------- vi

namespace {
u32 g_retraceCount = 0;
}

void VIInit() {}
void VIWaitForRetrace() {
    dvd_process();
    card_process();
    host_frame();
    ++g_retraceCount;
}
void VIFlush() {}
void VISetNextFrameBuffer(void*) {}
void VISetBlack(int) {}
void VIConfigure(const void*) {}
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
        clamp_stick(status[i].stickX, status[i].stickY, 56, 44, 15);
        clamp_stick(status[i].substickX, status[i].substickY, 44, 31, 15);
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
void ARQInit() {}
void ARQPostRequest(ARQRequest* task, u32, u32 type, u32, u32 source, u32 dest, u32 length, ARQCallback callback) {
    u8* aram = aram_base();
    if (type == 0) {  // main RAM -> ARAM
        if (dest + length <= ARGetSize()) std::memcpy(aram + dest, ptr<u8>(source), length);
    } else {  // ARAM -> main RAM
        if (source + length <= ARGetSize()) std::memcpy(ptr<u8>(dest), aram + source, length);
    }
    if (callback) callback(addr(task));
}
