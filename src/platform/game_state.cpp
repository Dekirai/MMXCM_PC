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

// The tasks during which the player's presses are timed in frames: the Action Triggers (b_act_trg
// starts the acting character's function from the table at 0x8032B8FC; these tasks never change
// their function) and the Final Strike (make_fs_control_task).
const TaskFunc kTimedInput[] = {pl00_act_trg, pl01_act_trg, pl02_act_trg, pl03_act_trg,  pl04_act_trg,
                                pl05_act_trg, pl06_act_trg, pl07_act_trg, pl08_act_trg,  pl09_act_trg,
                                b_final_strike};

// The input phases of those tasks (frame_interpolation_timed_inputs): the steps (task +0x18) in which
// they read the controller, not the intro before them (the camera moving in, the mini game's frame
// sliding in) and not the attack after them. Action Triggers (plNN = character id: 0 X, 1 Zero,
// 2 Spider, 3 Massimo, 4 Marino, 5 Cinnamon, 6 Axl): X waits for A (pl00: step 2) and charges while
// A is held (3), Zero's commands (pl01: 4), Spider's cards (pl02: 3), Massimo's gauge (pl03: 3),
// Marino's presses (pl04: 3), Cinnamon's stick (pl05: 4), Axl's buttons (pl06: 4), the armour forms
// of X (pl07: 2 and 3, pl08: 3) and Zero (pl09: 3). The Final Strike: target choice and attack
// presses while its timer runs (step 1; step 2 counts the results).
struct InputPhase {
    TaskFunc func;
    s8 from, ends;  // the first step with presses and the first one after them
};
const InputPhase kInputPhases[] = {{pl00_act_trg, 2, 4}, {pl01_act_trg, 4, 5}, {pl02_act_trg, 3, 4},
                                   {pl03_act_trg, 3, 4}, {pl04_act_trg, 3, 4}, {pl05_act_trg, 4, 5},
                                   {pl06_act_trg, 4, 5}, {pl07_act_trg, 2, 4}, {pl08_act_trg, 3, 4},
                                   {pl09_act_trg, 3, 4}, {b_final_strike, 1, 2}};

bool in_pool(const task_st* t) {
    const std::uintptr_t a = reinterpret_cast<std::uintptr_t>(t);
    return a >= kTaskPool && a < kTaskPoolEnd;
}
const task_st* const kListEnd = reinterpret_cast<const task_st*>(static_cast<std::uintptr_t>(0xFFFFFFFFu));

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

const char* walk_speed_held() { return in_game() && g_gameMode == 7 ? ::walk_speed_held() : nullptr; }

Battle battle() {
    bool gamemain = false, core = false, timed = false;
    const task_st* t = G<task_st>(kTaskPool).next;
    for (int n = 0; n < 256 && in_pool(t) && t->next != kListEnd; ++n, t = t->next) {
        if (t->prio == kBattleCorePrio) core = true;
        if (t->prio == kGamemainPrio) gamemain = true;
        for (TaskFunc f : kTimedInput)
            if (t->func == f) timed = true;
    }
    if (!core && !(gamemain && g_gameMode == kModeBattle)) return Battle::None;
    return timed ? Battle::TimedInput : Battle::OnScreen;
}

}  // namespace game_state
