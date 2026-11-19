// SDL3 host: window, OpenGL context, frame pacing, input, settings, entry point.
#include "platform/host.h"

#include "common/dol.h"
#include "common/log.h"
#include "platform/audio.h"
#include "platform/gl.h"
#include "platform/gx/gx_present.h"
#include "platform/crash.h"
#include "platform/png.h"
#include "platform/sdk/dolphin.h"

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <cstdarg>
#include <cstdio>
#include <fstream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

// Reconstructed game entry point (src/game/main.cpp).
int game_main();

namespace {

HostConfig g_config;
SDL_Window* g_window = nullptr;
SDL_GLContext g_context = nullptr;
bool g_quit = false;
u32 g_frames = 0;
u64 g_nextFrame = 0;
SDL_Gamepad* g_pads[4] = {};

struct ScriptEvent {
    u32 frame;
    u16 buttons;
    s8 stickX, stickY;
    u32 duration;
};
std::vector<ScriptEvent> g_script;

std::filesystem::path exe_dir() {
    const char* base = SDL_GetBasePath();
    return base ? std::filesystem::path(base) : std::filesystem::current_path();
}

void load_settings() {
    std::ifstream in(exe_dir() / "settings.ini");
    std::string line;
    while (std::getline(in, line)) {
        auto eq = line.find('=');
        if (eq == std::string::npos || line[0] == '#' || line[0] == ';') continue;
        std::string key = line.substr(0, eq), value = line.substr(eq + 1);
        while (!value.empty() && (value.back() == '\r' || value.back() == ' ')) value.pop_back();
        if (key == "path") g_config.gameRoot = std::filesystem::u8path(value);
        else if (key == "scale") g_config.renderScale = std::atoi(value.c_str());
        else if (key == "fullscreen") g_config.fullscreen = value == "1" || value == "true";
        else if (key == "stretch") g_config.stretch = value == "1" || value == "true";
        else if (key == "deflicker") g_config.deflicker = value == "1" || value == "true";
        else if (key == "dvd_timing") g_config.dvdTiming = value == "1" || value == "true";
        else if (key == "language") g_config.language = std::atoi(value.c_str());
        else if (key == "width") g_config.windowWidth = std::atoi(value.c_str());
        else if (key == "height") g_config.windowHeight = std::atoi(value.c_str());
    }
}

u16 button_from_name(const std::string& n) {
    static const std::map<std::string, u16> names = {
        {"LEFT", PAD_BUTTON_LEFT}, {"RIGHT", PAD_BUTTON_RIGHT}, {"DOWN", PAD_BUTTON_DOWN}, {"UP", PAD_BUTTON_UP},
        {"Z", PAD_TRIGGER_Z},      {"R", PAD_TRIGGER_R},        {"L", PAD_TRIGGER_L},      {"A", PAD_BUTTON_A},
        {"B", PAD_BUTTON_B},       {"X", PAD_BUTTON_X},         {"Y", PAD_BUTTON_Y},       {"START", PAD_BUTTON_START}};
    auto it = names.find(n);
    return it == names.end() ? 0 : it->second;
}

// Script lines: "<frame> <BUTTON|STICK:x,y>[+...] <duration>"
void load_script(const std::string& path) {
    std::ifstream in(path);
    if (!in) {
        log_warn("cannot open input script %s", path.c_str());
        return;
    }
    std::string line;
    while (std::getline(in, line)) {
        if (line.empty() || line[0] == '#') continue;
        std::istringstream ss(line);
        ScriptEvent e{};
        std::string what;
        ss >> e.frame >> what >> e.duration;
        if (e.duration == 0) e.duration = 1;
        std::istringstream parts(what);
        std::string part;
        while (std::getline(parts, part, '+')) {
            if (part.rfind("STICK:", 0) == 0) {
                int x = 0, y = 0;
                std::sscanf(part.c_str() + 6, "%d,%d", &x, &y);
                e.stickX = static_cast<s8>(x);
                e.stickY = static_cast<s8>(y);
            } else {
                e.buttons |= button_from_name(part);
            }
        }
        g_script.push_back(e);
    }
    log_info("input script: %zu events", g_script.size());
}

void save_screenshot(const std::string& path) {
    std::vector<u8> rgba;
    int w = 0, h = 0;
    gx_screenshot_xfb(rgba, w, h);
    std::vector<u8> flipped(rgba.size());
    for (int y = 0; y < h; ++y)
        std::memcpy(&flipped[static_cast<size_t>(y) * w * 4], &rgba[static_cast<size_t>(h - 1 - y) * w * 4],
                    static_cast<size_t>(w) * 4);
    if (png_write_rgba(path, flipped.data(), w, h))
        log_info("screenshot written to %s", path.c_str());
}

void shutdown() {
    // (a start that fails before the renderer exists has nothing to save)
    if (!g_config.screenshotPath.empty() && g_context) save_screenshot(g_config.screenshotPath);
    audio::shutdown();
    if (g_context) SDL_GL_DestroyContext(g_context);
    if (g_window) SDL_DestroyWindow(g_window);
    SDL_Quit();
}

void pump_events() {
    SDL_Event ev;
    while (SDL_PollEvent(&ev)) {
        switch (ev.type) {
        case SDL_EVENT_QUIT: g_quit = true; break;
        case SDL_EVENT_GAMEPAD_ADDED: {
            SDL_Gamepad* pad = SDL_OpenGamepad(ev.gdevice.which);
            for (auto& slot : g_pads)
                if (!slot) {
                    slot = pad;
                    break;
                }
            break;
        }
        case SDL_EVENT_GAMEPAD_REMOVED:
            for (auto& slot : g_pads)
                if (slot && SDL_GetGamepadID(slot) == ev.gdevice.which) {
                    SDL_CloseGamepad(slot);
                    slot = nullptr;
                }
            break;
        case SDL_EVENT_KEY_DOWN:
            if (ev.key.key == SDLK_F11 || (ev.key.key == SDLK_RETURN && (ev.key.mod & SDL_KMOD_ALT))) {
                g_config.fullscreen = !g_config.fullscreen;
                SDL_SetWindowFullscreen(g_window, g_config.fullscreen);
            } else if (ev.key.key == SDLK_F12) {
                save_screenshot((exe_dir() / ("screenshot_" + std::to_string(g_frames) + ".png")).string());
            } else if (ev.key.key == SDLK_TAB) {
                g_config.turbo = true;
            }
            break;
        case SDL_EVENT_KEY_UP:
            if (ev.key.key == SDLK_TAB) g_config.turbo = false;
            break;
        default: break;
        }
    }
}

}  // namespace

