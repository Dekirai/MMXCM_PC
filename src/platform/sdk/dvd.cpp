// DVD file access on the extracted disc. Reads are queued and completed at
// the next retrace, like the asynchronous hardware reads the game expects.
#include "platform/sdk/dolphin.h"

#include "common/log.h"
#include "game/memory.h"
#include "platform/gx/gx.h"
#include "platform/host.h"

#include <cstdio>
#include <deque>
#include <string>
#include <vector>

namespace {

struct OpenFile {
    FILE* file = nullptr;
    std::string name;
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
};
std::deque<Request> g_queue;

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

void DVDInit() {}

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
    g_queue.push_back(Request{info, addr, length, offset, callback});
    return 1;
}

int DVDReadPrio(DVDFileInfo* info, void* addr, s32 length, s32 offset, s32) {
    forget_cancel(info);
    return do_read(info, addr, length, offset);
}

int DVDGetDriveStatus() { return 0; }
// The command block is the first member of DVDFileInfo.
int DVDCancel(void* block) {
    for (size_t i = 0; i < g_queue.size(); ++i) {
        if (static_cast<void*>(g_queue[i].info) != block) continue;
        const Request r = g_queue[i];
        g_queue.erase(g_queue.begin() + static_cast<std::ptrdiff_t>(i));
        cancel_request(r);
        break;
    }
    return 0;
}
int DVDGetCommandBlockStatus(const void* block) {
    for (const Request& r : g_queue)
        if (static_cast<const void*>(r.info) == block) return 1;  // busy
    for (const void* b : g_canceled)
        if (b == block) return 10;  // DVD_STATE_CANCELED
    return 0;
}
int DVDCancelAll() {
    // Reads queued by the callbacks are cancelled too, as on the console.
    while (!g_queue.empty()) {
        const Request r = g_queue.front();
        g_queue.pop_front();
        cancel_request(r);
    }
    return 0;
}
int DVDCheckDisk() { return 1; }

void dvd_process() {
    // Callbacks may queue follow-up reads; complete them in the same retrace.
    int guard = 0;
    while (!g_queue.empty() && guard++ < 100000) {
        Request r = g_queue.front();
        g_queue.pop_front();
        s32 result = do_read(r.info, r.addr, r.length, r.offset);
        if (r.callback) r.callback(result, r.info);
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
