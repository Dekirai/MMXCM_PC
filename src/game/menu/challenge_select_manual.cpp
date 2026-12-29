// port: the Challenges window of the title screen (setting challenge_select, platform/challenge.h).
//
// After the title's New Game (and a New Game+ the F1 Extras tab starts) title_task (game.cpp) opens
// this window over the title instead of starting at once: a window drawn as the load recap's
// (disp_panel), the rules in the game's font and language, each ON or OFF (all OFF when it opens),
// and Start. Up/Down move (wrapping, the cursor sound), A or Left/Right switch the cursor's rule (the
// decide sound; once per press), A on Start or START starts the new game with the rules chosen
// (challenge::choose, taken by start_new_game), B goes back to the title's menu (the cancel sound).
// Under the subtitle: until when rules can be switched on and off later (the field menu's page
// Challenges). Above Start: what the randomizer does with the next new game (its settings are the F1
// Extras tab's: off, or the preset with the code or "new seed"). Under Start: what the cursor's rule
// blocks (on Start that the settings are too easy for the badges, if they are), then the buttons. Each name has room up to the widest ON/OFF value (the width check of
// port_text warns before the two could touch). Nothing of the game's memory is used.
//
// Solo battles has more than ON and OFF: Left/Right go through OFF, the first of the formation and the
// seven characters (challenge::solo_fighter), its help line says what the choice does. A switches it as
// the other rules, on with the first of the formation. With a chosen character the run also has the choice whose
// weapons are found (challenge::own_finds, platform/solo_finds.h): small, left of the name, "own weapons" (every
// time the window opens) or "all weapons"; Y changes it, and the help line then says what it does. It has no row of
// its own: the window of a New Game+ with a code is as high as the screen. With Axl a row of its own comes below, the
// rows moving closer together for it: the forms of his Action Trigger, from the start or boss by boss
// (challenge::boss_forms, platform/axl_forms.h).
//
// Ironman has three values: OFF, Standard (what the rule is: a lost battle ends it) and True (a lost battle ends the
// whole run, challenge::true_ironman). A and Right go on through them, Left back; the help line says what each costs.
//
// A New Game+ has one more line above the rules: what comes along from the cleared game (new_game_plus.h).
// Left/Right go through Everything, Levels only and Custom; A opens a second page with the choice and
// its six groups, each ON or OFF (switching one makes the choice Custom; Custom remembers its groups).
// The window opens with the last choice; Start keeps it in settings.ini (ngplus_carry, ngplus_custom),
// where ngplus::apply reads it. Below it the line "Enemies": how strong they are in the New Game+
// (platform/ngplus_enemies.h; Left/Right and A go through its three choices; ngplus_enemies, kept the
// same way, and changed later on the field menu's Extras page "More options").
//
// A code chosen for the next new game (setting run_code, platform/run_code.h) opens the window with its rules,
// its fighter and, in a New Game+, its enemies, and with the cursor on Start; nothing is taken before Start.
// The two small lines under the title then are the code (or that the choices are no longer its own) and the
// difficulty and encounter rate it asks for, orange while Start is going to change the player's settings (so is
// the value of the line "Enemies"). A code with a problem (mistyped, newer, for the other kind of new game)
// says so there, and the window is as without one. X removes the code.
#include "game/menu/menu_manual.h"

#include "common/log.h"
#include "game/engine.h"
#include "game/game.h"
#include "game/mdlware.h"
#include "game/memory.h"
#include "game/port_text.h"
#include "game/sound.h"
#include "platform/challenge.h"
#include "platform/difficulty.h"
#include "platform/host.h"
#include "platform/new_game_plus.h"
#include "platform/ngplus_enemies.h"
#include "platform/randomizer.h"
#include "platform/run_code.h"
#include "platform/settings.h"

#include <algorithm>
#include <cstdio>
#include <set>
#include <string>

