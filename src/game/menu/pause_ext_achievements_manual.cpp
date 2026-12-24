// port: the Extras book's page "Achievements" (pause_ext_manual.cpp, setting pause_menu_extras).
//
// The achievements of the F1 Extras tab (platform/achievements.h, save/achievements.json) inside the
// game's field menu, in the game's font and language: every achievement in the F1 list's order with
// whether it is unlocked (and the date it unlocked), the count towards it while it is locked where
// F1 shows a progress bar, and its description. It tells no more than the F1 list: a boss's name
// shows only once its achievement is unlocked (the game's own name, in the game language), a hidden
// achievement shows only "Hidden achievement" until it unlocks. The page only reads.
//
// Six bars list the achievements (the title, light yellow once unlocked; on the right the date, the
// count or "Locked"), the cursor in the Options page's choice box; the two bars below hold the
// cursor's description (wrapped at 24 pixels, in the small font where two lines are not enough).
// Up/Down move (wrapping), Left/Right jump 6, X filters (all, unlocked, locked). The top band has the
// filter and the place in the list; the bottom band why nothing unlocks (achievements off, a cheat),
// that easier fights keep some locked (those are orange), or the count unlocked.
//
// Titles and descriptions are the port's own wording: English from achievements.cpp, French and
// German here (kTexts, by id; an id missing here shows the English text).
#include "game/menu/pause_ext_achievements_manual.h"

#include "common/log.h"
#include "game/game.h"
#include "game/mdlware.h"
#include "game/memory.h"
#include "game/menu/menu.h"
#include "platform/achievements.h"
#include "platform/difficulty.h"
#include "platform/discord_presence.h"
#include "platform/game_text.h"
#include "platform/host.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <set>
#include <string>
#include <vector>

namespace {

// ---- layout (the other pages' bars)
constexpr s16 kBarX = 23, kBarY = 65, kBarStep = 37, kTextDy = 6;
constexpr s16 kNoteY = 380;
constexpr int kRows = 6;                    // list rows: bars 0..5
constexpr int kDescBar = 6, kDescLines = 2;  // the description: bars 6..7
constexpr s16 kNameX = 40, kRight = 600;
constexpr s32 kDescRoom = kRight - kNameX;
constexpr s16 kFilterRight = 512;           // the top band, before the game's "{B}: Back"
constexpr s16 kSoundCursor = 0;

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
        log_warn("achievements page: %s is %d pixels wide, %d more than its place has", what.c_str(), width,
                 width - room);
}

s32 text_width(const std::string& utf8, s32 size) {
    const std::vector<u16> c = game_text::encode(utf8);
    return codes_width(c.data(), static_cast<s32>(c.size()), size);
}

// Word by word into lines of at most `room` pixels at `size` and at most a PortLine's codes.
std::vector<std::string> wrap(const std::string& text, s32 room, s32 size) {
    std::vector<std::string> lines;
    std::string line;
    size_t i = 0;
    while (i < text.size()) {
        size_t j = text.find(' ', i);
        if (j == std::string::npos) j = text.size();
        const std::string word = text.substr(i, j - i);
        const std::string next = line.empty() ? word : line + " " + word;
        const std::vector<u16> codes = game_text::encode(next);
        const bool over = codes_width(codes.data(), static_cast<s32>(codes.size()), size) > room ||
                          static_cast<int>(codes.size()) > PortLine::kMax;
        if (!line.empty() && over) {
            lines.push_back(line);
            line = word;
        } else {
            line = next;
        }
        i = j + 1;
    }
    if (!line.empty()) lines.push_back(line);
    return lines;
}

// ---- texts (E, F, G)

const char* pick(const char* e, const char* f, const char* g) {
    const int l = port_language();
    return l == 1 ? f : l == 2 ? g : e;
}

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

std::string clock(double seconds) {
    const long long total = static_cast<long long>(seconds);
    char buf[32];
    std::snprintf(buf, sizeof(buf), "%lld:%02lld:%02lld", total / 3600, total / 60 % 60, total % 60);
    return buf;
}

