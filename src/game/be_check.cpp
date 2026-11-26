// --check-be: the byte-order detector of be_check.h. Only reached while g_checkBe is set.
#include "game/be_check.h"

#include "common/log.h"
#include "game/field.h"
#include "game/game.h"
#include "game/mdlware.h"
#include "game/memory.h"
#include "platform/crash.h"
#include "platform/host.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <utility>
#include <vector>

bool g_checkBe = false;

namespace {

struct Hit {
    std::string text;  // consumer and caller as logged first
    u32 count = 0;
    u32 looksBe = 0, looksNative = 0;
    u32 firstFrame = 0;
};
std::map<std::pair<const char*, void*>, Hit> g_hits;

struct ArcBlock {
    std::uintptr_t start, size;
    void* caller;
};
std::vector<ArcBlock> g_arcBlocks;

const char* region_name(std::uintptr_t a) {
    if (a >= 0x802430A0u && a < 0x803E75A0u) return "DOL .data";
    if (a >= 0x805AB3C0u && a < 0x805ABB60u) return "DOL .sdata";
    if (a >= 0x805AC680u && a < 0x805B73E0u) return "DOL .sdata2";
    if (a - g_beArcBase < g_beArcSize) return "archive memory";
    if (a - g_beSndBase < g_beSndSize) return "sound heap";
    if (a - reinterpret_cast<std::uintptr_t>(g_beStack) < kBeStackSize) return "BE stack frame";
    if (a >= 0x8057A068u && a < 0x805A6100u) return "sound library BSS";
    if ((a >= 0x805AC288u && a < 0x805AC4E8u) || (a >= 0x805AC4F4u && a < 0x805AC500u)) return "BE .sbss";
    if (a - 0x80563578u < 16u) return "debug battle layout";
    if (a - 0x8055B4C0u < 0x4000u) return "memory card header";
    if (a - 0x804A2C94u < 0xC64u) return "player/item status";
    return "native";
}

// Where in archive memory: the archive level and the alloc_arc_memory block (if a block was
// taken there; a later archive load may have replaced it).
std::string arc_detail(std::uintptr_t a) {
    char buf[384];
    int level = -1;
    std::uintptr_t best = 0;
    for (int l = 0; l < 32; ++l) {  // the level whose base is the closest one below a
        const auto lo = reinterpret_cast<std::uintptr_t>(g_arcBase[l]);
        if (lo && a >= lo && lo >= best) {
            best = lo;
            level = l;
        }
    }
    std::snprintf(buf, sizeof(buf), " +0x%X level %d", static_cast<unsigned>(a - g_beArcBase), level);
    std::string s = buf;
    for (const ArcBlock& b : g_arcBlocks) {
        if (a - b.start >= b.size) continue;
        char who[256];
        if (!describe_code_address(b.caller, who, sizeof(who))) std::snprintf(who, sizeof(who), "%p", b.caller);
        std::snprintf(buf, sizeof(buf), ", in a %u-byte alloc_arc_memory block of %s", static_cast<unsigned>(b.size),
                      who);
        s += buf;
        break;
    }
    return s;
}

// 1 a plausible float, -1 an implausible one (denormal, huge, NaN), 0 zero.
int float_score(u32 bits) {
    if (!(bits & 0x7FFFFFFFu)) return 0;
    f32 f;
    std::memcpy(&f, &bits, 4);
    if (!std::isfinite(f)) return -1;
    const f32 m = std::fabs(f);
    return m >= 1e-6f && m <= 1e8f ? 1 : -1;
}

u32 swap32(u32 v) { return (v >> 24) | ((v >> 8) & 0xFF00u) | ((v << 8) & 0xFF0000u) | (v << 24); }

// Scores the float words of up to four elements read natively and byte-swapped.
void score(const u8* p, unsigned bytes, const char* layout, int& native, int& swapped) {
    native = swapped = 0;
    const unsigned words = static_cast<unsigned>(std::strlen(layout));
    if (!words) return;
    for (unsigned e = 0; e < 4 && (e + 1) * words * 4 <= bytes; ++e) {
        for (unsigned w = 0; w < words; ++w) {
            if (layout[w] != 'f') continue;
            u32 v;
            std::memcpy(&v, p + (e * words + w) * 4, 4);
            native += float_score(v);
            swapped += float_score(swap32(v));
        }
    }
}

// The first element as native / swapped words ("f" words as floats, the rest in hex).
std::string sample(const u8* p, unsigned bytes, const char* layout) {
    std::string native = "native {", swapped = "swapped {";
    const unsigned words = static_cast<unsigned>(std::strlen(layout));
    char buf[48];
    for (unsigned w = 0; w < words && (w + 1) * 4 <= bytes; ++w) {
        u32 v;
        std::memcpy(&v, p + w * 4, 4);
        const u32 s = swap32(v);
        if (layout[w] == 'f') {
            f32 a, b;
            std::memcpy(&a, &v, 4);
            std::memcpy(&b, &s, 4);
            std::snprintf(buf, sizeof(buf), "%s%g", w ? " " : "", a);
            native += buf;
            std::snprintf(buf, sizeof(buf), "%s%g", w ? " " : "", b);
            swapped += buf;
        } else {
            std::snprintf(buf, sizeof(buf), "%s%08X", w ? " " : "", static_cast<unsigned>(v));
            native += buf;
            std::snprintf(buf, sizeof(buf), "%s%08X", w ? " " : "", static_cast<unsigned>(s));
            swapped += buf;
        }
    }
    return native + "} " + swapped + "}";
}

// The caller and the two functions above it ("a <- b <- c").
std::string caller_chain(void* caller) {
    void* frames[24] = {};
    const int n = capture_return_addresses(frames, 24);
    int at = -1;
    for (int i = 0; i < n; ++i)
        if (frames[i] == caller) {
            at = i;
            break;
        }
    std::string s;
    char buf[320];
    const int count = at < 0 ? 1 : (n - at < 3 ? n - at : 3);
    for (int k = 0; k < count; ++k) {
        void* pc = at < 0 ? caller : frames[at + k];
        if (!describe_code_address(pc, buf, sizeof(buf))) std::snprintf(buf, sizeof(buf), "%p", pc);
        if (k) s += " <- ";
        s += buf;
    }
    return s;
}

const char* mode_text(BeCheckMode mode) {
    switch (mode) {
    case kBeRead: return "native read of big-endian memory";
    case kBeWrite: return "native write into big-endian memory";
    case kBeAnyOrder: return "is_original_data disagrees with be_region";
    case kBeMemOrder: return "data not in mem<T>'s byte order";
    default: return "big-endian read of native memory";
    }
}

void summary() {
    if (g_hits.empty()) {
        log_warn("be-check summary: no hits");
        return;
    }
    log_warn("be-check summary: %u distinct hits (count, data looking big-endian / native, first frame)",
             static_cast<unsigned>(g_hits.size()));
    for (const auto& [key, h] : g_hits)
        log_warn("be-check summary: %6u  be %u / native %u  frame %u  %s", h.count, h.looksBe, h.looksNative,
                 h.firstFrame, h.text.c_str());
}

}  // namespace

