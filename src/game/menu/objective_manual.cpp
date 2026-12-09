// port: the story's next objective (the Extras page "Next objective") and the load recap (setting
// load_recap): a small window after a save was loaded with the chapter, the place and what to do next.
//
// The objective is read from the story state the game keeps in its master work area: the chapter
// (g_scenario 1..10), the place (g_stage / g_area), the event flags (g_flags, check_flag) and the
// party (Massimo's absence in chapter 3). The flags used are the ones the event scripts set when a
// step of the story happens (scriptNN.cpp: flag_on right before the cut scene or event battle
// starts; see docs/ARCHITECTURE.md "Next objective" for the list). Each chapter has a few steps, the
// first rule that matches wins, and a chapter's last line is a generic one for any state the rules
// do not know. The texts are ours, in the three game languages, and never tell more than the next
// step (no names before the story shows them). Places are named as the game's area banner names
// them (namstage / nammap of common{E,F,G}.arc). Nothing here writes game memory, but the recap's
// dismissing press (A or B) is taken from the pad so it does not also talk or open a save point.
#include "game/menu/menu.h"
#include "game/menu/menu_manual.h"

#include "common/log.h"
#include "game/field.h"
#include "game/game.h"
#include "game/mdlware.h"
#include "game/memory.h"
#include "game/port_text.h"
#include "platform/bossrush.h"
#include "platform/game_text.h"
#include "platform/host.h"

#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

