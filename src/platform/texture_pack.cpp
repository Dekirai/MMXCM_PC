// HD texture packs and texture dumping in Dolphin's custom texture format (texture_pack.h).
#include "platform/texture_pack.h"

#include "common/log.h"
#include "platform/host.h"
#include "platform/png.h"

// xxHash (BSD 2-clause) as Zstandard ships it, compiled into mmxcm_zstd (ZSTD_XXH64)
#include "common/xxhash.h"

#include <algorithm>
#include <cctype>
#include <condition_variable>
#include <cstdio>
#include <cstring>
#include <deque>
#include <exception>
#include <fstream>
#include <list>
#include <mutex>
#include <new>
#include <system_error>
#include <thread>
#include <unordered_map>
#include <unordered_set>

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

namespace texture_pack {
namespace {

constexpr size_t kCacheBudget = 256u << 20;  // decoded pack images kept for later uses (bytes)
// ... and when this 32-bit process has less address space left than kLowSpace (large packs at a high
// internal resolution: the graphics driver needs room, too)
constexpr size_t kLowSpaceBudget = 64u << 20;
constexpr u64 kLowSpace = 1ull << 30;
// ... of which images a texture was drawn with may take this much against images that were only
// offered: a large pack has many of those in every area, and most of them are never drawn
constexpr size_t drawn_share(size_t budget) { return budget / 4 * 3; }
constexpr size_t kDecodeBudget = 96u << 20;  // images the workers decode at the same time (bytes; one always)

constexpr size_t kDiscardBytes = 1u << 20;   // larger images are freed by a worker

struct DiskFile {
    std::filesystem::path path;
    bool arbitrary = false;  // "_arb" in the file name
    bool used = false;       // a texture was drawn with it
    bool read = false;       // decoded at least once
};

std::string g_gameId = "GXRP08";
bool g_packOn = false, g_dumpOn = false;
u32 g_generation = 0;
std::unordered_map<std::string, DiskFile> g_files;  // lowercase name without .png and "_arb" -> file
std::vector<std::filesystem::path> g_dirs;          // the folders read
std::string g_status = "Off";

// decoded images by name, in two lists (least recently used at the front): the drawn ones up to their
// share, and the others with the drawn ones beyond it, which make room first
struct Cached {
    std::shared_ptr<const Image> image;
    std::list<std::string>::iterator lru;
    bool drawn = false;  // in g_lruDrawn
};
std::unordered_map<std::string, Cached> g_cache;
std::list<std::string> g_lru, g_lruDrawn;
size_t g_cacheBytes = 0, g_drawnBytes = 0;  // (the second: of g_lruDrawn's)
std::unordered_set<std::string> g_failed;  // names whose file cannot be used (logged once)
int g_replaced = 0;                        // textures uploaded from the pack
int g_rereads = 0;                         // files drawn before and decoded again

// ---- the workers (texture_pack_async). A job has all a worker needs: it never looks at the state
// above. Rescan starts a new generation, and what is still being read for the old one is dropped.
struct Job {
    std::string key;
    std::filesystem::path path;
    std::vector<std::filesystem::path> mips;  // _mip1, _mip2 ... as far as the pack has them
    bool arbitrary = false;
    int width = 0, height = 0;  // the game's texture
    u32 generation = 0;
    bool wanted = false;  // a draw waits for it
    bool again = false;   // the second try after memory ran out
};
struct Done {
    Job job;
    std::shared_ptr<const Image> image;
    bool noMemory = false;
};
struct NameJob {
    const u8* image = nullptr;
    u32 id = 0;
    Source source{};
    std::vector<u8> pixels, palette;  // source's data, copied
};
struct EditJob {
    u32 id = 0;
    std::shared_ptr<const Image> image;
    Edit edit;
    u32 generation = 0;
    bool again = false;  // the second try after memory ran out
};
struct EditDone {
    EditJob job;  // (its image and edit only when memory ran out)
    std::shared_ptr<const Image> image;
    bool noMemory = false;
};
struct Pool {
    std::mutex mutex;
    std::condition_variable work, space;
    std::deque<NameJob> names;
    std::deque<EditJob> edits;
    std::deque<Job> urgent, later;
    std::vector<Named> named;
    std::vector<EditDone> edited;
    std::vector<Done> done;
    std::vector<std::shared_ptr<const Image>> garbage;  // to be freed
    size_t decoding = 0;  // bytes of the images being decoded
    bool stop = false;
    std::vector<std::thread> threads;
};
Pool* g_pool = nullptr;                      // (ended by shutdown)
std::unordered_set<std::string> g_loading;  // keys on their way through the pool
int g_read = 0, g_atOnce = 0, g_late = 0;    // images read by the workers; textures drawn with their
u64 g_readBytes = 0, g_waitSum = 0;          // image from the start, and after the original (frames)
u32 g_waitMax = 0;

// dumping
std::unordered_set<std::string> g_dumped;  // names written or found in this run
int g_dumpWritten = 0, g_dumpErrors = 0;
bool g_dumpDirMade = false;

std::string lower(std::string s) {
    for (char& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}

std::string utf8(const std::filesystem::path& p) {
    const std::u8string s = p.u8string();
    return std::string(s.begin(), s.end());
}

std::string hex64(u64 v) {
    char text[17];
    std::snprintf(text, sizeof(text), "%016llx", static_cast<unsigned long long>(v));
    return text;
}

// The game ID of the disc (sys/boot.bin), GXRP08 if it cannot be read.
std::string read_game_id() {
    std::ifstream f(host_config().gameRoot / "sys" / "boot.bin", std::ios::binary);
    char id[6] = {};
    if (f.read(id, 6)) {
        std::string s(id, 6);
        if (std::all_of(s.begin(), s.end(), [](char c) { return std::isalnum(static_cast<unsigned char>(c)); }))
            return s;
    }
    return "GXRP08";
}

void drop_images() {
    g_cache.clear();
    g_lru.clear();
    g_lruDrawn.clear();
    g_cacheBytes = g_drawnBytes = 0;
}

void drop_cache() {
    drop_images();
    g_failed.clear();
    g_loading.clear();
    if (!g_pool) return;
    // (an image being decoded is dropped when it is done: its generation is over)
    std::lock_guard<std::mutex> lock(g_pool->mutex);
    g_pool->names.clear();
    g_pool->edits.clear();
    g_pool->urgent.clear();
    g_pool->later.clear();
    g_pool->named.clear();
    g_pool->edited.clear();
    g_pool->done.clear();
}

void scan() {
    const HostConfig& c = host_config();
    g_packOn = c.texturePack;
    g_dumpOn = c.textureDump;
    g_files.clear();
    g_dirs.clear();
    drop_cache();
    if (!g_packOn) {
        g_status = "Off";
        return;
    }
    const std::filesystem::path root = folder();
    // the region's own folder first, then the other release's and the region-free one
    std::string other;
    if (g_gameId.size() == 6) other = g_gameId.substr(0, 3) + (g_gameId[3] == 'P' ? "E" : "P") + g_gameId.substr(4);
    int files = 0, skipped = 0;
    for (const std::string& id : {g_gameId, other, g_gameId.substr(0, 3)}) {
        if (id.empty()) continue;
        const std::filesystem::path dir = root / id;
        std::error_code ec;
        if (!std::filesystem::is_directory(dir, ec)) continue;
        g_dirs.push_back(dir);
        for (auto it = std::filesystem::recursive_directory_iterator(
                 dir, std::filesystem::directory_options::skip_permission_denied, ec);
             !ec && it != std::filesystem::recursive_directory_iterator(); it.increment(ec)) {
            if (!it->is_regular_file(ec)) continue;
            const std::filesystem::path& p = it->path();
            if (lower(utf8(p.extension())) != ".png") continue;
            std::string stem = lower(utf8(p.stem()));
            if (stem.rfind("tex1_", 0) != 0) continue;
            DiskFile f{p};
            if (const size_t arb = stem.rfind("_arb"); arb != std::string::npos) {
                stem.erase(arb, 4);
                f.arbitrary = true;
            }
            if (g_files.emplace(stem, std::move(f)).second) ++files;
            else ++skipped;  // (the same name in an earlier folder wins)
        }
    }
    if (g_dirs.empty()) {
        g_status = "No folder " + g_gameId + " in it";  // (short: the settings menu shows the path above)
        log_info("texture pack: no folder %s", utf8(root / g_gameId).c_str());
        return;
    }
    g_status = std::to_string(files) + (files == 1 ? " texture file" : " texture files");
    for (const auto& d : g_dirs) log_info("texture pack: reading %s", utf8(d).c_str());
    log_info("texture pack: %d files%s", files,
             skipped ? (" (" + std::to_string(skipped) + " with a name found before ignored)").c_str() : "");
}

// Reads one PNG of the pack (false and a warning if it cannot be read).
bool read_png(const std::filesystem::path& path, std::vector<u32>& pixels, int& w, int& h, bool& noMemory) {
    std::string error;
    if (!png_read_rgba(path, pixels, w, h, error, &noMemory)) {
        log_warn("texture pack: %s: %s", utf8(path).c_str(), error.c_str());
        return false;
    }
    return true;
}

Job make_job(const std::string& key, const DiskFile& file, const Name& n) {
    Job j;
    j.key = key;
    j.path = file.path;
    j.arbitrary = file.arbitrary;
    j.width = n.width;
    j.height = n.height;
    j.generation = g_generation;
    for (int level = 1;; ++level) {
        const auto it = g_files.find(key + "_mip" + std::to_string(level));
        if (it == g_files.end()) break;
        j.mips.push_back(it->second.path);
    }
    return j;
}

// Decodes a job's files (any thread; nullptr: it cannot be used, which is logged).
std::shared_ptr<const Image> decode(const Job& j, bool& noMemory) {
    noMemory = false;
    try {
        auto image = std::make_shared<Image>();
        std::vector<u32> level0;
        int w = 0, h = 0;
        if (!read_png(j.path, level0, w, h, noMemory)) return nullptr;
        // the shape must be the original's (the same UV space); a whole multiple is best
        if (static_cast<long long>(w) * j.height != static_cast<long long>(h) * j.width) {
            log_warn("texture pack: %s is %dx%d, not the shape of the game's %dx%d texture: not used",
                     utf8(j.path.filename()).c_str(), w, h, j.width, j.height);
            return nullptr;
        }
        if (w % j.width != 0 || h % j.height != 0)
            log_warn("texture pack: %s is %dx%d, not a whole multiple of %dx%d", utf8(j.path.filename()).c_str(), w, h,
                     j.width, j.height);
        image->width = w;
        image->height = h;
        image->arbitrary = j.arbitrary;
        image->bytes = level0.size() * 4;
        image->levels.push_back(std::move(level0));
        // the pack's own mip levels, as long as each is half the one before
        for (int level = 1; level <= static_cast<int>(j.mips.size()); ++level) {
            const std::filesystem::path& path = j.mips[static_cast<size_t>(level) - 1];
            const int ew = std::max(1, w >> level), eh = std::max(1, h >> level);
            std::vector<u32> pixels;
            int lw = 0, lh = 0;
            if (!read_png(path, pixels, lw, lh, noMemory)) break;
            if (lw != ew || lh != eh) {
                log_warn("texture pack: %s is %dx%d, level %d of a %dx%d image is %dx%d: the levels from here on are "
                         "generated",
                         utf8(path.filename()).c_str(), lw, lh, level, w, h, ew, eh);
                break;
            }
            image->bytes += pixels.size() * 4;
            image->levels.push_back(std::move(pixels));
            if (ew == 1 && eh == 1) break;
        }
        return image;
    } catch (const std::exception& e) {
        log_warn("texture pack: %s: cannot be loaded (%s)", utf8(j.path.filename()).c_str(), e.what());
        noMemory = true;
        return nullptr;
    }
}

void worker(Pool& pool) {
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL);
    std::unique_lock<std::mutex> lock(pool.mutex);
    for (;;) {
        pool.work.wait(lock, [&] {
            return pool.stop || !pool.garbage.empty() || !pool.names.empty() || !pool.edits.empty() ||
                   !pool.urgent.empty() || !pool.later.empty();
        });
        if (pool.stop) return;
        if (!pool.garbage.empty()) {
            std::vector<std::shared_ptr<const Image>> garbage;
            garbage.swap(pool.garbage);
            lock.unlock();
            garbage.clear();
            lock.lock();
            continue;
        }
        if (!pool.names.empty()) {
            const NameJob j = std::move(pool.names.front());
            pool.names.pop_front();
            lock.unlock();
            Named n{j.image, j.id, name(j.source)};
            lock.lock();
            pool.named.push_back(std::move(n));
            continue;
        }
        if (!pool.edits.empty()) {
            EditDone d;
            d.job = std::move(pool.edits.front());
            pool.edits.pop_front();
            lock.unlock();
            d.image = d.job.edit.run(*d.job.image, d.noMemory);
            if (!d.noMemory) {
                d.job.image.reset();
                d.job.edit = {};
            }
            lock.lock();
            pool.edited.push_back(std::move(d));
            continue;
        }
        std::deque<Job>& queue = pool.urgent.empty() ? pool.later : pool.urgent;
        Done d;
        d.job = std::move(queue.front());
        queue.pop_front();
        lock.unlock();
        // (the size from the file's header: images are decoded at the same time only as far as their
        // memory stays within kDecodeBudget)
        u32 w = 0, h = 0;
        png_read_size(d.job.path, w, h);
        const u64 pixels = std::min<u64>(static_cast<u64>(w) * h, 1ull << 26);
        const size_t bytes = static_cast<size_t>(pixels * 4 + (d.job.mips.empty() ? 0 : pixels * 4 / 3));
        lock.lock();
        pool.space.wait(lock, [&] { return pool.stop || !pool.decoding || pool.decoding + bytes <= kDecodeBudget; });
        if (pool.stop) return;
        pool.decoding += bytes;
        lock.unlock();
        d.image = decode(d.job, d.noMemory);
        lock.lock();
        pool.decoding -= bytes;
        pool.space.notify_all();
        pool.done.push_back(std::move(d));
    }
}

// (made for the first job)
Pool& pool() {
    if (!g_pool) {
        g_pool = new Pool;
        // (up to 3 workers; two processors are left to the game and the graphics driver)
        const unsigned cores = std::thread::hardware_concurrency();
        const unsigned count = std::clamp(cores, 3u, 5u) - 2;
        try {
            for (unsigned i = 0; i < count; ++i) g_pool->threads.emplace_back(worker, std::ref(*g_pool));
        } catch (const std::system_error& e) {
            log_warn("texture pack: %d of %u worker threads started (%s)", static_cast<int>(g_pool->threads.size()),
                     count, e.what());
        }
    }
    return *g_pool;
}

void submit(Job job) {
    Pool& p = pool();
    {
        std::lock_guard<std::mutex> lock(p.mutex);
        (job.wanted ? p.urgent : p.later).push_back(std::move(job));
    }
    p.work.notify_one();
}

size_t cache_budget() {
    MEMORYSTATUSEX m{};
    m.dwLength = sizeof(m);
    return GlobalMemoryStatusEx(&m) && m.ullAvailVirtual < kLowSpace ? kLowSpaceBudget : kCacheBudget;
}

// A cached image is used: the last of its list to go, of the drawn ones' when a texture is drawn with it.
void touch(Cached& c, bool isDrawn) {
    if (isDrawn && !c.drawn) g_drawnBytes += c.image->bytes;
    std::list<std::string>& from = c.drawn ? g_lruDrawn : g_lru;
    c.drawn |= isDrawn;
    std::list<std::string>& to = c.drawn ? g_lruDrawn : g_lru;
    to.splice(to.end(), from, c.lru);
    // (beyond their share the drawn ones used longest ago wait with the others, as the last to go)
    const size_t share = drawn_share(kCacheBudget);
    while (g_drawnBytes > share && g_lruDrawn.size() > 1) {
        Cached& old = g_cache.find(g_lruDrawn.front())->second;
        old.drawn = false;
        g_drawnBytes -= old.image->bytes;
        g_lru.splice(g_lru.end(), g_lruDrawn, old.lru);
    }
}

// Keeps a decoded image for later uses while the cache has room (the least recently used ones go
// first; an image larger than the whole budget is not kept and leaves the others alone, and one that
// was only offered leaves the drawn ones alone).
void keep(const std::string& key, const std::shared_ptr<const Image>& image, bool isDrawn) {
    const size_t budget = cache_budget();
    if (image->bytes > budget || g_cache.count(key)) return;
    if (!isDrawn && image->bytes + std::min(g_drawnBytes, drawn_share(budget)) > budget) return;
    while (!g_cache.empty() && g_cacheBytes + image->bytes > budget) {
        std::list<std::string>& list = g_lru.empty() ? g_lruDrawn : g_lru;
        const auto old = g_cache.find(list.front());
        const size_t bytes = old->second.image->bytes;
        g_cacheBytes -= bytes;
        if (old->second.drawn) g_drawnBytes -= bytes;
        // (with little address space left the room is needed now)
        if (budget == kCacheBudget) discard(std::move(old->second.image));
        g_cache.erase(old);
        list.pop_front();
    }
    g_lru.push_back(key);
    g_cacheBytes += image->bytes;
    Cached& c = g_cache[key] = {image, std::prev(g_lru.end())};
    if (isDrawn) touch(c, true);
}

// The file for a texture: under its full name, or with "$" for the TLUT hash (end(): none).
std::unordered_map<std::string, DiskFile>::iterator file_of(const Name& n, const std::string*& key) {
    key = &n.full;
    auto file = g_files.find(n.full);
    if (file == g_files.end() && !n.wildcard.empty()) {
        file = g_files.find(n.wildcard);
        key = &n.wildcard;
    }
    return file;
}

void note_read(DiskFile& file) {
    if (file.read && file.used) ++g_rereads;
    file.read = true;
}

}  // namespace

void init() {
    const HostConfig& c = host_config();
    if (!c.texturePack && !c.textureDump) return;  // (the default: nothing is read)
    g_gameId = read_game_id();
    ++g_generation;
    scan();
}

void rescan() {
    g_gameId = read_game_id();
    ++g_generation;
    // (dumping again checks which files are there: some may have been moved out meanwhile)
    g_dumped.clear();
    g_dumpDirMade = false;
    scan();
}

void shutdown() {
    if (g_packOn && !g_files.empty()) {
        int used = 0;
        for (const auto& [name, f] : g_files) used += f.used ? 1 : 0;
        log_info("texture pack: %d of %d files used (%d unused), %d textures replaced, %d drawn images decoded again "
                 "after the cache dropped them", used,
                 static_cast<int>(g_files.size()), static_cast<int>(g_files.size()) - used, g_replaced, g_rereads);
    }
    if (g_pool) {
        // the workers end with the image they are at
        {
            std::lock_guard<std::mutex> lock(g_pool->mutex);
            g_pool->stop = true;
        }
        g_pool->work.notify_all();
        g_pool->space.notify_all();
        for (std::thread& t : g_pool->threads) t.join();
        delete g_pool;
        g_pool = nullptr;
        log_info("texture pack: %d images (%.0f MB) read in the background; %d textures had theirs at their first "
                 "draw, %d were drawn with the original pixels before (%.1f frames on average, at most %u)",
                 g_read, static_cast<double>(g_readBytes) / 1048576.0, g_atOnce, g_late,
                 g_late ? static_cast<double>(g_waitSum) / g_late : 0.0, g_waitMax);
    }
    if (g_dumpOn || g_dumpWritten)
        log_info("texture dump: %d new files in %s%s", g_dumpWritten, utf8(dump_folder()).c_str(),
                 g_dumpErrors ? (", " + std::to_string(g_dumpErrors) + " could not be written").c_str() : "");
}

std::filesystem::path folder() {
    const HostConfig& c = host_config();
    if (c.textureFolder.empty()) return host_exe_dir() / "textures";
    const std::filesystem::path p(std::u8string(c.textureFolder.begin(), c.textureFolder.end()));
    return p.is_absolute() ? p : host_exe_dir() / p;
}

std::filesystem::path dump_folder() { return host_exe_dir() / "textures_dump" / g_gameId; }

std::string status() {
    if (!g_packOn || g_files.empty()) return g_status;
    int used = 0;
    for (const auto& [name, f] : g_files) used += f.used ? 1 : 0;
    return g_status + ", " + std::to_string(used) + " in use so far";
}

std::string dump_status() {
    if (!g_dumpOn) return g_dumpWritten ? std::to_string(g_dumpWritten) + " textures dumped" : "Off";
    return std::to_string(g_dumpWritten) + " new textures written";
}

const std::string& game_id() { return g_gameId; }

u32 generation() { return g_generation; }

bool active() { return (g_packOn && !g_files.empty()) || g_dumpOn; }

bool dumping() { return g_dumpOn; }

Name name(const Source& s) {
    Name n;
    n.width = s.width;
    n.height = s.height;
    // the palette range the texels use (Dolphin: TextureInfo::CalculateTextureName)
    const u8* lut = nullptr;
    size_t lutSize = 0;
    if (s.tlut && (s.format == 8 || s.format == 9 || s.format == 10)) {
        u32 lo = 0xFFFF, hi = 0;
        const u8* p = s.image;
        if (s.format == 8) {  // CI4: both nibbles of every byte
            for (u32 i = 0; i < s.byteSize; ++i) {
                const u32 a = p[i] >> 4, b = p[i] & 15;
                lo = std::min({lo, a, b});
                hi = std::max({hi, a, b});
            }
        } else if (s.format == 9) {  // CI8
            for (u32 i = 0; i < s.byteSize; ++i) {
                lo = std::min<u32>(lo, p[i]);
                hi = std::max<u32>(hi, p[i]);
            }
        } else {  // CI14X2: big-endian 16-bit texels, 14-bit indices
            for (u32 i = 0; i + 1 < s.byteSize; i += 2) {
                const u32 v = ((static_cast<u32>(p[i]) << 8) | p[i + 1]) & 0x3FFF;
                lo = std::min(lo, v);
                hi = std::max(hi, v);
            }
        }
        if (lo <= hi) {
            lut = s.tlut + 2 * lo;
            lutSize = 2 * (hi + 1 - lo);
        }
    }
    const std::string base = "tex1_" + std::to_string(s.width) + "x" + std::to_string(s.height) +
                             (s.mipmapped ? "_m_" : "_") + hex64(XXH64(s.image, s.byteSize, 0));
    const std::string format = "_" + std::to_string(s.format);
    n.full = lutSize ? base + "_" + hex64(XXH64(lut, lutSize, 0)) + format : base + format;
    if (lutSize) n.wildcard = base + "_$" + format;
    return n;
}

std::shared_ptr<const Image> find(const Name& n) {
    std::string key;
    const Lookup found = lookup(n, key);
    if (found == Lookup::kNone) return nullptr;
    std::shared_ptr<const Image> image = cached(key);
    if (!image) {
        DiskFile& file = g_files.find(key)->second;
        bool noMemory = false;
        image = decode(make_job(key, file, n), noMemory);
        if (!image) {
            g_failed.insert(key);
            return nullptr;
        }
        note_read(file);
        keep(key, image, true);
    }
    note_used(key, image->width, image->height, static_cast<int>(image->levels.size()), 0);
    return image;
}

bool async() {
    // (no thread could be started: read where the texture is drawn)
    if (g_pool && g_pool->threads.empty()) return false;
    return g_packOn && !g_files.empty() && host_config().texturePackAsync;
}

Lookup lookup(const Name& n, std::string& key) {
    if (!g_packOn || g_files.empty()) return Lookup::kNone;
    const std::string* name = nullptr;
    if (file_of(n, name) == g_files.end()) return Lookup::kNone;
    key = *name;
    if (g_cache.count(key)) return Lookup::kCached;
    return g_failed.count(key) ? Lookup::kNone : Lookup::kFile;
}

std::shared_ptr<const Image> cached(const std::string& key) {
    const auto it = g_cache.find(key);
    if (it == g_cache.end()) return nullptr;
    touch(it->second, false);
    return it->second.image;
}

bool drawn(const std::string& key) {
    const auto file = g_files.find(key);
    return file != g_files.end() && file->second.used;
}

void load(const std::string& key, const Name& n, bool urgent) {
    const auto file = g_files.find(key);
    if (file == g_files.end() || !g_loading.insert(key).second) return;
    Job job = make_job(key, file->second, n);
    job.wanted = urgent;
    submit(std::move(job));
}

void hurry(const std::string& key) {
    if (!g_pool || !g_loading.count(key)) return;
    std::lock_guard<std::mutex> lock(g_pool->mutex);
    std::deque<Job>& later = g_pool->later;
    const auto it = std::find_if(later.begin(), later.end(), [&](const Job& j) { return j.key == key; });
    if (it == later.end()) return;  // (being decoded)
    it->wanted = true;
    g_pool->urgent.push_back(std::move(*it));
    later.erase(it);
}

void discard(std::shared_ptr<const Image> image) {
    if (!image || !g_pool || g_pool->threads.empty() || image->bytes < kDiscardBytes) return;
    {
        std::lock_guard<std::mutex> lock(g_pool->mutex);
        g_pool->garbage.push_back(std::move(image));
    }
    g_pool->work.notify_one();
}

void collect(std::vector<Loaded>& out) {
    if (!g_pool) return;
    std::vector<Done> done;
    {
        std::lock_guard<std::mutex> lock(g_pool->mutex);
        done.swap(g_pool->done);
    }
    for (Done& d : done) {
        if (d.job.generation != g_generation) continue;  // (read before a rescan)
        if (!d.image && d.noMemory && !d.job.again) {
            // once more with the memory of the cached images
            drop_images();
            d.job.again = d.job.wanted = true;
            submit(std::move(d.job));
            continue;
        }
        g_loading.erase(d.job.key);
        if (d.image) {
            DiskFile& file = g_files.find(d.job.key)->second;
            note_read(file);
            ++g_read;
            g_readBytes += d.image->bytes;
            keep(d.job.key, d.image, d.job.wanted || file.used);
        } else {
            g_failed.insert(d.job.key);
        }
        out.push_back({std::move(d.job.key), std::move(d.image)});
    }
}

void name_later(u32 id, const Source& s, u32 tlutBytes) try {
    NameJob j;
    j.image = s.image;
    j.id = id;
    j.source = s;
    j.pixels.assign(s.image, s.image + s.byteSize);
    j.source.image = j.pixels.data();
    if (s.tlut) {
        // (every entry a texel can name; none is read beyond the palette's own)
        const u32 most = s.format == 8 ? 32 : s.format == 9 ? 512 : 32768;
        j.palette.assign(s.tlut, s.tlut + std::min(tlutBytes, most));
        j.palette.resize(most);
        j.source.tlut = j.palette.data();
    }
    Pool& p = pool();
    {
        std::lock_guard<std::mutex> lock(p.mutex);
        p.names.push_back(std::move(j));
    }
    p.work.notify_one();
} catch (const std::bad_alloc&) {
    // (no memory for the copy: its first draw asks for the image)
}

void collect_names(std::vector<Named>& out) {
    if (!g_pool) return;
    std::lock_guard<std::mutex> lock(g_pool->mutex);
    out.swap(g_pool->named);
}

void edit_later(u32 id, std::shared_ptr<const Image> image, const Edit& edit) {
    Pool& p = pool();
    {
        std::lock_guard<std::mutex> lock(p.mutex);
        p.edits.push_back({id, std::move(image), edit, g_generation});
    }
    p.work.notify_one();
}

void collect_edited(std::vector<Edited>& out) {
    if (!g_pool) return;
    std::vector<EditDone> done;
    {
        std::lock_guard<std::mutex> lock(g_pool->mutex);
        done.swap(g_pool->edited);
    }
    for (EditDone& d : done) {
        if (d.job.generation != g_generation) continue;  // (begun before a rescan)
        if (d.noMemory && !d.job.again) {
            // once more with the memory of the cached images
            drop_images();
            d.job.again = true;
            {
                std::lock_guard<std::mutex> lock(g_pool->mutex);
                g_pool->edits.push_back(std::move(d.job));
            }
            g_pool->work.notify_one();
            continue;
        }
        out.push_back({d.job.id, std::move(d.image), d.noMemory});
    }
}

void note_used(const std::string& key, int width, int height, int levels, u32 waited) {
    ++g_replaced;
    if (waited) {
        ++g_late;
        g_waitSum += waited;
        g_waitMax = std::max(g_waitMax, waited);
    } else {
        ++g_atOnce;
    }
    if (const auto it = g_cache.find(key); it != g_cache.end()) touch(it->second, true);
    const auto file = g_files.find(key);
    if (file == g_files.end() || file->second.used) return;
    file->second.used = true;
    for (int level = 1; level < levels; ++level)
        if (const auto mip = g_files.find(key + "_mip" + std::to_string(level)); mip != g_files.end())
            mip->second.used = true;
    log_info("texture pack: %s (%dx%d, %d level%s)", utf8(file->second.path.filename()).c_str(), width, height, levels,
             levels == 1 ? "" : "s");
}

void dump(const Name& n, int level, const u32* rgba, int w, int h) {
    if (!g_dumpOn) return;
    const std::string stem = level ? n.full + "_mip" + std::to_string(level) : n.full;
    if (!g_dumped.insert(stem).second) return;
    const std::filesystem::path dir = dump_folder();
    std::error_code ec;
    if (!g_dumpDirMade) {
        std::filesystem::create_directories(dir, ec);
        g_dumpDirMade = true;
    }
    const std::filesystem::path path = dir / (stem + ".png");
    if (std::filesystem::exists(path, ec)) return;  // (an earlier run wrote it)
    if (png_write_rgba_z(path, reinterpret_cast<const u8*>(rgba), w, h, 6)) {
        ++g_dumpWritten;
    } else if (g_dumpErrors++ == 0) {
        log_warn("texture dump: cannot write %s", utf8(path).c_str());
    }
}

}  // namespace texture_pack
