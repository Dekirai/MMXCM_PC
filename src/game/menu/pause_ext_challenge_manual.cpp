// port: the Extras book's page "Challenges" (pause_ext_manual.cpp, setting pause_menu_extras).
//
// Listed in the book only while the game in play is a challenge run (platform/challenge.h: a new game
// started with rules from the Challenges window, or a save of one loaded). One bar per rule: its name
// and its state, ON (green), OFF (grey: not chosen at the start) or "Switched off" (orange: switched
// off during this run). Up/Down move the cursor (the Options page's choice box) over the rules; A on a
// rule that is on asks "Switch off ... for this run?" ({A} yes, {X} or any other button of the page
// no); a rule can never be switched on again, so OFF and "Switched off" rows give the buzzer. The
// bottom line says so.
#include "game/menu/menu_manual.h"

#include "common/log.h"
#include "game/game.h"
#include "game/mdlware.h"
#include "game/memory.h"
#include "game/port_text.h"
#include "platform/challenge.h"
#include "platform/host.h"

namespace {

constexpr s16 kBarX = 23, kBarY = 65, kBarStep = 37, kTextDy = 6;  // the other pages' bars
constexpr s16 kNoteY = 380, kNameX = 40, kRight = 600;
constexpr s16 kSoundCursor = 0, kSoundDecide = 1, kSoundCancel = 2, kSoundBuzzer = 3;

const PortText kTitle{{"Challenges", "Défis", "Challenges"}, 500};
const PortText kNames[challenge::kRules] = {
    {{"No items in battle", "Aucun objet en combat", "Keine Objekte im Kampf"}, 330},
    {{"No Sub Tanks", "Aucun Tank 2", "Kein Sub-Tank"}, 330},
    {{"No Hyper Mode", "Pas de Mode Hyper", "Kein Hypermodus"}, 330},
    {{"No running", "Aucune fuite", "Keine Flucht"}, 330},
    {{"No shop purchases", "Aucun achat", "Keine Einkäufe"}, 330},
    {{"No Force Metals", "Aucun Métal de force", "Kein Kraftmetall"}, 330},
};
const PortText kOn{{"ON", "ACTIVÉ", "AN"}, 220}, kOff{{"OFF", "DÉSACTIVÉ", "AUS"}, 220};
const PortText kBroken{{"Switched off", "Retiré", "Abgeschaltet"}, 220};
const PortText kNote{{"{A}: Switch off. A rule never comes back on.", "{A} : Retirer. Une règle ne revient jamais.",
                      "{A}: Abschalten. Eine Regel kommt nie zurück."},
                     592};
const PortText kAsk{{"Switch it off for this run? {A}: Yes  {X}: No", "La retirer pour cette partie ? {A} : Oui  {X} : Non",
                     "Für diesen Durchgang abschalten? {A}: Ja  {X}: Nein"},
                    592};

int g_cur = 0;
bool g_asking = false;
u32 g_lastFrame = 0;

s16 bar_y(int row) { return static_cast<s16>(kBarY + kBarStep * row); }

void draw_box(s16 x, s16 y, int middles, u32 color) {  // a choice box of the Options page (631..633)
    disp_sprite(x, y, 631, color, 18, 4, nullptr);
    for (int i = 0; i < middles; ++i) disp_sprite(static_cast<s16>(x + 2 + 24 * i), y, 632, color, 18, 4, nullptr);
    disp_sprite(static_cast<s16>(x + 2 + 24 * middles), y, 633, color, 18, 4, nullptr);
}

// The question belongs to one visit: a frame without the page closes it.
void continuity() {
    const u32 now = host_frame_count();
    if (now != g_lastFrame && now != g_lastFrame + 1) g_asking = false;
    g_lastFrame = now;
}

}  // namespace

const PortText& challenge_page_title() { return kTitle; }

bool challenge_page_listed() { return challenge::active(); }

void challenge_page_draw(u8* w, s16 dx) {
    continuity();
    const u32 pulse = static_cast<u32>(static_cast<s32>(at<s16>(w, 36))) | 0xFF000000u;  // (the game's cursor box)
    for (int r = 0; r < challenge::kRules; ++r) {
        const s16 y = bar_y(r), ty = static_cast<s16>(y + kTextDy);
        disp_sprite(static_cast<s16>(kBarX + dx), y, 622, 0xFFFFFFFF, 18, 5, nullptr);
        if (r == g_cur) draw_box(static_cast<s16>(30 + dx), static_cast<s16>(y + 4), 24, pulse);
        disp_port_text(static_cast<s16>(kNameX + dx), ty, kNames[r]);
        const bool on = challenge::blocks(static_cast<challenge::Rule>(r));
        const bool broken = (challenge::broken() >> r) & 1u;
        disp_port_text(static_cast<s16>(kRight + dx), ty, on ? kOn : broken ? kBroken : kOff, on ? 5 : broken ? 2 : 7, 4,
                       24, TextAlign::kRight);
    }
    disp_port_text(24, kNoteY, g_asking ? kAsk : kNote, g_asking ? 1 : 0);
}

void challenge_page_input(u8* w) {
    continuity();
    const u32 trig = g_pad[0].trig;
    const u16 rep = g_pad[0].repeat;
    if (g_asking) {
        // A: yes; X or any other button of the page: no (B, L/R and Y are the book's)
        if (trig & BTN_A) {
            g_asking = false;
            challenge::switch_off(static_cast<challenge::Rule>(g_cur));
            at<u16>(w, 40) = kSoundDecide;
        } else if (trig & (BTN_X | BTN_UP | BTN_DOWN | BTN_LEFT | BTN_RIGHT)) {
            g_asking = false;
            at<u16>(w, 40) = kSoundCancel;
        }
        return;
    }
    if (rep & (BTN_UP | BTN_DOWN)) {
        g_cur = (g_cur + ((rep & BTN_UP) ? challenge::kRules - 1 : 1)) % challenge::kRules;
        at<u16>(w, 40) = kSoundCursor;
    } else if (trig & BTN_A) {
        if (challenge::blocks(static_cast<challenge::Rule>(g_cur))) {
            g_asking = true;
            at<u16>(w, 40) = kSoundDecide;
        } else {
            at<u16>(w, 40) = kSoundBuzzer;  // (a rule that is off never comes back on)
        }
    }
}

void challenge_page_leave() { g_asking = false; }

bool challenge_page_back() {
    if (!g_asking) return false;
    g_asking = false;
    return true;
}