// French and German titles and descriptions; "%s" is the boss (the game's name in the game language).
// `locked`: the description while locked where it differs (the boss achievements name no boss then).
struct Text {
    const char* id;
    const char* title[2];   // French, German
    const char* desc[2];
    const char* locked[2];  // (null: desc)
};

// clang-format off
const Text kTexts[] = {
    {"story_1", {"Premiers pas sur le terrain", "Erster Einsatz"}, {"Terminez le chapitre 1.", "Schließe Kapitel 1 ab."}, {}},
    {"story_2", {"Dernier étage", "Oberste Etage"}, {"Terminez le chapitre 2.", "Schließe Kapitel 2 ab."}, {}},
    {"story_3", {"Visite surprise au camp", "Ungebetener Gast im Lager"}, {"Terminez le chapitre 3.", "Schließe Kapitel 3 ab."}, {}},
    {"story_4", {"Travaux de laboratoire", "Laborarbeit"}, {"Terminez le chapitre 4.", "Schließe Kapitel 4 ab."}, {}},
    {"story_5", {"Plus forts ensemble", "Gemeinsam stärker"}, {"Terminez le chapitre 5.", "Schließe Kapitel 5 ab."}, {}},
    {"story_6", {"Contre vents et marées", "Durch dick und dünn"}, {"Terminez le chapitre 6.", "Schließe Kapitel 6 ab."}, {}},
    {"story_7", {"Friture sur la ligne", "Rauschen in der Leitung"}, {"Terminez le chapitre 7.", "Schließe Kapitel 7 ab."}, {}},
    {"story_8", {"Désarmé", "Entwaffnet"}, {"Terminez le chapitre 8.", "Schließe Kapitel 8 ab."}, {}},
    {"story_9", {"Poids lourds", "Schwergewichte"}, {"Terminez le chapitre 9.", "Schließe Kapitel 9 ab."}, {}},
    {"story_10", {"Le mot de la fin", "Das letzte Wort"},
     {"Terminez le chapitre final et assistez au dénouement.", "Schließe das Finale ab und erlebe das Ende."}, {}},
    {"boss_ch1", {"Travail de force", "Schwerstarbeit"}, {"Battez %s au chapitre 1.", "Besiege %s in Kapitel 1."},
     {"Battez le boss du chapitre 1.", "Besiege den Boss von Kapitel 1."}},
    {"boss_ch2a", {"Les cartes ont parlé", "Die Karten lügen nicht"}, {"Battez %s au chapitre 2.", "Besiege %s in Kapitel 2."},
     {"Battez le premier boss du chapitre 2.", "Besiege den ersten Boss von Kapitel 2."}},
    {"boss_ch2b", {"Tenu en laisse", "Leinenpflicht"}, {"Battez %s au chapitre 2.", "Besiege %s in Kapitel 2."},
     {"Battez le second boss du chapitre 2.", "Besiege den zweiten Boss von Kapitel 2."}},
    {"boss_ch3", {"Cornes coupées", "Hörner gestutzt"}, {"Battez %s au chapitre 3.", "Besiege %s in Kapitel 3."},
     {"Battez le boss du chapitre 3.", "Besiege den Boss von Kapitel 3."}},
    {"boss_ch4", {"Grand plongeon", "Abgetaucht"}, {"Battez %s au chapitre 4.", "Besiege %s in Kapitel 4."},
     {"Battez le boss du chapitre 4.", "Besiege den Boss von Kapitel 4."}},
    {"boss_ch5", {"Ralentisseur", "Bremsschwelle"}, {"Battez %s au chapitre 5.", "Besiege %s in Kapitel 5."},
     {"Battez le boss du chapitre 5.", "Besiege den Boss von Kapitel 5."}},
    {"boss_ch6a", {"Vers la lumière", "Ins Licht"}, {"Battez %s au chapitre 6.", "Besiege %s in Kapitel 6."},
     {"Battez le premier boss du chapitre 6.", "Besiege den ersten Boss von Kapitel 6."}},
    {"boss_ch6b", {"Éteint", "Gelöscht"}, {"Battez %s au chapitre 6.", "Besiege %s in Kapitel 6."},
     {"Battez le second boss du chapitre 6.", "Besiege den zweiten Boss von Kapitel 6."}},
    {"boss_ch7", {"Signal perdu", "Kein Signal"}, {"Battez %s au chapitre 7.", "Besiege %s in Kapitel 7."},
     {"Battez le boss du chapitre 7.", "Besiege den Boss von Kapitel 7."}},
    {"boss_ch8", {"Ailes rognées", "Gestutzte Flügel"}, {"Battez %s au chapitre 8.", "Besiege %s in Kapitel 8."},
     {"Battez le boss du chapitre 8.", "Besiege den Boss von Kapitel 8."}},
    {"boss_ch9a", {"Face à face", "Auge in Auge"}, {"Battez %s au chapitre 9.", "Besiege %s in Kapitel 9."},
     {"Battez le premier boss du chapitre 9.", "Besiege den ersten Boss von Kapitel 9."}},
    {"boss_ch9b", {"Chaîne de commandement", "Befehlskette"}, {"Battez %s au chapitre 9.", "Besiege %s in Kapitel 9."},
     {"Battez le second boss du chapitre 9.", "Besiege den zweiten Boss von Kapitel 9."}},
    {"boss_ch10a", {"Derrière le masque", "Hinter der Maske"}, {"Battez %s au chapitre final.", "Besiege %s im Finale."},
     {"Battez le premier boss du chapitre final.", "Besiege den ersten Boss des Finales."}},
    {"boss_ch10b", {"Tombée de rideau", "Der letzte Vorhang"},
     {"Battez %s, le dernier ennemi de l'histoire.", "Besiege %s, den letzten Gegner der Geschichte."},
     {"Battez le dernier ennemi de l'histoire.", "Besiege den letzten Gegner der Geschichte."}},
    {"first_win", {"Le premier d'une longue série", "Der erste von vielen"}, {"Gagnez un combat.", "Gewinne einen Kampf."}, {}},
    {"wins_100", {"Aguerri", "Kampferprobt"}, {"Gagnez 100 combats.", "Gewinne 100 Kämpfe."}, {}},
    {"enemies_1000", {"Ferrailleur", "Schrottsammler"}, {"Battez 1 000 ennemis.", "Besiege 1.000 Gegner."}, {}},
    {"fled", {"Repli stratégique", "Taktischer Rückzug"}, {"Fuyez un combat.", "Flieh aus einem Kampf."}, {}},
    {"action_trigger", {"Appuyer sur la détente", "Abgedrückt"},
     {"Utilisez un Action Trigger.", "Setze einen Action Trigger ein."}, {}},
    {"action_trigger_100", {"Le doigt sur la détente", "Fingerspitzengefühl"},
     {"Utilisez 100 Action Triggers.", "Setze 100 Action Trigger ein."}, {}},
    {"hyper", {"Surrégime", "Volle Leistung"}, {"Activez un Hyper Mode.", "Aktiviere einen Hyper Mode."}, {}},
    {"final_strike", {"Tous sur le pont", "Alle Mann an Deck"},
     {"Réussissez un Final Strike.", "Führe einen Final Strike aus."}, {}},
    {"dna", {"Forme d'emprunt", "Geliehene Gestalt"},
     {"Prenez la forme d'un ennemi avec l'Action Trigger d'Axl (copie d'ADN).",
      "Nimm mit Axls Action Trigger die Gestalt eines Gegners an (DNA-Wechsel)."}, {}},
    {"flawless", {"Sans une égratignure", "Ohne einen Kratzer"},
     {"Battez un boss de l'histoire sans que l'équipe perde d'énergie vitale.",
      "Besiege einen Story-Boss, ohne dass jemand im Team Lebensenergie verliert."}, {}},
    {"fast_boss", {"Dégainé le premier", "Schnellzieher"},
     {"Battez un boss de l'histoire en moins de 90 secondes de combat.",
      "Besiege einen Story-Boss in weniger als 90 Sekunden Kampfzeit."}, {}},
    {"level_20", {"Étoile montante", "Aufsteiger"},
     {"Faites monter un personnage au niveau 20.", "Bringe eine Figur auf Level 20."}, {}},
    {"level_50", {"Chasseur d'élite", "Elite-Jäger"},
     {"Faites monter un personnage au niveau 50.", "Bringe eine Figur auf Level 50."}, {}},
    {"party_6", {"Équipe au complet", "Volle Truppe"},
     {"Ayez six personnages dans l'équipe en même temps.", "Habe sechs Figuren gleichzeitig im Team."}, {}},
    {"earn_100k", {"Chasseur de primes", "Kopfgeldjäger"},
     {"Gagnez 100 000 zenny au total.", "Verdiene insgesamt 100.000 Zenny."}, {}},
    {"spend_100k", {"Fièvre acheteuse", "Kaufrausch"},
     {"Dépensez 100 000 zenny au total.", "Gib insgesamt 100.000 Zenny aus."}, {}},
    {"treasure_1", {"Un point sur le radar", "Ein Punkt auf dem Radar"},
     {"Trouvez un trésor caché avec le radar Game Boy Advance.",
      "Finde einen versteckten Schatz mit dem Game-Boy-Advance-Radar."}, {}},
    {"treasure_all", {"Rien n'est oublié", "Nichts übersehen"},
     {"Trouvez tous les trésors cachés du radar GBA en une partie.",
      "Finde in einem Spiel alle versteckten Schätze des GBA-Radars."}, {}},
    {"fm_obtain_1", {"Détecteur de métaux", "Metalldetektor"},
     {"Obtenez un Métal de force.", "Erhalte ein Kraftmetall."}, {}},
    {"fm_obtain_25", {"Archives d'alliages", "Legierungsarchiv"},
     {"Obtenez 25 Métaux de force différents.", "Erhalte 25 verschiedene Kraftmetalle."}, {}},
    {"fm_obtain_50", {"Métal lourd", "Schwermetall"},
     {"Obtenez 50 Métaux de force différents.", "Erhalte 50 verschiedene Kraftmetalle."}, {}},
    {"fm_make_1", {"Sorti de la chaîne", "Frisch vom Band"},
     {"Créez un Métal de force au générateur.", "Veredle ein Kraftmetall am Generator."}, {}},
    {"fm_make_10", {"Habitué de l'atelier", "Stammgast der Werkstatt"},
     {"Créez 10 Métaux de force différents au générateur.", "Veredle 10 verschiedene Kraftmetalle am Generator."}, {}},
    {"fm_make_30", {"Maître métallurgiste", "Meister der Metallurgie"},
     {"Créez 30 Métaux de force différents au générateur.", "Veredle 30 verschiedene Kraftmetalle am Generator."}, {}},
    {"fm_full_party", {"Chargés à bloc", "Voll bestückt"},
     {"Remplissez chaque emplacement ouvert de Métal de force d'une équipe d'au moins trois.",
      "Belege alle offenen Kraftmetall-Plätze eines Teams aus drei oder mehr Figuren."}, {}},
    {"play_1h", {"On s'installe", "Eingewöhnt"},
     {"Jouez pendant une heure (comptée sur ce PC).", "Spiele eine Stunde lang (auf diesem PC gezählt)."}, {}},
    {"rush_first", {"Échauffement", "Aufwärmrunde"},
     {"Battez le premier boss d'un boss rush.", "Besiege den ersten Boss eines Boss-Rush."}, {}},
    {"rush_finish", {"L'épreuve", "Spießrutenlauf"}, {"Terminez un boss rush.", "Schließe einen Boss-Rush ab."}, {}},
    {"rush_full", {"Marathon", "Marathon"},
     {"Terminez un boss rush contre tous les boss de l'histoire.", "Schließe einen Boss-Rush gegen alle Story-Bosse ab."}, {}},
    {"ngplus_2", {"On remet ça", "Noch einmal von vorn"},
     {"Terminez une deuxième partie (nouvelle partie+).", "Beende einen zweiten Durchgang (Neues Spiel+)."}, {}},
    {"ngplus_5", {"La force de l'habitude", "Macht der Gewohnheit"},
     {"Terminez une cinquième partie (nouvelle partie+).", "Beende einen fünften Durchgang (Neues Spiel+)."}, {}},
    {"ngplus_strong", {"La barre plus haut", "Erhöhter Einsatz"},
     {"Battez le dernier ennemi de l'histoire en nouvelle partie+ avec des ennemis plus forts.",
      "Besiege den letzten Gegner der Geschichte in einem Neuen Spiel+ mit stärkeren Gegnern."}, {}},
    {"level_150", {"Sans plafond", "Nach oben offen"},
     {"Faites monter un personnage au niveau 150 (nouvelle partie+).", "Bringe eine Figur auf Level 150 (Neues Spiel+)."}, {}},
    {"solo_seven", {"Sept solistes", "Sieben Solisten"},
     {"Obtenez le badge Combats en solo de chacun des sept personnages.",
      "Erhalte das Abzeichen Solokämpfe mit allen sieben Figuren."}, {}},
    {"rush_iron", {"Volonté de fer", "Eiserner Wille"},
     {"Terminez un boss rush contre tous les boss de l'histoire sans soin entre les combats.",
      "Schließe einen Boss-Rush gegen alle Story-Bosse ohne Heilung zwischen den Kämpfen ab."}, {}},
    {"level_99", {"Hors normes", "Jenseits aller Skalen"},
     {"Faites monter un personnage au niveau 99.", "Bringe eine Figur auf Level 99."}, {}},
    {"game_over", {"Se relever", "Wieder auf den Beinen"},
     {"Voyez l'écran de game over.", "Sieh den Game-Over-Bildschirm."}, {}},
    {"rematch", {"Vieux rivaux", "Alte Rivalen"},
     {"Battez un boss revenu pour une revanche.", "Besiege einen Boss, der zur Revanche zurückkehrt."}, {}},
    {"secret_boss", {"Tout au fond", "Tief unten"},
     {"Battez %s, le défi secret du jeu.", "Besiege %s, die geheime Herausforderung des Spiels."}, {}},
};
// clang-format on

