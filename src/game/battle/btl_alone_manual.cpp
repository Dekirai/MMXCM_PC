// The run of a chosen fighter (challenge rule Solo battles; platform/party_options.h): the party list holds
// that one character, the others the story brought are aside. work/tools/fixups.py inserts the calls (its HOOKS
// list) where the translated code needs more than the list says:
//
// - pl_add, pl_del, b_player_layout (an event battle's own lineup): the story's party, not the fighter's.
//   recipe_open and sw_recipe_cheak (Force Metal recipes): the EXP of the story's party opens one, and Cinnamon
//   makes them in the hub, whoever fights. The level a recipe asks for is the fighter's then, not hers: aside she
//   gets no EXP, and 73 of the 77 recipes would stay out of reach (the panel's colour as well: subwin_fmg_menu).
// - set_save_data: a memory card save holds the whole list; the entry the save screen shows has the level of the
//   fighter in place of Mega Man X's (its number of members and their ids come from the list). The screen's own
//   text for the name is "X": an entry with one member who is not Mega Man X, which no other game writes, gets
//   that member's name.
// - b_make_exp_haibun shares a battle's EXP among the list: a guest (Zero against the boss of chapter 1) gets none.
// - The weapon page's sort window offers one name for every character the story has brought (make_cockpit counts
//   them as the field menu opens): in such a run only the fighter's. The count itself stays as it is, since the
//   rule can be switched off while the menu is open.
// - The pages that list the stock (subwin_item_menu, subwin_weapon_menu, subwin_fm_menu, the caption line below them
//   and shop_sell_menu; everything they call works on the same rows) leave out what the others wear and what only
//   they can equip and no shop takes. cockpit, which notes in the Data library what is there, sees the whole lists.
//
// In every other game each of them returns what the original does.
#include "game/battle/battle.h"

#include "game/mdlware.h"
#include "game/memory.h"
#include "platform/challenge.h"
#include "platform/party_options.h"

WholeParty::WholeParty() : open_(party_options::whole_begin()) {}
WholeParty::~WholeParty() {
    if (open_) party_options::whole_end();
}

OnlyFighter::OnlyFighter() : changed_(party_options::only_fighter_begin()) {}
OnlyFighter::~OnlyFighter() {
    if (changed_) party_options::only_fighter_end();
}

FighterLists::FighterLists() : open_(party_options::his_lists_begin()) {}
FighterLists::~FighterLists() {
    if (open_) party_options::his_lists_end();
}

void party_save_image(u8* master) { party_options::whole_image(master); }

s32 party_card_level(s32 level) {
    const s32 id = party_options::alone();
    return id < 0 ? level : static_cast<s32>(mem<s32>(0x804A2CA8u + 212u * static_cast<u32>(id)));
}

bool party_card_name(s16 x, s16 y, u32 members) {
    const s32 id = mem<s8>(members + 1);
    if (mem<s8>(members) != 1 || id < 1 || id > 6) return false;
    disp_dic(x, y, 0, static_cast<s16>(id), 0, 255, 4);
    return true;
}

s32 party_recipe_level(s32 level) {
    const s32 id = challenge::solo_fighter();  // (sw_recipe_cheak has the whole list open: alone() says nobody)
    return id < 0 ? level : static_cast<s32>(mem<s32>(0x804A2CA8u + 212u * static_cast<u32>(id)));
}

s32 party_sort_names(s32 count) { return party_options::alone() < 0 ? count : 1; }

s32 party_sort_member(s32 list, s32 row) {
    const s32 id = party_options::alone();
    return list == 1 && id >= 0 ? id : row;  // (the lists: 1 weapons, 2 sub weapons, 3 Force Metals)
}