void be_check_enable() {
    if (g_checkBe) return;
    g_checkBe = true;
    log_info("be-check: on (native consumers handed big-endian memory are logged once per caller)");
    std::atexit(summary);
}

void be_check(const char* consumer, const void* p, unsigned bytes, const char* layout, BeCheckMode mode,
              void* caller) {
    const auto a = reinterpret_cast<std::uintptr_t>(p);
    if (!a) return;
    // the frame copy texture (native BSS) is only ever written by GXCopyTex, which stores it the
    // way the texture decoder reads it back
    if (mode == kBeExpected && a - reinterpret_cast<std::uintptr_t>(&g_frameCopy[0]) < sizeof(g_frameCopy)) return;
    const auto last = a + (bytes ? bytes - 1 : 0);
    const bool be = be_region(a) || be_region(last);
    int native = 0, swapped = 0;
    const bool sampled = layout && mode != kBeWrite;
    bool hit;
    switch (mode) {
    case kBeRead:
    case kBeWrite: hit = be; break;
    case kBeAnyOrder: hit = be != is_original_data(p); break;
    case kBeMemOrder:
        if (!layout) return;
        score(static_cast<const u8*>(p), bytes, layout, native, swapped);
        hit = be ? native > swapped : swapped > native;
        break;
    default: hit = !be; break;
    }
    if (!hit) return;
    if (sampled && mode != kBeMemOrder) score(static_cast<const u8*>(p), bytes, layout, native, swapped);
    Hit& h = g_hits[{consumer, caller}];
    ++h.count;
    if (sampled && swapped > native) ++h.looksBe;
    if (sampled && native > swapped) ++h.looksNative;
    if (h.count > 1) return;
    h.firstFrame = host_frame_count();
    const std::uintptr_t r = be_region(a) ? a : last;
    std::string where = region_name(r);
    if (a - g_beArcBase < g_beArcSize) where += arc_detail(a);
    const std::string chain = caller_chain(caller);
    h.text = std::string(consumer) + " from " + chain;
    std::string data;
    if (sampled) {
        data = "; " + sample(static_cast<const u8*>(p), bytes, layout);
        data += swapped > native ? " -> looks big-endian" : native > swapped ? " -> looks native" : " -> unclear";
    }
    log_warn("be-check: %s: %s %08X..%08X [%s] frame %u stage %d area %d mode %d; from %s%s", consumer,
             mode_text(mode), static_cast<unsigned>(a), static_cast<unsigned>(last), where.c_str(), h.firstFrame,
             static_cast<int>(g_stage), static_cast<int>(g_area), static_cast<int>(g_gameMode), chain.c_str(),
             data.c_str());
}

void be_check_arc_alloc(const void* p, unsigned bytes, void* caller) {
    const auto a = reinterpret_cast<std::uintptr_t>(p);
    const std::uintptr_t size = bytes ? bytes : 1;
    for (auto it = g_arcBlocks.begin(); it != g_arcBlocks.end();) {
        if (it->start < a + size && a < it->start + it->size)
            it = g_arcBlocks.erase(it);
        else
            ++it;
    }
    g_arcBlocks.push_back({a, size, caller});
}
