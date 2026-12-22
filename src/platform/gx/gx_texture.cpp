// GameCube texture decoding, texture cache and EFB copy textures.
#include "platform/gx/gx_internal.h"
#include "platform/gx/gx_glyphs.h"
#include "platform/gx/gx_hdfont.h"
#include "platform/gx/gx_present.h"
#include "platform/gx/gx_texstream.h"

#include "common/log.h"
#include "platform/perf.h"
#include "platform/texture_pack.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <map>
#include <new>
#include <string>
#include <unordered_map>
#include <vector>

#ifndef GL_TEXTURE_MAX_ANISOTROPY_EXT
#define GL_TEXTURE_MAX_ANISOTROPY_EXT 0x84FE
#endif

using namespace gxi;

namespace {

struct Entry {
    GLuint texture = 0;
    u16 width = 0, height = 0;
    u8 format = 0;
    bool efbCopy = false;
    u8 scale = 0;  // EFB copy: the internal resolution factor its texture was made at
    const u8* tlut = nullptr;
    u64 hash = 0;
    u64 tlutHash = 0;
    u32 frameChecked = 0;
    u32 byteSize = 0;
    // button prompts (gx_glyphs.h): the image is a glyph table page, and the glyphs::key() its
    // texture was built for (0: the original pixels)
    bool glyphPage = false;
    u32 glyphKey = 0;
    // HD texture packs (texture_pack.h): the generation the texture was built in, and with a pack
    // image its size over the original's (0: the original pixels) and whether its mip levels are
    // arbitrary ("_arb")
    u32 packGen = 0;
    f32 hdScale = 0.0f;
    bool hdArbitrary = false;
    bool packPending = false;  // the pack's image is still read (gx_texstream.h): the original until then
    // HD font (gx_hdfont.h): the glyph cell size when the image is a font page (0: none), the
    // hdfont::key() the texture was last built for (kept whether the page was rebuilt or not: a
    // texture pack's image, a page build() refuses) and the factor its texture was rebuilt at (0: the
    // original pixels or the pack's)
    u8 fontCell = 0;
    u8 hdFontKey = 0;
    u8 hdFont = 0;
    // Frame interpolation: an EFB copy's texture as it was before the first copy into it in texture
    // frame backupFrame (draws of that frame before the copy sampled it so; a replay of the frame does
    // the same), at backupW x backupH texels.
    GLuint backup = 0;
    u32 backupFrame = 0;
    int backupW = 0, backupH = 0;
};

std::unordered_map<const u8*, Entry> g_cache;
u32 g_frame = 1;
// Frame interpolation: the EFB copies a replay makes go to their own textures (the game's copies keep
// what the recorded frame put there); gen is the replay that made the copy (g_replayGen).
struct ReplayCopy {
    GLuint texture = 0;
    int w = 0, h = 0;
    u32 gen = 0;
};
std::unordered_map<const u8*, ReplayCopy> g_replayCopies;
u32 g_replayGen = 0, g_replayFrame = 0;
GLuint g_copyFbo[2] = {};

// A texture of w x h RGBA8 texels (made or reallocated when the size differs).
void alloc_rgba(GLuint& texture, int& curW, int& curH, int w, int h) {
    if (!texture) glGenTextures(1, &texture);
    if (curW == w && curH == h) return;
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
    curW = w;
    curH = h;
}

// The copy texture before the frame's first copy into it (frame interpolation).
void backup_copy(Entry& e) {
    const int w = e.width * e.scale, h = e.height * e.scale;
    alloc_rgba(e.backup, e.backupW, e.backupH, w, h);
    if (!g_copyFbo[0]) gl.GenFramebuffers(2, g_copyFbo);
    gl.BindFramebuffer(GL_READ_FRAMEBUFFER, g_copyFbo[0]);
    gl.FramebufferTexture2D(GL_READ_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, e.texture, 0);
    gl.BindFramebuffer(GL_DRAW_FRAMEBUFFER, g_copyFbo[1]);
    gl.FramebufferTexture2D(GL_DRAW_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, e.backup, 0);
    glDisable(GL_SCISSOR_TEST);
    gl.BlitFramebuffer(0, 0, w, h, 0, 0, w, h, GL_COLOR_BUFFER_BIT, GL_NEAREST);
    e.backupFrame = g_frame;
}

// The texture a replay samples for the EFB copy `image`: its own copy once it made one, before
// that the copy as the recorded frame found it.
GLuint replay_texture(const u8* image, const Entry& e) {
    const auto it = g_replayCopies.find(image);
    if (it != g_replayCopies.end() && it->second.gen == g_replayGen) return it->second.texture;
    if (e.backup && e.backupFrame == g_replayFrame) return e.backup;
    return e.texture;
}
// The TPL images by their chunk's name (gx_tag_texture; --trace-gx prints it) and whether native
// widescreen's snap placement (render_draw) treats them as a full-screen 2D layer's texture
// (TextureSnap).
struct Named {
    std::string name;
    int snap;
};
std::map<const u8*, Named> g_named;
// Forced anisotropic filtering (settings menu). The parameter is only ever written once it was
// switched on in this run, so the original sampling stays untouched by default.
int g_anisotropy = 1;
bool g_anisotropyUsed = false;

struct TileInfo {
    int w, h, bpp;  // tile size in texels, bits per texel
};

TileInfo tile_info(int fmt) {
    switch (fmt) {
    case GX_TF_I4:
    case GX_TF_CI4:
    case GX_TF_CMPR: return {8, 8, 4};
    case GX_TF_I8:
    case GX_TF_IA4:
    case GX_TF_CI8: return {8, 4, 8};
    case GX_TF_RGBA8: return {4, 4, 32};
    default: return {4, 4, 16};
    }
}

u32 texture_size(int fmt, int w, int h) {
    TileInfo t = tile_info(fmt);
    int tw = (w + t.w - 1) / t.w;
    int th = (h + t.h - 1) / t.h;
    return static_cast<u32>(tw * th * t.w * t.h * t.bpp / 8);
}

u32 fmix32(u32 h) {
    h ^= h >> 16;
    h *= 0x85EBCA6Bu;
    h ^= h >> 13;
    h *= 0xC2B2AE35u;
    return h ^ (h >> 16);
}

// A 64-bit hash of the words at p, p + step, p + 2 * step... below size: four interleaved 32-bit
// FNV-1a lanes (32-bit multiplies only: the 64-bit FNV this replaces called a helper for each word in
// this 32-bit build), each final lane mixed into the result. A single changed word always changes
// its lane (each step is a bijection of the lane's state).
u64 fnv(const u8* p, u32 size, u32 step) {
    u32 h[4] = {0x811C9DC5u, 0x2F0B3C1Du, 0x6A09E667u, 0xBB67AE85u};
    u32 i = 0;
    if (step == 4) {
        for (; i + 16 <= size; i += 16) {
            u32 v[4];
            std::memcpy(v, p + i, 16);
            h[0] = (h[0] ^ v[0]) * 16777619u;
            h[1] = (h[1] ^ v[1]) * 16777619u;
            h[2] = (h[2] ^ v[2]) * 16777619u;
            h[3] = (h[3] ^ v[3]) * 16777619u;
        }
    }
    for (int lane = 0; i + 4 <= size; i += step, lane = (lane + 1) & 3) {
        u32 v;
        std::memcpy(&v, p + i, 4);
        h[lane] = (h[lane] ^ v) * 16777619u;
    }
    const u32 hi = fmix32(h[0] ^ fmix32(h[1] ^ size));
    const u32 lo = fmix32(h[2] ^ fmix32(h[3] + size));
    return (static_cast<u64>(hi) << 32) | lo;
}

u64 data_hash(const u8* p, u32 size) {
    if (size <= 64 * 1024) return fnv(p, size, 4);
    u32 step = (size / 4096) & ~3u;
    return fnv(p, size, std::max<u32>(step, 4));
}

inline u32 rgba(u32 r, u32 g_, u32 b, u32 a) { return r | (g_ << 8) | (b << 16) | (a << 24); }

u32 decode_rgb565(u16 v) {
    u32 r = (v >> 11) & 31, g_ = (v >> 5) & 63, b = v & 31;
    return rgba((r << 3) | (r >> 2), (g_ << 2) | (g_ >> 4), (b << 3) | (b >> 2), 255);
}
u32 decode_rgb5a3(u16 v) {
    if (v & 0x8000) {
        u32 r = (v >> 10) & 31, g_ = (v >> 5) & 31, b = v & 31;
        return rgba((r << 3) | (r >> 2), (g_ << 3) | (g_ >> 2), (b << 3) | (b >> 2), 255);
    }
    u32 a = (v >> 12) & 7, r = (v >> 8) & 15, g_ = (v >> 4) & 15, b = v & 15;
    return rgba(r * 17, g_ * 17, b * 17, (a << 5) | (a << 2) | (a >> 1));
}
u32 decode_ia8(u16 v) {
    u32 a = v >> 8, i = v & 0xFF;
    return rgba(i, i, i, a);
}

u32 palette_color(const u8* lut, int fmt, u32 index) {
    u16 v = rd16(lut + index * 2);
    switch (fmt) {
    case 0: return decode_ia8(v);
    case 1: return decode_rgb565(v);
    default: return decode_rgb5a3(v);
    }
}

void decode(const u8* src, int fmt, int w, int h, const u8* lut, int lutFmt, std::vector<u32>& out) {
    out.assign(static_cast<size_t>(w) * h, 0);
    TileInfo t = tile_info(fmt);
    int tilesX = (w + t.w - 1) / t.w;
    int tilesY = (h + t.h - 1) / t.h;
    auto put = [&](int x, int y, u32 c) {
        if (x < w && y < h) out[static_cast<size_t>(y) * w + x] = c;
    };
    const u8* p = src;
    // (CI4, CI8: the palette's colours converted once; only the ones the texels name are looked at)
    u32 colors[256];
    if (fmt == GX_TF_CI4 || fmt == GX_TF_CI8) {
        bool named[256] = {};
        const u32 size = texture_size(fmt, w, h);
        for (u32 i = 0; i < size; ++i) {
            if (fmt == GX_TF_CI8) named[src[i]] = true;
            else named[src[i] >> 4] = named[src[i] & 15] = true;
        }
        for (u32 i = 0; i < 256; ++i)
            if (named[i]) colors[i] = lut ? palette_color(lut, lutFmt, i) : 0xFFFFFFFF;
    }
    for (int ty = 0; ty < tilesY; ++ty) {
        for (int tx = 0; tx < tilesX; ++tx) {
            int bx = tx * t.w, by = ty * t.h;
            switch (fmt) {
            case GX_TF_I4:
                for (int y = 0; y < 8; ++y)
                    for (int x = 0; x < 8; x += 2) {
                        u8 b = *p++;
                        u32 i0 = (b >> 4) * 17, i1 = (b & 15) * 17;
                        put(bx + x, by + y, rgba(i0, i0, i0, i0));
                        put(bx + x + 1, by + y, rgba(i1, i1, i1, i1));
                    }
                break;
            case GX_TF_I8:
                for (int y = 0; y < 4; ++y)
                    for (int x = 0; x < 8; ++x) {
                        u32 i = *p++;
                        put(bx + x, by + y, rgba(i, i, i, i));
                    }
                break;
            case GX_TF_IA4:
                for (int y = 0; y < 4; ++y)
                    for (int x = 0; x < 8; ++x) {
                        u8 b = *p++;
                        u32 a = (b >> 4) * 17, i = (b & 15) * 17;
                        put(bx + x, by + y, rgba(i, i, i, a));
                    }
                break;
            case GX_TF_IA8:
                for (int y = 0; y < 4; ++y)
                    for (int x = 0; x < 4; ++x, p += 2) put(bx + x, by + y, decode_ia8(rd16(p)));
                break;
            case GX_TF_RGB565:
                for (int y = 0; y < 4; ++y)
                    for (int x = 0; x < 4; ++x, p += 2) put(bx + x, by + y, decode_rgb565(rd16(p)));
                break;
            case GX_TF_RGB5A3:
                for (int y = 0; y < 4; ++y)
                    for (int x = 0; x < 4; ++x, p += 2) put(bx + x, by + y, decode_rgb5a3(rd16(p)));
                break;
            case GX_TF_RGBA8:
                for (int i = 0; i < 16; ++i) {
                    u32 a = p[i * 2], r = p[i * 2 + 1], g_ = p[32 + i * 2], b = p[32 + i * 2 + 1];
                    put(bx + (i & 3), by + (i >> 2), rgba(r, g_, b, a));
                }
                p += 64;
                break;
            case GX_TF_CI4:
                for (int y = 0; y < 8; ++y)
                    for (int x = 0; x < 8; x += 2) {
                        u8 b = *p++;
                        put(bx + x, by + y, colors[b >> 4]);
                        put(bx + x + 1, by + y, colors[b & 15]);
                    }
                break;
            case GX_TF_CI8:
                for (int y = 0; y < 4; ++y)
                    for (int x = 0; x < 8; ++x) {
                        u8 b = *p++;
                        put(bx + x, by + y, colors[b]);
                    }
                break;
            case GX_TF_CI14:
                for (int y = 0; y < 4; ++y)
                    for (int x = 0; x < 4; ++x, p += 2)
                        put(bx + x, by + y, lut ? palette_color(lut, lutFmt, rd16(p) & 0x3FFF) : 0xFFFFFFFF);
                break;
            case GX_TF_CMPR:
                for (int sub = 0; sub < 4; ++sub) {
                    int sx = bx + (sub & 1) * 4, sy = by + (sub >> 1) * 4;
                    u16 c0 = rd16(p), c1 = rd16(p + 2);
                    u32 pal[4];
                    pal[0] = decode_rgb565(c0);
                    pal[1] = decode_rgb565(c1);
                    auto ch = [](u32 c, int s) { return (c >> s) & 0xFF; };
                    // GameCube CMPR (Dolphin DecodeDXTBlock): the two interpolated
                    // entries are 5/8:3/8 blends, and the transparent entry of a
                    // 3-colour block keeps the average colour instead of black.
                    auto mix = [&](int s, u32 w0) { return (ch(pal[0], s) * w0 + ch(pal[1], s) * (8 - w0)) >> 3; };
                    if (c0 > c1) {
                        pal[2] = rgba(mix(0, 5), mix(8, 5), mix(16, 5), 255);
                        pal[3] = rgba(mix(0, 3), mix(8, 3), mix(16, 3), 255);
                    } else {
                        u32 r = (ch(pal[0], 0) + ch(pal[1], 0)) / 2, gr = (ch(pal[0], 8) + ch(pal[1], 8)) / 2,
                            bl = (ch(pal[0], 16) + ch(pal[1], 16)) / 2;
                        pal[2] = rgba(r, gr, bl, 255);
                        pal[3] = rgba(r, gr, bl, 0);
                    }
                    for (int y = 0; y < 4; ++y) {
                        u8 bits = p[4 + y];
                        for (int x = 0; x < 4; ++x) put(sx + x, sy + y, pal[(bits >> (6 - x * 2)) & 3]);
                    }
                    p += 8;
                }
                break;
            default:
                log_once("GX: unsupported texture format %d", fmt);
                return;
            }
        }
    }
}

// Uploads a texture pack image into the bound texture (texture_pack.h): level 0, and for a texture
// sampled with mip levels the pack's own levels, or all of them generated when the pack has none.
// Returns the highest level.
int upload_pack_image(const texture_pack::Image& img, bool mip) {
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, img.width, img.height, 0, GL_RGBA, GL_UNSIGNED_BYTE,
                 img.levels[0].data());
    if (!mip) return 0;
    const int given = static_cast<int>(img.levels.size()) - 1;
    for (int l = 1; l <= given; ++l)
        glTexImage2D(GL_TEXTURE_2D, l, GL_RGBA8, std::max(1, img.width >> l), std::max(1, img.height >> l), 0, GL_RGBA,
                     GL_UNSIGNED_BYTE, img.levels[l].data());
    if (given > 0) return given;  // (as in Dolphin: the levels the pack has)
    int full = 0;
    while ((img.width >> (full + 1)) > 0 || (img.height >> (full + 1)) > 0) ++full;
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, full);
    gl.GenerateMipmap(GL_TEXTURE_2D);
    return full;
}

