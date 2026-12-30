// Battle functions reconstructed by hand (btl_manual.cpp, btl_cockpit_manual.cpp).
#pragma once

#include "game/engine.h"
#include "game/memory.h"

s32 b_make_task(CodeAddr func, task_st* parent, u32 prio);
void make_battle(task_st* t);
void battle_appear_300(task_st* t);
void battle_appear_200(task_st* t);
void player_task_idle(task_st* t);
void player_task_appear_wait(task_st* t);
void battle_sensei_wait(task_st* t);
void damage_mess_disp(task_st* t);

// btl_cockpit_manual.cpp
void battle_cockpit(task_st* t);
s32 disp_fs_navi(u8* a1);
s32 disp_navi(u8* a1);
s32 xorder_cursor_disp(s32 a1);

// btl_info_manual.cpp: the port's enemy information (battle_info), drawn by battle_cockpit after its
// own parts with the frame's cockpit flags; returns at once with the option off
void battle_info_draw(u32 cockpitFlags);
// ... and whether a battle menu (b_menu_task and the Z menus), the analyzer, an Action Trigger, a Final
// Strike or the results are on screen (they cover the top of the screen, and some read the C stick)
bool battle_hud_covered();

// btl_auto_manual.cpp: auto battle (auto_battle). get_control passes player 1's controller state
// before the game turns it into g_pad[0]: in battle the C stick turns auto battle on and off, and
// while it is on the presses of the command input are added (A, X, Y, the D-pad for the target, B to
// let a Final Strike go). battle_cockpit draws its badge after battle_info_draw. Both return at once
// with the option off, so the game reads and draws exactly as without it.
struct PADStatus;
void battle_auto_pad(PADStatus* status);
void battle_auto_draw(u32 cockpitFlags);
// ... and a save was loaded (set_load_data, btl_randomizer_manual.cpp): auto battle turns itself off
void battle_auto_loaded();

// btl_difficulty_manual.cpp: the difficulty options (platform/difficulty.h); fixups.py inserts the
// calls into the translated functions
void difficulty_enemy_setup(u32 unit);          // b_enemy_add, em24_skill185: life energy set up
s32 difficulty_damage(s32 target, s32 damage);  // btl_damage: the damage of a hit or heal
void difficulty_results();                      // make_result: EXP and zenny of the battle

// btl_cheats_manual.cpp: the Cheats tab's battle and reward cheats (platform/cheats.h); fixups.py
// inserts the calls into the translated functions
s32 cheat_damage(s32 target, s32 damage, s32 flags);  // btl_damage: the hit (invincible party, damage)
void cheat_damage_apply(s32 target, s32 damage);       // btl_damage: before it is applied (one-hit kills)
bool cheat_always_escape();                            // b_pl_esc: after the escape roll
s32 cheat_fm_hazard_level(s32 level);                  // b_fm_hz_check: the overload level
void cheat_results();                                  // make_result: EXP, zenny, Force Metal Energy

// btl_ngplus_manual.cpp: New Game+ (platform/new_game_plus.h) and Spider after chapter 6
// (platform/party_options.h); fixups.py inserts the call into pl_add
bool ngplus_keep_on_join(s32 id);  // pl_add: the joining character keeps its carried status block

// btl_ngplus_enemies_manual.cpp: stronger enemies in New Game+ (platform/ngplus_enemies.h); fixups.py
// inserts the calls into the translated functions
void ngplus_enemy_called(s32 caller);  // b_enemy_add2, em15_skill143: unit `caller` calls the enemy set up next
void ngplus_enemy_setup(u32 unit);     // b_enemy_add, em24_skill185: the enemy's record is copied

// btl_party_manual.cpp: how many of the party fight (platform/party_options.h); fixups.py inserts the
// calls into the translated functions
void party_battle_built(s32 battle);  // make_battle_core, battle_event_die: after b_player_layout
void party_battle_over();             // battle_in_fin: the battle hands over to the next mode
struct PartyResults {                 // battle_result: while it lives the party is the fighters only
    PartyResults();
    ~PartyResults();
    PartyResults(const PartyResults&) = delete;
    PartyResults& operator=(const PartyResults&) = delete;
};

