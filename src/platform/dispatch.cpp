// dispatch.h: the Mettaur dispatches, read from the game's memory for the Game tab, the field menu's
// Extras page and the notice.
//
// The dispatch center (the haken task, src/game/menu/haken.cpp) keeps its state in the master work
// area, which the port holds in native byte order and which every save carries:
// - the play time, s32 at 0x804A2068: +1 every frame while gamemain runs (60 a second; the pause
//   menu shows it as HH:MM), also in battles, menus and cut scenes; it stops while the port pauses
//   (the settings menu, the pause key, photo mode, the window in the background);
// - the destination states, u8 at 0x804A2490 + d (d 0..7): 0 locked, 1 explored ("no need for
//   further deployment"), 2 available, 3 units on their way, 4 back with results not seen yet;
// - one run record per destination at 0x804A2638 + 112 * d, valid while the state is 3 or 4:
//   +0 u32 the play time when the units left, +4 s16 the duration in minutes, +71 + 2k s8 the unit
//   id of slot k (-1 none). The rest of the record is the outcome, rolled when the units left
//   (failed units, items, zenny, level gains): never read here. The minutes include part of that
//   roll (each failed unit adds 0x802FE220[3 + k]: 5 / 3 / 1 for slot 1 / 2 / 3; haken_data_set).
// The game ends a dispatch only when its dispatch menu opens (make_haken): a destination in state 3
// with (u32)(play time - start) / 3600 >= minutes turns to 4 there. So the time left is
// minutes * 3600 - (u32)(play time - start) frames, and 0 means "back once the menu opens".
// Names: the destinations are namstage 1..8, the units namspitm 240 + id (the unit table at
// 0x802FDFB0 +0), from the dictionaries of common{E,F,G}.arc (discord_presence::game_name).
#include "platform/dispatch.h"

#include "common/log.h"
#include "game/memory.h"
#include "platform/bossrush.h"
#include "platform/discord_presence.h"
#include "platform/game_state.h"
#include "platform/host.h"
#include "platform/menu_ui.h"
#include "platform/overlay.h"
#include "platform/quicksave.h"
#include "platform/settings.h"

#include <imgui.h>

#include <algorithm>
#include <cstdio>
#include <string>

