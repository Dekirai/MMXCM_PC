// Frame interpolation with pictures that wait for the display (VSync, set here or forced in the driver): one
// picture for each of its refreshes, all from the main thread.
//
// The refresh the next swap waits for is known (refresh_clock.h), so its picture shows the game's time half a
// refresh before it, and the game is let go, whatever its clock says, right after the last picture that does
// not need its next frame. So the game's frame falls between two refreshes, and it must fit there together with
// the first picture after it. On a PC where it does not, the game would fall behind: then, and where pictures
// turn out not to wait, they go by the game's clock again (host_frame), and this is tried again later.
//
// All times in performance counter ticks.
#pragma once

#include "platform/refresh_clock.h"

class RefreshPacing {
public:
    // Before the wait for the game's next frame: whether its pictures follow the display. step: the time
    // between two refreshes by the display's mode; vsync: the swap interval is set; waits: the last pictures
    // waited (VSync may be forced in the driver).
    bool update(double now, double step, bool vsync, bool waits);
    bool active() const { return m_active; }
    // Not for now (a menu, fast-forward, a game too far behind its clock): the next update finds the refreshes
    // anew. What the PC's speed showed so far still counts.
    void pause() { m_active = false; }
    // The window came to the front: whatever was found out does not count any more (a covered window's pictures
    // do not wait).
    void forget() { m_mode = 0; }
    // The game's time the next picture shows. Never before the last one's: motion does not step back when a
    // refresh turns out to be earlier than thought.
    double shows() const;
    // That picture was shown: drawn from `drawn` on, its swap started at `swap`, and the wait for the display was
    // over at `end`. False: the pictures do not follow the display (any more).
    bool shown(double drawn, double swap, double end);
    // The game computed a frame in `work`; late: it was done after its next one was due.
    void game_frame(double work, bool late);

private:
    bool fits() const;
    void give_up(double now, const char* why);
    void refute(double now, const char* why);

    RefreshClock m_clock;
    bool m_active = false;
    bool m_newTry = true;     // nothing is known about the game's frames and the pictures
    double m_shows = 0;       // the last picture's time
    double m_end = 0;         // ... and when it was shown
    double m_mode = 0;        // the display's step ...
    bool m_vsync = false;     // ... and VSync, as given to update
    double m_since = 0;       // when this started
    double m_again = 0;       // given up: not before this ...
    int m_pause = 0;          // ... which is so many seconds
    bool m_refuted = false;   // pictures did not wait for the display ...
    int m_refutedPause = 0;   // ... and the seconds until the next try because of that
    double m_work[32] = {};   // the last game frames' times
    int m_workCount = 0;
    double m_draw[32] = {};   // the last pictures' times before their swaps
    int m_outOfPhase = 0;     // waits that did not end at a refresh (fewer with each one that did)
    int m_quick = 0;          // pictures that came faster than the refreshes (fewer with each one that did not)
    int m_pictures = 0;
    double m_missed = 0;      // the part of the pictures that came a refresh late, smoothed
    int m_late = 0;           // the last game frames in a row that were done late
    bool m_announced = false;  // the log says that the pictures follow the display ...
    int m_logged = 0;          // ... and how often it said that they do not
};
