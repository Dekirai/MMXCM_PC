// Port: enemy information in battles (settings.ini battle_info, HostConfig::battleInfo; off by default and
// in automated runs unless --battle-info). battle_cockpit (btl_cockpit_manual.cpp) calls battle_info_draw
// once a frame after its own parts; with the option off it returns before it reads anything, so the game
// draws exactly as without it.
//
// Which enemies (battle_info_enemies): target, only the one the order bar marks while a party member's
// command is chosen (battle work +1921552, which the game sets to -1 once the command plays; the last one
// stays until the next, so the bar shows the damage, but not past 2 seconds without a draw: an Action
// Trigger, the results, the next battle); or all of them, each row at half the size (kLookAll).
//
// What it shows, per enemy unit that is present and alive (units 3..6 of the battle work, 43896 bytes
// each: +0 bit 0 present, +2 enemy id, +336 life energy, +344 its maximum, +72..+80 its position and
// +84..+92 the offset of its mark point): a small row on the floor right under the enemy's feet
// (b_get2d_adr of its position; the game's marks and its own gauge during a Final Strike, disp_fs, use the
// mark point on the body): a short life energy bar and the value beside it. The values are the unit's own, so the difficulty (difficulty_enemy_setup
// scaled both when the enemy was set up) and the cheats (one-hit kills, --test-win) are in them, and the
// damage numbers the game shows (after the damage cheat) are what the bar loses. Like the party status
// panel (disp_data) the value moves towards the unit's life energy by 1/30 of the difference a frame.
// battle_info=full adds one line below: the elements whose factor (b_get_atr_d_atr) is not 100 %, with
// the game's own words (namcap), nothing when all are normal, but only for enemy types the enemy lexicon
// counts as defeated at least once (lexicon::defeated); the others show "???", so nothing is given away
// that the player has not fought yet.
//
// Where: under each enemy on the 3D picture (untagged, like the game's marks over the fighters), kept
// between y 54 (below the band of the enemy's action name) and 336 (above the party status panel), and
// moved down past a row already placed there (two enemies one behind the other). Shown only while the
// game shows its party status panel (cockpit flag 1 and the battle's HUD bit +614600 & 4), and not while a
// battle menu (b_menu_task and the Z menus), the analyzer, an Action Trigger, a Final Strike (cockpit
// flag 8) or the results are on screen. Priorities 7..9: behind the game's HUD (3..6), the damage numbers
// (damage_mess_disp: 1..3) and the target marks. Draw commands: at most 5 per enemy, and none once the
// frame has used 480 of the 576 the game has (alloc_cmd reuses the last one after that).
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

constexpr s32 kTop = 54;                    // below the band of the enemy's action name (y 20..50)
constexpr s32 kBottom = 336;                // above the party status panel (it starts at y 345)
constexpr s16 kFont = 12;                   // the text size of the target's row (the width check's)
constexpr s32 kRoom = 320;                  // the widest full's line gets at kFont (half the picture)
constexpr u32 kTargetMark = 1921552u;       // battle work: the order bar's target (3..6 an enemy, else -1)
constexpr u32 kHoldFrames = 120;            // the last target stays while the info was drawn this recently

// The row's measures: the target's (battle_info_enemies=target) and half of them for every enemy (all).
struct Look {
    s16 font;      // the value's and the line's text size
    s32 below;     // the row's top below the enemy's feet
    s32 row;       // the bar and the value
    s32 line;      // full's line below them
    s32 bar;       // the life energy bar's length
    s32 gap;       // between the bar and the value
    s32 trackTop, trackBottom, fillTop, fillBottom;  // the bar's empty part and its fill, from the row's top
    s32 padX, padY;                                  // the backdrop around the row
};
constexpr Look kLookTarget{12, 6, 12, 13, 48, 4, 4, 9, 5, 8, 2, 1};
constexpr Look kLookAll{6, 3, 6, 7, 24, 2, 2, 5, 3, 4, 1, 1};
constexpr s16 kPrioBack = 9, kPrioTrack = 8, kPrioFront = 7;
constexpr u32 kBackColor = 0x00081C80u;     // dark blue, translucent
constexpr u32 kTrackColor = 0x26324CFFu;  // the bar's empty part
constexpr u32 kGreen = 0x1FCB3AFFu, kYellow = 0xE5DA12FFu, kRed = 0xFF2B6CFFu;  // disp_data's Weapon Energy

// The game's own words for the elements: entries of the namcap dictionary (common{E,F,G}.arc; 9 Fire,
// 10 Water, 11 Thunder), in the enemy table's order.
const int kElementCaption[3] = {9, 10, 11};

