// solo_finds.h: what a Solo battles run with a chosen fighter finds instead of the other characters' weapons.
#include "platform/solo_finds.h"

#include "common/log.h"
#include "game/battle/battle.h"
#include "game/field.h"
#include "game/gimmick.h"
#include "game/mdlware.h"
#include "game/memory.h"
#include "game/pickups.h"
#include "platform/challenge.h"

#include <algorithm>
#include <cstring>
#include <set>
#include <vector>

namespace solo_finds {
namespace {

constexpr s32 kWeapon = 0x10000, kMetal = 0x20000, kSub = 0x30000;  // item codes: the kind, and the id below it
constexpr s16 kOwn = -1;   // the fighter's own: it stays
constexpr u32 kItem = 12;  // of a box's 20 bytes {s32 kind, f32 x, f32 z, s32 item, s16 flag}
constexpr u32 kRoomBoxes = 0x802FA540u;  // the Rare Item Storage Room's boxes, which script04 writes for its doors
constexpr u32 kRoomBoxCount = 5;
constexpr u32 kEnemySize = 880, kLoot = 216;  // g_enemyDat: the items of two drops and two steals
constexpr int kLootCount = 4;
const char* const kNames[challenge::kFighters] = {"X", "Zero", "Spider", "Massimo", "Marino", "Cinnamon", "Axl"};

// One find that only one character can use, and what the others get in its place.
struct Row {
    s32 item;
    s16 by[challenge::kFighters];  // the main weapon for each fighter; kOwn; 0: he has no weapon left for this place
    s32 rest;                      // ... then this
};
constexpr Row kRows[] = {
    // in a box, from a boss (every time unless a chance is given) or in an event: once in a playthrough
    //                    X   Zero Spider Mass. Marino Cinn. Axl
    {kWeapon | 26,  {kOwn,   52,   75,  101,  133,  157,  186}, kSub | 2},        // Guard Buster: boss, chapter 1; else Tomahawk
    {kWeapon | 28,  {kOwn,   54,   76,  102,  132,    0,  179}, kSub | 14},       // Thunder Buster: boss, chapter 2; else Thunder Missile
    {kWeapon | 30,  {kOwn,   53,   79,  103,    0,    0,    0}, kSub | 12},       // Ice Buster: boss, chapter 3; else Ice Missile
    {kWeapon | 78,  {  29,    0, kOwn,    0,    0,    0,  178}, kSub | 29},       // Jack of Hearts: box, chapter 3; else Item Capture
    {kWeapon | 81,  {  31,    0, kOwn,    0,    0,    0,    0}, kSub | 3},        // Queen of Diamonds: box, chapter 3; else Twin Missiles
    {kWeapon | 82,  {  33,   58, kOwn,    0,  126,  151,  180}, kSub | 12},       // Queen of Hearts: box, chapter 4; else Ice Missile
    {kWeapon | 91,  {   0,    0, kOwn,    0,    0,    0,    0}, kSub | 20},       // Joker: box, chapter 4; else Cryogenic
    {kWeapon | 86,  {  36,    0, kOwn,    0,    0,    0,    0}, kSub | 28},       // King of Hearts: box, chapter 5; else Oil Can
    {kWeapon | 34,  {kOwn,    0,   83,    0,    0,    0,    0}, kSub | 30},       // Aero Buster: box, chapter 5; else Energy Capture
    {kWeapon | 35,  {kOwn,   56,   84,  104,  127,  152,  176}, kSub | 10},       // Fire Buster MKII: boss, chapter 5; else Fire Missile
    {kWeapon | 87,  {  37,    0, kOwn,  105,  135,  153,    0}, kSub | 43},       // Ace of Spades: box, chapter 6; else Vengeful Counter
    {kWeapon | 90,  {   0,    0, kOwn,    0,    0,    0,    0}, kSub | 32},       // Ace of Hearts: box, chapter 6; else Hawkeye
    {kWeapon | 55,  {   0, kOwn,    0,    0,  131,    0,    0}, kSub | 38},       // Z Ichimonji: boss, chapter 6; else Stamina Missile
    {kWeapon | 142, {  39,   59,    0,    0, kOwn,    0,    0}, kSub | 23},       // Fire Stella: boss, chapter 7; else Get FME +
    {kWeapon | 144, {   0,    0,    0,    0, kOwn,    0,    0}, kSub | 5},        // Thunder Stella: box, chapter 7; else Force Missiles
    {kWeapon | 57,  {  38, kOwn,   88,  106,  134,  154,  181}, kSub | 5},        // Doubletooth: gift, chapter 7; else Force Missiles
    {kWeapon | 143, {  41,   61,   89,  107, kOwn,  155,  182}, kSub | 5},        // Ice Stella: boss, chapter 8; else Force Missiles
    {kSub | 34,     {   0, kOwn,    0,    0,    0,    0,    0}, kSub | 33},       // Heat Haze: boss, chapter 8; else Turbo Clock
    {kWeapon | 40,  {kOwn,    0,    0,    0,  136,  158,  183}, kSub | 39},       // Gatling Buster II: box, chapter 8; else Vitality Missiles
    {kWeapon | 108, {  42,   62,   91, kOwn,  138,  156,  185}, kSub | 6},        // Shock Lance: boss, chapter 9; else Force Tomahawks
    {kWeapon | 137, {  44,   63,    0,  109, kOwn,    0,  184}, kSub | 6},        // Beam Miracle S: box, chapter 9; else Force Tomahawks
    {kWeapon | 66,  {  45, kOwn,    0,    0,  139,    0,    0}, kSub | 22},       // Z Saber+++: box, chapter 9; else Get EXP +
    {kWeapon | 46,  {kOwn,   62,   91,  109,  140,  156,  177}, kSub | 15},       // Thunder Buster MKIII: boss, chapter 9 (10 %); else Twin Thunder
    {kWeapon | 64,  {  44, kOwn,   91,  109,  140,  156,  184}, kSub | 15},       // Thunder Saber+: boss, chapter 9 (10 %); else Twin Thunder
    {kWeapon | 141, {  43,   60,    0,  110, kOwn,  159,  177}, kSub | 39},       // Beam Sword: boss, chapter 10; else Vitality Missiles
    {kWeapon | 65,  {  43, kOwn,   91,  110,  141,  159,  177}, kSub | 39},       // Rei Ichimonji: theft, chapter 10 (5 %); else Vitality Missiles
    {kWeapon | 112, {  47,   65,    0, kOwn,  141,  160,  187}, kMetal | 33},     // Beast Lancer: theft, chapter 10 (3 %); else Full specs +10
    {kWeapon | 67,  {  48, kOwn,    0,  112,  145,  160,  187}, kMetal | 4},      // Red Lotus Saber: boss, after the story; else LE +1000
    {kWeapon | 188, {  49,   67,    0,  112,    0,    0, kOwn}, kMetal | 9},      // Ancient Gun: boss, after the story; else Gain WE +25
    {kSub | 36,     {   0,    0,    0,    0,    0, kOwn,    0}, kSub | 35},       // Energy Field: boss, after the story (5 %); else Generator
    // from the enemies of random battles, as often as the player likes
    {kWeapon | 32,  {kOwn,   58,   80,  102,  126,  151,  180}, 0},               // Gatling Buster: enemy, chapter 4 (3 %)
    {kWeapon | 103, {  31,   53,   80, kOwn,  132,  157,  179}, 0},               // Shock Lance: enemy, chapter 4 (5 %)
    {kWeapon | 85,  {  33,   58, kOwn,  104,  126,  151,  180}, 0},               // King of Diamonds: enemy, chapter 5 (3 %)
    {kWeapon | 88,  {  33,   58, kOwn,  104,  127,  152,  180}, 0},               // Ace of Clubs: enemy, chapter 5 (10 %)
    {kWeapon | 151, {  33,   58,   84,  104,  127, kOwn,  176}, 0},               // Injector: enemy, chapter 5 (1 %)
    {kWeapon | 128, {  35,   55,   84,  104, kOwn,  152,  176}, 0},               // Fire Star: enemy, chapter 5 (3 %)
    {kWeapon | 129, {  36,   56,   84,  105, kOwn,  153,  176}, 0},               // Ice Star: enemy, chapter 6 (3 %)
    {kWeapon | 130, {  37,   55,   84,  105, kOwn,  153,  176}, 0},               // Thunder Star: enemy, chapter 6 (5 %)
    {kWeapon | 131, {  38,   57,   88,  105, kOwn,  153,  176}, 0},               // Beam Miracle: enemy, chapter 6 (5 %)
    {kWeapon | 127, {  36,   56,   84,  104, kOwn,  152,  176}, 0},               // Beam Wonder: enemy, chapter 6 (2 %)
    {kWeapon | 89,  {  38,   56, kOwn,  105,  131,  153,  176}, 0},               // Ace of Diamonds: enemy, chapter 6 (10 %)
    {kWeapon | 111, {  38,   56,   88, kOwn,  131,  153,  176}, 0},               // Jet Guillotine: enemy, chapter 6 (50 %)
    {kWeapon | 158, {  41,   61,   90,  111,  136, kOwn,  183}, 0},               // Full Metal Boxer: enemy, chapter 8 (3 %)
    {kWeapon | 159, {  45,   65,   91,  109,  137, kOwn,  185}, 0},               // O Effecter: enemy, chapter 8 (2 %)
    {kWeapon | 177, {  45,   62,   91,  108,  138,  156, kOwn}, 0},               // Insect Killer: enemy, chapter 10 (2 %)
    {kWeapon | 60,  {  44, kOwn,   91,  109,  139,  156,  185}, 0},               // Z Rapier+: enemy, chapter 10 (1 %)
    {kWeapon | 43,  {kOwn,   63,   91,  109,  141,  159,  184}, 0},               // Limit Buster MKII: enemy, chapter 10 (2 %)
    {kWeapon | 47,  {kOwn,   65,   91,  110,  141,  159,  187}, 0},               // X Buster MKIII: enemy, chapter 10 (1 %)
    {kWeapon | 48,  {kOwn,   65,   91,  110,  141,  160,  187}, 0},               // Brave Buster: enemy, chapter 10 (5 %)
};

const Row* row_of(s32 item) {
    for (const Row& r : kRows)
        if (r.item == item) return &r;
    return nullptr;
}

bool can_use(s32 item, int fighter) {
    switch (item & 0xF0000) {
    case kWeapon: return b_wep_equip_check(item & 0xFFFF, fighter) != 0;
    case kSub: return b_sub_wep_equip_check(item & 0xFFFF, fighter) != 0;
    default: return true;
    }
}

s32 find_for(s32 item, int fighter) {
    if (fighter < 0 || item <= 0 || can_use(item, fighter)) return item;
    const Row* r = row_of(item);
    if (!r) return item;
    const s16 weapon = r->by[fighter];
    return weapon > 0 ? kWeapon | weapon : r->rest ? r->rest : item;
}

// What the boxes' tables held before, in the order of the changes.
struct Cell {
    u32 addr;
    s32 was;
};
std::vector<Cell> g_cells;

void put_boxes(int fighter) {
    for (const Pickup& p : pickups()) {
        const s32 was = mem<s32>(p.box + kItem), now = find_for(was, fighter);
        if (now == was) continue;
        g_cells.push_back({p.box + kItem, was});
        mem<s32>(p.box + kItem) = now;
    }
}

int put_enemies(int fighter, u8* enemies, s32 count) {
    int changed = 0;
    for (s32 id = 0; id < count; ++id)
        for (int k = 0; k < kLootCount; ++k) {
            u8* p = enemies + kEnemySize * static_cast<u32>(id) + kLoot + 4 * k;
            const s32 was = rds32(p), now = find_for(was, fighter);
            if (now == was) continue;
            wr32(p, static_cast<u32>(now));
            ++changed;
        }
    return changed;
}

// The boxes the area on screen has built (gimmick.cpp make_itembox copied the item into their tasks): each gets the
// item of its record, which its flag and place tell.
void fit_area() {
    constexpr u32 kTaskPool = 0x80481678u;  // gclib.cpp g_taskPool: [0] list head (as achievements.cpp walks it)
    constexpr u32 kTaskPoolEnd = kTaskPool + 256u * sizeof(task_st);
    const auto in_pool = [](const task_st* t) {
        const std::uintptr_t a = reinterpret_cast<std::uintptr_t>(t);
        return a >= kTaskPool && a < kTaskPoolEnd;
    };
    std::vector<u32> records;
    for (const Pickup& p : pickups())
        if (p.stage == g_stage && p.area == g_area) records.push_back(p.box);
    for (u32 i = 0; i < kRoomBoxCount; ++i) records.push_back(kRoomBoxes + 20u * i);
    const task_st* const end = reinterpret_cast<const task_st*>(static_cast<std::uintptr_t>(0xFFFFFFFFu));
    task_st* t = G<task_st>(kTaskPool).next;
    for (int n = 0; n < 256 && in_pool(t) && t->next != end; ++n, t = t->next) {
        const bool hidden = gba_itembox_task(t);
        if (!hidden && !itembox_task(t)) continue;
        const s16 flag = t->at<s16>(hidden ? 108 : 150);
        const f32 x = t->at<f32>(hidden ? 44 : 60);
        s32& item = t->at<s32>(hidden ? 112 : 220);
        for (const u32 box : records) {
            if (mem<s16>(box + 16) != flag || mem<f32>(box + 4) != x) continue;
            const s32 now = find(mem<s32>(box + kItem));
            if (now != item) log_info("solo finds: the box with flag %d on screen: %05X instead of %05X", flag, now, item);
            item = now;
            break;
        }
    }
}

}  // namespace

s32 find(s32 item) { return find_for(item, challenge::finds_fighter()); }

bool undo() {
    if (g_cells.empty()) return false;
    for (auto c = g_cells.rbegin(); c != g_cells.rend(); ++c) mem<s32>(c->addr) = c->was;
    g_cells.clear();
    return true;
}

void refresh() {
    const bool before = undo();
    const int fighter = challenge::finds_fighter();
    if (fighter >= 0) {
        put_boxes(fighter);
        log_info("solo finds: only %s's: %zu boxes hold something else", kNames[fighter], g_cells.size());
    } else if (before) {
        log_info("solo finds: everyone's, as in the original game");
    }
    if (fighter >= 0 || before) fit_area();
}

void battle_data_loaded() {
    const int fighter = challenge::finds_fighter();
    if (fighter < 0 || !g_enemyDat) return;
    const int changed = put_enemies(fighter, g_enemyDat, g_enemyDatCount);
    log_info("solo finds: battle data loaded: %d drops and steals changed to what %s can use", changed, kNames[fighter]);
}

std::string head_line() {
    const int fighter = challenge::solo_fighter();
    if (fighter < 0) return "";
    if (challenge::finds_fighter() < 0) return "Weapons found: everyone's";
    return "Weapons found: only " + std::string(kNames[fighter]) + "'s";
}

std::string spoiler(std::string (*name)(s32 item)) {
    const int fighter = challenge::finds_fighter();
    std::string out;
    for (const Row& r : kRows)
        if (const s32 now = find_for(r.item, fighter); now != r.item) out += name(r.item) + " -> " + name(now) + "\n";
    return out;
}

// ---------------------------------------------------------------- --test-randomizer-codes

namespace {

constexpr u32 kDataStart = 0x802430A0u, kDataSize = 0x803E75A0u - kDataStart;  // main.dol's data (memory.h be_region)
int g_checks = 0, g_changes = 0;

// What a place that holds `was` must give fighter `f`, after it was asked and answered `now`: "" or what is wrong.
std::string wrong_find(s32 was, s32 now, int f) {
    char b[96];
    const bool usable = can_use(was, f);
    const char* why = nullptr;
    if (usable && now != was) why = "changed although the fighter can use it";
    else if (!usable && !row_of(was)) why = "nothing in the table for it";
    else if (!can_use(now, f)) why = "the fighter cannot use what he gets";
    else if (find_for(now, f) != now) why = "changes again";
    if (!why) return "";
    std::snprintf(b, sizeof(b), "%s: %05X -> %05X: %s", kNames[f], was, now, why);
    return b;
}

}  // namespace

// Seven fighters: only the finds he cannot use change, each into something he can use, in the boxes and in the
// enemy table; every other byte of main.dol's data and of the table stays, and undo brings all of it back.
std::string check(u8* enemies, s32 count) {
    ++g_checks;
    const size_t tableSize = kEnemySize * static_cast<size_t>(std::max<s32>(count, 0));
    const u8* const data = gc<u8>(kDataStart);
    const bool applied = undo();
    const std::vector<u8> was(data, data + kDataSize), foes(enemies, enemies + tableSize);
    std::string why;
    put_boxes(-1);
    if (put_enemies(-1, enemies, count) || !g_cells.empty()) why = "something changes without a chosen fighter";
    for (int f = 0; f < challenge::kFighters && why.empty(); ++f) {
        std::vector<u8> want = was, wantFoes = foes;
        put_boxes(f);
        put_enemies(f, enemies, count);
        for (const Pickup& p : pickups()) {
            u8* cell = &want[p.box + kItem - kDataStart];
            const s32 old = rds32(cell), now = mem<s32>(p.box + kItem);
            if (rds32(&was[p.box + kItem - kDataStart]) != old) continue;  // (two areas share this box)
            if (why.empty()) why = wrong_find(old, now, f);
            g_changes += now != old;
            wr32(cell, static_cast<u32>(now));
        }
        for (s32 id = 0; id < count; ++id)
            for (int k = 0; k < kLootCount; ++k) {
                const size_t at = kEnemySize * static_cast<size_t>(id) + kLoot + 4 * static_cast<size_t>(k);
                const s32 old = rds32(&foes[at]), now = rds32(enemies + at);
                if (old > 0 && rds32(&foes[at - 16]) > 0 && why.empty()) why = wrong_find(old, now, f);
                wr32(&wantFoes[at], static_cast<u32>(now));
            }
        if (why.empty() && std::memcmp(data, want.data(), kDataSize) != 0) why = std::string(kNames[f]) + ": another byte of main.dol changed";
        if (why.empty() && !std::equal(wantFoes.begin(), wantFoes.end(), enemies)) why = std::string(kNames[f]) + ": another byte of the enemy table changed";
        undo();
        std::copy(foes.begin(), foes.end(), enemies);
        if (why.empty() && std::memcmp(data, was.data(), kDataSize) != 0) why = std::string(kNames[f]) + ": undo leaves something behind";
    }
    undo();
    std::copy(foes.begin(), foes.end(), enemies);
    if (applied) refresh();
    return why;
}

void check_table(std::string (*name)(s32 item)) {
    // (never given: the seven starting weapons and Z Saber+, which the story gives)
    const std::set<s16> never{25, 50, 51, 77, 100, 125, 150, 175};
    int failed = 0;
    std::set<s32> items;
    std::string counts;
    for (const Row& r : kRows)
        if (!items.insert(r.item).second) ++failed, log_warn("solo finds: test: %s has two rows", name(r.item).c_str());
    for (int f = 0; f < challenge::kFighters; ++f) {
        int weapons = 0, others = 0;
        for (const Row& r : kRows) {
            const s32 now = find_for(r.item, f);
            std::string why = wrong_find(r.item, now, f);
            if ((r.by[f] == kOwn) != can_use(r.item, f)) why = "the table does not know whose it is";
            else if (r.by[f] != kOwn && now == r.item) why = "it stays";
            else if (r.by[f] > 0 && (never.count(r.by[f]) || now != (kWeapon | r.by[f]))) why = "a weapon that is never found";
            if (!why.empty()) ++failed, log_warn("solo finds: test: %s for %s: %s", name(r.item).c_str(), kNames[f], why.c_str());
            if (now != r.item) ++((now & 0xF0000) == kWeapon ? weapons : others);
        }
        counts += (counts.empty() ? "" : ", ") + std::string(kNames[f]) + " " + std::to_string(weapons) + "+" + std::to_string(others);
    }
    if (failed) return log_warn("solo finds: test: %d checks of the table failed", failed);
    log_info("solo finds: test: the table's %zu finds fit all seven fighters (replaced by a main weapon + by something else: %s); "
             "%d games x 7 fighters: %d boxes changed, nothing else, and all back afterwards",
             std::size(kRows), counts.c_str(), g_checks, g_changes);
}

}  // namespace solo_finds
