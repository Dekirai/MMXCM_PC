// Texture pack images in the background (gx_texstream.h).
#include "platform/gx/gx_texstream.h"

#include "common/log.h"
#include "platform/gx/gx_present.h"
#include "platform/perf.h"

#include <SDL3/SDL_timer.h>

#include <algorithm>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <vector>

namespace {

constexpr size_t kSlice = 1u << 20;             // one part of a large image's upload (bytes, whole rows)
constexpr size_t kFrameBytes = 32u << 20;       // uploaded in one frame at most, however fast it is,
constexpr size_t kDrawBytes = 96u << 20;        // and by the draws that ask for an image first
constexpr size_t kLoadBudget = 128u << 20;      // decoded images on their way that a draw waits for
constexpr size_t kOfferBudget = 64u << 20;      // ... and of all, up to which offered ones are started
constexpr size_t kPreparedBudget = 128u << 20;  // textures made and not drawn yet
constexpr u32 kOfferFrames = 600;               // an offer is good for about 10 seconds

struct Stream {
    enum Step { kWaiting, kLoading, kEditing, kUploading, kDone, kFailed } step = kWaiting;
    std::string key;
    texture_pack::Name name;
    texture_pack::Edit edit;
    u32 editId = 0;  // the worker's job (kEditing)
    bool mip = false;
    bool wanted = false;  // drawn already (with the original pixels), else offered
    bool known = false;   // its file was drawn before in this run: the first of the offers
    u32 generation = 0;   // texture_pack::generation()
    u32 order = 0;        // the first offered or wanted go first
    u32 since = 0;        // the frame it was offered, or wanted first
    u32 drawn = 0, drawnAt = 0;  // the frames drawn with the original pixels, and the last one
    std::shared_ptr<const texture_pack::Image> image;  // while it is uploaded
    int nextLevel = 0, nextRow = 0;
    size_t bytes = 0;
    int fileWidth = 0, fileHeight = 0, levels = 0;  // the pack's image
    texstream::Ready ready;
};

// An image offered: its name, once found (id: the worker's job; 0: done).
struct Known {
    texstream::Offer offer;
    u32 id = 0;
};

std::map<const u8*, Stream> g_streams;  // by the game's image
std::map<const u8*, Known> g_known;
std::vector<texture_pack::Named> g_named;
std::vector<texture_pack::Edited> g_edited;
std::set<std::string> g_unfit;  // images their edit cannot use (of generation g_unfitGeneration)
u32 g_knownGeneration = 0, g_unfitGeneration = 0, g_nameId = 0, g_editId = 0;
u32 g_frame = 1, g_order = 0;
u64 g_share = 0;                          // the time a frame may spend on uploads (performance counter ticks)
// What is left to upload with: g_limit and g_most are the budget, g_ticks and g_uploaded its use; one
// budget for gx_stream_textures (once a frame), one for the draws after it.
u64 g_limit = 0, g_ticks = 0;
size_t g_most = 0, g_uploaded = 0;
double g_rate = 0.0;                      // bytes a tick of the last whole levels' uploads
size_t g_ratio = 16;                      // a pack image's pixels per pixel of the game's (the last one's)
std::vector<texture_pack::Loaded> g_loaded;
// Textures dropped before anything drew them: a large one takes the driver several milliseconds to
// delete and a quick load drops several, so they go one a frame (more when many wait).
std::vector<GLuint> g_dead;

void release(Stream& s) {
    if (s.ready.texture) g_dead.push_back(s.ready.texture);
    texture_pack::discard(std::move(s.image));
    s = Stream{};
}

std::map<const u8*, Stream>::iterator drop(std::map<const u8*, Stream>::iterator it) {
    release(it->second);
    return g_streams.erase(it);
}

void budget(u64 limit, size_t most) {
    g_limit = limit;
    g_most = most;
    g_ticks = 0;
    g_uploaded = 0;
}

// Uploads the image as far as the budget allows; its texture is complete with kDone. Level 0, and for
// a texture sampled with mip levels the pack's own levels, or all of them generated when it has none.
// A level goes up in one call when the budget has the time (drivers take it several times faster than
// in parts), a level too large for that a part a frame. drawing: a draw waits, whole levels only.
void upload(Stream& s, bool drawing) {
    const u64 start = SDL_GetPerformanceCounter(), before = g_ticks;
    const auto spent = [&] { g_ticks = before + (SDL_GetPerformanceCounter() - start); };
    const texture_pack::Image& img = *s.image;
    const int levels = s.mip ? static_cast<int>(img.levels.size()) : 1;
    while (s.nextLevel < levels) {
        const int l = s.nextLevel, w = std::max(1, img.width >> l), h = std::max(1, img.height >> l);
        const size_t row = static_cast<size_t>(w) * 4, size = row * h;
        const u64 guess = static_cast<u64>(static_cast<double>(size) / g_rate);
        const bool whole = s.nextRow == 0 && size <= kFrameBytes &&
                           (size <= kSlice || guess <= g_limit + (drawing ? 0 : g_limit / 2));
        const bool first = !g_uploaded && !drawing;  // (something in every frame)
        if (whole ? !first && (g_uploaded + size > g_most || g_ticks + guess > g_limit)
                  : drawing || (!first && (g_uploaded >= g_most || g_ticks >= g_limit)))
            return;
        if (!s.ready.texture) glGenTextures(1, &s.ready.texture);
        glBindTexture(GL_TEXTURE_2D, s.ready.texture);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
        const u32* pixels = img.levels[static_cast<size_t>(l)].data();
        if (whole) {
            const u64 t = SDL_GetPerformanceCounter();
            glTexImage2D(GL_TEXTURE_2D, l, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels);
            const u64 took = SDL_GetPerformanceCounter() - t;
            if (size >= kSlice && took) g_rate += (static_cast<double>(size) / static_cast<double>(took) - g_rate) * 0.25;
            s.nextRow = h;
            g_uploaded += size;
        } else {
            if (s.nextRow == 0)
                glTexImage2D(GL_TEXTURE_2D, l, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
            const int rows = std::min(h - s.nextRow, std::max(1, static_cast<int>(kSlice / row)));
            glTexSubImage2D(GL_TEXTURE_2D, l, 0, s.nextRow, w, rows, GL_RGBA, GL_UNSIGNED_BYTE,
                            pixels + static_cast<size_t>(s.nextRow) * w);
            s.nextRow += rows;
            g_uploaded += row * rows;
        }
        if (s.nextRow == h) {
            ++s.nextLevel;
            s.nextRow = 0;
        }
        spent();
    }
    int top = levels - 1;
    if (s.mip && levels == 1) {
        while ((img.width >> (top + 1)) > 0 || (img.height >> (top + 1)) > 0) ++top;
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, top);
        gl.GenerateMipmap(GL_TEXTURE_2D);
    }
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, top);
    s.ready.maxLevel = top;
    s.step = Stream::kDone;
    texture_pack::discard(std::move(s.image));
    spent();
}

