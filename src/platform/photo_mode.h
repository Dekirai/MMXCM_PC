// Photo mode: the photo mode hotkey (hotkey_photo_mode, F10; on a controller pad_hotkey_photo_mode, or the two
// stick clicks together while neither is bound) pauses the game and shows its last frame from a free camera:
// mouse and keyboard (WASD, mouse look while a button is held, Q / E up and down, Z / C roll, the
// wheel zooms, Shift faster, Ctrl slower) or a controller (sticks, triggers, shoulders), the HUD
// hidden or shown, and the screenshot key saves the photo camera's picture. The hotkey again (or
// Esc / B) leaves it and the game goes on exactly where it was.
//
// The game's memory is never touched: the GX layer records the game's frames while photo mode waits
// for them (frame interpolation's record, gx_present.h) and draws the last one again with an
// eye-space transform on its 3D scene (gx_photo_render). The game waits at the frame boundary
// (host.cpp pause_loop) as with the pause key.
#pragma once

#include "common/types.h"
#include "platform/input.h"

#include <string>

union SDL_Event;

namespace photo_mode {

// The photo mode hotkey or the controller combination: enters photo mode (once the GX layer has the
// two recorded frames it needs: right away while frame interpolation records, else after the next
// two game frames), or leaves it.
void toggle();
// The GX layer records the game's frames for photo mode (photo mode waits for them, or is on).
bool recording();
// Photo mode waits for its recorded frames: the pause key does not hold the game meanwhile.
bool arming();
// Photo mode is on: the game waits (host.cpp game_paused).
bool active();
// host_frame, at the frame boundary before the pause check: photo mode starts once the recorded
// frames are there (or after a few frames without: then it shows the display copy).
void frame_end();
// One picture while photo mode is on (the pause loop): the inputs since the last one, the camera,
// and its picture drawn into the in-between display copy. True when that holds the photo camera's
// picture (else the host shows the display copy: a movie frame, a frame too large to record).
bool update();
// Keys: the photo mode hotkey, and while photo mode is on every key (Esc, the screenshot key, H,
// Tab, R, + / -...). True when taken.
bool key_down(const SDL_Event& ev);
// Mouse events while photo mode is on and the settings menu is closed (look, zoom). True when taken.
bool mouse_event(const SDL_Event& ev);
// A controller button went down: the two stick clicks together toggle photo mode while neither is
// bound to a GameCube input, the GBA layer or a hotkey in that controller's profile. True when taken.
bool pad_button(const SDL_Event& ev);
bool stick_clicks_free(input::Profile profile);  // neither is bound there
// A hotkey pressed on a controller while photo mode is on: the photo mode hotkey leaves it, the screenshot hotkey
// saves a picture (photo mode has no other hotkey, as on the keyboard). An input that photo mode uses itself (A, the
// shoulders, the sticks...) does only that: B always leaves, A always saves a picture.
void pad_hotkey(int hotkey, const SDL_Event& ev);
// The HUD shows in photo mode: the game's 2D, the GBA radar's corner picture, the frame rate and
// notifications (all hidden by default).
bool hud_shown();
// The overlay's part: the help panel (never in a screenshot: it is drawn into the window only).
bool panel_visible();
void draw_panel(float dpi);
// --test-photo F:FILE: after frame F the photo mode hotkey is pressed; while photo mode is on, one
// command of FILE per picture (see docs/DEVELOPING.md).
void test_frame(u32 frame);
void test_picture();

}  // namespace photo_mode
