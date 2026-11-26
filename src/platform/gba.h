// The Game Boy Advance treasure radar. On the console the game sends a small GBA program
// (data/bin/gbaradar.bin on the disc) over the link cable to a GBA without a Game Pak on controller
// socket 2, 3 or 4; the GBA then shows hidden items around the player and beeps faster the closer
// one is. The port rebuilds it in three parts:
// - gba_link.cpp: the virtual GBA on a controller port behind the SDK's SIProbe and GBA* calls, so
//   the game's own link code (gbaradar.o, menu_manual.cpp) runs unchanged: detection, sending the
//   program, the handshake, the per-frame item packets, the link timeouts.
// - gba_radar.cpp: the radar program itself, rebuilt natively (no ARM code runs): its link side,
//   buttons, zoom, brightness, item blips, display animation and beeps, with its pictures and sounds
//   decoded at run time from the program image the game sends (the player's own disc data; a
//   procedural picture when the image is not the known one).
// - gba_view.cpp: where the player sees it: a small picture in a corner of the game picture, or a
//   second window, and the PNG captures of the test switches.
// The player switches it on in the settings (gba_radar=overlay|window); off (the default) nothing of
// it exists: every probe of a controller port finds no GBA, as on a console without one.
#pragma once

#include "common/types.h"

#include <array>
#include <vector>

union SDL_Event;

namespace gba {

constexpr int kWidth = 240, kHeight = 160;  // the GBA screen

// gba_radar: how the radar is shown (off: no GBA is connected).
enum Mode : int { kModeOff, kModeOverlay, kModeWindow };

// GBA buttons as the program reads them (KEYINPUT bits, pressed = 1).
enum Key : u16 { kKeyA = 0x001, kKeyB = 0x002, kKeyR = 0x100, kKeyL = 0x200 };

// ---- the virtual GBA (gba_link.cpp)
enum class State : u8 {
    kUnplugged,  // gba_radar=off
    kWaiting,    // switched on without a program: waits for one over the link cable
    kBooting,    // receiving the program
    kRunning,    // the radar program runs
};
State state();
int boot_percent();
int channel();  // the controller channel of the GBA (1..3 = sockets 2..4); -1 unplugged
// Once per video field (system.cpp retrace): the GBA frames (59.73 Hz) that passed in emulated
// time, the end of a program transfer (its callback, like the SDK's interrupt), the GBA buttons
// and the test switches. Nothing happens while the GBA is unplugged.
void process();
// GBA frames run so far (a new picture when this changes).
u32 frame_count();
// The link to the game is up (the radar program got the game's code in the handshake).
bool linked();
// Plugs the GBA into the socket of channel `chan` (1..3) or pulls it (gba_view.cpp): a new GBA
// starts in its boot ROM.
void link_plug(bool on, int chan);

// ---- the radar program (gba_radar.cpp)
namespace program {
// The program was received: decodes its pictures and sounds from the image. False when the image
// is not the known one (then the radar is drawn procedurally and beeps are synthesized).
bool start(const u8* image, u32 size);
void stop();  // hard reset into the BIOS (link timeout)
// The link cable's JOY bus, as the program's interrupt handler sees it.
u32 joy_reset();             // the GameCube's reset command: the word the program offers (its code)
void joy_sent();             // the GameCube read that word
void joy_received(u32 word); // the GameCube wrote a word (handshake code, then item packets)
u8 joy_flags();              // PSF0 | PSF1 as the program set them (0x20, 0x30 when linked)
bool hard_reset_due();       // 30 resets in a row: the program hard-resets the GBA at once
// One GBA frame with the buttons held; false when the program's link watchdog ran out (26 frames
// without a transfer), which hard-resets the GBA back into the BIOS.
bool frame(u16 keys);
bool linked();
}  // namespace program

// The current screen as 240x160 RGBA (top-down): the radar, or the port's own screens while the
// GBA waits for or receives the program.
void render(u8* rgba);

// ---- presentation (gba_view.cpp)
void init();      // after the window and the GL context exist
void shutdown();  // before they are destroyed (saves the radar window's place)
Mode mode();      // the mode in use (the setting, or the test switch)
// The settings changed (menu): plugs or unplugs the GBA, opens or closes the window.
void apply_settings();
// Draws the overlay picture over the game picture just presented (window size w x h, GL target).
void draw_overlay(int windowW, int windowH, unsigned target);
// The corner picture's size in the last window picture, in percent of the GBA screen (100 = 1x),
// whether shown or not: what the settings menu reports for the size chosen.
int overlay_percent();
// The second window: presents its picture (also while the game is paused).
void present_window();
// Events of the second window (close, focus, resize); true when the event was for it.
bool handle_event(const SDL_Event& ev);
bool window_focused();
// The GBA buttons held this frame (keyboard, controller layer, --input script).
u16 keys();
// The test switches and shots of a frame (called by process while the GBA is connected).
void view_frame();
// Status for the settings menu: "Not connected", "Waiting for the game", "Receiving 40 %", "Linked".
const char* status_text();

}  // namespace gba
