// port: the Extras book's page "Equipment sets" (pause_ext_manual.cpp, setting pause_menu_extras).
//
// Per character of the party three sets of what the game's Weapon and Force Metal pages equip: the
// main weapon (status +184), the X and Y sub weapons (+186, +188) and the Force Metal slots (+192,
// one u16 per slot, as many as +190 says, at most 4: b_get_status takes four). Y stores what the
// character has on now (replacing a set asks first), A puts a set on, X clears it (asks first).
//
// Putting a set on uses the game's own helpers with the field menu's work, as its pages do:
// sw_equip_remove (a sub weapon or Force Metal back into the stock) for every slot the set wants
// empty or gives another item, then sw_equip for each item of the set, which checks what the game
// checks (b_wep_equip_check, b_sub_wep_equip_check, b_fm_equip_check for the character, an item in
// stock: items other characters have on are not in stock) and moves the counts of the stock lists
// (weapons 0x804A34B8, sub weapons 0x804A3698, Force Metals 0x804A3328: {u16 id, u8 in stock, u8
// equipped}). plan() works out beforehand, with the same rules, which items can go on; one that
// cannot (sold, used up, worn by another character) is skipped and counted ("2 items missing"), and
// its slot keeps what it has on, as the weapon does. After Force Metals changed, life energy is
// worked out again exactly as the Force Metal page does after each change (b_get_status). Force
// Metals take part only while the field menu lists its Force Metal page (flag 22). The cockpit work
// fields sw_equip reads (+58 the character, +376 the slot, +377/+379 the list row) and its sound
// (+40) are put back afterwards.
//
// The erosion against the character's immunity (+200, the Force Metal page's "Immunity 11 > 9";
// beyond it Force Metals overload in battle, the game does not stop it) is shown for what the set
// would put on (b_get_pl_fm_sin, the game's sum). The sets themselves live in platform/equip_sets.h
// (a file next to the saves, keyed by the save's bytes), never in the memory card data.
//
// Layout (the bars of the other pages): left half of bar 0 the character (Left/Right, arrows while the
// party has more than one), of bars 1..4 the rows (Up/Down): what is on now, then sets 1..3, of bar
// 7 the immunity; right half: the cursor's row by name (bar 0) and its equipment in the game's names
// (bars 1..7: weapon {A}, sub weapons {X} {Y}, Force Metals), grey for what cannot be put on now.
// The bottom line: the buttons, a question or what just happened.
#include "game/menu/pause_ext_equip_manual.h"

#include "common/log.h"
#include "game/battle/battle.h"
#include "game/game.h"
#include "game/mdlware.h"
#include "game/memory.h"
#include "game/menu/menu.h"
#include "platform/challenge.h"
#include "platform/equip_sets.h"

#include <algorithm>
#include <cstdio>
#include <map>
#include <set>
#include <string>

using equip_sets::Set;

