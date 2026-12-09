// port: the "Extras" entry of the field menu and its pages (setting pause_menu_extras, Gameplay tab).
//
// The field menu is the cockpit task (subwindow.cpp); its work (task + 24) holds the page in +52:
// 0..11 the game's pages, 12 the main list, whose entries 0..10 (filtered by four story flags) are
// the pages they open. The entry added here is id 13, the last one of the list, a page number the
// game never uses. Six hooks in the translated code (work/tools/fixups.py, need-file this one) take
// it in: subwin_main_menu and sw_set_menu append it to their lists (subwin_main_menu's list has one
// spare slot) and widen the scroll range, the list draws its label here, sw_disp_caption reads the
// entry under the cursor through pause_ext_entry_at (its list has no spare slot) and draws the
// caption here, and cockpit runs pause_ext_page for page 13. Choosing the entry takes the game's
// own way into a page: the left window slides out and sw_set_menu sets page 13. The page then
// behaves like the game's Help page: it slides in with Help's window row (row 13 of the slide table
// 0x80311F74 is no page row, so never sw_leftwin_move(w, 13, ...)), B goes back to the list with the
// cursor on the entry, Y closes the menu, and the sounds are the game's (cockpit plays +40).
//
// Extras is a book of pages (kPages): L and R turn the pages (the cursor sound), the bottom band
// shows "{L}/{R}: Page 2/4", and the page shown is kept while the program runs, so the book opens
// where it was left. A page that is not available yet (the Mettaur dispatch before chapter 4) stays
// in the book and shows a short note instead.
//
// With the setting off (and in automated runs without --pause-extras) every hook takes the game's
// own path, so the menu is the original one. The setting is read when the menu opens
// (pause_ext_latch, field.cpp): changing it in F1 while the menu is open takes effect next time.
// The cockpit work is only written the way the game's own pages write it (+1 close, +40 sound and
// the return to the list); the pages' own state lives here.
#include "game/menu/menu.h"

#include "common/log.h"
#include "game/field.h"
#include "game/game.h"
#include "game/mdlware.h"
#include "game/memory.h"
#include "game/port_text.h"
#include "platform/achievements.h"
#include "platform/difficulty.h"
#include "platform/dispatch.h"
#include "platform/host.h"
#include "platform/settings.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <set>
#include <string>

