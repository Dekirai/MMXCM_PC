// Dear ImGui overlay of interactive runs: the settings menu (F1 or a controller's Back button),
// the frame rate display and short notifications. Automated runs never create it (host.cpp), so
// nothing of it can reach their screenshots; it is drawn into the window only, never into the
// display copy.
#pragma once

union SDL_Event;
struct SDL_Window;

namespace overlay {

// After the GL context and the GX backend exist. Logs "overlay: enabled".
bool init(SDL_Window* window, void* glContext);
// Before the GL context is destroyed; safe without init.
void shutdown();
bool enabled();

// Passes an event to the overlay; true when the open menu took it (the game must not see it).
bool handle_event(const SDL_Event& ev);
// While the menu waits for a key or controller input to bind, every key (but F1), controller
// button, stick or trigger motion and mouse click goes here before anything else; true when it was
// taken.
bool capture_event(const SDL_Event& ev);
void display_scale_changed();
// menu_scale changed (settings menu): the overlay's size and font follow from its next frame on.
void menu_scale_changed();

bool menu_open();
void open_menu();
void close_menu();  // saves the changed settings, masks the inputs held right now
void toggle_menu();
// Asked from inside the menu (Close button): the menu closes once this frame is built.
void request_close();
// A small window of its own over the paused game instead of the settings menu (the quick load's
// confirmation): `draw` builds it every frame and answers with request_close(); Esc, the
// controller's B and F1 close it as well. `closed` runs whenever it closes. menu_open() and
// paused() are true meanwhile.
void open_dialog(void (*draw)(float dpi), void (*closed)());
// Escape or the controller's B button was pressed this menu frame (they close the menu, and the
// modal popups that ImGui does not close by itself).
bool cancel_pressed();
// The game waits at the frame boundary (host_frame) while this is true.
bool paused();

// A game frame was presented (frame rate display).
void note_frame();
// A picture of frame interpolation was shown (the frame rate display adds the pictures a second).
void note_present();
// Builds the overlay of this present (only when something is shown) ...
void frame();
// ... and draws it into `target` (0 = the window).
void render(unsigned target);

// A short message at the bottom left (notifications=1).
void notify(const char* fmt, ...);
// A message at the bottom left for `ms` milliseconds, whatever notifications= says: for a module
// with a switch of its own (dispatch_notify).
void notice(unsigned ms, const char* fmt, ...);

// The lower edge (pixels) of the frame rate display at the top left and of the fast-forward mark
// at the top right in the overlay frame being built, 0 when it does not show: windows of other
// modules in those corners start below it (they are drawn after both, from overlay::frame).
float osd_bottom_left();
float osd_bottom_right();

}  // namespace overlay

namespace settings_menu {
void opened();
void draw(float dpi);
void closed();
// The "keep this display mode?" confirmation runs (the fullscreen hotkeys wait meanwhile).
bool confirm_open();
// --open-settings: "graphics", "audio", "keyboard", "gamepad", "hotkeys", "gameplay", "extras", "game", "cheats",
// "about"
// select a page ("<page>_end" scrolled to its end, "gameplay_gba" to the GBA radar's section,
// "extras_stats" / "extras_rush" / "extras_list" / "extras_bosses" to the statistics / the boss rush /
// the end of the achievement list / its story bosses; "cheats", "cheats_mid", "cheats_end" the
// Cheats tab at its top, middle and end);
// "capture_walk" and "capture_pad_z" also start waiting for a binding (controls_menu.cpp).
void test_action(const char* action);
}  // namespace settings_menu

// The Audio, Gameplay and About tabs (settings_tabs.cpp) and the Extras tab (extras_tab.cpp).
namespace settings_tabs {
void draw_audio();
void reset_audio();
void draw_texture_pack();   // the Graphics tab's texture pack section
void reset_texture_pack();
void draw_gameplay();
void reset_gameplay();
void draw_about();
void scroll_to_gba();  // --open-settings: the Gameplay page scrolls to the GBA radar's section
void closed();         // the menu closed: an unanswered Load confirmation is dropped
void test_load_button(int slot);  // --test-load-popup: a slot's Load button is pressed (quicksave::Slot)
void draw_extras();      // achievements, statistics, enemy lexicon, boss rush
void reset_extras();
void scroll_extras(int section);  // test: the Extras page scrolls to 0 the statistics, 1 the boss rush, 2 the
                                  // end of the achievement list, 3 its story bosses, 4 its Force Metal rows,
                                  // 5 the top, 6 the enemy lexicon, 7 its details
}  // namespace settings_tabs

// The Controls tab (controls_menu.cpp).
namespace controls_menu {
void draw();
void reset();         // every binding and controller option (Reset all)
void reset_page();    // the bindings of the page shown: Keyboard, Gamepad or Hotkeys (Reset tab)
void opened();        // the Gamepad page shows the bindings of the device used last
void closed();        // stops waiting for a binding
// The menu or a dialog opens: a controller works it once every button held right now was let go (the hotkey that
// opened the quick load's question must not answer it).
void wait_for_release();
void before_frame();  // before ImGui starts a menu frame: the binding wait's timeout and navigation
bool capture_event(const SDL_Event& ev);
void test_action(const char* action);
}  // namespace controls_menu
