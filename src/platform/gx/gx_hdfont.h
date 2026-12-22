// HD font (hd_font, off by default): the game's two font pages (mj01e, 24 px glyphs, and mj02e,
// 16 px, in commonE/F/G.arc) are uploaded at the internal resolution instead of at their own size,
// rebuilt from the page itself: each glyph cell's fill and dark outline are smoothed into fields
// (the pixels' coverage convolved with a narrow Gaussian), their half-way contours drawn again
// with one anti-aliased texel at the new size, and the page's own four colours put back. Text
// keeps its glyphs, colours, outline, sizes and spacing (the draws are unchanged: same quads, same
// texture coordinates); only the texels behind them are finer. Nothing else is changed: the
// button prompt pages (gx_glyphs) and every other texture keep their path, and with the setting
// off (automated runs unless --hd-font) the font pages are uploaded exactly as before.
// A texture pack's image for a font page (texture_pack.h) wins over the HD font, and the page is then
// not rebuilt; with hd_font=over_pack it is the other way round while the internal resolution is above
// 1x: the pack is not asked for the font pages.
#pragma once

#include "common/types.h"
#include "platform/texture_pack.h"

#include <vector>

namespace hdfont {

// The glyph cell size of a font page by its tagged name (gxi::texture_name): 24 for mj01e, 16 for
// mj02e, 0 for every other image.
int cell_of(const char* name);
// The factor font pages are to be built at now: 0 while hd_font is off or the internal resolution
// is 1x, else the internal resolution factor.
int scale();
// The HD font comes before a texture pack's font pages now (hd_font=over_pack, and scale() is not 0).
bool over_pack();
// Changes when a font page's texture must be built again: scale() and over_pack().
int key();
// texture_get and gx_prefetch_texture found a font page's name in texture packs; the log says once
// which font is shown when the pack has an image for it. pack_has_font: the pack read now has one for
// a font page named so far (the settings menu's note).
void note_pack_page(const char* page, const texture_pack::Name& name);
bool pack_has_font();
// Rebuilds a font page's decoded level 0 (w x h RGBA, rows top-down) `scale` times larger, as
// intensity and alpha bytes per texel (uploaded as RG8 shown as I, I, I, A). False and nothing
// written when the page is not made of the expected colours (transparent, at most one
// translucent outline grey, opaque greys).
bool build(const std::vector<u32>& pixels, int w, int h, int cell, int scale, std::vector<u8>& out);

// A font page is rebuilt in the background as soon as the game loads it (gx_prepare_texture from
// set_texture, while the archive loads), so the first draw that uses it only uploads it: built
// there, mj02e (512 x 512) takes some 40 ms at 6x, a stall in the middle of a battle's first
// command input. prepare() starts the build of `image` from its level 0 as decoded now; take()
// hands it to texture_get when it was made from the same pixels at the same cell size and factor
// (waiting for it if it still runs; `ms` its build time) and drops it either way, false when there
// is none or it does not fit (texture_get then calls build() itself). forget() drops the prepared
// pages of the images in [start, start + size) (an archive freed, a texture pack's image used).
void prepare(const void* image, int cell, int scale, std::vector<u32> pixels, int w, int h);
bool take(const void* image, const std::vector<u32>& pixels, int w, int h, int cell, int scale, std::vector<u8>& out,
          int& ms);
void forget(const void* start, u32 size);

}  // namespace hdfont
