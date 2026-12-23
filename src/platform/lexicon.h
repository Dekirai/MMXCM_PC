// The enemy lexicon of the Extras tab (lexicon.cpp): every enemy of the game's enemy table with its
// own name and the values the battle code reads from that table (level, life energy, power, armor,
// shield, speed, EXP, zenny, Force Metal Energy, kind, elements, status effects, drops and the items
// that can be stolen), and for each enemy met so far how often it was met and defeated and where it
// was met first.
//
// The table is the enemy data chunk of files/data/battle/b_enc.arc (read once from the disc files,
// as the game loads it into g_enemyDat); the names come from the game's dictionaries
// (discord_presence.h). Meeting and defeating are counted from memory reads only, once per frame
// like the achievements (the battle work's enemy units), so the game runs exactly as without it.
// They are kept in save/lexicon.json; automated runs count in memory only, unless --test-lexicon.
#pragma once

#include <vector>

namespace ngplus_enemies {
struct Stats;
}

namespace lexicon {

// After the command line and settings are read: loads save/lexicon.json and the enemy table.
void init();
// Every game frame (host_frame): the enemies of a battle on screen.
void frame();
// Host shutdown: writes the file once more.
void shutdown();

// The Extras tab's section (settings menu).
void draw();
// Where the details of the selected enemy start (ImGui::GetCursorPosY of the last draw), for
// --test-lexicon to scroll there.
float details_y();
// Reset button of the Extras tab: every enemy unmet again.
void reset_all();

// --test-lexicon: the list's selection (the first enemy met when `enemy` is -1), search text and
// order (0 number, 1 name, 2 level, 3 met, 4 defeated).
void test_view(int enemy, const char* search, int order);

// The loot of enemy `id` as the enemy table of the disc files holds it (the randomizer): the chances
// of the two drops and of the two items that can be stolen, their item codes, whether the enemy
// is a boss (kind 7, or the boss slot of an event battle), and its level, life energy, power, armor,
// shield and EXP (how strong a random encounter's group is). False when the table or the entry is
// missing. enemy_count() is the table's size (0 when it cannot be read).
struct Loot {
    bool boss = false;
    int level = 0, life = 0, power = 0, armor = 0, shield = 0, exp = 0;
    int rate[4] = {};  // drops 0, 1; steals 2, 3 (percent)
    int item[4] = {};  // item codes (0x0xxxx item ... 0x4xxxx special item)
};
int enemy_count();
bool loot(int id, Loot& out);

// The battle info (battle_info=full, btl_info_manual.cpp): how often enemy `id` was defeated (0: never,
// so its weak points stay hidden), and its element and status values from the enemy table: fire,
// water, thunder 0..7 (the damage factor element_percent gives: 200, 150, 100, 75, 50, 25, 0, -100 %
// = absorbed) and virus, bind, freeze, berserk, blind, DOA 0..10 (10: immune). False when the table
// or the entry is missing.
double defeated(int id);
struct Resist {
    int element[3] = {};
    int status[6] = {};
};
bool resist(int id, Resist& out);
int element_percent(int level);

// The values of enemy `id` the option "stronger enemies in New Game+" raises (ngplus_enemies.h), as the
// enemy table holds them, and whether it is a boss. False when the table or the entry is missing.
bool fight_values(int id, ngplus_enemies::Stats& out, bool& boss);

// The Extras book's page "Enemy lexicon" in the field menu (pause_ext_lexicon_manual.cpp): the
// enemies the lexicon lists (the entries of the table with an English name, by number; empty when the
// table cannot be read), how often enemy `id` was met (defeated() above), and what the page shows of
// it: level and life energy at the options of the running game (ngplus_enemy_setup, then
// difficulty_enemy_setup: a New Game+ with stronger enemies, the difficulty set now), kind (0..7,
// namcap 23 + kind), elements and status values as resist() gives them, and its drops (as the game in
// play drops them: the randomizer's, when its drops are randomized) and the items that can be stolen.
const std::vector<int>& listed_enemies();
double met_count(int id);
struct Entry {
    int level = 0, life = 0, kind = 0;
    bool boss = false;
    int element[3] = {};
    int status[6] = {};
    int rate[4] = {};  // drops 0, 1; steals 2, 3 (percent)
    int item[4] = {};  // item codes as Loot's
};
bool entry(int id, Entry& out);

}  // namespace lexicon
