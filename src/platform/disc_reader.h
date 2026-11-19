// Random access to the raw disc inside a GameCube disc image, whatever container holds it: plain
// .iso / .gcm (NKit images included), GCZ, CISO, WIA and RVZ. The container is recognised by its
// contents, never by the file name.
#pragma once

#include "common/types.h"
#include "platform/disc_image.h"

#include <cstdio>
#include <filesystem>
#include <memory>
#include <string>
#include <vector>

namespace disc {

// One open image. Not thread-safe: one thread reads at a time.
class Reader {
public:
    virtual ~Reader() = default;
    Reader(const Reader&) = delete;
    Reader& operator=(const Reader&) = delete;

    // Size of the raw disc in bytes (NKit images and CISO files: what the image holds).
    u64 size() const { return size_; }
    // Container and method for messages and the log: "GameCube ISO", "RVZ (Zstandard)", "GCZ", ...
    const std::string& format() const { return format_; }
    // Whether the image is stored compressed (anything but a plain .iso / .gcm).
    bool compressed() const { return compressed_; }

    // Copies n bytes of the raw disc at offset into dst. False with a message for the player in
    // error: the range lies past the end, the file cannot be read or its data is damaged.
    bool read(u64 offset, void* dst, size_t n, std::string& error);

protected:
    Reader() = default;
    // The range is checked against size() already.
    virtual bool read_raw(u64 offset, u8* dst, size_t n, std::string& error) = 0;

    u64 size_ = 0;
    std::string format_;
    bool compressed_ = true;
};

// Why open_reader could not open an image.
struct OpenFailure {
    Kind kind = Kind::Unreadable;  // Unsupported, NotGameCube (Wii image) or Unreadable
    std::string formatName;        // the container, once it was recognised
    std::string message;           // for the player
};

// Opens an image. Returns nullptr and fills failure when the file cannot be opened, holds a Wii
// disc according to its container, uses a container this program cannot read or is damaged. The
// disc header itself (GameCube or Wii magic, game ID) is the caller's to check.
std::unique_ptr<Reader> open_reader(const std::filesystem::path& image, OpenFailure& failure);

// ---- shared by the container implementations (disc_reader.cpp, disc_gcz.cpp, disc_ciso.cpp,
// disc_wia.cpp)
namespace detail {

inline u32 get_be32(const u8* p) { return (u32{p[0]} << 24) | (u32{p[1]} << 16) | (u32{p[2]} << 8) | p[3]; }
inline u64 get_be64(const u8* p) { return (u64{get_be32(p)} << 32) | get_be32(p + 4); }
inline u32 get_le32(const u8* p) { return u32{p[0]} | (u32{p[1]} << 8) | (u32{p[2]} << 16) | (u32{p[3]} << 24); }
inline u64 get_le64(const u8* p) { return u64{get_le32(p)} | (u64{get_le32(p + 4)} << 32); }

std::string utf8(const std::filesystem::path& p);

// A read-only file with 64-bit positions (fseek takes a 32-bit long in this build).
class File {
public:
    File() = default;
    File(const File&) = delete;
    File& operator=(const File&) = delete;
    ~File();

    // False with errno set when the file cannot be opened.
    bool open(const std::filesystem::path& path);
    u64 size() const { return size_; }
    // The file name for messages (UTF-8).
    const std::string& name() const { return name_; }
    // Reads exactly n bytes at offset.
    bool read(u64 offset, void* dst, size_t n);

private:
    FILE* f_ = nullptr;
    u64 size_ = 0;
    std::string name_;
};

// The most recently decoded blocks of a compressed image, so a block that a read needs again (the
// tail of one file and the start of the next often share one) is not decoded twice.
class BlockCache {
public:
    struct Block {
        u64 index = ~0ull;
        u64 used = 0;
        std::vector<u8> data;
    };
    explicit BlockCache(size_t count) : blocks_(count ? count : 1) {}
    // The cached block, or nullptr.
    Block* find(u64 index);
    // The least recently used entry, emptied for a new block: decode into data, then set index.
    Block& take();

private:
    std::vector<Block> blocks_;
    u64 clock_ = 0;
};

// Container readers: `file` is open and its magic matched. They return nullptr with failure filled
// in (failure.formatName is set already).
std::unique_ptr<Reader> open_gcz(std::unique_ptr<File> file, OpenFailure& failure);
std::unique_ptr<Reader> open_ciso(std::unique_ptr<File> file, OpenFailure& failure);
std::unique_ptr<Reader> open_wia(std::unique_ptr<File> file, bool rvz, OpenFailure& failure);

// Standard failure texts.
std::string incomplete_message(const File& file);  // the file is shorter than its header says
std::string unreadable_message(const File& file);  // a read failed (file moved, drive gone)
std::string damaged_message(const File& file, const std::string& format, const std::string& what);

}  // namespace detail
}  // namespace disc
