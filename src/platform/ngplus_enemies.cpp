// Stronger enemies in New Game+ (ngplus_enemies.h).
//
// The curves: least squares fits of value = c * level^e over the game's enemy table (b_enc.arc), regular
// enemies (63 of levels 2 to 40) and story bosses (16 of levels 8 to 63) apart. Beyond level 40 the game
// has no regular enemies, and a character gains only a fifth as much power and armor per level as before
// it, so a regular enemy's values grow at half the pace there, up to level 150 as well: at the full pace
// above 99 a party of level 150 needs about twice the actions and loses no more life energy. The bosses'
// curve holds up to the optional bosses of levels 91 to 99 and is used as it is up to there. Above 99 the life
// energy of all enemies (and the damage that interrupts them) slows down to a quarter of the pace: a party's hits
// gain a third from level 99 to 150, the curves would give a boss 1.9 times the life energy, a regular enemy 1.6.
#include "platform/ngplus_enemies.h"

#include "common/log.h"
#include "game/memory.h"
#include "platform/bossrush.h"
#include "platform/challenge.h"
#include "platform/game_state.h"
#include "platform/host.h"
#include "platform/level_limit.h"
#include "platform/lexicon.h"
#include "platform/new_game_plus.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <iterator>
#include <vector>

namespace ngplus_enemies {
namespace {

constexpr u32 kPartyList = 0x804A3294u;     // u8 count, then the character ids
constexpr u32 kStatusBlocks = 0x804A2CA8u;  // 212 bytes a character, +0 the level
constexpr u32 kBlockSize = 212;

constexpr s32 kStatMax = 999;           // b_get_power & co. cap the stat itself there
constexpr u32 kLimit99Sum = 0xAFE53288u;  // --test-ngplus-enemies: every value at the limit of 99, without the floor
constexpr s32 kLifeMax = 999999;        // as the difficulty (btl_difficulty_manual.cpp)
constexpr s32 kScriptedLife = 500000;   // Great Redips' first form: the battle ends by itself
constexpr s32 kCountedLife = 10;        // Botos' decoys: 3 points, each hit takes 1
constexpr int kMeltdown = 119;          // explodes after a few turns: a race against its life energy

constexpr int kRegularBelowParty = 5, kBossAboveParty = 15;
constexpr int kStoryLevel = 20;         // by cycle, a party up to this level meets what "by party level" gives
constexpr int kCycleStep[] = {40, 55, 70, 85, 99, 115, 130, 150};  // cycles 2 to 9, at most the limit
// ... and no enemy is raised to less than so many levels below the party's, however high that is (the floor)
constexpr int kRegularFloor = 25, kBossFloor = 10;
constexpr double kSlowFrom = 40.0;                   // regular enemies: half the pace above this level
constexpr double kMostLife = 53.4;                   // regular enemies: 1.5 times the life energy's curve
// With the level limit at 150:
constexpr int kCycleAboveNear = 5;                   // by cycle, a regular enemy is at most at the party's level
// EXP: the exponent of the game's own enemies, a quarter of it above the level
constexpr double kExpGrowth = 2.10, kExpSlowFrom = 75.0;
constexpr double kExpMore = 0.75;                    // ... so much on top
constexpr int kExpMoreAt = 20;                       // ... from so many levels on (less below)
constexpr double kExpFew[3] = {0.5, 2.0 / 3.0, 1.0};  // one, two, three fighters: they share it among fewer

struct Curve {
    double life, base, guard;              // exponents: the value grows by (to / from)^e
    double power[2], armor[2], shield[2];  // c * level^e: the value grows by the difference
};
constexpr Curve kRegular = {1.42, 0.96, 1.26, {11.9, 0.63}, {3.7, 0.86}, {4.9, 0.74}};
constexpr Curve kBoss = {1.56, 1.24, 1.49, {6.8, 0.73}, {6.2, 0.59}, {2.2, 0.87}};

double pace(int level, bool boss) { return boss || level <= kSlowFrom ? level : kSlowFrom + (level - kSlowFrom) / 2.0; }

// ... for the life energy and the damage that interrupts.
double tough_pace(int level, bool boss) {
    const int fast = std::min<int>(level, level_limit::kOriginal);
    return pace(fast, boss) + (level - fast) / 4.0;
}

// By how much the EXP of an enemy grows from one level to another, with the level limit at 150.
double exp_factor(int from, int to, int fighters) {
    const auto worth = [](double l) {
        return l <= kExpSlowFrom ? std::pow(l, kExpGrowth)
                                 : std::pow(kExpSlowFrom, kExpGrowth) * std::pow(l / kExpSlowFrom, kExpGrowth / 4.0);
    };
    return worth(to) / worth(from) * (1.0 + kExpMore * std::min(to - from, kExpMoreAt) / kExpMoreAt) *
           kExpFew[std::clamp(fighters, 1, 3) - 1];
}

s32 times(s32 v, double factor, s32 max) {
    if (v <= 0) return v;
    return static_cast<s32>(std::clamp(std::floor(v * factor + 0.5), static_cast<double>(v), static_cast<double>(std::max(v, max))));
}

s32 plus(s32 v, const double (&c)[2], double from, double to) {
    const double add = c[0] * (std::pow(to, c[1]) - std::pow(from, c[1]));
    return static_cast<s32>(std::clamp(std::floor(v + add + 0.5), static_cast<double>(v), static_cast<double>(std::max(v, kStatMax))));
}

int floor_level(bool boss, int party) { return party - (boss ? kBossFloor : kRegularFloor); }

// The groups are made for three: fewer meet them raised by two thirds or by half of the levels.
int for_fighters(int level, int to, int fighters) {
    return fighters < 3 ? level + (to - level) * (fighters == 2 ? 4 : 3) / 6 : to;
}

// target_level; without `floor`, "by cycle" is the rule of the first version (the self-test compares both).
int raised_level(int mode, int level, bool boss, const Game& g, bool floor) {
    int to = level;
    // (the original's bosses are 3 levels above X at level 5 and about 15 above a party of the later chapters)
    const int near_party = boss ? g.party + std::min(g.party / 3, kBossAboveParty) : g.party - kRegularBelowParty;
    if (mode == kLevel) {
        to = near_party;
    } else if (mode == kCycle && g.cycle >= 2) {
        const double step = kCycleStep[std::min<size_t>(g.cycle - 2, std::size(kCycleStep) - 1)];
        to = static_cast<int>(std::floor(std::sqrt(level * level + step * step) + 0.5));
        to = std::max(to, static_cast<int>(step) + (boss ? kBossAboveParty : 0));      // (an early boss stays a boss)
        int above = std::max(0, g.party - kStoryLevel) / 2;                            // (only a weak party meets this)
        if (!boss && g.limit > level_limit::kOriginal) above = std::min(above, kCycleAboveNear);
        to = std::min(to, near_party + above);
        if (floor) {                                                                   // (only a strong party meets this)
            const int least = std::max(level, floor_level(boss, g.party));
            // (at the limit of 99 the floor alone is relieved, never below the values of the first version)
            to = std::max(to, g.limit > level_limit::kOriginal ? least : for_fighters(level, least, g.fighters));
        }
    }
    to = std::max(level, std::min(to, g.limit));
    return g.limit > level_limit::kOriginal ? for_fighters(level, to, g.fighters) : to;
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

Game game() {
    Game g;
    g.cycle = ngplus::current_cycle();
    g.limit = level_limit::now();
    int ids[3] = {}, count = 0;
    for (int i = 0; i < std::min<int>(mem<u8>(kPartyList), 3); ++i)
        if (const int id = mem<s8>(kPartyList + 1 + static_cast<u32>(i)); id >= 0 && id < 7) ids[count++] = id;
    if (game_state::battle() == game_state::Battle::None) {
        // (the lexicon: party_options cuts the list to those who fight only when a battle is built)
        if (const int chosen = challenge::solo_fighter(); chosen >= 0 && chosen < 7) ids[0] = chosen, count = 1;
        count = std::min(count, challenge::battle_fighters());
    }
    int sum = 0;
    for (int i = 0; i < count; ++i)
        sum += std::clamp<int>(mem<s32>(kStatusBlocks + kBlockSize * static_cast<u32>(ids[i])), 1, g.limit);
    g.party = count ? (sum + count / 2) / count : 1;
    g.fighters = std::max(count, 1);
    return g;
}

int target_level(int mode, int level, bool boss, const Game& g) { return raised_level(mode, level, boss, g, true); }

Stats grow(int id, const Stats& own, bool boss, int from, int to, const Game& g) {
    Stats s = own;
    if (from < 1 || to <= from) return s;
    const Curve& c = boss ? kBoss : kRegular;
    const double a = pace(from, boss), b = pace(to, boss), ratio = b / a;
    s.level = std::max(own.level, std::min(own.level + to - from, g.limit));
    s.power = plus(own.power, c.power, a, b);
    s.armor = plus(own.armor, c.armor, a, b);
    s.shield = plus(own.shield, c.shield, a, b);
    s.base = times(own.base, std::pow(ratio, c.base), kStatMax);
    if (own.life <= kCountedLife || own.life >= kScriptedLife || id == kMeltdown) return s;
    const double tough = tough_pace(to, boss) / tough_pace(from, boss);
    double life = std::pow(tough, c.life);
    // (over many levels an early enemy with far more life energy than others of its level would leave them all behind)
    if (!boss) life = std::clamp(kMostLife * std::pow(tough_pace(s.level, false), c.life) / own.life, 1.0, life);
    s.life = times(own.life, life, kLifeMax);
    s.guard = times(own.guard, std::pow(tough, c.guard), kLifeMax);
    s.exp = times(own.exp, g.limit > level_limit::kOriginal ? exp_factor(from, to, g.fighters) : life,
                  131070);                    // (b_enemy_bonus's caps for one enemy, here and for the zenny)
    s.zenny = times(own.zenny, life, 0xFFFF);
    return s;
}

Stats raised(int id, const Stats& own, bool boss) {
    const int m = mode();
    if (m == kOff) return own;
    const Game g = game();
    return grow(id, own, boss, own.level, target_level(m, own.level, boss, g), g);
}

void write_table(const char* path) {
    std::FILE* f = std::fopen(path, "wb");
    if (!f) {
        log_error("test: %s cannot be written", path);
        return;
    }
    int enemies = 0, rows = 0, faults = 0;
    const auto fault = [&](int id, const char* what, int mode, const Game& g) {
        ++faults;
        std::fprintf(f, "FAULT enemy %d: %s (%s, cycle %d, party level %d, %d fighters, limit %d)\n", id, what, mode_name(mode), g.cycle,
                     g.party, g.fighters, g.limit);
        log_error("test: ngplus_enemies: enemy %d: %s (%s, cycle %d, party level %d, %d fighters, limit %d)", id, what, mode_name(mode),
                  g.cycle, g.party, g.fighters, g.limit);
    };
    // every value of `b` at least as high as in `a`
    const auto below = [](const Stats& b, const Stats& a) {
        return b.level < a.level || b.exp < a.exp || b.life < a.life || b.power < a.power || b.armor < a.armor ||
               b.shield < a.shield || b.base < a.base || b.guard < a.guard || b.zenny < a.zenny;
    };
    constexpr int kCycles = 10;  // (one past the last step)
    u32 sum = 0x811C9DC5u;       // FNV-1a of every value at the limit of 99, without the floor of "by cycle"
    for (const int limit : {level_limit::kOriginal, level_limit::kRaised}) {
        std::fprintf(f, "Level limit %d\n", limit);
        for (int id = 0; id < lexicon::enemy_count(); ++id) {
            Stats own;
            bool boss = false;
            if (!lexicon::fight_values(id, own, boss)) continue;
            enemies += limit == level_limit::kOriginal;
            const auto line = [&](const char* what, const Stats& s) {
                std::fprintf(f, "%3d %-10s L%3d life %6d power %3d armor %3d shield %3d base %3d guard %6d exp %6d zenny %5d\n",
                             id, what, s.level, s.life, s.power, s.armor, s.shield, s.base, s.guard, s.exp, s.zenny);
                ++rows;
            };
            line(boss ? "own boss" : "own", own);
            const auto value = [&](int mode, const Game& g) {
                return grow(id, own, boss, own.level, target_level(mode, own.level, boss, g), g);
            };
            // against the original's, `last` (one level or cycle less) and the same with three fighters
            const auto check = [&](int mode, const Game& g, Stats& last) {
                const Stats s = value(mode, g);
                if (below(s, own)) fault(id, "below the original", mode, g);
                if (below(s, last)) fault(id, "not monotone", mode, g);
                if (s.level > std::max(own.level, limit) || s.life > std::max(own.life, kLifeMax) || s.power > kStatMax || s.armor > kStatMax ||
                    s.shield > kStatMax || s.base > std::max(own.base, kStatMax) || s.zenny > 0xFFFF || s.exp > kLifeMax)
                    fault(id, "beyond the limits", mode, g);
                if (g.fighters < 3 && below(value(mode, {g.cycle, g.party, g.fighters + 1, limit}), s))
                    fault(id, "stronger against fewer", mode, g);
                last = s;
                return s;
            };
            for (int fighters = 3; fighters >= 1; --fighters) {
                Stats last = own;
                for (int party = 1; party <= limit; ++party) {
                    const Stats s = check(kLevel, {2, party, fighters, limit}, last);
                    if ((party % 10 && party != limit) || (fighters < 3 && (limit == level_limit::kOriginal || party % 50))) continue;
                    char name[24];
                    std::snprintf(name, sizeof(name), fighters < 3 ? "p%d f%d" : "party %d", party, fighters);
                    line(name, s);
                }
                Stats weaker[kCycles + 1];  // (by cycle: the same with one party level less)
                std::fill(std::begin(weaker), std::end(weaker), own);
                for (int party = 1; party <= limit; ++party) {
                    last = own;
                    for (int cycle = 2; cycle <= kCycles; ++cycle) {
                        const Stats s = check(kCycle, {cycle, party, fighters, limit}, last);
                        if (below(s, weaker[cycle])) fault(id, "not monotone in the party's level", kCycle, {cycle, party, fighters, limit});
                        weaker[cycle] = s;
                        if (fighters < 3 || cycle == kCycles || (party != limit && party != 60 && party != 85)) continue;
                        char name[24];
                        std::snprintf(name, sizeof(name), party == limit ? "cycle %d" : "c%d p%d", cycle, party);
                        line(name, s);
                    }
                }
            }
            if (limit > level_limit::kOriginal) continue;
            const auto add = [&](const Stats& s) {
                for (const s32 v : {s.level, s.exp, s.life, s.power, s.armor, s.shield, s.base, s.guard, s.zenny})
                    for (int b = 0; b < 32; b += 8) sum = (sum ^ ((static_cast<u32>(v) >> b) & 0xFF)) * 0x01000193u;
            };
            const auto first = [&](int mode, const Game& g) {
                return grow(id, own, boss, own.level, raised_level(mode, own.level, boss, g, false), g);
            };
            for (int party = 1; party <= limit; ++party) {
                add(first(kLevel, {2, party, 3, limit}));
                for (int cycle = 2; cycle <= 8; ++cycle) add(first(kCycle, {cycle, party, 3, limit}));
                // Without the party-based minimum, the original limit ignores the number of fighters.
                for (int m = kCycle; m <= kLevel; ++m)
                    for (int cycle = 2; cycle <= 8; ++cycle)
                        if (const Stats few = first(m, {cycle, party, 1, limit}), all = first(m, {cycle, party, 3, limit}); below(few, all))
                            fault(id, "fewer fighters count at the limit of 99", m, {cycle, party, 1, limit});
            }
        }
    }
    if (sum != kLimit99Sum) {
        ++faults;
        std::fprintf(f, "FAULT the values at the limit of 99 are not those of the first version: %08X\n", sum);
        log_error("test: ngplus_enemies: the values at the limit of 99 are not those of the first version: %08X", sum);
    }
    // the floor of "by cycle": where it does not reach (always by the party's level, and up to party level 60) every
    // level is the one without it, whose values the sum above holds. Where it does, it is the level aimed at, one more
    // for each level of the party, and never above "by party level"
    for (const int limit : {level_limit::kOriginal, level_limit::kRaised})
        for (int boss = 0; boss < 2; ++boss)
            for (int fighters = 1; fighters <= 3; ++fighters)
                for (int party = 1; party <= limit; ++party)
                    for (int cycle = 2; cycle <= kCycles; ++cycle)
                        for (int level = 1; level <= level_limit::kOriginal; ++level) {
                            const Game g{cycle, party, fighters, limit}, all{cycle, party, 3, limit}, less{cycle, party - 1, fighters, limit};
                            const int by_level = target_level(kLevel, level, boss != 0, g), to = target_level(kCycle, level, boss != 0, g);
                            if (by_level != raised_level(kLevel, level, boss != 0, g, false)) fault(-level, "the floor counts by party level", kLevel, g);
                            const int without = raised_level(kCycle, level, boss != 0, all, false), floor = floor_level(boss != 0, party);
                            if (party <= 60 || floor <= without) {
                                if (to != raised_level(kCycle, level, boss != 0, g, false)) fault(-level, "the floor counts where it does not reach", kCycle, g);
                                continue;
                            }
                            if (target_level(kCycle, level, boss != 0, all) != floor) fault(-level, "not at the floor", kCycle, g);
                            if (to > by_level) fault(-level, "the floor is above \"by party level\"", kCycle, g);
                            const int baseline = raised_level(kCycle, level, boss != 0, g, false);
                            const int increase = floor - level;
                            const int minimum = level + (fighters == 1 ? increase / 2 : fighters == 2 ? increase * 2 / 3 : increase);
                            if (to != std::max(baseline, minimum)) fault(-level, "wrong floor for party size", kCycle, g);
                            if (const int step = to - target_level(kCycle, level, boss != 0, less); step < 0 || step > 1)
                                fault(-level, "the floor jumps with the party's level", kCycle, g);
                        }
    // the order of the enemies of a class stays: a higher level is never raised to a lower one
    for (const int limit : {level_limit::kOriginal, level_limit::kRaised})
        for (int boss = 0; boss < 2; ++boss)
            for (int m = kCycle; m <= kLevel; ++m)
                for (int fighters = 1; fighters <= 3; ++fighters)
                    for (int party = 1; party <= limit; ++party)
                        for (int cycle = 2; cycle <= kCycles; ++cycle)
                            for (int level = 1, last = 0; level <= level_limit::kOriginal; ++level) {
                                const Game g{cycle, party, fighters, limit};
                                const int to = target_level(m, level, boss != 0, g);
                                if (to < last || to < level) fault(-level, "the order of the levels changes", m, g);
                                last = to;
                            }
    std::fprintf(f, "%d enemies, %d rows, %d faults\n", enemies, rows, faults);
    std::fclose(f);
    log_info("test: ngplus_enemies: %d enemies, %d rows in %s, %d faults", enemies, rows, path, faults);
}

}  // namespace ngplus_enemies