// The entry's texture is the pack image's, read in the background, from now on.
void adopt(Entry& e, const texstream::Ready& hd) {
    if (e.texture) glDeleteTextures(1, &e.texture);
    e.texture = hd.texture;
    e.hdScale = hd.scale;
    e.hdArbitrary = hd.arbitrary;
    e.hdFont = 0;
    e.packPending = false;
}

// What a texture pack names the texture by, with its palette (nullptr: none loaded).
texture_pack::Source pack_source(const TexObjData& t, const u8* lut) {
    const bool ci = t.format == GX_TF_CI4 || t.format == GX_TF_CI8 || t.format == GX_TF_CI14;
    return {t.image, t.format, t.width, t.height, texture_size(t.format, t.width, t.height), ci ? lut : nullptr,
            t.minFilter >= 2};
}

// A button prompt page drawn with another controller's prompts, on a texture pack's image of it
// (glyphs::pack_patch): the change to make to that image. It holds copies of all it needs, as a worker
// makes it (gx_texstream.h). No run: the page keeps glyphs::patch's image.
texture_pack::Edit prompts_edit(const TexObjData& t, const TlutObjData* tl) {
    glyphs::PackPatch patch = glyphs::pack_patch(t.image, t.width, t.height);
    if (!patch) return {};
    const texture_pack::Source source = pack_source(t, tl ? tl->lut : nullptr);
    std::vector<u8> texels(t.image, t.image + source.byteSize), palette;
    if (source.tlut) {
        // (every entry a texel can name; none is read beyond the palette's own)
        const u32 most = t.format == GX_TF_CI4 ? 32 : t.format == GX_TF_CI8 ? 512 : 32768;
        palette.assign(source.tlut, source.tlut + std::min(tl->entries * 2u, most));
        palette.resize(most);
    }
    texture_pack::Edit edit;
    edit.key = glyphs::key();
    edit.run = [patch = std::move(patch), texels = std::move(texels), palette = std::move(palette), w = t.width,
                h = t.height, format = t.format,
                tlutFormat = tl ? tl->format : 0](const texture_pack::Image& hd,
                                                  bool& noMemory) -> std::shared_ptr<const texture_pack::Image> {
        try {
            std::vector<u32> pixels;
            decode(texels.data(), format, w, h, palette.empty() ? nullptr : palette.data(), tlutFormat, pixels);
            auto out = std::make_shared<texture_pack::Image>();
            out->levels.emplace_back();  // (the pages have no mip levels)
            int scale = 1;
            if (!patch(pixels, hd.levels[0].data(), hd.width, hd.height, out->levels[0], scale)) return nullptr;
            out->width = w * scale;
            out->height = h * scale;
            out->bytes = out->levels[0].size() * 4;
            return out;
        } catch (const std::bad_alloc&) {
            log_warn("button prompts: no memory to draw them on a texture pack's page");
            noMemory = true;
            return nullptr;
        }
    };
    return edit;
}

