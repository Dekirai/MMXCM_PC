// game_state.h: the battle state from the task list and the mode switch.
#include "platform/game_state.h"

#include "game/battle/battle.h"
#include "game/game.h"
#include "game/memory.h"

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

}  // namespace

Battle battle() {
    const auto in_pool = [](const task_st* t) {
        const std::uintptr_t a = reinterpret_cast<std::uintptr_t>(t);
        return a >= kTaskPool && a < kTaskPoolEnd;
    };
    const task_st* const end = reinterpret_cast<const task_st*>(static_cast<std::uintptr_t>(0xFFFFFFFFu));
    bool gamemain = false, core = false, timed = false;
    const task_st* t = G<task_st>(kTaskPool).next;
    for (int n = 0; n < 256 && in_pool(t) && t->next != end; ++n, t = t->next) {
        if (t->prio == kBattleCorePrio) core = true;
        if (t->prio == kGamemainPrio) gamemain = true;
        for (TaskFunc f : kTimedInput)
            if (t->func == f) timed = true;
    }
    if (!core && !(gamemain && g_gameMode == kModeBattle)) return Battle::None;
    return timed ? Battle::TimedInput : Battle::OnScreen;
}

}  // namespace game_state
