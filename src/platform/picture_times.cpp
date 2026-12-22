// picture_times.h: the times of the window's pictures and the game's frames.
#include "platform/picture_times.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>

void PictureTimes::reset() {
    m_frame = m_hidden = m_steady = m_tooLong = 0;
    m_fixed = 1;
    m_quicker = m_slow = m_most = m_mostAge = 0;
    m_askAgain = kAskAgain;
}

double PictureTimes::refresh(double field) const { return m_slow ? std::max(m_refresh, field) : m_refresh; }

void PictureTimes::shown(double drawn, double swap, double now) {
    m_drawing += (swap - drawn - m_drawing) / 8;
    m_before = shownAt;
    m_waitBefore = wait;
    shownAt = now;
    wait = now - swap;
    waited += wait;
    longest = std::max(wait, longest * 31 / 32);
    m_swapAfter = swap - m_before;
    m_framesShown = m_frames;
    m_rateCount += m_frames;
    m_frames = 0;
}

void PictureTimes::game_frame(double cost, double field) {
    ++m_frameAge;
    leaveOut = false;
    if (++m_frames > 1) {
        if (m_frame > 0 && m_frameAge <= 30) {
            m_frame += (cost - m_frame) / 4;
        } else {
            m_askAgain = std::abs(cost - m_frame) > 2 ? kAskAgain : 2 * kAskAgain;
            m_frame = cost;
        }
        m_measured = m_frame;
        m_frameAge = 0;
        computed += cost;
        return;
    }
    // the first frame after a picture
    double over = m_frame > 0 ? cost - m_frame : 0;
    // (quicker than one alone 8 times in a row: that one loaded, or the scene is a lighter one now)
    m_quicker = over < -2 ? m_quicker + 1 : 0;
    if (m_quicker >= 8) over = m_frame = 0;
    m_steady += (std::min(over, m_hidden) - m_steady) / 8;
    const bool waits = over > 2 && m_steady > (longest > 2 ? 1 : 2);
    // (every frame is shown: is it still the time of one alone? Soon when the frames take longer now: a wait
    // or a slower scene. The frames after a heavy scene ends may take as long as before, with a wait for the
    // display in place of the work: only a new measurement tells)
    const int askAgain = std::abs(m_frame - m_measured) > 1 ? kAskAgain : m_askAgain;
    leaveOut = m_frame <= 0 || m_frameAge > (!waits ? askAgain : longest > 2 ? kAskAgain : 30);
    if (waits && !leaveOut) {
        const double hidden = std::min(over, m_hidden);
        shownAt += hidden;
        wait += hidden;
        waited += hidden;
        longest = std::max(longest, wait);
        cost -= hidden;
    } else if (over >= -2 && over <= 2) {
        m_frame += over / 8;
    }
    m_hidden = std::max(over, 0.0);
    computed += cost;
    judge_wait(field);
    // (a stall, such as loading, counts as 4 fields at most)
    const double time = std::min(shownAt - m_rateAt, 4 * field), keep = std::exp(-time / 350);
    m_rateFrames = m_rateFrames * keep + m_rateCount;
    m_rateTime = m_rateTime * keep + time;
    m_rateAt = shownAt;
    m_rateCount = 0;
}

void PictureTimes::judge_wait(double field) {
    const double period = refresh(field), at = m_swapAfter / period;
    const double expected = (std::max(1.0, std::ceil(at)) - at) * period;  // the wait for the next refresh
    if (at > 1 && expected > 3) m_fixed += ((wait > expected / 2 ? 1 : 0) - m_fixed) / 2;

    if (m_slow) {
        if (!--m_slow) m_tooLong = 0;
    } else if (m_refresh < 0.9 * field) {
        m_tooLong = expected > 1.5 && wait > expected + 2 ? m_tooLong + 1 : std::max(0.0, m_tooLong - 0.125);
        if (m_tooLong >= 3) m_slow = 240;
    }

    if (std::min(wait, m_waitBefore) > 1.5 * period && m_framesShown > 1) {
        m_most = std::max(1, static_cast<int>(m_framesShown * 2 * field / (shownAt - m_before)));
        m_mostAge = 0;
    } else if (m_most && ++m_mostAge >= 30) {
        m_most = m_most < 16 ? m_most + 1 : 0;
        m_mostAge = 0;
    }
}

bool PictureTimes::another_frame_pays(double now, double period, double field, bool due) const {
    if (m_most && m_frames >= m_most) return false;
    const bool fixed = m_fixed > 0.5;
    const double since = now - shownAt;
    // (pictures that need not wait: about one a field)
    if (!fixed && !due && since < 0.9 * field) return true;
    // the refreshes from the last picture to one shown after `more` further frames, with this much to spare
    const double r = refresh(field);
    const auto refreshes = [&](int more, double spare) {
        const double n = (since + m_drawing + (more ? more * m_frame + spare : 0.0)) / r;
        return std::max(1.0, fixed ? std::ceil(n) : n);
    };
    const double shown = refreshes(0, 0.0), reached = m_frames / shown;  // (frames a refresh)
    if (due && reached > 1.02 * r / period) return false;
    // (a picture sooner than a field after the last one: another frame may as well come before it)
    const bool early = !due && shown * r < 0.9 * field;
    // about 30 pictures a second at least: the refreshes nearest to two fields
    const double most = std::max(1.0, std::round(2 * field / r)) + 0.01;
    // (time to spare: more to begin with several frames a picture than to go on with it, or frame times near
    // the limit would switch between the two all the time)
    const double spare = m_framesShown > 1 ? 0.3 : 0.5 + r / 32;
    for (int more = 1; more < 64 && refreshes(more, 0.0) <= most; ++more) {
        const double n = refreshes(more, spare);
        if ((m_frames + more) / n > reached * (early && n * r < 1.3 * field ? 0.999 : 1.05)) return true;
    }
    return false;
}

void PictureTimes::restart_rate(double field) {
    m_rateFrames = 4;
    m_rateTime = 4 * field;
    m_rateAt = shownAt;
    m_rateCount = 0;
}