// The port's own words, one per game language (English, French, German).
struct Words {
    const char* text[3];
};
const Words kAbsorbs = {{"Absorbs", "Absorbe :", "Absorbiert"}};  // (before the element: "Absorbs Water")
const Words kUnknown = {{"???", "???", "???"}};
// The game's words (namcap) as fallbacks while the dictionaries cannot be read.
const Words kElement[3] = {{{"Fire", "Feu", "Feuer"}}, {{"Water", "Eau", "Wasser"}}, {{"Thunder", "Foudre", "Donner"}}};

const char* word(const Words& w, int lang) { return w.text[std::clamp(lang, 0, 2)]; }

std::string caption(int index, const Words& fallback, int lang) {
    const std::string n = discord_presence::game_name(discord_presence::NameList::kCaptions, index, lang);
    return n.empty() ? word(fallback, lang) : n;
}

s32 text_width(const std::string& utf8, s16 font = kFont) {
    const std::vector<u16> c = game_text::encode(utf8);
    return codes_width(c.data(), static_cast<s32>(c.size()), font);
}

// The line below the bar for enemy `id` in language `lang` (battle_info=full): the elements whose factor
// is not 100 %, nothing when all are normal, "???" for an enemy type not defeated yet. (The status
// immunities are on the enemy lexicon's page; under every enemy they were too much.)
std::vector<std::string> build_lines(int id, int lang) {
    std::vector<std::string> lines;
    // (once: the longest line fits in every language)
    static bool checked = false;
    if (!checked) {
        checked = true;
        s32 widest = 0;
        for (int l = 0; l < 3; ++l) {
            std::string all;
            for (int k = 0; k < 3; ++k)
                all += (k ? "  " : "") + std::string(word(kAbsorbs, l)) + " " + caption(kElementCaption[k], kElement[k], l);
            widest = std::max(widest, text_width(all));
        }
        if (widest > kRoom) log_warn("battle info: the longest line is %d px, the room %d", widest, kRoom);
        log_info("battle info: its longest line %d px of %d", widest, kRoom);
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
    std::string line;
    for (int k = 0; k < 3; ++k) {
        const int pct = lexicon::element_percent(r.element[k]);
        if (pct == 100) continue;
        const std::string name = caption(kElementCaption[k], kElement[k], lang);
        std::string t;
        if (pct < 0) t = "{c5}" + std::string(word(kAbsorbs, lang)) + " " + name + "{/c}";
        else if (pct == 0) t = "{c7}" + name + " 0%{/c}";
        else t = (pct > 100 ? "{c2}" : "{c4}") + name + " " + std::to_string(pct) + "%{/c}";
        line += (line.empty() ? "" : "  ") + t;
    }
    if (!line.empty()) lines.push_back(line);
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
    int id = -1;
    s32 shown = 0;
    u32 frame = 0;  // host frame of the last draw
    PortLine value, line;
    s32 max = -1;        // the maximum valueWidth was measured for
    s16 font = 0;        // and the text size
    s32 valueWidth = 0;  // width of the maximum (the value never gets wider, so the row does not move)
};
Slot g_slots[4];
int g_target = -1;       // the enemy unit (3..6) aimed at last (battle_info_enemies=target)
u32 g_lastDraw = 0;      // host frame of the last draw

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
    const HostConfig& c = host_config();
    const int mode = c.battleInfo;
    if (mode <= 0) return;
    const u32 work = static_cast<u32>(G<s32>(kBattleWork));
    if (!work || !(cockpitFlags & 1) || (cockpitFlags & 8) || !(mem<u32>(work + kHudBits) & 4)) return;
    if (mem<u16>(kCmdCount) >= kCmdBudget || hidden_by_tasks()) return;

    const int lang = port_language();
    const u32 now = host_frame_count();
    // target: the enemy the order bar marks while a party member's command is chosen (+1921552, -1 once
    // it plays); the last one stays while the command plays and until the next one (the bar shows the
    // damage), but not past a gap in the drawing (an Action Trigger, the results, the next battle)
    const bool all = c.battleInfoAll != 0;
    const Look& look = all ? kLookAll : kLookTarget;
    if (now - g_lastDraw > kHoldFrames) g_target = -1;
    g_lastDraw = now;
    const s32 mark = mem<s32>(work + kTargetMark);
    if (mark >= 3 && mark <= 6) g_target = mark;
    if (!all && g_target < 0) return;

    struct Box {
        s32 x0, y0, x1, y1;
    };
    Box placed[4];
    int placedCount = 0;
    const s32 edge = hud_edge(kHudNone);  // (over the enemies: follows the 3D picture like the game's marks)
    for (int i = 0; i < 4; ++i) {
        if (!all && 3 + i != g_target) continue;
        if (mem<u16>(kCmdCount) + 5 > kCmdBudget) break;
        const u32 u = work + kUnitSize * static_cast<u32>(3 + i);
        const int id = mem<s16>(u + 2);
        const s32 life = mem<s32>(u + 336), max = mem<s32>(u + 344);
        if (!(mem<u16>(u) & 1) || life <= 0 || max <= 0 || id < 0) continue;
        // the enemy's feet on the screen: its position (+72..+80, without the offset of the mark point the
        // game's marks and disp_fs's gauge use, which is on the body)
        f32 sx = 0.0f, sy = 0.0f;
        if (!b_get2d_adr(mem<f32>(u + 72), mem<f32>(u + 76), mem<f32>(u + 80), &sx, &sy)) continue;

        Slot& s = g_slots[i];
        // a new enemy in the slot (or the first frame after a while): the value starts where it is
        if (s.id != id || now - s.frame > 120 || s.shown > max) {
            s.id = id;
            s.shown = life;
        }
        s.frame = now;
        if (s.shown != life) {  // (disp_data's step: 1/30 of the difference, at least 1)
            s32 step = (life - s.shown) / 30;
            if (!step) step = life > s.shown ? 1 : -1;
            s.shown += step;
        }
        s.value.set(std::to_string(s.shown));
        if (s.max != max || s.font != look.font) {
            s.max = max;
            s.font = look.font;
            s.valueWidth = text_width(std::to_string(max), look.font);
        }
        const std::string* line = nullptr;
        if (mode >= 2) {
            const std::vector<std::string>& l = lines_of(id, lang);
            if (!l.empty()) line = &l[0];
        }
        if (line) s.line.set(*line);
        const s32 lineWidth = line ? codes_width(s.line.codes, s.line.count, look.font) : 0;

        // a row centred under the enemy's feet: the short bar, the value beside it, full's line below; kept
        // inside the picture and off the party status panel, and moved down past a row already placed there
        // (two enemies one behind the other)
        const s32 w = look.bar + look.gap + s.valueWidth;
        const s32 h = look.row + (line ? look.line : 0);
        s32 x0 = static_cast<s32>(sx) - w / 2;
        s32 y0 = std::clamp(static_cast<s32>(sy) + look.below, kTop, kBottom - h);
        const auto left = [&](s32 x) { return std::min(x, x + w / 2 - lineWidth / 2); };
        const auto right = [&](s32 x) { return std::max(x + w, x + w / 2 + lineWidth / 2); };
        for (int pass = 0; pass < 4; ++pass) {
            bool moved = false;
            for (int k = 0; k < placedCount; ++k) {
                const Box& b = placed[k];
                if (left(x0) < b.x1 && right(x0) > b.x0 && y0 < b.y1 && y0 + h > b.y0) {
                    y0 = b.y1 + 1;
                    moved = true;
                }
            }
            if (!moved) break;
        }
        placed[placedCount++] = {left(x0), y0, right(x0), y0 + h};

        const s16 X = static_cast<s16>(x0), Y = static_cast<s16>(y0);
        disp_panel(static_cast<s16>(X - look.padX), static_cast<s16>(Y - look.padY), static_cast<s16>(X + w + look.padX),
                   static_cast<s16>(Y + look.row), kBackColor, 18, kPrioBack);
        disp_panel(X, static_cast<s16>(Y + look.trackTop), static_cast<s16>(X + look.bar),
                   static_cast<s16>(Y + look.trackBottom), kTrackColor, 18, kPrioTrack);
        const s32 fill = static_cast<s32>(static_cast<s64>(look.bar - 2) * std::clamp(s.shown, 0, max) / max);
        const u32 color = s.shown * 4 <= max ? kRed : s.shown * 2 <= max ? kYellow : kGreen;
        if (fill > 0)
            disp_panel(static_cast<s16>(X + 1), static_cast<s16>(Y + look.fillTop), static_cast<s16>(X + 1 + fill),
                       static_cast<s16>(Y + look.fillBottom), color, 18, kPrioFront);
        const s16 textColor = s.shown * 4 <= max ? 2 : s.shown * 2 <= max ? 1 : 0;
        disp_port_line(static_cast<s16>(X + w), Y, s.value, textColor, kPrioFront, look.font, TextAlign::kRight);
        if (line)
            disp_port_line(static_cast<s16>(X + w / 2), static_cast<s16>(Y + look.row), s.line, 0, kPrioFront, look.font,
                           TextAlign::kCenter);
    }
    hud_edge(edge);
}
