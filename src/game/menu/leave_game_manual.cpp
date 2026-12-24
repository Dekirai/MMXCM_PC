// port: the question before the game is left from inside it (platform/leave_game.h), and the title menu's entry
// "Exit game".
//
// The question is a window drawn as the port's others (disp_panel): "Leave the game?", in a running game that
// everything since the last save is lost and how long ago that was (if it was saved since it was started or loaded),
// and Yes and No side by side, the cursor on No. Left/Right move, A takes the choice, B is No. On the title it stands
// in the place of the menu (title_task mode kTitleModeLeave), in the field menu over the Extras book's start page
// (pause_ext_manual.cpp). Yes ends the program at the end of the frame (host_quit).
//
// The title's three entries are pictures of the game; the fourth is written in the game's font, in capitals and drawn
// wider, as the pictures' letters are, with their brightness (grey, or pulsing under the cursor). They all stand
// kTitleExitUp pixels higher then, so that it does not touch the copyright line (y 416).
#include "game/menu/menu_manual.h"

#include "game/engine.h"
#include "game/game.h"
#include "game/mdlware.h"
#include "game/port_text.h"
#include "platform/host.h"
#include "platform/leave_game.h"

#include <string>
#include <vector>

namespace {

constexpr s16 kSoundCursor = 0, kSoundCancel = 2;
constexpr s16 kMid = 320;
// (the title's window over its menu; the field's in the middle of the page. Over everything of the menu: a lower
// priority number is drawn over a higher one)
constexpr s16 kTitleX0 = 160, kTitleY0 = 300, kFieldX0 = 24, kFieldY0 = 140;
constexpr s16 kWindow = 3, kFrame = 2, kText = 1;
constexpr s16 kAnswerDx = 70, kAnswerW = 96;

const PortText kEntry{{"EXIT GAME", "QUITTER LE JEU", "SPIEL BEENDEN"}};
const PortText kQuestion{{"Leave the game?", "Quitter le jeu ?", "Spiel beenden?"}, 300};
const PortText kWarning{{"Everything since the last save is lost.", "Tout depuis la dernière sauvegarde sera perdu.",
                         "Alles seit dem letzten Speichern geht verloren."},
                        568};
const PortText kYes{{"Yes", "Oui", "Ja"}, kAnswerW - 8}, kNo{{"No", "Non", "Nein"}, kAnswerW - 8};

bool g_asking = false;
bool g_inGame = false;
bool g_yes = false;
int g_tick = 0;
PortLine g_lastSave;

void panel(s16 x0, s16 y0, s16 x1, s16 y1, u32 color, s16 prio) { disp_panel(x0, y0, x1, y1, color, 18, prio); }

}  // namespace

void leave_game_ask(bool inGame) {
    g_asking = true;
    g_inGame = inGame;
    g_yes = false;
    g_tick = 0;
}

bool leave_game_asking() { return g_asking; }
void leave_game_close() { g_asking = false; }

s16 leave_game_input() {
    const u32 trig = g_pad[0].trig;
    if (trig & BTN_A) {
        if (g_yes) {
            host_quit(g_inGame ? "Exit game in the field menu" : "Exit game on the title screen");
            return -1;
        }
        g_asking = false;
        return kSoundCancel;
    }
    if (trig & BTN_B) {
        g_asking = false;
        return kSoundCancel;
    }
    if (trig & (BTN_LEFT | BTN_RIGHT)) {
        const bool yes = (trig & BTN_LEFT) != 0;
        if (yes == g_yes) return -1;
        g_yes = yes;
        g_tick = 0;
        return kSoundCursor;
    }
    return -1;
}

void leave_game_draw() {
    const std::string last = g_inGame ? leave_game::last_save(port_language()) : std::string();
    const s16 x0 = g_inGame ? kFieldX0 : kTitleX0, x1 = static_cast<s16>(2 * kMid - x0);
    const s16 y0 = g_inGame ? kFieldY0 : kTitleY0;
    s16 y = static_cast<s16>(y0 + 14);
    disp_port_text(kMid, y, kQuestion, 1, kText, 24, TextAlign::kCenter);
    y = static_cast<s16>(y + 34);
    if (g_inGame) {
        disp_port_text(kMid, y, kWarning, 0, kText, 24, TextAlign::kCenter);
        y = static_cast<s16>(y + 30);
    }
    if (!last.empty()) {
        g_lastSave.set(last);
        disp_port_line(kMid, y, g_lastSave, 4, kText, 16, TextAlign::kCenter);
        y = static_cast<s16>(y + 22);
    }
    y = static_cast<s16>(y + 6);
    // the answers, a pulsing bar behind the cursor's
    const s16 yes = static_cast<s16>(kMid - kAnswerDx), no = static_cast<s16>(kMid + kAnswerDx), at = g_yes ? yes : no;
    g_tick = (g_tick + 1) % 60;
    const u32 pulse = static_cast<u32>(0x70 + (g_tick < 30 ? g_tick : 60 - g_tick) * 2);
    panel(static_cast<s16>(at - kAnswerW / 2), static_cast<s16>(y - 2), static_cast<s16>(at + kAnswerW / 2),
          static_cast<s16>(y + 26), 0x3050B000u | pulse, kFrame);
    disp_port_text(yes, y, kYes, g_yes ? 0 : 7, kText, 24, TextAlign::kCenter);
    disp_port_text(no, y, kNo, g_yes ? 7 : 0, kText, 24, TextAlign::kCenter);
    const s16 y1 = static_cast<s16>(y + 38);
    panel(x0, y0, x1, y1, 0x101840F4u, kWindow);
    panel(x0, y0, x1, static_cast<s16>(y0 + 2), 0x90B0F0FFu, kFrame);
    panel(x0, static_cast<s16>(y1 - 2), x1, y1, 0x90B0F0FFu, kFrame);
    panel(x0, y0, static_cast<s16>(x0 + 2), y1, 0x90B0F0FFu, kFrame);
    panel(static_cast<s16>(x1 - 2), y0, x1, y1, 0x90B0F0FFu, kFrame);
}

void leave_game_title_entry(s16 y, u32 level) {
    constexpr s16 kW = 29, kH = 23;  // (a letter's box; the font's own is square)
    const std::vector<u16>& codes = port_codes(kEntry);
    const s16 count = static_cast<s16>(codes.size());
    const s32 width = codes_width(codes.data(), count, kW);
    disp_codes2(static_cast<s16>(kMid - width / 2), y, codes.data(), count, 0, static_cast<s16>(level), 2, kW, kH);
}
