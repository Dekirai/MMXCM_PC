// port: the Extras page "Checklist" (pause_ext_manual.cpp registers it): every treasure chest and
// hidden item of the game, per area, as far as the player has opened them.
//
// The pickups are the game's own, read from main.dol in memory when the page is first shown (nothing
// of them is part of the port):
// - the area table at 0x802BDD08 (field.h area_info, 32 areas per stage), part type 2: 20-byte boxes
//   {s32 kind, f32 x, f32 z, s32 item, s16 flag} that make_itembox builds when the area is entered
//   (gamemain.cpp make_part). Kinds 0, 1, 2 and 4 are chests (itembox), kind 3 a hidden item that
//   only the GBA Treasure Radar shows (gba_itembox), -1 an empty slot. A pickup counts as opened
//   when its flag is set (itembox / gba_itembox: flag_on(+16) when the item is taken; make_itembox
//   builds an opened chest for a set flag and no hidden item at all).
// - the four box tables script 123 (script02_080, the floor triggers of stage 2 areas 1 and 2)
//   builds in the Special Sealed Area (0x802DC214 without flag 749, 0x802DC2DC with it, 10 each)
//   and in Shaft 999F (0x802DC3A4 with flag 747, 15; 0x802DBE2C without it, 4): those areas' own
//   lists are empty. While flag 747 is set the area banner names every area of stage 2 as area 1,
//   so the 15 boxes of the flag-747 Shaft count for the Special Sealed Area.
// Not counted: the boxes script04 writes into its table 0x802FA540 (the Rare Item Storage Room's
// rewards, one flag for several boxes, built from g_areaTimer) and items handed over in events.
//
// The item of a box is read when it is shown (the randomizer, platform/randomizer.cpp, changes the
// table in memory, so the page names what the box held in this game). Item codes: category << 16 |
// index; 0 namitem, 1 nambuki, 2 namforce, 3 namsubw, 4 namspitm, 5 Force Metal Energy and 6 zenny
// (index = amount; battle.cpp item_add), 7 namkey, 8 namomake. Names come from the dictionaries of
// the game language's common archive (platform/game_text.h, read from the disc files).
//
// What the player knows: an area counts as visited when the minimap marked a part of it (u16 bits
// per stage and area at 0x804A21D0 + 2 * (32 * stage + area), minimap_flag_on from field.cpp
// world(); saved with the game), one of its pickups is opened, or the player stands in it. The stages
// with no visited area share one "???" row at the end; an area not visited is "???" (no count, A does
// not open it); the Special Sealed Area is not listed before the game opens it (listed()); an unopened
// pickup is "???" (never its contents). Only the game-wide totals count everything. Nothing here
// writes game memory.
//
// Missables: none are marked. docs/ARCHITECTURE.md ("Checklist") lists what was checked: the world
// map returns to stages 1 and 3..9, the hub (stage 2) reaches all its box areas through portals
// whose lock flags are never cleared, the stage scripts 1, 3..9 have no chapter checks, and the
// lock flags turned off again are set again by the next chapter or by the same stage's mechanics;
// one open point (Shaft 999F's stoppers on flag 368 after chapter 2) is not proven either way.
#include "game/menu/menu.h"
#include "game/menu/menu_manual.h"

#include "common/dol.h"
#include "common/log.h"
#include "game/field.h"
#include "game/game.h"
#include "game/gimmick.h"
#include "game/mdlware.h"
#include "game/memory.h"
#include "game/port_text.h"
#include "platform/game_text.h"
#include "platform/host.h"

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <set>
#include <string>
#include <vector>

