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
    } else if (cp < 0x800) {
        s += static_cast<char>(0xC0 | (cp >> 6));
        s += static_cast<char>(0x80 | (cp & 0x3F));
    } else {  // (encode's arrows, stars and quotes; nothing above U+FFFF)
        s += static_cast<char>(0xE0 | (cp >> 12));
        s += static_cast<char>(0x80 | ((cp >> 6) & 0x3F));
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

// set_amount: the changed names (dictionary, entry), and the disc's ones of the languages read so far.
using Entry = std::pair<std::string, int>;
std::map<Entry, int> g_amounts;
std::map<Entry, std::string> g_disc[3];

// `s` with the number at its end replaced (as it is without one).
std::string with_amount(std::string s, int amount) {
    size_t n = s.size();
    while (n > 0 && s[n - 1] >= '0' && s[n - 1] <= '9') --n;
    return n == s.size() ? s : s.substr(0, n) + std::to_string(amount);
}

void apply_amount(int lang, const Entry& e, int amount) {
    const auto dic = g_langs[lang].dics.find(e.first);
    if (dic == g_langs[lang].dics.end() || e.second < 0 || e.second >= static_cast<int>(dic->second.size())) return;
    std::string& shown = dic->second[static_cast<size_t>(e.second)];
    const std::string& disc = g_disc[lang].try_emplace(e, shown).first->second;
    shown = amount > 0 ? with_amount(disc, amount) : disc;
}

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
        for (const auto& [e, amount] : g_amounts) apply_amount(lang, e, amount);
    }
    const auto it = l.dics.find(name);
    return it != l.dics.end() ? it->second : none;
}

std::string entry(int lang, const char* name, int index) {
    const std::vector<std::string>& d = dictionary(lang, name);
    return index >= 0 && index < static_cast<int>(d.size()) ? d[index] : std::string();
}

void set_amount(const char* name, int index, int amount) {
    const Entry e{name, index};
    if (amount > 0) g_amounts[e] = amount;
    else if (!g_amounts.erase(e)) return;
    for (int lang = 0; lang < 3; ++lang)
        if (g_langs[lang].loaded) apply_amount(lang, e, amount);
}

std::string original(int lang, const char* name, int index) {
    if (lang < 0 || lang > 2) lang = 0;
    const std::string shown = entry(lang, name, index);  // (reads the archive)
    const auto disc = g_disc[lang].find({name, index});
    return disc != g_disc[lang].end() ? disc->second : shown;
}

// ------------------------------------------------------------------- encode