const Text* text_of(const char* id) {
    for (const Text& t : kTexts)
        if (std::strcmp(t.id, id) == 0) return &t;
    return nullptr;
}

const PortText kHidden{{"Hidden achievement", "Succès caché", "Verborgener Erfolg"}};
const PortText kLocked{{"Locked", "Verrouillé", "Gesperrt"}};  // (its width: check_texts)
const PortText kEmpty[3] = {
    {{"No achievement.", "Aucun succès.", "Kein Erfolg."}, 500},
    {{"None unlocked yet.", "Aucun succès obtenu.", "Noch keiner freigeschaltet."}, 500},
    {{"Every achievement is unlocked.", "Tous les succès sont obtenus.", "Alle Erfolge sind freigeschaltet."}, 500},
};
const PortText kNoteOff{{"Achievements are off (F1): nothing unlocks.", "Succès désactivés (F1) : rien ne se débloque.",
                         "Erfolge sind aus (F1): nichts wird freigeschaltet."},
                        592};
const PortText kNoteCheat{{"A cheat is or was on in this game: nothing unlocks.",
                           "Cheat actif dans cette partie : rien ne se débloque.",
                           "Cheat in diesem Spiel: nichts wird freigeschaltet."},
                          592};
const PortText kNoteEasier{{"Easier than Normal: the orange ones stay locked.",
                            "Plus facile que Normale : ceux en orange restent bloqués.",
                            "Leichter als Normal: die orangen bleiben gesperrt."},
                           592};