namespace {

// ---- the game's equipment model
constexpr u32 kParty = 0x804A3294u;   // u8 count, then the members' status ids (0 X ... 6 Axl)
constexpr u32 kStatus = 0x804A2CA8u;  // 212 bytes per status id
constexpr u32 kStatusSize = 212;
constexpr u32 kWho = 4, kLe = 12, kLeMax = 20, kWeapon = 184, kSubs = 186, kFmSlots = 190, kFms = 192, kImmunity = 200;
constexpr u32 kInvWeapon = 0x804A34B8u, kInvSub = 0x804A3698u, kInvFm = 0x804A3328u;
constexpr int kInvWeaponCount = 120, kInvSubCount = 50, kInvFmCount = 100;  // (the loops of sw_equip)
constexpr s16 kFlagFmPage = 22;  // subwin_main_menu lists the Force Metal page
constexpr s32 kDicWeapon = 4, kDicFm = 5, kDicSub = 11;
constexpr s16 kSoundCursor = 0, kSoundDecide = 1, kSoundCancel = 2, kSoundError = 3, kSoundEquip = 4;

u32 status(int id) { return kStatus + kStatusSize * static_cast<u32>(id); }
s32 who(int id) { return mem<s32>(status(id) + kWho); }  // (what the equip checks take)
int fm_slots(int id) { return std::clamp<int>(mem<s16>(status(id) + kFmSlots), 0, equip_sets::kFms); }
bool fm_page() { return check_flag(kFlagFmPage) != 0; }
// A challenge run without Force Metals (platform/challenge.h) puts none on: as the Force Metal page's
// A, a set's Force Metals stay off (shown grey, counted as missing); the slots keep what they hold.
bool fm_blocked() { return challenge::blocks(challenge::kNoForceMetals); }
int party_count() { return std::clamp<int>(mem<u8>(kParty), 0, 7); }
int party_id(int index) { return mem<u8>(kParty + 1u + static_cast<u32>(index)); }
int party_index(int id) {
    for (int i = 0; i < party_count(); ++i)
        if (party_id(i) == id) return i;
    return -1;
}

// What the character has on now.
Set current(int id) {
    Set s;
    s.used = true;
    s.weapon = mem<s16>(status(id) + kWeapon);
    for (int k = 0; k < equip_sets::kSubs; ++k) {
        const s16 v = mem<s16>(status(id) + kSubs + 2u * static_cast<u32>(k));
        s.sub[k] = v > 0 ? v : -1;
    }
    const int slots = fm_slots(id);
    for (int k = 0; k < equip_sets::kFms; ++k) {
        const s16 v = k < slots ? mem<s16>(status(id) + kFms + 2u * static_cast<u32>(k)) : s16{-1};
        s.fm[k] = v > 0 ? v : -1;
    }
    return s;
}

// Items of a stock list in stock.
int in_stock(u32 base, int count, s16 item) {
    int n = 0;
    for (int i = 0; i < count; ++i) {
        const u32 e = base + 4u * static_cast<u32>(i);
        if (mem<u16>(e) == static_cast<u16>(item)) n += mem<u8>(e + 2);
    }
    return n;
}
// The stock list entry of `item` with one in stock (sw_equip's list row for sub weapons and Force
// Metals), -1 for none.
int stock_entry(u32 base, int count, s16 item) {
    for (int i = 0; i < count; ++i) {
        const u32 e = base + 4u * static_cast<u32>(i);
        if (mem<u16>(e) == static_cast<u16>(item) && mem<u8>(e + 2) > 0) return i;
    }
    return -1;
}
// The row of weapon `item` in the list sw_equip builds for the character (the weapons it can use
// that are in stock or equipped), -1 when it is not there or none is in stock.
int weapon_row(s32 w, s16 item) {
    int row = 0;
    for (int i = 0; i < kInvWeaponCount; ++i) {
        const u32 e = kInvWeapon + 4u * static_cast<u32>(i);
        const u16 id = mem<u16>(e);
        if (b_wep_equip_check(id, w) != 1 || mem<u8>(e + 2) + mem<u8>(e + 3) <= 0) continue;
        if (id == static_cast<u16>(item)) return mem<u8>(e + 2) > 0 ? row : -1;
        ++row;
    }
    return -1;
}

// Which items of a set the game would put on now: the plan of apply(), without changing anything.
// ok[0] the weapon, ok[1..2] the sub weapons, ok[3..6] the Force Metals; clear[1..6] the slots
// apply() empties first.
struct Plan {
    bool ok[7] = {};
    bool clear[7] = {};
    int missing = 0;
    bool change = false;  // something would change
    s16 fms[4] = {-1, -1, -1, -1};  // the Force Metals on afterwards
};

// One kind of slots (sub weapons or Force Metals). A slot is emptied when the set wants it empty or
// when the set's item goes on in its place; a slot whose item cannot go on keeps what it has on, so
// putting a set on never leaves a slot empty that the set does not want empty. An item taken off one
// slot may go on another (a swap), so the slots kept are settled by dropping, until nothing changes,
// each emptied slot whose item would not go on (each round keeps more items, never fewer).
template <int N>
void plan_kind(const s16 (&cur)[N], const s16 (&want)[N], int slots, u32 base, int count, s32 w,
               s32 (*check)(s32, s32), bool* ok, bool* clear, int& missing, bool& change) {
    std::map<s16, int> inStock;
    for (int k = 0; k < N; ++k)
        if (want[k] > 0 && !inStock.count(want[k])) inStock[want[k]] = in_stock(base, count, want[k]);
    bool keep[N] = {};  // slots that keep their item although the set has another one there
    for (bool again = true; again;) {
        again = false;
        std::map<s16, int> stock = inStock;
        for (int k = 0; k < N; ++k) {
            clear[k] = k < slots && cur[k] > 0 && cur[k] != want[k] && !keep[k];
            if (clear[k] && stock.count(cur[k])) ++stock[cur[k]];
        }
        for (int k = 0; k < N; ++k) {
            ok[k] = true;
            if (want[k] <= 0 || (k < slots && cur[k] == want[k])) continue;
            ok[k] = k < slots && !keep[k] && check(want[k], w) != 0 && stock[want[k]] > 0;
            if (ok[k]) {
                --stock[want[k]];
            } else if (clear[k]) {
                keep[k] = true;
                again = true;
            }
        }
    }
    for (int k = 0; k < N; ++k) {
        if (clear[k] || (ok[k] && want[k] > 0 && cur[k] != want[k])) change = true;
        if (!ok[k]) ++missing;
    }
}

Plan plan(int id, const Set& set) {
    Plan p;
    const Set now = current(id);
    const s32 w = who(id);
    p.ok[0] = true;
    if (set.weapon > 0 && set.weapon != now.weapon) {
        p.ok[0] = weapon_row(w, set.weapon) >= 0;
        if (p.ok[0]) p.change = true;
        else ++p.missing;
    }
    plan_kind(now.sub, set.sub, equip_sets::kSubs, kInvSub, kInvSubCount, w, b_sub_wep_equip_check, p.ok + 1,
              p.clear + 1, p.missing, p.change);
    if (fm_page() && fm_blocked()) {
        for (int k = 0; k < equip_sets::kFms; ++k) {
            p.ok[3 + k] = set.fm[k] <= 0 || set.fm[k] == now.fm[k];
            if (!p.ok[3 + k]) ++p.missing;
            p.fms[k] = now.fm[k];
        }
    } else if (fm_page()) {
        plan_kind(now.fm, set.fm, fm_slots(id), kInvFm, kInvFmCount, w, b_fm_equip_check, p.ok + 3, p.clear + 3,
                  p.missing, p.change);
        // (a slot whose item is missing keeps its Force Metal)
        for (int k = 0; k < equip_sets::kFms; ++k) p.fms[k] = p.ok[3 + k] ? set.fm[k] : now.fm[k];
    } else {
        for (int k = 0; k < equip_sets::kFms; ++k) p.ok[3 + k] = true;
    }
    return p;
}

// Puts `set` on character `id` with the game's helpers, as plan() says; returns the items missing.
int apply(u8* w, int id, const Set& set, bool& changed) {
    changed = false;
    const int index = party_index(id);
    if (index < 0) return 0;
    const Plan p = plan(id, set);  // (the weapon does not touch the sub weapon and Force Metal lists)
    const u8 keep58 = w[58], keep376 = w[376], keep377 = w[377], keep379 = w[379];
    const u16 keepSound = at<u16>(w, 40);
    w[58] = static_cast<u8>(index);
    int missing = 0;
    const s32 who_ = who(id);
    const u32 st = status(id);
    // the weapon (it is never empty: the old one goes back into the stock)
    if (set.weapon > 0 && mem<s16>(st + kWeapon) != set.weapon) {
        const int row = weapon_row(who_, set.weapon);
        if (row >= 0) {
            w[376] = 0;
            w[377] = 0;
            w[379] = static_cast<u8>(row);
            sw_equip(w, 0);
        }
        if (mem<s16>(st + kWeapon) == set.weapon) changed = true;
        else ++missing;
    }
    // sub weapons (sw_equip kind 1, slots 1 and 2 of +184) and Force Metals (kind 2, slots of +192):
    // first the slots the plan empties, then the set's items the plan puts on; a slot whose item is
    // missing keeps what it has on
    auto kind = [&](s16 equipKind, u32 first, int slotBase, int slots, int all, const s16* want, const bool* ok,
                    const bool* clear, u32 base, int count) {
        s16 had[equip_sets::kFms] = {-1, -1, -1, -1};
        for (int k = 0; k < slots; ++k) {
            had[k] = mem<s16>(st + first + 2u * static_cast<u32>(k));
            if (clear[k]) {
                w[376] = static_cast<u8>(slotBase + k);
                sw_equip_remove(w, equipKind);
                changed = true;
            }
        }
        auto put_on = [&](int k, s16 item) {
            const int entry = stock_entry(base, count, item);
            if (entry < 0) return;
            w[376] = static_cast<u8>(slotBase + k);
            w[377] = 0;
            w[379] = static_cast<u8>(entry);
            sw_equip(w, equipKind);
        };
        for (int k = 0; k < all; ++k) {
            if (want[k] <= 0) continue;
            if (k >= slots || !ok[k]) {
                ++missing;
                continue;
            }
            const u32 slot = st + first + 2u * static_cast<u32>(k);
            if (mem<s16>(slot) == want[k]) continue;
            put_on(k, want[k]);
            if (mem<s16>(slot) == want[k]) {
                changed = true;
                continue;
            }
            ++missing;
            // (the plan follows the game's checks; should the game still refuse the item, the slot
            // gets back what it had, when that is still in stock)
            if (mem<s16>(slot) <= 0 && had[k] > 0) put_on(k, had[k]);
        }
    };
    kind(1, kSubs, 1, equip_sets::kSubs, equip_sets::kSubs, set.sub, p.ok + 1, p.clear + 1, kInvSub, kInvSubCount);
    if (fm_page() && !fm_blocked()) {
        const Set before = current(id);
        kind(2, kFms, 0, fm_slots(id), equip_sets::kFms, set.fm, p.ok + 3, p.clear + 3, kInvFm, kInvFmCount);
        if (!(current(id) == before)) {
            // life energy as subwin_fm_menu works it out after a change
            alignas(8) u8 out[96] = {};
            b_get_status(out, who_);
            mem<s32>(st + kLe) = at<s32>(out, 4);
            mem<s32>(st + kLeMax) = at<s32>(out, 8);
            if (mem<s32>(st + kLe) > mem<s32>(st + kLeMax)) mem<s32>(st + kLe) = mem<s32>(st + kLeMax);
        }
    }
    w[58] = keep58;
    w[376] = keep376;
    w[377] = keep377;
    w[379] = keep379;
    at<u16>(w, 40) = keepSound;
    return missing;
}

// ---- texts (E, F, G)

const char* pick(const char* e, const char* f, const char* g) {
    const int l = port_language();
    return l == 1 ? f : l == 2 ? g : e;
}

const PortText kNames[equip_sets::kCharacters] = {
    {{"X", "X", "X"}},
    {{"Zero", "Zero", "Zero"}},
    {{"Spider", "Spider", "Spider"}},
    {{"Massimo", "Massimo", "Massimo"}},
    {{"Marino", "Marino", "Marino"}},
    {{"Cinnamon", "Cinnamon", "Cinnamon"}},
    {{"Axl", "Axl", "Axl"}},
};
const PortText kNow{{"Current", "Actuel", "Aktuell"}, 260};
const PortText kSetNames[equip_sets::kSlots] = {
    {{"Set 1", "Favori 1", "Set 1"}, 150},
    {{"Set 2", "Favori 2", "Set 2"}, 150},
    {{"Set 3", "Favori 3", "Set 3"}, 150},
};
const PortText kEmpty{{"Empty", "Vide", "Leer"}, 110};
const PortText kWorn{{"Equipped", "Équipé", "Angelegt"}, 110};
const PortText kNone{{"-", "-", "-"}};
const PortText kIcons[3] = {{{"{A}", "{A}", "{A}"}}, {{"{X}", "{X}", "{X}"}}, {{"{Y}", "{Y}", "{Y}"}}};
const PortText kHelpSet{{"{Y}: Store  {A}: Equip  {X}: Clear", "{Y} : Mémoriser  {A} : Équiper  {X} : Effacer",
                         "{Y}: Merken  {A}: Anlegen  {X}: Löschen"},
                        592};
const PortText kHelpNow{{"What is equipped now. Choose a set below.", "L'équipement actuel. Choisissez un favori.",
                         "Die aktuelle Ausrüstung. Wähle unten ein Set."},
                        592};

// ---- layout (the other pages' bars)
constexpr s16 kBarX = 23, kBarY = 65, kBarStep = 37, kTextDy = 6;
constexpr s16 kNoteY = 380;
constexpr s16 kLeftX = 40, kLeftRight = 300;       // the rows
constexpr s16 kIconX = 330, kItemX = 360, kRight = 600;  // the row's equipment
constexpr s16 kArrowLeftX = 40, kArrowRightX = 276, kArrowDy = 8;  // patterns 626 / 627 (24x18)

s16 bar_y(int row) { return static_cast<s16>(kBarY + kBarStep * row); }
s16 text_y(int row) { return static_cast<s16>(bar_y(row) + kTextDy); }

void draw_box(s16 x, s16 y, int middles, u32 color) {  // a choice box of the Options page (631..633)
    disp_sprite(x, y, 631, color, 18, 4, nullptr);
    for (int i = 0; i < middles; ++i) disp_sprite(static_cast<s16>(x + 2 + 24 * i), y, 632, color, 18, 4, nullptr);
    disp_sprite(static_cast<s16>(x + 2 + 24 * middles), y, 633, color, 18, 4, nullptr);
}

bool dic_loaded(s32 dic, const char* name, int entry) {
    const MesEntry& d = g_dic[dic];
    return d.info && d.codes && d.count > entry && d.id == name2id(name);
}

void check_room(s32 width, s32 room, const std::string& what) {
    static std::set<std::string> logged;
    if (width > room && logged.insert(what).second)
        log_warn("equipment sets: %s is %d pixels wide, %d more than its place has", what.c_str(), width, width - room);
}

// ---- state (kept while the program runs, like the other pages)
int g_id = -1;        // the character shown (status id)
int g_row = 0;        // 0 what is on now, 1..3 the sets
int g_ask = 0;        // a question on the bottom line: 1 replace the set, 2 clear it
int g_msgFrames = 0;  // the bottom line shows g_msg for this many frames more
int g_arrowTick = 0;
PortLine g_msg, g_immunity;

void say(const std::string& text) {
    g_msg.set(text);
    g_msgFrames = 300;
}

std::string fmt(const char* f, int a, int b = 0) {
    char buf[160];
    std::snprintf(buf, sizeof(buf), f, a, b);
    return buf;
}

// The character shown is a member of the party (the first one when it is not).
void keep_character() {
    if (party_count() <= 0) {
        g_id = -1;
        return;
    }
    if (party_index(g_id) < 0) g_id = party_id(0);
}

void row_item(int bar, s32 dic, const char* dicName, s16 item, s16 color, s16 dx, const PortText* icon) {
    const s16 ty = text_y(bar);
    if (icon) disp_port_text(static_cast<s16>(kIconX + dx), ty, *icon);
    if (item <= 0) {
        disp_port_text(static_cast<s16>(kItemX + dx), ty, kNone, 7);
        return;
    }
    if (!dic_loaded(dic, dicName, item)) return;
    disp_dic(static_cast<s16>(kItemX + dx), ty, dic, item, color, 255, 4);
    check_room(get_dic2(static_cast<s16>(dic), item), kRight - kItemX, std::string(dicName) + " " + std::to_string(item));
}

}  // namespace

