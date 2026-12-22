// refresh_clock.h: the display's refreshes.
#include "platform/refresh_clock.h"

#include <algorithm>
#include <cmath>
#include <iterator>
#include <utility>

#include <SDL3/SDL_timer.h>

namespace {
constexpr double kInPhase = 0.15;  // a wait's end this near to a refresh (in steps) was one
}

void RefreshClock::restart(double step, double now) {
    *this = RefreshClock{};
    m_mode = m_step = step;
    m_next = now + step;
}

int RefreshClock::returned(double now, double waited) {
    int missed = 0;
    const int missedBefore = std::exchange(m_missed, 0);
    m_inPhase = false;
    // (a swap that returns at once tells nothing: the refresh is just over, or the driver takes several
    // pictures before it waits)
    if (waited > static_cast<double>(SDL_GetPerformanceFrequency()) * 0.00025) {
        if (!m_locked) m_next = now;
        m_locked = true;
        // A wait ends at a refresh or after it, when Windows wakes the thread late, never before one. (A
        // driver that takes several pictures returns at an earlier refresh than the picture's: n below 0.)
        const double late = (now - m_next) / m_step, n = std::floor(late + kInPhase);
        missed = std::max(0, static_cast<int>(n));
        m_next += missed * m_step;
        // The wait before ended so late that a refresh seemed missed, and this one ended as if none was.
        if (n < 0 && missedBefore > 0) m_next -= std::min(missedBefore, static_cast<int>(-n)) * m_step;
        m_missed = missed;
        judge_phase(late - n);
        if (m_last > 0) measure_step(now);
        m_last = now;
    } else {
        m_last = 0;
        if (now > m_next + m_step / 2) {
            missed = static_cast<int>(std::round((now - m_next) / m_step));
            m_next += missed * m_step;
        }
    }
    m_next += m_step;
    return missed;
}

// after: how long after a refresh as known the wait ended, in steps. One wait that ends late says nothing
// about the display; several in a row show its refreshes to be elsewhere (the first wait seen was something
// else, another display).
void RefreshClock::judge_phase(double after) {
    m_inPhase = after <= kInPhase;
    if (m_inPhase) {
        m_afterCount = 0;
        m_next += after * m_step * 0.1;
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

// The measured step, where the mode is not exact: the median of the times between two waits (over the
// refreshes that went by), never far from the mode's.
void RefreshClock::measure_step(double now) {
    const double gap = now - m_last;
    m_gaps[m_gapCount++ % std::size(m_gaps)] = gap / std::max(1.0, std::round(gap / m_step));
    if (m_gapCount < static_cast<int>(std::size(m_gaps))) return;
    double gaps[std::size(m_gaps)];
    std::copy(std::begin(m_gaps), std::end(m_gaps), gaps);
    std::nth_element(gaps, gaps + std::size(gaps) / 2, std::end(gaps));
    const double off = gaps[std::size(gaps) / 2] - m_step;
    if (std::abs(off) > m_step * 0.0005) m_step = std::clamp(m_step + off * 0.1, m_mode * 0.98, m_mode * 1.02);
}
