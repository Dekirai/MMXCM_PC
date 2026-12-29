// Run codes (run_code.h): the code itself, the code of the game in play with its records per save place (the same
// bookkeeping as save/challenges/saves.txt) and the code chosen for the next new game.
//
// The layout, 5 bits a character, the highest bit first:
//   1  the randomizer's part follows
//   3  the game: 0 New Game, 1 to 3 New Game+ with ngplus_enemies off / cycle / level, 4 New Game+ whose choice is
//      not known, 5 not known which
//   3  the difficulty: 0 not known, 1 normal, 2 easy, 3 hard, 4 percents of its own, which follow
//   1  the encounter rate follows (else it is 100, or not known with the difficulty)
//   16 the rules (challenge::Rule, the highest bit free for True Ironman: the harder kind of the rule Ironman, never
//      without it; a new rule takes the lowest free bit. v0.5.0 and older refuse a rule they do not know)
//   3  Solo battles' fighter: 0 the first of the party, else the character id + 1
//   1  only the fighter's weapons are found (never without a chosen fighter; v0.5.0, which wrote a zero here, refuses
//      such a code as a newer version's)
//   1  Axl learns the forms of his Action Trigger boss by boss (never without him as the fighter; refused the same way)
//   1  zero
//   55 the randomizer: its options (randomizer::option_bits, 23 bits) and the seed (32)
//   36 the percents: enemy life energy, enemy damage, EXP, zenny (9 bits each)
//   8  the encounter rate
//   then zeros up to a whole character, and three characters of check.
// So a run has 9 characters, with the randomizer 20. Every field a later version adds makes the code one that this
// version would write otherwise, and decode refuses it.
#include "platform/run_code.h"

#include "common/log.h"
#include "game/game.h"
#include "platform/bossrush.h"
#include "platform/challenge.h"
#include "platform/difficulty.h"
#include "platform/host.h"
#include "platform/level_limit.h"
#include "platform/ngplus_enemies.h"
#include "platform/settings.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <map>
#include <vector>

