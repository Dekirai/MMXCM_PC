// Challenge runs (platform/challenge.h) in the game: work/tools/fixups.py inserts the calls (its HOOKS
// list, applied only where this file exists) into the translated functions. Every rule blocks the
// action the way the game blocks one, never by a penalty afterwards:
//
// - b_menu_main (the battle menu: 0 Sub Tank, 1 Item, 2 Defense, 3 Hyper Mode / Cooldown, 4 Run,
//   5 Analyze) sets each entry's "can be chosen" byte (+98 + row of the menu work) once when the menu
//   opens; challenge_battle_row clears it for a blocked entry, so the game draws it grey and A plays
//   its buzzer. The Cooldown entry (Hyper Mode already on) stays. While the cursor is on an entry a
//   rule greyed (an entry the game itself greys, as Run in a boss battle, keeps the game's own help:
//   "Cannot run from this battle"), b_menu_task's help band shows challenge_battle_help's line instead
//   of the game's.
// - The Z button's shortcut (the Options page: Sub Tank, Item, Hyper Mode, Run, ...): b_z_sub_tank,
//   b_z_item and b_z_hyper_mode refuse with the buzzer and leave the fighter at its command input
//   (challenge_z_refuse), as the game's own refusals end; b_pl_z_esc takes the game's own path of a
//   battle that cannot be run from (buzzer, "Cannot run from this battle").
// - The field menu's Sub Tank page (subwin_subtank_menu): A on a recovery gets the buzzer, as with too
//   little energy. Its Force Metal page (subwin_fm_menu): A on a Force Metal gets the buzzer; taking
//   one off stays allowed.
// - The shops: shop_buy_menu's A on an article gets the buzzer, as without the zenny, and so does
//   shop_trade_menu's (the weapon trade-in costs zenny). Selling stays.
// - pl_add: right before pl_status_set, a joining character's Force Metals go back to the stock (as
//   pl_del and the Force Metal page take them off), so nobody joins with one on; the maximum of the
//   life energy, which a character of a New Game+ brings along with their bonus, loses it, and pl_add
//   then fills the life energy up to it. (The chosen fighter of a Solo battles run gets its starting EXP
//   there too: party_options::joining.)
#include "game/battle/battle.h"

#include "common/log.h"
#include "game/mdlware.h"
#include "game/memory.h"
#include "game/port_text.h"
#include "game/sound.h"
#include "platform/challenge.h"
#include "platform/party_options.h"

namespace {

constexpr u32 kStatusBlocks = 0x804A2CA8u, kBlockSize = 212;
constexpr u32 kFmStock = 0x804A3328u;  // {u16 id, u8 in stock, u8 equipped} x 100
constexpr int kFmStockCount = 100, kFmSlots = 4;
constexpr u32 kPartyList = 0x804A3294u;

// The battle menu rows the rules greyed when the menu was last set up (bit per row; rows the game
// itself greys are not set: their help stays the game's).
u32 g_greyedRows = 0;

const PortText kBlockedNote{{"Not allowed in this challenge run.", "Interdit dans ce défi.",
                             "In dieser Challenge nicht erlaubt."},
                            576};

// The fighter whose command input is open (b_menu_main's v6).
u32 current_fighter() {
    const u32 base = static_cast<u32>(G<s32>(0x805ABDF8));
    return base + 43896u * mem<u32>(base + 614712);
}

// A battle menu row a rule greys (the Cooldown of a Hyper Mode already on is never blocked).
bool row_blocked(s32 row, u32 fighter) {
    switch (row) {
    case 0: return challenge::blocks(challenge::kNoSubTanks);
    case 1: return challenge::blocks(challenge::kNoBattleItems);
    case 3: return challenge::blocks(challenge::kNoHyperMode) && !mem<u32>(fighter + 584);
    case 4: return challenge::blocks(challenge::kNoEscape);
    default: return false;
    }
}

// Takes character `id`'s Force Metals off into the stock; returns how many.
int strip_force_metals(s32 id) {
    const u32 st = kStatusBlocks + kBlockSize * static_cast<u32>(id);
    int taken = 0;
    for (int k = 0; k < kFmSlots; ++k) {
        const u32 slot = st + 192 + 2u * static_cast<u32>(k);
        const s16 fm = mem<s16>(slot);
        if (fm <= 0) continue;
        for (int e = 0; e < kFmStockCount; ++e) {
            const u32 entry = kFmStock + 4u * static_cast<u32>(e);
            if (mem<u16>(entry) != static_cast<u16>(fm) || !mem<u8>(entry + 3)) continue;
            --mem<u8>(entry + 3);
            ++mem<u8>(entry + 2);
            break;
        }
        mem<s16>(slot) = -1;
        ++taken;
    }
    return taken;
}

// A rule blocked an action (called on the button press only; the log of the checks).
bool refused(challenge::Rule r, const char* what) {
    if (!challenge::blocks(r)) return false;
    log_info("challenge: %s refused (%s)", what, challenge::text(1u << r).c_str());
    return true;
}

}  // namespace

