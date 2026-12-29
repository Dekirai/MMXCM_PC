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
// cursor on the entry (unless the page takes B a step back first: the enemy lexicon's details, the
// checklist's area), Y closes the menu (unless the page owns Y: the equipment sets store with it,
// the save slots save with it), and the sounds are the game's (cockpit plays +40).
//
// Extras is a book of pages (kPages): L and R turn the pages (the cursor sound; a page that is not
// listed now is skipped: the randomizer outside a randomized game), the bottom band shows
// "{L}/{R}: Page 2/11", and the page shown is kept while the program runs, so the book opens
// where it was left; the first page is the story's next objective (objective_manual.cpp). A page that is not available yet (the Mettaur dispatch before chapter 4, the
// Force Metal recipes before the generator) stays in the book and shows a short note instead.
//
// With the setting off (and in automated runs without --pause-extras) every hook takes the game's
// own path, so the menu is the original one. The setting is read when the menu opens
// (pause_ext_latch, field.cpp): changing it in F1 while the menu is open takes effect next time.
// The cockpit work is only written the way the game's own pages write it (+1 close, +40 sound and
// the return to the list); the pages' own state lives here.
#include "game/menu/menu.h"
#include "game/menu/menu_manual.h"

#include "common/log.h"
#include "game/battle/battle.h"
#include "game/field.h"
#include "game/game.h"
#include "game/mdlware.h"
#include "game/memory.h"
#include "game/menu/pause_ext_achievements_manual.h"
#include "game/menu/pause_ext_equip_manual.h"
#include "game/menu/pause_ext_lexicon_manual.h"
#include "game/menu/pause_ext_randomizer_manual.h"
#include "game/menu/pause_ext_slots_manual.h"
#include "game/port_text.h"
#include "platform/achievements.h"
#include "platform/challenge.h"
#include "platform/difficulty.h"
#include "platform/dispatch.h"
#include "platform/host.h"
#include "platform/level_limit.h"
#include "platform/ngplus_enemies.h"
#include "platform/party_options.h"
#include "platform/quicksave.h"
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
// (what the book holds, first of all the save slots, which nothing else in the menu points to)
const PortText kCaption{{"Save slots, options, exit game and more", "Sauvegardes, options, quitter le jeu, etc.",
                         "Spielstände, Optionen, Spiel beenden usw."},
                        500};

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

// The same for text of the game's dictionaries or our fixed texts: `what` names it in the log.
void check_room(s32 width, s32 room, const std::string& what) {
    static std::set<std::string> logged;
    if (width > room && logged.insert(what).second)
        log_warn("pause extras: %s is %d pixels wide, %d more than its place has", what.c_str(), width, width - room);
}

// ----------------------------------------------------------------- the book

struct Page {
    const PortText* title;           // the caption at the top left
    void (*draw)(u8* work, s16 dx);  // dx: the slide-in offset of the left window (0 once in place)
    void (*input)(u8* work);         // the page's own buttons (B, L, R and Y are the book's, Y unless ownsY); may be null
    const PortText* (*closed)();     // while not available yet: the note shown instead; may be null
    void (*leave)();                 // the page is left (another page, the list, the menu closes); may be null
    bool ownsY = false;              // Y is the page's (the equipment sets store with it), not the book's close
    bool (*back)() = nullptr;        // B: the page's own step back first (true: taken, a details view); may be null
    bool (*listed)() = nullptr;      // the page is in the book now (the randomizer: a randomized game); null: always
};

constexpr s16 kBarX = 23, kBarY = 65, kBarStep = 37;  // opt_w00 bars (pattern 622, 592x32), as the Options page
constexpr s16 kTextDy = 6;                            // a bar's text line
constexpr s16 kNoteY = 380, kFootY = 418;             // the bottom band: a page's line, the page indicator line
constexpr s16 kCaptionY = 372;                        // a game caption of up to two lines (the recipes)

s16 bar_y(int row) { return static_cast<s16>(kBarY + kBarStep * row); }
void draw_bar(int row, s16 dx) { disp_sprite(static_cast<s16>(kBarX + dx), bar_y(row), 622, 0xFFFFFFFF, 18, 5, nullptr); }

// ------------------------------------------- options (settings.ini keys, saved as the F1 menu does)

// One row per setting, drawn like a row of the game's Options page: the name, a colon, and either
// the choices side by side (the chosen one in a box: blue, the cursor's row pulsing red) or the
// value between the page's blue arrows (they move while the row has the cursor). Up/Down move the
// cursor, Left/Right change the value (no wrap), each with the cursor sound, as on the game's page.
// A change goes into host_config() and is marked for settings.ini (settings::changed) like a
// change in the F1 menu, so it applies at once; the file is written when the page is left. An option a
// rule of the challenge run in play fixes is grey and gives the buzzer (fixed_by_challenge).
//
// Three pages of them: "More options" (kOptions: battles, text, enemy info and whom it shows, Action
// Triggers, walking, the party, encounters, difficulty; the read-only rows of a custom difficulty
// follow its last row),
// "Auto battle" (kAutoOptions: its mode and boss battles) and "Hints and markers" (kHintOptions:
// notices, the load recap, the minimap's chest markers). More rows: one entry in any list; a page
// whose bars do not fit at the other pages' step gets closer bars (opt_step: 34 pixels, 2 between the
// 32 high bars), and one with more than nine scrolls with the cursor (OptionPage::scroll; the top band
// then says "1-9/10").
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

// battle_info (off, life energy, life energy and weak points: btl_info_manual.cpp); a value between
// arrows, as the three names are too wide for the choice boxes in German and French
bool info_step(int dir) {
    int& mode = host_config().battleInfo;
    const int next = std::clamp(mode + dir, 0, 2);
    if (next == mode) return false;
    mode = next;
    return true;
}
std::string info_text() {
    switch (std::clamp(host_config().battleInfo, 0, 2)) {
    case 1: return pick("Life energy", "Énergie vitale", "Lebensenergie");
    case 2: return pick("LE and weak points", "EV et faiblesses", "LE und Schwächen");
    default: return pick("Off", "Désactivées", "Aus");
    }
}

// battle_info_enemies (target / all: btl_info_manual.cpp)
const PortText kWhoTarget{{"Target", "Cible", "Ziel"}}, kWhoAll{{"All", "Tous", "Alle"}};
const PortText* const kWhoChoices[] = {&kWhoTarget, &kWhoAll};
int who_get() { return host_config().battleInfoAll ? 1 : 0; }
bool who_step(int dir) {
    const int all = dir > 0 ? 1 : 0;
    if (all == host_config().battleInfoAll) return false;
    host_config().battleInfoAll = all;
    return true;
}

// walk_speed (1x, 1.5x, 2x; field.cpp walk_speed: the original speed where a clock, a guard or an alarm runs)
constexpr int kWalkPercents[] = {100, 150, 200};
const PortText* const kWalkChoices[] = {&kSpeed1, &kSpeed15, &kSpeed2};
int walk_get() {
    const int p = host_config().walkSpeed;
    return p >= 200 ? 2 : p >= 150 ? 1 : 0;
}
bool walk_step(int dir) {
    const int i = std::clamp(walk_get() + dir, 0, 2);
    if (kWalkPercents[i] == host_config().walkSpeed) return false;
    host_config().walkSpeed = kWalkPercents[i];
    return true;
}

// action_trigger_time (1x, 1.5x, 2x: btl_trigger_time_manual.cpp)
int trigger_get() {
    const int p = host_config().actionTriggerTime;
    return p >= 200 ? 2 : p >= 150 ? 1 : 0;
}
bool trigger_step(int dir) {
    const int i = std::clamp(trigger_get() + dir, 0, 2);
    if (kWalkPercents[i] == host_config().actionTriggerTime) return false;
    host_config().actionTriggerTime = kWalkPercents[i];
    return true;
}

// battle_fighters (3, 2, 1: platform/party_options.h)
const PortText kFight3{{"3", "3", "3"}}, kFight2{{"2", "2", "2"}}, kFight1{{"1", "1", "1"}};
const PortText* const kFighterChoices[] = {&kFight3, &kFight2, &kFight1};
int fighters_get() { return 3 - std::clamp(challenge::battle_fighters(), 1, 3); }  // (the value in force)
bool fighters_step(int dir) {
    const int i = std::clamp(fighters_get() + dir, 0, 2);
    if (3 - i == host_config().battleFighters) return false;
    host_config().battleFighters = 3 - i;
    return true;
}

