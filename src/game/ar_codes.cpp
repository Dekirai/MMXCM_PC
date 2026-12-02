// Action Replay codes with Dolphin's semantics (Core/ActionReplay.cpp):
// address word = subtype:2 type:3 size:2 address:25 (GC address
// 0x80000000 | the low 25 bits); type 0 writes (subtype 0 RAM write and
// fill, 1 write to pointer, 2 add), types 1..7 are conditions (equal, not
// equal, less/greater signed, less/greater unsigned, AND) whose subtype says
// what a false condition skips: 1 line, 2 lines, everything up to the
// "00000000 40000000" line, or the rest of the code.
//
// Gecko codes with the code handler's semantics for the code types that need
// no PowerPC code: the first byte is the code type (bit 0x10: relative to the
// pointer instead of the base address, bit 0x01: address bit 24), the
// address of a write or condition is base + the low 25 bits.
//
// Accesses go through mem<T>, so the console's byte order holds in the
// big-endian regions. The MASTER_WORK header (0x804A2060..0x804A2C94) is
// native: its 32-bit words, 16-bit and 8-bit fields hold their values in the
// PC's byte order. Where the field sizes are known (the words up to
// 0x804A21A8, the fields declared in game.h / field.h up to 0x804A21C7 and
// 0x804A21CE) an access is carried out byte by byte, each console byte at the
// place the port keeps it, so 8/16-bit codes there act as on the console.
// Elsewhere in the header only accesses of a field's own size do
// (ar_header_caveat / gecko_header_caveat find the others).
#include "game/ar_codes.h"

#include "common/log.h"
#include "game/memory.h"

#include <cstdio>
#include <cstring>
#include <fstream>
#include <vector>

