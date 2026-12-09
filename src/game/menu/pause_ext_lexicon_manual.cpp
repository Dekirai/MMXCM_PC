// port: the Extras book's page "Enemy lexicon" (pause_ext_manual.cpp, setting pause_menu_extras).
//
// The enemy lexicon of the F1 Extras tab (platform/lexicon.h: the enemy table of battle/b_enc.arc and
// the counts of save/lexicon.json) inside the game's field menu, in the game's font, words and
// language. It tells no more than the battle info overlay (battle_info=full) does: an enemy never met
// is "???", one met shows its name and counts, and only one defeated at least once shows its values.
// The page only reads: the counts are the lexicon's (counted in battles while achievements=1).
//
// List (the other pages' eight bars): bar 0 the column heads, bars 1..7 the enemies in the lexicon's
// order (its number, the game's name, met, defeated), the cursor in the Options page's choice box.
// Up/Down move (wrapping), Left/Right jump 7, X filters (all, met, defeated), A opens the cursor's
// enemy. The top band has the filter and the place in the list, the bottom band the totals.
// Details: bar 0 the number, name and kind (the game's own word, namcap 23 + kind), bar 1 level and
// life energy (at the difficulty set now), bar 2 fire, water and thunder (the damage factor, as the
// battle info colours it: orange weak, cyan resists, grey immune, green absorbs), bar 3 the status
// effects it is immune to (the game's words), bars 4..7 the two drops (as the game in play drops
// them) and the two items that can be stolen with their chances. Up/Down step through the enemies
// met in the list's order, B goes back to the list (the book asks lexicon_page_back first).
#include "game/menu/pause_ext_lexicon_manual.h"

#include "common/log.h"
#include "game/battle/battle.h"
#include "game/game.h"
#include "game/mdlware.h"
#include "game/memory.h"
#include "game/menu/menu.h"
#include "platform/discord_presence.h"
#include "platform/game_text.h"
#include "platform/host.h"
#include "platform/lexicon.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <set>
#include <string>
#include <vector>

using discord_presence::NameList;

namespace {

// ---- layout (the other pages' bars)
constexpr s16 kBarX = 23, kBarY = 65, kBarStep = 37, kTextDy = 6;
constexpr s16 kNoteY = 380;
constexpr int kRows = 7;                                   // list rows: bars 1..7
constexpr s16 kNumRight = 84, kNameX = 96;                 // a row: its number, the name
constexpr s16 kMetRight = 476, kDefRight = 600;            // the counts
constexpr s32 kNameRoom = 274;                             // the name up to the met column
constexpr s16 kFilterRight = 512;                          // the top band, before the game's "{B}: Back"
constexpr s16 kLeftX = 40, kHalfRight = 300, kHalfX = 330, kRight = 600;
constexpr s16 kItemX = 170, kRateRoom = 64;                // a drop: label, name, chance
constexpr s16 kThird = 186;                                // the elements: three per bar
constexpr s16 kSoundCursor = 0, kSoundDecide = 1, kSoundError = 3;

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
        log_warn("enemy lexicon page: %s is %d pixels wide, %d more than its place has", what.c_str(), width,
                 width - room);
}

s32 line_width(const PortLine& l, s32 size = 24) { return codes_width(l.codes, l.count, size); }

// A line at 24 pixels, or in the 16 pixel font (4 lower, as the objective page's long titles) when it
// is wider than `room` there.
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

// A whole number with the language's thousands separator (1,234 / 1 234 / 1.234).
std::string number(double v) {
    const long long n = std::llround(v);
    const std::string digits = std::to_string(n < 0 ? -n : n);
    const char* sep = pick(",", " ", ".");
    std::string out;
    for (size_t i = 0; i < digits.size(); ++i) {
        if (i && (digits.size() - i) % 3 == 0) out += sep;
        out += digits[i];
    }
    return n < 0 ? "-" + out : out;
}