// The title, description and state of achievement `a` in the game language.
std::string title_of(const achievements::Info& a) {
    const int lang = port_language();
    const Text* t = lang ? text_of(a.id) : nullptr;
    return t && t->title[lang - 1] ? t->title[lang - 1] : a.title;
}

std::string description_of(const achievements::Info& a, int lang, bool unlocked) {
    const Text* t = lang ? text_of(a.id) : nullptr;
    const char* desc = t ? t->desc[lang - 1] : a.description;
    const char* locked = t ? t->locked[lang - 1] : a.lockedText;
    if (!unlocked && locked) return locked;
    if (!std::strstr(desc, "%s")) return desc;
    // (a boss's name, once unlocked: the game's own in the game language, or English, or a word)
    std::string boss = a.bossBattle ? discord_presence::event_boss(a.bossBattle, lang) : std::string();
    if (boss.empty() && a.bossBattle) boss = discord_presence::event_boss(a.bossBattle);
    if (boss.empty()) boss = lang == 1 ? "le boss" : lang == 2 ? "den Boss" : "the boss";
    char buf[320];
    std::snprintf(buf, sizeof(buf), desc, boss.c_str());
    return buf;
}

// "2026-11-27 14:03" as the language writes a date.
std::string date_of(const std::string& stamp) {
    int y = 0, m = 0, d = 0;
    if (std::sscanf(stamp.c_str(), "%d-%d-%d", &y, &m, &d) != 3) return stamp;
    char buf[32];
    const int lang = port_language();
    if (lang == 1) std::snprintf(buf, sizeof(buf), "%02d/%02d/%04d", d, m, y);
    else if (lang == 2) std::snprintf(buf, sizeof(buf), "%02d.%02d.%04d", d, m, y);
    else std::snprintf(buf, sizeof(buf), "%04d-%02d-%02d", y, m, d);
    return buf;
}

