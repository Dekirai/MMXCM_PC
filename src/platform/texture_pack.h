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
// pack made with the US release fits wherever the textures are the same). Its image replaces the
// texture at draw time in the same UV space (any size with the original's shape; mip levels from
// the pack or generated); decoded images stay in a cache keyed by their name, the drawn ones longest.
// EFB copies are never replaced. Dumps: textures_dump/<GameID>/ beside the executable gets every
// texture once, level 0 and its mip levels, under exactly these names.
//
// Reading: with texture_pack_async (the default in played games) worker threads decode the files,
// from the moment the game loads an archive on (gx_texstream.h), and the original texture is shown
// until its image is there. Without it (automated runs unless --texture-pack-async: the same
// picture every run) a file is decoded on the first use of its texture while the game waits.
//
// Off (the default) nothing is read, named or written: gx_texture.cpp uploads as before.
#pragma once

#include "common/types.h"

#include <filesystem>
#include <functional>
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
// A change made to the pack's image before it is drawn (button prompt pages: the controller's glyphs).
// run() has all it needs and may be called on any thread; it returns the new image, or nullptr when the
// pack's image cannot be used, or not now (noMemory, else left alone). key: another key, another result
// (0: no change, run is empty).
struct Edit {
    u32 key = 0;
    std::function<std::shared_ptr<const Image>(const Image&, bool& noMemory)> run;
};
// The pack's image for a texture (nullptr: none, or the file could not be used: logged once), read
// here and now if it is not in the cache.
std::shared_ptr<const Image> find(const Name& n);

// ---- gx_texstream.cpp: reading in the background. Main thread only, but for the workers' own code.
bool async();  // a pack with files is on and texture_pack_async
// Whether the pack has an image for a texture (kNone also when its file cannot be used) and whether
// it is in the cache; key names it in the calls below.
enum class Lookup { kNone, kFile, kCached };
Lookup lookup(const Name& n, std::string& key);
// Starts reading an image (nothing when it is being read already); the urgent ones are read first.
// hurry() moves one that is still waiting to those.
void load(const std::string& key, const Name& n, bool urgent);
void hurry(const std::string& key);
// The images read since the last call (into the cache too); nullptr: the file cannot be used.
struct Loaded {
    std::string key;
    std::shared_ptr<const Image> image;
};
void collect(std::vector<Loaded>& out);
// The caller needs the image no more: a large one is freed by a worker (tens of MB take milliseconds).
void discard(std::shared_ptr<const Image> image);
// name() by a worker, from a copy of the image and tlutBytes of its palette: the results since the
// last call come from collect_names, with its address and the id given here.
void name_later(u32 id, const Source& s, u32 tlutBytes);
struct Named {
    const u8* image;
    u32 id;
    Name name;
};
void collect_names(std::vector<Named>& out);
std::shared_ptr<const Image> cached(const std::string& key);
// A texture was drawn with this file in this run: likely to be drawn again where it is offered.
bool drawn(const std::string& key);
// An edit of an image by a worker: the results since the last call come from collect_edited with the id
// given here (nullptr: the edit cannot use the image, or with noMemory there was no memory for it, not
// even with the cached images dropped: another time it may work).
void edit_later(u32 id, std::shared_ptr<const Image> image, const Edit& edit);
struct Edited {
    u32 id;
    std::shared_ptr<const Image> image;
    bool noMemory;
};
void collect_edited(std::vector<Edited>& out);
// A texture is drawn with this image (its size and number of levels) from now on, for the counts and
// the log, after it was drawn with the original pixels for `waited` frames.
void note_used(const std::string& key, int width, int height, int levels, u32 waited);
// Dumping: writes level `level` of the texture (w x h RGBA8, rows top-down) unless it was written
// before (in this run or an earlier one).
void dump(const Name& n, int level, const u32* rgba, int w, int h);

}  // namespace texture_pack
