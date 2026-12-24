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
//
//   X (pl00, pl07)      no time limit (the charge ends at the Weapon Energy)        nothing to do
//   Zero (pl01)         commands of the D-pad, as many as fit in    6 frames a press in full
//   Spider (pl02)       no time limit (the cards wait)                              nothing to do
//   Massimo (pl03)      107 presses fill all meters, which ends it                  always slower
//   Marino (pl04)       no time limit, three reels to stop at the right symbol      the reels turn slower
//   Cinnamon (pl05)     turns of the C stick, up to 4 a level       8 frames a turn in full (its 8 directions)
//   Axl (pl06)          a way of 8 presses, which ends it                           always slower
//   X's Ultimate Armor (pl08)  three attacks, each again once it is over: slower while one waits for its
//                       button; each starts at most as often as in the original time
//   Zero's Absolute Zero (pl09)  90 frames for each command         15 frames a command in full
//   Final Strike        slower while nobody attacks; its question lasts longer (its seconds count down
//                       from 4.5 or 6)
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
s32 g_volleyTime = 0;          // Ultimate Armor: the whole time, read in the first frame
s32 g_volleyStarts[3] = {};    // ... and how often each attack was started

s32 percent() { return host_config().actionTriggerTime; }

// The clock at 100 / percent of its speed.
s32 slower() {
    g_fraction += 100;
    if (g_fraction < percent()) return 1;
    g_fraction -= percent();
    return 0;
}

// The frames from one start of an Ultimate Armor attack to the next possible one: its sequence (a table
// of eight s16 an entry: the frame, the command, ...) ends with command 49.
s32 volley_length(s32 attack) {
    const u32 seq = mem<u32>(gc<u8>(0x80318B20) + 4 * attack);
    for (u32 e = seq; e < seq + 256u * 16u; e += 16)
        if (mem<s16>(e + 2) == 49) return std::max<s32>(mem<s16>(e), 1);
    return 1;
}

// How often an attack can be started in the original time: with the first frame, then whenever it is over.
s32 volley_most(s32 attack) { return g_volleyTime < 2 ? 0 : 1 + (g_volleyTime - 2) / volley_length(attack); }

bool is_strike(TaskFunc f) {
    return f == pl00_final_strike || f == pl01_final_strike || f == pl02_final_strike || f == pl03_final_strike ||
           f == pl04_final_strike || f == pl05_final_strike || f == pl06_final_strike;
}

// Final Strike: every fighter stands ready (steps 0 and 1 wait for A, later ones attack; a sub weapon
// shot reloads for the frames of its counter).
bool strike_waits() {
    const auto in_pool = [](const task_st* t) {
        const u32 a = reinterpret_cast<u32>(t);
        return a >= kTaskPool && a < kTaskPoolEnd;
    };
    const task_st* const end = reinterpret_cast<const task_st*>(0xFFFFFFFFu);
    int fighters = 0;
    task_st* t = G<task_st>(kTaskPool).next;
    for (int n = 0; n < 256 && in_pool(t) && t->next != end; ++n, t = t->next) {
        if (!is_strike(t->func)) continue;
        const u32 fighter = G<s32>(kBattleWork) + kFighterSize * t->at<u32>(140);
        if (t->mode > 1 || mem<s32>(fighter + 42896) > 0 || mem<s32>(fighter + 42900) > 0) return false;
        ++fighters;
    }
    return fighters > 0;
}

}  // namespace

// disp_at_ready_go: "Ready, Go" before a mini game
void trigger_time_begin() {
    g_waited = g_fraction = g_turns = g_heldNow = g_volleyTime = 0;
    for (s32& n : g_volleyStarts) n = 0;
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
    if (g_volleyTime < time) g_volleyTime = time;
    bool waits = false, left = false;
    for (s32 i = 0; i < 3; ++i) {
        if (g_volleyStarts[i] >= volley_most(i)) continue;
        left = true;
        if (!mem<u32>(running + 4 * i)) waits = true;
    }
    if (!left) return std::max<s32>(time - 7, 1);  // (nothing left to start: the rest of the bar runs out)
    return time + (waits ? slower() : 0);
}

bool trigger_time_volley_start(s32 attack) {
    if (percent() <= 100) return true;
    if (g_volleyStarts[attack] >= volley_most(attack)) return false;
    ++g_volleyStarts[attack];
    return true;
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
    if (percent() <= 100) return 0;
    return trigger_time_hold(!strike_waits(), 2);
}

s32 trigger_time_frames(s32 frames) { return percent() <= 100 ? frames : frames * percent() / 100; }