bool challenge_battle_row(s32 row, bool enabled) {
    if (row < 0 || row > 5) return enabled;
    const u32 bit = 1u << row;
    if (!enabled || !row_blocked(row, current_fighter())) {
        g_greyedRows &= ~bit;
        return enabled;
    }
    g_greyedRows |= bit;
    static const char* const kRows[6] = {"Sub Tank", "Item", "Defense", "Hyper Mode", "Run", "Analyze"};
    log_info("challenge: battle menu entry %s greyed", kRows[row]);
    return false;
}

bool challenge_battle_help(u8* menu) {
    if (at<u16>(menu, 74)) return false;  // (a sub-menu is open: its own help)
    const s32 row = at<s16>(menu, 82);
    if (row < 0 || row > 5 || !((g_greyedRows >> row) & 1u)) return false;
    disp_port_text(32, 24, kBlockedNote, 0, 5, 24);
    return true;
}

bool challenge_z_blocked(s32 kind) {
    switch (kind) {
    case 0: return refused(challenge::kNoSubTanks, "the Z shortcut's Sub Tank");
    case 1: return refused(challenge::kNoBattleItems, "the Z shortcut's Item");
    case 3: return refused(challenge::kNoHyperMode, "the Z shortcut's Hyper Mode");
    default: return false;
    }
}

s32 challenge_z_refuse(u8* work) {
    Se_On(0, 3, 0);  // the buzzer, as the game's own refusals
    work[1] = 1;     // back to the command input (where b_z_hyper_mode's refusal ends)
    work[2] = 0;
    return 1;
}

bool challenge_blocks_escape() { return refused(challenge::kNoEscape, "the Z shortcut's Run"); }
bool challenge_blocks_sub_tank() { return refused(challenge::kNoSubTanks, "the field menu's Sub Tank"); }
bool challenge_blocks_force_metals() { return refused(challenge::kNoForceMetals, "putting on a Force Metal"); }
bool challenge_blocks_purchase() { return refused(challenge::kNoShopping, "a purchase"); }

void challenge_on_join(s32 id) {
    party_options::joining(id);  // (the chosen fighter of a Solo battles run: its first level)
    if (id < 0 || id >= 16 || !challenge::blocks(challenge::kNoForceMetals)) return;
    const int n = strip_force_metals(id);
    if (!n) return;
    mem<s32>(kStatusBlocks + kBlockSize * static_cast<u32>(id) + 20) = get_pl_max_le(id, -1, -1, -1, -1);
    log_info("challenge: character %d joined: %d Force Metal(s) back to the stock (no Force Metals)", id, n);
}

void challenge_party_start() {
    if (!challenge::blocks(challenge::kNoForceMetals)) return;
    const u8 count = mem<u8>(kPartyList);
    for (u8 i = 0; i < count && i < 7; ++i) {
        const s32 id = mem<u8>(kPartyList + 1 + i);
        if (id < 0 || id >= 7 || !strip_force_metals(id)) continue;
        // life energy as subwin_fm_menu works it out after a change
        const u32 st = kStatusBlocks + kBlockSize * static_cast<u32>(id);
        alignas(8) u8 out[96] = {};
        b_get_status(out, mem<s32>(st + 4));
        mem<s32>(st + 12) = at<s32>(out, 4);
        mem<s32>(st + 20) = at<s32>(out, 8);
        if (mem<s32>(st + 12) > mem<s32>(st + 20)) mem<s32>(st + 12) = mem<s32>(st + 20);
        log_info("challenge: character %d has no Force Metals on from now on (no Force Metals)", id);
    }
}