HostConfig& host_config() { return g_config; }
bool host_quit_requested() { return g_quit; }
u32 host_frame_count() { return g_frames; }

std::filesystem::path host_disc_path(const char* name) {
    while (*name == '/') ++name;
    return g_config.gameRoot / "files" / std::filesystem::u8path(name);
}

std::filesystem::path host_save_dir() {
    auto dir = exe_dir() / "save";
    std::error_code ec;
    std::filesystem::create_directories(dir, ec);
    return dir;
}

void host_fatal(const char* fmt, ...) {
    char buf[2048];
    va_list args;
    va_start(args, fmt);
    std::vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);
    log_error("%s", buf);
    if (!g_config.hidden) SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "MMXCM_PC", buf, g_window);
    shutdown();
    std::exit(1);
}

void host_read_pad(int chan, PADStatus* s) {
    std::memset(s, 0, sizeof(*s));
    if (chan != 0) {
        s->err = g_pads[chan] ? 0 : -1;  // PAD_ERR_NO_CONTROLLER
        if (!g_pads[chan]) return;
    }
    int sx = 0, sy = 0;
    u16 b = 0;
    if (chan == 0) {
        const bool* k = SDL_GetKeyboardState(nullptr);
        if (k[SDL_SCANCODE_LEFT] || k[SDL_SCANCODE_A]) sx -= 100;
        if (k[SDL_SCANCODE_RIGHT] || k[SDL_SCANCODE_D]) sx += 100;
        if (k[SDL_SCANCODE_UP] || k[SDL_SCANCODE_W]) sy += 100;
        if (k[SDL_SCANCODE_DOWN] || k[SDL_SCANCODE_S]) sy -= 100;
        if (k[SDL_SCANCODE_RETURN] || k[SDL_SCANCODE_SPACE] || k[SDL_SCANCODE_K]) b |= PAD_BUTTON_A;
        if (k[SDL_SCANCODE_BACKSPACE] || k[SDL_SCANCODE_L]) b |= PAD_BUTTON_B;
        if (k[SDL_SCANCODE_J]) b |= PAD_BUTTON_X;
        if (k[SDL_SCANCODE_I]) b |= PAD_BUTTON_Y;
        if (k[SDL_SCANCODE_ESCAPE]) b |= PAD_BUTTON_START;
        if (k[SDL_SCANCODE_Q]) b |= PAD_TRIGGER_L;
        if (k[SDL_SCANCODE_E]) b |= PAD_TRIGGER_R;
        if (k[SDL_SCANCODE_Z]) b |= PAD_TRIGGER_Z;
        if (k[SDL_SCANCODE_KP_8]) b |= PAD_BUTTON_UP;
        if (k[SDL_SCANCODE_KP_2]) b |= PAD_BUTTON_DOWN;
        if (k[SDL_SCANCODE_KP_4]) b |= PAD_BUTTON_LEFT;
        if (k[SDL_SCANCODE_KP_6]) b |= PAD_BUTTON_RIGHT;
        for (const ScriptEvent& e : g_script) {
            if (g_frames >= e.frame && g_frames < e.frame + e.duration) {
                b |= e.buttons;
                if (e.stickX) sx = e.stickX;
                if (e.stickY) sy = e.stickY;
            }
        }
    }
    u8 tl = (b & PAD_TRIGGER_L) ? 200 : 0, tr = (b & PAD_TRIGGER_R) ? 200 : 0;
    int cx = 0, cy = 0;
    if (SDL_Gamepad* pad = g_pads[chan]) {
        auto axis = [&](SDL_GamepadAxis a) { return SDL_GetGamepadAxis(pad, a); };
        int ax = axis(SDL_GAMEPAD_AXIS_LEFTX) * 110 / 32767, ay = -axis(SDL_GAMEPAD_AXIS_LEFTY) * 110 / 32767;
        if (ax * ax + ay * ay > sx * sx + sy * sy) {
            sx = ax;
            sy = ay;
        }
        cx = axis(SDL_GAMEPAD_AXIS_RIGHTX) * 110 / 32767;
        cy = -axis(SDL_GAMEPAD_AXIS_RIGHTY) * 110 / 32767;
        int lt = axis(SDL_GAMEPAD_AXIS_LEFT_TRIGGER) * 255 / 32767, rt = axis(SDL_GAMEPAD_AXIS_RIGHT_TRIGGER) * 255 / 32767;
        if (lt > tl) tl = static_cast<u8>(lt);
        if (rt > tr) tr = static_cast<u8>(rt);
        if (lt > 200) b |= PAD_TRIGGER_L;
        if (rt > 200) b |= PAD_TRIGGER_R;
        auto btn = [&](SDL_GamepadButton gb, u16 bit) {
            if (SDL_GetGamepadButton(pad, gb)) b |= bit;
        };
        btn(SDL_GAMEPAD_BUTTON_SOUTH, PAD_BUTTON_A);
        btn(SDL_GAMEPAD_BUTTON_EAST, PAD_BUTTON_B);
        btn(SDL_GAMEPAD_BUTTON_WEST, PAD_BUTTON_X);
        btn(SDL_GAMEPAD_BUTTON_NORTH, PAD_BUTTON_Y);
        btn(SDL_GAMEPAD_BUTTON_START, PAD_BUTTON_START);
        btn(SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, PAD_TRIGGER_Z);
        btn(SDL_GAMEPAD_BUTTON_DPAD_UP, PAD_BUTTON_UP);
        btn(SDL_GAMEPAD_BUTTON_DPAD_DOWN, PAD_BUTTON_DOWN);
        btn(SDL_GAMEPAD_BUTTON_DPAD_LEFT, PAD_BUTTON_LEFT);
        btn(SDL_GAMEPAD_BUTTON_DPAD_RIGHT, PAD_BUTTON_RIGHT);
    }
    auto clamp8 = [](int v) { return static_cast<s8>(v < -127 ? -127 : (v > 127 ? 127 : v)); };
    s->button = b;
    s->stickX = clamp8(sx);
    s->stickY = clamp8(sy);
    s->substickX = clamp8(cx);
    s->substickY = clamp8(cy);
    s->triggerL = tl;
    s->triggerR = tr;
    s->analogA = (b & PAD_BUTTON_A) ? 255 : 0;
    s->analogB = (b & PAD_BUTTON_B) ? 255 : 0;
    s->err = 0;
}

