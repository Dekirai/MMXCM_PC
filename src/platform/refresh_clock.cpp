// refresh_clock.h: the display's refreshes.
#include "platform/refresh_clock.h"

#include <algorithm>
#include <cmath>
#include <iterator>

#include <SDL3/SDL_timer.h>

namespace {
constexpr double kInPhase = 0.15;  // a wait's end this near to a refresh (in steps) was one
// How far each wait's end in phase moves the next refresh and the step. The display's rate is hardly ever
// exactly its mode's (143.86 Hz as 144), and a driver may hold it lower (138 Hz with a variable refresh rate).
constexpr double kFollow = 0.1, kFollowStep = 0.0025, kStepRange = 0.05;
}

void RefreshClock::restart(double step, double now) {
    *this = RefreshClock{};
    m_mode = m_step = step;
    m_next = now + step;
}

int RefreshClock::returned(double now, double waited) {
    // (a swap that returns at once says nothing about when the refreshes are)
    const bool wait = waited > static_cast<double>(SDL_GetPerformanceFrequency()) * 0.00025;
    if (wait && !m_locked) {
        m_next = now;
        m_locked = true;
    }
    // A wait ends at a refresh or after it, when Windows wakes the thread late, never before one. The next
    // picture is the only one on its way, so its refresh is the first one after `now`, however many pictures
    // came at once and even when the last wait ended so late that a refresh seemed missed: n below 0.
    const double late = (now - m_next) / m_step, n = std::floor(late + kInPhase);
    m_next += n * m_step;
    m_inPhase = false;
    if (wait) judge_phase(late - n);
    m_next += m_step;
    return std::max(0, static_cast<int>(n));
}

// after: how long after a refresh as known the wait ended, in steps. One wait that ends late says nothing
// about the display; several in a row show its refreshes to be elsewhere (the first wait seen was something
// else, another display).
void RefreshClock::judge_phase(double after) {
    m_inPhase = after <= kInPhase;
    if (m_inPhase) {
        m_afterCount = 0;
        m_next += after * m_step * kFollow;
        m_step = std::clamp(m_step + after * m_step * kFollowStep, m_mode * (1 - kStepRange), m_mode * (1 + kStepRange));
        return;
    }
    m_after[m_afterCount++] = after;
    if (m_afterCount < 3) return;
    const auto last = m_after + m_afterCount;
    const auto [low, high] = std::minmax_element(last - 3, last);
    const bool all = m_afterCount == static_cast<int>(std::size(m_after));
    if (*high - *low > 0.1 && !all) return;
    const double shift = all ? *std::min_element(m_after, last) : *low;
    m_next += (shift > 0.5 ? shift - 1.0 : shift) * m_step;
    m_afterCount = 0;
}