namespace {

// ----------------------------------------------------------------- the objectives

struct Goal {
    const char* id;       // for the log
    const char* text[3];  // English, French, German; "%d" is a count where the rule gives one
};

// Chapter 1: Lagrano Ruins (stage 1).
const Goal kC1Enter{"c1.enter",
                    {"Survey the ruins: head into the Lagrano Ruins.", "Explorez les ruines : entrez dans les Ruines Lagrano.",
                     "Erkunde die Ruinen: Geh in die Lagranoruinen."}};
const Goal kC1Climb{"c1.climb",
                    {"Take the stairs and climb the ruins. Zero and Shadow will meet you up top.",
                     "Prenez les escaliers et montez dans les ruines. Zero et Shadow vous retrouveront en haut.",
                     "Nimm die Treppen und steig in den Ruinen nach oben. Zero und Shadow treffen dich dort."}};
const Goal kC1Top{"c1.top",
                  {"Keep climbing with Zero and find Shadow up in 5F: Test Hall 2.",
                   "Continuez à monter avec Zero et retrouvez Shadow au 4E : Hall de Test 2.",
                   "Steig mit Zero weiter hinauf und finde Shadow in 4E: Testhalle 2."}};
const Goal kC1Any{"c1.any",
                  {"Survey the Lagrano Ruins with Zero and Shadow.", "Explorez les Ruines Lagrano avec Zero et Shadow.",
                   "Erkunde die Lagranoruinen mit Zero und Shadow."}};

// Chapter 2: New Hope and Central Tower (stage 2).
const Goal kC2Look{"c2.look",
                   {"Look around New Hope and talk to the Resistance.", "Explorez Nouvel Espoir et parlez à la Résistance.",
                    "Sieh dich in Neue Hoffnung um und sprich mit dem Widerstand."}};
const Goal kC2North{"c2.north",
                    {"Head through the squares of the Air City to its North Square.",
                     "Traversez les places de la Cité aérienne jusqu'au Square Nord.",
                     "Geh über die Plätze der Luft-Stadt bis zum Nordplatz."}};
const Goal kC2Gate{"c2.gate",
                   {"Make your way to the Air City Gate.", "Rendez-vous à la Porte de la Cité aérienne.",
                    "Geh zum Luft-Stadttor."}};
const Goal kC2Tower{"c2.tower",
                    {"Get into Central Tower with Aile's ID and find the Resistance leader.",
                     "Entrez dans la Tour Centrale avec l'ID d'Aile et trouvez le chef de la Résistance.",
                     "Komm mit Ailes ID in den Hauptturm und finde den Anführer des Widerstands."}};
const Goal kC2Search{"c2.search",
                     {"Keep searching the tower for the Resistance leader.",
                      "Continuez à fouiller la tour pour trouver le chef de la Résistance.",
                      "Durchsuche den Turm weiter nach dem Anführer des Widerstands."}};
const Goal kC2Bomb{"c2.bomb",
                   {"Hurry! Get to the Command Room and stop the self-destruct countdown.",
                    "Vite ! Rejoignez la Salle de Commande et arrêtez le compte à rebours.",
                    "Schnell! Lauf zum Kommandoraum und stopp den Selbstzerstörungs-Countdown."}};
const Goal kC2Heliport{"c2.heliport",
                       {"The countdown is stopped. Head up to High Altitude Heliport No. 3 and stop Jango.",
                        "Le compte à rebours est arrêté. Montez à l'Héliport de haute altitude No. 3 et arrêtez Jango.",
                        "Der Countdown ist gestoppt. Geh hinauf zum Hubschrauberlandeplatz Nr. 3 und halt Jango auf."}};
const Goal kC2Any{"c2.any",
                  {"Recapture Central Tower with the Resistance.", "Reprenez la Tour Centrale avec la Résistance.",
                   "Erobere den Hauptturm mit dem Widerstand zurück."}};

// Chapter 3: Tianna Camp (stage 3).
const Goal kC3Go{"c3.go",
                 {"Take the base's transporter to Tianna Camp and free the prisoners, Nana above all.",
                  "Prenez le téléporteur de la base jusqu'au Camp Tianna et libérez les prisonniers, surtout Nana.",
                  "Nimm den Transporter der Basis zum Tiannalager und befrei die Gefangenen, vor allem Nana."}};
const Goal kC3Back{"c3.back",
                   {"Take the base's transporter back to Tianna Camp and carry on there.",
                    "Reprenez le téléporteur de la base jusqu'au Camp Tianna et continuez là-bas.",
                    "Nimm den Transporter der Basis zurück zum Tiannalager und mach dort weiter."}};
const Goal kC3Nana{"c3.nana",
                   {"Search the camp for Nana, the system operator.",
                    "Fouillez le camp pour trouver Nana, l'opératrice système.",
                    "Durchsuche das Lager nach Nana, der Systemoperatorin."}};
const Goal kC3Deeper{"c3.deeper",
                     {"Head deeper into the prison with Massimo.", "Descendez plus loin dans la prison avec Massimo.",
                      "Dring mit Massimo tiefer in das Gefängnis vor."}};
const Goal kC3Massimo{"c3.massimo",
                      {"Massimo has gone off alone. Follow him down to the Deep Prison.",
                       "Massimo est parti seul. Suivez-le jusqu'à la Prison Profonde.",
                       "Massimo ist allein losgezogen. Folge ihm hinab ins Tiefgefängnis."}};
const Goal kC3Warden{"c3.warden",
                     {"Settle things with the camp's warden in the Aqua Coliseum.",
                      "Réglez son compte au directeur du camp dans le Colisée aquatique.",
                      "Stell den Aufseher des Lagers in der Wassersporthalle."}};
const Goal kC3Any{"c3.any",
                  {"Free the prisoners of Tianna Camp.", "Libérez les prisonniers du Camp Tianna.",
                   "Befrei die Gefangenen des Tiannalagers."}};

// Chapter 4: Gaudile Laboratory (stage 4).
const Goal kC4Go{"c4.go",
                 {"Take the base's transporter to Gaudile Laboratory and win Professor Gaudile over.",
                  "Prenez le téléporteur de la base jusqu'au Laboratoire Gaudile et gagnez le professeur à votre cause.",
                  "Nimm den Transporter der Basis zum Gaudile-Labor und gewinn Professor Gaudile für euch."}};
const Goal kC4Back{"c4.back",
                   {"Take the base's transporter back to Gaudile Laboratory and carry on there.",
                    "Reprenez le téléporteur de la base jusqu'au Laboratoire Gaudile et continuez là-bas.",
                    "Nimm den Transporter der Basis zurück zum Gaudile-Labor und mach dort weiter."}};
const Goal kC4In{"c4.in",
                 {"Get past the guards and into the laboratory.", "Passez les gardes et entrez dans le laboratoire.",
                  "Komm an den Wachen vorbei ins Labor."}};
const Goal kC4Prof{"c4.prof",
                   {"Find Professor Gaudile in the Central Analysis Room.",
                    "Trouvez le professeur Gaudile dans la Pièce Labo central d'analyses.",
                    "Finde Professor Gaudile im Hauptanalyseraum."}};
const Goal kC4Chase{"c4.chase",
                    {"Cinnamon has been kidnapped. Follow her captor along the West Deck.",
                     "Cinnamon a été enlevée. Suivez son ravisseur par le Pont Ouest.",
                     "Cinnamon wurde entführt. Folge dem Entführer über das Westdeck."}};
const Goal kC4Rescue{"c4.rescue",
                     {"Rescue Cinnamon: head for the Great Tree Stump Hall.",
                      "Sauvez Cinnamon : direction le Hall Souche du Grand arbre.",
                      "Rette Cinnamon: Auf zur Großen Baumstumpfhalle."}};
const Goal kC4Fight{"c4.fight",
                    {"Defeat the kidnapper and bring Cinnamon back.", "Battez le ravisseur et ramenez Cinnamon.",
                     "Besiege den Entführer und hol Cinnamon zurück."}};
const Goal kC4Any{"c4.any",
                  {"Win Professor Gaudile over to your side.", "Gagnez le professeur Gaudile à votre cause.",
                   "Gewinn Professor Gaudile für euch."}};

// Chapter 5: Ulfat Factory, Point A6 (stage 5).
const Goal kC5Go{"c5.go",
                 {"Take the base's transporter to Point A6, the Ulfat Factory, and look for Zero.",
                  "Prenez le téléporteur de la base jusqu'au point A6, l'Usine Ulfat, et cherchez Zero.",
                  "Nimm den Transporter der Basis zu Punkt A6, der Ulfatfabrik, und such nach Zero."}};
const Goal kC5Back{"c5.back",
                   {"Take the base's transporter back to the Ulfat Factory and carry on there.",
                    "Reprenez le téléporteur de la base jusqu'à l'Usine Ulfat et continuez là-bas.",
                    "Nimm den Transporter der Basis zurück zur Ulfatfabrik und mach dort weiter."}};
const Goal kC5Search{"c5.search",
                     {"Search the Ulfat Factory for Zero.", "Fouillez l'Usine Ulfat pour trouver Zero.",
                      "Durchsuche die Ulfatfabrik nach Zero."}};
const Goal kC5Axl{"c5.axl",
                  {"Keep searching the factory for Zero, together with Axl.",
                   "Continuez à chercher Zero dans l'usine, avec Axl.", "Such mit Axl weiter in der Fabrik nach Zero."}};
const Goal kC5Boss{"c5.boss",
                   {"The factory boss got away. Chase him to the Main Computer.",
                    "Le chef de l'usine s'est enfui. Poursuivez-le jusqu'à l'Ordinateur principal.",
                    "Der Fabrikchef ist entkommen. Verfolge ihn bis zum Hauptcomputer."}};
const Goal kC5Fight{"c5.fight",
                    {"Defeat the factory boss and his main computer.", "Battez le chef de l'usine et son ordinateur principal.",
                     "Besiege den Fabrikchef und seinen Hauptcomputer."}};
const Goal kC5Any{"c5.any",
                  {"Find Zero at Point A6.", "Retrouvez Zero au point A6.", "Finde Zero an Punkt A6."}};

// Chapter 6: the base, then the secret lab in the Gimialla Mine (stage 6).
const Goal kC6Wait{"c6.wait",
                   {"While Nana analyses the picture, head out to the Base Gateway.",
                    "Pendant que Nana analyse l'image, sortez vers le Portail Base.",
                    "Während Nana das Bild auswertet, geh hinaus zum Basis Tor."}};
const Goal kC6Nana{"c6.nana",
                   {"Go back to Nana in the Base Command Room for the result of her analysis.",
                    "Retournez voir Nana dans la Salle de la base de Commande pour le résultat de son analyse.",
                    "Geh zurück zu Nana in den Basis Kommandoraum und hol dir das Ergebnis ihrer Analyse."}};
const Goal kC6Go{"c6.go",
                 {"Take the base's transporter to the Gimialla Mine and find the secret lab.",
                  "Prenez le téléporteur de la base jusqu'à la Mine Gimialla et trouvez le laboratoire secret.",
                  "Nimm den Transporter der Basis zur Gimiallamine und finde das geheime Labor."}};
const Goal kC6Back{"c6.back",
                   {"Take the base's transporter back to the Gimialla Mine and carry on there.",
                    "Reprenez le téléporteur de la base jusqu'à la Mine Gimialla et continuez là-bas.",
                    "Nimm den Transporter der Basis zurück zur Gimiallamine und mach dort weiter."}};
const Goal kC6Down{"c6.down",
                   {"Make your way down through the mine to the Level 4 Main Tunnel.",
                    "Descendez dans la mine jusqu'au Tunnel Principal Niveau 4.",
                    "Steig in der Mine hinab bis zum Ebene 4 Haupttunnel."}};
const Goal kC6Lab{"c6.lab",
                  {"Head for the lab at the bottom of the mine (Bottom Floor Central Mining Division).",
                   "Rejoignez le laboratoire au fond de la mine (RDC Division Centrale des Mines).",
                   "Geh zum Labor am Grund der Mine (Untere Ebene Hauptminenbereich)."}};
const Goal kC6Fight{"c6.fight",
                    {"Defeat the master of the lab and get out alive.", "Battez le maître du laboratoire et sortez-en vivant.",
                     "Besiege den Herrn des Labors und komm lebend heraus."}};
const Goal kC6Any{"c6.any",
                  {"Find the Rebellion's secret lab.", "Trouvez le laboratoire secret de la Rébellion.",
                   "Finde das geheime Labor der Rebellion."}};

// Chapter 7: the signal jammer in the desert (stage 7).
const Goal kC7Go{"c7.go",
                 {"Take the base's transporter to the desert and shut down the jammer that blocks all transmissions.",
                  "Prenez le téléporteur de la base jusqu'au désert et coupez le brouilleur qui bloque les transmissions.",
                  "Nimm den Transporter der Basis in die Wüste und schalte den Störsender ab, der alle Funksprüche blockiert."}};
const Goal kC7Back{"c7.back",
                   {"Take the base's transporter back to the Vanallia Desert and carry on there.",
                    "Reprenez le téléporteur de la base jusqu'au Désert Vanallia et continuez là-bas.",
                    "Nimm den Transporter der Basis zurück in die Vanalliawüste und mach dort weiter."}};
const Goal kC7Sand{"c7.sand",
                   {"Cross the quicksand of the Vanallia Desert toward the jammer.",
                    "Traversez les sables mouvants du Désert Vanallia vers le brouilleur.",
                    "Durchquere den Treibsand der Vanalliawüste in Richtung Störsender."}};
const Goal kC7Under{"c7.under",
                    {"Below the sand the way goes on. Find your way to the jammer.",
                     "Sous le sable, la route continue. Trouvez le chemin du brouilleur.",
                     "Unter dem Sand geht es weiter. Finde den Weg zum Störsender."}};
const Goal kC7Jammer{"c7.jammer",
                     {"Destroy the jammer: get to the Quicksand Security Room.",
                      "Détruisez le brouilleur : rejoignez la Salle Sécurité Sables mouvants.",
                      "Zerstöre den Störsender: Geh zum Treibsand Sicherheitsraum."}};
const Goal kC7Fight{"c7.fight",
                    {"Defeat the jammer's guard.", "Battez le gardien du brouilleur.", "Besiege den Wächter des Störsenders."}};
const Goal kC7Any{"c7.any",
                  {"Shut down the Rebellion's signal jammer.", "Coupez le brouilleur de la Rébellion.",
                   "Schalte den Störsender der Rebellion ab."}};

// Chapter 8: Melda Ore Plant (stage 8).
const Goal kC8Go{"c8.go",
                 {"Take the base's transporter to the Melda Ore Plant, where Force Metal is refined.",
                  "Prenez le téléporteur de la base jusqu'à l'usine minière Melda, où l'on raffine le Métal de force.",
                  "Nimm den Transporter der Basis zur Melda-Erzfabrik, wo Kraftmetall veredelt wird."}};
const Goal kC8Back{"c8.back",
                   {"Take the base's transporter back to the Melda Ore Plant and carry on there.",
                    "Reprenez le téléporteur de la base jusqu'à l'usine minière Melda et continuez là-bas.",
                    "Nimm den Transporter der Basis zurück zur Melda-Erzfabrik und mach dort weiter."}};
const Goal kC8Look{"c8.look",
                   {"Find out what the heavily guarded plant is hiding.",
                    "Découvrez ce que cache cette usine si bien gardée.",
                    "Finde heraus, was die schwer bewachte Fabrik verbirgt."}};
const Goal kC8Photos{"c8.photos",
                     {"Take pictures of the silo from other angles for Gaudile (%d/3).",
                      "Photographiez le silo sous d'autres angles pour Gaudile (%d/3).",
                      "Fotografiere das Silo für Gaudile aus anderen Winkeln (%d/3)."}};
const Goal kC8Missile{"c8.missile",
                      {"Stop the missile from firing! Head down toward the missile silo.",
                       "Empêchez le tir du missile ! Descendez vers le silo.",
                       "Verhindere den Raketenstart! Steig zum Raketensilo hinab."}};
const Goal kC8Key{"c8.key",
                  {"Two Rebellion officers hold the warhead keys. Find the second one.",
                   "Deux officiers de la Rébellion détiennent les clés de l'ogive. Trouvez le second.",
                   "Zwei Offiziere der Rebellion haben die Schlüssel zum Sprengkopf. Finde den zweiten."}};
const Goal kC8West{"c8.west",
                   {"Go after the key: search the west block (Area W-B02).",
                    "Récupérez la clé : fouillez le bloc ouest (Zone O SS02).",
                    "Hol dir den Schlüssel: Durchsuche den Westblock (Areal W-B02)."}};
const Goal kC8Thief{"c8.thief",
                    {"One officer now holds both keys. Catch him in the B5 East-West Block Access Tunnel.",
                     "Un officier détient désormais les deux clés. Rattrapez-le au Tunnel d'accès Bloc SS Est-Ouest.",
                     "Ein Offizier hat jetzt beide Schlüssel. Stell ihn im B5 Ost-Westblock Zugangstunnel."}};
const Goal kC8Warhead{"c8.warhead",
                      {"Get to the Missile Warhead Adjustment Room before it is too late.",
                       "Rejoignez la Salle Réglage Ogive Missile avant qu'il ne soit trop tard.",
                       "Erreiche den Raketensprengkopf-Anpassungsraum, bevor es zu spät ist."}};
const Goal kC8Any{"c8.any",
                  {"Stop the Rebellion's ultimate weapon.", "Arrêtez l'arme suprême de la Rébellion.",
                   "Halte die ultimative Waffe der Rebellion auf."}};

// Chapter 9: the base, then the Grave Ruins Base (stage 9).
const Goal kC9Report{"c9.report",
                     {"Head back to the Base Command Room and talk to Nana.",
                      "Retournez dans la Salle de la base de Commande et parlez à Nana.",
                      "Geh zurück in den Basis Kommandoraum und sprich mit Nana."}};
const Goal kC9Go{"c9.go",
                 {"Take the base's transporter to the Rebellion's headquarters, the Grave Ruins Base.",
                  "Prenez le téléporteur de la base jusqu'au quartier général de la Rébellion, la Base Ruines Tombe.",
                  "Nimm den Transporter der Basis zum Hauptquartier der Rebellion, der Grabruinenbasis."}};
const Goal kC9Levels{"c9.levels",
                     {"Fight your way through the security zones of the Grave Ruins Base.",
                      "Frayez-vous un chemin à travers les zones de sécurité de la Base Ruines Tombe.",
                      "Kämpf dich durch die Sicherheitszonen der Grabruinenbasis."}};
const Goal kC9Revolver{"c9.revolver",
                       {"Get through the Revolver Shaft Area and its revolver rooms.",
                        "Franchissez la Zone Cage revolver et ses salles revolver.",
                        "Komm durch das Revolverschachtareal und seine Revolverräume."}};
const Goal kC9Hall{"c9.hall",
                   {"Head through the Final Gate to the Hall of Glory.",
                    "Passez la Porte Finale pour atteindre le Hall de Gloire.",
                    "Geh durch das Letzte Tor zur Halle des Ruhms."}};
const Goal kC9Fight{"c9.fight",
                    {"Defeat Epsilon, the Rebellion's Commander.", "Battez Epsilon, le commandant de la Rébellion.",
                     "Besiege Epsilon, den Kommandanten der Rebellion."}};
const Goal kC9Any{"c9.any",
                  {"Take the fight to the Rebellion's Commander.", "Portez le combat jusqu'au commandant de la Rébellion.",
                   "Trag den Kampf zum Kommandanten der Rebellion."}};

// Chapter 10: Far East HQ (stage 10).
const Goal kC10Go{"c10.go",
                  {"Redips has betrayed you. Take the base's transporter to the Far East HQ and capture him.",
                   "Redips vous a trahis. Prenez le téléporteur de la base jusqu'au QG Extrême orient et capturez-le.",
                   "Redips hat euch verraten. Nimm den Transporter der Basis zum Fernost-HQ und schnapp ihn dir."}};
const Goal kC10Find{"c10.find",
                    {"Find Redips inside the Far East HQ (Command Room).",
                     "Trouvez Redips dans le QG Extrême orient (Salle des commandes).",
                     "Finde Redips im Fernost-HQ (Kommandoraum)."}};
const Goal kC10Lift{"c10.lift",
                    {"Ride the Orbital Elevator up after Redips.", "Montez par l'ascenseur orbital à la poursuite de Redips.",
                     "Fahr mit dem Orbitallift hinauf, Redips hinterher."}};
const Goal kC10Chase{"c10.chase",
                     {"Redips got away. Go after him and stop him for good.",
                      "Redips s'est échappé. Poursuivez-le et arrêtez-le pour de bon.",
                      "Redips ist entkommen. Verfolge ihn und halt ihn endgültig auf."}};
const Goal kC10Any{"c10.any", {"Stop Redips.", "Arrêtez Redips.", "Halte Redips auf."}};

// Any chapter from 3 on: an earlier stage (the world map's revisits).
const Goal kRevisit{"revisit",
                    {"This area is done. Return to the base to go on with the story.",
                     "Cette zone est terminée. Retournez à la base pour poursuivre l'histoire.",
                     "Dieses Gebiet ist erledigt. Kehr zur Basis zurück, um mit der Geschichte weiterzumachen."}};
const Goal kUnknown{"unknown",
                    {"Follow the story onward.", "Poursuivez l'histoire.", "Folge der Geschichte weiter."}};

bool flag(s16 f) { return check_flag(f) != 0; }

// The party (count at 0x804A3294, character ids after it): 3 is Massimo.
bool in_party(int id) {
    const int count = mem<u8>(0x804A3294u);
    for (int i = 0; i < count && i < 7; ++i)
        if (mem<s8>(0x804A3295u + static_cast<u32>(i)) == id) return true;
    return false;
}

// The stage of the chapter's main place, and the flag set on the first arrival there (its event).
struct Dungeon {
    s32 stage;
    s16 arrived;
    const Goal* go;
    const Goal* back;
};
const Dungeon* dungeon(s32 chapter) {
    static const Dungeon kDungeons[] = {
        {3, 800, &kC3Go, &kC3Back},   {4, 901, &kC4Go, &kC4Back},   {5, 932, &kC5Go, &kC5Back},
        {6, 964, &kC6Go, &kC6Back},   {7, 1027, &kC7Go, &kC7Back}, {8, 1103, &kC8Go, &kC8Back},
        {9, -1, &kC9Go, &kC9Go},      {10, -1, &kC10Go, &kC10Go},
    };
    return chapter >= 3 && chapter <= 10 ? &kDungeons[chapter - 3] : nullptr;
}

// The rule that matches the story state; `count` gets the number of a "%d" text.
const Goal& find_goal(int& count) {
    count = 0;
    const s32 ch = g_scenario, st = g_stage, ar = g_area;
    switch (ch) {
    case 1:
        if (!flag(9)) return kC1Enter;
        if (!flag(7)) return kC1Climb;
        if (!flag(11)) return kC1Top;
        return kC1Any;
    case 2:
        if (st != 2) return kC2Any;
        // the countdown: started with flag 369 (g_areaTimer 7200), stopped with flag 355
        if (flag(355)) return flag(348) ? kC2Any : kC2Heliport;
        if (flag(369)) return kC2Bomb;
        if (!flag(342)) return kC2Look;
        if (!flag(343)) return kC2North;
        if (!flag(344)) return kC2Gate;
        if (!flag(346)) return kC2Tower;
        return kC2Search;
    default: break;
    }
    const Dungeon* d = dungeon(ch);
    if (!d) return kUnknown;
    // the base (stage 2): chapter 6 and 9 have steps there first
    if (st == 2) {
        if (ch == 6 && !flag(962)) return kC6Wait;
        if (ch == 6 && !flag(963)) return kC6Nana;
        if (ch == 9 && !flag(1147)) return kC9Report;
        return d->arrived >= 0 && flag(d->arrived) ? *d->back : *d->go;
    }
    if (st != d->stage) return st >= 1 && st < ch ? kRevisit : kUnknown;
    switch (ch) {
    case 3:
        if (!flag(802)) return kC3Nana;
        if (!flag(805)) return kC3Deeper;
        if (!flag(806)) return in_party(3) ? kC3Warden : kC3Massimo;
        return kC3Any;
    case 4:
        if (!flag(902)) return kC4In;
        if (!flag(906)) return kC4Prof;
        if (!flag(908)) return kC4Chase;
        if (!flag(909)) return kC4Rescue;
        return kC4Fight;
    case 5:
        if (!flag(932)) return kC5Search;
        if (!flag(933)) return kC5Axl;
        if (!flag(935)) return kC5Boss;
        return kC5Fight;
    case 6:
        if (!flag(965)) return kC6Down;
        if (!flag(968)) return kC6Lab;
        return kC6Fight;
    case 7:
        if (!flag(1027)) return kC7Sand;
        if (!flag(1028)) return kC7Under;
        if (!flag(1029)) return kC7Jammer;
        return kC7Fight;
    case 8:
        if (!flag(1104)) return kC8Look;
        if (!flag(1105)) {
            count = flag(1112) + flag(1113) + flag(1114);
            return kC8Photos;
        }
        if (!flag(1106)) return kC8Missile;
        if (!flag(1107)) return kC8Key;
        if (!flag(1108)) return kC8West;
        if (!flag(1110)) return kC8Thief;
        if (!flag(1111)) return kC8Warhead;
        return kC8Any;
    case 9:
        if (flag(1153)) return kC9Fight;
        if (ar >= 16) return kC9Hall;
        if (ar >= 7) return kC9Revolver;
        return kC9Levels;
    case 10:
        if (!flag(1212)) return kC10Find;
        if (ar >= 13 && ar <= 18) return kC10Lift;
        return kC10Chase;
    default: return kUnknown;
    }
}

const Goal* const kChapterAny[11] = {nullptr, &kC1Any, &kC2Any, &kC3Any, &kC4Any, &kC5Any,
                                     &kC6Any, &kC7Any, &kC8Any, &kC9Any, &kC10Any};

// The chapter titles (s_title textures title1..title10 of s_title{E,F,G}.arc, as the Discord
// presence names them).
const char* const kChapterTitles[3][10] = {
    {"Infiltrate Giga City!", "Recapture Central Tower!", "The Paper Hero", "Gaudile Laboratory",
     "Maverick Hunters Join Forces", "The Meaning of Friendship", "Block Transmissions!", "The Ultimate Weapon",
     "When Giants Duel", "In the name of JUSTICE"},
    {"Infiltrez la Méga Cité !", "Reprenez la Tour Centrale !", "Le Héros en papier", "Laboratoire de Gaudile",
     "Les forces compactes des Maverick Hunters", "Le Sens de l'amitié", "Bloquez les transmissions !",
     "L'Arme suprême", "Un duel de géants", "Au nom de la JUSTICE"},
    {"Infiltriere Giga-Stadt!", "Erobere den Hauptturm!", "Der Papierheld", "Gaudile-Labor",
     "Maverick-Jäger tun sich zusammen", "Was Freundschaft bedeutet", "Transmissionen blocken!",
     "Die ultimative Waffe", "Duell der Giganten", "Im Namen der GERECHTIGKEIT"},
};

// The area banner's names (minimap.cpp disp_stage_name: the stage/area table at 0x802EF474 into
// namstage and nammap; flag 747 gives every area of a stage the stage row's own map name).
std::string location(int lang, s32 stage, s32 area, bool sharedMap) {
    int st = -1, mp = -1;
    if (stage >= 0 && stage <= 10 && area >= 1 && area <= 32) {
        const u32 row = 0x802EF474u + 128u * static_cast<u32>(stage);
        const u32 e = row + 4u * static_cast<u32>(area - 1);
        st = mem<s16>(e);
        mp = sharedMap ? mem<s16>(row + 2) : mem<s16>(e + 2);
    }
    if (st < 0 && stage >= 1 && stage <= 11) st = stage;
    const std::string s = st >= 0 ? game_text::entry(lang, "namstage", st) : std::string();
    const std::string m = mp >= 0 ? game_text::entry(lang, "nammap", mp) : std::string();
    if (m.empty() || m == s) return s;
    if (s.empty()) return m;
    return s + " - " + m;
}
std::string location(int lang) { return location(lang, g_stage, g_area, check_flag(747) != 0); }

std::string goal_text(const Goal& g, int count, int lang) {
    const char* t = g.text[lang];
    if (!std::strstr(t, "%d")) return t;
    char buf[256];
    std::snprintf(buf, sizeof(buf), t, count);
    return buf;
}

// ----------------------------------------------------------------- the load recap

bool g_recapArmed = false;  // a save was loaded; the recap shows once the field is free
int g_recapFrame = -1;      // frames shown (-1: none)
constexpr int kRecapFrames = 360, kRecapFade = 15;
std::string g_lastLogged;   // --objective-log: the last objective logged

constexpr size_t kRecapRows = 8;  // two lines each for the chapter and the place, four for the objective
PortLine g_recapLines[kRecapRows];

}  // namespace

