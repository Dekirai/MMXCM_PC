// The display's refreshes as the ends of the waits for them show them (a swap with VSync returns at one):
// when the next ones come. All times in performance counter ticks.
#pragma once

#include "common/types.h"

class RefreshClock {
public:
    // Starts again: no refresh is known. step: the time between two of them, by the display's mode.
    void restart(double step, double now);
    double step() const { return m_step; }
    // The refresh the next picture is shown at.
    double next() const { return m_next; }
    // The picture for next() was shown: its wait ended at `now` after `waited`. Returns the refreshes that
    // went by without it.
    int returned(double now, double waited);
    // Whether the last wait ended at a refresh as known (the ends of waits for the display all do).
    bool in_phase() const { return m_inPhase; }

private:
    void judge_phase(double after);
    void measure_step(double now);

    double m_mode = 0;            // the time between two refreshes by the display's mode ...
    double m_step = 0;            // ... and as measured
    double m_next = 0;
    double m_last = 0;            // the last wait's end (0: the last swap did not wait)
    bool m_locked = false;        // a wait has shown a refresh
    bool m_inPhase = false;
    int m_missed = 0;             // the refreshes the last wait's end said were missed
    double m_after[8] = {};       // how long after a refresh the last waits in a row ended that were not in
    int m_afterCount = 0;         // phase, in steps
    double m_gaps[31] = {};       // the times between the last waits' ends (measure_step)
    int m_gapCount = 0;
};
