// port: the Challenges window of the title screen (setting challenge_select, platform/challenge.h).
//
// After the title's New Game (and a New Game+ the F1 Extras tab starts) title_task (game.cpp) opens
// this window over the title instead of starting at once: a window drawn as the load recap's
// (disp_panel), the rules in the game's font and language, each ON or OFF (all OFF when it opens),
// and Start. Up/Down move (wrapping, the cursor sound), A or Left/Right switch the cursor's rule (the
// decide sound; once per press), A on Start or START starts the new game with the rules chosen
// (challenge::choose, taken by start_new_game), B goes back to the title's menu (the cancel sound).
// Under the subtitle: rules can later only be switched off. Under Start: what the cursor's rule
// blocks, then the buttons. Each name has room up to the widest ON/OFF value (the width check of
// port_text warns before the two could touch). Nothing of the game's memory is used.
#include "game/menu/menu_manual.h"

#include "common/log.h"
#include "game/engine.h"
#include "game/game.h"
#include "game/mdlware.h"
#include "game/memory.h"
#include "game/port_text.h"
#include "game/sound.h"
#include "platform/challenge.h"

namespace {

constexpr int kRows = challenge::kRules + 1;  // the rules, then Start
constexpr s16 kX0 = 96, kX1 = 544, kY0 = 56, kY1 = 404;
constexpr s16 kNameX = 120, kValueX = 520, kRowY = 138, kRowStep = 30, kStartY = kRowY + kRowStep * challenge::kRules + 6;
// a name and its value: kNameW + kValueW + a 16 px gap = kValueX - kNameX
constexpr int kNameW = 264, kValueW = 120;
static_assert(kNameX + kNameW + 16 <= kValueX - kValueW);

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
};
const PortText kHelp[challenge::kRules] = {
    {{"Item cannot be chosen in battle.", "Objet est bloqué en combat.", "Objekt ist im Kampf gesperrt."}, 380},
    {{"Sub Tanks are blocked, also in the menu.", "Tank 2 bloqué, aussi dans le menu.",
      "Sub-Tanks gesperrt, auch im Menü."},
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
};
const PortText kOn{{"ON", "ACTIVÉ", "AN"}, kValueW}, kOff{{"OFF", "DÉSACTIVÉ", "AUS"}, kValueW};
const PortText kStart{{"Start", "Commencer", "Starten"}, 300};
const PortText kStartHelp{{"Starts the new game with these rules.", "Lance la partie avec ces règles.",
                           "Startet das Spiel mit diesen Regeln."},
                          380};
const PortText kButtons{{"{A}: ON/OFF  {START}: Start  {B}: Back", "{A} : Choisir  {START} : Commencer  {B} : Retour",
                         "{A}: AN/AUS  {START}: Starten  {B}: Zurück"},
                        380};
const PortText kNoChange{{"Rules can be switched off later, never on.", "Une règle peut être retirée, jamais ajoutée.",
                          "Regeln lassen sich später nur abschalten."},
                         380};

u32 g_rules = 0;
int g_cursor = 0;
int g_tick = 0;

// (a lower priority number is drawn over a higher one: the window 6, its frame and the cursor's bar 5,
// the text 4)
void panel(s16 x0, s16 y0, s16 x1, s16 y1, u32 color, s16 prio = 5) { disp_panel(x0, y0, x1, y1, color, 18, prio); }

void draw() {
    // the window (as the load recap's)
    panel(kX0, kY0, kX1, kY1, 0x101840F4u, 6);  // (nearly opaque: the title logo behind it)
    panel(kX0, kY0, kX1, static_cast<s16>(kY0 + 2), 0x90B0F0FFu);
    panel(kX0, static_cast<s16>(kY1 - 2), kX1, kY1, 0x90B0F0FFu);
    panel(kX0, kY0, static_cast<s16>(kX0 + 2), kY1, 0x90B0F0FFu);
    panel(static_cast<s16>(kX1 - 2), kY0, kX1, kY1, 0x90B0F0FFu);
    disp_port_text(320, 64, kTitle, 1, 4, 24, TextAlign::kCenter);
    disp_port_text(320, 92, kSubtitle, 7, 4, 16, TextAlign::kCenter);
    disp_port_text(320, 110, kNoChange, 7, 4, 16, TextAlign::kCenter);
    // the cursor's row: a pulsing bar behind it
    g_tick = (g_tick + 1) % 60;
    const u32 pulse = static_cast<u32>(0x60 + (g_tick < 30 ? g_tick : 60 - g_tick) * 2);
    const s16 cy = g_cursor < challenge::kRules ? static_cast<s16>(kRowY + kRowStep * g_cursor) : kStartY;
    panel(static_cast<s16>(kX0 + 12), static_cast<s16>(cy - 3), static_cast<s16>(kX1 - 12), static_cast<s16>(cy + 27),
          0x3050B000u | pulse);
    for (int r = 0; r < challenge::kRules; ++r) {
        const s16 y = static_cast<s16>(kRowY + kRowStep * r);
        const bool on = (g_rules >> r) & 1u;
        disp_port_text(kNameX, y, kNames[r], 0);
        disp_port_text(kValueX, y, on ? kOn : kOff, on ? 5 : 7, 4, 24, TextAlign::kRight);
    }
    disp_port_text(320, kStartY, kStart, 1, 4, 24, TextAlign::kCenter);
    const PortText& help = g_cursor < challenge::kRules ? kHelp[g_cursor] : kStartHelp;
    disp_port_text(320, static_cast<s16>(kStartY + 28), help, 4, 4, 16, TextAlign::kCenter);
    disp_port_text(320, static_cast<s16>(kStartY + 46), kButtons, 0, 4, 16, TextAlign::kCenter);
}

}  // namespace

void challenge_select_open() {
    g_rules = 0;
    g_cursor = 0;
    g_tick = 0;
    log_info("challenge: the Challenges window opens");
}

s32 challenge_select_frame() {
    const u16 trig = g_pad[0].trig, rep = g_pad[0].repeat;
    s32 result = 0;
    if (trig & BTN_B) {
        Se_On(0, 2, nullptr);
        log_info("challenge: the Challenges window closed (back to the title)");
        return -1;
    }
    if ((trig & BTN_START) || ((trig & BTN_A) && g_cursor == challenge::kRules)) {
        challenge::choose(g_rules);
        log_info("challenge: Start with the rules %s", challenge::text(g_rules).c_str());
        return 1;  // (start_new_game plays the game's start sound)
    }
    if (rep & (BTN_UP | BTN_DOWN)) {
        g_cursor = (g_cursor + ((rep & BTN_UP) ? kRows - 1 : 1)) % kRows;
        Se_On(0, 0, nullptr);
    } else if (g_cursor < challenge::kRules && (trig & (BTN_A | BTN_LEFT | BTN_RIGHT))) {
        g_rules ^= 1u << g_cursor;
        Se_On(0, 1, nullptr);
    }
    draw();
    return result;
}
