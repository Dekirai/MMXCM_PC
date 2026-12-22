// Mdlware.o text: string buffers, dictionaries, message pages, glyphs.
#include "game/be_check.h"
#include "game/mdlware.h"

#include "common/log.h"
#include "game/game.h"
#include "platform/host.h"

#include <cstdarg>
#include <cstdio>


namespace {
// Original tables in main.dol.
inline s16 glyph_table(u32 i) { return gc<be_s16>(0x802AF374)[i]; }   // SJIS index -> glyph
inline u8 glyph_width_table(u32 i) { return gc<u8>(0x802B3188)[i]; }  // width of glyph at 24 px
inline u16 code_table(u32 i) { return gc<be_u16>(0x802B15A0)[i & 0xFFF]; }  // text code -> SJIS
inline u16 sjis_string_table(u32 i) { return gc<be_u16>(0x802B3344)[i]; }
inline u32 text_color(u32 i) { return gc<be_u32>(0x802AF354)[i & 7]; }

MMX_BSS(u64[5], g_fontTex, 0x8051A268);  // mj01e mj02e mj03 mj04 mj05
MMX_BSS(char[256], g_strBuf, 0x804A4234);

// make_tag2 output (0x8051A760).
struct TagLine {
    u16 first;
    u16 count;
    u32 waitKey;
};
struct TagGlyph {
    u16 code;
    s16 x;
    s16 y;
    s16 wait;
};
struct TagResult {
    TagLine* lines;
    TagGlyph* glyphs;
    u16 lineCount;
    u16 glyphCount;
};
MMX_BSS(TagLine[8], g_tagLines, 0x8051A76C);
MMX_BSS(TagGlyph[1024], g_tagGlyphs, 0x8051A7AC);
MMX_BSS(TagResult, g_tag, 0x8051A760);

u16 sjis_index(u16 code) {
    if (code == 0x8140) return 0xFFFF;
    s16 hi = static_cast<s16>(code >> 8);
    s16 lo = static_cast<s16>(code & 0xFF);
    if (hi >= 0xE0) hi = static_cast<s16>(hi - 64);
    if (lo >= 0x80) lo = static_cast<s16>(lo - 1);
    return static_cast<u16>(lo + 188 * (hi - 129) - 65);
}

MesEntry* find_mes(u64 id) {
    s16 i = 0;
    while (g_mes[i].id != id && i != 15) ++i;
    return &g_mes[i];
}

// Width of a text code in a font of `size` pixels.
s32 code_width(u16 code, s32 size) { return glyph_width(sjis_to_glyph(code_table(code)), size); }
}  // namespace

s32 sjis_to_glyph(u16 sjis) {
    u16 idx = sjis_index(sjis);
    return idx < 0x1116 ? glyph_table(idx) : 4095;
}

s32 glyph_width(s32 glyph, s32 size) {
    if (glyph == 1350) glyph = 12;
    if (glyph >= 441) return size;
    return static_cast<s16>(size * glyph_width_table(glyph) / 24);
}

void set_string(s32 index, const u8* sjis) {
    u16* dst = g_strings[index];
    if (sjis) {
        // halfword reads: game data is big-endian, run-time code buffers
        // (set_string_num) native; the loop tests the code's first byte
        while (static_cast<u16>(mem<u16>(sjis)) >> 8) {
            u16 c = mem<u16>(sjis);
            sjis += 2;
            s16 idx = static_cast<s16>(sjis_index(c));
            if (idx >= 0) *dst++ = sjis_string_table(idx);
        }
    }
    *dst = 0xFFFF;
}

void set_string_dic(s32 index, s32 dic, s32 entry) {
    if (index >= 100) return;
    MesEntry& d = g_dic[static_cast<s16>(dic)];
    u8* rec = d.info + 4 * static_cast<s16>(entry);
    s16 off = fds16(rec, 0), count = fds16(rec, 2);
    const u8* src = d.codes + 2 * off;
    for (s16 i = 0; i < count; ++i) g_strings[index][i] = fd16(src, 2 * i);
    g_strings[index][count] = 0xFFFF;
}

void init_string() {
    for (auto& s : g_strings) s[0] = 0xFFFF;
}

u8* get_mes_info(u64 id, s16 index) {
    MesEntry* m = find_mes(id);
    if (m->count > index) return m->info + 32 * index;
    return nullptr;
}