namespace {

constexpr s16 kX0 = 96, kX1 = 544;
constexpr s16 kBottom = 412;   // the window's bottom: right above the title's copyright line (y 416)
constexpr s16 kNameX = 120, kValueX = 520;
constexpr s16 kHead = 74;      // the window's top to the first row: the title and two small lines
constexpr s16 kHeadPlus = 56;  // ... in a New Game+, whose window has twelve rows: the title and one small line
constexpr s16 kFoot = 90;      // the last row's end to the window's bottom: the randomizer, Start, help, buttons
constexpr s16 kStep = 23, kStepPlus = 21;  // from row to row: ten and twelve rows of the 24 px font (top 18 and 14)
constexpr s16 kStepCode = 20;  // ... twelve rows below two small lines, with a run code (top 8)
// ... with the row of Axl's forms: eleven rows (top 17), thirteen (top 6) and thirteen with a run code (top 5)
constexpr s16 kStepAxl = 21, kStepPlusAxl = 20, kStepCodeAxl = 19;
constexpr s16 kHeadCodeAxl = 70;
constexpr s16 kStartDy = 24;   // the last row's end to Start
// a name and its value: kNameW + kValueW + a 16 px gap = kValueX - kNameX
constexpr int kNameW = 264, kValueW = 120;
static_assert(kNameX + kNameW + 16 <= kValueX - kValueW);
// ... and of the line "Carry over", whose values are longer than ON / OFF
constexpr int kCarryNameW = 170, kCarryValueW = 214;
static_assert(kNameX + kCarryNameW + 16 <= kValueX - kCarryValueW);
// ... and of Solo battles, whose value can be a character's name or "First in party" (kFighterW)
constexpr int kSoloNameW = 184, kFighterW = 200;
static_assert(kNameX + kSoloNameW + 16 <= kValueX - kFighterW);
constexpr s16 kInside = 416;  // (the window's inside: a long help line)

const PortText kTitle{{"Challenges", "Défis", "Challenges"}, 380};
const PortText kSubtitle{{"Rules for this playthrough, all optional", "Règles de cette partie, toutes facultatives",
                          "Regeln für diesen Durchgang, alle freiwillig"},
                         380};
const PortText kNames[challenge::kRules] = {
    {{"No items in battle", "Aucun objet en combat", "Keine Objekte im Kampf"}, kNameW},
    {{"No Sub Tanks", "Aucun Tank 2", "Kein Sub-Tank"}, kNameW},
    {{"No Hyper Mode", "Pas de Mode Hyper", "Kein Hypermodus"}, kNameW},
    {{"No running", "Aucune fuite", "Keine Flucht"}, kNameW},
    {{"No shop purchases", "Aucun achat", "Keine Einkäufe"}, kNameW},
    {{"No Force Metals", "Aucun Métal de force", "Kein Kraftmetall"}, kNameW},
    {{"Solo battles", "Combats en solo", "Solokämpfe"}, kSoloNameW},
    {{"No random battles", "Aucun combat aléatoire", "Keine Zufallskämpfe"}, kNameW},
    {{"Ironman", "Ironman", "Ironman"}, kNameW},
    {{"No EXP", "Aucune EXP", "Keine EXP"}, kNameW},
};
const PortText kHelp[challenge::kRules] = {
    {{"Item cannot be chosen in battle.", "Objet est bloqué en combat.", "Objekt ist im Kampf gesperrt."}, 380},
    {{"Sub Tanks blocked. Their boxes hold other things.", "Tank 2 bloqué. Ses coffres : autre contenu.",
      "Sub-Tanks gesperrt. Ihre Kisten: anderer Inhalt."},
     380},
    {{"Hyper Mode cannot be activated.", "Le Mode Hyper ne s'active pas.", "Hypermodus lässt sich nicht starten."},
     380},
    {{"Run is blocked in every battle.", "Fuite bloquée dans tous les combats.", "Flucht ist in jedem Kampf gesperrt."},
     380},
    {{"Shops sell nothing. Selling still works.", "Achats bloqués. La vente reste possible.",
      "Kaufen gesperrt. Verkaufen geht weiter."},
     380},
    {{"Force Metals cannot be equipped.", "Les Métaux de force ne s'équipent pas.",
      "Kraftmetall kann nicht angelegt werden."},
     380},
    {{"Only the first of the party fights.", "Seul le premier de l'équipe combat.", "Nur der Erste im Team kämpft."}, 380},
    {{"Only the battles of the story start.", "Seuls les combats de l'histoire ont lieu.",
      "Nur die Kämpfe der Story finden statt."},
     380},
    {{"One lost battle and this rule is lost.", "Une seule défaite et la règle est perdue.",
      "Eine Niederlage und die Regel ist verloren."},
     380},
    {{"Nobody gains EXP. Only for experts.", "Personne ne gagne d'EXP. Pour experts.",
      "Niemand bekommt EXP. Nur für Experten."},
     380},
};
const PortText kOn{{"ON", "ACTIVÉ", "AN"}, kValueW}, kOff{{"OFF", "DÉSACTIVÉ", "AUS"}, kValueW};
// ... and of Ironman, by its value
const PortText kIronman[2] = {{{"Standard", "Standard", "Standard"}, kValueW}, {{"True", "Véritable", "Echt"}, kValueW}};
const PortText kTrueHelp{{"One lost battle ends the run and locks its saves.", "Une défaite : partie finie, sauvegardes bloquées.",
                          "Niederlage: Durchgang vorbei, Spielstände gesperrt."},
                         kInside};
const PortText kStart{{"Start", "Commencer", "Starten"}, 300};
const PortText kStartHelp{{"Starts the new game with these rules.", "Lance la partie avec ces règles.",
                           "Startet das Spiel mit diesen Regeln."},
                          380};
// (the difficulty or the encounter rate in force after Start, with a rule on: challenge::easier)
const PortText kEasierHelp{{"With these settings the run earns no badges.", "Avec ces réglages, la partie n'a aucun badge.",
                            "Mit diesen Einstellungen: keine Abzeichen."},
                           380};
const PortText kButtons{{"{A}: ON/OFF  {START}: Start  {B}: Back", "{A} : Choisir  {START} : Commencer  {B} : Retour",
                         "{A}: AN/AUS  {START}: Starten  {B}: Zurück"},
                        380};
// Solo battles: how to choose the fighter, what a chosen one means ("%s": the character), its buttons
const PortText kSoloOff{{"←/→: choose who fights alone.", "←/→ : choisir qui combat en solo.",
                         "←/→: wählen, wer allein kämpft."},
                        380};
const char* const kSoloX[3] = {"X fights alone, whatever the formation.", "X combat en solo, peu importe la formation.",
                               "X kämpft allein, egal in welcher Formation."};
const char* const kSoloJoins[3] = {"%s is there from the start and fights alone.",
                                   "%s est là dès le début et combat en solo.",
                                   "%s ist von Anfang an dabei und kämpft allein."};
const PortText kSoloButtons{{"{A}: ON/OFF  ←/→: Fighter  {START}: Start  {B}: Back",
                             "{A} : Choisir  ←/→ : Perso  {START} : Commencer  {B} : Retour",
                             "{A}: AN/AUS  ←/→: Kämpfer  {START}: Starten  {B}: Zurück"},
                            424};  // (the window's inside)
// ... and with a chosen one: whose weapons are found (the tag beside the name, what Y chose)
const PortText kFindsTag[2] = {{{"all weapons", "toutes armes", "alle Waffen"}, 110},
                               {{"own weapons", "ses armes", "eigene Waffen"}, 110}};
const char* const kFindsHelp[2][3] = {
    {"Everyone's weapons are found, as in the original.", "On trouve les armes de tous, comme à l'origine.",
     "Gefunden werden die Waffen aller, wie im Original."},
    {"Only weapons %s can use are found.", "On ne trouve que des armes pour %s.", "Gefunden werden nur Waffen für %s."}};
const PortText kFighterButtons{{"←/→: Fighter  {Y}: Weapons  {START}: Start  {B}: Back",
                                "←/→ : Perso  {Y} : Armes  {START} : Commencer  {B} : Retour",
                                "←/→: Kämpfer  {Y}: Waffen  {START}: Starten  {B}: Zurück"},
                               424};
// ... and with Axl: the forms of his Action Trigger (challenge::boss_forms)
const PortText kForms{{"Axl's forms", "Formes d'Axl", "Axls Formen"}, kSoloNameW};
const PortText kFormsChoice[2] = {{{"From the start", "Dès le début", "Von Anfang an"}, kFighterW},
                                  {{"Boss by boss", "Boss par boss", "Boss für Boss"}, kFighterW}};
const PortText kFormsHelp[2] = {{{"Action Trigger with three forms, as in the original.", "Gâchette Action : trois formes, comme à l'origine.",
                                  "Action Trigger mit drei Formen, wie im Original."},
                                 416},
                                {{"No Action Trigger at first: 8 bosses add a form each.", "Pas de Gâchette Action, puis une forme par boss (8).",
                                  "Erst kein Action Trigger, 8 Bosse bringen je eine Form."},
                                 416}};
// (a New Game+ that carries the levels over: the Action Trigger's come along)
const PortText kFormsCarried{{"Action Trigger with the forms he brings along.", "Gâchette Action : les formes qu'il a déjà.",
                              "Action Trigger mit den Formen, die er mitbringt."},
                             380};
const PortText kLater{{"Later: on until the first boss, off at any time.", "Puis : ajout avant le 1er boss, retrait toujours.",
                       "Später: an bis zum ersten Boss, aus jederzeit."},
                      380};

// ---- a code chosen for this new game (platform/run_code.h): two small lines in place of those under the title
const PortText kCodeChanged{{"Changed: this run gets a code of its own.", "Modifié : la partie aura son propre code.",
                             "Geändert: Der Durchgang bekommt seinen eigenen Code."},
                            416};
const PortText kCodeWrong{{"The code is mistyped or not complete.", "Le code est mal saisi ou incomplet.",
                           "Der Code ist falsch getippt oder unvollständig."},
                          416};
const PortText kCodeNewer{{"The code is from a newer version.", "Le code vient d'une version plus récente.",
                           "Der Code stammt aus einer neueren Version."},
                          416};
const PortText kCodeForPlus{{"The code is for a New Game+.", "Le code est pour une Nouvelle partie+.",
                             "Der Code ist für ein Neues Spiel+."},
                            416};
const PortText kCodeForNew{{"The code is for a New Game, not a New Game+.", "Le code n'est pas pour une Nouvelle partie+.",
                            "Der Code ist nicht für ein Neues Spiel+."},
                           416};
const PortText kCodeUnused{{"Nothing of it is used.  {X}: Remove the code", "Rien n'en est repris.  {X} : Retirer le code",
                            "Nichts davon gilt.  {X}: Code entfernen"},
                           416};
const PortText kCodeNoLevel{{"It names no difficulty: yours stays.", "Difficulté non précisée : la vôtre reste.",
                             "Er nennt keine Schwierigkeit: Deine bleibt."},
                            416};
const PortText kCodeSetsHelp{{"What is orange then counts for all your saves.", "En orange : valable pour toutes vos sauvegardes.",
                              "Was orange ist, gilt dann für alle Spielstände."},
                             416};
const PortText kCodeButtons{{"{A}: Start  {X}: Remove the code  {B}: Back", "{A} : Commencer  {X} : Retirer le code  {B} : Retour",
                             "{A}: Starten  {X}: Code entfernen  {B}: Zurück"},
                            416};
constexpr int kCodeLineW = 424;  // (the lines that are put together: the window's inside)

// ---- New Game+: what comes along
const PortText kCarry{{"Carry over", "À conserver", "Mitnehmen"}, kCarryNameW};
const PortText kCarryChoice[ngplus::kCarryChoices] = {
    {{"Everything", "Tout", "Alles"}, kCarryValueW},
    {{"Levels only", "Niveaux seuls", "Nur Level"}, kCarryValueW},
    {{"Custom", "Personnalisé", "Eigene Wahl"}, kCarryValueW},
};
const PortText kCarryChoiceHelp[ngplus::kCarryChoices] = {
    {{"The whole cleared game comes along.", "Tout vient de la partie terminée.", "Alles aus dem beendeten Spiel kommt mit."},
     380},
    {{"Levels and stats only, the rest starts over.", "Niveaux et stats, le reste repart à zéro.",
      "Nur Level und Werte, der Rest beginnt neu."},
     380},
    {{"Your own choice of six groups.", "À vous de choisir parmi six groupes.", "Deine eigene Wahl aus sechs Gruppen."},
     380},
};
const PortText kCarryButtons{{"{A}: Details  {START}: Start  {B}: Back", "{A} : Détails  {START} : Commencer  {B} : Retour",
                              "{A}: Einzeln  {START}: Starten  {B}: Zurück"},
                             380};
// ---- New Game+: how strong the enemies are
const PortText kEnemies{{"Enemies", "Ennemis", "Gegner"}, kCarryNameW};
const PortText kEnemiesChoice[ngplus_enemies::kModes] = {
    {{"Original", "D'origine", "Original"}, kCarryValueW},
    {{"By cycle", "Selon le cycle", "Nach Durchgang"}, kCarryValueW},
    {{"By party level", "Selon l'équipe", "Nach Teamlevel"}, kCarryValueW},
};
const PortText kEnemiesHelp[ngplus_enemies::kModes] = {
    {{"The enemies are as strong as ever.", "Les ennemis restent ceux d'origine.", "Die Gegner bleiben, wie sie sind."}, 380},
    {{"From level 40, more with every New Game+.", "Dès le niveau 40, plus à chaque partie+.",
      "Ab Level 40, mit jedem Spiel+ mehr."},
     380},
    {{"They grow with you. Best for high levels.", "Ils vous suivent. Idéal à haut niveau.",
      "Sie wachsen mit. Gut bei hohem Level."},
     380},
};
const PortText kEnemiesButtons{{"{A}: Change  {START}: Start  {B}: Back", "{A} : Choisir  {START} : Commencer  {B} : Retour",
                                "{A}: Ändern  {START}: Starten  {B}: Zurück"},
                               380};
const PortText kCarryTitle{{"New Game+", "Nouvelle partie+", "Neues Spiel+"}, 380};
const PortText kCarrySubtitle{{"What comes along from the cleared game", "Ce qui reste de la partie terminée",
                               "Was aus dem beendeten Spiel mitkommt"},
                              380};
const PortText kCarryCount{{"The count of cleared games always does.", "Le nombre de parties finies reste toujours.",
                            "Die Zahl der Abschlüsse kommt immer mit."},
                           380};
const PortText kCarryRow{{"Choice", "Choix", "Auswahl"}, kCarryNameW};
const PortText kGroups[ngplus::kCarryGroups] = {
    {{"Levels and stats", "Niveaux et stats", "Level und Werte"}, kNameW},
    {{"Equipment", "Équipement", "Ausrüstung"}, kNameW},
    {{"Items and Sub Tanks", "Objets et Tanks 2", "Objekte und Sub-Tanks"}, kNameW},
    {{"Money", "Argent", "Geld"}, kNameW},
    {{"Data library", "Base de données", "Datenbank"}, kNameW},
    {{"Mechaniloids", "Mécaniloïdes", "Mechaniloiden"}, kNameW},
};
// (two lines each: what the group holds; for ON and OFF)
const PortText kGroupHelp[ngplus::kCarryGroups][2] = {
    {{{"EXP, stats, Action Trigger levels", "EXP, stats, niveaux Gâchette Action", "EXP, Werte, Action-Trigger-Level"}, 400},
     {{"and Hyper Mode data.", "et données du Mode Hyper.", "und Hypermodus-Daten."}, 400}},
    {{{"Weapons, Sub Weapons, Force Metals", "Armes, sous-armes, Métaux de force", "Waffen, Sub-Waffen, Kraftmetall"}, 400},
     {{"and the Force Metal slots.", "et emplacements de Métal de force.", "und die Kraftmetall-Plätze."}, 400}},
    {{{"All items, the Sub Tanks", "Tous les objets, les Tanks 2", "Alle Objekte, die Sub-Tanks"}, 400},
     {{"and their energy.", "et leur énergie.", "und ihre Energie."}, 400}},
    {{{"Zenny, Force Metal Energy", "Zenny, énergie de Métal de force", "Zenny, Kraftmetall-Energie"}, 400},
     {{"and vending machine tokens.", "et jetons de distributeur.", "und Automaten-Marken."}, 400}},
    {{{"The records of weapons", "Les fiches des armes", "Die Einträge der Waffen"}, 400},
     {{"and Force Metals.", "et des Métaux de force.", "und Kraftmetalle."}, 400}},
    {{{"Your units, their levels and parts. The", "Vos unités, leur niveau, leurs pièces. Les", "Deine Einheiten, ihre Level und Teile. Schon"}, 400},
     {{"boxes of these parts you opened stay open.", "coffres de ces pièces déjà ouverts le restent.", "geöffnete Kisten dieser Teile bleiben offen."}, 400}},
};
const PortText kNoGear[2] = {
    {{"OFF: equipment and Force Metal slots", "DÉSACTIVÉ : équipement et emplacements",
      "AUS: Ausrüstung und Kraftmetall-Plätze"},
     400},
    {{"of a new game for everyone.", "de Métal de force d'une nouvelle partie.", "wie in einem neuen Spiel für alle."}, 400},
};
const PortText kNoMechaniloids[2] = {
    {{"OFF: the three units of a new game. The", "DÉSACTIVÉ : trois unités au départ. Les", "AUS: drei Einheiten zu Beginn. Die anderen"}, 400},
    {{"others and the parts are to be found again.", "autres et les pièces sont à retrouver.", "und die Teile sind neu zu finden."}, 400},
};
// (Equipment without Levels and stats: ngplus::apply puts those into the stock)
const PortText kHeavy[2] = {
    {{"Force Metals too strong for the start", "Les Métaux de force trop forts pour", "Kraftmetall, das für den Anfang zu stark"},
     400},
    {{"levels wait in the stock, unequipped.", "le niveau de départ ne sont pas équipés.", "ist, liegt erst einmal im Bestand."},
     400},
};
const PortText kDone{{"Done", "Terminé", "Fertig"}, 300};
const PortText kDoneHelp{{"Back to the rules.", "Retour aux règles.", "Zurück zu den Regeln."}, 380};
const PortText kGroupButtons{{"{A}: Change  {B}: Back", "{A} : Choisir  {B} : Retour", "{A}: Ändern  {B}: Zurück"}, 380};

u32 g_rules = 0;
int g_fighter = -1;  // Solo battles: the character who fights, -1 the first of the formation
bool g_ownFinds = true;    // ... whose weapons alone are found
bool g_findsHelp = false;  // (Y was the last button: the help line says so)
bool g_bossForms = false;  // ... and, if he is Axl, who learns his forms boss by boss
bool g_true = false;       // Ironman: True (with the rule on)
int g_cursor = 0;
int g_tick = 0;
bool g_ngPlus = false;    // the window of a New Game+
bool g_carryPage = false;  // its second page
int g_choice = 0;         // ngplus::CarryChoice
u32 g_custom = ngplus::kCarryAll;  // the groups of Custom
int g_enemies = 0;        // ngplus_enemies::Mode
int g_mainCursor = 0;     // the first page's cursor while the second one is open
PortLine g_randomizer, g_soloHelp;
bool g_withCode = false;  // a run code (or a randomizer code) is chosen for this new game
run_code::Choice g_code;  // ... and what it says (nothing, if it has a problem)
PortLine g_codeLine, g_levelLine, g_valuesLine;

bool code_fits() { return g_withCode && g_code.problem == run_code::Problem::kNone; }

// The first page's rows: the lines "Carry over" and "Enemies" (New Game+), the rules, with Axl his forms below Solo
// battles, Start. The second page's: the choice, the groups, Done.
constexpr int kCarryLine = 0, kEnemiesLine = 1, kExtraLines = 2;
int extra_rows() { return g_ngPlus && !g_carryPage ? kExtraLines : 0; }
int forms_rows() { return g_fighter == challenge::kAxl ? 1 : 0; }
int option_rows() { return g_carryPage ? 1 + ngplus::kCarryGroups : extra_rows() + challenge::kRules + forms_rows(); }
int rule_row(int rule) { return extra_rows() + rule + (rule > challenge::kSoloBattles ? forms_rows() : 0); }
// What a row of the first page is: a rule, kRules (Start), kFormsLine, below 0 the lines of a New Game+.
constexpr int kFormsLine = challenge::kRules + 1;
int line_at(int row) {
    const int r = row - extra_rows();
    if (r <= challenge::kSoloBattles || !forms_rows()) return r;
    return r == challenge::kSoloBattles + 1 ? kFormsLine : r - 1;
}

// The window keeps its size while the second page is open.
int window_rows() { return challenge::kRules + forms_rows() + (g_ngPlus ? kExtraLines : 0); }
s16 rules_end() { return kBottom - kFoot; }  // (the last row's end)
s16 row_step() {
    if (forms_rows()) return !g_ngPlus ? kStepAxl : g_withCode ? kStepCodeAxl : kStepPlusAxl;
    return !g_ngPlus ? kStep : g_withCode ? kStepCode : kStepPlus;
}
s16 head() { return !g_ngPlus ? kHead : !g_withCode ? kHeadPlus : forms_rows() ? kHeadCodeAxl : kHead; }
s16 window_top() { return static_cast<s16>(rules_end() - row_step() * window_rows() - head()); }
s16 row_y(int row) {
    if (g_carryPage) return static_cast<s16>(window_top() + kHead + 4 + 26 * row);  // (few rows)
    return static_cast<s16>(window_top() + head() + row_step() * row);
}
s16 start_y() { return static_cast<s16>(rules_end() + kStartDy); }
s16 done_y() { return static_cast<s16>(row_y(option_rows()) + 6); }

const char* pick(const char* e, const char* f, const char* g) {
    const int l = port_language();
    return l == 1 ? f : l == 2 ? g : e;
}

// What the randomizer makes of the next new game.
std::string randomizer_line(s16& color) {
    const char* name = pick("Randomizer: ", "Randomizer : ", "Randomizer: ");
    color = 7;
    if (!(code_fits() ? g_code.run.randomized : host_config().randomizer))
        return std::string(name) + pick("Off", "Désactivé", "Aus");
    color = 1;
    const randomizer::Options o = code_fits() ? g_code.run.options : randomizer::options_from_settings();
    static const char* const presets[randomizer::kPresetCount + 1][3] = {{"Light", "Léger", "Leicht"},
                                                                         {"Standard", "Standard", "Standard"},
                                                                         {"Chaos", "Chaos", "Chaos"},
                                                                         {"Custom", "Personnalisé", "Eigene Wahl"}};
    const int p = randomizer::preset_of(o);
    const auto& preset = presets[p < 0 ? randomizer::kPresetCount : p];
    return std::string(name) + pick(preset[0], preset[1], preset[2]) + ", " +
           (!o.seed       ? std::string(pick("new seed", "nouvelle graine", "neuer Seed"))
            : code_fits() ? pick("seed ", "graine ", "Seed ") + std::to_string(o.seed)  // (its code is above)
                          : randomizer::encode(o));
}

// The difficulty and the encounter rate the code asks for; Start sets them, unless they are the player's already.
std::string level_line(const run_code::Run& r, bool sets) {
    static const char* const levels[4][3] = {{"Easy", "Facile", "Leicht"},  // (difficulty::Level)
                                             {"Normal", "Normale", "Normal"},
                                             {"Hard", "Difficile", "Schwer"},
                                             {"Custom", "Personnalisée", "Eigene Werte"}};
    const int level = run_code::level_of(r);
    char line[128];
    std::snprintf(line, sizeof(line),
                  sets ? pick("Start sets Difficulty %s, Encounters %d %%", "Commencer règle : %s, Rencontres %d %%",
                              "Starten stellt ein: %s, Zufallskämpfe %d %%")
                       : pick("Difficulty: %s, Encounters: %d %%", "Difficulté : %s, Rencontres : %d %%",
                              "Schwierigkeit: %s, Zufallskämpfe: %d %%"),
                  pick(levels[level][0], levels[level][1], levels[level][2]), r.encounterRate);
    return line;
}

// The four values of a difficulty that is none of the three presets.
std::string values_line(const run_code::Run& r) {
    char line[128];
    std::snprintf(line, sizeof(line),
                  pick("Enemy life %d, damage %d, EXP %d, zenny %d %%", "Vie ennemie %d, dégâts %d, EXP %d, zenny %d %%",
                       "Gegnerleben %d, Schaden %d, EXP %d, Zenny %d %%"),
                  r.percent[0], r.percent[1], r.percent[2], r.percent[3]);
    return line;
}

// (a line wider than the window is named in the log once)
void draw_code_line(s16 y, PortLine& l, const std::string& text, s16 color) {
    static std::set<std::string> logged;
    l.set(text);
    if (const s32 w = codes_width(l.codes, l.count, 16); w > kCodeLineW && logged.insert(text).second)
        log_warn("challenge: \"%s\" is %d pixels wide, its place has %d", text.c_str(), static_cast<int>(w), kCodeLineW);
    disp_port_line(320, y, l, color, 4, 16, TextAlign::kCenter);
}

// (a lower priority number is drawn over a higher one: the window 6, its frame and the cursor's bar 5,
// the text 4)
void panel(s16 x0, s16 y0, s16 x1, s16 y1, u32 color, s16 prio = 5) { disp_panel(x0, y0, x1, y1, color, 18, prio); }

void draw_help(s16 y, const PortText& t) { disp_port_text(320, y, t, 4, 4, 16, TextAlign::kCenter); }

void draw_switch(s16 y, const PortText& name, bool on) {
    disp_port_text(kNameX, y, name, 0);
    disp_port_text(kValueX, y, on ? kOn : kOff, on ? 5 : 7, 4, 24, TextAlign::kRight);
}

bool solo_on() { return (g_rules >> challenge::kSoloBattles) & 1u; }
bool ironman_on() { return (g_rules >> challenge::kIronman) & 1u; }

// Ironman: OFF, Standard, True, and around.
void next_ironman(bool back) {
    int s = ironman_on() ? 1 + g_true : 0;
    s = (s + (back ? 2 : 1)) % 3;
    g_rules = (g_rules & ~(1u << challenge::kIronman)) | (s ? 1u << challenge::kIronman : 0u);
    g_true = s == 2;
    Se_On(0, 1, nullptr);
}

void draw_solo(s16 y) {
    const PortText& value = solo_on() ? challenge_fighter_text(g_fighter) : kOff;
    disp_port_text(kNameX, y, kNames[challenge::kSoloBattles], 0);
    disp_port_text(kValueX, y, value, solo_on() ? 5 : 7, 4, 24, TextAlign::kRight);
    if (g_fighter < 0) return;
    const s16 x = static_cast<s16>(kValueX - port_text_width(value) - 10);
    disp_port_text(x, static_cast<s16>(y + 5), kFindsTag[g_ownFinds], g_ownFinds ? 5 : 7, 4, 16, TextAlign::kRight);
}

void draw_solo_help(s16 y) {
    if (!solo_on()) return draw_help(y, kSoloOff);
    if (g_fighter < 0) return draw_help(y, kHelp[challenge::kSoloBattles]);
    char line[96];
    std::snprintf(line, sizeof(line),
                  g_findsHelp ? kFindsHelp[g_ownFinds][port_language()]
                  : g_fighter ? kSoloJoins[port_language()]
                              : kSoloX[port_language()],
                  challenge_fighter_text(g_fighter).text[0]);
    g_soloHelp.set(line);
    disp_port_line(320, y, g_soloHelp, 4, 4, 16, TextAlign::kCenter);
}

// Left/Right on Solo battles: OFF, the first of the formation, the seven characters, and around.
void next_fighter(bool back) {
    constexpr int kStates = challenge::kFighters + 2;
    int s = solo_on() ? g_fighter + 2 : 0;
    s = (s + (back ? kStates - 1 : 1)) % kStates;
    g_rules = (g_rules & ~(1u << challenge::kSoloBattles)) | (s ? 1u << challenge::kSoloBattles : 0u);
    g_fighter = s ? s - 2 : -1;
    Se_On(0, 1, nullptr);
}

void draw_choice(s16 y, const PortText& name, const PortText& value, s16 color = 5) {
    disp_port_text(kNameX, y, name, 0);
    disp_port_text(kValueX, y, value, color, 4, 24, TextAlign::kRight);
}

// The window shows other choices than the code's.
bool code_changed() {
    const run_code::Run& r = g_code.run;
    return g_rules != r.rules || g_fighter != r.fighter || (g_fighter >= 0 && g_ownFinds != r.ownFinds) ||
           (g_fighter == challenge::kAxl && g_bossForms != r.bossForms) || g_true != r.trueIronman || (g_ngPlus && r.enemies >= 0 && g_enemies != r.enemies);
}

// The line "Enemies" stands on the code's choice, which is not the player's setting: Start makes it that.
bool code_sets_enemies() {
    return g_ngPlus && code_fits() && g_code.run.enemies >= 0 && g_enemies == g_code.run.enemies &&
           g_enemies != host_config().ngplusEnemies;
}

// Under the title, with a code: what it is, and the difficulty it asks for or that nothing of it is used.
void draw_code_lines() {
    const s16 y1 = static_cast<s16>(window_top() + 34), y2 = static_cast<s16>(window_top() + 52);
    if (!code_fits()) {
        const PortText& why = g_code.problem == run_code::Problem::kNewer        ? kCodeNewer
                              : g_code.problem == run_code::Problem::kForNgPlus  ? kCodeForPlus
                              : g_code.problem == run_code::Problem::kForNewGame ? kCodeForNew
                                                                                 : kCodeWrong;
        disp_port_text(320, y1, why, 2, 4, 16, TextAlign::kCenter);
        disp_port_text(320, y2, kCodeUnused, 0, 4, 16, TextAlign::kCenter);
        return;
    }
    if (code_changed()) disp_port_text(320, y1, kCodeChanged, 7, 4, 16, TextAlign::kCenter);
    else draw_code_line(y1, g_codeLine, g_code.code, 1);
    const bool sets = !run_code::strength_set(g_code.run);
    if (g_code.run.strength) draw_code_line(y2, g_levelLine, level_line(g_code.run, sets), sets ? 2 : 7);
    else disp_port_text(320, y2, kCodeNoLevel, 7, 4, 16, TextAlign::kCenter);
}

// The settings the run starts with, the code's or the player's, cost it the badges of the rules chosen.
bool settings_easier() {
    if (!g_rules) return false;
    if (code_fits() && g_code.run.strength)
        return challenge::easier(g_code.run.percent, g_code.run.encounterRate, g_rules) != challenge::Easier::kNo;
    using namespace difficulty;
    const int now[4] = {percent(kEnemyHp), percent(kEnemyDamage), percent(kExp), percent(kZenny)};
    return challenge::easier(now, host_config().encounterRate, g_rules) != challenge::Easier::kNo;
}

// The help line of Start: that the settings cost the badges; with a code the values of a difficulty of its own,
// or that Start changes settings.
void draw_start_help(s16 y) {
    if (settings_easier()) return disp_port_text(320, y, kEasierHelp, 2, 4, 16, TextAlign::kCenter);
    if (code_fits() && g_code.run.strength && run_code::level_of(g_code.run) == difficulty::kCustom)
        draw_code_line(y, g_valuesLine, values_line(g_code.run), 4);
    else draw_help(y, code_fits() && (code_sets_enemies() || !run_code::strength_set(g_code.run)) ? kCodeSetsHelp : kStartHelp);
}

bool carries_levels() { return g_ngPlus && (ngplus::carry_groups(g_choice, g_custom) >> ngplus::kCarryLevels & 1u); }

void draw_rules() {
    disp_port_text(320, static_cast<s16>(window_top() + 8), kTitle, 1, 4, 24, TextAlign::kCenter);
    if (g_withCode) {
        draw_code_lines();
    } else {
        // (a New Game+ has room for one of the two small lines: the one that matters later)
        if (!g_ngPlus) disp_port_text(320, static_cast<s16>(window_top() + 34), kSubtitle, 7, 4, 16, TextAlign::kCenter);
        disp_port_text(320, static_cast<s16>(window_top() + (g_ngPlus ? 34 : 52)), kLater, 7, 4, 16, TextAlign::kCenter);
    }
    const int extra = extra_rows();
    if (extra) {
        draw_choice(row_y(kCarryLine), kCarry, kCarryChoice[g_choice]);
        draw_choice(row_y(kEnemiesLine), kEnemies, kEnemiesChoice[g_enemies],
                    code_sets_enemies() ? 2 : g_enemies ? 5 : 7);
    }
    for (int r = 0; r < challenge::kRules; ++r) {
        if (r == challenge::kSoloBattles) draw_solo(row_y(rule_row(r)));
        else if (r == challenge::kIronman && ironman_on()) draw_choice(row_y(rule_row(r)), kNames[r], kIronman[g_true]);
        else draw_switch(row_y(rule_row(r)), kNames[r], (g_rules >> r) & 1u);
    }
    if (forms_rows()) draw_choice(row_y(rule_row(challenge::kSoloBattles) + 1), kForms, kFormsChoice[g_bossForms], g_bossForms ? 5 : 7);
    s16 color = 7;
    g_randomizer.set(randomizer_line(color));
    disp_port_line(320, static_cast<s16>(start_y() - 20), g_randomizer, color, 4, 16, TextAlign::kCenter);
    disp_port_text(320, start_y(), kStart, 1, 4, 24, TextAlign::kCenter);
    const int rule = line_at(g_cursor);
    const bool carry = extra && g_cursor == kCarryLine;
    const s16 helpY = static_cast<s16>(start_y() + 28);
    if (rule == challenge::kSoloBattles) draw_solo_help(helpY);
    else if (rule == challenge::kRules) draw_start_help(helpY);
    else if (rule == kFormsLine) draw_help(helpY, !g_bossForms && carries_levels() ? kFormsCarried : kFormsHelp[g_bossForms]);
    else if (rule == challenge::kIronman && g_true) draw_help(helpY, kTrueHelp);
    else draw_help(helpY, carry ? kCarryChoiceHelp[g_choice] : rule < 0 ? kEnemiesHelp[g_enemies] : kHelp[rule]);
    disp_port_text(320, static_cast<s16>(start_y() + 46),
                   carry                             ? kCarryButtons
                   : rule < 0 || rule == kFormsLine || rule == challenge::kIronman ? kEnemiesButtons
                   : rule == challenge::kSoloBattles ? (g_fighter >= 0 ? kFighterButtons : kSoloButtons)
                   : rule == challenge::kRules && code_fits() ? kCodeButtons
                                                              : kButtons,
                   0, 4, 16, TextAlign::kCenter);
}

void draw_carry() {
    disp_port_text(320, static_cast<s16>(window_top() + 8), kCarryTitle, 1, 4, 24, TextAlign::kCenter);
    disp_port_text(320, static_cast<s16>(window_top() + 36), kCarrySubtitle, 7, 4, 16, TextAlign::kCenter);
    disp_port_text(320, static_cast<s16>(window_top() + 54), kCarryCount, 7, 4, 16, TextAlign::kCenter);
    draw_choice(row_y(0), kCarryRow, kCarryChoice[g_choice]);
    const u32 groups = ngplus::carry_groups(g_choice, g_custom);
    for (int g = 0; g < ngplus::kCarryGroups; ++g) draw_switch(row_y(1 + g), kGroups[g], (groups >> g) & 1u);
    disp_port_text(320, done_y(), kDone, 1, 4, 24, TextAlign::kCenter);
    const s16 y = static_cast<s16>(start_y() + 8);
    const int group = g_cursor - 1;
    if (group < 0) draw_help(y, kCarryChoiceHelp[g_choice]);
    else if (group >= ngplus::kCarryGroups) draw_help(y, kDoneHelp);
    else {
        const PortText* help = kGroupHelp[group];
        if (group == ngplus::kCarryEquipment) {
            if (!(groups >> group & 1u)) help = kNoGear;
            else if (!(groups >> ngplus::kCarryLevels & 1u)) help = kHeavy;
        } else if (group == ngplus::kCarryMechaniloids && !(groups >> group & 1u)) {
            help = kNoMechaniloids;
        }
        draw_help(y, help[0]);
        draw_help(static_cast<s16>(y + 18), help[1]);
    }
    disp_port_text(320, static_cast<s16>(start_y() + 46), kGroupButtons, 0, 4, 16, TextAlign::kCenter);
}

void draw() {
    // the window (as the load recap's)
    const s16 y0 = window_top(), y1 = kBottom;
    panel(kX0, y0, kX1, y1, 0x101840F4u, 6);  // (nearly opaque: the title logo behind it)
    panel(kX0, y0, kX1, static_cast<s16>(y0 + 2), 0x90B0F0FFu);
    panel(kX0, static_cast<s16>(y1 - 2), kX1, y1, 0x90B0F0FFu);
    panel(kX0, y0, static_cast<s16>(kX0 + 2), y1, 0x90B0F0FFu);
    panel(static_cast<s16>(kX1 - 2), y0, kX1, y1, 0x90B0F0FFu);
    // the cursor's row: a pulsing bar behind it
    g_tick = (g_tick + 1) % 60;
    const u32 pulse = static_cast<u32>(0x60 + (g_tick < 30 ? g_tick : 60 - g_tick) * 2);
    const s16 cy = g_cursor < option_rows() ? row_y(g_cursor) : g_carryPage ? done_y() : start_y();
    panel(static_cast<s16>(kX0 + 12), static_cast<s16>(cy - 1), static_cast<s16>(kX1 - 12), static_cast<s16>(cy + 23),
          0x3050B000u | pulse);
    if (g_carryPage) draw_carry();
    else draw_rules();
}

// The choice goes into settings.ini (a run of the tests only keeps it in memory).
void keep_choice() {
    HostConfig& c = host_config();
    if (c.ngplusCarry != g_choice || c.ngplusCustom != g_custom || c.ngplusEnemies != g_enemies) {
        c.ngplusCarry = g_choice;
        c.ngplusCustom = g_custom;
        c.ngplusEnemies = g_enemies;
        settings::changed("ngplus_carry");
        settings::changed("ngplus_custom");
        settings::changed("ngplus_enemies");
        std::string error;
        if (!settings::save(error)) log_warn("%s", error.c_str());
    }
    log_info("new game+: comes along: %s; enemies: %s", ngplus::carry_text(ngplus::carry_groups(g_choice, g_custom)).c_str(),
             ngplus_enemies::mode_name(g_enemies));
}

// Up/Down (wrapping; the row after the options is Start or Done).
void move_cursor(u16 rep) {
    const int rows = option_rows() + 1;
    g_cursor = (g_cursor + ((rep & BTN_UP) ? rows - 1 : 1)) % rows;
    Se_On(0, 0, nullptr);
}

// Left/Right on the choice (both pages).
void next_choice(bool back) {
    g_choice = (g_choice + (back ? ngplus::kCarryChoices - 1 : 1)) % ngplus::kCarryChoices;
    Se_On(0, 1, nullptr);
}

void close_carry_page(s16 sound) {
    g_carryPage = false;
    g_cursor = g_mainCursor;
    Se_On(0, sound, nullptr);
}

// The second page (New Game+).
void carry_page_input(u16 trig, u16 rep) {
    const int group = g_cursor - 1;
    if (trig & BTN_B) {
        close_carry_page(2);
    } else if ((trig & BTN_START) || ((trig & BTN_A) && group == ngplus::kCarryGroups)) {
        close_carry_page(1);
    } else if (rep & (BTN_UP | BTN_DOWN)) {
        move_cursor(rep);
    } else if (group < 0 && (trig & (BTN_A | BTN_LEFT | BTN_RIGHT))) {
        next_choice(trig & BTN_LEFT);
    } else if (group < ngplus::kCarryGroups && (trig & (BTN_A | BTN_LEFT | BTN_RIGHT))) {
        g_custom = ngplus::carry_groups(g_choice, g_custom) ^ (1u << group);  // (from what the page shows)
        g_choice = ngplus::kCarryCustom;
        Se_On(0, 1, nullptr);
    }
}

}  // namespace

