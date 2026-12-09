// Port: enemy information in battles (settings.ini battle_info, HostConfig::battleInfo; off by default and
// in automated runs unless --battle-info). battle_cockpit (btl_cockpit_manual.cpp) calls battle_info_draw
// once a frame after its own parts; with the option off it returns before it reads anything, so the game
// draws exactly as without it.
//
// What it shows, per enemy unit that is present and alive (units 3..6 of the battle work, 43896 bytes
// each: +0 bit 0 present, +2 enemy id, +336 life energy, +344 its maximum): the enemy's name from the
// game's namenemy dictionary in the game language, a life energy bar and the value. The values are the
// unit's own, so the difficulty (difficulty_enemy_setup scaled both when the enemy was set up) and the
// cheats (one-hit kills, --test-win) are in them, and the damage numbers the game shows (after the damage
// cheat) are what the bar loses. Like the party status panel (disp_data) the value moves towards the unit's
// life energy by 1/30 of the difference a frame. battle_info=full adds the enemy table's elements (fire,
// water, thunder: the factor of b_get_atr_d_atr when it is not 100 %) and the status effects it is immune
// to (virus ... DOA at 10), with the game's own words (namcap), but only for enemy types the enemy lexicon
// counts as defeated at least once (lexicon::defeated); the others show "???", so nothing is given away
// that the player has not fought yet.
//
// Where: the top left of the 4:3 picture (x 16..at most 192 from y 58), below the band of the enemy's action name
// (y 20..50) and left of the command navigator (x 233.. at y 28..87), tagged for the left screen edge like
// the party status panel (hud_edge: widescreen_hud=edges and 16:9 move it out with that panel, center keeps
// it in the 4:3 centre), ending above the party status panel (y 336; with full, entries give up their
// lines from the last one up until the panel fits). Kept small: one 22 px row per enemy (name and value in
// the 12 px font on one line, a thin 84 px bar below), full's lines in the same font; all entries share
// one width, only as wide as the widest name with its value (or a line of full) needs. Shown only while the game shows its party status panel (cockpit flag 1 and the
// battle's HUD bit +614600 & 4), and not while a battle menu (b_menu_task and the Z menus: the item list
// and its help line cover the left side and the top), the analyzer, an Action Trigger, a Final Strike
// (its counters and timer use the top left: cockpit flag 8) or the results are on screen. Priorities 7..9:
// behind the game's HUD (3..6), the damage numbers (damage_mess_disp: 1..3) and the target marks, so a
// number that rises over the panel stays readable. Draw commands: at most about 9 per enemy, and none
// once the frame has used 480 of the 576 the game has (alloc_cmd reuses the last one after that).
#include "game/battle/battle.h"
#include "game/battle/battle_manual.h"

#include "common/log.h"
#include "game/engine.h"
#include "game/game.h"
#include "game/mdlware.h"
#include "game/memory.h"
#include "game/port_text.h"
#include "platform/discord_presence.h"
#include "platform/game_text.h"
#include "platform/host.h"
#include "platform/lexicon.h"

#include <algorithm>
#include <cstdint>
#include <map>
#include <string>
#include <vector>