namespace {

constexpr u32 kAreaTable = 0x802BDD08u;  // u32 area info per (32 * stage + area)
constexpr u32 kNameTable = 0x802EF474u;  // {s16 namstage, s16 nammap} per area, 128 bytes per stage
constexpr u32 kVisited = 0x804A21D0u;    // minimap parts seen: u16 per (32 * stage + area)
constexpr int kStages = 10;              // stages 1..10, the story's order (0 and 11 hold no pickups)

struct Pickup {
    s16 stage, area;
    s16 flag;
    bool hidden;  // kind 3: found with the GBA Treasure Radar
    u32 box;      // the box's 20 bytes (the item at +12)
};
struct AreaRow {
    s16 stage, area;
    int first, count;  // its pickups in g_pickups
};

std::vector<Pickup> g_pickups;
std::vector<AreaRow> g_areas;
bool g_built = false;

bool readable(u32 addr, u32 size) { return dol::contains(addr) && dol::contains(addr + size - 1); }

void add_box(s16 stage, s16 area, u32 box) {
    const s32 kind = mem<s32>(box);
    if (kind == -1) return;
    g_pickups.push_back({stage, area, mem<s16>(box + 16), kind == 3, box});
}

void build() {
    g_built = true;
    for (s16 stage = 1; stage <= kStages; ++stage)
        for (s16 area = 0; area < 32; ++area) {
            const int first = static_cast<int>(g_pickups.size());
            const u32 info = mem<u32>(kAreaTable + 4u * static_cast<u32>(32 * stage + area));
            if (readable(info, 48)) {
                const u32 parts = mem<u32>(info + 40);
                const s16 count = mem<s16>(info + 44);
                for (s16 p = 0; p < count && p < 64 && readable(parts + 12u * static_cast<u32>(p), 12); ++p) {
                    const u32 part = parts + 12u * static_cast<u32>(p);
                    if (mem<s32>(part) != 2) continue;
                    const u32 list = mem<u32>(part + 4);
                    const s16 n = mem<s16>(part + 8);
                    for (s16 k = 0; k < n && k < 64 && readable(list + 20u * static_cast<u32>(k), 20); ++k)
                        add_box(stage, area, list + 20u * static_cast<u32>(k));
                }
            }
            // script 123's tables (script02_080 case '{'); the 15 boxes of Shaft 999F with flag 747 count
            // for the Special Sealed Area, as the area banner names every area of the stage after area 1
            // while that flag is set (disp_stage_name)
            struct Table {
                s16 area;
                u32 addr;
                int count;
            };
            static constexpr Table kScript[] = {
                {1, 0x802DC214u, 10}, {1, 0x802DC2DCu, 10}, {1, 0x802DC3A4u, 15}, {2, 0x802DBE2Cu, 4}};
            if (stage == 2)
                for (const Table& t : kScript)
                    if (t.area == area && readable(t.addr, 20u * static_cast<u32>(t.count)))
                        for (int k = 0; k < t.count; ++k) add_box(stage, area, t.addr + 20u * static_cast<u32>(k));
            const int count = static_cast<int>(g_pickups.size()) - first;
            if (count) g_areas.push_back({stage, area, first, count});
        }
    log_info("checklist: %zu pickups in %zu areas", g_pickups.size(), g_areas.size());
}

bool opened(const Pickup& p) { return p.flag >= 0 && check_flag(p.flag) != 0; }

bool visited(const AreaRow& a) {
    if (g_stage == a.stage && g_area == a.area) return true;
    if (mem<u16>(kVisited + 2u * static_cast<u32>(32 * a.stage + a.area))) return true;
    for (int i = 0; i < a.count; ++i)
        if (opened(g_pickups[static_cast<size_t>(a.first + i)])) return true;
    return false;
}

// Whether the list names the area at all (as "???" before it is visited). Not the Special Sealed Area
// (stage 2 area 1) before the game opens it: its portal's lock 1912 is set by script02_200 only after
// the game was cleared (flag 1926, gamemain.cpp), and flag 747 is its way through Shaft 999F.
bool listed(const AreaRow& a) {
    if (a.stage != 2 || a.area != 1) return true;
    return check_flag(1926) || check_flag(1912) || check_flag(747) || visited(a);
}

// ----------------------------------------------------------------- names

const char* pick(const char* e, const char* f, const char* g) {
    const int l = port_language();
    return l == 1 ? f : l == 2 ? g : e;
}

std::string stage_name(int stage, int lang) { return game_text::entry(lang, "namstage", stage); }

// The area as its banner names it (minimap.cpp disp_stage_name), the stage's name when the map has
// none.
std::string area_name(int stage, int area, int lang) {
    if (area >= 1 && area <= 32) {
        const u32 e = kNameTable + 128u * static_cast<u32>(stage) + 4u * static_cast<u32>(area - 1);
        const s16 mp = mem<s16>(e + 2);
        const std::string m = mp >= 0 ? game_text::entry(lang, "nammap", mp) : std::string();
        if (!m.empty()) return m;
        const s16 st = mem<s16>(e);
        if (st >= 0) return game_text::entry(lang, "namstage", st);
    }
    return stage_name(stage, lang);
}

// The item's name and the amount shown beside it.
void item_text(s32 item, int lang, std::string& name, int& amount) {
    const int cat = (item >> 16) & 0xF, index = item & 0xFFFF;
    amount = 1;
    static const char* const kDics[9] = {"namitem", "nambuki", "namforce", "namsubw", "namspitm",
                                         nullptr,   nullptr,   "namkey",   "namomake"};
    if (cat == 5 || cat == 6) {
        amount = index;
        // (the Force Metal Generator's own abbreviation of Force Metal Energy)
        name = cat == 6 ? "Zenny" : lang == 1 ? "EMF" : lang == 2 ? "KME" : "FME";
        return;
    }
    name = cat < 9 && kDics[cat] ? game_text::entry(lang, kDics[cat], index) : std::string();
    if (name.empty()) {
        char b[24];
        std::snprintf(b, sizeof(b), "%05X", static_cast<unsigned>(item));
        name = b;
    }
}

// ----------------------------------------------------------------- the page

const PortText kTitle{{"Checklist", "Inventaire du butin", "Fundliste"}, 500};
const PortText kUnknown{{"???", "???", "???"}};
const PortText kRadar{{"Radar", "Radar", "Radar"}};
const PortText kHintOpen{{"{A}: Contents", "{A} : Contenu", "{A}: Inhalt"}};

constexpr s16 kBarX = 23, kBarY = 65, kBarStep = 37, kTextDy = 6;  // as the other pages (opt_w00 bars)
constexpr s16 kNameX = 40, kAreaX = 64, kValueX = 600, kRadarX = 470;
constexpr s16 kNoteY = 380, kHintRight = 512;
constexpr int kRows = 8;

struct Row {
    int stage;  // 1..10; 0: the one row for every place not visited yet
    int area;   // index into g_areas, -1 for the stage's own row
};
std::vector<Row> g_rows;
int g_cursor = 0, g_top = 0;  // the list (kept like the page)
int g_detail = -1;            // the area shown (index into g_areas), -1: the list
int g_detailTop = 0;

PortLine g_name[kRows], g_value[kRows], g_hint, g_total;

s16 bar_y(int row) { return static_cast<s16>(kBarY + kBarStep * row); }
void draw_bar(int row, s16 dx) {
    disp_sprite(static_cast<s16>(kBarX + dx), bar_y(row), 622, 0xFFFFFFFF, 18, 5, nullptr);
}
// The game's choice box (patterns 631..633), as the Options page's cursor.
void draw_box(s16 x, s16 y, int middles, u32 color) {
    disp_sprite(x, y, 631, color, 18, 4, nullptr);
    for (int i = 0; i < middles; ++i) disp_sprite(static_cast<s16>(x + 2 + 24 * i), y, 632, color, 18, 4, nullptr);
    disp_sprite(static_cast<s16>(x + 2 + 24 * middles), y, 633, color, 18, 4, nullptr);
}

// A name in the 24 pixel font, or in the 16 pixel one when it is wider than its room.
void draw_fitted(s16 x, int row, PortLine& line, const std::string& text, s32 room, s16 color) {
    line.set(text);
    const bool small = codes_width(line.codes, line.count, 24) > room;
    disp_port_line(x, static_cast<s16>(bar_y(row) + kTextDy + (small ? 4 : 0)), line, color, 4, small ? 16 : 24);
    static std::set<std::string> logged;
    if (small && codes_width(line.codes, line.count, 16) > room && logged.insert(text).second)
        log_warn("checklist: \"%s\" is wider than its %d pixels even in the small font", text.c_str(), room);
}

void draw_value(int row, PortLine& line, const std::string& text, s16 color, s16 dx) {
    line.set(text);
    disp_port_line(static_cast<s16>(kValueX + dx), static_cast<s16>(bar_y(row) + kTextDy), line, color, 4, 24,
                   TextAlign::kRight);
}

std::string of(int a, int b) { return std::to_string(a) + "/" + std::to_string(b); }

int area_opened(const AreaRow& a) {
    int n = 0;
    for (int i = 0; i < a.count; ++i) n += opened(g_pickups[static_cast<size_t>(a.first + i)]);
    return n;
}

// The rows: per stage with a visited area its own row, then its listed areas; then one "???" row for
// all the places not visited yet (so the list tells neither how many there are nor what they hold).
void build_rows(std::vector<bool>& seen) {
    g_rows.clear();
    seen.assign(g_areas.size(), false);
    bool unknown = false;
    for (int stage = 1; stage <= kStages; ++stage) {
        bool any = false;
        for (size_t i = 0; i < g_areas.size(); ++i)
            if (g_areas[i].stage == stage) {
                seen[i] = visited(g_areas[i]);
                any = any || seen[i];
            }
        if (!any) {
            unknown = true;
            continue;
        }
        g_rows.push_back({stage, -1});
        for (size_t i = 0; i < g_areas.size(); ++i)
            if (g_areas[i].stage == stage && listed(g_areas[i])) g_rows.push_back({stage, static_cast<int>(i)});
    }
    if (unknown) g_rows.push_back({0, -1});
}

// The area row under the cursor, when it may be opened with A (a visited one).
int cursor_area(const std::vector<bool>& seen) {
    if (g_rows.empty()) return -1;
    const int area = g_rows[static_cast<size_t>(g_cursor)].area;
    return area >= 0 && seen[static_cast<size_t>(area)] ? area : -1;
}

void place_cursor(int index) {
    if (g_rows.empty()) return;
    g_cursor = std::clamp(index, 0, static_cast<int>(g_rows.size()) - 1);
    if (g_cursor < g_top) g_top = g_cursor;
    if (g_cursor >= g_top + kRows) g_top = g_cursor - kRows + 1;
    g_top = std::clamp(g_top, 0, std::max(0, static_cast<int>(g_rows.size()) - kRows));
}

void totals_line() {
    int chests = 0, chestsOpen = 0, hidden = 0, hiddenOpen = 0;
    for (const Pickup& p : g_pickups) {
        (p.hidden ? hidden : chests) += 1;
        if (opened(p)) (p.hidden ? hiddenOpen : chestsOpen) += 1;
    }
    char line[96];
    std::snprintf(line, sizeof(line), pick("Chests: %d/%d   Hidden items: %d/%d", "Coffres : %d/%d   Objets cachés : %d/%d",
                                           "Truhen: %d/%d   Versteckte Objekte: %d/%d"),
                  chestsOpen, chests, hiddenOpen, hidden);
    g_total.set(line);
    disp_port_line(24, kNoteY, g_total);
}

void list_draw(u8* w, s16 dx) {
    std::vector<bool> seen;
    build_rows(seen);
    place_cursor(g_cursor);
    const int lang = port_language();
    const u32 pulse = static_cast<u32>(static_cast<s32>(at<s16>(w, 36))) | 0xFF000000u;
    for (int r = 0; r < kRows; ++r) draw_bar(r, dx);
    for (int r = 0; r < kRows && g_top + r < static_cast<int>(g_rows.size()); ++r) {
        const int index = g_top + r;
        const Row& row = g_rows[static_cast<size_t>(index)];
        if (index == g_cursor) draw_box(static_cast<s16>(28 + dx), static_cast<s16>(bar_y(r) + 4), 24, pulse);
        if (row.stage == 0) {  // the places not visited yet: no name, no count
            disp_port_text(static_cast<s16>(kNameX + dx), static_cast<s16>(bar_y(r) + kTextDy), kUnknown, 7);
            continue;
        }
        int got = 0, total = 0;
        if (row.area < 0) {
            for (size_t i = 0; i < g_areas.size(); ++i)
                if (g_areas[i].stage == row.stage && listed(g_areas[i])) {
                    got += area_opened(g_areas[i]);
                    total += g_areas[i].count;
                }
            const s16 color = got == total ? 5 : 1;
            const std::string value = of(got, total);
            g_value[r].set(value);
            const s32 room = kValueX - kNameX - codes_width(g_value[r].codes, g_value[r].count, 24) - 16;
            draw_fitted(static_cast<s16>(kNameX + dx), r, g_name[r], stage_name(row.stage, lang), room, color);
            draw_value(r, g_value[r], value, color, dx);
            continue;
        }
        const AreaRow& a = g_areas[static_cast<size_t>(row.area)];
        if (!seen[static_cast<size_t>(row.area)]) {  // an area not visited yet: no name, no count
            disp_port_text(static_cast<s16>(kAreaX + dx), static_cast<s16>(bar_y(r) + kTextDy), kUnknown, 7);
            continue;
        }
        got = area_opened(a);
        const s16 color = got == a.count ? 5 : 0;
        const std::string value = of(got, a.count);
        g_value[r].set(value);
        const s32 room = kValueX - kAreaX - codes_width(g_value[r].codes, g_value[r].count, 24) - 16;
        draw_fitted(static_cast<s16>(kAreaX + dx), r, g_name[r], area_name(a.stage, a.area, lang), room, color);
        draw_value(r, g_value[r], value, color, dx);
    }
    if (cursor_area(seen) >= 0) disp_port_text(kHintRight, 20, kHintOpen, 0, 4, 24, TextAlign::kRight);
}

void detail_draw(s16 dx) {
    const AreaRow& a = g_areas[static_cast<size_t>(g_detail)];
    const int lang = port_language();
    const bool known = visited(a);
    for (int r = 0; r < kRows; ++r) draw_bar(r, dx);
    const int got = area_opened(a);
    const std::string head = of(got, a.count);
    g_value[0].set(head);
    draw_fitted(static_cast<s16>(kNameX + dx), 0, g_name[0], known ? area_name(a.stage, a.area, lang) : "???",
                kValueX - kNameX - codes_width(g_value[0].codes, g_value[0].count, 24) - 16, got == a.count ? 5 : 4);
    draw_value(0, g_value[0], head, got == a.count ? 5 : 4, dx);
    g_detailTop = std::clamp(g_detailTop, 0, std::max(0, a.count - (kRows - 1)));
    for (int r = 1; r < kRows && g_detailTop + r - 1 < a.count; ++r) {
        const Pickup& p = g_pickups[static_cast<size_t>(a.first + g_detailTop + r - 1)];
        const s16 ty = static_cast<s16>(bar_y(r) + kTextDy);
        if (p.hidden) disp_port_text(static_cast<s16>(kRadarX + dx), ty, kRadar, 7);
        if (!opened(p)) {
            disp_port_text(static_cast<s16>(kNameX + dx), ty, kUnknown, 7);
            continue;
        }
        std::string name;
        int amount = 1;
        item_text(mem<s32>(p.box + 12), lang, name, amount);
        draw_fitted(static_cast<s16>(kNameX + dx), r, g_name[r], name, (p.hidden ? kRadarX : kValueX - 60) - kNameX - 16, 0);
        draw_value(r, g_value[r], std::to_string(amount), 0, dx);
    }
    if (a.count > kRows - 1) {
        char line[32];
        std::snprintf(line, sizeof(line), "%d-%d/%d", g_detailTop + 1, std::min(a.count, g_detailTop + kRows - 1), a.count);
        g_hint.set(line);
        disp_port_line(kHintRight, 20, g_hint, 0, 4, 24, TextAlign::kRight);
    }
}

}  // namespace

