// host_open: a folder in Explorer or a file with its program (the settings menu's About tab).
// Kept apart from host.cpp so windows.h stays out of the rest of the host.
#include "platform/host.h"

#include "common/log.h"

#ifdef _WIN32
#include <windows.h>
#include <shellapi.h>
#else
#include <SDL3/SDL.h>
#endif

bool host_open(const std::filesystem::path& path) {
#ifdef _WIN32
    // (the wide path: folder names outside the ANSI code page work)
    const HINSTANCE result = ShellExecuteW(nullptr, L"open", path.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
    if (reinterpret_cast<INT_PTR>(result) > 32) return true;
    log_warn("cannot open %ls (error %d)", path.c_str(), static_cast<int>(reinterpret_cast<INT_PTR>(result)));
    return false;
#else
    const std::u8string s = path.u8string();
    const std::string url = "file://" + std::string(s.begin(), s.end());
    if (SDL_OpenURL(url.c_str())) return true;
    log_warn("cannot open %s: %s", url.c_str(), SDL_GetError());
    return false;
#endif
}
