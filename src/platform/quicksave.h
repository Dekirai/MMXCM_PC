// Quick save and autosave (quicksave.cpp): the game's own save data, written into two slots of
// their own beside the memory card and loaded the way the game loads a memory card save.
//
// A slot holds what a memory card slot holds: the game's master work area (0x804A2060, 0x1898
// bytes: stage, area, chapter, event flags, party, status and items, play time, options, records)
// prepared as set_save_data prepares it (the frame and pause counters cleared, the previous stage
// -1, the CRC of mc_load, every byte XOR 0x5A), with the field and this area's entrance as the
// place to start, as a save point stores its own. Unlike a memory card save it does not count as
// a save for the game's records (save count, the battle counter). A small header beside it names
// the chapter, area and play time for the menu and keeps the exact position.
//
// Saving reads game memory only, between two frames, and only while Mega Man X walks freely in
// the field (no event, conversation, menu, shop, battle, transition or loading). Loading goes
// through the game's own load path: from the title screen at once, from the field after a
// confirmation the way a game over's Continue returns to the title's load (g_gameMode 11,
// g_gameMode2 -2), where set_load_data takes the slot instead of the memory card's. The memory
// card (save/cardA) is never read or written by any of this. Files: save/quick/quick.sav and
// save/quick/auto.sav (written to a temporary file first, then renamed).
//
// The field menu's Extras page "Save slots" (menu/pause_ext_slots_manual.cpp) adds ten slots of the
// same kind (save/quick/slot1.sav ... slot10.sav), saved and loaded from the open menu by the same
// rules, and a preview picture beside each slot (slotN.png, quick.png, auto.png: 192x144, the scene
// of the frame before the menu opened, or before the quick save or the autosave).
#pragma once

#include "common/types.h"

#include <string>
#include <vector>

struct task_st;

namespace quicksave {

enum Slot { kQuick, kAuto, kSlot1, kSlotCount = kSlot1 + 10 };
constexpr int kMenuSlots = kSlotCount - kSlot1;  // the Extras page's own slots (1..10)

// The slot's place in the per-save side files (randomizer, equipment sets, saves of a game with a
// cheat): "quick", "auto", "slot1" ... "slot10".
std::string place(Slot slot);

// After the command line was read (test switches).
void init();
// Every frame (host_frame), between two game frames: test switches, the autosave, the state of a
// quick load in progress.
void frame();

// The quick save key and the menu's Save button: saves now when it is safe, else a notification
// says why not.
void request_save();
// The quick load key and the menu's Load buttons: on the title screen the slot loads at once; in the
// field a confirmation comes first (unless `confirmed`), then the game returns through the title. Every load of a
// slot goes through it (the field menu's too): a save whose run is over (True Ironman) is refused here.
void request_load(Slot slot, bool confirmed);

// For the settings menu.
struct Info {
    bool valid = false;
    std::string text;   // "Chapter 2 · Central Tower - Command Room · 1:23:45"
    std::string when;   // "saved 27 Nov 14:03"
    bool locked = false;  // its run is over (True Ironman, challenge::save_locked; `text` says so): not to be loaded
};
Info info(Slot slot);
std::string save_blocker();  // why saving is not possible right now (empty: it is)
std::string load_blocker();  // why loading is not possible right now (empty: it is)
bool load_needs_confirmation();  // loading now leaves a running game (in the field)
bool busy();                     // a quick load is on its way

// ---- the Extras page "Save slots"

// What the page shows of a slot (read once per change of its file).
struct SlotInfo {
    bool exists = false;  // a file is there
    bool valid = false;   // it can be loaded (else damaged or of another game)
    s64 savedAt = 0;      // seconds since 1970
    s32 scenario = 0, stage = 0, area = 0;
    u32 playFrames = 0;
    u8 party[8] = {};        // count, ids
    s32 leaderLevel = 0;
    bool sharedMap = false;  // event flag 747 of the save (every area of a stage named as the stage)
    bool locked = false;     // its run is over (True Ironman, challenge::save_locked): it cannot be loaded
};
SlotInfo slot_info(Slot slot);
// The files are read again at the next slot_info (the page is entered); the generation counts every
// change (a save, a deletion, a refresh), so the page knows when to read a picture again.
void refresh_slots();
u32 slot_generation();
// The slot's preview picture (kPreviewW x kPreviewH, RGBA8, top-down); false when it has none.
constexpr int kPreviewW = 192, kPreviewH = 144;
bool preview(Slot slot, std::vector<u8>& rgba);

// Why the open field menu cannot save or load: decided when it opened, from the field as it was
// then (the quick save's and the quick load's rules, the menu itself aside).
enum class Refusal {
    kNone, kBusy, kBattle, kNotField, kCutScene, kWorldMap, kAreaChange, kMenu, kShop, kSaveScreen,
    kConversation, kEvent, kTransition, kReset, kCountdown, kArea, kDebugMenus,
};
// pause_ext_latch (the field menu opens with the Extras entry on): what the menu may do, and the
// scene of the frame before for the previews.
void menu_opened();
Refusal menu_save_refusal();
Refusal menu_load_refusal();
// Saves into `slot` now, from the open field menu (the game is not changed). False: not written.
bool menu_save(Slot slot);
// Loads `slot` once the field menu has closed and Mega Man X walks freely again, the quick load's
// own way from there (as a confirmed quick load key).
void menu_load(Slot slot);
// Deletes a slot of the page (its save and its picture).
bool remove(Slot slot);

// The title screen waits for Start or a menu choice (the boss rush starts from there as well).
bool title_idle();
// The autosave runs (autosave=area, or --test-autosave in an automated run).
bool autosave_enabled();
// A New Game+ or a boss rush can start now: the title screen waits (title_idle) or shows the Challenges
// window (game.h kTitleModeChallenges), which they take the place of. A quick load wants title_idle.
bool title_ready();
// Why the F1 menu cannot start one, a sentence for its button; nullptr when it can: now, or once the
// title screen has faded in (the menu pauses the game, so a menu opened during the fade has to take the
// request for afterwards).
const char* title_start_blocker();
// A slot's game state for other modes that start from it (the boss rush): the master work area as
// set_load_data takes it (XOR undone, CRC checked), the slot's chapter and its summary line. False
// when there is no valid slot, or its run is over (`error` says why; empty: there is none).
bool read_master(Slot slot, std::vector<u8>& master, s32& chapter, std::string& summary, std::string& error);

// Hooks in the game code (port additions, inert unless a quick load runs).
// title_task: a quick load waiting at the title applies the slot (heya_status_init and
// set_load_data, as the title's Load does); true: the title goes on into the game.
bool title_load();
// field mode 4: a confirmed quick load ends the field (sets g_gameMode 11, g_gameMode2 -2).
bool leave_field();
// field mode 5: keeps g_gameMode 11 / g_gameMode2 -2 while the field fades out for a quick load.
void leaving_field();
// field mode 3: the exact position of a loaded quick save (quick_load_position=exact).
void place_player();

}  // namespace quicksave
