// host_open: a folder in Explorer or a file with its program (the settings menu's About tab);
// host_key_character: what the keyboard layout has on a key.
// Kept apart from host.cpp so windows.h stays out of the rest of the host.
#include "platform/host.h"

#include "common/log.h"

#ifdef _WIN32
#include <windows.h>
#include <shellapi.h>
#else
#include <SDL3/SDL.h>
#endif

u32 host_key_character(int scancode) {
#ifdef _WIN32
    // the keys' scan codes (set 1) from SDL_SCANCODE_A (4) to SDL_SCANCODE_SLASH (56)
    static const u8 kCodes[] = {0x1E, 0x30, 0x2E, 0x20, 0x12, 0x21, 0x22, 0x23, 0x17, 0x24, 0x25, 0x26, 0x32, 0x31,
                                0x18, 0x19, 0x10, 0x13, 0x1F, 0x14, 0x16, 0x2F, 0x11, 0x2D, 0x15, 0x2C, 0x02, 0x03,
                                0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x1C, 0x01, 0x0E, 0x0F, 0x39, 0x0C,
                                0x0D, 0x1A, 0x1B, 0x2B, 0x2B, 0x27, 0x28, 0x29, 0x33, 0x34, 0x35};
    static_assert(sizeof(kCodes) == 53);
    if (scancode < 4 || scancode >= 4 + static_cast<int>(sizeof(kCodes))) return 0;
    // (the top bit: a dead key)
    return MapVirtualKeyW(MapVirtualKeyW(kCodes[scancode - 4], MAPVK_VSC_TO_VK), MAPVK_VK_TO_CHAR) & 0x7FFFFFFF;
#else
    (void)scancode;
    return 0;
#endif
}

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
