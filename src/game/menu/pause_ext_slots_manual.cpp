// port: the Extras book's page "Save slots" (pause_ext_manual.cpp, setting pause_menu_extras).
//
// Ten save slots of the port's own beside the memory card, under the quick save and the autosave
// (platform/quicksave.h: the same files and rules; those two rows only load). Y saves into the
// cursor's slot (asking first when it holds a save), A loads it (asking first: progress since the
// last save is lost), X deletes it (asking first); A answers a question with yes, B with no. Saving
// and loading follow the quick save's and the quick load's rules for the field the menu was opened
// from (quicksave::menu_opened): where the quick save key would be refused, the page buzzes and says
// why. A load closes the field menu the game's own way first and then goes the quick load's way.
//
// Layout: on the left seven rows of the twelve (Up/Down, scrolling), each a window built from the
// option bar (pattern 622) two lines high: the slot's number (the quick save and the autosave by
// name) in a column with the game's cursor box, then the chapter and the play time, the place (the
// area banner's names) and when it was saved, in the small font. On the right the scene the slot was
// saved in (192x144, drawn as a texture of its own in a window of the same bars) and below it the
// chapter's title, the party, the leader's level and the date. The bottom band: the buttons, a
// question (its answers on the page line) or what just happened.
//
// A slot whose run is over (True Ironman, platform/challenge.h) says so in place of the play time; A on it gives the
// buzzer and the reason. It can be saved over and deleted as any other.
#include "game/menu/pause_ext_slots_manual.h"

#include "common/log.h"
#include "game/game.h"
#include "game/mdlware.h"
#include "game/memory.h"
#include "game/menu/menu.h"
#include "game/menu/menu_manual.h"
#include "platform/challenge.h"
#include "platform/quicksave.h"

#include <algorithm>
#include <cstdio>
#include <ctime>
#include <set>
#include <string>
#include <vector>

using quicksave::Refusal;
using quicksave::Slot;

