// The randomizer (stage 1): treasure box contents, shop inventories, prices and enemy drops, chosen
// in the Extras tab for the next new game and kept with that playthrough across its saves
// (randomizer.cpp). The enemies' strength, EXP and zenny are the Difficulty options (difficulty.h).
//
// Nothing on the disc is changed: the tables are changed in memory after the game loaded them
// (main.dol's data at start, battle/b_enc.arc at every battle) and the original values come back
// at the title and when a game without randomizer starts or is loaded. Key items (category 7:
// cards, keys, armour parts, the radar), the collectibles of the figure and file viewers (category
// 8), the GBA radar's hidden treasures, the boxes scripts place with their own contents, items the
// story hands over in events and the bosses' drops stay as they are.
#pragma once

#include "common/types.h"

#include <string>

namespace randomizer {

// Price variance (an option stores the index): every price within +-N percent.
constexpr int kPriceCount = 4;
inline constexpr int kPriceVariance[kPriceCount] = {0, 10, 25, 50};

struct Options {
    u32 seed = 0;                 // 0 (only in settings.ini): a new seed for every new game
    bool chests = true;           // treasure box contents shuffled
    bool chestsByChapter = true;  // a box's item comes from a box of the same or a neighbouring chapter
    bool shops = true;            // shop inventories drawn anew (every item shop keeps a healing item)
    int prices = 1;               // index into kPriceVariance
    bool drops = true;            // the drops of the enemies (not the bosses) shuffled
    bool operator==(const Options&) const = default;
};

enum class Preset { Light, Standard, Chaos };
constexpr int kPresetCount = 3;
extern const char* const kPresetNames[kPresetCount];
Options preset(Preset p, u32 seed);
int preset_of(const Options& o);  // the preset the options match (seed aside), -1: custom

// The shareable flags string: "MMXCMR1-" and 13 characters (seed, options, a check character),
// written in groups of 5 ("MMXCMR1-XXXXX-XXXXX-XXX"). Decoding ignores case, spaces and dashes and
// reads O as 0 and I / L as 1; an empty text is the Standard preset with seed 0.
std::string encode(const Options& o);
bool decode(const std::string& text, Options& out, std::string& error);
// A seed typed by the player: a number (1 to 4294967295) as it is, any other text hashed; 0 for
// an empty text.
u32 seed_from_text(const std::string& text);
// The options of the settings (randomizer_* keys) with `seed` (0: the settings' seed).
Options options_from_settings();
// Puts the options into the settings (randomizer_* keys; marked for saving unless `testOnly`).
void options_to_settings(const Options& o, bool testOnly);

// ---- hooks (host and game code)
void init();                    // after settings and the command line: the original tables of main.dol
void frame();                   // host_frame: the test switches
void new_game();                // start_new_game (the title's New Game, New Game+), the debug stage select
void title();                   // the title task starts: back to the original tables
void loaded(const u8* master);  // set_load_data: the master work area being loaded (0x1898 bytes)
// CARDWriteAsync: a write to a memory card file (the game's slots: "RockmanX CM", 0x2000 bytes at
// 0x4000 + slot * 0x2000, XOR 0x5A).
void card_written(const std::string& file, s32 offset, const void* data, s32 length);
// The quick save slot `slot` (0 quick, 1 auto) was written with this slot image (XOR 0x5A).
void quick_saved(int slot, const u8* image);
// set_arc: the enemy data of battle/b_enc.arc (chunk 0x14) was loaded into g_enemyDat.
void battle_data_loaded();

// ---- state
bool active();  // the game in play is randomized
const Options& active_options();
std::string active_flags();
// The spoiler log of the active playthrough (save/randomizer/<seed>.txt), written when it starts.
std::string spoiler_path();

// The Extras tab's section and its Reset.
void draw_extras();
void reset_settings();

}  // namespace randomizer
