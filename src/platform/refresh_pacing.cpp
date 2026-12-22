// refresh_pacing.h: one picture for each refresh of the display.
#include "platform/refresh_pacing.h"

#include "common/log.h"

#include <algorithm>
#include <cmath>

#include <SDL3/SDL_timer.h>

namespace {
constexpr int kFramesToJudge = 8;     // the game frames after which their time is known ...
constexpr int kFramesLeftOut = 4;     // ... without the first ones (after fast-forward and loading they take long)
// Pictures that do not wait come faster than the display's refreshes, and the game's time, which follows them,
// runs ahead of the clock. More than so many refreshes ahead: they do not wait. (A driver that takes pictures
// in advance, and has no fences to wait for, gets two ahead.)
constexpr double kFarthestAhead = 3.0;
constexpr int kOutOfPhase = 40;
constexpr int kLateFrames = 45;
constexpr double kMissed = 0.3;
constexpr int kFirstPause = 5, kLongestPause = 15;  // seconds until the next try, doubled each time (a movie, whose
                                                   // frames take long, ends as well)
constexpr int kLongestRefuted = 300;  // ... where pictures did not wait: each try holds the picture for a moment
constexpr int kLogged = 8;            // (a PC that is too slow tries again and again: not all of it in the log)

double seconds(double s) { return s * static_cast<double>(SDL_GetPerformanceFrequency()); }

// The median of the last values in a ring of N (count: all that were written).
template <std::size_t N>
double median(const double (&ring)[N], int count) {
    const std::size_t n = std::min<std::size_t>(static_cast<std::size_t>(count), N);
    double v[N];
    std::copy(ring, ring + n, v);
    std::nth_element(v, v + n / 2, v + n);
    return v[n / 2];
}
}  // namespace

bool RefreshPacing::update(double now, double step, bool vsync, bool waits) {
    // (another display or VSync setting: what was found out about the old one does not count)
    if (vsync != m_vsync || std::abs(step - m_mode) > m_mode * 0.001) {
        m_active = m_refuted = false;
        m_newTry = true;
        m_again = 0;
        m_pause = m_refutedPause = 0;
    }
    m_vsync = vsync;
    m_mode = step;
    if (m_active) {
        if (!fits()) give_up(now, "a game frame and a picture do not fit into one refresh");
        else if (m_missed > kMissed) give_up(now, "too many pictures miss their refresh");
        else if (m_outOfPhase > kOutOfPhase) refute(now, "the pictures do not wait for the display's refreshes");
        else if (m_late > kLateFrames) give_up(now, "the game falls behind");
        else if (now - m_since > seconds(20)) m_pause = m_refutedPause = 0;
        return m_active;
    }
    if (now < m_again || (!vsync && m_refuted && !waits)) return false;
    m_clock.restart(step, now);
    m_active = true;
    m_shows = 0;
    m_since = now;
    m_outOfPhase = 0;
    if (m_newTry) {
        m_workCount = -kFramesLeftOut;
        m_pictures = m_late = 0;
        m_missed = 0;
        m_newTry = false;
    }
    if (!m_announced && m_logged < kLogged) log_info("frame interpolation: a picture for each refresh of the display (%.1f a second)", seconds(1) / step);
    m_announced = true;
    return true;
}

double RefreshPacing::shows() const { return std::max(m_shows, m_clock.next() - m_clock.step() / 2); }

bool RefreshPacing::shown(double drawn, double swap, double end) {
    m_shows = shows();
    m_draw[static_cast<std::size_t>(m_pictures) % std::size(m_draw)] = swap - drawn;
    const int missed = m_clock.returned(end, end - swap);
    m_outOfPhase = m_clock.in_phase() ? std::max(0, m_outOfPhase - 1) : m_outOfPhase + 1;
    // (not the first pictures: the refreshes are not known yet)
    if (++m_pictures > 8) m_missed += ((missed > 0 ? 1.0 : 0.0) - m_missed) / 64.0;
    if (shows() < end + kFarthestAhead * m_clock.step()) return true;
    // (a covered window, no VSync after all, or a display faster than its mode says)
    refute(end, "the pictures do not wait for it");
    return false;
}

void RefreshPacing::game_frame(double work, bool late) {
    if (!m_active) return;
    if (m_workCount >= 0) m_work[static_cast<std::size_t>(m_workCount) % std::size(m_work)] = work;
    ++m_workCount;
    m_late = late ? m_late + 1 : 0;
}

// Whether a game frame and a picture fit into a refresh, by the medians of the last ones: a single long one
// costs a refresh, no more.
bool RefreshPacing::fits() const {
    if (m_workCount < kFramesToJudge || !m_pictures) return true;
    return median(m_work, m_workCount) + median(m_draw, m_pictures) + seconds(0.0005) < m_clock.step();
}

// The pictures do not wait for the display.
void RefreshPacing::refute(double now, const char* why) {
    m_refuted = true;
    give_up(now, why);
    m_refutedPause = m_refutedPause ? std::min(m_refutedPause * 2, kLongestRefuted) : kFirstPause;
    m_again = now + seconds(m_refutedPause);
}

void RefreshPacing::give_up(double now, const char* why) {
    m_active = false;
    m_newTry = true;
    m_pause = m_pause ? std::min(m_pause * 2, kLongestPause) : kFirstPause;
    m_again = now + seconds(m_pause);
    m_announced = false;
    if (m_logged++ < kLogged) log_info("frame interpolation: pictures by the game's clock (%s)", why);
}
