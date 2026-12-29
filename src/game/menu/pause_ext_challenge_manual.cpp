// port: the Extras book's page "Challenges" (pause_ext_manual.cpp, setting pause_menu_extras).
//
// Always listed. Two views, X switches between them while the game in play is a challenge run
// (platform/challenge.h: a new game started with rules from the Challenges window, or a save of one
// loaded) or can still become one (challenge::open_for_rules: the first boss is not beaten); in every other game
// the page shows the badges only.
//
// This run (the first view then): one bar per rule, its name and its state, ON (green),
// OFF (grey) or "Switched off" (orange: switched off during this run). Up/Down
// move the cursor (the Options page's choice box) over the rules; A on a rule that is on asks "Switch
// it off for this run?" ({A} yes, {X} or any other button of the page no); it never comes back then. A on a rule that is
// OFF asks "On for the rest of the run?" until the first boss is beaten; the small line says what the rule
// blocks, and with the question what happens to Force Metals that are worn. A rule that cannot be switched on
// (challenge::not_added: given up, lost, broken already as the save proves, or the first boss is beaten) says why in
// the bottom band, and A gives the buzzer. Solo battles shows who fights instead
// of ON (challenge::solo_fighter); with a chosen character its small line says that nobody else is in the
// party, and the question that the others come back (platform/party_options.h) and whether this character may
// still leave with the story (story_takes_out). Then a row below it says whose weapons are found
// (challenge::own_finds, platform/solo_finds.h); A or Left/Right changes it at once, without a question: it is no rule and costs no badge.
// With Axl one more row says how he gets the forms of his Action Trigger (challenge::boss_forms, platform/axl_forms.h):
// boss by boss with how many he has, which A gives up after a question while one is still locked (the buzzer once he has
// the original's first ones), or from the start (the buzzer: it cannot be changed to boss by boss).
// The bar below says what the run can still earn (while the page asks about switching a rule on: with it): a badge per rule
// on at the ending, or why nothing (a cheat, easier settings, every rule off, no rule yet), or, while the settings would
// cost the badges but have not been played with yet (challenge::outlook), what has to change: the encounter
// rate before the menu closes, the enemies, the EXP or the zenny before the next battle. An
// Ironman rule that a lost battle ended says "Lost" (challenge::ironman_lost). True Ironman says "True" instead of ON;
// its small line says what a lost battle costs, and with the question that the run then goes on after one
// (switched off like every rule: the badge is lost, and nothing locks the saves made from then on). The small line of No
// Sub Tanks says what the boxes of Tank Energy and Tank Parts hold (platform/tank_finds.h), and with the question that
// the closed ones are Tank boxes again and how many Tank Parts are lost with the ones opened before. The bottom band has the
// button, below it the code the run is shared with (run_code.h; small if it is a long one) and, beside the page
// indicator, small, the rule for every badge (no cheats, Normal or harder).
//
// Badges: one bar per badge (the rules, then three or more rules at once): its name, light yellow
// with the date it was earned (green) or grey with "Not earned". The last bar has the seven marks of the
// characters who fought a whole run alone: each name green once earned, grey before. The bottom band explains them (in a
// run that cannot earn any it says why), or outside a run says how to start one (New Game, or first the
// setting on Hints and markers); its small line has the rule for every badge.
//
// Nine bars fit, 34 pixels apart as on the page More options. Both views have more and scroll: the rules
// with the cursor (the bar of what the run can still earn stays), the badges with Up/Down. The rail at the
// right edge shows where the rows on screen are in the list.
#include "game/menu/menu_manual.h"

#include "common/log.h"
#include "game/field.h"
#include "game/game.h"
#include "game/mdlware.h"
#include "game/memory.h"
#include "game/port_text.h"
#include "platform/achievements.h"
#include "platform/axl_forms.h"
#include "platform/challenge.h"
#include "platform/difficulty.h"
#include "platform/host.h"
#include "platform/run_code.h"
#include "platform/tank_finds.h"

#include <algorithm>
#include <cstdio>
#include <string>