// A name of the game's dictionaries in the game language (English when it has none there).
std::string game_word(NameList list, int index, const char* fallback) {
    const int lang = port_language();
    std::string n = discord_presence::game_name(list, index, lang);
    if (n.empty() && lang) n = discord_presence::game_name(list, index, 0);
    return n.empty() ? fallback : n;
}
std::string enemy_name(int id) { return game_word(NameList::kEnemies, id, "???"); }

const PortText kHeadName{{"Enemy", "Ennemi", "Gegner"}, 260};
const PortText kHeadMet{{"Met", "Vus", "Gesehen"}, 110};
const PortText kHeadDefeated{{"Defeated", "Vaincus", "Besiegt"}, 110};
const PortText kUnknown{{"???", "???", "???"}};
const PortText kNone{{"None", "Aucun", "Keine"}, 300};
const PortText kLevel{{"Level", "Niveau", "Level"}, 160};
const PortText kLife{{"Life energy", "Énergie vitale", "Lebensenergie"}, 180};
const PortText kDrops{{"Drops", "Butin", "Beute"}, kItemX - kLeftX - 12};
const PortText kSteal{{"Steal", "Vol", "Stehlen"}, kItemX - kLeftX - 12};
const PortText kHintDetails{{"{A}: Details", "{A} : Détails", "{A}: Details"}, 200};
const PortText kNoCounting{{"Counting is off (F1)", "Comptage désactivé (F1)", "Zählung aus (F1)"}, 280};
const PortText kLater{{"Details once defeated", "Détails après victoire", "Details nach einem Sieg"}, 300};
const PortText kUnreadable{{"Not available right now.", "Indisponible pour le moment.", "Zurzeit nicht verfügbar."},
                           592};
const PortText kEmpty[3] = {
    {{"No enemy.", "Aucun ennemi.", "Kein Gegner."}, 500},
    {{"No enemy met yet.", "Aucun ennemi rencontré.", "Noch keinem Gegner begegnet."}, 500},
    {{"No enemy defeated yet.", "Aucun ennemi vaincu.", "Noch kein Gegner besiegt."}, 500},
};

// The game's words (namcap) for the elements (9 Fire, 10 Water, 11 Thunder) and the status effects in
// the enemy table's order (17 Virus, 16 Bind, 15 Freeze, 13 Berserk, 14 Blind, 12 DOA), with our
// fallbacks while the dictionaries cannot be read (as btl_info_manual.cpp).
const int kElementCaption[3] = {9, 10, 11};
const char* const kElementFallback[3] = {"Fire", "Water", "Thunder"};
const int kStatusCaption[6] = {17, 16, 15, 13, 14, 12};
const char* const kStatusFallback[6] = {"Virus", "Bind", "Freeze", "Berserk", "Blind", "DOA"};
const char* const kKindFallback[8] = {"Mechaniloid", "Preon", "Mettaur", "Beast", "Human", "Insect", "Energy", "Boss"};
constexpr int kKindCaption = 23;

// ---- state (kept while the program runs, like the other pages)
int g_filter = 0;       // 0 all, 1 met, 2 defeated
int g_id = -1;          // the cursor's enemy
int g_top = 0;          // the first row shown
bool g_details = false;  // the cursor's enemy is open
std::vector<int> g_list;  // the enemies the filter keeps
bool g_namesChecked[3] = {};

PortLine g_num[kRows], g_name[kRows], g_met[kRows], g_def[kRows], g_filterLine, g_total;
PortLine g_dNum, g_dName, g_dKind, g_dLevel, g_dLife, g_elemName[3], g_elemValue[3], g_status, g_item[4], g_rate[4],
    g_counts;

bool met(int id) { return lexicon::met_count(id) > 0 || lexicon::defeated(id) > 0; }
bool beaten(int id) { return lexicon::defeated(id) > 0; }

// The lexicon's number of enemy `id`: its place in the whole list, from 1.
int number_of(int id) {
    const std::vector<int>& all = lexicon::listed_enemies();
    const auto it = std::find(all.begin(), all.end(), id);
    return it == all.end() ? 0 : static_cast<int>(it - all.begin()) + 1;
}

void update_list() {
    g_list.clear();
    for (const int id : lexicon::listed_enemies())
        if (g_filter == 0 || (g_filter == 1 && met(id)) || (g_filter == 2 && beaten(id))) g_list.push_back(id);
}

