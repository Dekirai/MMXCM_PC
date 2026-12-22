// refresh_pacing.h: one picture for each refresh of the display.
#include "platform/refresh_pacing.h"

#include "common/log.h"

#include <algorithm>
#include <cmath>

#include <SDL3/SDL_timer.h>

namespace {
constexpr int kFramesToJudge = 8;     // the game frames after which their time is known
constexpr int kQuickPictures = 8;     // so many pictures in a row that did not wait: they do not (VSync on) ...
constexpr int kQuickUnproven = 3;     // ... and with VSync off, where nothing says that they do
constexpr int kOutOfPhase = 40;
constexpr int kLateFrames = 45;
constexpr double kMissed = 0.3;
constexpr int kFirstPause = 5, kLongestPause = 15;  // seconds until the next try, doubled each time (a movie, whose
                                                   // frames take long, ends as well)
constexpr int kLogged = 8;            // (a PC that is too slow tries again and again: not all of it in the log)

double seconds(double s) { return s * static_cast<double>(SDL_GetPerformanceFrequency()); }
}  // namespace

bool RefreshPacing::update(double now, double step, bool vsync, bool waits) {
    // (another display or VSync setting: what was found out about the old one does not count)
    if (vsync != m_vsync || std::abs(step - m_mode) > m_mode * 0.001) {
        m_active = m_refuted = false;
        m_newTry = true;
        m_again = 0;
        m_pause = 0;
    }
    m_vsync = vsync;
    m_mode = step;
    if (m_active) {
        if (!fits()) give_up(now, "a game frame and a picture do not fit into one refresh");
        else if (m_missed > kMissed) give_up(now, "too many pictures miss their refresh");
        else if (m_outOfPhase > kOutOfPhase) give_up(now, "the pictures do not wait for the display's refreshes");
        else if (m_late > kLateFrames) give_up(now, "the game falls behind");
        else if (now - m_since > seconds(20)) m_pause = 0;
        return m_active;
    }
    if (now < m_again || (!vsync && m_refuted && !waits)) return false;
    m_clock.restart(step, now);
    m_active = true;
    m_shows = m_end = 0;
    m_since = now;
    m_quick = m_outOfPhase = 0;
    if (m_newTry) {
        m_workCount = m_pictures = m_late = 0;
        m_missed = 0;
        m_newTry = false;
    }
    if (!m_announced && m_logged < kLogged) log_info("frame interpolation: a picture for each refresh of the display (%.1f a second)", seconds(1) / step);
    m_announced = true;
    return true;
}

double RefreshPacing::shows() const { return std::max(m_shows, m_clock.next() - m_clock.step() / 2); }

bool RefreshPacing::shown(double drawn, double swap, double end, bool first) {
    m_shows = shows();
    m_draw += (swap - drawn - m_draw) * (m_pictures ? 0.1 : 1.0);
    if (!first) m_quick = end - m_end < m_clock.step() * 0.7 ? m_quick + 1 : 0;
    m_end = end;
    const int missed = m_clock.returned(end, end - swap);
    m_outOfPhase = m_clock.in_phase() ? std::max(0, m_outOfPhase - 1) : m_outOfPhase + 1;
    // (not the first pictures: the refreshes are not known yet)
    if (++m_pictures > 8) m_missed += ((missed > 0 ? 1.0 : 0.0) - m_missed) / 64.0;
    if (m_quick < (m_vsync ? kQuickPictures : kQuickUnproven)) return true;
    // (a covered window, or no VSync after all: this try costs next to nothing, so the next one comes soon)
    m_refuted = true;
    m_pause = 0;
    give_up(end, "the pictures do not wait for it");
    return false;
}

void RefreshPacing::game_frame(double work, bool late) {
    if (!m_active) return;
    m_work[m_workCount++ % std::size(m_work)] = work;
    m_late = late ? m_late + 1 : 0;
}

// Whether a game frame (the median of the last ones: a single long one costs a refresh, no more) and a
// picture fit into a refresh.
bool RefreshPacing::fits() const {
    if (m_workCount < kFramesToJudge) return true;
    const auto n = std::min<std::size_t>(static_cast<std::size_t>(m_workCount), std::size(m_work));
    double work[std::size(m_work)];
    std::copy(m_work, m_work + n, work);
    std::nth_element(work, work + n / 2, work + n);
    return work[n / 2] + m_draw + seconds(0.0005) < m_clock.step();
}

void RefreshPacing::give_up(double now, const char* why) {
    m_active = false;
    m_newTry = true;
    m_pause = m_pause ? std::min(m_pause * 2, kLongestPause) : kFirstPause;
    m_again = now + seconds(m_pause);
    m_announced = false;
    if (m_logged++ < kLogged) log_info("frame interpolation: pictures by the game's clock (%s)", why);
}