namespace {

constexpr s16 kBarX = 23, kBarY = 65, kBarStep = 34, kTextDy = 6;  // the options pages' bars (nine)
constexpr s16 kNoteY = 380, kSmallNoteY = 422;  // the bottom band: a line, a small one left of the page indicator
constexpr s16 kSmallNoteW = 380;
constexpr s16 kCodeY = 401, kSmallCodeY = 405;  // (between the two: the run's code)
constexpr s16 kBelowCodeY = 425;                // (the small line below a code at 24 pixels)
constexpr s32 kCodeW = 386;                     // (up to the page indicator)
constexpr s16 kNameX = 40, kRight = 600;
constexpr s16 kTopRight = 512;  // the top band, before the game's "{B}: Back"
constexpr s16 kSoundCursor = 0, kSoundDecide = 1, kSoundCancel = 2, kSoundBuzzer = 3;
constexpr int kBars = 9;
static_assert(kBarY + kBarStep * (kBars - 1) + 32 < kNoteY, "the page's bars reach its bottom band");
constexpr int kOutlookBar = kBars - 1;  // (the run view: below the rules)
constexpr int kRuleBars = kBars - 1;
constexpr int kBadgeRows = challenge::kBadgeFighters + 1;  // (the characters' marks share the last one)
constexpr s16 kRailX = 616, kRailW = 4;

const PortText kTitle{{"Challenges", "Défis", "Challenges"}, 500};
const PortText kNames[challenge::kBadgeFighters] = {
    {{"No items in battle", "Aucun objet en combat", "Keine Objekte im Kampf"}, 330},
    {{"No Sub Tanks", "Aucun Tank 2", "Kein Sub-Tank"}, 330},
    {{"No Hyper Mode", "Pas de Mode Hyper", "Kein Hypermodus"}, 330},
    {{"No running", "Aucune fuite", "Keine Flucht"}, 330},
    {{"No shop purchases", "Aucun achat", "Keine Einkäufe"}, 330},
    {{"No Force Metals", "Aucun Métal de force", "Kein Kraftmetall"}, 330},
    {{"Solo battles", "Combats en solo", "Solokämpfe"}, 330},
    {{"No random battles", "Aucun combat aléatoire", "Keine Zufallskämpfe"}, 330},
    {{"Ironman", "Ironman", "Ironman"}, 330},
    {{"No EXP", "Aucune EXP", "Keine EXP"}, 330},
    {{"Three or more rules at once", "Trois règles ou plus à la fois", "Drei oder mehr Regeln zugleich"}, 380},
};
const PortText kOn{{"ON", "ACTIVÉ", "AN"}, 220}, kOff{{"OFF", "DÉSACTIVÉ", "AUS"}, 220};
const PortText kBroken{{"Switched off", "Retiré", "Abgeschaltet"}, 220};
const PortText kLost{{"Lost", "Perdu", "Verloren"}, 220};  // (Ironman)
const PortText kTrue{{"True", "Véritable", "Echt"}, 220};  // (Ironman, challenge::true_ironman)
const PortText kSoloMarks{{"Solo:", "Solo :", "Solo:"}, 80};  // (the bar of the characters' marks)
// Solo battles: who fights (the names are the same in every language; the width is the Challenges window's)
const PortText kFirstFights{{"First in party", "Le premier", "Erster im Team"}, 200};
const PortText kFighterNames[challenge::kFighters] = {
    {{"X", "X", "X"}, 200},
    {{"Zero", "Zero", "Zero"}, 200},
    {{"Spider", "Spider", "Spider"}, 200},
    {{"Massimo", "Massimo", "Massimo"}, 200},
    {{"Marino", "Marino", "Marino"}, 200},
    {{"Cinnamon", "Cinnamon", "Cinnamon"}, 200},
    {{"Axl", "Axl", "Axl"}, 200},
};
const PortText kNotEarned{{"Not earned", "Non obtenu", "Nicht erhalten"}, 170};
const PortText kNote{{"{A}: Switch off, for the rest of the run.", "{A} : Retirer, pour le reste de la partie.",
                      "{A}: Abschalten, für den Rest des Durchgangs."},
                     592};
// (a rule that is off: it can still be switched on, or why it cannot, challenge::NotAdded's order)
const PortText kAdd{{"{A}: Switch on. Possible until the first boss.", "{A} : Activer. Possible jusqu'au premier boss.",
                     "{A}: Einschalten. Geht nur bis zum ersten Boss."},
                    592};
const PortText kNotAdded[] = {
    kAdd,
    {{"This rule was given up: it stays off.", "Règle abandonnée : elle reste inactive.",
      "Diese Regel wurde aufgegeben: Sie bleibt aus."},
     592},
    {{"This rule was lost: it stays off.", "Règle perdue : elle reste inactive.", "Diese Regel ist verloren: Sie bleibt aus."},
     592},
    {{"Rules can only be added until the first boss.", "Règles à ajouter avant le premier boss.",
      "Neue Regeln gibt es nur bis zum ersten Boss."},
     592},
    {{"Too late: you have run from a battle.", "Trop tard : vous avez déjà fui un combat.",
      "Zu spät: Du bist schon einmal geflohen."},
     592},
    {{"Too late: you have bought something.", "Trop tard : vous avez déjà fait un achat.",
      "Zu spät: Du hast schon etwas gekauft."},
     592},
    {{"Too late: there was a random battle.", "Trop tard : il y a eu un combat aléatoire.",
      "Zu spät: Es gab schon einen Zufallskampf."},
     592},
    {{"Too late: a battle has given EXP.", "Trop tard : un combat a donné de l'EXP.",
      "Zu spät: Ein Kampf hat schon EXP gebracht."},
     592},
};
const PortText kAskAdd{{"On for the rest of the run? {A}: Yes  {X}: No", "L'activer jusqu'à la fin ? {A} : Oui  {X} : Non",
                        "Bis zum Ende einschalten? {A}: Ja  {X}: Nein"},
                       592};
const PortText kAsk{{"Switch it off for this run? {A}: Yes  {X}: No", "La retirer pour cette partie ? {A} : Oui  {X} : Non",
                     "Für diesen Durchgang abschalten? {A}: Ja  {X}: Nein"},
                    592};
// the top band: the other view, or outside a run the badges earned ("%d/%d")
const PortText kToBadges{{"{X}: Badges", "{X} : Badges", "{X}: Abzeichen"}, 300};
const PortText kToRun{{"{X}: This run", "{X} : Cette partie", "{X}: Dieser Durchgang"}, 300};
const char* const kEarnedCount[3] = {"Earned: %d/%d", "Obtenus : %d/%d", "Erhalten: %d/%d"};
// what the run can still earn
const PortText kOutlook{{"At the ending: a badge for each rule still on.", "À la fin : un badge par règle encore active.",
                         "Am Ende: ein Abzeichen je Regel, die noch gilt."},
                        560};
const PortText kAllOff{{"Every rule is off: this run earns no badges.", "Toutes les règles retirées : aucun badge.",
                        "Alle Regeln aus: keine Abzeichen mehr."},
                       560};
// (before the first boss: rules can still be added, whether one was given up or not)
const PortText kNoneNow{{"No rule is on: no badges so far.", "Aucune règle active : pas encore de badge.",
                         "Keine Regel ist an: bisher keine Abzeichen."},
                        560};
const PortText kMarkCheat{{"A cheat was on in this run: it earns no badges.",
                           "Triche utilisée dans cette partie : aucun badge.",
                           "Cheat in diesem Durchgang: keine Abzeichen."},
                          560};
const PortText kMarkEasier{{"Settings easier than Normal: no badges.",
                            "Réglages plus faciles que Normal : aucun badge.",
                            "Leichter als Normal eingestellt: keine Abzeichen."},
                           560};
// The settings as they are now would cost the badges (challenge::outlook), the encounter rate as soon as the menu
// closes, the others with the next battle; %d: the most that keeps them (challenge::Easier's order)
const PortText kRaiseRate{{"Set Encounters to 100 % now, or no badges.",
                           "Mettez Rencontres à 100 %, sinon aucun badge.",
                           "Zufallskämpfe auf 100 %, sonst keine Abzeichen."},
                          560};
const PortText kRaiseEnemies{{"Set the enemies to 100 % or more, or no badges.",
                              "Ennemis à 100 % au moins, sinon aucun badge.",
                              "Gegner ab 100 %, sonst keine Abzeichen."},
                             560};
const char* const kLowerExp[3] = {"Set EXP to %d %% at most, or no badges.", "EXP à %d %% au plus, sinon aucun badge.",
                                  "EXP höchstens %d %%, sonst keine Abzeichen."};
const char* const kLowerZenny[3] = {"Set zenny to %d %% at most, or no badges.", "Zenny à %d %% au plus, sinon aucun badge.",
                                    "Zenny höchstens %d %%, sonst keine Abzeichen."};
constexpr s32 kOutlookW = 560;
const PortText kCondition{{"Badges only without cheats, on Normal or harder.",
                           "Badges : sans triche, en Normal ou plus difficile.",
                           "Abzeichen nur ohne Cheats und ab Normal."},
                          kSmallNoteW};
// (with the question about switching No Force Metals on, while somebody has one on)
const PortText kMetalsOff{{"Force Metals you wear now go into the stock.", "Les Métaux de force portés vont au stock.",
                           "Angelegtes Kraftmetall kommt in den Bestand."},
                          kSmallNoteW};
// (Solo battles with a chosen character: in place of the condition)
const PortText kNobodyElse{{"Nobody else is in the party.", "Personne d'autre dans l'équipe.",
                            "Sonst ist niemand im Team."},
                           kSmallNoteW};
const PortText kOthersBack{{"The others come back to the party.", "Les autres reviennent dans l'équipe.",
                            "Die anderen kommen ins Team zurück."},
                           kSmallNoteW};
const PortText kMayLeave{{"The others come back, the fighter may leave.", "Les autres reviennent, il pourra partir.",
                          "Die anderen kommen wieder, er kann später gehen."},
                         kSmallNoteW};
// (True Ironman; the second one with the question)
const PortText kTrueCost{{"One lost battle ends the run and locks its saves.", "Une défaite : partie finie, sauvegardes bloquées.",
                          "Niederlage: Durchgang vorbei, Spielstände gesperrt."},
                         kSmallNoteW};
const PortText kTrueEnds{{"No badge then. A defeat no longer ends the run.", "Plus de badge. Une défaite n'est plus la fin.",
                          "Kein Abzeichen. Niederlagen beenden nichts mehr."},
                         kSmallNoteW};
// (No Sub Tanks; the others with the question, "%d" the Tank Parts of boxes opened with something else in them)
const PortText kTanksWhat{{"Boxes of Tank Energy and Parts hold other things.", "Coffres Énergie et Pièces Tank : autre contenu.",
                           "Kisten für Tankenergie und -Teile: anderer Inhalt."},
                          kSmallNoteW};
const PortText kTanksBack{{"Closed boxes hold Tank Energy and Parts again.", "Coffres fermés : Énergie et Pièces Tank reviennent.",
                           "Geschlossene Kisten: wieder Tankenergie und -Teile."},
                          kSmallNoteW};
const char* const kTanksGone[3] = {"Tank boxes return. Tank Parts lost for good: %d", "Coffres Tank rétablis. Pièces Tank perdues : %d",
                                   "Tank-Kisten sind zurück. Tank-Teile verloren: %d"};
// (Solo battles with a chosen character: the row whose weapons are found; "%s" the character)
const PortText kFinds{{"Weapons found", "Armes trouvées", "Gefundene Waffen"}, 330};
const PortText kFindsAll{{"Everyone's", "De tous", "Von allen"}, 220};
const char* const kFindsOwn[3] = {"Only %s's", "Pour %s", "Nur für %s"};
const PortText kFindsNote{{"{A}: Change whose weapons are found.", "{A} : Changer les armes que l'on trouve.",
                           "{A}: Ändern, wessen Waffen gefunden werden."},
                          592};
const PortText kFindsFrom{{"For boxes still closed and the next battles.", "Pour les coffres fermés et les prochains combats.",
                           "Für geschlossene Kisten und die nächsten Kämpfe."},
                          kSmallNoteW};
// (with Axl: the row of his forms; "%d" how many he has)
const PortText kForms{{"Axl's forms", "Formes d'Axl", "Axls Formen"}, 330};
const PortText kFormsStart{{"From the start", "Dès le début", "Von Anfang an"}, 240};
const char* const kFormsBoss[3] = {"Boss by boss: %d/%d", "Boss par boss : %d/%d", "Boss für Boss: %d/%d"};
const PortText kFormsNote{{"{A}: Get the first forms now, as in the original.", "{A} : Obtenir les premières formes maintenant.",
                           "{A}: Die ersten Formen jetzt, wie im Original."},
                          592};
const PortText kFormsDone{{"Axl already has the first forms.", "Axl a déjà les premières formes.",
                           "Axl hat die ersten Formen schon."},
                          592};
const PortText kFormsAsk{{"Get them now, for good? {A}: Yes  {X}: No", "Maintenant, pour de bon ? {A} : Oui  {X} : Non",
                          "Jetzt und endgültig? {A}: Ja  {X}: Nein"},
                         592};
const PortText kFormsFixed{{"Boss by boss can only be chosen at the start.", "Boss par boss ne se choisit qu'au début.",
                            "Boss für Boss lässt sich nur am Anfang wählen."},
                           592};
const PortText kFormsWhat{{"His Action Trigger. The badges stay.", "Sa Gâchette Action. Les badges restent.",
                           "Sein Action Trigger. Die Abzeichen bleiben."},
                          kSmallNoteW};
// the badges view's explanation, or outside a run how to start one
const PortText kExplain{{"A badge for each rule kept on until the ending.", "Un badge par règle gardée jusqu'à la fin.",
                         "Ein Abzeichen je Regel, die bis zum Ende gilt."},
                        592};
// (with the characters' bar on screen)
const PortText kExplainMarks{{"Solo: one more for each character you chose.", "Solo : un de plus par personnage choisi.",
                              "Solo: eines mehr für jede gewählte Figur."},
                             592};
const PortText kHowTo{{"Choose rules at New Game or before the first boss.",
                       "Règles : à la nouvelle partie ou avant le 1er boss.",
                       "Regeln: bei Neues Spiel oder vor dem ersten Boss."},
                      592};
// (without the window after New Game: the option Challenges of the page Hints and markers)
const PortText kHowToOff{{"New game: add rules here before the first boss.",
                          "Nouvelle partie : règles ici, avant le 1er boss.",
                          "Regeln im neuen Spiel: hier, vor dem ersten Boss."},
                         592};

int g_cur = 0;                      // the run view's row
int g_ruleTop = 0, g_badgeTop = 0;  // the first row shown
bool g_asking = false;
bool g_badgesView = false;
u32 g_lastFrame = 0;
PortLine g_dates[challenge::kBadgeFighters], g_count, g_code, g_finds, g_forms, g_lower, g_tanks;

const char* pick(const char* e, const char* f, const char* g) {
    const int l = port_language();
    return l == 1 ? f : l == 2 ? g : e;
}

// The run view's rows: the rules in their order, with a chosen character the finds below Solo battles, with Axl his
// forms below those.
constexpr int kFindsRow = challenge::kSoloBattles + 1, kFormsRow = kFindsRow + 1;
int own_rows() { return challenge::solo_fighter() < 0 ? 0 : challenge::solo_fighter() == challenge::kAxl ? 2 : 1; }
int rows() { return challenge::kRules + own_rows(); }
bool finds_row(int row) { return row == kFindsRow && own_rows() > 0; }
bool forms_row(int row) { return row == kFormsRow && own_rows() > 1; }
bool forms_to_get() { return axl_forms::locked() != 0; }  // (else giving the choice up would give him nothing)
challenge::Rule rule_of(int row) { return static_cast<challenge::Rule>(row > challenge::kSoloBattles ? row - own_rows() : row); }

s16 bar_y(int row) { return static_cast<s16>(kBarY + kBarStep * row); }
s16 text_y(int row) { return static_cast<s16>(bar_y(row) + kTextDy); }

void draw_bar(int row, s16 dx) { disp_sprite(static_cast<s16>(kBarX + dx), bar_y(row), 622, 0xFFFFFFFF, 18, 5, nullptr); }

// The rail beside the bars 0..`bars` - 1 of a list of `count` rows, from row `top` on.
void draw_rail(int bars, int top, int count, s16 dx) {
    const s16 x = static_cast<s16>(kRailX + dx), y = bar_y(0), h = static_cast<s16>(kBarStep * bars - 2);
    disp_panel(x, y, static_cast<s16>(x + kRailW), static_cast<s16>(y + h), 0x20305080u, 18, 5);
    disp_panel(x, static_cast<s16>(y + h * top / count), static_cast<s16>(x + kRailW),
               static_cast<s16>(y + h * (top + bars) / count), 0x90B0F0FFu, 18, 4);
}

void draw_box(s16 x, s16 y, int middles, u32 color) {  // a choice box of the Options page (631..633)
    disp_sprite(x, y, 631, color, 18, 4, nullptr);
    for (int i = 0; i < middles; ++i) disp_sprite(static_cast<s16>(x + 2 + 24 * i), y, 632, color, 18, 4, nullptr);
    disp_sprite(static_cast<s16>(x + 2 + 24 * middles), y, 633, color, 18, 4, nullptr);
}

// The page has the run's view: a challenge run, or a game that can still become one.
bool run_view() { return challenge::active() || challenge::open_for_rules(); }

// A visit starts with a frame without the page before it: the question is gone, and the view is the
// run's if the page has it, else the badges'.
void continuity() {
    const u32 now = host_frame_count();
    if (now != g_lastFrame && now != g_lastFrame + 1) {
        g_asking = false;
        g_badgesView = !run_view();
    }
    g_lastFrame = now;
    if (!run_view()) g_badgesView = true;
    g_cur = std::min(g_cur, rows() - 1);
    g_ruleTop = std::min(g_ruleTop, rows() - kRuleBars);
}

// "2026-12-09 19:40" as the language writes a date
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

// The story still takes this character out of the party (its pl_del calls; only the rule keeps the chosen
// fighter in): Zero at the end of chapter 1 and again in chapter 6 (flag 384), Massimo in chapter 3 (flag
// 784, until he returns), Spider at the end of chapter 6 unless the player's option keeps him.
bool story_takes_out(int id) {
    switch (id) {
    case 1: return g_scenario < 6 || (g_scenario == 6 && !check_flag(384));
    case 2: return g_scenario <= 6 && !host_config().spiderStays;
    case 3: return g_scenario < 3 || (g_scenario == 3 && !check_flag(784));
    default: return false;
    }
}

// The rule under the cursor of the run view, kRules on a row that is none; it can be switched on.
int rule_at_cursor() { return finds_row(g_cur) || forms_row(g_cur) ? challenge::kRules : rule_of(g_cur); }
bool can_add(int r) {
    return r < challenge::kRules && !challenge::blocks(static_cast<challenge::Rule>(r)) &&
           challenge::not_added(static_cast<challenge::Rule>(r)) == challenge::NotAdded::kNo;
}

bool any_to_add() {
    for (int r = 0; r < challenge::kRules; ++r)
        if (can_add(r)) return true;
    return false;
}

// Somebody in the party has a Force Metal on.
bool metals_worn() {
    const u8 count = mem<u8>(0x804A3294);  // (the party: {u8 count, u8 id[7]}; a status block has four at +192)
    for (u8 i = 0; i < count && i < 7; ++i)
        for (u32 k = 0; k < 4; ++k)
            if (const u8 id = mem<u8>(0x804A3295u + i); id < 7 && mem<s16>(0x804A2CA8u + 212u * id + 192u + 2u * k) > 0) return true;
    return false;
}

// The reason a run earns no badges (orange), null: it can earn them. (Without a rule nothing marks a game: an earlier
// cheat does with the first one that is switched on.)
const PortText* mark_note() {
    const u32 m = challenge::marks();
    if ((m & challenge::kMarkCheat) || (!challenge::rules() && challenge::open_for_rules() && achievements::game_cheated()))
        return &kMarkCheat;
    if (m & challenge::kMarkEasier) return &kMarkEasier;
    return nullptr;
}

// The ninth bar of the run view, with the rules `added` (the question about switching one on).
void draw_outlook(s16 x, s16 y, u32 added) {
    if (const PortText* mark = mark_note()) return disp_port_text(x, y, *mark, 2);
    if (!challenge::rules() && !added) return disp_port_text(x, y, any_to_add() ? kNoneNow : kAllOff, 7);
    const challenge::Easier easier = challenge::outlook(added);
    if (easier == challenge::Easier::kNo) return disp_port_text(x, y, kOutlook);
    if (easier == challenge::Easier::kFights) return disp_port_text(x, y, kRaiseEnemies, 2);
    if (easier == challenge::Easier::kEncounters) return disp_port_text(x, y, kRaiseRate, 2);
    char line[96];
    std::snprintf(line, sizeof(line), (easier == challenge::Easier::kExp ? kLowerExp : kLowerZenny)[port_language()],
                  difficulty::reward_limit(difficulty::percent(difficulty::kEnemyHp),
                                           difficulty::percent(difficulty::kEnemyDamage)));
    g_lower.set(line);
    static bool logged = false;
    if (const s32 w = codes_width(g_lower.codes, g_lower.count, 24); w > kOutlookW && !logged) {
        logged = true;
        log_warn("challenge: \"%s\" is %d pixels wide, its place has %d", line, static_cast<int>(w), static_cast<int>(kOutlookW));
    }
    disp_port_line(x, y, g_lower, 2);
}

// The question about No Sub Tanks: the Tank Parts of the boxes opened with something else in them do not come back.
void draw_tanks_gone(s16 y) {
    char line[96];
    std::snprintf(line, sizeof(line), kTanksGone[port_language()], tank_finds::parts_gone());
    g_tanks.set(line);
    static bool logged = false;
    if (const s32 w = codes_width(g_tanks.codes, g_tanks.count, 16); w > kSmallNoteW && !logged) {
        logged = true;
        log_warn("challenge: \"%s\" is %d pixels wide, its place has %d", line, static_cast<int>(w), static_cast<int>(kSmallNoteW));
    }
    disp_port_line(24, y, g_tanks, 2, 4, 16);
}

void draw_run(u8* w, s16 dx) {
    const u32 pulse = static_cast<u32>(static_cast<s32>(at<s16>(w, 36))) | 0xFF000000u;  // (the game's cursor box)
    if (g_cur < g_ruleTop) g_ruleTop = g_cur;
    if (g_cur >= g_ruleTop + kRuleBars) g_ruleTop = g_cur - kRuleBars + 1;
    for (int bar = 0; bar < kRuleBars; ++bar) {
        const int row = g_ruleTop + bar;
        const s16 ty = text_y(bar);
        draw_bar(bar, dx);
        if (row == g_cur) draw_box(static_cast<s16>(30 + dx), static_cast<s16>(bar_y(bar) + 4), 24, pulse);
        if (finds_row(row)) {
            const bool own = challenge::own_finds();
            char line[48];
            std::snprintf(line, sizeof(line), kFindsOwn[port_language()], challenge_fighter_text(challenge::solo_fighter()).text[0]);
            g_finds.set(line);
            disp_port_text(static_cast<s16>(kNameX + dx), ty, kFinds);
            if (own) disp_port_line(static_cast<s16>(kRight + dx), ty, g_finds, 5, 4, 24, TextAlign::kRight);
            else disp_port_text(static_cast<s16>(kRight + dx), ty, kFindsAll, 7, 4, 24, TextAlign::kRight);
            continue;
        }
        if (forms_row(row)) {
            char line[48];
            std::snprintf(line, sizeof(line), kFormsBoss[port_language()], axl_forms::count(), axl_forms::kForms);
            g_forms.set(line);
            disp_port_text(static_cast<s16>(kNameX + dx), ty, kForms);
            if (challenge::boss_forms()) disp_port_line(static_cast<s16>(kRight + dx), ty, g_forms, 5, 4, 24, TextAlign::kRight);
            else disp_port_text(static_cast<s16>(kRight + dx), ty, kFormsStart, 7, 4, 24, TextAlign::kRight);
            continue;
        }
        const challenge::Rule r = rule_of(row);
        disp_port_text(static_cast<s16>(kNameX + dx), ty, kNames[r]);
        const bool on = challenge::blocks(r);
        const bool broken = (challenge::broken() >> r) & 1u;
        const PortText& onText = r == challenge::kSoloBattles ? challenge_fighter_text(challenge::solo_fighter())
                                 : r == challenge::kIronman && challenge::true_ironman() ? kTrue
                                                                                         : kOn;
        const PortText& brokenText = r == challenge::kIronman && challenge::ironman_lost() ? kLost : kBroken;
        disp_port_text(static_cast<s16>(kRight + dx), ty, on ? onText : broken ? brokenText : kOff, on ? 5 : broken ? 2 : 7,
                       4, 24, TextAlign::kRight);
    }
    draw_rail(kRuleBars, g_ruleTop, rows(), dx);
    // what the run can still earn; below the button and the rule for every badge
    const int rule = rule_at_cursor();
    const bool add = can_add(rule);
    draw_bar(kOutlookBar, dx);
    draw_outlook(static_cast<s16>(kNameX + dx), text_y(kOutlookBar), g_asking && add ? 1u << rule : 0);
    const bool forms = forms_row(g_cur);
    const PortText& formsNote = !challenge::boss_forms() ? kFormsFixed : forms_to_get() ? kFormsNote : kFormsDone;
    const bool off = rule < challenge::kRules && !challenge::blocks(static_cast<challenge::Rule>(rule));
    const PortText& note = finds_row(g_cur) ? kFindsNote
                           : forms          ? formsNote
                           : off ? kNotAdded[static_cast<int>(challenge::not_added(static_cast<challenge::Rule>(rule)))]
                                 : kNote;
    disp_port_text(24, kNoteY, !g_asking ? note : forms ? kFormsAsk : add ? kAskAdd : kAsk, g_asking ? 1 : 0);
    const int fighter = g_cur == challenge::kSoloBattles ? challenge::solo_fighter() : -1;
    const PortText& afterwards = story_takes_out(fighter) ? kMayLeave : kOthersBack;
    const bool ruleRow = !finds_row(g_cur) && !forms;
    const bool trueIronman = ruleRow && rule_of(g_cur) == challenge::kIronman && challenge::true_ironman();
    const bool tanks = ruleRow && rule_of(g_cur) == challenge::kNoSubTanks && challenge::blocks(challenge::kNoSubTanks);
    // the code the run is shared with (run_code.h; F1 copies it), at 24 pixels if it ends before the page indicator:
    // in the small font 5 and S, 8 and B are hard to tell apart
    bool large = false;
    if (!run_code::active().empty()) {
        g_code.set(pick("Code: ", "Code : ", "Code: ") + run_code::active());
        large = codes_width(g_code.codes, g_code.count, 24) <= kCodeW;
        disp_port_line(24, large ? kCodeY : kSmallCodeY, g_code, 1, 4, large ? 24 : 16);
    }
    const s16 smallY = large ? kBelowCodeY : kSmallNoteY;
    if (tanks && g_asking && tank_finds::parts_gone())
        draw_tanks_gone(smallY);
    else
        disp_port_text(24, smallY,
                       finds_row(g_cur) ? kFindsFrom
                       : forms          ? kFormsWhat
                       : trueIronman    ? (g_asking ? kTrueEnds : kTrueCost)
                       : tanks          ? (g_asking ? kTanksBack : kTanksWhat)
                       : add && !g_asking ? challenge_rule_help(rule)
                       : add && rule == challenge::kNoForceMetals && metals_worn() ? kMetalsOff
                       : fighter < 0    ? kCondition
                       : g_asking       ? afterwards
                                        : kNobodyElse,
                       7, 4, 16);
    disp_port_text(kTopRight, 20, kToBadges, 0, 4, 24, TextAlign::kRight);
}

// The bar of the characters who fought a whole run alone, from X to Axl.
void draw_marks(s16 x, s16 y) {
    constexpr int kLabelW = 88;  // (the names spread over the rest of the bar)
    s32 names = 0;
    for (const PortText& name : kFighterNames) names += port_text_width(name, 16);
    const s32 gap = (kRight - kNameX - kLabelW - names) / (challenge::kFighters - 1);
    disp_port_text(x, y, kSoloMarks, challenge::fighter_badges_earned() ? 1 : 7);
    s32 at = x + kLabelW;
    for (int f = 0; f < challenge::kFighters; ++f) {
        const bool earned = !challenge::badge_date(challenge::kBadgeFighters + f).empty();
        disp_port_text(static_cast<s16>(at), static_cast<s16>(y + 5), kFighterNames[f], earned ? 5 : 7, 4, 16);
        at += port_text_width(kFighterNames[f], 16) + gap;
    }
}

void draw_badges(s16 dx) {
    const s16 x = static_cast<s16>(kNameX + dx);
    for (int bar = 0; bar < kBars; ++bar) {
        const int b = g_badgeTop + bar;
        const s16 ty = text_y(bar);
        draw_bar(bar, dx);
        if (b == challenge::kBadgeFighters) {
            draw_marks(x, ty);
            continue;
        }
        const std::string date = challenge::badge_date(b);
        disp_port_text(x, ty, kNames[b], date.empty() ? 7 : 1);
        if (date.empty()) {
            disp_port_text(static_cast<s16>(kRight + dx), ty, kNotEarned, 7, 4, 24, TextAlign::kRight);
        } else {
            g_dates[b].set(date_of(date));
            disp_port_line(static_cast<s16>(kRight + dx), ty, g_dates[b], 5, 4, 24, TextAlign::kRight);
        }
    }
    draw_rail(kBars, g_badgeTop, kBadgeRows, dx);
    const bool run = run_view();
    const PortText* mark = challenge::active() ? mark_note() : nullptr;
    if (mark) disp_port_text(24, kNoteY, *mark, 2);
    else if (g_badgeTop == kBadgeRows - kBars) disp_port_text(24, kNoteY, kExplainMarks);
    else disp_port_text(24, kNoteY, run ? kExplain : host_config().challengeSelect ? kHowTo : kHowToOff);
    disp_port_text(24, kSmallNoteY, kCondition, 7, 4, 16);
    if (run) {
        disp_port_text(kTopRight, 20, kToRun, 0, 4, 24, TextAlign::kRight);
    } else {
        char line[64];
        std::snprintf(line, sizeof(line), kEarnedCount[port_language()], challenge::badges_earned(), challenge::kBadges);
        g_count.set(line);
        disp_port_line(kTopRight, 20, g_count, 0, 4, 24, TextAlign::kRight);
    }
}

}  // namespace

