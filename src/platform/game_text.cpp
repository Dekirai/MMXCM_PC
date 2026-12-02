// game_text.h: the dictionaries of common{E,F,G}.arc, decoded from the disc files.
#include "platform/game_text.h"

#include "common/log.h"
#include "common/types.h"
#include "platform/host.h"

#include <fstream>
#include <map>

namespace game_text {
namespace {

u16 be16(const u8* p) { return static_cast<u16>(p[0] << 8 | p[1]); }
u32 be32(const u8* p) { return static_cast<u32>(p[0]) << 24 | static_cast<u32>(p[1]) << 16 | p[2] << 8 | p[3]; }

void put_utf8(std::string& s, unsigned cp) {
    if (cp < 0x80) {
        s += static_cast<char>(cp);
    } else {  // (the codes below reach U+00FF at most)
        s += static_cast<char>(0xC0 | (cp >> 6));
        s += static_cast<char>(0x80 | (cp & 0x3F));
    }
}

// One character code of a dictionary entry (mdlware_text.cpp): digits and letters in the game's own
// order, the Latin-1 letters in the slots the European fonts give them, a little punctuation.
// Control codes and button icons have no text.
void append_code(std::string& s, u16 code) {
    if (code == 0x8B00 || code == 0x8C00) {  // half and full width space
        s += ' ';
        return;
    }
    if (code & 0x8000) return;
    const unsigned c = code & 0xFFF;
    if (c >= 0x092 && c <= 0x09B) s += static_cast<char>('0' + (c - 0x092));
    else if (c >= 0x09C && c <= 0x0B5) s += static_cast<char>('A' + (c - 0x09C));
    else if (c >= 0x0B6 && c <= 0x0CF) s += static_cast<char>('a' + (c - 0x0B6));
    else if (c >= 0x0D2 && c <= 0x111) put_utf8(s, 0xC0 + (c - 0x0D2));
    else {
        switch (c) {
        case 0x02: s += ','; break;
        case 0x03: s += '.'; break;
        case 0x05: s += ':'; break;
        case 0x06: s += ';'; break;
        case 0x07: s += '?'; break;
        case 0x08: s += '!'; break;
        case 0x1D: s += '/'; break;
        case 0x24: case 0x25: s += '\''; break;
        case 0x26: case 0x27: s += '"'; break;
        case 0x28: s += '('; break;
        case 0x29: s += ')'; break;
        case 0x3A: s += '+'; break;
        case 0x3B: s += '-'; break;
        case 0x49: put_utf8(s, 0xB0); break;  // degree sign
        case 0x51: s += '%'; break;
        case 0x53: s += '&'; break;
        default: break;
        }
    }
}

std::string trim(std::string s) {
    while (!s.empty() && s.back() == ' ') s.pop_back();
    size_t a = 0;
    while (a < s.size() && s[a] == ' ') ++a;
    return s.substr(a);
}

// A dictionary chunk (type 0x10): {be u32 info offset, be u32 codes offset, be u16 count} relative
// to its start; info holds {be s16 first code, be s16 code count} per entry.
void parse_dictionary(const std::vector<u8>& d, std::vector<std::string>& out) {
    if (d.size() < 10) return;
    const u32 info = be32(&d[0]), codes = be32(&d[4]);
    const u16 count = be16(&d[8]);
    out.reserve(count);
    for (u32 e = 0; e < count; ++e) {
        std::string s;
        const size_t rec = info + 4u * e;
        if (rec + 4 <= d.size()) {
            const s16 first = static_cast<s16>(be16(&d[rec])), n = static_cast<s16>(be16(&d[rec + 2]));
            for (s16 i = 0; first >= 0 && i < n; ++i) {
                const size_t at = codes + 2u * (static_cast<size_t>(first) + i);
                if (at + 2 > d.size()) break;
                append_code(s, be16(&d[at]));
            }
        }
        out.push_back(trim(s));
    }
}

// The chunk name packed by name2id: the first character in the lowest byte.
std::string chunk_name(u64 id) {
    std::string s;
    for (; id; id >>= 8) s += static_cast<char>(id & 0xFF);
    return s;
}

const char* const kFiles[3] = {"data/commonE.arc", "data/commonF.arc", "data/commonG.arc"};

struct Language {
    bool loaded = false;
    std::map<std::string, std::vector<std::string>> dics;
};
Language g_langs[3];

// Reads every dictionary of the archive: 32-byte chunk headers {be u64 name, be u16 more,
// be u16 type, be u32 size, 16 bytes}, each followed by its data; only the dictionaries are read.
void load(int lang, Language& out) {
    std::ifstream f(host_disc_path(kFiles[lang]), std::ios::binary);
    if (!f) {
        log_warn("game text: files/%s cannot be read; names are missing", kFiles[lang]);
        return;
    }
    f.seekg(0, std::ios::end);
    const u64 size = static_cast<u64>(f.tellg());
    for (u64 off = 0; off + 32 <= size;) {
        u8 h[32];
        f.seekg(static_cast<std::streamoff>(off));
        if (!f.read(reinterpret_cast<char*>(h), sizeof(h))) break;
        const u64 id = static_cast<u64>(be32(h)) << 32 | be32(h + 4);
        const u16 more = be16(h + 8), type = be16(h + 10);
        const u32 length = be32(h + 12);
        const u64 at = off + 32;
        if (type == 0x10 && at + length <= size) {
            std::vector<u8> data(length);
            f.seekg(static_cast<std::streamoff>(at));
            if (!f.read(reinterpret_cast<char*>(data.data()), length)) break;
            std::vector<std::string>& dic = out.dics[chunk_name(id)];
            if (dic.empty()) parse_dictionary(data, dic);
        }
        off = at + length;
        if (!more) break;
    }
}

}  // namespace

const std::vector<std::string>& dictionary(int lang, const char* name) {
    static const std::vector<std::string> none;
    if (lang < 0 || lang > 2) lang = 0;
    Language& l = g_langs[lang];
    if (!l.loaded) {
        l.loaded = true;  // (once: a missing file is not read again)
        load(lang, l);
    }
    const auto it = l.dics.find(name);
    return it != l.dics.end() ? it->second : none;
}

std::string entry(int lang, const char* name, int index) {
    const std::vector<std::string>& d = dictionary(lang, name);
    return index >= 0 && index < static_cast<int>(d.size()) ? d[index] : std::string();
}

}  // namespace game_text
