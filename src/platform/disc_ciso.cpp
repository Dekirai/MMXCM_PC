// CISO disc images (Compact ISO for GameCube/Wii): a 0x8000-byte header with "CISO", the block
// size (little-endian u32) and one byte per block (1 = stored), then the stored blocks in disc
// order, uncompressed. Blocks that are not stored read as zeros. The disc size is not recorded,
// and a GameCube disc does not fill its last block (1459978240 bytes is no multiple of 2 MiB):
// writers may store that block padded to the block size or only up to the end of the image.
// (PSP "CISO" files share the magic but are another format; their block size field fails the
// checks below.)
#include "platform/disc_reader.h"

#include <algorithm>
#include <cstring>
#include <utility>

namespace disc::detail {
namespace {

constexpr u64 kHeaderSize = 0x8000;
constexpr u32 kMapSize = 0x8000 - 8;
constexpr u32 kMaxBlockSize = 256u << 20;
constexpr u64 kFullDiscSize = 1459978240;  // size of a complete GameCube disc

class CisoReader final : public Reader {
public:
    static constexpr u32 kAbsent = ~0u;

    CisoReader(std::unique_ptr<File> file, u64 discSize, u32 blockSize, std::vector<u32> slots)
        : file_(std::move(file)), blockSize_(blockSize), slots_(std::move(slots)) {
        size_ = discSize;
        format_ = "CISO";
    }

protected:
    bool read_raw(u64 offset, u8* dst, size_t n, std::string& error) override {
        while (n > 0) {
            const u64 index = offset / blockSize_;
            const u64 at = offset - index * blockSize_;
            const size_t take = static_cast<size_t>(std::min<u64>(n, blockSize_ - at));
            const u32 slot = slots_[static_cast<size_t>(index)];
            if (slot == kAbsent) {
                std::memset(dst, 0, take);
            } else if (const u64 pos = kHeaderSize + u64{slot} * blockSize_ + at; !file_->read(pos, dst, take)) {
                error = pos + take > file_->size() ? incomplete_message(*file_) : unreadable_message(*file_);
                return false;
            }
            dst += take;
            offset += take;
            n -= take;
        }
        return true;
    }

private:
    std::unique_ptr<File> file_;
    u32 blockSize_;
    std::vector<u32> slots_;  // per block: its position among the stored blocks, or kAbsent
};

}  // namespace

std::unique_ptr<Reader> open_ciso(std::unique_ptr<File> file, OpenFailure& failure) {
    auto fail = [&](Kind kind, std::string message) {
        failure.kind = kind;
        failure.message = std::move(message);
        return nullptr;
    };
    auto notGameCube = [&] {
        return fail(Kind::NotGameCube, file->name() + " is a CISO file, but not of a GameCube disc image.");
    };
    u8 start[8] = {};
    if (!file->read(0, start, sizeof(start))) return fail(Kind::Unreadable, incomplete_message(*file));
    const u32 blockSize = get_le32(start + 4);
    if (blockSize == 0 || blockSize % 0x8000 != 0 || blockSize > kMaxBlockSize) return notGameCube();
    std::vector<u8> head(kHeaderSize);
    if (!file->read(0, head.data(), head.size())) return fail(Kind::Unreadable, incomplete_message(*file));
    std::vector<u32> slots(kMapSize, CisoReader::kAbsent);
    u32 stored = 0, last = 0;
    for (u32 i = 0; i < kMapSize; ++i) {
        if (head[8 + i] != 1) continue;
        slots[i] = stored++;
        last = i + 1;
    }
    // Every stored block must be complete, except the last one: it may end with the image (a full
    // disc, or a shorter one such as an NKit image, stored without the padding behind its end). A
    // read past the end of the file there still fails as incomplete.
    const u64 dataSize = file->size() - kHeaderSize;
    u64 dataEnd = 0;  // where the disc data the file holds ends
    if (stored > 0) {
        const u64 before = u64{stored - 1} * blockSize;  // the stored blocks before the last one
        const u64 lastStart = u64{last - 1} * blockSize;
        if (dataSize <= before) return fail(Kind::Unreadable, incomplete_message(*file));
        dataEnd = lastStart + std::min<u64>(blockSize, dataSize - before);
    }
    const u64 discSize = std::min<u64>(u64{kMapSize} * blockSize, std::max<u64>(dataEnd, kFullDiscSize));
    return std::make_unique<CisoReader>(std::move(file), discSize, blockSize, std::move(slots));
}

}  // namespace disc::detail
