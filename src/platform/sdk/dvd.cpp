// DVD file access on the extracted disc. Reads are queued and completed at
// the next retrace, like the asynchronous hardware reads the game expects,
// or (dvd_timing) when the console's drive would have finished them.
#include "platform/sdk/dolphin.h"

#include "common/dol.h"
#include "common/log.h"
#include "game/memory.h"
#include "platform/gx/gx.h"
#include "platform/host.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <deque>
#include <string>
#include <unordered_map>
#include <vector>

namespace {

struct OpenFile {
    FILE* file = nullptr;
    std::string name;
    u64 discOffset = 0;  // where the file starts on the disc (FST)
};
std::vector<OpenFile> g_files(1);
// The disc file a DVDFileInfo block was last opened on.
std::vector<std::pair<const DVDFileInfo*, std::string>> g_lastOpened;

struct Request {
    DVDFileInfo* info;
    void* addr;
    s32 length;
    s32 offset;
    DVDCallback callback;
    u64 start = 0;  // drive timing: emulated time the command was issued
    u64 due = 0;    // and when it completes
    bool started = false;
    // A synchronous read (DVDReadPrio, dvd_timing): the data is already in
    // memory, the entry only keeps the drive busy in its place in the queue.
    bool timingOnly = false;
    u64 disc = 0;    // its disc offset
    u32 serial = 0;  // and its number, to wait for it
};
std::deque<Request> g_queue;

// ------------------------------------------------------------ drive timing
// Dolphin's model of the GameCube drive: seek time from the head travel,
// rotational latency, CAV read speed (2.1 MiB/s inside to 3.325 MiB/s
// outside) and the 1 MiB read-ahead buffer that answers following reads at
// 32 MiB/s. Times in seconds.
namespace drive {
constexpr double kDensityBytes = 0x118240000;  // one disc layer at the DVD data density
constexpr double kInnerRadius = 0.024, kLayerOuterRadius = 0.058, kGcOuterRadius = 0.038;
constexpr double kTrackPitch = 0.00000074;
constexpr double kInnerSpeed = 1024 * 1024 * 2.1, kOuterSpeed = 1024 * 1024 * 3.325;
constexpr double kRotationsPerSecond = 28.5;
constexpr double kCommandLatency = 600e-6;
constexpr u64 kBlock = 0x8000;  // ECC block
constexpr u64 kBuffer = 1024 * 1024;
constexpr double kBufferRate = 32 * 1024 * 1024;

double radius(u64 offset) {
    return std::sqrt(static_cast<double>(offset) / kDensityBytes *
                         (kLayerOuterRadius * kLayerOuterRadius - kInnerRadius * kInnerRadius) +
                     kInnerRadius * kInnerRadius);
}
double seek_time(u64 from, u64 to) {
    const double d = std::fabs(radius(from) - radius(to));
    return d < 0.001 ? d * 50 + 0.035 : d * 4.5 + 0.075;
}
double rotational_latency(u64 offset, double time) {
    const double target = std::fmod(radius(offset) / kTrackPitch, 1.0);
    const double start = std::fmod(time * kRotationsPerSecond, 1.0);
    return std::fmod(target + 1.0 - start, 1.0) / kRotationsPerSecond;
}
double raw_read_time(u64 offset, u64 length) {
    const double r = radius(offset + length / 2);
    const double speed =
        (r - kInnerRadius) / (kGcOuterRadius - kInnerRadius) * (kOuterSpeed - kInnerSpeed) + kInnerSpeed;
    return static_cast<double>(length) / speed;
}

// Read-ahead state: the drive keeps reading after a command until the
// buffer holds 1 MiB past the last block.
u64 g_bufStartOffset = 0, g_bufEndOffset = 0;
double g_bufStartTime = 0, g_bufEndTime = 0;

// Seconds a read command issued at `now` takes.
double read(double now, u64 offset, u64 length) {
    u64 bufStart = 0, bufEnd = 0, head = 0;
    u64 block = offset & ~(kBlock - 1);
    const u64 first = block;
    if (g_bufStartTime != g_bufEndTime) {
        bufStart = g_bufEndOffset > kBuffer ? g_bufEndOffset - kBuffer : 0;
        if (now >= g_bufEndTime) {
            bufEnd = g_bufEndOffset;
        } else {
            const double part = (now - g_bufStartTime) / (g_bufEndTime - g_bufStartTime);
            bufEnd = g_bufStartOffset +
                     (static_cast<u64>(part * static_cast<double>(g_bufEndOffset - g_bufStartOffset)) & ~(kBlock - 1));
        }
        head = bufEnd;
        if (block < bufStart) bufStart = bufEnd = 0;  // reading before the buffer drops it
    }
    double t = kCommandLatency;
    bool seek = false;
    do {
        const u64 chunk = std::min(((offset + 1 + kBlock - 1) & ~(kBlock - 1)) - offset, length);
        if (block >= bufStart && block < bufEnd) {
            t += static_cast<double>(chunk) / kBufferRate;
        } else {
            if (block != head) {
                seek = true;
                t += seek_time(head, block);
                t += rotational_latency(block, now + t);
            } else {
                t += raw_read_time(block, kBlock);
            }
            head = block + kBlock;
        }
        offset += chunk;
        length -= chunk;
        block += kBlock;
    } while (length > 0);
    // The blocks kept for later reads: the last one, the one before it and
    // everything after it; reading the first two again keeps the buffer.
    const u64 last = block;
    if (!(last - bufStart <= 2 * kBlock && bufStart != bufEnd)) {
        g_bufStartOffset = last >= bufEnd ? last : bufEnd;
        g_bufEndOffset = last + kBuffer - 2 * kBlock;
        if (seek) g_bufEndOffset = std::max(g_bufEndOffset, first + kBuffer);
        g_bufStartTime = now + t;
        g_bufEndTime = g_bufStartTime + raw_read_time(g_bufStartOffset, g_bufEndOffset - g_bufStartOffset);
    }
    return t;
}
}  // namespace drive

u64 g_driveFree = 0;      // emulated time the drive finishes its last command
u64 g_callbackTime = 0;   // while a read callback runs: the time it completed

// Disc offsets of the files from sys/fst.bin, by lower-case path.
std::unordered_map<std::string, u64> g_discOffsets;

std::string disc_key(std::string name) {
    while (!name.empty() && name[0] == '/') name.erase(0, 1);
    for (char& c : name) c = c == '\\' ? '/' : static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return name;
}

void load_fst() {
    static bool loaded = false;
    if (loaded) return;
    loaded = true;
    FILE* f = nullptr;
    _wfopen_s(&f, (host_config().gameRoot / "sys" / "fst.bin").wstring().c_str(), L"rb");
    if (!f) {
        log_warn("dvd timing: sys/fst.bin is missing, reads take no time");
        return;
    }
    std::vector<u8> fst;
    u8 buf[4096];
    for (size_t n; (n = std::fread(buf, 1, sizeof(buf), f)) > 0;) fst.insert(fst.end(), buf, buf + n);
    std::fclose(f);
    auto be32 = [&](size_t o) -> u32 {
        return o + 4 <= fst.size() ? (u32{fst[o]} << 24) | (u32{fst[o + 1]} << 16) | (u32{fst[o + 2]} << 8) | fst[o + 3] : 0;
    };
    const u32 count = be32(8);
    const size_t strings = 12 * static_cast<size_t>(count);
    std::vector<std::pair<u32, std::string>> dirs = {{count, ""}};  // end entry, path
    for (u32 i = 1; i < count && strings < fst.size(); ++i) {
        while (dirs.size() > 1 && i >= dirs.back().first) dirs.pop_back();
        const u32 w0 = be32(12 * i);
        const size_t s = strings + (w0 & 0xFFFFFF);
        if (s >= fst.size()) break;
        std::string name;
        for (size_t j = s; j < fst.size() && fst[j]; ++j) name += static_cast<char>(fst[j]);
        const std::string path = dirs.back().second + name;
        if (w0 >> 24)
            dirs.emplace_back(be32(12 * i + 8), path + "/");
        else
            g_discOffsets[disc_key(path)] = be32(12 * i + 4);
    }
}

OpenFile* file_of(DVDFileInfo* info) {
    // file info blocks may lie in big-endian game memory: go through mem<>
    u32 index = mem<u32>(&info->cb.data[0]);
    if (index == 0 || index >= g_files.size() || !g_files[index].file) return nullptr;
    return &g_files[index];
}

s32 do_read(DVDFileInfo* info, void* addr, s32 length, s32 offset) {
    OpenFile* f = file_of(info);
    if (!f) return -1;
    std::fseek(f->file, offset, SEEK_SET);
    size_t got = std::fread(addr, 1, static_cast<size_t>(length), f->file);
    if (got < static_cast<size_t>(length)) std::memset(static_cast<u8*>(addr) + got, 0, length - got);
    gx_invalidate_memory(addr, static_cast<u32>(length));
    return length;
}

}  // namespace

