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
// What stays the new game's: the location and chapter, g_gameMode, the event flags (story, key
// items and the abilities kind 0x70000 items set as flags 1914..1935, which share the array with
// story state), the party list (0x804A3294), 0x804A32A0..0x804A32A7 (battle_status_init's other
// values; 0x804A32A4 opens the cockpit in the field), the rest of the status area from 0x804A3760
// (battle results, the battle counter), the other Data library bits (data entries from treasure and
// story, 300 + n set by scripts, X's room), the treasure and vending machine flags, X's room and
// dispatch state, the records and options, the save count.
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
#include "platform/host.h"
#include "platform/menu_ui.h"
#include "platform/overlay.h"
#include "platform/quicksave.h"

#include <SDL3/SDL.h>
#include <imgui.h>

#include <array>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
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
    s32 chapter = 0, clears = 0, leaderLevel = 0, zenny = 0, members = 0, forceMetals = 0;
    u32 playFrames = 0;
    bool finished = false;  // flag 1926: this game reached the ending
    // A cleared game: the count above 0 and flag 1926 set. s_result sets the flag at every clear (a
    // New Game+ cycle starts with it off), so a save made in a cycle before its ending (count above
    // 0, flag off) is no cleared game; in the original game the two always go together.
    bool qualifies() const { return valid && clears > 0 && finished; }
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
        std::snprintf(buf, sizeof(buf), "%s, cleared %d time%s \xC2\xB7 X Lv %d \xC2\xB7 %d of 7 characters \xC2\xB7 %d zenny \xC2\xB7 %s%s",
                      chapterText.c_str(), clears, clears == 1 ? "" : "s", leaderLevel, members, zenny,
                      play_time(playFrames).c_str(), finished ? "" : " (not cleared in this cycle)");
    else
        std::snprintf(buf, sizeof(buf), "%s \xC2\xB7 X Lv %d \xC2\xB7 %s (not cleared)", chapterText.c_str(), leaderLevel,
                      play_time(playFrames).c_str());
    return buf;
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
        src.leaderLevel = be32(p, kStatusBlocks);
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
        src.master = std::move(m);
    }
    return out;
}

enum class State { kIdle, kStarting };
State g_state = State::kIdle;
u32 g_since = 0;
int g_slot = -1;         // the requested card slot
std::vector<u8> g_image;  // its master work area while a start is on its way
int g_selected = -1;     // the Extras tab's choice
int g_testFrame = -1, g_testSlot = 0;

void request(int slot) {
    if (!quicksave::title_idle()) {
        overlay::notify("New Game+: %s", quicksave::challenges_window_open() ? "close the Challenges window first"
                                                                            : "only from the title screen");
        return;
    }
    g_slot = slot;
    g_state = State::kStarting;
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

}  // namespace

// ---------------------------------------------------------------- interface

void init() {
    const HostConfig& c = host_config();
    g_testFrame = c.testNgPlus;
    g_testSlot = c.testNgPlusSlot;
    if (g_testFrame >= 0) log_info("new game+: test run at frame %d from memory card slot %d", g_testFrame, g_testSlot + 1);
}

void frame() {
    const u32 now = host_frame_count();
    if (g_testFrame >= 0 && static_cast<int>(now) >= g_testFrame && g_state == State::kIdle && quicksave::title_idle()) {
        g_testFrame = -1;
        request(g_testSlot);
    }
    // --test-ngplus-join F:ID: a character joins as a story script adds one (pl_add)
    if (host_config().testNgPlusJoin >= 0 && now == static_cast<u32>(host_config().testNgPlusJoin)) {
        const s32 id = host_config().testNgPlusJoinId;
        pl_add(id);
        const u32 blk = kStatusBlocks + kBlockSize * static_cast<u32>(id);
        log_info("new game+: test: pl_add(%d) at frame %u: %s Lv %d, EXP %d, weapon %d, party of %u", id, now, kNames[id],
                 static_cast<int>(mem<s32>(blk)), static_cast<int>(mem<s32>(blk + 8)),
                 static_cast<int>(mem<s16>(blk + 184)), static_cast<unsigned>(mem<u8>(kPartyList)));
    }
    if (g_state == State::kStarting && now - g_since > 30) {  // (the title went on without taking it)
        log_warn("new game+: the title screen did not start it");
        g_state = State::kIdle;
    }
}

