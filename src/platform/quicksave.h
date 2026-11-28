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
#pragma once

#include "common/types.h"

#include <string>
#include <vector>

struct task_st;

namespace quicksave {

enum Slot { kQuick, kAuto, kSlotCount };

// After the command line was read (test switches).
void init();
// Every frame (host_frame), between two game frames: test switches, the autosave, the state of a
// quick load in progress.
void frame();

// The quick save key and the menu's Save button: saves now when it is safe, else a notification
// says why not.
void request_save();
// The quick load key and the menu's Load buttons: on the title screen the slot loads at once; in the
// field a confirmation comes first (unless `confirmed`), then the game returns through the title.
void request_load(Slot slot, bool confirmed);

// For the settings menu.
struct Info {
    bool valid = false;
    std::string text;   // "Chapter 2 · Central Tower - Command Room · 1:23:45"
    std::string when;   // "saved 27 Nov 14:03"
};
Info info(Slot slot);
std::string save_blocker();  // why saving is not possible right now (empty: it is)
std::string load_blocker();  // why loading is not possible right now (empty: it is)
bool load_needs_confirmation();  // loading now leaves a running game (in the field)
bool busy();                     // a quick load is on its way

// The title screen waits for Start or a menu choice (the boss rush starts from there as well).
bool title_idle();
// A slot's game state for other modes that start from it (the boss rush): the master work area as
// set_load_data takes it (XOR undone, CRC checked), the slot's chapter and its summary line. False
// when there is no valid slot (`error` says why; empty: there is none).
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
