// port: the Extras book's page "Randomizer" (pause_ext_manual.cpp, setting pause_menu_extras).
//
// Listed in the book only while the game in play is randomized (randomizer::active: a new game with
// the randomizer on, or a save of such a game loaded). It shows what the randomized game was started
// with, in the game's font and language, and nothing of what the tables changed: the run's code (run_code.h:
// it starts the same game again, with its challenge rules and difficulty), the seed and preset, each option (enemy drops and
// starting equipment share a bar, so do the random battles and the story bosses, the weapon stats and the enemies' weaknesses,
// and sub weapons and Force Metals) and, in the bottom line, how many of the shuffled treasure boxes are open; with
// shuffled story bosses the line below says that the scenes do not know of it. The spoiler log
// (save/randomizer/<flags>.txt, the F1 Extras tab) tells it all; this page tells only what the player already
// found, and only when asked: X asks "Show spoilers?" ({A} yes, {X} or anything else no), and the spoiler view
// lists the treasure boxes the player opened with what each held in this game and what it holds in the original
// game, the box's place for the cursor's row in the bottom band. Up/Down move, Left/Right jump 7; B closes the view
// (the book asks randomizer_page_back first), and leaving the page closes it too.
#include "game/menu/pause_ext_randomizer_manual.h"

#include "common/log.h"
#include "game/game.h"
#include "game/mdlware.h"
#include "game/memory.h"
#include "game/menu/menu.h"
#include "platform/discord_presence.h"
#include "platform/game_text.h"
#include "platform/host.h"
#include "platform/randomizer.h"
#include "platform/run_code.h"

#include <algorithm>
#include <cstdio>
#include <set>
#include <string>
#include <vector>