namespace {

struct ArCode {
    std::string name;
    CodeLines lines;
};
std::vector<ArCode> g_codes;

constexpr u32 kRamBase = 0x80000000u;
constexpr u32 kRamEnd = 0x81800000u;

bool valid(u32 a, u32 n) { return a >= kRamBase && a + n <= kRamEnd && a + n > a; }

// ---- the native MASTER_WORK header

constexpr u32 kHeaderStart = 0x804A2060u, kHeaderEnd = 0x804A2C94u;
constexpr u32 kHeaderWordsEnd = 0x804A21A8u;  // g_frameCount .. g_dispMode: 32-bit words only
struct Field {
    u32 start, size;
};
// The header's other fields of known size (game.h, field.h).
constexpr Field kFields[] = {
    {0x804A21A8u, 2}, {0x804A21AAu, 2}, {0x804A21ACu, 4}, {0x804A21B0u, 2}, {0x804A21B2u, 2},
    {0x804A21B4u, 4}, {0x804A21B8u, 4}, {0x804A21BCu, 4}, {0x804A21C0u, 1}, {0x804A21C1u, 1},
    {0x804A21C2u, 1}, {0x804A21C3u, 1}, {0x804A21C4u, 1}, {0x804A21C5u, 1}, {0x804A21C6u, 1},
    {0x804A21C7u, 1}, {0x804A21CEu, 2},
};

// Where the port keeps the console's byte `a` of the header; false for a byte whose field size
// is not known.
bool header_byte(u32 a, u32& native) {
    if (a >= kHeaderStart && a < kHeaderWordsEnd) {
        const u32 s = a & ~3u;
        native = s + 3 - (a - s);
        return true;
    }
    for (const Field& f : kFields)
        if (a - f.start < f.size) {
            native = f.start + f.size - 1 - (a - f.start);
            return true;
        }
    return false;
}
bool in_header(u32 a, u32 n) { return a < kHeaderEnd && a + n > kHeaderStart; }
// [a, a + n) lies on header fields of known size only.
bool header_mapped(u32 a, u32 n) {
    u32 x = 0;
    for (u32 i = 0; i < n; ++i)
        if (!header_byte(a + i, x)) return false;
    return true;
}
// An 8/16-bit access [a, a + n) that may not act as on the console.
bool header_caveat(u32 a, u32 n) { return in_header(a, n) && !header_mapped(a, n); }

u32 access_size(int size) { return size == 0 ? 1u : size == 1 ? 2u : 4u; }

u32 load(u32 a, int size) {
    const u32 n = access_size(size);
    if (!valid(a, n)) return 0;
    if (in_header(a, n) && header_mapped(a, n)) {
        u32 v = 0, x = 0;
        for (u32 i = 0; i < n; ++i) {
            header_byte(a + i, x);
            v = v << 8 | *reinterpret_cast<const u8*>(static_cast<std::uintptr_t>(x));
        }
        return v;
    }
    switch (size) {
    case 0: return static_cast<u32>(mem<u8>(a));
    case 1: return static_cast<u32>(mem<u16>(a));
    default: return static_cast<u32>(mem<u32>(a));
    }
}
void store(u32 a, int size, u32 v) {
    const u32 n = access_size(size);
    if (!valid(a, n)) return;
    if (in_header(a, n) && header_mapped(a, n)) {
        u32 x = 0;
        for (u32 i = 0; i < n; ++i) {
            header_byte(a + i, x);
            *reinterpret_cast<u8*>(static_cast<std::uintptr_t>(x)) = static_cast<u8>(v >> (8 * (n - 1 - i)));
        }
        return;
    }
    switch (size) {
    case 0: mem<u8>(a) = static_cast<u8>(v); break;
    case 1: mem<u16>(a) = static_cast<u16>(v); break;
    default: mem<u32>(a) = v; break;
    }
}
f32 as_f32(u32 v) {
    f32 f;
    std::memcpy(&f, &v, 4);
    return f;
}
u32 as_u32(f32 f) {
    u32 v;
    std::memcpy(&v, &f, 4);
    return v;
}

// ---- Action Replay

// type 0: writes. Returns false for a code Dolphin does not support here.
bool write_code(u32 addr, int size, int subtype, u32 data, const std::string& name) {
    const u32 a = kRamBase | (addr & 0x01FFFFFFu);
    switch (subtype) {
    // (size 3, a float, writes its 32 bits as size 2 does, as in Dolphin; only the add is a float add)
    case 0: {  // RAM write (and fill: the count in the high bits)
        u32 count = size == 0 ? data >> 8 : size == 1 ? data >> 16 : 0;
        for (u32 i = 0; i <= count; ++i) {
            if (size == 0) store(a + i, 0, data & 0xFF);
            else if (size == 1) store(a + 2 * i, 1, data & 0xFFFF);
            else store(a, 2, data);
        }
        return true;
    }
    case 1: {  // write to pointer
        u32 ptr = load(a, 2);
        if (size == 0) store(ptr + (data >> 8), 0, data & 0xFF);
        else if (size == 1) store(ptr + ((data >> 16) << 1), 1, data & 0xFFFF);
        else store(ptr, 2, data);
        return true;
    }
    case 2:  // add
        if (size == 0) store(a, 0, load(a, 0) + (data & 0xFF));
        else if (size == 1) store(a, 1, load(a, 1) + (data & 0xFFFF));
        else if (size == 2) store(a, 2, load(a, 2) + data);
        else store(a, 2, as_u32(as_f32(load(a, 2)) + static_cast<f32>(data)));
        return true;
    default:
        log_once("AR code %s: master code / subtype 3 not supported", name.c_str());
        return false;
    }
}

// types 1..7: the condition's value
bool condition(u32 addr, int size, int type, u32 data) {
    const u32 a = kRamBase | (addr & 0x01FFFFFFu);
    u32 mask = size == 0 ? 0xFFu : size == 1 ? 0xFFFFu : 0xFFFFFFFFu;
    u32 v = load(a, size) & mask, d = data & mask;
    if (size == 3) {
        f32 fv = as_f32(load(a, 2)), fd = as_f32(data);
        switch (type) {
        case 1: return fv == fd;
        case 2: return fv != fd;
        case 3: case 5: return fv < fd;
        case 4: case 6: return fv > fd;
        default: return (load(a, 2) & data) != 0;
        }
    }
    auto sx = [size](u32 x) -> s32 {
        return size == 0 ? static_cast<s8>(x) : size == 1 ? static_cast<s16>(x) : static_cast<s32>(x);
    };
    switch (type) {
    case 1: return v == d;
    case 2: return v != d;
    case 3: return sx(v) < sx(d);
    case 4: return sx(v) > sx(d);
    case 5: return v < d;
    case 6: return v > d;
    default: return (v & d) != 0;
    }
}

char g_reason[96];
const char* hex_reason(const char* fmt, u32 v) {
    std::snprintf(g_reason, sizeof(g_reason), fmt, v);
    return g_reason;
}

// ---- Gecko

// The code handler's state for one code.
struct Gecko {
    u32 ba = kRamBase, po = kRamBase;
    std::vector<bool> conds;  // the open conditions, innermost last
    u32 falseCount = 0;       // ... that are false: nothing but conditions and terminators runs
    void push(bool c) {
        conds.push_back(c);
        if (!c) ++falseCount;
    }
    void pop(u32 n) {
        for (; n && !conds.empty(); --n) {
            if (!conds.back()) --falseCount;
            conds.pop_back();
        }
    }
    void reset_bases(u32 d) {
        if (d >> 16) ba = d & 0xFFFF0000u;
        if (d & 0xFFFFu) po = d << 16;
    }
};

// Empty for a Gecko code type the port runs; else why not.
const char* gecko_type_reason(u32 w) {
    const u32 ct = w >> 24, kind = ct & 0xFE;
    if (ct < 0x20) return ((ct >> 1) & 7) <= 4 ? "" : hex_reason("Gecko code type %02X is not known", kind);
    if (ct < 0x40) return "";
    if (ct < 0x60) {
        const u32 sub = (ct - 0x40) >> 1;
        if (sub == 3 || sub == 7) return hex_reason("code type %02X (code handler address) is not supported", kind);
        if (sub >= 8) return hex_reason("Gecko code type %02X is not known", kind);
        if ((w >> 12) & 0xF) return hex_reason("code type %02X with a Gecko register is not supported", kind);
        return "";
    }
    if (ct < 0x80) return hex_reason("code type %02X (repeat, goto, subroutine) is not supported", kind);
    if (ct < 0xA0) return hex_reason("code type %02X (Gecko registers) is not supported", kind);
    if (ct < 0xC0) return hex_reason("code type %02X (register and counter conditions) is not supported", kind);
    if (kind == 0xCE || kind == 0xDE) return "";
    if (kind == 0xC0) return "code type C0 (runs PowerPC assembly) is not supported";
    if (kind == 0xC2 || kind == 0xD2) return hex_reason("code type %02X (inserts PowerPC assembly) is not supported", kind);
    if (kind == 0xC6 || kind == 0xD6) return hex_reason("code type %02X (writes a branch) is not supported", kind);
    if (kind == 0xCC) return "code type CC (on/off switch) is not supported";
    if (kind == 0xE0 || kind == 0xE2 || kind == 0xF0) return "";
    if (kind == 0xF2 || kind == 0xF4) return hex_reason("code type %02X (inserts PowerPC assembly) is not supported", kind);
    if (kind == 0xF6) return "code type F6 (memory search) is not supported";
    return hex_reason("code type %02X is not supported", kind);
}

// The lines a Gecko line takes (string writes and serial writes carry data lines).
size_t gecko_extra_lines(u32 w, u32 d) {
    const u32 ct = w >> 24;
    if (ct >= 0x20) return 0;
    const u32 sub = (ct >> 1) & 7;
    // (in 64 bits: d + 7 must not wrap for a length near 0xFFFFFFFF)
    return sub == 3 ? static_cast<size_t>((static_cast<u64>(d) + 7) / 8) : sub == 4 ? 1 : 0;
}

}  // namespace