void init_mes() {
    g_fontTex[0] = name2id("mj01e");
    g_fontTex[1] = name2id("mj02e");
    g_fontTex[2] = name2id("mj03");
    g_fontTex[3] = name2id("mj04");
    g_fontTex[4] = name2id("mj05");
}

void init_kaiwa() {}
void init_dic() {}

// ------------------------------------------------------------- dictionary

static void draw_dic(cmd_st* c) {
    s16 dic = c->at<s16>(12), entry = c->at<s16>(14);
    s32 x = c->at<s16>(8);
    MesEntry& d = g_dic[dic];
    const u8* rec = d.info + 4 * entry;
    s32 count = fds16(rec, 2);
    const u8* codes = d.codes + 2 * fds16(rec, 0);
    s16 w = c->at<s16>(20);
    for (s32 i = 0; i < count; ++i) {
        u16 code = fd16(codes, 2 * i);
        if (code == 0x8B00) {
            x = static_cast<s16>(x + w / 2);
        } else if (code == 0x8C00) {
            x += w;
        } else {
            s32 g = sjis_to_glyph(code_table(code));
            draw_moji2(static_cast<s16>(x), c->at<s16>(10), static_cast<u16>(g | (c->at<u16>(16) << 12)),
                       c->at<s16>(18), w, c->at<s16>(22));
            x += glyph_width(g, w);
        }
    }
}

void disp_dic2(s16 x, s16 y, s32 dic, s32 entry, s32 color, s32 alpha, s32 prio, s32 w, s32 h) {
    cmd_st* c = alloc_cmd();
    c->func = draw_dic;
    c->at<s16>(8) = x;
    c->at<s16>(10) = y;
    c->at<s16>(20) = static_cast<s16>(w);
    c->at<s16>(22) = static_cast<s16>(h);
    c->at<s16>(12) = static_cast<s16>(dic);
    c->at<s16>(14) = static_cast<s16>(entry);
    c->at<s16>(16) = static_cast<s16>(color);
    c->at<s16>(18) = static_cast<s16>(alpha);
    entry_cmd(c, static_cast<s16>(prio));
}

void disp_dic(s16 x, s16 y, s32 dic, s32 entry, s32 color, s32 alpha, s32 prio) {
    disp_dic2(x, y, dic, entry, color, alpha, prio, 24, 24);
}

u16 get_dic2(s16 dic, s16 entry) {
    MesEntry& d = g_dic[dic];
    const u8* rec = d.info + 4 * entry;
    s32 count = fds16(rec, 2);
    const u8* codes = d.codes + 2 * fds16(rec, 0);
    s32 w = 0;
    for (s32 i = 0; i < count; ++i) {
        u16 code = fd16(codes, 2 * i);
        if (code == 0x8B00)
            w += glyph_width(sjis_to_glyph(code_table(0x8B00)), 24) / 2;  // table[0xB00], indexed by the masked code
        else
            w += code_width(code, 24);
    }
    return static_cast<u16>(w);
}

// port: a line of the port's own text (port_text.h), drawn as draw_dic draws a dictionary entry.
static void draw_codes(cmd_st* c) {
    const auto* codes = reinterpret_cast<const u16*>(static_cast<std::uintptr_t>(c->at<u32>(24)));
    const s16 count = c->at<s16>(28), w = c->at<s16>(20), h = c->at<s16>(22), alpha = c->at<s16>(18);
    const s16 y = c->at<s16>(10);
    const u16 base = c->at<u16>(16);
    u16 color = base;
    s32 x = c->at<s16>(8);
    for (s16 i = 0; i < count; ++i) {
        const u16 code = codes[i];
        if (code == 0x8B00) {
            x = static_cast<s16>(x + w / 2);
        } else if (code == 0x8C00) {
            x += w;
        } else if ((code & 0xFF00) == 0x8300) {
            color = static_cast<u16>(code & 7);
        } else if (code == 0x8400) {
            color = base;
        } else if (!(code & 0x8000)) {
            const s32 g = sjis_to_glyph(code_table(code));
            if (g == 4095) continue;
            draw_moji2(static_cast<s16>(x), y, static_cast<u16>(g | (color << 12)), alpha, w, h);
            x += glyph_width(g, w);
        }
    }
}

