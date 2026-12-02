// randomizer.h: the tables, how they are drawn from a seed, where they are written and how a
// playthrough stays tied to its saves.
//
// The tables (all big-endian DOL data, read once at start before any game ran):
// - treasure boxes: the area table at 0x802BDD08 (field.h area_info), part type 2: 20-byte boxes
//   {s32 kind, f32 x, f32 z, s32 item, s16 flag}; make_itembox copies the item (+12) into the box
//   task when the area is built. Shuffled: kinds 0, 1, 2 and 4 with an item of category 0..6
//   (items, weapons, Force Metals, sub weapons, special items, Force Metal Energy, zenny); kind 3
//   is a hidden item of the GBA radar, -1 none, categories 7 (key items) and 8 (figures and files
//   of the viewers) stay. The chapter of a box is its stage (1..10, the story's order).
// - shops: four tables (items 0x80317080, weapons 0x80317300, sub weapons 0x80317580, Force Metals
//   0x80317800), 10 rows of 16 s32 ids ended by -1: rows 0..8 are chapters 2..10 (g_scenario - 2),
//   row 9 the special stock of the shops make_shop opens with its third argument set. A row keeps
//   its length; its ids come from all ids its table sells (so nothing that is not for sale shows
//   up), sorted; every item row keeps Cure One or Cure All.
// - prices: b_get_item_nedan (0x803263E8, 36 bytes, +12), b_get_wep_nedan (0x80345508, 44 bytes,
//   +12), b_get_sub_wep_nedan (0x80343868, 36 bytes, +12), b_get_fm_nedan (0x80324510, 84 bytes,
//   +16), each with "not for sale" (flag 4 of the u16 after the price); the shops buy and sell at
//   these prices.
// - enemy drops: the enemy data of battle/b_enc.arc (lexicon.h reads the table from the disc files;
//   set_arc loads it into g_enemyDat for every battle): the item codes of the two drops at +216 and
//   +220 (b_enemy_bonus; the chances at +200 / +204 stay with the enemy), shuffled among the enemies
//   that are no boss (kind 7 or an event battle's boss slot). The items that can be stolen stay.
//
// Every feature draws from its own random stream of the seed, so switching one feature off leaves
// the others' tables as they were. The random numbers are this file's own (splitmix64), so a seed
// gives the same tables on every build.
#include "platform/randomizer.h"

#include "common/dol.h"
#include "common/log.h"
#include "game/field.h"
#include "game/game.h"
#include "game/mdlware.h"
#include "game/memory.h"
#include "game/menu/menu.h"
#include "platform/discord_presence.h"
#include "platform/game_text.h"
#include "platform/host.h"
#include "platform/lexicon.h"
#include "platform/menu_ui.h"
#include "platform/overlay.h"
#include "platform/settings.h"

#include <imgui.h>

#include <algorithm>
#include <array>
#include <cctype>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <map>
#include <random>
#include <sstream>
#include <vector>

