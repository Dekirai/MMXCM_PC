// The randomizer's story bosses (story_bosses.h): the bosses, the rule and the battles' records.
//
// An event battle is one 120-byte record of main.dol (the table of pointers at 0x803242E8):
//   +0 s16 song                                   boss    +48 3 x s8 lineup                      place
//   +6 s16 the stream before the fight (a voice)  boss    +52 s8 how many events are looked at   boss
//   +16 s8 enemies, +17 s8 the boss's slot        boss    +54 s16 first camera                   place
//   +18 s16 flags (1 no escape, 2 no Final        place   +60 the arena's name                   place
//       Strike)
//   +20 4 x s16 the enemies                       boss    +64 event 0, the party fell            place
//   +28 4 x s16 held at 1 life energy until the   boss    +92 event 1, the victory: where the    place
//       last blow is shown                                    story goes on
//   +36 4 x s16 the enemies to load               boss          ... and how the boss leaves      boss
// An event is 28 bytes: {who, what, value, 0, action, next g_gameMode, next g_gameMode2}.
#include "platform/story_bosses.h"

#include "common/dol.h"
#include "common/log.h"
#include "game/battle/battle.h"
#include "game/game.h"
#include "game/mdlware.h"
#include "game/memory.h"
#include "platform/discord_presence.h"

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstring>
#include <iterator>
#include <vector>

namespace story_bosses {

const Order kOriginal = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14};

