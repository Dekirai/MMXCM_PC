// Reading the settings menu with a controller (menu_scroll.cpp): both sticks scroll at one speed on every
// page, in the areas that scroll by themselves (the lexicon's list, the spoiler log) and in popups, and the
// D-pad scrolls through stretches of text without anything to focus instead of jumping over them. Mouse and
// keyboard keep ImGui's own scrolling.
#pragma once

#include <string>
#include <string_view>

namespace menu_scroll {

// ---- overlay.cpp
// The menu (or a dialog) opens: nothing of the last time goes on. The log gets the sticks' positions, here and when a
// stick first scrolls.
void opened();
// Every menu frame, the rest:
// Between the backend's NewFrame and ImGui's: takes the sticks out of ImGui's input (its own scrolling with
// the left stick is far faster and only knows the focused window) and checks the D-pad's move.
void before_new_frame();
// Right after ImGui's NewFrame: scrolls.
void after_new_frame();
// Something on the page keeps the controller's B for itself (it leaves the spoiler log or the lexicon's
// list): it does not close the menu.
bool takes_cancel();

// ---- the pages
// The child window begun last is the settings menu's page (settings_menu.cpp, every menu frame).
void page(const char* name);
// The section a line belongs to, as a part of the line (or a fixed text); empty: the line does not say.
using SectionOf = std::string_view (*)(std::string_view line);
// A read-only text with a scroll bar of its own, wrapped to its width; a controller jumps to the lines where
// `section` changes. The text can be marked and copied with the mouse and Ctrl+C.
void text_box(const char* label, std::string& text, SectionOf section, float height);
// The footer's line that names the controller's buttons, as long as fits into `width` (empty without a
// controller).
std::string help(float width);
// The same in full, on the Hotkeys page (nothing without a controller).
void buttons_line();

// --test-menu-pad: a line of menu_pad.csv for the menu frame just built.
void test_row();

}  // namespace menu_scroll
