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
#include <iterator>
#include <string>

namespace party_options {
namespace {

constexpr u32 kMasterWork = 0x804A2060u;    // what a save holds
constexpr u32 kPartyList = 0x804A3294u;     // u8 count, then up to 7 character ids
constexpr int kPartyMax = 7;
constexpr u32 kStatusBlocks = 0x804A2CA8u;  // per character id: +0 level, +4 id, +8 EXP, +12 / +20 life energy and its maximum,
constexpr u32 kStatusSize = 212;            // +184 weapon, +186 / +188 sub weapons, +192 ... +198 Force Metals (-1 none), +208 / +210 weapon energy and its maximum
constexpr u32 kZeroReturn = 0x80328204u;    // what pl_add(17) and pl_add(33) give Zero: a status block's layout
constexpr u32 kStartBlocks = 0x80327C38u;   // per character id what the first pl_add gives (the randomizer's starting equipment, too)
constexpr u32 kWeaponList = 0x804A34B8u;    // {u16 id, u8 in stock, u8 equipped}
constexpr int kWeaponSlots = 120;
constexpr u32 kForceMetalList = 0x804A3328u, kSubWeaponList = 0x804A3698u;  // (the same)
constexpr int kForceMetalSlots = 100, kSubWeaponSlots = 50;
constexpr u32 kEventBattles = 0x803242E8u;  // pointers to the event battles; +48..+50 the members put in front (-1 none)
constexpr s32 kEventBattle = 0x10000000;    // a battle number of that table
constexpr s32 kSpider = 2;
constexpr s32 kChapterAfter = 7;            // the first chapter without him
constexpr s32 kGuestBattle = kEventBattle | 2, kGuest = 1;  // Zero beside a chosen fighter against the boss of chapter 1
constexpr s32 kGuestGone = 11;              // the story's flag: he has left the party again (script01, pl_del(1))
constexpr u32 kExpShares = kMasterWork + 6116u;  // per character id an s32: the per cent of a battle's EXP (b_make_exp_haibun)
constexpr u32 kBattleWork = 0x805ABDF8u;    // -> the battle's units (43896 bytes each): +2 the id, +336 the life energy

const char* const kNames[kPartyMax] = {"X", "Zero", "Spider", "Massimo", "Marino", "Cinnamon", "Axl"};

int count() { return std::min<int>(mem<u8>(kPartyList), kPartyMax); }
int member(int i) { return mem<s8>(kPartyList + 1u + static_cast<u32>(i)); }
u32 block(s32 id) { return kStatusBlocks + kStatusSize * static_cast<u32>(id); }

void add_name(std::string& s, int id) {
    if (!s.empty()) s += ", ";
    s += id >= 0 && id < kPartyMax ? kNames[id] : "?";
}
std::string names() {
    std::string s;
    for (int i = 0; i < count(); ++i) add_name(s, member(i));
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

// ---------------------------------------------------------------- the list of a battle

enum class Cut {
    kNone,
    kBattle,   // the list is the battle's: cut, or the chosen fighter with a guest
    kResults,  // the list is whole again; the results screen shows the fighters only
};
Cut g_cut = Cut::kNone;
u8 g_fighters[1 + kPartyMax] = {};  // the list of the battle
u8 g_list[1 + kPartyMax] = {};      // the one before it

// ---------------------------------------------------------------- the chosen fighter's run

s32 g_alone = -1;     // the fighter while the list in memory is the one with the others aside (party_options.h)
s32 g_opened = -1;    // whole_begin has the whole list there: the fighter, and who was aside (bit per id)
u32 g_before = 0;
u32 g_joined = 0;     // who came to the others since Mega Man X last walked freely (bit per id)

// The list in memory is the one with the others aside (else a save or a new game has replaced it).
bool alone_now() { return g_alone >= 0 && mem<u8>(kPartyList) == 1 && member(0) == g_alone; }

// The others: the ids behind the fighter's, up to the fighter's id again or the end.
int others(u8* ids) {
    int n = 0;
    for (int i = 1; i < kPartyMax; ++i) {
        const int id = member(i);
        if (id < 0 || id >= kPartyMax || id == g_alone) break;
        ids[n++] = static_cast<u8>(id);
    }
    return n;
}

// The whole list as the game keeps it: the fighter, then the others in the story's order.
void whole_list(u8 (&list)[1 + kPartyMax]) {
    std::memset(list, 0, sizeof(list));
    list[1] = static_cast<u8>(g_alone);
    list[0] = static_cast<u8>(1 + others(list + 2));
}

u32 bits_of(const u8* ids, int n) {
    u32 bits = 0;
    for (int i = 0; i < n; ++i) bits |= 1u << ids[i];
    return bits;
}
u32 others_bits() {
    u8 ids[kPartyMax];
    return bits_of(ids, others(ids));
}

// One of an item goes from "equipped" to "in stock" (as pl_del does it).
void to_stock(u32 list, int entries, s16 id) {
    for (int i = 0; i < entries; ++i) {
        const u32 e = list + 4u * static_cast<u32>(i);
        if (mem<u16>(e) != static_cast<u16>(id) || !mem<u8>(e + 3)) continue;
        --mem<u8>(e + 3);
        ++mem<u8>(e + 2);
        return;
    }
    log_warn("party: item %d of the list at %08X is worn, but not marked so", id, list);
}

// Zero from his joining in chapter 1 until the story takes him out again: the fighter's guest against the boss, with
// all he brings. What he wears goes into the stock when he leaves (pl_del), as in the original.
bool guest_time(s32 id) { return id == kGuest && g_scenario == 1 && !check_flag(kGuestGone); }

// Someone goes aside: sub weapons and Force Metals into the stock for the fighter (the weapon is of no use to
// anybody else and stays). Does nothing when that was done before, so a save can be loaded any number of times.
int take_off(s32 id) {
    const u32 st = block(id);
    if (mem<s32>(st) < 1 || mem<s32>(st + 4) != id) return 0;  // (not set up)
    if (guest_time(id)) return 0;
    int subs = 0, metals = 0;
    for (u32 k = 0; k < 2; ++k)
        if (const s16 sub = mem<s16>(st + 186 + 2 * k); sub >= 0) {
            to_stock(kSubWeaponList, kSubWeaponSlots, sub);
            mem<s16>(st + 186 + 2 * k) = -1;
            ++subs;
        }
    for (u32 k = 0; k < 4; ++k)
        if (const s16 fm = mem<s16>(st + 192 + 2 * k); fm >= 0) {
            to_stock(kForceMetalList, kForceMetalSlots, fm);
            mem<s16>(st + 192 + 2 * k) = -1;
            ++metals;
        }
    if (metals) {  // (their life energy bonus)
        mem<s32>(st + 20) = get_pl_max_le(id, -1, -1, -1, -1);
        mem<s32>(st + 12) = std::min<s32>(mem<s32>(st + 12), mem<s32>(st + 20));
    }
    return subs + metals;
}

// The whole list in memory -> the fighter alone, the others behind the count.
int step_aside(s32 fighter) {
    u8 list[1 + kPartyMax];
    std::memset(list, static_cast<int>(fighter), sizeof(list));
    int n = 1, items = 0;
    for (int i = 0; i < count(); ++i)
        if (const int id = member(i); id != fighter && id >= 0 && id < kPartyMax && n < kPartyMax) {
            list[1 + n++] = static_cast<u8>(id);
            items += take_off(id);
        }
    list[0] = 1;
    std::memcpy(&G<u8>(kPartyList), list, sizeof(list));
    g_alone = fighter;
    return items;
}

// A guest without a single sub weapon and Force Metal gets those he starts the story with, for the battle only. In
// chapter 1 he has them; in the New Game+ of such a run he brings what he wore as he went aside: nothing.
struct Loan {
    bool on = false;
    s32 maximum = 0;  // of his life energy, without the loan
};
Loan g_loan;

void lend(s32 id) {
    const u32 st = block(id), start = kStartBlocks + kStatusSize * static_cast<u32>(id);
    g_loan.on = false;
    for (u32 k = 0; k < 7; ++k)  // (+190 is no slot)
        if (k != 2 && mem<s16>(st + 186 + 2 * k) >= 0) return;
    g_loan.maximum = mem<s32>(st + 20);
    const bool full = mem<s32>(st + 12) >= g_loan.maximum;
    int items = 0;
    for (u32 k = 0; k < 7; ++k)
        if (const s16 item = mem<s16>(start + 186 + 2 * k); k != 2 && item >= 0 && (k < 2 || !challenge::blocks(challenge::kNoForceMetals))) {
            mem<s16>(st + 186 + 2 * k) = item;
            ++items;
        }
    if (!items) return;
    // (with the life energy a lent Force Metal adds: the randomizer's starting equipment can have one)
    mem<s32>(st + 20) = get_pl_max_le(id, mem<s16>(st + 192), mem<s16>(st + 194), mem<s16>(st + 196), mem<s16>(st + 198));
    if (full) mem<s32>(st + 12) = mem<s32>(st + 20);
    g_loan.on = true;
    log_info("party: the guest %s has no sub weapon and no Force Metal: %d of what he starts with are lent to him (sub weapons %d, %d; "
             "life energy %d/%d)", kNames[id], items, static_cast<int>(mem<s16>(st + 186)), static_cast<int>(mem<s16>(st + 188)),
             static_cast<s32>(mem<s32>(st + 12)), static_cast<s32>(mem<s32>(st + 20)));
}

void take_back(s32 id) {
    if (!g_loan.on) return;
    g_loan.on = false;
    const u32 st = block(id);
    for (u32 k = 0; k < 7; ++k)
        if (k != 2) mem<s16>(st + 186 + 2 * k) = -1;
    mem<s32>(st + 20) = g_loan.maximum;
    mem<s32>(st + 12) = std::min<s32>(mem<s32>(st + 12), g_loan.maximum);
}

void come_back() {
    u8 list[1 + kPartyMax];
    whole_list(list);
    std::memcpy(&G<u8>(kPartyList), list, sizeof(list));
    g_alone = -1;
}

// ---------------------------------------------------------------- the weapon, sub weapon and Force Metal lists of that run

struct StockEntry {
    u8 id[2], stock, worn;
    bool used() const { return stock || worn; }
};
struct StockList {
    u32 list;
    int slots;
    s32 (*usable)(s32 item, s32 id);
    s32 (*price)(s32 item);  // -1: no shop takes it
    StockEntry* entries() const { return &G<StockEntry>(list); }
};
constexpr StockList kStockLists[] = {
    {kWeaponList, kWeaponSlots, b_wep_equip_check, b_get_wep_nedan},
    {kSubWeaponList, kSubWeaponSlots, b_sub_wep_equip_check, b_get_sub_wep_nedan},
    {kForceMetalList, kForceMetalSlots, b_fm_equip_check, b_get_fm_nedan},
};
constexpr std::size_t kStockKinds = std::size(kStockLists);
StockEntry g_stock[kStockKinds][kWeaponSlots];  // the lists as they are, while the menu has the fighter's there
bool g_left_out[kStockKinds][kWeaponSlots];     // ... and which of their entries are not in it
bool g_his_lists = false;

// Of no use to the fighter and nothing to clear away either: what the others aside wear, and what no shop takes.
bool left_out(const StockList& l, const StockEntry& e) {
    if (!e.used()) return false;
    const s32 item = e.id[0] << 8 | e.id[1];
    return !l.usable(item, g_alone) && (!e.stock || l.price(item) < 0);
}

// The list follows the rule: alone in a game with a chosen fighter, whole in every other one and once the rule
// is switched off. Never in the middle of a battle, except where its party is built.
void follow_rule(bool layout) {
    if (g_cut == Cut::kBattle) return;  // (the list is the battle's)
    if (g_alone >= 0 && !alone_now()) g_alone = -1;
    s32 fighter = challenge::solo_fighter();
    if (fighter == g_alone && fighter < 0) return;
    if (bossrush::active() || !game_state::in_game()) fighter = -1;
    if (fighter == g_alone || (!layout && game_state::battle() != game_state::Battle::None)) return;
    if (g_alone >= 0) {
        come_back();
        g_joined = 0;
        log_info("party: nobody fights alone any more (frame %u); the party is %s", host_frame_count(), names().c_str());
    }
    if (fighter < 0 || !in_party(fighter)) return;
    const std::string all = names();
    const int items = step_aside(fighter);
    static u32 last = 0;  // (an Action Replay code can write the list again in every frame: told once)
    const u32 now = host_frame_count();
    if (now != last + 1)
        log_info("party: %s alone, the others aside (frame %u): %s; %d of their sub weapons and Force Metals into the stock",
                 kNames[fighter], now, all.c_str(), items);
    last = now;
}

// The story's own messages say who joined; the menus do not show them.
void tell_joined() {
    std::string who;
    int n = 0;
    for (int id = 0; id < kPartyMax; ++id)
        if ((g_joined >> id) & 1u) add_name(who, id), ++n;
    g_joined = 0;
    static const char* const kOne[3] = {"%s has joined the story. %s still fights alone.",
                                        "%s a rejoint l'histoire. %s combat toujours en solo.",
                                        "%s ist nun in der Story dabei. %s kämpft weiter allein."};
    static const char* const kMany[3] = {"%s have joined the story. %s still fights alone.",
                                         "%s ont rejoint l'histoire. %s combat toujours en solo.",
                                         "%s sind nun in der Story dabei. %s kämpft weiter allein."};
    overlay::notify((n > 1 ? kMany : kOne)[port_language()], who.c_str(), kNames[g_alone]);
    log_info("party: told that %s joined the story (frame %u)", who.c_str(), host_frame_count());
}

// ---------------------------------------------------------------- fighters

u8 g_results[1 + kPartyMax] = {};   // the list results_begin replaced (count 0: none)

// The list starts with the members of the cut one (they fight; the others follow).
bool begins_with_fighters() { return std::memcmp(&G<u8>(kPartyList + 1), g_fighters + 1, g_fighters[0]) == 0; }
void show_fighters() { std::memcpy(&G<u8>(kPartyList), g_fighters, 1u + g_fighters[0]); }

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
    if (list[0] == g_fighters[0] && begins_with_fighters()) {
        std::memcpy(list, g_list, sizeof(g_list));
    } else if (battle) {
        // (nothing in a battle changes a cut list; if something did, the others follow it)
        for (int i = 0; i < g_list[0]; ++i)
            if (const int id = static_cast<s8>(g_list[1 + i]); !in_party(id) && list[0] < kPartyMax) list[1 + list[0]++] = static_cast<u8>(id);
    }
}

// A story game where he is the option's business (not in a run with a chosen fighter: that one stays, whoever it
// is, and nobody else is in the party).
bool spider_time() {
    return g_scenario >= kChapterAfter && !bossrush::active() && game_state::story_game() && challenge::solo_fighter() < 0;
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
    // (the story calls 17 once, behind flag 931, and there pl_add gives the equipment; the later 33 gives none. What is
    // in the stock says nothing: a New Game+ can bring the same weapon along)
    if (code != 17 || challenge::chosen_fighter() != kZero || !in_party(kZero)) return;
    const s32 weapon = mem<s16>(kZeroReturn + 184);  // (another one with the randomizer's starting equipment)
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

bool whole_begin() {
    if (!alone_now()) return false;
    g_opened = g_alone;
    g_before = others_bits();
    come_back();
    return true;
}

void whole_end() {
    step_aside(g_opened);
    const u32 now = others_bits();
    g_joined = (g_joined | (now & ~g_before)) & now;
}

void whole_image(u8* master) {
    if (!alone_now()) return;
    u8 list[1 + kPartyMax];
    whole_list(list);
    std::memcpy(master + (kPartyList - kMasterWork), list, sizeof(list));
}

void loaded() {
    g_alone = -1;
    g_joined = 0;
    g_loan.on = false;
}

s32 alone() { return alone_now() ? g_alone : -1; }

bool belongs(s32 id) { return in_party(id) || (alone_now() && ((others_bits() >> id) & 1u)); }

void fighter_joins() {
    loaded();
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
    follow_rule(true);
    if (alone_now()) {
        const bool guest = battle == kGuestBattle && g_alone != kGuest && belongs(kGuest);
        log_info("party: battle %X: %s%s (frame %u)", static_cast<unsigned>(battle), kNames[g_alone],
                 guest ? " and the guest Zero" : " alone", host_frame_count());
        if (!guest) return;
        std::memcpy(g_list, &G<u8>(kPartyList), sizeof(g_list));
        g_fighters[0] = 2;
        g_fighters[1] = kGuest;  // (in front, as the story has him)
        g_fighters[2] = static_cast<u8>(g_alone);
        show_fighters();
        g_cut = Cut::kBattle;
        lend(kGuest);
        return;
    }
    const int fighters = challenge::battle_fighters();  // (battle_fighters, or 1: the rule Solo battles)
    if (fighters < 1 || fighters >= 3 || count() <= fighters) return;
    if (bossrush::active() || !game_state::in_game()) return;  // (nor the debug battle menu)
    std::memcpy(g_list, &G<u8>(kPartyList), sizeof(g_list));
    g_list[0] = static_cast<u8>(count());
    std::memcpy(g_fighters, g_list, sizeof(g_fighters));
    if (forced_lineup(battle)) {
        log_info("party: event battle %d keeps the game's lineup: %s", battle & ~kEventBattle, names().c_str());
        return;
    }
    g_fighters[0] = static_cast<u8>(fighters);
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
    take_back(kGuest);
    restore(true);
    g_cut = g_word2090 ? Cut::kResults : Cut::kNone;
    log_info("party: the battle is over (frame %u), the party is %s", host_frame_count(), names().c_str());
}

bool only_fighter_begin() {
    if (g_cut != Cut::kBattle || g_alone < 0) return false;
    // (a fallen fighter gets nothing, as in the original; the list stays as it is then, since the game divides by
    // the sum of the shares, and only_fighter_end takes away what the guest got)
    for (u32 i = 0; i < 3; ++i) {
        const u32 unit = static_cast<u32>(G<s32>(kBattleWork)) + 43896u * i;
        if (mem<s16>(unit + 2) == g_alone && mem<s32>(unit + 336)) std::memcpy(&G<u8>(kPartyList), g_list, sizeof(g_list));
    }
    return true;
}

void only_fighter_end() {
    show_fighters();
    for (int id = 0; id < kPartyMax; ++id)
        if (id != g_alone) mem<s32>(kExpShares + 4u * static_cast<u32>(id)) = 0;
}

bool his_lists_begin() {
    if (g_his_lists || !alone_now()) return false;
    for (std::size_t n = 0; n < kStockKinds; ++n) {
        const StockList& l = kStockLists[n];
        for (int i = 0; i < l.slots; ++i) {
            g_stock[n][i] = l.entries()[i];
            g_left_out[n][i] = left_out(l, g_stock[n][i]);
            g_his_lists |= g_left_out[n][i];
        }
    }
    if (!g_his_lists) return false;
    for (std::size_t n = 0; n < kStockKinds; ++n) {
        const StockList& l = kStockLists[n];
        int row = 0;
        for (int i = 0; i < l.slots; ++i)
            if (!g_left_out[n][i]) l.entries()[row++] = g_stock[n][i];
        while (row < l.slots) l.entries()[row++] = {};
    }
    return true;
}

void his_lists_end() {
    for (std::size_t n = 0; n < kStockKinds; ++n) {
        const StockList& l = kStockLists[n];
        StockEntry* const list = l.entries();
        StockEntry rows[kWeaponSlots];
        std::copy(list, list + l.slots, rows);
        int row = 0;
        for (int i = 0; i < l.slots; ++i) list[i] = g_left_out[n][i] ? g_stock[n][i] : rows[row++];
        // (what the player moved into one of the empty rows at the end that the list has no place for: the last free one)
        for (; row < l.slots; ++row)
            for (int i = l.slots; rows[row].used() && i-- > 0;)
                if (!g_left_out[n][i] && !list[i].used()) std::swap(list[i], rows[row]);
    }
    g_his_lists = false;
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
        take_back(kGuest);
        restore(false);
        g_cut = Cut::kNone;
        log_info("party: the battle was left (frame %u), the party is %s", host_frame_count(), names().c_str());
    } else if (g_cut == Cut::kResults && !g_word2090) {
        g_cut = Cut::kNone;
    }
    follow_rule(false);
    if (g_joined && alone_now() && quicksave::save_blocker().empty()) tell_joined();  // (only while X walks freely)
    if (g_leaving && !game_state::story_game()) g_leaving = false;  // (another game: its party stays)
    if (spider_pending() && quicksave::save_blocker().empty()) {  // (only while X walks freely)
        if (host_config().spiderStays) spider_joins();
        else spider_leaves();
        g_leaving = false;
    }
}

}  // namespace party_options
