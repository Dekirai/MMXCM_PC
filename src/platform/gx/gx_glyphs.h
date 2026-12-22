// Button prompts: the game's GameCube button images replaced by the glyphs of the device used last
// (input::glyphs()). set_texture (gclib.cpp) tags every TPL image with its chunk name; when a
// tagged image is one of the glyph table's pages, texture_get (gx_texture.cpp) hands its decoded
// level 0 to patch() before the upload: each button image of the page is cleared and redrawn as an
// original procedural glyph (shapes and stroke letters drawn here, nothing copied from any console
// maker's or the game's art). The help pages' controller photos (field and battle controls) are
// replaced as a whole by a schematic controller of the device's kind with the callout lines
// routed to the controls bound there. With the GameCube set nothing is patched and nothing is
// uploaded differently, so automated runs (always the GameCube set unless --glyphs) stay
// bit-identical.
// A texture pack's image of a page (texture_pack.h) is patched the same way instead of the game's
// (pack_patch): the page keeps the pack's art and labels under the new glyphs.
// The one text that names a button by word, common mes[18] "Hold START for 2 seconds to skip",
// gets the START icon instead of the word while another set is shown.
#pragma once

#include "common/types.h"

#include <filesystem>
#include <functional>
#include <vector>

namespace glyphs {

// The state the patched textures are built for: 0 while the game's own images are shown (GameCube
// set), otherwise a value that changes with the prompt state and the upload scale. A tagged texture
// built for another key is rebuilt on its next use (the same frame).
u32 key();
// set_texture tagged this image as a glyph table page.
bool tagged(const void* image);
// Replaces the button images of a tagged image's decoded level 0 (w x h RGBA, rows top-down, as
// gx_texture decodes it) for the current prompt set. `out` is the image `outScale` times larger:
// the original art nearest-upscaled with the new glyphs drawn at that resolution (the textures are
// all sampled with nearest filtering, so the unchanged parts look exactly as before). False and
// nothing written for the GameCube set or an image without a page.
bool patch(const void* image, int w, int h, int format, const std::vector<u32>& pixels, std::vector<u32>& out,
           int& outScale);
// The same on a texture pack's image of a tagged image's page. pack_patch() (main thread) takes the
// page and the prompts as they are now; what it returns may run on any thread: `pixels` as for patch(),
// `hd` the pack's image (hdW x hdH). `out` is the pack's image with the old buttons cleared (filled
// from the pack's art around them) and the glyphs drawn at the pack's resolution, or at patch()'s
// scale if that is finer (the art's pixels are then doubled, as the nearest sampling shows them);
// outScale: its size over the page's. False and nothing written when the pack's image is no whole
// multiple of the page: the caller falls back to patch(). No function for the GameCube set, an image
// without a page and the help pages' controller diagrams (drawn anew: no art of the page is left).
using PackPatch = std::function<bool(const std::vector<u32>& pixels, const u32* hd, int hdW, int hdH,
                                     std::vector<u32>& out, int& outScale)>;
PackPatch pack_patch(const void* image, int w, int h);
// Memory overwritten by a file load: its tags and text patches are dropped.
void untag(const void* start, u32 size);
// Once per frame (host.cpp): the text patch follows the prompt set.
void frame();

// --glyph-sheet DIR: every page of the glyph table patched for every controller family (and the
// originals under gamecube/), cropped to the button images and written as 4x PNGs. 0 on success.
int sheet(const std::filesystem::path& gameRoot, const std::filesystem::path& out);

}  // namespace glyphs