namespace {

constexpr int kEntries = quicksave::kSlotCount;  // the quick save, the autosave, slots 1..10
constexpr int kRows = 7;                         // rows shown
constexpr s16 kListX = 23, kListW = 378, kRowY = 65, kRowH = 36, kRowStep = 41;
constexpr s16 kLabelMid = 64, kBoxX = 28, kTextX = 108, kTextRight = 391;
constexpr s16 kPanelX = 409, kPanelW = 206;
constexpr s16 kPicFrameY = 65, kPicFrameH = 148;           // the picture's window
constexpr s16 kPicX = 416, kPicY = 72, kPicW = 192, kPicH = 134;  // 192x144 shown 4:3 in the 640x448 screen
constexpr s16 kInfoY = 221, kInfoH = 126;                  // the details' window (ends at 347, as the rows)
constexpr s16 kInfoX = 418, kInfoRight = 606;
constexpr s16 kNoteY = 380, kFootY = 418, kCountRight = 512;
constexpr s16 kSoundCursor = 0, kSoundDecide = 1, kSoundCancel = 2, kSoundError = 3;

// ---- texts (E, F, G)

const char* pick(const char* e, const char* f, const char* g) {
    const int l = port_language();
    return l == 1 ? f : l == 2 ? g : e;
}

const PortText kQuickLabel{{"Quick", "Rapide", "Schnell"}, 72};
const PortText kAutoLabel{{"Auto", "Auto", "Auto"}, 72};
const PortText kEmpty{{"Empty", "Vide", "Leer"}};
const PortText kDamaged{{"Damaged", "Endommagée", "Beschädigt"}};
const PortText kRunOver{{"Run over", "Partie finie", "Durchgang vorbei"}, 160};
const PortText kNoPicture{{"No picture", "Pas d'image", "Kein Bild"}, 180};
const PortText kHelpSlot{{"{Y}: Save  {A}: Load  {X}: Delete", "{Y} : Sauver  {A} : Charger  {X} : Effacer",
                          "{Y}: Speichern  {A}: Laden  {X}: Löschen"},
                         592};
const PortText kHelpQuick{{"The quick save (F5). {A}: Load", "La sauvegarde rapide (F5). {A} : Charger",
                           "Die Schnellspeicherung (F5). {A}: Laden"},
                          592};
const PortText kHelpAuto{{"Saved when you enter an area. {A}: Load", "Sauvée en entrant dans une zone. {A} : Charger",
                          "Beim Betreten eines Bereichs gesichert. {A}: Laden"},
                         592};
// (autosave=off, the default: an autosave from before still loads)
const PortText kHelpAutoOff{{"The autosave is off (F1). {A}: Load", "Sauvegarde auto désactivée (F1). {A} : Charger",
                             "Automatisches Speichern ist aus (F1). {A}: Laden"},
                            592};
const PortText kAnswers{{"{A}: Yes  {B}: No", "{A} : Oui  {B} : Non", "{A}: Ja  {B}: Nein"}, 380};

// Why the menu cannot save or load here (the quick save's reasons, in the game's words).
const char* refusal_text(Refusal r) {
    switch (r) {
    case Refusal::kBusy: return pick("A save is being loaded.", "Une sauvegarde est en cours de chargement.",
                                     "Ein Spielstand wird gerade geladen.");
    case Refusal::kCountdown: return pick("Not during the countdown.", "Impossible pendant le compte à rebours.",
                                          "Nicht während des Countdowns.");
    case Refusal::kArea: return pick("Not possible in this area.", "Impossible dans cette zone.",
                                     "In diesem Bereich nicht möglich.");
    case Refusal::kEvent: return pick("Not during an event.", "Impossible pendant un événement.",
                                      "Nicht während eines Ereignisses.");
    case Refusal::kConversation: return pick("Not during a conversation.", "Impossible pendant une conversation.",
                                             "Nicht während eines Gesprächs.");
    case Refusal::kTransition: return pick("Not during a transition.", "Impossible pendant une transition.",
                                           "Nicht während eines Übergangs.");
    case Refusal::kAreaChange: return pick("Not while the area changes.", "Impossible pendant un changement de zone.",
                                           "Nicht während eines Bereichswechsels.");
    case Refusal::kDebugMenus: return pick("Not from the debug menus.", "Impossible depuis les menus de débogage.",
                                           "Nicht aus den Debug-Menüs.");
    default: return pick("Not possible right now.", "Impossible pour le moment.", "Gerade nicht möglich.");
    }
}

std::string fmt(const char* f, int a) {
    char buf[160];
    std::snprintf(buf, sizeof(buf), f, a);
    return buf;
}

std::string chapter_short(s32 scenario) {
    if (scenario == 10) return pick("Final chapter", "Chapitre final", "Finale");
    if (scenario >= 1 && scenario <= 9) return fmt(pick("Chapter %d", "Chapitre %d", "Kapitel %d"), scenario);
    return pick("Prologue", "Prologue", "Prolog");
}

std::string play_time(u32 frames) {
    const u32 s = frames / 60;
    char buf[32];
    std::snprintf(buf, sizeof(buf), "%u:%02u:%02u", s / 3600, s / 60 % 60, s % 60);
    return buf;
}

// When it was saved: short for a row, with the year for the details.
std::string saved_at(s64 when, bool year) {
    const std::time_t t = static_cast<std::time_t>(when);
    std::tm tm{};
    if (when <= 0 || localtime_s(&tm, &t) != 0) return {};
    static const char* const kMonths[12] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun",
                                            "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
    char date[24], clock[8];
    const int l = port_language(), d = tm.tm_mday, m = tm.tm_mon + 1, y = tm.tm_year + 1900;
    if (l == 2) {  // 27.11.2026
        if (year) std::snprintf(date, sizeof(date), "%02d.%02d.%04d", d, m, y);
        else std::snprintf(date, sizeof(date), "%02d.%02d.", d, m);
    } else if (l == 1) {  // 27/11/2026
        if (year) std::snprintf(date, sizeof(date), "%02d/%02d/%04d", d, m, y);
        else std::snprintf(date, sizeof(date), "%02d/%02d", d, m);
    } else {  // 27 Nov 2026
        if (year) std::snprintf(date, sizeof(date), "%d %s %04d", d, kMonths[tm.tm_mon], y);
        else std::snprintf(date, sizeof(date), "%d %s", d, kMonths[tm.tm_mon]);
    }
    std::snprintf(clock, sizeof(clock), "%02d:%02d", tm.tm_hour, tm.tm_min);
    return std::string(date) + " " + clock;
}

const char* const kCharacters[7] = {"X", "Zero", "Spider", "Massimo", "Marino", "Cinnamon", "Axl"};

// The width of a UTF-8 text in the game font of `size` pixels.
s32 text_width(const std::string& s, s32 size) {
    PortLine l;
    l.set(s);
    return codes_width(l.codes, l.count, size);
}

// `s` cut to `room` pixels with "..." (a long place name next to the date).
std::string fit(std::string s, s32 room, s32 size) {
    if (text_width(s, size) <= room) return s;
    while (!s.empty()) {
        // (a whole letter: its continuation bytes, then its first byte)
        while (s.size() > 1 && (static_cast<unsigned char>(s.back()) & 0xC0) == 0x80) s.pop_back();
        s.pop_back();
        while (!s.empty() && s.back() == ' ') s.pop_back();
        if (text_width(s + "...", size) <= room) return s + "...";
    }
    return s;
}

void check_room(s32 width, s32 room, const std::string& what) {
    static std::set<std::string> logged;
    if (width > room && logged.insert(what).second)
        log_warn("save slots: %s is %d pixels wide, %d more than its place has", what.c_str(), width, width - room);
}

// ---- windows from the option bar (pattern 622: 592x32, a green frame round a dark middle)

// Each piece is the bar clipped to a part of the window: its left and right ends give the window's
// sides, its top and bottom 16 rows the window's top and bottom, its rows 8..24 the middle (16 at a
// time). The clip rectangles must live until the frame is drawn: a ring for the page's pieces.
RECT g_clips[160];
int g_clipCount = 0;

void bar_piece(s16 barX, s16 barY, s16 x0, s16 y0, s16 x1, s16 y1) {
    if (x1 <= x0 || y1 <= y0) return;
    RECT& r = g_clips[g_clipCount];
    g_clipCount = (g_clipCount + 1) % static_cast<int>(sizeof(g_clips) / sizeof(g_clips[0]));
    r = {x0, y0, x1, y1};
    disp_sprite(barX, barY, 622, 0xFFFFFFFF, 18, 5, &r);
}

void draw_window(s16 x, s16 y, s16 w, s16 h) {
    const s16 half = static_cast<s16>(w / 2);
    const s16 leftBar = x, rightBar = static_cast<s16>(x + w - 592), mid = static_cast<s16>(x + half);
    auto row = [&](s16 top, s16 rows, s16 barRow) {  // window rows top..top+rows from bar row barRow on
        const s16 by = static_cast<s16>(top - barRow);
        bar_piece(leftBar, by, x, top, mid, static_cast<s16>(top + rows));
        bar_piece(rightBar, by, mid, top, static_cast<s16>(x + w), static_cast<s16>(top + rows));
    };
    const s16 edge = static_cast<s16>(std::min<s16>(16, static_cast<s16>(h / 2)));
    row(y, edge, 0);
    for (s16 t = static_cast<s16>(y + edge); t < y + h - edge; t = static_cast<s16>(t + 16))
        row(t, static_cast<s16>(std::min<s16>(16, static_cast<s16>(y + h - edge - t))), 8);
    row(static_cast<s16>(y + h - edge), edge, static_cast<s16>(32 - edge));
}

void draw_box(s16 x, s16 y, int middles, u32 color) {  // a choice box of the Options page (631..633)
    disp_sprite(x, y, 631, color, 18, 4, nullptr);
    for (int i = 0; i < middles; ++i) disp_sprite(static_cast<s16>(x + 2 + 24 * i), y, 632, color, 18, 4, nullptr);
    disp_sprite(static_cast<s16>(x + 2 + 24 * middles), y, 633, color, 18, 4, nullptr);
}

// ---- the picture: a GX texture of its own (RGBA8 tiles, big-endian as the console's), drawn by a
// draw command of the menu's priority as a sprite is (the same render states)

alignas(32) u8 g_tex[quicksave::kPreviewW * quicksave::kPreviewH * 4];
GXTexObj g_texObj;
bool g_texReady = false;
int g_picSlot = -1;     // the slot whose picture g_tex holds
u32 g_picGeneration = 0;
bool g_picValid = false;

void to_tiles(const std::vector<u8>& rgba) {
    constexpr int w = quicksave::kPreviewW, h = quicksave::kPreviewH;
    u8* o = g_tex;
    for (int ty = 0; ty < h / 4; ++ty)
        for (int tx = 0; tx < w / 4; ++tx, o += 64)
            for (int i = 0; i < 16; ++i) {
                const u8* p = rgba.data() + (static_cast<size_t>(ty * 4 + (i >> 2)) * w + tx * 4 + (i & 3)) * 4;
                o[i * 2] = 255;         // A
                o[i * 2 + 1] = p[0];    // R
                o[32 + i * 2] = p[1];   // G
                o[32 + i * 2 + 1] = p[2];  // B
            }
    GXInitTexObj(&g_texObj, g_tex, static_cast<u16>(w), static_cast<u16>(h), GX_TF_RGBA8, 0, 0, 0);  // (clamp, linear)
    g_texReady = true;
}

void draw_picture_cmd(cmd_st* c) {
    if (!g_texReady) return;
    set_render_state(2);
    set_render_state(3);
    set_render_state(6);
    set_render_state(10);
    set_render_state(12);
    set_render_state(18);
    GXLoadTexObj(&g_texObj, 0);
    g_currentTexture = ~0ull;  // (the next set_current_texture loads its own again)
    set_texel_offset(0.0f, 0.0f);
    const f32 x = c->at<s16>(8), y = c->at<s16>(10), x1 = x + c->at<s16>(12), y1 = y + c->at<s16>(14);
    POLY_DIRECT q[4] = {
        {x, y, 0.0f, 0xFFFFFFFFu, 0.0f, 0.0f},
        {x1, y, 0.0f, 0xFFFFFFFFu, 1.0f, 0.0f},
        {x, y1, 0.0f, 0xFFFFFFFFu, 0.0f, 1.0f},
        {x1, y1, 0.0f, 0xFFFFFFFFu, 1.0f, 1.0f},
    };
    draw_poly(q, 4, 1);
}

void disp_picture(s16 x, s16 y, s16 w, s16 h) {
    cmd_st* c = alloc_cmd();
    c->func = draw_picture_cmd;
    c->at<s16>(8) = x;
    c->at<s16>(10) = y;
    c->at<s16>(12) = w;
    c->at<s16>(14) = h;
    entry_cmd(c, 4);  // (over the window's bars at 5)
}

// ---- state (kept while the program runs, like the other pages)

int g_cursor = 2;  // the entry under the cursor (slot 1 first)
int g_top = 0;     // the first row shown
int g_ask = 0;     // a question: 1 overwrite, 2 load, 3 delete
int g_msgFrames = 0;
bool g_stale = true;  // the page was (re)entered: the files are read again
PortLine g_msg, g_count;
PortLine g_rowLine[kRows][4];
PortLine g_info[6];

enum { kAskOverwrite = 1, kAskLoad = 2, kAskDelete = 3 };

Slot slot_at(int entry) { return static_cast<Slot>(entry); }
bool own_slot(int entry) { return entry >= quicksave::kSlot1; }
int number(int entry) { return entry - quicksave::kSlot1 + 1; }

void say(const std::string& text, int frames = 300) {
    g_msg.set(text);
    g_msgFrames = frames;
    check_room(codes_width(g_msg.codes, g_msg.count, 24), 592, "\"" + text + "\"");
}

void keep_visible() {
    if (g_cursor < g_top) g_top = g_cursor;
    if (g_cursor >= g_top + kRows) g_top = g_cursor - kRows + 1;
    g_top = std::clamp(g_top, 0, kEntries - kRows);
}

s16 row_y(int row) { return static_cast<s16>(kRowY + kRowStep * row); }

void draw_row(int row, int entry, s16 dx, u32 pulse) {
    const s16 y = row_y(row);
    draw_window(static_cast<s16>(kListX + dx), y, kListW, kRowH);
    if (entry == g_cursor) draw_box(static_cast<s16>(kBoxX + dx), static_cast<s16>(y + 6), 3, pulse);
    // the label: the slot's number, or the quick save's and the autosave's name in the small font
    if (own_slot(entry)) {
        g_rowLine[row][0].set(std::to_string(number(entry)));
        disp_port_line(static_cast<s16>(kLabelMid + dx), static_cast<s16>(y + 6), g_rowLine[row][0], 0, 4, 24,
                       TextAlign::kCenter);
    } else {
        disp_port_text(static_cast<s16>(kLabelMid + dx), static_cast<s16>(y + 10), entry == quicksave::kQuick ? kQuickLabel : kAutoLabel,
                       1, 4, 16, TextAlign::kCenter);
    }
    const quicksave::SlotInfo s = quicksave::slot_info(slot_at(entry));
    const s16 tx = static_cast<s16>(kTextX + dx), right = static_cast<s16>(kTextRight + dx);
    if (!s.exists || !s.valid) {
        disp_port_text(tx, static_cast<s16>(y + 6), s.exists ? kDamaged : kEmpty, s.exists ? 2 : 7);
        return;
    }
    constexpr s32 kRoom = kTextRight - kTextX;
    // line 1: the chapter, the play time
    const std::string time = play_time(s.playFrames);
    g_rowLine[row][1].set(chapter_short(s.scenario));
    g_rowLine[row][2].set(time);
    disp_port_line(tx, static_cast<s16>(y + 2), g_rowLine[row][1], 0, 4, 16);
    if (s.locked) disp_port_text(right, static_cast<s16>(y + 2), kRunOver, 2, 4, 16, TextAlign::kRight);
    else disp_port_line(right, static_cast<s16>(y + 2), g_rowLine[row][2], 0, 4, 16, TextAlign::kRight);
    // line 2: the place (cut where it would meet the date), when it was saved
    const std::string when = saved_at(s.savedAt, false);
    const s32 whenW = text_width(when, 16);
    std::string place = objective_place(s.stage, s.area, s.sharedMap);
    if (place.empty()) place = "?";
    g_rowLine[row][3].set(fit(place, kRoom - whenW - 10, 16));
    disp_port_line(tx, static_cast<s16>(y + 18), g_rowLine[row][3], 4, 4, 16);
    static PortLine whenLines[kRows];
    whenLines[row].set(when);
    disp_port_line(right, static_cast<s16>(y + 18), whenLines[row], 7, 4, 16, TextAlign::kRight);
    check_room(text_width(chapter_short(s.scenario), 16) + text_width(time, 16) + 10, kRoom, "a row's chapter and play time");
}

// The picture and the details of the cursor's slot.
void draw_panel(s16 dx) {
    const Slot slot = slot_at(g_cursor);
    const quicksave::SlotInfo s = quicksave::slot_info(slot);
    draw_window(static_cast<s16>(kPanelX + dx), kPicFrameY, kPanelW, kPicFrameH);
    draw_window(static_cast<s16>(kPanelX + dx), kInfoY, kPanelW, kInfoH);
    // the picture, read again when the cursor or the slot changed
    if (g_picSlot != g_cursor || g_picGeneration != quicksave::slot_generation()) {
        g_picSlot = g_cursor;
        g_picGeneration = quicksave::slot_generation();
        std::vector<u8> rgba;
        g_picValid = s.valid && quicksave::preview(slot, rgba);
        if (g_picValid) to_tiles(rgba);
    }
    const s16 mid = static_cast<s16>(kPanelX + kPanelW / 2 + dx);
    if (g_picValid) disp_picture(static_cast<s16>(kPicX + dx), kPicY, kPicW, kPicH);
    else if (s.valid) disp_port_text(mid, static_cast<s16>(kPicY + kPicH / 2 - 12), kNoPicture, 7, 3, 24, TextAlign::kCenter);
    // the details
    const s16 x = static_cast<s16>(kInfoX + dx);
    constexpr s32 kRoom = kInfoRight - kInfoX;
    if (!s.valid) {
        disp_port_text(mid, static_cast<s16>(kInfoY + kInfoH / 2 - 12), s.exists ? kDamaged : kEmpty, s.exists ? 2 : 7, 4, 24,
                       TextAlign::kCenter);
        return;
    }
    // the chapter's title and the whole place (two lines each at most), the party (the three who
    // fight) with the leader's level, when it was saved
    s16 y = static_cast<s16>(kInfoY + 8);
    int line = 0;
    auto wrapped = [&](const std::string& text, s16 color) {
        std::vector<std::string> lines = objective_wrap(text, kRoom, 16);
        if (lines.size() > 2) {
            lines.resize(2);
            lines[1] = fit(lines[1] + " ...", kRoom, 16);
        }
        for (std::string& l : lines) {
            l = fit(std::move(l), kRoom, 16);  // (a single word that is too long)
            g_info[line].set(l);
            check_room(codes_width(g_info[line].codes, g_info[line].count, 16), kRoom, "\"" + l + "\" in the details");
            disp_port_line(x, y, g_info[line++], color, 4, 16);
            y = static_cast<s16>(y + 18);
        }
    };
    std::string title = objective_chapter_title(s.scenario);
    if (title.empty()) title = chapter_short(s.scenario);
    wrapped(title, 1);
    std::string place = objective_place(s.stage, s.area, s.sharedMap);
    wrapped(place.empty() ? "?" : place, 4);
    y = static_cast<s16>(kInfoY + 8 + 4 * 18);
    const std::string level = "LV " + std::to_string(s.leaderLevel);
    std::string party;
    for (int i = 0; i < s.party[0] && i < 3; ++i) {
        const int id = static_cast<s8>(s.party[1 + i]);
        if (!party.empty()) party += ", ";
        party += id >= 0 && id < 7 ? kCharacters[id] : "?";
    }
    g_info[line].set(fit(party, kRoom - text_width(level, 16) - 10, 16));
    disp_port_line(x, y, g_info[line++], 0, 4, 16);
    static PortLine levelLine;
    levelLine.set(level);
    disp_port_line(static_cast<s16>(kInfoRight + dx), y, levelLine, 0, 4, 16, TextAlign::kRight);
    y = static_cast<s16>(y + 18);
    g_info[line].set(saved_at(s.savedAt, true));
    disp_port_line(x, y, g_info[line++], 7, 4, 16);
}

// ---- the answers

void do_save(u8* w, int entry) {
    if (quicksave::menu_save(slot_at(entry))) {
        say(fmt(pick("Saved in slot %d.", "Sauvegardé dans l'emplacement %d.", "Auf Platz %d gespeichert."), number(entry)));
        at<u16>(w, 40) = kSoundDecide;
    } else {
        say(pick("The save could not be written.", "La sauvegarde n'a pas pu être écrite.",
                 "Der Spielstand konnte nicht geschrieben werden."));
        at<u16>(w, 40) = kSoundError;
    }
}

}  // namespace