const PortText& checklist_title() { return kTitle; }

void checklist_draw(u8* w, s16 dx) {
    if (!g_built) build();
    if (g_detail >= 0 && g_detail < static_cast<int>(g_areas.size())) detail_draw(dx);
    else list_draw(w, dx);
    totals_line();
}

void checklist_input(u8* w) {
    if (!g_built) build();
    const u16 rep = g_pad[0].repeat;
    if (g_detail >= 0) {
        const int count = g_areas[static_cast<size_t>(g_detail)].count;
        const int last = std::max(0, count - (kRows - 1));
        const int next = std::clamp(g_detailTop + ((rep & BTN_UP) ? -1 : (rep & BTN_DOWN) ? 1 : 0), 0, last);
        if (next != g_detailTop) {
            g_detailTop = next;
            at<u16>(w, 40) = 0;  // cursor sound
        }
        return;
    }
    std::vector<bool> seen;
    build_rows(seen);
    const int n = static_cast<int>(g_rows.size());
    if (!n) return;
    place_cursor(g_cursor);
    if (g_pad[0].trig & BTN_A) {
        // (only a visited area: one not visited yet shows nothing of it, not even its count)
        if (const int area = cursor_area(seen); area >= 0) {
            g_detail = area;
            g_detailTop = 0;
            at<u16>(w, 40) = 1;  // decide sound
        }
    } else if (rep & (BTN_UP | BTN_DOWN)) {
        place_cursor((g_cursor + ((rep & BTN_UP) ? n - 1 : 1)) % n);  // (wraps, as the game's lists)
        at<u16>(w, 40) = 0;
    } else if (rep & (BTN_LEFT | BTN_RIGHT)) {
        // to the nearest stage row before / after the cursor, shown at the top of the list
        const int step = (rep & BTN_RIGHT) ? 1 : -1;
        int target = g_cursor;
        for (int i = g_cursor + step; i >= 0 && i < n; i += step)
            if (g_rows[static_cast<size_t>(i)].area < 0) {
                target = i;
                break;
            }
        if (target != g_cursor) {
            g_top = target;
            place_cursor(target);
            at<u16>(w, 40) = 0;
        }
    }
}

