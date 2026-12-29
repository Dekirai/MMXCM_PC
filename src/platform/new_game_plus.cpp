// New Game+ (new_game_plus.h).
//
// The master work area (0x804A2060, 0x1898 bytes) is what a memory card slot holds: a native header
// up to 0x804A2C94, then the player and item status (big-endian, 0xC64 bytes, cleared by
// battle_status_init). What New Game+ takes from the source save, by address:
//
//   0x804A2C94  s32 zenny, s32 Force Metal Energy, s32 x2 the vending machine tokens (sp_item_add 13
//               and 14, spent by vender_sys_*), s32 Cinnamon's Action Trigger counter (b_pl05_*, character id 5)
//   0x804A2CA8  the status blocks of the seven characters, 212 bytes each (+0 level, +4 id, +8 EXP,
//               stats, +184 weapon, +186/+188 sub weapons, +190 open Force Metal slots, +192 four
//               equipped Force Metals)
//   0x804A3274  s16[7] Action Trigger levels (b_plNN_act_trg_lv_init), u16[7] the per-character
//               word pl_add clears on a join, s32 Zero's Action Trigger counter
//   0x804A329C  sub tanks: u8 tanks, u8 pieces (four make a tank), s16 stored energy
//   0x804A32A8  the lists of {u16 id, u8 in stock, u8 equipped}: items (32), Force Metals (100),
//               weapons (120), sub weapons (50) (shop_search_num)
//   0x804A2BEC  the Data library bits of equipment: Force Metals obtained (500 + id), weapons
//               obtained (800 + id), Force Metals made (1000 + id - 1)
//   0x804A21BC  the games-cleared count (the cycle)
//
// The groups the player can leave behind (CarryGroup; everything together is what apply() copied before
// there was a choice, byte for byte):
//   levels      0x804A2CA4 (Cinnamon's counter), the status blocks, 0x804A3274..0x804A3293. The stats are
//               no function of the level: pl_status_set / pl_lvup add the level's row of 0x803282D8 to
//               them, and items 15 (life), 16..19 (power, armor, shield, speed), 28 (Weapon Energy) and
//               30 (the Hyper gauge's maximum) raise them for good (b_item_use_sub_gamen), so what the
//               items gave comes along with the levels.
//   equipment   the lists 0x804A3328..0x804A375F and the block's +184..+199. That includes the count of
//               open Force Metal slots (+190): the game never changes it after a join (pl_add takes it
//               from the starting table), so it is the same with and without this group.
//   items       0x804A32A8..0x804A3327, 0x804A329C..0x804A329F
//   money       0x804A2C94..0x804A2CA3
//   mechaniloids  the unit records 0x804A24E8 and the flags of units, parts and places (mechaniloids.cpp carry)
//   library     the Data library bits. Without them the bits of the carried weapons and Force Metals are
//               still set, as the field menu's own pages set them for whatever is in the lists.
// Levels without equipment: a block keeps the equipment fields of the new game (X) or of the starting
// table 0x80327C38, and +204 (a word of the block the game copies and never reads, 0) is 1 until the
// character's first join, where keep_on_join puts that equipment into the stock as pl_add's original
// branch does. Equipment without levels: a block is the starting table's with the carried equipment
// fields, raised to the level of its EXP and with the Action Trigger level of a first join. Force Metals
// whose erosion is above what that level bears (+200) would hurt it in every battle (Force Metal Hazard,
// b_get_h_lv): the heaviest go into the stock until the rest is borne. Life energy with the Force Metals'
// bonus (+20) is worked out again in both cases.
//
// What stays the new game's: the location and chapter, g_gameMode, the event flags (story, key
// items and the abilities kind 0x70000 items set as flags 1914..1935, which share the array with
// story state), the party list (0x804A3294), 0x804A32A0..0x804A32A7 (battle_status_init's other
// values; 0x804A32A4 opens the cockpit in the field), the rest of the status area from 0x804A3760
// (battle results, the battle counter), the other Data library bits (data entries from treasure and
// story, 300 + n set by scripts, X's room), the treasure and vending machine flags (but for the six boxes that
// hold parts of Mechaniloids), X's room, the destinations of the Deployment Center and what is on its way, the
// records and options, the save count.
//
// Equipment: a character in the party has its equipment counted as equipped in the lists; one out
// of it (pl_del) has it back in stock. The new game's party is X alone, so the equipment of every
// other character of the source's party goes back to stock here, as pl_del would put it; when the
// character joins, pl_add's end takes it from the stock again (and drops a slot whose item is gone).
#include "platform/new_game_plus.h"

#include "common/log.h"
#include "game/battle/battle.h"
#include "game/game.h"
#include "game/memory.h"
#include "game/sound.h"
#include "platform/achievements.h"
#include "platform/challenge.h"
#include "platform/host.h"
#include "platform/level_limit.h"
#include "platform/mechaniloids.h"
#include "platform/menu_ui.h"
#include "platform/ngplus_enemies.h"
#include "platform/overlay.h"
#include "platform/party_options.h"
#include "platform/quicksave.h"
#include "platform/randomizer.h"
#include "platform/settings.h"

