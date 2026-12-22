// What the window's pictures and the game's frames cost, measured while the game runs, for the choice
// of the frames shown above the original speed (host.cpp present_due), the sound's speed
// (reached_speed) and the log (log_slow_stretch). All times are in milliseconds.
//
// A picture may wait for the display: in its swap, or, with some drivers, in the first drawing after it.
// The second kind shows only in the frame that follows the picture, which takes longer than the ones
// that follow none; two such frames in a row are a wait (one alone built a texture or a shader) when the
// ones after the last pictures took longer on average, too (frame times that go up and down do not).
#pragma once

#include "common/types.h"

struct PictureTimes {
    double shownAt = 0;     // when the last picture's wait ended
    double wait = 0;        // ... how long it was, in the swap and in the drawing after it
    double longest = 0;     // ... and the longest of the last ones (it fades by 1/32 a picture)
    double waited = 0;      // all waits together
    double computed = 0;    // all the game's frames together, without the waits
    bool leaveOut = false;  // the next picture is to be left out: the time of a frame alone is not known

    // A battle starts: its frames, and the window, may be others than before.
    void reset();
    // The refresh period of the display's mode.
    void set_refresh(double period) { m_refresh = period; }
    // A picture was drawn from `drawn` on, its swap started at `swap` and returned at `now`.
    void shown(double drawn, double swap, double now);
    // The game computed a frame in this time (since it was let go). field: the video field.
    void game_frame(double cost, double field);
    // The game is behind its schedule at `now`, with a frame that can be shown: whether it gets further
    // ahead with another frame before the next picture. period: the time its frames should take. due: a
    // field of the game's time has passed since the last picture.
    bool another_frame_pays(double now, double period, double field, bool due) const;

    // The frames a millisecond over about the last 0.35 s, counted from picture to picture (the frame of
    // a picture that waits takes long and the ones after it are quick). restart_rate: from one a field on.
    void restart_rate(double field);
    double rate() const { return m_rateTime > 0 ? m_rateFrames / m_rateTime : 0; }

private:
    double refresh(double field) const;
    void judge_wait(double field);

    double m_refresh = 1000.0 / 60.0;
    double m_frame = 0;     // the time of a frame that follows no picture, smoothed (0: not known)
    int m_frameAge = 0;     // ... and the frames since it was measured
    static constexpr int kAskAgain = 240;
    int m_askAgain = kAskAgain;  // ... after which it is measured again (doubled once while it stays the same)
    int m_quicker = 0;      // the frames in a row after a picture that were quicker than m_frame
    double m_drawing = 0;   // the time a picture takes before its swap, smoothed
    double m_hidden = 0;    // the time the frame after the last picture took longer than m_frame
    int m_frames = 0;       // the game's frames since the last picture
    int m_framesShown = 0;  // ... and the ones up to it since the picture before
    double m_before = 0;    // the picture before the last one: when its wait ended
    double m_waitBefore = 0;  // ... and how long it was
    double m_swapAfter = 0;   // from there to the last picture's swap

    // The display as its waits show it (judge_wait):
    // 1: a picture waits for the display's next refresh, 0: only when pictures come too fast (a driver that
    // takes several at once, a display with a variable refresh rate); smoothed
    double m_fixed = 1;
    // waits longer than the mode's refresh rate allows (Windows' dynamic refresh rate, another display's
    // rate): the display counts as one of 60 Hz for m_slow more pictures
    double m_tooLong = 0;
    int m_slow = 0;
    // a graphics card that falls behind makes a picture wait for the frames before it: the most frames
    // from one picture to the next (0: no limit), and the pictures since that changed
    int m_most = 0, m_mostAge = 0;

    double m_rateFrames = 0, m_rateTime = 0, m_rateAt = 0;
    int m_rateCount = 0;    // the game's frames up to the last picture since m_rateAt
    double m_steady = 0;    // m_hidden, smoothed, with the quicker frames counted against it
    double m_measured = 0;  // m_frame as last measured (it also follows the frames after pictures)
};
