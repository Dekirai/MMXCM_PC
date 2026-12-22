// test_display.h: the simulated display of --test-swap-block.
#include "platform/test_display.h"

#include <SDL3/SDL_timer.h>

#include <algorithm>
#include <cmath>
#include <cstdio>

TestDisplay g_testDisplay;

void wait_until(u64 until) {
    const u64 freq = SDL_GetPerformanceFrequency();
    for (u64 now = SDL_GetPerformanceCounter(); now < until; now = SDL_GetPerformanceCounter()) {
        const u64 ms = (until - now) * 1000 / freq;
        if (ms > 2) SDL_Delay(static_cast<u32>(ms - 1));
    }
}

void TestDisplay::parse(const char* text) { std::sscanf(text, "%lf:%lf:%d:%lf", &hz, &frameMs, &mode, &gpuMs); }

void TestDisplay::compute_frame() {
    const double freq = static_cast<double>(SDL_GetPerformanceFrequency());
    wait_until(SDL_GetPerformanceCounter() + static_cast<u64>(frameMs * freq / 1000.0));
    if (gpuMs > 0.0) m_gpuDone = std::max(m_gpuDone, SDL_GetPerformanceCounter()) + static_cast<u64>(gpuMs * freq / 1000.0);
}

u64 TestDisplay::swapped(int interval) {
    if (!m_first) m_first = m_shown[0] = m_shown[1] = m_shown[2] = SDL_GetPerformanceCounter();
    if (vsync() && interval == 0) return SDL_GetPerformanceCounter();
    const double refresh = static_cast<double>(SDL_GetPerformanceFrequency()) / hz;
    const u64 now = std::max({SDL_GetPerformanceCounter(), m_gpuDone, m_shown[2] + 1});
    const double n = std::floor(static_cast<double>(now - m_first) / refresh) + 1.0;
    m_shown[0] = m_shown[1];
    m_shown[1] = m_shown[2];
    m_shown[2] = m_first + static_cast<u64>(n * refresh);
    if (mode == 2 || mode == 3) m_until = m_shown[2];
    else wait_until(mode == 4 ? m_shown[0] : m_shown[2]);
    return m_shown[2];
}