namespace {

bool g_on = false;     // the setting when the menu opened
bool g_fresh = true;   // the next page frame is the first one since the entry was chosen
int g_page = 0;        // the page shown (kept while the program runs: the book opens where it was left)

// ----------------------------------------------------------------- texts (E, F, G)

// (their room: a list row up to the scroll bar, the top band up to the game's "{B}: Back", the bottom
// band up to where the list page has its "{Z}" hint)
const PortText kLabel{{"Extras", "Bonus", "Extras"}, 170};  // the main list's row
const PortText kCaption{{"Show extras", "Visualiser les bonus", "Extras anzeigen"}, 500};

// The text of the game language (port_language: 0 English, 1 French, 2 German).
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

// Seconds as h:mm:ss (the game's play time look); hundredths: m:ss.cc below an hour.
std::string clock(double seconds, bool hundredths = false) {
    const long long total = static_cast<long long>(seconds);
    char buf[48];
    if (hundredths && total < 3600) {
        const int cs = static_cast<int>((seconds - static_cast<double>(total)) * 100.0);
        std::snprintf(buf, sizeof(buf), "%lld:%02lld%s%02d", total / 60, total % 60, pick(".", ",", ","), cs);
    } else {
        std::snprintf(buf, sizeof(buf), "%lld:%02lld:%02lld", total / 3600, total / 60 % 60, total % 60);
    }
    return buf;
}

// A PortLine wider than its place is named in the log once (a long German or French word).
void check_width(const PortLine& l, s32 room, const char* where) {
    static std::set<std::string> logged;
    const s32 w = codes_width(l.codes, l.count, 24);
    if (w > room && logged.insert(l.text).second)
        log_warn("pause extras: \"%s\" is %d pixels wide, %d more than its place (%s) has", l.text.c_str(), w,
                 w - room, where);
}

// ----------------------------------------------------------------- the book

struct Page {
    const PortText* title;           // the caption at the top left
    void (*draw)(u8* work, s16 dx);  // dx: the slide-in offset of the left window (0 once in place)
    void (*input)(u8* work);         // the page's own buttons (B, Y, L and R are the book's); may be null
    const PortText* (*closed)();     // while not available yet: the note shown instead; may be null
    void (*leave)();                 // the page is left (another page, the list, the menu closes); may be null
};

constexpr s16 kBarX = 23, kBarY = 65, kBarStep = 37;  // opt_w00 bars (pattern 622, 592x32), as the Options page
constexpr s16 kTextDy = 6;                            // a bar's text line
constexpr s16 kNoteY = 380, kFootY = 410;             // the bottom band: a page's line, the page indicator line

s16 bar_y(int row) { return static_cast<s16>(kBarY + kBarStep * row); }
void draw_bar(int row, s16 dx) { disp_sprite(static_cast<s16>(kBarX + dx), bar_y(row), 622, 0xFFFFFFFF, 18, 5, nullptr); }

// ------------------------------------------- options (settings.ini keys, saved as the F1 menu does)

// One row per setting, drawn like a row of the game's Options page: the name, a colon, and either
// the choices side by side (the chosen one in a box: blue, the cursor's row pulsing red) or the
// value between the page's blue arrows (they move while the row has the cursor). Up/Down move the
// cursor, Left/Right change the value (no wrap), each with the cursor sound, as on the game's page.
// A change goes into host_config() and is marked for settings.ini (settings::changed) like a
// change in the F1 menu, so it applies at once; the file is written when the page is left.
//
// More rows: one entry in kOptions (the battle info overlay's battle_info = off|hp|full is meant to
// come here as a choice row). The read-only rows of a custom difficulty follow the last row.
struct Option {
    const PortText* label;
    const PortText* help;               // the bottom band's line while the row has the cursor
    const char* key;                    // settings.ini
    const PortText* const* choices;     // the choices side by side; null: a value between arrows
    int choiceCount;
    int (*get)();                       // choices: the chosen one
    bool (*step)(int dir);              // -1 / +1: false when the value stays (at an end)
    std::string (*text)();              // arrows: the value shown
};

// battle_speed (1x, 1.5x, 2x, 3x as the F1 menu offers them)
constexpr int kBattlePercents[] = {100, 150, 200, 300};
const PortText kSpeed1{{"1x", "1x", "1x"}}, kSpeed15{{"1.5x", "1,5x", "1,5x"}}, kSpeed2{{"2x", "2x", "2x"}},
    kSpeed3{{"3x", "3x", "3x"}};
const PortText* const kBattleChoices[] = {&kSpeed1, &kSpeed15, &kSpeed2, &kSpeed3};
int battle_get() {
    const int p = host_config().battleSpeed;
    return p >= 300 ? 3 : p >= 200 ? 2 : p >= 150 ? 1 : 0;
}
bool battle_step(int dir) {
    const int i = std::clamp(battle_get() + dir, 0, 3);
    if (kBattlePercents[i] == host_config().battleSpeed) return false;
    host_config().battleSpeed = kBattlePercents[i];
    return true;
}

// text_speed
const PortText kTextNormal{{"Normal", "Normal", "Normal"}}, kTextFast{{"Fast", "Rapide", "Schnell"}},
    kTextInstant{{"Instant", "Immédiat", "Sofort"}};
const PortText* const kTextChoices[] = {&kTextNormal, &kTextFast, &kTextInstant};
int text_get() { return std::clamp(host_config().textSpeed, 0, 2); }
bool text_step(int dir) {
    const int i = std::clamp(text_get() + dir, 0, 2);
    if (i == host_config().textSpeed) return false;
    host_config().textSpeed = i;
    return true;
}

// encounter_rate: the F1 menu's steps; a value of settings.ini between two steps moves to the next one
constexpr int kRates[] = {0, 25, 50, 75, 100, 125, 150, 175, 200};
constexpr int kRateCount = static_cast<int>(sizeof(kRates) / sizeof(kRates[0]));
bool rate_step(int dir) {
    int& rate = host_config().encounterRate;
    int next = rate;
    if (dir > 0) {
        for (int r : kRates)
            if (r > rate) {
                next = r;
                break;
            }
    } else {
        for (int i = kRateCount - 1; i >= 0; --i)
            if (kRates[i] < rate) {
                next = kRates[i];
                break;
            }
    }
    if (next == rate) return false;
    rate = next;
    return true;
}
std::string rate_text() {
    const int rate = host_config().encounterRate;
    if (rate <= 0) return pick("Off", "Aucune", "Aus");
    std::string s = std::to_string(rate) + " %";
    if (rate == 100) s += pick(" (original)", " (original)", " (Original)");
    return s;
}

// difficulty: the three presets and custom (its four values are set in F1 and shown read-only here)
bool difficulty_step(int dir) {
    int& level = host_config().difficulty;
    const int next = std::clamp(level + dir, 0, 3);
    if (next == level) return false;
    level = next;
    return true;
}
std::string difficulty_text() {
    switch (std::clamp(host_config().difficulty, 0, 3)) {
    case difficulty::kEasy: return pick("Easy", "Facile", "Leicht");
    case difficulty::kHard: return pick("Hard", "Difficile", "Schwer");
    case difficulty::kCustom: return pick("Custom", "Personnalisée", "Eigene Werte");
    default: return pick("Normal (original)", "Normale (originale)", "Normal (Original)");
    }
}

// dispatch_notify (the game's own words of its Options page)
const PortText kOn{{"ON", "ACTIVÉ", "AN"}}, kOff{{"OFF", "DÉSACTIVÉ", "AUS"}};
const PortText* const kOnOff[] = {&kOn, &kOff};
int notify_get() { return host_config().dispatchNotify ? 0 : 1; }
bool notify_step(int dir) {
    const bool on = dir < 0;
    if (on == host_config().dispatchNotify) return false;
    host_config().dispatchNotify = on;
    return true;
}

const PortText kOptBattle{{"Battle speed", "Vitesse combat", "Kampftempo"}, 184};
const PortText kOptText{{"Text speed", "Vitesse texte", "Texttempo"}, 184};
const PortText kOptRate{{"Encounters", "Rencontres", "Zufallskämpfe"}, 184};
const PortText kOptLevel{{"Difficulty", "Difficulté", "Schwierigkeit"}, 184};
const PortText kOptNotify{{"Dispatch notice", "Alerte mission", "Einsatz-Hinweis"}, 184};
const PortText kHelpBattle{{"How fast battles run. Action Triggers stay at 1x.",
                            "Vitesse des combats, Action Trigger à 1x.",
                            "Tempo der Kämpfe. Action Trigger bleiben bei 1x."},
                           592};
const PortText kHelpText{{"How fast message windows write their text.", "Vitesse d'écriture des messages.",
                          "Wie schnell Nachrichten geschrieben werden."},
                         592};
const PortText kHelpRate{{"How often random battles start in the field.", "Fréquence des combats aléatoires.",
                          "Wie oft Zufallskämpfe im Gelände beginnen."},
                         592};
const PortText kHelpLevel{{"Enemy strength and battle rewards.", "Force des ennemis et gains des combats.",
                           "Stärke der Gegner und Belohnung der Kämpfe."},
                          592};
const PortText kHelpCustom{{"Custom: the values below are set in F1.", "Personnalisée : valeurs réglées dans F1.",
                            "Eigene Werte: werden in F1 eingestellt."},
                           592};
const PortText kHelpNotify{{"A notice when a Mettaur dispatch's time is over.",
                            "Avis quand une mission de Mettaur est terminée.",
                            "Hinweis, wenn eine Mettaur-Entsendung zurück ist."},
                           592};

const Option kOptions[] = {
    {&kOptBattle, &kHelpBattle, "battle_speed", kBattleChoices, 4, battle_get, battle_step, nullptr},
    {&kOptText, &kHelpText, "text_speed", kTextChoices, 3, text_get, text_step, nullptr},
    {&kOptRate, &kHelpRate, "encounter_rate", nullptr, 0, nullptr, rate_step, rate_text},
    {&kOptLevel, &kHelpLevel, "difficulty", nullptr, 0, nullptr, difficulty_step, difficulty_text},
    {&kOptNotify, &kHelpNotify, "dispatch_notify", kOnOff, 2, notify_get, notify_step, nullptr},
};
constexpr int kOptionCount = static_cast<int>(sizeof(kOptions) / sizeof(kOptions[0]));

const PortText kColon{{":", ":", ":"}};
const PortText kCustomEnemies{{"Enemies", "Ennemis", "Gegner"}, 184};
const PortText kCustomRewards{{"Rewards", "Gains", "Belohnung"}, 184};

int g_optRow = 0;       // the cursor's row (kept like the page)
int g_arrowTick = 0;    // the arrows' movement on the cursor's row (0..30, as the game's Options page)
PortLine g_optValue[kOptionCount];
PortLine g_customLine[2];

constexpr s16 kLabelX = 40, kColonX = 222, kValueLeft = 241, kValueRight = 581;
constexpr s16 kArrowLeftX = 247, kArrowRightX = 557, kArrowDy = 8;  // patterns 626 / 627 (24x18)

// A box of the game's option choices (patterns 631, 632, 633: 2 + 24 * n + 2 pixels wide, 24 high).
void draw_box(s16 x, s16 y, int middles, u32 color) {
    disp_sprite(x, y, 631, color, 18, 4, nullptr);
    for (int i = 0; i < middles; ++i) disp_sprite(static_cast<s16>(x + 2 + 24 * i), y, 632, color, 18, 4, nullptr);
    disp_sprite(static_cast<s16>(x + 2 + 24 * middles), y, 633, color, 18, 4, nullptr);
}

void options_draw(u8* w, s16 dx) {
    const u32 pulse = static_cast<u32>(static_cast<s32>(at<s16>(w, 36))) | 0xFF000000u;  // (the game's cursor box)
    const bool arrowsMove = !kOptions[g_optRow].choices;
    g_arrowTick = arrowsMove ? (g_arrowTick + 1) % 31 : 0;
    for (int r = 0; r < kOptionCount; ++r) {
        const Option& o = kOptions[r];
        const s16 y = bar_y(r), ty = static_cast<s16>(y + kTextDy);
        draw_bar(r, dx);
        disp_port_text(static_cast<s16>(kLabelX + dx), ty, *o.label);
        disp_port_text(static_cast<s16>(kColonX + dx), ty, kColon);
        if (o.choices) {
            // boxes 4 + 24 k wide, side by side between x 241 and 581
            const int middles = o.choiceCount >= 4 ? 3 : o.choiceCount == 3 ? 4 : 5;
            const s16 boxW = static_cast<s16>(4 + 24 * middles);
            const s16 step = static_cast<s16>(o.choiceCount >= 4 ? 88 : o.choiceCount == 3 ? 120 : 160);
            const s16 x0 = static_cast<s16>(kValueLeft + (kValueRight - kValueLeft - (step * (o.choiceCount - 1) + boxW)) / 2);
            const int chosen = o.get();
            for (int c = 0; c < o.choiceCount; ++c) {
                const s16 bx = static_cast<s16>(x0 + step * c + dx);
                if (c == chosen) draw_box(bx, static_cast<s16>(y + 5), middles, r == g_optRow ? pulse : 0xFFFFu);
                disp_port_text(static_cast<s16>(bx + boxW / 2), ty, *o.choices[c], 0, 4, 24, TextAlign::kCenter);
            }
        } else {
            const s16 move = static_cast<s16>(r == g_optRow ? g_arrowTick / 3 : 0);
            disp_sprite(static_cast<s16>(kArrowLeftX - move + dx), static_cast<s16>(y + kArrowDy), 626, 0xFFFFFFFF, 18, 5,
                        nullptr);
            disp_sprite(static_cast<s16>(kArrowRightX + move + dx), static_cast<s16>(y + kArrowDy), 627, 0xFFFFFFFF, 18,
                        5, nullptr);
            g_optValue[r].set(o.text());
            check_width(g_optValue[r], kArrowRightX - kArrowLeftX - 24 - 16, "an option's value");
            disp_port_line(static_cast<s16>((kArrowLeftX + 24 + kArrowRightX) / 2 + dx), ty, g_optValue[r], 0, 4, 24,
                           TextAlign::kCenter);
        }
    }
    // a custom difficulty: its four values, read-only (grey), set in F1
    const HostConfig& c = host_config();
    const bool custom = c.difficulty == difficulty::kCustom;
    if (custom) {
        char line[96];
        std::snprintf(line, sizeof(line), pick("LE %d %%   Damage %d %%", "EV %d %%   Dégâts %d %%", "LE %d %%   Schaden %d %%"),
                      c.customEnemyHp, c.customEnemyDamage);
        g_customLine[0].set(line);
        std::snprintf(line, sizeof(line), "EXP %d %%   Zenny %d %%", c.customExp, c.customZenny);
        g_customLine[1].set(line);
        const PortText* labels[2] = {&kCustomEnemies, &kCustomRewards};
        for (int i = 0; i < 2; ++i) {
            const int row = kOptionCount + i;
            const s16 ty = static_cast<s16>(bar_y(row) + kTextDy);
            draw_bar(row, dx);
            disp_port_text(static_cast<s16>(kLabelX + dx), ty, *labels[i], 7);
            disp_port_text(static_cast<s16>(kColonX + dx), ty, kColon, 7);
            check_width(g_customLine[i], kValueRight - kValueLeft, "a custom difficulty value");
            disp_port_line(static_cast<s16>((kValueLeft + kValueRight) / 2 + dx), ty, g_customLine[i], 7, 4, 24,
                           TextAlign::kCenter);
        }
    }
    const Option& cur = kOptions[g_optRow];
    const bool customHelp = custom && cur.step == difficulty_step;
    disp_port_text(24, kNoteY, customHelp ? kHelpCustom : *cur.help);
}

void options_input(u8* w) {
    const u16 rep = g_pad[0].repeat;
    if (rep & BTN_UP) {
        g_optRow = (g_optRow + kOptionCount - 1) % kOptionCount;
        g_arrowTick = 0;
        at<u16>(w, 40) = 0;  // cursor sound
    } else if (rep & BTN_DOWN) {
        g_optRow = (g_optRow + 1) % kOptionCount;
        g_arrowTick = 0;
        at<u16>(w, 40) = 0;
    } else if (rep & (BTN_LEFT | BTN_RIGHT)) {
        const Option& o = kOptions[g_optRow];
        if (o.step((rep & BTN_LEFT) ? -1 : 1)) {
            settings::changed(o.key);
            log_info("pause extras: %s=%s (field menu)", o.key, settings::get(o.key).c_str());
            at<u16>(w, 40) = 0;
        }
    }
}

// settings.ini is written when the page is left, as the F1 menu writes it when it closes (never in
// automated runs but --test-save ones).
void options_leave() {
    if (!settings::dirty()) return;
    std::string error;
    if (!settings::save(error)) log_warn("%s", error.c_str());
}

const PortText kOptionsTitle{{"More options", "Autres options", "Weitere Optionen"}, 500};

// ------------------------------------------- statistics and records (platform/achievements.h)

// Eight bars each: a name and its value, as achievements.cpp counts them (save/achievements.json).
// Chapters never played and records not set yet show in grey.
const PortText kStatTitle{{"Statistics", "Statistiques", "Statistik"}, 500};
const PortText kRecordTitle{{"Chapters and records", "Chapitres et records", "Kapitel und Rekorde"}, 500};
const PortText kStatNames[8] = {
    {{"Time played", "Temps de jeu", "Spielzeit"}, 380},
    {{"Battles won / fought", "Combats gagnés / livrés", "Kämpfe gewonnen / gesamt"}, 380},
    {{"Enemies defeated", "Ennemis vaincus", "Besiegte Gegner"}, 380},
    {{"Bosses defeated", "Boss vaincus", "Besiegte Bosse"}, 380},
    {{"Action Triggers", "Action Triggers", "Action Trigger"}, 380},
    {{"Zenny earned / spent", "Zenny gagnés / dépensés", "Zenny erhalten / ausgegeben"}, 380},
    {{"Force Metals found", "Métaux de force trouvés", "Gefundene Kraftmetalle"}, 380},
    {{"Distance walked", "Distance parcourue", "Zurückgelegte Strecke"}, 380},
};
const PortText kRecordNames[3] = {
    {{"Achievements", "Succès", "Erfolge"}, 380},
    {{"Fastest boss victory", "Boss vaincu le plus vite", "Schnellster Bosssieg"}, 380},
    {{"Games cleared", "Parties terminées", "Durchgespielt"}, 380},
};
const PortText kNoteNoTracking{{"Not counted: achievements are off in F1.", "Non compté : succès désactivés dans F1.",
                                "Nicht gezählt: Erfolge sind in F1 aus."},
                               592};
const PortText kNoteCheat{{"Nothing is counted while a cheat is on.", "Rien n'est compté avec un cheat actif.",
                           "Mit einem Cheat wird nichts gezählt."},
                          592};
constexpr s16 kNameX = 40, kValueX = 600;

PortLine g_statValue[8];
PortLine g_chapterName[10], g_chapterTime[10];
PortLine g_recordValue[3];

void value_row(int row, const PortText& name, PortLine& value, const std::string& text, s16 color, s16 dx) {
    const s16 ty = static_cast<s16>(bar_y(row) + kTextDy);
    draw_bar(row, dx);
    disp_port_text(static_cast<s16>(kNameX + dx), ty, name, color);
    value.set(text);
    disp_port_line(static_cast<s16>(kValueX + dx), ty, value, color, 4, 24, TextAlign::kRight);
    check_width(value, kValueX - kNameX - port_text_width(name) - 24, "a statistic");
}

void counting_note(const achievements::Summary& s) {
    if (!s.tracking) disp_port_text(24, kNoteY, kNoteNoTracking);
    else if (s.cheated) disp_port_text(24, kNoteY, kNoteCheat);
}

void stats_draw(u8*, s16 dx) {
    const achievements::Summary s = achievements::summary();
    const std::string of = " / ";
    char km[32];
    if (s.meters < 1000.0) std::snprintf(km, sizeof(km), "%s m", number(s.meters).c_str());
    else {
        std::snprintf(km, sizeof(km), "%.2f km", s.meters / 1000.0);
        if (port_language() != 0) std::replace(km, km + std::strlen(km), '.', ',');
    }
    const std::string values[8] = {
        clock(s.playSeconds),
        number(s.battlesWon) + of + number(s.battlesFought),
        number(s.enemies),
        number(s.bosses),
        number(s.actionTriggers),
        number(s.zennyEarned) + of + number(s.zennySpent),
        number(s.fmObtained) + of + number(s.fmKinds),
        km,
    };
    for (int i = 0; i < 8; ++i) value_row(i, kStatNames[i], g_statValue[i], values[i], 0, dx);
    counting_note(s);
}

// Chapters 1..5 on the left half of five bars, 6..10 on the right half, then the records.
void records_draw(u8*, s16 dx) {
    const achievements::Summary s = achievements::summary();
    for (int c = 1; c <= 10; ++c) {
        const int row = (c - 1) % 5;
        const s16 left = static_cast<s16>((c <= 5 ? kNameX : 330) + dx), right = static_cast<s16>((c <= 5 ? 300 : kValueX) + dx);
        const s16 ty = static_cast<s16>(bar_y(row) + kTextDy);
        if (c <= 5) draw_bar(row, dx);
        char name[48];
        if (c == 10) std::snprintf(name, sizeof(name), "%s", pick("Final chapter", "Chapitre final", "Finale"));
        else std::snprintf(name, sizeof(name), pick("Chapter %d", "Chapitre %d", "Kapitel %d"), c);
        const double t = s.chapterSeconds[c];
        const s16 color = t > 0 ? 0 : 7;
        g_chapterName[c - 1].set(name);
        g_chapterTime[c - 1].set(t > 0 ? clock(t) : "-:--:--");
        disp_port_line(left, ty, g_chapterName[c - 1], color);
        disp_port_line(right, ty, g_chapterTime[c - 1], color, 4, 24, TextAlign::kRight);
        check_width(g_chapterName[c - 1], 270 - codes_width(g_chapterTime[c - 1].codes, g_chapterTime[c - 1].count, 24) - 16,
                    "a chapter's name");
    }
    value_row(5, kRecordNames[0], g_recordValue[0], number(s.unlocked) + " / " + number(s.achievementCount), 0, dx);
    value_row(6, kRecordNames[1], g_recordValue[1], s.fastestBoss > 0 ? clock(s.fastestBoss, true) : "-",
              s.fastestBoss > 0 ? 0 : 7, dx);
    value_row(7, kRecordNames[2], g_recordValue[2], number(s.clears), 0, dx);
    counting_note(s);
}

// ------------------------------------------- the Mettaur dispatch (platform/dispatch.h reads it)

// One option bar per destination, as the game's dispatch menu lists them: the name (the game's own,
// dictionary namstage 1..8 of the loaded common archive, in the game language), a state word (the
// dispatch menu's own words, haken 24..26, which are not loaded in the field; "Explored" is ours, as
// the game only greys the name) and for units on their way the time left on the game's clock, which
// runs on while the menu is open. Units and results stay in the dispatch menu (and the F1 Game tab
// names the units). Before chapter 4, with every destination still locked, the page is closed.
const PortText kDispatchTitle{{"Dispatched units", "Unités déployées", "Entsandte Einheiten"}, 500};
const PortText kLocked{{"???", "???", "???"}};
const PortText kAvailable{{"Deployable", "Déployable", "Einsetzbar"}};
const PortText kAway{{"Deployed", "Déployée", "Im Einsatz"}};
const PortText kReturned{{"Returned", "Retournée", "Zurückgekehrt"}};
const PortText kExplored{{"Explored", "Explorée", "Erkundet"}};
const PortText kNoteBack{{"Their results wait at the Hunter Base.", "Leurs résultats attendent à la Base de chasse.",
                          "Die Ergebnisse warten in der Jägerbasis."},
                         592};
const PortText kNoteNone{{"No destination yet.", "Aucune destination pour l'instant.", "Noch kein Einsatzort."}, 592};
const PortText kNoteUnreadable{{"Not available right now.", "Indisponible pour le moment.", "Zurzeit nicht verfügbar."},
                               592};
const PortText kDispatchLater{{"Available from chapter 4 on.", "Disponible à partir du chapitre 4.",
                               "Ab Kapitel 4 verfügbar."},
                              592};

constexpr s16 kStateX = 300, kTimeRight = 600;
constexpr s32 kStageDic = 8;  // namstage

PortLine g_left[dispatch::kDestinations];  // the time left of each destination
bool g_overlapLogged = false;

// The destination's name is in the loaded dictionary (namstage, entry d + 1).
bool stage_name_loaded(int d) {
    const MesEntry& dic = g_dic[kStageDic];
    return dic.info && dic.codes && dic.count > d + 1 && dic.id == name2id("namstage");
}

const PortText* dispatch_closed() {
    if (!dispatch::readable() || g_scenario >= 4) return nullptr;
    const s32 now = dispatch::play_time();
    for (int d = 0; d < dispatch::kDestinations; ++d)
        if (dispatch::read(d, now).state != dispatch::State::Locked) return nullptr;
    return &kDispatchLater;
}

void dispatch_draw(u8*, s16 dx) {
    using dispatch::State;
    const bool readable = dispatch::readable();
    const s32 now = readable ? dispatch::play_time() : 0;
    dispatch::Entry entries[dispatch::kDestinations];
    bool any = false, back = false;
    s32 nameWidth = 0;
    for (int d = 0; d < dispatch::kDestinations; ++d) {
        if (readable) entries[d] = dispatch::read(d, now);
        else entries[d].state = State::Locked;
        const State st = entries[d].state;
        any = any || st != State::Locked;
        back = back || st == State::Over || st == State::Returned;
        if (st != State::Locked && stage_name_loaded(d)) nameWidth = std::max<s32>(nameWidth, get_dic2(kStageDic, static_cast<s16>(d + 1)));
    }
    // the state words start at x 300 unless a name reaches that far (none does in E, F or G)
    const s16 stateX = static_cast<s16>(std::max<s32>(kStateX, kNameX + nameWidth + 24));
    for (int d = 0; d < dispatch::kDestinations; ++d) {
        const dispatch::Entry& e = entries[d];
        const s16 y = bar_y(d), ty = static_cast<s16>(y + kTextDy);
        draw_bar(d, dx);
        const s16 nx = static_cast<s16>(kNameX + dx), sx = static_cast<s16>(stateX + dx);
        if (e.state == State::Locked) {
            disp_port_text(nx, ty, kLocked, 7);
            continue;
        }
        const s16 nameColor = e.state == State::Explored ? 7 : 0;  // (the game greys an explored destination)
        if (stage_name_loaded(d)) disp_dic2(nx, ty, kStageDic, d + 1, nameColor, 255, 4, 24, 24);
        switch (e.state) {
        case State::Explored: disp_port_text(sx, ty, kExplored, 7); break;
        case State::Available: disp_port_text(sx, ty, kAvailable, 1); break;
        case State::Away: {
            disp_port_text(sx, ty, kAway, 1);
            g_left[d].set(dispatch::clock_text(e.left, true));
            disp_port_line(static_cast<s16>(kTimeRight + dx), ty, g_left[d], 0, 4, 24, TextAlign::kRight);
            if (!g_overlapLogged &&
                stateX + port_text_width(kAway) + 12 > kTimeRight - codes_width(g_left[d].codes, g_left[d].count, 24)) {
                g_overlapLogged = true;
                log_warn("pause extras: the time left of destination %d meets its state word", d);
            }
            break;
        }
        case State::Over:  // (the game turns it to Returned when its dispatch menu opens)
        case State::Returned: disp_port_text(sx, ty, kReturned, 5); break;
        default: break;  // (a value the game never stores: the name alone)
        }
    }
    if (!readable) disp_port_text(24, kNoteY, kNoteUnreadable);
    else if (!any) disp_port_text(24, kNoteY, kNoteNone);
    else if (back) disp_port_text(24, kNoteY, kNoteBack);
}

// ------------------------------------------- the pages, in book order

const Page kPages[] = {
    {&kOptionsTitle, options_draw, options_input, nullptr, options_leave},
    {&kStatTitle, stats_draw, nullptr, nullptr, nullptr},
    {&kRecordTitle, records_draw, nullptr, nullptr, nullptr},
    {&kDispatchTitle, dispatch_draw, nullptr, dispatch_closed, nullptr},
};
constexpr int kPageCount = static_cast<int>(sizeof(kPages) / sizeof(kPages[0]));

PortLine g_pageLine;  // "{L}/{R}: Page 2/4"

// The entries the game's list shows: 7 plus the four that story flags add (subwin_main_menu).
s32 original_count() {
    return 7 + (check_flag(22) != 0) + (check_flag(1352) != 0) + (check_flag(1353) != 0) + (check_flag(1921) != 0);
}

// B: back to the main list, as the Help page does it (subwin_help_menu): the list slides in again
// with the cursor where it was.
void back_to_list(u8* w) {
    w[52] = 12;
    at<u16>(w, 28) = static_cast<u16>(-290);
    w[55] = 1;
    w[7] = 0;
    w[5] = 0;
    w[54] = 0;
    if (!w[381]) {
        w[376] = 0;
        w[377] = 0;
        w[378] = 0;
        w[379] = 0;
    }
    w[0] = 0;
    const u8* rect = gc<u8>(0x80311EE8) + 2 * (5 * 12);  // the main list's cursor rectangle
    at<u16>(w, 368) = mem<u16>(rect);
    at<u16>(w, 370) = mem<u16>(rect + 2);
    at<u16>(w, 372) = mem<u16>(rect + 4);
    at<u16>(w, 374) = mem<u16>(rect + 6);
    at<u32>(w, 8) = 0;
    at<u16>(w, 40) = 2;  // cancel sound
    g_fresh = true;
}

void leave_page() {
    if (kPages[g_page].leave) kPages[g_page].leave();
}

}  // namespace