// ---------------------------------------------------------------- Action Replay

void ar_run_code(const CodeLines& lines, const std::string& name) {
    bool skipToEnd = false;  // a false "skip all" condition: until 00000000 40000000
    for (size_t i = 0; i < lines.size(); ++i) {
        const u32 addr = lines[i].first, data = lines[i].second;
        if (addr == 0) {
            const u32 zcode = data >> 29;
            if (zcode == 0) return;  // end of code
            if (zcode == 2) {        // back to normal execution
                skipToEnd = false;
                continue;
            }
            log_once("AR code %s: zero code %08X not supported", name.c_str(), data);
            return;
        }
        if (skipToEnd) continue;
        const int size = (addr >> 25) & 3, type = (addr >> 27) & 7, subtype = (addr >> 30) & 3;
        if (type == 0) {
            if (!write_code(addr, size, subtype, data, name)) return;
            continue;
        }
        if (condition(addr, size, type, data)) continue;
        switch (subtype) {
        case 0: i += 1; break;  // skip the next line
        case 1: i += 2; break;  // skip the next two lines
        case 2: skipToEnd = true; break;
        default: return;        // the rest of the code
        }
    }
}

std::string ar_check(const CodeLines& lines) {
    for (const auto& [addr, data] : lines) {
        if (addr == 0) {
            const u32 zcode = data >> 29;
            if (zcode == 0) return {};
            if (zcode == 2) continue;
            return hex_reason("zero code %08X (row, copy or fill and slide) is not supported", data);
        }
        const int type = (addr >> 27) & 7, subtype = (addr >> 30) & 3;
        if (type != 0) continue;
        if (subtype == 3) return "master codes (subtype 3) are not supported";
    }
    return {};
}