namespace {

constexpr u32 kTable = 0x803242E8u;
constexpr size_t kRecordSize = 120;
constexpr size_t kSong = 0, kVoice = 6, kCount = 16, kFlags = 18, kEnemies = 20, kEnemiesEnd = 44, kLineup = 48, kLooked = 52,
                 kArena = 60, kDefeat = 64, kVictory = 92, kEventSize = 28;
constexpr size_t kAction = 19;              // an event's action (the low byte of its word +16)
constexpr u8 kLeaveAtOnce = 1;              // actions: no results screen (the original bosses of the places 3 and 74) ...
constexpr u8 kLeaveSecond = 5;              // ... the boss leaves by the second of his exits, then the results

constexpr u32 kBattleWork = 0x805ABDF8u;    // the battle work: units of 43896 bytes, 3..6 the enemies
constexpr u32 kUnitSize = 43896u, kUnits = 7;
constexpr u32 kBattleId = 614544u;          // ... the running battle (kEventBattle | its number), and its record
constexpr u32 kBattleRecord = 614548u;
constexpr u32 kEventBattle = 0x10000000u;

constexpr u32 kParty = 0x804A3294u;         // u8 number of members, then their ids
constexpr u32 kForms = 0x804A3280u;         // u16 Axl's forms (a bit each)
constexpr u32 kNewForms = 0x804A328Eu;      // u16 the ones the next results screen gives him
constexpr int kAxl = 6, kAxlJoined = 932;   // (the story's flag right before pl_add(6), chapter 5)

// A story boss at his own place.
struct Boss {
    int battle;
    int second;        // the battle it turns into within the same fight (0: none)
    int forms[2];      // the enemies he is, one after the other (0: none)
    int life;          // the life energy Mega Man X usually has there (Zero, the first of the lineup, at 73)
    int chapter;
    const char* note;  // two fights against the same character
};
constexpr Boss kBosses[kPlaces] = {
    {2, 0, {21, 0}, 861, 1, ""},                    // Hippopressor
    {3, 0, {60, 0}, 1009, 2, ""},                   // Spider
    {10, 0, {22, 0}, 1348, 2, ""},                  // Wild Jango
    {16, 0, {23, 0}, 1705, 3, ""},                  // Silver Horn
    {20, 21, {24, 25}, 2117, 4, ""},                // Dr. Psyche, Mad Nautilus
    {68, 0, {26, 0}, 2635, 5, ""},                  // Mach Jentra
    {74, 0, {27, 0}, 2976, 6, " (first fight)"},    // Shadow
    {73, 0, {66, 0}, 3664, 6, " (second fight)"},   // Shadow
    {78, 0, {28, 0}, 3253, 6, ""},                  // Incentas
    {81, 0, {31, 0}, 3564, 7, ""},                  // Botos
    {87, 0, {32, 0}, 3815, 8, ""},                  // Ferham
    {88, 0, {33, 0}, 3970, 9, " (first fight)"},    // Scarface
    {95, 0, {18, 0}, 4109, 9, " (second fight)"},   // Scarface
    {96, 0, {34, 36}, 4164, 9, ""},                 // Epsilon, Eject Epsilon
    {97, 0, {35, 0}, 4297, 10, ""},                 // Redips
};
constexpr int kSpider = 60, kEpsilon = 34;
constexpr int kSecondRecord = kPlaces;      // (of the copies below: battle 21)

// What a boss from elsewhere pays at the places whose original fight ends without results and pays nothing: between the
// fights before and after it in the story (2 and 10: 200 and 1,000 EXP, 250 and 500 zenny, 60 and 200 Force Metal Energy;
// 68 and 73: 10,000 and 9,000, 12,000 and 8,000, 800 and 600). No drops. Not part of a code: a game keeps its bosses.
struct Pay {
    int battle;
    s32 exp, zenny, metal;
};
constexpr Pay kPays[] = {{3, 500, 400, 120}, {74, 10000, 10000, 700}};

// ---- the rule, by event battles. Four places have a list: 3, 2 and 10 are the first fights of a game, against one or
// two fighters of a low level, and only take bosses whose fight there was measured to cost about what the original one
// does; 73 was measured with Zero alone (he comes first there, the party fills the other two places), so nobody who absorbs
// an element, and nobody whose fight takes several times as long. The first number is the place; they are drawn in this order.
constexpr int kLists[4][7] = {{3, 10, 16, 74, 87, 0, 0}, {2, 3, 10, 16, 20, 74, 88}, {10, 3, 16, 20, 74, 0, 0}, {73, 2, 3, 87, 0, 0, 0}};
// {place, boss} that never happen: the other fight of the same character (it would look like no change), and pairs that
// were measured to cost far more than the fight they replace.
constexpr int kNever[][2] = {{74, 73}, {88, 95}, {95, 88}, {20, 87}, {74, 87}};
// Epsilon only fights at the places of the chapters 8 and 9, and with two fifths of their life energy: his Metacrush leaves
// 1 life energy whatever his values are, and his second form heals itself by up to half of its own every few turns.
constexpr int kEpsilonFrom = 8, kEpsilonTo = 9;
constexpr int kEpsilonLife = 40;  // (percent)

int index_of(int battle) {
    for (int i = 0; i < kPlaces; ++i)
        if (kBosses[i].battle == battle) return i;
    return -1;
}

bool may(int place, int boss) {
    if (place == boss) return false;
    const int p = kBosses[place].battle, b = kBosses[boss].battle;
    for (const auto& list : kLists)
        if (list[0] == p) return std::find(list + 1, std::end(list), b) != std::end(list);
    const int chapter = kBosses[place].chapter;
    if (kBosses[boss].forms[0] == kEpsilon && (chapter < kEpsilonFrom || chapter > kEpsilonTo)) return false;
    return std::none_of(std::begin(kNever), std::end(kNever), [&](const auto& n) { return n[0] == p && n[1] == b; });
}

// ---- the gentler rule (kSimilar): per place the bosses whose fight there was measured to be about as hard as the
// original one or easier, and with how much of the place's life energy in percent (docs/ARCHITECTURE.md has the limits
// and the numbers). Nobody is at his own place, but Epsilon and Redips always are. Nothing here may change: the codes are
// shared.
struct Fit {
    int boss, life;
};
constexpr Fit kFits[kPlaces][11] = {
    {{3, 100}, {10, 100}, {16, 65}, {74, 80}, {88, 70}},  // 2
    {{10, 55}, {16, 40}, {74, 45}},  // 3
    {{3, 100}, {16, 60}, {20, 35}},  // 10
    {{2, 50}, {3, 100}, {10, 85}, {20, 50}, {74, 100}, {73, 100}, {78, 85}},  // 16
    {{2, 100}, {3, 100}, {10, 100}, {78, 100}, {88, 70}, {95, 60}},  // 20
    {{2, 100}, {10, 100}, {16, 100}, {20, 60}, {74, 100}, {73, 100}, {78, 100}, {81, 50},  // 68
     {87, 100}, {88, 45}, {95, 45}},
    {{2, 40}, {3, 100}, {10, 100}, {68, 40}, {78, 60}},  // 74
    {{2, 50}, {3, 100}},  // 73
    {{2, 60}, {3, 100}, {20, 55}, {74, 100}, {87, 70}, {88, 45}, {95, 45}},  // 78
    {{2, 100}, {3, 100}, {10, 100}, {20, 85}, {68, 55}, {74, 75}, {73, 75}, {87, 100}, {88, 75}, {95, 75}},  // 81
    {{2, 40}, {3, 55}, {10, 55}, {16, 45}, {74, 60}, {78, 70}},  // 87
    {{3, 100}, {16, 100}, {68, 60}, {74, 100}, {73, 100}, {78, 100}, {81, 50}, {87, 100}},  // 88
    {{2, 100}, {16, 100}, {20, 70}, {68, 60}, {74, 100}, {73, 100}, {81, 55}, {87, 100}},  // 95
    {{96, 100}},  // 96
    {{97, 100}},  // 97
};

const Fit* fit(int place, int boss) {
    const int b = kBosses[boss].battle;
    for (const Fit& f : kFits[place])
        if (f.boss == b) return &f;
    return nullptr;
}

// ways[bosses]: in how many ways the places after the first ones, which have the bosses of the bit mask `bosses`, can
// get the rest of them.
const std::vector<u64>& ways() {
    static const std::vector<u64> table = [] {
        std::vector<u64> w(size_t{1} << kPlaces);
        w.back() = 1;
        for (size_t mask = w.size() - 1; mask-- > 0;) {
            const int place = std::popcount(mask);
            for (int b = 0; b < kPlaces; ++b)
                if (!(mask >> b & 1) && fit(place, b)) w[mask] += w[mask | size_t{1} << b];
        }
        return w;
    }();
    return table;
}

// ---- the records
using Record = std::array<u8, kRecordSize>;
using Records = std::array<Record, kPlaces + 1>;
Records g_disc;
Order g_order = kOriginal;
Rule g_rule = Rule::kShuffled;
bool g_shuffled = false;                    // (the records in memory are not the disc's)
double g_amounts[kUnits];                   // per unit: the factor of its sub weapon attacks

u32 record(int i) { return mem<u32>(kTable + 4u * static_cast<u32>(i == kSecondRecord ? 21 : kBosses[i].battle)); }

Records records_of(const Order& order) {
    Records r = g_disc;
    for (size_t p = 0; p < order.size(); ++p) {
        const size_t b = order[p];
        if (b == p) continue;
        const Boss &place = kBosses[p], &boss = kBosses[b];
        const Record &from = g_disc[b], &last = g_disc[place.second ? kSecondRecord : p];
        const auto copy = [&](size_t at, size_t n) { std::memcpy(&r[p][at], &from[at], n); };
        copy(kSong, 2);
        copy(kVoice, 2);
        copy(kCount, 2);
        copy(kEnemies, kEnemiesEnd - kEnemies);
        copy(kLooked, 1);
        // The victory after the last form. The boss's own exit: Wild Jango, Silver Horn and Mad Nautilus have none for the
        // action of most other places, and the game would crash. With the results, also where the original fight has none (3
        // and 74): the story goes on after them just as well (kPays).
        std::array<u8, kEventSize> victory;
        std::memcpy(victory.data(), &last[kVictory], kEventSize);
        const u8 own = g_disc[boss.second ? kSecondRecord : b][kVictory + kAction];
        victory[kAction] = own == kLeaveAtOnce ? kLeaveSecond : own;
        if (!boss.second) {
            std::memcpy(&r[p][kVictory], victory.data(), kEventSize);
            continue;
        }
        std::memcpy(&r[p][kVictory], &from[kVictory], kEventSize);  // (his change into the second battle)
        Record& second = r[kSecondRecord];
        std::memcpy(&second[kFlags], &g_disc[p][kFlags], 2);
        std::memcpy(&second[kArena], &g_disc[p][kArena], 4);
        std::memcpy(&second[kDefeat], &last[kDefeat], kEventSize);
        std::memcpy(&second[kVictory], victory.data(), kEventSize);
    }
    return r;
}

// ---- the values
u32 battle_work() { return static_cast<u32>(G<s32>(kBattleWork)); }
u32 unit_of(int i) { return battle_work() + kUnitSize * static_cast<u32>(i); }

// The place of event battle `battle` when another boss than the original one fights there, else -1.
int place_of_another(int battle) {
    for (int p = 0; g_shuffled && p < kPlaces; ++p) {
        const int second = kBosses[g_order[static_cast<size_t>(p)]].second;
        if (kBosses[p].battle == battle || (second && second == battle))
            return g_order[static_cast<size_t>(p)] == p ? -1 : p;
    }
    return -1;
}

int place_now() {  // (of the running battle)
    const u32 id = battle_work() ? mem<u32>(battle_work() + kBattleId) : 0;
    return id & kEventBattle ? place_of_another(static_cast<int>(id & ~kEventBattle)) : -1;
}

struct Values {
    s32 level, exp, life, power, armor, shield, speed;
    s32 base;     // the base damage of the attacks
    s32 guard;    // the damage in one turn that interrupts it
    s32 zenny, metal;
    s32 loot[8];  // the chances of two drops and two steals, then their items
};

Values values_of(int enemy) {
    const u32 e = static_cast<u32>(reinterpret_cast<std::uintptr_t>(get_enemy_dat(enemy)));
    Values v{mem<s32>(e),      mem<s32>(e + 8),  mem<s32>(e + 20), mem<s32>(e + 32),  mem<s32>(e + 36),  mem<s32>(e + 40),
             mem<s32>(e + 44), mem<s32>(e + 68), mem<s32>(e + 88), mem<s32>(e + 176), mem<s32>(e + 180), {}};
    for (u32 i = 0; i < 8; ++i) v.loot[i] = mem<s32>(e + 200 + 4 * i);
    return v;
}

bool is_form(const Boss& b, int enemy) { return enemy == b.forms[0] || (b.forms[1] && enemy == b.forms[1]); }

// What an enemy takes from four kinds of attack (+92) and from fire, water and thunder (+108), as b_jakuten_check asks for it:
// 0 and 1 are 200 and 150 %. Randomized weaknesses are in the table as well.
bool has_weak_point(const Boss& b) {
    for (const int enemy : b.forms) {
        if (!enemy) continue;
        const u32 e = static_cast<u32>(reinterpret_cast<std::uintptr_t>(get_enemy_dat(enemy)));
        for (u32 i = 0; i < 7; ++i)
            if (mem<s32>(e + 92 + 4 * i) <= 1) return true;
    }
    return false;
}

s32 life_of(const Boss& b) { return values_of(b.forms[0]).life + (b.forms[1] ? values_of(b.forms[1]).life : 0); }

// A boss's helper: its values go up or down from the boss's level `from` to `to` as the game's own enemies grow (the
// curves of ngplus_enemies.cpp).
Values along_curve(const Values& own, int from, int to) {
    const double r = static_cast<double>(to) / from;
    const auto times = [&](s32 v, double e) { return v <= 0 ? v : std::max(1, static_cast<s32>(std::lround(v * std::pow(r, e)))); };
    const auto plus = [&](s32 v, double c, double e) {
        return std::max(0, static_cast<s32>(std::lround(v + c * (std::pow(to, e) - std::pow(from, e)))));
    };
    Values v = own;
    v.level = std::max(1, own.level + to - from);
    v.life = times(own.life, 1.56);
    v.guard = times(own.guard, 1.49);
    v.base = times(own.base, 1.24);
    v.power = plus(own.power, 6.8, 0.73);
    v.armor = plus(own.armor, 6.2, 0.59);
    v.shield = plus(own.shield, 2.2, 0.87);
    const double paid = static_cast<double>(v.life) / std::max(own.life, 1);
    for (s32* s : {&v.exp, &v.zenny, &v.metal}) *s = static_cast<s32>(*s * paid);
    return v;
}

// The values a boss's form `enemy` has at `place`: those of the original boss there, whose life energy his forms share as
// they share their own, and whose rewards his last form pays.
Values at_place(const Boss& place, const Boss& boss, int enemy) {
    Values v = values_of(place.forms[0]);
    const Values last = place.forms[1] ? values_of(place.forms[1]) : v;
    const bool pays = enemy == (boss.forms[1] ? boss.forms[1] : boss.forms[0]);
    const int percent = life_percent(g_rule, static_cast<int>(&place - kBosses), static_cast<int>(&boss - kBosses));
    const double share = static_cast<double>(values_of(enemy).life) / life_of(boss) * (percent / 100.0);
    v.life = std::max(1, static_cast<s32>(std::lround(life_of(place) * share)));
    Pay pay{place.battle, last.exp, last.zenny, last.metal};
    for (const Pay& p : kPays)
        if (p.battle == place.battle) pay = p;
    v.exp = pays ? pay.exp : 0;
    v.zenny = pays ? pay.zenny : 0;
    v.metal = pays ? pay.metal : 0;
    for (int i = 0; i < 8; ++i) v.loot[i] = pays || i % 4 >= 2 ? last.loot[i] : 0;  // (steals from every form)
    return v;
}

}  // namespace

