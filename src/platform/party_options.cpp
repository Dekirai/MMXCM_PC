// party_options.h: Spider after chapter 6, and how many of the party fight.
#include "platform/party_options.h"

#include "common/log.h"
#include "game/battle/battle.h"
#include "game/field.h"
#include "game/game.h"
#include "game/memory.h"
#include "game/port_text.h"
#include "platform/bossrush.h"
#include "platform/challenge.h"
#include "platform/game_state.h"
#include "platform/host.h"
#include "platform/level_limit.h"
#include "platform/overlay.h"
#include "platform/quicksave.h"

#include <algorithm>
#include <cstring>
#include <string>

namespace party_options {
namespace {

constexpr u32 kPartyList = 0x804A3294u;     // u8 count, then up to 7 character ids
constexpr int kPartyMax = 7;
constexpr u32 kStatusBlocks = 0x804A2CA8u;  // per character id: +0 level, +4 id, +12 / +20 life energy and its maximum,
constexpr u32 kStatusSize = 212;            // +184 weapon, +208 / +210 weapon energy and its maximum
constexpr u32 kStartValues = 0x80327C38u;   // pl_add's table of starting values, the same layout
constexpr u32 kWeaponList = 0x804A34B8u;    // {u16 id, u8 in stock, u8 equipped}
constexpr int kWeaponSlots = 120;
constexpr u32 kEventBattles = 0x803242E8u;  // pointers to the event battles; +48..+50 the members put in front (-1 none)
constexpr s32 kEventBattle = 0x10000000;    // a battle number of that table
constexpr s32 kSpider = 2;
constexpr s32 kChapterAfter = 7;            // the first chapter without him

const char* const kNames[kPartyMax] = {"X", "Zero", "Spider", "Massimo", "Marino", "Cinnamon", "Axl"};

int count() { return std::min<int>(mem<u8>(kPartyList), kPartyMax); }
int member(int i) { return mem<s8>(kPartyList + 1u + static_cast<u32>(i)); }

std::string names() {
    std::string s;
    for (int i = 0; i < count(); ++i) {
        const int id = member(i);
        if (i) s += ", ";
        s += id >= 0 && id < kPartyMax ? kNames[id] : "?";
    }
    return s;
}

// ---------------------------------------------------------------- Spider

bool g_joining = false;  // pl_add runs for Spider: his status block stays
bool g_leaving = false;  // the player switched to Leaves in this game: he goes once X walks freely

bool in_party(s32 id) {
    for (int i = 0; i < count(); ++i)
        if (member(i) == id) return true;
    return false;
}

int weapons_in_stock(s32 id) {
    for (int i = 0; i < kWeaponSlots; ++i) {
        const u32 e = kWeaponList + 4u * static_cast<u32>(i);
        if (mem<u8>(e + 2) + mem<u8>(e + 3) && mem<u16>(e) == id) return mem<u8>(e + 2);
    }
    return 0;
}

void spider_joins() {
    const u32 st = kStatusBlocks + kStatusSize * static_cast<u32>(kSpider);
    // pl_add's end takes the weapon of the status block out of the stock without a look at how many
    // there are; sub weapons and Force Metals that are gone it leaves out by itself. A weapon sold
    // meanwhile is replaced by his starting weapon: no shop takes that one (b_get_wep_nedan: -1), so
    // it is in the stock; it is only made for a save that lacks it altogether
    const s32 weapon = mem<s16>(st + 184);
    if (weapons_in_stock(weapon) <= 0) {
        const s32 start = mem<s16>(kStartValues + kStatusSize * static_cast<u32>(kSpider) + 184);
        if (weapons_in_stock(start) <= 0) item_add(start | 0x10000);
        mem<s16>(st + 184) = static_cast<s16>(start);
        log_info("party: Spider's weapon %d is gone: he takes his starting weapon %d", weapon, start);
    }
    // pl_add fills up his energy: he comes as he left, so that leaving and joining is no way to rest
    const s32 life = mem<s32>(st + 12);
    const s16 energy = mem<s16>(st + 208);
    g_joining = true;
    pl_add(kSpider);
    g_joining = false;
    mem<s32>(st + 12) = std::clamp<s32>(life, 1, std::max<s32>(1, mem<s32>(st + 20)));
    mem<s16>(st + 208) = std::clamp<s16>(energy, 0, std::max<s16>(0, mem<s16>(st + 210)));
    log_info("party: Spider stays (frame %u, chapter %d): Lv %d, life energy %d/%d, weapon %d; the party is %s",
             host_frame_count(), g_scenario, static_cast<s32>(mem<s32>(st)), static_cast<s32>(mem<s32>(st + 12)),
             static_cast<s32>(mem<s32>(st + 20)), static_cast<int>(mem<s16>(st + 184)), names().c_str());
    static const char* const kText[3] = {"Spider stays in the party", "Spider reste dans l'équipe", "Spider bleibt im Team"};
    overlay::notify("%s", kText[port_language()]);
}

void spider_leaves() {
    pl_del(kSpider);  // (his equipment goes back into the stock)
    log_info("party: Spider leaves (frame %u, chapter %d); the party is %s", host_frame_count(), g_scenario, names().c_str());
    static const char* const kText[3] = {"Spider has left the party", "Spider a quitté l'équipe", "Spider hat das Team verlassen"};
    overlay::notify("%s", kText[port_language()]);
}

// ---------------------------------------------------------------- fighters

enum class Cut {
    kNone,
    kBattle,   // the list is cut
    kResults,  // the list is whole again; the results screen shows the fighters only
};
Cut g_cut = Cut::kNone;
int g_fighters = 0;               // the cut count
u8 g_list[1 + kPartyMax] = {};    // the whole list
int g_resultsCount = 0;           // the count results_begin replaced (0: none)

// An event battle that puts members in front by itself (b_player_layout).
bool forced_lineup(s32 battle) {
    if (!(battle & kEventBattle)) return false;
    const u32 record = mem<u32>(kEventBattles + 4u * static_cast<u32>(battle & ~kEventBattle));
    for (u32 i = 0; i < 3; ++i)
        if (mem<s8>(record + 48 + i) != -1) return true;
    return false;
}

// The whole list again. `battle`: the battle ended; else the game was reset, and a list that is no
// longer the cut one belongs to something newer.
void restore(bool battle) {
    u8* list = &G<u8>(kPartyList);
    if (list[0] == g_fighters && std::memcmp(list + 1, g_list + 1, static_cast<size_t>(g_fighters)) == 0) {
        std::memcpy(list, g_list, sizeof(g_list));
    } else if (battle) {
        // (nothing in a battle changes a cut list; if something did, the others follow it)
        for (int i = 0; i < g_list[0]; ++i)
            if (const int id = static_cast<s8>(g_list[1 + i]); !in_party(id) && list[0] < kPartyMax) list[1 + list[0]++] = static_cast<u8>(id);
    }
}

// A story game where he is the option's business.
bool spider_time() { return g_scenario >= kChapterAfter && !bossrush::active() && game_state::story_game(); }

}  // namespace

void spider_switched() { g_leaving = !host_config().spiderStays && spider_time() && in_party(kSpider); }

bool spider_kept() { return !host_config().spiderStays && !g_leaving && spider_time() && in_party(kSpider); }

bool spider_pending() {
    if (!spider_time()) return false;
    if (!host_config().spiderStays) return g_leaving && in_party(kSpider);
    if (in_party(kSpider)) return false;
    const u32 st = kStatusBlocks + kStatusSize * static_cast<u32>(kSpider);
    const s32 level = mem<s32>(st);
    return level >= 1 && level <= level_limit::kRaised && mem<s32>(st + 4) == kSpider && count() < kPartyMax;  // (else he never joined)
}

bool keep_on_join(s32 id) { return g_joining && id == kSpider; }

void battle_party(s32 battle) {
    g_cut = Cut::kNone;
    const int fighters = challenge::battle_fighters();  // (battle_fighters, or 1: the rule Solo battles)
    if (fighters < 1 || fighters >= 3 || count() <= fighters) return;
    if (bossrush::active() || !game_state::in_game()) return;  // (nor the debug battle menu)
    if (forced_lineup(battle)) {
        log_info("party: event battle %d keeps the game's lineup: %s", battle & ~kEventBattle, names().c_str());
        return;
    }
    std::memcpy(g_list, &G<u8>(kPartyList), sizeof(g_list));
    g_list[0] = static_cast<u8>(count());
    const std::string all = names();
    g_fighters = fighters;
    mem<u8>(kPartyList) = static_cast<u8>(fighters);
    g_cut = Cut::kBattle;
    if (battle & kEventBattle)
        log_info("party: event battle %d: %s of %s fight (frame %u)", battle & ~kEventBattle, names().c_str(), all.c_str(),
                 host_frame_count());
    else
        log_info("party: battle %06X: %s of %s fight (frame %u)", static_cast<unsigned>(battle), names().c_str(),
                 all.c_str(), host_frame_count());
}

void battle_over() {
    if (g_cut != Cut::kBattle) return;
    restore(true);
    g_cut = g_word2090 ? Cut::kResults : Cut::kNone;
    log_info("party: the battle is over (frame %u), the party is %s", host_frame_count(), names().c_str());
}

void results_begin() {
    g_resultsCount = 0;
    if (g_cut != Cut::kResults || mem<u8>(kPartyList) <= g_fighters) return;
    g_resultsCount = mem<u8>(kPartyList);
    mem<u8>(kPartyList) = static_cast<u8>(g_fighters);
}

void results_end() {
    if (g_resultsCount) mem<u8>(kPartyList) = static_cast<u8>(g_resultsCount);
    g_resultsCount = 0;
}

bool list_cut() { return g_cut == Cut::kBattle; }

void frame() {
    if (g_cut == Cut::kBattle && game_state::battle() == game_state::Battle::None) {
        restore(false);
        g_cut = Cut::kNone;
        log_info("party: the battle was left (frame %u), the party is %s", host_frame_count(), names().c_str());
    } else if (g_cut == Cut::kResults && !g_word2090) {
        g_cut = Cut::kNone;
    }
    if (g_leaving && !game_state::story_game()) g_leaving = false;  // (another game: its party stays)
    if (spider_pending() && quicksave::save_blocker().empty()) {  // (only while X walks freely)
        if (host_config().spiderStays) spider_joins();
        else spider_leaves();
        g_leaving = false;
    }
}

}  // namespace party_options