GLint wrap_mode(int w) {
    switch (w) {
    case 0: return GL_CLAMP_TO_EDGE;
    case 2: return GL_MIRRORED_REPEAT;
    default: return GL_REPEAT;
    }
}

GLint min_filter(int f, bool mip) {
    if (!mip) return f == 0 ? GL_NEAREST : GL_LINEAR;
    switch (f) {
    case 0: return GL_NEAREST;
    case 1: return GL_LINEAR;
    case 2: return GL_NEAREST_MIPMAP_NEAREST;
    case 3: return GL_LINEAR_MIPMAP_NEAREST;
    case 4: return GL_NEAREST_MIPMAP_LINEAR;
    default: return GL_LINEAR_MIPMAP_LINEAR;
    }
}

}  // namespace

namespace gxi {

GLuint texture_get(int map) {
    const TexObjData& t = g.texMaps[map];
    if (!t.image) return 0;
    Entry& e = g_cache[t.image];
    const TlutObjData* tl = t.isCI ? &g.tluts[t.tlutName < 20 ? t.tlutName : 0] : nullptr;
    bool mip = t.mipmap && t.maxLod > 0.0f;
    if (!e.efbCopy) {
        bool rebuild = e.texture == 0 || e.width != t.width || e.height != t.height || e.format != t.format;
        // (frame interpolation: a replay between two frames samples the texture as the frame drew it;
        // it never marks it checked, or the next frame would miss what the game writes into it)
        if (!rebuild && e.frameChecked != g_frame && !g_interpReplay) {
            perf::Scope zone(perf::kTexHash);
            perf::count(perf::kTexHashes);
            perf::count(perf::kTexHashKiB, (e.byteSize <= 64 * 1024 ? e.byteSize : 16384u) >> 10);  // (larger: 4096 words read)
            e.frameChecked = g_frame;
            if (data_hash(t.image, e.byteSize) != e.hash) rebuild = true;
            if (tl && (tl->lut != e.tlut || fnv(tl->lut, tl->entries * 2u, 4) != e.tlutHash)) rebuild = true;
        }
        // a button prompt page built for other prompts (never with the GameCube set: key 0)
        const bool otherPrompts = !rebuild && e.glyphPage && e.glyphKey != glyphs::key();
        if (otherPrompts) rebuild = true;
        // a texture pack or dumping was switched (texture_pack.h; stays 0 while both are off)
        if (!rebuild && e.packGen != texture_pack::generation()) rebuild = true;
        // the pack's image was read meanwhile (or cannot be used: built without it)
        texstream::Ready hdReady;
        if (!rebuild && e.packPending) {
            const texstream::State state = texstream::poll(t.image, hdReady);
            if (state == texstream::State::kReady) adopt(e, hdReady);
            else if (state == texstream::State::kNone) rebuild = true;
        }
        // a font page whose HD font setting or internal resolution changed (stays 0 while it is off)
        if (!rebuild && e.fontCell && e.hdFontKey != hdfont::key()) rebuild = true;
        if (rebuild) {
            perf::Scope zone(perf::kTexUpload);
            perf::count(perf::kTexUploads);
            if (!e.texture) glGenTextures(1, &e.texture);
            e.width = t.width;
            e.height = t.height;
            e.format = t.format;
            e.byteSize = texture_size(t.format, t.width, t.height);
            e.hash = data_hash(t.image, e.byteSize);
            e.tlut = tl ? tl->lut : nullptr;
            e.tlutHash = tl && tl->lut ? fnv(tl->lut, tl->entries * 2u, 4) : 0;
            e.frameChecked = g_interpReplay ? 0 : g_frame;
            std::vector<u32> pixels;
            glBindTexture(GL_TEXTURE_2D, e.texture);
            glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
            // GX samples the mip levels stored after the base image (TPL data)
            // up to the object's max LOD; they are not regenerated from level 0.
            int maxLevel = 0;
            if (mip) {
                int full = 0;
                while ((t.width >> (full + 1)) > 0 || (t.height >> (full + 1)) > 0) ++full;
                maxLevel = std::min(static_cast<int>(t.maxLod), full);
            }
            e.glyphPage = glyphs::tagged(t.image);
            e.glyphKey = glyphs::key();
            // HD font: a font page (no mip levels) is rebuilt at the internal resolution while it is on
            const bool wasHdFont = e.hdFont != 0;
            e.fontCell = static_cast<u8>(hdfont::cell_of(texture_name(t.image)));
            e.hdFontKey = static_cast<u8>(hdfont::key());
            e.hdFont = 0;
            int fontScale = e.fontCell && maxLevel == 0 ? hdfont::scale() : 0;
            // HD texture packs and dumping (texture_pack.h): the texture's name in Dolphin's format and
            // the pack's image for it. A button prompt page drawn with another controller's prompts
            // gets them on the pack's image (prompts_edit); where that cannot be (the diagrams that
            // are drawn anew, an image that is no whole multiple of the page) it keeps the game's
            // patched page (glyphs::patch). Neither is looked at while both are off.
            e.packGen = texture_pack::generation();
            const f32 shownScale = e.hdScale;
            e.hdScale = 0.0f;
            e.packPending = false;
            std::shared_ptr<const texture_pack::Image> hd;
            bool hdDone = false;  // ... or its texture, made in the background (gx_texstream.h)
            texture_pack::Name packName;
            bool dump = false;
            if (texture_pack::active()) {
                const texture_pack::Source source = pack_source(t, tl ? tl->lut : nullptr);
                if (!texstream::name_of(t.image, source, e.hash, e.tlutHash, packName))
                    packName = texture_pack::name(source);
                if (e.fontCell) hdfont::note_pack_page(texture_name(t.image), packName);
                // (hd_font=over_pack: the HD font's pages are not the pack's)
                bool ask = !(fontScale && hdfont::over_pack());
                texture_pack::Edit edit;
                std::string file;
                if (e.glyphPage && e.glyphKey != 0 &&
                    texture_pack::lookup(packName, file) != texture_pack::Lookup::kNone) {
                    if (maxLevel == 0) edit = prompts_edit(t, tl);
                    ask = edit.run != nullptr;
                }
                if (!ask) {
                    texstream::forget(t.image, 1);  // (asked for before a setting or the prompts changed)
                } else if (texture_pack::async()) {
                    const texstream::State state = texstream::want(t.image, packName, mip, edit, hdReady);
                    hdDone = state == texstream::State::kReady;
                    e.packPending = state == texstream::State::kPending;
                    if (e.packPending) fontScale = 0;  // (the pack's page is on its way)
                    glBindTexture(GL_TEXTURE_2D, e.texture);
                } else {
                    hd = texture_pack::find(packName);
                    bool noMemory = false;  // (then the game's page until the texture is built again)
                    if (hd && edit.run) hd = edit.run(*hd, noMemory);
                }
                dump = texture_pack::dumping();
            }
            const bool replaced = hd || hdDone;
            // (only the prompts changed: the pack's page with the old ones stays until the new one is
            // there, a frame or two, instead of the game's page flashing up between them)
            const bool stays = e.packPending && otherPrompts && shownScale != 0.0f;
            if (stays) e.hdScale = shownScale;
            const bool build = !replaced && !stays;
            // (a page prepared while loading that is not used: the pack's image wins, or no HD font now)
            if (e.fontCell && (replaced || !fontScale)) hdfont::forget(t.image, 1);
            const u8* level = t.image;
            int lw = t.width, lh = t.height;
            // (with a pack image the original levels are only decoded for the dump)
            for (int l = 0; l <= maxLevel && (build || dump); ++l) {
                decode(level, t.format, lw, lh, tl ? tl->lut : nullptr, tl ? tl->format : 0, pixels);
                if (dump) texture_pack::dump(packName, l, pixels.data(), lw, lh);
                if (build && fontScale) {
                    std::vector<u8> font;
                    const auto start = std::chrono::steady_clock::now();
                    // (built in the background while the archive loaded, hdfont::prepare; else here)
                    int built = -1;
                    bool ok = hdfont::take(t.image, pixels, lw, lh, e.fontCell, fontScale, font, built);
                    if (!ok) {
                        built = -1;
                        ok = hdfont::build(pixels, lw, lh, e.fontCell, fontScale, font);
                    }
                    if (ok) {
                        const int ms = static_cast<int>(std::chrono::duration_cast<std::chrono::milliseconds>(
                                                            std::chrono::steady_clock::now() - start).count());
                        if (built >= 0)
                            log_info("HD font: %s rebuilt at %dx (%dx%d) in %d ms while loading, %d ms at its first draw",
                                     texture_name(t.image), fontScale, lw * fontScale, lh * fontScale, built, ms);
                        else
                            log_info("HD font: %s rebuilt at %dx (%dx%d) in %d ms", texture_name(t.image), fontScale,
                                     lw * fontScale, lh * fontScale, ms);
                        // (intensity and alpha: half the memory of RGBA8 at up to 8x)
                        glPixelStorei(GL_UNPACK_ALIGNMENT, 2);
                        glTexImage2D(GL_TEXTURE_2D, 0, GL_RG8, lw * fontScale, lh * fontScale, 0, GL_RG,
                                     GL_UNSIGNED_BYTE, font.data());
                        glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
                        const GLint swizzle[4] = {GL_RED, GL_RED, GL_RED, GL_GREEN};
                        glTexParameteriv(GL_TEXTURE_2D, GL_TEXTURE_SWIZZLE_RGBA, swizzle);
                        e.hdFont = static_cast<u8>(fontScale);
                        break;
                    }
                }
                if (build) {
                    // (the pages have no mip levels; patched, the image is uploaded `scale` times larger)
                    std::vector<u32> patched;
                    int scale = 1;
                    if (e.glyphPage && maxLevel == 0 &&
                        glyphs::patch(t.image, lw, lh, t.format, pixels, patched, scale)) {
                        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, lw * scale, lh * scale, 0, GL_RGBA, GL_UNSIGNED_BYTE,
                                     patched.data());
                        break;
                    }
                    glTexImage2D(GL_TEXTURE_2D, l, GL_RGBA8, lw, lh, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels.data());
                }
                level += texture_size(t.format, lw, lh);
                lw = std::max(lw >> 1, 1);
                lh = std::max(lh >> 1, 1);
            }
            if (wasHdFont && !e.hdFont) {
                const GLint swizzle[4] = {GL_RED, GL_GREEN, GL_BLUE, GL_ALPHA};
                glTexParameteriv(GL_TEXTURE_2D, GL_TEXTURE_SWIZZLE_RGBA, swizzle);
            }
            if (hd) {
                maxLevel = upload_pack_image(*hd, mip);
                e.hdScale = static_cast<f32>(hd->width) / static_cast<f32>(t.width);
                e.hdArbitrary = hd->arbitrary;
            }
            if (hdDone) {
                adopt(e, hdReady);
                glBindTexture(GL_TEXTURE_2D, e.texture);
                maxLevel = hdReady.maxLevel;
            }
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, maxLevel);
        }
    }
    // (frame interpolation: a replay samples its own EFB copies, gx_interp.cpp)
    const GLuint texture = g_interpReplay && e.efbCopy ? replay_texture(t.image, e) : e.texture;
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrap_mode(t.wrapS));
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrap_mode(t.wrapT));
    // (an HD font page is sampled linearly: at the internal resolution each pixel meets one texel's
    // centre, as with the game's nearest sampling, and glyphs drawn larger or smaller stay smooth)
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER,
                    e.hdFont ? GL_LINEAR : min_filter(t.minFilter, mip && !e.efbCopy));
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, e.hdFont || t.magFilter != 0 ? GL_LINEAR : GL_NEAREST);
    // GX derives the mip LOD from texel steps per 640x448 EFB pixel; this EFB is
    // efb_scale() times larger, so GL's LOD comes out log2(scale) lower. Bias it
    // back (plus the texture object's own bias) so the same mip levels are used.
    f32 bias = (mip && !e.efbCopy) ? t.lodBias + std::log2(static_cast<f32>(efb_scale())) : 0.0f;
    // A texture pack image (as Dolphin samples custom textures): its levels at their natural LOD,
    // which matches the internal resolution; arbitrary ones ("_arb") at the levels the console uses
    if (e.hdScale != 0.0f && mip)
        bias = t.lodBias + (e.hdArbitrary ? std::log2(static_cast<f32>(efb_scale()) / e.hdScale) : 0.0f);
    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_LOD_BIAS, bias);
    if (g_anisotropyUsed) {
        // only the game's own textures with a linear minification (not nearest, not EFB copies), and
        // not pack images with arbitrary mip levels: anisotropy would move their levels farther
        // away again, where the bias above keeps them at the console's distances (as in Dolphin)
        const bool linear = t.minFilter != 0 && t.minFilter != 2;
        const bool arbitrary = e.hdScale != 0.0f && e.hdArbitrary && mip;
        glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAX_ANISOTROPY_EXT,
                        (linear && !e.efbCopy && !arbitrary) ? static_cast<f32>(g_anisotropy) : 1.0f);
    }
    return texture;
}