// btl_level_manual.cpp: the level limit of a New Game+ and the level table above 99
// (platform/level_limit.h); fixups.py inserts the calls into everything that reads the table
bool pl_level_max(s32 level);                         // nothing more to gain at this level
s16* pl_level_row(s32 id, s32 level);                 // the table's step from `level` to the next one
s32 pl_exp_total(s32 id, s32 level);                  // the EXP at which `level` is reached
s32 pl_exp_to_next(s32 id, s32 level, s32 exp);       // status page: the EXP missing to the next level
s32 pl_exp_gauge(s32 id, s32 level, s32 exp);         // field menu: the EXP gauge, 0..160
s32 pl_level_digits(s32 level);                       // digits to draw: 2, from level 100 on 3
s32 pl_level_x(s32 level, s32 two, s32 three);        // where they start

// btl_solo_manual.cpp: the chosen fighter of a Solo battles run (platform/party_options.h); fixups.py
// inserts the calls into pl_del and pl_add
bool party_keeps_member(s32 id);  // pl_del: the character stays in the party
void party_rejoins(s32 code);     // pl_add: the character is in the party already

// btl_alone_manual.cpp: in that run the party is the chosen fighter alone (platform/party_options.h);
// fixups.py inserts the calls into pl_add, pl_del, b_player_layout, b_make_exp_haibun, set_save_data (memcard.cpp)
// and the field menu's recipe_open, sw_recipe_cheak, subwin_fmg_menu, sw_sort_control and sw_sortwin_move; and into the
// pages that list the stock: subwin_item_menu, subwin_weapon_menu, subwin_fm_menu, sw_disp_caption, shop_sell_menu
struct WholeParty {  // while it lives the party list is the story's, with the others
    WholeParty();
    ~WholeParty();
    WholeParty(const WholeParty&) = delete;
    WholeParty& operator=(const WholeParty&) = delete;

private:
    bool open_;
};
struct OnlyFighter {  // while it lives the party list is without a battle's guest, who gets no EXP
    OnlyFighter();
    ~OnlyFighter();
    OnlyFighter(const OnlyFighter&) = delete;
    OnlyFighter& operator=(const OnlyFighter&) = delete;

private:
    bool changed_;
};
struct FighterLists {  // while it lives the weapon, sub weapon and Force Metal lists are without what he has no use for
    FighterLists();
    ~FighterLists();
    FighterLists(const FighterLists&) = delete;
    FighterLists& operator=(const FighterLists&) = delete;

private:
    bool open_;
};
struct SellLists {  // shop_sell_menu sees spare starting weapons at their selling price
    SellLists();
    ~SellLists();
    SellLists(const SellLists&) = delete;
    SellLists& operator=(const SellLists&) = delete;

private:
    struct Offer {
        u32 record, reserved;
        s32 price;
        u16 flags;
    } offers_[8]{};  // the seven starting weapons and Zero's return
    bool open_;
};
void party_save_image(u8* master);           // the copy of the master work area that is saved
s32 party_card_level(s32 level);             // the level on the save screen: `level` is Mega Man X's
bool party_card_name(s16 x, s16 y, u32 members);  // ... and the name, if it is not his (`members`: count, ids)
s32 party_recipe_level(s32 level);           // the level a Force Metal recipe asks for: `level` is Cinnamon's
s32 party_sort_names(s32 count);             // the weapon page's sort window: the characters it offers, of `count`
s32 party_sort_member(s32 list, s32 row);    // ... and the character of a row

// btl_randomizer_manual.cpp: the randomizer (platform/randomizer.h); fixups.py inserts the call into
// set_load_data (memcard.cpp)
void randomizer_loaded(const u8* master);  // set_load_data: the master work area just loaded
// ... and into b_sub_damage_calc (btl_calc.cpp): the amount of a sub weapon attack (platform/story_bosses.h)
s32 story_boss_sub_amount(s32 attacker, s32 target, u32 effect, s32 amount);
// ... and into b_pl06_act_trg_lv_check (btl_players.cpp): enemy `enemy` is defeated; true: Axl's form is dealt with
// (also a form he learns boss by boss, platform/axl_forms.h)
bool story_boss_early_form(s32 enemy);
// ... and into get_bonus_exp (btl_boss_out.cpp): true: a moved boss has no weak point to hit, the place's own one has
bool story_boss_weak_point();
s32 story_boss_bonus_turns(s32 turns);  // the turns for scoring only, when fewer than three face a moved boss

// btl_axl_forms_manual.cpp: a Solo battles run whose Axl learns his forms boss by boss (platform/axl_forms.h);
// fixups.py inserts the calls into the translated functions
u32 axl_forms_locked();                                // pl06_act_trg, pl06_act_trg_disp: forms he does not have
void axl_forms_learned(s32 id, u32 forms);             // battle_result: the noted forms are added
bool axl_trigger_refused(const u8* unit);              // b_player_turn: R, as with too little Weapon Energy
bool axl_form_hidden(s32 id, s32 row);                 // subwin_status2_menu: a row of the list of skills
void axl_forms_status_note(s32 id, s16 x, s16 y);      // ... below the list: why there is no form in it
// ... and battle_cockpit's (btl_cockpit_manual.cpp): the navigator's grey Action Trigger, why R was refused
bool axl_trigger_none(u32 unit);
void axl_trigger_note_draw(u32 cockpitFlags);

