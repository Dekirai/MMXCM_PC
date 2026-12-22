// Texture pack images in the background (texture_pack_async, the default in played games): the worker
// threads of texture_pack.cpp decode them, and the main thread puts them on the graphics card a part
// at a time, so neither a file read nor an upload holds a frame up. Until its image is there a texture
// is drawn as the game has it.
//
// Every image of an archive is offered while the game loads it (gx_prefetch_texture from set_texture):
// most images are there before their first draw, in the fade that follows a load. The rest is asked
// for by the first draw (texture_get) and goes first; an image that is decoded by then is uploaded at
// once, as long as that takes no more of the frame than decoding the game's texture would.
//
// A button prompt page gets the controller's glyphs on the pack's image first (texture_pack::Edit), also
// on a worker thread; an image its edit cannot use counts as none. An edit that runs out of memory is
// made once more without the cached images; when that fails too the texture keeps its original pixels
// until it is built again (its archive is loaded again, other prompts).
//
// The memory in use at a time is limited (a 32-bit process): decoded images on their way (kLoadBudget,
// less for offered ones, which never take the room of the images a draw waits for) and textures made
// for images that were not drawn yet (kPreparedBudget).
//
// Without a texture pack, and with images read where they are drawn (automated runs), nothing here
// does anything.
#pragma once

#include "platform/gl.h"
#include "platform/texture_pack.h"

namespace texstream {

enum class State {
    kNone,     // no image for it (or not any more: ask with want() again)
    kPending,  // on its way
    kReady,    // the texture is handed over
};
struct Ready {
    GLuint texture = 0;  // now the caller's
    int maxLevel = 0;
    f32 scale = 0.0f;  // the image's size over the game's texture's
    bool arbitrary = false;
};

// The game's texture `image` (the address of its pixels) may be drawn soon. Its name is found by a
// worker thread from a copy (hashing an archive's images takes several milliseconds), unless the offer
// has it: then true when the pack has an image for it.
struct Offer {
    texture_pack::Source source{};
    u32 tlutBytes = 0;
    u64 hash = 0, tlutHash = 0;  // texture_get's checks of the contents
    bool mip = false;            // sampled with mip levels
    texture_pack::Name name;     // (full empty: not known yet)
    texture_pack::Edit edit;
};
bool offer(const u8* image, Offer o);
// The name of an image offered before and unchanged since (false: not known, or not yet).
bool name_of(const u8* image, const texture_pack::Source& source, u64 hash, u64 tlutHash, texture_pack::Name& name);
// It is being drawn, with these contents (its name). want() and poll() may bind another texture.
State want(const u8* image, const texture_pack::Name& name, bool mip, const texture_pack::Edit& edit, Ready& out);
// ... and again, unchanged, since want() said kPending.
State poll(const u8* image, Ready& out);
// The images in [start, start + size) are gone (their memory is written with something else).
void forget(const void* start, u32 size);

}  // namespace texstream
