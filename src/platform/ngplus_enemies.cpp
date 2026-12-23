// Stronger enemies in New Game+ (ngplus_enemies.h).
//
// The curves: least squares fits of value = c * level^e over the game's enemy table (b_enc.arc), regular
// enemies (63 of levels 2 to 40) and story bosses (16 of levels 8 to 63) apart. Beyond level 40 the game
// has no regular enemies, and a character gains only a fifth as much power and armor per level as before
// it, so a regular enemy's values grow at half the pace there. The bosses' curve holds up to the optional
// bosses of levels 91 to 99 and is used as it is.
#include "platform/ngplus_enemies.h"

#include "common/log.h"
#include "game/memory.h"
#include "platform/bossrush.h"
#include "platform/host.h"
#include "platform/lexicon.h"
#include "platform/new_game_plus.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <vector>

namespace ngplus_enemies {
namespace {

constexpr u32 kPartyList = 0x804A3294u;     // u8 count, then the character ids
constexpr u32 kStatusBlocks = 0x804A2CA8u;  // 212 bytes a character, +0 the level
constexpr u32 kBlockSize = 212;

constexpr int kLevelMax = 99;           // (the analyzer's and the battle info's two digits)
constexpr s32 kStatMax = 999;           // b_get_power & co. cap the stat itself there
constexpr s32 kLifeMax = 999999;        // as the difficulty (btl_difficulty_manual.cpp)
constexpr s32 kScriptedLife = 500000;   // Great Redips' first form: the battle ends by itself
constexpr s32 kCountedLife = 10;        // Botos' decoys: 3 points, each hit takes 1
constexpr int kMeltdown = 119;          // explodes after a few turns: a race against its life energy

constexpr int kRegularBelowParty = 5, kBossAboveParty = 15;
constexpr int kStoryLevel = 20;         // by cycle, a party up to this level meets what "by party level" gives
constexpr int kCycleStep[5] = {40, 55, 70, 85, 99};  // cycles 2 to 6
constexpr double kSlowFrom = 40.0;                   // regular enemies: half the pace above this level
constexpr double kMostLife = 53.4;                   // regular enemies: 1.5 times the life energy's curve

struct Curve {
    double life, base, guard;              // exponents: the value grows by (to / from)^e
    double power[2], armor[2], shield[2];  // c * level^e: the value grows by the difference
};
constexpr Curve kRegular = {1.42, 0.96, 1.26, {11.9, 0.63}, {3.7, 0.86}, {4.9, 0.74}};
constexpr Curve kBoss = {1.56, 1.24, 1.49, {6.8, 0.73}, {6.2, 0.59}, {2.2, 0.87}};

double pace(int level, bool boss) { return boss || level <= kSlowFrom ? level : kSlowFrom + (level - kSlowFrom) / 2.0; }

s32 times(s32 v, double factor, s32 max) {
    if (v <= 0) return v;
    return static_cast<s32>(std::clamp(std::floor(v * factor + 0.5), static_cast<double>(v), static_cast<double>(std::max(v, max))));
}

s32 plus(s32 v, const double (&c)[2], double from, double to) {
    const double add = c[0] * (std::pow(to, c[1]) - std::pow(from, c[1]));
    return static_cast<s32>(std::clamp(std::floor(v + add + 0.5), static_cast<double>(v), static_cast<double>(std::max(v, kStatMax))));
}

}  // namespace

const char* mode_name(int mode) {
    static const char* const names[kModes] = {"off", "cycle", "level"};
    return names[std::clamp(mode, 0, kModes - 1)];
}

bool available() { return ngplus::current_cycle() >= 2 && !bossrush::active(); }

int mode() {
    const int m = host_config().ngplusEnemies;
    return m != kOff && available() ? m : static_cast<int>(kOff);
}

int party_level() {
    const int count = std::min<int>(mem<u8>(kPartyList), 3);
    int sum = 0, n = 0;
    for (int i = 0; i < count; ++i) {
        const int id = mem<s8>(kPartyList + 1 + static_cast<u32>(i));
        if (id < 0 || id >= 7) continue;
        sum += std::clamp<int>(mem<s32>(kStatusBlocks + kBlockSize * static_cast<u32>(id)), 1, kLevelMax);
        ++n;
    }
    return n ? (sum + n / 2) / n : 1;
}

int target_level(int mode, int level, bool boss, int cycle, int party) {
    int to = level;
    // (the original's bosses are 3 levels above X at level 5 and about 15 above a party of the later chapters)
    const int near_party = boss ? party + std::min(party / 3, kBossAboveParty) : party - kRegularBelowParty;
    if (mode == kLevel) {
        to = near_party;
    } else if (mode == kCycle && cycle >= 2) {
        const double step = kCycleStep[std::min(cycle, 6) - 2];
        to = static_cast<int>(std::floor(std::sqrt(level * level + step * step) + 0.5));
        to = std::max(to, static_cast<int>(step) + (boss ? kBossAboveParty : 0));  // (an early boss stays a boss)
        to = std::min(to, near_party + std::max(0, party - kStoryLevel) / 2);      // (only a weak party meets this)
    }
    return std::max(level, std::min(to, kLevelMax));
}

Stats grow(int id, const Stats& own, bool boss, int from, int to) {
    Stats s = own;
    if (from < 1 || to <= from) return s;
    const Curve& c = boss ? kBoss : kRegular;
    const double a = pace(from, boss), b = pace(to, boss), ratio = b / a;
    s.level = std::max(own.level, std::min(own.level + to - from, kLevelMax));
    s.power = plus(own.power, c.power, a, b);
    s.armor = plus(own.armor, c.armor, a, b);
    s.shield = plus(own.shield, c.shield, a, b);
    s.base = times(own.base, std::pow(ratio, c.base), kStatMax);
    if (own.life <= kCountedLife || own.life >= kScriptedLife || id == kMeltdown) return s;
    double life = std::pow(ratio, c.life);
    // (over many levels an early enemy with far more life energy than others of its level would leave them all behind)
    if (!boss) life = std::clamp(kMostLife * std::pow(pace(s.level, false), c.life) / own.life, 1.0, life);
    s.life = times(own.life, life, kLifeMax);
    s.guard = times(own.guard, std::pow(ratio, c.guard), kLifeMax);
    s.exp = times(own.exp, life, kLifeMax);
    s.zenny = times(own.zenny, life, 0xFFFF);  // (b_enemy_bonus's cap for one enemy)
    return s;
}

Stats raised(int id, const Stats& own, bool boss) {
    const int m = mode();
    if (m == kOff) return own;
    return grow(id, own, boss, own.level, target_level(m, own.level, boss, ngplus::current_cycle(), party_level()));
}

void write_table(const char* path) {
    std::FILE* f = std::fopen(path, "wb");
    if (!f) {
        log_error("test: %s cannot be written", path);
        return;
    }
    int enemies = 0, rows = 0, faults = 0;
    const auto fault = [&](int id, const char* what, int mode, int at) {
        ++faults;
        std::fprintf(f, "FAULT enemy %d: %s (%s %d)\n", id, what, mode_name(mode), at);
        log_error("test: ngplus_enemies: enemy %d: %s (%s %d)", id, what, mode_name(mode), at);
    };
    // every value of `b` at least as high as in `a`
    const auto below = [](const Stats& b, const Stats& a) {
        return b.level < a.level || b.exp < a.exp || b.life < a.life || b.power < a.power || b.armor < a.armor ||
               b.shield < a.shield || b.base < a.base || b.guard < a.guard || b.zenny < a.zenny;
    };
    for (int id = 0; id < lexicon::enemy_count(); ++id) {
        Stats own;
        bool boss = false;
        if (!lexicon::fight_values(id, own, boss)) continue;
        ++enemies;
        const auto line = [&](const char* what, const Stats& s) {
            std::fprintf(f, "%3d %-8s L%2d life %6d power %3d armor %3d shield %3d base %3d guard %6d exp %6d zenny %5d\n",
                         id, what, s.level, s.life, s.power, s.armor, s.shield, s.base, s.guard, s.exp, s.zenny);
            ++rows;
        };
        line(boss ? "own boss" : "own", own);
        const auto check = [&](int mode, int cycle, int party, Stats& last) {
            const int to = target_level(mode, own.level, boss, cycle, party);
            const Stats s = grow(id, own, boss, own.level, to);
            const int at = mode == kLevel ? party : cycle;
            if (below(s, own)) fault(id, "below the original", mode, at);
            if (below(s, last)) fault(id, "not monotone", mode, at);
            if (s.level > kLevelMax || s.life > std::max(own.life, kLifeMax) || s.power > kStatMax || s.armor > kStatMax ||
                s.shield > kStatMax || s.base > std::max(own.base, kStatMax) || s.zenny > 0xFFFF || s.exp > kLifeMax)
                fault(id, "beyond the limits", mode, at);
            last = s;
            return s;
        };
        Stats last = own;
        for (int party = 1; party <= kLevelMax; ++party) {
            const Stats s = check(kLevel, 2, party, last);
            if (party % 10 == 0 || party == kLevelMax) {
                char name[16];
                std::snprintf(name, sizeof(name), "party %d", party);
                line(name, s);
            }
        }
        for (const int party : {1, 20, 40, 60, kLevelMax}) {
            last = own;
            for (int cycle = 2; cycle <= 7; ++cycle) {
                const Stats s = check(kCycle, cycle, party, last);
                if (cycle == 7 || (party != kLevelMax && party != 60)) continue;
                char name[24];
                std::snprintf(name, sizeof(name), party == kLevelMax ? "cycle %d" : "c%d p%d", cycle, party);
                line(name, s);
            }
        }
    }
    // the order of the enemies of a class stays: a higher level is never raised to a lower one
    for (int boss = 0; boss < 2; ++boss)
        for (int m = kCycle; m <= kLevel; ++m)
            for (int party = 1; party <= kLevelMax; ++party)
                for (int cycle = 2; cycle <= 6; ++cycle)
                    for (int level = 1, last = 0; level <= kLevelMax; ++level) {
                        const int to = target_level(m, level, boss != 0, cycle, party);
                        if (to < last || to < level) fault(-level, "the order of the levels changes", m, party);
                        last = to;
                    }
    std::fprintf(f, "%d enemies, %d rows, %d faults\n", enemies, rows, faults);
    std::fclose(f);
    log_info("test: ngplus_enemies: %d enemies, %d rows in %s, %d faults", enemies, rows, path, faults);
}

}  // namespace ngplus_enemies
