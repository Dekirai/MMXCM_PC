// HD texture packs and texture dumping in Dolphin's custom texture format (texture_pack,
// texture_folder, texture_dump).
//
// Names: a game texture is named as Dolphin names it, from its source bytes as they are in the
// console's memory (big-endian, untouched in this port):
//     tex1_{width}x{height}[_m]_{texhash}[_{tluthash}]_{format}
// texhash is XXH64 (seed 0) over the base level's bytes (the image padded to whole tiles, as the
// GX stores it), tluthash XXH64 over the part of the palette the texels use (entries min..max of
// the indices found in the texture; colour-indexed formats only), both as 16 lowercase hex digits.
// "_m" marks a texture sampled with a mipmap filter (GXInitTexObjLOD min filter 2..5), format is
// the GXTexFmt number. Mip levels are "<name>_mip<n>". A pack file may put "$" in place of the
// TLUT hash (one image for every palette) and may end in "_arb" (mip levels with their own
// content, sampled where the console samples them).
//
// Packs: PNG files in <texture_folder>/<GameID>/ and any folder below it (GXRP08, the US release's
// GXRE08 and the region-free GXR are all read, in that order: the names are content hashes, so a
// pack made with the US release fits wherever the textures are the same). A file is read on the
// first use of its texture and kept in a cache keyed by its name; its image replaces the texture
// at draw time in the same UV space (any size with the original's shape; mip levels from the pack
// or generated). EFB copies are never replaced. Dumps: textures_dump/<GameID>/ beside the
// executable gets every texture once, level 0 and its mip levels, under exactly these names.
//
// Off (the default) nothing is read, named or written: gx_texture.cpp uploads as before.
#pragma once

#include "common/types.h"

#include <filesystem>
#include <memory>
#include <string>
#include <vector>

namespace texture_pack {

// After the settings and the command line: reads the pack folder (texture_pack=1).
void init();
// texture_pack, texture_folder or texture_dump changed (settings menu, Rescan): the folder is read
// again and every game texture is built again on its next use.
void rescan();
// Exit: the counts of files used and unused and of textures dumped go to the log.
void shutdown();

std::filesystem::path folder();       // the pack root (texture_folder; empty: textures beside the exe)
std::filesystem::path dump_folder();  // textures_dump/<GameID> beside the exe
std::string status();                 // the pack's status line (settings menu)
std::string dump_status();            // the dump's status line
const std::string& game_id();

// ---- gx_texture.cpp
// Changes whenever the cached textures must be built again; 0 until a pack or dumping was switched
// on in this run.
u32 generation();
// A pack with files is on, or dumping: textures are named.
bool active();
bool dumping();

struct Source {
    const u8* image;
    int format;  // GXTexFmt
    int width, height;
    u32 byteSize;     // the base level's bytes (whole tiles)
    const u8* tlut;   // the palette (colour-indexed formats), big-endian entries
    bool mipmapped;   // a mipmap min filter ("_m")
};
struct Name {
    std::string full;      // tex1_..., with the TLUT hash
    std::string wildcard;  // the same with "$" for the TLUT hash (colour-indexed formats; else empty)
    int width = 0, height = 0;
};
Name name(const Source& s);

struct Image {
    int width = 0, height = 0;             // level 0
    std::vector<std::vector<u32>> levels;  // RGBA8 rows top-down; level i is max(1, w >> i) x max(1, h >> i)
    bool arbitrary = false;                // "_arb": mip levels with their own content
    size_t bytes = 0;
};
// The pack's image for a texture (nullptr: none, or the file could not be used: logged once).
std::shared_ptr<const Image> find(const Name& n);
// Dumping: writes level `level` of the texture (w x h RGBA8, rows top-down) unless it was written
// before (in this run or an earlier one).
void dump(const Name& n, int level, const u32* rgba, int w, int h);

}  // namespace texture_pack