int cursor() {
    for (int i = 0; i < static_cast<int>(g_list.size()); ++i)
        if (g_list[i] == g_id) return i;
    return -1;
}

// The cursor on row `index` of the list, the rows shown around it.
void place(int index) {
    const int count = static_cast<int>(g_list.size());
    if (!count) {
        g_details = false;
        return;
    }
    index = std::clamp(index, 0, count - 1);
    g_id = g_list[static_cast<size_t>(index)];
    if (index < g_top) g_top = index;
    if (index >= g_top + kRows) g_top = index - kRows + 1;
    g_top = std::clamp(g_top, 0, std::max(0, count - kRows));
}

// Once per language: how many names need the small font in the list (the log names any that do not
// fit even there).
void check_names() {
    const int lang = port_language();
    if (g_namesChecked[lang] || lexicon::listed_enemies().empty()) return;
    g_namesChecked[lang] = true;
    int small = 0, widest = 0;
    for (const int id : lexicon::listed_enemies()) {
        const std::vector<u16> c = game_text::encode(enemy_name(id));
        const s32 w = codes_width(c.data(), static_cast<s32>(c.size()), 24);
        widest = std::max<int>(widest, w);
        if (w > kNameRoom) {
            ++small;
            check_room(codes_width(c.data(), static_cast<s32>(c.size()), 16), kNameRoom,
                       "the name of enemy " + std::to_string(id));
        }
    }
    log_info("enemy lexicon page: %d enemies, the widest name %d pixels (%d), %d in the small font (language %d)",
             static_cast<int>(lexicon::listed_enemies().size()), widest, kNameRoom, small, lang);
}

// ---- the list

void draw_list(u8* w, s16 dx) {
    const u32 pulse = static_cast<u32>(static_cast<s32>(at<s16>(w, 36))) | 0xFF000000u;  // (the game's cursor box)
    disp_port_text(static_cast<s16>(kNameX + dx), text_y(0), kHeadName, 1);
    disp_port_text(static_cast<s16>(kMetRight + dx), text_y(0), kHeadMet, 1, 4, 24, TextAlign::kRight);
    disp_port_text(static_cast<s16>(kDefRight + dx), text_y(0), kHeadDefeated, 1, 4, 24, TextAlign::kRight);
    const int cur = cursor();
    const int count = static_cast<int>(g_list.size());
    for (int r = 0; r < kRows && g_top + r < count; ++r) {
        const int index = g_top + r, id = g_list[static_cast<size_t>(index)];
        const int bar = 1 + r;
        const s16 ty = text_y(bar);
        if (index == cur) draw_box(static_cast<s16>(30 + dx), static_cast<s16>(bar_y(bar) + 4), 24, pulse);
        const bool m = met(id);
        char num[16];
        std::snprintf(num, sizeof(num), "%03d", number_of(id));
        g_num[r].set(num);
        disp_port_line(static_cast<s16>(kNumRight + dx), ty, g_num[r], 7, 4, 24, TextAlign::kRight);
        if (!m) {
            disp_port_text(static_cast<s16>(kNameX + dx), ty, kUnknown, 7);
            continue;
        }
        lexicon::Entry e;
        const bool boss = lexicon::entry(id, e) && e.boss && beaten(id);
        g_name[r].set(enemy_name(id));
        draw_fit(static_cast<s16>(kNameX + dx), ty, g_name[r], boss ? 1 : 0, kNameRoom, TextAlign::kLeft, "the name");
        g_met[r].set(number(lexicon::met_count(id)));
        disp_port_line(static_cast<s16>(kMetRight + dx), ty, g_met[r], 0, 4, 24, TextAlign::kRight);
        g_def[r].set(number(lexicon::defeated(id)));
        disp_port_line(static_cast<s16>(kDefRight + dx), ty, g_def[r], beaten(id) ? 0 : 7, 4, 24, TextAlign::kRight);
    }
    if (!count) disp_port_text(static_cast<s16>(kNameX + dx), text_y(1), kEmpty[g_filter], 7);
    // the filter and the place in the top band
    const char* filter = g_filter == 0 ? pick("All", "Tous", "Alle")
                         : g_filter == 1 ? pick("Met", "Vus", "Gesehen")
                                         : pick("Defeated", "Vaincus", "Besiegt");
    char line[96];
    std::snprintf(line, sizeof(line), "{X}: %s %d/%d", filter, count ? cur + 1 : 0, count);
    g_filterLine.set(line);
    disp_port_line(kFilterRight, 20, g_filterLine, 0, 4, 24, TextAlign::kRight);
    // the totals in the bottom band, the button (or that nothing is counted) on the left
    int metKinds = 0, beatenKinds = 0;
    for (const int id : lexicon::listed_enemies()) {
        metKinds += met(id);
        beatenKinds += beaten(id);
    }
    const std::string total = std::to_string(lexicon::listed_enemies().size());
    g_total.set(std::string(pick("Met: ", "Vus : ", "Gesehen: ")) + std::to_string(metKinds) +
                pick("  Defeated: ", "  Vaincus : ", "  Besiegt: ") + std::to_string(beatenKinds) + " / " + total);
    disp_port_line(kRight, kNoteY, g_total, 0, 4, 24, TextAlign::kRight);
    const PortText& left = host_config().achievements ? kHintDetails : kNoCounting;
    disp_port_text(24, kNoteY, left, host_config().achievements ? 0 : 2);
    check_room(line_width(g_total) + port_text_width(left) + 24, kRight - 24, "the totals line \"" + g_total.text + "\"");
}

