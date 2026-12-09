// Challenge runs: the rules of the game in play and their records per save place (challenge.h).
// The same bookkeeping as the equipment sets' save/equipsets/saves.txt: one line per place, the
// place's last save, so a memory card slot keeps its record however much is saved elsewhere.
#include "platform/challenge.h"

#include "common/log.h"
#include "platform/host.h"

#include <algorithm>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <map>
#include <vector>

namespace challenge {
namespace {

namespace fs = std::filesystem;

constexpr u32 kMasterSize = 0x1898;  // the master work area set_load_data copies
constexpr s32 kCardSlots = 0x4000;   // the first slot's offset in "RockmanX CM"
constexpr s32 kCardSlotSize = 0x2000;
constexpr const char* kCardFile = "RockmanX CM";
constexpr const char* kNames[kRules] = {"no-battle-items", "no-sub-tanks", "no-hyper-mode",
                                        "no-escape",       "no-shopping",  "no-force-metals"};

u32 g_rules = 0, g_broken = 0;  // the game in play
u32 g_chosen = 0;               // the Challenges window's choice for the next new game

struct SaveRecord {
    u64 hash = 0;
    u32 rules = 0, broken = 0;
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

fs::path saves_path() { return host_save_dir() / "challenges" / "saves.txt"; }

bool known_place(const std::string& p) {
    if (p == "quick" || p == "auto") return true;
    return p.size() > 4 && p.size() <= 6 && p.rfind("card", 0) == 0 &&
           std::all_of(p.begin() + 4, p.end(), [](char c) { return c >= '0' && c <= '9'; });
}

void read_saves() {
    if (g_savesRead) return;
    g_savesRead = true;
    std::ifstream f(saves_path());
    std::string line;
    while (std::getline(f, line)) {
        char place[16] = {};
        unsigned long long hash = 0;
        unsigned rules = 0, broken = 0;
        if (std::sscanf(line.c_str(), "%15s %llx %x %x", place, &hash, &rules, &broken) != 4 || !known_place(place))
            continue;
        g_saves[place] = {hash, rules & kAllRules, broken & kAllRules};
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

// A save was written to `place`: its line is set (a challenge run), kept for a copy of a recorded
// save, or removed. Nothing is written while the file has nothing to change.
void remember(const std::string& place, const u8* master, const char* what) {
    read_saves();
    const u64 hash = fnv64(master, kMasterSize);
    SaveRecord rec{hash, g_rules, g_broken};
    if (!rec.rules && !rec.broken)
        if (const SaveRecord* copy = find_save(hash)) rec = *copy;
    const auto it = g_saves.find(place);
    if (!rec.rules && !rec.broken) {
        if (it == g_saves.end()) return;  // (no rules, and no record to forget)
        g_saves.erase(it);
    } else {
        if (it != g_saves.end() && it->second.hash == hash && it->second.rules == rec.rules &&
            it->second.broken == rec.broken)
            return;
        g_saves[place] = rec;
    }
    std::string out;
    char b[64];
    for (const auto& [p, r] : g_saves) {
        std::snprintf(b, sizeof(b), "%s %016llX %02X %02X\n", p.c_str(), static_cast<unsigned long long>(r.hash), r.rules,
                      r.broken);
        out += b;
    }
    std::string error;
    if (!write_text(saves_path(), out, error)) log_warn("challenge: %s", error.c_str());
    else if (!rec.rules && !rec.broken) log_info("challenge: %s without rules: the old record (%s) removed", what, place.c_str());
    else log_info("challenge: %s recorded as %s (%016llX): rules %s, switched off %s", what, place.c_str(),
                  static_cast<unsigned long long>(hash), text(rec.rules).c_str(), text(rec.broken).c_str());
}

// --test-challenge HEX: the rules of every game in play (automated checks of the enforcement)
u32 test_rules() { return static_cast<u32>(host_config().testChallengeRules) & kAllRules; }
bool test_override() { return host_config().testChallengeRules >= 0; }

}  // namespace

u32 rules() { return test_override() ? test_rules() & ~g_broken : g_rules; }
u32 broken() { return g_broken; }
bool blocks(Rule r) { return (rules() >> r) & 1u; }
bool active() { return rules() || g_broken; }

void switch_off(Rule r) {
    if (r < 0 || r >= kRules || !blocks(r)) return;
    g_rules &= ~(1u << r);
    g_broken |= 1u << r;
    log_info("challenge: %s switched off for this run (rules now %s, switched off %s)", kNames[r], text(g_rules).c_str(),
             text(g_broken).c_str());
}

void choose(u32 r) { g_chosen = r & kAllRules; }

void new_game() {
    g_rules = g_chosen;
    g_broken = 0;
    g_chosen = 0;
    if (g_rules) log_info("challenge: a new game with the rules %s", text(g_rules).c_str());
}

void title() {
    g_rules = g_broken = g_chosen = 0;
}

void loaded(const u8* master) {
    read_saves();
    g_rules = g_broken = 0;
    const u64 hash = fnv64(master, kMasterSize);
    if (const SaveRecord* r = find_save(hash)) {
        g_rules = r->rules;
        g_broken = r->broken;
        log_info("challenge: the loaded save (%016llX) is a challenge run: rules %s, switched off %s",
                 static_cast<unsigned long long>(hash), text(g_rules).c_str(), text(g_broken).c_str());
    } else if (test_override()) {
        log_info("challenge: the loaded save (%016llX) has no record (test rules %s)",
                 static_cast<unsigned long long>(hash), text(test_rules()).c_str());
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

void quick_saved(int slot, const u8* image) {
    std::vector<u8> master(image, image + kMasterSize);
    for (u8& b : master) b ^= 0x5A;
    remember(slot == 1 ? "auto" : "quick", master.data(), slot == 1 ? "autosave" : "quick save");
}

std::string text(u32 r) {
    std::string out;
    for (int i = 0; i < kRules; ++i)
        if ((r >> i) & 1u) out += (out.empty() ? "" : " ") + std::string(kNames[i]);
    return out.empty() ? "none" : out;
}

}  // namespace challenge