bool checklist_back(u8* w) {
    if (g_detail < 0) return false;
    g_detail = -1;
    at<u16>(w, 40) = 2;  // cancel sound
    return true;
}

void checklist_leave() { g_detail = -1; }

namespace {

// The pickups the game built in the area it shows (the itembox tasks, flag +150, and the gba_itembox
// tasks of hidden items not found yet, flag +108; told by their function, gimmick.cpp), for
// --checklist-log's check of the table against the game.
std::vector<int> live_chests() {
    std::vector<int> flags;
    constexpr u32 kTaskPool = 0x80481678u;  // gclib.cpp g_taskPool: [0] list head (as achievements.cpp walks it)
    constexpr u32 kTaskPoolEnd = kTaskPool + 256u * sizeof(task_st);
    const auto in_pool = [](const task_st* t) {
        const std::uintptr_t a = reinterpret_cast<std::uintptr_t>(t);
        return a >= kTaskPool && a < kTaskPoolEnd;
    };
    const task_st* const end = reinterpret_cast<const task_st*>(static_cast<std::uintptr_t>(0xFFFFFFFFu));
    task_st* t = G<task_st>(kTaskPool).next;
    for (int count = 0; count < 256 && in_pool(t) && t->next != end; ++count, t = t->next) {
        // (the box's flag; the Rare Item Storage Room's rewards on flag 1382 are not counted, as on the page)
        const s16 flag = itembox_task(t) ? t->at<s16>(150) : gba_itembox_task(t) ? t->at<s16>(108) : -1;
        if (flag >= 1400 && flag < 2000) flags.push_back(flag);
    }
    std::sort(flags.begin(), flags.end());
    return flags;
}

std::string flag_list(const std::vector<int>& flags) {
    std::string s;
    for (int f : flags) s += " " + std::to_string(f);
    return s.empty() ? " -" : s;
}

}  // namespace

