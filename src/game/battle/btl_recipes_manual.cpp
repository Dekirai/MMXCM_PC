// Force Metal recipes that fewer than three fighters cannot open the original's way (Solo battles, challenge.h, and
// battle_fighters, party_options.h). work/tools/fixups.py inserts the calls (its HOOKS list).
//
// - Protect +3/+5/+10 want so many hits in one Final Strike, Full specs +1/+3/+5/+10 so much damage in one. The game
//   gives the Final Strike to three standing fighters only. While fewer than three may fight, the Action Triggers
//   used (kByTriggers) and the damage of one fighter in one turn (kByTurn) count instead.
// - Fire, Water and Thunder Resist want Cinnamon to be hit by the element. In a run with a chosen fighter who is not
//   her nobody else is ever in a battle: a hit on him counts.
//
// Nothing new is stored. The Action Triggers are the game's own count (0x804A3810, for a figure in X's Room), the
// damage of a turn is the sum the game itself compares for Power +3, +5 and +10 (b_player_turn), and what opens a
// recipe is the game's flag 1249 + id, for good, as the original sets it. The records of the Final Strike
// (0x804A3820..382C) are only read, by the original's own conditions, which go on beside these. So a save says nothing
// the original or an older version would misread, and with the rule off, or the option at three again, only the
// original's way is left.
//
// The conditions as text: recipe_condition draws the game's own first line and the changed second one, where the game
// (the generator) and the Extras page Force Metal recipes would draw the caption.
#include "game/battle/battle.h"

#include "common/log.h"
#include "game/game.h"
#include "game/mdlware.h"
#include "game/memory.h"
#include "game/port_text.h"
#include "platform/bossrush.h"
#include "platform/challenge.h"
#include "platform/game_text.h"
#include "platform/host.h"

#include <cstdio>
#include <string>