namespace {

// The characters encode() knows beyond the letters and digits: the punctuation append_code decodes
// and the further symbols of the PAL fonts mj01e / mj02e (the glyphs behind these codes were
// checked against the decoded font sheets).
struct Symbol {
    unsigned cp;
    u16 code;
};
constexpr Symbol kSymbols[] = {
    {',', 0x002},    {'.', 0x003},    {':', 0x005},    {';', 0x006},    {'?', 0x007},    {'!', 0x008},
    {'/', 0x01D},    {'\\', 0x01E},   {'~', 0x01F},    {'_', 0x010},    {'^', 0x00E},    {'`', 0x00C},
    {'\'', 0x025},   {'"', 0x027},    {'(', 0x028},    {')', 0x029},    {'+', 0x03A},    {'-', 0x03B},
    {'=', 0x03F},    {'<', 0x041},    {'>', 0x042},    {'%', 0x051},    {'&', 0x053},    {'*', 0x054},
    {0xB0, 0x049},   {0xB4, 0x00B},   {0xA8, 0x00D},   {0xB7, 0x004},   {0xAE, 0x1A0},   {0x153, 0x23F},
    {0x2026, 0x022}, {0x2018, 0x024}, {0x2019, 0x025}, {0x201C, 0x026}, {0x201D, 0x027}, {0x2192, 0x066},
    {0x2190, 0x067}, {0x2191, 0x068}, {0x2193, 0x069}, {0x2606, 0x057}, {0x2605, 0x058}, {0x266A, 0x08D},
};

// The controller icons of the font (icon24 columns 0..9; gx_glyphs paints them for the controller
// in use).
struct Icon {
    const char* name;
    u16 code;
};
constexpr Icon kIcons[] = {{"A", 0x20B}, {"B", 0x20C}, {"Y", 0x20D},     {"X", 0x20E},     {"L", 0x20F},
                           {"R", 0x210}, {"Z", 0x211}, {"C", 0x212}, {"STICK", 0x213}, {"START", 0x214}};

constexpr u16 kUnknown = 0x007;  // '?'

// The text code of a character, 0 when the fonts lack it.
u16 char_code(unsigned cp) {
    if (cp >= '0' && cp <= '9') return static_cast<u16>(0x092 + (cp - '0'));
    if (cp >= 'A' && cp <= 'Z') return static_cast<u16>(0x09C + (cp - 'A'));
    if (cp >= 'a' && cp <= 'z') return static_cast<u16>(0x0B6 + (cp - 'a'));
    if (cp >= 0xC0 && cp <= 0xFF) return static_cast<u16>(0x0D2 + (cp - 0xC0));
    for (const Symbol& s : kSymbols)
        if (s.cp == cp) return s.code;
    return 0;
}

// The next code point of `s` from `i` (U+FFFD for a broken sequence).
unsigned next_cp(std::string_view s, size_t& i) {
    const auto b = static_cast<unsigned char>(s[i++]);
    if (b < 0x80) return b;
    int more = b >= 0xF0 ? 3 : b >= 0xE0 ? 2 : b >= 0xC0 ? 1 : -1;
    if (more < 0) return 0xFFFD;
    unsigned cp = b & (0x3F >> more);
    for (; more > 0; --more) {
        if (i >= s.size() || (static_cast<unsigned char>(s[i]) & 0xC0) != 0x80) return 0xFFFD;
        cp = cp << 6 | (static_cast<unsigned char>(s[i++]) & 0x3F);
    }
    return cp;
}

}  // namespace

std::vector<u16> encode(std::string_view utf8) {
    std::vector<u16> out;
    out.reserve(utf8.size());
    std::string missing;
    for (size_t i = 0; i < utf8.size();) {
        if (utf8[i] == '{') {
            const size_t close = utf8.find('}', i);
            const std::string_view name = close == std::string_view::npos ? std::string_view() : utf8.substr(i + 1, close - i - 1);
            u16 code = 0;
            for (const Icon& icon : kIcons)
                if (name == icon.name) code = icon.code;
            if (name.size() == 2 && name[0] == 'c' && name[1] >= '0' && name[1] <= '7')
                code = static_cast<u16>(0x8300 | (name[1] - '0'));
            if (name == "/c") code = 0x8400;
            if (code) {
                out.push_back(code);
                i = close + 1;
                continue;
            }
        }
        const unsigned cp = next_cp(utf8, i);
        u16 code = cp == ' ' ? 0x8B00 : char_code(cp);
        if (!code) {
            code = kUnknown;
            if (!missing.empty()) missing += ' ';
            put_utf8(missing, cp == 0xFFFD || cp > 0xFFFF ? '?' : cp);
        }
        out.push_back(code);
    }
    if (!missing.empty())
        log_warn("game text: the game's font has no %s (in \"%.*s\"); shown as '?'", missing.c_str(),
                 static_cast<int>(utf8.size()), utf8.data());
    return out;
}

std::string decode(const std::vector<u16>& codes) {
    std::string s;
    for (const u16 code : codes) {
        const unsigned c = code & 0xFFF;
        bool symbol = false;
        if (!(code & 0x8000) && !(c >= 0x0D2 && c <= 0x111))
            for (const Symbol& sym : kSymbols)
                if (sym.code == c) {
                    put_utf8(s, sym.cp);
                    symbol = true;
                    break;
                }
        if (!symbol) append_code(s, code);
    }
    return s;
}

}  // namespace game_text
