// port: the port's own texts in the game's font, for pages inside the game's menus (pause_ext_manual.cpp).
// A text is written once per game language (English, French, German: the order of g_language) in
// UTF-8 with game_text::encode's escapes ({B} a controller icon, {c1} a text colour ...). It is turned
// into the game's text codes on first use and kept for the whole run, so a line is one draw command
// (disp_codes2) that points at codes that never move. Nothing of the game's memory is used: no
// message, dictionary or string buffer.
#pragma once

#include "common/types.h"

#include <string>
#include <string_view>
#include <vector>

struct PortText {
    const char* text[3];  // English, French, German
    // The room the text has where it is drawn, in pixels of the font it is drawn in (0: no limit). A
    // wider text is still drawn but named in the log once, so a long word can be shortened.
    s16 maxWidth = 0;
    // (built on first use)
    mutable std::vector<u16> codes[3];
    mutable bool built[3] = {};
    mutable bool checked[3] = {};
};

// A line that changes while it is shown (a clock, a count): set() encodes it again when the text
// differs. Its codes live in the object, which must stay where it is until the frame is drawn
// (static storage), as a PortText's.
struct PortLine {
    static constexpr int kMax = 64;  // codes; a longer text is cut (and named in the log)
    u16 codes[kMax] = {};
    s16 count = 0;
    std::string text;  // (the text encoded)
    void set(std::string_view utf8);
};

enum class TextAlign { kLeft, kCenter, kRight };

// The game language as 0 English, 1 French, 2 German (g_language; "not chosen yet" counts as English).
int port_language();
// The codes of `t` in the game language.
const std::vector<u16>& port_codes(const PortText& t);
// Width of `t` in pixels in the font of `size` pixels (24: the menus' text, 16: the small font).
s32 port_text_width(const PortText& t, s32 size = 24);
// Draws `t` at y with x as its left edge, centre or right edge; colour 0..7 is one of the game's text
// colours (0 white, 1 light yellow, 2 orange, 3 pink, 4 cyan, 5 green, 6 blue, 7 grey), priority as
// the game's (4: menu text).
void disp_port_text(s16 x, s16 y, const PortText& t, s16 color = 0, s16 prio = 4, s16 size = 24,
                    TextAlign align = TextAlign::kLeft, s16 alpha = 255);
// The same for a PortLine.
void disp_port_line(s16 x, s16 y, const PortLine& l, s16 color = 0, s16 prio = 4, s16 size = 24,
                    TextAlign align = TextAlign::kLeft, s16 alpha = 255);
