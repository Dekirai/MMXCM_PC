// tank_finds.h: what the boxes of Tank Energy and Tank Parts hold in a run with the rule No Sub Tanks.
#include "platform/tank_finds.h"

#include "common/log.h"
#include "game/field.h"
#include "game/game.h"
#include "game/gimmick.h"
#include "game/mdlware.h"
#include "game/memory.h"
#include "game/pickups.h"
#include "platform/challenge.h"
#include "platform/discord_presence.h"
#include "platform/randomizer.h"
#include "platform/solo_finds.h"

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <set>
#include <vector>

namespace tank_finds {
namespace {

constexpr u32 kKind = 0, kItem = 12, kFlag = 16;  // of a box's 20 bytes {s32 kind, f32 x, f32 z, s32 item, s16 flag}
constexpr s32 kBlue = 0;
constexpr s32 kTankParts = 0x4000B;
constexpr s32 kZenny = 0x60000, kMetalEnergy = 0x50000, kThing = 0x00000;  // item codes: the kind (the id below it)
constexpr u32 kItemTable = 0x803263E8u, kItemSize = 36;  // +12 the price, +16 bit 0: the field menu can use it
constexpr u32 kDearest = 5000;    // an item of this price or more is never given
constexpr int kChapters = 10;
constexpr size_t kFewest = 4;     // different things a chapter's boxes are dealt from
// One more box of Tank Parts, which is no part of pickups(): the Rare Item Storage Room's (chapter 4). script04
// (set_houmotu) writes the room's five records anew whenever X enters, by the number of the door; this is what the
// fifth holds behind door 21, and only there it has this flag.
constexpr Pickup kRoom{4, 14, 1414, false, 0x802FA590u};
constexpr s32 kPink = 2;

std::vector<s32> g_pool[kChapters + 1];  // what the blue boxes of a chapter hold, each as often as they do

bool is_tank(s32 item) { return (item >= 0x40001 && item <= 0x40005) || item == kTankParts; }

int chapter_of(const Pickup& p) { return std::clamp<int>(p.stage, 1, kChapters); }

// Whether this record is the box's now (the one of the room: only behind its door).
bool in_table(const Pickup& p) {
    return p.box != kRoom.box || (mem<s16>(p.box + kFlag) == kRoom.flag && mem<s32>(p.box + kKind) != -1);
}

// The boxes with Tank Energy or Tank Parts, as the tables are now, and last (so that the others keep their bits and
// what they are dealt) the one of the room.
std::vector<Pickup> tank_boxes() {
    std::vector<Pickup> out;
    std::set<u32> seen;
    for (const Pickup& p : pickups())
        if (!p.hidden && is_tank(mem<s32>(p.box + kItem)) && seen.insert(p.box).second) out.push_back(p);
    out.push_back(kRoom);
    return out;
}

// The rules that make things useless.
constexpr u32 kUselessBy = 1u << challenge::kNoShopping | 1u << challenge::kNoForceMetals | 1u << challenge::kNoBattleItems;

// Whether a run with these rules can do something with it.
bool of_use(s32 item, u32 rules) {
    const auto rule = [rules](challenge::Rule r) { return (rules >> r & 1u) != 0; };
    switch (item & 0xF0000) {
    case kZenny: return !rule(challenge::kNoShopping);
    case kMetalEnergy: return !rule(challenge::kNoForceMetals);
    default:
        return !rule(challenge::kNoBattleItems) ||
               (mem<s16>(kItemTable + kItemSize * static_cast<u32>(item & 0xFFFF) + 16) & 1);
    }
}

// What a chapter's boxes are dealt from: its own, and where that leaves only a few different things the chapters'
// before it too (then the ones after it).
std::vector<s32> pool_of(int chapter, u32 rules) {
    std::vector<s32> out;
    std::set<s32> different;
    const auto add = [&](int c) {
        for (const s32 item : g_pool[c]) {
            if (!of_use(item, rules)) continue;
            out.push_back(item);
            different.insert(item);
        }
    };
    add(chapter);
    for (int c = chapter - 1; c >= 1 && different.size() < kFewest; --c) add(c);
    for (int c = chapter + 1; c <= kChapters && different.size() < kFewest; ++c) add(c);
    return out;
}

struct Rng {  // (splitmix64, as the randomizer's: the same numbers in every build)
    u64 s;
    u32 below(u32 n) {
        u64 z = (s += 0x9E3779B97F4A7C15ull);
        z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull;
        z = (z ^ (z >> 27)) * 0x94D049BB133111EBull;
        return static_cast<u32>(((z ^ (z >> 31)) >> 32) * n >> 32);
    }
};

// What each of the boxes holds instead, whether it is open or not: a chapter's things shuffled and dealt out in the
// boxes' order, and again when there are more boxes than things. Chapter 1 has only what is of use under every rule:
// its boxes may be open when a rule is added.
std::vector<s32> deal(const std::vector<Pickup>& boxes, u32 seed, u32 rules) {
    std::vector<s32> out(boxes.size(), 0);
    for (int c = 1; c <= kChapters; ++c) {
        std::vector<s32> pool = pool_of(c, c == 1 ? rules | kUselessBy : rules);
        Rng r{(static_cast<u64>(seed) << 32 | static_cast<u32>(c)) ^ 0x54414E4B53ull};
        size_t next = pool.size();
        for (size_t i = 0; i < boxes.size() && !pool.empty(); ++i) {
            if (chapter_of(boxes[i]) != c) continue;
            if (next == pool.size()) {
                for (size_t k = pool.size(); k > 1; --k) std::swap(pool[k - 1], pool[r.below(static_cast<u32>(k))]);
                next = 0;
            }
            out[i] = pool[next++];
        }
    }
    return out;
}

// The boxes that hold something else now.
struct Swap {
    Pickup at;
    s32 item, kind;          // what the tables had
    s32 newItem, newKind;
    int bit;                 // its place among the Tank boxes
};
std::vector<Swap> g_swaps;
u64 g_opened = 0;  // the bits of the loaded save

bool open(const Pickup& p) { return check_flag(p.flag) == 1; }

void write(const Pickup& p, s32 item, s32 kind) {
    if (!in_table(p)) return;
    mem<s32>(p.box + kItem) = item;
    mem<s32>(p.box + kKind) = kind;
}

// `on`: the rule is on, so the closed boxes change; `opened`: the open ones that had something else in them.
template <class IsOpen>
void put(u32 seed, u32 rules, bool on, u64 opened, bool keepColor, IsOpen is_open) {
    const std::vector<Pickup> boxes = tank_boxes();
    if (boxes.size() > 64) log_warn("tank finds: %zu boxes, more than a record has bits for", boxes.size());
    const std::vector<s32> now = deal(boxes, seed, rules);
    for (size_t i = 0; i < boxes.size() && i < 64; ++i) {
        const Pickup& p = boxes[i];
        if (!now[i] || !(is_open(p) ? (opened >> i & 1u) != 0 : on)) continue;
        const bool room = p.box == kRoom.box;  // (never shuffled, so its color tells what is inside in every game)
        const s32 item = room ? kTankParts : mem<s32>(p.box + kItem), kind = room ? kPink : mem<s32>(p.box + kKind);
        g_swaps.push_back({p, item, kind, now[i], keepColor && !room ? kind : kBlue, static_cast<int>(i)});
        write(p, now[i], g_swaps.back().newKind);
    }
}

void take_out() {
    for (const Swap& s : g_swaps) write(s.at, s.item, s.kind);
    g_swaps.clear();
}

// The closed boxes the area on screen has built (gimmick.cpp make_itembox copied kind and item into their tasks): each
// gets what its record says, and so does its crystal, whose effects keep the color of their own (+200) beside the
// address of the box's "closed" (+196).
void fit_area(const std::vector<Pickup>& boxes) {
    constexpr u32 kTaskPool = 0x80481678u;  // gclib.cpp g_taskPool: [0] list head (as achievements.cpp walks it)
    constexpr u32 kTaskPoolEnd = kTaskPool + 256u * sizeof(task_st);
    const auto each_task = [&](const auto& what) {
        const task_st* const end = reinterpret_cast<const task_st*>(static_cast<std::uintptr_t>(0xFFFFFFFFu));
        task_st* t = G<task_st>(kTaskPool).next;
        for (int n = 0; n < 256; ++n, t = t->next) {
            const std::uintptr_t a = reinterpret_cast<std::uintptr_t>(t);
            if (a < kTaskPool || a >= kTaskPoolEnd || t->next == end) return;
            what(t);
        }
    };
    each_task([&](task_st* box) {
        if (!itembox_closed(box)) return;
        for (const Pickup& p : boxes) {
            if (p.stage != g_stage || p.area != g_area || p.flag != box->at<s16>(150) || mem<f32>(p.box + 4) != box->at<f32>(60)) continue;
            const s32 item = solo_finds::find(mem<s32>(p.box + kItem)), kind = mem<s32>(p.box + kKind);
            if (box->at<s32>(220) == item && box->at<s32>(40) == kind) return;
            box->at<s32>(220) = item;
            box->at<s32>(40) = kind;
            const u32 closed = P(&box->at<s32>(216));
            int effects = 0;
            each_task([&](task_st* e) {
                if ((e->prio != 0x24291000u && e->prio != 0x24298000u) || e->at<u32>(196) != closed) return;
                e->at<u32>(200) = static_cast<u32>(kind);
                ++effects;
            });
            log_info("tank finds: the box with flag %d on screen: %05X, kind %d (%d effects)", p.flag, static_cast<unsigned>(item),
                     static_cast<int>(kind), effects);
            return;
        }
    });
}

void apply() {
    const bool on = challenge::blocks(challenge::kNoSubTanks);
    if (!on && !g_opened) return;
    const bool random = randomizer::active();
    const randomizer::Options o = random ? randomizer::active_options() : randomizer::Options{};
    put(random ? o.seed : 0, challenge::rules() | challenge::broken(), on, g_opened,
        random && o.chests && o.chestColors == randomizer::kColorsPlaces, open);
    int parts = 0, taken = 0;
    for (const Swap& s : g_swaps) {
        parts += s.item == kTankParts;
        taken += open(s.at);
    }
    log_info("tank finds: %zu boxes hold something else than Tank Energy (%zu) and Tank Parts (%d), %d of them open", g_swaps.size(),
             g_swaps.size() - static_cast<size_t>(parts), parts, taken);
}

}  // namespace

void read_originals() {
    for (auto& pool : g_pool) pool.clear();
    for (const Pickup& p : pickups()) {
        const s32 item = mem<s32>(p.box + kItem), id = item & 0xFFFF, sort = item & 0xF0000;
        if (p.hidden || mem<s32>(p.box + kKind) != kBlue || id <= 0) continue;
        if (sort == kThing ? mem<u32>(kItemTable + kItemSize * static_cast<u32>(id) + 12) >= kDearest
                           : sort != kMetalEnergy && sort != kZenny)
            continue;
        g_pool[chapter_of(p)].push_back(item);
    }
}

void undo() {
    take_out();
    g_opened = 0;
}

void start(u64 opened) {
    take_out();
    g_opened = opened;
    apply();
}

void refresh() {
    g_opened = opened();
    take_out();
    const std::vector<Pickup> boxes = tank_boxes();
    apply();
    if (g_swaps.empty()) log_info("tank finds: Tank Energy and Tank Parts in every box again");
    fit_area(boxes);
}

void room_box(u32 box) {
    if (box != kRoom.box) return;
    for (const Swap& s : g_swaps)
        if (s.at.box == box) write(s.at, s.newItem, s.newKind);
}

u64 opened() {
    u64 bits = g_opened;
    for (const Swap& s : g_swaps)
        if (open(s.at)) bits |= 1ull << s.bit;
    return bits;
}

int parts_gone() {
    return static_cast<int>(std::count_if(g_swaps.begin(), g_swaps.end(), [](const Swap& s) {
        return s.item == kTankParts && open(s.at);
    }));
}

s32 item_in(u32 box, s32 item) {
    for (const Swap& s : g_swaps)
        if (s.at.box == box) return s.newItem;
    return item;
}

s32 kind_of(u32 box, s32 kind) {
    for (const Swap& s : g_swaps)
        if (s.at.box == box) return s.newKind;
    return kind;
}

std::string head_line() {
    if (g_swaps.empty()) return "";
    return "Tank boxes: " + std::to_string(g_swaps.size()) + " hold something else (the rule No Sub Tanks)";
}

std::string spoiler(std::string (*name)(s32 item), bool roomOnly) {
    std::string out;
    for (const Swap& s : g_swaps) {
        if (roomOnly && s.at.box != kRoom.box) continue;
        std::string where = discord_presence::location(s.at.stage, s.at.area);
        if (where.empty()) where = "stage " + std::to_string(s.at.stage) + " area " + std::to_string(s.at.area);
        out += "ch " + std::to_string(s.at.stage) + "  " + where + " (box " + std::to_string(s.at.flag) + "): " + name(s.newItem) +
               "  (was " + name(s.item) + ")\n";
    }
    return out;
}

// ---------------------------------------------------------------- --test-randomizer-codes

namespace {
constexpr u32 kDataStart = 0x802430A0u, kDataSize = 0x803E75A0u - kDataStart;  // main.dol's data (memory.h be_region)
int g_checks = 0, g_changed = 0;
}  // namespace

// Every box with Tank Energy or Tank Parts, and no other, holds something a blue box of the original game holds, of use
// with the run's rules; nothing else in main.dol's data changes; which of them are open changes nothing about the
// others; and undo brings everything back. For the rules alone, with each that makes something useless, and all three.
std::string check() {
    ++g_checks;
    const bool random = randomizer::active();
    const randomizer::Options o = random ? randomizer::active_options() : randomizer::Options{};
    const bool keepColor = random && o.chests && o.chestColors == randomizer::kColorsPlaces;
    const u32 seed = random ? o.seed : 0;
    const u8* const data = gc<u8>(kDataStart);
    const std::vector<u8> was(data, data + kDataSize);
    const std::vector<Pickup> boxes = tank_boxes();
    if (boxes.size() != 54) return std::to_string(boxes.size()) + " boxes with Tank Energy or Tank Parts instead of 54";
    if (in_table(kRoom)) return "the storage room's record has a box before X was there";
    std::set<s32> blue;
    for (const auto& pool : g_pool) blue.insert(pool.begin(), pool.end());
    if (blue.empty()) return "no blue boxes";
    const auto closed = [](const Pickup&) { return false; };
    constexpr u32 kTank = 1u << challenge::kNoSubTanks, kItems = 1u << challenge::kNoBattleItems,
                  kShops = 1u << challenge::kNoShopping, kMetals = 1u << challenge::kNoForceMetals;
    std::string why;
    for (const u32 rules : {kTank, kTank | kItems, kTank | kShops, kTank | kMetals, kTank | kItems | kShops | kMetals}) {
        put(seed, rules, true, 0, keepColor, closed);
        const std::vector<Swap> all = g_swaps;
        g_changed += static_cast<int>(all.size());
        std::vector<u8> want = was;
        if (all.size() != boxes.size()) why = "a Tank box stays";
        if (tank_boxes().size() != 1) why = "something for Tanks is left";  // (the room's, always named)
        for (const Swap& s : all) {
            if (!blue.count(s.newItem) || !of_use(s.newItem, rules)) why = "a thing of no use, or of no blue box";
            const bool room = s.at.box == kRoom.box;
            if (s.newKind != (keepColor && !room ? s.kind : kBlue)) why = "the wrong color";
            if (room) continue;
            wr32(&want[s.at.box + kItem - kDataStart], static_cast<u32>(s.newItem));
            wr32(&want[s.at.box + kKind - kDataStart], static_cast<u32>(s.newKind));
        }
        if (std::memcmp(data, want.data(), kDataSize) != 0) why = "another byte of main.dol changed";
        take_out();
        if (std::memcmp(data, was.data(), kDataSize) != 0) why = "something stays behind";
        // a run under way: every third box is open, the odd ones of those with something else in them; then the rule is off
        const auto third = [&boxes](const Pickup& p) {
            const auto it = std::find_if(boxes.begin(), boxes.end(), [&p](const Pickup& b) { return b.box == p.box; });
            return (it - boxes.begin()) % 3 == 0;
        };
        u64 opened = 0;
        for (size_t i = 0; i < boxes.size(); i += 3)
            if (i % 2) opened |= 1ull << i;
        for (const bool on : {true, false}) {
            put(seed, rules, on, opened, keepColor, third);
            size_t next = 0;
            for (size_t i = 0; i < boxes.size(); ++i) {
                if (!(i % 3 == 0 ? i % 2 == 1 : on)) continue;
                if (next >= g_swaps.size() || g_swaps[next].at.box != boxes[i].box || g_swaps[next].bit != static_cast<int>(i) ||
                    g_swaps[next].newItem != all[i].newItem)
                    why = "the open boxes change the others";
                ++next;
            }
            if (next != g_swaps.size()) why = "a box too many";
            take_out();
        }
        if (std::memcmp(data, was.data(), kDataSize) != 0) why = "something stays behind in a run under way";
        if (!why.empty()) return why + " (rules " + challenge::text(rules) + ")";
    }
    // X in the room: script04 writes the record, make_itembox asks room_box; behind door 21 and behind door 20, whose
    // fifth box is a figure
    for (const bool parts : {true, false}) {
        const s32 item = parts ? kTankParts : 0x70022;
        put(seed, kTank, true, 0, keepColor, closed);
        mem<s32>(kRoom.box + kKind) = kPink;
        mem<s32>(kRoom.box + kItem) = item;
        mem<s16>(kRoom.box + kFlag) = parts ? kRoom.flag : 1411;
        room_box(kRoom.box);
        const Swap& s = g_swaps.back();
        if (mem<s32>(kRoom.box + kItem) != (parts ? s.newItem : item) || mem<s32>(kRoom.box + kKind) != (parts ? kBlue : kPink))
            why = "the storage room's box is wrong";
        take_out();
        if (mem<s32>(kRoom.box + kItem) != item || mem<s32>(kRoom.box + kKind) != kPink) why = "the storage room's box does not come back";
        std::memcpy(gc<u8>(kRoom.box), &was[kRoom.box - kDataStart], 20);
        if (std::memcmp(data, was.data(), kDataSize) != 0) why = "something stays behind of the storage room";
    }
    return why;
}

void check_result() {
    std::string pools;
    for (int c = 1; c <= kChapters; ++c) pools += (c > 1 ? " " : "") + std::to_string(g_pool[c].size());
    log_info("tank finds: test: %d games x 5 sets of rules: %d Tank boxes hold something of the blue boxes (chapters 1 to 10: %s "
             "of them), nothing else changed, and all back afterwards; the storage room's too",
             g_checks, g_changed, pools.c_str());
}

}  // namespace tank_finds
