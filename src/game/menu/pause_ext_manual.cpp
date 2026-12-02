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

#include "game/game.h"
#include "game/mdlware.h"
#include "game/memory.h"
#include "game/port_text.h"
#include "platform/host.h"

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

// A placeholder until the pages come: one option bar with one line.
const PortText kPlaceholderTitle{{"Extras", "Bonus", "Extras"}, 500};
const PortText kPlaceholderLine{{"Nothing here yet.", "Rien pour l'instant.", "Hier gibt es noch nichts."}, 560};

void placeholder_draw(u8*, s16 dx) {
    disp_sprite(static_cast<s16>(23 + dx), 65, 622, 0xFFFFFFFF, 18, 5, nullptr);  // opt_w00 bar (Options' look)
    disp_port_text(static_cast<s16>(40 + dx), 71, kPlaceholderLine);
}

const Page kPages[] = {
    {&kPlaceholderTitle, placeholder_draw, nullptr},
};
constexpr int kPageCount = static_cast<int>(sizeof(kPages) / sizeof(kPages[0]));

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
    const s16 dx = static_cast<s16>(at<s16>(w, 28) - 24);
    page.draw(w, dx);
    disp_port_text(24, 20, *page.title);
    disp_mes(528, 20, name2id("subgamen"), 360, 0, 255, 4);  // the game's "{B}: Back"
    if (kPageCount > 1) disp_port_text(24, 410, kSwitchHint);
}