ObjectiveInfo objective_now() {
    ObjectiveInfo o;
    int count = 0;
    const Goal& g = find_goal(count);
    const int lang = port_language();
    o.id = g.id;
    o.chapter = g_scenario;
    o.text = goal_text(g, count, lang);
    if (g_scenario >= 1 && g_scenario <= 10) {
        o.title = objective_chapter_title(g_scenario);
        o.generic = kChapterAny[g_scenario] == &g;
    }
    o.place = location(lang);
    return o;
}

std::string objective_chapter_title(s32 scenario) {
    if (scenario < 1 || scenario > 10) return {};
    const int lang = port_language();
    char buf[160];
    if (scenario == 10)
        std::snprintf(buf, sizeof(buf), "%s: %s", lang == 1 ? "Chapitre final" : lang == 2 ? "Finale" : "Final chapter",
                      kChapterTitles[lang][9]);
    else
        std::snprintf(buf, sizeof(buf), lang == 1 ? "Chapitre %d : %s" : lang == 2 ? "Kapitel %d: %s" : "Chapter %d: %s",
                      static_cast<int>(scenario), kChapterTitles[lang][scenario - 1]);
    return buf;
}

std::string objective_place(s32 stage, s32 area, bool sharedMap) {
    return location(port_language(), stage, area, sharedMap);
}

