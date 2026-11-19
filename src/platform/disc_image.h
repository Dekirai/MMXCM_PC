// GameCube disc images: format probe and extraction into the folder layout of Dolphin's
// "Extract Entire Disc" (sys/ and files/), which is the layout the port reads.
#pragma once

#include "common/types.h"

#include <filesystem>
#include <functional>
#include <string>

namespace disc {

// The release the port runs (PAL).
inline constexpr const char kGameId[] = "GXRP08";

enum class Kind {
    Gcm,          // raw GameCube image (.iso / .gcm)
    Compressed,   // RVZ, WIA, CISO, GCZ, WBFS or NKit: has to be converted to a plain ISO first
    NotGameCube,  // readable, but no GameCube disc (Wii disc, other file)
    Unreadable,   // cannot be opened or too small
};

struct Info {
    Kind kind = Kind::Unreadable;
    std::string gameId;      // 6 characters at offset 0 (Gcm only)
    std::string title;       // internal game name at 0x20 (Gcm only)
    std::string formatName;  // "GameCube ISO", "RVZ", "Wii disc image", ... for messages
    u64 size = 0;            // image file size in bytes
    std::string problem;     // why this file cannot be extracted (empty: it is the right disc)
};

// Reads the image header and tells what kind of file it is.
Info probe(const std::filesystem::path& image);

// Called after every copied chunk and at the start of every file; returning false cancels.
using Progress = std::function<bool(u64 done, u64 total, const std::string& currentFile)>;

// Extracts sys/ (boot.bin, bi2.bin, apploader.img, main.dol, fst.bin) and files/ into outRoot.
// The files are written to the sibling folder outRoot + ".partial", which becomes outRoot only
// once everything was written; on an error or a cancel it is removed again. Returns false with
// a message for the player in error (also when cancelled: "Extraction cancelled.").
// If the finished folder cannot be renamed (a program keeps holding a file in it), the complete
// data stays in outRoot + ".partial": with usedRoot the call then succeeds and names that folder
// there (otherwise usedRoot gets outRoot); without usedRoot it fails and says where the data is.
bool extract(const std::filesystem::path& image, const std::filesystem::path& outRoot, const Progress& progress,
             std::string& error, std::filesystem::path* usedRoot = nullptr);

}  // namespace disc
