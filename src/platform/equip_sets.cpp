// Equipment sets: the sets of the game in play and their records per save place (equip_sets.h).
// The same bookkeeping as the randomizer's save/randomizer/saves.txt: one line per place, the place's
// last save, so a memory card slot keeps its record however much is saved elsewhere.
#include "platform/equip_sets.h"

#include "common/log.h"
#include "platform/host.h"

#include <algorithm>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <map>
#include <sstream>
#include <vector>

namespace equip_sets {
namespace {

namespace fs = std::filesystem;

constexpr u32 kMasterSize = 0x1898;  // the master work area set_load_data copies
constexpr s32 kCardSlots = 0x4000;   // the first slot's offset in "RockmanX CM"
constexpr s32 kCardSlotSize = 0x2000;
constexpr const char* kCardFile = "RockmanX CM";

Set g_sets[kCharacters][kSlots];  // the game in play

struct SaveRecord {
    u64 hash = 0;
    std::string sets;  // text()
};
std::map<std::string, SaveRecord> g_saves;  // per place
bool g_savesRead = false;

u64 fnv64(const u8* p, size_t n) {
    u64 h = 0xCBF29CE484222325ull;
    for (size_t i = 0; i < n; ++i) h = (h ^ p[i]) * 0x100000001B3ull;
    return h;
}

std::string utf8(const fs::path& p) {
    const std::u8string s = p.u8string();
    return std::string(s.begin(), s.end());
}

fs::path saves_path() { return host_save_dir() / "equipsets" / "saves.txt"; }

bool known_place(const std::string& p) {
    if (p == "quick" || p == "auto") return true;
    const auto numbered = [&](const char* prefix) {  // "card1", "slot10" (the Extras page's save slots)
        return p.size() > 4 && p.size() <= 6 && p.rfind(prefix, 0) == 0 &&
               std::all_of(p.begin() + 4, p.end(), [](char c) { return c >= '0' && c <= '9'; });
    };
    return numbered("card") || numbered("slot");
}

void clear() {
    for (auto& c : g_sets)
        for (Set& s : c) s = Set{};
}

// The sets of a record's text; false (and no sets) when a part is damaged.
bool parse(const std::string& text, Set (&out)[kCharacters][kSlots]) {
    for (auto& c : out)
        for (Set& s : c) s = Set{};
    std::istringstream in(text);
    std::string token;
    while (in >> token) {
        int id = -1, slot = -1, v[7] = {};
        char tail = 0;
        if (std::sscanf(token.c_str(), "%d.%d=%d,%d,%d,%d,%d,%d,%d%c", &id, &slot, &v[0], &v[1], &v[2], &v[3], &v[4],
                        &v[5], &v[6], &tail) != 9 ||
            id < 0 || id >= kCharacters || slot < 0 || slot >= kSlots)
            return false;
        Set& s = out[id][slot];
        s.used = true;
        s.weapon = static_cast<s16>(std::clamp(v[0], -1, 32767));
        for (int k = 0; k < kSubs; ++k) s.sub[k] = static_cast<s16>(v[1 + k] > 0 ? std::min(v[1 + k], 32767) : -1);
        for (int k = 0; k < kFms; ++k) s.fm[k] = static_cast<s16>(v[3 + k] > 0 ? std::min(v[3 + k], 32767) : -1);
    }
    return true;
}

void read_saves() {
    if (g_savesRead) return;
    g_savesRead = true;
    std::ifstream f(saves_path());
    std::string line;
    while (std::getline(f, line)) {
        char place[16] = {};
        unsigned long long hash = 0;
        int used = 0;
        if (std::sscanf(line.c_str(), "%15s %llx %n", place, &hash, &used) != 2 || !known_place(place) || used <= 0)
            continue;
        g_saves[place] = {hash, line.substr(static_cast<size_t>(used))};
    }
}

const SaveRecord* find_save(u64 hash) {
    for (const auto& [place, r] : g_saves)
        if (r.hash == hash) return &r;
    return nullptr;
}

bool write_text(const fs::path& path, const std::string& text, std::string& error) {
    std::error_code ec;
    fs::create_directories(path.parent_path(), ec);
    const fs::path tmp = fs::path(path).concat(".tmp");
    {
        std::ofstream f(tmp, std::ios::binary);
        if (!f || !(f << text) || !f.flush()) {
            error = "cannot write " + utf8(tmp);
            return false;
        }
    }
    fs::rename(tmp, path, ec);
    if (ec) {
        error = "cannot write " + utf8(path) + ": " + ec.message();
        fs::remove(tmp, ec);
        return false;
    }
    return true;
}

// saves.txt from g_saves; false (logged) when it cannot be written.
bool write_saves() {
    std::string out;
    char b[48];
    for (const auto& [p, r] : g_saves) {
        std::snprintf(b, sizeof(b), "%s %016llX ", p.c_str(), static_cast<unsigned long long>(r.hash));
        out += b + r.sets + "\n";
    }
    std::string error;
    if (write_text(saves_path(), out, error)) return true;
    log_warn("equipment sets: %s", error.c_str());
    return false;
}

// A save was written to `place`: its line is set (a game with sets), kept for a copy of a save with
// sets, or removed. Nothing is written while the file has nothing to change.
void remember(const std::string& place, const u8* master, const char* what) {
    read_saves();
    const u64 hash = fnv64(master, kMasterSize);
    std::string sets = text();
    if (sets.empty())
        if (const SaveRecord* copy = find_save(hash)) sets = copy->sets;
    const auto it = g_saves.find(place);
    if (sets.empty()) {
        if (it == g_saves.end()) return;  // (no sets, and no record to forget)
        g_saves.erase(it);
    } else {
        if (it != g_saves.end() && it->second.hash == hash && it->second.sets == sets) return;
        g_saves[place] = {hash, sets};
    }
    if (!write_saves()) return;
    if (sets.empty()) log_info("equipment sets: %s without sets: the old record (%s) removed", what, place.c_str());
    else log_info("equipment sets: %s recorded as %s (%016llX): %s", what, place.c_str(), static_cast<unsigned long long>(hash),
                  sets.c_str());
}

}  // namespace

const Set& get(int id, int slot) {
    static const Set kNone{};
    if (id < 0 || id >= kCharacters || slot < 0 || slot >= kSlots) return kNone;
    return g_sets[id][slot];
}

void put(int id, int slot, const Set& set) {
    if (id < 0 || id >= kCharacters || slot < 0 || slot >= kSlots) return;
    g_sets[id][slot] = set.used ? set : Set{};
    log_info("equipment sets: character %d set %d %s: %s", id, slot + 1, set.used ? "stored" : "cleared", text().c_str());
}

std::string text() {
    std::string out;
    char b[96];
    for (int id = 0; id < kCharacters; ++id)
        for (int slot = 0; slot < kSlots; ++slot) {
            const Set& s = g_sets[id][slot];
            if (!s.used) continue;
            std::snprintf(b, sizeof(b), "%s%d.%d=%d,%d,%d,%d,%d,%d,%d", out.empty() ? "" : " ", id, slot, s.weapon, s.sub[0],
                          s.sub[1], s.fm[0], s.fm[1], s.fm[2], s.fm[3]);
            out += b;
        }
    return out;
}

void new_game() { clear(); }
void title() { clear(); }

void loaded(const u8* master) {
    read_saves();
    clear();
    if (const SaveRecord* r = find_save(fnv64(master, kMasterSize))) {
        if (parse(r->sets, g_sets)) log_info("equipment sets: the loaded save has sets: %s", text().c_str());
        else log_warn("equipment sets: the record of the loaded save is damaged: no sets");
    }
}

void card_written(const std::string& file, s32 offset, const void* data, s32 length) {
    if (file != kCardFile || length < static_cast<s32>(kMasterSize) || offset < kCardSlots ||
        (offset - kCardSlots) % kCardSlotSize != 0)
        return;
    std::vector<u8> master(static_cast<const u8*>(data), static_cast<const u8*>(data) + kMasterSize);
    for (u8& b : master) b ^= 0x5A;
    const int slot = (offset - kCardSlots) / kCardSlotSize + 1;
    const std::string what = "memory card slot " + std::to_string(slot);
    remember("card" + std::to_string(slot), master.data(), what.c_str());
}

void quick_saved(const std::string& place, const u8* image, const char* what) {
    std::vector<u8> master(image, image + kMasterSize);
    for (u8& b : master) b ^= 0x5A;
    remember(place, master.data(), what);
}

void save_deleted(const std::string& place) {
    read_saves();
    if (!g_saves.erase(place)) return;
    if (write_saves()) log_info("equipment sets: %s was deleted: its record removed", place.c_str());
}

}  // namespace equip_sets