std::string progress_of(const achievements::Info& a) {
    if (a.hours) return clock(std::min(a.value, a.target) * 3600.0) + " / " + clock(a.target * 3600.0);
    return number(std::min(a.value, a.target)) + " / " + number(a.target);
}

// ---- state (kept while the program runs, like the other pages)
int g_filter = 0;  // 0 all, 1 unlocked, 2 locked
int g_index = 0;   // the cursor's achievement
int g_top = 0;     // the first row shown
std::vector<achievements::Info> g_all;
std::vector<int> g_list;  // the achievements the filter keeps
bool g_checked[3] = {};

PortLine g_title[kRows], g_state[kRows], g_desc[kDescLines], g_filterLine, g_total;

void update_list() {
    const int n = achievements::count();
    g_all.clear();
    for (int i = 0; i < n; ++i) g_all.push_back(achievements::info(i));
    g_list.clear();
    for (int i = 0; i < n; ++i) {
        const bool done = !g_all[static_cast<size_t>(i)].unlocked.empty();
        if (g_filter == 0 || (g_filter == 1 && done) || (g_filter == 2 && !done)) g_list.push_back(i);
    }
}

int cursor() {
    for (int i = 0; i < static_cast<int>(g_list.size()); ++i)
        if (g_list[static_cast<size_t>(i)] == g_index) return i;
    return -1;
}