void DVDInit() {
    // The IPL leaves the disc header's ID block in low memory (0x80000000).
    FILE* f = nullptr;
    _wfopen_s(&f, (host_config().gameRoot / "sys" / "boot.bin").wstring().c_str(), L"rb");
    if (f) {
        DVDDiskID* id = DVDGetCurrentDiskID();
        if (std::fread(id, 1, sizeof(DVDDiskID), f) != sizeof(DVDDiskID)) std::memset(id, 0, sizeof(DVDDiskID));
        std::fclose(f);
    }
}

DVDDiskID* DVDGetCurrentDiskID() { return gc<DVDDiskID>(dol::kRamBase); }

namespace {
bool open_into(const std::string& fileName, DVDFileInfo* info) {
    auto path = host_disc_path(fileName.c_str());
    FILE* f = nullptr;
    _wfopen_s(&f, path.wstring().c_str(), L"rb");
    if (!f) return false;
    std::memset(info, 0, sizeof(*info));
    std::fseek(f, 0, SEEK_END);
    long size = std::ftell(f);
    std::fseek(f, 0, SEEK_SET);
    u32 index = 0;
    for (u32 i = 1; i < g_files.size(); ++i)
        if (!g_files[i].file) index = i;
    if (!index) {
        index = static_cast<u32>(g_files.size());
        g_files.emplace_back();
    }
    g_files[index].file = f;
    g_files[index].name = fileName;
    if (host_config().dvdTiming) {
        load_fst();
        auto it = g_discOffsets.find(disc_key(fileName));
        g_files[index].discOffset = it != g_discOffsets.end() ? it->second : 0;
    }
    mem<u32>(&info->cb.data[0]) = index;
    mem<u32>(&info->length) = static_cast<u32>(size);
    return true;
}
}  // namespace