// ---- an enemy's details

std::string element_value(int level, s16& color) {
    const int pct = lexicon::element_percent(level);
    color = pct < 0 ? 5 : pct == 0 ? 7 : pct > 100 ? 2 : pct < 100 ? 4 : 0;
    if (pct < 0) return pick("Absorbs", "Absorbe", "Heilt");
    return std::to_string(pct) + " %";
}

std::string item_name(int code) {
    static const NameList lists[5] = {NameList::kItems, NameList::kWeapons, NameList::kForceMetals,
                                      NameList::kSubWeapons, NameList::kSpecialItems};
    const int kind = (code >> 16) & 0xF, index = code & 0xFFFF;
    return kind <= 4 ? game_word(lists[kind], index, "?") : "?";
}

// Bars 4..7: the drops (k 0, 1) and the steals (k 2, 3), each with its chance; "None" for a pair
// without any.
void draw_items(const lexicon::Entry& e, s16 dx) {
    for (int pair = 0; pair < 2; ++pair) {
        const int bar = 4 + 2 * pair;
        disp_port_text(static_cast<s16>(kLeftX + dx), text_y(bar), pair == 0 ? kDrops : kSteal);
        int row = 0;
        for (int k = 2 * pair; k < 2 * pair + 2; ++k) {
            if (e.rate[k] <= 0) continue;
            const s16 ty = text_y(bar + row);
            g_rate[k].set(std::to_string(e.rate[k]) + " %");
            disp_port_line(static_cast<s16>(kRight + dx), ty, g_rate[k], 0, 4, 24, TextAlign::kRight);
            g_item[k].set(item_name(e.item[k]));
            draw_fit(static_cast<s16>(kItemX + dx), ty, g_item[k], 0, kRight - kItemX - kRateRoom - 8, TextAlign::kLeft,
                     "an item name");
            ++row;
        }
        if (!row) disp_port_text(static_cast<s16>(kItemX + dx), text_y(bar), kNone, 7);
    }
}

