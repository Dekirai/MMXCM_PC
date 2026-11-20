// SDL3 host: window, OpenGL context, frame pacing, input, settings, first-start setup
// (disc image extraction), entry point.
#include "platform/host.h"

#include "common/dol.h"
#include "common/log.h"
#include "platform/audio.h"
#include "platform/disc_image.h"
#include "platform/gl.h"
#include "platform/gx/gx_present.h"
#include "platform/crash.h"
#include "platform/png.h"
#include "platform/sdk/dolphin.h"

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <algorithm>
#include <atomic>
#include <cstdarg>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <map>
#include <mutex>
#include <sstream>
#include <string>
#include <thread>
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

std::string utf8(const std::filesystem::path& p) {
    const std::u8string s = p.u8string();
    return std::string(s.begin(), s.end());
}

std::filesystem::path path_from_utf8(const std::string& s) { return std::filesystem::path(std::u8string(s.begin(), s.end())); }

// (SDL returns UTF-8; a plain char path would be read in the ANSI code page and garble folder
// names such as "Jörg")
std::filesystem::path exe_dir() {
    const char* base = SDL_GetBasePath();
    return base ? path_from_utf8(base) : std::filesystem::current_path();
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
    crash_watch_frames(false);  // the message box waits for the player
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
    // Pacing at the video field rate: 59.94 Hz (EuRGB60), or 50 Hz while a
    // --console-boot run is still in the PAL mode it boots in.
    const u64 freq = SDL_GetPerformanceFrequency();
    const u64 period = freq * vi_field_ticks() / OS_TIMER_CLOCK;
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

static bool validate_root(const std::filesystem::path& root, std::string& error) {
    if (root.empty()) {
        error = "No game data configured. Set path=<extracted disc root> in settings.ini or pass --data.";
        return false;
    }
    if (!std::filesystem::exists(root / "sys" / "main.dol") || !std::filesystem::exists(root / "files" / "data")) {
        error = "The game data path must contain sys/main.dol and files/data: " + utf8(root);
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

// ---- First start without game data: the player picks the disc image once, it is extracted
// beside the executable and path= is saved. Automated runs never get here (they keep the plain
// error of validate_root).

namespace {

// Stores path= in settings.ini beside the executable: path= lines are replaced, every other line
// and comment stays as it is (with its own line ending); the key or the file is added if missing.
bool save_settings_path(const std::filesystem::path& root, std::string& error) {
    const std::filesystem::path file = exe_dir() / "settings.ini";
    std::string text;
    {
        std::ifstream in(file, std::ios::binary);
        if (in) text.assign(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>());
    }
    std::error_code ec;
    std::filesystem::path absolute = std::filesystem::absolute(root, ec);
    if (ec) absolute = root;
    const std::string entry = "path=" + utf8(absolute);
    const std::string eol = text.empty() || text.find("\r\n") != std::string::npos ? "\r\n" : "\n";
    std::string out;
    bool found = false;
    for (size_t pos = 0; pos < text.size();) {
        const size_t nl = text.find('\n', pos);
        const size_t end = nl == std::string::npos ? text.size() : nl + 1;
        size_t body = end;
        while (body > pos && (text[body - 1] == '\n' || text[body - 1] == '\r')) --body;
        if (text.compare(pos, 5, "path=") == 0) {
            out += entry;
            out.append(text, body, end - body);
            found = true;
        } else {
            out.append(text, pos, end - pos);
        }
        pos = end;
    }
    if (!found) {
        if (!out.empty() && out.back() != '\n') out += eol;
        out += entry + eol;
    }
    std::filesystem::path temp = file;
    temp += ".tmp";
    {
        std::ofstream o(temp, std::ios::binary | std::ios::trunc);
        o.write(out.data(), static_cast<std::streamsize>(out.size()));
        o.close();
        if (!o) {
            error = "cannot write " + utf8(temp);
            std::filesystem::remove(temp, ec);
            return false;
        }
    }
    std::filesystem::rename(temp, file, ec);
    if (ec) {
        error = "cannot replace " + utf8(file) + ": " + ec.default_error_condition().message();
        std::filesystem::remove(temp, ec);
        return false;
    }
    return true;
}

// The extraction target: absolute, without a trailing separator.
std::filesystem::path normal_folder(const std::filesystem::path& p) {
    std::error_code ec;
    std::filesystem::path out = std::filesystem::absolute(p, ec);
    if (ec) out = p;
    out = out.lexically_normal();
    if (!out.has_filename() && out.has_relative_path()) out = out.parent_path();
    return out;
}

// Logs extraction progress every 10 %.
struct ProgressLog {
    int lastStep = -1;
    void operator()(u64 done, u64 total) {
        if (total == 0) return;
        const int step = static_cast<int>(done * 10 / total);
        if (step == lastStep) return;
        lastStep = step;
        log_info("extracting game data: %d %% (%llu of %llu MB)", step * 10, static_cast<unsigned long long>(done >> 20),
                 static_cast<unsigned long long>(total >> 20));
    }
};

// Names the format of a disc image in the log.
void log_disc_format(const disc::Info& info) {
    if (info.formatName.empty()) return;
    log_info("disc image format: %s", info.formatName.c_str());
    if (info.nkit)
        log_info("NKit image: its files are read from their new places in the shrunk image; files that held only "
                 "padding come out empty, and the disc load timing follows the shrunk layout");
}

// --extract-disc IMAGE [--extract-to DIR]: extraction without any window; saves path= on success.
int extract_disc_command(const std::string& image, const std::string& to) {
    const std::filesystem::path target = normal_folder(to.empty() ? exe_dir() / "GameData" : path_from_utf8(to));
    log_info("extracting %s into %s", image.c_str(), utf8(target).c_str());
    log_disc_format(disc::probe(path_from_utf8(image)));
    ProgressLog progressLog;
    std::string error;
    std::filesystem::path root;
    const bool ok = disc::extract(
        path_from_utf8(image), target,
        [&](u64 done, u64 total, const std::string&) {
            progressLog(done, total);
            return true;
        },
        error, &root);
    if (!ok) {
        log_error("%s", error.c_str());
        return 1;
    }
    if (root != target)
        log_warn("%s could not be renamed to %s (a program still uses it); the game data stays there",
                 utf8(root).c_str(), utf8(target).c_str());
    if (!save_settings_path(root, error)) {
        log_error("the game data is in %s, but settings.ini could not be updated: %s", utf8(root).c_str(), error.c_str());
        return 1;
    }
    log_info("game data extracted to %s; path= saved in settings.ini", utf8(root).c_str());
    return 0;
}

// Window, keyboard and mouse events (and the quit request a closed setup window sends) come off the
// queue; controller events stay queued because the game opens the pads from their "added" events.
int take_ui_events(SDL_Event* events, int max) {
    return SDL_PeepEvents(events, max, SDL_GETEVENT, SDL_EVENT_FIRST, SDL_EVENT_JOYSTICK_AXIS_MOTION - 1);
}

void drop_ui_events() {
    SDL_PumpEvents();
    SDL_Event events[32];
    while (take_ui_events(events, 32) > 0) {
    }
}

// A message box with two buttons; true when the player picks `yes`. The default button (Return)
// is `yes` unless yesIsDefault is false; Escape always picks `no`.
bool ask(SDL_MessageBoxFlags kind, const std::string& text, const char* yes, const char* no, bool yesIsDefault = true,
         SDL_Window* parent = nullptr) {
    const SDL_MessageBoxButtonData buttons[] = {
        {yesIsDefault ? SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT : 0u, 1, yes},
        {SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT | (yesIsDefault ? 0u : SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT), 0, no},
    };
    SDL_MessageBoxData data{};
    data.flags = kind | SDL_MESSAGEBOX_BUTTONS_LEFT_TO_RIGHT;
    data.window = parent;
    data.title = "MMXCM_PC";
    data.message = text.c_str();
    data.numbuttons = 2;
    data.buttons = buttons;
    int choice = -1;
    if (!SDL_ShowMessageBox(&data, &choice)) {
        log_warn("cannot show a message box: %s", SDL_GetError());
        return false;
    }
    return choice == 1;
}

// Result of the file dialog; the callback may run on the dialog's own thread.
struct DialogResult {
    std::mutex mutex;
    bool done = false;
    bool failed = false;
    std::string path;
    std::string error;
};

void SDLCALL on_disc_image_chosen(void* user, const char* const* files, int /*filter*/) {
    auto* result = static_cast<DialogResult*>(user);
    std::lock_guard<std::mutex> lock(result->mutex);
    if (!files) {
        result->failed = true;
        result->error = SDL_GetError();  // the error is per thread: read it here
    } else if (files[0]) {
        result->path = files[0];
    }
    result->done = true;
}

enum class Choice { Chosen, Cancelled, Failed };

// Asks for the disc image with the system file dialog and waits for the answer.
Choice choose_disc_image(const std::filesystem::path& startFolder, std::filesystem::path& chosen, std::string& error) {
    // (NKit images end in .iso or .gcz)
    static const SDL_DialogFileFilter filters[] = {{"GameCube disc image", "iso;gcm;rvz;wia;gcz;ciso"},
                                                   {"All files", "*"}};
    DialogResult result;
    // (a trailing separator makes SDL open the folder instead of taking its last part as a file name)
    std::string start = utf8(startFolder);
    if (!start.empty() && start.back() != '\\' && start.back() != '/') start += '\\';
    SDL_ShowOpenFileDialog(on_disc_image_chosen, &result, nullptr, filters, 2, start.empty() ? nullptr : start.c_str(), false);
    for (;;) {
        {
            std::lock_guard<std::mutex> lock(result.mutex);
            if (result.done) break;
        }
        drop_ui_events();
        SDL_Delay(15);
    }
    if (result.failed) {
        error = result.error;
        return Choice::Failed;
    }
    if (result.path.empty()) return Choice::Cancelled;
    chosen = path_from_utf8(result.path);
    return Choice::Chosen;
}

// The progress window: a bar, the amount copied and the current file (SDL's 8x8 debug font).
void draw_progress(SDL_Renderer* r, u64 done, u64 total, const std::string& file, bool cancelling) {
    constexpr float kWidth = 560, kMargin = 16;
    SDL_SetRenderDrawColor(r, 24, 26, 32, 255);
    SDL_RenderClear(r);
    SDL_SetRenderDrawColor(r, 232, 234, 238, 255);
    SDL_RenderDebugText(r, kMargin, 16, cancelling ? "Cancelling..." : "Extracting the game data from the disc image...");
    const SDL_FRect frame{kMargin, 38, kWidth - 2 * kMargin, 24};
    SDL_SetRenderDrawColor(r, 96, 102, 116, 255);
    SDL_RenderRect(r, &frame);
    const double part = total ? static_cast<double>(done) / static_cast<double>(total) : 0.0;
    const SDL_FRect bar{frame.x + 2, frame.y + 2, static_cast<float>((frame.w - 4) * part), frame.h - 4};
    SDL_SetRenderDrawColor(r, 64, 140, 230, 255);
    SDL_RenderFillRect(r, &bar);
    char line[128];
    if (total)
        std::snprintf(line, sizeof(line), "%d %%   %llu of %llu MB", static_cast<int>(part * 100),
                      static_cast<unsigned long long>(done >> 20), static_cast<unsigned long long>(total >> 20));
    else
        std::snprintf(line, sizeof(line), "Reading the disc's file table...");
    SDL_SetRenderDrawColor(r, 232, 234, 238, 255);
    SDL_RenderDebugText(r, kMargin, 76, line);
    const size_t maxChars = static_cast<size_t>((kWidth - 2 * kMargin) / SDL_DEBUG_TEXT_FONT_CHARACTER_SIZE);
    const std::string shown = file.size() <= maxChars ? file : "..." + file.substr(file.size() - (maxChars - 3));
    SDL_SetRenderDrawColor(r, 150, 156, 170, 255);
    SDL_RenderDebugText(r, kMargin, 96, shown.c_str());
    SDL_RenderDebugText(r, kMargin, 126, "Close this window to cancel.");
    SDL_RenderPresent(r);
}

enum class Extraction { Done, Cancelled, Failed };

// Extracts on a worker thread while this thread shows the progress window. Closing the window asks
// whether to cancel. The window is gone again when this returns. `root` gets the folder that holds
// the data (target, or target + ".partial" if a program kept that folder from being renamed).
Extraction extract_with_window(const std::filesystem::path& image, const std::filesystem::path& target,
                               std::filesystem::path& root, std::string& error) {
    struct Shared {
        std::atomic<u64> done{0}, total{0};
        std::atomic<bool> cancel{false}, finished{false};
        std::mutex mutex;  // guards file, ok, root, error
        std::string file;
        bool ok = false;
        std::filesystem::path root;
        std::string error;
    } shared;
    std::thread worker([&] {
        ProgressLog progressLog;
        std::string err;
        std::filesystem::path used;
        const bool ok = disc::extract(
            image, target,
            [&](u64 done, u64 total, const std::string& file) {
                shared.done = done;
                shared.total = total;
                progressLog(done, total);
                std::lock_guard<std::mutex> lock(shared.mutex);
                shared.file = file;
                return !shared.cancel;
            },
            err, &used);
        {
            std::lock_guard<std::mutex> lock(shared.mutex);
            shared.ok = ok;
            shared.root = used;
            shared.error = err;
        }
        shared.finished = true;
    });

    // integer scale for the 8x8 font on high-DPI displays
    const int scale = std::max(1, static_cast<int>(SDL_GetDisplayContentScale(SDL_GetPrimaryDisplay()) + 0.25f));
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    if (SDL_CreateWindowAndRenderer("MMXCM_PC - Extracting game data", 560 * scale, 150 * scale, 0, &window, &renderer)) {
        SDL_SetRenderScale(renderer, static_cast<float>(scale), static_cast<float>(scale));
    } else {
        log_warn("cannot open the progress window: %s", SDL_GetError());
        window = nullptr;
        renderer = nullptr;
    }
    while (!shared.finished) {
        SDL_PumpEvents();
        SDL_Event events[16];
        bool closeRequested = false;
        for (int n; (n = take_ui_events(events, 16)) > 0;)
            for (int i = 0; i < n; ++i) {
                const SDL_Event& ev = events[i];
                if (ev.type == SDL_EVENT_QUIT || ev.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED ||
                    (ev.type == SDL_EVENT_KEY_DOWN && ev.key.key == SDLK_ESCAPE))
                    closeRequested = true;
            }
        if (closeRequested && !shared.cancel && !shared.finished &&
            ask(SDL_MESSAGEBOX_WARNING,
                "Cancel the extraction?\n\nThe game cannot start without its data; the files extracted so far are "
                "removed.",
                "Cancel extraction", "Continue", false, window))
            shared.cancel = true;
        if (renderer) {
            std::string file;
            {
                std::lock_guard<std::mutex> lock(shared.mutex);
                file = shared.file;
            }
            draw_progress(renderer, shared.done, shared.total, file, shared.cancel);
        }
        SDL_Delay(30);
    }
    worker.join();
    if (renderer) SDL_DestroyRenderer(renderer);
    if (window) SDL_DestroyWindow(window);
    drop_ui_events();
    if (shared.ok) {
        root = shared.root;
        return Extraction::Done;
    }
    if (shared.cancel) return Extraction::Cancelled;
    error = shared.error;
    return Extraction::Failed;
}

void use_game_data(const std::filesystem::path& root) {
    g_config.gameRoot = root;
    std::string error;
    if (save_settings_path(root, error))
        log_info("game data: %s (saved as path= in settings.ini)", utf8(root).c_str());
    else
        log_warn("could not save path= in settings.ini: %s", error.c_str());
}

// Whether new folders and files can be created in `folder` (not so under Program Files without
// administrator rights, in folders Windows' controlled folder access protects, on read-only drives).
bool folder_writable(const std::filesystem::path& folder) {
    const std::filesystem::path probe = folder / ".mmxcm_write_test";
    std::error_code ec;
    std::filesystem::remove_all(probe, ec);
    bool ok = std::filesystem::create_directory(probe, ec) && !ec;
    if (ok) {
        std::ofstream out(probe / "test.bin", std::ios::binary | std::ios::trunc);
        out.put('\0');
        out.close();
        ok = !out.fail();
    }
    std::filesystem::remove_all(probe, ec);
    return ok;
}

// Interactive first start without usable game data. Returns false when the player quits.
bool first_run_setup() {
    const std::filesystem::path dir = normal_folder(exe_dir());
    const std::filesystem::path target = normal_folder(exe_dir() / "GameData");
    std::string error;
    // an earlier extraction beside the executable (path= missing or pointing elsewhere)
    if (validate_root(target, error)) {
        use_game_data(target);
        return true;
    }
    // the data and settings.ini go beside the executable: say so now instead of failing after the
    // image was chosen, again on every new attempt
    if (!folder_writable(dir))
        host_fatal("MMXCM_PC cannot write to its folder:\n%s\n\nThe game data (about 1.4 GB) and settings.ini are "
                   "stored there. Move the MMXCM_PC folder to a folder you can write to (for example C:\\Games) "
                   "and start MMXCM_PC.exe again.\n\nIf Windows Security protects the folder (Ransomware "
                   "protection, Controlled folder access), allow MMXCM_PC.exe there or move the folder.",
                   utf8(dir).c_str());
    std::string text;
    if (!g_config.gameRoot.empty())
        text = "The configured game data folder cannot be used:\n" + utf8(g_config.gameRoot) +
               "\n(it must hold sys\\main.dol and files\\ of the PAL release, GXRP08)\n\n";
    text += "MMXCM_PC needs the game data of Mega Man X Command Mission (GameCube, PAL release, game ID GXRP08).\n\n"
            "Choose your disc image (.iso, .gcm, .rvz, .wia, .gcz or .ciso) once: its files are extracted next to "
            "MMXCM_PC.exe into the folder GameData (about 1.4 GB) and used from then on.";
    if (!ask(SDL_MESSAGEBOX_INFORMATION, text, "Choose disc image...", "Quit")) return false;

    std::filesystem::path folder;
    for (;;) {
        std::filesystem::path image;
        switch (choose_disc_image(folder, image, error)) {
        case Choice::Cancelled: return false;
        case Choice::Failed:
            host_fatal("The file dialog could not be opened: %s\n\nExtract the disc with Dolphin (right-click the game, "
                       "Properties, Filesystem, Extract Entire Disc) and set path= in settings.ini, or run "
                       "MMXCM_PC.exe --extract-disc <disc image>.",
                       error.c_str());
        case Choice::Chosen: break;
        }
        folder = image.parent_path();
        log_info("disc image: %s", utf8(image).c_str());
        const disc::Info info = disc::probe(image);
        log_disc_format(info);
        if (!info.problem.empty()) {
            log_warn("%s", info.problem.c_str());
            if (!ask(SDL_MESSAGEBOX_WARNING, info.problem, "Choose disc image...", "Quit")) return false;
            continue;
        }
        std::filesystem::path root;
        switch (extract_with_window(image, target, root, error)) {
        case Extraction::Done:
            if (root != target)
                log_warn("%s could not be renamed to %s (a program still uses it); the game data stays there",
                         utf8(root).c_str(), utf8(target).c_str());
            use_game_data(root);
            return true;
        case Extraction::Cancelled:
            log_info("extraction cancelled");
            if (!ask(SDL_MESSAGEBOX_INFORMATION,
                     "The extraction was cancelled. MMXCM_PC cannot start without the game data.",
                     "Choose disc image...", "Quit"))
                return false;
            break;
        case Extraction::Failed:
            log_error("extraction failed: %s", error.c_str());
            if (!ask(SDL_MESSAGEBOX_ERROR, "The game data could not be extracted:\n\n" + error, "Choose disc image...",
                     "Quit"))
                return false;
            break;
        }
    }
}

}  // namespace

int main(int argc, char** argv) {
    install_crash_handler();
    load_settings();
    bool show = false;
    std::string extractImage, extractTo;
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
        else if (a == "--console-boot") g_config.consoleBoot = true;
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
        else if (a == "--extract-disc") extractImage = next();
        else if (a == "--extract-to") extractTo = next();
    }
    if (g_config.autoExitFrames > 0 && !show) g_config.hidden = true;
    if (g_config.hidden) crash_quiet_errors();
    if (!extractImage.empty()) return extract_disc_command(extractImage, extractTo);
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD | SDL_INIT_AUDIO)) {
        std::fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return 1;
    }
    std::string error;
    if (!validate_root(g_config.gameRoot, error)) {
        // automated runs keep the plain error; a player gets the one-time disc image setup
        const bool interactive = !g_config.hidden && g_config.autoExitFrames == 0 && g_config.inputScript.empty();
        if (!interactive) host_fatal("%s", error.c_str());
        log_warn("%s", error.c_str());
        if (!first_run_setup()) {
            log_info("no game data: quit");
            shutdown();
            return 0;
        }
        drop_ui_events();
        if (!validate_root(g_config.gameRoot, error)) host_fatal("%s", error.c_str());
    }
    // the game starts: from here on the main thread presents frames (the setup above did not)
    crash_watch_frames(true);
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
    log_info("starting game (data: %s)", utf8(g_config.gameRoot).c_str());
    game_main();
    shutdown();
    return 0;
}
