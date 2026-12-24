// The enemy lexicon (lexicon.h). Two parts:
//
// The enemy table. The game loads the enemy data chunk (type 0x14, "enemydat") of
// files/data/battle/b_enc.arc into g_enemyDat (mdlware_arc.cpp set_arc: {be s32 count, be u32 data,
// be u32 actions, be s32 ...} relative to the chunk, then count entries of 880 bytes); get_enemy_dat(id)
// hands b_enemy_add the entry of enemy `id`, which it copies into the battle unit (its first 192
// bytes are the unit's B_STATUS at +324, the whole entry the copy at +42824). This file reads the
// same chunk from the disc file once, so the lexicon is complete at the title screen as well.
// Entry layout (be s32 unless noted; what reads it in the battle code):
//   +0 level (b_crush_check and the status checks compare it), +4 the enemy id (namenemy index),
//   +8 EXP (b_enemy_bonus), +12 life energy, +20 its maximum (unit +336 / +344), +32 power
//   (b_get_power), +36 armor (b_get_em_def), +40 shield (b_get_em_def), +44 speed (b_get_speed),
//   +92..+104 the damage taken by attack kind (0x10, 0x20, 0x40, other: b_hit_check), +108 fire,
//   +112 water, +116 thunder (b_get_atr_d_atr: 0..7, the factor table at 0x8031B288: 200, 150, 100,
//   75, 50, 25, 0 and -100 %, i.e. absorbed), +120 virus, +124 bind, +128 freeze, +132 berserk,
//   +136 blind, +140 DOA (b_crush_check), +144 LE drain, +148 WE drain, +152 power down, +156 armor
//   down, +160 shield down, +164 speed down (each 0..10: the chance is 10 * (10 - n) % plus half
//   the level difference, at most +-25; DOA's is the level difference's chance * (10 - n) / 10;
//   10 is immune), +176 zenny, +180 Force Metal Energy (b_enemy_bonus), +188 a weapon of the weapon
//   table at 0x80345508 (44 bytes: s16 +26 power, +28 armor, +30 shield, +32 speed added), +192 the
//   kind (namcap 23 + kind: Mechaniloid, Preon, Mettaur, Beast, Human, Insect, Energy, Boss; the
//   Force Metals that hit a kind harder test it), +200/+204 the chances of the two drops (b_enemy_bonus
//   rolls rand % 101 <= chance; each "Good Luck" Force Metal worn in the party adds 3, 0x803262F8, or
//   what a randomized game has there, not to a chance of 1; the item only while fewer than 9 are
//   carried), +208/+212 the chances of the two items that can be stolen (Marino's "I'll Take That!"
//   pl_waza147 takes the first one left, "Item Capture" pl_swep029 rolls them), +216..+228 the four
//   item codes (0x0xxxx item, 0x1xxxx weapon, 0x2xxxx Force Metal, 0x3xxxx sub weapon, 0x4xxxx
//   special item; the analyzer's b_ana_resut_win_disp names them from dictionaries 3, 4, 5, 11, 12).
// A boss: kind 7, or the boss slot of an event battle (the battle table at 0x803242E8, +17 the slot,
// +20 the enemy ids).
//
// Meeting and defeating (memory reads only, as achievements.cpp): while the battle core task runs
// and once its function was battle_core (the enemies are set up), each enemy unit (3..6 of the
// battle work, +0 bit 0 present, +2 the enemy id, +336 life energy) alive with an enemy its slot was
// not counted for in this battle is met (the game's retry after a loss sets up the same enemies
// again and is no new meeting; a boss turning into another one is); one going from alive to present
// with no life energy left is defeated. The first meeting keeps the date and the area (g_stage /
// g_area; "boss rush" during one).
#include "platform/lexicon.h"

#include "common/dol.h"
#include "common/log.h"
#include "game/battle/battle.h"
#include "game/field.h"
#include "game/game.h"
#include "game/memory.h"
#include "platform/bossrush.h"
#include "platform/difficulty.h"
#include "platform/discord_presence.h"
#include "platform/host.h"
#include "platform/menu_ui.h"
#include "platform/mini_json.h"
#include "platform/ngplus_enemies.h"
#include "platform/overlay.h"
#include "platform/randomizer.h"
#include "platform/settings.h"
#include "platform/solo_finds.h"

#include <imgui.h>

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <fstream>
#include <map>
#include <string>
#include <vector>