const PortText& challenge_page_title() { return kTitle; }

const PortText& challenge_fighter_text(int fighter) {
    return fighter >= 0 && fighter < challenge::kFighters ? kFighterNames[fighter] : kFirstFights;
}

void challenge_page_draw(u8* w, s16 dx) {
    continuity();
    if (g_badgesView) draw_badges(dx);
    else draw_run(w, dx);
}

void challenge_page_input(u8* w) {
    continuity();
    const u32 trig = g_pad[0].trig;
    const u16 rep = g_pad[0].repeat;
    if (g_asking) {
        // A: yes; X or any other button of the page: no (B, L/R and Y are the book's)
        if (trig & BTN_A) {
            g_asking = false;
            if (forms_row(g_cur)) challenge::all_forms();
            else if (can_add(rule_at_cursor())) challenge::switch_on(rule_of(g_cur));
            else challenge::switch_off(rule_of(g_cur));
            at<u16>(w, 40) = kSoundDecide;
        } else if (trig & (BTN_X | BTN_UP | BTN_DOWN | BTN_LEFT | BTN_RIGHT)) {
            g_asking = false;
            at<u16>(w, 40) = kSoundCancel;
        }
        return;
    }
    if ((trig & BTN_X) && run_view()) {  // (else there are only the badges)
        g_badgesView = !g_badgesView;
        at<u16>(w, 40) = kSoundCursor;
        return;
    }
    if (g_badgesView) {  // (it only shows)
        const int top = std::clamp(g_badgeTop + (rep & BTN_DOWN ? 1 : 0) - (rep & BTN_UP ? 1 : 0), 0, kBadgeRows - kBars);
        if (top != g_badgeTop) at<u16>(w, 40) = kSoundCursor;
        g_badgeTop = top;
        return;
    }
    if (rep & (BTN_UP | BTN_DOWN)) {
        g_cur = (g_cur + ((rep & BTN_UP) ? rows() - 1 : 1)) % rows();
        at<u16>(w, 40) = kSoundCursor;
    } else if (finds_row(g_cur)) {
        if (!(trig & (BTN_A | BTN_LEFT | BTN_RIGHT))) return;
        challenge::set_own_finds(!challenge::own_finds());
        at<u16>(w, 40) = kSoundDecide;
    } else if (trig & BTN_A) {
        if (forms_row(g_cur) ? forms_to_get() : challenge::blocks(rule_of(g_cur)) || can_add(rule_of(g_cur))) {
            g_asking = true;
            at<u16>(w, 40) = kSoundDecide;
        } else {
            at<u16>(w, 40) = kSoundBuzzer;  // (a rule that stays off; no form left to get)
        }
    }
}

void challenge_page_leave() { g_asking = false; }

bool challenge_page_back() {
    if (!g_asking) return false;
    g_asking = false;
    return true;
}