void host_rumble(int chan, bool on) {
    // PAD_MOTOR_RUMBLE runs until PADControlMotor stops it; SDL ends a rumble after
    // its duration, so request the longest one (SDL caps it at 0xFFFF ms).
    if (chan >= 0 && chan < 4 && g_pads[chan]) SDL_RumbleGamepad(g_pads[chan], on ? 0x8000 : 0, on ? 0x8000 : 0, on ? 0xFFFFu : 0);
}

void host_frame() {
    crash_note_frame();
    int w = 0, h = 0;
    SDL_GetWindowSizeInPixels(g_window, &w, &h);
    gx_present(w, h, g_config.stretch);
    SDL_GL_SwapWindow(g_window);
    ++g_frames;
    if (g_config.shotEvery && g_frames >= static_cast<u32>(g_config.shotFrom) &&
        g_frames % static_cast<u32>(g_config.shotEvery) == 0) {
        std::error_code ec;
        std::filesystem::create_directories("shots", ec);
        char name[64];
        std::snprintf(name, sizeof(name), "shots/frame_%05u.png", g_frames);
        save_screenshot(name);
    }
    for (int f : g_config.dumpRamFrames) {
        if (static_cast<u32>(f) != g_frames) continue;
        // the game memory window as it is after this frame, for comparing runs
        std::error_code ec;
        std::filesystem::create_directories("dumps", ec);
        char name[64];
        std::snprintf(name, sizeof(name), "dumps/ram_%05u.bin", g_frames);
        if (FILE* out = std::fopen(name, "wb")) {
            std::fwrite(reinterpret_cast<const void*>(static_cast<std::uintptr_t>(dol::kRamBase)), 1, dol::kRamSize, out);
            std::fclose(out);
        }
    }
    pump_events();
    if (g_quit || (g_config.autoExitFrames && g_frames >= static_cast<u32>(g_config.autoExitFrames))) {
        shutdown();
        std::exit(0);
    }
    // 59.94 Hz pacing (EuRGB60 / NTSC timing).
    const u64 freq = SDL_GetPerformanceFrequency();
    const u64 period = freq * 1001 / 60000;
    u64 now = SDL_GetPerformanceCounter();
    if (g_config.turbo || g_nextFrame == 0 || now > g_nextFrame + period * 4) {
        g_nextFrame = now + period;
        return;
    }
    while (now < g_nextFrame) {
        u64 remain = g_nextFrame - now;
        if (remain * 1000 / freq > 2) SDL_Delay(static_cast<u32>(remain * 1000 / freq - 1));
        now = SDL_GetPerformanceCounter();
    }
    g_nextFrame += period;
}

