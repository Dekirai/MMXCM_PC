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
// With the setting off (and in automated runs without --pause-extras) every hook takes the game's
// own path, so the menu is the original one. The setting is read when the menu opens
// (pause_ext_latch, field.cpp): changing it in F1 while the menu is open takes effect next time.
// The cockpit work is only written the way the game's own pages write it (+1 close, +40 sound and
// the return to the list); the page's own state lives here.
#include "game/menu/menu.h"

#include "common/log.h"
#include "game/game.h"
#include "game/mdlware.h"
#include "game/memory.h"
#include "game/port_text.h"
#include "platform/dispatch.h"
#include "platform/host.h"

#include <algorithm>

namespace {

bool g_on = false;     // the setting when the menu opened
bool g_fresh = true;   // the next page frame is the first one since the entry was chosen
int g_page = 0;        // the page shown

// ----------------------------------------------------------------- texts (E, F, G)

// (their room: a list row up to the scroll bar, the top band up to the game's "{B}: Back", the bottom
// band up to where the list page has its "{Z}" hint)
const PortText kLabel{{"Extras", "Bonus", "Extras"}, 170};  // the main list's row
const PortText kCaption{{"Show extras", "Visualiser les bonus", "Extras anzeigen"}, 500};
const PortText kSwitchHint{{"{L}/{R}: Switch page", "{L}/{R}: Changer de page", "{L}/{R}: Seite wechseln"}, 390};

// ----------------------------------------------------------------- pages

struct Page {
    const PortText* title;           // the caption at the top left
    void (*draw)(u8* work, s16 dx);  // dx: the slide-in offset of the left window (0 once in place)
    void (*input)(u8* work);         // A, the stick... (B, Y, L and R are the hub's); may be null
};

bool several_pages();

// The bottom band's line of a page (above the L/R hint when there are several pages).
s16 note_y() { return several_pages() ? 380 : 410; }

// ------------------------------------------- the Mettaur dispatch (platform/dispatch.h reads it)

// One option bar per destination, as the game's dispatch menu lists them: the name (the game's own,
// dictionary namstage 1..8 of the loaded common archive, in the game language), a state word (the
// dispatch menu's own words, haken 24..26, which are not loaded in the field; "Explored" is ours, as
// the game only greys the name) and for units on their way the time left on the game's clock, which
// runs on while the menu is open. Units and results stay in the dispatch menu (and the F1 Game tab
// names the units).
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

constexpr s16 kBarX = 23, kBarY = 65, kBarStep = 37;  // opt_w00 bars (pattern 622, 592x32), as the Options page
constexpr s16 kNameX = 40, kStateX = 300, kTimeRight = 600, kTextDy = 6;
constexpr s32 kStageDic = 8;  // namstage

PortLine g_left[dispatch::kDestinations];  // the time left of each destination
bool g_overlapLogged = false;

// The destination's name is in the loaded dictionary (namstage, entry d + 1).
bool stage_name_loaded(int d) {
    const MesEntry& dic = g_dic[kStageDic];
    return dic.info && dic.codes && dic.count > d + 1 && dic.id == name2id("namstage");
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
        const s16 y = static_cast<s16>(kBarY + kBarStep * d), ty = static_cast<s16>(y + kTextDy);
        disp_sprite(static_cast<s16>(kBarX + dx), y, 622, 0xFFFFFFFF, 18, 5, nullptr);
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
    if (!readable) disp_port_text(24, note_y(), kNoteUnreadable);
    else if (!any) disp_port_text(24, note_y(), kNoteNone);
    else if (back) disp_port_text(24, note_y(), kNoteBack);
}

const Page kPages[] = {
    {&kDispatchTitle, dispatch_draw, nullptr},
};
constexpr int kPageCount = static_cast<int>(sizeof(kPages) / sizeof(kPages[0]));

bool several_pages() { return kPageCount > 1; }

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
        g_page = 0;
    }
    disp_sprite(0, 0, 540, 0xFFFFFFFF, 18, -1, nullptr);   // top band
    disp_sprite(0, 368, 541, 0xFFFFFFFF, 18, 6, nullptr);  // bottom band
    sw_leftwin_move(w, 8, 12, 0);                          // slides in with Help's row: +28 from -290 to 24
    // the offset before the input: B (back_to_list) puts the window at -290 for the list's slide-in,
    // and the page's last frame stays where it was, as the game's Help page does
    const s16 dx = static_cast<s16>(at<s16>(w, 28) - 24);
    if (!w[1] && !w[55]) {                                 // not closing, in place
        const u32 trig = g_pad[0].trig;
        if (trig & BTN_Y) {
            w[1] = 100;  // close the menu
            at<u16>(w, 40) = 2;
        } else if (trig & BTN_B) {
            back_to_list(w);
        } else if ((trig & (BTN_L | BTN_R)) && kPageCount > 1) {
            g_page = (g_page + (trig & BTN_R ? 1 : kPageCount - 1)) % kPageCount;
            at<u16>(w, 40) = 0;  // cursor sound
        } else if (kPages[g_page].input) {
            kPages[g_page].input(w);
        }
    }
    const Page& page = kPages[g_page];
    page.draw(w, dx);
    disp_port_text(24, 20, *page.title);
    // the game's "{B}: Back" (sw_disp_caption draws Help's for page 8, so not on the frame B leaves it)
    if (w[52] == kPauseExtEntry) disp_mes(528, 20, name2id("subgamen"), 360, 0, 255, 4);
    if (several_pages()) disp_port_text(24, 410, kSwitchHint);
}