namespace {

// ---- layout (the other pages' bars)
constexpr s16 kBarX = 23, kBarY = 65, kBarStep = 37, kTextDy = 6;
constexpr s16 kNoteY = 380;
constexpr s16 kNameX = 40, kRight = 600, kValueLeft = 260;
constexpr int kRows = 7;                    // the spoiler view's rows: bars 1..7
constexpr s32 kItemRoom = 266;              // an item: half a bar
constexpr s16 kFilterRight = 512;           // the top band, before the game's "{B}: Back"
constexpr s16 kSoundCursor = 0, kSoundDecide = 1, kSoundCancel = 2;

s16 bar_y(int row) { return static_cast<s16>(kBarY + kBarStep * row); }
s16 text_y(int row) { return static_cast<s16>(bar_y(row) + kTextDy); }

void draw_box(s16 x, s16 y, int middles, u32 color) {  // a choice box of the Options page (631..633)
    disp_sprite(x, y, 631, color, 18, 4, nullptr);
    for (int i = 0; i < middles; ++i) disp_sprite(static_cast<s16>(x + 2 + 24 * i), y, 632, color, 18, 4, nullptr);
    disp_sprite(static_cast<s16>(x + 2 + 24 * middles), y, 633, color, 18, 4, nullptr);
}

void check_room(s32 width, s32 room, const std::string& what) {
    static std::set<std::string> logged;
    if (width > room && logged.insert(what).second)
        log_warn("randomizer page: %s is %d pixels wide, %d more than its place has", what.c_str(), width, width - room);
}

s32 line_width(const PortLine& l, s32 size = 24) { return codes_width(l.codes, l.count, size); }

// A line at 24 pixels, or in the 16 pixel font (4 lower) when it is wider than `room` there.
void draw_fit(s16 x, s16 y, const PortLine& l, s16 color, s32 room, TextAlign align, const char* what) {
    const bool small = line_width(l) > room;
    disp_port_line(x, static_cast<s16>(small ? y + 4 : y), l, color, 4, small ? 16 : 24, align);
    if (small) check_room(line_width(l, 16), room, std::string(what) + " \"" + l.text + "\"");
}

// ---- texts (E, F, G)

const char* pick(const char* e, const char* f, const char* g) {
    const int l = port_language();
    return l == 1 ? f : l == 2 ? g : e;
}

// An item code's name in the game language (the game's dictionaries by the code's kind; amounts of
// Force Metal Energy and zenny in the game's own abbreviation).
std::string item_name(s32 item) {
    const int cat = (item >> 16) & 0xF, idx = item & 0xFFFF;
    if (cat == 5) return std::to_string(idx) + pick(" FME", " EMF", " KME");
    if (cat == 6) return std::to_string(idx) + pick(" zenny", " zenny", " Zenny");
    static const char* const dics[9] = {"namitem", "nambuki", "namforce", "namsubw", "namspitm",
                                        nullptr,   nullptr,   "namkey",   "namomake"};
    const int lang = port_language();
    std::string s = cat < 9 && dics[cat] ? game_text::entry(lang, dics[cat], idx) : std::string();
    if (s.empty() && lang && cat < 9 && dics[cat]) s = game_text::entry(0, dics[cat], idx);
    return s.empty() ? "???" : s;
}

const PortText kOptNames[8] = {
    {{"Code", "Code", "Code"}, 200},
    {{"Seed", "Graine", "Seed"}, 200},
    {{"Treasure boxes", "Coffres", "Schatzkisten"}, 210},
    {{"Shops, prices", "Boutiques, prix", "Läden, Preise"}, 210},
    {{"Drops", "Butin", "Beute"}, 170},
    {{"Random battles", "Combats aléatoires", "Zufallskämpfe"}, 210},
    {{"Weapon stats", "Stats des armes", "Waffenwerte"}, 210},
    {{"Sub Weapons", "Sous-armes", "Sub-Waffen"}, 150},
};
// The last bar's right part (a little wider: the French name).
const PortText kForceMetals{{"Force Metals", "Métaux de force", "Kraftmetalle"}, 182};
constexpr s16 kSubRight = 296, kMetalX = 312;
// The drops' bar: the starting equipment on the right (wider: the German name with "Unverändert").
constexpr int kDropRow = 4;
constexpr s16 kDropRight = 270, kStartX = 286;
const PortText kStartGear{{"Starting gear", "Équip. de départ", "Startausrüstung"}, 200};
// The random battles' bar: the story bosses on the right, further left or right as the language needs it.
constexpr int kBattleRow = 5;
constexpr s16 kBossX[3] = {410, 440, 402};
const PortText kBosses{{"Bosses", "Boss", "Bosse"}, 80};
// (the small font, beside the book's page number)
const PortText kBossNote{{"Experimental: scenes show the original boss", "Expérimental : scènes avec le boss d'origine",
                          "Experimentell: Szenen zeigen den Originalboss"},
                         376};
constexpr s16 kBossNoteY = 421;
// The weapon stats' bar: the enemies' weaknesses on the right.
constexpr int kStatsRow = 6;
constexpr s16 kStatsRight = 338, kWeakX = 350;
const PortText kWeaknesses{{"Weaknesses", "Faiblesses", "Schwächen"}, 130};
const PortText kAsk{{"Show spoilers? {A}: Yes  {X}: No", "Afficher les spoilers ? {A} : Oui  {X} : Non",
                     "Spoiler anzeigen? {A}: Ja  {X}: Nein"},
                    592};
const PortText kHeadFound{{"Found", "Trouvé", "Gefunden"}, kItemRoom};
const PortText kHeadOriginal{{"Original game", "Jeu original", "Originalspiel"}, kItemRoom};
const PortText kNoBox{{"No box opened yet.", "Aucun coffre ouvert.", "Noch keine Kiste geöffnet."}, 500};

// ---- state
bool g_asking = false;    // "Show spoilers?" waits for an answer
bool g_spoilers = false;  // the spoiler view is open (closed when the page is left)
int g_cur = 0, g_top = 0;
u32 g_lastFrame = 0;      // the last frame the page ran
PortLine g_value[8], g_metals, g_start, g_weak, g_boss, g_found[kRows], g_original[kRows], g_place, g_countLine;

std::string percent(int n) { return "+/- " + std::to_string(n) + " %"; }

std::string option_value(int row, const randomizer::Options& o, s16& color) {
    color = 0;
    const char* unchanged = pick("Unchanged", "Inchangé", "Unverändert");
    switch (row) {
    case 0: return run_code::active();
    case 1: {
        const int p = randomizer::preset_of(o);
        static const char* const presets[3][3] = {
            {"Light", "Léger", "Leicht"}, {"Standard", "Standard", "Standard"}, {"Chaos", "Chaos", "Chaos"}};
        const char* name = p >= 0 && p < 3 ? pick(presets[p][0], presets[p][1], presets[p][2])
                                           : pick("Custom", "Personnalisé", "Eigene Wahl");
        return std::to_string(o.seed) + " (" + name + ")";
    }
    case 2:
        if (!o.chests) break;
        if (o.chestColors == randomizer::kColorsContents)
            return o.chestsByChapter ? pick("Colour of contents, nearby", "Couleur du contenu, chapitres voisins",
                                            "Farbe des Inhalts, nahe Kapitel")
                                     : pick("Shuffled, colour of contents", "Mélangés, couleur du contenu",
                                            "Gemischt, Farbe des Inhalts");
        if (o.chestColors)
            return o.chestsByChapter ? pick("By colour, nearby chapters", "Par couleur, chapitres voisins",
                                            "Nach Farbe, nahe Kapitel")
                                     : pick("Shuffled by colour", "Mélangés par couleur", "Nach Farbe gemischt");
        return o.chestsByChapter ? pick("Shuffled, nearby chapters", "Mélangés, chapitres voisins",
                                        "Gemischt, nahe Kapitel")
                                 : pick("Shuffled", "Mélangés", "Gemischt");
    case 3: {
        const char* stock = pick("New stock", "Nouveaux articles", "Neues Sortiment");
        if (o.prices <= 0) {
            if (!o.shops) break;
            return stock;
        }
        return (o.shops ? std::string(stock) + ", " : std::string(pick("Prices ", "Prix ", "Preise "))) +
               percent(randomizer::kPriceVariance[std::clamp(o.prices, 0, 3)]);
    }
    case 4:
        if (!o.drops) break;
        return pick("Shuffled", "Mélangé", "Gemischt");
    case 5:
        if (o.encounters <= randomizer::kEncountersOff) break;
        if (o.encounters == randomizer::kEncountersLevel)
            return pick("Similar strength", "Force similaire", "Ähnliche Stärke");
        return o.encounters == randomizer::kEncountersChapter
                   ? pick("Same chapter", "Même chapitre", "Gleiches Kapitel")
                   : pick("Nearby chapters", "Chap. voisins", "Nahe Kapitel");
    case 6:
        if (o.weaponStats == randomizer::kWeaponsOff) break;
        if (o.weaponStats == randomizer::kWeaponsShuffled)
            return pick("Shuffled", "Mélangées", "Gemischt");
        return percent(randomizer::weapon_variance(o.weaponStats));
    case 7:
    case 8: {
        const int range = randomizer::value_variance(row == 7 ? o.subWeapons : o.forceMetals);
        if (range <= 0) break;
        return percent(range);
    }
    case 9:
        if (o.startEquipment == randomizer::kStartOff) break;
        return o.startEquipment == randomizer::kStartSimilar ? pick("Similar", "Similaire", "Ähnlich")
                                                             : pick("Any", "Au hasard", "Beliebig");
    case 10:
        if (o.weaknesses == randomizer::kWeaknessesOff) break;
        return o.weaknesses == randomizer::kWeaknessesElements ? pick("Other elements", "Autres éléments", "Andere Elemente")
                                                               : pick("Shuffled", "Mélangées", "Gemischt");
    case 11:
        if (o.bosses == randomizer::kBossesOff) break;
        return o.bosses == randomizer::kBossesSimilar ? pick("Similar", "Similaires", "Ähnlich")
                                                      : pick("Shuffled", "Mélangés", "Gemischt");
    default: break;
    }
    color = 7;
    return unchanged;
}

// The bars with two options: enemy drops and starting equipment, random battles and story bosses, weapon stats and
// weaknesses, sub weapons and Force Metals.
void draw_shared_bars(s16 dx, const randomizer::Options& o) {
    const auto part = [&](s16 ty, s16 x, s16 right, const PortText& name, int row, PortLine& value) {
        disp_port_text(static_cast<s16>(x + dx), ty, name, 1);
        s16 color = 0;
        value.set(option_value(row, o, color));
        draw_fit(static_cast<s16>(right + dx), ty, value, color, right - x - port_text_width(name) - 8,
                 TextAlign::kRight, "a value");
    };
    part(text_y(kDropRow), kNameX, kDropRight, kOptNames[kDropRow], kDropRow, g_value[kDropRow]);
    part(text_y(kDropRow), kStartX, kRight, kStartGear, 9, g_start);
    const s16 bossX = kBossX[port_language()];
    part(text_y(kBattleRow), kNameX, static_cast<s16>(bossX - 12), kOptNames[kBattleRow], kBattleRow, g_value[kBattleRow]);
    part(text_y(kBattleRow), bossX, kRight, kBosses, 11, g_boss);
    part(text_y(kStatsRow), kNameX, kStatsRight, kOptNames[kStatsRow], kStatsRow, g_value[kStatsRow]);
    part(text_y(kStatsRow), kWeakX, kRight, kWeaknesses, 10, g_weak);
    part(text_y(7), kNameX, kSubRight, kOptNames[7], 7, g_value[7]);
    part(text_y(7), kMetalX, kRight, kForceMetals, 8, g_metals);
}

void draw_summary(s16 dx) {
    const randomizer::Options& o = randomizer::active_options();
    for (int row = 0; row < 7; ++row) {
        if (row == kDropRow || row == kBattleRow || row == kStatsRow) continue;
        const s16 ty = text_y(row);
        disp_port_text(static_cast<s16>(kNameX + dx), ty, kOptNames[row], 1);
        s16 color = 0;
        g_value[row].set(option_value(row, o, color));
        const s32 name = kNameX + port_text_width(kOptNames[row]) + 16;
        const bool wide = row == 0 || row == 2;  // (a run code can be long, and so can the boxes' options)
        const s32 room = kRight - (wide ? name : std::max<s32>(kValueLeft, name));
        draw_fit(static_cast<s16>(kRight + dx), ty, g_value[row], color, room, TextAlign::kRight, "a value");
    }
    draw_shared_bars(dx, o);
    if (o.bosses) disp_port_text(24, kBossNoteY, kBossNote, 0, 4, 16);
    if (g_asking) {
        disp_port_text(24, kNoteY, kAsk, 1);
    } else if (const int total = randomizer::boxes_shuffled(); total > 0) {
        char hint[96];
        std::snprintf(hint, sizeof(hint),
                      pick("{X}: Spoilers (boxes opened: %d / %d)", "{X} : Spoilers (coffres ouverts : %d / %d)",
                           "{X}: Spoiler (geöffnete Kisten: %d / %d)"),
                      static_cast<int>(randomizer::boxes_opened().size()), total);
        g_countLine.set(hint);
        draw_fit(24, kNoteY, g_countLine, 0, 592, TextAlign::kLeft, "the spoiler line");
    }
}

void draw_spoilers(u8* w, s16 dx) {
    const std::vector<randomizer::OpenedBox> boxes = randomizer::boxes_opened();
    const int count = static_cast<int>(boxes.size());
    g_cur = std::clamp(g_cur, 0, std::max(0, count - 1));
    if (g_cur < g_top) g_top = g_cur;
    if (g_cur >= g_top + kRows) g_top = g_cur - kRows + 1;
    g_top = std::clamp(g_top, 0, std::max(0, count - kRows));
    disp_port_text(static_cast<s16>(kNameX + dx), text_y(0), kHeadFound, 1);
    disp_port_text(static_cast<s16>(kRight + dx), text_y(0), kHeadOriginal, 1, 4, 24, TextAlign::kRight);
    const u32 pulse = static_cast<u32>(static_cast<s32>(at<s16>(w, 36))) | 0xFF000000u;  // (the game's cursor box)
    for (int r = 0; r < kRows && g_top + r < count; ++r) {
        const int index = g_top + r;
        const randomizer::OpenedBox& b = boxes[static_cast<size_t>(index)];
        const int bar = 1 + r;
        const s16 ty = text_y(bar);
        if (index == g_cur) draw_box(static_cast<s16>(30 + dx), static_cast<s16>(bar_y(bar) + 4), 24, pulse);
        g_found[r].set(item_name(b.item));
        draw_fit(static_cast<s16>(kNameX + dx), ty, g_found[r], 0, kItemRoom, TextAlign::kLeft, "an item");
        g_original[r].set(item_name(b.original));
        draw_fit(static_cast<s16>(kRight + dx), ty, g_original[r], 7, kItemRoom, TextAlign::kRight, "an item");
    }
    if (!count) {
        disp_port_text(static_cast<s16>(kNameX + dx), text_y(1), kNoBox, 7);
        return;
    }
    char line[96];
    std::snprintf(line, sizeof(line), "%d/%d", g_cur + 1, count);
    g_countLine.set(line);
    disp_port_line(kFilterRight, 20, g_countLine, 0, 4, 24, TextAlign::kRight);
    // the cursor's box: its chapter and place (as the area banner names it)
    const randomizer::OpenedBox& b = boxes[static_cast<size_t>(g_cur)];
    std::string where = discord_presence::location(b.stage, b.area, port_language());
    if (where.empty()) where = discord_presence::location(b.stage, b.area, 0);
    char chapter[48];
    std::snprintf(chapter, sizeof(chapter), pick("Chapter %d: ", "Chapitre %d : ", "Kapitel %d: "), b.chapter);
    g_place.set(chapter + where);
    draw_fit(24, kNoteY, g_place, 4, 592, TextAlign::kLeft, "a place");
}

// The question and the view belong to one visit: a frame without the page (the menu closed by any
// way, the game left the randomized game) closes them, so every visit asks again.
void continuity() {
    const u32 now = host_frame_count();
    if (now != g_lastFrame && now != g_lastFrame + 1) {
        g_asking = false;
        g_spoilers = false;
    }
    g_lastFrame = now;
}

}  // namespace

