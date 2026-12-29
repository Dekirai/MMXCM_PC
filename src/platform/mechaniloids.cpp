// mechaniloids.h: the 24 units of the Deployment Center, their parts, and where the game hides both.
#include "platform/mechaniloids.h"

#include "common/log.h"
#include "game/engine.h"
#include "game/game.h"
#include "game/gimmick.h"
#include "game/memory.h"
#include "game/menu/menu.h"

#include <algorithm>
#include <cstdint>
#include <cstring>
#include <string>

namespace mechaniloids {
namespace {

// A unit's record (haken.cpp), native byte order, in the saved work area: s16 status, then six s16 values, the level
// first. haken_status_init clears all of them and gives units 0, 8 and 16.
constexpr u32 kRecords = 0x804A24E8u, kRecordSize = 14;
enum Status : s16 { kNotOwned = 0, kAtHome = 1, kAway = 2, kHallOfFame = 3 };
constexpr s16 kTopLevel = 10;    // from here on a unit that comes back is in the Hall of Fame (haken_result_add_metto)
constexpr s32 kAllUnits = 20;    // X's Room, check_target_data: the reward for all 24 units

// The unit's event flag: on, it does not stand in the field any more (npc.cpp make_npc0, npc0). The flags of the three
// units of the start stay unused.
//                       name            chapter, area            needs
constexpr s16 kUnitFlag[kUnits] = {
    -1,    //  0 D-Shark        from the start
    1224,  //  1 Big Monkey     4, 12
    1225,  //  2 Einhammer      5, 2                     Ball & Chain Hammer
    1226,  //  3 Killer Mantis  5, 6
    1227,  //  4 Radar Killer   3, 7
    1228,  //  5 Mega Mantor    6, 4                     Mini Battery
    1229,  //  6 Liquid Glob    7, 3                     Cyber Liquid
    1230,  //  7 Meltdown       8, 15
    -1,    //  8 Patrol Dog     from the start
    1232,  //  9 Preon          4, 2
    1233,  // 10 Dober Man      4, 9                     Bone Key
    1234,  // 11 Rush Loader    5, 1
    1235,  // 12 Degraver       6, 8
    1236,  // 13 Mega Tortoise  7, 1                     Mini Battery
    1237,  // 14 Deerball       1, 16
    1238,  // 15 Wolfoid        8, 10
    -1,    // 16 Sinedropper    from the start
    1240,  // 17 Bat Bone       6, 3
    1241,  // 18 Blowfish       3, 12                    Mini Battery
    1242,  // 19 Mettaur        4, 8
    1243,  // 20 Pararoid       7, 6                     Mini Motor
    1244,  // 21 Rabbid         8, 1
    1245,  // 22 Gold Blader    6, 10                    Heavy Motor
    1246,  // 23 Bladey         9, 3
};

// The parts: the key item (its flag is on while the player has it; the talk with the unit takes it) and the flag of
// the place that gives it. The key items between them (1914..1933, 1936..1943) are the story's: 1943 are the Booster
// Parts.
struct Part {
    s16 item, place;
};
constexpr Part kParts[] = {
    {1934, 1688},  // Mini Battery: box, 5, 3
    {1935, 1833},  // Mini Battery: box, 8, 8
    {1944, 1461},  // Mini Battery: from the broken Mechaniloid, 7, 1
    {1945, 1735},  // Mini Motor: box, 6, 5
    {1946, 1930},  // Ball & Chain Hammer: on the ground, 7, 4 (npc0 as the units)
    {1947, 1792},  // Cyber Liquid: box, 7, 6
    {1948, 1411},  // Bone Key: box, chapter 4, the Rare Item Storage Room (script04)
    {1949, 1810},  // Heavy Motor: box, 8, 1
};

u32 record(int id) { return kRecords + kRecordSize * static_cast<u32>(id); }

// The closed boxes of the area on screen whose flag is on: they were built before, and look at their flag no more. (A
// unit or the hammer standing there looks every frame and fades out by itself.)
void empty_boxes() {
    constexpr u32 kTaskPool = 0x80481678u;  // gclib.cpp g_taskPool: [0] list head (as achievements.cpp walks it)
    constexpr u32 kTaskPoolEnd = kTaskPool + 256u * sizeof(task_st);
    const auto in_pool = [](const task_st* t) {
        const std::uintptr_t a = reinterpret_cast<std::uintptr_t>(t);
        return a >= kTaskPool && a < kTaskPoolEnd;
    };
    const task_st* const end = reinterpret_cast<const task_st*>(static_cast<std::uintptr_t>(0xFFFFFFFFu));
    task_st* t = G<task_st>(kTaskPool).next;
    for (int n = 0; n < 256 && in_pool(t) && t->next != end; ++n, t = t->next) {
        if (!itembox_closed(t)) continue;
        const s16 flag = t->at<s16>(150);
        if (!part_place(flag)) continue;
        itembox_empty(t);
        log_info("mechaniloids: the box with flag %d on screen is empty now", flag);
    }
}

}  // namespace

int owned() {
    int n = 0;
    for (int id = 0; id < kUnits; ++id) n += mem<s16>(record(id)) != kNotOwned;
    return n;
}

bool part_place(s16 flag) {
    return std::any_of(std::begin(kParts), std::end(kParts), [flag](const Part& p) { return p.place == flag; });
}

int give_all() {
    int given = 0;
    for (int id = 0; id < kUnits; ++id) {
        if (kUnitFlag[id] >= 0) flag_on(kUnitFlag[id]);
        if (mem<s16>(record(id)) != kNotOwned) continue;  // (set_metto starts an owned one again)
        set_metto(id);  // (with the last one, X's Room has its reward)
        ++given;
    }
    for (const Part& p : kParts) {
        flag_off(p.item);
        flag_on(p.place);
    }
    empty_boxes();
    return given;
}

int carry(const u8* master) {
    const auto at = [master](u32 addr) { return master + (addr - kMasterWork); };
    const auto source_flag = [&](s16 flag) {
        u32 word;
        std::memcpy(&word, at(0x804A2094u + 4u * static_cast<u32>(flag / 32)), 4);
        return (word >> (flag % 32) & 1u) != 0;
    };
    int carried = 0, home = 0;
    for (int id = 0; id < kUnits; ++id) {
        s16 unit[kRecordSize / 2];
        std::memcpy(unit, at(record(id)), sizeof unit);
        if (unit[0] < kAtHome || unit[0] > kHallOfFame) continue;
        if (unit[0] == kAway) {  // (as the game takes a unit back, without what it was sent for)
            unit[0] = unit[1] < kTopLevel ? kAtHome : kHallOfFame;
            ++home;
        }
        std::memcpy(&G<u8>(record(id)), unit, sizeof unit);
        if (kUnitFlag[id] < 0) continue;
        flag_on(kUnitFlag[id]);
        ++carried;
    }
    std::string parts;
    for (const Part& p : kParts) {
        if (source_flag(p.item)) flag_on(p.item), parts += " " + std::to_string(p.item);
        if (source_flag(p.place)) flag_on(p.place);
    }
    // X's Room starts over, and its reward for all units comes with the last one found: here they are all found. The
    // record is the play time, and 0, the time of a new game, means "not yet".
    if (owned() == kUnits) {
        const s32 now = g_skipFrames;
        g_skipFrames = std::max<s32>(now, 1);
        check_target_data(kAllUnits);
        g_skipFrames = now;
    }
    log_info("new game+: %d Mechaniloids come along (%d back from a deployment), parts in the bag:%s", carried, home,
             parts.empty() ? " none" : parts.c_str());
    return carried;
}

}  // namespace mechaniloids