void place(int index) {
    const int count = static_cast<int>(g_list.size());
    if (!count) return;
    index = std::clamp(index, 0, count - 1);
    g_index = g_list[static_cast<size_t>(index)];
    if (index < g_top) g_top = index;
    if (index >= g_top + kRows) g_top = index - kRows + 1;
    g_top = std::clamp(g_top, 0, std::max(0, count - kRows));
}

// The lines of a description: two at 24 pixels, else two in the small font (16 pixels).
std::vector<std::string> desc_lines(const std::string& text, s32& size) {
    size = 24;
    std::vector<std::string> lines = wrap(text, kDescRoom, 24);
    if (static_cast<int>(lines.size()) > kDescLines) {
        size = 16;
        lines = wrap(text, kDescRoom, 16);
    }
    return lines;
}

// Once per language: every title (at the widest state) and description (as if unlocked, with the
// boss's name) measured; the log names any that do not fit and how many need the small font.
void check_texts() {
    const int lang = port_language();
    if (g_checked[lang] || g_all.empty()) return;
    g_checked[lang] = true;
    int smallTitles = 0, smallDescs = 0, widest = 0;
    for (const achievements::Info& a : g_all) {
        achievements::Info b = a;
        std::string state = progress_of(b);
        if (b.progress) {
            b.value = b.target;
            state = progress_of(b);
        }
        const s32 stateW = std::max({text_width(state, 24), text_width("00/00/0000", 24), port_text_width(kLocked)});
        const s32 room = kRight - kNameX - stateW - 16;
        const std::string title = title_of(a);
        const s32 w = text_width(title, 24);
        widest = std::max<int>(widest, w);
        if (w > room) {
            ++smallTitles;
            check_room(text_width(title, 16), room, std::string("the title \"") + title + "\"");
        }
        for (const bool unlocked : {false, true}) {
            s32 size = 24;
            const std::string d = description_of(a, lang, unlocked);
            const std::vector<std::string> lines = desc_lines(d, size);
            if (size == 16 && unlocked) ++smallDescs;
            if (static_cast<int>(lines.size()) > kDescLines)
                log_warn("achievements page: \"%s\" needs %d lines in the small font", d.c_str(),
                         static_cast<int>(lines.size()));
        }
    }
    log_info("achievements page: %d achievements, the widest title %d pixels, %d titles and %d descriptions in the "
             "small font (language %d)",
             static_cast<int>(g_all.size()), widest, smallTitles, smallDescs, lang);
}