extern const PortText kEquipSetsTitle{{"Equipment sets", "Équipements favoris", "Ausrüstungs-Sets"}, 500};

void equip_sets_draw(u8* w, s16 dx) {
    keep_character();
    for (int row = 0; row < 8; ++row)
        disp_sprite(static_cast<s16>(kBarX + dx), bar_y(row), 622, 0xFFFFFFFF, 18, 5, nullptr);
    if (g_id < 0) return;
    const u32 pulse = static_cast<u32>(static_cast<s32>(at<s16>(w, 36))) | 0xFF000000u;  // (the game's cursor box)
    // bar 0: the character between the arrows (moving, as the Options page's)
    const bool many = party_count() > 1;
    g_arrowTick = many ? (g_arrowTick + 1) % 31 : 0;
    if (many) {
        const s16 move = static_cast<s16>(g_arrowTick / 3);
        disp_sprite(static_cast<s16>(kArrowLeftX - move + dx), static_cast<s16>(bar_y(0) + kArrowDy), 626, 0xFFFFFFFF, 18, 5, nullptr);
        disp_sprite(static_cast<s16>(kArrowRightX + move + dx), static_cast<s16>(bar_y(0) + kArrowDy), 627, 0xFFFFFFFF, 18, 5, nullptr);
    }
    disp_port_text(static_cast<s16>((kArrowLeftX + 24 + kArrowRightX) / 2 + dx), text_y(0), kNames[g_id], 0, 4, 24,
                   TextAlign::kCenter);
    // the rows
    const Set now = current(g_id);
    for (int row = 0; row < 4; ++row) {
        const int bar = 1 + row;
        if (row == g_row) draw_box(static_cast<s16>(32 + dx), static_cast<s16>(bar_y(bar) + 4), 11, pulse);
        if (row == 0) {
            disp_port_text(static_cast<s16>(kLeftX + dx), text_y(bar), kNow);
            continue;
        }
        const Set& s = equip_sets::get(g_id, row - 1);
        disp_port_text(static_cast<s16>(kLeftX + dx), text_y(bar), kSetNames[row - 1], s.used ? 0 : 7);
        if (!s.used) {
            disp_port_text(static_cast<s16>(kLeftRight + dx), text_y(bar), kEmpty, 7, 4, 24, TextAlign::kRight);
        } else if (const Plan p = plan(g_id, s); !p.change && !p.missing) {  // (what is on now)
            disp_port_text(static_cast<s16>(kLeftRight + dx), text_y(bar), kWorn, 5, 4, 24, TextAlign::kRight);
        }
    }
    // the row's equipment under its name (bar 0): grey what cannot be put on now
    const bool isSet = g_row > 0;
    const Set& shown = isSet ? equip_sets::get(g_id, g_row - 1) : now;
    const bool fms = fm_page();
    disp_port_text(static_cast<s16>(kIconX + dx), text_y(0), isSet ? kSetNames[g_row - 1] : kNow, 1);
    if (isSet && !shown.used) {
        disp_port_text(static_cast<s16>(kRight + dx), text_y(0), kEmpty, 7, 4, 24, TextAlign::kRight);  // (next to its name)
    } else {
        Plan p;
        if (isSet) p = plan(g_id, shown);
        else {
            for (bool& ok : p.ok) ok = true;
            for (int k = 0; k < equip_sets::kFms; ++k) p.fms[k] = now.fm[k];
        }
        const auto color = [&](int i) -> s16 { return p.ok[i] ? 0 : 7; };
        row_item(1, kDicWeapon, "nambuki", shown.weapon, color(0), dx, &kIcons[0]);
        for (int k = 0; k < equip_sets::kSubs; ++k) row_item(2 + k, kDicSub, "namsubw", shown.sub[k], color(1 + k), dx, &kIcons[1 + k]);
        if (fms) {
            const int slots = fm_slots(g_id);
            for (int k = 0; k < equip_sets::kFms; ++k)
                if (k < slots || shown.fm[k] > 0) row_item(4 + k, kDicFm, "namforce", shown.fm[k], color(3 + k), dx, nullptr);
            // erosion against immunity, left of the last Force Metal row: the game's label and
            // comparison ("Immunity 11 > 9"), orange when the Force Metals would overload
            const s32 limit = mem<s32>(status(g_id) + kImmunity);
            const s32 erosion = b_get_pl_fm_sin(who(g_id), p.fms[0], p.fms[1], p.fms[2], p.fms[3]);
            disp_mes(static_cast<s16>(kLeftX + dx), text_y(7), name2id("subgamen"), 22, 0, 255, 4);
            g_immunity.set(std::to_string(limit) + (limit > erosion ? " > " : limit < erosion ? " < " : " = ") +
                           std::to_string(erosion));
            disp_port_line(static_cast<s16>(kLeftRight + dx), text_y(7), g_immunity, erosion > limit ? 2 : 0, 4, 24,
                           TextAlign::kRight);
        }
    }
    // the bottom line
    if (g_msgFrames > 0) {
        --g_msgFrames;
        disp_port_line(24, kNoteY, g_msg);
        const s32 width = codes_width(g_msg.codes, g_msg.count, 24);
        check_room(width, 592, "\"" + g_msg.text + "\"");
    } else {
        disp_port_text(24, kNoteY, isSet ? kHelpSet : kHelpNow);
    }
}

