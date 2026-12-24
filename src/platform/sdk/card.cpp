// Memory card (CARD library) on host files: slot A holds a 59-block card
// whose files live in save/cardA/, slot B is empty. Asynchronous calls finish
// at the next retrace and then run their callback, like the hardware; with
// dvd_timing at the first retrace after the card's transfers would be done.
#include "platform/sdk/dolphin.h"

#include "common/log.h"
#include "platform/achievements.h"
#include "platform/host.h"
#include "platform/challenge.h"
#include "platform/equip_sets.h"
#include "platform/leave_game.h"
#include "platform/randomizer.h"
#include "platform/run_code.h"

#include <algorithm>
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
    u64 due;  // emulated time the operation's transfers end
};
std::deque<Pending> g_pending;

// Transfer times (dvd_timing). The CARD library moves data over EXI in DMA
// transfers whose completion interrupt arrives after the data: reads in
// 512-byte segments, writes in 128-byte pages after erasing each 8 KiB
// sector. The rates are Dolphin's memory card timing (reads 512 KiB/s,
// writes 96.125 KiB/s, counted in whole CPU cycles per byte); the erase and
// program waits (about 10 us each) and the unlock handshake a real card
// needs at its first mount after power-on (Dolphin's card starts unlocked)
// are left out.
constexpr u64 kCpuClock = 486000000;
constexpr u64 kReadCyclesPerByte = kCpuClock / (512 * 1024);
constexpr u64 kWriteCyclesPerByte = kCpuClock / static_cast<u64>(96.125 * 1024);
constexpr u64 kSystemBlocks = 5;  // header, two directories, two block allocation tables
u64 g_cardFree = 0;                // emulated time the card finishes its last operation

u64 round_up(u64 n, u64 to) { return (n + to - 1) / to * to; }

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

// Queues the result of an asynchronous call; readBytes / writeBytes are the
// card transfers the console makes for it.
s32 finish(s32 chan, s32 result, CARDCallback cb, u64 readBytes = 0, u64 writeBytes = 0) {
    if (chan < 0 || chan > 1) return CARD_RESULT_FATAL_ERROR;
    g_cards[chan].result = CARD_RESULT_BUSY;
    u64 due = os_emu_time();
    if (host_config().dvdTiming && (readBytes || writeBytes)) {
        const u64 cycles = readBytes * kReadCyclesPerByte + writeBytes * kWriteCyclesPerByte;
        due = std::max(due, g_cardFree) + cycles * OS_TIMER_CLOCK / kCpuClock;
        g_cardFree = due;
    }
    g_pending.push_back({chan, result, cb, due});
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
    // operations finish in order (the CARD library runs one at a time)
    const u64 now = os_emu_time();
    while (!g_pending.empty() && g_pending.front().due <= now) {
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
    // the mount reads the card's system area
    return finish(chan, CARD_RESULT_READY, attach, kSystemBlocks * kBlockSize);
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
    // writes a new system area
    return finish(chan, CARD_RESULT_READY, cb, 0, kSystemBlocks * kBlockSize);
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
    // writes the block allocation table and the directory
    return finish(chan, CARD_RESULT_READY, cb, 0, 2 * kBlockSize);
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
            // writes the directory and the block allocation table
            return finish(chan, CARD_RESULT_READY, cb, 0, 2 * kBlockSize);
        }
    }
    return finish(chan, CARD_RESULT_NOFILE, cb);
}

s32 CARDReadAsync(CARDFileInfo* info, void* addr, s32 length, s32 offset, CARDCallback cb) {
    CardFile* f = file_of(info);
    if (!f) return CARD_RESULT_NOFILE;
    if (offset < 0 || offset + length > static_cast<s32>(f->data.size())) return finish(0, CARD_RESULT_LIMIT, cb);
    std::memcpy(addr, f->data.data() + offset, static_cast<size_t>(length));
    return finish(0, CARD_RESULT_READY, cb, round_up(static_cast<u64>(length), 512));
}

s32 CARDWriteAsync(CARDFileInfo* info, const void* addr, s32 length, s32 offset, CARDCallback cb) {
    CardFile* f = file_of(info);
    if (!f) return CARD_RESULT_NOFILE;
    if (offset < 0 || offset + length > static_cast<s32>(f->data.size())) return finish(0, CARD_RESULT_LIMIT, cb);
    std::memcpy(f->data.data() + offset, addr, static_cast<size_t>(length));
    save_file(*f);
    randomizer::card_written(f->name, offset, addr, length);  // (a randomized game's save is recorded)
    equip_sets::card_written(f->name, offset, addr, length);  // (so are the equipment sets of a save)
    challenge::card_written(f->name, offset, addr, length);   // (and the rules of a challenge run)
    run_code::card_written(f->name, offset, addr, length);    // (and the run's code)
    achievements::card_written(f->name, offset, addr, length);  // (so is the save of a game with a cheat)
    // (a slot behind the 16 KiB of the file's header: the first word of a game's save is 0, stored XOR 0x5A; the slots
    // of a new file are plain zeros)
    if (offset >= 0x4000 && length > 0 && *static_cast<const u8*>(addr) == 0x5A) leave_game::saved();
    // writes the sectors, then the directory (the file's modification time)
    return finish(0, CARD_RESULT_READY, cb, 0, round_up(static_cast<u64>(length), kBlockSize) + kBlockSize);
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
    // writes the directory
    return finish(chan, CARD_RESULT_READY, cb, 0, kBlockSize);
}
