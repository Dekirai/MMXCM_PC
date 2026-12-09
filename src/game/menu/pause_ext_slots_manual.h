// pause_ext_slots_manual.cpp: the Extras book's page "Save slots" (pause_ext_manual.cpp's kPages).
#pragma once

#include "game/port_text.h"

extern const PortText kSaveSlotsTitle;
void save_slots_draw(u8* work, s16 dx);  // work: the cockpit work (task + 24); dx: the slide-in offset
void save_slots_input(u8* work);         // the page's buttons, Y included (the book leaves Y to it)
void save_slots_leave();
bool save_slots_back();                  // B: a question on the page is answered "no" (true: taken)
