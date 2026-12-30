// randomizer.h: the tables, how they are drawn from a seed, where they are written and how a
// playthrough stays tied to its saves.
//
// The tables (all big-endian DOL data, read once at start before any game ran):
// - treasure boxes: the area table at 0x802BDD08 (field.h area_info), part type 2: 20-byte boxes
//   {s32 kind, f32 x, f32 z, s32 item, s16 flag}; make_itembox copies the item (+12) into the box
//   task when the area is built. Shuffled: kinds 0, 1, 2 and 4 with an item of category 0..6
//   (items, weapons, Force Metals, sub weapons, special items, Force Metal Energy, zenny); kind 3
//   is a hidden item of the GBA radar, -1 none, categories 7 (key items) and 8 (figures and files
//   of the viewers) stay. The chapter of a box is its stage (1..10, the story's order). The kind is
//   also the color of the box's crystal (its texture, ef0.cpp eparts299_move: the kinds 0..2 and 4 show the
//   textures 0..3): 0 blue (218 boxes: items, Figure Tokens, zenny, Force Metal Energy), 1 green (37:
//   weapons, sub weapons, Force Metals), 2 pink (12, all Tank Parts; the 7 pink ones with key items, two
//   Hyper Modes among them, stay), 4 yellow (41: Tank Energy). With chestColors 1 the boxes of each kind are
//   shuffled by themselves; with 2 all together as without it, and each box gets the kind of its new contents
//   (+0: every reader of the kind, the crystal, the minimap, takes it from the box's record or its task).
// - shops: four tables (items 0x80317080, weapons 0x80317300, sub weapons 0x80317580, Force Metals
//   0x80317800), 10 rows of 16 s32 ids ended by -1: rows 0..8 are chapters 2..10 (g_scenario - 2),
//   row 9 the special stock of the shops make_shop opens with its third argument set (script01:
//   items, weapons with sub weapons, Force Metals). A row keeps its length; its ids come from the
//   ids its table sells (so nothing that is not for sale shows up), within one chapter of the rows
//   that sold them, and every id is sold again in some row (draw_shop_rows), sorted; every item row
//   that had Cure One or Cure All keeps one.
// - prices: b_get_item_nedan (0x803263E8, 36 bytes, +12), b_get_wep_nedan (0x80345508, 44 bytes,
//   +12), b_get_sub_wep_nedan (0x80343868, 36 bytes, +12), b_get_fm_nedan (0x80324510, 84 bytes,
//   +16), each with "not for sale" (flag 4 of the u16 after the price); the shops buy and sell at
//   these prices.
// - enemy drops: the enemy data of battle/b_enc.arc (lexicon.h reads the table from the disc files;
//   set_arc loads it into g_enemyDat for every battle): the item codes of the two drops at +216 and
//   +220 (b_enemy_bonus; the chances at +200 / +204 stay with the enemy), shuffled among the enemies
//   that are no boss (kind 7 or an event battle's boss slot). The items that can be stolen stay.
// - random encounters: the encounter chunk (type 0x12) of battle/b_enc.arc ({be u32 table, be u32
//   data, be s32 count}; set_arc points g_encTable / g_encData at it for every battle). An area's
//   encounter table (36-byte entries at the area info's +16, field.cpp check_encount) names an
//   encounter (its +0, the low byte of the battle id); the encounter's 16-byte table entry {u64 the
//   battle background, s32 the first record} leads to its records, 16 bytes each and the last one
//   with 255 in its first byte: {u8 the cumulative chance out of 256 (battle_in_init rolls
//   rand % 256 and takes the first record at or above it), u8 the layout's slots, s16 the layout,
//   s16 enemy ids[4] (-1 none), u16, u16 (battle_tbl_set copies them to the battle info's +44 and
//   +46)}. A record's bytes 1..15 are a group of enemies; a group moves to another record of the
//   same chapter (the lowest stage of the areas that name the encounter) whose original group's
//   strongest enemy is within 3 levels of its own and whose life energy together is within a
//   factor of 1.5 ("wide": a neighbouring chapter too, 6 levels, a factor of 2; "level": any chapter,
//   but only a place whose own group is about as strong: about_as_strong). The record keeps
//   its chance, so a rare group's place stays rare. Only the encounters the areas of stages 1..10
//   name take part (encounter 0 is the debug stages' and the fallback of a missing one), never one
//   with a boss; event and boss battles use their own table (0x803242E8) and stay. A few scripted
//   fights (script03, 04, 05, 07 case 5, 09 command 0x232) start the area's first encounter without
//   0x10000000, so battle_in_init rolls their group from this table like a random battle's: they
//   get the shuffled groups too.
// - weapon stats: the 118 weapons of the characters (the ids of 0x802699F0) in the weapon table
//   0x80345508: s16 power (+26), armor (+28), shield (+30) and speed (+32); the owner's bit (+24), the
//   kind and element (+22), the hits, the capture, the price and the bonuses (+34..+42) stay. Every
//   reader takes them from this table when it needs them (battle, status pages, shop comparison,
//   weapon descriptions), so the changed values show everywhere (only Spider's cards have no field for
//   their speed in the description, as on the disc). Shuffled: the four values move together among the
//   weapons of one character by random swaps that leave every weapon with a power between half and
//   twice its own original one; the starting weapons (0x80327C38 and 0x80328204), Marino's weapon
//   without power and Zero's Red Lotus Saber (0 armor, shield and speed on the disc, and its
//   description names none of the three) keep theirs. +-N percent: every value rolled by itself (a
//   power stays at least 1), the starting weapons within +-10 percent.
// - sub weapon values: the 43 sub weapons in their table 0x80343868: s16 Weapon Energy cost (+30, 1..100:
//   the gauge holds 100), and the numbers their descriptions tell: s32 power or amount (+4), s32 percent
//   of a lowered ability (+8), s16 hit ratio (+32). Every reader takes them from there (the descriptions,
//   the battle's buttons, the cost, the damage). Left alone: what only a text tells ("by 10%" of Get Zenny
//   +, EXP + and FME +), the absorbers' 25 (the text's number of a level in code) and the Vengeful
//   Counter's 100 (told nowhere); hits, target, element, status effects and price; ids 49..56, the
//   fixed sub weapons of the Hyper Modes. +-N percent as above; the ones a character starts with within
//   +-10. The Stamina and Vitality Missiles divide the attacker's life energy by their number: there the
//   damage is what varies by N percent.
// - Force Metal values: the table 0x80324510: s32 Erosion (+8, at least 1) and the amount where the
//   description tells it from the table: s32 value (+12), s16 power, armor, shield, speed, hit ratio,
//   critical, combat and shot dodge (+30..+44); Protect, Full specs and the dodges keep one number for
//   all of theirs. 36 of them carry the amount in their name, the same digits in every language: the name
//   follows (names_loaded and write_names for the game's dictionary g_dic[5], game_text::set_amount for
//   the port's own pages), never with more digits than the disc's, and every family stays in order
//   (Power +1 < +3 < +5 < +10), so no two are named alike. The metals a character starts with stay
//   within +-10 percent and never erode more (Massimo's two take all he can bear). Left alone: the
//   Minus Metals (their German description does not tell the amount), the SFM fragments, everything
//   that is a level or a yes/no effect, amounts written out in a text (Auto Sub Tank, ZERO Shift, Massimo
//   Plus's counterattacks) and the recipes (ids, ingredients, Force Metal Energy): the generator makes
//   the same Force Metals, with this game's values and names.
// - starting equipment: main weapon (+184), two sub weapons (+186) and four Force Metals (+192) of the
//   starting status blocks pl_add copies at a join (0x80327C38, 212 bytes per character; X at the new game)
//   and of Zero's return (0x80328204); -1 is an empty place, the count of Force Metal slots (+190) stays.
//   Only what the character can equip (the masks the equip pages ask), nothing it starts with originally, nothing
//   twice, no weapon without power, no SFM fragment. "Similar" goes by what the tables tell of a thing's
//   place in the game: the weapon is one of the four cheapest of the character's own that shops trade (and what
//   costs as much as the fourth), without Zero's Ichimonjis, whose attack does 40 percent: the first ones
//   on sale after the join, against that chapter's enemies 0.7 to twice the original's damage (Cinnamon, whose
//   own does next to none at level 1, 2 to 6 times); a sub weapon costs within 1000 zenny of the one it
//   replaces; a Force Metal has an Erosion within 3 of the one it replaces and costs at most 2000 (three of the
//   four originals have no price); empty places stay empty. "Any": all of it, both sub weapons, none to as many
//   Force Metals as the character has slots. The Erosion together never exceeds what the character bears at the
//   level of the join (+200 and the levels' rows at 0x803282D8): no Hazard.
//   The original starting weapons, Massimo Plus, Fat Slicer and Bluff are in no shop, box, drop or recipe:
//   they come into the stock at the join (joined), so nothing is missing from the game. A returning character
//   falls back to the original weapon (start_weapon) if necessary. The other options' "starting equipment
//   changes by at most 10 percent" goes for the new equipment and what comes into the stock with it.
// - weaknesses: three s32 at +108 of an enemy's data (b_enc.arc, as the drops): what it takes from fire, water
//   and thunder, 0..7 for 200, 150, 100, 75, 50, 25, 0 and -100 percent. b_enemy_add copies them into the
//   battle's unit, where the damage formula and the analyzer read them. 39 of the 115
//   enemies with a name have others than 100 percent. "Elements": an enemy's three values change places, always
//   to something it did not have, so nobody gets stronger or weaker as a whole. "Similar": the enemies swap
//   their values as sets first (bosses among bosses, within 10 levels, from level 30 on a third of the higher
//   one), then the values change places. No set is lost or invented, and none can make an enemy unbeatable: every
//   character starts with a weapon without element, and one can always be had again.
//   The entries of one enemy (Wild Jango and his rematch; the same name and values, and the pairs of kOneFoe)
//   change alike. Two kinds of enemies are special, both told by the reactions in their data (15 of 32 bytes at
//   +400: {s32 condition, parameter, condition, parameter, once, message, count of actions, the first action}):
//   the seven that react to a named element (conditions 1..3, a hit by fire, water or thunder: Fire Glob takes
//   flames for a Power Boost, Liquid Glob freezes) stay as they are, their texts and tactics are about that
//   element, and only they are healed by a companion's fire or thunder; and Incentas and Twotails, who take new
//   values during the fight (action 7 with the three values), only change places, the same way in each of their
//   states. Status effects, the enemies' own attacks and everything else stay.
// - story bosses: the records of 16 event battles (0x803242E8): story_bosses.cpp.
//
// Every feature draws from its own random stream of the seed, so switching one feature off leaves
// the others' tables as they were. The random numbers are this file's own (splitmix64), so a seed
// gives the same tables on every build.
#include "platform/randomizer.h"

#include "common/dol.h"
#include "common/log.h"
#include "game/battle/battle.h"
#include "game/field.h"
#include "game/game.h"
#include "game/mdlware.h"
#include "game/memory.h"
#include "game/menu/menu.h"
#include "platform/axl_forms.h"
#include "platform/bossrush.h"
#include "platform/crash.h"
#include "platform/discord_presence.h"
#include "platform/game_text.h"
#include "platform/host.h"
#include "platform/lexicon.h"
#include "platform/menu_scroll.h"
#include "platform/menu_ui.h"
#include "platform/overlay.h"
#include "platform/party_options.h"
#include "platform/run_code.h"
#include "platform/settings.h"
#include "platform/solo_finds.h"
#include "platform/solo_shop.h"
#include "platform/story_bosses.h"
#include "platform/tank_finds.h"

#include <imgui.h>

#include <algorithm>
#include <array>
#include <cctype>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <map>
#include <random>
#include <set>
#include <sstream>
#include <vector>