// spider_stays (party_options.h: he joins or leaves once the menu is closed)
const PortText kSpiderLeaves{{"Leaves", "Part", "Geht"}}, kSpiderStays{{"Stays", "Reste", "Bleibt"}};
const PortText* const kSpiderChoices[] = {&kSpiderLeaves, &kSpiderStays};
constexpr int kSpider = 2;
int spider_get() { return host_config().spiderStays || challenge::solo_fighter() == kSpider ? 1 : 0; }  // (the value in force)
bool spider_step(int dir) {
    const bool on = dir > 0;
    if (on == host_config().spiderStays) return false;
    host_config().spiderStays = on;
    party_options::spider_switched();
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
    const int rate = challenge::encounter_rate();  // (the value in force)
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

// load_recap (on / off, the game's own words as the dispatch notice)
int recap_get() { return host_config().loadRecap ? 0 : 1; }
bool recap_step(int dir) {
    const bool on = dir < 0;
    if (on == host_config().loadRecap) return false;
    host_config().loadRecap = on;
    return true;
}

const PortText kOptBattle{{"Battle speed", "Vitesse combat", "Kampftempo"}, 184};
const PortText kOptText{{"Text speed", "Vitesse texte", "Texttempo"}, 184};
const PortText kOptInfo{{"Enemy info", "Infos ennemis", "Gegner-Infos"}, 184};
const PortText kOptWho{{"Info for", "Infos pour", "Infos für"}, 184};
const PortText kOptTrigger{{"Trigger time", "Temps Trigger", "Trigger-Zeit"}, 184};
const PortText kOptWalk{{"Walking speed", "Vitesse marche", "Gehtempo"}, 184};
const PortText kOptFighters{{"Fighters", "Combattants", "Kämpfer"}, 184};
const PortText kOptSpider{{"Spider", "Spider", "Spider"}, 184};
const PortText kOptRate{{"Encounters", "Rencontres", "Zufallskämpfe"}, 184};
const PortText kOptLevel{{"Difficulty", "Difficulté", "Schwierigkeit"}, 184};
const PortText kOptNotify{{"Dispatch notice", "Alerte mission", "Einsatz-Hinweis"}, 184};
const PortText kOptRecap{{"Load recap", "Récapitulatif", "Lade-Rückblick"}, 184};
const PortText kHelpBattle{{"How fast battles run. Timed presses stay at 1x.",
                            "Vitesse des combats, saisies minutées à 1x.",
                            "Kampftempo. Eingaben auf Zeit bleiben bei 1x."},
                           592};
const PortText kHelpTrigger{{"More time for the presses of Action Triggers.",
                             "Plus de temps pour les Action Triggers.",
                             "Mehr Zeit für die Eingaben der Action Trigger."},
                            592};
// (the boss rush keeps no best times with it on: bossrush.cpp)
const PortText kHelpTriggerOn{{"Same best result. Boss rush: no best times.",
                               "Même maximum. Boss rush : pas de meilleur temps.",
                               "Gleiches Maximum. Boss-Rush: keine Bestzeiten."},
                              592};
const PortText kHelpText{{"How fast message windows write their text.", "Vitesse d'écriture des messages.",
                          "Wie schnell Nachrichten geschrieben werden."},
                         592};
const PortText kHelpInfo{{"Shown under the enemies in battles.", "Affichées sous les ennemis en combat.",
                          "Im Kampf unter den Gegnern angezeigt."},
                         592};
const PortText kHelpWho{{"Target: the enemy aimed at. All: every enemy.",
                         "Cible : l'ennemi visé. Tous : chaque ennemi.",
                         "Ziel: anvisierter Gegner. Alle: jeder Gegner."},
                        592};
// (battle_info=full shows ??? for enemy types never defeated: the enemy lexicon's count)
const PortText kHelpInfoFull{{"Weak points: only enemies defeated before.",
                              "Faiblesses : ennemis déjà vaincus seulement.",
                              "Schwächen nur bei schon besiegten Gegnern."},
                             592};
const PortText kHelpWalk{{"X walks faster, but not at alarms and countdowns.",
                          "X va plus vite, sauf alarme et compte à rebours.",
                          "X geht schneller, außer bei Alarm und Countdown."},
                         592};
// (the menu was opened where the original speed holds: field.cpp walk_speed_timed)
const PortText kHelpWalkHeld{{"Original speed here: this section is timed.",
                              "Vitesse d'origine ici : cette section est minutée.",
                              "Hier gilt das Originaltempo: Abschnitt auf Zeit."},
                             592};
const PortText kHelpFighters{{"How many fight: the first ones of the party.",
                              "Combien combattent : les premiers de l'équipe.",
                              "Wie viele kämpfen: die Ersten im Team."},
                             592};
const PortText kHelpFightersFew{{"No Rotation, no Final Strike, EXP for fighters only.",
                                 "Sans Rotation ni Final Strike, EXP aux combattants.",
                                 "Ohne Rotation und Final Strike, EXP nur für Kämpfer."},
                                592};
const PortText kHelpSpider{{"After chapter 6: he leaves (original) or stays.",
                            "Après le chapitre 6, il part (original) ou reste.",
                            "Nach Kapitel 6 geht er (Original) oder bleibt."},
                           592};
const PortText kHelpSpiderJoins{{"Spider joins as soon as the menu is closed.",
                                 "Spider revient dès que le menu est fermé.",
                                 "Spider kommt, sobald das Menü geschlossen ist."},
                                592};
const PortText kHelpSpiderGoes{{"Spider leaves as soon as the menu is closed.",
                                "Spider part dès que le menu est fermé.",
                                "Spider geht, sobald das Menü geschlossen ist."},
                               592};
// (a save that has him keeps him at Leaves)
const PortText kHelpSpiderKept{{"In this save. To remove him: Stays, then Leaves.",
                                "Présent dans la partie. L'ôter : Reste, puis Part.",
                                "Im Spielstand dabei. Entfernen: Bleibt, dann Geht."},
                               592};
// (below 100 % a challenge run counts as easier than Normal: challenge.cpp)
const PortText kHelpRate{{"Random battles. Below 100 %: no challenge badges.",
                          "Combats aléatoires. Sous 100 % : défis sans badge.",
                          "Häufigkeit. Unter 100 %: Challenge ohne Abzeichen."},
                         592};
const PortText kHelpRateBelow{{"Below 100 %: a challenge run earns no badges.",
                               "Sous 100 %, un défi ne rapporte aucun badge.",
                               "Unter 100 % bringt eine Challenge keine Abzeichen."},
                              592};
// (a rule of the challenge run in play fixes the setting: challenge.h)
const PortText kHelpFightersFixed{{"Fixed by the challenge: Solo battles.", "Fixé par le défi : Combats en solo.",
                                   "Vorgabe der Challenge: Solokämpfe."},
                                  592};
// (Solo battles with a chosen character)
const PortText kHelpFighterFixed{{"Challenge: the chosen character fights alone.",
                                  "Défi : le personnage choisi combat en solo.",
                                  "Challenge: Die gewählte Figur kämpft allein."},
                                 592};
const PortText kHelpSpiderFixed{{"Challenge: Spider is your fighter and stays.",
                                 "Défi : Spider est votre combattant et reste.",
                                 "Challenge: Spider ist dein Kämpfer und bleibt."},
                                592};
const PortText kHelpRateFixed{{"Fixed by the challenge: No random battles.", "Fixé par le défi : Aucun combat aléatoire.",
                               "Vorgabe der Challenge: Keine Zufallskämpfe."},
                              592};
const PortText kHelpLevel{{"Enemy strength and battle rewards.", "Force des ennemis et gains des combats.",
                           "Stärke der Gegner und Belohnung der Kämpfe."},
                          592};
const PortText kHelpCustom{{"Custom: the values below are set in F1.", "Personnalisée : valeurs réglées dans F1.",
                            "Eigene Werte: werden in F1 eingestellt."},
                           592};
// (below 100 % enemy life energy or damage: no boss feat and no boss rush achievement, achievements.cpp)
const PortText kHelpEasier{{"Easier than Normal: no boss achievements.",
                            "Plus facile que Normale : pas de succès de boss.",
                            "Leichter als Normal: keine Boss-Erfolge."},
                           592};
const PortText kHelpCustomEasier{{"Set in F1. Easier: no boss achievements.",
                                  "Réglée dans F1. Plus facile : sans succès de boss.",
                                  "In F1 eingestellt. Leichter: keine Boss-Erfolge."},
                                 592};
// (a challenge run that can still earn badges: challenge::outlook)
const PortText kHelpLevelBadges{{"Like this the next battle costs the badges.",
                                 "Avec ces valeurs, un combat coûte les badges.",
                                 "So kostet der nächste Kampf die Abzeichen."},
                                592};
const PortText kHelpNotify{{"A notice when a Mettaur dispatch's time is over.",
                            "Avis quand une mission de Mettaur est terminée.",
                            "Hinweis, wenn eine Mettaur-Entsendung zurück ist."},
                           592};

const PortText kHelpRecap{{"After loading: chapter, place and next objective.",
                           "Après un chargement : chapitre, lieu et objectif.",
                           "Nach dem Laden: Kapitel, Ort und nächstes Ziel."},
                          592};

// chest_markers (on / off: chest_markers_manual.cpp)
int chests_get() { return host_config().chestMarkers ? 0 : 1; }
bool chests_step(int dir) {
    const bool on = dir < 0;
    if (on == host_config().chestMarkers) return false;
    host_config().chestMarkers = on;
    return true;
}
const PortText kOptChests{{"Chest markers", "Repères coffres", "Truhen-Anzeige"}, 184};

// challenge_select (on / off: the Challenges window after the title's New Game, game.cpp)
int challenges_get() { return host_config().challengeSelect ? 0 : 1; }
bool challenges_step(int dir) {
    const bool on = dir < 0;
    if (on == host_config().challengeSelect) return false;
    host_config().challengeSelect = on;
    return true;
}
const PortText kOptChallenges{{"Challenges", "Défis", "Challenges"}, 184};
const PortText kHelpChallenges{{"New Game first offers challenge rules.", "Nouvelle partie : propose des défis.",
                                "Neues Spiel bietet zuerst Challenges an."},
                               592};
const PortText kHelpChests{{"Minimap: unopened chests in their own colour.",
                            "Mini-carte : coffres fermés, dans leur couleur.",
                            "Minikarte: ungeöffnete Truhen in ihrer Farbe."},
                           592};

// auto_battle (off, attack, repeat: btl_auto_manual.cpp); a value between arrows like the enemy info,
// with a help line per value (the C stick turns it on in battle)
bool auto_step(int dir) {
    int& mode = host_config().autoBattle;
    const int next = std::clamp(mode + dir, 0, 2);
    if (next == mode) return false;
    mode = next;
    return true;
}
std::string auto_text() {
    switch (std::clamp(host_config().autoBattle, 0, 2)) {
    case 1: return pick("Attack", "Attaque", "Angriff");
    case 2: return pick("Repeat", "Répéter", "Wiederholen");
    default: return pick("Off", "Désactivé", "Aus");
    }
}
const PortText kOptAuto{{"Mode", "Mode", "Modus"}, 184};
const PortText kHelpAutoOff{{"Choose a mode, then press {C} in a battle.",
                             "Choisissez un mode, puis {C} en combat.",
                             "Modus wählen, dann im Kampf {C} drücken."},
                            592};
const PortText kHelpAutoAttack{{"{C} in battle: all attack the enemy at the cursor.",
                                "{C} en combat : tous attaquent l'ennemi visé.",
                                "{C} im Kampf: alle greifen den Gegner am Cursor an."},
                               592};
const PortText kHelpAutoRepeat{{"{C} in battle: all repeat their last command.",
                                "{C} en combat : chacun répète sa dernière action.",
                                "{C} im Kampf: jeder wiederholt den letzten Befehl."},
                               592};

// auto_battle_bosses (pause / continue)
const PortText kBossPause{{"Pause", "Pause", "Pause"}}, kBossContinue{{"Continue", "Continuer", "Weiter"}};
const PortText* const kBossChoices[] = {&kBossPause, &kBossContinue};
int bosses_get() { return host_config().autoBattleBosses ? 1 : 0; }
bool bosses_step(int dir) {
    const bool on = dir > 0;
    if (on == host_config().autoBattleBosses) return false;
    host_config().autoBattleBosses = on;
    return true;
}
const PortText kOptBosses{{"Boss battles", "Combats boss", "Bosskämpfe"}, 184};
const PortText kHelpBossPause{{"Auto battle pauses for bosses and below 30 % LE.",
                               "Pause contre les boss et sous 30 % d'EV.",
                               "Pausiert bei Bossen und unter 30 % LE."},
                              592};
const PortText kHelpBossContinue{{"Auto battle fights bosses, pauses below 30 % LE.",
                                  "Combat auto contre les boss, pause sous 30 % d'EV.",
                                  "Kämpft auch gegen Bosse, Pause unter 30 % LE."},
                                 592};

// ngplus_enemies (original, by the cycle, by the party's level): only listed while a New Game+ runs
bool enemies_step(int dir) {
    int& mode = host_config().ngplusEnemies;
    const int next = std::clamp(mode + dir, 0, ngplus_enemies::kModes - 1);
    if (next == mode) return false;
    mode = next;
    return true;
}
std::string enemies_text() {
    switch (host_config().ngplusEnemies) {
    case ngplus_enemies::kCycle: return pick("By cycle", "Selon le cycle", "Nach Durchgang");
    case ngplus_enemies::kLevel: return pick("By party level", "Selon l'équipe", "Nach Teamlevel");
    default: return pick("Original", "D'origine", "Original");
    }
}
const PortText kOptEnemies{{"NG+ enemies", "Ennemis NG+", "NG+-Gegner"}, 184};
const PortText kHelpEnemies{{"New Game+: the original enemies.", "Partie+ : les ennemis d'origine.", "Spiel+: die ursprünglichen Gegner."},
                            592};
const PortText kHelpEnemiesCycle{{"Next battle: from level 40, more each New Game+.",
                                  "Prochain combat : niv. 40, plus à chaque partie+.",
                                  "Nächster Kampf: ab Level 40, mehr je Spiel+."},
                                 592};
const PortText kHelpEnemiesLevel{{"Next battle: they grow with you. For high levels.",
                                  "Prochain combat : ils vous suivent (haut niveau).",
                                  "Nächster Kampf: sie wachsen mit. Für hohe Level."},
                                 592};

// ngplus_level_limit (99, 150: platform/level_limit.h): only listed while it means something
const PortText kLimitOriginal{{"99", "99", "99"}}, kLimitRaised{{"150", "150", "150"}};
const PortText* const kLimitChoices[] = {&kLimitOriginal, &kLimitRaised};
int limit_get() { return host_config().ngplusLevelLimit > level_limit::kOriginal ? 1 : 0; }
bool limit_step(int dir) {
    const int limit = dir > 0 ? level_limit::kRaised : level_limit::kOriginal;
    if (limit == host_config().ngplusLevelLimit) return false;
    host_config().ngplusLevelLimit = limit;
    return true;
}
const PortText kOptLimit{{"Level limit", "Niveau max.", "Levelgrenze"}, 184};
const PortText kHelpLimit{{"New Game+: up to level 99, as in the original.",
                           "Partie+ : niveau 99 maximum, comme l'original.",
                           "Spiel+: bis Level 99, wie im Original."},
                          592};
const PortText kHelpLimitRaised{{"Up to level 150. Best with stronger NG+ enemies.",
                                 "Niveau 150 max. Idéal avec des ennemis NG+ forts.",
                                 "Bis Level 150. Am besten mit starken NG+-Gegnern."},
                                592};

const Option kOptions[] = {
    {&kOptBattle, &kHelpBattle, "battle_speed", kBattleChoices, 4, battle_get, battle_step, nullptr},
    {&kOptText, &kHelpText, "text_speed", kTextChoices, 3, text_get, text_step, nullptr},
    {&kOptInfo, &kHelpInfo, "battle_info", nullptr, 0, nullptr, info_step, info_text},
    {&kOptWho, &kHelpWho, "battle_info_enemies", kWhoChoices, 2, who_get, who_step, nullptr},
    {&kOptTrigger, &kHelpTrigger, "action_trigger_time", kWalkChoices, 3, trigger_get, trigger_step, nullptr},
    {&kOptWalk, &kHelpWalk, "walk_speed", kWalkChoices, 3, walk_get, walk_step, nullptr},
    {&kOptFighters, &kHelpFighters, "battle_fighters", kFighterChoices, 3, fighters_get, fighters_step, nullptr},
    {&kOptSpider, &kHelpSpider, "spider_stays", kSpiderChoices, 2, spider_get, spider_step, nullptr},
    {&kOptEnemies, &kHelpEnemies, "ngplus_enemies", nullptr, 0, nullptr, enemies_step, enemies_text},
    {&kOptLimit, &kHelpLimit, "ngplus_level_limit", kLimitChoices, 2, limit_get, limit_step, nullptr},
    {&kOptRate, &kHelpRate, "encounter_rate", nullptr, 0, nullptr, rate_step, rate_text},
    {&kOptLevel, &kHelpLevel, "difficulty", nullptr, 0, nullptr, difficulty_step, difficulty_text},
};
const Option kAutoOptions[] = {
    {&kOptAuto, &kHelpAutoAttack, "auto_battle", nullptr, 0, nullptr, auto_step, auto_text},
    {&kOptBosses, &kHelpBossPause, "auto_battle_bosses", kBossChoices, 2, bosses_get, bosses_step, nullptr},
};
const Option kHintOptions[] = {
    {&kOptNotify, &kHelpNotify, "dispatch_notify", kOnOff, 2, notify_get, notify_step, nullptr},
    {&kOptRecap, &kHelpRecap, "load_recap", kOnOff, 2, recap_get, recap_step, nullptr},
    {&kOptChests, &kHelpChests, "chest_markers", kOnOff, 2, chests_get, chests_step, nullptr},
    {&kOptChallenges, &kHelpChallenges, "challenge_select", kOnOff, 2, challenges_get, challenges_step, nullptr},
};
constexpr int kOptionCount = static_cast<int>(sizeof(kOptions) / sizeof(kOptions[0]));
constexpr int kAutoCount = static_cast<int>(sizeof(kAutoOptions) / sizeof(kAutoOptions[0]));
constexpr int kHintCount = static_cast<int>(sizeof(kHintOptions) / sizeof(kHintOptions[0]));
constexpr int kMaxOptionRows = 12;
static_assert(kOptionCount <= kMaxOptionRows && kAutoCount <= kMaxOptionRows && kHintCount <= kMaxOptionRows);

// The bars shown end above the help line (y 380): the other pages' step while they fit (eight bars),
// 34 (2 pixels between the 32 high bars) for nine; more of them scroll.
constexpr int kOptionBars = 9;
constexpr s16 opt_step(int bars) { return bars <= 8 ? kBarStep : 34; }
static_assert(kBarY + opt_step(8) * 7 + 32 < kNoteY && kBarY + opt_step(kOptionBars) * (kOptionBars - 1) + 32 < kNoteY,
              "an options page's bars reach its help line");

// One page of option rows: its list, whether a custom difficulty's two rows follow it, its cursor
// (kept like the page), the values drawn between arrows and the first bar shown.
struct OptionPage {
    const Option* rows;
    int count;
    bool custom;
    int row;
    PortLine value[kMaxOptionRows];
    int top = 0;
    int bars() const { return count + (custom && host_config().difficulty == difficulty::kCustom ? 2 : 0); }
    // The cursor's bar shows, and on the last row all that follows it.
    void scroll() {
        const int last = row == count - 1 ? bars() - 1 : row;
        top = std::clamp(top, std::max(0, last - kOptionBars + 1), row);
        top = std::min(top, std::max(0, bars() - kOptionBars));
    }
    bool shown(int bar) const { return bar >= top && bar < top + kOptionBars; }
    s16 step() const { return opt_step(count); }
    s16 y(int bar) const { return static_cast<s16>(kBarY + step() * (bar - top)); }
};
// "More options": the rows of kOptions that mean something now (the New Game+ rows in a New Game+ only).
Option g_gameRows[kOptionCount];
OptionPage g_gameOptions{g_gameRows, 0, true, 0, {}};
void list_game_options() {
    int n = 0;
    for (const Option& o : kOptions)
        if ((o.step != enemies_step || ngplus_enemies::available()) && (o.step != limit_step || level_limit::available()))
            g_gameRows[n++] = o;
    if (g_gameOptions.count != n) g_gameOptions.row = std::min(g_gameOptions.row, n - 1);
    g_gameOptions.count = n;
}
OptionPage g_autoOptions{kAutoOptions, kAutoCount, false, 0, {}};
OptionPage g_hintOptions{kHintOptions, kHintCount, false, 0, {}};
PortLine g_optionRange;  // "1-9/10"
constexpr s16 kOptionRangeRight = 512;  // left of the game's "{B}: Back"
void draw_opt_bar(s16 y, s16 dx) { disp_sprite(static_cast<s16>(kBarX + dx), y, 622, 0xFFFFFFFF, 18, 5, nullptr); }

// The rule of the challenge run in play that fixes an option: its row shows the value in force in grey,
// Left/Right give the buzzer and the help line names the rule. Null: the player's.
const PortText* fixed_by_challenge(const Option& o) {
    const int fighter = challenge::solo_fighter();
    if (o.step == fighters_step && challenge::blocks(challenge::kSoloBattles))
        return fighter >= 0 ? &kHelpFighterFixed : &kHelpFightersFixed;
    if (o.step == spider_step && fighter >= 0) return fighter == kSpider ? &kHelpSpiderFixed : &kHelpFighterFixed;
    if (o.step == rate_step && challenge::blocks(challenge::kNoRandomBattles)) return &kHelpRateFixed;
    return nullptr;
}

const PortText kColon{{":", ":", ":"}};
const PortText kCustomEnemies{{"Enemies", "Ennemis", "Gegner"}, 184};
const PortText kCustomRewards{{"Rewards", "Gains", "Belohnung"}, 184};

int g_arrowTick = 0;    // the arrows' movement on the cursor's row (0..30, as the game's Options page)
PortLine g_customLine[2];

constexpr s16 kLabelX = 40, kColonX = 222, kValueLeft = 241, kValueRight = 581;
constexpr s16 kArrowLeftX = 247, kArrowRightX = 557, kArrowDy = 8;  // patterns 626 / 627 (24x18)

// A box of the game's option choices (patterns 631, 632, 633: 2 + 24 * n + 2 pixels wide, 24 high).
void draw_box(s16 x, s16 y, int middles, u32 color) {
    disp_sprite(x, y, 631, color, 18, 4, nullptr);
    for (int i = 0; i < middles; ++i) disp_sprite(static_cast<s16>(x + 2 + 24 * i), y, 632, color, 18, 4, nullptr);
    disp_sprite(static_cast<s16>(x + 2 + 24 * middles), y, 633, color, 18, 4, nullptr);
}

void draw_options(OptionPage& page, u8* w, s16 dx) {
    const u32 pulse = static_cast<u32>(static_cast<s32>(at<s16>(w, 36))) | 0xFF000000u;  // (the game's cursor box)
    const bool arrowsMove = !page.rows[page.row].choices;
    g_arrowTick = arrowsMove ? (g_arrowTick + 1) % 31 : 0;
    page.scroll();
    if (page.bars() > kOptionBars) {
        char range[32];
        std::snprintf(range, sizeof(range), "%d-%d/%d", page.top + 1, page.top + kOptionBars, page.bars());
        g_optionRange.set(range);
        disp_port_line(kOptionRangeRight, 20, g_optionRange, 0, 4, 24, TextAlign::kRight);
    }
    for (int r = 0; r < page.count; ++r) {
        if (!page.shown(r)) continue;
        const Option& o = page.rows[r];
        const s16 y = page.y(r), ty = static_cast<s16>(y + kTextDy);
        const bool fixed = fixed_by_challenge(o) != nullptr;
        const s16 color = fixed ? 7 : 0;
        draw_opt_bar(y, dx);
        disp_port_text(static_cast<s16>(kLabelX + dx), ty, *o.label, color);
        disp_port_text(static_cast<s16>(kColonX + dx), ty, kColon, color);
        if (o.choices) {
            // boxes 4 + 24 k wide, side by side between x 241 and 581
            const int middles = o.choiceCount >= 4 ? 3 : o.choiceCount == 3 ? 4 : 5;
            const s16 boxW = static_cast<s16>(4 + 24 * middles);
            const s16 step = static_cast<s16>(o.choiceCount >= 4 ? 88 : o.choiceCount == 3 ? 120 : 160);
            const s16 x0 = static_cast<s16>(kValueLeft + (kValueRight - kValueLeft - (step * (o.choiceCount - 1) + boxW)) / 2);
            const int chosen = o.get();
            for (int c = 0; c < o.choiceCount; ++c) {
                const s16 bx = static_cast<s16>(x0 + step * c + dx);
                if (c == chosen) draw_box(bx, static_cast<s16>(y + 5), middles, r == page.row ? pulse : 0xFFFFu);
                disp_port_text(static_cast<s16>(bx + boxW / 2), ty, *o.choices[c], color, 4, 24, TextAlign::kCenter);
            }
        } else {
            const s16 move = static_cast<s16>(r == page.row ? g_arrowTick / 3 : 0);
            if (!fixed) {  // (no arrows: it cannot be changed)
                disp_sprite(static_cast<s16>(kArrowLeftX - move + dx), static_cast<s16>(y + kArrowDy), 626, 0xFFFFFFFF,
                            18, 5, nullptr);
                disp_sprite(static_cast<s16>(kArrowRightX + move + dx), static_cast<s16>(y + kArrowDy), 627, 0xFFFFFFFF,
                            18, 5, nullptr);
            }
            page.value[r].set(o.text());
            check_width(page.value[r], kArrowRightX - kArrowLeftX - 24 - 16, "an option's value");
            disp_port_line(static_cast<s16>((kArrowLeftX + 24 + kArrowRightX) / 2 + dx), ty, page.value[r], color, 4, 24,
                           TextAlign::kCenter);
        }
    }
    // a custom difficulty: its four values, read-only (grey), set in F1
    const HostConfig& c = host_config();
    const bool custom = page.custom && c.difficulty == difficulty::kCustom;
    if (custom) {
        char line[96];
        std::snprintf(line, sizeof(line), pick("LE %d %%   Damage %d %%", "EV %d %%   Dégâts %d %%", "LE %d %%   Schaden %d %%"),
                      c.customEnemyHp, c.customEnemyDamage);
        g_customLine[0].set(line);
        std::snprintf(line, sizeof(line), "EXP %d %%   Zenny %d %%", c.customExp, c.customZenny);
        g_customLine[1].set(line);
        const PortText* labels[2] = {&kCustomEnemies, &kCustomRewards};
        for (int i = 0; i < 2; ++i) {
            if (!page.shown(page.count + i)) continue;
            const s16 y = page.y(page.count + i), ty = static_cast<s16>(y + kTextDy);
            draw_opt_bar(y, dx);
            disp_port_text(static_cast<s16>(kLabelX + dx), ty, *labels[i], 7);
            disp_port_text(static_cast<s16>(kColonX + dx), ty, kColon, 7);
            check_width(g_customLine[i], kValueRight - kValueLeft, "a custom difficulty value");
            disp_port_line(static_cast<s16>((kValueLeft + kValueRight) / 2 + dx), ty, g_customLine[i], 7, 4, 24,
                           TextAlign::kCenter);
        }
    }
    const Option& cur = page.rows[page.row];
    const PortText* help = cur.help;
    if (const PortText* rule = fixed_by_challenge(cur)) {
        help = rule;
    } else if (cur.step == difficulty_step) {
        // easier fights unlock no boss feat or boss rush achievement (as the F1 Extras tab warns)
        const bool easier = c.achievements && !difficulty::fights_not_easier();
        if (custom) help = easier ? &kHelpCustomEasier : &kHelpCustom;
        else if (easier) help = &kHelpEasier;
        const challenge::Easier badges = challenge::outlook();
        if (badges != challenge::Easier::kNo && badges != challenge::Easier::kEncounters) help = &kHelpLevelBadges;
    } else if (cur.step == info_step && c.battleInfo == 2) {
        help = &kHelpInfoFull;
    } else if (cur.step == trigger_step && trigger_get()) {
        help = &kHelpTriggerOn;
    } else if (cur.step == walk_step && c.walkSpeed != 100 && walk_speed_timed()) {
        help = &kHelpWalkHeld;
    } else if (cur.step == rate_step && c.encounterRate < 100) {
        help = &kHelpRateBelow;
    } else if (cur.step == enemies_step && c.ngplusEnemies) {
        help = c.ngplusEnemies == ngplus_enemies::kCycle ? &kHelpEnemiesCycle : &kHelpEnemiesLevel;
    } else if (cur.step == limit_step && limit_get()) {
        help = &kHelpLimitRaised;
    } else if (cur.step == fighters_step && c.battleFighters < 3) {
        help = &kHelpFightersFew;
    } else if (cur.step == spider_step && party_options::spider_pending()) {
        help = c.spiderStays ? &kHelpSpiderJoins : &kHelpSpiderGoes;
    } else if (cur.step == spider_step && party_options::spider_kept()) {
        help = &kHelpSpiderKept;
    } else if (cur.step == auto_step) {
        help = c.autoBattle <= 0 ? &kHelpAutoOff : c.autoBattle == 2 ? &kHelpAutoRepeat : &kHelpAutoAttack;
    } else if (cur.step == bosses_step && c.autoBattleBosses) {
        help = &kHelpBossContinue;
    }
    disp_port_text(24, kNoteY, *help);
}

void input_options(OptionPage& page, u8* w) {
    const u16 rep = g_pad[0].repeat;
    if (rep & BTN_UP) {
        page.row = (page.row + page.count - 1) % page.count;
        g_arrowTick = 0;
        at<u16>(w, 40) = 0;  // cursor sound
    } else if (rep & BTN_DOWN) {
        page.row = (page.row + 1) % page.count;
        g_arrowTick = 0;
        at<u16>(w, 40) = 0;
    } else if (rep & (BTN_LEFT | BTN_RIGHT)) {
        const Option& o = page.rows[page.row];
        if (fixed_by_challenge(o)) {
            if (g_pad[0].trig & (BTN_LEFT | BTN_RIGHT)) at<u16>(w, 40) = 3;  // buzzer (once per press)
        } else if (o.step((rep & BTN_LEFT) ? -1 : 1)) {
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
const PortText kAutoTitle{{"Auto battle", "Combat auto", "Auto-Kampf"}, 500};
const PortText kHintsTitle{{"Hints and markers", "Aides et repères", "Hinweise und Markierungen"}, 500};
void options_draw(u8* w, s16 dx) {
    list_game_options();
    draw_options(g_gameOptions, w, dx);
}
void options_input(u8* w) {
    list_game_options();
    input_options(g_gameOptions, w);
}
void auto_draw(u8* w, s16 dx) { draw_options(g_autoOptions, w, dx); }
void auto_input(u8* w) { input_options(g_autoOptions, w); }
void hints_draw(u8* w, s16 dx) { draw_options(g_hintOptions, w, dx); }
void hints_input(u8* w) { input_options(g_hintOptions, w); }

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
// (the bottom band's second line, left of the page indicator)
const PortText kDispatchRecall{{"{X}: Return now", "{X} : Rappeler", "{X}: Zurückholen"}, 330};
const PortText kNoteRecall{{"Returning now is no cheat: badges still count.",
                            "Rappeler n'est pas tricher : les badges comptent.",
                            "Zurückholen ist kein Cheat: Abzeichen zählen."},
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

// X: every dispatch on its way is over at once (dispatch::recall; no cheat). Asked for no confirmation:
// nothing is lost, the outcome was rolled when the units left.
void dispatch_input(u8* w) {
    if ((g_pad[0].trig & BTN_X) && dispatch::recall() > 0) at<u16>(w, 40) = 1;  // decide sound
}

void dispatch_draw(u8*, s16 dx) {
    using dispatch::State;
    const bool readable = dispatch::readable();
    const s32 now = readable ? dispatch::play_time() : 0;
    dispatch::Entry entries[dispatch::kDestinations];
    bool any = false, back = false, away = false;
    s32 nameWidth = 0;
    for (int d = 0; d < dispatch::kDestinations; ++d) {
        if (readable) entries[d] = dispatch::read(d, now);
        else entries[d].state = State::Locked;
        const State st = entries[d].state;
        any = any || st != State::Locked;
        back = back || st == State::Over || st == State::Returned;
        away = away || st == State::Away;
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
    else if (away) disp_port_text(24, kNoteY, kNoteRecall);
    if (away) disp_port_text(24, kFootY, kDispatchRecall);
}

// ------------------------------------------- Force Metal recipes (the generator's own rules)

// Every recipe of the Force Metal Generator (subwin_fmg_menu), told exactly as much as the game's
// own generator list tells: the list's rule decides the name (shown once the Force Metal was ever
// obtained or when it can be made now; otherwise one '?' per letter, cyan while the recipe is open
// and grey while it is not), the cursor's recipe shows what the generator's panel shows (the
// required level, the energy used, the ingredients and the Force Metal's caption while the recipe
// is open; the hint how to open it, the game's recipe caption, while it is not) plus what the
// panel only shows by colour (the ingredients in stock against the count needed, the energy in
// stock) and whether it was made before (the Data library's flag 999 + id). The checks are the
// game's: sw_recipe_cheak (open, Cinnamon in the party with the level (in a run with a chosen fighter: the
// fighter's level, party_recipe_level), ingredients, energy, fewer
// than 9 carried), shop_search_num for the counts, b_get_fm_recipe for the recipe. With fewer than three
// fighters some hints say something else (recipe_condition, battle/btl_recipes_manual.cpp), and three recipes
// open here when enough Action Triggers were used (recipe_check_triggers, as in the generator). Nothing else is
// written but the message string slots 51..54 and 60..68 that b_set_fm_caption_string fills
// before a caption, as the generator does (their only writer; it sets them again before each caption);
// the whole page is closed while the generator is not in the field menu (flag 1352).
// Left half of the bars: the list (Up/Down, Left/Right a page of 8, X the filter); right half: the
// cursor's recipe; bottom band: the caption, the filter and the page.
constexpr int kFmCount = 92;                 // Force Metal ids 1..92 (the generator's list)
constexpr s32 kFlagGenerator = 1352;         // the field menu lists the generator (subwin_main_menu)
constexpr u32 kDvFlags = 0x804A2BECu;        // Data library bits: 500 + id obtained, 999 + id made
constexpr u32 kFmEnergy = 0x804A2C98u;       // Force Metal Energy in stock
constexpr u32 kCinnamonLevel = 0x804A30CCu;  // status block of character 5, +0 (the panel's colour)
constexpr s32 kDicItem = 3, kDicWeapon = 4, kDicFm = 5, kDicSubWeapon = 11;
constexpr int kFmRows = 8;
constexpr s16 kFmCountRight = 300, kFmStarX = 256, kFmBadgeX = 262;  // the list's half
constexpr s16 kFmLabelX = 330;                                       // the recipe's half (values at kValueX)
constexpr s16 kFmFilterRight = 512;                                  // the top band, before the game's "{B}: Back"

const PortText kFmTitle{{"Force Metal recipes", "Recettes de métaux", "Kraftmetall-Rezepte"}, 500};
const PortText kFmLater{{"Available once the generator is in this menu.",
                         "Disponible quand le générateur sera dans ce menu.",
                         "Verfügbar, sobald der Generator in diesem Menü ist."},
                        592};
// (the generator's own words: "Refining Force Metal" / "Perfectionnement du Métal de force" /
// "Kraftmetall veredeln", "FME Used:" / "EMF utilisée :" / "Benutzte KME:")
const PortText kFmStock{{"FME Stock:", "EMF en stock :", "KME-Vorrat:"}, 190};
const PortText kFmMade{{"★ Refined before", "★ Déjà créé", "★ Schon veredelt"}};
const PortText kFmNotMade{{"Never refined", "Jamais créé", "Nie veredelt"}};
const PortText kFmReady{{"Ready", "Prêt", "Bereit"}};
const PortText kFmStar{{"★", "★", "★"}};
const PortText kFmEmpty[3] = {
    {{"No recipe.", "Aucune recette.", "Kein Rezept."}, 560},
    {{"No recipe known yet.", "Aucune recette connue.", "Noch kein Rezept bekannt."}, 560},
    {{"Nothing to refine right now.", "Rien à perfectionner pour l'instant.", "Gerade lässt sich nichts veredeln."}, 560},
};

struct FmState {
    bool closed = true;    // the recipe is not open (flag 1249 + id)
    s32 unmet = 1;         // sw_recipe_cheak: conditions not met (0: can be made now)
    bool obtained = false;
    bool made = false;
    s32 owned = 0;         // in stock and equipped, as the generator's list counts them
};

int g_fmFilter = 0;  // 0 all, 1 open recipes, 2 can be made now (kept like the page)
int g_fmId = 1;      // the cursor's recipe
int g_fmTop = 0;     // the first row shown
FmState g_fm[kFmCount + 1];
int g_fmList[kFmCount], g_fmCount = 0;
PortLine g_fmMask[kFmRows], g_fmOwned[kFmRows], g_fmValue[8], g_fmFilterLine;

bool dv_bit(int n) { return ((mem<u32>(kDvFlags + 4u * static_cast<u32>(n >> 5)) >> (n & 31)) & 1u) != 0; }

// A dictionary of the game's common archive is loaded with entry `entry` (namitem, nambuki,
// namforce, namsubw stay loaded for the whole game; checked anyway, as the dispatch page does).
bool dic_loaded(s32 dic, const char* name, int entry) {
    const MesEntry& d = g_dic[dic];
    return d.info && d.codes && d.count > entry && d.id == name2id(name);
}
bool fm_names() { return dic_loaded(kDicFm, "namforce", kFmCount); }

// The caption message (loaded for the whole game: battle, shops and every field menu page use it).
bool caption_loaded() {
    const u64 id = name2id("caption");
    for (const MesEntry& m : g_mes)
        if (m.id == id && m.info && m.codes) return true;
    return false;
}

const PortText* fm_closed() { return check_flag(kFlagGenerator) ? nullptr : &kFmLater; }

// The list's name rule (subwin_fmg_menu): obtained once, or it can be made now.
bool fm_known(const FmState& s) { return s.obtained || s.unmet == 0; }

// The states of all recipes and the list the filter keeps (every frame: the page shows live state).
void fm_update(u8* w) {
    recipe_check_triggers();
    g_fmCount = 0;
    for (int id = 1; id <= kFmCount; ++id) {
        FmState& s = g_fm[id];
        s32 closed = 0;
        s.unmet = sw_recipe_cheak(w, id, &closed, 0);
        s.closed = closed != 0;
        s.obtained = dv_bit(500 + id);
        s.made = dv_bit(999 + id);
        s.owned = shop_search_num(id, 3, 2);
        const bool keep = g_fmFilter == 0 || (g_fmFilter == 1 && !s.closed) || (g_fmFilter == 2 && s.unmet == 0);
        if (keep) g_fmList[g_fmCount++] = id;
    }
}

int fm_cursor() {
    for (int i = 0; i < g_fmCount; ++i)
        if (g_fmList[i] == g_fmId) return i;
    return -1;
}

// The cursor stays on its recipe when the list changes (the filter, a recipe made elsewhere); a
// recipe no longer listed gives its place to the first one.
void fm_place(int index) {
    if (!g_fmCount) return;
    index = std::clamp(index, 0, g_fmCount - 1);
    g_fmId = g_fmList[index];
    if (index < g_fmTop) g_fmTop = index;
    if (index >= g_fmTop + kFmRows) g_fmTop = index - kFmRows + 1;
    g_fmTop = std::clamp(g_fmTop, 0, std::max(0, g_fmCount - kFmRows));
}

void fm_input(u8* w) {
    fm_update(w);
    const u16 rep = g_pad[0].repeat;
    const int cur = std::max(0, fm_cursor());
    if (g_pad[0].trig & BTN_X) {
        g_fmFilter = (g_fmFilter + 1) % 3;
        fm_update(w);
        fm_place(std::max(0, fm_cursor()));
        at<u16>(w, 40) = 0;
    } else if (g_fmCount > 1 && (rep & (BTN_UP | BTN_DOWN))) {
        fm_place((cur + ((rep & BTN_UP) ? g_fmCount - 1 : 1)) % g_fmCount);  // (wraps, as the game's list)
        at<u16>(w, 40) = 0;
    } else if (g_fmCount > 1 && (rep & (BTN_LEFT | BTN_RIGHT))) {
        const int next = std::clamp(cur + ((rep & BTN_LEFT) ? -kFmRows : kFmRows), 0, g_fmCount - 1);
        if (next != cur) {
            fm_place(next);
            at<u16>(w, 40) = 0;
        }
    }
}

// One value of the recipe's half: a label (the game's own text from subgamen, or ours) and a value
// right-aligned at x 600.
void fm_value(int row, const std::string& text, s16 color, s16 dx) {
    g_fmValue[row].set(text);
    disp_port_line(static_cast<s16>(kValueX + dx), static_cast<s16>(bar_y(row) + kTextDy), g_fmValue[row], color, 4, 24,
                   TextAlign::kRight);
}
void fm_game_label(int row, s16 index, s16 dx) {
    disp_mes(static_cast<s16>(kFmLabelX + dx), static_cast<s16>(bar_y(row) + kTextDy), name2id("subgamen"), index, 0, 255, 4);
}

bool cinnamon_in_party() { return party_options::belongs(5); }  // (or aside: sw_recipe_cheak)

void fm_draw(u8* w, s16 dx) {
    fm_update(w);
    int cur = fm_cursor();
    if (cur < 0 && g_fmCount) {
        fm_place(0);
        cur = 0;
    }
    fm_place(cur);
    const bool names = fm_names();
    const u32 pulse = static_cast<u32>(static_cast<s32>(at<s16>(w, 36))) | 0xFF000000u;
    for (int row = 0; row < kFmRows; ++row) draw_bar(row, dx);
    // the list
    for (int row = 0; row < kFmRows && g_fmTop + row < g_fmCount; ++row) {
        const int index = g_fmTop + row, id = g_fmList[index];
        const FmState& s = g_fm[id];
        const s16 y = bar_y(row), ty = static_cast<s16>(y + kTextDy);
        if (index == cur) draw_box(static_cast<s16>(32 + dx), static_cast<s16>(y + 4), 11, pulse);
        const bool known = fm_known(s);
        s16 color;
        if (known) color = s.unmet ? 7 : s.obtained ? 0 : 3;  // (the game's colours)
        else color = s.closed ? 7 : 4;
        if (known && names) {
            disp_dic(static_cast<s16>(kNameX + dx), ty, kDicFm, id, color, 255, 4);
            check_room(get_dic2(static_cast<s16>(kDicFm), static_cast<s16>(id)), kFmStarX - kNameX - 8,
                       "Force Metal " + std::to_string(id) + " in the recipe list");
        } else {
            s16 letters = 7;
            if (names) get_dic(kDicFm, static_cast<s16>(id), &letters);
            g_fmMask[row].set(std::string(static_cast<size_t>(std::clamp<s16>(letters, 1, 20)), '?'));
            disp_port_line(static_cast<s16>(kNameX + dx), ty, g_fmMask[row], color);
        }
        if (!s.obtained && !s.closed) {
            disp_sprite(static_cast<s16>(kFmBadgeX + dx), static_cast<s16>(y + 4), 587, 0xFFFFFFFF, 18, 4, nullptr);  // "new"
        } else if (known) {
            g_fmOwned[row].set(std::to_string(s.owned));
            disp_port_line(static_cast<s16>(kFmCountRight + dx), ty, g_fmOwned[row], color, 4, 24, TextAlign::kRight);
        }
        if (s.made) disp_port_text(static_cast<s16>(kFmStarX + dx), ty, kFmStar, 5);
    }
    if (!g_fmCount) disp_port_text(static_cast<s16>(kNameX + dx), static_cast<s16>(bar_y(0) + kTextDy), kFmEmpty[g_fmFilter], 7);
    // the cursor's recipe
    s32 caption = 0, closedId = 0;
    if (g_fmCount) {
        const int id = g_fmList[cur];
        const FmState& s = g_fm[id];
        if (!s.closed) {
            alignas(4) u8 recipe[60] = {};
            b_get_fm_recipe(recipe, id);
            const s32 parts = std::clamp<s32>(at<s32>(recipe, 0), 0, 4);
            const s32 cost = at<s32>(recipe, 4), level = at<s32>(recipe, 8);
            const s32 stock = mem<s32>(kFmEnergy);
            const bool levelOk = cinnamon_in_party() && party_recipe_level(mem<s32>(kCinnamonLevel)) >= level;
            fm_game_label(0, 87, dx);  // required level
            fm_value(0, std::to_string(level), levelOk ? 0 : 7, dx);
            fm_game_label(1, 88, dx);  // energy used
            fm_value(1, number(cost), stock >= cost ? 0 : 7, dx);
            disp_port_text(static_cast<s16>(kFmLabelX + dx), static_cast<s16>(bar_y(2) + kTextDy), kFmStock);
            fm_value(2, number(stock), 0, dx);
            const PortText& made = s.made ? kFmMade : kFmNotMade;
            disp_port_text(static_cast<s16>(kFmLabelX + dx), static_cast<s16>(bar_y(3) + kTextDy), made, s.made ? 5 : 7);
            if (!s.unmet) disp_port_text(static_cast<s16>(kValueX + dx), static_cast<s16>(bar_y(3) + kTextDy), kFmReady, 5, 4, 24,
                                         TextAlign::kRight);
            check_room(port_text_width(made), kValueX - kFmLabelX - port_text_width(kFmReady) - 12,
                       std::string("\"") + made.text[port_language()] + "\" next to \"" + kFmReady.text[port_language()] + "\"");
            for (s32 i = 0; i < parts; ++i) {
                const s32 kind = at<s32>(recipe, 12 + 12 * i), part = at<s32>(recipe, 16 + 12 * i);
                const s32 need = at<s32>(recipe, 20 + 12 * i);
                // kind 0 item, 1 weapon, 2 Force Metal, 3 sub weapon (b_get_fm_recipe); the lists of
                // shop_search_num are 0 items, 1 weapons, 2 sub weapons, 3 Force Metals
                static constexpr s32 kDics[4] = {kDicItem, kDicWeapon, kDicFm, kDicSubWeapon};
                static constexpr const char* kDicNames[4] = {"namitem", "nambuki", "namforce", "namsubw"};
                static constexpr s32 kLists[4] = {0, 1, 3, 2};
                if (kind < 0 || kind > 3) continue;
                const s32 have = shop_search_num(part, kLists[kind], 0);  // (in stock, as the generator takes them)
                const s16 color = have >= need ? 0 : 7;
                const int row = 4 + i;
                fm_value(row, std::to_string(have) + "/" + std::to_string(need), color, dx);
                if (dic_loaded(kDics[kind], kDicNames[kind], part)) {
                    disp_dic(static_cast<s16>(kFmLabelX + dx), static_cast<s16>(bar_y(row) + kTextDy), kDics[kind], part, color, 255, 4);
                    check_room(get_dic2(static_cast<s16>(kDics[kind]), static_cast<s16>(part)),
                               kValueX - kFmLabelX - codes_width(g_fmValue[row].codes, g_fmValue[row].count, 24) - 12,
                               std::string("ingredient ") + kDicNames[kind] + " " + std::to_string(part));
                }
            }
            caption = b_get_fm_caption(id);
            if (caption > 0) b_set_fm_caption_string(id);
        } else {
            const s32 hint = b_get_fm_recipe_caption(id);
            // the generator's words: 90 above the hint how to open the recipe, 91 for none
            fm_game_label(0, hint > 0 ? 90 : 91, dx);
            if (hint > 0) {
                caption = hint;
                closedId = id;
            } else if (s.owned > 0) {
                caption = b_get_fm_caption(id);
                if (caption > 0) b_set_fm_caption_string(id);
            }
        }
    }
    // (8 pixels above the page's line of the other pages: a caption can take two lines, the second
    // one ends above the page indicator)
    if (caption > 0 && caption_loaded() && !(closedId && recipe_condition(24, kCaptionY, closedId)))
        print_mes2(24, kCaptionY, 24, -1, -1, name2id("caption"), static_cast<s16>(caption), 4);
    char line[96];
    // the filter in the top band, between the title and the game's "{B}: Back" (a caption can take
    // two lines of the bottom band)
    const char* filter = g_fmFilter == 0   ? pick("All", "Toutes", "Alle")
                         : g_fmFilter == 1 ? pick("Known", "Connues", "Bekannte")
                                           : pick("Ready", "Prêtes", "Bereit");
    std::snprintf(line, sizeof(line), "{X}: %s %d/%d", filter, g_fmCount ? cur + 1 : 0, g_fmCount);
    g_fmFilterLine.set(line);
    disp_port_line(kFmFilterRight, 20, g_fmFilterLine, 0, 4, 24, TextAlign::kRight);
    check_width(g_fmFilterLine, kFmFilterRight - 24 - port_text_width(kFmTitle) - 24, "the recipe filter");
}

// ------------------------------------------- the next objective (objective_manual.cpp)

// The chapter and its title, the place as the area banner names it, and after a gap the next step
// of the story in up to four lines, each on a bar; the bottom band says the recap after loading
// shows the same.
const PortText kGoalTitle{{"Next objective", "Prochain objectif", "Nächstes Ziel"}, 500};
const PortText kGoalNote{{"Also after loading a save (Hints and markers).",
                          "Aussi après un chargement (Aides et repères).",
                          "Auch nach dem Laden (Hinweise und Markierungen)."},
                         592};
constexpr int kGoalLines = 4;
// ... and the way out of the game, on the last bar: A asks first (leave_game_manual.cpp)
constexpr int kExitBar = 7;
const PortText kExitGame{{"Exit game", "Quitter le jeu", "Spiel beenden"}, 300};
const PortText kExitButton{{"{A}", "{A}", "{A}"}, 60};
PortLine g_goalTitle, g_goalPlace, g_goalLine[kGoalLines];

void goal_draw(u8* w, s16 dx) {
    const ObjectiveInfo o = objective_now();
    constexpr s32 kRoom = kValueX - kNameX;
    const s16 x = static_cast<s16>(kNameX + dx);
    // a title or a place wider than its bar is drawn in the small font (16 pixels, centred on the bar)
    auto fitted = [&](int row, PortLine& line, const std::string& text, s16 color) {
        draw_bar(row, dx);
        line.set(text);
        const bool small = codes_width(line.codes, line.count, 24) > kRoom;
        disp_port_line(x, static_cast<s16>(bar_y(row) + kTextDy + (small ? 4 : 0)), line, color, 4, small ? 16 : 24);
        if (small && codes_width(line.codes, line.count, 16) > kRoom) check_width(line, kRoom, "a title or place");
    };
    fitted(0, g_goalTitle, o.title, 1);
    fitted(1, g_goalPlace, o.place, 4);
    std::vector<std::string> lines = objective_wrap(o.text, kRoom, 24);
    if (static_cast<int>(lines.size()) > kGoalLines) {
        log_warn("pause extras: the objective \"%s\" needs %d lines", o.text.c_str(), static_cast<int>(lines.size()));
        lines.resize(kGoalLines);
    }
    for (int i = 0; i < static_cast<int>(lines.size()); ++i) {
        draw_bar(3 + i, dx);
        g_goalLine[i].set(lines[i]);
        disp_port_line(x, static_cast<s16>(bar_y(3 + i) + kTextDy), g_goalLine[i]);
    }
    draw_bar(kExitBar, dx);
    if (!leave_game_asking())  // (the game's pulsing cursor box; the question has the cursor)
        draw_box(static_cast<s16>(30 + dx), static_cast<s16>(bar_y(kExitBar) + 4), 24,
                 static_cast<u32>(static_cast<s32>(at<s16>(w, 36))) | 0xFF000000u);
    disp_port_text(x, static_cast<s16>(bar_y(kExitBar) + kTextDy), kExitGame);
    disp_port_text(static_cast<s16>(kValueX + dx), static_cast<s16>(bar_y(kExitBar) + kTextDy), kExitButton, 0, 4, 24,
                   TextAlign::kRight);
    disp_port_text(24, kNoteY, kGoalNote);
    if (leave_game_asking()) leave_game_draw();
}

void goal_input(u8* w) {
    if (leave_game_asking()) {
        const s16 sound = leave_game_input();
        if (sound >= 0) at<u16>(w, 40) = static_cast<u16>(sound);
    } else if (g_pad[0].trig & BTN_A) {
        leave_game_ask(true);
        at<u16>(w, 40) = 1;  // decide sound
    }
}
bool goal_back() {  // B: No
    const bool asking = leave_game_asking();
    leave_game_close();
    return asking;
}

// ------------------------------------------- the pages, in book order

// The story's next step first, then the saves, then the settings and the challenge run's rules (which
// are switched off there), then what the player tracks and looks up; the randomizer last (listed only
// in a randomized game).
const Page kPages[] = {
    {&kGoalTitle, goal_draw, goal_input, nullptr, leave_game_close, false, goal_back},
    {&kSaveSlotsTitle, save_slots_draw, save_slots_input, nullptr, save_slots_leave, true,
     save_slots_back},  // pause_ext_slots_manual.cpp
    {&kOptionsTitle, options_draw, options_input, nullptr, options_leave},
    {&kAutoTitle, auto_draw, auto_input, nullptr, options_leave},
    {&kHintsTitle, hints_draw, hints_input, nullptr, options_leave},
    {&challenge_page_title(), challenge_page_draw, challenge_page_input, nullptr, challenge_page_leave, false,
     challenge_page_back},  // pause_ext_challenge_manual.cpp
    {&checklist_title(), checklist_draw, checklist_input, nullptr, checklist_leave, false,
     checklist_back},  // pause_ext_checklist_manual.cpp
    {&kEquipSetsTitle, equip_sets_draw, equip_sets_input, nullptr, equip_sets_leave, true},  // pause_ext_equip_manual.cpp
    {&kStatTitle, stats_draw, nullptr, nullptr, nullptr},
    {&kRecordTitle, records_draw, nullptr, nullptr, nullptr},
    {&kDispatchTitle, dispatch_draw, dispatch_input, dispatch_closed, nullptr},
    {&kFmTitle, fm_draw, fm_input, fm_closed, nullptr},
    {&kLexiconTitle, lexicon_page_draw, lexicon_page_input, lexicon_page_closed, lexicon_page_leave, false,
     lexicon_page_back},  // pause_ext_lexicon_manual.cpp
    {&kAchievementsTitle, achievements_page_draw, achievements_page_input, nullptr,
     nullptr},  // pause_ext_achievements_manual.cpp
    {&kRandomizerTitle, randomizer_page_draw, randomizer_page_input, nullptr, randomizer_page_leave, false,
     randomizer_page_back, randomizer_page_listed},  // pause_ext_randomizer_manual.cpp
};
constexpr int kPageCount = static_cast<int>(sizeof(kPages) / sizeof(kPages[0]));

PortLine g_pageLine;  // "{L}/{R}: Page 2/11"

bool page_listed(int p) { return !kPages[p].listed || kPages[p].listed(); }

// The next page in the book from `p` in direction `dir` (+1 / -1), wrapping, skipping pages not
// listed now (the first page always is).
int next_page(int p, int dir) {
    for (int i = 0; i < kPageCount; ++i) {
        p = (p + dir + kPageCount) % kPageCount;
        if (page_listed(p)) return p;
    }
    return 0;
}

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
    if (g_on) quicksave::menu_opened();  // the page "Save slots": what the menu may do, the scene before it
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
        leave_game_close();  // (left open by a quick load or a reset over it)
    }
    if (!page_listed(g_page)) g_page = next_page(g_page, 1);  // (the randomized game ended since)
    disp_sprite(0, 0, 540, 0xFFFFFFFF, 18, -1, nullptr);   // top band
    disp_sprite(0, 368, 541, 0xFFFFFFFF, 18, 6, nullptr);  // bottom band
    sw_leftwin_move(w, 8, 12, 0);                          // slides in with Help's row: +28 from -290 to 24
    // the offset before the input: B (back_to_list) puts the window at -290 for the list's slide-in,
    // and the page's last frame stays where it was, as the game's Help page does
    const s16 dx = static_cast<s16>(at<s16>(w, 28) - 24);
    if (!w[1] && !w[55]) {                                 // not closing, in place
        const u32 trig = g_pad[0].trig;
        const Page& shown = kPages[g_page];
        const bool pageY = shown.ownsY && !(shown.closed && shown.closed());  // (the page's own Y)
        if ((trig & BTN_Y) && !pageY) {
            leave_page();
            w[1] = 100;  // close the menu
            at<u16>(w, 40) = 2;
        } else if (trig & BTN_B) {
            if (shown.back && !(shown.closed && shown.closed()) && shown.back()) {
                at<u16>(w, 40) = 2;  // (the page went a step back itself: cancel sound)
            } else {
                leave_page();
                back_to_list(w);
            }
        } else if ((trig & (BTN_L | BTN_R)) && next_page(g_page, 1) != g_page) {
            leave_page();
            g_page = next_page(g_page, trig & BTN_R ? 1 : -1);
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
    int shown = 0, listed = 0;  // (the pages listed now: the randomizer's only in a randomized game)
    for (int p = 0; p < kPageCount; ++p)
        if (page_listed(p)) {
            ++listed;
            if (p <= g_page) ++shown;
        }
    if (listed > 1) {
        char line[64];
        std::snprintf(line, sizeof(line), pick("{L}/{R}: Page %d/%d", "{L}/{R}: Page %d/%d", "{L}/{R}: Seite %d/%d"),
                      shown, listed);
        g_pageLine.set(line);
        disp_port_line(612, kFootY, g_pageLine, 0, 4, 24, TextAlign::kRight);
    }
}