const PortText& challenge_rule_help(int rule) { return kHelp[rule]; }

void challenge_select_open(bool ngPlus) {
    g_rules = 0;
    g_fighter = -1;
    g_ownFinds = true;
    g_findsHelp = g_bossForms = g_true = false;
    g_cursor = g_mainCursor = 0;
    g_tick = 0;
    g_ngPlus = ngPlus;
    g_carryPage = false;
    g_choice = std::clamp<int>(host_config().ngplusCarry, 0, ngplus::kCarryChoices - 1);
    g_custom = host_config().ngplusCustom & ngplus::kCarryAll;
    g_enemies = std::clamp<int>(host_config().ngplusEnemies, 0, ngplus_enemies::kModes - 1);
    log_info("challenge: the Challenges window opens%s", ngPlus ? " (New Game+)" : "");
    g_withCode = run_code::chosen();
    if (!g_withCode) return;
    g_code = run_code::choice(ngPlus);
    if (!code_fits()) {
        log_info("challenge: the code %s is not used: %s", g_code.code.c_str(), run_code::problem_text(g_code.problem));
        return;
    }
    g_rules = g_code.run.rules;
    g_fighter = g_code.run.fighter;
    if (g_fighter >= 0) g_ownFinds = g_code.run.ownFinds;
    g_bossForms = g_code.run.bossForms;
    g_true = g_code.run.trueIronman;
    if (ngPlus && g_code.run.enemies >= 0) g_enemies = g_code.run.enemies;
    g_cursor = option_rows();  // (Start: the player confirms)
    log_info("challenge: with the code %s: %s", g_code.code.c_str(), run_code::describe(g_code.run).c_str());
}

