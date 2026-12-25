// Boss rush (bossrush.h).
//
// The bosses and their order come from the game's event battle table (0x803242E8: an event battle
// with a boss slot at +17) and the cutscenes that start them (the demo table at 0x802C3958, each
// demo's next mode at +48/+52): the first story battle against each boss, as the chapters reach
// them. Battle 20 turns into battle 21 within the same fight (battle_event_s04_02_hensin), so it is
// one step; the turn-limited first battle against the last boss (104) and the final one (105) are
// two. The rematches (98..102) and the secret boss (103) are not story bosses.
//
// A battle is followed through the battle core task (prio 0x24200001) like achievements.cpp does:
// its function battle_event_die is a loss (battle_core_init right after it: the game's retry),
// battle_event_boss_out / _result_fin / _fin / _s08_01 / _s10_09 end it (a win unless the whole
// party fell). The time of a boss counts the game frames from the battle's start to that point,
// without the game's own pause (battle_pause); a paused host runs no frames at all.
#include "platform/bossrush.h"

#include "common/log.h"
#include "game/battle/battle.h"
#include "game/game.h"
#include "game/mdlware.h"
#include "game/memory.h"
#include "game/sound.h"
#include "game/subsystems.h"
#include "platform/achievements.h"
#include "platform/challenge.h"
#include "platform/cheats.h"
#include "platform/difficulty.h"
#include "platform/discord_presence.h"
#include "platform/host.h"
#include "platform/menu_ui.h"
#include "platform/mini_json.h"
#include "platform/new_game_plus.h"
#include "platform/overlay.h"
#include "platform/quicksave.h"
#include "platform/randomizer.h"
#include "platform/run_code.h"
#include "platform/settings.h"

#include <SDL3/SDL.h>
#include <imgui.h>

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <map>
#include <string>
#include <vector>

