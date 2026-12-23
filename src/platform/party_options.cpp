// party_options.h: Spider after chapter 6, how many of the party fight, and the chosen fighter of a
// Solo battles run.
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
#include "platform/new_game_plus.h"
#include "platform/overlay.h"
#include "platform/quicksave.h"
#include "platform/randomizer.h"

#include <algorithm>
#include <cstring>
#include <string>
#include <vector>

namespace party_options {
namespace {

constexpr u32 kPartyList = 0x804A3294u;     // u8 count, then up to 7 character ids
constexpr int kPartyMax = 7;
constexpr u32 kStatusBlocks = 0x804A2CA8u;  // per character id: +0 level, +4 id, +8 EXP, +12 / +20 life energy and its maximum,
constexpr u32 kStatusSize = 212;            // +184 weapon, +208 / +210 weapon energy and its maximum
constexpr u32 kZeroReturn = 0x80328204u;    // what pl_add(17) and pl_add(33) give Zero: a status block's layout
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
    // it is in the stock (the randomizer's starting equipment leaves it there too, and only replaces what he
    // wears); it is only made for a save that lacks it altogether
    const s32 weapon = mem<s16>(st + 184);
    if (weapons_in_stock(weapon) <= 0) {
        const s32 start = randomizer::start_weapon(kSpider);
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
u8 g_fighters[1 + kPartyMax] = {};  // the cut list
u8 g_list[1 + kPartyMax] = {};      // the whole list
u8 g_results[1 + kPartyMax] = {};   // the list results_begin replaced (count 0: none)

// The list starts with the members of the cut one (they fight; the others follow).
bool begins_with_fighters() { return std::memcmp(&G<u8>(kPartyList + 1), g_fighters + 1, g_fighters[0]) == 0; }
void show_fighters() { std::memcpy(&G<u8>(kPartyList), g_fighters, 1u + g_fighters[0]); }

// The members an event battle puts in front by itself (b_player_layout), none for the others.
std::vector<s32> forced_lineup(s32 battle) {
    std::vector<s32> ids;
    if (!(battle & kEventBattle)) return ids;
    const u32 record = mem<u32>(kEventBattles + 4u * static_cast<u32>(battle & ~kEventBattle));
    for (u32 i = 0; i < 3; ++i)
        if (const s32 id = mem<s8>(record + 48 + i); id != -1) ids.push_back(id);
    return ids;
}

// Who fights in a Solo battles run with the chosen fighter `id`: nobody else, but the story's partners in
// an event battle with a lineup, where the fighter takes the place of Mega Man X.
std::vector<s32> solo_lineup(s32 id, std::vector<s32> forced) {
    if (std::find(forced.begin(), forced.end(), id) != forced.end()) return forced;
    if (const auto x = std::find(forced.begin(), forced.end(), 0); x != forced.end()) *x = id;
    else forced.push_back(id);
    return forced;
}

// The whole list again. `battle`: the battle ended; else the game was reset, and a list that is no
// longer the cut one belongs to something newer.
void restore(bool battle) {
    u8* list = &G<u8>(kPartyList);
    if (list[0] == g_fighters[0] && begins_with_fighters()) {
        std::memcpy(list, g_list, sizeof(g_list));
    } else if (battle) {
        // (nothing in a battle changes a cut list; if something did, the others follow it)
        for (int i = 0; i < g_list[0]; ++i)
            if (const int id = static_cast<s8>(g_list[1 + i]); !in_party(id) && list[0] < kPartyMax) list[1 + list[0]++] = static_cast<u8>(id);
    }
}

// A story game where he is the option's business (not as the fighter of a Solo battles run: he stays).
bool spider_time() {
    return g_scenario >= kChapterAfter && !bossrush::active() && game_state::story_game() &&
           challenge::solo_fighter() != kSpider;
}

// The chosen fighter's first level (party_options.h).
constexpr int kFighterLevels[kPartyMax] = {1, 5, 2, 1, 2, 4, 1};
constexpr u32 kGrowth = 0x803282D8u;  // per character id 99 rows of 20 bytes: +0 the EXP from level n to n + 1 (row n)
bool g_fresh = false;  // fighter_joins runs pl_add for a character without carried values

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

bool keeps_member(s32 id) {
    if (id < 0 || challenge::solo_fighter() != id || !in_party(id) || bossrush::active() || !game_state::in_game()) return false;
    log_info("party: %s leaves the story's party but stays the fighter of this run (frame %u, chapter %d); the party is %s",
             kNames[id], host_frame_count(), g_scenario, names().c_str());
    // (the story's own message says that they left)
    static const char* const kText[3] = {"%s stays: your fighter in this run", "%s reste : c'est votre combattant",
                                         "%s bleibt: dein Kämpfer in diesem Durchgang"};
    overlay::notify(kText[port_language()], kNames[id]);
    return true;
}

void rejoins(s32 code) {
    constexpr s32 kZero = 1;
    if ((code != 17 && code != 33) || challenge::chosen_fighter() != kZero || !in_party(kZero)) return;
    const s32 weapon = mem<s16>(kZeroReturn + 184);  // (another one with the randomizer's starting equipment)
    const s32 original = randomizer::return_weapon();
    for (int i = 0; i < kWeaponSlots; ++i) {  // (both codes are called: once is enough; the original exists nowhere else)
        const u32 e = kWeaponList + 4u * static_cast<u32>(i);
        if (mem<u8>(e + 2) + mem<u8>(e + 3) && mem<u16>(e) == original) return;
    }
    item_add(weapon | 0x10000);
    for (u32 k = 0; k < 2; ++k)
        if (const s16 sub = mem<s16>(kZeroReturn + 186 + 2 * k); sub >= 0) item_add(sub | 0x30000);
    for (u32 k = 0; k < 4; ++k)
        if (const s16 fm = mem<s16>(kZeroReturn + 192 + 2 * k); fm >= 0) item_add(fm | 0x20000);
    randomizer::originals_to_stock(code);
    log_info("party: Zero returns in the story: the equipment he brings (weapon %d) goes into the stock (frame %u)", weapon,
             host_frame_count());
}

s32 fighter_start_exp(s32 id) {
    s32 exp = 0;
    for (int level = 1; level < kFighterLevels[id]; ++level)
        exp += mem<s32>(kGrowth + 1980u * static_cast<u32>(id) + 20u * static_cast<u32>(level));
    return exp;
}

void joining(s32 id) {
    if (g_fresh) mem<s32>(kStatusBlocks + kStatusSize * static_cast<u32>(id) + 8) = fighter_start_exp(id);
}

void fighter_joins() {
    const s32 id = challenge::solo_fighter();
    if (id < 0) return;
    if (!in_party(id)) {
        g_fresh = !ngplus::carries(id);
        pl_add(id);
        g_fresh = false;
        // the randomizer's starting equipment fits the level the story brings them at, not this first one
        if (mem<s32>(kStatusBlocks + kStatusSize * static_cast<u32>(id)) <= kFighterLevels[id]) ngplus::fit_force_metals(id);
    }
    const u32 st = kStatusBlocks + kStatusSize * static_cast<u32>(id);
    log_info("party: Solo battles with %s: Lv %d, EXP %d, life energy %d/%d, weapon %d; the party is %s", kNames[id],
             static_cast<s32>(mem<s32>(st)), static_cast<s32>(mem<s32>(st + 8)), static_cast<s32>(mem<s32>(st + 12)),
             static_cast<s32>(mem<s32>(st + 20)), static_cast<int>(mem<s16>(st + 184)), names().c_str());
}

void battle_party(s32 battle) {
    g_cut = Cut::kNone;
    const int fighters = challenge::battle_fighters();  // (battle_fighters, or 1: the rule Solo battles)
    if (fighters < 1 || fighters >= 3 || count() <= fighters) return;
    if (bossrush::active() || !game_state::in_game()) return;  // (nor the debug battle menu)
    std::memcpy(g_list, &G<u8>(kPartyList), sizeof(g_list));
    g_list[0] = static_cast<u8>(count());
    std::memcpy(g_fighters, g_list, sizeof(g_fighters));
    const std::vector<s32> forced = forced_lineup(battle);
    if (const s32 chosen = challenge::solo_fighter(); chosen >= 0 && in_party(chosen)) {
        const std::vector<s32> lineup = solo_lineup(chosen, forced);
        g_fighters[0] = static_cast<u8>(lineup.size());
        std::copy(lineup.begin(), lineup.end(), g_fighters + 1);
        if (std::memcmp(g_fighters, g_list, 1u + lineup.size()) == 0) return;  // (the party is the lineup)
    } else if (!forced.empty()) {
        log_info("party: event battle %d keeps the game's lineup: %s", battle & ~kEventBattle, names().c_str());
        return;
    } else {
        g_fighters[0] = static_cast<u8>(fighters);
    }
    const std::string all = names();
    show_fighters();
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
    g_results[0] = 0;
    if (g_cut != Cut::kResults || mem<u8>(kPartyList) <= g_fighters[0]) return;
    std::memcpy(g_results, &G<u8>(kPartyList), sizeof(g_results));
    show_fighters();
}

void results_end() {
    if (g_results[0]) std::memcpy(&G<u8>(kPartyList), g_results, 1u + g_fighters[0]);
    g_results[0] = 0;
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