void disp_codes2(s16 x, s16 y, const u16* codes, s16 count, s16 color, s16 alpha, s16 prio, s16 w, s16 h) {
    if (!codes || count <= 0) return;
    cmd_st* c = alloc_cmd();
    c->func = draw_codes;
    c->at<s16>(8) = x;
    c->at<s16>(10) = y;
    c->at<s16>(16) = color;
    c->at<s16>(18) = alpha;
    c->at<s16>(20) = w;
    c->at<s16>(22) = h;
    c->at<u32>(24) = static_cast<u32>(reinterpret_cast<std::uintptr_t>(codes));
    c->at<s16>(28) = count;
    entry_cmd(c, prio);
}

s32 codes_width(const u16* codes, s32 count, s32 size) {
    s32 w = 0;
    for (s32 i = 0; codes && i < count; ++i) {
        const u16 code = codes[i];
        if (code == 0x8B00) {
            w += size / 2;
        } else if (code == 0x8C00) {
            w += size;
        } else if (!(code & 0x8000)) {
            const s32 g = sjis_to_glyph(code_table(code));
            if (g != 4095) w += glyph_width(g, size);
        }
    }
    return w;
}

u8* get_dic(s16 dic, s16 entry, s16* count) {
    MMX_BE_CHECK("get_dic(count)", count, 2, nullptr, kBeWrite);
    MesEntry& d = g_dic[dic];
    const u8* rec = d.info + 4 * entry;
    *count = fds16(rec, 2);
    return d.codes + 2 * fds16(rec, 0);
}

// --------------------------------------------------------------- messages

void* make_tag2(s16 x, s16 y, s16 lineStep, s16 centerX, s16 centerY, u64 mesId, s16 index, s16 size) {
    MesEntry* m = find_mes(mesId);
    // port: an empty text for a message whose archive is not loaded (seen only in the debug stage
    // select's stage 0, whose archive is not on the disc); the original reads low memory there
    if (!m->info) {
        static u64 logged = 0;
        if (logged != mesId)
            log_warn("message %08X%08X/%d: its archive is not loaded", static_cast<u32>(mesId >> 32),
                     static_cast<u32>(mesId), index);
        logged = mesId;
    }
    const u8* info = m->info ? m->info + 32 * index : nullptr;
    s16 half = static_cast<s16>(size / 2);
    const u8* codes = info ? m->codes + 2 * fd16(info, 0) : nullptr;
    u16 codeCount = info ? fd16(info, 2) : 0;
    s32 cx = x;
    s16 cy = y;
    s16 wait = static_cast<s16>(g_textSpeed + 1);
    s32 glyph = 0;       // total glyphs
    s16 color = 0;
    s32 onLine = 0;      // glyphs on the current line
    s16 pages = 0;
    bool centerLine = false;
    TagLine* line = g_tagLines;
    line->first = 0;
    line->waitKey = 0;

    auto push = [&](u16 code) {
        TagGlyph& g = g_tagGlyphs[static_cast<s16>(glyph)];
        g.code = static_cast<u16>(code | (color << 12));
        g.x = static_cast<s16>(cx);
        g.y = cy;
        g.wait = wait;
        ++glyph;
        ++onLine;
        cx += code_width(g.code, size);
    };
    auto center_page = [&]() {
        s16 dy = static_cast<s16>(centerY - (cy - lineStep + y + 24) / 2);
        for (s32 j = 0; j <= line->count; ++j) g_tagGlyphs[j + line->first].y += dy;
    };

    for (s32 n = 0; n < codeCount; ++n) {
        u16 code = fd16(codes, 2 * n);
        if ((code & 0xC000) == 0xC000) {
            MesEntry& d = g_dic[(code >> 9) & 0x1F];
            const u8* rec = d.info + 4 * (code & 0x1FF);
            const u8* dc = d.codes + 2 * fds16(rec, 0);
            s16 dn = fds16(rec, 2);
            for (s16 k = 0; k < dn; ++k) {
                u16 v = fd16(dc, 2 * k);
                if (v == 0x8B00)
                    cx = static_cast<s16>(cx + half);
                else if (v == 0x8C00)
                    cx += size;
                else
                    push(v);
            }
        } else if ((code & 0xC000) == 0x8000) {
            u8 param = static_cast<u8>(code);
            switch ((code >> 8) & 0xF) {
            case 0:  // new line
                if ((centerLine && centerX >= 0) || centerX == -2) {
                    s16 dx = static_cast<s16>((centerX == -2 ? 320 : centerX) - (static_cast<s16>(cx) + x) / 2);
                    for (s32 k = 1; k <= static_cast<s16>(onLine); ++k) g_tagGlyphs[static_cast<s16>(glyph) - k].x += dx;
                    centerLine = false;
                }
                cx = x;
                cy = static_cast<s16>(cy + lineStep);
                onLine = 0;
                break;
            case 1:
            case 2:  // end of page (2: wait for a key)
                if (((code >> 8) & 0xF) == 2) line->waitKey = 1;
                line->count = static_cast<u16>(glyph - line->first);
                if (centerY >= 0) center_page();
                line[1].first = static_cast<u16>(glyph);
                cx = x;
                cy = y;
                line[1].waitKey = 0;
                ++line;
                ++pages;
                break;
            case 3: color = param; break;
            case 4: color = 0; break;
            case 5: g_tagGlyphs[static_cast<s16>(glyph) - 1].wait += param; break;
            case 6: {  // insert string buffer
                u32 si = param >= 100 ? 0 : param;
                for (const u16* s = g_strings[si]; *s != 0xFFFF; ++s) {
                    if (*s == 0x8B00)
                        cx = static_cast<s16>(cx + half);
                    else if (*s == 0x8C00)
                        cx += size;
                    else
                        push(*s);
                }
                break;
            }
            case 7:
                if (param == 2)
                    wait = 2;
                else if (param >= 2) {
                    if (param < 4) wait = 0;
                } else if (param) {
                    wait = 32;
                } else {
                    wait = 4;
                }
                break;
            case 8: wait = static_cast<s16>(g_textSpeed + 1); break;
            case 10: centerLine = true; break;
            case 11: cx = static_cast<s16>(cx + half); break;
            case 12: cx += size; break;
            default: break;
            }
        } else {
            push(code);
        }
    }
    line->count = static_cast<u16>(glyph - line->first);
    if (centerY >= 0) center_page();
    g_tag.glyphCount = static_cast<u16>(glyph);
    g_tag.lines = g_tagLines;
    g_tag.glyphs = g_tagGlyphs;
    g_tag.lineCount = static_cast<u16>(pages + 1);
    return &g_tag;
}