void pause_ext_latch() {
    g_on = host_config().pauseMenuExtras;
    g_fresh = true;
}

bool pause_ext_on() { return g_on; }

s32 pause_ext_entry_at(s32 index, const u32* list) {
    if (g_on && index == original_count()) return kPauseExtEntry;
    return static_cast<s32>(list[index]);
}

bool pause_ext_label(s32 entry, s16 x, s16 y) {
    if (!g_on || entry != kPauseExtEntry) return false;
    disp_port_text(x, y, kLabel);  // (as disp_mes2(x, y, "subgamen", id + 1, 0, 255, 4, 24, 24))
    return true;
}

bool pause_ext_caption(s32 entry) {
    if (!g_on || entry != kPauseExtEntry) return false;
    disp_port_text(24, 20, kCaption);
    return true;
}

void pause_ext_page(task_st* t) {
    u8* w = &t->at<u8>(24);
    if (g_fresh) {
        g_fresh = false;
        g_arrowTick = 0;
    }
    disp_sprite(0, 0, 540, 0xFFFFFFFF, 18, -1, nullptr);   // top band
    disp_sprite(0, 368, 541, 0xFFFFFFFF, 18, 6, nullptr);  // bottom band
    sw_leftwin_move(w, 8, 12, 0);                          // slides in with Help's row: +28 from -290 to 24
    // the offset before the input: B (back_to_list) puts the window at -290 for the list's slide-in,
    // and the page's last frame stays where it was, as the game's Help page does
    const s16 dx = static_cast<s16>(at<s16>(w, 28) - 24);
    if (!w[1] && !w[55]) {                                 // not closing, in place
        const u32 trig = g_pad[0].trig;
        const Page& shown = kPages[g_page];
        if (trig & BTN_Y) {
            leave_page();
            w[1] = 100;  // close the menu
            at<u16>(w, 40) = 2;
        } else if (trig & BTN_B) {
            leave_page();
            back_to_list(w);
        } else if ((trig & (BTN_L | BTN_R)) && kPageCount > 1) {
            leave_page();
            g_page = (g_page + (trig & BTN_R ? 1 : kPageCount - 1)) % kPageCount;
            g_arrowTick = 0;
            at<u16>(w, 40) = 0;  // cursor sound
        } else if (shown.input && !(shown.closed && shown.closed())) {
            shown.input(w);
        }
    }
    const Page& page = kPages[g_page];
    if (const PortText* note = page.closed ? page.closed() : nullptr)
        disp_port_text(static_cast<s16>(320 + dx), 196, *note, 0, 4, 24, TextAlign::kCenter);
    else
        page.draw(w, dx);
    disp_port_text(24, 20, *page.title);
    // the game's "{B}: Back" (sw_disp_caption draws Help's for page 8, so not on the frame B leaves it)
    if (w[52] == kPauseExtEntry) disp_mes(528, 20, name2id("subgamen"), 360, 0, 255, 4);
    if (kPageCount > 1) {
        char line[64];
        std::snprintf(line, sizeof(line), pick("{L}/{R}: Page %d/%d", "{L}/{R}: Page %d/%d", "{L}/{R}: Seite %d/%d"),
                      g_page + 1, kPageCount);
        g_pageLine.set(line);
        disp_port_line(612, kFootY, g_pageLine, 0, 4, 24, TextAlign::kRight);
    }
}