// btl_start_gear_manual.cpp: the randomizer's starting equipment; fixups.py inserts the call into pl_add
void randomizer_on_join(s32 who);  // pl_add: before the equipment is taken from the stock

// btl_challenge_manual.cpp: challenge runs (platform/challenge.h); fixups.py inserts the calls into the
// translated functions (b_menu_main, b_menu_task, b_z_sub_tank, b_z_item, b_z_hyper_mode, b_pl_z_esc,
// subwin_subtank_menu, subwin_fm_menu, shop_buy_menu, shop_trade_menu, pl_add)
bool challenge_battle_row(s32 row, bool enabled);  // b_menu_main: a battle menu entry can be chosen
bool challenge_battle_help(u8* menu);              // b_menu_task: true when it drew the help band's line
void challenge_battle_lost();                     // battle_event_die: a defeat ends the rule Ironman
s32 challenge_die_choice();                       // b_die_task: where its cursor starts
bool challenge_retry_refused(s32 choice);         // ... true: Retry or Load is not offered (True Ironman; the buzzer)
u32 challenge_retry_color(s32 choice);            // ... and grey
bool challenge_retry_note(s32 choice);            // ... true: it drew what is lost, in place of the choice's help
// the memory card's slots 0..7, true: the run of its save is over (True Ironman)
bool challenge_card_refused(s32 slot);            // mc_selection: A to load it, as on an empty slot
bool challenge_card_note(s32 slot);               // ... and its text, in place of the game's line
bool challenge_card_mark(s32 slot, s16 y);        // disp_mc: its mark, in place of a cleared game's sign
bool challenge_z_blocked(s32 kind);                // the Z shortcut: 0 Sub Tank, 1 Item, 3 Hyper Mode
s32 challenge_z_refuse(u8* work);                  // the buzzer, back to the command input
bool challenge_blocks_escape();                    // b_pl_z_esc: as a battle that cannot be run from
bool challenge_blocks_sub_tank();                  // subwin_subtank_menu: as too little energy
bool challenge_blocks_force_metals();              // subwin_fm_menu: putting one on
bool challenge_blocks_purchase();                  // shop_buy_menu, shop_trade_menu
void challenge_on_join(s32 id);                    // pl_add: before pl_status_set
void challenge_party_start();                      // the party's Force Metals off: New Game+ carries them; the rule added later

// btl_recipes_manual.cpp: Force Metal recipes that need a Final Strike or Cinnamon, while neither can be in a battle
// (Solo battles, battle_fighters); fixups.py inserts the calls into the translated functions
bool recipe_victim(s32 id);                 // b_hit_effect_entry: a hit on character `id` can open Fire/Water/Thunder Resist
void recipe_trigger_used();                 // b_act_trg: the game has counted an Action Trigger
void recipe_turn_damage(s32 damage);        // b_player_turn: what a fighter did to the enemies in their turn
void recipe_check_triggers();               // recipe_open (the field menu opens), subwin_fmg_menu and the page's list
bool recipe_condition(s16 x, s16 y, s32 id);  // subwin_fmg_menu: true when it drew the changed condition

// btl_trigger_time_manual.cpp: more time for the timed presses (action_trigger_time); fixups.py inserts
// the calls into disp_at_ready_go, the characters' plNN_act_trg, b_final_strike and b_fs_check. Off, the
// clocks get nothing added and every value is the original one.
void trigger_time_begin();                          // disp_at_ready_go: a mini game starts
s32 trigger_time_hold(bool pressed, s32 quick);     // added to a timer: 1 when this frame does not count
s32 trigger_time_turn(s32 turns);                   // ... Cinnamon's, with the turns of the stick so far
void trigger_time_reels(u32 speeds);                // Marino's three reel speeds (u16)
s32 trigger_time_volley(s32 time, u32 running);     // Ultimate Armor: the timer, the three attacks' flags
s32 trigger_time_command(s32 window);               // Absolute Zero: added to the window of a command
s32 trigger_time_command_held();                    // ... and, the same, to the whole time
s32 trigger_time_strike();                          // Final Strike: added to the attack time
s32 trigger_time_frames(s32 frames);                // a length in frames, longer with the option
