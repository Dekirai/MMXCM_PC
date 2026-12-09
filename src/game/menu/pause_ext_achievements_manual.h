// pause_ext_achievements_manual.cpp: the Extras book's page "Achievements" (pause_ext_manual.cpp's kPages).
#pragma once

#include "game/port_text.h"

extern const PortText kAchievementsTitle;
void achievements_page_draw(u8* work, s16 dx);  // work: the cockpit work (task + 24); dx: the slide-in offset
void achievements_page_input(u8* work);
