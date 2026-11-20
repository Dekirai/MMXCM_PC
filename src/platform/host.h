// Host application services: window, frame pacing, input and settings.
#pragma once

#include "common/types.h"

#include <filesystem>
#include <string>
#include <vector>

struct HostConfig {
    std::filesystem::path gameRoot;  // extracted disc root (contains files/ and sys/)
    int renderScale = 2;
    bool fullscreen = false;
    bool stretch = false;
    bool deflicker = false;    // the console's vertical filter on the display copy
    bool dvdTiming = false;    // disc reads and memory card transfers take as long as on the console
    bool consoleBoot = false;  // boot in PAL 50 Hz like the console until the EuRGB60 prompt (comparison runs)
    int language = 0;          // OSGetLanguage value: 0 English, 1 German, 2 French
    int windowWidth = 1280;
    int windowHeight = 960;
    bool turbo = false;        // run without frame pacing
    int autoExitFrames = 0;    // exit after this many frames (0 = never)
    std::string screenshotPath;  // write a screenshot when exiting
    std::string inputScript;   // scripted input file for automated runs
    int shotEvery = 0;         // write shots/frame_N.png every N frames
    int shotFrom = 0;          // ... starting at frame N (--shot-from)
    int traceTasks = 0;        // log the task list every N frames (debugging)
    int traceDraw = -1;        // log the models requested in frame N (debugging)
    int traceGx = -1;          // log every GX draw of frame N with its state (debugging)
    long long forceSeed = -1;  // reset the game's rand state every frame (comparison runs)
    std::string arFile;        // --ar FILE: Action Replay codes run every frame (comparison runs)
    std::string dumpAudio;     // write the mixed sound output to this WAV file (debugging)
    std::vector<int> dumpRamFrames;  // write the game memory window after these frames (debugging)
    int bootTarget = 0;        // 0 = normal boot, 1 = debug stage select
    bool debugText = false;    // show the developer debug prints
    bool hidden = false;       // no window on screen and no sound output (automated runs:
                               // --frames, unless --show)
};

HostConfig& host_config();

// Presents the current display copy, paces to 60 Hz and pumps events.
// Returns false once the user closed the window.
void host_frame();
bool host_quit_requested();
u32 host_frame_count();

// Controller state for pad channel 0..3 in PADStatus layout.
struct PADStatus;
void host_read_pad(int chan, PADStatus* status);
void host_rumble(int chan, bool on);

// Path of a file on the disc (relative to files/).
std::filesystem::path host_disc_path(const char* name);
// Directory for memory card saves beside the executable.
std::filesystem::path host_save_dir();

[[noreturn]] void host_fatal(const char* fmt, ...);
