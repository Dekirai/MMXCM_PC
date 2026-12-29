// Challenge runs: the rules of the game in play, their records per save place and the badges
// (challenge.h). The same bookkeeping as the equipment sets' save/equipsets/saves.txt: one line per
// place, the place's last save, so a memory card slot keeps its record however much is saved
// elsewhere.
#include "platform/challenge.h"

#include "common/log.h"
#include "game/battle/battle_manual.h"
#include "game/field.h"
#include "game/game.h"
#include "game/memory.h"
#include "game/port_text.h"
#include "platform/achievements.h"
#include "platform/axl_forms.h"
#include "platform/bossrush.h"
#include "platform/cheats.h"
#include "platform/difficulty.h"
#include "platform/game_state.h"
#include "platform/host.h"
#include "platform/mini_json.h"
#include "platform/new_game_plus.h"
#include "platform/randomizer.h"
#include "platform/solo_finds.h"
#include "platform/solo_shop.h"
#include "platform/tank_finds.h"

#include <algorithm>
#include <bit>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <map>
#include <random>
#include <string_view>
#include <vector>

namespace challenge {
namespace {

namespace fs = std::filesystem;

constexpr u32 kMasterSize = 0x1898;  // the master work area set_load_data copies
constexpr s32 kCardSlots = 0x4000;   // the first slot's offset in "RockmanX CM"
constexpr s32 kCardSlotSize = 0x2000;
constexpr int kCards = 8;
constexpr const char* kCardFile = "RockmanX CM";
constexpr const char* kNames[kRules] = {"no-battle-items", "no-sub-tanks",    "no-hyper-mode", "no-escape",
                                        "no-shopping",     "no-force-metals", "solo-battles",  "no-random-battles",
                                        "ironman",         "no-exp"};

constexpr const char* kFighterNames[kFighters] = {"x", "zero", "spider", "massimo", "marino", "cinnamon", "axl"};
constexpr const char* kThreeRulesId = "three-rules";  // (the badge of kBadgeThreeRules in badges.json)
constexpr const char* kFighterBadgeIds[kFighters] = {"solo-x",      "solo-zero",     "solo-spider", "solo-massimo",
                                                     "solo-marino", "solo-cinnamon", "solo-axl"};
constexpr u32 kAllMarks = kMarkCheat | kMarkEasier;
constexpr std::string_view kTanksField = " tank=";  // (in saves.txt: SaveRecord::tanks, hex)

// The game's own counts in the master work area (all from 0 in a new game, also in a New Game+: new_game_plus.cpp).
constexpr u32 kBattles = 0x804A3760u;    // battles begun (battle_core_init)
constexpr u32 kEscapes = 0x804A38D4u;    // ... and run from (b_pl_esc)
constexpr u32 kBattleExp = 0x804A380Cu;  // EXP gained in battles (make_result)
constexpr u32 kPurchases[4] = {0x804A2A88u, 0x804A2A90u, 0x804A2A98u, 0x804A2AA0u};  // (shop.cpp; each followed by its zenny)
// Chapter 1 (script01.cpp): set right before its first event battle, the only one ahead of its boss, and right before
// the boss (event battle 2, whoever the randomizer put there)
constexpr s16 kFirstEventFlag = 39, kFirstBossFlag = 7;

u32 g_rules = 0, g_broken = 0;  // the game in play
u32 g_marks = 0;                // what keeps the game in play from earning badges (Mark)
int g_fighter = -1;             // Solo battles: the run's chosen fighter (-1 the first of the formation)
bool g_ownFinds = false;        // ... and only his weapons are found
bool g_bossForms = false;       // ... Axl learns the forms of his Action Trigger boss by boss
u32 g_run = 0;                  // the run's id (0: a run that never had Ironman)
bool g_lost = false;            // Ironman ended in a lost battle
bool g_lostNow = false;         // ... whose defeat is still on screen, or whose Retry is played
bool g_true = false;            // True Ironman: that battle ends the run
u32 g_chosen = 0;               // the Challenges window's choice for the next new game
int g_chosenFighter = -1;
bool g_chosenOwnFinds = false;
bool g_chosenBossForms = false;
bool g_chosenTrue = false;

// The battle under way, as it counts for the badges.
struct Fight {
    bool on = false;    // its enemies were set up
    bool lost = false;  // the party fell: a retry sets them up anew
    int life = 0;       // the lowest life energy percent of an enemy set up
    int damage = 0;     // the lowest damage percent of a frame played since
};
Fight g_fight;

struct SaveRecord {
    u64 hash = 0;
    u32 rules = 0, broken = 0, marks = 0;
    int fighter = -1;
    u32 run = 0;
    bool lost = false;
    bool ownFinds = false;
    bool bossForms = false;
    bool trueIronman = false;
    u64 tanks = 0;  // the Tank boxes opened with something else in them (tank_finds.h)
    bool locked() const { return trueIronman && lost; }  // (the run is over: not to be loaded)
    bool operator==(const SaveRecord&) const = default;
};
std::map<std::string, SaveRecord> g_saves;  // per place
bool g_savesRead = false;
u32 g_savesGeneration = 1;                  // (counts their changes)

u64 fnv64(const u8* p, size_t n) {
    u64 h = 0xCBF29CE484222325ull;
    for (size_t i = 0; i < n; ++i) h = (h ^ p[i]) * 0x100000001B3ull;
    return h;
}

// "a cheat", "easier settings", "a cheat and easier settings"; "none"
std::string mark_text(u32 m) {
    if ((m & kAllMarks) == kAllMarks) return "a cheat and easier settings";
    if (m & kMarkCheat) return "a cheat";
    if (m & kMarkEasier) return "easier settings";
    return "none";
}

// (behind the rules in the log; with Solo battles switched off everyone's weapons are found again)
const char* finds_text(u32 rules, bool own) {
    return own && (rules >> kSoloBattles) & 1u ? " (only the fighter's weapons are found)" : "";
}
const char* forms_text(bool bossForms) { return bossForms ? " (Axl's forms boss by boss)" : ""; }
const char* true_text(bool trueIronman) { return trueIronman ? " (True Ironman)" : ""; }

// An id for a run with Ironman, which its saves share.
u32 new_run_id() {
    const u64 t = static_cast<u64>(std::chrono::system_clock::now().time_since_epoch().count());
    return std::max<u32>(1, std::random_device{}() ^ static_cast<u32>(t ^ (t >> 32)));
}

// The game in play has badges to lose for easier settings.
bool can_earn() { return rules() && !(g_marks & kMarkEasier); }

void mark_easier(const char* format, int a, int b = 0, int c = 0) {
    char why[128];
    std::snprintf(why, sizeof(why), format, a, b, c);
    mark(kMarkEasier, why);
}

// Weaker enemies in the battle under way.
void check_fight() {
    if (can_earn() && (g_fight.life < 100 || g_fight.damage < 100))
        mark_easier("a battle at enemy life energy %d %%, damage %d %%", g_fight.life, g_fight.damage);
}

std::string utf8(const fs::path& p) {
    const std::u8string s = p.u8string();
    return std::string(s.begin(), s.end());
}

fs::path saves_path() { return host_save_dir() / "challenges" / "saves.txt"; }

bool known_place(const std::string& p) {
    if (p == "quick" || p == "auto") return true;
    const auto numbered = [&](const char* prefix) {  // "card1", "slot10" (the Extras page's save slots)
        return p.size() > 4 && p.size() <= 6 && p.rfind(prefix, 0) == 0 &&
               std::all_of(p.begin() + 4, p.end(), [](char c) { return c >= '0' && c <= '9'; });
    };
    return numbered("card") || numbered("slot");
}

void read_saves() {
    if (g_savesRead) return;
    g_savesRead = true;
    std::ifstream f(saves_path());
    std::string line;
    while (std::getline(f, line)) {
        char place[16] = {};
        unsigned long long hash = 0;
        unsigned rules = 0, broken = 0, marks = 0;  // (marks: a fifth field, none in older lines)
        unsigned fighter = 0;                       // (a sixth: the id + 1 of the chosen fighter)
        unsigned run = 0, lost = 0;                 // (with Ironman: the run's id, 1 once it is lost)
        unsigned ownFinds = 0;                      // (with a chosen fighter: 1 when only his weapons are found)
        unsigned bossForms = 0;                     // (with Axl: 1 when he learns his forms boss by boss)
        unsigned trueIronman = 0;                   // (with Ironman: 1 when a lost battle ends the run)
        if (std::sscanf(line.c_str(), "%15s %llx %x %x %x %x %x %x %x %x %x", place, &hash, &rules, &broken, &marks, &fighter, &run,
                        &lost, &ownFinds, &bossForms, &trueIronman) < 4 ||
            !known_place(place))
            continue;
        g_saves[place] = {hash, rules & kAllRules, broken & kAllRules, marks & kAllMarks,
                          fighter <= kFighters ? static_cast<int>(fighter) - 1 : -1, run, lost != 0,
                          ownFinds != 0 && fighter >= 1 && fighter <= kFighters, bossForms != 0 && fighter == kAxl + 1,
                          trueIronman != 0 && run != 0, 0};
        // (after the fields, by its name: versions that do not know it read as many as there are before it)
        if (const size_t at = line.find(kTanksField); at != std::string::npos)
            g_saves[place].tanks = std::strtoull(line.c_str() + at + kTanksField.size(), nullptr, 16);
    }
}

// (of two records of the same bytes the one that is not locked: saved before and after Ironman was switched off)
const SaveRecord* find_save(u64 hash) {
    const SaveRecord* locked = nullptr;
    for (const auto& [place, r] : g_saves) {
        if (r.hash != hash) continue;
        if (!r.locked()) return &r;
        locked = &r;
    }
    return locked;
}

bool any_locked() {
    read_saves();
    return std::any_of(g_saves.begin(), g_saves.end(), [](const auto& s) { return s.second.locked(); });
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
    ++g_savesGeneration;
    std::string out;
    char b[64];
    for (const auto& [p, r] : g_saves) {
        std::snprintf(b, sizeof(b), "%s %016llX %02X %02X %02X", p.c_str(), static_cast<unsigned long long>(r.hash),
                      r.rules, r.broken, r.marks);
        out += b;
        if (r.fighter >= 0 || r.run) out += " " + std::to_string(r.fighter + 1);
        const bool forms = r.bossForms || r.trueIronman, finds = r.ownFinds || forms;  // (a field has all before it)
        if (r.run || finds) {
            std::snprintf(b, sizeof(b), " %08X %d", r.run, r.lost ? 1 : 0);
            out += b;
        }
        if (finds) out += r.ownFinds ? " 1" : " 0";
        if (forms) out += r.bossForms ? " 1" : " 0";
        if (r.trueIronman) out += " 1";
        if (r.tanks) {
            std::snprintf(b, sizeof(b), "%llX", static_cast<unsigned long long>(r.tanks));
            out.append(kTanksField) += b;
        }
        out += "\n";
    }
    std::string error;
    if (write_text(saves_path(), out, error)) return true;
    log_warn("challenge: %s", error.c_str());
    return false;
}

// A save was written to `place`: its line is set (a challenge run), kept for a copy of a recorded
// save, or removed. Nothing is written while the file has nothing to change.
void remember(const std::string& place, const u8* master, const char* what) {
    read_saves();
    const u64 hash = fnv64(master, kMasterSize);
    SaveRecord rec{hash, g_rules, g_broken, g_marks, g_fighter, g_run, g_lost, g_ownFinds, g_bossForms, g_true, 0};
    if (rec.rules || rec.broken) rec.tanks = tank_finds::opened();
    if (!rec.rules && !rec.broken)
        if (const SaveRecord* copy = find_save(hash)) rec = *copy;
    const auto it = g_saves.find(place);
    if (!rec.rules && !rec.broken) {
        if (it == g_saves.end()) return;  // (no rules, and no record to forget)
        g_saves.erase(it);
    } else {
        if (it != g_saves.end() && it->second == rec) return;
        g_saves[place] = rec;
    }
    if (!write_saves()) return;
    if (!rec.rules && !rec.broken) log_info("challenge: %s without rules: the old record (%s) removed", what, place.c_str());
    else log_info("challenge: %s recorded as %s (%016llX): rules %s%s%s%s, switched off %s, marks %s", what, place.c_str(),
                  static_cast<unsigned long long>(hash), text(rec.rules, rec.fighter).c_str(), finds_text(rec.rules, rec.ownFinds),
                  forms_text(rec.bossForms), true_text(rec.trueIronman), text(rec.broken).c_str(), mark_text(rec.marks).c_str());
}

// ---------------------------------------------------------------- badges

std::string g_badges[kBadges];  // when each was earned, empty: not earned
bool g_badgesRead = false;

fs::path badges_path() { return host_save_dir() / "challenges" / "badges.json"; }

const char* badge_id(int b) {
    return b >= kBadgeFighters ? kFighterBadgeIds[b - kBadgeFighters] : b == kBadgeThreeRules ? kThreeRulesId : kNames[b];
}

// A date as the file keeps it: "2026-12-09 19:40" (anything else from a hand-edited file is dropped).
bool valid_date(const std::string& s) {
    int y = 0, m = 0, d = 0, h = 0, mi = 0;
    return s.size() == 16 && std::sscanf(s.c_str(), "%4d-%2d-%2d %2d:%2d", &y, &m, &d, &h, &mi) == 5 && y >= 2000 &&
           y <= 9999 && m >= 1 && m <= 12 && d >= 1 && d <= 31 && h >= 0 && h <= 23 && mi >= 0 && mi <= 59;
}

void read_badges() {
    if (g_badgesRead) return;
    g_badgesRead = true;
    mini_json::Value root;
    std::string error;
    if (!mini_json::read_file(badges_path(), root, error)) {
        if (!error.empty()) {
            log_warn("challenge: %s is %s; it is kept as badges.json.bad and the badges start over",
                     mini_json::utf8(badges_path()).c_str(), error.c_str());
            std::error_code ec;
            fs::path bad = badges_path();
            bad += ".bad";
            fs::rename(badges_path(), bad, ec);
        }
        return;
    }
    const mini_json::Value* list = root.get("badges");
    int count = 0;
    for (int b = 0; b < kBadges && list; ++b) {
        const std::string date = list->str(badge_id(b));
        if (date.empty()) continue;
        if (!valid_date(date)) {
            log_warn("challenge: badges.json: \"%s\" has no valid date; it counts as not earned", badge_id(b));
            continue;
        }
        g_badges[b] = date;
        ++count;
    }
    log_info("challenge: %d of %d badges earned", count, kBadges);
}

bool write_badges() {
    mini_json::Writer w;
    w.begin_object();
    w.number("version", 1);
    w.begin_object("badges");
    for (int b = 0; b < kBadges; ++b)
        if (!g_badges[b].empty()) w.string(badge_id(b), g_badges[b]);
    w.end_object();
    w.end_object();
    std::string error;
    if (mini_json::write_file(badges_path(), w.text, error)) return true;
    log_warn("challenge: cannot write %s: %s", mini_json::utf8(badges_path()).c_str(), error.c_str());
    return false;
}

std::string now_text() {
    const std::time_t t = std::time(nullptr);
    std::tm tm{};
    if (localtime_s(&tm, &t) != 0) return "2000-01-01 00:00";
    char buf[32];
    std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M", &tm);
    return buf;
}

// --test-challenge HEX[:ID[:own][:forms][:true]]: the rules of every game in play (automated checks of the enforcement)
u32 test_rules() { return static_cast<u32>(host_config().testChallengeRules) & kAllRules; }
bool test_override() { return host_config().testChallengeRules >= 0; }

bool true_flag() { return test_override() ? host_config().testChallengeTrue : g_true; }

// The ending was seen: a run with True Ironman is finished, from now on a defeat costs it what Ironman does. (Also
// the saves in which the rule is still on when it was switched off since; not those locked before, and none for
// the rules of --test-challenge, which are not the loaded save's own.)
void finish_true_ironman() {
    const bool on = true_ironman();
    if (test_override()) host_config().testChallengeTrue = false;
    g_true = false;
    read_saves();
    int saves = 0;
    for (auto& [place, r] : g_saves) {
        if (test_override() || !g_run || r.run != g_run || !r.trueIronman || r.locked()) continue;
        r.trueIronman = false;
        ++saves;
    }
    if (saves) write_saves();
    if (on || saves)
        log_info("challenge: the ending is seen: the run %08X is finished, True Ironman ends it no more (%d of its saves)", g_run,
                 saves);
}

}  // namespace

u32 rules() { return test_override() ? test_rules() & ~g_broken : g_rules; }
u32 broken() { return g_broken; }
u32 marks() { return g_marks; }

std::string badge_date(int b) {
    read_badges();
    return b >= 0 && b < kBadges ? g_badges[b] : std::string();
}

int badges_earned() {
    read_badges();
    int n = 0;
    for (const std::string& d : g_badges) n += !d.empty();
    return n;
}

int fighter_badges_earned() {
    read_badges();
    int n = 0;
    for (int i = 0; i < kFighters; ++i) n += !g_badges[kBadgeFighters + i].empty();
    return n;
}

int battle_fighters() { return blocks(kSoloBattles) ? 1 : host_config().battleFighters; }
int solo_fighter() { return blocks(kSoloBattles) ? chosen_fighter() : -1; }
int chosen_fighter() {
    return test_override() ? std::clamp(host_config().testChallengeFighter, -1, kFighters - 1) : g_fighter;
}
bool own_finds() { return test_override() ? host_config().testChallengeOwnFinds : g_ownFinds; }
int finds_fighter() { return own_finds() ? solo_fighter() : -1; }
bool boss_forms() { return test_override() ? host_config().testChallengeBossForms : g_bossForms; }
int encounter_rate() { return blocks(kNoRandomBattles) ? 0 : host_config().encounterRate; }
bool ironman_lost() { return g_lost; }
bool ironman_lost_now() { return g_lostNow; }
bool true_ironman() { return blocks(kIronman) && true_flag(); }
bool run_over() { return g_lostNow && true_flag(); }

u64 fingerprint(const u8* master) { return fnv64(master, kMasterSize); }

bool save_locked(const std::string& place, u64 hash) {
    if (!any_locked()) return false;
    if (const auto it = g_saves.find(place); it != g_saves.end() && it->second.hash == hash) return it->second.locked();
    const SaveRecord* copy = find_save(hash);  // (a save file copied from another place)
    return copy && copy->locked();
}

bool card_locked(int slot) {
    if (slot < 0 || slot >= kCards || !any_locked()) return false;
    // (the memory card screen asks for every slot in every frame: the file is read again when it or a record changed)
    static bool locked[kCards] = {};
    static fs::file_time_type time{};
    static u32 generation = 0;
    const fs::path path = host_save_dir() / "cardA" / "RockmanX_CM.dat";
    std::error_code ec;
    const fs::file_time_type now = fs::last_write_time(path, ec);
    if (ec) return false;
    if (generation != g_savesGeneration || time != now) {
        std::ifstream in(path, std::ios::binary);
        if (!in) return false;
        generation = g_savesGeneration;
        time = now;
        std::vector<u8> master(kMasterSize);
        for (int s = 0; s < kCards; ++s) {
            in.seekg(kCardSlots + s * kCardSlotSize);
            locked[s] = static_cast<bool>(in.read(reinterpret_cast<char*>(master.data()), kMasterSize));
            for (u8& b : master) b ^= 0x5A;
            locked[s] = locked[s] && save_locked("card" + std::to_string(s + 1), fingerprint(master.data()));
        }
    }
    return locked[slot];
}

const char* run_over_text() {
    static constexpr const char* kText[3] = {kRunOverText, "Cette partie est finie (Ironman véritable).",
                                             "Dieser Durchgang ist vorbei (echter Ironman)."};
    return kText[port_language()];
}

Easier easier(const int (&percent)[4], int encounterRate, u32 r) {
    const int life = percent[difficulty::kEnemyHp], damage = percent[difficulty::kEnemyDamage];
    const int limit = difficulty::reward_limit(life, damage);
    if (life < 100 || damage < 100) return Easier::kFights;
    if (percent[difficulty::kExp] > limit && !((r >> kNoExp) & 1u)) return Easier::kExp;
    if (percent[difficulty::kZenny] > limit) return Easier::kZenny;
    if (encounterRate < 100 && !((r >> kNoRandomBattles) & 1u)) return Easier::kEncounters;
    return Easier::kNo;
}

Easier outlook(u32 added) {
    const u32 r = rules() | added;
    if (!r || g_marks) return Easier::kNo;
    using namespace difficulty;
    const int now[4] = {percent(kEnemyHp), percent(kEnemyDamage), percent(kExp), percent(kZenny)};
    return easier(now, host_config().encounterRate, r);
}

int battle_limit() { return rules() && !g_marks && g_fight.on ? difficulty::reward_limit(g_fight.life, g_fight.damage) : -1; }

void frame() {
    // (the field menu holds g_pauseCount at 2, the battle's pause at 1: only what is played counts)
    if (g_fight.on && game_state::battle() == game_state::Battle::None) {
        g_fight = {};
    } else if (g_fight.on && !g_fight.lost && !g_pauseCount) {
        g_fight.damage = std::min(g_fight.damage, difficulty::percent(difficulty::kEnemyDamage));
        check_fight();
    }
    if (!rules()) return;  // (a run with rules on: nothing else can earn a badge)
    if (cheats::active() && !(g_marks & kMarkCheat)) mark(kMarkCheat, "a cheat is on");
    if (can_earn() && !g_pauseCount && encounter_rate() < 100 && !blocks(kNoRandomBattles))
        mark_easier("random encounters at %d %%", encounter_rate());
}

void enemy_set_up() {
    const int life = difficulty::percent(difficulty::kEnemyHp);
    if (!g_fight.on || g_fight.lost) g_fight = {true, false, life, difficulty::percent(difficulty::kEnemyDamage)};
    g_fight.life = std::min(g_fight.life, life);
    check_fight();
}

void battle_won(int exp, int zenny) {
    Fight f = g_fight;
    if (!f.on) f = {true, false, difficulty::percent(difficulty::kEnemyHp), difficulty::percent(difficulty::kEnemyDamage)};
    g_fight = {};
    if (!can_earn()) return;
    const int limit = difficulty::reward_limit(f.life, f.damage);
    const int e = exp > 0 && !blocks(kNoExp) ? difficulty::percent(difficulty::kExp) : 0;
    const int z = zenny > 0 ? difficulty::percent(difficulty::kZenny) : 0;
    if (e > limit) mark_easier("%d %% EXP for a battle at enemy life energy %d %%, damage %d %%", e, f.life, f.damage);
    else if (z > limit) mark_easier("%d %% zenny for a battle at enemy life energy %d %%, damage %d %%", z, f.life, f.damage);
    else if (!g_marks && (e > 100 || z > 100))
        log_info("challenge: %d %% EXP, %d %% zenny for a battle at enemy life energy %d %%, damage %d %%: the badges stay", e,
                 z, f.life, f.damage);
}

void mark(Mark m, const char* why) {
    if (!rules() || (g_marks & m) == m) return;
    g_marks |= m;
    log_info("challenge: %s in this run (%s): it earns no badges (frame %u)", mark_text(m).c_str(), why,
             host_frame_count());
}

void game_cleared() {
    achievements::story_cleared(ngplus::current_cycle());
    frame();  // (this frame's state counts too)
    finish_true_ironman();
    const u32 r = rules();
    if (!r) {
        if (g_broken) log_info("challenge: the game is cleared, every rule switched off: no badges");
        return;
    }
    if (g_marks) {
        log_info("challenge: the game is cleared with the rules %s, but %s: no badges", text(r).c_str(),
                 mark_text(g_marks).c_str());
        return;
    }
    read_badges();
    const std::string now = now_text();
    std::string earned;
    auto earn = [&](int b) {
        if (!g_badges[b].empty()) return;
        g_badges[b] = now;
        earned += (earned.empty() ? "" : " ") + std::string(badge_id(b));
    };
    for (int i = 0; i < kRules; ++i)
        if ((r >> i) & 1u) earn(i);
    if (std::popcount(r) >= kThreeRules) earn(kBadgeThreeRules);
    if (const int f = solo_fighter(); f >= 0) earn(kBadgeFighters + f);
    if (earned.empty()) {
        log_info("challenge: the game is cleared with the rules %s: their badges were earned before", text(r).c_str());
        return;
    }
    write_badges();
    log_info("challenge: the game is cleared with the rules %s: badges earned: %s (%d of %d)", text(r).c_str(),
             earned.c_str(), badges_earned(), kBadges);
}

void battle_lost() {
    g_fight.lost = true;
    g_lostNow = blocks(kIronman);
    if (!g_lostNow) return;
    constexpr u32 bit = 1u << kIronman;
    const bool ended = run_over();  // (True Ironman: these saves are locked with it)
    g_rules &= ~bit;
    g_broken |= bit;
    g_lost = true;
    // the run's saves keep everything else (an id of 0: a record without one; the rules of --test-challenge are
    // not the loaded save's own: its run loses nothing)
    read_saves();
    int saves = 0;
    for (auto& [place, r] : g_saves) {
        if (test_override() || !g_run || r.run != g_run || !(r.rules & bit)) continue;
        r.rules &= ~bit;
        r.broken |= bit;
        r.lost = true;
        r.trueIronman = r.trueIronman && ended;
        ++saves;
    }
    if (saves) write_saves();
    if (ended) {
        log_info("challenge: a battle is lost: True Ironman: the run %08X is over (frame %u); saves locked: %d", g_run,
                 host_frame_count(), saves);
        return;
    }
    log_info("challenge: a battle is lost: Ironman ends in this run %08X (frame %u), also in %d of its saves; rules now %s",
             g_run, host_frame_count(), saves, text(rules()).c_str());
}

bool blocks(Rule r) { return (rules() >> r) & 1u; }
bool active() { return rules() || g_broken; }

void switch_off(Rule r) {
    if (r < 0 || r >= kRules || !blocks(r)) return;
    const bool finds = finds_fighter() >= 0;
    g_rules &= ~(1u << r);
    g_broken |= 1u << r;
    log_info("challenge: %s switched off for this run (rules now %s, switched off %s)", kNames[r], text(rules()).c_str(),
             text(g_broken).c_str());
    if (r == kSoloBattles) {
        log_info("challenge: battle_fighters=%d counts again from the next battle", host_config().battleFighters);
        solo_shop::refresh();  // (the original stock again)
        if (finds) {           // (and everyone's weapons)
            solo_finds::refresh();
            randomizer::write_spoiler(true);
        }
        all_forms();           // (and Axl's forms)
    }
    if (r == kNoSubTanks) {
        tank_finds::refresh();  // (Tank Energy and Tank Parts again, in the boxes still closed)
        randomizer::write_spoiler(true);
    }
    if (r == kIronman) {
        if (test_override()) host_config().testChallengeTrue = false;
        if (g_true) log_info("challenge: a lost battle no longer ends this run (True Ironman); its older saves keep the rule");
        g_true = false;
    }
    if (r == kNoRandomBattles) log_info("challenge: encounter_rate=%d counts again", host_config().encounterRate);
    if (r == kNoExp) log_info("challenge: EXP %d %% counts again", difficulty::percent(difficulty::kExp));
}

bool open_for_rules() { return !bossrush::active() && g_scenario == 1 && !check_flag(kFirstBossFlag); }

NotAdded not_added(Rule r) {
    if ((g_broken >> r) & 1u) return r == kIronman && g_lost ? NotAdded::kLost : NotAdded::kGivenUp;
    if (!open_for_rules()) return NotAdded::kTooLate;
    switch (r) {
    case kNoEscape: return mem<s32>(kEscapes) > 0 ? NotAdded::kRan : NotAdded::kNo;
    case kNoShopping:
        return std::any_of(std::begin(kPurchases), std::end(kPurchases), [](u32 a) { return mem<s32>(a) > 0; })
                   ? NotAdded::kBought
                   : NotAdded::kNo;
    case kNoRandomBattles:
        return mem<s32>(kBattles) > (check_flag(kFirstEventFlag) ? 1 : 0) ? NotAdded::kRandomBattle : NotAdded::kNo;
    case kNoExp: return mem<s32>(kBattleExp) > 0 ? NotAdded::kGainedExp : NotAdded::kNo;
    default: return NotAdded::kNo;  // (nothing in the save tells)
    }
}

void switch_on(Rule r) {
    if (r < 0 || r >= kRules || blocks(r) || not_added(r) != NotAdded::kNo) return;
    if (test_override()) host_config().testChallengeRules |= 1 << r;
    else g_rules |= 1u << r;
    log_info("challenge: %s switched on for the rest of this run, before the first boss (rules now %s; frame %u)", kNames[r],
             text(rules()).c_str(), host_frame_count());
    if (r == kSoloBattles) {
        log_info("challenge: from the next battle on the first of the formation fights alone");
        solo_shop::refresh();
    }
    if (r == kNoForceMetals) challenge_party_start();  // (the ones that are worn go into the stock)
    if (r == kIronman && !g_run) {
        g_run = new_run_id();
        log_info("challenge: the run has the id %08X from now on; its older saves have no Ironman", g_run);
    }
    // the Tank boxes get other contents, and what another rule makes useless leaves them
    if (blocks(kNoSubTanks) && (r == kNoSubTanks || r == kNoBattleItems || r == kNoShopping || r == kNoForceMetals)) {
        tank_finds::refresh();
        randomizer::write_spoiler(true);
    }
    // (as New Game+ marks a run whose source save was made in a game with a cheat)
    if (achievements::game_cheated()) mark(kMarkCheat, "a cheat was on in this game before");
}

void set_own_finds(bool own) {
    if (own == own_finds() || solo_fighter() < 0) return;
    if (test_override()) host_config().testChallengeOwnFinds = own;
    else g_ownFinds = own;
    log_info("challenge: the run finds %s weapons from now on (frame %u)", own ? "only the fighter's" : "everyone's",
             host_frame_count());
    solo_finds::refresh();
    randomizer::write_spoiler(true);  // (it lists what is found)
}

void all_forms() {
    if (!boss_forms()) return;
    if (test_override()) host_config().testChallengeBossForms = false;
    else g_bossForms = false;
    log_info("challenge: Axl learns no forms boss by boss any more (frame %u)", host_frame_count());
    axl_forms::all();
}

void choose(u32 r, int fighter, bool ownFinds, bool bossForms, bool trueIronman) {
    g_chosen = r & kAllRules;
    g_chosenFighter = (r >> kSoloBattles) & 1u && fighter >= 0 && fighter < kFighters ? fighter : -1;
    g_chosenOwnFinds = ownFinds && g_chosenFighter >= 0;
    g_chosenBossForms = bossForms && g_chosenFighter == kAxl;
    g_chosenTrue = trueIronman && (g_chosen >> kIronman) & 1u;
}

void new_game() {
    g_rules = g_chosen;
    g_fighter = g_chosenFighter;
    g_ownFinds = g_chosenOwnFinds;
    g_bossForms = g_chosenBossForms;
    g_true = g_chosenTrue;
    g_broken = g_marks = 0;
    g_chosen = 0;
    g_chosenFighter = -1;
    g_chosenOwnFinds = g_chosenBossForms = g_chosenTrue = false;
    g_fight = {};
    g_run = 0;
    g_lost = g_lostNow = false;
    if ((g_rules >> kIronman) & 1u) g_run = new_run_id();
    if (g_rules)
        log_info("challenge: a new game with the rules %s%s%s%s", text(g_rules, g_fighter).c_str(), finds_text(g_rules, g_ownFinds),
                 forms_text(g_bossForms), true_text(g_true));
    solo_shop::refresh();  // (randomizer::new_game wrote its tables before)
    solo_finds::refresh();
    tank_finds::start(0);
}

void title() {
    g_rules = g_broken = g_marks = g_chosen = g_run = 0;
    g_fighter = g_chosenFighter = -1;
    g_ownFinds = g_chosenOwnFinds = g_bossForms = g_chosenBossForms = false;
    g_lost = g_lostNow = g_true = g_chosenTrue = false;
    g_fight = {};
}

void loaded(const u8* master) {
    g_rules = g_broken = g_marks = g_run = 0;
    g_fighter = -1;
    g_lost = g_lostNow = g_ownFinds = g_bossForms = g_true = false;
    g_fight = {};
    if (bossrush::active()) return;  // (the rush's way back to the title: no game is loaded)
    read_saves();
    const u64 hash = fnv64(master, kMasterSize);
    u64 tanks = 0;
    if (const SaveRecord* r = find_save(hash)) {
        tanks = r->tanks;
        g_rules = r->rules;
        g_broken = r->broken;
        g_marks = r->marks;
        g_fighter = r->fighter;
        g_run = r->run;
        g_lost = r->lost;
        g_ownFinds = r->ownFinds;
        g_bossForms = r->bossForms;
        g_true = r->trueIronman && !r->locked();
        log_info("challenge: the loaded save (%016llX) is a challenge run: rules %s%s%s%s, switched off %s%s, marks %s",
                 static_cast<unsigned long long>(hash), text(g_rules, g_fighter).c_str(), finds_text(g_rules, g_ownFinds),
                 forms_text(g_bossForms), true_text(g_true), text(g_broken).c_str(), g_lost ? " (Ironman lost)" : "",
                 mark_text(g_marks).c_str());
        // (every way to a saved game asks save_locked before: one that does not is a mistake)
        if (r->locked()) log_warn("challenge: the run of the loaded save is over (True Ironman)");
    } else if (test_override()) {
        log_info("challenge: the loaded save (%016llX) has no record (test rules %s)",
                 static_cast<unsigned long long>(hash), text(test_rules()).c_str());
    }
    solo_shop::refresh();  // (randomizer::loaded wrote its tables before)
    solo_finds::refresh();
    tank_finds::start(tanks);
}

void boss_rush_started() {
    if (g_rules || g_broken) log_info("challenge: boss rush: no rules (the saved game's run keeps its record)");
    g_rules = g_broken = g_marks = g_run = 0;
    g_fighter = -1;
    g_lost = g_lostNow = g_ownFinds = g_bossForms = g_true = false;
    g_fight = {};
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
    if (write_saves()) log_info("challenge: %s was deleted: its record removed", place.c_str());
}

std::string text(u32 r, int fighter) {
    std::string out;
    for (int i = 0; i < kRules; ++i) {
        if (!((r >> i) & 1u)) continue;
        out += (out.empty() ? "" : " ") + std::string(kNames[i]);
        if (i == kSoloBattles && fighter >= 0 && fighter < kFighters) out += "=" + std::string(kFighterNames[fighter]);
    }
    return out.empty() ? "none" : out;
}

}  // namespace challenge
