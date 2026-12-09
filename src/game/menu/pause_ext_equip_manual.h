// pause_ext_equip_manual.cpp: the Extras book's page "Equipment sets" (pause_ext_manual.cpp's kPages).
#pragma once

#include "game/port_text.h"

extern const PortText kEquipSetsTitle;
void equip_sets_draw(u8* work, s16 dx);  // work: the cockpit work (task + 24); dx: the slide-in offset
void equip_sets_input(u8* work);         // the page's buttons, Y included (the book leaves Y to it)
void equip_sets_leave();