// The image to upload.
void begin_upload(Stream& s, std::shared_ptr<const texture_pack::Image> image) {
    s.image = std::move(image);
    s.bytes = s.image->bytes;
    s.ready.scale = static_cast<f32>(s.image->width) / static_cast<f32>(s.name.width);
    s.ready.arbitrary = s.image->arbitrary;
    s.step = Stream::kUploading;
}

// The pack's image.
void take_image(Stream& s, std::shared_ptr<const texture_pack::Image> image) {
    s.fileWidth = image->width;
    s.fileHeight = image->height;
    s.levels = static_cast<int>(image->levels.size());
    g_ratio = std::max<size_t>(1, image->levels[0].size() / (static_cast<size_t>(s.name.width) * s.name.height));
    if (!s.edit.run) {
        begin_upload(s, std::move(image));
        return;
    }
    s.bytes = image->bytes;
    s.editId = ++g_editId;
    s.step = Stream::kEditing;
    texture_pack::edit_later(s.editId, std::move(image), s.edit);
}

// Whether the pack's image `key` cannot be used with this edit (found out by an earlier try).
bool unfit(const std::string& key, const texture_pack::Edit& edit) {
    if (g_unfitGeneration != texture_pack::generation()) {
        g_unfit.clear();
        g_unfitGeneration = texture_pack::generation();
    }
    return edit.run && g_unfit.count(key);
}

// The memory a stream's image takes on its way (a guess while it is still read or edited).
size_t on_its_way(const Stream& s) {
    if (s.step == Stream::kUploading) return s.bytes;
    if (s.step == Stream::kEditing) return s.bytes * 2;
    return s.step == Stream::kLoading ? static_cast<size_t>(s.name.width) * s.name.height * 4 * g_ratio : 0;
}

// Decoded images on their way (bytes). Offers that find no room among the prepared textures can wait
// for a long time with their images, so those a draw waits for have a budget of their own, whatever
// the offers hold.
struct OnTheirWay {
    size_t wanted = 0, offered = 0;
    void add(const Stream& s) { (s.wanted ? wanted : offered) += on_its_way(s); }
    bool room(const Stream& s) const {
        const size_t all = wanted + offered;
        return s.wanted ? wanted < kLoadBudget : all < kOfferBudget;
    }
};