int battle(int place) { return kBosses[place].battle; }
int chapter(int place) { return kBosses[place].chapter; }

std::string name(int place) {
    const Boss& b = kBosses[place];
    std::string s;
    for (const int enemy : b.forms)
        if (enemy) s += (s.empty() ? "" : " / ") + discord_presence::game_name(discord_presence::NameList::kEnemies, enemy, 0);
    return s + b.note;
}

Order draw(Rule rule, const std::function<u32(u32)>& below) {
    if (rule == Rule::kSimilar) {  // every order the lists allow is as likely as any other
        Order order;
        size_t mask = 0;
        for (int p = 0; p < kPlaces; ++p) {
            u64 n = below(static_cast<u32>(ways()[mask]));
            for (int b = 0; b < kPlaces; ++b) {
                if (mask >> b & 1 || !fit(p, b)) continue;
                const size_t next = mask | size_t{1} << b;
                if (n < ways()[next]) {
                    order[static_cast<size_t>(p)] = static_cast<u8>(b);
                    mask = next;
                    break;
                }
                n -= ways()[next];
            }
        }
        return order;
    }
    for (;;) {
        Order order;
        std::vector<u8> left(kOriginal.begin(), kOriginal.end());
        std::vector<int> places;  // the ones not drawn yet
        for (int p = 0; p < kPlaces; ++p) places.push_back(p);
        for (const auto& list : kLists) {
            const int p = index_of(list[0]);
            std::vector<u8> can;
            for (const u8 b : left)
                if (may(p, b)) can.push_back(b);
            const u8 boss = can[below(static_cast<u32>(can.size()))];
            order[static_cast<size_t>(p)] = boss;
            std::erase(left, boss);
            std::erase(places, p);
        }
        for (size_t i = left.size(); i > 1; --i) std::swap(left[i - 1], left[below(static_cast<u32>(i))]);
        for (size_t i = 0; i < places.size(); ++i) order[static_cast<size_t>(places[i])] = left[i];
        if (broken_rule(rule, order).empty()) return order;
    }
}

