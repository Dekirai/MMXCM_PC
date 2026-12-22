// --interp-log FILE: every picture shown with frame interpolation and (in FILE.frames.csv) every game
// frame, kept in memory while the game runs and written at the end.
#pragma once

#include "common/types.h"

#include <string>

namespace picture_log {

// Times in performance counter ticks (0: none).
struct Picture {
    u64 swap = 0;     // its swap started
    u64 back = 0;     // ... and the wait for the display was over
    u64 shown = 0;    // it is on the display (--test-swap-block; else `back`)
    u32 frame = 0;    // game frames before the newest one it shows
    double alpha = 1.0;
    bool blended = false;
    double shows = 0;   // the time on the game frames' time line it shows (0: a frame that is held)
    double input = 0;   // when the controller was read for what it shows (between the two frames' times)
};
struct Frame {
    u32 frame = 0;
    u64 due = 0;    // when the game was to be let go for it
    u64 letGo = 0;  // ... was let go
    u64 done = 0;   // it was complete
    u64 input = 0;  // when the controller was read for it
};

void open(const std::string& path);
bool active();
void add(const Picture& p);
void add(const Frame& f);  // (its CPU time and the sound's counts are added here)
void write();              // (at the end of the run)

}  // namespace picture_log
