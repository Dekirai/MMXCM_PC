// More time for the timed presses of the Action Triggers and the Final Strike (action_trigger_time:
// off, 1.5 or 2 times), for players who find them too fast. work/tools/fixups.py inserts the calls into
// the translated code (its HOOKS list).
//
// The game's timers keep their lengths, so every time bar and all that is worked out from them stays
// right: the clock only skips some frames. trigger_time_hold returns what a mini game adds to its timer
// before it takes a frame off: 0, or 1 for a frame that does not count (every second one at 2 times,
// every third one at 1.5 times).
//
// The help makes the best result easier to reach, it never raises it. Where presses are limited by the
// time alone, the clock only slows down while the game waits for the next press: the first frames after
// a press count in full, as many as a quick player needs, so such a player gets the original time.
// Where three things run side by side, each has its own share of the time (side_by_side).
//
//   X (pl00, pl07)      no time limit (the charge ends at the Weapon Energy)        nothing to do
//   Zero (pl01)         commands of the D-pad, as many as fit in    6 frames a press in full, and the
//                       30 frames after a command in which the game takes no press
//   Spider (pl02)       no time limit (the cards wait)                              nothing to do
//   Massimo (pl03)      107 presses fill all meters, which ends it                  always slower
//   Marino (pl04)       no time limit, three reels to stop at the right symbol      the reels turn slower
//   Cinnamon (pl05)     turns of the C stick, up to 4 a level       8 frames a turn in full (its 8 directions)
//   Axl (pl06)          a way of 8 presses, which ends it                           always slower
//   X's Ultimate Armor (pl08)  three attacks side by side, each again once it is over
//   Zero's Absolute Zero (pl09)  90 frames for each command         15 frames a command in full
//   Final Strike        three fighters side by side; its question lasts longer (its seconds count down from
//                       4.5 or 6)
//
// With the option off every function returns the original value before anything else, so the game's
// state is bit-identical. Nothing is kept from one frame to the next but the counters below, which a
// change of the option in the middle does not upset.
#include "game/battle/battle.h"

#include <algorithm>

#include "platform/host.h"

