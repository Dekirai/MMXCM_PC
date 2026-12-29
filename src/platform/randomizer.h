// The randomizer (stage 1): treasure box contents, shop inventories, prices, enemy drops, the enemy
// groups of random encounters and (only on request) the values of the main weapons, the sub weapons and
// the Force Metals, the characters' starting equipment, the enemies' weaknesses and which story boss fights
// where (story_bosses.h), chosen in the Extras tab for the next new game and kept with that playthrough
// across its saves (randomizer.cpp).
// The enemies' strength, EXP and zenny are the Difficulty options (difficulty.h).
//
// Nothing on the disc is changed: the tables are changed in memory after the game loaded them
// (main.dol's data at start, battle/b_enc.arc at every battle) and the original values come back
// at the title, in a boss rush and when a game without randomizer starts or is loaded. Key items
// (category 7: cards, keys, armour parts, the radar), the collectibles of the figure and file viewers
// (category 8), the GBA radar's hidden treasures, the boxes scripts place with their own contents,
// items the story hands over in events, the bosses' drops, and the boss and event battles (but for the
// story bosses' option) stay as they are. (A few scripted fights of stages 3, 4, 5, 7 and 9 start the area's first random
// encounter, whose group the game rolls as for any random battle: they get the shuffled groups.)
#pragma once

#include "common/types.h"

#include <string>
#include <vector>

