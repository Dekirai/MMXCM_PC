// pause_ext_randomizer_manual.cpp: the Extras book's page "Randomizer" (pause_ext_manual.cpp's kPages),
// listed only while the game in play is randomized.
#pragma once

#include "game/port_text.h"

extern const PortText kRandomizerTitle;
void randomizer_page_draw(u8* work, s16 dx);  // work: the cockpit work (task + 24); dx: the slide-in offset
void randomizer_page_input(u8* work);
void randomizer_page_leave();
bool randomizer_page_back();    // B: true when the page took it (the spoiler question or view closes)
bool randomizer_page_listed();  // a randomized game is in play