std::vector<std::string> objective_wrap(const std::string& text, s32 room, s32 size) {
    std::vector<std::string> lines;
    std::string line;
    size_t i = 0;
    while (i < text.size()) {
        size_t j = text.find(' ', i);
        if (j == std::string::npos) j = text.size();
        const std::string word = text.substr(i, j - i);
        const std::string next = line.empty() ? word : line + " " + word;
        const std::vector<u16> codes = game_text::encode(next);
        if (!line.empty() && codes_width(codes.data(), static_cast<s32>(codes.size()), size) > room) {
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

void objective_recap_arm() {
    // (the boss rush loads its slot's party at its start, before it counts as active, and puts the
    // game state back at its end: that load disarms what the start armed)
    g_recapArmed = !bossrush::active();
    g_recapFrame = -1;
}

void objective_field_frame() {
    const HostConfig& c = host_config();
    if (!c.objectiveLog && !g_recapArmed && g_recapFrame < 0) return;
    // Mega Man X walks freely: no menu, event, conversation or fade
    const bool free = g_pauseCount == 0 && (g_plMode == 0 || g_plMode == 1) && !check_fade();
    // --objective-log: every change of the objective in the field, for the story-state checks
    if (c.objectiveLog && free) {
        const ObjectiveInfo o = objective_now();
        const std::string key = o.id + "|" + o.text;
        if (key != g_lastLogged) {
            g_lastLogged = key;
            log_info("objective: chapter %d stage %d area %d -> %s \"%s\" (%s)", static_cast<int>(g_scenario),
                     static_cast<int>(g_stage), static_cast<int>(g_area), o.id.c_str(), o.text.c_str(), o.place.c_str());
        }
    }
    if (g_recapFrame < 0) {
        if (!g_recapArmed || !free) return;
        g_recapArmed = false;
        if (!c.loadRecap || bossrush::active()) return;
        g_recapFrame = 0;
        const ObjectiveInfo o = objective_now();
        log_info("load recap: %s / %s / %s", o.title.c_str(), o.place.c_str(), o.text.c_str());
    }
    // the menu, an event, a battle or a door ends it, as A or B does
    const u16 trig = g_pad[0].trig;
    if (!free || g_recapFrame >= kRecapFrames) {
        g_recapFrame = -1;
        return;
    }
    if (g_recapFrame >= kRecapFade && g_recapFrame < kRecapFrames - kRecapFade && (trig & (BTN_A | BTN_B))) {
        g_pad[0].trig = static_cast<u16>(trig & ~(BTN_A | BTN_B));  // (not also a talk or a save point)
        g_recapFrame = kRecapFrames - kRecapFade;  // fades out
    }
    const int f = g_recapFrame++;
    const int fade = f < kRecapFade ? f : kRecapFrames - 1 - f < kRecapFade ? kRecapFrames - 1 - f : kRecapFade;
    const s16 alpha = static_cast<s16>(255 * fade / kRecapFade);

    // A window at the bottom left (the area banner is at the top, the minimap at the bottom right
    // from x 460): the chapter and the place in the small font, the objective in the menus' font,
    // each wrapped to the window's width.
    const ObjectiveInfo o = objective_now();
    constexpr s16 kX0 = 24, kX1 = 452, kTextX = 40, kRoom = kX1 - kTextX - 16, kSmall = 20, kLine = 26;
    struct Row {
        std::string text;
        s16 color, size;
    };
    std::vector<Row> rows;
    for (const std::string& l : objective_wrap(o.title, kRoom, 16)) rows.push_back({l, 1, 16});
    for (const std::string& l : objective_wrap(o.place, kRoom, 16)) rows.push_back({l, 4, 16});
    std::vector<std::string> goal = objective_wrap(o.text, kRoom, 24);
    if (goal.size() > 4) goal.resize(4);
    for (const std::string& l : goal) rows.push_back({l, 0, 24});
    if (rows.size() > kRecapRows) rows.resize(kRecapRows);
    s16 height = 28;
    for (const Row& r : rows) height = static_cast<s16>(height + (r.size == 16 ? kSmall : kLine));
    const s16 y1 = 424, y0 = static_cast<s16>(y1 - height);
    const u32 a = static_cast<u32>(alpha);
    disp_panel(kX0, y0, kX1, y1, 0x10184000u | (a * 0xB0 / 255), 18, 5);         // the window
    disp_panel(kX0, y0, kX1, static_cast<s16>(y0 + 2), 0x90B0F000u | a, 18, 5);  // its frame
    disp_panel(kX0, static_cast<s16>(y1 - 2), kX1, y1, 0x90B0F000u | a, 18, 5);
    disp_panel(kX0, y0, static_cast<s16>(kX0 + 2), y1, 0x90B0F000u | a, 18, 5);
    disp_panel(static_cast<s16>(kX1 - 2), y0, kX1, y1, 0x90B0F000u | a, 18, 5);
    s16 y = static_cast<s16>(y0 + 12);
    for (size_t i = 0; i < rows.size(); ++i) {
        g_recapLines[i].set(rows[i].text);
        disp_port_line(kTextX, y, g_recapLines[i], rows[i].color, 4, rows[i].size, TextAlign::kLeft, alpha);
        y = static_cast<s16>(y + (rows[i].size == 16 ? kSmall : kLine));
        if (i + 1 < rows.size() && rows[i].size != rows[i + 1].size) y = static_cast<s16>(y + 4);
    }
}