bool title_start() {
    if (g_state != State::kStarting) return false;
    g_state = State::kIdle;
    const auto card = read_card();
    const Source& src = card[static_cast<size_t>(g_slot)];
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
    auto copy = [&](u32 addr, u32 end) { std::memcpy(&G<u8>(addr), m + off(addr), end - addr); };
    // the new game's party (X), before the copy
    const u8 newCount = mem<u8>(kPartyList);
    std::array<u8, 8> newParty{};
    for (u8 i = 0; i < newCount && i < 7; ++i) newParty[i] = mem<u8>(kPartyList + 1 + i);
    copy(0x804A2C94u, kStatusBlocks);                                  // zenny .. Marino's counter
    copy(kStatusBlocks, kStatusBlocks + kBlockSize * kCharacters);     // the status blocks
    copy(0x804A3274u, kPartyList);                                     // Action Trigger levels
    copy(0x804A329Cu, 0x804A32A0u);                                    // sub tanks
    copy(kItems, kListsEnd);                                           // items and equipment
    for (const auto& [first, end] : {std::pair<int, int>{500, 600}, std::pair<int, int>{800, 1100}})
        for (int n = first; n < end; ++n) {
            u32& w = G<u32>(kDataLibrary + 4u * static_cast<u32>(n / 32));
            const u32 bit = 1u << (n % 32);
            w = (le32(m, kDataLibrary + 4u * static_cast<u32>(n / 32)) & bit) ? (w | bit) : (w & ~bit);
        }
    g_word21BC = static_cast<s32>(le32(m, 0x804A21BCu));
    // equipment of the characters who change sides: out of the party now (back to stock, as pl_del),
    // in it now (taken from the stock, as pl_add's end)
    const u8 srcCount = m[off(kPartyList)];
    const u8* srcParty = m + off(kPartyList) + 1;
    for (int id = 0; id < kCharacters; ++id) {
        const bool before = in_list(srcParty, srcCount < 8 ? srcCount : 7, id);
        const bool now = in_list(newParty.data(), newCount < 8 ? newCount : 7, id);
        if (before && !now) move_equipment(id, -1);
        if (!before && now) move_equipment(id, +1);
    }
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
    log_info("new game+: cycle %d started (frame %u): %s; zenny %d, Force Metal Energy %d, sub tanks %u",
             g_word21BC + 1, host_frame_count(), levels.c_str(), static_cast<int>(mem<s32>(0x804A2C94u)),
             static_cast<int>(mem<s32>(0x804A2C98u)), static_cast<unsigned>(mem<u8>(0x804A329Cu)));
    overlay::notify("New Game+ (cycle %d)", g_word21BC + 1);
    g_image.clear();
    return cheated;
}

bool keep_on_join(s32 id) {
    if (id < 0 || id >= kCharacters || g_word21BC <= 0 || check_flag(kClearedFlag)) return false;
    const u32 blk = kStatusBlocks + kBlockSize * static_cast<u32>(id);
    const bool keep = mem<s32>(blk) >= 1 && mem<s32>(blk + 4) == id;
    if (keep) log_info("new game+: %s joins with the carried data (Lv %d)", kNames[id], static_cast<int>(mem<s32>(blk)));
    return keep;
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
                        "sub tanks and zenny of a cleared game. The story, the party and the treasure start over; "
                        "characters who join later bring their own levels and equipment along.");
    if (!atTitle && current_cycle() >= 2) ImGui::Text("This game: New Game+ (cycle %d)", current_cycle());
    ImGui::PopTextWrapPos();
    if (begin_options("ngplus")) {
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
        std::string blocker;
        if (g_selected < 0) blocker = "It needs a cleared game on the memory card.";
        else if (!atTitle) blocker = "Only possible on the title screen.";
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