// --checklist-log: every pickup with its state, once, at the first free field frame; then for every
// area entered the chests the game built there against the table's.
void checklist_field_frame() {
    static bool done = false;
    static int lastStage = -1, lastArea = -1;
    if (!host_config().checklistLog) return;
    if (g_pauseCount != 0 || (g_plMode != 0 && g_plMode != 1) || check_fade()) return;
    if (!g_built) build();
    if (done && (g_stage != lastStage || g_area != lastArea)) {
        lastStage = g_stage;
        lastArea = g_area;
        std::vector<int> table;
        for (const AreaRow& a : g_areas)
            if (a.stage == g_stage && a.area == g_area)
                for (int i = 0; i < a.count; ++i) {
                    const Pickup& p = g_pickups[static_cast<size_t>(a.first + i)];
                    if (!p.hidden || !opened(p)) table.push_back(p.flag);  // (a found hidden item is not built)
                }
        std::sort(table.begin(), table.end());
        const std::vector<int> live = live_chests();
        // (the Special Sealed Area / Shaft 999F build only one of their tables at a time)
        const bool subset = std::includes(table.begin(), table.end(), live.begin(), live.end());
        log_info("checklist: live pickups in stage %d area %d:%s | table:%s -> %s", static_cast<int>(g_stage),
                 static_cast<int>(g_area), flag_list(live).c_str(), flag_list(table).c_str(),
                 live == table ? "match" : subset ? "subset" : "MISMATCH");
    }
    if (done) return;
    done = true;
    int chests = 0, chestsOpen = 0, hidden = 0, hiddenOpen = 0;
    for (const AreaRow& a : g_areas) {
        log_info("checklist: stage %d area %d \"%s - %s\" visited %d (minimap %04X): %d/%d", a.stage, a.area,
                 stage_name(a.stage, 0).c_str(), area_name(a.stage, a.area, 0).c_str(), visited(a) ? 1 : 0,
                 static_cast<unsigned>(mem<u16>(kVisited + 2u * static_cast<u32>(32 * a.stage + a.area))), area_opened(a), a.count);
        for (int i = 0; i < a.count; ++i) {
            const Pickup& p = g_pickups[static_cast<size_t>(a.first + i)];
            const s32 item = mem<s32>(p.box + 12);
            std::string name;
            int amount = 1;
            item_text(item, 0, name, amount);
            log_info("checklist:   %s flag %d item %05X %s x%d%s", p.hidden ? "hidden" : "chest ", p.flag,
                     static_cast<unsigned>(item), name.c_str(), amount, opened(p) ? " (opened)" : "");
            (p.hidden ? hidden : chests) += 1;
            if (opened(p)) (p.hidden ? hiddenOpen : chestsOpen) += 1;
        }
    }
    std::string seen;
    for (int stage = 1; stage <= kStages; ++stage)
        for (int area = 0; area < 32; ++area)
            if (const u16 bits = mem<u16>(kVisited + 2u * static_cast<u32>(32 * stage + area))) {
                char b[24];
                std::snprintf(b, sizeof(b), " %d.%d=%04X", stage, area, static_cast<unsigned>(bits));
                seen += b;
            }
    log_info("checklist: minimap parts seen:%s", seen.c_str());
    log_info("checklist: chests %d/%d, hidden items %d/%d, chapter %d, stage %d area %d", chestsOpen, chests, hiddenOpen,
             hidden, static_cast<int>(g_scenario), static_cast<int>(g_stage), static_cast<int>(g_area));
}