namespace {

constexpr s32 kFlagRecipe = 1249;          // + the Force Metal's id: its recipe is known
constexpr u32 kPartyCount = 0x804A3294u;   // in a battle: who fights
constexpr u32 kTriggersUsed = 0x804A3810u;
constexpr int kStrikers = 3;               // a Final Strike needs them all
constexpr int kCinnamon = 5;

struct Mark {
    s32 id;    // the Force Metal
    s32 mark;  // what it takes
};
// The marks. As many Action Triggers as the original wants hits: not the hits of a trigger, because Massimo and
// Spider land few and Cinnamon's lands none, while each of the seven can use one in nearly every battle (100 is also
// the game's own mark for a figure). A tenth of the original's damage for Full specs +1 and +3; for +5 and +10 a
// twentieth, which is what the game asks of one fighter for Power +5 and +10. Measured (docs/ARCHITECTURE.md, "Recipes
// with fewer than three fighters"): with the chapter's shop weapons all seven pass 750 at level 16 and 1,500 between
// 24 and 38, where three fighters reach 7,500 and 15,000. 5,000 and 10,000 take preparation, as 100,000 and 200,000
// do: at level 60, with what the last shops sell, Hyper Mode and a weak point all seven pass 5,000, and 10,000 with
// raised power (Boost Power).
constexpr Mark kByTriggers[] = {{27, 60}, {28, 100}, {29, 180}};
constexpr Mark kByTurn[] = {{30, 750}, {31, 1500}, {32, 5000}, {33, 10000}};
enum Element : int { kFire, kWater, kThunder };
constexpr s32 kByElement[] = {42, 45, 48};  // (by Element)

const char* pick(const char* e, const char* f, const char* g) {
    const int l = port_language();
    return l == 1 ? f : l == 2 ? g : e;
}

// Too few may fight for a Final Strike (the boss rush always has the whole party).
bool too_few() { return challenge::battle_fighters() < kStrikers && !bossrush::active(); }
// ... and in the battle that runs too few do (the option counts from the next battle on, and event battle 73 has its
// own lineup of three).
bool too_few_here() { return too_few() && mem<u8>(kPartyCount) < kStrikers; }

// The chosen fighter in Cinnamon's place; -1: she can be there herself.
int stand_in() {
    const int id = challenge::solo_fighter();
    return id == kCinnamon || bossrush::active() ? -1 : id;
}

void open_recipe(s32 id, const char* why, s32 value) {
    if (check_flag(kFlagRecipe + id)) return;
    flag_on(kFlagRecipe + id);
    log_info("recipes: Force Metal %d is known: %s %d (fighters allowed: %d, frame %u)", id, why, value,
             challenge::battle_fighters(), host_frame_count());
}

void check_triggers() {
    const s32 used = mem<s32>(kTriggersUsed);
    for (const Mark& m : kByTriggers)
        if (used >= m.mark) open_recipe(m.id, "Action Triggers used:", used);
}

// 1500 as the game writes numbers in its conditions ("1,500", "1500" but "15.000", "1.500")
std::string number(s32 n) {
    std::string s = std::to_string(n);
    if (n >= 1000 && (n >= 10000 || port_language() != 1)) s.insert(s.size() - 3, port_language() ? "." : ",");
    return s;
}

// The changed line of recipe `id`, empty: the game's own condition is the right one.
std::string condition(s32 id) {
    char line[128];
    if (too_few()) {
        for (const Mark& m : kByTriggers) {
            if (m.id != id) continue;
            std::snprintf(line, sizeof(line),
                          pick("Use Action Trigger at least %d times", "Utiliser la Gâchette Action au moins %d fois",
                               "Benutze Action Trigger mindestens %d Mal"),
                          m.mark);
            return line;
        }
        for (const Mark& m : kByTurn) {
            if (m.id != id) continue;
            std::snprintf(line, sizeof(line),
                          pick("Inflict %s or more damage in 1 turn", "Infliger %s dommages ou plus en 1 tour",
                               "Verursache in einer Runde %s+ Schaden"),
                          number(m.mark).c_str());
            return line;
        }
    }
    const int who = stand_in();
    if (who < 0) return {};
    // (the element in the colour the game gives it)
    static const char* const kLines[3][3] = {
        {"%s suffers a {c3}Fire{c1} attack", "%s subit une attaque de {c3}Feu",
         "%s erleidet einen {c3}Feuer{c1}angriff"},
        {"%s suffers a {c4}Water{c1} attack", "%s subit une attaque d’{c4}Eau",
         "%s erleidet einen {c4}Wasser{c1}angriff"},
        {"%s suffers a Thunder attack", "%s subit une attaque de Foudre", "%s erleidet einen Donnerangriff"}};
    for (int e = kFire; e <= kThunder; ++e) {
        if (kByElement[e] != id) continue;
        std::snprintf(line, sizeof(line), kLines[e][port_language()],
                      game_text::entry(port_language(), "namplay", who).c_str());
        return line;
    }
    return {};
}

// The first line of the game's caption of recipe `id`: "[Conditions for obtaining recipe]" in its colour, up to the
// line break. The codes are copied as they are on the player's disc.
struct Headline {
    u16 codes[64] = {};
    s16 count = 0;
};
const Headline& headline(s32 id) {
    static Headline lines[3];  // (the same words for every recipe here; the codes stay where they are for the draw)
    Headline& h = lines[port_language()];
    if (h.count) return h;
    const s32 index = b_get_fm_recipe_caption(id);
    const u64 name = name2id("caption");
    const auto be = [](const u8* p) { return static_cast<u16>(p[0] << 8 | p[1]); };
    for (const MesEntry& m : g_mes) {
        if (m.id != name || !m.info || !m.codes || index <= 0 || index >= m.count) continue;
        const u8* info = m.info + 32 * index;
        const u8* codes = m.codes + 2 * be(info);
        for (int i = 0; i < be(info + 2) && h.count < 64; ++i) {
            const u16 code = be(codes + 2 * i);
            if ((code & 0xFF00) == 0x8000) break;  // (the line break)
            h.codes[h.count++] = code;
        }
        break;
    }
    return h;
}

constexpr s16 kLineStep = 24, kRoom = 592;  // (as the caption: print_mes2 at x 24)
PortLine g_line;

}  // namespace

bool recipe_victim(s32 id) { return id == kCinnamon || id == stand_in(); }

void recipe_trigger_used() {
    if (too_few_here()) check_triggers();
}

void recipe_turn_damage(s32 damage) {
    // (called on every frame between the attack and the turn's end; a Final Strike comes in between)
    static u32 s_frame = 0;
    const u32 frame = host_frame_count();
    if (host_config().testAchievements && damage > 0 && frame != s_frame + 1)
        log_info("recipes: %d damage in this turn (frame %u)", damage, frame);
    s_frame = frame;
    if (!too_few_here()) return;
    for (const Mark& m : kByTurn)
        if (damage >= m.mark) open_recipe(m.id, "damage in one turn:", damage);
}

// Outside a battle: as the field menu opens, and wherever the recipes are listed, since the option can be lowered in
// that same menu, and then the conditions shown are the new ones.
void recipe_check_triggers() {
    if (too_few()) check_triggers();
}

bool recipe_condition(s16 x, s16 y, s32 id) {
    const std::string text = condition(id);
    if (text.empty()) return false;
    const Headline& head = headline(id);
    disp_codes2(x, y, head.codes, head.count, 0, 255, 4, 24, 24);
    const bool changed = g_line.text != "{c1}" + text;
    g_line.set("{c1}" + text);
    const s32 w = codes_width(g_line.codes, g_line.count, 24);
    if (changed && w > kRoom)
        log_warn("recipes: \"%s\" is %d pixels wide, %d more than its place has", text.c_str(), w, w - kRoom);
    disp_port_line(x, static_cast<s16>(y + kLineStep), g_line);
    return true;
}