// 800260EC draw_moji__FP6cmd_st
static void draw_moji_cmd(cmd_st* c) {
    draw_moji2(c->at<s16>(8), c->at<s16>(10), c->at<u16>(12), c->at<s16>(14), c->at<s16>(16), c->at<s16>(18));
}

// Queues one glyph (code already mapped to a glyph number | color << 12).
static void queue_moji(s16 x, s16 y, u16 glyph, s16 alpha, s16 w, s16 h, s16 prio) {
    cmd_st* c = alloc_cmd();
    c->func = draw_moji_cmd;
    c->at<s16>(8) = x;
    c->at<s16>(10) = y;
    c->at<s16>(16) = w;
    c->at<s16>(18) = h;
    c->at<u16>(12) = (glyph & 0xFFF) == 0xFFF ? 60 : glyph;
    c->at<s16>(14) = alpha;
    entry_cmd(c, prio);
}

static u16 tag_glyph(u16 code) { return static_cast<u16>((code & 0xF000) | sjis_to_glyph(code_table(code))); }

static void draw_mes(cmd_st* c) {
    auto* t = static_cast<TagResult*>(make_tag2(c->at<s16>(8), c->at<s16>(10), c->at<s16>(32), -1, -1,
                                                c->at<u64>(16), c->at<s16>(24), c->at<s16>(30)));
    TagGlyph* g = t->glyphs + t->lines[0].first;
    for (s32 i = 0; i < t->lines[0].count; ++i, ++g) {
        s32 glyph = sjis_to_glyph(code_table(g->code));
        draw_moji2(g->x, g->y, static_cast<u16>(glyph | (c->at<u16>(26) << 12)), c->at<s16>(28), c->at<s16>(30),
                   c->at<s16>(32));
    }
}

void disp_mes2(s16 x, s16 y, u64 id, s16 index, s16 color, s16 alpha, s16 prio, s16 w, s16 h) {
    cmd_st* c = alloc_cmd();
    c->func = draw_mes;
    c->at<s16>(8) = x;
    c->at<s16>(10) = y;
    c->at<s16>(30) = w;
    c->at<s16>(32) = h;
    c->at<u64>(16) = id;
    c->at<s16>(24) = index;
    c->at<s16>(26) = color;
    c->at<s16>(28) = alpha;
    entry_cmd(c, prio);
}

