// Action Replay codes with Dolphin's semantics (Core/ActionReplay.cpp):
// address word = subtype:2 type:3 size:2 address:25 (GC address
// 0x80000000 | the low 25 bits); type 0 writes (subtype 0 RAM write and
// fill, 1 write to pointer, 2 add), types 1..7 are conditions (equal, not
// equal, less/greater signed, less/greater unsigned, AND) whose subtype says
// what a false condition skips: 1 line, 2 lines, everything up to the
// "00000000 40000000" line, or the rest of the code. Accesses go through
// mem<T>, so the console's byte order holds in the big-endian regions; in
// the native-word MASTER_WORK header (0x804A2060..0x804A2C94) only 32-bit
// codes on its 32-bit fields mean the same as on the console.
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
    std::vector<std::pair<u32, u32>> lines;
};
std::vector<ArCode> g_codes;

constexpr u32 kRamBase = 0x80000000u;
constexpr u32 kRamEnd = 0x81800000u;

bool valid(u32 a, u32 n) { return a >= kRamBase && a + n <= kRamEnd; }

u32 load(u32 a, int size) {
    switch (size) {
    case 0: return valid(a, 1) ? static_cast<u32>(mem<u8>(a)) : 0;
    case 1: return valid(a, 2) ? static_cast<u32>(mem<u16>(a)) : 0;
    default: return valid(a, 4) ? static_cast<u32>(mem<u32>(a)) : 0;
    }
}
void store(u32 a, int size, u32 v) {
    switch (size) {
    case 0:
        if (valid(a, 1)) mem<u8>(a) = static_cast<u8>(v);
        break;
    case 1:
        if (valid(a, 2)) mem<u16>(a) = static_cast<u16>(v);
        break;
    default:
        if (valid(a, 4)) mem<u32>(a) = v;
        break;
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

// type 0: writes. Returns false for a code Dolphin does not support here.
bool write_code(u32 addr, int size, int subtype, u32 data, const ArCode& code) {
    const u32 a = kRamBase | (addr & 0x01FFFFFFu);
    switch (subtype) {
    case 0: {  // RAM write (and fill: the count in the high bits)
        u32 count = size == 0 ? data >> 8 : size == 1 ? data >> 16 : 0;
        for (u32 i = 0; i <= count; ++i) {
            if (size == 0) store(a + i, 0, data & 0xFF);
            else if (size == 1) store(a + 2 * i, 1, data & 0xFFFF);
            else if (size == 2) store(a, 2, data);
            else return false;
        }
        return true;
    }
    case 1: {  // write to pointer
        u32 ptr = load(a, 2);
        if (size == 0) store(ptr + (data >> 8), 0, data & 0xFF);
        else if (size == 1) store(ptr + ((data >> 16) << 1), 1, data & 0xFFFF);
        else if (size == 2) store(ptr, 2, data);
        else return false;
        return true;
    }
    case 2:  // add
        if (size == 0) store(a, 0, load(a, 0) + (data & 0xFF));
        else if (size == 1) store(a, 1, load(a, 1) + (data & 0xFFFF));
        else if (size == 2) store(a, 2, load(a, 2) + data);
        else store(a, 2, as_u32(as_f32(load(a, 2)) + static_cast<f32>(data)));
        return true;
    default:
        log_once("AR code %s: master code / subtype 3 not supported", code.name.c_str());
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

void run_code(const ArCode& code) {
    bool skipToEnd = false;  // a false "skip all" condition: until 00000000 40000000
    for (size_t i = 0; i < code.lines.size(); ++i) {
        const u32 addr = code.lines[i].first, data = code.lines[i].second;
        if (addr == 0) {
            const u32 zcode = data >> 29;
            if (zcode == 0) return;  // end of code
            if (zcode == 2) {        // back to normal execution
                skipToEnd = false;
                continue;
            }
            log_once("AR code %s: zero code %08X not supported", code.name.c_str(), data);
            return;
        }
        if (skipToEnd) continue;
        const int size = (addr >> 25) & 3, type = (addr >> 27) & 7, subtype = (addr >> 30) & 3;
        if (type == 0) {
            if (!write_code(addr, size, subtype, data, code)) return;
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

}  // namespace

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
    for (const ArCode& c : g_codes) run_code(c);
}
