// The randomizer (platform/randomizer.h) in set_load_data: work/tools/fixups.py inserts the call (its
// HOOKS list) right after set_load_data copied the master work area of the save being loaded (the
// memory card's load, a quick load, the boss rush's start and return). A save a randomized game made
// brings its tables back; any other save gets the original tables. It only changes the treasure
// box, shop and price tables in main.dol's data, never the loaded data itself. The achievements'
// cheat lock looks the save up too (a save made in a game with a cheat marks the loaded game); it
// only reads. The load recap (objective_manual.cpp) is armed here as well, the equipment sets
// (platform/equip_sets.h), the challenge rules (platform/challenge.h) and the run's code
// (platform/run_code.h) of the save are looked up, and auto battle (btl_auto_manual.cpp) turns itself off.
//
// Randomized story bosses (platform/story_bosses.h): story_boss_sub_amount in b_sub_damage_calc fits a boss's sub
// weapon attacks to the place he fights at; his values come through ngplus_enemy_setup. story_boss_early_form in
// b_pl06_act_trg_lv_check keeps the form Axl learns from a boss who is defeated before Axl joins; in a run where he
// learns them boss by boss (platform/axl_forms.h) it notes the ones the game takes for known. story_boss_weak_point in
// get_bonus_exp gives the EXP bonus's points for a weak point where the moved boss has none. story_boss_bonus_turns
// allows a smaller party more turns against a moved boss, without changing the battle's counter.
#include "game/battle/battle.h"

#include "game/battle/battle_manual.h"
#include "game/menu/menu_manual.h"
#include "platform/achievements.h"
#include "platform/axl_forms.h"
#include "platform/challenge.h"
#include "platform/equip_sets.h"
#include "platform/party_options.h"
#include "platform/randomizer.h"
#include "platform/run_code.h"
#include "platform/story_bosses.h"

void randomizer_loaded(const u8* master) {
    party_options::loaded();  // (the party of a save is whole)
    randomizer::loaded(master);
    achievements::save_loaded(master, "the loaded save");
    equip_sets::loaded(master);  // the field menu's equipment sets of this save (pause_ext_equip_manual.cpp)
    challenge::loaded(master);   // the challenge rules of this playthrough
    run_code::loaded(master);    // the code it can be shared with
    objective_recap_arm();  // the load recap (load_recap) once the field is free
    battle_auto_loaded();   // a loaded game begins with the player in command (auto_battle)
}

s32 story_boss_sub_amount(s32 attacker, s32 target, u32 effect, s32 amount) {
    return story_bosses::sub_weapon_amount(attacker, target, effect, amount);
}

bool story_boss_early_form(s32 enemy) { return axl_forms::beaten(enemy) || story_bosses::early_form(enemy); }

bool story_boss_weak_point() { return story_bosses::weak_point_given(); }

s32 story_boss_bonus_turns(s32 turns) { return story_bosses::bonus_turns(turns); }