void disp_mes(s16 x, s16 y, u64 id, s16 index, s16 color, s16 alpha, s16 prio) {
    disp_mes2(x, y, id, index, color, alpha, prio, 24, 24);
}

void print_mes2(s16 x, s16 y, s16 lineStep, s16 centerX, s16 centerY, u64 id, s16 index, s16 prio) {
    auto* t = static_cast<TagResult*>(make_tag2(x, y, lineStep, centerX, centerY, id, index, 24));
    TagGlyph* g = t->glyphs + t->lines[0].first;
    for (s32 i = 0; i < t->lines[0].count; ++i, ++g) queue_moji(g->x, g->y, tag_glyph(g->code), 255, 24, 24, prio);
}

void print_mes2_dummy(s16, s16, s16, s16, s16, u64, s16, s16) {}

// Page-by-page message printer state.

s32 print_mes(PRINT_INFO* p, u64 id, s16 index, s16 prio) {
    MMX_BE_CHECK("print_mes(info)", p, sizeof(PRINT_INFO), "xxxxxx", kBeRead);
    auto* t = static_cast<TagResult*>(make_tag2(p->x, p->y, p->lineStep, p->centerX, p->centerY, id, index, 24));
    // port: text_speed (host.h) on the pages that wait for A: fast writes kFastLetters letters a
    // frame, instant the whole page at once. Pages the game turns by itself (waitKey: the page
    // turns once it is written) keep the game's timing, and A works as in the game.
    constexpr s16 kFastLetters = 3;
    const int textSpeed = host_config().textSpeed;
    const auto quick_page = [&] { return textSpeed != 0 && !t->lines[p->page].waitKey; };
    if (p->shown >= 0 && !quick_page()) {
        s16 v = p->timer++;
        if (v == p->wait) {
            p->timer = 0;
            p->shown = p->next;
        }
    }
    if (g_pad[0].trig & 0x300) {
        if (p->shown < 0) {
            if (p->shown == -2) {
                if (p->page == t->lineCount - 1) {
                    p->shown = -3;
                } else {
                    p->timer = 0;
                    p->shown = 0;
                    ++p->page;
                }
            }
        } else {
            p->shown = -1;
        }
    }
    if (p->shown >= 0 && quick_page()) {
        p->timer = 0;
        p->shown = textSpeed == 2 ? -1 : static_cast<s16>(p->shown + kFastLetters);
    }
    TagLine* line = &t->lines[p->page];
    TagGlyph* g = t->glyphs + line->first;
    s32 i = 0;
    for (; i < line->count; ++i, ++g) {
        queue_moji(g->x, g->y, tag_glyph(g->code), 255, 24, 24, prio);
        p->wait = g->wait;
        if (i == p->shown) {
            if (p->wait) break;
            p->shown = static_cast<s16>(p->shown + 1);
        }
    }
    if (i == line->count) {
        if (p->shown == -3) return 1;
        if (line->waitKey) {
            p->timer = 0;
            p->shown = 0;
            ++p->page;
        } else {
            p->shown = -2;
        }
        return 0;
    }
    p->next = static_cast<s16>(p->shown + 1);
    return 0;
}

// ------------------------------------------------------------------ glyphs