bool ar_header_caveat(const CodeLines& lines) {
    for (const auto& [addr, data] : lines) {
        if (addr == 0) {
            if ((data >> 29) == 0) return false;
            continue;
        }
        const int size = (addr >> 25) & 3, type = (addr >> 27) & 7, subtype = (addr >> 30) & 3;
        if (size >= 2) continue;
        const u32 a = kRamBase | (addr & 0x01FFFFFFu), n = access_size(size);
        if (type == 0 && subtype == 1) continue;  // (through a pointer: not known here)
        const u32 count = type == 0 && subtype == 0 ? (size == 0 ? data >> 8 : data >> 16) + 1 : 1;
        if (header_caveat(a, n * count)) return true;
    }
    return false;
}

bool ar_load(const std::string& path) {
    g_codes.clear();
    std::ifstream in(path);
    if (!in) {
        log_error("AR: cannot open %s", path.c_str());
        return false;
    }
    std::string line;
    int n = 0;
    while (std::getline(in, line)) {
        ++n;
        while (!line.empty() && (line.back() == '\r' || line.back() == ' ' || line.back() == '\t')) line.pop_back();
        size_t s = line.find_first_not_of(" \t");
        if (s == std::string::npos) continue;
        line.erase(0, s);
        if (line[0] == '#' || line[0] == '[') continue;
        if (line[0] == '$') {
            g_codes.push_back(ArCode{line.substr(1), {}});
            continue;
        }
        unsigned a = 0, d = 0;
        char extra = 0;
        if (std::sscanf(line.c_str(), "%8x %8x %c", &a, &d, &extra) != 2) {
            log_error("AR: %s line %d is not \"XXXXXXXX YYYYYYYY\": %s", path.c_str(), n, line.c_str());
            g_codes.clear();
            return false;
        }
        if (g_codes.empty()) g_codes.push_back(ArCode{"(unnamed)", {}});
        g_codes.back().lines.emplace_back(a, d);
    }
    size_t lines = 0;
    for (const ArCode& c : g_codes) lines += c.lines.size();
    log_info("AR: %zu codes (%zu lines) from %s", g_codes.size(), lines, path.c_str());
    return true;
}

void ar_run() {
    for (const ArCode& c : g_codes) ar_run_code(c.lines, c.name);
}

// ---------------------------------------------------------------- Gecko

