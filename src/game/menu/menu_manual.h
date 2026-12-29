// Menu-side functions reconstructed by hand (menu_manual.cpp, minimap_manual.cpp).
#pragma once

#include "game/engine.h"

void gbaradar();
s32 DoCommunicate(u8* param);
s32 DoProbe(u8* param);
void sub_800976B8(s32 chan, s32 ret);
void entry_gba_item(f32 x, f32 z);
void init_gbaradar_status();
void init_gbaradar();
void load_gba_image(char* state);

// minimap_manual.cpp
void minimap(task_st* t);
// chest_markers_manual.cpp: chest_markers, a clearer mark for the minimap's unopened chests (the
// minimap task calls it after disp_minimap_3d with its work)
void chest_markers_draw(u8* work);

// pause_ext_manual.cpp: the "Extras" entry of the field menu (pause_menu_extras) and its pages. The
// hooks in subwindow.cpp (work/tools/fixups.py) call these; with the entry off each one takes the
// game's own path.
constexpr s32 kPauseExtEntry = 13;  // list entry id = page number (cockpit work +52), unused by the game
void pause_ext_latch();  // the setting, read when the menu opens (field.cpp)
bool pause_ext_on();
s32 pause_ext_entry_at(s32 index, const u32* list);
bool pause_ext_label(s32 entry, s16 x, s16 y);
bool pause_ext_caption(s32 entry);
void pause_ext_page(task_st* t);

// pause_ext_checklist_manual.cpp: the Extras page "Checklist" (every chest and hidden item per area;
// registered in pause_ext_manual.cpp's book).
struct PortText;
const PortText& checklist_title();
void checklist_draw(u8* work, s16 dx);
void checklist_input(u8* work);
// B on the page: true when it went back from an area's pickups to the list (the book plays the cancel sound)
bool checklist_back();
void checklist_leave();
void checklist_field_frame();  // field mode 4, every frame: --checklist-log

// objective_manual.cpp: the story's next objective (the Extras page "Next objective") and the load
// recap (load_recap), read from the chapter, the place and the event flags; the game language's text.
#include <string>
#include <vector>
struct ObjectiveInfo {
    std::string id;     // the rule ("c3.nana"), for the log
    s32 chapter = 0;    // g_scenario
    std::string title;  // "Chapter 3: The Paper Hero" (empty outside chapters 1..10)
    std::string place;  // the area banner's names: "Tianna Camp - Dark Room"
    std::string text;   // the objective
    bool generic = false;  // the chapter's generic line (no rule knew the state)
};
ObjectiveInfo objective_now();
// `text` in lines of at most `room` pixels in the game font of `size` pixels.
std::vector<std::string> objective_wrap(const std::string& text, s32 room, s32 size);
// A place as the area banner names it and a chapter's title ("Chapter 3: The Paper Hero"; empty
// outside chapters 1..10), in the game language, for a saved game (the Extras page "Save slots").
std::string objective_place(s32 stage, s32 area, bool sharedMap);
std::string objective_chapter_title(s32 scenario);
void objective_recap_arm();     // a save was loaded (set_load_data, btl_randomizer_manual.cpp)
void objective_field_frame();   // field mode 4, every frame: the recap window, --objective-log

// challenge_select_manual.cpp: the Challenges window after the title's New Game (challenge_select,
// platform/challenge.h); title_task (game.cpp) opens it and runs it once a frame
void challenge_select_open(bool ngPlus);  // ngPlus: with the line of what comes along (new_game_plus.h)
s32 challenge_select_frame();  // 0 open, 1 Start (the rules chosen), -1 back to the title's menu
const PortText& challenge_rule_help(int rule);  // what a rule (challenge::Rule) blocks: 380 pixels, small

// leave_game_manual.cpp: the question before the game is left (platform/leave_game.h), on the title and on the
// Extras book's start page, and the title menu's entry "Exit game"
void leave_game_ask(bool inGame);  // opens it, the cursor on No; inGame: it says what is lost
bool leave_game_asking();
void leave_game_close();
s16 leave_game_input();  // once a frame while it asks: the game's sound to play (-1 none); Yes ends the program
void leave_game_draw();
constexpr s16 kTitleExitUp = 12;  // how much higher the title's menu stands with the entry
void leave_game_title_entry(s16 y, u32 level);  // level: its brightness, 0..255

// pause_ext_challenge_manual.cpp: the Extras page "Challenges" (registered in pause_ext_manual.cpp's
// book), always listed: the rules of a challenge run and the badges
const PortText& challenge_page_title();
void challenge_page_draw(u8* work, s16 dx);
void challenge_page_input(u8* work);
void challenge_page_leave();
bool challenge_page_back();
// Solo battles: who fights (challenge::solo_fighter: a character's name, or the first of the formation)
const PortText& challenge_fighter_text(int fighter);
