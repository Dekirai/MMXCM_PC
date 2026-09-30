// Memory card (CARD library) on host files: slot A holds a 59-block card
// whose files live in save/cardA/, slot B is empty. Asynchronous calls finish
// at the next retrace and then run their callback, like the hardware.
#include "platform/sdk/dolphin.h"

#include "common/log.h"
#include "platform/host.h"

#include <cstdio>
#include <cstring>
#include <deque>
#include <filesystem>
#include <fstream>
#include <string>
#include <system_error>
#include <vector>

namespace fs = std::filesystem;

void* gc_callback(u32 address);

namespace {
constexpr s32 kBlockSize = 8192;
constexpr s32 kUserBlocks = 59;
constexpr s32 kMaxFiles = 127;

struct CardFile {
    std::string name;
    std::vector<u8> data;
    CARDStat stat{};
};

struct Card {
    bool mounted = false;
    s32 result = CARD_RESULT_READY;
    std::vector<CardFile> files;
};
Card g_cards[2];

struct Pending {
    s32 chan;
    s32 result;
    CARDCallback callback;
};
std::deque<Pending> g_pending;

fs::path card_dir() { return host_save_dir() / "cardA"; }

std::string safe_name(const std::string& n) {
    std::string out;
    for (char c : n) out += (std::isalnum(static_cast<unsigned char>(c)) || c == '_' || c == '-') ? c : '_';
    return out;
}

void load_card() {
    Card& c = g_cards[0];
    c.files.clear();
    std::error_code ec;
    fs::create_directories(card_dir(), ec);
    for (const auto& e : fs::directory_iterator(card_dir(), ec)) {
        if (e.path().extension() != ".dat") continue;
        CardFile f;
        std::ifstream in(e.path(), std::ios::binary);
        f.data.assign(std::istreambuf_iterator<char>(in), {});
        std::ifstream st(fs::path(e.path()).replace_extension(".stat"), std::ios::binary);
        st.read(reinterpret_cast<char*>(&f.stat), sizeof(f.stat));
        f.name = f.stat.fileName;
        if (f.name.empty()) f.name = e.path().stem().string();
        c.files.push_back(std::move(f));
    }
}

void save_file(const CardFile& f) {
    std::error_code ec;
    fs::create_directories(card_dir(), ec);
    const fs::path base = card_dir() / safe_name(f.name);
    std::ofstream(fs::path(base).replace_extension(".dat"), std::ios::binary)
        .write(reinterpret_cast<const char*>(f.data.data()), static_cast<std::streamsize>(f.data.size()));
    std::ofstream(fs::path(base).replace_extension(".stat"), std::ios::binary)
        .write(reinterpret_cast<const char*>(&f.stat), sizeof(f.stat));
}

s32 finish(s32 chan, s32 result, CARDCallback cb) {
    if (chan < 0 || chan > 1) return CARD_RESULT_FATAL_ERROR;
    g_cards[chan].result = CARD_RESULT_BUSY;
    g_pending.push_back({chan, result, cb});
    return result < 0 && result != CARD_RESULT_BUSY ? result : CARD_RESULT_READY;
}

CardFile* file_of(const CARDFileInfo* info) {
    if (!info || info->chan != 0) return nullptr;
    auto& files = g_cards[0].files;
    return info->fileNo >= 0 && info->fileNo < static_cast<s32>(files.size()) ? &files[info->fileNo] : nullptr;
}

s32 used_blocks() {
    s32 n = 0;
    for (const auto& f : g_cards[0].files) n += static_cast<s32>((f.data.size() + kBlockSize - 1) / kBlockSize);
    return n;
}
}  // namespace

void card_process() {
    while (!g_pending.empty()) {
        Pending p = g_pending.front();
        g_pending.pop_front();
        g_cards[p.chan].result = p.result;
        if (p.callback) p.callback(p.chan, p.result);
    }
}

void CARDInit() { load_card(); }