void draw_moji2(s16 x, s16 y, u16 code, s16 alpha, s16 w, s16 h) {
    set_render_state(2);
    set_render_state(3);
    set_render_state(6);
    set_render_state(10);
    set_render_state(12);
    set_render_state(18);
    u32 color = text_color(code >> 12) | static_cast<u32>(alpha);
    s32 g = code & 0xFFF;
    if (g == 1350) g = 12;
    POLY_DIRECT v[4];
    f32 x0 = x, y0 = y, x1 = static_cast<f32>(x + w);
    u64 tex;
    f32 u0, v0, u1, v1, y1;
    if (g < 1491) {
        s32 c = g % 441;
        if (w == 16 && h == 16) {
            u0 = ppc_fdivs(static_cast<f32>(16 * (c % 21)), 344.0f);
            v0 = ppc_fdivs(static_cast<f32>(16 * (c / 21)), 344.0f);
            u1 = ppc_fdivs(static_cast<f32>(16 * (c % 21) + 16), 344.0f);
            v1 = ppc_fdivs(static_cast<f32>(16 * (c / 21) + 16), 344.0f);
            y1 = static_cast<f32>(y + 16);
            tex = g_fontTex[1];
        } else {
            u0 = ppc_fmuls(static_cast<f32>(24 * (c % 21)), 0.001953125f);
            v0 = ppc_fmuls(static_cast<f32>(24 * (c / 21)), 0.001953125f);
            u1 = ppc_fmuls(static_cast<f32>(24 * (c % 21) + 24), 0.001953125f);
            v1 = ppc_fmuls(static_cast<f32>(24 * (c / 21) + 24), 0.001953125f);
            y1 = static_cast<f32>(y + h);
            tex = g_fontTex[g / 441];
        }
    } else {
        // the icon column is truncated to s16 (extsh) before the conversion
        const s16 col = static_cast<s16>(24 * (g - 1491));
        u0 = ppc_fmuls(static_cast<f32>(col), 0.001953125f);
        u1 = ppc_fmuls(static_cast<f32>(col + 24), 0.001953125f);
        v0 = 0.0f;
        v1 = 1.0f;
        y1 = static_cast<f32>(y + h);
        color = 0xFFFFFFFFu;
        tex = name2id("icon24");
    }
    v[0] = {x0, y0, 0.0f, color, u0, v0};
    v[1] = {x1, y0, 0.0f, color, u1, v0};
    v[2] = {x0, y1, 0.0f, color, u0, v1};
    v[3] = {x1, y1, 0.0f, color, u1, v1};
    set_current_texture(tex, 0);
    set_texel_offset(0.0f, 0.0f);
    draw_poly(v, 4, 1);
}

static u16 digit_glyph(char c) {
    const be_u16* s = gc<be_u16>(gc<be_u32>(0x802AF32C)[c - '0']);
    return static_cast<u16>(sjis_to_glyph(*s));
}

void print_number_font3(s16 x, s16 y, const char* s, s16 color, s16 alpha, s16 prio, s16 w, s16 h) {
    if (!s) return;
    s16 c12 = static_cast<s16>(color << 12);
    for (; *s; ++s, x = static_cast<s16>(x + w)) {
        if (*s == ' ') continue;
        u16 g = digit_glyph(*s);
        cmd_st* c = alloc_cmd();
        c->func = draw_moji_cmd;
        c->at<s16>(8) = x;
        c->at<s16>(10) = y;
        c->at<s16>(16) = w;
        c->at<s16>(18) = h;
        c->at<u16>(12) = ((g & 0xFFF) | (c12 & 0xFFF)) == 0xFFF ? 60 : static_cast<u16>(g | c12);
        c->at<s16>(14) = alpha;
        entry_cmd(c, prio);
    }
}

void print_number_font(s16 x, s16 y, const char* s, s16 color, s16 prio) {
    if (!s) return;
    s16 c12 = static_cast<s16>(color << 12);
    for (; *s; ++s, x = static_cast<s16>(x + 24)) {
        if (*s == ' ') continue;
        queue_moji(x, y, static_cast<u16>(digit_glyph(*s) | c12), 255, 24, 24, prio);
    }
}

void print_font2(s16 x, s16 y, const char* sjis, s16 color, s16 alpha, s16 prio) {
    if (!sjis) return;
    s16 c12 = static_cast<s16>(color << 12);
    for (; *sjis; sjis += 2, x = static_cast<s16>(x + 24)) {
        u16 code = static_cast<u16>((static_cast<u8>(sjis[0]) << 8) | static_cast<u8>(sjis[1]));
        s32 g = sjis_to_glyph(code);
        if (g == 4095) continue;
        cmd_st* c = alloc_cmd();
        c->func = draw_moji_cmd;
        c->at<s16>(8) = x;
        c->at<s16>(10) = y;
        c->at<s16>(16) = 24;
        c->at<s16>(18) = 24;
        c->at<u16>(12) = ((g & 0xFFF) | (c12 & 0xFFF)) == 0xFFF ? 60 : static_cast<u16>(g | c12);
        c->at<s16>(14) = alpha;
        entry_cmd(c, prio);
    }
}

void print_font(s16 x, s16 y, const char* sjis, s16 color, s16 prio) { print_font2(x, y, sjis, color, 255, prio); }

// ------------------------------------------------------------------ kaiwa

