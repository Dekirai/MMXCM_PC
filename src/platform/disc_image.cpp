// GameCube disc images: format probe and extraction into the sys/ + files/ layout of Dolphin's
// "Extract Entire Disc". Plain images only (.iso / .gcm); compressed formats are recognised so
// the player gets told how to convert them.
#include "platform/disc_image.h"

#include <algorithm>
#include <cctype>
#include <cerrno>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <exception>
#include <memory>
#include <system_error>
#include <thread>
#include <utility>
#include <vector>

namespace disc {
namespace {

constexpr u32 kGameCubeMagic = 0xC2339F3D;  // big-endian at 0x1C
constexpr u32 kWiiMagic = 0x5D1C9EA3;       // big-endian at 0x18
constexpr u32 kGczMagic = 0xB10BC001;       // little-endian at 0
constexpr u64 kHeaderSize = 0x440;          // sys/boot.bin
constexpr u64 kBi2Size = 0x2000;            // sys/bi2.bin, follows the header
constexpr u64 kApploaderOffset = 0x2440;
constexpr u64 kFullDiscSize = 1459978240;   // size of a complete GameCube disc
constexpr size_t kChunk = 4u << 20;
constexpr u64 kSpaceMargin = 64ull << 20;
constexpr u32 kMaxFstSize = 64u << 20;
// Marks a temporary folder as ours, so a leftover from an interrupted run may be removed.
constexpr wchar_t kMarker[] = L".mmxcm_extracting";

u32 be32(const u8* p) { return (u32{p[0]} << 24) | (u32{p[1]} << 16) | (u32{p[2]} << 8) | p[3]; }

std::string utf8(const std::filesystem::path& p) {
    const std::u8string s = p.u8string();
    return std::string(s.begin(), s.end());
}

// English error texts (Windows' own messages follow the system language).
std::string describe(const std::error_code& ec) { return ec.default_error_condition().message(); }
std::string describe_errno(int err) { return std::generic_category().message(err); }

struct FileCloser {
    void operator()(FILE* f) const { std::fclose(f); }
};
using FilePtr = std::unique_ptr<FILE, FileCloser>;

FilePtr open_file(const std::filesystem::path& p, const wchar_t* mode) { return FilePtr(_wfopen(p.c_str(), mode)); }

// Reads up to n bytes at a 64-bit file position (fseek takes a 32-bit long in this build);
// returns the number of bytes read.
size_t read_some(FILE* f, u64 offset, void* dst, size_t n) {
    if (_fseeki64(f, static_cast<long long>(offset), SEEK_SET) != 0) return 0;
    return std::fread(dst, 1, n, f);
}

bool read_at(FILE* f, u64 offset, void* dst, size_t n) { return read_some(f, offset, dst, n) == n; }

// Printable ASCII of a header string; other bytes become '?'.
std::string header_text(const u8* p, size_t max) {
    std::string s;
    for (size_t i = 0; i < max && p[i]; ++i) s += (p[i] >= 0x20 && p[i] < 0x7F) ? static_cast<char>(p[i]) : '?';
    while (!s.empty() && s.back() == ' ') s.pop_back();
    return s;
}

// FST names are 8-bit (ASCII on this disc); bytes above 0x7F are taken as Latin-1.
std::filesystem::path name_path(const std::string& name) {
    std::wstring w;
    for (unsigned char c : name) w += static_cast<wchar_t>(c);
    return std::filesystem::path(w);
}

std::string name_utf8(const std::string& name) {
    std::string s;
    for (unsigned char c : name) {
        if (c < 0x80) {
            s += static_cast<char>(c);
        } else {
            s += static_cast<char>(0xC0 | (c >> 6));
            s += static_cast<char>(0x80 | (c & 0x3F));
        }
    }
    return s;
}

// A name from the disc's file table that stays inside the target folder and is valid on Windows.
bool safe_name(const std::string& n) {
    if (n.empty() || n == "." || n == ".." || n.back() == '.' || n.back() == ' ') return false;
    for (unsigned char c : n)
        if (c < 0x20 || std::strchr("/\\:*?\"<>|", c)) return false;
    // device names (CON, NUL, COM1, ...) would not create a file
    std::string base = n.substr(0, n.find('.'));
    for (char& c : base) c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    if (base == "CON" || base == "PRN" || base == "AUX" || base == "NUL") return false;
    if (base.size() == 4 && (base.rfind("COM", 0) == 0 || base.rfind("LPT", 0) == 0) && std::isdigit(static_cast<unsigned char>(base[3])))
        return false;
    return true;
}

// One folder or file of the extracted layout.
struct Item {
    std::filesystem::path rel;  // relative to the target folder
    std::string display;        // "files/..." for progress and messages (UTF-8)
    u64 offset = 0;
    u64 size = 0;
    bool dir = false;
};

// Lists everything to write and checks it against the image before anything is written.
bool plan(FILE* in, u64 imageSize, std::vector<Item>& items, std::string& error) {
    u8 head[kHeaderSize];
    if (!read_at(in, 0, head, sizeof(head))) {
        error = "Cannot read the disc header.";
        return false;
    }
    auto add_file = [&](std::filesystem::path rel, std::string display, u64 offset, u64 size) {
        if (offset > imageSize || size > imageSize - offset) {
            error = "The disc image is incomplete or damaged: " + display + " lies past its end (the image has " +
                    std::to_string(imageSize) + " bytes, a complete GameCube disc " + std::to_string(kFullDiscSize) + ").";
            return false;
        }
        items.push_back({std::move(rel), std::move(display), offset, size, false});
        return true;
    };
    auto damaged = [&](const char* what) {
        error = std::string("The disc's file table is damaged (") + what + ").";
        return false;
    };
    const std::filesystem::path sys = "sys", files = "files";
    items.push_back({sys, "sys", 0, 0, true});
    items.push_back({files, "files", 0, 0, true});

    if (!add_file(sys / "boot.bin", "sys/boot.bin", 0, kHeaderSize)) return false;
    if (!add_file(sys / "bi2.bin", "sys/bi2.bin", kHeaderSize, kBi2Size)) return false;

    u8 apploader[0x20];
    if (!read_at(in, kApploaderOffset, apploader, sizeof(apploader))) {
        error = "The disc image is incomplete or damaged (no apploader).";
        return false;
    }
    const u64 apploaderSize = 0x20 + u64{be32(apploader + 0x14)} + be32(apploader + 0x18);
    if (!add_file(sys / "apploader.img", "sys/apploader.img", kApploaderOffset, apploaderSize)) return false;

    // main.dol ends with its last text or data section (7 + 11 entries: offsets, then sizes at +0x90)
    const u64 dolOffset = be32(head + 0x420);
    u8 dol[0x100];
    if (dolOffset + sizeof(dol) > imageSize || !read_at(in, dolOffset, dol, sizeof(dol))) {
        error = "The disc image is incomplete or damaged (main.dol lies past its end).";
        return false;
    }
    u64 dolSize = 0x100;
    for (int i = 0; i < 18; ++i) {
        const u32 size = be32(dol + 0x90 + 4 * i);
        if (size) dolSize = std::max(dolSize, u64{be32(dol + 4 * i)} + size);
    }
    if (!add_file(sys / "main.dol", "sys/main.dol", dolOffset, dolSize)) return false;

    // file system table (GameCube: offsets are plain byte offsets)
    const u64 fstOffset = be32(head + 0x424);
    const u32 fstSize = be32(head + 0x428);
    if (fstSize < 12 || fstSize > kMaxFstSize) return damaged("size");
    if (!add_file(sys / "fst.bin", "sys/fst.bin", fstOffset, fstSize)) return false;
    std::vector<u8> fst(fstSize);
    if (!read_at(in, fstOffset, fst.data(), fst.size())) return damaged("unreadable");

    // 12-byte entries; entry 0 is the root folder and holds the entry count; the name table follows.
    // Folders: +4 parent index, +8 index after their last child. Files: +4 offset, +8 size.
    const u32 count = be32(&fst[8]);
    if (count == 0 || u64{count} * 12 > fst.size()) return damaged("entry count");
    const size_t names = static_cast<size_t>(count) * 12;
    struct Dir {
        u32 end;
        std::filesystem::path rel;
        std::string display;
    };
    std::vector<Dir> dirs = {{count, files, "files"}};
    for (u32 i = 1; i < count; ++i) {
        while (dirs.size() > 1 && i >= dirs.back().end) dirs.pop_back();
        const u8* e = &fst[static_cast<size_t>(i) * 12];
        if (e[0] > 1) return damaged("entry type");
        const size_t nameAt = names + (be32(e) & 0xFFFFFF);
        if (nameAt >= fst.size()) return damaged("name offset");
        size_t nameEnd = nameAt;
        while (nameEnd < fst.size() && fst[nameEnd]) ++nameEnd;
        if (nameEnd == fst.size()) return damaged("name table");
        const std::string name(reinterpret_cast<const char*>(&fst[nameAt]), nameEnd - nameAt);
        std::string display = dirs.back().display + "/" + name_utf8(name);
        if (!safe_name(name)) {
            error = "The disc contains a file name that cannot be extracted safely: " + display;
            return false;
        }
        std::filesystem::path rel = dirs.back().rel / name_path(name);
        if (e[0] == 1) {
            const u32 end = be32(e + 8);
            if (end <= i || end > dirs.back().end) return damaged("folder range");
            items.push_back({rel, display, 0, 0, true});
            dirs.push_back({end, std::move(rel), std::move(display)});
        } else if (!add_file(std::move(rel), std::move(display), be32(e + 4), be32(e + 8))) {
            return false;
        }
    }
    return true;
}

// Removes a temporary folder of ours. Its contents go first and the marker last, so a folder that
// cannot be removed completely (a virus scanner or an Explorer window still holds something) stays
// recognisable as ours and is cleared by the next attempt. Retries for about two seconds; true when
// the folder is gone.
bool remove_partial(const std::filesystem::path& folder) {
    const std::filesystem::path marker = kMarker;
    for (int attempt = 0;; ++attempt) {
        std::error_code ec;
        std::vector<std::filesystem::path> entries;
        for (std::filesystem::directory_iterator it(folder, ec), end; !ec && it != end; it.increment(ec))
            if (it->path().filename() != marker) entries.push_back(it->path());
        bool emptied = !ec;
        for (const std::filesystem::path& entry : entries) {
            std::error_code rc;
            std::filesystem::remove_all(entry, rc);
            if (rc) emptied = false;
        }
        if (emptied) {
            std::filesystem::remove(folder / marker, ec);
            std::filesystem::remove(folder, ec);
        }
        if (!std::filesystem::exists(folder, ec) && !ec) return true;
        if (attempt == 10) return false;
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }
}

// Removes the temporary folder unless the extraction got through.
struct TempFolder {
    std::filesystem::path path;
    bool keep = false;
    ~TempFolder() {
        if (keep || path.empty()) return;
        remove_partial(path);
    }
};

bool extract_impl(const std::filesystem::path& image, std::filesystem::path outRoot, const Progress& progress,
                  std::string& error, std::filesystem::path* usedRoot) {
    const Info info = probe(image);
    if (!info.problem.empty()) {
        error = info.problem;
        return false;
    }
    FilePtr in = open_file(image, L"rb");
    if (!in) {
        error = "Cannot open " + utf8(image) + ": " + describe_errno(errno) + ".";
        return false;
    }
    std::vector<Item> items;
    if (!plan(in.get(), info.size, items, error)) return false;
    u64 total = 0;
    for (const Item& item : items) total += item.size;

    std::error_code ec;
    outRoot = std::filesystem::absolute(outRoot, ec).lexically_normal();
    if (ec || outRoot.empty()) {
        error = "Invalid target folder.";
        return false;
    }
    if (!outRoot.has_filename()) outRoot = outRoot.parent_path();
    const std::filesystem::path parent = outRoot.parent_path();
    std::filesystem::path partial = outRoot;
    partial += ".partial";

    if (std::filesystem::exists(outRoot, ec) &&
        (!std::filesystem::is_directory(outRoot, ec) || !std::filesystem::is_empty(outRoot, ec))) {
        error = "The folder " + utf8(outRoot) + " already exists. Move or delete it, then try again.";
        return false;
    }
    std::filesystem::create_directories(parent, ec);
    if (ec) {
        error = "Cannot create the folder " + utf8(parent) + ": " + describe(ec) + ".";
        return false;
    }
    // A leftover of an interrupted extraction (marked, or already emptied down to the bare folder)
    // goes before the free space is measured, so the room it took counts again.
    if (std::filesystem::exists(partial, ec)) {
        const bool ours = std::filesystem::is_directory(partial, ec) &&
                          (std::filesystem::exists(partial / kMarker, ec) || std::filesystem::is_empty(partial, ec));
        if (!ours) {
            error = "The folder " + utf8(partial) + " is in the way. Move or delete it, then try again.";
            return false;
        }
        if (!remove_partial(partial)) {
            error = "The leftover of an earlier extraction, " + utf8(partial) +
                    ", cannot be removed (a program may still use it). Delete it, then try again.";
            return false;
        }
    }
    const std::filesystem::space_info space = std::filesystem::space(parent, ec);
    if (!ec && space.available < total + kSpaceMargin) {
        error = "Not enough free disk space in " + utf8(parent) + ": the game data needs about " +
                std::to_string((total + kSpaceMargin) >> 20) + " MB, " + std::to_string(space.available >> 20) +
                " MB are free.";
        return false;
    }
    if (!std::filesystem::create_directory(partial, ec) || ec) {
        error = "Cannot create the folder " + utf8(partial) + ": " + describe(ec) + ".";
        return false;
    }
    TempFolder temp{partial};
    if (!open_file(partial / kMarker, L"wb")) {
        error = "Cannot write to " + utf8(partial) + ": " + describe_errno(errno) + ".";
        return false;
    }

    for (const Item& item : items) {
        if (!item.dir) continue;
        std::filesystem::create_directory(partial / item.rel, ec);
        if (ec) {
            error = "Cannot create the folder " + utf8(partial / item.rel) + ": " + describe(ec) + ".";
            return false;
        }
    }
    auto cancelled = [&] {
        error = "Extraction cancelled.";
        return false;
    };
    std::vector<u8> buffer(kChunk);
    u64 done = 0;
    for (const Item& item : items) {
        if (item.dir) continue;
        if (progress && !progress(done, total, item.display)) return cancelled();
        const std::filesystem::path target = partial / item.rel;
        FilePtr out = open_file(target, L"wb");
        if (!out) {
            error = "Cannot create " + utf8(target) + ": " + describe_errno(errno) + ".";
            return false;
        }
        for (u64 pos = item.offset, left = item.size; left > 0;) {
            const size_t n = static_cast<size_t>(std::min<u64>(left, kChunk));
            if (!read_at(in.get(), pos, buffer.data(), n)) {
                error = "Cannot read " + item.display + " from the disc image " + utf8(image) + ".";
                return false;
            }
            if (std::fwrite(buffer.data(), 1, n, out.get()) != n) {
                error = "Cannot write " + utf8(target) + ": " + describe_errno(errno) + ".";
                return false;
            }
            pos += n;
            left -= n;
            done += n;
            if (progress && !progress(done, total, item.display)) return cancelled();
        }
        if (std::fclose(out.release()) != 0) {
            error = "Cannot write " + utf8(target) + ": " + describe_errno(errno) + ".";
            return false;
        }
    }

    // Complete: the temporary folder becomes the target. The marker goes only after the rename, so
    // a run that ends while waiting here leaves a folder the next attempt clears.
    if (std::filesystem::exists(outRoot, ec)) std::filesystem::remove(outRoot, ec);  // empty (checked above)
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(30);
    for (int attempt = 0;; ++attempt) {
        std::filesystem::rename(partial, outRoot, ec);
        if (!ec) break;
        if (std::chrono::steady_clock::now() >= deadline) {
            // keep the complete data where it is instead of throwing minutes of work away
            const std::error_code renameError = ec;
            std::filesystem::remove(partial / kMarker, ec);
            temp.keep = true;
            if (usedRoot) {
                *usedRoot = partial;
                return true;
            }
            error = "The game data was extracted completely, but the folder " + utf8(partial) +
                    " could not be renamed to " + utf8(outRoot) + " (" + describe(renameError) +
                    "). Close any program that uses it and rename the folder yourself.";
            return false;
        }
        // virus scanners and the search indexer hold freshly written files for a moment
        if (progress && !progress(done, total, "Waiting for the new folder to be released...")) return cancelled();
        std::this_thread::sleep_for(std::chrono::milliseconds(attempt < 10 ? 200 : 1000));
    }
    std::filesystem::remove(outRoot / kMarker, ec);
    temp.keep = true;
    if (usedRoot) *usedRoot = outRoot;
    return true;
}

}  // namespace

Info probe(const std::filesystem::path& image) {
    Info info;
    const std::string name = utf8(image.filename());
    std::error_code ec;
    if (std::filesystem::is_directory(image, ec)) {
        info.problem = name + " is a folder, not a disc image.";
        return info;
    }
    FilePtr f = open_file(image, L"rb");
    if (!f) {
        info.problem = "Cannot open " + utf8(image) + ": " + describe_errno(errno) + ".";
        return info;
    }
    if (_fseeki64(f.get(), 0, SEEK_END) == 0) {
        const long long end = _ftelli64(f.get());
        if (end > 0) info.size = static_cast<u64>(end);
    }
    u8 head[kHeaderSize] = {};
    const size_t got = read_some(f.get(), 0, head, sizeof(head));

    // compressed or container formats
    auto starts = [&](const char* magic) { return got >= 4 && std::memcmp(head, magic, 4) == 0; };
    const u32 le0 = u32{head[0]} | (u32{head[1]} << 8) | (u32{head[2]} << 16) | (u32{head[3]} << 24);
    const char* container = starts("RVZ\x01") ? "RVZ"
                            : starts("WIA\x01") ? "WIA"
                            : starts("CISO")    ? "CISO"
                            : starts("WBFS")    ? "WBFS"
                            : (got >= 4 && le0 == kGczMagic) ? "GCZ"
                                                             : nullptr;
    if (container) {
        info.kind = Kind::Compressed;
        info.formatName = container;
        info.problem = name + " is a compressed disc image (" + container +
                       " format), and MMXCM_PC can only read plain ones.\n\n"
                       "Convert it in Dolphin first: right-click the game, Convert File..., Format: ISO, Convert. "
                       "Then choose the new .iso file.";
        return info;
    }
    if (got < kHeaderSize) {
        info.problem = name + " is too small to be a GameCube disc image.";
        return info;
    }
    if (std::memcmp(head + 0x200, "NKIT", 4) == 0) {
        info.kind = Kind::Compressed;
        info.formatName = "NKit";
        info.problem = name + " is an NKit image (a shrunk copy, not the full disc), which MMXCM_PC cannot read.\n\n"
                              "Restore the full ISO with the NKit tool that made it, or extract the disc in Dolphin "
                              "(right-click the game, Properties, Filesystem, right-click the disc, Extract Entire "
                              "Disc) and set path= in settings.ini to that folder.";
        return info;
    }
    if (be32(head + 0x1C) != kGameCubeMagic) {
        info.kind = Kind::NotGameCube;
        if (be32(head + 0x18) == kWiiMagic) {
            info.formatName = "Wii disc image";
            info.problem = name + " is a Wii disc image. MMXCM_PC needs the GameCube disc of Mega Man X Command "
                                  "Mission, PAL release (GXRP08).";
        } else {
            info.formatName = "unknown file";
            info.problem = name + " is not a GameCube disc image. Choose a plain .iso or .gcm copy of the Mega Man "
                                  "X Command Mission disc (PAL release, GXRP08).";
        }
        return info;
    }
    info.kind = Kind::Gcm;
    info.formatName = "GameCube ISO";
    info.gameId = header_text(head, 6);
    info.title = header_text(head + 0x20, 0x3E0);
    if (info.gameId != kGameId) {
        if (info.gameId.rfind("GXR", 0) == 0)
            info.problem = "This disc is another release of Mega Man X Command Mission (" + info.gameId +
                           "). MMXCM_PC needs the PAL release (GXRP08).";
        else
            info.problem = "This disc is " + (info.title.empty() ? std::string("an unnamed game") : info.title) + " (" +
                           info.gameId + "). MMXCM_PC needs Mega Man X Command Mission, PAL release (GXRP08).";
    }
    return info;
}

bool extract(const std::filesystem::path& image, const std::filesystem::path& outRoot, const Progress& progress,
             std::string& error, std::filesystem::path* usedRoot) {
    try {
        return extract_impl(image, outRoot, progress, error, usedRoot);
    } catch (const std::exception& e) {
        error = std::string("Extraction failed: ") + e.what();
        return false;
    }
}

}  // namespace disc
