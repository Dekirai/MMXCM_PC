// Leaving the game from inside it: the title menu's entry "Exit game", the start page of the field menu's Extras
// book (both ask in a window of the game: menu/leave_game_manual.cpp) and the settings menu's button (its popup is
// here). Each asks first. Yes ends the program the way closing its window does (host_quit); the window's button and
// Alt+F4 still ask nothing.
#pragma once

#include <string>

namespace leave_game {

// The running game was saved: a memory card slot, the quick save, the autosave or a slot of the Extras page. The
// title forgets it: every game starts there, also a quick load's.
void saved();
void forget();
// "Last save: 4 min ago" in a game language (0 English, 1 French, 2 German); empty when the running game was not
// saved since it was started or loaded.
std::string last_save(int language);

// The settings menu (English): the footer's button, its question (every menu frame), and the menu closed.
inline constexpr const char* kButton = "Exit game...";
void draw_button();
void draw_popup();
void menu_closed();

}  // namespace leave_game
