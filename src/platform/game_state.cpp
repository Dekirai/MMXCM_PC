// game_state.h: the battle state from the task list and the mode switch.
#include "platform/game_state.h"

#include "game/battle/battle.h"
#include "game/field.h"
#include "game/game.h"
#include "game/memory.h"
#include "game/subsystems.h"

#include <cstdint>

namespace game_state {
namespace {

constexpr u32 kTaskPool = 0x80481678u;  // gclib.cpp g_taskPool: [0] list head, [1] list tail
constexpr u32 kTaskPoolEnd = kTaskPool + 256u * sizeof(task_st);
constexpr u32 kGamemainPrio = 0x24000000u;    // gamemain: in game
constexpr u32 kBattleCorePrio = 0x24200001u;  // make_battle_core's task (no other task has this prio)
constexpr s32 kModeBattle = 8;                // g_gameMode: field encounter or event battle until battle_in_fin

// The tasks during which the player's presses are timed in frames are the Action Triggers (b_act_trg
// starts the acting character's function from the table at 0x8032B8FC; X's and Zero's change to the
// one of the armour form in their first step) and the Final Strike (make_fs_control_task). Their input
// phases: the steps (task +0x18) in which they read the controller, not the intro before them (the
// camera moving in, the mini game's frame sliding in) and not the attack after them. Action Triggers
// (plNN = character id: 0 X, 1 Zero, 2 Spider, 3 Massimo, 4 Marino, 5 Cinnamon, 6 Axl): X waits for A
// (pl00: step 2) and charges while A is held (3), Zero's commands (pl01: 4), Spider's cards (pl02: 3),
// Massimo's gauge (pl03: 3), Marino's presses (pl04: 3), Cinnamon's stick (pl05: 4), Axl's buttons
// (pl06: 4), the armour forms of X (pl07: 2 and 3, pl08: 3) and Zero (pl09: 3, the commands between
// its blows). The Final Strike: target choice and attack presses while its timer runs (step 1; step 2
// counts the results). No other step of these tasks reads the controller, and the steps only go up.
struct InputPhase {
    TaskFunc func;
    s8 from, ends;  // the first step with presses and the first one after them
    // The step before it, for battle_speed's lead-in: it is one frame long, it shows "Ready" and "Go"
    // (disp_at_ready_go), or its camera sequence (b_seq) ends it with the event of this number.
    enum Before : s8 { kOneFrame = -2, kReadyGo = -1, kEvent1 = 1, kEvent2 = 2 } before;
};
const InputPhase kInputPhases[] = {
    {pl00_act_trg, 2, 4, InputPhase::kEvent1},  {pl01_act_trg, 4, 5, InputPhase::kReadyGo},
    {pl02_act_trg, 3, 4, InputPhase::kEvent2},  {pl03_act_trg, 3, 4, InputPhase::kReadyGo},
    {pl04_act_trg, 3, 4, InputPhase::kEvent2},  {pl05_act_trg, 4, 5, InputPhase::kReadyGo},
    {pl06_act_trg, 4, 5, InputPhase::kReadyGo}, {pl07_act_trg, 2, 4, InputPhase::kEvent1},
    {pl08_act_trg, 3, 4, InputPhase::kReadyGo}, {pl09_act_trg, 3, 4, InputPhase::kReadyGo},
    {b_final_strike, 1, 2, InputPhase::kOneFrame}};

constexpr int kLeadIn = 30;  // frames of an event's lead-in (about the time "Go" stays: 32 frames)
constexpr u32 kBattleWork = 0x805ABDF8u;  // -> _BATTLE_WORK
constexpr u32 kStrikeTimer = 1937828u;    // ... Final Strike: the frames left for its presses

bool in_pool(const task_st* t) {
    const std::uintptr_t a = reinterpret_cast<std::uintptr_t>(t);
    return a >= kTaskPool && a < kTaskPoolEnd;
}
const task_st* const kListEnd = reinterpret_cast<const task_st*>(static_cast<std::uintptr_t>(0xFFFFFFFFu));

// The frames until a task's sequence (SEQ_CTRL at +40: its next entry, the frame counter at +132)
// reaches the event `number` (entries of 8 s16: the frame, the command 71 = event, its number);
// a large number when none comes.
int frames_to_event(const task_st* t, int number) {
    constexpr int kNever = 1 << 20;
    const u32 task = reinterpret_cast<u32>(t);
    const u32 entry = mem<u32>(task + 40);
    if (entry < 0x80000000u || entry >= 0x81800000u - 64u * 16u) return kNever;
    for (u32 e = entry; e < entry + 64u * 16u; e += 16) {
        const int frame = mem<s16>(e), command = mem<s16>(e + 2);
        if (frame < 0 || command == 49) break;  // (49: the sequence's end)
        if (command == 71 && mem<s16>(e + 4) == number) return frame - mem<s32>(task + 132);
    }
    return kNever;
}

// battle_speed: the presses of an Action Trigger or a Final Strike, with a short lead-in.
bool timed_presses(const task_st* t, const InputPhase& p) {
    if (t->mode >= p.from && t->mode < p.ends) {
        // (the Final Strike and X's second armour form play their last blows out after their time is
        // up, in the same step: no press counts any more)
        if (p.func == b_final_strike) return mem<s32>(mem<u32>(kBattleWork) + kStrikeTimer) > 0;
        if (p.func == pl08_act_trg) return mem<s32>(reinterpret_cast<u32>(t) + 32) > 0;
        return true;
    }
    if (t->mode != p.from - 1) return false;
    if (p.before == InputPhase::kOneFrame) return true;
    if (p.before == InputPhase::kReadyGo) return mem<u8>(reinterpret_cast<u32>(t) + 28) >= 3;  // "Go"
    return frames_to_event(t, p.before) <= kLeadIn;
}

// The Final Strike's question (b_fs_check) gives 3 seconds, counted in frames and shown on the screen, to
// choose the target and accept with A: it is timed as well, from its fade-in on (steps 0 and 1; from step 2
// on it was let go or timed out and fades out, step 10 is the answer). So is the lead-in of the strike from
// the answer until its task starts: b_atk_post waits for the question (its step 3), loads (4) and starts
// the task (5); it is step 30 of b_player_turn, step 10 of the battle core.
bool strike_coming(const task_st* core, const task_st* question) {
    if (question && question->mode <= 1) return true;
    const u32 work = reinterpret_cast<u32>(core) + 24;
    if (mem<u8>(work) != 10 || mem<u8>(work + 1) != 30) return false;
    if (mem<u8>(work + 2) == 4) return true;
    return mem<u8>(work + 2) == 3 && (question ? question->mode >= 10 : core->child_done == 1);
}

}  // namespace

bool input_phase() {
    const task_st* t = G<task_st>(kTaskPool).next;
    for (int n = 0; n < 256 && in_pool(t) && t->next != kListEnd; ++n, t = t->next) {
        for (const InputPhase& p : kInputPhases)
            if (t->func == p.func && t->mode >= p.from && t->mode < p.ends) return true;
    }
    return false;
}

namespace {
const task_st* gamemain_task() {
    const task_st* t = G<task_st>(kTaskPool).next;
    for (int n = 0; n < 256 && in_pool(t) && t->next != kListEnd; ++n, t = t->next)
        if (t->prio == kGamemainPrio) return t;
    return nullptr;
}
}  // namespace

bool in_game() { return gamemain_task() != nullptr; }

bool story_game() {
    const task_st* t = gamemain_task();
    return t && in_pool(t->parent) && t->parent->func == game_task;
}

bool card_busy() { return (g_resetState & 3) == 1; }

const char* walk_speed_held() { return in_game() && g_gameMode == 7 ? ::walk_speed_held() : nullptr; }

Battle battle() {
    bool gamemain = false, timed = false;
    const task_st* core = nullptr;
    const task_st* question = nullptr;
    const task_st* t = G<task_st>(kTaskPool).next;
    for (int n = 0; n < 256 && in_pool(t) && t->next != kListEnd; ++n, t = t->next) {
        if (t->prio == kBattleCorePrio) core = t;
        if (t->prio == kGamemainPrio) gamemain = true;
        if (t->func == b_fs_check) question = t;
        for (const InputPhase& p : kInputPhases)
            if (t->func == p.func && timed_presses(t, p)) timed = true;
    }
    if (!core && !(gamemain && g_gameMode == kModeBattle)) return Battle::None;
    if (core && !timed) timed = strike_coming(core, question);
    return timed ? Battle::TimedInput : Battle::OnScreen;
}

}  // namespace game_state