namespace run_code {
namespace {

namespace fs = std::filesystem;

constexpr const char* kFamily = "MMXCMRUN";  // (and the version of the layout)
constexpr const char* kPrefix = "MMXCMRUN1";
constexpr size_t kLayoutAt = 8;  // (the digit's place)
// The alphabet of the randomizer's codes (Crockford's base 32) with U for Q: a Q looks like a 0 in the game's
// font, and the pages and the window show the code in it.
constexpr const char* kAlphabet = "0123456789ABCDEFGHJKMNPURSTVWXYZ";
constexpr size_t kHead = 6, kCheck = 3;  // characters
constexpr int kValues = 4;               // difficulty::Value
constexpr u32 kTrueIronman = 1u << 15;   // (in the field of the rules)
static_assert(challenge::kAllRules < kTrueIronman);

constexpr u32 kMasterSize = 0x1898;  // the master work area set_load_data copies
constexpr s32 kCardSlots = 0x4000;   // the first slot's offset in "RockmanX CM"
constexpr s32 kCardSlotSize = 0x2000;
constexpr const char* kCardFile = "RockmanX CM";
constexpr s32 kClearedFlag = 1926;

// ---------------------------------------------------------------- the code

// The check: the code words are those of a Reed-Solomon code over GF(32) (x^5 + x^2 + 1) with the roots a, a^2
// and a^3, so two of them differ in at least four characters. The number of characters goes in first, and
// with it a code is at most 31 long, as far as that holds.
u8 times(u8 a, u8 b) {
    u32 r = 0;
    for (int i = 0; i < 5; ++i)
        if (b >> i & 1) r ^= static_cast<u32>(a) << i;
    for (int i = 9; i >= 5; --i)
        if (r >> i & 1) r ^= 0x25u << (i - 5);
    return static_cast<u8>(r);
}

std::array<u8, kCheck> check_of(const std::vector<u8>& data) {
    constexpr u8 a1 = 2, a2 = 4, a3 = 8;  // (x + a1)(x + a2)(x + a3) = x^3 + g2 x^2 + g1 x + g0
    const u8 g2 = a1 ^ a2 ^ a3, g1 = times(a1, a2) ^ times(a1, a3) ^ times(a2, a3), g0 = times(times(a1, a2), a3);
    std::array<u8, kCheck> r{};
    const auto feed = [&](u8 d) {
        const u8 f = static_cast<u8>(d ^ r[0]);
        r = {static_cast<u8>(r[1] ^ times(f, g2)), static_cast<u8>(r[2] ^ times(f, g1)), times(f, g0)};
    };
    feed(static_cast<u8>(data.size() & 31));
    for (const u8 d : data) feed(d);
    return r;
}

class Writer {
public:
    std::vector<u8> out;
    void put(u32 v, int bits) {
        for (int i = bits - 1; i >= 0; --i) {
            if (used_ % 5 == 0) out.push_back(0);
            out.back() |= static_cast<u8>((v >> i & 1) << (4 - used_ % 5));
            ++used_;
        }
    }

private:
    size_t used_ = 0;
};

class Reader {
public:
    explicit Reader(const std::vector<u8>& in) : in_(in) {}
    u32 get(int bits) {  // (zeros after the end)
        u32 v = 0;
        for (int i = 0; i < bits; ++i, ++used_)
            v = v << 1 | (used_ / 5 < in_.size() ? in_[used_ / 5] >> (4 - used_ % 5) & 1u : 0u);
        return v;
    }

private:
    const std::vector<u8>& in_;
    size_t used_ = 0;
};

std::string text_of(const std::vector<u8>& data) {
    std::string s = kPrefix;
    size_t n = 0;
    const auto put = [&](u8 v) {
        if (n++ % 5 == 0) s += '-';
        s += kAlphabet[v & 31];
    };
    for (const u8 v : data) put(v);
    for (const u8 v : check_of(data)) put(v);
    return s;
}

// The text in capitals without its spaces and dashes. The digit of the first characters may be an I or an L, as in
// the rest of the code: in the game's font a 1 is a bare stroke.
std::string plain(const std::string& text) {
    std::string s;
    for (const char ch : text) {
        const char u = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
        if (u != ' ' && u != '-' && u != '_' && u != '\t' && u != '\r' && u != '\n') s += u;
    }
    if (s.size() > kLayoutAt && s.rfind(kFamily, 0) == 0 && (s[kLayoutAt] == 'I' || s[kLayoutAt] == 'L')) s[kLayoutAt] = '1';
    return s;
}

constexpr int kLevels[] = {difficulty::kNormal, difficulty::kEasy, difficulty::kHard, difficulty::kCustom};  // (1 to 4)
constexpr u32 kCustom = 4;

u32 level_code(const Run& r) {
    return static_cast<u32>(std::find(std::begin(kLevels), std::end(kLevels), level_of(r)) - std::begin(kLevels)) + 1;
}

bool solo(const Run& r) { return (r.rules >> challenge::kSoloBattles & 1) != 0; }
bool true_ironman(const Run& r) { return r.trueIronman && (r.rules >> challenge::kIronman & 1) != 0; }

std::vector<u8> pack(const Run& r) {
    Writer w;
    const u32 level = r.strength ? level_code(r) : 0;
    const bool rate = r.strength && r.encounterRate != 100;
    w.put(r.randomized, 1);
    w.put(r.game == kAnyGame ? 5u : r.game != kNgPlus ? 0u : r.enemies < 0 ? 4u : static_cast<u32>(1 + r.enemies), 3);
    w.put(level, 3);
    w.put(rate, 1);
    w.put(r.rules | (true_ironman(r) ? kTrueIronman : 0u), 16);
    w.put(solo(r) ? static_cast<u32>(r.fighter + 1) : 0u, 3);
    w.put(solo(r) && r.fighter >= 0 && r.ownFinds, 1);
    w.put(solo(r) && r.fighter == challenge::kAxl && r.bossForms, 1);
    w.put(0, 1);
    if (r.randomized) {
        w.put(randomizer::option_bits(r.options), 23);
        w.put(r.options.seed, 32);
    }
    if (level == kCustom)
        for (const int p : r.percent) w.put(static_cast<u32>(p), 9);
    if (rate) w.put(static_cast<u32>(r.encounterRate), 8);
    return w.out;
}

// False: something in it is out of the range this version knows.
bool unpack(const std::vector<u8>& data, Run& r) {
    Reader in(data);
    r = {};
    r.randomized = in.get(1) != 0;
    const u32 game = in.get(3), level = in.get(3);
    const bool rate = in.get(1) != 0;
    r.rules = in.get(16);
    r.trueIronman = (r.rules & kTrueIronman) != 0;
    r.rules &= ~kTrueIronman;
    r.fighter = static_cast<int>(in.get(3)) - 1;
    r.ownFinds = in.get(1) != 0;
    r.bossForms = in.get(1) != 0;
    in.get(1);
    if (game > 5 || level > kCustom || (r.rules & ~challenge::kAllRules)) return false;
    r.game = game == 5 ? kAnyGame : game ? kNgPlus : kNewGame;
    r.enemies = game >= 1 && game <= 3 ? static_cast<int>(game) - 1 : -1;
    if (r.randomized) {
        const u32 bits = in.get(23), seed = in.get(32);
        if (!seed || !randomizer::options_of(bits, seed, r.options)) return false;
    }
    r.strength = level != 0;
    for (int v = 0; v < kValues; ++v) {
        const auto value = static_cast<difficulty::Value>(v);
        if (level == kCustom) {
            r.percent[v] = static_cast<int>(in.get(9));
            if (r.percent[v] < difficulty::min_percent(value) || r.percent[v] > difficulty::max_percent(value)) return false;
        } else if (level) {
            r.percent[v] = difficulty::percent(kLevels[level - 1], value);
        }
    }
    if (rate) r.encounterRate = static_cast<int>(in.get(8));
    return r.encounterRate <= 200 && (r.randomized || r.rules);
}

// ---------------------------------------------------------------- the game in play

std::string g_code;        // the run's code
bool g_nextPlus = false;   // the new game on its way is a New Game+
bool g_accepted = false;   // ... and started with a code: its randomizer
Run g_next;

u64 fnv64(const u8* p, size_t n) {
    u64 h = 0xCBF29CE484222325ull;
    for (size_t i = 0; i < n; ++i) h = (h ^ p[i]) * 0x100000001B3ull;
    return h;
}

// In the place of a code: the game began with nothing a code holds and got its first rule later (challenge::switch_on).
// Without this line the save would look like one of a version without run codes, and loaded() would make up a code that
// says it began with those rules. (v0.6.0 drops the line as damaged, and does so.)
constexpr const char* kNoCode = "-";

struct SaveRecord {
    u64 hash = 0;
    std::string code;
    bool operator==(const SaveRecord&) const = default;
};
std::map<std::string, SaveRecord> g_saves;  // per place
bool g_savesRead = false;

fs::path saves_path() { return host_save_dir() / "runs" / "saves.txt"; }

bool known_place(const std::string& p) {
    if (p == "quick" || p == "auto") return true;
    return p.size() > 4 && p.size() <= 6 && (p.rfind("card", 0) == 0 || p.rfind("slot", 0) == 0) &&
           std::all_of(p.begin() + 4, p.end(), [](char c) { return c >= '0' && c <= '9'; });
}

// (a newer version's code is kept as it is: it goes on with the run)
void read_saves() {
    if (g_savesRead) return;
    g_savesRead = true;
    std::ifstream f(saves_path());
    std::string line;
    while (std::getline(f, line)) {
        char place[16] = {}, code[96] = {};
        unsigned long long hash = 0;
        if (std::sscanf(line.c_str(), "%15s %llx %95s", place, &hash, code) != 3 || !known_place(place)) continue;
        Run r;
        if (const Problem p = decode(code, r); p != Problem::kNone && p != Problem::kNewer && std::strcmp(code, kNoCode) != 0) {
            log_warn("run code: the record of %s is damaged (%s): %s", place, code, problem_text(p));
            continue;
        }
        g_saves[place] = {hash, code};
    }
}

const SaveRecord* find_save(u64 hash) {
    for (const auto& [place, r] : g_saves)
        if (r.hash == hash) return &r;
    return nullptr;
}

bool write_saves() {
    const fs::path path = saves_path(), tmp = fs::path(path).concat(".tmp");
    std::error_code ec;
    fs::create_directories(path.parent_path(), ec);
    bool ok = false;
    {
        std::ofstream f(tmp, std::ios::binary);
        for (const auto& [place, r] : g_saves) {
            char hash[24];
            std::snprintf(hash, sizeof(hash), " %016llX ", static_cast<unsigned long long>(r.hash));
            f << place << hash << r.code << "\n";
        }
        ok = static_cast<bool>(f.flush());
    }
    if (ok) fs::rename(tmp, path, ec);
    if (ok && !ec) return true;
    log_warn("run code: cannot write save/runs/saves.txt");
    fs::remove(tmp, ec);
    return false;
}

// A save was written to `place`: its line is set (a run with a code), kept for a copy of a recorded save, or
// removed. Nothing is written while the file has nothing to change.
void remember(const std::string& place, const u8* master, const char* what) {
    read_saves();
    SaveRecord rec{fnv64(master, kMasterSize), g_code.empty() && challenge::active() ? kNoCode : g_code};
    if (rec.code.empty())
        if (const SaveRecord* copy = find_save(rec.hash)) rec = *copy;
    const auto it = g_saves.find(place);
    if (rec.code.empty()) {
        if (it == g_saves.end()) return;  // (no code, and no record to forget)
        g_saves.erase(it);
    } else {
        if (it != g_saves.end() && it->second == rec) return;
        g_saves[place] = rec;
    }
    if (write_saves())
        log_info("run code: %s recorded as %s (%016llX): %s", what, place.c_str(),
                 static_cast<unsigned long long>(rec.hash), rec.code.empty() ? "none, the old record is removed" : rec.code.c_str());
}

void set_strength(Run& r) {
    r.strength = true;
    for (int v = 0; v < kValues; ++v) r.percent[v] = difficulty::percent(static_cast<difficulty::Value>(v));
    r.encounterRate = host_config().encounterRate;
}

// What the game in play began with, as far as its own state tells (`r`'s game and strength aside).
void set_content(Run& r) {
    r.randomized = randomizer::active();
    if (r.randomized) r.options = randomizer::active_options();
    r.rules = challenge::rules() | challenge::broken();
    r.fighter = solo(r) ? challenge::chosen_fighter() : -1;
    r.ownFinds = r.fighter >= 0 && challenge::own_finds();
    r.bossForms = r.fighter == challenge::kAxl && challenge::boss_forms();
    r.trueIronman = challenge::true_ironman();
}

}  // namespace

const char* problem_text(Problem p) {
    switch (p) {
    case Problem::kNone: break;
    case Problem::kNotACode: return "This is not a code (a run's starts with MMXCMRUN1, a randomizer's with MMXCMR1).";
    case Problem::kMistyped: return "The code is mistyped or not complete (its check characters do not match).";
    case Problem::kNewer: return "This code was made by a newer version: it holds something this one does not know.";
    case Problem::kForNgPlus: return "This code is for a New Game+, not for a New Game.";
    case Problem::kForNewGame: return "This code is for a New Game, not for a New Game+.";
    }
    return "";
}

std::string encode(const Run& r) { return text_of(pack(r)); }

bool is_run_code(const std::string& text) { return plain(text).rfind(kFamily, 0) == 0; }

Problem decode(const std::string& text, Run& out) {
    const std::string s = plain(text);
    if (s.rfind(kFamily, 0) != 0) return Problem::kNotACode;
    if (s.rfind(kPrefix, 0) != 0) {  // (another digit: a later layout)
        const char v = s.size() > kLayoutAt ? s[kLayoutAt] : ' ';
        return v >= '2' && v <= '9' ? Problem::kNewer : Problem::kMistyped;
    }
    std::vector<u8> data;
    for (size_t i = std::strlen(kPrefix); i < s.size(); ++i) {
        const char ch = s[i] == 'O' ? '0' : s[i] == 'I' || s[i] == 'L' ? '1' : s[i] == 'Q' ? 'U' : s[i];
        const char* at = ch ? std::strchr(kAlphabet, ch) : nullptr;
        if (!at) return Problem::kMistyped;
        data.push_back(static_cast<u8>(at - kAlphabet));
    }
    if (data.size() < kHead + kCheck) return Problem::kMistyped;
    const std::vector<u8> check(data.end() - kCheck, data.end());
    data.resize(data.size() - kCheck);
    if (const auto right = check_of(data); !std::equal(check.begin(), check.end(), right.begin())) return Problem::kMistyped;
    // (what this version would write in another way holds something it does not know)
    Run r;
    if (!unpack(data, r) || pack(r) != data) return Problem::kNewer;
    out = r;
    return Problem::kNone;
}

std::string describe(const Run& r) {
    std::string s = r.game == kNgPlus ? "New Game+" : r.game == kNewGame ? "New Game" : "";
    const auto add = [&s](const std::string& t) { s += (s.empty() ? "" : "; ") + t; };
    if (r.game == kNgPlus)
        s += r.enemies < 0                         ? " (its enemies are not known)"
             : r.enemies == ngplus_enemies::kCycle ? ", enemies stronger every cycle"
             : r.enemies == ngplus_enemies::kLevel ? ", enemies at the party's level"
                                                   : ", original enemies";
    if (r.randomized) {
        const int p = randomizer::preset_of(r.options);
        add(std::string("randomizer ") + (p < 0 ? "Custom" : randomizer::kPresetNames[p]) + ", " +
            (r.options.seed ? "seed " + std::to_string(r.options.seed) : "new seed"));
    } else {
        add("no randomizer");
    }
    std::string rules = challenge::text(r.rules, r.fighter);  // ("no-escape solo-battles=zero")
    for (size_t i = 0; i < rules.size(); ++i) {
        if (rules[i] == '-') rules[i] = ' ';
        else if (rules[i] == ' ') rules.replace(i++, 1, ", ");
        else if (rules[i] == '=') rules.replace(i++, 1, ": ");
    }
    add("rules: " + rules + (r.ownFinds ? ", only this fighter's weapons are found" : "") +
        (r.bossForms ? ", his forms boss by boss" : "") + (true_ironman(r) ? ", True Ironman (a lost battle ends the run)" : ""));
    if (r.strength) {
        char b[128];
        const int level = level_of(r);
        if (level != difficulty::kCustom) std::snprintf(b, sizeof(b), "difficulty %s", difficulty::level_name(level));
        else
            std::snprintf(b, sizeof(b), "difficulty Custom (enemy life energy %d %%, enemy damage %d %%, EXP %d %%, zenny %d %%)",
                          r.percent[0], r.percent[1], r.percent[2], r.percent[3]);
        add(b);
        add("encounters " + std::to_string(r.encounterRate) + " %");
    } else {
        add("difficulty and encounter rate not in the code");
    }
    return s;
}

const std::string& active() { return g_code; }
std::string active_text() {
    Run r;
    return decode(g_code, r) == Problem::kNone ? describe(r) : problem_text(Problem::kNewer);
}

// ---------------------------------------------------------------- the next new game

bool chosen() { return !plain(host_config().runCode).empty(); }

Choice choice() {
    Choice c;
    c.code = host_config().runCode;
    if (!chosen()) return c;
    if (is_run_code(c.code)) {
        c.problem = decode(c.code, c.run);
    } else {
        std::string error;
        c.randomizerOnly = randomizer::decode(c.code, c.run.options, error);
        c.run.randomized = c.randomizerOnly;
        c.run.game = kAnyGame;
        if (!c.randomizerOnly)
            c.problem = plain(c.code).rfind("MMXCMR", 0) != 0            ? Problem::kNotACode
                        : error.find("version") != std::string::npos ? Problem::kNewer
                                                                     : Problem::kMistyped;
    }
    if (c.problem == Problem::kNone) c.code = c.randomizerOnly ? randomizer::encode(c.run.options) : encode(c.run);
    return c;
}

Choice choice(bool ngPlus) {
    Choice c = choice();
    if (c.problem == Problem::kNone && c.run.game == (ngPlus ? kNewGame : kNgPlus)) {
        c.problem = ngPlus ? Problem::kForNewGame : Problem::kForNgPlus;
        c.run = {};
    }
    return c;
}

Problem take(const std::string& text) {
    Run r;
    const Problem p = decode(text, r);
    if (p != Problem::kNone) return p;
    settings::set("run_code", encode(r));
    log_info("run code: %s for the next new game: %s", encode(r).c_str(), describe(r).c_str());
    return p;
}

void drop() {
    if (!chosen()) return;
    log_info("run code: %s is no longer chosen", host_config().runCode.c_str());
    settings::set("run_code", "");
}

void test_switch(const std::string& text) {
    settings::apply("run_code", text);
    const Choice c = choice();
    log_info("run code: test switch: %s: %s", c.code.c_str(),
             c.problem == Problem::kNone ? describe(c.run).c_str() : problem_text(c.problem));
}

int level_of(const Run& r) {
    for (const int level : {difficulty::kNormal, difficulty::kEasy, difficulty::kHard}) {
        bool same = true;
        for (int v = 0; v < kValues; ++v)
            same = same && difficulty::percent(level, static_cast<difficulty::Value>(v)) == r.percent[v];
        if (same) return level;
    }
    return difficulty::kCustom;
}

bool strength_set(const Run& r) {
    if (!r.strength) return true;
    Run now;
    set_strength(now);
    return std::equal(now.percent, now.percent + kValues, r.percent) && now.encounterRate == r.encounterRate;
}

void accept(const Run& r) {
    g_accepted = true;
    g_next = r;
    if (strength_set(r)) return;
    const int level = level_of(r);
    static const char* const names[] = {"easy", "normal", "hard", "custom"};  // (difficulty::Level)
    settings::set("difficulty", names[level]);
    if (level == difficulty::kCustom) {
        static const char* const keys[kValues] = {"enemy_hp", "enemy_damage", "exp", "zenny"};
        for (int v = 0; v < kValues; ++v) settings::set(keys[v], std::to_string(r.percent[v]));
    }
    settings::set("encounter_rate", std::to_string(r.encounterRate));
    std::string error;
    if (!settings::save(error)) log_warn("%s", error.c_str());
    log_info("run code: the settings are now: difficulty %s (%d/%d/%d/%d %%), encounter rate %d %%", names[level],
             r.percent[0], r.percent[1], r.percent[2], r.percent[3], r.encounterRate);
}

// ---------------------------------------------------------------- hooks

void starting(bool ngPlus) { g_nextPlus = ngPlus; }

void debug_start() {
    if (!chosen()) return;
    const Choice c = choice(false);
    if (c.problem != Problem::kNone) return log_warn("run code: %s: %s", c.code.c_str(), problem_text(c.problem));
    challenge::choose(c.run.rules, c.run.fighter, c.run.ownFinds, c.run.bossForms, c.run.trueIronman);
    accept(c.run);
}

void next_randomizer(bool& randomized, randomizer::Options& o) {
    if (!g_accepted) return;
    randomized = g_next.randomized;
    if (randomized) o = g_next.options;
}

void new_game() {
    Run r;
    set_content(r);
    set_strength(r);
    r.game = g_nextPlus ? kNgPlus : kNewGame;
    if (g_nextPlus) r.enemies = std::clamp<int>(host_config().ngplusEnemies, 0, ngplus_enemies::kModes - 1);
    g_nextPlus = g_accepted = false;
    g_code = r.randomized || r.rules ? encode(r) : std::string();
    if (!g_code.empty()) log_info("run code: the new game is %s: %s", g_code.c_str(), describe(r).c_str());
    randomizer::write_spoiler(true);
}

void title() {
    g_code.clear();
    g_nextPlus = g_accepted = false;
}

void loaded(const u8* master) {
    g_code.clear();
    if (bossrush::active()) return;  // (the rush's way back to the title: no game is loaded)
    read_saves();
    if (const SaveRecord* rec = find_save(fnv64(master, kMasterSize))) {
        g_code = rec->code == kNoCode ? std::string() : rec->code;
        if (g_code.empty()) log_info("run code: the loaded save has none: the game began without rules and got them later");
        else log_info("run code: the loaded save is of the run %s", g_code.c_str());
    } else {
        // a save of a version without run codes: what the other records tell. The count of cleared games and the
        // flag alone do not tell a cleared New Game+ from a first game whose last boss was beaten twice.
        Run r;
        set_content(r);
        r.game = level_limit::available() ? kNgPlus : g_word21BC > 1 ? kAnyGame : kNewGame;
        if (r.randomized || r.rules) {
            g_code = encode(r);
            log_info("run code: the loaded save has no record; from what else is known: %s: %s", g_code.c_str(), describe(r).c_str());
        }
    }
    randomizer::write_spoiler(false);
}

void boss_rush_started() { g_code.clear(); }

void card_written(const std::string& file, s32 offset, const void* data, s32 length) {
    if (file != kCardFile || length < static_cast<s32>(kMasterSize) || offset < kCardSlots ||
        (offset - kCardSlots) % kCardSlotSize != 0)
        return;
    const std::string slot = std::to_string((offset - kCardSlots) / kCardSlotSize + 1);
    quick_saved("card" + slot, static_cast<const u8*>(data), ("memory card slot " + slot).c_str());
}

void quick_saved(const std::string& place, const u8* image, const char* what) {
    std::vector<u8> master(image, image + kMasterSize);
    for (u8& b : master) b ^= 0x5A;
    remember(place, master.data(), what);
}

void save_deleted(const std::string& place) {
    read_saves();
    if (!g_saves.erase(place)) return;
    if (write_saves()) log_info("run code: %s was deleted: its record removed", place.c_str());
}

// ---------------------------------------------------------------- --test-randomizer-codes

void test_codes() {
    int failed = 0, cases = 0;
    const auto expect = [&](bool ok, const std::string& what) {
        ++cases;
        if (ok) return;
        ++failed;
        log_warn("run code: test: %s failed", what.c_str());
    };
    u64 state = 0x4D4D58434D52554Eull;
    const auto below = [&state](u32 n) {
        state = state * 6364136223846793005ull + 1442695040888963407ull;
        return static_cast<u32>((state >> 33) % n);
    };
    const auto random_run = [&] {
        Run r;
        r.rules = below(challenge::kAllRules + 1);
        r.randomized = !r.rules || below(2);
        if (r.randomized)
            while (!randomizer::options_of(below(1u << 23) & below(1u << 23), 1 + below(0x7FFFFFFFu) * 2, r.options)) {}
        if (solo(r)) r.fighter = static_cast<int>(below(challenge::kFighters + 1)) - 1;
        r.ownFinds = r.fighter >= 0 && below(2);
        r.bossForms = r.fighter == challenge::kAxl && below(2);
        r.trueIronman = (r.rules >> challenge::kIronman & 1) && below(2);
        r.game = static_cast<int>(below(3));
        if (r.game == kNgPlus) r.enemies = static_cast<int>(below(ngplus_enemies::kModes + 1)) - 1;
        r.strength = below(4) != 0;
        const u32 level = below(4);
        for (int v = 0; v < kValues && r.strength; ++v) {
            const auto value = static_cast<difficulty::Value>(v);
            const int low = difficulty::min_percent(value);
            r.percent[v] = level < 3 ? difficulty::percent(kLevels[level], value)
                                     : low + static_cast<int>(below(static_cast<u32>(difficulty::max_percent(value) - low + 1)));
        }
        if (r.strength && below(2)) r.encounterRate = static_cast<int>(below(201));
        return r;
    };
    const auto same = [](const Run& a, const Run& b) {
        return a.randomized == b.randomized && a.options == b.options && a.rules == b.rules && a.fighter == b.fighter &&
               a.ownFinds == b.ownFinds && a.bossForms == b.bossForms && a.trueIronman == b.trueIronman && a.game == b.game && a.enemies == b.enemies && a.strength == b.strength &&
               std::equal(a.percent, a.percent + kValues, b.percent) && a.encounterRate == b.encounterRate;
    };
    const size_t first = std::strlen(kPrefix);
    Run back;
    int typos = 0, swaps = 0, more = 0, passed = 0, lengths = 0;
    size_t shortest = 99, longest = 0;
    for (int i = 0; i < 500; ++i) {
        const Run r = random_run();
        const std::string code = encode(r), bare = plain(code);
        shortest = std::min(shortest, bare.size() - first);
        longest = std::max(longest, bare.size() - first);
        expect(decode(code, back) == Problem::kNone && same(r, back), "round trip of " + code);
        std::string loose = "  ";
        for (size_t k = 0; k < code.size(); ++k) {
            const char d = static_cast<char>(std::tolower(static_cast<unsigned char>(code[k])));
            loose += d == '-' ? ' ' : d == '0' ? 'o' : d == '1' ? (i % 2 ? 'l' : 'i') : d == 'u' && k >= first ? 'q' : d;
        }
        expect(decode(loose + "\n", back) == Problem::kNone && same(r, back), "loose spelling of " + code);
        // each character by every other one, two neighbours swapped, one left out, one twice; two to four wrong ones
        for (size_t at = first; at < bare.size(); ++at) {
            for (const char* a = kAlphabet; *a && i < 100; ++a) {
                if (*a == bare[at]) continue;
                std::string typo = bare;
                typo[at] = *a;
                ++typos;
                passed += decode(typo, back) != Problem::kMistyped;
            }
            if (at + 1 < bare.size() && bare[at] != bare[at + 1]) {
                std::string typo = bare;
                std::swap(typo[at], typo[at + 1]);
                ++swaps;
                passed += decode(typo, back) != Problem::kMistyped;
            }
            std::string cut = bare, twice = bare;
            cut.erase(at, 1);
            twice.insert(at, 1, bare[at]);
            lengths += 2;
            passed += (decode(cut, back) == Problem::kNone) + (decode(twice, back) == Problem::kNone);
        }
        for (int k = 0; k < 40; ++k) {
            std::string typo = bare;
            for (u32 n = 2 + below(3); n; --n) typo[first + below(static_cast<u32>(bare.size() - first))] = kAlphabet[below(32)];
            if (typo == bare) continue;
            ++more;
            passed += decode(typo, back) == Problem::kNone;
        }
        // the first characters: never the other kind of code
        randomizer::Options o;
        std::string error;
        expect(!randomizer::decode(code, o, error), "not a randomizer code");
        std::string other = bare;
        other.erase(6, 2);  // (MMXCMR1...)
        expect(!randomizer::decode(other, o, error) && decode(other, back) == Problem::kNotACode, "UN left out");
        // the code tells how the run began: every rule more or less is another code, and so is the fighter
        Run changed = r;
        changed.rules ^= 1u << challenge::kIronman;
        if (changed.randomized || changed.rules) expect(encode(changed) != code, "another rule, another code");
        changed = r;
        changed.ownFinds = !r.ownFinds;
        if (r.fighter >= 0) expect(encode(changed) != code && plain(encode(changed)).size() == bare.size(), "other finds, another code");
        else expect(encode(changed) == code, "no choice of finds without a fighter");
        changed = r;
        changed.bossForms = !r.bossForms;
        if (r.fighter == challenge::kAxl) expect(encode(changed) != code && plain(encode(changed)).size() == bare.size(), "Axl's forms, another code");
        else expect(encode(changed) == code, "no choice of the forms without Axl");
        changed = r;
        changed.trueIronman = !r.trueIronman;
        if (r.rules >> challenge::kIronman & 1) expect(encode(changed) != code && plain(encode(changed)).size() == bare.size(), "True Ironman, another code");
        else expect(encode(changed) == code, "no True Ironman without Ironman");
    }
    expect(passed == 0, "typing mistakes (" + std::to_string(passed) + " pass)");
    // what a later version may add: the next rules, options, values, layout bits, blocks and the next layout
    const auto refused = [&](const std::vector<u8>& data, const char* what) {
        expect(decode(text_of(data), back) == Problem::kNewer, std::string("a newer version's ") + what);
    };
    Run plainRun;
    plainRun.rules = 1;
    plainRun.strength = true;
    for (int bit = challenge::kRules; bit < 16; ++bit) {
        Run r = plainRun;
        r.rules |= 1u << bit;
        refused(pack(r), "rule");
    }
    const auto raw = [](u32 randomized, u32 game, u32 level, u32 rate, u32 rules, u32 fighter, u32 rest) {
        Writer w;
        w.put(randomized, 1);
        w.put(game, 3);
        w.put(level, 3);
        w.put(rate, 1);
        w.put(rules, 16);
        w.put(fighter, 3);
        w.put(rest, 3);
        return w;
    };
    refused(raw(0, 6, 1, 0, 1, 0, 0).out, "kind of game");
    refused(raw(0, 0, 5, 0, 1, 0, 0).out, "difficulty");
    refused(raw(0, 0, 1, 0, 1, 3, 0).out, "fighter without Solo battles");
    refused(raw(0, 0, 1, 0, 0, 0, 0).out, "code of no run");
    refused(raw(0, 0, 1, 0, kTrueIronman, 0, 0).out, "True Ironman alone");
    refused(raw(0, 0, 1, 0, kTrueIronman | (challenge::kAllRules & ~(1u << challenge::kIronman)), 0, 0).out, "True Ironman without Ironman");
    expect(decode(text_of(raw(0, 0, 1, 0, kTrueIronman | 1u << challenge::kIronman, 0, 0).out), back) == Problem::kNone && back.trueIronman &&
               back.rules == 1u << challenge::kIronman,
           "the bit of True Ironman");
    for (u32 b = 1; b < 8; b <<= 1) refused(raw(0, 0, 1, 0, 1, 0, b).out, "layout bit");
    // (the highest of the three is known with a fighter: only his weapons are found; the next one with Axl: his forms)
    constexpr u32 kSolo = 1u << challenge::kSoloBattles;
    refused(raw(0, 0, 1, 0, kSolo, 7, 1).out, "layout bit behind a fighter");
    refused(raw(0, 0, 1, 0, kSolo, 0, 4).out, "finds without a fighter");
    for (u32 f = 0; f < 7; ++f) refused(raw(0, 0, 1, 0, kSolo, f, 2).out, "forms without Axl");
    expect(decode(text_of(raw(0, 0, 1, 0, kSolo, 7, 2).out), back) == Problem::kNone && back.bossForms && !back.ownFinds && back.fighter == challenge::kAxl,
           "the bit of Axl's forms");
    expect(decode(text_of(raw(0, 0, 1, 0, kSolo, 7, 4).out), back) == Problem::kNone && back.ownFinds && back.fighter == 6,
           "the bit of the fighter's finds");
    {
        Writer w = raw(0, 0, 1, 0, 1, 0, 0);
        w.put(1, 5);
        refused(w.out, "block");
        w = raw(0, 0, 1, 1, 1, 0, 0);
        w.put(201, 8);
        refused(w.out, "encounter rate");
        w = raw(0, 0, 4, 0, 1, 0, 0);
        for (const u32 p : {24u, 100u, 100u, 100u}) w.put(p, 9);
        refused(w.out, "percent");
        for (int bit = 0; bit < 23; ++bit) {  // (the options this version knows are the ones it writes)
            randomizer::Options o;
            const bool known = randomizer::options_of(1u << bit, 7, o);
            w = raw(1, 0, 1, 0, 0, 0, 0);
            w.put(1u << bit, 23);
            w.put(7, 32);
            if (known) expect(decode(text_of(w.out), back) == Problem::kNone && back.options == o, "randomizer option");
            else refused(w.out, "randomizer option");
        }
        // options of two bits with three values (the colors of the boxes stand in the bits 14 and 21)
        for (const u32 bits : {3u << 10, 3u << 12, 3u << 15, 3u << 17, 3u << 19, 1u << 14 | 1u << 21}) {
            w = raw(1, 0, 1, 0, 0, 0, 0);
            w.put(bits, 23);
            w.put(7, 32);
            refused(w.out, "randomizer option's value");
        }
        w = raw(1, 0, 1, 0, 0, 0, 0);
        w.put(1, 23);
        w.put(0, 32);
        refused(w.out, "randomizer without a seed");
        w = raw(1, 0, 1, 0, 1, 0, 0);
        for (u32 k = 0; k < 40; ++k) w.put(k, 5);
        refused(w.out, "longer code");
    }
    const std::string one = encode(plainRun);
    expect(decode("MMXCMRUN2" + one.substr(first), back) == Problem::kNewer, "the next layout");
    expect(decode(kPrefix, back) == Problem::kMistyped && decode("MMXCMRUN", back) == Problem::kMistyped &&
               decode("MMXCMRUNI", back) == Problem::kMistyped,
           "too short");
    expect(decode(one.substr(0, one.size() - 1) + "*", back) == Problem::kMistyped, "a character outside the alphabet");
    expect(decode("MMXCMR1-0000D-W000C-1SK", back) == Problem::kNotACode && decode("HELLO", back) == Problem::kNotACode &&
               decode("", back) == Problem::kNotACode,
           "not a run code");
    // percents of its own that are a preset's are that preset (two players at the same strength, one code)
    Run hard = plainRun;
    for (int v = 0; v < kValues; ++v) hard.percent[v] = difficulty::percent(difficulty::kHard, static_cast<difficulty::Value>(v));
    expect(plain(encode(hard)).size() == plain(one).size(), "a preset has no percents of its own");
    // codes that never change, character for character
    Run fixed;
    fixed.rules = 1u << challenge::kSoloBattles | 1u << challenge::kIronman;
    fixed.fighter = 1;
    fixed.strength = true;
    const std::string soloCode = encode(fixed);
    fixed.randomized = true;
    fixed.options = randomizer::preset(randomizer::Preset::Standard, 12345);
    fixed.game = kNgPlus;
    fixed.enemies = ngplus_enemies::kCycle;
    std::copy(hard.percent, hard.percent + kValues, fixed.percent);
    fixed.encounterRate = 50;
    const std::string fullCode = encode(fixed);
    fixed.ownFinds = true;
    const std::string ownCode = encode(fixed);
    fixed.fighter = challenge::kAxl;
    fixed.bossForms = true;
    const std::string formsCode = encode(fixed);
    fixed.trueIronman = true;
    const std::string trueCode = encode(fixed);
    expect(soloCode == "MMXCMRUN1-080M0-GCCG", "the code of a Solo battles run: " + soloCode);
    expect(fullCode == "MMXCMRUN1-MW0M0-G000D-W000C-1S682-AJ", "the code of a full run: " + fullCode);
    expect(ownCode == "MMXCMRUN1-MW0M0-M000D-W000C-1S68N-T2", "the code of a full run with the fighter's finds: " + ownCode);
    expect(formsCode == "MMXCMRUN1-MW0M1-Y000D-W000C-1S686-7X", "the code of a full run with Axl's forms: " + formsCode);
    expect(trueCode == "MMXCMRUN1-MY0M1-Y000D-W000C-1S68S-Y1", "the code of a full run with True Ironman: " + trueCode);
    expect(is_run_code("MMXCMRUNI -080M0-GCCG") && decode("MMXCMRUNI -080M0-GCCG", back) == Problem::kNone &&
               encode(back) == soloCode,
           "a code as the game's font shows it");
    log_info("run code: test: %d of %d checks passed; codes of %zu to %zu characters; caught: %d single wrong characters, "
             "%d swapped pairs, %d of another length, %d with two to four wrong ones (%d not caught); e.g. %s",
             cases - failed, cases, shortest, longest, typos, swaps, lengths, more, passed, fullCode.c_str());
}

}  // namespace run_code