#include <SDL3/SDL.h>
#include <imgui.h>

#include <algorithm>
#include <array>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <tuple>
#include <vector>

namespace ngplus {
namespace {

namespace fs = std::filesystem;

constexpr u32 kMasterSize = 0x1898;
constexpr u32 kSlotSize = kMasterSize + 4;  // the master work area and the game's CRC, XOR 0x5A
constexpr int kCardSlots = 8;               // mc_load: file offset 0x4000 + slot * 0x2000
constexpr u32 kCrcTable = 0x8031255Cu;
constexpr u32 kStatusBlocks = 0x804A2CA8u;
constexpr u32 kBlockSize = 212;
constexpr int kCharacters = 7;
constexpr u32 kPartyList = 0x804A3294u;
constexpr u32 kItems = 0x804A32A8u, kForceMetals = 0x804A3328u, kWeapons = 0x804A34B8u, kSubWeapons = 0x804A3698u;
constexpr u32 kListsEnd = 0x804A3760u;
constexpr u32 kDataLibrary = 0x804A2BECu;
constexpr u32 kForceMetalData = 0x80324510u;         // 84 bytes each, +8 the erosion
constexpr u32 kStartTable = 0x80327C38u;             // pl_add: the starting values, a status block each
constexpr u32 kEquipFirst = 184, kEquipEnd = 200;    // a block's equipment: weapon, subs, slots, Force Metals
constexpr u32 kStartGear = 204;                      // a block's s16 "gets the starting equipment at its first join"
constexpr s16 kClearedFlag = 1926;  // s_result: set at the first ending of a game

const char* const kNames[kCharacters] = {"X", "Zero", "Spider", "Massimo", "Marino", "Cinnamon", "Axl"};

u32 off(u32 addr) { return addr - kMasterWork; }
u32 le32(const u8* m, u32 addr) {
    u32 v;
    std::memcpy(&v, m + off(addr), 4);
    return v;
}
s32 be32(const u8* m, u32 addr) {
    const u8* p = m + off(addr);
    return static_cast<s32>(static_cast<u32>(p[0]) << 24 | static_cast<u32>(p[1]) << 16 | static_cast<u32>(p[2]) << 8 | p[3]);
}
s16 be16(const u8* m, u32 addr) {
    const u8* p = m + off(addr);
    return static_cast<s16>(p[0] << 8 | p[1]);
}
bool image_flag(const u8* m, s16 flag) { return (le32(m, 0x804A2094u + 4u * (flag / 32)) >> (flag % 32)) & 1u; }

u32 game_crc(const u8* p, u32 n) {
    u32 v = 0xFFFFFFFFu;
    for (u32 i = 0; i < n; ++i) v = (v >> 8) ^ mem<u32>(kCrcTable + 4u * ((v ^ p[i]) & 0xFFu));
    return ~v;
}

// A memory card slot as the game left it.
struct Source {
    int slot = -1;  // 0..7
    bool valid = false;
    std::vector<u8> master;
    int leader = 0;  // whose level tells how far the save is: X, or the chosen fighter of a Solo battles run
    s32 chapter = 0, clears = 0, leaderLevel = 0, zenny = 0, members = 0, forceMetals = 0;
    u32 playFrames = 0;
    bool finished = false;  // flag 1926: this game reached the ending
    bool locked = false;    // its run is over (True Ironman, challenge::save_locked)
    // A cleared game: the count above 0 and flag 1926 set. s_result sets the flag at every clear (a
    // New Game+ cycle starts with it off), so a save made in a cycle before its ending (count above
    // 0, flag off) is no cleared game; in the original game the two always go together.
    bool qualifies() const { return valid && clears > 0 && finished && !locked; }
    std::string text() const;
};

std::string play_time(u32 frames) {
    const u32 s = frames / 60;
    char buf[32];
    std::snprintf(buf, sizeof(buf), "%u:%02u:%02u", s / 3600, s / 60 % 60, s % 60);
    return buf;
}

std::string Source::text() const {
    char buf[200];
    const std::string chapterText = chapter == 10 ? "Final Chapter" : "Chapter " + std::to_string(chapter);
    if (clears > 0)
        std::snprintf(buf, sizeof(buf), "%s, cleared %d time%s \xC2\xB7 %s Lv %d \xC2\xB7 %d of 7 characters \xC2\xB7 %d zenny \xC2\xB7 %s%s",
                      chapterText.c_str(), clears, clears == 1 ? "" : "s", kNames[leader], leaderLevel, members, zenny,
                      play_time(playFrames).c_str(), finished ? "" : " (not cleared in this cycle)");
    else
        std::snprintf(buf, sizeof(buf), "%s \xC2\xB7 %s Lv %d \xC2\xB7 %s (not cleared)", chapterText.c_str(), kNames[leader], leaderLevel,
                      play_time(playFrames).c_str());
    return std::string(buf) + (locked ? " \xC2\xB7 run over (True Ironman)" : "");
}

fs::path card_file() { return host_save_dir() / "cardA" / "RockmanX_CM.dat"; }

// The slots of the game's card file (read only).
std::array<Source, kCardSlots> read_card() {
    std::array<Source, kCardSlots> out;
    std::ifstream in(card_file(), std::ios::binary);
    std::vector<u8> file;
    if (in) file.assign(std::istreambuf_iterator<char>(in), {});
    for (int s = 0; s < kCardSlots; ++s) {
        Source& src = out[static_cast<size_t>(s)];
        src.slot = s;
        const size_t at = 0x4000u + static_cast<size_t>(s) * 0x2000u;
        if (file.size() < at + kSlotSize) continue;
        std::vector<u8> m(file.begin() + static_cast<std::ptrdiff_t>(at),
                          file.begin() + static_cast<std::ptrdiff_t>(at + kSlotSize));
        for (u8& b : m) b ^= 0x5A;
        u32 crc;
        std::memcpy(&crc, m.data() + kMasterSize, 4);
        if (game_crc(m.data(), kMasterSize) != crc) continue;  // empty or damaged
        m.resize(kMasterSize);
        const u8* p = m.data();
        src.chapter = static_cast<s32>(le32(p, 0x804A2084u));  // g_scenario
        src.clears = static_cast<s32>(le32(p, 0x804A21BCu));
        src.playFrames = le32(p, 0x804A2068u);  // g_skipFrames
        src.finished = image_flag(p, kClearedFlag);
        // (the entry the save screen shows: +32 the number of members, then their ids; btl_alone_manual.cpp)
        const u8* members = file.data() + 9808u + 40u * static_cast<size_t>(s) + 32u;
        if (members[0] == 1 && members[1] < kCharacters) src.leader = members[1];
        src.leaderLevel = be32(p, kStatusBlocks + kBlockSize * static_cast<u32>(src.leader));
        src.zenny = be32(p, 0x804A2C94u);
        for (int id = 0; id < kCharacters; ++id) {
            const u32 blk = kStatusBlocks + kBlockSize * static_cast<u32>(id);
            if (be32(p, blk) >= 1 && be32(p, blk + 4) == id) ++src.members;
        }
        for (u32 i = 0; i < 100; ++i) {
            const u8* e = p + off(kForceMetals + 4 * i);
            if (e[2] + e[3]) ++src.forceMetals;
        }
        src.valid = src.clears >= 0 && src.clears < 1000 && src.chapter >= 0 && src.chapter <= 10;
        src.locked = challenge::save_locked("card" + std::to_string(s + 1), challenge::fingerprint(p));
        src.master = std::move(m);
    }
    return out;
}

enum class State { kIdle, kRequested, kStarting };
State g_state = State::kIdle;
u32 g_since = 0;
int g_slot = -1;         // the requested card slot
std::vector<u8> g_image;  // its master work area while a start is on its way
int g_selected = -1;     // the Extras tab's choice
int g_testFrame = -1, g_testSlot = 0;

void request(int slot) {
    if (const char* blocker = quicksave::title_start_blocker()) {
        overlay::notify("New Game+: %s", blocker);
        return;
    }
    g_slot = slot;
    g_state = State::kRequested;
    g_since = host_frame_count();
    log_info("new game+: requested from memory card slot %d (frame %u)", slot + 1, host_frame_count());
}

// An entry of a {u16 id, u8 stock, u8 equipped} list moves `n` (+1 equip, -1 unequip) between the
// two counts, as pl_add's end and pl_del do; false if no entry holds the item.
bool move_equipped(u32 list, u32 entries, s32 id, int dir) {
    for (u32 i = 0; i < entries; ++i) {
        const u32 e = list + 4 * i;
        if (mem<u16>(e) != static_cast<u16>(id)) continue;
        const u8 stock = mem<u8>(e + 2), equipped = mem<u8>(e + 3);
        if ((dir < 0 && equipped > 0) || (dir > 0 && stock > 0)) {
            mem<u8>(e + 2) = static_cast<u8>(stock + dir * -1);
            mem<u8>(e + 3) = static_cast<u8>(equipped + dir);
            return true;
        }
    }
    return false;
}

void move_equipment(int id, int dir) {
    const u32 blk = kStatusBlocks + kBlockSize * static_cast<u32>(id);
    const s16 weapon = mem<s16>(blk + 184);
    if (!(weapon & 0x8000)) move_equipped(kWeapons, 120, weapon, dir);
    for (u32 k = 0; k < 2; ++k)
        if (const s16 sub = mem<s16>(blk + 186 + 2 * k); sub >= 0) move_equipped(kSubWeapons, 50, sub, dir);
    for (u32 k = 0; k < 4; ++k)
        if (const s16 fm = mem<s16>(blk + 192 + 2 * k); fm >= 0) move_equipped(kForceMetals, 100, fm, dir);
}

bool in_list(const u8* ids, int count, int id) {
    for (int i = 0; i < count; ++i)
        if (ids[i] == id) return true;
    return false;
}

u32 block_of(int id) { return kStatusBlocks + kBlockSize * static_cast<u32>(id); }

bool in_party(int id) {
    const u8 count = mem<u8>(kPartyList);
    return in_list(&G<u8>(kPartyList + 1), count < 8 ? count : 7, id);
}

// Maximum life energy with the equipped Force Metals' bonus, as the game's status pages work it out.
void refresh_max_life(int id) {
    const u32 blk = block_of(id);
    mem<s32>(blk + 20) = get_pl_max_le(id, mem<s16>(blk + 192), mem<s16>(blk + 194), mem<s16>(blk + 196),
                                       mem<s16>(blk + 198));
}

// A character's Action Trigger level at its first join (pl_add's end).
void start_action_trigger(int id) {
    switch (id) {
    case 1: b_pl01_act_trg_lv_init(); break;
    case 2: b_pl02_act_trg_lv_init(); break;
    case 3: b_pl03_act_trg_lv_init(); break;
    case 4: b_pl04_act_trg_lv_init(); break;
    case 5: b_pl05_act_trg_lv_init(); break;
    case 6: b_pl06_act_trg_lv_init(); break;
    default: break;
    }
}

// Levels without equipment (apply): the blocks hold the source's; `fresh` are the new game's.
void levels_without_equipment(const u8* fresh) {
    for (int id = 0; id < kCharacters; ++id) {
        const u32 blk = block_of(id);
        if (mem<s32>(blk) < 1 || mem<s32>(blk + 4) != id) {  // (never joined there: joins as in a first game)
            std::memcpy(&G<u8>(blk), fresh + kBlockSize * static_cast<u32>(id), kBlockSize);
            continue;
        }
        const bool here = in_party(id);
        const u8* gear = here ? fresh + kBlockSize * static_cast<u32>(id) : &G<u8>(kStartTable + kBlockSize * static_cast<u32>(id));
        std::memcpy(&G<u8>(blk + kEquipFirst), gear + kEquipFirst, kEquipEnd - kEquipFirst);
        if (!here) mem<s16>(blk + kStartGear) = 1;
        refresh_max_life(id);
    }
}

// Equipment without levels (apply): the blocks are the new game's, `source` the source's master area.
void equipment_without_levels(const u8* source) {
    for (int id = 0; id < kCharacters; ++id) {
        const u32 blk = block_of(id);
        if (be32(source, blk) < 1 || be32(source, blk + 4) != id) continue;
        const bool here = in_party(id);
        if (!here) std::memcpy(&G<u8>(blk), &G<u8>(kStartTable + kBlockSize * static_cast<u32>(id)), kBlockSize);
        std::memcpy(&G<u8>(blk + kEquipFirst), source + off(blk) + kEquipFirst, kEquipEnd - kEquipFirst);
        if (!here) {
            if (challenge::solo_fighter() == id) mem<s32>(blk + 8) = party_options::fighter_start_exp(id);
            pl_status_set(id);  // (the level of the starting EXP, as at a join)
            start_action_trigger(id);
        }
        refresh_max_life(id);
    }
}

// Equipment without levels, or with other Force Metal values: the Force Metals a character cannot bear go
// into the stock, the heaviest first (a character out of the party has all its equipment there already).
void stow_heavy_force_metals(int id) {
    const u32 blk = block_of(id);
    if (mem<s32>(blk) < 1 || mem<s32>(blk + 4) != id) return;
    const auto slot = [blk](u32 k) -> decltype(auto) { return mem<s16>(blk + 192 + 2 * k); };
    int stowed = 0;
    while (b_get_h_lv(id, b_get_pl_fm_sin(id, slot(0), slot(1), slot(2), slot(3))) > 0) {
        u32 heaviest = 4;
        s32 most = 0;
        for (u32 k = 0; k < 4; ++k) {
            const s16 fm = slot(k);
            const s32 erosion = fm < 0 ? 0 : mem<s32>(kForceMetalData + 84u * static_cast<u32>(fm) + 8u);
            if (erosion > most) most = erosion, heaviest = k;
        }
        if (heaviest == 4) break;
        if (in_party(id)) move_equipped(kForceMetals, 100, slot(heaviest), -1);
        slot(heaviest) = -1;
        ++stowed;
    }
    if (!stowed) return;
    refresh_max_life(id);
    log_info("force metals: %s: %d too heavy for Lv %d put into the stock", kNames[id], stowed,
             static_cast<int>(mem<s32>(blk)));
}

// The Data library's bits of what the lists hold (subwindow.cpp sets them when the field menu opens).
void record_owned() {
    const auto set = [](int n) { G<u32>(kDataLibrary + 4u * static_cast<u32>(n / 32)) |= 1u << (n % 32); };
    for (const auto& [list, entries, first] : {std::tuple<u32, u32, int>{kForceMetals, 100, 500}, {kWeapons, 120, 800}})
        for (u32 i = 0; i < entries; ++i)
            if (const u32 e = list + 4 * i; mem<u8>(e + 2) + mem<u8>(e + 3) > 0) set(first + mem<u16>(e));
}

// pl_add is about to take a kept block's weapon from the stock: it must be there, or pl_add would count
// the starting weapon as equipped and leave the sold one in the block.
bool in_stock(u32 list, u32 entries, s32 id) {
    for (u32 i = 0; i < entries; ++i)
        if (mem<u16>(list + 4 * i) == static_cast<u16>(id) && mem<u8>(list + 4 * i + 2) > 0) return true;
    return false;
}

}  // namespace

// ---------------------------------------------------------------- interface

const char* const kCarryNames[kCarryGroups] = {"levels", "equipment", "items", "money", "library", "mechaniloids"};

u32 carry_groups(int choice, u32 custom) {
    if (choice == kCarryLevelsOnly) return 1u << kCarryLevels;
    if (choice == kCarryCustom) return custom & kCarryAll;
    return kCarryAll;
}

std::string carry_text(u32 groups) {
    if ((groups & kCarryAll) == kCarryAll) return "everything";
    std::string s;
    for (int g = 0; g < kCarryGroups; ++g)
        if (groups >> g & 1) s += (s.empty() ? "" : ", ") + std::string(kCarryNames[g]);
    return s.empty() ? "nothing" : s;
}

void init() {
    const HostConfig& c = host_config();
    g_testFrame = c.testNgPlus;
    g_testSlot = c.testNgPlusSlot;
    if (g_testFrame >= 0) log_info("new game+: test run at frame %d from memory card slot %d", g_testFrame, g_testSlot + 1);
}

void frame() {
    const u32 now = host_frame_count();
    if (g_testFrame >= 0 && static_cast<int>(now) >= g_testFrame && g_state == State::kIdle &&
        !quicksave::title_start_blocker()) {
        g_testFrame = -1;
        request(g_testSlot);
    }
    // --test-ngplus-join F:ID,...: a character joins (or leaves) as a story script does it
    for (const auto& [at, id] : host_config().testNgPlusJoin) {
        if (now != static_cast<u32>(at)) continue;
        const int who = id < 0 ? -id : (id & 15) % kCharacters;
        if (id < 0) pl_del(who);
        else pl_add(id);
        const u32 blk = kStatusBlocks + kBlockSize * static_cast<u32>(who);
        log_info("new game+: test: %s(%d) at frame %u: %s Lv %d, EXP %d, weapon %d, party of %u",
                 id < 0 ? "pl_del" : "pl_add", id < 0 ? who : id, now, kNames[who],
                 static_cast<int>(mem<s32>(blk)), static_cast<int>(mem<s32>(blk + 8)),
                 static_cast<int>(mem<s16>(blk + 184)), static_cast<unsigned>(mem<u8>(kPartyList)));
        const s32 erosion = b_get_pl_fm_sin(who, mem<s16>(blk + 192), mem<s16>(blk + 194), mem<s16>(blk + 196), mem<s16>(blk + 198));
        log_info("new game+: test: %s: sub weapons %d %d, Force Metals %d %d %d %d, Erosion %d of %d (Hazard level %d), LE %d/%d", kNames[who],
                 mem<s16>(blk + 186) + 0, mem<s16>(blk + 188) + 0, mem<s16>(blk + 192) + 0, mem<s16>(blk + 194) + 0,
                 mem<s16>(blk + 196) + 0, mem<s16>(blk + 198) + 0, static_cast<int>(erosion), static_cast<int>(mem<s32>(blk + 200)),
                 static_cast<int>(b_get_h_lv(who, erosion)), static_cast<int>(mem<s32>(blk + 12)), static_cast<int>(mem<s32>(blk + 20)));
    }
    if (g_state == State::kRequested) {
        if (quicksave::title_ready()) {
            g_state = State::kStarting;
            g_since = now;
        } else if (now - g_since > 300) {  // (longer than the title screen takes to fade in)
            overlay::notify("New Game+: only possible on the title screen");
            log_warn("new game+: the title screen did not come");
            g_state = State::kIdle;
        }
    } else if (g_state == State::kStarting && now - g_since > 30) {  // (the title went on without taking it)
        log_warn("new game+: the title screen did not start it");
        g_state = State::kIdle;
    }
}

bool title_start() {
    if (g_state != State::kStarting) return false;
    g_state = State::kIdle;
    const auto card = read_card();
    const Source& src = card[static_cast<size_t>(g_slot)];
    if (src.locked) {
        overlay::notify("New Game+: %s", challenge::kRunOverText);
        log_info("new game+: slot %d: %s", g_slot + 1, challenge::kRunOverText);
        return false;
    }
    if (!src.qualifies()) {
        overlay::notify("New Game+: memory card slot %d holds no cleared game", g_slot + 1);
        log_info("new game+: slot %d holds no cleared game", g_slot + 1);
        return false;
    }
    g_image = src.master;
    log_info("new game+: source slot %d: %s", g_slot + 1, src.text().c_str());
    return true;
}

bool apply() {
    if (g_image.size() != kMasterSize) return false;
    const u8* m = g_image.data();
    const bool cheated = achievements::save_loaded(m, "the New Game+ source save");  // (its cheat mark carries over)
    const u32 carried = carry_groups(host_config().ngplusCarry, host_config().ngplusCustom);
    const auto has = [carried](CarryGroup g) { return (carried >> g & 1) != 0; };
    const bool withLevels = has(kCarryLevels), withEquipment = has(kCarryEquipment);
    auto copy = [&](u32 addr, u32 end) { std::memcpy(&G<u8>(addr), m + off(addr), end - addr); };
    // the new game's party (X), before the copy
    const u8 newCount = mem<u8>(kPartyList);
    std::array<u8, 8> newParty{};
    for (u8 i = 0; i < newCount && i < 7; ++i) newParty[i] = mem<u8>(kPartyList + 1 + i);
    std::array<u8, kBlockSize * kCharacters> fresh;  // the new game's status blocks (X; the others empty)
    std::memcpy(fresh.data(), &G<u8>(kStatusBlocks), fresh.size());
    if (has(kCarryMoney)) copy(0x804A2C94u, 0x804A2CA4u);                // zenny, Force Metal Energy, tokens
    if (withLevels) {
        copy(0x804A2CA4u, kStatusBlocks);                               // Cinnamon's counter
        copy(kStatusBlocks, kStatusBlocks + kBlockSize * kCharacters);  // the status blocks
        copy(0x804A3274u, kPartyList);                                  // Action Trigger levels
        for (int id = 0; id < kCharacters; ++id) mem<s16>(block_of(id) + kStartGear) = 0;
    }
    if (has(kCarryItems)) {
        copy(0x804A329Cu, 0x804A32A0u);                                 // sub tanks
        copy(kItems, kForceMetals);                                     // items
    }
    if (withEquipment) copy(kForceMetals, kListsEnd);                       // Force Metals, weapons, sub weapons
    if (withLevels && !withEquipment) levels_without_equipment(fresh.data());
    if (withEquipment && !withLevels) equipment_without_levels(m);
    if (has(kCarryLibrary)) {
        for (const auto& [first, end] : {std::pair<int, int>{500, 600}, std::pair<int, int>{800, 1100}})
            for (int n = first; n < end; ++n) {
                u32& w = G<u32>(kDataLibrary + 4u * static_cast<u32>(n / 32));
                const u32 bit = 1u << (n % 32);
                w = (le32(m, kDataLibrary + 4u * static_cast<u32>(n / 32)) & bit) ? (w | bit) : (w & ~bit);
            }
    } else if (withEquipment) {
        record_owned();
    }
    if (has(kCarryMechaniloids)) mechaniloids::carry(m);
    g_word21BC = static_cast<s32>(le32(m, 0x804A21BCu));
    // equipment of the characters who change sides: out of the party now (back to stock, as pl_del),
    // in it now (taken from the stock, as pl_add's end)
    // (only with the source's lists: the new game's own already fit its party)
    const u8 srcCount = m[off(kPartyList)];
    const u8* srcParty = m + off(kPartyList) + 1;
    for (int id = 0; withEquipment && id < kCharacters; ++id) {
        const bool before = in_list(srcParty, srcCount < 8 ? srcCount : 7, id);
        const bool now = in_list(newParty.data(), newCount < 8 ? newCount : 7, id);
        if (before && !now) move_equipment(id, -1);
        if (!before && now) move_equipment(id, +1);
    }
    for (int id = 0; withEquipment && !withLevels && id < kCharacters; ++id) stow_heavy_force_metals(id);
    if (withEquipment && withLevels && randomizer::force_metals_differ(m)) fit_force_metals();
    // the party starts rested, as pl_add's end sets a member up (life and weapon energy full)
    for (u8 i = 0; i < newCount && i < 7; ++i) {
        const u32 blk = kStatusBlocks + kBlockSize * newParty[i];
        mem<s32>(blk + 12) = static_cast<s32>(mem<s32>(blk + 20));
        mem<s16>(blk + 208) = static_cast<s16>(mem<s16>(blk + 210));
    }
    std::string levels;
    for (int id = 0; id < kCharacters; ++id) {
        const u32 blk = kStatusBlocks + kBlockSize * static_cast<u32>(id);
        if (mem<s32>(blk) < 1 || mem<s32>(blk + 4) != id) continue;
        char buf[48];
        std::snprintf(buf, sizeof(buf), "%s%s Lv %d", levels.empty() ? "" : ", ", kNames[id], static_cast<int>(mem<s32>(blk)));
        levels += buf;
    }
    log_info("new game+: cycle %d started (frame %u) with %s: %s; zenny %d, Force Metal Energy %d, sub tanks %u",
             g_word21BC + 1, host_frame_count(), carry_text(carried).c_str(), levels.c_str(),
             static_cast<int>(mem<s32>(0x804A2C94u)), static_cast<int>(mem<s32>(0x804A2C98u)),
             static_cast<unsigned>(mem<u8>(0x804A329Cu)));
    overlay::notify("New Game+ (cycle %d)", g_word21BC + 1);
    g_image.clear();
    return cheated;
}

void fit_force_metals(s32 id) {
    const u32 blk = block_of(id);
    if (mem<s32>(blk) < 1 || mem<s32>(blk + 4) != id) return;
    refresh_max_life(id);
    stow_heavy_force_metals(id);
    mem<s32>(blk + 12) = std::min<s32>(mem<s32>(blk + 12), mem<s32>(blk + 20));
}

void fit_force_metals() {
    for (int id = 0; id < kCharacters; ++id) fit_force_metals(id);
}

bool carries(s32 id) {
    if (id < 0 || id >= kCharacters || g_word21BC <= 0 || check_flag(kClearedFlag)) return false;
    const u32 blk = block_of(id);
    return mem<s32>(blk) >= 1 && mem<s32>(blk + 4) == id;
}

bool keep_on_join(s32 id) {
    if (!carries(id)) return false;
    const u32 blk = kStatusBlocks + kBlockSize * static_cast<u32>(id);
    log_info("new game+: %s joins with the carried data (Lv %d)", kNames[id], static_cast<int>(mem<s32>(blk)));
    if (in_party(id)) return true;  // (pl_add changes nothing then)
    if (mem<s16>(blk + kStartGear)) {  // the equipment stayed behind: the original one, as pl_add gives it
        mem<s16>(blk + kStartGear) = 0;
        const u32 start = kStartTable + kBlockSize * static_cast<u32>(id);
        std::memcpy(&G<u8>(blk + kEquipFirst), &G<u8>(start + kEquipFirst), kEquipEnd - kEquipFirst);
        item_add(mem<s16>(blk + 184) | 0x10000);
        for (u32 k = 0; k < 2; ++k)
            if (const s16 sub = mem<s16>(blk + 186 + 2 * k); sub >= 0) item_add(sub | 0x30000);
        for (u32 k = 0; k < 4; ++k)
            if (const s16 fm = mem<s16>(blk + 192 + 2 * k); fm >= 0) item_add(fm | 0x20000);
        log_info("new game+: %s gets the starting equipment (weapon %d)", kNames[id],
                 static_cast<int>(mem<s16>(blk + 184)));
    } else if (!in_stock(kWeapons, 120, mem<s16>(blk + 184))) {
        const s16 weapon = static_cast<s16>(randomizer::start_weapon(id));  // (no shop buys it: it is in the stock)
        log_info("new game+: %s: weapon %d is not in the stock any more: the starting weapon %d", kNames[id],
                 static_cast<int>(mem<s16>(blk + 184)), static_cast<int>(weapon));
        mem<s16>(blk + 184) = weapon;
    }
    return true;
}

int current_cycle() { return g_word21BC > 0 && g_word21BC < 1000 && !check_flag(kClearedFlag) ? g_word21BC + 1 : 0; }

void draw_extras() {
    using namespace menu_ui;
    const bool atTitle = quicksave::title_idle();
    // (the card file is read again at most once a second while the menu shows it)
    static std::array<Source, kCardSlots> card;
    static u64 ticks = 0;
    static bool read = false;
    if (!read || SDL_GetTicks() - ticks > 1000) {
        card = read_card();
        ticks = SDL_GetTicks();
        read = true;
    }
    int qualifying = 0;
    for (const Source& s : card) qualifying += s.qualifies() ? 1 : 0;
    if (g_selected < 0 || !card[static_cast<size_t>(g_selected)].qualifies()) {
        g_selected = -1;
        for (const Source& s : card)
            if (s.qualifies()) {
                g_selected = s.slot;
                break;
            }
    }
    ImGui::PushTextWrapPos(0.0f);
    ImGui::TextDisabled("Start a new game with the levels, equipment, Action Trigger levels, items, Force Metals, "
                        "sub tanks, zenny and Mechaniloids of a cleared game. The story, the party and the treasure "
                        "start over (only the boxes a carried Mechaniloid part came from stay open); characters who "
                        "join later bring their own levels and equipment along.");
    const HostConfig& c = host_config();
    ImGui::TextDisabled("What comes along is chosen in the Challenges window that opens before it starts "
                        "(everything, the levels only, or your own choice). %s: %s.",
                        c.challengeSelect ? "Last choice" : "That window is switched off; the last choice counts",
                        carry_text(carry_groups(c.ngplusCarry, c.ngplusCustom)).c_str());
    if (!atTitle && current_cycle() >= 2) ImGui::Text("This game: New Game+ (cycle %d)", current_cycle());
    ImGui::PopTextWrapPos();
    if (begin_options("ngplus")) {
        {
            HostConfig& cfg = host_config();
            static const char* const limits[] = {"99 (original)", "150"};
            const char* limitTip =
                "The highest level the characters can reach in a New Game+. A level above 99 needs 65,535 EXP, like "
                "every one from level 50 on, and gives about as much as one in the middle of the game. With 150 the "
                "stronger enemies (below) grow up to level 150 too, give more EXP and are weaker against fewer than "
                "three fighters; the original ones give a level in about 200 battles. EXP gathered beyond level 99 "
                "counts, the "
                "levels come with the next battle won or when the character joins. After the ending of a New Game+ "
                "the limit stays 150 if a character is above level 99. A first game ends at level 99 as ever. "
                "Switched back to 99, nobody loses a level.\n\n"
                "Saves with levels above 99 are not made for versions up to 0.3.0 and for the original game.";
            int choice = cfg.ngplusLevelLimit > level_limit::kOriginal ? 1 : 0;
            row("Level limit", limitTip);
            if (combo("##nglevellimit", choice, limits, 2, limitTip)) {
                cfg.ngplusLevelLimit = choice ? level_limit::kRaised : level_limit::kOriginal;
                settings::changed("ngplus_level_limit");
            }
        }
        const char* srcTip = "A memory card save made after the ending (the game's clear data: save when the game "
                             "asks after the credits). It is only read, never changed.";
        row("Cleared game", srcTip);
        bool rowUsed = false;
        if (qualifying == 0) {
            ImGui::PushTextWrapPos(0.0f);
            ImGui::TextColored(kWarnColor, "No cleared game on the memory card yet.");
            ImGui::PopTextWrapPos();
            rowUsed = true;
        }
        for (const Source& s : card) {
            if (!s.valid) continue;
            if (rowUsed) {
                ImGui::TableNextRow();
                ImGui::TableSetColumnIndex(1);
            }
            rowUsed = true;
            char label[32];
            std::snprintf(label, sizeof(label), "Slot %d##ngslot%d", s.slot + 1, s.slot);
            ImGui::BeginDisabled(!s.qualifies());
            if (ImGui::RadioButton(label, g_selected == s.slot)) g_selected = s.slot;
            ImGui::EndDisabled();
            tip(srcTip);
            ImGui::SameLine();
            ImGui::PushTextWrapPos(0.0f);
            if (s.qualifies()) ImGui::TextUnformatted(s.text().c_str());
            else ImGui::TextDisabled("%s", s.text().c_str());
            ImGui::PopTextWrapPos();
        }
        {
            HostConfig& cfg = host_config();
            static const char* const enemies[ngplus_enemies::kModes] = {"Original", "By cycle", "By party level"};
            const char* enemiesTip =
                "How strong the enemies of a New Game+ are; from the next battle on. By cycle: from level "
                "40 up in cycle 2, then 55, 70, 85 and 99 from cycle 6 on (with the level limit at 150 also 115, 130 "
                "and 150 in cycles 7 to 9), and at least to 25 levels below the fighting party, bosses to 10 below it. "
                "By party level: regular enemies 5 levels below the fighting party, bosses a third above it (15 at "
                "most). With the level limit at 150, one or two fighters meet them raised less. No enemy is ever weaker "
                "than the original one. Stronger ones give more EXP and zenny; the Difficulty options count on top.\n\n"
                "By cycle suits a party that starts low. For one that brought levels far above the cycle's, the fights "
                "are easier and levels come more slowly than with By party level.";
            row("Enemies", enemiesTip);
            if (combo("##ngenemies", cfg.ngplusEnemies, enemies, ngplus_enemies::kModes, enemiesTip))
                settings::changed("ngplus_enemies");
        }
        std::string blocker;
        if (g_selected < 0) blocker = "It needs a cleared game on the memory card.";
        else if (const char* why = quicksave::title_start_blocker()) blocker = why;
        row("", nullptr);
        ImGui::BeginDisabled(!blocker.empty());
        char button[48];
        std::snprintf(button, sizeof(button), "Start New Game+ (cycle %d)",
                      g_selected >= 0 ? card[static_cast<size_t>(g_selected)].clears + 1 : 2);
        if (ImGui::Button(button)) {
            request(g_selected);
            overlay::request_close();
        }
        ImGui::EndDisabled();
        if (!blocker.empty()) {
            ImGui::PushTextWrapPos(0.0f);
            ImGui::TextDisabled("%s", blocker.c_str());
            ImGui::PopTextWrapPos();
        }
        ImGui::EndTable();
    }
    ImGui::PushTextWrapPos(0.0f);
    ImGui::TextDisabled("The game's own count of cleared games comes along, so the vending machines' extra lines "
                        "of a cleared game are there from the start. Save the new game in another memory card slot "
                        "to keep the cleared game.");
    ImGui::PopTextWrapPos();
}

}  // namespace ngplus