// A line at 24 pixels, or in the 16 pixel font (4 lower) when it is wider than `room` there.
void draw_fit(s16 x, s16 y, const PortLine& l, s16 color, s32 room) {
    const bool small = codes_width(l.codes, l.count, 24) > room;
    disp_port_line(x, static_cast<s16>(small ? y + 4 : y), l, color, 4, small ? 16 : 24);
    if (small) check_room(codes_width(l.codes, l.count, 16), room, "the title \"" + l.text + "\"");
}

}  // namespace

const PortText kAchievementsTitle{{"Achievements", "Succès", "Erfolge"}, 500};

void achievements_page_draw(u8* w, s16 dx) {
    update_list();
    check_texts();
    const int count = static_cast<int>(g_list.size());
    int cur = cursor();
    if (cur < 0) cur = 0;
    place(cur);
    cur = count ? cursor() : 0;
    for (int row = 0; row < 8; ++row)
        disp_sprite(static_cast<s16>(kBarX + dx), bar_y(row), 622, 0xFFFFFFFF, 18, 5, nullptr);
    const HostConfig& c = host_config();
    const bool easier = c.achievements && !difficulty::fights_not_easier();
    const u32 pulse = static_cast<u32>(static_cast<s32>(at<s16>(w, 36))) | 0xFF000000u;  // (the game's cursor box)
    for (int r = 0; r < kRows && g_top + r < count; ++r) {
        const int index = g_top + r;
        const achievements::Info& a = g_all[static_cast<size_t>(g_list[static_cast<size_t>(index)])];
        const bool done = !a.unlocked.empty();
        const s16 ty = text_y(r);
        if (index == cur) draw_box(static_cast<s16>(30 + dx), static_cast<s16>(bar_y(r) + 4), 24, pulse);
        // the state on the right: the date, the count, or "Locked" (orange while easier fights keep it locked)
        s16 stateColor = 7;
        if (done) {
            g_state[r].set(date_of(a.unlocked));
            stateColor = 5;
        } else {
            g_state[r].set(a.progress ? progress_of(a) : std::string(pick("Locked", "Verrouillé", "Gesperrt")));
            if (easier && a.easierBlocks) stateColor = 2;
        }
        disp_port_line(static_cast<s16>(kRight + dx), ty, g_state[r], stateColor, 4, 24, TextAlign::kRight);
        const s32 room = kRight - kNameX - codes_width(g_state[r].codes, g_state[r].count, 24) - 16;
        if (!done && a.hidden) {
            disp_port_text(static_cast<s16>(kNameX + dx), ty, kHidden, 7);
            continue;
        }
        g_title[r].set(title_of(a));
        draw_fit(static_cast<s16>(kNameX + dx), ty, g_title[r], done ? 1 : 0, room);
    }
    if (!count) disp_port_text(static_cast<s16>(kNameX + dx), text_y(0), kEmpty[g_filter], 7);
    // the cursor's description
    if (count) {
        const achievements::Info& a = g_all[static_cast<size_t>(g_index)];
        const bool done = !a.unlocked.empty();
        const std::string text = !done && a.hidden ? pick("Keep playing to find out what it is.",
                                                          "Continuez à jouer pour le découvrir.",
                                                          "Spiel weiter, um ihn zu entdecken.")
                                                   : description_of(a, port_language(), done);
        s32 size = 24;
        const std::vector<std::string> lines = desc_lines(text, size);
        for (int i = 0; i < kDescLines && i < static_cast<int>(lines.size()); ++i) {
            g_desc[i].set(lines[static_cast<size_t>(i)]);
            disp_port_line(static_cast<s16>(kNameX + dx), static_cast<s16>(text_y(kDescBar + i) + (size == 16 ? 4 : 0)),
                           g_desc[i], done || !a.hidden ? 0 : 7, 4, static_cast<s16>(size));
        }
    }
    // the filter and the place in the top band
    const char* filter = g_filter == 0   ? pick("All", "Tous", "Alle")
                         : g_filter == 1 ? pick("Unlocked", "Obtenus", "Freigeschaltet")
                                         : pick("Locked", "Verrouillés", "Gesperrt");
    char line[96];
    std::snprintf(line, sizeof(line), "{X}: %s %d/%d", filter, count ? cur + 1 : 0, count);
    g_filterLine.set(line);
    disp_port_line(kFilterRight, 20, g_filterLine, 0, 4, 24, TextAlign::kRight);
    check_room(codes_width(g_filterLine.codes, g_filterLine.count, 24),
               kFilterRight - 24 - port_text_width(kAchievementsTitle) - 24, "the filter \"" + g_filterLine.text + "\"");
    // the bottom band: why nothing unlocks, the orange ones, or the count unlocked
    const achievements::Summary s = achievements::summary();
    if (!s.tracking) disp_port_text(24, kNoteY, kNoteOff, 2);
    else if (s.cheated) disp_port_text(24, kNoteY, kNoteCheat, 2);
    else if (easier) disp_port_text(24, kNoteY, kNoteEasier, 2);
    else {
        const int all = static_cast<int>(g_all.size());
        int unlocked = 0;
        for (const achievements::Info& a : g_all) unlocked += !a.unlocked.empty();
        char total[96];
        std::snprintf(total, sizeof(total), pick("Unlocked: %d of %d (%d %%)", "Obtenus : %d sur %d (%d %%)",
                                                 "Freigeschaltet: %d von %d (%d %%)"),
                      unlocked, all, all ? unlocked * 100 / all : 0);
        g_total.set(total);
        disp_port_line(24, kNoteY, g_total);
    }
}

void achievements_page_input(u8* w) {
    update_list();
    const u32 trig = g_pad[0].trig;
    const u16 rep = g_pad[0].repeat;
    const int count = static_cast<int>(g_list.size());
    const int cur = std::max(0, cursor());
    if (trig & BTN_X) {
        g_filter = (g_filter + 1) % 3;
        update_list();
        place(std::max(0, cursor()));
        at<u16>(w, 40) = kSoundCursor;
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