u64 orders() { return ways()[0]; }

int life_percent(Rule rule, int place, int boss) {
    if (place == boss) return 100;
    if (rule != Rule::kSimilar) return kBosses[boss].forms[0] == kEpsilon ? kEpsilonLife : 100;
    const Fit* f = fit(place, boss);
    return f ? f->life : 100;
}

std::string broken_rule(Rule rule, const Order& order) {
    std::array<bool, kPlaces> seen{};
    for (int p = 0; p < kPlaces; ++p) {
        const int b = order[static_cast<size_t>(p)];
        if (b >= kPlaces || seen[static_cast<size_t>(b)]) return "a boss is missing";
        seen[static_cast<size_t>(b)] = true;
        if (rule == Rule::kSimilar ? !fit(p, b) || (p != b && !may(p, b)) : !may(p, b))
            return "battle " + std::to_string(battle(p)) + " has the boss of battle " + std::to_string(battle(b));
    }
    return {};
}

void read() {
    for (int i = 0; i <= kSecondRecord; ++i) std::memcpy(g_disc[static_cast<size_t>(i)].data(), &G<u8>(record(i)), kRecordSize);
}

void write(Rule rule, const Order& order) {
    if (!g_shuffled && order == kOriginal) return;
    const Records r = records_of(order);
    for (int i = 0; i <= kSecondRecord; ++i) std::memcpy(&G<u8>(record(i)), r[static_cast<size_t>(i)].data(), kRecordSize);
    g_order = order;
    g_rule = rule;
    g_shuffled = order != kOriginal;
    std::fill(std::begin(g_amounts), std::end(g_amounts), 1.0);
}