// A waiting stream, as soon as there is room: its image from the cache, or its file is read.
void start(Stream& s, OnTheirWay& loading) {
    if (!loading.room(s)) return;
    if (auto image = texture_pack::cached(s.key)) {
        take_image(s, std::move(image));
    } else {
        texture_pack::load(s.key, s.name, s.wanted);
        s.step = Stream::kLoading;
    }
    loading.add(s);
}

Stream& stream_for(const u8* image, const texture_pack::Name& name, const std::string& key, bool mip,
                   const texture_pack::Edit& edit) {
    const auto [it, made] = g_streams.try_emplace(image);
    Stream& s = it->second;
    const u32 generation = texture_pack::generation();
    if (made || s.key != key || s.mip != mip || s.edit.key != edit.key || s.generation != generation) {
        release(s);
        s.key = key;
        s.name = name;
        s.edit = edit;
        s.mip = mip;
        s.generation = generation;
        s.known = texture_pack::drawn(key);
        s.order = ++g_order;
        s.since = g_frame;
    }
    return s;
}

// An offered image whose name is known: read when the pack has one for it.
bool stream_offer(const u8* image, Known& k) {
    const texture_pack::Edit edit = std::move(k.offer.edit);
    k.offer.edit = {};
    std::string key;
    if (texture_pack::lookup(k.offer.name, key) == texture_pack::Lookup::kNone || unfit(key, edit)) return false;
    stream_for(image, k.offer.name, key, k.offer.mip, edit);
    return true;
}

}  // namespace

namespace texstream {

bool offer(const u8* image, Offer o) {
    if (g_knownGeneration != texture_pack::generation()) {
        g_known.clear();
        g_knownGeneration = texture_pack::generation();
    }
    Known& k = g_known[image];
    k.offer = std::move(o);
    k.id = 0;
    if (!k.offer.name.full.empty()) return stream_offer(image, k);
    if (++g_nameId == 0) ++g_nameId;
    k.id = g_nameId;
    texture_pack::name_later(k.id, k.offer.source, k.offer.tlutBytes);
    return false;
}

bool name_of(const u8* image, const texture_pack::Source& source, u64 hash, u64 tlutHash, texture_pack::Name& name) {
    const auto it = g_known.find(image);
    if (it == g_known.end() || it->second.id) return false;
    const Offer& o = it->second.offer;
    if (o.hash != hash || o.tlutHash != tlutHash || o.source.format != source.format ||
        o.source.width != source.width || o.source.height != source.height || o.source.tlut != source.tlut ||
        o.source.mipmapped != source.mipmapped)
        return false;
    name = o.name;
    return true;
}

State want(const u8* image, const texture_pack::Name& name, bool mip, const texture_pack::Edit& edit, Ready& out) {
    // (a worker still looks for the name it was offered with: not needed any more)
    if (const auto it = g_known.find(image); it != g_known.end() && it->second.id) g_known.erase(it);
    std::string key;
    if (texture_pack::lookup(name, key) == texture_pack::Lookup::kNone || unfit(key, edit)) {
        if (const auto it = g_streams.find(image); it != g_streams.end()) drop(it);
        return State::kNone;
    }
    Stream& s = stream_for(image, name, key, mip, edit);
    if (s.step == Stream::kFailed) {
        // (no memory for its edit: the original pixels, until the texture is built again and asks again)
        drop(g_streams.find(image));
        return State::kNone;
    }
    if (!s.wanted) {
        s.wanted = true;
        s.since = g_frame;
        if (s.step == Stream::kLoading) texture_pack::hurry(key);
    }
    if (s.step == Stream::kWaiting) {
        // (the workers can begin before this frame is over)
        OnTheirWay loading;
        for (const auto& [at, other] : g_streams) loading.add(other);
        start(s, loading);
    }
    if (s.step == Stream::kUploading) upload(s, true);
    return poll(image, out);
}

State poll(const u8* image, Ready& out) {
    const auto it = g_streams.find(image);
    if (it == g_streams.end()) return State::kNone;
    Stream& s = it->second;
    if (s.generation != texture_pack::generation()) {
        drop(it);
        return State::kNone;
    }
    if (s.step == Stream::kFailed) return State::kNone;  // (want() comes next and drops it)
    if (s.step != Stream::kDone) {
        if (s.drawnAt != g_frame) ++s.drawn;
        s.drawnAt = g_frame;
        return State::kPending;
    }
    texture_pack::note_used(s.key, s.fileWidth, s.fileHeight, s.levels, s.drawn);
    out = s.ready;
    g_streams.erase(it);
    return State::kReady;
}

void forget(const void* start, u32 size) {
    const u8* lo = static_cast<const u8*>(start);
    g_known.erase(g_known.lower_bound(lo), g_known.lower_bound(lo + size));
    for (auto it = g_streams.lower_bound(lo); it != g_streams.end() && it->first < lo + size;) it = drop(it);
}

}  // namespace texstream