s32 CARDGetResultCode(s32 chan) { return (chan == 0 || chan == 1) ? g_cards[chan].result : CARD_RESULT_FATAL_ERROR; }

s32 CARDProbeEx(s32 chan, s32* memSize, s32* sectorSize) {
    if (chan != 0) return CARD_RESULT_NOCARD;
    if (memSize) *memSize = 4;  // Mbit: a 59-block card
    if (sectorSize) *sectorSize = kBlockSize;
    return CARD_RESULT_READY;
}

s32 CARDMountAsync(s32 chan, void*, CARDCallback, CARDCallback attach) {
    if (chan != 0) return CARD_RESULT_NOCARD;
    load_card();
    g_cards[0].mounted = true;
    return finish(chan, CARD_RESULT_READY, attach);
}

s32 CARDUnmount(s32 chan) {
    if (chan != 0) return CARD_RESULT_NOCARD;
    g_cards[0].mounted = false;
    return CARD_RESULT_READY;
}

s32 CARDCheckAsync(s32 chan, CARDCallback cb) {
    return chan == 0 ? finish(chan, CARD_RESULT_READY, cb) : CARD_RESULT_NOCARD;
}

s32 CARDFormatAsync(s32 chan, CARDCallback cb) {
    if (chan != 0) return CARD_RESULT_NOCARD;
    std::error_code ec;
    for (const auto& f : g_cards[0].files) {
        const fs::path base = card_dir() / safe_name(f.name);
        fs::remove(fs::path(base).replace_extension(".dat"), ec);
        fs::remove(fs::path(base).replace_extension(".stat"), ec);
    }
    g_cards[0].files.clear();
    return finish(chan, CARD_RESULT_READY, cb);
}

s32 CARDFreeBlocks(s32 chan, s32* bytesFree, s32* filesFree) {
    if (chan != 0) return CARD_RESULT_NOCARD;
    if (bytesFree) *bytesFree = (kUserBlocks - used_blocks()) * kBlockSize;
    if (filesFree) *filesFree = kMaxFiles - static_cast<s32>(g_cards[0].files.size());
    return CARD_RESULT_READY;
}

s32 CARDOpen(s32 chan, const char* fileName, CARDFileInfo* info) {
    if (chan != 0) return CARD_RESULT_NOCARD;
    auto& files = g_cards[0].files;
    for (s32 i = 0; i < static_cast<s32>(files.size()); ++i) {
        if (files[i].name == fileName) {
            info->chan = chan;
            info->fileNo = i;
            info->offset = 0;
            info->length = static_cast<s32>(files[i].data.size());
            info->iBlock = 0;
            return CARD_RESULT_READY;
        }
    }
    return CARD_RESULT_NOFILE;
}

s32 CARDClose(CARDFileInfo* info) {
    if (info) info->chan = -1;
    return CARD_RESULT_READY;
}

s32 CARDCreateAsync(s32 chan, const char* fileName, u32 size, CARDFileInfo* info, CARDCallback cb) {
    if (chan != 0) return CARD_RESULT_NOCARD;
    if (std::strlen(fileName) > 32) return CARD_RESULT_NAMETOOLONG;
    auto& files = g_cards[0].files;
    for (const auto& f : files)
        if (f.name == fileName) return finish(chan, CARD_RESULT_EXIST, cb);
    const s32 blocks = static_cast<s32>((size + kBlockSize - 1) / kBlockSize);
    if (used_blocks() + blocks > kUserBlocks) return finish(chan, CARD_RESULT_INSSPACE, cb);
    CardFile f;
    f.name = fileName;
    f.data.assign(static_cast<size_t>(blocks) * kBlockSize, 0);
    std::strncpy(f.stat.fileName, fileName, sizeof(f.stat.fileName) - 1);
    f.stat.length = static_cast<u32>(f.data.size());
    files.push_back(f);
    save_file(files.back());
    info->chan = chan;
    info->fileNo = static_cast<s32>(files.size()) - 1;
    info->offset = 0;
    info->length = static_cast<s32>(f.data.size());
    info->iBlock = 0;
    return finish(chan, CARD_RESULT_READY, cb);
}