const PortText kRandomizerTitle{{"Randomizer", "Randomizer", "Randomizer"}, 500};

bool randomizer_page_listed() { return randomizer::active(); }

void randomizer_page_draw(u8* w, s16 dx) {
    continuity();
    for (int row = 0; row < 8; ++row)
        disp_sprite(static_cast<s16>(kBarX + dx), bar_y(row), 622, 0xFFFFFFFF, 18, 5, nullptr);
    if (g_spoilers) draw_spoilers(w, dx);
    else draw_summary(dx);
}

void randomizer_page_input(u8* w) {
    continuity();
    const u32 trig = g_pad[0].trig;
    const u16 rep = g_pad[0].repeat;
    if (g_asking) {
        // A: yes; X or any other button of the page: no (B, L/R and Y are the book's)
        if (trig & BTN_A) {
            g_asking = false;
            g_spoilers = true;
            g_cur = g_top = 0;
            log_info("randomizer page: spoiler view opened (%zu boxes opened)", randomizer::boxes_opened().size());
            at<u16>(w, 40) = kSoundDecide;
        } else if (trig & (BTN_X | BTN_UP | BTN_DOWN | BTN_LEFT | BTN_RIGHT)) {
            g_asking = false;
            at<u16>(w, 40) = kSoundCancel;
        }
        return;
    }
    if (!g_spoilers) {
        if ((trig & BTN_X) && randomizer::boxes_shuffled() > 0) {
            g_asking = true;
            at<u16>(w, 40) = kSoundDecide;
        }
        return;
    }
    const int count = static_cast<int>(randomizer::boxes_opened().size());
    if (count > 1 && (rep & (BTN_UP | BTN_DOWN))) {
        g_cur = (g_cur + ((rep & BTN_UP) ? count - 1 : 1)) % count;  // (wraps, as the game's lists)
        at<u16>(w, 40) = kSoundCursor;
    } else if (count > 1 && (rep & (BTN_LEFT | BTN_RIGHT))) {
        const int next = std::clamp(g_cur + ((rep & BTN_LEFT) ? -kRows : kRows), 0, count - 1);
        if (next != g_cur) {
            g_cur = next;
            at<u16>(w, 40) = kSoundCursor;
        }
    }
}

void randomizer_page_leave() {
    g_asking = false;
    g_spoilers = false;
}

bool randomizer_page_back() {
    if (!g_asking && !g_spoilers) return false;
    g_asking = false;
    g_spoilers = false;
    return true;
}