void texture_copy_efb(void* dest, int srcX, int srcY, int srcW, int srcH, int dstW, int dstH, int fmt) {
    efb_resolve();  // (MSAA: both copy paths read the resolved EFB)
    int scale = efb_scale();
    int texW = dstW * scale, texH = dstH * scale;
    GLuint target = 0;
    if (g_interpReplay) {
        // frame interpolation: a replay's copy goes to its own texture (replay_texture)
        ReplayCopy& r = g_replayCopies[static_cast<const u8*>(dest)];
        alloc_rgba(r.texture, r.w, r.h, texW, texH);
        r.gen = g_replayGen;
        target = r.texture;
    } else {
        Entry& e = g_cache[static_cast<const u8*>(dest)];
        // (frame interpolation: the copy as this frame's draws before it found it)
        if (g_interpRecord && e.efbCopy && e.texture && e.backupFrame != g_frame) backup_copy(e);
        if (!e.texture) glGenTextures(1, &e.texture);
        if (!e.efbCopy || e.width != dstW || e.height != dstH || e.scale != scale) {
            glBindTexture(GL_TEXTURE_2D, e.texture);
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, texW, texH, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
        }
        e.efbCopy = true;
        e.scale = static_cast<u8>(scale);
        e.width = static_cast<u16>(dstW);
        e.height = static_cast<u16>(dstH);
        target = e.texture;
    }
    static GLuint fbo = 0;
    if (!fbo) gl.GenFramebuffers(1, &fbo);
    gl.BindFramebuffer(GL_FRAMEBUFFER, fbo);
    gl.FramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, target, 0);
    if (dstW == srcW && dstH == srcH) {
        // 1:1 (the game's only copy, 640x448 RGB5A3): the hardware's copy
        // filter and format encoding, top row at t = 0
        efb_copy_pass(fbo, srcX, srcY, srcW, srcH, true, fmt, true);
        return;
    }
    gl.BindFramebuffer(GL_READ_FRAMEBUFFER, efb_framebuffer());
    glDisable(GL_SCISSOR_TEST);
    int efbH = 448 * scale;
    // EFB rows are stored bottom-up in OpenGL; textures keep the top row at t=0.
    int sy0 = efbH - (srcY + srcH) * scale, sy1 = efbH - srcY * scale;
    gl.BlitFramebuffer(srcX * scale, sy0, (srcX + srcW) * scale, sy1, 0, texH, texW, 0, GL_COLOR_BUFFER_BIT,
                       GL_LINEAR);
    efb_bind();
}

