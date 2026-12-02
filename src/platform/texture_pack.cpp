// HD texture packs and texture dumping in Dolphin's custom texture format (texture_pack.h).
#include "platform/texture_pack.h"

#include "common/log.h"
#include "platform/host.h"
#include "platform/png.h"

// xxHash (BSD 2-clause) as Zstandard ships it, compiled into mmxcm_zstd (ZSTD_XXH64)
#include "common/xxhash.h"

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstring>
#include <exception>
#include <fstream>
#include <list>
#include <unordered_map>
#include <unordered_set>

namespace texture_pack {
namespace {

constexpr size_t kCacheBudget = 256u << 20;  // decoded pack images kept for later uses (bytes)

struct DiskFile {
    std::filesystem::path path;
    bool arbitrary = false;  // "_arb" in the file name
    bool used = false;       // loaded at least once
};

std::string g_gameId = "GXRP08";
bool g_packOn = false, g_dumpOn = false;
u32 g_generation = 0;
std::unordered_map<std::string, DiskFile> g_files;  // lowercase name without .png and "_arb" -> file
std::vector<std::filesystem::path> g_dirs;          // the folders read
std::string g_status = "Off";

// decoded images by name (least recently used at the front)
struct Cached {
    std::shared_ptr<const Image> image;
    std::list<std::string>::iterator lru;
};
std::unordered_map<std::string, Cached> g_cache;
std::list<std::string> g_lru;
size_t g_cacheBytes = 0;
std::unordered_set<std::string> g_failed;  // names whose file cannot be used (logged once)
int g_loads = 0, g_replaced = 0;           // files read, textures uploaded from the pack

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

void drop_cache() {
    g_cache.clear();
    g_lru.clear();
    g_cacheBytes = 0;
    g_failed.clear();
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
        g_status = "No folder " + utf8(root / g_gameId);
        log_info("texture pack: no folder %s", utf8(root / g_gameId).c_str());
        return;
    }
    g_status = std::to_string(files) + (files == 1 ? " texture file" : " texture files");
    for (const auto& d : g_dirs) log_info("texture pack: reading %s", utf8(d).c_str());
    log_info("texture pack: %d files%s", files,
             skipped ? (" (" + std::to_string(skipped) + " with a name found before ignored)").c_str() : "");
}

// Reads one PNG of the pack (false and a warning if it cannot be read).
bool read_png(const std::filesystem::path& path, std::vector<u32>& pixels, int& w, int& h) {
    std::string error;
    if (!png_read_rgba(path, pixels, w, h, error)) {
        log_warn("texture pack: %s: %s", utf8(path).c_str(), error.c_str());
        return false;
    }
    return true;
}

std::shared_ptr<const Image> load(const std::string& key, const DiskFile& file, const Name& n) {
    auto image = std::make_shared<Image>();
    std::vector<u32> level0;
    int w = 0, h = 0;
    if (!read_png(file.path, level0, w, h)) return nullptr;
    // the shape must be the original's (the same UV space); a whole multiple is best
    if (static_cast<long long>(w) * n.height != static_cast<long long>(h) * n.width) {
        log_warn("texture pack: %s is %dx%d, not the shape of the game's %dx%d texture: not used",
                 utf8(file.path.filename()).c_str(), w, h, n.width, n.height);
        return nullptr;
    }
    if (w % n.width != 0 || h % n.height != 0)
        log_warn("texture pack: %s is %dx%d, not a whole multiple of %dx%d", utf8(file.path.filename()).c_str(), w,
                 h, n.width, n.height);
    image->width = w;
    image->height = h;
    image->arbitrary = file.arbitrary;
    image->bytes = level0.size() * 4;
    image->levels.push_back(std::move(level0));
    // the pack's own mip levels, as long as each is half the one before
    for (int level = 1;; ++level) {
        const auto it = g_files.find(key + "_mip" + std::to_string(level));
        if (it == g_files.end()) break;
        const int ew = std::max(1, w >> level), eh = std::max(1, h >> level);
        std::vector<u32> pixels;
        int lw = 0, lh = 0;
        if (!read_png(it->second.path, pixels, lw, lh)) break;
        if (lw != ew || lh != eh) {
            log_warn("texture pack: %s is %dx%d, level %d of a %dx%d image is %dx%d: the levels from here on are "
                     "generated",
                     utf8(it->second.path.filename()).c_str(), lw, lh, level, w, h, ew, eh);
            break;
        }
        it->second.used = true;
        image->bytes += pixels.size() * 4;
        image->levels.push_back(std::move(pixels));
        if (ew == 1 && eh == 1) break;
    }
    return image;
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
        log_info("texture pack: %d of %d files used (%d unused), %d textures replaced", used,
                 static_cast<int>(g_files.size()), static_cast<int>(g_files.size()) - used, g_replaced);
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
    if (!g_packOn || g_files.empty()) return nullptr;
    const std::string* key = &n.full;
    auto file = g_files.find(n.full);
    if (file == g_files.end() && !n.wildcard.empty()) {
        file = g_files.find(n.wildcard);
        key = &n.wildcard;
    }
    if (file == g_files.end()) return nullptr;
    if (const auto it = g_cache.find(*key); it != g_cache.end()) {
        g_lru.splice(g_lru.end(), g_lru, it->second.lru);
        ++g_replaced;
        return it->second.image;
    }
    if (g_failed.count(*key)) return nullptr;
    std::shared_ptr<const Image> image;
    try {
        image = load(*key, file->second, n);
    } catch (const std::exception& e) {  // (memory: the levels of a very large image)
        log_warn("texture pack: %s: cannot be loaded (%s)", utf8(file->second.path.filename()).c_str(), e.what());
    }
    if (!image) {
        g_failed.insert(*key);
        return nullptr;
    }
    ++g_loads;
    ++g_replaced;
    if (!file->second.used)
        log_info("texture pack: %s (%dx%d, %d level%s)", utf8(file->second.path.filename()).c_str(), image->width,
                 image->height, static_cast<int>(image->levels.size()), image->levels.size() == 1 ? "" : "s");
    file->second.used = true;
    // keep it for later uses while the cache has room (the least recently used ones go first; an
    // image larger than the whole budget is not kept and leaves the others alone)
    if (image->bytes <= kCacheBudget) {
        while (!g_lru.empty() && g_cacheBytes + image->bytes > kCacheBudget) {
            const auto old = g_cache.find(g_lru.front());
            g_cacheBytes -= old->second.image->bytes;
            g_cache.erase(old);
            g_lru.pop_front();
        }
        g_lru.push_back(*key);
        g_cache[*key] = {image, std::prev(g_lru.end())};
        g_cacheBytes += image->bytes;
    }
    return image;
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
