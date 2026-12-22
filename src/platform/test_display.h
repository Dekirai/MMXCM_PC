// --test-swap-block HZ[:MS[:MODE[:GPU]]]: a simulated display for hidden windows, which have no VSync:
// the wait of a driver.
#pragma once

#include "common/types.h"

// Waits until the performance counter reaches `until`.
void wait_until(u64 until);

struct TestDisplay {
    double hz = 0.0;       // the refresh rate (0: no simulated display)
    double frameMs = 0.0;  // the time each game frame takes longer
    double gpuMs = 0.0;    // ... and the time the graphics card takes for it
    // MODE 0: VSync forced in the driver, the swap waits; 1: the vsync setting is on; 2 and 3: the same
    // as 1 and 0, but the driver waits in the drawing after the swap; 4: as 1, but the driver takes 3
    // pictures before the swap waits.
    int mode = 0;

    void parse(const char* text);
    bool on() const { return hz > 0.0; }
    bool vsync() const { return mode != 0 && mode != 3; }  // the vsync setting is on
    // The game computes a frame: its additional time.
    void compute_frame();
    // The first drawing after a swap (MODE 2 and 3 wait here).
    void before_drawing() { wait_until(m_until); }
    // Waits until the last picture is on the display, as for a fence after its swap.
    void finish() { if (mode >= 2) wait_until(m_shown[2]); }
    // A swap with this interval has returned from the driver: waits as the display does. Returns when the
    // picture is on the display.
    u64 swapped(int interval);

private:
    u64 m_until = 0;     // (MODE 2 and 3: the refresh the next drawing waits for)
    u64 m_gpuDone = 0;   // when the graphics card is done with the game's frames so far
    u64 m_first = 0;
    u64 m_shown[3] = {};  // the refreshes that show the last pictures
};
extern TestDisplay g_testDisplay;