void gecko_run_code(const CodeLines& lines, const std::string& name) {
    Gecko g;
    for (size_t i = 0; i < lines.size(); ++i) {
        const u32 w = lines[i].first, d = lines[i].second;
        const u32 ct = w >> 24, kind = ct & 0xFE;
        const bool exec = g.falseCount == 0;
        const u32 base = (ct & 0x10) ? g.po : g.ba;
        if (ct < 0x20) {  // RAM writes
            const u32 a = base + (w & 0x01FFFFFFu);
            switch ((ct >> 1) & 7) {
            case 0:  // 8-bit write and fill
                if (exec)
                    for (u32 k = 0; k <= d >> 16; ++k) store(a + k, 0, d & 0xFF);
                break;
            case 1:  // 16-bit write and fill
                if (exec)
                    for (u32 k = 0; k <= d >> 16; ++k) store(a + 2 * k, 1, d & 0xFFFF);
                break;
            case 2: // 32-bit write
                if (exec) store(a, 2, d);
                break;
            case 3:  // string write: d bytes in the next lines
                for (u32 k = 0; exec && k < d && i + 1 + k / 8 < lines.size(); ++k) {
                    const auto& data = lines[i + 1 + k / 8];
                    const u32 word = k % 8 < 4 ? data.first : data.second;
                    store(a + k, 0, word >> (24 - 8 * (k % 4)));
                }
                i += gecko_extra_lines(w, d);
                break;
            case 4: {  // serial write: TNNNZZZZ VVVVVVVV in the next line
                if (i + 1 >= lines.size()) return;
                const u32 w2 = lines[i + 1].first, d2 = lines[i + 1].second;
                ++i;
                if (!exec) break;
                const int size = static_cast<int>(w2 >> 28);
                const u32 count = ((w2 >> 16) & 0xFFF) + 1, step = w2 & 0xFFFF;
                u32 at = a, v = d;
                for (u32 k = 0; k < count; ++k, at += step, v += d2) store(at, size > 2 ? 2 : size, v);
                break;
            }
            default:
                log_once("Gecko code %s: code type %02X not supported", name.c_str(), kind);
                return;
            }
            continue;
        }
        if (ct < 0x40) {  // conditions; address bit 0: an endif first
            u32 off = w & 0x01FFFFFFu;
            if (off & 1) {
                g.pop(1);
                off &= ~1u;
            }
            const u32 a = base + off, sub = (ct >> 1) & 7;
            bool c;
            if (sub < 4) {
                const u32 v = load(a, 2);
                c = sub == 0 ? v == d : sub == 1 ? v != d : sub == 2 ? v > d : v < d;
            } else {  // 16 bits; the mask's set bits are ignored
                const u32 v = load(a, 1) & ~(d >> 16) & 0xFFFFu, y = d & 0xFFFFu;
                c = sub == 4 ? v == y : sub == 5 ? v != y : sub == 6 ? v > y : v < y;
            }
            g.push(c);
            continue;
        }
        if (ct < 0x60 && *gecko_type_reason(w) == 0) {  // base address and pointer
            if (!exec) continue;
            const u32 sub = (ct - 0x40) >> 1, t = (w >> 20) & 0xF, y = (w >> 16) & 0xF;
            u32 a = d;
            if (y == 1) a += g.ba;
            else if (y == 2) a += g.po;
            u32& reg = sub < 4 ? g.ba : g.po;
            switch (sub & 3) {
            case 0: {  // load from memory
                const u32 v = valid(a, 4) ? load(a, 2) : 0;
                reg = t ? reg + v : v;
                break;
            }
            case 1: reg = t ? reg + a : a; break;  // set
            default: store(a, 2, reg); break;     // store
            }
            continue;
        }
        if (kind == 0xCE || kind == 0xDE) {  // the base address / pointer in a range
            if (w & 1) g.pop(1);
            const u32 r = kind == 0xCE ? g.ba : g.po;
            g.push(r >= (d & 0xFFFF0000u) && r < (d << 16));
            continue;
        }
        if (kind == 0xE0) {  // full terminator
            g.pop(static_cast<u32>(g.conds.size()));
            g.reset_bases(d);
            continue;
        }
        if (kind == 0xE2) {  // endifs, else
            g.pop(w & 0xFF);
            if (((w >> 20) & 0xF) && !g.conds.empty()) {
                const bool was = g.conds.back();
                g.conds.back() = !was;
                if (was) ++g.falseCount;
                else --g.falseCount;
            }
            g.reset_bases(d);
            continue;
        }
        if (kind == 0xF0) return;  // end of the codes
        log_once("Gecko code %s: code type %02X not supported", name.c_str(), kind);
        return;
    }
}

std::string gecko_check(const CodeLines& lines) {
    for (size_t i = 0; i < lines.size(); ++i) {
        const u32 w = lines[i].first, d = lines[i].second;
        const char* reason = gecko_type_reason(w);
        if (*reason) return reason;
        if ((w >> 24 & 0xFE) == 0xF0) return {};
        const size_t extra = gecko_extra_lines(w, d);
        if (extra > lines.size() - 1 - i) return "a string or serial write misses its data lines";
        i += extra;
    }
    return {};
}

bool gecko_header_caveat(const CodeLines& lines) {
    u32 ba = kRamBase;
    bool baKnown = true;
    for (size_t i = 0; i < lines.size(); ++i) {
        const u32 w = lines[i].first, d = lines[i].second;
        const u32 ct = w >> 24, kind = ct & 0xFE;
        if (kind == 0xE0 || kind == 0xE2) {
            if (d >> 16) {
                ba = d & 0xFFFF0000u;
                baKnown = true;
            }
            continue;
        }
        if (ct >= 0x40 && ct < 0x60) {
            baKnown = baKnown && ct >= 0x48;  // (pointer codes leave the base address alone)
            continue;
        }
        if (ct >= 0x40 || (ct & 0x10) || !baKnown) {
            i += gecko_extra_lines(w, d);
            continue;
        }
        const u32 a = ba + (w & 0x01FFFFFEu), sub = (ct >> 1) & 7;
        if (ct < 0x20) {
            if (sub == 0 && header_caveat(a, (d >> 16) + 1)) return true;
            if (sub == 1 && header_caveat(a, 2 * ((d >> 16) + 1))) return true;
            if (sub == 3 && header_caveat(a, d)) return true;
            if (sub == 4 && i + 1 < lines.size() && (lines[i + 1].first >> 28) < 2 &&
                header_caveat(a, access_size(static_cast<int>(lines[i + 1].first >> 28))))
                return true;
            i += gecko_extra_lines(w, d);
        } else if (sub >= 4 && header_caveat(a, 2)) {
            return true;
        }
    }
    return false;
}