namespace {

constexpr u32 kBattleWork = 0x805ABDF8u;
constexpr u32 kUnitSize = 43896u;
constexpr u32 kHudBits = 614600u;           // battle work: bit 2 the party status panel is drawn
constexpr u32 kTaskPool = 0x80481678u;      // gclib.cpp g_taskPool
constexpr u32 kTaskPoolEnd = kTaskPool + 256u * sizeof(task_st);
constexpr u32 kCmdCount = 0x805ABBD0u;      // gclib.cpp g_cmdCount
constexpr int kCmdBudget = 480;

constexpr s16 kX = 16, kY = 58, kW = 176;  // 640x448 picture, left edge
constexpr s16 kGap = 3;                     // between two entries
constexpr int kBottom = 336;                // the panel's end: the party status panel starts at y 345
constexpr s16 kFont = 12;                   // the size of every text of the panel
constexpr s16 kNameFontSmall = 10;          // a name that does not fit beside the value
constexpr s16 kHead = 22;                   // an entry's first row: name and value, the bar below
constexpr s16 kLine = 13;                   // one line of battle_info=full
constexpr s32 kRoom = kW - 8;               // the widest the inside gets (full's lines wrap at it)
constexpr s32 kBar = 84;                    // the life energy bar's length
constexpr s32 kNameGap = 8;                 // between the name and the value
constexpr s16 kPrioBack = 9, kPrioTrack = 8, kPrioFront = 7;
constexpr u32 kBackColor = 0x00081C80u;     // dark blue, translucent
constexpr u32 kTrackColor = 0x26324CFFu;  // the bar's empty part
constexpr u32 kGreen = 0x1FCB3AFFu, kYellow = 0xE5DA12FFu, kRed = 0xFF2B6CFFu;  // disp_data's Weapon Energy

// The game's own words for the elements and the status effects: entries of the namcap dictionary
// (common{E,F,G}.arc; 9 Fire, 10 Water, 11 Thunder, 12 DOA, 13 Berserk, 14 Blind, 15 Freeze, 16 Bind,
// 17 Virus), in the enemy table's order (fire, water, thunder; virus, bind, freeze, berserk, blind, DOA).
const int kElementCaption[3] = {9, 10, 11};
const int kStatusCaption[6] = {17, 16, 15, 13, 14, 12};

// The port's own words, one per game language (English, French, German).
struct Words {
    const char* text[3];
};
const Words kAbsorbs = {{"Absorbs", "Absorbe :", "Absorbiert"}};  // (before the element: "Absorbs Water")
const Words kNeutral = {{"All elements normal", "Éléments : dégâts normaux", "Alle Elemente normal"}};
const Words kImmune = {{"Immune:", "Insensible :", "Immun:"}};
const Words kImmuneAll = {{"Immune to status effects", "Insensible aux altérations", "Immun gegen Statuseffekte"}};
const Words kUnknown = {{"???", "???", "???"}};
// The game's words (namcap) as fallbacks while the dictionaries cannot be read.
const Words kElement[3] = {{{"Fire", "Feu", "Feuer"}}, {{"Water", "Eau", "Wasser"}}, {{"Thunder", "Foudre", "Donner"}}};
const Words kStatus[6] = {{{"Virus", "Virus", "Virus"}},  {{"Bind", "Attache", "Binden"}}, {{"Freeze", "Gel", "Frost"}},
                          {{"Berserk", "Furie", "Hass"}}, {{"Blind", "Cécité", "Blind"}},  {{"DOA", "Cp fatal", "DOA"}}};

const char* word(const Words& w, int lang) { return w.text[std::clamp(lang, 0, 2)]; }

std::string caption(int index, const Words& fallback, int lang) {
    const std::string n = discord_presence::game_name(discord_presence::NameList::kCaptions, index, lang);
    return n.empty() ? word(fallback, lang) : n;
}

s32 text_width(const std::string& utf8) {
    const std::vector<u16> c = game_text::encode(utf8);
    return codes_width(c.data(), static_cast<s32>(c.size()), kFont);
}

// The lines below the bar for enemy `id` in language `lang` (battle_info=full), wrapped to the panel.
std::vector<std::string> build_lines(int id, int lang) {
    std::vector<std::string> lines;
    const s32 room = kRoom;
    // (once: the words that are never wrapped fit the panel in every language)
    static bool checked = false;
    if (!checked) {
        checked = true;
        s32 widest = 0;
        for (int l = 0; l < 3; ++l) {
            std::vector<std::string> fixed = {word(kNeutral, l), word(kImmuneAll, l)};
            for (int k = 0; k < 3; ++k)
                fixed.push_back(std::string(word(kAbsorbs, l)) + " " + caption(kElementCaption[k], kElement[k], l));
            for (const std::string& f : fixed) {
                const s32 w = text_width(f);
                widest = std::max(widest, w);
                if (w > room) log_warn("battle info: \"%s\" is %d px, the panel has %d", f.c_str(), w, room);
            }
        }
        log_info("battle info: its fixed words up to %d px of %d", widest, room);
    }
    if (lexicon::defeated(id) <= 0) {
        lines.push_back(std::string("{c7}") + word(kUnknown, lang) + "{/c}");
        return lines;
    }
    lexicon::Resist r;
    if (!lexicon::resist(id, r)) {
        lines.push_back(std::string("{c7}") + word(kUnknown, lang) + "{/c}");
        return lines;
    }
    const auto flow = [&](const std::vector<std::string>& tokens, const char* sep) {
        std::string line;
        for (const std::string& t : tokens) {
            const std::string next = line.empty() ? t : line + sep + t;
            if (!line.empty() && text_width(next) > room) {
                lines.push_back(line);
                line = t;
            } else {
                line = next;
            }
        }
        if (!line.empty()) lines.push_back(line);
    };
    std::vector<std::string> el;
    for (int k = 0; k < 3; ++k) {
        const int pct = lexicon::element_percent(r.element[k]);
        if (pct == 100) continue;
        const std::string name = caption(kElementCaption[k], kElement[k], lang);
        if (pct < 0) el.push_back("{c5}" + std::string(word(kAbsorbs, lang)) + " " + name + "{/c}");
        else if (pct == 0) el.push_back("{c7}" + name + " 0%{/c}");
        else el.push_back((pct > 100 ? "{c2}" : "{c4}") + name + " " + std::to_string(pct) + "%{/c}");
    }
    if (el.empty()) el.push_back(word(kNeutral, lang));
    flow(el, "  ");
    std::vector<std::string> st;
    for (int k = 0; k < 6; ++k)
        if (r.status[k] >= 10) st.push_back(caption(kStatusCaption[k], kStatus[k], lang));
    if (st.size() == 6) {
        lines.push_back(std::string("{c7}") + word(kImmuneAll, lang) + "{/c}");
    } else if (!st.empty()) {
        std::vector<std::string> tokens;
        tokens.push_back(std::string("{c7}") + word(kImmune, lang) + "{/c} " + st[0]);
        for (size_t i = 1; i < st.size(); ++i) tokens.back() += ",", tokens.push_back(st[i]);
        flow(tokens, " ");
    }
    return lines;
}

const std::vector<std::string>& lines_of(int id, int lang) {
    static std::map<int, std::vector<std::string>> cache;  // (id * 3 + lang; the lexicon's count can change)
    static std::map<int, bool> known;
    const int key = id * 3 + lang;
    const bool k = lexicon::defeated(id) > 0;
    auto it = cache.find(key);
    if (it == cache.end() || known[key] != k) {
        known[key] = k;
        it = cache.insert_or_assign(key, build_lines(id, lang)).first;
    }
    return it->second;
}

struct Slot {
    int id = -1, lang = -1;
    s32 shown = 0;
    u32 frame = 0;  // host frame of the last draw
    PortLine name, value;
    PortLine line[4];
    s32 max = -1;       // the maximum valueWidth was measured for
    s32 valueWidth = 0;  // width of the maximum (the value never gets wider, so the panel does not jump)
    s16 nameSize = kFont;
};
Slot g_slots[4];

bool hidden_by_tasks() {
    static const TaskFunc kTasks[] = {b_menu_task,     b_menu_z_sub_tank_task, b_menu_z_item_task, b_menu_z_hyper_task,
                                      b_analyzer_task, b_z_analyzer_task,      battle_result,      pl00_act_trg,
                                      pl01_act_trg,    pl02_act_trg,           pl03_act_trg,       pl04_act_trg,
                                      pl05_act_trg,    pl06_act_trg,           pl07_act_trg,       pl08_act_trg,
                                      pl09_act_trg,    b_final_strike};
    const auto in_pool = [](const task_st* t) {
        const std::uintptr_t a = reinterpret_cast<std::uintptr_t>(t);
        return a >= kTaskPool && a < kTaskPoolEnd;
    };
    const task_st* const end = reinterpret_cast<const task_st*>(static_cast<std::uintptr_t>(0xFFFFFFFFu));
    const task_st* t = G<task_st>(kTaskPool).next;
    for (int n = 0; n < 256 && in_pool(t) && t->next != end; ++n, t = t->next)
        for (TaskFunc f : kTasks)
            if (t->func == f) return true;
    return false;
}

}  // namespace