void texture_invalidate(const void* start, u32 size) {
    texstream::forget(start, size);
    const u8* lo = static_cast<const u8*>(start);
    const u8* hi = lo + size;
    for (auto it = g_cache.begin(); it != g_cache.end();) {
        if (it->first >= lo && it->first < hi) {
            if (it->second.texture) glDeleteTextures(1, &it->second.texture);
            if (it->second.backup) glDeleteTextures(1, &it->second.backup);
            it = g_cache.erase(it);
        } else {
            ++it;
        }
    }
}

void texture_tagged(const void* image) {
    const auto it = g_cache.find(static_cast<const u8*>(image));
    if (it == g_cache.end() || it->second.efbCopy || it->second.glyphPage) return;
    it->second.glyphPage = true;
    it->second.glyphKey = ~0u;  // built before the tag: rebuilt on its next use
}

void texture_decode(const u8* src, int fmt, int w, int h, const u8* lut, int lutFmt, std::vector<u32>& out) {
    decode(src, fmt, w, h, lut, lutFmt, out);
}

void texture_new_frame() { ++g_frame; }

u32 texture_frame() { return g_frame; }

void texture_replay_begin(u32 frame) {
    g_replayFrame = frame;
    ++g_replayGen;
}

void texture_replay_end() {}

void texture_interp_free() {
    for (auto& [image, e] : g_cache) {
        if (e.backup) glDeleteTextures(1, &e.backup);
        e.backup = 0;
        e.backupW = e.backupH = 0;
        e.backupFrame = 0;
    }
    for (auto& [image, r] : g_replayCopies)
        if (r.texture) glDeleteTextures(1, &r.texture);
    g_replayCopies.clear();
}