void draw_details(s16 dx) {
    const int id = g_id;
    const bool known = beaten(id);
    lexicon::Entry e;
    const bool have = lexicon::entry(id, e);
    // bar 0: number, name, kind
    char num[16];
    std::snprintf(num, sizeof(num), "%03d", number_of(id));
    g_dNum.set(num);
    disp_port_line(static_cast<s16>(kNumRight + dx), text_y(0), g_dNum, 7, 4, 24, TextAlign::kRight);
    s32 kindWidth = 0;
    if (known && have) {
        const int kind = std::clamp(e.kind, 0, 7);
        g_dKind.set(game_word(NameList::kCaptions, kKindCaption + kind, kKindFallback[kind]));
        disp_port_line(static_cast<s16>(kRight + dx), text_y(0), g_dKind, 4, 4, 24, TextAlign::kRight);
        kindWidth = line_width(g_dKind) + 16;
    }
    g_dName.set(enemy_name(id));
    draw_fit(static_cast<s16>(kNameX + dx), text_y(0), g_dName, 1, kRight - kNameX - kindWidth, TextAlign::kLeft,
             "the name");
    // bar 1: level and life energy
    disp_port_text(static_cast<s16>(kLeftX + dx), text_y(1), kLevel, known ? 0 : 7);
    disp_port_text(static_cast<s16>(kHalfX + dx), text_y(1), kLife, known ? 0 : 7);
    if (known && have) {
        g_dLevel.set(std::to_string(e.level));
        g_dLife.set(number(e.life));
        disp_port_line(static_cast<s16>(kHalfRight + dx), text_y(1), g_dLevel, 0, 4, 24, TextAlign::kRight);
        disp_port_line(static_cast<s16>(kRight + dx), text_y(1), g_dLife, 0, 4, 24, TextAlign::kRight);
    } else {
        disp_port_text(static_cast<s16>(kHalfRight + dx), text_y(1), kUnknown, 7, 4, 24, TextAlign::kRight);
        disp_port_text(static_cast<s16>(kRight + dx), text_y(1), kUnknown, 7, 4, 24, TextAlign::kRight);
    }
    // bar 2: the elements, a third of the bar each: the name, then its factor (in the 16 pixel font
    // when it would reach the next third)
    for (int k = 0; k < 3; ++k) {
        const s16 x = static_cast<s16>(kLeftX + kThird * k);
        const s16 end = static_cast<s16>(k < 2 ? x + kThird - 16 : kRight);
        g_elemName[k].set(game_word(NameList::kCaptions, kElementCaption[k], kElementFallback[k]));
        disp_port_line(static_cast<s16>(x + dx), text_y(2), g_elemName[k], known ? 0 : 7);
        const s16 vx = static_cast<s16>(x + line_width(g_elemName[k]) + 12);
        if (known && have) {
            s16 color = 0;
            g_elemValue[k].set(element_value(e.element[k], color));
            draw_fit(static_cast<s16>(vx + dx), text_y(2), g_elemValue[k], color, end - vx, TextAlign::kLeft,
                     "an element's factor");
        } else {
            disp_port_text(static_cast<s16>(vx + dx), text_y(2), kUnknown, 7);
        }
    }
    // bar 3: the status effects it is immune to
    std::string status;
    if (known && have) {
        std::vector<std::string> immune;
        for (int k = 0; k < 6; ++k)
            if (e.status[k] >= 10) immune.push_back(game_word(NameList::kCaptions, kStatusCaption[k], kStatusFallback[k]));
        if (immune.size() == 6) {
            status = pick("Immune to all status effects", "Insensible à toutes les altérations",
                          "Immun gegen alle Statuseffekte");
        } else if (immune.empty()) {
            status = std::string("{c7}") + pick("No status immunities", "Aucune insensibilité aux altérations",
                                                "Gegen keinen Statuseffekt immun") + "{/c}";
        } else {
            status = std::string("{c7}") + pick("Immune:", "Insensible :", "Immun:") + "{/c} " + immune[0];
            for (size_t i = 1; i < immune.size(); ++i) status += ", " + immune[i];
        }
    } else {
        status = std::string("{c7}") + pick("Status effects: ???", "Altérations : ???", "Statuseffekte: ???") + "{/c}";
    }
    g_status.set(status);
    draw_fit(static_cast<s16>(kLeftX + dx), text_y(3), g_status, 0, kRight - kLeftX, TextAlign::kLeft, "the status line");
    // bars 4..7: drops and steals
    if (known && have) {
        draw_items(e, dx);
    } else {
        disp_port_text(static_cast<s16>(kLeftX + dx), text_y(4), kDrops, 7);
        disp_port_text(static_cast<s16>(kItemX + dx), text_y(4), kUnknown, 7);
        disp_port_text(static_cast<s16>(kLeftX + dx), text_y(6), kSteal, 7);
        disp_port_text(static_cast<s16>(kItemX + dx), text_y(6), kUnknown, 7);
    }
    // the bottom band: its counts (and, before a victory, that more shows then)
    g_counts.set(std::string(pick("Met: ", "Vus : ", "Gesehen: ")) + number(lexicon::met_count(id)) +
                 pick("  Defeated: ", "  Vaincus : ", "  Besiegt: ") + number(lexicon::defeated(id)));
    disp_port_line(24, kNoteY, g_counts);
    if (!known) {
        disp_port_text(kRight, kNoteY, kLater, 7, 4, 24, TextAlign::kRight);
        check_room(line_width(g_counts) + port_text_width(kLater) + 24, kRight - 24,
                   "the counts line \"" + g_counts.text + "\"");
    }
    // the place in the list in the top band
    char line[32];
    std::snprintf(line, sizeof(line), "%d/%d", cursor() + 1, static_cast<int>(g_list.size()));
    g_filterLine.set(line);
    disp_port_line(kFilterRight, 20, g_filterLine, 0, 4, 24, TextAlign::kRight);
}

}  // namespace