void battle_info_draw(u32 cockpitFlags) {
    const int mode = host_config().battleInfo;
    if (mode <= 0) return;
    const u32 work = static_cast<u32>(G<s32>(kBattleWork));
    if (!work || !(cockpitFlags & 1) || (cockpitFlags & 8) || !(mem<u32>(work + kHudBits) & 4)) return;
    if (mem<u16>(kCmdCount) >= kCmdBudget || hidden_by_tasks()) return;

    const int lang = port_language();
    const u32 now = host_frame_count();
    // the enemies shown and, with full, their lines: as many as fit above the party status panel (from
    // the last entry up, an entry gives up all its lines until the panel ends at kBottom; four entries
    // without lines end at y 155)
    struct Shown {
        int slot, id, lines;
    };
    Shown list[4];
    int count = 0, bottom = kY - kGap;
    const auto height = [](int lines) { return kHead + (lines ? kLine * lines + 1 : 0); };
    for (int i = 0; i < 4; ++i) {
        const u32 u = work + kUnitSize * static_cast<u32>(3 + i);
        const int id = mem<s16>(u + 2);
        if (!(mem<u16>(u) & 1) || mem<s32>(u + 336) <= 0 || mem<s32>(u + 344) <= 0 || id < 0) continue;
        const int lines = mode >= 2 ? std::min<int>(static_cast<int>(lines_of(id, lang).size()), 4) : 0;
        list[count++] = {i, id, lines};
        bottom += kGap + height(lines);
    }
    for (int k = count - 1; k >= 0 && bottom > kBottom; --k) {
        bottom -= height(list[k].lines) - kHead;
        list[k].lines = 0;
    }

    // the slots: names, values and lines of this frame
    for (int k = 0; k < count; ++k) {
        const int i = list[k].slot, id = list[k].id;
        const u32 u = work + kUnitSize * static_cast<u32>(3 + i);
        const s32 life = mem<s32>(u + 336), max = mem<s32>(u + 344);
        Slot& s = g_slots[i];
        // a new enemy in the slot (or the first frame after a while): the value starts where it is
        if (s.id != id || s.lang != lang || now - s.frame > 120 || s.shown > max) {
            if (s.id != id || s.lang != lang) {
                std::string n = discord_presence::game_name(discord_presence::NameList::kEnemies, id, lang);
                if (n.empty()) n = discord_presence::game_name(discord_presence::NameList::kEnemies, id, 0);
                s.name.set(n.empty() ? "???" : n);
            }
            s.id = id;
            s.lang = lang;
            s.shown = life;
        }
        s.frame = now;
        if (s.shown != life) {  // (disp_data's step: 1/30 of the difference, at least 1)
            s32 step = (life - s.shown) / 30;
            if (!step) step = life > s.shown ? 1 : -1;
            s.shown += step;
        }
        s.value.set(std::to_string(s.shown));
        if (s.max != max) {
            s.max = max;
            s.valueWidth = text_width(std::to_string(max));
        }
        const int lines = list[k].lines;
        if (lines) {
            const std::vector<std::string>& l = lines_of(id, lang);
            for (int j = 0; j < lines; ++j) s.line[j].set(l[static_cast<size_t>(j)]);
        }
    }

    // one width for all entries, as narrow as they allow: the widest name with its value beside it (a
    // name too long for the room beside the value takes the smaller size), the bar, full's lines
    s32 inner = kBar;
    for (int k = 0; k < count; ++k) {
        Slot& s = g_slots[list[k].slot];
        const s32 beside = kRoom - kNameGap - s.valueWidth;
        s.nameSize = codes_width(s.name.codes, s.name.count, kFont) <= beside ? kFont : kNameFontSmall;
        inner = std::max(inner, codes_width(s.name.codes, s.name.count, s.nameSize) + kNameGap + s.valueWidth);
        for (int j = 0; j < list[k].lines; ++j) inner = std::max(inner, codes_width(s.line[j].codes, s.line[j].count, kFont));
    }
    const s16 w = static_cast<s16>(std::min<s32>(inner, kRoom) + 8);

    const s32 edge = hud_edge(kHudLeft);
    s16 y = kY;
    for (int k = 0; k < count; ++k) {
        if (mem<u16>(kCmdCount) >= kCmdBudget) break;
        const Slot& s = g_slots[list[k].slot];
        const s32 max = s.max;
        const int lines = list[k].lines;
        const s16 h = static_cast<s16>(height(lines));
        disp_panel(kX, y, kX + w, y + h, kBackColor, 18, kPrioBack);
        // the name left, the value right on the same row, the short bar below the name
        disp_port_line(kX + 4, y + 2, s.name, 0, kPrioFront, s.nameSize);
        const s16 textColor = s.shown * 4 <= max ? 2 : s.shown * 2 <= max ? 1 : 0;
        disp_port_line(kX + w - 4, y + 2, s.value, textColor, kPrioFront, kFont, TextAlign::kRight);
        disp_panel(kX + 3, y + 15, kX + 5 + kBar, y + 20, kTrackColor, 18, kPrioTrack);
        const s32 fill = static_cast<s32>(static_cast<s64>(kBar) * std::clamp(s.shown, 0, max) / max);
        const u32 color = s.shown * 4 <= max ? kRed : s.shown * 2 <= max ? kYellow : kGreen;
        if (fill > 0) disp_panel(kX + 4, y + 16, static_cast<s16>(kX + 4 + fill), y + 19, color, 18, kPrioFront);
        for (int j = 0; j < lines; ++j)
            disp_port_line(kX + 4, static_cast<s16>(y + kHead + kLine * j), s.line[j], 0, kPrioFront, kFont);
        y = static_cast<s16>(y + h + kGap);
    }
    hud_edge(edge);
}