namespace lexicon {
namespace {

namespace fs = std::filesystem;
using mini_json::Value;
using discord_presence::NameList;

// ---------------------------------------------------------------- the enemy table

constexpr const char* kArcFile = "data/battle/b_enc.arc";
constexpr u32 kEntrySize = 880;
constexpr int kMaxEnemies = 512;
constexpr u32 kWeaponTable = 0x80345508u;  // 22 s16 per weapon: +13 power, +14 armor, +15 shield, +16 speed
constexpr u32 kBattleTable = 0x803242E8u;  // event battles: +17 the boss slot, +20 the enemy ids
constexpr int kEventBattles = 117;
constexpr u32 kGoodLuckChance = 0x803262F8u;  // s32: what a "Good Luck" (Force Metal 91) adds to a drop's chance
constexpr int kKindBoss = 7;
const int kElementFactor[8] = {200, 150, 100, 75, 50, 25, 0, -100};  // 0x8031B288

struct Enemy {
    bool valid = false;
    int level = 0, exp = 0, life = 0, power = 0, armor = 0, shield = 0, speed = 0, zenny = 0, fme = 0, kind = 0;
    int base = 0, guard = 0;  // attack base damage, the damage that interrupts it (ngplus_enemies.h)
    int element[3] = {};  // fire, water, thunder (0..7)
    int status[12] = {};  // virus, bind, freeze, berserk, blind, DOA, LE drain, WE drain, power, armor, shield,
                          // speed down (0..10)
    int rate[4] = {};     // drops (0, 1) and steals (2, 3), percent
    int item[4] = {};     // item codes
    bool boss = false;
};
std::vector<Enemy> g_enemies;
bool g_tableRead = false, g_tableOk = false;

u32 be32(const u8* p) { return static_cast<u32>(p[0]) << 24 | static_cast<u32>(p[1]) << 16 | p[2] << 8 | p[3]; }
s32 bes(const u8* p) { return static_cast<s32>(be32(p)); }

// The enemy data chunk of b_enc.arc: 32-byte chunk headers {be u64 name, be u16 more, be u16 type,
// be u32 size, 16 bytes} each followed by its data (as discord_presence.cpp reads common*.arc).
bool read_table() {
    std::ifstream f(host_disc_path(kArcFile), std::ios::binary);
    if (!f) return false;
    f.seekg(0, std::ios::end);
    const u64 size = static_cast<u64>(f.tellg());
    for (u64 off = 0; off + 32 <= size;) {
        u8 h[32];
        f.seekg(static_cast<std::streamoff>(off));
        if (!f.read(reinterpret_cast<char*>(h), sizeof(h))) return false;
        const u16 more = static_cast<u16>(h[8] << 8 | h[9]), type = static_cast<u16>(h[10] << 8 | h[11]);
        const u32 length = be32(h + 12);
        const u64 at = off + 32;
        if (type == 0x14 && at + length <= size && length >= 16) {
            std::vector<u8> d(length);
            f.seekg(static_cast<std::streamoff>(at));
            if (!f.read(reinterpret_cast<char*>(d.data()), length)) return false;
            const s32 count = bes(&d[0]);
            const u32 data = be32(&d[4]);
            if (count <= 0 || count > kMaxEnemies || data + kEntrySize * static_cast<u64>(count) > length) return false;
            g_enemies.assign(static_cast<size_t>(count), Enemy{});
            for (s32 i = 0; i < count; ++i) {
                const u8* e = &d[data + kEntrySize * static_cast<u32>(i)];
                Enemy& n = g_enemies[static_cast<size_t>(i)];
                n.valid = true;
                n.level = bes(e + 0);
                n.exp = bes(e + 8);
                n.life = bes(e + 12);
                n.power = bes(e + 32);
                n.armor = bes(e + 36);
                n.shield = bes(e + 40);
                n.speed = bes(e + 44);
                n.base = bes(e + 68);
                n.guard = bes(e + 88);
                for (int k = 0; k < 3; ++k) n.element[k] = std::clamp(bes(e + 108 + 4 * k), 0, 7);
                for (int k = 0; k < 12; ++k) n.status[k] = std::clamp(bes(e + 120 + 4 * k), 0, 10);
                n.zenny = bes(e + 176);
                n.fme = bes(e + 180);
                const s32 weapon = bes(e + 188);
                if (weapon > 0 && weapon < 200) {  // (the weapon's bonuses, as b_get_power & co. add them)
                    const u32 w = kWeaponTable + 44u * static_cast<u32>(weapon);
                    if (dol::contains(w + 34)) {
                        n.power += mem<s16>(w + 26);
                        n.armor += mem<s16>(w + 28);
                        n.shield += mem<s16>(w + 30);
                        n.speed += mem<s16>(w + 32);
                    }
                }
                n.kind = bes(e + 192);
                for (int k = 0; k < 4; ++k) {
                    n.rate[k] = bes(e + 200 + 4 * k);
                    n.item[k] = bes(e + 216 + 4 * k);
                }
                n.boss = n.kind == kKindBoss;
            }
            for (int b = 0; b < kEventBattles; ++b) {
                const u32 info = mem<u32>(kBattleTable + 4u * static_cast<u32>(b));
                if (!dol::contains(info) || !dol::contains(info + 36)) continue;
                const int slot = mem<s8>(info + 17);
                if (slot < 0 || slot >= 8) continue;
                const int id = mem<s16>(info + 20 + 2 * static_cast<u32>(slot));
                if (id >= 0 && id < count) g_enemies[static_cast<size_t>(id)].boss = true;
            }
            return true;
        }
        off = at + length;
        if (!more) break;
    }
    return false;
}

void ensure_table() {
    if (g_tableRead) return;
    g_tableRead = true;
    g_tableOk = read_table();
    if (g_tableOk) log_info("lexicon: %zu enemies in files/%s", g_enemies.size(), kArcFile);
    else log_warn("lexicon: the enemy data of files/%s could not be read", kArcFile);
}

// ---------------------------------------------------------------- records

struct Record {
    double seen = 0, defeated = 0;
    std::string first;     // date of the first meeting
    int stage = -1, area = -1;  // where (stage -2: in a boss rush)
};
std::map<int, Record> g_records;
bool g_canWrite = false;  // interactive runs, --test-lexicon
bool g_test = false;      // --test-lexicon: debug battles count, the log names every count
bool g_dirty = false;
u32 g_frames = 0, g_lastSave = 0;
constexpr u32 kSaveFrames = 60 * 60;  // at most once a minute during a battle; at its end and at exit

fs::path file_path() { return host_save_dir() / "lexicon.json"; }

std::string now_text() {
    const std::time_t t = std::time(nullptr);
    std::tm tm{};
    if (localtime_s(&tm, &t) != 0) return "?";
    char buf[32];
    std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M", &tm);
    return buf;
}

void save_file() {
    if (!g_canWrite) return;
    mini_json::Writer w;
    w.begin_object();
    w.number("version", 1);
    w.string("game", "GXRP08");
    w.begin_object("enemies");
    for (const auto& [id, r] : g_records) {
        w.begin_object(std::to_string(id).c_str());
        w.number("met", r.seen);
        w.number("defeated", r.defeated);
        w.string("first", r.first);
        w.number("stage", r.stage);
        w.number("area", r.area);
        w.end_object();
    }
    w.end_object();
    w.end_object();
    std::string error;
    if (!mini_json::write_file(file_path(), w.text, error)) {
        log_warn("lexicon: cannot write %s: %s", mini_json::utf8(file_path()).c_str(), error.c_str());
        return;
    }
    g_dirty = false;
    g_lastSave = g_frames;
}

void load_file() {
    Value root;
    std::string error;
    if (!mini_json::read_file(file_path(), root, error)) {
        if (!error.empty()) {
            log_warn("lexicon: %s is %s; it is kept as lexicon.json.bad and a new one starts",
                     mini_json::utf8(file_path()).c_str(), error.c_str());
            std::error_code ec;
            fs::path bad = file_path();
            bad += ".bad";
            fs::rename(file_path(), bad, ec);
        }
        return;
    }
    const Value* e = root.get("enemies");
    if (!e || e->kind != Value::kObject) return;
    // (a hand-edited file: only whole enemy numbers as keys, counts 0..1e9 rounded, short texts)
    const auto count = [](double d) { return d >= 0.0 ? std::floor(std::min(d, 1e9) + 0.5) : 0.0; };
    const auto place = [](double d, int lo, int hi) {
        return d >= lo && d <= hi ? static_cast<int>(d) : -1;
    };
    for (const auto& [key, v] : e->o) {
        if (v.kind != Value::kObject) continue;
        char* end = nullptr;
        const long id = std::strtol(key.c_str(), &end, 10);
        if (key.empty() || !std::isdigit(static_cast<unsigned char>(key[0])) || end != key.c_str() + key.size() ||
            id < 0 || id >= kMaxEnemies)
            continue;
        Record& r = g_records[static_cast<int>(id)];
        r.seen = count(v.num("met"));
        r.defeated = count(v.num("defeated"));
        r.first = v.str("first");
        if (r.first.size() > 32) {
            size_t n = 32;
            while (n > 0 && (static_cast<u8>(r.first[n]) & 0xC0) == 0x80) --n;  // (a whole UTF-8 letter)
            r.first.resize(n);
        }
        r.stage = place(v.num("stage", -1), -2, 99);
        r.area = place(v.num("area", -1), -1, 999);
    }
}

const Record* record(int id) {
    const auto it = g_records.find(id);
    return it == g_records.end() ? nullptr : &it->second;
}
bool met(int id) {
    const Record* r = record(id);
    return r && (r->seen > 0 || r->defeated > 0);
}

// ---------------------------------------------------------------- watching battles

constexpr u32 kTaskPool = 0x80481678u;  // gclib.cpp g_taskPool
constexpr u32 kTaskPoolEnd = kTaskPool + 256u * sizeof(task_st);
constexpr u32 kGamemainPrio = 0x24000000u;
constexpr u32 kBattleCorePrio = 0x24200001u;
constexpr u32 kBattleWork = 0x805ABDF8u;
constexpr u32 kUnitSize = 43896u;

struct Scan {
    task_st* gamemain = nullptr;
    task_st* core = nullptr;
};

Scan scan_tasks() {
    Scan r;
    const auto in_pool = [](const task_st* t) {
        const std::uintptr_t a = reinterpret_cast<std::uintptr_t>(t);
        return a >= kTaskPool && a < kTaskPoolEnd;
    };
    const task_st* const end = reinterpret_cast<const task_st*>(static_cast<std::uintptr_t>(0xFFFFFFFFu));
    task_st* t = G<task_st>(kTaskPool).next;
    for (int n = 0; n < 256 && in_pool(t) && t->next != end; ++n, t = t->next) {
        if (t->prio == kGamemainPrio) r.gamemain = t;
        else if (t->prio == kBattleCorePrio) r.core = t;
    }
    return r;
}

struct Battle {
    bool active = false;
    bool armed = false;  // the battle core reached battle_core: the enemy units are this battle's
    bool alive[7] = {};
    int id[7] = {-1, -1, -1, -1, -1, -1, -1};
    int met[7] = {-1, -1, -1, -1, -1, -1, -1};  // the enemy each slot was counted as met for
};
Battle g_battle;

void met_enemy(int id, bool rush) {
    Record& r = g_records[id];
    if (r.seen <= 0 && r.first.empty()) {
        r.first = now_text();
        if (rush) {
            r.stage = -2;
        } else if (g_bootTarget == 0) {
            r.stage = g_stage;
            r.area = g_area;
        }
    }
    r.seen += 1;
    g_dirty = true;
    if (g_test) log_info("lexicon: enemy %d met (%g times; frame %u)", id, r.seen, host_frame_count());
}

void defeated_enemy(int id) {
    Record& r = g_records[id];
    r.defeated += 1;
    g_dirty = true;
    if (g_test) log_info("lexicon: enemy %d defeated (%g times; frame %u)", id, r.defeated, host_frame_count());
}

void battle_frame(const Scan& k) {
    Battle& b = g_battle;
    if (!b.active) {
        b = Battle{};
        b.active = true;
    }
    const u32 work = static_cast<u32>(G<s32>(kBattleWork));
    if (!work) return;
    if (!b.armed) {
        if (k.core->func != battle_core) return;
        b.armed = true;
    }
    const bool rush = bossrush::active();
    for (int i = 3; i < 7; ++i) {
        const u32 u = work + kUnitSize * static_cast<u32>(i);
        const bool present = (mem<u16>(u) & 1) != 0;
        const s32 life = mem<s32>(u + 336);
        const int id = mem<s16>(u + 2);
        const bool alive = present && life > 0;
        const bool known = id >= 0 && id < kMaxEnemies;
        if (alive && known && b.met[i] != id) {
            met_enemy(id, rush);
            b.met[i] = id;
        }
        if (b.alive[i] && present && !alive && b.id[i] == id && known) defeated_enemy(id);
        b.alive[i] = alive;
        b.id[i] = id;
    }
}

// ---------------------------------------------------------------- the Extras tab

int g_selected = -1;
char g_search[64] = {};
int g_order = 0;
bool g_bossesOnly = false;
float g_detailsY = 0.0f;
bool g_confirmReset = false;

int names_language() { return host_config().lexiconNames == 1 ? discord_presence::game_language() : 0; }

std::string enemy_name(int id, int lang) {
    std::string n = discord_presence::game_name(NameList::kEnemies, id, lang);
    if (n.empty() && lang != 0) n = discord_presence::game_name(NameList::kEnemies, id, 0);
    return n;
}

// The enemies the lexicon lists: every entry of the table with an English name (the others are
// unused slots).
std::vector<int> listed() {
    std::vector<int> out;
    for (int i = 0; i < static_cast<int>(g_enemies.size()); ++i)
        if (g_enemies[static_cast<size_t>(i)].valid && !discord_presence::game_name(NameList::kEnemies, i, 0).empty())
            out.push_back(i);
    return out;
}

const char* kind_name(int kind) {
    static const char* const names[8] = {"Mechaniloid", "Preon", "Mettaur", "Beast",
                                         "Human",       "Insect", "Energy", "Boss"};
    return kind >= 0 && kind < 8 ? names[kind] : "?";
}

std::string item_name(int code, int lang) {
    static const NameList lists[5] = {NameList::kItems, NameList::kWeapons, NameList::kForceMetals,
                                      NameList::kSubWeapons, NameList::kSpecialItems};
    static const char* const kinds[5] = {"item", "weapon", "Force Metal", "sub weapon", "item"};
    const int kind = (code >> 16) & 0xF, index = code & 0xFFFF;
    if (kind > 4) return "?";
    std::string n = discord_presence::game_name(lists[kind], index, lang);
    if (n.empty()) n = discord_presence::game_name(lists[kind], index, 0);
    if (n.empty()) n = "?";
    if (kind != 0 && kind != 4) n += std::string(" (") + kinds[kind] + ")";
    return n;
}

std::string number(long long v) {
    char raw[32];
    std::snprintf(raw, sizeof(raw), "%lld", v < 0 ? -v : v);
    std::string s = raw, out;
    for (size_t i = 0; i < s.size(); ++i) {
        if (i && (s.size() - i) % 3 == 0) out += ',';
        out += s[i];
    }
    return v < 0 ? "-" + out : out;
}

// v * percent / 100 as the difficulty scales it (btl_difficulty_manual.cpp), within [lo, max(v, hi)]
long long scaled(long long v, int percent, long long lo, long long hi) {
    const long long n = (v * percent + 50) / 100;
    return std::clamp(n, lo, std::max(v, hi));
}

std::string lower(std::string s) {
    for (char& ch : s) ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    return s;
}

void detail_row(const char* label, const char* tip = nullptr) {
    ImGui::TableNextRow();
    ImGui::TableSetColumnIndex(0);
    ImGui::TextDisabled("%s", label);
    menu_ui::tip(tip);  // (wrapped: a line of its own would run out of the window)
    ImGui::TableSetColumnIndex(1);
}

// The elements of enemy `id` in the game in play; true when the randomizer gave it others than the disc's.
bool elements_now(int id, const Enemy& e, int (&element)[3]) {
    for (int k = 0; k < 3; ++k) element[k] = e.element[k];
    return randomizer::active_weakness(id, element) && !std::equal(element, element + 3, e.element);
}

std::string element_text(int level) {
    const int f = kElementFactor[std::clamp(level, 0, 7)];
    if (f == 0) return "immune";
    if (f < 0) return "absorbs";
    char buf[32];
    std::snprintf(buf, sizeof(buf), "%d %%%s", f, f > 100 ? " (weak)" : f < 100 ? " (resists)" : "");
    return buf;
}

// "Name value" cells in `columns` columns (inside a details cell, so a value never wraps apart).
void grid(const char* id, const std::vector<std::pair<const char*, std::string>>& cells, int columns) {
    if (!ImGui::BeginTable(id, columns, ImGuiTableFlags_SizingStretchSame)) return;
    for (const auto& [name, value] : cells) {
        ImGui::TableNextColumn();
        ImGui::TextDisabled("%s", name);
        ImGui::SameLine();
        ImGui::TextUnformatted(value.c_str());
    }
    ImGui::EndTable();
}

std::string status_text(int level) {
    if (level >= 10) return "immune";
    char buf[16];
    std::snprintf(buf, sizeof(buf), "%d %%", 10 * (10 - level));
    return buf;
}

// The values enemy `id` has in the running game: raised by the New Game+ option (ngplus_enemies). Bits and
// missiles that only another enemy calls into a battle rise with that one (btl_ngplus_enemies_manual.cpp).
ngplus_enemies::Stats raised_now(int id) {
    static constexpr int kCalledBy[][2] = {{13, 24}, {29, 37}, {30, 37}, {48, 47}, {74, 51}, {75, 31}, {117, 21}};
    ngplus_enemies::Stats own, by;
    bool boss = false, byBoss = false;
    fight_values(id, own, boss);
    for (const auto& c : kCalledBy)
        if (c[0] == id && fight_values(c[1], by, byBoss))
            return ngplus_enemies::grow(id, own, boss, by.level, ngplus_enemies::raised(c[1], by, byBoss).level,
                                        ngplus_enemies::game());
    return ngplus_enemies::raised(id, own, boss);
}

void draw_details(int id) {
    using namespace menu_ui;
    const int lang = names_language();
    Enemy e = g_enemies[static_cast<size_t>(id)];
    const Record* r = record(id);
    const ImVec4 gold(0.95f, 0.75f, 0.25f, 1.0f);
    // (a New Game+ with stronger enemies: the values they have in it)
    const ngplus_enemies::Stats now = raised_now(id);
    const bool stronger = now.level != e.level;
    const int ownLevel = e.level;
    e.level = now.level;
    e.life = now.life;
    e.power = now.power;
    e.armor = now.armor;
    e.shield = now.shield;
    e.exp = now.exp;
    e.zenny = now.zenny;
    ImGui::Spacing();
    if (!met(id)) {
        ImGui::TextUnformatted("???");
        ImGui::TextDisabled("Not met yet. Its values show once you meet it in a battle.");
        return;
    }
    ImGui::TextColored(gold, "%s", enemy_name(id, lang).c_str());
    ImGui::SameLine();
    ImGui::TextDisabled("No. %d  -  %s%s", id, kind_name(e.kind), e.boss && e.kind != kKindBoss ? ", boss" : "");
    if (!ImGui::BeginTable("lexicondetails", 2, ImGuiTableFlags_RowBg | ImGuiTableFlags_SizingStretchProp)) return;
    ImGui::TableSetupColumn("what", ImGuiTableColumnFlags_WidthFixed, 170.0f * dpi);
    ImGui::TableSetupColumn("value", ImGuiTableColumnFlags_WidthStretch);
    ImGui::PushTextWrapPos(0.0f);
    detail_row("Level");
    ImGui::Text("%d", e.level);
    if (stronger) {
        ImGui::SameLine();
        ImGui::TextColored(kWarnColor, "(%d in the original; raised in this New Game+)", ownLevel);
    }
    detail_row("Life energy", "At Normal difficulty.");
    ImGui::TextUnformatted(number(e.life).c_str());
    const int hp = difficulty::percent(difficulty::kEnemyHp);
    if (hp != 100) {
        ImGui::SameLine();
        ImGui::TextColored(kWarnColor, "(%s in battle at %s, %d %%)",
                           number(scaled(e.life, hp, 1, 999999)).c_str(),
                           difficulty::level_name(host_config().difficulty), hp);
    }
    detail_row("Power / Armor", "Power sets the damage of its attacks; armor lowers the damage of physical "
                                "attacks, shield that of the others.");
    ImGui::Text("%d / %d", e.power, e.armor);
    detail_row("Shield / Speed", "Speed sets how often it acts.");
    ImGui::Text("%d / %d", e.shield, e.speed);
    detail_row("EXP / Zenny / FME", "EXP, zenny and Force Metal Energy for defeating it (the whole battle's "
                                     "rewards are their sum, at most 999,999).");
    ImGui::Text("%s / %s / %s", number(e.exp).c_str(), number(e.zenny).c_str(), number(e.fme).c_str());
    const int xp = difficulty::percent(difficulty::kExp), zp = difficulty::percent(difficulty::kZenny);
    if (xp != 100 || zp != 100) {
        ImGui::SameLine();
        ImGui::TextColored(kWarnColor, "(EXP %s, zenny %s at %s)", number(scaled(e.exp, xp, 0, 999999)).c_str(),
                           number(scaled(e.zenny, zp, 0, 999999)).c_str(),
                           difficulty::level_name(host_config().difficulty));
    }
    detail_row("Elements", "The damage it takes from fire, water and thunder attacks.");
    int element[3];
    const bool otherElements = elements_now(id, e, element);
    grid("##elements", {{"Fire", element_text(element[0])}, {"Water", element_text(element[1])},
                        {"Thunder", element_text(element[2])}},
         3);
    if (otherElements) {  // (as the drops below)
        ImGui::TextColored(kWarnColor, "(randomized)");
        tip(("In the original game: fire " + element_text(e.element[0]) + ", water " + element_text(e.element[1]) +
             ", thunder " + element_text(e.element[2]) + ".").c_str());
    }
    const char* statusTip = "The chance of the effect against it before the level difference: an attacker of a "
                            "higher level gets up to 25 % more, a lower one less (DOA: the chance the level "
                            "difference gives, times this).";
    detail_row("Status effects", statusTip);
    grid("##status", {{"Virus", status_text(e.status[0])}, {"Bind", status_text(e.status[1])},
                      {"Freeze", status_text(e.status[2])}, {"Berserk", status_text(e.status[3])},
                      {"Blind", status_text(e.status[4])}, {"DOA", status_text(e.status[5])}},
         3);
    detail_row("Drains and stat downs", statusTip);
    grid("##drains", {{"LE drain", status_text(e.status[6])}, {"WE drain", status_text(e.status[7])},
                      {"Power down", status_text(e.status[8])}, {"Armor down", status_text(e.status[9])},
                      {"Shield down", status_text(e.status[10])}, {"Speed down", status_text(e.status[11])}},
         2);
    const std::string dropTip = "Each one is rolled after a won battle (only while you carry fewer than 9 of it). "
                                "Every \"Good Luck\" Force Metal worn in the party adds " +
                                std::to_string(mem<s32>(kGoodLuckChance)) + " % (not to a 1 % chance).";
    detail_row("Drops", dropTip.c_str());
    bool any = false;
    for (int k = 0; k < 2; ++k)
        if (e.rate[k] > 0) {
            // a randomized game in play: its own drop, marked where it is not the original one
            s32 item = e.item[k];
            const bool randomized = randomizer::active_drop(id, k, item) && item != e.item[k];
            item = solo_finds::find(item);  // (a Solo battles run that finds only the fighter's weapons)
            ImGui::Text("%s: %d %%", item_name(item, lang).c_str(), e.rate[k]);
            if (randomized) {
                ImGui::SameLine();
                ImGui::TextColored(kWarnColor, "(randomized)");
                tip(("In the original game: " + item_name(e.item[k], lang) + ".").c_str());
            }
            any = true;
        }
    if (!any) ImGui::TextDisabled("none");
    detail_row("Can be stolen", "Marino's \"I'll Take That!\" takes the first of these it still has; the sub "
                                "weapon \"Item Capture\" tries each with its chance.");
    any = false;
    for (int k = 2; k < 4; ++k)
        if (e.rate[k] > 0) {
            ImGui::Text("%s: %d %%", item_name(solo_finds::find(e.item[k]), lang).c_str(), e.rate[k]);
            any = true;
        }
    if (!any) ImGui::TextDisabled("nothing");
    detail_row("Met / defeated");
    ImGui::Text("%s / %s", number(static_cast<long long>(r->seen)).c_str(),
                number(static_cast<long long>(r->defeated)).c_str());
    detail_row("First met");
    std::string where = r->stage == -2 ? "in a boss rush"
                        : r->stage >= 0 ? discord_presence::location(r->stage, r->area, lang)
                                        : std::string();
    if (!where.empty() && !r->first.empty()) where += ", ";
    where += r->first;
    ImGui::TextUnformatted(where.empty() ? "-" : where.c_str());
    ImGui::PopTextWrapPos();
    ImGui::EndTable();
}

}  // namespace

// ---------------------------------------------------------------- interface

void init() {
    const HostConfig& c = host_config();
    g_test = c.testLexicon >= 0;
    g_canWrite = !c.automated || g_test;
    load_file();
    int metCount = 0;
    for (const auto& [id, r] : g_records) metCount += r.seen > 0 || r.defeated > 0;
    log_info("lexicon: %d enemies met%s", metCount, g_canWrite ? "" : " (automated run: nothing is written)");
}

void frame() {
    ++g_frames;
    if (!host_config().achievements) {  // (the Extras tab's tracking switch counts for the lexicon too)
        g_battle = Battle{};
        return;
    }
    const Scan k = scan_tasks();
    const bool debugBoot = g_bootTarget != 0;
    const bool counting = (k.gamemain && !debugBoot) || (g_test && debugBoot);
    if (k.core && counting) {
        battle_frame(k);
    } else {
        if (g_battle.active && g_dirty) save_file();  // (a battle ended)
        g_battle = Battle{};
    }
    if (g_dirty && g_frames - g_lastSave >= kSaveFrames) save_file();
}

void shutdown() {
    if (g_dirty || (g_canWrite && g_test)) save_file();
    if (g_test) {
        std::string list;
        for (const auto& [id, r] : g_records) {
            char buf[64];
            std::snprintf(buf, sizeof(buf), " %d:%g/%g", id, r.seen, r.defeated);
            list += buf;
        }
        log_info("lexicon: at exit (enemy:met/defeated):%s", list.c_str());
    }
}

void draw() {
    using namespace menu_ui;
    ensure_table();
    HostConfig& c = host_config();
    const std::vector<int> all = listed();
    int metKinds = 0, defeatedKinds = 0;
    for (const int id : all) {
        metKinds += met(id);
        const Record* r = record(id);
        defeatedKinds += r && r->defeated > 0;
    }
    ImGui::Text("%d of %d enemies met, %d of them defeated", metKinds, static_cast<int>(all.size()), defeatedKinds);
    if (begin_options("lexiconopts")) {
        static const char* const names[] = {"English", "Game language"};
        const char* namesTip = "The language of the enemy, item and area names: English, or the language the game "
                               "runs in.";
        row("Names", namesTip);
        if (combo("##lexiconnames", c.lexiconNames, names, 2, namesTip)) settings::changed("lexicon_names");
        row("Reset", "Every enemy counts as not met again.");
        if (ImGui::SmallButton("Reset the lexicon...")) g_confirmReset = true;
        ImGui::EndTable();
    }
    ImGui::PushTextWrapPos(0.0f);
    if (!c.achievements)
        ImGui::TextColored(kWarnColor, "Tracking is off (Track achievements, above): no enemy is added.");
    if (!g_tableOk)
        ImGui::TextColored(kWarnColor, "The enemy data (files/%s of the game data) could not be read.", kArcFile);
    ImGui::PopTextWrapPos();
    if (g_confirmReset) {
        ImGui::OpenPopup("Reset the lexicon?");
        g_confirmReset = false;
    }
    const ImVec2 display = ImGui::GetIO().DisplaySize;
    ImGui::SetNextWindowPos(ImVec2(display.x * 0.5f, display.y * 0.5f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    if (ImGui::BeginPopupModal("Reset the lexicon?", nullptr,
                               ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings)) {
        ImGui::TextUnformatted("Every enemy counts as not met again, with its counts and first meeting.");
        ImGui::TextDisabled("This cannot be undone.");
        if (ImGui::Button("Reset")) {
            reset_all();
            overlay::notify("Enemy lexicon reset");
            ImGui::CloseCurrentPopup();
        }
        ImGui::SameLine();
        if (ImGui::Button("Cancel") || overlay::cancel_pressed()) ImGui::CloseCurrentPopup();
        ImGui::EndPopup();
    }
    if (!g_tableOk) return;

    // search, order, bosses only
    const int lang = names_language();
    ImGui::SetNextItemWidth(220.0f * dpi);
    ImGui::InputTextWithHint("##lexiconsearch", "Search a name", g_search, sizeof(g_search));
    ImGui::SameLine();
    static const char* const orders[] = {"By number", "By name", "By level", "Most met", "Most defeated"};
    ImGui::SetNextItemWidth(170.0f * dpi);
    combo("##lexiconorder", g_order, orders, 5, "The order of the list.");
    ImGui::SameLine();
    ImGui::Checkbox("Bosses only", &g_bossesOnly);

    std::vector<int> rows;
    const std::string needle = lower(g_search);
    for (const int id : all) {
        if (g_bossesOnly && !g_enemies[static_cast<size_t>(id)].boss) continue;
        if (!needle.empty() && (!met(id) || lower(enemy_name(id, lang)).find(needle) == std::string::npos)) continue;
        rows.push_back(id);
    }
    const auto seen = [](int id) { const Record* r = record(id); return r ? r->seen : 0.0; };
    const auto defeated = [](int id) { const Record* r = record(id); return r ? r->defeated : 0.0; };
    std::stable_sort(rows.begin(), rows.end(), [&](int a, int b) {
        const bool ma = met(a), mb = met(b);
        switch (g_order) {
        case 1:
            if (ma != mb) return ma;
            return ma && enemy_name(a, lang) < enemy_name(b, lang);
        case 2:
            if (ma != mb) return ma;
            return ma && g_enemies[static_cast<size_t>(a)].level < g_enemies[static_cast<size_t>(b)].level;
        case 3: return seen(a) > seen(b);
        case 4: return defeated(a) > defeated(b);
        default: return a < b;
        }
    });
    if (g_selected < 0 || g_selected >= static_cast<int>(g_enemies.size())) g_selected = rows.empty() ? -1 : rows[0];

    const float rowH = ImGui::GetTextLineHeightWithSpacing() + 2.0f * dpi;
    const ImGuiTableFlags flags = ImGuiTableFlags_RowBg | ImGuiTableFlags_ScrollY | ImGuiTableFlags_BordersOuter |
                                  ImGuiTableFlags_SizingStretchProp;
    if (ImGui::BeginTable("lexicon", 6, flags, ImVec2(0.0f, rowH * 11.0f))) {
        ImGui::TableSetupScrollFreeze(0, 1);
        ImGui::TableSetupColumn("No.", ImGuiTableColumnFlags_WidthFixed, 44.0f * dpi);
        ImGui::TableSetupColumn("Name", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("Kind", ImGuiTableColumnFlags_WidthFixed, 110.0f * dpi);
        ImGui::TableSetupColumn("Lv", ImGuiTableColumnFlags_WidthFixed, 40.0f * dpi);
        ImGui::TableSetupColumn("Met", ImGuiTableColumnFlags_WidthFixed, 56.0f * dpi);
        ImGui::TableSetupColumn("Defeated", ImGuiTableColumnFlags_WidthFixed, 76.0f * dpi);
        ImGui::TableHeadersRow();
        const ImVec4 gold(0.95f, 0.75f, 0.25f, 1.0f);
        for (const int id : rows) {
            const Enemy& e = g_enemies[static_cast<size_t>(id)];
            const bool m = met(id);
            const Record* r = record(id);
            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0);
            char label[16];
            std::snprintf(label, sizeof(label), "%d##lex%d", id, id);
            if (ImGui::Selectable(label, g_selected == id, ImGuiSelectableFlags_SpanAllColumns)) g_selected = id;
            ImGui::TableSetColumnIndex(1);
            if (!m) ImGui::TextDisabled("???");
            else if (e.boss) ImGui::TextColored(gold, "%s", enemy_name(id, lang).c_str());
            else ImGui::TextUnformatted(enemy_name(id, lang).c_str());
            ImGui::TableSetColumnIndex(2);
            if (m) ImGui::TextUnformatted(e.boss && e.kind != kKindBoss ? "Boss" : kind_name(e.kind));
            else ImGui::TextDisabled("?");
            ImGui::TableSetColumnIndex(3);
            if (m) ImGui::Text("%d", e.level);
            else ImGui::TextDisabled("?");
            ImGui::TableSetColumnIndex(4);
            ImGui::Text("%g", r ? r->seen : 0.0);
            ImGui::TableSetColumnIndex(5);
            ImGui::Text("%g", r ? r->defeated : 0.0);
        }
        ImGui::EndTable();
    }
    g_detailsY = ImGui::GetCursorPosY();
    if (g_selected >= 0) draw_details(g_selected);
}

float details_y() { return g_detailsY; }

void reset_all() {
    g_records.clear();
    g_battle = Battle{};
    g_dirty = true;
    save_file();
    log_info("lexicon: reset");
}

void test_view(int enemy, const char* search, int order) {
    ensure_table();
    g_order = order;
    std::snprintf(g_search, sizeof(g_search), "%s", search ? search : "");
    g_selected = enemy;
    if (enemy < 0)
        for (const auto& [id, r] : g_records)
            if ((r.seen > 0 || r.defeated > 0) && id < static_cast<int>(g_enemies.size())) {
                g_selected = id;
                break;
            }
}

int enemy_count() {
    ensure_table();
    return g_tableOk ? static_cast<int>(g_enemies.size()) : 0;
}

double defeated(int id) {
    const Record* r = record(id);
    return r ? r->defeated : 0.0;
}

int element_percent(int level) { return kElementFactor[std::clamp(level, 0, 7)]; }

const std::vector<int>& listed_enemies() {
    static std::vector<int> list;
    static bool built = false;
    if (!built) {
        ensure_table();
        list = g_tableOk ? listed() : std::vector<int>();
        built = !list.empty();  // (the names may not be readable yet: tried again next time)
    }
    return list;
}

double met_count(int id) {
    const Record* r = record(id);
    return r ? r->seen : 0.0;
}

bool fight_values(int id, ngplus_enemies::Stats& out, bool& boss) {
    ensure_table();
    if (!g_tableOk || id < 0 || id >= static_cast<int>(g_enemies.size())) return false;
    const Enemy& e = g_enemies[static_cast<size_t>(id)];
    if (!e.valid) return false;
    out = {e.level, e.exp, e.life, e.power, e.armor, e.shield, e.base, e.guard, e.zenny};
    boss = e.boss;
    return true;
}

bool entry(int id, Entry& out) {
    ensure_table();
    if (!g_tableOk || id < 0 || id >= static_cast<int>(g_enemies.size())) return false;
    const Enemy& e = g_enemies[static_cast<size_t>(id)];
    if (!e.valid) return false;
    const ngplus_enemies::Stats now = raised_now(id);
    out.level = now.level;
    out.life = static_cast<int>(scaled(now.life, difficulty::percent(difficulty::kEnemyHp), 1, 999999));
    out.kind = e.kind;
    out.boss = e.boss;
    elements_now(id, e, out.element);
    for (int k = 0; k < 6; ++k) out.status[k] = e.status[k];
    for (int k = 0; k < 4; ++k) {
        out.rate[k] = e.rate[k];
        out.item[k] = e.item[k];
    }
    for (int k = 0; k < 2; ++k) {
        s32 item = e.item[k];
        if (e.rate[k] > 0 && randomizer::active_drop(id, k, item)) out.item[k] = item;
    }
    for (int& item : out.item) item = solo_finds::find(item);  // (and a Solo battles run's finds)
    return true;
}

bool loot(int id, Loot& out) {
    ensure_table();
    if (!g_tableOk || id < 0 || id >= static_cast<int>(g_enemies.size())) return false;
    const Enemy& e = g_enemies[static_cast<size_t>(id)];
    if (!e.valid) return false;
    out.boss = e.boss;
    out.level = e.level;
    out.life = e.life;
    out.power = e.power;
    out.armor = e.armor;
    out.shield = e.shield;
    out.exp = e.exp;
    for (int k = 0; k < 4; ++k) {
        out.rate[k] = e.rate[k];
        out.item[k] = e.item[k];
    }
    return true;
}

}  // namespace lexicon