s32 challenge_select_frame() {
    const u16 trig = g_pad[0].trig, rep = g_pad[0].repeat;
    if (g_carryPage) {
        carry_page_input(trig, rep);
        draw();
        return 0;
    }
    if (trig & BTN_B) {
        Se_On(0, 2, nullptr);
        log_info("challenge: the Challenges window closed (back to the title)");
        return -1;
    }
    if ((trig & BTN_X) && g_withCode) {  // without the code: the window as it opens then
        run_code::drop();
        std::string error;
        if (!settings::save(error)) log_warn("%s", error.c_str());
        challenge_select_open(g_ngPlus);
        Se_On(0, 2, nullptr);
        draw();
        return 0;
    }
    if ((trig & BTN_START) || ((trig & BTN_A) && g_cursor == option_rows())) {
        if (g_ngPlus) keep_choice();
        challenge::choose(g_rules, g_fighter, g_ownFinds, g_bossForms, g_true);
        if (code_fits()) run_code::accept(g_code.run);
        log_info("challenge: Start with the rules %s%s%s%s", challenge::text(g_rules, g_fighter).c_str(), g_true ? ", True Ironman" : "",
                 g_fighter < 0 ? "" : g_ownFinds ? ", only the fighter's weapons are found" : ", everyone's weapons are found",
                 !forms_rows() ? "" : g_bossForms ? ", Axl's forms boss by boss" : ", Axl's forms from the start");
        return 1;  // (start_new_game plays the game's start sound)
    }
    if (g_fighter >= 0 && g_cursor - extra_rows() == challenge::kSoloBattles && (trig & BTN_Y)) {
        g_ownFinds = !g_ownFinds;
        g_findsHelp = true;
        Se_On(0, 1, nullptr);
        draw();
        return 0;
    }
    if ((trig & (BTN_A | BTN_LEFT | BTN_RIGHT)) || (rep & (BTN_UP | BTN_DOWN))) g_findsHelp = false;
    if (rep & (BTN_UP | BTN_DOWN)) {
        move_cursor(rep);
    } else if (g_cursor < extra_rows() && g_cursor == kEnemiesLine) {
        if (trig & (BTN_A | BTN_LEFT | BTN_RIGHT)) {
            g_enemies = (g_enemies + (trig & BTN_LEFT ? ngplus_enemies::kModes - 1 : 1)) % ngplus_enemies::kModes;
            Se_On(0, 1, nullptr);
        }
    } else if (g_cursor < extra_rows()) {
        if (trig & (BTN_LEFT | BTN_RIGHT)) {
            next_choice(trig & BTN_LEFT);
        } else if (trig & BTN_A) {
            g_mainCursor = g_cursor;
            g_carryPage = true;
            g_cursor = 0;
            Se_On(0, 1, nullptr);
        }
    } else if (g_cursor - extra_rows() == challenge::kSoloBattles && (trig & (BTN_LEFT | BTN_RIGHT))) {
        next_fighter(trig & BTN_LEFT);
    } else if (line_at(g_cursor) == kFormsLine) {
        if (trig & (BTN_A | BTN_LEFT | BTN_RIGHT)) {
            g_bossForms = !g_bossForms;
            Se_On(0, 1, nullptr);
        }
    } else if (line_at(g_cursor) == challenge::kIronman) {
        if (trig & (BTN_A | BTN_LEFT | BTN_RIGHT)) next_ironman(trig & BTN_LEFT);
    } else if (g_cursor < option_rows() && (trig & (BTN_A | BTN_LEFT | BTN_RIGHT))) {
        g_rules ^= 1u << line_at(g_cursor);
        if (!solo_on()) g_fighter = -1;  // (Solo battles comes back on with the first of the formation)
        Se_On(0, 1, nullptr);
    }
    draw();
    return 0;
}