void texture_rescale_efb_copies(int, int newScale, int oldWidth, int newWidth) {
    static GLuint fbo[2] = {};
    if (!fbo[0]) gl.GenFramebuffers(2, fbo);
    glDisable(GL_SCISSOR_TEST);
    for (auto& [address, e] : g_cache) {
        // (native widescreen switched: a copy of the whole EFB, the frame copy)
        const bool relayout = oldWidth != newWidth && e.width == oldWidth && e.height == 448;
        if (!e.efbCopy || !e.texture || (e.scale == newScale && !relayout)) continue;
        const int ow = e.width * e.scale, oh = e.height * e.scale, w = e.width * newScale, h = e.height * newScale;
        GLuint t = 0;
        glGenTextures(1, &t);
        glBindTexture(GL_TEXTURE_2D, t);
        gl.BindFramebuffer(GL_READ_FRAMEBUFFER, fbo[0]);
        gl.FramebufferTexture2D(GL_READ_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, e.texture, 0);
        gl.BindFramebuffer(GL_DRAW_FRAMEBUFFER, fbo[1]);
        if (relayout) {
            // the old picture's centre columns (as many as both widths have) in the new copy's centre,
            // black beside it
            const int cw = std::min(oldWidth, newWidth), tw = newWidth * newScale;
            const int sx = (oldWidth - cw) / 2 * e.scale, dx = (newWidth - cw) / 2 * newScale;
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, tw, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
            gl.FramebufferTexture2D(GL_DRAW_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, t, 0);
            glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
            glClearColor(0, 0, 0, 1);
            glClear(GL_COLOR_BUFFER_BIT);
            gl.BlitFramebuffer(sx, 0, sx + cw * e.scale, oh, dx, 0, dx + cw * newScale, h, GL_COLOR_BUFFER_BIT,
                               GL_LINEAR);
            e.width = static_cast<u16>(newWidth);
        } else {
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
            gl.FramebufferTexture2D(GL_DRAW_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, t, 0);
            gl.BlitFramebuffer(0, 0, ow, oh, 0, 0, w, h, GL_COLOR_BUFFER_BIT, GL_LINEAR);
        }
        gl.FramebufferTexture2D(GL_READ_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, 0, 0);
        gl.FramebufferTexture2D(GL_DRAW_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, 0, 0);
        glDeleteTextures(1, &e.texture);
        e.texture = t;
        e.scale = static_cast<u8>(newScale);
    }
    glBindTexture(GL_TEXTURE_2D, 0);
    efb_bind();
}

