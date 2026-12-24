// solo_shop.h: the weapon shops of a Solo battles run with a chosen fighter.
#include "platform/solo_shop.h"

#include "common/log.h"
#include "game/memory.h"
#include "platform/challenge.h"

#include <algorithm>
#include <string>
#include <vector>

namespace solo_shop {
namespace {

constexpr u32 kShop = 0x80317300u;      // the weapon shops: 10 rows of 16 s32 ids, ended by -1 (row = chapter - 2)
constexpr u32 kWeapons = 0x80345508u;   // 44 bytes per id: +12 price, +16 flags (4: not for sale), +24 owners, +26 power
constexpr u32 kOwnerBit = 0x80317AF8u;  // s16 per character id
constexpr int kPlaces = 16;
constexpr u16 kNotForSale = 4;
constexpr int kX = 0, kZero = 1, kSpider = 2, kMassimo = 3, kMarino = 4, kCinnamon = 5, kAxl = 6;

// A weapon in a chapter's shop.
struct Sold {
    s8 fighter, chapter;
    s16 weapon;
};
constexpr Sold kSold[] = {
    {kZero, 2, 52},      // Flame Saber
    {kZero, 3, 51},      // Z Saber+ (the story gives it with his return in chapter 5)
    {kZero, 3, 54},      // Thunder Saber
    {kZero, 4, 51},
    {kZero, 4, 53},      // Ice Saber
    {kZero, 5, 58},      // Z Saber++
    {kSpider, 2, 75},    // Jack of Spades
    {kSpider, 2, 78},    // Jack of Hearts
    {kSpider, 6, 88},    // Ace of Clubs (an enemy of chapters 5 to 7 drops it, so it is the first)
    {kSpider, 7, 87},    // Ace of Spades (in a box of chapter 6)
    {kSpider, 8, 90},    // Ace of Hearts (in a box of chapter 6)
    {kSpider, 9, 89},    // Ace of Diamonds (can be stolen from an enemy of chapter 6)
    {kSpider, 10, 91},   // Joker (in a box of chapter 4, the Rare Item Storage Room)
    {kMassimo, 2, 101},  // Protect Lance
    {kMassimo, 2, 103},  // Shock Lance
    {kMassimo, 3, 102},  // Crash Hammer
    {kMassimo, 4, 102},
    {kMarino, 2, 133},   // Beam Dagger
    {kMarino, 3, 133},
    {kMarino, 3, 132},   // Beam Blade
    {kMarino, 4, 132},
    {kCinnamon, 2, 157},  // Metal Boxer
    {kCinnamon, 3, 157},
    {kCinnamon, 4, 157},
    {kAxl, 2, 178},      // Machine Bullets
    {kAxl, 2, 186},      // Mettaur Crash
    {kAxl, 3, 178},
    {kAxl, 3, 179},      // Noise Cancellor
    {kAxl, 4, 178},
    {kAxl, 4, 179},
    {kAxl, 5, 180},      // Axl Bullets 2
};

// A weapon's price and power in the run, with the game's own values (a randomized game: in proportion).
// The Ace of Clubs is often critical, which makes up for its lower power.
struct Value {
    s8 fighter;
    s16 weapon;
    s32 ownPrice, price;
    s16 ownPower, power;
};
constexpr Value kValues[] = {
    {kZero, 52, 4600, 500, 34, 34},     {kZero, 51, 0, 900, 10, 10},         {kZero, 54, 4600, 900, 35, 35},
    {kZero, 53, 4600, 1300, 36, 36},    {kZero, 58, 8200, 3000, 24, 24},     {kSpider, 75, 700, 500, 15, 15},
    {kSpider, 78, 700, 500, 13, 13},    {kSpider, 88, 3600, 4300, 29, 33},   {kSpider, 87, 3600, 5600, 25, 50},
    {kSpider, 90, 3600, 7500, 23, 60},  {kSpider, 89, 3600, 8800, 21, 75},   {kSpider, 91, 4900, 11000, 21, 90},
    {kMassimo, 101, 2000, 500, 19, 19}, {kMassimo, 103, 2600, 500, 20, 20},  {kMassimo, 102, 3500, 900, 30, 30},
    {kMarino, 133, 6000, 500, 42, 42},  {kMarino, 132, 4900, 1200, 24, 24},  {kCinnamon, 157, 3100, 500, 20, 20},
    {kAxl, 178, 5500, 500, 28, 28},     {kAxl, 186, 4300, 500, 40, 40},      {kAxl, 179, 5200, 900, 45, 45},
    {kAxl, 180, 7600, 3000, 36, 36},
};

// What the tables held before, in the order of the changes.
struct Cell {
    u32 addr;
    u8 size;
    s32 was;
};
std::vector<Cell> g_cells;
int g_selling = -1;      // the fighter whose weapons the shops sell now
s32 g_madeRoom = -1;     // the weapon that left a full row for one of them

template <class T>
void put(u32 addr, s32 value) {
    const s32 was = static_cast<T>(mem<T>(addr));
    if (was == value) return;
    g_cells.push_back({addr, sizeof(T), was});
    mem<T>(addr) = static_cast<T>(value);
}

bool can_use(s32 weapon, int fighter) {
    return mem<s16>(kWeapons + 44u * static_cast<u32>(weapon) + 24) & mem<s16>(kOwnerBit + 2u * static_cast<u32>(fighter));
}

bool sell(const Sold& s) {
    const u32 row = kShop + 64u * static_cast<u32>(s.chapter - 2);
    const auto at = [&](int i) { return row + 4u * static_cast<u32>(i); };
    int n = 0;
    while (n < kPlaces && mem<s32>(at(n)) >= 0) {
        if (mem<s32>(at(n)) == s.weapon) return false;  // (the randomizer's stock may hold it already)
        ++n;
    }
    if (n < kPlaces - 1) {
        put<s32>(at(n + 1), -1);
        put<s32>(at(n), s.weapon);
        return true;
    }
    // a full row (chapter 10): instead of the last weapon that neither the fighter nor X can use
    for (int i = n - 1; i >= 0; --i)
        if (const s32 id = mem<s32>(at(i)); !can_use(id, s.fighter) && !can_use(id, kX)) {
            put<s32>(at(i), s.weapon);
            g_madeRoom = id;
            return true;
        }
    return false;
}

s32 scaled(s32 now, s32 own, s32 value) {
    if (own <= 0 || now == own) return value;
    return std::max<s32>(1, static_cast<s32>(static_cast<s64>(now) * value / own));
}

}  // namespace

bool undo() {
    g_selling = g_madeRoom = -1;
    if (g_cells.empty()) return false;
    for (auto c = g_cells.rbegin(); c != g_cells.rend(); ++c) {
        if (c->size == 2) mem<s16>(c->addr) = static_cast<s16>(c->was);
        else mem<s32>(c->addr) = c->was;
    }
    g_cells.clear();
    return true;
}

void refresh() {
    const bool before = undo();
    const int run = challenge::chosen_fighter(), selling = challenge::solo_fighter();
    int values = 0;
    std::string stock;
    g_selling = selling;
    for (const Value& v : kValues) {
        if (v.fighter != run || !challenge::active()) continue;
        const u32 e = kWeapons + 44u * static_cast<u32>(v.weapon);
        put<s32>(e + 12, scaled(mem<s32>(e + 12), v.ownPrice, v.price));
        put<s16>(e + 16, mem<s16>(e + 16) & ~kNotForSale);
        if (v.power != v.ownPower)
            put<s16>(e + 26, std::min<s32>(scaled(mem<s16>(e + 26), v.ownPower, v.power), 999));
        ++values;
    }
    for (const Sold& s : kSold)
        if (s.fighter == selling && sell(s))
            stock += (stock.empty() ? "" : ", ") + std::to_string(s.weapon) + " in chapter " + std::to_string(s.chapter);
    if (values || !stock.empty())
        log_info("solo shop: the chosen fighter's weapons: %s; %d with the run's price or power",
                 stock.empty() ? "the original stock" : stock.c_str(), values);
    else if (before)
        log_info("solo shop: the original stock and values");
}

std::string spoiler(std::string (*name)(s32 item)) {
    std::string out;
    int chapter = 0;
    for (const Sold& s : kSold) {
        if (s.fighter != g_selling) continue;
        const u32 e = kWeapons + 44u * static_cast<u32>(s.weapon);
        out += s.chapter != chapter ? (out.empty() ? "chapter " : "\nchapter ") + std::to_string(s.chapter) + ": " : ", ";
        chapter = s.chapter;
        out += name(0x10000 | s.weapon) + " " + std::to_string(mem<s32>(e + 12)) + " (power " +
               std::to_string(mem<s16>(e + 26)) + ")";
    }
    if (out.empty()) return out;
    if (g_madeRoom >= 0) out += ", instead of " + name(0x10000 | g_madeRoom);
    return out + "\n";
}

}  // namespace solo_shop
