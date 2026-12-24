// Discord Rich Presence of the running game (discord_presence.cpp): what the player does, read
// from the game's memory about twice a second, handed to the IPC client (discord_rpc.h). It only
// reads game memory and calls nothing of the game with a side effect, so the game runs exactly as
// without it. Automated runs never connect to Discord (it would change the player's public
// profile); --discord-test --discord-pipe NAME runs the client against a test server instead.
#pragma once

#include <string>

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
// The English names of the game's area banner (--list-music, the quick save slots in the settings
// menu): "Stage - Area" of a field area, and a stage's own name; empty when the dictionaries
// cannot be read.
std::string location(int stage, int area);
std::string stage_name(int stage);
// The boss of event battle `battle` in the original game (the battle table at 0x803242E8; empty: none). The
// presence itself names the boss who fights: a randomized game may have another one there (story_bosses.h).
std::string event_boss(int battle);
// The same in language `lang` (0 English, 1 French, 2 German).
std::string event_boss(int battle, int lang);

// The game's own names (the dictionaries of files/data/common{E,F,G}.arc, read once per language):
// lang 0 English, 1 French, 2 German; empty when the entry or the file is missing. kCaptions is
// namcap (targets, elements, status effects, the enemy kinds at 23..30).
enum class NameList { kEnemies, kStages, kAreas, kItems, kWeapons, kForceMetals, kSubWeapons, kSpecialItems, kCaptions };
std::string game_name(NameList list, int index, int lang);
// "Stage - Area" in language `lang` (as location()).
std::string location(int stage, int area, int lang);
// The language the game runs in as a game_name language (0 English, 1 French, 2 German).
int game_language();

}  // namespace discord_presence