bool texture_is_efb_copy(const void* image) {
    const auto it = g_cache.find(static_cast<const u8*>(image));
    return it != g_cache.end() && it->second.efbCopy;
}

int texture_snap(const void* image) {
    const auto it = g_named.find(static_cast<const u8*>(image));
    return it != g_named.end() ? it->second.snap : kSnapNever;
}

const char* texture_name(const void* image) {
    const auto it = g_named.find(static_cast<const u8*>(image));
    return it != g_named.end() ? it->second.name.c_str() : "";
}

void texture_tag_name(const void* image, std::string name, int snap) {
    g_named[static_cast<const u8*>(image)] = {std::move(name), snap};
}

void texture_untag_names(const void* start, u32 size) {
    const u8* lo = static_cast<const u8*>(start);
    g_named.erase(g_named.lower_bound(lo), g_named.lower_bound(lo + size));
    hdfont::forget(start, size);
}

}  // namespace gxi

void gx_prepare_texture(const void* image, int format, int width, int height, const void* tlut, int tlutFormat) {
    // (HD font only: every other image, and every image while it is off, is left to texture_get)
    const int scale = hdfont::scale();
    if (!scale || !image) return;
    const int cell = hdfont::cell_of(gxi::texture_name(image));
    if (!cell) return;
    std::vector<u32> pixels;
    decode(static_cast<const u8*>(image), format, width, height, static_cast<const u8*>(tlut), tlutFormat, pixels);
    hdfont::prepare(image, cell, scale, std::move(pixels), width, height);
}