namespace bossrush {
namespace {

using mini_json::Value;

constexpr u32 kMasterSize = 0x1898;  // the master work area, as set_load_data copies it
constexpr u32 kTaskPool = 0x80481678u;
constexpr u32 kTaskPoolEnd = kTaskPool + 256u * sizeof(task_st);
constexpr u32 kBattleWork = 0x805ABDF8u;
constexpr u32 kUnitSize = 43896u;

struct Step {
    int battle;   // event battle
    int chapter;  // the story chapter that reaches it
    int second;   // the battle it turns into within the same fight (0: none)
};
const Step kSteps[] = {
    {2, 1, 0},   {3, 2, 0},   {10, 2, 0},  {16, 3, 0},  {20, 4, 21}, {68, 5, 0},
    {74, 6, 0},  {73, 6, 0},  {78, 6, 0},  {81, 7, 0},  {82, 8, 0},  {87, 8, 0},
    {88, 9, 0},  {95, 9, 0},  {96, 9, 0},  {97, 10, 0}, {104, 10, 0}, {105, 10, 0},
};
constexpr int kStepCount = static_cast<int>(sizeof(kSteps) / sizeof(kSteps[0]));

std::string step_name(int step) {
    const Step& s = kSteps[step];
    std::string name = discord_presence::event_boss(s.battle);
    if (s.second) {
        const std::string second = discord_presence::event_boss(s.second);
        if (!second.empty() && second != name) name = name.empty() ? second : name + " / " + second;
    }
    if (name.empty()) name = "Boss of battle " + std::to_string(s.battle);
    return name;
}

// A step's name in lists of every boss (the Extras tab): the game's name once the player has met
// that boss (beaten in a boss rush before, behind the chosen slot's save, or seen in the story as
// far as the statistics know), until then only its chapter, so the list tells nothing of the story
// ahead.
std::string listed_name(int step, bool known) {
    if (known) return step_name(step);
    const int chapter = kSteps[step].chapter;
    return chapter >= 10 ? "Boss of the final chapter" : "Boss of chapter " + std::to_string(chapter);
}

std::string bosses_text(size_t n) { return std::to_string(n) + (n == 1 ? " boss" : " bosses"); }

std::string time_text(u32 frames) {
    const double seconds = frames / 59.94;
    const unsigned total = static_cast<unsigned>(seconds);
    const unsigned cs = static_cast<unsigned>((seconds - total) * 100.0);
    char buf[40];
    if (total >= 3600) std::snprintf(buf, sizeof(buf), "%u:%02u:%02u.%02u", total / 3600, total / 60 % 60, total % 60, cs);
    else std::snprintf(buf, sizeof(buf), "%u:%02u.%02u", total / 60, total % 60, cs);
    return buf;
}

// ---------------------------------------------------------------- the run

enum class State { kIdle, kRequested, kStarting, kRunning, kReturning, kResults };

struct Options {
    int slot = quicksave::kQuick;
    bool heal = true;
    bool all = false;      // test: every boss, whatever the slot's chapter
    bool autoWin = false;  // test: the enemies keep 1 life energy, so one hit defeats them
    int count = 0;         // test: only the first bosses of the list (0: all)
};

struct Run {
    Options opt;
    std::vector<int> steps;  // indices into kSteps
    size_t current = 0;
    std::vector<u32> splits;
    u32 frames = 0;  // the current boss
    bool sawCore = false, decided = false, won = false, lost = false;
    bool transition = false;  // the battle's opening transition (conline) was made
    TaskFunc lastFunc = nullptr;
    int retries = 0;
    std::string summary;  // the slot's summary line (chapter, place, play time)
    s32 chapter = 0;
    bool finished = false, aborted = false;
    bool sawGamemain = false;  // the game got there (a title without it afterwards: a reset)
    bool inGame = false;       // gamemain runs right now (the timer shows only then)
    std::vector<u8> snapshot;  // the master work area before the rush
    std::vector<bool> newBest;
    bool newBestTotal = false;
    u32 previousBestTotal = 0;
    // The difficulty changed the fights (difficulty::fights_original false) at some point of the
    // run: its times are not kept as best times.
    bool notOriginal = false;
    // ... and made them easier (difficulty::fights_not_easier false): the run counts for no
    // achievement either.
    bool easier = false;
    // More time for the presses of Action Triggers (action_trigger_time) was on at some point of the
    // run: no best times, but the run counts for the achievements.
    bool triggerTime = false;
    // A cheat was on at some point of the run: no best times, and its feats do not count towards
    // the achievements.
    bool cheated = false;
};
// The run counts towards the boss rush achievements.
bool counts_for_achievements(const Run& r) { return !r.cheated && !r.easier; }

State g_state = State::kIdle;
Run g_run;
Options g_pending;
u32 g_since = 0;
bool g_resultsOpen = false;
int g_testFrame = -1;  // --test-bossrush F: requested at frame F
Options g_testOptions;
int g_testPaused = -1;  // frames of the results window in a test run
bool g_canWrite = false;

// best times (save/bossrush.json)
std::map<int, u32> g_best;       // event battle -> frames
std::map<int, u32> g_bestTotal;  // bosses in the run -> frames
double g_runs = 0, g_finished = 0;

std::filesystem::path best_path() { return host_save_dir() / "bossrush.json"; }

void load_best() {
    Value root;
    std::string error;
    if (!mini_json::read_file(best_path(), root, error)) {
        if (!error.empty()) log_warn("boss rush: %s is %s; the best times start over", mini_json::utf8(best_path()).c_str(), error.c_str());
        return;
    }
    if (const Value* b = root.get("best"); b && b->kind == Value::kObject)
        for (const auto& [key, v] : b->o)
            if (v.kind == Value::kNumber && v.n > 0) g_best[std::atoi(key.c_str())] = static_cast<u32>(v.n);
    if (const Value* b = root.get("best_total"); b && b->kind == Value::kObject)
        for (const auto& [key, v] : b->o)
            if (v.kind == Value::kNumber && v.n > 0) g_bestTotal[std::atoi(key.c_str())] = static_cast<u32>(v.n);
    g_runs = root.num("runs");
    g_finished = root.num("finished");
}

void save_best() {
    if (!g_canWrite) return;
    mini_json::Writer w;
    w.begin_object();
    w.number("version", 1);
    w.string("game", "GXRP08");
    w.number("runs", g_runs);
    w.number("finished", g_finished);
    w.begin_object("best");
    for (const auto& [battle, frames] : g_best) w.number(std::to_string(battle).c_str(), frames);
    w.end_object();
    w.begin_object("best_total");
    for (const auto& [count, frames] : g_bestTotal) w.number(std::to_string(count).c_str(), frames);
    w.end_object();
    w.end_object();
    std::string error;
    if (!mini_json::write_file(best_path(), w.text, error))
        log_warn("boss rush: cannot write %s: %s", mini_json::utf8(best_path()).c_str(), error.c_str());
}

struct Tasks {
    task_st* gamemain = nullptr;
    task_st* core = nullptr;
    bool title = false;
};

Tasks scan_tasks() {
    Tasks r;
    const auto in_pool = [](const task_st* t) {
        const std::uintptr_t a = reinterpret_cast<std::uintptr_t>(t);
        return a >= kTaskPool && a < kTaskPoolEnd;
    };
    const task_st* const end = reinterpret_cast<const task_st*>(static_cast<std::uintptr_t>(0xFFFFFFFFu));
    task_st* t = G<task_st>(kTaskPool).next;
    for (int n = 0; n < 256 && in_pool(t) && t->next != end; ++n, t = t->next) {
        if (t->prio == 0x24000000u) r.gamemain = t;
        else if (t->prio == 0x24200001u) r.core = t;
        if (t->func == title_task) r.title = true;
    }
    return r;
}

// Tests only (--test-bossrush F:win, --test-win): every enemy of the battle on screen keeps at
// most 1 life energy, so the next hit defeats it.
void weaken_enemies(const Tasks& k) {
    const u32 work = static_cast<u32>(G<s32>(kBattleWork));
    if (!k.core || k.core->func != battle_core || !work) return;
    for (u32 i = 3; i < 7; ++i) {
        const u32 u = work + kUnitSize * i;
        if ((mem<u16>(u) & 1) && mem<s32>(u + 336) > 1) mem<s32>(u + 336) = 1;
    }
}

bool end_func(TaskFunc f) {
    return f == battle_event_boss_out || f == battle_event_result_fin || f == battle_event_fin ||
           f == battle_event_s08_01 || f == battle_event_s10_09;
}

// The steps of a run: the bosses of the chapters the slot's save has cleared (g_scenario is the
// chapter being played, so its own bosses may still lie ahead), every one for a cleared game or
// the test switch.
std::vector<int> steps_for(s32 chapter, bool cleared, bool all) {
    std::vector<int> steps;
    for (int i = 0; i < kStepCount; ++i)
        if (all || cleared || kSteps[i].chapter < chapter) steps.push_back(i);
    return steps;
}

struct SlotInfo {
    bool valid = false;
    s32 chapter = 0;
    bool cleared = false;  // the save is of a game cleared before (every boss behind it)
    std::string text, error;
};
SlotInfo slot_info(int slot) {
    SlotInfo s;
    std::vector<u8> master;
    s.valid = quicksave::read_master(static_cast<quicksave::Slot>(slot), master, s.chapter, s.text, s.error);
    if (s.valid && master.size() >= 0x160) {
        // the games cleared (g_word21BC at +0x15C)
        s32 clears = 0;
        std::memcpy(&clears, master.data() + 0x15C, 4);
        s.cleared = clears > 0 && clears < 1000;
    }
    return s;
}

// The chapters a save of `chapter` has cleared, for the Extras tab.
std::string cleared_text(s32 chapter) {
    if (chapter <= 2) return "chapter 1 cleared";
    return "chapters 1 to " + std::to_string(chapter - 1) + " cleared";
}

void reset_battle() {
    g_run.frames = 0;
    g_run.sawCore = false;
    g_run.transition = false;
    g_run.decided = g_run.won = g_run.lost = false;
    g_run.lastFunc = nullptr;
}

void request(const Options& o) {
    g_pending = o;
    g_state = State::kRequested;
    g_since = host_frame_count();
    log_info("boss rush: requested (party from the %s slot, %s between battles)",
             o.slot == quicksave::kAuto ? "autosave" : "quick save", o.heal ? "healing" : "no healing");
}

// The rush is over (all bosses, a loss or a reset): best times, achievements, results.
void conclude() {
    Run& r = g_run;
    const int count = static_cast<int>(r.steps.size());
    const int defeated = static_cast<int>(r.current);
    u32 total = 0;
    for (u32 s : r.splits) total += s;
    r.newBest.assign(r.splits.size(), false);
    if (r.notOriginal) log_info("boss rush: not at normal difficulty, the times are not kept as best times");
    if (r.cheated) log_info("boss rush: a cheat was on, the times are not kept as best times");
    if (r.triggerTime) log_info("boss rush: more time for Action Triggers, the times are not kept as best times");
    const bool keep = !r.notOriginal && !r.cheated && !r.triggerTime;
    for (size_t i = 0; i < r.splits.size() && i < static_cast<size_t>(defeated) && keep; ++i) {
        const int battle = kSteps[r.steps[i]].battle;
        const auto it = g_best.find(battle);
        if (it == g_best.end() || r.splits[i] < it->second) {
            g_best[battle] = r.splits[i];
            r.newBest[i] = true;
        }
    }
    if (r.finished && keep) {
        const auto it = g_bestTotal.find(count);
        r.previousBestTotal = it == g_bestTotal.end() ? 0 : it->second;
        if (it == g_bestTotal.end() || total < it->second) {
            g_bestTotal[count] = total;
            r.newBestTotal = true;
        }
    }
    if (r.finished) g_finished += 1;
    save_best();
    achievements::RushResult a;
    a.bosses = defeated;
    a.listSize = count;
    a.finished = r.finished;
    a.full = count == kStepCount;
    a.healed = r.opt.heal;
    a.retries = r.retries;
    a.frames = total;
    if (counts_for_achievements(r)) achievements::boss_rush_progress(a);
    log_info("boss rush: %s after %d of %s, %s (frame %u)",
             r.finished ? "finished" : r.aborted ? "ended by a reset" : "lost", defeated,
             bosses_text(static_cast<size_t>(count)).c_str(), time_text(total).c_str(), host_frame_count());
    for (size_t i = 0; i < r.splits.size(); ++i)
        log_info("boss rush:   %2zu %-28s %s%s", i + 1, step_name(r.steps[i]).c_str(), time_text(r.splits[i]).c_str(),
                 i < r.newBest.size() && r.newBest[i] ? " (best)" : "");
}

// A CRC-32 of the master work area (the test log shows the state before and after the rush).
u32 master_crc(const u8* p) {
    u32 crc = 0xFFFFFFFFu;
    for (u32 i = 0; i < kMasterSize; ++i) {
        crc ^= p[i];
        for (int k = 0; k < 8; ++k) crc = (crc >> 1) ^ (0xEDB88320u & (0u - (crc & 1u)));
    }
    return ~crc;
}

// The game state from before the rush: set_load_data applies its options (sound mode, effect
// volume, rumble) as a load from the title does, then the copy goes back byte for byte (set_load_data
// also resets a few counters the copy has).
void restore_snapshot() {
    if (g_run.snapshot.size() != kMasterSize) return;
    std::vector<u8> card(0x4000 + kMasterSize);
    std::memcpy(card.data() + 0x4000, g_run.snapshot.data(), kMasterSize);
    set_load_data(card.data());
    std::memcpy(&G<u8>(kMasterWork), g_run.snapshot.data(), kMasterSize);
    log_info("boss rush: the game state from before the rush is back (master work area CRC %08X, before %08X)",
             master_crc(&G<u8>(kMasterWork)), master_crc(g_run.snapshot.data()));
    g_run.snapshot.clear();
}

// The rush is over and the title is up: the game state from before comes back, the story
// statistics count again, the results window opens once the title waits.
void back_at_title() {
    restore_snapshot();
    achievements::set_boss_rush_active(false);
    g_state = State::kResults;
}

// A battle of the rush handed its next mode to gamemain: the next boss, or back to the title.
void battle_over() {
    Run& r = g_run;
    r.splits.push_back(r.frames);
    log_info("boss rush: %s %s in %s (game's next mode %d/%d, frame %u)", step_name(r.steps[r.current]).c_str(),
             r.won ? "defeated" : "lost", time_text(r.frames).c_str(), g_gameMode, g_gameMode2, host_frame_count());
    if (r.won) {
        ++r.current;
        if (r.current < r.steps.size()) {
            if (r.opt.heal) b_pl_recover_bed();  // (the game's own recovery, as at a chapter's end)
            g_gameMode = 8;
            g_gameMode2 = 0x10000000 | kSteps[r.steps[r.current]].battle;
            reset_battle();
            achievements::RushResult a;
            a.bosses = static_cast<int>(r.current);
            a.listSize = static_cast<int>(r.steps.size());
            if (counts_for_achievements(r)) achievements::boss_rush_progress(a);
            return;
        }
        r.finished = true;
    }
    // back to the title as after a game over's Continue (title_return takes it from there)
    g_gameMode = 11;
    g_gameMode2 = -2;
    g_state = State::kReturning;
    g_since = host_frame_count();
    conclude();
}

void running_frame() {
    Run& r = g_run;
    if (!r.notOriginal && !difficulty::fights_original()) {
        r.notOriginal = true;
        log_info("boss rush: difficulty %s (enemy life energy %d %%, damage %d %%): no best times for this run",
                 difficulty::level_name(host_config().difficulty), difficulty::percent(difficulty::kEnemyHp),
                 difficulty::percent(difficulty::kEnemyDamage));
    }
    if (!r.easier && !difficulty::fights_not_easier()) {
        r.easier = true;
        log_info("boss rush: easier than normal difficulty: this run counts for no achievement");
    }
    if (!r.triggerTime && host_config().actionTriggerTime > 100) {
        r.triggerTime = true;
        log_info("boss rush: more time for Action Triggers (action_trigger_time) is on: no best times for this run");
    }
    if (!r.cheated && achievements::game_cheated()) {  // (a cheat on, or the saved game was made with one)
        r.cheated = true;
        log_info("boss rush: a cheat is on or the saved game was made with one: no best times for this run");
    }
    const Tasks k = scan_tasks();
    r.inGame = k.gamemain != nullptr;
    if (!k.gamemain) {
        // the game was reset meanwhile (or never got there): the state from before comes back
        if (k.title && (r.sawGamemain || host_frame_count() - g_since > 600)) {
            r.aborted = true;
            if (r.sawCore) r.splits.push_back(r.frames);
            conclude();
            back_at_title();
        }
        return;
    }
    r.sawGamemain = true;
    if (!r.transition && !r.sawCore) {
        // As a cutscene or the field hands over to a battle (demo / field mode 5): the transition
        // task the battle's opening sequence waits for (g_word2090 1, then 2 once it faded out).
        g_word2090 = 0;
        make_conline(k.gamemain);
        r.transition = true;
    }
    if (k.core) {
        r.sawCore = true;
        const TaskFunc func = k.core->func;
        const u32 work = static_cast<u32>(G<s32>(kBattleWork));
        if (r.opt.autoWin) weaken_enemies(k);
        if (r.lost && r.lastFunc == battle_event_die && func == battle_core_init) {
            r.lost = r.decided = false;  // the game's retry: the run goes on, its time counts
            ++r.retries;
            log_info("boss rush: retry %d (frame %u)", r.retries, host_frame_count());
        }
        if (!r.decided && func != battle_pause && func != battle_core_init) ++r.frames;
        if (!r.decided && func != r.lastFunc) {
            if (func == battle_event_die) {
                r.decided = r.lost = true;
            } else if (end_func(func) && work) {
                bool alive = false;
                for (u32 i = 0; i < 3; ++i) {
                    const u32 u = work + kUnitSize * i;
                    alive = alive || ((mem<u16>(u) & 1) && mem<s32>(u + 336) > 0);
                }
                r.decided = true;
                r.won = alive;
                r.lost = !alive;
            }
        }
        r.lastFunc = func;
        return;
    }
    // the battle task handed over its next mode (battle_in_fin): gamemain starts it next frame
    if (r.sawCore && k.gamemain->child_done && k.gamemain->mode == 1) battle_over();
}

// On the way back to the title after the last boss or a loss (g_gameMode 11, g_gameMode2 -2):
// title_return restores the state at the title's load step. A reset on the way (game_task sets
// g_gameMode2 0 and goes through the logo and the movie) never reaches that step, so the state
// comes back as soon as the title is up without gamemain. Never while gamemain runs: that is a
// game (the rush's last battle on its way out, or one started since).
void returning_frame() {
    const Tasks k = scan_tasks();
    if (k.gamemain || !k.title) return;
    if (g_gameMode2 == -2 && !quicksave::title_idle()) return;  // (the load step is next: title_return)
    log_info("boss rush: the title came back without the rush's return (a reset; frame %u)", host_frame_count());
    back_at_title();
}

// ---------------------------------------------------------------- results window

void draw_results(float dpi) {
    const Run& r = g_run;
    const ImGuiIO& io = ImGui::GetIO();
    ImGui::SetNextWindowPos(ImVec2(io.DisplaySize.x * 0.5f, io.DisplaySize.y * 0.5f), ImGuiCond_Always,
                            ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSizeConstraints(ImVec2(460.0f * dpi, 0.0f), ImVec2(io.DisplaySize.x * 0.92f, io.DisplaySize.y * 0.9f));
    ImGui::SetNextWindowFocus();
    const ImGuiWindowFlags flags = ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings |
                                   ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoMove;
    if (ImGui::Begin("Boss rush results###bossrushresults", nullptr, flags)) {
        const ImVec4 gold(0.95f, 0.75f, 0.25f, 1.0f);
        const int count = static_cast<int>(r.steps.size());
        if (r.finished)
            ImGui::TextColored(gold, "%s", count == 1 ? "Finished: 1 boss defeated"
                                                      : ("Finished: all " + bosses_text(count) + " defeated").c_str());
        else if (r.aborted)
            ImGui::TextUnformatted("The boss rush ended: the game was reset.");
        else if (r.current < r.steps.size())
            ImGui::Text("Defeated by %s (boss %d of %d)", step_name(r.steps[r.current]).c_str(),
                        static_cast<int>(r.current) + 1, count);
        ImGui::TextDisabled("Saved game: %s", r.summary.c_str());
        ImGui::TextDisabled("%s", r.opt.heal ? "Healed between battles" : "No healing between battles");
        if (r.retries) ImGui::TextDisabled("Retries used: %d", r.retries);
        if (ImGui::BeginTable("splits", 4, ImGuiTableFlags_RowBg | ImGuiTableFlags_SizingStretchProp)) {
            ImGui::TableSetupColumn("#", ImGuiTableColumnFlags_WidthFixed, 28.0f * dpi);
            ImGui::TableSetupColumn("Boss", ImGuiTableColumnFlags_WidthStretch, 1.6f);
            ImGui::TableSetupColumn("Time", ImGuiTableColumnFlags_WidthStretch, 0.7f);
            ImGui::TableSetupColumn("Best", ImGuiTableColumnFlags_WidthStretch, 0.7f);
            ImGui::TableHeadersRow();
            u32 total = 0;
            for (size_t i = 0; i < r.splits.size(); ++i) {
                total += r.splits[i];
                const bool defeated = i < r.current;
                ImGui::TableNextRow();
                ImGui::TableSetColumnIndex(0);
                ImGui::Text("%zu", i + 1);
                ImGui::TableSetColumnIndex(1);
                ImGui::TextUnformatted(step_name(r.steps[i]).c_str());
                ImGui::TableSetColumnIndex(2);
                if (defeated) ImGui::TextUnformatted(time_text(r.splits[i]).c_str());
                else ImGui::TextDisabled("%s (lost)", time_text(r.splits[i]).c_str());
                ImGui::TableSetColumnIndex(3);
                const auto it = g_best.find(kSteps[r.steps[i]].battle);
                if (i < r.newBest.size() && r.newBest[i]) ImGui::TextColored(gold, "New best");
                else if (it != g_best.end()) ImGui::TextDisabled("%s", time_text(it->second).c_str());
            }
            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(1);
            ImGui::TextUnformatted("Total");
            ImGui::TableSetColumnIndex(2);
            ImGui::TextUnformatted(time_text(total).c_str());
            ImGui::TableSetColumnIndex(3);
            if (r.newBestTotal) ImGui::TextColored(gold, "New best");
            else if (const auto it = g_bestTotal.find(count); it != g_bestTotal.end())
                ImGui::TextDisabled("%s", time_text(it->second).c_str());
            ImGui::EndTable();
        }
        ImGui::TextDisabled("Battle time only: from each battle's start to its last blow, without pauses.");
        if (r.easier)
            ImGui::TextColored(menu_ui::kWarnColor, "Easier than Normal: these times are not kept as best times and "
                                                    "the run unlocks no achievements.");
        else if (r.notOriginal)
            ImGui::TextColored(menu_ui::kWarnColor, "Not at Normal difficulty: these times are not kept as best times.");
        if (r.triggerTime)
            ImGui::TextColored(menu_ui::kWarnColor, "More time for Action Triggers was on: these times are not kept "
                                                    "as best times.");
        if (r.cheated)
            ImGui::TextColored(menu_ui::kWarnColor, "A cheat was on, or the saved game was made with one: these "
                                                    "times are not kept as best times and the run unlocks no "
                                                    "achievements.");
        ImGui::Spacing();
        const ImVec2 button(120.0f * dpi, 0.0f);
        if (ImGui::Button("Retry", button)) {
            request(r.opt);
            overlay::request_close();
        }
        ImGui::SetItemTooltip("Starts the same boss rush again.");
        ImGui::SameLine();
        if (ImGui::Button("Close", button)) overlay::request_close();
        ImGui::SetItemTooltip("Esc or the controller's B button close it as well.");
    }
    ImGui::End();
}

void results_closed() { g_resultsOpen = false; }

}  // namespace

// ---------------------------------------------------------------- interface

void init() {
    const HostConfig& c = host_config();
    g_canWrite = !c.automated || c.testBossRush >= 0;
    g_testFrame = c.testBossRush;
    g_testOptions.all = c.testBossRushAll;
    g_testOptions.autoWin = c.testBossRushWin;
    g_testOptions.count = c.testBossRushCount;
    load_best();
    if (g_testFrame >= 0)
        log_info("boss rush: test run at frame %d%s%s", g_testFrame, g_testOptions.all ? ", every boss" : "",
                 g_testOptions.autoWin ? ", enemies at 1 life energy" : "");
}

void frame() {
    const u32 now = host_frame_count();
    if (host_config().testWin >= 0 && now >= static_cast<u32>(host_config().testWin) && g_state != State::kRunning)
        weaken_enemies(scan_tasks());
    if (g_testFrame >= 0 && static_cast<int>(now) >= g_testFrame && g_state == State::kIdle &&
        !quicksave::title_start_blocker()) {
        Options o = g_testOptions;
        o.slot = host_config().bossRushParty;
        o.heal = host_config().bossRushHeal;
        g_testFrame = -1;
        request(o);
    }
    switch (g_state) {
    case State::kRequested:
        if (quicksave::title_ready()) {
            g_state = State::kStarting;
            g_since = now;
        } else if (now - g_since > 300) {
            overlay::notify("Boss rush: only possible on the title screen");
            g_state = State::kIdle;
        }
        break;
    case State::kStarting:
        if (now - g_since > 30) {  // (the title went on without taking it)
            log_warn("boss rush: the title screen did not start it");
            g_state = State::kIdle;
        }
        break;
    case State::kRunning: running_frame(); break;
    case State::kReturning: returning_frame(); break;
    case State::kResults:
        if (overlay::enabled() && !overlay::menu_open() && quicksave::title_idle()) {
            g_resultsOpen = true;
            g_testPaused = host_config().testBossRush >= 0 ? 0 : -1;
            overlay::open_dialog(draw_results, results_closed);
            g_state = State::kIdle;
        } else if (!overlay::enabled()) {
            g_state = State::kIdle;
        }
        break;
    default: break;
    }
}

bool title_start() {
    if (g_state != State::kStarting) return false;
    Run run;
    run.opt = g_pending;
    std::vector<u8> master;
    std::string error;
    if (!quicksave::read_master(static_cast<quicksave::Slot>(run.opt.slot), master, run.chapter, run.summary, error)) {
        overlay::notify("Boss rush: %s", error.empty() ? "there is no saved game in that slot" : error.c_str());
        g_state = State::kIdle;
        return false;
    }
    const SlotInfo info = slot_info(run.opt.slot);
    run.steps = steps_for(info.valid ? info.chapter : run.chapter, info.cleared, run.opt.all);
    if (run.opt.count > 0 && run.steps.size() > static_cast<size_t>(run.opt.count))
        run.steps.resize(static_cast<size_t>(run.opt.count));
    if (run.steps.empty()) {
        log_info("boss rush: the saved game (%s) has not cleared a chapter yet", run.summary.c_str());
        overlay::notify("Boss rush: the saved game has not cleared a chapter yet");
        g_state = State::kIdle;
        return false;
    }
    // the state to come back to, then the slot's party as the title's Load applies a save
    run.snapshot.assign(&G<u8>(kMasterWork), &G<u8>(kMasterWork) + kMasterSize);
    log_info("boss rush: master work area before the rush: CRC %08X", master_crc(run.snapshot.data()));
    std::vector<u8> card(0x4000 + kMasterSize);
    std::memcpy(card.data() + 0x4000, master.data(), kMasterSize);
    heya_status_init();
    set_load_data(card.data());
    if (randomizer::boss_rush_started())  // (a randomized slot's tables are not the rush's)
        ngplus::fit_force_metals();       // (its Force Metals weighed and gave something else)
    challenge::boss_rush_started();   // (nor are a challenge run's rules)
    run_code::boss_rush_started();
    g_gameMode = 8;
    g_gameMode2 = 0x10000000 | kSteps[run.steps[0]].battle;
    g_run = std::move(run);
    reset_battle();
    g_state = State::kRunning;
    g_since = host_frame_count();
    g_runs += 1;
    achievements::set_boss_rush_active(true);
    Se_On(0, 1, nullptr);  // (the title's choice sound)
    log_info("boss rush: started with %s (saved game: %s; frame %u)", bosses_text(g_run.steps.size()).c_str(),
             g_run.summary.c_str(), host_frame_count());
    overlay::notify("Boss rush: %s", bosses_text(g_run.steps.size()).c_str());
    return true;
}

bool title_return() {
    if (g_state != State::kReturning) return false;
    back_at_title();
    log_info("boss rush: back at the title, the game state from before the rush restored (frame %u)",
             host_frame_count());
    return true;
}

bool active() { return g_state == State::kRunning || g_state == State::kReturning; }

bool hud_visible() { return g_state == State::kRunning && g_run.inGame && !g_run.steps.empty(); }

void draw_hud(float dpi) {
    const Run& r = g_run;
    if (r.current >= r.steps.size()) return;
    u32 total = r.frames;
    for (u32 s : r.splits) total += s;
    // top left with the frame rate display's margin, below it while it shows; achievement popups
    // take the top right
    const float pad = 10.0f * dpi;
    const float above = overlay::osd_bottom_left();
    const float top = above > 0.0f ? above + 6.0f * dpi : pad;
    ImGui::SetNextWindowPos(ImVec2(pad, top), ImGuiCond_Always, ImVec2(0.0f, 0.0f));
    ImGui::SetNextWindowBgAlpha(0.55f);
    const ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoInputs |
                                   ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings |
                                   ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoNav;
    if (ImGui::Begin("##bossrushhud", nullptr, flags)) {
        ImGui::TextDisabled("Boss rush %zu/%zu", r.current + 1, r.steps.size());
        ImGui::TextUnformatted(step_name(r.steps[r.current]).c_str());
        ImGui::Text("%s", time_text(r.frames).c_str());
        ImGui::SameLine();
        ImGui::TextDisabled("total %s", time_text(total).c_str());
    }
    ImGui::End();
}

void draw_extras() {
    using namespace menu_ui;
    HostConfig& c = host_config();
    // (the slot file is read again at most once a second while the menu shows it)
    static SlotInfo info;
    static int infoSlot = -1;
    static u64 infoTicks = 0;
    if (infoSlot != c.bossRushParty || SDL_GetTicks() - infoTicks > 1000) {
        info = slot_info(c.bossRushParty);
        infoSlot = c.bossRushParty;
        infoTicks = SDL_GetTicks();
    }
    const std::vector<int> steps = info.valid ? steps_for(info.chapter, info.cleared, false) : std::vector<int>();
    if (begin_options("bossrush")) {
        const char* partyTip = "The party, levels, equipment and items the bosses are fought with: those of your quick "
                               "save or your autosave (make one with the quick save key while you walk in the field). "
                               "The memory card is not read or changed.";
        row("Party from", partyTip);
        static const char* const slots[] = {"Quick save slot", "Autosave slot"};
        if (combo("##bossrushparty", c.bossRushParty, slots, 2, partyTip)) settings::changed("boss_rush_party");
        ImGui::TableNextRow();
        ImGui::TableSetColumnIndex(1);
        ImGui::PushTextWrapPos(0.0f);
        if (info.valid) ImGui::TextDisabled("%s", info.text.c_str());
        else ImGui::TextColored(kWarnColor, "%s", info.error.empty() ? "No saved game in this slot yet." : info.error.c_str());
        ImGui::PopTextWrapPos();
        const char* healTip = "Life and weapon energy are refilled after every boss, as by the game's own rest at a "
                              "chapter's end. Off: the damage carries over to the next boss.";
        row("Heal between battles", healTip);
        if (ImGui::Checkbox("##bossrushheal", &c.bossRushHeal)) settings::changed("boss_rush_heal");
        tip(healTip);
        const char* bossTip = "The story bosses of the chapters the saved game has cleared, in story order (all of "
                              "them for a cleared game), so the rush never shows a boss the save has not reached.";
        row("Bosses", bossTip);
        if (!info.valid) ImGui::TextDisabled("-");
        else if (info.cleared) ImGui::TextWrapped("All %d story bosses (a cleared game)", kStepCount);
        else if (steps.empty()) ImGui::TextWrapped("None yet: the saved game has not cleared a chapter.");
        else
            ImGui::TextWrapped("%zu of %d story bosses (%s)", steps.size(), kStepCount, cleared_text(info.chapter).c_str());
        tip(bossTip);
        std::string blocker;
        if (active()) blocker = "A boss rush is running.";
        else if (!info.valid)  // (the line under "Party from" says what is wrong with a save that is there)
            blocker = info.error.empty() ? "It needs a saved game in the chosen slot."
                                         : "The saved game in the chosen slot cannot be used.";
        else if (steps.empty()) blocker = "The saved game has not cleared a chapter yet.";
        else if (const char* why = quicksave::title_start_blocker()) blocker = why;
        row("", nullptr);
        ImGui::BeginDisabled(!blocker.empty());
        if (ImGui::Button("Start boss rush")) {
            Options o;
            o.slot = c.bossRushParty;
            o.heal = c.bossRushHeal;
            request(o);
            overlay::request_close();
        }
        ImGui::EndDisabled();
        if (!blocker.empty()) {
            // (a line of its own below the button, wrapped at the column's edge)
            ImGui::PushTextWrapPos(0.0f);
            ImGui::TextDisabled("%s", blocker.c_str());
            ImGui::PopTextWrapPos();
        }
        ImGui::EndTable();
    }
    ImGui::PushTextWrapPos(0.0f);
    ImGui::TextDisabled("Each boss is fought as in the story, with the game's result screen and its retry after a "
                        "loss. Giving up ends the run. Afterwards the title screen comes back; nothing of the run "
                        "reaches your memory card, your quick saves or your story.");
    if (!difficulty::fights_original())
        ImGui::TextColored(kWarnColor, "Difficulty: %s. Best times are only kept at Normal difficulty (enemy life "
                           "energy and damage at 100 %%; Gameplay, Difficulty).%s",
                           difficulty::level_name(c.difficulty),
                           difficulty::fights_not_easier() ? "" : " Easier fights unlock no achievements either.");
    if (c.actionTriggerTime > 100)
        ImGui::TextColored(kWarnColor, "More time for Action Triggers is on (Graphics, Accessibility): a boss rush "
                           "keeps no best times while it is on.");
    if (cheats::active())
        ImGui::TextColored(kWarnColor, "A cheat is on (Cheats tab): a boss rush keeps no best times and unlocks no "
                           "achievements while any cheat is on.");
    ImGui::PopTextWrapPos();

    if (ImGui::BeginTable("bossrushbest", 3, ImGuiTableFlags_RowBg | ImGuiTableFlags_SizingStretchProp)) {
        ImGui::TableSetupColumn("#", ImGuiTableColumnFlags_WidthFixed, 28.0f * dpi);
        ImGui::TableSetupColumn("Boss", ImGuiTableColumnFlags_WidthStretch, 1.6f);
        ImGui::TableSetupColumn("Best time", ImGuiTableColumnFlags_WidthStretch, 0.7f);
        ImGui::TableHeadersRow();
        for (int i = 0; i < kStepCount; ++i) {
            const auto it = g_best.find(kSteps[i].battle);
            const bool known = it != g_best.end() || std::find(steps.begin(), steps.end(), i) != steps.end() ||
                               achievements::story_boss_seen(kSteps[i].battle, kSteps[i].chapter);
            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0);
            ImGui::Text("%d", i + 1);
            ImGui::TableSetColumnIndex(1);
            if (known) ImGui::TextUnformatted(listed_name(i, true).c_str());
            else ImGui::TextDisabled("%s", listed_name(i, false).c_str());
            ImGui::TableSetColumnIndex(2);
            if (it != g_best.end()) ImGui::TextUnformatted(time_text(it->second).c_str());
            else ImGui::TextDisabled("-");
        }
        for (const auto& [count, frames] : g_bestTotal) {
            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(1);
            ImGui::Text("Total, %s", bosses_text(static_cast<size_t>(count)).c_str());
            ImGui::TableSetColumnIndex(2);
            ImGui::TextUnformatted(time_text(frames).c_str());
        }
        ImGui::EndTable();
    }
    ImGui::TextDisabled("Runs: %.0f started, %.0f finished (save\\bossrush.json).", g_runs, g_finished);
}

void test_paused_frame() {
    if (g_testPaused < 0 || !g_resultsOpen) return;
    const int frame = g_testPaused++;
    if (frame == 8) {
        host_window_shot("bossrush_results.png");
        log_info("test: bossrush_results.png written");
    } else if (frame == 12) {
        overlay::close_menu();
        g_testPaused = -1;
    }
}

}  // namespace bossrush
