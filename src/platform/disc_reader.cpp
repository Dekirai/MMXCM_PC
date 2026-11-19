// Disc image containers: recognition by magic, plain images and the pieces the compressed
// containers share (file access, block cache, messages).
#include "platform/disc_reader.h"

#include <cerrno>
#include <cstring>
#include <system_error>
#include <utility>

namespace disc {
namespace detail {

std::string utf8(const std::filesystem::path& p) {
    const std::u8string s = p.u8string();
    return std::string(s.begin(), s.end());
}

File::~File() {
    if (f_) std::fclose(f_);
}

bool File::open(const std::filesystem::path& path) {
    f_ = _wfopen(path.c_str(), L"rb");
    if (!f_) return false;
    name_ = utf8(path.filename());
    if (_fseeki64(f_, 0, SEEK_END) == 0) {
        const long long end = _ftelli64(f_);
        if (end > 0) size_ = static_cast<u64>(end);
    }
    return true;
}

bool File::read(u64 offset, void* dst, size_t n) {
    if (offset > size_ || n > size_ - offset) return false;
    if (n == 0) return true;
    if (_fseeki64(f_, static_cast<long long>(offset), SEEK_SET) != 0) return false;
    return std::fread(dst, 1, n, f_) == n;
}

BlockCache::Block* BlockCache::find(u64 index) {
    for (Block& b : blocks_) {
        if (b.index == index) {
            b.used = ++clock_;
            return &b;
        }
    }
    return nullptr;
}

BlockCache::Block& BlockCache::take() {
    Block* lru = &blocks_[0];
    for (Block& b : blocks_)
        if (b.used < lru->used) lru = &b;
    lru->index = ~0ull;
    lru->used = ++clock_;
    return *lru;
}

std::string incomplete_message(const File& file) {
    return "The disc image " + file.name() +
           " is incomplete: the file is shorter than its header says (it may not have been copied or downloaded "
           "completely).";
}

std::string unreadable_message(const File& file) {
    return "Cannot read the disc image " + file.name() + " (it may have been moved, or its drive is gone).";
}

std::string damaged_message(const File& file, const std::string& format, const std::string& what) {
    return "The " + format + " file " + file.name() + " is damaged: " + what + ".";
}

namespace {

// A plain image (.iso / .gcm, also NKit): the file is the disc.
class RawReader final : public Reader {
public:
    explicit RawReader(std::unique_ptr<File> file) : file_(std::move(file)) {
        size_ = file_->size();
        format_ = "GameCube ISO";
        compressed_ = false;
    }

protected:
    bool read_raw(u64 offset, u8* dst, size_t n, std::string& error) override {
        if (file_->read(offset, dst, n)) return true;
        error = unreadable_message(*file_);
        return false;
    }

private:
    std::unique_ptr<File> file_;
};

}  // namespace
}  // namespace detail

bool Reader::read(u64 offset, void* dst, size_t n, std::string& error) {
    if (offset > size_ || n > size_ - offset) {
        error = "The disc image is incomplete or damaged: data at byte " + std::to_string(offset) +
                " lies past its end (the disc has " + std::to_string(size_) + " bytes).";
        return false;
    }
    return n == 0 || read_raw(offset, static_cast<u8*>(dst), n, error);
}

std::unique_ptr<Reader> open_reader(const std::filesystem::path& image, OpenFailure& failure) {
    auto file = std::make_unique<detail::File>();
    if (!file->open(image)) {
        failure.kind = Kind::Unreadable;
        failure.message = "Cannot open " + detail::utf8(image) + ": " + std::generic_category().message(errno) + ".";
        return nullptr;
    }
    u8 magic[4] = {};
    const bool hasMagic = file->read(0, magic, sizeof(magic));
    auto is = [&](const char* m) { return hasMagic && std::memcmp(magic, m, 4) == 0; };
    if (is("RVZ\x01")) {
        failure.formatName = "RVZ";
        return detail::open_wia(std::move(file), true, failure);
    }
    if (is("WIA\x01")) {
        failure.formatName = "WIA";
        return detail::open_wia(std::move(file), false, failure);
    }
    if (hasMagic && detail::get_le32(magic) == 0xB10BC001) {
        failure.formatName = "GCZ";
        return detail::open_gcz(std::move(file), failure);
    }
    if (is("CISO")) {
        failure.formatName = "CISO";
        return detail::open_ciso(std::move(file), failure);
    }
    if (is("WBFS")) {
        failure.kind = Kind::NotGameCube;
        failure.formatName = "WBFS";
        failure.message = file->name() +
                          " is a WBFS file. WBFS files hold Wii games only; MMXCM_PC needs the GameCube disc of "
                          "Mega Man X Command Mission, PAL release (GXRP08).";
        return nullptr;
    }
    return std::make_unique<detail::RawReader>(std::move(file));
}

}  // namespace disc