void gx_stream_textures(double ms) {
    ++g_frame;
    const u64 drawn = g_ticks;  // (what the frame's draws spent)
    perf::count(perf::kTexStreamKiB, static_cast<u32>(g_uploaded >> 10));
    g_share = static_cast<u64>(ms * static_cast<double>(SDL_GetPerformanceFrequency()) / 1000.0);
    if (g_rate == 0.0) g_rate = 4e9 / static_cast<double>(SDL_GetPerformanceFrequency());  // (4 GB/s to begin with)
    // names found since the last frame: offers with an image in the pack become streams
    g_named.clear();
    texture_pack::collect_names(g_named);
    for (texture_pack::Named& n : g_named) {
        const auto it = g_known.find(n.image);
        if (it == g_known.end() || it->second.id != n.id) continue;  // (gone, or drawn meanwhile)
        it->second.id = 0;
        it->second.offer.name = std::move(n.name);
        stream_offer(n.image, it->second);
    }
    g_loaded.clear();
    texture_pack::collect(g_loaded);
    g_edited.clear();
    texture_pack::collect_edited(g_edited);
    if (!g_dead.empty()) {
        const size_t count = 1 + g_dead.size() / 16;
        glDeleteTextures(static_cast<GLsizei>(count), &g_dead[g_dead.size() - count]);
        g_dead.resize(g_dead.size() - count);
    }
    if (g_streams.empty()) {
        budget(2 * g_share, kDrawBytes);
        return;
    }
    perf::Scope zone(perf::kTexUpload);
    // the pack was read again or switched off (texture_get asks again), and offers that never came to
    // be read; the rest in its order, with the images that were read since the last frame
    const bool on = texture_pack::async();
    std::vector<Stream*> work;
    OnTheirWay loading;
    size_t prepared = 0;
    for (auto it = g_streams.begin(); it != g_streams.end();) {
        Stream& s = it->second;
        if (!on || s.generation != texture_pack::generation() ||
            (!s.wanted && (s.step == Stream::kFailed || (s.step == Stream::kWaiting && g_frame - s.since > kOfferFrames)))) {
            it = drop(it);
            continue;
        }
        if (s.step == Stream::kLoading)
            for (const texture_pack::Loaded& l : g_loaded) {
                if (l.key != s.key) continue;
                if (l.image) take_image(s, l.image);
                else s.step = Stream::kFailed;
                break;
            }
        else if (s.step == Stream::kEditing)
            for (texture_pack::Edited& e : g_edited) {
                if (e.id != s.editId) continue;
                if (e.image) {
                    begin_upload(s, std::move(e.image));
                } else {
                    s.step = Stream::kFailed;
                    if (e.noMemory) log_warn("texture pack: %s is not used for now (no memory)", s.key.c_str());
                    else if (!unfit(s.key, s.edit)) g_unfit.insert(s.key);
                }
                break;
            }
        loading.add(s);
        if (s.step == Stream::kDone) prepared += s.bytes;
        if (s.step != Stream::kDone && s.step != Stream::kFailed) work.push_back(&s);
        ++it;
    }
    g_loaded.clear();
    g_edited.clear();
    std::sort(work.begin(), work.end(), [](const Stream* a, const Stream* b) {
        if (a->wanted != b->wanted) return a->wanted;
        return !a->wanted && a->known != b->known ? a->known : a->order < b->order;
    });
    gl.ActiveTexture(GL_TEXTURE0);
    budget(g_share, kFrameBytes);
    bool crowded = false;
    for (Stream* s : work) {
        if (s->step == Stream::kWaiting) start(*s, loading);
        if (s->step != Stream::kUploading) continue;
        // (textures nobody drew yet only up to their budget; the image waits)
        if (!s->wanted && !s->ready.texture && prepared && prepared + s->bytes > kPreparedBudget) {
            crowded = true;
            continue;
        }
        if (!s->wanted && !s->ready.texture) prepared += s->bytes;
        // (not after draws that uploaded for longer than this frame's share)
        if (drawn <= g_share) upload(*s, false);
    }
    glBindTexture(GL_TEXTURE_2D, 0);
    if (crowded) {
        // the ones made long ago and still not drawn make room
        for (auto it = g_streams.begin(); it != g_streams.end();)
            it = it->second.step == Stream::kDone && g_frame - it->second.since > kOfferFrames ? drop(it) : std::next(it);
    }
    perf::count(perf::kTexStreamKiB, static_cast<u32>(g_uploaded >> 10));
    budget(2 * g_share, kDrawBytes);
}