std::string check_records(const Order& order) {
    Records now;
    for (int i = 0; i <= kSecondRecord; ++i) std::memcpy(now[static_cast<size_t>(i)].data(), &G<u8>(record(i)), kRecordSize);
    if (order == kOriginal) return now == g_disc ? "" : "the disc's records are not back";
    for (size_t p = 0; p < order.size(); ++p) {
        const size_t b = order[p];
        const Boss &place = kBosses[p], &boss = kBosses[b];
        const std::string at = " (battle " + std::to_string(place.battle) + ")";
        const auto same = [](const Record& x, const Record& y, size_t from, size_t n) { return std::memcmp(&x[from], &y[from], n) == 0; };
        if (!same(now[p], g_disc[b], kSong, 2) || !same(now[p], g_disc[b], kCount, 2) ||
            !same(now[p], g_disc[b], kEnemies, kEnemiesEnd - kEnemies))
            return "another boss" + at;
        if (!same(now[p], g_disc[p], kFlags, 2) || !same(now[p], g_disc[p], kLineup, 3) || !same(now[p], g_disc[p], kArena, 4) ||
            !same(now[p], g_disc[p], kDefeat, kEventSize))
            return "the place changed" + at;
        // the event after his last form leads to the place's next scene, by an exit he has
        const Record &end = now[boss.second ? kSecondRecord : p], &was = g_disc[place.second ? kSecondRecord : p];
        if (!same(end, was, kVictory + 20, 8) || !same(end, was, kDefeat, kEventSize) || !same(end, g_disc[p], kArena, 4))
            return "the story goes on elsewhere" + at;
        const u8 leaves = end[kVictory + kAction], own = g_disc[boss.second ? kSecondRecord : b][kVictory + kAction];
        if (b != p && leaves != (own == kLeaveAtOnce ? kLeaveSecond : own)) return "no exit" + at;
        if (boss.second && !same(now[p], g_disc[b], kVictory, kEventSize)) return "no second form" + at;
    }
    return {};
}