bool gx_prefetch_texture(const GXTexObj* obj, const GXTlutObj* tlut) {
    if (!texture_pack::active()) return false;
    TexObjData t;
    std::memcpy(&t, obj, sizeof(t));
    if (!t.image) return false;
    // (whether the HD font has to rebuild its pages is asked here and now, also when the pack's files
    // are read where they are drawn: a page the pack replaces is not built)
    const char* const page = gxi::texture_name(t.image);
    const bool font = hdfont::scale() && hdfont::cell_of(page);
    if (font ? hdfont::over_pack() : !texture_pack::async()) return false;
    TlutObjData tl{};
    if (tlut) std::memcpy(&tl, tlut, sizeof(tl));
    texstream::Offer o;
    o.source = pack_source(t, tl.lut);
    o.tlutBytes = o.source.tlut ? tl.entries * 2u : 0;
    o.hash = data_hash(t.image, o.source.byteSize);
    o.tlutHash = tl.lut ? fnv(tl.lut, tl.entries * 2u, 4) : 0;
    o.mip = t.mipmap && t.maxLod > 0.0f;
    const bool prompts = glyphs::tagged(t.image) && glyphs::key() != 0;
    if (font || prompts) {
        o.name = texture_pack::name(o.source);
        std::string file;
        const bool has = texture_pack::lookup(o.name, file) != texture_pack::Lookup::kNone;
        if (font) hdfont::note_pack_page(page, o.name);
        if (!texture_pack::async()) return has;
        if (prompts && has) {
            if (!o.mip) o.edit = prompts_edit(t, tlut ? &tl : nullptr);
            if (!o.edit.run) return false;  // (the page keeps the game's image)
        }
    }
    return texstream::offer(t.image, std::move(o));
}

void gx_set_anisotropy(int level) {
    const int maxLevel = gx_caps().maxAnisotropy;
    g_anisotropy = std::clamp(level, 1, std::max(1, maxLevel));
    if (g_anisotropy > 1) g_anisotropyUsed = true;
}