namespace {

constexpr u32 kTaskPool = 0x80481678u;  // gclib.cpp g_taskPool
constexpr u32 kTaskPoolEnd = kTaskPool + 256u * sizeof(task_st);
constexpr u32 kBattleWork = 0x805ABDF8u;  // -> _BATTLE_WORK
constexpr s32 kFighterSize = 43896;

s32 g_waited = 0;    // frames since the last press
s32 g_fraction = 0;  // the part of a frame the clock has collected, in percent
s32 g_turns = 0;     // Cinnamon's turns so far
s32 g_heldNow = 0;   // Absolute Zero: this frame's command window was held

// Ultimate Armor and Final Strike (side_by_side)
struct Side {
    s32 time = -1;        // the timer as the last frame left it
    bool busy[3] = {};    // who was at work in the last frame
    s32 behind[4] = {};   // how many frames each clock is behind the timer
};
Side g_side;

s32 percent() { return host_config().actionTriggerTime; }

// The clock at 100 / percent of its speed.
s32 slower() {
    g_fraction += 100;
    if (g_fraction < percent()) return 1;
    g_fraction -= percent();
    return 0;
}

// Three attacks or fighters that work side by side, each again as soon as it is done. Each has a clock for
// the frames in which it is at work and the first one after that (a perfect press comes right there); a
// fourth clock runs through every frame at 100 / percent of the speed. The timer goes with the clock that
// is furthest. So nobody works longer than in the original time, which keeps the best result, every press
// counts until the bar is empty, and whoever leaves long gaps gets the whole longer time.
s32 side_by_side(s32 time, const bool (&busy)[3]) {
    const bool first = time != g_side.time;  // (another one, or the option was off for a while)
    if (first) {
        g_side = {};
        g_fraction = 0;
    }
    bool ticks[4];
    for (int i = 0; i < 3; ++i) {
        ticks[i] = first || busy[i] || g_side.busy[i];
        g_side.busy[i] = busy[i];
    }
    ticks[3] = !slower();
    bool counts = false;
    for (int i = 0; i < 4; ++i) counts |= ticks[i] && !g_side.behind[i];
    for (int i = 0; i < 4; ++i) g_side.behind[i] += counts - ticks[i];
    g_side.time = time - counts;
    return counts ? 0 : 1;
}

bool is_strike(TaskFunc f) {
    return f == pl00_final_strike || f == pl01_final_strike || f == pl02_final_strike || f == pl03_final_strike ||
           f == pl04_final_strike || f == pl05_final_strike || f == pl06_final_strike;
}

// Final Strike: who attacks. Each fighter waits for A at his place (steps 0 and 1) or, having come close to
// strike (Zero, Massimo, Marino, X's and Zero's armours), beside the enemy (step 4); in the other steps he
// attacks or is on his way. A sub weapon that reloads counts for all three.
void strike_busy(bool (&busy)[3]) {
    const auto in_pool = [](const task_st* t) {
        const u32 a = reinterpret_cast<u32>(t);
        return a >= kTaskPool && a < kTaskPoolEnd;
    };
    const task_st* const end = reinterpret_cast<const task_st*>(0xFFFFFFFFu);
    bool any = false, reloads = false;
    task_st* t = G<task_st>(kTaskPool).next;
    for (int n = 0; n < 256 && in_pool(t) && t->next != end; ++n, t = t->next) {
        const u32 who = t->at<u32>(140);
        if (!is_strike(t->func) || who > 2) continue;
        any = true;
        const u32 fighter = G<s32>(kBattleWork) + kFighterSize * who;
        busy[who] = t->mode > 1 && t->mode != 4;
        reloads |= mem<s32>(fighter + 42896) > 0 || mem<s32>(fighter + 42900) > 0;
    }
    if (!any || reloads) busy[0] = busy[1] = busy[2] = true;
}

}  // namespace

// disp_at_ready_go: "Ready, Go" before a mini game
void trigger_time_begin() {
    g_waited = g_fraction = g_turns = g_heldNow = 0;
    g_side = {};
}

s32 trigger_time_hold(bool pressed, s32 quick) {
    if (percent() <= 100) return 0;
    g_waited = pressed ? 0 : g_waited + 1;
    return g_waited < quick ? 0 : slower();
}

s32 trigger_time_turn(s32 turns) {
    if (percent() <= 100) return 0;
    const bool turned = turns != g_turns;
    g_turns = turns;
    return trigger_time_hold(turned, 8);
}

void trigger_time_reels(u32 speeds) {
    if (percent() <= 100) return;
    for (int i = 0; i < 3; ++i) {
        const u32 at = speeds + 2 * i;  // (the turn of a reel in a frame, 65536 a full one)
        mem<u16>(at) = static_cast<u16>(std::max<s32>(mem<u16>(at) * 100 / percent(), 1));
    }
}

s32 trigger_time_volley(s32 time, u32 running) {
    if (percent() <= 100 || time <= 0) return time;
    const bool busy[3] = {mem<u32>(running) != 0, mem<u32>(running + 4) != 0, mem<u32>(running + 8) != 0};
    return time + side_by_side(time, busy);
}

s32 trigger_time_command(s32 window) {
    if (percent() <= 100) return 0;
    if (window >= 90) g_waited = 0;  // (a new command)
    return g_heldNow = trigger_time_hold(false, 15);
}

s32 trigger_time_command_held() {
    const s32 held = g_heldNow;
    g_heldNow = 0;
    return held;
}

s32 trigger_time_strike() {
    const s32 time = percent() <= 100 ? 0 : mem<s32>(G<s32>(kBattleWork) + 1937828);
    if (time <= 0) return 0;
    bool busy[3] = {};
    strike_busy(busy);
    return side_by_side(time, busy);
}

s32 trigger_time_frames(s32 frames) { return percent() <= 100 ? frames : frames * percent() / 100; }
