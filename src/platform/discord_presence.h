// Discord Rich Presence of the running game (discord_presence.cpp): what the player does, read
// from the game's memory about twice a second, handed to the IPC client (discord_rpc.h). It only
// reads game memory and calls nothing of the game with a side effect, so the game runs exactly as
// without it. Automated runs never connect to Discord (it would change the player's public
// profile); --discord-test --discord-pipe NAME runs the client against a test server instead.
#pragma once

namespace discord_presence {

// After the command line and settings are read: starts the client when discord_presence=1 and the
// run allows it.
void init();
// Every frame (host_frame): samples the game state every 30 frames; a new text goes to the client
// once it stayed the same for about a second (short transitions keep the previous one).
void frame();
// The settings menu changed discord_presence (or Reset): connects or disconnects.
void apply_settings();
// Host shutdown: clears the activity, closes the pipe and joins the client's thread.
void shutdown();
// The settings menu's status line: "Connected", "Discord not running", "Off", ...
const char* status_text();
// The client is connected (the status line is drawn green then).
bool connected();

}  // namespace discord_presence