extern const PortText kLexiconTitle{{"Enemy lexicon", "Bestiaire", "Gegnerlexikon"}, 300};

const PortText* lexicon_page_closed() { return lexicon::listed_enemies().empty() ? &kUnreadable : nullptr; }

void lexicon_page_draw(u8* w, s16 dx) {
    check_names();
    update_list();
    int cur = cursor();
    if (cur < 0) {
        g_details = false;
        cur = 0;
    }
    place(cur);
    for (int row = 0; row < 8; ++row)
        disp_sprite(static_cast<s16>(kBarX + dx), bar_y(row), 622, 0xFFFFFFFF, 18, 5, nullptr);
    if (g_details && met(g_id)) draw_details(dx);
    else draw_list(w, dx);
}

void lexicon_page_input(u8* w) {
    update_list();
    const u32 trig = g_pad[0].trig;
    const u16 rep = g_pad[0].repeat;
    const int count = static_cast<int>(g_list.size());
    const int cur = std::max(0, cursor());
    if (g_details) {
        // Up/Down: the previous or next enemy met in the list's order (wrapping)
        if (count > 1 && (rep & (BTN_UP | BTN_DOWN))) {
            const int step = (rep & BTN_UP) ? count - 1 : 1;
            for (int i = 1, j = (cur + step) % count; i < count; ++i, j = (j + step) % count)
                if (met(g_list[static_cast<size_t>(j)])) {
                    place(j);
                    at<u16>(w, 40) = kSoundCursor;
                    break;
                }
        }
        return;
    }
    if (trig & BTN_X) {
        g_filter = (g_filter + 1) % 3;
        update_list();
        place(std::max(0, cursor()));
        at<u16>(w, 40) = kSoundCursor;
    } else if (trig & BTN_A) {
        if (count && met(g_id)) {
            g_details = true;
            at<u16>(w, 40) = kSoundDecide;
        } else {
            at<u16>(w, 40) = kSoundError;
        }
    } else if (count > 1 && (rep & (BTN_UP | BTN_DOWN))) {
        place((cur + ((rep & BTN_UP) ? count - 1 : 1)) % count);  // (wraps, as the game's lists)
        at<u16>(w, 40) = kSoundCursor;
    } else if (count > 1 && (rep & (BTN_LEFT | BTN_RIGHT))) {
        const int next = std::clamp(cur + ((rep & BTN_LEFT) ? -kRows : kRows), 0, count - 1);
        if (next != cur) {
            place(next);
            at<u16>(w, 40) = kSoundCursor;
        }
    }
}

void lexicon_page_leave() { g_details = false; }

bool lexicon_page_back() {
    if (!g_details) return false;
    g_details = false;
    return true;
}