extern const PortText kSaveSlotsTitle{{"Save slots", "Sauvegardes", "Spielstände"}, 500};

void save_slots_draw(u8* w, s16 dx) {
    if (g_stale) {
        g_stale = false;
        quicksave::refresh_slots();
    }
    keep_visible();
    const u32 pulse = static_cast<u32>(static_cast<s32>(at<s16>(w, 36))) | 0xFF000000u;  // (the game's cursor box)
    for (int row = 0; row < kRows; ++row) draw_row(row, g_top + row, dx, pulse);
    draw_panel(dx);
    // the top band: the cursor's place in the list (before the game's "{B}: Back")
    g_count.set(std::to_string(g_cursor + 1) + "/" + std::to_string(kEntries));
    disp_port_line(kCountRight, 20, g_count, 0, 4, 24, TextAlign::kRight);
    // the bottom band
    if (g_ask) {
        disp_port_line(24, kNoteY, g_msg);
        disp_port_text(24, kFootY, kAnswers);
    } else if (g_msgFrames > 0) {
        --g_msgFrames;
        disp_port_line(24, kNoteY, g_msg);
    } else {
        const PortText& help = own_slot(g_cursor) ? kHelpSlot
                               : g_cursor == quicksave::kQuick ? kHelpQuick
                               : quicksave::autosave_enabled() ? kHelpAuto
                                                             : kHelpAutoOff;
        disp_port_text(24, kNoteY, help);
    }
}