static bool validate_root(std::string& error) {
    auto& root = g_config.gameRoot;
    if (root.empty()) {
        error = "No game data configured. Set path=<extracted disc root> in settings.ini or pass --data.";
        return false;
    }
    if (!std::filesystem::exists(root / "sys" / "main.dol") || !std::filesystem::exists(root / "files" / "data")) {
        error = "The game data path must contain sys/main.dol and files/data: " + root.string();
        return false;
    }
    std::ifstream boot(root / "sys" / "boot.bin", std::ios::binary);
    char id[6] = {};
    boot.read(id, 6);
    if (std::string(id, 6) != "GXRP08") {
        error = "Unsupported game image (expected Mega Man X Command Mission PAL, GXRP08).";
        return false;
    }
    return true;
}

int main(int argc, char** argv) {
    install_crash_handler();
    load_settings();
    bool show = false;
    for (int i = 1; i < argc; ++i) {
        std::string a = argv[i];
        auto next = [&]() -> std::string { return i + 1 < argc ? argv[++i] : std::string(); };
        if (a == "--data") g_config.gameRoot = std::filesystem::u8path(next());
        else if (a == "--scale") g_config.renderScale = std::atoi(next().c_str());
        else if (a == "--fullscreen") g_config.fullscreen = true;
        else if (a == "--language") g_config.language = std::atoi(next().c_str());
        else if (a == "--frames") g_config.autoExitFrames = std::atoi(next().c_str());
        else if (a == "--screenshot") g_config.screenshotPath = next();
        else if (a == "--input") g_config.inputScript = next();
        else if (a == "--turbo") g_config.turbo = true;
        else if (a == "--dvd-timing") g_config.dvdTiming = true;
        else if (a == "--shot-every") g_config.shotEvery = std::atoi(next().c_str());
        else if (a == "--shot-from") g_config.shotFrom = std::atoi(next().c_str());
        else if (a == "--trace-tasks") g_config.traceTasks = std::atoi(next().c_str());
        else if (a == "--trace-draw") g_config.traceDraw = std::atoi(next().c_str());
        else if (a == "--trace-gx") g_config.traceGx = std::atoi(next().c_str());
        else if (a == "--force-seed") g_config.forceSeed = std::strtoll(next().c_str(), nullptr, 0);
        else if (a == "--ar") g_config.arFile = next();
        else if (a == "--dump-audio") g_config.dumpAudio = next();
        else if (a == "--dump-ram") g_config.dumpRamFrames.push_back(std::atoi(next().c_str()));
        else if (a == "--boot") g_config.bootTarget = std::atoi(next().c_str());
        else if (a == "--debug-text") g_config.debugText = true;
        else if (a == "--hidden") g_config.hidden = true;
        else if (a == "--show") show = true;
    }
    if (g_config.autoExitFrames > 0 && !show) g_config.hidden = true;
    if (g_config.hidden) crash_quiet_errors();
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD | SDL_INIT_AUDIO)) {
        std::fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return 1;
    }
    std::string error;
    if (!validate_root(error)) host_fatal("%s", error.c_str());
    if (!dol::load(g_config.gameRoot / "sys" / "main.dol", error)) host_fatal("%s", error.c_str());
    if (!g_config.inputScript.empty()) load_script(g_config.inputScript);

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    g_window = SDL_CreateWindow("Mega Man X Command Mission", g_config.windowWidth, g_config.windowHeight,
                                SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY |
                                    (g_config.fullscreen ? SDL_WINDOW_FULLSCREEN : 0) |
                                    (g_config.hidden ? SDL_WINDOW_HIDDEN : 0));
    if (!g_window) host_fatal("cannot create window: %s", SDL_GetError());
    g_context = SDL_GL_CreateContext(g_window);
    if (!g_context) host_fatal("cannot create OpenGL 3.3 context: %s", SDL_GetError());
    SDL_GL_MakeCurrent(g_window, g_context);
    SDL_GL_SetSwapInterval(0);
    if (!gl_load()) host_fatal("OpenGL 3.3 is required");
    gx_init(g_config.renderScale);
    gx_set_display_filter(g_config.deflicker);
    if (!g_config.hidden) audio::init();
    log_info("starting game (data: %s)", g_config.gameRoot.string().c_str());
    game_main();
    shutdown();
    return 0;
}
