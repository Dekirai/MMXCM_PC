// The built-in cheats and the Cheats tab (cheats.h).
#include "platform/cheats.h"

#include "common/log.h"
#include "game/battle/battle.h"
#include "game/memory.h"
#include "platform/host.h"
#include "platform/menu_ui.h"
#include "platform/overlay.h"
#include "platform/quicksave.h"
#include "platform/settings.h"

#include <imgui.h>

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <string>
#include <vector>

namespace cheats {
namespace {

// ---------------------------------------------------------------- game memory
// The status area (0x804A2C94.., big-endian, saved) and the dispatch records of the MASTER_WORK
// header (native); mem<T> picks the byte order, each field is accessed with the game's own width.
constexpr u32 kZenny = 0x804A2C94;      // s32, cap 9,999,999 (item_add)
constexpr u32 kFmEnergy = 0x804A2C98;   // s32, cap 9,999,999
constexpr u32 kStatus = 0x804A2CA8;     // + 212 * id: s32 level, s32 id, s32 EXP, ...
constexpr u32 kStatusSize = 212;
constexpr u32 kParty = 0x804A3294;      // u8 count, then the character ids
constexpr u32 kTankCount = 0x804A329C;  // u8, max 10
constexpr u32 kTankPieces = 0x804A329D; // u8, 4 make a tank
constexpr u32 kTankEnergy = 0x804A329E; // s16, max 100 x count
constexpr u32 kWeaponList = 0x804A34B8; // 120 x {u16 id, u8 stock, u8 equipped}
constexpr int kWeaponSlots = 120;
constexpr u32 kLevelTable = 0x803282D8; // DOL: + 1980 * id + 20 * level, u32 EXP of that step
constexpr u32 kWeaponIds = 0x802699F0;  // DOL: the 118 weapon ids of the game's debug routine
constexpr int kWeaponIdCount = 118;
constexpr u32 kDispatchState = 0x804A2490;  // u8 per destination: 3 under way
constexpr u32 kDispatchRun = 0x804A2638;    // + 112 * destination: u32 start, s16 minutes
constexpr int kDispatchCount = 8;
constexpr s32 kMaxMoney = 9999999;
const char* const kCharacters[7] = {"X", "Zero", "Spider", "Massimo", "Marino", "Cinnamon", "Axl"};

// ---------------------------------------------------------------- the table

enum class Group { Battle, Rewards, Party, Items, Field, Debug };
const char* const kGroupNames[] = {"Battle", "Rewards", "Party", "Items & money", "Field", "Original debug inputs"};
constexpr int kGroupCount = 6;

enum class Kind {
    Toggle,  // a settings key 0/1
    Value,   // a settings key with a few choices
    Action,  // buttons (one or more choices) that run once
};

// A one-shot action: `choice` is the button pressed; returns the text for the notification.
using ActionFn = std::string (*)(int choice);

struct Def {
    const char* id;  // --cheat / --test-cheat-action name, log
    Group group;
    const char* name;
    const char* description;
    Kind kind;
    const char* key;                     // Toggle / Value: the settings key
    std::vector<const char*> labels;     // Value: the choices shown; Action: the buttons
    std::vector<const char*> values;     // Value: the settings values of the choices
    ActionFn run = nullptr;              // Action
    bool confirm = false;                // Action: asks first (changes the save)
    std::vector<const char*> testNames;  // Action: --test-cheat-action names per button
};

// ---- actions (field only, between two frames)

std::string act_heal(int) {
    b_pl_recover_bed();
    return "the party's life energy, Hyper Mode and sub tanks are full";
}

// The EXP character `id` needs to reach `level` (b_check_lv_up: from level L to L+1 the EXP must
// reach the sum of the table's steps 0..L).
s32 exp_for_level(int id, int level) {
    u32 sum = 0;
    for (int i = 0; i < level; ++i) sum += mem<u32>(kLevelTable + 1980u * static_cast<u32>(id) + 20u * static_cast<u32>(i));
    return static_cast<s32>(std::min<u32>(sum, static_cast<u32>(kMaxMoney)));
}

std::string act_level(int choice) {
    const int count = mem<u8>(kParty);
    std::string text;
    int raised = 0;
    for (int i = 0; i < count && i < 7; ++i) {
        const int id = mem<s8>(kParty + 1 + static_cast<u32>(i));
        if (id < 0 || id > 6) continue;
        const u32 st = kStatus + kStatusSize * static_cast<u32>(id);
        const s32 level = mem<s32>(st);
        if (level < 1 || level > 99 || mem<s32>(st + 4) != id) continue;  // (not set up)
        const int target = choice == 0 ? std::min(99, level + 1) : choice == 1 ? std::min(99, level + 10) : 99;
        if (target <= level) continue;
        const s32 need = exp_for_level(id, target);
        if (mem<s32>(st + 8) < need) mem<s32>(st + 8) = need;
        pl_status_set(id);  // (the game's level-up loop: stats, max LE with Force Metals, LE, Hyper)
        const s32 now = mem<s32>(st);
        log_info("cheats: %s level %d -> %d (EXP %d)", kCharacters[id], level, now, static_cast<s32>(mem<s32>(st + 8)));
        if (now > level) ++raised;
    }
    if (!raised) return "every party member is at level 99 already";
    char buf[64];
    std::snprintf(buf, sizeof(buf), "%d party member%s raised", raised, raised == 1 ? "" : "s");
    return buf;
}

std::string act_sub_tanks(int) {
    mem<u8>(kTankCount) = 10;
    mem<u8>(kTankPieces) = 0;
    mem<s16>(kTankEnergy) = 1000;
    return "10 sub tanks, full";
}

std::string act_zenny(int) {
    mem<s32>(kZenny) = kMaxMoney;
    return "9,999,999 zenny";
}

std::string act_fm_energy(int) {
    mem<s32>(kFmEnergy) = kMaxMoney;
    return "9,999,999 Force Metal Energy";
}

// item_add(code) up to `max` times (it refuses at 9 carried); the number added.
int add_up_to(s32 code, int max) {
    int n = 0;
    while (n < max && item_add(code)) ++n;
    return n;
}

std::string counted(int added, int kinds, const char* what) {
    char buf[96];
    if (!added) std::snprintf(buf, sizeof(buf), "every %s is there already", what);
    else std::snprintf(buf, sizeof(buf), "%d %ss added (%d kinds)", added, what, kinds);
    return buf;
}

// The item kinds 0..3 only: never 4 (special items: sub tank parts, tokens), 7 (key items, story
// flags) or 8 (X's room figures, Data library).
std::string act_items(int) {
    int added = 0, kinds = 0;
    for (int id = 1; id <= 31; ++id) {
        const int n = add_up_to(id, 9);
        added += n;
        kinds += n > 0;
    }
    return counted(added, kinds, "item");
}

std::string act_force_metals(int) {
    int added = 0, kinds = 0;
    for (int id = 1; id <= 92; ++id) {
        const int n = add_up_to(0x20000 | id, 9);
        added += n;
        kinds += n > 0;
    }
    return counted(added, kinds, "Force Metal");
}

// One of each weapon the player does not have yet (each can only be equipped by its owner).
std::string act_weapons(int) {
    int added = 0;
    for (int i = 0; i < kWeaponIdCount; ++i) {
        const s32 id = mem<s16>(kWeaponIds + 2u * static_cast<u32>(i));
        if (id <= 0) continue;
        bool have = false;
        for (int k = 0; k < kWeaponSlots && !have; ++k) {
            const u32 e = kWeaponList + 4u * static_cast<u32>(k);
            have = mem<u16>(e) == id && mem<u8>(e + 2) + mem<u8>(e + 3) > 0;
        }
        if (!have) added += add_up_to(0x10000 | id, 1);
    }
    return counted(added, added, "weapon");
}

std::string act_sub_weapons(int) {
    int added = 0, kinds = 0;
    for (int id = 1; id <= 43; ++id) {
        const int n = add_up_to(0x30000 | id, 9);
        added += n;
        kinds += n > 0;
    }
    return counted(added, kinds, "sub weapon");
}

// The game marks a dispatch back when the dispatch center opens and its minutes of play time have
// passed (make_haken): minutes 0 (as the game's debug page does) is "back" at the next visit.
std::string act_dispatch(int) {
    int n = 0;
    for (int d = 0; d < kDispatchCount; ++d) {
        if (mem<u8>(kDispatchState + static_cast<u32>(d)) != 3) continue;
        mem<s16>(kDispatchRun + 112u * static_cast<u32>(d) + 4) = 0;
        ++n;
    }
    if (!n) return "no team is under way";
    char buf[96];
    std::snprintf(buf, sizeof(buf), "%d team%s back: see the dispatch center", n, n == 1 ? " is" : "s are");
    return buf;
}

const std::vector<Def>& table() {
    static const std::vector<Def> defs = {
        // ---- Party
        {"heal", Group::Party, "Full heal",
         "Life energy, Hyper Mode and sub tanks of the whole party filled up, as a bed does.", Kind::Action, nullptr,
         {"Heal now"}, {}, act_heal, false, {"heal"}},
        {"level", Group::Party, "Party level",
         "Raises every party member's level, as winning the EXP would: stats grow by the game's own tables, life "
         "energy and Hyper Mode are refilled. Members who have not joined yet are not changed.",
         Kind::Action, nullptr, {"+1", "+10", "To 99"}, {}, act_level, true, {"level1", "level10", "level99"}},
        {"sub_tanks", Group::Party, "Max sub tanks", "10 sub tanks (the game's maximum), all full.", Kind::Action,
         nullptr, {"Fill up"}, {}, act_sub_tanks, true, {"sub_tanks"}},
        {"sub_tanks_full", Group::Party, "Sub tanks always full",
         "The sub tanks you have are refilled all the time, in battles and in the field menu.", Kind::Toggle,
         "cheat_sub_tanks_full"},
        // ---- Items & money
        {"zenny", Group::Items, "Max zenny", "Sets the zenny to 9,999,999 (the game's limit).", Kind::Action, nullptr,
         {"Set"}, {}, act_zenny, true, {"zenny"}},
        {"fm_energy", Group::Items, "Max Force Metal Energy",
         "Sets the Force Metal Energy to 9,999,999 (the game's limit), for the Force Metal Generator.", Kind::Action,
         nullptr, {"Set"}, {}, act_fm_energy, true, {"fm_energy"}},
        {"items", Group::Items, "All items",
         "Every item (Cure One, Cure All, ...) up to 9 each, as the game's own debug menu gives them. Key items are "
         "never added or taken.",
         Kind::Action, nullptr, {"Give"}, {}, act_items, true, {"items"}},
        {"force_metals", Group::Items, "All Force Metals",
         "Every Force Metal up to 9 each. The Data library counts them as obtained.", Kind::Action, nullptr, {"Give"},
         {}, act_force_metals, true, {"force_metals"}},
        {"weapons", Group::Items, "All weapons",
         "One of every weapon you do not have yet; each can only be equipped by its owner.", Kind::Action, nullptr,
         {"Give"}, {}, act_weapons, true, {"weapons"}},
        {"sub_weapons", Group::Items, "All sub weapons", "Every sub weapon up to 9 each.", Kind::Action, nullptr,
         {"Give"}, {}, act_sub_weapons, true, {"sub_weapons"}},
        // ---- Field
        {"walk_speed", Group::Field, "Walking speed",
         "Mega Man X walks and runs faster in the field (the dash and scripted walks stay). Random battles still come "
         "after the same distance.",
         Kind::Value, "cheat_walk_speed", {"Original", "1.5x", "2x"}, {"1", "1.5", "2"}},
        {"dispatch", Group::Field, "Dispatches return now",
         "Every team sent from the dispatch center is back the next time you visit it; what they found was decided "
         "when they left.",
         Kind::Action, nullptr, {"Call back"}, {}, act_dispatch, true, {"dispatch"}},
        // ---- the original game's debug inputs
        {"debug_controller2", Group::Debug, "Controller 2 debug",
         "The game still holds its developers' test inputs for a second controller, which the released game never "
         "reads. On: controller 2 reaches them. In battles L held makes every hit take 75 % of the target's life "
         "energy and B held makes every hit critical; in the field R starts a battle and A lets Mega Man X walk "
         "through walls; Start opens debug pages. They can break your save: for testing only.",
         Kind::Toggle, "debug_controller2"},
    };
    return defs;
}

// ---------------------------------------------------------------- state

int g_usedFrames = 0;           // frames a one-shot use still counts as "a cheat is on"
float g_testScroll = -1.0f;     // --test-cheats: the page scrolls to this part of its height
int g_testScrollFrames = 0;
const Def* g_confirm = nullptr;  // the action asking for confirmation
int g_confirmChoice = 0;
bool g_openConfirm = false;
struct TestAction {
    const Def* def;
    int choice;
    std::string name;
    u32 at = 0;             // NAME@F: not before frame F
    bool reported = false;  // its blocker was logged
};
std::vector<TestAction> g_testActions;

// --test-cheat-action: what the cheats change, in the log (before and after each action).
void log_state(const char* when) {
    std::string levels;
    const int count = mem<u8>(kParty);
    for (int i = 0; i < count && i < 7; ++i) {
        const int id = mem<s8>(kParty + 1 + static_cast<u32>(i));
        if (id < 0 || id > 6) continue;
        const u32 st = kStatus + kStatusSize * static_cast<u32>(id);
        char buf[80];
        std::snprintf(buf, sizeof(buf), "%s%s %d (EXP %d, LE %d/%d)", levels.empty() ? "" : ", ", kCharacters[id],
                      static_cast<s32>(mem<s32>(st)), static_cast<s32>(mem<s32>(st + 8)),
                      static_cast<s32>(mem<s32>(st + 12)), static_cast<s32>(mem<s32>(st + 20)));
        levels += buf;
    }
    // the lists {u16 id, u8 stock, u8 equipped}: kinds held and the sum of stock + equipped
    const auto list = [](u32 base, int slots, int& kinds, int& total) {
        kinds = total = 0;
        for (int k = 0; k < slots; ++k) {
            const u32 e = base + 4u * static_cast<u32>(k);
            const int n = mem<u8>(e + 2) + mem<u8>(e + 3);
            if (!n) continue;
            ++kinds;
            total += n;
        }
    };
    int ik, it, fk, ft, wk, wt, sk, st;
    list(0x804A32A8, 32, ik, it);
    list(0x804A3328, 100, fk, ft);
    list(kWeaponList, kWeaponSlots, wk, wt);
    list(0x804A3698, 50, sk, st);
    std::string dispatch;
    for (int d = 0; d < kDispatchCount; ++d) {
        const int s = mem<u8>(kDispatchState + static_cast<u32>(d));
        char buf[24];
        if (s == 3) std::snprintf(buf, sizeof(buf), " %d:under way %dmin", d, static_cast<int>(mem<s16>(kDispatchRun + 112u * static_cast<u32>(d) + 4)));
        else std::snprintf(buf, sizeof(buf), " %d:%d", d, s);
        dispatch += buf;
    }
    const std::string blocker = quicksave::save_blocker();
    log_info("test: cheats state %s (frame %u, %s): zenny %d, Force Metal Energy %d, sub tanks %d (+%d parts, energy %d); "
             "%s; items %d kinds/%d, Force Metals %d/%d, weapons %d/%d, sub weapons %d/%d; dispatch%s; cheat lock %s",
             when, host_frame_count(), blocker.empty() ? "free in the field" : blocker.c_str(),
             static_cast<s32>(mem<s32>(kZenny)), static_cast<s32>(mem<s32>(kFmEnergy)), static_cast<int>(mem<u8>(kTankCount)),
             static_cast<int>(mem<u8>(kTankPieces)), static_cast<int>(mem<s16>(kTankEnergy)), levels.c_str(), ik, it, fk, ft, wk, wt, sk, st,
             dispatch.c_str(), active() ? "on" : "off");
}

bool on(const Def& d) {
    if (d.kind == Kind::Action || !d.key) return false;
    const settings::Def* s = settings::find(d.key);
    return s && settings::get(d.key) != s->defaultValue;
}

// Runs the action now (between two frames); the notification text, or why it cannot run.
bool run_action(const Def& d, int choice, std::string& text) {
    const std::string blocker = quicksave::save_blocker();
    if (!blocker.empty()) {
        text = "not now (" + blocker + ")";
        return false;
    }
    text = d.run(choice);
    note_used(d.id);
    log_info("cheats: %s (%s) at frame %u: %s", d.name, d.labels[static_cast<size_t>(choice)], host_frame_count(),
             text.c_str());
    return true;
}

void draw_confirm_popup() {
    using namespace menu_ui;
    static const char* const kPopup = "Use this cheat?";
    if (g_openConfirm) {
        ImGui::OpenPopup(kPopup);
        g_openConfirm = false;
    }
    if (ImGui::BeginPopupModal(kPopup, nullptr, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings)) {
        if (g_confirm) {
            ImGui::Text("%s: %s", g_confirm->name, g_confirm->labels[static_cast<size_t>(g_confirmChoice)]);
            ImGui::PushTextWrapPos(ImGui::GetFontSize() * 28.0f);
            ImGui::TextDisabled("%s", g_confirm->description);
            ImGui::TextColored(kWarnColor, "This changes your game for good once it is saved, and achievements stop "
                                           "counting in this game. Saving to another slot first keeps the old one.");
            ImGui::PopTextWrapPos();
        }
        if (ImGui::Button("Use it") && g_confirm) {
            std::string text;
            run_action(*g_confirm, g_confirmChoice, text);
            overlay::notify("Cheats: %s", text.c_str());
            g_confirm = nullptr;
            ImGui::CloseCurrentPopup();
        }
        ImGui::SameLine();
        if (ImGui::Button("Cancel") || overlay::cancel_pressed() || !g_confirm) {
            g_confirm = nullptr;
            ImGui::CloseCurrentPopup();
        }
        ImGui::SetItemTooltip("Esc or the controller's B button cancel as well.");
        ImGui::EndPopup();
    }
}

}  // namespace

// ---------------------------------------------------------------- interface

void init() {
    std::string on_list;
    for (const Def& d : table())
        if (on(d)) on_list += std::string(on_list.empty() ? "" : ", ") + d.key + "=" + settings::get(d.key);
    const HostConfig& c = host_config();
    log_info("cheats: %zu built-in cheats, %s%s", table().size(), on_list.empty() ? "none on" : "on: ",
             on_list.c_str());
    if (c.debugController2) log_info("cheats: controller 2 debug inputs on (g_pad[1] is read)");
    std::error_code ec;
    if (std::filesystem::is_directory(host_exe_dir() / "cheats", ec))
        log_info("cheats: the folder cheats/ (code files of older versions) is not used any more");
    // --test-cheat-action F:NAME[,NAME...]
    const std::string& list = c.testCheatActions;
    for (size_t at = 0; at < list.size();) {
        const size_t comma = list.find(',', at);
        std::string name = list.substr(at, comma == std::string::npos ? std::string::npos : comma - at);
        at = comma == std::string::npos ? list.size() : comma + 1;
        u32 from = 0;
        if (const size_t sign = name.find('@'); sign != std::string::npos) {
            from = static_cast<u32>(std::atoi(name.c_str() + sign + 1));
            name.resize(sign);
        }
        bool found = name == "state";  // (only the state in the log)
        if (found) g_testActions.push_back({nullptr, 0, name, from});
        for (const Def& d : table())
            for (size_t k = 0; k < d.testNames.size(); ++k)
                if (name == d.testNames[k]) {
                    g_testActions.push_back({&d, static_cast<int>(k), name, from});
                    found = true;
                }
        if (!found) log_warn("--test-cheat-action: unknown cheat \"%s\"", name.c_str());
    }
}

void run() {
    if (g_usedFrames > 0) --g_usedFrames;
    const HostConfig& c = host_config();
    if (c.cheatSubTanksFull) {
        const u8 count = mem<u8>(kTankCount);
        if (count >= 1 && count <= 10 && mem<s16>(kTankEnergy) != 100 * count) mem<s16>(kTankEnergy) = static_cast<s16>(100 * count);
    }
}

bool active() {
    const HostConfig& c = host_config();
    return g_usedFrames > 0 || c.cheatSubTanksFull || c.cheatWalkSpeed != 100 || c.debugController2;
}

void note_used(const char* what) {
    // a few frames, so achievements::frame() and the boss rush see it after the menu closes; the
    // achievements keep the game marked from then on (g_cheatGame)
    g_usedFrames = 4;
    (void)what;
}

f32 walk_speed(f32 speed) {
    const int p = host_config().cheatWalkSpeed;
    return p == 100 ? speed : speed * static_cast<f32>(p) / 100.0f;
}

void reset() {
    bool any = false;
    for (const Def& d : table())
        if (on(d)) {
            settings::reset(d.key);
            any = true;
        }
    if (any) log_info("cheats: every cheat switched off");
}

bool test_option(const std::string& item, const char*& key, std::string& value) {
    const size_t eq = item.find('=');
    const std::string name = item.substr(0, eq);
    for (const Def& d : table()) {
        if (d.kind == Kind::Action || name != d.id) continue;
        key = d.key;
        value = eq == std::string::npos ? (d.kind == Kind::Toggle ? "1" : d.values.back()) : item.substr(eq + 1);
        return true;
    }
    return false;
}

void test_frame() {
    const HostConfig& c = host_config();
    if (g_testActions.empty() || c.testCheatActionFrame < 0 || host_frame_count() < static_cast<u32>(c.testCheatActionFrame))
        return;
    TestAction& a = g_testActions.front();
    if (host_frame_count() < a.at) return;
    if (!a.def) {
        log_state("now");
        g_testActions.erase(g_testActions.begin());
        return;
    }
    const std::string blocker = quicksave::save_blocker();
    if (!blocker.empty()) {
        if (!a.reported) log_info("test: cheat %s waits: %s (frame %u)", a.name.c_str(), blocker.c_str(), host_frame_count());
        a.reported = true;
        return;
    }
    log_state(("before " + a.name).c_str());
    std::string text;
    run_action(*a.def, a.choice, text);
    log_info("test: cheat %s: %s", a.name.c_str(), text.c_str());
    log_state(("after " + a.name).c_str());
    g_testActions.erase(g_testActions.begin());
}

void test_scroll(float part) {
    g_testScroll = part;
    g_testScrollFrames = 4;
}

void test_confirm(const char* id) {
    g_confirm = nullptr;
    if (!id) return;
    for (const Def& d : table())
        if (std::strcmp(d.id, id) == 0 && d.kind == Kind::Action) {
            g_confirm = &d;
            g_confirmChoice = static_cast<int>(d.labels.size()) - 1;
            g_openConfirm = true;
        }
}

void draw_tab() {
    using namespace menu_ui;
    ImGui::PushTextWrapPos(0.0f);
    ImGui::TextColored(kWarnColor,
                       "Cheats change your game. The buttons change it for good once you save: keep a copy of the save "
                       "folder, or save to another slot first.");
    ImGui::TextColored(kWarnColor,
                       "While any cheat is on, and in a game where one was used until you load a save or start a new "
                       "game with every cheat off, achievements do not unlock and their statistics do not count; a "
                       "boss rush keeps no best times. A save made after a cheat keeps what the cheat changed.");
    ImGui::PopTextWrapPos();
    const HostConfig& cfg = host_config();
    if (cfg.automated && !cfg.testSettings) ImGui::TextDisabled("(Automated run: the remembered cheats are not used.)");
    const std::string blocker = quicksave::save_blocker();

    int onCount = 0;
    for (const Def& d : table()) onCount += on(d);
    ImGui::Spacing();
    ImGui::BeginDisabled(onCount == 0);
    if (ImGui::Button("All off")) reset();
    ImGui::EndDisabled();
    ImGui::SetItemTooltip("Switches every cheat off (the buttons' changes stay).");
    ImGui::SameLine();
    ImGui::AlignTextToFramePadding();
    if (onCount) ImGui::TextColored(kWarnColor, "%d cheat%s on", onCount, onCount == 1 ? "" : "s");
    else ImGui::TextDisabled("No cheat on");
    ImGui::PushTextWrapPos(0.0f);
    if (!blocker.empty())
        ImGui::TextDisabled("The buttons work while Mega Man X walks freely in the field (now: %s).", blocker.c_str());
    else
        ImGui::TextDisabled("The buttons work now (Mega Man X walks freely in the field).");
    ImGui::PopTextWrapPos();

    for (int g = 0; g < kGroupCount; ++g) {
        bool header = false;
        for (const Def& d : table()) {
            if (static_cast<int>(d.group) != g) continue;
            if (!header) {
                ImGui::SeparatorText(kGroupNames[g]);
                header = true;
            }
            ImGui::PushID(d.id);
            if (begin_options("cheat")) {
                row(d.name, d.description);
                switch (d.kind) {
                case Kind::Toggle: {
                    bool value = on(d);
                    if (ImGui::Checkbox("##on", &value)) {
                        settings::set(d.key, value ? "1" : "0");
                        log_info("cheats: %s switched %s", d.name, value ? "on" : "off");
                    }
                    tip(d.description);
                    break;
                }
                case Kind::Value: {
                    const std::string now = settings::get(d.key);
                    int index = 0;
                    for (size_t k = 0; k < d.values.size(); ++k)
                        if (now == d.values[k]) index = static_cast<int>(k);
                    if (combo("##value", index, d.labels.data(), static_cast<int>(d.labels.size()), d.description)) {
                        settings::set(d.key, d.values[static_cast<size_t>(index)]);
                        log_info("cheats: %s set to %s", d.name, d.labels[static_cast<size_t>(index)]);
                    }
                    break;
                }
                case Kind::Action:
                    ImGui::BeginDisabled(!blocker.empty());
                    for (size_t k = 0; k < d.labels.size(); ++k) {
                        if (k) ImGui::SameLine();
                        if (ImGui::Button(d.labels[k])) {
                            if (d.confirm) {
                                g_confirm = &d;
                                g_confirmChoice = static_cast<int>(k);
                                g_openConfirm = true;
                            } else {
                                std::string text;
                                run_action(d, static_cast<int>(k), text);
                                overlay::notify("Cheats: %s", text.c_str());
                            }
                        }
                        if (blocker.empty()) ImGui::SetItemTooltip("%s", d.description);
                    }
                    ImGui::EndDisabled();
                    if (!blocker.empty()) ImGui::SetItemTooltip("Only while Mega Man X walks in the field (now: %s).", blocker.c_str());
                    break;
                }
                ImGui::EndTable();
            }
            ImGui::PopID();
        }
    }
    ImGui::Spacing();
    ImGui::PushTextWrapPos(0.0f);
    ImGui::TextDisabled("Also in the settings (not cheats): Gameplay, Difficulty for no random battles and the enemies' "
                        "strength, EXP and zenny; battle speed, text speed and fast-forward.");
    ImGui::PopTextWrapPos();
    draw_confirm_popup();
    if (g_testScrollFrames > 0) {
        ImGui::SetScrollY(ImGui::GetScrollMaxY() * g_testScroll);
        --g_testScrollFrames;
    }
}

}  // namespace cheats