int DVDOpen(const char* fileName, DVDFileInfo* info) {
    if (open_into(fileName, info)) {
        bool known = false;
        for (auto& e : g_lastOpened)
            if (e.first == info) {
                e.second = fileName;
                known = true;
            }
        if (!known) g_lastOpened.emplace_back(info, fileName);
        return 1;
    }
    log_warn("DVDOpen: %s is not on the disc", fileName);
    // The SDK leaves the file info as it was: a caller that ignores the
    // result (load_file) reads the file the block was last opened on, whose
    // position and length are still in it.
    for (const auto& e : g_lastOpened)
        if (e.first == info && !file_of(info)) open_into(e.second, info);
    return 0;
}

int DVDClose(DVDFileInfo* info) {
    OpenFile* f = file_of(info);
    if (f) {
        std::fclose(f->file);
        f->file = nullptr;
    }
    mem<u32>(&info->cb.data[0]) = 0;
    return 1;
}

namespace {
// Command blocks whose last read was cancelled: DVDGetCommandBlockStatus
// reports DVD_STATE_CANCELED (10) for them until their next read.
std::vector<const void*> g_canceled;

void forget_cancel(const void* block) {
    for (size_t i = 0; i < g_canceled.size(); ++i)
        if (g_canceled[i] == block) g_canceled.erase(g_canceled.begin() + static_cast<std::ptrdiff_t>(i--));
}

// DVDCancelAsync on a waiting block: state CANCELED, then the read's callback
// runs with DVD_RESULT_CANCELED (-3).
void cancel_request(const Request& r) {
    forget_cancel(r.info);
    g_canceled.push_back(r.info);
    if (r.callback) r.callback(-3, r.info);
}
}  // namespace

int DVDReadAsyncPrio(DVDFileInfo* info, void* addr, s32 length, s32 offset, DVDCallback callback, s32) {
    forget_cancel(info);
    Request r{info, addr, length, offset, callback};
    r.start = g_callbackTime ? g_callbackTime : os_emu_time();
    g_queue.push_back(r);
    return 1;
}

int DVDReadPrio(DVDFileInfo* info, void* addr, s32 length, s32 offset, s32) {
    forget_cancel(info);
    if (host_config().dvdTiming) {
        // On the console the read joins the queue behind the commands issued
        // before it (the game uses one priority) and the calling thread sleeps
        // until the drive is done. Here the data arrives at once; the drive
        // spends the read's time in its place in the queue, so later commands
        // wait for it, and the caller waits as long (os_cpu_wait; not from an
        // alarm handler or read callback).
        if (OpenFile* f = file_of(info)) {
            static u32 serial = 0;
            Request r{nullptr, nullptr, length, offset, nullptr};
            r.start = g_callbackTime ? g_callbackTime : os_emu_time();
            r.timingOnly = true;
            r.disc = f->discOffset + static_cast<u32>(offset);
            r.serial = ++serial;
            g_queue.push_back(r);
            auto queued = [&] {
                return std::any_of(g_queue.begin(), g_queue.end(), [&](const Request& q) { return q.serial == r.serial; });
            };
            for (u64 when = 0; queued() && dvd_next_completion(&when);) {
                const u64 now = os_emu_time();
                if (!os_cpu_wait(when > now ? when - now : 1)) break;
            }
        }
    }
    return do_read(info, addr, length, offset);
}

