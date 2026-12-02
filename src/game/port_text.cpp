// port_text.h: the port's own texts as one draw command per line in the game's font.
#include "game/port_text.h"

#include "common/log.h"
#include "game/game.h"
#include "game/mdlware.h"
#include "platform/game_text.h"

#include <algorithm>
#include <string_view>

int port_language() {
    const s32 lang = g_language;
    return lang >= 0 && lang <= 2 ? lang : 0;
}

const std::vector<u16>& port_codes(const PortText& t) {
    const int lang = port_language();
    if (!t.built[lang]) {
        t.built[lang] = true;
        const std::string_view text = t.text[lang] ? t.text[lang] : "";
        t.codes[lang] = game_text::encode(text);
        // the encoder against the decoder of the game's own names: plain text must come back unchanged
        // (escapes, typographic quotes and arrows have no plain form)
        bool plain = text.find('{') == std::string_view::npos;
        for (const char ch : text) plain = plain && static_cast<unsigned char>(ch) < 0xE0;
        if (plain && game_text::decode(t.codes[lang]) != text)
            log_warn("port text: \"%.*s\" reads back as \"%s\"", static_cast<int>(text.size()), text.data(),
                     game_text::decode(t.codes[lang]).c_str());
    }
    return t.codes[lang];
}

s32 port_text_width(const PortText& t, s32 size) {
    const std::vector<u16>& c = port_codes(t);
    return codes_width(c.data(), static_cast<s32>(c.size()), size);
}

void PortLine::set(std::string_view utf8) {
    if (utf8 == text && (count || utf8.empty())) return;
    text.assign(utf8);
    const std::vector<u16> c = game_text::encode(utf8);
    if (c.size() > static_cast<size_t>(kMax)) log_warn("port text: \"%s\" has more than %d codes", text.c_str(), kMax);
    count = static_cast<s16>(std::min(c.size(), static_cast<size_t>(kMax)));
    std::copy_n(c.begin(), count, codes);
}

void disp_port_line(s16 x, s16 y, const PortLine& l, s16 color, s16 prio, s16 size, TextAlign align, s16 alpha) {
    if (align != TextAlign::kLeft) {
        const s32 w = codes_width(l.codes, l.count, size);
        x = static_cast<s16>(align == TextAlign::kCenter ? x - w / 2 : x - w);
    }
    disp_codes2(x, y, l.codes, l.count, color, alpha, prio, size, size);
}

void disp_port_text(s16 x, s16 y, const PortText& t, s16 color, s16 prio, s16 size, TextAlign align, s16 alpha) {
    const std::vector<u16>& c = port_codes(t);
    if (align != TextAlign::kLeft || (t.maxWidth > 0 && !t.checked[port_language()])) {
        const s32 w = codes_width(c.data(), static_cast<s32>(c.size()), size);
        if (t.maxWidth > 0 && !t.checked[port_language()]) {
            t.checked[port_language()] = true;
            if (w > t.maxWidth)
                log_warn("port text: \"%s\" is %d pixels wide, %d more than its place has", t.text[port_language()], w,
                         w - t.maxWidth);
        }
        if (align == TextAlign::kCenter) x = static_cast<s16>(x - w / 2);
        else if (align == TextAlign::kRight) x = static_cast<s16>(x - w);
    }
    disp_codes2(x, y, c.data(), static_cast<s16>(c.size()), color, alpha, prio, size, size);
}