int original_boss(int battle) {
    const int i = index_of(battle);
    return i < 0 ? -1 : kBosses[i].forms[0];
}

int original_song(int battle) {
    const int i = g_shuffled ? index_of(battle) : -1;  // (else the record in memory is the disc's)
    if (i < 0) return mem<s16>(mem<u32>(kTable + 4u * static_cast<u32>(battle)) + kSong);
    const Record& r = g_disc[static_cast<size_t>(i)];
    return static_cast<s16>(r[kSong] << 8 | r[kSong + 1]);
}

bool weakened(int battle) {
    const int p = place_of_another(battle);
    return p >= 0 && life_percent(g_rule, p, g_order[static_cast<size_t>(p)]) < 100;
}

int place_of(int enemy) {
    for (int p = 0; p < kPlaces; ++p)
        if (is_form(kBosses[p], enemy)) return p;
    return -1;
}

void enemy_setup(u32 unit) {
    if (!g_shuffled) return;
    const u32 index = (unit - unit_of(0)) / kUnitSize;
    if (index >= kUnits) return;
    g_amounts[index] = 1.0;
    const int p = place_now();
    if (p < 0) return;
    const Boss &place = kBosses[p], &boss = kBosses[g_order[static_cast<size_t>(p)]];
    const int enemy = mem<s16>(unit + 2);
    const Values own = values_of(enemy);
    const Values v = is_form(boss, enemy)
                         ? at_place(place, boss, enemy)
                         : along_curve(own, values_of(boss.forms[0]).level, values_of(place.forms[0]).level);
    if (mem<s32>(unit + 43704) == own.guard) mem<s32>(unit + 43704) = v.guard;  // (what is left of it this turn)
    mem<s32>(unit + 324) = v.level;
    mem<s32>(unit + 332) = v.exp;
    mem<s32>(unit + 336) = mem<s32>(unit + 344) = v.life;
    mem<s32>(unit + 356) = v.power;
    mem<s32>(unit + 360) = v.armor;
    mem<s32>(unit + 364) = v.shield;
    mem<s32>(unit + 368) = v.speed;
    mem<s32>(unit + 392) = v.base;
    mem<s32>(unit + 412) = v.guard;
    mem<s32>(unit + 500) = v.zenny;
    mem<s32>(unit + 504) = v.metal;
    for (u32 i = 0; i < 8; ++i) mem<s32>(unit + 43024 + 4 * i) = v.loot[i];
    // Sub weapon attacks do 150 to 600 * (1 + power / 100) whatever the level: so that such a hit takes the share of a life
    // bar it takes at the boss's own place, the amount follows the life energy a party has here.
    g_amounts[index] = static_cast<double>(place.life) / boss.life * (1.0 + own.power / 100.0) / (1.0 + v.power / 100.0);
    log_info("story bosses: battle %d: enemy %d (unit %u) level %d -> %d, life energy %d -> %d, power %d -> %d, armor %d -> %d, "
             "shield %d -> %d, speed %d -> %d, base damage %d -> %d, EXP %d -> %d, zenny %d, sub weapon attacks x %.2f",
             place.battle, enemy, index, own.level, v.level, own.life, v.life, own.power, v.power, own.armor, v.armor, own.shield,
             v.shield, own.speed, v.speed, own.base, v.base, own.exp, v.exp, v.zenny, g_amounts[index]);
}