namespace dispatch {
namespace {

using discord_presence::NameList;

constexpr u32 kPlayTime = 0x804A2068u;  // s32, frames
constexpr u32 kStatus = 0x804A2490u;    // u8 per destination
constexpr u32 kRun = 0x804A2638u;       // run record per destination
constexpr u32 kRunSize = 112u;
constexpr u32 kRunStart = 0u;           // u32 play time at the start
constexpr u32 kRunMinutes = 4u;         // s16 duration in minutes
constexpr u32 kRunUnit = 71u;           // s8 unit id of slot k at +71 + 2k
constexpr int kUnits = 24;
constexpr u32 kFramesPerMinute = 3600u;
constexpr int kMaxMinutes = 600;        // plausibility: the game's longest dispatch is 48 + 9 minutes
constexpr int kUnitNames = 240;         // namspitm entry of unit 0
constexpr unsigned kNoticeMs = 6000;

u32 run(int d) { return kRun + kRunSize * static_cast<u32>(d); }

}  // namespace

// (Invalid for values the game never stores)
Entry read(int d, s32 now) {
    Entry e;
    const u8 status = mem<u8>(kStatus + static_cast<u32>(d));
    switch (status) {
    case 0: e.state = State::Locked; return e;
    case 1: e.state = State::Explored; return e;
    case 2: e.state = State::Available; return e;
    case 3:
    case 4: break;
    default: return e;
    }
    const u32 r = run(d);
    for (int k = 0; k < kSlots; ++k) {
        const s8 id = mem<s8>(r + kRunUnit + 2u * static_cast<u32>(k));
        if (id < -1 || id >= kUnits) return e;
        e.units[k] = id;
    }
    if (status == 4) {
        e.state = State::Returned;
        return e;
    }
    const s16 minutes = mem<s16>(r + kRunMinutes);
    if (minutes < 0 || minutes > kMaxMinutes) return e;
    e.start = mem<u32>(r + kRunStart);
    // (the game's own arithmetic: the difference as unsigned)
    const u32 elapsed = static_cast<u32>(now) - e.start;
    const u32 total = static_cast<u32>(minutes) * kFramesPerMinute;
    e.left = elapsed >= total ? 0u : total - elapsed;
    e.state = e.left ? State::Away : State::Over;
    return e;
}

bool readable() { return game_state::in_game() && !bossrush::active(); }

s32 play_time() { return mem<s32>(kPlayTime); }

bool any_away() {
    if (!readable()) return false;
    const s32 now = play_time();
    for (int d = 0; d < kDestinations; ++d)
        if (read(d, now).state == State::Away) return true;
    return false;
}

std::string clock_text(u32 frames, bool roundUp) {
    const u32 s = roundUp ? (frames + 59u) / 60u : frames / 60u;
    char buf[32];
    std::snprintf(buf, sizeof(buf), "%u:%02u:%02u", s / 3600u, s / 60u % 60u, s % 60u);
    return buf;
}

namespace {

int names_language() { return host_config().dispatchNames == 1 ? discord_presence::game_language() : 0; }

std::string destination_name(int d, int lang) {
    std::string n = discord_presence::game_name(NameList::kStages, d + 1, lang);
    if (n.empty() && lang != 0) n = discord_presence::game_name(NameList::kStages, d + 1, 0);
    if (n.empty()) n = "Destination " + std::to_string(d + 1);
    return n;
}

std::string unit_name(int id, int lang) {
    std::string n = discord_presence::game_name(NameList::kSpecialItems, kUnitNames + id, lang);
    if (n.empty() && lang != 0) n = discord_presence::game_name(NameList::kSpecialItems, kUnitNames + id, 0);
    if (n.empty()) n = "Unit " + std::to_string(id + 1);
    return n;
}

std::string units_text(const Entry& e, int lang) {
    std::string s;
    for (const s8 id : e.units) {
        if (id < 0) continue;
        if (!s.empty()) s += ", ";
        s += unit_name(id, lang);
    }
    return s;
}

// ---------------------------------------------------------------- the notice

struct Seen {
    bool away = false;  // on its way at the last frame ...
    u32 start = 0;      // ... with this start
};
Seen g_seen[kDestinations];

void forget() {
    for (Seen& s : g_seen) s = Seen{};
}

// ---------------------------------------------------------------- --test-dispatch

bool g_testBefore = false;  // the picture of the game's own state was taken
u32 g_testAt = 0;          // the frame the fixture was written (0: not yet)
int g_testPaused = -1;     // paused frames of the menu opened for a picture
const char* g_testShot = nullptr;
bool g_testLanguage = false;  // ... then the names in the game's language
u32 g_testNoticeFrame = 0;  // the frame a notice was raised

// The test fixture (test only: it writes game memory, as no played run does): destinations 0..5
// unlocked in every state the tab shows, with the play time of now as their clock.
void write_fixture() {
    const s32 now = mem<s32>(kPlayTime);
    struct Fix {
        u8 status;
        s16 minutes;
        u32 ago;  // frames since the units left
        s8 units[kSlots];
    };
    const Fix fix[kDestinations] = {
        {3, 32, 32u * kFramesPerMinute - 900u, {19, 0, -1}},  // 15 s left: the notice comes in the run
        {3, 28, 600u, {8, 16, 14}},                          // 27:50 left
        {4, 36, 40u * kFramesPerMinute, {4, -1, -1}},        // back, results waiting
        {2, 0, 0u, {-1, -1, -1}},                            // available
        {1, 0, 0u, {-1, -1, -1}},                            // explored
        {3, 36, 36u * kFramesPerMinute, {1, -1, -1}},        // time over (never seen on its way)
        {0, 0, 0u, {-1, -1, -1}},
        {0, 0, 0u, {-1, -1, -1}},
    };
    for (int d = 0; d < kDestinations; ++d) {
        const Fix& f = fix[d];
        mem<u8>(kStatus + static_cast<u32>(d)) = f.status;
        if (f.status != 3 && f.status != 4) continue;
        const u32 r = run(d);
        mem<u32>(r + kRunStart) = static_cast<u32>(now) - f.ago;
        mem<s16>(r + kRunMinutes) = f.minutes;
        for (int k = 0; k < kSlots; ++k) {
            mem<s8>(r + kRunUnit + 2u * static_cast<u32>(k)) = f.units[k];
            // the unit records (0x804A24E8 + 14 * id, +0 s16 status): owned and away
            if (f.units[k] >= 0) mem<s16>(0x804A24E8u + 14u * static_cast<u32>(f.units[k])) = 2;
        }
    }
    log_info("dispatch: test: fixture written at frame %u (play time %d)", host_frame_count(), now);
}

void test_log(const char* what) {
    const s32 now = mem<s32>(kPlayTime);
    std::string list;
    for (int d = 0; d < kDestinations; ++d) {
        const Entry e = read(d, now);
        static const char* const names[] = {"locked", "explored", "available", "away", "over", "returned", "invalid"};
        char buf[64];
        std::snprintf(buf, sizeof(buf), " %d:%s", d, names[static_cast<int>(e.state)]);
        list += buf;
        if (e.state == State::Away) list += "(" + clock_text(e.left, true) + ")";
    }
    log_info("dispatch: test: %s at frame %u, play time %d:%s", what, host_frame_count(), now, list.c_str());
}

void test_open(const char* shot, bool language) {
    test_log(shot);
    overlay::open_menu();
    settings_menu::test_action("game");
    g_testShot = shot;
    g_testLanguage = language;
    g_testPaused = 0;
}

void test_frame() {
    const HostConfig& c = host_config();
    if (c.testDispatch < 0 || !overlay::enabled()) return;
    const u32 frame = host_frame_count();
    if (!g_testAt) {
        // the game's own state first (the menu waits for its picture), then the fixture
        if (frame < static_cast<u32>(c.testDispatch) || !readable()) return;
        if (!g_testBefore) {
            g_testBefore = true;
            test_open("dispatch_before.png", false);
            return;
        }
        write_fixture();
        g_testAt = frame;
        return;
    }
    const u32 r = frame - g_testAt;
    if (r == 2) test_open("dispatch_away.png", false);
    if (r == 602) test_open("dispatch_away_later.png", false);
    if (r == 1000) test_open("dispatch_back.png", true);
    if (g_testNoticeFrame && frame == g_testNoticeFrame + 2) {
        host_window_shot("dispatch_notice.png");
        log_info("test: dispatch_notice.png written");
    }
}

}  // namespace

void frame() {
    test_frame();
    // (only for the notice, which needs the overlay: automated runs read nothing)
    const HostConfig& c = host_config();
    if (!overlay::enabled() || !readable()) {
        forget();
        return;
    }
    const s32 now = mem<s32>(kPlayTime);
    for (int d = 0; d < kDestinations; ++d) {
        const Entry e = read(d, now);
        Seen& s = g_seen[d];
        if (e.state == State::Over && s.away && s.start == e.start && c.dispatchNotify) {
            overlay::notice(kNoticeMs, "Mettaur dispatch: the time at %s is over. Open the dispatch menu at the Hunter Base.",
                            destination_name(d, names_language()).c_str());
            log_info("dispatch: the time at destination %d is over (frame %u, play time %d)", d, host_frame_count(), now);
            if (c.testDispatch >= 0) g_testNoticeFrame = host_frame_count();
        }
        s.away = e.state == State::Away;
        s.start = e.start;
    }
}

// Minutes 0, as the game's own debug page sets them: make_haken then finds the time over. No notice
// follows (the player did it).
int recall() {
    if (!readable()) return 0;
    const s32 now = play_time();
    int n = 0;
    for (int d = 0; d < kDestinations; ++d) {
        if (read(d, now).state != State::Away) continue;
        mem<s16>(run(d) + kRunMinutes) = 0;
        g_seen[d].away = false;
        ++n;
    }
    if (n) log_info("dispatch: %d called back at frame %u (play time %d)", n, host_frame_count(), now);
    return n;
}

void test_paused_frame() {
    if (g_testPaused < 0) return;
    const int frame = g_testPaused++;
    HostConfig& c = host_config();
    if (frame == 8) {
        host_window_shot(g_testShot);
        log_info("test: %s written", g_testShot);
    } else if (frame == 10 && g_testLanguage) {
        c.dispatchNames = 1;
    } else if (frame == 18 && g_testLanguage) {
        host_window_shot("dispatch_game_language.png");
        log_info("test: dispatch_game_language.png written (game language %d)", discord_presence::game_language());
    } else if (frame == (g_testLanguage ? 20 : 10)) {
        c.dispatchNames = 0;
        overlay::close_menu();
        g_testPaused = -1;
    }
}

void draw_tab() {
    using namespace menu_ui;
    HostConfig& c = host_config();
    bool unlocked = false;  // a destination to show
    ImGui::SeparatorText("Mettaur dispatch");
    ImGui::PushTextWrapPos(0.0f);
    if (!readable()) {
        ImGui::TextDisabled(bossrush::active() ? "A boss rush runs: the dispatches of your game show again after it."
                                               : "No game runs: start or load one to see its dispatches.");
    } else {
        const s32 now = mem<s32>(kPlayTime);
        Entry entries[kDestinations];
        bool any = false;
        for (int d = 0; d < kDestinations; ++d) {
            entries[d] = read(d, now);
            any = any || entries[d].state != State::Locked;
        }
        unlocked = any;
        ImGui::Text("Play time %s", clock_text(static_cast<u32>(now < 0 ? 0 : now), false).c_str());
        tip("The game's own clock, as its pause menu shows it.");
        if (!any)
            ImGui::TextDisabled("No destination yet: the dispatch center at the Hunter Base opens later in the story.");
        const int lang = names_language();
        float nameWidth = ImGui::CalcTextSize("Destination").x;
        for (int d = 0; d < kDestinations && any; ++d)
            if (entries[d].state != State::Locked)
                nameWidth = std::max(nameWidth, ImGui::CalcTextSize(destination_name(d, lang).c_str()).x);
        const ImVec4 green(0.45f, 0.85f, 0.45f, 1.0f);
        const ImGuiTableFlags flags = ImGuiTableFlags_SizingStretchProp | ImGuiTableFlags_RowBg |
                                      ImGuiTableFlags_BordersInnerH | ImGuiTableFlags_PadOuterX;
        if (any && ImGui::BeginTable("dispatchlist", 3, flags)) {
            ImGui::TableSetupColumn("Destination", ImGuiTableColumnFlags_WidthFixed, nameWidth + 6.0f * dpi);
            ImGui::TableSetupColumn("Units", ImGuiTableColumnFlags_WidthStretch, 1.0f);
            ImGui::TableSetupColumn("State", ImGuiTableColumnFlags_WidthStretch, 1.25f);
            ImGui::TableHeadersRow();
            for (int d = 0; d < kDestinations; ++d) {
                const Entry& e = entries[d];
                ImGui::TableNextRow();
                ImGui::TableSetColumnIndex(0);
                if (e.state == State::Locked) {
                    ImGui::TextDisabled("???");
                    ImGui::TableSetColumnIndex(2);
                    ImGui::TextDisabled("Locked");
                    tip("This destination opens later in the story.");
                    continue;
                }
                ImGui::TextUnformatted(destination_name(d, lang).c_str());
                ImGui::TableSetColumnIndex(1);
                const std::string units = units_text(e, lang);
                if (!units.empty()) ImGui::TextUnformatted(units.c_str());
                ImGui::TableSetColumnIndex(2);
                switch (e.state) {
                case State::Explored:
                    ImGui::TextDisabled("Explored");
                    tip("Nothing is left to find there: no need for further dispatches.");
                    break;
                case State::Available: ImGui::TextUnformatted("Available"); break;
                case State::Away: ImGui::Text("Away: %s left", clock_text(e.left, true).c_str()); break;
                case State::Over: ImGui::TextColored(green, "Back: open the dispatch menu at the Hunter Base"); break;
                case State::Returned:
                    ImGui::TextColored(green, "Back: the results wait in the dispatch menu");
                    tip("The units came back: open the dispatch menu at the Hunter Base and choose this destination.");
                    break;
                default: ImGui::TextColored(kWarnColor, "Unknown state (changed by another program?)"); break;
                }
            }
            ImGui::EndTable();
        }
        if (any) {
            ImGui::TextDisabled("Timers stop on pause, in this menu and in photo mode. Fast-forward and faster "
                                "battles speed them up. When time runs out, open the dispatch menu at the Hunter Base "
                                "to bring your units back.");
            ImGui::TextDisabled("Units can bring back Sky Room films. Look for stars next to \"Disk\" in the dispatch menu.");
        }
    }
    ImGui::PopTextWrapPos();
    if (unlocked) {
        const bool away = any_away();
        const bool field = quicksave::save_blocker().empty();
        ImGui::BeginDisabled(!away || !field);
        if (ImGui::Button("Units return now")) recall();
        ImGui::EndDisabled();
        if (!away)
            tip("No units are on their way.");
        else if (!field)
            tip("Not now: only while Mega Man X walks in the field. The field menu's Extras, page Dispatched units, has "
                "it too.");
        else
            tip("Ends the wait of every dispatch: the units are back the next time you open the dispatch menu at the "
                "Hunter Base. What they found was decided when they left. No cheat: achievements, challenge badges and "
                "boss rush times keep counting.");
    }
    if (begin_options("dispatchopts")) {
        static const char* const names[] = {"English", "Game language"};
        const char* namesTip = "The language of the destination and unit names: English, or the language the game "
                               "runs in.";
        row("Names", namesTip);
        if (combo("##dispatchnames", c.dispatchNames, names, 2, namesTip)) settings::changed("dispatch_names");
        const char* noticeTip = "A short notice at the bottom left when a dispatch's time is over while you play.";
        row("Notice when back", noticeTip);
        if (ImGui::Checkbox("##dispatchnotify", &c.dispatchNotify)) settings::changed("dispatch_notify");
        tip(noticeTip);
        ImGui::EndTable();
    }
}

void reset_settings() {
    for (const char* key : {"dispatch_names", "dispatch_notify"}) settings::reset(key);
}

}  // namespace dispatch
