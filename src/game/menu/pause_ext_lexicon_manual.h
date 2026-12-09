// pause_ext_lexicon_manual.cpp: the Extras book's page "Enemy lexicon" (pause_ext_manual.cpp's kPages).
#pragma once

#include "game/port_text.h"

extern const PortText kLexiconTitle;
void lexicon_page_draw(u8* work, s16 dx);  // work: the cockpit work (task + 24); dx: the slide-in offset
void lexicon_page_input(u8* work);
const PortText* lexicon_page_closed();     // the enemy data cannot be read: the note shown instead
void lexicon_page_leave();
bool lexicon_page_back();                  // B: true when the page took it (an enemy's details back to the list)