void equip_sets_input(u8* w) {
    keep_character();
    if (g_id < 0) return;
    const u32 trig = g_pad[0].trig;
    const u16 rep = g_pad[0].repeat;
    const int slot = g_row - 1;
    const int n = slot + 1;
    if (g_ask) {
        // A answers yes; any other button of the page no (B leaves the page: no as well)
        if (trig & BTN_A) {
            if (g_ask == 1) {
                equip_sets::put(g_id, slot, current(g_id));
                say(fmt(pick("Stored in set %d.", "Mémorisé dans le favori %d.", "In Set %d gemerkt."), n));
            } else {
                equip_sets::put(g_id, slot, Set{});
                say(fmt(pick("Set %d cleared.", "Favori %d effacé.", "Set %d gelöscht."), n));
            }
            at<u16>(w, 40) = kSoundDecide;
            g_ask = 0;
        } else if ((trig & (BTN_X | BTN_Y)) || (rep & (BTN_UP | BTN_DOWN | BTN_LEFT | BTN_RIGHT))) {
            g_ask = 0;
            g_msgFrames = 0;
            at<u16>(w, 40) = kSoundCancel;
        }
        return;
    }
    if (rep & (BTN_UP | BTN_DOWN)) {
        g_row = (g_row + ((rep & BTN_UP) ? 3 : 1)) % 4;
        g_msgFrames = 0;
        at<u16>(w, 40) = kSoundCursor;
    } else if ((rep & (BTN_LEFT | BTN_RIGHT)) && party_count() > 1) {
        const int count = party_count();
        g_id = party_id((party_index(g_id) + ((rep & BTN_LEFT) ? count - 1 : 1)) % count);
        g_arrowTick = 0;
        g_msgFrames = 0;
        at<u16>(w, 40) = kSoundCursor;
    } else if (trig & BTN_Y) {
        if (slot < 0) {
            at<u16>(w, 40) = kSoundError;
            return;
        }
        const Set& s = equip_sets::get(g_id, slot);
        const Set now = current(g_id);
        if (s.used && !(s == now)) {
            g_ask = 1;
            say(fmt(pick("Replace set %d? {A}: Yes  {X}: No", "Remplacer le favori %d ? {A} : Oui  {X} : Non",
                         "Set %d ersetzen? {A}: Ja  {X}: Nein"), n));
            g_msgFrames = 1 << 30;
            at<u16>(w, 40) = kSoundDecide;
            return;
        }
        equip_sets::put(g_id, slot, now);
        say(fmt(pick("Stored in set %d.", "Mémorisé dans le favori %d.", "In Set %d gemerkt."), n));
        at<u16>(w, 40) = kSoundDecide;
    } else if (trig & BTN_X) {
        if (slot < 0 || !equip_sets::get(g_id, slot).used) {
            at<u16>(w, 40) = kSoundError;
            return;
        }
        g_ask = 2;
        say(fmt(pick("Clear set %d? {A}: Yes  {X}: No", "Effacer le favori %d ? {A} : Oui  {X} : Non",
                     "Set %d löschen? {A}: Ja  {X}: Nein"), n));
        g_msgFrames = 1 << 30;
        at<u16>(w, 40) = kSoundDecide;
    } else if (trig & BTN_A) {
        if (slot < 0) {
            at<u16>(w, 40) = kSoundError;
            return;
        }
        const Set& s = equip_sets::get(g_id, slot);
        if (!s.used) {
            say(fmt(pick("Set %d is empty.", "Le favori %d est vide.", "Set %d ist leer."), n));
            at<u16>(w, 40) = kSoundError;
            return;
        }
        bool changed = false;
        const int missing = apply(w, g_id, s, changed);
        log_info("equipment sets: character %d set %d put on: %s, %d missing", g_id, n, changed ? "changed" : "no change", missing);
        if (!missing) {
            say(changed ? fmt(pick("Set %d equipped.", "Favori %d équipé.", "Set %d angelegt."), n)
                        : fmt(pick("Set %d is already equipped.", "Le favori %d est déjà équipé.", "Set %d ist schon angelegt."), n));
        } else if (changed) {
            say(fmt(missing == 1 ? pick("Set %d equipped, %d item missing.", "Favori %d équipé, %d objet manquant.",
                                        "Set %d angelegt, %d Teil fehlt.")
                                 : pick("Set %d equipped, %d items missing.", "Favori %d équipé, %d objets manquants.",
                                        "Set %d angelegt, %d Teile fehlen."),
                    n, missing));
        } else {
            say(fmt(missing == 1 ? pick("Set %d: %d item missing.", "Favori %d : %d objet manquant.", "Set %d: %d Teil fehlt.")
                                 : pick("Set %d: %d items missing.", "Favori %d : %d objets manquants.",
                                        "Set %d: %d Teile fehlen."),
                    n, missing));
        }
        at<u16>(w, 40) = changed ? kSoundEquip : missing ? kSoundError : kSoundDecide;
    }
}

void equip_sets_leave() {
    g_ask = 0;
    g_msgFrames = 0;
}