namespace randomizer {

// Price variance (an option stores the index): every price within +-N percent.
constexpr int kPriceCount = 4;
inline constexpr int kPriceVariance[kPriceCount] = {0, 10, 25, 50};

// Weapon stats: power, armor, shield and speed of the characters' 118 main weapons.
enum WeaponStats : int { kWeaponsOff, kWeaponsShuffled, kWeapons25, kWeapons50, kWeaponStatsCount };
// The percent of kWeapons25 / kWeapons50 (0 for the others).
constexpr int weapon_variance(int option) { return option == kWeapons25 ? 25 : option == kWeapons50 ? 50 : 0; }

// The numbers of the sub weapons (Weapon Energy cost, power, hit ratio, amounts) and of the Force Metals
// (Erosion, amounts). No shuffle: a sub weapon's numbers only make sense with what it does, and the Force
// Metals are named by theirs.
enum ValueRange : int { kValuesOff, kValues25, kValues50, kValueRangeCount };
constexpr int value_variance(int option) { return option == kValues25 ? 25 : option == kValues50 ? 50 : 0; }

// The enemy groups of random encounters: whole groups move to other places, within the chapter, to a
// neighbouring chapter too, or between all chapters to places whose own group is about as strong.
enum Encounters : int { kEncountersOff, kEncountersChapter, kEncountersWide, kEncountersLevel, kEncountersCount };

// What the characters start with (main weapon, sub weapons, Force Metals; X at the new game, the others when
// they join): other things about as strong as the original ones, or anything they can equip.
enum StartEquipment : int { kStartOff, kStartSimilar, kStartAny, kStartEquipmentCount };

// What the enemies take from fire, water and thunder: every enemy keeps its three values, but on other elements;
// or enemies of similar level swap their values first, so others are weak or resist than originally.
enum Weaknesses : int { kWeaknessesOff, kWeaknessesElements, kWeaknessesSimilar, kWeaknessesCount };

// Which story boss fights where (story_bosses.h): any that suits the place, or only those whose fight there was
// measured to be about as hard as the original one.
enum StoryBosses : int { kBossesOff, kBossesShuffled, kBossesSimilar, kBossesCount };

// The colors of the treasure boxes: they belong to the places, so a shuffled box holds anything; the boxes of
// each color are shuffled by themselves; or every box takes the color of what the shuffle put into it.
enum ChestColors : int { kColorsPlaces, kColorsOwn, kColorsContents, kChestColorsCount };
// The kind (a box's +0: its model's texture, its mark on the minimap) that things like `item` have in the original
// game: 0 blue, 1 green, 2 pink, 4 yellow.
s32 color_of(s32 item);

struct Options {
    u32 seed = 0;                 // 0 (only in settings.ini): a new seed for every new game
    bool chests = true;           // treasure box contents shuffled
    bool chestsByChapter = true;  // a box's item comes from a box of the same or a neighbouring chapter
    bool shops = true;            // shop inventories drawn anew (every item shop keeps a healing item)
    int prices = 1;               // index into kPriceVariance
    bool drops = true;            // the drops of the enemies (not the bosses) shuffled
    int encounters = kEncountersChapter;  // Encounters
    int weaponStats = kWeaponsOff;  // WeaponStats (off in every preset)
    int subWeapons = kValuesOff;    // ValueRange (off in every preset)
    int forceMetals = kValuesOff;   // ValueRange (off in every preset)
    int chestColors = kColorsPlaces;  // ChestColors (kColorsPlaces in every preset)
    int startEquipment = kStartOff;  // StartEquipment (off in every preset)
    int weaknesses = kWeaknessesOff;  // Weaknesses (off in every preset)
    int bosses = kBossesOff;        // StoryBosses: experimental (off in every preset)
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
// The options as the bits of a code (0..22, also those of a run code: run_code.h) and back; false: a bit or a
// value this version does not know.
u32 option_bits(const Options& o);
bool options_of(u32 bits, u32 seed, Options& out);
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
// run_code::new_game and run_code::loaded, once the run's code is known: the spoiler log of the game in play
// (`replace` false: only if the file does not say the same already).
void write_spoiler(bool replace);
void title();                   // the title task starts: back to the original tables
void loaded(const u8* master);  // set_load_data: the master work area being loaded (0x1898 bytes)
// CARDWriteAsync: a write to a memory card file (the game's slots: "RockmanX CM", 0x2000 bytes at
// 0x4000 + slot * 0x2000, XOR 0x5A). This and quick_saved keep save/randomizer/saves.txt: a line per
// place a randomized game saved to, replaced by the next save there and removed by a save of the
// original game (no file is written while there is nothing to change).
void card_written(const std::string& file, s32 offset, const void* data, s32 length);
// A slot of quicksave.cpp was written with this slot image (XOR 0x5A): its place ("quick", "auto",
// "slot1".."slot10": quicksave::place) and its name for the log.
void quick_saved(const std::string& place, const u8* image, const char* what);
// A slot of the Extras page "Save slots" was deleted: its place's line goes.
void save_deleted(const std::string& place);
// set_arc: the enemy data of battle/b_enc.arc (chunk 0x14) was loaded into g_enemyDat.
void battle_data_loaded();
// set_arc: the encounter table of battle/b_enc.arc (chunk 0x12) was loaded (g_encTable, g_encData).
void encounters_loaded();
// set_arc: a dictionary was loaded (g_dic): the names of the Force Metals that tell their amount.
void names_loaded();
// The boss rush applied its save (bossrush.cpp): the original tables for the whole rush. True when the
// save's game had other Force Metal values (ngplus::fit_force_metals).
bool boss_rush_started();

// ---- state
bool active();  // the game in play is randomized
const Options& active_options();
std::string active_flags();
// The game the save `master` (its master work area) was made in has other Force Metal values than the
// game in play.
bool force_metals_differ(const u8* master);
// The main weapon character `id` (0..6) starts with in the original game: no shop buys it, so it is always in the
// stock (with randomized starting equipment too: joined), and a character whose weapon is gone falls back to it.
s32 start_weapon(s32 id);
// pl_add (btl_start_gear_manual.cpp), after a character's equipment came into the stock and before it is taken
// from there: pl_add's argument (0..6, 17 and 33 Zero's returns, 19 Massimo's). With randomized starting
// equipment the original things that exist nowhere else come into the stock; nothing otherwise.
void joined(s32 who);
// That part of it alone: for the fighter of a Solo battles run, who is in the party already as the story brings
// them (party_options::rejoins).
void originals_to_stock(s32 who);
// The spoiler log of the active playthrough (save/randomizer/<flags>.txt), written when it starts, when its
// finds change, and when a randomized save is loaded for which the file does not hold.
std::string spoiler_path();
// Drop `slot` (0, 1) of enemy `id` in the game in play (the enemy lexicon): false when that game's
// drops are not randomized; otherwise true with its item code.
bool active_drop(int id, int slot, s32& item);
// What enemy `id` takes from fire, water and thunder in the game in play (the enemy lexicon and what reads its
// values): false when that game's weaknesses are not randomized; otherwise true with the enemy table's numbers
// (0..7: 200, 150, 100, 75, 50, 25, 0, -100 %).
bool active_weakness(int id, int (&element)[3]);
// The field menu's Extras page "Randomizer" (game/menu/pause_ext_randomizer_manual.cpp): the treasure
// boxes of the game in play whose contents the randomizer shuffles, and which of them were opened
// (the box's own flag is set). Item codes as the tables hold them; the page names them in the game
// language. Empty while no randomized game runs or its treasure boxes are unchanged.
struct OpenedBox {
    int stage = 0, area = 0, chapter = 0;
    s32 item = 0;      // what it held in this game
    s32 original = 0;  // what it holds in the original game
};
int boxes_shuffled();
std::vector<OpenedBox> boxes_opened();

// --test-randomizer-ui (host.cpp): step `step` of the Extras section's test (presets, custom
// options, the flags pasted back, the spoiler view); the log names each result.
void test_ui(int step);

// The Extras tab's section and its Reset.
void draw_extras();
void reset_settings();

}  // namespace randomizer