namespace randomizer {

const char* const kPresetNames[kPresetCount] = {"Light", "Standard", "Chaos"};

namespace {

namespace fs = std::filesystem;

constexpr u32 kAreaTable = 0x802BDD08u;
constexpr int kShopKinds = 4, kShopRows = 10, kShopSlots = 16;
constexpr u32 kShopTables[kShopKinds] = {0x80317080u, 0x80317300u, 0x80317580u, 0x80317800u};
const char* const kShopNames[kShopKinds] = {"Item shop", "Weapon shop", "Sub weapon shop", "Force Metal shop"};
constexpr int kShopCategory[kShopKinds] = {0, 1, 3, 2};  // the item code category of a shop's ids
struct PriceTable {
    u32 base, stride;
    int count;
    u32 price, flags;  // offsets: u32 price, u16 flags (4: not for sale)
    int category;
};
constexpr PriceTable kPriceTables[4] = {
    {0x803263E8u, 36, 32, 12, 16, 0},   // items
    {0x80345508u, 44, 200, 12, 16, 1},  // weapons
    {0x80343868u, 36, 57, 12, 16, 3},   // sub weapons
    {0x80324510u, 84, 93, 16, 20, 2},   // Force Metals
};
constexpr s32 kCureOne = 6, kCureAll = 7;  // the healing items an item shop keeps
constexpr u32 kEnemySize = 880;
constexpr u32 kDropItems = 216;             // two s32 item codes in an enemy's data
constexpr u32 kMasterSize = 0x1898;         // the master work area set_load_data copies
constexpr s32 kCardSlots = 0x4000;          // the first slot's offset in "RockmanX CM"
constexpr s32 kCardSlotSize = 0x2000;
constexpr const char* kCardFile = "RockmanX CM";
constexpr const char* kPrefix = "MMXCMR1";
constexpr const char* kAlphabet = "0123456789ABCDEFGHJKMNPQRSTVWXYZ";  // Crockford's base 32
constexpr int kCodeChars = 13;              // 60 bits of seed and options, 5 bits of check
constexpr int kSecondCheckShift = 55;       // the first character: 0, or a second check (sealed)
constexpr u32 kOptionBits = 0x3FFFFFu;      // the option bits this version knows (the rest up to bit 22 are 0)
constexpr u32 kChestColorsBit = 0x4000u;    // the lower bit of ChestColors: up to 0.6.0 the only one,
constexpr u32 kChestColorsHigh = 21;        // ... and where the higher one is
constexpr u32 kBossesShift = 19;            // two bits (0.5.0 knew the first one: kBossesShuffled)
constexpr u32 kWeaponIds = 0x802699F0u;     // s16[118]: the characters' weapons
constexpr int kWeaponCount = 118;
constexpr u32 kWeaponTable = 0x80345508u, kWeaponSize = 44;
constexpr u32 kWeaponOwner = 24, kWeaponStat = 26;  // u16 a bit per character; s16 power, armor, shield, speed
constexpr u32 kSkillTable = 0x80335918u, kSkillSize = 36;  // the attacks (+4 percent); a weapon's own: its +8
constexpr int kStartWeaponVariance = 10;    // +-percent at most for a weapon a character starts with
constexpr int kRedLotusSaber = 67;          // its description shows the power only ("Armor and shield change to power")
constexpr u32 kSubTable = 0x80343868u, kSubSize = 36;       // sub weapons
constexpr int kSubCount = 43;                               // (the ids a character can own: 1..43)
constexpr u32 kMetalTable = 0x80324510u, kMetalSize = 84;   // Force Metals
constexpr int kMetalCount = 92;
constexpr s32 kMetalDic = 5;                // the game's dictionary of their names (g_dic)
constexpr const char* kMetalDicName = "namforce";
constexpr u32 kStartTable = 0x80327C38u, kZeroReturn = 0x80328204u;  // pl_add: the starting status blocks
constexpr u32 kBlockSize = 212;
constexpr u32 kGearWeapon = 184, kGearSubs = 186, kGearSlots = 190, kGearMetals = 192;  // in a status block, s16
constexpr int kGears = 8;                   // the characters 0..6, and Zero's return
constexpr u32 kLevelRows = 0x803282D8u;     // 20 bytes per level (s32 EXP, ..., s16 Erosion borne +18), 99 per character
constexpr int kLevels = 99;
constexpr u32 kSubOwners = 0x8034406Cu, kSubOwnerSize = 92;  // +8 who can equip a sub weapon
constexpr size_t kSimilarWeapons = 4;       // "similar": the character's cheapest weapons
constexpr int kSimilarSubPrice = 1000, kSimilarErosion = 3, kSimilarMetalPrice = 2000;
constexpr u32 kStatusBlocks = 0x804A2CA8u;  // the characters' status blocks in play
// the stock: {u16 id, u8 in stock, u8 equipped} per entry
constexpr u32 kMetalStock = 0x804A3328u, kWeaponStock = 0x804A34B8u;
constexpr int kMetalStockCount = 100, kWeaponStockCount = 120;
constexpr const char* kEncArc = "data/battle/b_enc.arc";
constexpr int kEncMaxRecords = 16;          // battle_in_init looks at no more records than this
constexpr u32 kElements = 108;              // three s32 in an enemy's data: fire, water, thunder (0..7)
constexpr u32 kReactions = 400, kReactionSize = 32;  // 15 in an enemy's data: when (+0, +8), +24 how many actions, +28 the first
constexpr int kReactionCount = 15;
constexpr u32 kActionSize = 36;             // {s32 command, 8 parameters}
constexpr s32 kActionElements = 7;          // the command that gives the enemy new elements (parameters 1..3)
constexpr int kNeutral = 2;                 // 100 percent
constexpr int kFoeLevels = 10;              // "similar": enemies within this many levels, or a third of the higher level

// ---------------------------------------------------------------- random numbers

struct Rng {
    u64 s;
    explicit Rng(u64 seed) : s(seed) {}
    u64 next() {
        u64 z = (s += 0x9E3779B97F4A7C15ull);
        z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull;
        z = (z ^ (z >> 27)) * 0x94D049BB133111EBull;
        return z ^ (z >> 31);
    }
    u32 below(u32 n) { return static_cast<u32>((next() >> 32) * n >> 32); }  // 0..n-1 (0 for n 0)
};

// One stream per feature (1 boxes, 2 shops, 3 prices, 4 drops, 5 encounters, 6 weapon stats, 7 sub weapons, 8
// Force Metals, 9 starting equipment, 10 weaknesses, 11 story bosses).
Rng stream(u32 seed, u32 feature) { return Rng((static_cast<u64>(seed) << 32 | feature) ^ 0x4D4D58434D52ull); }

template <class T>
void shuffle(std::vector<T>& v, Rng& r) {
    for (size_t i = v.size(); i > 1; --i) std::swap(v[i - 1], v[r.below(static_cast<u32>(i))]);
}

u64 fnv64(const u8* p, size_t n) {
    u64 h = 0xCBF29CE484222325ull;
    for (size_t i = 0; i < n; ++i) h = (h ^ p[i]) * 0x100000001B3ull;
    return h;
}

// ---------------------------------------------------------------- the original tables

int category(s32 item) { return (item >> 16) & 0xF; }

struct Box {
    u32 addr;  // the box's 20 bytes
    s32 item;
    s16 stage, area, flag;
    s32 kind;  // its color
    int chapter;
};
const char* color_name(s32 kind) { return kind == 1 ? "green" : kind == 2 ? "pink" : kind == 4 ? "yellow" : "blue"; }
std::vector<Box> g_boxes;  // the boxes the randomizer may change

s32 g_shopOrig[kShopKinds][kShopRows][kShopSlots];
int g_shopCount[kShopKinds][kShopRows];

struct Price {
    u32 addr;
    u32 value;
    int category, id;
};
std::vector<Price> g_prices;  // every price above 0 of a thing that is for sale

// The groups of random encounters (records of the encounter chunk of b_enc.arc).
struct EncSlot {
    int enc;                   // the encounter (the battle id's low byte)
    int index;                 // the record's place in the encounter's list
    u32 rec;                   // the record (16 bytes each from the chunk's data)
    std::array<u8, 16> bytes;  // the original record
    int chapter;               // the lowest stage of the areas that name the encounter
    int level;                 // the level of the group's strongest enemy
    int life;                  // the group's life energy together
    int power;                 // the power of the enemy that hits hardest
    int armor, shield;         // the highest armor and the highest shield of its enemies
    int exp;                   // the group's EXP together
    int weight;                // the record's chance out of 256
};
std::vector<EncSlot> g_enc;
int g_encCountDisc = 0;  // the chunk's count of encounters on the disc
std::map<int, std::vector<std::pair<int, int>>> g_encAreas;  // encounter -> (stage, area) naming it

// The main weapons of the characters.
struct Weapon {
    int id;
    u16 owner;                // a bit per character
    std::array<s16, 4> stat;  // power, armor, shield, speed
    bool start;               // a character joins with it
    bool stays;               // the shuffle leaves it alone
};
std::vector<Weapon> g_weapons;

// The equipment a character joins with (kGears of them).
struct Gear {
    s16 weapon = 0;
    std::array<s16, 2> subs{-1, -1};
    std::array<s16, 4> metals{-1, -1, -1, -1};
    bool operator==(const Gear&) const = default;
};
using Gears = std::array<Gear, kGears>;
Gears g_gear;  // the original ones
// What a character can start with: the main weapons, sub weapons and Force Metals as the disc has them.
struct Thing {
    s16 id;
    u16 owner;      // a bit per character
    s32 price;
    bool sold;      // a shop buys it (otherwise it is "not for sale")
    s32 weight;     // a Force Metal's Erosion, the percent of its power a weapon's attack does
};
std::vector<Thing> g_things[3];  // main weapons, sub weapons, Force Metals
std::array<int, kGears> g_slots{}, g_bears{};  // Force Metal slots, and the Erosion borne at the join

int owner_of(int gear) { return gear == 7 ? 1 : gear; }
u32 gear_block(int gear) { return gear == 7 ? kZeroReturn : kStartTable + kBlockSize * static_cast<u32>(gear); }

Gear read_gear(int gear) {
    const u32 b = gear_block(gear);
    Gear g;
    g.weapon = mem<s16>(b + kGearWeapon);
    for (u32 k = 0; k < 2; ++k) g.subs[k] = mem<s16>(b + kGearSubs + 2 * k);
    for (u32 k = 0; k < 4; ++k) g.metals[k] = mem<s16>(b + kGearMetals + 2 * k);
    return g;
}

void write_gear(int gear, const Gear& g) {
    const u32 b = gear_block(gear);
    mem<s16>(b + kGearWeapon) = g.weapon;
    for (u32 k = 0; k < 2; ++k) mem<s16>(b + kGearSubs + 2 * k) = g.subs[k];
    for (u32 k = 0; k < 4; ++k) mem<s16>(b + kGearMetals + 2 * k) = g.metals[k];
}

// The Erosion a character bears at its join: the starting block's, raised as pl_status_set raises it to the level
// of its EXP. (Zero's return adds its EXP to what he had when he left, at least his starting EXP.)
int bears_at_join(int gear) {
    const int id = owner_of(gear);
    const u32 b = gear_block(id);
    const s32 exp = mem<s32>(b + 8) + (gear == 7 ? mem<s32>(kZeroReturn + 8) : 0);
    int bears = mem<s32>(b + 200);
    s32 need = 0;  // (a row's EXP is what the level takes on top of the ones before: b_check_lv_up)
    for (int level = 0; level < kLevels - 1; ++level) {
        const u32 row = kLevelRows + 20u * static_cast<u32>(kLevels * id + level);
        need += mem<s32>(row);
        if (level < mem<s32>(b)) continue;
        if (exp < need) break;
        bears += mem<s16>(row + 18);
    }
    return bears;
}

// What a main weapon's attack does of its power (the attack's entry in the table of skills).
s32 attack_percent(int weapon) {
    return mem<s32>(kSkillTable + kSkillSize * static_cast<u32>(mem<s32>(kWeaponTable + kWeaponSize * static_cast<u32>(weapon) + 8)) + 4);
}

void read_gears() {
    for (int c = 0; c < kGears; ++c) {
        g_gear[static_cast<size_t>(c)] = read_gear(c);
        g_slots[static_cast<size_t>(c)] = std::clamp<int>(mem<s16>(gear_block(c) + kGearSlots), 0, 4);
        g_bears[static_cast<size_t>(c)] = bears_at_join(c);
    }
    const auto add = [](int kind, int id, u16 owner, s32 weight) {
        const PriceTable& p = kPriceTables[kind + 1];
        const u32 e = p.base + p.stride * static_cast<u32>(id);
        g_things[kind].push_back({static_cast<s16>(id), owner, static_cast<s32>(mem<u32>(e + p.price)),
                                  !(mem<u16>(e + p.flags) & 4), weight});
    };
    for (int i = 0; i < kWeaponCount; ++i) {
        const int id = mem<s16>(kWeaponIds + 2u * static_cast<u32>(i));
        const u32 e = kWeaponTable + kWeaponSize * static_cast<u32>(id);
        if (mem<s16>(e + kWeaponStat) > 0) add(0, id, mem<u16>(e + kWeaponOwner), attack_percent(id));
    }
    for (int id = 1; id <= kSubCount; ++id)
        add(1, id, mem<u16>(kSubOwners + kSubOwnerSize * static_cast<u32>(id) + 8), 0);
    for (int id = 1; id <= kMetalCount; ++id) {
        const u32 e = kMetalTable + kMetalSize * static_cast<u32>(id);
        if (id != 39 && id != 40) add(2, id, mem<u16>(e + 28), mem<s32>(e + 8));  // (the SFM fragments aside)
    }
}

// One number of a sub weapon or a Force Metal that its option varies.
struct Number {
    int id;
    const char* what;            // the spoiler log: "power 40", "damage 1/10 of the attacker's LE"
    const char* unit;
    std::vector<u32> at;         // where it stands (one number for several abilities: each of them)
    bool wide;                   // s32, otherwise s16
    s32 value;                   // the original
    s32 most;                    // never more than this
    bool erosion = false;        // of a starting Force Metal never above the original
    bool divides = false;        // what varies is 1 / value
    int step = 1;                // a multiple of this
    int family = -1;             // Force Metals named by this number: every one above the one before
};
std::vector<Number> g_subs, g_metals;

s32 stored(const Number& n) { return n.wide ? mem<s32>(n.at[0]) : mem<s16>(n.at[0]); }

void store(const Number& n, s32 v) {
    for (const u32 a : n.at) {
        if (n.wide) mem<s32>(a) = v;
        else mem<s16>(a) = static_cast<s16>(v);
    }
}

void add_number(std::vector<Number>& list, Number n) {
    n.value = stored(n);
    list.push_back(std::move(n));
}

// The sub weapons' numbers. (The order is the order of the random numbers: new ones go to the end.)
void read_sub_weapons() {
    for (int id = 1; id <= kSubCount; ++id) {
        const u32 e = kSubTable + kSubSize * static_cast<u32>(id);
        const auto add = [&](const char* what, const char* unit, u32 offset, bool wide, s32 most) {
            Number n{id, what, unit, {e + offset}, wide, 0, most};
            n.divides = id == 38 || id == 39;
            add_number(g_subs, n);
        };
        if (mem<s16>(e + 30) > 0) {  // (the Generator costs nothing)
            add("Weapon Energy", "", 30, false, 100);
            g_subs.back().divides = false;
        }
        if (id <= 20 || (id >= 24 && id <= 27) || id == 30) add("power", "", 4, true, 999);
        if (id >= 24 && id <= 27) add("lowers by", " %", 8, true, 99);
        if (id == 2 || id == 4 || id == 6 || id == 7) add("hit ratio", " %", 32, false, 99);
        if (id == 35) add("generates", " WE", 4, true, 100);
        if (id == 36) add("bonus", " WE", 4, true, 100);
        if (id == 38 || id == 39) add("damage", " of the attacker's LE", 4, true, 99);
    }
}

// The Force Metals' numbers (in this order for ever, as above).
void read_force_metals() {
    struct Amount {
        int first, last;             // ids
        const char *what, *unit;
        std::vector<u32> offsets;    // +12 is an s32, the abilities s16
        bool named = false;
        int step = 1;
    };
    static const Amount amounts[] = {
        {1, 4, "maximum LE +", "", {12}, true, 10},
        {5, 6, "Weapon Energy at the start +", "", {12}, true},
        {7, 9, "Weapon Energy per round +", "", {12}, true},
        {10, 13, "power +", "", {30}, true},
        {14, 17, "armor +", "", {32}, true},
        {18, 21, "shield +", "", {34}, true},
        {22, 25, "speed +", "", {36}, true},
        {26, 29, "armor and shield +", "", {32, 34}, true},
        {30, 33, "power, armor, shield and speed +", "", {30, 32, 34, 36}, true},
        {35, 35, "critical strikes +", " %", {40}},
        {36, 36, "hit ratio +", " %", {38}},
        {37, 38, "dodge +", " %", {42, 44}},
        {70, 70, "LE after a KO", " %", {12}},
        {71, 71, "barrier chance", " %", {12}},
        {74, 75, "LE after a KO", " %", {12}},
        {76, 76, "Weapon Energy per hit +", "", {12}},
        {80, 80, "EXP +", " %", {12}},
        {84, 86, "lowers Erosion by", " %", {12}, true},
        {87, 87, "LE per turn in the rear", " %", {12}},
        {90, 90, "Force Metal Energy +", " %", {12}},
        {91, 91, "item chance +", " %", {12}},
    };
    for (int id = 1; id <= kMetalCount; ++id) {
        const u32 e = kMetalTable + kMetalSize * static_cast<u32>(id);
        if (mem<s32>(e + 8) > 0 && id != 39 && id != 40) {  // (the SFM fragments' 99 is a hazard on purpose)
            Number n{id, "Erosion", "", {e + 8}, true, 0, 99};
            n.erosion = true;
            add_number(g_metals, n);
        }
        for (const Amount& a : amounts) {
            if (id < a.first || id > a.last) continue;
            Number n{id, a.what, a.unit, {}, a.offsets[0] == 12, 0, a.step > 1 ? 9999 : 99};
            for (const u32 o : a.offsets) n.at.push_back(e + o);
            n.step = a.step;
            if (a.named) n.family = static_cast<int>(&a - amounts);
            add_number(g_metals, n);
        }
    }
}

u32 be32(const u8* p) { return static_cast<u32>(p[0]) << 24 | static_cast<u32>(p[1]) << 16 | p[2] << 8 | p[3]; }

// The encounter chunk (0x12) or the enemy data chunk (0x14) of the disc file, as lexicon.cpp reads the latter.
bool read_enc_chunk(u16 wanted, std::vector<u8>& out) {
    std::ifstream f(host_disc_path(kEncArc), std::ios::binary);
    if (!f) return false;
    f.seekg(0, std::ios::end);
    const u64 size = static_cast<u64>(f.tellg());
    for (u64 off = 0; off + 32 <= size;) {
        u8 h[32];
        f.seekg(static_cast<std::streamoff>(off));
        if (!f.read(reinterpret_cast<char*>(h), sizeof(h))) return false;
        const u16 more = static_cast<u16>(h[8] << 8 | h[9]), type = static_cast<u16>(h[10] << 8 | h[11]);
        const u32 length = be32(h + 12);
        if (type == wanted && off + 32 + length <= size && length >= 12) {
            out.resize(length);
            f.seekg(static_cast<std::streamoff>(off + 32));
            return static_cast<bool>(f.read(reinterpret_cast<char*>(out.data()), length));
        }
        off += 32 + length;
        if (!more) break;
    }
    return false;
}

void read_encounters() {
    std::vector<u8> d;
    if (!read_enc_chunk(0x12, d)) {
        log_warn("randomizer: the encounter table of files/%s could not be read", kEncArc);
        return;
    }
    const u32 table = be32(&d[0]), data = be32(&d[4]);
    const s32 count = static_cast<s32>(be32(&d[8]));
    if (count <= 0 || count > 256 || table + 16u * static_cast<u32>(count) > d.size()) return;
    g_encCountDisc = count;
    // the encounters the areas of the story's stages name
    std::map<int, int> chapter;
    for (int stage = 1; stage <= 10; ++stage)
        for (int area = 0; area < 32; ++area) {
            const u32 info = mem<u32>(kAreaTable + 4u * static_cast<u32>(32 * stage + area));
            if (!dol::contains(info) || !dol::contains(info + 22)) continue;
            const u32 list = mem<u32>(info + 16);
            const s16 n = mem<s16>(info + 20);
            for (s16 k = 0; k < n && k < 64 && dol::contains(list + 36u * static_cast<u32>(k) + 35); ++k) {
                const int enc = mem<s16>(list + 36u * static_cast<u32>(k));
                if (enc <= 0 || enc >= count) continue;  // (-1: no battles there; 0: the debug encounter)
                auto& areas = g_encAreas[enc];
                if (std::find(areas.begin(), areas.end(), std::make_pair(stage, area)) == areas.end())
                    areas.emplace_back(stage, area);
                const auto it = chapter.find(enc);
                chapter[enc] = it == chapter.end() ? stage : std::min(it->second, stage);
            }
        }
    const int enemies = lexicon::enemy_count();
    for (const auto& [enc, ch] : chapter) {
        const s32 first = static_cast<s32>(be32(&d[table + 16u * static_cast<u32>(enc) + 8]));
        if (first < 0) continue;
        int below = -1;  // the cumulative chance of the record before
        for (int k = 0; k < kEncMaxRecords; ++k) {
            const u32 rec = static_cast<u32>(first + k);
            const u32 at = data + 16u * rec;
            if (at + 16 > d.size()) break;
            EncSlot s{enc, k, rec, {}, ch, 0, 0, 0, 0, 0, 0, 0};
            std::memcpy(s.bytes.data(), &d[at], 16);
            s.weight = s.bytes[0] - below;
            below = s.bytes[0];
            bool ok = true, any = false;
            for (int e = 0; e < 4; ++e) {
                const int id = static_cast<s16>(s.bytes[4 + 2 * e] << 8 | s.bytes[5 + 2 * e]);
                if (id < 0) continue;
                lexicon::Loot l;
                if (id >= enemies || !lexicon::loot(id, l) || l.boss) {
                    ok = false;  // (a boss, or an enemy the table does not hold)
                    continue;
                }
                any = true;
                s.level = std::max(s.level, l.level);
                s.life += std::max(l.life, 1);
                s.power = std::max(s.power, l.power);
                s.armor = std::max(s.armor, l.armor);
                s.shield = std::max(s.shield, l.shield);
                s.exp += l.exp;
            }
            if (ok && any && std::none_of(g_enc.begin(), g_enc.end(), [&](const EncSlot& o) { return o.rec == rec; }))
                g_enc.push_back(s);
            if (s.bytes[0] == 255) break;
        }
    }
}

// What the enemies take from fire, water and thunder (0..7 each).
using Elements = std::array<u8, 3>;
// An enemy whose elements the option may change.
struct Foe {
    std::vector<int> ids;  // its entries in the enemy table
    Elements own;          // the original values, of every entry
    int level;             // of its first entry
    bool boss;
    bool changes;          // it takes new values during the fight: they only change places
};
std::vector<Foe> g_foes;
std::vector<Elements> g_elements;       // the original values of every entry of the enemy table
std::vector<u8> g_foeKind;              // per entry: 1 reacts to a named element (stays), 2 changes during the fight
constexpr int kOneFoe[2][2] = {{34, 36}, {29, 30}};  // Epsilon, who turns into Eject Epsilon; the two Supra-Force Metals
constexpr int kMissile = 117;           // Mad Nautilus' Shark Missile: no enemy to analyze

bool neutral(const Elements& e) { return e == Elements{kNeutral, kNeutral, kNeutral}; }

Elements read_elements(const u8* entry) {
    Elements e;
    for (size_t k = 0; k < 3; ++k) e[k] = static_cast<u8>(std::clamp<s32>(static_cast<s32>(rd32(entry + kElements + 4 * k)), 0, 7));
    return e;
}

void read_weaknesses() {
    std::vector<u8> d;
    const int enemies = lexicon::enemy_count();
    if (!read_enc_chunk(0x14, d) || enemies <= 0 || static_cast<s32>(be32(&d[0])) != enemies) {
        log_warn("randomizer: the enemy table of files/%s could not be read", kEncArc);
        return;
    }
    const u32 data = be32(&d[4]), actions = be32(&d[8]);
    std::map<std::pair<std::string, Elements>, size_t> known;  // the foe of a name and its values
    for (int id = 0; id < enemies; ++id) {
        const u8* e = &d[data + kEnemySize * static_cast<u32>(id)];
        g_elements.push_back(read_elements(e));
        u8 kind = 0;
        for (int i = 0; i < kReactionCount; ++i) {
            const u8* r = e + kReactions + kReactionSize * static_cast<u32>(i);
            const s32 count = static_cast<s32>(be32(r + 24));
            if (count <= 0) continue;
            for (const u32 when : {be32(r), be32(r + 8)})
                if (when >= 1 && when <= 3) kind = 1;
            for (s32 a = 0; a < count && kind != 1; ++a) {
                const u64 at = actions + kActionSize * (static_cast<u64>(be32(r + 28)) + static_cast<u64>(a));
                if (at + kActionSize <= d.size() && static_cast<s32>(be32(&d[static_cast<size_t>(at)])) == kActionElements) kind = 2;
            }
        }
        g_foeKind.push_back(kind);
        const Elements& own = g_elements.back();
        const std::string name = discord_presence::game_name(discord_presence::NameList::kEnemies, id, 0);
        lexicon::Loot l;
        if (kind == 1 || id == kMissile || name.empty() || !lexicon::loot(id, l)) continue;
        // (which place a state's value came from must be plain)
        if (kind == 2 && (own[0] == own[1] || own[0] == own[2] || own[1] == own[2])) continue;
        size_t foe = g_foes.size();
        for (const auto& pair : kOneFoe)
            for (size_t f = 0; id == pair[1] && f < g_foes.size(); ++f)
                if (g_foes[f].ids.front() == pair[0] && g_foes[f].own == own) foe = f;
        if (foe == g_foes.size()) foe = known.try_emplace({name, own}, foe).first->second;
        if (foe == g_foes.size()) g_foes.push_back({{}, own, l.level, l.boss, kind == 2});
        g_foes[foe].ids.push_back(id);
    }
}

bool g_read = false;

void read_originals() {
    g_read = true;
    const bool solo = solo_shop::undo();  // (the game in play may have its additions in the tables)
    const bool finds = solo_finds::undo();
    tank_finds::undo();
    tank_finds::read_originals();
    read_encounters();
    read_weaknesses();
    for (u32 stage = 0; stage < 12; ++stage)
        for (u32 area = 0; area < 32; ++area) {
            const u32 info = mem<u32>(kAreaTable + 4u * (32u * stage + area));
            if (!dol::contains(info) || !dol::contains(info + 44)) continue;
            const u32 parts = mem<u32>(info + 40);
            const s16 count = mem<s16>(info + 44);
            for (s16 p = 0; p < count && p < 64 && dol::contains(parts); ++p) {
                const u32 part = parts + 12u * static_cast<u32>(p);
                if (mem<s32>(part) != 2) continue;
                const u32 list = mem<u32>(part + 4);
                const s16 n = mem<s16>(part + 8);
                for (s16 k = 0; k < n && k < 64 && dol::contains(list); ++k) {
                    const u32 box = list + 20u * static_cast<u32>(k);
                    const s32 kind = mem<s32>(box), item = mem<s32>(box + 12);
                    const int cat = category(item);
                    if (kind == -1 || kind == 3 || item <= 0 || cat > 6 || (item & 0xFFFF) == 0) continue;
                    if (std::any_of(g_boxes.begin(), g_boxes.end(), [&](const Box& b) { return b.addr == box; }))
                        continue;
                    g_boxes.push_back({box, item, static_cast<s16>(stage), static_cast<s16>(area), mem<s16>(box + 16),
                                       kind, std::clamp(static_cast<int>(stage), 1, 10)});
                }
            }
        }
    for (int k = 0; k < kShopKinds; ++k)
        for (int r = 0; r < kShopRows; ++r) {
            for (int s = 0; s < kShopSlots; ++s) g_shopOrig[k][r][s] = mem<s32>(kShopTables[k] + 64u * r + 4u * s);
            int n = 0;  // (the row ends at its first -1)
            while (n < kShopSlots && g_shopOrig[k][r][n] >= 0) ++n;
            g_shopCount[k][r] = n;
        }
    for (const PriceTable& t : kPriceTables)
        for (int i = 1; i < t.count; ++i) {
            const u32 e = t.base + t.stride * static_cast<u32>(i);
            const u32 price = mem<u32>(e + t.price);
            if (price == 0 || (mem<u16>(e + t.flags) & 4)) continue;
            g_prices.push_back({e + t.price, price, t.category, i});
        }
    // the weapons, and which of them pl_add gives a joining character (Zero's return has its own)
    std::set<int> starts{mem<s16>(0x803282BCu)};
    for (u32 id = 0; id < 7; ++id) starts.insert(mem<s16>(0x80327C38u + 212u * id + 184u));
    for (int i = 0; i < kWeaponCount; ++i) {
        Weapon w{mem<s16>(kWeaponIds + 2u * static_cast<u32>(i)), 0, {}, false, false};
        const u32 e = kWeaponTable + kWeaponSize * static_cast<u32>(w.id);
        w.owner = mem<u16>(e + kWeaponOwner);
        for (u32 k = 0; k < 4; ++k) w.stat[k] = mem<s16>(e + kWeaponStat + 2 * k);
        w.start = starts.count(w.id) != 0;
        w.stays = w.start || w.stat[0] <= 0 || w.id == kRedLotusSaber;
        g_weapons.push_back(w);
    }
    read_sub_weapons();
    read_force_metals();
    read_gears();
    story_bosses::read();
    log_info("randomizer: %zu treasure boxes, %zu prices in main.dol, %zu random encounter groups of %zu encounters, "
             "%zu weapons, %zu numbers of sub weapons, %zu of Force Metals, the elements of %zu enemies", g_boxes.size(),
             g_prices.size(), g_enc.size(), g_encAreas.size(), g_weapons.size(), g_subs.size(), g_metals.size(), g_foes.size());
    if (solo) solo_shop::refresh();
    if (finds) solo_finds::refresh();
}

// ---------------------------------------------------------------- the tables of a seed

struct Tables {
    std::vector<s32> boxes;  // per g_boxes
    std::vector<s32> kinds;  // per g_boxes: the color, the original one but with kColorsContents
    s32 shops[kShopKinds][kShopRows][kShopSlots];
    std::vector<u32> prices;  // per g_prices
    std::vector<std::array<s32, 2>> drops, dropsOrig;  // per enemy id: the two drop item codes
    std::vector<int> enc;  // per g_enc: the slot of g_enc whose group is there
    std::vector<std::array<s16, 4>> weapons;  // per g_weapons: power, armor, shield, speed
    std::vector<s32> subs, metals;  // per g_subs, g_metals
    Gears gear;  // the starting equipment
    std::vector<Elements> weak;  // per enemy id: what it takes from fire, water and thunder
    story_bosses::Order bosses = story_bosses::kOriginal;
    story_bosses::Rule bossRule = story_bosses::Rule::kShuffled;
};

// The ids the characters start with (their values change by at most kStartWeaponVariance percent): the original
// ones; with other starting equipment those things, and the original ones that come into the stock with them.
struct Starts {
    std::set<int> weapons, subs, metals;
};

// Nothing else in the game gives this original thing (kind: 0 weapon, 2 Force Metal): no shop trades it. (X Heart
// is not for sale either, but nobody starts with it.)
bool irreplaceable(int kind, int id) {
    const auto& v = g_things[kind];
    const auto it = std::find_if(v.begin(), v.end(), [&](const Thing& t) { return t.id == id; });
    return it != v.end() && !it->sold;
}

Starts starts_of(const Gears& gear) {
    Starts s;
    const bool other = gear != g_gear;
    for (const Gears* gears : {&gear, static_cast<const Gears*>(&g_gear)})
        for (const Gear& g : *gears) {
            const bool stock = other && gears == &g_gear;
            if (!stock || irreplaceable(0, g.weapon)) s.weapons.insert(g.weapon);
            for (const s16 id : g.subs)
                if (!stock && id > 0) s.subs.insert(id);
            for (const s16 id : g.metals)
                if (id > 0 && (!stock || irreplaceable(2, id))) s.metals.insert(id);
        }
    return s;
}

// The starting equipment (the head of this file).
Gears draw_gears(int option, Rng r) {
    Gears out;
    const auto pick = [&r](const std::vector<const Thing*>& pool) -> s16 {
        return pool.empty() ? static_cast<s16>(-1) : pool[r.below(static_cast<u32>(pool.size()))]->id;
    };
    for (int c = 0; c < kGears; ++c) {
        const Gear& was = g_gear[static_cast<size_t>(c)];
        Gear& g = out[static_cast<size_t>(c)];
        const bool similar = option == kStartSimilar;
        // (what the character can equip and does not start with originally)
        const auto can = [who = owner_of(c)](const Thing& t, const auto& old) {
            return (t.owner >> who & 1) != 0 && std::find(old.begin(), old.end(), t.id) == old.end();
        };
        std::vector<const Thing*> pool;
        // the main weapon: not the original one, and at Zero's return not the one he joined with
        for (const Thing& t : g_things[0])
            if (can(t, std::array{was.weapon}) && !(c == 7 && t.id == out[1].weapon) && (!similar || (t.sold && t.price > 0 && t.weight >= 100)))
                pool.push_back(&t);
        if (similar && pool.size() > kSimilarWeapons) {
            std::stable_sort(pool.begin(), pool.end(), [](const Thing* a, const Thing* b) { return a->price < b->price; });
            const s32 most = pool[kSimilarWeapons - 1]->price;
            std::erase_if(pool, [most](const Thing* t) { return t->price > most; });
        }
        g.weapon = pick(pool);
        if (g.weapon < 0) g.weapon = was.weapon;  // (cannot be: every character has more weapons)
        // the sub weapons
        const auto erosion = [](const Thing& t) { return std::max<s32>(t.weight, 0); };  // (Minus Metals bring no room)
        const auto find = [](int kind, int id) {
            return std::find_if(g_things[kind].begin(), g_things[kind].end(), [id](const Thing& t) { return t.id == id; });
        };
        for (size_t k = 0; k < 2; ++k) {
            const auto own = find(1, was.subs[k]);
            if (similar && own == g_things[1].end()) continue;
            pool.clear();
            for (const Thing& t : g_things[1])
                if (can(t, was.subs) && t.id != g.subs[0] &&
                    (!similar || std::abs(t.price - own->price) <= kSimilarSubPrice))
                    pool.push_back(&t);
            g.subs[k] = pick(pool);
        }
        // the Force Metals, within what the character bears
        const size_t slots = static_cast<size_t>(g_slots[static_cast<size_t>(c)]);
        const size_t count = similar ? slots : r.below(static_cast<u32>(slots) + 1);
        s32 room = g_bears[static_cast<size_t>(c)];
        for (size_t k = 0; k < count; ++k) {
            const auto own = find(2, was.metals[k]);
            if (similar && own == g_things[2].end()) continue;
            pool.clear();
            for (const Thing& t : g_things[2])
                if (can(t, was.metals) && erosion(t) <= room &&
                    std::find(g.metals.begin(), g.metals.end(), t.id) == g.metals.end() &&
                    (!similar || (t.price > 0 && t.price <= kSimilarMetalPrice && std::abs(t.weight - own->weight) <= kSimilarErosion)))
                    pool.push_back(&t);
            g.metals[k] = pick(pool);
            if (g.metals[k] > 0) room -= erosion(*find(2, g.metals[k]));
        }
    }
    return out;
}

// The rows of one kind of shop k (generate). The pool is every id the kind's rows sell; an id's
// span is the rows that sold it, from the first to the last (row 9, the special stock, counts as
// the chapter after 10), and it may stand in a row within one chapter of its span. First every id
// of the pool gets one place (at the start in its first row; then 40 x N random swaps of two places
// that keep the span rule), so everything that was for sale stays for sale somewhere. An item row
// that held Cure One or Cure All keeps a place for one: Cure One in chapters 2..4, either later,
// Cure All at least once. The free places are then drawn, without repeats in a row, from the ids
// whose span fits the row (from the whole pool when none is left), and every row is sorted.
void draw_shop_rows(int k, s32 (&rows)[kShopRows][kShopSlots], Rng& r) {
    std::map<s32, std::pair<int, int>> span;  // id -> its first and last row
    for (int row = 0; row < kShopRows; ++row)
        for (int s = 0; s < g_shopCount[k][row]; ++s)
            span.try_emplace(g_shopOrig[k][row][s], row, row).first->second.second = row;
    if (span.empty()) return;
    const auto fits = [&](s32 id, int row) {
        if (id < 0) return true;
        const auto& [first, last] = span.at(id);
        return row >= first - 1 && row <= last + 1;
    };
    const auto is_cure = [k](s32 id) { return k == 0 && (id == kCureOne || id == kCureAll); };
    // the places of the pool (the cures aside: they have a place of their own)
    std::array<bool, kShopRows> cure{};
    std::vector<int> rowOf;  // per place: its row
    std::vector<s32> place;  // per place: the id there, -1 free
    for (int row = 0; row < kShopRows; ++row) {
        const int n = g_shopCount[k][row];
        cure[row] = std::any_of(g_shopOrig[k][row], g_shopOrig[k][row] + n, is_cure);
        for (int s = cure[row] ? 1 : 0; s < n; ++s) {
            rowOf.push_back(row);
            place.push_back(-1);
        }
    }
    const u32 n = static_cast<u32>(place.size());
    for (const auto& [id, sp] : span) {
        if (is_cure(id)) continue;
        u32 at = n;  // a free place in its first row (there always is one: that row sold it), else any that fits
        for (u32 i = 0; i < n && at == n; ++i)
            if (place[i] < 0 && rowOf[i] == sp.first) at = i;
        for (u32 i = 0; i < n && at == n; ++i)
            if (place[i] < 0 && fits(id, rowOf[i])) at = i;
        if (at == n) {
            log_warn("randomizer: %s: no place for id %d", kShopNames[k], id);
            continue;
        }
        place[at] = id;
    }
    for (u32 i = 0; i < 40 * n; ++i) {
        const u32 a = r.below(n), b = r.below(n);
        if (rowOf[a] == rowOf[b] || !fits(place[a], rowOf[b]) || !fits(place[b], rowOf[a])) continue;
        std::swap(place[a], place[b]);
    }
    // the healing item of every item row that had one
    std::array<s32, kShopRows> cureOf{};
    std::vector<int> late;  // the rows with a cure from chapter 5 on
    for (int row = 0; row < kShopRows; ++row) {
        if (!cure[row]) continue;
        cureOf[row] = row < 3 ? kCureOne : (r.below(2) ? kCureAll : kCureOne);
        if (row >= 3) late.push_back(row);
    }
    if (!late.empty() && std::none_of(cureOf.begin(), cureOf.end(), [](s32 id) { return id == kCureAll; }))
        cureOf[static_cast<size_t>(late[r.below(static_cast<u32>(late.size()))])] = kCureAll;
    // the rows: the places, the cure, the free places drawn
    for (int row = 0; row < kShopRows; ++row) {
        const size_t len = static_cast<size_t>(g_shopCount[k][row]);
        std::vector<s32> ids;
        for (u32 i = 0; i < n; ++i)
            if (rowOf[i] == row && place[i] >= 0) ids.push_back(place[i]);
        if (cure[row]) ids.push_back(cureOf[static_cast<size_t>(row)]);
        const auto absent = [&](s32 id) { return std::find(ids.begin(), ids.end(), id) == ids.end(); };
        while (ids.size() < len) {
            std::vector<s32> pick;
            for (const auto& [id, sp] : span)
                if (fits(id, row) && absent(id)) pick.push_back(id);
            if (pick.empty())
                for (const auto& [id, sp] : span)
                    if (absent(id)) pick.push_back(id);
            if (pick.empty()) break;  // (cannot be: a row is no longer than the pool)
            ids.push_back(pick[r.below(static_cast<u32>(pick.size()))]);
        }
        std::sort(ids.begin(), ids.end());
        for (size_t i = 0; i < len && i < ids.size(); ++i) rows[row][i] = ids[i];
    }
}

// The numbers of `list` (sub weapons or Force Metals): each by itself within +-`variance` percent and its
// limits, the ones a character starts with (`starts`) within kStartWeaponVariance; then every Force Metal named by
// its number above the one before it in its family. The rounding to whole numbers (to the step) never
// leaves the percentage: 1 stays 1, and 3 stays 3 at +-25 %. (The ranges of neighbours overlap by less
// than the steps between them, so the order never leaves a range either: test_values.)
std::vector<s32> draw_numbers(const std::vector<Number>& list, const std::set<int>& starts, int variance, Rng r) {
    std::vector<s32> out;
    std::map<int, s32> before;  // per family
    for (const Number& n : list) {
        const bool start = starts.count(n.id) != 0;
        const int most = start ? std::min(variance, kStartWeaponVariance) : variance;
        const int percent = 100 - most + static_cast<int>(r.below(static_cast<u32>(2 * most + 1)));
        const int own = std::abs(n.value);
        s32 v = n.divides ? (own * 100 + percent / 2) / percent : (own * percent + 50) / 100;
        if (n.step > 1) v = (v + n.step / 2) / n.step * n.step;
        // the smallest and largest number (a multiple of the step) that keep the percentage; own is between
        const int less = 100 - most, more = 100 + most, unit = 100 * n.step;
        const s32 low = n.divides ? (own * 100 + more - 1) / more : (own * less + unit - 1) / unit * n.step;
        const s32 high = n.divides ? own * 100 / less : own * more / unit * n.step;
        v = std::clamp(v, std::max(low, n.step), std::min(high, n.erosion && start ? own : n.most));
        if (n.family >= 0) {
            const auto [last, first] = before.try_emplace(n.family, v);
            if (!first) last->second = v = std::max(v, last->second + n.step);
        }
        out.push_back(n.value < 0 ? -v : v);
    }
    return out;
}

// "Similar" weaknesses: two enemies of these levels may swap their values.
bool near_levels(int a, int b) { return std::abs(a - b) <= std::max(kFoeLevels, std::max(a, b) / 3); }

// The enemies' elements: with `swap` random swaps of whole sets first, taken when both enemies are of similar level;
// then every set lies on the elements in another order, never the enemy's original one.
void draw_weaknesses(bool swap, std::vector<Elements>& weak, Rng r) {
    const u32 n = static_cast<u32>(g_foes.size());
    std::vector<size_t> from(n);  // whose values a foe has
    for (u32 i = 0; i < n; ++i) from[i] = i;
    for (u32 k = 0; swap && k < 40 * n; ++k) {
        const u32 i = r.below(n), j = r.below(n);
        const Foe &a = g_foes[i], &b = g_foes[j];
        if (i == j || a.boss != b.boss || a.changes || b.changes || !near_levels(g_foes[from[j]].level, a.level) ||
            !near_levels(g_foes[from[i]].level, b.level))
            continue;
        std::swap(from[i], from[j]);
    }
    constexpr int kOrders[6][3] = {{0, 1, 2}, {0, 2, 1}, {1, 0, 2}, {1, 2, 0}, {2, 0, 1}, {2, 1, 0}};
    for (u32 i = 0; i < n; ++i) {
        const Elements& set = g_foes[from[i]].own;
        std::vector<Elements> other;
        for (const auto& o : kOrders)
            if (const Elements e{set[o[0]], set[o[1]], set[o[2]]}; e != g_foes[i].own) other.push_back(e);
        const u32 pick = r.below(static_cast<u32>(other.size()));
        if (other.empty()) continue;  // (100 percent everywhere, as before)
        for (const int id : g_foes[i].ids) weak[static_cast<size_t>(id)] = other[pick];
    }
}

// kEncountersLevel: group `g` may take the place of group `p` of any chapter when both are about as strong.
// The levels alone do not say it: the armor is subtracted from the power, so a hit takes X at level 4 about 20
// LE from enemies of level 3, 30 to 300 from those of level 5 and 80 to 340 from those of level 9 (the game's
// damage formula, a skill of 100 %), and four of a kind are not one. So: the strongest enemies' levels within 2
// (from 12 on a quarter of the lower level), the life energy together within a factor of 2, the power of the
// hardest hitter within 1.5, and the EXP together, the game's own measure of a fight's worth, within 1.4. The
// party's hits lose the enemy's armor (sabers) or shield (shots) in the same way, so the highest of each within
// 1.5 too: without it an Einhammer (armor 36) came to chapter 1, where Zero's 33 power does nothing to it.
// (ARCHITECTURE.md, "Randomizer": what fights in chapter 1 cost with these limits and wider ones.)
bool about_as_strong(const EncSlot& g, const EncSlot& p) {
    const auto close = [](int a, int b, int percent) { return a * 100 <= b * percent && b * 100 <= a * percent; };
    return std::abs(g.level - p.level) <= std::max(2, std::min(g.level, p.level) / 4) && close(g.life, p.life, 200) &&
           close(g.power, p.power, 150) && close(g.armor, p.armor, 150) && close(g.shield, p.shield, 150) &&
           close(g.exp, p.exp, 140);
}

Tables generate(const Options& o) {
    Tables t;
    // treasure boxes: shuffled; by chapter as random swaps that keep every item within one chapter of
    // the box it came from. With the colors kept each color by itself, otherwise all boxes together.
    t.boxes.reserve(g_boxes.size());
    for (const Box& b : g_boxes) t.boxes.push_back(b.item);
    if (o.chests) {
        Rng r = stream(o.seed, 1);
        std::map<s32, std::vector<u32>> sets;  // the boxes that share their items
        for (u32 i = 0; i < g_boxes.size(); ++i) sets[o.chestColors == kColorsOwn ? g_boxes[i].kind : 0].push_back(i);
        std::vector<int> from;  // the chapter of the box the item came from
        for (const Box& b : g_boxes) from.push_back(b.chapter);
        for (const auto& [kind, set] : sets) {
            const u32 n = static_cast<u32>(set.size());
            if (!o.chestsByChapter) {
                std::vector<s32> items;
                for (const u32 i : set) items.push_back(t.boxes[i]);
                shuffle(items, r);
                for (u32 k = 0; k < n; ++k) t.boxes[set[k]] = items[k];
                continue;
            }
            for (u32 k = 0; k < 40 * n; ++k) {
                const u32 a = r.below(n), b = r.below(n);
                const u32 i = set[a], j = set[b];
                if (i == j || std::abs(from[i] - g_boxes[j].chapter) > 1 || std::abs(from[j] - g_boxes[i].chapter) > 1)
                    continue;
                std::swap(t.boxes[i], t.boxes[j]);
                std::swap(from[i], from[j]);
            }
        }
    }
    // (the colors draw nothing: with kColorsContents every box holds what it does with kColorsPlaces)
    t.kinds.reserve(g_boxes.size());
    for (size_t i = 0; i < g_boxes.size(); ++i)
        t.kinds.push_back(o.chests && o.chestColors == kColorsContents ? color_of(t.boxes[i]) : g_boxes[i].kind);
    // shops (every id of a kind of shop is sold again, near the chapters that sold it)
    std::memcpy(t.shops, g_shopOrig, sizeof(t.shops));
    if (o.shops) {
        Rng r = stream(o.seed, 2);
        for (int k = 0; k < kShopKinds; ++k) draw_shop_rows(k, t.shops[k], r);
    }
    // prices: +-N percent, round to 10 from 100 on
    t.prices.reserve(g_prices.size());
    for (const Price& p : g_prices) t.prices.push_back(p.value);
    const int pct = kPriceVariance[std::clamp(o.prices, 0, kPriceCount - 1)];
    if (pct > 0) {
        Rng r = stream(o.seed, 3);
        for (u32& v : t.prices) {
            const u64 factor = static_cast<u64>(100 - pct + static_cast<int>(r.below(static_cast<u32>(2 * pct + 1))));
            u64 x = (static_cast<u64>(v) * factor + 50) / 100;
            if (v >= 100) x = (x + 5) / 10 * 10;
            v = static_cast<u32>(std::max<u64>(x, 1));
        }
    }
    // enemy drops (the enemy table of the disc files; the bosses keep theirs)
    const int enemies = lexicon::enemy_count();
    t.drops.assign(static_cast<size_t>(enemies), {0, 0});
    std::vector<std::pair<int, int>> slots;  // (enemy, drop) that take part
    for (int id = 0; id < enemies; ++id) {
        lexicon::Loot l;
        if (!lexicon::loot(id, l)) continue;
        for (int s = 0; s < 2; ++s) {
            t.drops[static_cast<size_t>(id)][s] = l.item[s];
            const int cat = category(l.item[s]);
            if (!l.boss && l.rate[s] > 0 && l.item[s] > 0 && cat <= 4 && (l.item[s] & 0xFFFF) != 0)
                slots.emplace_back(id, s);
        }
    }
    t.dropsOrig = t.drops;
    if (o.drops && !slots.empty()) {
        Rng r = stream(o.seed, 4);
        std::vector<s32> items;
        for (const auto& [id, s] : slots) items.push_back(t.drops[static_cast<size_t>(id)][s]);
        shuffle(items, r);
        for (size_t i = 0; i < slots.size(); ++i) t.drops[static_cast<size_t>(slots[i].first)][slots[i].second] = items[i];
    }
    // random encounter groups: random swaps that are only taken when both groups fit their new place
    // (the chapter, the level of the strongest enemy and the life energy together of the group that
    // was there; "level": how strong it was, in any chapter, which few pairs are: more tries)
    const u32 n = static_cast<u32>(g_enc.size());
    t.enc.resize(n);
    for (u32 i = 0; i < n; ++i) t.enc[i] = static_cast<int>(i);
    if (o.encounters > kEncountersOff && n > 1) {
        Rng r = stream(o.seed, 5);
        const bool wide = o.encounters == kEncountersWide, level = o.encounters == kEncountersLevel;
        const int chapters = wide ? 1 : 0, levels = wide ? 6 : 3, factor = wide ? 200 : 150;
        const auto fits = [&](int group, u32 place) {
            const EncSlot& g = g_enc[static_cast<size_t>(group)];
            const EncSlot& p = g_enc[place];
            if (level) return about_as_strong(g, p);
            return std::abs(g.chapter - p.chapter) <= chapters && std::abs(g.level - p.level) <= levels &&
                   g.life * 100 <= p.life * factor && p.life * 100 <= g.life * factor;
        };
        for (u32 k = 0; k < (level ? 200 : 40) * n; ++k) {
            const u32 i = r.below(n), j = r.below(n);
            if (i == j || !fits(t.enc[j], i) || !fits(t.enc[i], j)) continue;
            std::swap(t.enc[i], t.enc[j]);
        }
    }
    // starting equipment (before the values, which spare it)
    t.gear = o.startEquipment > kStartOff ? draw_gears(o.startEquipment, stream(o.seed, 9)) : g_gear;
    const Starts starts = starts_of(t.gear);
    // weapon stats
    for (const Weapon& w : g_weapons) t.weapons.push_back(w.stat);
    if (o.weaponStats == kWeaponsShuffled) {
        // random swaps of all four values within one character's weapons, taken when both weapons keep
        // a power between half and twice their own
        Rng r = stream(o.seed, 6);
        const u32 count = static_cast<u32>(g_weapons.size());
        const auto fits = [&](int power, u32 place) {
            const int own = g_weapons[place].stat[0];
            return power * 2 >= own && power <= own * 2;
        };
        for (u32 k = 0; k < 40 * count; ++k) {
            const u32 i = r.below(count), j = r.below(count);
            const Weapon &a = g_weapons[i], &b = g_weapons[j];
            if (i == j || a.owner != b.owner || a.stays || b.stays || starts.weapons.count(a.id) || starts.weapons.count(b.id))
                continue;
            if (!fits(t.weapons[j][0], i) || !fits(t.weapons[i][0], j)) continue;
            std::swap(t.weapons[i], t.weapons[j]);
        }
    } else if (const int variance = weapon_variance(o.weaponStats); variance > 0) {
        Rng r = stream(o.seed, 6);
        for (size_t i = 0; i < g_weapons.size(); ++i) {
            const int most = starts.weapons.count(g_weapons[i].id) ? std::min(variance, kStartWeaponVariance) : variance;
            for (size_t k = 0; k < 4; ++k) {
                const int percent = 100 - most + static_cast<int>(r.below(static_cast<u32>(2 * most + 1)));
                const int own = g_weapons[i].stat[k];
                int v = (std::abs(own) * percent + 50) / 100;  // (a speed below 0 slows: the same range)
                if (k == 0 && own > 0) v = std::max(v, 1);
                t.weapons[i][k] = static_cast<s16>(own < 0 ? -v : v);
            }
        }
    }
    // sub weapon and Force Metal values
    for (const Number& n : g_subs) t.subs.push_back(n.value);
    for (const Number& n : g_metals) t.metals.push_back(n.value);
    if (const int v = value_variance(o.subWeapons)) t.subs = draw_numbers(g_subs, starts.subs, v, stream(o.seed, 7));
    if (const int v = value_variance(o.forceMetals))
        t.metals = draw_numbers(g_metals, starts.metals, v, stream(o.seed, 8));
    // weaknesses
    t.weak = g_elements;
    if (o.weaknesses > kWeaknessesOff) draw_weaknesses(o.weaknesses == kWeaknessesSimilar, t.weak, stream(o.seed, 10));
    if (o.bosses) {
        t.bossRule = static_cast<story_bosses::Rule>(o.bosses);
        t.bosses = story_bosses::draw(t.bossRule, [r = stream(o.seed, 11)](u32 n) mutable { return r.below(n); });
    }
    return t;
}

// ---------------------------------------------------------------- state

bool g_applied = false;  // the tables in memory differ from the originals
bool g_active = false;
Options g_options;
Tables g_tables;
std::string g_spoiler;
bool g_showSpoiler = false;  // F1's spoiler view of the game in play is open, also while the menu is closed
std::string g_spoilerView;   // its text (made when it opens, and by write_spoiler)

// The amounts the Force Metals' names showed since the program started, other than their own.
std::map<int, std::set<s32>> g_named;

// The Force Metals named by their amount: `t`'s numbers at the end of the names. The game's dictionary
// (g_dic[5], codes 0x092..0x09B are 0..9) is changed in place, only where it holds the name's own number or
// one written here before; a number never has more digits than the disc's.
void write_names(const Tables& t) {
    const MesEntry& d = g_dic[kMetalDic];
    const bool loaded = d.info && d.codes && d.count > kMetalCount && d.id == name2id(kMetalDicName);
    for (size_t i = 0; i < g_metals.size() && i < t.metals.size(); ++i) {
        const Number& n = g_metals[i];
        const s32 want = t.metals[i];
        if (n.family < 0 || (want == n.value && !g_named.count(n.id))) continue;
        game_text::set_amount(kMetalDicName, n.id, want == n.value ? 0 : want);
        if (want != n.value) g_named[n.id].insert(want);
        if (!loaded) continue;
        u8* rec = d.info + 4 * n.id;
        const s16 first = static_cast<s16>(rd16(rec));
        s16 count = static_cast<s16>(rd16(rec + 2));
        u8* codes = d.codes + 2 * first;
        s32 now = 0;
        s32 digit = 1;
        for (; count > 0 && digit < 100000; --count, digit *= 10) {
            const u16 c = rd16(codes + 2 * (count - 1));
            if (c < 0x092 || c > 0x09B) break;
            now += (c - 0x092) * digit;
        }
        if (now == want) continue;
        if (now != n.value && !g_named[n.id].count(now)) {
            log_warn("randomizer: the name of Force Metal %d ends with %d, not %d: left as it is", n.id, now, n.value);
            continue;
        }
        for (const char c : std::to_string(want)) wr16(codes + 2 * count++, static_cast<u16>(0x092 + (c - '0')));
        wr16(rec + 2, static_cast<u16>(count));
    }
}

void write_tables(const Tables& t) {
    for (size_t i = 0; i < g_boxes.size() && i < t.boxes.size(); ++i) {
        mem<s32>(g_boxes[i].addr) = t.kinds[i];
        mem<s32>(g_boxes[i].addr + 12) = t.boxes[i];
    }
    for (int k = 0; k < kShopKinds; ++k)
        for (int r = 0; r < kShopRows; ++r)
            for (int s = 0; s < g_shopCount[k][r]; ++s) mem<s32>(kShopTables[k] + 64u * r + 4u * s) = t.shops[k][r][s];
    for (size_t i = 0; i < g_prices.size() && i < t.prices.size(); ++i) mem<u32>(g_prices[i].addr) = t.prices[i];
    for (size_t i = 0; i < g_weapons.size() && i < t.weapons.size(); ++i)
        for (u32 k = 0; k < 4; ++k)
            mem<s16>(kWeaponTable + kWeaponSize * static_cast<u32>(g_weapons[i].id) + kWeaponStat + 2 * k) =
                t.weapons[i][k];
    for (size_t i = 0; i < g_subs.size() && i < t.subs.size(); ++i) store(g_subs[i], t.subs[i]);
    for (size_t i = 0; i < g_metals.size() && i < t.metals.size(); ++i) store(g_metals[i], t.metals[i]);
    for (int c = 0; c < kGears; ++c) write_gear(c, t.gear[static_cast<size_t>(c)]);
    write_names(t);
    story_bosses::write(t.bossRule, t.bosses);
}

const Options kNothing{0, false, false, false, 0, false, 0};  // the original tables

void deactivate() {
    if (g_applied) {
        write_tables(generate(kNothing));
        g_applied = false;
    }
    g_active = false;
    g_spoiler.clear();
}

void activate(const Options& o) {
    if (!g_read) read_originals();
    g_tables = generate(o);
    write_tables(g_tables);
    g_applied = true;
    g_active = true;
    g_options = o;
}

// The elements of the battle's enemy table (g_enemyDat), and the ones an enemy takes during the fight: `from` tells
// for each element whose original value it has now, and the same goes for the values of its other states. The
// numbers of enemies and of such states changed, for the log.
std::pair<int, int> set_weaknesses() {
    const s32 count = std::min<s32>(g_enemyDatCount, static_cast<s32>(g_tables.weak.size()));
    int changed = 0, states = 0;
    for (s32 id = 0; id < count; ++id) {
        u8* e = g_enemyDat + kEnemySize * static_cast<u32>(id);
        const Elements &was = g_elements[static_cast<size_t>(id)], &now = g_tables.weak[static_cast<size_t>(id)];
        if (was == now || read_elements(e) != was) continue;  // (not the original values)
        for (size_t k = 0; k < 3; ++k) wr32(e + kElements + 4 * k, now[k]);
        ++changed;
        if (g_foeKind[static_cast<size_t>(id)] != 2) continue;
        std::array<size_t, 3> from{};
        for (size_t k = 0; k < 3; ++k) from[k] = static_cast<size_t>(std::find(was.begin(), was.end(), now[k]) - was.begin()) % 3;
        std::set<u8*> done;
        for (int i = 0; i < kReactionCount; ++i) {
            const u8* r = e + kReactions + kReactionSize * static_cast<u32>(i);
            u8* a = ptr<u8>(rd32(r + 28));
            for (s32 n = static_cast<s32>(rd32(r + 24)); n > 0; --n, a += kActionSize) {
                if (static_cast<s32>(rd32(a)) != kActionElements || !done.insert(a).second) continue;
                const u32 v[3] = {rd32(a + 4), rd32(a + 8), rd32(a + 12)};
                for (size_t k = 0; k < 3; ++k) wr32(a + 4 + 4 * k, v[from[k]]);
                ++states;
            }
        }
    }
    return {changed, states};
}

// ---------------------------------------------------------------- names (the spoiler log)

std::string item_name(s32 item) {
    const int cat = category(item), idx = item & 0xFFFF;
    if (cat == 5) return std::to_string(idx) + " Force Metal Energy";
    if (cat == 6) return std::to_string(idx) + " zenny";
    static const char* const dics[9] = {"namitem", "nambuki", "namforce", "namsubw", "namspitm",
                                        nullptr,   nullptr,   "namkey",   "namomake"};
    std::string s = cat < 9 && dics[cat] ? game_text::entry(0, dics[cat], idx) : std::string();
    if (s.empty()) {
        char b[24];
        std::snprintf(b, sizeof(b), "item %05X", static_cast<unsigned>(item));
        s = b;
    }
    return s;
}

u32 price_of(const Tables& t, int cat, int id) {
    for (size_t i = 0; i < g_prices.size(); ++i)
        if (g_prices[i].category == cat && g_prices[i].id == id) return t.prices[i];
    return 0;
}

std::string options_text(const Options& o) {
    std::string s = "Treasure boxes: ";
    s += !o.chests ? "unchanged" : o.chestsByChapter ? "shuffled with the same or a neighbouring chapter" : "shuffled";
    if (o.chests && o.chestColors == kColorsOwn) s += ", each colour by itself";
    if (o.chests && o.chestColors == kColorsContents) s += ", each box in the colour of what it holds";
    s += "\nShops: ";
    s += o.shops ? "drawn anew" : "unchanged";
    s += "\nPrices: ";
    s += o.prices > 0 ? "within +-" + std::to_string(kPriceVariance[std::clamp(o.prices, 0, 3)]) + " %" : "unchanged";
    s += "\nEnemy drops: ";
    s += o.drops ? "shuffled (bosses keep theirs)" : "unchanged";
    s += "\nRandom encounters: ";
    s += o.encounters == kEncountersChapter ? "groups shuffled within the chapter"
         : o.encounters == kEncountersWide  ? "groups shuffled wide (a neighbouring chapter too)"
         : o.encounters == kEncountersLevel ? "groups shuffled between places of about the same strength in any chapter"
                                            : "unchanged";
    s += "\nWeapon stats: ";
    if (const int v = weapon_variance(o.weaponStats)) s += "within +-" + std::to_string(v) + " %";
    else s += o.weaponStats == kWeaponsShuffled ? "shuffled within each character's weapons" : "unchanged";
    // (told only when they are on: the log of an older code stays what it was)
    if (const int v = value_variance(o.subWeapons)) s += "\nSub weapon values: within +-" + std::to_string(v) + " %";
    if (const int v = value_variance(o.forceMetals)) s += "\nForce Metal values: within +-" + std::to_string(v) + " %";
    if (o.startEquipment > kStartOff)
        s += std::string("\nStarting equipment: ") +
             (o.startEquipment == kStartSimilar ? "about as strong as the original" : "anything the character can equip");
    if (o.weaknesses > kWeaknessesOff)
        s += std::string("\nWeaknesses: ") + (o.weaknesses == kWeaknessesElements
                                                  ? "every enemy's values on other elements"
                                                  : "swapped among enemies of similar level, on other elements");
    if (o.bosses)
        s += std::string("\nStory bosses: shuffled") + (o.bosses == kBossesSimilar ? ", only to places of similar difficulty" : "") +
             " (experimental; the scenes still show the original boss)";
    return s + "\n";
}

fs::path dir() { return host_save_dir() / "randomizer"; }

// The spoiler log of a playthrough: named by its flags, so the same seed with other options has its own.
fs::path spoiler_file(const Options& o) { return dir() / (encode(o) + ".txt"); }

std::string utf8(const fs::path& p) {
    const std::u8string s = p.u8string();
    return std::string(s.begin(), s.end());
}

bool write_text(const fs::path& path, const std::string& text, std::string& error) {
    std::error_code ec;
    fs::create_directories(path.parent_path(), ec);
    const fs::path tmp = fs::path(path).concat(".tmp");
    {
        std::ofstream f(tmp, std::ios::binary);
        if (!f || !(f << text) || !f.flush()) {
            error = "cannot write " + utf8(tmp);
            return false;
        }
    }
    fs::rename(tmp, path, ec);
    if (ec) {
        error = "cannot write " + utf8(path) + ": " + ec.message();
        fs::remove(tmp, ec);
        return false;
    }
    return true;
}

// "Mettaur x2, Preon": the enemies of an encounter record.
std::string group_text(const std::array<u8, 16>& r) {
    std::vector<std::pair<int, int>> ids;  // (id, count) in the record's order
    for (int e = 0; e < 4; ++e) {
        const int id = static_cast<s16>(r[4 + 2 * e] << 8 | r[5 + 2 * e]);
        if (id < 0) continue;
        auto it = std::find_if(ids.begin(), ids.end(), [&](const auto& p) { return p.first == id; });
        if (it == ids.end()) ids.emplace_back(id, 1);
        else ++it->second;
    }
    std::string s;
    for (const auto& [id, count] : ids) {
        std::string name = discord_presence::game_name(discord_presence::NameList::kEnemies, id, 0);
        if (name.empty()) name = "enemy " + std::to_string(id);
        s += (s.empty() ? "" : ", ") + name + (count > 1 ? " x" + std::to_string(count) : std::string());
    }
    return s;
}

// The changed numbers, a line per sub weapon or Force Metal: "Micro Missile: Weapon Energy 10 -> 12, power
// 40" (a number without an arrow stayed), a Force Metal named by its amount with both names.
std::string numbers_text(const std::vector<Number>& list, const std::vector<s32>& now, int cat) {
    std::string s;
    for (size_t i = 0; i < list.size() && i < now.size(); ++i) {
        const Number& n = list[i];
        if (i == 0 || list[i - 1].id != n.id) {
            const std::string name = item_name(cat << 16 | n.id);
            const std::string was = cat == 2 ? game_text::original(0, kMetalDicName, n.id) : name;
            s += (i ? "\n" : "") + (was == name ? name : was + " -> " + name) + ": ";
        } else {
            s += ", ";
        }
        const std::string what = n.what, over = n.divides ? "1/" : "";
        s += what + (what.back() == '+' ? "" : " ") + over + std::to_string(n.value);
        if (now[i] != n.value) s += " -> " + over + std::to_string(now[i]);
        s += n.unit;
    }
    return s + "\n";
}

// "Guard Buster; Tomahawk, Bait; no Force Metals": what a character starts with.
std::string gear_text(const Gear& g) {
    const auto list = [](const auto& ids, int cat, const char* none) {
        std::string s;
        for (const s16 id : ids)
            if (id > 0) s += (s.empty() ? "" : ", ") + item_name(cat << 16 | id);
        return s.empty() ? std::string(none) : s;
    };
    return item_name(0x10000 | g.weapon) + "; " + list(g.subs, 3, "no sub weapon") + "; " + list(g.metals, 2, "no Force Metal");
}

// The original things that come into the stock as a character joins with others (joined): the main weapon and
// the Force Metals that are nowhere else.
std::vector<s32> replaced(const Gear& was) {
    std::vector<s32> items;
    if (irreplaceable(0, was.weapon)) items.push_back(0x10000 | was.weapon);
    for (const s16 id : was.metals)
        if (id > 0 && irreplaceable(2, id)) items.push_back(0x20000 | id);
    return items;
}

// "200 / 75 / absorbs": what an enemy takes from fire, water and thunder.
std::string elements_text(const Elements& e) {
    std::string s;
    for (const u8 level : e) {
        const int pct = lexicon::element_percent(level);
        s += (s.empty() ? "" : " / ") + (pct < 0 ? std::string("absorbs") : std::to_string(pct));
    }
    return s;
}

// What the player finds in a box the tables give `item`: the rules of the run may change it (solo_finds.h, tank_finds.h).
s32 found_in(const Box& b, s32 item) { return solo_finds::find(tank_finds::item_in(b.addr, item)); }

std::string spoiler_text(const Options& o, const Tables& t) {
    std::ostringstream s;
    s << "Mega Man X Command Mission - randomizer spoiler log\n\nFlags: " << encode(o) << "\nSeed: " << o.seed << "\n"
      << options_text(o);
    if (!run_code::active().empty())
        s << "Run code: " << run_code::active() << "\nThe run started with: " << run_code::active_text() << "\n";
    // (a Solo battles run with a chosen fighter: the boxes and drops below say what he finds)
    if (const std::string finds = solo_finds::head_line(); !finds.empty()) s << finds << "\n";
    if (const std::string tanks = tank_finds::head_line(); !tanks.empty()) s << tanks << "\n";
    if (o.chests) {
        s << "\n== Treasure boxes (chapter, place: item, originally)\n";
        for (size_t i = 0; i < g_boxes.size(); ++i) {
            const Box& b = g_boxes[i];
            std::string where = discord_presence::location(b.stage, b.area);
            if (where.empty()) where = "stage " + std::to_string(b.stage) + " area " + std::to_string(b.area);
            s << "ch " << b.chapter << "  " << where << " (" << (o.chestColors ? std::string(color_name(tank_finds::kind_of(b.addr, t.kinds[i]))) + " " : "")
              << "box " << b.flag << "): " << item_name(found_in(b, t.boxes[i]));
            if (found_in(b, t.boxes[i]) != b.item) s << "  (was " << item_name(b.item) << ")";
            s << "\n";
        }
    }
    if (const std::string tanks = tank_finds::spoiler(item_name, o.chests); !tanks.empty())
        s << (o.chests ? "\n== The box of Tank Parts that is never shuffled" : "\n== Boxes of Tank Energy and Tank Parts")
          << ", without Sub Tanks (chapter, place: item, originally)\n" << tanks;
    if (o.shops || o.prices > 0) {
        s << "\n== Shops (price in zenny)\n";
        for (int k = 0; k < kShopKinds; ++k)
            for (int r = 0; r < kShopRows; ++r) {
                if (g_shopCount[k][r] <= 0) continue;
                s << kShopNames[k] << ", " << (r < 9 ? "chapter " + std::to_string(r + 2) : std::string("special stock"))
                  << ":";
                for (int i = 0; i < g_shopCount[k][r]; ++i) {
                    const s32 id = t.shops[k][r][i];
                    s << (i ? ", " : " ") << item_name(kShopCategory[k] << 16 | id) << " "
                      << price_of(t, kShopCategory[k], id);
                }
                s << "\n";
            }
    }
    if (const std::string solo = solo_shop::spoiler(item_name); !solo.empty())
        s << "\n== Weapon shops, for the fighter of Solo battles too (these prices and powers count, whatever the other "
             "lists say)\n" << solo;
    if (const std::string finds = solo_finds::spoiler(item_name); !finds.empty())
        s << "\n== Weapons the fighter of Solo battles cannot use -> what is found instead, in every box, drop, theft and gift "
             "(the lists here say so already; the field menu's page Challenges can change it)\n" << finds;
    if (o.encounters > 0) {
        s << "\n== Random encounters (chapter, encounter, where; the chance of each group: enemies, originally)\n";
        int last = -1;
        for (size_t i = 0; i < g_enc.size() && i < t.enc.size(); ++i) {
            const EncSlot& e = g_enc[i];
            if (e.enc != last) {
                last = e.enc;
                s << "ch " << e.chapter << "  encounter " << e.enc << ":";
                const auto it = g_encAreas.find(e.enc);
                for (size_t k = 0; it != g_encAreas.end() && k < it->second.size(); ++k) {
                    const auto [stage, area] = it->second[k];
                    std::string where = discord_presence::location(stage, area);
                    if (where.empty()) where = "stage " + std::to_string(stage) + " area " + std::to_string(area);
                    s << (k ? "; " : " ") << where;
                }
                s << "\n";
            }
            const std::string now = group_text(g_enc[static_cast<size_t>(t.enc[i])].bytes), was = group_text(e.bytes);
            s << "    " << (e.weight * 100 + 128) / 256 << " %: " << now;
            if (now != was) s << "  (was " << was << ")";  // (a record of the same enemies: no change to see)
            s << "\n";
        }
    }
    if (o.drops) {
        s << "\n== Enemy drops (chance: item, originally)\n";
        for (size_t id = 0; id < t.drops.size(); ++id) {
            lexicon::Loot l;
            if (!lexicon::loot(static_cast<int>(id), l) || (l.rate[0] <= 0 && l.rate[1] <= 0)) continue;
            std::string name = discord_presence::game_name(discord_presence::NameList::kEnemies, static_cast<int>(id), 0);
            if (name.empty()) continue;
            s << name << " (No. " << id << ")" << (l.boss ? ", boss" : "");
            // (his drops stay at his place in the story)
            if (const int p = o.bosses ? story_bosses::place_of(static_cast<int>(id)) : -1;
                p >= 0 && t.bosses[static_cast<size_t>(p)] != p)
                s << ", now from " << story_bosses::name(t.bosses[static_cast<size_t>(p)]) << " in chapter " << story_bosses::chapter(p);
            s << ":";
            for (int k = 0; k < 2; ++k) {
                if (l.rate[k] <= 0 || t.drops[id][k] <= 0) continue;
                const s32 found = solo_finds::find(t.drops[id][k]);
                s << " " << l.rate[k] << " %: " << item_name(found);
                if (found != t.dropsOrig[id][k]) s << " (was " << item_name(t.dropsOrig[id][k]) << ")";
                s << ";";
            }
            s << "\n";
        }
    }
    if (o.weaknesses != kWeaknessesOff) {
        s << "\n== Weaknesses (percent of the damage taken from fire / water / thunder, originally; all others 100 / 100 / 100)\n";
        for (size_t id = 0; id < t.weak.size(); ++id) {
            const std::string name = discord_presence::game_name(discord_presence::NameList::kEnemies, static_cast<int>(id), 0);
            const Elements &now = t.weak[id], &was = g_elements[id];
            if (name.empty() || (neutral(now) && neutral(was))) continue;
            s << name << " (No. " << id << "): " << elements_text(now);
            if (now != was) s << "  (was " << elements_text(was) << ")";
            if (g_foeKind[id] == 2) s << "  at first, the same values change places during the fight";
            s << "\n";
        }
    }
    if (o.bosses) {
        s << "\n== Story bosses (chapter, the boss of the original game -> who fights there, with the strength of the original one)\n";
        for (int p = 0; p < story_bosses::kPlaces; ++p) {
            const int boss = t.bosses[static_cast<size_t>(p)];
            s << "ch " << story_bosses::chapter(p) << "  " << story_bosses::name(p) << " -> "
              << (boss == p ? "the same" : story_bosses::name(boss));
            if (const int life = story_bosses::life_percent(t.bossRule, p, boss); life != 100) s << "  (" << life << " % of the life energy)";
            s << "\n";
        }
    }
    if (o.startEquipment != kStartOff) {
        static const char* const names[kGears] = {"X (new game)", "Zero (chapter 1)", "Spider", "Massimo", "Marino",
                                                  "Cinnamon", "Axl", "Zero (his return)"};
        s << "\n== Starting equipment (main weapon; sub weapons; Force Metals, originally; what comes into the stock)\n";
        for (size_t c = 0; c < t.gear.size(); ++c) {
            s << names[c] << ": " << gear_text(t.gear[c]) << "  (was " << gear_text(g_gear[c]) << ")  stock:";
            const std::vector<s32> items = replaced(g_gear[c]);
            for (size_t i = 0; i < items.size(); ++i) s << (i ? ", " : " ") << item_name(items[i]);
            s << "\n";
        }
    }
    if (o.weaponStats != kWeaponsOff) {
        s << "\n== Weapon stats (power / armor / shield / speed, originally)\n";
        static const char* const owners[] = {"X", "Zero", "Spider", "Massimo", "Marino", "Cinnamon", "Axl"};
        const auto values = [](const std::array<s16, 4>& v) {
            std::string l;
            for (const s16 n : v) l += (l.empty() ? "" : " / ") + std::to_string(n);
            return l;
        };
        for (size_t i = 0; i < g_weapons.size() && i < t.weapons.size(); ++i) {
            const Weapon& w = g_weapons[i];
            for (int id = 0; id < 7; ++id)
                if (w.owner >> id & 1) s << owners[id] << ", ";
            s << item_name(0x10000 | w.id) << ": " << values(t.weapons[i]);
            if (t.weapons[i] != w.stat) s << "  (was " << values(w.stat) << ")";
            s << "\n";
        }
    }
    if (o.subWeapons != kValuesOff)
        s << "\n== Sub weapon values (originally -> in this game)\n" << numbers_text(g_subs, t.subs, 3);
    if (o.forceMetals != kValuesOff)
        s << "\n== Force Metal values (originally -> in this game; the names above are this game's)\n"
          << numbers_text(g_metals, t.metals, 2);
    return s.str();
}

// The tables as numbers (--randomizer-tables: two runs of one seed must write the same file).
std::string tables_text(const Options& o, const Tables& t) {
    std::ostringstream s;
    char b[96];
    s << "flags " << encode(o) << "\n";
    for (size_t i = 0; i < g_boxes.size(); ++i) {
        std::snprintf(b, sizeof(b), "box %08X %05X %05X", g_boxes[i].addr, static_cast<unsigned>(g_boxes[i].item),
                      static_cast<unsigned>(t.boxes[i]));
        s << b;
        if (o.chestColors == kColorsContents) s << " " << color_name(t.kinds[i]);
        s << "\n";
    }
    for (int k = 0; k < kShopKinds; ++k)
        for (int r = 0; r < kShopRows; ++r) {
            s << "shop " << k << " " << r << ":";
            for (int i = 0; i < g_shopCount[k][r]; ++i) s << " " << t.shops[k][r][i];
            s << "\n";
        }
    for (size_t i = 0; i < g_prices.size(); ++i) {
        std::snprintf(b, sizeof(b), "price %08X %u %u\n", g_prices[i].addr, g_prices[i].value, t.prices[i]);
        s << b;
    }
    for (size_t id = 0; id < t.drops.size(); ++id)
        for (int k = 0; k < 2; ++k) {
            std::snprintf(b, sizeof(b), "drop %zu %d %05X %05X\n", id, k, static_cast<unsigned>(t.dropsOrig[id][k]),
                          static_cast<unsigned>(t.drops[id][k]));
            s << b;
        }
    for (size_t i = 0; i < g_enc.size() && i < t.enc.size(); ++i) {
        std::snprintf(b, sizeof(b), "enc %d %d %u %u\n", g_enc[i].enc, g_enc[i].index, g_enc[i].rec,
                      g_enc[static_cast<size_t>(t.enc[i])].rec);
        s << b;
    }
    if (o.weaponStats != kWeaponsOff)  // (without the option the file is what it was before there was one)
        for (size_t i = 0; i < g_weapons.size() && i < t.weapons.size(); ++i) {
            const Weapon& w = g_weapons[i];
            const auto& n = t.weapons[i];
            std::snprintf(b, sizeof(b), "weapon %d %02X %d: %d %d %d %d -> %d %d %d %d\n", w.id, w.owner, w.start ? 1 : 0,
                          w.stat[0], w.stat[1], w.stat[2], w.stat[3], n[0], n[1], n[2], n[3]);
            s << b;
        }
    const auto numbers = [&](const char* kind, const std::vector<Number>& list, const std::vector<s32>& now) {
        for (size_t i = 0; i < list.size() && i < now.size(); ++i) {
            std::snprintf(b, sizeof(b), "%s %d %08X: %d -> %d\n", kind, list[i].id, list[i].at[0], list[i].value, now[i]);
            s << b;
        }
    };
    if (o.subWeapons != kValuesOff) numbers("sub", g_subs, t.subs);
    if (o.forceMetals != kValuesOff) numbers("metal", g_metals, t.metals);
    if (o.startEquipment != kStartOff)
        for (int c = 0; c < kGears; ++c) {
            s << "start " << c << ":";
            for (const Gears* gears : {static_cast<const Gears*>(&g_gear), &t.gear}) {
                const Gear& g = (*gears)[static_cast<size_t>(c)];
                s << (gears == &t.gear ? " -> " : " ") << g.weapon << " " << g.subs[0] << " " << g.subs[1];
                for (const s16 m : g.metals) s << " " << m;
            }
            s << "\n";
        }
    if (o.weaknesses != kWeaknessesOff)
        for (size_t id = 0; id < t.weak.size(); ++id) {
            const Elements &was = g_elements[id], &now = t.weak[id];
            std::snprintf(b, sizeof(b), "weak %zu: %d %d %d -> %d %d %d\n", id, was[0], was[1], was[2], now[0], now[1], now[2]);
            s << b;
        }
    if (o.bosses)
        for (int p = 0; p < story_bosses::kPlaces; ++p)
            s << "boss " << story_bosses::battle(p) << " -> " << story_bosses::battle(t.bosses[static_cast<size_t>(p)])
              << (o.bosses == kBossesSimilar
                      ? " life " + std::to_string(story_bosses::life_percent(t.bossRule, p, t.bosses[static_cast<size_t>(p)])) + "\n"
                      : "\n");
    return s.str();
}

// ---------------------------------------------------------------- saves of a playthrough

// save/randomizer/saves.txt: "<place> <FNV-1a 64 of the saved master work area> <flags>" per line,
// one per place a randomized game saved to: "quick", "auto", "card<N>" (memory card slot N) and
// "slot<N>" (the Extras page's save slots).
// A save replaces the line of its place; a save of a game that is not randomized removes it (a
// copy of a randomized save, the same bytes, keeps that save's flags). So the file holds at most a
// line per place, and a save keeps its line until its place is saved over.
struct SaveRecord {
    u64 hash = 0;
    std::string flags;
};
std::map<std::string, SaveRecord> g_saves;  // per place
bool g_savesRead = false;

fs::path saves_path() { return dir() / "saves.txt"; }

bool known_place(const std::string& p) {
    if (p == "quick" || p == "auto") return true;
    const auto numbered = [&](const char* prefix) {  // "card1", "slot10" (the Extras page's save slots)
        return p.size() > 4 && p.size() <= 6 && p.rfind(prefix, 0) == 0 &&
               std::all_of(p.begin() + 4, p.end(), [](char c) { return c >= '0' && c <= '9'; });
    };
    return numbered("card") || numbered("slot");
}

void read_saves() {
    if (g_savesRead) return;
    g_savesRead = true;
    std::ifstream f(saves_path());
    std::string line;
    while (std::getline(f, line)) {
        char place[16] = {}, flags[64] = {};
        unsigned long long hash = 0;
        if (std::sscanf(line.c_str(), "%15s %llx %63s", place, &hash, flags) != 3 || !known_place(place)) continue;
        g_saves[place] = {hash, flags};
    }
}

const SaveRecord* find_save(u64 hash) {
    for (const auto& [place, r] : g_saves)
        if (r.hash == hash) return &r;
    return nullptr;
}

// saves.txt from g_saves; false (logged) when it cannot be written.
bool write_saves() {
    std::string text;
    char b[48];
    for (const auto& [p, r] : g_saves) {
        std::snprintf(b, sizeof(b), "%s %016llX ", p.c_str(), static_cast<unsigned long long>(r.hash));
        text += b + r.flags + "\n";
    }
    std::string error;
    if (write_text(saves_path(), text, error)) return true;
    log_warn("randomizer: %s", error.c_str());
    return false;
}

// A save was written to `place`: its line is set (a randomized game), kept for a copy of a
// randomized save, or removed. Nothing is written while the file has nothing to change.
void remember(const std::string& place, const u8* master, const char* what) {
    read_saves();
    const u64 hash = fnv64(master, kMasterSize);
    std::string flags = active_flags();
    if (flags.empty())
        if (const SaveRecord* copy = find_save(hash)) flags = copy->flags;
    const auto it = g_saves.find(place);
    if (flags.empty()) {
        if (it == g_saves.end()) return;  // (the original game, and no record to forget)
        g_saves.erase(it);
    } else {
        if (it != g_saves.end() && it->second.hash == hash && it->second.flags == flags) return;
        g_saves[place] = {hash, flags};
    }
    if (!write_saves()) return;
    if (flags.empty()) log_info("randomizer: %s of the original game: its old record (%s) removed", what, place.c_str());
    else log_info("randomizer: %s of %s recorded as %s (%016llX)", what, flags.c_str(), place.c_str(),
                  static_cast<unsigned long long>(hash));
}

// ---------------------------------------------------------------- test switches

std::string g_testFlags;   // --randomizer FLAGS
size_t g_testBox = 0;  // the next frame of --test-randomizer-box

// --test-randomizer-box F[,F...]: after frame F the boxes of the area are logged with their items, and
// X stands next to the first closed one (the input script dashes into it).
void test_box() {
    const std::vector<int>& frames = host_config().testRandomizerBox;
    if (g_testBox >= frames.size() || host_frame_count() < static_cast<u32>(frames[g_testBox])) return;
    ++g_testBox;
    if (!g_read) read_originals();
    bool placed = false;
    constexpr u32 kTaskPool = 0x80481678u;  // gclib.cpp g_taskPool: [0] list head (as achievements.cpp walks it)
    constexpr u32 kTaskPoolEnd = kTaskPool + 256u * sizeof(task_st);
    const auto in_pool = [](const task_st* t) {
        const std::uintptr_t a = reinterpret_cast<std::uintptr_t>(t);
        return a >= kTaskPool && a < kTaskPoolEnd;
    };
    const task_st* const end = reinterpret_cast<const task_st*>(static_cast<std::uintptr_t>(0xFFFFFFFFu));
    task_st* t = G<task_st>(kTaskPool).next;
    for (int count = 0; count < 256 && in_pool(t) && t->next != end; ++count, t = t->next) {
        if (t->prio != 0x24260000u) continue;  // itembox (and gba_itembox, whose +150 is no box flag)
        const s16 flag = t->at<s16>(150);
        for (size_t i = 0; i < g_boxes.size(); ++i) {
            const Box& b = g_boxes[i];
            if (b.stage != g_stage || b.area != g_area || b.flag != flag) continue;
            const s32 item = t->at<s32>(220);
            log_info("randomizer: test: box %d of %s holds %s (originally %s), %s, %s", flag,
                     discord_presence::location(g_stage, g_area).c_str(), item_name(item).c_str(),
                     item_name(b.item).c_str(), color_name(t->at<s32>(40)), t->mode == 0 ? "closed" : "open");
            if (t->mode != 0 || placed) continue;
            const f32 x = t->at<f32>(60) + 700.0f, z = t->at<f32>(68);
            f32 y = 0.0f;
            if (clg_floor_check(x, z, &y, nullptr, nullptr)) {
                g_plX = x;
                g_plZ = z;
                placed = true;
                log_info("randomizer: test: X placed next to box %d", flag);
            }
        }
    }
}

// --test-encounter-group REC: every random encounter's records get the group of record REC (its number in the
// "enc" lines of --randomizer-tables), so any group can be met in any area.
void test_group() {
    const u32 rec = static_cast<u32>(host_config().testEncounterGroup);
    const auto group = std::find_if(g_enc.begin(), g_enc.end(), [&](const EncSlot& e) { return e.rec == rec; });
    if (group == g_enc.end() || !g_encData || g_encCount != g_encCountDisc) {
        log_warn("randomizer: test: no random encounter group %u", rec);
        return;
    }
    for (const EncSlot& e : g_enc) std::memcpy(g_encData + 16u * e.rec + 1, group->bytes.data() + 1, 15);
    log_info("randomizer: test: every random encounter is group %u of chapter %d: %s", rec, group->chapter,
             group_text(group->bytes).c_str());
}

// --test-randomizer-shop F[:KIND]: after frame F a shop of KIND opens over the field as a shop
// keeper's script opens it (make_shop; its stock is the chapter's row), and its stock is logged.
void test_shop() {
    const HostConfig& c = host_config();
    static bool done = false;
    if (done || c.testRandomizerShop < 0 || host_frame_count() < static_cast<u32>(c.testRandomizerShop)) return;
    done = true;
    constexpr u32 kTaskPool = 0x80481678u;
    task_st* t = G<task_st>(kTaskPool).next;
    for (int n = 0; n < 256 && t && t->prio != 0x24000000u; ++n) t = t->next;  // gamemain
    if (!t || t->prio != 0x24000000u) {
        log_warn("randomizer: test: no game running for the shop");
        return;
    }
    const int k = c.testRandomizerShopKind, row = g_scenario - 2;
    std::string stock;
    for (int s = 0; row >= 0 && row < kShopRows && s < 16 && mem<s32>(kShopTables[k] + 64u * row + 4u * s) >= 0; ++s) {
        const s32 id = mem<s32>(kShopTables[k] + 64u * row + 4u * s);
        const auto p = std::find_if(g_prices.begin(), g_prices.end(),
                                    [&](const auto& x) { return x.category == kShopCategory[k] && x.id == id; });
        u32 price = p == g_prices.end() ? 0u : static_cast<u32>(mem<u32>(p->addr));
        if (p == g_prices.end() && k == 1)  // (a weapon without a price of its own: solo_shop.h gives it one)
            price = mem<u32>(kWeaponTable + kWeaponSize * static_cast<u32>(id) + 12);
        stock += (s ? ", " : "") + item_name(kShopCategory[k] << 16 | id) + " " + std::to_string(price);
    }
    // make_shop's kind (shop task +63): 0 items, 1 the weapon shop (weapons, its second list the sub
    // weapons), 2 Force Metals, 3 the combined shop with trade-in
    static constexpr s16 kMakeShopKind[kShopKinds] = {0, 1, 1, 2};
    log_info("randomizer: test: %s of chapter %d opens (make_shop kind %d): %s", kShopNames[k], g_scenario,
             kMakeShopKind[k], stock.c_str());
    make_shop(t, kMakeShopKind[k], 0);
}

}  // namespace

// ---------------------------------------------------------------- options

Options preset(Preset p, u32 seed) {
    Options o;
    o.seed = seed;
    switch (p) {
    case Preset::Light:
        o.shops = false;
        o.prices = 0;
        o.drops = false;
        o.encounters = 0;
        break;
    case Preset::Standard: break;
    case Preset::Chaos:
        o.chestsByChapter = false;
        o.prices = 3;
        o.encounters = 2;
        break;
    }
    return o;
}

s32 color_of(s32 item) {
    const int cat = category(item);
    if (cat == 1 || cat == 2 || cat == 3) return 1;  // weapons, Force Metals, sub weapons
    if (cat == 4 && (item & 0xFFFF) == 11) return 2;  // Tank Parts
    if (cat == 4 && (item & 0xFFFF) <= 5) return 4;   // Tank Energy
    return 0;                                         // items, Figure Tokens, Force Metal Energy, zenny
}

int preset_of(const Options& o) {
    for (int p = 0; p < kPresetCount; ++p)
        if (preset(static_cast<Preset>(p), o.seed) == o) return p;
    return -1;
}

u32 option_bits(const Options& o) {
    return (o.chests ? 1u : 0u) | (o.chestsByChapter ? 2u : 0u) | (o.shops ? 4u : 0u) |
           static_cast<u32>(std::clamp(o.prices, 0, 3)) << 3 | (o.drops ? 32u : 0u) |
           static_cast<u32>(std::clamp(o.encounters, 0, kEncountersCount - 1)) << 6 |
           static_cast<u32>(std::clamp(o.weaponStats, 0, kWeaponStatsCount - 1)) << 8 |
           static_cast<u32>(std::clamp(o.subWeapons, 0, kValueRangeCount - 1)) << 10 |
           static_cast<u32>(std::clamp(o.forceMetals, 0, kValueRangeCount - 1)) << 12 |
           (o.chestColors == kColorsOwn ? kChestColorsBit : o.chestColors == kColorsContents ? 1u << kChestColorsHigh : 0u) |
           static_cast<u32>(std::clamp(o.startEquipment, 0, kStartEquipmentCount - 1)) << 15 |
           static_cast<u32>(std::clamp(o.weaknesses, 0, kWeaknessesCount - 1)) << 17 | static_cast<u32>(std::clamp(o.bosses, 0, kBossesCount - 1)) << kBossesShift;
}

bool options_of(u32 bits, u32 seed, Options& out) {
    if ((bits & ~kOptionBits) || (bits >> 10 & 3) >= kValueRangeCount || (bits >> 12 & 3) >= kValueRangeCount ||
        (bits >> 15 & 3) >= kStartEquipmentCount || (bits >> 17 & 3) >= kWeaknessesCount ||
        (bits >> kBossesShift & 3) >= kBossesCount || ((bits & kChestColorsBit) && (bits >> kChestColorsHigh & 1)))
        return false;
    Options o;
    o.seed = seed;
    o.chests = bits & 1;
    o.chestsByChapter = (bits & 2) != 0;
    o.shops = (bits & 4) != 0;
    o.prices = static_cast<int>(bits >> 3 & 3);
    o.drops = (bits & 32) != 0;
    o.encounters = static_cast<int>(bits >> 6 & 3);
    o.weaponStats = static_cast<int>(bits >> 8 & 3);
    o.subWeapons = static_cast<int>(bits >> 10 & 3);
    o.forceMetals = static_cast<int>(bits >> 12 & 3);
    o.chestColors = (bits & kChestColorsBit) ? kColorsOwn : (bits >> kChestColorsHigh & 1) ? kColorsContents : kColorsPlaces;
    o.startEquipment = static_cast<int>(bits >> 15 & 3);
    o.weaknesses = static_cast<int>(bits >> 17 & 3);
    o.bosses = static_cast<int>(bits >> kBossesShift & 3);
    out = o;
    return true;
}

namespace {
u32 check_of(u64 payload) { return static_cast<u32>(fnv64(reinterpret_cast<const u8*>(&payload), 8) % 32); }
// That character does not see the three highest bits of every payload byte, among them the box colors, the
// starting equipment, the weaknesses, the story bosses and the encounters: one mistyped character could switch them on. So a
// code with an option 0.3.0 does not know (bit 14 or higher, encounters by strength) has a second check in its first character,
// which is 0 in every other code: 1..31, a weighted sum of the 11 characters after it. A single wrong character
// never makes a code with a new option out of one without, or the other way round, and the first check still
// holds, so older versions say "newer version". Codes of the older options stay as they were.
u64 sealed(u64 payload) {
    payload &= (1ull << kSecondCheckShift) - 1;
    const u32 bits = static_cast<u32>(payload >> 32);
    if (bits < kChestColorsBit && (bits >> 6 & 3) != kEncountersLevel) return payload;
    u32 sum = 0;
    for (u32 i = 0; i < 11; ++i) sum += (i + 1) * static_cast<u32>(payload >> 5 * i & 31);
    return payload | static_cast<u64>(1 + sum % 31) << kSecondCheckShift;
}
std::string code_of(u64 payload) {
    payload = sealed(payload);
    char c[kCodeChars];
    for (int i = 0; i < 12; ++i) c[i] = kAlphabet[(payload >> (55 - 5 * i)) & 31];
    c[12] = kAlphabet[check_of(payload)];
    std::string s = kPrefix;
    for (int i = 0; i < kCodeChars; ++i) {
        if (i % 5 == 0) s += '-';
        s += c[i];
    }
    return s;
}
}  // namespace

std::string encode(const Options& o) { return code_of(static_cast<u64>(option_bits(o)) << 32 | o.seed); }

bool decode(const std::string& text, Options& out, std::string& error) {
    std::string s;
    for (const char ch : text) {
        const char u = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
        if (u == ' ' || u == '-' || u == '_' || u == '\t' || u == '\r' || u == '\n') continue;
        s += u;
    }
    if (s.empty()) {
        out = preset(Preset::Standard, 0);
        return true;
    }
    if (s.size() > 6 && s.rfind("MMXCMR", 0) == 0 && (s[6] == 'I' || s[6] == 'L')) s[6] = '1';  // (as in the rest)
    if (s.rfind("MMXCMR", 0) != 0) {
        error = "Not a code (a run's starts with MMXCMRUN1, a randomizer's with MMXCMR1).";
        return false;
    }
    if (s.rfind(kPrefix, 0) != 0) {
        error = s.size() > 6 && s[6] >= '0' && s[6] <= '9' ? "This code was made by another version of the randomizer."
                                                           : "The code is mistyped (it starts with neither MMXCMR1 nor MMXCMRUN1).";
        return false;
    }
    s.erase(0, std::strlen(kPrefix));
    if (s.size() != kCodeChars) {
        error = s.size() < kCodeChars ? "The code is too short." : "The code is too long.";
        return false;
    }
    u64 payload = 0;
    u32 check = 0;
    for (int i = 0; i < kCodeChars; ++i) {
        char ch = s[static_cast<size_t>(i)];
        if (ch == 'O') ch = '0';
        if (ch == 'I' || ch == 'L') ch = '1';
        const char* at = std::strchr(kAlphabet, ch);
        if (!at || !ch) {
            error = std::string("The code holds a character that cannot be in it: ") + s[static_cast<size_t>(i)];
            return false;
        }
        const u32 v = static_cast<u32>(at - kAlphabet);
        if (i < 12) payload |= static_cast<u64>(v) << (55 - 5 * i);
        else check = v;
    }
    if (check != check_of(payload) || payload != sealed(payload)) {
        error = "The code is mistyped (its check character does not match).";
        return false;
    }
    const u32 bits = static_cast<u32>(payload >> 32) & ((1u << (kSecondCheckShift - 32)) - 1);
    if (options_of(bits, static_cast<u32>(payload), out)) return true;
    error = "This code uses options of a newer version of the randomizer.";
    return false;
}

u32 seed_from_text(const std::string& text) {
    std::string s;
    for (const char c : text)
        if (c != ' ' && c != '\t') s += c;
    if (s.empty()) return 0;
    if (s.size() <= 10 && std::all_of(s.begin(), s.end(), [](char c) { return c >= '0' && c <= '9'; })) {
        const unsigned long long n = std::stoull(s);
        if (n >= 1 && n <= 0xFFFFFFFFull) return static_cast<u32>(n);
    }
    u32 h = 2166136261u;
    for (const char c : text) h = (h ^ static_cast<u8>(c)) * 16777619u;
    return h ? h : 1;
}

Options options_from_settings() {
    const HostConfig& c = host_config();
    Options o;
    o.seed = seed_from_text(c.randomizerSeed);
    o.chests = c.randomizerChests != 0;
    o.chestsByChapter = c.randomizerChests != 2;
    o.shops = c.randomizerShops;
    o.prices = 0;
    for (int i = 0; i < kPriceCount; ++i)
        if (kPriceVariance[i] == c.randomizerPrices) o.prices = i;
    o.drops = c.randomizerDrops;
    o.encounters = std::clamp(c.randomizerEncounters, 0, kEncountersCount - 1);
    o.weaponStats = std::clamp(c.randomizerWeapons, 0, kWeaponStatsCount - 1);
    o.subWeapons = std::clamp(c.randomizerSubWeapons, 0, kValueRangeCount - 1);
    o.forceMetals = std::clamp(c.randomizerForceMetals, 0, kValueRangeCount - 1);
    o.chestColors = std::clamp(c.randomizerChestColors, 0, kChestColorsCount - 1);
    o.startEquipment = std::clamp(c.randomizerStartEquipment, 0, kStartEquipmentCount - 1);
    o.weaknesses = std::clamp(c.randomizerWeaknesses, 0, kWeaknessesCount - 1);
    o.bosses = std::clamp(c.randomizerBosses, 0, kBossesCount - 1);
    return o;
}

void options_to_settings(const Options& o, bool testOnly) {
    const auto put = [testOnly](const char* key, const std::string& v) {
        if (testOnly) settings::apply(key, v);
        else settings::set(key, v);
    };
    put("randomizer_seed", o.seed ? std::to_string(o.seed) : std::string());
    put("randomizer_chests", !o.chests ? "off" : o.chestsByChapter ? "chapter" : "anywhere");
    put("randomizer_shops", o.shops ? "1" : "0");
    put("randomizer_prices", std::to_string(kPriceVariance[std::clamp(o.prices, 0, kPriceCount - 1)]));
    put("randomizer_drops", o.drops ? "1" : "0");
    static const char* const enc[kEncountersCount] = {"off", "chapter", "wide", "level"};
    put("randomizer_encounters", enc[std::clamp(o.encounters, 0, kEncountersCount - 1)]);
    static const char* const weapons[kWeaponStatsCount] = {"off", "shuffle", "25", "50"};
    put("randomizer_weapon_stats", weapons[std::clamp(o.weaponStats, 0, kWeaponStatsCount - 1)]);
    static const char* const ranges[kValueRangeCount] = {"off", "25", "50"};
    put("randomizer_sub_weapons", ranges[std::clamp(o.subWeapons, 0, kValueRangeCount - 1)]);
    put("randomizer_force_metals", ranges[std::clamp(o.forceMetals, 0, kValueRangeCount - 1)]);
    put("randomizer_chest_colors", std::to_string(std::clamp(o.chestColors, 0, kChestColorsCount - 1)));
    static const char* const starts[kStartEquipmentCount] = {"off", "similar", "any"};
    put("randomizer_start_equipment", starts[std::clamp(o.startEquipment, 0, kStartEquipmentCount - 1)]);
    static const char* const weak[kWeaknessesCount] = {"off", "elements", "similar"};
    put("randomizer_weaknesses", weak[std::clamp(o.weaknesses, 0, kWeaknessesCount - 1)]);
    static const char* const bosses[kBossesCount] = {"off", "shuffled", "similar"};
    put("randomizer_bosses", bosses[std::clamp(o.bosses, 0, kBossesCount - 1)]);
}

// ---------------------------------------------------------------- hooks

namespace {
// --test-randomizer-codes: encode and decode round trips and the errors a mistyped code gives.
void test_codes() {
    int failed = 0, cases = 0;
    const auto expect = [&](bool ok, const char* what) {
        ++cases;
        if (!ok) {
            ++failed;
            log_warn("randomizer: test: codes: %s failed", what);
        }
    };
    Rng r(1);
    std::array<int, 2> caught{}, typos{};  // without and with an option newer than 0.3.0
    for (int i = 0; i < 500; ++i) {
        Options o;
        o.seed = static_cast<u32>(r.next());
        if (i == 0) o.seed = 0;
        if (i == 1) o.seed = 0xFFFFFFFFu;
        o.chests = r.below(2);
        o.chestsByChapter = r.below(2);
        o.shops = r.below(2);
        o.prices = static_cast<int>(r.below(4));
        o.drops = r.below(2);
        o.encounters = static_cast<int>(r.below(kEncountersCount));
        o.weaponStats = static_cast<int>(r.below(kWeaponStatsCount));
        o.subWeapons = static_cast<int>(r.below(kValueRangeCount));
        o.forceMetals = static_cast<int>(r.below(kValueRangeCount));
        o.chestColors = static_cast<int>(r.below(kChestColorsCount));
        o.startEquipment = static_cast<int>(r.below(kStartEquipmentCount));
        o.weaknesses = static_cast<int>(r.below(kWeaknessesCount));
        o.bosses = static_cast<int>(r.below(kBossesCount));
        const std::string code = encode(o);
        Options back;
        std::string error;
        expect(code.size() == 8 + 13 + 2 && decode(code, back, error) && back == o, "round trip");
        std::string loose;  // lower case, spaces instead of dashes, O / I / L for 0 / 1
        for (size_t k = 0; k < code.size(); ++k) {
            char d = static_cast<char>(std::tolower(static_cast<unsigned char>(code[k])));
            if (d == '-') d = ' ';
            if (d == '0' && k > 7) d = 'o';
            if (d == '1') d = i % 2 ? 'l' : 'i';
            loose += d;
        }
        expect(decode(loose, back, error) && back == o, "lower case, spaces, O, I and L");
        if (i % 5) continue;
        // every wrong character at each of the 13 places (one that still decodes gives other tables)
        const auto newer = [](const Options& x) {
            return x.chestColors || x.startEquipment || x.weaknesses || x.bosses || x.encounters == kEncountersLevel;
        };
        for (size_t at = 8; at < code.size(); ++at) {
            if (code[at] == '-') continue;
            std::string typo = code;
            for (const char* a = kAlphabet; *a; ++a) {
                if (*a == code[at]) continue;
                typo[at] = *a;
                const bool ok = decode(typo, back, error);
                ++typos[newer(o)];
                caught[newer(o)] += !ok;
                if (ok && newer(back) != newer(o)) expect(false, "a wrong character switches no newer option");
            }
        }
    }
    expect(caught[0] * 100 >= typos[0] * 90, "a changed character is caught");
    expect(caught[1] == typos[1], "a changed character of a code with a newer option is caught");
    Options o;
    std::string error;
    expect(decode("", o, error) && o == preset(Preset::Standard, 0), "empty text");
    expect(!decode("MMXCMR2-00000-00000-000", o, error), "another version");
    expect(!decode("HELLO", o, error), "not a code");
    expect(!decode("MMXCMR1-00000-00000", o, error), "too short");
    expect(!decode("MMXCMR1-00000-00000-0000", o, error), "too long");
    expect(!decode("MMXCMR1-00000-00000-00U", o, error), "a character outside the alphabet");
    // codes of 0.1.0, 0.2.0 and 0.3.0, character for character
    expect(encode(preset(Preset::Standard, 12345)) == "MMXCMR1-0000D-W000C-1SK", "the code of Standard");
    {
        Options old = preset(Preset::Standard, 12345);
        old.weaponStats = kWeapons25;
        expect(encode(old) == "MMXCMR1-0002D-W000C-1S9", "a code with weapon stats");
        old.weaponStats = kWeaponsOff;
        old.subWeapons = kValues50;
        old.forceMetals = kValues25;
        expect(decode(encode(old), o, error) && o == old && preset_of(o) < 0, "sub weapon and Force Metal values");
        expect(encode(old) == "MMXCMR1-000RD-W000C-1SB", "a code with sub weapon and Force Metal values");
        old = preset(Preset::Standard, 12345);
        old.chestColors = kColorsOwn;
        expect(decode(encode(old), o, error) && o == old && preset_of(o) < 0, "the colors of the boxes");
        expect(encode(old) == "MMXCMR1-C020D-W000C-1S5", "a code with a second check");
        old.chestColors = kColorsContents;
        expect(decode(encode(old), o, error) && o == old && preset_of(o) < 0, "the colors of the contents");
        expect(option_bits(old) == (option_bits(preset(Preset::Standard, 0)) | 0x200000u), "the bit of the colors of the contents");
        old.chestColors = kColorsOwn;
        old.encounters = kEncountersLevel;
        expect(decode(encode(old), o, error) && o == old && preset_of(o) < 0, "encounters of the same strength");
        old = preset(Preset::Standard, 12345);
        old.startEquipment = kStartAny;
        expect(decode(encode(old), o, error) && o == old && preset_of(o) < 0, "starting equipment");
        old = preset(Preset::Standard, 12345);
        old.weaknesses = kWeaknessesSimilar;
        expect(decode(encode(old), o, error) && o == old && preset_of(o) < 0, "weaknesses");
        old = preset(Preset::Standard, 12345);
        old.bosses = kBossesShuffled;
        expect(decode(encode(old), o, error) && o == old && preset_of(o) < 0, "story bosses");
        expect(encode(old) == "MMXCMR1-E200D-W000C-1SA", "a code of 0.5.0 with story bosses");
        old.bosses = kBossesSimilar;
        expect(decode(encode(old), o, error) && o == old && preset_of(o) < 0, "story bosses of similar difficulty");
    }
    {  // an option bit or value this version does not know
        for (const u32 bits : {kOptionBits + 1, 0xC00u, 0x3000u, 0x18000u, 0x60000u, 3u << kBossesShift,
                               kChestColorsBit | 1u << kChestColorsHigh}) {  // (the next bit; the fourth value of an option)
            const std::string code = code_of(static_cast<u64>(bits) << 32 | 7u);
            expect(!decode(code, o, error) && error.find("newer") != std::string::npos, "newer options");
        }
    }
    expect(seed_from_text("12345") == 12345u && seed_from_text(" 4294967295 ") == 4294967295u, "number seeds");
    expect(seed_from_text("") == 0 && seed_from_text("Mega Man") != 0 && seed_from_text("0") != 0, "text seeds");
    for (int p = 0; p < kPresetCount; ++p) expect(preset_of(preset(static_cast<Preset>(p), 99)) == p, "presets");
    log_info("randomizer: test: codes: %d of %d checks passed (%d of %d typos caught, with a newer option %d of %d); "
             "e.g. %s", cases - failed, cases, caught[0], typos[0], caught[1], typos[1],
             encode(preset(Preset::Standard, 12345)).c_str());
}

// --test-randomizer-codes, part 2: the shops of 200 seeds (Standard). For every kind of shop: each row
// keeps its length and holds no repeat and nothing its table does not sell; the rows together sell
// every id of the table; each id stands within one chapter of the rows that sold it (the cures
// aside); every item row that had Cure One or Cure All keeps one, and both are sold.
void test_shops() {
    int checks = 0, failed = 0;
    std::string firstFail;
    for (u32 seed = 1; seed <= 200; ++seed) {
        const Tables t = generate(preset(Preset::Standard, seed));
        for (int k = 0; k < kShopKinds; ++k) {
            std::map<s32, std::pair<int, int>> span;
            for (int row = 0; row < kShopRows; ++row)
                for (int s = 0; s < g_shopCount[k][row]; ++s)
                    span.try_emplace(g_shopOrig[k][row][s], row, row).first->second.second = row;
            std::set<s32> sold;
            std::string why;
            for (int row = 0; row < kShopRows; ++row) {
                const int len = g_shopCount[k][row];
                std::vector<s32> ids(t.shops[k][row], t.shops[k][row] + len);
                if (len < kShopSlots && t.shops[k][row][len] != -1) why = "a row longer than before";
                std::sort(ids.begin(), ids.end());
                if (std::adjacent_find(ids.begin(), ids.end()) != ids.end()) why = "a repeat in a row";
                bool cure = false, hadCure = false;
                for (int s = 0; s < len; ++s)
                    hadCure |= k == 0 && (g_shopOrig[k][row][s] == kCureOne || g_shopOrig[k][row][s] == kCureAll);
                for (const s32 id : ids) {
                    const auto it = span.find(id);
                    const bool isCure = k == 0 && (id == kCureOne || id == kCureAll);
                    cure |= isCure;
                    if (it == span.end()) why = "an id the table does not sell";
                    else if (!isCure && (row < it->second.first - 1 || row > it->second.second + 1))
                        why = "an id more than a chapter away from the rows that sold it";
                    sold.insert(id);
                }
                if (hadCure && !cure) why = "an item row without Cure One or Cure All";
            }
            const auto nowhere = std::count_if(span.begin(), span.end(), [&](const auto& e) { return !sold.count(e.first); });
            if (nowhere) why = std::to_string(nowhere) + " ids sold nowhere";
            if (k == 0 && (!sold.count(kCureOne) || !sold.count(kCureAll))) why = "Cure One or Cure All sold nowhere";
            ++checks;
            if (!why.empty()) {
                ++failed;
                if (firstFail.empty()) firstFail = "seed " + std::to_string(seed) + ", " + kShopNames[k] + ": " + why;
            }
        }
    }
    if (failed) log_warn("randomizer: test: shops: %d of %d failed, first: %s", failed, checks, firstFail.c_str());
    else log_info("randomizer: test: shops: %d of %d checks passed (200 seeds x 4 kinds of shop: every id sold again, "
                  "within one chapter of its rows, no repeats, the cures kept)", checks, checks);
}

// --test-randomizer-codes, part 3: the weapon stats of 200 seeds per option. Shuffled: every
// character's weapons hold the same sets of values as before, each with a power between half and twice its
// own, and the weapons left out of it (the starting weapons, the one without power, the Red Lotus Saber)
// theirs; +-N percent: every value within its range (and the rounding), a power of at least 1, the
// starting weapons within 10 percent. The option changes no other table.
void test_weapons() {
    int checks = 0, failed = 0;
    std::string firstFail;
    for (const int option : {kWeaponsShuffled, kWeapons25, kWeapons50})
        for (u32 seed = 1; seed <= 200; ++seed) {
            Options o = preset(Preset::Standard, seed);
            const Tables before = generate(o);
            o.weaponStats = option;
            const Tables t = generate(o);
            std::string why;
            if (t.boxes != before.boxes || std::memcmp(t.shops, before.shops, sizeof(t.shops)) != 0 ||
                t.prices != before.prices || t.drops != before.drops || t.enc != before.enc)
                why = "another table changed";
            std::map<u16, std::multiset<std::array<s16, 4>>> was, now;
            for (size_t i = 0; i < g_weapons.size(); ++i) {
                const Weapon& w = g_weapons[i];
                const auto& n = t.weapons[i];
                if (before.weapons[i] != w.stat) why = "changed without the option";
                was[w.owner].insert(w.stat);
                now[w.owner].insert(n);
                if (option == kWeaponsShuffled) {
                    if ((w.start || w.stat[0] <= 0 || w.id == kRedLotusSaber) && n != w.stat)
                        why = "a weapon changed that keeps its values";
                    if (n[0] * 2 < w.stat[0] || n[0] > w.stat[0] * 2) why = "a power out of its range";
                } else {
                    const int most = w.start ? kStartWeaponVariance : weapon_variance(option);
                    for (size_t k = 0; k < 4; ++k)
                        if (std::abs(n[k] - w.stat[k]) * 100 > std::abs(w.stat[k]) * most + 50) why = "a value out of its range";
                    if (w.stat[0] > 0 && n[0] < 1) why = "a weapon without power";
                }
            }
            if (option == kWeaponsShuffled && was != now) why = "values lost in the shuffle";
            ++checks;
            if (!why.empty()) {
                ++failed;
                if (firstFail.empty()) firstFail = "option " + std::to_string(option) + ", seed " + std::to_string(seed) + ": " + why;
            }
        }
    if (failed) log_warn("randomizer: test: weapon stats: %d of %d failed, first: %s", failed, checks, firstFail.c_str());
    else log_info("randomizer: test: weapon stats: %d of %d checks passed (200 seeds x shuffle, +-25 %%, +-50 %%)", checks,
                  checks);
}

// --test-randomizer-codes, part 4: the sub weapon and Force Metal values of 200 seeds per range, both options on.
// Every number within its range (the starting equipment: 10 percent, its Erosion never above its own) and its
// limits, the same number in every field it stands in, the Force Metals named by theirs in order and with no
// more digits than before; no other table changes, and neither option changes the other's. Written into
// main.dol's tables nothing but those numbers changes, the names say them in the three languages, and
// the originals come back byte for byte.
void test_values() {
    int checks = 0, failed = 0;
    std::string firstFail;
    const auto bytes = [](u32 base, u32 size) { return std::vector<u8>(&G<u8>(base), &G<u8>(base) + size); };
    const u32 subBytes = kSubSize * 57u, metalBytes = kMetalSize * static_cast<u32>(kMetalCount + 1);
    const std::vector<u8> subs = bytes(kSubTable, subBytes), metals = bytes(kMetalTable, metalBytes);
    const Starts starts = starts_of(g_gear);
    const auto in_range = [&](const Number& n, s32 now, int variance) -> const char* {
        const bool start = (n.at[0] < kSubTable ? starts.metals : starts.subs).count(n.id) != 0;
        const int most = start ? std::min(variance, kStartWeaponVariance) : variance;
        const int own = std::abs(n.value), v = std::abs(now);
        if ((n.value < 0) != (now < 0) || v < 1 || v > n.most || v % n.step) return "a number out of its limits";
        if (n.erosion && start && v > own) return "a starting Force Metal erodes more";
        // (no tolerance for the rounding; a divisor: own / v is the damage)
        if (n.divides) {
            if (own * 100 > v * (100 + most) || own * 100 < v * (100 - most)) return "a damage out of its range";
        } else if (std::abs(v - own) * 100 > own * most) {
            return "a number out of its range";
        }
        return nullptr;
    };
    std::array<std::set<s32>, 2> seen;  // (the numbers do vary)
    for (const int option : {kValues25, kValues50})
        for (u32 seed = 1; seed <= 200; ++seed) {
            Options o = preset(seed % 2 ? Preset::Standard : Preset::Chaos, seed);
            o.weaponStats = static_cast<int>(seed % kWeaponStatsCount);
            const Tables before = generate(o);
            o.subWeapons = option;
            const Tables onlySubs = generate(o);
            o.forceMetals = option;
            const Tables t = generate(o);
            std::string why;
            if (t.boxes != before.boxes || std::memcmp(t.shops, before.shops, sizeof(t.shops)) != 0 ||
                t.prices != before.prices || t.drops != before.drops || t.enc != before.enc || t.weapons != before.weapons)
                why = "another table changed";
            if (onlySubs.metals != before.metals || onlySubs.subs != t.subs) why = "an option changes the other's table";
            const int variance = value_variance(option);
            const auto check = [&](const std::vector<Number>& list, const std::vector<s32>& now, const std::vector<s32>& off) {
                std::map<int, s32> last;
                for (size_t i = 0; i < list.size(); ++i) {
                    if (off[i] != list[i].value) why = "changed without the option";
                    if (const char* w = in_range(list[i], now[i], variance)) why = std::string(w) + " (id " + std::to_string(list[i].id) + ")";
                    if (list[i].family < 0) continue;
                    if (std::to_string(now[i]).size() > std::to_string(list[i].value).size()) why = "a name with more digits";
                    const auto [it, first] = last.try_emplace(list[i].family, now[i]);
                    if (!first && now[i] <= it->second) why = "Force Metals of a family out of order";
                    it->second = now[i];
                }
            };
            check(g_subs, t.subs, before.subs);
            check(g_metals, t.metals, before.metals);
            seen[0].insert(t.subs[1]);
            seen[1].insert(t.metals[1]);
            // the memory: the numbers, nothing else, and back
            activate(o);
            for (const auto& [list, now] : {std::pair{&g_subs, &t.subs}, std::pair{&g_metals, &t.metals}})
                for (size_t i = 0; i < list->size(); ++i)
                    for (const u32 a : (*list)[i].at)
                        if (((*list)[i].wide ? mem<s32>(a) : static_cast<s32>(mem<s16>(a))) != (*now)[i]) why = "a number not written";
            for (int lang = 0; lang < 3; ++lang)
                for (size_t i = 0; i < g_metals.size(); ++i) {
                    if (g_metals[i].family < 0) continue;
                    const std::string name = game_text::entry(lang, kMetalDicName, g_metals[i].id), number = std::to_string(t.metals[i]);
                    if (name.size() <= number.size() || name.compare(name.size() - number.size(), number.size(), number) != 0 ||
                        std::isdigit(static_cast<unsigned char>(name[name.size() - number.size() - 1])))
                        why = "the name \"" + name + "\" does not say " + number;
                }
            for (const auto& list : {&g_subs, &g_metals})  // (the prices of those tables are another option's)
                for (const Number& n : *list) store(n, n.value);
            for (size_t i = 0; i < g_prices.size(); ++i) mem<u32>(g_prices[i].addr) = g_prices[i].value;
            if (bytes(kSubTable, subBytes) != subs || bytes(kMetalTable, metalBytes) != metals) why = "something else changed in memory";
            activate(o);
            deactivate();
            if (bytes(kSubTable, subBytes) != subs || bytes(kMetalTable, metalBytes) != metals) why = "the originals are not back";
            for (int lang = 0; lang < 3; ++lang)
                for (const Number& n : g_metals)
                    if (n.family >= 0 && game_text::entry(lang, kMetalDicName, n.id) != game_text::original(lang, kMetalDicName, n.id))
                        why = "a name is not back";
            ++checks;
            if (!why.empty()) {
                ++failed;
                if (firstFail.empty()) firstFail = "option " + std::to_string(option) + ", seed " + std::to_string(seed) + ": " + why;
            }
        }
    if (seen[0].size() < 3 || seen[1].size() < 3) ++failed, firstFail += " the numbers do not vary";
    if (failed) log_warn("randomizer: test: sub weapon and Force Metal values: %d of %d failed, first: %s", failed, checks, firstFail.c_str());
    else log_info("randomizer: test: sub weapon and Force Metal values: %d of %d checks passed (200 seeds x +-25 %%, +-50 %%; "
                  "%zu and %zu numbers)", checks, checks, g_subs.size(), g_metals.size());
}

// --test-randomizer-codes, part 5: the treasure boxes with their colors kept, 200 seeds each within the chapter
// and anywhere. Every color holds exactly what it held, so every item is in one box as before; within the
// chapter every item can be matched to a box of its color at most one chapter away that held it; the colors
// change no other table, and a seed's boxes are not the ones it has without them.
void test_colors() {
    int checks = 0, failed = 0, same = 0, recolored = 0;
    std::string firstFail;
    std::map<s32, s32> kindOf;  // item -> the color of the boxes that hold it originally (never two)
    for (const Box& b : g_boxes)
        if (kindOf.emplace(b.item, b.kind).first->second != b.kind) ++failed, firstFail += " a thing in boxes of two colors";
    for (const bool byChapter : {true, false})
        for (u32 seed = 1; seed <= 200; ++seed) {
            Options o = preset(Preset::Standard, seed);
            o.chestsByChapter = byChapter;
            const Tables before = generate(o);
            o.chestColors = kColorsContents;
            const Tables colored = generate(o);
            o.chestColors = kColorsOwn;
            const Tables t = generate(o);
            std::string why;
            if (std::memcmp(t.shops, before.shops, sizeof(t.shops)) != 0 || t.prices != before.prices ||
                t.drops != before.drops || t.enc != before.enc || t.weapons != before.weapons || t.subs != before.subs ||
                t.metals != before.metals)
                why = "another table changed";
            std::map<s32, std::multiset<s32>> was, now;
            for (size_t i = 0; i < g_boxes.size(); ++i) {
                was[g_boxes[i].kind].insert(g_boxes[i].item);
                now[g_boxes[i].kind].insert(t.boxes[i]);
            }
            if (was != now) why = "a color with other contents";
            // the color of the contents: the same boxes as without the option, each in the color its contents have in
            // the original game, written into the box's record and out of it again
            if (colored.boxes != before.boxes || std::memcmp(colored.shops, before.shops, sizeof(t.shops)) != 0 ||
                colored.prices != before.prices || colored.drops != before.drops || colored.enc != before.enc)
                why = "the color of the contents changes a table";
            o.chestColors = kColorsContents;
            activate(o);
            for (size_t i = 0; i < g_boxes.size(); ++i) {
                const s32 kind = mem<s32>(g_boxes[i].addr);
                if (mem<s32>(g_boxes[i].addr + 12) != before.boxes[i] || kind != kindOf[before.boxes[i]]) why = "a box in the wrong color";
                recolored += kind != g_boxes[i].kind;
                if (before.kinds[i] != g_boxes[i].kind || t.kinds[i] != g_boxes[i].kind) why = "a color changed without the option";
            }
            if (seed % 2) deactivate();  // (or the other options right away)
            else activate(preset(Preset::Standard, seed));
            for (const Box& b : g_boxes)
                if (mem<s32>(b.addr) != b.kind || (seed % 2 && mem<s32>(b.addr + 12) != b.item)) why = "an original color is not back";
            // per color and item: the chapters that held it and those that hold it now, in order, in pairs (the
            // pairing in order is one within a chapter whenever there is one)
            std::map<std::pair<s32, s32>, std::array<std::vector<int>, 2>> places;
            for (size_t i = 0; i < g_boxes.size(); ++i) {
                places[{g_boxes[i].kind, g_boxes[i].item}][0].push_back(g_boxes[i].chapter);
                places[{g_boxes[i].kind, t.boxes[i]}][1].push_back(g_boxes[i].chapter);
            }
            for (auto& [what, chapters] : places) {
                for (auto& c : chapters) std::sort(c.begin(), c.end());
                for (size_t k = 0; byChapter && k < chapters[0].size() && k < chapters[1].size(); ++k)
                    if (std::abs(chapters[0][k] - chapters[1][k]) > 1) why = "an item more than a chapter away";
            }
            if (t.boxes == before.boxes) ++same;
            ++checks;
            if (!why.empty()) {
                ++failed;
                if (firstFail.empty())
                    firstFail = std::string(byChapter ? "chapter" : "anywhere") + ", seed " + std::to_string(seed) + ": " + why;
            }
        }
    deactivate();
    if (same || !recolored) ++failed, firstFail += " the option changes nothing";
    if (failed) log_warn("randomizer: test: box colors: %d of %d failed, first: %s", failed, checks, firstFail.c_str());
    else log_info("randomizer: test: box colors: %d of %d checks passed (200 seeds x within the chapter, anywhere: every "
                  "color holds what it held; in the colour of the contents: the boxes as without it, %d of %zu in another "
                  "colour on average, the originals back)", checks, checks, recolored / 400, g_boxes.size());
}

// --test-randomizer-codes, part 6: the encounter groups of 200 seeds per option. Every group is in the game once,
// each place's own group and the one it got keep the option's limits, no other table changes with the option; the
// groups by strength bring other chapters' groups into every chapter. Told per chapter for the groups by strength:
// the kinds of groups and enemies (a game's average), the strongest level and hardest hitter, against the original.
void test_encounters() {
    int checks = 0, failed = 0;
    std::string firstFail;
    const auto group_of = [](const EncSlot& e) {  // its enemies, whatever their order
        std::multiset<int> ids;
        for (int k = 0; k < 4; ++k)
            if (const int id = static_cast<s16>(e.bytes[4 + 2 * k] << 8 | e.bytes[5 + 2 * k]); id >= 0) ids.insert(id);
        return ids;
    };
    struct Sum {
        double groups = 0, kinds = 0, elsewhere = 0;
        int level = 0, power = 0, places = 0;
    };
    std::array<std::array<Sum, 11>, 2> sums;  // the original, the groups by strength
    std::vector<std::multiset<int>> groups;
    std::array<std::set<std::multiset<int>>, 11> own;
    for (const EncSlot& e : g_enc) {
        groups.push_back(group_of(e));
        own[static_cast<size_t>(e.chapter)].insert(groups.back());
    }
    const auto count = [&](const std::vector<int>& enc, std::array<Sum, 11>& to, double share) {
        std::array<std::set<std::multiset<int>>, 11> g;
        std::array<std::set<int>, 11> kinds;
        for (size_t i = 0; i < g_enc.size(); ++i) {
            const size_t ch = static_cast<size_t>(g_enc[i].chapter), from = static_cast<size_t>(enc[i]);
            Sum& s = to[ch];
            g[ch].insert(groups[from]);
            kinds[ch].insert(groups[from].begin(), groups[from].end());
            s.level = std::max(s.level, g_enc[from].level);
            s.power = std::max(s.power, g_enc[from].power);
            ++s.places;
            if (!own[ch].count(groups[from])) s.elsewhere += 1;
        }
        for (size_t ch = 1; ch <= 10; ++ch) {
            to[ch].groups += static_cast<double>(g[ch].size()) * share;
            to[ch].kinds += static_cast<double>(kinds[ch].size()) * share;
        }
    };
    std::vector<int> none(g_enc.size());
    for (size_t i = 0; i < none.size(); ++i) none[i] = static_cast<int>(i);
    count(none, sums[0], 1.0);
    for (u32 seed = 1; seed <= 200; ++seed) {
        Options o = preset(Preset::Standard, seed);
        o.encounters = kEncountersOff;
        const Tables before = generate(o);
        for (const int option : {kEncountersChapter, kEncountersWide, kEncountersLevel}) {
            o.encounters = option;
            const Tables t = generate(o);
            std::string why;
            if (t.boxes != before.boxes || std::memcmp(t.shops, before.shops, sizeof(t.shops)) != 0 ||
                t.prices != before.prices || t.drops != before.drops || t.weapons != before.weapons ||
                t.subs != before.subs || t.metals != before.metals)
                why = "another table changed";
            if (before.enc != none) why = "changed without the option";
            std::vector<int> all = t.enc;
            std::sort(all.begin(), all.end());
            if (all != none) why = "a group missing or twice";
            for (size_t i = 0; i < g_enc.size() && i < t.enc.size(); ++i) {
                const EncSlot &p = g_enc[i], &g = g_enc[static_cast<size_t>(t.enc[i])];
                const int levels = std::abs(p.level - g.level), chapters = std::abs(p.chapter - g.chapter);
                const auto more = [](int a, int b) { return 100 * std::max(a, b) / std::max(1, std::min(a, b)); };
                if (option == kEncountersLevel) {
                    if (levels > 2 && levels * 4 > std::min(p.level, g.level)) why = "a level out of its range";
                    if (more(p.life, g.life) > 200) why = "a life energy out of its range";
                    if (more(p.power, g.power) > 150 || more(p.exp, g.exp) > 140) why = "a power or EXP out of its range";
                    if (more(p.armor, g.armor) > 150 || more(p.shield, g.shield) > 150) why = "an armor or shield out of its range";
                } else if (chapters > (option == kEncountersWide ? 1 : 0) || levels > (option == kEncountersWide ? 6 : 3)) {
                    why = "a group of too far a chapter or level";
                }
            }
            if (option == kEncountersLevel) count(t.enc, sums[1], 1.0 / 200);
            ++checks;
            if (!why.empty()) {
                ++failed;
                if (firstFail.empty()) firstFail = "option " + std::to_string(option) + ", seed " + std::to_string(seed) + ": " + why;
            }
        }
    }
    for (size_t ch = 1; ch <= 10; ++ch) {
        const Sum &a = sums[0][ch], &b = sums[1][ch];
        if (b.elsewhere <= 0) ++failed, firstFail += " no group of another chapter in chapter " + std::to_string(ch);
        log_info("randomizer: test: encounters by strength: chapter %zu: %.0f different groups (original %.0f), %.0f kinds of "
                 "enemies (%.0f), %.0f %% of the places with a group of another chapter; at most level %d (%d), power %d (%d)",
                 ch, b.groups, a.groups, b.kinds, a.kinds, 100.0 * b.elsewhere / std::max(1, b.places), b.level, a.level,
                 b.power, a.power);
    }
    if (failed) log_warn("randomizer: test: encounters: %d of %d failed, first: %s", failed, checks, firstFail.c_str());
    else log_info("randomizer: test: encounters: %d of %d checks passed (200 seeds x chapter, nearby chapters, strength: every "
                  "group once, within its limits)", checks, checks);
}

// --test-randomizer-codes, part 7: the starting equipment of 200 seeds per option, with the values of weapons, sub
// weapons and Force Metals off, +-25 % and +-50 %. For everyone: the game's own checks let the character equip it, a
// weapon with power, nothing twice, never the thing it replaces, no more Force Metals than slots, no Hazard with
// this game's values; "similar": within the limits the head of this file tells, as many things as the original.
// Drawing again gives the same; no other table changes but the values, within the 10 percent for what the characters
// start with; without the option the originals; in memory the blocks hold it, nothing else changes, and the
// originals come back byte for byte. And what comes into the stock at a join (joined), on an empty one: every
// original thing that is nowhere else, once however often the character comes, and a sold weapon gives way to
// the original one in every game. Also check the stock, price and flags after selling spare starting weapons.
void test_start_equipment() {
    int checks = 0, failed = 0;
    std::string firstFail;
    const auto bytes = [] {
        return std::vector<u8>(&G<u8>(kStartTable), &G<u8>(kZeroReturn) + kBlockSize);  // (the eight blocks in a row)
    };
    const std::vector<u8> disc = bytes();
    std::array<std::array<std::set<int>, 3>, kGears> seen;
    for (const int option : {kStartSimilar, kStartAny})
        for (u32 seed = 1; seed <= 200; ++seed) {
            Options o = preset(seed % 2 ? Preset::Standard : Preset::Chaos, seed);
            o.weaponStats = static_cast<int>(seed % kWeaponStatsCount);
            o.subWeapons = static_cast<int>(seed % kValueRangeCount);
            o.forceMetals = static_cast<int>(seed / 3 % kValueRangeCount);
            const Tables before = generate(o);
            o.startEquipment = option;
            const Tables t = generate(o);
            std::string why;
            if (t.boxes != before.boxes || std::memcmp(t.shops, before.shops, sizeof(t.shops)) != 0 ||
                t.prices != before.prices || t.drops != before.drops || t.enc != before.enc)
                why = "another table changed";
            if (before.gear != g_gear) why = "changed without the option";
            if (generate(o).gear != t.gear) why = "drawn again it differs";
            Options alone{seed, false, false, false, 0, false, 0};
            alone.startEquipment = option;
            if (generate(alone).gear != t.gear) why = "another option changes it";
            std::set<int> weapons, subs, metals;  // what is new
            for (int c = 0; c < kGears; ++c) {
                const Gear &g = t.gear[static_cast<size_t>(c)], &was = g_gear[static_cast<size_t>(c)];
                const int who = owner_of(c);
                const auto say = [&](const char* what) { why = std::string(what) + " (block " + std::to_string(c) + ")"; };
                const auto price = [](int kind, int id) {
                    const PriceTable& p = kPriceTables[kind + 1];
                    for (const Price& e : g_prices)
                        if (e.category == p.category && e.id == id) return static_cast<s32>(e.value);
                    return 0;
                };
                weapons.insert(g.weapon);
                seen[static_cast<size_t>(c)][0].insert(g.weapon);
                const auto w = std::find_if(g_weapons.begin(), g_weapons.end(), [&](const Weapon& x) { return x.id == g.weapon; });
                if (w == g_weapons.end() || w->stat[0] <= 0) say("no weapon, or one without power");
                else if (t.weapons[static_cast<size_t>(w - g_weapons.begin())][0] < 1) say("a weapon without power in this game");
                if (!b_wep_equip_check(g.weapon, who) || g.weapon == was.weapon) say("a weapon the character cannot equip, or the old one");
                if (option == kStartSimilar) {
                    int cheaper = 0;
                    for (const Weapon& x : g_weapons)
                        cheaper += b_wep_equip_check(x.id, who) && x.id != was.weapon && price(0, x.id) > 0 && attack_percent(x.id) >= 100 && price(0, x.id) < price(0, g.weapon);
                    if (price(0, g.weapon) <= 0 || attack_percent(g.weapon) < 100 || cheaper >= static_cast<int>(kSimilarWeapons) + (c == 7)) say("not one of the cheapest weapons");
                }
                int count = 0, wasCount = 0;
                for (size_t k = 0; k < 2; ++k) {
                    wasCount += was.subs[k] > 0;
                    if (g.subs[k] < 0) continue;
                    ++count;
                    subs.insert(g.subs[k]);
                    seen[static_cast<size_t>(c)][1].insert(g.subs[k]);
                    if (g.subs[k] < 1 || g.subs[k] > kSubCount || !b_sub_wep_equip_check(g.subs[k], who)) say("a sub weapon the character cannot equip");
                    if (g.subs[k] == was.subs[0] || g.subs[k] == was.subs[1] || (k && g.subs[0] == g.subs[1])) say("the old sub weapon, or one twice");
                    if (option == kStartSimilar &&
                        std::abs(static_cast<s32>(mem<u32>(kSubTable + kSubSize * static_cast<u32>(g.subs[k]) + 12)) -
                                 static_cast<s32>(mem<u32>(kSubTable + kSubSize * static_cast<u32>(was.subs[k]) + 12))) > kSimilarSubPrice)
                        say("a sub weapon of another price");
                }
                if (count != (option == kStartSimilar ? wasCount : 2)) say("not as many sub weapons as it should");
                count = wasCount = 0;
                int erosion = 0;
                std::set<s16> different;
                for (size_t k = 0; k < 4; ++k) {
                    wasCount += was.metals[k] > 0;
                    if (g.metals[k] < 0) continue;
                    ++count;
                    metals.insert(g.metals[k]);
                    different.insert(g.metals[k]);
                    seen[static_cast<size_t>(c)][2].insert(g.metals[k]);
                    if (g.metals[k] < 1 || g.metals[k] > kMetalCount || !b_fm_equip_check(g.metals[k], who)) say("a Force Metal the character cannot equip");
                    if (std::find(was.metals.begin(), was.metals.end(), g.metals[k]) != was.metals.end() || g.metals[k] == 39 || g.metals[k] == 40) say("the old Force Metal, or a fragment");
                    int own = std::max<s32>(mem<s32>(kMetalTable + kMetalSize * static_cast<u32>(g.metals[k]) + 8), 0);
                    for (size_t i = 0; i < g_metals.size(); ++i)  // (this game's Erosion)
                        if (g_metals[i].erosion && g_metals[i].id == g.metals[k]) {
                            if (t.metals[i] > own) say("a starting Force Metal erodes more");
                            own = t.metals[i];
                        }
                    erosion += own;
                    if (option == kStartSimilar && (price(2, g.metals[k]) <= 0 || price(2, g.metals[k]) > kSimilarMetalPrice)) say("a Force Metal too dear");
                }
                if (static_cast<int>(different.size()) != count) say("a Force Metal twice");
                if (count > mem<s16>(gear_block(c) + kGearSlots) || (option == kStartSimilar && count != wasCount)) say("not as many Force Metals as it should");
                if (erosion > g_bears[static_cast<size_t>(c)]) say("a Force Metal Hazard");
            }
            // the values: the new things and what comes into the stock within 10 percent
            for (const Gear& g : g_gear)
                for (const s32 item : replaced(g)) (category(item) == 1 ? weapons : metals).insert(item & 0xFFFF);
            const int percent = weapon_variance(o.weaponStats);
            for (size_t i = 0; i < g_weapons.size(); ++i) {
                const Weapon& w = g_weapons[i];
                const bool start = weapons.count(w.id) != 0;
                if (o.weaponStats == kWeaponsShuffled && start && t.weapons[i] != w.stat) why = "a starting weapon in the shuffle";
                const int most = start ? std::min(percent, kStartWeaponVariance) : percent;
                for (size_t k = 0; percent && k < 4; ++k)
                    if (std::abs(t.weapons[i][k] - w.stat[k]) * 100 > std::abs(w.stat[k]) * most + 50) why = "a weapon's value out of its range";
            }
            for (const auto& [list, now, starts, range] : {std::tuple{&g_subs, &t.subs, &subs, value_variance(o.subWeapons)},
                                                           std::tuple{&g_metals, &t.metals, &metals, value_variance(o.forceMetals)}})
                for (size_t i = 0; i < list->size(); ++i) {
                    const Number& n = (*list)[i];
                    const int most = starts->count(n.id) ? std::min(range, kStartWeaponVariance) : range;
                    const int own = std::abs(n.value), v = std::abs((*now)[i]);
                    if (n.divides ? own * 100 > v * (100 + most) || own * 100 < v * (100 - most) : std::abs(v - own) * 100 > own * most)
                        why = "a number out of its range (id " + std::to_string(n.id) + ")";
                }
            // the memory
            activate(o);
            for (int c = 0; c < kGears; ++c) {
                if (read_gear(c) != t.gear[static_cast<size_t>(c)]) why = "not written";
                write_gear(c, g_gear[static_cast<size_t>(c)]);
            }
            if (bytes() != disc) why = "something else changed in the blocks";
            activate(o);
            deactivate();
            if (bytes() != disc) why = "the originals are not back";
            ++checks;
            if (!why.empty()) {
                ++failed;
                if (firstFail.empty()) firstFail = "option " + std::to_string(option) + ", seed " + std::to_string(seed) + ": " + why;
            }
        }
    std::string kinds;
    for (int c = 0; c < kGears; ++c) {
        kinds += (c ? ", " : "") + std::to_string(seen[static_cast<size_t>(c)][0].size()) + "/" +
                 std::to_string(seen[static_cast<size_t>(c)][1].size()) + "/" + std::to_string(seen[static_cast<size_t>(c)][2].size());
        if (seen[static_cast<size_t>(c)][0].size() < 4) ++failed, firstFail += " too few weapons for block " + std::to_string(c);
    }
    // the stock at a join
    constexpr u32 kStatus = 0x804A2C94u, kStatusBytes = 3172;  // (battle_status_init clears it: levels, stock, party)
    const std::vector<u8> status(&G<u8>(kStatus), &G<u8>(kStatus) + kStatusBytes);
    const auto held = [](s32 item) {
        const u32 list = category(item) == 1 ? kWeaponStock : kMetalStock;
        int n = 0;
        for (u32 i = 0; i < static_cast<u32>(category(item) == 1 ? kWeaponStockCount : kMetalStockCount); ++i)
            if (mem<u16>(list + 4 * i) == static_cast<u16>(item & 0xFFFF)) n += mem<u8>(list + 4 * i + 2);
        return n;
    };
    for (const int option : {kStartOff, kStartSimilar, kStartAny})
        for (int c = 0; c < kGears; ++c) {
            Options o = preset(Preset::Standard, 77);
            o.startEquipment = option;
            activate(o);
            std::memset(&G<u8>(kStatus), 0, kStatusBytes);
            const u32 b = kStatusBlocks + kBlockSize * static_cast<u32>(owner_of(c));
            mem<s16>(b + kGearWeapon) = g_tables.gear[static_cast<size_t>(c)].weapon;  // (not in the stock: sold)
            std::string why;
            for (int times = 0; times < 2; ++times) joined(c == 7 ? 17 : c);
            const s32 starter = start_weapon(owner_of(c));
            for (const s32 item : replaced(g_gear[static_cast<size_t>(c)]))
                if (held(item) != (option != kStartOff || item == (0x10000 | starter) ? 1 : 0)) why = "an original thing not in the stock once";
            if (replaced(g_gear[static_cast<size_t>(c)]).empty()) why = "nothing to put into the stock";
            if (mem<s16>(b + kGearWeapon) != starter || held(0x10000 | starter) != 1) why = "missing or doubled fallback weapon";
            ++checks;
            if (!why.empty()) {
                ++failed;
                if (firstFail.empty()) firstFail = "option " + std::to_string(option) + ", block " + std::to_string(c) + ": " + why;
            }
        }
    deactivate();
    // Sell takes only the spare copies. Test the same stock counts used by the shop's confirmation and
    // payment, including a sale of the maximum quantity and leaving the page without selling anything.
    constexpr u32 party = 0x804A3294u;
    for (int c = 0; c < kGears; ++c) {
        const s16 id = g_gear[static_cast<size_t>(c)].weapon;
        const u32 record = kWeaponTable + kWeaponSize * static_cast<u32>(id);
        const s32 price = mem<s32>(record + 12);
        const u16 flags = mem<u16>(record + 16);
        for (const bool away : {false, true}) {
            std::memset(&G<u8>(kStatus), 0, kStatusBytes);
            mem<u8>(party) = away ? 0 : 1;
            mem<u8>(party + 1) = static_cast<u8>(owner_of(c));
            mem<u16>(kWeaponStock) = static_cast<u16>(id);
            mem<u8>(kWeaponStock + 2) = 2;
            mem<u8>(kWeaponStock + 3) = away ? 0 : 1;
            const int reserve = away && c != 7 ? 1 : 0;
            bool ok = b_get_wep_nedan(id) == -1;
            for (const bool confirm : {false, true}) {
                {
                    const SellLists sale;
                    if (b_get_wep_nedan(id) != 4 || mem<u8>(kWeaponStock + 2) != 2 - reserve) ok = false;
                    if (confirm) mem<u8>(kWeaponStock + 2) = 0;
                }
                if (mem<s32>(record + 12) != price || mem<u16>(record + 16) != flags ||
                    mem<u8>(kWeaponStock + 2) != (confirm ? reserve : 2) || mem<u8>(kWeaponStock + 3) != (away ? 0 : 1)) ok = false;
            }
            const SellLists after;
            if (b_get_wep_nedan(id) != -1) ok = false;
            ++checks;
            if (!ok) {
                ++failed;
                if (firstFail.empty()) firstFail = "selling starting weapon " + std::to_string(id);
            }
        }
    }
    std::memcpy(&G<u8>(kStatus), status.data(), kStatusBytes);
    std::string bears;
    for (const int b : g_bears) bears += (bears.empty() ? "" : " ") + std::to_string(b);
    if (failed) log_warn("randomizer: test: starting equipment: %d of %d failed, first: %s", failed, checks, firstFail.c_str());
    else log_info("randomizer: test: starting equipment: %d of %d checks passed (200 seeds x similar, any, stock at 24 joins and 16 sales; "
                  "different weapons/sub weapons/Force Metals per block: %s; Erosion borne at the join: %s)", checks, checks, kinds.c_str(), bears.c_str());
}

// --test-randomizer-codes, part 8: the weaknesses of 200 seeds per option. The enemies that react to an element and
// everything without a name keep their values, the entries of one enemy are alike, every enemy that has values other
// than 100 percent gets others; with "elements" everyone keeps its own three, with "similar" the bosses together and
// the others together keep theirs, each from an enemy of similar level. In the enemy table a battle loads (a copy of the
// disc's) only the elements change, and the states of an enemy that changes during the fight in the same way.
void test_weaknesses() {
    int checks = 0, failed = 0;
    std::string firstFail;
    std::vector<u8> disc;
    if (!read_enc_chunk(0x14, disc) || g_foes.empty()) {
        log_warn("randomizer: test: weaknesses: no enemy table");
        return;
    }
    const auto sorted = [](Elements e) {
        std::sort(e.begin(), e.end());
        return e;
    };
    const u32 data = be32(&disc[4]), actions = be32(&disc[8]), entries = static_cast<u32>(g_elements.size());
    const auto load = [&](std::vector<u8>& d) {  // as set_arc does it
        d = disc;
        for (u32 id = 0; id < entries; ++id)
            for (int i = 0; i < kReactionCount; ++i) {
                u8* r = &d[data + kEnemySize * id + kReactions + kReactionSize * static_cast<u32>(i) + 28];
                wr32(r, addr(&d[actions]) + kActionSize * rd32(r));
            }
    };
    u8* const datWas = g_enemyDat;
    const s32 countWas = g_enemyDatCount;
    std::vector<u8> before, now;
    std::set<int> everWeak;  // the foes that had 100 percent everywhere and got something else in some seed
    int weakSum = 0, otherSum = 0;
    for (const int option : {kWeaknessesElements, kWeaknessesSimilar})
        for (u32 seed = 1; seed <= 200; ++seed) {
            Options o = preset(seed % 2 ? Preset::Standard : Preset::Chaos, seed);
            o.drops = seed % 3 != 0;
            const Tables off = generate(o);
            o.weaknesses = option;
            const Tables t = generate(o);
            std::string why;
            if (t.boxes != off.boxes || std::memcmp(t.shops, off.shops, sizeof(t.shops)) != 0 || t.prices != off.prices ||
                t.drops != off.drops || t.enc != off.enc || t.weapons != off.weapons || t.subs != off.subs ||
                t.metals != off.metals || t.gear != off.gear)
                why = "another table changed";
            if (off.weak != g_elements) why = "changed without the option";
            Options alone{seed, false, false, false, 0, false, 0};
            alone.weaknesses = option;
            if (generate(alone).weak != t.weak) why = "another option changes it";
            std::vector<bool> may(entries, false);
            std::multiset<Elements> was[2], has[2];
            for (size_t f = 0; f < g_foes.size(); ++f) {
                const Foe& foe = g_foes[f];
                const Elements e = t.weak[static_cast<size_t>(foe.ids.front())];
                for (const int id : foe.ids) {
                    may[static_cast<size_t>(id)] = true;
                    if (t.weak[static_cast<size_t>(id)] != e) why = "two entries of one enemy differ (No. " + std::to_string(id) + ")";
                }
                was[foe.boss].insert(sorted(foe.own));
                has[foe.boss].insert(sorted(e));
                if (!neutral(foe.own) && e == foe.own) why = "an enemy keeps its values (No. " + std::to_string(foe.ids.front()) + ")";
                if ((option == kWeaknessesElements || foe.changes) && sorted(e) != sorted(foe.own))
                    why = "an enemy has other values than its own (No. " + std::to_string(foe.ids.front()) + ")";
                if (std::none_of(g_foes.begin(), g_foes.end(), [&](const Foe& x) {
                        return x.boss == foe.boss && sorted(x.own) == sorted(e) && near_levels(x.level, foe.level);
                    }))
                    why = "values of an enemy of another level (No. " + std::to_string(foe.ids.front()) + ")";
                if (option == kWeaknessesSimilar && neutral(foe.own) != neutral(e)) {
                    ++(neutral(foe.own) ? weakSum : otherSum);
                    if (neutral(foe.own)) everWeak.insert(static_cast<int>(f));
                }
            }
            if (was[0] != has[0] || was[1] != has[1]) why = "a set of values is lost or new";
            for (u32 id = 0; id < entries; ++id)
                if (!may[id] && t.weak[id] != g_elements[id]) why = "an enemy that should stay changes (No. " + std::to_string(id) + ")";
            // the battle's table
            activate(o);
            load(now);
            before = now;
            g_enemyDat = &now[data];
            g_enemyDatCount = static_cast<s32>(entries);
            if (set_weaknesses().first <= 0) why = "nothing set";
            if (set_weaknesses().first != 0) why = "set twice";
            for (u32 id = 0; id < entries; ++id) {
                u8 *a = &before[data + kEnemySize * id], *b = &now[data + kEnemySize * id];
                int shown[3] = {};
                if (!active_weakness(static_cast<int>(id), shown)) why = "not told";
                for (u32 k = 0; k < 3; ++k) {
                    const u32 v = rd32(b + kElements + 4 * k);
                    if (v != t.weak[id][k] || static_cast<int>(v) != shown[k]) why = "not in the battle's table (No. " + std::to_string(id) + ")";
                    wr32(a + kElements + 4 * k, v);
                }
                if (g_foeKind[id] != 2) continue;
                int states = 0;
                for (u32 at = actions; at + kActionSize <= now.size(); at += kActionSize) {
                    bool mine = false;
                    for (int i = 0; i < kReactionCount; ++i) {
                        const u8* r = b + kReactions + kReactionSize * static_cast<u32>(i);
                        const u32 first = rd32(r + 28) - addr(&now[0]);
                        mine |= at >= first && at < first + kActionSize * rd32(r + 24);
                    }
                    if (!mine || rd32(&now[at]) != static_cast<u32>(kActionElements)) continue;
                    ++states;
                    for (u32 k = 0; k < 3; ++k)
                        for (u32 j = 0; j < 3; ++j)
                            if (t.weak[id][k] == g_elements[id][j] && rd32(&now[at + 4 + 4 * k]) != rd32(&disc[at + 4 + 4 * j]))
                                why = "a state changes in another way (No. " + std::to_string(id) + ")";
                    std::memcpy(&before[at + 4], &now[at + 4], 12);
                }
                if (states < 3) why = "too few states (No. " + std::to_string(id) + ")";
            }
            if (now != before && why.empty()) why = "something else changed in the battle's table";
            deactivate();
            load(now);
            before = now;
            g_enemyDat = &now[data];
            battle_data_loaded();
            if (now != before) why = "changed in the original game";
            ++checks;
            if (!why.empty()) {
                ++failed;
                if (firstFail.empty()) firstFail = "option " + std::to_string(option) + ", seed " + std::to_string(seed) + ": " + why;
            }
        }
    g_enemyDat = datWas;
    g_enemyDatCount = countWas;
    const auto kinds = [](u8 kind) { return static_cast<int>(std::count(g_foeKind.begin(), g_foeKind.end(), kind)); };
    if (failed) log_warn("randomizer: test: weaknesses: %d of %d failed, first: %s", failed, checks, firstFail.c_str());
    else log_info("randomizer: test: weaknesses: %d of %d checks passed (200 seeds x other elements, similar enemies; %zu enemies, "
                  "%d entries stay because they react to an element, %d change during the fight; similar: per seed %.1f enemies "
                  "without get values, %.1f lose theirs, %zu different ones)", checks, checks, g_foes.size(), kinds(1), kinds(2),
                  weakSum / 200.0, otherSum / 200.0, everWeak.size());
}

// --test-randomizer-codes, part 8, for both rules: the story bosses of 20,000 seeds keep the rule, and of 200 seeds: no
// other table changes, no other option changes them, the battles' records hold them, and the disc's come back; and the
// orders of two seeds that must never change (the first rule's as 0.5.0 draws them).
void test_bosses(int rule) {
    constexpr int kPlaces = story_bosses::kPlaces;
    int failed = 0;
    std::string firstFail;
    const auto fail = [&](u32 seed, const std::string& why) {
        if (!failed++) firstFail = "seed " + std::to_string(seed) + ": " + why;
    };
    const auto options = [rule](u32 seed) {
        Options o{seed, false, false, false, 0, false, 0};
        o.bosses = rule;
        return o;
    };
    const auto kind = static_cast<story_bosses::Rule>(rule);
    static constexpr story_bosses::Order kFixed[2][2] = {
        {{11, 6, 4, 5, 12, 3, 1, 10, 9, 0, 13, 2, 8, 14, 7}, {4, 2, 6, 8, 12, 9, 1, 0, 3, 5, 14, 13, 7, 10, 11}},
        {{11, 3, 1, 6, 2, 4, 5, 0, 12, 7, 8, 10, 9, 13, 14}, {1, 6, 3, 7, 12, 2, 5, 0, 4, 11, 8, 9, 10, 13, 14}},
    };
    for (int i = 0; i < 2; ++i)
        if (generate(options(i ? 20261224u : 12345u)).bosses != kFixed[rule - 1][i]) fail(i ? 20261224u : 12345u, "not the bosses it always had");
    std::set<story_bosses::Order> orders;
    std::set<std::pair<int, int>> pairs;
    u32 numbers = 0, most = 0;  // the random numbers of a draw
    constexpr u32 kSeeds = 20000;
    for (u32 seed = 1; seed <= kSeeds; ++seed) {
        u32 n = 0;
        const story_bosses::Order order = story_bosses::draw(kind, [&, r = stream(seed, 11)](u32 k) mutable { return ++n, r.below(k); });
        if (const std::string why = story_bosses::broken_rule(kind, order); !why.empty()) fail(seed, why);
        orders.insert(order);
        for (int p = 0; p < kPlaces; ++p) pairs.insert({p, order[static_cast<size_t>(p)]});
        numbers += n;
        most = std::max(most, n);
    }
    std::vector<std::string> names;
    for (int b = 0; b < 117; ++b) names.push_back(discord_presence::event_boss(b));
    for (u32 seed = 1; seed <= 200; ++seed) {
        Options o = preset(seed % 2 ? Preset::Standard : Preset::Chaos, seed);
        o.weaknesses = seed % 3;
        const Tables off = generate(o);
        o.bosses = rule;
        const Tables t = generate(o);
        if (t.boxes != off.boxes || std::memcmp(t.shops, off.shops, sizeof(t.shops)) != 0 || t.prices != off.prices ||
            t.drops != off.drops || t.enc != off.enc || t.weapons != off.weapons || t.subs != off.subs ||
            t.metals != off.metals || t.gear != off.gear || t.weak != off.weak)
            fail(seed, "another table changed");
        if (off.bosses != story_bosses::kOriginal) fail(seed, "changed without the option");
        if (generate(options(seed)).bosses != t.bosses) fail(seed, "another option changes it");
        activate(o);
        if (const std::string why = story_bosses::check_records(t.bosses); !why.empty()) fail(seed, why);
        if (seed == 1)
            if (const std::string why = story_bosses::check_early_forms(); !why.empty()) fail(seed, why);
        if (const std::string why = axl_forms::check(); !why.empty()) fail(seed, why);
        for (int b = 0; b < 117; ++b)
            if (discord_presence::event_boss(b) != names[static_cast<size_t>(b)]) fail(seed, "another name in the original story");
        if (seed % 2) deactivate();  // (or the next one right away)
        if (seed % 2 && !story_bosses::check_records(story_bosses::kOriginal).empty()) fail(seed, "the originals are not back");
    }
    deactivate();
    if (const std::string why = story_bosses::check_records(story_bosses::kOriginal); !why.empty()) fail(0, why);
    if (const std::string why = story_bosses::check_early_forms(); !why.empty()) fail(0, why + " (original order)");
    if (const std::string why = axl_forms::check(); !why.empty()) fail(0, why + " (original order)");
    const char* const what = rule == kBossesSimilar ? "similar difficulty" : "shuffled";
    if (rule == kBossesSimilar && story_bosses::orders() != 33163) fail(0, "another number of orders, so other lists");
    if (failed) log_warn("randomizer: test: story bosses: %s: %d checks failed, first: %s", what, failed, firstFail.c_str());
    else log_info("randomizer: test: story bosses: %s: %u seeds keep the rule (%zu orders, %zu pairs of a place and a boss, %.0f random "
                  "numbers per seed, at most %u), 200 seeds: the records and names, Axl's forms (also boss by boss), nothing else changed, the originals back",
                  what, kSeeds, orders.size(), pairs.size(), static_cast<double>(numbers) / kSeeds, most);
    if (rule == kBossesSimilar) log_info("randomizer: test: story bosses: %s: %llu orders in all", what, static_cast<unsigned long long>(story_bosses::orders()));
}

// The actual result calculation. Shuffled seed 12345 puts Dr. Psyche / Mad Nautilus in Wild Jango's
// chapter 2 battle. Use the disc's weaknesses and make sure the displayed turn count stays intact.
void test_boss_bonus() {
    std::vector<u8> disc;
    constexpr u32 entries = 67;  // through the last of the story bosses
    if (!read_enc_chunk(0x14, disc) || disc.size() < 8 || be32(disc.data()) < entries ||
        static_cast<u64>(be32(&disc[4])) + entries * kEnemySize > disc.size())
        return log_warn("randomizer: test: boss EXP bonus: no enemy table");
    BeFrame enemies(entries * kEnemySize);
    std::memcpy(enemies.base, &disc[be32(&disc[4])], entries * kEnemySize);
    std::vector<u8> work(1940960 + 4);
    constexpr u32 kWork = 0x805ABDF8u, kParty = 0x804A3294u;
    u8* const datWas = g_enemyDat;
    const s32 countWas = g_enemyDatCount;
    const u32 workWas = G<u32>(kWork);
    const u8 partyWas = mem<u8>(kParty);
    g_enemyDat = enemies.base;
    g_enemyDatCount = entries;
    G<u32>(kWork) = reinterpret_cast<u32>(work.data());
    int failed = 0;
    const auto check = [&](u32 battle, u8 fighters, u32 turns, u32 points, u32 bonus) {
        mem<u8>(kParty) = fighters;
        at<u32>(work.data(), 614544) = 0x10000000u | battle;
        at<u32>(work.data(), 1921640) = turns;
        alignas(u32) u8 result[24]{};
        get_bonus_exp(result);
        if (at<u32>(result, 16) != points || at<u32>(result, 20) != bonus || at<u32>(work.data(), 1921640) != turns)
            ++failed;
    };
    check(20, 1, 20, 60, 30);  // the original boss at home
    Options o{12345u, false, false, false, 0, false, 0};
    o.bosses = kBossesShuffled;
    activate(o);
    check(10, 3, 20, 70, 50);  // 10 points for the weak point that is no longer there
    check(10, 2, 18, 80, 50);
    check(10, 2, 19, 70, 50);
    check(10, 1, 20, 80, 50);
    check(21, 1, 21, 70, 50);  // also the second form's record
    check(10, 1, 10, 130, 100);
    check(10, 1, 11, 80, 50);
    check(10, 1, 80, 35, 20);
    check(10, 1, 81, 30, 20);
    check(103, 1, 20, 60, 30);  // an event outside the shuffle
    deactivate();
    check(10, 1, 20, 60, 30);
    mem<u8>(kParty) = partyWas;
    G<u32>(kWork) = workWas;
    g_enemyDatCount = countWas;
    g_enemyDat = datWas;
    if (failed) log_warn("randomizer: test: boss EXP bonus: %d checks failed", failed);
    else log_info("randomizer: test: boss EXP bonus: turns and points passed for one, two and three fighters");
}

// --test-randomizer-codes, part 9: a Solo battles run that finds only the fighter's weapons (solo_finds.h), each of the
// seven fighters in the original game and in 200 randomized ones, with the enemy table a battle loads.
void test_finds() {
    std::vector<u8> disc, now;
    if (!read_enc_chunk(0x14, disc)) return log_warn("randomizer: test: finds: no enemy table");
    const u32 data = be32(&disc[4]), entries = be32(&disc[0]);
    u8* const datWas = g_enemyDat;
    const s32 countWas = g_enemyDatCount;
    std::string why;
    u32 seed = 0;
    for (; seed <= 200 && why.empty(); ++seed) {
        if (seed) {
            Options o = preset(static_cast<Preset>(seed % 3), seed);
            o.chestColors = static_cast<int>(seed % kChestColorsCount);
            o.drops = seed % 5 != 0;
            o.bosses = seed % 4 == 0 ? kBossesShuffled : seed % 4 == 2 ? kBossesSimilar : kBossesOff;
            o.startEquipment = static_cast<int>(seed % 3);
            o.weaknesses = kWeaknessesOff;  // (they need the table's pointers, which set_arc makes)
            activate(o);
        }
        now = disc;
        g_enemyDat = &now[data];
        g_enemyDatCount = static_cast<s32>(entries);
        if (seed) battle_data_loaded();
        why = solo_finds::check(g_enemyDat, g_enemyDatCount);
    }
    g_enemyDat = datWas;
    g_enemyDatCount = countWas;
    deactivate();
    if (!why.empty()) log_warn("randomizer: test: finds: seed %u failed: %s", seed - 1, why.c_str());
    solo_finds::check_table(item_name);
}

// --test-randomizer-codes, part 10: the boxes of Tank Energy and Tank Parts in a run without Sub Tanks (tank_finds.h), in
// the original game and in 200 randomized ones with every choice of the boxes' options.
void test_tanks() {
    std::string why = tank_finds::check();
    u32 seed = 0;
    while (why.empty() && seed < 200) {
        Options o = preset(static_cast<Preset>(++seed % 3), seed);
        o.chests = seed % 7 != 0;
        o.chestsByChapter = seed % 2;
        o.chestColors = static_cast<int>(seed % kChestColorsCount);
        activate(o);
        why = tank_finds::check();
    }
    deactivate();
    if (!why.empty()) return log_warn("randomizer: test: Tank boxes: seed %u failed: %s", seed, why.c_str());
    tank_finds::check_result();
}
}  // namespace

void init() {
    const HostConfig& c = host_config();
    read_originals();  // (main.dol's tables before any game ran)
    if (c.testRandomizerCodes) {
        crash_watch_frames(false);  // (the tests take longer than the hang watchdog waits for a frame)
        test_codes();
        test_shops();
        test_weapons();
        test_values();
        test_colors();
        test_encounters();
        test_start_equipment();
        test_weaknesses();
        run_code::test_codes();
        test_bosses(kBossesShuffled);
        test_bosses(kBossesSimilar);
        test_boss_bonus();
        test_finds();
        test_tanks();
        crash_watch_frames(true);
    }
    if (run_code::is_run_code(c.testRandomizerFlags)) {
        run_code::test_switch(c.testRandomizerFlags);
    } else if (!c.testRandomizerFlags.empty()) {
        Options o;
        std::string error;
        bool ok = decode(c.testRandomizerFlags, o, error);
        if (!ok && seed_from_text(c.testRandomizerFlags) && c.testRandomizerFlags.rfind("MMXCMR", 0) != 0) {
            o = preset(Preset::Standard, seed_from_text(c.testRandomizerFlags));  // (a plain seed: Standard)
            ok = true;
        }
        if (ok) {
            options_to_settings(o, true);
            settings::apply("randomizer", "1");
            g_testFlags = encode(o);
            log_info("randomizer: test switch: the next new game is %s", g_testFlags.c_str());
        } else {
            log_warn("randomizer: --randomizer %s: %s", c.testRandomizerFlags.c_str(), error.c_str());
        }
    }
    if (!c.testRandomizerTables.empty()) {
        const run_code::Run run = run_code::choice().run;
        const Options o = run.randomized ? run.options : options_from_settings();
        const Tables t = generate(o);
        std::string error;
        if (write_text(c.testRandomizerTables, tables_text(o, t), error))
            log_info("randomizer: test: the tables of %s written to %s", encode(o).c_str(), c.testRandomizerTables.c_str());
        else
            log_warn("randomizer: test: %s", error.c_str());
    }
}

void frame() {
    test_box();
    test_shop();
}

void new_game() {
    solo_shop::undo();  // (challenge.cpp puts the new game's in, on top of these tables)
    solo_finds::undo();
    tank_finds::undo();
    bool randomized = host_config().randomizer;
    Options o = options_from_settings();
    run_code::next_randomizer(randomized, o);  // (a run code confirmed in the Challenges window says it instead)
    if (!randomized) {
        if (g_active || g_applied) log_info("randomizer: new game without randomizer: original tables");
        deactivate();
        return;
    }
    if (o.seed == 0) {
        // a new seed: the clock and the system's random device
        std::random_device rd;
        const u64 t = static_cast<u64>(std::chrono::high_resolution_clock::now().time_since_epoch().count());
        o.seed = static_cast<u32>(rd() ^ t ^ (t >> 32));
        if (o.seed == 0) o.seed = 1;
    }
    activate(o);
    log_info("randomizer: new game randomized: %s", encode(o).c_str());
    overlay::notify("Randomized game: %s", encode(o).c_str());
}

namespace {
// The file holds this text. A save just loaded may need another one than the spoiler log on disk has, although both have
// one name: several runs can share it (one randomizer code with other rules), and so do the saves of a run, which may
// differ in whose weapons are found (solo_finds.h) and in what the Tank boxes hold (tank_finds.h: by the rules, which can
// be given up and, until the first boss, added). The head does not tell them all apart, so the whole text is compared.
bool holds(const fs::path& path, const std::string& text) {
    std::ifstream f(path, std::ios::binary);
    return f && std::string(std::istreambuf_iterator<char>(f), {}) == text;
}
}  // namespace

void write_spoiler(bool replace) {
    if (!g_active) return;
    const std::string text = spoiler_text(g_options, g_tables);
    if (g_showSpoiler) g_spoilerView = text;  // (another game, or other finds)
    const fs::path spoiler = spoiler_file(g_options);
    std::string error;
    g_spoiler = utf8(spoiler);
    if (!replace && holds(spoiler, text)) return;
    if (write_text(spoiler, text, error)) log_info("randomizer: spoiler log %s", g_spoiler.c_str());
    else log_warn("randomizer: %s", error.c_str());
}

void title() {
    solo_shop::undo();
    solo_finds::undo();
    tank_finds::undo();
    if (g_active || g_applied) log_info("randomizer: title: original tables");
    deactivate();
}

void loaded(const u8* master) {
    solo_shop::undo();
    solo_finds::undo();
    tank_finds::undo();
    if (!g_read) read_originals();
    if (bossrush::active()) {  // (the rush's way back to the title: the originals)
        if (g_active || g_applied) log_info("randomizer: boss rush: original tables");
        deactivate();
        return;
    }
    read_saves();
    if (const SaveRecord* r = find_save(fnv64(master, kMasterSize))) {
        Options o;
        std::string error;
        if (decode(r->flags, o, error)) {
            activate(o);
            log_info("randomizer: the loaded save is randomized: %s", encode(o).c_str());
            return;
        }
        log_warn("randomizer: the record of the loaded save is damaged (%s): original tables", error.c_str());
    }
    log_info("randomizer: the loaded save is not randomized: original tables");
    deactivate();
}

void card_written(const std::string& file, s32 offset, const void* data, s32 length) {
    if (file != kCardFile || length < static_cast<s32>(kMasterSize) || offset < kCardSlots ||
        (offset - kCardSlots) % kCardSlotSize != 0)
        return;
    std::vector<u8> master(static_cast<const u8*>(data), static_cast<const u8*>(data) + kMasterSize);
    for (u8& b : master) b ^= 0x5A;
    const int slot = (offset - kCardSlots) / kCardSlotSize + 1;
    const std::string what = "memory card slot " + std::to_string(slot);
    remember("card" + std::to_string(slot), master.data(), what.c_str());
}

void quick_saved(const std::string& place, const u8* image, const char* what) {
    std::vector<u8> master(image, image + kMasterSize);
    for (u8& b : master) b ^= 0x5A;
    remember(place, master.data(), what);
}

void save_deleted(const std::string& place) {
    read_saves();
    if (!g_saves.erase(place)) return;
    if (write_saves()) log_info("randomizer: %s was deleted: its record removed", place.c_str());
}

void battle_data_loaded() {
    if (!g_active || !g_enemyDat) return;
    if (g_options.weaknesses > kWeaknessesOff) {
        const auto [enemies, states] = set_weaknesses();
        log_info("randomizer: battle data loaded: the elements of %d enemies set, and %d states during a fight", enemies, states);
    }
    if (!g_options.drops) return;
    const s32 count = std::min<s32>(g_enemyDatCount, static_cast<s32>(g_tables.drops.size()));
    int changed = 0;
    for (s32 id = 0; id < count; ++id)
        for (int k = 0; k < 2; ++k) {
            u8* p = g_enemyDat + kEnemySize * static_cast<u32>(id) + kDropItems + 4u * static_cast<u32>(k);
            const s32 now = static_cast<s32>(rd32(p));
            const s32 want = g_tables.drops[static_cast<size_t>(id)][k];
            if (now == g_tables.dropsOrig[static_cast<size_t>(id)][k] && now != want) {
                wr32(p, static_cast<u32>(want));
                ++changed;
            }
        }
    log_info("randomizer: battle data loaded: %d enemy drops set", changed);
}

void encounters_loaded() {
    if (host_config().testEncounterGroup >= 0) return test_group();
    if (!g_active || g_options.encounters <= 0 || !g_encData || g_encCount != g_encCountDisc ||
        g_tables.enc.size() != g_enc.size())
        return;
    int changed = 0;
    for (size_t i = 0; i < g_enc.size(); ++i) {
        const int from = g_tables.enc[i];
        if (from == static_cast<int>(i)) continue;
        u8* p = g_encData + 16u * g_enc[i].rec;
        if (std::memcmp(p + 1, g_enc[i].bytes.data() + 1, 15) != 0) continue;  // (not the original record)
        std::memcpy(p + 1, g_enc[static_cast<size_t>(from)].bytes.data() + 1, 15);
        ++changed;
    }
    log_info("randomizer: battle data loaded: %d random encounter groups set", changed);
}

void names_loaded() {
    if (g_named.empty()) return;  // (every name is the disc's)
    write_names(g_applied ? g_tables : generate(kNothing));
}

bool boss_rush_started() {
    solo_shop::undo();
    solo_finds::undo();
    tank_finds::undo();
    if (g_active || g_applied) log_info("randomizer: boss rush: original tables");
    const bool metals = g_active && g_options.forceMetals != kValuesOff;
    deactivate();
    return metals;
}

bool force_metals_differ(const u8* master) {
    read_saves();
    Options was = kNothing, now = g_active ? g_options : kNothing;
    std::string error;
    if (const SaveRecord* r = find_save(fnv64(master, kMasterSize)))
        if (!decode(r->flags, was, error)) was = kNothing;
    if (was.forceMetals == kValuesOff && now.forceMetals == kValuesOff) return false;
    return was.forceMetals != now.forceMetals || was.seed != now.seed;
}

s32 start_weapon(s32 id) { return id >= 0 && id < 7 ? g_gear[static_cast<size_t>(id)].weapon : 0; }

namespace {

// How many of a thing (0x10000 | id, 0x20000 | id) are there: in the stock, and unless `stockOnly` worn.
int owned(u32 list, int entries, s32 item, bool stockOnly) {
    int n = 0;
    for (int i = 0; i < entries; ++i) {
        const u32 e = list + 4u * static_cast<u32>(i);
        if (mem<u16>(e) == static_cast<u16>(item & 0xFFFF)) n += mem<u8>(e + 2) + (stockOnly ? 0 : mem<u8>(e + 3));
    }
    return n;
}

}  // namespace

void originals_to_stock(s32 who) {
    const int id = who & 15;
    if (!g_active || g_options.startEquipment <= kStartOff || id >= 7) return;
    for (const s32 item : replaced(g_gear[who == 17 || who == 33 ? 7u : static_cast<size_t>(id)])) {
        const bool weapon = category(item) == 1;
        if (owned(weapon ? kWeaponStock : kMetalStock, weapon ? kWeaponStockCount : kMetalStockCount, item, false)) continue;
        item_add(item);
        log_info("randomizer: character %d joins with other equipment: %s put into the stock", id, item_name(item).c_str());
    }
}

void joined(s32 who) {
    const int id = who & 15;
    if (id >= 7) return;
    const bool shuffled = g_active && g_options.startEquipment > kStartOff;
    // Toggling "Spider stays" must not give him another spare to sell.
    if (shuffled && !party_options::keep_on_join(id)) originals_to_stock(who);
    // pl_add takes a weapon from the stock even if the status block's weapon has been sold. Keep the two
    // in step on every return (story, Spider or New Game+). Even the spare starter may have been sold
    // before the character left. Supply one only when needed and let pl_add equip it immediately.
    const u32 b = kStatusBlocks + kBlockSize * static_cast<u32>(id);
    if (const s16 weapon = mem<s16>(b + kGearWeapon); !owned(kWeaponStock, kWeaponStockCount, weapon, true)) {
        const s32 starter = start_weapon(id);
        if (!owned(kWeaponStock, kWeaponStockCount, starter, true)) item_add(0x10000 | starter);
        mem<s16>(b + kGearWeapon) = static_cast<s16>(starter);
        log_info("party: character %d's weapon %d is gone: the original starting weapon %d", id, weapon, starter);
    }
    if (!shuffled) return;
    // the life energy the Force Metals add (pl_add only counts it at a level up; nobody originally starts with one)
    mem<s32>(b + 20) = get_pl_max_le(id, mem<s16>(b + kGearMetals), mem<s16>(b + kGearMetals + 2), mem<s16>(b + kGearMetals + 4),
                                     mem<s16>(b + kGearMetals + 6));
    log_info("randomizer: character %d (%d) joins with: %s", id, who, gear_text([b] {
                 Gear g;
                 g.weapon = mem<s16>(b + kGearWeapon);
                 for (u32 k = 0; k < 2; ++k) g.subs[k] = mem<s16>(b + kGearSubs + 2 * k);
                 for (u32 k = 0; k < 4; ++k) g.metals[k] = mem<s16>(b + kGearMetals + 2 * k);
                 return g;
             }()).c_str());
}

bool active_drop(int id, int slot, s32& item) {
    if (!g_active || !g_options.drops || id < 0 || slot < 0 || slot > 1 ||
        id >= static_cast<int>(g_tables.drops.size()))
        return false;
    item = g_tables.drops[static_cast<size_t>(id)][slot];
    return true;
}

bool active_weakness(int id, int (&element)[3]) {
    if (!g_active || g_options.weaknesses <= kWeaknessesOff || id < 0 || id >= static_cast<int>(g_tables.weak.size()))
        return false;
    for (size_t k = 0; k < 3; ++k) element[k] = g_tables.weak[static_cast<size_t>(id)][k];
    return true;
}

bool active() { return g_active; }
const Options& active_options() { return g_options; }
std::string active_flags() { return g_active ? encode(g_options) : std::string(); }
std::string spoiler_path() { return g_spoiler; }

// (a box is counted once per flag: the game opens it by its flag)
int boxes_shuffled() {
    if (!g_active || !g_options.chests) return 0;
    std::set<s16> flags;
    for (const Box& b : g_boxes)
        if (b.flag > 0 && b.flag < 2048) flags.insert(b.flag);
    return static_cast<int>(flags.size());
}

std::vector<OpenedBox> boxes_opened() {
    std::vector<OpenedBox> r;
    if (!g_active || !g_options.chests) return r;
    std::set<s16> seen;
    for (size_t i = 0; i < g_boxes.size() && i < g_tables.boxes.size(); ++i) {
        const Box& b = g_boxes[i];
        if (b.flag <= 0 || b.flag >= 2048 || !seen.insert(b.flag).second || check_flag(b.flag) != 1) continue;
        r.push_back({b.stage, b.area, b.chapter, found_in(b, g_tables.boxes[i]), b.item});
    }
    return r;
}

// ---------------------------------------------------------------- the Extras tab

namespace {
char g_codeBuf[64] = {};      // the flags field
bool g_codeEditing = false;   // (while it is typed in, the options do not overwrite it)
std::string g_codeError;      // why the text in the field is no code
std::string g_codeNote;       // what the last Copy / Paste / Use did
std::string g_testClipboard;  // automated runs never touch the system clipboard

void copy_text(const std::string& text) {
    if (host_config().automated) g_testClipboard = text;
    else ImGui::SetClipboardText(text.c_str());
}

std::string paste_text() {
    if (host_config().automated) return g_testClipboard;
    const char* t = ImGui::GetClipboardText();
    return t ? t : "";
}

// The text of the flags field is taken: a randomizer code's seed and options become the next new game's, a run code
// is chosen as it is (run_code.h: the Challenges window shows it, and only Start there takes it).
bool use_code(const std::string& text) {
    if (run_code::is_run_code(text)) {
        const run_code::Problem p = run_code::take(text);
        g_codeError = p == run_code::Problem::kNone ? "" : run_code::problem_text(p);
        g_codeNote.clear();
        return p == run_code::Problem::kNone;
    }
    Options in;
    std::string error;
    if (!decode(text, in, error)) {
        g_codeError = error;
        g_codeNote.clear();
        return false;
    }
    options_to_settings(in, false);
    run_code::drop();  // (the last code counts)
    if (!host_config().randomizer) settings::set("randomizer", "1");
    g_codeError.clear();
    g_codeNote = "Taken: " + encode(in) + (in.seed == 0 ? " (a new seed at every new game)" : "");
    std::snprintf(g_codeBuf, sizeof(g_codeBuf), "%s", encode(in).c_str());
    return true;
}
}  // namespace

void draw_extras() {
    using namespace menu_ui;
    HostConfig& c = host_config();
    ImGui::PushTextWrapPos(0.0f);
    ImGui::TextDisabled("Shuffles what the treasure boxes hold, what the shops sell and for how much, what enemies "
                        "drop and which enemy groups random encounters bring; on request also the values of the "
                        "main weapons, the sub weapons and the Force Metals, what the characters start with and which "
                        "elements the enemies are weak to and which story boss you meet where. Key items, the radar's "
                        "hidden treasures, the viewers' collectibles, story items, the bosses' drops and the other boss and "
                        "event battles stay as they are (a few scripted fights roll their enemies from the area's "
                        "random encounters, as the game does: those get the shuffled groups too).");
    ImGui::TextColored(kWarnColor, "These options are for the next new game: New Game or New Game+ from the title. "
                                   "A game in progress keeps what it started with, and every save keeps the tables "
                                   "of the game that made it.");
    ImGui::PopTextWrapPos();
    if (!run_code::active().empty()) {
        ImGui::Text("This run: %s", run_code::active().c_str());
        ImGui::SameLine();
        if (ImGui::SmallButton("Copy its run code##runactive")) {
            copy_text(run_code::active());
            g_codeNote = "Copied: " + run_code::active();
        }
        tip("One code for everything this run started with: the randomizer, the challenge rules, the fighter of Solo "
            "battles, whose weapons are found and Axl's forms, New Game or New Game+ with its enemies, the difficulty and the "
            "encounter rate. Whoever enters it below starts the same run. What you change during the run, rules added "
            "or given up included, does not change the code.\n"
            "In a New Game+ the levels, the equipment and the cycle come from each player's own cleared game, so "
            "stronger enemies are not equally strong for everyone.");
        ImGui::PushTextWrapPos(0.0f);
        ImGui::TextDisabled("%s", run_code::active_text().c_str());
        ImGui::PopTextWrapPos();
    }
    if (g_active) {
        ImGui::Text("This game: randomized, flags %s", active_flags().c_str());
        if (ImGui::SmallButton("Copy its flags##ractive")) {
            copy_text(active_flags());
            g_codeNote = "Copied: " + active_flags();
        }
        tip("Copies the flags of the game in play: the randomizer alone, also for version 0.4.0 and older.");
        ImGui::SameLine();
        if (ImGui::SmallButton(g_showSpoiler ? "Hide spoiler log" : "Show spoiler log")) {
            g_showSpoiler = !g_showSpoiler;
            if (g_showSpoiler) g_spoilerView = spoiler_text(g_options, g_tables);
        }
        tip("Everything this game's randomizer changed: where every item went, the shops with their prices, the "
            "enemy drops, the encounter groups, the enemies' weaknesses, the story bosses, the starting equipment, the weapon stats and "
            "the values of the sub weapons and Force Metals (old -> new). Also in save/randomizer/<flags>.txt.");
        if (g_showSpoiler) {
            ImGui::TextDisabled("Spoiler log (save/randomizer/%s.txt):", active_flags().c_str());
            // (a controller jumps to its titles, and to the chapters below them)
            const auto section = [](std::string_view line) {
                if (line.starts_with("== ")) return line;
                return line.starts_with("ch ") ? line.substr(0, line.find("  ")) : std::string_view();
            };
            menu_scroll::text_box("##rspoiler", g_spoilerView, section, 260.0f * dpi);
        }
    } else {
        g_showSpoiler = false;
        ImGui::TextDisabled("This game: not randomized (the original game).");
    }
    Options o = options_from_settings();
    const bool byCode = run_code::chosen();  // (the next new game is a run code's)
    if (byCode)
        ImGui::TextColored(kWarnColor, "A run code is chosen for the next new game (Flags or run code, below): it says what "
                                       "is randomized, not these options.");
    if (begin_options("randomizer")) {
        ImGui::BeginDisabled(byCode);
        const char* onTip = "Randomizes the next new game (New Game or New Game+). Games already started keep what "
                            "they are.";
        row("Next new game", onTip);
        if (ImGui::Checkbox("Randomize##randomizer", &c.randomizer)) settings::changed("randomizer");
        tip(onTip);
        ImGui::BeginDisabled(!c.randomizer);
        const char* presetTip = "Light: treasure boxes only, nearby chapters. Standard: boxes of nearby "
                                "chapters, shops, prices +-10 %, enemy drops, encounter groups of the same chapter. "
                                "Chaos: boxes from anywhere, shops, prices +-50 %, enemy drops, encounter groups "
                                "of nearby chapters too. Changing an option below makes it Custom.";
        row("Preset", presetTip);
        const int current = preset_of(o);
        static const char* const presetItems[] = {"Light", "Standard", "Chaos", "Custom"};
        int sel = current < 0 ? 3 : current;
        if (combo("##rpreset", sel, presetItems, 4, presetTip) && sel < 3)
            options_to_settings(preset(static_cast<Preset>(sel), o.seed), false);
        const char* boxTip = "What the treasure boxes hold is shuffled among the boxes; \"nearby chapters\" keeps "
                             "every item within one chapter of where it was.";
        row("Treasure boxes", boxTip);
        static const char* const boxItems[] = {"Unchanged", "Shuffled, nearby chapters", "Shuffled anywhere"};
        if (combo("##rchests", c.randomizerChests, boxItems, 3, boxTip)) settings::changed("randomizer_chests");
        const char* colorTip = "Whether a shuffled box's colour still tells what is inside. Blue: items, Figure Tokens, "
                               "zenny, Force Metal Energy. Green: weapons, sub weapons, Force Metals. Yellow: Tank Energy. "
                               "Pink: Tank Parts and key items. \"Each colour by itself\" shuffles the boxes of a colour "
                               "among themselves, so every box keeps its colour. \"The colour of the contents\" shuffles all "
                               "boxes together and gives each the colour of what it holds now. Boxes with key items stay as "
                               "they are. Works with both ways to shuffle above. Part of no preset.";
        row("Box colours", colorTip);
        ImGui::BeginDisabled(c.randomizerChests == 0);
        static const char* const colorItems[kChestColorsCount] = {"Colours tell nothing", "Each colour by itself",
                                                                  "The colour of the contents"};
        if (combo("##rcolors", c.randomizerChestColors, colorItems, kChestColorsCount, colorTip))
            settings::changed("randomizer_chest_colors");
        ImGui::EndDisabled();
        const char* shopTip = "Every shop sells as many things as before, drawn from what its kind of shop sells "
                              "within one chapter of the chapters that sold it; everything that was for sale is "
                              "still sold in some shop, and every item shop keeps Cure One or Cure All.";
        row("Shop inventories", shopTip);
        if (ImGui::Checkbox("##rshops", &c.randomizerShops)) settings::changed("randomizer_shops");
        tip(shopTip);
        const char* priceTip = "Every price of items, weapons, sub weapons and Force Metals within this range.";
        row("Prices", priceTip);
        static const char* const priceItems[] = {"Unchanged", "+-10 %", "+-25 %", "+-50 %"};
        int p = o.prices;
        if (combo("##rprices", p, priceItems, kPriceCount, priceTip)) {
            c.randomizerPrices = kPriceVariance[p];
            settings::changed("randomizer_prices");
        }
        const char* dropTip = "The items enemies drop are shuffled among the enemies; each keeps its chance. Bosses "
                              "keep their drops.";
        row("Enemy drops", dropTip);
        if (ImGui::Checkbox("##rdrops", &c.randomizerDrops)) settings::changed("randomizer_drops");
        tip(dropTip);
        const char* encTip = "Which enemies you meet where. Whole groups change places: enemies that stand together in "
                             "the original game stay together, single enemies are not mixed.\n"
                             "Groups of the same chapter: the enemies you know from a chapter, in other areas of "
                             "it; about as hard as the original.\n"
                             "Groups of nearby chapters too: from the chapter before or after as well, up to 6 "
                             "levels stronger; some fights are far harder, already in chapter 1.\n"
                             "Groups of similar strength: from every chapter, but only where the group that was "
                             "there was about as strong (level, life energy, power, armor, shield, EXP). About as "
                             "hard as the original, and in most chapters about twice as many kinds of enemies.\n"
                             "Every group is still met somewhere and every place keeps its chances. Boss and event "
                             "battles never change (a few scripted fights that roll their enemies from the area's "
                             "random encounters get the shuffled groups too); the encounter rate and the difficulty "
                             "apply as always.";
        row("Random encounters", encTip);
        static const char* const encItems[] = {"Unchanged", "Groups of the same chapter",
                                               "Groups of nearby chapters too", "Groups of similar strength"};
        if (combo("##rencounters", c.randomizerEncounters, encItems, kEncountersCount, encTip))
            settings::changed("randomizer_encounters");
        const char* weaponTip = "Power, armor, shield and speed of the characters' main weapons. Shuffled: a "
                                "character's weapons swap their values (the power stays between half and twice the "
                                "weapon's own). +-25 % / +-50 %: every value changes by at most that much. The "
                                "weapons the characters start with keep their values, or change by at most 10 %. "
                                "Kind, element, special effects and prices stay. Part of no preset.";
        row("Weapon stats", weaponTip);
        static const char* const weaponItems[] = {"Unchanged", "Shuffled per character", "+-25 %", "+-50 %"};
        if (combo("##rweapons", c.randomizerWeapons, weaponItems, kWeaponStatsCount, weaponTip))
            settings::changed("randomizer_weapon_stats");
        static const char* const rangeItems[] = {"Unchanged", "+-25 %", "+-50 %"};
        const char* subTip = "The numbers of the 43 sub weapons: Weapon Energy cost, power, hit ratio and amounts, each "
                             "by itself within this many percent (a cost stays between 1 and 100). The descriptions "
                             "tell the new numbers. The sub weapons the characters start with change by at most 10 %. "
                             "Kind, element, target, hits, status effects and prices stay, and so do the few amounts "
                             "that are no number of the table (Get Zenny +, Get EXP +, Get FME +, the absorbers). Part "
                             "of no preset.";
        row("Sub weapon values", subTip);
        if (combo("##rsubweapons", c.randomizerSubWeapons, rangeItems, kValueRangeCount, subTip))
            settings::changed("randomizer_sub_weapons");
        const char* metalTip = "The Erosion and the amounts of the Force Metals, each by itself within this many "
                               "percent. The descriptions tell the new numbers, and a Force Metal named by its amount is "
                               "named by the new one (Power +5 becomes Power +7; +1, +3, +5 and +10 stay in this order). "
                               "The Force Metals the characters start with change by at most 10 % and never erode "
                               "more. What a Force Metal does, levels, the Minus Metals, the recipes of the generator "
                               "and the prices stay. Part of no preset.";
        row("Force Metal values", metalTip);
        if (combo("##rforcemetals", c.randomizerForceMetals, rangeItems, kValueRangeCount, metalTip))
            settings::changed("randomizer_force_metals");
        const char* startTip = "What X starts with and what the others bring when they join: main weapon, sub weapons and "
                               "Force Metals, always something the character can equip and never a Force Metal Hazard.\n"
                               "Similar strength: a main weapon out of the character's cheapest ones in the shops, sub "
                               "weapons of about the same price, Force Metals of about the same Erosion, as many as "
                               "originally.\n"
                               "Anything they can equip: any main weapon, two sub weapons, none to as many Force Metals "
                               "as there are slots; can be very strong or very weak.\n"
                               "The original starting weapon (and Massimo Plus, Fat Slicer and Bluff), which exists "
                               "nowhere else, is put into the stock. Equipment carried into a New Game+ stays. Part of no "
                               "preset.";
        row("Starting equipment", startTip);
        static const char* const startItems[] = {"Unchanged", "Similar strength", "Anything they can equip"};
        if (combo("##rstart", c.randomizerStartEquipment, startItems, kStartEquipmentCount, startTip))
            settings::changed("randomizer_start_equipment");
        const char* weakTip = "How much damage the enemies take from fire, water and thunder (weak, resists, absorbs), so "
                              "the Analyzer and the elemental weapons matter again.\n"
                              "Other elements: every enemy keeps its three values, but on other elements.\n"
                              "Swapped between enemies: those of similar level swap their values as well "
                              "(bosses with bosses), so others are weak than in the original game.\n"
                              "The seven enemies that react to a certain element stay as they are: Duckbill Mole, Super "
                              "Tripuffer, Gulpfast, Mega Mantor, Fire, Plasma and Liquid Glob. Incentas and Twotails keep "
                              "changing during the fight. Attacks without an element, status effects and the enemies' own "
                              "attacks stay. The Analyzer, the enemy information in battles and the enemy lexicon show the "
                              "values of the game in play. Part of no preset.";
        row("Enemy weaknesses", weakTip);
        static const char* const weakItems[] = {"Unchanged", "Other elements", "Swapped between enemies"};
        if (combo("##rweak", c.randomizerWeaknesses, weakItems, kWeaknessesCount, weakTip))
            settings::changed("randomizer_weaknesses");
        const char* bossTip = "Experimental: 15 of the 18 story boss fights change places. The scenes still show and name the "
                              "original boss.\n"
                              "A boss brings his attacks, helpers, music and weaknesses, but fights with the level, life energy "
                              "and values of the boss he replaces and gives that one's EXP, zenny and drops. In the two fights "
                              "that give nothing in the original game (Spider, the first against Shadow) another boss gives EXP "
                              "and zenny.\n"
                              "Shuffled: some fights are twice as long or cost two to three times as much life energy as the "
                              "original one.\n"
                              "Shuffled, similar difficulty: only bosses whose fight there was measured to be about as hard as "
                              "the original one, or easier. Better for Ironman and Solo battles. Epsilon and Redips stay at "
                              "their places.\n"
                              "Botos' second fight, the last two fights, the rematches, the secret boss and the boss rush stay "
                              "as they are. Achievements and statistics count the place in the story. Part of no preset.";
        row("Story bosses", bossTip);
        static const char* const bossItems[] = {"Unchanged", "Shuffled", "Shuffled, similar difficulty"};
        if (combo("##rbosses", c.randomizerBosses, bossItems, kBossesCount, bossTip)) settings::changed("randomizer_bosses");
        ImGui::TableNextRow();
        ImGui::TableSetColumnIndex(1);
        ImGui::TextDisabled("Experimental; scenes show the original boss.");
        const char* seedTip = "A number or any text (up to 60 characters). Empty: a new seed for every new game. The "
                              "same seed and options give the same game.";
        row("Seed", seedTip);
        static char seedBuf[61] = {};  // (60 bytes at most, as settings.ini takes them)
        static bool seedEditing = false;
        if (!seedEditing) std::snprintf(seedBuf, sizeof(seedBuf), "%s", c.randomizerSeed.c_str());
        if (ImGui::InputTextWithHint("##rseed", "new seed every game", seedBuf, sizeof(seedBuf))) {
            c.randomizerSeed = seedBuf;
            settings::changed("randomizer_seed");
        }
        seedEditing = ImGui::IsItemActive();
        tip(seedTip);
        ImGui::EndDisabled();
        ImGui::EndDisabled();
        const char* codeTip = "The seed and the options as one code to share. Paste a code someone shared (or type "
                              "it) and press Use to play the same randomized game.\n"
                              "A run code (MMXCMRUN1-...) goes in here as well. It holds a whole run: the randomizer or "
                              "none, the challenge rules, the fighter, New Game or New Game+ with its enemies, the "
                              "difficulty and the encounter rate. Nothing changes until you confirm it in the Challenges "
                              "window, which New Game or New Game+ then opens.";
        row("Flags or run code", codeTip);
        if (!g_codeEditing && g_codeError.empty())
            std::snprintf(g_codeBuf, sizeof(g_codeBuf), "%s", byCode ? run_code::choice().code.c_str() : encode(o).c_str());
        const float room = ImGui::GetContentRegionAvail().x;  // (a run code's own line, the buttons below it)
        ImGui::SetNextItemWidth(byCode ? room : std::min(room - 150.0f * dpi, 250.0f * dpi));
        if (ImGui::InputText("##rcode", g_codeBuf, sizeof(g_codeBuf))) {
            g_codeError.clear();
            g_codeNote.clear();
        }
        g_codeEditing = ImGui::IsItemActive();
        tip(codeTip);
        if (!byCode) ImGui::SameLine();
        if (ImGui::SmallButton("Copy##rcode")) {
            copy_text(g_codeBuf);
            g_codeNote = std::string("Copied: ") + g_codeBuf;
        }
        tip("Copies the code to the clipboard.");
        ImGui::SameLine();
        if (ImGui::SmallButton("Paste##rcode")) use_code(paste_text());
        tip("Takes the code on the clipboard.");
        ImGui::SameLine();
        if (ImGui::SmallButton("Use##rcode")) use_code(g_codeBuf);
        tip("Takes the code typed into the field.");
        if (byCode) {
            const run_code::Choice chosen = run_code::choice();
            const std::string about = chosen.problem == run_code::Problem::kNone
                                          ? "Chosen: " + run_code::describe(chosen.run) + "."
                                          : std::string(run_code::problem_text(chosen.problem)) + " Nothing of it is used.";
            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(1);
            ImGui::PushTextWrapPos(0.0f);
            if (chosen.problem == run_code::Problem::kNone) ImGui::TextUnformatted(about.c_str());
            else ImGui::TextColored(kWarnColor, "%s", about.c_str());
            ImGui::TextDisabled("The Challenges window shows it at the next %s; Start there takes it. The code stays "
                                "chosen until you remove it.",
                                chosen.run.game == run_code::kNgPlus    ? "New Game+"
                                : chosen.run.game == run_code::kNewGame ? "New Game"
                                                                        : "New Game or New Game+");
            ImGui::PopTextWrapPos();
            if (ImGui::SmallButton("Remove the code##rcode")) {
                run_code::drop();
                g_codeError.clear();
                g_codeNote.clear();
            }
            tip("The next new game goes by the options above again.");
        } else if (o.seed == 0 && g_codeError.empty()) {
            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(1);
            ImGui::TextDisabled("(the seed is chosen when the game starts)");
        }
        if (!g_codeError.empty()) warning_row(g_codeError.c_str());
        else if (!g_codeNote.empty()) {
            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(1);
            ImGui::TextDisabled("%s", g_codeNote.c_str());
        }
        ImGui::EndTable();
    }
    ImGui::PushTextWrapPos(0.0f);
    ImGui::TextDisabled("Enemy strength, EXP and zenny are not part of the randomizer (Gameplay tab, Difficulty); a run "
                        "code holds them. "
                        "The spoiler log of a randomized game is written to save/randomizer/<flags>.txt when it "
                        "starts.");
    ImGui::PopTextWrapPos();
}

void test_ui(int step) {
    const Options standard = preset(Preset::Standard, 12345);
    Options custom = standard;
    custom.drops = false;
    custom.chestColors = kColorsContents;
    custom.encounters = kEncountersLevel;
    custom.weaponStats = kWeapons25;
    custom.subWeapons = kValues50;
    custom.forceMetals = kValues25;
    custom.startEquipment = kStartSimilar;
    custom.weaknesses = kWeaknessesSimilar;
    custom.bosses = kBossesSimilar;
    switch (step) {
    case 0:  // Standard
        settings::apply("randomizer", "1");
        options_to_settings(standard, true);
        log_info("randomizer: test: ui: preset Standard: %s", encode(options_from_settings()).c_str());
        break;
    case 1:  // Chaos
        options_to_settings(preset(Preset::Chaos, 12345), true);
        log_info("randomizer: test: ui: preset Chaos: %s (preset %d)", encode(options_from_settings()).c_str(),
                 preset_of(options_from_settings()));
        break;
    case 2:  // custom: Standard without drops, the boxes' colors, encounters by strength, weapon stats, sub
             // weapon and Force Metal values, starting equipment, weaknesses, story bosses
        options_to_settings(custom, true);
        log_info("randomizer: test: ui: custom options: %s (preset %d: custom)", encode(options_from_settings()).c_str(),
                 preset_of(options_from_settings()));
        break;
    case 3: {  // the flags copied, the options back to Standard, the copy pasted in a loose spelling
        g_testClipboard.clear();
        copy_text(encode(options_from_settings()));
        const std::string copied = g_testClipboard;
        options_to_settings(standard, true);
        std::string loose;
        for (const char ch : copied) loose += ch == '-' ? ' ' : static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
        g_testClipboard = "  " + loose + "\n";
        const bool ok = use_code(paste_text()) && options_from_settings() == custom;
        log_info("randomizer: test: ui: flags copied (%s), pasted as \"%s\": %s", copied.c_str(), loose.c_str(),
                 ok ? "the same options again" : "DIFFERENT options");
        break;
    }
    case 4: {  // a mistyped code
        std::string typo = encode(custom);
        typo[typo.size() - 2] = typo[typo.size() - 2] == 'A' ? 'B' : 'A';
        const bool refused = !use_code(typo);
        std::snprintf(g_codeBuf, sizeof(g_codeBuf), "%s", typo.c_str());
        log_info("randomizer: test: ui: mistyped flags %s %s (%s)", typo.c_str(), refused ? "refused" : "TAKEN",
                 g_codeError.c_str());
        break;
    }
    case 5: {  // a run code pasted: chosen, and the options stay what they are; mistyped: the chosen one stays
        run_code::Run run;
        run.randomized = true;
        run.options = custom;
        run.rules = 0x140;  // (Solo battles with Zero, Ironman)
        run.fighter = 1;
        run.strength = true;
        run.percent[0] = 150;
        run.encounterRate = 50;
        const Options before = options_from_settings();
        const std::string code = run_code::encode(run);
        g_testClipboard = code;
        const bool taken = use_code(paste_text()) && host_config().runCode == code && options_from_settings() == before;
        std::string typo = code;
        typo.back() = typo.back() == 'A' ? 'B' : 'A';
        const bool refused = !use_code(typo) && host_config().runCode == code;
        log_info("randomizer: test: ui: run code %s %s; mistyped %s (%s)", code.c_str(), taken ? "chosen" : "NOT TAKEN",
                 refused ? "refused" : "TAKEN", g_codeError.c_str());
        use_code(code);
        break;
    }
    case 6:  // the spoiler view of the game in play
        run_code::drop();
        g_codeError.clear();
        g_codeNote.clear();
        if (g_active) {
            g_showSpoiler = true;
            g_spoilerView = spoiler_text(g_options, g_tables);
        }
        log_info("randomizer: test: ui: spoiler view %s", g_active ? "open" : "not offered (no randomized game)");
        break;
    default:
        g_showSpoiler = false;
        break;
    }
}

void reset_settings() {
    for (const char* key : {"randomizer", "randomizer_seed", "randomizer_chests", "randomizer_shops", "randomizer_prices",
                            "randomizer_drops", "randomizer_encounters", "randomizer_weapon_stats",
                            "randomizer_sub_weapons", "randomizer_force_metals", "randomizer_chest_colors",
                            "randomizer_start_equipment", "randomizer_weaknesses", "randomizer_bosses",
                            "run_code"})
        settings::reset(key);
}

}  // namespace randomizer