static KaiwaEntry* find_kaiwa(u64 id) {
    s16 i = 0;
    while (g_kaiwa[i].id != id && i != 7) ++i;
    return &g_kaiwa[i];
}

void print_kaiwa_line(PRINT_INFO* p, u64 id, s16 kaiwa, s16 line, s16 color, s16 prio) {
    MMX_BE_CHECK("print_kaiwa_line(info)", p, sizeof(PRINT_INFO), "xxxxxx", kBeRead);
    KaiwaEntry* k = find_kaiwa(id);
    if (kaiwa >= k->count) return;
    const u8* rec = k->p12 + 4 * (fds16(k->p8, 40 * kaiwa) + line);
    const u8* codes = k->p16 + 2 * fds16(rec, 0);
    s16 count = fds16(rec, 2);
    s32 c12 = color << 12;
    s32 x = 64;
    s16 y = static_cast<s16>(p->y + p->lineStep * line);
    for (s32 i = 0; i < count; ++i) {
        u16 code = fd16(codes, 2 * i);
        if (code == 4095) {
            x += 12;
            continue;
        }
        u16 full = static_cast<u16>((code & 0xFFF) | c12);
        s32 g = sjis_to_glyph(code_table(full));
        queue_moji(static_cast<s16>(x), y, static_cast<u16>((c12 & 0xF000) | g), 255, 24, 24, prio);
        x += glyph_width(g, 24);
    }
}

s16 get_kaiwa_info(u64 id, s16 kaiwa, s16* a3, s16* a4, s16* a5, char** name) {
    if (g_checkBe) {
        void* caller = _ReturnAddress();
        for (s16* o : {a3, a4, a5}) MMX_BE_CHECK_AT("get_kaiwa_info(s16 out)", o, 2, nullptr, kBeWrite, caller);
        MMX_BE_CHECK_AT("get_kaiwa_info(name)", name, 4, nullptr, kBeWrite, caller);
    }
    KaiwaEntry* k = find_kaiwa(id);
    u8* rec = k->p8 + 40 * kaiwa;
    *a3 = fds16(rec, 2);
    *a4 = fds16(rec, 4);
    *a5 = fds16(rec, 6);
    *name = reinterpret_cast<char*>(rec + 8);
    return *a5;
}

u64 get_kaiwa_id(s16 index) { return g_kaiwa[index].id; }

// ------------------------------------------------------------ debug font

void print_dfont(s16 x, s16 y, const char* s, u32 color, s32 blend, s16 prio) {
    if (!g_debugFont && !prio) return;
    for (; *s; ++s, x = static_cast<s16>(x + 16)) {
        s32 ch = *s;
        if (ch >= 'a' && ch <= 'z') ch -= 32;
        if (ch == ' ') continue;
        disp_sprite(x, y, static_cast<s16>(ch - 32), color, blend, prio, nullptr);
    }
}

char* make_str(const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    std::vsnprintf(g_strBuf, sizeof(g_strBuf), fmt, args);
    va_end(args);
    return g_strBuf;
}

char* sgets(char* dst, char* src, char* start, u32 size) {
    for (;;) {
        if (static_cast<u32>(src - start) >= size) return nullptr;
        u8 c = static_cast<u8>(*src);
        if (c == '\r' && src[1] == '\n') {
            *dst = 0;
            return src + 2;
        }
        if (c == '\n') break;
        *dst++ = static_cast<char>(c);
        ++src;
    }
    *dst = 0;
    return src + 1;
}

// ---------------------------------------------------------------- ids

u64 name2id(const char* name) {
    s32 n = static_cast<s32>(std::strlen(name));
    do {
        --n;
    } while (n >= 0 && name[n] != '\\');
    u64 id = 0;
    s32 shift = 0;
    for (const char* p = name + n + 1; *p && *p != '.'; ++p, shift += 8) {
        s8 c = static_cast<s8>(*p);
        if (c >= 'A' && c <= 'Z') c = static_cast<s8>(c + 32);
        id |= static_cast<u64>(static_cast<s64>(c)) << shift;
    }
    return id;
}

const char* id2name(u64 id) {
    char* buf = &G<char>(0x804A4228);
    int n = 0;
    while (id && n < 15) {
        char c = static_cast<char>(id);
        if (c >= 'a' && c <= 'z') c = static_cast<char>(c - 32);
        buf[n++] = c;
        id >>= 8;
    }
    buf[n] = 0;
    return buf;
}