namespace randomizer {

const char* const kPresetNames[kPresetCount] = {"Light", "Standard", "Chaos"};

namespace {

namespace fs = std::filesystem;

constexpr u32 kAreaTable = 0x802BDD08u;
constexpr int kShopKinds = 4, kShopRows = 10, kShopSlots = 16;
constexpr u32 kShopTables[kShopKinds] = {0x80317080u, 0x80317300u, 0x80317580u, 0x80317800u};
const char* const kShopNames[kShopKinds] = {"Item shop", "Weapon shop", "Sub weapon shop", "Force Metal shop"};
constexpr int kShopCategory[kShopKinds] = {0, 1, 3, 2};  // the item code category of a shop's ids
struct PriceTable {
    u32 base, stride;
    int count;
    u32 price, flags;  // offsets: u32 price, u16 flags (4: not for sale)
    int category;
};
constexpr PriceTable kPriceTables[4] = {
    {0x803263E8u, 36, 32, 12, 16, 0},   // items
    {0x80345508u, 44, 200, 12, 16, 1},  // weapons
    {0x80343868u, 36, 57, 12, 16, 3},   // sub weapons
    {0x80324510u, 84, 93, 16, 20, 2},   // Force Metals
};
constexpr s32 kCureOne = 6, kCureAll = 7;  // the healing items an item shop keeps
constexpr u32 kEnemySize = 880;
constexpr u32 kDropItems = 216;             // two s32 item codes in an enemy's data
constexpr u32 kMasterSize = 0x1898;         // the master work area set_load_data copies
constexpr s32 kCardSlots = 0x4000;          // the first slot's offset in "RockmanX CM"
constexpr s32 kCardSlotSize = 0x2000;
constexpr const char* kCardFile = "RockmanX CM";
constexpr const char* kPrefix = "MMXCMR1";
constexpr const char* kAlphabet = "0123456789ABCDEFGHJKMNPQRSTVWXYZ";  // Crockford's base 32
constexpr int kCodeChars = 13;              // 60 bits of seed and options, 5 bits of check
constexpr u32 kOptionBits = 0x3Fu;          // the option bits this version knows (the rest are 0)
constexpr size_t kMaxSaves = 1000;          // records in save/randomizer/saves.txt

// ---------------------------------------------------------------- random numbers

struct Rng {
    u64 s;
    explicit Rng(u64 seed) : s(seed) {}
    u64 next() {
        u64 z = (s += 0x9E3779B97F4A7C15ull);
        z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull;
        z = (z ^ (z >> 27)) * 0x94D049BB133111EBull;
        return z ^ (z >> 31);
    }
    u32 below(u32 n) { return static_cast<u32>((next() >> 32) * n >> 32); }  // 0..n-1 (0 for n 0)
};

// One stream per feature (1 boxes, 2 shops, 3 prices, 4 drops).
Rng stream(u32 seed, u32 feature) { return Rng((static_cast<u64>(seed) << 32 | feature) ^ 0x4D4D58434D52ull); }

template <class T>
void shuffle(std::vector<T>& v, Rng& r) {
    for (size_t i = v.size(); i > 1; --i) std::swap(v[i - 1], v[r.below(static_cast<u32>(i))]);
}

u64 fnv64(const u8* p, size_t n) {
    u64 h = 0xCBF29CE484222325ull;
    for (size_t i = 0; i < n; ++i) h = (h ^ p[i]) * 0x100000001B3ull;
    return h;
}

// ---------------------------------------------------------------- the original tables

int category(s32 item) { return (item >> 16) & 0xF; }

struct Box {
    u32 addr;  // the box's 20 bytes
    s32 item;
    s16 stage, area, flag;
    s32 kind;
    int chapter;
};
std::vector<Box> g_boxes;  // the boxes the randomizer may change

s32 g_shopOrig[kShopKinds][kShopRows][kShopSlots];
int g_shopCount[kShopKinds][kShopRows];

struct Price {
    u32 addr;
    u32 value;
    int category, id;
};
std::vector<Price> g_prices;  // every price above 0 of a thing that is for sale

bool g_read = false;

void read_originals() {
    g_read = true;
    for (u32 stage = 0; stage < 12; ++stage)
        for (u32 area = 0; area < 32; ++area) {
            const u32 info = mem<u32>(kAreaTable + 4u * (32u * stage + area));
            if (!dol::contains(info) || !dol::contains(info + 44)) continue;
            const u32 parts = mem<u32>(info + 40);
            const s16 count = mem<s16>(info + 44);
            for (s16 p = 0; p < count && p < 64 && dol::contains(parts); ++p) {
                const u32 part = parts + 12u * static_cast<u32>(p);
                if (mem<s32>(part) != 2) continue;
                const u32 list = mem<u32>(part + 4);
                const s16 n = mem<s16>(part + 8);
                for (s16 k = 0; k < n && k < 64 && dol::contains(list); ++k) {
                    const u32 box = list + 20u * static_cast<u32>(k);
                    const s32 kind = mem<s32>(box), item = mem<s32>(box + 12);
                    const int cat = category(item);
                    if (kind == -1 || kind == 3 || item <= 0 || cat > 6 || (item & 0xFFFF) == 0) continue;
                    if (std::any_of(g_boxes.begin(), g_boxes.end(), [&](const Box& b) { return b.addr == box; }))
                        continue;
                    g_boxes.push_back({box, item, static_cast<s16>(stage), static_cast<s16>(area), mem<s16>(box + 16),
                                       kind, std::clamp(static_cast<int>(stage), 1, 10)});
                }
            }
        }
    for (int k = 0; k < kShopKinds; ++k)
        for (int r = 0; r < kShopRows; ++r) {
            for (int s = 0; s < kShopSlots; ++s) g_shopOrig[k][r][s] = mem<s32>(kShopTables[k] + 64u * r + 4u * s);
            int n = 0;  // (the row ends at its first -1)
            while (n < kShopSlots && g_shopOrig[k][r][n] >= 0) ++n;
            g_shopCount[k][r] = n;
        }
    for (const PriceTable& t : kPriceTables)
        for (int i = 1; i < t.count; ++i) {
            const u32 e = t.base + t.stride * static_cast<u32>(i);
            const u32 price = mem<u32>(e + t.price);
            if (price == 0 || (mem<u16>(e + t.flags) & 4)) continue;
            g_prices.push_back({e + t.price, price, t.category, i});
        }
    log_info("randomizer: %zu treasure boxes, %zu prices in main.dol", g_boxes.size(), g_prices.size());
}

// ---------------------------------------------------------------- the tables of a seed

struct Tables {
    std::vector<s32> boxes;  // per g_boxes
    s32 shops[kShopKinds][kShopRows][kShopSlots];
    std::vector<u32> prices;  // per g_prices
    std::vector<std::array<s32, 2>> drops, dropsOrig;  // per enemy id: the two drop item codes
};

Tables generate(const Options& o) {
    Tables t;
    // treasure boxes: shuffled; by chapter as random swaps that keep every item within one chapter of
    // the box it came from
    t.boxes.reserve(g_boxes.size());
    for (const Box& b : g_boxes) t.boxes.push_back(b.item);
    if (o.chests && !g_boxes.empty()) {
        Rng r = stream(o.seed, 1);
        const u32 n = static_cast<u32>(g_boxes.size());
        if (!o.chestsByChapter) {
            shuffle(t.boxes, r);
        } else {
            std::vector<int> from(n);  // the chapter of the box the item came from
            for (u32 i = 0; i < n; ++i) from[i] = g_boxes[i].chapter;
            for (u32 k = 0; k < 40 * n; ++k) {
                const u32 i = r.below(n), j = r.below(n);
                if (i == j || std::abs(from[i] - g_boxes[j].chapter) > 1 || std::abs(from[j] - g_boxes[i].chapter) > 1)
                    continue;
                std::swap(t.boxes[i], t.boxes[j]);
                std::swap(from[i], from[j]);
            }
        }
    }
    // shops
    std::memcpy(t.shops, g_shopOrig, sizeof(t.shops));
    if (o.shops) {
        Rng r = stream(o.seed, 2);
        for (int k = 0; k < kShopKinds; ++k) {
            std::vector<s32> pool;
            for (int row = 0; row < kShopRows; ++row)
                for (int s = 0; s < g_shopCount[k][row]; ++s) pool.push_back(g_shopOrig[k][row][s]);
            std::sort(pool.begin(), pool.end());
            pool.erase(std::unique(pool.begin(), pool.end()), pool.end());
            for (int row = 0; row < kShopRows; ++row) {
                const int n = std::min(g_shopCount[k][row], static_cast<int>(pool.size()));
                if (n <= 0) continue;
                std::vector<s32> p = pool;
                for (int i = 0; i < n; ++i) std::swap(p[static_cast<size_t>(i)], p[i + r.below(static_cast<u32>(p.size()) - i)]);
                p.resize(static_cast<size_t>(n));
                if (k == 0 && std::none_of(p.begin(), p.end(), [](s32 id) { return id == kCureOne || id == kCureAll; }))
                    p[r.below(static_cast<u32>(n))] = row < 3 ? kCureOne : (r.below(2) ? kCureAll : kCureOne);
                std::sort(p.begin(), p.end());
                for (int i = 0; i < n; ++i) t.shops[k][row][i] = p[static_cast<size_t>(i)];
            }
        }
    }
    // prices: +-N percent, round to 10 from 100 on
    t.prices.reserve(g_prices.size());
    for (const Price& p : g_prices) t.prices.push_back(p.value);
    const int pct = kPriceVariance[std::clamp(o.prices, 0, kPriceCount - 1)];
    if (pct > 0) {
        Rng r = stream(o.seed, 3);
        for (u32& v : t.prices) {
            const u64 factor = static_cast<u64>(100 - pct + static_cast<int>(r.below(static_cast<u32>(2 * pct + 1))));
            u64 x = (static_cast<u64>(v) * factor + 50) / 100;
            if (v >= 100) x = (x + 5) / 10 * 10;
            v = static_cast<u32>(std::max<u64>(x, 1));
        }
    }
    // enemy drops (the enemy table of the disc files; the bosses keep theirs)
    const int enemies = lexicon::enemy_count();
    t.drops.assign(static_cast<size_t>(enemies), {0, 0});
    std::vector<std::pair<int, int>> slots;  // (enemy, drop) that take part
    for (int id = 0; id < enemies; ++id) {
        lexicon::Loot l;
        if (!lexicon::loot(id, l)) continue;
        for (int s = 0; s < 2; ++s) {
            t.drops[static_cast<size_t>(id)][s] = l.item[s];
            const int cat = category(l.item[s]);
            if (!l.boss && l.rate[s] > 0 && l.item[s] > 0 && cat <= 4 && (l.item[s] & 0xFFFF) != 0)
                slots.emplace_back(id, s);
        }
    }
    t.dropsOrig = t.drops;
    if (o.drops && !slots.empty()) {
        Rng r = stream(o.seed, 4);
        std::vector<s32> items;
        for (const auto& [id, s] : slots) items.push_back(t.drops[static_cast<size_t>(id)][s]);
        shuffle(items, r);
        for (size_t i = 0; i < slots.size(); ++i) t.drops[static_cast<size_t>(slots[i].first)][slots[i].second] = items[i];
    }
    return t;
}

// ---------------------------------------------------------------- state

bool g_applied = false;  // the tables in memory differ from the originals
bool g_active = false;
Options g_options;
Tables g_tables;
std::string g_spoiler;

void write_tables(const Tables& t) {
    for (size_t i = 0; i < g_boxes.size() && i < t.boxes.size(); ++i) mem<s32>(g_boxes[i].addr + 12) = t.boxes[i];
    for (int k = 0; k < kShopKinds; ++k)
        for (int r = 0; r < kShopRows; ++r)
            for (int s = 0; s < g_shopCount[k][r]; ++s) mem<s32>(kShopTables[k] + 64u * r + 4u * s) = t.shops[k][r][s];
    for (size_t i = 0; i < g_prices.size() && i < t.prices.size(); ++i) mem<u32>(g_prices[i].addr) = t.prices[i];
}

void deactivate() {
    if (g_applied) {
        Options none;
        none.chests = none.shops = none.drops = false;
        none.prices = 0;
        write_tables(generate(none));
        g_applied = false;
    }
    g_active = false;
    g_spoiler.clear();
}

void activate(const Options& o) {
    if (!g_read) read_originals();
    g_tables = generate(o);
    write_tables(g_tables);
    g_applied = true;
    g_active = true;
    g_options = o;
}

// ---------------------------------------------------------------- names (the spoiler log)

std::string item_name(s32 item) {
    const int cat = category(item), idx = item & 0xFFFF;
    if (cat == 5) return std::to_string(idx) + " Force Metal Energy";
    if (cat == 6) return std::to_string(idx) + " zenny";
    static const char* const dics[9] = {"namitem", "nambuki", "namforce", "namsubw", "namspitm",
                                        nullptr,   nullptr,   "namkey",   "namomake"};
    std::string s = cat < 9 && dics[cat] ? game_text::entry(0, dics[cat], idx) : std::string();
    if (s.empty()) {
        char b[24];
        std::snprintf(b, sizeof(b), "item %05X", static_cast<unsigned>(item));
        s = b;
    }
    return s;
}

u32 price_of(const Tables& t, int cat, int id) {
    for (size_t i = 0; i < g_prices.size(); ++i)
        if (g_prices[i].category == cat && g_prices[i].id == id) return t.prices[i];
    return 0;
}

std::string options_text(const Options& o) {
    std::string s = "Treasure boxes: ";
    s += !o.chests ? "unchanged" : o.chestsByChapter ? "shuffled with the same or a neighbouring chapter" : "shuffled";
    s += "\nShops: ";
    s += o.shops ? "drawn anew" : "unchanged";
    s += "\nPrices: ";
    s += o.prices > 0 ? "within +-" + std::to_string(kPriceVariance[std::clamp(o.prices, 0, 3)]) + " %" : "unchanged";
    s += "\nEnemy drops: ";
    s += o.drops ? "shuffled (bosses keep theirs)" : "unchanged";
    return s + "\n";
}

fs::path dir() { return host_save_dir() / "randomizer"; }

std::string utf8(const fs::path& p) {
    const std::u8string s = p.u8string();
    return std::string(s.begin(), s.end());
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

std::string spoiler_text(const Options& o, const Tables& t) {
    std::ostringstream s;
    s << "Mega Man X Command Mission - randomizer spoiler log\n\nFlags: " << encode(o) << "\nSeed: " << o.seed << "\n"
      << options_text(o);
    if (o.chests) {
        s << "\n== Treasure boxes (chapter, place: item, originally)\n";
        for (size_t i = 0; i < g_boxes.size(); ++i) {
            const Box& b = g_boxes[i];
            std::string where = discord_presence::location(b.stage, b.area);
            if (where.empty()) where = "stage " + std::to_string(b.stage) + " area " + std::to_string(b.area);
            s << "ch " << b.chapter << "  " << where << " (box " << b.flag << "): " << item_name(t.boxes[i]);
            if (t.boxes[i] != b.item) s << "  (was " << item_name(b.item) << ")";
            s << "\n";
        }
    }
    if (o.shops || o.prices > 0) {
        s << "\n== Shops (price in zenny)\n";
        for (int k = 0; k < kShopKinds; ++k)
            for (int r = 0; r < kShopRows; ++r) {
                if (g_shopCount[k][r] <= 0) continue;
                s << kShopNames[k] << ", " << (r < 9 ? "chapter " + std::to_string(r + 2) : std::string("special stock"))
                  << ":";
                for (int i = 0; i < g_shopCount[k][r]; ++i) {
                    const s32 id = t.shops[k][r][i];
                    s << (i ? ", " : " ") << item_name(kShopCategory[k] << 16 | id) << " "
                      << price_of(t, kShopCategory[k], id);
                }
                s << "\n";
            }
    }
    if (o.drops) {
        s << "\n== Enemy drops (chance: item, originally)\n";
        for (size_t id = 0; id < t.drops.size(); ++id) {
            lexicon::Loot l;
            if (!lexicon::loot(static_cast<int>(id), l) || (l.rate[0] <= 0 && l.rate[1] <= 0)) continue;
            std::string name = discord_presence::game_name(discord_presence::NameList::kEnemies, static_cast<int>(id), 0);
            if (name.empty()) continue;
            s << name << " (No. " << id << ")" << (l.boss ? ", boss" : "") << ":";
            for (int k = 0; k < 2; ++k) {
                if (l.rate[k] <= 0 || t.drops[id][k] <= 0) continue;
                s << " " << l.rate[k] << " %: " << item_name(t.drops[id][k]);
                if (t.drops[id][k] != t.dropsOrig[id][k]) s << " (was " << item_name(t.dropsOrig[id][k]) << ")";
                s << ";";
            }
            s << "\n";
        }
    }
    return s.str();
}

// The tables as numbers (--randomizer-tables: two runs of one seed must write the same file).
std::string tables_text(const Options& o, const Tables& t) {
    std::ostringstream s;
    char b[96];
    s << "flags " << encode(o) << "\n";
    for (size_t i = 0; i < g_boxes.size(); ++i) {
        std::snprintf(b, sizeof(b), "box %08X %05X %05X\n", g_boxes[i].addr, static_cast<unsigned>(g_boxes[i].item),
                      static_cast<unsigned>(t.boxes[i]));
        s << b;
    }
    for (int k = 0; k < kShopKinds; ++k)
        for (int r = 0; r < kShopRows; ++r) {
            s << "shop " << k << " " << r << ":";
            for (int i = 0; i < g_shopCount[k][r]; ++i) s << " " << t.shops[k][r][i];
            s << "\n";
        }
    for (size_t i = 0; i < g_prices.size(); ++i) {
        std::snprintf(b, sizeof(b), "price %08X %u %u\n", g_prices[i].addr, g_prices[i].value, t.prices[i]);
        s << b;
    }
    for (size_t id = 0; id < t.drops.size(); ++id)
        for (int k = 0; k < 2; ++k) {
            std::snprintf(b, sizeof(b), "drop %zu %d %05X %05X\n", id, k, static_cast<unsigned>(t.dropsOrig[id][k]),
                          static_cast<unsigned>(t.drops[id][k]));
            s << b;
        }
    return s.str();
}

// ---------------------------------------------------------------- saves of a playthrough

// save/randomizer/saves.txt: "<FNV-1a 64 of the saved master work area> <order> <flags>" per line,
// one for every save a randomized game made (memory card slot, quick save, autosave).
struct SaveRecord {
    u64 order = 0;
    std::string flags;
};
std::map<u64, SaveRecord> g_saves;
bool g_savesRead = false;
u64 g_order = 0;

fs::path saves_path() { return dir() / "saves.txt"; }

void read_saves() {
    if (g_savesRead) return;
    g_savesRead = true;
    std::ifstream f(saves_path());
    std::string line;
    while (std::getline(f, line)) {
        unsigned long long hash = 0, order = 0;
        char flags[64] = {};
        if (std::sscanf(line.c_str(), "%llx %llu %63s", &hash, &order, flags) != 3) continue;
        g_saves[hash] = {order, flags};
        g_order = std::max<u64>(g_order, order);
    }
}

void remember(const u8* master, const char* what) {
    if (!g_active) return;
    read_saves();
    const u64 hash = fnv64(master, kMasterSize);
    g_saves[hash] = {++g_order, active_flags()};
    while (g_saves.size() > kMaxSaves) {
        auto oldest = g_saves.begin();
        for (auto it = g_saves.begin(); it != g_saves.end(); ++it)
            if (it->second.order < oldest->second.order) oldest = it;
        g_saves.erase(oldest);
    }
    std::string text;
    char b[48];
    for (const auto& [h, r] : g_saves) {
        std::snprintf(b, sizeof(b), "%016llX %llu ", static_cast<unsigned long long>(h),
                      static_cast<unsigned long long>(r.order));
        text += b + r.flags + "\n";
    }
    std::string error;
    if (!write_text(saves_path(), text, error)) log_warn("randomizer: %s", error.c_str());
    else log_info("randomizer: %s of %s recorded (%016llX)", what, active_flags().c_str(), static_cast<unsigned long long>(hash));
}

// ---------------------------------------------------------------- test switches

std::string g_testFlags;   // --randomizer FLAGS
size_t g_testBox = 0;  // the next frame of --test-randomizer-box

// --test-randomizer-box F[,F...]: after frame F the boxes of the area are logged with their items, and
// X stands next to the first closed one (the input script dashes into it).
void test_box() {
    const std::vector<int>& frames = host_config().testRandomizerBox;
    if (g_testBox >= frames.size() || host_frame_count() < static_cast<u32>(frames[g_testBox])) return;
    ++g_testBox;
    if (!g_read) read_originals();
    bool placed = false;
    constexpr u32 kTaskPool = 0x80481678u;  // gclib.cpp g_taskPool: [0] list head (as achievements.cpp walks it)
    constexpr u32 kTaskPoolEnd = kTaskPool + 256u * sizeof(task_st);
    const auto in_pool = [](const task_st* t) {
        const std::uintptr_t a = reinterpret_cast<std::uintptr_t>(t);
        return a >= kTaskPool && a < kTaskPoolEnd;
    };
    const task_st* const end = reinterpret_cast<const task_st*>(static_cast<std::uintptr_t>(0xFFFFFFFFu));
    task_st* t = G<task_st>(kTaskPool).next;
    for (int count = 0; count < 256 && in_pool(t) && t->next != end; ++count, t = t->next) {
        if (t->prio != 0x24260000u) continue;  // itembox (and gba_itembox, whose +150 is no box flag)
        const s16 flag = t->at<s16>(150);
        for (size_t i = 0; i < g_boxes.size(); ++i) {
            const Box& b = g_boxes[i];
            if (b.stage != g_stage || b.area != g_area || b.flag != flag) continue;
            const s32 item = t->at<s32>(220);
            log_info("randomizer: test: box %d of %s holds %s (originally %s), %s", flag,
                     discord_presence::location(g_stage, g_area).c_str(), item_name(item).c_str(),
                     item_name(b.item).c_str(), t->mode == 0 ? "closed" : "open");
            if (t->mode != 0 || placed) continue;
            const f32 x = t->at<f32>(60) + 700.0f, z = t->at<f32>(68);
            f32 y = 0.0f;
            if (clg_floor_check(x, z, &y, nullptr, nullptr)) {
                g_plX = x;
                g_plZ = z;
                placed = true;
                log_info("randomizer: test: X placed next to box %d", flag);
            }
        }
    }
}

// --test-randomizer-shop F[:KIND]: after frame F a shop of KIND opens over the field as a shop
// keeper's script opens it (make_shop; its stock is the chapter's row), and its stock is logged.
void test_shop() {
    const HostConfig& c = host_config();
    static bool done = false;
    if (done || c.testRandomizerShop < 0 || host_frame_count() < static_cast<u32>(c.testRandomizerShop)) return;
    done = true;
    constexpr u32 kTaskPool = 0x80481678u;
    task_st* t = G<task_st>(kTaskPool).next;
    for (int n = 0; n < 256 && t && t->prio != 0x24000000u; ++n) t = t->next;  // gamemain
    if (!t || t->prio != 0x24000000u) {
        log_warn("randomizer: test: no game running for the shop");
        return;
    }
    const int k = c.testRandomizerShopKind, row = g_scenario - 2;
    std::string stock;
    for (int s = 0; row >= 0 && row < kShopRows && s < g_shopCount[k][row]; ++s) {
        const s32 id = mem<s32>(kShopTables[k] + 64u * row + 4u * s);
        stock += (s ? ", " : "") + item_name(kShopCategory[k] << 16 | id) + " " +
                 std::to_string(price_of(g_active ? g_tables : generate(Options{0, false, false, false, 0, false}),
                                         kShopCategory[k], id));
    }
    log_info("randomizer: test: %s of chapter %d opens: %s", kShopNames[k], g_scenario, stock.c_str());
    make_shop(t, static_cast<s16>(k), 0);
}

}  // namespace

// ---------------------------------------------------------------- options

Options preset(Preset p, u32 seed) {
    Options o;
    o.seed = seed;
    switch (p) {
    case Preset::Light:
        o.shops = false;
        o.prices = 0;
        o.drops = false;
        break;
    case Preset::Standard: break;
    case Preset::Chaos:
        o.chestsByChapter = false;
        o.prices = 3;
        break;
    }
    return o;
}

int preset_of(const Options& o) {
    for (int p = 0; p < kPresetCount; ++p)
        if (preset(static_cast<Preset>(p), o.seed) == o) return p;
    return -1;
}

namespace {
u32 option_bits(const Options& o) {
    return (o.chests ? 1u : 0u) | (o.chestsByChapter ? 2u : 0u) | (o.shops ? 4u : 0u) |
           static_cast<u32>(std::clamp(o.prices, 0, 3)) << 3 | (o.drops ? 32u : 0u);
}
u32 check_of(u64 payload) { return static_cast<u32>(fnv64(reinterpret_cast<const u8*>(&payload), 8) % 32); }
}  // namespace

std::string encode(const Options& o) {
    const u64 payload = static_cast<u64>(option_bits(o)) << 32 | o.seed;  // 60 bits (28 of options)
    char c[kCodeChars];
    for (int i = 0; i < 12; ++i) c[i] = kAlphabet[(payload >> (55 - 5 * i)) & 31];
    c[12] = kAlphabet[check_of(payload)];
    std::string s = kPrefix;
    for (int i = 0; i < kCodeChars; ++i) {
        if (i % 5 == 0) s += '-';
        s += c[i];
    }
    return s;
}

bool decode(const std::string& text, Options& out, std::string& error) {
    std::string s;
    for (const char ch : text) {
        const char u = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
        if (u == ' ' || u == '-' || u == '_' || u == '\t' || u == '\r' || u == '\n') continue;
        s += u;
    }
    if (s.empty()) {
        out = preset(Preset::Standard, 0);
        return true;
    }
    if (s.rfind("MMXCMR", 0) != 0) {
        error = "Not a randomizer code (it starts with MMXCMR1).";
        return false;
    }
    if (s.rfind(kPrefix, 0) != 0) {
        error = "This code was made by another version of the randomizer.";
        return false;
    }
    s.erase(0, std::strlen(kPrefix));
    if (s.size() != kCodeChars) {
        error = s.size() < kCodeChars ? "The code is too short." : "The code is too long.";
        return false;
    }
    u64 payload = 0;
    u32 check = 0;
    for (int i = 0; i < kCodeChars; ++i) {
        char ch = s[static_cast<size_t>(i)];
        if (ch == 'O') ch = '0';
        if (ch == 'I' || ch == 'L') ch = '1';
        const char* at = std::strchr(kAlphabet, ch);
        if (!at || !ch) {
            error = std::string("The code holds a character that cannot be in it: ") + s[static_cast<size_t>(i)];
            return false;
        }
        const u32 v = static_cast<u32>(at - kAlphabet);
        if (i < 12) payload |= static_cast<u64>(v) << (55 - 5 * i);
        else check = v;
    }
    if (check != check_of(payload)) {
        error = "The code is mistyped (its check character does not match).";
        return false;
    }
    const u32 bits = static_cast<u32>(payload >> 32);
    if (bits & ~kOptionBits) {
        error = "This code uses options of a newer version of the randomizer.";
        return false;
    }
    Options o;
    o.seed = static_cast<u32>(payload);
    o.chests = bits & 1;
    o.chestsByChapter = (bits & 2) != 0;
    o.shops = (bits & 4) != 0;
    o.prices = static_cast<int>(bits >> 3 & 3);
    o.drops = (bits & 32) != 0;
    out = o;
    return true;
}

u32 seed_from_text(const std::string& text) {
    std::string s;
    for (const char c : text)
        if (c != ' ' && c != '\t') s += c;
    if (s.empty()) return 0;
    if (s.size() <= 10 && std::all_of(s.begin(), s.end(), [](char c) { return c >= '0' && c <= '9'; })) {
        const unsigned long long n = std::stoull(s);
        if (n >= 1 && n <= 0xFFFFFFFFull) return static_cast<u32>(n);
    }
    u32 h = 2166136261u;
    for (const char c : text) h = (h ^ static_cast<u8>(c)) * 16777619u;
    return h ? h : 1;
}

Options options_from_settings() {
    const HostConfig& c = host_config();
    Options o;
    o.seed = seed_from_text(c.randomizerSeed);
    o.chests = c.randomizerChests != 0;
    o.chestsByChapter = c.randomizerChests != 2;
    o.shops = c.randomizerShops;
    o.prices = 0;
    for (int i = 0; i < kPriceCount; ++i)
        if (kPriceVariance[i] == c.randomizerPrices) o.prices = i;
    o.drops = c.randomizerDrops;
    return o;
}

void options_to_settings(const Options& o, bool testOnly) {
    const auto put = [testOnly](const char* key, const std::string& v) {
        if (testOnly) settings::apply(key, v);
        else settings::set(key, v);
    };
    put("randomizer_seed", o.seed ? std::to_string(o.seed) : std::string());
    put("randomizer_chests", !o.chests ? "off" : o.chestsByChapter ? "chapter" : "anywhere");
    put("randomizer_shops", o.shops ? "1" : "0");
    put("randomizer_prices", std::to_string(kPriceVariance[std::clamp(o.prices, 0, kPriceCount - 1)]));
    put("randomizer_drops", o.drops ? "1" : "0");
}

// ---------------------------------------------------------------- hooks

namespace {
// --test-randomizer-codes: encode and decode round trips and the errors a mistyped code gives.
void test_codes() {
    int failed = 0, cases = 0;
    const auto expect = [&](bool ok, const char* what) {
        ++cases;
        if (!ok) {
            ++failed;
            log_warn("randomizer: test: codes: %s failed", what);
        }
    };
    Rng r(1);
    int caught = 0, typos = 0;
    for (int i = 0; i < 500; ++i) {
        Options o;
        o.seed = static_cast<u32>(r.next());
        if (i == 0) o.seed = 0;
        if (i == 1) o.seed = 0xFFFFFFFFu;
        o.chests = r.below(2);
        o.chestsByChapter = r.below(2);
        o.shops = r.below(2);
        o.prices = static_cast<int>(r.below(4));
        o.drops = r.below(2);
        const std::string code = encode(o);
        Options back;
        std::string error;
        expect(code.size() == 8 + 13 + 2 && decode(code, back, error) && back == o, "round trip");
        std::string loose;  // lower case, spaces instead of dashes, O / I / L for 0 / 1
        for (size_t k = 0; k < code.size(); ++k) {
            char d = static_cast<char>(std::tolower(static_cast<unsigned char>(code[k])));
            if (d == '-') d = ' ';
            if (d == '0' && k > 7) d = 'o';
            if (d == '1' && k > 7) d = 'l';
            loose += d;
        }
        expect(decode(loose, back, error) && back == o, "lower case, spaces, O and L");
        std::string typo = code;  // one character of the 13 changed
        const size_t at = 8 + r.below(15);
        if (typo[at] != '-') {
            typo[at] = typo[at] == 'A' ? 'B' : 'A';
            ++typos;
            if (!decode(typo, back, error)) ++caught;  // (a typo that still decodes gives other tables)
        }
    }
    expect(caught * 100 >= typos * 90, "a changed character is caught");
    Options o;
    std::string error;
    expect(decode("", o, error) && o == preset(Preset::Standard, 0), "empty text");
    expect(!decode("MMXCMR2-00000-00000-000", o, error), "another version");
    expect(!decode("HELLO", o, error), "not a code");
    expect(!decode("MMXCMR1-00000-00000", o, error), "too short");
    expect(!decode("MMXCMR1-00000-00000-0000", o, error), "too long");
    expect(!decode("MMXCMR1-00000-00000-00U", o, error), "a character outside the alphabet");
    {  // an option bit this version does not know
        const u64 payload = static_cast<u64>(0x40u) << 32 | 7u;
        std::string code = kPrefix;
        for (int i = 0; i < 12; ++i) {
            if (i % 5 == 0) code += '-';
            code += kAlphabet[(payload >> (55 - 5 * i)) & 31];
        }
        code += kAlphabet[check_of(payload)];
        expect(!decode(code, o, error) && error.find("newer") != std::string::npos, "newer options");
    }
    expect(seed_from_text("12345") == 12345u && seed_from_text(" 4294967295 ") == 4294967295u, "number seeds");
    expect(seed_from_text("") == 0 && seed_from_text("Mega Man") != 0 && seed_from_text("0") != 0, "text seeds");
    for (int p = 0; p < kPresetCount; ++p) expect(preset_of(preset(static_cast<Preset>(p), 99)) == p, "presets");
    log_info("randomizer: test: codes: %d of %d checks passed (%d of %d typos caught); e.g. %s", cases - failed, cases,
             caught, typos, encode(preset(Preset::Standard, 12345)).c_str());
}
}  // namespace

void init() {
    const HostConfig& c = host_config();
    read_originals();  // (main.dol's tables before any game ran)
    if (c.testRandomizerCodes) test_codes();
    if (!c.testRandomizerFlags.empty()) {
        Options o;
        std::string error;
        bool ok = decode(c.testRandomizerFlags, o, error);
        if (!ok && seed_from_text(c.testRandomizerFlags) && c.testRandomizerFlags.rfind("MMXCMR", 0) != 0) {
            o = preset(Preset::Standard, seed_from_text(c.testRandomizerFlags));  // (a plain seed: Standard)
            ok = true;
        }
        if (ok) {
            options_to_settings(o, true);
            settings::apply("randomizer", "1");
            g_testFlags = encode(o);
            log_info("randomizer: test switch: the next new game is %s", g_testFlags.c_str());
        } else {
            log_warn("randomizer: --randomizer %s: %s", c.testRandomizerFlags.c_str(), error.c_str());
        }
    }
    if (!c.testRandomizerTables.empty()) {
        Options o = options_from_settings();
        const Tables t = generate(o);
        std::string error;
        if (write_text(c.testRandomizerTables, tables_text(o, t), error))
            log_info("randomizer: test: the tables of %s written to %s", encode(o).c_str(), c.testRandomizerTables.c_str());
        else
            log_warn("randomizer: test: %s", error.c_str());
    }
}

void frame() {
    test_box();
    test_shop();
}

void new_game() {
    if (!host_config().randomizer) {
        if (g_active || g_applied) log_info("randomizer: new game without randomizer: original tables");
        deactivate();
        return;
    }
    Options o = options_from_settings();
    if (o.seed == 0) {
        // a new seed: the clock and the system's random device
        std::random_device rd;
        const u64 t = static_cast<u64>(std::chrono::high_resolution_clock::now().time_since_epoch().count());
        o.seed = static_cast<u32>(rd() ^ t ^ (t >> 32));
        if (o.seed == 0) o.seed = 1;
    }
    activate(o);
    const std::string flags = encode(o);
    std::string error;
    const fs::path spoiler = dir() / (std::to_string(o.seed) + ".txt");
    if (write_text(spoiler, spoiler_text(o, g_tables), error)) g_spoiler = utf8(spoiler);
    else log_warn("randomizer: %s", error.c_str());
    log_info("randomizer: new game randomized: %s (spoiler log %s)", flags.c_str(), g_spoiler.c_str());
    overlay::notify("Randomized game: %s", flags.c_str());
}

void title() {
    if (g_active || g_applied) log_info("randomizer: title: original tables");
    deactivate();
}

void loaded(const u8* master) {
    if (!g_read) read_originals();
    read_saves();
    const u64 hash = fnv64(master, kMasterSize);
    const auto it = g_saves.find(hash);
    if (it != g_saves.end()) {
        Options o;
        std::string error;
        if (decode(it->second.flags, o, error)) {
            activate(o);
            g_spoiler = utf8(dir() / (std::to_string(o.seed) + ".txt"));
            log_info("randomizer: the loaded save is randomized: %s", encode(o).c_str());
            return;
        }
        log_warn("randomizer: the record of the loaded save is damaged (%s): original tables", error.c_str());
    }
    if (g_active || g_applied) log_info("randomizer: the loaded save is not randomized: original tables");
    deactivate();
}

void card_written(const std::string& file, s32 offset, const void* data, s32 length) {
    if (!g_active || file != kCardFile || length < static_cast<s32>(kMasterSize) || offset < kCardSlots ||
        (offset - kCardSlots) % kCardSlotSize != 0)
        return;
    std::vector<u8> master(static_cast<const u8*>(data), static_cast<const u8*>(data) + kMasterSize);
    for (u8& b : master) b ^= 0x5A;
    const std::string what = "memory card slot " + std::to_string((offset - kCardSlots) / kCardSlotSize + 1);
    remember(master.data(), what.c_str());
}

void quick_saved(int slot, const u8* image) {
    if (!g_active) return;
    std::vector<u8> master(image, image + kMasterSize);
    for (u8& b : master) b ^= 0x5A;
    remember(master.data(), slot == 1 ? "autosave" : "quick save");
}

void battle_data_loaded() {
    if (!g_active || !g_options.drops || !g_enemyDat) return;
    const s32 count = std::min<s32>(g_enemyDatCount, static_cast<s32>(g_tables.drops.size()));
    int changed = 0;
    for (s32 id = 0; id < count; ++id)
        for (int k = 0; k < 2; ++k) {
            u8* p = g_enemyDat + kEnemySize * static_cast<u32>(id) + kDropItems + 4u * static_cast<u32>(k);
            const s32 now = static_cast<s32>(rd32(p));
            const s32 want = g_tables.drops[static_cast<size_t>(id)][k];
            if (now == g_tables.dropsOrig[static_cast<size_t>(id)][k] && now != want) {
                wr32(p, static_cast<u32>(want));
                ++changed;
            }
        }
    log_info("randomizer: battle data loaded: %d enemy drops set", changed);
}

bool active() { return g_active; }
const Options& active_options() { return g_options; }
std::string active_flags() { return g_active ? encode(g_options) : std::string(); }
std::string spoiler_path() { return g_spoiler; }

// ---------------------------------------------------------------- the Extras tab

void draw_extras() {
    using namespace menu_ui;
    HostConfig& c = host_config();
    ImGui::PushTextWrapPos(0.0f);
    ImGui::TextDisabled("Shuffles what the treasure boxes hold, what the shops sell and for how much, and what "
                        "enemies drop. Chosen here for the next new game; a randomized game stays randomized in its "
                        "saves, every other game is the original. Key items, the radar's hidden treasures, the "
                        "viewers' collectibles, story items and the bosses' drops stay as they are.");
    if (g_active) {
        ImGui::Text("This game: randomized, %s", active_flags().c_str());
        ImGui::TextDisabled("Spoiler log: save/randomizer/%u.txt", g_options.seed);
    } else {
        ImGui::TextDisabled("This game: not randomized.");
    }
    ImGui::PopTextWrapPos();
    Options o = options_from_settings();
    if (begin_options("randomizer")) {
        const char* onTip = "Randomizes the next new game (also a New Game+). Games already started keep what they "
                            "are.";
        row("Next new game", onTip);
        if (ImGui::Checkbox("Randomize##randomizer", &c.randomizer)) settings::changed("randomizer");
        tip(onTip);
        ImGui::BeginDisabled(!c.randomizer);
        const char* presetTip = "Light: treasure boxes only, within their chapter. Standard: boxes within their "
                                "chapter, shops, prices +-10 %, enemy drops. Chaos: boxes from anywhere, shops, "
                                "prices +-50 %, enemy drops.";
        row("Preset", presetTip);
        const int current = preset_of(o);
        static const char* const presetItems[] = {"Light", "Standard", "Chaos", "Custom"};
        int sel = current < 0 ? 3 : current;
        if (combo("##rpreset", sel, presetItems, 4, presetTip) && sel < 3)
            options_to_settings(preset(static_cast<Preset>(sel), o.seed), false);
        const char* boxTip = "What the treasure boxes hold is shuffled among the boxes; \"chapter\" keeps every item "
                             "within one chapter of where it was.";
        row("Treasure boxes", boxTip);
        static const char* const boxItems[] = {"Unchanged", "Shuffled within the chapter", "Shuffled anywhere"};
        if (combo("##rchests", c.randomizerChests, boxItems, 3, boxTip)) settings::changed("randomizer_chests");
        const char* shopTip = "Every shop sells as many things as before, drawn from everything its kind of shop "
                              "sells in the game; every item shop keeps Cure One or Cure All.";
        row("Shop inventories", shopTip);
        if (ImGui::Checkbox("##rshops", &c.randomizerShops)) settings::changed("randomizer_shops");
        tip(shopTip);
        const char* priceTip = "Every price of items, weapons, sub weapons and Force Metals within this range.";
        row("Prices", priceTip);
        static const char* const priceItems[] = {"Unchanged", "+-10 %", "+-25 %", "+-50 %"};
        int p = o.prices;
        if (combo("##rprices", p, priceItems, kPriceCount, priceTip)) {
            c.randomizerPrices = kPriceVariance[p];
            settings::changed("randomizer_prices");
        }
        const char* dropTip = "The items enemies drop are shuffled among the enemies; each keeps its chance. Bosses "
                              "keep their drops.";
        row("Enemy drops", dropTip);
        if (ImGui::Checkbox("##rdrops", &c.randomizerDrops)) settings::changed("randomizer_drops");
        tip(dropTip);
        const char* seedTip = "A number or any text. Empty: a new seed for every new game. The same seed and options "
                              "give the same game.";
        row("Seed", seedTip);
        static char seedBuf[64] = {};
        static bool seedEditing = false;
        if (!seedEditing) std::snprintf(seedBuf, sizeof(seedBuf), "%s", c.randomizerSeed.c_str());
        if (ImGui::InputTextWithHint("##rseed", "new seed every game", seedBuf, sizeof(seedBuf))) {
            c.randomizerSeed = seedBuf;
            settings::changed("randomizer_seed");
        }
        seedEditing = ImGui::IsItemActive();
        tip(seedTip);
        const char* codeTip = "The seed and the options as one code to share; paste a code to take its seed and "
                              "options.";
        row("Code", codeTip);
        static char codeBuf[64] = {};
        static bool codeEditing = false;
        static std::string codeError;
        if (!codeEditing && codeError.empty()) std::snprintf(codeBuf, sizeof(codeBuf), "%s", encode(o).c_str());
        if (ImGui::InputText("##rcode", codeBuf, sizeof(codeBuf))) codeError.clear();
        codeEditing = ImGui::IsItemActive();
        tip(codeTip);
        ImGui::SameLine();
        if (ImGui::Button("Use code")) {
            Options in;
            if (decode(codeBuf, in, codeError)) {
                options_to_settings(in, false);
                codeError.clear();
            }
        }
        if (o.seed == 0 && codeError.empty()) {
            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(1);
            ImGui::TextDisabled("(the seed is chosen when the game starts)");
        }
        if (!codeError.empty()) warning_row(codeError.c_str());
        ImGui::EndDisabled();
        ImGui::EndTable();
    }
    ImGui::PushTextWrapPos(0.0f);
    ImGui::TextDisabled("Enemy strength, EXP and zenny: Gameplay tab, Difficulty. The spoiler log of a randomized game "
                        "is written to save/randomizer/<seed>.txt when it starts.");
    ImGui::PopTextWrapPos();
}

void reset_settings() {
    for (const char* key : {"randomizer", "randomizer_seed", "randomizer_chests", "randomizer_shops", "randomizer_prices",
                            "randomizer_drops"})
        settings::reset(key);
}

}  // namespace randomizer