int DVDGetDriveStatus() { return 0; }
// The command block is the first member of DVDFileInfo.
int DVDCancel(void* block) {
    for (size_t i = 0; i < g_queue.size(); ++i) {
        if (!block || static_cast<void*>(g_queue[i].info) != block) continue;
        const Request r = g_queue[i];
        g_queue.erase(g_queue.begin() + static_cast<std::ptrdiff_t>(i));
        cancel_request(r);
        break;
    }
    return 0;
}
int DVDGetCommandBlockStatus(const void* block) {
    for (const Request& r : g_queue)
        if (block && static_cast<const void*>(r.info) == block) return 1;  // busy
    for (const void* b : g_canceled)
        if (b == block) return 10;  // DVD_STATE_CANCELED
    return 0;
}
int DVDCancelAll() {
    // Reads queued by the callbacks are cancelled too, as on the console.
    while (!g_queue.empty()) {
        const Request r = g_queue.front();
        g_queue.pop_front();
        if (!r.timingOnly) cancel_request(r);
    }
    return 0;
}
int DVDCheckDisk() { return 1; }

namespace {
// dvd_timing: the command at the head of the queue, started on the drive if
// it was waiting (the drive takes one command at a time).
Request* drive_head() {
    if (g_queue.empty()) return nullptr;
    Request& head = g_queue.front();
    if (!head.started) {
        head.started = true;
        head.start = std::max(head.start, g_driveFree);
        u64 disc = head.disc;
        bool known = head.timingOnly;
        if (!known) {
            const OpenFile* f = file_of(head.info);
            known = f != nullptr;
            if (f) disc = f->discOffset + static_cast<u32>(head.offset);
        }
        // (a closed file fails after the command latency, so a callback that
        // retries cannot stall the clock)
        const double secs = known ? drive::read(static_cast<double>(head.start) / OS_TIMER_CLOCK, disc,
                                                static_cast<u64>(std::max(head.length, 0)))
                                  : drive::kCommandLatency;
        head.due = head.start + static_cast<u64>(secs * OS_TIMER_CLOCK);
    }
    return &head;
}

// Completes the command at the head of the queue and runs its callback, which
// may queue the next one.
void complete_head(bool timing) {
    Request r = g_queue.front();
    g_queue.pop_front();
    if (timing) g_driveFree = r.due;
    if (r.timingOnly) return;
    s32 result = do_read(r.info, r.addr, r.length, r.offset);
    g_callbackTime = timing ? r.due : 0;
    if (r.callback) r.callback(result, r.info);
    g_callbackTime = 0;
}
}  // namespace

bool dvd_next_completion(u64* when) {
    if (!host_config().dvdTiming) return false;
    const Request* head = drive_head();
    if (!head) return false;
    *when = head->due;
    return true;
}

void dvd_complete_next() {
    if (!g_queue.empty()) complete_head(true);
}

void dvd_process() {
    // Callbacks may queue follow-up reads; complete them in the same retrace.
    // With dvd_timing the alarm loop has already completed every command the
    // drive finished up to now, in time order; this only catches a retrace
    // waited for from inside an alarm handler.
    const bool timing = host_config().dvdTiming;
    const u64 now = os_emu_time();
    int guard = 0;
    while (!g_queue.empty() && guard++ < 100000) {
        if (timing && drive_head()->due > now) break;
        complete_head(timing);
    }
}

// ------------------------------------------------------------------- dtk

namespace {
u32 g_dtkState = 0, g_dtkRepeat = 0;
u16 g_dtkVolume = 0xFFFF;
}  // namespace

void DTKInit() {}
u32 DTKQueueTrack(const char*, u32, u32, u32) { return 1; }  // DTK_QUEUE_FAILURE
u32 DTKRemoveTrack(u32) { return 1; }
void DTKFlushTracks(void*) {}
void DTKSetSampleRate(u32) {}
void DTKSetState(u32 state) { g_dtkState = state; }
u32 DTKGetState() { return g_dtkState; }
void DTKNextTrack() {}
void DTKPrevTrack() {}
u32 DTKGetRepeatMode() { return g_dtkRepeat; }
void DTKSetRepeatMode(u32 mode) { g_dtkRepeat = mode; }
u16 DTKGetVolume() { return g_dtkVolume; }
void DTKSetVolume(u8 left, u8 right) { g_dtkVolume = static_cast<u16>((left << 8) | right); }
