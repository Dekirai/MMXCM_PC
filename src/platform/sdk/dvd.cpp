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

int DVDOpen(const char* fileName, DVDFileInfo* info) {
    std::memset(info, 0, sizeof(*info));
    auto path = host_disc_path(fileName);
    FILE* f = nullptr;
    _wfopen_s(&f, path.wstring().c_str(), L"rb");
    if (!f) {
        log_warn("DVDOpen: cannot open %s", path.string().c_str());
        return 0;
    }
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
    return 1;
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

int DVDReadAsyncPrio(DVDFileInfo* info, void* addr, s32 length, s32 offset, DVDCallback callback, s32) {
    g_queue.push_back(Request{info, addr, length, offset, callback});
    return 1;
}

int DVDReadPrio(DVDFileInfo* info, void* addr, s32 length, s32 offset, s32) {
    return do_read(info, addr, length, offset);
}

int DVDGetDriveStatus() { return 0; }
// The command block is the first member of DVDFileInfo.
int DVDCancel(void* block) {
    for (size_t i = 0; i < g_queue.size(); ++i)
        if (static_cast<void*>(g_queue[i].info) == block) g_queue.erase(g_queue.begin() + static_cast<std::ptrdiff_t>(i--));
    return 0;
}
int DVDGetCommandBlockStatus(const void* block) {
    for (const Request& r : g_queue)
        if (static_cast<const void*>(r.info) == block) return 1;  // busy
    return 0;
}
int DVDCancelAll() {
    g_queue.clear();
    return 1;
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