bool weak_point_given() {
    const int p = place_now();
    if (p < 0 || has_weak_point(kBosses[g_order[static_cast<size_t>(p)]]) || !has_weak_point(kBosses[p])) return false;
    log_info("story bosses: battle %d: this boss has no weak point, the original one there has: its points count (EXP bonus)", battle(p));
    return true;
}

s32 bonus_turns(s32 turns) {
    // The party list still holds the line-up for this battle, including a guest and anyone who fell.
    // The original thresholds are multiples of eight. Round up so that the very next turn misses a threshold.
    if (!g_shuffled || turns <= 8 || turns > 80 || place_now() < 0) return turns;
    const int fighters = mem<u8>(kParty);
    if (fighters != 1 && fighters != 2) return turns;
    const int span = 8 + (3 - fighters);
    return (turns * 8 + span - 1) / span;
}

int level(int enemy, int own) {
    const int p = place_now();
    if (p < 0) return own;
    const Boss& boss = kBosses[g_order[static_cast<size_t>(p)]];
    const int to = values_of(kBosses[p].forms[0]).level;
    return is_form(boss, enemy) ? to : std::max(1, own + to - values_of(boss.forms[0]).level);
}

s32 sub_weapon_amount(s32 attacker, s32 target, u32 effect, s32 amount) {
    // (flag 2: an amount like a sub weapon's; 1 a hit by power, 0x100 a share of the life energy)
    if (!g_shuffled || attacker < 3 || attacker >= static_cast<s32>(kUnits) || target >= 3 || amount <= 0 || (effect & 0x103) != 2)
        return amount;
    return std::max(1, static_cast<s32>(std::lround(amount * g_amounts[attacker])));
}