void save_slots_input(u8* w) {
    const u32 trig = g_pad[0].trig;
    const u16 rep = g_pad[0].repeat;
    const int entry = g_cursor;
    if (g_ask) {
        // A answers yes (B: save_slots_back); another button of the page no
        if (trig & BTN_A) {
            const int ask = g_ask;
            g_ask = 0;
            g_msgFrames = 0;
            if (ask == kAskOverwrite) {
                do_save(w, entry);
            } else if (ask == kAskDelete) {
                if (quicksave::remove(slot_at(entry))) {
                    say(fmt(pick("Slot %d deleted.", "Emplacement %d effacé.", "Platz %d gelöscht."), number(entry)));
                    at<u16>(w, 40) = kSoundDecide;
                } else {
                    say(pick("The save could not be deleted.", "La sauvegarde n'a pas pu être effacée.",
                             "Der Spielstand konnte nicht gelöscht werden."));
                    at<u16>(w, 40) = kSoundError;
                }
            } else if (ask == kAskLoad) {
                // the menu closes the game's own way (as its Y, the page left first: its files are read
                // again when it opens next), then the quick load's way
                quicksave::menu_load(slot_at(entry));
                save_slots_leave();
                at<u16>(w, 40) = kSoundDecide;
                w[1] = 100;
            }
        } else if ((trig & (BTN_X | BTN_Y)) || (rep & (BTN_UP | BTN_DOWN | BTN_LEFT | BTN_RIGHT))) {
            g_ask = 0;
            g_msgFrames = 0;
            at<u16>(w, 40) = kSoundCancel;
        }
        return;
    }
    if (rep & (BTN_UP | BTN_DOWN)) {
        g_cursor = (g_cursor + ((rep & BTN_UP) ? kEntries - 1 : 1)) % kEntries;  // (wraps, as the game's lists)
        keep_visible();
        g_msgFrames = 0;
        at<u16>(w, 40) = kSoundCursor;
        return;
    }
    const quicksave::SlotInfo s = quicksave::slot_info(slot_at(entry));
    if (trig & BTN_Y) {
        if (!own_slot(entry)) {
            say(pick("This row only loads. Choose slot 1 to 10.", "Chargement seulement : choisissez 1 à 10.",
                     "Nur zum Laden. Wähle Platz 1 bis 10."));
            at<u16>(w, 40) = kSoundError;
        } else if (const Refusal r = quicksave::menu_save_refusal(); r != Refusal::kNone) {
            say(refusal_text(r));
            at<u16>(w, 40) = kSoundError;
        } else if (s.exists) {
            g_ask = kAskOverwrite;
            g_msg.set(fmt(pick("Overwrite slot %d?", "Écraser l'emplacement %d ?", "Platz %d überschreiben?"), number(entry)));
            at<u16>(w, 40) = kSoundDecide;
        } else {
            do_save(w, entry);
        }
    } else if (trig & BTN_A) {
        if (!s.valid) {
            say(s.exists ? pick("This save is damaged.", "Cette sauvegarde est endommagée.", "Dieser Spielstand ist beschädigt.")
                         : pick("There is no save here.", "Aucune sauvegarde ici.", "Hier ist kein Spielstand."));
            at<u16>(w, 40) = kSoundError;
        } else if (s.locked) {
            say(challenge::run_over_text());
            at<u16>(w, 40) = kSoundError;
        } else if (const Refusal r = quicksave::menu_load_refusal(); r != Refusal::kNone) {
            say(refusal_text(r));
            at<u16>(w, 40) = kSoundError;
        } else {
            g_ask = kAskLoad;
            g_msg.set(pick("Load? Unsaved progress is lost.", "Charger ? La progression non sauvée sera perdue.",
                           "Laden? Ungesicherter Fortschritt geht verloren."));
            check_room(codes_width(g_msg.codes, g_msg.count, 24), 592, "the load question");
            at<u16>(w, 40) = kSoundDecide;
        }
    } else if (trig & BTN_X) {
        if (!own_slot(entry) || !s.exists) {
            if (!own_slot(entry))
                say(pick("This row only loads. Choose slot 1 to 10.", "Chargement seulement : choisissez 1 à 10.",
                         "Nur zum Laden. Wähle Platz 1 bis 10."));
            at<u16>(w, 40) = kSoundError;
        } else {
            g_ask = kAskDelete;
            g_msg.set(fmt(pick("Delete slot %d?", "Effacer l'emplacement %d ?", "Platz %d löschen?"), number(entry)));
            at<u16>(w, 40) = kSoundDecide;
        }
    }
}

void save_slots_leave() {
    g_ask = 0;
    g_msgFrames = 0;
    g_stale = true;
}

bool save_slots_back() {
    if (!g_ask) return false;
    g_ask = 0;
    g_msgFrames = 0;
    return true;
}