s32 CARDDeleteAsync(s32 chan, const char* fileName, CARDCallback cb) {
    if (chan != 0) return CARD_RESULT_NOCARD;
    auto& files = g_cards[0].files;
    for (size_t i = 0; i < files.size(); ++i) {
        if (files[i].name == fileName) {
            std::error_code ec;
            const fs::path base = card_dir() / safe_name(files[i].name);
            fs::remove(fs::path(base).replace_extension(".dat"), ec);
            fs::remove(fs::path(base).replace_extension(".stat"), ec);
            files.erase(files.begin() + static_cast<std::ptrdiff_t>(i));
            return finish(chan, CARD_RESULT_READY, cb);
        }
    }
    return finish(chan, CARD_RESULT_NOFILE, cb);
}

s32 CARDReadAsync(CARDFileInfo* info, void* addr, s32 length, s32 offset, CARDCallback cb) {
    CardFile* f = file_of(info);
    if (!f) return CARD_RESULT_NOFILE;
    if (offset < 0 || offset + length > static_cast<s32>(f->data.size())) return finish(0, CARD_RESULT_LIMIT, cb);
    std::memcpy(addr, f->data.data() + offset, static_cast<size_t>(length));
    return finish(0, CARD_RESULT_READY, cb);
}

s32 CARDWriteAsync(CARDFileInfo* info, const void* addr, s32 length, s32 offset, CARDCallback cb) {
    CardFile* f = file_of(info);
    if (!f) return CARD_RESULT_NOFILE;
    if (offset < 0 || offset + length > static_cast<s32>(f->data.size())) return finish(0, CARD_RESULT_LIMIT, cb);
    std::memcpy(f->data.data() + offset, addr, static_cast<size_t>(length));
    save_file(*f);
    return finish(0, CARD_RESULT_READY, cb);
}

s32 CARDGetStatus(s32 chan, s32 fileNo, CARDStat* stat) {
    if (chan != 0) return CARD_RESULT_NOCARD;
    auto& files = g_cards[0].files;
    if (fileNo < 0 || fileNo >= static_cast<s32>(files.size())) return CARD_RESULT_NOFILE;
    *stat = files[fileNo].stat;
    return CARD_RESULT_READY;
}

s32 CARDSetStatusAsync(s32 chan, s32 fileNo, CARDStat* stat, CARDCallback cb) {
    if (chan != 0) return CARD_RESULT_NOCARD;
    auto& files = g_cards[0].files;
    if (fileNo < 0 || fileNo >= static_cast<s32>(files.size())) return finish(chan, CARD_RESULT_NOFILE, cb);
    const std::string name = files[fileNo].name;
    files[fileNo].stat = *stat;
    std::strncpy(files[fileNo].stat.fileName, name.c_str(), sizeof(stat->fileName) - 1);
    save_file(files[fileNo]);
    return finish(chan, CARD_RESULT_READY, cb);
}

// ------------------------------------------------------------------ gba
// No Game Boy Advance is ever connected.

void GBAInit() {}
s32 GBAGetStatus(s32, u8* status) {
    if (status) *status = 0;
    return GBA_NOT_READY;
}
s32 GBAGetProcessStatus(s32, u8* percent) {
    if (percent) *percent = 0;
    return GBA_NOT_READY;
}
s32 GBAReset(s32, u8*) { return GBA_NOT_READY; }
s32 GBARead(s32, u8*, u8*) { return GBA_NOT_READY; }
s32 GBAWrite(s32, u8*, u8*) { return GBA_NOT_READY; }
s32 GBAJoyBootAsync(s32, s32, s32, u8*, u32, u8*, GBACallback) { return GBA_NOT_READY; }