// The game notes a new form in kNewForms and the results screen gives it to Axl, if he is in the party. When he joins,
// pl_add clears the note, and a story boss is fought only once: at the places 16 and 20 the form would be lost for good.
// So he gets it at once, as the game itself does it for an enemy that can be met without him (Rafflesian, 40).
bool early_form(int enemy) {
    const u16 form = enemy == 26 ? 8 : enemy == 28 ? 0x10 : 0;
    if (!g_shuffled || !form || check_flag(kAxlJoined)) return false;
    for (u32 i = 0; i < mem<u8>(kParty); ++i)
        if (mem<u8>(kParty + 1 + i) == kAxl) return false;  // (Solo battles with Axl)
    mem<u16>(kForms) |= form;
    log_info("story bosses: enemy %d fell before Axl joined: his form is kept for him (forms %#x)", enemy, mem<u16>(kForms) + 0u);
    return true;
}

std::string check_early_forms() {
    u8 party[8];
    std::memcpy(party, &G<u8>(kParty), sizeof(party));
    const u16 forms = mem<u16>(kForms), news = mem<u16>(kNewForms);
    std::string wrong;
    for (const bool here : {false, true})  // is Axl in the party?
        for (const auto& [enemy, form] : {std::pair{26, 8}, std::pair{28, 0x10}}) {
            const u8 now[4] = {3, 0, 2, static_cast<u8>(here ? kAxl : 3)};
            std::memcpy(&G<u8>(kParty), now, sizeof(now));
            mem<u16>(kForms) = 7;
            mem<u16>(kNewForms) = 0;
            b_pl06_act_trg_lv_check(enemy);
            const bool atOnce = g_shuffled && !here;
            if (mem<u16>(kForms) != (atOnce ? 7 | form : 7) || mem<u16>(kNewForms) != (atOnce ? 0 : form))
                wrong = "Axl's form of enemy " + std::to_string(enemy) + (here ? ", Axl there" : ", before Axl joins");
        }
    std::memcpy(&G<u8>(kParty), party, sizeof(party));
    mem<u16>(kForms) = forms;
    mem<u16>(kNewForms) = news;
    return wrong;
}

// A boss leaves on his own and then ends his state 2, which b_boss_out_task waits for. Spider cannot: his original
// fight ends without that, and the plain enemy_die takes him from the battle and leaves the state as it is.
void frame() {
    if (!g_shuffled || g_gameMode != 8) return;
    const int p = place_now();
    if (p < 0 || kBosses[g_order[static_cast<size_t>(p)]].forms[0] != kSpider) return;
    const u32 rec = mem<u32>(battle_work() + kBattleRecord);  // (0 while the battle loads)
    if (!dol::contains(rec)) return;
    const u32 u = unit_of(3 + mem<s8>(rec + 17));
    if (mem<s16>(u + 2) == kSpider && !(mem<u16>(u) & 1) && mem<u16>(u + 6) == 2) {
        mem<u16>(u + 6) = 3;
        log_info("story bosses: Spider left the battle");
    }
}

}  // namespace story_bosses
